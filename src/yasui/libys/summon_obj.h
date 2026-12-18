/*
 * System overview: summons as summon.cpp sees them, field layout only.
 * What it models: the summon object (YsSumObj, shared with the player layout) and its effect
 * handle, the summon parameter record (appear waits with and without the event), the summon
 * table entry (model id) and the global summon id and form (YsSumGlobal).
 * Connections: code in summon.cpp.
 */
#pragma once

#include "../../global/task.h"
#include "../../common/types.h"
#include "obj_obj.h"
#include "party_obj.h"
#include "sheet_obj.h"

// Layouts as summon.cpp sees them. Only the fields summon.cpp touches are named.

// A party / friend object: the summon objects (ys_summon_objs, 0xd00 bytes) and the player
// (func_001d14a0, ys_player) share this layout.
struct YsSumObj : YsObj {
    u8 pad_0x9b4[0x1b4];
    u32 effect;              // 0xb68 handle passed to func_001dc920 / func_001dc840, then cleared
    u8 pad_0xb6c[0x194];
};
YS_CHECK_OFFSET(YsSumObj, effect, 0xb68);
typedef char check_YsSumObj_size[(sizeof(YsSumObj) == 0xd00) ? 1 : -1];

// Float parameter block at *ys_pref_player.
struct YsSumParam {
    u8 pad_0x0[0x68];
    f32 drive_per_damage;               // 0x68 drive time per point of damage
    u8 pad_0x6c[0x18];
    f32 wait_event;             // 0x84 appear wait when the summon event plays
    f32 wait_skip;              // 0x88 appear wait when it is skipped
};
YS_CHECK_OFFSET(YsSumParam, drive_per_damage, 0x68);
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


// The summon bytes of the global block save_data.
struct YsSumGlobal {
    u8 pad_0x0[0x3525];
    u8 summon_id;               // 0x3525
    u8 field_3526;              // 0x3526
    u8 summon_form;              // 0x3527 Tinker Bell present / Genie form
};
YS_CHECK_OFFSET(YsSumGlobal, summon_id, 0x3525);
YS_CHECK_OFFSET(YsSumGlobal, summon_form, 0x3527);
