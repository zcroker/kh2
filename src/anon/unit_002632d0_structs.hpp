/*
 * The header of a shop data file (Tz::IShopInfo: magic 'TZSH', version 7). Used by
 * unit_002632d0.cpp (camp menu Items page, help window and shop data checks).
 */
#pragma once
// Data layouts used by src/anon/unit_002632d0.cpp that no shared header covers.
#include "../common/types.h"
#include <stddef.h>

// Header of a Tz::IShopInfo data file (checked by Tz__IShopInfo__ChkData).
struct IShopInfoHeader {
    u32 magic;    // 0x0 'TZSH' (0x48535a54)
    s16 version;  // 0x4 must be 7
};
typedef char check_IShopInfoHeader_version[(offsetof(IShopInfoHeader, version) == 0x4) ? 1 : -1];
