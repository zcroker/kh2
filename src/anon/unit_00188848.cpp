/*
 * System overview: battle save data records (YS::PARTRAM, YS::FORMRAM, YS::SAVERAM_BATTLE).
 * What it does in the game: the part of the save file that holds party and battle progress: each
 *   party member's stats, level, item slots, 80 ability slots and saved weapon; each Drive Form's
 *   abilities (24 slots); and the battle record with kill counts per enemy (max 9999) and reaction
 *   command use counts.
 * Main functions: the PARTRAM constructor and reset, set_item_max/add_item/recharge (item slots),
 *   partram_add_ability, pop_weapon; the SAVERAM_BATTLE constructors, new_game,
 *   get_kill_count_pt/inc_kill_count, get_formram, inc_rccount; the FORMRAM constructor and
 *   formram_set_ability.
 * Globals: save_data (the in-memory save file).
 * Connections: the item stock for recharge, and the player parameter sets applied on a new game.
 */
// File 0x188848-0x189d38: party/form RAM helpers, the event-table setup and its two command
// callbacks (0x1892d8, 0x189740). Functions marked "gap" were never written before.
// One namespace per old source function.
#include "../common/types.h"
#include "tiny_auto80_solver_structs.hpp"
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../tozawa/menu_sound.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../yasui/libys/npc.hpp"
#include "unit_00188848_structs.hpp"

// Globals reached by address (symbols for the shiftable build).
extern u16 SR_0032fb1a asm("D_0032fb1a");

// ---- 00188848 gap: C2 copy of the constructor body at 0x1888c8 (same code, never written before)
namespace n00188848 {
void kn__FriendSaveRam__FriendSaveRam(u8*) asm("kn__FriendSaveRam__FriendSaveRam");
// Resets a party member's RAM block: four stats to 100, six counters to 0, level and two
// other values to 1, clears the 80 ability slots and resets the ally save data.
void func_00188848(YsPartRam* p) asm("func_00188848");
void func_00188848(YsPartRam* p) {
    YsPartRam* r = p;
    r->field_4[0] = 100;
    r->field_4[1] = 100;
    r->field_4[2] = 100;
    r->field_4[3] = 100;
    r->field_9[0] = 0;
    r->field_9[1] = 0;
    r->field_9[2] = 0;
    r->field_9[3] = 0;
    r->field_9[4] = 0;
    r->field_9[5] = 0;
    r->level = 1;
    r->field_10 = 1;
    r->field_11 = 1;
    r->count_12 = 0;
    u16* h = r->ability;
    for (s32 i = 79; i != -1; i--) *h++ = 0;
    kn__FriendSaveRam__FriendSaveRam(r->friend_saveram);
}
}  // namespace n00188848

// ---- 001888c8 from src/anon/batch_w58.cpp
namespace n001888c8 {
void kn__FriendSaveRam__FriendSaveRam(u8*) asm("kn__FriendSaveRam__FriendSaveRam");
// Constructor of a party member's save entry: stats at 100%, level 1, cleared ability
// list, and the ally save data.
void YS__PARTRAM__PARTRAM(u8* p) asm("YS__PARTRAM__PARTRAM");
void YS__PARTRAM__PARTRAM(u8* p) {
    YsPartRam* r = (YsPartRam*)p;
    r->field_4[0] = 100;
    r->field_4[1] = 100;
    r->field_4[2] = 100;
    r->field_4[3] = 100;
    r->field_9[0] = 0;
    r->field_9[1] = 0;
    r->field_9[2] = 0;
    r->field_9[3] = 0;
    r->field_9[4] = 0;
    r->field_9[5] = 0;
    r->level = 1;
    r->field_10 = 1;
    r->field_11 = 1;
    r->count_12 = 0;
    u16* h = r->ability;
    for (s32 i = 79; i != -1; i--) *h++ = 0;
    kn__FriendSaveRam__FriendSaveRam(r->friend_saveram);
}
}  // namespace n001888c8

// ---- 00188948 from src/anon/tiny_leaf.cpp
namespace n00188948 {
void u16pair_store(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13u16pair_storejjjj");
void u16pair_store(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3;
    *(u16*)((u32)r4 + (s32)(0)) = (u16)r5;
    *(u16*)((u32)r4 + (s32)(2)) = (u16)r6;
}
}  // namespace n00188948

// ---- 00188958 from src/anon/batch_w89.cpp
namespace n00188958 {
struct O9 { u8 pad[18]; u8 count; u8 pad2[33]; u16 a[8]; u16 b[8]; };
void YS__ITEM__Get(u32, u32, u32) asm("YS__ITEM__Get");
// Changes the number of item slots of a party member to `n`: new slots are cleared; when
// shrinking, items in the removed slots go back to the item stock.
void YS__PARTRAM__set_item_max(O9* o, s32 n) asm("YS__PARTRAM__set_item_max");
void YS__PARTRAM__set_item_max(O9* o, s32 n) {
    s32 i;
    if (o->count < n) {
        for (i = o->count; i < n; i++) {
            o->a[i] = 0;
            o->b[i] = 0;
        }
    } else {
        for (i = n; i < o->count; i++) {
            if (o->a[i]) {
                YS__ITEM__Get(o->a[i], 100, 0);
                o->a[i] = 0;
            }
        }
    }
    o->count = n;
}
}  // namespace n00188958

// ---- 00188a28 from src/anon/batch_w58.cpp
namespace n00188a28 {
struct S188 { u8 pad[18]; u8 n; u8 pad2[33]; u16 a[8]; u16 b[8]; };
// Adds item `v` to the first free slot of a party RAM list, keeping it in the slot it
// had before when possible.
void YS__PARTRAM__add_item(S188* p, u32 v) asm("YS__PARTRAM__add_item");
void YS__PARTRAM__add_item(S188* p, u32 v) {
    s32 i, j;
    for (i = 0; i < p->n; i++) {
        if (p->a[i] == 0) {
            if (p->b[i] == v) { p->a[i] = v; return; }
            if (p->b[i] == 0) {
                for (j = 0; j < p->n; j++) {
                    if (p->b[j] == v) { p->b[i] = v; break; }
                }
                p->a[i] = v;
                return;
            }
        }
    }
}
}  // namespace n00188a28

// ---- 00188ac8 from src/anon/batch_w59.cpp
namespace n00188ac8 {
s32 func_001a3570(u16) asm("func_001a3570");
void YS__ITEM__ReduceBackyard(u16, u32) asm("YS__ITEM__ReduceBackyard");
struct S188 { u8 pad[18]; bool n; };
// Refills a character's empty item slots: for each slot with an assigned item and nothing in it,
// takes one of that item from the stock when any is left.
void YS__PARTRAM__recharge(S188* p) asm("YS__PARTRAM__recharge");
void YS__PARTRAM__recharge(S188* p) {
    s32 i;
    for (i = 0; i < p->n; i++) {
        YsPartRam* r = (YsPartRam*)p;
        if (r->item_44[i] && !r->item_34[i]) {
            if (func_001a3570(r->item_44[i]) <= 0) continue;
            YS__ITEM__ReduceBackyard(r->item_44[i], 1);
            r->item_34[i] = r->item_44[i];
        }
    }
}
}  // namespace n00188ac8

// ---- 00188b68 from src/anon/batch_w35.cpp
namespace n00188b68 {
struct AbilitySlot { u16 id : 15; u16 on : 1; };
// Adds ability `id` to the first empty of 80 ability slots of a character, with its
// equipped flag.
void partram_add_ability(u8* self, s32 id, u8 on) asm("_ZN2YS7PARTRAM11add_abilityEib");
void partram_add_ability(u8* self, s32 id, u8 on) {
    AbilitySlot* a = (AbilitySlot*)((YsPartRam*)self)->field_50;
    for (s32 i = 0; i < 80; i++) {
        if (a[i + 2].id == 0) {
            AbilitySlot x;
            x.id = id;
            x.on = on != 0;
            a[i + 2] = x;
            return;
        }
    }
}
}  // namespace n00188b68

// ---- 00188bb0 from src/anon/batch_w58.cpp
namespace n00188bb0 {
u32* YS__LEVELUP__Get(u32, u32) asm("YS__LEVELUP__Get");
extern u32 D_0032f210 asm("D_0032f210");
// Returns the EXP still needed for the party member's next level (0 at level 99).
s32 YS__PARTRAM__get_next_exp(u8* p, u32 a) asm("YS__PARTRAM__get_next_exp");
s32 YS__PARTRAM__get_next_exp(u8* p, u32 a) {
    u8 n = ((YsPartRam*)p)->level;
    if (n >= 99) return 0;
    return *YS__LEVELUP__Get(a, n) - D_0032f210;
}
}  // namespace n00188bb0

// ---- 00188bf8 from src/anon/tiny_auto80_fptr4.cpp
namespace n00188bf8 {
// Saves the halfword at the start of `a0` into a backup global, then replaces it with `a1`.
void partram_set_h0_backup(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21partram_set_h0_backupjjjj");
void partram_set_h0_backup(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r14, r15;
    r14 = (u32)(*(u16*)((u32)r4 + (s32)(0)));
    SR_0032fb1a = (u16)r14;
    *(u16*)((u32)r4 + (s32)(0)) = (u16)r5;
}
}  // namespace n00188bf8

// ---- 00188c10 from src/anon/tiny_auto80_solver.cpp
namespace n00188c10 {
extern u8 save_data asm("save_data");
// Writes the saved weapon id (41 when none is saved) to *a0 and clears the saved value.
void YS__PARTRAM__pop_weapon(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z23YS__PARTRAM__pop_weaponjjjjjjjj");
void YS__PARTRAM__pop_weapon(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r13 = (u32)&save_data;
    r14 = (u32)((s32)0u + (41));    r15 = (u32)(*(u16*)((u32)r13 + (s32)(16362)));
    if (r15 == 0u) r15 = r14;
    *(u16*)((u32)r4 + (s32)(0)) = (u16)r15;
    *(u16*)((u32)r13 + (s32)(16362)) = (u16)0u;
}
}  // namespace n00188c10

// ---- 00188c30 from src/anon/batch_w293.cpp
namespace n00188c30 {
inline void* operator new[](unsigned int, void* p) { return p; }
inline void* operator new(unsigned int, void* p) { return p; }
void YS__PARTRAM__PARTRAM(void*) asm("YS__PARTRAM__PARTRAM");
void YS__FORMRAM__FORMRAM(void*) asm("YS__FORMRAM__FORMRAM");
void YS__MEMBER__MEMBER(void*) asm("YS__MEMBER__MEMBER");
void YS__BATTLE_REPORT__BATTLE_REPORT(void*) asm("YS__BATTLE_REPORT__BATTLE_REPORT");
struct A276 { u8 d[276]; A276() { YS__PARTRAM__PARTRAM(this); } };
struct A56 { u8 d[56]; A56() { YS__FORMRAM__FORMRAM(this); } };
struct A4 { u8 d[4]; A4() { YS__MEMBER__MEMBER(this); } };
struct Z4 { u32 v; Z4() { v = 0; } };
struct Z8 { u8 a; u32 b; Z8() { a = 0; b = 0; } };
struct E { Z8 e[64]; u32 x[4]; E() __attribute__((always_inline)); };
inline E::E() { for (s32 i = 0; i < 4; i++) x[i] = 0; }
// Constructor of the battle save data: builds its member arrays and tables, sets default
// settings (100, 3, 3 and others), clears its counters and builds the battle report.
void YS__SAVERAM_BATTLE__SAVERAM_BATTLE(u8* p) asm("YS__SAVERAM_BATTLE__SAVERAM_BATTLE");
void YS__SAVERAM_BATTLE__SAVERAM_BATTLE(u8* p)
{
    Obj18* o = (Obj18*)p;
    new (o->a) A276[13];
    new (o->b) A56[10];
    o->c4148 = 0;
    o->c4149 = 0;
    o->c4150 = 1;
    o->c4152 = 100;
    o->c4153 = 3;
    o->c4154 = 3;
    new (o->c) A4[19];
    for (s32 i = 0; i < 8; i++) o->w4560[i] = 0;
    o->w4592 = 0;
    for (s32 i = 0; i < 8; i++) o->w4628[i] = 0;
    for (s32 i = 0; i < 8; i++) o->w4660[i] = 0;
    o->w4692 = 0;
    for (s32 i = 0; i < 10; i++) o->w6296[i] = 0;
    new (o->d) E;
    YS__BATTLE_REPORT__BATTLE_REPORT(o->sub6878);
    o->h6906 = 0;
    for (s32 i = 0; i < 4; i++) o->h4616[i] = 0;
}
}  // namespace n00188c30

// ---- 00188e08 from src/anon/batch_w111.cpp
namespace n00188e08 {
void YS__PARTRAM__PARTRAM(E18a*) asm("YS__PARTRAM__PARTRAM");
void YS__FORMRAM__FORMRAM(E18b*) asm("YS__FORMRAM__FORMRAM");
void YS__MEMBER__MEMBER(E18c*) asm("YS__MEMBER__MEMBER");
void zero_4_words(void*) asm("zero_4_words");
void YS__BATTLE_REPORT__BATTLE_REPORT(void*) asm("YS__BATTLE_REPORT__BATTLE_REPORT");
// Constructor of the battle save data: builds the party, form and member data and the
// battle report.
void YS__SAVERAM_BATTLE__SAVERAM_BATTLE_C1(Obj18* o) asm("YS__SAVERAM_BATTLE__SAVERAM_BATTLE_C1");
void YS__SAVERAM_BATTLE__SAVERAM_BATTLE_C1(Obj18* o)
{
    {
        E18a* p = o->a;
        s32 n = 12;
        do { YS__PARTRAM__PARTRAM(p); p++; } while (--n != -1);
    }
    {
        E18b* p = o->b;
        s32 n = 9;
        do { YS__FORMRAM__FORMRAM(p); p++; } while (--n != -1);
    }
    o->c4148 = 0;
    o->c4150 = 1;
    o->c4152 = 100;
    o->c4149 = 0;
    o->c4153 = 3;
    o->c4154 = 3;
    {
        E18c* p = o->c;
        s32 n = 18;
        do { YS__MEMBER__MEMBER(p); p++; } while (--n != -1);
    }
    s32 i;
    for (i = 0; i < 8; i++) o->w4560[i] = 0;
    o->w4592 = 0;
    for (i = 0; i < 8; i++) o->w4628[i] = 0;
    for (i = 0; i < 8; i++) o->w4660[i] = 0;
    o->w4692 = 0;
    for (i = 0; i < 10; i++) o->w6296[i] = 0;
    E18d* d = o->d;
    {
        E18d* p = d;
        s32 n = 63;
        do { p->on = 0; p->v = 0; p++; } while (--n != -1);
    }
    zero_4_words(d + 64);
    YS__BATTLE_REPORT__BATTLE_REPORT(o->sub6878);
    o->h6906 = 0;
    for (i = 0; i < 4; i++) o->h4616[i] = 0;
}
}  // namespace n00188e08

// ---- 00188fc0 from src/anon/tiny_auto80.cpp
namespace n00188fc0 {
u32 YS__PLAYERPARAM__apply_all(u32, u32, u32, u32) asm("_Z26YS__PLAYERPARAM__apply_alljjjj");
u32 YS__WORLDFLAG__reset() asm("_Z20YS__WORLDFLAG__resetv");
// New game battle save setup: applies player parameter set 0, then resets the world flags.
u32 YS__SAVERAM_BATTLE__new_game(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z28YS__SAVERAM_BATTLE__new_gamejjjj");
u32 YS__SAVERAM_BATTLE__new_game(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r4 = 0u;
    r2 = YS__PLAYERPARAM__apply_all(r4, r5, r6, r7);
    return YS__WORLDFLAG__reset();
}
}  // namespace n00188fc0

// ---- 00188fe0 from src/anon/batch_w61.cpp
namespace n00188fe0 {
u32 YS__SAVERAM_BATTLE__get_partram(u32, u32, u32, u32) asm("_Z31YS__SAVERAM_BATTLE__get_partramjjjj");
u32 func_001b7818(u32) asm("func_001b7818");
// Returns the saved battle data of a party member, or 0 if it has none.
u32 YS__SAVERAM_BATTLE__get_partram(u32 a0, u32 a1, u32, u32) {
    u32 v = func_001b7818(a1);
    if (v) return a0 + v * 276 - 276;
    return 0;
}
}  // namespace n00188fe0

// ---- 00189028 from src/anon/batch_w14.cpp
namespace n00189028 {
void* YS__SAVERAM_BATTLE__get_partram(void*, void*) asm("YS__SAVERAM_BATTLE__get_partram");
void u16pair_store(void*, void*, void*) asm("u16pair_store");
void YS__SAVERAM_BATTLE__set_partram(void* a, void* b, void* c, void* d) asm("YS__SAVERAM_BATTLE__set_partram");
void YS__SAVERAM_BATTLE__set_partram(void* a, void* b, void* c, void* d) {
    u16pair_store(YS__SAVERAM_BATTLE__get_partram(a, b), c, d);
}
}  // namespace n00189028

// ---- 00189068 from src/anon/tiny_auto80_queue.cpp
namespace n00189068 {
// Returns a pointer to the kill counter for enemy id `a1` in the battle save data, or 0.
u32 YS__SAVERAM_BATTLE__get_kill_count_pt(u32 a0, u32 a1) asm("_Z37YS__SAVERAM_BATTLE__get_kill_count_ptjj");
u32 YS__SAVERAM_BATTLE__get_kill_count_pt(u32 a0, u32 a1) {
    // ids 1000..1071 count at +4696, ids 3000..3011 at +5080 (word arrays)
    u32 j = a1 - 3000;
    s32 t = j < 12;
    a1 -= 1000;
    u32 p = a0 + (a1 << 2);
    if (a1 < 72) return p + 4696;
    if (t) {
        t = j;
        return a0 + (t << 2) + 5080;
    }
    return 0;
}
}  // namespace n00189068

// ---- 001890a8 from src/anon/batch_w40.cpp
namespace n001890a8 {
s32 func_00181a70(u32, u32) asm("func_00181a70");
u32* YS__SAVERAM_BATTLE__get_kill_count_pt(u32, u32) asm("YS__SAVERAM_BATTLE__get_kill_count_pt");
// Counts a defeated enemy in the battle save record (max 9999).
void YS__SAVERAM_BATTLE__inc_kill_count(u32 a, u32 b) asm("YS__SAVERAM_BATTLE__inc_kill_count");
void YS__SAVERAM_BATTLE__inc_kill_count(u32 a, u32 b) {
    if (func_00181a70(a, b)) {
        u32* c = YS__SAVERAM_BATTLE__get_kill_count_pt(a, b);
        if (c && *c < 9999) (*c)++;
    }
}
}  // namespace n001890a8

// ---- 00189108 from src/anon/tiny_jal_wrappers.cpp
namespace n00189108 {
u32 YS__SAVERAM_BATTLE__get_kill_count_pt(u32, u32, u32, u32) asm("_Z37YS__SAVERAM_BATTLE__get_kill_count_ptjjjj");
u32 func_00189108(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00189108jjjj");
u32 func_00189108(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = YS__SAVERAM_BATTLE__get_kill_count_pt(r4, r5, r6, r7);
    r2 = *(u32*)((u32)r2 + (s32)(0));
    return r2;
}
}  // namespace n00189108

// ---- 00189128 gap: C2 copy of 0x189170 (never written before)
struct FormRamHdr { u16 a; u8 b; u8 c; u32 d; u16 e[24]; };
namespace n00189128 {
// Form RAM reset: sets the header defaults and clears the table of 24 halfwords (same as
// the constructor).
void func_00189128(FormRamHdr* a0) asm("func_00189128");
void func_00189128(FormRamHdr* a0) {
    FormRamHdr* p = a0;
    p->a = 0;
    p->b = 1;
    p->c = 1;
    p->d = 0;
    u16* q = p->e;
    for (s32 i = 23; i != -1; i--) *q++ = 0;
}
}  // namespace n00189128

// ---- 00189170 from src/anon/tiny_auto80_queue.cpp
namespace n00189170 {
// Form RAM constructor: sets the header defaults and clears the table of 24 halfwords.
void YS__FORMRAM__FORMRAM(u32 a0) asm("_Z20YS__FORMRAM__FORMRAMj");
void YS__FORMRAM__FORMRAM(u32 a0) {
    FormRamHdr* p = (FormRamHdr*)a0;
    p->a = 0;
    p->b = 1;
    p->c = 1;
    p->d = 0;
    u16* q = p->e;
    for (s32 i = 23; i != -1; i--) *q++ = 0;
}
}  // namespace n00189170

// ---- 001891b8 from src/anon/batch_w24.cpp
namespace n001891b8 {
struct FormRam { u8 _0[8]; u16 ab[24]; };
// Form RAM: adds an ability id to the first empty of 24 slots, marked as equipped.
void formram_set_ability(FormRam*, int) asm("_ZN2YS7FORMRAM11set_abilityEi");
void formram_set_ability(FormRam* self, int id) {
    id &= 0x7fff;
    for (s32 i = 0; i < 24; i++) {
        u16 v = self->ab[i];
        if ((v & 0x7fff) == 0) {
            self->ab[i] = (v & 0x8000) | id | 0x8000;
            return;
        }
    }
}
}  // namespace n001891b8

// ---- 00189200 from src/anon/auto200_999.cpp
namespace n00189200 {
// Returns the battle save record of Drive Form 1-10, or 0.
u32 YS__SAVERAM_BATTLE__get_formram(u32 a0, u32 a1, u32, u32) asm("_Z31YS__SAVERAM_BATTLE__get_formramjjjj");
u32 YS__SAVERAM_BATTLE__get_formram(u32 a0, u32 a1, u32, u32) {
    if (a1 - 1 < 10) {
        return a0 + a1 * 56 + 3532;
    }
    return 0;
}
}  // namespace n00189200

// ---- 00189228 from src/anon/batch_w8.cpp
namespace n00189228 {
struct RcCountV { u8 pad_0[8]; u16 rccount; };
// Counts up a reaction command use in the battle save record.
void YS__SAVERAM_BATTLE__inc_rccount(u8* p, u32 i) asm("YS__SAVERAM_BATTLE__inc_rccount");
void YS__SAVERAM_BATTLE__inc_rccount(u8* p, u32 i) {
    // Obj18::rccount[i] (0x1458); a field access folds the two adds and no longer matches.
    u8* q = (u8*)(i * 2) + (u32)p;
    q += 0x1450;
    if (((RcCountV*)q)->rccount < 999) ((RcCountV*)q)->rccount += 1;
}
}  // namespace n00189228

// ---- 00189258 from src/anon/auto80_199_queue.cpp
namespace n00189258 {
extern "C" void RECOM_FLAG_clear_0019f578(u32) asm("_ZN2YS10RECOM_FLAG5clearEv");
// Resets an animation attribute player: stops it, clears the collision and reaction
// command flags and its state.
void YS__ANMATR__Reset(u32 a0) asm("_Z17YS__ANMATR__Resetj");
void YS__ANMATR__Reset(u32 a0) {
    YsAnmatr* s0 = (YsAnmatr*)a0;
    func_001805e8(a0);
    YsAnmatr* m = s0;
    YS__COLLISION_FLAG__clear((u32)m->obj->collision_flag_474);
    RECOM_FLAG_clear_0019f578((u32)m->obj->recom_flag_3b4);
    YsAnmObj* obj = m->obj;
    m->field_f8 = 0;
    u32 t7 = obj->flags_588;
    if ((t7 & 2) != 0) {
        u32* t5 = obj->field_abc;
        t5[1] = 0;
        t5[2] = 0;
    }
}
}  // namespace n00189258

// ---- 001892b8 from src/anon/tiny_auto80_solver.cpp
namespace n001892b8 {
u32 YS__ANMATR__each_range(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z22YS__ANMATR__each_rangejjjjjjjj");
extern u8 D_001892d8 asm("D_001892d8");
// Runs the animation attribute range events.
u32 YS__ANMATR__each_range_event(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z28YS__ANMATR__each_range_eventjjjjjjjj");
u32 YS__ANMATR__each_range_event(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r6 = r5;
    r5 = (u32)&D_001892d8;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ANMATR__each_range)(r4, r5, r6, r7, r8, r9, r10, r11);
}
}  // namespace n001892b8

// ---- 001892d8 from src/anon/batch_w1645.cpp
namespace n001892d8 {
struct W1645Masks {
    u32 m0;
    u32 m1;
    u32 m2;
    void set1(s32 i) { m1 |= 1 << i; }
    void set2(s32 i) { m2 |= 1 << i; }
};
struct W1645Obj {
    u8 pad0[0xf0];
    f32 ff0;                         
    u8 padF4[0x3b4 - 0xf4];
    u8 sub3b4[0x474 - 0x3b4];         
    u8 sub474[0x50c - 0x474];         
    s32 x50c;                         
    u8 pad510[0x588 - 0x510];
    u32 flags588;                     
    u8 pad58C[0xabc - 0x58c];
    W1645Masks masks;                 
} __attribute__((aligned(16)));
struct W1645Cmd {
    u8 pad0[4];
    u8 op;           
    u8 argc;         
    union {
        u16 a;       
        u8 a_b[2];
    };
    u16 b;           
    u16 c;            
};
struct W1645Ctx {
    u8 pad0[8];
    W1645Obj* obj;       
    u8 padC[0x14 - 0xc];
    s32 x14;                
    u8 pad18[0x20 - 0x18];
    u32 f20;                
    u32 f24;                
    u32 f28;                
    u8 pad2c[0xf8 - 0x2c];
    u8 bf8;                 
};
void YS__COLLISION_FLAG__enable(void*, u16) asm("YS__COLLISION_FLAG__enable");
void bitset_set_bit_off4(void*, u16) asm("bitset_set_bit_off4");
void pair_flag_table_set_on(void*, u16, u16) asm("pair_flag_table_set_on");
void W1645_Ctarget(void*, u32, u32) asm("_Z23pair_flag_table_set_offjjjj");
void YS__STDOBJ__motion_attack_on(W1645Obj*, u16, u16, u16) asm("YS__STDOBJ__motion_attack_on");
void YS__ANMATR__ReactionCommand(W1645Obj*, u16, u16) asm("YS__ANMATR__ReactionCommand");
s32 YS__BTLOBJ__turn_to_target_range(W1645Obj*, f32) asm("YS__BTLOBJ__turn_to_target_range");
s32 YS__BTLOBJ__turn_to_lockon_range(W1645Obj*, f32) asm("YS__BTLOBJ__turn_to_lockon_range");
void YS__OBJ__texanm_set(W1645Obj*, u16) asm("YS__OBJ__texanm_set");
void YS__STDOBJ__set_se(W1645Obj*, u16, u16, u16) asm("YS__STDOBJ__set_se");
static inline u32 W1645_F588(W1645Obj* o) { return o->flags588 & 1; }
static inline bool W1645_Flag588b0(W1645Obj* o) { return (u8)W1645_F588(o); }
// Runs one animation range command (frame-range event) for an object: turns
// collision and attack flags on or off, turns toward the target and starts
// texture animations.
void YS__ANMATR__CheckRangeCallback(W1645Cmd* cmd, W1645Ctx* ctx) asm("YS__ANMATR__CheckRangeCallback");
void YS__ANMATR__CheckRangeCallback(W1645Cmd* cmd, W1645Ctx* ctx)
{
    W1645Obj* obj = ctx->obj;
    switch (cmd->op) {
    case 0: ctx->f20 |= 0x4; break;
    case 1: ctx->f20 |= 0x8; break;
    case 2: ctx->f20 |= 0x10; break;
    case 3: ctx->f20 |= 0x20; break;
    case 4: YS__COLLISION_FLAG__enable(obj->sub474, cmd->a); break;
    case 5: bitset_set_bit_off4(obj->sub474, cmd->a); break;
    case 6: pair_flag_table_set_on(obj->sub3b4, cmd->a, cmd->b); break;
    case 7: W1645_Ctarget(obj->sub3b4, cmd->a, cmd->b); break;
    case 9: ctx->f20 |= 0x200; break;
    case 10: if (W1645_Flag588b0(obj)) YS__STDOBJ__motion_attack_on(obj, cmd->a, cmd->b, 0); break;
    case 11: ctx->f20 |= 0x400; break;
    case 12: ctx->f20 |= 0x800; break;
    case 13: ctx->f20 |= 0x8000; break;
    case 14: ctx->f20 |= 0x80000; break;
    case 15: ctx->f20 |= 0x10000; break;
    case 16: ctx->bf8 |= 0x1; break;
    case 17: ctx->bf8 |= 0x2; break;
    case 18: ctx->bf8 |= 0x4; break;
    case 19: ctx->bf8 |= 0x8; break;
    case 20: {
        YS__ANMATR__ReactionCommand(obj, cmd->a, (cmd->argc < 2) ? 0 : cmd->b);
        break;
    }
    case 21: ctx->f20 |= 0x40000; break;
    case 22:
        if (obj->flags588 & 2) {
            if (YS__BTLOBJ__turn_to_target_range(obj, cmd->a * 0.017453292f)) ctx->f28 |= 0x8;
        }
        break;
    case 23: YS__OBJ__texanm_set(obj, cmd->a); break;
    case 24:
        ctx->f20 |= 0x40;
        obj->ff0 = cmd->a * 0.01f;
        break;
    case 25:
        ctx->f20 |= 0x100000;
        obj->x50c = cmd->a;
        break;
    case 26:
        ctx->f20 |= 0x200000;
        obj->x50c = cmd->a;
        break;
    case 27: ctx->f20 |= 0x400000; break;
    case 28:
        if (obj->flags588 & 2) {
            if (YS__BTLOBJ__turn_to_lockon_range(obj, cmd->a * 0.017453292f)) ctx->f28 |= 0x8;
        }
        break;
    case 29: ctx->f20 |= 0x800000; break;
    case 30: ctx->f20 |= 0x1000000; break;
    case 31: ctx->f20 |= 0x2000000; break;
    case 32: ctx->f20 |= 0x4000000; break;
    case 33: if (W1645_Flag588b0(obj)) YS__STDOBJ__motion_attack_on(obj, cmd->a, cmd->b, cmd->c); break;
    case 34: ctx->f20 |= 0x8000000; break;
    case 35: if (cmd->a == ctx->x14) ctx->f20 |= 0x400; break;
    case 36: if (obj->flags588 & 2) obj->masks.set1(cmd->a); break;
    case 37: if (obj->flags588 & 2) obj->masks.set2(cmd->a); break;
    case 38: ctx->f20 |= 0x10000000; break;
    case 39: ctx->f20 |= 0x20000000; break;
    case 40: ctx->f20 |= 0x40000000; break;
    case 41: ctx->f20 |= 0x80000000; break;
    case 42: ctx->f24 |= 0x1; break;
    case 44: ctx->f24 |= 0x2; break;
    case 45: ctx->f28 |= 0x1; break;
    case 46: ctx->f28 |= 0x2; break;
    case 47: ctx->f28 |= 0x4; break;
    case 49: ctx->f28 |= 0x10; break;
    case 50: ctx->f28 |= 0x20; break;
    case 51: {
        u16 c = 0;
        if (cmd->argc >= 3) c = cmd->c;
        YS__STDOBJ__set_se(obj, cmd->a, cmd->b, c);
        break;
    }
    case 52: ctx->f28 |= 0x40; break;
    case 53: ctx->f28 |= 0x80; break;
    }
}
}  // namespace n001892d8

// ---- 00189740 gap: event command callback, passed by 0x189d18 to the key walker 0x18a008 (never written before)
namespace n00189740 {
struct Cmd { u8 pad[2]; u8 op; u8 argc; u16 a; u16 b; u16 c; u16 d; };
struct Ctx { u8 pad0[8]; u8* obj; u8 pad1[8]; s32 x14; u8 pad2[16]; u32 f28; u8 pad3[249 - 44]; u8 bf9; };
struct VO;
struct VT { void* f[19]; void (*f19)(VO*); void* g; void (*f21)(VO*, u16, u16); };
struct VO { VT* vt; };
struct Msg { u8* o; s32 a; s32 b; };
void YS__ANMATR__TriggerEffect(Ctx*, Cmd*) asm("YS__ANMATR__TriggerEffect");
void YS__OBJ__footstep(u8*, u16) asm("YS__OBJ__footstep");
void func_0016bd60(u8*, s32) asm("func_0016bd60");
void func_00194070(u8*, u16) asm("func_00194070");
void func_00194088(u8*, u16) asm("func_00194088");
void func_001ba650(u8*) asm("func_001ba650");
void func_0016cce8(s32, s32, Msg*, s32, s32) asm("func_0016cce8");
void func_001b5970(Msg*, s32) asm("func_001b5970");
void YS__MOTION__play_se(Ctx*, s32) asm("YS__MOTION__play_se");
s32 YS__BTLOBJ__turn_to_target(u8*, f32) asm("YS__BTLOBJ__turn_to_target");
s32 YS__BTLOBJ__turn_to_lockon(u8*, f32) asm("YS__BTLOBJ__turn_to_lockon");
void YS__MAGIC__shot(s32) asm("YS__MAGIC__shot");
void YS__OBJ__footprint(u8*, u16) asm("YS__OBJ__footprint");
void YS__PARTY__leave_weapon(u8*) asm("YS__PARTY__leave_weapon");
void YS__FADE__start(u8*, f32, f32, f32) asm("YS__FADE__start");
void YS__OBJ__set_parts_color(u8*, s32, u32, f32) asm("YS__OBJ__set_parts_color");
void func_00194610(u8*, s32, f32) asm("func_00194610");
void func_00188120(u8*, const char*) asm("func_00188120");
void func_001775a8(u8*) asm("func_001775a8");
void YS__LIMIT__PlayVoice(u16, u16, u8*) asm("YS__LIMIT__PlayVoice");
void vibration_create_by_key(u16) asm("vibration_create_by_key");
void YS__PLAYER__ability_airslide_sub(u8*, u8*) asm("YS__PLAYER__ability_airslide_sub");
s32 YS__OBJ__is_jump(u8*) asm("YS__OBJ__is_jump");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
#define ANM(o) ((YsAnmObj*)(o))
static inline u32 F1416(u8* o) { return ANM(o)->flags_588 & 1; }
static inline bool Flag1416b0(u8* o) { return (u8)F1416(o); }
struct AnmIdRec { u16 pad0; s16 id; };  // record at YsAnmObj::field_9b4
static inline s32 Id(u8* p) { return p ? ((AnmIdRec*)p)->id : -1; }
static inline bool Busy2(u8* o) {
    bool r = 0;
    if ((ANM(o)->field_c->flags_8 & 2) || (ANM(o)->flags_160 & 0x40)) r = 1;
    return r;
}
static inline bool ShouldTurn(u8* o) { bool r = 0; if (YS__OBJ__is_jump(o) || Busy2(o)) r = 1; return r; }
static inline bool Ge(u8* o) { return ANM(o)->field_af0 >= ANM(o)->field_af4; }
// Runs one animation event command `cmd` for an object: effects, footsteps and
// footprints, sound, turning to the target, magic shots and similar.
void func_00189740(Cmd* cmd, Ctx* ctx) asm("func_00189740");
void func_00189740(Cmd* cmd, Ctx* ctx)
{
    u8* obj = ctx->obj;
    switch (cmd->op) {
    case 0:
        switch (ANM(obj)->field_514) {
        case 1: func_0016bd60(obj, 1); break;
        case 2: func_0016bd60(obj, 9); break;
        case 3: func_0016bd60(obj, 11); break;
        case 4: func_0016bd60(obj, 20); break;
        case 5: func_0016bd60(obj, 26); break;
        case 6: func_0016bd60(obj, 40); break;
        case 7: func_0016bd60(obj, 44); break;
        case 8: func_0016bd60(obj, 49); break;
        case 9: func_0016bd60(obj, 63); break;
        }
        ANM(obj)->field_514 = 0;
        break;
    case 1: YS__ANMATR__TriggerEffect(ctx, cmd); break;
    case 2: YS__OBJ__footstep(obj, cmd->a); break;
    case 3: func_0016bd60(obj, 7); break;
    case 4: func_00194070(obj, cmd->a); break;
    case 5: func_00194088(obj, cmd->a); break;
    case 6: func_001ba650(obj); break;
    case 7: {
        Msg m;
        m.o = obj;
        m.a = cmd->a;
        m.b = cmd->b;
        if (ANM(obj)->msg_target) func_0016cce8(ANM(obj)->msg_target, 17, &m, 3, 0);
        func_001b5970(&m, 3);
        break;
    }
    case 8:
        if (Flag1416b0(obj)) {
            if (cmd->argc < 4 || cmd->d == 0 || cmd->a == Id(ANM(obj)->field_9b4))
                YS__MOTION__play_se(ctx, cmd->a * 1000 + cmd->b);
        }
        break;
    case 9: ctx->bf9 |= 1; break;
    case 10: ctx->bf9 |= 2; break;
    case 11: ctx->bf9 |= 4; break;
    case 12: ctx->bf9 |= 8; break;
    case 13:
    case 14:
        if (Flag1416b0(obj)) {
            u16 b = 0;
            if (cmd->argc >= 2) b = cmd->b;
            ((VO*)obj)->vt->f21((VO*)obj, cmd->a, b);
        }
        break;
    case 15:
        if (ANM(obj)->flags_588 & 2) {
            if (YS__BTLOBJ__turn_to_target(obj, cmd->a * 0.017453292f)) ctx->f28 |= 8;
        }
        break;
    case 16: ANM(obj)->field_9b0 = cmd->a; break;
    case 17:
        if (cmd->argc != 0) { s32 x = ctx->x14; if (x != cmd->a) break; }
        if (ANM(obj)->magic) YS__MAGIC__shot(ANM(obj)->magic);
        break;
    case 19: YS__OBJ__footprint(obj, cmd->a); break;
    case 21:
        if (ANM(obj)->flags_588 & 2) {
            if (YS__BTLOBJ__turn_to_lockon(obj, cmd->a * 0.017453292f)) ctx->f28 |= 8;
        }
        break;
    case 22: if (ANM(obj)->flags_588 & 4) YS__PARTY__leave_weapon(obj); break;
    case 23: { f32 v = cmd->a; if (!(ANM(obj)->flags_7f8 & 0x10)) YS__FADE__start(ANM(obj)->fade_82c, 1.0f, 0.0f, v); break; }
    case 24: { f32 v = cmd->a; if (!(ANM(obj)->flags_7f8 & 0x10)) YS__FADE__start(ANM(obj)->fade_82c, 0.0f, 1.0f, v); break; }
    case 25:
        if (Flag1416b0(obj)) {
            void** vt = *(void***)obj;
            ((void (*)(u8*))vt[19])(obj);
        }
        break;
    case 26: YS__OBJ__set_parts_color(obj, 1 << cmd->a, 0x808080, cmd->b); break;
    case 27: func_00194610(obj, 1 << cmd->a, cmd->b); break;
    case 28: if (ANM(obj)->flags_588 & 0x10) { if (Ge(obj)) func_00188120(ANM(obj)->field_300, "revenge"); } break;
    case 29: if (ANM(obj)->flags_588 & 4) func_001775a8(obj); break;
    case 30: { u16 b = 0; if (cmd->argc >= 2) b = cmd->b; YS__LIMIT__PlayVoice(cmd->a, b, obj); break; }
    case 31: vibration_create_by_key(cmd->a); break;
    case 34: if (ANM(obj)->command->req_flags & 4) YS__PLAYER__ability_airslide_sub(obj, ANM(obj)->field_550); break;
    case 35: {
        if (ShouldTurn(obj)) YS__MOTION__start_2(ANM(obj)->motion_140, 4, 16.0f, 0.0f);
        break;
    }
    }
}
#undef ANM
}  // namespace n00189740

// ---- 00189d18 from src/anon/tiny_auto80_solver.cpp
namespace n00189d18 {
u32 YS__ANMATR__each_trigger(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z24YS__ANMATR__each_triggerjjjjjjjj");
extern u8 D_00189740 asm("D_00189740");
// Runs the animation attribute trigger events.
u32 YS__ANMATR__each_trigger_event(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z30YS__ANMATR__each_trigger_eventjjjjjjjj");
u32 YS__ANMATR__each_trigger_event(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r6 = r5;
    r5 = (u32)&D_00189740;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ANMATR__each_trigger)(r4, r5, r6, r7, r8, r9, r10, r11);
}
}  // namespace n00189d18
