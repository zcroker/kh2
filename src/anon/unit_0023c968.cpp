/*
 * System overview: the end of the 2D layout code (YI::LAYOUT) and pad vibration (YI::VIBRATION).
 * What it does in the game: advances every sequence of a menu layout by one frame (loop or
 *   one-shot) and draws them at the layout offset; the vibration code plays the controller rumble
 *   patterns as a two-track key animation run by its own task.
 * Main functions: YI::LAYOUT::Control, Draw, GetLoopMode; YI::VIBRATION::Create, Management and the
 *   other vibration task methods.
 * Globals: yi_vibration_vtable, yi_vibration_active, yi_vibration_task_state, yi_vibration_timer,
 *   dk_vsync_frame_time.
 * Connections: YI::SEQUENCE, YI::IMAGE_CACHE, the task system and the pad library.
 * Struct layouts: src/anon/unit_0023c968_structs.hpp.
 */
// Linked unit 0x0023c968-0x0023d260: YI::LAYOUT tail, YI::VIBRATION, menu state (gap functions written here).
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
#include "../ishi/sequence.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/menu_obj.hpp"
#include "../tozawa/layout.hpp"
#include "../tozawa/laymsg.hpp"
#include "../tozawa/layfile.hpp"
#include "../tozawa/file_address_layout.hpp"
#include "../tozawa/mcard.hpp"
#include "unit_0023c968_structs.hpp"

// 0023c968 (was gap)
namespace n0023c968 {
u32 func_0023c968(u8* p) asm("func_0023c968");
u32 func_0023c968(u8* p) { return (u32)(((U23C968_Layout*)p)->state - 2) < 2; }
}  // namespace n0023c968

// 0023c978 (was src/anon/auto80_199_queue.cpp)
namespace n0023c978 {
// Returns the loop mode of the current animation of a 2D layout.
/*TARGET 0023c978*/
u32 YI__LAYOUT__GetLoopMode(void* a0) asm("_Z23YI__LAYOUT__GetLoopModePv");
u32 YI__LAYOUT__GetLoopMode(void* a0) {
    u8* s2;
    u8* s1;
    u8* s0;
    s32 s3;

    s2 = (u8*)a0;
    s3 = 0;

    s1 = (u8*)(((U23C968_Layout*)s2)->anim_tab + (((U23C968_Layout*)s2)->anim_index * 20u));
    s0 = (u8*)(((U23C968_Layout*)s2)->seq_tab + ((u32)((U23C968_AnimRec*)s1)->first * 24u));

    if (((U23C968_AnimRec*)s1)->count != 0) {
        for (;;) {
            u32 idx;
            u32 v0;

            idx = ((U23C968_SeqRec*)s0)->seq_index;
            v0 = func_00239d30((void*)(((U23C968_Layout*)s2)->sequences + (idx * 344u)), ((U23C968_SeqRec*)s0)->field_8);
            s0 += 24;
            if (v0 != 0) {
                return 1;
            }
            s3 += 1;
            if (s3 < (s32)((U23C968_AnimRec*)s1)->count) {
                continue;
            }
            break;
        }
    }

    return 0;
}
}  // namespace n0023c978

// 0023ca30 (was src/anon/tiny_auto80_solver.cpp)
namespace n0023ca30 {
// Menu layout: returns a field of animation record `a1` in the layout's current
// animation set.
/*TARGET 0023ca30*/
u32 yi_layout_get_anim_field(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z24yi_layout_get_anim_fieldjjjjjjjj");
u32 yi_layout_get_anim_field(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 n = ((U23C968_Layout*)a0)->anim_index;
    u32 scale = 20;
    u32 base = ((U23C968_Layout*)a0)->anim_tab;
    a1 <<= 2;
    n *= scale;
    n += base;
    a1 += n;
    return ((U23C968_AnimRec*)a1)->field_8[0];
}
}  // namespace n0023ca30

// 0023ca58 (was gap)
namespace n0023ca58 {
void func_0023ca58(U23C968_Layout* p, s32* x, s32* y) asm("func_0023ca58");
void func_0023ca58(U23C968_Layout* p, s32* x, s32* y) {
    *x = p->x;
    *y = p->y;
}
}  // namespace n0023ca58

// 0023ca70 (was src/anon/tiny.cpp)
namespace n0023ca70 {
/*TARGET 0023ca70*/
// 0x00237238: definition moved into src/anon/unit_00237068.cpp

void func_0023ca70(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0023ca70jjjj");
// 0x00237238: definition moved into src/anon/unit_00237068.cpp

void func_0023ca70(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a3;
    ((U23C968_Layout*)a0)->x = a1;
    ((U23C968_Layout*)a0)->y = a2;
}
}  // namespace n0023ca70

// 0023ca80 (was src/anon/batch_w283.cpp)
namespace n0023ca80 {
struct W283_WT {
    u8 pad0[12];
    void (*cb)(void);
    u8* tbl24;
    u8* tbl20;
    u8 pad24[24];
    u8* arr;
    s32 count;
    s32 state;
    f32 t0;
    f32 t1;
    f32 max;
    f32 speed;
    s32 idx;
    u8 noLoop;
};
// 0x001ee0a0: definition moved into src/anon/unit_001ec098.cpp

extern f32 dk_vsync_frame_time asm("dk_vsync_frame_time");
void func_0023c598(void*) asm("_Z13func_0023c598Pv");
void YI__SEQUENCE__Control(void*) asm("YI__SEQUENCE__Control");
s32 W283_GetPlayMode(void*) asm("_ZN2YI8SEQUENCE11GetPlayModeEv");
void YI__LAYOUT__Control(W283_WT* p, u32, u32, u32) asm("_Z19YI__LAYOUT__Controljjjj");
// Advances all sequences of a 2D layout by one frame, handling the play mode (loop or
// one-shot) and calling the end callback.
/*TARGET 0023ca80*/
void YI__LAYOUT__Control(W283_WT* p, u32, u32, u32) asm("_Z19YI__LAYOUT__Controljjjj");
void YI__LAYOUT__Control(W283_WT* p, u32, u32, u32) {
    { f32* t = &p->t0; *t += dk_vsync_frame_time * p->speed; }
    switch (p->state) {
    case 1:
        p->state = 2;
        func_0023c598(p);
        break;
    case 2:
        p->t1 += dk_vsync_frame_time * p->speed;
        if (p->max <= p->t1 && p->noLoop == 0) {
            p->state = 3;
            p->t1 = p->max - 1.0f;
            if (p->cb) p->cb();
        }
        break;
    case 0:
        return;
    default:
        return;
    }
    u16* ent = (u16*)(p->tbl20 + p->idx * 20);
    u8* e = p->tbl24 + *ent * 24;
    s32 busy = 0;
    for (s32 i = 0; i < p->count; i++, e += 24) {
        u8* o = p->arr + i * 344;
        if ((f32)((U23C968_SeqRec*)e)->start <= p->t1) {
            YI__SEQUENCE__Control(o);
            if (W283_GetPlayMode(o)) busy = 1;
        } else {
            busy = 1;
        }
    }
    if (!busy) p->state = 3;
}
}  // namespace n0023ca80

// 0023cc18 (was src/anon/batch_w265.cpp)
namespace n0023cc18 {
// 0x0029ac00: definition moved into src/anon/unit_00299920.cpp
struct I265 { s32 id; s32 b; s32 c; s32 n; s32 x; s32 y; };
struct O265 { u8 pad[64]; s32 h; u8 pad2[260]; s32 x; s32 y; u8 pad3[8]; };
struct P265 { u8 pad[16]; u8* tbl; u8* recs; u8 pad2[24]; O265* objs; s32 cnt; s32 st; u8 padx[4]; f32 lim; u8 pad3[8]; s32 sel; u8 pad4[4]; s32 dx; s32 dy; };
void YI__IMAGE_CACHE__Clear(void) asm("YI__IMAGE_CACHE__Clear");
// clear_64_entries_24
void func_00236830(s32) asm("func_00236830");
void YI__SEQUENCE__Draw(O265*) asm("YI__SEQUENCE__Draw");
void YI__IMAGE__ResetGS(void) asm("YI__IMAGE__ResetGS");
// Draws a layout: clears the image cache, then draws each of its sequence objects at the
// layout offset, and resets the GS state.
/*TARGET 0023cc18*/
void YI__LAYOUT__Draw(P265* p) asm("YI__LAYOUT__Draw");
void YI__LAYOUT__Draw(P265* p) {
    I265* it;
    s32 last;
    s32 off;
    s32 i;
    if (p->st < 0) return;
    if (p->st < 2) return;
    if (p->st >= 4) return;
    { s32 k = p->sel * 20; u8* r = p->recs; it = (I265*)(p->tbl + ((U23C968_AnimRec*)(r + k))->first * 24); }
    YI__IMAGE_CACHE__Clear();  // clear_64_entries_24
    last = -1;
    for (i = 0; i < p->cnt; i++, it++) {
        O265* o = &p->objs[i];
        if ((f32)it->n <= p->lim) {
            if (last != it->id) {
                last = it->id;
                func_00236830(o->h);
            }
            s32 nx = it->x + p->dx;
            s32 ny = it->y + p->dy;
            o->x = nx;
            o->y = ny;
            YI__SEQUENCE__Draw(o);
        }
    }
    YI__IMAGE__ResetGS();
}
}  // namespace n0023cc18

// 0023cd58 (was gap)
namespace n0023cd58 {
extern u32 yi_vibration_vtable asm("yi_vibration_vtable");
void func_0023cd58(U23C968_VObj* a0) asm("func_0023cd58");
void func_0023cd58(U23C968_VObj* a0) {
    a0->vt = (u32)&yi_vibration_vtable;
}
}  // namespace n0023cd58

// 0023cd68 (was src/anon/tiny.cpp)
namespace n0023cd68 {
extern u32 yi_vibration_vtable asm("yi_vibration_vtable");
/*TARGET 0023cd68*/
void func_0023cd68(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0023cd68jjjj");
void func_0023cd68(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    ((U23C968_VObj*)a0)->vt = (u32)&yi_vibration_vtable;
}
}  // namespace n0023cd68

// 0023cd78 (was gap)
namespace n0023cd78 {
extern u32 yi_vibration_vtable asm("yi_vibration_vtable");
void func_0023cd78(U23C968_VObj* a0) asm("func_0023cd78");
void func_0023cd78(U23C968_VObj* a0) {
    a0->vt = (u32)&yi_vibration_vtable;
}
}  // namespace n0023cd78

// 0023cd88 (was gap)
namespace n0023cd88 {
extern u32 yi_vibration_vtable asm("yi_vibration_vtable");
void func_0023cd88(U23C968_VObj* a0) asm("func_0023cd88");
void func_0023cd88(U23C968_VObj* a0) {
    a0->vt = (u32)&yi_vibration_vtable;
}
}  // namespace n0023cd88

// 0023cd98 (was src/anon/tiny_auto80_harvest8_force0.cpp)
namespace n0023cd98 {
u32 func_00106420(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_00106420jjjjjjjj");
extern u8 yi_vibration_vtable asm("yi_vibration_vtable");
/*TARGET 0023cd98*/
// 0x00237258: definition moved into src/anon/unit_00237068.cpp

u32 YI__VIBRATION__dtor_delete(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z26YI__VIBRATION__dtor_deletejjjjjjjj");
// 0x00237258: definition moved into src/anon/unit_00237068.cpp

u32 YI__VIBRATION__dtor_delete(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)&yi_vibration_vtable;
    ((U23C968_VObj*)r4)->vt = r15;
    return ((u32(*)())func_00106420)();
}
}  // namespace n0023cd98

// 0023cdb8 (was src/anon/batch_w1.cpp)
namespace n0023cdb8 {
extern s32 yi_vibration_enabled asm("yi_vibration_enabled");
extern s32 yi_vibration_active asm("yi_vibration_active");
extern s32 yi_vibration_task_state asm("yi_vibration_task_state");
/*TARGET 0023cdb8*/
// 0x002282d8: definition moved into src/anon/unit_00224780.cpp

void YI__VIBRATION__Reset(void) asm("YI__VIBRATION__Reset");
// 0x002282d8: definition moved into src/anon/unit_00224780.cpp

void YI__VIBRATION__Reset(void) {
    yi_vibration_enabled = 1;
    yi_vibration_active = 0;
    yi_vibration_task_state = 0;
}
}  // namespace n0023cdb8

// 0023cdd8 (was gap)
namespace n0023cdd8 {
extern s32 yi_vibration_task_state asm("yi_vibration_task_state");
void func_0023cdd8(void) asm("func_0023cdd8");
void func_0023cdd8(void) { yi_vibration_task_state = 0; }
}  // namespace n0023cdd8

// 0023cde8 (was src/anon/batch_wcx2.cpp)
namespace n0023cde8 {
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
// 0022bc08: moved to src/sasa/event_movie.cpp (linked unit)

struct Hdr49 { u8 pad[8]; s32 n0; s32 o0; s32 n1; s32 o1; };
struct Thr49 { u8 pad[48]; void* fn; };
struct Th49 { u32 pad; u32 id; };
union U49 { Hdr49* p; u8 c; };
extern U49 yi_vibration_header asm("yi_vibration_header");
extern s32 yi_vibration_data[2] asm("yi_vibration_data");
extern s32 yi_vibration_counts[2] asm("yi_vibration_counts");
extern s32 yi_vibration_active asm("yi_vibration_active");
extern s32 yi_vibration_timer asm("yi_vibration_timer");
extern s32 yi_vibration_length asm("yi_vibration_length");
extern s32 yi_vibration_task_state asm("yi_vibration_task_state");
s32 func_00102c80(void) asm("func_00102c80");
Th49* func_00104190(void) asm("func_00104190");
void GAME_MODE__getExecMode(s32*) asm("GAME_MODE__getExecMode");
Thr49* func_00102c18__79184(s32, s32, void*) asm("func_00102c18");
Thr49* func_00102788(u32, s32, s32, void*) asm("func_00102788");
void func_0023cf60(void) asm("func_0023cf60");
void func_0023cdd8(void) asm("func_0023cdd8");
// Starts pad vibration data `h`: stores its two pattern tables, finds the longest step time and,
// if the vibration task is not running yet, creates it in the current game mode's thread. Always
// returns 1.
/*TARGET 0023cde8*/
s32 YI__VIBRATION__Create(Hdr49* h) asm("YI__VIBRATION__Create");
s32 YI__VIBRATION__Create(Hdr49* h)
{
    yi_vibration_header.p = h;
    yi_vibration_data[0] = (s32)h + h->o0;
    yi_vibration_data[1] = (s32)h + h->o1;
    yi_vibration_counts[0] = h->n0;
    yi_vibration_counts[1] = h->n1;
    yi_vibration_active = 1;
    yi_vibration_timer = 0;
    yi_vibration_length = 0;
    for (s32 i = 0; i < 2; i++) {
        s32* p = (s32*)yi_vibration_data[i];
        for (s32 n = yi_vibration_counts[i]; n > 0; n--, p += 2) {
            if (yi_vibration_length < *p) yi_vibration_length = *p;
        }
    }
    if (yi_vibration_task_state) return 1;
    Thr49* t = 0;
    s32 cur[4];
    s32 a = func_00102c80();
    Th49* b = func_00104190();
    yi_vibration_task_state = 1;
    GAME_MODE__getExecMode(cur);
    if (cur[0] == a) t = func_00102c18__79184(0, 15000, (void*)func_0023cf60);
    else if (cur[0] == (s32)b) t = func_00102788(b->id, 0, 15000, (void*)func_0023cf60);
    t->fn = (void*)func_0023cdd8;
    return 1;
}
}  // namespace n0023cde8

// 0023cf60 (was gap)
namespace n0023cf60 {
extern s32 yi_vibration_task_state asm("yi_vibration_task_state");
extern s32 yi_vibration_active asm("yi_vibration_active");
void YI__VIBRATION__Management(void*) asm("YI__VIBRATION__Management");
void TASK__kill(void*) asm("TASK__kill");
void func_0023cf60(void* p) asm("func_0023cf60");
void func_0023cf60(void* p) {
    YI__VIBRATION__Management(p);
    if (yi_vibration_task_state == 2 || yi_vibration_active == 0) TASK__kill(p);
}
}  // namespace n0023cf60

// 0023cfb8 (was src/anon/batch_w1985_nsa.cpp)
namespace n0023cfb8 {
typedef struct { s32 t; s32 v; } W1985Key;
typedef struct { u8 pad[0x40]; } W1985Obj;
typedef struct { u8 pad[4]; u8 y; } W1985Byte;
extern s32 yi_vibration_counts[2] asm("yi_vibration_counts");
extern W1985Key* yi_vibration_data[2] asm("yi_vibration_data");
extern s32 yi_vibration_active asm("yi_vibration_active");
extern f32 yi_vibration_timer asm("yi_vibration_timer");
extern s32 yi_vibration_length asm("yi_vibration_length");
extern s32 yi_vibration_enabled asm("yi_vibration_enabled");
extern f32 dk_vsync_frame_time asm("dk_vsync_frame_time");
W1985Obj* entry384_get(s32) asm("entry384_get");
/*TARGET 0023cfb8*/
// Steps a two-track key animation and writes the interpolated values to bytes 0x44/0x45.
void YI__VIBRATION__Management(void) asm("YI__VIBRATION__Management");
// Steps a two-track key animation and writes the interpolated values to bytes 0x44/0x45.
void YI__VIBRATION__Management(void) {
    s32 i;
    switch (yi_vibration_active) {
    case 1: yi_vibration_active = 2; yi_vibration_timer = 0.0f; break;
    case 2: yi_vibration_timer += dk_vsync_frame_time * 0.5f; break;
    case 0: default: return;
    }
    if ((f32)yi_vibration_length <= yi_vibration_timer) { yi_vibration_active = 0; yi_vibration_timer = (f32)(yi_vibration_length - 1); }
    if (yi_vibration_enabled == 0) return;
    for (i = 0; i < 2; i++) {
        W1985Key* k = yi_vibration_data[i] + 1;
        s32 j;
        if (yi_vibration_timer < (f32)k[-1].t) continue;
        for (j = yi_vibration_counts[i] - 1; j > 0; j--, k++) {
            if (yi_vibration_timer <= (f32)k[0].t) {
                f32 t1 = (f32)k[0].t;
                f32 t0 = (f32)k[-1].t;
                f32 d = t1 - t0;
                f32 r;
                if (d != 0.0f) r = (yi_vibration_timer - (f32)k[-1].t) / d; else r = 1.0f;
                {
                    s32 a = k[-1].v;
                    s32 b = k[0].v;
                    ((W1985Byte*)((u32)entry384_get(0) + (i + 0x40)))->y = a + (s32)((f32)(b - a) * r);
                }
                break;
            }
        }
    }
}
}  // namespace n0023cfb8

// 0023d1b0 (was gap)
namespace n0023d1b0 {
extern s32 yi_vibration_active asm("yi_vibration_active");
void func_0023d1b0(void) asm("func_0023d1b0");
void func_0023d1b0(void) { if (yi_vibration_active == 2) yi_vibration_active = 1; }
}  // namespace n0023d1b0

// 0023d1d0 (was src/anon/tiny.cpp)
namespace n0023d1d0 {
extern u32 yi_vibration_enabled asm("yi_vibration_enabled");
/*TARGET 0023d1d0*/
// 0x002373a8: definition moved into src/anon/unit_00237068.cpp

void YI__VIBRATION__Enable(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21YI__VIBRATION__Enablejjjj");
// 0x002373a8: definition moved into src/anon/unit_00237068.cpp

void YI__VIBRATION__Enable(u32 a0, u32 a1, u32 a2, u32 a3) {  // set_global_word1
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    yi_vibration_enabled = (u32)((s32)1);
}
}  // namespace n0023d1d0

// 0023d1e0 (was src/anon/tiny.cpp)
namespace n0023d1e0 {
/*TARGET 0023d1e0*/
// 0x00237ad8: definition moved into src/anon/unit_00237068.cpp

void YI__VIBRATION__Disable(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22YI__VIBRATION__Disablejjjj");
// 0x00237ad8: definition moved into src/anon/unit_00237068.cpp

extern u32 yi_vibration_enabled asm("yi_vibration_enabled");
void YI__VIBRATION__Disable(u32 a0, u32 a1, u32 a2, u32 a3) {  // zero_global_d
    yi_vibration_enabled = 0;
}
}  // namespace n0023d1e0

// 0023d1f0 (was gap)
namespace n0023d1f0 {
extern s32 yi_vibration_active asm("yi_vibration_active");
void func_0023d1f0(void) asm("func_0023d1f0");
void func_0023d1f0(void) { if (yi_vibration_active != 0) yi_vibration_active = 3; }
void func_0023d210(void) asm("func_0023d210");
void func_0023d210(void) { if (yi_vibration_active != 0) yi_vibration_active = 2; }
}  // namespace n0023d1f0

// 0023d230 (was src/anon/tiny.cpp)
namespace n0023d230 {
/*TARGET 0023d230*/
void YI__VIBRATION__Stop(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19YI__VIBRATION__Stopjjjj");
extern u32 yi_vibration_active asm("yi_vibration_active");
void YI__VIBRATION__Stop(u32 a0, u32 a1, u32 a2, u32 a3) {
    yi_vibration_active = 0;
}
}  // namespace n0023d230

// 0023d240 (was src/anon/tiny.cpp)
namespace n0023d240 {
extern u32 yi_vibration_active asm("yi_vibration_active");
/*TARGET 0023d240*/
u32 YI__VIBRATION__IsBusy(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21YI__VIBRATION__IsBusyjjjj");
u32 YI__VIBRATION__IsBusy(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (yi_vibration_active != 0);
}
}  // namespace n0023d240

// 0023d250 (was gap)
namespace n0023d250 {
extern s32 yi_vibration_length asm("yi_vibration_length");
s32 func_0023d250(void) asm("func_0023d250");
s32 func_0023d250(void) { return yi_vibration_length; }
}  // namespace n0023d250

