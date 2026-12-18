/*
 * The field camera (dk::ObjCamera) as seen by its implementation. ObjCamData is the work data of
 * the global instance dk_obj_camera_instance: eye and target vectors, radius values and the auto-
 * camera turn speed scale. ObjCamTarget is the object the camera follows; ObjCamInput probably
 * holds the stick input. Used by unit_0013fca8.cpp, unit_0013ef70.cpp and
 * harata/libdk/cannoncamera.cpp.
 */
// Struct layouts used by src/anon/unit_0013fca8.cpp (dk::ObjCamera work data at dk_obj_camera_instance).
#ifndef UNIT_0013FCA8_STRUCTS_HPP
#define UNIT_0013FCA8_STRUCTS_HPP

#include "../common/types.h"
#include <stddef.h>

#define U13FCA8_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
#define U13FCA8_SIZE(T, n) typedef char check_size_##T[(sizeof(T) == (n)) ? 1 : -1]

// Object the camera follows (only the field read here).
struct ObjCamTarget {
    u8 pad_0x0[0x114];
    f32 turn_speed_scale;              // scales the auto-camera turn speed
};
U13FCA8_CHECK(ObjCamTarget, turn_speed_scale, 0x114);

// dk::ObjCamera data (global instance dk_obj_camera_instance). Same layout as ObjCameraLayout
// in harata/libdk/objcamera.hpp for radius/defaultRadius/defaultLockRadius.
// Full size unknown; only the part used here is laid out.
struct ObjCamData {
    f32 eye[4];                 // 0x00 quadword (copied out by dk__ObjCamera__calcDefaultView)
    f32 at[4];                  // 0x10 quadword
    f32 fov;               // 0x20 set from eventcamera_get_saved_fov
    f32 roll;               // 0x24 set from eventcamera_get_saved_roll
    u8 pad_0x28[0x8];
    f32 default_fov;               // 0x30 set from preset_fov by dk__ObjCamera__setDefaultFovRoll
    f32 default_roll;               // 0x34 set from preset_roll by dk__ObjCamera__setDefaultFovRoll
    u8 warp_request;                // 0x38 set by func_00140f10, consumed by func_00140f30
    u8 home_request;            // 0x39 set by setHome, consumed by dk__ObjCamera__checkHomeRequest
    u8 auto_camera;                // 0x3a auto camera enabled when 1
    u8 field_3b;                // 0x3b cleared by dk__ObjCamera__clearState and reset
    u32 preset;                 // 0x3c row index into the D_004573f8 table (6 floats per row)
    u32 mode;                   // 0x40 selects the update routine in dk__ObjCamera__update
    u32 target;                 // 0x44 followed object (ObjCamTarget*), 0 = none
    f32 radius;                 // 0x48
    f32 yaw;               // 0x4c angle (radians)
    f32 target_yaw;               // 0x50 angle (radians)
    u8 pad_0x54[0xc];
    f32 eye_target[4];            // 0x60 quadword
    f32 prev_eye_target[4];            // 0x70 quadword, previous eye_target (dk__ObjCamera__savePrevious)
    f32 at_target[4];            // 0x80 quadword
    f32 prev_at_target[4];            // 0x90 quadword, previous at_target (dk__ObjCamera__savePrevious)
    f32 field_a0[4];            // 0xa0 quadword
    f32 field_b0[4];            // 0xb0 quadword, previous field_a0
    f32 subj_yaw;               // 0xc0 subjective yaw
    f32 subj_pitch;               // 0xc4 subjective pitch (clamped)
    f32 defaultRadius;          // 0xc8
    f32 defaultLockRadius;      // 0xcc
    f32 min_radius;             // 0xd0 radius is clamped up to this
    f32 max_radius;             // 0xd4 radius is clamped down to this
    f32 height_coef;               // 0xd8
    f32 preset_fov;               // 0xdc
    f32 preset_roll;               // 0xe0
};
U13FCA8_CHECK(ObjCamData, at, 0x10);
U13FCA8_CHECK(ObjCamData, fov, 0x20);
U13FCA8_CHECK(ObjCamData, default_fov, 0x30);
U13FCA8_CHECK(ObjCamData, default_roll, 0x34);
U13FCA8_CHECK(ObjCamData, warp_request, 0x38);
U13FCA8_CHECK(ObjCamData, field_3b, 0x3b);
U13FCA8_CHECK(ObjCamData, home_request, 0x39);
U13FCA8_CHECK(ObjCamData, auto_camera, 0x3a);
U13FCA8_CHECK(ObjCamData, preset, 0x3c);
U13FCA8_CHECK(ObjCamData, mode, 0x40);
U13FCA8_CHECK(ObjCamData, target, 0x44);
U13FCA8_CHECK(ObjCamData, radius, 0x48);
U13FCA8_CHECK(ObjCamData, yaw, 0x4c);
U13FCA8_CHECK(ObjCamData, target_yaw, 0x50);
U13FCA8_CHECK(ObjCamData, eye_target, 0x60);
U13FCA8_CHECK(ObjCamData, prev_eye_target, 0x70);
U13FCA8_CHECK(ObjCamData, at_target, 0x80);
U13FCA8_CHECK(ObjCamData, prev_at_target, 0x90);
U13FCA8_CHECK(ObjCamData, field_b0, 0xb0);
U13FCA8_CHECK(ObjCamData, subj_yaw, 0xc0);
U13FCA8_CHECK(ObjCamData, defaultRadius, 0xc8);
U13FCA8_CHECK(ObjCamData, min_radius, 0xd0);
U13FCA8_CHECK(ObjCamData, max_radius, 0xd4);
U13FCA8_CHECK(ObjCamData, preset_roll, 0xe0);
U13FCA8_SIZE(ObjCamData, 0xe4);

// Pad/stick input block passed to the camera controls.
struct ObjCamInput {
    u8 pad_0x0[0x8];
    u64 trig;                   // 0x08 buttons pressed this frame (bit 0x20000 holds the radius)
    u8 pad_0x10[0x1c];
    f32 field_2c;               // 0x2c stick/time scale
    f32 field_30;               // 0x30 stick axis
    f32 field_34;               // 0x34 stick axis
    u8 pad_0x38[4];
    f32 field_3c;               // 0x3c
};
U13FCA8_CHECK(ObjCamInput, trig, 0x8);
U13FCA8_CHECK(ObjCamInput, field_2c, 0x2c);
U13FCA8_SIZE(ObjCamInput, 0x40);
U13FCA8_CHECK(ObjCamInput, field_3c, 0x3c);

#endif
