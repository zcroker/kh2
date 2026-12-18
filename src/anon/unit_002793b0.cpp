/*
 * System overview: the Abilities page of the camp menu (Tz::CmAbility).
 * What it does in the game: builds the ability lists shown for a party member, a Drive form, the
 *   equipped weapon or an ally's AI abilities, sorts them, adds up the AP cost of the equipped
 *   abilities and builds and refreshes the member list at the top of the page.
 * Main functions: Tz::CmAbility::GetFormAbilityInfo, GetWeaponAbilityInfo, GetFriendAbilityAI,
 *   SortAbilityInfo, CalcEquipAp, CreateTopList, UpdateTopList.
 * Globals: cm_ability_work, cm_top_party_info, camp_menu_list_sel, camp_menu_lay.
 * Connections: YS::ITEM_TABLE, YS::SAVERAM_BATTLE and Tz::CmCustom.
 */
// Linked unit 0x002793b0-0x00279ec8 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include <stdarg.h>
#include "../tozawa/menu_sound.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../harata/libdk/sprite.hpp"
#include "unit_0027a6d8_structs.hpp"   // CmPartyInfo27 (func_00281180)

// 002793b0 (was src/anon/batch_w3780_gnsamam.c)
namespace n002793b0 {
u8* func_002859a0(void) asm("func_002859a0");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_0028b040(s32) asm("func_0028b040");
s32 func_002570a0(s32) asm("func_002570a0");
void cmability_split_type_index(s32, s32*, s32*) asm("cmability_split_type_index");
s32 func_001058e8(void) asm("func_001058e8");
u8* YS__SAVERAM_BATTLE__get_formram(s32, s32) asm("YS__SAVERAM_BATTLE__get_formram");
u8* YS__ITEM_TABLE__Get(u16) asm("YS__ITEM_TABLE__Get");
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
typedef struct Ent { u16 id; s8 on; s8 slot; s8 col; s8 x11; s8 x12; s8 kind; } Ent;
typedef struct Tbl { s16 mask; u8 pad[5]; s8 n; u8 pad2[4]; Ent e[1]; } Tbl;
extern Tbl* cm_ability_work asm("cm_ability_work");
typedef struct Rows { u8 pad[0x5F0]; u16 r[1][48]; } Rows;
// Builds the ability list of a Drive form for the camp menu Abilities page: reads the
// form's saved data and looks up each ability in the item table.
/*TARGET 002793b0*/
void Tz__CmAbility__GetFormAbilityInfo(void) asm("Tz__CmAbility__GetFormAbilityInfo");
void Tz__CmAbility__GetFormAbilityInfo(void) {
    u8* base = func_002859a0();
    s32 h;
    if (func_00287bc0() == 15) h = func_0028b040(camp_menu_list_sel);
    else h = func_002570a0(15);
    s32 r0, r1;
    cmability_split_type_index(h, &r0, &r1);
    if (r0 != 1) return;
    s32 sel = -1;
    s32 c = 0;
    s32 i;
    s16 mask = cm_ability_work->mask;
    for (i = 0; i < 16; i++) {
        u8 b = (mask >> i) & 1;
        if (b) {
            if (r1 == c) { sel = i; break; }
            c++;
        }
    }
    u8* p = YS__SAVERAM_BATTLE__get_formram(func_001058e8() + 0x24F0, sel);
    s32 idx = sel - 1;
    if (sel != 7) idx = sel;
    s32 row = idx - 1;
    Rows* rb = (Rows*)((u8*)(row * 96 + (u32)base));
    c = cm_ability_work->n;
    for (i = 0; i < 24; i++) {
        if (((u16*)(p + 8))[i] & 0x7FFF) {
            cm_ability_work->e[c].id = ((u16*)(p + 8))[i] & 0x7FFF;
            cm_ability_work->e[c].on = ((u16*)(p + 8))[i] >> 15;
            cm_ability_work->e[c].slot = i;
            switch (YS__ITEM_TABLE__Get(cm_ability_work->e[c].id)[6]) {
            case 0: cm_ability_work->e[c].col = 2; break;
            case 1: case 2: cm_ability_work->e[c].col = 0; break;
            case 3: cm_ability_work->e[c].col = 1; break;
            }
            cm_ability_work->e[c].x11 = 0;
            cm_ability_work->e[c].x12 = -1;
            s32 k;
            for (k = 0; k < 48; k++) {
                if (rb->r[0][k] == cm_ability_work->e[c].id) break;
            }
            {s32 m; cm_ability_work->e[c].kind = k < 48 ? (m = -128, m = k | m, m) : -1;}
            c++;
        }
    }
    cm_ability_work->n = c;
}
}  // namespace n002793b0

// 00279620 (was src/anon/batch_w2500.cpp)
namespace n00279620 {
struct Ent { u16 id; u8 a; s8 b; u8 c; u8 d; u8 e; s8 f; };
struct Tbl { s16 mask; u8 p2[5]; s8 count; u8 p8[4]; Ent ent[1]; };
struct Item { u16 x; u16 next; };
struct Sub { u16 id; };
union TblP { Tbl* p; s16 h; };
struct Obj { u8 pad[580]; Sub* sub; };
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_0028b040(s32) asm("func_0028b040");
s32 func_002570a0(s32) asm("func_002570a0");
void cmability_split_type_index(s32, s32*, s32*) asm("cmability_split_type_index");
Obj* func_00281180(s32, s32) asm("func_00281180");
s32 YS__ITEM_TABLE__Get(s32) asm("YS__ITEM_TABLE__Get");
Item* YS__ITEM_TABLE__get_param(s32) asm("YS__ITEM_TABLE__get_param");
s32 func_00281388(s32) asm("func_00281388");
s32 func_002814b0(s32) asm("func_002814b0");
extern s32 cm_top_party_info asm("cm_top_party_info");
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern TblP cm_ability_work asm("cm_ability_work");
static inline void addEnt(s32 n, s32 id) {
    cm_ability_work.p->ent[n].id = id;
    cm_ability_work.p->ent[n].a = 1;
    cm_ability_work.p->ent[n].b = -1;
    cm_ability_work.p->ent[n].c = 3;
    cm_ability_work.p->ent[n].d = 0;
    cm_ability_work.p->ent[n].f = -1;
}
// Collects the abilities that come with the currently selected weapon (keyblade or
// staff/shield) and adds them as entries to the ability list on the camp menu Abilities
// page.
/*TARGET 00279620*/
void Tz__CmAbility__GetWeaponAbilityInfo(void) asm("Tz__CmAbility__GetWeaponAbilityInfo");
void Tz__CmAbility__GetWeaponAbilityInfo(void) {
    s32 kind;
    s32 idx;
    s32 h;
    s32 c;
    if ((c = func_00287bc0()) == 15) h = func_0028b040(camp_menu_list_sel);
    else h = func_002570a0(15);
    cmability_split_type_index(h, &kind, &idx);
    Obj* o = func_00281180(cm_top_party_info, kind ? 0 : idx);
    s32 n = cm_ability_work.p->count;
    s32 it = YS__ITEM_TABLE__Get(o->sub->id);
    if (YS__ITEM_TABLE__get_param(it)->next) {
        it = YS__ITEM_TABLE__get_param(it)->next;
        YS__ITEM_TABLE__Get(it);
        addEnt(n, it);
        n++;
    }
    if (kind == 1) {
        s32 sel = -1;
        c = 0;
        s32 j;
        for (j = 0; j < 16; j++) {
            bool off = !((cm_ability_work.p->mask >> j) & 1);
            if ((u8)off) continue;
            if (c == idx) { sel = j; break; }
            c++;
        }
        if (func_00281388(sel)) {
            it = YS__ITEM_TABLE__Get(func_002814b0(sel));
            if (YS__ITEM_TABLE__get_param(it)->next) {
                it = YS__ITEM_TABLE__get_param(it)->next;
                YS__ITEM_TABLE__Get(it);
                addEnt(n, it);
                n++;
            }
        }
    }
    cm_ability_work.p->count = n;
}
}  // namespace n00279620

// 00279860 (was src/anon/batch_w8018.c)
namespace n00279860 {
extern u8* cm_ability_work asm("cm_ability_work");
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s32 cm_top_party_info asm("cm_top_party_info");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_0028b040(s32) asm("func_0028b040");
s32 func_002570a0(s32) asm("func_002570a0");
void cmability_split_type_index(s32, s32*, s32*) asm("cmability_split_type_index");
u8* func_00281180(s32, s32) asm("func_00281180");
u8* YS__ITEM_TABLE__Get(u16) asm("YS__ITEM_TABLE__Get");
s32 kn__FriendSaveRam__item2index(u16) asm("kn__FriendSaveRam__item2index");
struct FriendSaveV { u8 p0[0xf5]; u8 f_f5; };
// Builds the list of AI abilities of the selected party member on the camp menu
// Abilities page from its item table.
/*TARGET 00279860*/
void Tz__CmAbility__GetFriendAbilityAI(void) asm("Tz__CmAbility__GetFriendAbilityAI");
void Tz__CmAbility__GetFriendAbilityAI(void) {
    s32 i;
    s32 v;
    s32 a, b;
    s32 k;
    s32 r;
    for (i = 0; i < (s8)cm_ability_work[7]; i++) {
        ((n002793b0::Tbl*)cm_ability_work)->e[i].x12 = 0xff;
    }
    if (func_00287bc0() == 15) {
        v = func_0028b040(camp_menu_list_sel);
    } else {
        v = func_002570a0(15);
    }
    cmability_split_type_index(v, &a, &b);
    k = 0;
    if (a == 0) k = b;
    if (k != 0) {
        s32 base = ((CmPartyInfo27*)func_00281180(cm_top_party_info, k))->member_rec;
        for (i = 0; i < (s8)cm_ability_work[7]; i++) {
            if (YS__ITEM_TABLE__Get(((n002793b0::Tbl*)cm_ability_work)->e[i].id)[6] == 2) {
                v = kn__FriendSaveRam__item2index(((n002793b0::Tbl*)cm_ability_work)->e[i].id);
                ((n002793b0::Tbl*)cm_ability_work)->e[i].x12 = ((FriendSaveV*)(v + base))->f_f5;
            }
        }
    }
}
}  // namespace n00279860

// 002799b0 (was src/anon/batch_w1589.cpp)
namespace n002799b0 {
struct W1589En { u8 x[2]; s8 a; u8 y[2]; s8 b; u8 z[2]; };
struct W1589S { u8 pad[4]; u16 h4; u8 pad6; s8 n; u8 p8[4]; W1589En e[1]; };
/* union with a u16 member: the original reloads the pointer after each u16 store */
union W1589G { W1589S* p; void* v; u16 h; s8 c; };
extern W1589G cm_ability_work asm("cm_ability_work");
// Ability menu: adds up the AP cost of all equipped abilities.
/*TARGET 002799b0*/
void Tz__CmAbility__CalcEquipAp(void) asm("Tz__CmAbility__CalcEquipAp");
void Tz__CmAbility__CalcEquipAp(void)
{
    s32 i;
    cm_ability_work.p->h4 = 0;
    for (i = 0; i < cm_ability_work.p->n; i++) {
        W1589S* p = cm_ability_work.p;
        if (p->e[i].a) p->h4 += p->e[i].b;
    }
}
}  // namespace n002799b0

// 00279a10 (was src/anon/batch_wcx2.cpp)
namespace n00279a10 {
// 0x001169e8: definition moved into src/anon/unit_00114a90.cpp

// --------------------
// Sort the slot list by kind, then by the order the ids appear in the 0x13-type entry list.
struct Item279a10 { u16 id; u8 b2; u8 b3; s8 kind; u8 pad[3]; };
struct Mgr279a10 { u8 pad[7]; s8 count; u8 pad2[4]; Item279a10 items[1]; };
struct Ent279a10 { u16 id; u8 type; };
union MgrP279a10 { Mgr279a10* p; u32 u; u8 c; };
extern MgrP279a10 cm_ability_work asm("cm_ability_work");
Ent279a10* func_001a8110_x13535(Ent279a10* p) asm("func_001a8110");
// Sorts the ability list on the camp menu Abilities page, probably by ability kind and
// id.
/*TARGET 00279a10*/
void Tz__CmAbility__SortAbilityInfo(void) asm("Tz__CmAbility__SortAbilityInfo");
void Tz__CmAbility__SortAbilityInfo(void)
{
    s16 order[80];
    Item279a10 t;
    Ent279a10* p;
    s32 i, j, n;
    s16 o;

    p = 0;
    if (cm_ability_work.p->count == 0) return;
    for (i = 0; i < cm_ability_work.p->count; i++) order[i] = -1;
    for (i = 0; i < cm_ability_work.p->count; i++) {
        for (j = i + 1; j < cm_ability_work.p->count; j++) {
            if (cm_ability_work.p->items[i].kind > cm_ability_work.p->items[j].kind) {
                t = cm_ability_work.p->items[i];
                cm_ability_work.p->items[i] = cm_ability_work.p->items[j];
                cm_ability_work.p->items[j] = t;
            }
        }
    }
    n = 0;
    for (;;) {
        p = func_001a8110_x13535(p);
        if (p == 0) break;
        if (p->type == 19) {
            for (i = 0; i < cm_ability_work.p->count; i++) {
                if (cm_ability_work.p->items[i].id == p->id) order[i] = n;
            }
        }
        n++;
    }
    for (i = 0; i < cm_ability_work.p->count; i++) {
        if (cm_ability_work.p->items[i].kind == 3) continue;
        for (j = i + 1; j < cm_ability_work.p->count; j++) {
            if (cm_ability_work.p->items[i].kind != cm_ability_work.p->items[j].kind) break;
            if (order[i] > order[j]) {
                t = cm_ability_work.p->items[i];
                cm_ability_work.p->items[i] = cm_ability_work.p->items[j];
                cm_ability_work.p->items[j] = t;
                o = order[i];
                order[i] = order[j];
                order[j] = o;
            }
        }
    }
}
}  // namespace n00279a10

// 00279cd8 (was src/anon/perm_00279cd8.cpp)
namespace n00279cd8 {
typedef unsigned char u8;
typedef signed int s32;
extern s32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern s32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern s32 D_0035ef6c asm("D_0035ef6c");
extern s32 camp_menu_lay asm("camp_menu_lay");
u8 *func_00257770(void) asm("func_00257770");
void dk_obj2d_is_registered(void *) asm("dk_obj2d_is_registered");
void func_0028d8c0(void *, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void func_0028d980(void *, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d980");
s32 func_0023aa98(void *) asm("func_0023aa98");
s32 func_0023aa78(void *) asm("func_0023aa78");
s32 func_0023aa18(void *) asm("func_0023aa18");
s32 func_0023aa38(void *) asm("func_0023aa38");
void func_00138c10(void *, s32) asm("func_00138c10");
void func_00138c68(void *, s32, s32) asm("func_00138c68");
void func_0028dcc0(void *, void *) asm("func_0028dcc0");
void func_00139688(void *) asm("func_00139688");
void func_00139620(void *) asm("func_00139620");
void func_001395f8(void *) asm("func_001395f8");
s32 func_00257140(s32) asm("func_00257140");
void dk__Obj2D__hideGroup(s32) asm("dk__Obj2D__hideGroup");
// Builds the member list at the top of the camp menu Abilities page with each member's
// name and picture.
/*TARGET 00279cd8*/
void Tz__CmAbility__CreateTopList(void) asm("Tz__CmAbility__CreateTopList");
void Tz__CmAbility__CreateTopList(void)
{
  int new_var;
  s32 i = 0;
  u8 *base = func_00257770();
  dk_obj2d_is_registered(base);
  u8 *p = base;
  func_0028d8c0(base, 30013, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 140, 141, 100);
  do
  {
    u8 *a = p + 13840;
    u8 *q = p + 13864;
    u8 *b = p + 3376;
    new_var = 1;
    func_0028d980(a, 30014, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 150, -new_var, -new_var, 100);
    s32 w = func_0023aa98(q);
    s32 h = func_0023aa78(q);
    s32 x = func_0023aa18(q);
    s32 y = func_0023aa38(q);
    func_00138c10(a, D_0035ef6c);
    func_00138c68(a, (i % 2) * w, (i / 2) * h);
    i++;
    func_0028dcc0(a, base);
    func_00139688(a);
    func_00139620(a);
    func_0028d980(b, 30015, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, func_00257140(0), -new_var, -new_var, 100);
    func_0028dcc0(b, a);
    func_00138c68(b, x, y);
    func_00139620(b);
    func_001395f8(b);
    *((s32 *) (p + 3808)) = new_var;
    p += 436;
  }
  while (i < 20);
  if (p || camp_menu_lay)
  {
    dk__Obj2D__hideGroup(100);
  }
  else
  {
    dk__Obj2D__hideGroup(100);
  }
}
}  // namespace n00279cd8


// 00279ec8 (was src/anon/asm_00279ec8.s, whole asm until 2026-11-19)
namespace n00279ec8 {
u8* func_00257770(void) asm("func_00257770");
void Tz__CmAbility__GetAbilityInfo(void) asm("Tz__CmAbility__GetAbilityInfo");
void dk__Obj2D__hideGroup(s32) asm("dk__Obj2D__hideGroup");
void func_00139858(s32) asm("func_00139858");
void func_00138c10(s32, s32) asm("func_00138c10");
s32 func_00259618(u16, s32, s32) asm("func_00259618");
s32 func_002595b8(s32, s32, s32) asm("func_002595b8");
s32 func_00257140(s32) asm("func_00257140");
u8* Tz__CmCustom__GetFriendInfo(s32, s32) asm("Tz__CmCustom__GetFriendInfo");
struct Ent { u16 id; s8 on; u8 p0; s8 col; u8 p1; s8 kind; u8 p2; };
struct Tbl { u8 pad[7]; s8 n; u8 pad2[4]; Ent e[1]; };
extern Tbl* cm_ability_work asm("cm_ability_work");
extern s32 D_0035ef6c asm("D_0035ef6c");
extern s16 D_00373e10[] asm("D_00373e10");

static inline s32 colOf(s32 c) { return D_00373e10[c]; }
static inline u8 k4(s32 k) { return Tz__CmCustom__GetFriendInfo(4, k)[4]; }
// Refreshes the member list at the top of the camp menu Abilities page: reads each
// member's ability info, sets names, colours and AP numbers.
/*TARGET 00279ec8*/
void Tz__CmAbility__UpdateTopList(void) asm("Tz__CmAbility__UpdateTopList");
void Tz__CmAbility__UpdateTopList(void) {
    s32 o;
    s32 r = 0;
    u8* b = func_00257770();
    Tz__CmAbility__GetAbilityInfo();
    if (cm_ability_work->n == 0) dk__Obj2D__hideGroup(100);
    else func_00139858(100);
    for (s32 j = 0; j < 20; j++) {
        o = (s32)(b + j * 0x1B4 + 0x3610);
        func_00138c10(o, D_0035ef6c);
        ((DkSpriteMessage*)o)->text = 0;
        o = (s32)(b + j * 0x1B4 + 0xD30);
        func_00138c10(o, D_0035ef6c);
        ((DkSpriteMessage*)o)->text = 0;
    }
    s32 n = cm_ability_work->n;
    s32 i = 20;
    if (n == 0) return;
    s32 lim = n;
    if (n > 20) lim = i;
    s32 cnt = 0;
    for (i = 0; i < cm_ability_work->n && cnt < lim; i++) {
        if (cm_ability_work->e[i].on) {
            o = (s32)(b + cnt * 0x1B4 + 0x3610);
            r = colOf(cm_ability_work->e[i].col);
            func_00138c10(o, r);
            r = func_00259618(cm_ability_work->e[i].id, (s32)(b + 0xAE10 + cnt * 32), 1);
            ((DkSpriteMessage*)o)->text = r;
            if (cm_ability_work->e[i].kind >= 0 && cm_ability_work->e[i].on) {
                o = (s32)(b + cnt * 0x1B4 + 0xD30);
                func_00138c10(o, func_00257140(0));
                r = k4(cm_ability_work->e[i].kind);
                r = func_002595b8(r, (s32)(b + 0xB110 + cnt * 4), 1);
                ((DkSpriteMessage*)o)->text = r;
            }
            cnt++;
        }
    }
    if (cnt == 0) dk__Obj2D__hideGroup(100);
}
}  // namespace n00279ec8
