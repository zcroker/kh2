/*
 * System overview: the battle object (YS::BTLOBJ), field layout only.
 * What it models: enemies and other fighters, built on YS::STDOBJ. Main fields: the YS::TARGET
 * record (0x9f4), YS::OBJ_ATTACK (0xa08), prizes carried and presents dropped on defeat, the
 * hitback vector, the hit mark effect and the YS::LOCKON pointer (0xb40).
 * Main struct: YsBtlObj; subclasses add fields past 0xb44.
 * Connections: prize drops go through YS::PRIZE_CA and YS::PRIZEBOX (prizebox_obj.h).
 */
#pragma once
// YS::BTLOBJ field layout (battle object: enemies and other fighters), on top of YS::STDOBJ.
// The one shared definition; replaces YsBtlObj (unit_00185d10_obj.h), YsBtlObjAf4 (unit_0018f140_structs.hpp)
// and UgBtlObj (unit_00199688_structs.hpp), and is the base of YsSheetOwner (unit_0019fb70_structs.hpp)
// and YsU1bObj (unit_001b2780_obj.h), whose fields past 0xb44 belong to the subclasses.
// 0xb44 is the size of the old YsBtlObj view (last field lockon at 0xb40); the real size is not proven
// (the party command pointer at 0xb44 belongs to YS::PARTY).
#include "../../common/types.h"
#include "stdobj_obj.h"

#define YS_BTLOBJ_CHECK(T, f, off) typedef char check_##T##_##f[(((u32)&((T*)0)->f) == (off)) ? 1 : -1]

struct YsBtlObj : YsStdObj {
    u8 target[0x14];       // 0x9f4 YS::TARGET (unit_001b2780 passes it to YS__TARGET__search_by_kind)
    u8 attack[0x9c];       // 0xa08 YS::OBJ_ATTACK
    s32 field_aa4;         // 0xaa4
    union {                // 0xaa8
        s32 field_aa8;
        u32 group_id;      // YS::UNIT_GROUP id (old UgBtlObj::group_id)
    };
    s32 tornado_obj;         // 0xaac (reset_tornado)
    u8 pad_0xab0[0x8];
    u32 field_ab8;         // 0xab8
    union {                // 0xabc
        s32 field_abc[3];
        u32 mask_abc[3];   // on, set, off (old YsU1bObj::mask_abc)
    };
    s32 prize_count;       // 0xac8 prizes carried: YS::PRIZE_CA::Appear spawns and decrements, on_get increments
    s32 present_count;     // 0xacc count passed to YS__PRIZEBOX__DropNmPresent on defeat (other callers pass 1)
    f32 hitback[4];        // 0xad0 hitback vector; [3] is its speed
    u8* hitmark;           // 0xae0 ryj::EFFECT (bind_hitmark)
    union {                // 0xae4
        u8* field_ae4;     // another object (checked with YS__OBJ__is_exist)
        u32 attacker;      // set by YS__PIERROT__set_attacker (old YsU1bObj::attacker)
    };
    u32 field_ae8;         // 0xae8
    u32 field_aec;         // 0xaec attacker when its field_3b0 == 1
    u32 field_af0;         // 0xaf0 id saved by the lock-on code (Lockon::objId)
    f32 field_af4;         // 0xaf4 set by trap 0x18f410 (old YsBtlObjAf4::field_af4)
    u8 pad_0xaf8[0x48];
    u8* lockon;            // 0xb40 YS::LOCKON
};
YS_BTLOBJ_CHECK(YsBtlObj, target, 0x9f4);
YS_BTLOBJ_CHECK(YsBtlObj, attack, 0xa08);
YS_BTLOBJ_CHECK(YsBtlObj, field_aa4, 0xaa4);
YS_BTLOBJ_CHECK(YsBtlObj, group_id, 0xaa8);
YS_BTLOBJ_CHECK(YsBtlObj, field_ab8, 0xab8);
YS_BTLOBJ_CHECK(YsBtlObj, field_abc, 0xabc);
YS_BTLOBJ_CHECK(YsBtlObj, hitback, 0xad0);
YS_BTLOBJ_CHECK(YsBtlObj, hitmark, 0xae0);
YS_BTLOBJ_CHECK(YsBtlObj, field_ae4, 0xae4);
YS_BTLOBJ_CHECK(YsBtlObj, field_aec, 0xaec);
YS_BTLOBJ_CHECK(YsBtlObj, field_af0, 0xaf0);
YS_BTLOBJ_CHECK(YsBtlObj, field_af4, 0xaf4);
YS_BTLOBJ_CHECK(YsBtlObj, lockon, 0xb40);
typedef char check_YsBtlObj_size[(sizeof(YsBtlObj) == 0xb44) ? 1 : -1];
