#pragma once
// ryj::LAST_XEMNUS_LASER layouts as seen through raw offsets in unit_001e0cb8.cpp.
// Only fields that the unit touches are named; everything else is padding.
#include <stddef.h>
#include "../common/types.h"

// One 64-byte slot of RyjXLaserMng::slots (indexed by RyjLaser::slot).
struct RyjLaserSlot {
    u8 pad_0x0[0x20];
    u8 field_20[0x10];     // 0x20 address returned by entry64_by_field32_b
    u8 field_30[0xc];      // 0x30 address returned by entry64_by_field32
    u32 field_3c;          // 0x3c cleared by clear_entry_field60; byte 0 read by ryj_laser_state1_ramp_up
};

// ryj::LASER (48 bytes, RyjXLaserMng::lasers[nlasers]).
struct RyjLaser {
    u8 pad_0x0[0x20];      // 0x00, 0x10: two vectors (set by ryj_laser_set_matrix_pos / ryj_laser_set_matrix_dir)
    s32 slot;              // 0x20 index into RyjXLaserMng::slots (set by ryj_laser_init_index)
    s32 state;             // 0x24 switch in ryj__LASER__exec_state
    union { f32 timer; u32 timer_u; };  // 0x28
    u8 pad_0x2c[4];
};

// One 16-byte entry of RyjXLaserMng::parts (200 of them, filled by ryj_xlaser_parts_add).
struct RyjXLaserPart {
    u8 field_0[12];
    u8 field_c;            // 0x0c 0 = free
    u8 field_d;            // 0x0d
    u8 field_e;            // 0x0e
    u8 field_f;            // 0x0f
};

// ryj::LAST_XEMNUS_LASER (0xe10 bytes, AREA_Alloc(3600) in ryj__LAST_XEMNUS_LASER__Start;
// the live one is pointed to by D_00352bd0).
struct RyjXLaserMng {
    u8 field_0[160];       // 0x000
    u8 field_a0[160];      // 0x0a0
    RyjXLaserPart parts[200];  // 0x140
    s32 state;             // 0xdc0 switch in ryj__LAST_XEMNUS_LASER__exec_state
    u8* slots;             // 0xdc4 RyjLaserSlot[nlasers]
    u8* lasers;            // 0xdc8 RyjLaser[nlasers]
    s32 nlasers;           // 0xdcc
    u8* obj;               // 0xdd0 checked with YS__OBJ__is_exist
    u32 field_dd4;         // 0xdd4 freed with func_001dc920
    u32 field_dd8;         // 0xdd8 freed with func_001dc920
    u32 field_ddc;         // 0xddc freed with func_001dc920
    u32 field_de0;         // 0xde0 freed with func_001dc920
    union { f32 field_de4; s32 field_de4_i; };  // 0xde4 timer (+= dk_vsync_func_frame_time each frame)
    union { f32 field_de8; s32 field_de8_i; };  // 0xde8 timer (+= dk_vsync_func_frame_time each frame)
    s32 field_dec;         // 0xdec countdown over lasers
    s32 combo_group;       // 0xdf0 ATTACK_CHECK::NewComboGroup
    union { f32 field_df4; s32 field_df4_i; };  // 0xdf4
    f32 field_df8;         // 0xdf8
    union { f32 field_dfc; s32 field_dfc_i; };  // 0xdfc
    s32 field_e00;         // 0xe00 handle, -1 = none (SOUND__createSe / SOUND__destroySe)
    u8 pad_0xe04[0xc];
};

#define RYJ_CHECK(T, f, o) typedef char check_##T##_##f[(offsetof(T, f) == (o)) ? 1 : -1]
RYJ_CHECK(RyjLaserSlot, field_3c, 0x3c);
RYJ_CHECK(RyjLaser, slot, 0x20);
RYJ_CHECK(RyjLaser, timer, 0x28);
RYJ_CHECK(RyjXLaserMng, parts, 0x140);
RYJ_CHECK(RyjXLaserMng, state, 0xdc0);
RYJ_CHECK(RyjXLaserMng, obj, 0xdd0);
RYJ_CHECK(RyjXLaserMng, field_de4, 0xde4);
RYJ_CHECK(RyjXLaserMng, combo_group, 0xdf0);
RYJ_CHECK(RyjXLaserMng, field_e00, 0xe00);
typedef char check_RyjLaserSlot_size[(sizeof(RyjLaserSlot) == 64) ? 1 : -1];
typedef char check_RyjLaser_size[(sizeof(RyjLaser) == 48) ? 1 : -1];
typedef char check_RyjXLaserPart_size[(sizeof(RyjXLaserPart) == 16) ? 1 : -1];
typedef char check_RyjXLaserMng_size[(sizeof(RyjXLaserMng) == 0xe10) ? 1 : -1];

// pppPartMng (particle part manager, 336 bytes: ppp_part_mng_clear clears 336, pppDeleteMng).
struct PppPartMng {
    u8 pad_0x0[0x74];
    u8* first;             // 0x74 object list (each freed with pppAllFreePObject; next at +0)
    u8 pad_0x78[8];
    u32 field_80;          // 0x80 freed with pppFree
    u8 field_84;           // 0x84
    u8 loop_end;           // 0x85 set to 1 by pppLoopEnd
    u16 field_86;          // 0x86 (8 after ppp_part_mng_clear)
    u32 field_88;          // 0x88 data passed to pppStartPartMng
    union { u8* field_8c; s32 field_8c_i; };  // 0x8c part data (bit masks at +0xc0/+0xd0/+0xe0)
    u8 pad_0x90;
    u8 field_91;           // 0x91 passed to ppp_vcache_alloc (ppp_vcache_alloc_tex)
    u8 field_92;           // 0x92 passed to ppp_vcache_alloc (ppp_vcache_alloc_clut)
    u8 field_93;           // 0x93 index set by pppStartPartMng
    u32 field_94;          // 0x94
    u8 pad_0x98[4];
    u16 field_9c;          // 0x9c set by ppp_vcache_alloc_tex
    u16 field_9e;          // 0x9e set by ppp_vcache_alloc_clut
    u32 field_a0;          // 0xa0
    f32 field_a4;          // 0xa4 > 0 means waiting (pppPartMngIsWaiting)
    u8 mode;               // 0xa8 draw mode (pppSetDrawFirst / pppSetDrawLast)
    u8 stop;               // 0xa9 set by pppStopParticle
    u8 pad_0xaa[0xc4 - 0xaa];
    s32 field_c4;          // 0xc4 (ppp_format_performance prints the s32 fields below)
    u8 pad_0xc8[0xc];
    s32 field_d4;          // 0xd4
    u8 pad_0xd8[0xc];
    s32 field_e4;          // 0xe4
    u8 pad_0xe8[0xc];
    s32 field_f4;          // 0xf4
    u8 pad_0xf8[0xc];
    s32 field_104;         // 0x104
    s32 field_108;         // 0x108
    u8 pad_0x10c[8];
    s32 field_114;         // 0x114
    s32 field_118;         // 0x118
    u8 pad_0x11c[0x144 - 0x11c];
    s32 field_144;         // 0x144
    u8 pad_0x148[8];
};
RYJ_CHECK(PppPartMng, first, 0x74);
RYJ_CHECK(PppPartMng, field_80, 0x80);
RYJ_CHECK(PppPartMng, field_86, 0x86);
RYJ_CHECK(PppPartMng, field_91, 0x91);
RYJ_CHECK(PppPartMng, field_94, 0x94);
RYJ_CHECK(PppPartMng, field_9c, 0x9c);
RYJ_CHECK(PppPartMng, field_a4, 0xa4);
RYJ_CHECK(PppPartMng, stop, 0xa9);
RYJ_CHECK(PppPartMng, field_8c, 0x8c);
RYJ_CHECK(PppPartMng, field_c4, 0xc4);
RYJ_CHECK(PppPartMng, field_f4, 0xf4);
RYJ_CHECK(PppPartMng, field_104, 0x104);
RYJ_CHECK(PppPartMng, field_114, 0x114);
RYJ_CHECK(PppPartMng, field_144, 0x144);
typedef char check_PppPartMng_size[(sizeof(PppPartMng) == 0x150) ? 1 : -1];

// pppCreateHeap / pppAlloc heap header and block header (same layout as W2381Heap / W2381Blk).
struct PppHeapBlk {
    u32 next;              // 0x00
    u32 prev;              // 0x04
    u32 used;              // 0x08
    u32 pad_0xc;
};
struct PppHeap {
    u32 cur;               // 0x00
    u32 first;             // 0x04 first block
    u32 last;              // 0x08 last block (16 bytes before the end)
    u32 total;             // 0x0c
};
RYJ_CHECK(PppHeapBlk, used, 0x8);
RYJ_CHECK(PppHeap, total, 0xc);

// 16-byte record reset by obj_dec_timer (obj_dec_timer; seven of them per object from +224).
struct PppDecTimer {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u8 field_c;            // counts down; wraps to 60
    u8 field_d;
    u8 pad_0xe[2];
};
RYJ_CHECK(PppDecTimer, field_c, 0xc);
typedef char check_PppDecTimer_size[(sizeof(PppDecTimer) == 16) ? 1 : -1];

// Image/CLUT header used by ppp_clut_load_image (same layout as Hdr1e in dpd_set_monochrome_clut_data).
struct PppImageHdr {
    s16 field_0;
    s16 field_2;           // 0x02 VRAM position (0 = none)
    s16 field_4;
    s16 psm;               // 0x06 GS pixel format (19 = PSMT8, 20 = PSMT4)
    u8 pad_0x8[0x10];
    s32 data_off;          // 0x18 image data at this + data_off + 32
    u8 pad_0x1c[2];
    s16 field_1e;          // 0x1e
};
RYJ_CHECK(PppImageHdr, psm, 0x6);
RYJ_CHECK(PppImageHdr, data_off, 0x18);
RYJ_CHECK(PppImageHdr, field_1e, 0x1e);

// Record body read by dpd_set_rsd_data (16 bytes after the record header).
struct PppRec3e48 {
    u8 pad_0x0[8];
    s32 off_8;             // 0x08 offset from this body
    s32 off_c;             // 0x0c offset from this body
    s16 field_10;
    s16 field_12;
    s16 field_14;
};
RYJ_CHECK(PppRec3e48, field_14, 0x14);
// 16-byte record header (body follows at +16); read by dpd_set_shape_tex, dpd_set_rsd_tex,
// dpd_set_shape_data and dpd_set_rsd_data.
struct PppRecHdr {
    s16 id;                // 0x00 table index (< 128)
    s16 field_2;           // 0x02
    s16 field_4;           // 0x04
    u8 pad_0x6[2];
    u32 field_8;           // 0x08
    u8 pad_0xc[4];
};
RYJ_CHECK(PppRecHdr, field_8, 0x8);
// Record read by dpd_set_vsf_data.
struct PppRec4028 {
    s32 id;                // 0x00 index into D_00354248
    u16 field_4;           // 0x04
    u8 pad_0x6[2];
    u16 field_8;           // 0x08
};
RYJ_CHECK(PppRec4028, field_8, 0x8);

// PDT block (at +0x110 of the pdt data; pppInitPdt / pppMovePdt).
struct PppPdtHdr {
    u8 pad_0x0[8];
    s32 off_a;             // 0x08 offset of a counted s32 list
    s32 off_b;             // 0x0c offset of a counted s32 list
    s32 field_10;          // 0x10 first node (0 = none)
};
RYJ_CHECK(PppPdtHdr, field_10, 0x10);
// PDT node (linked through field 0).
struct PppPdtNode {
    u32 next;              // 0x00
    u8 pad_0x4[0x22];
    s16 count;             // 0x26 entries at 0x28 (16 bytes each)
};
RYJ_CHECK(PppPdtNode, count, 0x26);

// Handler in the table walked by ppp_mng_run_handlers_slot16.
struct PppHandler {
    u8 pad_0x0[0x10];
    void (*fn)(u8*);       // 0x10 optional callback
};
RYJ_CHECK(PppHandler, fn, 0x10);

// Header of the part data walked by dpd_relocate_rsd_texp_clutp.
struct PppPartDataHdr {
    u32 field_0;
    s32 field_4;           // 0x04 offset of the first record from this header
};
// Global at D_01d9eab4 (func_001e2b68 clears field_4).
struct PppGlobal1d9eab4 {
    u32 field_0;
    u32 field_4;
};
