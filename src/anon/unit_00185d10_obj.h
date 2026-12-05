#ifndef UNIT_00185D10_OBJ_H
#define UNIT_00185D10_OBJ_H
// YS::BTLOBJ and YS::ACT layouts as seen through raw offsets in unit_00185d10.cpp.
// Only the fields that unit_00185d10.cpp touches are named; everything else is padding.
#include "../common/types.h"

#define YS_BTL_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define YS_BTL_CHECK(T, f, off) typedef char check_##T##_##f[(YS_BTL_OFFSETOF(T, f) == (off)) ? 1 : -1]

// Controller object at YsBtlObj.ctl.
struct YsBtlCtl {
    u32 vt;                // 0x0
    u32 field_4;           // 0x4
    u32 flags_8;           // 0x8
};

// YS::BTLOBJ (battle object: enemies and other fighters).
struct YsBtlObj {
    u32 vt;                // 0x000 vtable
    u8 pad_0x4[8];
    YsBtlCtl* ctl;         // 0x00c controller
    u8 pad_0x10[0x10];
    f32 dir[4];            // 0x020 vector (blow direction)
    u8 pad_0x30[0xc0 - 0x30];
    f32 field_c0[4];       // 0x0c0 vector (set by YS__OBJ__prepare_hop; [1] and [3] written apart)
    u8 pad_0xd0[0xf0 - 0xd0];
    f32 field_f0;          // 0x0f0 (calcLimitValue argument in YS::ACTION_HOP)
    f32 field_f4;          // 0x0f4 (scaled and added to dir[1] in YS::ACTION_HOP)
    u8 pad_0xf8[0x108 - 0xf8];
    u32 flags_108;         // 0x108
    u32 flags_10c;         // 0x10c
    u8 pad_0x110[0x120 - 0x110];
    f32 field_120;         // 0x120 upper limit of dir[1] in YS::ACTION_HOP
    u8 pad_0x124[0x12c - 0x124];
    u8* field_12c;         // 0x12c
    u8 pad_0x130[0x10];
    u32 motion[8];         // 0x140 motion sub-object (is_damage_motion)
    u32 flags_160;         // 0x160
    u8 pad_0x164[0x3b0 - 0x164];
    s32 field_3b0;         // 0x3b0 (set to 3 by the 0x350f28 class constructor)
    u8 pad_0x3b4[0x484 - 0x3b4];
    u8* field_484;         // 0x484
    u8 pad_0x488[4];
    u8* sheet;             // 0x48c YS::SHEET (add_hp / add_mp)
    u8 pad_0x490[0x88];
    u8 stop[0x70];         // 0x518 YS::STOP (is_star)
    u32 flags_588;         // 0x588
    u8 pad_0x58c[0x74];
    u32 flags_600;         // 0x600 (bits 3-6 set by the YS::FIELDOBJ constructor)
    u8 pad_0x604[0x1f4];
    u32 flags_7f8;         // 0x7f8
    u8 pad_0x7fc[0x1c];
    u32 field_818;         // 0x818
    u8 pad_0x81c[0xc];
    u32 field_828;         // 0x828
    u8 fade_82c[4];        // 0x82c YS::FADE sub-object (YS__FADE__start; size unknown)
    u8 pad_0x830[0x180];
    u8* field_9b0;         // 0x9b0 (cleared by win_wait_job_obj)
    u8 pad_0x9b4[0x40];
    u8 target[0x14];       // 0x9f4 YS::TARGET
    u8 attack[0x9c];       // 0xa08 YS::OBJ_ATTACK
    s32 field_aa4;         // 0xaa4
    s32 field_aa8;         // 0xaa8
    s32 field_aac;         // 0xaac (reset_tornado)
    u8 pad_0xab0[8];
    u32 field_ab8;         // 0xab8
    s32 field_abc[3];      // 0xabc
    s32 field_ac8;         // 0xac8
    s32 field_acc;         // 0xacc
    f32 hitback[4];        // 0xad0 hitback vector; [3] is its speed
    u8* hitmark;           // 0xae0 ryj::EFFECT (bind_hitmark)
    u8* field_ae4;         // 0xae4 another object (checked with YS__OBJ__is_exist)
    u8 pad_0xae8[8];
    u32 field_af0;         // 0xaf0 id saved by the lock-on code (Lockon::objId)
    u8 pad_0xaf4[0x4c];
    u8* lockon;            // 0xb40 YS::LOCKON
};
YS_BTL_CHECK(YsBtlObj, ctl, 0xc);
YS_BTL_CHECK(YsBtlObj, dir, 0x20);
YS_BTL_CHECK(YsBtlObj, field_c0, 0xc0);
YS_BTL_CHECK(YsBtlObj, field_f0, 0xf0);
YS_BTL_CHECK(YsBtlObj, flags_108, 0x108);
YS_BTL_CHECK(YsBtlObj, field_120, 0x120);
YS_BTL_CHECK(YsBtlObj, field_3b0, 0x3b0);
YS_BTL_CHECK(YsBtlObj, field_12c, 0x12c);
YS_BTL_CHECK(YsBtlObj, motion, 0x140);
YS_BTL_CHECK(YsBtlObj, flags_160, 0x160);
YS_BTL_CHECK(YsBtlObj, field_484, 0x484);
YS_BTL_CHECK(YsBtlObj, sheet, 0x48c);
YS_BTL_CHECK(YsBtlObj, stop, 0x518);
YS_BTL_CHECK(YsBtlObj, flags_588, 0x588);
YS_BTL_CHECK(YsBtlObj, flags_600, 0x600);
YS_BTL_CHECK(YsBtlObj, flags_7f8, 0x7f8);
YS_BTL_CHECK(YsBtlObj, fade_82c, 0x82c);
YS_BTL_CHECK(YsBtlObj, field_9b0, 0x9b0);
YS_BTL_CHECK(YsBtlObj, field_818, 0x818);
YS_BTL_CHECK(YsBtlObj, field_828, 0x828);
YS_BTL_CHECK(YsBtlObj, target, 0x9f4);
YS_BTL_CHECK(YsBtlObj, attack, 0xa08);
YS_BTL_CHECK(YsBtlObj, field_aa4, 0xaa4);
YS_BTL_CHECK(YsBtlObj, field_ab8, 0xab8);
YS_BTL_CHECK(YsBtlObj, field_abc, 0xabc);
YS_BTL_CHECK(YsBtlObj, field_af0, 0xaf0);
YS_BTL_CHECK(YsBtlObj, hitback, 0xad0);
YS_BTL_CHECK(YsBtlObj, hitmark, 0xae0);
YS_BTL_CHECK(YsBtlObj, field_ae4, 0xae4);
YS_BTL_CHECK(YsBtlObj, lockon, 0xb40);

#define YS_BTL(p) ((YsBtlObj*)(p))

// One YS::ACT queue entry.
struct YsActEnt {
    u32 id;                // 0x0
    u32 flags;             // 0x4 bit 0 set by child_push
};

// YS::ACT (action queue of a battle object).
struct YsAct {
    s32 rd;                // 0x00
    s32 wr;                // 0x04
    YsActEnt ent[16];      // 0x08
    u8* owner;             // 0x88 link record; word at +4 is the YsBtlObj
    u32 table;             // 0x8c
    u8* desc;              // 0x90
    u32 field_94;          // 0x94
    u32 field_98;          // 0x98
    u32 flags_9c;          // 0x9c
};
YS_BTL_CHECK(YsAct, ent, 0x8);
YS_BTL_CHECK(YsAct, owner, 0x88);
YS_BTL_CHECK(YsAct, desc, 0x90);
YS_BTL_CHECK(YsAct, field_98, 0x98);
YS_BTL_CHECK(YsAct, flags_9c, 0x9c);

#define YS_ACT(p) ((YsAct*)(p))

// Object at YsSheet.field_12c.
struct YsSheetSub12c {
    u8 pad_0x0[0x1c];
    f32 field_1c;          // 0x1c scaled by SHEET::mpdrive
};

// YS::SHEET (only what SHEET::mpdrive reads).
struct YsSheet {
    s32 field_0;           // 0x0 compared with field_4 (YS::SHEET full checks)
    s32 field_4;           // 0x4
    u8 pad_0x8[0x124];
    YsSheetSub12c* field_12c; // 0x12c
    u8 pad_0x130[0x50];
    s32 field_180;         // 0x180 (BTLOBJ::add_mp checks field_180 + n < 0)
    s32 field_184;         // 0x184 compared with field_180
    u8 pad_0x188[0x304];
    u32 field_48c;         // 0x48c passed to func_001a1d40
};
YS_BTL_CHECK(YsSheetSub12c, field_1c, 0x1c);
YS_BTL_CHECK(YsSheet, field_4, 0x4);
YS_BTL_CHECK(YsSheet, field_12c, 0x12c);
YS_BTL_CHECK(YsSheet, field_184, 0x184);
typedef char check_YsSheet_size[(sizeof(YsSheet) == 0x490) ? 1 : -1];
YS_BTL_CHECK(YsSheet, field_180, 0x180);
YS_BTL_CHECK(YsSheet, field_48c, 0x48c);

#define YS_SHEET(p) ((YsSheet*)(p))

// Link record at YsAct.owner.
struct YsActOwner {
    u32 field_0;           // 0x0
    u8* obj;               // 0x4 the YsBtlObj
};
YS_BTL_CHECK(YsActOwner, obj, 0x4);

// Record at YsAct.desc (partial view).
struct YsActDesc {
    u8 pad_0x0[0xa];
    u16 field_a;           // 0xa passed to act_owner_vm_syscallback
};
YS_BTL_CHECK(YsActDesc, field_a, 0xa);

// Record returned by YS::ACT::TABLE::search (partial view).
struct YsActTableEnt {
    u8 pad_0x0[0x14];
    union { u16 h; u32 w; } field_14;  // 0x14 passed to act_owner_vm_syscallback (as u16)
};
YS_BTL_CHECK(YsActTableEnt, field_14, 0x14);

// Damage message given to the YS::BTLOBJ exec_damage_* handlers (partial view).
struct YsDamageMsg {
    f32 dir[4];            // 0x00
    u8 pad_0x10[8];
    u32 flags;             // 0x18 bit 0 set once the damage motion is pushed
    u32 field_1c;          // 0x1c passed to YS::BTLOBJ::tornado
};
YS_BTL_CHECK(YsDamageMsg, flags, 0x18);
YS_BTL_CHECK(YsDamageMsg, field_1c, 0x1c);

// Player preference block behind ys_pref_player (partial view).
struct YsPrefPlayer {
    u8 pad_0x0[0x38];
    f32 field_38;          // 0x38 scales the hitback speed
};
YS_BTL_CHECK(YsPrefPlayer, field_38, 0x38);

#endif
