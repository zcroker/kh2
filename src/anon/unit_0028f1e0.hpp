#pragma once

#include "../common/types.h"
#include <stddef.h>

// Raw data layouts seen through unit_0028f1e0.cpp. Field names are offsets
// unless the use is clear from the code.

// dk::Obj2D data: 408 bytes (allocated with size 408; vtable at 0,
// YI::SEQUENCE constructed at 0x18 by func_00239700).
struct Obj2DData {
    u32 vtbl;             // 0x000
    u8 pad_0x4[8];
    u32 field_c;          // 0x00c (cleared by the constructor)
    u8 pad_0x10[8];
    u8 seq[0x184 - 0x18]; // 0x018 (YI::SEQUENCE)
    s32 field_184;        // 0x184 (compared with sequence ids, set by func_00138c10)
    s32 field_188;        // 0x188
    u8 pad_0x18c[0x198 - 0x18c];
};
typedef char check_Obj2DData_184[(offsetof(Obj2DData, field_184) == 0x184) ? 1 : -1];
typedef char check_Obj2DData_188[(offsetof(Obj2DData, field_188) == 0x188) ? 1 : -1];
typedef char check_Obj2DData_size[(sizeof(Obj2DData) == 408) ? 1 : -1];

// dk::SpriteMessage data: 436 bytes (Obj2D data + sprite fields).
struct SpriteMsgData {
    Obj2DData obj;        // 0x000
    u32 field_198;        // 0x198
    u8 pad_0x19c[0x1ac - 0x19c];
    s32 field_1ac;        // 0x1ac
    u8 pad_0x1b0[4];
};
typedef char check_SpriteMsgData_198[(offsetof(SpriteMsgData, field_198) == 0x198) ? 1 : -1];
typedef char check_SpriteMsgData_1ac[(offsetof(SpriteMsgData, field_1ac) == 0x1ac) ? 1 : -1];
typedef char check_SpriteMsgData_size[(sizeof(SpriteMsgData) == 436) ? 1 : -1];

// Tz::SelHist entry: 884 bytes, array of 4 at D_0035f480.
struct SelHistEntry {
    SpriteMsgData spr;    // 0x000
    u8 light_cur[444];    // 0x1b4 (Tz::LightCur)
    u32 msg;              // 0x370 (set by Tz::SelHist::SetMsg)
};
typedef char check_SelHistEntry_lc[(offsetof(SelHistEntry, light_cur) == 0x1b4) ? 1 : -1];
typedef char check_SelHistEntry_msg[(offsetof(SelHistEntry, msg) == 0x370) ? 1 : -1];
typedef char check_SelHistEntry_size[(sizeof(SelHistEntry) == 884) ? 1 : -1];

// Tz::ItemStat data (only the fields set by Init and the constructors).
struct ItemStatData {
    u8 pad_0x0[0x2b10];
    u32 layout;           // 0x2b10 (Tz::Layout*, Init argument 1)
    s32 field_2b14;       // 0x2b14
    s32 field_2b18;       // 0x2b18
    s32 field_2b1c;       // 0x2b1c
};
typedef char check_ItemStatData_layout[(offsetof(ItemStatData, layout) == 0x2b10) ? 1 : -1];
typedef char check_ItemStatData_2b1c[(offsetof(ItemStatData, field_2b1c) == 0x2b1c) ? 1 : -1];
