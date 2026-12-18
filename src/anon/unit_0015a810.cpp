/*
 * System overview: on-screen billboards (dk::BILLBOARD_*) and view-blocking collision
 *   (dk::BlindCollision).
 * What it does in the game: billboards are short messages such as the place name shown on entering
 *   an area and the "can't do that" reason message; each has a show time, ends during events or game
 *   over and draws its sprite and text. The blind collision spheres are tested against a segment,
 *   probably to see whether something blocks the camera's view.
 * Main functions: dk::BlindCollision::make, exit, blind_collision_test_segment;
 *   dk::BILLBOARD_BASE::create, update; dk::BILLBOARD::DrawPlace, DrawDisableReason;
 *   dk::BILLBOARD_PLACE::update, dk::BILLBOARD_DISABLE_REASON::update.
 * Globals: dk_blind_collision_buf, area_current, ys_status_flags.
 * Struct layouts: src/anon/unit_0015a810_structs.hpp.
 */
// Linked unit (extracted from the matched per-function sources).
#include "../common/types.h"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../kn/fvector.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "unit_0015a810_structs.hpp"
#include <stdarg.h>

// ---- 0x0015a810 (src/anon/batch_w12.cpp)
namespace n0015a810 {
void* func_001050c8(void) asm("func_001050c8");
extern s32 dk_blind_collision_buf asm("dk_blind_collision_buf");
void dk__BlindCollision__init(void) asm("dk__BlindCollision__init");
void dk__BlindCollision__init(void) {
    void* a = func_001050c8();
    dk_blind_collision_buf = (*(s32 (**)(void*, s32, s32))*(void**)a)(a, 0x800, 0);
}
}  // namespace n0015a810

// ---- 0x0015a850 (src/anon/tiny_auto80_queue.cpp)
namespace n0015a850 {
ObjCommon_001050c8* func_001050c8(void) asm("func_001050c8");
ObjCommon_001050c8* func_001050c8(void) asm("func_001050c8");
extern u32 dk_blind_collision_buf asm("dk_blind_collision_buf");
// Frees the blind collision buffer.
void dk__BlindCollision__exit() asm("dk__BlindCollision__exit");
void dk__BlindCollision__exit() {
    u32 v = dk_blind_collision_buf;
    if (v != 0) {
        Obj0015a850* o = func_001050c8();
        o->vtbl->fn4(o, dk_blind_collision_buf);
        dk_blind_collision_buf = 0;
    }
}
}  // namespace n0015a850

// ---- 0x0015a8a0 (src/anon/batch_w9.cpp)
namespace n0015a8a0 {
u32 YS__OBJ__collect_collisions18(u32, u32) asm("YS__OBJ__collect_collisions18");
extern u32 dk_blind_collision_buf asm("dk_blind_collision_buf");
extern u32 dk_blind_collision_count asm("dk_blind_collision_count");
void bc_make(void) asm("_ZN2dk14BlindCollision4makeEv");
void bc_make(void) asm("_ZN2dk14BlindCollision4makeEv");
void bc_make(void) {
    dk_blind_collision_count = YS__OBJ__collect_collisions18(dk_blind_collision_buf, 64);
}
}  // namespace n0015a8a0

// ---- 0x0015a8d0 (src/anon/batch_w1959.cpp)
namespace n0015a8d0 {
#define W1959QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct W1959V {
    f32 x, y, z, w;
    W1959V() {}
    W1959V(const W1959V& o) { W1959QCOPY(this, &o); }
    W1959V& operator=(const W1959V& o) { if (this != &o) W1959QCOPY(this, &o); return *this; }
    void sub(const W1959V& a, const W1959V& b) {
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(this), "r"(&a), "r"(&b) : "memory");
    }
    W1959V operator-(const W1959V& b) const {
        W1959V r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    f32 length() const {
        f32 len;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
} __attribute__((aligned(16)));
struct W1959Sphere { W1959V c; f32 r; };
struct W1959Item { u32 pad0; f32 r; u32 pad8[2]; W1959V c; };
extern W1959Item* dk_blind_collision_buf asm("dk_blind_collision_buf");
extern s32 dk_blind_collision_count asm("dk_blind_collision_count");
s32 vec3_distance(W1959Sphere*, W1959V*, f32*) asm("vec3_distance");
s32 sphere_segment_collide(W1959Sphere*, W1959V*, W1959V*) asm("sphere_segment_collide");
// Tests segment `seg` against the blind (view-blocking) collision spheres. Returns
// nonzero and writes the hit to `out` on a hit.
s32 blind_collision_test_segment(W1959V* seg, W1959V* out) asm("blind_collision_test_segment");
s32 blind_collision_test_segment(W1959V* seg, W1959V* out) {
    W1959V a = seg[0];
    W1959V b = seg[1];
    W1959V q;
    W1959V d;
    d.sub(seg[1], seg[0]);
    f32 len = d.length();
    W1959Item* it = dk_blind_collision_buf;
    s32 found = 0;
    s32 i;
    for (i = 0; i < dk_blind_collision_count; i++) {
        W1959Sphere s;
        W1959V x;
        W1959V y;
        f32 t;
        f32 r = it->r;
        s.c = it->c;
        s.r = r;
        if (vec3_distance(&s, &a, &t)) continue;
        if (sphere_segment_collide(&s, &a, &q)) {
            x = a;
            y = q;
            d.sub(y, x);
            if (d.length() < len) {
                b = q;
                *out = b;
                found = 1;
            }
        }
        it++;
    }
    return found;
}
}  // namespace n0015a8d0

// ---- 0x0015aa98 (src/anon/batch_w61.cpp)
namespace n0015aa98 {
void func_001391c8(void*, u32, u32) asm("func_001391c8");
// Billboard create: builds its 2D object and stores its message and show time.
void dk__BILLBOARD_BASE__create(u8* p, u32 a, u32 b, f32 f) asm("dk__BILLBOARD_BASE__create");
void dk__BILLBOARD_BASE__create(u8* p, u32 a, u32 b, f32 f) {
    func_001391c8(p, 11000, 0);
    ((DkBillboardBase*)p)->msg = a;
    ((DkBillboardBase*)p)->timer = f;
    ((DkBillboardBase*)p)->field_20 = b;
}
}  // namespace n0015aa98

// ---- 0x0015aaf8 (src/anon/batch_w36.cpp)
namespace n0015aaf8 {
typedef void (*VFn)(void*);
s32 func_00197920(u8*) asm("func_00197920");
extern f32 dk_vsync_frame_time asm("dk_vsync_frame_time");
// Billboard update: ends the billboard (vtable slot 5) when func_00197920 says so; otherwise ends
// it once the timer reaches zero, and counts the timer down.
void dk__BILLBOARD_BASE__update(u8* p) asm("dk__BILLBOARD_BASE__update");
void dk__BILLBOARD_BASE__update(u8* p) {
    if (func_00197920(p)) {
        ((VFn)(*(void***)p)[5])(p);
        return;
    }
    if (((DkBillboardBase*)p)->timer <= 0.0f) ((VFn)(*(void***)p)[5])(p);
    ((DkBillboardBase*)p)->timer = ((DkBillboardBase*)p)->timer - dk_vsync_frame_time;
}
}  // namespace n0015aaf8

// ---- 0x0015ab70 (gap, written here)
namespace n0015ab70 {
void YS__MESSAGEDRAW__Draw(s32, u32, s32, s32, u32, s32, s32) asm("YS__MESSAGEDRAW__Draw");
extern "C" void func_0015ab70(u8* o) { YS__MESSAGEDRAW__Draw(2, ((DkBillboardBase*)o)->msg, 256, 384, 0x80ffffff, 0, 4); }
}

// ---- 0x0015aba8 (src/anon/batch_w89.cpp)
namespace n0015aba8 {
void dk__Sprite__create(u8*, u32, u32, s32, u32, u32) asm("dk__Sprite__create");
extern u8 area_current asm("area_current");
void YI__IMAGE__Init(u8*) asm("YI__IMAGE__Init");
void YI__IMAGE__InitLoadImage(u8*) asm("YI__IMAGE__InitLoadImage");
s32 func_00105c30(void) asm("func_00105c30");
s32 func_00241ed8(u8) asm("func_00241ed8");
void dk__Sprite__create(u8*, u32, u32, s32, u32, u32) asm("dk__Sprite__create");
// Billboard: loads its image and creates its sprite, skipping the area check in some
// game modes.
void dk__BILLBOARD__DrawPlace(u8* o, u32 a1, u32 a2) asm("dk__BILLBOARD__DrawPlace");
void dk__BILLBOARD__DrawPlace(u8* o, u32 a1, u32 a2) {
    u8* s = ((DkBillboardPlace*)o)->image;
    s32 skip = 0;
    s32 x = 0;
    YI__IMAGE__Init(s);
    YI__IMAGE__InitLoadImage(s);  // obj_dispatch_bitfield64
    if (func_00105c30() == 1 || func_00105c30() == 8) skip = 1;
    if (!(u8)skip) x = func_00241ed8(area_current) != 0;
    dk__Sprite__create(o, 20000, a2, (s32)s, x, 0);
}
}  // namespace n0015aba8

// ---- 0x0015ac68 (src/anon/batch_w36.cpp)
namespace n0015ac68 {
typedef void (*VFn)(void*);
s32 func_00197920(u8*) asm("func_00197920");
s32 func_001ad938(void) asm("func_001ad938");
struct Flags34f240 { u32 b0 : 1; };
extern Flags34f240 ys_status_flags asm("ys_status_flags");
void dk__Sprite__update(u8*) asm("dk__Sprite__update");
// Place name billboard update: ends it during events, game over or when told to, else updates the sprite.
void dk__BILLBOARD_PLACE__update(u8* p) asm("dk__BILLBOARD_PLACE__update");
void dk__BILLBOARD_PLACE__update(u8* p) {
    if (func_00197920(p) || func_001ad938() || (u8)ys_status_flags.b0) {
        ((VFn)(*(void***)p)[5])(p);
        return;
    }
    dk__Sprite__update(p);
}
}  // namespace n0015ac68

// ---- 0x0015ace0 (gap, written here)
namespace n0015ace0 {
s32 func_00139538(u8*) asm("func_00139538");
void to_236830(u8*) asm("to_236830");
void dk__Sprite__draw(u8*) asm("dk__Sprite__draw");
extern "C" void func_0015ace0(u8* o) {
    if (func_00139538(o)) return;
    to_236830(((DkBillboardPlace*)o)->image);
    dk__Sprite__draw(o);
}
}

// ---- 0x0015ad28 (src/anon/auto80_199_queue.cpp)
namespace n0015ad28 {
// Draws the billboard's message if its 2D object is shown.
void func_0015ad28(u32 billboardBaseArg) asm("_ZN2dk17BILLBOARD_PLACE_M4drawEv");
void func_0015ad28(u32 billboardBaseArg) {
    u32 billboardBase = billboardBaseArg;
    if (func_00139538(billboardBase) != 0) {
        return;
    }
    YS__MESSAGEDRAW__Draw(2, ((DkBillboardBase*)billboardBase)->msg, 256, 192, 0x80ffffff, 0, 4);
}
}  // namespace n0015ad28

// ---- 0x0015ad80 (src/anon/auto80_199_queue.cpp)
namespace n0015ad80 {
void func_00138d60(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) asm("func_00138d60");
// Shows a "can't do that" reason billboard with message `a1` for the given time.
void dk__BILLBOARD__DrawDisableReason(u32 billboardDisableReasonArg, u32 a1, f32 timerArg) asm("dk__BILLBOARD__DrawDisableReason");
void dk__BILLBOARD__DrawDisableReason(u32 billboardDisableReasonArg, u32 a1, f32 timerArg) {
    u32 billboardDisableReason = billboardDisableReasonArg;
    u32 s2 = a1;
    f32 timer = timerArg;
    u32 s0;
    u32 v0;

    s0 = func_0013a7e8(1);
    v0 = func_0013d7e0();
    ((DkBillboardDisableReason*)billboardDisableReason)->timer = timer;
    func_00138d60(billboardDisableReason, 10000, s0, v0, 47, s2, 0);
    ((DkBillboardDisableReason*)billboardDisableReason)->msg.font_type = 1;
}
}  // namespace n0015ad80

// ---- 0x0015ae00 (src/anon/batch_w233.cpp)
namespace n0015ae00 {
extern f32 dk_vsync_frame_time asm("dk_vsync_frame_time");
s32 func_00197920(void*) asm("func_00197920");
void func_00138c10(void*, s32) asm("func_00138c10");
void dk__SpriteMessage__update(void*) asm("dk__SpriteMessage__update");
struct V15ae { u8 p[20]; void (*f5)(void*); };
// Billboard "can't do that" reason message: counts down, then replays its animation, and
// updates the message.
void dk__BILLBOARD_DISABLE_REASON__update(u8* a) asm("dk__BILLBOARD_DISABLE_REASON__update");
void dk__BILLBOARD_DISABLE_REASON__update(u8* a) {
    if (func_00197920(a)) {
        (*(V15ae**)a)->f5(a);
        return;
    }
    f32 f = ((DkBillboardDisableReason*)a)->timer;
    if (f <= 0.0f) {
        func_00138c10(a, 0x30);
        ((DkBillboardDisableReason*)a)->timer = 20000.0f;
        f = ((DkBillboardDisableReason*)a)->timer;
    }
    if (f != 20000.0f) ((DkBillboardDisableReason*)a)->timer = f - dk_vsync_frame_time;
    dk__SpriteMessage__update(a);
}
}  // namespace n0015ae00

// ---- 0x0015aea8 (src/anon/tiny_auto80_queue.cpp)
namespace n0015aea8 {
extern "C" u32 func_00138c10(...) asm("func_00138c10");
// Sets reason message `a1` on a billboard disable object; if its animation is 48 it first switches
// it to 47.
void dk_billboard_disable_reason_set(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("dk_billboard_disable_reason_set");
void dk_billboard_disable_reason_set(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15, r16, r17;
    r15 = (u32)((s32)0u + (48));
    r16 = r4;
    r17 = r5;
    r14 = ((DkSprite*)r4)->anim;
    r5 = (u32)((s32)0u + (47));
    if (r14 == r15) {
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00138c10)(r4, r5, r6, r7, r8, r9, r10, r11);
    }
    ((DkBillboardDisableReason*)r16)->msg.text = r17;
}
}  // namespace n0015aea8

// ---- 0x0015aef0 (src/anon/tiny_auto80_queue.cpp)
namespace n0015aef0 {
extern "C" u32 func_001390c0(...) asm("func_001390c0");
extern "C" u32 func_00139538(...) asm("func_00139538");
// Sprite message draw: unless the 2D object has left its group (isLeave), draws the sprite and its
// message text.
void func_0015aef0(u32 a0) asm("_ZN2dk24BILLBOARD_DISABLE_REASON4drawEv");
void func_0015aef0(u32 a0) {
    u32 s0 = a0;
    if (func_00139538(a0) == 0u) {
        func_001390c0(s0);
        return;
    }
}
}  // namespace n0015aef0

// ---- 0x0015af30 (gap, written here)
namespace n0015af30 {
extern s32 dk_billboard_disable_reason_count asm("dk_billboard_disable_reason_count");
extern "C" void func_0015af30(void) { dk_billboard_disable_reason_count--; }
}

