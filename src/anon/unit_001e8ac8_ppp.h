/*
 * Records of the particle ("ppp") effect programs that create objects and draw models.
 * PppPrmCreate8ac8 is the parameter of the programs that make one particle object from an emitter
 * entry; the other types are parameter headers, vertex records and a mime vtable. The part manager
 * and particle object come from unit_001fb350_obj.h. Used by unit_001e8ac8.cpp and about nine
 * other ppp units.
 */
#pragma once
// pppPart layouts as seen through raw offsets in unit_001e8ac8.cpp.
// Only fields that the unit touches are named; everything else is padding.
// The part manager, emitter entry and particle object are PppMng, PppEmit and PppPObj in ../ryj/ppp_obj.h.
#include <stddef.h>
#include "../common/types.h"
#include "../ryj/ppp_obj.h"
#include "unit_001fb350_obj.h"  // PppCmd (program command: offs[] = work area offsets)

#define PPP8AC8_CHECK(T, f, o) typedef char check8ac8_##T##_##f[(offsetof(T, f) == (o)) ? 1 : -1]

// Parameter of the programs that make one object from an emitter entry
// (pppVertexApLcCreatePObject, ppp_create_child_pobject_u16).
struct PppPrmCreate8ac8 {
    s32 id;                // 0x00
    u8 pad_0x4[8];
    s32 emit;              // 0x0c index into PppMng::emit, -1 = none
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
