/*
 * The standard game object (YS::STDOBJ, 0x9f4 bytes), the base of most placed objects and
 * characters, with its ryj::PAX effects; also the YS::EVENT made by start_camera and two subclass
 * fields that the STDOBJ code reads. Used by unit_00197fe0.cpp and unit_00324808_structs.hpp.
 */
#ifndef UNIT_00197FE0_OBJ_H
#define UNIT_00197FE0_OBJ_H
// YS::STDOBJ layout as seen through raw offsets in unit_00197fe0.cpp.
// Only fields that unit_00197fe0.cpp touches are named; everything else is padding.
#include "../common/types.h"
#include "../common/bar_entry.h"
#include "../yasui/libys/obj_obj.h"
#include "../yasui/libys/objentry_obj.h"
#include "../yasui/libys/voice_obj.h"
#include "../yasui/libys/stdobj_obj.h"

#define U197_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define U197_CHECK(T, f, off) typedef char check_##T##_##f[(U197_OFFSETOF(T, f) == (off)) ? 1 : -1]



// YS::EVENT made by YS::STDOBJ::start_camera (176 bytes); only one field is known.
struct StdEvent {
    u8 pad_0x0[8];
    u8* pax;             // 0x08 set to the object's ryj::PAX before YS::EVENT::start
};
U197_CHECK(StdEvent, pax, 0x8);




// STDOBJ code (call_se, special commands) also reads two fields of the subclasses past the
// 0x9f4-byte YS::STDOBJ (stdobj_obj.h): this view adds them.
struct StdObj : YsStdObj {
    u8 pad_0x9f4[0xc8];
    u32 flags_abc;           // 0xabc bit 0x40 set with special command 11
    u8 pad_0xac0[0x38];
    u8* owner;               // 0xaf8 owner object used when flags_588 & 4
};
U197_CHECK(StdObj, flags_abc, 0xabc);
U197_CHECK(StdObj, owner, 0xaf8);

// Object behind the global pointer ys_player.
struct StdGlobal34e948 {
    u8 pad_0x0[0xb44];
    u8* command;           // 0xb44 object given to YS__PLAYER_COMMAND__set_special_command
};
U197_CHECK(StdGlobal34e948, command, 0xb44);

#endif
