/*
 * Background hits and attract fields. An attract field pulls or pushes objects towards its centre,
 * with a mask of object kinds it ignores and a range (0 = unlimited); the background hit object
 * points to the map collision file (dk::OctCollFile). Used by unit_001d35e0.cpp and
 * attractlist.cpp.
 */
#pragma once

#include "../common/types.h"

struct ATTRACT_VEC {
    f32 x, y, z, w;
    ATTRACT_VEC() {}
    ~ATTRACT_VEC() {}
    ATTRACT_VEC& operator=(const ATTRACT_VEC& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));

// A field that pulls (or pushes) objects towards its centre, kept in a file-wide list.
struct ATTRACT {
    ATTRACT_VEC pos;     // 0
    u32 mask;            // 16: object kinds it ignores
    f32 range;           // 20: 0 = unlimited
    f32 power;           // 24
    f32 min;             // 28
    f32 max;             // 32
    f32 swirl;           // 36
    f32 center;          // 40
    f32 falloff;         // 44
    ATTRACT* next;       // 48

    ATTRACT(const ATTRACT_VEC& p, f32 power);
    ~ATTRACT();
    static void* operator new(u32 n);
    static void operator delete(void* p);
};

#include "../yasui/libys/list.hpp"

// Object a YS::BGHIT points at when the hit is on a background object (BGHIT::hit != 0):
// the word at +4 is its dk::OctCollFile.
struct BGHIT_OBJ {
    u32 field_0;   // 0x0
    u32 coll;      // 0x4 dk::OctCollFile (getNormal, func_00142398)
};
typedef char check_BGHIT_OBJ_coll[((u32)&((BGHIT_OBJ*)0)->coll == 4) ? 1 : -1];
