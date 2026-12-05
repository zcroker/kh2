#ifndef UNIT_00197FE0_OBJ_H
#define UNIT_00197FE0_OBJ_H
// YS::STDOBJ layout as seen through raw offsets in unit_00197fe0.cpp.
// Only fields that unit_00197fe0.cpp touches are named; everything else is padding.
#include "../common/types.h"

#define U197_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define U197_CHECK(T, f, off) typedef char check_##T##_##f[(U197_OFFSETOF(T, f) == (off)) ? 1 : -1]

// Object entry record at StdObj.entry (0x08).
struct StdObjEntry {
    u8 pad_0x0[0x48];
    u16 flags_48;            // 0x48 bit 6 passed to YS::OBJOCC::init
    u8 pad_0x4a[0x4e - 0x4a];
    u16 field_4e;            // 0x4e passed to func_00195858
};

U197_CHECK(StdObjEntry, flags_48, 0x48);
U197_CHECK(StdObjEntry, field_4e, 0x4e);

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

// YS::OBJOCC object at StdObj.occ (0x800); only the start is known.
struct StdObjOcc {
    u8 pad_0x0[0xc];
    s32 field_c;             // 0x0c copied to StdObj.field_60c after init
};

// Resource set at StdObj.res (0x7a0).
struct StdObjRes {
    u8 pad_0x0[0x10];
    s32 bar;                 // 0x10 bar archive searched by bar_find_nth / bar_find_named
    s32 bar_14;              // 0x14 passed to func_0017ebe8
};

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

struct StdObj {
    u32 vt;                  // 0x000 vtable
    u8 pad_0x4[0x8 - 0x4];
    StdObjEntry* entry;      // 0x008
    u8 pad_0xc[0x80 - 0xc];
    u32 pax;                 // 0x080 ryj::PAX object starts here
    u8 pad_0x84[0x8c - 0x84];
    u32 pax_8c;              // 0x08c
    u8 pad_0x90[0x10c - 0x90];
    u32 flags_10c;           // 0x10c 0x800 = special command set
    u8 sub_110[0x140 - 0x110];   // 0x110 object passed to func_00195858
    u8 motion[0x474 - 0x140];    // 0x140 YS::MOTION object starts here
    u8 collision_flag[0x47c - 0x474]; // 0x474 YS::COLLISION_FLAG
    u8 attack_bits[0x488 - 0x47c];    // 0x47c bitset tested by motion_attack_on
    s32 special_cmd_count;   // 0x488 +1 by set_special_command, -1 by reset
    u8 pad_0x48c[0x588 - 0x48c];
    u32 flags_588;           // 0x588
    u8 pad_0x58c[0x60c - 0x58c];
    s32 field_60c;           // 0x60c
    u8 pad_0x610[0x7a0 - 0x610];
    StdObjRes res;           // 0x7a0
    u8 pad_0x7b8[0x800 - 0x7b8];
    StdObjOcc occ;           // 0x800 YS::OBJOCC object
    u8 pad_0x810[0x9b4 - 0x810];
    s16* se_bank;            // 0x9b4 se_bank[1] = se bank number
    u32 voice;               // 0x9b8 YS::VOICE handle (&voice_obj or 0)
    StdObjVoice voice_obj;    // 0x9bc pointed to by voice once a voice bar entry is found
    StdObjSe se[2];          // 0x9dc
    u8 pad_0x9f4[0xabc - 0x9f4];
    u32 flags_abc;           // 0xabc bit 0x40 set with special command 11
    u8 pad_0xac0[0xaf8 - 0xac0];
    u8* owner;               // 0xaf8 owner object used when flags_588 & 4
};

U197_CHECK(StdObj, entry, 0x8);
U197_CHECK(StdObj, pax, 0x80);
U197_CHECK(StdObj, pax_8c, 0x8c);
U197_CHECK(StdObj, flags_10c, 0x10c);
U197_CHECK(StdObj, sub_110, 0x110);
U197_CHECK(StdObj, motion, 0x140);
U197_CHECK(StdObj, collision_flag, 0x474);
U197_CHECK(StdObj, attack_bits, 0x47c);
U197_CHECK(StdObj, occ, 0x800);
U197_CHECK(StdObj, special_cmd_count, 0x488);
U197_CHECK(StdObj, flags_588, 0x588);
U197_CHECK(StdObj, field_60c, 0x60c);
U197_CHECK(StdObj, res, 0x7a0);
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
