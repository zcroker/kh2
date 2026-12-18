/*
 * System overview: 2D sprites (dk::Sprite family), field layout only.
 * What it models: dk::Sprite (0x198 bytes: Obj2D list links and flags, its TASK, a YiSequence
 * layout sequence, position and offset), dk::SpriteMessage (0x1b4, a sprite with text) and
 * dk::Sprite3D (probably a sprite placed in 3D). Used by many HUD and menu units.
 * Main struct: DkSprite.
 */
#pragma once
// dk::Sprite family field layouts: the one shared definition of each class.
// dk::Sprite (0x198 bytes, the stride of sprite arrays), dk::SpriteMessage (0x1b4) and dk::Sprite3D.
// Replaces the views dk::SpriteLayout / SpriteMessageLayout / Sprite3DLayout (sprite.hpp), DkSpriteLayout
// (unit_0014ecb8), DkSprite (unit_00153ea0), GpSprite / GpTextSprite (unit_0027f2b0), SelectItemSprite
// (unit_00288b00), Spr878 (unit_0028c878), DkSprite198 (unit_0031b9e0), DkObj408 (unit_003197d0),
// Elem408_321 / Elem436_321 (unit_00321728), WmLandingSeq (unit_002c2228), Obj2DData / SpriteMsgData
// (unit_0028f1e0), GLandingItem (unit_002ca0e0), TreasureSpriteBase (treasure_info_obj.hpp), WmTiSeqObj
// (unit_002c10e0), CmdDrawSprite (unit_0013a8b8), TzSelItem (unit_00242478).
#include "../../common/types.h"
#include "../../ishi/sequence_obj.h"
#include <stddef.h>

// dk::Sprite: vtable D_00347e60.
struct DkSprite {
    // 0x000 to 0x017 are the dk::Obj2D base (Obj2DData in unit_001391c8_structs.hpp).
    u32* vt;            // 0x000 vtable
    u32 next;           // 0x004 next node in the Obj2D manager's object list
    u32 next_queue;     // 0x008 next node in the manager's second list
    u32 flags;          // 0x00c Obj2D flags (bit0 leave, bit1 hide, bit5 pause); bit 0x100 skips Sprite3D::update
    s32 group;          // 0x010 Obj2D create() state value
    u32 task;           // 0x014 TASK created by Obj2D link()
    YiSequence seq;     // 0x018 built by func_00239700
    s32 pos_x;          // 0x170 dk::Sprite::setPos
    s32 pos_y;          // 0x174 screen y position (dk::Sprite::setPos)
    s32 offset_x;       // 0x178 dk::Sprite::setOffsetPos (dk::Exp::create stores a centring offset here)
    s32 offset_y;       // 0x17c y offset added to pos_y (setOffsetPos)
    f32 scale;      // 0x180 set to 1.0 by initWork
    s32 anim;           // 0x184 sequence number set with func_00138c10 (Select::SetSequence); compared with sq numbers
    s32 sq_num;         // 0x188 set to -1 by initSqd
    u32 parent;         // 0x18c sprite this one follows, 0 = none (dk_sprite_set_parent, MenuCursor::AttachSprite)
    u32 parent_seq;     // 0x190 sequence from YI__LAYOUT__SearchSequence (MenuCursor::SetParentSeq, func_0031ac78)
    u8 field_194;       // 0x194
    u8 field_195;       // 0x195 set to 1 by Tz::Pause::StartFade
    u8 pad_0x196[2];
};
typedef char check_DkSprite_flags[(offsetof(DkSprite, flags) == 0xc) ? 1 : -1];
typedef char check_DkSprite_seq[(offsetof(DkSprite, seq) == 0x18) ? 1 : -1];
typedef char check_DkSprite_pos_x[(offsetof(DkSprite, pos_x) == 0x170) ? 1 : -1];
typedef char check_DkSprite_field_180[(offsetof(DkSprite, scale) == 0x180) ? 1 : -1];
typedef char check_DkSprite_anim[(offsetof(DkSprite, anim) == 0x184) ? 1 : -1];
typedef char check_DkSprite_parent[(offsetof(DkSprite, parent) == 0x18c) ? 1 : -1];
typedef char check_DkSprite_field_195[(offsetof(DkSprite, field_195) == 0x195) ? 1 : -1];
typedef char check_DkSprite_size[(sizeof(DkSprite) == 0x198) ? 1 : -1];

// dk::SpriteMessage: vtable D_00347e40; a dk::Sprite followed by message fields.
struct DkSpriteMessage {
    DkSprite sprite;    // 0x000 base dk::Sprite part
    u32 text;           // 0x198 message address (set by Tz::CmCustom)
    s32 text_off_x;     // 0x19c text offset: -GetParamX (or GetParamEx) of the item sequence
    s32 text_off_y;     // 0x1a0 text offset: -GetParamY of the item sequence
    u32 color;          // 0x1a4 0x80E5E5E5 on create
    u32 font_size;      // 0x1a8 YI::SEQUENCE::GetParamSize (default 15); passed to YS::MESSAGEDRAW
    s32 font_type;      // 0x1ac Tz::MenuUtil::GetFontType (func_0028ddd8) of the item sequence
    s32 align_type;     // 0x1b0 Tz__MenuUtil__GetAlignType of the item's sequence
};
typedef char check_DkSpriteMessage_text[(offsetof(DkSpriteMessage, text) == 0x198) ? 1 : -1];
typedef char check_DkSpriteMessage_color[(offsetof(DkSpriteMessage, color) == 0x1a4) ? 1 : -1];
typedef char check_DkSpriteMessage_align_type[(offsetof(DkSpriteMessage, align_type) == 0x1b0) ? 1 : -1];
typedef char check_DkSpriteMessage_size[(sizeof(DkSpriteMessage) == 0x1b4) ? 1 : -1];

// dk::Sprite3D: a dk::Sprite placed at a 3D point.
struct DkSprite3D {
    DkSprite sprite;    // 0x000 base dk::Sprite part
    u8 pad_0x198[8];
    f32 pos3d[4];       // 0x1a0 projected by dk__Obj2D__get2DPos into pos_x/pos_y
    u32 field_1b0;      // 0x1b0 third word of the projected point
};
typedef char check_DkSprite3D_pos3d[(offsetof(DkSprite3D, pos3d) == 0x1a0) ? 1 : -1];
typedef char check_DkSprite3D_field_1b0[(offsetof(DkSprite3D, field_1b0) == 0x1b0) ? 1 : -1];
