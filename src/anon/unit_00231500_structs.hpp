/*
 * System overview (header): Layouts used by the sa::EVENT handlers in unit_00231500.cpp. Names are
 *   by use where clear, otherwise by offset.
 * Used by: src/anon/unit_00231500.cpp.
 * Types: EvCmdBU, EvCmdVoice, EvMotionWk.
 */
// Layouts used by the sa::EVENT handlers in unit_00231500.cpp.
// Names are by use where clear, otherwise by offset.
#ifndef UNIT_00231500_STRUCTS_HPP
#define UNIT_00231500_STRUCTS_HPP
#include "../common/types.h"
#include "unit_0022d358_structs.hpp"  // EvCmd, EvCmdU
#include <stddef.h>

#define U231500_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
#define U231500_SIZE(T, n) typedef char check_size_##T[(sizeof(T) == (n)) ? 1 : -1]

// Command with an unsigned byte at 0x6 (set_bin_seq_bgse: 0 = background SE silent).
struct EvCmdBU {
    u8 pad_0[4];
    s16 start_id;   // 0x4
    u8 arg_6;       // 0x6
};
U231500_CHECK(EvCmdBU, start_id, 0x4);
U231500_CHECK(EvCmdBU, arg_6, 0x6);

// Voice command: two SOUND__voicePlay arguments and the event name compared by isTTPacheVoicePlay.
struct EvCmdVoice {
    u8 pad_0[0x14];
    u32 voice_a;    // 0x14, first SOUND__voicePlay argument
    u8 pad_18[4];
    u32 voice_b;    // 0x1c, second SOUND__voicePlay argument
    u8 pad_20[0x10];
    char name[24];  // 0x30
};
U231500_CHECK(EvCmdVoice, voice_a, 0x14);
U231500_CHECK(EvCmdVoice, voice_b, 0x1c);
U231500_CHECK(EvCmdVoice, name, 0x30);

// One of the 64 motion control work slots (64 bytes each); kind is -1 when free.
struct EvMotionWk {
    s32 kind;       // 0x0
    u32 id;         // 0x4, owner id
    u8 pad_8[0x38];
};
U231500_CHECK(EvMotionWk, id, 0x4);
U231500_SIZE(EvMotionWk, 64);

#endif
