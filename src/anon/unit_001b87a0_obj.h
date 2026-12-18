/*
 * Game objects and records used by the world flag and object task code. U1b87a0Obj is a YS::OBJ on
 * ys_obj_list (only the touched fields, such as the Drive form id); U1b87a0WorldFlag is a
 * YS::WORLDFLAG record with the offset of its code; U1b87a0ItemEntry is an item table entry with
 * its message id. Used by unit_001b87a0.cpp, unit_001b6a50.cpp and unit_001d4f40.cpp.
 */
#ifndef UNIT_001B87A0_OBJ_H
#define UNIT_001B87A0_OBJ_H
// Fields of a YS::OBJ (any object on the ys_obj_list list) as used in unit_001b87a0.cpp.
// Only the fields this unit touches are named; the rest is padding.
#include "../global/task.h"
#include "../common/types.h"
#include "../yasui/libys/obj_obj.h"
#include "../yasui/libys/commandelem_obj.h"
#include <stddef.h>

#define U1B87A0_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

struct U1b87a0Obj : YsObj {
    u8 pad_0x9b4[0x19c];
    s32 form_id;              // 0xb50 drive form: key for YS__SAVERAM_BATTLE__get_formram; 1 Brave check, 2/5 Wisdom/Final checks, 4 Master
    u8 pad_0xb54[0x1c];
    s32 field_b70;            // 0xb70
};
U1B87A0_CHECK(U1b87a0Obj, form_id, 0xb50);
U1B87A0_CHECK(U1b87a0Obj, field_b70, 0xb70);

// YS::WORLDFLAG record passed to YS__WORLDFLAG__exec.
struct U1b87a0WorldFlag {
    u8 pad_0x0[0xc];
    s32 code_ofs;             // 0x0c offset of its code from progress_wldf (0 = none)
};
U1B87A0_CHECK(U1b87a0WorldFlag, code_ofs, 0xc);

// Item table entry (YS__ITEM_TABLE__Get).
struct U1b87a0ItemEntry {
    u8 pad_0x0[0x8];
    u16 message_id;           // 0x08 passed to YS__MESSAGE__Get (message lookup)
    u8 pad_0xa[0x6];
    u16 command_id;           // 0x10 passed to YS__COMMAND_ELEM__Get
};
U1B87A0_CHECK(U1b87a0ItemEntry, message_id, 0x8);
U1B87A0_CHECK(U1b87a0ItemEntry, command_id, 0x10);


// Record read by func_001b8fd8 (s8 at 0x6; -1 and 4 give 0).
struct U1b87a0Rec8fd8 {
    u8 pad_0x0[6];
    s8 field_6;               // 0x06
};
U1B87A0_CHECK(U1b87a0Rec8fd8, field_6, 0x6);

// Record read by halfword_table_3948: field_26 indexes a halfword table at save_data + 0x3948.
struct U1b87a0Rec90a8 {
    u8 pad_0x0[0x26];
    u16 field_26;             // 0x26
};
U1B87A0_CHECK(U1b87a0Rec90a8, field_26, 0x26);

#endif
