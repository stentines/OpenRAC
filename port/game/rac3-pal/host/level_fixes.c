/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Copyright (c) 2026 the OpenRAC contributors */

/*
 * Up Your Arsenal's single-player levels: stock bugs of the game's own C, fixed in C around it.
 *
 * - Annihilation Nation (level 7): func_L07_003B89C0 calls a moby's callback with the moby. On
 *   the console that is a jalr, which leaves the moby in a0 for the callback to read; the
 *   decompilation's C writes the call as fn() and passes nothing. The host then ran the callback
 *   (func_L07_003B8AE0) with a0 holding the callback's own address, which it read instruction
 *   words through as pointers: the crash at game address 0xDBA20270. The call passes the moby in
 *   a0, as the console does.
 */
#include <stdint.h>

#include "game_protos.h"
#include "openrac/guest.h"

/* Calls the callback with the moby in a0, when there is a callback. */
void func_L07_003B89C0(int moby, gaddr callback) {
    /* A moby without a callback calls nothing. */
    if (callback != 0u) {
        openrac_guest_call_a0(callback, (gaddr)(uint32_t)moby);
    }
}
