/*
 * System overview: abilities (YS::ABILITY), hit marks (YS::HITMARK), player parameters and landing
 *   point flags.
 * What it does in the game: works out which abilities Sora has and at which level from the owned
 *   ability bits and equipment; keeps a ring of 8 hit mark effects (the flash where an attack lands);
 *   and sets, clears and finds the save points / landing flags used by the world map.
 * Main functions: YS::ABILITY::init, check, set_item, set_level, get_level; YS::HITMARK::Init,
 *   Exec, Add; YS::PLAYERPARAM::apply; landing_flag_set_both, landing_flag_clear_second,
 *   landing_find_entry_by_kind.
 * Globals: sys_sklt, sys_plrp, saveram_battle, progress_epsd.
 * Connections: YS::ITEM_TABLE, YS::SAVERAM_BATTLE and YS::ENEMYBASE.
 */
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "unit_001855e0_obj.h"

// ---- 001c2b58 from src/anon/tiny_auto80_fptr4.cpp
namespace n001c2b58 {
extern u8 D_0032fc87 asm("D_0032fc87");
// Returns the address of an entry in a byte table (base plus index).
u32 func_001c2b58(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_001c2b58jjjj");
u32 func_001c2b58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&D_0032fc87;
    r4 = (u32)(r4 + r15);
    r2 = r4;
    return r2;
}
}  // namespace n001c2b58

// ---- 001c2b70 from src/anon/batch_w12.cpp
namespace n001c2b70 {
extern s32 ys_hitmark_slots[8] asm("ys_hitmark_slots");
extern s32 ys_hitmark_next asm("ys_hitmark_next");
// Clears the eight hit mark slots and their count.
void YS__HITMARK__Init(void) asm("YS__HITMARK__Init");
void YS__HITMARK__Init(void) {
    s32* p = ys_hitmark_slots;
    s32 i = 7;
    do {
        *p = 0;
        i--;

        p++;
    } while (i >= 0);
    ys_hitmark_next = 0;
}
}  // namespace n001c2b70

// ---- 001c2ba8 from src/anon/batch_w29.cpp
namespace n001c2ba8 {
u32 func_001dc9d0(u32) asm("func_001dc9d0");
extern u32 ys_hitmark_slots[] asm("ys_hitmark_slots");
// Hit marks: forgets each of the 8 hit mark effects that has finished.
void YS__HITMARK__Exec(void) asm("YS__HITMARK__Exec");
void YS__HITMARK__Exec(void) {
    u32* p = ys_hitmark_slots;
    for (s32 i = 7; i >= 0; i--) {
        if (*p && !func_001dc9d0(*p)) *p = 0;
        p++;
    }
}
}  // namespace n001c2ba8

// ---- 001c2c00 from src/anon/batch_w60.cpp
namespace n001c2c00 {
extern void* ys_hitmark_slots[8] asm("ys_hitmark_slots");
extern s32 ys_hitmark_next asm("ys_hitmark_next");
void func_001dc978(void*, f32) asm("func_001dc978");
// Adds a hit mark effect to the 8-entry ring, fading out the one it replaces.
void YS__HITMARK__Add(void* x) asm("YS__HITMARK__Add");
void YS__HITMARK__Add(void* x) {
    void* o = ys_hitmark_slots[ys_hitmark_next];
    if (o) func_001dc978(o, 4.0f);
    ys_hitmark_slots[ys_hitmark_next] = x;
    ys_hitmark_next = (ys_hitmark_next + 1) % 8;
}
}  // namespace n001c2c00

// ---- 001c2c98 from src/anon/batch_w28.cpp
namespace n001c2c98 {
void YS__ENEMYBASE__ENEMYBASE_base(void*) asm("YS__ENEMYBASE__ENEMYBASE_base");
extern u8 ys_objtype23_vtable[] asm("ys_objtype23_vtable");
// Builds an enemy of object type 23 and sets its type flags.
void YS__OBJTYPE23__ctor_base(u8* p) asm("YS__OBJTYPE23__ctor_base");
void YS__OBJTYPE23__ctor_base(u8* p) {
    YS__ENEMYBASE__ENEMYBASE_base(p);
    *(void**)p = ys_objtype23_vtable;
    ((YsEnemy*)p)->flags_588 |= 0x200000;
    ((YsEnemy*)p)->flags_abc |= 4;
}
}  // namespace n001c2c98

// ---- 001c2ce8 from src/anon/batch_w29.cpp
namespace n001c2ce8 {
void YS__ENEMYBASE__ENEMYBASE_base(void*) asm("YS__ENEMYBASE__ENEMYBASE_base");
extern u8 ys_objtype23_vtable[] asm("ys_objtype23_vtable");
// Enemy type 23 constructor: builds the enemy base, sets its vtable and its flags.
void YS__OBJTYPE23__ctor(u8* p) asm("YS__OBJTYPE23__ctor");
void YS__OBJTYPE23__ctor(u8* p) {
    YS__ENEMYBASE__ENEMYBASE_base(p);
    *(void**)p = ys_objtype23_vtable;
    ((YsEnemy*)p)->flags_588 |= 0x200000;
    ((YsEnemy*)p)->flags_abc |= 4;
}
}  // namespace n001c2ce8

// ---- 001c2d38 from src/anon/tiny.cpp
namespace n001c2d38 {
void sys_table_set_sklt(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18sys_table_set_skltjjjj");
extern u8 sys_sklt asm("sys_sklt");
void sys_table_set_sklt(u32 a0, u32 a1, u32 a2, u32 a3) {
    *(u32*)((u32)&sys_sklt) = (u32)a0;
}
}  // namespace n001c2d38

// ---- 001c2d48 from src/anon/batch_w6.cpp
namespace n001c2d48 {
void bsearch(u32, void*, u32, u32, void*) asm("bsearch");
extern u32* sys_sklt asm("sys_sklt");
extern u8 D_00320c08 asm("D_00320c08");
void sklt_find(u32 a) asm("sklt_find");
void sklt_find(u32 a) {
    u32* p = sys_sklt;
    bsearch(a, p + 2, p[1], 8, &D_00320c08);
}
}  // namespace n001c2d48

// ---- 001c2d78 from src/anon/tiny.cpp
namespace n001c2d78 {
void sys_table_set_plrp(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18sys_table_set_plrpjjjj");
extern u8 sys_plrp asm("sys_plrp");
void sys_table_set_plrp(u32 a0, u32 a1, u32 a2, u32 a3) {
    *(u32*)((u32)&sys_plrp) = (u32)a0;
}
}  // namespace n001c2d78

// ---- 001c2d88 from src/anon/batch_w263.cpp
namespace n001c2d88 {
extern u8 saveram_battle[] asm("saveram_battle");
void* YS__SAVERAM_BATTLE__get_formram(void*, u8) asm("YS__SAVERAM_BATTLE__get_formram");
void* YS__SAVERAM_BATTLE__get_partram(void*, u8) asm("YS__SAVERAM_BATTLE__get_partram");
void YS__PARTRAM__set_item_max(void*, u8) asm("YS__PARTRAM__set_item_max");
void func_001891b8(void*, u16) asm("func_001891b8");
void YS__ITEM__Get(u32, u8, u32) asm("YS__ITEM__Get");
// Applies player parameter record `p`: for a party member copies stat bytes from the record into
// its party RAM and sets its item max; then adds up to 32 listed items (or, for a Drive form when
// bit 7 of p[2] is set, adds them to the form RAM).
void YS__PLAYERPARAM__apply(u8* p) asm("YS__PLAYERPARAM__apply");
void YS__PLAYERPARAM__apply(u8* p) {
    u8* s1;
    void* s2;
    s1 = 0;
    s2 = 0;
    if (p[2] & 0x80) {
        s2 = YS__SAVERAM_BATTLE__get_formram(saveram_battle, p[2] % 128);
    } else {
        s1 = (u8*)YS__SAVERAM_BATTLE__get_partram(saveram_battle, p[2]);
    }
    if (s1) {
        s1[5] = s1[4] = p[3];
        s1[7] = s1[6] = p[4];
        s1[8] = p[5];
        s1[9] = p[6];
        s1[10] = p[7];
        s1[11] = p[8];
        s1[16] = p[9];
        s1[17] = p[10];
        YS__PARTRAM__set_item_max(s1, p[11]);
    }
    for (s32 n = 0; n < 32; n++) {
        u16 v = ((u16*)(p + 12))[n];
        if (v) {
            if (s2 == 0) YS__ITEM__Get(v & 0xffff7fff, p[2], v >> 15);
            else func_001891b8(s2, v);
        }
    }
}
}  // namespace n001c2d88

// ---- 001c2eb8 from src/anon/batch_w89.cpp
namespace n001c2eb8 {
struct CEnt { u16 id; u8 pad[126]; };
struct CTbl { u32 f0; s32 count; CEnt e[1]; };
extern CTbl* sys_plrp asm("sys_plrp");
void YS__PLAYERPARAM__apply(CEnt*) asm("YS__PLAYERPARAM__apply");
static inline CEnt* FindC(u32 id) {
    CTbl* t = sys_plrp;
    s32 n = t->count;
    CEnt* p = t->e;
    for (s32 i = 0; i < n; i++, p++)
        if (p->id == id) return p;
    return 0;
}
// Applies every player parameter entry with the given id.
void YS__PLAYERPARAM__apply_all(u32, u32, u32, u32) asm("_Z26YS__PLAYERPARAM__apply_alljjjj");
void YS__PLAYERPARAM__apply_all(u32 id, u32, u32, u32) {
    CEnt* p = FindC(id);
    while (p < &sys_plrp->e[sys_plrp->count] && p->id == id) {
        YS__PLAYERPARAM__apply(p);
        p++;
    }
}
}  // namespace n001c2eb8

// ---- 001c2f90 from src/anon/batch_w79.cpp
namespace n001c2f90 {
struct S1c2 {
    u32 w[8];
    u8 b32[5];
    u8 pad37[3];
    u32 f40;
    u8 b44, b45, b46, b47;
    u8 b48;
    u8 pad49[3];
    u32 f52;
    f32 f56, f60, f64;
    s16 h68, h70, h72, h74, h76, h78, h80, h82;
    u32 f84, f88;
    f32 f92, f96;
    u32 f100, f104;
    f32 f108, f112;
    u32 f116;
};
// Initializes an ability record: clears its fields and sets the start values from `a`.
void YS__ABILITY__init(struct S1c2* p, u32 a) asm("YS__ABILITY__init");
void YS__ABILITY__init(struct S1c2* p, u32 a) {
    s32 i;
    p->f40 = a;
    for (i = 0; i < 8; i++) p->w[i] = 0;
    for (i = 0; i < 5; i++) p->b32[i] = 0;
    p->f52 = 0;
    p->b45 = 3;
    p->b46 = 1;
    p->f56 = 1.0f;
    p->f60 = 1.0f;
    p->f64 = 1.0f;
    p->b48 = 0;
    p->h68 = 100;
    p->h70 = 100;
    p->f84 = 0;
    p->f88 = 0;
    p->f92 = 1.0f;
    p->f96 = 1.0f;
    p->f100 = 0;
    p->f104 = 0;
    p->h74 = 0;
    p->h76 = 0;
    p->h78 = 0;
    p->h80 = 0;
    p->f108 = 1.0f;
    p->b44 = 3;
    p->b47 = 1;
    p->h72 = 100;
    p->f112 = 1.0f;
    p->h82 = 0;
    p->f116 = 0;
}
}  // namespace n001c2f90

// ---- 001c3060 from src/anon/batch_w87.cpp
namespace n001c3060 {
void* YS__ITEM_TABLE__Get(u16) asm("YS__ITEM_TABLE__Get");
void YS__ABILITY__set_item(void*, u16) asm("YS__ABILITY__set_item");
void YS__ABILITY__set_level(void*) asm("YS__ABILITY__set_level");
struct O40 { u8 pad[580]; u8* a; u16* b; };
static inline __attribute__((always_inline)) void slots_a(u8* p, u8* a, u16* b) {
    if (a) {
        u16* e;
        s32 i;
        for (i = 0, e = (u16*)(a + 80); i < 80; i++, e++) {
            if (((u32)e[2] & 0xffff) >> 15) {
                u8* r = (u8*)YS__ITEM_TABLE__Get(e[2] & 0x7fff);
                if (!r[6] || !b) YS__ABILITY__set_item(p, e[2] & 0x7fff);
            }
        }
    }
}
static inline __attribute__((always_inline)) void slots_b(u8* p, u16* b) {
    if (b) {
        u16* e;
        s32 i;
        for (i = 0, e = b + 4; i < 24; i++) {
            if (((u32)*e & 0xffff) >> 15) YS__ABILITY__set_item(p, *e & 0x7fff);
            e++;
        }
    }
}
// Checks the equipped abilities and updates the ability levels.
void YS__ABILITY__check(u8* p) asm("YS__ABILITY__check");
void YS__ABILITY__check(u8* p) {
    O40* o = *(O40**)(p + 40);
    u8* a = o->a;
    u16* b = o->b;
    slots_a(p, a, b);
    slots_b(p, b);
    YS__ABILITY__set_level(p);
}
}  // namespace n001c3060

// ---- 001c3150 from src/anon/batch_wcx2.cpp
// shared by the functions below (was copied into each namespace)
struct VecD;
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));

namespace n001c3150 {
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
void LIGHTSET__init(void* p) asm("LIGHTSET__init");
struct PoolI {
    u8 d[112];
    PoolI() { LIGHTSET__init(this); }
    ~PoolI() {}
} __attribute__((aligned(16)));
struct Stat1c3 {
    u32 abil[11];
    u8 c44, c45, c46, c47, c48;
    u8 pad49[3];
    f32 f52, f56, f60, f64;
    u16 h68, h70, h72, h74, h76, h78, h80, h82;
    f32 f84, f88, f92, f96, f100, f104, f108, f112, f116;
};
struct Prm1c3 {
    u8 pad[284];
    u16 h284; u16 pad286;
    f32 f288, f292, f296, f300;
    u16 h304; u16 pad306;
    u16 h308; u16 pad310;
    f32 f312, f316, f320;
    u8 pad324[4];
    u8 b328; u8 pad329[3];
    u16 h332; u16 pad334;
    f32 f336, f340, f344, f348, f352;
    u16 h356; u16 pad358;
    u8 pad360[4];
    f32 f364, f368, f372;
};
struct Item1c3 { u8 pad[4]; u16 abil; };
extern Prm1c3* D_00352130_3150 asm("ys_pref_player");
Item1c3* func_001a80c8_3150(s32 id) asm("YS__ITEM_TABLE__Get");
// Adds the ability of item `id` to the stats `s` (for equipped items that give
// abilities).
void YS__ABILITY__set_item(Stat1c3* s, s32 id) asm("YS__ABILITY__set_item");
void YS__ABILITY__set_item(Stat1c3* s, s32 id) {
    switch (id) {
    case 0:
        return;
    case 162: s->c44++; break;
    case 163: s->c45++; break;
    case 393: s->c46++; break;
    case 401: s->c47++; break;
    case 390: s->h74 += D_00352130_3150->h304; break;
    case 391: s->h76 += D_00352130_3150->h304; break;
    case 392: s->h78 += D_00352130_3150->h308; break;
    case 394:
        s->c44--;
        s->c45--;
        break;
    case 395: s->h82 += D_00352130_3150->h284; break;
    case 396: s->f84 += D_00352130_3150->f312; break;
    case 397: s->f60 += D_00352130_3150->f316; break;
    case 398: s->f64 *= D_00352130_3150->f320; break;
    case 399: s->f108 *= D_00352130_3150->f364; break;
    case 400: s->f96 *= D_00352130_3150->f344; break;
    case 405: s->f52 += D_00352130_3150->f300; break;
    case 406: s->f100 += D_00352130_3150->f348; break;
    case 407: s->f104 += D_00352130_3150->f352; break;
    case 408: s->h68 += D_00352130_3150->h332; break;
    case 409: s->h70 += D_00352130_3150->h332; break;
    case 410: s->h72 += D_00352130_3150->h332; break;
    case 411: s->h80 += D_00352130_3150->h356; break;
    case 412: s->f88 += D_00352130_3150->f336; break;
    case 413: s->f56 += D_00352130_3150->f288; break;
    case 414: s->c48 += D_00352130_3150->b328; break;
    case 419: s->f92 *= D_00352130_3150->f340; break;
    case 421: s->f56 += D_00352130_3150->f292; break;
    case 422: s->f56 += D_00352130_3150->f296; break;
    case 540: s->f112 *= D_00352130_3150->f368; break;
    case 542: s->f116 += D_00352130_3150->f372; break;
    }
    u32 a = func_001a80c8_3150(id)->abil;
    u32* p = s->abil;
    p += a >> 5;
    *p |= 1 << (a & 31);
}
}  // namespace n001c3150

// ---- 001c35a0 from src/anon/batch_w42.cpp
namespace n001c35a0 {
extern u8 ys_ability_level_ids[5][5] asm("ys_ability_level_ids");
// Ability bit set (256 bits) followed by the five ability levels.
struct YsAbilityBits {
    u32 bits[8];      // 0x00
    u8 level[5];      // 0x20
};
typedef char check_YsAbilityBits_level[((u32)&((YsAbilityBits*)0)->level == 0x20) ? 1 : -1];
// Works out each of the five ability levels from the owned ability bits (highest owned
// level wins).
void YS__ABILITY__set_level(u32* bits) asm("YS__ABILITY__set_level");
void YS__ABILITY__set_level(u32* bits)
{
    for (s32 i = 0; i < 5; i++) {
        for (s32 j = 4; j >= 0; j--) {
            u8 id = ys_ability_level_ids[i][j];
            if (bits[id >> 5] & (1 << (id & 31))) {
                ((YsAbilityBits*)bits)->level[i] = j + 1;
                break;
            }
        }
    }
}
}  // namespace n001c35a0

// ---- 001c3618 from src/anon/tiny_auto80_queue.cpp
namespace n001c3618 {
u32 YS__STATUS__IsFreeAbility(...) asm("YS__STATUS__IsFreeAbility");
// Returns the level of an ability in the slot table, or 5 when the ability is free
// (always available).
u32 YS__ABILITY__get_level(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z22YS__ABILITY__get_leveljjjjjjjj");
u32 YS__ABILITY__get_level(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16, r17;
    r16 = r5;
    r17 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__STATUS__IsFreeAbility)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = (u32)(r16 + r17);
    r15 = (u32)((s32)0u + (5));
    if (r2 == 0u) {
        r15 = (u32)(*(u8*)((u32)r16 + (s32)(32)));
    }
    r2 = r15;
    return r2;
}
}  // namespace n001c3618

// ---- 001c3660 from src/anon/tiny.cpp
namespace n001c3660 {
void progress_table_set_epsd(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23progress_table_set_epsdjjjj");
extern u8 progress_epsd asm("progress_epsd");
void progress_table_set_epsd(u32 a0, u32 a1, u32 a2, u32 a3) {
    *(u32*)((u32)&progress_epsd) = (u32)a0;
}
}  // namespace n001c3660

// ---- 001c3670 from src/anon/batch_wcx2.cpp
namespace n001c3670 {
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
void LIGHTSET__init(void* p) asm("LIGHTSET__init");
struct PoolI {
    u8 d[112];
    PoolI() { LIGHTSET__init(this); }
    ~PoolI() {}
} __attribute__((aligned(16)));
struct E_001c3670 { u16 id; u8 pad[6]; };
struct T_001c3670 { u32 x; s32 n; E_001c3670 e[1]; };
extern T_001c3670* progress_epsd asm("progress_epsd");
extern u32 D_0032fca8[] asm("D_0032fca8");
// Sets the landing point flag `id` in both landing flag tables.
void landing_flag_set_both(u32 id) asm("landing_flag_set_both");
void landing_flag_set_both(u32 id) {
    T_001c3670* t = progress_epsd;
    E_001c3670* e = t->e;
    for (s32 i = 0; i < t->n; i++, e++) {
        if (e->id == id) break;
    }
    u32 m = 1 << (id & 31);
    u32* b = D_0032fca8;
    b[id >> 5] |= m;
    b += 4;
    b[id >> 5] |= m;
}
}  // namespace n001c3670

// ---- 001c36e8 from src/anon/auto80_199_queue.cpp
namespace n001c36e8 {
u32 table_find_short(u32, u32) asm("_Z16table_find_shortjj");
extern u32 progress_epsd asm("progress_epsd");
extern u32 D_0032fcb8[] asm("D_0032fcb8");
// Clears a landing (episode) flag bit.
void landing_flag_clear_second(u32 a0) asm("_Z25landing_flag_clear_secondj");
void landing_flag_clear_second(u32 a0) {
    u32 s0 = a0;
    table_find_short(progress_epsd, s0);

    u32 idx = s0 >> 5;
    u32* bits = &D_0032fcb8[idx];
    u32 bit = 1u << (s0 & 31);
    *bits = *bits & ~bit;
}
}  // namespace n001c36e8

// ---- 001c3748 from src/anon/batch_w96.cpp
namespace n001c3748 {
struct Ent_w96 { u16 id; u8 kind; u8 pad[5]; };
struct EntTbl_w96 { u32 hdr; s32 count; Ent_w96 ents[1]; };
extern EntTbl_w96* progress_epsd asm("progress_epsd");
s32 landing_entry_flag_test(Ent_w96*) asm("landing_entry_flag_test");
// Finds the next progress entry of kind `kind` after `e` (or the first when `e` is null)
// whose landing flag test passes. Returns it or null.
Ent_w96* landing_find_entry_by_kind(u32 kind, Ent_w96* e) asm("landing_find_entry_by_kind");
Ent_w96* landing_find_entry_by_kind(u32 kind, Ent_w96* e) {
    if (e == 0) {
        s32 i;
        for (i = 0; i < progress_epsd->count; i++) {
            if (progress_epsd->ents[i].kind == kind) {
                e = &progress_epsd->ents[i];
                break;
            }
        }
    } else {
        e++;
    }
    for (; e != 0 && e < &progress_epsd->ents[progress_epsd->count] && e->kind == kind; e++) {
        if (landing_entry_flag_test(e)) return e;
    }
    return 0;
}
}  // namespace n001c3748

// ---- 001c3850 from src/anon/tiny_auto80_fptr4.cpp
namespace n001c3850 {
extern u8 D_0032fca8 asm("D_0032fca8");
// Returns 1 if the bit numbered by the halfword at `a0` is set in the bit table
// D_0032fca8, otherwise 0.
u32 landing_entry_flag_test(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23landing_entry_flag_testjjjj");
u32 landing_entry_flag_test(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r12, r13, r14, r15;
    r14 = (u32)(*(u16*)((u32)r4 + (s32)(0)));
    r15 = (u32)&D_0032fca8;
    r12 = (u32)((s32)0u + (1));
    r13 = (u32)(r14 >> 5);
    r13 = (u32)(r13 << 2);
    r14 = (u32)(r14 & 0x001fu);
    r13 = (u32)(r13 + r15);
    r12 = (u32)(r12 << (r14 & 31));
    r2 = *(u32*)((u32)r13 + (s32)(0));
    r2 = (u32)(r2 & r12);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}
}  // namespace n001c3850

// ---- 001c3888 from src/anon/tiny_auto80_fptr4.cpp
namespace n001c3888 {
extern u8 D_0032fcb8 asm("D_0032fcb8");
// Returns 1 if the bit numbered by the halfword at `a0` is set in the bit table
// D_0032fcb8, otherwise 0.
u32 test_bit_by_halfword(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20test_bit_by_halfwordjjjj");
u32 test_bit_by_halfword(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r12, r13, r14, r15;
    r14 = (u32)(*(u16*)((u32)r4 + (s32)(0)));
    r15 = (u32)&D_0032fcb8;
    r12 = (u32)((s32)0u + (1));
    r13 = (u32)(r14 >> 5);
    r13 = (u32)(r13 << 2);
    r14 = (u32)(r14 & 0x001fu);
    r13 = (u32)(r13 + r15);
    r12 = (u32)(r12 << (r14 & 31));
    r2 = *(u32*)((u32)r13 + (s32)(0));
    r2 = (u32)(r2 & r12);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}
}  // namespace n001c3888

