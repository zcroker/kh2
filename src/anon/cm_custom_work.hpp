/*
 * System overview (header): Tz::CmCustom work area (pointer at cm_custom_work): an 8-byte header
 *   followed by 8-byte entries. Code that indexes it by "slot" (slot 0 = header, slot n = e[n - 1])
 *   reads slot bytes 2/3 as the entry's a/b bytes.
 * Used by: src/anon/unit_002713c8.cpp, src/anon/unit_0026f0a0.cpp.
 * Types: CmCustomEnt, CmCustomWork.
 */
#ifndef CM_CUSTOM_WORK_HPP
#define CM_CUSTOM_WORK_HPP
// Tz::CmCustom work area (pointer at cm_custom_work): an 8-byte header followed by 8-byte entries.
// Code that indexes it by "slot" (slot 0 = header, slot n = e[n - 1]) reads slot bytes 2/3 as the
// entry's a/b bytes; CmCustomEnt is that 8-byte slot.
#include "../common/types.h"
#include <stddef.h>

struct CmCustomEnt {
    s16 id;               // 0x0 item id
    s8 a;                 // 0x2
    s8 b;                 // 0x3
    u8 pad_4[4];
};
struct CmCustomWork {
    s8 field_0;           // 0x0
    s8 field_1;           // 0x1
    s8 field_2;           // 0x2
    s8 field_3;           // 0x3
    s8 count;             // 0x4 number of entries
    u8 pad_5[3];
    CmCustomEnt e[1];     // 0x8 (count entries)
};
typedef char check_CmCustomEnt_size[(sizeof(CmCustomEnt) == 8) ? 1 : -1];
typedef char check_CmCustomWork_count[(offsetof(CmCustomWork, count) == 4) ? 1 : -1];
typedef char check_CmCustomWork_e[(offsetof(CmCustomWork, e) == 8) ? 1 : -1];

#endif
