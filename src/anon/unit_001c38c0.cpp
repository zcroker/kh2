/*
 * System overview: the glide, glide hover and air slide actions of the player.
 * What it does in the game: gliding (the Glide ability) blends forward speed with a hover height
 *   above the ground and plays a turn sound on sharp turns; the hover action slows down and rises by
 *   height; the air slide counts its timer down while the button is held.
 * Main functions: YS::ACTION_GLIDE::start, control, calc_movement; YS::ACTION_GLIDEHOVER::control,
 *   _control, calc_movement, calc_movement_y; YS::ACTION_AIRSLIDE::control; wlds_find (world progress
 *   lookup).
 * Globals: progress_wlds, wlds_find_result, dk_vsync_func_frame_time.
 * Connections: YS::ACTION_JUMP and YS::MOTION.
 * Struct layouts: src/anon/unit_001c38c0_structs.hpp.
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
#include "./unit_001c38c0_structs.hpp"

// ---- 001c38c0 from src/anon/batch_w66.cpp
namespace n001c38c0 {
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
void func_0017f5e0(u8*, s32, s32, f32, f32) asm("func_0017f5e0");
// Air slide action: counts its timer down while the move flag is held and ends the slide
// when it runs out.
void YS__ACTION_AIRSLIDE__control(u32, u8* p) asm("YS__ACTION_AIRSLIDE__control");
void YS__ACTION_AIRSLIDE__control(u32, u8* p) {
    if (0.0f < YS_PLAYER(p)->field_f4) {
        if (YS_PLAYER(p)->flags_10c & 4) YS_PLAYER(p)->field_f4 -= dk_vsync_func_frame_time;
        else YS_PLAYER(p)->field_f4 = 0.0f;
        if (YS_PLAYER(p)->field_f4 <= 0.0f) {
            YS_PLAYER(p)->field_f0 = YS_PLAYER(p)->field_f8;
            YS__MOTION__start_2(p + 320, 204, 0.0f, 0.0f);
            func_0017f5e0(p + 320, 4, 0, 8.0f, 0.0f);
        }
    }
}
}  // namespace n001c38c0

// ---- 001c3978 gap (vector damping, same family as 001c3b20)
namespace n001c3978 {
#define W3978_QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct V3978 {
    f32 x, y, z, w;
    V3978() {}
    V3978(const V3978& o) { W3978_QCOPY(this, &o); }
    V3978& operator=(const V3978& o) { if (this != &o) W3978_QCOPY(this, &o); return *this; }
    V3978 operator*(f32 k) const {
        V3978 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "f"(k) : "$8", "memory");
        return r;
    }
} __attribute__((aligned(16)));
struct O3978 { u8 pad[0x20]; V3978 v20; u8 p30[240 - 0x30]; f32 f240; };
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
V3978 func_001c3978(void* a, O3978* o) asm("func_001c3978");
V3978 func_001c3978(void* a, O3978* o) {
    o->v20 = o->v20 * o->f240;
    return o->v20 * dk_vsync_func_frame_time;
}
}  // namespace n001c3978

// ---- 001c39d0 from src/anon/batch_w80.cpp
namespace n001c39d0 {
struct HasF4 { u32 f0; f32 f4; };
struct U4_VO;
struct U4_VOVt { void* f0; void* f4; void* f8; void (*f12)(U4_VO*, void*, f32); };
struct U4_VO { U4_VOVt* vt; };
struct U4_Lim { u8 pad[56]; f32 f56; };
struct U4_Mover { u8 pad[12]; U4_VO* f12; u8 pad2[240 - 16]; U4_Lim* f240; u8 pad3[268 - 244]; u32 f268; u8 pad4[320 - 272]; u8 f320[4]; };
#define U4_W80_MAX(a, b) ((a) > (b) ? (a) : (b))
HasF4* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
f32 func_00184a90(U4_Mover*) asm("func_00184a90");
void YS__MOTION__start_2(u8*, u32, f32, f32) asm("YS__MOTION__start_2");
// Glide hover control: when flag 4 is clear, or the ground below is nearer than the limit, starts
// motion 4 and calls the action's vtable slot 3.
void YS__ACTION_GLIDEHOVER___control(void* self, U4_Mover* m) asm("YS__ACTION_GLIDEHOVER___control");
void YS__ACTION_GLIDEHOVER___control(void* self, U4_Mover* m) {
    if (m->f268 & 4) {
        f32 d = U4_W80_MAX(func_00184a90(m) - YS__OBJ__get_pos(m)->f4, 0.0f);
        if (!(d < m->f240->f56)) return;
    }
    YS__MOTION__start_2(m->f320, 4, 16.0f, 0.0f);
    m->f12->vt->f12(m->f12, m, 0.0f);
}
}  // namespace n001c39d0

// ---- 001c3aa0 from src/anon/batch_w53.cpp
namespace n001c3aa0 {
void func_0016bd60(u8*, u32) asm("func_0016bd60");
void func_0017f540(u8*, u32, f32, f32) asm("func_0017f540");
void YS__ACTION_GLIDEHOVER___control(u8*, u8*) asm("YS__ACTION_GLIDEHOVER___control");
// Glide hover control: when movement w is above 0 switches to action 18; otherwise starts motion
// 208 and runs the hover landing check.
void YS__ACTION_GLIDEHOVER__control(u8* a, u8* b) asm("YS__ACTION_GLIDEHOVER__control");
void YS__ACTION_GLIDEHOVER__control(u8* a, u8* b) {
    if (0.0f < YS_PLAYER(b)->movement[3]) {
        func_0016bd60(b, 18);
        return;
    }
    func_0017f540(b + 320, 208, 16.0f, 0.0f);
    YS__ACTION_GLIDEHOVER___control(a, b);
}
}  // namespace n001c3aa0

// ---- 001c3b20 from src/anon/batch_w1767.cpp
namespace n001c3b20 {
#define W1767_QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct W1767Vec {
    f32 x, y, z, w;
    W1767Vec() {}
    W1767Vec(const W1767Vec& o) { W1767_QCOPY(this, &o); }
    W1767Vec& operator=(const W1767Vec& o) { if (this != &o) W1767_QCOPY(this, &o); return *this; }
    W1767Vec operator*(f32 k) const {
        W1767Vec r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "f"(k) : "$8", "memory");
        return r;
    }
    W1767Vec& operator*=(f32 k) {
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(this), "f"(k) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct W1767Obj { u8 pad[0x20]; W1767Vec v20; };
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
f32 YS__ACTION_GLIDEHOVER__calc_movement_y(void*, W1767Obj*) asm("YS__ACTION_GLIDEHOVER__calc_movement_y");
// Glide hover action: slows the movement down and works out its height change for this frame.
W1767Vec YS__ACTION_GLIDEHOVER__calc_movement(void* a, W1767Obj* o) asm("YS__ACTION_GLIDEHOVER__calc_movement");
W1767Vec YS__ACTION_GLIDEHOVER__calc_movement(void* a, W1767Obj* o) {
    o->v20 *= 0.9f;
    W1767Vec t;
    t = o->v20;
    t.y = YS__ACTION_GLIDEHOVER__calc_movement_y(a, o);
    return t * dk_vsync_func_frame_time;
}
}  // namespace n001c3b20

// ---- 001c3ba8 from src/anon/batch_w90.cpp
namespace n001c3ba8 {
f32 func_00184a90(void*) asm("func_00184a90");
f32* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define HEIGHT(o) (func_00184a90(o) - YS__OBJ__get_pos(o)[1])
struct RangeParam { u8 pad[36]; f32 k; f32 off; f32 max; };
struct RangeObj { u8 pad[240]; RangeParam* p; };
static inline f32 Above(RangeObj* o) { f32 t = MAX(HEIGHT(o), 0.0f); return t - o->p->off; }
// Glide hover: returns the upward speed from the height above the ground, with a maximum.
f32 YS__ACTION_GLIDEHOVER__calc_movement_y(u32 unused, RangeObj* o) asm("YS__ACTION_GLIDEHOVER__calc_movement_y");
f32 YS__ACTION_GLIDEHOVER__calc_movement_y(u32 unused, RangeObj* o)
{
    f32 x = MAX(Above(o), 0.0f);
    return MIN(x * o->p->k, o->p->max);
}
}  // namespace n001c3ba8

// ---- 001c3ca8 from src/anon/tiny_auto80_queue.cpp
namespace n001c3ca8 {
void YS__ACTION_JUMP__start(...) asm("YS__ACTION_JUMP__start");
// Starts gliding: runs the jump start, then takes the turn speed from the glide table entry.
void YS__ACTION_GLIDE__start(void* a0, u8* a1) asm("_Z23YS__ACTION_GLIDE__startPvPh");
void YS__ACTION_GLIDE__start(void* a0, u8* a1) {
    u8* s0 = a1;
    YS__ACTION_JUMP__start(a0);
    YsGlideEntry* glideEntry = (YsGlideEntry*)(YS_PLAYER(s0)->field_f0_ptr);
    YS_PLAYER(s0)->turn_speed = glideEntry->turn_speed;
}
}  // namespace n001c3ca8

// ---- 001c3cd8 from src/anon/batch_w5.cpp
namespace n001c3cd8 {
void YS__ACTION_JUMP__end(u8*, u8*) asm("YS__ACTION_JUMP__end");
void YS__ACTION_GLIDE__end(u8* a, u8* b) asm("YS__ACTION_GLIDE__end");
void YS__ACTION_GLIDE__end(u8* a, u8* b) {
    YS_PLAYER(b)->turn_speed = ((YsPlayerParamRec*)YS_PLAYER(b)->param)->turn_speed;
    YS__ACTION_JUMP__end(a, b);
}
}  // namespace n001c3cd8

// ---- 001c3cf8 from src/anon/batch_w1830.cpp
// shared by the functions below (was copied into each namespace)
struct W1830QW;
struct W1830QW {
    f32 x, y, z, w;
    W1830QW() {}
    W1830QW(const W1830QW& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    W1830QW& operator=(const W1830QW& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));

namespace n001c3cf8 {
static inline f32 w1830_vdot(const W1830QW* a, const W1830QW* b) {
    f32 d;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0"
        : "=f"(d) : "r"(a), "r"(b) : "$8", "memory");
    return d;
}
static inline W1830QW w1830_vcross(const W1830QW& a, const W1830QW& b) {
    W1830QW r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf3, $vf0, $vf0\n\tvopmula.xyz ACC, $vf1, $vf2\n\tvopmsub.xyz $vf3, $vf2, $vf1\n\tsqc2 $vf3, 0(%0)"
        : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
struct W1830Obj1 { u8 p0[0x10]; W1830QW dir; u8 p20[0x140 - 0x20]; u8 snd[4]; };
W1830QW YS__OBJ__get_dir(void*) asm("YS__OBJ__get_dir");
void func_0017f540(f32, f32, void*, s32) asm("func_0017f540");
void YS__ACTION_GLIDEHOVER___control(s32, W1830Obj1*) asm("YS__ACTION_GLIDEHOVER___control");
// Glide control: plays a turn sound when the facing changes a lot, then runs the glide
// hover control.
void YS__ACTION_GLIDE__control(s32 a0, W1830Obj1* o) asm("YS__ACTION_GLIDE__control");
void YS__ACTION_GLIDE__control(s32 a0, W1830Obj1* o) {
    W1830QW c;
    s32 id = 0xcd;
    if (o->dir.w > 0.0f) {
        W1830QW t = YS__OBJ__get_dir(o);
        if (w1830_vdot(&t, &o->dir) < 0.98f) {
            c = w1830_vcross(YS__OBJ__get_dir(o), o->dir);
            if (c.y > 0.0f) id = 0xce; else id = 0xcf;
        }
    }
    func_0017f540(16.0f, 0.0f, o->snd, id);
    YS__ACTION_GLIDEHOVER___control(a0, o);
}
}  // namespace n001c3cf8

// ---- 001c3e20 from src/anon/batch_w1830.cpp
namespace n001c3e20 {
static inline f32 w1830_vlen(const W1830QW* v) {
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0"
        : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}
static inline W1830QW w1830_vscale(const W1830QW& a, f32 k) {
    W1830QW r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "f"(k) : "$8", "memory");
    return r;
}
struct W1830Prm { u8 p0[0x20]; f32 f20; u8 p24[0xc]; f32 f30; };
struct W1830Obj2 { u8 p0[0x20]; W1830QW v20; u8 p30[0xf0 - 0x30]; W1830Prm* prm; };
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
W1830QW YS__OBJ__get_dir(void*) asm("YS__OBJ__get_dir");
f32 YS__ACTION_GLIDEHOVER__calc_movement_y(void*, W1830Obj2*) asm("YS__ACTION_GLIDEHOVER__calc_movement_y");
// Glide action: works out the glide movement for this frame (forward speed blend plus
// the hover height).
W1830QW YS__ACTION_GLIDE__calc_movement(void* a1, W1830Obj2* o) asm("YS__ACTION_GLIDE__calc_movement");
W1830QW YS__ACTION_GLIDE__calc_movement(void* a1, W1830Obj2* o) {
    f32 k = o->prm->f30;
    f32 len = w1830_vlen(&o->v20);
    W1830QW c;
    c = w1830_vscale(YS__OBJ__get_dir(o), o->prm->f20 * (1.0f - k) + len * k);
    o->v20 = c;
    c.y = YS__ACTION_GLIDEHOVER__calc_movement_y(a1, o);
    return w1830_vscale(c, dk_vsync_func_frame_time);
}
}  // namespace n001c3e20

// ---- 001c3f48 from src/anon/tiny.cpp
namespace n001c3f48 {
extern u32 progress_wlds asm("progress_wlds");
void progress_table_set_wlds(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23progress_table_set_wldsjjjj");
void progress_table_set_wlds(u32 a0, u32 a1, u32 a2, u32 a3) {
    progress_wlds = (u32)a0;
}
}  // namespace n001c3f48

// ---- 001c3f58 (was whole asm, src/anon/asm_001c3f58.s): find the table entry with this id and the
// current kind, fill the static result record wlds_find_result from it and return the record.
// Two returns (one inside the loop, one after it) are what make the epilogue load the address as one `la`.
namespace n001c3f58 {
struct Ent { u8 id; u8 kind; u8 c; u8 d; };
struct Tbl { u32 pad; s32 count; Ent e[1]; };
struct S3 { u16 x, y, z; };
struct R { u8 a, b, c, pad; S3 s; };
struct Q { u8 x; u8 kind; };
extern Tbl* progress_wlds asm("progress_wlds");
extern R wlds_find_result asm("wlds_find_result");
Q* table_entry_ptr_b(s32) asm("table_entry_ptr_b");
R area_jump_target_build(u8 c, s32 id) asm("area_jump_target_build");
static inline void init3(S3* s, u32 a, u32 m) { s->x = a; s->y = m; s->z = m; }
// Finds the world progress entry for script id `id` and builds its place result (direct
// ids, or a looked-up place for codes 51 and above). Returns the shared result buffer.
R* wlds_find(s32 id) asm("wlds_find");
R* wlds_find(s32 id) {
    Q* q = table_entry_ptr_b(id);
    Ent* e = progress_wlds->e;
    for (s32 i = 0; i < progress_wlds->count; i++, e++) {
        if (e->id == id && e->kind == q->kind) {
            u8 c = e->c;
            if (c < 51) {
                u8 d = e->d;
                wlds_find_result.a = id;
                wlds_find_result.b = c;
                wlds_find_result.c = d;
                init3(&wlds_find_result.s, 0xffff, 0xffff);
            } else {
                wlds_find_result = area_jump_target_build(c, id);
            }
            return &wlds_find_result;
        }
    }
    return &wlds_find_result;
}
}  // namespace n001c3f58
