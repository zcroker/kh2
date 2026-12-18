/*
 * Overlays that draw 3D models into 2D. dk::SpotBlend has its vtable, a rect sprite and its GS
 * packet; dk::ModelSprite renders queued models. dk::SpotBlend is also built by
 * gm::SPRITEFROM3D::draw_common. Used by unit_0015e070.cpp.
 */
// Struct views used by src/anon/unit_0015e070.cpp (dk::SpotBlend, dk::ModelSprite constructors).
#pragma once
#include "../common/types.h"
#include <stddef.h>

// dk::SpotBlend (also built by gm::SPRITEFROM3D::draw_common).
struct DkSpotBlend {
    u32 vt;                 // 0x000 dk_spot_blend_vtable
    u32 field_4;            // 0x004 cleared by the constructor
    u8 pad_0x8[0x90 - 0x8];
    u8 rect_90[0x1a0 - 0x90];     // 0x090 rect sprite (rect_sprite_ctor_base)
    u8 packet_1a0[0x4b0 - 0x1a0]; // 0x1a0 rect sprite packet (rect_sprite_create_packet_2)
    u32 field_4b0;          // 0x4b0 cleared by the constructor
};
typedef char check_DkSpotBlend_rect_90[(offsetof(DkSpotBlend, rect_90) == 144) ? 1 : -1];
typedef char check_DkSpotBlend_packet_1a0[(offsetof(DkSpotBlend, packet_1a0) == 416) ? 1 : -1];
typedef char check_DkSpotBlend_field_4b0[(offsetof(DkSpotBlend, field_4b0) == 1200) ? 1 : -1];

// dk::ModelSprite (also set up by gm::FRAMEBUFFER::Init).
struct DkModelSprite {
    u32 vt;                 // 0x000 dk_model_sprite_vtable
    u32 field_4;            // 0x004 cleared by the constructor
    u8 pad_0x8[0x50 - 0x8];
    u8 packet_50[0x360 - 0x50];   // 0x050 rect sprite packet (rect_sprite_create_packet_2)
    u32 field_360;          // 0x360 cleared by the constructor
};
typedef char check_DkModelSprite_packet_50[(offsetof(DkModelSprite, packet_50) == 80) ? 1 : -1];
typedef char check_DkModelSprite_field_360[(offsetof(DkModelSprite, field_360) == 864) ? 1 : -1];
