/*
 * The radar (minimap) in the HUD. DkRadar is the dk::Radar object (0xbe0 bytes): the minimap
 * image, its sprites (DkRadarSpr with vtable DkRadarSprVt, probably the rings and the player
 * arrow) and the map record DkRadarMap. Used by unit_0015bab8.cpp.
 */
#pragma once
// dk::Radar (0xbe0 bytes allocated) as used by unit_0015bab8.cpp.
#include "../common/types.h"
#include "./unit_0014ecb8_structs.hpp"
#include <stddef.h>

struct DkRadarSprVt { void* fn[3]; };
/* A 0x100-byte rect/sprite packet inside the radar. */
struct DkRadarSpr {
    DkRadarSprVt* vt;
    u8 pad[0xfc];
};

/* dk::RadarRect part, at dk::Radar + 0x30. */
struct DkRadarMap {
    DkRadarSpr gauge;       /* 0x000 also the RectScis */
    u8 pad100[0x50];
    DkRadarSpr arrow;       /* 0x150 */
    u8 pad250[0x20];
    DkRadarSpr frame;       /* 0x270 */
    DkRadarSpr ringA[4];    /* 0x370 */
    DkRadarSpr ringB[4];    /* 0x770 */
    void* texsrc;           /* 0xb70 */
    union {
        s32 yoff;           /* 0xb74 */
        s16 yoff_s16;       /* 0xb74 read as a halfword by updateRect */
    };
};
typedef char check_DkRadarMap_frame[(offsetof(DkRadarMap, frame) == 0x270) ? 1 : -1];
typedef char check_DkRadarMap_ringB[(offsetof(DkRadarMap, ringB) == 0x770) ? 1 : -1];
typedef char check_DkRadarMap_yoff[(offsetof(DkRadarMap, yoff) == 0xb74) ? 1 : -1];

struct DkRadar {
    DkInfoBase base;  /* 0x000 */
    DkRadarMap map;         /* 0x030 */
    u8 padba8[8];
    f32 scale;              /* 0xbb0 */
    f32 div;                /* 0xbb4 */
    s32 w;                  /* 0xbb8 */
    s32 h;                  /* 0xbbc */
    s32 x;                  /* 0xbc0 */
    s32 y;                  /* 0xbc4 */
    u32 scrW;               /* 0xbc8 */
    u32 scrH;               /* 0xbcc */
    u8 enabled;             /* 0xbd0 */
    u8 alpha;               /* 0xbd1 */
};
typedef char check_DkRadar_map[(offsetof(DkRadar, map) == 0x30) ? 1 : -1];
typedef char check_DkRadar_scale[(offsetof(DkRadar, scale) == 0xbb0) ? 1 : -1];
typedef char check_DkRadar_enabled[(offsetof(DkRadar, enabled) == 0xbd0) ? 1 : -1];
