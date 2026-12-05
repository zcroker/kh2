#pragma once
// Object layouts seen through raw offsets in unit_001b2780.cpp (carpet actions, BTLNPC/PIERROT,
// YS::LIMIT, CHANGEIN, CHANGEFORM). Only the fields this unit touches are named; the rest is padding.
#include <stddef.h>
#include "../common/types.h"

#define U1B_CHECK(T, f, off) typedef char check_u1b_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// YS::OBJ / BTLOBJ / PIERROT game object (same base as YsPartyObj in yasui/libys/party_obj.h).
struct YsU1bObj {
    u32 vt;                  // 0x000
    u8 pad_0x4[8];
    u8* field_c;             // 0x00c object data; word [1] is the kind (0x17 checked)
    u8 pad_0x10[0x70];
    u8 pax_80[0x60];         // 0x080 ryj::PAX (YS__LIMIT__GetPax)
    f32 field_e0;            // 0x0e0
    u8 pad_0xe4[0xc];
    f32 field_f0;            // 0x0f0
    u8 pad_0xf4[0xc];
    u32 field_100;           // 0x100
    u32 field_104;           // 0x104
    u32 flags_108;           // 0x108
    u32 flags_10c;           // 0x10c
    u8 pad_0x110[0x30];
    u8 motion_140[0x28];     // 0x140 motion sub-object (YS__MOTION__start_2)
    u32 flags_168;           // 0x168
    u8 pad_0x16c[0x300 - 0x16c];
    u8 act_300[0xb0];        // 0x300 YS::ACT
    u32 field_3b0;           // 0x3b0 (1 for BTLNPC)
    u8 pad_0x3b4[0x484 - 0x3b4];
    u32 vm;                  // 0x484 YS::VM handle (callbacks)
    u8 pad_0x488[4];
    u8* sheet;               // 0x48c YS::SHEET
    u8 pad_0x490[0x514 - 0x490];
    u8 field_514;            // 0x514
    u8 pad_0x515[0x588 - 0x515];
    u32 flags_588;           // 0x588
    u32 flags_58c;           // 0x58c
    u8 pad_0x590[0x600 - 0x590];
    u32 flags_600;           // 0x600
    u8 pad_0x604[0x7ac - 0x604];
    s32 field_7ac;           // 0x7ac
    u8 pad_0x7b0[0x7f8 - 0x7b0];
    u32 flags_7f8;           // 0x7f8
    u8 field_7fc;            // 0x7fc damage se counter
    u8 pad_0x7fd[0x82c - 0x7fd];
    u8 fade_82c[0x188];      // 0x82c YS::FADE
    u8* field_9b4;           // 0x9b4 (s16 at +2 is a se id)
    u8 pad_0x9b8[0x9f4 - 0x9b8];
    u8 field_9f4[0xc8];      // 0x9f4 sub-object passed to YS__TARGET__search_by_kind
    u32 mask_abc[3];         // 0xabc on, set, off
    u8 pad_0xac8[0xae4 - 0xac8];
    u32 attacker;            // 0xae4 set by YS__PIERROT__set_attacker
    u32 field_ae8;           // 0xae8
    u32 field_aec;           // 0xaec attacker when its field_3b0 == 1
    u8 pad_0xaf0[0xb44 - 0xaf0];
    void* field_b44;         // 0xb44 player command object
    u8 pad_0xb48[4];
    u8 field_b4c;            // 0xb4c
};
U1B_CHECK(YsU1bObj, field_c, 0xc);
U1B_CHECK(YsU1bObj, pax_80, 0x80);
U1B_CHECK(YsU1bObj, field_e0, 0xe0);
U1B_CHECK(YsU1bObj, field_f0, 0xf0);
U1B_CHECK(YsU1bObj, field_100, 0x100);
U1B_CHECK(YsU1bObj, flags_108, 0x108);
U1B_CHECK(YsU1bObj, flags_10c, 0x10c);
U1B_CHECK(YsU1bObj, motion_140, 0x140);
U1B_CHECK(YsU1bObj, flags_168, 0x168);
U1B_CHECK(YsU1bObj, act_300, 0x300);
U1B_CHECK(YsU1bObj, field_3b0, 0x3b0);
U1B_CHECK(YsU1bObj, vm, 0x484);
U1B_CHECK(YsU1bObj, sheet, 0x48c);
U1B_CHECK(YsU1bObj, field_514, 0x514);
U1B_CHECK(YsU1bObj, flags_588, 0x588);
U1B_CHECK(YsU1bObj, flags_58c, 0x58c);
U1B_CHECK(YsU1bObj, flags_600, 0x600);
U1B_CHECK(YsU1bObj, field_7ac, 0x7ac);
U1B_CHECK(YsU1bObj, flags_7f8, 0x7f8);
U1B_CHECK(YsU1bObj, field_7fc, 0x7fc);
U1B_CHECK(YsU1bObj, fade_82c, 0x82c);
U1B_CHECK(YsU1bObj, field_9b4, 0x9b4);
U1B_CHECK(YsU1bObj, field_9f4, 0x9f4);
U1B_CHECK(YsU1bObj, mask_abc, 0xabc);
U1B_CHECK(YsU1bObj, attacker, 0xae4);
U1B_CHECK(YsU1bObj, field_aec, 0xaec);
U1B_CHECK(YsU1bObj, field_b44, 0xb44);
U1B_CHECK(YsU1bObj, field_b4c, 0xb4c);
#define U1B_OBJ(p) ((YsU1bObj*)(p))

// YS::SHEET (only the back pointers used here).
struct YsU1bSheet {
    u8 pad_0x0[0x25c];
    u32 owner;               // 0x25c object the sheet belongs to
    u8 pad_0x260[4];
    u8* field_264;           // 0x264 (u16 at +0x58 is checked after AddExp)
};
U1B_CHECK(YsU1bSheet, owner, 0x25c);
U1B_CHECK(YsU1bSheet, field_264, 0x264);

// Task / thread block (TASK_MANAGER__create_thread, func_00102c18).
struct YsU1bTask {
    u32 field_0;
    u8* arg;                 // 0x04
    u32 field_8;             // 0x08
    u8 pad_0xc[0x24];
    void (*finalizer)();     // 0x30
};
U1B_CHECK(YsU1bTask, finalizer, 0x30);

// YS::LIMIT data entry (first word of YS::LIMIT).
struct YsLimitData {
    u8 field_0;              // 0x00 index of the limit's best score (save_data + 0x3d48)
    u8 party[3];             // 0x01 party parts that take part (YS__PARTY__GetByPart)
    u8 pad_0x4[0x20];
    u32 field_24;            // 0x24 object entry checked with GetCacheBuffStatus
    u16 field_28;            // 0x28 exec command
    u16 field_2a;            // 0x2a item (YS__ITEM__GetNum), 0 = none
};
U1B_CHECK(YsLimitData, party, 0x1);
U1B_CHECK(YsLimitData, field_2a, 0x2a);
U1B_CHECK(YsLimitData, field_24, 0x24);
U1B_CHECK(YsLimitData, field_28, 0x28);

// ryj::PAX handle at YS::LIMIT+0x18.
struct YsLimitPax {
    u32 field_0;             // 0x00 nonzero once effects exist
    u8 pad_0x4[8];
    u32 field_c;             // 0x0c (YS::LIMIT+0x24)
    u8 pad_0x10[0xc];
};

// YS::COMBOCOUNTER / MISSION_COUNT at YS::LIMIT+0x68.
struct YsLimitCount {
    u32 vt;                  // 0x00
    u32 image[2];            // 0x04 set_image output
    u32 flags_c;             // 0x0c (YS::LIMIT+0x74)
    u8 pad_0x10[0x1c];
    u32 field_2c;            // 0x2c hit count (returned by reset_hit_counter)
    u8 pad_0x30[8];
    u32 field_38;            // 0x38 score (YS::LIMIT+0xa0)
    u8 pad_0x3c[4];
};

// YS::MISSION_GAUGE at YS::LIMIT+0xa8.
struct YsLimitGauge {
    void* vt;                // 0x00
    u32 image[2];            // 0x04 set_image output
    u32 field_c;             // 0x0c sub-object start (func_00320400); bit 2 = open
    u8 pad_0x10[0x1c];
    f32 field_2c;            // 0x2c
};

// YS::VOICE at YS::LIMIT+0x48.
struct YsLimitVoice {
    u32 vt;                  // 0x00
    u8 pad_0x4[0x1c];
};

// YS::LIMIT (task object of the limit command).
struct YsLimit {
    YsLimitData* data;       // 0x00
    u32 field_4;             // 0x04 bar handle
    u32 field_8;             // 0x08
    u8* owner;               // 0x0c
    u8* member[2];           // 0x10 up to two other party members
    YsLimitPax pax;          // 0x18
    u8* vm;                  // 0x34 YS::VM
    u32 field_38;            // 0x38
    s32 field_3c;            // 0x3c special command count
    u32 flags_40;            // 0x40
    u32 field_44;            // 0x44 points at voice
    YsLimitVoice voice;      // 0x48 YS::VOICE
    YsLimitCount count;      // 0x68
    YsLimitGauge gauge;      // 0xa8
};
U1B_CHECK(YsLimit, owner, 0xc);
U1B_CHECK(YsLimit, member, 0x10);
U1B_CHECK(YsLimit, pax, 0x18);
U1B_CHECK(YsLimit, vm, 0x34);
U1B_CHECK(YsLimit, field_3c, 0x3c);
U1B_CHECK(YsLimit, flags_40, 0x40);
U1B_CHECK(YsLimit, field_44, 0x44);
U1B_CHECK(YsLimit, voice, 0x48);
U1B_CHECK(YsLimit, count, 0x68);
U1B_CHECK(YsLimit, gauge, 0xa8);
#define U1B_LIMIT(p) ((YsLimit*)(p))

// YS::CHANGEIN (3 words, built by YS__CHANGEIN__CHANGEIN).
struct YsChangeIn {
    s32 field_0;
    u32 obj;                 // 0x04
    u32 field_8;             // 0x08
};

// YS::CHANGEFORM (YS__CHANGEFORM__CHANGEFORM builds it).
struct YsChangeForm {
    u32 owner;               // 0x00
    s32 id;                  // 0x04
    s32 x;                   // 0x08
    u32 flags;               // 0x0c
    u32 light;               // 0x10 YS::LIGHT
    s32 field_14;            // 0x14
    u32 task;                // 0x18
    u8 field_1c;             // 0x1c
};
U1B_CHECK(YsChangeForm, field_1c, 0x1c);

// dk::ObjOcc entry (144 bytes): two 64-byte bone matrices (double buffer), then the occ handle.
struct YsOccEntry {
    f32 mtx[2][16];          // 0x00
    u32 occ;                 // 0x80
    u8 pad_0x84[0xc];
};
typedef char check_u1b_YsOccEntry_size[(sizeof(YsOccEntry) == 144) ? 1 : -1];
U1B_CHECK(YsOccEntry, occ, 0x80);

// Header of the occ list (word [1] is the entry count).
struct YsOccHdr {
    u32 field_0;             // 0x00
    s32 count;               // 0x04
};
U1B_CHECK(YsOccHdr, count, 0x4);

// Record behind YsU1bObj::field_9b4.
struct YsU1bSeRef {
    s16 field_0;             // 0x00
    s16 se_id;               // 0x02 se id (-1 when no record)
};
U1B_CHECK(YsU1bSeRef, se_id, 0x2);

// Object data behind YsU1bObj::field_c.
struct YsU1bObjData {
    u32 field_0;             // 0x00
    u32 kind;                // 0x04 (0x17 checked)
};
U1B_CHECK(YsU1bObjData, kind, 0x4);

// Record behind YsU1bSheet::field_264 (passed to YS__PIERROT__AddExp).
struct YsU1bExpData {
    u8 pad_0x00[0x58];
    u16 field_58;            // 0x58 passed to func_0016be00 when non-zero
};
U1B_CHECK(YsU1bExpData, field_58, 0x58);

// Parameter block behind ys_pref_player (fields seen in this unit).
struct YsU1bPrefPlayer {
    u8 pad_0x00[0xb0];
    f32 field_b0;            // 0xb0 compared with YsU1bObj::field_f0 (carpet)
};
U1B_CHECK(YsU1bPrefPlayer, field_b0, 0xb0);

// Position vector returned by YS__OBJ__get_pos.
struct YsU1bPos {
    f32 x;                   // 0x00
    f32 y;                   // 0x04
    f32 z;                   // 0x08
    f32 w;                   // 0x0c
};
U1B_CHECK(YsU1bPos, y, 0x4);

// Ability parameters returned by ys_party_get_ability_w1670.
struct YsU1bAbility {
    u8 pad_0x00[0x60];
    f32 field_60;            // 0x60 limit gauge drain rate
};
U1B_CHECK(YsU1bAbility, field_60, 0x60);

// Object returned by func_001b1928 (limit effect).
struct YsU1bLimitFx {
    u8 pad_0x00[0x10];
    u32 flags;               // 0x10 (bit 1 set on start)
};
U1B_CHECK(YsU1bLimitFx, flags, 0x10);

// Record whose byte 0x1c is passed to YS__MISSION__SetCountWarningSe.
struct YsU1bWarn {
    u8 pad_0x00[0x1c];
    u8 field_1c;             // 0x1c
};
U1B_CHECK(YsU1bWarn, field_1c, 0x1c);

// Record with the attacker word at 0x8 (hit source, attack param).
struct YsU1bSrc {
    u32 field_0;             // 0x00
    u32 field_4;             // 0x04
    u32 field_8;             // 0x08
};
U1B_CHECK(YsU1bSrc, field_8, 0x8);
