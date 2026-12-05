#ifndef UNIT_00169F98_OBJ_H
#define UNIT_00169F98_OBJ_H
// YS::OBJ layout as seen through raw offsets in unit_00169f98.cpp.
// Only fields that unit_00169f98.cpp touches are named; everything else is padding.
#include "../common/types.h"

#define U169_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define U169_CHECK(T, f, off) typedef char check_##T##_##f[(U169_OFFSETOF(T, f) == (off)) ? 1 : -1]

// Object entry record at U169Obj.entry (0x08); read by the YS::OBJ::get_* methods.
struct U169ObjEntry {
    u32 id;                  // 0x00 get_entry_id
    u8 type;                 // 0x04 get_type
    u8 sub_type;             // 0x05 get_sub_type
    u8 field_6;              // 0x06
    u8 skeleton_num;         // 0x07 get_skeleton_num
    u8 pad_0x8[0x4a - 0x8];
    u8 field_4a;             // 0x4a
    u8 pad_0x4b;
    u16 part_num;            // 0x4c get_part_num
    u16 field_4e;            // 0x4e passed to YS__PREF__Party
    f32 weight;              // 0x50 YS__OBJ__get_weight
    u8 field_54;             // 0x54
};

// Unit data record stored at U169Obj.unit_arg[0] by _OVR_set_unit_data.
struct U169UnitData {
    u8 pad_0x0[0x1c];
    u8 appear_way;           // 0x1c get_appear_way
    u8 pad_0x1d;
    u16 serial;              // 0x1e get_serial
    u32 arg[2];              // 0x20 copied to U169Obj.unit_arg[1..2]
    u16 field_28;            // 0x28
    u8 pad_0x2a[0x31 - 0x2a];
    u8 field_31;             // 0x31
};

// Object at U169Obj.ctl (0x0c); called through its vtable.
struct U169ObjCtl {
    void** vt;               // 0x00
    u32 field_4;             // 0x04
    u32 flags_8;             // 0x08
};

struct U169Obj {
    u32 vt;                  // 0x000 vtable
    u8 pad_0x4[0x8 - 0x4];
    U169ObjEntry* entry;     // 0x008
    U169ObjCtl* ctl;         // 0x00c
    u8 pad_0x10[0x80 - 0x10];
    u32 field_80;            // 0x080
    u8 pad_0x84[0x108 - 0x84];
    u32 flags_108;           // 0x108
    u8 pad_0x10c[0x118 - 0x10c];
    f32 field_118;           // 0x118 returned by get_jump_height_2
    u8 pad_0x11c[0x164 - 0x11c];
    u32 flags_164;           // 0x164
    u8 pad_0x168[0x484 - 0x168];
    u32 vm;                  // 0x484 YS::VM handle (start_vm/exec_vm)
    u32 field_488;           // 0x488
    u32 sheet;               // 0x48c freed with YS__SHEET__Free
    u8 pad_0x490[0x500 - 0x490];
    u32 field_500;           // 0x500
    u8 pad_0x504[0x508 - 0x504];
    u32 path;                // 0x508 Ti::Path, deleted in the dtor
    u8 pad_0x50c[0x510 - 0x50c];
    u32 clsn_510;            // 0x510 freed with YS__OBJCLSN__free
    u8 pad_0x514[0x540 - 0x514];
    f32 field_540[4];        // 0x540 quadword
    f32 xyzrot[3];           // 0x550 written by set_xyzrot
    f32 field_55c;           // 0x55c
    u8 pad_0x560[0x588 - 0x560];
    u32 flags_588;           // 0x588
    u8 pad_0x58c[0x5fc - 0x58c];
    f32 field_5fc;           // 0x5fc
    u8 pad_0x600[0x66c - 0x600];
    f32 wish_dir;            // 0x66c set_wish_dir/get_wish_dir
    u32 field_670;           // 0x670
    u8 pad_0x674[0x7ac - 0x674];
    u32 field_7ac;           // 0x7ac array searched by bar_find_nth
    u8 pad_0x7b0[0x7f8 - 0x7b0];
    u32 flags_7f8;           // 0x7f8
    u8 pad_0x7fc[0x818 - 0x7fc];
    u32 field_818;           // 0x818
    u32 unit_arg[3];         // 0x81c get/set_unit_arg; [0] is the U169UnitData pointer
    u32 clsn_828;            // 0x828 freed with YS__OBJCLSN__free
    u8 pad_0x82c[0x890 - 0x82c];
    f32 first_pos[4];        // 0x890 reset_first_pos
    u8 pad_0x8a0[0x8b0 - 0x8a0];
    u32 field_8b0;           // 0x8b0 object called through its vtable
    u8 pad_0x8b4[0x8d8 - 0x8b4];
    u32 coll_data;           // 0x8d8 YS__COLLISION_DATA handle
    u8 pad_0x8dc[0xac8 - 0x8dc];
    u32 field_ac8;           // 0xac8
    u32 field_acc;           // 0xacc
};

U169_CHECK(U169ObjEntry, type, 0x4);
U169_CHECK(U169ObjEntry, skeleton_num, 0x7);
U169_CHECK(U169ObjEntry, field_4a, 0x4a);
U169_CHECK(U169ObjEntry, part_num, 0x4c);
U169_CHECK(U169ObjEntry, field_4e, 0x4e);
U169_CHECK(U169ObjEntry, weight, 0x50);
U169_CHECK(U169ObjEntry, field_54, 0x54);
U169_CHECK(U169UnitData, appear_way, 0x1c);
U169_CHECK(U169UnitData, serial, 0x1e);
U169_CHECK(U169UnitData, arg, 0x20);
U169_CHECK(U169UnitData, field_28, 0x28);
U169_CHECK(U169UnitData, field_31, 0x31);
U169_CHECK(U169ObjCtl, flags_8, 0x8);
U169_CHECK(U169Obj, entry, 0x8);
U169_CHECK(U169Obj, ctl, 0xc);
U169_CHECK(U169Obj, field_80, 0x80);
U169_CHECK(U169Obj, flags_108, 0x108);
U169_CHECK(U169Obj, field_118, 0x118);
U169_CHECK(U169Obj, flags_164, 0x164);
U169_CHECK(U169Obj, vm, 0x484);
U169_CHECK(U169Obj, field_488, 0x488);
U169_CHECK(U169Obj, sheet, 0x48c);
U169_CHECK(U169Obj, field_500, 0x500);
U169_CHECK(U169Obj, path, 0x508);
U169_CHECK(U169Obj, clsn_510, 0x510);
U169_CHECK(U169Obj, field_540, 0x540);
U169_CHECK(U169Obj, xyzrot, 0x550);
U169_CHECK(U169Obj, field_55c, 0x55c);
U169_CHECK(U169Obj, flags_588, 0x588);
U169_CHECK(U169Obj, field_5fc, 0x5fc);
U169_CHECK(U169Obj, wish_dir, 0x66c);
U169_CHECK(U169Obj, field_670, 0x670);
U169_CHECK(U169Obj, field_7ac, 0x7ac);
U169_CHECK(U169Obj, flags_7f8, 0x7f8);
U169_CHECK(U169Obj, field_818, 0x818);
U169_CHECK(U169Obj, unit_arg, 0x81c);
U169_CHECK(U169Obj, clsn_828, 0x828);
U169_CHECK(U169Obj, first_pos, 0x890);
U169_CHECK(U169Obj, field_8b0, 0x8b0);
U169_CHECK(U169Obj, coll_data, 0x8d8);
U169_CHECK(U169Obj, field_ac8, 0xac8);
U169_CHECK(U169Obj, field_acc, 0xacc);

// Entry returned by bar_find_nth on U169Obj.field_7ac (type 3).
struct U169BarEntry {
    u8 pad_0x0[8];
    u32 field_8;             // 0x08 VM program given to YS__OBJ__start_vm (0 = none)
};
U169_CHECK(U169BarEntry, field_8, 0x8);

// Record returned by YS__OBJ__search_collision (func_0016b558).
struct U169Collision {
    u8 pad_0x0[6];
    u16 bone;                // 0x06 bone index for YS__OBJ__get_bone_matrix
    s16 field_8;             // 0x08 returned as a float
};
U169_CHECK(U169Collision, bone, 0x6);
U169_CHECK(U169Collision, field_8, 0x8);

// Object at U169Obj.field_818 (same view as YsTrapSub818 in unit_00171e58_obj.h).
struct U169Sub818Rec {
    u16 field_0;             // 0x00
    u16 id;                  // 0x02 matched by func_0016b860
};
struct U169Sub818 {
    u32 field_0;             // 0x00
    u32 flags_4;             // 0x04
    U169Sub818Rec* rec;      // 0x08
};
U169_CHECK(U169Sub818, rec, 0x8);

// Party tuning record returned by YS__PREF__Party.
struct U169PrefParty {
    u8 pad_0x0[0x30];
    f32 field_30;            // 0x30 subtracted from the y of the subjective camera position
};
U169_CHECK(U169PrefParty, field_30, 0x30);

#endif
