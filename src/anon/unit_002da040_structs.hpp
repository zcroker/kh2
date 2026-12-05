#ifndef UNIT_002DA040_STRUCTS_HPP
#define UNIT_002DA040_STRUCTS_HPP
// Data layouts for the Hachimitsu (Pooh honey) minigame objects used by unit_002da040.cpp.
// Offsets come from the matched code; field_<hex> names are fields whose use is not yet clear.
#include "../common/types.h"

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

// Common prefix shared by all Ti::MG* objects (YS::OBJ based), 0x000..0xb14.
#define HM_OBJ_FIELDS \
    void** vtbl;         /* 0x000 */ \
    u8 pad_0x004[0x104]; \
    u32 flags;           /* 0x108 */ \
    u8 pad_0x10c[0x34]; \
    u8 motion[0x6dc];    /* 0x140, YS::MOTION (size unknown) */ \
    HmEntry* entry;      /* 0x81c */ \
    u8 pad_0x820[0x2d0]; \
    u8 lflag[0x1c];      /* 0xaf0, Ti::LFlag (size unknown) */ \
    u32 run_effect;      /* 0xb0c, handle from YS__OBJ__start_pax */ \
    u8 pad_0xb10[0x4];

struct HmObj {
    HM_OBJ_FIELDS
};
HM_CHECK(HmObj, flags, 0x108);
HM_CHECK(HmObj, motion, 0x140);
HM_CHECK(HmObj, entry, 0x81c);
HM_CHECK(HmObj, lflag, 0xaf0);
HM_CHECK(HmObj, run_effect, 0xb0c);
typedef char check_HmObj_size[(sizeof(HmObj) == 0xb14) ? 1 : -1];

// Ti::MGHachimitsuPod
struct HmPod {
    HM_OBJ_FIELDS
    s32 run_effect_id;   // 0xb14
};
HM_CHECK(HmPod, run_effect_id, 0xb14);

// Ti::MGHachimitsuPo
struct HmPo {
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
struct HmGopher {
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
struct HmPlayer {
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
