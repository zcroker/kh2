#pragma once
// Field layouts of the ppp particle system: the part manager (0x150 bytes; the current one is
// ppp_part_mng, the global at D_01d9e6e0) and the particle object (0xa4 bytes plus its work areas,
// made by pppCreatePObject; the current one is ppp_cur_pobj).
// Users: unit_001e0cb8, unit_001e8ac8 and the units that include unit_001e8ac8_ppp.h,
// unit_001fa1b8, unit_001fb350 and the units that include unit_001fb350_obj.h.
// Offsets that views typed differently are anonymous unions (one member per type).
#include <stddef.h>
#include "../common/types.h"

// One 16-byte emitter entry of PppMng::emit (passed to pppCreatePObject).
struct PppEmit {
    u32 field_0;           // 0x00
    u8* obj;               // 0x04 object made by pppCreatePObject (pppRunPartExec)
    s32 start;             // 0x08 time at which the object is made; 0x7fffffff once made
    u32 field_c;           // 0x0c
};

// Particle part manager.
struct PppMng {
    u8 pad_0x0[0x30];
    f32 col_scale[4];      // 0x30 colour scale (r, g, b, a)
    f32 chr_scale_x;          // 0x40 scale factor read by pppChrScl*Matrix
    f32 chr_scale_y;          // 0x44 scale factor read by pppChrScl*Matrix
    u8 pad_0x48[0xc];
    s32 end_time;          // 0x54 run ends when time reaches this (no loop)
    s32 time;              // 0x58 += 0x1000 each step
    s32 prev_time;         // 0x5c time before the last step
    u8 pad_0x60[8];
    s32 n_emit;            // 0x68 number of entries in emit
    u8 pad_0x6c[8];
    u8* first;             // 0x74 object list (each freed with pppAllFreePObject; next at +0)
    u8 pad_0x78[8];
    union {                // 0x80 emitter table (16-byte entries), freed with pppFree
        PppEmit* emit;
        u8* tbl;
        u32 field_80;
    };
    u8 loop;               // 0x84 nonzero: run loops
    u8 loop_end;           // 0x85 set to 1 by pppLoopEnd
    u16 field_86;          // 0x86 (8 after ppp_part_mng_clear)
    u32 part_data;          // 0x88 data passed to pppStartPartMng
    union { u8* field_8c; s32 field_8c_i; };  // 0x8c part data (bit masks at +0xc0/+0xd0/+0xe0)
    u8 pad_0x90;
    u8 tex_blocks;           // 0x91 passed to ppp_vcache_alloc (ppp_vcache_alloc_tex)
    u8 clut_blocks;           // 0x92 passed to ppp_vcache_alloc (ppp_vcache_alloc_clut)
    u8 part_index;           // 0x93 index set by pppStartPartMng
    u32 field_94;          // 0x94
    u8 pad_0x98[4];
    u16 tex_tbp;          // 0x9c set by ppp_vcache_alloc_tex
    u16 clut_cbp;          // 0x9e set by ppp_vcache_alloc_clut
    u32 field_a0;          // 0xa0
    f32 wait_time;          // 0xa4 > 0 means waiting (pppPartMngIsWaiting)
    union {                // 0xa8
        u64 flags;         // nonzero bits under 0xff0000ff00 stop the update
        struct {
            u8 mode;       // 0xa8 draw mode (pppSetDrawFirst / pppSetDrawLast)
            u8 stop;       // 0xa9 set by pppStopParticle
        };
    };
    u8 pad_0xb0[0xc4 - 0xb0];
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
#define PPP_CHECK(T, f, o) typedef char check_ppp_##T##_##f[(offsetof(T, f) == (o)) ? 1 : -1]
PPP_CHECK(PppMng, col_scale, 0x30);
PPP_CHECK(PppMng, chr_scale_x, 0x40);
PPP_CHECK(PppMng, end_time, 0x54);
PPP_CHECK(PppMng, time, 0x58);
PPP_CHECK(PppMng, n_emit, 0x68);
PPP_CHECK(PppMng, first, 0x74);
PPP_CHECK(PppMng, emit, 0x80);
PPP_CHECK(PppMng, loop_end, 0x85);
PPP_CHECK(PppMng, field_86, 0x86);
PPP_CHECK(PppMng, field_8c, 0x8c);
PPP_CHECK(PppMng, tex_blocks, 0x91);
PPP_CHECK(PppMng, field_94, 0x94);
PPP_CHECK(PppMng, tex_tbp, 0x9c);
PPP_CHECK(PppMng, wait_time, 0xa4);
PPP_CHECK(PppMng, flags, 0xa8);
PPP_CHECK(PppMng, stop, 0xa9);
PPP_CHECK(PppMng, field_c4, 0xc4);
PPP_CHECK(PppMng, field_f4, 0xf4);
PPP_CHECK(PppMng, field_104, 0x104);
PPP_CHECK(PppMng, field_114, 0x114);
PPP_CHECK(PppMng, field_144, 0x144);
typedef char check_ppp_PppMng_size[(sizeof(PppMng) == 0x150) ? 1 : -1];

// Particle object. Program work areas live at this + PppCmd::offs[i] + 0xa0.
struct PppPObj {
    u8* next;              // 0x00
    union {                // 0x04 set by the creator (pppKeHitBorn; owner_obj->mtx: pppVertexAttend)
        u32 owner;
        u8* owner_p;
        PppPObj* owner_obj;
    };
    u8* data;              // 0x08 part data (byte 14: draw hook index)
    s32 id;                // 0x0c compared with the program parameter's id before it is applied
    f32 mtx[4][4];         // 0x10 local matrix (row 3 = translation)
    f32 mtx2[4][4];        // 0x50 draw matrix (pppDrawMatrixWood)
    s32 field_90;          // 0x90
    s32 field_94;          // 0x94
    u8 pad_0x98[4];
    u8 field_9c;           // 0x9c cleared after creation (pppRunPartExec)
    u8 field_9d;           // 0x9d
    u8 pad_0x9e[2];
    u8 work[1];            // 0xa0 start of the work areas
};
PPP_CHECK(PppPObj, owner, 0x4);
PPP_CHECK(PppPObj, data, 0x8);
PPP_CHECK(PppPObj, id, 0xc);
PPP_CHECK(PppPObj, mtx, 0x10);
PPP_CHECK(PppPObj, mtx2, 0x50);
PPP_CHECK(PppPObj, field_9c, 0x9c);
PPP_CHECK(PppPObj, field_9d, 0x9d);
PPP_CHECK(PppPObj, work, 0xa0);
typedef char check_ppp_PppPObj_size[(sizeof(PppPObj) == 0xa4) ? 1 : -1];
