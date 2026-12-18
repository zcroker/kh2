/*
 * System overview (header): Layouts used by the sa::EVENT bin-command handlers in
 *   unit_0022d358.cpp. Names are by use where clear, otherwise by offset.
 * Used by: src/anon/unit_0022d358.cpp.
 * Types: EvCmd, EvCmdU, EvCmdB, EvCmdPosi, EvCmdScale, EvEntryWork, EvActor, EvEffect.
 */
// Layouts used by the sa::EVENT bin-command handlers in unit_0022d358.cpp.
// Names are by use where clear, otherwise by offset.
#ifndef UNIT_0022D358_STRUCTS_HPP
#define UNIT_0022D358_STRUCTS_HPP
#include "../global/task.h"
#include "../common/types.h"
#include <stddef.h>

#define U22D358_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
#define U22D358_SIZE(T, n) typedef char check_size_##T[(sizeof(T) == (n)) ? 1 : -1]

// Event bin command, signed view. start_id goes to sa__EVENT__checkStart / isJumpMode.
struct EvCmd {
    u8 pad_0[4];
    s16 start_id;   // 0x4 event frame the command fires on (checked by sa__EVENT__checkStart)
    s16 arg_6;      // 0x6 first argument, often an actor entry index for func_00227d10
    s16 arg_8;      // 0x8 second argument (entry index or value, per command)
    s16 arg_a;      // 0xa third argument (a flag or a time halved in frames)
};
U22D358_CHECK(EvCmd, start_id, 0x4);
U22D358_CHECK(EvCmd, arg_6, 0x6);
U22D358_CHECK(EvCmd, arg_8, 0x8);
U22D358_CHECK(EvCmd, arg_a, 0xa);

// Same command header read as unsigned halves.
struct EvCmdU {
    u8 pad_0[4];
    u16 start_id;   // 0x4 event frame the command fires on, unsigned view
    u16 arg_6;      // 0x6 first argument, unsigned view (e.g. a frame count read as float)
    u16 arg_8;      // 0x8 second argument, unsigned view
};
U22D358_CHECK(EvCmdU, start_id, 0x4);
U22D358_CHECK(EvCmdU, arg_8, 0x8);

// Command with byte arguments (set_bin_bg_grupe, func_0022f280).
struct EvCmdB {
    u8 pad_0[4];
    s16 start_id;   // 0x4 event frame the command fires on
    s8 arg_6;       // 0x6 byte argument (BG group id passed to func_0015ee10/90)
    s8 arg_7;       // 0x7 byte argument, 0 picks the func_0015ee10 path
    u16 arg_8;      // 0x8 halfword argument
    s8 arg_a;       // 0xa byte argument
};
U22D358_CHECK(EvCmdB, arg_6, 0x6);
U22D358_CHECK(EvCmdB, arg_7, 0x7);
U22D358_CHECK(EvCmdB, arg_8, 0x8);
U22D358_CHECK(EvCmdB, arg_a, 0xa);

// set_bin_seq_posi command (start id at 0x26, match id at 0x24).
struct EvCmdPosi {
    u8 pad_0[4];
    s16 field_4;    // 0x4
    u8 pad_6[0x1e];
    s16 entry_id;   // 0x24, compared with EvEntryWork id
    u16 start_id;   // 0x26 event frame the command fires on
};
U22D358_CHECK(EvCmdPosi, entry_id, 0x24);
U22D358_CHECK(EvCmdPosi, start_id, 0x26);

// set_scale_seq command: floats at 0x8/0xc read through func_00227c78.
struct EvCmdScale {
    u8 pad_0[4];
    s16 start_id;   // 0x4 event frame the command fires on
    s16 entry_id;   // 0x6 actor entry index of the target
    u8 pad_8[8];
    s16 lerp_time;   // 0x10, lerp time (doubled)
    s16 which;      // 0x12, scale axis selector
};
U22D358_CHECK(EvCmdScale, lerp_time, 0x10);
U22D358_CHECK(EvCmdScale, which, 0x12);

// One of the 96 actor entries at sa_event_entry_pool (40 bytes), as returned by func_00227d10.
struct EvEntryWork {
    s32 field_0;
    s32 id;         // 0x4
    u32 obj;        // 0x8, actor object (checked with YS__OBJ__is_valid)
    u8 pad_c[0x1c];
};
U22D358_CHECK(EvEntryWork, obj, 0x8);
U22D358_SIZE(EvEntryWork, 40);

// Actor object fields touched by the event handlers.
struct EvActor {
    u8 pad_0[0x30];
    f32 scale[3];       // 0x30, written by sa__EVENT__setScale
    u8 pad_3c[0xcc];
    u32 flags_108;      // 0x108 actor flags, set or cleared by the show/hide command depending on arg_a
    u32 flags_10c;      // 0x10c actor flags, set or cleared by the event command depending on arg_a
    u8 pad_110[0x478];
    u32 flags_588;      // 0x588 actor flags (more state bits)
    u8 pad_58c[0xe4];
    u32 model;          // 0x670, passed to kn__ModelObj__setDisplayFlag
    u8 pad_674[0x254];
    u8 fade[0xe0];      // 0x8c8, passed to YS__FADE__start
    f32 field_9a8;      // 0x9a8
};
U22D358_CHECK(EvActor, scale, 0x30);
U22D358_CHECK(EvActor, flags_108, 0x108);
U22D358_CHECK(EvActor, flags_10c, 0x10c);
U22D358_CHECK(EvActor, flags_588, 0x588);
U22D358_CHECK(EvActor, model, 0x670);
U22D358_CHECK(EvActor, fade, 0x8c8);
U22D358_CHECK(EvActor, field_9a8, 0x9a8);

// Event effect (event_effect_is_alive): a PAX group handle and the group list it is searched in.
struct EvEffect {
    u8 pad_0[0xc];
    u32 group;          // 0xc, compared with each group of the list
    u8 groups[4];       // 0x10, list walked by ryj__PAX__each_group
};
U22D358_CHECK(EvEffect, group, 0xc);
U22D358_CHECK(EvEffect, groups, 0x10);

#endif
