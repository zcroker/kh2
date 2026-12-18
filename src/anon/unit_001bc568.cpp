/*
 * System overview: the command menu's logic (what entries exist and what choosing them does).
 * What it does in the game: builds Sora's command menu (Magic, Items, Drive, Summon,
 * Limit, form and Genie entries, shortcuts), moves the cursor, decides a command, lets scripts
 * override the top command (reaction-style special commands) and close submenus. It also holds
 * treasure prize boxes (appear, open, drop items) and per-part colour work.
 * Main classes: YS::COMMAND_SLOT (set, CanDrive); YS::COMMAND_MENU (make/make_by_table/add/exec/
 * exec_shortcut/set_cursor/check_close); YS::PLAYER_COMMAND (open/close/exec/decide/override/
 * force_override/set_special_command/hide/is_disable_item); YS::FIELD_COMMAND (init_field/
 * init_area/collect_magic/make_item/make_form/make_limit_menu/make_shortcut/make_changein/
 * make_genie_form/rebuild_menu); YS::PRIZEBOX, YS::ACTION_PRIZEBOX(_GET); YS::PARTS_COLOR.
 * Connections: YS::COMMAND_ELEM, YS::OBJ, YS::MUTEX, YS::SACRIFICE (command status), YS::MISSION,
 * YS::SUMMON_TABLE, YS::RECOM; drawn by dk::COMMAND_DRAW (unit_0013a8b8.cpp).
 */
#include "../common/types.h"
#include "../yasui/libys/commandmenu.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/menu_sound.hpp"
#include "unit_001bc568_obj.h"

// .rodata 0x36dc48: command kind masks, read by 0x1bc9e8.
extern const u64 R_0036dc48[4] asm("ys_command_menu_kind_masks") = { 0x01000000ull, 0x02000000ull, 0x04000000ull, 0x08000000ull };

// ---- 001bc568 from src/anon/batch_w1828_nsa.cpp
namespace n001bc568 {
struct E1bc { u8 pad0[4]; s16 h4; u8 pad6[0x16]; u8 b1c; };
struct T1bc { u8 pad[8]; u32 f8; };
struct P1bc { u8 pad[0x1b1]; u8 b1b1; };
struct B1bc { u8 pad0[0xc]; T1bc* t; u8 pad10[0x48c - 0x10]; P1bc* p; u8 pad490[0x588 - 0x490]; u32 f588; u8 pad58c[0xb50 - 0x58c]; s32 mode; };
extern u8 D_00351eb8[] asm("D_00351eb8");
extern u8 ys_mutex_1[] asm("ys_mutex_1");
extern u32 ys_status_flags asm("ys_status_flags");
s32 elem_is_menu(E1bc*) asm("_ZNK2YS12COMMAND_ELEM7is_menuEv");
s32 YS__MUTEX__is_lock(void*, s32) asm("YS__MUTEX__is_lock");
s32 YS__OBJ__is_exist(B1bc*) asm("YS__OBJ__is_exist");
s32 YS__SACRIFICE__GetCommandStatus(E1bc*) asm("YS__SACRIFICE__GetCommandStatus");
s32 YS__MISSION__info_flag_bit1(void) asm("YS__MISSION__info_flag_bit1");
// Returns 1 if the Drive command can be used now: no lock, Sora can act, not in certain
// modes, and enough Drive gauge.
s32 YS__COMMAND_SLOT__CanDrive(E1bc* e, B1bc* b) asm("YS__COMMAND_SLOT__CanDrive");
s32 YS__COMMAND_SLOT__CanDrive(E1bc* e, B1bc* b) {
    if (elem_is_menu(e)) return 1;
    if (YS__MUTEX__is_lock(D_00351eb8, 0) || YS__MUTEX__is_lock(ys_mutex_1, 0)) return 0;
    if (YS__OBJ__is_exist(b) == 0 || (b->f588 & 0x1000000) == 0) return 0;
    if (YS__SACRIFICE__GetCommandStatus(e) || (b->t->f8 & 0x20)) return 0;
    switch (b->mode) { case 7: case 12: return 0; }
    if (e->h4 == 3) {
        if (YS__MISSION__info_flag_bit1()) return 0;
    }
    s32 r = 0;
    if (!(ys_status_flags & 0x40000)) { s32 lt = (b->p->b1b1 < e->b1c); r = !lt; }
    return r;
}
}  // namespace n001bc568

// ---- 001bc688 from src/yasui/libys/commandmenu.cpp
namespace n001bc688 {
struct COMMAND_SLOT { u16 h0; u16 h2; u8 b4; u8 b5; u8 b6; u8 pad7; u32 w8; };
// Clears a command menu slot: byte 5 is set to 5, the other fields to 0.
void slot_clear(COMMAND_SLOT* self) asm("_ZN2YS12COMMAND_SLOT5clearEv");
void slot_clear(COMMAND_SLOT* self) {
    self->h0 = 0;
    self->h2 = 0;
    self->b4 = 0;
    self->b5 = 5;
    self->b6 = 0;
    self->w8 = 0;
}
}  // namespace n001bc688

// ---- 001bc6a8 from src/anon/batch_w25.cpp
namespace n001bc6a8 {
struct O1bc { u16 f0; u16 f2; u8 f4; u8 f5; u16 pad; u32 f8; };
u8 YS__COMMAND_SLOT__GetStatus(u16*, u32, u32) asm("YS__COMMAND_SLOT__GetStatus");
// Fills a command slot with the command id, its status and the slot arguments.
void YS__COMMAND_SLOT__set(O1bc* o, u16* a, u32 b, u32 c, u32 d) asm("YS__COMMAND_SLOT__set");
void YS__COMMAND_SLOT__set(O1bc* o, u16* a, u32 b, u32 c, u32 d) {
    o->f2 = *a;
    o->f4 = d;
    o->f5 = YS__COMMAND_SLOT__GetStatus(a, b, c);
    o->f8 = c;
    o->f0 = 0;
}
}  // namespace n001bc6a8

// ---- 001bc700 from src/yasui/libys/commandmenu.cpp
namespace n001bc700 {
bool slot_is_exist(YS::COMMAND_SLOT_Layout* self) asm("_ZN2YS12COMMAND_SLOT8is_existEv");
bool slot_is_exist(YS::COMMAND_SLOT_Layout* self) { return self->value != 0; }
}  // namespace n001bc700

// ---- 001bc710 from src/anon/tiny_auto80_fptr4.cpp
namespace n001bc710 {
// Returns whether the command slot state is 5 or 6.
u32 func_001bc710(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_001bc710jjjj");
u32 func_001bc710(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r2 = (u32)(((YsCommandSlot*)r4)->state);
    r2 = (u32)((s32)r2 + (-5));
    r2 = ((u32)r2 < 0x00000002u);
    return r2;
}
}  // namespace n001bc710

// ---- 001bc720 from src/yasui/libys/commandmenu.cpp
namespace n001bc720 {
void menu_reset_cursor(YS::COMMAND_MENU_Layout* m) asm("_ZN2YS12COMMAND_MENU12reset_cursorEv");
void menu_reset_cursor(YS::COMMAND_MENU_Layout* m) {
    m->cursor0 = 0;
    m->cursor1 = -1;
}
}  // namespace n001bc720

// ---- 001bc730 from src/anon/batch_w35.cpp
namespace n001bc730 {
void func_001bc720(u8*) asm("func_001bc720");
// Moves the command menu cursor to entry i if it exists, else resets the cursor.
void YS__COMMAND_MENU__set_cursor(u8* p, s32 i) asm("YS__COMMAND_MENU__set_cursor");
void YS__COMMAND_MENU__set_cursor(u8* p, s32 i) {
    if (i < YS_CMDMENU(p)->count) {
        YS_CMDMENU(p)->cursor = i;
        YS_CMDMENU(p)->cursor_id = YS_CMDMENU(p)->slot[i].id;
    } else {
        func_001bc720(p);
    }
}
}  // namespace n001bc730

// ---- 001bc778 from src/yasui/libys/commandmenu.cpp
namespace n001bc778 {
void menu_clear(YS::COMMAND_MENU_Layout* m) asm("_ZN2YS12COMMAND_MENU5clearEv");
void menu_clear(YS::COMMAND_MENU_Layout* m) { m->value = 0; }
}  // namespace n001bc778

// ---- 001bc780 from src/anon/batch_w111.cpp
namespace n001bc780 {
struct Data1c { u16 h0; u16 kind; u8 pad[2]; s8 slot; u8 b7; };
struct Src1c { u8 pad[2]; u16 id; u8 b4; u8 pad2[7]; u8 body[1]; };
struct Ent1c { u16 flags; u8 pad[3]; u8 state; u8 pad2[6]; };
struct Slot1c { u8 pad[8]; s32 busy; };
struct Owner1c { u8 pad[2528]; void* res; };
struct Mgr1c { u8 pad[4]; Owner1c* owner; s32 n; Ent1c ent[1]; };
Data1c* YS__COMMAND_ELEM__Get(u32) asm("YS__COMMAND_ELEM__Get");
void YS__OBJ__is_exist(void*) asm("YS__OBJ__is_exist");
Src1c* func_001bd570(Owner1c*, s32) asm("func_001bd570");
void YS__COMMAND_SLOT__set(Ent1c*, Data1c*, void*, void*, u32) asm("YS__COMMAND_SLOT__set");
s32 ys_command_list_any_low(Slot1c*) asm("ys_command_list_any_low");
// Adds command `id` with data `body` to the command menu `o`: finds a free slot and sets
// its entry. Returns the new entry.
Ent1c* YS__COMMAND_MENU__add(Mgr1c* o, u32 id, void* body, u32 b) asm("YS__COMMAND_MENU__add");
Ent1c* YS__COMMAND_MENU__add(Mgr1c* o, u32 id, void* body, u32 b)
{
    Src1c* s = 0;
    s32 linked = 0;
    Data1c* d = YS__COMMAND_ELEM__Get(id);
    YS__OBJ__is_exist(o->owner->res);
    if (d->b7 == 1) s = func_001bd570(o->owner, 0);
    else if (d->h0 == 81) s = func_001bd570(o->owner, 2);
    if (s) {
        body = s->body;
        b = s->b4;
        linked = 1;
        id = s->id;
        d = YS__COMMAND_ELEM__Get(id);
    }
    YS__COMMAND_SLOT__set(&o->ent[o->n], d, o->owner->res, body, b);
    if (linked) { Ent1c* e = &o->ent[o->n]; e->flags |= 1; }
    if (d->kind == 3 && b == 0) o->ent[o->n].state = 6;
    s32 v = d->slot;
    if (v >= 0 && v != 4) {
        Slot1c* x = (Slot1c*)((u8*)o->owner + v * 116 + 36);
        if (x->busy == 0) o->ent[o->n].state = 5;
        else if (!ys_command_list_any_low(x)) o->ent[o->n].state = 1;
    }
    return &o->ent[o->n++];
}
}  // namespace n001bc780

// ---- 001bc948 from src/anon/batch_w62.cpp
namespace n001bc948 {
struct E1bc { u8 pad[5]; u8 type; u8 pad2[6]; };
struct S1bc { u8 pad[8]; s32 n; E1bc e[1]; };
static inline bool isLow(E1bc* e) { return e->type < 4; }
// Returns whether any command in the list is low (probably not enough MP or items).
s32 ys_command_list_any_low(S1bc* s) asm("ys_command_list_any_low");
s32 ys_command_list_any_low(S1bc* s) {
    for (s32 i = 0; i < s->n; i++) {
        if (isLow(&s->e[i])) return 1;
    }
    return 0;
}
}  // namespace n001bc948

// ---- 001bc990 from src/anon/auto80_199_queue.cpp
namespace n001bc990 {
// Adds every command id in a 0-terminated u16 list to command menu `a0`.
void YS__COMMAND_MENU__make(u32 a0, u32 a1) asm("_Z22YS__COMMAND_MENU__makejj");
void YS__COMMAND_MENU__make(u32 a0, u32 a1) {
    u32 s0 = a1;
    u32 s1 = a0;
    u32 v1 = *(u16*)s0;
    s0 += 2;
    if (v1 == 0) {
        return;
    }

    while (1) {
        YS__COMMAND_MENU__add(s1, v1, 0, 1);
        v1 = *(u16*)s0;
        s0 += 2;
        if (v1 == 0) {
            return;
        }
    }
}
}  // namespace n001bc990

// ---- 001bc9e8 from src/anon/batch_w2045.cpp
namespace n001bc9e8 {
s32 func_001818e8() asm("func_001818e8");
u8* YS__COMMAND_ELEM__Get(u16) asm("YS__COMMAND_ELEM__Get");
void func_001bc720(void*) asm("func_001bc720");
void YS__COMMAND_MENU__set_cursor(YsCmdMenu*, s32) asm("YS__COMMAND_MENU__set_cursor");
void YS__COMMAND_MENU__exec_shortcut(YsCmdMenu*) asm("YS__COMMAND_MENU__exec_shortcut");
s32 YS__COMMAND_MENU__check_close(YsCmdMenu*) asm("YS__COMMAND_MENU__check_close");
void YS__COMMAND_MENU__resync_cursor(YsCmdMenu*) asm("YS__COMMAND_MENU__resync_cursor");
s32 func_001bcf18(void*) asm("func_001bcf18");
s32 YS__COMMAND_MENU__is_shortcut_menu(void*) asm("YS__COMMAND_MENU__is_shortcut_menu");
void YS__PLAYER_COMMAND__open(void*, s32, s32) asm("YS__PLAYER_COMMAND__open");
void YS__PLAYER_COMMAND__close(void*, s32) asm("YS__PLAYER_COMMAND__close");
void YS__PLAYER_COMMAND__decide(void*) asm("YS__PLAYER_COMMAND__decide");
void func_002ba2e8(s32, s32) asm("func_002ba2e8");
static inline bool w2045_entry_busy(void* e) {
    bool b = false;
    if (func_001bcf18(e) || YS__COMMAND_MENU__is_shortcut_menu(e)) b = true;
    return b;
}
static inline bool w2045_kind_ok(YsCommandSlot* e) { return e->state < 4; }
// Per-frame update of Sora's command menu: handles closing, the shortcut menu, cursor
// moves from the pad and choosing an entry, which is passed on to the player command
// code. Returns nonzero while the menu stays active.
s32 YS__COMMAND_MENU__exec(YsCmdMenu* p) asm("YS__COMMAND_MENU__exec");
s32 YS__COMMAND_MENU__exec(YsCmdMenu* p) {
    YsCmdPad* s1 = p->owner->pad;
    if (YS__COMMAND_MENU__check_close(p)) return 0;
    if (YS__COMMAND_MENU__is_shortcut_menu(p)) { YS__COMMAND_MENU__exec_shortcut(p); return 0; }
    if (!func_001bcf18(p)) YS__COMMAND_MENU__resync_cursor(p);
    u64 f = s1->trig;
    if (f & 0x200000004ULL) {
        YS__PLAYER_COMMAND__decide(p->owner);
    } else if (f & 8) {
        if (func_001bcf18(*p->owner->sp)) {
            p->owner->req_flags |= 2;
        } else {
            YS__PLAYER_COMMAND__close(p->owner, 1);
            if (w2045_entry_busy(*p->owner->sp)) func_001bc720(*p->owner->sp);
        }
    } else if (func_001818e8()) {
        f = s1->trig;
        if (f & 0x200) {
            p->owner->req_flags |= 8;
        } else if (f & 0x4000) {
            s32 i = p->cursor;
            if (i > 0) YS__COMMAND_MENU__set_cursor(p, i - 1);
            else YS__COMMAND_MENU__set_cursor(p, p->count - 1);
            func_002ba2e8(1, 0);
        } else if (f & 0x8000) {
            s32 i = p->cursor;
            if (i < p->count - 1) YS__COMMAND_MENU__set_cursor(p, i + 1);
            else YS__COMMAND_MENU__set_cursor(p, 0);
            func_002ba2e8(1, 0);
        } else if (f & 0x10000000) {
            YsCommandSlot* e = &p->slot[p->cursor];
            if (w2045_kind_ok(e)) {
                s32 b = (s8)YS__COMMAND_ELEM__Get(e->id)[6];
                if (b >= 0) YS__PLAYER_COMMAND__open(p->owner, b, 1);
            }
        }
    }
    return 1;
}
}  // namespace n001bc9e8

// ---- 001bcc28 from src/anon/batch_w88.cpp
namespace n001bcc28 {
void YS__PLAYER_COMMAND__decide(YsCmdPlayer*) asm("YS__PLAYER_COMMAND__decide");
extern u64 ys_command_menu_kind_masks[] asm("ys_command_menu_kind_masks");
// Command menu shortcut: picks the entry whose shortcut button was pressed and decides
// it (command 454 sets a request flag instead). With no match, buttons 0x100 and 0x200
// set request flags.
void YS__COMMAND_MENU__exec_shortcut(YsCmdMenu* p) asm("YS__COMMAND_MENU__exec_shortcut");
void YS__COMMAND_MENU__exec_shortcut(YsCmdMenu* p) {
    YsCmdPlayer* owner = p->owner;
    s32 n = p->count;
    YsCmdPad* a3 = owner->pad;
    p->cursor = -1;
    for (s32 i = 0; i < n; i++) {
        if (a3->trig & ys_command_menu_kind_masks[p->slot[i].field_6 - 1]) { p->cursor = i; break; }
    }
    s32 idx = p->cursor;
    if (idx >= 0) {
        YsCommandSlot* e = p->slot;
        u16 v = e[idx].id;
        if (v != 0) {
            if (v == 454) { owner->req_flags |= 2; return; }
            YS__PLAYER_COMMAND__decide(p->owner);
            return;
        }
    }
    u64 fl = a3->trig;
    if (fl & 0x100) owner->req_flags |= 2;
    else if (fl & 0x200) owner->req_flags |= 8;
}
}  // namespace n001bcc28

// ---- 001bcd08 from src/anon/batch_w87.cpp
namespace n001bcd08 {
s32 func_001bcf18(void*) asm("func_001bcf18");
s32 YS__COMMAND_MENU__is_shortcut_menu(void*) asm("YS__COMMAND_MENU__is_shortcut_menu");
void func_001bc720(void*) asm("func_001bc720");
void YS__PLAYER_COMMAND__close(void*, s32) asm("YS__PLAYER_COMMAND__close");
void func_002ba2e8(s32, s32) asm("func_002ba2e8");
static inline bool entry_busy(void* e) {
    bool b = false;
    if (func_001bcf18(e) || YS__COMMAND_MENU__is_shortcut_menu(e)) b = true;
    return b;
}
// Command menu close check: walks the submenu stack down from the top while entries are not busy;
// at the first empty submenu closes every submenu down to and including it, plays sound 4 and
// returns 1. Returns 0 if a busy one comes first.
s32 YS__COMMAND_MENU__check_close(YsCmdMenu* p) asm("YS__COMMAND_MENU__check_close");
s32 YS__COMMAND_MENU__check_close(YsCmdMenu* p) {
    YsCmdMenu** s = p->owner->sp;
    while (!entry_busy(*s)) {
        if ((*s)->count == 0) {
            while (!(p->owner->sp < s)) {
                func_001bc720(*p->owner->sp);
                YS__PLAYER_COMMAND__close(p->owner, 0);
            }
            func_002ba2e8(4, 0);
            return 1;
        }
        s--;
    }
    return 0;
}
}  // namespace n001bcd08

// ---- 001bcde0 gap
namespace n001bcde0 {
u8 func_001bcde0(u8* p, s32 i) asm("func_001bcde0");
struct E12 { u8 b[12]; };
// Returns 1 if a command entry's level byte is below 4.
u8 func_001bcde0(u8* p, s32 i) {
    E12* e = (E12*)(p + 12) + i;
    s32 r = e->b[5] < 4;
    return r;
}
}  // namespace n001bcde0

// ---- 001bce00 from src/anon/batch_w56.cpp
namespace n001bce00 {
void func_001bc720(void*) asm("func_001bc720");
void YS__COMMAND_MENU__set_cursor(YsCmdMenu*, s32) asm("YS__COMMAND_MENU__set_cursor");
// Moves the command menu cursor back onto the remembered command after the list changes.
void YS__COMMAND_MENU__resync_cursor(YsCmdMenu* p) asm("YS__COMMAND_MENU__resync_cursor");
void YS__COMMAND_MENU__resync_cursor(YsCmdMenu* p)
{
    s32 cur = p->cursor;
    s32 n;
    if (cur < 0 || cur >= (n = p->count)) { func_001bc720(p); return; }
    u32 id = p->cursor_id;
    YsCommandSlot* e = p->slot;
    if (e[cur].id == id) return;
    s32 i;
    for (i = 0; i < n; i++)
        if (e[i].id == id) { YS__COMMAND_MENU__set_cursor(p, i); return; }
    YS__COMMAND_MENU__set_cursor(p, p->cursor);
}
}  // namespace n001bce00

// ---- 001bce90 from src/anon/batch_w65.cpp
namespace n001bce90 {
struct Ent4 { u16 id; u8 b; u8 pad; };
void func_001bc778(u32) asm("func_001bc778");
u8* YS__COMMAND_MENU__add(u32, u32, u32, s32) asm("YS__COMMAND_MENU__add");
// Builds a command menu from a table of command ids.
void YS__COMMAND_MENU__make_by_table(u32 a, Ent4* e, u32 n, u32 c) asm("YS__COMMAND_MENU__make_by_table");
void YS__COMMAND_MENU__make_by_table(u32 a, Ent4* e, u32 n, u32 c) {
    u32 i;
    func_001bc778(a);
    for (i = 0; i < n; i++, e++) YS__COMMAND_MENU__add(a, e->id, c, 1)[6] = e->b;
}
}  // namespace n001bce90

// ---- 001bcf18 from src/anon/tiny_auto80_queue.cpp
namespace n001bcf18 {
// Returns 1 if the first word of `a0` is 0 or 6, otherwise 0.
u32 func_001bcf18(u32* a0) asm("_Z13func_001bcf18Pj");
u32 func_001bcf18(u32* a0) {
    u32 a = *a0;
    u32 t7 = 6;
    u32 result;
    if (a == 0) {
        goto yes;
    }
    if (a != t7) {
        result = 0;
        goto out;
    }
yes:
    result = 1;
out:
    return result;
}
}  // namespace n001bcf18

// ---- 001bcf38 from src/anon/batch_w24.cpp
namespace n001bcf38 {
// Returns whether the command menu id is one of the shortcut style menus.
s32 YS__COMMAND_MENU__is_shortcut_menu(s32* p) asm("YS__COMMAND_MENU__is_shortcut_menu");
s32 YS__COMMAND_MENU__is_shortcut_menu(s32* p) {
    switch (*p) {
    case 5: case 10: case 13: case 14: case 15: case 16: case 17: case 18:
        return 1;
    }
    return 0;
}
}  // namespace n001bcf38

// ---- 001bcf80 from src/anon/batch_w1573.cpp
namespace n001bcf80 {
inline void* operator new(unsigned int, void* p) { return p; }
struct W1573_Z12 { s32 a, b, c; W1573_Z12() { a = 0; b = 0; c = 0; } };
void func_00190128(void*) asm("func_00190128");
void YS__COMMAND__clear(void*) asm("YS__COMMAND__clear");
void YS__PLAYER_COMMAND__clear_override(void*) asm("YS__PLAYER_COMMAND__clear_override");
void zero_halfword(void*) asm("zero_halfword");
void YS__RECOM__init(void*) asm("YS__RECOM__init");
void YS__PLAYER_COMMAND__clear_menu(void*) asm("YS__PLAYER_COMMAND__clear_menu");
void player_command_clear_overrides(void*) asm("player_command_clear_overrides");
void slot_clear(void*) asm("_ZN2YS12COMMAND_SLOT5clearEv");
void menu_clear(void*) asm("_ZN2YS12COMMAND_MENU5clearEv");
void menu_reset(void*) asm("_ZN2YS12COMMAND_MENU12reset_cursorEv");
extern u8 ys_player_command_vtable[] asm("ys_player_command_vtable");
// Constructor of Sora's command menu logic: clears the command slots, menus,
// overrides and reaction commands for player object `p`.
void YS__PLAYER_COMMAND__PLAYER_COMMAND(u8* p) asm("YS__PLAYER_COMMAND__PLAYER_COMMAND");
void YS__PLAYER_COMMAND__PLAYER_COMMAND(u8* p) {
    u8* m;
    s32 n;
    u8* s;
    s32 k;
    s32 i;
    s32* t;
    u8* q;
    func_00190128(p + 12);
    YS__COMMAND__clear(p + 4);
    YS_CMDPLAYER(p)->flags = 0;
    *(void**)p = ys_player_command_vtable;
    m = p + 36;
    n = 18;
    do {
        s = m + 12;
        k = 7;
        do {
            *(u16*)s = 0;
            slot_clear(s);
            k--;
            s += 12;
        } while (k != -1);
        menu_clear(m);
        menu_reset(m);
        n--;
        m += 116;
    } while (n != -1);
    s = p + 2244;
    k = 6;
    do {
        *(u16*)s = 0;
        slot_clear(s);
        func_00190128(s + 12);
        YS__PLAYER_COMMAND__clear_override(s);
        k--;
        s += 36;
    } while (k != -1);
    new (p + 2496) W1573_Z12;
    func_00190128(p + 2508);
    YS_CMDPLAYER(p)->obj = 0;
    YS_CMDPLAYER(p)->pad = 0;
    q = p + 2552;
    *(u8**)q = p;
    func_00190128(p + 2564);
    YS_CMDPLAYER(p)->field_a18 = 0;
    zero_halfword(p + 2588);
    slot_clear(p + 2588);
    YS__RECOM__init(q);
    YS_CMDPLAYER(p)->alpha = 1.0f;
    YS__COMMAND__clear(p + 4);
    i = 0;
    m = p;
    for (; i < 19; i++) {
        YS_CMDPLAYER(m)->menu[0].index = i;
        menu_clear(m + 36);
        menu_reset(m + 36);
        YS_CMDPLAYER(m)->menu[0].owner = YS_CMDPLAYER(p);
        m += 116;
    }
    YS__PLAYER_COMMAND__clear_menu(p);
    player_command_clear_overrides(p);
}
}  // namespace n001bcf80

// ---- 001bd128 gap (C1 copy of 0x1bcf80)
namespace n001bd128 {
inline void* operator new(unsigned int, void* p) { return p; }
struct W1573_Z12 { s32 a, b, c; W1573_Z12() { a = 0; b = 0; c = 0; } };
void func_00190128(void*) asm("func_00190128");
void YS__COMMAND__clear(void*) asm("YS__COMMAND__clear");
void YS__PLAYER_COMMAND__clear_override(void*) asm("YS__PLAYER_COMMAND__clear_override");
void zero_halfword(void*) asm("zero_halfword");
void YS__RECOM__init(void*) asm("YS__RECOM__init");
void YS__PLAYER_COMMAND__clear_menu(void*) asm("YS__PLAYER_COMMAND__clear_menu");
void player_command_clear_overrides(void*) asm("player_command_clear_overrides");
void slot_clear(void*) asm("_ZN2YS12COMMAND_SLOT5clearEv");
void menu_clear(void*) asm("_ZN2YS12COMMAND_MENU5clearEv");
void menu_reset(void*) asm("_ZN2YS12COMMAND_MENU12reset_cursorEv");
extern u8 ys_player_command_vtable[] asm("ys_player_command_vtable");
// Second copy of the player command menu constructor (probably the other
// constructor variant): clears the command slots, menus and overrides.
void func_001bd128(u8* p) asm("func_001bd128");
void func_001bd128(u8* p) {
    u8* m;
    s32 n;
    u8* s;
    s32 k;
    s32 i;
    s32* t;
    u8* q;
    func_00190128(p + 12);
    YS__COMMAND__clear(p + 4);
    YS_CMDPLAYER(p)->flags = 0;
    *(void**)p = ys_player_command_vtable;
    m = p + 36;
    n = 18;
    do {
        s = m + 12;
        k = 7;
        do {
            zero_halfword(s);
            slot_clear(s);
            k--;
            s += 12;
        } while (k != -1);
        menu_clear(m);
        menu_reset(m);
        n--;
        m += 116;
    } while (n != -1);
    s = p + 2244;
    k = 6;
    do {
        *(u16*)s = 0;
        slot_clear(s);
        func_00190128(s + 12);
        YS__PLAYER_COMMAND__clear_override(s);
        k--;
        s += 36;
    } while (k != -1);
    new (p + 2496) W1573_Z12;
    func_00190128(p + 2508);
    YS_CMDPLAYER(p)->obj = 0;
    YS_CMDPLAYER(p)->pad = 0;
    q = p + 2552;
    *(u8**)q = p;
    func_00190128(p + 2564);
    YS_CMDPLAYER(p)->field_a18 = 0;
    zero_halfword(p + 2588);
    slot_clear(p + 2588);
    YS__RECOM__init(q);
    YS_CMDPLAYER(p)->alpha = 1.0f;
    YS__COMMAND__clear(p + 4);
    i = 0;
    m = p;
    for (; i < 19; i++) {
        YS_CMDPLAYER(m)->menu[0].index = i;
        menu_clear(m + 36);
        menu_reset(m + 36);
        YS_CMDPLAYER(m)->menu[0].owner = YS_CMDPLAYER(p);
        m += 116;
    }
    YS__PLAYER_COMMAND__clear_menu(p);
    player_command_clear_overrides(p);
}
}  // namespace n001bd128

// ---- 001bd2d0 from src/anon/auto80_199_queue.cpp
namespace n001bd2d0 {
// Command menu setup: stores the owner and pad, adds command 439 to sub menu 11, closes
// all menus and resets, then flags when menu use or items are disabled.
void func_001bd2d0(u32 a0, u32 obj, u32 a2) asm("_Z13func_001bd2d0jjj");
void func_001bd2d0(u32 a0, u32 obj, u32 a2) {
    YS_CMDPLAYER(a0)->obj = (YsCmdObj*)obj;
    YS_CMDPLAYER(a0)->pad = (YsCmdPad*)a2;
    YS_CMDPLAYER(a0)->flags = 0;
    u32 s0 = (u32)&YS_CMDPLAYER(a0)->menu[11];
    u32 s1 = a0;

    func_001bc778(s0);
    YS__COMMAND_MENU__add(s0, 439, 0, 1);
    YS__PLAYER_COMMAND__close_all(s1);

    void** vt = YS_CMDPLAYER(s1)->vtbl;
    ((void (*)(u32))vt[3])(s1);

    if (func_001818a0() == 0) {
        YS_CMDPLAYER(s1)->flags |= 0x8;
    }

    if (YS__PLAYER_COMMAND__is_disable_item(s1) != 0) {
        YS_CMDPLAYER(s1)->flags |= 0x10;
    }
}
}  // namespace n001bd2d0

// ---- 001bd370 from src/anon/tiny_auto80_queue.cpp
namespace n001bd370 {
// Clears Sora's command menu stack (four levels) and resets the stack depth.
void YS__PLAYER_COMMAND__clear_menu(u8* a0) asm("_Z30YS__PLAYER_COMMAND__clear_menuPh");
void YS__PLAYER_COMMAND__clear_menu(u8* a0) {
    s32 t6 = 3;
    YsCmdMenu** p = YS_CMDPLAYER(a0)->stack;
    do {
        *p = 0;
        t6 = t6 - 1;
        p = p + 1;
    } while (t6 >= 0);
    YS_CMDPLAYER(a0)->sp = 0;
}
}  // namespace n001bd370

// ---- 001bd3a0 from src/anon/tiny_auto80_queue.cpp
namespace n001bd3a0 {
u32 YS__PLAYER_COMMAND__clear_override(...) asm("YS__PLAYER_COMMAND__clear_override");
// Command menu: clears all seven command overrides.
void player_command_clear_overrides(u8* a0) asm("_Z30player_command_clear_overridesPh");
void player_command_clear_overrides(u8* a0) {
    YsCmdOverride* over = YS_CMDPLAYER(a0)->over;
    s32 s1 = 6;
    do {
        YS__PLAYER_COMMAND__clear_override(over);
        s1 = s1 - 1;
        over = over + 1;
    } while (s1 >= 0);
}
}  // namespace n001bd3a0

// ---- 001bd3e0 from src/anon/batch_w20.cpp
namespace n001bd3e0 {
u32 YS__PLAYER_COMMAND__force_override(u8*) asm("YS__PLAYER_COMMAND__force_override");
u32 YS__PLAYER_COMMAND__override(u8* p) asm("YS__PLAYER_COMMAND__override");
u32 YS__PLAYER_COMMAND__override(u8* p) {
    if (YS_CMDPLAYER(p)->obj->flags_588 & 0x2000000) return 0;
    return YS__PLAYER_COMMAND__force_override(p);
}
}  // namespace n001bd3e0

// ---- 001bd418 from src/anon/batch_w78.cpp
namespace n001bd418 {
struct W78Vec {
    f32 x, y, z, w;
    W78Vec& operator=(const W78Vec& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline void vsub(W78Vec* d, const W78Vec* a, const W78Vec* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
struct W78VecC { f32 x,y,z,w; W78VecC(const W78VecC& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); } } __attribute__((aligned(16)));
static inline W78Vec operator-(const W78Vec& a, const W78Vec& b) { W78Vec r; vsub(&r, &a, &b); return r; }
struct W78Five { u32 w[5]; };
struct W78Slot { u16 x0; u16 cnt; u8 pad[8]; W78Five v; u8 lvl; u8 pad2[3]; };
u32 YS__COMMAND_ELEM__Get(u32) asm("YS__COMMAND_ELEM__Get");
void YS__COMMAND_SLOT__set(W78Slot*, u32, u32, W78Five*, u32) asm("YS__COMMAND_SLOT__set");
// Forces a command override on slot `idx` of Sora's command menu, unless a higher level
// override is already there.
W78Slot* YS__PLAYER_COMMAND__force_override(u8* o, s32 idx, u32 key, W78Five* src, u32 arg, s32 lvl) asm("YS__PLAYER_COMMAND__force_override");
W78Slot* YS__PLAYER_COMMAND__force_override(u8* o, s32 idx, u32 key, W78Five* src, u32 arg, s32 lvl) {
    u8* base = o + idx * 36;
    W78Slot* e = (W78Slot*)(base + 2244);
    if (e->cnt != 0 && lvl < e->lvl) return 0;
    u32 v = YS__COMMAND_ELEM__Get(key);
    e->v = *src;
    YS__COMMAND_SLOT__set(e, v, (u32)YS_CMDPLAYER(o)->obj, (W78Five*)(base + 2256), arg);
    e->lvl = lvl;
    return e;
}
}  // namespace n001bd418

// ---- 001bd4e8 from src/anon/batch_w50.cpp
namespace n001bd4e8 {
void YS__PLAYER_COMMAND__close_submenu(void*) asm("YS__PLAYER_COMMAND__close_submenu");
void YS__PLAYER_COMMAND__override(void*, s32, u32, u32, s32, s32) asm("YS__PLAYER_COMMAND__override");
// Overrides the four top commands of Sora's menu and closes any submenu.
void YS__PLAYER_COMMAND__override_top(u8* o, u32* v, u32 c) asm("YS__PLAYER_COMMAND__override_top");
void YS__PLAYER_COMMAND__override_top(u8* o, u32* v, u32 c) {
    if (YS_CMDPLAYER(o)->obj->flags_588 & 0x2000000) return;
    YS__PLAYER_COMMAND__close_submenu(o);
    for (s32 i = 0; i < 4; i++) YS__PLAYER_COMMAND__override(o, i + 3, v[i], c, 1, 100);
}
}  // namespace n001bd4e8

// ---- 001bd570 from src/anon/tiny_auto80_solver.cpp
namespace n001bd570 {
u32 func_001bd570(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_001bd570jjjjjjjj");
// Command menu: returns entry `a1` of menu `a0` (36-byte entries), or 0 when that entry's id is 0.
u32 func_001bd570(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_001bd570jjjjjjjj");
u32 func_001bd570(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)((s32)0u + (36));
    r5 = (u32)(r5 * r15);
    r4 = (u32)(r4 + r5);
    r4 = (u32)((s32)r4 + (2244));
    r15 = (u32)(((YsCmdOverride*)r4)->slot.id);
    if (r15 == 0u) r4 = 0u;
    r2 = r4;
    return r2;
}
}  // namespace n001bd570

// ---- 001bd590 from src/anon/tiny_jal_wrappers.cpp
namespace n001bd590 {
u32 func_001bd570(u32, u32, u32, u32) asm("_Z13func_001bd570jjjj");
// Returns whether the command count of type 3 is above zero.
u32 func_001bd590(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_001bd590jjjj");
u32 func_001bd590(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r5 = (u32)((s32)0u + (3));
    r2 = func_001bd570(r4, r5, r6, r7);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}
}  // namespace n001bd590

// ---- 001bd5b0 from src/anon/batch_w48.cpp
namespace n001bd5b0 {
void func_002ba2e8(s32, s32) asm("func_002ba2e8");
struct Obj1bd5b0 { u8 pad[2240]; u8** p; u8 pad2[2536 - 2244]; u8* q; };
// Opens a command submenu: pushes it on the menu stack and, if asked, plays the open sound.
void YS__PLAYER_COMMAND__open(Obj1bd5b0* o, s32 i, u8 flag) asm("YS__PLAYER_COMMAND__open");
void YS__PLAYER_COMMAND__open(Obj1bd5b0* o, s32 i, u8 flag) {
    if (o->p == 0) o->p = (u8**)&o->q;
    else o->p++;
    *o->p = (u8*)o + i * 116 + 36;
    if (flag) func_002ba2e8(3, 0);
}
}  // namespace n001bd5b0

// ---- 001bd618 from src/anon/batch_w35.cpp
namespace n001bd618 {
void func_002ba2e8(u32, u32) asm("func_002ba2e8");
// Closes the current command submenu: pops the menu stack and, if asked, plays the close sound.
void YS__PLAYER_COMMAND__close(u8* p, u8 flag) asm("YS__PLAYER_COMMAND__close");
void YS__PLAYER_COMMAND__close(u8* p, u8 flag) {
    void** sp = (void**)(p + 2240);
    *(void**)*sp = 0;
    if (*sp == (void*)(p + 2536)) *sp = 0;
    else *sp = (u8*)*sp - 4;
    if (flag) func_002ba2e8(4, 0);
}
}  // namespace n001bd618

// ---- 001bd668 from src/anon/batch_w20.cpp
namespace n001bd668 {
void YS__PLAYER_COMMAND__close(u8*, u32) asm("YS__PLAYER_COMMAND__close");
void YS__PLAYER_COMMAND__close_all(u8* p) asm("YS__PLAYER_COMMAND__close_all");
void YS__PLAYER_COMMAND__close_all(u8* p) {
    while (YS_CMDPLAYER(p)->sp) YS__PLAYER_COMMAND__close(p, 0);
}
}  // namespace n001bd668

// ---- 001bd6a8 from src/anon/batch_w1975_nsa.cpp
namespace n001bd6a8 {
#define W1975_QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
#define W1975_QCOPY4(d, s) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory")
struct W1975V {
    f32 x, y, z, w;
    W1975V() {}
    W1975V(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    W1975V(const W1975V& o) { W1975_QCOPY(this, &o); }
    W1975V& operator=(const W1975V& o) { if (this != &o) W1975_QCOPY(this, &o); return *this; }
    void scale(f32 s) {
        asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(this), "r"(this), "f"(s) : "$8", "memory");
    }
    f32 normalize() {
        f32 len;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
    void zero() { asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(this) : "memory"); }
} __attribute__((aligned(16)));
struct W1975M {
    W1975V r[4];
    W1975M() {}
    W1975M& operator=(const W1975M& o) { if (this != &o) W1975_QCOPY4(this, &o); return *this; }
    W1975V operator*(const W1975V& v) const {
        W1975V o;
        asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\t.set noreorder\n\tsqc2 $vf5, 0(%0)\n\t.set reorder" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
    W1975V apply3(const W1975V& v) const {
        W1975V o;
        asm volatile("lqc2 $vf4, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tvmulax.xyz ACC, $vf1, $vf4x\n\tvmadday.xyz ACC, $vf2, $vf4y\n\tvmaddz.xyz $vf4, $vf3, $vf4z\n\tsqc2 $vf4, 0(%0)" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
inline void* operator new(unsigned int, void* p) { return p; }
struct W1975Slot {
    u8 b0, b1; u16 id; u8 b4; u8 type; u16 pad6; s32 arg;
    bool small() { return type < 4; }
};
struct W1975Wk { u64 d0; u64 d8; u8 pad[32]; W1975V v; };
struct W1975Ai { void** vt; };
struct W1975Self {
    void** vt;
    u8 sub4[4];
    u32 f8;
    u8 pad12[20];
    u32 flags;
    bool isB0() { u32 f = flags; u8 b = f & 1; return b; }
    u8 pad36[2528 - 36];
    W1975Ai* ai;
    W1975Wk* wk;
    u8 pad2536[16];
    u8 sub2552[36];
    W1975Slot slot;
    u8 pad2600[8];
    W1975V v;
};
s32 W1975_Slot_is_exist(W1975Slot*) asm("_ZN2YS12COMMAND_SLOT8is_existEv");
s32 W1975_Slot_is_beep(const W1975Slot*) asm("_ZNK2YS12COMMAND_SLOT7is_beepEv");
s32 W1975_u_call4_001b8e88(u32) asm("_Z21YS__COMMAND_ELEM__Getjjjj");
s32 W1975_ctarget_001c8db8(void*, u32) asm("_Z18YS__MUTEX__is_lockjjjj");
void W1975_systemSePlay(s32, s32) asm("_ZN5SOUND12systemSePlayEii");
typedef void (*W1975VFn)(W1975Self*);
typedef s32 (*W1975AFn)(W1975Ai*);
extern u8 ys_mutex_2 asm("ys_mutex_2");
void YS__COMMAND__clear(u8*) asm("YS__COMMAND__clear");
void YS__RECOM__exec(u8*) asm("YS__RECOM__exec");
void YS__PLAYER_COMMAND__check_alpha(W1975Self*) asm("YS__PLAYER_COMMAND__check_alpha");
void player_command_clear_overrides(W1975Self*) asm("player_command_clear_overrides");
s32 YS__PLAYER_COMMAND__decide_command(W1975Self*, s32, s32) asm("YS__PLAYER_COMMAND__decide_command");
void command_draw_global_set_fe(void) asm("command_draw_global_set_fe");
// Runs the player's command for this frame: clears the old command, runs the reaction
// command, and applies the chosen slot's command.
void YS__PLAYER_COMMAND__exec(W1975Self* self) asm("YS__PLAYER_COMMAND__exec");
void YS__PLAYER_COMMAND__exec(W1975Self* self) {
    if (self->ai == 0) return;
    if (self->wk == 0) return;
    YS__COMMAND__clear(self->sub4);
    ((W1975VFn)self->vt[3])(self);
    YS__RECOM__exec(self->sub2552);
    YS__PLAYER_COMMAND__check_alpha(self);
    if (((W1975AFn)self->ai->vt[16])(self->ai) == 0 || self->isB0() || W1975_ctarget_001c8db8(&ys_mutex_2, 0) != 0) {
        player_command_clear_overrides(self);
        self->v.zero();
        return;
    }
    if (self->flags & 2) self->slot.type = 5;
    self->v = self->wk->v;
    if (!(self->flags & 2) && (self->wk->d8 & 0x400) && W1975_Slot_is_exist(&self->slot)) {
        if (self->slot.small()) {
            s32 r = W1975_u_call4_001b8e88(self->slot.id);
            if (YS__PLAYER_COMMAND__decide_command(self, r, self->slot.arg)) {
                command_draw_global_set_fe();
                self->f8 |= 0x10;
            }
        } else if (W1975_Slot_is_beep(&self->slot)) {
            W1975_systemSePlay(5, 0);
        }
    } else {
        ((W1975VFn)self->vt[4])(self);
    }
    if (self->wk->d0 & 0x100) self->f8 |= 1;
    if (self->wk->d0 & 0x200) self->f8 |= 4;
    player_command_clear_overrides(self);
}
}  // namespace n001bd6a8

// ---- 001bd898 gap
namespace n001bd898 {
void YS__COMMAND_MENU__exec(u8*) asm("YS__COMMAND_MENU__exec");
void func_001bd898(u8* p) asm("func_001bd898");
void func_001bd898(u8* p) {
    u8* m = (u8*)*YS_CMDPLAYER(p)->sp;
    if (m) YS__COMMAND_MENU__exec(m);
}
}  // namespace n001bd898

// ---- 001bd8c8 from src/anon/batch_w58.cpp
namespace n001bd8c8 {
struct NoTail { ~NoTail() {} };
u32 YS__COMMAND_ELEM__Get(u16) asm("YS__COMMAND_ELEM__Get");
void YS__PLAYER_COMMAND__decide_command(u8*, u32, s32) asm("YS__PLAYER_COMMAND__decide_command");
// Command menu: runs the command under the cursor.
void YS__PLAYER_COMMAND___decide(u8* p) asm("YS__PLAYER_COMMAND___decide");
void YS__PLAYER_COMMAND___decide(u8* p) {
    NoTail g;
    YsCmdMenu* t = *YS_CMDPLAYER(p)->sp;
    YsCommandSlot* e = &t->slot[t->cursor];
    YS__PLAYER_COMMAND__decide_command(p, YS__COMMAND_ELEM__Get(e->id), 0);
}
}  // namespace n001bd8c8

// ---- 001bd918 from src/anon/auto80_199_queue.cpp
namespace n001bd918 {
// Uses a command from the command menu if it can be chosen now; returns 1 if used.
u32 YS__PLAYER_COMMAND__decide_command(u32 a0, u32 commandElemArg, u32 a2) asm("_Z34YS__PLAYER_COMMAND__decide_commandjjj");
u32 YS__PLAYER_COMMAND__decide_command(u32 a0, u32 commandElemArg, u32 a2) {
    u32 commandElem = commandElemArg;
    u32 s0 = a2;
    u32 s1 = a0;
    u32 obj = YS__COMMAND_ELEM__can_decide(commandElem, (u32)YS_CMDPLAYER(a0)->obj);
    u32 result = 0;
    if (obj != 0) {
        YS__COMMAND__set(s1 + 4, ((YsCommandElem*)commandElem)->id, s0, 0);
        YS_CMDPLAYER(s1)->field_9 = ((YsCommandElem*)commandElem)->field_1c;
        result = 1;
    }
    return result;
}
}  // namespace n001bd918

// ---- 001bd988 from src/anon/batch_w100.cpp
namespace n001bd988 {
struct Ent18 { u8 b0[5]; u8 kind; u8 pad[6]; };
struct Hdr18 { u8 pad[108]; s32 cur; };
struct Obj18 { void** vt; u8 pad[28]; u32 flags; u8 pad2[2240 - 36]; Hdr18** seq; };
static inline Ent18* Cur18(Hdr18* h) { return (Ent18*)((u8*)h + h->cur * 12 + 12); }
static inline bool IsWait18(Ent18* e) { return e->kind < 4; }
s32 func_001bc710(Ent18*) asm("func_001bc710");
void func_002ba2e8(s32, s32) asm("func_002ba2e8");
s32 func_001bcf18(Hdr18*) asm("func_001bcf18");
s32 YS__COMMAND_MENU__is_shortcut_menu(Hdr18*) asm("YS__COMMAND_MENU__is_shortcut_menu");
void YS__COMMAND_MENU__set_cursor(Hdr18*, s32) asm("YS__COMMAND_MENU__set_cursor");
void YS__PLAYER_COMMAND__close(Obj18*, s32) asm("YS__PLAYER_COMMAND__close");
static inline bool Done18(Hdr18* h) {
    bool r = false;
    if (func_001bcf18(h) || YS__COMMAND_MENU__is_shortcut_menu(h)) r = true;
    return r;
}
// Command menu decide: if the current entry is not waiting, plays sound 5 when its state is 5 or 6
// (unless flag 8 is set); otherwise runs the command through vtable slot 5 and, if it succeeds,
// closes submenus down to the top one, resetting each cursor to 0.
void YS__PLAYER_COMMAND__decide(Obj18* o) asm("YS__PLAYER_COMMAND__decide");
void YS__PLAYER_COMMAND__decide(Obj18* o) {
    Ent18* e = Cur18(*o->seq);
    if (!IsWait18(e)) {
        if (func_001bc710(e) && !(o->flags & 8)) func_002ba2e8(5, 0);
        return;
    }
    if (!((s32 (*)(Obj18*))o->vt[5])(o)) return;
    for (;;) {
        if (Done18(*o->seq)) {
            YS__COMMAND_MENU__set_cursor(*o->seq, 0);
            return;
        }
        YS__COMMAND_MENU__set_cursor(*o->seq, 0);
        YS__PLAYER_COMMAND__close(o, 0);
    }
}
}  // namespace n001bd988

// ---- 001bdab0 from src/anon/auto80_199_queue.cpp
namespace n001bdab0 {
// Command menu: closes sub menus one by one until the menu stack is back at its base
// level.
void YS__PLAYER_COMMAND__close_submenu(u32 a0) asm("_Z33YS__PLAYER_COMMAND__close_submenuj");
void YS__PLAYER_COMMAND__close_submenu(u32 a0) {
    u32 s0 = a0;
    u32 t7 = (u32)YS_CMDPLAYER(a0)->sp;
    if (t7 == 0) {
        return;
    }
    u32 stack = (u32)YS_CMDPLAYER(a0)->stack;
    if (!(stack < t7)) {
        return;
    }

L001bdae0:
    YS__PLAYER_COMMAND__close(s0, 0);
    t7 = (u32)YS_CMDPLAYER(s0)->sp;
    if (t7 == 0) {
        return;
    }
    if (stack < t7) {
        goto L001bdae0;
    }
}
}  // namespace n001bdab0

// ---- 001bdb10 from src/anon/auto80_199_queue.cpp
namespace n001bdb10 {
// Opens command submenu `a1` (closing any open ones); returns 0 if it is already open.
u32 func_001bdb10(u32 a0, u32 a1) asm("_Z13func_001bdb10jj");
u32 func_001bdb10(u32 a0, u32 a1) {
    u32 s0 = a0;
    u32 s1 = a1;
    YsCmdMenu* t7 = YS_CMDPLAYER(a0)->stack[0];
    if (t7 != 0) {
        if ((u32)t7->index == a1) {
            return 0;
        }
    }

    YS__PLAYER_COMMAND__close_all();
    YS__PLAYER_COMMAND__open(s0, s1, 0);
    return 1;
}
}  // namespace n001bdb10

// ---- 001bdb70 from src/anon/batch_wcx.cpp
namespace n001bdb70 {
void YS__PLAYER_COMMAND__close_all(u8*) asm("YS__PLAYER_COMMAND__close_all");
void YS__SPECIAL_COMMAND__set(u8*, u32, u32, u32, u32) asm("YS__SPECIAL_COMMAND__set");
void func_001d48e8(u8*, u32, u8*) asm("func_001d48e8");
void YS__PLAYER_COMMAND__open(u8*, s32, s32) asm("YS__PLAYER_COMMAND__open");
// Command menu: sets a special command and opens the special command menu.
void YS__PLAYER_COMMAND__set_special_command(u8* p, u32 a, u32 b, u32 c, u32 d) asm("YS__PLAYER_COMMAND__set_special_command");
void YS__PLAYER_COMMAND__set_special_command(u8* p, u32 a, u32 b, u32 c, u32 d)
{
    YS__PLAYER_COMMAND__close_all(p);
    u8* q = YS_CMDPLAYER(p)->special;
    YS__SPECIAL_COMMAND__set(q, a, b, c, d);
    func_001d48e8(q, (u32)YS_CMDPLAYER(p)->obj, (u8*)&YS_CMDPLAYER(p)->menu[14]);
    YS__PLAYER_COMMAND__open(p, 14, 0);
    YS_CMDPLAYER(p)->flags &= ~2;
}
}  // namespace n001bdb70

// ---- 001bdc18 from src/anon/batch_w9.cpp
namespace n001bdc18 {
void YS__SPECIAL_COMMAND__reset(void*) asm("YS__SPECIAL_COMMAND__reset");
void YS__PLAYER_COMMAND__close_all(void*) asm("YS__PLAYER_COMMAND__close_all");
void reset_special_command(u8* c) asm("_ZN2YS14PLAYER_COMMAND21reset_special_commandEv");
void reset_special_command(u8* c) {
    YS__SPECIAL_COMMAND__reset(c + 2496);
    YS__PLAYER_COMMAND__close_all(c);
}
}  // namespace n001bdc18

// ---- 001bdc48 from src/anon/tiny_auto80_queue.cpp
namespace n001bdc48 {
u32 command_draw_global_on(...) asm("command_draw_global_on");
// Turns the command draw on once: when flag 0x40 is clear, calls command_draw_global_on and sets
// the flag.
void func_001bdc48(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_001bdc48jjjjjjjj");
void func_001bdc48(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15, r16;
    r15 = YS_CMDPLAYER(r4)->flags;
    r15 = (u32)(r15 & 0x0040u);
    r16 = r4;
    if (r15 == 0u) {
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))command_draw_global_on)(r4, r5, r6, r7, r8, r9, r10, r11);
        r15 = YS_CMDPLAYER(r16)->flags;
        r15 = (u32)(r15 | 0x0040u);
        YS_CMDPLAYER(r16)->flags = r15;
    }
}
}  // namespace n001bdc48

// ---- 001bdc88 from src/anon/batch_w63.cpp
namespace n001bdc88 {
void command_draw_global_off(void*) asm("command_draw_global_off");
// Hides the battle command menu, if it is shown.
void YS__PLAYER_COMMAND__hide(u8* p) asm("YS__PLAYER_COMMAND__hide");
void YS__PLAYER_COMMAND__hide(u8* p) {
    if (YS_CMDPLAYER(p)->flags & 0x40) {
        command_draw_global_off(p);
        YS_CMDPLAYER(p)->flags &= ~0x40;
    }
}
}  // namespace n001bdc88

// ---- 001bdcd0 from src/anon/batch_w59.cpp
namespace n001bdcd0 {
u32 progress_flags_allow_2071_8193(u32) asm("progress_flags_allow_2071_8193");
u32 func_001bd590(u32) asm("func_001bd590");
// Returns 1 if a command is not allowed or is blocked.
u32 field_command_is_blocked(u32 a) asm("field_command_is_blocked");
u32 field_command_is_blocked(u32 a) {
    u32 r = 0;
    if (!progress_flags_allow_2071_8193(a) || func_001bd590(a)) r = 1;
    return r;
}
}  // namespace n001bdcd0

// ---- 001bdd20 from src/anon/batch_w10.cpp
namespace n001bdd20 {
extern u16 D_0032f218 asm("D_0032f218");
s32 YS__PLAYER_COMMAND__is_disable_item(u8* p) asm("YS__PLAYER_COMMAND__is_disable_item");
s32 YS__PLAYER_COMMAND__is_disable_item(u8* p) {
    return (YS_CMDPLAYER(p)->flags & 0x10) || D_0032f218 == 0;
}
}  // namespace n001bdd20

// ---- 001bdd50 from src/anon/batch_w90.cpp
namespace n001bdd50 {
void YS__OBJ__get_target_pos(void*, void*) asm("YS__OBJ__get_target_pos");
void YS__MATH__GetScreenPos(void*, void*) asm("YS__MATH__GetScreenPos");
void command_draw_global_set_f2b4(f32) asm("command_draw_global_set_f2b4");
// Fades the command menu alpha by 1/8 per frame: down when the player's target is on
// screen in the menu's corner area, up otherwise, kept between 0.5 and 1. Only when flag
// 0x40 is set.
void YS__PLAYER_COMMAND__check_alpha(u8* self) asm("YS__PLAYER_COMMAND__check_alpha");
void YS__PLAYER_COMMAND__check_alpha(u8* self)
{
    if (!(YS_CMDPLAYER(self)->flags & 0x40)) return;
    YsCmdObj* t = YS_CMDPLAYER(self)->obj;
    f32 step = 0.125f;
    f32 v = YS_CMDPLAYER(self)->alpha + step;
    if (t->ctl_cmd->flags & 0x10000) {
        f32 a[4];
        f32 b[4];
        YS__OBJ__get_target_pos(b, t);
        YS__MATH__GetScreenPos(a, b);
        if (a[0] < 1984.0f && 2080.0f < a[1]) v = YS_CMDPLAYER(self)->alpha - step;
    }
    f32 r = v < 0.5f ? 0.5f : (1.0f < v ? 1.0f : v);
    YS_CMDPLAYER(self)->alpha = r;
    command_draw_global_set_f2b4(r);
}
}  // namespace n001bdd50

// ---- 001bde58 from src/anon/batch_w20.cpp
namespace n001bde58 {
void func_001bc688(u8*) asm("func_001bc688");
void func_00190128(u8*) asm("func_00190128");
void YS__PLAYER_COMMAND__clear_override(u8* p) asm("YS__PLAYER_COMMAND__clear_override");
void YS__PLAYER_COMMAND__clear_override(u8* p) {
    func_001bc688(p);
    func_00190128(p + 12);
}
}  // namespace n001bde58

// ---- 001bde88 from src/anon/tiny_auto80_queue.cpp
namespace n001bde88 {
void func_001bc720(...) asm("func_001bc720");
// Resets Sora's 19 field command menus and the current menu number.
void YS__FIELD_COMMAND__init_field(u8* a0) asm("_Z29YS__FIELD_COMMAND__init_fieldPh");
void YS__FIELD_COMMAND__init_field(u8* a0) {
    u8* s0 = a0 + 36;
    s32 s1 = 18;
    u8* s2 = a0;
    do {
        func_001bc720(s0);
        s1 = s1 - 1;
        s0 = s0 + 116;
    } while (s1 >= 0);
    YS_CMDPLAYER(s2)->menu_no = 0;
}
}  // namespace n001bde88

// ---- 001bded8 from src/anon/batch_w41.cpp
namespace n001bded8 {
void YS__PLAYER_COMMAND__clear_menu(u8*) asm("YS__PLAYER_COMMAND__clear_menu");
void func_001bc720(u8*) asm("func_001bc720");
void player_command_clear_overrides(u8*) asm("player_command_clear_overrides");
void YS__FIELD_COMMAND__collect_magic(u8*) asm("YS__FIELD_COMMAND__collect_magic");
void YS__FIELD_COMMAND__InitShortcut(void) asm("YS__FIELD_COMMAND__InitShortcut");
void YS__SUMMON_TABLE__MakeList(u8*) asm("YS__SUMMON_TABLE__MakeList");
// Resets Sora's field command menu for a new area: clears menus and overrides, collects
// magic, sets up shortcuts and the summon list.
void YS__FIELD_COMMAND__init_area(u8* p) asm("YS__FIELD_COMMAND__init_area");
void YS__FIELD_COMMAND__init_area(u8* p) {
    YS__PLAYER_COMMAND__clear_menu(p);
    func_001bc720((u8*)&YS_CMDPLAYER(p)->menu[0]);
    func_001bc720((u8*)&YS_CMDPLAYER(p)->menu[6]);
    YS_CMDPLAYER(p)->obj = 0;
    player_command_clear_overrides(p);
    YS__FIELD_COMMAND__collect_magic(p);
    YS__FIELD_COMMAND__InitShortcut();
    YS__SUMMON_TABLE__MakeList(YS_CMDPLAYER(p)->summon_list);
    YS_CMDPLAYER(p)->field_aa8 = 0;
    YS_CMDPLAYER(p)->cmd_mask = 0;
}
}  // namespace n001bded8

// ---- 001bdf38 from src/anon/batch_w9.cpp
namespace n001bdf38 {
void func_001bd2d0(void*) asm("func_001bd2d0");
void YS__PLAYER_COMMAND__open(void*, u32, u32) asm("YS__PLAYER_COMMAND__open");
void YS__FIELD_COMMAND__initialize(u8* p) asm("YS__FIELD_COMMAND__initialize");
void YS__FIELD_COMMAND__initialize(u8* p) {
    func_001bd2d0(p);
    YS__PLAYER_COMMAND__open(p, YS_CMDPLAYER(p)->menu_no, 0);
}
}  // namespace n001bdf38

// ---- 001bdf68 from src/anon/auto80_199_queue.cpp
namespace n001bdf68 {
// Command menu: fills the player's magic list with the magic commands available in slots
// 0-5 (skipping empty ones) and ends it with 0.
void YS__FIELD_COMMAND__collect_magic(u32 a0) asm("_Z32YS__FIELD_COMMAND__collect_magicj");
void YS__FIELD_COMMAND__collect_magic(u32 a0) {
    u32 s0;
    u32 s1;
    u32 s2;
    u32 s3;
    u32 v0;

    s0 = 0;
    s1 = a0 + 2628;
    s2 = 0;
    s3 = a0;
L001bdf94:
    v0 = func_001a67b0(s0++);
    if (v0 != 0) {
        *(u16*)s1 = (u16)v0;
        s2 = s2 + 1;
        s1 = s1 + 2;
    }
    if ((s32)s0 < 6) {
        goto L001bdf94;
    }
    YS_CMDPLAYER(s3)->magic_list[s2] = 0;
}
}  // namespace n001bdf68

// ---- 001bdfe0 from src/anon/tiny_more2.cpp
namespace n001bdfe0 {
u32 YS__FIELD_COMMAND__has_magic(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z28YS__FIELD_COMMAND__has_magicjjjj");
u32 YS__FIELD_COMMAND__has_magic(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; return (YS_CMDPLAYER(a0)->magic_list[0] != 0); }
}  // namespace n001bdfe0

// ---- 001bdff0 from src/anon/batch_w48.cpp
namespace n001bdff0 {
struct G32bb30 { u8 pad[13606]; u8 n; u8 pad2[14052 - 13607]; s32 total; u8 pad3[8]; u8 pad4[8]; u16 cur[4]; };
extern G32bb30 save_data asm("save_data");
u8* YS__COMMAND_ELEM__Get(u32) asm("YS__COMMAND_ELEM__Get");
u16 func_001a67b0(s32) asm("func_001a67b0");
// Command shortcut setup: each of the 4 saved shortcuts whose command is of kind 2 is replaced
// with func_001a67b0 of that command's field_4.
void YS__FIELD_COMMAND__InitShortcut(void) asm("YS__FIELD_COMMAND__InitShortcut");
void YS__FIELD_COMMAND__InitShortcut(void) {
    for (s32 i = 0; i < 4; i++) {
        YsCommandElem* e = (YsCommandElem*)YS__COMMAND_ELEM__Get(save_data.cur[i]);
        if (e->kind == 2) save_data.cur[i] = func_001a67b0(e->field_4);
    }
}
}  // namespace n001bdff0

// ---- 001be060 from src/anon/batch_w91.cpp
namespace n001be060 {
struct E1be { s32 type; };
u32 YS__COMMAND_MENU__exec(E1be*) asm("YS__COMMAND_MENU__exec");
u32 func_001d48e8(u8*, u32, E1be*) asm("func_001d48e8");
void YS__FIELD_COMMAND__check_shortcut(u8*) asm("YS__FIELD_COMMAND__check_shortcut");
u32 field_command_is_blocked(u8*) asm("field_command_is_blocked");
void YS__FIELD_COMMAND__reset_side(u8*) asm("YS__FIELD_COMMAND__reset_side");
void YS__PLAYER_COMMAND__close(u8*, s32) asm("YS__PLAYER_COMMAND__close");
// Field command menu update: runs the current menu; when a selection is made with the
// confirm button it opens the side menu at the top level or closes the menu at deeper
// levels.
void YS__FIELD_COMMAND___exec(u8* p) asm("YS__FIELD_COMMAND___exec");
void YS__FIELD_COMMAND___exec(u8* p) {
    E1be** cur = (E1be**)YS_CMDPLAYER(p)->sp;
    E1be* e = *cur;
    if (e && e->type == 10) { YS__COMMAND_MENU__exec(e); return; }
    if (!func_001d48e8(YS_CMDPLAYER(p)->special, (u32)YS_CMDPLAYER(p)->obj, *cur)) YS__FIELD_COMMAND__check_shortcut(p);
    e = *(E1be**)YS_CMDPLAYER(p)->sp;
    if (!e) return;
    if (!YS__COMMAND_MENU__exec(e)) return;
    if (!(YS_CMDPLAYER(p)->pad->trig & 0x10000)) return;
    E1be** c = (E1be**)YS_CMDPLAYER(p)->sp;
    s32 idx = c ? c - (E1be**)YS_CMDPLAYER(p)->stack + 1 : 0;
    if (idx < 2) {
        if (!field_command_is_blocked(p)) YS__FIELD_COMMAND__reset_side(p);
    } else {
        YS__PLAYER_COMMAND__close(p, 1);
    }
}
}  // namespace n001be060

// ---- 001be168 gap
namespace n001be168 {
void tgt_ctor(void*) asm("_ZN2YS6TARGETC1Ev");
void tgt_set_obj(void*, u32, s32) asm("_ZN2YS6TARGET7set_objEPNS_3OBJEi");
struct TG {
    u32 w[5];
    TG() { tgt_ctor(this); }
};
YsCommandElem* elem_get(u32) asm("_Z21YS__COMMAND_ELEM__Getjjjj");
s32 YS__PLAYER_COMMAND__decide_command(YsCmdPlayer*, YsCommandElem*, TG*) asm("_Z34YS__PLAYER_COMMAND__decide_commandjjj");
void YS__PLAYER_COMMAND__open(YsCmdPlayer*, s32, s32) asm("YS__PLAYER_COMMAND__open");
static inline YsCommandSlot* cur(YsCmdMenu* m) { return &m->slot[m->cursor]; }
static inline TG* owner_tgt(YsCmdPlayer* p) { u8* o = p->obj->field_b40; return (TG*)(o + 4); }
// Opens the command chosen in Sora's command menu: reads the command element and target,
// then opens the sub menu or runs the command. Returns nonzero if it was handled.
s32 func_001be168(YsCmdPlayer* p) asm("func_001be168");
s32 func_001be168(YsCmdPlayer* p) {
    YsCmdMenu* m = *p->sp;
    TG t;
    YsCommandElem* e;
    switch (m->index) {
    case 4: {
        YsCmdMenu* pm = p->sp[-1];
        e = elem_get(cur(pm)->id);
        tgt_set_obj(&t, p->target[m->cursor], 0);
        break;
    }
    case 11: {
        YsCmdMenu* pm = p->sp[-1];
        e = elem_get(cur(pm)->id);
        break;
    }
    case 5:
        e = elem_get(cur(m)->id);
        switch (e->submenu) {
        case 4:
            tgt_set_obj(&t, (u32)p->obj, 0);
            break;
        case 11:
            break;
        default:
            t = *owner_tgt(p);
            break;
        }
        break;
    default: {
        e = elem_get(cur(m)->id);
        if (e->submenu >= 0) {
            YS__PLAYER_COMMAND__open(p, e->submenu, 1);
            return 0;
        }
        TG* d = (TG*)cur(m)->field_8;
        if (d) t = *d;
        else t = *owner_tgt(p);
        break;
    }
    }
    return YS__PLAYER_COMMAND__decide_command(p, e, &t);
}
}  // namespace n001be168

// ---- 001be358 gap
namespace n001be358 {
void YS__COMMAND_MENU__make_by_table(u8*, u32, u32, u32) asm("YS__COMMAND_MENU__make_by_table");
void YS__FIELD_COMMAND__make(u8*) asm("YS__FIELD_COMMAND__make");
void YS__FIELD_COMMAND__make_changein(u8*) asm("YS__FIELD_COMMAND__make_changein");
void YS__FIELD_COMMAND__rebuild_sub_menu(u8*) asm("YS__FIELD_COMMAND__rebuild_sub_menu");
void YS__FIELD_COMMAND__make_item(u8*) asm("YS__FIELD_COMMAND__make_item");
void YS__FIELD_COMMAND__make_form(u8*) asm("YS__FIELD_COMMAND__make_form");
void YS__FIELD_COMMAND__make_limit_menu(u8*) asm("YS__FIELD_COMMAND__make_limit_menu");
void YS__FIELD_COMMAND__rebuild_summon_menu(u8*) asm("YS__FIELD_COMMAND__rebuild_summon_menu");
void YS__FIELD_COMMAND__make_top_a(u8*) asm("YS__FIELD_COMMAND__make_top_a");
void YS__FIELD_COMMAND__make_top_b(u8*) asm("YS__FIELD_COMMAND__make_top_b");
void YS__FIELD_COMMAND__make_shortcut(u8*) asm("YS__FIELD_COMMAND__make_shortcut");
// Rebuilds the field command menus: uses a fixed table if one is set, otherwise (when
// the player has stats) builds the top, party, sub, item, form, limit, summon and
// shortcut menus.
void func_001be358(u8* p) asm("func_001be358");
void func_001be358(u8* p) {
    u8* q = (u8*)&YS_CMDPLAYER(p)->menu[10];
    u32 t = YS_CMDPLAYER(p)->field_aa8;
    if (t) {
        YS__COMMAND_MENU__make_by_table(q, t, YS_CMDPLAYER(p)->field_aac, 0);
        return;
    }
    if (YS_CMDPLAYER(p)->obj->sheet_p == 0) return;
    YS__FIELD_COMMAND__make(p);
    YS__FIELD_COMMAND__make_changein(p);
    YS__FIELD_COMMAND__rebuild_sub_menu(p);
    YS__FIELD_COMMAND__make_item(p);
    YS__FIELD_COMMAND__make_form(p);
    YS__FIELD_COMMAND__make_limit_menu(p);
    YS__FIELD_COMMAND__rebuild_summon_menu(p);
    YS__FIELD_COMMAND__make_top_a(p);
    YS__FIELD_COMMAND__make_top_b(p);
    YS__FIELD_COMMAND__make_shortcut(p);
}
}  // namespace n001be358

// ---- 001be410 from src/anon/batch_w67.cpp
namespace n001be410 {
s32 func_001818e8(void*) asm("func_001818e8");
s32 func_001bd590(void*) asm("func_001bd590");
s32 func_001bdb10(void*, s32) asm("func_001bdb10");
void func_001bc720(u32) asm("func_001bc720");
// Field command: handles the shortcut and menu buttons, opening the right command menu.
void YS__FIELD_COMMAND__check_shortcut(u8* o) asm("YS__FIELD_COMMAND__check_shortcut");
void YS__FIELD_COMMAND__check_shortcut(u8* o)
{
    if (!func_001818e8(o)) return;
    if ((YS_CMDPLAYER(o)->pad->field_0 & 0x800000) && !func_001bd590(o)) {
        if (func_001bdb10(o, 5)) YS_CMDPLAYER(o)->flags |= 2;
    } else if (func_001bdb10(o, YS_CMDPLAYER(o)->menu_no)) {
        func_001bc720((u32)*YS_CMDPLAYER(o)->sp);
        YS_CMDPLAYER(o)->flags &= ~2;
    }
}
}  // namespace n001be410

// ---- 001be4b0 from src/anon/batch_w6.cpp
namespace n001be4b0 {
void YS__FIELD_COMMAND__set_side(u8*, u32) asm("YS__FIELD_COMMAND__set_side");
void func_002ba2e8(u32, u32) asm("func_002ba2e8");
void YS__FIELD_COMMAND__reset_side(u8* p) asm("YS__FIELD_COMMAND__reset_side");
void YS__FIELD_COMMAND__reset_side(u8* p) {
    YS__FIELD_COMMAND__set_side(p, YS_CMDPLAYER(p)->menu_no ? 0 : 6);
    func_002ba2e8(20, 0);
}
}  // namespace n001be4b0

// ---- 001be4e0 from src/anon/batch_w2366_nsa.cpp
namespace n001be4e0 {
struct In1be { u8 pad[0x6c]; u32 x6c; };
struct Sub1be { u8 b[116]; };
struct S1be {
    u8 pad[0x24];
    Sub1be sub[19];
    u8 pad2[0x8c0 - 0x24 - 19 * 116];
    In1be** p8c0;
    u8 pad3[0xaa4 - 0x8c4];
    u32 aa4;
};
void YS__COMMAND_MENU__set_cursor(Sub1be*, u32) asm("YS__COMMAND_MENU__set_cursor");
void YS__PLAYER_COMMAND__close(S1be*, u32) asm("YS__PLAYER_COMMAND__close");
void YS__PLAYER_COMMAND__open(S1be*, u32, u32) asm("YS__PLAYER_COMMAND__open");
// Field command: switches to command side `a1`, moving the cursor and reopening the
// menu.
void YS__FIELD_COMMAND__set_side(u32, u32, u32, u32) asm("_Z27YS__FIELD_COMMAND__set_sidejjjj");
void YS__FIELD_COMMAND__set_side(u32 a0, u32 a1, u32, u32) {
    S1be* s = (S1be*)a0;
    s->aa4 = a1;
    Sub1be* p = &s->sub[a1];
    u32 v = (*s->p8c0)->x6c;
    YS__COMMAND_MENU__set_cursor(p, v);
    YS__PLAYER_COMMAND__close(s, 0);
    YS__PLAYER_COMMAND__open(s, s->aa4, 0);
}
}  // namespace n001be4e0

// ---- 001be540 from src/anon/batch_w67.cpp
namespace n001be540 {
extern u8 area_current asm("area_current");
s32 func_001818a0(void*) asm("func_001818a0");
s32 func_00177870(void*) asm("func_00177870");
void YS__COMMAND_MENU__add(void*, s32, s32, s32) asm("YS__COMMAND_MENU__add");
// Command menu: adds the first command (Attack, or a special replacement for some areas,
// states or modes).
void command_menu_add_first_command(u8* o, void* x) asm("command_menu_add_first_command");
void command_menu_add_first_command(u8* o, void* x)
{
    if (!func_001818a0(o)) { YS__COMMAND_MENU__add(x, 104, 0, 1); return; }
    if (area_current == 9) { YS__COMMAND_MENU__add(x, 136, 0, 1); return; }
    YsCmdObj* t = YS_CMDPLAYER(o)->obj;
    if (t->field_b50 == 2) { YS__COMMAND_MENU__add(x, 365, 0, 1); return; }
    if (func_00177870(t)) YS__COMMAND_MENU__add(x, 541, 0, 1);
    else YS__COMMAND_MENU__add(x, 1, 0, 1);
}
}  // namespace n001be540

// ---- 001be5f0 from src/anon/batch_wcx2.cpp
// shared by the functions below (was copied into each namespace)
struct VecD;
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));

namespace n001be5f0 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VA14;
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
struct V62 {
    f32 x, y, z, w;
    V62() {}
    V62(const V62& o) { QCOPY(this, &o); }
} __attribute__((aligned(16)));
struct Snd63 { u8 pad[5]; u8 pri; };
struct Obj63 { u8 pad[32]; u32 fl; u8 m[2492]; YsCmdObj* pl; };
s32 func_001bd590(Obj63*) asm("func_001bd590");
void YS__PLAYER_COMMAND__make_override_menu(Obj63*, u8*) asm("YS__PLAYER_COMMAND__make_override_menu");
void func_001bc778(u8*) asm("func_001bc778");
void command_menu_add_first_command(Obj63*, u8*) asm("command_menu_add_first_command");
void YS__FIELD_COMMAND__rebuild_menu(Obj63*) asm("YS__FIELD_COMMAND__rebuild_menu");
s32 YS__FIELD_COMMAND__has_magic(Obj63*) asm("YS__FIELD_COMMAND__has_magic");
Snd63* YS__COMMAND_MENU__add(u8*, s32, s32, s32) asm("YS__COMMAND_MENU__add");
s32 YS__PLAYER_COMMAND__is_disable_item(Obj63*) asm("YS__PLAYER_COMMAND__is_disable_item");
s32 YS__PLAYER__is_changing(YsCmdObj*) asm("YS__PLAYER__is_changing");
s32 func_001917c0(void) asm("func_001917c0");
static inline bool Is63(YsCmdObj* p) { return p->field_b50 == 6; }
// Builds the top level of the field command menu (Attack, Magic, Items, Drive and so
// on), with override menus when needed.
void YS__FIELD_COMMAND__make_top_a(Obj63* o) asm("YS__FIELD_COMMAND__make_top_a");
void YS__FIELD_COMMAND__make_top_a(Obj63* o)
{
    u8* m = o->m;
    if (func_001bd590(o)) {
        YS__PLAYER_COMMAND__make_override_menu(o, m);
        return;
    }
    func_001bc778(m);
    command_menu_add_first_command(o, m);
    if (o->pl->field_b50 == 3) {
        YS__FIELD_COMMAND__rebuild_menu(o);
        YS__COMMAND_MENU__add(m, 707, 0, 1);
    } else {
        YS__COMMAND_MENU__add(m, YS__FIELD_COMMAND__has_magic(o) ? 2 : 104, 0, 1);
    }
    if (YS__PLAYER_COMMAND__is_disable_item(o)) YS__COMMAND_MENU__add(m, 104, 0, 1);
    else YS__COMMAND_MENU__add(m, 3, 0, 1);
    u8 pri = 5;
    if (o->fl & 0x20) {
        YS__COMMAND_MENU__add(m, 104, 0, 1);
        return;
    }
    if (YS__PLAYER__is_changing(o->pl)) {
        Snd63* s = YS__COMMAND_MENU__add(m, 5, 0, 1);
        if (Is63(o->pl) && func_001917c0()) s->pri = pri;
    } else {
        Snd63* s = YS__COMMAND_MENU__add(m, 4, 0, 1);
        if (o->pl->field_b50) s->pri = pri;
    }
}
}  // namespace n001be5f0

// ---- 001be778 from src/anon/batch_w1822.cpp
namespace n001be778 {
struct W22Menu { u8 pad[1]; };
struct W22PC { u8 pad[0x2dc]; W22Menu menu; u8 pad2[0x358 - 0x2dd]; s32 f358; };
s32 PC_is_override_top(W22PC*) asm("_ZN2YS14PLAYER_COMMAND15is_override_topEv");
void Menu_clear(W22Menu*) asm("_ZN2YS12COMMAND_MENU5clearEv");
s32 Summon_GetMode() asm("_ZN2YS6SUMMON7GetModeEv");
s32 Summon_GetCurrent() asm("_ZN2YS6SUMMON10GetCurrentEv");
s32 progress_flags_allow_2071_8193() asm("progress_flags_allow_2071_8193");
s32 progress_flags_allow_2071_8216() asm("progress_flags_allow_2071_8216");
void YS__PLAYER_COMMAND__make_override_menu(W22PC*, W22Menu*) asm("YS__PLAYER_COMMAND__make_override_menu");
void YS__FIELD_COMMAND__make_genie_form(W22PC*) asm("YS__FIELD_COMMAND__make_genie_form");
void command_menu_add_first_command(W22PC*, W22Menu*) asm("command_menu_add_first_command");
void YS__COMMAND_MENU__add(W22Menu*, s32, s32, s32) asm("YS__COMMAND_MENU__add");
// Builds the second top command menu: the override menu if active; else the first
// command, then summon or attack entry, Genie form or a magic/blank entry, and an
// items/blank entry.
void YS__FIELD_COMMAND__make_top_b(W22PC* p) asm("YS__FIELD_COMMAND__make_top_b");
void YS__FIELD_COMMAND__make_top_b(W22PC* p)
{
    W22Menu* m = &p->menu;
    if (PC_is_override_top(p)) { YS__PLAYER_COMMAND__make_override_menu(p, m); return; }
    Menu_clear(m);
    command_menu_add_first_command(p, m);
    if (Summon_GetMode() == 0) {
        if (p->f358 > 0) YS__COMMAND_MENU__add(m, 0x48, 0, 1);
        else YS__COMMAND_MENU__add(m, 0x68, 0, 1);
    } else YS__COMMAND_MENU__add(m, 0x13c, 0, 1);
    if (Summon_GetMode() == 2 && Summon_GetCurrent() == 201) {
        YS__FIELD_COMMAND__make_genie_form(p);
        YS__COMMAND_MENU__add(m, 0x25d, 0, 1);
    } else {
        YS__COMMAND_MENU__add(m, progress_flags_allow_2071_8193() ? 0x49 : 0x68, 0, 1);
    }
    YS__COMMAND_MENU__add(m, progress_flags_allow_2071_8216() ? 0x51 : 0x68, 0, 1);
}
}  // namespace n001be778

// ---- 001be890 from src/anon/batch_w48.cpp
namespace n001be890 {
void func_001bc778(void*) asm("func_001bc778");
u8* func_001bd570(void*, s32) asm("func_001bd570");
void YS__COMMAND_MENU__add(void*, u32, void*, u32) asm("YS__COMMAND_MENU__add");
// Builds the override command menu from the 4 override slots.
void YS__PLAYER_COMMAND__make_override_menu(void* o, void* b) asm("YS__PLAYER_COMMAND__make_override_menu");
void YS__PLAYER_COMMAND__make_override_menu(void* o, void* b) {
    func_001bc778(b);
    for (s32 i = 0; i < 4; i++) {
        YsCmdOverride* e = (YsCmdOverride*)func_001bd570(o, i + 3);
        YS__COMMAND_MENU__add(b, e->slot.id, e->data, e->slot.field_4);
    }
}
}  // namespace n001be890

// ---- 001be900 from src/anon/batch_w21.cpp
namespace n001be900 {
void func_001bc778(void*) asm("func_001bc778");
void YS__COMMAND_MENU__make(void*, void*) asm("YS__COMMAND_MENU__make");
void YS__FIELD_COMMAND__rebuild_sub_menu(u8* p) asm("YS__FIELD_COMMAND__rebuild_sub_menu");
void YS__FIELD_COMMAND__rebuild_sub_menu(u8* p) {
    func_001bc778(&YS_CMDPLAYER(p)->menu[1]);
    YS__COMMAND_MENU__make(&YS_CMDPLAYER(p)->menu[1], YS_CMDPLAYER(p)->magic_list);
}
}  // namespace n001be900

// ---- 001be940 from src/anon/batch_w42.cpp
namespace n001be940 {
void command_menu_clear(void*) asm("_ZN2YS12COMMAND_MENU5clearEv");
s32 YS__OBJ__can_control(u32) asm("YS__OBJ__can_control");
void YS__SUMMON_TABLE__MakeList(void*) asm("YS__SUMMON_TABLE__MakeList");
void YS__COMMAND_MENU__make(void*, void*) asm("YS__COMMAND_MENU__make");
// Rebuilds the summon command menu from the summons the player has.
void YS__FIELD_COMMAND__rebuild_summon_menu(u8* p) asm("YS__FIELD_COMMAND__rebuild_summon_menu");
void YS__FIELD_COMMAND__rebuild_summon_menu(u8* p)
{
    if (YS__OBJ__can_control((u32)YS_CMDPLAYER(p)->obj)) YS__SUMMON_TABLE__MakeList(YS_CMDPLAYER(p)->summon_list);
    command_menu_clear(&YS_CMDPLAYER(p)->menu[7]);
    YS__COMMAND_MENU__make(&YS_CMDPLAYER(p)->menu[7], YS_CMDPLAYER(p)->summon_list);
}
}  // namespace n001be940

// ---- 001be9a0 from src/anon/perm_001be9a0.cpp
namespace n001be9a0 {
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef struct E
{
  u8 b0;
  u8 b1;
  u16 id;
  u8 cnt;
  u8 b5;
  u8 pad[6];
} E;
typedef struct Tbl
{
  u8 pad[8];
  s32 count;
  E e[1];
} Tbl;
typedef struct PR
{
  u8 pad[18];
  u8 n;
  u8 pad2[33];
  u16 a[8];
  u16 b[8];
} PR;
typedef struct R
{
  u8 pad[16];
  u16 id;
} R;
typedef struct Obj
{
  u8 pad[268];
  Tbl t;
  u8 pad2[(2528 - 268) - (sizeof(Tbl))];
  void *party;
} Obj;
void _ZN2YS12COMMAND_MENU5clearEv(Tbl *) asm("_ZN2YS12COMMAND_MENU5clearEv");
PR *_ZN2YS5PARTY11get_partramEv(void *) asm("_ZN2YS5PARTY11get_partramEv");
R* YS__ITEM_TABLE__Get(u32) asm("YS__ITEM_TABLE__Get");
void YS__COMMAND_MENU__add(Tbl *, u32, s32, s32) asm("YS__COMMAND_MENU__add");
void YS__COMMAND_MENU__resync_cursor(Tbl *) asm("YS__COMMAND_MENU__resync_cursor");
// Builds the Items entries of Sora's command menu: clears the menu, then adds each
// battle item in the party's item slots from the item table and fixes the cursor.
void YS__FIELD_COMMAND__make_item(Obj *o) asm("YS__FIELD_COMMAND__make_item");
void YS__FIELD_COMMAND__make_item(Obj *o)
{
  unsigned int new_var;
  Tbl *t = &o->t;
  PR *p;
  _ZN2YS12COMMAND_MENU5clearEv(t);
  s32 k = 0;
  p = _ZN2YS5PARTY11get_partramEv(o->party);
  if (p->n != 0)
  {
    do
    {
      u32 c = p->b[k];
      if (c == 0)
      {
        c = p->a[k];
        if (c == 0)
        {
          goto next;
        }
      }
      {
        R *r = YS__ITEM_TABLE__Get(c);
        s32 i;
        for (i = 0; i < t->count; i++)
        {
          if (t->e[i].id == r->id)
          {
            if (p->a[k])
            {
              t->e[i].cnt++;
            }
            break;
          }
        }

        if (i < t->count)
        {
          goto next;
        }
        YS__COMMAND_MENU__add(t, r->id, 0, 1);
        if (p->a[k] == 0)
        {
          ((t->e + t->count) - 1)->cnt = 0;
          new_var = 6;
          ((t->e + t->count) - 1)->b5 = new_var;
        }
      }
      next:
      k++;

    }
    while (k < p->n);
  }
  YS__COMMAND_MENU__resync_cursor(t);
}
}  // namespace n001be9a0

// ---- 001beb00 from src/anon/batch_wcx2.cpp
namespace n001beb00 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VA14;
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
struct V62 {
    f32 x, y, z, w;
    V62() {}
    V62(const V62& o) { QCOPY(this, &o); }
} __attribute__((aligned(16)));
struct Snd64 { u8 pad[5]; u8 pri; };
struct Obj64 { u8 pad[32]; u32 fl; u8 pad2[348]; u8 m[2144]; YsCmdObj* pl; };
extern u8 ys_mutex_1[] asm("ys_mutex_1");
extern u8 D_00351eb8[] asm("D_00351eb8");
void func_001bc778(u8*) asm("func_001bc778");
s32 YS__MUTEX__is_lock(u8*, s32) asm("YS__MUTEX__is_lock");
s32 YS__MISSION__info_flag_bit1(void) asm("YS__MISSION__info_flag_bit1");
s32 func_001a36e0(s32) asm("func_001a36e0");
s32 func_001a3570(s32) asm("func_001a3570");
u16* func_001a3868(s32) asm("func_001a3868");
s32 YS__SACRIFICE__GetCommandStatus(u16*) asm("YS__SACRIFICE__GetCommandStatus");
Snd64* func_001bc780__91789(u8*, s32, s32, s32) asm("YS__COMMAND_MENU__add");
// Command menu: builds the Drive form sub menu. Unless locked by a mission, mutex or
// control flag, adds each owned form (slots 1-6) that is not fully blocked; forms with
// status 1 get priority 5.
void YS__FIELD_COMMAND__make_form(Obj64* o) asm("YS__FIELD_COMMAND__make_form");
void YS__FIELD_COMMAND__make_form(Obj64* o)
{
    if (o->fl & 0x20) return;
    u8* m = o->m;
    func_001bc778(m);
    if (YS__MUTEX__is_lock(ys_mutex_1, 1)) return;
    if (YS__MUTEX__is_lock(D_00351eb8, 0)) return;
    if (o->pl->ctl_cmd->flags & 0x20) return;
    if (YS__MISSION__info_flag_bit1()) return;
    o->fl |= 0x20;
    for (s32 i = 1; i < 7; i++) {
        s32 x = func_001a36e0(i);
        if (func_001a3570(x) <= 0) continue;
        u16* it = func_001a3868(x);
        s32 k = YS__SACRIFICE__GetCommandStatus(it);
        if (k != 2) {
            Snd64* s = func_001bc780__91789(m, *it, 0, 1);
            if (k == 1) s->pri = 5;
        }
        o->fl &= ~0x20;
    }
}
}  // namespace n001beb00

// ---- 001bec68 from src/anon/batch_w77.cpp
namespace n001bec68 {
void func_001bc778(YsCmdMenu*) asm("func_001bc778");
YsCmdObj* func_00176b20(s32) asm("func_00176b20");
s32 YS__OBJ__is_exist(YsCmdObj*) asm("YS__OBJ__is_exist");
u32 func_0016a070(YsCmdObj*) asm("func_0016a070");
u32 YS__OBJPART__GetTargetCommand(u32) asm("YS__OBJPART__GetTargetCommand");
void YS__COMMAND_MENU__add(YsCmdMenu*, u32, s32, s32) asm("YS__COMMAND_MENU__add");
// Builds the field command list (Triangle commands) from the party members that have a
// target command.
void YS__FIELD_COMMAND__make(u8* p) asm("YS__FIELD_COMMAND__make");
void YS__FIELD_COMMAND__make(u8* p)
{
    YsCmdMenu* q = &YS_CMDPLAYER(p)->menu[4];
    func_001bc778(q);
    for (s32 i = 0; i < 3; i++) {
        YsCmdObj* e = func_00176b20(i);
        if (!YS__OBJ__is_exist(e)) continue;
        if (e->flags_588 & 0x400000) continue;
        if (!e->sheet_p) continue;
        YS_CMDPLAYER(p)->target[q->count] = (u32)e;
        YS__COMMAND_MENU__add(q, YS__OBJPART__GetTargetCommand(func_0016a070(e)), 0, 1);
    }
}
}  // namespace n001bec68

// ---- 001bed30 from src/anon/tiny_wrappers_more.cpp
namespace n001bed30 {
u32 YS__LIMIT_TABLE__MakeMenu(u32, u32, u32, u32) asm("_Z25YS__LIMIT_TABLE__MakeMenujjjj");
u32 YS__FIELD_COMMAND__make_limit_menu(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z34YS__FIELD_COMMAND__make_limit_menujjjj");
u32 YS__FIELD_COMMAND__make_limit_menu(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__LIMIT_TABLE__MakeMenu(((u32)(a0) + 1080u), a1, a2, a3);
}
}  // namespace n001bed30

// .rodata 0x36dc88: alternate command ids, read by 0x1bed48.
extern const u16 R_0036dc88[4] asm("ys_field_command_alt_ids") = { 0x02ba, 0x02bd, 0x02c0, 0x02ab };

// ---- 001bed48 from src/anon/batch_w1835.cpp
namespace n001bed48 {
struct W1835Ent { u16 a; u16 type; s16 key; };
struct W1835Ctx { u8 pad[0x12]; u8 n; u8 pad2[0x34 - 0x13]; u16 ids[1]; };
struct W1835Res { u8 pad[6]; s8 idx; };
struct W1835Mode { u8 pad[0xb50]; s32 mode; };
struct W1835Self { u8 pad[0x268]; u8 sub[0x9e0 - 0x268]; W1835Mode* o; };
struct W1835Tbl { u8 pad[0x36f8]; u16 ids[4]; };
extern W1835Tbl save_data asm("save_data");
extern u16 ys_field_command_alt_ids[4] asm("ys_field_command_alt_ids");
void func_001bc778(void*) asm("func_001bc778");
W1835Res* YS__COMMAND_MENU__add(void*, u16, s32, s32) asm("YS__COMMAND_MENU__add");
W1835Ent* YS__COMMAND_ELEM__Get(u16) asm("YS__COMMAND_ELEM__Get");
W1835Ctx* func_00177850(W1835Mode*) asm("func_00177850");
// Builds the field command shortcut list: adds the commands set on the shortcut keys to
// the command menu.
void YS__FIELD_COMMAND__make_shortcut(W1835Self* self) asm("YS__FIELD_COMMAND__make_shortcut");
void YS__FIELD_COMMAND__make_shortcut(W1835Self* self) {
    void* sub = self->sub;
    s32 i = 0;
    func_001bc778(sub);
    W1835Tbl* t = &save_data;
    u16* alt = ys_field_command_alt_ids;
    u16* ids = t->ids;
    do {
        u16 id = *ids;
        W1835Ent* e = YS__COMMAND_ELEM__Get(id);
        s32 cnt;
        if (e->type == 3) {
            W1835Ctx* c = func_00177850(self->o);
            s32 j;
            cnt = 0;
            for (j = 0; j < c->n; j++) {
                if (c->ids[j] == e->key) cnt++;
            }
        } else {
            if (self->o->mode == 3) id = *alt;
            cnt = 1;
        }
        ids++;
        alt++;
        YS__COMMAND_MENU__add(sub, id, 0, cnt)->idx = i + 1;
        i++;
    } while (i < 4);
}
}  // namespace n001bed48

// ---- 001bee78 from src/anon/batch_w97.cpp
namespace n001bee78 {
s32 YS__CHANGEIN__CanExec(u8*) asm("YS__CHANGEIN__CanExec");
void func_001bc778(u8*) asm("func_001bc778");
u32 func_001a8bd0(s32) asm("func_001a8bd0");
u32 func_001a8c10(u32, s32) asm("func_001a8c10");
u32 func_0017e668(u32) asm("func_0017e668");
s32 YS__OBJ__is_exist(u32) asm("YS__OBJ__is_exist");
void func_00190878(u8*, u32, s32) asm("func_00190878");
u32 YS__OBJPART__GetChangeinCommand(u32) asm("YS__OBJPART__GetChangeinCommand");
void YS__COMMAND_MENU__add(u8*, u32, u8*, s32) asm("YS__COMMAND_MENU__add");
s32 YS__FRIEND__can_sacrifice(u32) asm("YS__FRIEND__can_sacrifice");
// Builds the party "change" command menu: adds an entry for each existing party member
// (slots 1 and 2), disabled (state 5) unless a change is allowed and that member can be
// swapped.
void YS__FIELD_COMMAND__make_changein(u8* p) asm("YS__FIELD_COMMAND__make_changein");
void YS__FIELD_COMMAND__make_changein(u8* p) {
    YsCmdMenu* list = &YS_CMDPLAYER(p)->menu[8];
    s32 flag = YS__CHANGEIN__CanExec(p);
    func_001bc778(list);
    u32 grp = func_001a8bd0(-1);
    for (s32 i = 1; i < 3; i++) {
        u32 m = func_001a8c10(grp, i);
        if (!m) continue;
        u32 c = func_0017e668(m);
        if (!YS__OBJ__is_exist(c)) continue;
        s32 n = list->count;
        u8* e = YS_CMDPLAYER(p)->changein_tgt[n];
        func_00190878(e, c, 0);
        YS__COMMAND_MENU__add(list, YS__OBJPART__GetChangeinCommand(m), e, 1);
        if (flag && YS__FRIEND__can_sacrifice(c)) continue;
        list->slot[n].state = 5;
    }
}
}  // namespace n001bee78

// ---- 001befa8 from src/anon/batch_w10.cpp
namespace n001befa8 {
void func_001bdc18(void*) asm("func_001bdc18");
void YS__PLAYER_COMMAND__open(void*, u32, s32) asm("YS__PLAYER_COMMAND__open");
void YS__FIELD_COMMAND__reset_special_command(u8* p) asm("YS__FIELD_COMMAND__reset_special_command");
void YS__FIELD_COMMAND__reset_special_command(u8* p) {
    func_001bdc18(p);
    YS__PLAYER_COMMAND__open(p, YS_CMDPLAYER(p)->menu_no, 0);
}
}  // namespace n001befa8

// ---- 001befd8 from src/anon/batch_w11.cpp
namespace n001befd8 {
struct P1be { u8 pad[2728]; u32 a; u32 b; };
void YS__PLAYER_COMMAND__close_all(void*) asm("YS__PLAYER_COMMAND__close_all");
void YS__PLAYER_COMMAND__open(void*, s32, s32) asm("YS__PLAYER_COMMAND__open");
// Field command menu for minigames: stores the settings and opens menu 10 only.
void YS__FIELD_COMMAND__set_minigame(P1be* p, u32 a, u32 b) asm("YS__FIELD_COMMAND__set_minigame");
void YS__FIELD_COMMAND__set_minigame(P1be* p, u32 a, u32 b) {
    p->a = a;
    p->b = b;
    YS__PLAYER_COMMAND__close_all(p);
    YS__PLAYER_COMMAND__open(p, 10, 0);
}
}  // namespace n001befd8

// ---- 001bf010 from src/anon/batch_wcx.cpp
namespace n001bf010 {
u8* YS__OBJ__SearchByPart(s32) asm("YS__OBJ__SearchByPart");
s32 YS__OBJ__is_exist(u8*) asm("YS__OBJ__is_exist");
void func_00190878(u8*, u8*, s32) asm("func_00190878");
void func_001bc778(u8*) asm("func_001bc778");
s32 func_001c8bb8(s8*) asm("func_001c8bb8");
u32 YS__SUMMON__get_tink_msg(s8) asm("YS__SUMMON__get_tink_msg");
void YS__COMMAND_MENU__add(u8*, u32, u8*, s32) asm("YS__COMMAND_MENU__add");
// Builds the command menu for Genie's form choice: adds a command for each available
// form.
u8* YS__FIELD_COMMAND__make_genie_form(u8* p) asm("YS__FIELD_COMMAND__make_genie_form");
u8* YS__FIELD_COMMAND__make_genie_form(u8* p)
{
    u8* o = YS__OBJ__SearchByPart(201);
    YS__OBJ__is_exist(o);
    func_00190878(p + 2704, o, 0);
    u8* q = p + 384;
    func_001bc778(q);
    s8 buf[16];
    s32 n = func_001c8bb8(buf);
    for (s32 i = 0; i < n; i++) YS__COMMAND_MENU__add(q, YS__SUMMON__get_tink_msg(buf[i]), p + 2704, 1);
    return q;
}
}  // namespace n001bf010

// ---- 001bf0c8 from src/anon/batch_w21.cpp
namespace n001bf0c8 {
void func_001bc778(void*) asm("func_001bc778");
void YS__COMMAND_MENU__make(void*, void*) asm("YS__COMMAND_MENU__make");
extern u8 D_00351248[] asm("D_00351248");
void YS__FIELD_COMMAND__rebuild_menu(u8* p) asm("YS__FIELD_COMMAND__rebuild_menu");
void YS__FIELD_COMMAND__rebuild_menu(u8* p) {
    func_001bc778(p + 1428);
    YS__COMMAND_MENU__make(p + 1428, D_00351248);
}
}  // namespace n001bf0c8

// ---- 001bf100 from src/anon/tiny_more2.cpp
namespace n001bf100 {
void YS__PLAYER_COMMAND__mask_ab0_set(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z32YS__PLAYER_COMMAND__mask_ab0_setjjjj");
void YS__PLAYER_COMMAND__mask_ab0_set(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a2; (void)a3; u32 v=YS_CMDPLAYER(a0)->cmd_mask; u32 bit=1u<<a1; v|=bit; YS_CMDPLAYER(a0)->cmd_mask = v; }
}  // namespace n001bf100

// ---- 001bf118 from src/anon/batch_w1668.cpp
namespace n001bf118 {
void YS__PLAYER_COMMAND__mask_ab0_clear(u8* p, s32 b) asm("YS__PLAYER_COMMAND__mask_ab0_clear");
void YS__PLAYER_COMMAND__mask_ab0_clear(u8* p, s32 b) {
    if (b == 0) { YS_CMDPLAYER(p)->cmd_mask = 0; return; }
    YS_CMDPLAYER(p)->cmd_mask &= ~(1 << b);
}
}  // namespace n001bf118

// ---- 001bf140 from src/anon/auto200_999.cpp
namespace n001bf140 {
// Command menu: returns 1 if command `a1` is masked (disabled).
u32 YS__PLAYER_COMMAND__mask_ab0_test(u32 a0, u32 a1) asm("_Z33YS__PLAYER_COMMAND__mask_ab0_testjj");
u32 YS__PLAYER_COMMAND__mask_ab0_test(u32 a0, u32 a1) {
    u32 ret = 0;
    if (a1 != 0) {
        u32 v = YS_CMDPLAYER(a0)->cmd_mask;
        u32 mask = 1u << a1;
        v &= mask;
        ret = v != 0;
    }
    return ret;
}
}  // namespace n001bf140

// ---- 001bf168 from src/anon/batch_w94.cpp
namespace n001bf168 {
void YS__OBJ__OBJ(u8*, u32, u32*, s32, u32, f32) asm("YS__OBJ__OBJ");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
extern u32 rand_state asm("rand_state");
extern u32 ys_prizebox_vtable[] asm("ys_prizebox_vtable");
static inline f32 frand(void) {
    u32 s = rand_state * 69069;
    rand_state = s;
    return (f32)s * 2.3283064e-10f;
}
static inline f32 rrange(f32 lo, f32 hi) {
    return lo + frand() * (hi - lo);
}
// Prize object constructor: random facing, item id, scale and its starting motion.
void prize_obj_ctor(u8* p, u32* src, u32 arg, u32 owner, f32 f) asm("prize_obj_ctor");
void prize_obj_ctor(u8* p, u32* src, u32 arg, u32 owner, f32 f) {
    YS__OBJ__OBJ(p, *src, src, 4, arg, rrange(-3.1415927f, 3.1415927f));
    YS_PRIZE(p)->flags_588 |= 0x40000;
    YS_PRIZE(p)->item = owner;
    YS_PRIZE(p)->scale_base = f;
    YS_PRIZE(p)->scale = f;
    *(u32*)p = (u32)ys_prizebox_vtable;
    YS_PRIZE(p)->flags_108 |= 2;
    YS_PRIZE(p)->state = 0;
    YS_PRIZE(p)->bounce = 0;
    YS_PRIZE(p)->getter = 0;
    func_0016bd60(p, 12);
}
}  // namespace n001bf168

// ---- 001bf270 from src/anon/batch_w253.cpp
namespace n001bf270 {
extern u32 rand_state asm("rand_state");
extern u32 ys_prizebox_vtable asm("ys_prizebox_vtable");
void YS__OBJ__OBJ(void*, u32, void*, s32, s32, f32) asm("YS__OBJ__OBJ");
void func_0016bd60(void*, s32) asm("func_0016bd60");
static inline f32 rf() { rand_state = rand_state * 0x10dcd; return (f32)rand_state * 2.3283064e-10f; }
static inline f32 rnd2(f32 lo, f32 w) { return lo + rf() * w; }
// Prize box (dropped item) constructor: random facing, item id, scale and its starting
// motion.
void YS__PRIZEBOX__PRIZEBOX(u8* a0, u32* a1, s32 a2, u32 a3, f32 f) asm("YS__PRIZEBOX__PRIZEBOX");
void YS__PRIZEBOX__PRIZEBOX(u8* a0, u32* a1, s32 a2, u32 a3, f32 f) {
    YS__OBJ__OBJ(a0, *a1, a1, 4, a2, rnd2(-3.1415927f, 6.2831855f));
    YS_PRIZE(a0)->flags_588 |= 0x40000;
    YS_PRIZE(a0)->item = a3;
    YS_PRIZE(a0)->scale_base = f;
    YS_PRIZE(a0)->scale = f;
    *(u32*)a0 = (u32)&ys_prizebox_vtable;
    YS_PRIZE(a0)->flags_108 |= 2;
    YS_PRIZE(a0)->state = 0;
    YS_PRIZE(a0)->bounce = 0;
    YS_PRIZE(a0)->getter = 0;
    func_0016bd60(a0, 12);
}
}  // namespace n001bf270

// ---- 001bf378 from src/anon/batch_w275.cpp
namespace n001bf378 {
struct V7e {
    f32 x, y, z, w;
    V7e() {}
    V7e(const V7e& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    V7e& operator=(const V7e& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
    f32 len() const { f32 r; asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(r) : "r"(this) : "$8", "memory"); return r; }
} __attribute__((aligned(16)));
static inline V7e operator-(const V7e& a, const V7e& b) {
    V7e r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
s32 is_result_0x883(void*) asm("is_result_0x883");
void YS__SIGNAL__Call(s32, s32) asm("YS__SIGNAL__Call");
V7e* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
V7e YS__OBJ__get_center_pos(void*) asm("YS__OBJ__get_center_pos");
void func_0016bd60(void*, s32) asm("func_0016bd60");
void* func_0016a070(void*) asm("func_0016a070");
void* YS__ITEM__WhereGet(void*, void*, s32) asm("YS__ITEM__WhereGet");
void YS__ITEM__Get(void*, void*, s32) asm("YS__ITEM__Get");
// Collects a prize (orb/munny) for object `t`: counts it or gives the item, starts its
// fly-to-getter animation timed by distance (30-60 frames) and changes its state.
void YS__PRIZEBOX__get(u8* p, u8* t) asm("YS__PRIZEBOX__get");
void YS__PRIZEBOX__get(u8* p, u8* t) {
    YS_PRIZE(p)->getter = (YsCmdObj*)t;
    if (is_result_0x883(p)) {
        if (YS_PRIZE(p)->getter->flags_588 & 0x80) YS__SIGNAL__Call(81, 1);
        YS_PRIZE(p)->getter->present_count++;
    } else {
        void* r = YS__ITEM__WhereGet((void*)YS_PRIZE(p)->item, func_0016a070(YS_PRIZE(p)->getter), 1);
        if (r) YS__ITEM__Get((void*)YS_PRIZE(p)->item, r, 0);
    }
    YS_PRIZE(p)->state |= 4;
    V7e* d = (V7e*)YS_PRIZE(p)->dir;
    *d = *YS__OBJ__get_pos(p) - YS__OBJ__get_center_pos(YS_PRIZE(p)->getter);
    f32 l = d->len() * 0.05f;
    l = l < 30.0f ? 30.0f : (l > 60.0f ? 60.0f : l);
    YS_PRIZE(p)->time_max = l;
    YS_PRIZE(p)->time = l;
    func_0016bd60(p, 13);
}
}  // namespace n001bf378

// ---- 001bf4e8 gap
namespace n001bf4e8 {
extern u8* ys_player asm("ys_player");
s32 YS__OBJ__is_exist(u8*) asm("YS__OBJ__is_exist");
s32 obj_is_blocked(u8*) asm("obj_is_blocked");
u32 YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
s32 YS__PRIZE__CanGet(u8*, u32, f32, f32) asm("YS__PRIZE__CanGet");
s32 is_result_0x883(u8*) asm("is_result_0x883");
u8* YS__ENEMY__Each(u8*) asm("YS__ENEMY__Each");
s32 YS__STATUS__IsPrizeDrain(void) asm("YS__STATUS__IsPrizeDrain");
s32 YS__STATUS__IsPeterpanPrizeDrain(void) asm("YS__STATUS__IsPeterpanPrizeDrain");
void YS__PRIZEBOX__get(u8*, u8*) asm("YS__PRIZEBOX__get");
static inline s32 hit(u8* o, u8* p) { return YS__PRIZE__CanGet(o, YS__OBJ__get_pos(p), 0.0f, 0.0f); }
// Prize pickup check: if the player exists and touches the prize (or prize drain is
// active), the player gets it; special prizes can also be picked up by enemies.
void func_001bf4e8(u8* p) asm("func_001bf4e8");
void func_001bf4e8(u8* p) {
    u8* o = ys_player;
    if (!YS__OBJ__is_exist(o)) return;
    if (YS_CMDOBJ(o)->flags_588 & 0x2000000) return;
    if (YS_PRIZE(p)->state & 4) return;
    if (!obj_is_blocked(p)) return;
    if (!hit(o, p)) {
        if (is_result_0x883(p)) {
            for (o = 0; (o = YS__ENEMY__Each(o)) != 0;) {
                if (hit(o, p)) { YS__PRIZEBOX__get(p, o); return; }
            }
            return;
        }
        if (!YS__STATUS__IsPrizeDrain() && !YS__STATUS__IsPeterpanPrizeDrain()) return;
    }
    YS__PRIZEBOX__get(p, o);
}
}  // namespace n001bf4e8

// ---- 001bf620 from src/anon/batch_w55.cpp
namespace n001bf620 {
struct EntW55 { u32 id; f32 f; };
u8* func_0016e920(u32) asm("func_0016e920");
u8* YS__ITEM_TABLE__Get(u32) asm("YS__ITEM_TABLE__Get");
extern EntW55 ys_prizebox_model_scales[] asm("ys_prizebox_model_scales");
void* func_001050d8(u32) asm("func_001050d8");
void YS__PRIZEBOX__PRIZEBOX(void*, u8*, u32, u32, f32) asm("YS__PRIZEBOX__PRIZEBOX");
// Creates a prize box for the item at its model scale.
void* YS__PRIZEBOX__Appear(u32 a, u32 b) asm("YS__PRIZEBOX__Appear");
void* YS__PRIZEBOX__Appear(u32 a, u32 b) {
    EntW55* e = &ys_prizebox_model_scales[YS__ITEM_TABLE__Get(a)[22]];
    void* m = func_001050d8(2544);
    YS__PRIZEBOX__PRIZEBOX(m, func_0016e920(e->id), b, a, e->f);
    return m;
}
}  // namespace n001bf620

// ---- 001bf6a8 from src/anon/batch_w49.cpp
namespace n001bf6a8 {
u8* YS__OBJ__Each(u8*) asm("YS__OBJ__Each");
typedef void (*Fn1bf6a8)(u8*);
// Removes every prize box flagged for collection.
void YS__PRIZEBOX__ClearAll(void) asm("YS__PRIZEBOX__ClearAll");
void YS__PRIZEBOX__ClearAll(void) {
    u8* n = 0;
    while ((n = YS__OBJ__Each(n)) != 0)
        if (YS_PRIZE(n)->flags_588 & 0x40000) (*(Fn1bf6a8*)(*(u8**)n + 40))(n);
}
}  // namespace n001bf6a8

// ---- 001bf710 gap
namespace n001bf710 {
extern u32 rand_state asm("rand_state");
static inline f32 frand(void) {
    u32 s = rand_state * 69069;
    rand_state = s;
    return (f32)s * 2.3283064e-10f;
}
static inline f32 rrange(f32 lo, f32 hi) {
    return lo + frand() * (hi - lo);
}
void YS__ACTION_JUMP__start(u8*, u8*) asm("YS__ACTION_JUMP__start");
// Starts a prize jump: pops the prize up with a random sideways speed.
void func_001bf710(u8* a, u8* o) asm("func_001bf710");
void func_001bf710(u8* a, u8* o) {
    YS__ACTION_JUMP__start(a, o);
    YS_PRIZE(o)->vel[0] = rrange(-5.0f, 5.0f);
    YS_PRIZE(o)->vel[2] = rrange(-5.0f, 5.0f);
    YS_PRIZE(o)->vel[1] = rrange(-15.0f, -10.0f);
}
}  // namespace n001bf710

// ---- 001bf890 gap
namespace n001bf890 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QV {
    f32 x, y, z, w;
    QV() {}
    QV(const QV& o) { QCOPY(this, &o); }
    QV& operator=(const QV& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
static inline QV ScaleQ(const QV& a, f32 k) {
    QV r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "f"(k) : "$8", "memory");
    return r;
}
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
// Prize motion: adds gravity (capped), slows the sideways speed, and returns this
// frame's movement.
QV func_001bf890(u32, u8* o) asm("func_001bf890");
QV func_001bf890(u32, u8* o) {
    f32 v = YS_PRIZE(o)->vel[1];
    if (0.0f < v) YS_PRIZE(o)->flags_108 &= ~2;
    f32 y = v + 1.5f;
    YS_PRIZE(o)->vel[1] = (y < 25.0f) ? y : 25.0f;
    YS_PRIZE(o)->vel[0] *= 0.97f;
    YS_PRIZE(o)->vel[2] *= 0.97f;
    return ScaleQ(*(QV*)YS_PRIZE(o)->vel, dk_vsync_func_frame_time);
}
#undef QCOPY
}  // namespace n001bf890

// ---- 001bf930 from src/anon/batch_w66.cpp
namespace n001bf930 {
u32 YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
void sound_create_se_at_pos(s32, u32) asm("sound_create_se_at_pos");
// Prize box landing: bounces it up (at 80% speed) while it falls fast, playing a sound
// on the first two bounces; then stops it and marks it as landed.
void YS__ACTION_PRIZEBOX__land(u32, u8* p) asm("YS__ACTION_PRIZEBOX__land");
void YS__ACTION_PRIZEBOX__land(u32, u8* p) {
    f32 v = YS_PRIZE(p)->vel[1];
    if (2.5f < v) {
        YS_PRIZE(p)->vel[1] = v * -0.8f;
        s32 c = YS_PRIZE(p)->bounce;
        if (c < 2) {
            sound_create_se_at_pos(14, YS__OBJ__get_pos(p));
            c = YS_PRIZE(p)->bounce;
        }
        YS_PRIZE(p)->bounce = c + 1;
    } else {
        YS_PRIZE(p)->state |= 1;
        asm volatile("vsub.wxyz $vf1,$vf0,$vf0\n\tsqc2 $vf1,0(%0)" : : "r"(YS_PRIZE(p)->vel) : "memory");
    }
    YS_PRIZE(p)->flags_108 |= 0x8000000;
}
}  // namespace n001bf930

// ---- 001bf9d8 gap
namespace n001bf9d8 {
u32 YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
void sound_create_se_at_pos(s32, u32) asm("sound_create_se_at_pos");
void func_001bf9d8(u32, u8* p) asm("func_001bf9d8");
void func_001bf9d8(u32, u8* p) {
    YS_PRIZE(p)->flags_108 |= 3;
    sound_create_se_at_pos(18, YS__OBJ__get_pos(p));
}
}  // namespace n001bf9d8

// ---- 001bfa08 from src/anon/batch_w293.cpp
namespace n001bfa08 {
inline void* operator new[](unsigned int, void* p) { return p; }
inline void* operator new(unsigned int, void* p) { return p; }
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QWord {
    f32 v[4];
    QWord() {}
    QWord(const QWord& o) { QCOPY(this, &o); }
    QWord& operator=(const QWord& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
static inline void ScaleTo(QWord* r, const QWord& a, f32 k)
{
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(r), "r"(&a), "f"(k) : "$8", "memory");
}
static inline void AddTo(QWord* r, const QWord& a, const QWord& b)
{
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(r), "r"(&a), "r"(&b) : "memory");
}
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
s32 YS__OBJ__is_exist(u32) asm("YS__OBJ__is_exist");
f32 sinf(f32) asm("sinf");
void YS__OBJ__get_dir(QWord*, u8*) asm("YS__OBJ__get_dir");
void func_0016aeb8(u8*, f32) asm("func_0016aeb8");
void YS__OBJ__get_center_pos(QWord*, u32) asm("YS__OBJ__get_center_pos");
void func_0016ace0(u8*, QWord*) asm("func_0016ace0");
u32 item_make_message_static(u32, s32) asm("item_make_message_static");
void dk__TREASURE_INFO__openPrizeInfo(u32) asm("dk__TREASURE_INFO__openPrizeInfo");
typedef void (*VF8)(u8*);
// Controls the "got prize box" action: scales the prize at the object, then opens the
// prize info message with the item name.
void YS__ACTION_PRIZEBOX_GET__control(u8* a0, u8* p) asm("YS__ACTION_PRIZEBOX_GET__control");
void YS__ACTION_PRIZEBOX_GET__control(u8* a0, u8* p)
{
    YS_PRIZE(p)->time -= dk_vsync_func_frame_time;
    f32 r;
    if (YS__OBJ__is_exist((u32)YS_PRIZE(p)->getter) && 0.0f < (r = YS_PRIZE(p)->time)) {
        f32 t = r / YS_PRIZE(p)->time_max;
        f32 one = 1.0f;
        f32 pi = 3.14159274f;
        t = one - sinf((one - t) * pi * 0.5f);
        QWord v, s, w;
        ScaleTo(&s, *(QWord*)YS_PRIZE(p)->dir, t);
        v = s;
        v.v[1] -= sinf(t * pi) * 50.0f;
        YS__OBJ__get_dir(&s, p);
        func_0016aeb8(p, s.v[3] + (one - t) * 0.52359873f);
        YS__OBJ__get_center_pos(&w, (u32)YS_PRIZE(p)->getter);
        AddTo(&s, w, v);
        func_0016ace0(p, &s);
        if (t < 0.1f) {
            t *= 9.99999905f;
            YS_PRIZE(p)->scale = YS_PRIZE(p)->scale_base * t;
        }
        return;
    }
    u32 h = YS_PRIZE(p)->item;
    if (h) dk__TREASURE_INFO__openPrizeInfo(item_make_message_static(h, -1));
    ((VF8)(*(void***)p)[8])(p);
}
}  // namespace n001bfa08

// .rodata 0x36dcf8: (model id, scale) table, read by 0x1bf620.
struct R_EntW55 { u32 id; f32 f; };
extern const R_EntW55 R_0036dcf8[12] asm("ys_prizebox_model_scales") = {
    { 0x3b9, 1.6f }, { 0x3b9, 2.3f }, { 0x3b9, 3.2f },
    { 0x3bb, 1.6f }, { 0x3bb, 2.3f }, { 0x3bb, 3.2f },
    { 0x3ba, 1.6f }, { 0x3ba, 2.3f }, { 0x3ba, 3.2f },
    { 0x3b8, 1.6f }, { 0x3b8, 2.3f }, { 0x3b8, 3.2f },
};

// ---- 001bfbd8 from src/anon/batch_w60.cpp
namespace n001bfbd8 {
void YS__OBJENTRY__ReadRequest(s32, s32, s32) asm("YS__OBJENTRY__ReadRequest");
// Queues the reads of the prize box object files.
void YS__PRIZEBOX__Read(void) asm("YS__PRIZEBOX__Read");
void YS__PRIZEBOX__Read(void) {
    YS__OBJENTRY__ReadRequest(952, -1, 30);
    YS__OBJENTRY__ReadRequest(953, -1, 30);
    YS__OBJENTRY__ReadRequest(954, -1, 30);
    YS__OBJENTRY__ReadRequest(955, -1, 30);
}
}  // namespace n001bfbd8

// ---- 001bfc28 from src/anon/batch_w49.cpp
namespace n001bfc28 {
void ys_prizebox_get_all(void) asm("_Z19ys_prizebox_get_allv");
u8* YS__OBJ__Each(u8*) asm("YS__OBJ__Each");
extern u32 ys_player asm("ys_player");
void YS__PRIZEBOX__get(u8*, u32) asm("YS__PRIZEBOX__get");
// Collects every prize box that is flagged for collection, giving it to Sora.
void ys_prizebox_get_all(void) {
    u32 v = ys_player;
    u8* n = 0;
    while ((n = YS__OBJ__Each(n)) != 0)
        if (YS_PRIZE(n)->flags_588 & 0x40000) YS__PRIZEBOX__get(n, v);
}
}  // namespace n001bfc28

// ---- 001bfca0 from src/anon/tiny_jal_wrappers.cpp
namespace n001bfca0 {
u32 func_0016a020(u32, u32, u32, u32) asm("_Z13func_0016a020jjjj");
// Returns whether the object kind is 0x883.
u32 is_result_0x883(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z15is_result_0x883jjjj");
u32 is_result_0x883(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = func_0016a020(r4, r5, r6, r7);
    r2 = (u32)(r2 ^ 0x0883u);
    r2 = ((u32)r2 < 0x00000001u);
    return r2;
}
}  // namespace n001bfca0

// ---- 001bfcc8 from src/anon/batch_w60.cpp
namespace n001bfcc8 {
void YS__OBJ__get_target_pos(void*, void*) asm("YS__OBJ__get_target_pos");
void YS__OBJENTRY__Appear(s32, void*, f32) asm("YS__OBJENTRY__Appear");
void YS__SIGNAL__Call(s32, s32) asm("YS__SIGNAL__Call");
// Treasure box: drops up to `n` prizes at the box position, takes them off its prize
// count, and signals when it was flagged to.
void YS__PRIZEBOX__DropNmPresent(u8* p, s32 n) asm("YS__PRIZEBOX__DropNmPresent");
void YS__PRIZEBOX__DropNmPresent(u8* p, s32 n) {
    u8 buf[16];
    s32 i;
    if (!n) return;
    YS__OBJ__get_target_pos(buf, p);
    if (YS_CMDOBJ(p)->present_count < n) n = YS_CMDOBJ(p)->present_count;
    for (i = 0; i < n; i++) YS__OBJENTRY__Appear(2179, buf, 0.0f);
    YS_CMDOBJ(p)->present_count -= n;
    if (YS_CMDOBJ(p)->flags_588 & 0x80) YS__SIGNAL__Call(80, n);
}
}  // namespace n001bfcc8

// ---- 001bfd60 from src/anon/batch_w1734.cpp
namespace n001bfd60 {
struct Slot_1bfd60 { int id; int pad[3]; };
// Part colour: returns the work slot for id `v`, taking a free slot if it has none.
Slot_1bfd60* YS__PARTS_COLOR__get_work(Slot_1bfd60* p, int v) asm("YS__PARTS_COLOR__get_work");
Slot_1bfd60* YS__PARTS_COLOR__get_work(Slot_1bfd60* p, int v) {
    Slot_1bfd60* empty = 0;
    for (int i = 0; i < 8; i++) {
        if (p[i].id == v) return &p[i];
        if (p[i].id == 0) empty = &p[i];
    }
    empty->id = v;
    return empty;
}
}  // namespace n001bfd60


// ---- 001bfda0 (was whole asm in src/anon/batch_w3910.s)
// Fading colour slots: each live slot's colour is faded toward grey by its fader value and modulated by *src.
// The by-value parameter of operator* is `const`: its copy MEM is then unchanging, so sched1 may move the
// copy above the faded-colour stores while cse still drops their forwarding (retail g reload, r,b,a andi).
namespace n001bfda0 {
struct Col {
    u8 r, g, b, a;
    void Set(s32 ar, s32 ag, s32 ab, s32 aa) { r = ar; g = ag; b = ab; a = aa; }
    Col operator*(const Col t) const { Col c; c.r = r * t.r >> 7; c.g = g * t.g >> 7; c.b = b * t.b >> 7; c.a = a * t.a >> 7; return c; }
};
struct Fader { f32 v; f32 spd; };
struct Ent { s32 id; Col c; Fader f; };
struct Out { s32 id; Col c; };
struct Blk { Ent e[8]; Out o[9]; };
s32 YS__FADE__exec(Fader*) asm("YS__FADE__exec");
static inline bool isMoving(Ent* p) { return p->f.spd != 0.0f; }
static inline Col scale(Ent* p) {
    f32 k = p->f.v;
    Col c;
    c.Set((s32)((f32)(p->c.r - 0x80) * k) + 0x80, (s32)((f32)(p->c.g - 0x80) * k) + 0x80,
          (s32)((f32)(p->c.b - 0x80) * k) + 0x80, (s32)((f32)(p->c.a - 0x80) * k) + 0x80);
    return c;
}
// Builds the draw colour list for model part colours: updates each of the 8 fades
// (dropping finished ones) and writes part id and scaled colour. Returns the list or
// null if empty.
Out* YS__PARTS_COLOR__make_draw_color(Blk* blk, Col* src) asm("YS__PARTS_COLOR__make_draw_color");
Out* YS__PARTS_COLOR__make_draw_color(Blk* blk, Col* src) {
    s32 n = 0;
    for (s32 i = 0; i < 8; i++) {
        Ent* p = &blk->e[i];
        if (p->id) {
            Fader* f = &p->f;
            if (isMoving(p)) {
                YS__FADE__exec(f);
                if (p->f.v == 0.0f) { p->id = 0; continue; }
            }
            blk->o[n].id = p->id;
            blk->o[n].c = scale(p) * *src;
            n++;
        }
    }
    Out* r = 0;
    if (n) { r = blk->o; blk->o[n].id = 0; }
    return r;
}
}  // namespace n001bfda0
