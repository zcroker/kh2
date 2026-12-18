/*
 * System overview (header): Structs for src/anon/unit_001abb28.cpp (YS windows and their parts).
 * Used by: src/anon/unit_001abb28.cpp.
 * Types: YsPadState.
 */
// Structs for src/anon/unit_001abb28.cpp (YS windows and their parts).
#ifndef UNIT_001ABB28_STRUCTS_HPP
#define UNIT_001ABB28_STRUCTS_HPP
#include "../common/types.h"
#include <stddef.h>
#include "../ishi/sequence_obj.h"
#include "../yasui/libys/window_obj.h"

#define U1ABB_CHECK(T, f, off) typedef char check_u1abb_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
#define U1ABB_SIZE(T, n) typedef char check_u1abb_##T##_size[(sizeof(T) == (n)) ? 1 : -1]

// The window classes (YsCursor ... YsWindowObj2d) live in src/yasui/libys/window_obj.h.

// Pad state passed to YS::TURNPAGE::exec / YS::CURSOR::exec.
struct YsPadState {
    u64 field_0;         // 0x00
    u64 trig;            // 0x08 (newly pressed buttons)
};
U1ABB_CHECK(YsPadState, trig, 0x08);

#endif
