/*
 * The side-car shooting minigame (Ti::MG_EHSidecar, a Ti::MiniGame), probably a ride shooting
 * section in world EH. The course record from Ti::MapPathOpt gives the start and end of the path
 * position and the node used for the path matrix; the minigame struct keeps the player's place on
 * the path. Used by unit_002e1908.cpp and unit_002e2d18.cpp.
 */
// Structs for src/anon/unit_002e1908.cpp (Ti::MG_EHSidecar, the side-car shooting minigame).
// Only the fields this unit touches are named; unclear fields keep field_<hex offset>.
#pragma once

#include "../common/types.h"
#include <stddef.h>

#define U2E1908_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// Course record returned by Ti::MapPathOpt::get_course_info.
struct TiCourseInfo {
    s32 start;  // 0x0 lower limit of path_pos
    s32 end;    // 0x4 upper limit of path_pos
    u8 node;    // 0x8 Afp node used for the path matrix
};
U2E1908_CHECK(TiCourseInfo, node, 0x8);

// Ti::MG_EHSidecar (a Ti::MiniGame).
struct TiEHSidecar {
    u32 vt;                         // 0x000 vtable (ti_mg_eh_sidecar_vtable)
    u8 pad_0x4[0x58 - 0x4];
    u8 collision_on;                    // 0x058 (collision checks run only when set)
    u8 pad_0x59[0x60 - 0x59];
    u32 field_60;                   // 0x060
    TiCourseInfo* course;           // 0x064 current course
    u8 path_opt[4];                 // 0x068 Ti::MapPathOpt
    void* afp;                      // 0x06c Ti::Afp (deleted by the dtor)
    u8 pre_camera_matrix[0x40];     // 0x070 copy of camera_matrix from the frame before
    u8 camera_matrix[0x40];         // 0x0b0 path node world matrix
    f32 path_offset[4];             // 0x0f0 added to the matrix translation
    u32 field_100;                  // 0x100
    f32 path_pos;                   // 0x104 position on the path, kept in course start..end
    s32 point;                      // 0x108 current point (move_to_prev_point / MoveToNextPoint)
    u8 field_10c;                   // 0x10c
    u8 pad_0x10d[3];
    s32 move_state;                 // 0x110 0 still, 1 forward, 2 backward
    s32 next_path;                  // 0x114 path to play on the next exec, -1 none
    u8 next_path_arg;               // 0x118 third argument of play_path
};
U2E1908_CHECK(TiEHSidecar, collision_on, 0x58);
U2E1908_CHECK(TiEHSidecar, course, 0x64);
U2E1908_CHECK(TiEHSidecar, afp, 0x6c);
U2E1908_CHECK(TiEHSidecar, pre_camera_matrix, 0x70);
U2E1908_CHECK(TiEHSidecar, camera_matrix, 0xb0);
U2E1908_CHECK(TiEHSidecar, path_offset, 0xf0);
U2E1908_CHECK(TiEHSidecar, path_pos, 0x104);
U2E1908_CHECK(TiEHSidecar, point, 0x108);
U2E1908_CHECK(TiEHSidecar, move_state, 0x110);
U2E1908_CHECK(TiEHSidecar, next_path, 0x114);
U2E1908_CHECK(TiEHSidecar, next_path_arg, 0x118);
