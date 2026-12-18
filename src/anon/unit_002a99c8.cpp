/*
 * System overview: Jiminy's Journal completion and "new entry" tracking.
 * What it does in the game: works out how complete each Journal category is (worlds, characters,
 * Ansem reports, album, battle records, minigames, puzzles, synthesis, treasures, quests, story,
 * diagrams, navigation) and which entries should show a "new" mark.
 * Main classes: Tz::JmComplete (Init, CheckAll and one Check* and is*Comp pair per category) and
 * Tz::JmNewInfo (Init, CheckAll, Set*Flg, is*New/is*Hist, GetSram); Tz::JmPuzzle::Init.
 * Globals: the completion flags at 0x35f628/0x35f62c and the new-info flags near 0x35f610.
 * Connections: Tz::Jiminy::AreaWorld2JmWorld for world ids, Tz::ItemPicDraw; the Journal screens
 * (unit_002748a0.cpp, unit_0029d008.cpp) read these results.
 */
// Linked unit 0x002a99c8-0x002aeb28 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include <stdarg.h>
#include "../tozawa/jm_newinfo.hpp"
#include "../tozawa/jm_complete.hpp"
#include "../tozawa/jm_puzzle.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "unit_002a99c8_structs.hpp"
#include "jm_puzzle_work.hpp"

// 002a99c8 (was src/anon/batch_w112.cpp)
namespace n002a99c8 {
struct LRec { u16 id; u16 val; u16 pad; u16 flags; u16 h8; u16 h10; u16 h12; u16 h14; };
struct Info { u8 type; u8 pad[3]; u32 value; };
s32 func_00181500(u32) asm("func_00181500");
s32 func_001a6d08(u32) asm("func_001a6d08");
Info* func_001d56c8(u32) asm("func_001d56c8");
s32 func_00276c18(void) asm("func_00276c18");
void dk__Clock__vCountToHMSMS(u32, s32*, s32*, s32*, s32*) asm("dk__Clock__vCountToHMSMS");
// Evaluates an entry's unlock condition: 0 = locked, 1 = available, 2 = cleared, 3 = forced.
s32 Tz__JmQuest__GetQuestStat(LRec* r) asm("Tz__JmQuest__GetQuestStat");
// Evaluates an entry's unlock condition: 0 = locked, 1 = available, 2 = cleared, 3 = forced.
s32 Tz__JmQuest__GetQuestStat(LRec* r) {
    s32 st = 0;
    if (r->flags & 1) {
        if (func_00181500(r->h8)) st = 1;
    } else st = func_001a6d08(r->h8) != 0;
    if (st) {
        if (r->flags & 4) st = func_001d56c8(r->h10)->type != 0;
    }
    if (!st) return func_00276c18() ? 3 : st;
    {
        {
            u16 f = r->flags;
            if (f & 0x10) {
                if (func_00181500(r->h14)) st = 2;
            } else if (f & 0x20) {
                if (func_001a6d08(r->h14)) st = 2;
            } else {
                Info* x = func_001d56c8(r->h10);
                if (r->flags & 0x1000) {
                    if (x->type) st = 2;
                } else if (r->flags & 0x2000) {
                    if (x->type >= 2) st = 2;
                } else if (x->type >= 2) {
                    u32 v;
                    if (x->type != 4) v = x->value;
                    else {
                        s32 h, m, s, fr;
                        dk__Clock__vCountToHMSMS(x->value, &h, &m, &s, &fr);
                        v = h * 3600 + m * 60 + s;
                        if (fr != 0) v++;
                    }
                    if (r->flags & 0x100) {
                        if (!(r->h12 < v)) st = 2;
                    } else if (r->flags & 0x200) {
                        if (!(v < r->h12)) st = 2;
                    }
                }
            }
        }
    }
    return st;
}
}  // namespace n002a99c8

// 002a9b88 (was src/anon/batch_wcx.cpp)
namespace n002a9b88 {
u8* func_00294000(s32) asm("func_00294000");
s32 func_00276c18(void) asm("func_00276c18");
struct Ent16 { u16 id; u8 pad[14]; };
s32 Tz__JmQuest__GetQuestStat(Ent16*) asm("Tz__JmQuest__GetQuestStat");
// 002a9b88: is there a matching table-8 entry (id < 0 = any) that accepts?
s32 Tz__JmQuest__isEnable(s32 id) asm("Tz__JmQuest__isEnable");
// 002a9b88: is there a matching table-8 entry (id < 0 = any) that accepts?
s32 Tz__JmQuest__isEnable(s32 id)
{
    u8* t = func_00294000(8);
    Ent16* e = (Ent16*)(t + 16);
    s32 i;
    for (i = 0; i < ((JmDataHdr*)t)->count; i++) {
        if (id >= 0 && e[i].id != id) continue;
        if (func_00276c18()) break;
        if (Tz__JmQuest__GetQuestStat(&e[i])) break;
    }
    return i < ((JmDataHdr*)t)->count;
}
}  // namespace n002a9b88

// 002a9c40 (was src/anon/batch_wcx2.cpp)
// shared by the functions below (was copied into each namespace)
struct VecD;
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));

namespace n002a9c40 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
// --------------------
struct E2a9c40 { u16 a; u16 id; u8 pad[12]; };
struct T2a9c40 { u8 pad[8]; s32 n; u8 pad2[4]; E2a9c40 e[1]; };
T2a9c40* func_00294000_2a9c40(s32) asm("func_00294000");
s32 Tz__JmQuest__GetQuestStat(E2a9c40*) asm("Tz__JmQuest__GetQuestStat");
// Returns 1 if Journal quest `id` is in progress or complete (state 1 or 2), otherwise
// 0.
s32 jmquest_is_quest_active(u32 id) asm("jmquest_is_quest_active");
s32 jmquest_is_quest_active(u32 id)
{
    s32 i = 0;
    s32 r = 0;
    T2a9c40* t = func_00294000_2a9c40(8);
    E2a9c40* e = t->e;
    for (; i < t->n; i++) {
        if (id != e[i].id) continue;
        s32 k = Tz__JmQuest__GetQuestStat(&e[i]);
        if (k == 1 || k == 2) {
            r = 1;
            break;
        }
    }
    return r;
}
}  // namespace n002a9c40

// 002a9ce8 (was src/anon/batch_w1586_g.cpp)
namespace n002a9ce8 {
extern s32 jm_new_info_flags asm("jm_new_info_flags");
s32 func_00103570(void) asm("func_00103570");
s32 func_001063c0(s32, s32) asm("func_001063c0");
void clear_fixed_blocks(s32) asm("clear_fixed_blocks");
// Allocates and clears the Journal "new" flag buffer.
void Tz__JmNewInfo__Init(void) asm("Tz__JmNewInfo__Init");
void Tz__JmNewInfo__Init(void) {
    s32 p = func_001063c0(0x968, func_00103570());
    clear_fixed_blocks(p);
    jm_new_info_flags = p;
}
}  // namespace n002a9ce8

// 002a9d30 (was src/tozawa/jm_newinfo.cpp)
namespace Tz { // method 002a9d30
void func_00106420(u32) asm("func_00106420");
extern u32 jm_new_info_flags asm("jm_new_info_flags");
// Frees the Journal "new entry" flag buffer on exit.
void JmNewInfo::Exit() {
    u32 r15 = jm_new_info_flags;
    if (r15 != 0u) {
        func_00106420(r15);
        jm_new_info_flags = 0u;
    }
}
}  // Tz

// 002a9d68 (was src/tozawa/jm_newinfo.cpp)
namespace Tz { // method 002a9d68
u32 getSaveRam() asm("_Z10getSaveRamv");
// Returns the Journal "new" flags block in the save data.
u32 JmNewInfo::GetSram() {
    u32 result = getSaveRam();
    result = (u32)((s32)result + 19512);
    return result;
}
}  // Tz

// 002a9d88 (was src/tozawa/jm_newinfo.cpp)
namespace Tz { // method 002a9d88
void Tz__JmNewInfo__CheckChara(...) asm("Tz__JmNewInfo__CheckChara");
void Tz__JmNewInfo__CheckAnsem(...) asm("Tz__JmNewInfo__CheckAnsem");
void Tz__JmNewInfo__CheckAlbum(...) asm("Tz__JmNewInfo__CheckAlbum");
void Tz__JmNewInfo__CheckBattle(...) asm("Tz__JmNewInfo__CheckBattle");
void Tz__JmNewInfo__CheckQuest(...) asm("Tz__JmNewInfo__CheckQuest");
void Tz__JmNewInfo__CheckMiniGame(...) asm("Tz__JmNewInfo__CheckMiniGame");
void Tz__JmNewInfo__CheckTreasure(...) asm("Tz__JmNewInfo__CheckTreasure");
void Tz__JmNewInfo__CheckNavi(...) asm("Tz__JmNewInfo__CheckNavi");
void Tz__JmNewInfo__CheckSynthesis(...) asm("Tz__JmNewInfo__CheckSynthesis");
void Tz__JmNewInfo__CheckStory(...) asm("Tz__JmNewInfo__CheckStory");
void Tz__JmNewInfo__CheckPuzzle(...) asm("Tz__JmNewInfo__CheckPuzzle");
// Checks every Journal category for new info.
void JmNewInfo::CheckAll() {
    Tz__JmNewInfo__CheckChara();
    Tz__JmNewInfo__CheckAnsem();
    Tz__JmNewInfo__CheckAlbum();
    Tz__JmNewInfo__CheckBattle();
    Tz__JmNewInfo__CheckQuest();
    Tz__JmNewInfo__CheckMiniGame();
    Tz__JmNewInfo__CheckTreasure();
    Tz__JmNewInfo__CheckNavi();
    Tz__JmNewInfo__CheckSynthesis();
    Tz__JmNewInfo__CheckStory();
    Tz__JmNewInfo__CheckPuzzle();
}
}  // Tz

// 002a9df0 (was src/anon/batch_w67.cpp)
namespace n002a9df0 {
struct BitInfo { u32 a, b; s32 n; };
u32* func_002a9d68(void) asm("func_002a9d68");
void jm_diagram_get_enabled_bits(u32*) asm("jm_diagram_get_enabled_bits");
BitInfo* func_00294000(s32) asm("func_00294000");
union PtrWord { u32* p; u32 u; };
extern PtrWord jm_new_info_flags asm("jm_new_info_flags");
// 002a9df0: clear the bits that are also set in the other set
void Tz__JmNewInfo__CheckChara(void) asm("Tz__JmNewInfo__CheckChara");
// 002a9df0: clear the bits that are also set in the other set
void Tz__JmNewInfo__CheckChara(void)
{
    u32* other = func_002a9d68();
    jm_diagram_get_enabled_bits(jm_new_info_flags.p);
    BitInfo* v = func_00294000(3);
    for (s32 i = 0; i < v->n; i++) {
        u32* base = jm_new_info_flags.p;
        u32 off = (u32)i >> 5;
        u32 m = 1 << (i & 31);
        u32 w = base[off];
        if ((w & m) && (other[off] & m)) base[off] = w & ~m;
    }
}
}  // namespace n002a9df0

// 002a9e98 (was src/anon/batch_wcx.cpp)
namespace n002a9e98 {
u8* func_00294000(s32) asm("func_00294000");
extern u32* jm_new_info_flags asm("jm_new_info_flags");
// Returns whether Journal character `id` is marked new. With a negative id it returns 1
// if any character is new.
s32 Tz__JmNewInfo__isCharaNew(s32 id) asm("Tz__JmNewInfo__isCharaNew");
s32 Tz__JmNewInfo__isCharaNew(s32 id)
{
    s32 r = 0;
    u8* t = func_00294000(3);
    if (id < 0) {
        for (u32 i = 0; (s32)i < ((JmDataHdr*)t)->count; i++) {
            r = (jm_new_info_flags[i >> 5] & (1 << (i & 31))) != 0;
            if (r) break;
        }
    } else {
        r = (jm_new_info_flags[(u32)id >> 5] & (1 << (id & 31))) != 0;
    }
    return r;
}
}  // namespace n002a9e98

// 002a9f50 (was src/anon/batch_w86.cpp)
namespace n002a9f50 {
struct Lst { u8 p0[8]; s32 n; };
extern u32* jm_new_info_flags asm("jm_new_info_flags");
u32* func_002a9d68(void) asm("func_002a9d68");
Lst* func_00294000(s32) asm("func_00294000");
// Jiminy's Journal: returns 1 if character `id` is flagged and seen (or not flagged),
// checked against the history bits. With `id` < 0 returns 1 only if every flagged
// character has been seen.
s32 Tz__JmNewInfo__isCharaHist(s32 id) asm("Tz__JmNewInfo__isCharaHist");
s32 Tz__JmNewInfo__isCharaHist(s32 id)
{
    s32 r = 1;
    u32* bits = func_002a9d68();
    Lst* l = func_00294000(3);
    if (id < 0) {
        s32 n = l->n;
        for (s32 i = 0; i < n; i++) {
            u32 m = 1 << (i & 31);
            if (jm_new_info_flags[(u32)i >> 5] & m) {
                r = (bits[(u32)i >> 5] & m) != 0;
                if (!r) break;
            }
        }
    } else {
        u32 m = 1 << (id & 31);
        s32 t = 0;
        if (jm_new_info_flags[(u32)id >> 5] & m) t = (bits[(u32)id >> 5] & m) != 0;
        r = t;
    }
    return r;
}
}  // namespace n002a9f50

// 002aa048 (was src/anon/batch_w30.cpp)
namespace n002aa048 {
u32* func_002a9d68(void) asm("func_002a9d68");
// Sets bit n in the bitmap returned by func_002a9d68.
void Tz__JmNewInfo__SetCharaFlg(u32 n) asm("Tz__JmNewInfo__SetCharaFlg");
// Sets bit n in the bitmap returned by func_002a9d68.
void Tz__JmNewInfo__SetCharaFlg(u32 n) {
    u32* b = func_002a9d68();
    u32 bit = 1 << (n & 31);
    if (!(b[n >> 5] & bit)) b[n >> 5] |= bit;
}
}  // namespace n002aa048

// 002aa098 (was src/anon/batch_wcx.cpp)
namespace n002aa098 {
extern u32* jm_new_info_flags asm("jm_new_info_flags");
s32 Tz__JmNewInfo__isCharaNew(s32) asm("Tz__JmNewInfo__isCharaNew");
u8* func_00294000(s32) asm("func_00294000");
// Returns 1 if world `id` has a new Journal character entry (any world when < 0).
s32 Tz__JmNewInfo__isWorldCharaNew(s32 id) asm("Tz__JmNewInfo__isWorldCharaNew");
s32 Tz__JmNewInfo__isWorldCharaNew(s32 id)
{
    s32 r = 0;
    if (id < 0) {
        r = Tz__JmNewInfo__isCharaNew(-1);
    } else {
        u8* t = func_00294000(3);
        s32 n = ((JmDataHdr*)t)->count;
        u8* e = t + 16;
        for (s32 i = 0; i < n; i++, e += 36) {
            if (*(s8*)e == id) {
                u32 k = ((JmInfoEnt*)e)->flag;
                if (jm_new_info_flags[k >> 5] & (1 << (k & 31))) { r = 1; break; }
            }
        }
    }
    return r;
}
}  // namespace n002aa098

// 002aa148 (was src/anon/batch_w90.cpp)
namespace n002aa148 {
// 002aa148 / 002aa378 / 002ab368: test unlock bits against the "available" mask.
JmSram* func_002a9d68(void) asm("func_002a9d68");
s32 Tz__JmNewInfo__isCharaHist(s32) asm("Tz__JmNewInfo__isCharaHist");
u8* func_00294000(s32) asm("func_00294000");
extern JmSram* jm_new_info_flags asm("jm_new_info_flags");
// Jiminy's Journal: returns 1 if every flagged character entry of world `id` has been
// seen (its history bit is set); 0 if one is missing. With `id` < 0 it checks all
// characters.
s32 Tz__JmNewInfo__isWorldCharaHist(s32 id) asm("Tz__JmNewInfo__isWorldCharaHist");
s32 Tz__JmNewInfo__isWorldCharaHist(s32 id)
{
    s32 r = 1;
    JmSram* bits = func_002a9d68();
    if (id < 0) {
        r = Tz__JmNewInfo__isCharaHist(-1);
    } else {
        u8* tbl = func_00294000(3);
        s32 n = ((JmDataHdr*)tbl)->count;
        u8* e = tbl + 16;
        for (s32 i = 0; i < n; i++, e += 36) {
            if ((s8)e[0] == id) {
                u16 b = ((JmInfoEnt*)e)->flag;
                u32 m = 1 << (b & 31);
                if (jm_new_info_flags->bits_0[b >> 5] & m) {
                    r = (bits->bits_0[b >> 5] & m) != 0;
                    if (!r) break;
                }
            }
        }
    }
    return r;
}
}  // namespace n002aa148

// 002aa220 (was src/anon/batch_wcx2.cpp)
namespace n002aa220 {
// --------------------
struct E2aa220 { u8 d[8]; };
struct T2aa220 { u8 pad[8]; s32 n; u8 pad2[4]; E2aa220 e[1]; };
T2aa220* func_00294000_2aa220(s32) asm("func_00294000");
JmSram* func_002a9d68_2aa220() asm("func_002a9d68");
s32 func_002943e8_2aa220(E2aa220*) asm("func_002943e8");
extern JmSram* D_0035f610_2aa220 asm("jm_new_info_flags");
// Journal: marks as new every Ansem report the player owns that is not yet in the seen
// list.
void Tz__JmNewInfo__CheckAnsem() asm("Tz__JmNewInfo__CheckAnsem");
void Tz__JmNewInfo__CheckAnsem()
{
    s32 i = 0;
    JmSram* save = func_002a9d68_2aa220();
    T2aa220* t = func_00294000_2aa220(4);
    E2aa220* e = t->e;
    for (; i < t->n; i++) {
        if (func_002943e8_2aa220(&e[i])) {
            u32 m = 1 << (i & 31);
            u32* sb = save->bits_13c;
            if (!(sb[(u32)i >> 5] & m)) {
                u32* gb = D_0035f610_2aa220->bits_13c;
                u32* q = &gb[(u32)i >> 5];
                *q |= m;
            }
        }
    }
}
}  // namespace n002aa220

// 002aa2f8 (was src/anon/batch_w51.cpp)
namespace n002aa2f8 {
extern JmSram* jm_new_info_flags asm("jm_new_info_flags");
static inline u32 flagTest(u32 n) {
    u32* f = jm_new_info_flags->bits_13c;
    return (f[n >> 5] & (1 << (n & 31))) != 0;
}
// Test flag n, or any of flags 0..12 when n < 0.
u32 Tz__JmNewInfo__isAnsemNew(s32 n) asm("Tz__JmNewInfo__isAnsemNew");
// Test flag n, or any of flags 0..12 when n < 0.
u32 Tz__JmNewInfo__isAnsemNew(s32 n) {  // test_bit_global_b
    if (n < 0) {
        u32 r;
        for (s32 i = 0; i < 13; i++) {
            r = flagTest(i);
            if (r) break;
        }
        return r;
    }
    return flagTest(n);
}
}  // namespace n002aa2f8

// 002aa378 (was src/anon/batch_w90.cpp)
namespace n002aa378 {
// 002aa148 / 002aa378 / 002ab368: test unlock bits against the "available" mask.
JmSram* func_002a9d68(void) asm("func_002a9d68");
extern JmSram* jm_new_info_flags asm("jm_new_info_flags");
static inline u32 Bit(u32* a, u32 i) { return a[i >> 5] & (1 << (i & 31)); }
// Jiminy's Journal: returns whether Ansem report `id` is flagged and seen. With `id` < 0
// returns 1 only if all 13 flagged reports are seen.
s32 Tz__JmNewInfo__isAnsemHist(s32 id) asm("Tz__JmNewInfo__isAnsemHist");
s32 Tz__JmNewInfo__isAnsemHist(s32 id)
{
    JmSram* bits = func_002a9d68();
    s32 r = 1;
    if (id < 0) {
        u32* own = bits->bits_13c;
        u32* all = jm_new_info_flags->bits_13c;
        for (s32 i = 0; i < 13; i++) {
            if (Bit(all, i)) {
                r = Bit(own, i) != 0;
                if (!r) break;
            }
        }
    } else {
        s32 k = 0;
        if (Bit(jm_new_info_flags->bits_13c, id)) k = Bit(bits->bits_13c, id) != 0;
        r = k;
    }
    return r;
}
}  // namespace n002aa378

// 002aa450 (was src/anon/batch_w26.cpp)
namespace n002aa450 {
JmSram* jm_get_sram(s32) asm("_ZN2Tz9JmNewInfo7GetSramEv");
// Sets bit i in the save-data bit array.
void Tz__JmNewInfo__SetAnsemFlg(u32 i) asm("Tz__JmNewInfo__SetAnsemFlg");
// Sets bit i in the save-data bit array.
void Tz__JmNewInfo__SetAnsemFlg(u32 i) {
    u32* bits = jm_get_sram(i)->bits_13c;
    u32 bit = 1 << (i & 31);
    if (!(bits[i >> 5] & bit)) bits[i >> 5] |= bit;
}
}  // namespace n002aa450

// 002aa4a8 (was src/anon/batch_wcx2.cpp)
namespace n002aa4a8 {
// --------------------
struct E2aa4a8 { s8 k; u8 pad[11]; };
struct T2aa4a8 { u8 pad[8]; s32 n; u8 pad2[4]; E2aa4a8 e[1]; };
T2aa4a8* func_00294000_2aa4a8(s32) asm("func_00294000");
s32 func_00294268_2aa4a8(E2aa4a8*) asm("func_00294348");
extern JmSram* D_0035f610_2aa4a8 asm("jm_new_info_flags");
JmSram* func_002a9d68_2aa4a8() asm("func_002a9d68");
// Checks the Journal album entries for new photos and sets their new bits.
void Tz__JmNewInfo__CheckAlbum() asm("Tz__JmNewInfo__CheckAlbum");
void Tz__JmNewInfo__CheckAlbum()
{
    s32 i = 0;
    s32 prev = -1;
    s32 j = 0;
    JmSram* save = func_002a9d68_2aa4a8();
    T2aa4a8* t = func_00294000_2aa4a8(2);
    E2aa4a8* e = t->e;
    for (; i < t->n; i++) {
        s32 k = e[i].k;
        if (prev != k) {
            prev = k;
            j = 0;
        }
        if (func_00294268_2aa4a8(&e[i])) {
            u32 m = 1 << (j & 31);
            u32* sb = &save->bits_44[e[i].k];
            if (!(sb[(u32)j >> 5] & m)) {
                u32* gb = &D_0035f610_2aa4a8->bits_44[e[i].k];
                u32* q = &gb[(u32)j >> 5];
                *q |= m;
            }
        }
        j++;
    }
}
}  // namespace n002aa4a8

// 002aa5b8 (was src/anon/batch_wcx2.cpp)
namespace n002aa5b8 {
// --------------------
struct E2aa5b8 { s8 key; u8 pad[11]; };
struct T2aa5b8 { u8 pad[8]; s32 n; u8 pad2[4]; E2aa5b8 e[1]; };
T2aa5b8* func_00294000_2aa5b8(s32) asm("func_00294000");
// Jiminy's Journal: in the album table, finds the entry index of `nth` within the run of
// rows with world key `key`. Returns the index in that world, or -1.
s32 Tz__JmNewInfo__GetAlbumWorldIdx(s32 key, s32 nth) asm("Tz__JmNewInfo__GetAlbumWorldIdx");
s32 Tz__JmNewInfo__GetAlbumWorldIdx(s32 key, s32 nth)
{
    bool found = false;
    T2aa5b8* t = func_00294000_2aa5b8(2);
    s32 r = -1;
    s32 i = 0;
    E2aa5b8* e = t->e;
    for (; i < t->n; i++, e++) {
        if (key != e->key) {
            r = -1;
            if (found) break;
        } else {
            if (!found) {
                found = true;
                r = 0;
            }
            if (i == nth) break;
            r++;
        }
    }
    if (i >= t->n) r = -1;
    return r;
}
}  // namespace n002aa5b8

// 002aa668 (was src/anon/batch_wcx2.cpp)
namespace n002aa668 {
s32 Tz__JmNewInfo__isAlbumNew(s32, s32) asm("Tz__JmNewInfo__isAlbumNew");
// --------------------
struct T2aa668 { u8 pad[8]; s32 n; };
T2aa668* func_00294000_2aa668(s32) asm("func_00294000");
s32 func_002aa5b8_2aa668(s32, s32) asm("Tz__JmNewInfo__GetAlbumWorldIdx");
extern JmSram* D_0035f610_2aa668 asm("jm_new_info_flags");
// Jiminy's Journal: returns whether album entry `nth` of world `key` has its "new" bit
// set. With `nth` < 0 returns 1 if any entry of that world is new.
s32 Tz__JmNewInfo__isAlbumNew(s32 key, s32 nth) asm("Tz__JmNewInfo__isAlbumNew");
s32 Tz__JmNewInfo__isAlbumNew(s32 key, s32 nth)
{
    s32 r = 0;
    s32 b;
    T2aa668* t = func_00294000_2aa668(2);
    if (nth < 0) {
        for (s32 i = 0; i < t->n; i++) {
            b = func_002aa5b8_2aa668(key, i);
            if (b < 0) continue;
            u32* g = &D_0035f610_2aa668->bits_44[key];
            r = (g[(u32)b >> 5] & (1 << (b & 31))) != 0;
            if (r) break;
        }
    } else {
        b = func_002aa5b8_2aa668(key, nth);
        u32* g = &D_0035f610_2aa668->bits_44[key];
        r = (g[(u32)b >> 5] & (1 << (b & 31))) != 0;
    }
    return r;
}
}  // namespace n002aa668

// 002aa788 (was src/anon/perm_002aa788.cpp)
namespace n002aa788 {
typedef unsigned int u32;
typedef signed int s32;
s32 func_002a9d68() asm("_ZN2Tz9JmNewInfo7GetSramEv");
s32 func_00294000(s32) asm("_ZN2Tz6JmInfo7GetDataEi");
u32 Tz__JmNewInfo__GetAlbumWorldIdx(s32, s32) asm("Tz__JmNewInfo__GetAlbumWorldIdx");
extern s32 jm_new_info_flags asm("jm_new_info_flags");
// Returns nonzero if the Album photo `id` has been seen before (history flag), looking
// up its world index. `a` is probably the photo set.
s32 Tz__JmNewInfo__isAlbumHist(s32 a, s32 id) asm("Tz__JmNewInfo__isAlbumHist");
s32 Tz__JmNewInfo__isAlbumHist(s32 a, s32 id)
{
  s32 base = func_002a9d68();
  s32 r = 1;
  s32 t = func_00294000(2);
  if (id < 0)
  {
    s32 i;
    for (i = 0; i < ((JmDataHdr*)t)->count; i++)
    {
      s32 bit = Tz__JmNewInfo__GetAlbumWorldIdx(a, i);
      if (bit >= 0)
      {
        s32 q = jm_new_info_flags + (a * 4);
        q += (((u32) bit) >> 5) * 4;
        u32 m = 1 << (bit & 0x1f);
        if (((JmSram*)q)->bits_44[0] & m)
        {
          s32 q2 = base + (a * 4);
          q2 += (((u32) bit) >> 5) * 4;
          r = (((JmSram*)q2)->bits_44[0] & m) != 0;
          if (!r)
          {
            return r;
          }
        }
      }
    }

  }
  else
  {
    u32 bit = r = Tz__JmNewInfo__GetAlbumWorldIdx(a, id);
    u32 w = bit >> 5;
    s32 q = jm_new_info_flags + (a * 4);
    q += w * 4;
    u32 m = 1 << (bit & 0x1f);
    s32 k = 0;
    if (((JmSram*)q)->bits_44[0] & m)
    {
      s32 q2 = base + (a * 4);
      q2 += (bit >> 5) * 4;
      k = (((JmSram*)q2)->bits_44[0] & m) != 0;
    }
    r = k;
  }
  return r;
}
}  // namespace n002aa788

// 002aa8e0 (was src/anon/batch_w52.cpp)
namespace n002aa8e0 {
JmSram* func_002a9d68(u32, u32) asm("func_002a9d68");
u32 Tz__JmNewInfo__GetAlbumWorldIdx(u32, u32) asm("Tz__JmNewInfo__GetAlbumWorldIdx");
// Sets bit `bit` in row a of the bitmap at +68.
void Tz__JmNewInfo__SetAlbumFlg(s32 a, u32 b) asm("Tz__JmNewInfo__SetAlbumFlg");
// Sets bit `bit` in row a of the bitmap at +68.
void Tz__JmNewInfo__SetAlbumFlg(s32 a, u32 b) {
    JmSram* base = func_002a9d68(a, b);
    u32 bit = Tz__JmNewInfo__GetAlbumWorldIdx(a, b);
    u32* row = &base->bits_0[a + 17];
    u32 m = 1 << (bit & 31);
    if (!(row[bit >> 5] & m)) row[bit >> 5] |= m;
}
}  // namespace n002aa8e0

// 002aa960 (was src/anon/batch_wcx2.cpp)
namespace n002aa960 {
// --------------------
struct E2aa960 { u8 d[8]; };
struct T2aa960 { u8 pad[8]; s32 n; u8 pad2[4]; E2aa960 e[1]; };
T2aa960* func_00294000_2aa960(s32) asm("func_00294000");
JmSram* func_002a9d68_2aa960() asm("func_002a9d68");
s32 func_002944d0_2aa960(E2aa960*) asm("func_002944d0");
extern JmSram* D_0035f610_2aa960 asm("jm_new_info_flags");
// Journal: marks as new every unlocked battle record that is not yet in the seen list.
void Tz__JmNewInfo__CheckBattle() asm("Tz__JmNewInfo__CheckBattle");
void Tz__JmNewInfo__CheckBattle()
{
    s32 i = 0;
    JmSram* save = func_002a9d68_2aa960();
    T2aa960* t = func_00294000_2aa960(6);
    E2aa960* e = t->e;
    for (; i < t->n; i++) {
        if (func_002944d0_2aa960(&e[i])) {
            u32 m = 1 << (i & 31);
            u32* sb = save->bits_84;
            if (!(sb[(u32)i >> 5] & m)) {
                u32* gb = D_0035f610_2aa960->bits_84;
                u32* q = &gb[(u32)i >> 5];
                *q |= m;
            }
        }
    }
}
}  // namespace n002aa960

// 002aaa38 (was src/anon/batch_wcx2.cpp)
namespace n002aaa38 {
// ---- 002aaa38
extern JmSram* jm_new_info_flags asm("jm_new_info_flags");
static inline bool Bit_002aaa38(u32* b, u32 i) { b += i >> 5; return (*b & (1 << (i & 31))) != 0; }
bool f_002aaa38(s32 n) asm("Tz__JmNewInfo__isBattleNew");
// Journal: with `n` < 0 returns true if any "new info" flag is set, otherwise returns
// flag `n`.
bool f_002aaa38(s32 n) asm("Tz__JmNewInfo__isBattleNew");
bool f_002aaa38(s32 n) {
    if (n < 0) {
        u32* b = jm_new_info_flags->bits_84;
        bool r;
        s32 i = 0;
        do { r = (b[(u32)i >> 5] & (1 << (i & 31))) != 0; if (r) break; } while (++i < 32);
        return r;
    }
    return Bit_002aaa38(jm_new_info_flags->bits_84, n);
}
}  // namespace n002aaa38

// 002aaab8 (was src/anon/batch_w76.cpp)
namespace n002aaab8 {
static inline bool TestBit(u32* bits, u32 i) { return (bits[i >> 5] & (1 << (i & 31))) != 0; }
extern JmSram* jm_new_info_flags asm("jm_new_info_flags");
JmSram* func_002a9d68(s32) asm("func_002a9d68");
// Returns whether a battle history entry has been seen in the Journal. With a negative
// id it checks all 32 entries and returns false if any unlocked entry is still unseen.
bool Tz__JmNewInfo__isBattleHist(s32 id) asm("Tz__JmNewInfo__isBattleHist");
bool Tz__JmNewInfo__isBattleHist(s32 id)
{
    JmSram* a = func_002a9d68(id);
    bool r = true;
    if (id < 0) {
        for (s32 i = 0; i < 32; i++) {
            if (TestBit(jm_new_info_flags->bits_84, i)) {
                r = TestBit(a->bits_84, i);
                if (!r) break;
            }
        }
    } else {
        r = TestBit(jm_new_info_flags->bits_84, id) && TestBit(a->bits_84, id);
    }
    return r;
}
}  // namespace n002aaab8

// 002aab90 (was src/anon/batch_w27.cpp)
namespace n002aab90 {
JmSram* func_002a9d68(void) asm("func_002a9d68");
// Sets a Journal "new battle record" flag bit.
void Tz__JmNewInfo__SetBattleFlg(u32 n) asm("Tz__JmNewInfo__SetBattleFlg");
void Tz__JmNewInfo__SetBattleFlg(u32 n) {
    u32* arr = func_002a9d68()->bits_84;

    u32 i = n >> 5;
    n &= 31;
    u32 v = arr[i];
    if (!(v & (1 << n))) arr[i] = v | (1 << n);
}
}  // namespace n002aab90

// 002aabe8 (was src/anon/batch_wcx2.cpp)
namespace n002aabe8 {
// --------------------
struct E2aabe8 { u8 d[16]; };
struct T2aabe8 { u8 pad[8]; s32 n; u8 pad2[4]; E2aabe8 e[1]; };
T2aabe8* func_00294000_2aabe8(s32) asm("func_00294000");
JmSram* func_002a9d68_2aabe8() asm("func_002a9d68");
s32 func_002a99c8_2aabe8(E2aabe8*) asm("Tz__JmQuest__GetQuestStat");
extern JmSram* D_0035f610_2aabe8 asm("jm_new_info_flags");
// Journal: marks as new every started quest (state not 0 or 3) that is not yet in the
// seen list.
void Tz__JmNewInfo__CheckQuest() asm("Tz__JmNewInfo__CheckQuest");
void Tz__JmNewInfo__CheckQuest()
{
    s32 i = 0;
    JmSram* save = func_002a9d68_2aabe8();
    T2aabe8* t = func_00294000_2aabe8(8);
    E2aabe8* e = t->e;
    for (; i < t->n; i++) {
        s32 r = func_002a99c8_2aabe8(&e[i]);
        if (r != 0 && r != 3) {
            u32 m = 1 << (i & 31);
            u32* sb = save->bits_94;
            if (!(sb[(u32)i >> 5] & m)) {
                u32* gb = D_0035f610_2aabe8->bits_94;
                u32* q = &gb[(u32)i >> 5];
                *q |= m;
            }
        }
    }
}
}  // namespace n002aabe8

// 002aacd8 (was src/anon/batch_w54.cpp)
namespace n002aacd8 {
extern JmSram* jm_new_info_flags asm("jm_new_info_flags");
static inline s32 bit_test(u32* b, u32 i) {
    return (b[i >> 5] & (1 << (i & 31))) != 0;
}
// test flag n; n < 0 tests whether any of the 192 flags is set
s32 Tz__JmNewInfo__isQuestNew(s32 n) asm("Tz__JmNewInfo__isQuestNew");
// test flag n; n < 0 tests whether any of the 192 flags is set
s32 Tz__JmNewInfo__isQuestNew(s32 n) {  // test_bit_global_d
    if (n < 0) {
        s32 r;
        s32 i;
        u32* b = jm_new_info_flags->bits_94;
        for (i = 0; i < 192; i++) {
            r = bit_test(b, i);
            if (r) break;
        }
        return r;
    }
    return bit_test(jm_new_info_flags->bits_94, n);
}
}  // namespace n002aacd8

// 002aad58 (was src/anon/batch_w77.cpp)
namespace n002aad58 {
extern JmSram* jm_new_info_flags asm("jm_new_info_flags");
JmSram* func_002a9d68(void) asm("func_002a9d68");
static inline s32 TestBit(u32* bits, u32 i)
{
    return bits[i >> 5] & (1 << (i & 31));
}
// Returns whether a quest history entry has been seen in the Journal. With `n` negative
// it checks all 192 entries and returns 0 if any unlocked entry is still unseen.
s32 Tz__JmNewInfo__isQuestHist(s32 n) asm("Tz__JmNewInfo__isQuestHist");
s32 Tz__JmNewInfo__isQuestHist(s32 n)
{
    JmSram* a = func_002a9d68();
    s32 r = 1;
    if (n < 0) {
        for (s32 i = 0; i < 192; i++) {
            if (TestBit(jm_new_info_flags->bits_94, i)) {
                r = TestBit(a->bits_94, i) != 0;
                if (!r) break;
            }
        }
    } else {
        r = TestBit(jm_new_info_flags->bits_94, n) && TestBit(a->bits_94, n);
    }
    return r;
}
}  // namespace n002aad58

// 002aae30 (was src/anon/batch_w28.cpp)
namespace n002aae30 {
JmSram* func_002a9d68(void) asm("func_002a9d68");
// Set bit n in a bitset at +0x94 (stores only when it changes).
void Tz__JmNewInfo__SetQuestFlg(u32 n) asm("Tz__JmNewInfo__SetQuestFlg");
// Set bit n in a bitset at +0x94 (stores only when it changes).
void Tz__JmNewInfo__SetQuestFlg(u32 n) {
    u32* arr = func_002a9d68()->bits_94;
    u32* w = (u32*)((n >> 5) * 4 + (u32)arr);
    u32 v = *w;
    u32 bit = 1 << (n & 31);
    if (!(v & bit)) *w = v | bit;
}
}  // namespace n002aae30

// 002aae88 (was src/anon/batch_wcx2.cpp)
namespace n002aae88 {
// test_bit_global_a
s32 Tz__JmNewInfo__isWorldQuestNew(s32) asm("Tz__JmNewInfo__isWorldQuestNew");
// --------------------
struct E2aae88 { u16 id; u8 pad[14]; };
struct T2aae88 { u8 pad[8]; s32 n; u8 pad2[4]; E2aae88 e[1]; };
T2aae88* func_00294000_2aae88(s32) asm("func_00294000");
s32 Tz__JmNewInfo__isQuestNew(s32) asm("Tz__JmNewInfo__isQuestNew");
extern JmSram* D_0035f610_2aae88 asm("jm_new_info_flags");
// Returns 1 if world `id` has a new Journal quest entry (any world when < 0).
s32 Tz__JmNewInfo__isWorldQuestNew(s32 id) asm("Tz__JmNewInfo__isWorldQuestNew");
s32 Tz__JmNewInfo__isWorldQuestNew(s32 id)
{
    s32 r = 0;
    T2aae88* t = func_00294000_2aae88(8);
    E2aae88* e = t->e;
    if (id < 0) {
        r = Tz__JmNewInfo__isQuestNew(-1);
    } else {
        for (s32 i = 0; i < t->n; i++) {
            if (e[i].id != id) continue;
            u32* bits = D_0035f610_2aae88->bits_94;
            if (bits[(u32)i >> 5] & (1 << (i & 31))) {
                r = 1;
                break;
            }
        }
    }
    return r;
}
}  // namespace n002aae88

// 002aaf40 (was src/anon/batch_w89.cpp)
namespace n002aaf40 {
struct Tbl { u8 pad[8]; s32 count; u32 pad2; };
struct Ent16 { u16 id; u8 pad[14]; };
static inline bool BitTest(u32* b, u32 i) { return b[i >> 5] & (1 << (i & 31)); }
extern JmSram* jm_new_info_flags asm("jm_new_info_flags");
JmSram* func_002a9d68(void) asm("func_002a9d68");
Tbl* func_00294000(s32) asm("func_00294000");
s32 Tz__JmNewInfo__isQuestHist(s32) asm("Tz__JmNewInfo__isQuestHist");
// Returns 1 if every new quest of world `id` (any world when < 0) has been seen; 0 if
// one has not.
s32 Tz__JmNewInfo__isWorldQuestHist(s32 id) asm("Tz__JmNewInfo__isWorldQuestHist");
s32 Tz__JmNewInfo__isWorldQuestHist(s32 id) {
    s32 r = 1;
    JmSram* g = func_002a9d68();
    Tbl* t = func_00294000(8);
    Ent16* e = (Ent16*)(t + 1);
    if (id < 0) r = Tz__JmNewInfo__isQuestHist(-1);
    else {
        s32 n = t->count;
        for (u32 i = 0; (s32)i < n; i++, e++) {
            if (e->id != id) continue;
            if (BitTest(jm_new_info_flags->bits_94, i)) {
                r = BitTest(g->bits_94, i);
                if (!r) break;
            }
        }
    }
    return r;
}
}  // namespace n002aaf40

// 002ab020 (was src/anon/batch_w246.cpp)
namespace n002ab020 {
struct W246Bits { u32 w[8];
  inline bool test(u32 i) { return (w[i >> 5] & (1 << (i & 31))) != 0; }
  inline void set(u32 i) { u32* p = w; p += i >> 5; *p |= 1 << (i & 31); } };
struct W246Sram { u8 pad[136]; W246Bits bits; };
struct W246Score { u8 v; inline bool ok() { return v >= 2; } };
W246Sram* GetSram(void) asm("_ZN2Tz9JmNewInfo7GetSramEv");
u8* JmInfo_GetData(s32) asm("_ZN2Tz6JmInfo7GetDataEi");
W246Score* GetScore(s32) asm("_ZN2YS8MINIGAME8GetScoreEi");
extern W246Sram* jm_new_info_flags asm("jm_new_info_flags");
// Journal: checks each minigame's saved score and marks newly completed ones.
void Tz__JmNewInfo__CheckMiniGame(void) asm("Tz__JmNewInfo__CheckMiniGame");
void Tz__JmNewInfo__CheckMiniGame(void) {
    W246Sram* sram = GetSram();
    u8* data = JmInfo_GetData(7);
    for (s32 i = 0; i < ((JmDataHdr*)data)->count; i++) {
        W246Score* sc = GetScore(*(u16*)(data + 22 + i * 8));
        if (sc->ok() && !sram->bits.test(i)) jm_new_info_flags->bits.set(i);
    }
}
}  // namespace n002ab020

// 002ab100 (was src/anon/batch_w55.cpp)
namespace n002ab100 {
extern JmSram* jm_new_info_flags asm("jm_new_info_flags");
// Tests flag n, or whether any of the 96 flags is set when n is negative.
s32 Tz__JmNewInfo__isMiniGameNew(s32 n) asm("Tz__JmNewInfo__isMiniGameNew");
// Tests flag n, or whether any of the 96 flags is set when n is negative.
s32 Tz__JmNewInfo__isMiniGameNew(s32 n) {  // test_bit_global_c
    if (n < 0) {
        u32* bits = jm_new_info_flags->bits_88;
        s32 r;
        s32 i = 0;
        do {
            r = (bits[(u32)i >> 5] & (1 << (i & 31))) != 0;
            i++;
            if (r) break;
        } while (i < 96);
        return r;
    }
    JmSram* b = jm_new_info_flags;
    u32 o = ((u32)n >> 5) * 4;
    b = (JmSram*)((u8*)b + o);
    return (b->bits_88[0] & (1 << (n & 31))) != 0;
}
}  // namespace n002ab100

// 002ab180 (was src/anon/batch_wcx2.cpp)
namespace n002ab180 {
// --------------------
JmSram* func_002a9d68_2ab180() asm("func_002a9d68");
extern JmSram* D_0035f610_2ab180 asm("jm_new_info_flags");
// Tests whether minigame `id` is recorded in the Journal save bits (0 if it is not a known entry).
// With `id` < 0, returns 1 only if every known minigame is recorded.
s32 Tz__JmNewInfo__isMiniGameHist(s32 id) asm("Tz__JmNewInfo__isMiniGameHist");
s32 Tz__JmNewInfo__isMiniGameHist(s32 id)
{
    JmSram* save = func_002a9d68_2ab180();
    s32 r = 1;
    if (id < 0) {
        u32* g = D_0035f610_2ab180->bits_88;
        u32* sv = save->bits_88;
        for (s32 i = 0; i < 96; i++) {
            u32 m = 1 << (i & 31);
            if (g[(u32)i >> 5] & m) {
                r = (sv[(u32)i >> 5] & m) != 0;
                if (!r) break;
            }
        }
    } else {
        u32 m = 1 << (id & 31);
        u32 w = ((u32)id >> 5) * 4;
        s32 x = 0;
        if (((JmSram*)((u8*)D_0035f610_2ab180 + w))->bits_88[0] & m)
            x = (((JmSram*)((u8*)save + w))->bits_88[0] & m) != 0;
        r = x;
    }
    return r;
}
}  // namespace n002ab180

// 002ab258 (was src/anon/batch_w29.cpp)
namespace n002ab258 {
JmSram* func_002a9d68(void) asm("func_002a9d68");
// Sets bit n in the bitset at +136 (only if not already set).
void Tz__JmNewInfo__SetMiniGameFlg(u32 n) asm("Tz__JmNewInfo__SetMiniGameFlg");
// Sets bit n in the bitset at +136 (only if not already set).
void Tz__JmNewInfo__SetMiniGameFlg(u32 n) {
    JmSram* b = func_002a9d68();
    u32* w = (u32*)((n >> 5) * 4 + (u32)b->bits_88);
    u32 bit = 1 << (n & 31);
    if (!(*w & bit)) *w |= bit;
}
}  // namespace n002ab258

// 002ab2b0 (was src/anon/batch_w239.cpp)
namespace n002ab2b0 {
void* func_00294000(s32) asm("func_00294000");
s32 Tz__JmNewInfo__isMiniGameNew(s32) asm("Tz__JmNewInfo__isMiniGameNew");
// test_bit_global_c
extern JmSram* jm_new_info_flags asm("jm_new_info_flags");
// Tests whether the minigames of world `id` have any new Journal entry. Returns nonzero
// if so.
s32 Tz__JmNewInfo__isWorldMiniGameNew(s32 id) asm("Tz__JmNewInfo__isWorldMiniGameNew");
s32 Tz__JmNewInfo__isWorldMiniGameNew(s32 id) {
    s32 r = 0;
    s32* p = (s32*)func_00294000(7);
    u16* base = (u16*)((u8*)p + 16);
    if (id < 0) {
        r = Tz__JmNewInfo__isMiniGameNew(-1);  // test_bit_global_c
    } else {
        s32 n = p[2];
        s32 i = 0;
        if (n > 0) {
            u16* e = base;
            do {
                u16 v = *e;
                e += 4;
                if (v == id) {
                    u32* bits = jm_new_info_flags->bits_88;

                    if (bits[(u32)i >> 5] & (1 << (i & 31))) { r = 1; break; }
                }
                i++;
            } while (i < n);
        }
    }
    return r;
}
}  // namespace n002ab2b0

// 002ab368 (was src/anon/batch_w90.cpp)
namespace n002ab368 {
// 002aa148 / 002aa378 / 002ab368: test unlock bits against the "available" mask.
JmSram* func_002a9d68(void) asm("func_002a9d68");
u8* func_00294000(s32) asm("func_00294000");
s32 Tz__JmNewInfo__isMiniGameHist(s32) asm("Tz__JmNewInfo__isMiniGameHist");
extern JmSram* jm_new_info_flags asm("jm_new_info_flags");
static inline u32 Bit(u32* a, u32 i) { return a[i >> 5] & (1 << (i & 31)); }
// Returns 1 if every new mini-game record of world `id` (any world when < 0) has been
// seen; 0 if one has not.
s32 Tz__JmNewInfo__isWorldMiniGameHist(s32 id) asm("Tz__JmNewInfo__isWorldMiniGameHist");
s32 Tz__JmNewInfo__isWorldMiniGameHist(s32 id)
{
    s32 r = 1;
    JmSram* bits = func_002a9d68();
    u8* tbl = func_00294000(7);
    u16* e = (u16*)(tbl + 16);
    if (id < 0) {
        r = Tz__JmNewInfo__isMiniGameHist(-1);
    } else {
        s32 n = ((JmDataHdr*)tbl)->count;
        for (s32 i = 0; i < n; i++, e += 4) {
            if (*e == id && Bit(jm_new_info_flags->bits_88, i)) {
                r = Bit(bits->bits_88, i) != 0;
                if (!r) break;
            }
        }
    }
    return r;
}
}  // namespace n002ab368

// 002ab448 (was src/anon/batch_w83.cpp)
namespace n002ab448 {
s32 func_00181500(s32) asm("func_00181500");
extern JmSram* jm_new_info_flags asm("jm_new_info_flags");
JmSram* func_002a9d68(void) asm("func_002a9d68");
u8* YS__TREASURE__TABLE__Each(u8*) asm("YS__TREASURE__TABLE__Each");
void* Tz__Jiminy__AreaWorld2JmWorld(u8) asm("Tz__Jiminy__AreaWorld2JmWorld");
s32 func_002954e0(void*) asm("func_002954e0");
// Jiminy's Journal: for every treasure in the table that is tied to a progress flag
// which is set, and whose world is open in the Journal, sets its "new" bit if it has not
// been seen.
void Tz__JmNewInfo__CheckTreasure(void) asm("Tz__JmNewInfo__CheckTreasure");
void Tz__JmNewInfo__CheckTreasure(void) {
    u32* bits = func_002a9d68()->bits_ec;
    u8* it = 0;
    for (u32 i = 0;; i++) {
        it = YS__TREASURE__TABLE__Each(it);
        if (!it) return;
        if (it[4]) continue;
        u16 id = ((TreasureEnt*)it)->progress_flag;
        if (!id) continue;
        if (id == 2048) continue;
        if (!func_00181500(id)) continue;
        s32 v = func_002954e0(Tz__Jiminy__AreaWorld2JmWorld(it[5]));
        u32 w = i >> 5;
        u32 bit = 1 << (i & 31);
        if (v) {
            if (!(bits[w] & bit)) {
                u8* a = (u8*)jm_new_info_flags->bits_ec;
                a += w * 4;
                *(u32*)a |= bit;
            }
        }
    }
}
}  // namespace n002ab448

// 002ab540 (was src/anon/batch_w91.cpp)
namespace n002ab540 {
// --- 002ab540
static inline bool tbit91(u32* a, u32 i) { return (a[i >> 5] & (1 << (i & 31))) != 0; }
extern JmSram* jm_new_info_flags asm("jm_new_info_flags");
u8* YS__TREASURE__TABLE__Each(u8*) asm("YS__TREASURE__TABLE__Each");
s32 Tz__Jiminy__AreaWorld2JmWorld(u8) asm("Tz__Jiminy__AreaWorld2JmWorld");
// Returns 1 if any treasure (of Journal world `who`, or of all worlds when negative) is
// still marked new in the Journal.
u32 Tz__JmNewInfo__isTreasureNew(s32 who) asm("Tz__JmNewInfo__isTreasureNew");
u32 Tz__JmNewInfo__isTreasureNew(s32 who) {
    u8* p = 0;
    u32 r = 0;
    for (u32 i = 0;; i++) {
        p = YS__TREASURE__TABLE__Each(p);
        if (!p) break;
        if (p[4]) continue;
        u16 t = ((TreasureEnt*)p)->progress_flag;
        if (t == 0 || t == 2048) continue;
        s32 v = Tz__Jiminy__AreaWorld2JmWorld(p[5]);
        if (who >= 0 && v != who) continue;
        if (tbit91(jm_new_info_flags->bits_ec, i)) { r = 1; break; }
    }
    return r;
}
}  // namespace n002ab540

// 002ab620 (was src/anon/batch_w3881.cpp)
namespace n002ab620 {
JmSram* func_002a9d68() asm("func_002a9d68");
extern JmSram* jm_new_info_flags asm("jm_new_info_flags");
u8* YS__TREASURE__TABLE__Each(u8*) asm("YS__TREASURE__TABLE__Each");
s32 Tz__Jiminy__AreaWorld2JmWorld(u8) asm("Tz__Jiminy__AreaWorld2JmWorld");
// Walks every entry and checks that each one selected (not hidden, kind not 0 or 0x800, matching key
// when key >= 0) whose bit is set in the global flag set is also set in the save data's flag set.
s32 Tz__JmNewInfo__isTreasureHist(s32 key) asm("Tz__JmNewInfo__isTreasureHist");
// Walks every entry and checks that each one selected (not hidden, kind not 0 or 0x800, matching key
// when key >= 0) whose bit is set in the global flag set is also set in the save data's flag set.
s32 Tz__JmNewInfo__isTreasureHist(s32 key)
{
    u8* e = 0;
    s32 i = 0;
    s32 r = 1;
    JmSram* save = func_002a9d68();
    u32* sb = save->bits_ec;
    for (;;) {
        e = YS__TREASURE__TABLE__Each(e);
        if (e == 0) break;
        if (e[4] == 0 && ((TreasureEnt*)e)->progress_flag != 0 && ((TreasureEnt*)e)->progress_flag != 0x800
            && (key < 0 || Tz__Jiminy__AreaWorld2JmWorld(e[5]) == key)) {
            u32* gb = jm_new_info_flags->bits_ec;
            u32 m = 1 << (i & 31);
            if (gb[(u32)i >> 5] & m) {
                r = (sb[(u32)i >> 5] & m) != 0;
                if (!r) break;
            }
        }
        i++;
    }
    return r;
}
}  // namespace n002ab620

// 002ab728 (was src/anon/batch_w78.cpp)
namespace n002ab728 {
void Tz__JmNewInfo__SetTreasureFlg(s32) asm("Tz__JmNewInfo__SetTreasureFlg");
JmSram* func_002a9d68(s32) asm("func_002a9d68");
extern JmSram* jm_new_info_flags asm("jm_new_info_flags");
u8* YS__TREASURE__TABLE__Each(u8*) asm("YS__TREASURE__TABLE__Each");
s32 Tz__Jiminy__AreaWorld2JmWorld(u8) asm("Tz__Jiminy__AreaWorld2JmWorld");
// Journal: marks as seen every treasure of Journal world `id` that has a progress flag
// and is flagged new.
void Tz__JmNewInfo__SetTreasureFlg(s32 id) asm("Tz__JmNewInfo__SetTreasureFlg");
void Tz__JmNewInfo__SetTreasureFlg(s32 id) {
    u32* bits = func_002a9d68(id)->bits_ec;
    u8* e = 0;
    u32 i = 0;
    for (;; i++) {
        e = YS__TREASURE__TABLE__Each(e);
        if (!e) break;
        if (e[4]) continue;
        if (((TreasureEnt*)e)->progress_flag == 0) continue;
        if (((TreasureEnt*)e)->progress_flag == 0x800) continue;
        if (Tz__Jiminy__AreaWorld2JmWorld(e[5]) != id) continue;
        u32 m = 1 << (i & 31);
        u32 w4 = (i >> 5) * 4;
        if (((JmSram*)((u8*)jm_new_info_flags + w4))->bits_ec[0] & m) {
            u32 w = bits[i >> 5];
            if (!(w & m)) bits[i >> 5] = w | m;
        }
    }
}
}  // namespace n002ab728

// 002ab818 (was src/anon/batch_w1799.cpp)
namespace n002ab818 {
// ---- Tz__JmNewInfo__CheckNavi ----
struct W1799E { u8 a, b; u16 id; };
struct W1799T { u8 a, b, type; };
W1799T* YS__ITEM_TABLE__Get(u16) asm("YS__ITEM_TABLE__Get");
W1799E* YS__TREASURE__TABLE__Each(W1799E*) asm("YS__TREASURE__TABLE__Each");
s32 func_002a43b0(W1799E*) asm("func_002a43b0");
JmSram* func_002a9d68() asm("func_002a9d68");
extern JmSram* jm_new_info_flags asm("jm_new_info_flags");
// Jiminy's Journal: for every map (navi) treasure that has been found and is not seen,
// sets its "new" bit.
void Tz__JmNewInfo__CheckNavi(void) asm("Tz__JmNewInfo__CheckNavi");
void Tz__JmNewInfo__CheckNavi(void) {
    W1799E* p = 0;
    u32 i = 0;
    s32 bits = (s32)func_002a9d68()->bits_12c;
    for (;;) {
        do {
            p = YS__TREASURE__TABLE__Each(p);
            if (p == 0) return;
        } while (YS__ITEM_TABLE__Get(p->id)->type != 22);
        {
            s32 r = func_002a43b0(p);
            u32 w = (i >> 5) * 4;
            u32 m = 1 << (i & 31);
            i++;
            if (__builtin_expect(r == 0, 0)) continue;
            if (*(u32*)(w + bits) & m) continue;
            s32 d = (s32)jm_new_info_flags->bits_12c; *(u32*)(d + w) |= m;
        }
    }
}
}  // namespace n002ab818

// 002ab8e8 (was src/anon/batch_w76.cpp)
namespace n002ab8e8 {
static inline bool TestBit(u32* bits, u32 i) { return (bits[i >> 5] & (1 << (i & 31))) != 0; }
extern JmSram* jm_new_info_flags asm("jm_new_info_flags");
u8* YS__TREASURE__TABLE__Each(u8*) asm("YS__TREASURE__TABLE__Each");
s32 Tz__Jiminy__AreaWorld2JmWorld(u8) asm("Tz__Jiminy__AreaWorld2JmWorld");
u8* YS__ITEM_TABLE__Get(u16) asm("YS__ITEM_TABLE__Get");
// table24_find_by_id
bool Tz__JmNewInfo__isNaviNew(s32 who) asm("Tz__JmNewInfo__isNaviNew");
// table24_find_by_id
bool Tz__JmNewInfo__isNaviNew(s32 who)
{
    u8* e = 0;
    u32 idx = 0;
    bool r = false;
    for (;;) {
        e = YS__TREASURE__TABLE__Each(e);
        if (!e) break;
        if (YS__ITEM_TABLE__Get(((TreasureEnt*)e)->item)[2] != 22) continue;
        if (who >= 0 && Tz__Jiminy__AreaWorld2JmWorld(e[5]) != who) { idx++; continue; }
        if (TestBit(jm_new_info_flags->bits_12c, idx)) { r = true; break; }
        idx++;
    }
    return r;
}
}  // namespace n002ab8e8

// 002ab9c8 (was src/anon/batch_wcx2.cpp)
namespace n002ab9c8 {
s32 Tz__JmNewInfo__isNaviHist(s32) asm("Tz__JmNewInfo__isNaviHist");
// --------------------
JmSram* func_002a9d68_2ab9c8() asm("func_002a9d68");
extern JmSram* D_0035f610_2ab9c8 asm("jm_new_info_flags");
u8* func_001a82b0_2ab9c8(u8*) asm("YS__TREASURE__TABLE__Each");
u8* func_001a80c8_2ab9c8(u16) asm("YS__ITEM_TABLE__Get");
s32 func_002764b0_2ab9c8(u8) asm("Tz__Jiminy__AreaWorld2JmWorld");
// Jiminy's Journal: returns 1 if every flagged map (navi) treasure of world `key` (all
// worlds if negative) has been seen; 0 if one is missing.
s32 Tz__JmNewInfo__isNaviHist(s32 key) asm("Tz__JmNewInfo__isNaviHist");
s32 Tz__JmNewInfo__isNaviHist(s32 key)
{
    u8* e = 0;
    s32 i = 0;
    s32 r = 1;
    JmSram* save = func_002a9d68_2ab9c8();
    u32* sb = save->bits_12c;
    for (;;) {
        e = func_001a82b0_2ab9c8(e);
        if (e == 0) break;
        if (func_001a80c8_2ab9c8(((TreasureEnt*)e)->item)[2] != 22) continue;
        if (key >= 0 && func_002764b0_2ab9c8(e[5]) != key) { i++; continue; }
        u32* gb = D_0035f610_2ab9c8->bits_12c;
        u32 m = 1 << (i & 31);
        if (!(gb[(u32)i >> 5] & m)) { i++; continue; }
        r = (sb[(u32)i >> 5] & m) != 0;
        i++;
        if (!r) break;
    }
    return r;
}
}  // namespace n002ab9c8

// 002abac8 (was src/anon/batch_wcx2.cpp)
namespace n002abac8 {
// --------------------
JmSram* func_002a9d68_2abac8() asm("func_002a9d68");
extern JmSram* D_0035f610_2abac8 asm("jm_new_info_flags");
u8* func_001a82b0_2abac8(u8*) asm("YS__TREASURE__TABLE__Each");
u8* func_001a80c8_2abac8(u16) asm("YS__ITEM_TABLE__Get");
s32 func_002764b0_2abac8(u8) asm("Tz__Jiminy__AreaWorld2JmWorld");
// Jiminy's Journal: marks as seen every flagged map (navi) treasure of world `key`.
void Tz__JmNewInfo__SetNaviFlg(s32 key) asm("Tz__JmNewInfo__SetNaviFlg");
void Tz__JmNewInfo__SetNaviFlg(s32 key)
{
    u8* e = 0;
    s32 i = 0;
    JmSram* save = func_002a9d68_2abac8();
    u32* sb = save->bits_12c;
    for (;;) {
        e = func_001a82b0_2abac8(e);
        if (e == 0) break;
        if (func_001a80c8_2abac8(((TreasureEnt*)e)->item)[2] != 22) continue;
        if (func_002764b0_2abac8(e[5]) != key) { i++; continue; }
        {
            u32* gb = D_0035f610_2abac8->bits_12c;
            u32 m = 1 << (i & 31);
            if (gb[(u32)i >> 5] & m) {
                if (!(sb[(u32)i >> 5] & m)) sb[(u32)i >> 5] |= m;
            }
        }
        i++;
    }
}
}  // namespace n002abac8

// 002abba8 (was src/anon/batch_w1790_gnsa.cpp)
namespace n002abba8 {
// ---- 002abba8 ----
static inline int w1790_bitTest(u32* p, u32 i) { return p[i >> 5] & (1 << (i & 0x1f)); }
static inline void w1790_bitSet(u32* p, u32 i) { *(u32*)((u8*)p + ((i >> 5) << 2)) |= (1 << (i & 0x1f)); }
JmSram* jm_GetSram(void) asm("_ZN2Tz9JmNewInfo7GetSramEv");
s32 Tz__JmSynthe__isEnableRecipe(void) asm("Tz__JmSynthe__isEnableRecipe");
s32 Tz__JmSynthe__isEnableMaterial(void) asm("Tz__JmSynthe__isEnableMaterial");
extern JmSram* jm_new_info_flags asm("jm_new_info_flags");
// Journal: marks the four synthesis entries as new when their recipe or material list
// became available and was not seen yet.
void Tz__JmNewInfo__CheckSynthesis(void) asm("Tz__JmNewInfo__CheckSynthesis");
void Tz__JmNewInfo__CheckSynthesis(void) {
    JmSram* p = jm_GetSram();
    s32 a = Tz__JmSynthe__isEnableRecipe();
    u32* bits = p->bits_140;
    s32 b = Tz__JmSynthe__isEnableMaterial();

    u32 i;
    for (i = 0; (s32)i < 4; i++) {
        s32 f;
        if (i == 0 || i == 3) f = a; else f = b;
        if (f) {
            if (!w1790_bitTest(bits, i)) w1790_bitSet(jm_new_info_flags->bits_140, i);
        }
    }
}
}  // namespace n002abba8

// 002abc60 (was src/anon/perm_002abc60.cpp)
namespace n002abc60 {
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
extern JmSram *jm_new_info_flags asm("jm_new_info_flags");
inline static s32 chk2(u32 *b, u32 n)
{
  return (b[n >> 5] & (1 << (n & 31))) != 0;
}
// Jiminy's Journal: returns whether synthesis entry `n` has its "new" mark. With `n` < 0
// it checks entries 0-3 and returns the first nonzero result.
s32 Tz__JmNewInfo__isSynthesisNew(s32 n) asm("Tz__JmNewInfo__isSynthesisNew");
s32 Tz__JmNewInfo__isSynthesisNew(s32 n)
{
  s32 new_var;
  if (n < 0)
  {
    s32 r;
    s32 i;
    u32 *b = jm_new_info_flags->bits_140;
    for (i = 0; i < 4; i++)
    {
      r = chk2(b, i);
      if (r)
      {
        break;
      }
    }

    new_var = r;
    return new_var;
  }
  new_var = n;
  return chk2(jm_new_info_flags->bits_140, new_var);
}
}  // namespace n002abc60

// 002abce8 (was src/anon/batch_w3752.cpp)
namespace n002abce8 {
static inline bool TB(u32* b, u32 i) { return (b[i >> 5] & (1 << (i & 31))) != 0; }
JmSram* func_002a9d68() asm("func_002a9d68");
extern JmSram* jm_new_info_flags asm("jm_new_info_flags");
// Jiminy's Journal: returns whether synthesis entry `x` is flagged and seen. With `x` <
// 0 returns 1 only if all 4 flagged entries are seen.
s32 Tz__JmNewInfo__isSynthesisHist(s32 x) asm("Tz__JmNewInfo__isSynthesisHist");
s32 Tz__JmNewInfo__isSynthesisHist(s32 x)
{
    JmSram* base = func_002a9d68();
    s32 r = 1;
    s32 k;
    if (x < 0) {
        for (s32 i = 0; i < 4; i++) {
            k = i;
            if (TB(jm_new_info_flags->bits_140, k)) {
                r = TB(base->bits_140, k);
                if (!r) break;
            }
        }
    } else {
        k = x;
        s32 t = 0;
        if (TB(jm_new_info_flags->bits_140, k)) t = TB(base->bits_140, k);
        r = t;
    }
    return r;
}
}  // namespace n002abce8

// 002abdc8 (was src/anon/batch_w36.cpp)
namespace n002abdc8 {
JmSram* func_002a9d68(void) asm("func_002a9d68");
// Journal: sets the four synthesis "new" flags.
void Tz__JmNewInfo__SetSynthesisFlg(void) asm("Tz__JmNewInfo__SetSynthesisFlg");
void Tz__JmNewInfo__SetSynthesisFlg(void) {
    u32* bits = func_002a9d68()->bits_140;
    s32 i;
    for (i = 0; i < 4; i++) {
        u32* w = (u32*)(((u32)i >> 5) * 4 + (u32)bits);
        u32 m = 1 << (i & 31);
        if (!(*w & m)) *w |= m;
    }
}
}  // namespace n002abdc8

// 002abe28 (was src/anon/batch_wcx2.cpp)
namespace n002abe28 {
// --------------------
struct E2abe28 { s8 k; u8 pad[11]; };
struct T2abe28 { u8 pad[8]; s32 n; u8 pad2[4]; E2abe28 e[1]; };
T2abe28* func_00294000_2abe28(s32) asm("func_00294000");
s32 func_00294268_2abe28(E2abe28*) asm("func_00294268");
extern JmSram* D_0035f610_2abe28 asm("jm_new_info_flags");
JmSram* func_002a9d68_2abe28() asm("func_002a9d68");
// Checks Jiminy's Journal story entries for new pages and sets their new bits.
void Tz__JmNewInfo__CheckStory() asm("Tz__JmNewInfo__CheckStory");
void Tz__JmNewInfo__CheckStory()
{
    s32 i = 0;
    s32 prev = -1;
    s32 j = 0;
    JmSram* save = func_002a9d68_2abe28();
    T2abe28* t = func_00294000_2abe28(1);
    E2abe28* e = t->e;
    for (; i < t->n; i++) {
        s32 k = e[i].k;
        if (prev != k) {
            prev = k;
            j = 0;
        }
        if (k < 15) {
            if (func_00294268_2abe28(&e[i])) {
                u32 m = 1 << (j & 31);
                u32* sb = &save->bits_ac[e[i].k];
                if (!(sb[(u32)j >> 5] & m)) {
                    u32* gb = &D_0035f610_2abe28->bits_ac[e[i].k];

                    u32* q = &gb[(u32)j >> 5];
                    *q |= m;
                }
            }
            j++;
        }
    }
}
}  // namespace n002abe28

// 002abf40 (was src/anon/batch_wcx2.cpp)
namespace n002abf40 {
// --------------------
struct E2abf40 { s8 key; u8 pad[11]; };
struct T2abf40 { u8 pad[8]; s32 n; u8 pad2[4]; E2abf40 e[1]; };
T2abf40* func_00294000_2abf40(s32) asm("func_00294000");
// Jiminy's Journal: same as the album version for the story table; returns the index of
// row `nth` inside world `key`'s run, or -1.
s32 Tz__JmNewInfo__GetStoryWorldIdx(s32 key, s32 nth) asm("Tz__JmNewInfo__GetStoryWorldIdx");
s32 Tz__JmNewInfo__GetStoryWorldIdx(s32 key, s32 nth)
{
    bool found = false;
    T2abf40* t = func_00294000_2abf40(1);
    s32 r = -1;
    s32 i = 0;
    E2abf40* e = t->e;
    for (; i < t->n; i++, e++) {
        if (key != e->key) {
            r = -1;
            if (found) break;
        } else {
            if (!found) {
                found = true;
                r = 0;
            }
            if (i == nth) break;
            r++;
        }
    }
    if (i >= t->n) r = -1;
    return r;
}
}  // namespace n002abf40

// 002abff0 (was src/anon/batch_w257.cpp)
namespace n002abff0 {
extern JmSram* jm_new_info_flags asm("jm_new_info_flags");
u8* func_00294000(s32) asm("func_00294000");
s32 Tz__JmNewInfo__GetStoryWorldIdx(s32, s32) asm("Tz__JmNewInfo__GetStoryWorldIdx");
static inline s32 tst_002abff0(s32 a0, s32 b) {
    u32* p = &jm_new_info_flags->bits_ac[a0]; return (p[(u32)b >> 5] & (1 << (b & 31))) != 0;
}
// Returns whether a story entry of Journal world `a0` is new. With a negative index it
// checks every story entry of the world and returns at the first new one.
s32 Tz__JmNewInfo__isStoryNew(s32 a0, s32 storyWorldIdx) asm("Tz__JmNewInfo__isStoryNew");
s32 Tz__JmNewInfo__isStoryNew(s32 a0, s32 storyWorldIdx) {
    s32 res = 0;
    JmDataHdr* v = (JmDataHdr*)func_00294000(1);
    if (storyWorldIdx < 0) {
        for (s32 i = 0; i < v->count; i++) {
            s32 b = Tz__JmNewInfo__GetStoryWorldIdx(a0, i);
            if (b >= 0) {
                res = tst_002abff0(a0, b);
                if (res) break;
            }
        }
    } else {
        res = tst_002abff0(a0, storyWorldIdx = Tz__JmNewInfo__GetStoryWorldIdx(a0, storyWorldIdx));
    }
    return res;
}
}  // namespace n002abff0

// 002ac110 (was src/anon/batch_w8028.cpp)
namespace n002ac110 {
s32 Jm_GetSram_w8028(void) asm("_ZN2Tz9JmNewInfo7GetSramEv");
s32 Jm_GetData_w8028(s32) asm("_ZN2Tz6JmInfo7GetDataEi");
u32 Tz__JmNewInfo__GetStoryWorldIdx(s32, s32) asm("Tz__JmNewInfo__GetStoryWorldIdx");
extern s32 jm_new_info_flags asm("jm_new_info_flags");
// Returns nonzero if story entry `id` of world group `a` is unlocked in the Journal
// story history (bits in the save data).
s32 Tz__JmNewInfo__isStoryHist(s32 a, s32 id) asm("Tz__JmNewInfo__isStoryHist");
s32 Tz__JmNewInfo__isStoryHist(s32 a, s32 id) {
    s32 base = Jm_GetSram_w8028();
    s32 r = 1;
    JmDataHdr* t = (JmDataHdr*)Jm_GetData_w8028(1);
    if (id < 0) {
        s32 i;
        for (i = 0; i < t->count; i++) {
            s32 bit = Tz__JmNewInfo__GetStoryWorldIdx(a, i);
            if (bit >= 0) {
                s32 q = jm_new_info_flags + a * 4;
                q += ((u32)bit >> 5) * 4;
                u32 m = 1 << (bit & 0x1f);
                if (((JmSram*)q)->bits_ac[0] & m) {
                    s32 q2 = base + a * 4;
                    q2 += ((u32)bit >> 5) * 4;
                    r = (((JmSram*)q2)->bits_ac[0] & m) != 0;
                    if (!r) return r;
                }
            }
        }
    } else {
        id = Tz__JmNewInfo__GetStoryWorldIdx(a, id);
        u32 m = 1 << (id & 0x1f);
        s32 q = jm_new_info_flags + a * 4;
        q += ((u32)id >> 5) * 4;
        s32 k = 0;
        if (((JmSram*)q)->bits_ac[0] & m) {
            s32 q2 = base + a * 4;
            q2 += ((u32)id >> 5) * 4;
            k = (((JmSram*)q2)->bits_ac[0] & m) != 0;
        }
        r = k;
    }
    return r;
}
}  // namespace n002ac110

// 002ac268 (was src/anon/batch_w56.cpp)
namespace n002ac268 {
// 002ac268: set bit k in a per-index bit array (only if not already set)
JmSram* func_002a9d68(s32, u32) asm("func_002a9d68");
u32 Tz__JmNewInfo__GetStoryWorldIdx(s32, u32) asm("Tz__JmNewInfo__GetStoryWorldIdx");
// Journal: sets the "new" story flag bit for a world entry if it is not already set.
void Tz__JmNewInfo__SetStoryFlg(s32 a, u32 b) asm("Tz__JmNewInfo__SetStoryFlg");
void Tz__JmNewInfo__SetStoryFlg(s32 a, u32 b)
{
    JmSram* p = func_002a9d68(a, b);
    u32 k = Tz__JmNewInfo__GetStoryWorldIdx(a, b);
    u32* w = &p->bits_ac[a];

    u32 m = 1 << (k & 31);
    u32 v = w[k >> 5];
    if (!(v & m)) w[k >> 5] = v | m;
}
}  // namespace n002ac268

// 002ac2e8 (was src/anon/batch_w1599.cpp)
namespace n002ac2e8 {
struct Ent { u8 a; u8 b; u8 pad[6]; u16 id; };
struct Bits {
    u32 w[2];
    s32 Test(u32 b) { return w[b >> 5] & (1 << (b & 31)); }
    void Set(u32 b) { u32* p = &w[b >> 5]; *p |= 1 << (b & 31); }
};
struct Flags { u8 pad[0x144]; Bits x[10]; Bits y[10]; };
extern Flags* jm_new_info_flags asm("jm_new_info_flags");
Flags* func_002a9d68(void) asm("func_002a9d68");
Ent* YS__JIGSAW__Each(Ent*) asm("YS__JIGSAW__Each");
s32 YS__JIGSAW__is_get(Ent*) asm("YS__JIGSAW__is_get");
s32 func_00181500(u16) asm("func_00181500");
// Marks newly collected puzzle pieces in the Journal "new" flags (both the piece itself
// and its completed picture).
void Tz__JmNewInfo__CheckPuzzle(void) asm("Tz__JmNewInfo__CheckPuzzle");
void Tz__JmNewInfo__CheckPuzzle(void) {
    Ent* e = 0;
    Flags* f = func_002a9d68();
    while ((e = YS__JIGSAW__Each(e)) != 0) {
        if (YS__JIGSAW__is_get(e)) {
            if (!f->x[e->a].Test(e->b)) jm_new_info_flags->x[e->a].Set(e->b);
        }
        if (func_00181500(e->id)) {
            if (!f->y[e->a].Test(e->b)) jm_new_info_flags->y[e->a].Set(e->b);
        }
    }
}
}  // namespace n002ac2e8

// 002ac420 (was src/anon/batch_w99.cpp)
namespace n002ac420 {
struct Ent2ac4 { s8 id; u8 kind; u8 pad[14]; };
struct Tbl2ac4 { u32 pad[2]; s32 count; u32 pad2; Ent2ac4 e[1]; };
Tbl2ac4* func_00294000_2ac420(s32) asm("func_00294000");
s32 func_002b3ac8(s8) asm("func_002b3ac8");
extern JmSram* jm_new_info_flags asm("jm_new_info_flags");
// Returns 1 if any flag bit is set for the matching entries of table 9.
s32 Tz__JmNewInfo__isPuzzlePieceNew(s32 id) asm("Tz__JmNewInfo__isPuzzlePieceNew");
// Returns 1 if any flag bit is set for the matching entries of table 9.
s32 Tz__JmNewInfo__isPuzzlePieceNew(s32 id)
{
    Tbl2ac4* t = func_00294000_2ac420(9);
    s32 found = 0;
    s32 i, j, n;
    Ent2ac4* e = t->e;
    for (i = 0; i < t->count; i++, e++) {
        if (id >= 0 && e->id != id) continue;
        n = func_002b3ac8((s8)(e->kind & 0xf));
        for (j = 0; j < n; j++) {
            u32* bits = jm_new_info_flags->bits_144[e->id];
            if (bits[(u32)j >> 5] & (1 << (j & 31))) { found = 1; break; }
        }
        if (id >= 0 && e->id == id) break;
    }
    return found;
}
}  // namespace n002ac420

// 002ac538 (was src/anon/batch_w92.cpp)
namespace n002ac538 {
struct E2ac { s8 id; u8 lo : 4; u8 hi : 4; u8 pad[14]; };
struct L2ac { u32 f0, f4; s32 count; u32 f12; E2ac e[1]; };
JmSram* func_002a9d68(void) asm("func_002a9d68");
L2ac* func_00294000(s32) asm("func_00294000");
s32 func_002b3ac8(s8) asm("func_002b3ac8");
extern JmSram* jm_new_info_flags asm("jm_new_info_flags");
// Jiminy's Journal: returns 1 if every flagged puzzle piece of puzzle `kind` (all
// puzzles if negative) has been seen; 0 if one is missing.
s32 Tz__JmNewInfo__isPuzzlePieceHist(s32 kind) asm("Tz__JmNewInfo__isPuzzlePieceHist");
s32 Tz__JmNewInfo__isPuzzlePieceHist(s32 kind) {
    s32 res = 1;
    JmSram* m = func_002a9d68();
    L2ac* l = func_00294000(9);
    E2ac* e = l->e;
    for (s32 i = 0; i < l->count; i++, e++) {
        if (kind >= 0 && e->id != kind) continue;
        s32 n = func_002b3ac8(e->lo);
        for (s32 j = 0; j < n; j++) {
            u32* a = jm_new_info_flags->bits_144[e->id];
            u32* b = m->bits_144[e->id];
            u32 bit = 1 << (j & 31);
            if (a[(u32)j >> 5] & bit) {
                res = (b[(u32)j >> 5] & bit) != 0;
                if (!res) break;
            }
        }
        if (kind >= 0 && e->id == kind) return res;
    }
    return res;
}
}  // namespace n002ac538

// 002ac678 (was src/anon/batch_w2441_nsa.cpp)
namespace n002ac678 {
u8* func_002a9d68() asm("func_002a9d68");
struct W2441Ent { s8 slot; u8 f1; u8 pad[14]; };
struct W2441Hdr { u8 h[16]; W2441Ent e[1]; };
struct W2441Bits { u32 w[2]; };
struct W2441Rec { u8 pad[324]; W2441Bits b[1]; };
W2441Hdr* func_00294000(s32) asm("func_00294000");
s32 func_002b3ac8(s8) asm("func_002b3ac8");
extern W2441Rec* jm_new_info_flags asm("jm_new_info_flags");
// For puzzle entry idx, copies every piece bit set in jm_new_info_flags into the record returned
// by func_002a9d68.
void Tz__JmNewInfo__SetPuzzlePieceFlg(s32 idx) asm("Tz__JmNewInfo__SetPuzzlePieceFlg");
void Tz__JmNewInfo__SetPuzzlePieceFlg(s32 idx) {
    W2441Rec* base = (W2441Rec*)func_002a9d68();
    W2441Ent* e = func_00294000(9)->e;
    e += idx;
    s32 n = func_002b3ac8(e->f1 & 0xf);
    for (s32 i = 0; i < n; i++) { u32* s = jm_new_info_flags->b[e->slot].w; u32 w = (u32)i >> 5; u32 m = 1 << (i & 31);
 if (s[w] & m) { u32* d = base->b[e->slot].w; if (!(d[w] & m)) d[w] |= m; } }
}
}  // namespace n002ac678

// 002ac748 (was src/anon/batch_wcx2.cpp)
namespace n002ac748 {
s32 Tz__JmNewInfo__isPuzzleInfoNew(s32) asm("Tz__JmNewInfo__isPuzzleInfoNew");
// --------------------
extern JmSram* D_0035f610_2ac748 asm("jm_new_info_flags");
u8* YS__JIGSAW__Each(u8*) asm("YS__JIGSAW__Each");
s32 Tz__Jiminy__AreaWorld2JmWorld(u8) asm("Tz__Jiminy__AreaWorld2JmWorld");
// Returns 1 if any puzzle info of Journal world `key` (any world when < 0) is flagged
// new.
s32 Tz__JmNewInfo__isPuzzleInfoNew(s32 key) asm("Tz__JmNewInfo__isPuzzleInfoNew");
s32 Tz__JmNewInfo__isPuzzleInfoNew(s32 key)
{
    u8* e = 0;
    s32 r = 0;
    for (;;) {
        e = YS__JIGSAW__Each(e);
        if (e == 0) break;
        if (key >= 0 && Tz__Jiminy__AreaWorld2JmWorld(e[4]) != key) continue;
        u8 b = e[1];
        u32* bits = D_0035f610_2ac748->bits_194[e[0]];
        if (bits[b >> 5] & (1 << (b & 31))) {
            r = 1;
            break;
        }
    }
    return r;
}
}  // namespace n002ac748

// 002ac800 (was src/anon/batch_w91.cpp)
namespace n002ac800 {
// --- 002ab540
static inline bool tbit91(u32* a, u32 i) { return (a[i >> 5] & (1 << (i & 31))) != 0; }
extern JmSram* jm_new_info_flags asm("jm_new_info_flags");
s32 Tz__Jiminy__AreaWorld2JmWorld(u8) asm("Tz__Jiminy__AreaWorld2JmWorld");
// --- 002ac800
JmSram* func_002a9d68(void) asm("func_002a9d68");
u8* YS__JIGSAW__Each(u8*) asm("YS__JIGSAW__Each");
// record_range_check_or_first
u32 Tz__JmNewInfo__isPuzzleInfoHist(s32 who) asm("Tz__JmNewInfo__isPuzzleInfoHist");
// record_range_check_or_first
u32 Tz__JmNewInfo__isPuzzleInfoHist(s32 who) {
    u8* p = 0;
    u32 r = 1;
    JmSram* x = func_002a9d68();
    for (;;) {
        p = YS__JIGSAW__Each(p);  // record_range_check_or_first
        if (!p) break;
        if (who >= 0 && Tz__Jiminy__AreaWorld2JmWorld(p[4]) != who) continue;
        if (!tbit91(jm_new_info_flags->bits_194[p[0]], p[1])) continue;
        r = tbit91(x->bits_194[p[0]], p[1]);
        if (!r) break;
    }
    return r;
}
}  // namespace n002ac800

// 002ac8e0 (was src/anon/batch_wcx2.cpp)
namespace n002ac8e0 {
// --------------------
extern JmSram* D_0035f610_2ac8e0 asm("jm_new_info_flags");
u8* func_001d9e30_2ac8e0(u8*) asm("YS__JIGSAW__Each");
s32 func_002764b0_2ac8e0(u8) asm("Tz__Jiminy__AreaWorld2JmWorld");
JmSram* func_002a9d68_2ac8e0() asm("func_002a9d68");
// Journal: marks as seen every puzzle info of Journal world `key` that is flagged new.
void Tz__JmNewInfo__SetPuzzleInfoFlg(s32 key) asm("Tz__JmNewInfo__SetPuzzleInfoFlg");
void Tz__JmNewInfo__SetPuzzleInfoFlg(s32 key)
{
    JmSram* save = func_002a9d68_2ac8e0();
    u8* e = 0;
    for (;;) {
        e = func_001d9e30_2ac8e0(e);
        if (e == 0) break;
        if (func_002764b0_2ac8e0(e[4]) != key) continue;
        u8 b = e[1];
        u32* gb = D_0035f610_2ac8e0->bits_194[e[0]];
        u32 m = 1 << (b & 31);
        if (gb[b >> 5] & m) {
            u32* d = save->bits_194[e[0]];

            if (!(d[b >> 5] & m)) d[b >> 5] |= m;
        }
    }
}
}  // namespace n002ac8e0

// 002ac9b0 (was src/anon/batch_wcx2.cpp)
namespace n002ac9b0 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
s32 Tz__JmNewInfo__isWorldCharaNew(s32) asm("Tz__JmNewInfo__isWorldCharaNew");
s32 Tz__JmNewInfo__isAnsemNew(s32) asm("Tz__JmNewInfo__isAnsemNew");
// test_bit_global_b
s32 Tz__JmNewInfo__isBattleNew(s32) asm("Tz__JmNewInfo__isBattleNew");
// test_bit_global_a
s32 Tz__JmNewInfo__isWorldQuestNew(s32) asm("Tz__JmNewInfo__isWorldQuestNew");
s32 Tz__JmNewInfo__isWorldMiniGameNew(s32) asm("Tz__JmNewInfo__isWorldMiniGameNew");
s32 Tz__JmNewInfo__isTreasureNew(s32) asm("Tz__JmNewInfo__isTreasureNew");
s32 Tz__JmNewInfo__isNaviNew(s32) asm("Tz__JmNewInfo__isNaviNew");
s32 Tz__JmNewInfo__isSynthesisNew(s32) asm("Tz__JmNewInfo__isSynthesisNew");
s32 Tz__JmNewInfo__isPuzzlePieceNew(s32) asm("Tz__JmNewInfo__isPuzzlePieceNew");
s32 Tz__JmNewInfo__isPuzzleInfoNew(s32) asm("Tz__JmNewInfo__isPuzzleInfoNew");
s32 Tz__JmNewInfo__isAlbumNew(s32, s32) asm("Tz__JmNewInfo__isAlbumNew");
s32 Tz__JmNewInfo__isStoryNew(s32, s32) asm("Tz__JmNewInfo__isStoryNew");
s32 Tz__JmDiagram__GetNewInfo(s32, s32) asm("Tz__JmDiagram__GetNewInfo");
// Tests whether world `a` has any new entry in Jiminy's Journal (characters, Ansem
// reports, battles, quests, minigames, treasures). Returns nonzero if so.
s32 Tz__JmNewInfo__isWorldNew(s32 a) asm("Tz__JmNewInfo__isWorldNew");
s32 Tz__JmNewInfo__isWorldNew(s32 a)
{
    if (a == 15) {
        if (Tz__JmNewInfo__isWorldCharaNew(-1)) return 1;
        if (Tz__JmNewInfo__isAnsemNew(-1)) return 1;
        if (Tz__JmNewInfo__isBattleNew(-1)) return 1;
        if (Tz__JmNewInfo__isWorldQuestNew(-1)) return 1;
        if (Tz__JmNewInfo__isWorldMiniGameNew(-1)) return 1;
        if (Tz__JmNewInfo__isTreasureNew(-1)) return 1;
        if (Tz__JmNewInfo__isNaviNew(-1)) return 1;
        if (Tz__JmNewInfo__isSynthesisNew(-1)) return 1;
        if (Tz__JmNewInfo__isPuzzlePieceNew(-1)) return 1;
        if (Tz__JmNewInfo__isPuzzleInfoNew(-1)) return 1;
    } else {
        if (Tz__JmNewInfo__isAlbumNew(a, -1)) return 1;
        if (Tz__JmNewInfo__isWorldQuestNew(a)) return 1;
        if (Tz__JmNewInfo__isWorldMiniGameNew(a)) return 1;
        if (Tz__JmNewInfo__isTreasureNew(a)) return 1;
        if (Tz__JmNewInfo__isNaviNew(a)) return 1;
        if (Tz__JmNewInfo__isStoryNew(a, -1)) return 1;
        if (Tz__JmDiagram__GetNewInfo(0, a)) return 1;
        if (Tz__JmDiagram__GetNewInfo(1, -1)) return 1;
        if (Tz__JmNewInfo__isPuzzleInfoNew(a)) return 1;
    }
    return 0;
}
}  // namespace n002ac9b0

// 002acb20 (was src/anon/batch_wcx2.cpp)
namespace n002acb20 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
s32 Tz__JmNewInfo__isCharaHist(s32) asm("Tz__JmNewInfo__isCharaHist");
s32 Tz__JmNewInfo__isAnsemHist(s32) asm("Tz__JmNewInfo__isAnsemHist");
s32 Tz__JmNewInfo__isBattleHist(s32) asm("Tz__JmNewInfo__isBattleHist");
s32 Tz__JmNewInfo__isWorldQuestHist(s32) asm("Tz__JmNewInfo__isWorldQuestHist");
s32 Tz__JmNewInfo__isWorldMiniGameHist(s32) asm("Tz__JmNewInfo__isWorldMiniGameHist");
s32 Tz__JmNewInfo__isTreasureHist(s32) asm("Tz__JmNewInfo__isTreasureHist");
s32 Tz__JmNewInfo__isNaviHist(s32) asm("Tz__JmNewInfo__isNaviHist");
s32 Tz__JmNewInfo__isSynthesisHist(s32) asm("Tz__JmNewInfo__isSynthesisHist");
s32 Tz__JmNewInfo__isPuzzlePieceHist(s32) asm("Tz__JmNewInfo__isPuzzlePieceHist");
s32 Tz__JmNewInfo__isPuzzleInfoHist(s32) asm("Tz__JmNewInfo__isPuzzleInfoHist");
s32 Tz__JmNewInfo__isAlbumHist(s32, s32) asm("Tz__JmNewInfo__isAlbumHist");
s32 Tz__JmNewInfo__isStoryHist(s32, s32) asm("Tz__JmNewInfo__isStoryHist");
s32 Tz__JmDiagram__GetNewInfo(s32, s32) asm("Tz__JmDiagram__GetNewInfo");
// Tests whether world `a` (15 = every world) has history in all of its Journal categories
// (characters, Ansem reports, battles, quests, minigames, treasures and more). Returns 0 as soon
// as one check fails, else 1.
s32 Tz__JmNewInfo__isWorldHist(s32 a) asm("Tz__JmNewInfo__isWorldHist");
s32 Tz__JmNewInfo__isWorldHist(s32 a)
{
    if (a == 15) {
        if (!Tz__JmNewInfo__isCharaHist(-1)) return 0;
        if (!Tz__JmNewInfo__isAnsemHist(-1)) return 0;
        if (!Tz__JmNewInfo__isBattleHist(-1)) return 0;
        if (!Tz__JmNewInfo__isWorldQuestHist(-1)) return 0;
        if (!Tz__JmNewInfo__isWorldMiniGameHist(-1)) return 0;
        if (!Tz__JmNewInfo__isTreasureHist(-1)) return 0;
        if (!Tz__JmNewInfo__isNaviHist(-1)) return 0;
        if (!Tz__JmNewInfo__isSynthesisHist(-1)) return 0;
        if (!Tz__JmNewInfo__isPuzzlePieceHist(-1)) return 0;
        if (!Tz__JmNewInfo__isPuzzleInfoHist(-1)) return 0;
    } else {
        if (!Tz__JmNewInfo__isAlbumHist(a, -1)) return 0;
        if (!Tz__JmNewInfo__isWorldQuestHist(a)) return 0;
        if (!Tz__JmNewInfo__isWorldMiniGameHist(a)) return 0;
        if (!Tz__JmNewInfo__isTreasureHist(a)) return 0;
        if (!Tz__JmNewInfo__isNaviHist(a)) return 0;
        if (!Tz__JmNewInfo__isStoryHist(a, -1)) return 0;
        if (Tz__JmDiagram__GetNewInfo(0, a) == 1) return 0;
        if (Tz__JmDiagram__GetNewInfo(1, -1) == 1) return 0;
        if (!Tz__JmNewInfo__isPuzzleInfoHist(a)) return 0;
    }
    return 1;
}
}  // namespace n002acb20

// 002acc98 (was src/anon/batch_w1586_g.cpp)
namespace n002acc98 {
void func_002a9d88(void) asm("func_002a9d88");
s32 Tz__JmNewInfo__isWorldCharaNew(s32) asm("Tz__JmNewInfo__isWorldCharaNew");
s32 Tz__JmNewInfo__isAnsemNew(s32) asm("Tz__JmNewInfo__isAnsemNew");
s32 Tz__JmNewInfo__isAlbumNew(s32, s32) asm("Tz__JmNewInfo__isAlbumNew");
s32 Tz__JmNewInfo__isBattleNew(s32) asm("Tz__JmNewInfo__isBattleNew");
s32 Tz__JmNewInfo__isWorldQuestNew(s32) asm("Tz__JmNewInfo__isWorldQuestNew");
s32 Tz__JmNewInfo__isWorldMiniGameNew(s32) asm("Tz__JmNewInfo__isWorldMiniGameNew");
s32 Tz__JmNewInfo__isTreasureNew(s32) asm("Tz__JmNewInfo__isTreasureNew");
s32 Tz__JmNewInfo__isNaviNew(s32) asm("Tz__JmNewInfo__isNaviNew");
s32 Tz__JmNewInfo__isSynthesisNew(s32) asm("Tz__JmNewInfo__isSynthesisNew");
s32 Tz__JmNewInfo__isStoryNew(s32, s32) asm("Tz__JmNewInfo__isStoryNew");
s32 Tz__JmNewInfo__isPuzzlePieceNew(s32) asm("Tz__JmNewInfo__isPuzzlePieceNew");
s32 Tz__JmNewInfo__isPuzzleInfoNew(s32) asm("Tz__JmNewInfo__isPuzzleInfoNew");
// Returns 1 if anything in Jiminy's Journal is new: characters, reports, battles,
// quests, mini-games, treasures, navigation, synthesis, puzzles, or album/story pages of
// the 15 worlds.
u8 Tz__JmNewInfo__isAnyNew(void) asm("Tz__JmNewInfo__isAnyNew");
u8 Tz__JmNewInfo__isAnyNew(void) {
    s32 i;
    func_002a9d88();
    if (Tz__JmNewInfo__isWorldCharaNew(-1)) return 1;
    if (Tz__JmNewInfo__isAnsemNew(-1)) return 1;
    if (Tz__JmNewInfo__isBattleNew(-1)) return 1;
    if (Tz__JmNewInfo__isWorldQuestNew(-1)) return 1;
    if (Tz__JmNewInfo__isWorldMiniGameNew(-1)) return 1;
    if (Tz__JmNewInfo__isTreasureNew(-1)) return 1;
    if (Tz__JmNewInfo__isNaviNew(-1)) return 1;
    if (Tz__JmNewInfo__isSynthesisNew(-1)) return 1;
    if (Tz__JmNewInfo__isPuzzlePieceNew(-1)) return 1;
    if (Tz__JmNewInfo__isPuzzleInfoNew(-1)) return 1;
    for (i = 0; i < 15; i++) {
        if (Tz__JmNewInfo__isAlbumNew(i, -1)) return 1;
        if (Tz__JmNewInfo__isStoryNew(i, -1)) return 1;
    }
    return 0;
}
}  // namespace n002acc98

// 002acda8 (was src/anon/batch_w96.cpp)
namespace n002acda8 {
u32 YS__CACHE_BUFF__FixAlloc(u32) asm("YS__CACHE_BUFF__FixAlloc");
s32 func_00103b38(void) asm("func_00103b38");
u32 func_00103570(void) asm("func_00103570");
u32 func_00106178(u32, u32) asm("func_00106178");
s32 func_00293fb0(void) asm("func_00293fb0");
void Tz__JmInfo__Init(u32) asm("Tz__JmInfo__Init");
void Tz__JmInfo__SetLeadData(void) asm("Tz__JmInfo__SetLeadData");
u8* func_001063c0(u32, u32) asm("func_001063c0");
void clear_fixed_blocks(u8*) asm("clear_fixed_blocks");
// clear_fixed_blocks
u8* func_001063f0(u32, u32) asm("func_001063f0");
extern u32 jm_complete_total asm("jm_complete_total");
extern u32 jm_complete_done asm("jm_complete_done");
extern u8 D_0035f614 asm("D_0035f614");
extern u32 D_0035f618 asm("D_0035f618");
extern u32 D_0035f61c asm("D_0035f61c");
extern u8* jm_complete_flags asm("jm_complete_flags");
extern u8* D_0035f624 asm("D_0035f624");
struct Pair_w96 { u32 a; u32 b; };
// Initializes the Journal completion data: allocates its buffer from the cache and fills
// in the per-category info.
void Tz__JmComplete__Init(void) asm("Tz__JmComplete__Init");
void Tz__JmComplete__Init(void) {
    Pair_w96* q;
    s32 i;
    jm_complete_total = 0;
    jm_complete_done = 0;
    D_0035f614 = 0;
    D_0035f618 = 0;
    if (func_00103b38()) {
        D_0035f618 = func_00103570();
    } else {
        u32 v = YS__CACHE_BUFF__FixAlloc(0x10000);  // alloc_align128
        D_0035f61c = v;
        D_0035f618 = func_00106178(v, 0x10000);
        if (!func_00293fb0()) {
            Tz__JmInfo__Init(D_0035f618);
            Tz__JmInfo__SetLeadData();
            D_0035f614 = 1;
        }
    }
    {
        u8* p = func_001063c0(2408, D_0035f618);
        clear_fixed_blocks(p);  // clear_fixed_blocks
        jm_complete_flags = p;
    }
    q = (Pair_w96*)func_001063f0(80, D_0035f618);
    {
        Pair_w96* e = q;
        for (i = 9; i != -1; i--) {
            e->a = 0;
            e->b = 0;
            e++;
        }
    }
    D_0035f624 = (u8*)q;
}
}  // namespace n002acda8

// 002aceb0 (was src/tozawa/jm_complete.cpp)
namespace Tz { // method 002aceb0
extern void* jm_complete_flags asm("jm_complete_flags");
extern void* D_0035f624 asm("D_0035f624");
extern void* D_0035f61c asm("D_0035f61c");
extern s8 D_0035f614 asm("D_0035f614");
extern u32 D_0035f618 asm("D_0035f618");
void func_00106420(void*) asm("func_00106420");
void func_00106450(void*) asm("func_00106450");
void func_00293eb0() asm("func_00293eb0");
void func_00170c00(void*) asm("func_00170c00");
// Exits the Journal completion screen: frees its data.
void JmComplete::Exit() {
    void* t7 = jm_complete_flags;
    if (t7 != 0) {
        func_00106420(t7);
        jm_complete_flags = 0;
    }

    t7 = D_0035f624;
    if (t7 != 0) {
        func_00106450(t7);
        D_0035f624 = 0;
    }

    if (D_0035f614 != 0) {
        func_00293eb0();
    }

    t7 = D_0035f61c;
    if (t7 != 0) {
        func_00170c00(t7);
        D_0035f61c = 0;
    }

    D_0035f614 = 0;
    D_0035f618 = 0;
}
}  // Tz

// 002acf48 (was src/anon/batch_w78.cpp)
namespace n002acf48 {
extern s32 jm_complete_done asm("jm_complete_done");
extern s32 jm_complete_total asm("jm_complete_total");
void Tz__JmComplete__CheckChara(void) asm("Tz__JmComplete__CheckChara");
void Tz__JmComplete__CheckAnsem(void) asm("Tz__JmComplete__CheckAnsem");
void Tz__JmComplete__CheckAlbum(void) asm("Tz__JmComplete__CheckAlbum");
void Tz__JmComplete__CheckBattle(void) asm("Tz__JmComplete__CheckBattle");
void Tz__JmComplete__CheckQuest(void) asm("Tz__JmComplete__CheckQuest");
void Tz__JmComplete__CheckMiniGame(void) asm("Tz__JmComplete__CheckMiniGame");
void Tz__JmComplete__CheckTreasure(void) asm("Tz__JmComplete__CheckTreasure");
void Tz__JmComplete__CheckNavi(void) asm("Tz__JmComplete__CheckNavi");
void Tz__JmComplete__CheckSynthesis(void) asm("Tz__JmComplete__CheckSynthesis");
void Tz__JmComplete__CheckPuzzle(void) asm("Tz__JmComplete__CheckPuzzle");
void Tz__JmComplete__CheckStory(void) asm("Tz__JmComplete__CheckStory");
s32 Tz__JmComplete__isStoryComp(s32) asm("Tz__JmComplete__isStoryComp");
// Works out the Journal completion: resets the counts, then counts done/total entries in
// every category plus the 15 story pages.
void Tz__JmComplete__CheckAll(void) asm("Tz__JmComplete__CheckAll");
void Tz__JmComplete__CheckAll(void) {
    jm_complete_done = 0;
    jm_complete_total = 0;
    Tz__JmComplete__CheckChara();
    Tz__JmComplete__CheckAnsem();
    Tz__JmComplete__CheckAlbum();
    Tz__JmComplete__CheckBattle();
    Tz__JmComplete__CheckQuest();
    Tz__JmComplete__CheckMiniGame();
    Tz__JmComplete__CheckTreasure();
    Tz__JmComplete__CheckNavi();
    Tz__JmComplete__CheckSynthesis();
    Tz__JmComplete__CheckPuzzle();
    Tz__JmComplete__CheckStory();
    jm_complete_total += 15;
    for (s32 i = 0; i < 15; i++) {
        if (Tz__JmComplete__isStoryComp(i)) jm_complete_done++;
    }
}
}  // namespace n002acf48

// 002ad018 (was src/anon/batch_w84.cpp)
namespace n002ad018 {
extern u32 jm_complete_flags asm("jm_complete_flags");
extern u32 jm_complete_done asm("jm_complete_done");
extern u32 jm_complete_total asm("jm_complete_total");
void Tz__JmComplete__Init(void) asm("Tz__JmComplete__Init");
void Tz__JmComplete__CheckAll(void) asm("Tz__JmComplete__CheckAll");
void Tz__JmComplete__CheckDiagram(u32*, u32*) asm("Tz__JmComplete__CheckDiagram");
void func_002aceb0(void) asm("func_002aceb0");
// 002e9b58: moved to src/anon/unit_002e9a00.cpp

// Accumulates two counters and returns their ratio as a percentage.
s32 jmcomplete_get_percent(u32, u32, u32, u32) asm("_Z22jmcomplete_get_percentjjjj");
// 002e9b58: moved to src/anon/unit_002e9a00.cpp

// Accumulates two counters and returns their ratio as a percentage.
s32 jmcomplete_get_percent(u32, u32, u32, u32) {
    if (jm_complete_flags == 0) Tz__JmComplete__Init();
    Tz__JmComplete__CheckAll();
    u32 a, b;
    b = 0;
    a = 0;
    Tz__JmComplete__CheckDiagram(&a, &b);
    jm_complete_done += a;
    jm_complete_total += b;
    func_002aceb0();
    return (s32)((f32)jm_complete_done / (f32)jm_complete_total * 100.0f);
}
}  // namespace n002ad018

// 002ad110 (was src/anon/batch_w67.cpp)
namespace n002ad110 {
// Global accessed through a union with a byte member: not assumed distinct
// from struct fields.
union GWord { s32 v; u8 c; };
struct BitInfo { u32 a, b; s32 n; };
void jm_diagram_get_enabled_bits(u32*) asm("jm_diagram_get_enabled_bits");
BitInfo* func_00294000(s32) asm("func_00294000");
extern u32* jm_complete_flags asm("jm_complete_flags");
extern GWord jm_complete_total asm("jm_complete_total");
extern GWord jm_complete_done asm("jm_complete_done");
// 002ad110: count set bits
void Tz__JmComplete__CheckChara(void) asm("Tz__JmComplete__CheckChara");
// 002ad110: count set bits
void Tz__JmComplete__CheckChara(void)
{
    jm_diagram_get_enabled_bits(jm_complete_flags);
    BitInfo* v = func_00294000(3);
    jm_complete_total.v += v->n;
    for (s32 i = 0; i < v->n; i++) {
        if (jm_complete_flags[(u32)i >> 5] & (1 << (i & 31))) jm_complete_done.v++;
    }
}
}  // namespace n002ad110

// 002ad1b0 (was src/anon/batch_w68.cpp)
namespace n002ad1b0 {
/* ---- 002ad1b0 ---- */
u8* func_00294000(s32) asm("func_00294000");
extern u32* jm_complete_flags asm("jm_complete_flags");
// Returns 1 if every Journal character (of world `id`, or all) has been met, otherwise
// 0.
s32 Tz__JmComplete__isCharaComp(s32 id) asm("Tz__JmComplete__isCharaComp");
s32 Tz__JmComplete__isCharaComp(s32 id) {
    s32 ok = 1;
    u8* t = func_00294000(3);
    s32 n = ((JmDataHdr*)t)->count;
    s32 i;
    u8* e = t + 16;
    for (i = 0; i < n; i++, e += 36) {
        if (id < 0 || *(s8*)e == id) {
            u16 f = ((JmInfoEnt*)e)->flag;
            if (!(jm_complete_flags[f >> 5] & (1 << (f & 31)))) { ok = 0; break; }
        }
    }
    return ok;
}
}  // namespace n002ad1b0

// 002ad258 (was src/anon/batch_wcx2.cpp)
namespace n002ad258 {
// --------------------
struct E2ad258 { u8 d[8]; };
struct T2ad258 { u8 pad[8]; s32 n; u8 pad2[4]; E2ad258 e[1]; };
T2ad258* func_00294000_2ad258(s32) asm("func_00294000");
s32 func_002943e8_2ad258(E2ad258*) asm("func_002943e8");
extern JmSram* jm_complete_flags asm("jm_complete_flags");
union C2ad258 { s32 i; u32 u; };
extern C2ad258 jm_complete_total asm("jm_complete_total");
extern s32 jm_complete_done asm("jm_complete_done");
// Journal completion for Ansem reports: adds the report count to the total, and for each
// report found sets its done bit and counts it.
void Tz__JmComplete__CheckAnsem() asm("Tz__JmComplete__CheckAnsem");
void Tz__JmComplete__CheckAnsem()
{
    s32 i = 0;
    T2ad258* t = func_00294000_2ad258(4);
    jm_complete_total.i += t->n;
    E2ad258* e = t->e;
    for (; i < t->n; i++) {
        if (func_002943e8_2ad258(&e[i])) {
            u32* gb = jm_complete_flags->bits_13c;
            u32 m = 1 << (i & 31);
            u32* q = &gb[(u32)i >> 5];
            *q |= m;
            jm_complete_done++;
        }
    }
}
}  // namespace n002ad258

// 002ad338 (was src/anon/batch_w52.cpp)
namespace n002ad338 {
extern JmSram* jm_complete_flags asm("jm_complete_flags");
// True when flags 0..12 are all set.
u32 Tz__JmComplete__isAnsemComp(void) asm("Tz__JmComplete__isAnsemComp");
// True when flags 0..12 are all set.
u32 Tz__JmComplete__isAnsemComp(void) {
    u32* bits = jm_complete_flags->bits_13c;
    s32 i;
    u32 r = 1;
    for (i = 0; i < 13; i++) {
        if (!(bits[(u32)i >> 5] & (1 << (i & 31)))) {
            r = 0;
            break;
        }
    }
    return r;
}
}  // namespace n002ad338

// 002ad390 (was src/anon/batch_wcx2.cpp)
namespace n002ad390 {
// --------------------
struct E2ad390 { s8 k; u8 pad[11]; };
struct T2ad390 { u8 pad[8]; s32 n; u8 pad2[4]; E2ad390 e[1]; };
T2ad390* func_00294000_2ad390(s32) asm("func_00294000");
s32 func_00294268_2ad390(E2ad390*) asm("func_00294348");
extern JmSram* D_0035f620_2ad390 asm("jm_complete_flags");
union C2ad390 { s32 i; u32 u; };
extern C2ad390 D_0035f628_2ad390 asm("jm_complete_total");
extern s32 D_0035f62c_2ad390 asm("jm_complete_done");
// Counts the completed album entries for the Journal completion screen.
void Tz__JmComplete__CheckAlbum() asm("Tz__JmComplete__CheckAlbum");
void Tz__JmComplete__CheckAlbum()
{
    s32 i = 0;
    s32 prev = -1;
    s32 j = 0;
    T2ad390* t = func_00294000_2ad390(2);
    D_0035f628_2ad390.i += t->n;
    E2ad390* e = t->e;
    for (; i < t->n; i++) {
        s32 k = e[i].k;
        if (prev != k) {
            prev = k;
            j = 0;
        }
        if (func_00294268_2ad390(&e[i])) {
            u32* gb = &D_0035f620_2ad390->bits_44[e[i].k];
            u32 m = 1 << (j & 31);
            u32* q = &gb[(u32)j >> 5];
            *q |= m;
            D_0035f62c_2ad390++;
        }
        j++;
    }
}
}  // namespace n002ad390

// 002ad4a8 (was src/anon/batch_w243.cpp)
namespace n002ad4a8 {
struct w243_L4 { u8 pad[8]; s32 n; };
w243_L4* func_00294000(s32) asm("func_00294000");
s32 Tz__JmNewInfo__GetAlbumWorldIdx(s32, s32) asm("Tz__JmNewInfo__GetAlbumWorldIdx");
extern JmSram* jm_complete_flags asm("jm_complete_flags");
// Returns 1 when every album entry of world `a` in the Journal has its completed bit
// set, else 0.
s32 Tz__JmComplete__isAlbumComp(s32 a) asm("Tz__JmComplete__isAlbumComp");
s32 Tz__JmComplete__isAlbumComp(s32 a) {
    s32 i; s32 ok = 1;
    w243_L4* l = func_00294000(2);
    for (i = 0; i < l->n; i++) {
        s32 r = Tz__JmNewInfo__GetAlbumWorldIdx(a, i);
        if (r >= 0) {
            u32* q = &jm_complete_flags->bits_44[a];
            if (!(q[(u32)r >> 5] & (1 << (r & 31)))) { ok = 0; break; }
        }
    }
    return ok;
}
}  // namespace n002ad4a8

// 002ad580 (was src/anon/batch_wcx2.cpp)
namespace n002ad580 {
// --------------------
struct E2ad580 { u8 d[8]; };
struct T2ad580 { u8 pad[8]; s32 n; u8 pad2[4]; E2ad580 e[1]; };
T2ad580* func_00294000_2ad580(s32) asm("func_00294000");
s32 func_002944d0_2ad580(E2ad580*) asm("func_002944d0");
extern JmSram* D_0035f620_2ad580 asm("jm_complete_flags");
union C2ad580 { s32 i; u32 u; };
extern C2ad580 D_0035f628_2ad580 asm("jm_complete_total");
extern s32 D_0035f62c_2ad580 asm("jm_complete_done");
// Journal completion for battle history: adds the entry count to the total, and for each
// entry already done sets its done bit and counts it.
void Tz__JmComplete__CheckBattle() asm("Tz__JmComplete__CheckBattle");
void Tz__JmComplete__CheckBattle()
{
    s32 i = 0;
    T2ad580* t = func_00294000_2ad580(6);
    D_0035f628_2ad580.i += t->n;
    E2ad580* e = t->e;
    for (; i < t->n; i++) {
        if (func_002944d0_2ad580(&e[i])) {
            u32* gb = D_0035f620_2ad580->bits_84;
            u32 m = 1 << (i & 31);
            u32* q = &gb[(u32)i >> 5];
            *q |= m;
            D_0035f62c_2ad580++;
        }
    }
}
}  // namespace n002ad580

// 002ad660 (was src/anon/batch_w61.cpp)
namespace n002ad660 {
u8* func_00294000(u32) asm("func_00294000");
extern JmSram* jm_complete_flags asm("jm_complete_flags");
// Returns 1 when every battle (enemy) entry of the Journal has its completed bit set,
// else 0.
s32 Tz__JmComplete__isBattleComp(void) asm("Tz__JmComplete__isBattleComp");
s32 Tz__JmComplete__isBattleComp(void) {
    s32 r = 1;
    JmDataHdr* v = (JmDataHdr*)func_00294000(6);
    for (s32 i = 0; i < v->count; i++) {
        u32* bits = jm_complete_flags->bits_84;
        if (!(*(u32*)(((u32)i >> 5) * 4 + (u32)bits) & (1 << (i & 31)))) {
            r = 0;
            break;
        }
    }
    return r;
}
}  // namespace n002ad660

// 002ad6e8 (was src/anon/batch_wcx2.cpp)
namespace n002ad6e8 {
// --------------------
struct E2ad6e8 { u8 d[16]; };
struct T2ad6e8 { u8 pad[8]; s32 n; u8 pad2[4]; E2ad6e8 e[1]; };
T2ad6e8* func_00294000_2ad6e8(s32) asm("func_00294000");
s32 func_002a99c8_2ad6e8(E2ad6e8*) asm("Tz__JmQuest__GetQuestStat");
extern JmSram* D_0035f620_2ad6e8 asm("jm_complete_flags");
union C2ad6e8 { s32 i; u32 u; };
extern C2ad6e8 D_0035f628_2ad6e8 asm("jm_complete_total");
extern s32 D_0035f62c_2ad6e8 asm("jm_complete_done");
// Journal completion for quests: adds the quest count to the total, and for each quest
// found complete sets its done bit and counts it.
void Tz__JmComplete__CheckQuest() asm("Tz__JmComplete__CheckQuest");
void Tz__JmComplete__CheckQuest()
{
    s32 i = 0;
    T2ad6e8* t = func_00294000_2ad6e8(8);
    D_0035f628_2ad6e8.i += t->n;
    E2ad6e8* e = t->e;
    for (; i < t->n; i++) {
        if (func_002a99c8_2ad6e8(&e[i]) == 2) {
            u32* gb = D_0035f620_2ad6e8->bits_94;
            u32 m = 1 << (i & 31);
            u32* q = &gb[(u32)i >> 5];
            *q |= m;
            D_0035f62c_2ad6e8++;
        }
    }
}
}  // namespace n002ad6e8

// 002ad7d0 (was src/anon/batch_wcx.cpp)
namespace n002ad7d0 {
u8* func_00294000(s32) asm("func_00294000");
extern JmSram* jm_complete_flags asm("jm_complete_flags");
// Returns 1 if quest `id` (or all quests when negative) is complete in the Journal, else
// 0.
s32 Tz__JmComplete__isQuestComp(s32 id) asm("Tz__JmComplete__isQuestComp");
s32 Tz__JmComplete__isQuestComp(s32 id)
{
    s32 r = 1;
    u8* t = func_00294000(8);
    s32 n = ((JmDataHdr*)t)->count;
    u16* e = (u16*)(t + 16);
    for (u32 i = 0; (s32)i < n; i++, e += 8) {
        if (id >= 0 && *e != id) continue;
        u32* bits = jm_complete_flags->bits_94;
        if (!(bits[i >> 5] & (1 << (i & 31)))) { r = 0; break; }
    }
    return r;
}
}  // namespace n002ad7d0

// 002ad878 (was src/anon/batch_w80.cpp)
namespace n002ad878 {
// ---- unit 17 (good2ad.cpp)
struct U17_GotEnt { u8 pad[6]; u16 id; };
struct U17_GotList { u8 pad[8]; s32 n; u8 pad2[4]; U17_GotEnt e[1]; };
typedef JmSram U17_GotBits;
extern union { s32 v; u32* p; } U17_D_0035f628_u asm("jm_complete_total");
#define U17_D_0035f628 U17_D_0035f628_u.v
extern union { U17_GotBits* p; s32 v; } U17_D_0035f620_u asm("jm_complete_flags");
#define U17_D_0035f620 U17_D_0035f620_u.p
extern s32 jm_complete_done asm("jm_complete_done");
U17_GotList* func_00294000(u32) asm("func_00294000");
s32 Tz__JmMiniGame__isPlay(u32) asm("Tz__JmMiniGame__isPlay");
// Marks each played minigame as complete for the Journal completion count.
void Tz__JmComplete__CheckMiniGame(void) asm("Tz__JmComplete__CheckMiniGame");
void Tz__JmComplete__CheckMiniGame(void) {
    s32 i;
    U17_GotList* l = func_00294000(7);
    U17_D_0035f628 += l->n;
    for (i = 0; i < l->n; i++) {
        if (Tz__JmMiniGame__isPlay(l->e[i].id)) {
            u32* b = U17_D_0035f620->bits_88;
            u32* w = &b[(u32)i >> 5];
            *w |= 1 << (i & 31);
            jm_complete_done++;
        }
    }
}
}  // namespace n002ad878

// 002ad950 (was src/anon/batch_wcx.cpp)
namespace n002ad950 {
u8* func_00294000(s32) asm("func_00294000");
extern JmSram* jm_complete_flags asm("jm_complete_flags");
// Returns 1 if minigame `id` (or all minigames when negative) is complete in the
// Journal, else 0.
s32 Tz__JmComplete__isMiniGameComp(s32 id) asm("Tz__JmComplete__isMiniGameComp");
s32 Tz__JmComplete__isMiniGameComp(s32 id)
{
    s32 r = 1;
    u8* t = func_00294000(7);
    s32 n = ((JmDataHdr*)t)->count;
    u16* e = (u16*)(t + 16);
    for (u32 i = 0; (s32)i < n; i++, e += 4) {
        if (id >= 0 && *e != id) continue;
        u32* bits = jm_complete_flags->bits_88;
        if (!(bits[i >> 5] & (1 << (i & 31)))) { r = 0; break; }
    }
    return r;
}
}  // namespace n002ad950

// 002ad9f8 (was src/anon/batch_w85.cpp)
namespace n002ad9f8 {
// 0x001a24a0: definition moved into src/anon/unit_0019fb70.cpp

s32 func_00181500(u32) asm("func_00181500");
struct Ev2ad { u8 p0[4]; u8 done; u8 p5[3]; u16 id; };
Ev2ad* YS__TREASURE__TABLE__Each(Ev2ad*) asm("YS__TREASURE__TABLE__Each");
s32 func_002a4390(Ev2ad*) asm("func_002a4390");
extern s32 jm_complete_total asm("jm_complete_total");
extern s32 jm_complete_done asm("jm_complete_done");
extern JmSram* jm_complete_flags asm("jm_complete_flags");
// counts unlocked entries and marks the ones that pass in the bitmask
void Tz__JmComplete__CheckTreasure(void) asm("Tz__JmComplete__CheckTreasure");
// counts unlocked entries and marks the ones that pass in the bitmask
void Tz__JmComplete__CheckTreasure(void) {
    Ev2ad* p = 0;
    u32 idx = 0;
    for (;;) {
        p = YS__TREASURE__TABLE__Each(p);
        if (!p) break;
        if (!p->done && p->id && p->id != 2048 && func_00181500(p->id)) {
            jm_complete_total++;
            if (func_002a4390(p)) {
                { u32 o = (idx >> 5) * 4; u32 m = 1 << (idx & 31); u8* b = (u8*)jm_complete_flags->bits_ec; *(u32*)(b + o) |= m; }
                jm_complete_done++;
            }
        }
        idx++;
    }
}
}  // namespace n002ad9f8

// 002adaf0 (was src/anon/batch_w76.cpp)
namespace n002adaf0 {
static inline bool TestBit(u32* bits, u32 i) { return (bits[i >> 5] & (1 << (i & 31))) != 0; }
extern JmSram* jm_complete_flags asm("jm_complete_flags");
u8* YS__TREASURE__TABLE__Each(u8*) asm("YS__TREASURE__TABLE__Each");
s32 Tz__Jiminy__AreaWorld2JmWorld(u8) asm("Tz__Jiminy__AreaWorld2JmWorld");
// Jiminy's Journal completion: returns true if every progress-flag treasure of world
// `who` (all worlds if negative) has its complete bit set.
bool Tz__JmComplete__isTreasureComp(s32 who) asm("Tz__JmComplete__isTreasureComp");
bool Tz__JmComplete__isTreasureComp(s32 who)
{
    u8* e = 0;
    u32 idx = 0;
    bool r = true;
    for (;;) {
        e = YS__TREASURE__TABLE__Each(e);
        if (!e) break;
        if (e[4] == 0) {
            u16 k = ((TreasureEnt*)e)->progress_flag;
            if (k != 0 && k != 2048) {
                if (who < 0 || Tz__Jiminy__AreaWorld2JmWorld(e[5]) == who) {
                    if (!TestBit(jm_complete_flags->bits_ec, idx)) { r = false; break; }
                }
            }
        }
        idx++;
    }
    return r;
}
}  // namespace n002adaf0

// 002adbd0 (was src/anon/batch_w80.cpp)
namespace n002adbd0 {
// ---- unit 18 (good2adb.cpp)
typedef JmSram U18_GotBits;
extern union { s32 v; u32* p; } U18_D_0035f628_u asm("jm_complete_total");
#define U18_D_0035f628 U18_D_0035f628_u.v
extern union { U18_GotBits* p; s32 v; } U18_D_0035f620_u asm("jm_complete_flags");
#define U18_D_0035f620 U18_D_0035f620_u.p
extern s32 jm_complete_done asm("jm_complete_done");
struct U18_Evt { u8 pad[2]; u16 id; };
struct U18_EvtInfo { u8 pad[2]; u8 type; };
U18_Evt* YS__TREASURE__TABLE__Each(U18_Evt*) asm("YS__TREASURE__TABLE__Each");
U18_EvtInfo* YS__ITEM_TABLE__Get(u32) asm("YS__ITEM_TABLE__Get");
// table24_find_by_id
s32 func_002a43b0(U18_Evt*) asm("func_002a43b0");
// Journal completion: counts the map (navigation, item type 22) treasures and marks the
// ones the player has found.
void Tz__JmComplete__CheckNavi(void) asm("Tz__JmComplete__CheckNavi");
void Tz__JmComplete__CheckNavi(void) {
    U18_Evt* e = 0;
    s32 n = 0;
    for (;;) {
        e = YS__TREASURE__TABLE__Each(e);
        if (!e) break;
        if (YS__ITEM_TABLE__Get(e->id)->type != 22) continue;
        U18_D_0035f628++;
        if (func_002a43b0(e)) {
            u32* b = U18_D_0035f620->bits_12c;
            u32* w = &b[(u32)n >> 5];
            *w |= 1 << (n & 31);
            jm_complete_done++;
        }
        n++;
    }
}
}  // namespace n002adbd0

// 002adcb0 (was src/anon/batch_w81.cpp)
namespace n002adcb0 {
// --- 002adcb0: 1 unless an entry of type 22 (matching id, if id >= 0) has its flag bit clear
extern JmSram* jm_complete_flags asm("jm_complete_flags");
u8* YS__TREASURE__TABLE__Each(u8*) asm("YS__TREASURE__TABLE__Each");
u8* YS__ITEM_TABLE__Get(u16) asm("YS__ITEM_TABLE__Get");
// table24_find_by_id
s32 Tz__Jiminy__AreaWorld2JmWorld(u8) asm("Tz__Jiminy__AreaWorld2JmWorld");
// Returns 1 if every navigation map treasure (of Journal world `id`, or all when
// negative) has been found, otherwise 0.
s32 Tz__JmComplete__isNaviComp(s32 id) asm("Tz__JmComplete__isNaviComp");
s32 Tz__JmComplete__isNaviComp(s32 id) {
    u8* e = 0;
    u32 i = 0;
    s32 r = 1;
    for (;;) {
        e = YS__TREASURE__TABLE__Each(e);
        if (!e) break;
        if (YS__ITEM_TABLE__Get(((TreasureEnt*)e)->item)[2] != 22) continue;
        if (id >= 0 && Tz__Jiminy__AreaWorld2JmWorld(e[5]) != id) { i++; continue; }
        u32* f = jm_complete_flags->bits_12c;
        if (!(f[i >> 5] & (1 << (i & 31)))) { r = 0; break; }
        i++;
    }
    return r;
}
}  // namespace n002adcb0

// 002add90 (was src/anon/batch_w292.cpp)
namespace n002add90 {
// 0x0015c500: definition moved into src/anon/unit_0015bab8.cpp


extern s32 jm_complete_total asm("jm_complete_total");
extern JmSram* jm_complete_flags asm("jm_complete_flags");
extern s32 jm_complete_done asm("jm_complete_done");
u8* func_001058e8(void) asm("func_001058e8");
s32 Tz__JmSynthe__isEnableRecipe(void) asm("Tz__JmSynthe__isEnableRecipe");
s32 Tz__JmSynthe__isEnableMaterial(void) asm("Tz__JmSynthe__isEnableMaterial");
static inline s32 tb2ad(u32* base, u32 n) { return base[n >> 5] & (1 << (n & 31)); }
static inline void sb2ad(u32* base, u32 n) { u32 m = 1 << (n & 31); u32* p = base + (n >> 5); *p |= m; }
static inline s32 cnt2ad(u8* s, s32 off, s32 n)
{
    s32 c = 0;
    s32 j;
    for (j = 0; j < n; j++) if (tb2ad((u32*)(s + off), j)) c++;
    return c;
}
// Jiminy's Journal completion for synthesis: adds 4 to the total and counts each
// finished item (moogle shop level, recipes, materials and related counts) when that
// part is enabled, setting its complete bit.
void Tz__JmComplete__CheckSynthesis(void) asm("Tz__JmComplete__CheckSynthesis");
void Tz__JmComplete__CheckSynthesis(void)
{
    u8* s;
    s32 a, b, i, ok;
    s = func_001058e8() + 18932;
    a = Tz__JmSynthe__isEnableRecipe();
    b = Tz__JmSynthe__isEnableMaterial();
    jm_complete_total += 4;
    for (i = 0; i < 4; i++) {
        ok = (i == 0 || i == 3) ? a : b;
        if (!ok) continue;
        switch (i) {
        case 0: ok = s[576] + 1 >= 9; break;
        case 1: ok = cnt2ad(s, 0, 60) >= 60; break;
        case 2: ok = cnt2ad(s, 8, 54) >= 54; break;
        case 3: ok = cnt2ad(s, 28, 80) >= 59; break;
        }
        if (ok) {
            sb2ad(jm_complete_flags->bits_140, i);
            jm_complete_done++;
        }
    }
}
}  // namespace n002add90

// 002adf60 (was src/anon/batch_w47.cpp)
namespace n002adf60 {
// 1 if bit a (or every bit 0..3 when a < 0) is set in the mask at +320.
extern JmSram* jm_complete_flags asm("jm_complete_flags");
// Journal completion: returns 1 if all four synthesis flags are set (or just flag `a`
// when `a` is 0-3), else 0.
s32 Tz__JmComplete__isSynthesisComp(s32 a) asm("Tz__JmComplete__isSynthesisComp");
s32 Tz__JmComplete__isSynthesisComp(s32 a) {
    s32 r = 1;
    u32* bits = jm_complete_flags->bits_140;
    for (s32 i = 0; i < 4; i++) {
        if (a < 0 || a == i) {
            if (!(bits[(u32)i >> 5] & (1 << (i & 31)))) { r = 0; break; }
        }
    }
    return r;
}
}  // namespace n002adf60

// 002adfd0 (was src/anon/batch_wcx2.cpp)
namespace n002adfd0 {
// --------------------
struct E2adfd0 { s8 k; u8 pad[11]; };
struct T2adfd0 { u8 pad[8]; s32 n; u8 pad2[4]; E2adfd0 e[1]; };
T2adfd0* func_00294000_2adfd0(s32) asm("func_00294000");
s32 func_00294268_2adfd0(E2adfd0*) asm("func_00294268");
extern JmSram* D_0035f620_2adfd0 asm("jm_complete_flags");
// Counts the completed story entries for the Journal completion screen.
void Tz__JmComplete__CheckStory() asm("Tz__JmComplete__CheckStory");
void Tz__JmComplete__CheckStory()
{
    s32 i = 0;
    s32 prev = -1;
    s32 j = 0;
    T2adfd0* t = func_00294000_2adfd0(1);
    E2adfd0* e = t->e;
    for (; i < t->n; i++) {
        s32 k = e[i].k;
        if (prev != k) {
            j = 0;
            prev = k;
        }
        if (k < 15) {
            if (func_00294268_2adfd0(&e[i])) {
                u32* gb = &D_0035f620_2adfd0->bits_ac[e[i].k];
                u32 m = 1 << (j & 31);
                u32* q = &gb[(u32)j >> 5];
                *q |= m;
            }
            j++;
        }
    }
}
}  // namespace n002adfd0

// 002ae0c0 (was src/anon/batch_w8023.cpp)
namespace n002ae0c0 {
struct JmEnt_2ae0c0 { s8 id; u8 pad[11]; };
struct JmData_2ae0c0 { int a; int b; int n; int c; JmEnt_2ae0c0 e[1]; };
JmData_2ae0c0* jm_getdata_2ae0c0(int) asm("_ZN2Tz6JmInfo7GetDataEi");
u32 Tz__JmNewInfo__GetStoryWorldIdx(int, int) asm("Tz__JmNewInfo__GetStoryWorldIdx");
extern JmSram* jm_complete_flags asm("jm_complete_flags");
// Jiminy's Journal completion: returns whether the last story entry of world `id` has
// its complete bit set (1 if the world is not in the table).
int Tz__JmComplete__isStoryComp(int id) asm("Tz__JmComplete__isStoryComp");
int Tz__JmComplete__isStoryComp(int id)
{
    int r = 1;
    JmData_2ae0c0* d = jm_getdata_2ae0c0(1);
    JmEnt_2ae0c0* e = d->e;
    int found = 0;
    int i = 0;
    for (i = 0; i < d->n; i++) {
        if (id != e[i].id || i + 1 >= d->n) {
            if (found || i + 1 >= d->n) {
            u32 k = Tz__JmNewInfo__GetStoryWorldIdx(id, i - (i + 1 < d->n));
            u32* b = &jm_complete_flags->bits_ac[id];
                r = (b[k >> 5] & (1 << (k & 31))) != 0;
                break;
            }
        } else {
            found = 1;
        }
    }
    return r;
}
}  // namespace n002ae0c0

// 002ae1b0 (was src/anon/batch_w84.cpp)
namespace n002ae1b0 {
struct E12 { u32 a; s8 k; u8 pad[7]; };
u8* func_00294000(s32) asm("func_00294000");
s32 Tz__JmInfo__isEnableDiagramChara(void*) asm("Tz__JmInfo__isEnableDiagramChara");
// record_lookup_success
s32 Tz__JmComplete__isDiagramComp(s32 a, s32 b) asm("Tz__JmComplete__isDiagramComp");
// record_lookup_success
s32 Tz__JmComplete__isDiagramComp(s32 a, s32 b) {
    s32 found = 0;
    s32 r = 1;
    b = (a == 0) ? b : 16;
    u8* t = func_00294000(5);
    E12* e = (E12*)(t + 16);
    for (s32 i = 0; i < ((JmDataHdr*)t)->count; i++) {
        if (e[i].k != b) {
            if (found) break;
        } else {
            if (!found) found = 1;
            if (!Tz__JmInfo__isEnableDiagramChara(&e[i])) {  // record_lookup_success
                r = 0;
                break;
            }
        }
    }
    return r;
}
}  // namespace n002ae1b0

// 002ae280 (was src/anon/batch_wcx2.cpp)
namespace n002ae280 {
// --------------------
struct E2ae280 { u8 b[12]; };
struct T2ae280 { u8 pad[8]; s32 n; u8 pad2[4]; E2ae280 e[1]; };
T2ae280* func_00294000_2ae280(s32) asm("func_00294000");
s32 Tz__JmInfo__isEnableDiagramChara(E2ae280*) asm("Tz__JmInfo__isEnableDiagramChara");
// Journal completion: adds the number of characters with a diagram entry and the total
// to the counters.
void Tz__JmComplete__CheckDiagram(s32* cnt, s32* total) asm("Tz__JmComplete__CheckDiagram");
void Tz__JmComplete__CheckDiagram(s32* cnt, s32* total)
{
    s32 i = 0;
    T2ae280* t = func_00294000_2ae280(5);
    *total += t->n;
    E2ae280* e = t->e;
    for (; i < t->n; i++) {
        if (Tz__JmInfo__isEnableDiagramChara(&e[i])) (*cnt)++;
    }
}
}  // namespace n002ae280

// 002ae320 (was src/anon/batch_w3724_nsa.cpp)
namespace n002ae320 {
struct Ent { u8 a; u8 b; };
struct Bits {
    u32 w[2];
    s32 Test(u32 b) { return w[b >> 5] & (1 << (b & 31)); }
    void Set(u32 b) { u32* p = &w[b >> 5]; *p |= 1 << (b & 31); }
};
struct HBits {
    u16 h[1];
    s32 Test(u32 b) { return h[b >> 4] & (1 << (b & 15)); }
    void Set(u32 b) { u16* p = &h[b >> 4]; *p |= 1 << (b & 15); }
};
struct Flags { u8 pad[0x144]; Bits x[10]; Bits y[10]; u8 pad2[484 - 0x144 - 160]; HBits hb; };
struct Rec { u8 a; u8 b; u8 pad[14]; };
struct Tbl { u8 pad[8]; s32 n; u8 pad2[4]; Rec r[1]; };
extern Flags* jm_complete_flags asm("jm_complete_flags");
extern Bits* D_0035f624 asm("D_0035f624");
extern s32 jm_complete_total asm("jm_complete_total");
extern s32 jm_complete_done asm("jm_complete_done");
Tbl* func_00294000(s32) asm("func_00294000");
Flags* func_002a9d68(void) asm("func_002a9d68");
Ent* YS__JIGSAW__Each(Ent*) asm("YS__JIGSAW__Each");
s32 YS__JIGSAW__is_get(Ent*) asm("YS__JIGSAW__is_get");
s32 func_002b3ac8(s32) asm("func_002b3ac8");
static inline s32 T1(u8 a, u8 b) { return D_0035f624[a].Test(b); }
static inline void S1(u8 a, u8 b) { D_0035f624[a].Set(b); }
static inline s32 TY(u8 a, u8 b) { return jm_complete_flags->y[a].Test(b); }
static inline void SY(u8 a, u8 b) { jm_complete_flags->y[a].Set(b); }
// Rebuilds the seen/collected bit tables and their counters (jm_complete_total total, jm_complete_done set).
// The unused i++ in the second loop gives it one latch, which matches the original block frequencies.
void Tz__JmComplete__CheckPuzzle(void) asm("Tz__JmComplete__CheckPuzzle");
// Rebuilds the seen/collected bit tables and their counters (jm_complete_total total, jm_complete_done set).
// The unused i++ in the second loop gives it one latch, which matches the original block frequencies.
void Tz__JmComplete__CheckPuzzle(void) {
    Ent* e = 0;
    s32 i = 0;
    Tbl* t = func_00294000(9);
    Rec* r = t->r;
    Flags* f = func_002a9d68();
    while (i < 10) {
        Bits* b = &D_0035f624[i];
        b->w[0] = 0;
        b->w[1] = 0;
        i++;
    }
    for (;; i++) {
        e = YS__JIGSAW__Each(e);
        if (e == 0) break;
        if (!T1(e->a, e->b)) jm_complete_total++;
        S1(e->a, e->b);
        if (YS__JIGSAW__is_get(e)) {
            jm_complete_flags->x[e->a].Set(e->b);
            if (!TY(e->a, e->b)) jm_complete_done++;
            SY(e->a, e->b);
        }
    }
    for (i = 0; i < t->n; i++, r++) {
        s32 n = func_002b3ac8((s8)(r->b & 15));
        jm_complete_total += n;
        for (s32 j = 0; j < n; j++) {
            if (jm_complete_flags->x[i].Test(j)) jm_complete_done++;
        }
    }
    for (i = 0; i < t->n; i++) {
        jm_complete_total++;
        if (f->hb.Test(i)) {
            jm_complete_flags->hb.Set(i);
            jm_complete_done++;
        }
    }
}
}  // namespace n002ae320

// 002ae660 (was src/anon/batch_w97.cpp)
namespace n002ae660 {
// ---- 002ae660
struct Ent2ae { u8 f0; u8 f1; u8 pad[14]; };
struct List2ae { u8 pad[8]; s32 count; u8 pad12[4]; Ent2ae ent[1]; };
struct Prog2ae { u8 pad[324]; u32 bits[1][2]; };
extern Prog2ae* jm_complete_flags asm("jm_complete_flags");
List2ae* func_00294000(s32) asm("func_00294000");
s32 func_002b3ac8(s8) asm("func_002b3ac8");
static inline bool testb(u32* p, u32 n) { return p[n >> 5] & (1 << (n & 31)); }
// Returns 1 if all pieces of puzzle `sel` (all puzzles when < 0) have been collected.
s32 Tz__JmComplete__isPuzzlePieceComp(s32 sel) asm("Tz__JmComplete__isPuzzlePieceComp");
s32 Tz__JmComplete__isPuzzlePieceComp(s32 sel) {
    s32 i = 0;
    s32 ok = 1;
    List2ae* l = func_00294000(9);
    for (Ent2ae* e = l->ent; i < l->count; i++, e++) {
        if (sel >= 0 && sel != i) continue;
        s32 n = func_002b3ac8((s8)(e->f1 & 0xf));
        for (s32 j = 0; j < n; j++) {
            if (!testb(jm_complete_flags->bits[i], j)) {
                ok = 0;
                break;
            }
        }
        if (!ok) break;
    }
    return ok;
}
}  // namespace n002ae660

// 002ae768 (was src/anon/batch_w1598.cpp)
namespace n002ae768 {
union UN { s32 n; u16 h; };
struct T9 { u8 pad[8]; UN n; };
struct G { u8 pad[484]; u16 bits[1]; };
union UPg { G* p; u16 h; };
G* func_002a9d68(void) asm("func_002a9d68");
T9* func_00294000(s32) asm("func_00294000");
extern UPg jm_complete_flags asm("jm_complete_flags");
static inline u32 bt(u16* b, s32 i) { return b[(u32)i >> 4] & (1 << (i & 15)); }
static inline void bs(u16* b, s32 i) {
    if (!bt(b, i)) b[(u32)i >> 4] |= 1 << (i & 15);
}
// Copies the finished puzzle flags from the save into the completion flags, then returns
// 1 if puzzle `a0` (all when < 0) is finished.
s32 Tz__JmComplete__isPuzzleGameComp(s32 a0) asm("Tz__JmComplete__isPuzzleGameComp");
s32 Tz__JmComplete__isPuzzleGameComp(s32 a0) {
    s32 ret = 1;
    G* p = func_002a9d68();
    T9* t = func_00294000(9);
    s32 i;
    for (i = 0; i < t->n.n; i++) {
        if (bt(p->bits, i)) bs(jm_complete_flags.p->bits, i);
    }
    for (i = 0; i < t->n.n; i++) {
        if (a0 >= 0 && a0 != i) continue;
        if (!bt(jm_complete_flags.p->bits, i)) {
            ret = 0;
            break;
        }
    }
    return ret;
}
}  // namespace n002ae768

// 002ae890 (was src/tozawa/jm_complete.cpp)
namespace Tz { // method 002ae890
u32 YS__JIGSAW__Each(u32) asm("YS__JIGSAW__Each");
// record_range_check_or_first
extern "C" s32 Tz__Jiminy__AreaWorld2JmWorld(u32) asm("Tz__Jiminy__AreaWorld2JmWorld");
u32 YS__JIGSAW__is_get(void*) asm("YS__JIGSAW__is_get");
// Returns nonzero if all jigsaw puzzle pieces of Journal world `a0` have been found.
u32 JmComplete::isPuzzleInfoComp(s32 a0) {
    u32 s0 = 0;
    s32 s1 = a0;
    u32 result = 1;

L_loop:
    {
        u32 v0 = YS__JIGSAW__Each(s0);  // record_range_check_or_first
        if (v0 == 0) {
            goto L_ret;
        }
        s0 = v0;

        v0 = (u32)Tz__Jiminy__AreaWorld2JmWorld(((JigsawEnt*)s0)->area_world);
        if (s1 >= 0) {
            if ((u32)s1 != v0) {
                goto L_loop;
            }
        }

        v0 = YS__JIGSAW__is_get((void*)s0);
        if (v0 != 0) {
            goto L_loop;
        }

        result = 0;
    }

L_ret:
    return result;
}
}  // Tz

// 002ae908 (was src/anon/batch_w1946.cpp)
namespace n002ae908 {
s32 Tz__JmComplete__isCharaComp(s32) asm("Tz__JmComplete__isCharaComp");
s32 Tz__JmComplete__isAnsemComp(void) asm("Tz__JmComplete__isAnsemComp");
s32 Tz__JmComplete__isAlbumComp(void) asm("Tz__JmComplete__isAlbumComp");
s32 Tz__JmComplete__isBattleComp(void) asm("Tz__JmComplete__isBattleComp");
s32 Tz__JmComplete__isQuestComp(s32) asm("Tz__JmComplete__isQuestComp");
s32 Tz__JmComplete__isMiniGameComp(s32) asm("Tz__JmComplete__isMiniGameComp");
s32 Tz__JmComplete__isTreasureComp(s32) asm("Tz__JmComplete__isTreasureComp");
s32 Tz__JmComplete__isNaviComp(s32) asm("Tz__JmComplete__isNaviComp");
s32 Tz__JmComplete__isSynthesisComp(s32) asm("Tz__JmComplete__isSynthesisComp");
s32 Tz__JmComplete__isStoryComp(s32) asm("Tz__JmComplete__isStoryComp");
s32 Tz__JmComplete__isDiagramComp(s32, s32) asm("Tz__JmComplete__isDiagramComp");
s32 Tz__JmComplete__isPuzzlePieceComp(s32) asm("Tz__JmComplete__isPuzzlePieceComp");
s32 Tz__JmComplete__isPuzzleGameComp(s32) asm("Tz__JmComplete__isPuzzleGameComp");
s32 func_002ae890(s32) asm("func_002ae890");
static inline __attribute__((always_inline)) s32 h_002ae908(s32 x) {
    if (x == 15) {
        if (!Tz__JmComplete__isCharaComp(-1)) return 0;
        if (!Tz__JmComplete__isAnsemComp()) return 0;
        if (!Tz__JmComplete__isBattleComp()) return 0;
        if (!Tz__JmComplete__isQuestComp(-1)) return 0;
        if (!Tz__JmComplete__isMiniGameComp(-1)) return 0;
        if (!Tz__JmComplete__isTreasureComp(-1)) return 0;
        if (!Tz__JmComplete__isNaviComp(-1)) return 0;
        if (!Tz__JmComplete__isSynthesisComp(-1)) return 0;
        if (!Tz__JmComplete__isPuzzlePieceComp(-1)) return 0;
        if (!Tz__JmComplete__isPuzzleGameComp(-1)) return 0;
        if (!func_002ae890(-1)) return 0;
        if (!Tz__JmComplete__isDiagramComp(1, x)) return 0;
    } else {
        if (!Tz__JmComplete__isAlbumComp()) return 0;
        if (!Tz__JmComplete__isQuestComp(x)) return 0;
        if (!Tz__JmComplete__isMiniGameComp(x)) return 0;
        if (!Tz__JmComplete__isTreasureComp(x)) return 0;
        if (!Tz__JmComplete__isNaviComp(x)) return 0;
        if (!Tz__JmComplete__isStoryComp(x)) return 0;
        if (!Tz__JmComplete__isDiagramComp(0, x)) return 0;
        if (!Tz__JmComplete__isDiagramComp(1, x)) return 0;
        if (!func_002ae890(x)) return 0;
    }
    return 1;
}
s32 Tz__JmComplete__isWorldComp(s32 x) asm("Tz__JmComplete__isWorldComp");
s32 Tz__JmComplete__isWorldComp(s32 x) {
    return h_002ae908(x);
}
}  // namespace n002ae908

// 002aea98 (was src/anon/batch_w1591_g.cpp)
namespace n002aea98 {
s32 func_00103570() asm("func_00103570");
s32 func_001063c0(s32, s32) asm("func_001063c0");
s32 func_001063f0(s32, s32) asm("func_001063f0");
void sa__MUSICAL_SCORE5__init(s32) asm("sa__MUSICAL_SCORE5__init");
void func_0023f800(s32) asm("func_0023f800");
void Tz__ItemPicDraw__Init() asm("Tz__ItemPicDraw__Init");
void func_002aeb28() asm("func_002aeb28");
extern s32 jm_puzzle_image_info asm("jm_puzzle_image_info");
extern s32 jm_puzzle_cursor asm("jm_puzzle_cursor");
extern s32 jm_puzzle_work asm("jm_puzzle_work");
// Sets up the Journal puzzle screen: image info, cursor, work data and the item picture
// drawer.
void Tz__JmPuzzle__Init(void) asm("Tz__JmPuzzle__Init");
void Tz__JmPuzzle__Init(void) {
    jm_puzzle_image_info = func_001063f0(0x168, func_00103570());
    s32 v = func_001063c0(0x6048, func_00103570());
    sa__MUSICAL_SCORE5__init(v);
    jm_puzzle_cursor = v;
    s32 w = func_001063c0(0x98, func_00103570());
    func_0023f800(w);
    ((JmPuzzleWork*)w)->field_2c = 0;
    ((JmPuzzleWork*)w)->field_30 = 0;
    jm_puzzle_work = w;
    Tz__ItemPicDraw__Init();
    func_002aeb28();
}
}  // namespace n002aea98

