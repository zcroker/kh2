/*
 * System overview: the camp menu's Abilities page and the Config page logic.
 * What it does in the game: lists each party member's abilities, probably turns them on and off,
 * shows a gauge (probably AP) and the "new" marks, and updates help text; the Config part reads
 * and writes the game settings.
 * Main classes: Tz::CmAbility (UpdateIndiAbilityList, Cur2AbiltyType, CreateGauge/UpdateGauge,
 * UpdateNew, GetTopSelMessage, UpdateHelpMess, DrawUpdate, FadeOutAbilityList/LeaveAbilityList);
 * Tz::CmConfig (Setup/Ctrl/Exit/GetConfig/SetConfig).
 * Connections: Tz::CmAbility::Init/SetupFromEquip are in unit_002748a0.cpp; the config screens
 * are in unit_00242478.cpp.
 */
// Linked unit 0x0027a6d8-0x0027ccf8 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../tozawa/cmenu_ability.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../tozawa/cmenu_tutorial.hpp"
#include "../tozawa/cmenu_selector.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../harata/libdk/obj2d.hpp"
#include "../tozawa/cmenu_config.hpp"
#include "../tozawa/menu_sound.hpp"
#include "./unit_0027a6d8_structs.hpp"
#include "../tozawa/simple_stat.hpp"

// Globals reached by address (symbols for the shiftable build).
extern u32 SR_0035f234 asm("cm_config_work");

// 0027a6d8 (was src/anon/batch_w3705.cpp)
namespace n0027a6d8 {
/* Table entry whose byte at +3 is read as a one-byte struct: the value stays in QImode, so the
 * 0xff test keeps its andi and the s8 conversions keep their sll/sra like the original. */
struct Ent27a6d8Byte { u8 v; };
struct Ent27a6d8 { u8 pad[3]; Ent27a6d8Byte v; u8 pad2[4]; };
struct Tbl27a6d8 { u8 pad[16]; Ent27a6d8 e[1]; };
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern Tbl27a6d8* cm_ability_work asm("cm_ability_work");
s32 func_002570a0(s32) asm("func_002570a0");
void cmability_split_type_index(s32, s32*, s32*) asm("cmability_split_type_index");
s32 func_0028b040(s32) asm("func_0028b040");
s32 Tz__CmNewFlg__isAbilityNewMember(s32, s32) asm("Tz__CmNewFlg__isAbilityNewMember");
s32 cmability_nth_type_bit(s32) asm("cmability_nth_type_bit");
s32 Tz__CmNewFlg__isAbilityNewForm(s32, s8) asm("Tz__CmNewFlg__isAbilityNewForm");
void Tz__CmNewFlg__SetAbilityFlgMember(s32, s8) asm("Tz__CmNewFlg__SetAbilityFlgMember");
void Tz__CmNewFlg__SetAbilityFlgForm(s32, s8) asm("Tz__CmNewFlg__SetAbilityFlgForm");
// Camp menu abilities: clears the "new" mark of the selected ability (for the member or
// for the selected Drive form).
/*TARGET 0027a6d8*/
void Tz__CmAbility__UpdateNew(void) asm("Tz__CmAbility__UpdateNew");
void Tz__CmAbility__UpdateNew(void) {
    s32 mode;
    s32 h;
    cmability_split_type_index(func_002570a0(15), &mode, &h);
    s32 i = func_0028b040(camp_menu_list_sel);
    Ent27a6d8Byte c = cm_ability_work->e[i].v;
    s8 k;
    if (c.v == 0xff) return;
    if (mode == 0) {
        k = c.v & 0x7f;
        if (Tz__CmNewFlg__isAbilityNewMember(h, k)) Tz__CmNewFlg__SetAbilityFlgMember(h, k);
    } else {
        k = c.v & 0x7f;
        if ((s8)c.v & 0x80) {
            if (Tz__CmNewFlg__isAbilityNewForm(cmability_nth_type_bit(h), k)) Tz__CmNewFlg__SetAbilityFlgForm(cmability_nth_type_bit(h), k);
        } else {
            if (Tz__CmNewFlg__isAbilityNewMember(0, k)) Tz__CmNewFlg__SetAbilityFlgMember(0, k);
        }
    }
}
}  // namespace n0027a6d8

// 0027a7e0 (was src/anon/batch_w66.cpp)
namespace n0027a7e0 {
s32 func_0028acc8(u32) asm("func_0028acc8");
// 0x0026e140: definition moved into src/anon/unit_0026c450.cpp
// ---- 0027a7e0
u8* func_00257770(void) asm("func_00257770");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_0028dac8(u8*, s32) asm("func_0028dac8");
void cmability_fade_out_sub_win(void) asm("cmability_fade_out_sub_win");
s32 func_0028be58(u32) asm("func_0028be58");
void func_0028bdb8(u32) asm("func_0028bdb8");
s32 func_0028acb8(u32) asm("func_0028acb8");
void func_0028aa40(u32) asm("func_0028aa40");
extern u32 camp_menu_scroll_bar asm("camp_menu_scroll_bar");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
// Abilities menu: fades out its list, sub window and scroll bar.
/*TARGET 0027a7e0*/
void cmability_fade_out_list(u8 a) asm("cmability_fade_out_list");
void cmability_fade_out_list(u8 a) {
    u8* v = func_00257770();
    if (func_00287bc0() != 16) return;
    func_0028dac8(v, 232);
    if (a) cmability_fade_out_sub_win();
    if (func_0028be58(camp_menu_scroll_bar)) func_0028bdb8(camp_menu_scroll_bar);
    if (!func_0028acc8(camp_menu_list_sel)) return;
    if (func_0028acb8(camp_menu_list_sel)) return;
    func_0028aa40(camp_menu_list_sel);
}
}  // namespace n0027a7e0

// 0027a898 (was src/anon/auto80_199_queue.cpp)
namespace n0027a898 {
// Closes the ability list in the camp menu: removes the list objects, optionally the sub
// window, and hides the scroll bar and selection list if they are shown.
/*TARGET 0027a898*/
void cmability_leave_list(u32 a0) asm("_Z20cmability_leave_listj");
void cmability_leave_list(u32 a0) {
    u32 s0 = a0 & 0xff;
    cmtop_leave_list_objs();
    if (s0 != 0) {
        cmability_leave_list_sub_win();
    }
    if (func_0028be58(camp_menu_scroll_bar) != 0) {
        func_0028be18(camp_menu_scroll_bar);
    }
    if (func_0028acc8(camp_menu_list_sel) == 0) {
        return;
    }
    func_0028abe0(camp_menu_list_sel);
}
}  // namespace n0027a898

// 0027a908 (was src/anon/batch_w55.cpp)
namespace n0027a908 {
bool cmtop_any_sub_obj_exists(void) asm("cmtop_any_sub_obj_exists");
bool cmability_any_list_obj_exists(void) asm("cmability_any_list_obj_exists");
s32 func_0028be58(void*) asm("func_0028be58");
extern void* camp_menu_scroll_bar asm("camp_menu_scroll_bar");
extern u8* camp_menu_list_sel asm("camp_menu_list_sel");
s32 Select_isCreated(u8*) asm("_ZN2Tz6Select9isCreatedEz");
/*TARGET 0027a908*/
// 0x002638e0: definition moved into src/anon/unit_002632d0.cpp

bool cmability_any_open(u8 a) asm("cmability_any_open");
// 0x002638e0: definition moved into src/anon/unit_002632d0.cpp

bool cmability_any_open(u8 a) {
    bool r = cmtop_any_sub_obj_exists();
    if (r) return r;
    if (a) r = cmability_any_list_obj_exists();
    if (r) return r;
    if (camp_menu_scroll_bar) r = func_0028be58(camp_menu_scroll_bar) != 0;
    if (r) return r;
    if (camp_menu_list_sel) r = Select_isCreated(camp_menu_list_sel) != 0;
    return r;
}
}  // namespace n0027a908

// 0027a990 (was src/anon/auto80_199_queue.cpp)
namespace n0027a990 {
// Returns 1 if the ability menu list sprite is playing the animation for the current
// ability type (231 in mode 16), otherwise 0.
/*TARGET 0027a990*/
u32 cmability_sel_anim_matches() asm("_Z26cmability_sel_anim_matchesv");
u32 cmability_sel_anim_matches() {
    u32 sprite = func_00257770();
    s32 s1 = 231;

    u32 mode = func_00287bc0();
    if (mode != 16) {
        u32 i = Tz__CmAbility__Cur2AbiltyType();  // check_state16_then_loop
        s1 = cm_ability_type_table[i * 3 + 2];
    }

    if (dk_obj2d_is_registered(sprite) == 0) {
        return 0;
    }
    return (u32)((u32)((DkSprite*)sprite)->anim == (u32)s1);
}
}  // namespace n0027a990

// 0027aa10 (was src/anon/batch_w3687_g.c)
namespace n0027aa10 {
u8* Tz_CmTop_GetListBuffer(void) asm("_ZN2Tz5CmTop13GetListBufferEv");
s32 dk_obj2d_is_registered(u8*) asm("_Z22dk_obj2d_is_registeredjjjj");
s32 Tz_MenuBase_GetMode(void) asm("_ZN2Tz8MenuBase7GetModeEv");
s32 Tz__CmAbility__Cur2AbiltyType(void) asm("Tz__CmAbility__Cur2AbiltyType");
void Tz_Select_SetSequence(u8*, s32) asm("_ZN2Tz6Select11SetSequenceEz");
typedef struct SeqEntry3687 { s16 a, b, seq; } SeqEntry3687;
extern SeqEntry3687 cm_ability_type_table[] asm("cm_ability_type_table");
/*TARGET 0027aa10*/
void cmability_set_list_sequence(void) asm("cmability_set_list_sequence");
/* Refreshes the menu list buffer and starts its selection sequence (231 in mode 16, else
   from the table entry of the current item). Declaring the check as returning
   s32 (not void) puts the buffer copy into a0 before the copy into s0, as in the original. */
void cmability_set_list_sequence(void) {
    u8* p = Tz_CmTop_GetListBuffer();
    s32 n;
    dk_obj2d_is_registered(p);
    if (Tz_MenuBase_GetMode() == 16) n = 231;
    else n = cm_ability_type_table[Tz__CmAbility__Cur2AbiltyType()].seq;
    Tz_Select_SetSequence(p, n);
}
}  // namespace n0027aa10

// 0027aa78 (was src/tozawa/cmenu_ability.cpp)
namespace Tz { // method 0027aa78
struct SaveRamV { u8 p0[12]; u8 f_c; };
u32 getSaveRam() asm("_Z10getSaveRamv");
// Returns 1 when the current world is world 10 (Pride Lands).
/*TARGET 0027aa78*/
u32 CmAbility_isWorldLK() asm("_Z13func_0027aa78v");
u32 CmAbility_isWorldLK() {
    u32 saveRam = getSaveRam();
    saveRam = (u32)(((SaveRamV*)saveRam)->f_c);
    saveRam = (u32)(saveRam ^ 0x000au);
    saveRam = ((u32)saveRam < 0x00000001u);
    return saveRam;
}
}  // Tz

// 0027aaa0 (was src/anon/batch_w1948_nsa.cpp)
namespace n0027aaa0 {
u8* func_00257770(void) asm("func_00257770");
s32 func_0028b038(s32) asm("func_0028b038");
void Tz__ScrollBar__SetPos(s32, s32) asm("Tz__ScrollBar__SetPos");
s32 func_002570a0(s32) asm("func_002570a0");
s32 func_00257140(s32) asm("func_00257140");
void func_00138c10(void*, s32) asm("func_00138c10");
u8* cmability_get_item_entry(s32) asm("cmability_get_item_entry");
s32 YS__MESSAGE__Get(u16) asm("YS__MESSAGE__Get");
s32 YS__MESSAGE__Sprintf(void*, void*, s32) asm("YS__MESSAGE__Sprintf");
void cmability_split_type_index(s32, s32*, s32*) asm("cmability_split_type_index");
s32 Tz__CmAbility__Cur2AbiltyType(void) asm("Tz__CmAbility__Cur2AbiltyType");
s32 func_0027c3b8(s32) asm("func_0027c3b8");
struct S436 { u8 p[408]; s32 v; u8 q[24]; };
struct E27aaa0 { s8 a; s8 b; u8 pad[6]; };
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s32 camp_menu_scroll_bar asm("camp_menu_scroll_bar");
extern u8* cm_ability_work asm("cm_ability_work");
extern u8 str_d_cm_ability asm("str_d_cm_ability");
extern u16 D_00373e60[] asm("D_00373e60");
// Refreshes the list of one party member's abilities on the camp menu Abilities page:
// names, AP cost and on/off state, plus the scroll bar.
/*TARGET 0027aaa0*/
void Tz__CmAbility__UpdateIndiAbilityList(void) asm("Tz__CmAbility__UpdateIndiAbilityList");
void Tz__CmAbility__UpdateIndiAbilityList(void) {
    s32 a, b;
    u8* w = func_00257770();
    u8* o = w + 24304;
    Tz__ScrollBar__SetPos(camp_menu_scroll_bar, func_0028b038(camp_menu_list_sel));
    s32 k = func_002570a0(16);
    func_00138c10(o, func_00257140(0));
    ((DkSpriteMessage*)o)->text = YS__MESSAGE__Get(((CmItemEntry27*)cmability_get_item_entry(k))->msg_id);
    o = w + 2068;
    ((DkSpriteMessage*)o)->text = YS__MESSAGE__Sprintf(w + 0xb170, &str_d_cm_ability, ((Tz::CmAbilityData*)cm_ability_work)->entry[k].field_5);
    cmability_split_type_index(func_002570a0(15), &a, &b);
    s32 f = Tz__CmAbility__Cur2AbiltyType();
    s32 m = func_002570a0(16);
    s8 t = ((Tz::CmAbilityData*)cm_ability_work)->entry[m].field_4;
    s32 n;
    if (a != 0) goto two;
    n = 2;
    if (b == 0) goto go;
    if (f != 0) goto go;
    if (t != 0) goto go;
    n = 4;
    if (func_0027c3b8(m) == 0) goto go;
two:
    n = 2;
go:
    for (k = 0; k < n; k++) {
        func_00138c10(&(((TzCmStatMenu*)w)->list_b + 1)[k], func_00257140(0));
        (((TzCmStatMenu*)w)->list_b + 1)[k].text = YS__MESSAGE__Get(D_00373e60[k != 0]);
    }
}
}  // namespace n0027aaa0

// 0027ac38 (was src/anon/batch_w1583_g.cpp)
namespace n0027ac38 {
s32 func_00257770(void) asm("func_00257770");
s32 func_0028be58(s32) asm("func_0028be58");
void func_0028bdb8(s32) asm("func_0028bdb8");
s32 func_0028acc8(s32) asm("func_0028acc8");
s32 func_0028acb8(s32) asm("func_0028acb8");
void func_0028aa40(s32) asm("func_0028aa40");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 Tz__CmAbility__Cur2AbiltyType(void) asm("Tz__CmAbility__Cur2AbiltyType");
void func_0028dac8(s32, s32) asm("func_0028dac8");
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s32 camp_menu_scroll_bar asm("camp_menu_scroll_bar");
struct E6 { s16 a; s16 b; s16 c; };
extern E6 cm_ability_type_table[] asm("cm_ability_type_table");
// Ability menu: fades out the ability list, its scroll bar and list cursor.
/*TARGET 0027ac38*/
void Tz__CmAbility__FadeOutAbilityList(void) asm("Tz__CmAbility__FadeOutAbilityList");
void Tz__CmAbility__FadeOutAbilityList(void) {
    s32 p = func_00257770();
    if ((u32)(func_00287bc0() - 0x11) >= 3) return;
    func_0028dac8(p, cm_ability_type_table[Tz__CmAbility__Cur2AbiltyType()].b);
    if (func_0028be58(camp_menu_scroll_bar)) func_0028bdb8(camp_menu_scroll_bar);
    if (!func_0028acc8(camp_menu_list_sel)) return;
    if (func_0028acb8(camp_menu_list_sel)) return;
    func_0028aa40(camp_menu_list_sel);
}
}  // namespace n0027ac38

// 0027acf8 (was src/anon/batch_w1583_g.cpp)
namespace n0027acf8 {
s32 func_00257770(void) asm("func_00257770");
s32 dk_obj2d_is_registered(s32) asm("dk_obj2d_is_registered");
void cmtop_leave_list_objs(void) asm("cmtop_leave_list_objs");
void func_00139510(s32) asm("func_00139510");
s32 func_0028be58(s32) asm("func_0028be58");
void func_0028be18(s32) asm("func_0028be18");
s32 func_0028acc8(s32) asm("func_0028acc8");
void func_0028abe0(s32) asm("func_0028abe0");
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s32 camp_menu_scroll_bar asm("camp_menu_scroll_bar");
// Closes the ability list, its scroll bar and its other parts.
/*TARGET 0027acf8*/
void Tz__CmAbility__LeaveAbilityList(void) asm("Tz__CmAbility__LeaveAbilityList");
void Tz__CmAbility__LeaveAbilityList(void) {
    s32 p = func_00257770();
    cmtop_leave_list_objs();
    p += 0x814;
    if (dk_obj2d_is_registered(p)) func_00139510(p);
    if (func_0028be58(camp_menu_scroll_bar)) func_0028be18(camp_menu_scroll_bar);
    if (func_0028acc8(camp_menu_list_sel)) func_0028abe0(camp_menu_list_sel);
}
}  // namespace n0027acf8

// 0027ad80 (was src/anon/batch_w66.cpp)
namespace n0027ad80 {
// 0x0010b568: definition moved into src/anon/unit_0010b450.cpp
// ---- 0013793c
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
s32 func_0028acc8(u32) asm("func_0028acc8");
// 0x0026e140: definition moved into src/anon/unit_0026c450.cpp
// ---- 0027a7e0
u8* func_00257770(void) asm("func_00257770");
s32 func_0028be58(u32) asm("func_0028be58");
extern u32 camp_menu_scroll_bar asm("camp_menu_scroll_bar");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
// ---- 0027ad80
s32 cmtop_any_sub_obj_exists(void) asm("cmtop_any_sub_obj_exists");
// Returns 1 if any part of the ability list screen is still shown, else 0.
/*TARGET 0027ad80*/
s32 Tz__CmAbility__isExistAbilityList(void) asm("Tz__CmAbility__isExistAbilityList");
s32 Tz__CmAbility__isExistAbilityList(void) {
    u8* v = func_00257770();
    s32 r = cmtop_any_sub_obj_exists();
    if (r) return r;
    r = dk_obj2d_is_registered(v + 2504) != 0;
    if (r) return r;
    if (camp_menu_scroll_bar) {
        if (func_0028be58(camp_menu_scroll_bar)) r = 1;
    }
    if (r) return r;
    if (camp_menu_list_sel) r = func_0028acc8(camp_menu_list_sel) != 0;
    return r;
}
}  // namespace n0027ad80

// 0027ae20 (was src/anon/batch_w34.cpp)
namespace n0027ae20 {
extern s16* cm_ability_work asm("cm_ability_work");
/*TARGET 0027ae20*/
// Counts set bits 0-5 and 7 of the flag word.
s32 cmability_count_type_bits(void) asm("cmability_count_type_bits");
// Counts set bits 0-5 and 7 of the flag word.
s32 cmability_count_type_bits(void) {
    s32 n = 0;
    for (s32 i = 0; i < 7; i++) {
        if (i != 6) {
            if (!((*cm_ability_work >> i) & 1)) continue;
            n++;
        }
    }
    if (*(u16*)cm_ability_work & 0x80) n++;
    return n;
}
}  // namespace n0027ae20

// 0027ae78 (was src/anon/batch_w49.cpp)
namespace n0027ae78 {
extern s16* cm_ability_work asm("cm_ability_work");
// Returns the index of the `n`-th set bit of the ability type mask (skipping type 6).
/*TARGET 0027ae78*/
s32 cmability_nth_type_bit(s32 n) asm("cmability_nth_type_bit");
s32 cmability_nth_type_bit(s32 n) {
    s32 k = 0;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (i == 6) continue;
        if (!((*cm_ability_work >> i) & 1)) continue;
        if (n == k) break;
        k++;
    }
    return i;
}
}  // namespace n0027ae78

// 0027aed8 (was src/anon/batch_w58.cpp)
namespace n0027aed8 {
// 0x0026e5b8: definition moved into src/anon/unit_0026c450.cpp

s32 cmability_count_type_bits(void) asm("cmability_count_type_bits");
// Splits ability list index `a` into a type (1 for the first group, 0 otherwise) and an
// index within that group.
/*TARGET 0027aed8*/
void cmability_split_type_index(s32 a, s32* o1, s32* o2) asm("cmability_split_type_index");
void cmability_split_type_index(s32 a, s32* o1, s32* o2) {
    if (a == 0) {
        *o1 = 0;
        *o2 = 0;
        return;
    }
    s32 n = cmability_count_type_bits();
    if (n != 0 && a < n + 1) {
        *o1 = 1;
        *o2 = a - 1;
    } else {
        *o1 = 0;
        *o2 = a - n;
    }
}
}  // namespace n0027aed8

// 0027af58 (was src/anon/batch_w56.cpp)
namespace n0027af58 {
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
// 0x002656c0: definition moved into src/anon/unit_00265580.cpp

// 0027af58: pick the bucket a value falls into from a table of 4 weights
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_0028b040(u32) asm("func_0028b040");
s32 func_002570a0(s32) asm("func_002570a0");
extern s8* cm_ability_work asm("cm_ability_work");
// Returns the ability category (0-3) of the ability list entry under the cursor, or -1.
/*TARGET 0027af58*/
s32 Tz__CmAbility__Cur2AbiltyType(void) asm("Tz__CmAbility__Cur2AbiltyType");
s32 Tz__CmAbility__Cur2AbiltyType(void)
{
    s32 v = func_00287bc0();
    if (v == 16) v = func_0028b040(camp_menu_list_sel);
    else v = func_002570a0(16);
    s32 sum = 0, r = -1;
    for (s32 i = 0; i < 4; i++) {
        sum += cm_ability_work[i + 8];
        if (v < sum) { r = i; break; }
    }
    return r;
}
}  // namespace n0027af58

// 0027afe0 (was src/anon/batch_w256.cpp)
namespace n0027afe0 {
struct E27 { s8 a; u8 x; s8 b; u8 y; s8 c; u8 z[3]; };
struct T27 { u8 hdr[14]; E27 e[1]; };
struct I27 { u8 p[5]; u8 b5; u8 q[2]; };
extern T27* cm_ability_work asm("cm_ability_work");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
u32 getselpos_w256(s32) asm("_ZN2Tz5CmTop12GetSelectPosEi");
s32 getitemtbl_w256(s32) asm("_ZN2Tz9CmAbility10GetItemTblEi");
void cmability_split_type_index(u32, s32*, s32*) asm("cmability_split_type_index");
s32 Tz__CmAbility__Cur2AbiltyType(void) asm("Tz__CmAbility__Cur2AbiltyType");
// check_state16_then_loop
I27* Tz__CmCustom__GetFriendInfo(s32, s32) asm("Tz__CmCustom__GetFriendInfo");
// state_dispatch_2_3
void Tz__Select__SetCurrent(u32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void Tz__CmAbility__UpdateGauge(s32) asm("Tz__CmAbility__UpdateGauge");
// Puts the camp menu Abilities page cursor back on its default ability for the current
// party member and updates the AP gauge.
/*TARGET 0027afe0*/
void Tz__CmAbility__SetIndiAbilityDefaultPos(void) asm("Tz__CmAbility__SetIndiAbilityDefaultPos");
void Tz__CmAbility__SetIndiAbilityDefaultPos(void) {
  s32 a, b;
  s32 r = 0;
  cmability_split_type_index(getselpos_w256(15), &a, &b);
  s32 k = getselpos_w256(16);
  s32 v = Tz__CmAbility__Cur2AbiltyType();  // check_state16_then_loop
  s8 f = cm_ability_work->e[k].b;
  if (!cm_ability_work->e[k].a) goto out;
  if (a) goto one;
  if (!b) goto one;
  if (v) goto one;
  if (f) goto one;
  if (getitemtbl_w256(k)) goto one;
  {
    I27* p = Tz__CmCustom__GetFriendInfo(4, -1);  // state_dispatch_2_3
    s32 i;
    for (i = 0; i < 3; i++) if (p[i].b5 == cm_ability_work->e[k].c) break;
    r = i + 1;
  }
  goto out;
one:
  r = 1;
out:
  Tz__Select__SetCurrent(camp_menu_list_sel, r, 0, -1, -1);
  Tz__CmAbility__UpdateGauge(r != 0);
}
}  // namespace n0027afe0

// 0027b0f8 (was src/anon/batch_w1881_g.cpp)
namespace n0027b0f8 {
struct H1881 { u16 a; s16 h2; s16 h4; u8 pad[646]; u8 body[1]; };
extern s32 tz_menu_priority asm("tz_menu_priority");
extern u32 camp_menu_lay asm("camp_menu_lay");
extern u32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern u32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern H1881* cm_ability_work asm("cm_ability_work");
extern u8 str_d_slash_d_cm_ability[] asm("str_d_slash_d_cm_ability");
u8* func_00257770(void) asm("func_00257770");
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
void func_0028d980(u8*, s32, u32, u32, u32, s32, s32, s32, s32) asm("func_0028d980");
s32 YS__MESSAGE__Sprintf(u8*, u8*, s32, s32) asm("YS__MESSAGE__Sprintf");
void func_0028d8c0(u8*, s32, u32, u32, u32, s32, s32, s32) asm("func_0028d8c0");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
void Tz__CmAbility__UpdateGauge(s32) asm("Tz__CmAbility__UpdateGauge");
// Abilities page: creates the AP gauge (frame with "AP x/y" text and two bar parts) if
// needed, then updates it.
/*TARGET 0027b0f8*/
void Tz__CmAbility__CreateGauge(void) asm("Tz__CmAbility__CreateGauge");
void Tz__CmAbility__CreateGauge(void) {
    u8* base = func_00257770();
    u8* w = base + 0xb350;
    if (!dk_obj2d_is_registered(w)) {
        s32 id = tz_menu_priority;
        func_0028d980(w, id, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 272, 273, -1, 0);
        H1881* h = cm_ability_work;
        s32 a2 = h->h4; s32 a3 = h->h2; ((DkSpriteMessage*)w)->text = YS__MESSAGE__Sprintf(h->body, str_d_slash_d_cm_ability, a2, a3);
        ((DkSpriteMessage*)w)->align_type = 1;
        u8* w2 = base + 0xb504;
        func_0028d8c0(w2, id + 1, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 269, -1, 100);
        func_0028dcc0(w2, w);
        u8* w3 = base + 0xb6b8;
        func_0028d8c0(w3, id + 2, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 270, -1, 0);
        func_0028dcc0(w3, w);
    }
    Tz__CmAbility__UpdateGauge(1);
}
}  // namespace n0027b0f8

// 0027b248 (was src/anon/batch_w2408.cpp)
namespace n0027b248 {
struct W2408Ent { u8 pad[0xe]; s8 b0e; u8 pad2[2]; s8 b11; };
void func_00138c10(u8*, s32) asm("func_00138c10");
void func_00139570(u8*) asm("func_00139570");
void func_00139580(u8*) asm("func_00139580");
void dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
s32 YS__MESSAGE__Sprintf(u8*, u32*, ...) asm("YS__MESSAGE__Sprintf");
void YI__SEQUENCE__SetScaleY(f32, u8*) asm("YI__SEQUENCE__SetScaleY");
void func_0023aa58(u8*) asm("func_0023aa58");
s32 func_002570a0(s32) asm("func_002570a0");
u8* func_00257770(void) asm("func_00257770");
void cmability_split_type_index(s32, s32*, s32*) asm("cmability_split_type_index");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_0028b040(s32) asm("func_0028b040");
s32 func_002fd178(s32) asm("func_002fd178");
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u8* cm_ability_work asm("cm_ability_work");
extern u32 str_d_slash_d_cm_ability asm("str_d_slash_d_cm_ability");
extern s32 D_00373df4 asm("D_00373df4");
extern s32 D_00373df8 asm("D_00373df8");
// Updates the ability point (AP) gauge on the camp menu Abilities page for the selected
// member: works out used and max AP and formats the numbers.
/*TARGET 0027b248*/
void Tz__CmAbility__UpdateGauge(s32 arg0) asm("Tz__CmAbility__UpdateGauge");
void Tz__CmAbility__UpdateGauge(s32 arg0) {
    s32 la, lb;
    u8 flag = arg0;
    u8* w = func_00257770();
    u8* o = w + 0xb350;
    dk_obj2d_is_registered(o);
    if (((Tz::CmAbilityData*)cm_ability_work)->field_7 == 0) {
        func_00139570(w + 0xb504);
        func_00139570(w + 0xb6b8);
        return;
    }
    s32 cur = ((Tz::CmAbilityData*)cm_ability_work)->cur;
    s32 max = ((Tz::CmAbilityData*)cm_ability_work)->max;
    f32 fmax = max;
    ((DkSpriteMessage*)o)->text = YS__MESSAGE__Sprintf((u8*)((Tz::CmAbilityData*)cm_ability_work)->msg, &str_d_slash_d_cm_ability, cur, max);
    f32 r1 = (f32)cur / fmax;
    if (1.0f < r1) r1 = 1.0f;
    cmability_split_type_index(func_002570a0(15), &la, &lb);
    s32 m = func_00287bc0();
    s32 idx;
    if (m == 16) idx = func_0028b040(camp_menu_list_sel);
    else idx = func_002570a0(16);
    W2408Ent* e = (W2408Ent*)((u32)(idx * 8) + (u32)cm_ability_work);
    s32 delta = e->b11;
    if (m == 16) {
        if (e->b0e && la != 1) delta = -delta;
    } else if (e->b0e ? flag != 0 : flag == 0) {
        delta = 0;
    } else {
        delta = ((W2408Ent*)(cm_ability_work + idx * 8))->b0e ? -delta : delta;
    }
    if (max < cur + delta) delta = max - cur;
    f32 r2 = (f32)func_002fd178(cur + delta) / fmax;
    if (1.0f < r2) r2 = 1.0f;
    if (delta == 0 || la == 1) func_00139570(w + 0xb504);
    else func_00139580(w + 0xb504);
    u8* q = w + 0xb504;
    func_0023aa58(q + 24);
    func_00138c10(q, (r1 <= r2) ? D_00373df4 : D_00373df8);
    f32 f = r1;
    u8* p1 = w + 0xb51c;
    if (!(r2 <= r1)) f = r2;
    YI__SEQUENCE__SetScaleY(f, p1);
    f32 g = r1;
    u8* p2 = w + 0xb6d0;
    if (!(r1 < r2)) g = r2;
    YI__SEQUENCE__SetScaleY(g, p2);
}
}  // namespace n0027b248

// 0027b4e8 (was src/anon/batch_w8.cpp)
namespace n0027b4e8 {
// 0x00269378: definition moved into src/anon/unit_00268b30.cpp

u8* func_00257770(void) asm("func_00257770");
void func_0028dac8(u8*, u32) asm("func_0028dac8");
/*TARGET 0027b4e8*/
void cmability_fade_out_sub_win(void) asm("cmability_fade_out_sub_win");
void cmability_fade_out_sub_win(void) {
    func_0028dac8(func_00257770() + 0xb350, 274);
}
}  // namespace n0027b4e8

// 0027b510 (was src/anon/tiny.cpp)
namespace n0027b510 {
void Tz__CmTop__LeaveListSubWin(void*) asm("_Z26Tz__CmTop__LeaveListSubWinPv");
/*TARGET 0027b510*/
void cmability_leave_list_sub_win(BD_VALUE* bd) asm("_Z28cmability_leave_list_sub_winP8BD_VALUE");
void cmability_leave_list_sub_win(BD_VALUE* bd) { Tz__CmTop__LeaveListSubWin(bd); }
}  // namespace n0027b510

// 0027b528 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n0027b528 {
u32 cmtop_any_list_obj_exists(u32, u32, u32, u32) asm("_Z25cmtop_any_list_obj_existsjjjj");
/*TARGET 0027b528*/
u32 cmability_any_list_obj_exists(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z29cmability_any_list_obj_existsjjjj");
u32 cmability_any_list_obj_exists(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call4_00257910)(u32, u32, u32, u32) = cmtop_any_list_obj_exists;
    r2 = fp_call4_00257910(r4, r5, r6, r7);
    return r2;
}
}  // namespace n0027b528

// 0027b548 (was src/anon/auto80_199_queue.cpp)
namespace n0027b548 {
// Abilities page: moves the selected member/entry forward or back (wrapping) and shows
// its name.
/*TARGET 0027b548*/
void func_0027b548(u32 a0) asm("_Z13func_0027b548j");
void func_0027b548(u32 a0) {
    u32 s0 = a0 & 0xff;
    s32 idx = Tz::CmTop::GetSelectPos(15);

    if (s0 != 0) {
        idx += 1;
        if (!(idx < (s8)((Tz::CmAbilityData*)cm_ability_work)->count)) {
            idx = 0;
        }
    } else {
        idx -= 1;
        if (idx < 0) {
            idx = (s8)((Tz::CmAbilityData*)cm_ability_work)->count - 1;
        }
    }

    func_00257050(15, idx, 0);
    func_0028fb68(1, Tz__CmAbility__GetTopSelMessage());
}
}  // namespace n0027b548

// 0027b5d0 (was src/anon/batch_w91.cpp)
namespace n0027b5d0 {
u32 cmtop_select_pos(s32) asm("_ZN2Tz5CmTop12GetSelectPosEi");
// --- 0027b5d0
extern u32 cm_top_party_info asm("cm_top_party_info");
u16* func_0026b850(void) asm("func_0026b850");
void cmability_split_type_index(u32, s32*, s32*) asm("cmability_split_type_index");
u32 func_00281140(u32, s32) asm("func_00281140");
u32 YS__MESSAGE__Get(u32) asm("YS__MESSAGE__Get");
extern s16* cm_ability_work asm("cm_ability_work");
// Abilities page: returns the message for the selected top entry: a party member's name,
// or the name of the selected ability category (skipping category 6 and those not
// available).
/*TARGET 0027b5d0*/
u32 Tz__CmAbility__GetTopSelMessage(void) asm("Tz__CmAbility__GetTopSelMessage");
u32 Tz__CmAbility__GetTopSelMessage(void) {
    u32 r = 0;
    u16* v = func_0026b850();
    s32 oa, ob;
    cmability_split_type_index(cmtop_select_pos(15), &oa, &ob);
    if (oa == 0) {
        r = func_00281140(cm_top_party_info, ob);
    } else {
        s32 n = 0;
        for (s32 i = 0; i < 16; i++) {
            if (i == 6) continue;
            if ((u8)(((*cm_ability_work >> i) ^ 1) & 1)) continue;
            if (ob == n) { r = YS__MESSAGE__Get(i == 7 ? 0xb2ec : v[i]); break; }
            n++;
        }
    }
    return r;
}
}  // namespace n0027b5d0

// 0027b6b8 (was src/anon/perm_0027b6b8_g.cpp)
namespace n0027b6b8 {
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
typedef signed int s32;
s32 func_00257770(void) asm("_ZN2Tz5CmTop13GetListBufferEv");
s32 func_00287bc0(void) asm("_ZN2Tz8MenuBase7GetModeEv");
void memset(s32, s32, s32) asm("_Z6memsetjjjj");
s32 func_0028b040(s32) asm("_ZN2Tz8JmReport7GetDataEj");
s32 func_002570a0(s32) asm("_ZN2Tz5CmTop12GetSelectPosEi");
void cmability_split_type_index(s32, s32 *, s32 *) asm("cmability_split_type_index");
void func_00263a58(s32, s32) asm("_ZN2Tz9CMenuHelp6CreateEib");
short Tz__CMenuHelp__Create_2(s32, s32) asm("Tz__CMenuHelp__Create_2");
u8 *cmability_get_item_entry(s32) asm("_Z24cmability_get_item_entryjjjj");
s32 YS__MESSAGE__Get(s32) asm("_Z16YS__MESSAGE__Getjjjj");
s32 func_00192b30(s32) asm("_ZNK2YS7MESSAGE8get_sizeEv");
void func_00192c90(s32, s32) asm("_ZNK2YS7MESSAGE3dupEPc");
s32 Tz__CmAbility__Cur2AbiltyType(void) asm("Tz__CmAbility__Cur2AbiltyType");
s32 func_0027c3b8(s32) asm("_ZN2Tz9CmAbility10GetItemTblEi");
u8 *Tz__CmCustom__GetFriendInfo(s32, s32) asm("Tz__CmCustom__GetFriendInfo");
void func_002595e8(s32, s32) asm("_ZN2Tz6CmComm11CopyMessageEPcPKN2YS7MESSAGEE");
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s32 D_00373e04[2] asm("D_00373e04");
extern u16 D_00373e68[2] asm("D_00373e68");
struct Ent
{
  u16 id;
  s8 on;
  u8 p0;
  s8 col;
  u8 p1;
  s8 kind;
  u8 p2;
};
struct Tbl
{
  u8 pad[7];
  s8 n;
  u8 pad2[4];
  Ent e[1];
};
extern Tbl *cm_ability_work asm("cm_ability_work");
// Updates the help text at the bottom of the Abilities page for the ability
// under the cursor.
/*TARGET 0027b6b8*/
void Tz__CmAbility__UpdateHelpMess(void) asm("Tz__CmAbility__UpdateHelpMess");
void Tz__CmAbility__UpdateHelpMess(void)
{
  s32 b = func_00257770();
  s32 mode = func_00287bc0();
  s32 buf = b + 0xB1D0;
  s32 r0;
  s32 r1;
  s32 s2;
  s32 s5;
  s32 s1;
  s32 s0;
  memset(buf, 0, 0xC0);
  if (mode == 15)
  {
    cmability_split_type_index(func_0028b040(camp_menu_list_sel), &r0, &r1);
    if (r0 == 0)
    {
      s0 = D_00373e04[0];
    }
    else
    {
      s0 = D_00373e04[1];
    }
    func_00263a58(s0, 1);
    return;
  }
  if (mode == 16)
  {
    if (cm_ability_work->n == 0)
    {
      func_00263a58(-1, 1);
      return;
    }
    s2 = func_0028b040(camp_menu_list_sel);
    s0 = ((CmItemEntry27*)cmability_get_item_entry(s2))->field_a;
    s5 = func_00192b30(YS__MESSAGE__Get(s0));
    s32 h = YS__MESSAGE__Get(s0);
    func_00192c90(h, buf);
    Tz__CMenuHelp__Create_2(buf, 1);
  }
  else
  {
    s2 = func_0028b040(camp_menu_list_sel);
    s0 = D_00373e68[(s2 == 0) ? (0) : (1)];
    s5 = func_00192b30(YS__MESSAGE__Get(s0));
    func_00192c90(YS__MESSAGE__Get(s0), buf);
    Tz__CMenuHelp__Create_2(buf, 1);
    if (s2 == 0)
    {
      return;
    }
  }
  cmability_split_type_index(func_002570a0(15), &r0, &r1);
  s0 = Tz__CmAbility__Cur2AbiltyType();
  if (mode == 16)
  {
    s1 = s2;
  }
  else
  {
    s1 = func_002570a0(16);
  }
  if (r0 != 0)
  {
    return;
  }
  if (r1 == 0)
  {
    return;
  }
  if (s0 != 0)
  {
    return;
  }
  if (func_0027c3b8(s1))
  {
    return;
  }
  u8 *t = Tz__CmCustom__GetFriendInfo(4, -1);
  s32 j;
  if (mode == 16)
  {
    Tbl *tb = cm_ability_work;
    if (tb->e[s1].kind < 0)
    {
      return;
    }
    if (!tb->e[s1].on)
    {
      return;
    }
    for (j = 0; j < 3; j++)
    {
      if (t[(j * 8) + 5] == tb->e[s2].kind)
      {
        break;
      }
    }

  }
  else
  {
    j = s2 - 1;
  }
  s0 = *((u16 *) ((t + (j * 8)) + 2));
  func_002595e8((b + s5) + 0xB1D0, YS__MESSAGE__Get(s0));
}
}  // namespace n0027b6b8

// 0027b960 (was unwritten gap)
namespace n0027b960 {
s32 GetMode(void) asm("_ZN2Tz8MenuBase7GetModeEv");
u8* GetListBuffer(void) asm("_ZN2Tz5CmTop13GetListBufferEv");
s32 Tz__Select__GetPtr2Idx(s32, u8*) asm("Tz__Select__GetPtr2Idx");
s32 GetSelectTop(s32) asm("_ZN2Tz6Select12GetSelectTopEv");
s32 GetSelectPos(s32) asm("_ZN2Tz5CmTop12GetSelectPosEi");
s32 Tz__CmAbility__Cur2AbiltyType(void) asm("Tz__CmAbility__Cur2AbiltyType");
void cmability_split_type_index(s32, s32*, s32*) asm("cmability_split_type_index");
u32 GetItemTbl(s32) asm("_ZN2Tz9CmAbility10GetItemTblEi");
u8* Tz__CmCustom__GetFriendInfo(s32, s32) asm("Tz__CmCustom__GetFriendInfo");
u8* YS__MESSAGE__Get(u16) asm("_Z16YS__MESSAGE__Getjjjj");
void YS__MESSAGEDRAW__MESSAGEDRAW(u8*, s32, u8*, u32, s32) asm("YS__MESSAGEDRAW__MESSAGEDRAW");
void YS__MESSAGEDRAW__draw(u8*, s32, s32, s32) asm("_Z21YS__MESSAGEDRAW__drawjjjj");
void dk__Sprite__getPosAddOffset(u8*, s32*, s32*) asm("dk__Sprite__getPosAddOffset");
void getSeqActiveXY(u8*, s32*, s32*) asm("_ZN2dk6Sprite14getSeqActiveXYERiS1_");
s32 GetParamX(u8*) asm("_ZN2YI8SEQUENCE9GetParamXEv");
s32 GetParamY(u8*) asm("_ZN2YI8SEQUENCE9GetParamYEv");
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
struct Ent { u16 id; s8 on; u8 p0; s8 col; u8 p1; s8 kind; u8 p2; };
struct Tbl { u8 pad[12]; Ent e[1]; };
extern Tbl* cm_ability_work asm("cm_ability_work");
// Draws one row of the camp menu Abilities list: its name text at the row position,
// offset by the list scroll and the select position.
void func_0027b960(u32 a0, u32 a1, s32 a2, u32 a3, u8* o) asm("func_0027b960");
void func_0027b960(u32 a0, u32 a1, s32 a2, u32 a3, u8* o)
{
    u8 buf[96];
    s32 x, y, w, h;
    s32 r0, r1;
    s32 v;
    s32 mode = GetMode();
    u8* b = GetListBuffer();
    if (mode == 16 || mode == 17) {
        if (mode == 16) {
            s32 k = Tz__Select__GetPtr2Idx(camp_menu_list_sel, o);
            v = k + GetSelectTop(camp_menu_list_sel);
            s8* e = v * 8 + (s8*)cm_ability_work;
            if (cm_ability_work->e[v].kind < 0) return;
            if (cm_ability_work->e[v].on == 0) return;
            u8* seq = o + 24;
            YS__MESSAGEDRAW__MESSAGEDRAW(buf, 1, b + k * 4 + 0xb110, ((DkSpriteMessage*)o)->font_size, 1);
            dk__Sprite__getPosAddOffset(o, &x, &y);
            getSeqActiveXY(o, &w, &h);
            w += GetParamX(seq) + x;
            h += GetParamY(seq) + y;
            YS__MESSAGEDRAW__draw(buf, w, h, a2);
        } else {
            v = Tz__Select__GetPtr2Idx(camp_menu_list_sel, o);
            if (v == 0) return;
            s32 selectPos = GetSelectPos(15);
            s32 z = Tz__CmAbility__Cur2AbiltyType();
            cmability_split_type_index(selectPos, &r0, &r1);
            s32 p16 = GetSelectPos(16);
            s8 col = ((u8*)cm_ability_work + p16 * 8)[16];
            if (r0 != 0) return;
            if (r1 == 0) return;
            if (z != 0) return;
            if (col != 0) return;
            if (GetItemTbl(p16)) return;
            u8* t = Tz__CmCustom__GetFriendInfo(4, -1);
            u8* seq = o + 24;
            u32 m = ((DkSpriteMessage*)o)->font_size;
            YS__MESSAGEDRAW__MESSAGEDRAW(buf, 1, YS__MESSAGE__Get(*(u16*)(t + v * 8 - 8)), m, 1);
            dk__Sprite__getPosAddOffset(o, &x, &y);
            getSeqActiveXY(o, &w, &h);
            w += GetParamX(seq) + x;
            h += GetParamY(seq) + y;
            YS__MESSAGEDRAW__draw(buf, w, h, a2);
        }
    }
}
}  // namespace n0027b960

// 0027bba0 (was src/anon/tiny_auto80_queue.cpp)
namespace n0027bba0 {
extern u32 cm_ability_work asm("cm_ability_work");
u32 YS__ITEM_TABLE__Get(...) asm("YS__ITEM_TABLE__Get");
// Returns the item table entry of ability list row n, or 0 when the row is empty.
/*TARGET 0027bba0*/
u32 cmability_get_item_entry(u32 a0) asm("_Z24cmability_get_item_entryj");
u32 cmability_get_item_entry(u32 a0) {
    u32 p = (a0 << 3) + *(u32*)(u32)&cm_ability_work;
    u32 v = *(u16*)(p + 12u);
    if (v != 0u) {
        return YS__ITEM_TABLE__Get(v);  // table24_find_by_id
    }
    return 0u;
}
}  // namespace n0027bba0

// 0027bbe0 (was src/anon/batch_w8011.cpp)
namespace n0027bbe0 {
struct E27bb { u8 a; s8 f1; u8 q[6]; };
void Tz__CmAbility__UpdateTopList(void) asm("Tz__CmAbility__UpdateTopList");
void Tz__CmAbility__UpdateHelpMess(void) asm("Tz__CmAbility__UpdateHelpMess");
s32 func_002570a0(s32) asm("func_002570a0");
void cmability_split_type_index(s32, s32*, s32*) asm("cmability_split_type_index");
void Tz__CmAbility__UpdateNew(void) asm("Tz__CmAbility__UpdateNew");
void Tz__CmAbility__UpdateSelList(void) asm("Tz__CmAbility__UpdateSelList");
void Tz__CmAbility__UpdateGauge(s32) asm("Tz__CmAbility__UpdateGauge");
u32 func_0028af88(s32) asm("func_0028af88");
s32 func_0028b040(s32) asm("func_0028b040");
extern E27bb* cm_ability_work asm("cm_ability_work");
s32 Tz__CmTutorial__isDrawType(s32) asm("Tz__CmTutorial__isDrawType");
s32 Tz__CmTop__isEnableSelector(s32) asm("Tz__CmTop__isEnableSelector");
void Tz__CmTop__CreatePadHelp(s32, s32, s32) asm("Tz__CmTop__CreatePadHelp");
void func_0028af18(s32, u32) asm("func_0028af18");
void Tz__CmAbility__UpdateIndiAbilityList(void) asm("Tz__CmAbility__UpdateIndiAbilityList");
// Per-frame draw update of the camp menu Abilities page: refreshes the top list, the
// selected list, the AP gauge and the new marks depending on the page state.
/*TARGET 0027bbe0*/
void Tz__CmAbility__DrawUpdate(s32 a0, s32 a1) asm("Tz__CmAbility__DrawUpdate");
void Tz__CmAbility__DrawUpdate(s32 a0, s32 a1) {
    if (a1 == 15) {
        Tz__CmAbility__UpdateTopList();
    } else if (a1 == 16) {
        s32 st0, st1;
        u32 f;
        s32 id;
        cmability_split_type_index(func_002570a0(15), &st0, &st1);
        Tz__CmAbility__UpdateNew();
        Tz__CmAbility__UpdateSelList();
        if (st0 == 0) Tz__CmAbility__UpdateGauge(1);
        f = func_0028af88(a0);
        if (st0 == 0) {
            E27bb* e;
            a1 = func_0028b040(a0);
            e = (E27bb*)((u32)(a1 << 3) + (u32)cm_ability_work) + 2;
            if (!e->f1) f &= ~0x200;
            else f |= 0x200;
        }
        id = -1;
        if (Tz__CmTutorial__isDrawType(2)) {
            f |= 0x400;
            id = 0xcbdd;
        } else {
            f &= ~0x400;
        }
        if (Tz__CmTop__isEnableSelector(0)) {
            Tz__CmTop__CreatePadHelp(0xb373, 0xb61a, id);
        } else if (id >= 0) {
            Tz__CmTop__CreatePadHelp(0xb61a, id, -1);
        }
        func_0028af18(a0, f);
    } else {
        Tz__CmAbility__UpdateIndiAbilityList();
        Tz__CmAbility__UpdateGauge(func_0028b040(a0) != 0);
    }
    Tz__CmAbility__UpdateHelpMess();
}
}  // namespace n0027bbe0

// 0027bd40 (was src/anon/batch_w295.cpp)
namespace n0027bd40 {
s32 chk_139d78(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void lv_139510(void*) asm("_ZN2dk5Obj2D5leaveEv");
extern s32 tz_menu_priority asm("tz_menu_priority");
struct T373 { u8 pad[8]; s16 t[1]; };
extern T373 D_00373e50 asm("D_00373e50");
extern u32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq"); extern u32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image"); extern u32 camp_menu_lay asm("camp_menu_lay"); extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s8* cm_ability_work asm("cm_ability_work");
u8* cm_glb(void) asm("_ZN2Tz5CmTop13GetListBufferEv");
s32 mb_gm(void) asm("_ZN2Tz8MenuBase7GetModeEv");
s32 cm_gsp(s32) asm("_ZN2Tz5CmTop12GetSelectPosEi");
void cmability_split_type_index(s32, s32*, s32*) asm("cmability_split_type_index");
s32 Tz__MenuCursor__isExist(void*) asm("Tz__MenuCursor__isExist");
s32 Tz__CmAbility__Cur2AbiltyType(void) asm("Tz__CmAbility__Cur2AbiltyType");
// check_state16_then_loop
void pz_cfo(void*, s32, s32, s32, s32, s32, s32, s32) asm("_ZN2Tz5Pause16CreateFadeObjectEz");
void mc_as(void*, void*) asm("_ZN2Tz10MenuCursor12AttachSpriteEz");
u8* mc_gs(void*) asm("_ZN2Tz10MenuCursor9GetSpriteEi");
void sp_gop(u32, s32*, s32*) asm("_ZN2dk6Sprite12getOffsetPosERiS1_");
void sp_sop(void*, s32, s32) asm("_ZN2dk6Sprite12setOffsetPosEii");
s32 jm_gd(u32) asm("_ZN2Tz8JmReport7GetDataEj");
void cm_csci(void*) asm("_ZN2Tz5CmTop18CreateShortCutInfoEPN2dk6SpriteE");
void cm_lsci(void) asm("_ZN2Tz5CmTop17LeaveShortCutInfoEv");
// Updates which entries of the camp menu Abilities top list are active and shown for the
// current party member; `flag` probably forces the update.
/*TARGET 0027bd40*/
void Tz__CmAbility__UpdateTopSelActive(void* p, u8 flag) asm("Tz__CmAbility__UpdateTopSelActive");
void Tz__CmAbility__UpdateTopSelActive(void* p, u8 flag) {
  s32 v[4];
  u8* w = cm_glb();
  s32 m = mb_gm();
  u8* o = w + 816;
  { s32* q = &v[1]; cmability_split_type_index(cm_gsp(15), q - 1, q); }
  s32 act = chk_139d78(o);
  if (Tz__MenuCursor__isExist(p)) {
  if (!act) {
    s32 c = 249;
    s32 s = tz_menu_priority + 2;
    if (m != 16) c = D_00373e50.t[Tz__CmAbility__Cur2AbiltyType()];
    pz_cfo(o, s, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, c, -1, 0);
    mc_as(o, w);
    sp_gop(((DkSprite*)mc_gs(p))->parent, &v[2], &v[3]);
    sp_sop(o, v[2], v[3]);
  }
  if (flag) {
    sp_gop(((DkSprite*)mc_gs(p))->parent, &v[2], &v[3]);
    sp_sop(o, v[2], v[3]);
  }
  if (chk_139d78(w + 2504) && !flag) return;
  s32 r = jm_gd(camp_menu_list_sel);
  if (m == 16 && v[0] == 0 && cm_ability_work[r * 8 + 17]) { cm_csci(mc_gs(p)); return; }
  } else {
    if (act) lv_139510(o);
  }
  cm_lsci();
}
}  // namespace n0027bd40

// 0027bf20 (was src/anon/batch_w24.cpp)
namespace n0027bf20 {
// 0x0026dcb8: definition moved into src/anon/unit_0026c450.cpp

struct Ent8 { u8 _0[2]; s8 flag; u8 _3[2]; s8 lim; u8 _6[2]; };
struct Hdr8 { s16 _0; s16 a; s16 b; u8 _6[6]; Ent8 e[1]; };
extern Hdr8* cm_ability_work asm("cm_ability_work");
// Returns 1 when a party ability can be turned on: already on, or enough ability points remain.
/*TARGET 0027bf20*/
s32 ability_entry_selectable(s32 i) asm("ability_entry_selectable");
s32 ability_entry_selectable(s32 i) {
    Hdr8* h = cm_ability_work;
    s32 d = h->a - h->b;
    if (d < 0) d = 0;
    if (h->e[i].flag) return 1;
    return !(d < h->e[i].lim);
}
}  // namespace n0027bf20

// 0027bf68 (was src/anon/batch_w287.cpp)
namespace n0027bf68 {
struct E27 { u8 pad[5]; u8 key; u8 pad2[2]; };
extern u8* cm_ability_work asm("cm_ability_work");
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s32 cm_top_party_info asm("cm_top_party_info");
s32 func_002570a0(s32) asm("func_002570a0");
void cmability_split_type_index(s32, s32*, s32*) asm("cmability_split_type_index");
s32 Tz__CmAbility__Cur2AbiltyType(void) asm("Tz__CmAbility__Cur2AbiltyType");
// check_state16_then_loop
s32 func_0028b040(s32) asm("func_0028b040");
s32 func_0027c3b8(s32) asm("func_0027c3b8");
E27* Tz__CmCustom__GetFriendInfo(s32, s32) asm("Tz__CmCustom__GetFriendInfo");
// state_dispatch_2_3
u8* kn__FriendSaveRam__item2index(u16) asm("kn__FriendSaveRam__item2index");
u8* func_00281180(s32, s32) asm("func_00281180");
void Tz__CmAbility__SetEquip(s32, s32) asm("Tz__CmAbility__SetEquip");
#define CM_ENT(i) (((Tz::CmAbilityData*)cm_ability_work)->entry[i])
// Equips or unequips the selected ability for the current party member on the camp menu
// Abilities page, updating the AP use.
/*TARGET 0027bf68*/
void Tz__CmAbility__ChgEquip(void) asm("Tz__CmAbility__ChgEquip");
void Tz__CmAbility__ChgEquip(void) {
    s32 a, b;
    cmability_split_type_index(func_002570a0(15), &a, &b);
    s32 busy = Tz__CmAbility__Cur2AbiltyType();  // check_state16_then_loop
    s32 idx = func_0028b040(camp_menu_list_sel);
    s8 f16 = CM_ENT(idx).field_4;
    s32 ok;
    E27* v;
    s32 i;
    u8* sp_;
    u8* w;
    if (a != 0 || b == 0 || busy != 0 || f16 != 0 || func_0027c3b8(idx)) goto early;
    v = Tz__CmCustom__GetFriendInfo(4, -1);  // state_dispatch_2_3
    if (CM_ENT(idx).field_2 != 0) {
        for (i = 0; i < 3; i++) {
            if (v[i].key == CM_ENT(idx).field_6) break;
        }
    } else {
        i = -1;
    }
    if (i + 1 < 3) {
        CM_ENT(idx).field_6 = v[i + 1].key;
        sp_ = kn__FriendSaveRam__item2index(CM_ENT(idx).id);
        w = func_00281180(cm_top_party_info, b);
        (sp_ + ((CmPartyInfo27*)w)->member_rec)[245] = CM_ENT(idx).field_6;
        ok = 1;
    } else {
        CM_ENT(idx).field_6 = -1;
        ok = 0;
    }
    Tz__CmAbility__SetEquip(idx, ok);
    return;
early:
    ok = CM_ENT(idx).field_2 == 0;
    Tz__CmAbility__SetEquip(idx, ok);
}
}  // namespace n0027bf68

// 0027c118 (was src/anon/batch_w66.cpp)
namespace n0027c118 {
// ---- 0027c118
u32 func_002570a0(s32) asm("func_002570a0");
void cmability_split_type_index(u32, s32*, s32*) asm("cmability_split_type_index");
u8* func_00281180(u32, s32) asm("func_00281180");
extern u32 cm_top_party_info asm("cm_top_party_info");
extern u8* cm_ability_work asm("cm_ability_work");
struct H27c { u16 v : 15; u16 flag : 1; };
struct W27c { u8 pad[4]; H27c h; };
struct E27d { u8 pad[14]; u8 b14; s8 b15; };
// Turns an ability on or off for the selected party member.
/*TARGET 0027c118*/
void Tz__CmAbility__SetEquip(s32 i, u8 f) asm("Tz__CmAbility__SetEquip");
void Tz__CmAbility__SetEquip(s32 i, u8 f) {
    s32 a, b;
    cmability_split_type_index(func_002570a0(15), &a, &b);
    CmPartyInfo27* v = (CmPartyInfo27*)func_00281180(cm_top_party_info, a ? 0 : b);
    u8* t = (u8*)v->member_rec;
    ((E27d*)((u8*)cm_ability_work + i * 8))->b14 = f;
    ((W27c*)(t + ((E27d*)((u8*)cm_ability_work + i * 8))->b15 * 2 + 80))->h.flag = f != 0;
}
}  // namespace n0027c118

// 0027c1c0 (was src/anon/batch_w95.cpp)
namespace n0027c1c0 {
struct ColEnt { u8 pad[5]; u8 col; u8 pad6[2]; };
struct ColSlot2 { u16 id; u16 pad2; s8 lock; u8 pad5[3]; };
struct ColTab2 { u8 pad[12]; ColSlot2 s[1]; };
extern u32 cm_top_party_info asm("cm_top_party_info");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern ColTab2* cm_ability_work asm("cm_ability_work");
u32 func_002570a0(u32) asm("func_002570a0");
s32 func_0028b040(u32) asm("func_0028b040");
void Tz__CmAbility__SetEquip(u32, u32) asm("Tz__CmAbility__SetEquip");
s32 Tz__CmAbility__Cur2AbiltyType(void) asm("Tz__CmAbility__Cur2AbiltyType");
// check_state16_then_loop
void cmability_split_type_index(u32, s32*, s32*) asm("cmability_split_type_index");
s32 func_0027c3b8(u32) asm("func_0027c3b8");
ColEnt* Tz__CmCustom__GetFriendInfo(u32, s32) asm("Tz__CmCustom__GetFriendInfo");
// state_dispatch_2_3
u8* kn__FriendSaveRam__item2index(u32) asm("kn__FriendSaveRam__item2index");
u8* func_00281180(u32, u32) asm("func_00281180");
// Camp menu abilities: toggles the equip state of the selected ability; for a party
// member's customize option that is not locked, also writes the chosen option to his
// save data.
/*TARGET 0027c1c0*/
void Tz__CmAbility__ChgEquipAbility(void) asm("Tz__CmAbility__ChgEquipAbility");
void Tz__CmAbility__ChgEquipAbility(void) {
    u32 x = func_002570a0(16);
    s32 b = func_0028b040(camp_menu_list_sel);
    Tz__CmAbility__SetEquip(x, b != 0);
    u32 y = func_002570a0(15);
    u32 z = Tz__CmAbility__Cur2AbiltyType();  // check_state16_then_loop
    s32 o1, o0;
    cmability_split_type_index(y, &o0, &o1);
    s8 lock = cm_ability_work->s[x].lock;
    if (o0 != 0) return;
    if (o1 == 0) return;
    if (z != 0) return;
    if (lock != 0) return;
    if (func_0027c3b8(x)) return;
    z = (u32)Tz__CmCustom__GetFriendInfo(4, -1);  // state_dispatch_2_3
    y = (u32)kn__FriendSaveRam__item2index(cm_ability_work->s[x].id);
    x = func_0028b040(camp_menu_list_sel);
    if (!x) return;
    u32 off = ((CmPartyInfo27*)func_00281180(cm_top_party_info, o1))->member_rec;
    ((u8*)y)[off + 245] = ((ColEnt*)z)[x - 1].col;
    func_002570a0(16);
}
}  // namespace n0027c1c0

// 0027c2f8 (was src/anon/batch_w79.cpp)
namespace n0027c2f8 {
s32 func_00257070(s32) asm("func_00257070");
s32 func_00257088(s32) asm("func_00257088");
s32 func_0028afa8(u32) asm("func_0028afa8");
s32 func_002892f8(u32) asm("func_002892f8");
void Tz__Select__SetCurrent(u32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void Tz__Select__SetSelectTop(u32, s32) asm("Tz__Select__SetSelectTop");
// obj_set_signed18
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
// Keeps the ability list cursor and scroll position inside the list after it changes
// size.
/*TARGET 0027c2f8*/
void Tz__CmAbility__AdjustInitCurPos(void) asm("Tz__CmAbility__AdjustInitCurPos");
void Tz__CmAbility__AdjustInitCurPos(void) {
    s32 sel = func_00257070(16);
    s32 top = func_00257088(16);
    s32 cnt = func_0028afa8(camp_menu_list_sel);
    s32 vis = func_002892f8(camp_menu_list_sel);
    if (cnt < top + vis) top = vis < cnt ? cnt - vis : 0;
    if (!(vis < cnt) && !(sel < cnt)) {
        sel = cnt - 1;
        top = 0;
    }
    Tz__Select__SetCurrent(camp_menu_list_sel, sel, 0, -1, -1);
    Tz__Select__SetSelectTop(camp_menu_list_sel, top);  // obj_set_signed18
}
}  // namespace n0027c2f8

// 0027c3b8 (was src/tozawa/cmenu_ability.cpp)
namespace Tz { // method 0027c3b8
u32 cmability_get_item_entry(u32) asm("cmability_get_item_entry");
// Returns 1 when the camp ability entry's flag byte is 1.
/*TARGET 0027c3b8*/
u32 CmAbility_GetItemTbl(s32 index) asm("_Z13func_0027c3b8i");
u32 CmAbility_GetItemTbl(s32 index) {
    u32 result = cmability_get_item_entry((u32)index);
    result = (u32)(*(u8*)((u32)result + (s32)(6)));
    result = (u32)(result ^ 0x0001u);
    result = ((u32)result < 0x00000001u);
    return result;
}
}  // Tz

// 0027c3e0 (was src/anon/batch_w81.cpp)
namespace n0027c3e0 {
s32 func_00287bc0(void) asm("func_00287bc0");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
// 0x0026c048: definition moved into src/anon/unit_0026a900.cpp

// --- 0027c3e0
extern u8* cm_ability_work asm("cm_ability_work");
u32 func_0028b040(u32) asm("func_0028b040");
u32 func_002570a0(u32) asm("func_002570a0");
void cmability_split_type_index(u32, s32*, s32*) asm("cmability_split_type_index");
s32 ability_entry_selectable(u32) asm("ability_entry_selectable");
// Abilities page: returns whether list entry `id` can be selected in mode 16 (special
// negative ids for buttons, normal ids by their enabled flag); other modes always allow
// it.
/*TARGET 0027c3e0*/
s32 Tz__CmAbility__SelCheck(s32 id) asm("Tz__CmAbility__SelCheck");
s32 Tz__CmAbility__SelCheck(s32 id) {
    s32 m = func_00287bc0();
    u32 h = func_0028b040(camp_menu_list_sel);
    if (m == 15) return 1;
    if (m != 16) return 1;
    s32 b;
    s32 a;
    cmability_split_type_index(func_002570a0(15), &a, &b);
    if (id == -7) return 1;
    if (id == -6) return ability_entry_selectable(h);
    if ((u32)(id + 11) < 2) {
        s32 r = 0;
        if (((Tz::CmAbilityData*)cm_ability_work)->count >= 2) r = 1;
        return r;
    }
    if (id == -5) return 1;
    if (((Tz::CmAbilityData*)cm_ability_work)->entry[id].field_5 != 0 && a == 0) return ability_entry_selectable(h);
    return 0;
}
}  // namespace n0027c3e0

// 0027c4d8 (was src/anon/batch_w1587.cpp)
namespace n0027c4d8 {
extern u32 cm_config_work asm("cm_config_work");
u32 func_00103570(void) asm("func_00103570");
u8* func_001063f0(u32, u32) asm("func_001063f0");
/*TARGET 0027c4d8*/
// 0x0025ee58: definition moved into src/anon/unit_0025da20.cpp

void Tz__CmConfig__Init(void) asm("Tz__CmConfig__Init");
// 0x0025ee58: definition moved into src/anon/unit_0025da20.cpp

void Tz__CmConfig__Init(void) { cm_config_work = (u32)func_001063f0(10, func_00103570()); }
}  // namespace n0027c4d8

// 0027c508 (was src/anon/tiny_auto80_queue.cpp)
namespace n0027c508 {
u32 func_00106450(...) asm("func_00106450");
// Config menu exit: frees its work memory.
/*TARGET 0027c508*/
void Tz__CmConfig__Exit(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z18Tz__CmConfig__Exitjjjjjjjj");
void Tz__CmConfig__Exit(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {  // release_global_slots
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15, r16;
    r15 = SR_0035f234;
    r4 = r15;
    if (r15 != 0u) {
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106450)(r4, r5, r6, r7, r8, r9, r10, r11);
        SR_0035f234 = 0u;
    }
}
}  // namespace n0027c508

// 0027c540 (was src/anon/tiny_auto80_queue.cpp)
namespace n0027c540 {
u32 Tz__CmConfig__FadeOutAll(...) asm("Tz__CmConfig__FadeOutAll");
u32 func_00287bc0(...) asm("func_00287bc0");
/*TARGET 0027c540*/
u32 cmconfig_fade_out_in_mode36(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z27cmconfig_fade_out_in_mode36jjjjjjjj");
u32 cmconfig_fade_out_in_mode36(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())func_00287bc0)();
    if (r2 != 36u) return r2;
    return ((u32(*)())Tz__CmConfig__FadeOutAll)();
}
}  // namespace n0027c540

// 0027c570 (was src/tozawa/cmenu_tutorial.cpp)
namespace Tz { // method 0027c570
u32 cmconfig_leave_list(...) asm("cmconfig_leave_list");
u32 func_00287bc0(...) asm("func_00287bc0");
// Leaves the camp tutorial list when that page is the current mode.
/*TARGET 0027c570*/
u32 CmTutorial_LeaveAll() asm("_Z13func_0027c570v");
u32 CmTutorial_LeaveAll() {
    u32 result = func_00287bc0();
    if (result != 36u) {
        return result;
    }
    return cmconfig_leave_list();
}
}  // Tz

// 0027c5a0 (was src/anon/batch_w92.cpp)
namespace n0027c5a0 {
u32 func_00257770(void) asm("func_00257770");
void Tz__SelHist__Create(s32, s32, s32) asm("Tz__SelHist__Create");
void Tz__CmConfig__GetConfig(void) asm("Tz__CmConfig__GetConfig");
void Tz__CmConfig__CreateList(void) asm("Tz__CmConfig__CreateList");
s32 func_00257070(s32) asm("func_00257070");
s32 func_00257088(s32) asm("func_00257088");
void Tz__Select__SetCurrent(u32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void Tz__Select__SetSelectTop(u32, s32) asm("Tz__Select__SetSelectTop");
// obj_set_signed18
void Tz__Select__SetSelectMax(u32, s32) asm("Tz__Select__SetSelectMax");
// obj_set_field22_from_arg
void Tz__Select__SetPageMode(u32, s32) asm("Tz__Select__SetPageMode");
// obj_set_flag39_bits3000
void set_field28_half(u32, s32) asm("set_field28_half");
// set_field28_half
u8* func_0023f1b0(u32) asm("func_0023f1b0");
u32 func_0023c4b8(u8*, u32) asm("func_0023c4b8");
u32 func_00236ca8(u32, u32) asm("func_00236ca8");
u32 func_002570f0(void) asm("func_002570f0");
void Tz__ScrollBar__Create(u32, u32, u32, u32, u32, s32, s32, u32, s32) asm("Tz__ScrollBar__Create");
void func_0028af28(u32, s32) asm("func_0028af28");
u32 func_0028b040(u32) asm("func_0028b040");
void cmconfig_update_enable_button(u32) asm("cmconfig_update_enable_button");
void Tz__CmConfig__UpdateList(void) asm("Tz__CmConfig__UpdateList");
void func_00287cc0(s32) asm("func_00287cc0");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u32 camp_menu_lay asm("camp_menu_lay");
extern u32 camp_menu_scroll_bar asm("camp_menu_scroll_bar");
extern u32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern u32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern u32 tz_menu_priority asm("tz_menu_priority");
// Config page set-up: reads the current config, builds the 10-row list with cursor and
// scroll position, creates the scroll bar, updates the buttons and list.
/*TARGET 0027c5a0*/
void Tz__CmConfig__Setup(void) asm("Tz__CmConfig__Setup");
void Tz__CmConfig__Setup(void) {
    u32 a = func_00257770();
    Tz__SelHist__Create(0, -1, 0);
    Tz__CmConfig__GetConfig();
    Tz__CmConfig__CreateList();
    Tz__Select__SetCurrent(camp_menu_list_sel, func_00257070(36), 0, -1, -1);
    Tz__Select__SetSelectTop(camp_menu_list_sel, func_00257088(36));  // obj_set_signed18
    Tz__Select__SetSelectMax(camp_menu_list_sel, 10);  // obj_set_field22_from_arg
    Tz__Select__SetPageMode(camp_menu_list_sel, 1);  // obj_set_flag39_bits3000
    set_field28_half(camp_menu_list_sel, 9);  // set_field28_half
    u32 b = func_0023c4b8(func_0023f1b0(camp_menu_lay), camp_menu_lay_unit_image);
    u32 c = func_00236ca8(((YiLayout259*)func_0023f1b0(camp_menu_lay))->image_freeze, camp_menu_lay_unit_seq);
    u32 d = tz_menu_priority;
    Tz__ScrollBar__Create(camp_menu_scroll_bar, d, b, c, func_002570f0(), 10, 9, a, 0);
    func_0028af28(camp_menu_list_sel, 16);
    cmconfig_update_enable_button(func_0028b040(camp_menu_list_sel));
    Tz__CmConfig__UpdateList();
    func_00287cc0(0);
}
}  // namespace n0027c5a0

// .rodata tables of this file (0x373df4-0x373e70), read by other functions as extern D_.
extern const u32 R_00373df4[1] asm("D_00373df4") __attribute__((aligned(4))) = { 0x10d };
extern const u32 R_00373df8[1] asm("D_00373df8") __attribute__((aligned(4))) = { 0x10f };
extern const u32 R_00373dfc[1] asm("D_00373dfc") __attribute__((aligned(4))) = { 0x32 };
extern const u32 R_00373e00[1] asm("D_00373e00") __attribute__((aligned(4))) = { 0x31 };
extern const u32 R_00373e04[9] asm("D_00373e04") __attribute__((aligned(4))) = { 0xbb8b, 0xbb8c, 0x0, 0x8b0089, 0x96008f, 0xfc00f8, 0x1090106, 0x1160114, 0x11b0118 };
extern const u32 R_00373e28[2] asm("D_00373e28") __attribute__((aligned(4))) = { 0xb2efb2ee, 0xb2edb2f0 };
extern const u32 R_00373e30[8] asm("cm_ability_type_table") __attribute__((aligned(4))) = { 0x9b0099, 0xab009a, 0xac00ad, 0xb600b4, 0xcf00b5, 0xd000d1, 0xb300a1, 0xd800bc };
extern const u32 R_00373e50[4] asm("D_00373e50") __attribute__((aligned(4))) = { 0xaf009d, 0xd300b8, 0xae009c, 0xd200b7 };
extern const u32 R_00373e60[2] asm("D_00373e60") __attribute__((aligned(4))) = { 0xb627b629, 0x0 };
extern const u32 R_00373e68[2] asm("D_00373e68") __attribute__((aligned(4))) = { 0xb628b62a, 0x0 };

// 0027c700 (was src/anon/batch_wcx2.cpp)
namespace n0027c700 {
// --------------------
extern s32 D_0035f01c_27c asm("camp_menu_list_sel");
s32 func_00289380_x9988(s32) asm("select_update_input");
s32 func_00287cd0() asm("func_00287cd0");
s32 func_00287c10() asm("func_00287c10");
s32 cmconfig_is_exist_list() asm("cmconfig_is_exist_list");
s32 Tz__SelHist__isExist(s32) asm("Tz__SelHist__isExist");
s32 func_00289310_x9993(s32) asm("func_00289310");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void cmconfig_leave_list() asm("cmconfig_leave_list");
void func_00287c30() asm("func_00287c30");
void func_0028af18_x9997(s32, s32) asm("func_0028af18");
void func_0028f7e8(s32) asm("func_0028f7e8");
void Tz__CmTop__SetupTop() asm("Tz__CmTop__SetupTop");
s32 func_0027d408() asm("func_0027d408");
void cmconfig_set_list_seq_234() asm("cmconfig_set_list_seq_234");
void func_0028ab20_x10002(s32) asm("func_0028ab20");
void func_0028fa98(s32) asm("func_0028fa98");
void func_00287c90(s32) asm("func_00287c90");
void cmconfig_update_help_mess() asm("cmconfig_update_help_mess");
void Tz__CmConfig__UpdateActive() asm("Tz__CmConfig__UpdateActive");
void func_0028afa8_x10007(s32) asm("func_0028afa8");
void func_0027d9e8() asm("func_0027d9e8");
s32 func_00287df0_27c(s32, s32, s32, void (*)(), s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void Tz__CmConfig__ChgConfig(s32) asm("Tz__CmConfig__ChgConfig");
void Tz__CmConfig__UpdateList() asm("Tz__CmConfig__UpdateList");
void Tz__CmConfig__SetConfig() asm("Tz__CmConfig__SetConfig");
void func_0013a460() asm("func_0013a460");
void func_00287da0() asm("func_00287da0");
s32 func_002891e8_x10016(s32) asm("func_002891e8");
s32 func_0028b038_x10017(s32) asm("func_0028b038");
void func_00257050_x10018(s32, s32, s32) asm("func_00257050");
void Tz__CMenuHelp__FadeOut() asm("Tz__CMenuHelp__FadeOut");
void func_00256e80() asm("func_00256e80");
void Tz__SelHist__FadeOut(s32) asm("Tz__SelHist__FadeOut");
void Tz__CmConfig__FadeOutAll() asm("Tz__CmConfig__FadeOutAll");
void func_00287c00(s32) asm("func_00287c00");
s32 func_00288040() asm("func_00288040");
void global_zero_4dwords() asm("global_zero_4dwords");
// Per-frame control of the Config page: moves the cursor, changes the chosen
// setting and goes back to the pause menu top.
/*TARGET 0027c700*/
void Tz__CmConfig__Ctrl() asm("Tz__CmConfig__Ctrl");
void Tz__CmConfig__Ctrl() {
    s32 r = func_00289380_x9988(D_0035f01c_27c);
    s32 a = func_00287cd0();
    if (a == 2) {
        s32 st = func_00287c10();
        if (!cmconfig_is_exist_list() && !Tz__SelHist__isExist(0)) goto idle;
        if (r != -1 || func_00289310_x9993(D_0035f01c_27c)) {
            menu_pad_mask_add(0);
            cmconfig_leave_list();
        }
        return;
    idle:
        func_00287c30();
        func_0028af18_x9997(D_0035f01c_27c, 115);
        if (st) return;
        func_0028f7e8(0);
        Tz__CmTop__SetupTop();
        return;
    }
    if (r != -1 || func_00289310_x9993(D_0035f01c_27c)) {
        if (!func_0027d408()) {
            cmconfig_set_list_seq_234();
            func_0028ab20_x10002(D_0035f01c_27c);
            func_0028fa98(-1);
        }
    }
    if (!a && func_0027d408()) {
        func_00287c90(1);
        cmconfig_update_help_mess();
        Tz__CmConfig__UpdateActive();
    }
    func_0028afa8_x10007(D_0035f01c_27c);
    if (!func_00242848(func_00287df0_27c(r, func_00289310_x9993(D_0035f01c_27c), 1, func_0027d9e8, 1))) {
        switch (r) {
        case -4: {
            Tz__CmConfig__SetConfig();
            func_0013a460();
            func_00287da0();
            s32 n = func_002891e8_x10016(D_0035f01c_27c);
            func_00257050_x10018(36, n, func_0028b038_x10017(D_0035f01c_27c));
            break;
        }
        case -11: case -10: case -9: case -8: case -7: case -6: case -5: case -3: case -1:
            break;
        case -13: case -12:
            Tz__CmConfig__ChgConfig(r == -12);
            Tz__CmConfig__UpdateList();
            cmconfig_update_help_mess();
            break;
        case -2: {
            Tz__CmConfig__SetConfig();
            func_0013a460();
            Tz__CMenuHelp__FadeOut();
            func_00256e80();
            Tz__SelHist__FadeOut(0);
            Tz__CmConfig__FadeOutAll();
            func_00287c90(1);
            func_00287c00(0);
            s32 n = func_002891e8_x10016(D_0035f01c_27c);
            func_00257050_x10018(36, n, func_0028b038_x10017(D_0035f01c_27c));
            break;
        }
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n0027c700

// 0027c9a8 (was src/anon/batch_wcx2.cpp)
namespace n0027c9a8 {
// --------------------
extern s8* cm_config_work asm("cm_config_work");
s32 func_00242b58() asm("func_00242b58");
s32 func_00242bd0() asm("func_00242bd0");
s32 Tz__Config__isCameraVRev() asm("Tz__Config__isCameraVRev");
s32 Tz__Config__isCameraHRev() asm("Tz__Config__isCameraHRev");
s32 Tz__Config__GetSummonEffect() asm("Tz__Config__GetSummonEffect");
s32 func_00242ae8() asm("func_00242ae8");
s32 func_00242a00() asm("func_00242a00");
s32 config_get_sound_mode() asm("config_get_sound_mode");
s32 func_00242c70() asm("func_00242c70");
s32 func_001058e8_x9950() asm("func_001058e8");
s8 func_00105868(s32) asm("func_00105868");
// Reads the current game config into the camp menu Config page's work (camera, right
// stick, invert axes, summon effects, sound and so on).
/*TARGET 0027c9a8*/
void Tz__CmConfig__GetConfig() asm("Tz__CmConfig__GetConfig");
void Tz__CmConfig__GetConfig() {
    s32 i;
    for (i = 0; i < 10; i++) {
        switch (i) {
        case 0: cm_config_work[i] = func_00242b58() == 0; break;
        case 1: cm_config_work[i] = func_00242bd0() == 0; break;
        case 2: cm_config_work[i] = Tz__Config__isCameraVRev() != 0; break;
        case 3: cm_config_work[i] = Tz__Config__isCameraHRev() != 0; break;
        case 4: {
            s32 v = Tz__Config__GetSummonEffect();
            if (v == 0) cm_config_work[i] = 2;
            else if (v == 2) cm_config_work[i] = 0;
            else cm_config_work[i] = 1;
            break;
        }
        case 5: cm_config_work[i] = func_00242ae8() == 0; break;
        case 6: cm_config_work[i] = func_00242a00() == 0; break;
        case 7: {
            s32 v = config_get_sound_mode();
            if (v == 0) cm_config_work[i] = 2;
            else if (v == 2) cm_config_work[i] = 1;
            else cm_config_work[i] = 0;
            break;
        }
        case 8: cm_config_work[i] = func_00242c70() == 0; break;
        case 9: {
            s8* p = &cm_config_work[i];
            *p = func_00105868(func_001058e8_x9950());
            break;
        }
        }
    }
}
}  // namespace n0027c9a8

// 0027cb48 (was src/anon/batch_wcx2.cpp)
namespace n0027cb48 {
// --------------------
extern s8* cm_config_work asm("cm_config_work");
void Tz__Config__SetCameraAuto(s32) asm("Tz__Config__SetCameraAuto");
void Tz__Config__SetRightStickCamera(s32) asm("Tz__Config__SetRightStickCamera");
void Tz__Config__SetCameraVRev(s32) asm("Tz__Config__SetCameraVRev");
void Tz__Config__SetCameraHRev(s32) asm("Tz__Config__SetCameraHRev");
void Tz__Config__SetSummonEffect(s32) asm("Tz__Config__SetSummonEffect");
void Tz__Config__SetNaviMode(s32) asm("Tz__Config__SetNaviMode");
void Tz__Config__SetVibration(s32) asm("Tz__Config__SetVibration");
void config_set_sound_mode(s32) asm("config_set_sound_mode");
void Tz__Config__SetCommandKH2(s32) asm("Tz__Config__SetCommandKH2");
// Applies the settings chosen on the camp menu Config page to the game config (camera,
// right stick, invert axes, summon effects, navigation, vibration, sound and so on).
/*TARGET 0027cb48*/
void Tz__CmConfig__SetConfig() asm("Tz__CmConfig__SetConfig");
void Tz__CmConfig__SetConfig() {
    s32 i;
    for (i = 0; i < 10; i++) {
        switch (i) {
        case 0: Tz__Config__SetCameraAuto(cm_config_work[i] == 0); break;
        case 1: Tz__Config__SetRightStickCamera(cm_config_work[i] == 0); break;
        case 2: Tz__Config__SetCameraVRev(cm_config_work[i] == 1); break;
        case 3: Tz__Config__SetCameraHRev(cm_config_work[i] == 1); break;
        case 4: {
            s8 t = cm_config_work[i];
            s32 v;
            if (t == 2) v = 0;
            else if (t == 0) v = 2;
            else v = 1;
            Tz__Config__SetSummonEffect(v);
            break;
        }
        case 5: Tz__Config__SetNaviMode(cm_config_work[i] == 0); break;
        case 6: Tz__Config__SetVibration(cm_config_work[i] == 0); break;
        case 7: {
            s8 t = cm_config_work[i];
            s32 v;
            if (t == 2) v = 0;
            else if (t == 1) v = 2;
            else v = 1;
            config_set_sound_mode(v);
            break;
        }
        case 8: Tz__Config__SetCommandKH2(cm_config_work[i] == 0); break;
        case 9: break;
        }
    }
}
}  // namespace n0027cb48

