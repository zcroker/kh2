#pragma once

#include "../../common/types.h"

namespace dk {

#define DK_SPRITE_OFF(T, f) ((u32)&((T*)0)->f)
#define DK_SPRITE_CHECK(T, f, off) typedef char check_##T##_##f[(DK_SPRITE_OFF(T, f) == (off)) ? 1 : -1]

// dk::Sprite (0x198 bytes): vtable, flag word at 0x0c, YI::SEQUENCE at 0x18.
struct SpriteLayout {
    u32* vt;            // 0x000 vtable
    char _pad4[8];
    u32 flags;          // 0x00c bit 0x100 skips Sprite3D::update
    char _pad10[8];
    u8 seq[0x158];      // 0x018 YI::SEQUENCE (size unknown)
    s32 posX;           // 0x170
    s32 posY;           // 0x174
    s32 offsetX;        // 0x178
    s32 offsetY;        // 0x17c
    f32 field_180;      // 0x180 set to 1.0 by initWork
    s32 field_184;      // 0x184
    s32 field_188;      // 0x188 set to -1 by initSqd
    u32 parent;         // 0x18c sprite this one follows (dk_sprite_set_parent)
    u32 field_190;      // 0x190 (func_0031ac78)
    u8 field_194;       // 0x194
    u8 field_195;       // 0x195
    u8 _pad196[2];
};
DK_SPRITE_CHECK(SpriteLayout, flags, 0xc);
DK_SPRITE_CHECK(SpriteLayout, seq, 0x18);
DK_SPRITE_CHECK(SpriteLayout, posX, 0x170);
DK_SPRITE_CHECK(SpriteLayout, field_180, 0x180);
DK_SPRITE_CHECK(SpriteLayout, parent, 0x18c);
DK_SPRITE_CHECK(SpriteLayout, field_195, 0x195);
typedef char check_SpriteLayout_size[(sizeof(SpriteLayout) == 0x198) ? 1 : -1];

// dk::SpriteMessage (0x1b4 bytes): a dk::Sprite followed by message fields.
struct SpriteMessageLayout {
    SpriteLayout sprite;  // 0x000
    u32 field_198;      // 0x198
    u32 field_19c;      // 0x19c
    u32 field_1a0;      // 0x1a0
    u32 color;          // 0x1a4 0x80E5E5E5 on create
    u32 field_1a8;      // 0x1a8
    u32 field_1ac;      // 0x1ac
    u32 field_1b0;      // 0x1b0
};
DK_SPRITE_CHECK(SpriteMessageLayout, color, 0x1a4);
DK_SPRITE_CHECK(SpriteMessageLayout, field_1b0, 0x1b0);

// dk::Sprite3D: a dk::Sprite placed at a 3D point.
struct Sprite3DLayout {
    SpriteLayout sprite;  // 0x000
    u8 _pad198[8];
    f32 pos3d[4];       // 0x1a0 projected by dk__Obj2D__get2DPos into posX/posY
    u32 field_1b0;      // 0x1b0 third word of the projected point
};
DK_SPRITE_CHECK(Sprite3DLayout, pos3d, 0x1a0);
DK_SPRITE_CHECK(Sprite3DLayout, field_1b0, 0x1b0);

class Sprite {
public:
    u32 getSeqActiveXY(s32&, s32&);
    void getSeqActiveXYAddOffset(s32&, s32&);
    void setPos(s32, s32);
    void getPos(s32&, s32&);
    void setOffsetPos(s32, s32);
    void getOffsetPos(s32&, s32&);
};

}  // namespace dk
