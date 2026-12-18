/*
 * System overview (header): Field layouts used by unit_001b6a50.cpp (YS::CHANGEFORM,
 *   YS::ACTION_FLYJUMP, YS::LEVELUP, YS::OBJCLSN). Offsets checked below; only the fields this unit
 *   touches are named.
 * Used by: src/anon/unit_001b6a50.cpp.
 * Types: YsChangeForm, YsChangeFormHolder, YsVtObj, YsPos4, YsJumpCtl, YsJumpObj, Ys177860Obj,
 *   YsLvupRec, YsClsnOwner, YsObjClsn.
 */
#ifndef UNIT_001B6A50_STRUCTS_HPP
#define UNIT_001B6A50_STRUCTS_HPP
// Field layouts used by unit_001b6a50.cpp (YS::CHANGEFORM, YS::ACTION_FLYJUMP, YS::LEVELUP, YS::OBJCLSN).
// Offsets checked below; only the fields this unit touches are named.
#include "../common/types.h"

#define U1B6A50_OFF(T, f) ((u32)&((T*)0)->f)
#define U1B6A50_CHECK(T, f, off) typedef char check_##T##_##f[(U1B6A50_OFF(T, f) == (off)) ? 1 : -1]

// Current change-form object (ys_changeform_instance).
struct YsChangeForm {
    u8 pad_0x0[0x14];
    u8* sheet;       // 0x14 YS::SHEET (YS__SHEET__add_hp / add_mp)
    u32 task;    // 0x18 passed to to_1025f8 on End
};
U1B6A50_CHECK(YsChangeForm, sheet, 0x14);
U1B6A50_CHECK(YsChangeForm, task, 0x18);

// Object whose word at +4 is a change-form object (func_001b6ca8 / func_001b6cc8).
struct YsChangeFormHolder {
    u32 field_0;     // 0x0
    u8* form;        // 0x4 passed to YS__CHANGEFORM__exec / cleanup
};
U1B6A50_CHECK(YsChangeFormHolder, form, 0x4);

// Something with a vtable (only the table pointer is used).
struct YsVtObj {
    u32* vt;         // 0x0
};

// x, y, z, w (what YS__OBJ__get_pos points at).
struct YsPos4 {
    f32 x, y, z, w;
};

// Control block at YS::OBJ+0x0c as seen by the fly-jump action.
struct YsJumpCtl {
    u32 field_0;     // 0x0
    u32 field_4;     // 0x4 copied into obj field_f0 on FLYJUMP start
};

// YS::OBJ as seen by YS::ACTION_FLYJUMP.
struct YsJumpObj {
    u8 pad_0x0[0xc];
    YsJumpCtl* ctl;  // 0x0c
    u8 pad_0x10[0xc0];
    f32 field_d0;    // 0xd0
    f32 field_d4;    // 0xd4
    u8 pad_0xd8[8];
    f32 start_height;    // 0xe0 height above ground at jump start
    u8 pad_0xe4[0xc];
    u32 field_f0;    // 0xf0
};
U1B6A50_CHECK(YsJumpObj, ctl, 0xc);
U1B6A50_CHECK(YsJumpObj, field_d0, 0xd0);
U1B6A50_CHECK(YsJumpObj, field_d4, 0xd4);
U1B6A50_CHECK(YsJumpObj, start_height, 0xe0);
U1B6A50_CHECK(YsJumpObj, field_f0, 0xf0);

// Object returned by func_00177860 (only the flag word at 0x0c is used here).
struct Ys177860Obj {
    u8 pad_0x0[0xc];
    u32 flags_c;     // 0x0c bit 0x00100000 blocks experience
};
U1B6A50_CHECK(Ys177860Obj, flags_c, 0xc);

// One 16-byte level-up record (YS__LEVELUP__Get returns a pointer to one).
struct YsLvupRec {
    u32 field_0;     // 0x0
    u8 field_4;      // 0x4
    u8 field_5;      // 0x5
    u8 field_6;      // 0x6
    u8 field_7;      // 0x7
    u16 item[4];     // 0x8 item ids given at this level (YS__ITEM__Get)
};
U1B6A50_CHECK(YsLvupRec, item, 0x8);

// YS::OBJ as seen by YS::OBJCLSN (only the push-out vector).
struct YsClsnOwner {
    u8 pad_0x0[0x870];
    f32 push[4];     // 0x870 push-out vector added by avoid / push_out
};
U1B6A50_CHECK(YsClsnOwner, push, 0x870);

// YS::OBJCLSN record (0x10 + n*0x20 bytes, made by func_001b7850): its owner object at +4.
struct YsObjClsn {
    u32 field_0;         // 0x0 set to 0 on creation
    YsClsnOwner* obj;    // 0x4 owner (YS__OBJ__is_heavy / get_weight)
    u32 field_8;         // 0x8
};
U1B6A50_CHECK(YsObjClsn, obj, 0x4);
U1B6A50_CHECK(YsObjClsn, field_8, 0x8);

#endif
