/*
 * System overview: linkonce (inline and template) copies gathered by the linker after the toolchain
 * libraries, one namespace per old matched source.
 * What it holds: constructors, destructors and small helpers of dk sprites, gauges (party, player,
 * friend, enemy, gauge one), FACE, LockOn, COMMAND_ONE and COMMAND_DRAW, the treasure box and
 * treasure event info panels (TREASURE_INFO_BASE assignment), plus party/battle object helpers
 * (YS__PARTY__create_attack_obj, YS__STDOBJ__attack_combo_start, YS::VOICE vtables, kn::Friend).
 * Also: small bar archive helpers (bar_find_nth, bar_count_type, bar_collect_type25_entries).
 * Connections: layouts in harata/libdk/command_draw_obj.h, lockon_obj.h and the yasui/libys object
 * headers.
 */
// Linked unit 0x003197d0: linkonce (template) copies of game code that the linker gathered after the
// toolchain libraries. One namespace per old matched source.
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../global/misc.hpp"
#include "./unit_0014ecb8_structs.hpp"
#include "./unit_003197d0_structs.hpp"


// 003197d0 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n003197d0 {
/*TARGET 003197d0*/
// 0x00316868: definition moved into src/libsupc++/eh_exception.cpp

u32 inner4_vcall_slot0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18inner4_vcall_slot0jjjj");
// 0x00316868: definition moved into src/libsupc++/eh_exception.cpp

u32 inner4_vcall_slot0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r4 = ((DkFwdObj*)r4)->inner_4;
    r15 = ((DkVtObj*)r4)->vt;
    r2 = ((DkVtSlots*)r15)->slot_0;
    r2 = ((u32 (*)(u32, u32, u32, u32))(u32)r2)(r4, r5, r6, r7);
    return r2;
}
}  // namespace n003197d0

// 003197f8 (was src/anon/batch_w9.cpp)
namespace n003197f8 {
/*TARGET 003197f8*/
// 0x00314480: definition moved into src/libgcc/_make_df.c

void inner4_vcall_slot1(DkFwdObj* p) asm("inner4_vcall_slot1");
// 0x00314480: definition moved into src/libgcc/_make_df.c

void inner4_vcall_slot1(DkFwdObj* p) {
    void* o = (void*)p->inner_4;
    (*(void (**)(void*))(*(u8**)o + 4))(o);
}
}  // namespace n003197f8

// 00319820 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00319820 {
/*TARGET 00319820*/
u32 inner4_vcall_slot2(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18inner4_vcall_slot2jjjj");
u32 inner4_vcall_slot2(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r4 = ((DkFwdObj*)r4)->inner_4;
    r15 = ((DkVtObj*)r4)->vt;
    r2 = ((DkVtSlots*)r15)->slot_8;
    r2 = ((u32 (*)(u32, u32, u32, u32))(u32)r2)(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00319820

// 00319848 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00319848 {
/*TARGET 00319848*/
u32 inner4_vcall_slot3(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18inner4_vcall_slot3jjjj");
u32 inner4_vcall_slot3(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r4 = ((DkFwdObj*)r4)->inner_4;
    r15 = ((DkVtObj*)r4)->vt;
    r2 = ((DkVtSlots*)r15)->slot_c;
    r2 = ((u32 (*)(u32, u32, u32, u32))(u32)r2)(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00319848

// 00319870 (was src/anon/batch_w80.cpp)
namespace n00319870 {
void zero_4_words(u8*) asm("zero_4_words");
/*TARGET 00319870*/
// 0x002ed350: definition moved into src/anon/unit_002ecdb0.cpp


void init_18x4_entries(u8* p) asm("init_18x4_entries");
// 0x002ed350: definition moved into src/anon/unit_002ecdb0.cpp


void init_18x4_entries(u8* p) {  // init_18x4_entries
    s32 i;
    u8* q;
    u8* s;
    u32* w;
    for (i = 18, q = p; i != -1; i--, q += 4) {
        q[0] = 0;
        q[1] = 0;
        q[2] = 0;
        q[3] = 0;
    }
    s = p + 76;
    w = (u32*)s;
    for (i = 0; i < 8; i++) w[i] = 0;
    s[287] = 0;
    q = p + 364;
    for (i = 31; i != -1; i--) *q++ = 0;
    p += 396;
    w = (u32*)p;
    for (i = 0; i < 4; i++) w[i] = 0;
    zero_4_words(p + 16);
}
}  // namespace n00319870

// 00319930 (was src/anon/auto80_199_queue.cpp)
namespace n00319930 {
/*TARGET 00319930*/
// 0x003166f0: definition moved into src/libsupc++/eh_catch.cpp

void clear_20words_blocks(u32 a0) asm("_Z20clear_20words_blocksj");
// 0x003166f0: definition moved into src/libsupc++/eh_catch.cpp

void clear_20words_blocks(u32 block) {
    s32 remaining = 19;
    u32 word = block;
    do {
        *(u32*)word = 0u;
        remaining = remaining - 1;
        word = word + 4u;
    } while (remaining >= 0);

    word = block + 80u;
    remaining = 2;
    do {
        *(u32*)word = 0u;
        remaining = remaining - 1;
        word = word + 4u;
    } while (remaining >= 0);

    word = block + 92u;
    remaining = 17;
    do {
        *(u32*)word = 0u;
        remaining = remaining - 1;
        word = word + 4u;
    } while (remaining >= 0);

    word = block + 164u;
    remaining = 8;
    do {
        *(u32*)word = 0u;
        remaining = remaining - 1;
        word = word + 4u;
    } while (remaining >= 0);

    ((Clear319930*)block)->field_c8 = 0u;
    ((Clear319930*)block)->field_cc = 0u;
}
}  // namespace n00319930

// 003199d0 (was src/anon/auto80_199_queue.cpp)
namespace n003199d0 {
// Clears the fields and the trailing blocks of a work record.
/*TARGET 003199d0*/
void clear_fields_and_blocks(u32 block) asm("_Z23clear_fields_and_blocksj");
void clear_fields_and_blocks(u32 block) {
    ((Clear3199d0*)block)->field_0 = 0u;
    s32 remaining = 2;
    ((Clear3199d0*)block)->field_4 = 0u;
    u32 word = block + 16u;
    ((Clear3199d0*)block)->field_8 = 0u;
    ((Clear3199d0*)block)->field_c = 0u;

    do {
        *(u32*)word = 0u;
        remaining = remaining - 1;
        word = word + 4u;
    } while (remaining >= 0);

    word = block + 28u;
    remaining = 2;
    do {
        *(u32*)word = 0u;
        remaining = remaining - 1;
        word = word + 4u;
    } while (remaining >= 0);

    word = block + 40u;
    remaining = 2;
    do {
        *(u32*)word = 0u;
        remaining = remaining - 1;
        word = word + 4u;
    } while (remaining >= 0);

    ((Clear3199d0*)block)->field_34 = 0u;
    ((Clear3199d0*)block)->field_38 = 0u;
    ((Clear3199d0*)block)->field_241 = 0u;
}
}  // namespace n003199d0

// 00319a60 (was src/anon/batch_wcx2.cpp)
namespace n00319a60 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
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
// 002e20d8: moved to src/anon/unit_002e1908.cpp

struct Pr84 { s32 x, y; };
struct St84 {
    s32 a[16]; s32 f64; s32 b[16]; s32 f132; s32 c[3]; s32 d[6]; s32 e[16]; s32 f[16]; s32 g[4];
    s32 f316, f320; Pr84 h[10]; Pr84 k[10]; s16 f484, f486;
};
// Clears all fixed arrays and counters of a 488-byte status block.
/*TARGET 00319a60*/
void clear_fixed_blocks(St84* s) asm("clear_fixed_blocks");
void clear_fixed_blocks(St84* s)
{
    s32 i;
    for (i = 0; i < 16; i++) s->a[i] = 0;
    s->f64 = 0;
    { s32* p = s->b; i = 16; while (i--) *p++ = 0; }
    s->f132 = 0;
    for (i = 0; i < 3; i++) s->c[i] = 0;
    for (i = 0; i < 6; i++) s->d[i] = 0;
    { s32* p = s->e; i = 16; while (i--) *p++ = 0; }
    for (i = 0; i < 16; i++) s->f[i] = 0;
    for (i = 0; i < 4; i++) s->g[i] = 0;
    s->f316 = 0;
    s->f320 = 0;
    { Pr84* p = s->h; i = 10; while (i--) { p->x = 0; p->y = 0; p++; } }
    { Pr84* p = s->k; i = 10; while (i--) { p->x = 0; p->y = 0; p++; } }
    s->f484 = 0;
    s->f486 = 0;
}
}  // namespace n00319a60

// 00319bd0 (was src/anon/batch_w92.cpp)
namespace n00319bd0 {
void clear_18x64_entries(void*) asm("clear_18x64_entries");
struct C319 { u16 a, b, c; };
struct G319 { C319 c[64]; };
struct R319 { u32 w[8]; };
struct P319 { u32 a, b; };
struct S319 {
    u32 f0;
    G319 grid[19];
    R319 rows[19];
    u32 f7908;
    u32 f7912;
    u8 pad[1024];
    P319 pairs[19];
    u32 w9092[7];
    u32 w9120[16];
    u32 pad1[5];
    u32 w9204[16];
    u32 pad2[23];
    u32 f9360;
    P319 tail[10];
};
/*TARGET 00319bd0*/
// constructs the per-map table block (all slots cleared)
void clear_18x64_entries(void* sp) asm("clear_18x64_entries");
// constructs the per-map table block (all slots cleared)
void clear_18x64_entries(void* sp) {  // clear_18x64_entries
    S319* s = (S319*)sp;
    G319* g = s->grid;
    for (s32 n = 18; n != -1; n--) {
        C319* c = g->c;
        for (s32 k = 63; k != -1; k--) {
            c->a = 0;
            c->b = 0;
            c->c = 0;
            c++;
        }
        g++;
    }
    R319* r = s->rows;
    for (s32 n = 18; n != -1; n--) {
        for (s32 i = 0; i < 8; i++) r->w[i] = 0;
        r++;
    }
    s->f7908 = 0;
    s->f7912 = 0;
    P319* p = s->pairs;
    for (s32 n = 18; n != -1; n--) {
        p->a = 0;
        p->b = 0;
        p++;
    }
    for (s32 i = 0; i < 7; i++) s->w9092[i] = 0;
    for (s32 i = 0; i < 16; i++) s->w9120[i] = 0;
    for (s32 i = 0; i < 16; i++) s->w9204[i] = 0;
    s->f9360 = 0;
    P319* q = s->tail;
    for (s32 n = 9; n != -1; n--) {
        q->a = 0;
        q->b = 0;
        q++;
    }
}
}  // namespace n00319bd0

// 00319d20 (was src/anon/tiny_auto80.cpp)
namespace n00319d20 {
/*TARGET 00319d20*/
// 002e9fa8: moved to src/anon/unit_002e9a00.cpp

// 002eeee8: moved to src/anon/unit_002ee8a8.cpp

// 002eefa8: moved to src/anon/unit_002ee8a8.cpp

void zero_two_words(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z14zero_two_wordsjjjj");
// 002e9fa8: moved to src/anon/unit_002e9a00.cpp

// 002eeee8: moved to src/anon/unit_002ee8a8.cpp

// 002eefa8: moved to src/anon/unit_002ee8a8.cpp

void zero_two_words(u32 wordPairArg, u32 a1, u32 a2, u32 a3) {  // zero_two_words
    u32 wordPair = wordPairArg, r5 = a1, r6 = a2, r7 = a3;
    ((DkWordPair*)wordPair)->field_0 = 0u;
    ((DkWordPair*)wordPair)->field_4 = 0u;
}
}  // namespace n00319d20

// 00319d30 (was src/anon/tiny_auto80_queue.cpp)
namespace n00319d30 {
/*TARGET 00319d30*/
void zero_4_words(u32* word) asm("_Z12zero_4_wordsPj");
void zero_4_words(u32* word) {
    s32 remaining = 3;
    do {
        *word = 0;
        remaining -= 1;
        word += 1;
    } while (remaining >= 0);
}
}  // namespace n00319d30

// 00319d58 (was src/anon/tiny_leaf.cpp)
namespace n00319d58 {
/*TARGET 00319d58*/
// 0x002f1ac8: definition moved into src/anon/unit_002f1a68.cpp

void store_zero_byte(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z15store_zero_bytejjjj");
// 0x002f1ac8: definition moved into src/anon/unit_002f1a68.cpp

void store_zero_byte(u32 a0, u32 a1, u32 a2, u32 a3) {  // store_zero_byte
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3;
    *(u8*)((u32)r4 + (s32)(0)) = (u8)0u;
}
}  // namespace n00319d58

// 00319d60 (gap)
namespace n00319d60 {
/*TARGET 00319d60*/
void func_00319d60(u8* p) asm("func_00319d60");
void func_00319d60(u8* p) { ((DkWord10*)p)->field_10 = 0; }
}  // namespace n00319d60

// 00319d68 (was src/anon/batch_w57.cpp)
namespace n00319d68 {
extern void (**crt_dtors_ptr)() asm("crt_dtors_ptr");
struct E16 { u8 d[16]; ~E16() {} };
// 0x002bd788: definition moved into src/anon/unit_002bc978.cpp

// Destructor: tear down the layered members and chain to the base.
void YS__VOICE_IOP__dtor(void*) asm("YS__VOICE_IOP__dtor");
void YS__OBJ_ATTACK__clear(void*) asm("YS__OBJ_ATTACK__clear");
// array8_free_slots
void YS__ATTACK_CHECK__dtor(void*) asm("YS__ATTACK_CHECK__dtor");
void big_obj_dtor(void*) asm("big_obj_dtor");
// big_obj_dtor
extern u8 kn_friend_vtable asm("kn_friend_vtable");
extern u8 ys_party_vtable asm("ys_party_vtable");
extern u8 ys_btlobj_vtable asm("ys_btlobj_vtable");
struct G0 { u8* t; ~G0() { big_obj_dtor(t); } };
struct G1 { u8* t; ~G1() { *(void**)t = &ys_btlobj_vtable; YS__OBJ_ATTACK__clear(t + 2568); YS__ATTACK_CHECK__dtor(t + 2640); } };
struct G2 { u8* t; ~G2() { *(void**)t = &ys_party_vtable; YS__VOICE_IOP__dtor(t + 2824); } };
struct B319 {
    void* vt;
    ~B319() {
        G0 g0 = { (u8*)this };
        G1 g1 = { (u8*)this };
        G2 g2 = { (u8*)this };
    }
};
struct C319 : B319 {
    u8 p[3184 - 4];
    E16 arr[6];
    ~C319() { vt = &kn_friend_vtable; }
};
/*TARGET 00319d68*/
void kn__Friend__dtor(C319* t) asm("kn__Friend__dtor");
void kn__Friend__dtor(C319* t) { t->~C319(); }
}  // namespace n00319d68

// 00319df8 (was src/anon/batch_w1566.cpp)
namespace n00319df8 {
struct W1566E16 { u32 w[4]; };
extern u8 kn_friend_vtable[] asm("kn_friend_vtable");
extern u8 ys_party_vtable[] asm("ys_party_vtable");
extern u8 ys_btlobj_vtable[] asm("ys_btlobj_vtable");
void YS__VOICE_IOP__dtor(void*) asm("YS__VOICE_IOP__dtor");
void YS__OBJ_ATTACK__clear(void*) asm("YS__OBJ_ATTACK__clear");
void YS__ATTACK_CHECK__dtor(void*) asm("YS__ATTACK_CHECK__dtor");
void big_obj_dtor(void*) asm("big_obj_dtor");
void func_00105110(void*) asm("func_00105110");
/*TARGET 00319df8*/
// 002e98f0: static initialiser, now made by gcc in src/sugi/flare.cpp

// deleting destructor: three vtable levels, member array of 16-byte objects, then operator delete
void kn__Friend__dtor_delete(u8* p) asm("kn__Friend__dtor_delete");
// 002e98f0: static initialiser, now made by gcc in src/sugi/flare.cpp

// deleting destructor: three vtable levels, member array of 16-byte objects, then operator delete
void kn__Friend__dtor_delete(u8* p) {
    *(void**)p = kn_friend_vtable;
    if ((W1566E16*)(p + 3184)) {
        W1566E16* e = (W1566E16*)(p + 3280);
        for (;;) { if ((W1566E16*)(p + 3184) == e) break; e--; }
    }
    *(void**)p = ys_party_vtable;
    YS__VOICE_IOP__dtor(p + 2824);
    *(void**)p = ys_btlobj_vtable;
    YS__OBJ_ATTACK__clear(p + 2568);
    YS__ATTACK_CHECK__dtor(p + 2640);
    big_obj_dtor(p);
    func_00105110(p);
}
}  // namespace n00319df8

// 00319e90 (was src/anon/batch_w2372_nsa.cpp)
namespace n00319e90 {
// 128-bit block copied with lq/sq (EE quadword move).
struct Q_w2372 {
    u32 w[4];
    Q_w2372& operator=(const Q_w2372& o) {
        asm volatile("lq $8,0(%1)\n\tsq $8,0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct Rec96_w2372 { u16 h0, h1, h2, h3; f32 f0, f1; };
struct Rec120_w2372 { u32 a, b; f32 c; };
struct Rec_w2372 {
    Q_w2372 q0, q1, q2, q3, q4, q5;
    Rec96_w2372 r96;
    u32 x, y;
    Rec120_w2372 r120;
};
#define R96(p) (&(p)->r96)
#define R120(p) (&(p)->r120)
/*TARGET 00319e90*/
// Copies one 132-byte record: six quadwords, then the scalar tail group by group.
void func_00319e90(Rec_w2372* d, Rec_w2372* s) asm("func_00319e90");
// Copies one 132-byte record: six quadwords, then the scalar tail group by group.
void func_00319e90(Rec_w2372* d, Rec_w2372* s) {
    d->q0 = s->q0; d->q1 = s->q1; d->q2 = s->q2; d->q3 = s->q3; d->q4 = s->q4; d->q5 = s->q5;
    {
        u16 h0 = R96(s)->h0, h1 = R96(s)->h1, h2 = R96(s)->h2, h3 = R96(s)->h3;
        f32 f0 = R96(s)->f0, f1 = R96(s)->f1;
        R96(d)->f0 = f0; R96(d)->h0 = h0; R96(d)->h1 = h1; R96(d)->h2 = h2; R96(d)->h3 = h3; R96(d)->f1 = f1;
    }
    *(u32*)&d->x = *(u32*)&s->x;
    *(u32*)&d->y = *(u32*)&s->y;
    R120(d)->a = R120(s)->a; R120(d)->b = R120(s)->b; R120(d)->c = R120(s)->c;
}
}  // namespace n00319e90

// 00319f48 (gap; copy of 0x00105a10, was src/common/unit_00319f48.cpp)
namespace n00319f48 {
/*TARGET 00319f48*/
void func_00319f48(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_00319f48");
void func_00319f48(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n00319f48

// 00319f50 (gap; copy of 0x0010f908, was src/anon/unit_0010f338.cpp)
namespace n00319f50 {
/*TARGET 00319f50*/
// 00292540: moved to src/anon/unit_00290f78.cpp
void func_00319f50(u8* p) asm("func_00319f50");
/*TARGET 00319f50*/
// 00292540: moved to src/anon/unit_00290f78.cpp
void func_00319f50(u8* p) asm("func_00319f50");
// 00292540: moved to src/anon/unit_00290f78.cpp
void func_00319f50(u8* p) { ((Flags10c*)p)->flags_10c |= 0x300; }
}  // namespace n00319f50

// 00319f60 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00319f60 {
u32 YS__OBJ__show_shadow(u32, u32, u32, u32) asm("_Z20YS__OBJ__show_shadowjjjj");
/*TARGET 00319f60*/
u32 obj_show_clear_flag100(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22obj_show_clear_flag100jjjj");
u32 obj_show_clear_flag100(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r13, r14;
    r13 = (u32)((s32)0u + (-257));
    r14 = ((Flags10c*)r4)->flags_10c;
    r14 = (u32)(r14 & r13);
    ((Flags10c*)r4)->flags_10c = r14;
    return YS__OBJ__show_shadow(r4, r5, r6, r7);
}
}  // namespace n00319f60

// 00319f88 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00319f88 {
extern u8 ys_voice_iop_vtable asm("ys_voice_iop_vtable");
// 0x001a9798: definition moved into src/anon/unit_001a9130.cpp

u32 YS__VOICE__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20YS__VOICE__dtor_basejjjj");
/*TARGET 00319f88*/
u32 YS__VOICE_IOP__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19YS__VOICE_IOP__dtorjjjj");
u32 YS__VOICE_IOP__dtor(u32 vtObjArg, u32 a1, u32 a2, u32 a3) {
    u32 vtObj = vtObjArg, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&ys_voice_iop_vtable;
    ((DkVtObj*)vtObj)->vt = r15;
    u32 (*fp_call4_001b0188)(u32, u32, u32, u32) = YS__VOICE__dtor_base;
    r2 = fp_call4_001b0188(vtObj, r5, r6, r7);
    return r2;
}
}  // namespace n00319f88

// 00319fb0 (was src/anon/auto200_999.cpp)
namespace n00319fb0 {
void YS__VOICE__dtor_base(u32) asm("_Z20YS__VOICE__dtor_basej");
void YS__SINGLETON_SE__dtor(u32) asm("_Z22YS__SINGLETON_SE__dtorj");
void YS__OBJ__dtor_base(u32) asm("_Z18YS__OBJ__dtor_basej");
extern u32 ys_stdobj_vtable asm("ys_stdobj_vtable");
extern u32 ys_voice_ee_vtable asm("ys_voice_ee_vtable");
static inline u32 addr_D_003503e0() { return (u32)&ys_stdobj_vtable; }
static inline u32 addr_D_00350e48() { return (u32)&ys_voice_ee_vtable; }
// Destructor body of a large object: destroys its two sound entries, its voice and the
// base object (does not free the memory).
/*TARGET 00319fb0*/
void big_obj_dtor(u32 self) asm("_Z12big_obj_dtorj");
void big_obj_dtor(u32 self) {  // big_obj_dtor
    u32 voiceOwner = self;
    ((YsVoiceOwner*)voiceOwner)->vt = addr_D_003503e0();

    if (voiceOwner != (u32)-2524) {
        u32 node = voiceOwner + 2548;
        u32 listHead = voiceOwner + 2524;
        do {
            if (listHead == node) {
                break;
            }
            node -= 12;
            YS__SINGLETON_SE__dtor(node);  // list_free_nodes
        } while (1);
    }

    ((YsVoiceOwner*)voiceOwner)->vt_9bc = addr_D_00350e48();
    YS__VOICE__dtor_base(voiceOwner + 2492);
    YS__OBJ__dtor_base(voiceOwner);
    u32 t = voiceOwner;
    (void)t;
}
}  // namespace n00319fb0

// 0031a030 (was src/anon/tiny_wrappers_more.cpp)
namespace n0031a030 {
u32 YS__OBJ_ATTACK__create_attack_obj(u32, u32, u32, u32) asm("_Z33YS__OBJ_ATTACK__create_attack_objjjjj");
/*TARGET 0031a030*/
// 0x002f8b18: definition moved into src/newlib/libm/wf_log.c

u32 YS__PARTY__create_attack_obj(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z28YS__PARTY__create_attack_objjjjj");
// 0x002f8b18: definition moved into src/newlib/libm/wf_log.c

u32 YS__PARTY__create_attack_obj(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__OBJ_ATTACK__create_attack_obj(((u32)(a0) + 2568u), a1, a2, a3);
}
}  // namespace n0031a030

// 0031a048 (was src/anon/tiny_wrappers_more.cpp)
namespace n0031a048 {
u32 YS__OBJ_ATTACK__combo_start(u32, u32, u32, u32) asm("_Z27YS__OBJ_ATTACK__combo_startjjjj");
/*TARGET 0031a048*/
u32 YS__STDOBJ__attack_combo_start(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z30YS__STDOBJ__attack_combo_startjjjj");
u32 YS__STDOBJ__attack_combo_start(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__OBJ_ATTACK__combo_start(((u32)(a0) + 2568u), a1, a2, a3);
}
}  // namespace n0031a048

// 0031a060 (was src/anon/misc_3.cpp)
namespace n0031a060 {
/*TARGET 0031a060*/
// 0x003191e8: definition moved into src/libgcc/unwind-dw2.c

void func_0031a060(void* self) asm("_Z13func_0031a060Pv");
// 0x003191e8: definition moved into src/libgcc/unwind-dw2.c

void func_0031a060(void* self) {}
}  // namespace n0031a060

// 0031a068 (was src/anon/batch_w264.cpp)
namespace n0031a068 {
typedef unsigned int w264_u128 __attribute__((mode(TI)));
struct W264A52 { u32 w[13]; };
struct W264V192 { w264_u128 q[12]; };
struct W264D144 { u64 d[18]; } __attribute__((aligned(16)));
struct W264Blk {
    u32 vt;
    W264A52 a;
    u32 b;
    u32 c;
    W264V192 m;
    W264D144 n;
    u8 e;
    u32 f;
    u32 g;
};
/*TARGET 0031a068*/
// Colour/offset animation steps: four channel values from one curve, then per-channel deltas
// added onto the target (or a scratch sink). The memory barriers and pre-loaded next arguments
// reproduce the original's non-strict-aliasing ordering.

// Member-wise copy (skips the word at 0); the 16-byte rows copy as alias-set-0 block moves.
W264Blk* memcpy_unaligned(W264Blk* d, W264Blk* s) asm("memcpy_unaligned");
// Colour/offset animation steps: four channel values from one curve, then per-channel deltas
// added onto the target (or a scratch sink). The memory barriers and pre-loaded next arguments
// reproduce the original's non-strict-aliasing ordering.

// Member-wise copy (skips the word at 0); the 16-byte rows copy as alias-set-0 block moves.
W264Blk* memcpy_unaligned(W264Blk* d, W264Blk* s)
{
    d->a = s->a;
    d->b = s->b;
    d->c = s->c;
    __builtin_memcpy(&d->m.q[0], &s->m.q[0], 16);
    __builtin_memcpy(&d->m.q[1], &s->m.q[1], 16);
    __builtin_memcpy(&d->m.q[2], &s->m.q[2], 16);
    __builtin_memcpy(&d->m.q[3], &s->m.q[3], 16);
    __builtin_memcpy(&d->m.q[4], &s->m.q[4], 16);
    __builtin_memcpy(&d->m.q[5], &s->m.q[5], 16);
    __builtin_memcpy(&d->m.q[6], &s->m.q[6], 16);
    __builtin_memcpy(&d->m.q[7], &s->m.q[7], 16);
    __builtin_memcpy(&d->m.q[8], &s->m.q[8], 16);
    __builtin_memcpy(&d->m.q[9], &s->m.q[9], 16);
    __builtin_memcpy(&d->m.q[10], &s->m.q[10], 16);
    __builtin_memcpy(&d->m.q[11], &s->m.q[11], 16);
    d->n = s->n;
    d->e = s->e;
    d->f = s->f;
    d->g = s->g;
    return d;
}
}  // namespace n0031a068

// 0031a1a0 (was src/anon/batch_w81.cpp)
namespace n0031a1a0 {
// 0x002f1670: definition moved into src/anon/unit_002f12b0.cpp

// --- 0031a1a0: assignment operator (base fields, member at 24 via its operator=, tail fields)
struct Pr31a { u32 x, y; };
struct Obj31a {
    u32 vt;
    u32 a, b, c;
    Pr31a d;
    u8 sub[344];
    u32 f, g, h, i;
    f32 j;
    u32 k, l, m, n;
    u8 p, q;
};
void dk__TREASURE_INFO_BASE__operator_assign(u8*, u8*) asm("dk__TREASURE_INFO_BASE__operator_assign");
// Assignment operator of a treasure record: copies all fields, including the treasure
// info base part.
/*TARGET 0031a1a0*/
Obj31a* treasure_record_operator_assign(Obj31a* d, Obj31a* s) asm("treasure_record_operator_assign");
Obj31a* treasure_record_operator_assign(Obj31a* d, Obj31a* s) {
    *(u32*)&d->a = *(u32*)&s->a;
    *(u32*)&d->b = *(u32*)&s->b;
    *(u32*)&d->c = *(u32*)&s->c;
    d->d.x = s->d.x;
    d->d.y = s->d.y;
    dk__TREASURE_INFO_BASE__operator_assign(d->sub, s->sub);
    d->f = s->f;
    d->g = s->g;
    d->h = s->h;
    d->i = s->i;
    d->j = s->j;
    d->k = s->k;
    d->l = s->l;
    d->m = s->m;
    d->n = s->n;
    d->p = s->p;
    d->q = s->q;
    return d;
}
}  // namespace n0031a1a0

// 0031a260 (was src/anon/tiny_auto80_queue.cpp)
namespace n0031a260 {
void dk__Obj2D__DoubleSuicideOn(...) asm("dk__Obj2D__DoubleSuicideOn");
// Sets the sprite's parent and calls DoubleSuicideOn; if the parent is still set, clears
// parent_seq and calls it again, repeating with parent 0 while parent_seq comes back non-zero.
/*TARGET 0031a260*/
void dk_sprite_set_parent(u8* s0, u32 a1) asm("dk_sprite_set_parent");
void dk_sprite_set_parent(u8* sprite, u32 parent) {
    while (1) {
        ((DkSprite*)sprite)->parent = parent;
        dk__Obj2D__DoubleSuicideOn((u32)sprite);
        if (((DkSprite*)sprite)->parent == 0) {
            break;
        }
        ((DkSprite*)sprite)->parent_seq = 0;
        dk__Obj2D__DoubleSuicideOn((u32)sprite);
        if (((DkSprite*)sprite)->parent_seq == 0) {
            break;
        }
        parent = 0;
    }
}
}  // namespace n0031a260

// 0031a2b0 (was src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n0031a2b0 {
u32 func_00239870(u32, u32, u32, u32) asm("_Z13func_00239870jjjj");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
/*TARGET 0031a2b0*/
// 0x002f7fe8: definition moved into src/sdk/libcdvd_002f77b0.c

u32 dk__SpriteMessage__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23dk__SpriteMessage__dtorjjjj");
// 0x002f7fe8: definition moved into src/sdk/libcdvd_002f77b0.c

u32 dk__SpriteMessage__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    ((DkVtObj*)r16)->vt = r15;
    r4 = (u32)((s32)r4 + (24));
    r2 = func_00239870(r4, r5, r6, r7);
    r15 = (u32)&dk_obj2d_vtable;
    ((DkVtObj*)r16)->vt = r15;
    return r2;
}
}  // namespace n0031a2b0

// 0031a2f0 (was src/anon/auto200_999.cpp)
namespace n0031a2f0 {
void func_00239870(u32) asm("_Z13func_00239870j");
typedef void (*Fn_00322908)(u32, u32);
extern u32 dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
static inline u32 addr_D_00347e60() { return (u32)&dk_sprite_vtable; }
static inline u32 addr_D_00347f98() { return (u32)&dk_obj2d_vtable; }
/*TARGET 0031a2f0*/
// 0x002d0ef0: definition moved into src/anon/unit_002cf260.cpp

void dk__SpriteMessage__dtor_delete(u32 self) asm("_Z30dk__SpriteMessage__dtor_deletej");
// 0x002d0ef0: definition moved into src/anon/unit_002cf260.cpp

void dk__SpriteMessage__dtor_delete(u32 self) {
    u32 s16 = self;
    *(u32 *)s16 = addr_D_00347e60();
    func_00239870(s16 + 24);
    *(u32 *)s16 = addr_D_00347f98();
    DkAllocHolder* t = (DkAllocHolder*)dk_obj2d_heap;
    u32 obj = (u32)t->allocator;
    Fn_00322908 fn = (Fn_00322908)((DkVtSlots*)((DkVtObj*)obj)->vt)->slot_4;
    fn(obj, s16);
}
}  // namespace n0031a2f0

// 0031a350 (was src/anon/batch_w65.cpp)
namespace n0031a350 {
void func_0031a838(void*) asm("func_0031a838");
// 002e9610: moved to src/sugi/flare.cpp

// 002ee730: moved to src/menu/tutorial_widget.cpp

extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_treasure_box_info_vtable[] asm("dk_treasure_box_info_vtable");
extern u8 dk_sprite_image_vtable[] asm("dk_sprite_image_vtable");
void func_00239700(void*) asm("func_00239700");
void func_002361a0(void*) asm("func_002361a0");
// Treasure box info window constructor: sets up its sprites and image with their
// vtables.
/*TARGET 0031a350*/
void dk__TREASURE_BOX_INFO__ctor(u32* p) asm("dk__TREASURE_BOX_INFO__ctor");
void dk__TREASURE_BOX_INFO__ctor(u32* p) {
    p[0] = (u32)dk_obj2d_vtable;
    func_0031a838(p + 3);
    p[0] = (u32)dk_sprite_vtable;
    func_00239700(p + 6);
    p[102] = 0;
    p[115] = 0;
    p[0] = (u32)dk_treasure_box_info_vtable;
    p[112] = (u32)dk_sprite_image_vtable;
    func_002361a0(p + 120);
    p[224] = (u32)dk_sprite_vtable;
    p[227] = 0;
    func_00239700(p + 230);
}
}  // namespace n0031a350

// 0031a3d8 (was src/anon/batch_w56.cpp)
namespace n0031a3d8 {
// Local type whose non-trivial destructor keeps gcc from emitting a sibling call.
struct NoTail { ~NoTail() {} };
// 0x00313f40: definition moved into src/libgcc/_mul_df.c

// 0031a3d8 / 0031c248: destructor bodies (vtable resets, member and base teardown)
extern u8 dk_treasure_box_info_vtable[] asm("dk_treasure_box_info_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 dk_sprite_image_vtable[] asm("dk_sprite_image_vtable");
void func_00239870(void*) asm("func_00239870");
void func_002361d0(void*) asm("func_002361d0");
void dk__Obj2D__dtor_base(void*) asm("dk__Obj2D__dtor_base");
// Treasure box info window destructor: destroys its sprite parts.
/*TARGET 0031a3d8*/
void dk__TREASURE_BOX_INFO__dtor(u8* p) asm("dk__TREASURE_BOX_INFO__dtor");
void dk__TREASURE_BOX_INFO__dtor(u8* p)
{
    NoTail g;
    ((DkTreasureInfo*)p)->vt = dk_treasure_box_info_vtable;
    ((DkTreasureInfo*)p)->vt_380 = dk_sprite_vtable;
    func_00239870(((DkTreasureInfo*)p)->sub_398);
    ((DkTreasureInfo*)p)->vt_380 = dk_obj2d_vtable;
    ((DkTreasureInfo*)p)->m1c0.vt = dk_sprite_image_vtable;
    func_002361d0(((DkTreasureInfo*)p)->m1c0.sub_20);
    ((DkTreasureInfo*)p)->m1c0.vt = dk_obj2d_vtable;
    ((DkTreasureInfo*)p)->vt = dk_sprite_vtable;
    func_00239870(((DkTreasureInfo*)p)->sub_18);
    dk__Obj2D__dtor_base(p);
}
}  // namespace n0031a3d8

// 0031a460 (was src/anon/batch_wcx.cpp)
namespace n0031a460 {
extern u8 dk_treasure_box_info_vtable[] asm("dk_treasure_box_info_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_sprite_image_vtable[] asm("dk_sprite_image_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u32 dk_obj2d_heap asm("dk_obj2d_heap");
void func_00239870(u8*) asm("func_00239870");
void func_002361d0(u8*) asm("func_002361d0");
void dk__Obj2D__dtor_base(u8*) asm("dk__Obj2D__dtor_base");
typedef void (*FreeFn)(u8*, u8*);
// Deleting destructor of the treasure box info window: destroys its sprite parts and
// frees it.
/*TARGET 0031a460*/
void dk__TREASURE_BOX_INFO__dtor_delete(u8* p) asm("dk__TREASURE_BOX_INFO__dtor_delete");
void dk__TREASURE_BOX_INFO__dtor_delete(u8* p)
{
    ((DkTreasureInfo*)p)->vt = dk_treasure_box_info_vtable;
    ((DkTreasureInfo*)p)->vt_380 = dk_sprite_vtable;
    func_00239870(((DkTreasureInfo*)p)->sub_398);
    ((DkTreasureInfo*)p)->vt_380 = dk_obj2d_vtable;
    ((DkTreasureInfo*)p)->m1c0.vt = dk_sprite_image_vtable;
    func_002361d0(((DkTreasureInfo*)p)->m1c0.sub_20);
    ((DkTreasureInfo*)p)->m1c0.vt = dk_obj2d_vtable;
    ((DkTreasureInfo*)p)->vt = dk_sprite_vtable;
    func_00239870(((DkTreasureInfo*)p)->sub_18);
    dk__Obj2D__dtor_base(p);
    u8* al = ((DkAllocHolder*)dk_obj2d_heap)->allocator;
    ((FreeFn)((DkVtSlots*)((DkVtObj*)al)->vt)->slot_4)(al, p);
}
}  // namespace n0031a460

// 0031a508 (was src/anon/batch_w11.cpp)
namespace n0031a508 {
// 0x002f1a80: definition moved into src/anon/unit_002f1a68.cpp

extern u32 dk_sprite_vtable asm("dk_sprite_vtable");
void func_00239870(void*) asm("func_00239870");
u8 dk__Obj2D__dtor_base(void*) asm("dk__Obj2D__dtor_base");
/*TARGET 0031a508*/
s32 dk__TREASURE_PRIZE_INFO__dtor(u8* p) asm("dk__TREASURE_PRIZE_INFO__dtor");
s32 dk__TREASURE_PRIZE_INFO__dtor(u8* p) {
    *(void**)p = &dk_sprite_vtable;
    func_00239870(p + 24);
    return dk__Obj2D__dtor_base(p);
}
}  // namespace n0031a508

// 0031a548 (was src/anon/batch_w24.cpp)
namespace n0031a548 {
// 0x00316d18: definition moved into src/newlib/libc/fputs.c

struct VObj { void** vt; };
struct Mgr20 { u8 _0[20]; VObj* o; };
extern Mgr20* D_00347f80m asm("dk_obj2d_heap");
extern void* dk_sprite_vtable[] asm("dk_sprite_vtable");
void func_00239870(u8*) asm("func_00239870");
void dk__Obj2D__dtor_base(u8*) asm("dk__Obj2D__dtor_base");
/*TARGET 0031a548*/
void dk__TREASURE_PRIZE_INFO__dtor_delete(u8* p) asm("dk__TREASURE_PRIZE_INFO__dtor_delete");
void dk__TREASURE_PRIZE_INFO__dtor_delete(u8* p) {
    *(void**)p = dk_sprite_vtable;
    func_00239870(p + 24);
    dk__Obj2D__dtor_base(p);
    VObj* o = D_00347f80m->o;
    ((void (*)(VObj*, u8*))o->vt[1])(o, p);
}
}  // namespace n0031a548

// 0031a5a0 (was src/anon/batch_w57.cpp)
namespace n0031a5a0 {
struct NoTail { ~NoTail() {} };
extern void (**crt_dtors_ptr)() asm("crt_dtors_ptr");
void func_00239870(void*) asm("func_00239870");
void func_002361d0(void*) asm("func_002361d0");
void dk__Obj2D__dtor_base(void*) asm("dk__Obj2D__dtor_base");
extern u8 dk_treasure_event_info_vtable asm("dk_treasure_event_info_vtable");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
extern u8 dk_sprite_image_vtable asm("dk_sprite_image_vtable");
// Treasure event info window destructor: destroys its sprites and image back to the 2D
// base object.
/*TARGET 0031a5a0*/
void dk__TREASURE_EVENT_INFO__dtor(u8* t) asm("dk__TREASURE_EVENT_INFO__dtor");
void dk__TREASURE_EVENT_INFO__dtor(u8* t) {
    NoTail g;
    ((DkTreasureInfo*)t)->vt = &dk_treasure_event_info_vtable;
    ((DkTreasureInfo*)t)->vt_380 = &dk_sprite_vtable;
    func_00239870(((DkTreasureInfo*)t)->sub_398);
    ((DkTreasureInfo*)t)->vt_380 = &dk_obj2d_vtable;
    ((DkTreasureInfo*)t)->m1c0.vt = &dk_sprite_image_vtable;
    func_002361d0(((DkTreasureInfo*)t)->m1c0.sub_20);
    ((DkTreasureInfo*)t)->m1c0.vt = &dk_obj2d_vtable;
    ((DkTreasureInfo*)t)->vt = &dk_sprite_vtable;
    func_00239870(((DkTreasureInfo*)t)->sub_18);
    dk__Obj2D__dtor_base(t);
}
}  // namespace n0031a5a0

// 0031a628 (was src/anon/batch_wcx.cpp)
namespace n0031a628 {
typedef void (*FreeFn)(u8*, u8*);
extern u8 dk_treasure_event_info_vtable[] asm("dk_treasure_event_info_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_sprite_image_vtable[] asm("dk_sprite_image_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u32 dk_obj2d_heap asm("dk_obj2d_heap");
void func_00239870(u8*) asm("func_00239870");
void func_002361d0(u8*) asm("func_002361d0");
void dk__Obj2D__dtor_base(u8*) asm("dk__Obj2D__dtor_base");
// Deleting destructor of the treasure event info window: destroys its sprite parts and
// frees it.
/*TARGET 0031a628*/
void dk__TREASURE_EVENT_INFO__dtor_delete(u8* p) asm("dk__TREASURE_EVENT_INFO__dtor_delete");
void dk__TREASURE_EVENT_INFO__dtor_delete(u8* p)
{
    ((DkTreasureInfo*)p)->vt = dk_treasure_event_info_vtable;
    ((DkTreasureInfo*)p)->vt_380 = dk_sprite_vtable;
    func_00239870(((DkTreasureInfo*)p)->sub_398);
    ((DkTreasureInfo*)p)->vt_380 = dk_obj2d_vtable;
    ((DkTreasureInfo*)p)->m1c0.vt = dk_sprite_image_vtable;
    func_002361d0(((DkTreasureInfo*)p)->m1c0.sub_20);
    ((DkTreasureInfo*)p)->m1c0.vt = dk_obj2d_vtable;
    ((DkTreasureInfo*)p)->vt = dk_sprite_vtable;
    func_00239870(((DkTreasureInfo*)p)->sub_18);
    dk__Obj2D__dtor_base(p);
    u8* al = ((DkAllocHolder*)dk_obj2d_heap)->allocator;
    ((FreeFn)((DkVtSlots*)((DkVtObj*)al)->vt)->slot_4)(al, p);
}
}  // namespace n0031a628

// 0031a6d0 (was src/anon/batch_wcx2.cpp)
namespace n0031a6d0 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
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
// 0x00131e80: definition moved into src/anon/unit_00131418.cpp

// --------------------
struct A31a6d0 { u8 b[476]; };
struct B31a6d0 { u8 b[1328]; };
void dk__TREASURE_PRIZE_INFO__dtor(A31a6d0*) asm("dk__TREASURE_PRIZE_INFO__dtor");
void dk__TREASURE_BOX_INFO__dtor(B31a6d0*) asm("dk__TREASURE_BOX_INFO__dtor");
struct SB31a6d0 { u8 pad[16]; B31a6d0 b[8]; };
struct SA31a6d0 { u8 pad[8]; A31a6d0 a[16]; };
struct O31a6d0 { u32 vt; u8 pad[44]; SB31a6d0 sb; u8 pad2[4]; SA31a6d0 sa; };
static inline __attribute__((always_inline)) void DelA31a6d0(SA31a6d0* s)
{
    if (s->a != 0) {
        A31a6d0* p = s->a + 16;
        A31a6d0* b = s->a;
        for (;;) {
            if (b == p) break;
            --p;
            dk__TREASURE_PRIZE_INFO__dtor(p);
        }
    }
}
static inline __attribute__((always_inline)) void DelB31a6d0(SB31a6d0* s)
{
    if (s->b != 0) {
        B31a6d0* p = s->b + 8;
        B31a6d0* b = s->b;
        for (;;) {
            if (b == p) break;
            --p;
            dk__TREASURE_BOX_INFO__dtor(p);
        }
    }
}
struct AL31a6d0;
struct ALV31a6d0 { void* f0; void (*free)(AL31a6d0*, void*); };
struct AL31a6d0 { ALV31a6d0* vt; };
union G31a6d0 { u8* p; u32 u; };
extern G31a6d0 D_00347f80_31a6d0 asm("dk_obj2d_heap");
extern u8 D_00347d70_31a6d0[] asm("dk_treasure_info_vtable");
extern u8 D_00347f98_31a6d0[] asm("dk_obj2d_vtable");
// Treasure info HUD destructor: frees its two parts and the object.
/*TARGET 0031a6d0*/
void dk__TREASURE_INFO__dtor_delete(O31a6d0* o) asm("dk__TREASURE_INFO__dtor_delete");
void dk__TREASURE_INFO__dtor_delete(O31a6d0* o)
{
    o->vt = (u32)D_00347d70_31a6d0;
    DelA31a6d0(&o->sa);
    DelB31a6d0(&o->sb);
    o->vt = (u32)D_00347f98_31a6d0;
    AL31a6d0* al = (AL31a6d0*)((DkAllocHolder*)D_00347f80_31a6d0.p)->allocator;
    al->vt->free(al, o);
}
}  // namespace n0031a6d0

// 0031a790 (was src/anon/batch_w230.cpp)
namespace n0031a790 {
/* 0031a790 */
extern char dk_treasure_info_vtable[] asm("dk_treasure_info_vtable");
extern char dk_obj2d_vtable[] asm("dk_obj2d_vtable");
void dk__TREASURE_PRIZE_INFO__dtor(void*) asm("dk__TREASURE_PRIZE_INFO__dtor");
void dk__TREASURE_BOX_INFO__dtor(void*) asm("dk__TREASURE_BOX_INFO__dtor");
// Destructor of the treasure info window: destroys its prize info entries and treasure
// box info entries, then resets to the base 2D object vtable.
/*TARGET 0031a790*/
void dk__TREASURE_INFO__dtor(char* t) asm("dk__TREASURE_INFO__dtor");
void dk__TREASURE_INFO__dtor(char* t) {
  *(char**)t = dk_treasure_info_vtable;
  if ((u32)(t + 10692) != 0xfffffff8u) {
    char* elem = t + 18316;
    char* first = t + 10700;
    l1: if (first == elem) goto o1;
    elem -= 476; dk__TREASURE_PRIZE_INFO__dtor(elem); goto l1;
  }
  o1:
  if ((u32)(t + 48) != 0xfffffff0u) {
    char* elem = t + 10688;
    char* first = t + 64;
    l2: if (first == elem) goto o2;
    elem -= 1328; dk__TREASURE_BOX_INFO__dtor(elem); goto l2;
  }
  o2:
  *(char**)t = dk_obj2d_vtable;
}
}  // namespace n0031a790

// 0031a830 (was src/anon/misc_3.cpp)
namespace n0031a830 {
/*TARGET 0031a830*/
void zero_one_word(void* self) asm("_Z13zero_one_wordPv");
void zero_one_word(void* self) { *(s32*)self = 0; }
}  // namespace n0031a830

// 0031a838 (was src/global/misc.cpp)
namespace n0031a838 {
/*TARGET 0031a838*/
// 0x001e6af8: definition moved into src/anon/unit_001e0cb8.cpp

void ErrorRaise(void* self) asm("_Z10ErrorRaisePv");
// 0x001e6af8: definition moved into src/anon/unit_001e0cb8.cpp

void ErrorRaise(void* self) { reinterpret_cast<IntSlot*>(self)->value = 0; }
}  // namespace n0031a838

// 0031a840 (was src/anon/tiny.cpp)
namespace n0031a840 {
extern u32 dk_obj2d_vtable asm("dk_obj2d_vtable");
/*TARGET 0031a840*/
// 0x00316e10: definition moved into src/libgcc/ee-gthr.c

void dk__Obj2D__dtor_base(u32 vtObj, u32 a1, u32 a2, u32 a3) asm("_Z20dk__Obj2D__dtor_basejjjj");
// 0x00316e10: definition moved into src/libgcc/ee-gthr.c

void dk__Obj2D__dtor_base(u32 vtObj, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    ((DkVtObj*)vtObj)->vt = (u32)&dk_obj2d_vtable;
}
}  // namespace n0031a840

// 0031a850 (was src/anon/batch_w1378.cpp)
namespace n0031a850 {
// 0031a850: assignment operator of a 0x158-byte object (base part via its own operator=,
// then the derived members). The 13 words at 0xb8 are copied through raw word pointers,
// which keeps their loads/stores in order (the two fields on each side are not).
struct Obj31a850Base {
    u8 base[0xb0];
};
struct Obj31a850 : Obj31a850Base {
    s32 mb0;
    s32 mb4;
    s32 work[13];
    s32 mec;
    s32 mf0;
    s32 mf4;
    s32 mf8;
    s32 mfc;
    f32 m100;
    f32 m104;
    f32 m108;
    s32 m10c;
    s32 m110;
    s32 m114;
    f32 m118;
    f32 m11c;
    f32 m120;
    f32 m124;
    f32 m128;
    f32 m12c;
    f32 m130;
    f32 m134;
    f32 m138;
    f32 m13c;
    s32 m140;
    s32 m144;
    s32 m148;
    s32 m14c;
    s32 m150;
    s32 m154;
};
void func_0031a9d8(Obj31a850*, Obj31a850*) asm("func_0031a9d8");
// Assignment operator of a treasure info window object: copies all fields from `s` to
// `d` and returns `d`.
/*TARGET 0031a850*/
Obj31a850* dk__TREASURE_INFO_BASE__operator_assign(Obj31a850* d, Obj31a850* s) asm("dk__TREASURE_INFO_BASE__operator_assign");
Obj31a850* dk__TREASURE_INFO_BASE__operator_assign(Obj31a850* d, Obj31a850* s) {
    func_0031a9d8(d, s);
    d->mb0 = s->mb0;
    d->mb4 = s->mb4;
    ((s32*)d)[0x2e] = ((s32*)s)[0x2e];
    ((s32*)d)[0x2f] = ((s32*)s)[0x2f];
    ((s32*)d)[0x30] = ((s32*)s)[0x30];
    ((s32*)d)[0x31] = ((s32*)s)[0x31];
    ((s32*)d)[0x32] = ((s32*)s)[0x32];
    ((s32*)d)[0x33] = ((s32*)s)[0x33];
    ((s32*)d)[0x34] = ((s32*)s)[0x34];
    ((s32*)d)[0x35] = ((s32*)s)[0x35];
    ((s32*)d)[0x36] = ((s32*)s)[0x36];
    ((s32*)d)[0x37] = ((s32*)s)[0x37];
    ((s32*)d)[0x38] = ((s32*)s)[0x38];
    ((s32*)d)[0x39] = ((s32*)s)[0x39];
    ((s32*)d)[0x3a] = ((s32*)s)[0x3a];
    d->mec = s->mec;
    d->mf0 = s->mf0;
    d->mf4 = s->mf4;
    d->mf8 = s->mf8;
    d->mfc = s->mfc;
    d->m100 = s->m100;
    d->m104 = s->m104;
    d->m108 = s->m108;
    d->m10c = s->m10c;
    d->m110 = s->m110;
    d->m114 = s->m114;
    d->m118 = s->m118;
    d->m11c = s->m11c;
    d->m120 = s->m120;
    d->m124 = s->m124;
    d->m128 = s->m128;
    d->m12c = s->m12c;
    d->m130 = s->m130;
    d->m134 = s->m134;
    d->m138 = s->m138;
    d->m13c = s->m13c;
    d->m140 = s->m140;
    d->m144 = s->m144;
    d->m148 = s->m148;
    d->m14c = s->m14c;
    d->m150 = s->m150;
    d->m154 = s->m154;
    return d;
}
}  // namespace n0031a850

// 0031a9d8 (was src/anon/batch_w3739_nsa.cpp)
namespace n0031a9d8 {
// Built with -fno-strict-aliasing (_nsa).

/* 0031a9d8: out-of-line implicit operator= of a polymorphic 0xb0-byte class (vptr skipped).
   Levels up to 0x88 are copied by the inherited operator=; the last level copies a0/a8 first,
   then the rest. The rest is read through a word view of s: those loads are not field
   accesses, so the scheduler keeps them after the a0/a8 stores. */
struct P3 { s32 a, b, c; };
struct P6 { s32 v[6]; };
struct L1 { virtual void f(); s32 a04, a08, a0c; };
struct L2 : L1 { P3 p10, p1c, p28_; };
struct L3 : L2 { s32 b34, b38, b3c, b40; };
struct L4 : L3 { f32 c44, c48, c4c; };
struct L5 : L4 { P6 p50; };
struct M4_0 : L5 { s32 f68; f32 f6c; f32 f70; f32 f74; f32 f78; f32 f7c; f32 f80; f32 f84; s32 f88; };
struct C0031a9d8 : M4_0 { s32 f8c; s32 f90; s32 f94; s32 f98; s32 f9c; s32 fa0; s32 fa4; s32 fa8; s32 fac; };
/*TARGET 0031a9d8*/
C0031a9d8* func_0031a9d8(C0031a9d8* d, C0031a9d8* s) asm("func_0031a9d8");
C0031a9d8* func_0031a9d8(C0031a9d8* d, C0031a9d8* s) {
    *(M4_0*)d = *(M4_0*)s;
    s32 a0 = s->fa0, a8 = s->fa8; d->fa0 = a0; d->fa8 = a8;
    const s32* w = (const s32*)s;
    s32 xac = w[0xac / 4], x90 = w[0x90 / 4], x94 = w[0x94 / 4], x98 = w[0x98 / 4], x9c = w[0x9c / 4], xa4 = w[0xa4 / 4], x8c = w[0x8c / 4];

    d->f8c = x8c; d->f90 = x90; d->f94 = x94; d->f98 = x98; d->f9c = x9c; d->fa4 = xa4; d->fac = xac;
    return d; }
}  // namespace n0031a9d8

// 0031ab38 (was src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n0031ab38 {
u32 func_002361d0(u32, u32, u32, u32) asm("_Z13func_002361d0jjjj");
extern u8 dk_sprite_image_vtable asm("dk_sprite_image_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
// Sprite image destructor: tears down its sprite sequence.
/*TARGET 0031ab38*/
u32 dk__SpriteImage__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21dk__SpriteImage__dtorjjjj");
u32 dk__SpriteImage__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r15 = (u32)&dk_sprite_image_vtable;
    r16 = r4;
    ((DkVtObj*)r16)->vt = r15;
    r4 = (u32)((s32)r4 + (32));
    r2 = func_002361d0(r4, r5, r6, r7);
    r15 = (u32)&dk_obj2d_vtable;
    ((DkVtObj*)r16)->vt = r15;
    return r2;
}
}  // namespace n0031ab38

// 0031ab78 (was src/anon/batch_w41.cpp)
namespace n0031ab78 {
// 0x002dd2d8: definition moved into src/anon/unit_002da040.cpp

extern void* dk_sprite_image_vtable[] asm("dk_sprite_image_vtable");
extern void* dk_obj2d_vtable[] asm("dk_obj2d_vtable");
struct W41VS { void (**vt)(W41VS*, u8*); };
struct W41SysS { u8 pad[0x14]; W41VS* s; };
extern void* dk_obj2d_heap asm("dk_obj2d_heap");
void func_002361d0(u8*) asm("func_002361d0");
/*TARGET 0031ab78*/
void dk__SpriteImage__dtor_delete(u8* p) asm("dk__SpriteImage__dtor_delete");
void dk__SpriteImage__dtor_delete(u8* p) {
    *(void**)p = dk_sprite_image_vtable;
    func_002361d0(p + 32);
    *(void**)p = dk_obj2d_vtable;
    W41VS* s = ((W41SysS*)dk_obj2d_heap)->s;
    s->vt[1](s, p);
}
}  // namespace n0031ab78

// 0031abd8 (was src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n0031abd8 {
u32 func_00239870(u32, u32, u32, u32) asm("_Z13func_00239870jjjj");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
// Sprite destructor: tears down the sequence and resets the vtables down to the 2D
// object base.
/*TARGET 0031abd8*/
u32 dk__Sprite__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z16dk__Sprite__dtorjjjj");
u32 dk__Sprite__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    ((DkVtObj*)r16)->vt = r15;
    r4 = (u32)((s32)r4 + (24));
    r2 = func_00239870(r4, r5, r6, r7);
    r15 = (u32)&dk_obj2d_vtable;
    ((DkVtObj*)r16)->vt = r15;
    return r2;
}
}  // namespace n0031abd8

// 0031ac18 (was src/anon/auto200_999.cpp)
namespace n0031ac18 {
void func_00239870(u32) asm("_Z13func_00239870j");
typedef void (*Fn_00322908)(u32, u32);
extern u32 dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
static inline u32 addr_D_00347e60() { return (u32)&dk_sprite_vtable; }
static inline u32 addr_D_00347f98() { return (u32)&dk_obj2d_vtable; }
// Sprite destructor: frees its sequence and the object.
/*TARGET 0031ac18*/
void dk__Sprite__dtor_delete(u32 self) asm("_Z23dk__Sprite__dtor_deletej");
void dk__Sprite__dtor_delete(u32 self) {
    u32 s16 = self;
    *(u32 *)s16 = addr_D_00347e60();
    func_00239870(s16 + 24);
    *(u32 *)s16 = addr_D_00347f98();
    DkAllocHolder* t = (DkAllocHolder*)dk_obj2d_heap;
    u32 obj = (u32)t->allocator;
    Fn_00322908 fn = (Fn_00322908)((DkVtSlots*)((DkVtObj*)obj)->vt)->slot_4;
    fn(obj, s16);
}
}  // namespace n0031ac18

// 0031ac78 (was src/anon/tiny_auto80_queue.cpp)
namespace n0031ac78 {
void dk__Obj2D__DoubleSuicideOn(...) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(...) asm("dk_sprite_set_parent");
/*TARGET 0031ac78*/
void func_0031ac78(u8* a0, u32 a1) asm("_Z13func_0031ac78Phj");
void func_0031ac78(u8* sprite, u32 parent_seq) {
    ((DkSprite*)sprite)->parent_seq = parent_seq;
    dk__Obj2D__DoubleSuicideOn((u32)sprite);
    if (((DkSprite*)sprite)->parent_seq != 0) {
        dk_sprite_set_parent((u32)sprite, 0);
    }
}
}  // namespace n0031ac78

// 0031acc0 (was src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n0031acc0 {
u32 func_00239870(u32, u32, u32, u32) asm("_Z13func_00239870jjjj");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
// Sprite destructor (copy): tears down the sequence and resets the vtables down to the
// 2D object base.
/*TARGET 0031acc0*/
u32 dk__Sprite__dtor_2(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18dk__Sprite__dtor_2jjjj");
u32 dk__Sprite__dtor_2(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    ((DkVtObj*)r16)->vt = r15;
    r4 = (u32)((s32)r4 + (24));
    r2 = func_00239870(r4, r5, r6, r7);
    r15 = (u32)&dk_obj2d_vtable;
    ((DkVtObj*)r16)->vt = r15;
    return r2;
}
}  // namespace n0031acc0

// 0031ad00 (was src/anon/auto200_999.cpp)
namespace n0031ad00 {
void func_00239870(u32) asm("_Z13func_00239870j");
typedef void (*Fn_00322908)(u32, u32);
extern u32 dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
static inline u32 addr_D_00347e60() { return (u32)&dk_sprite_vtable; }
static inline u32 addr_D_00347f98() { return (u32)&dk_obj2d_vtable; }
// Sprite destructor copy: frees its sequence and the object.
/*TARGET 0031ad00*/
void dk__Sprite__dtor_delete_2(u32 self) asm("_Z25dk__Sprite__dtor_delete_2j");
void dk__Sprite__dtor_delete_2(u32 self) {
    u32 s16 = self;
    *(u32 *)s16 = addr_D_00347e60();
    func_00239870(s16 + 24);
    *(u32 *)s16 = addr_D_00347f98();
    DkAllocHolder* t = (DkAllocHolder*)dk_obj2d_heap;
    u32 obj = (u32)t->allocator;
    Fn_00322908 fn = (Fn_00322908)((DkVtSlots*)((DkVtObj*)obj)->vt)->slot_4;
    fn(obj, s16);
}
}  // namespace n0031ad00

// 0031ad60 (was src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n0031ad60 {
u32 func_00239870(u32, u32, u32, u32) asm("_Z13func_00239870jjjj");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
// 3D sprite destructor: tears down its sprite sequence.
/*TARGET 0031ad60*/
u32 dk__Sprite3D__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18dk__Sprite3D__dtorjjjj");
u32 dk__Sprite3D__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    ((DkVtObj*)r16)->vt = r15;
    r4 = (u32)((s32)r4 + (24));
    r2 = func_00239870(r4, r5, r6, r7);
    r15 = (u32)&dk_obj2d_vtable;
    ((DkVtObj*)r16)->vt = r15;
    return r2;
}
}  // namespace n0031ad60

// 0031ada0 (was src/anon/auto200_999.cpp)
namespace n0031ada0 {
void func_00239870(u32) asm("_Z13func_00239870j");
typedef void (*Fn_00322908)(u32, u32);
extern u32 dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
static inline u32 addr_D_00347e60() { return (u32)&dk_sprite_vtable; }
static inline u32 addr_D_00347f98() { return (u32)&dk_obj2d_vtable; }
// 3D sprite destructor: frees its sequence and the object.
/*TARGET 0031ada0*/
void dk__Sprite3D__dtor_delete(u32 self) asm("_Z25dk__Sprite3D__dtor_deletej");
void dk__Sprite3D__dtor_delete(u32 self) {
    u32 s16 = self;
    *(u32 *)s16 = addr_D_00347e60();
    func_00239870(s16 + 24);
    *(u32 *)s16 = addr_D_00347f98();
    DkAllocHolder* t = (DkAllocHolder*)dk_obj2d_heap;
    u32 obj = (u32)t->allocator;
    Fn_00322908 fn = (Fn_00322908)((DkVtSlots*)((DkVtObj*)obj)->vt)->slot_4;
    fn(obj, s16);
}
}  // namespace n0031ada0

// 0031ae00 (was src/anon/tiny.cpp)
namespace n0031ae00 {
/*TARGET 0031ae00*/
// 0x003191f0: definition moved into src/libgcc/unwind-dw2.c

void func_0031ae00(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0031ae00jjjj");
// 0x003191f0: definition moved into src/libgcc/unwind-dw2.c

void func_0031ae00(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0031ae00

// 0031ae08 (gap; copy of 0x0031a840, was src/anon/tiny.cpp)
namespace n0031ae08 {
extern u32 dk_obj2d_vtable asm("dk_obj2d_vtable");
/*TARGET 0031ae08*/
// 0x00316e10: definition moved into src/libgcc/ee-gthr.c

void func_0031ae08(DkVtObj* a0, u32 a1, u32 a2, u32 a3) asm("func_0031ae08");
// 0x00316e10: definition moved into src/libgcc/ee-gthr.c

void func_0031ae08(DkVtObj* vtObj, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    vtObj->vt = (u32)&dk_obj2d_vtable;
}
}  // namespace n0031ae08

// 0031ae18 (was src/anon/batch_w30.cpp)
namespace n0031ae18 {
extern void* dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern void** dk_obj2d_heap asm("dk_obj2d_heap");
/*TARGET 0031ae18*/
// 0x003144b0: definition moved into src/libgcc/_df_to_sf.c

void dk__Obj2D__dtor_delete(void** p) asm("dk__Obj2D__dtor_delete");
// 0x003144b0: definition moved into src/libgcc/_df_to_sf.c

void dk__Obj2D__dtor_delete(void** p) {
    *p = dk_obj2d_vtable;
    void** o = (void**)dk_obj2d_heap[5];
    (*(void (**)(void*, void*))((u8*)*o + 4))(o, p);
}
}  // namespace n0031ae18

// 0031ae58 (was src/anon/batch_wcx.cpp)
namespace n0031ae58 {
s32 bar_count_type(u32, s32) asm("bar_count_type");
u8* bar_find_nth(u32, s32, s32) asm("bar_find_nth");
/*TARGET 0031ae58*/
// entry_array_find_nth
void bar_collect_type25_entries(u32* p, u32 a) asm("bar_collect_type25_entries");
// entry_array_find_nth
void bar_collect_type25_entries(u32* p, u32 a)
{
    p[0] = a;
    s32 n = bar_count_type(a, 25);
    p[1] = n;
    for (s32 i = 0; i < (s32)p[1]; i++) {
        u32* e = p + i * 2;
        e[3] = ((BarEntry*)bar_find_nth(p[0], 25, i))->data;  // entry_array_find_nth
        if (bar_find_nth(p[0], 24, 0)) e[2] = ((BarEntry*)bar_find_nth(p[0], 24, i))->data;  // entry_array_find_nth
        else e[2] = 0;
    }
}
}  // namespace n0031ae58

// 0031af08 (gap; copy of 0x0031a2f0, was src/anon/auto200_999.cpp)
namespace n0031af08 {
void func_00239870(u32) asm("_Z13func_00239870j");
typedef void (*Fn_00322908)(u32, u32);
extern u32 dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
static inline u32 addr_D_00347e60() { return (u32)&dk_sprite_vtable; }
static inline u32 addr_D_00347f98() { return (u32)&dk_obj2d_vtable; }
/*TARGET 0031af08*/
// 0x002d0ef0: definition moved into src/anon/unit_002cf260.cpp

void func_0031af08(u32 self) asm("func_0031af08");
// 0x002d0ef0: definition moved into src/anon/unit_002cf260.cpp

void func_0031af08(u32 self) {
    u32 s16 = self;
    *(u32 *)s16 = addr_D_00347e60();
    func_00239870(s16 + 24);
    *(u32 *)s16 = addr_D_00347f98();
    DkAllocHolder* t = (DkAllocHolder*)dk_obj2d_heap;
    u32 obj = (u32)t->allocator;
    Fn_00322908 fn = (Fn_00322908)((DkVtSlots*)((DkVtObj*)obj)->vt)->slot_4;
    fn(obj, s16);
}
}  // namespace n0031af08

// 0031af68 (was src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n0031af68 {
u32 func_00239870(u32, u32, u32, u32) asm("_Z13func_00239870jjjj");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
// Reaction command decide sprite destructor: tears down its sprite sequence.
/*TARGET 0031af68*/
u32 dk__ReactionDecideSprite__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z30dk__ReactionDecideSprite__dtorjjjj");
u32 dk__ReactionDecideSprite__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    ((DkVtObj*)r16)->vt = r15;
    r4 = (u32)((s32)r4 + (24));
    r2 = func_00239870(r4, r5, r6, r7);
    r15 = (u32)&dk_obj2d_vtable;
    ((DkVtObj*)r16)->vt = r15;
    return r2;
}
}  // namespace n0031af68

// 0031afa8 (was src/anon/batch_w34.cpp)
namespace n0031afa8 {
void func_00239870(void*) asm("func_00239870");
extern void* dk_command_one_vtable[] asm("dk_command_one_vtable");
extern void* dk_sprite_vtable[] asm("dk_sprite_vtable");
extern void* dk_obj2d_vtable[] asm("dk_obj2d_vtable");
/*TARGET 0031afa8*/
// 0x002ed508: definition moved into src/anon/unit_002ecdb0.cpp

// 002ef708: moved to src/anon/unit_002ef6b0.cpp

// Region code: 'US', 'JP' or 'EU'.
// 002efbb8: moved to src/anon/unit_002efbb8.cpp

void dk__COMMAND_ONE__dtor(void** p) asm("dk__COMMAND_ONE__dtor");
// 0x002ed508: definition moved into src/anon/unit_002ecdb0.cpp

// 002ef708: moved to src/anon/unit_002ef6b0.cpp

// Region code: 'US', 'JP' or 'EU'.
// 002efbb8: moved to src/anon/unit_002efbb8.cpp

void dk__COMMAND_ONE__dtor(void** p) {
    *p = dk_command_one_vtable;
    func_00239870((u8*)p + 436);
    *p = dk_sprite_vtable;
    func_00239870((u8*)p + 24);
    *p = dk_obj2d_vtable;
}
}  // namespace n0031afa8

// 0031b000 (was src/anon/batch_w37.cpp)
namespace n0031b000 {
// 0x00316110: definition moved into src/libsupc++/tinfo.cpp

void func_00239870(void*) asm("func_00239870");
extern u8 dk_command_one_vtable[] asm("dk_command_one_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8* D_00347f80_p asm("dk_obj2d_heap");
typedef void (*VFn2)(void*, void*);
// Command menu entry destructor: frees its sequences and the object.
/*TARGET 0031b000*/
void dk__COMMAND_ONE__dtor_delete(u8* p) asm("dk__COMMAND_ONE__dtor_delete");
void dk__COMMAND_ONE__dtor_delete(u8* p) {
    *(u8**)&((DkCommandOne*)p)->sprite.vt = dk_command_one_vtable;
    func_00239870(((DkCommandOne*)p)->seq);
    *(u8**)&((DkCommandOne*)p)->sprite.vt = dk_sprite_vtable;
    func_00239870((u8*)&((DkCommandOne*)p)->sprite.seq);
    *(u8**)&((DkCommandOne*)p)->sprite.vt = dk_obj2d_vtable;
    u8* o = ((DkAllocHolder*)D_00347f80_p)->allocator;
    ((VFn2)((DkVtSlots*)((DkVtObj*)o)->vt)->slot_4)(o, p);
}
}  // namespace n0031b000

// 0031b070 (was src/anon/batch_w24.cpp)
namespace n0031b070 {
extern void* dk_sprite_vtable[] asm("dk_sprite_vtable");
void func_00239870(u8*) asm("func_00239870");
extern void* dk_command_draw_vtable[] asm("dk_command_draw_vtable");
extern void* dk_obj2d_vtable[] asm("dk_obj2d_vtable");
/*TARGET 0031b070*/
void dk__COMMAND_DRAW__dtor(DkCommandDraw* p) asm("dk__COMMAND_DRAW__dtor");
void dk__COMMAND_DRAW__dtor(DkCommandDraw* p) {
    p->vt = dk_command_draw_vtable;
    *(void**)&p->sprite.vt = dk_sprite_vtable;
    func_00239870((u8*)&p->sprite.seq);
    *(void**)&p->sprite.vt = dk_obj2d_vtable;
    p->vt = dk_obj2d_vtable;
}
}  // namespace n0031b070

// 0031b0c0 (was src/anon/batch_w44.cpp)
namespace n0031b0c0 {
void func_00239870(void*) asm("func_00239870");
// 0x002eda90: definition moved into src/anon/unit_002ecdb0.cpp

// Constructor: primary and secondary vtables, then registers with the manager.
extern u8 dk_command_draw_vtable[] asm("dk_command_draw_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern void* dk_obj2d_heap asm("dk_obj2d_heap");
// Command menu destructor: frees its sprite and the object.
/*TARGET 0031b0c0*/
void dk__COMMAND_DRAW__dtor_delete(u8* o) asm("dk__COMMAND_DRAW__dtor_delete");
void dk__COMMAND_DRAW__dtor_delete(u8* o) {
    ((DkCommandDraw*)o)->vt = dk_command_draw_vtable;
    *(void**)&((DkCommandDraw*)o)->sprite.vt = dk_sprite_vtable;
    func_00239870((u8*)&((DkCommandDraw*)o)->sprite.seq);
    *(void**)&((DkCommandDraw*)o)->sprite.vt = dk_obj2d_vtable;
    ((DkCommandDraw*)o)->vt = dk_obj2d_vtable;
    void** m = (void**)((DkAllocHolder*)dk_obj2d_heap)->allocator;
    (*(void (**)(void*, void*))(*(u8**)m + 4))(m, o);
}
}  // namespace n0031b0c0

// 0031b130 (was src/anon/batch_w3715.cpp)
namespace n0031b130 {
// --------------------
// 0031b130: constructor of a big object (0x3cf0 bytes) built from many embedded
// sub-objects and arrays. Each element constructor is written out inline; vtables
// are stored as plain words (the classes' vtables live in the original binary).
//   Elem408 (vt 00347e60): word at +12 cleared, sub-object at +24 (func_00239700)
//   Elem848 : 00347f98 base (func_0031a838 at +12) -> 00347e60 -> 0034a800, YI::IMAGE at +416
//   Elem412 : same chain ending in vt 0034a958
//   Elem592 : 00347f98 base -> vt 00348658, sub-objects at +32 (dk__Ft4__Ft4_2), +320 (rect_ctor_base)
void func_00239700(void*) asm("func_00239700");
void func_002361a0(void*) asm("func_002361a0");
void func_0031a838(void*) asm("func_0031a838");
void dk__Ft4__Ft4_2(void*) asm("dk__Ft4__Ft4_2");
void rect_ctor_base(void*) asm("rect_ctor_base");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_gauge_party_vtable[] asm("dk_gauge_party_vtable");
extern u8 dk_face_vtable[] asm("dk_face_vtable");
extern u8 dk_gauge_player_vtable[] asm("dk_gauge_player_vtable");
extern u8 dk_gauge_one_vtable[] asm("dk_gauge_one_vtable");
extern u8 D_00348678[] asm("D_00348678");
extern u8 D_00348658[] asm("D_00348658");
// Constructor of a large menu object (probably a window with layout, sprites
// and Ft4 quads): builds its sub-objects and sets the vtable.
/*TARGET 0031b130*/
void obj_3d00_ctor(u8* t) asm("obj_3d00_ctor");
void obj_3d00_ctor(u8* t)
{
    DkInformation* o = (DkInformation*)t;
    *(u32*)&o->head.m40.vt = (u32)dk_obj2d_vtable;
    *(u32*)&o->head.vt = (u32)dk_gauge_party_vtable;
    *(u32*)&o->head.field_c = 0;
    func_0031a838(o->head.m40.sub_c);
    o->head.m40.vt = (u32)dk_sprite_vtable;
    func_00239700(o->head.m40.sub_18);
    o->head.m40.vt = (u32)dk_face_vtable;
    func_002361a0(o->head.m40.sub_1a0);
    o->m394.flags = 0;
    o->m394.vt = (u32)dk_sprite_vtable;
    o->head.vt = (u32)dk_gauge_player_vtable;
    func_00239700(o->m394.seq);
    o->m52c.flags = 0;
    o->m52c.vt = (u32)dk_sprite_vtable;
    func_00239700(o->m52c.seq);
    {
        DkSprite* e = o->a6c4;
        s32 i = 1;
        for (; i != -1; i--, e++) {
            e->flags = 0; e->vt = (u32)dk_sprite_vtable; func_00239700(e->seq);
        }
    }
    {
        DkSprite* e = o->a9f4;
        s32 i = 1;
        for (; i != -1; i--, e++) {
            e->flags = 0; e->vt = (u32)dk_sprite_vtable; func_00239700(e->seq);
        }
    }
    {
        DkSprite* e = o->ad24;
        s32 i = 1;
        for (; i != -1; i--, e++) {
            e->flags = 0; e->vt = (u32)dk_sprite_vtable; func_00239700(e->seq);
        }
    }
    {
        DkSprite* e = o->b054;
        s32 i = 1;
        for (; i != -1; i--, e++) {
            e->flags = 0; e->vt = (u32)dk_sprite_vtable; func_00239700(e->seq);
        }
    }
    {
        DkObj848* e = o->a1390;
        s32 i = 1;
        for (; i != -1; i--, e++) {
            e->vt = (u32)dk_obj2d_vtable; func_0031a838(e->sub_c);
            e->vt = (u32)dk_sprite_vtable; func_00239700(e->sub_18);
            e->vt = (u32)dk_face_vtable; func_002361a0(e->sub_1a0);
        }
    }
    {
        DkObj412* e = o->a1a30;
        s32 i = 14;
        for (; i != -1; i--, e++) {
            e->vt = (u32)dk_obj2d_vtable; func_0031a838(e->sub_c);
            e->vt = (u32)dk_sprite_vtable; func_00239700(e->sub_18);
            e->vt = (u32)dk_gauge_one_vtable;
        }
    }
    o->m3260.field_c = 0;
    o->m3260.vt = (u32)D_00348678;
    {
        DkObj592* e = o->a33b0;
        s32 i = 3;
        dk__Ft4__Ft4_2(o->m3260.sub_20);
        // The original loads the loop bound right after this call, ahead of the vtable addresses.
        s32 n; asm volatile("li %0,-1" : "=r"(n));
        do {
            e->vt = (u32)dk_obj2d_vtable; func_0031a838(e->sub_c);
            e->vt = (u32)D_00348658; dk__Ft4__Ft4_2(e->sub_20);
            rect_ctor_base(e->sub_140);
            i--; e++;
        } while (i != n);
    }
}
}  // namespace n0031b130

// 0031b3b8 (was src/anon/batch_w92.cpp)
namespace n0031b3b8 {
void func_0031a838(u8*) asm("func_0031a838");
void func_00239700(u8*) asm("func_00239700");
void func_002361a0(u8*) asm("func_002361a0");
void dk__Ft4__Ft4_2(u8*) asm("dk__Ft4__Ft4_2");
void rect_ctor_base(u8*) asm("rect_ctor_base");
extern u8 dk_gauge_party_vtable[] asm("dk_gauge_party_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_face_vtable[] asm("dk_face_vtable");
extern u8 dk_gauge_friend_vtable[] asm("dk_gauge_friend_vtable");
extern u8 dk_gauge_one_vtable[] asm("dk_gauge_one_vtable");
extern u8 D_00348658[] asm("D_00348658");
// Constructor of a HUD friend (ally) gauge: sets up its vtables, sprite rectangles and
// sub-objects.
/*TARGET 0031b3b8*/
void dk__GAUGE_FRIEND__ctor(u8* s) asm("dk__GAUGE_FRIEND__ctor");
void dk__GAUGE_FRIEND__ctor(u8* s) {
    DkWidget3b8* o = (DkWidget3b8*)s;
    *(u32*)&o->head.field_c = 0;
    *(u32*)&o->head.vt = (u32)dk_gauge_party_vtable;
    *(u32*)&o->head.m40.vt = (u32)dk_obj2d_vtable;
    func_0031a838(o->head.m40.sub_c);
    o->head.m40.vt = (u32)dk_sprite_vtable;
    func_00239700(o->head.m40.sub_18);
    o->head.m40.vt = (u32)dk_face_vtable;
    func_002361a0(o->head.m40.sub_1a0);
    o->head.vt = (u32)dk_gauge_friend_vtable;
    DkObj412* e = o->a394;
    for (s32 n = 3; n != -1; n--) {
        e->vt = (u32)dk_obj2d_vtable;
        func_0031a838(e->sub_c);
        e->vt = (u32)dk_sprite_vtable;
        func_00239700(e->sub_18);
        e->vt = (u32)dk_gauge_one_vtable;
        e++;
    }
    DkObj592* f = o->aa10;
    for (s32 n = 4; n != -1; n--) {
        f->vt = (u32)dk_obj2d_vtable;
        func_0031a838(f->sub_c);
        f->vt = (u32)D_00348658;
        dk__Ft4__Ft4_2(f->sub_20);
        rect_ctor_base(f->sub_140);
        f++;
    }
}
}  // namespace n0031b3b8

// 0031b4f0 (was src/anon/batch_w87.cpp)
namespace n0031b4f0 {
// 001ad638: moved to src/anon/unit_001abb28.cpp

// ---- 0x31b4f0: constructor (member arrays of 408-byte objects) ----
extern u8 dk_gauge_enemy_vtable[] asm("dk_gauge_enemy_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
void func_00239700(void*) asm("func_00239700");
// Constructor of the enemy HP gauge: sets the vtable and constructs its 6 sprites and
// its 16x2 grid of sprites.
/*TARGET 0031b4f0*/
void dk__GAUGE_ENEMY__ctor(u8* p) asm("dk__GAUGE_ENEMY__ctor");
void dk__GAUGE_ENEMY__ctor(u8* p) {
    DkWidget4f0* o = (DkWidget4f0*)p;
    o->field_c = 0;
    o->vt = (u32)dk_gauge_enemy_vtable;
    DkSprite* e = o->a30;
    for (s32 n = 5; n != -1; n--) {
        e->flags = 0;
        e->vt = (u32)dk_sprite_vtable;
        func_00239700(e->seq);
        e++;
    }
    DkSprite (*row)[2] = o->a9c0;
    for (s32 r = 15; r != -1; r--) {
        DkSprite* q = *row;
        for (s32 n = 1; n != -1; n--) {
            q->flags = 0;
            q->vt = (u32)dk_sprite_vtable;
            func_00239700(q->seq);
            q++;
        }
        row++;
    }
}
}  // namespace n0031b4f0

// 0031b5c8 (was src/anon/batch_w55.cpp)
namespace n0031b5c8 {
extern u8 dk_face_vtable[] asm("dk_face_vtable");
extern u8 dk_gauge_party_vtable[] asm("dk_gauge_party_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u32 dk_obj2d_heap asm("dk_obj2d_heap");
void func_002361d0(u8*) asm("func_002361d0");
void func_00239870(u8*) asm("func_00239870");
/*TARGET 0031b5c8*/
// 0x00313e80: definition moved into src/libgcc/_addsub_df.c

void dk__GAUGE_PARTY__dtor_delete(u8* p) asm("dk__GAUGE_PARTY__dtor_delete");
// 0x00313e80: definition moved into src/libgcc/_addsub_df.c

void dk__GAUGE_PARTY__dtor_delete(u8* p) {
    DkWidgetHead* w = (DkWidgetHead*)p;
    w->vt = (u32)dk_gauge_party_vtable;
    w->m40.vt = (u32)dk_face_vtable;
    func_002361d0(w->m40.sub_1a0);
    w->m40.vt = (u32)dk_sprite_vtable;
    func_00239870(w->m40.sub_18);
    w->m40.vt = (u32)dk_obj2d_vtable;
    w->vt = (u32)dk_obj2d_vtable;
    u8* o = ((DkAllocHolder*)dk_obj2d_heap)->allocator;
    (*(void (**)(void*, u8*))(*(u8**)o + 4))(o, p);
}
}  // namespace n0031b5c8

// 0031b648 (was src/anon/batch_w37.cpp)
namespace n0031b648 {
// 0x00316110: definition moved into src/libsupc++/tinfo.cpp

void func_00239870(void*) asm("func_00239870");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
void func_002361d0(void*) asm("func_002361d0");
extern u8 dk_face_vtable[] asm("dk_face_vtable");
extern u8 dk_gauge_party_vtable[] asm("dk_gauge_party_vtable");
// Party HUD gauge destructor: frees its face image and sequence.
/*TARGET 0031b648*/
void dk__GAUGE_PARTY__dtor(DkWidgetHead* p) asm("dk__GAUGE_PARTY__dtor");
void dk__GAUGE_PARTY__dtor(DkWidgetHead* p) {
    p->vt = (u32)dk_gauge_party_vtable;
    p->m40.vt = (u32)dk_face_vtable;
    func_002361d0(p->m40.sub_1a0);
    p->m40.vt = (u32)dk_sprite_vtable;
    func_00239870(p->m40.sub_18);
    p->m40.vt = (u32)dk_obj2d_vtable;
    p->vt = (u32)dk_obj2d_vtable;
}
}  // namespace n0031b648

// 0031b6b0 (gap; copy of 0x00105a10, was src/common/unit_0031b6b0.cpp)
namespace n0031b6b0 {
/*TARGET 0031b6b0*/
void func_0031b6b0(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031b6b0");
void func_0031b6b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0031b6b0

// 0031b6b8 (gap; copy of 0x00105a10, was src/common/unit_0031b6b8.cpp)
namespace n0031b6b8 {
/*TARGET 0031b6b8*/
void func_0031b6b8(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031b6b8");
void func_0031b6b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0031b6b8

// 0031b6c0 (gap; copy of 0x00105a10, was src/common/unit_0031b6c0.cpp)
namespace n0031b6c0 {
/*TARGET 0031b6c0*/
void func_0031b6c0(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031b6c0");
void func_0031b6c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0031b6c0

// 0031b6c8 (gap; copy of 0x00105a10, was src/common/unit_0031b6c8.cpp)
namespace n0031b6c8 {
/*TARGET 0031b6c8*/
void func_0031b6c8(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031b6c8");
void func_0031b6c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0031b6c8

// 0031b6d0 (gap; copy of 0x00105a10, was src/common/unit_0031b6d0.cpp)
namespace n0031b6d0 {
/*TARGET 0031b6d0*/
void func_0031b6d0(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031b6d0");
void func_0031b6d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0031b6d0

// 0031b6d8 (gap)
namespace n0031b6d8 {
extern u8 dk_rect_param_base_vtable[] asm("dk_rect_param_base_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
/*TARGET 0031b6d8*/
// Destructor: the member at +32 falls back to its base vtable, then the base vtable.
void func_0031b6d8(DkVt592* p) asm("func_0031b6d8");
void func_0031b6d8(DkVt592* p) {
    p->vt_20 = dk_rect_param_base_vtable;
    p->vt = dk_obj2d_vtable;
}
}  // namespace n0031b6d8

// 0031b6f8 (gap)
namespace n0031b6f8 {
struct AVt { void* alloc; void (*free)(void* self, void* p); };
struct AO { AVt* vt; };
struct H { u8 pad[20]; AO* al; };
union HU { H* h; u32 u; };
extern HU dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_rect_param_base_vtable[] asm("dk_rect_param_base_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
/*TARGET 0031b6f8*/
// Deleting destructor of 0x31b6d8's class (frees through the allocator).
void func_0031b6f8(u8* p) asm("func_0031b6f8");
void func_0031b6f8(u8* p) {
    ((DkVt592*)p)->vt_20 = dk_rect_param_base_vtable;
    ((DkVt592*)p)->vt = dk_obj2d_vtable;
    AO* al = dk_obj2d_heap.h->al;
    al->vt->free(al, p);
}
}  // namespace n0031b6f8

// 0031b748 (gap)
namespace n0031b748 {
extern u8 dk_rect_param_base_vtable[] asm("dk_rect_param_base_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
/*TARGET 0031b748*/
void func_0031b748(DkVt592* p) asm("func_0031b748");
void func_0031b748(DkVt592* p) {
    p->vt_140 = dk_rect_param_base_vtable;
    p->vt_20 = dk_rect_param_base_vtable;
    p->vt = dk_obj2d_vtable;
}
}  // namespace n0031b748

// 0031b768 (gap)
namespace n0031b768 {
struct AVt { void* alloc; void (*free)(void* self, void* p); };
struct AO { AVt* vt; };
struct H { u8 pad[20]; AO* al; };
union HU { H* h; u32 u; };
extern HU dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_rect_param_base_vtable[] asm("dk_rect_param_base_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
/*TARGET 0031b768*/
void func_0031b768(u8* p) asm("func_0031b768");
void func_0031b768(u8* p) {
    ((DkVt592*)p)->vt_140 = dk_rect_param_base_vtable;
    ((DkVt592*)p)->vt_20 = dk_rect_param_base_vtable;
    ((DkVt592*)p)->vt = dk_obj2d_vtable;
    AO* al = dk_obj2d_heap.h->al;
    al->vt->free(al, p);
}
}  // namespace n0031b768

// 0031b7b8 (gap; copy of 0x0031b910, was src/anon/tiny.cpp)
namespace n0031b7b8 {
extern u32 dk_rect_param_base_vtable asm("dk_rect_param_base_vtable");
/*TARGET 0031b7b8*/
void func_0031b7b8(DkVtObj* a0, u32 a1, u32 a2, u32 a3) asm("func_0031b7b8");
void func_0031b7b8(DkVtObj* vtObj, u32 a1, u32 a2, u32 a3) {  // set_vtbl_3486a8_d
    (void)a1;
    (void)a2;
    (void)a3;
    vtObj->vt = (u32)&dk_rect_param_base_vtable;
}
}  // namespace n0031b7b8

// 0031b7c8 (was src/anon/tiny_auto80_harvest8_force0.cpp)
namespace n0031b7c8 {
u32 func_00106420(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_00106420jjjjjjjj");
extern u8 dk_rect_param_base_vtable asm("dk_rect_param_base_vtable");
/*TARGET 0031b7c8*/
// 0x00315608: definition moved into src/libsupc++/tinfo.cpp

u32 dk__RectParamBase__dtor_delete(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z30dk__RectParamBase__dtor_deletejjjjjjjj");
// 0x00315608: definition moved into src/libsupc++/tinfo.cpp

u32 dk__RectParamBase__dtor_delete(u32 vtObjArg, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 vtObj = vtObjArg, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)&dk_rect_param_base_vtable;
    ((DkVtObj*)vtObj)->vt = r15;
    return ((u32(*)())func_00106420)();
}
}  // namespace n0031b7c8

// 0031b7e8 (was src/anon/batch_w45.cpp)
namespace n0031b7e8 {
extern void* dk_lock_on_vtable[] asm("dk_lock_on_vtable");
extern void* dk_sprite_vtable[] asm("dk_sprite_vtable");
extern void* dk_obj2d_vtable[] asm("dk_obj2d_vtable");
void func_00239870(u8*) asm("func_00239870");
/*TARGET 0031b7e8*/
// 002eec58: moved to src/anon/unit_002ee8a8.cpp

// 002f0640: moved to src/anon/unit_002efd68.cpp

// destructor chain: three vtables, two embedded members
void dk__LockOn__dtor(u8* a0) asm("dk__LockOn__dtor");
// 002eec58: moved to src/anon/unit_002ee8a8.cpp

// 002f0640: moved to src/anon/unit_002efd68.cpp

// destructor chain: three vtables, two embedded members
void dk__LockOn__dtor(u8* lockOn) {
    *(void**)&((DkLockOn*)lockOn)->sprite.vt = dk_lock_on_vtable;
    *(void**)&((DkLockOn*)lockOn)->sub.vt = dk_sprite_vtable;
    func_00239870((u8*)&((DkLockOn*)lockOn)->sub.seq);
    *(void**)&((DkLockOn*)lockOn)->sprite.vt = dk_sprite_vtable;
    *(void**)&((DkLockOn*)lockOn)->sub.vt = dk_obj2d_vtable;
    func_00239870((u8*)&((DkLockOn*)lockOn)->sprite.seq);
    *(void**)&((DkLockOn*)lockOn)->sprite.vt = dk_obj2d_vtable;
}
}  // namespace n0031b7e8

// 0031b858 (was src/anon/batch_w58.cpp)
namespace n0031b858 {
struct VObj { void** vt; };
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
void func_00239870(void*) asm("func_00239870");
// 0x002ed4b8: definition moved into src/anon/unit_002ecdb0.cpp

// Destructor chain: own vtable, members, base parts, then unregister.
struct Mgr { u8 pad[20]; VObj* f20; };
extern u8 dk_lock_on_vtable[] asm("dk_lock_on_vtable");
extern union { Mgr* p; u8 c; } dk_obj2d_heap asm("dk_obj2d_heap");
// Lock-on mark destructor (deleting): tears down its two sprites and frees it.
/*TARGET 0031b858*/
void dk__LockOn__dtor_delete(u8* p) asm("dk__LockOn__dtor_delete");
void dk__LockOn__dtor_delete(u8* p) {
    *(void**)&((DkLockOn*)p)->sprite.vt = dk_lock_on_vtable;
    *(void**)&((DkLockOn*)p)->sub.vt = dk_sprite_vtable;
    func_00239870((u8*)&((DkLockOn*)p)->sub.seq);
    *(void**)&((DkLockOn*)p)->sprite.vt = dk_sprite_vtable;
    *(void**)&((DkLockOn*)p)->sub.vt = dk_obj2d_vtable;
    func_00239870((u8*)&((DkLockOn*)p)->sprite.seq);
    *(void**)&((DkLockOn*)p)->sprite.vt = dk_obj2d_vtable;
    VObj* o = dk_obj2d_heap.p->f20;
    ((void (*)(void*, void*))o->vt[1])(o, p);
}
}  // namespace n0031b858

// 0031b8e0 (gap; copy of 0x0031b910, was src/anon/tiny.cpp)
namespace n0031b8e0 {
extern u32 dk_rect_param_base_vtable asm("dk_rect_param_base_vtable");
/*TARGET 0031b8e0*/
void func_0031b8e0(DkVtObj* a0, u32 a1, u32 a2, u32 a3) asm("func_0031b8e0");
void func_0031b8e0(DkVtObj* vtObj, u32 a1, u32 a2, u32 a3) {  // set_vtbl_3486a8_d
    (void)a1;
    (void)a2;
    (void)a3;
    vtObj->vt = (u32)&dk_rect_param_base_vtable;
}
}  // namespace n0031b8e0

// 0031b8f0 (was src/anon/tiny_auto80_harvest8_force0.cpp)
namespace n0031b8f0 {
u32 func_00106420(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_00106420jjjjjjjj");
extern u8 dk_rect_param_base_vtable asm("dk_rect_param_base_vtable");
/*TARGET 0031b8f0*/
u32 rect_abstract_dtor_delete(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z25rect_abstract_dtor_deletejjjjjjjj");
u32 rect_abstract_dtor_delete(u32 vtObjArg, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 vtObj = vtObjArg, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)&dk_rect_param_base_vtable;
    ((DkVtObj*)vtObj)->vt = r15;
    return ((u32(*)())func_00106420)();
}
}  // namespace n0031b8f0

// 0031b910 (was src/anon/tiny.cpp)
namespace n0031b910 {
extern u32 dk_rect_param_base_vtable asm("dk_rect_param_base_vtable");
/*TARGET 0031b910*/
void dk__Ft4__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13dk__Ft4__dtorjjjj");
void dk__Ft4__dtor(u32 vtObj, u32 a1, u32 a2, u32 a3) {  // set_vtbl_3486a8_d
    (void)a1;
    (void)a2;
    (void)a3;
    ((DkVtObj*)vtObj)->vt = (u32)&dk_rect_param_base_vtable;
}
}  // namespace n0031b910

// 0031b920 (was src/anon/tiny_auto80_harvest8_force0.cpp)
namespace n0031b920 {
u32 func_00106420(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_00106420jjjjjjjj");
extern u8 dk_rect_param_base_vtable asm("dk_rect_param_base_vtable");
/*TARGET 0031b920*/
u32 dk__Ft4__dtor_delete(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z20dk__Ft4__dtor_deletejjjjjjjj");
u32 dk__Ft4__dtor_delete(u32 vtObjArg, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 vtObj = vtObjArg, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)&dk_rect_param_base_vtable;
    ((DkVtObj*)vtObj)->vt = r15;
    return ((u32(*)())func_00106420)();
}
}  // namespace n0031b920
