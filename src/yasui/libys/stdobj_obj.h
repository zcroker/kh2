/*
 * System overview: the standard object (YS::STDOBJ), field layout only.
 * What it models: YS::OBJ plus sound: a voice handle and embedded YS::VOICE object (0x9b8/0x9bc)
 * and two "singleton" sound effect slots (YsSingletonSe, se id = bank * 1000 + number).
 * It is the base of battle objects (btlobj_obj.h) and the world map object.
 * Main structs: YsStdObj, YsSingletonSe.
 */
#pragma once
// YS::STDOBJ field layout (0x9f4 bytes): YS::OBJ plus the sound members. The one shared definition.
// Size: the worldmap object built on STDOBJ (WmObj, unit_002c53c8_obj.h) has its own field at 0x9f4,
// and the STDOBJ destructor (YS__STDOBJ__dtor_delete) tears down only the voice and the two SE nodes.
// Fields past 0x9f4 that STDOBJ code reads (StdObj in unit_00197fe0_obj.h) belong to the subclasses.
// Replaces the STDOBJ part of StdObj (unit_00197fe0_obj.h); WmObj (unit_002c53c8_obj.h) and
// WmSymbol (unit_002bebd0_structs.hpp, built by YS__STDOBJ__STDOBJ_base) derive from it.
#include "../../common/types.h"
#include "obj_obj.h"
#include "voice_obj.h"

#define YS_STDOBJ_CHECK(T, f, off) typedef char check_##T##_##f[(((u32)&((T*)0)->f) == (off)) ? 1 : -1]

// YS::SINGLETON_SE, 12 bytes (two of them at YsStdObj::se; old StdObjSe).
struct YsSingletonSe {
    u8 pad_0x0[8];
    s32 id;                  // 0x08 se id (bank * 1000 + number)
};
typedef char check_YsSingletonSe_size[(sizeof(YsSingletonSe) == 0xc) ? 1 : -1];

struct YsStdObj : YsObj {
    union {                  // 0x9b4
        s16* se_bank;        // se_bank[1] = se bank number
        u8* se_bank_p;       // old YsU1bObj::field_9b4 (unit_001b2780 reads the s16 at +2 by byte offset)
    };
    u32 voice;               // 0x9b8 YS::VOICE handle (&voice_obj or 0)
    YsVoice voice_obj;       // 0x9bc pointed to by voice once a voice bar entry is found
    YsSingletonSe se[2];     // 0x9dc
};
YS_STDOBJ_CHECK(YsStdObj, se_bank, 0x9b4);
YS_STDOBJ_CHECK(YsStdObj, voice, 0x9b8);
YS_STDOBJ_CHECK(YsStdObj, voice_obj, 0x9bc);
YS_STDOBJ_CHECK(YsStdObj, se, 0x9dc);
typedef char check_YsStdObj_size[(sizeof(YsStdObj) == 0x9f4) ? 1 : -1];
