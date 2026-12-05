#pragma once
// pppPart layouts as seen through raw offsets in unit_001e8ac8.cpp.
// Only fields that the unit touches are named; everything else is padding.
// PppMng8ac8 is the same object as PppPartMng in unit_001e0cb8_obj.h (that header names other fields).
#include <stddef.h>
#include "../common/types.h"
#include "unit_001fb350_obj.h"  // PppCmd (program command: offs[] = work area offsets)

#define PPP8AC8_CHECK(T, f, o) typedef char check8ac8_##T##_##f[(offsetof(T, f) == (o)) ? 1 : -1]

// One 16-byte emitter entry of PppMng8ac8::emit (passed to pppCreatePObject).
struct PppEmit8ac8 {
    u32 field_0;           // 0x00
    u8* obj;               // 0x04 object made by pppCreatePObject (pppRunPartExec)
    s32 start;             // 0x08 time at which the object is made; 0x7fffffff once made
    u32 field_c;           // 0x0c
};

// Particle part manager (336 bytes; the current one is ppp_part_mng).
struct PppMng8ac8 {
    u8 pad_0x0[0x40];
    f32 field_40;          // 0x40 scale factor read by pppChrScl*Matrix
    f32 field_44;          // 0x44 scale factor read by pppChrScl*Matrix
    u8 pad_0x48[0xc];
    s32 end_time;          // 0x54 run ends when time reaches this (no loop)
    s32 time;              // 0x58 += 0x1000 each step
    s32 prev_time;         // 0x5c time before the last step
    u8 pad_0x60[8];
    s32 n_emit;            // 0x68 number of entries in emit
    u8 pad_0x6c[8];
    u8* first;             // 0x74 object list
    u8 pad_0x78[8];
    PppEmit8ac8* emit;     // 0x80
    u8 loop;               // 0x84 nonzero: run loops
    u8 loop_end;           // 0x85 set to 1 by pppLoopEnd
    u8 pad_0x86[0x22];
    u64 flags;             // 0xa8 nonzero bits under 0xff0000ff00 stop the update
    u8 pad_0xb0[0xa0];
};
PPP8AC8_CHECK(PppMng8ac8, field_40, 0x40);
PPP8AC8_CHECK(PppMng8ac8, end_time, 0x54);
PPP8AC8_CHECK(PppMng8ac8, time, 0x58);
PPP8AC8_CHECK(PppMng8ac8, n_emit, 0x68);
PPP8AC8_CHECK(PppMng8ac8, first, 0x74);
PPP8AC8_CHECK(PppMng8ac8, emit, 0x80);
PPP8AC8_CHECK(PppMng8ac8, loop_end, 0x85);
PPP8AC8_CHECK(PppMng8ac8, flags, 0xa8);
typedef char check8ac8_PppMng8ac8_size[(sizeof(PppMng8ac8) == 0x150) ? 1 : -1];
typedef char check8ac8_PppEmit8ac8_size[(sizeof(PppEmit8ac8) == 16) ? 1 : -1];

// Particle object (made by pppCreatePObject; the current one is ppp_cur_pobj).
// Program work areas live at this + PppCmd::offs[i] + 0xa0.
struct PppPObj8ac8 {
    u8* next;              // 0x00
    union { u32 owner; u8* owner_p; PppPObj8ac8* owner_obj; };  // 0x04 set by the creator (owner_obj->mtx: pppVertexAttend)
    u8* data;              // 0x08 part data (byte 14: draw hook index)
    s32 id;                // 0x0c
    f32 mtx[4][4];         // 0x10 local matrix (row 3 = translation)
    f32 mtx2[4][4];        // 0x50 draw matrix (pppDrawMatrixWood)
    s32 field_90;          // 0x90
    s32 field_94;          // 0x94
    u8 pad_0x98[4];
    u8 field_9c;           // 0x9c cleared after creation (pppRunPartExec)
    u8 pad_0x9d[3];
    u8 work[1];            // 0xa0 start of the work areas
};
PPP8AC8_CHECK(PppPObj8ac8, owner, 0x4);
PPP8AC8_CHECK(PppPObj8ac8, data, 0x8);
PPP8AC8_CHECK(PppPObj8ac8, mtx, 0x10);
PPP8AC8_CHECK(PppPObj8ac8, mtx2, 0x50);
PPP8AC8_CHECK(PppPObj8ac8, field_9c, 0x9c);
PPP8AC8_CHECK(PppPObj8ac8, work, 0xa0);

// Parameter of the programs that make one object from an emitter entry
// (pppVertexApLcCreatePObject, ppp_create_child_pobject_u16).
struct PppPrmCreate8ac8 {
    s32 id;                // 0x00
    u8 pad_0x4[8];
    s32 emit;              // 0x0c index into PppMng8ac8::emit, -1 = none
    union { s32 off; u32 off_u; };  // 0x10 work area offset in the new object
};
PPP8AC8_CHECK(PppPrmCreate8ac8, emit, 0xc);
PPP8AC8_CHECK(PppPrmCreate8ac8, off, 0x10);

// Common head of a program parameter block.
struct PppPrmHdr8ac8 {
    s32 id;                // 0x00
    u32 field_4;           // 0x04 (pppDrawHookDraw: stored in the work area and passed to the hook)
};
PPP8AC8_CHECK(PppPrmHdr8ac8, field_4, 0x4);

// Work area of pppVtMime (freed by pppVtMimeDes).
struct PppWorkVtMime8ac8 {
    u8 pad_0x0[0xc];
    void* buf;             // 0x0c freed with pppFree
};
PPP8AC8_CHECK(PppWorkVtMime8ac8, buf, 0xc);

// Parameter of pppVertexAttend.
struct PppPrmVtx8ac8 {
    s32 id;                // 0x00
    u8 pad_0x4[8];
    s16 vtx;               // 0x0c table index, < 0 = none
};
PPP8AC8_CHECK(PppPrmVtx8ac8, vtx, 0xc);

// 36-byte record of the particle resource's set table (ppp_data_header + 0x10).
struct PppSet8ac8 {
    s16 field_0;           // 0x00
    u8 pad_0x2[0x12];
    void* pts;             // 0x14 vertex data (s16 x/y/z triples)
    u8 pad_0x18[4];
    void* mdl;             // 0x1c model (ppp_model_make_packet, unit_001ef780)
    s32 field_20;          // 0x20 third argument of ppp_model_make_packet
};
PPP8AC8_CHECK(PppSet8ac8, mdl, 0x1c);
PPP8AC8_CHECK(PppSet8ac8, field_20, 0x20);
PPP8AC8_CHECK(PppSet8ac8, pts, 0x14);
typedef char check8ac8_PppSet8ac8_size[(sizeof(PppSet8ac8) == 36) ? 1 : -1];
