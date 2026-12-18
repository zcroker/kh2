/*
 * System overview: item use and item commands (YS::ITEM).
 * What it does in the game: uses an item on a party member (or the whole party for some items),
 *   applying HP, MP, Drive and stat effects; checks whether an item can be used; refills the battle
 *   item slots from the stock; builds item name messages with icons; and fills the Items entries of
 *   the battle command menu.
 * Main functions: YS__ITEM__Use/UseSub, CanUse/CanUseSub, MakeMessage and item_make_message_static,
 *   GetCommand, GetForm, item_take_backyard_of_kind, item_command_list_add, the party refill
 *   (func_001a3710).
 * Globals: saveram_battle, save_data.
 * Connections: the battle save records (unit_00188848.cpp) and the battle command menu.
 * Struct layouts: src/anon/unit_001a2a50_structs.hpp.
 */
#include "../common/types.h"
#include "unit_001a2a50_structs.hpp"

// YS::ITEM (0x1a2a50-0x1a3a50): item use, counts and the item command list. Each function keeps
// the declarations of the source it was matched in (namespace iN); every external symbol is bound
// by asm label. Its data: two form/item u16 tables in .rodata (0x36d458) and the 32-byte command
// message buffer in .bss (0x1c6cac0).

static const u16 ys_item_form_to_item[8] = { 0x0000, 0x001a, 0x001b, 0x0233, 0x001f, 0x001d, 0x001e, 0x0000 };
static const u16 ys_item_magic_to_item[6] = { 0x0015, 0x0016, 0x0017, 0x0018, 0x0057, 0x0058 };
static u8 ys_item_command_message_buffer[32];

// 001a2a50
namespace i0 {
void YS__ITEM__UseSub(void*, s32, s32, s32) asm("YS__ITEM__UseSub");
s32 id_in_range_5_7_131(s32) asm("id_in_range_5_7_131");
void* YS__ITEM_TABLE__Get(s32) asm("YS__ITEM_TABLE__Get");
void* func_001a8bd0(s32) asm("func_001a8bd0");
s32 func_001a8c10(void*, s32) asm("func_001a8c10");
// Uses item `id` from `a` on `b`: normal items apply once; items 5-7 and 131 (party-
// wide) apply to each of the 4 party members. Returns 1 if used on someone other than
// `b`.
s32 YS__ITEM__Use(s32 id, s32 a, s32 b, s32 c) asm("YS__ITEM__Use");
s32 YS__ITEM__Use(s32 id, s32 a, s32 b, s32 c)
{
    s32 r = 0;
    void* w = YS__ITEM_TABLE__Get(id);  // table24_find_by_id
    if (!id_in_range_5_7_131(id)) {  // id_in_range_5_7_131
        YS__ITEM__UseSub(w, a, b, c);
        if (a != b) r = 1;
    } else {
        void* g = func_001a8bd0(-1);
        for (s32 i = 0; i < 4; i++) {
            a = func_001a8c10(g, i);
            if (a) {
                YS__ITEM__UseSub(w, a, b, c);
                if (a != b) r = 1;
            }
        }
    }
    return r;
}
}  // namespace i0

// 001a2b50
namespace i1 {
struct W2040Req { u16 type; u16 pad; u16 val; };
struct W2040Unit { s32 f0; s32 f4; u8 pad[0x184 - 8]; s32 f184; };
W2040Unit* YS__SHEET__AllocPart(s32, s32) asm("YS__SHEET__AllocPart");
void YS__SHEET__Free(W2040Unit*) asm("YS__SHEET__Free");
void YS__SHEET__add_hp(W2040Unit*, s32, s32, s32) asm("YS__SHEET__add_hp");
void YS__SHEET__add_mp(W2040Unit*, s32, s32) asm("YS__SHEET__add_mp");
void YS__SHEET__add_drive(W2040Unit*, s32, s32) asm("YS__SHEET__add_drive");
void YS__SHEET__add_attack(W2040Unit*, s32, s32) asm("YS__SHEET__add_attack");
void YS__SHEET__add_wisdom(W2040Unit*, s32, s32) asm("YS__SHEET__add_wisdom");
void YS__SHEET__add_defence(W2040Unit*, s32, s32) asm("YS__SHEET__add_defence");
void YS__SHEET__add_ap(W2040Unit*, s32, s32) asm("YS__SHEET__add_ap");
// Applies the effect of item `id` with strength `pct`: adds HP, MP, Drive, attack,
// magic, defence or AP to the member's stats. `other` is probably the target member.
void YS__ITEM__UseSub(W2040Req* r, s32 id, s32 other, s32 pct) asm("YS__ITEM__UseSub");
void YS__ITEM__UseSub(W2040Req* r, s32 id, s32 other, s32 pct) {
    W2040Unit* o = YS__SHEET__AllocPart(id, -1);
    s32 flag;
    s32 val;
    s32 a, b;
    if (o == 0) return;
    flag = 0;
    if (other != 0) flag = other != id;
    val = r->val;
    a = (o->f4 * val * pct + 9999) / 10000;
    b = (o->f184 * val * pct + 9999) / 10000;
    switch (r->type) {
    case 1: case 2: case 5:
        YS__SHEET__add_hp(o, a, 0, flag);
        break;
    case 3: case 6:
        YS__SHEET__add_mp(o, b, flag);
        break;
    case 4: case 7:
        YS__SHEET__add_hp(o, a, 0, flag);
        YS__SHEET__add_mp(o, b, 0);
        break;
    case 131:
        YS__SHEET__add_hp(o, o->f4, 0, flag);
        YS__SHEET__add_mp(o, b, 0);
        break;
    case 274: case 275:
        YS__SHEET__add_drive(o, r->val * 100, flag);
        break;
    case 276:
        YS__SHEET__add_attack(o, val, flag);
        break;
    case 277:
        YS__SHEET__add_wisdom(o, val, flag);
        break;
    case 278:
        YS__SHEET__add_defence(o, val, flag);
        break;
    case 279:
        YS__SHEET__add_ap(o, val, flag);
        break;
    }
    YS__SHEET__Free(o);
}
}  // namespace i1

// 001a2d78
namespace i2 {
s32 YS__ITEM__CanUseSub(void*, s32) asm("YS__ITEM__CanUseSub");
s32 id_in_range_5_7_131(s32) asm("id_in_range_5_7_131");
void* YS__ITEM_TABLE__Get(s32) asm("YS__ITEM_TABLE__Get");
void* func_001a8bd0(s32) asm("func_001a8bd0");
s32 func_001a8c10(void*, s32) asm("func_001a8c10");
// Returns 1 if item `id` can be used on target `a`; for party-wide items (ids 5-7, 131)
// checks each party member.
s32 YS__ITEM__CanUse(s32 id, s32 a) asm("YS__ITEM__CanUse");
s32 YS__ITEM__CanUse(s32 id, s32 a)
{
    s32 r = 0;
    void* w = YS__ITEM_TABLE__Get(id);  // table24_find_by_id
    if (!id_in_range_5_7_131(id)) {  // id_in_range_5_7_131
        r = YS__ITEM__CanUseSub(w, a);
    } else {
        void* g = func_001a8bd0(-1);
        for (s32 i = 0; i < 4; i++) {
            a = func_001a8c10(g, i);
            if (a) r = r || YS__ITEM__CanUseSub(w, a);
        }
    }
    return r;
}
}  // namespace i2

// 001a2e50
namespace i3 {
bool YS__SHEET__is_mpdrive(u8*) asm("_Z21YS__SHEET__is_mpdrivejjjj");
static inline bool IsFullA(u8* p) { return YS_SHEET(p)->hp >= YS_SHEET(p)->max_hp; }
static inline bool HasC(u8* p) { return p[433] < p[434]; }
static inline bool IsFullB(u8* p) { return !YS__SHEET__is_mpdrive(p) && YS_SHEET(p)->mp >= YS_SHEET(p)->max_mp; }
u8* YS__SHEET__AllocPart(s32, s32) asm("YS__SHEET__AllocPart");
void YS__SHEET__Free(u8*) asm("YS__SHEET__Free");
bool YS__SHEET__is_attack_max(u8*) asm("YS__SHEET__is_attack_max");
bool YS__SHEET__is_wisdom_max(u8*) asm("YS__SHEET__is_wisdom_max");
bool YS__SHEET__is_defence_max(u8*) asm("YS__SHEET__is_defence_max");
bool YS__SHEET__is_ap_max(u8*) asm("YS__SHEET__is_ap_max");
// Tests whether item `id` can be used on the target in `req`: HP/MP not full, stats not
// at their max (for stat-up items). Returns true if it can be used.
bool YS__ITEM__CanUseSub(u16* req, s32 id) asm("YS__ITEM__CanUseSub");
bool YS__ITEM__CanUseSub(u16* req, s32 id) {
    bool r = false;
    u8* p = YS__SHEET__AllocPart(id, -1);  // state_dispatch_0_1_14
    if (!p) return false;
    switch (*req) {
    case 1: case 2: case 5:
        r = !IsFullA(p);
        break;
    case 3: case 6:
        r = !IsFullB(p);
        break;
    case 4: case 7: case 131:
        r = !(IsFullA(p) && IsFullB(p));
        break;
    case 274: case 275:
        r = HasC(p);
        break;
    case 276: r = !YS__SHEET__is_attack_max(p); break;
    case 277: r = !YS__SHEET__is_wisdom_max(p); break;
    case 278: r = !YS__SHEET__is_defence_max(p); break;
    case 279: r = !YS__SHEET__is_ap_max(p); break;
    }
    YS__SHEET__Free(p);
    return r;
}
}  // namespace i3

// 001a3018 (matched as C)
namespace i4 {
typedef struct { u8 pad[0x1090]; u8 tbl[0x140]; u32 bits[8]; } G3018;
typedef struct { u8 f0, f1, kind, flags; u8 pad[14]; u16 id; } P3018;
typedef struct { u8 pad[0x12]; u8 n; u8 pad2[0x21]; u16 a[8]; u16 b[8]; } Q3018;
extern G3018 saveram_battle asm("saveram_battle");
Q3018* YS__SAVERAM_BATTLE__get_partram(G3018*, u32) asm("_Z31YS__SAVERAM_BATTLE__get_partramjjjj");
P3018* YS__ITEM_TABLE__Get(void) asm("YS__ITEM_TABLE__Get");
// Decides where picking up item `arg0` (count `arg2`) puts it: returns party member `arg1` when it
// fits that member's slots (or is kind 19), 100 for the stock while the stock count stays below
// 100, else 0. Flagged unique items go to the stock (100) only when not owned yet.
s32 YS__ITEM__WhereGet(u32 arg0, u32 arg1, u32 arg2, u32 arg3) asm("_Z18YS__ITEM__WhereGetjjjj");
s32 YS__ITEM__WhereGet(u32 arg0, u32 arg1, u32 arg2, u32 arg3)
{
    P3018* p = YS__ITEM_TABLE__Get();
    G3018* g = &saveram_battle;
    u32 flags = p->flags;
    if ((flags & 1) == 1) {  // C++: a plain 'flags & 1' test keeps an extra andi 0xff
        u16 id = p->id;
        u32* bs = g->bits;
        if (bs[id >> 5] & (1 << (id & 31))) goto zero;
        if (arg2 == 1) return 100;
        goto zero;
    }
    if (arg1 != 100 && arg2 == 1) {
        Q3018* q = YS__SAVERAM_BATTLE__get_partram(g, arg1);
        if (q) {
            u8 t = p->kind;
            if (t != 0) {
                if (t == 19) return arg1;
            } else {
                s32 i;
                for (i = 0; i < q->n; i++) {
                    if (q->a[i] == 0) {
                        if (q->b[i] == arg0 || q->b[i] == 0) return arg1;
                    }
                }
            }
        }
    }
    if ((s32)(g->tbl[p->id] + arg2) < 100) return 100;
zero:
    return 0;
}
}  // namespace i4

// 001a3168: YS::ITEM::CanGet
namespace i5 {
u32 YS__ITEM__WhereGet(u32, u32, u32, u32) asm("_Z18YS__ITEM__WhereGetjjjj");
// Returns whether the item can be found somewhere (has a known place to get it).
u32 func_001a3168(u32 a0, u32 a1, u32 a2, u32 a3) asm("_ZN2YS4ITEM6CanGetEiii");
u32 func_001a3168(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = YS__ITEM__WhereGet(r4, r5, r6, r7);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}
}  // namespace i5

// 001a3188
namespace i6 {
struct R3188 { u8 b0, b1, b2, b3; u8 pad[14]; u16 id; };
struct Bits3188 { u32 w[1]; void set(u32 i) { w[i >> 5] |= 1 << (i & 31); } };
struct S3188 { u8 pad[0x1898]; Bits3188 bits; };
extern S3188 saveram_battle asm("saveram_battle");
void YS__PARTRAM__add_item(void*, void*) asm("YS__PARTRAM__add_item");
void func_00188b68(void*, void*, u8) asm("func_00188b68");
void* YS__SAVERAM_BATTLE__get_partram(void*, s32) asm("YS__SAVERAM_BATTLE__get_partram");
s32 YS__ITEM__WhereGet(void*, s32, s32) asm("_Z18YS__ITEM__WhereGetjjjj");
void YS__ITEM__GetBackyard(void*, s32) asm("YS__ITEM__GetBackyard");
void item_command_list_add(void*) asm("item_command_list_add");
R3188* YS__ITEM_TABLE__Get(void*, s32) asm("YS__ITEM_TABLE__Get");
// Gives item `a1` to the player: puts it in the backyard (stock) or in the party member's RAM
// (also adding it to the item command list for members 1 and 14) and marks it obtained. Returns 0
// if there is nowhere to put it, else 1.
s32 YS__ITEM__Get(void* a0, s32 a1, u8 a2) asm("YS__ITEM__Get");
s32 YS__ITEM__Get(void* a0, s32 a1, u8 a2) {
    R3188* r = YS__ITEM_TABLE__Get(a0, a1);  // table24_find_by_id
    S3188* g = &saveram_battle;
    s32 n = YS__ITEM__WhereGet(a0, a1, 1);
    u32 one = 1;
    if (n == 0) return 0;
    if (r->b3 & one) goto A;
    if (n == 100) {
A:
        YS__ITEM__GetBackyard(a0, 1);
    } else {
        void* v = YS__SAVERAM_BATTLE__get_partram(g, n);
        switch (r->b2) {
        case 0:
            YS__PARTRAM__add_item(v, a0);
            if (n == 1 || n == 14) item_command_list_add(a0);
            break;
        case 19:
            func_00188b68(v, a0, a2);
            break;
        }
    }
    if (r->b3 & one) return 1;
    g->bits.set(r->id);
    return 1;
}
}  // namespace i6

// 001a32c8
namespace i7 {
typedef struct W1925_G1 { u8 pad[0x1090]; u8 cnt[0x140]; u32 bits[1]; } W1925_G1;
typedef struct W1925_G2s { u8 pad[8]; u16 slot[3]; } W1925_G2s;
typedef struct W1925_G2 { u8 pad[0x36f0]; W1925_G2s s; } W1925_G2;
typedef struct W1925_It { u8 pad[2]; u8 type; u8 flags; u8 pad2[0xc]; u16 v; u16 id; } W1925_It;
extern W1925_G2 save_data asm("save_data");
extern W1925_G1 saveram_battle asm("saveram_battle");
static inline bool W1925_isf(W1925_It* it) { return it->flags & 1; }
void YS__PROGRESS__CheckPooh(s32) asm("YS__PROGRESS__CheckPooh");
void YS__PROGRESS__CheckLM(void) asm("YS__PROGRESS__CheckLM");
void func_001a3168(s32, s32, s32) asm("_ZN2YS4ITEM6CanGetEiii");
void YS__ITEM__GetForm(W1925_It*) asm("YS__ITEM__GetForm");
void item_command_list_add(s32) asm("item_command_list_add");
W1925_It* YS__ITEM_TABLE__Get(s32) asm("YS__ITEM_TABLE__Get");
// Gives item `id` (count `n`) to the player in the background: adds it to the stock, the
// item command list, drive forms or special progress (Pooh, Atlantica).
void YS__ITEM__GetBackyard(s32 id, s32 n) asm("YS__ITEM__GetBackyard");
void YS__ITEM__GetBackyard(s32 id, s32 n)
{
    s32 had = 0;
    W1925_It* it = YS__ITEM_TABLE__Get(id);
    func_001a3168(id, 100, n);
    W1925_G1* g = &saveram_battle;
    if (W1925_isf(it)) {
        u16 k = it->id;
        u32* bits = g->bits;
        bits[k >> 5] |= 1 << (k & 0x1f);
    } else {
        had = g->cnt[it->id];
        g->cnt[it->id] += n;
    }
    if (id == 32) YS__PROGRESS__CheckPooh(-1);
    switch (it->type) {
    case 0: item_command_list_add(id); return;
    case 21: YS__ITEM__GetForm(it); return;
    case 18:
        if (had == 0) {
            W1925_G2* g2 = &save_data;
            W1925_G2s* s = &g2->s;
            for (s32 i = 0; i < 3; i++) {
                if (s->slot[i] == 0) { s->slot[i] = it->v; break; }
            }
        }
        YS__PROGRESS__CheckLM();
        return;
    }
}
}  // namespace i7

// 001a3458: YS::ITEM::Reduce
namespace i8 {
void YS__ITEM__ReduceBackyard(s32, s32) asm("YS__ITEM__ReduceBackyard");
u8* YS__SAVERAM_BATTLE__get_partram(void*) asm("YS__SAVERAM_BATTLE__get_partram");
extern u8 saveram_battle[] asm("saveram_battle");
// Removes an item from the party's item slots (or from the stock when `b` is 100);
// returns 1 if removed.
s32 YS_ITEM_Reduce(s32 a, s32 b) asm("_ZN2YS4ITEM6ReduceEii");
s32 YS_ITEM_Reduce(s32 a, s32 b) {
    if (b == 100) { YS__ITEM__ReduceBackyard(a, 1); return 1; }
    u8* t = YS__SAVERAM_BATTLE__get_partram(saveram_battle);
    s32 i;
    for (i = t[18] - 1; i >= 0; i--) {
        if (*(u16*)(t + 52 + i * 2) == a) { *(u16*)(t + 52 + i * 2) = 0; return 1; }
    }
    return 0;
}
}  // namespace i8

// 001a34e0
namespace i9 {
struct C34e0 { u8 v:8; };
typedef struct E34e0 { u8 b0, b1, b2, b3; u8 pad[0xe]; u16 h12; } E34e0;
extern u8 saveram_battle[] asm("saveram_battle");
E34e0* YS__ITEM_TABLE__Get(s32) asm("YS__ITEM_TABLE__Get");
// Removes `a1` of an item from the stock (or clears its owned bit for single items).
void YS__ITEM__ReduceBackyard(s32 a0, s32 a1) asm("YS__ITEM__ReduceBackyard");
void YS__ITEM__ReduceBackyard(s32 a0, s32 a1) {
    E34e0* e = YS__ITEM_TABLE__Get(a0);
    u8* base = saveram_battle;
    u32* bits = (u32*)(base + 0x11d0);
    s32 m = 1;
    if (e->b3 & m) {
        u32 i = e->h12;
        bits[i >> 5] &= ~(1 << (i & 31));
    } else {
        C34e0* c = (C34e0*)(base + e->h12 + 0x1090);
        if (a1 < c->v) c->v -= a1; else c->v = 0;
    }
}
}  // namespace i9

// 001a3570
namespace i10 {
extern u8 D_0032f1f0 asm("D_0032f1f0");
extern u8 save_data asm("save_data");
u32 YS__ITEM_TABLE__Get(...) asm("YS__ITEM_TABLE__Get");
// Returns whether item `a0` is owned: for flag items it checks the bit in the key item
// bitfield; otherwise it reads the stored count from the save data (type 19 items always
// return 0).
u32 func_001a3570(u32 a0) asm("_ZN2Tz6JmInfo13HasAnsemEntryEj");
u32 func_001a3570(u32 a0) {
    u8* p = (u8*)YS__ITEM_TABLE__Get(a0);  // table24_find_by_id
    u32 out = 0;
    u32 f = p[3];
    f = f & 1;
    if (f != 0) {
        u32 idx = ((YsItemEntry24*)p)->slot;
        u32 bit = 1u << (idx & 31);
        u32 w = idx >> 5;
        u32 v = *(u32*)((&D_0032f1f0) + (w << 2));
        out = ((v & bit) != 0);
        return out;
    }

    u32 t = p[2];
    if (t == 19) {
        return out;
    }
    u32 idx = ((YsItemEntry24*)p)->slot;
    u8* b = (&save_data) + idx;
    out = b[13696];
    return out;
}
}  // namespace i10

// 001a35f8
namespace i11 {
struct W248Tbl { u8 pad[18]; u8 n; u8 pad2[33]; u16 a[16]; u16 b[80]; };
extern u8 saveram_battle[] asm("saveram_battle");
W248Tbl* YS__SAVERAM_BATTLE__get_partram(void*) asm("YS__SAVERAM_BATTLE__get_partram");
s32 func_001a3570(u32) asm("_ZN2Tz6JmInfo13HasAnsemEntryEj");
u8* YS__ITEM_TABLE__Get(u32) asm("YS__ITEM_TABLE__Get");
// Returns how many of item `id` the player has; `mode` picks whether party-member
// equipped items are counted too (probably). Capped at the item's maximum.
s32 YS__ITEM__GetNum(u32 id, s32 mode) asm("YS__ITEM__GetNum");
s32 YS__ITEM__GetNum(u32 id, s32 mode) {
    s32 cnt = 0;
    if (mode == 100) {
        cnt = func_001a3570(id);
    } else {
        W248Tbl* t = YS__SAVERAM_BATTLE__get_partram(saveram_battle);
        switch (YS__ITEM_TABLE__Get(id)[2]) {  // table24_find_by_id
        case 0: {
            s32 i;
            for (i = 0; i < t->n; i++) {
                if (t->a[i] == id) cnt++;
            }
            break;
        }
        case 19: {
            s32 i;
            for (i = 0; i < 80; i++) {
                if ((t->b[i] & 0x7fff) == id) cnt++;
            }
            break;
        }
        default:
            cnt = func_001a3570(id);
            break;
        }
    }
    return cnt;
}
}  // namespace i11

// 001a36e0, 001a36f8
namespace i12 {
u32 func_001a36e0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_ZN2YS4ITEM10FormToItemEi");
u32 func_001a36e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return ys_item_form_to_item[a0];
}

u32 YS__ITEM__MagicToItem(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__ITEM__MagicToItem");
u32 YS__ITEM__MagicToItem(u32 a0, u32 a1, u32 a2, u32 a3) {
    return ys_item_magic_to_item[a0];
}
}  // namespace i12

// 001a3710 .. 001a3788
namespace i14 {
extern u8 saveram_battle asm("saveram_battle");
u32 func_001a8bd0(...) asm("func_001a8bd0");
u32 func_001a8c10(...) asm("func_001a8c10");
u32 YS__SAVERAM_BATTLE__get_partram(u32 a0, u32 a1) asm("YS__SAVERAM_BATTLE__get_partram");
void YS__PARTRAM__recharge(u32 a0) asm("YS__PARTRAM__recharge");
u8* YS__ITEM_TABLE__Get(u32) asm("YS__ITEM_TABLE__Get");
u32 YS__MESSAGE__Get(...) asm("YS__MESSAGE__Get");
u32 func_00192c90(u32 a0, u32 a1) asm("func_00192c90");

// Refills the used item slots of the four current party members from the item stock.
void func_001a3710() asm("_ZN2YS4ITEM8RechargeEv");
void func_001a3710() {
    s32 s0 = 0;
    u32 s1 = func_001a8bd0(0xffffffff);
    do {
        u32 v = func_001a8c10(s1, s0);
        s0 = s0 + 1;
        u32 p = YS__SAVERAM_BATTLE__get_partram((u32)&saveram_battle, v);
        if (p) {
            YS__PARTRAM__recharge(p);
        }
    } while (s0 < 4);
}

// Builds a message that names item `a1` with an icon code (the item's own icon when `a2`
// is negative); returns its length.
u32 YS__ITEM__MakeMessage(u8* a0, u32 a1, s32 a2) asm("_Z21YS__ITEM__MakeMessagejjjj");
u32 YS__ITEM__MakeMessage(u8* a0, u32 a1, s32 a2) {
    u8* s1 = a0;
    s32 s0 = a2;
    u8* p = YS__ITEM_TABLE__Get(a1);  // table24_find_by_id
    if (s0 < 0) {
        s0 = p[23];
    }
    s1[1] = (u8)s0;
    s1[0] = 9;
    u32 r = YS__MESSAGE__Get(((YsItemEntry24*)p)->message_id);
    u32 r2 = func_00192c90(r, (u32)(s1 + 2));
    return r2 + 2;
}
}  // namespace i14

// 001a37e8
namespace i16 {
u32 YS__ITEM__MakeMessage(u32, u32, u32, u32) asm("_Z21YS__ITEM__MakeMessagejjjj");
// Builds an item message into a static buffer and returns it.
u32 item_make_message_static(u32 a0, u32 a1, u32 a2, u32 a3) asm("item_make_message_static");
u32 item_make_message_static(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r16 = 0u;
    r6 = r5;
    r5 = r4;
    r16 = (u32)&ys_item_command_message_buffer;
    r4 = r16;
    r2 = YS__ITEM__MakeMessage(r4, r5, r6, r7);
    r2 = r16;
    return r2;
}
}  // namespace i16

// 001a3820
namespace i17 {
u8* YS__ITEM_TABLE__Get(void) asm("YS__ITEM_TABLE__Get");  // table24_find_by_id
s32 func_001a67b0(u32) asm("func_001a67b0");
// Returns the command id of the current item (directly, or from a linked entry for kind
// 18).
s32 YS__ITEM__GetCommand(void) asm("YS__ITEM__GetCommand");
s32 YS__ITEM__GetCommand(void) {
    u8* r = YS__ITEM_TABLE__Get();  // table24_find_by_id
    switch (r[2]) {
    case 0: return ((YsItemEntry24*)r)->command_id;
    case 18: return func_001a67b0(((YsItemEntry24*)r)->field_4);
    }
    return 0;
}
}  // namespace i17

// 001a3868: YS::ITEM::GetCommandElem
namespace i18 {
u8* YS__ITEM_TABLE__Get(s32) asm("YS__ITEM_TABLE__Get");  // table24_find_by_id
void YS__COMMAND_ELEM__Get(u32) asm("YS__COMMAND_ELEM__Get");
void GetCommandElem(s32 id) asm("_ZN2YS4ITEM14GetCommandElemEi");
void GetCommandElem(s32 id) {
    YS__COMMAND_ELEM__Get(((YsItemEntry24*)YS__ITEM_TABLE__Get(id))->command_id);
}
}  // namespace i18

// 001a3888
namespace i19 {
// Returns 1 if id `a0` is 5, 6, 7 or 131, otherwise 0.
u32 id_in_range_5_7_131(s32 a0) asm("id_in_range_5_7_131");
u32 id_in_range_5_7_131(s32 a0) {  // id_in_range_5_7_131
    if (a0 < 5) {
        goto L_zero;
    }
    if (a0 < 8) {
        goto L_one;
    }
    if (a0 != 131) {
        goto L_zero;
    }
L_one:
    return 1;
L_zero:
    return 0;
}
}  // namespace i19

// 001a38b8
namespace i20 {
struct W2368Ent { u16 v; u16 pad; s32 f4; };
struct W2368Info { u8 pad[4]; s16 kind; };
struct W2368Arg { u8 pad[0x10]; u16 id; };
extern u8 saveram_battle asm("saveram_battle");
W2368Ent* YS__SAVERAM_BATTLE__get_formram(void*, s32) asm("YS__SAVERAM_BATTLE__get_formram");
W2368Info* YS__COMMAND_ELEM__Get(u16) asm("YS__COMMAND_ELEM__Get");
u16 item_take_backyard_of_kind(s32) asm("item_take_backyard_of_kind");
// Gets a form (or summon) from an item command: clears the form slot and fills the
// matching form data.
void YS__ITEM__GetForm(W2368Arg* a) asm("YS__ITEM__GetForm");
void YS__ITEM__GetForm(W2368Arg* a) {
    W2368Ent* e = YS__SAVERAM_BATTLE__get_formram(&saveram_battle, 6);
    e->f4 = 0;
    s16 k = YS__COMMAND_ELEM__Get(a->id)->kind;
    switch (k) {
    case 1: case 4: case 5:
        e = YS__SAVERAM_BATTLE__get_formram(&saveram_battle, k);
        if (e->v == 0) e->v = item_take_backyard_of_kind(2);
        break;
    }
}
}  // namespace i20

// 001a3958
namespace i21 {
s32 has_ansem_entry(u32) asm("_ZN2Tz6JmInfo13HasAnsemEntryEj");
u8* item_each(void*) asm("_ZN2YS10ITEM_TABLE4EachEPKS0_");
void YS__ITEM__ReduceBackyard(u32, s32) asm("YS__ITEM__ReduceBackyard");
// Takes one stocked item of kind `kind` from the backyard (stock) and returns its id, or
// 0.
u32 item_take_backyard_of_kind(u32 kind) asm("item_take_backyard_of_kind");
u32 item_take_backyard_of_kind(u32 kind)
{
    u8* it = 0;
    while ((it = item_each(it)) != 0) {
        if (it[2] == kind && has_ansem_entry(*(u16*)it) > 0) {
            YS__ITEM__ReduceBackyard(*(u16*)it, 1);
            return *(u16*)it;
        }
    }
    return 0;
}
}  // namespace i21

// 001a39c8
namespace i22 {
typedef struct SS
{
  u8 p[8];
  u16 a[8];
  u8 q[6];
  u16 z;
} SS;
typedef struct SA
{
  u8 pad[0x11f0];
  SS s;
} SA;
extern SA saveram_battle asm("saveram_battle");
u16 YS__ITEM__GetCommand(void) asm("YS__ITEM__GetCommand");
// Adds the command of item `v` to the item command list (the Items entries in the battle
// command menu), unless it is already there.
void item_command_list_add(s32 v) asm("item_command_list_add");
void item_command_list_add(s32 v)
{
  SA *d = &saveram_battle;
  u16 *p;
  SS *new_var;
  s32 i;
  if ((d->s.a[0] == 0) && (d->s.z == 0))
  {
    d->s.z = YS__ITEM__GetCommand();
  }
  new_var = &d->s;
  if (p)
  {
    p = (u16 *) (&d->s);
  }
  else
  {
    p = (u16 *) new_var;
  }
  for (i = 0; i < 8; i++, p++)
  {
    u16 x = p[4];
    if (x == 0)
    {
      p[4] = v;
      return;
    }
    if (x == v)
    {
      return;
    }
  }

}
}  // namespace i22
