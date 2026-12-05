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

// Camera block given to Ti__MGOarashi__clamp_to_view and to_screen_ratio_pos.
struct MGOClampCam {
    u8 pad_0x0[0x70];
    f32 fov;                    // 0x70 view angle in degrees (tan of half of it)
    u8 pad_0x74[0x5c];
    f32 pos[4];                 // 0xd0 camera position (v is made relative to it)
};
typedef char check_MGOClampCam_fov[(offsetof(MGOClampCam, fov) == 0x70) ? 1 : -1];
typedef char check_MGOClampCam_pos[(offsetof(MGOClampCam, pos) == 0xd0) ? 1 : -1];

// Task of Ti__MGOarashi__task_update_camera: the word at +4 is the object whose matrix drives the camera.
struct MGOCamTask {
    u32 field_0;                // 0x0
    u8* src;                    // 0x4
};
struct MGOCamSrc {
    u8 pad_0x0[0xa0];
    f32 mtx[4][4];              // 0xa0 world matrix (inverted into the camera view matrix)
};
typedef char check_MGOCamSrc_mtx[(offsetof(MGOCamSrc, mtx) == 0xa0) ? 1 : -1];

// Objects tested by func_002d2128 (flag word at 0x68).
struct MGZoneObj {
    u8 pad_0x0[0x68];
    u32 flags_68;               // 0x68 bit 0 is returned
};
typedef char check_MGZoneObj_flags_68[(offsetof(MGZoneObj, flags_68) == 0x68) ? 1 : -1];

// Zone entry tested by func_002d2158.
struct MGZoneEntry {
    u8 pad_0x0[0xc];
    u32 obj;                    // 0xc passed to Ti__MiniGame__obj_is_visible
    u8 pad_0x10[0xc];
    u8* field_1c;               // 0x1c optional record (func_002cf270 on its +4)
};
typedef char check_MGZoneEntry_obj[(offsetof(MGZoneEntry, obj) == 0xc) ? 1 : -1];
typedef char check_MGZoneEntry_1c[(offsetof(MGZoneEntry, field_1c) == 0x1c) ? 1 : -1];
