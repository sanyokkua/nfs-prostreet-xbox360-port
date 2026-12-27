// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
// For tests: PROSTREET_AUTOPILOT=1 lets the game's own driver steer the player's car in races, and the log tells laps and finishes.
// The other switches: at their functions. The functions are those the program registers for its scripts, by name (0x825D9FD0 and on: ForceAIControl and others).
#include "autopilot.h"
#include "host/motion_log.h"
#include "x360.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <unistd.h>
#include <vector>

PPC_EXTERN_FUNC(sub_825E47D8);              // ForceAIControl(player from 1): does nothing without a car
PPC_EXTERN_FUNC(sub_825E4858);              // ClearAIControl(player from 1)
PPC_EXTERN_FUNC(sub_825E50F8);              // PlayerSteer(f1)
PPC_EXTERN_FUNC(sub_825E5160);              // PlayerGas(f1)
PPC_EXTERN_FUNC(sub_825E51C8);              // PlayerBrake(f1)
PPC_EXTERN_FUNC(sub_825E5230);              // PlayerHandBrake(f1)
PPC_FUNC_IMPL(__imp__sub_825E2C68);         // StartRace
PPC_FUNC_IMPL(__imp__sub_825E1A68);         // NotifyLapFinished(racer, lap)
PPC_FUNC_IMPL(__imp__sub_82514518);         // a racer's FinishRace(reason)
PPC_EXTERN_FUNC(sub_825E4698);              // the car of a local player (from 1)
PPC_EXTERN_FUNC(sub_8216CC60);              // the car behind a handle
PPC_EXTERN_FUNC(sub_825E46F8);              // BlowEngine(car)
PPC_EXTERN_FUNC(sub_82193008);              // keeps a text(store, text)
PPC_FUNC_IMPL(__imp__sub_825B6778);         // the main loop
PPC_FUNC_IMPL(__imp__sub_8267E100);
PPC_FUNC_IMPL(__imp__sub_822A9D00);

static float sim_time()
{
    const uint32_t v = *guest<be32>(0x82B8F324);        // what GetSimTime answers
    float f;
    memcpy(&f, &v, sizeof f);
    return f;
}

static uint32_t players_car(const PPCContext &ctx, uint8_t *base)
{
    PPCContext own = ctx;                   // the caller's registers stay as they are
    own.r3.u64 = 1;
    sub_825E4698(own, base);
    return own.r3.u32;
}

// PROSTREET_TEST_DRIVE=1: the same drive every time, by world time.
static void test_drive(const PPCContext &ctx, uint8_t *base)
{
    PPCContext own = ctx;
    const float t = sim_time();
    const auto set = [&](PPCFunc *function, float value) { own.f1.f64 = value; function(own, base); };
    set(sub_825E5160, t > 15 && t < 16 ? 0.0f : 1.0f);              // gas
    set(sub_825E51C8, t > 15 && t < 16 ? 1.0f : 0.0f);              // brake
    set(sub_825E5230, t > 10 && t < 10.5f ? 1.0f : 0.0f);           // handbrake
    set(sub_825E50F8, t < 5 ? 0 : 0.2f * sinf(t * 0.8f));           // steering
}

// PROSTREET_CAR_LOG=1: world time, speed and place of the player's car before every world step (1/60 s), to compare runs at different frame rates.
// X360_MOTION_LOG=1: the way of the car in this step, for tools/motion_report.py.
static void car_log(const PPCContext &ctx, uint8_t *base, bool log)
{
    const uint32_t car = players_car(ctx, base);
    if (!car) return;
    PPCContext own = ctx;
    const auto call = [&](uint32_t object, uint32_t method) {
        own.r3.u64 = object;
        (PPC_LOOKUP_FUNC(base, *guest<be32>(*guest<be32>(object) + method)))(own, base);
        return own.r3.u32;
    };
    const uint32_t place = call(car, 96), body = call(car, 84);
    if (!place || !body) return;
    call(body, 44);                         // f1: its speed, m/s
    if (motion_log_on()) motion_log.step((float)own.f1.f64 / 60);
    const bef32 *at = guest<bef32>(place);
    if (log) x360_log("car", "%.3f %.4f %.4f %.4f %.4f", sim_time(), own.f1.f64, (float)at[0], (float)at[1], (float)at[2]);
}

static bool on(const char *name) { const char *v = getenv(name); return v && !strcmp(v, "1"); }

PPC_FUNC(sub_822A9D00)                      // begins one step of the world
{
    static const bool test = on("PROSTREET_TEST_DRIVE"), log = on("PROSTREET_CAR_LOG");
    if (log || motion_log_on()) car_log(ctx, base, log);
    // PROSTREET_CAPTURE_AT=<world time>: the picture of this moment, into the folder of X360_DUMP_DIR
    static float capture_at = getenv("PROSTREET_CAPTURE_AT") ? (float)atof(getenv("PROSTREET_CAPTURE_AT")) : 1e9f;
    if (sim_time() >= capture_at)
        if (const char *folder = getenv("X360_DUMP_DIR"))
            if (FILE *f = fopen((std::string(folder) + "/CAPTURE").c_str(), "w")) fclose(f), capture_at = 1e9f;
    if (test && players_car(ctx, base)) test_drive(ctx, base);
    __imp__sub_822A9D00(ctx, base);
}

// The car of a racer (an object of the race, r3 of its methods).
static uint32_t car_of(const PPCContext &ctx, uint8_t *base, uint32_t racer)
{
    PPCContext own = ctx;
    own.r3.u64 = *guest<be32>(racer + 16);
    sub_8216CC60(own, base);
    return own.r3.u32;
}

// PROSTREET_WIN=1: from 30 s on the others' engines give up, to see what comes after a race that was won.
static void hold_the_others(const PPCContext &ctx, uint8_t *base)
{
    const uint32_t race = *guest<be32>(0x82BFE2DC), own_car = players_car(ctx, base);
    static uint32_t done;                       // one bit for each racer
    if (!race || !own_car || sim_time() < 30) { done = 0; return; }
    for (uint32_t i = 0; i < 8; i++)                        // 1472 bytes each, from 32 on
    {
        const uint32_t car = car_of(ctx, base, race + 32 + i * 1472);
        if (!car || car == own_car || done >> i & 1) continue;
        done |= 1u << i;
        PPCContext own = ctx;
        own.r3.u64 = car;
        sub_825E46F8(own, base);
    }
}

void autopilot_frame(PPCContext &ctx, uint8_t *base)
{
    static const bool drive = on("PROSTREET_AUTOPILOT");
    static int frames;
    if (!drive || ++frames % 60) return;
    static const bool win = on("PROSTREET_WIN");
    if (win) hold_the_others(ctx, base);
    // The game's driver stands still in drift events. A file named HANDS in the folder of X360_DUMP_DIR gives the car back to the pad.
    static const std::string hands = std::string(getenv("X360_DUMP_DIR") ?: "") + "/HANDS";
    const auto control = access(hands.c_str(), F_OK) ? sub_825E47D8 : sub_825E4858;
    for (uint32_t player = 1; player <= 2; player++)        // two in split screen; nothing happens for one without a car
    {
        PPCContext own = ctx;
        own.r3.u64 = player;
        control(own, base);
    }
}

PPC_FUNC(sub_825E2C68)
{
    x360_log("race", "start at %.2f s", sim_time());
    __imp__sub_825E2C68(ctx, base);
}
PPC_FUNC(sub_825E1A68)
{
    x360_log("race", "%s lap %u done at %.2f s", ctx.r3.u32 == players_car(ctx, base) ? "player" : "other", ctx.r4.u32, sim_time());
    __imp__sub_825E1A68(ctx, base);
}
PPC_FUNC(sub_82514518)
{
    const uint32_t car = car_of(ctx, base, ctx.r3.u32);
    if (ctx.r4.u32) x360_log("race", "%s finish at %.2f s", car && car == players_car(ctx, base) ? "player" : "other", sim_time());
    __imp__sub_82514518(ctx, base);
}

// PROSTREET_RACE="track,opponents,car,their cars,event" (each may be empty): straight into a race without menus, by a leftover of the
// game's demo (0x82140158); their cars are separated by spaces. An event's name is as 8.gr.1; the letters tell its kind.
PPC_FUNC(sub_825B6778)
{
    if (getenv("PROSTREET_RACE")) *guest<be32>(0x82BFCF88) = 1;
    __imp__sub_825B6778(ctx, base);
}
PPC_FUNC(sub_8267E100)                      // makes the race from those words, when the game's store of texts is there
{
    if (const char *wanted = getenv("PROSTREET_RACE"))
    {
        std::vector<std::string> part(1);
        for (const char *c = wanted; *c; c++) if (*c == ',') part.emplace_back(); else part.back() += *c;
        part.resize(5);
        const auto number = [](uint32_t word, const std::string &v) { if (!v.empty()) *guest<be32>(word) = (uint32_t)atoi(v.c_str()); };
        const auto text = [&](uint32_t word, const std::string &v) {
            if (v.empty()) return;
            PPCContext own = ctx;
            own.r1.u32 -= 512, own.r3.u64 = 0x82BFF4E8, own.r4.u64 = own.r1.u32 + 128;
            snprintf((char *)guest(own.r4.u32), 256, "%s", v.c_str());
            sub_82193008(own, base);
            *guest<be32>(word) = own.r3.u32;
            if (!own.r3.u32) x360_log("race", "the game did not keep the text '%s'", v.c_str());
        };
        number(0x82B1C574, part[0]), number(0x82BFCFA4, part[1]);
        text(0x82B1C57C, part[2]), text(0x82B1C590, part[3]), text(0x82B1C578, part[4]);
    }
    __imp__sub_8267E100(ctx, base);
}
