#pragma once

#include "../../common/types.h"
#include "party_obj.h"

// Layouts as summon.cpp sees them. Only the fields summon.cpp touches are named.

// A party / friend object: the summon objects (D_01d49960, 0xd00 bytes) and the player
// (func_001d14a0, ys_player) share this layout.
struct YsSumObj {
    u32 vt;                     // 0x000 vtable (D_00351e18 for a summon object)
    u8 pad_0x4[0x7c];
    u8 field_80[0x18];          // 0x080 sub-object copied from the first summon (func_001e02a0)
    s32 field_98;               // 0x098
    u8 pad_0x9c[0x6c];
    u32 flags_108;              // 0x108
    u8 pad_0x10c[0x34];
    u8 motion_140[0x1c0];       // 0x140 motion sub-object (YS__MOTION__start_2, func_0017f5e0)
    u8 field_300[0x18c];        // 0x300 sub-object that takes the "appear" / "leave" names
    u8* sheet;                  // 0x48c YS::SHEET
    u8 pad_0x490[0xf8];
    u32 flags_588;              // 0x588
    u8 pad_0x58c[0x1dc];
    u32 flags_768;              // 0x768
    u8 pad_0x76c[0xa4];
    u32 field_810;              // 0x810 non-zero: no summon event
    u8 pad_0x814[0x354];
    u32 field_b68;              // 0xb68 handle passed to func_001dc920 / func_001dc840, then cleared
    u8 pad_0xb6c[0x194];
};
YS_CHECK_OFFSET(YsSumObj, field_80, 0x80);
YS_CHECK_OFFSET(YsSumObj, field_98, 0x98);
YS_CHECK_OFFSET(YsSumObj, flags_108, 0x108);
YS_CHECK_OFFSET(YsSumObj, motion_140, 0x140);
YS_CHECK_OFFSET(YsSumObj, field_300, 0x300);
YS_CHECK_OFFSET(YsSumObj, sheet, 0x48c);
YS_CHECK_OFFSET(YsSumObj, flags_588, 0x588);
YS_CHECK_OFFSET(YsSumObj, flags_768, 0x768);
YS_CHECK_OFFSET(YsSumObj, field_810, 0x810);
YS_CHECK_OFFSET(YsSumObj, field_b68, 0xb68);
typedef char check_YsSumObj_size[(sizeof(YsSumObj) == 0xd00) ? 1 : -1];

// YS::SHEET as add_hp reads it.
struct YsSumSheet {
    u8 pad_0x0[4];
    s32 field_4;                // 0x04 returned by add_hp; divisor of the drive time
};
YS_CHECK_OFFSET(YsSumSheet, field_4, 0x4);

// Float parameter block at *ys_pref_player.
struct YsSumParam {
    u8 pad_0x0[0x68];
    f32 field_68;               // 0x68 drive time per point of damage
    u8 pad_0x6c[0x18];
    f32 wait_event;             // 0x84 appear wait when the summon event plays
    f32 wait_skip;              // 0x88 appear wait when it is skipped
};
YS_CHECK_OFFSET(YsSumParam, field_68, 0x68);
YS_CHECK_OFFSET(YsSumParam, wait_event, 0x84);
YS_CHECK_OFFSET(YsSumParam, wait_skip, 0x88);

// A summon table entry (YS__SUMMON_TABLE__Get, func_001d6d88).
struct YsSumEntry {
    u8 pad_0x0[4];
    u32 model;                  // 0x04 passed to func_0016e920 for the summon object's model
    u8 pad_0x8[4];
    u16 field_c;                // 0x0c
};
YS_CHECK_OFFSET(YsSumEntry, model, 0x4);
YS_CHECK_OFFSET(YsSumEntry, field_c, 0xc);

// A task thread (TASK_MANAGER__create_thread).
struct YsSumTask {
    u8 pad_0x0[0x30];
    void* end_hook;             // 0x30 called when the thread ends
};
YS_CHECK_OFFSET(YsSumTask, end_hook, 0x30);

// The summon bytes of the global block save_data.
struct YsSumGlobal {
    u8 pad_0x0[0x3525];
    u8 summon_id;               // 0x3525
    u8 field_3526;              // 0x3526
    u8 field_3527;              // 0x3527 Tinker Bell present / Genie form
};
YS_CHECK_OFFSET(YsSumGlobal, summon_id, 0x3525);
YS_CHECK_OFFSET(YsSumGlobal, field_3527, 0x3527);
