/*
 * System overview (header): YS::OBJ layout as seen through raw offsets in unit_00171e58.cpp (script
 *   trap functions). Trap arguments carry an object reference (YsTrapRef) whose second word is the
 *   object. Only fields that unit_00171e58.cpp touches are named.
 * Used by: src/anon/unit_00171e58.cpp.
 * Types: YsTrapCtl, YsTrapSub818Rec, YsTrapSub818, YsTrapObj, YsTrapRef, YsTrapUnk174b48,
 *   YsTrapUnk175130, YsTrapBeltTask, YsTrapListEntry, YsTrapSignalHook.
 */
#ifndef UNIT_00171E58_OBJ_H
#define UNIT_00171E58_OBJ_H
// YS::OBJ layout as seen through raw offsets in unit_00171e58.cpp (script trap functions).
// Trap arguments carry an object reference (YsTrapRef) whose second word is the object.
// Only fields that unit_00171e58.cpp touches are named; everything else is padding.
#include "../common/types.h"
#include "../yasui/libys/obj_obj.h"
#include "../yasui/libys/playercommand_obj.h"

#define YS_TRAP_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define YS_TRAP_CHECK(T, f, off) typedef char check_##T##_##f[(YS_TRAP_OFFSETOF(T, f) == (off)) ? 1 : -1]

// Controller object at YsTrapObj.ctl (0x0c); called through its vtable.
struct YsTrapCtl {
    void** vt;             // 0x00
    s32 field_4;           // 0x04
    u32 flags_8;           // 0x08 bit 0 = busy
};

// Object at YsTrapObj.field_818.
struct YsTrapSub818Rec {
    u16 field_0;           // 0x00
    u16 field_2;           // 0x02
};
struct YsTrapSub818 {
    u32 field_0;           // 0x00
    u32 flags_4;           // 0x04
    YsTrapSub818Rec* field_8; // 0x08
};

// Object at YsTrapObj.command (0xb44), passed to YS__PLAYER_COMMAND__override.
typedef YsPlayerCommand YsTrapCommand;  // YS::PLAYER_COMMAND (playercommand_obj.h)

struct YsTrapObj : YsObj {
    u8 pad_0x9b4[0x114];
    s32 field_ac8;         // 0xac8
    u8 pad_0xacc[0x2c];
    s32 field_af8[17];     // 0xaf8 indexed by a trap argument
    u32 field_b3c;         // 0xb3c
    u32 field_b40;         // 0xb40
    YsTrapCommand* command; // 0xb44
};

// What a trap's object argument points at.
struct YsTrapRef {
    u32 field_0;           // 0x00
    YsTrapObj* obj;        // 0x04
};

YS_TRAP_CHECK(YsTrapObj, field_ac8, 0xac8);
YS_TRAP_CHECK(YsTrapObj, field_af8, 0xaf8);
YS_TRAP_CHECK(YsTrapObj, field_b3c, 0xb3c);
YS_TRAP_CHECK(YsTrapObj, command, 0xb44);
YS_TRAP_CHECK(YsTrapSub818, field_8, 0x8);
YS_TRAP_CHECK(YsTrapRef, obj, 0x4);
// Object behind the first argument of the setters at 0x174b48-0x174b78 (type not known).
struct YsTrapUnk174b48 {
    u8 pad_0x0[0x18];
    f32 field_18;          // 0x18
    f32 field_1c;          // 0x1c
    f32 field_20;          // 0x20
    f32 field_24;          // 0x24
};
YS_TRAP_CHECK(YsTrapUnk174b48, field_18, 0x18);

// Object behind the first argument of the traps at 0x175130-0x175160 (type not known).
struct YsTrapUnk175130 {
    u8 pad_0x0[0x1c4];
    f32 field_1c4;         // 0x1c4
    f32 field_1c8;         // 0x1c8
    u8 pad_0x1cc[0x24c - 0x1cc];
    u8 field_24c;          // 0x24c
};
YS_TRAP_CHECK(YsTrapUnk175130, field_1c4, 0x1c4);
YS_TRAP_CHECK(YsTrapUnk175130, field_24c, 0x24c);

// Task made by func_00173450 (func_00102c18 with YS__trap_bg_set_belt_conveyor_task).
struct YsTrapBeltTask {
    u32 field_0;           // 0x00
    s32 count;             // 0x04 counted down by YS__trap_bg_set_uvscroll_speed_task
    f32 anim_speed;           // 0x08
    f32 field_c;           // 0x0c
    f32 field_10;          // 0x10
};
YS_TRAP_CHECK(YsTrapBeltTask, field_10, 0x10);

// Entry returned by obj_list_insert (func_00173c70 sets the word at 0x24).
struct YsTrapListEntry {
    u8 pad_0x0[0x24];
    u32 field_24;          // 0x24
};
YS_TRAP_CHECK(YsTrapListEntry, field_24, 0x24);

// Record returned by signal_hook_get_or_add (func_001740b8 sets the byte at 0x30).
struct YsTrapSignalHook {
    u8 pad_0x0[0x30];
    u8 field_30;           // 0x30
};
YS_TRAP_CHECK(YsTrapSignalHook, field_30, 0x30);

#endif
