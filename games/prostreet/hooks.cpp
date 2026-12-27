// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
// Places where this game needs the port's help. All addresses: USA default.xex (see docs/PORTING-prostreet.md).
#include "ppc_recomp_shared.h"
#include "autopilot.h"
#include "frame_steps.h"
#include "host/host.h"
#include "host/picture_edge.h"
#include "x360.h"
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <time.h>

PPC_FUNC_IMPL(__imp__sub_825B6368);
PPC_FUNC_IMPL(__imp__sub_822A9E10);
PPC_FUNC_IMPL(__imp__sub_8286B308);
PPC_FUNC_IMPL(__imp__sub_82276488);
PPC_FUNC_IMPL(__imp__sub_821DE7B8);
PPC_FUNC_IMPL(__imp__sub_82403090);
PPC_FUNC_IMPL(__imp__sub_82265CA8);
PPC_FUNC_IMPL(__imp__sub_822861C0);
PPC_FUNC_IMPL(__imp__sub_82856C90);

// ---- frame time -----------------------------------------------------------------------------------------------------------
// The main loop (0x825B6778) measures each frame and passes milliseconds (16.16) to its frame function. That rounds them to
// 1/3600 s, and the world (0x822A9E10) takes as many whole steps of 1/60 s as have come together, 8 at most. A measured time that
// wobbles gives frames with no step or two, so frames get whole steps, tied to the vblanks.
static bool whole_steps;                    // this frame's time is that of whole world steps

PPC_FUNC(sub_825B6368)
{
    static FrameSteps frames;
    static uint64_t shown;
    const int apart = prostreet_frame_vblanks;
    if (apart > 1) shown = gpu_wait_vblank(shown + (uint64_t)apart);
    const uint64_t vblanks = gpu_vblank_count();
    const uint32_t measured = ctx.r3.u32;
    const int steps = frames.next(vblanks, measured / 65536.0, apart);
    whole_steps = steps != 0;
    if (steps) ctx.r3.u64 = (uint32_t)(steps * 1000.0 / 60.0 * 65536.0 + 0.5);
    static const bool log = x360_env("FRAME_LOG");
    if (log) x360_log("frame", "vblank %llu measured %.2f ms steps %d", vblanks, measured / 65536.0, steps);
    autopilot_frame(ctx, base);
    __imp__sub_825B6368(ctx, base);
}

// The world adds the frames' seconds up, runs a step for each full 1/60 s and keeps the rest. Where the rest lies next to a full step, the
// rounding of the sum decides, and pictures get 0, 2, 1 steps in turn. In the middle of a step it never does.
PPC_FUNC(sub_822A9E10)                      // f1: seconds
{
    static const char *const test = getenv("PROSTREET_WORLD_REST");         // for tests: "own" leaves it alone, a number (of a step) is set every 20 s
    static int calls;
    bef32 &rest = *guest<bef32>(0x82BFD7E4);
    if (test) { if (++calls % 1200 == 0 && strcmp(test, "own")) rest = (float)(atof(test) / 60); }
    else if (whole_steps) rest = 0.5f / 60;
    __imp__sub_822A9E10(ctx, base);
}

// ---- the picture's shape ---------------------------------------------------------------------------------------------------
// Aspect Ratio: the game still draws 1280x720, and the finished picture is stretched to its shape (engine/x360/host/picture_look.h). So the
// world's projection shows more, and what is laid out for 16:9 gets narrower or lower in the middle. Nothing here acts at 16:9.
static void multiply(PPCRegister &r, float by) { r.f64 = (float)(r.f64 * by); }

void prostreet_view_scale(PPCRegister &view, PPCRegister &x, PPCRegister &y)
{
    const uint32_t kind = *guest<be32>(view.u32 + 8);
    switch (kind)                                   // those the game itself widens for a wide screen: the players', their reflections, the shadow matte
    {
    case 1: case 2: case 5: case 6: case 40:
        const PictureShape s = host_picture_shape();
        multiply(x, s.x), multiply(y, s.y);
    }
}

static float front_end_x = 1, front_end_y = 1;     // the game's own scales: the edge of its picture is at 1 / scale

void prostreet_front_end_scale(PPCRegister &x, PPCRegister &y)
{
    const PictureShape s = host_picture_shape();
    static bool was_original = true;
    front_end_x = (float)x.f64, front_end_y = (float)y.f64;
    if (s.original() && was_original) return;
    was_original = s.original();                    // back at 16:9 the last changed matrix has to go, too
    multiply(x, s.x), multiply(y, s.y);
    *guest<be32>(0x82BFD5C8) = 0;                   // the matrix sent last, known by its address: send this one again
}

void prostreet_front_end_place(PPCRegister &x, PPCRegister &y)
{
    const PictureShape s = host_picture_shape();
    multiply(x, 1 / s.x), multiply(y, 1 / s.y);
}

// The console's screen hides what menus and gauges leave just outside of it ("MISSING STRING" above the pause menu); a picture of another
// shape has room there. So their pictures and letters are cut at the old edge, and plain covers go on to the new one.
static thread_local bool front_end_object;

PPC_FUNC(sub_82403090)                      // draws the quads of one object: a picture or the letters of a text
{
    front_end_object = true;
    __imp__sub_82403090(ctx, base);
    front_end_object = false;
}

PPC_FUNC(sub_82265CA8)                      // a quad's four corners (r3: 32 bytes each: x, y, z, colour, two texture places)
{
    const uint32_t corners = ctx.r3.u32, texture = ctx.r5.u32;
    __imp__sub_82265CA8(ctx, base);
    const PictureShape s = host_picture_shape();
    if (s.original() || !front_end_object || !(front_end_x > 0 && front_end_y > 0)) return;
    EdgeCorner<8> c[4];
    for (uint32_t i = 0; i < 4; i++)
    {
        const uint32_t at = corners + i * 32;
        c[i].x = *guest<bef32>(at), c[i].y = *guest<bef32>(at + 4);
        for (uint32_t k = 0; k < 4; k++) c[i].value[k] = *guest<uint8_t>(at + 12 + k), c[i].value[4 + k] = *guest<bef32>(at + 16 + k * 4);
    }
    // The painted ground of a map (race day, career) is one picture, larger than the screen, that moves under it. Past its edge it is
    // shown mirrored, so its lines run on: bits 16 to 19 of the texture's sampler word (0x8226A538) say what comes past each edge.
    float low[2] = {c[0].x * front_end_x, c[0].y * front_end_y}, high[2] = {low[0], low[1]};
    for (const auto &p : c)
        low[0] = std::fmin(low[0], p.x * front_end_x), high[0] = std::fmax(high[0], p.x * front_end_x), low[1] = std::fmin(low[1], p.y * front_end_y), high[1] = std::fmax(high[1], p.y * front_end_y);
    // The career map's ground stops a hair inside the picture at its own end: .99
    const bool map = low[0] <= -.99f && low[1] <= -.99f && high[0] >= .99f && high[1] >= .99f && std::fmax(high[0] - low[0], high[1] - low[1]) > 2.1f;
    // Plain covers (fades, backdrops with a colour at each corner) show the game's white picture of 32 x 32 from border to border. They hide the
    // scene, also beside a loading screen, and go on to the new edge. Some, slightly turned or moving, end a little inside the picture: .98
    bool plain = true;
    for (const auto &p : c)
        for (int k = 4; k < 6; k++) plain &= std::fabs(std::fabs(p.value[k] - .5f) - 31 / 64.f) < 1e-4f;
    const bool cover = plain && ((low[0] <= -.98f && high[0] >= .98f) || (low[1] <= -.98f && high[1] >= .98f));
    const EdgeCut cut = map || cover ? EdgeCut::SAME : cut_at_edge(c, s.x < 1 ? 1 / front_end_x : 0, s.y < 1 ? 1 / front_end_y : 0, 1 / front_end_x, 1 / front_end_y);
    if (cut == EdgeCut::GONE)
        for (uint32_t i = 0; i < 4; i++) *guest<bef32>(corners + i * 32) = c[0].x, *guest<bef32>(corners + i * 32 + 4) = c[0].y;       // no area: nothing is drawn
    bool changed = cut == EdgeCut::CHANGED;
    if (map || cover)
        changed = cover_to_edge(c, .98f / front_end_x, .98f / front_end_y, 1.01f / front_end_x / s.x, 1.01f / front_end_y / s.y, map && !plain ? 4 : 8);
    if (!changed) return;
    if (map && !plain && texture)
        if (const uint32_t state = *guest<be32>(texture)) *guest<be32>(state + 8) = (*guest<be32>(state + 8) & ~0xF0000u) | 0x50000u;
    for (uint32_t i = 0; i < 4; i++)
    {
        const uint32_t at = corners + i * 32;
        *guest<bef32>(at) = c[i].x, *guest<bef32>(at + 4) = c[i].y;
        for (uint32_t k = 0; k < 4; k++) *guest<uint8_t>(at + 12 + k) = (uint8_t)std::lround(c[i].value[k]), *guest<bef32>(at + 16 + k * 4) = c[i].value[4 + k];
    }
}

// Films are drawn over the whole picture, whatever its shape. They keep 16:9 in the middle, where their captions are.
static thread_local bool film;

PPC_FUNC(sub_822861C0)                      // draws a film's picture from its three planes
{
    film = true;
    __imp__sub_822861C0(ctx, base);
    film = false;
}

PPC_FUNC(sub_82856C90)                      // DrawVerticesUP (r5: how many, r6: the vertices, r7: bytes of each)
{
    if (const PictureShape s = host_picture_shape(); film && !s.original())
        for (uint32_t i = 0; i < ctx.r5.u32; i++)
        {
            bef32 *const at = guest<bef32>(ctx.r6.u32 + i * ctx.r7.u32);
            at[0] = at[0] * s.x, at[1] = at[1] * s.y;
        }
    __imp__sub_82856C90(ctx, base);
}

PPC_FUNC(sub_82276488)                      // the rear-view mirror and the small picture: left, top, width, height in screens
{
    const PictureShape s = host_picture_shape();
    ctx.f1.f64 = (float)((ctx.f1.f64 - 0.5) * s.x + 0.5), ctx.f2.f64 = (float)((ctx.f2.f64 - 0.5) * s.y + 0.5);
    multiply(ctx.f3, s.x), multiply(ctx.f4, s.y);
    __imp__sub_82276488(ctx, base);
}

// ---- effects of the picture -------------------------------------------------------------------------------------------------
void prostreet_bloom(PPCRegister &strength) { multiply(strength, host_settings.bloom); }

PPC_FUNC(sub_821DE7B8)                      // how large a view shows things (f1), in pixels: the game picks its models by it
{
    const uint32_t view = *guest<be32>(ctx.r3.u32 + 8);
    __imp__sub_821DE7B8(ctx, base);
    if (view == 1 || view == 2) multiply(ctx.f1, host_settings.detail_distance);
}

// Only the smeared picture's share goes: the same function draws the player's car.
void prostreet_motion_blur(PPCRegister &share) { if (!host_settings.motion_blur) share.f64 = 0; }

// ---- sound ------------------------------------------------------------------------------------------------------------------
// The mixer gives up voices for the time it is behind its share of a console core. Here that only means that macOS ran something
// else for a moment.
PPC_FUNC(sub_827F5860) {}

// ---- waits for the GPU -------------------------------------------------------------------------------------------------------
// Direct3D's busy loops call this once a turn to find a hung GPU. After a short spin give the core away.
PPC_FUNC(sub_8286B308)
{
    static thread_local uint64_t spin_start, last_call;
    const uint64_t now = clock_gettime_nsec_np(CLOCK_UPTIME_RAW);
    if (now - last_call > 200000) spin_start = now;
    if (now - spin_start > 20000)
    {
        const timespec pause = {0, 50000};
        nanosleep(&pause, nullptr);
    }
    last_call = clock_gettime_nsec_np(CLOCK_UPTIME_RAW);
    __imp__sub_8286B308(ctx, base);
}
