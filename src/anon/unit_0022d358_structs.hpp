// Layouts used by the sa::EVENT bin-command handlers in unit_0022d358.cpp.
// Names are by use where clear, otherwise by offset.
#ifndef UNIT_0022D358_STRUCTS_HPP
#define UNIT_0022D358_STRUCTS_HPP
#include "../common/types.h"
#include <stddef.h>

#define U22D358_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
#define U22D358_SIZE(T, n) typedef char check_size_##T[(sizeof(T) == (n)) ? 1 : -1]

// Event bin command, signed view. start_id goes to sa__EVENT__checkStart / isJumpMode.
struct EvCmd {
    u8 pad_0[4];
    s16 start_id;   // 0x4
    s16 arg_6;      // 0x6
    s16 arg_8;      // 0x8
    s16 arg_a;      // 0xa
};
U22D358_CHECK(EvCmd, start_id, 0x4);
U22D358_CHECK(EvCmd, arg_6, 0x6);
U22D358_CHECK(EvCmd, arg_8, 0x8);
U22D358_CHECK(EvCmd, arg_a, 0xa);

// Same command header read as unsigned halves.
struct EvCmdU {
    u8 pad_0[4];
    u16 start_id;   // 0x4
    u16 arg_6;      // 0x6
    u16 arg_8;      // 0x8
};
U22D358_CHECK(EvCmdU, start_id, 0x4);
U22D358_CHECK(EvCmdU, arg_8, 0x8);

// Command with byte arguments (set_bin_bg_grupe, func_0022f280).
struct EvCmdB {
    u8 pad_0[4];
    s16 start_id;   // 0x4
    s8 arg_6;       // 0x6
    s8 arg_7;       // 0x7
    u16 arg_8;      // 0x8
    s8 arg_a;       // 0xa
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
    u16 start_id;   // 0x26
};
U22D358_CHECK(EvCmdPosi, entry_id, 0x24);
U22D358_CHECK(EvCmdPosi, start_id, 0x26);

// set_scale_seq command: floats at 0x8/0xc read through func_00227c78.
struct EvCmdScale {
    u8 pad_0[4];
    s16 start_id;   // 0x4
    s16 entry_id;   // 0x6
    u8 pad_8[8];
    s16 field_10;   // 0x10, lerp time (doubled)
    s16 which;      // 0x12, scale axis selector
};
U22D358_CHECK(EvCmdScale, field_10, 0x10);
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
    u32 flags_108;      // 0x108
    u32 flags_10c;      // 0x10c
    u8 pad_110[0x478];
    u32 flags_588;      // 0x588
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

// Task made by the scale/turn handlers (func_00102c18 / field_create_task).
struct EvObjTask {
    u8 pad_0[4];
    union {
        u32 obj;        // 0x4, target actor
        s32 arg;        // 0x4, read-work index (event_free_read_wk_task)
    };
    u32 work;           // 0x8, allocated lerp/turn work
    s32 which;          // 0xc, scale axis selector
    u8 pad_10[0x20];
    u32 finalizer;      // 0x30
};
U22D358_CHECK(EvObjTask, obj, 0x4);
U22D358_CHECK(EvObjTask, work, 0x8);
U22D358_CHECK(EvObjTask, which, 0xc);
U22D358_CHECK(EvObjTask, finalizer, 0x30);

// Event effect (event_effect_is_alive): a PAX group handle and the group list it is searched in.
struct EvEffect {
    u8 pad_0[0xc];
    u32 group;          // 0xc, compared with each group of the list
    u8 groups[4];       // 0x10, list walked by ryj__PAX__each_group
};
U22D358_CHECK(EvEffect, group, 0xc);
U22D358_CHECK(EvEffect, groups, 0x10);

#endif
