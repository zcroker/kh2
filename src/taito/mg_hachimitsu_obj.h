#ifndef TAITO_MG_HACHIMITSU_OBJ_H
#define TAITO_MG_HACHIMITSU_OBJ_H
// Field layout of Ti::MGHachimitsu (Pooh honey-hunt minigame, a Ti::MiniGame) and the records it uses.
// Offsets come from the matched code (src/anon/unit_002d6f70.cpp); field_<hex> names are fields
// whose use is not yet clear. Other views of the same object: MG_d7128, G, O2d_w8024 and P2d86 in
// unit_002d6f70.cpp, HachiGame in unit_002d96d8_structs.hpp, MGHachimitsuLayout in mg_hachimitsu.hpp.
#include "../common/types.h"

#define TI_MGH_CHECK(T, f, off) typedef char check_##T##_##f[((unsigned)&((T*)0)->f == (off)) ? 1 : -1]

// Fog settings inside a course record (passed to dk__MapColor__setDefaultFog).
struct TiMgHachimitsuFog {
    u8 r, g, b;          // 0x0
    u8 pad_0x3;
    u8 field_4;          // 0x4
    u8 field_5;          // 0x5
    u8 pad_0x6[0x2];
    s32 field_8;         // 0x8
    s32 field_c;         // 0xc
};
TI_MGH_CHECK(TiMgHachimitsuFog, field_4, 0x4);
TI_MGH_CHECK(TiMgHachimitsuFog, field_8, 0x8);
TI_MGH_CHECK(TiMgHachimitsuFog, field_c, 0xc);

// Course record from Ti::MapPathOpt::get_course_info.
struct TiMgHachimitsuCourseInfo {
    s32 field_0;         // 0x0
    u8 pad_0x4[0x4];
    u8 kind;             // 0x8, copied to TiMgHachimitsu.course_kind
    u8 bg_group;         // 0x9, the background group shown for this course
    u8 pad_0xa[0x2];
    TiMgHachimitsuFog fog; // 0xc fog settings of the course
};
TI_MGH_CHECK(TiMgHachimitsuCourseInfo, kind, 0x8);
TI_MGH_CHECK(TiMgHachimitsuCourseInfo, bg_group, 0x9);
TI_MGH_CHECK(TiMgHachimitsuCourseInfo, fog, 0xc);

// Per-course settings (0x80 bytes each, returned by func_002d73f0).
struct TiMgHachimitsuConfig {
    u8 pad_0x00[0x14];
    f32 appear_range;    // 0x14, objects farther away do not appear
    f32 leave_range;     // 0x18, objects farther away leave
    u8 pad_0x1c[0x4];
    f32 field_20;        // 0x20
    f32 field_24;        // 0x24
};
TI_MGH_CHECK(TiMgHachimitsuConfig, appear_range, 0x14);
TI_MGH_CHECK(TiMgHachimitsuConfig, leave_range, 0x18);
TI_MGH_CHECK(TiMgHachimitsuConfig, field_20, 0x20);

// Ti::MGHachimitsu
struct TiMgHachimitsu {
    void* vtbl;          // 0x000 vtable pointer
    u8 pad_0x004[0x64];
    u32 field_68;        // 0x068, low 12 bits: course number
    s32 field_6c[3];     // 0x06c
    s32 field_78[3];     // 0x078
    s32 field_84[3];     // 0x084
    u8 field_90;         // 0x090
    u8 pad_0x091[0xf];
    void* afp;           // 0x0a0, Ti::Afp
    u32 course_kind;     // 0x0a4, 4: reverse control
    u8 pad_0x0a8[0x10];
    TiMgHachimitsuCourseInfo* course_info; // 0x0b8 course record of the current course
    u8 pad_0x0bc[0x4];
    u8 player_op_off;    // 0x0c0, the player cannot be operated while set
    u8 field_c1;         // 0x0c1
    u8 pad_0x0c2[0x7];
    u8 field_c9;         // 0x0c9
    u8 pad_0x0ca[0x2];
    u32 config_table;    // 0x0cc, TiMgHachimitsuConfig[], indexed by course_kind - 1
    u8 pad_0x0d0[0xf0];
    f32 range_center[4];    // 0x1c0, position the object distances are measured from
    u8 pad_0x1d0[0x4];
    u32 range_max;       // 0x1d4, read as f32 by get_horizontal_range (max)
    u32 range_min;       // 0x1d8, read as f32 by get_horizontal_range (min)
    s32 gopher;          // 0x1dc probably the gopher object handle
    u8 field_1e0;        // 0x1e0
};
TI_MGH_CHECK(TiMgHachimitsu, field_68, 0x68);
TI_MGH_CHECK(TiMgHachimitsu, field_6c, 0x6c);
TI_MGH_CHECK(TiMgHachimitsu, field_78, 0x78);
TI_MGH_CHECK(TiMgHachimitsu, field_84, 0x84);
TI_MGH_CHECK(TiMgHachimitsu, field_90, 0x90);
TI_MGH_CHECK(TiMgHachimitsu, afp, 0xa0);
TI_MGH_CHECK(TiMgHachimitsu, course_kind, 0xa4);
TI_MGH_CHECK(TiMgHachimitsu, course_info, 0xb8);
TI_MGH_CHECK(TiMgHachimitsu, player_op_off, 0xc0);
TI_MGH_CHECK(TiMgHachimitsu, field_c1, 0xc1);
TI_MGH_CHECK(TiMgHachimitsu, field_c9, 0xc9);
TI_MGH_CHECK(TiMgHachimitsu, config_table, 0xcc);
TI_MGH_CHECK(TiMgHachimitsu, range_center, 0x1c0);
TI_MGH_CHECK(TiMgHachimitsu, range_max, 0x1d4);
TI_MGH_CHECK(TiMgHachimitsu, range_min, 0x1d8);
TI_MGH_CHECK(TiMgHachimitsu, gopher, 0x1dc);
TI_MGH_CHECK(TiMgHachimitsu, field_1e0, 0x1e0);

// Object handed to Ti::MGHachimitsu::obj_appear_ok.
struct TiMgHachimitsuAppearObj {
    u8 pad_0x00[0xc];
    s32* info;           // 0x0c, [0] id, [1..3] position (f32)
};
TI_MGH_CHECK(TiMgHachimitsuAppearObj, info, 0xc);

// Prize checked by func_002d8b58 (leave test).
struct TiMgHachimitsuPrize {
    f32 pos[4];          // 0x00 prize position (quadword)
    u8 pad_0x10[0x48];
    f32 hidden_time;     // 0x58, grows by 2 each check while the prize is not visible
};
TI_MGH_CHECK(TiMgHachimitsuPrize, hidden_time, 0x58);

// Target of a zone (x, y, z at 0x4).
struct TiMgHachimitsuTarget { u8 pad[4]; f32 x, y, z; };

// Zone checked by func_002d8c30.
struct TiMgHachimitsuZone {
    u8 pad_0x00[0x68];
    u32 flags;           // 0x68, 4: has target, 2: target out of range
    TiMgHachimitsuTarget* target; // 0x6c target object of the zone
};
TI_MGH_CHECK(TiMgHachimitsuZone, flags, 0x68);
TI_MGH_CHECK(TiMgHachimitsuZone, target, 0x6c);

#endif
