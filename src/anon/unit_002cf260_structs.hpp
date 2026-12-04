#pragma once
// Field layout of Ti::MGObj (minigame object, 0xb20 bytes = AllocR(2848)) as used in unit_002cf260.cpp.
#include "../common/types.h"
#include <stddef.h>

struct MGObjFields {
    void* vtbl;                 // 0x000
    u8 pad_0x4[0x108 - 0x4];
    u32 flags_108;              // 0x108
    u32 flags_10c;              // 0x10c
    u8 pad_0x110[0x3b0 - 0x110];
    s32 field_3b0;              // 0x3b0 (set to 1 after creation)
    u8 pad_0x3b4[0x588 - 0x3b4];
    u32 flags_588;              // 0x588 (bit 0x08000000: is an MGObj)
    u8 pad_0x58c[0xaf0 - 0x58c];
    u32 mg_flags;               // 0xaf0 Ti::LFlag
    u32 field_af4;              // 0xaf4
    u32 field_af8;              // 0xaf8
    u32 ref0_data;              // 0xafc
    u32 ref1_data;              // 0xb00
    union {
        u32 field_b04;          // 0xb04
        f32 invisible_time;     // 0xb04 (grows while not visible)
    };
    u32 field_b08;              // 0xb08
    u32 handle_b0c;             // 0xb0c (released with func_001dc818)
    s32 hibernate_count;        // 0xb10
    u8 pad_0xb14[0xb20 - 0xb14];
};

typedef char check_MGObjFields_108[(offsetof(MGObjFields, flags_108) == 0x108) ? 1 : -1];
typedef char check_MGObjFields_3b0[(offsetof(MGObjFields, field_3b0) == 0x3b0) ? 1 : -1];
typedef char check_MGObjFields_588[(offsetof(MGObjFields, flags_588) == 0x588) ? 1 : -1];
typedef char check_MGObjFields_af0[(offsetof(MGObjFields, mg_flags) == 0xaf0) ? 1 : -1];
typedef char check_MGObjFields_b04[(offsetof(MGObjFields, field_b04) == 0xb04) ? 1 : -1];
typedef char check_MGObjFields_b10[(offsetof(MGObjFields, hibernate_count) == 0xb10) ? 1 : -1];
typedef char check_MGObjFields_size[(sizeof(MGObjFields) == 0xb20) ? 1 : -1];
