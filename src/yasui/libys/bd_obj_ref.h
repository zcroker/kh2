#pragma once
// Object reference passed in a BD_VALUE slot to the script traps (bd[i].p points at it):
// the word at +4 is the object. Other views of the same record: YsTrapRef
// (unit_0018f140_structs.hpp, unit_00171e58_obj.h) and TsTrapRef (unit_002e7b10_structs.hpp).
#include <stddef.h>
#include "../../common/types.h"

struct YsBdObjRef {
    u32 field_0;   // 0x0
    u8* obj;       // 0x4 the object
};
typedef char check_YsBdObjRef_obj[(offsetof(YsBdObjRef, obj) == 0x4) ? 1 : -1];

#define YS_BD_OBJ(v) (((YsBdObjRef*)(v).p)->obj)
