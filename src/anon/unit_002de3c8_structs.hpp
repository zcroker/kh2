/*
 * Objects of the 100 Acre Wood jumping game and the carpet escape minigame. The main view is
 * Ti::MG_ALEscape (probably the Agrabah carpet escape, file "al_14"), with its course info from
 * Ti::MapPathOpt; Ti::MGJump itself is in ../taito/mg_jump_obj.h. Used by unit_002de3c8.cpp.
 */
#ifndef UNIT_002DE3C8_STRUCTS_HPP
#define UNIT_002DE3C8_STRUCTS_HPP
// Data layouts for the Ti::MGJump (Pooh jump minigame) code in unit_002de3c8.cpp.
// Offsets come from the matched code; field_<hex> names are fields whose use is not yet clear.
// Ti::MGJump and its settings block are in ../taito/mg_jump_obj.h.
#include "../common/types.h"
#include "unit_002da040_structs.hpp"
#include "../yasui/libys/motion_obj.h"

#define MJ_CHECK(T, f, off) typedef char check_##T##_##f[((unsigned)&((T*)0)->f == (off)) ? 1 : -1]

// Ti::MG_ALEscape (partial view with the fields used here).
struct MgALEscape {
    void* vtbl;             // 0x00
    u8 pad_0x04[0x54];
    u8 field_58;            // 0x58, set to 1 at the end of the constructor
    u8 pad_0x59[0x7];
    u8* field_60;           // 0x60, file loaded by func_001708f8 ("al_14")
    u8* course_info;        // 0x64, result of Ti::MapPathOpt::get_course_info
    u8 path[4];             // 0x68, Ti::MapPathOpt (size unknown)
    u32 afp_data;           // 0x6c, data passed to the Ti::Afp constructor
    u8* afp;                // 0x70, Ti::Afp, 12 bytes
    s32 course;             // 0x74, argument of Ti::MapPathOpt::get_course_info
    f32 path_pos;           // 0x78, passed to Ti::Afp::calc_all_matrix
};
MJ_CHECK(MgALEscape, field_58, 0x58);
MJ_CHECK(MgALEscape, field_60, 0x60);
MJ_CHECK(MgALEscape, course_info, 0x64);
MJ_CHECK(MgALEscape, path, 0x68);
MJ_CHECK(MgALEscape, afp_data, 0x6c);
MJ_CHECK(MgALEscape, afp, 0x70);
MJ_CHECK(MgALEscape, course, 0x74);
MJ_CHECK(MgALEscape, path_pos, 0x78);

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
    s32 player_near;           // 0x38, set to 1 once the player is near (TIGGER/ROO control)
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
MJ_CHECK(ActPoJump, player_near, 0x38);
MJ_CHECK(ActPoJump, gim_obj, 0x48);
MJ_CHECK(ActPoJump, field_54, 0x54);

// Ti::MGJumpGimObj (partial view): common Ti::MG* object prefix plus the freeze timer.
struct MgJumpGimObj : YsObj {
    HM_OBJ_FIELDS
    s32 gim_kind;           // 0xb14, 0..3 chosen from the entry id (1636..1639) by the constructor
    f32 field_b18;          // 0xb18, 300.0 after construction
    u8 pad_0xb1c[0xd8];
    f32 freeze_time;        // 0xbf4, set from TiMgJumpConfig::freeze_time by MGJumpGimObj::freeze
};
MJ_CHECK(MgJumpGimObj, lflag, 0xaf0);
MJ_CHECK(MgJumpGimObj, gim_kind, 0xb14);
MJ_CHECK(MgJumpGimObj, field_b18, 0xb18);
MJ_CHECK(MgJumpGimObj, freeze_time, 0xbf4);

// YS::OBJ prefix as reached through plain object pointers in unit_002de3c8.cpp (partial view).
struct MgYsObj {
    void** vtbl;            // 0x000
    u8 pad_0x4[0xc];
    f32 movement[4];        // 0x010 vector; [3] is its length (speed)
    u8 pad_0x20[0x120];
    u8 motion[0x3d0];       // 0x140 YS::MOTION (size unknown)
    void* clsn;             // 0x510 YS::OBJCLSN (calc_bounding_box)
    u8 pad_0x514[0x74];
    u32 flags_588;          // 0x588 object state flags (YS::OBJ flags_588)
    u8 pad_0x58c[0x530];
    u32 flags_abc;          // 0xabc first action flag word (act_flags at 0xabc in the battle object)
};
MJ_CHECK(MgYsObj, movement, 0x10);
MJ_CHECK(MgYsObj, motion, 0x140);
MJ_CHECK(MgYsObj, clsn, 0x510);
MJ_CHECK(MgYsObj, flags_588, 0x588);
MJ_CHECK(MgYsObj, flags_abc, 0xabc);


// Entry returned by bar_find_nth.
struct MgBarEnt {
    u8 pad_0x0[8];
    u32 field_8;            // 0x08
};
MJ_CHECK(MgBarEnt, field_8, 0x8);

#endif
