#ifndef UNIT_00171E58_OBJ_H
#define UNIT_00171E58_OBJ_H
// YS::OBJ layout as seen through raw offsets in unit_00171e58.cpp (script trap functions).
// Trap arguments carry an object reference (YsTrapRef) whose second word is the object.
// Only fields that unit_00171e58.cpp touches are named; everything else is padding.
#include "../common/types.h"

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
struct YsTrapCommand {
    u8 pad_0x0[0x20];
    u32 flags_20;          // 0x20
    u8 pad_0x24[0xa1e - 0x24];
    u16 field_a1e;         // 0xa1e
};

// Motion sub-object embedded at 0x140 (YS__MOTION__start_2 / capture).
struct YsTrapMotion {
    u32 field_0;           // 0x00
    u32 field_4;           // 0x04
    u8 pad_0x8[0x18 - 0x8];
};

struct YsTrapObj {
    void** vt;             // 0x000
    u8 pad_0x4[0xc - 0x4];
    YsTrapCtl* ctl;        // 0x00c
    u8 pad_0x10[0x80 - 0x10];
    u8 pax_80[0x80];       // 0x080 passed to ryj__PAX__kill_all
    s32 field_100;         // 0x100
    s32 field_104;         // 0x104
    u32 flags_108;         // 0x108 bit set (set/clr/get)
    u8 pad_0x10c[0x110 - 0x10c];
    u8 field_110[0x30];    // 0x110 address returned by a trap
    YsTrapMotion motion;   // 0x140
    s32 field_158;         // 0x158
    u8 pad_0x15c[0x160 - 0x15c];
    u32 flags_160;         // 0x160
    u8 pad_0x164[0x170 - 0x164];
    f32 field_170;         // 0x170
    u8 pad_0x174[0x234 - 0x174];
    f32 field_234;         // 0x234
    u8 flags_238;          // 0x238 bit array
    u8 flags_239;          // 0x239 bit array
    u8 pad_0x23a[0x300 - 0x23a];
    u8 field_300[0x114];   // 0x300 passed to ys_act_add_shout
    u8 field_414[0x68];    // 0x414 passed to func_0019f* helpers
    u8 coll_flag_47c[8];   // 0x47c passed to YS__COLLISION_FLAG__enable
    u32 field_484;         // 0x484
    u8 pad_0x488[0x48c - 0x488];
    s32 field_48c;         // 0x48c
    u8 pad_0x490[0x4a0 - 0x490];
    u8 lookat_4a0[0x160];  // 0x4a0 passed to YS__LOOKAT__start
    u32 field_600;         // 0x600 bits 3-6 written by a trap
    u8 pad_0x604[0x670 - 0x604];
    u32 model_670;         // 0x670 passed to kn__ModelObj__resetStealth
    u8 pad_0x674[0x768 - 0x674];
    u32 flags_768;         // 0x768
    u8 pad_0x76c[0x7f8 - 0x76c];
    u32 flags_7f8;         // 0x7f8
    u8 pad_0x7fc[0x818 - 0x7fc];
    YsTrapSub818* field_818; // 0x818
    u8 pad_0x81c[0x850 - 0x81c];
    u8 field_850[0x10];    // 0x850 quadword
    u8 field_860[0x68];    // 0x860
    u8 fade_8c8[0x200];    // 0x8c8 passed to YS__FADE__start
    s32 field_ac8;         // 0xac8
    u8 pad_0xacc[0xaf8 - 0xacc];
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

YS_TRAP_CHECK(YsTrapObj, ctl, 0xc);
YS_TRAP_CHECK(YsTrapObj, pax_80, 0x80);
YS_TRAP_CHECK(YsTrapObj, field_100, 0x100);
YS_TRAP_CHECK(YsTrapObj, flags_108, 0x108);
YS_TRAP_CHECK(YsTrapObj, field_110, 0x110);
YS_TRAP_CHECK(YsTrapObj, motion, 0x140);
YS_TRAP_CHECK(YsTrapObj, field_158, 0x158);
YS_TRAP_CHECK(YsTrapObj, flags_160, 0x160);
YS_TRAP_CHECK(YsTrapObj, field_170, 0x170);
YS_TRAP_CHECK(YsTrapObj, field_234, 0x234);
YS_TRAP_CHECK(YsTrapObj, flags_239, 0x239);
YS_TRAP_CHECK(YsTrapObj, field_300, 0x300);
YS_TRAP_CHECK(YsTrapObj, field_414, 0x414);
YS_TRAP_CHECK(YsTrapObj, coll_flag_47c, 0x47c);
YS_TRAP_CHECK(YsTrapObj, field_484, 0x484);
YS_TRAP_CHECK(YsTrapObj, field_48c, 0x48c);
YS_TRAP_CHECK(YsTrapObj, lookat_4a0, 0x4a0);
YS_TRAP_CHECK(YsTrapObj, field_600, 0x600);
YS_TRAP_CHECK(YsTrapObj, model_670, 0x670);
YS_TRAP_CHECK(YsTrapObj, flags_768, 0x768);
YS_TRAP_CHECK(YsTrapObj, flags_7f8, 0x7f8);
YS_TRAP_CHECK(YsTrapObj, field_818, 0x818);
YS_TRAP_CHECK(YsTrapObj, field_850, 0x850);
YS_TRAP_CHECK(YsTrapObj, field_860, 0x860);
YS_TRAP_CHECK(YsTrapObj, fade_8c8, 0x8c8);
YS_TRAP_CHECK(YsTrapObj, field_ac8, 0xac8);
YS_TRAP_CHECK(YsTrapObj, field_af8, 0xaf8);
YS_TRAP_CHECK(YsTrapObj, field_b3c, 0xb3c);
YS_TRAP_CHECK(YsTrapObj, command, 0xb44);
YS_TRAP_CHECK(YsTrapMotion, field_4, 0x4);
YS_TRAP_CHECK(YsTrapCommand, flags_20, 0x20);
YS_TRAP_CHECK(YsTrapCommand, field_a1e, 0xa1e);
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
    f32 field_8;           // 0x08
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
