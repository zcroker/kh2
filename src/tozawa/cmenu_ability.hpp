#pragma once

#include "../common/types.h"
#include <stddef.h>

namespace Tz {

// Ability list record pointed to by cm_ability_work (as seen from unit_0027a6d8).
// Other functions view the entries through local structs at other base offsets.
struct CmAbilityEntry {
    u16 id;          // 0x0
    s8 field_2;      // 0x2
    u8 field_3;      // 0x3
    s8 field_4;      // 0x4
    s8 field_5;      // 0x5
    s8 field_6;      // 0x6
    u8 field_7;      // 0x7
};

struct CmAbilityData {
    u16 flags;                  // 0x000 bit per ability type
    s16 max;                    // 0x002 gauge maximum (shown as "cur/max")
    s16 cur;                    // 0x004 gauge value
    s8 count;                   // 0x006 number of selectable entries
    s8 field_7;                 // 0x007 0 hides the gauge
    s8 type_count[4];           // 0x008 entries per ability type (Cur2AbiltyType)
    CmAbilityEntry entry[80];   // 0x00c (80 = room up to msg)
    char msg[1];                // 0x28c gauge text buffer (size unknown)
};
#define CMABILITY_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
CMABILITY_CHECK(CmAbilityEntry, field_5, 0x5);
CMABILITY_CHECK(CmAbilityData, count, 0x6);
CMABILITY_CHECK(CmAbilityData, type_count, 0x8);
CMABILITY_CHECK(CmAbilityData, entry, 0xc);
CMABILITY_CHECK(CmAbilityData, msg, 0x28c);

class CmAbility {
public:
    static u32 GetItemTbl(s32);
    static u32 isWorldLK();
    static void LeaveAll();
};

}  // namespace Tz

