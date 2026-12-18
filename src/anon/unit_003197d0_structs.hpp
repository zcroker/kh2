/*
 * System overview (header): Layouts of the dk widget objects torn down by the linkonce destructors
 *   in unit_003197d0.cpp. Names are by offset only; the vtable words are written as u32 like the
 *   original code.
 * Used by: src/anon/unit_003197d0.cpp.
 * Types: DkObj412, DkObj848, DkObj592, DkObj336, DkWidgetHead, DkInformation, DkWidget3b8,
 *   DkWidget4f0, Clear319930, Clear3199d0, Flags10c, DkObj448 and 9 more.
 */
// Layouts of the dk widget objects torn down by the linkonce destructors in unit_003197d0.cpp.
// Names are by offset only; the vtable words are written as u32 like the original code.
#ifndef UNIT_003197D0_STRUCTS_HPP
#define UNIT_003197D0_STRUCTS_HPP
#include "../common/types.h"
#include "../common/bar_entry.h"
#include <stddef.h>
#include "../harata/libdk/sprite_obj.h"
#include "../harata/libdk/command_draw_obj.h"
#include "../harata/libdk/lockon_obj.h"

#define U3197D0_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
#define U3197D0_SIZE(T, n) typedef char check_size_##T[(sizeof(T) == (n)) ? 1 : -1]

// 412 bytes: 00347f98 base (sub-object at +12) -> 00347e60 (sub-object at +24) -> vt 0034a958.
struct DkObj412 {
    u32 vt;  // vtable word (0034a958 once fully built)
    u8 pad_4[8];
    u8 sub_c[12];  // sub-object torn down by the 00347f98 base destructor
    u8 sub_18[388];  // sub-object torn down by the 00347e60 destructor
};
U3197D0_CHECK(DkObj412, sub_c, 0xc);
U3197D0_CHECK(DkObj412, sub_18, 0x18);
U3197D0_SIZE(DkObj412, 412);

// 848 bytes: 00347f98 base (+12) -> 00347e60 (+24) -> 0034a800 (+416).
struct DkObj848 {
    u32 vt;  // vtable word (0034a800 class at the top of the chain)
    u8 pad_4[8];
    u8 sub_c[12];  // sub-object torn down by the 00347f98 base destructor
    u8 sub_18[392];  // sub-object torn down by the 00347e60 destructor
    u8 sub_1a0[432];  // sub-object torn down by the 0034a800 destructor
};
U3197D0_CHECK(DkObj848, sub_c, 0xc);
U3197D0_CHECK(DkObj848, sub_18, 0x18);
U3197D0_CHECK(DkObj848, sub_1a0, 0x1a0);
U3197D0_SIZE(DkObj848, 848);

// 592 bytes: 00347f98 base (+12) -> vt 00348658, sub-objects at +32 and +320.
struct DkObj592 {
    u32 vt;  // vtable word (00348658 once fully built)
    u8 pad_4[8];
    u8 sub_c[20];  // base part's sub-object (00347f98 base)
    u8 sub_20[288];  // first embedded sub-object, destroyed by the 00348658 destructor
    u8 sub_140[272];  // second embedded sub-object, destroyed by the 00348658 destructor
};
U3197D0_CHECK(DkObj592, sub_20, 0x20);
U3197D0_CHECK(DkObj592, sub_140, 0x140);
U3197D0_SIZE(DkObj592, 592);

// 336 bytes: vt 00348678, word at +12, sub-object at +32 (dk__Ft4__Ft4_2).
struct DkObj336 {
    u32 vt;  // vtable word (00348678)
    u8 pad_4[8];
    u32 field_c;
    u8 pad_10[16];
    u8 sub_20[304];  // embedded dk__Ft4__Ft4_2 object
};
U3197D0_CHECK(DkObj336, field_c, 0xc);
U3197D0_CHECK(DkObj336, sub_20, 0x20);
U3197D0_SIZE(DkObj336, 336);

// Common head of the dk widgets (INFORMATION, GAUGE_PARTY, ...): vt, word at +12, member at +64.
struct DkWidgetHead {
    u32 vt;  // vtable word of the widget class (INFORMATION, GAUGE_PARTY, ...)
    u8 pad_4[8];
    u32 field_c;
    u8 pad_10[48];
    DkObj848 m40;
    u8 pad_390[4];
};
U3197D0_CHECK(DkWidgetHead, field_c, 0xc);
U3197D0_CHECK(DkWidgetHead, m40, 0x40);
U3197D0_SIZE(DkWidgetHead, 916);

// dk INFORMATION object torn down by obj_3d00_ctor (0x0031b130).
struct DkInformation {
    DkWidgetHead head;
    DkSprite m394;
    DkSprite m52c;
    DkSprite a6c4[2];
    DkSprite a9f4[2];
    DkSprite ad24[2];
    DkSprite b054[2];
    u8 pad_1384[12];
    DkObj848 a1390[2];
    DkObj412 a1a30[15];
    u8 pad_3254[12];
    DkObj336 m3260;
    DkObj592 a33b0[4];
};
U3197D0_CHECK(DkInformation, m394, 916);
U3197D0_CHECK(DkInformation, m52c, 1324);
U3197D0_CHECK(DkInformation, a6c4, 1732);
U3197D0_CHECK(DkInformation, a9f4, 2548);
U3197D0_CHECK(DkInformation, ad24, 3364);
U3197D0_CHECK(DkInformation, b054, 4180);
U3197D0_CHECK(DkInformation, a1390, 5008);
U3197D0_CHECK(DkInformation, a1a30, 6704);
U3197D0_CHECK(DkInformation, m3260, 12896);
U3197D0_CHECK(DkInformation, a33b0, 13232);

// Object torn down by dk__GAUGE_FRIEND__ctor.
struct DkWidget3b8 {
    DkWidgetHead head;
    DkObj412 a394[4];
    u8 pad_a04[12];
    DkObj592 aa10[5];
};
U3197D0_CHECK(DkWidget3b8, a394, 916);
U3197D0_CHECK(DkWidget3b8, aa10, 2576);

// Object built by dk__GAUGE_ENEMY__ctor: 6 objects at +48, then 16 rows of 2 at +2496.
struct DkWidget4f0 {
    u32 vt;  // vtable word (dk::GAUGE_ENEMY)
    u8 pad_4[8];
    u32 field_c;
    u8 pad_10[32];
    DkSprite a30[6];
    DkSprite a9c0[16][2];
};
U3197D0_CHECK(DkWidget4f0, field_c, 0xc);
U3197D0_CHECK(DkWidget4f0, a30, 48);
U3197D0_CHECK(DkWidget4f0, a9c0, 2496);

#endif

// Object cleared by clear_20words_blocks (word arrays cleared in loops, then two words).
struct Clear319930 {
    u32 a0[20];
    u32 a50[3];
    u32 a5c[18];
    u32 aa4[9];
    u32 field_c8;
    u32 field_cc;
};
U3197D0_CHECK(Clear319930, field_c8, 0xc8);

// Object cleared by clear_fields_and_blocks.
struct Clear3199d0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 a10[3];
    u32 a1c[3];
    u32 a28[3];
    u32 field_34;
    u32 field_38;
    u8 pad_3c[0x241 - 0x3c];
    u8 field_241;
};
U3197D0_CHECK(Clear3199d0, field_34, 0x34);
U3197D0_CHECK(Clear3199d0, field_241, 0x241);

// Object whose flag word at 0x10c is set (|= 0x300) by func_00319f50 and cleared (bit 0x100) by obj_show_clear_flag100.
struct Flags10c {
    u8 pad_0[0x10c];
    u32 flags_10c;  // display flags: func_00319f50 sets 0x300, obj_show_clear_flag100 clears bit 0x100
};
U3197D0_CHECK(Flags10c, flags_10c, 0x10c);

// 448-byte member: vt, sub-object at +32 (func_002361d0 tears it down).
struct DkObj448 {
    void* vt;  // vtable pointer
    u8 pad_4[28];
    u8 sub_20[416];  // sub-object torn down by func_002361d0
};
U3197D0_CHECK(DkObj448, sub_20, 0x20);
U3197D0_SIZE(DkObj448, 448);

// dk::TREASURE_BOX_INFO / dk::TREASURE_EVENT_INFO as their destructors see them.
struct DkTreasureInfo {
    void* vt;  // vtable pointer (TREASURE_BOX_INFO or TREASURE_EVENT_INFO)
    u8 pad_4[20];
    u8 sub_18[424];  // base sub-object torn down by the destructor
    DkObj448 m1c0;
    void* vt_380;           // 0x380 vtable of the member at 0x380
    u8 pad_384[20];
    u8 sub_398[4];          // 0x398 sub-object of that member (size not known)
};
U3197D0_CHECK(DkTreasureInfo, sub_18, 0x18);
U3197D0_CHECK(DkTreasureInfo, m1c0, 448);
U3197D0_CHECK(DkTreasureInfo, vt_380, 896);
U3197D0_CHECK(DkTreasureInfo, sub_398, 920);

// The object dk_obj2d_heap points at: word 0x14 is the allocator that frees deleted dk objects
// (its vtable slot +4 is called with the object).
struct DkAllocHolder {
    u8 pad_0[20];
    u8* allocator;  // allocator object that frees deleted dk objects (vtable slot +4 = free)
};
U3197D0_CHECK(DkAllocHolder, allocator, 0x14);

// Any object seen only through its vtable word.
struct DkVtObj {
    u32 vt;  // vtable word, the only field the code reads
};

// dk::COMMAND_DRAW: vt, member at 0x104 (vt, sub-object at +24).

// Objects whose destructors reset vtables at 0, 0x20 and 0x140 (same shape as DkObj592).
struct DkVt592 {
    u8* vt;  // vtable pointer of the object, reset by the destructor
    u8 pad_4[28];
    u8* vt_20;  // vtable pointer of the member at 0x20
    u8 pad_24[0x140 - 0x24];
    u8* vt_140;  // vtable pointer of the member at 0x140
};
U3197D0_CHECK(DkVt592, vt_20, 0x20);
U3197D0_CHECK(DkVt592, vt_140, 0x140);

// dk::LockOn: vt, sub-object at +24, member at 0x1c0 (vt, sub-object at +24).

// dk::COMMAND_ONE: vt, sub-objects at +24 and +436.

// Object that holds another object at +4 and forwards calls to that object's vtable.
struct DkFwdObj {
    u32 vt;  // vtable word of the forwarding object
    u32 inner_4;  // pointer to the wrapped object whose vtable receives the forwarded calls
};

// The first four vtable slots (function addresses).
struct DkVtSlots {
    u32 slot_0;  // vtable slot 0 (function address)
    u32 slot_4;  // vtable slot 1 (function address)
    u32 slot_8;  // vtable slot 2 (function address)
    u32 slot_c;  // vtable slot 3 (function address)
};

// Two words cleared by zero_two_words.
struct DkWordPair {
    u32 field_0;
    u32 field_4;
};

// Word at 0x10 cleared by func_00319d60.
struct DkWord10 {
    u8 pad_0[16];
    u32 field_10;
};
U3197D0_CHECK(DkWord10, field_10, 0x10);

// Object destroyed by big_obj_dtor: the member at 0x9bc has its own vtable (YS::VOICE base).
struct YsVoiceOwner {
    u32 vt;  // vtable word of the owner object
    u8 pad_4[0x9bc - 4];
    u32 vt_9bc;  // vtable word of the embedded YS::VOICE-based member
};
U3197D0_CHECK(YsVoiceOwner, vt_9bc, 0x9bc);
