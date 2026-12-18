/*
 * System overview: helpers of the save/load menu (Tz::CmSLBase) and the synthesis recipe data
 *   (Tz::SyntheData).
 * What it does in the game: the save/load menu creates its lead (header) part, checks the save data
 *   read, makes sure its menu data block is loaded and clears its list items; the synthesis code
 *   loads the Moogle shop recipe data file.
 * Main functions: CmSLBase_SetLeadData, Tz::CmSLBase::DeleteSelectorItem, DrawListMess,
 *   SyntheData_LeadData, Tz::SyntheData::GetMixDataFname, hash_with_seed_choice.
 * Globals: cm_sl_list_sel, cm_sl_confirm_sel, cm_sl_list_item_sprites, lead_data_layfile,
 *   synthe_data_mix_data_fname.
 */
// Linked unit (see linked_units.tsv); one namespace per old matched source.
#include "../common/types.h"
#include "tiny_auto80_solver_structs.hpp"
#include <stdarg.h>

// 002b60e8 (was src/anon/tiny_auto80_solver.cpp)
namespace n002b60e8 {
extern u32 D_0035f660 asm("D_0035f660");
struct Slot8V { u32 f_0; u32 f_4; };
// Stores two words into the 8-byte slot (row, column) of the synthesis data table.
/*TARGET 002b60e8*/
void slot8_store_pair(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z16slot8_store_pairjjjjjjjj");
void slot8_store_pair(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {  // slot8_store_pair
    u32 off = ((a0 << 2) + a0 + a1) << 3;
    u32 base = *(u32*)&D_0035f660;
    *(u32*)(off + base) = a2;
    u32 base2 = *(u32*)&D_0035f660;
    ((Slot8V*)(off + base2))->f_4 = a3;
}
}  // namespace n002b60e8

// 002b6118 (was src/anon/tiny_auto80_solver.cpp)
namespace n002b6118 {
extern u8 D_00374d30 asm("D_00374d30");
// Returns table entry `a0` (12 bytes each).
/*TARGET 002b6118*/
u32 entry_ptr_12(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z12entry_ptr_12jjjjjjjj");
u32 entry_ptr_12(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {  // entry_ptr_12
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r14 = (u32)((s32)0u + (12));
    r4 = (u32)(r4 * r14);
    r15 = (u32)&D_00374d30;
    r4 = (u32)(r4 + r15);
    r2 = r4;
    return r2;
}
}  // namespace n002b6118

// 002b6138 (was src/anon/batch_w79.cpp)
namespace n002b6138 {
struct Ent8 { u32 id; u32 v; };
struct Rec40 { struct Ent8 e[5]; };
extern s32 cm_sl_list_item_sprites[] asm("cm_sl_list_item_sprites");
extern struct Rec40* D_0035f660 asm("D_0035f660");
u32* entry_ptr_12(u32) asm("entry_ptr_12");
void YS__MESSAGEDRAW__MESSAGEDRAW(void*, s32, u32, s32, u32) asm("YS__MESSAGEDRAW__MESSAGEDRAW");
void YS__MESSAGEDRAW__draw(void*, s32, s32, s32) asm("YS__MESSAGEDRAW__draw");
/*TARGET 002b6138*/
// 0022c108: moved to src/sasa/event_countdown.cpp (linked unit)

void Tz__CmSLBase__DrawListMess(s32 x, s32 y, s32 a2, s32 a3, s32 key) asm("Tz__CmSLBase__DrawListMess");
// 0022c108: moved to src/sasa/event_countdown.cpp (linked unit)

void Tz__CmSLBase__DrawListMess(s32 x, s32 y, s32 a2, s32 a3, s32 key) {
    u8 buf[96];
    s32 i;
    s32 n = -1;
    struct Ent8* e;
    for (i = 0; i < 4; i++) {
        if (cm_sl_list_item_sprites[i] == key) {
            n = i;
            break;
        }
    }
    e = D_0035f660[n].e;
    for (i = 0; i < 5; i++, e++) {
        u32* s;
        if (e->v == 0) break;
        s = entry_ptr_12(e->id);
        YS__MESSAGEDRAW__MESSAGEDRAW(buf, 1, e->v, 14, s[2]);
        YS__MESSAGEDRAW__draw(buf, s[0] + x, s[1] + y, a3);
    }
}
}  // namespace n002b6138

// 002b6238 (gap function, never written before)
namespace n002b6238 {
s32 entry16_get_flag_bit(s32) asm("entry16_get_flag_bit");
s32 entry16_get_bit1(s32) asm("entry16_get_bit1");
s32 func_00253918(void) asm("_ZN2Tz6CMData10isBackReadEv");
s32 Tz__CMData__BackRead(s32, s32) asm("Tz__CMData__BackRead");
// Save menu: returns whether the save data read check passes.
s32 func_002b6238(void) asm("func_002b6238");
s32 func_002b6238(void)
{
    s32 r;
    if (entry16_get_flag_bit(1)) r = 1;
    else if (entry16_get_bit1(1)) r = 1;
    else if (func_00253918()) r = 0;
    else r = Tz__CMData__BackRead(1, 0) == 0;
    return r;
}
}  // namespace n002b6238

// 002b6298 (was src/anon/batch_w231.cpp)
namespace n002b6298 {
// 0x001e23b0: definition moved into src/anon/unit_001e0cb8.cpp

s32 entry16_get_flag_bit(s32) asm("entry16_get_flag_bit");
// entry16_get_flag_bit
s32 entry16_get_bit1(s32) asm("entry16_get_bit1");
// entry16_get_bit1
s32 func_00253918(void) asm("func_00253918");
s32 Tz__CMData__BackRead(s32, s32) asm("Tz__CMData__BackRead");
void func_00102448(u32, s32) asm("func_00102448");
// Makes sure menu data block 1 is loaded: starts the background read if needed and waits
// until it is done. Returns 1.
/*TARGET 002b6298*/
s32 menu_data_block1_ensure_loaded(u32 a) asm("menu_data_block1_ensure_loaded");
s32 menu_data_block1_ensure_loaded(u32 a) {
    if (entry16_get_flag_bit(1)) return 1;
    if (!entry16_get_bit1(1)) {  // entry16_get_bit1
        for (;;) {
            if (!func_00253918() && !Tz__CMData__BackRead(1, 0)) break;
            func_00102448(a, 0);
        }
    }
    for (;;) {
        if (entry16_get_flag_bit(1)) break;
        func_00102448(a, 0);
    }
    return 1;
}
}  // namespace n002b6298

// 002b6338 (was src/anon/batch_w36.cpp)
namespace n002b6338 {
u32 YS__MESSAGE__Get(u32) asm("YS__MESSAGE__Get");
void message_format(u32, u32, u32, u32) asm("message_format");
/*TARGET 002b6338*/
// 0x002b1660: definition moved into src/anon/unit_002b0950.cpp

void hash_with_seed_choice(u32 a, u32 b, u32 c, u32 d) asm("hash_with_seed_choice");
// 0x002b1660: definition moved into src/anon/unit_002b0950.cpp

void hash_with_seed_choice(u32 a, u32 b, u32 c, u32 d) {  // hash_with_seed_choice
    u32 id = !d ? 0xb7d4 : 0xb7d5;
    u32 x = YS__MESSAGE__Get(c);
    message_format(x, a, b, YS__MESSAGE__Get(id));
}
}  // namespace n002b6338

// 002b63a8 (was src/tozawa/cmenu_slbase.cpp)
namespace n002b63a8 {
u32 func_00103570(...) asm("func_00103570");
void* func_001063c0(u32, u32) asm("func_001063c0");
void func_0028b788(void*) asm("func_0028b788");
u32 func_002537c8(u32) asm("func_002537c8");
void func_0023fa08(void*, u32) asm("func_0023fa08");
void func_0028b8e0(void*, u32) asm("func_0028b8e0");
extern void* D_0035f674 asm("D_0035f674");
extern u8 lead_data_layfile asm("lead_data_layfile");
// Save/load menu: creates the lead (header) data part and reads its layout.
/*TARGET 002b63a8*/
void CmSLBase_SetLeadData() asm("_ZN2Tz8CmSLBase11SetLeadDataEv");
void CmSLBase_SetLeadData() {
    u32 v0 = func_00103570();
    void* s0 = func_001063c0(36, v0);
    func_0028b788(s0);
    D_0035f674 = s0;

    u32 s0i = func_002537c8(1);
    func_0023fa08(&lead_data_layfile, s0i);
    func_0028b8e0(D_0035f674, s0i);
}
}  // namespace n002b63a8

// 002b6418 (was src/anon/batch_w66.cpp)
namespace n002b6418 {
// 0022cae8: moved to src/sasa/event_layout.cpp (linked unit)
// ---- 00249098 / 002b6418
s32 func_002892f8(u32) asm("func_002892f8");
s32 func_0028acc8(u32) asm("func_0028acc8");
void select_clear_items(u32) asm("select_clear_items");
// 0x00249098: definition moved into src/anon/unit_00247ff0.cpp
extern u32 cm_sl_list_sel asm("cm_sl_list_sel");
extern u32 cm_sl_confirm_sel asm("cm_sl_confirm_sel");
// Camp list screen: clears the items of its list and confirm selections when they are
// not active.
/*TARGET 002b6418*/
void Tz__CmSLBase__DeleteSelectorItem(void) asm("Tz__CmSLBase__DeleteSelectorItem");
void Tz__CmSLBase__DeleteSelectorItem(void) {
    if (cm_sl_list_sel) {
        s32 s = func_002892f8(cm_sl_list_sel);
        if (!func_0028acc8(cm_sl_list_sel) && s) select_clear_items(cm_sl_list_sel);
    }
    if (cm_sl_confirm_sel) {
        s32 s = func_002892f8(cm_sl_confirm_sel);
        if (!func_0028acc8(cm_sl_confirm_sel) && s) select_clear_items(cm_sl_confirm_sel);
    }
}
}  // namespace n002b6418

// 002b64c8 (was src/tozawa/synthe_data.cpp)
namespace n002b64c8 {
/*TARGET 002b64c8*/
u32 SyntheData_GetMixDataFname() asm("_ZN2Tz10SyntheData15GetMixDataFnameEv");
extern u32 synthe_data_mix_data_fname asm("synthe_data_mix_data_fname");
u32 SyntheData_GetMixDataFname() {
    return synthe_data_mix_data_fname;
}
}  // namespace n002b64c8

// 002b64d8 (was src/tozawa/synthe_data.cpp)
namespace n002b64d8 {
void func_00290940(void*) asm("func_00290940");
void func_00253b30(u32, u32) asm("func_00253b30");
void Tz__MenuFile__alloc(u32, u32, u32) asm("Tz__MenuFile__alloc");
extern void* D_0035f6dc asm("D_0035f6dc");
extern u8* synthe_data_mix_data_fname asm("synthe_data_mix_data_fname");
// Loads the synthesis (moogle shop) recipe data file into the menu data buffer.
/*TARGET 002b64d8*/
void SyntheData_LeadData(void* a0) asm("_ZN2Tz10SyntheData8LeadDataEPNS_8MenuFileE");
void SyntheData_LeadData(void* a0) {
    u8 buf[256];

    void* s0 = a0;
    if (s0 == 0) {
        s0 = D_0035f6dc;
    }

    func_00290940(s0);
    func_00253b30((u32)buf, (u32)synthe_data_mix_data_fname);
    Tz__MenuFile__alloc((u32)s0, (u32)buf, 45);
}
}  // namespace n002b64d8

// 002b6530 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n002b6530 {
u32 func_00290a60(u32, u32, u32, u32) asm("_Z13func_00290a60jjjj");
/*TARGET 002b6530*/
// 0x00150bc0: definition moved into src/anon/unit_0014ecb8.cpp

// 00158250: moved to src/anon/unit_00158050.cpp
u32 func_002b6530(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002b6530jjjj");
// 0x00150bc0: definition moved into src/anon/unit_0014ecb8.cpp

// 00158250: moved to src/anon/unit_00158050.cpp
extern u32 D_0035f6dc asm("D_0035f6dc");
u32 func_002b6530(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3;
    if (r4 == 0u) {
        r4 = D_0035f6dc;
    }
    return func_00290a60(r4, r5, r6, r7);
}
}  // namespace n002b6530

