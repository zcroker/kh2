#pragma once
// Field layout of a dk::BgObj (map background object), as the code in bgobj.cpp uses it.
// Plain types only, so any struct view in bgobj.cpp can cast to it without changing code.
#include "../../common/types.h"

struct BgObjPosData;  // the map position entry an object was placed from (id at +0x24)

struct BgObjData {
    void* vt;                  // 0x000
    void* model;               // 0x004 model resource (vtable: +0x10 bounds, +0x24 create)
    u8 pad_0x8[8];
    f32 mtx[4][4];             // 0x010 world matrix (identity, rotateXYZ(rot), +pos, *scale)
    f32 pos[4];                // 0x050
    f32 rot[4];                // 0x060
    f32 scale[4];              // 0x070
    BgObjData* next;           // 0x080 next object on the all-objects list
    BgObjData* dnext;          // 0x084 next object on the draw list
    u8 pad_0x88[8];
    u8 bound[128];             // 0x090 bounding-box corners (8 qwords)
    u8 motion[112];            // 0x110 motion (animation) sub-object
    u32 state;                 // 0x180 bit 1 stopped, bit 2 has motion, bit 4 hidden
    u8 ent[32];                // 0x184
    u8 color[4];               // 0x1a4 base colour r, g, b, a
    s32 group;                 // 0x1a8 group id (show/hide/stop by group)
    u32 field_1ac;             // 0x1ac
    u32 field_1b0;             // 0x1b0 (getNth counts objects where this is 0)
    u8 pad_0x1b4[12];
    u32 gfx;                   // 0x1c0 model object (first word of the draw object at 0x1c0)
    u8 pad_0x1c4[4];
    u32 field_1c8;             // 0x1c8
    u8 pad_0x1cc[4];
    u8 field_1d0[4];           // 0x1d0
    u8 pad_0x1d4[24];
    u32 field_1ec;             // 0x1ec
    u8 pad_0x1f0[4];
    void* ents;                // 0x1f4
    u8 pad_0x1f8[8];
    f32 mtx2[4][4];            // 0x200
    u8 pad_0x240[64];
    f32 pos2[4];               // 0x280
    f32 box[6];                // 0x290 min x, y, z, max x, y, z
    u8 color2[4];              // 0x2a8 base colour scaled by (r, g, b)/128
    u8 pad_0x2ac[12];
    u32 flags;                 // 0x2b8 bit 0x80 model LOD, bit 0x100 parts LOD
    void* pbound;              // 0x2bc
    u8 pad_0x2c0[20];
    BgObjPosData* bop;         // 0x2d4 map position entry
};

#define BGOBJ_CHECK(f, off) typedef char check_BgObjData_##f[((u32)&((BgObjData*)0)->f == (off)) ? 1 : -1]
BGOBJ_CHECK(model, 0x4);
BGOBJ_CHECK(mtx, 0x10);
BGOBJ_CHECK(pos, 0x50);
BGOBJ_CHECK(rot, 0x60);
BGOBJ_CHECK(scale, 0x70);
BGOBJ_CHECK(next, 0x80);
BGOBJ_CHECK(dnext, 0x84);
BGOBJ_CHECK(bound, 0x90);
BGOBJ_CHECK(motion, 0x110);
BGOBJ_CHECK(state, 0x180);
BGOBJ_CHECK(ent, 0x184);
BGOBJ_CHECK(color, 0x1a4);
BGOBJ_CHECK(group, 0x1a8);
BGOBJ_CHECK(field_1b0, 0x1b0);
BGOBJ_CHECK(gfx, 0x1c0);
BGOBJ_CHECK(field_1c8, 0x1c8);
BGOBJ_CHECK(field_1d0, 0x1d0);
BGOBJ_CHECK(field_1ec, 0x1ec);
BGOBJ_CHECK(ents, 0x1f4);
BGOBJ_CHECK(mtx2, 0x200);
BGOBJ_CHECK(pos2, 0x280);
BGOBJ_CHECK(box, 0x290);
BGOBJ_CHECK(color2, 0x2a8);
BGOBJ_CHECK(flags, 0x2b8);
BGOBJ_CHECK(pbound, 0x2bc);
BGOBJ_CHECK(bop, 0x2d4);
#undef BGOBJ_CHECK
