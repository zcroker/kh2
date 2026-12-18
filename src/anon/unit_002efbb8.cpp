/*
 * System overview: The "COM" save header (magic, region code, version, flags). Linked unit.
 * Classes: SysDataCOM (1).
 * Functions: SysDataCOM::isValidHeader, save_region_code, func_002efc70.
 * Uses: REGION.
 */
#include "../common/types.h"

// 0x2efbb8-0x2efcc0: the "COM" save header (magic, region code, version, flags). Linked unit.

s32 REGION_Get(void) asm("_ZN6REGION3GetEv");

struct SaveHeader2efbb8 {
    u32 magic;        // "COM"
    u16 region;
    u16 version;
    u8 pad[8];
    u32 flags;
};

extern "C" {

// Returns the region code for the save header (Japan, US or Europe).
u16 save_region_code(void) {
    u16 r = 0x5355;
    switch (REGION_Get()) {
    case 2: break;
    case 1: case 8: r = 0x504a; break;
    default: r = 0x5545; break;
    }
    return r;
}

// Returns 1 when a "COM" save header has the right magic, region and version 1.
s32 SysDataCOM__isValidHeader(SaveHeader2efbb8* h) {
    s32 r = 0;
    if (h->magic == 0x004d4f43 && h->region == save_region_code())
        r = h->version == 1;
    return r;
}

// Returns 1 when a "COM" save header is valid and both flag bits 0 and 1 are set.
s32 func_002efc70(SaveHeader2efbb8* h) {
    s32 r = 0;
    if (SysDataCOM__isValidHeader(h))
        r = (h->flags & 3) == 3;
    return r;
}

}
