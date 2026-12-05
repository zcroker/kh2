#ifndef UNIT_0019BA60_OBJ_H
#define UNIT_0019BA60_OBJ_H
// YS::OBJ, YS::LOCKON and YS::RC_SEARCHER layouts as seen through raw offsets in unit_0019ba60.cpp.
// Only the fields that unit_0019ba60.cpp touches are named; everything else is padding.
#include "../common/types.h"
#include "../yasui/libys/obj_obj.h"
#include "../yasui/libys/objentry_obj.h"

#define YS_OBJ_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define YS_OBJ_CHECK(T, f, off) typedef char check_##T##_##f[(YS_OBJ_OFFSETOF(T, f) == (off)) ? 1 : -1]

struct YsObj19ba60;


// Controller object at YsObj19ba60.ctl (0x00c).
struct YsObjCtl {
    void** vt;             // 0x00
    u32 field_4;           // 0x04
    u32 flags_8;           // 0x08
};
YS_OBJ_CHECK(YsObjCtl, flags_8, 0x8);

// YS::PLAYER_COMMAND at YsObj19ba60.command (0xb44).
struct YsObjCommand {
    u8 pad_0x0[0x9e0];
    YsObj19ba60* owner;          // 0x9e0
    u8 pad_0x9e4[4];
    u8* field_9e8;         // 0x9e8 passed to YS::SHEET::is_pinch
};
YS_OBJ_CHECK(YsObjCommand, owner, 0x9e0);
YS_OBJ_CHECK(YsObjCommand, field_9e8, 0x9e8);

// Object at YsObj19ba60.field_130 (LOCKON::auto_lock reads a float from it).
struct YsObjSub130 {
    u8 pad_0x0[0x68];
    f32 field_68;          // 0x68 copied to LOCKONLayout.lock_value
};
YS_OBJ_CHECK(YsObjSub130, field_68, 0x68);

struct YsObj19ba60 : YsObj {
    u8 pad_0x9b4[0x18c];
    u32* field_b40;        // 0xb40 record, word 0 == 2 means word 1 is an object
    YsObjCommand* command; // 0xb44 YS::PLAYER_COMMAND
    s32 field_b48;         // 0xb48
};
YS_OBJ_CHECK(YsObj19ba60, field_b40, 0xb40);
YS_OBJ_CHECK(YsObj19ba60, command, 0xb44);
YS_OBJ_CHECK(YsObj19ba60, field_b48, 0xb48);

#define YS_OBJ(p) ((YsObj19ba60*)(p))

// YS::LOCKON (fields seen in YS__LOCKON__reset / func_0019ca90 / libra / exec).
struct YsLockon {
    s32 mode;              // 0x00 1 = auto, 2 = locked
    u32 target[5];         // 0x04 YS::TARGET record (target[0] is the object)
    u32 mark;              // 0x18 dk::LockOn handle
    u32 field_1c;          // 0x1c (LOCKONLayout.lock_value)
    u32 libra;             // 0x20 handle freed by lockon_release_libra
    u32 field_24;          // 0x24
    YsObj19ba60* player;         // 0x28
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
    u8 pad_0x4[0x22];
    u16 field_26;          // 0x26 passed to YS::LIMIT_TABLE::GetAutoCommand
};
YS_OBJ_CHECK(YsRcOwner, field_26, 0x26);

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

// Command record passed to YS::RC_SEARCHER::set (a1) and YS::COMMAND_SLOT::set.
struct YsCommandRec {
    u8 pad_0x0[0x28];
    u16 field_28;          // 0x28 range: 0 = none, else max distance to the target
};
YS_OBJ_CHECK(YsCommandRec, field_28, 0x28);

// Record returned by YS::PLAYER_COMMAND::get_override.
struct YsCommandOverride {
    u16 field_0;           // 0x00
    u16 field_2;           // 0x02 command id
    u8 pad_0x4[8];
    u8 target[0x14];       // 0x0c YS::TARGET record
};
YS_OBJ_CHECK(YsCommandOverride, field_2, 0x2);
YS_OBJ_CHECK(YsCommandOverride, target, 0xc);

#endif
