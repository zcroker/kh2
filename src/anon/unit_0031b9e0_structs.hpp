#pragma once
// Field layouts for objects used in unit_0031b9e0.cpp.
// Only offsets seen in that file are named; names say how the code uses a field.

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
        n0031b9e0::F112 bits;
        u32 word;
    } flags_70;
    n0031b9e0::F116 flags_74;   // 0x74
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

// The object at dk_obj2d_heap + 0x14: deleting destructors hand freed memory to vtable slot 1.
struct Allocator00347f80;
struct Allocator00347f80Vt {
    void* fn_0;
    void (*free)(Allocator00347f80*, void*);  // 0x4
};
struct Allocator00347f80 {
    Allocator00347f80Vt* vt;
};
struct Sys00347f80 {
    u8 pad_0[0x14];
    Allocator00347f80* alloc;  // 0x14
};
typedef char check_Sys00347f80_alloc[(offsetof(Sys00347f80, alloc) == 0x14) ? 1 : -1];

// dk panel objects built by the constructors in this unit (0x31bc58, 0x31bcf8, 0x31bd98).
// Sequence body (0x158 bytes) comes from unit_0014ecb8_structs.hpp.
#include "./unit_0014ecb8_structs.hpp"

// One sprite element (0x198 bytes): vtable, a word at 0xc, a sequence at 0x18.
struct DkSprite198 {
    u32 vt;                     // 0x00
    u8 pad_4[8];
    u32 field_c;                // 0x0c
    u8 pad_10[8];
    DkSequenceLayout seq;       // 0x18: built by func_00239700
    u8 pad_170[0x28];
};
typedef char check_DkSprite198_seq[(offsetof(DkSprite198, seq) == 0x18) ? 1 : -1];
typedef char check_DkSprite198_size[(sizeof(DkSprite198) == 0x198) ? 1 : -1];

// The panels start with two base sub-objects (multiple inheritance), each with a vtable and a word at 0xc.
struct DkPanelBase0 {
    u32 vt;                     // 0x00
    u8 pad_4[8];
    u32 field_c;                // 0x0c
    u8 pad_10[0x20];
};
struct DkPanelBase30 {
    u32 vt;                     // 0x00
    u8 pad_4[8];
    u32 field_c;                // 0x0c
    u8 pad_10[0x10];
};
// Common start of the panels (0x1f0 bytes): the two bases and a member at 0x50.
struct DkPanelHead {
    DkPanelBase0 base0;         // 0x00
    DkPanelBase30 base30;       // 0x30
    u8 field_50[0x1a0];         // 0x50: built by func_002361a0
};
typedef char check_DkPanelHead_base30[(offsetof(DkPanelHead, base30) == 0x30) ? 1 : -1];
typedef char check_DkPanelHead_field_50[(offsetof(DkPanelHead, field_50) == 0x50) ? 1 : -1];
typedef char check_DkPanelHead_size[(sizeof(DkPanelHead) == 0x1f0) ? 1 : -1];

// dk::COUNTER (vtable dk_counter_vtable, constructor 0x31bc58): a sequence and 13 sprites.
struct DkCounter {
    DkPanelHead head;           // 0x000
    DkSequenceLayout seq_1f0;   // 0x1f0
    DkSprite198 sprites[13];    // 0x348
};
typedef char check_DkCounter_sprites[(offsetof(DkCounter, sprites) == 0x348) ? 1 : -1];

// dk::MISSION_GAUGE (vtable dk_mission_gauge_vtable, constructor 0x31bcf8): a sequence and 5 sprites.
struct DkMissionGauge {
    DkPanelHead head;           // 0x000
    DkSequenceLayout seq_1f0;   // 0x1f0
    DkSprite198 sprites[5];     // 0x348
};
typedef char check_DkMissionGauge_sprites[(offsetof(DkMissionGauge, sprites) == 0x348) ? 1 : -1];
typedef char check_DkMissionGauge_size[(sizeof(DkMissionGauge) == 0xb40) ? 1 : -1];

// dk::TIMER (vtable dk_timer_vtable, constructor 0x31bd98): 10 + 4 sprites, a sequence, a word.
struct DkTimer {
    DkPanelHead head;           // 0x0000
    DkSprite198 sprites_a[10];  // 0x01f0
    DkSprite198 sprites_b[4];   // 0x11e0
    DkSequenceLayout seq_1840;  // 0x1840
    u32 field_1998;             // 0x1998
};
typedef char check_DkTimer_sprites_b[(offsetof(DkTimer, sprites_b) == 0x11e0) ? 1 : -1];
typedef char check_DkTimer_seq_1840[(offsetof(DkTimer, seq_1840) == 0x1840) ? 1 : -1];
typedef char check_DkTimer_field_1998[(offsetof(DkTimer, field_1998) == 0x1998) ? 1 : -1];

// A sequence element with its own vtable (0x158 bytes); slot 0 destroys it.
struct DkSeqElem {
    u32 vt;                     // 0x00
    u8 pad_4[0x154];
};
typedef char check_DkSeqElem_size[(sizeof(DkSeqElem) == 0x158) ? 1 : -1];

// dk::GET_MUNNY (vtable dk_get_munny_vtable) and dk::NEXT_EXP (vtable dk_next_exp_vtable): a sprite and 7 sequences.
struct DkNumberPanel {
    u32 vt;                     // 0x000
    u8 pad_4[8];
    u32 field_c;                // 0x00c
    u8 pad_10[0x20];
    DkSprite198 sprite_30;      // 0x030
    DkSeqElem seqs[7];          // 0x1c8
};
typedef char check_DkNumberPanel_sprite_30[(offsetof(DkNumberPanel, sprite_30) == 0x30) ? 1 : -1];
typedef char check_DkNumberPanel_seqs[(offsetof(DkNumberPanel, seqs) == 0x1c8) ? 1 : -1];
typedef char check_DkNumberPanel_size[(sizeof(DkNumberPanel) == 0xb30) ? 1 : -1];

// dk::INFORMATION_WINDOW (vtable dk_information_window_vtable): an Obj2D-based sprite at 0x30 and a sprite at 0x230.
struct DkInfoWindow {
    u32 vt;                     // 0x000
    u8 pad_4[0x2c];
    DkSprite198 obj_30;         // 0x030: torn down with dk__Obj2D__dtor_base
    u8 pad_1c8[0x68];
    DkSprite198 sprite_230;     // 0x230
};
typedef char check_DkInfoWindow_obj_30[(offsetof(DkInfoWindow, obj_30) == 0x30) ? 1 : -1];
typedef char check_DkInfoWindow_sprite_230[(offsetof(DkInfoWindow, sprite_230) == 0x230) ? 1 : -1];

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
    u32 vt;                         // 0x0000
    u8 pad_4[0x3c];
    u8 face[0x354];                 // 0x0040: dk::FACE
    DkSprite198 sprite_394;         // 0x0394
    DkSprite198 sprite_52c;         // 0x052c
    DkSprite198 sprites_6c4[2];     // 0x06c4
    DkSprite198 sprites_9f4[2];     // 0x09f4
    DkSprite198 sprites_d24[2];     // 0x0d24
    DkSprite198 sprites_1054[2];    // 0x1054
    u8 pad_1384[0xc];
    DkElem350 elems_1390[2];        // 0x1390
    DkElem19c elems_1a30[15];       // 0x1a30
    u8 pad_3254[0xc];
    u32 vt_3260;                    // 0x3260
    u8 pad_3264[0x1c];
    u32 vt_3280;                    // 0x3280: start of a member set up by set_vtbl_3486a8_c
    u8 pad_3284[0x12c];
    DkElem250 elems_33b0[4];        // 0x33b0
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
    DkSprite198 sprite;         // 0x000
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
    u32 vt;                         // 0x000
    u8 pad_4[0x3c];
    u8 face[0x354];                 // 0x040: dk::FACE
    DkElem19c elems_394[4];         // 0x394
    u8 pad_a04[0xc];
    DkElem250 elems_a10[5];         // 0xa10
};
typedef char check_DkObj0034a848_elems_394[(offsetof(DkObj0034a848, elems_394) == 0x394) ? 1 : -1];
typedef char check_DkObj0034a848_elems_a10[(offsetof(DkObj0034a848, elems_a10) == 0xa10) ? 1 : -1];
typedef char check_DkObj0034a848_size[(sizeof(DkObj0034a848) == 0x15a0) ? 1 : -1];
