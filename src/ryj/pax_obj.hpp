#pragma once

#include "../common/types.h"
#include <stddef.h>

// Memory layout of a ryj::PAX object (one running effect node of the PAX manager), as seen from
// the ryj__PAX__ / ryj__PAX__MANAGER__ functions in unit_001deb58. Only touched fields are named.

// Effect definition record the node points at (+0x44).
struct RyjPaxDef {
    u8 pad_0x0[5];
    u8 field_5;             // 0x05 passed as a float to func_001dc978
    u8 pad_0x6[0x10 - 0x6];
    u32 flags;              // 0x10 0x40/0x80 = delete mode, 0x200 = do not rebind
};

struct RyjPaxObj {
    u8 pad_0x0[0x40];
    union {                 // 0x40 effect handle (func_001dc5f8 / func_001dc670 / ryj__EFFECT__is_draw)
        u32 effect;
        s32 effect_s;
        u8* effect_p;
    };
    RyjPaxDef* def;         // 0x44
    union {                 // 0x48 bound object (a YS::OBJ)
        u32 bind;
        u8* bind_p;
    };
    f32 time;               // 0x4c
    f32 delay;              // 0x50
    s32 se;                 // 0x54 sound effect handle, < 0 = none
    void* buffer;           // 0x58 freed by ryj__PAX__free_buffer
    u32 flags;              // 0x5c 4/8 = buffer kind, 0x20 = deleted
    RyjPaxObj* next;        // 0x60
};

// The manager holds the node list head at +0x0c.
struct RyjPaxManager {
    u8 pad_0x0[0xc];
    union {
        RyjPaxObj* head;    // 0x0c
        u32 head_u;
    };
};

#define RYJ_PAX_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
RYJ_PAX_CHECK(RyjPaxDef, flags, 0x10);
RYJ_PAX_CHECK(RyjPaxObj, effect, 0x40);
RYJ_PAX_CHECK(RyjPaxObj, bind, 0x48);
RYJ_PAX_CHECK(RyjPaxObj, se, 0x54);
RYJ_PAX_CHECK(RyjPaxObj, flags, 0x5c);
RYJ_PAX_CHECK(RyjPaxObj, next, 0x60);
RYJ_PAX_CHECK(RyjPaxManager, head, 0xc);
