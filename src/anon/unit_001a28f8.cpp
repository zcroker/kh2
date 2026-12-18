/*
 * System overview: the fly-blow action (YS::ACTION_FLYBLOW) and object movement helpers.
 * What it does in the game: when an object is blown into the air, control slows its flight each
 *   frame and, when slow enough, plays the landing motion and ends; Break stops the movement and
 *   starts the fall or landing action; the helpers damp a velocity (stopping below a minimum),
 *   scale it by the frame time and stop the object.
 * Globals: the parameter block behind ys_pref_player.
 */
#include "../common/types.h"
#include "../yasui/libys/obj_obj.h"

// Parameter block behind ys_pref_player (fields seen in this unit).
struct U1a28f8Pref {
    u8 pad_0x0[0x3c];
    f32 flyblow_damping;   // 0x3c velocity damping factor (YS::ACTION_FLYBLOW)
    f32 min_speed_scale;   // 0x40 scales the minimum speed
};
YS_OBJ_CHECK(U1a28f8Pref, flyblow_damping, 0x3c);
YS_OBJ_CHECK(U1a28f8Pref, min_speed_scale, 0x40);

// Object movement helpers (0x1a28b8-0x1a2a50), the end of the file before YS::ITEM: a forwarder,
// a velocity damping step that stops the object below a minimum speed, the velocity scaled
// by the frame time, and the stop itself.
// Each function keeps the declarations of the source it was matched in (namespace jN).

// 001a28b8 (never written before): the speed limit from the current velocity length
namespace jm1 {
static inline f32 vu_len(void* v) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2 $8, $vi22\n\tmtc1 $8, %0"
                 : "=f"(r) : "r"(v) : "$8", "memory");
    return r;
}
extern u8* ys_pref_player asm("ys_pref_player");
void func_001a28b8(u32, u8* o) asm("func_001a28b8");
void func_001a28b8(u32, u8* o) {
    ((YsObj*)o)->field_f4 = vu_len(o + 32) * ((U1a28f8Pref*)ys_pref_player)->min_speed_scale;
    ((YsObj*)o)->field_f8 = 0.0f;
}
}  // namespace jm1

// 001a28f8
namespace j0 {
u32 YS__BTLOBJ__reset_tornado(u32, u32, u32, u32) asm("YS__BTLOBJ__reset_tornado");
u32 YS__ACTION_FLYBLOW__end(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__ACTION_FLYBLOW__end");
u32 YS__ACTION_FLYBLOW__end(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__BTLOBJ__reset_tornado(a1, a1, a2, a3);
}
}  // namespace j0

// 001a2910
namespace j1 {
static inline void vu_scale(void* v, f32 s) {
    asm volatile("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(v), "f"(s) : "$8", "memory");
}
static inline f32 vu_len(void* v) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2 $8, $vi22\n\tmtc1 $8, %0"
                 : "=f"(r) : "r"(v) : "$8", "memory");
    return r;
}
extern u8* ys_pref_player asm("ys_pref_player");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
void func_0017f5e0(u8*, s32, s32, f32, f32) asm("func_0017f5e0");
u32 YS__ACTION_BLOW__GetLandMotion(u8*) asm("YS__ACTION_BLOW__GetLandMotion");
void YS__ACTION_FLYBLOW__Break(u8*) asm("YS__ACTION_FLYBLOW__Break");
// Fly-blow action: slows the flight each frame; when slow enough plays the landing
// motion and ends the action.
void YS__ACTION_FLYBLOW__control(u32, u8* o) asm("YS__ACTION_FLYBLOW__control");
void YS__ACTION_FLYBLOW__control(u32, u8* o) {
    u8* v = o + 32;
    vu_scale(v, ((U1a28f8Pref*)ys_pref_player)->flyblow_damping);
    if (vu_len(v) < ((YsObj*)o)->field_f4) {
        f32 z = 0.0f;
        YS__MOTION__start_2(o + 320, YS__ACTION_BLOW__GetLandMotion(o), z, z);
        func_0017f5e0(o + 320, 0, 0, z, z);
        YS__ACTION_FLYBLOW__Break(o);
    }
}
}  // namespace j1

// 001a29f0 (never written before): the object's velocity scaled by the frame time
namespace j3 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
static inline void vu_scale_to(V4* d, const void* s, f32 k) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(d), "r"(s), "f"(k) : "$8", "memory");
}
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");  // frame time
// Returns the object's speed scaled to one frame.
V4 func_001a29f0(u32, u8* o) asm("func_001a29f0");
V4 func_001a29f0(u32, u8* o) {
    V4 r;
    vu_scale_to(&r, o + 32, dk_vsync_func_frame_time);
    return r;
}
}  // namespace j3

// 001a2a18
namespace j2 {
void func_0016bd60(void*, u32) asm("func_0016bd60");
// Fly blow break: stops the object's movement and starts the fall or landing action depending on its state.
void YS__ACTION_FLYBLOW__Break(u8* p) asm("YS__ACTION_FLYBLOW__Break");
void YS__ACTION_FLYBLOW__Break(u8* p) {
    u8* vec = p + 32;
    asm volatile("vsub.xyzw $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(vec) : "memory");
    u32 flags = ((YsObj*)p)->flags_160;
    if (flags & 0x40) func_0016bd60(p, 0);
    else func_0016bd60(p, 5);
}
}  // namespace j2
