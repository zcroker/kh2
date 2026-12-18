/*
 * System overview (header): Object layouts seen through raw offsets in unit_001b2780.cpp (carpet
 *   actions, BTLNPC/PIERROT, YS::LIMIT, CHANGEIN, CHANGEFORM). Only the fields this unit touches
 *   are named; the rest is padding.
 * Used by: src/anon/unit_001b2780.cpp.
 * Types: YsU1bObj, YsLimitData, YsLimitPax, YsLimitCount, YsLimit, YsChangeIn, YsChangeForm,
 *   YsOccEntry, YsOccHdr, YsU1bSeRef, YsU1bObjData, YsU1bExpData and 6 more.
 */
#pragma once
// Object layouts seen through raw offsets in unit_001b2780.cpp (carpet actions, BTLNPC/PIERROT,
// YS::LIMIT, CHANGEIN, CHANGEFORM). Only the fields this unit touches are named; the rest is padding.
#include "../yasui/libys/btlobj_obj.h"
#include "../global/task.h"
#include <stddef.h>
#include "../yasui/libys/obj_obj.h"
#include "../yasui/libys/voice_obj.h"
#include "../common/types.h"
#include "../yasui/libys/sheet_obj.h"
#include "../yasui/libys/mission_obj.h"

#define U1B_CHECK(T, f, off) typedef char check_u1b_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// YS::BTLOBJ / PIERROT game object (same base as YsPartyObj in yasui/libys/party_obj.h). The fields up to
// 0xb44 are YS::BTLOBJ (yasui/libys/btlobj_obj.h): old field_9b4 -> se_bank_p, field_9f4 -> target.
struct YsU1bObj : YsBtlObj {
    void* command;         // 0xb44 player command object
    u8 pad_0xb48[0x4];
    u8 field_b4c;            // 0xb4c
    u8 pad_0xb4d[0x3];
};
U1B_CHECK(YsU1bObj, mask_abc, 0xabc);
U1B_CHECK(YsU1bObj, attacker, 0xae4);
U1B_CHECK(YsU1bObj, field_aec, 0xaec);
U1B_CHECK(YsU1bObj, command, 0xb44);
U1B_CHECK(YsU1bObj, field_b4c, 0xb4c);
typedef char check_u1b_YsU1bObj_size[(sizeof(YsU1bObj) == 0xb50) ? 1 : -1];
#define U1B_OBJ(p) ((YsU1bObj*)(p))


// YS::LIMIT data entry (first word of YS::LIMIT).
struct YsLimitData {
    u8 best_score_idx;              // 0x00 index of the limit's best score (save_data + 0x3d48)
    u8 party[3];             // 0x01 party parts that take part (YS__PARTY__GetByPart)
    u8 pad_0x4[0x20];
    u32 objentry;            // 0x24 object entry: YS__OBJENTRY__ReadRequest, checked with GetCacheBuffStatus
    u16 command_id;          // 0x28 exec command; key of YS__LIMIT_TABLE__Get
    u16 item_id;             // 0x2a item (YS__ITEM__GetNum), 0 = none
};
U1B_CHECK(YsLimitData, party, 0x1);
U1B_CHECK(YsLimitData, item_id, 0x2a);
U1B_CHECK(YsLimitData, objentry, 0x24);
U1B_CHECK(YsLimitData, command_id, 0x28);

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
    u32 hit_count;            // 0x2c hit count (returned by reset_hit_counter)
    u8 pad_0x30[8];
    u32 score;            // 0x38 score (YS::LIMIT+0xa0)
    u8 pad_0x3c[4];
};

// YS::LIMIT (task object of the limit command).
struct YsLimit {
    YsLimitData* data;       // 0x00
    u32 bar;             // 0x04 bar handle
    u32 field_8;             // 0x08
    u8* owner;               // 0x0c
    u8* member[2];           // 0x10 up to two other party members
    YsLimitPax pax;          // 0x18
    u8* vm;                  // 0x34 YS::VM
    u32 limit_fx;            // 0x38
    s32 special_command_count;            // 0x3c special command count
    u32 flags_40;            // 0x40
    u32 field_44;            // 0x44 points at voice
    YsVoice voice;      // 0x48 YS::VOICE
    YsLimitCount count;      // 0x68
    YsMissionGauge gauge;    // 0xa8 YS::MISSION_GAUGE (mission_obj.h)
};
U1B_CHECK(YsLimit, owner, 0xc);
U1B_CHECK(YsLimit, member, 0x10);
U1B_CHECK(YsLimit, pax, 0x18);
U1B_CHECK(YsLimit, vm, 0x34);
U1B_CHECK(YsLimit, special_command_count, 0x3c);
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

// Record behind YsSheet::enemy_param (passed to YS__PIERROT__AddExp).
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

// Record whose byte 0x1c is passed to YS__MISSION__get_count_warning_se.
struct YsU1bWarn {
    u8 pad_0x00[0x1c];
    u8 field_1c;             // 0x1c
};
U1B_CHECK(YsU1bWarn, field_1c, 0x1c);

// Record with the attacker word at 0x8 (hit source, attack param).
struct YsU1bSrc {
    u32 field_0;             // 0x00
    u32 field_4;             // 0x04
    u32 attacker;             // 0x08
};
U1B_CHECK(YsU1bSrc, attacker, 0x8);
