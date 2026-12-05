#ifndef UNIT_00197FE0_OBJ_H
#define UNIT_00197FE0_OBJ_H
// YS::STDOBJ layout as seen through raw offsets in unit_00197fe0.cpp.
// Only fields that unit_00197fe0.cpp touches are named; everything else is padding.
#include "../common/types.h"
#include "../yasui/libys/obj_obj.h"
#include "../yasui/libys/objentry_obj.h"

#define U197_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define U197_CHECK(T, f, off) typedef char check_##T##_##f[(U197_OFFSETOF(T, f) == (off)) ? 1 : -1]



// YS::EVENT made by YS::STDOBJ::start_camera (176 bytes); only one field is known.
struct StdEvent {
    u8 pad_0x0[8];
    u8* field_8;             // 0x08 set to the object's ryj::PAX before YS::EVENT::start
};
U197_CHECK(StdEvent, field_8, 0x8);

// Entry returned by bar_find_nth / bar_find_named.
struct StdBarEntry {
    u8 pad_0x0[8];
    s32 data;                // 0x08 entry data (pointer or offset)
};
U197_CHECK(StdBarEntry, data, 0x8);



// YS::VOICE object at StdObj.voice_obj; vtable ys_voice_ee_vtable.
struct StdObjVoice {
    u32 vt;                  // 0x00
    s32 field_4;             // 0x04
    s32 field_8;             // 0x08
    s32 field_c;             // 0x0c
    s32 field_10;            // 0x10
    s32 field_14;            // 0x14
    u8 pad_0x18[0x1c - 0x18];
    void* data;              // 0x1c bar entry data
};

// One of the two SINGLETON_SE objects at StdObj.se (0x9dc), 12 bytes each.
struct StdObjSe {
    u8 pad_0x0[8];
    s32 id;                  // 0x08 se id (bank * 1000 + number)
};

struct StdObj : YsObj {
    s16* se_bank;            // 0x9b4 se_bank[1] = se bank number
    u32 voice;               // 0x9b8 YS::VOICE handle (&voice_obj or 0)
    StdObjVoice voice_obj;    // 0x9bc pointed to by voice once a voice bar entry is found
    StdObjSe se[2];          // 0x9dc
    u8 pad_0x9f4[0xc8];
    u32 flags_abc;           // 0xabc bit 0x40 set with special command 11
    u8 pad_0xac0[0x38];
    u8* owner;               // 0xaf8 owner object used when flags_588 & 4
};

U197_CHECK(StdObj, se_bank, 0x9b4);
U197_CHECK(StdObj, voice, 0x9b8);
U197_CHECK(StdObj, voice_obj, 0x9bc);
U197_CHECK(StdObj, se, 0x9dc);
U197_CHECK(StdObj, flags_abc, 0xabc);
U197_CHECK(StdObj, owner, 0xaf8);
U197_CHECK(StdObjVoice, data, 0x1c);

// Object behind the global pointer ys_player.
struct StdGlobal34e948 {
    u8 pad_0x0[0xb44];
    u8* field_b44;           // 0xb44 object given to YS__PLAYER_COMMAND__set_special_command
};
U197_CHECK(StdGlobal34e948, field_b44, 0xb44);

#endif
