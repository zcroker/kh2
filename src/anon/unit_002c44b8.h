/*
 * System overview (header): C views of the dk sprite objects used by dk::WM_LANDING::createSelect
 *   (unit_002c44b8.c). C++ code should use src/harata/libdk/sprite.hpp (DkSprite /
 *   DkSpriteMessage); these match those layouts at the offsets named here.
 * Used by: src/anon/unit_002c44b8.c.
 * Types: DkSprite44b8, DkSpriteMsg44b8, DkMenuItem44b8, YiImage44b8.
 */
#ifndef UNIT_002C44B8_H
#define UNIT_002C44B8_H
// C views of the dk sprite objects used by dk::WM_LANDING::createSelect (unit_002c44b8.c).
// C++ code should use src/harata/libdk/sprite.hpp (DkSprite / DkSpriteMessage);
// these match those layouts at the offsets named here.
#include "../common/types.h"

#define U2C44B8_OFF(T, f) ((u32)&((T*)0)->f)
#define U2C44B8_CHECK(T, f, off) typedef char check_##T##_##f[(U2C44B8_OFF(T, f) == (off)) ? 1 : -1]

// dk::Sprite (0x198 bytes).
typedef struct DkSprite44b8 DkSprite44b8;
struct DkSprite44b8 {
    u8 pad0[0x18];
    u8 seq[0x170];      // 0x018 YI::SEQUENCE
    s32 sq_num;         // 0x188 sequence number (DkSprite::sq_num), set to the menu item kind
    u8* parent;         // 0x18c sprite this one follows
    u8* parent_seq;     // 0x190 parent sequence (DkSprite::parent_seq); cleared when parent is set (and the reverse)
    u8 pad194[4];
};
U2C44B8_CHECK(DkSprite44b8, seq, 0x18);
U2C44B8_CHECK(DkSprite44b8, sq_num, 0x188);
U2C44B8_CHECK(DkSprite44b8, parent, 0x18c);
U2C44B8_CHECK(DkSprite44b8, parent_seq, 0x190);
typedef char check_DkSprite44b8_size[(sizeof(DkSprite44b8) == 0x198) ? 1 : -1];

// dk::SpriteMessage (0x1b4 bytes): a dk::Sprite followed by message fields.
typedef struct DkSpriteMsg44b8 DkSpriteMsg44b8;
struct DkSpriteMsg44b8 {
    DkSprite44b8 spr;   // 0x000
    s32 text;           // 0x198 message id (landing_nth_entry_name)
    u8 pad19c[0xc];
    s32 field_1a8;      // 0x1a8
    u8 pad1ac[4];
    s32 field_1b0;      // 0x1b0
};
U2C44B8_CHECK(DkSpriteMsg44b8, text, 0x198);
U2C44B8_CHECK(DkSpriteMsg44b8, field_1a8, 0x1a8);
U2C44B8_CHECK(DkSpriteMsg44b8, field_1b0, 0x1b0);
typedef char check_DkSpriteMsg44b8_size[(sizeof(DkSpriteMsg44b8) == 0x1b4) ? 1 : -1];

// Menu item from menuitem_alloc_from_pool: a message sprite with a draw callback.
typedef struct DkMenuItem44b8 DkMenuItem44b8;
struct DkMenuItem44b8 {
    DkSpriteMsg44b8 msg;     // 0x000
    void (*draw)(void);      // 0x1b4
};
U2C44B8_CHECK(DkMenuItem44b8, draw, 0x1b4);

// YI::IMAGE inside a list entry (0x1a0 bytes).
typedef struct YiImage44b8 YiImage44b8;
struct YiImage44b8 {
    u8 pad0[0x190];
    u8 field_190;       // 0x190 set to 1 after InitLoadImage
    u8 pad191[0xf];
};
U2C44B8_CHECK(YiImage44b8, field_190, 0x190);
typedef char check_YiImage44b8_size[(sizeof(YiImage44b8) == 0x1a0) ? 1 : -1];

#endif
