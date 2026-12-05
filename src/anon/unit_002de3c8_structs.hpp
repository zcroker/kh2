#ifndef UNIT_002DE3C8_STRUCTS_HPP
#define UNIT_002DE3C8_STRUCTS_HPP
// Data layouts for the Ti::MGJump (Pooh jump minigame) code in unit_002de3c8.cpp.
// Offsets come from the matched code; field_<hex> names are fields whose use is not yet clear.
// MgJumpCfg/MgJump in unit_002da040_structs.hpp are partial views of the same objects.
#include "../common/types.h"
#include "unit_002da040_structs.hpp"

#define MJ_CHECK(T, f, off) typedef char check_##T##_##f[((unsigned)&((T*)0)->f == (off)) ? 1 : -1]

// Ti::MGJump settings block returned by Ti::MGJump::config (func_002dc7c8), full view up to 0x108.
struct MgJumpConfig {
    f32 field_0;            // 0x00
    u8 pad_0x04[0xc];
    f32 field_10[12];       // 0x10, indexed table
    f32 field_40[13];       // 0x40, indexed table
    f32 field_74;           // 0x74
    u8 pad_0x78[0x18];
    f32 field_90;           // 0x90, stored to K::f92 when the flag is clear
    f32 field_94;           // 0x94, step size used by MGJumpPlayer::exec
    f32 field_98;           // 0x98, lower clamp of MGJumpPlayer field_c00
    f32 field_9c;           // 0x9c, upper clamp of MGJumpPlayer field_c00
    f32 field_a0;           // 0xa0
    f32 field_a4;           // 0xa4
    f32 field_a8;           // 0xa8
    f32 freeze_time;        // 0xac, copied into a gimmick object's timer by MGJumpGimObj::freeze
    u8 pad_0xb0[0x4];
    f32 field_b4;           // 0xb4
    f32 field_b8;           // 0xb8, stored to K::f92 when the flag is set
    f32 field_bc;           // 0xbc
    f32 field_c0;           // 0xc0
    f32 field_c4;           // 0xc4
    f32 field_c8;           // 0xc8
    f32 voice_param;        // 0xcc, f32 argument of Ti::play_voice_rand
    u8 pad_0xd0[0x8];
    f32 tigger_step;        // 0xd8, x step per direction in ACTION_PO_JUMP_TIGGER::control
    f32 tigger_start_a;     // 0xdc, first float of set_float24_scaled in Tigger start/on_land
    f32 tigger_start_b;     // 0xe0, second float of set_float24_scaled in Tigger start/on_land
    f32 tigger_way_a;       // 0xe4, first float of ACTION_PO_JUMP::decide_way (Tigger)
    f32 tigger_way_b;       // 0xe8, second float of ACTION_PO_JUMP::decide_way (Tigger)
    f32 tigger_near_dist;   // 0xec, distance check against the player (Tigger)
    f32 roo_step;           // 0xf0, x step per direction in ACTION_PO_JUMP_ROO::control
    f32 roo_start_a;        // 0xf4, first float of set_float24_scaled in Roo start/on_land
    f32 roo_start_b;        // 0xf8, second float of set_float24_scaled in Roo start/on_land
    f32 roo_way_a;          // 0xfc, first float of ACTION_PO_JUMP::decide_way (Roo)
    f32 roo_way_b;          // 0x100, second float of ACTION_PO_JUMP::decide_way (Roo)
    f32 roo_near_dist;      // 0x104, distance check against the player (Roo)
};
MJ_CHECK(MgJumpConfig, field_10, 0x10);
MJ_CHECK(MgJumpConfig, field_40, 0x40);
MJ_CHECK(MgJumpConfig, field_74, 0x74);
MJ_CHECK(MgJumpConfig, field_94, 0x94);
MJ_CHECK(MgJumpConfig, field_9c, 0x9c);
MJ_CHECK(MgJumpConfig, field_90, 0x90);
MJ_CHECK(MgJumpConfig, field_a0, 0xa0);
MJ_CHECK(MgJumpConfig, freeze_time, 0xac);
MJ_CHECK(MgJumpConfig, field_b4, 0xb4);
MJ_CHECK(MgJumpConfig, field_b8, 0xb8);
MJ_CHECK(MgJumpConfig, field_bc, 0xbc);
MJ_CHECK(MgJumpConfig, voice_param, 0xcc);
MJ_CHECK(MgJumpConfig, tigger_step, 0xd8);
MJ_CHECK(MgJumpConfig, tigger_near_dist, 0xec);
MJ_CHECK(MgJumpConfig, roo_step, 0xf0);
MJ_CHECK(MgJumpConfig, roo_near_dist, 0x104);
typedef char check_MgJumpConfig_size[(sizeof(MgJumpConfig) == 0x108) ? 1 : -1];

// Ti::MGJump (partial view with the fields used here).
struct MgJumpObj {
    u8 pad_0x00[0x80];
    s32 field_80;           // 0x80
    u8 pad_0x84[0x8000 - 0x84];
    u8 pad_0x8000[0x6c];
    u8 field_806c;          // 0x806c
    u8 pad_0x806d[0x3];
    s32 field_8070;         // 0x8070
    s32 combo_count;        // 0x8074
};
MJ_CHECK(MgJumpObj, field_80, 0x80);
MJ_CHECK(MgJumpObj, field_806c, 0x806c);
MJ_CHECK(MgJumpObj, field_8070, 0x8070);
MJ_CHECK(MgJumpObj, combo_count, 0x8074);

// Ti::MG_ALEscape (partial view with the fields used here).
struct MgALEscape {
    void* vtbl;             // 0x00
    u8 pad_0x04[0x54];
    u8 field_58;            // 0x58, set to 1 at the end of the constructor
    u8 pad_0x59[0x7];
    u8* field_60;           // 0x60, file loaded by func_001708f8 ("al_14")
    u8* course_info;        // 0x64, result of Ti::MapPathOpt::get_course_info
    u8 path[4];             // 0x68, Ti::MapPathOpt (size unknown)
    u32 field_6c;           // 0x6c, data passed to the Ti::Afp constructor
    u8* afp;                // 0x70, Ti::Afp, 12 bytes
    s32 course;             // 0x74, argument of Ti::MapPathOpt::get_course_info
    f32 field_78;           // 0x78, passed to Ti::Afp::calc_all_matrix
};
MJ_CHECK(MgALEscape, field_58, 0x58);
MJ_CHECK(MgALEscape, field_60, 0x60);
MJ_CHECK(MgALEscape, course_info, 0x64);
MJ_CHECK(MgALEscape, path, 0x68);
MJ_CHECK(MgALEscape, field_6c, 0x6c);
MJ_CHECK(MgALEscape, afp, 0x70);
MJ_CHECK(MgALEscape, course, 0x74);
MJ_CHECK(MgALEscape, field_78, 0x78);

// Ti::ACTION_PO_JUMP and its PLAYER/TIGGER/ROO variants (partial view with the fields used here).
struct ActPoJump {
    void* vtbl;             // 0x00
    u32 field_4;            // 0x04
    u32 field_8;            // 0x08
    f32 field_c;            // 0x0c
    f32 field_10;           // 0x10
    f32 field_14;           // 0x14
    f32 field_18;           // 0x18
    u8 pad_0x1c[0x8];
    f32 field_24;           // 0x24
    f32 field_28;           // 0x28
    u8 pad_0x2c[0x4];
    u8 field_30;            // 0x30
    u8 field_31;            // 0x31
    u8 pad_0x32[0x2];
    s32 dir;                // 0x34, multiplies the per-direction x step in TIGGER/ROO control
    s32 field_38;           // 0x38, set to 1 once the player is near (TIGGER/ROO control)
    u8 pad_0x3c[0xc];
    u32 gim_obj;            // 0x48, Ti::MGJumpGimObj landed on (0 when none)
    u8 pad_0x4c[0x8];
    u8 field_54;            // 0x54
};
MJ_CHECK(ActPoJump, field_4, 0x04);
MJ_CHECK(ActPoJump, field_18, 0x18);
MJ_CHECK(ActPoJump, field_24, 0x24);
MJ_CHECK(ActPoJump, field_28, 0x28);
MJ_CHECK(ActPoJump, field_30, 0x30);
MJ_CHECK(ActPoJump, dir, 0x34);
MJ_CHECK(ActPoJump, field_38, 0x38);
MJ_CHECK(ActPoJump, gim_obj, 0x48);
MJ_CHECK(ActPoJump, field_54, 0x54);

// Ti::MGJumpGimObj (partial view): common Ti::MG* object prefix plus the freeze timer.
struct MgJumpGimObj {
    HM_OBJ_FIELDS
    s32 field_b14;          // 0xb14, 0..3 chosen from the entry id (1636..1639) by the constructor
    f32 field_b18;          // 0xb18, 300.0 after construction
    u8 pad_0xb1c[0xd8];
    f32 freeze_time;        // 0xbf4, set from MgJumpConfig::freeze_time by MGJumpGimObj::freeze
};
MJ_CHECK(MgJumpGimObj, flags, 0x108);
MJ_CHECK(MgJumpGimObj, lflag, 0xaf0);
MJ_CHECK(MgJumpGimObj, field_b14, 0xb14);
MJ_CHECK(MgJumpGimObj, field_b18, 0xb18);
MJ_CHECK(MgJumpGimObj, freeze_time, 0xbf4);

// YS::OBJ prefix as reached through plain object pointers in unit_002de3c8.cpp (partial view).
struct MgYsObj {
    void** vtbl;            // 0x000
    u8 pad_0x4[0xc];
    f32 field_10[4];        // 0x010 vector; [3] is its length (speed)
    u8 pad_0x20[0x120];
    u8 motion[0x3d0];       // 0x140 YS::MOTION (size unknown)
    void* clsn;             // 0x510 YS::OBJCLSN (calc_bounding_box)
    u8 pad_0x514[0x74];
    u32 flags_588;          // 0x588
    u8 pad_0x58c[0x530];
    u32 flags_abc;          // 0xabc
};
MJ_CHECK(MgYsObj, field_10, 0x10);
MJ_CHECK(MgYsObj, motion, 0x140);
MJ_CHECK(MgYsObj, clsn, 0x510);
MJ_CHECK(MgYsObj, flags_588, 0x588);
MJ_CHECK(MgYsObj, flags_abc, 0xabc);

// Part of YS::MOTION read by func_002df0d8 (partial view).
struct MgYsMotion {
    u8 pad_0x0[0x14];
    s32 field_14;           // 0x14 compared with the action's vtable slot 12 result
    u8 pad_0x18[0x18];
    f32 field_30;           // 0x30
};
MJ_CHECK(MgYsMotion, field_14, 0x14);
MJ_CHECK(MgYsMotion, field_30, 0x30);

// Entry returned by bar_find_nth.
struct MgBarEnt {
    u8 pad_0x0[8];
    u32 field_8;            // 0x08
};
MJ_CHECK(MgBarEnt, field_8, 0x8);

#endif
