/*
 * System overview (header): Object layouts for the small functions in tiny_auto80_queue.cpp. Each
 *   struct holds only the fields that this file touches; offsets are checked below.
 * Used by: src/anon/unit_002588e8.cpp, src/anon/unit_00254020.cpp, src/anon/unit_002748a0.cpp.
 * Types: Ta80Vtbl, Ta80VObj, Ta80YsObj, Ta80B40, Ta80ReadWk, Ta80Ent36, Ta80Obj239cf0,
 *   Ta80MCardHdr, Ta80MCardEntry, Ta80MCardSlots, Ta80SaveFlags, Ta80Save and 27 more.
 */
// Object layouts for the small functions in tiny_auto80_queue.cpp.
// Each struct holds only the fields that this file touches; offsets are checked below.
#ifndef TINY_AUTO80_QUEUE_OBJS_HPP
#define TINY_AUTO80_QUEUE_OBJS_HPP
#include "../common/types.h"
#include <stddef.h>

// Generic vtable: slot_NN is the function pointer at byte offset NN.
struct Ta80Vtbl {
    u32 slot_00;
    u32 slot_04;
    u32 slot_08;
    u32 slot_0c;
    u32 slot_10;
    u32 slot_14;
    u32 slot_18;
    u32 slot_1c;
    u32 slot_20;
    u32 slot_24;
    u32 slot_28;
    u32 slot_2c;
};

// Any object whose first word is its vtable.
struct Ta80VObj {
    Ta80Vtbl* vt;          // 0x00
};

// YS::OBJ family view (several subclasses; each function uses only some fields).
struct Ta80YsObj {
    u32 vtbl;              // 0x000
    u8 pad_0x4[0x104];
    u32 flags_108;         // 0x108
    u32 flags_10c;         // 0x10c
    u8 pad_0x110[0x478];
    u32 flags_588;         // 0x588
    u32 flags_58c;         // 0x58c
    u8 pad_0x590[0x428];
    u32 voice;         // 0x9b8 passed to YS__VOICE__stop
    u8 pad_0x9bc[0x38];
    u32 field_9f4;         // 0x9f4
    u32 field_9f8;         // 0x9f8
    u8 pad_0x9fc[0xa8];
    u32 cmd_aa4;           // 0xaa4 command id passed to YS::PLAYER_COMMAND::open
    u32 field_aa8;         // 0xaa8
    u32 field_aac;         // 0xaac
    u32 cmd_mask;          // 0xab0 bit n set: command n is available
    u8 pad_0xab4[0x30];
    u32 field_ae4;         // 0xae4
    u8 pad_0xae8[4];
    u32 field_aec;         // 0xaec
    u8 pad_0xaf0[0x24];
    u32 field_b14;         // 0xb14
    u8 field_b18;          // 0xb18
    u8 pad_0xb19[3];
    u32 field_b1c;         // 0xb1c
    u8 pad_0xb20[0x20];
    u32 field_b40;         // 0xb40 points at a Ta80B40
};

// Object at Ta80YsObj::field_b40.
struct Ta80B40 {
    u8 pad_0x0[0x2c];
    u32 flags;             // 0x2c bit 0 cleared when control comes back
};

// sa::READ_WK (event read work).
struct Ta80ReadWk {
    u8 pad_0x0[0x14];
    u32 pax_data;          // 0x14 passed to ryj::PAX::Setup
    u32 buffer;            // 0x18 event heap block
};

// Object of func_00239cf0: a table of 36-byte entries and an index into it.
struct Ta80Ent36 {
    u16 field_0;           // 0x00
    u16 field_2;           // 0x02
    u8 pad_0x4[0x20];
};
struct Ta80Obj239cf0 {
    u8 pad_0x0[0xb4];
    u32 table;             // 0xb4 Ta80Ent36[]
    u8 pad_0xb8[0x5c];
    u32 index;             // 0x114
};

// Memory card state at m_card_info: header, then 32-byte port entries.
struct Ta80MCardHdr {
    s8 port;               // 0x00
    s8 cur;                // 0x01 used when the caller passes a negative index
};
struct Ta80MCardEntry {
    u8 pad_0x0[8];
    u32 flags;             // 0x08
    u8 pad_0xc[0x14];
};

// mcard_local_save_list: 40-byte records from +8, current one at +4.
struct Ta80MCardSlots {
    u32 field_0;           // 0x00
    u32 cur;               // 0x04
};

// Save data block returned by func_001058e8.
struct Ta80SaveFlags {
    u32 field_0;           // 0x00
    u32 flags;             // 0x04 option bits
};
struct Ta80Save {
    u8 pad_0x0[0x2440];
    u32 munny;        // 0x2440 capped at 999999 by the caller
    u8 pad_0x2444[0x1d5c];
    Ta80SaveFlags opt;     // 0x41a0
};

// 6-byte records at D_00372650.
struct Ta80Ent6 {
    s16 field_0;           // 0x00
    s16 field_2;           // 0x02
    s16 field_4;           // 0x04
};

// 16-byte records at cmdata_entries.
struct Ta80Ent16 {
    u32 field_0;           // 0x00
    u32 flags;             // 0x04
    u32 field_8;           // 0x08
    u32 field_c;           // 0x0c
};

// Object returned by func_00103eb0.
struct Ta80Sys {
    u32 field_0;           // 0x00
    u32 task_mgr;          // 0x04 TASK_MANAGER passed to create_thread
};

// Object returned by func_00167f18.
struct Ta80Obj167f18 {
    u32 field_0;           // 0x00
    u32 field_4;           // 0x04
    u64 field_8;           // 0x08
};

// Tz::Select buffers.
struct Ta80Select {
    u8 pad_0x0[0x28];
    u32 buf_28;            // 0x28 n * 4 bytes
    u32 buf_2c;            // 0x2c n * 8 bytes
    u32 buf_30;            // 0x30 n * 8 bytes
};

// Object of func_0028af90.
struct Ta80Obj28af90 {
    u8 pad_0x0[4];
    u16 field_4;           // 0x04 default for field_16
    u8 pad_0x6[0x10];
    u16 field_16;          // 0x16
};

// Object of func_0028e710 / func_0028eab8.
struct Ta80Obj28e {
    u8 pad_0x0[0x24];
    u32 field_24;          // 0x24
    u32 field_28;          // 0x28
    u8 pad_0x2c[4];
    u32 field_30;          // 0x30
};

// Tz::MenuFile.
struct Ta80MenuFile {
    u8 pad_0x0[0x10];
    u8 built;              // 0x10 set after buildData
};

// Object with a 16-bit bit index at +4 (func_002943b0).
struct Ta80BitIdx {
    u8 pad_0x0[4];
    u16 bit;               // 0x04
};

// Jm dictionary records.
struct Ta80JmEnt {
    u8 pad_0x0[8];
    u16 id;                // 0x08
};
struct Ta80JmInfo3 {
    s8 field_0;            // 0x00
    s8 field_1;            // 0x01
};

// Object of func_002bee58: the object at +0x24 is released through its vtable.
struct Ta80Obj2bee58 {
    u8 pad_0x0[0x24];
    Ta80VObj* child;       // 0x24
};

// Object of func_002ed508.
struct Ta80Obj2ed508 {
    u8 pad_0x0[0x50];
    u32 field_50;          // 0x50
    u8 pad_0x54[0x24];
    u32 field_78;          // 0x78
};

// Object of func_002f0798 (first word points here).
struct Ta80Obj2f0798 {
    u32 field_0;           // 0x00
    u32 field_4;           // 0x04 passed to func_0010c7e8
};

// 16-byte packet tag written by func_00133938 / func_00133980 / func_001339d0.
struct Ta80PktTag {
    u16 field_0;           // 0x00
    u8 field_2;            // 0x02
    u8 field_3;            // 0x03
    u32 field_4;           // 0x04
    u32 field_8;           // 0x08
    u32 field_c;           // 0x0c
};

// Object of func_001387f8.
struct Ta80Obj1387f8 {
    u8 pad_0x0[0x188];
    u32 field_188;         // 0x188 set to -1
};

// dk::GAUGE_FRIEND view used by func_00155410.
struct Ta80GaugeFriend {
    u8 pad_0x0[0x18];
    u32 field_18;          // 0x18
    u8 pad_0x1c[8];
    u32 field_24;          // 0x24
    u32 field_28;          // 0x28
    u8 pad_0x2c[8];
    u32 field_34;          // 0x34 points at a Ta80Gf34
};
struct Ta80Gf34 {
    u8 pad_0x0[0x48c];
    u32 field_48c;         // 0x48c
};

// Object of func_001a1c70.
struct Ta80Obj1a1c70 {
    u8 pad_0x0[0x1b0];
    u8 field_1b0;          // 0x1b0
    u8 field_1b1;          // 0x1b1
    u8 field_1b2;          // 0x1b2
    u8 pad_0x1b3;
    u32 field_1b4;         // 0x1b4
    u32 field_1b8;         // 0x1b8
};

// Record returned by YS::TREASURE::GetInfo.
struct Ta80TreasureInfo {
    u32 field_0;           // 0x00
    u32 field_4;           // 0x04
    u32 field_8;           // 0x08
};

// Object of func_001aa6f0.
struct Ta80Obj1aa6f0 {
    u8 pad_0x0[0x3f];
    u8 alpha;              // 0x3f scales the alpha byte of a colour (128 = 1.0)
};

// YS::WINDOW_BASE view used by func_001ad3e0.
struct Ta80WinBase {
    u32 vtbl;              // 0x00
    u32 x;                 // 0x04
    u32 y;                 // 0x08
    u8 pad_0xc[0x50];
    u32 w;                 // 0x5c
    u32 h;                 // 0x60
};

// Object of func_001c6c60.
struct Ta80Obj1c6c60 {
    u8 pad_0x0[0x15];
    u8 field_15;           // 0x15
    u8 pad_0x16[0x3e];
    u32 field_54;          // 0x54
};

// Object of func_001d4528.
struct Ta80Obj1d4528 {
    u8 pad_0x0[0x2a];
    u16 item;              // 0x2a passed to YS::ITEM::GetNum
};

// Object of func_001d4dc0.
struct Ta80Obj1d4dc0 {
    u32 vtbl;              // 0x00
    u8 pad_0x4[0x14];
    u32 field_18;          // 0x18
    u8 pad_0x1c[0x10];
    u32 field_2c;          // 0x2c
    u8 pad_0x30[0x208];
    u32 field_238;         // 0x238
    u32 field_23c;         // 0x23c
    u32 field_240;         // 0x240
};

// Entry returned by bar_find_nth.
struct Ta80BarEnt {
    u8 pad_0x0[8];
    u32 field_8;           // 0x08
};

// Object of func_0010ef28: three most recent values, newest first.
struct Ta80Obj10ef28 {
    u8 pad_0x0[0xc54];
    u32 hist[3];           // 0xc54 newest first
};

#define TA80_CHECK(T, f, o) typedef char ta80_check_##T##_##f[(offsetof(T, f) == (o)) ? 1 : -1]
TA80_CHECK(Ta80Vtbl, slot_1c, 0x1c);
TA80_CHECK(Ta80Vtbl, slot_2c, 0x2c);
TA80_CHECK(Ta80YsObj, flags_108, 0x108);
TA80_CHECK(Ta80YsObj, flags_10c, 0x10c);
TA80_CHECK(Ta80YsObj, flags_588, 0x588);
TA80_CHECK(Ta80YsObj, flags_58c, 0x58c);
TA80_CHECK(Ta80YsObj, voice, 0x9b8);
TA80_CHECK(Ta80YsObj, field_9f4, 0x9f4);
TA80_CHECK(Ta80YsObj, field_9f8, 0x9f8);
TA80_CHECK(Ta80YsObj, cmd_aa4, 0xaa4);
TA80_CHECK(Ta80YsObj, cmd_mask, 0xab0);
TA80_CHECK(Ta80YsObj, field_ae4, 0xae4);
TA80_CHECK(Ta80YsObj, field_aec, 0xaec);
TA80_CHECK(Ta80YsObj, field_b14, 0xb14);
TA80_CHECK(Ta80YsObj, field_b18, 0xb18);
TA80_CHECK(Ta80YsObj, field_b1c, 0xb1c);
TA80_CHECK(Ta80YsObj, field_b40, 0xb40);
TA80_CHECK(Ta80B40, flags, 0x2c);
TA80_CHECK(Ta80ReadWk, pax_data, 0x14);
TA80_CHECK(Ta80ReadWk, buffer, 0x18);
TA80_CHECK(Ta80Obj239cf0, table, 0xb4);
TA80_CHECK(Ta80Obj239cf0, index, 0x114);
TA80_CHECK(Ta80MCardEntry, flags, 0x8);
TA80_CHECK(Ta80Save, munny, 0x2440);
TA80_CHECK(Ta80Save, opt, 0x41a0);
TA80_CHECK(Ta80Obj167f18, field_8, 0x8);
TA80_CHECK(Ta80Select, buf_30, 0x30);
TA80_CHECK(Ta80Obj28af90, field_16, 0x16);
TA80_CHECK(Ta80Obj28e, field_30, 0x30);
TA80_CHECK(Ta80Obj2bee58, child, 0x24);
TA80_CHECK(Ta80Obj2ed508, field_78, 0x78);
TA80_CHECK(Ta80Obj1387f8, field_188, 0x188);
TA80_CHECK(Ta80GaugeFriend, field_34, 0x34);
TA80_CHECK(Ta80Gf34, field_48c, 0x48c);
TA80_CHECK(Ta80Obj1a1c70, field_1b8, 0x1b8);
TA80_CHECK(Ta80Obj1aa6f0, alpha, 0x3f);
TA80_CHECK(Ta80WinBase, h, 0x60);
TA80_CHECK(Ta80Obj1c6c60, field_54, 0x54);
TA80_CHECK(Ta80Obj1d4528, item, 0x2a);
TA80_CHECK(Ta80Obj10ef28, hist, 0xc54);
TA80_CHECK(Ta80Obj1d4dc0, field_240, 0x240);
typedef char ta80_check_ent36[(sizeof(Ta80Ent36) == 36) ? 1 : -1];
typedef char ta80_check_mcard[(sizeof(Ta80MCardEntry) == 32) ? 1 : -1];
typedef char ta80_check_ent6[(sizeof(Ta80Ent6) == 6) ? 1 : -1];

#endif
