/*
 * System overview (header): Full field view of dk::Ft4Base (see ../harata/libdk/ft4.hpp for the
 *   class).
 * Used by: src/anon/unit_0013dfb8.cpp.
 * Types: Ft4Fields, CircleMaskFields, LockOnPoolFields, LockOnImageFields.
 */
#pragma once

#include "../common/types.h"
#include <stddef.h>
#include "../harata/libdk/lockon_obj.h"

// Full field view of dk::Ft4Base (see ../harata/libdk/ft4.hpp for the class).
struct Ft4Fields {
    void* vtbl;              // 0x00 vtable pointer
    u8 pad_0x4[0x3c];
    u64 gs_40;               // 0x40 GS register value in the packet, probably a register set-up word
    u8 pad_0x48[0x8];
    u64 gs_50;               // 0x50 GS register value in the packet
    u8 pad_0x58[0x8];
    u64 gs_tex0;             // 0x60 GS TEX0 register (texture base, size, format)
    u8 pad_0x68[0x8];
    s64 gs_tex1;             // 0x70 GS TEX1 register (texture filtering / LOD)
    u8 pad_0x78[0x8];
    u64 gs_test;             // 0x80 GS TEST register (alpha / depth test)
    u8 pad_0x88[0x8];
    u64 gs_90;               // 0x90 GS register value in the packet
    u8 pad_0x98[0x28];
    u64 gs_prim;             // 0xc0 GS PRIM register (primitive type)
    u8 pad_0xc8[0x8];
    u64 gs_uv0;              // 0xd0 GS UV of corner 0
    u8 pad_0xd8[0x8];
    u64 gs_uv1;              // 0xe0 GS UV of corner 1
    u8 pad_0xe8[0x8];
    u64 gs_uv2;              // 0xf0 GS UV of corner 2
    u8 pad_0xf8[0x8];
    u64 gs_uv3;              // 0x100 GS UV of corner 3
    u8 pad_0x108[0x8];
    f32 rot;                 // 0x110 rotation angle in radians about the center
    s32 center_x;            // 0x114 rotation center x, screen pixels
    s32 center_y;            // 0x118 rotation center y, screen pixels
};
typedef char check_ft4_gs_40[(offsetof(Ft4Fields, gs_40) == 0x40) ? 1 : -1];
typedef char check_ft4_gs_50[(offsetof(Ft4Fields, gs_50) == 0x50) ? 1 : -1];
typedef char check_ft4_tex0[(offsetof(Ft4Fields, gs_tex0) == 0x60) ? 1 : -1];
typedef char check_ft4_tex1[(offsetof(Ft4Fields, gs_tex1) == 0x70) ? 1 : -1];
typedef char check_ft4_test[(offsetof(Ft4Fields, gs_test) == 0x80) ? 1 : -1];
typedef char check_ft4_gs_90[(offsetof(Ft4Fields, gs_90) == 0x90) ? 1 : -1];
typedef char check_ft4_prim[(offsetof(Ft4Fields, gs_prim) == 0xc0) ? 1 : -1];
typedef char check_ft4_uv0[(offsetof(Ft4Fields, gs_uv0) == 0xd0) ? 1 : -1];
typedef char check_ft4_uv3[(offsetof(Ft4Fields, gs_uv3) == 0x100) ? 1 : -1];
typedef char check_ft4_rot[(offsetof(Ft4Fields, rot) == 0x110) ? 1 : -1];
typedef char check_ft4_cx[(offsetof(Ft4Fields, center_x) == 0x114) ? 1 : -1];
typedef char check_ft4_cy[(offsetof(Ft4Fields, center_y) == 0x118) ? 1 : -1];

// dk::CIRCLE_MASK / SECTOR_MASK object: Ft4 at 0x20, optional second rect at 0x140.
struct CircleMaskFields {
    u8 pad_0x0[0x20];
    u8 ft4[0x120];           // 0x20 dk::Ft4 quad (Ft4Fields)
    u8 rect[0x100];          // 0x140 second mask rect (mode 1)
    u8* target;              // 0x240 (sprite whose position the mask follows)
    s32 mode;                // 0x244 (1 = second rect in use)
};
typedef char check_cm_ft4[(offsetof(CircleMaskFields, ft4) == 0x20) ? 1 : -1];
typedef char check_cm_rect[(offsetof(CircleMaskFields, rect) == 0x140) ? 1 : -1];
typedef char check_cm_target[(offsetof(CircleMaskFields, target) == 0x240) ? 1 : -1];
typedef char check_cm_mode[(offsetof(CircleMaskFields, mode) == 0x244) ? 1 : -1];

// dk::LockOn sprite: DkLockOn in ../harata/libdk/lockon_obj.h.

// Pool of 9 LockOn elements (0x380 bytes each) with a free list.
struct LockOnPoolFields {
    DkLockOn elems[9];  // the nine lock-on sprites
    s32 free_list[9];        // 0x1f80 indexes of free elems
    s32 free_count;          // 0x1fa4 number of entries in free_list, 0..9
};
typedef char check_pool_free[(offsetof(LockOnPoolFields, free_list) == 0x1f80) ? 1 : -1];
typedef char check_pool_count[(offsetof(LockOnPoolFields, free_count) == 0x1fa4) ? 1 : -1];

// Object allocated in dk::LockOn::init (448 bytes, vtable at 0).
struct LockOnImageFields {
    void* vtbl;              // 0x0 vtable pointer
    u8 pad_0x4[0x8];
    u32 field_c;             // 0xc
};
typedef char check_img_c[(offsetof(LockOnImageFields, field_c) == 0xc) ? 1 : -1];
