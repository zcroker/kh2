/*
 * The map collision file (dk::OctCollFile), which answers collision queries against the map such
 * as which polygon is under a point. OctCollObj holds the vertex, normal and attribute arrays and
 * a list of 16-byte polygon records (four vertex indexes, a normal index and an attribute index),
 * plus the octree nodes. Used by unit_00141458.cpp.
 */
#pragma once
// Layout of the dk octree collision object (dk::OctCollFile instance) used in unit_00141458.cpp.
// Offsets taken from the constructor at 0x1415e8 and the query functions; field_* names are unknown use.
#include "../common/types.h"
#include <stddef.h>

// One 16-byte polygon record (array at OctCollObj::polys).
struct OctCollPoly {
    u16 field_0;
    u16 v[4];      // vertex indices into OctCollObj::verts
    u16 normal;    // index into OctCollObj::normals (16-byte vectors)
    u16 field_c;
    u16 attr;      // index into OctCollObj::attrs (4-byte words)
};

// One 20-byte group record (array at OctCollObj::groups).
struct OctCollGroup {
    u8 pad_0x0[16];
    u8 on;
    u8 id;
    u8 pad_0x12[2];
};

struct OctCollObj {
    u32 hdr;            // 0x00 file header address
    u32 field_4;        // 0x04
    u32 groups;         // 0x08 OctCollGroup*
    u32 polys;          // 0x0c OctCollPoly*
    u32 verts;          // 0x10 16-byte vertices
    u32 attrs;          // 0x14 u32 attribute words
    u32 normals;        // 0x18 16-byte normals
    u32 field_1c;       // 0x1c
    u32 field_20;       // 0x20
    s32 n_groups;       // 0x24
    s32 n_polys;        // 0x28
    u32 field_2c;       // 0x2c
    s32 n_attrs;        // 0x30
    u32 field_34;       // 0x34
    u32 field_38;       // 0x38
    u32 hit_table;      // 0x3c hitCollPolygonTableAddress
    u32 field_40;       // 0x40
    u32 field_44;       // 0x44
    u8 pad_0x48[8];
    u8 mtx[64];         // 0x50 4x4 matrix applied to vertices/normals
    u8 inv_mtx[64];     // 0x90
    u8 field_d0;        // 0xd0
    u8 no_xform;        // 0xd1 nonzero: skip the matrix at 0x50
    u8 field_d2;        // 0xd2
    u8 field_d3;        // 0xd3
    u32 field_d4;
    u32 field_d8;
    u32 field_dc;
};

typedef char check_occ_size[(sizeof(OctCollObj) == 0xe0) ? 1 : -1];
typedef char check_occ_polys[(offsetof(OctCollObj, polys) == 0xc) ? 1 : -1];
typedef char check_occ_ngroups[(offsetof(OctCollObj, n_groups) == 0x24) ? 1 : -1];
typedef char check_occ_nattrs[(offsetof(OctCollObj, n_attrs) == 0x30) ? 1 : -1];
typedef char check_occ_hit[(offsetof(OctCollObj, hit_table) == 0x3c) ? 1 : -1];
typedef char check_occ_mtx[(offsetof(OctCollObj, mtx) == 0x50) ? 1 : -1];
typedef char check_occ_inv[(offsetof(OctCollObj, inv_mtx) == 0x90) ? 1 : -1];
typedef char check_occ_d1[(offsetof(OctCollObj, no_xform) == 0xd1) ? 1 : -1];
typedef char check_occ_d4[(offsetof(OctCollObj, field_d4) == 0xd4) ? 1 : -1];
typedef char check_ocp_size[(sizeof(OctCollPoly) == 16) ? 1 : -1];
typedef char check_ocp_normal[(offsetof(OctCollPoly, normal) == 10) ? 1 : -1];
typedef char check_ocp_attr[(offsetof(OctCollPoly, attr) == 14) ? 1 : -1];
typedef char check_ocg_size[(sizeof(OctCollGroup) == 20) ? 1 : -1];
