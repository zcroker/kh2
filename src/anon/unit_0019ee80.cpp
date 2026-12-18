/*
 * System overview: area exits (jumpers), place names and per-object attack slots (YS::JUMPER,
 *   YS::PLACE, YS::OBJ_ATTACK).
 * What it does in the game: a jumper is an area exit; running it moves to the target area or opens
 *   the world map; places give the name and data of the current location; each object keeps up to
 *   eight attack slots with their attack objects and combo groups.
 * Main functions: ys_area_flags_clear, JUMPER::clear, YS__JUMPER__exec, the place/target data
 *   reader (script_place_desc_fill), YS__PLACE__get_elem_data and the place name lookup; the OBJ_ATTACK
 *   constructor, clear, create_attack_obj, combo_start.
 * Globals: area_current, region_data_language.
 * Connections: the area map jump (src/common/area.cpp) and the attack objects (unit_001a3e70.cpp).
 */
// Linked unit 0x19ee80-0x19fb70 (YS player helpers: flag bits, JUMPER, RECOM_FLAG, PLACE, OBJ_ATTACK; .rodata 0x36d40c
// holds the 0x19ef90 jump table). Built -G0 -g -fno-strict-aliasing (_g and _nsa old copies).
// Each function keeps the declarations of the source it was matched in (namespace nADDR).
#include "../common/types.h"
#include "tiny_auto80_solver_structs.hpp"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../yasui/libys/jumper.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../yasui/libys/recomflag.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "../yasui/libys/attack.hpp"
#include "../yasui/libys/battlereport.hpp"
#include "../yasui/libys/obj.hpp"
#include "../yasui/libys/sheet.hpp"
#include "unit_0019ee80_structs.hpp"

// ---- 0019ee80 from src/anon/tiny_auto80_solver.cpp (rewritten without volatile: under -g gcc fills the delay slot itself)
namespace n0019ee80 {
extern u8 ys_area_flag_bits[] asm("ys_area_flag_bits");
// Sets one bit in a bit table row.
void set_bit_in_table(s32 a, u32 b) asm("_Z16set_bit_in_tablejjjjjjjj");
void set_bit_in_table(s32 a, u32 b) {
    u8* p = ys_area_flag_bits + a * 8;
    p += (b >> 5) * 4;
    *(u32*)p |= 1 << (b & 31);
}
}  // namespace n0019ee80

// ---- 0019eeb8 from src/anon/batch_w36.cpp
namespace n0019eeb8 {
s32 YS__AREAINFO__IsKnown(u32, s32) asm("YS__AREAINFO__IsKnown");
extern u32 ys_area_flag_bits[][2] asm("ys_area_flag_bits");
static inline s32 bit_test(const u32* bits, u32 n) { return (bits[n >> 5] & (1 << (n & 31))) != 0; }
s32 ys_area_is_known_or_flagged(s32 a, u32 b) asm("ys_area_is_known_or_flagged");
s32 ys_area_is_known_or_flagged(s32 a, u32 b) {
    if (YS__AREAINFO__IsKnown(b, a)) return 1;
    return bit_test(ys_area_flag_bits[a], b);
}
}  // namespace n0019eeb8

// ---- 0019ef30 from src/anon/tiny_auto80_queue.cpp
namespace n0019ef30 {
extern u8 ys_area_flag_bits asm("ys_area_flag_bits");
// Clears the per-area flag words.
void ys_area_flags_clear(void) asm("_Z19ys_area_flags_clearv");
void ys_area_flags_clear(void) {
    u32 t7 = (u32)&ys_area_flag_bits;
    s32 t6 = 18;
    do {
        *(u32*)((u32)t7 + (s32)(0)) = 0u;
        t6 = (s32)(t6 + (-1));
        *(u32*)((u32)t7 + (s32)(4)) = 0u;
        t7 = (u32)((s32)t7 + (8));
    } while (t6 >= 0);
}
}  // namespace n0019ef30

// ---- 0019ef60 from src/anon/tiny.cpp
namespace n0019ef60 {
extern u32 D_01c62f98 asm("D_01c62f98");
void YS__JUMPER__FieldInit(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21YS__JUMPER__FieldInitjjjj");
void YS__JUMPER__FieldInit(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    D_01c62f98 = (u32)((s32)-1);
}
}  // namespace n0019ef60

// ---- 0019ef70 from src/yasui/libys/jumper.cpp
namespace YS {
// Resets a jumper record to empty (no target, all fields cleared).
void JUMPER::clear() {
    field_00 = 0;
    field_14 = (u32)-1;
    field_18 = 0;
    field_1c = 0;
    field_20 = 0;
}
}  // namespace YS (0019ef70)

// ---- 0019ef90 from src/anon/batch_wcx2.cpp
namespace n0019ef90 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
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
struct S19ef90 { u8 a; u8 b; u8 c; u8 pad; s16 x; s16 y; s16 z; };
struct T19ef90 { s32 type; S19ef90 s; s32 w; };
union U19ef90 { s16 h; u16 uh; s32 i; };
struct Src19ef90 { s16 type; s16 field_2; s16 field_4; s16 field_6; s16 field_8; s16 field_a; };  // 12-byte jump record
S19ef90 area_jump_target_build(s32, s32) asm("area_jump_target_build");
// Fills a script place/target description `d` from raw data `s` by its kind: kind 4
// takes one id, kind 1 three ids, kind 2 looks up the place, kinds 0 and 6 take nothing.
void script_place_desc_fill(T19ef90* d, u8* s) asm("script_place_desc_fill");
void script_place_desc_fill(T19ef90* d, u8* s) {
    d->type = ((U19ef90*)s)->h;
    d->w = ((U19ef90*)(s + 10))->h;
    switch (((U19ef90*)s)->uh) {
    case 4:
        d->s.a = s[2];
        break;
    case 1:
        d->s.a = s[2];
        d->s.b = s[4];
        d->s.c = s[6];
        d->s.z = -1;
        d->s.y = -1;
        d->s.x = -1;
        break;
    case 2:
        d->s = area_jump_target_build(((Src19ef90*)s)->field_8, ((Src19ef90*)s)->field_2);
        d->s.c = s[6];
        break;
    case 0: case 6:
        break;
    }
}
}  // namespace n0019ef90

// ---- 0019f060 from src/yasui/libys/jumper.cpp
namespace YS {
u32 JUMPER::is_jump() { return (field_00 != 0); }
}  // namespace YS (0019f060)

// ---- 0019f070 from src/anon/batch_w2351_nsa.cpp
namespace n0019f070 {
struct Mem { u8 b[4]; };
struct Sel { u8 a, b, c; u8 pad; u16 d, e, f; };
struct Cmd { s32 f0; u8 b4; u8 p[11]; s32 f10; s32 f14; s32 f18; s32 f1c; };
void YS__MEMBER__MEMBER(Mem*) asm("YS__MEMBER__MEMBER");
s32 YS__JUMPER__get_jump_area(Cmd*, Sel*) asm("YS__JUMPER__get_jump_area");
Mem* func_001a8bd0(s32) asm("func_001a8bd0");
void party_slot_get_member_info(Mem*, s32) asm("party_slot_get_member_info");
void party_remove_members_in(Mem, Mem*) asm("party_remove_members_in");
void YS__MAGIC__Reset(void) asm("YS__MAGIC__Reset");
void func_002533e0(s32, const void*) asm("func_002533e0");
void AREA__MapJump(Sel*, u32, s32, s32, s32) asm("AREA__MapJump");
void YS__RECOV__Exec(s32) asm("YS__RECOV__Exec");
void dk__Field__WorldMapStart(s32, u32) asm("dk__Field__WorldMapStart");
void func_0014a138(s32) asm("func_0014a138");
void Tz__CampMenu__Start(s32, s32) asm("Tz__CampMenu__Start");
extern s8 ys_jumper_member_guard asm("ys_jumper_member_guard");
extern Mem ys_jumper_member asm("ys_jumper_member") __attribute__((aligned(4)));
extern s32 D_01c62f98 asm("D_01c62f98");
// Runs a jump point (area exit): moves to the target area, opens the world map
// or the camp menu, and resets party members and magic as needed.
void YS__JUMPER__exec(Cmd* o, u32 a1) asm("YS__JUMPER__exec");
void YS__JUMPER__exec(Cmd* o, u32 a1) {
    Sel s;
    s32 ff = 0xffff;
    s.a = ff; s.b = ff; s.c = ff;
    s.d = ff; s.e = ff; s.f = ff;
    s32 mode = 0;
    if (ys_jumper_member_guard == 0) {
        YS__MEMBER__MEMBER(&ys_jumper_member);
        ys_jumper_member_guard = 1;
    }
    u32 fl = 0;
    s32 t = o->f10;
    if (t >= 0) {
        if (t & 0x4000) fl = (t & ~0x4000) | 0x80000000;
        else fl = t;
    }
    s32 v = YS__JUMPER__get_jump_area(o, &s);
    fl |= a1;
    switch (o->f0) {
    case 4:
        fl = 1;
        if (v) {
            D_01c62f98 = o->b4;
        } else {
            if (D_01c62f98 >= 0) {
                o->b4 = D_01c62f98;
                D_01c62f98 = -1;
            }
            dk__Field__WorldMapStart(o->b4, 0);
        }
        break;
    case 6:
        func_0014a138(0);
        break;
    case 5:
        Tz__CampMenu__Start(15, -1);
        break;
    }
    if (o->f14 >= 0) {
        Mem* m = func_001a8bd0(v ? s.a : -1);
        ys_jumper_member = *m;
        party_slot_get_member_info(m, o->f14);
        Mem* ps = &ys_jumper_member;
        s32 k = o->f1c;
        if (k != 0) {
            s32 a = 0;
            if (k == 1) goto blk;
            if (k == 2) {
                a = 2;
                party_remove_members_in(ys_jumper_member, m);
            blk:
                YS__MAGIC__Reset();
                func_002533e0(a, ps);
            }
            mode = 2;
        }
    }
    if (v) {
        AREA__MapJump(&s, fl, mode, 0, o->f18);
    } else if (o->f18) {
        YS__RECOV__Exec(o->f18);
    }
}
}  // namespace n0019f070

// ---- 0019f2a8 from src/anon/batch_w1965_g.cpp
namespace n0019f2a8 {
struct W1965dV3 { u16 x, y, z; };
struct W1965dItem { u8 a, b, c; W1965dV3 v; };
struct W1965dSrc { s32 type; W1965dItem it; };
static inline void W1965dv3set(W1965dV3* p, s32 v) { p->x = v; p->y = v; p->z = v; }
extern W1965dItem unit_group_map_jump_dest asm("unit_group_map_jump_dest");
s32 func_00181500(s32) asm("func_00181500");
W1965dItem area_jump_target_build(s32, s32) asm("area_jump_target_build");
// Finds the jump area (where a jump action leads) for the given source: checks the jump
// type ids and fills `out` with the target position. Returns nonzero if one is found.
s32 YS__JUMPER__get_jump_area(W1965dSrc* s, W1965dItem* out) asm("YS__JUMPER__get_jump_area");
s32 YS__JUMPER__get_jump_area(W1965dSrc* s, W1965dItem* out)
{
    switch (s->type) {
    case 1:
    case 2:
        *out = s->it;
        break;
    case 3:
        *out = unit_group_map_jump_dest;
        break;
    case 4:
        if (func_00181500(0x1071) && !func_00181500(0x1072)
            && (func_00181500(0x140f) || func_00181500(0x1822) || func_00181500(0x200b))) {
            out->a = 4;
            out->b = 0;
            out->c = 0;
            W1965dv3set(&out->v, 0xffff);
            break;
        }
        if (func_00181500(0x8cd)) goto fail;
        if (func_00181500(0x3834) || func_00181500(0x1c1c)) {
            *out = area_jump_target_build(64, 18);
            break;
        }
        goto fail;
    default:
        goto fail;
    }
    if (func_00181500(0x872)) goto done;
    if (!func_00181500(0x86e)) goto done;
    if (!func_00181500(0x86f)) goto done;
    if (!func_00181500(0x870)) goto done;
    if (func_00181500(0x871)) *out = area_jump_target_build(122, 2);
done:
    return 1;
fail:
    return 0;
}
}  // namespace n0019f2a8

// ---- 0019f480 from src/anon/tiny_auto80.cpp (rewritten without volatile, see 0019ee80)
namespace n0019f480 {
void YS__COLLISION_FLAG__clear(u32* p) asm("_Z25YS__COLLISION_FLAG__clearjjjj");
void YS__COLLISION_FLAG__clear(u32* p) {
    p[0] = 0;
    p[1] = 0;
}
}  // namespace n0019f480

// ---- 0019f490 from src/anon/auto200_999.cpp
namespace n0019f490 {
// Sets collision flag `a1` in a flag word array.
void YS__COLLISION_FLAG__enable(u32 a0, u32 a1) asm("_Z26YS__COLLISION_FLAG__enablejj");
void YS__COLLISION_FLAG__enable(u32 a0, u32 a1) {
    u32 idx = a1 >> 5;
    u32 mask = 1;
    idx <<= 2;
    a1 &= 31;
    a0 += idx;
    mask <<= a1;
    u32 val = *(u32 *)a0;
    *(u32 *)a0 = val | mask;
}
}  // namespace n0019f490

// ---- 0019f4b8 from src/anon/auto200_999.cpp
namespace n0019f4b8 {
// Sets bit `a1` in a bit table that starts one word after `a0`.
void bitset_set_bit_off4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                   u32 a7) asm("_Z19bitset_set_bit_off4jjjjjjjj");
void bitset_set_bit_off4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                   u32 a7) {
    u32 idx = a1 >> 5;
    a0 += 4;
    idx <<= 2;
    a1 &= 31;
    a0 += idx;
    u32 val = *(u32 *)a0;
    u32 mask = 1u << a1;
    val |= mask;
    *(u32 *)a0 = val;
}
}  // namespace n0019f4b8

// ---- 0019f4e8 from src/anon/batch_w1670.cpp
namespace n0019f4e8 {
static inline void bitclr_w1670(u32* p, u32 n) { u32* w = &p[n >> 5]; *w &= ~(1 << (n & 0x1f)); }
void bitpair_clear(u32* p, u32 n) asm("bitpair_clear");
void bitpair_clear(u32* p, u32 n) {
    bitclr_w1670(p, n);
    bitclr_w1670(p + 1, n);
}
}  // namespace n0019f4e8

// ---- 0019f528 from src/anon/auto200_999.cpp
namespace n0019f528 {
u32 bitset_test(u32 a0, u32 a1) asm("_Z11bitset_testjj");
u32 bitset_test(u32 a0, u32 a1) {
    return (((u32 *)a0)[a1 >> 5] & (1 << (a1 & 0x1f))) != 0;
}
}  // namespace n0019f528

// ---- 0019f550 from src/anon/tiny_leaf_more.cpp
namespace n0019f550 {
// Tests bit `a1` in a bit table that starts one word after `a0`.
u32 bitset_test_after_count(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23bitset_test_after_countjjjj");
u32 bitset_test_after_count(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u;
    r15 = (u32)(r5 >> 5);
    r14 = (u32)((s32)0u + (1));
    r15 = (u32)(r15 << 2);
    r5 = (u32)(r5 & 0x001fu);
    r4 = (u32)(r4 + r15);
    r14 = (u32)(r14 << (r5 & 31));
    r2 = *(u32*)((u32)r4 + (s32)(4));
    r2 = (u32)(r2 & r14);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}
}  // namespace n0019f550

// ---- 0019f578 from src/yasui/libys/recomflag.cpp
namespace YS {
// Clears the key of all 8 recommended-command flag entries.
void RECOM_FLAG::clear() {
    u32 a0 = (u32)this;
    u32 t6 = (u32)((s32)a0 + 96);
    do {
        ((RECOM_FLAG_ENTRY*)a0)->key0 = 0u;
        a0 = (u32)((s32)a0 + (12));
    } while ((s32)a0 < (s32)t6);
}
}  // namespace YS (0019f578)

// ---- 0019f5a8 from src/anon/auto200_999.cpp
namespace n0019f5a8 {
// Returns the first empty slot in an 8-entry table of 12-byte records (first word 0), or
// 0 if full.
u32 find_empty_entry12(u32 a0) asm("_Z18find_empty_entry12j");
u32 find_empty_entry12(u32 a0) {
    u32 end = a0 + 96;
    u32 ret = a0;
    do {
        if (*(u32 *)a0 == 0) {
            return ret;
        }
        a0 += 12;
        if ((s32)a0 >= (s32)end) {
            return 0;
        }
        ret = a0;
    } while (1);
}
}  // namespace n0019f5a8

// ---- 0019f5d8 from src/anon/batch_w15.cpp
namespace n0019f5d8 {
struct Pair12 { u32 a; u32 b; u32 c; };
// Finds the entry with the pair (a, b) among 8 entries; null if none.
Pair12* find_entry12_pair(Pair12* e, u32 a, u32 b) asm("find_entry12_pair");
Pair12* find_entry12_pair(Pair12* e, u32 a, u32 b) {
    for (int i = 0; i < 8; i++) {
        if (e[i].a == a && e[i].b == b) return &e[i];
    }
    return 0;
}
}  // namespace n0019f5d8

// ---- 0019f610 from src/anon/auto80_199_queue.cpp
namespace n0019f610 {
// Turns a flag on in the pair flag table: finds the entry for the key pair, or takes an
// empty one and stores the two keys, then sets it on.
void pair_flag_table_set_on(u32 a0, u32 a1, u32 a2) asm("_Z22pair_flag_table_set_onjjj");
void pair_flag_table_set_on(u32 a0, u32 a1, u32 a2) {
    u32 s0 = a0;
    u32 s1 = a1;
    u32 s2 = a2;
    u32 v0;

    v0 = find_entry12_pair(s0);
    if (v0 == 0) {
        v0 = find_empty_entry12(s0);
    }
    ((YS::RECOM_FLAG_ENTRY*)v0)->key0 = s1;
    ((YS::RECOM_FLAG_ENTRY*)v0)->key1 = s2;
    ((YS::RECOM_FLAG_ENTRY*)v0)->on = 1;
}
}  // namespace n0019f610

// ---- 0019f670 from src/anon/auto80_199_queue.cpp
namespace n0019f670 {
// Turns off the reaction command flag for the pair (a1, a2), adding a new entry if
// needed.
void pair_flag_table_set_off(u32 a0, u32 a1, u32 a2) asm("_Z23pair_flag_table_set_offjjj");
void pair_flag_table_set_off(u32 a0, u32 a1, u32 a2) {
    u32 s0 = a0;
    u32 s1 = a1;
    u32 s2 = a2;
    u32 v0;

    v0 = find_entry12_pair(s0);
    if (v0 == 0) {
        v0 = find_empty_entry12(s0);
    }
    ((YS::RECOM_FLAG_ENTRY*)v0)->key0 = s1;
    ((YS::RECOM_FLAG_ENTRY*)v0)->key1 = s2;
    ((YS::RECOM_FLAG_ENTRY*)v0)->on = 0;
}
}  // namespace n0019f670

// ---- 0019f6c8 from src/anon/tiny_auto80_queue.cpp
namespace n0019f6c8 {
u32 find_entry12_pair(...) asm("find_entry12_pair");
// Removes the matching pair entry, if any.
void pair_flag_table_remove(void) asm("_Z22pair_flag_table_removev");
void pair_flag_table_remove(void) {
    u32 entry = find_entry12_pair();
    if (entry != 0u) {
        *(u32*)((u32)entry + (s32)0) = 0u;
    }
}
}  // namespace n0019f6c8

// ---- 0019f6f0 from src/anon/tiny_auto80_queue.cpp
namespace n0019f6f0 {
// Searches an 8-entry table of 12-byte records for one with key `a1`, sub-key `a2` (or
// -1 for any) and a nonzero flag byte. Returns 1 if found.
u32 has_entry12_flag_set(u32 a0, u32 a1, u32 a2) asm("_Z20has_entry12_flag_setjjj");
u32 has_entry12_flag_set(u32 a0, u32 a1, u32 a2) {
    u32 t5 = 0xffffffffu;
    u32 t6 = (u32)((s32)a0 + (96));
    do {
        u32 t7 = *(u32*)((u32)a0 + (s32)(0));
        if (t7 == a1) {
            t7 = *(u32*)((u32)a0 + (s32)(4));
            if (t7 == t5 || t7 == a2) {
                t7 = (u32)(*(u8*)((u32)a0 + (s32)(8)));
                if (t7 != 0u) {
                    return 1u;
                }
            }
        }
        a0 = (u32)((s32)a0 + (12));
    } while ((u32)(((s32)a0 < (s32)t6) ? 1 : 0) != 0u);
    return 0u;
}
}  // namespace n0019f6f0

// ---- 0019f740 from src/anon/batch_w30.cpp
namespace n0019f740 {
struct E19f740 {
    u32 a;
    s32 b;
    u8 c;
};
// Returns whether one of 8 entries matches a key and is not yet flagged.
s32 has_entry12_flag_clear(E19f740* e, u32 a, s32 b) asm("has_entry12_flag_clear");
s32 has_entry12_flag_clear(E19f740* e, u32 a, s32 b) {
    s32 m = -1;
    E19f740* end = e + 8;
    for (; (s32)e < (s32)end; e++) {
        if (e->a == a && (e->b == m || e->b == b) && !e->c) return 1;
    }
    return 0;
}
}  // namespace n0019f740

// ---- 0019f790 from src/anon/tiny_auto80_queue.cpp
namespace n0019f790 {
extern u32 region_data_language asm("region_data_language");
extern u32 msg_place_path_fmt asm("msg_place_path_fmt");
extern u32 D_01c62fb0 asm("D_01c62fb0");
u32 YS__DATABUFF__ReadBar(...) asm("YS__DATABUFF__ReadBar");
u32 sprintf(...) asm("sprintf");
// Loads a message file (.bar) for the game's language.
void func_0019f790() asm("_Z13func_0019f790v");
void func_0019f790() {
    u8 sp[48];
    sprintf(sp, msg_place_path_fmt, region_data_language);
    D_01c62fb0 = YS__DATABUFF__ReadBar(sp);
}
}  // namespace n0019f790

// ---- 0019f7d0 from src/anon/batch_w1785.cpp
namespace n0019f7d0 {
struct Pair32 { u8 a; u8 b; };
extern Pair32 area_current asm("area_current");
extern void* D_01c62fb0 asm("D_01c62fb0");
s8* func_00105ee8(s32) asm("func_00105ee8");
struct Res168 { u32 x0; u32 x4; u32* x8; };
Res168* bar_find_named(void*, s32, s32, s32) asm("bar_find_named");
// Returns a pointer to place entry `idx` of area `id` (current area/place when negative)
// from the area's place table in the loaded BAR file, or 0 if not found.
u32* YS__PLACE__GetElem(s32 idx, s32 id) asm("YS__PLACE__GetElem");
u32* YS__PLACE__GetElem(s32 idx, s32 id)
{
    s32 a = area_current.a;
    if (idx < 0) idx = area_current.b;
    void* h = D_01c62fb0;
    if (id < 0) id = a;
    s8* p = func_00105ee8(id);
    Res168* r = bar_find_named(h, 2, p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24), 0);
    if (r) {
        u32* t = r->x8;
        if (t) return t + idx;
    }
    return 0;
}
}  // namespace n0019f7d0

// ---- 0019f880 from src/anon/tiny_auto80_queue.cpp
namespace n0019f880 {
u32 YS__PLACE__GetElem(...) asm("YS__PLACE__GetElem");
u32 YS__MESSAGE__Get(...) asm("YS__MESSAGE__Get");
// Returns the message text of the current place's name, or 0 when there is none.
u32 func_0019f880() asm("_Z13func_0019f880v");
u32 func_0019f880() {
    u32 elem = YS__PLACE__GetElem();
    if (elem == 0) {
        return 0;
    }
    u32 a0 = *(u16*)elem;
    if (a0 == 0) {
        return 0;
    }
    return YS__MESSAGE__Get(a0);
}
}  // namespace n0019f880

// ---- 0019f8c0 from src/anon/batch_w13.cpp
namespace n0019f8c0 {
u8* YS__PLACE__GetElem(void) asm("YS__PLACE__GetElem");
u8* YS__PLACE__get_elem_data(void) asm("YS__PLACE__get_elem_data");
struct PlaceElemHead { u16 field_0; u16 data_ofs; };  // data_ofs: offset of the element data from the element
// Returns the data of the current place element, or 0.
u8* YS__PLACE__get_elem_data(void) {
    u8* v = YS__PLACE__GetElem();
    if (v) {
        u16 t = ((PlaceElemHead*)v)->data_ofs;
        if (t) return v + t;
    }
    return 0;
}
}  // namespace n0019f8c0

// ---- 0019f8f8 from src/anon/batch_w1753.cpp
// shared by the functions below (was copied into each namespace)
struct W1753Pair;
struct W1753Sub;
struct W1753S1;
struct W1753Pair { u32 a; u32 b; };
struct W1753Sub { u32 w[16]; };
struct W1753S1 { u32 x0; u32 x4; W1753Pair arr[8]; W1753Sub sub; };

namespace n0019f8f8 {
void YS__ATTACK_CHECK__ATTACK_CHECK(W1753Sub*, u32) asm("YS__ATTACK_CHECK__ATTACK_CHECK");
// Sets up an object attack record: owner, attack check and empty hit slots.
void YS__OBJ_ATTACK__OBJ_ATTACK_C2(W1753S1* p, u32 v) asm("YS__OBJ_ATTACK__OBJ_ATTACK_C2");
void YS__OBJ_ATTACK__OBJ_ATTACK_C2(W1753S1* p, u32 v) {
    p->x0 = v;
    p->x4 = 0;
    YS__ATTACK_CHECK__ATTACK_CHECK(&p->sub, v);
    for (int i = 0; i < 8; i++) p->arr[i].b = 0;
}
}  // namespace n0019f8f8

// ---- 0019f950 from src/anon/batch_w1753.cpp
namespace n0019f950 {
void YS__ATTACK_CHECK__ATTACK_CHECK(W1753Sub*, u32) asm("YS__ATTACK_CHECK__ATTACK_CHECK");
// Object attack constructor: sets up the attack check and clears its slots.
void YS__OBJ_ATTACK__OBJ_ATTACK(W1753S1* p, u32 v) asm("YS__OBJ_ATTACK__OBJ_ATTACK");
void YS__OBJ_ATTACK__OBJ_ATTACK(W1753S1* p, u32 v) {
    p->x0 = v;
    p->x4 = 0;
    YS__ATTACK_CHECK__ATTACK_CHECK(&p->sub, v);
    for (int i = 0; i < 8; i++) p->arr[i].b = 0;
}
}  // namespace n0019f950

// ---- 0019f9a8 from src/anon/batch_w48.cpp
namespace n0019f9a8 {
void func_0018f028(void*) asm("func_0018f028");
// Frees the eight attack slots of an object.
void YS__OBJ_ATTACK__clear(u8* o) asm("YS__OBJ_ATTACK__clear");
void YS__OBJ_ATTACK__clear(u8* o) {
    u8* p = o;
    for (s32 i = 7; i >= 0; i--) {
        if (((ObjAttack*)p)->slot[0].obj) {
            func_0018f028(((ObjAttack*)p)->slot[0].obj);
            ((ObjAttack*)p)->slot[0].obj = 0;
        }
        p += 8;
    }
    ((ObjAttack*)o)->field_00 = 0;
}
}  // namespace n0019f9a8

// ---- 0019fa08 from src/anon/tiny_auto80_queue.cpp
namespace n0019fa08 {
// Looks through an object's 8 attack slots for one holding the attack with id `a1` and value `a2`
// and returns that slot; otherwise returns an empty slot (the last one found), or 0.
u32 func_0019fa08(u8* objAttack, u32 a1, u32 a2) asm("_Z13func_0019fa08Phjj");
u32 func_0019fa08(u8* objAttack, u32 a1, u32 a2) {
    u32 c = 0;
    s32 d = 0;
    u32 e;
loop:
    e = (u32)((ObjAttack*)objAttack)->slot[0].obj;
    if (e == 0) {
        c = (u32)&((ObjAttack*)objAttack)->slot[0];
        d = d + 1;
        goto check;
    }
    if (((ObjAttackTarget*)e)->field_c4 != a1) {
        d = d + 1;
        goto check;
    }
    if (((ObjAttackTarget*)e)->field_10 == a2) {
        return (u32)&((ObjAttack*)objAttack)->slot[0];
    }
    d = d + 1;
check:
    if (d < 8) {
        objAttack = objAttack + 8;
        goto loop;
    }
    return c;
}
}  // namespace n0019fa08

// ---- 0019fa58 from src/anon/batch_w2380_nsa.cpp
namespace n0019fa58 {
struct W2380Ctx { u8 pad[0xaa4]; s32 faa4; };
struct W2380Obj { u8 pad[0x14]; u32 f14; u8 pad18[8]; s32 f20; };
struct W2380Ent { u32 f0; W2380Obj* p4; };
struct W2380Mgr { W2380Ctx* p0; s32 f4; };
W2380Ent* func_0019fa08(W2380Mgr*, u32, u32) asm("func_0019fa08");
void func_0018f028(W2380Obj*) asm("func_0018f028");
W2380Obj* func_001050d8(u32) asm("func_001050d8");
void YS__ATTACK_OBJ__ATTACK_OBJ(W2380Obj*, W2380Ctx*, u32, u32, W2380Obj**, s32, u32) asm("YS__ATTACK_OBJ__ATTACK_OBJ");
// Creates (or replaces) the attack object for attack `key` in the object's attack slot
// table, unless the same attack is already there.
void YS__OBJ_ATTACK__create_attack_obj(W2380Mgr* m, u32 key, u32 a2, u32 a3, u32 tag) asm("_Z33YS__OBJ_ATTACK__create_attack_objjjjj");
void YS__OBJ_ATTACK__create_attack_obj(W2380Mgr* m, u32 key, u32 a2, u32 a3, u32 tag) {
    s32 id = tag ? m->f4 : -1;
    W2380Ent* e = func_0019fa08(m, a2, a3);
    if (e->p4) {
        if (e->p4->f14 == key && e->f0 == tag) return;
        func_0018f028(e->p4);
    }
    m->p0->faa4 = 0;
    e->f0 = tag;
    W2380Obj* n = func_001050d8(0x2e0);
    YS__ATTACK_OBJ__ATTACK_OBJ(n, m->p0, a3, key, &e->p4, id, a2);
    e->p4 = n;
    m->f4 = n->f20;
}
}  // namespace n0019fa58

// ---- 0019fb48 from src/anon/tiny_jal_wrappers_flex.cpp
namespace n0019fb48 {
extern "C" u32 YS_ATTACK_CHECK_NewComboGroup(u32, u32, u32, u32) asm("_ZN2YS12ATTACK_CHECK13NewComboGroupEv");
// Starts a new attack combo group for the object.
u32 YS__OBJ_ATTACK__combo_start(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27YS__OBJ_ATTACK__combo_startjjjj");
u32 YS__OBJ_ATTACK__combo_start(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r16 = 0u;
    r16 = r4;
    r2 = YS_ATTACK_CHECK_NewComboGroup(r4, r5, r6, r7);
    *(u32*)((u32)r16 + (s32)(4)) = r2;
    return r2;
}
}  // namespace n0019fb48

