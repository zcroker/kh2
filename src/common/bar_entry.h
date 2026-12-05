#ifndef COMMON_BAR_ENTRY_H
#define COMMON_BAR_ENTRY_H
// One 16-byte entry of a BAR archive directory, as returned by bar_find_named / bar_find_nth
// (searched by type and name). The one shared definition; replaces the views YsBarEntry
// (yasui/libys/motion_obj.h), StdBarEntry (unit_00197fe0_obj.h), BarEntry (unit_00288b00_structs.hpp)
// and BarEntryView (unit_003197d0_structs.hpp, unit_001ada38.cpp). The 12-byte views stopped after data.
#include "types.h"
#include <stddef.h>

struct BarEntry {
    u16 type;      // 0x0
    u16 field_2;   // 0x2
    u32 name;      // 0x4 four-character name
    u32 data;      // 0x8 address of the entry's data
    u32 size;      // 0xc
};
typedef char check_BarEntry_name[(offsetof(struct BarEntry, name) == 0x4) ? 1 : -1];
typedef char check_BarEntry_data[(offsetof(struct BarEntry, data) == 0x8) ? 1 : -1];
typedef char check_BarEntry_size[(sizeof(struct BarEntry) == 0x10) ? 1 : -1];

#endif
