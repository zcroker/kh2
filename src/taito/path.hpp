#pragma once

#include "../common/types.h"
#include "../yasui/libys/unit_data_path.hpp"

namespace Ti {

    // Path object: 0xa0 bytes from func_001050d8(160), set up by Ti__Path__ctor,
    // linked in the ti_path_list list through `next`. Points are a ring of
    // 32-byte entries at `points` (head/count/capacity).
    class Path {
    public:
        u32 check_data(const YS::UNIT_DATA_PATH*);

        u8 field_0;                       // 0x00
        u8 pad_0x1[3];
        s32 head;                         // 0x04 ring start index
        s32 count;                        // 0x08 ring entry count
        s32 capacity;                     // 0x0c ring size
        u8 loop;                          // 0x10 nonzero = the path loops back to its start
        u8 pad_0x11[3];
        f32 field_14;                     // 0x14
        f32 field_18;                     // 0x18
        f32 field_1c;                     // 0x1c
        f32 field_20;                     // 0x20
        f32 tension;                      // 0x24 spline tension of the curve
        u8 pad_0x28[0x80 - 0x28];
        u8* points;                       // 0x80 32-byte entries
        u8 way;                      // 0x84 direction along the path (0 / 1, flipped by reverse_way)
        u8 field_85;                      // 0x85
        u8 way_locked;                      // 0x86 nonzero = way cannot be changed
        u8 active_path;                      // 0x87 probably the index of the active sub-path (reset_active_path)
        u32 target;                       // 0x88 object checked by YS__OBJ__is_exist
        s32 field_8c;                     // 0x8c
        const YS::UNIT_DATA_PATH* data;   // 0x90 compared by check_data
        Path* next;                       // 0x94 next path in the list
        u8 pad_0x98[0xa0 - 0x98];
    };

#define TI_PATH_CHECK(f, o) typedef char ti_path_check_##f[((u32)&((Path*)0)->f == (o)) ? 1 : -1]
    TI_PATH_CHECK(head, 0x04);
    TI_PATH_CHECK(count, 0x08);
    TI_PATH_CHECK(capacity, 0x0c);
    TI_PATH_CHECK(loop, 0x10);
    TI_PATH_CHECK(field_14, 0x14);
    TI_PATH_CHECK(field_18, 0x18);
    TI_PATH_CHECK(field_1c, 0x1c);
    TI_PATH_CHECK(tension, 0x24);
    TI_PATH_CHECK(points, 0x80);
    TI_PATH_CHECK(way, 0x84);
    TI_PATH_CHECK(way_locked, 0x86);
    TI_PATH_CHECK(active_path, 0x87);
    TI_PATH_CHECK(target, 0x88);
    TI_PATH_CHECK(data, 0x90);
    TI_PATH_CHECK(next, 0x94);
    typedef char ti_path_check_size[(sizeof(Path) == 0xa0) ? 1 : -1];
#undef TI_PATH_CHECK

}  // namespace Ti
