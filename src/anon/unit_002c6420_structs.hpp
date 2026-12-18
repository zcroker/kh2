/*
 * System overview (header): worldmap::Camera / worldmap::ObjCamera (vtables worldmap_camera_vtable,
 *   worldmap_obj_camera_vtable), as written by worldmap__Camera__initialize and worldmap__ObjCamera__ctor. Same
 *   layout as C6490 / W1636Cam.
 * Used by: src/anon/unit_002c6420.cpp.
 * Types: WmCameraWord, WmCamera.
 */
#pragma once
#include "../common/types.h"
#include <stddef.h>

// worldmap::Camera / worldmap::ObjCamera (vtables worldmap_camera_vtable, worldmap_obj_camera_vtable), as written by
// worldmap__Camera__initialize and worldmap__ObjCamera__ctor. Same layout as C6490 / W1636Cam.
union WmCameraWord { u32 u; f32 f; };
struct WmCamera {
    u32 vt;                  // 0x00 vtable
    u8 pad_0x4[0xc];
    f32 position[4];         // 0x10 kn__Camera__getPosition
    f32 reference[4];        // 0x20 kn__Camera__getReference
    u8 pad_0x30[0x20];
    f32 field_50;            // 0x50 from func_00106f30(kn__getProjection(1), 0)
    u32 flags;               // 0x54
    WmCameraWord t;          // 0x58 0 in initialize, 60.0 in the ObjCamera ctor
    WmCameraWord dur;        // 0x5c 0, then 60.0 in the ObjCamera ctor
    u32 obj;                 // 0x60 ctor argument 1
    u32 field_64;            // 0x64 ctor argument 2
    u8 pad_0x68[8];
    u8 field_70[16];         // 0x70 quadword copied from D_01e2bdd0
    u8 field_80[16];         // 0x80 quadword copied from D_01e2bdc0
    f32 field_90;            // 0x90 65.0 in the ObjCamera ctor
};
typedef char check_WmCamera_position[(offsetof(WmCamera, position) == 0x10) ? 1 : -1];
typedef char check_WmCamera_reference[(offsetof(WmCamera, reference) == 0x20) ? 1 : -1];
typedef char check_WmCamera_50[(offsetof(WmCamera, field_50) == 0x50) ? 1 : -1];
typedef char check_WmCamera_flags[(offsetof(WmCamera, flags) == 0x54) ? 1 : -1];
typedef char check_WmCamera_t[(offsetof(WmCamera, t) == 0x58) ? 1 : -1];
typedef char check_WmCamera_dur[(offsetof(WmCamera, dur) == 0x5c) ? 1 : -1];
typedef char check_WmCamera_obj[(offsetof(WmCamera, obj) == 0x60) ? 1 : -1];
typedef char check_WmCamera_64[(offsetof(WmCamera, field_64) == 0x64) ? 1 : -1];
typedef char check_WmCamera_70[(offsetof(WmCamera, field_70) == 0x70) ? 1 : -1];
typedef char check_WmCamera_90[(offsetof(WmCamera, field_90) == 0x90) ? 1 : -1];
