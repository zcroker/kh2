/*
 * System overview: the lock-on marker (dk::LockOn), field layout only.
 * What it models: one 0x380-byte marker from a pool of 9: a dk::Sprite3D base (its scale is the
 * lock-on scale) and a second sprite. Class in lockon.hpp.
 */
#pragma once
// Field layout of dk::LockOn (0x380 bytes, the stride of the pool of 9 made by dk::LockOn::init;
// vtable dk_lock_on_vtable): a dk::Sprite3D base (0x000 to 0x1bf) and a second sprite at 0x1c0.
// Users: unit_0013dfb8 (dk::LockOn methods), unit_003197d0 (destructor). Class: lockon.hpp.

#include "../../common/types.h"
#include "sprite_obj.h"
#include <stddef.h>

struct DkLockOn {
    DkSprite sprite;         // 0x000 dk::Sprite3D base; sprite.scale is the lock-on scale
    u8 pad_0x198[0x18];      // 0x198 (Sprite3D pos3d at 0x1a0)
    s32 field_1b0;           // 0x1b0 (Sprite3D projected word; read as signed here)
    u32 field_1b4;           // 0x1b4
    u8 pad_0x1b8[0x8];
    DkSprite sub;            // 0x1c0 second sprite (vtable dk_sprite_vtable while alive)
    u8 pad_0x358[0x28];
};
typedef char check_DkLockOn_field_1b0[(offsetof(DkLockOn, field_1b0) == 0x1b0) ? 1 : -1];
typedef char check_DkLockOn_field_1b4[(offsetof(DkLockOn, field_1b4) == 0x1b4) ? 1 : -1];
typedef char check_DkLockOn_sub[(offsetof(DkLockOn, sub) == 0x1c0) ? 1 : -1];
typedef char check_DkLockOn_size[(sizeof(DkLockOn) == 0x380) ? 1 : -1];
