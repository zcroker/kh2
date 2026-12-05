#ifndef UNIT_002DA040_STRUCTS_HPP
#define UNIT_002DA040_STRUCTS_HPP
// Data layouts for the Hachimitsu (Pooh honey) minigame objects used by unit_002da040.cpp.
// Offsets come from the matched code; field_<hex> names are fields whose use is not yet clear.
#include "../common/types.h"
#include "../yasui/libys/obj_obj.h"

#define HM_CHECK(T, f, off) typedef char check_##T##_##f[((unsigned)&((T*)0)->f == (off)) ? 1 : -1]

// Entry data pointed to by HmObj::entry.
struct HmEntry {
    u8 pad_0x00[0x10];
    f32 rot[3];          // 0x10..0x18, applied as (x, -y, -z) by YS__OBJ__set_xyzrot
    u8 pad_0x1c[0x4];
    s32 field_20;        // 0x20, added to the base motion id
};
HM_CHECK(HmEntry, rot, 0x10);
HM_CHECK(HmEntry, field_20, 0x20);

// Common prefix shared by all Ti::MG* objects: the YS::OBJ base (YsObj, 0x000..0x9b3; base fields
// used here: vtbl, flags_108, motion at 0x140, mg_entry at 0x81c) and 0x9b4..0xb14.
#define HM_OBJ_FIELDS \
    u8 pad_0x9b4[0x13c]; \
    u8 lflag[0x1c];      /* 0xaf0, Ti::LFlag (size unknown) */ \
    u32 run_effect;      /* 0xb0c, handle from YS__OBJ__start_pax */ \
    u8 pad_0xb10[0x4];

struct HmObj : YsObj {
    HM_OBJ_FIELDS
};
HM_CHECK(HmObj, lflag, 0xaf0);
HM_CHECK(HmObj, run_effect, 0xb0c);
typedef char check_HmObj_size[(sizeof(HmObj) == 0xb14) ? 1 : -1];

// Ti::MGHachimitsuPod
struct HmPod : YsObj {
    HM_OBJ_FIELDS
    s32 run_effect_id;   // 0xb14
};
HM_CHECK(HmPod, run_effect_id, 0xb14);

// Ti::MGHachimitsuPo
struct HmPo : YsObj {
    HM_OBJ_FIELDS
    s32 run_effect_id;   // 0xb14
    f32 horizontal_pos;  // 0xb18
    u8 field_b1c;        // 0xb1c, picks the sign of the horizontal step
    u8 pad_0xb1d[0x3];
    f32 field_b20[4];    // 0xb20, passed to check_collision
    u8 pad_0xb30[0x30];
    f32 field_b60[4];    // 0xb60, passed to check_collision
    u8 pad_0xb70[0x30];
    u8 field_ba0[0x20];  // 0xba0, initialised by Ti__IntervalVoice__IntervalVoice
    u8 separate_blow;    // 0xbc0
    u8 pad_0xbc1[0xf];
    f32 field_bd0;       // 0xbd0
    u8 pad_0xbd4[0x10];
    f32 field_be4;       // 0xbe4
    u8 pad_0xbe8[0x8];
    f32 field_bf0;       // 0xbf0, timer decremented by the frame time
};
HM_CHECK(HmPo, run_effect_id, 0xb14);
HM_CHECK(HmPo, horizontal_pos, 0xb18);
HM_CHECK(HmPo, field_b1c, 0xb1c);
HM_CHECK(HmPo, field_b20, 0xb20);
HM_CHECK(HmPo, field_b60, 0xb60);
HM_CHECK(HmPo, field_ba0, 0xba0);
HM_CHECK(HmPo, separate_blow, 0xbc0);
HM_CHECK(HmPo, field_bd0, 0xbd0);
HM_CHECK(HmPo, field_be4, 0xbe4);
HM_CHECK(HmPo, field_bf0, 0xbf0);

// Ti::MGHachimitsuGopher
struct HmGopher : YsObj {
    HM_OBJ_FIELDS
    u8* balloon;         // 0xb14, Ti::MGObj*
    u8 active;           // 0xb18
    u8 pad_0xb19[0x3];
    s32 field_b1c;       // 0xb1c
    f32 vel[4];          // 0xb20, added to ofs each frame
    f32 ofs[4];          // 0xb30
    f32 base[4];         // 0xb40
    f32 rot[4];          // 0xb50
};
HM_CHECK(HmGopher, balloon, 0xb14);
HM_CHECK(HmGopher, active, 0xb18);
HM_CHECK(HmGopher, field_b1c, 0xb1c);
HM_CHECK(HmGopher, vel, 0xb20);
HM_CHECK(HmGopher, ofs, 0xb30);
HM_CHECK(HmGopher, base, 0xb40);
HM_CHECK(HmGopher, rot, 0xb50);

// Ti::MGHachimitsuPlayer
struct HmPlayer : YsObj {
    HM_OBJ_FIELDS
    u8 pad_0xb14[0xdc];
    HmPo* po;            // 0xbf0
    HmPod* pod;          // 0xbf4
    u8 pad_0xbf8[0x4];
    u8 field_bfc;        // 0xbfc
    u8 pad_0xbfd[0x8];
    u8 field_c05;        // 0xc05
    u8 pad_0xc06[0x9a];
    f32 pos_hist[8][4];  // 0xca0
};
HM_CHECK(HmPlayer, po, 0xbf0);
HM_CHECK(HmPlayer, pod, 0xbf4);
HM_CHECK(HmPlayer, field_bfc, 0xbfc);
HM_CHECK(HmPlayer, field_c05, 0xc05);
HM_CHECK(HmPlayer, pos_hist, 0xca0);

// Ti::MGHachimitsu settings block returned by func_002d73f0.
struct HmCfg {
    u8 pad_0x00[0xc];
    f32 near;            // 0x0c, reach radius without a target
    f32 far;             // 0x10, reach radius with a target
    u8 pad_0x14[0x14];
    f32 field_28;        // 0x28
    f32 field_2c;        // 0x2c, angle
    f32 field_30;        // 0x30, horizontal speed of the po
    f32 field_34;        // 0x34, copied to HmPo::field_bf0 on a hit
    u8 pad_0x38[0x8];
    f32 field_40;        // 0x40
};
HM_CHECK(HmCfg, near, 0xc);
HM_CHECK(HmCfg, field_28, 0x28);
HM_CHECK(HmCfg, field_34, 0x34);
HM_CHECK(HmCfg, field_40, 0x40);

// Ti::MGHachimitsu (the current minigame, ti_mini_game_current; partial).
struct HmGame {
    u8 pad_0x00[0x98];
    s32 field_98;        // 0x98, 1: func_001d86a0 is called after a hit
};
HM_CHECK(HmGame, field_98, 0x98);

// Collision record returned by YS__OBJ__search_collision.
struct HmColl {
    u8 pad_0x00[0x10];
    s16 radius;          // 0x10
};
HM_CHECK(HmColl, radius, 0x10);

// Ti::MGJump settings block returned by func_002dc7c8.
struct MgJumpCfg {
    f32 field_0;         // 0x00
    u8 pad_0x04[0xc];
    f32 field_10[12];    // 0x10, indexed table
    f32 field_40[13];    // 0x40, indexed table
    f32 field_74;        // 0x74
    u8 pad_0x78[0x28];
    f32 field_a0;        // 0xa0, divisor of MgJump::field_8068
    f32 field_a4;        // 0xa4, camera angle end
    f32 field_a8;        // 0xa8, camera angle start
    u8 pad_0xac[0x8];
    f32 field_b4;        // 0xb4, used instead of field_0 when MgJump::field_8070 is set
};
HM_CHECK(MgJumpCfg, field_10, 0x10);
HM_CHECK(MgJumpCfg, field_40, 0x40);
HM_CHECK(MgJumpCfg, field_74, 0x74);
HM_CHECK(MgJumpCfg, field_a0, 0xa0);
HM_CHECK(MgJumpCfg, field_a4, 0xa4);
HM_CHECK(MgJumpCfg, field_a8, 0xa8);
HM_CHECK(MgJumpCfg, field_b4, 0xb4);

// Ti::MGJump (partial).
struct MgJump {
    u8 pad_0x00[0x64];
    f32 fov;             // 0x64, passed to kn::Projection::setFOV
    f32 field_68;        // 0x68, camera orbit radius
    f32 field_6c;        // 0x6c, camera x scale
    u8 pad_0x70[0x10];
    s32 field_80;        // 0x80
    u8 pad_0x84[0x8000 - 0x84];
    u8 pad_0x8000[0x60];
    u8 field_8060;       // 0x8060
    u8 pad_0x8061[0x7];
    f32 field_8068;      // 0x8068
    u8 pad_0x806c[0x4];
    u32 field_8070;      // 0x8070
    s32 combo_count;     // 0x8074
};
HM_CHECK(MgJump, fov, 0x64);
HM_CHECK(MgJump, field_80, 0x80);
HM_CHECK(MgJump, field_8060, 0x8060);
HM_CHECK(MgJump, field_8068, 0x8068);
HM_CHECK(MgJump, field_8070, 0x8070);
HM_CHECK(MgJump, combo_count, 0x8074);

#endif
