// SPDX-License-Identifier: MIT
// For tests: PROSTREET_AUTOPILOT=1, see autopilot.cpp.
#pragma once
#include "ppc_recomp_shared.h"

void autopilot_frame(PPCContext &ctx, uint8_t *base);      // once a frame, on the game's main thread
