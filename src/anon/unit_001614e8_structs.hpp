/*
 * Motion and camera helpers of the dk library. DkMotion1614 is the dk::Motion data: a matrix, the
 * motion table index, the owner object and the current motion. DkMotionOwner1614 is the object
 * that owns it; Vec3Pair1614, Vec4Pair1614 and Sphere1614 are small vector and bounding records.
 * Used by unit_001614e8.cpp.
 */
#pragma once
// Field layouts seen from src/anon/unit_001614e8.cpp (dk::Motion methods and small vector helpers).
// Only offsets touched in that file are named.
#include "../common/types.h"

#define M1614_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define M1614_CHECK(T, f, off) typedef char check_##T##_##f[(M1614_OFFSETOF(T, f) == (off)) ? 1 : -1]

// dk::Motion data (this pointer of dk__Motion__*).
struct DkMotion1614 {
    f32 mtx[16];                // 0x00 matrix, reset by fmatrix_identity_thunk (fmatrix_set_identity)
    s32 motion_index;               // 0x40 set by dk__Motion__set_field40, indexes the motion table
    u8* owner;                  // 0x44 object passed to the constructor
    u8* anim;                   // 0x48 current motion object (vtable), 0 = none
    f32 time;                   // 0x4c current time, advanced by addTime
    f32 length;                 // 0x50 motion length (vtable slot 2 of anim)
    u8 field_54[4];             // 0x54 sub-object, init by func_00144450
};
M1614_CHECK(DkMotion1614, motion_index, 0x40);
M1614_CHECK(DkMotion1614, owner, 0x44);
M1614_CHECK(DkMotion1614, anim, 0x48);
M1614_CHECK(DkMotion1614, time, 0x4c);
M1614_CHECK(DkMotion1614, length, 0x50);
M1614_CHECK(DkMotion1614, field_54, 0x54);

// Owner object fields read by dk__Motion__calc.
struct DkMotionOwner1614 {
    u8 pad_0x0[0x1c0];
    u32 model;              // 0x1c0 handle passed to kn__ModelObj__calcWithMatrix/kn__ModelObj__calc
    u8 pad_0x1c4[0x200 - 0x1c4];
    u8 field_200[4];            // 0x200 buffer passed with it
};
M1614_CHECK(DkMotionOwner1614, model, 0x1c0);
M1614_CHECK(DkMotionOwner1614, field_200, 0x200);

// Six packed floats (two xyz triples) and the padded vec4 pair they are copied into.
struct Vec3Pair1614 {
    f32 a[3];                   // 0x00
    f32 b[3];                   // 0x0c
};
struct Vec4Pair1614 {
    f32 a[4];                   // 0x00 (w not written)
    f32 b[4];                   // 0x10 (w not written)
};
M1614_CHECK(Vec3Pair1614, b, 0x0c);
M1614_CHECK(Vec4Pair1614, b, 0x10);

// Object filled by sphere_from_aabbox (radius at 0x10).
struct Sphere1614 {
    f32 center[4];              // 0x00 written by dk__Aabbox__getCenter
    f32 radius;                 // 0x10
};
M1614_CHECK(Sphere1614, radius, 0x10);
