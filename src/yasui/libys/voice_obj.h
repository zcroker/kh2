/*
 * System overview: the voice player (YS::VOICE, 0x20 bytes), field layout only.
 * What it models: a character voice channel: vtable (EE or IOP version), active state, request id
 * and priority. Embedded in YS::STDOBJ (0x9bc), YS::LIMIT and the party object.
 * Main struct: YsVoice.
 */
#pragma once
// YS::VOICE field layout (0x20 bytes): the one shared definition of the voice object.
// Replaces the views StdObjVoice (unit_00197fe0_obj.h), U1ada38Voice (unit_001ada38_structs.hpp),
// YsLimitVoice (unit_001b2780_obj.h) and YsPartyVoice (party_obj.h).
#include "../../common/types.h"
#include <stddef.h>

// vtable ys_voice_ee_vtable or ys_voice_iop_vtable; embedded in StdObj (0x9bc), YS::LIMIT (0x48) and the party object (0xb08).
struct YsVoice {
    u32 vt;                 // 0x00
    s32 active;             // 0x04 1 when the bank is bound, 2 once a voice bar entry is found
    s32 request_id;            // 0x08 request id (< 0 when idle; -1 on reset)
    s32 request_priority;            // 0x0c request priority
    s32 field_10;           // 0x10
    s32 field_14;           // 0x14 0x1800 on reset
    s32 field_18;           // 0x18 set by YS__VOICE__request
    union {                 // 0x1c
        void* data;         // bar entry data (unit_00197fe0 stores it as a pointer: no alias with the int stores)
        s32 bank;           // result of YS__VOICE__GetBank (party)
    };
};
typedef char check_ysv_8[(offsetof(YsVoice, request_id) == 0x8) ? 1 : -1];
typedef char check_ysv_18[(offsetof(YsVoice, field_18) == 0x18) ? 1 : -1];
typedef char check_ysv_data[(offsetof(YsVoice, data) == 0x1c) ? 1 : -1];
typedef char check_ysv_size[(sizeof(YsVoice) == 0x20) ? 1 : -1];
