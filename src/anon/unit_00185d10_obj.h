/*
 * System overview (header): YS::BTLOBJ and YS::ACT layouts as seen through raw offsets in
 *   unit_00185d10.cpp. Only the fields that unit_00185d10.cpp touches are named; everything else is
 *   padding.
 * Used by: src/anon/unit_00185d10.cpp.
 * Types: YsBtlCtl, YsSheetMpdrive, YsActOwner, YsActDesc, YsActTableEnt, YsDamageMsg, YsPrefPlayer.
 */
#ifndef UNIT_00185D10_OBJ_H
#define UNIT_00185D10_OBJ_H
// YS::BTLOBJ and YS::ACT layouts as seen through raw offsets in unit_00185d10.cpp.
// Only the fields that unit_00185d10.cpp touches are named; everything else is padding.
#include "../common/types.h"
#include "../yasui/libys/obj_obj.h"
#include "../yasui/libys/btlobj_obj.h"
#include "../yasui/libys/sheet_obj.h"

#define YS_BTL_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define YS_BTL_CHECK(T, f, off) typedef char check_##T##_##f[(YS_BTL_OFFSETOF(T, f) == (off)) ? 1 : -1]

// Controller object at YsBtlObj.ctl.
struct YsBtlCtl {
    u32 vt;                // 0x0
    u32 field_4;           // 0x4
    u32 flags_8;           // 0x8
};

// YS::BTLOBJ: yasui/libys/btlobj_obj.h (YsBtlObj).

#define YS_BTL(p) ((YsBtlObj*)(p))



#define YS_ACT(p) ((YsAct*)(p))

// YS::SHEET layout: src/yasui/libys/sheet_obj.h (YsSheet, YsSheetSub12c).
// SHEET::mpdrive also reads a word at this+0x48c, past the end of a sheet (0x268 bytes); kept as a local view.
struct YsSheetMpdrive {
    u8 pad_0x0[0x48c];
    u32 sheet;         // 0x48c passed to YS__SHEET__set_mpdrive_time
};
YS_BTL_CHECK(YsSheetMpdrive, sheet, 0x48c);

#define YS_SHEET(p) ((YsSheet*)(p))

// Link record at YsAct.owner.
struct YsActOwner {
    u32 field_0;           // 0x0
    u8* obj;               // 0x4 the YsBtlObj
};
YS_BTL_CHECK(YsActOwner, obj, 0x4);

// Record at YsAct.desc (partial view).
struct YsActDesc {
    u8 pad_0x0[0xa];
    u16 field_a;           // 0xa passed to act_owner_vm_syscallback
};
YS_BTL_CHECK(YsActDesc, field_a, 0xa);

// Record returned by YS::ACT::TABLE::search (partial view).
struct YsActTableEnt {
    u8 pad_0x0[0x14];
    union { u16 h; u32 w; } field_14;  // 0x14 passed to act_owner_vm_syscallback (as u16)
};
YS_BTL_CHECK(YsActTableEnt, field_14, 0x14);

// Damage message given to the YS::BTLOBJ exec_damage_* handlers (partial view).
struct YsDamageMsg {
    f32 dir[4];            // 0x00
    u8 pad_0x10[8];
    u32 flags;             // 0x18 bit 0 set once the damage motion is pushed
    u32 field_1c;          // 0x1c passed to YS::BTLOBJ::tornado
};
YS_BTL_CHECK(YsDamageMsg, flags, 0x18);
YS_BTL_CHECK(YsDamageMsg, field_1c, 0x1c);

// Player preference block behind ys_pref_player (partial view).
struct YsPrefPlayer {
    u8 pad_0x0[0x38];
    f32 hitback_scale;          // 0x38 scales the hitback speed
};
YS_BTL_CHECK(YsPrefPlayer, hitback_scale, 0x38);

#endif
