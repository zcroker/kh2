#ifndef UNIT_0019BA60_OBJ_H
#define UNIT_0019BA60_OBJ_H
// YS::OBJ, YS::LOCKON and YS::RC_SEARCHER layouts as seen through raw offsets in unit_0019ba60.cpp.
// Only the fields that unit_0019ba60.cpp touches are named; everything else is padding.
#include "../common/types.h"

#define YS_OBJ_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define YS_OBJ_CHECK(T, f, off) typedef char check_##T##_##f[(YS_OBJ_OFFSETOF(T, f) == (off)) ? 1 : -1]

struct YsObj;

// Object at YsObj.info (0x008).
struct YsObjInfo {
    u8 pad_0x0[0x48];
    u16 flags_48;          // 0x48 bit 3 tested by YS__OBJ__is_entry_fly
};
YS_OBJ_CHECK(YsObjInfo, flags_48, 0x48);

// Controller object at YsObj.ctl (0x00c).
struct YsObjCtl {
    void** vt;             // 0x00
    u32 field_4;           // 0x04
    u32 flags_8;           // 0x08
};
YS_OBJ_CHECK(YsObjCtl, flags_8, 0x8);

// YS::PLAYER_COMMAND at YsObj.command (0xb44).
struct YsObjCommand {
    u8 pad_0x0[0x9e0];
    YsObj* owner;          // 0x9e0
    u8 pad_0x9e4[4];
    u8* field_9e8;         // 0x9e8 passed to YS::SHEET::is_pinch
};
YS_OBJ_CHECK(YsObjCommand, owner, 0x9e0);
YS_OBJ_CHECK(YsObjCommand, field_9e8, 0x9e8);

// Object at YsObj.field_130 (LOCKON::auto_lock reads a float from it).
struct YsObjSub130 {
    u8 pad_0x0[0x68];
    f32 field_68;          // 0x68 copied to LOCKONLayout.lock_value
};
YS_OBJ_CHECK(YsObjSub130, field_68, 0x68);

struct YsObj {
    void** vt;             // 0x000 slot 16 (+0x40) called by check_battle_to_relax / LOCKON exec
    u8 pad_0x4[4];
    YsObjInfo* info;       // 0x008
    YsObjCtl* ctl;         // 0x00c
    f32 field_10[4];       // 0x010 vector (is_jump_area)
    u8 pad_0x20[0xe8];
    u32 flags_108;         // 0x108
    u32 flags_10c;         // 0x10c
    u8 pad_0x110[0x20];
    YsObjSub130* field_130; // 0x130 (LOCKON::auto_lock)
    u8 pad_0x134[0x2c];
    u32 flags_160;         // 0x160
    u8 pad_0x164[0x328];
    u8* sheet;             // 0x48c (same offset as YsPlayerObj.sheet)
    u8 pad_0x490[0x7c];
    s32 field_50c;         // 0x50c command id (RC_SEARCHER)
    s32* field_510;        // 0x510 (is_hit_attack)
    u8 pad_0x514[0x74];
    u32 flags_588;         // 0x588
    u8 pad_0x58c[0x26c];
    u32 flags_7f8;         // 0x7f8
    u8 pad_0x7fc[0x2c];
    s32* field_828;        // 0x828 (obj_is_blocked)
    u8 pad_0x82c[0x314];
    u32* field_b40;        // 0xb40 record, word 0 == 2 means word 1 is an object
    YsObjCommand* command; // 0xb44 YS::PLAYER_COMMAND
    s32 field_b48;         // 0xb48
};
YS_OBJ_CHECK(YsObj, info, 0x8);
YS_OBJ_CHECK(YsObj, ctl, 0xc);
YS_OBJ_CHECK(YsObj, field_10, 0x10);
YS_OBJ_CHECK(YsObj, flags_108, 0x108);
YS_OBJ_CHECK(YsObj, flags_10c, 0x10c);
YS_OBJ_CHECK(YsObj, field_130, 0x130);
YS_OBJ_CHECK(YsObj, flags_160, 0x160);
YS_OBJ_CHECK(YsObj, sheet, 0x48c);
YS_OBJ_CHECK(YsObj, field_50c, 0x50c);
YS_OBJ_CHECK(YsObj, field_510, 0x510);
YS_OBJ_CHECK(YsObj, flags_588, 0x588);
YS_OBJ_CHECK(YsObj, flags_7f8, 0x7f8);
YS_OBJ_CHECK(YsObj, field_828, 0x828);
YS_OBJ_CHECK(YsObj, field_b40, 0xb40);
YS_OBJ_CHECK(YsObj, command, 0xb44);
YS_OBJ_CHECK(YsObj, field_b48, 0xb48);

#define YS_OBJ(p) ((YsObj*)(p))

// YS::LOCKON (fields seen in YS__LOCKON__reset / func_0019ca90 / libra / exec).
struct YsLockon {
    s32 mode;              // 0x00 1 = auto, 2 = locked
    u32 target[5];         // 0x04 YS::TARGET record (target[0] is the object)
    u32 mark;              // 0x18 dk::LockOn handle
    u32 field_1c;          // 0x1c (LOCKONLayout.lock_value)
    u32 libra;             // 0x20 handle freed by lockon_release_libra
    u32 field_24;          // 0x24
    YsObj* player;         // 0x28
    u32 field_2c;          // 0x2c
};
YS_OBJ_CHECK(YsLockon, target, 0x4);
YS_OBJ_CHECK(YsLockon, mark, 0x18);
YS_OBJ_CHECK(YsLockon, libra, 0x20);
YS_OBJ_CHECK(YsLockon, player, 0x28);
YS_OBJ_CHECK(YsLockon, field_2c, 0x2c);

#define YS_LOCKON(p) ((YsLockon*)(p))

// What YsRcSearcher.owner points at: its first word is the PLAYER_COMMAND.
struct YsRcOwner {
    YsObjCommand* command; // 0x00
};

// YS::RC_SEARCHER (also written by the constructors at 0x19d9d8 / 0x19da20).
struct YsRcSearcher {
    YsRcOwner* owner;      // 0x00
    u16 slot;              // 0x04 start of a YS::COMMAND_SLOT
    u8 pad_0x6[3];
    u8 field_9;            // 0x09
    u8 pad_0xa[6];
    s32 target[5];         // 0x10 YS::TARGET record
    s32 field_24;          // 0x24 bit 30 = out of range
    u8 pad_0x28[0x14];
    u32 field_3c;          // 0x3c
    u8 pad_0x40[0x10];
    s32 field_50;          // 0x50
};
YS_OBJ_CHECK(YsRcSearcher, field_9, 0x9);
YS_OBJ_CHECK(YsRcSearcher, target, 0x10);
YS_OBJ_CHECK(YsRcSearcher, field_24, 0x24);
YS_OBJ_CHECK(YsRcSearcher, field_3c, 0x3c);
YS_OBJ_CHECK(YsRcSearcher, field_50, 0x50);

#define YS_RCS(p) ((YsRcSearcher*)(p))

// YS::COMMAND_SLOT (12 bytes; embedded in RC_SEARCHER at 0x04 and RECOM at 0x24).
struct YsCommandSlot {
    u16 field_0;           // 0x00
    u16 field_2;           // 0x02 command id
    u8 field_4;            // 0x04
    u8 field_5;            // 0x05
    u8 pad_0x6[6];
};
YS_OBJ_CHECK(YsCommandSlot, field_2, 0x2);
YS_OBJ_CHECK(YsCommandSlot, field_5, 0x5);

// YS::RECOM (YS__RECOM__init / recom_clear / YS__RECOM__exec).
struct YsRecom {
    void* owner;           // 0x00 its word at 0x9e0 is the player object
    u32 field_4;           // 0x04
    void* field_8;         // 0x08 object with a vtable (slot 7 takes a position)
    u32 target[6];         // 0x0c YS::TARGET
    YsCommandSlot slot;    // 0x24 YS::COMMAND_SLOT
};
YS_OBJ_CHECK(YsRecom, field_8, 0x8);
YS_OBJ_CHECK(YsRecom, target, 0xc);
YS_OBJ_CHECK(YsRecom, slot, 0x24);

#define YS_RECOM(p) ((YsRecom*)(p))

#endif
