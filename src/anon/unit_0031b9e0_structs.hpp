/*
 * System overview (header): Field layouts for objects used in unit_0031b9e0.cpp. Only offsets seen
 *   in that file are named; names say how the code uses a field.
 * Used by: src/anon/unit_0031b9e0.cpp.
 * Types: F112, F116, Obj0031b9e0, Obj0031e158, DkElem350, DkElem19c, DkElem250, DkObj0034a920,
 *   DkSprite0034a440, DkObj0034a848, DkObj0034b250, W1637TabView.
 */
#pragma once
// Field layouts for objects used in unit_0031b9e0.cpp.
// Only offsets seen in that file are named; names say how the code uses a field.

#include "../common/sysroot.h"
#include "../common/types.h"
#include <stddef.h>

namespace n0031b9e0 {
struct F112 { u32 b0 : 1; u32 b1 : 2; u32 b3 : 4; u32 rest : 25; };
struct F116 { u32 c0 : 1; u32 c1 : 1; u32 c2 : 1; u32 rest : 29; };
}  // namespace n0031b9e0

// Six quadword vectors followed by three s16 indices and state words
// (reset by obj_reset_state_vectors, written by gpr_field_update).
struct Obj0031b9e0 {
    u8 vec[6][16];              // 0x00: cleared to (0,0,0,1)
    s16 field_60;               // 0x60
    s16 field_62;               // 0x62: set with vec[4]
    s16 field_64;               // 0x64: set with vec[5]
    u8 pad_66[2];               // 0x66
    u32 field_68;               // 0x68
    u32 field_6c;               // 0x6c
    union {                     // 0x70: also read as a u64 together with 0x74
        n0031b9e0::F112 bits;  // bitfield view of the flag word
        u32 word;  // whole-word view of the flag word
    } flags_70;
    n0031b9e0::F116 flags_74;   // 0x74 second state bitfield word, written by gpr_field_update with flags_70
    u32 field_78;               // 0x78
    u32 field_7c;               // 0x7c
    u32 field_80;               // 0x80
};
typedef char check_Obj0031b9e0_field_60[(offsetof(Obj0031b9e0, field_60) == 0x60) ? 1 : -1];
typedef char check_Obj0031b9e0_field_68[(offsetof(Obj0031b9e0, field_68) == 0x68) ? 1 : -1];
typedef char check_Obj0031b9e0_flags_70[(offsetof(Obj0031b9e0, flags_70) == 0x70) ? 1 : -1];
typedef char check_Obj0031b9e0_flags_74[(offsetof(Obj0031b9e0, flags_74) == 0x74) ? 1 : -1];
typedef char check_Obj0031b9e0_field_80[(offsetof(Obj0031b9e0, field_80) == 0x80) ? 1 : -1];

// Object built by obj_init_large: a DrawParam at 0x8, two matrices, colour bytes.
struct Obj0031e158 {
    u32 field_0;                // 0x000
    u8 pad_4[4];                // 0x004
    u8 draw_param[56];          // 0x008: kn::DrawParam
    u8 mtx_40[64];              // 0x040: set to identity
    u8 mtx_80[64];              // 0x080: set to identity
    u8 pad_c0[16];              // 0x0c0
    u8 field_d0[24];            // 0x0d0: built by func_00144450
    u8 rgba[4];                 // 0x0e8: set to 0x80 each
    u8 pad_ec[4];               // 0x0ec
    u32 field_f0;               // 0x0f0
    u32 field_f4;               // 0x0f4
    u32 field_f8;               // 0x0f8
    u32 field_fc;               // 0x0fc
    u32 field_100;              // 0x100
    u32 field_104;              // 0x104
    f32 field_108;              // 0x108: 2100.0
    u8 pad_10c;                 // 0x10c
    u8 field_10d;               // 0x10d
    u8 field_10e;               // 0x10e
    u8 field_10f;               // 0x10f
    u32 field_110;              // 0x110
    u32 field_114;              // 0x114
    u16 field_118;              // 0x118
    u16 field_11a;              // 0x11a
    u8 pad_11c[2];              // 0x11c
    u8 field_11e;               // 0x11e
    u8 field_11f;               // 0x11f
    u32 field_120;              // 0x120
};
typedef char check_Obj0031e158_draw_param[(offsetof(Obj0031e158, draw_param) == 0x8) ? 1 : -1];
typedef char check_Obj0031e158_field_d0[(offsetof(Obj0031e158, field_d0) == 0xd0) ? 1 : -1];
typedef char check_Obj0031e158_rgba[(offsetof(Obj0031e158, rgba) == 0xe8) ? 1 : -1];
typedef char check_Obj0031e158_field_108[(offsetof(Obj0031e158, field_108) == 0x108) ? 1 : -1];
typedef char check_Obj0031e158_field_118[(offsetof(Obj0031e158, field_118) == 0x118) ? 1 : -1];
typedef char check_Obj0031e158_field_120[(offsetof(Obj0031e158, field_120) == 0x120) ? 1 : -1];

// dk panel objects built by the constructors in this unit (0x31bc58, 0x31bcf8, 0x31bd98) are
// DkCounter, DkMissionGauge, DkTimer, DkInfoNumber and DkInfoWindow (src/harata/libdk/info_obj.h).
#include "./unit_0014ecb8_structs.hpp"
#include "../ishi/sequence_obj.h"
#include "../harata/libdk/sprite_obj.h"

// Elements of member arrays that are destroyed through vtable slot 3 (sizes 0x350, 0x19c, 0x250).
struct DkElem350 { u32 vt; u8 pad_4[0x34c]; };
struct DkElem19c { u32 vt; u8 pad_4[0x198]; };
struct DkElem250 { u32 vt; u8 pad_4[0x24c]; };
typedef char check_DkElem350_size[(sizeof(DkElem350) == 0x350) ? 1 : -1];
typedef char check_DkElem19c_size[(sizeof(DkElem19c) == 0x19c) ? 1 : -1];
typedef char check_DkElem250_size[(sizeof(DkElem250) == 0x250) ? 1 : -1];

// Object with vtable dk_gauge_player_vtable (destructors 0x31d290 / 0x31d490); its base (vtable dk_gauge_party_vtable)
// holds a dk::FACE at 0x40.
struct DkObj0034a920 {
    u32 vt;                         // 0x0000 dk_gauge_player_vtable
    u8 pad_4[0x3c];
    u8 face[0x354];                 // 0x0040: dk::FACE
    DkSprite sprite_394;         // 0x0394 single dk sprite member, reset to dk_obj2d_vtable by the destructor
    DkSprite sprite_52c;         // 0x052c second single dk sprite member
    DkSprite sprites_6c4[2];     // 0x06c4 pair of dk sprites, destroyed as an array
    DkSprite sprites_9f4[2];     // 0x09f4 pair of dk sprites, destroyed as an array
    DkSprite sprites_d24[2];     // 0x0d24 pair of dk sprites, destroyed as an array
    DkSprite sprites_1054[2];    // 0x1054 pair of dk sprites, destroyed as an array
    u8 pad_1384[0xc];
    DkElem350 elems_1390[2];        // 0x1390 2 x 0x350-byte gauge parts, destroyed as an array
    DkElem19c elems_1a30[15];       // 0x1a30 15 x 0x19c-byte gauge parts, destroyed as an array
    u8 pad_3254[0xc];
    u32 vt_3260;                    // 0x3260 vtable word of the member at 0x3260 (D_00348678, then dk_obj2d_vtable on teardown)
    u8 pad_3264[0x1c];
    u32 vt_3280;                    // 0x3280: start of a member set up by set_vtbl_3486a8_c
    u8 pad_3284[0x12c];
    DkElem250 elems_33b0[4];        // 0x33b0 4 x 0x250-byte gauge parts, destroyed first by the destructor
};
typedef char check_DkObj0034a920_sprite_394[(offsetof(DkObj0034a920, sprite_394) == 0x394) ? 1 : -1];
typedef char check_DkObj0034a920_sprites_1054[(offsetof(DkObj0034a920, sprites_1054) == 0x1054) ? 1 : -1];
typedef char check_DkObj0034a920_elems_1390[(offsetof(DkObj0034a920, elems_1390) == 0x1390) ? 1 : -1];
typedef char check_DkObj0034a920_elems_1a30[(offsetof(DkObj0034a920, elems_1a30) == 0x1a30) ? 1 : -1];
typedef char check_DkObj0034a920_vt_3260[(offsetof(DkObj0034a920, vt_3260) == 0x3260) ? 1 : -1];
typedef char check_DkObj0034a920_vt_3280[(offsetof(DkObj0034a920, vt_3280) == 0x3280) ? 1 : -1];
typedef char check_DkObj0034a920_elems_33b0[(offsetof(DkObj0034a920, elems_33b0) == 0x33b0) ? 1 : -1];
typedef char check_DkObj0034a920_size[(sizeof(DkObj0034a920) == 0x3cf0) ? 1 : -1];

// Sprite subclass with vtable dk_scis_sprite_message_vtable (constructor 0x31be70).
struct DkSprite0034a440 {
    DkSprite sprite;         // 0x000 base dk sprite (vtable replaced by dk_scis_sprite_message_vtable)
    u32 field_198;              // 0x198
    u8 pad_19c[0x24];
    u8 field_1c0[0x20];         // 0x1c0: built by scis_init_packet
    u8 field_1e0[0x20];         // 0x1e0: built by scis_init_packet
};
typedef char check_DkSprite0034a440_field_198[(offsetof(DkSprite0034a440, field_198) == 0x198) ? 1 : -1];
typedef char check_DkSprite0034a440_field_1c0[(offsetof(DkSprite0034a440, field_1c0) == 0x1c0) ? 1 : -1];
typedef char check_DkSprite0034a440_field_1e0[(offsetof(DkSprite0034a440, field_1e0) == 0x1e0) ? 1 : -1];

// Object with vtable dk_gauge_friend_vtable (destructors 0x31d0f8 / 0x31d1b8); same base as DkObj0034a920.
struct DkObj0034a848 {
    u32 vt;                         // 0x000 dk_gauge_friend_vtable
    u8 pad_4[0x3c];
    u8 face[0x354];                 // 0x040: dk::FACE
    DkElem19c elems_394[4];         // 0x394 4 x 0x19c-byte gauge parts, destroyed as an array
    u8 pad_a04[0xc];
    DkElem250 elems_a10[5];         // 0xa10 5 x 0x250-byte gauge parts, destroyed as an array
};
typedef char check_DkObj0034a848_elems_394[(offsetof(DkObj0034a848, elems_394) == 0x394) ? 1 : -1];
typedef char check_DkObj0034a848_elems_a10[(offsetof(DkObj0034a848, elems_a10) == 0xa10) ? 1 : -1];
typedef char check_DkObj0034a848_size[(sizeof(DkObj0034a848) == 0x15a0) ? 1 : -1];

// Object built by dk__GlowPanel__ctor (vtable dk_glow_panel_vtable; destructors 0x31ddf0 / 0x31dee8).
struct DkObj0034b250 {
    u32 vt;                         // 0x0 dk_glow_panel_vtable
    u8 field_4;                     // 0x4
    u8 pad_0x5[0xb];
    u32 packet_10_vt;               // 0x10 rect sprite packet (0x210 bytes; second one at 0x220)
};
typedef char check_DkObj0034b250_field_4[(offsetof(DkObj0034b250, field_4) == 0x4) ? 1 : -1];
typedef char check_DkObj0034b250_packet_10_vt[(offsetof(DkObj0034b250, packet_10_vt) == 0x10) ? 1 : -1];

// The one-word table cleared by func_0031cc28 (W1637TabA in unit_00169398.cpp).
struct W1637TabView {
    s32 v[1];                       // 0x0 the single table word, cleared to 0 by func_0031cc28
};
