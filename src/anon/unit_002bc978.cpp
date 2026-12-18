/*
 * System overview: sound effect bank slots and BGM loading helpers (a later part of the sound code).
 * What it does in the game: assigns and clears the slots of the sound effect banks (field,
 * Gummi, background, footstep, object and weapon banks), switches field/Gummi mode, gives the
 * BGM file name and reads BGM data in a thread, and pauses menu sounds.
 * Main functions: SE_BANK (setFieldMode, setGumiMode, clearField/clearGumi, the Clear and Destroy
 * pairs, getBackGroundBank), se_bank_assign_slot/clear_slot, SOUND::getBgmFileName,
 * SOUND::readBgmThread, Tz::MenuSound::SetPauseImpl.
 * Connections: the main SOUND code is in unit_002b9ab8.cpp; files via YS::FILE and YS::LIBRETTO.
 */
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../tozawa/menu_sound.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../worldmap/libretto.hpp"
#include "../worldmap/rootwindow.hpp"
#include "../worldmap/messagewidget.hpp"
#include "../ohori/sebank.hpp"

// Globals reached by address (symbols for the shiftable build).
extern u32 SR_003617dc asm("D_003617dc");

// ---- 002bc978 from src/anon/tiny_leaf_more.cpp
namespace n002bc978 {
// Returns the sound bank data slot count, or 1 when it is 0.
u32 se_bank_data_slot_count(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23se_bank_data_slot_countjjjj");
u32 se_bank_data_slot_count(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u;
    r15 = ((SeBankData*)r4)->slot_count;
    r2 = (u32)((s32)0u + (1));
    if (r15 != 0u) r2 = r15;
    return r2;
}
}  // namespace n002bc978

// ---- 002bc988 from src/anon/misc_2.cpp
namespace n002bc988 {
s16 se_bank_data_get_id(void* self) asm("_Z19se_bank_data_get_idPv");
s16 se_bank_data_get_id(void* self) { return (s16)(((SeBankData*)self)->id); }
}  // namespace n002bc988

// ---- 002bc990 from src/anon/tiny_wrappers_more.cpp
namespace n002bc990 {
u32 offset_table_get_u16(u32, u32, u32, u32) asm("_Z20offset_table_get_u16jjjj");
u32 offset_table_get_u16_any(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z24offset_table_get_u16_anyjjjj");
u32 offset_table_get_u16_any(u32 a0, u32 a1, u32 a2, u32 a3) {
    return offset_table_get_u16(a0, 0xffffffffu, a2, a3);
}
}  // namespace n002bc990

// ---- 002bc9a8 from src/anon/tiny_auto80_queue.cpp
namespace n002bc9a8 {
// Sets the data id of the sound bank entry using slot `a1` (27 entries).
void find_entry12_set_field(s32 seBankEntry, u32 a1, u32 data_id) asm("_Z22find_entry12_set_fieldijj");
void find_entry12_set_field(s32 seBankEntry, u32 a1, u32 data_id) {
    s32 end = seBankEntry + 324;
    while (1) {
        if ((u32)((SeBankEntry*)seBankEntry)->slot == a1) {
            ((SeBankEntry*)seBankEntry)->data_id = data_id;
            return;
        }
        seBankEntry += 12;
        if (seBankEntry < end) {
            continue;
        }
        return;
    }
}
}  // namespace n002bc9a8

// ---- 002bc9d8 from src/anon/batch_w11.cpp
namespace n002bc9d8 {
struct E2bc { s32 v; s32 key; u32 c; };
// Returns the value stored with a key in the sound bank table, or -1.
s32 se_bank_find_slot(u8* p, s32 key) asm("se_bank_find_slot");
s32 se_bank_find_slot(u8* p, s32 key) {
    E2bc* e = (E2bc*)(p + 132);
    do {
        if (e->key == key) return e->v;
        e++;
    } while ((s32)e < (s32)(p + 300));
    return -1;
}
}  // namespace n002bc9d8

// ---- 002bca10 from src/anon/batch_w22.cpp
namespace n002bca10 {
struct E2bc { s32 b; s32 a; s32 c; };
// Finds an entry with two words among 11; returns the second word or -1.
s32 table_find_two_words(E2bc* t, s32 a, s32 b) asm("table_find_two_words");
s32 table_find_two_words(E2bc* t, s32 a, s32 b) {
    E2bc* e = t;
    do {
        if (e->a == a && e->b == b) return b;
        e++;
    } while ((s32)e < (s32)(t + 11));
    return -1;
}
}  // namespace n002bca10

// ---- 002bca48 from src/anon/tiny_auto80_queue.cpp
namespace n002bca48 {
// Returns the slot of the sound bank entry with data id `a1` in a 27-entry table, or -1.
s32 table_find_word(s32 seBankEntry, u32 a1) asm("_Z15table_find_wordij");
s32 table_find_word(s32 seBankEntry, u32 a1) {
    s32 end = seBankEntry + 324;

    while (1) {
        if ((u32)((SeBankEntry*)seBankEntry)->data_id == a1) {
            return ((SeBankEntry*)seBankEntry)->slot;
        }
        seBankEntry += 12;
        if (seBankEntry < end) {
            continue;
        }
        return -1;
    }
}
}  // namespace n002bca48

// ---- 002bca78 from src/anon/batch_w247.cpp
namespace n002bca78 {
u32 se_bank_data_get_id(void*) asm("_Z19se_bank_data_get_idPv");
s32 se_bank_find_slot(u8*, u32) asm("se_bank_find_slot");
void find_entry12_set_field(u8*, s32, u32) asm("find_entry12_set_field");
s32 se_bank_data_slot_count(void*) asm("se_bank_data_slot_count");
void se_bank_reset_entry(u8*, s32) asm("se_bank_reset_entry");
void se_bank_clear_slot(u8*, s32) asm("se_bank_clear_slot");
// Sound bank: finds the slot of data `a`; if it is not loaded, reserves the next free
// slots for it (count from `b`), clears the extra slots and returns 1. Returns 0 if
// already loaded. Writes the slot and data id to `out` and `out2`.
s32 se_bank_alloc_slots(u8* o, void* a, void* b, s32* out, u32* out2) asm("se_bank_alloc_slots");
s32 se_bank_alloc_slots(u8* o, void* a, void* b, s32* out, u32* out2)
{
    *out2 = se_bank_data_get_id(a);
    s32 r = se_bank_find_slot(o, *out2);
    *out = r;
    if (r == -1) {
        s32 v = ((SE_BANK*)o)->next_slot;
        *out = v;
        find_entry12_set_field(o, v, *out2);
        s32 n = se_bank_data_slot_count(b);
        for (s32 i = 0; i < n - 1; i++) {
            s32 x = ((SE_BANK*)o)->next_slot + i + 1;
            se_bank_reset_entry(o, x);
            se_bank_clear_slot(o, x);
        }
        ((SE_BANK*)o)->next_slot += n;
        return 1;
    }
    return 0;
}
}  // namespace n002bca78

// ---- 002bcb60 from src/anon/auto80_199_queue.cpp
namespace n002bcb60 {
// Gets the sound bank id of `a2` (written to `*a5`) and looks for it with key `a1` in table `a0`;
// if missing, stores it under `a1` and returns 1. Returns 0 if already present. Writes the slot to
// `*a4`.
u32 se_bank_assign_slot_pair_key(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z28se_bank_assign_slot_pair_keyjjjjjjjj");
u32 se_bank_assign_slot_pair_key(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    (void)a3;
    (void)a6;
    (void)a7;

    u32 s16 = a0;
    u32 s17 = a1;
    u32 s18 = a4;
    u32 s19 = a5;

    u32 v = se_bank_data_get_id(a2);
    *(u32*)s19 = v;

    s32 r = table_find_two_words(s16, v, s17);
    *(u32*)s18 = (u32)r;

    u32 ok = 0;
    if (r == -1) {
        *(u32*)s18 = s17;
        find_entry12_set_field(s16, s17, *(u32*)s19);
        ok = 1;
    }

    return ok;
}
}  // namespace n002bcb60

// ---- 002bcbf0 from src/anon/batch_w48.cpp
namespace n002bcbf0 {
s32 se_bank_data_get_id(s32) asm("se_bank_data_get_id");
void find_entry12_set_field(void*, s32, s32) asm("find_entry12_set_field");
// Gets the background sound bank slot for a bank id and swaps between slots 20 and 21 for next time.
void SE_BANK__getBackGroundBank(u8* o, s32 a1, s32 a2, s32* a3, s32* t0) asm("SE_BANK__getBackGroundBank");
void SE_BANK__getBackGroundBank(u8* o, s32 a1, s32 a2, s32* a3, s32* t0) {
    *t0 = se_bank_data_get_id(a1);
    s32 m = ((SE_BANK*)o)->bg_slot;
    *a3 = m;
    find_entry12_set_field(o, m, *t0);
    ((SE_BANK*)o)->bg_slot = ((SE_BANK*)o)->bg_slot == 20 ? 21 : 20;
}
}  // namespace n002bcbf0

// ---- 002bcc60 from src/anon/auto80_199_queue.cpp
namespace n002bcc60 {
// Sound bank: clears and destroys the objects of bank `a0`, clears slots 11-24, then
// stores the data id of `a1` in `*a4` and slot 30 in `*a3`, and registers that id in
// slot 30.
void se_bank_reset_objects_to_slot30(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z31se_bank_reset_objects_to_slot30jjjjjjjj");
void se_bank_reset_objects_to_slot30(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    (void)a2;
    (void)a3;
    (void)a5;
    (void)a6;
    (void)a7;

    u32 s16 = a0;
    u32 s17 = a1;
    u32 s19 = a3;
    u32 s18 = a4;

    SE_BANK__objectClear(s16);
    SE_BANK__objectDestroy(s16);
    se_bank_clear_slots_11_to_24(s16);

    *(u32*)s18 = se_bank_data_get_id(s17);
    *(u32*)s19 = 30;

    find_entry12_set_field(s16, 30, *(u32*)s18);
}
}  // namespace n002bcc60

// ---- 002bccd8 from src/anon/auto80_199_queue.cpp
namespace n002bccd8 {
// Gets the sound bank id of `a2` (written to `*a5`) and looks for it in table `a0`; if missing,
// stores it under `a1` and returns 1. Returns 0 if already present. Writes the slot to `*a4`.
u32 se_bank_assign_slot(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z19se_bank_assign_slotjjjjjjjj");
u32 se_bank_assign_slot(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    (void)a3;
    (void)a5;
    (void)a6;
    (void)a7;

    u32 s16 = a0;
    u32 s17 = a1;
    u32 s18 = a4;
    u32 s19 = a5;

    u32 v = se_bank_data_get_id(a2);
    *(u32*)s19 = v;

    s32 r = table_find_word(s16, v);
    *(u32*)s18 = (u32)r;

    u32 ok = 0;
    if (r == -1) {
        *(u32*)s18 = s17;
        find_entry12_set_field(s16, s17, *(u32*)s19);
        ok = 1;
    }

    return ok;
}
}  // namespace n002bccd8

// ---- 002bcd60 from src/anon/tiny_auto80_queue.cpp
namespace n002bcd60 {
// Searches the 27 sound bank entries for data id `a1`. Returns its slot if it is loaded,
// else -1.
s32 se_bank_lookup_loaded(s32 seBankEntry, u32 a1) asm("_Z21se_bank_lookup_loadedij");
s32 se_bank_lookup_loaded(s32 seBankEntry, u32 a1) {
    s32 end = seBankEntry + 324;

    while (1) {
        if ((u32)((SeBankEntry*)seBankEntry)->data_id == a1) {
            u32 t = (((SeBankEntry*)seBankEntry)->loaded) ^ 1u;
            if (t != 0) {
                return -1;
            }
            return ((SeBankEntry*)seBankEntry)->slot;
        }

        seBankEntry += 12;
        if (seBankEntry < end) {
            continue;
        }
        return -1;
    }
}
}  // namespace n002bcd60

// ---- 002bcda8 from src/anon/tiny_auto80_queue.cpp
namespace n002bcda8 {
// Frees the sound bank entry that uses slot `a1`: resets its slot to its own index, data
// id to -1 and clears the loaded flag.
void se_bank_reset_entry(s32 seBankEntry, u32 a1) asm("_Z19se_bank_reset_entryij");
void se_bank_reset_entry(s32 seBankEntry, u32 a1) {
    s32 i = 0;

    while (1) {
        if ((u32)((SeBankEntry*)seBankEntry)->slot == a1) {
            ((SeBankEntry*)seBankEntry)->slot = i;
            ((SeBankEntry*)seBankEntry)->data_id = -1;
            ((SeBankEntry*)seBankEntry)->loaded = 0;
            return;
        }

        i += 1;
        if (i < 27) {
            seBankEntry += 12;
            continue;
        }
        return;
    }
}
}  // namespace n002bcda8

// ---- 002bcde0 gap
namespace n002bcde0 {
// Clears the state of the sound effect bank slot that holds bank `a1` (27 slots).
void func_002bcde0(u32* a0, u32 a1) asm("func_002bcde0");
void func_002bcde0(u32* a0, u32 a1) {
    u32* end = (u32*)((u8*)a0 + 324);
loop:
    if ((*a0 == a1)) {
        a0[2] = 0;
        return;
    }
    a0 = (u32*)((u8*)a0 + 12);
    if ((s32)a0 < (s32)end) {
        goto loop;
    }
}
}  // namespace n002bcde0

// ---- 002bce10 from src/anon/tiny_auto80_queue.cpp
namespace n002bce10 {
// Sets the flag of the sound bank entry whose id is `a1` in a 27-entry table.
void find_entry12_set_flag(u32* a0, u32 a1) asm("_Z21find_entry12_set_flagPjj");
void find_entry12_set_flag(u32* a0, u32 a1) {
    u32* end = (u32*)((u8*)a0 + 324);
loop:
    if (__builtin_expect(*a0 == a1, 0)) {
        a0[2] = 1;
        return;
    }
    a0 = (u32*)((u8*)a0 + 12);
    if ((s32)a0 < (s32)end) {
        goto loop;
    }
}
}  // namespace n002bce10

// ---- 002bce40 from src/anon/tiny_auto80.cpp
namespace n002bce40 {
void SE_BANK__setFieldMode(u32, u32, u32, u32) asm("_Z21SE_BANK__setFieldModejjjj");
void SE_BANK__setFieldMode(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21SE_BANK__setFieldModejjjj");
struct Obj { u8 pad[324]; u32 x144; u8 pad148[336 - 328]; u8 b150; };
// Clears the sound bank's field mode word (x144) and byte (b150); the other arguments are unused.
void SE_BANK__setFieldMode(u32 a0, u32 a1, u32 a2, u32 a3) {
    Obj* o = (Obj*)a0;
    o->x144 = 0;
    o->b150 = 0;
}
}  // namespace n002bce40

// ---- 002bce50 from src/anon/batch_w65.cpp
namespace n002bce50 {
extern u32 se_bank_field_slots[] asm("se_bank_field_slots");
void SOUND__destroySeBank(u32) asm("SOUND__destroySeBank");
struct Ent12b { u32 a; s32 b; u32 c; };
// Clears the field sound effect bank slots: resets the next free slot (30) and BG slot
// (20), and for all 27 entries restores the default bank id, marks it unused and
// destroys the loaded bank.
void SE_BANK__clearField(u8* p) asm("SE_BANK__clearField");
void SE_BANK__clearField(u8* p) {
    ((SE_BANK*)p)->field_150 = 0;
    ((SE_BANK*)p)->next_slot = 30;
    ((SE_BANK*)p)->bg_slot = 20;
    Ent12b* e = (Ent12b*)p;
    u32* s = se_bank_field_slots;
    s32 i;
    for (i = 26; i >= 0; i--) {
        e->a = *s;
        e->b = -1;
        e->c = 0;
        SOUND__destroySeBank(*s);
        e++;
        s++;
    }
}
}  // namespace n002bce50

// ---- 002bced8 from src/ohori/sebank.cpp
void SE_BANK::setGumiMode() {
    gumi_mode = 1u;
    field_150 = (u8)0u;
}

// ---- 002bcee8 from src/anon/batch_w49.cpp
namespace n002bcee8 {
extern u32 se_bank_gumi_slots[] asm("se_bank_gumi_slots");
void SOUND__destroySeBank(u32) asm("SOUND__destroySeBank");
// Resets the Gummi sound effect bank slots (27) to their defaults and destroys the
// loaded banks.
void SE_BANK__clearGumi(u32* p) asm("SE_BANK__clearGumi");
void SE_BANK__clearGumi(u32* p) {
    u32* s = se_bank_gumi_slots;
    for (s32 i = 0; i < 27; i++) {
        p[0] = *s;
        p[1] = -1;
        p[2] = 0;
        SOUND__destroySeBank(*s);
        p += 3;
        s++;
    }
}
}  // namespace n002bcee8

// ---- 002bcf58 from src/anon/auto200_999.cpp
namespace n002bcf58 {
extern u8 se_bank_field_slots asm("se_bank_field_slots");
// Clears the object sound bank slots: sets the count to 30 and resets the 14 entries to
// their default slots with no data.
void SE_BANK__objectClear(u32 *a0) asm("_Z20SE_BANK__objectClearPj");
void SE_BANK__objectClear(u32 *a0) {
    u32 thirty = 30;
    u32 neg1 = 0xFFFFFFFF;
    a0[82] = thirty;
    s32 i = 13;
    a0 = (u32 *)((u8 *)a0 + 132);
    u32 *base = (u32 *)&se_bank_field_slots;
    u32 *src = (u32 *)((u8 *)base + 44);
    do {
        u32 v = src[0];
        i -= 1;
        a0[0] = v;
        src = (u32 *)((u8 *)src + 4);
        a0[1] = neg1;
        a0[2] = 0;
        a0 = (u32 *)((u8 *)a0 + 12);
    } while (i >= 0);
}
}  // namespace n002bcf58

// ---- 002bcfa0 from src/anon/tiny_auto80_queue.cpp
namespace n002bcfa0 {
extern u8 se_bank_field_slots asm("se_bank_field_slots");
void SOUND__destroySeBank(...) asm("SOUND__destroySeBank");
// Destroys the 14 field sound effect banks.
void SE_BANK__objectDestroy() asm("_Z22SE_BANK__objectDestroyv");
void SE_BANK__objectDestroy() {
    u32* base = (u32*)&se_bank_field_slots;
    u32* p = (u32*)((u8*)base + 44);
    s32 i = 13;
    do {
        SOUND__destroySeBank(*p);
        i -= 1;
        p = (u32*)((u8*)p + 4);
    } while (i >= 0);
}
}  // namespace n002bcfa0

// ---- 002bcfe8 from src/anon/tiny_auto80_queue.cpp
namespace n002bcfe8 {
extern u8 se_bank_field_slots asm("se_bank_field_slots");
// Clears the background sound bank slots: sets the count to 20 and resets the 2 entries
// to their default slots with no data.
void SE_BANK__backGroundClear(u32* a0) asm("_Z24SE_BANK__backGroundClearPj");
void SE_BANK__backGroundClear(u32* a0) {
    u32 thirty = 20;
    u32 neg1 = 0xFFFFFFFF;
    a0[83] = thirty;
    s32 i = 1;
    a0 = (u32*)((u8*)a0 + 300);
    u32* base = (u32*)&se_bank_field_slots;
    u32* src = (u32*)((u8*)base + 100);
    do {
        u32 v = src[0];
        i -= 1;
        a0[0] = v;
        src = (u32*)((u8*)src + 4);
        a0[1] = neg1;
        a0[2] = 0;
        a0 = (u32*)((u8*)a0 + 12);
    } while (i >= 0);
}
}  // namespace n002bcfe8

// ---- 002bd030 from src/anon/tiny_auto80_queue.cpp
namespace n002bd030 {
extern u8 se_bank_field_slots asm("se_bank_field_slots");
void SOUND__destroySeBank(...) asm("SOUND__destroySeBank");
// Destroys the background sound effect banks (the two bank slots kept for the background
// set).
void SE_BANK__backGroundDestroy() asm("_Z26SE_BANK__backGroundDestroyv");
void SE_BANK__backGroundDestroy() {
    u32* base = (u32*)&se_bank_field_slots;
    u32* p = (u32*)((u8*)base + 100);
    s32 i = 1;
loop:
    SOUND__destroySeBank(*p);
    i -= 1;
    if (i >= 0) {
        p = (u32*)((u8*)p + 4);
        goto loop;
    }
}
}  // namespace n002bd030

// ---- 002bd078 from src/anon/tiny_auto80_queue.cpp
namespace n002bd078 {
extern u8 se_bank_field_slots asm("se_bank_field_slots");
// Clears the 5 footstep sound effect bank slots back to their default bank ids.
void SE_BANK__footStepClear(u32* a0) asm("_Z22SE_BANK__footStepClearPj");
void SE_BANK__footStepClear(u32* a0) {
    a0 = (u32*)((u8*)a0 + 24);
    u32 neg1 = 0xFFFFFFFF;
    u32* base = (u32*)&se_bank_field_slots;
    u32* src = (u32*)((u8*)base + 8);
    s32 i = 4;
    do {
        u32 v = src[0];
        i -= 1;
        a0[0] = v;
        src = (u32*)((u8*)src + 4);
        a0[1] = neg1;
        a0[2] = 0;
        a0 = (u32*)((u8*)a0 + 12);
    } while (i >= 0);
}
}  // namespace n002bd078

// ---- 002bd0b8 from src/anon/tiny_auto80_queue.cpp
namespace n002bd0b8 {
extern u8 se_bank_field_slots asm("se_bank_field_slots");
void SOUND__destroySeBank(...) asm("SOUND__destroySeBank");
// Destroys the five footstep sound effect banks.
void SE_BANK__footStepDestroy() asm("_Z24SE_BANK__footStepDestroyv");
void SE_BANK__footStepDestroy() {
    u32* base = (u32*)&se_bank_field_slots;
    u32* p = (u32*)((u8*)base + 8);
    s32 i = 4;
loop:
    SOUND__destroySeBank(*p);
    i -= 1;
    if (i >= 0) {
        p = (u32*)((u8*)p + 4);
        goto loop;
    }
}
}  // namespace n002bd0b8

// ---- 002bd100 from src/anon/tiny_auto80_queue.cpp
namespace n002bd100 {
extern u8 se_bank_field_slots asm("se_bank_field_slots");
// Clears the 4 weapon sound effect bank slots back to their default bank ids.
void SE_BANK__weaponClear(u32* a0) asm("_Z20SE_BANK__weaponClearPj");
void SE_BANK__weaponClear(u32* a0) {
    a0 = (u32*)((u8*)a0 + 84);
    u32 neg1 = 0xFFFFFFFF;
    u32* base = (u32*)&se_bank_field_slots;
    u32* src = (u32*)((u8*)base + 28);
    s32 i = 3;
    do {
        u32 v = src[0];
        i -= 1;
        a0[0] = v;
        src = (u32*)((u8*)src + 4);
        a0[1] = neg1;
        a0[2] = 0;
        a0 = (u32*)((u8*)a0 + 12);
    } while (i >= 0);
}
}  // namespace n002bd100

// ---- 002bd140 from src/anon/tiny_auto80_queue.cpp
namespace n002bd140 {
extern u8 se_bank_field_slots asm("se_bank_field_slots");
void SOUND__destroySeBank(...) asm("SOUND__destroySeBank");
// Destroys the four weapon sound effect banks.
void SE_BANK__weaponDestroy() asm("_Z22SE_BANK__weaponDestroyv");
void SE_BANK__weaponDestroy() {
    u32* base = (u32*)&se_bank_field_slots;
    u32* p = (u32*)((u8*)base + 28);
    s32 i = 3;
loop:
    SOUND__destroySeBank(*p);
    i -= 1;
    if (i >= 0) {
        p = (u32*)((u8*)p + 4);
        goto loop;
    }
}
}  // namespace n002bd140

// ---- 002bd188 from src/anon/batch_w12.cpp
namespace n002bd188 {
void ssl_clear_bank(s32, u32) asm("ssl_clear_bank");
void func_002b6ab8(void) asm("func_002b6ab8");
// Clears a sound bank slot in both sound banks.
void se_bank_clear_slot(u32 a, u32 b) asm("se_bank_clear_slot");
void se_bank_clear_slot(u32 a, u32 b) {
    ssl_clear_bank(2, b);
    ssl_clear_bank(0, b);
    func_002b6ab8();
}
}  // namespace n002bd188

// ---- 002bd1c0 from src/anon/batch_w25.cpp
namespace n002bd1c0 {
extern u32 se_bank_field_slots[] asm("se_bank_field_slots");
void ssl_clear_bank(u32, u32) asm("ssl_clear_bank");
void func_002b6ab8(void) asm("func_002b6ab8");
// Clears the field sound bank slots 11 to 24.
void se_bank_clear_slots_11_to_24(void) asm("se_bank_clear_slots_11_to_24");
void se_bank_clear_slots_11_to_24(void) {
    s32 i;
    for (i = 11; i < 25; i++) {
        ssl_clear_bank(2, se_bank_field_slots[i]);
        ssl_clear_bank(0, se_bank_field_slots[i]);
    }
    func_002b6ab8();
}
}  // namespace n002bd1c0

// ---- 002bd218 from src/anon/tiny.cpp
namespace n002bd218 {
extern u32 D_003617d8 asm("D_003617d8");
extern u32 D_003617dc asm("D_003617dc");
void sound_global_pair_clear(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23sound_global_pair_clearjjjj");
void sound_global_pair_clear(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    D_003617d8 = 0;
    D_003617dc = 0;
}
}  // namespace n002bd218

// ---- 002bd230 from src/anon/batch_w4.cpp
namespace n002bd230 {
extern s32 D_003617d8 asm("D_003617d8");
extern s32 D_003617dc asm("D_003617dc");
// Stores a pair of sound values and returns 1 when the first one did not change.
u32 store_global_pair_bool(s32 a, s32 b) asm("store_global_pair_bool");
u32 store_global_pair_bool(s32 a, s32 b) {
    u32 same = D_003617d8 == a;
    D_003617d8 = a;
    D_003617dc = b;
    return same;
}
}  // namespace n002bd230

// ---- 002bd250 from src/anon/tiny.cpp
namespace n002bd250 {
u32 sound_global_pair_get_second(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z28sound_global_pair_get_secondjjjj");
u32 sound_global_pair_get_second(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)(SR_003617dc);
}
}  // namespace n002bd250

// .rodata 0x374fa8
extern "C" const char bgm_music_path_fmt[] = "bgm/music%03d.bgm";

// ---- 002bd260 from src/anon/batch_w35.cpp
namespace n002bd260 {
void sprintf(char*, const char*, ...) asm("sprintf");
void strlen(char*) asm("strlen");
extern char bgm_music_path_buf[] asm("bgm_music_path_buf");
extern char bgm_music_path_fmt[] asm("bgm_music_path_fmt");
// Builds the music file name for an id in a shared buffer and returns it.
char* SOUND__getBgmFileName(u32 a) asm("SOUND__getBgmFileName");
char* SOUND__getBgmFileName(u32 a) {
    sprintf(bgm_music_path_buf, bgm_music_path_fmt, a);
    strlen(bgm_music_path_buf);
    return bgm_music_path_buf;
}
}  // namespace n002bd260

extern "C" const char bgm_wave_path_fmt[] = "bgm/wave%04d.wd";

// ---- 002bd2a8 from src/anon/tiny_auto80_solver.cpp
namespace n002bd2a8 {
u32 sound_get_bgm_wave_filename(u32) asm("_Z27sound_get_bgm_wave_filenamej");
u32 sprintf(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z7sprintfjjjjjjjj");
u32 strlen(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z6strlenjjjjjjjj");
extern u8 bgm_wave_path_fmt asm("bgm_wave_path_fmt");
extern u8 sound_bgm_wave_filename_buf asm("sound_bgm_wave_filename_buf");
// Builds the music wave file name for an id in a shared buffer and returns it.
u32 sound_get_bgm_wave_filename(u32 a0) asm("_Z27sound_get_bgm_wave_filenamej");
u32 sound_get_bgm_wave_filename(u32 a0) {
    u32 result = (u32)&sound_bgm_wave_filename_buf;
    ((u32(*)(u32, u32, u32))sprintf)(result, (u32)&bgm_wave_path_fmt, a0);
    ((u32(*)(u32))strlen)(result);
    return result;
}
}  // namespace n002bd2a8

extern "C" const s32 D_00374fd0 = 0x8000;

// ---- 002bd2f0 from src/anon/tiny_wrappers_more.cpp
namespace n002bd2f0 {
u32 sound_get_bgm_wave_filename(u32, u32, u32, u32) asm("_Z27sound_get_bgm_wave_filenamejjjj");
u32 sound_get_bgm_wave_filename_from_header(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z39sound_get_bgm_wave_filename_from_headerjjjj");
struct BgmHeader { u8 pad_0[6]; u16 wave_id; };  // wave_id at 0x6
u32 sound_get_bgm_wave_filename_from_header(u32 bgmHeader, u32 wave_id, u32 a2, u32 a3) {
    *(u32*)wave_id = (u32)((BgmHeader*)bgmHeader)->wave_id;
    return sound_get_bgm_wave_filename((u32)((BgmHeader*)bgmHeader)->wave_id, wave_id, a2, a3);
}
}  // namespace n002bd2f0

// ---- 002bd310 from src/anon/batch_w320.cpp
namespace n002bd310 {
struct Heap2bd310;
struct Heap2bd310Vt { void* (*alloc)(Heap2bd310*, u32, s32); void (*free)(Heap2bd310*, void*); };
struct Heap2bd310 { Heap2bd310Vt* vt; };
struct Ctx2bd310 { u32 f0; void* file; u32 f8; void* f12; Heap2bd310* heap; };
void SOUND__bgmStop(void*) asm("SOUND__bgmStop");
s32 func_001688c8(void*) asm("func_001688c8");
void YS__FILE__ReadBack(void*, void*, s32, s32) asm("YS__FILE__ReadBack");
s32 YS__CACHE_BUFF__IsFlushing(void) asm("YS__CACHE_BUFF__IsFlushing");
void func_00102448(Ctx2bd310*, s32) asm("func_00102448");
void transfer_request(void*, s32, void*, s32, s32, s32) asm("transfer_request");
s32 func_002ba200(void) asm("func_002ba200");
void* sound_get_bgm_wave_filename_from_header(void*, s32*) asm("sound_get_bgm_wave_filename_from_header");
s32 store_global_pair_bool(s32, u32) asm("store_global_pair_bool");
// Thread that loads a BGM: stops the current music, reads the BGM and wave files into a
// heap buffer, waits for the cache, transfers them to the sound processor and frees the
// buffer.
void SOUND__readBgmThread(Ctx2bd310* c) asm("SOUND__readBgmThread");
void SOUND__readBgmThread(Ctx2bd310* c)
{
    Heap2bd310* h = c->heap;
    void* fh = c->file;
    void* x = c->f12;
    u32 y = c->f8;
    SOUND__bgmStop(x);
    s32 sz = func_001688c8(fh);
    void* raw = h->vt->alloc(h, (sz + 2111) & ~2047, 0);
    void* buf = (void*)(((u32)raw + 63) & ~63);
    YS__FILE__ReadBack(fh, buf, 0, 0);
    while (YS__CACHE_BUFF__IsFlushing()) func_00102448(c, 0);
    transfer_request(x, 2, buf, sz, 0, 0);
    while (func_002ba200()) func_00102448(c, 0);
    s32 out = 0;
    void* r = sound_get_bgm_wave_filename_from_header(buf, &out);
    h->vt->free(h, raw);
    if (store_global_pair_bool(out, y)) return;
    s32 sz2 = func_001688c8(r);
    void* raw2 = h->vt->alloc(h, (sz2 + 2111) & ~2047, 0);
    void* buf2 = (void*)(((u32)raw2 + 63) & ~63);
    YS__FILE__ReadBack(r, buf2, 0, 0);
    while (YS__CACHE_BUFF__IsFlushing()) func_00102448(c, 0);
    transfer_request(0, 1, buf2, sz2, 0, 0);
    while (func_002ba200()) func_00102448(c, 0);
    h->vt->free(h, raw2);
}
}  // namespace n002bd310

// ---- 002bd538 from src/anon/batch_w13.cpp
namespace n002bd538 {
u32 ssl_get_iop_buffer(void) asm("ssl_get_iop_buffer");
extern u32 sound_iop_buffer asm("sound_iop_buffer");
extern u32 menu_sound_pause_depth asm("menu_sound_pause_depth");
extern u8 D_003617e8 asm("D_003617e8");
// Sets up the IOP sound buffer address and marks it ready.
void sound_iop_buffer_init(void) asm("sound_iop_buffer_init");
void sound_iop_buffer_init(void) {
    menu_sound_pause_depth = 0;
    sound_iop_buffer = ssl_get_iop_buffer();
    D_003617e8 = 1;
}
}  // namespace n002bd538

// ---- 002bd570 from src/anon/tiny.cpp
namespace n002bd570 {
void ssl_rpc_func1(s32) asm("_Z13ssl_rpc_func1i");
void bd_ssl_rpc_func1(BD_VALUE* bd) asm("_Z16bd_ssl_rpc_func1P8BD_VALUE");
void bd_ssl_rpc_func1(BD_VALUE* bd) { ssl_rpc_func1(-1); }
}  // namespace n002bd570

// ---- 002bd588 from src/anon/tiny.cpp
namespace n002bd588 {
void ssl_rpc_func2(void*) asm("_Z13ssl_rpc_func2Pv");
void bd_ssl_rpc_func2(BD_VALUE* bd) asm("_Z16bd_ssl_rpc_func2P8BD_VALUE");
void bd_ssl_rpc_func2(BD_VALUE* bd) { ssl_rpc_func2(bd); }
}  // namespace n002bd588

// ---- 002bd5a0 gap
namespace n002bd5a0 {
void ssl_cmd36(void) asm("ssl_cmd36");
extern u8 D_003617e8 asm("D_003617e8");
void func_002bd5a0(void) asm("func_002bd5a0");
void func_002bd5a0(void) {
    ssl_cmd36();
    D_003617e8 = 0;
}
}  // namespace n002bd5a0

// ---- 002bd5c8 from src/anon/tiny.cpp
namespace n002bd5c8 {
void ssl_pcm_stop(void*) asm("_Z12ssl_pcm_stopPv");
void bd_ssl_pcm_stop(BD_VALUE* bd) asm("_Z15bd_ssl_pcm_stopP8BD_VALUE");
void bd_ssl_pcm_stop(BD_VALUE* bd) { ssl_pcm_stop(bd); }
}  // namespace n002bd5c8

// ---- 002bd5e0 gap
namespace n002bd5e0 {
void ssl_cmd38(void) asm("ssl_cmd38");
void func_002bd5e0(void) asm("func_002bd5e0");
void func_002bd5e0(void) {
    ssl_cmd38();
}
}  // namespace n002bd5e0

// ---- 002bd5f8 gap
namespace n002bd5f8 {
struct SifDma { u32 data; u32 addr; u32 size; u32 mode; };
extern u32 sound_iop_buffer asm("sound_iop_buffer");
void FlushCache(s32) asm("FlushCache");
u32 sceSifSetDma(SifDma*, s32) asm("sifcmd_set_dma");
s32 sceSifDmaStat(u32) asm("sceSifDmaStat");
// Sends sound data to IOP memory slot `slot` (32 KB each) by SIF DMA and waits until it
// is done.
void func_002bd5f8(u32 data, u32 size, s32 slot) asm("func_002bd5f8");
void func_002bd5f8(u32 data, u32 size, s32 slot) {
    SifDma d;
    if (slot < 0) slot = 0;
    d.data = data;
    d.addr = sound_iop_buffer + (slot << 15);
    d.size = size;
    d.mode = 0;
    FlushCache(0);
    u32 id;
    do {
        id = sceSifSetDma(&d, 1);
    } while (id == 0);
    while (sceSifDmaStat(id) >= 0) {
    }
}
}  // namespace n002bd5f8

// ---- 002bd668 gap
namespace n002bd668 {
extern u8 D_003617e8 asm("D_003617e8");
u32 func_002bd668(void) asm("func_002bd668");
u32 func_002bd668(void) {
    return D_003617e8 == 1;
}
}  // namespace n002bd668

// ---- 002bd680 from src/anon/tiny_auto80_queue.cpp
namespace n002bd680 {
extern u32 menu_sound_pause_depth asm("menu_sound_pause_depth");
extern u8  D_003617e8 asm("D_003617e8");
void ssl_rpc_set_pause(...) asm("ssl_rpc_set_pause");
// Menu sound pause: pauses the sound system on the first request and counts nested
// requests.
void Tz__MenuSound__SetPauseImpl() asm("_Z27Tz__MenuSound__SetPauseImplv");
void Tz__MenuSound__SetPauseImpl() {
    if (D_003617e8 != 1) {
        u32 t = menu_sound_pause_depth;
        if (t == 0) {
            ssl_rpc_set_pause(1);
            t = menu_sound_pause_depth;
        }
        menu_sound_pause_depth = t + 1;
    }
}
}  // namespace n002bd680

// ---- 002bd6d0 from src/anon/batch_w33.cpp
namespace n002bd6d0 {
extern u8 D_003617e8 asm("D_003617e8");
extern s32 menu_sound_pause_depth asm("menu_sound_pause_depth");
void ssl_rpc_set_pause(s32) asm("ssl_rpc_set_pause");
void ResetPauseImpl_002bd6d0(void) asm("_ZN2Tz9MenuSound14ResetPauseImplEv");
void ResetPauseImpl_002bd6d0(void) {
    if (D_003617e8 != 1 && menu_sound_pause_depth > 0 && --menu_sound_pause_depth == 0) ssl_rpc_set_pause(0);
}
}  // namespace n002bd6d0

// ---- 002bd720 gap
namespace n002bd720 {
extern u32 menu_sound_pause_depth asm("menu_sound_pause_depth");
u32 func_002bd720(void) asm("func_002bd720");
u32 func_002bd720(void) {
    return menu_sound_pause_depth != 0;
}
}  // namespace n002bd720

// ---- 002bd730 from src/anon/batch_w10.cpp
namespace n002bd730 {
void voice_stream_setup(void*, void*, s32, void*, void*) asm("voice_stream_setup");
extern s32 D_003617f0 asm("D_003617f0");
extern void* sound_stream_voice asm("sound_stream_voice");
void sound_stream_start(s32 a, void* b, void* c, void* d) asm("sound_stream_start");
void sound_stream_start(s32 a, void* b, void* c, void* d) {
    D_003617f0 = a;
    voice_stream_setup(sound_stream_voice, b, 64, c, d);
}
}  // namespace n002bd730

// ---- 002bd760 from src/anon/tiny_wrappers_more80_reloc.cpp
namespace n002bd760 {
u32 voice_stream_fade(u32, u32, u32, u32) asm("_Z17voice_stream_fadejjjj");
extern u8 sound_stream_voice asm("sound_stream_voice");
u32 sound_stream_fade(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17sound_stream_fadejjjj");
u32 sound_stream_fade(u32 a0, u32 a1, u32 a2, u32 a3) {
    return voice_stream_fade(((u32)(*(u32*)((u32)((u32)&sound_stream_voice)))), 0x00000000u, a0, a3);
}
}  // namespace n002bd760

// ---- 002bd788 from src/anon/batch_w57.cpp
namespace n002bd788 {
extern u32 sound_stream_voice asm("sound_stream_voice"); extern u32 D_003617f4 asm("D_003617f4");
extern u8 D_003617f8 asm("D_003617f8");
extern u32 D_0032b91c asm("D_0032b91c");
void voice_stream_reset(void) asm("voice_stream_reset");
u32 func_00102788(u32, u32, u32, u32) asm("func_00102788");
void sound_stream_task(void) asm("sound_stream_task");
// Starts the sound stream: stores its buffer, resets the voice stream and starts the stream thread.
void sound_stream_init(u32 a) asm("sound_stream_init");
void sound_stream_init(u32 a) {
    D_003617f8 = 0;
    sound_stream_voice = a;
    voice_stream_reset();
    D_003617f4 = func_00102788(D_0032b91c, 0, 0x5cc60, (u32)sound_stream_task);
}
}  // namespace n002bd788

// ---- 002bd7d8 from src/anon/batch_w39.cpp
namespace n002bd7d8 {
extern u32 D_0032b91c asm("D_0032b91c");
extern u32 sound_stream_voice asm("sound_stream_voice");
extern u32 D_003617f0 asm("D_003617f0");
extern u32 D_003617f4 asm("D_003617f4");
extern u8 D_003617f8 asm("D_003617f8");
void voice_stream_stop(u32) asm("voice_stream_stop");
void to_1025f8(u32, u32) asm("to_1025f8");
// Stops the voice stream and frees the sound buffers it used.
void global_cleanup(void) asm("global_cleanup");
void global_cleanup(void) {
    voice_stream_stop(sound_stream_voice);
    sound_stream_voice = 0;
    D_003617f0 = 0;
    to_1025f8(D_0032b91c, D_003617f4);
    D_003617f4 = 0;
    D_003617f8 = 0;
}
}  // namespace n002bd7d8

// ---- 002bd838 from src/anon/tiny_auto80_queue.cpp
namespace n002bd838 {
extern u32 sound_stream_voice asm("sound_stream_voice");
extern u8  D_003617f8 asm("D_003617f8");
void voice_stream_update(...) asm("voice_stream_update");
// Finishes a sound stream read: updates the voice stream and clears the reading flag.
void sound_stream_read_done() asm("_Z22sound_stream_read_donev");
void sound_stream_read_done() {
    u32 t = sound_stream_voice;
    if (t != 0) {
        voice_stream_update(t);
        D_003617f8 = 0;
    }
}
}  // namespace n002bd838

// ---- 002bd870 from src/anon/batch_w50.cpp
namespace n002bd870 {
struct VoiceStreamV { u8 p0[0x4802c]; u32 f_4802c; };
s32 voice_stream_check_refill(u8*) asm("voice_stream_check_refill");
extern u8* sound_stream_voice asm("sound_stream_voice");
extern u8* D_003617f0 asm("D_003617f0");
extern u8 D_003617f8 asm("D_003617f8");
void YS__FILE__ReadBack_2(u8*, u8*, u32, s32, void*, s32) asm("YS__FILE__ReadBack_2");
void sound_stream_read_done(void) asm("sound_stream_read_done");
// Sound stream task: when the voice stream needs more data, reads the next block.
void sound_stream_task(void) asm("sound_stream_task");
void sound_stream_task(void) {
    if (!voice_stream_check_refill(sound_stream_voice)) return;
    if (D_003617f8) return;
    u8* p = D_003617f0;
    if (!p) return;
    YS__FILE__ReadBack_2(p, sound_stream_voice, ((VoiceStreamV*)sound_stream_voice)->f_4802c, 16, (void*)sound_stream_read_done, 0);
    D_003617f8 = 1;
}
}  // namespace n002bd870

// ---- 002bd8f8 from src/anon/batch_w228.cpp
namespace n002bd8f8 {
struct V4 {
    f32 x, y, z, w;
    V4(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
};
void* libretto_slot_alloc(u32, void*) asm("libretto_slot_alloc");
void menu__Widget__Widget_2(void*) asm("menu__Widget__Widget_2");
void worldmap_set_view_eye(void*) asm("worldmap_set_view_eye");
void worldmap_set_view_target(void*) asm("worldmap_set_view_target");
extern char D_002be408[] asm("D_002be408");
extern u32 worldmap_libretto_current asm("worldmap_libretto_current");
// Libretto constructor (world map): stores the id and its slot, sets up the widget base,
// registers itself as the current libretto and clears its state and two view vectors.
void worldmap__Libretto__ctor_2(u32* p, u32 a1) asm("worldmap__Libretto__ctor_2");
void worldmap__Libretto__ctor_2(u32* p, u32 a1) {
    p[0] = a1;
    p[1] = (u32)libretto_slot_alloc(a1, D_002be408);
    menu__Widget__Widget_2(p + 2);
    p[15] = 0;
    p[26] = 0;
    worldmap_libretto_current = (u32)p;
    u32* q = p + 11;
    int i = 3;
    do { *q = 0; i--; q++; } while (i >= 0);
    ((u8*)p)[64] = 0;
    V4 v(0.0f, 0.0f, 0.0f, 0.0f);
    worldmap_set_view_eye(&v);
    worldmap_set_view_target(&v);
}
}  // namespace n002bd8f8

// ---- 002bd998 from src/anon/batch_w227.cpp
namespace n002bd998 {
void* libretto_slot_alloc(u32, const void*) asm("libretto_slot_alloc");
void menu__Widget__Widget_2(void*) asm("menu__Widget__Widget_2");
void worldmap_set_view_eye(f32*) asm("worldmap_set_view_eye");
void worldmap_set_view_target(f32*) asm("worldmap_set_view_target");
extern const char D_002be408[] asm("D_002be408");
extern void* worldmap_libretto_current asm("worldmap_libretto_current");
struct U_002bd998 { u32 a; void* b; u8 p0[0x34]; u32 c; u8 p1[0x28]; u32 f; };
// Libretto constructor (world map): stores the id and its slot, sets up the widget base,
// registers itself as the current libretto and clears its state and two view vectors.
void worldmap__Libretto__ctor(U_002bd998* t, u32 a1) asm("worldmap__Libretto__ctor");
void worldmap__Libretto__ctor(U_002bd998* t, u32 a1) {
    t->a = a1;
    t->b = libretto_slot_alloc(a1, D_002be408);
    menu__Widget__Widget_2((u8*)t + 8);
    t->c = 0;
    t->f = 0;
    *(u32*)&worldmap_libretto_current = (u32)t;
    u32* p = (u32*)((u8*)t + 44);
    for (int i = 3; i >= 0; i--) { *p = 0; p++; }
    *((u8*)t + 64) = 0;
    f32 z = 0.0f;
    f32 v[4];
    v[0] = z; v[1] = z; v[2] = z; v[3] = z;
    worldmap_set_view_eye(v);
    worldmap_set_view_target(v);
}
}  // namespace n002bd998

// ---- 002bda38 from src/anon/batch_w62.cpp
namespace n002bda38 {
struct VObj2b { void (**vt)(VObj2b*); u8 pad[28]; VObj2b* next; };
void func_002be148(u8*) asm("func_002be148");
void func_00170950(u32) asm("func_00170950");
void YS__LIBRETTO__Free(u32) asm("YS__LIBRETTO__Free");
void func_00170320(s32) asm("func_00170320");
extern u32 worldmap_libretto_current asm("worldmap_libretto_current");
extern u8 menu_widget_vtable[] asm("menu_widget_vtable");
// World map story scene destructor (second copy): deletes its child objects, frees the
// file buffer and story slot, and clears the current instance.
void worldmap__Libretto__dtor_2(u8* p) asm("worldmap__Libretto__dtor_2");
void worldmap__Libretto__dtor_2(u8* p) {
    func_002be148(p);
    VObj2b* o = (VObj2b*)((worldmap::Libretto*)p)->children;
    while (o) {
        VObj2b* n = o->next;
        if (o) o->vt[1](o);
        o = n;
    }
    if (((worldmap::Libretto*)p)->file_buf) func_00170950(((worldmap::Libretto*)p)->file_buf);
    YS__LIBRETTO__Free(((worldmap::Libretto*)p)->slot);
    func_00170320(-200);
    worldmap_libretto_current = 0;
    *(u32*)&((worldmap::Libretto*)p)->widget_vtbl = (u32)menu_widget_vtable;
}
}  // namespace n002bda38

// ---- 002bdac8 from src/anon/batch_w63.cpp
namespace n002bdac8 {
typedef void (*VFn)(void*);
void func_002be148(void*) asm("func_002be148");
void func_00170950(u32) asm("func_00170950");
void YS__LIBRETTO__Free(u32) asm("YS__LIBRETTO__Free");
void func_00170320(s32) asm("func_00170320");
union U003617fc { u32 v; u8 c; };
extern U003617fc worldmap_libretto_current asm("worldmap_libretto_current");
extern u8 menu_widget_vtable[] asm("menu_widget_vtable");
// World map story scene destructor: deletes its child objects, frees the file buffer and
// the story slot, and clears the current instance.
void worldmap__Libretto__dtor(u8* p) asm("worldmap__Libretto__dtor");
void worldmap__Libretto__dtor(u8* p) {
    func_002be148(p);
    u8* o = (u8*)((worldmap::Libretto*)p)->children;
    while (o) {
        u8* next = (u8*)((worldmap::LibrettoChild*)o)->next;
        if (o) ((worldmap::LibrettoChild*)o)->vt[1](o);
        o = next;
    }
    if (((worldmap::Libretto*)p)->file_buf) func_00170950(((worldmap::Libretto*)p)->file_buf);
    YS__LIBRETTO__Free(((worldmap::Libretto*)p)->slot);
    func_00170320(-200);
    worldmap_libretto_current.v = 0;
    ((worldmap::Libretto*)p)->widget_vtbl = menu_widget_vtable;
}
}  // namespace n002bdac8

// ---- 002bdb58 from src/anon/tiny.cpp
namespace n002bdb58 {
void YS__LIBRETTO__exec(s32) asm("_Z18YS__LIBRETTO__execi");
void worldmap__Libretto__exec(BD_VALUE* bd) asm("_Z24worldmap__Libretto__execP8BD_VALUE");
void worldmap__Libretto__exec(BD_VALUE* bd) { YS__LIBRETTO__exec(bd[1].i); }
}  // namespace n002bdb58

