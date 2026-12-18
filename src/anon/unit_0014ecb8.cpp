/*
 * System overview: polygon sound sources, 2D layers and the information windows.
 * What it does in the game: plays sound effects that come from an area polygon (the nearest point
 * to the camera), switches 2D drawing layers on and off, and runs the small on-screen info
 * windows: next-level EXP, munny gained, mission timers and hi-timers, counters, level-up info.
 * Main functions: dk::POLYGONSE::init/createSe/calc/destroy; dk::LAYER_ETC/LAYER_MAP/
 * LAYER_COMMON on/off/finalizer; dk::INFORMATION::init/exit/on/off,
 * openInformationWindow/closeInformationWindow, openNextExp, openGetMunny, openTimer/closeTimer/
 * alertTimer, openHiTimer/closeHiTimer, openCounter/closeCounter; dk::INFO_BASE, dk::TIMER,
 * levelup_info_* helpers.
 * Globals: window data and sequence tables around 0x34a400-0x34a760.
 * Connections: SOUND (createPolygonSe/destroySe), dk::Sprite/dk::Obj2D, YI::SEQUENCE and
 * YI::IMAGE for 2D parts, YS::MESSAGEDRAW for text, dk::Clock for time display.
 */
// Linked unit 0x0014ecb8-0x00153158 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../tozawa/cmenu_top.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../harata/libdk/information.hpp"
#include "unit_0014ecb8_structs.hpp"
#include "unit_00250fb8_structs.hpp"
inline void* operator new(unsigned int, void* p) { return p; }
inline void* operator new[](unsigned int, void* p) { return p; }

// 0014ecb8 (was src/anon/tiny_auto80_queue.cpp)
extern f32 D_00349e10_g asm("dk_vsync_func_frame_time");
extern u32 D_0034a430_g asm("D_0034a430");
extern u32 D_0034a434_g asm("D_0034a434");
namespace n0014ecb8 {
extern u8 dk_polygonse_count asm("dk_polygonse_count");
extern u8 dk_polygonse_handles asm("dk_polygonse_handles");
// Area sound init: clears the count and marks the eight sound slots as unused.
/*TARGET 0014ecb8*/
void dk__POLYGONSE__init() asm("_Z19dk__POLYGONSE__initv");
void dk__POLYGONSE__init() {
    *(u32*)((u32)&dk_polygonse_count + (s32)(0)) = 0u;
    u32 t6 = (u32)&dk_polygonse_handles;
    s32 t7 = 7;
    do {
        *(u32*)((u32)t6 + (s32)(0)) = (u32)-1;
        t7 = (s32)(t7 + (-1));
        t6 = (u32)((s32)t6 + (4));
    } while (t7 >= 0);
}
}  // namespace n0014ecb8

// 0014ecf8 (was src/anon/tiny_auto80_queue.cpp)
namespace n0014ecf8 {
u32 get_global_1c9408c(...) asm("get_global_1c9408c");
/*TARGET 0014ecf8*/
// get_global_1c9408c

u32 func_0014ecf8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_0014ecf8jjjjjjjj");
// get_global_1c9408c

u32 func_0014ecf8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())get_global_1c9408c)();
    r15 = 0u;
    if (r2 != 0u) {
        r15 = (u32)(s32)(*(s16*)((u32)r2 + (s32)(10)));
    }
    r2 = r15;
    return r2;
}
}  // namespace n0014ecf8

// 0014ed28 (was src/anon/batch_w59.cpp)
namespace n0014ed28 {
// 0x00141850: definition moved into src/anon/unit_00141458.cpp

// --- 0014ed28
u32 func_0014ecf8(u32) asm("func_0014ecf8");
u32 dk__BGSE__getBackGroundSeBank(void) asm("dk__BGSE__getBackGroundSeBank");
u32 SOUND__createPolygonSe(u32, u32, u32) asm("SOUND__createPolygonSe");
extern s32 dk_polygonse_count asm("dk_polygonse_count");
extern u32 dk_polygonse_handles[] asm("dk_polygonse_handles");
// Creates a sound effect that plays from an area polygon.
/*TARGET 0014ed28*/
void dk__POLYGONSE__createSe(u32 a, u32 b) asm("dk__POLYGONSE__createSe");
void dk__POLYGONSE__createSe(u32 a, u32 b) {
    u32 r = func_0014ecf8(a);
    if (r) {
        u32 x = dk__BGSE__getBackGroundSeBank();
        dk_polygonse_handles[dk_polygonse_count] = SOUND__createPolygonSe(r, x, b);
        dk_polygonse_count++;
    }
}
}  // namespace n0014ed28

// 0014eda8 (was src/anon/batch_w60.cpp)
namespace n0014eda8 {
extern s32 dk_polygonse_count asm("dk_polygonse_count");
extern s32 dk_polygonse_handles[] asm("dk_polygonse_handles");
void SOUND__destroySe(s32, s32) asm("SOUND__destroySe");
/*TARGET 0014eda8*/
// 0x00143fc8: definition moved into src/anon/unit_00142c90.cpp

void dk__POLYGONSE__destroy(void) asm("dk__POLYGONSE__destroy");
// 0x00143fc8: definition moved into src/anon/unit_00142c90.cpp

void dk__POLYGONSE__destroy(void) {
    s32 i;
    for (i = 0; i < dk_polygonse_count; i++) {
        s32 v = dk_polygonse_handles[i];
        if (v != -1) SOUND__destroySe(v, 1);
    }
}
}  // namespace n0014eda8

// 0014ee28 (was src/anon/batch_w111.cpp)
namespace n0014ee28 {
struct Vq14 {
    f32 x, y, z, w;
    Vq14& operator=(const Vq14& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct Sph14 { Vq14 c; f32 r; };
struct Pts14 { Vq14* v[4]; s32 n; };
static inline f32 DistSq14(const void* a, const void* b) {
    f32 d;
    asm volatile("lqc2 $vf6, 0(%1)\n\tlqc2 $vf4, 0(%2)\n\tvsub.xyzw $vf5, $vf6, $vf4\n\tvmove.xyzw $vf4, $vf5\n\t"
                 "vmul.xyz $vf5, $vf4, $vf5\n\tvaddy.x $vf5, $vf5, $vf5y\n\tvaddz.x $vf5, $vf5, $vf5z\n\tqmfc2 $2, $vf5\n\tmtc1 $2, %0"
                 : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}
void* kn__getCamera(s32) asm("kn__getCamera");
// buffer_get_by_index
void kn__Camera__getPosition(void*, Vq14*) asm("kn__Camera__getPosition");
// vec_copy_at80_if_diff
Vq14* dk__Octree__getPlane(u16) asm("dk__Octree__getPlane");
Pts14* dk__Octree__getPolygon(u16) asm("dk__Octree__getPolygon");
s32 sphere_plane_distance(Sph14*, Vq14*, f32*) asm("sphere_plane_distance");
s32 sphere_polygon_contact_point(Sph14*, Pts14*, Vq14*, f32*, Vq14*) asm("sphere_polygon_contact_point");
s32 sphere_polygon_collide(Sph14*, Pts14*, Vq14*) asm("sphere_polygon_collide");
s32 sphere_find_nearest_point(Sph14*, Pts14*, Vq14*) asm("sphere_find_nearest_point");
/*TARGET 0014ee28*/
// Picks the point of object `id` nearest the camera (within 5000 units); *direct tells whether it was a direct hit.
s32 dk__POLYGONSE__calc(s32 id, Vq14* out, u8* direct) asm("dk__POLYGONSE__calc");
// Picks the point of object `id` nearest the camera (within 5000 units); *direct tells whether it was a direct hit.
s32 dk__POLYGONSE__calc(s32 id, Vq14* out, u8* direct)
{
    Vq14 cam;
    Vq14 hit;
    Sph14 s;
    Vq14 dir;
    Pts14 pts;
    Vq14 alt;
    f32 t;
    kn__Camera__getPosition(kn__getCamera(0), &cam);  // vec_copy_at80_if_diff
    s.c = cam;
    s.r = 5000.0f;
    dir = *dk__Octree__getPlane(id);
    pts = *dk__Octree__getPolygon(id);
    if (sphere_plane_distance(&s, &dir, &t)) {
        if (sphere_polygon_contact_point(&s, &pts, &dir, &t, &hit)) {
            *direct = 1;
            *out = hit;
            return 1;
        }
    }
    f32 d2 = 0.0f;
    if (sphere_polygon_collide(&s, &pts, &hit)) {
        f32 d1 = DistSq14(&cam, &hit);
        if (sphere_find_nearest_point(&s, &pts, &alt)) d2 = DistSq14(&cam, &alt);
        if (d2 < d1) { *direct = 0; *out = alt; }
        else { *direct = 0; *out = hit; }
        return 1;
    }
    return 0;
}
}  // namespace n0014ee28

// 0014f030 (was src/anon/batch_w204.cpp)
namespace n0014f030 {
// Sets a value to move from a start to an end over a number of steps (1 if zero).
/*TARGET 0014f030*/
void obj_set_lerp_params(float* p, float a, float b, float c) asm("obj_set_lerp_params");
void obj_set_lerp_params(float* p, float a, float b, float c) {  // obj_set_lerp_params
    if (c == 0.0f) c = 1.0f;
    float d = (b - a) / c;
    p[0] = a; p[2] = b; p[1] = d;
}
}  // namespace n0014f030

// 0014f068 (was src/anon/batch_w28.cpp)
namespace n0014f068 {
/*TARGET 0014f068*/
// 0x00138140: definition moved into src/anon/unit_001374c8.cpp

// 0014b468: moved to src/anon/unit_0014b150.cpp

// 0014db78: moved to src/anon/unit_0014d680.cpp

// Clamp p[0] towards p[2] in the direction of p[1]; returns 0 once clamped.
u32 value_approach_clamp(f32* p) asm("value_approach_clamp");
// 0x00138140: definition moved into src/anon/unit_001374c8.cpp

// 0014b468: moved to src/anon/unit_0014b150.cpp

// 0014db78: moved to src/anon/unit_0014d680.cpp

// Clamp p[0] towards p[2] in the direction of p[1]; returns 0 once clamped.
u32 value_approach_clamp(f32* p) {
    if (p[1] >= 0.0f) {
        if (p[2] <= p[0]) { p[0] = p[2]; return 0; }
    } else {
        if (p[0] <= p[2]) { p[0] = p[2]; return 0; }
    }
    return 1;
}
}  // namespace n0014f068

// 0014f0b0 (was src/anon/tiny_auto80_queue.cpp)
namespace n0014f0b0 {
u32 value_approach_clamp(u32) asm("_Z20value_approach_clampj");
// Moves a value by twice its step, then clamps it to its target.
/*TARGET 0014f0b0*/
u32 value_approach_step2(u32 a0) asm("value_approach_step2");
u32 value_approach_step2(u32 a0) {
    f32 f1 = *(f32*)((u32)a0 + (s32)(0));
    f32 f0 = *(f32*)((u32)a0 + (s32)(4));
    f0 = (f32)(f0 + f0);
    f1 = (f32)(f1 + f0);
    *(f32*)((u32)a0 + (s32)(0)) = f1;
    u32 (*fp)(u32) = value_approach_clamp;
    u32 result = fp(a0);
    return result;
}
}  // namespace n0014f0b0

// 0014f0e0 (was src/anon/tiny_auto80_queue.cpp)
namespace n0014f0e0 {
u32 value_approach_clamp(u32) asm("_Z20value_approach_clampj");
// Moves a value by its speed times the frame time, then clamps it to its target.
/*TARGET 0014f0e0*/
u32 value_approach_step_frame(u32 a0) asm("_Z25value_approach_step_framej");
u32 value_approach_step_frame(u32 a0) {
    f32 f1 = *(f32*)((u32)a0 + (s32)(0));
    f32 f2 = D_00349e10_g;
    f32 f0 = *(f32*)((u32)a0 + (s32)(4));
    f0 = (f32)(f0 * f2);
    f1 = (f32)(f1 + f0);
    *(f32*)((u32)a0 + (s32)(0)) = f1;
    u32 (*fp)(u32) = value_approach_clamp;
    u32 result = fp(a0);
    return result;
}
}  // namespace n0014f0e0

// 0014f118 (was src/anon/tiny_auto80_fptr0.cpp)
namespace n0014f118 {
u32 dk_treasure_info_create_manager() asm("_Z31dk_treasure_info_create_managerv");
u32 dk__LockOn__init() asm("_Z16dk__LockOn__initv");
u32 func_0015b770() asm("_Z13func_0015b770v");
u32 dk__LEVELUP_INFO__init() asm("_Z22dk__LEVELUP_INFO__initv");
/*TARGET 0014f118*/
// 0x00138620: definition moved into src/anon/unit_00138480.cpp

u32 func_0014f118(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0014f118jjjj");
// 0x00138620: definition moved into src/anon/unit_00138480.cpp

u32 func_0014f118(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call0_0015b770)() = func_0015b770;
    r2 = fp_call0_0015b770();
    u32 (*fp_call0_0013e688)() = dk__LockOn__init;
    r2 = fp_call0_0013e688();
    u32 (*fp_call0_00137fb8)() = dk_treasure_info_create_manager;
    r2 = fp_call0_00137fb8();
    return dk__LEVELUP_INFO__init();
}
}  // namespace n0014f118

// 0014f148 (was src/anon/tiny_auto80_queue.cpp)
namespace n0014f148 {
// 00136cf0: moved to src/harata/libdk/bgm.cpp

void dk__TREASURE_INFO__exit(void) asm("_Z23dk__TREASURE_INFO__exitv");
u32 dk__LockOn__exit(...) asm("dk__LockOn__exit");
u32 dk__LEVELUP_INFO__exit(...) asm("dk__LEVELUP_INFO__exit");
u32 func_0015b778(...) asm("func_0015b778");
// Shuts down the extra 2D layers: level-up info, treasure info, lock-on and one more layer.
/*TARGET 0014f148*/
void dk__LAYER_ETC__finalizer() asm("_Z24dk__LAYER_ETC__finalizerv");
void dk__LAYER_ETC__finalizer() {
    dk__LEVELUP_INFO__exit();
    dk__TREASURE_INFO__exit();
    dk__LockOn__exit();
    func_0015b778();
}
}  // namespace n0014f148

// 0014f178 (was src/anon/tiny_auto80_fptr0.cpp)
namespace n0014f178 {
u32 dk__LEVELUP_INFO__on() asm("_Z20dk__LEVELUP_INFO__onv");
u32 dk__Exp__on() asm("_Z11dk__Exp__onv");
u32 dk__TREASURE_INFO__on() asm("_Z21dk__TREASURE_INFO__onv");
u32 dk__LAYER_ETC__on() asm("_Z17dk__LAYER_ETC__onjjjj");
// Turns on the extra HUD layer parts (EXP display and others).
/*TARGET 0014f178*/
u32 dk__LAYER_ETC__on(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17dk__LAYER_ETC__onjjjj");
u32 dk__LAYER_ETC__on(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call0_0015b780)() = dk__Exp__on;
    r2 = fp_call0_0015b780();
    u32 (*fp_call0_00153140)() = dk__LEVELUP_INFO__on;
    r2 = fp_call0_00153140();
    return dk__TREASURE_INFO__on();
}
}  // namespace n0014f178

// 0014f1a0 (was src/anon/tiny_auto80_fptr0.cpp)
namespace n0014f1a0 {
u32 dk__LEVELUP_INFO__off() asm("_Z21dk__LEVELUP_INFO__offv");
u32 dk__Exp__off() asm("_Z12dk__Exp__offv");
u32 dk__TREASURE_INFO__off() asm("_Z22dk__TREASURE_INFO__offv");
u32 dk__LAYER_ETC__off() asm("_Z18dk__LAYER_ETC__offjjjj");
// Turns off the extra HUD layer parts (EXP display and others).
/*TARGET 0014f1a0*/
u32 dk__LAYER_ETC__off(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18dk__LAYER_ETC__offjjjj");
u32 dk__LAYER_ETC__off(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call0_0015b7a0)() = dk__Exp__off;
    r2 = fp_call0_0015b7a0();
    u32 (*fp_call0_00153158)() = dk__LEVELUP_INFO__off;
    r2 = fp_call0_00153158();
    return dk__TREASURE_INFO__off();
}
}  // namespace n0014f1a0

// 0014f1c8 (was src/anon/tiny_wrappers_more.cpp)
namespace n0014f1c8 {
u32 dk__BILLBOARD__init(u32, u32, u32, u32) asm("_Z19dk__BILLBOARD__initjjjj");
/*TARGET 0014f1c8*/
// 0014d640: _GLOBAL__I_ stub, now made by gcc in src/anon/unit_0014d298.cpp

// 0014e620: moved to src/harata/libdk/fpscamera.cpp

// 0014ec98: _GLOBAL__I_ stub, now made by gcc in src/harata/libdk/fpscamera.cpp

u32 dk__LAYER_MAP__init(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19dk__LAYER_MAP__initjjjj");
// 0014d640: _GLOBAL__I_ stub, now made by gcc in src/anon/unit_0014d298.cpp

// 0014e620: moved to src/harata/libdk/fpscamera.cpp

// 0014ec98: _GLOBAL__I_ stub, now made by gcc in src/harata/libdk/fpscamera.cpp

u32 dk__LAYER_MAP__init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__BILLBOARD__init(a0, a1, a2, a3);
}
}  // namespace n0014f1c8

// 0014f1e0 (was src/anon/tiny.cpp)
namespace n0014f1e0 {
void dk__BILLBOARD__exit(void*) asm("_Z19dk__BILLBOARD__exitPv");
/*TARGET 0014f1e0*/
// 001491c0: moved to src/harata/libdk/mapfile.cpp
void dk__LAYER_MAP__finalizer(BD_VALUE* bd) asm("_Z24dk__LAYER_MAP__finalizerP8BD_VALUE");
// 001491c0: moved to src/harata/libdk/mapfile.cpp
void dk__LAYER_MAP__finalizer(BD_VALUE* bd) { dk__BILLBOARD__exit(bd); }
}  // namespace n0014f1e0

// 0014f1f8 (was src/anon/misc_1.cpp)
namespace n0014f1f8 {
/*TARGET 0014f1f8*/
// 0014dd10: moved to src/anon/unit_0014d680.cpp

void dk__LAYER_MAP__on(void* self) asm("_Z17dk__LAYER_MAP__onPv");
// 0014dd10: moved to src/anon/unit_0014d680.cpp

void dk__LAYER_MAP__on(void* self) {}
}  // namespace n0014f1f8

// 0014f200 (was src/anon/misc_1.cpp)
namespace n0014f200 {
/*TARGET 0014f200*/
void dk__LAYER_MAP__off(void* self) asm("_Z18dk__LAYER_MAP__offPv");
void dk__LAYER_MAP__off(void* self) {}
}  // namespace n0014f200

// 0014f208 (was src/anon/tiny.cpp)
namespace n0014f208 {
void dk__INFORMATION__init(void*) asm("_Z21dk__INFORMATION__initPv");
/*TARGET 0014f208*/
void func_0014f208(BD_VALUE* bd) asm("_Z13func_0014f208P8BD_VALUE");
void func_0014f208(BD_VALUE* bd) { dk__INFORMATION__init(bd); }
}  // namespace n0014f208

// 0014f220 (was src/anon/tiny.cpp)
namespace n0014f220 {
void dk__INFORMATION__exit(void*) asm("_Z21dk__INFORMATION__exitPv");
/*TARGET 0014f220*/
void dk__LAYER_MISSION__finalizer(BD_VALUE* bd) asm("_Z28dk__LAYER_MISSION__finalizerP8BD_VALUE");
void dk__LAYER_MISSION__finalizer(BD_VALUE* bd) { dk__INFORMATION__exit(bd); }
}  // namespace n0014f220

// 0014f238 (was src/anon/tiny.cpp)
namespace n0014f238 {
void dk__INFORMATION__on(void*) asm("_Z19dk__INFORMATION__onPv");
/*TARGET 0014f238*/
void dk__LAYER_MISSION__on(BD_VALUE* bd) asm("_Z21dk__LAYER_MISSION__onP8BD_VALUE");
void dk__LAYER_MISSION__on(BD_VALUE* bd) { dk__INFORMATION__on(bd); }
}  // namespace n0014f238

// 0014f250 (was src/anon/tiny.cpp)
namespace n0014f250 {
void dk__INFORMATION__off(void*) asm("_Z20dk__INFORMATION__offPv");
/*TARGET 0014f250*/
void dk__LAYER_MISSION__off(BD_VALUE* bd) asm("_Z22dk__LAYER_MISSION__offP8BD_VALUE");
void dk__LAYER_MISSION__off(BD_VALUE* bd) { dk__INFORMATION__off(bd); }
}  // namespace n0014f250

// 0014f268 (was src/anon/tiny_jal_tail_wrappers.cpp)
namespace n0014f268 {
// zero_global_byte_b
u32 dk_radar_create() asm("_Z15dk_radar_createv");
u32 dk_gauge_draw_create_all() asm("_Z24dk_gauge_draw_create_allv");
/*TARGET 0014f268*/
// 0013a6d0: moved to src/harata/libdk/field2dd.cpp

u32 func_0014f268(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0014f268jjjj");
// 0013a6d0: moved to src/harata/libdk/field2dd.cpp

u32 func_0014f268(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = dk_radar_create();
    return dk_gauge_draw_create_all();
}
}  // namespace n0014f268

// 0014f288 (was src/anon/tiny_auto80_fptr0.cpp)
namespace n0014f288 {
u32 dk_command_draw_shutdown() asm("_Z24dk_command_draw_shutdownv");
u32 dk_gauge_draw_destroy_all() asm("_Z25dk_gauge_draw_destroy_allv");
u32 dk_radar_destroy() asm("_Z16dk_radar_destroyv");
// HUD common layer end: destroys all gauges, the command menu and the radar.
/*TARGET 0014f288*/
u32 dk__LAYER_COMMON__finalizer(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27dk__LAYER_COMMON__finalizerjjjj");
u32 dk__LAYER_COMMON__finalizer(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call0_0013d9e0)() = dk_gauge_draw_destroy_all;
    r2 = fp_call0_0013d9e0();
    u32 (*fp_call0_0013b458)() = dk_command_draw_shutdown;
    r2 = fp_call0_0013b458();
    return dk_radar_destroy();
}
}  // namespace n0014f288

// 0014f2b0 (was src/anon/tiny_auto80_fptr0.cpp)
namespace n0014f2b0 {
u32 dk__COMMAND_DRAW__on() asm("_Z20dk__COMMAND_DRAW__onv");
u32 dk__GAUGE_DRAW__on() asm("_Z18dk__GAUGE_DRAW__onv");
u32 func_0014f2b0() asm("_Z13func_0014f2b0jjjj");
u32 dk_radar_enable() asm("_Z15dk_radar_enablev");
// Turns the HP gauge, the command menu and the radar back on.
/*TARGET 0014f2b0*/
u32 func_0014f2b0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0014f2b0jjjj");
u32 func_0014f2b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call0_0013daf8)() = dk__GAUGE_DRAW__on;
    r2 = fp_call0_0013daf8();
    u32 (*fp_call0_0013b4b0)() = dk__COMMAND_DRAW__on;
    r2 = fp_call0_0013b4b0();
    return dk_radar_enable();
}
}  // namespace n0014f2b0

// 0014f2d8 (was src/anon/tiny_auto80_fptr0.cpp)
namespace n0014f2d8 {
u32 dk__COMMAND_DRAW__off() asm("_Z21dk__COMMAND_DRAW__offv");
u32 dk__GAUGE_DRAW__off() asm("_Z19dk__GAUGE_DRAW__offv");
u32 func_0014f2d8() asm("_Z13func_0014f2d8jjjj");
u32 dk_radar_disable() asm("_Z16dk_radar_disablev");
// Turns off the HP gauge, the command menu and the radar.
/*TARGET 0014f2d8*/
u32 func_0014f2d8(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0014f2d8jjjj");
u32 func_0014f2d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call0_0013db60)() = dk__GAUGE_DRAW__off;
    r2 = fp_call0_0013db60();
    u32 (*fp_call0_0013b508)() = dk__COMMAND_DRAW__off;
    r2 = fp_call0_0013b508();
    return dk_radar_disable();
}
}  // namespace n0014f2d8

// 0014f300 (was src/anon/batch_w3710_nsa.cpp)
namespace n0014f300 {
struct Heap;
struct HeapVT { void* (*alloc)(Heap*, u32, s32); };
struct Heap { HeapVT* vt; };
struct Sys { u8 pad[0x14]; Heap* heap; };
extern void* dk_information_timer asm("dk_information_timer");
extern void* dk_information_window asm("dk_information_window");
extern void* D_0034a430 asm("D_0034a430");
extern void* D_0034a434 asm("D_0034a434");
extern u8 dk_information_window_vtable[] asm("dk_information_window_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
void dk__INFORMATION__clearSlots(void*) asm("dk__INFORMATION__clearSlots");
void dk__TIMER__ctor(void*) asm("dk__TIMER__ctor");
void dk__ScisSpriteMessage__ctor(void*) asm("dk__ScisSpriteMessage__ctor");
void func_0031a838(void*) asm("func_0031a838");
void func_00239700(void*) asm("func_00239700");
void dk__NEXT_EXP__ctor(void*) asm("dk__NEXT_EXP__ctor");
void dk__GET_MUNNY__ctor(void*) asm("dk__GET_MUNNY__ctor");
extern Sys* dk_obj2d_heap asm("dk_obj2d_heap");
static inline void* halloc(u32 n) { Sys* s = dk_obj2d_heap; return s->heap->vt->alloc(s->heap, n, 0); }
// Creates the information displays: clears the slots, then allocates the timer, the info
// window (with its message and cursor sprite), the next-level EXP display and the munny
// pickup display.
/*TARGET 0014f300*/
void dk__INFORMATION__init(void* a0) asm("_Z21dk__INFORMATION__initPv");
void dk__INFORMATION__init(void* a0) {
    void*& g0 = dk_information_timer; void*& g2 = D_0034a430;
    dk__INFORMATION__clearSlots(a0);
    void* p = halloc(0x19b0);
    dk__TIMER__ctor(p);
    g0 = p;
    u8* q = (u8*)halloc(0x3e0);
    ((DkInfoWindow*)q)->base.field_c = 0;
    *(void**)q = dk_information_window_vtable;
    dk__ScisSpriteMessage__ctor(q + 0x30);
    *(void**)&((DkInfoWindow*)q)->cursor = dk_obj2d_vtable;
    func_0031a838(q + 0x23c);
    *(void**)&((DkInfoWindow*)q)->cursor = dk_sprite_vtable;
    func_00239700(q + 0x248);
    ((DkInfoWindow*)q)->flags = 0;
    dk_information_window = q;
    p = halloc(0xb54);
    dk__NEXT_EXP__ctor(p);
    g2 = p;
    p = halloc(0xb54);
    dk__GET_MUNNY__ctor(p);
    D_0034a434 = p;
}
}  // namespace n0014f300

// 0014f428 (was src/anon/batch_w67.cpp)
namespace n0014f428 {
typedef void (*VFn)(void*);
extern void* D_0034a434 asm("D_0034a434");
extern void* D_0034a430 asm("D_0034a430");
extern void* dk_information_window asm("dk_information_window");
extern void* dk_information_timer asm("dk_information_timer");
#define RELEASE_GLOBAL(g) if (g) { (*(VFn*)(*(u8**)g + 16))(g); g = 0; }
/*TARGET 0014f428*/
// 0014f428: release four global objects
void dk__INFORMATION__exit(void*) asm("_Z21dk__INFORMATION__exitPv");
// 0014f428: release four global objects
void dk__INFORMATION__exit(void*)
{
    RELEASE_GLOBAL(D_0034a434);
    RELEASE_GLOBAL(D_0034a430);
    RELEASE_GLOBAL(dk_information_window);
    RELEASE_GLOBAL(dk_information_timer);
}
}  // namespace n0014f428

// 0014f4d8 (was src/anon/batch_w29.cpp)
namespace n0014f4d8 {
void func_00139858(u32) asm("func_00139858");
void dk__Obj2D__resetPauseGroup(u32) asm("dk__Obj2D__resetPauseGroup");
// Shows the information HUD groups and unpauses them.
/*TARGET 0014f4d8*/
void dk__INFORMATION__on(void) asm("dk__INFORMATION__on");
void dk__INFORMATION__on(void) {
    func_00139858(7);
    func_00139858(9);
    func_00139858(8);
    func_00139858(10);
    dk__Obj2D__resetPauseGroup(7);
    dk__Obj2D__resetPauseGroup(9);
    dk__Obj2D__resetPauseGroup(8);
    dk__Obj2D__resetPauseGroup(10);
}
}  // namespace n0014f4d8

// 0014f528 (was src/anon/batch_w30.cpp)
namespace n0014f528 {
void dk__Obj2D__hideGroup(s32) asm("dk__Obj2D__hideGroup");
void dk__Obj2D__setPauseGroup(s32) asm("dk__Obj2D__setPauseGroup");
// Hides the information HUD groups and pauses them.
/*TARGET 0014f528*/
void dk__INFORMATION__off(void) asm("dk__INFORMATION__off");
void dk__INFORMATION__off(void) {
    dk__Obj2D__hideGroup(7);
    dk__Obj2D__hideGroup(9);
    dk__Obj2D__hideGroup(8);
    dk__Obj2D__hideGroup(10);
    dk__Obj2D__setPauseGroup(7);
    dk__Obj2D__setPauseGroup(9);
    dk__Obj2D__setPauseGroup(8);
    dk__Obj2D__setPauseGroup(10);
}
}  // namespace n0014f528

// 0014f578 (was src/anon/batch_w31.cpp)
namespace n0014f578 {
extern void* dk_information_window asm("dk_information_window");
int func_00150bc0(void*) asm("func_00150bc0");
void dk__INFORMATION_WINDOW__setMessage(void*, u32) asm("dk__INFORMATION_WINDOW__setMessage");
void dk__INFORMATION_WINDOW__create(void*, u32) asm("dk__INFORMATION_WINDOW__create");
/*TARGET 0014f578*/
// 0014a138: moved to src/anon/unit_00149fa8.cpp

void dk__INFORMATION__openInformationWindow(u32 a) asm("dk__INFORMATION__openInformationWindow");
// 0014a138: moved to src/anon/unit_00149fa8.cpp

void dk__INFORMATION__openInformationWindow(u32 a) {
    if (func_00150bc0(dk_information_window)) {
        dk__INFORMATION_WINDOW__setMessage(dk_information_window, a);
    } else {
        dk__INFORMATION_WINDOW__create(dk_information_window, a);
    }
}
}  // namespace n0014f578

// 0014f5d0 (was src/anon/batch_w48.cpp)
namespace n0014f5d0 {
// vec_copy_at416_if_diff
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
// 0x00144060: definition moved into src/anon/unit_00142c90.cpp

s32 func_00150bc0(void*) asm("func_00150bc0");
s32 func_00150be0(void*) asm("func_00150be0");
void func_00150b68(void*) asm("func_00150b68");
extern void* dk_information_window asm("dk_information_window");
// Closes the information window (or only the one with the given id).
/*TARGET 0014f5d0*/
void dk__INFORMATION__closeInformationWindow(s32 id) asm("dk__INFORMATION__closeInformationWindow");
void dk__INFORMATION__closeInformationWindow(s32 id) {
    if (!func_00150bc0(dk_information_window)) return;
    if (id != 0 && func_00150be0(dk_information_window) != id) return;
    if (!dk_obj2d_is_registered(dk_information_window)) return;
    func_00150b68(dk_information_window);
}
}  // namespace n0014f5d0

// 0014f648 (was src/anon/tiny_wrappers_imp.cpp)
namespace n0014f648 {
u32 dk__NEXT_EXP__create(u32, u32, u32, u32) asm("_Z20dk__NEXT_EXP__createjjjj");
// Opens the next EXP display.
/*TARGET 0014f648*/
u32 dk__INFORMATION__openNextExp(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z28dk__INFORMATION__openNextExpjjjj");
u32 dk__INFORMATION__openNextExp(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r15 = 0u;
    r5 = r4;
    r4 = D_0034a430_g;
    return dk__NEXT_EXP__create(r4, r5, r6, r7);
}
}  // namespace n0014f648

// 0014f668 (was src/anon/tiny_wrappers_imp.cpp)
namespace n0014f668 {
u32 dk__GET_MUNNY__create(u32, u32, u32, u32) asm("_Z21dk__GET_MUNNY__createjjjj");
// Opens the munny pick up display.
/*TARGET 0014f668*/
u32 dk__INFORMATION__openGetMunny(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z29dk__INFORMATION__openGetMunnyjjjj");
u32 dk__INFORMATION__openGetMunny(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r15 = 0u;
    r5 = r4;
    r4 = D_0034a434_g;
    return dk__GET_MUNNY__create(r4, r5, r6, r7);
}
}  // namespace n0014f668

// 0014f688 (was src/anon/batch_w19.cpp)
namespace n0014f688 {
void func_00150dc0(u32, u32, u32, u32, u32, u32) asm("func_00150dc0");
extern u32 dk_information_timer asm("dk_information_timer");
/*TARGET 0014f688*/
// 0x0013f160: definition moved into src/anon/unit_0013ef70.cpp

void dk__INFORMATION__openTimer(u32 a, u32 b, u32 c, u32 d, u32 e) asm("dk__INFORMATION__openTimer");
// 0x0013f160: definition moved into src/anon/unit_0013ef70.cpp

void dk__INFORMATION__openTimer(u32 a, u32 b, u32 c, u32 d, u32 e) {
    func_00150dc0(dk_information_timer, a, b, c, d, e);
}
}  // namespace n0014f688

// 0014f6c8 (was src/anon/tiny_auto80_queue.cpp)
namespace n0014f6c8 {
u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
u32 dk__TIMER__close(...) asm("dk__TIMER__close");
extern u8 dk_information_timer asm("dk_information_timer");
// Closes the timer display, if it is on screen.
/*TARGET 0014f6c8*/
void dk__INFORMATION__closeTimer() asm("_Z27dk__INFORMATION__closeTimerv");
void dk__INFORMATION__closeTimer() {
    if (dk_obj2d_is_registered(*(u32*)&dk_information_timer) == 0u) {
        return;
    }
    dk__TIMER__close(*(u32*)&dk_information_timer);
}
}  // namespace n0014f6c8

// 0014f708 (was src/anon/tiny_auto80_queue.cpp)
namespace n0014f708 {
u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
u32 dk__TIMER__alert(...) asm("dk__TIMER__alert");
extern u8 dk_information_timer asm("dk_information_timer");
// Makes the timer display warn, if it is on screen.
/*TARGET 0014f708*/
void dk__INFORMATION__alertTimer() asm("_Z27dk__INFORMATION__alertTimerv");
void dk__INFORMATION__alertTimer() {
    if (dk_obj2d_is_registered(*(u32*)&dk_information_timer) == 0u) {
        return;
    }
    dk__TIMER__alert(*(u32*)&dk_information_timer);
}
}  // namespace n0014f708

// 0014f748 (was src/anon/tiny_auto80_queue.cpp)
namespace n0014f748 {
u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
u32 dk__TIMER__forceLeave(...) asm("dk__TIMER__forceLeave");
extern u8 dk_information_timer asm("dk_information_timer");
// Removes the information timer from the screen if it is shown.
/*TARGET 0014f748*/
void dk__INFORMATION__forceLeaveTimer() asm("_Z32dk__INFORMATION__forceLeaveTimerv");
void dk__INFORMATION__forceLeaveTimer() {
    if (dk_obj2d_is_registered(*(u32*)&dk_information_timer) == 0u) {
        return;
    }
    dk__TIMER__forceLeave(*(u32*)&dk_information_timer);
}
}  // namespace n0014f748

// 0014f788 (was src/anon/auto80_199_queue.cpp)
namespace n0014f788 {
/*TARGET 0014f788*/
// 001491d8: moved to src/harata/libdk/mapfile.cpp

// 0014ddb0: moved to src/anon/unit_0014d680.cpp

u32 dk__INFORMATION__openHiTimer(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) asm("_Z28dk__INFORMATION__openHiTimerjjjjj");
// 001491d8: moved to src/harata/libdk/mapfile.cpp

// 0014ddb0: moved to src/anon/unit_0014d680.cpp

extern U250Root* dk_obj2d_heap asm("dk_obj2d_heap");
// Opens a high-score timer window: allocates and builds a timer from the 2D heap with
// the given settings. Returns it.
u32 dk__INFORMATION__openHiTimer(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    u32 s1 = a4;
    u32 s2 = a1;
    u32 s3 = a2;
    u32 s4 = a3;
    u32 s5 = a0;

    U250Root* t = dk_obj2d_heap;
    u32 obj = (u32)t->alloc;
    u32 fn = **(u32**)obj;
    u32 result = ((u32 (*)(u32, u32, u32))fn)(obj, 6576, 0);
    dk__TIMER__ctor(result);
    dk_timer_create_with_param(result, s5, s2, s3, s4, s1);
    return result;
}
}  // namespace n0014f788

// 0014f830 (was src/anon/batch_w15.cpp)
namespace n0014f830 {
// 0x00142900: definition moved into src/anon/unit_00141458.cpp

int dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void dk__TIMER__close(void*) asm("dk__TIMER__close");
/*TARGET 0014f830*/
void dk__INFORMATION__closeHiTimer(void* p) asm("dk__INFORMATION__closeHiTimer");
void dk__INFORMATION__closeHiTimer(void* p) {
    if (dk_obj2d_is_registered(p)) dk__TIMER__close(p);
}
}  // namespace n0014f830

// 0014f870 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n0014f870 {
u32 dk_obj2d_is_registered(u32, u32, u32, u32) asm("_Z22dk_obj2d_is_registeredjjjj");
/*TARGET 0014f870*/
// 0014b208: moved to src/anon/unit_0014b150.cpp

u32 dk__INFORMATION__isOpenHiTimer(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z30dk__INFORMATION__isOpenHiTimerjjjj");
// 0014b208: moved to src/anon/unit_0014b150.cpp

u32 dk__INFORMATION__isOpenHiTimer(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call4_00139d78)(u32, u32, u32, u32) = dk_obj2d_is_registered;
    r2 = fp_call4_00139d78(r4, r5, r6, r7);
    return r2;
}
}  // namespace n0014f870

// 0014f890 (was src/anon/tiny_auto80_queue.cpp)
namespace n0014f890 {
u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
u32 dk__TIMER__forceLeave(...) asm("dk__TIMER__forceLeave");
// Removes the given high-score timer from the screen if it is shown.
/*TARGET 0014f890*/
void dk__INFORMATION__forceLeaveHiTimer(u32 a0) asm("_Z34dk__INFORMATION__forceLeaveHiTimerj");
void dk__INFORMATION__forceLeaveHiTimer(u32 a0) {
    if (dk_obj2d_is_registered(a0) == 0u) {
        return;
    }
    dk__TIMER__forceLeave(a0);
}
}  // namespace n0014f890

// 0014f8d0 (was src/anon/batch_w82.cpp)
namespace n0014f8d0 {
struct Alloc0014 { struct VT { void* (*alloc)(void*, u32, u32); }* vt; };
struct Mgr0014 { u8 pad[20]; Alloc0014* heap; };
extern Mgr0014* dk_obj2d_heap asm("dk_obj2d_heap");
void dk__COUNTER__ctor(void*) asm("dk__COUNTER__ctor");
void dk__COUNTER__create(void*, u32, u32, u32, u32, u32, u32, u32, u32) asm("dk__COUNTER__create");
/*TARGET 0014f8d0*/
// 0x0013fdf0: definition moved into src/anon/unit_0013fca8.cpp

// Allocates a 6192-byte object from the global heap and constructs it.
void* dk__INFORMATION__openCounter(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h) asm("dk__INFORMATION__openCounter");
// 0x0013fdf0: definition moved into src/anon/unit_0013fca8.cpp

// Allocates a 6192-byte object from the global heap and constructs it.
void* dk__INFORMATION__openCounter(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h)
{
    Alloc0014* hp = dk_obj2d_heap->heap;
    void* p = hp->vt->alloc(hp, 6192, 0);
    dk__COUNTER__ctor(p);
    dk__COUNTER__create(p, a, b, c, d, e, f, g, h);
    return p;
}
}  // namespace n0014f8d0

// 0014f9a8 (was src/anon/batch_w16.cpp)
namespace n0014f9a8 {
u32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void dk__COUNTER__close(void*) asm("dk__COUNTER__close");
/*TARGET 0014f9a8*/
void dk__INFORMATION__closeCounter(void* p) asm("dk__INFORMATION__closeCounter");
void dk__INFORMATION__closeCounter(void* p) {
    if (dk_obj2d_is_registered(p)) dk__COUNTER__close(p);
}
}  // namespace n0014f9a8

// 0014f9e8 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n0014f9e8 {
u32 dk_obj2d_is_registered(u32, u32, u32, u32) asm("_Z22dk_obj2d_is_registeredjjjj");
// Returns whether the counter display is open.
/*TARGET 0014f9e8*/
u32 dk__INFORMATION__isOpenCounter(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z30dk__INFORMATION__isOpenCounterjjjj");
u32 dk__INFORMATION__isOpenCounter(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call4_00139d78)(u32, u32, u32, u32) = dk_obj2d_is_registered;
    r2 = fp_call4_00139d78(r4, r5, r6, r7);
    return r2;
}
}  // namespace n0014f9e8

// 0014fa08 (was src/anon/batch_w17.cpp)
namespace n0014fa08 {
void forceLeaveCounter(void* c) asm("_ZN2dk11INFORMATION17forceLeaveCounterEPNS_7COUNTERE");
u32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void dk__COUNTER__forceLeave(void*) asm("dk__COUNTER__forceLeave");
/*TARGET 0014fa08*/
void forceLeaveCounter(void* c) asm("_ZN2dk11INFORMATION17forceLeaveCounterEPNS_7COUNTERE");
void forceLeaveCounter(void* c) {
    if (dk_obj2d_is_registered(c)) dk__COUNTER__forceLeave(c);
}
}  // namespace n0014fa08

// 0014fa48 (was src/anon/batch_w8026.c)
namespace n0014fa48 {
struct A1Vt { void* (*alloc)(struct A1Obj*, s32, s32); };
struct A1Obj { struct A1Vt* vt; };
struct A1Mgr { u8 pad[0x14]; struct A1Obj* heap; };
extern struct A1Mgr* dk_obj2d_heap asm("dk_obj2d_heap");
void dk__MISSION_GAUGE__ctor(void*) asm("dk__MISSION_GAUGE__ctor");
void dk__MISSION_GAUGE__create(void*, s32, s32, s32, f32, s32, s32) asm("dk__MISSION_GAUGE__create");
// Opens a mission gauge on screen with its settings.
/*TARGET 0014fa48*/
void* dk__INFORMATION__openMissionGauge(s32 a, s32 b, s32 c, f32 f, s32 d, s32 e) asm("dk__INFORMATION__openMissionGauge");
void* dk__INFORMATION__openMissionGauge(s32 a, s32 b, s32 c, f32 f, s32 d, s32 e) {
    struct A1Obj* h = dk_obj2d_heap->heap;
    void* p = h->vt->alloc(h, 0xb60, 0);
    dk__MISSION_GAUGE__ctor(p);
    dk__MISSION_GAUGE__create(p, a, b, c, f, d, e);
    return p;
}
}  // namespace n0014fa48

// 0014fb00 (was src/anon/batch_w18.cpp)
namespace n0014fb00 {
// 0014d8d0: moved to src/anon/unit_0014d680.cpp

u32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void dk__MISSION_GAUGE__close(void*) asm("dk__MISSION_GAUGE__close");
/*TARGET 0014fb00*/
void dk__INFORMATION__closeMissionGauge(void* p) asm("dk__INFORMATION__closeMissionGauge");
void dk__INFORMATION__closeMissionGauge(void* p) {
    if (dk_obj2d_is_registered(p)) dk__MISSION_GAUGE__close(p);
}
}  // namespace n0014fb00

// 0014fb40 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n0014fb40 {
u32 dk_obj2d_is_registered(u32, u32, u32, u32) asm("_Z22dk_obj2d_is_registeredjjjj");
// Returns whether the mission gauge is open.
/*TARGET 0014fb40*/
u32 dk__INFORMATION__isOpenMissionGauge(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z35dk__INFORMATION__isOpenMissionGaugejjjj");
u32 dk__INFORMATION__isOpenMissionGauge(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call4_00139d78)(u32, u32, u32, u32) = dk_obj2d_is_registered;
    r2 = fp_call4_00139d78(r4, r5, r6, r7);
    return r2;
}
}  // namespace n0014fb40

// 0014fb60 (was src/anon/batch_w19.cpp)
namespace n0014fb60 {
u8 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void dk__MISSION_GAUGE__forceLeave(void*) asm("dk__MISSION_GAUGE__forceLeave");
void force_leave_mission_gauge(void* g) asm("_ZN2dk11INFORMATION22forceLeaveMissionGaugeEPNS_13MISSION_GAUGEE");
/*TARGET 0014fb60*/
void force_leave_mission_gauge(void* g) asm("_ZN2dk11INFORMATION22forceLeaveMissionGaugeEPNS_13MISSION_GAUGEE");
void force_leave_mission_gauge(void* g) {
    if (dk_obj2d_is_registered(g)) dk__MISSION_GAUGE__forceLeave(g);
}
}  // namespace n0014fb60

// 0014fba0 (was src/anon/batch_w63.cpp)
namespace n0014fba0 {
extern s16 dk_info_obj_height_table[19][3] asm("dk_info_obj_height_table");
// Clears the information slot height table.
/*TARGET 0014fba0*/
void dk__INFORMATION__clearSlots(void) asm("dk__INFORMATION__clearSlots");
void dk__INFORMATION__clearSlots(void) {
    for (s32 i = 0; i < 19; i++)
        for (s32 j = 0; j < 3; j++)
            dk_info_obj_height_table[i][j] = 0;
}
}  // namespace n0014fba0

// 0014fbf8 (was src/anon/tiny_auto80_queue.cpp)
namespace n0014fbf8 {
extern u8 dk_info_obj_height_table asm("dk_info_obj_height_table");
// Adds up a column of the info table: sums `table_row` 16-bit values in column
// `table_col` of the 3-column table dk_info_obj_height_table. Returns the total.
/*TARGET 0014fbf8*/
u32 sum_table_shorts(u32 a0) asm("_Z16sum_table_shortsj");
u32 sum_table_shorts(u32 infoBase) {  // sum_table_shorts
    s32 table_row = ((DkInfoBase*)infoBase)->table_row;
    if (table_row <= 0) {
        return 0u;
    }
    u32 table_col = ((DkInfoBase*)infoBase)->table_col;
    s32 t5 = table_row;
    u32 result = 0u;
    table_col = (u32)(table_col << 1);
    u32 p = (u32)((u32)&dk_info_obj_height_table + table_col);
    do {
        s32 t = (s32)*(s16*)((u32)p + (s32)(0));
        t5 = (s32)(t5 + (-1));
        result = (u32)(result + t);
        p = (u32)((s32)p + (6));
    } while (t5 != 0);
    return result;
}
}  // namespace n0014fbf8

// 0014fc40 (was src/anon/batch_w54.cpp)
namespace n0014fc40 {
union S16c {
    s16 v;
    u8 c;
};
// 0x00140480: definition moved into src/anon/unit_0013fca8.cpp

void func_001391c8(void*, s32, s32) asm("func_001391c8");
s32 sum_table_shorts(void*) asm("sum_table_shorts");
extern S16c dk_info_obj_height_table[][3] asm("dk_info_obj_height_table");
// Creates an info base sprite and registers it in the info table slot (row, column).
/*TARGET 0014fc40*/
void dk__INFO_BASE__create(u8* p, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1) asm("dk__INFO_BASE__create");
void dk__INFO_BASE__create(u8* p, s32 table_row, s32 a2, s32 a3, s32 t0, s32 table_col) {
    func_001391c8(p, a3, t0);
    dk_info_obj_height_table[table_row][table_col].v = a2;
    DkInfoBase* o = (DkInfoBase*)p;
    o->table_row = table_row;
    o->table_col = table_col;
    s32 r = sum_table_shorts(p);
    o->pos_y = r;
    o->field_28 = o->field_2c = (f32)r;
}
}  // namespace n0014fc40

// 0014fcd8 (was src/anon/batch_w2381.cpp)
namespace n0014fcd8 {
// ---- 0014fcd8: spring a value toward an integer target
struct W2381V4 {
    f32 x, y, z, w;
    W2381V4() {}
    W2381V4(const W2381V4& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    W2381V4& operator=(const W2381V4& o)
    {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct W2381Spring { u8 pad[0x24]; s32 tgt; f32 cur; f32 vel; };
W2381V4 vec_spring_damper_step(W2381V4, W2381V4, W2381V4, f32, f32, f32, f32) asm("vec_spring_damper_step");
s32 sum_table_shorts(void*) asm("sum_table_shorts");
// Zero three VU0 vectors in one block.
static inline void w2381_zero3(W2381V4* a, W2381V4* b, W2381V4* c)
{
    asm volatile("sqc2 $vf0, 0(%0)\n\tsqc2 $vf0, 0(%1)\n\tsqc2 $vf0, 0(%2)" : : "r"(a), "r"(b), "r"(c) : "memory");
}
static inline void w2381_spring(W2381V4& cur, const W2381V4& goal, const W2381V4& vel, f32 dt, f32 k, f32 d, f32 r)
{
    cur = vec_spring_damper_step(cur, goal, vel, dt, k, d, r);
}
void w2381_ctarget(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21dk__INFO_BASE__updatejjjj");
// Info window number spring: moves the displayed value toward the summed table total
// with a spring step and stores the new value as both current and target.
/*TARGET 0014fcd8*/
void w2381_ctarget(u32 a0, u32, u32, u32) asm("_Z21dk__INFO_BASE__updatejjjj");
void w2381_ctarget(u32 a0, u32, u32, u32)
{
    W2381Spring* o = (W2381Spring*)a0;
    W2381V4 vel;
    W2381V4 pos;
    W2381V4 goal;
    w2381_zero3(&vel, &pos, &goal);
    f32 c = o->cur;
    pos.x = c;
    o->vel = c;
    vel.x = c;
    s32 t = sum_table_shorts(o);
    if (t != o->tgt) {
        goal.x = (f32)t;
        w2381_spring(pos, goal, vel, 0.4f, 1.2f, 0.5f, 0.1f);
        f32 r = pos.x;
        o->cur = r;
        o->tgt = (s32)r;
    }
}
}  // namespace n0014fcd8

// 0014fdd0 (was src/anon/tiny_auto80_solver.cpp)
namespace n0014fdd0 {
extern u8 dk_info_obj_height_table asm("dk_info_obj_height_table");
// Clears the slot in the info table that this info base object used.
/*TARGET 0014fdd0*/
void dk__INFO_BASE__destroy(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z22dk__INFO_BASE__destroyjjjjjjjj");
void dk__INFO_BASE__destroy(u32 infoBase, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {  // entry_clear_by_fields
    u32 x = ((DkInfoBase*)infoBase)->table_row;
    u32 y = ((DkInfoBase*)infoBase)->table_col;
    u32 idx = x << 1;
    idx += x;
    idx += y;
    idx <<= 1;
    u32 base = (u32)&dk_info_obj_height_table;
    *(u16*)(idx + base) = 0;
}
}  // namespace n0014fdd0

// 0014fe00 (was src/anon/perm_0014fe00.cpp)
namespace n0014fe00 {
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
struct W1630Seq
{
  u8 pad[344];
};
struct W1630Sprite
{
  u8 pad0[24];
  W1630Seq seq;
  u8 pad1[28];
  void *parent;
  s32 flag;
  u8 pad2[4];
};
struct W1630Menu
{
  u8 pad0[32];
  s32 x;
  s32 y;
  u8 pad1[8];
  W1630Sprite root;
  u8 pad2[40];
  W1630Seq title;
  W1630Sprite base;
  W1630Sprite cursor;
  W1630Sprite items[5];
  W1630Sprite items2[5];
  W1630Sprite extra;
  u32 p1;
  u32 v1;
  s32 f6152;
  u32 p2;
  u32 v2;
  s32 f6164;
  s32 count;
  s32 hasExtra;
  s32 f6176;
};
void dk__SpriteImage__create(W1630Sprite *, u32, u32, u32) asm("dk__SpriteImage__create");
void dk__Sprite__create(W1630Sprite *, u32, u32, void *, u32, u32) asm("dk__Sprite__create");
void dk__Obj2D__DoubleSuicideOn(W1630Sprite *) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(W1630Sprite *, u32) asm("dk_sprite_set_parent");
void func_00139660(W1630Sprite *) asm("_ZN2dk5Obj2D19getParentSeqColorOnEv");
void func_00139688(W1630Sprite *) asm("_ZN2dk5Obj2D21getParentSeqAlphaOnlyEv");
void func_00138c68(W1630Sprite *, s32, s32) asm("_ZN2dk6Sprite12setOffsetPosEii");
void func_00138c40(W1630Sprite *, s32, s32) asm("_ZN2dk6Sprite6setPosEii");
void YI__SEQUENCE__Init(W1630Seq *, u32, void *) asm("YI__SEQUENCE__Init");
void func_00239c38(W1630Seq *, s32) asm("_ZN2YI8SEQUENCE14SetNumberForceEi");
void YI__SEQUENCE__Control(W1630Seq *) asm("YI__SEQUENCE__Control");
s32 func_0023a950(W1630Seq *) asm("_ZN2YI8SEQUENCE10GetActiveXEv");
s32 func_0023a988(W1630Seq *) asm("_ZN2YI8SEQUENCE10GetActiveYEv");
s32 func_0023aa78(W1630Seq *) asm("_ZN2YI8SEQUENCE10GetParamCrEv");
s32 func_0023aa98(W1630Seq *) asm("_ZN2YI8SEQUENCE10GetParamExEv");
void dk__INFO_BASE__create(W1630Menu *, u32, s32, u32, u32, s32) asm("dk__INFO_BASE__create");
void dk_counter_reset_sprite_loops(W1630Menu *) asm("dk_counter_reset_sprite_loops");
inline static void W1630_setParent(W1630Sprite *obj, W1630Sprite *parent)
{
  obj->parent = parent;
  dk__Obj2D__DoubleSuicideOn(obj);
  if (obj->parent != 0)
  {
    obj->flag = 0;
    dk__Obj2D__DoubleSuicideOn(obj);
    if (obj->flag != 0)
    {
      dk_sprite_set_parent(obj, 0);
    }
  }
}
// Creates a counter window: its sprites, sequence animation, title and the
// number fields, with `count` entries and an optional extra part.
/*TARGET 0014fe00*/
void dk__COUNTER__create(W1630Menu *self, u32 a1, u32 a2, s32 mode, s32 hasExtra, s32 count, u32 *p1, u32 *p2, u32 a8) asm("dk__COUNTER__create");
void dk__COUNTER__create(W1630Menu *self, u32 a1, u32 a2, s32 mode, s32 hasExtra, s32 count, u32 *p1, u32 *p2, u32 a8)
{
  s32 num;
  void *s5;
  s32 cr;
  u32 *new_var2;
  s32 i;
  s32 k;
  s32 sum;
  W1630Sprite *p;
  s32 *new_var;
  self->hasExtra = hasExtra;
  self->count = count;
  self->f6176 = 0;
  self->p1 = (u32) p1;
  self->v1 = *p1;
  self->p2 = (u32) p2;
  self->v2 = *p2;
  num = 0;
  s5 = ((u8 *) (&self->root)) + 32;
  dk__SpriteImage__create(&self->root, 3200, a1, 8);
  switch (mode)
  {
    case 0:
      num = 36;
      break;

    case 2:
      num = 35;
      break;

    case 1:
      num = 37;
      break;

  }

  YI__SEQUENCE__Init(&self->title, a2, s5);
  func_00239c38(&self->title, num);
  YI__SEQUENCE__Control(&self->title);
  self->x = func_0023a950(&self->title);
  dk__Sprite__create(&self->base, 3200, a2, s5, 3, 8);
  cr = func_0023aa78(&self->base.seq);
  dk__Sprite__create(&self->cursor, 3200, a2, s5, 9, 8);
  W1630_setParent(&self->cursor, &self->base);
  func_00139660(&self->cursor);
  func_00139688(&self->cursor);
  func_00138c68(&self->cursor, func_0023a950(&self->base.seq), func_0023a988(&self->base.seq));
  i = 0;
  new_var2 = &a8;
  sum = 0;
  k = self->count - 1;
  for (; i < self->count; i++)
  {
    s32 w;
    dk__Sprite__create(&self->items[i], 3200, a2, s5, 12, 8);
    W1630_setParent(&self->items[i], &self->base);
    func_00139660(&self->items[i]);
    func_00139688(&self->items[i]);
    new_var = &mode;
    w = func_0023aa98(&self->items[0].seq);
    func_00138c68(&self->items[i], k * w, 0);
    sum += w;
    k--;
  }

  if (self->hasExtra == 1)
  {
    dk__Sprite__create(&self->extra, 3200, a2, s5, 23, 8);
    W1630_setParent(&self->extra, &self->base);
    func_00139660(&self->extra);
    func_00139688(&self->extra);
    {
      s32 w = func_0023aa98(&self->extra.seq);
      func_00138c68(&self->extra, sum, 0);
      sum += w;
    }
    k = self->count - 1;
    for (i = 0; i < self->count; i++)
    {
      dk__Sprite__create(&self->items2[i], 3200, a2, s5, 24, 8);
      W1630_setParent(&self->items2[i], &self->base);
      func_00139660(&self->items2[i]);
      func_00139688(&self->items2[i]);
      func_00138c68(&self->items2[i], sum + (k * func_0023aa98(&self->items2[0].seq)), 0);
      k--;
    }

  }
  dk__INFO_BASE__create(self, *new_var2, cr, 3200, 8, *new_var);
  W1630_setParent(&self->base, 0);
  func_00138c40(&self->base, self->x, self->y);
  dk_counter_reset_sprite_loops(self);
  self->f6152 = -1;
  sum = 1;
  self->f6164 = -sum;
}
}  // namespace n0014fe00

// 00150260 (was src/anon/auto80_199_queue.cpp)
namespace n00150260 {
// Prints number `a1` with a format string into a buffer, then for `a2` digits (last
// digit first) writes the table entry from `a0` for each digit value into `a3`. Probably
// builds the digit sprites of a counter.
/*TARGET 00150260*/
void func_00150260(u32 a0, u32 a1, s32 a2, u32 a3) asm("_Z13func_00150260jjij");
void func_00150260(u32 a0, u32 a1, s32 a2, u32 a3) {
    char buf[16];
    u32 s1 = a0;
    s32 s2 = a2;
    u32 s0 = a3;

    sprintf((u32)buf, (u32)str_09d, a1);

    if (s2 > 0) {
        s32 n = s2;
        char* p = &buf[8];

        do {
            s32 d = (s32)(*p) - 48;
            n--;
            p--;
            u32 idx = ((u32)d) << 2;
            idx = idx + s1;
            *(u32*)s0 = *(u32*)idx;
            s0 += 4;
        } while (n != 0);
    }
}
}  // namespace n00150260

// 001502e8 (was src/anon/tiny_auto80_queue.cpp)
namespace n001502e8 {
void dk__INFO_BASE__destroy(...) asm("dk__INFO_BASE__destroy");
/*TARGET 001502e8*/
// entry_clear_by_fields
void dk__COUNTER__destroy(Obj001502e8* a0) asm("_Z20dk__COUNTER__destroyP11Obj001502e8");
// entry_clear_by_fields
void dk__COUNTER__destroy(Obj001502e8* a0) {
    dk__INFO_BASE__destroy((u32)a0);  // entry_clear_by_fields
    if (a0 != 0) {
        a0->vtbl->fn10(a0);
    }
}
}  // namespace n001502e8

// 00150328 (was src/anon/batch_w323.cpp)
namespace n00150328 {
extern u8 D_0034a4f0[] asm("D_0034a4f0");
extern u8 D_0034a518[] asm("D_0034a518");
void dk__INFO_BASE__update(void*) asm("dk__INFO_BASE__update");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void dk__COUNTER__forceLeave(void*) asm("dk__COUNTER__forceLeave");
void func_00138c40(void*, u32, u32) asm("func_00138c40");
void func_00150260(void*, u32, s32, s32*) asm("func_00150260");
void func_00138c10(void*, s32) asm("func_00138c10");
void func_001395a8(void*) asm("func_001395a8");
void func_00139598(void*) asm("func_00139598");
// Per-frame update of the counter HUD window: shows the current value against the
// target, updates the digits and leaves when done.
/*TARGET 00150328*/
void dk__COUNTER__update(u8* self) asm("dk__COUNTER__update");
void dk__COUNTER__update(u8* self) {
    s32 buf[8];
    DkCounter* c = (DkCounter*)self;
    dk__INFO_BASE__update(self);
    if (c->closing == 1) {
        if (!dk_obj2d_is_registered(self + 840)) dk__COUNTER__forceLeave(self);
        return;
    }
    func_00138c40(self + 840, c->base.pos_x, c->base.pos_y);
    c->cur_a = *c->src_a;
    c->cur_b = *c->src_b;
    if (c->prev_a != c->cur_a) {
        func_00150260(D_0034a4f0, c->cur_a, 5, buf);
        for (s32 i = c->digit_count - 1; i >= 0; i--) {
            func_00138c10(self + 1656 + i * 408, buf[i]);
            func_001395a8(self + 1656 + i * 408);
        }
        for (s32 j = c->digit_count - 1; j > 0; j--) {
            if (buf[j] != 12) break;
            if (c->mode == 2) func_00139598(self + 1656 + j * 408);
            else func_00138c10(self + 1656 + j * 408, 22);
        }
    }
    if (c->prev_b != c->cur_b && c->mode == 1) {
        func_00150260(D_0034a518, c->cur_b, 5, buf);
        for (s32 k = c->digit_count - 1; k >= 0; k--) {
            func_00138c10(self + 3696 + k * 408, buf[k]);
        }
        for (s32 l = c->digit_count - 1; l > 0; l--) {
            if (buf[l] != 24) break;
            func_00138c10(self + 3696 + l * 408, 34);
        }
    }
    c->prev_b = c->cur_b;
    c->prev_a = c->cur_a;
}
}  // namespace n00150328

// 00150578 (was src/anon/batch_w11.cpp)
namespace n00150578 {
void func_00138c10(void*, s32) asm("func_00138c10");
/*TARGET 00150578*/
void dk__COUNTER__alert(u8* p) asm("dk__COUNTER__alert");
void dk__COUNTER__alert(u8* p) {
    func_00138c10(p + 840, 0);
    func_00138c10(p + 1248, 6);
}
}  // namespace n00150578

// 001505b0 (was src/anon/auto80_199_queue.cpp)
namespace n001505b0 {
// Turns off the alert animation of a HUD counter.
/*TARGET 001505b0*/
void dk__COUNTER__releaseAlert(u32 a0) asm("_Z25dk__COUNTER__releaseAlertj");
void dk__COUNTER__releaseAlert(u32 a0) {
    u32 s1 = a0 + 840;
    func_00138c10(s1, 4);

    s32 sq_num = -1;
    ((DkSprite*)s1)->sq_num = sq_num;

    u32 sprite = a0 + 1248;
    func_00138c10(sprite, 10);
    ((DkSprite*)sprite)->sq_num = sq_num;
}
}  // namespace n001505b0

// 00150610 (was src/anon/batch_w12.cpp)
namespace n00150610 {
void func_00138c10(void*, s32) asm("func_00138c10");
void COUNTER_alertLoop(u8*) asm("_ZN2dk7COUNTER9alertLoopEv");
/*TARGET 00150610*/
void COUNTER_alertLoop(u8* self) asm("_ZN2dk7COUNTER9alertLoopEv");
void COUNTER_alertLoop(u8* self) {
    func_00138c10(self + 840, 1);
    func_00138c10(self + 1248, 7);
}
}  // namespace n00150610

// 00150648 (was src/anon/tiny.cpp)
namespace n00150648 {
void dk__COUNTER__releaseAlert(void*) asm("_Z25dk__COUNTER__releaseAlertPv");
/*TARGET 00150648*/
void dk_counter_release_alert_thunk(BD_VALUE* bd) asm("_Z30dk_counter_release_alert_thunkP8BD_VALUE");
void dk_counter_release_alert_thunk(BD_VALUE* bd) { dk__COUNTER__releaseAlert(bd); }
}  // namespace n00150648

// 00150660 (was src/anon/tiny_more2.cpp)
namespace n00150660 {
/*TARGET 00150660*/
// 0x0013c720: definition moved into src/anon/unit_0013a8b8.cpp

void dk_counter_reset_sprite_loops(u32 counter,u32 a1,u32 a2,u32 a3) asm("_Z29dk_counter_reset_sprite_loopsjjjj");
// 0x0013c720: definition moved into src/anon/unit_0013a8b8.cpp

void dk_counter_reset_sprite_loops(u32 counter,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; ((DkCounter*)counter)->sprites[0].sq_num = 4; ((DkCounter*)counter)->sprites[1].sq_num = 10; }
}  // namespace n00150660

// 00150678 (was src/anon/auto80_199_queue.cpp)
namespace n00150678 {
// Starts closing the counter display: plays the close animations on its two sprites.
/*TARGET 00150678*/
void dk__COUNTER__close(u32 counter) asm("_Z18dk__COUNTER__closej");
void dk__COUNTER__close(u32 counter) {
    ((DkCounter*)counter)->closing = 1;

    u32 s1 = counter + 840;
    func_00138c10(s1, 5);

    s32 sq_num = -1;
    ((DkSprite*)s1)->sq_num = sq_num;

    u32 sprite = counter + 1248;
    func_00138c10(sprite, 11);
    ((DkSprite*)sprite)->sq_num = sq_num;
}
}  // namespace n00150678

// 001506e0 (was src/anon/batch_w91.cpp)
namespace n001506e0 {
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void func_00139510(void*) asm("func_00139510");
// --- 001506e0
void dk__Obj2D__DoubleSuicideOn(void*) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(void*, s32) asm("dk_sprite_set_parent");
struct Ent506 { void (**vt)(Ent506*); u8 pad[392]; u32 a; u32 b; u8 pad2[4]; };
struct Own506 { void (**vt)(Own506*); u8 pad[44]; u8 sub[792]; Ent506 e[13]; };
// Forces the counter display off right away: releases its sprite, its sub sprite and
// each of its 13 digit sprites (unlinking any paired objects first).
/*TARGET 001506e0*/
void dk__COUNTER__forceLeave(Own506* p) asm("dk__COUNTER__forceLeave");
void dk__COUNTER__forceLeave(Own506* p) {
    if (dk_obj2d_is_registered(p)) p->vt[5](p);
    if (dk_obj2d_is_registered(p->sub)) func_00139510(p->sub);
    for (s32 i = 0; i < 13; i++) {
        if (dk_obj2d_is_registered(&p->e[i])) {
            p->e[i].a = 0;
            dk__Obj2D__DoubleSuicideOn(&p->e[i]);
            if (p->e[i].a) {
                p->e[i].b = 0;
                dk__Obj2D__DoubleSuicideOn(&p->e[i]);
                if (p->e[i].b) dk_sprite_set_parent(&p->e[i], 0);
            }
            p->e[i].vt[5](&p->e[i]);
        }
    }
}
}  // namespace n001506e0

// 001507b8 (was src/anon/perm_001507b8.cpp)
namespace n001507b8 {
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
struct S1507b8
{
  u8 pad[392];
  s32 f392;
  u8 pad2[116];
};
struct O1507b8
{
  u8 pad[48];
  S1507b8 a;
  u8 pad2[412];
  u32 f972;
};
u32 func_0013a7e8(s32) asm("func_0013a7e8");
u32 func_0013d7e0() asm("func_0013d7e0");
void func_00138d60(S1507b8 *, s32, u32, u32, s32, s32, s32) asm("func_00138d60");
void dk__Sprite__create(S1507b8 *, s32, u32, u32, s32, s32) asm("dk__Sprite__create");
u32 func_0023aa78(u8 *) asm("func_0023aa78");
void dk__INFO_BASE__create(O1507b8 *, s32, u32, s32, s32, s32) asm("dk__INFO_BASE__create");
void dk__INFORMATION_WINDOW__init(O1507b8 *, s32) asm("dk__INFORMATION_WINDOW__init");
// Creates the information window: builds its message sprite and second sprite on layer
// 8000, sets their roles, creates the info base with its text, and initialises the
// window with `v`.
/*TARGET 001507b8*/
void dk__INFORMATION_WINDOW__create(O1507b8 *o, s32 v) asm("dk__INFORMATION_WINDOW__create");
void dk__INFORMATION_WINDOW__create(O1507b8 *o, s32 v)
{
  u32 a;
  S1507b8 *s;
  S1507b8 *t;
  u32 b;
  a = func_0013a7e8(1);
  s = &o->a;
  ;
  b = func_0013d7e0();
  func_00138d60(s, 8000, a, b, 0, v, 7);
  dk__Sprite__create((S1507b8 *) (((u8 *) o) + 560), 8000, a, b, 0, 7);
  s->f392 = 1;
  ((S1507b8 *) (((u8 *) o) - -560))->f392 = 2;
  dk__INFO_BASE__create(o, 1, func_0023aa78(((u8 *) o) + 72), 8000, 7, 0);
  o->f972 = 0;
  dk__INFORMATION_WINDOW__init(o, v);
}
}  // namespace n001507b8

// .rodata 0x36b224-0x36b230: gas pad + a format string that the code reads as extern D_
extern "C" const u32 D_0036b224 = 0;
extern const char R_0036b228[8] asm("str_09d") __attribute__((aligned(4))) = "%09d";

// 001508a0 (was src/anon/batch_wcx.cpp)
namespace n001508a0 {
struct T96 { u8 pad[80]; s32 v; u8 pad2[12]; };
void func_002ba2e8(s32, s32) asm("func_002ba2e8");
void func_001395a8(u8*) asm("func_001395a8");
void YS__MESSAGEDRAW__MESSAGEDRAW(T96*, s32, u32, s32, s32) asm("YS__MESSAGEDRAW__MESSAGEDRAW");
s32 func_0023aa18(u8*) asm("func_0023aa18");
// Information window init: plays sound 34, shows the window, measures message `a` to set
// the scroll end and waits 180 frames.
/*TARGET 001508a0*/
void dk__INFORMATION_WINDOW__init(u8* p, u32 a) asm("dk__INFORMATION_WINDOW__init");
void dk__INFORMATION_WINDOW__init(u8* p, u32 a)
{
    func_002ba2e8(34, 0);
    DkSpriteExLayout* q = (DkSpriteExLayout*)(p + 48);
    DkInfoWindow* w = (DkInfoWindow*)p;
    w->flags &= ~2;
    func_001395a8(p + 560);
    T96 t;
    YS__MESSAGEDRAW__MESSAGEDRAW(&t, 0, a, 0, 0);
    s32 v = func_0023aa18(p + 72);
    w->scroll_end = v - t.v;
    q->field_19c = v;
    q->field_1a0 = 0;
    w->wait = 180.0f;
}
}  // namespace n001508a0

// 00150940 (was src/anon/perm_00150940.cpp)
namespace n00150940 {
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
struct Sub
{
  u8 pad[0x188];
  s32 m188;
  u8 pad2[0xc];
  s32 m198;
};
struct Obj
{
  u8 pad[0x30];
  Sub a;
  u8 pad2[(0x230 - 0x30) - (sizeof(Sub))];
  Sub b;
  u32 f0 : 1;
  u32 f1 : 1;
};
void func_00138c10(Sub *, s32) asm("_ZN2dk6Sprite6setNumEi");
void dk__INFORMATION_WINDOW__init(Obj *, s32) asm("dk__INFORMATION_WINDOW__init");
// Sets the text of an information window to message `x` (probably re-inits the window if
// needed).
/*TARGET 00150940*/
void dk__INFORMATION_WINDOW__setMessage(Obj *o, s32 x) asm("dk__INFORMATION_WINDOW__setMessage");
void dk__INFORMATION_WINDOW__setMessage(Obj *o, s32 x)
{
  int new_var2;
  Sub *new_var;
  if (o->f0)
  {
    Sub *a = &o->a;
    Sub *b = &o->b;
    a->m198 = x;
    dk__INFORMATION_WINDOW__init(o, x);
    func_00138c10(a, 0);
    new_var2 = 1;
    func_00138c10(b, 0);
    a->m188 = new_var2;
    new_var = b;
    new_var->m188 = 2;
    o->f0 = 0;
  }
  else
  {
    Sub *a = &o->a;
    a->m198 = x;
    func_00138c10(a, 1);
    a->m188 = -1;
    func_00138c10(&o->b, 2);
    dk__INFORMATION_WINDOW__init(o, x);
    o->f1 = 1;
  }
}
}  // namespace n00150940

// 00150a18 (was src/anon/batch_wcx2.cpp)
namespace n00150a18 {
// 0x0013c080: definition moved into src/anon/unit_0013a8b8.cpp

extern f32 dk_vsync_frame_time asm("dk_vsync_frame_time");
void dk__INFO_BASE__update(u8*) asm("dk__INFO_BASE__update");
s32 func_00139538(u8*) asm("func_00139538");
void func_00139510(u8*) asm("func_00139510");
void scis_set_rect(u8*, s32, s16, u32, s32) asm("scis_set_rect");
void func_00138c40(u8*, s32, s32) asm("func_00138c40");
u32 func_0023aa98(u8*) asm("func_0023aa98");
void func_00150b68(u8*) asm("func_00150b68");
struct NoTail7 { ~NoTail7() {} };
struct Fl7 { u32 busy : 1; u32 alt : 1; u32 rest : 30; };
struct Obj7 { u8 pad[972]; Fl7 fl; };
// Per-frame update of an information window: runs the base update, scrolls the text,
// clips it and handles the wait timer.
/*TARGET 00150a18*/
void dk__INFORMATION_WINDOW__update(u8* p) asm("dk__INFORMATION_WINDOW__update");
void dk__INFORMATION_WINDOW__update(u8* p)
{
    NoTail7 nt;
    dk__INFO_BASE__update(p);
    u8* m = p + 48;
    if (func_00139538(m)) {
        (*(void (**)(u8*))(*(u8**)p + 20))(p);
        func_00139510(p + 560);
        ((Obj7*)p)->fl.busy = 0;
        return;
    }
    Obj7* o = (Obj7*)p;
    if (o->fl.busy) return;
    if (m[404] && !o->fl.alt) o->fl.alt = 1;
    if (!o->fl.alt) {
        scis_set_rect(p + 496, 0, *(s16*)&((DkInfoWindow*)p)->base.pos_y, 1, 1);
    } else {
        scis_set_rect(p + 496, 0, *(s16*)&((DkInfoWindow*)p)->base.pos_y, (u16)func_0023aa98(p + 72), 64);
        if (0.0f < ((DkInfoWindow*)p)->wait) {
            ((DkInfoWindow*)p)->wait -= dk_vsync_frame_time;
        } else {
            if (--((DkSpriteExLayout*)m)->field_19c < ((DkInfoWindow*)p)->scroll_end) func_00150b68(p);
        }
    }
    func_00138c40(m, 0, ((DkInfoBase*)p)->pos_y);
    func_00138c40(p + 560, 0, ((DkInfoBase*)p)->pos_y);
}
}  // namespace n00150a18

// 00150b68 (was src/harata/libdk/information.cpp)
namespace dk { // method 00150b68
void func_00138c10(u32, u32) asm("func_00138c10");
void func_00139598(u32) asm("func_00139598");
// Closes an information window: sets the closing flag and plays its close animation.
/*TARGET 00150b68*/
void INFORMATION_WINDOW_close(INFORMATION_WINDOW* self) asm("_ZN2dk18INFORMATION_WINDOW5closeEv");
void INFORMATION_WINDOW_close(INFORMATION_WINDOW* self) {
    u32 s0 = (u32)self;
    u32 spriteExLayout = (u32)self + 48;

    ((DkInfoWindow*)self)->flags = ((DkInfoWindow*)self)->flags | 1u;
    ((DkSpriteExLayout*)spriteExLayout)->field_198 = 0u;

    func_00138c10(spriteExLayout, 3u);

    ((DkSpriteExLayout*)spriteExLayout)->sprite.sq_num = -1;
    func_00139598(s0 + 560);
}
}  // dk

// 00150bc0 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00150bc0 {
u32 dk_obj2d_is_registered(u32, u32, u32, u32) asm("_Z22dk_obj2d_is_registeredjjjj");
/*TARGET 00150bc0*/
u32 func_00150bc0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00150bc0jjjj");
u32 func_00150bc0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r4 = (u32)((s32)r4 + (48));
    u32 (*fp_call4_00139d78)(u32, u32, u32, u32) = dk_obj2d_is_registered;
    r2 = fp_call4_00139d78(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00150bc0

// 00150be0 (was src/harata/libdk/information.cpp)
namespace dk { // method 00150be0
/*TARGET 00150be0*/
s32 INFORMATION_WINDOW_getMessage(INFORMATION_WINDOW* self) asm("_ZN2dk18INFORMATION_WINDOW10getMessageEv");
s32 INFORMATION_WINDOW_getMessage(INFORMATION_WINDOW* self) {
    return reinterpret_cast<INFORMATION_WINDOW_Layout*>(self)->message;
}
}  // dk

// 00150be8 (was src/anon/batch_w114.cpp)
namespace n00150be8 {
void dk__Obj2D__DoubleSuicideOn(u8*) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(u8*, s32) asm("dk_sprite_set_parent");
void func_00139660(u8*) asm("func_00139660");
void func_00139688(u8*) asm("func_00139688");
void func_00138c40(u8*, s32, u32) asm("func_00138c40");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");
s32 func_0023aa98(u8*) asm("func_0023aa98");
static inline void settle(u8* m) {
    dk__Obj2D__DoubleSuicideOn(m);
    if (((DkSprite*)m)->parent) {
        ((DkSprite*)m)->parent_seq = 0;
        dk__Obj2D__DoubleSuicideOn(m);
        if (((DkSprite*)m)->parent_seq) dk_sprite_set_parent(m, 0);
    }
}
void dk__TIMER__init(u8* p) asm("dk__TIMER__init");
// Initializes the on-screen timer HUD window: creates its digit sprites and places them
// under the parent.
/*TARGET 00150be8*/
void dk__TIMER__init(u8* p) asm("dk__TIMER__init");
void dk__TIMER__init(u8* p) {
    u8* m = p + 496;
    u8* e;
    s32 i, off;
    DkTimer* t = (DkTimer*)p;
    t->closing = 0;
    ((DkSprite*)m)->sq_num = 4;
    t->digits[1].sq_num = 10;
    e = m;
    for (i = 9; i >= 0; i--) {
        ((DkSprite*)e)->parent = (u32)m;
        settle(e);
        func_00139660(e);
        func_00139688(e);
        e += 408;
    }
    ((DkSprite*)m)->parent = 0;
    settle(m);
    func_00138c40(m, t->base.pos_x, t->base.pos_y);
    func_00138c68(p + 1312, 0, 0);
    off = func_0023aa98(p + 1336);
    func_00138c68(p + 1720, off, 0);
    off += func_0023aa98(p + 1744);
    func_00138c68(p + 3760, off, 0);
    off += func_0023aa98(p + 3784);
    func_00138c68(p + 2128, off, 0);
    off += func_0023aa98(p + 2152);
    func_00138c68(p + 2536, off, 0);
    off += func_0023aa98(p + 2560);
    func_00138c68(p + 4168, off, 0);
    off += func_0023aa98(p + 4192);
    func_00138c68(p + 2944, off, 0);
    off += func_0023aa98(p + 2968);
    func_00138c68(p + 3352, off, 0);
    t->field_19a4 = -1;
}
}  // namespace n00150be8

// 00150dc0 (was src/anon/tiny_wrappers_more.cpp)
namespace n00150dc0 {
u32 dk__TIMER__create(u32, u32, u32, u32) asm("_Z17dk__TIMER__createjjjj");
/*TARGET 00150dc0*/
u32 func_00150dc0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00150dc0jjjj");
u32 func_00150dc0(u32 timer, u32 a1, u32 a2, u32 a3) {
    ((DkTimer*)timer)->self_delete = -1;
    return dk__TIMER__create(timer, a1, a2, a3);
}
}  // namespace n00150dc0

// 00150de0 (was src/anon/batch_w1.cpp)
namespace n00150de0 {
void dk__TIMER__create(void*, u32, u32, u32, u32, s32) asm("dk__TIMER__create");
/*TARGET 00150de0*/
// 0x00143b60: definition moved into src/anon/unit_00142c90.cpp

void dk_timer_create_with_param(u8* p, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) asm("dk_timer_create_with_param");
// 0x00143b60: definition moved into src/anon/unit_00142c90.cpp

void dk_timer_create_with_param(u8* p, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    ((DkTimer*)p)->self_delete = a5;
    dk__TIMER__create(p, a1, a2, a3, a4, -1);
}
}  // namespace n00150de0

// 00150e00 (was src/anon/batch_w1630.cpp)
namespace n00150e00 {
struct W1630Seq { u8 pad[344]; };
struct W1630Sprite {
    u8 pad0[24];
    W1630Seq seq;       // 24
    u8 pad1[28];
    void* parent;       // 396
    s32 flag;           // 400
    u8 pad2[4];
};
struct W1630Menu2 {
    u8 pad0[32];
    s32 x, y;               // 32, 36
    u8 pad1[8];
    W1630Sprite root;       // 48
    u8 pad2[40];
    W1630Sprite title;      // 496
    W1630Sprite base;       // 904
    W1630Sprite items[6];   // 1312
    W1630Sprite extra;      // 3760
    W1630Sprite extra2;     // 4168
    u8 pad3[1632];
    W1630Seq seq;           // 6208
    s32 f6552;
    u32 f6556;
};
s32 dk__TIMER__isCreate(W1630Menu2*) asm("dk__TIMER__isCreate");
void dk__TIMER__releaseAlert(W1630Menu2*) asm("dk__TIMER__releaseAlert");
u32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void dk__SpriteImage__create(W1630Sprite*, u32, u32, u32) asm("dk__SpriteImage__create");
s32 func_0013a9d0(void) asm("func_0013a9d0");
void YI__IMAGE__ClutGray(void*, f32) asm("YI__IMAGE__ClutGray");
void YI__IMAGE__InitLoadImage(void*) asm("YI__IMAGE__InitLoadImage");
s32 func_00139538(W1630Sprite*) asm("func_00139538");
void func_00139520(W1630Sprite*) asm("func_00139520");
void dk__Sprite__create(W1630Sprite*, u32, u32, void*, u32, u32) asm("dk__Sprite__create");
void YI__SEQUENCE__Init(W1630Seq*, u32, void*) asm("YI__SEQUENCE__Init");
void func_00239c38(W1630Seq*, s32) asm("func_00239c38");
void YI__SEQUENCE__Control(W1630Seq*) asm("YI__SEQUENCE__Control");
s32 func_0023a950(W1630Seq*) asm("func_0023a950");
s32 func_0023aa78(W1630Seq*) asm("func_0023aa78");
void dk__INFO_BASE__create(W1630Menu2*, u32, s32, u32, u32, s32) asm("dk__INFO_BASE__create");
void dk__TIMER__init(W1630Menu2*) asm("dk__TIMER__init");
void dk__TIMER__create(W1630Menu2* self, u32 a1, u32 a2, s32 mode, u32 a4) asm("_Z17dk__TIMER__createjjjj");
/*TARGET 00150e00*/
// (Re)builds the menu panel: root sprite, title sequence, base/item sprites, then the shared init.
void dk__TIMER__create(W1630Menu2* self, u32 a1, u32 a2, s32 mode, u32 a4) asm("_Z17dk__TIMER__createjjjj");
// (Re)builds the menu panel: root sprite, title sequence, base/item sprites, then the shared init.
void dk__TIMER__create(W1630Menu2* self, u32 a1, u32 a2, s32 mode, u32 a4) {
    void* s5;
    s32 num;
    s32 i;
    W1630Sprite* p;
    s32 cr;
    if (dk__TIMER__isCreate(self)) {
        dk__TIMER__releaseAlert(self);
        return;
    }
    if (!dk_obj2d_is_registered(&self->root)) {
        dk__SpriteImage__create(&self->root, 3600, a1, 9);
        if (func_0013a9d0()) {
            YI__IMAGE__ClutGray((u8*)&self->root + 32, 0.8f);
            YI__IMAGE__InitLoadImage((u8*)&self->root + 32);
        }
    } else if (func_00139538(&self->root)) {
        func_00139520(&self->root);
    }
    s5 = (u8*)&self->root + 32;
    self->f6552 = 0;
    self->f6556 = a2;
    num = 0;
    switch (mode) {
    case 0: num = 26; break;
    case 2: num = 25; break;
    case 1: num = 27; break;
    }
    YI__SEQUENCE__Init(&self->seq, a2, s5);
    func_00239c38(&self->seq, num);
    YI__SEQUENCE__Control(&self->seq);
    self->x = func_0023a950(&self->seq);
    dk__Sprite__create(&self->title, 3600, a2, s5, 3, 9);
    if (!dk_obj2d_is_registered(&self->base)) {
        dk__Sprite__create(&self->base, 3600, a2, s5, 9, 9);
    }
    for (i = 0; i < 6; i++) {
        if (!dk_obj2d_is_registered(&self->items[i])) {
            dk__Sprite__create(&self->items[i], 3600, a2, s5, 12, 9);
        }
    }
    if (!dk_obj2d_is_registered(&self->extra)) {
        dk__Sprite__create(&self->extra, 3600, a2, s5, 23, 9);
    }
    if (!dk_obj2d_is_registered(&self->extra2)) {
        dk__Sprite__create(&self->extra2, 3600, a2, s5, 24, 9);
    }
    cr = func_0023aa78(&self->title.seq);
    if (!dk_obj2d_is_registered(self)) {
        dk__INFO_BASE__create(self, a4, cr, 3600, 9, mode);
    }
    dk__TIMER__init(self);
}
}  // namespace n00150e00

// 001510b0 (was gap, never written)
namespace n001510b0 {
void dk__INFO_BASE__destroy(u8*) asm("_Z22dk__INFO_BASE__destroyjjjjjjjj");
void func_001510b0(u8* p) asm("func_001510b0");
void func_001510b0(u8* p) {
    dk__INFO_BASE__destroy(p);
    if (((DkTimer*)p)->self_delete != -1 && p != 0) ((void (*)(u8*))(*(void***)p)[4])(p);
}
}  // namespace

// 00151100 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00151100 {
// set_vtbl_36eb28_then_call
u32 func_0023aa98(u32, u32, u32, u32) asm("_Z13func_0023aa98jjjj");
// Returns 1 when `a1` is nonzero and func_0023aa98 on the timer sequence (offset 928) returns
// exactly 1, else 0.
/*TARGET 00151100*/
u32 dk_timer_seq_param_is_one(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z25dk_timer_seq_param_is_onejjjj");
u32 dk_timer_seq_param_is_one(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r16;
    r4 = (u32)((s32)r4 + (928));
    r16 = r5;
    u32 (*fp_call4_0023aa98)(u32, u32, u32, u32) = func_0023aa98;
    r2 = fp_call4_0023aa98(r4, r5, r6, r7);
    r16 = ((u32)0u < (u32)r16);
    r2 = (u32)(r2 ^ 0x0001u);
    if (r2 != 0u) r16 = 0u;
    r2 = r16;
    return r2;
}
}  // namespace n00151100

// 00151138 (was src/anon/batch_w1898.cpp)
namespace n00151138 {
struct W1898Seq { u8 pad[344]; };
struct W1898Sprite {
    u8 pad0[24];
    W1898Seq seq;       // 24
    u8 pad1[28];
    void* parent;       // 396
    s32 flag;           // 400
    u8 pad2[4];
};
struct W1898Menu2 {
    u8 pad0[32];
    s32 x, y;               // 32, 36
    u8 pad1[8];
    W1898Sprite root;       // 48
    u8 pad2[40];
    W1898Sprite title;      // 496
    W1898Sprite base;       // 904
    W1898Sprite items[6];   // 1312
    W1898Sprite extra;      // 3760
    W1898Sprite extra2;     // 4168
    W1898Sprite icons[4];   // 4576
    W1898Seq seq;           // 6208
    u32 flags;              // 6552
    u32 f6556;
    s32 time;               // 6560
    s32 shown;              // 6564
    s32 f6568;
};
void dk__INFO_BASE__update(W1898Menu2*) asm("dk__INFO_BASE__update");
u32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void dk__TIMER__forceLeave(W1898Menu2*) asm("dk__TIMER__forceLeave");
void func_00138c40(W1898Sprite*, s32, s32) asm("func_00138c40");
s32 timer_get_count(void) asm("timer_get_count");
void dk__Clock__vCountToHMSMS(s32, s32*, s32*, s32*, s32*) asm("dk__Clock__vCountToHMSMS");
s32 dk_timer_seq_param_is_one(W1898Menu2*, s32) asm("dk_timer_seq_param_is_one");
void func_00150260(void*, s32, s32, s32*) asm("func_00150260");
void func_00138c10(W1898Sprite*, s32) asm("func_00138c10");
s32 func_0014c9a0(void) asm("func_0014c9a0");
void dk__Sprite__create(W1898Sprite*, u32, u32, void*, u32, u32) asm("dk__Sprite__create");
void func_002ba2e8(s32, s32) asm("func_002ba2e8");
extern u8 D_0034a580[] asm("D_0034a580");
// Updates the on-screen timer window: turns the counter into minutes,
// seconds and hundredths and updates its sprites; leaves when asked.
/*TARGET 00151138*/
void dk__TIMER__update(W1898Menu2* self) asm("dk__TIMER__update");
void dk__TIMER__update(W1898Menu2* self) {
    s32 buf[2];
    s32 a, b, c, d;
    s32 v;
    u32 s3;
    void* s4;
    dk__INFO_BASE__update(self);
    if (self->f6568 == 1) {
        if (!dk_obj2d_is_registered(&self->title)) {
            dk__TIMER__forceLeave(self);
        }
        return;
    }
    func_00138c40(&self->title, self->x, self->y);
    a = 0;
    b = 0;
    c = 0;
    d = 0;
    if (self->time == -1) {
        v = timer_get_count();
    } else {
        v = self->time;
    }
    dk__Clock__vCountToHMSMS(v, &a, &b, &c, &d);
    if (a != 0) {
        return;
    }
    if (self->shown != v) {
        if (dk_timer_seq_param_is_one(self, v)) {
            v += 60;
            dk__Clock__vCountToHMSMS(v, &a, &b, &c, &d);
        }
        func_00150260(D_0034a580, b, 2, buf);
        func_00138c10(&self->items[0], buf[1]);
        func_00138c10(&self->items[1], buf[0]);
        func_00150260(D_0034a580, c, 2, buf);
        func_00138c10(&self->items[2], buf[1]);
        func_00138c10(&self->items[3], buf[0]);
        func_00150260(D_0034a580, d, 2, buf);
        func_00138c10(&self->items[4], buf[1]);
        func_00138c10(&self->items[5], buf[0]);
        func_00138c10(&self->extra, 23);
        func_00138c10(&self->extra2, 24);
        if (dk_timer_seq_param_is_one(self, v)) {
            v -= 60;
            dk__Clock__vCountToHMSMS(v, &a, &b, &c, &d);
        }
    }
    if (self->time == -1 && func_0014c9a0() && a == 0 && b == 0) {
        s3 = self->f6556;
        s4 = (u8*)&self->root + 32;
        if (c == 2 && !dk_obj2d_is_registered(&self->icons[0]) && (self->flags & 1) == 0) {
            dk__Sprite__create(&self->icons[0], 3600, s3, s4, 31, 7);
            self->flags |= 1;
            func_002ba2e8(43, 0);
        } else if (c == 1 && !dk_obj2d_is_registered(&self->icons[1]) && !(self->flags & 2)) {
            dk__Sprite__create(&self->icons[1], 3600, s3, s4, 30, 7);
            self->flags |= 2;
            func_002ba2e8(43, 0);
        } else if (c == 0 && !dk_obj2d_is_registered(&self->icons[2]) && !(self->flags & 4)) {
            dk__Sprite__create(&self->icons[2], 3600, s3, s4, 29, 7);
            self->flags |= 4;
            func_002ba2e8(43, 0);
        } else if (v == 0 && !dk_obj2d_is_registered(&self->icons[3]) && !(self->flags & 8)) {
            dk__Sprite__create(&self->icons[3], 3600, s3, s4, 28, 7);
            self->flags |= 8;
        }
    }
    self->shown = v;
}
}  // namespace n00151138

// 001514b0 (was src/anon/batch_w13.cpp)
namespace n001514b0 {
// zero_fields_0_4_6_8
void func_00138c10(void*, s32) asm("func_00138c10");
extern void (*yi_mcard_command_table[])(void) asm("yi_mcard_command_table");
/*TARGET 001514b0*/
// 0x0013f4d8: definition moved into src/anon/unit_0013ef70.cpp

// 0014dbc8: moved to src/anon/unit_0014d680.cpp

void dk__TIMER__alert(u8* p) asm("dk__TIMER__alert");
// 0x0013f4d8: definition moved into src/anon/unit_0013ef70.cpp

// 0014dbc8: moved to src/anon/unit_0014d680.cpp

void dk__TIMER__alert(u8* p) {
    func_00138c10(p + 496, 0);
    func_00138c10(p + 904, 6);
}
}  // namespace n001514b0

// 001514e8 (was src/anon/batch_w20.cpp)
namespace n001514e8 {
void func_00138c10(void*, u32) asm("func_00138c10");
void dk__TIMER__init(void*) asm("dk__TIMER__init");
/*TARGET 001514e8*/
// 0x001385c0: definition moved into src/anon/unit_00138480.cpp

// 00149c08: moved to src/harata/libdk/area.cpp

void dk__TIMER__releaseAlert(u8* p) asm("dk__TIMER__releaseAlert");
// 0x001385c0: definition moved into src/anon/unit_00138480.cpp

// 00149c08: moved to src/harata/libdk/area.cpp

void dk__TIMER__releaseAlert(u8* p) {
    func_00138c10(p + 496, 3);
    func_00138c10(p + 904, 9);
    dk__TIMER__init(p);
}
}  // namespace n001514e8

// 00151528 (was src/anon/auto80_199_queue.cpp)
namespace n00151528 {
// Starts closing the mission timer: plays the close animations on its two sprites.
/*TARGET 00151528*/
void dk__TIMER__close(u32 a0) asm("_Z16dk__TIMER__closej");
void dk__TIMER__close(u32 timer) {
    ((DkTimer*)timer)->closing = 1;

    u32 s1 = timer + 496;
    func_00138c10(s1, 5);

    s32 sq_num = -1;
    ((DkSprite*)s1)->sq_num = sq_num;

    u32 sprite = timer + 904;
    func_00138c10(sprite, 11);
    ((DkSprite*)sprite)->sq_num = sq_num;
}
}  // namespace n00151528

// 00151590 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00151590 {
u32 dk_obj2d_is_registered(u32, u32, u32, u32) asm("_Z22dk_obj2d_is_registeredjjjj");
// Returns whether the timer display is on screen.
/*TARGET 00151590*/
u32 dk__TIMER__isCreate(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19dk__TIMER__isCreatejjjj");
u32 dk__TIMER__isCreate(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r4 = (u32)((s32)r4 + (496));
    u32 (*fp_call4_00139d78)(u32, u32, u32, u32) = dk_obj2d_is_registered;
    r2 = fp_call4_00139d78(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00151590

// 001515b0 (was src/anon/batch_w91.cpp)
namespace n001515b0 {
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void func_00139510(void*) asm("func_00139510");
/*TARGET 001515b0*/
// --- 001515b0
void dk__TIMER__forceLeave(u8* p) asm("dk__TIMER__forceLeave");
// --- 001515b0
void dk__TIMER__forceLeave(u8* p) {
    s32 i;
    if (dk_obj2d_is_registered(p)) (*(void (**)(u8*))(*(u8**)p + 20))(p);
    if (dk_obj2d_is_registered(p + 48)) func_00139510(p + 48);
    for (i = 0; i < 10; i++) {
        u8* o = p + 496 + i * 408;
        if (dk_obj2d_is_registered(o)) (*(void (**)(u8*))(*(u8**)o + 20))(o);
    }
    for (i = 0; i < 4; i++) {
        u8* o = p + 4576 + i * 408;
        if (dk_obj2d_is_registered(o)) (*(void (**)(u8*))(*(u8**)o + 20))(o);
    }
}
}  // namespace n001515b0

// 00151690 (was src/anon/tiny_auto80_queue.cpp)
namespace n00151690 {
// Returns how full a mission gauge is (current over maximum).
/*TARGET 00151690*/
f32 scale_ratio_2888_2880(u32 a0) asm("_Z21scale_ratio_2888_2880j");
f32 scale_ratio_2888_2880(u32 missionGauge) {  // scale_ratio_2888_2880
    f32 max_value = *(volatile f32*)&((DkMissionGauge*)missionGauge)->max_value;
    f32 cur = *(volatile f32*)&((DkMissionGauge*)missionGauge)->cur;
    return (f32)(cur / max_value);
}
}  // namespace n00151690

// 001516b0 (was src/anon/batch_w2418_nsa.cpp)
namespace n001516b0 {
struct W2418Seq { u8 pad[344]; };
struct W2418Sprite {
    u8 pad0[24];
    W2418Seq seq;       // 24
    u8 pad1[28];
    void* parent;       // 396
    s32 flag;           // 400
    u8 pad2[4];
};
struct W2418Menu3 {
    u8 pad0[32];
    s32 x, y;               // 32, 36
    u8 pad1[8];
    W2418Sprite root;       // 48
    u8 pad2[40];
    W2418Seq title;         // 496
    W2418Sprite spr[5];     // 840
    union { f32 f; u8 c; } f2880;
    union { u32 u; u8 c; } p2884;
    f32 f2888;
    f32 f2892;
    union { s32 i; u8 c; } f2896;
};
void dk__SpriteImage__create(W2418Sprite*, u32, u32, u32) asm("dk__SpriteImage__create");
void dk__Sprite__create(W2418Sprite*, u32, u32, void*, u32, u32) asm("dk__Sprite__create");
s32 func_0013a9d0(void) asm("func_0013a9d0");
void YI__IMAGE__ClutGray(void*, f32) asm("YI__IMAGE__ClutGray");
void YI__IMAGE__InitLoadImage(void*) asm("YI__IMAGE__InitLoadImage");
void dk__Obj2D__DoubleSuicideOn(W2418Sprite*) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(W2418Sprite*, u32) asm("dk_sprite_set_parent");
void func_00139660(W2418Sprite*) asm("func_00139660");
void func_00139688(W2418Sprite*) asm("func_00139688");
void func_00138c68(W2418Sprite*, s32, s32) asm("func_00138c68");
void func_00138c40(W2418Sprite*, s32, s32) asm("func_00138c40");
void YI__SEQUENCE__Init(W2418Seq*, u32, void*) asm("YI__SEQUENCE__Init");
void func_00239c38(W2418Seq*, s32) asm("func_00239c38");
void YI__SEQUENCE__Control(W2418Seq*) asm("YI__SEQUENCE__Control");
s32 func_0023a950(W2418Seq*) asm("func_0023a950");
s32 func_0023a988(W2418Seq*) asm("func_0023a988");
s32 func_0023aa18(W2418Seq*) asm("func_0023aa18");
s32 func_0023aa38(W2418Seq*) asm("func_0023aa38");
s32 func_0023aa78(W2418Seq*) asm("func_0023aa78");
void dk__INFO_BASE__create(W2418Menu3*, u32, s32, u32, u32, s32) asm("dk__INFO_BASE__create");
void dk__MISSION_GAUGE__updateGauge(W2418Menu3*) asm("dk__MISSION_GAUGE__updateGauge");
void dk_mission_gauge_reset_sprite_loops(W2418Menu3*) asm("dk_mission_gauge_reset_sprite_loops");
static inline void W2418_setParent(W2418Sprite* obj, W2418Sprite* parent) {
    obj->parent = parent;
    dk__Obj2D__DoubleSuicideOn(obj);
    if (obj->parent != 0) {
        obj->flag = 0;
        dk__Obj2D__DoubleSuicideOn(obj);
        if (obj->flag != 0) {
            dk_sprite_set_parent(obj, 0);
        }
    }
}
// Creates a mission gauge (the bar shown during missions, such as a timer or a protect
// gauge): loads its image (grey palette if needed), starts its sequence and creates the
// sprite and info bar. `mode`, `pv` and `f` probably set the gauge kind and value.
/*TARGET 001516b0*/
void dk__MISSION_GAUGE__create(W2418Menu3* self, u32 a1, u32 a2, s32 mode, f32* pv, u32 a5, f32 f) asm("dk__MISSION_GAUGE__create");
void dk__MISSION_GAUGE__create(W2418Menu3* self, u32 a1, u32 a2, s32 mode, f32* pv, u32 a5, f32 f) {
    s32 num;
    void* s5;
    s32 cr, i;
    self->p2884.u = (u32)pv;
    self->f2880.f = f;
    self->f2896.i = 0;
    self->f2888 = *pv;
    dk__SpriteImage__create(&self->root, 3400, a1, 10);
    s32 r = func_0013a9d0();
    if (r) {
        s5 = (u8*)&self->root + 32;
        YI__IMAGE__ClutGray(s5, 0.8f);
        YI__IMAGE__InitLoadImage(s5);
    } else {
        s5 = (u8*)&self->root + 32;
    }
    f32 nm1 = -1.0f;
    num = 0;
    switch (mode) {
    case 0: num = 16; break;
    case 2: num = 15; break;
    case 1: num = 17; break;
    }
    YI__SEQUENCE__Init(&self->title, a2, s5);
    func_00239c38(&self->title, num);
    YI__SEQUENCE__Control(&self->title);
    self->x = func_0023a950(&self->title);
    dk__Sprite__create(&self->spr[0], 3400, a2, s5, 3, 10);
    dk__Sprite__create(&self->spr[1], 3400, a2, s5, 12, 10);
    dk__Sprite__create(&self->spr[2], 3400, a2, s5, 13, 10);
    dk__Sprite__create(&self->spr[3], 3400, a2, s5, 14, 10);
    dk__Sprite__create(&self->spr[4], 3400, a2, s5, 9, 10);
    cr = func_0023aa78(&self->spr[0].seq);
    dk__INFO_BASE__create(self, a5, cr, 3400, 10, mode);
    dk__MISSION_GAUGE__updateGauge(self);
    for (i = 0; i < 5; i++) {
        W2418_setParent(&self->spr[i], &self->spr[0]);
        func_00139660(&self->spr[i]);
        func_00139688(&self->spr[i]);
        func_00138c68(&self->spr[i], func_0023a950(&self->spr[0].seq), func_0023a988(&self->spr[0].seq));
    }
    func_00138c68(&self->spr[2], func_0023aa18(&self->spr[0].seq), func_0023aa38(&self->spr[0].seq));
    W2418_setParent(&self->spr[0], 0);
    func_00138c40(&self->spr[0], self->x, self->y);
    dk_mission_gauge_reset_sprite_loops(self);
    self->f2892 = nm1;
}
}  // namespace n001516b0

// 001519b8 (was gap, never written)
namespace n001519b8 {
void dk__INFO_BASE__destroy(u8*) asm("_Z22dk__INFO_BASE__destroyjjjjjjjj");
void func_001519b8(u8* p) asm("func_001519b8");
void func_001519b8(u8* p) {
    dk__INFO_BASE__destroy(p);
    if (p) ((void (*)(u8*))(*(void***)p)[4])(p);
}
}  // namespace

// 001519f8 (was src/anon/batch_w68.cpp)
namespace n001519f8 {
/* ---- 001519f8 ---- */
s32 func_0023aa98(void*) asm("func_0023aa98");
f32 scale_ratio_2888_2880(void*) asm("scale_ratio_2888_2880");
// scale_ratio_2888_2880
void YI__SEQUENCE__SetScaleY(void*, f32) asm("YI__SEQUENCE__SetScaleY");
// obj_set_float312_and_flags
void func_00138c68(void*, s32, u32) asm("func_00138c68");
// Mission gauge: updates the bar fill and the number from the current value.
/*TARGET 001519f8*/
void dk__MISSION_GAUGE__updateGauge(u8* p) asm("dk__MISSION_GAUGE__updateGauge");
void dk__MISSION_GAUGE__updateGauge(u8* p) {
    u8* a = p + 1272;
    u8* b = p + 1680;
    u8* c = p + 2064;
    f32 n = (f32)func_0023aa98(p + 2088);
    YI__SEQUENCE__SetScaleY(a, scale_ratio_2888_2880(p));  // obj_set_float312_and_flags
    YI__SEQUENCE__SetScaleY(b, 1.0f - scale_ratio_2888_2880(p));  // obj_set_float312_and_flags
    func_00138c68(c, (s32)(scale_ratio_2888_2880(p) * n), 0);
}
}  // namespace n001519f8

// 00151aa8 (was src/anon/batch_w55.cpp)
namespace n00151aa8 {
// zero_global_byte_g
void dk__INFO_BASE__update(u8*) asm("dk__INFO_BASE__update");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void dk__MISSION_GAUGE__forceLeave(u8*) asm("dk__MISSION_GAUGE__forceLeave");
void func_00138c40(u8*, u32, u32) asm("func_00138c40");
void dk__MISSION_GAUGE__updateGauge(u8*) asm("dk__MISSION_GAUGE__updateGauge");
/*TARGET 00151aa8*/
// 0x001407d0: definition moved into src/anon/unit_0013fca8.cpp

void dk__MISSION_GAUGE__update(u8* p) asm("dk__MISSION_GAUGE__update");
// 0x001407d0: definition moved into src/anon/unit_0013fca8.cpp

void dk__MISSION_GAUGE__update(u8* p) {
    dk__INFO_BASE__update(p);
    DkMissionGauge* g = (DkMissionGauge*)p;
    if (g->closing == 1) {
        if (!dk_obj2d_is_registered(p + 840)) {
            dk__MISSION_GAUGE__forceLeave(p);
        }
        return;
    }
    func_00138c40(p + 840, g->base.pos_x, g->base.pos_y);
    f32 f = *g->src;
    g->cur = f;
    if (g->prev != f) dk__MISSION_GAUGE__updateGauge(p);
    g->prev = g->cur;
}
}  // namespace n00151aa8

// 00151b40 (was src/anon/batch_w14.cpp)
namespace n00151b40 {
// zero_fields_0_4_6_8
void func_00138c10(void*, s32) asm("func_00138c10");
/*TARGET 00151b40*/
// 0x001418e8: definition moved into src/anon/unit_00141458.cpp

// 0014dc08: moved to src/anon/unit_0014d680.cpp

void dk__MISSION_GAUGE__alert(u8* p) asm("dk__MISSION_GAUGE__alert");
// 0x001418e8: definition moved into src/anon/unit_00141458.cpp

// 0014dc08: moved to src/anon/unit_0014d680.cpp

void dk__MISSION_GAUGE__alert(u8* p) {
    func_00138c10(p + 840, 0);
    func_00138c10(p + 2472, 6);
}
}  // namespace n00151b40

// 00151b78 (was src/anon/auto80_199_queue.cpp)
namespace n00151b78 {
// Turns off the alert animation of a mission gauge.
/*TARGET 00151b78*/
void dk__MISSION_GAUGE__releaseAlert(u32 a0) asm("_Z31dk__MISSION_GAUGE__releaseAlertj");
void dk__MISSION_GAUGE__releaseAlert(u32 a0) {
    u32 s1 = a0 + 840;
    func_00138c10(s1, 4);

    s32 sq_num = -1;
    ((DkSprite*)s1)->sq_num = sq_num;

    u32 sprite = a0 + 2472;
    func_00138c10(sprite, 10);
    ((DkSprite*)sprite)->sq_num = sq_num;
}
}  // namespace n00151b78

// 00151bd8 (was src/anon/tiny_more2.cpp)
namespace n00151bd8 {
/*TARGET 00151bd8*/
void dk_mission_gauge_reset_sprite_loops(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z35dk_mission_gauge_reset_sprite_loopsjjjj");
void dk_mission_gauge_reset_sprite_loops(u32 missionGauge,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; ((DkMissionGauge*)missionGauge)->sprites[0].sq_num = 4; ((DkMissionGauge*)missionGauge)->sprites[4].sq_num = 10; }
}  // namespace n00151bd8

// 00151bf0 (was src/anon/auto80_199_queue.cpp)
namespace n00151bf0 {
// Starts closing the mission gauge: plays the close animations on its two sprites.
/*TARGET 00151bf0*/
void dk__MISSION_GAUGE__close(u32 missionGauge) asm("_Z24dk__MISSION_GAUGE__closej");
void dk__MISSION_GAUGE__close(u32 missionGauge) {
    ((DkMissionGauge*)missionGauge)->closing = 1;

    u32 s0 = missionGauge;
    u32 sprite = missionGauge + 840;

    func_00138c10(sprite, 5);
    s0 = s0 + 2472;
    func_00138c10(s0, 11);

    s32 v = -1;
    ((DkSprite*)sprite)->sq_num = v;
    ((DkSprite*)s0)->sq_num = v;
}
}  // namespace n00151bf0

// 00151c50 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00151c50 {
u32 dk_obj2d_is_registered(u32, u32, u32, u32) asm("_Z22dk_obj2d_is_registeredjjjj");
// Returns whether the mission gauge is on screen.
/*TARGET 00151c50*/
u32 dk__MISSION_GAUGE__isCreate(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27dk__MISSION_GAUGE__isCreatejjjj");
u32 dk__MISSION_GAUGE__isCreate(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r4 = (u32)((s32)r4 + (840));
    u32 (*fp_call4_00139d78)(u32, u32, u32, u32) = dk_obj2d_is_registered;
    r2 = fp_call4_00139d78(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00151c50

// 00151c70 (was src/anon/batch_w77.cpp)
namespace n00151c70 {
typedef void (*VFn)(void*);
struct Elem { void** vt; u8 pad[392]; u32 f396; u32 f400; u8 pad2[4]; };
struct Own { void** vt; u8 pad[44]; u8 sub[792]; Elem e[5]; };
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_00139510(void*) asm("func_00139510");
void dk__Obj2D__DoubleSuicideOn(void*) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(void*, s32) asm("dk_sprite_set_parent");
// Removes the mission gauge right away: hides the gauge and its sub sprite, and for each
// of the 5 elements turns off their linked kill flags, unparents them and hides them.
/*TARGET 00151c70*/
void dk__MISSION_GAUGE__forceLeave(Own* p) asm("dk__MISSION_GAUGE__forceLeave");
void dk__MISSION_GAUGE__forceLeave(Own* p)
{
    if (dk_obj2d_is_registered(p)) ((VFn)p->vt[5])(p);
    if (dk_obj2d_is_registered(p->sub)) func_00139510(p->sub);
    Elem* e = p->e;
    for (s32 i = 0; i < 5; i++, e++) {
        if (dk_obj2d_is_registered(e)) {
            p->e[i].f396 = 0;
            dk__Obj2D__DoubleSuicideOn(e);
            if (p->e[i].f396) {
                p->e[i].f400 = 0;
                dk__Obj2D__DoubleSuicideOn(e);
                if (p->e[i].f400) dk_sprite_set_parent(e, 0);
            }
            ((VFn)p->e[i].vt[5])(e);
        }
    }
}
}  // namespace n00151c70

// 00151d48 (was src/anon/batch_wcx.cpp)
namespace n00151d48 {
// 0x00140150: definition moved into src/anon/unit_0013fca8.cpp

s32 dk__Exp__getSeqNumber(void*, u32, s32*) asm("dk__Exp__getSeqNumber");
void func_00239c38(void*, s32) asm("func_00239c38");
s32 func_0023aa98(void*) asm("func_0023aa98");
extern u8 dk_get_munny_digit_seqs[] asm("dk_get_munny_digit_seqs");
struct E344 { u8 d[344]; };
struct S151 { u8 pad[456]; E344 e[7]; s32 arr[7]; u32 key; s32 n; };
/*TARGET 00151d48*/
// 00151d48: load up to 7 entries and keep a running total of their sizes
void dk__GET_MUNNY__initNumber(S151* p) asm("dk__GET_MUNNY__initNumber");
// 00151d48: load up to 7 entries and keep a running total of their sizes
void dk__GET_MUNNY__initNumber(S151* p)
{
    s32 buf[8];
    s32 sum = 0;
    p->n = dk__Exp__getSeqNumber(dk_get_munny_digit_seqs, p->key, buf);
    for (s32 i = 0; i < p->n; i++) {
        func_00239c38(&p->e[i], buf[i]);
        sum += func_0023aa98(&p->e[i]);
        p->arr[i] = sum;
    }
}
}  // namespace n00151d48

// 00151df0 (was src/anon/batch_w95.cpp)
namespace n00151df0 {
struct Vq {
    f32 x, y, z, w;
    Vq& operator=(const Vq& s) {
        if (this != &s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&s) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
void dk__GET_MUNNY__create(u32, u32, u32, u32) asm("_Z21dk__GET_MUNNY__createjjjj");
static inline Vq operator*(const Vq& a, f32 s) {
    Vq r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(s) : "$8", "memory");
    return r;
}
s32 dk__GET_MUNNY__isCreate(u32, u32) asm("dk__GET_MUNNY__isCreate");
void dk__GET_MUNNY__addMunny(u32, u32) asm("dk__GET_MUNNY__addMunny");
u32 func_0013e678(void) asm("func_0013e678");
u32 func_0013a7e8(u32) asm("func_0013a7e8");
void dk__Sprite__create(u8*, u32, u32, u32, u32, u32) asm("dk__Sprite__create");
void dk__Obj2D__DoubleSuicideOn(u8*) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(u8*, u32) asm("dk_sprite_set_parent");
void func_00138c40(u8*, u32, u32) asm("func_00138c40");
void YI__SEQUENCE__Init(u8*, u32, u32) asm("YI__SEQUENCE__Init");
void YI__SEQUENCE__SetNumber(u8*, u32) asm("YI__SEQUENCE__SetNumber");
void dk__GET_MUNNY__initNumber(u8*) asm("dk__GET_MUNNY__initNumber");
u32 func_0023aa78(u8*) asm("func_0023aa78");
void dk__INFO_BASE__create(u8*, u32, u32, u32, u32, u32) asm("dk__INFO_BASE__create");
// Creates the "munny got" counter display, or adds the amount to the one already shown:
// creates its sprite and sequence under the HUD parent.
/*TARGET 00151df0*/
void dk__GET_MUNNY__create(u32 a, u32 b, u32, u32) asm("_Z21dk__GET_MUNNY__createjjjj");
void dk__GET_MUNNY__create(u32 a, u32 b, u32, u32) {
    u8* p = (u8*)a;
    if (dk__GET_MUNNY__isCreate(a, b)) {
        dk__GET_MUNNY__addMunny(a, b);
        return;
    }
    ((DkInfoNumber*)p)->value = b;
    u32 w = func_0013e678();
    u32 m = func_0013a7e8(0);
    u8* q = p + 48;
    dk__Sprite__create(q, 4600, m, w, 17, 7);
    ((DkSprite*)q)->parent = 0;
    dk__Obj2D__DoubleSuicideOn(q);
    if (((DkSprite*)q)->parent) {
        ((DkSprite*)q)->parent_seq = 0;
        dk__Obj2D__DoubleSuicideOn(q);
        if (((DkSprite*)q)->parent_seq) dk_sprite_set_parent(q, 0);
    }
    func_00138c40(q, 0, ((DkInfoBase*)p)->pos_y);
    u8* r = p + 456;
    for (s32 i = 0; i < 7; i++) {
        YI__SEQUENCE__Init(r, m, w);
        YI__SEQUENCE__SetNumber(r, 28);
        r += 344;
    }
    dk__GET_MUNNY__initNumber(p);
    dk__INFO_BASE__create(p, 17, func_0023aa78(p + 72), 4600, 7, 0);
}
}  // namespace n00151df0

// 00151f40 (was src/anon/batch_w63.cpp)
namespace n00151f40 {
typedef void (*VFn)(void*);
// clear_quads_set_flags
void dk__INFO_BASE__update(void*) asm("dk__INFO_BASE__update");
s32 func_00139538(void*) asm("func_00139538");
void func_00138c40(void*, s32, u32) asm("func_00138c40");
void YI__SEQUENCE__Control(void*) asm("YI__SEQUENCE__Control");
// Munny pickup HUD update: removes itself when its sprite ends, otherwise moves it and
// steps each digit.
/*TARGET 00151f40*/
void dk__GET_MUNNY__update(u8* p) asm("dk__GET_MUNNY__update");
void dk__GET_MUNNY__update(u8* p) {
    dk__INFO_BASE__update(p);
    if (func_00139538(p + 48)) {
        (*(VFn*)(*(u8**)p + 20))(p);
        return;
    }
    func_00138c40(p + 48, 0, ((DkInfoNumber*)p)->base.pos_y);
    for (s32 i = 0; i < ((DkInfoNumber*)p)->digit_count; i++)
        YI__SEQUENCE__Control(p + 456 + i * 344);
}
}  // namespace n00151f40

// 00151fe0 (was gap, never written)
namespace n00151fe0 {
void dk__Obj2D__draw(u8*) asm("dk__Obj2D__draw");
void func_00138c50(u8*, s32*, s32*) asm("func_00138c50");
void func_00138cd0(u8*, s32*, s32*) asm("func_00138cd0");
void YI__SEQUENCE__Draw(u8*) asm("YI__SEQUENCE__Draw");
// Draws an info number: draws the base sprite, then each digit sprite at the window
// position plus its digit offset.
void func_00151fe0(u8* p) asm("func_00151fe0");
void func_00151fe0(u8* p) {
    s32 i = 0;
    u8* w = p + 48;
    dk__Obj2D__draw(p);
    s32 x, y, dx, dy;
    dx = 0; dy = 0; x = 0; y = 0;
    func_00138c50(w, &x, &y);
    func_00138cd0(w, &dx, &dy);
    x += dx; y += dy;
    for (; i < ((DkInfoNumber*)p)->digit_count; i++) {
        u8* e = p + 456 + i * 344;
        ((YiSequence*)e)->x = x + ((DkInfoNumber*)p)->digit_x[i];
        ((YiSequence*)e)->y = y;
        YI__SEQUENCE__Draw(e);
    }
}
}  // namespace

// 001520c0 (was src/anon/batch_w20.cpp)
namespace n001520c0 {
void func_00138c10(void*, u32) asm("func_00138c10");
void dk__GET_MUNNY__initNumber(void*) asm("dk__GET_MUNNY__initNumber");
// Adds munny to the shown count and plays the count animation.
/*TARGET 001520c0*/
void dk__GET_MUNNY__addMunny(u8* p, s32 a) asm("dk__GET_MUNNY__addMunny");
void dk__GET_MUNNY__addMunny(u8* p, s32 a) {
    ((DkInfoNumber*)p)->value += a;
    func_00138c10(p + 48, 17);
    dk__GET_MUNNY__initNumber(p);
}
}  // namespace n001520c0

// 00152100 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00152100 {
u32 dk_obj2d_is_registered(u32, u32, u32, u32) asm("_Z22dk_obj2d_is_registeredjjjj");
// Returns whether the munny pick up display is on screen.
/*TARGET 00152100*/
u32 dk__GET_MUNNY__isCreate(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23dk__GET_MUNNY__isCreatejjjj");
u32 dk__GET_MUNNY__isCreate(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r4 = (u32)((s32)r4 + (48));
    u32 (*fp_call4_00139d78)(u32, u32, u32, u32) = dk_obj2d_is_registered;
    r2 = fp_call4_00139d78(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00152100

// 00152120 (was src/anon/batch_wcx.cpp)
namespace n00152120 {
s32 dk__Exp__getSeqNumber(void*, u32, s32*) asm("dk__Exp__getSeqNumber");
void func_00239c38(void*, s32) asm("func_00239c38");
s32 func_0023aa98(void*) asm("func_0023aa98");
extern u8 dk_next_exp_digit_seqs[] asm("dk_next_exp_digit_seqs");
struct E344 { u8 d[344]; };
struct S151 { u8 pad[456]; E344 e[7]; s32 arr[7]; u32 key; s32 n; };
// Sets up the digits of the "next EXP" display and the running width of each digit.
/*TARGET 00152120*/
void dk__NEXT_EXP__initNumber(S151* p) asm("dk__NEXT_EXP__initNumber");
void dk__NEXT_EXP__initNumber(S151* p)
{
    s32 buf[8];
    s32 sum = 0;
    p->n = dk__Exp__getSeqNumber(dk_next_exp_digit_seqs, p->key, buf);
    for (s32 i = 0; i < p->n; i++) {
        func_00239c38(&p->e[i], buf[i]);
        sum += func_0023aa98(&p->e[i]);
        p->arr[i] = sum;
    }
}
}  // namespace n00152120

// 001521c8 (was src/anon/batch_w96.cpp)
namespace n001521c8 {
u32 dk__NEXT_EXP__isCreate(u32, u32) asm("dk__NEXT_EXP__isCreate");
void dk__NEXT_EXP__setNumber(u32, u32) asm("dk__NEXT_EXP__setNumber");
u32 func_0013e678(void) asm("func_0013e678");
u32 func_0013a7e8(u32) asm("func_0013a7e8");
void dk__Sprite__create(u32, u32, u32, u32, u32, u32) asm("dk__Sprite__create");
void dk__Obj2D__DoubleSuicideOn(u32) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(u32, u32) asm("dk_sprite_set_parent");
void func_00138c40(u32, u32, u32) asm("func_00138c40");
void YI__SEQUENCE__Init(u32, u32, u32) asm("YI__SEQUENCE__Init");
void YI__SEQUENCE__SetNumber(u32, u32) asm("YI__SEQUENCE__SetNumber");
void dk__NEXT_EXP__initNumber(u32) asm("dk__NEXT_EXP__initNumber");
u32 func_0023aa78(u32) asm("func_0023aa78");
void dk__INFO_BASE__create(u32, u32, u32, u32, u32, u32) asm("dk__INFO_BASE__create");
// push_entry_onto_slot_list

// Builds the widget: icons, 7 child panels, then hands off to the shared init.
void dk__NEXT_EXP__create(u32 a0, u32 a1, u32, u32) asm("_Z20dk__NEXT_EXP__createjjjj");
/*TARGET 001521c8*/
void dk__NEXT_EXP__create(u32 self, u32 id, u32, u32) asm("_Z20dk__NEXT_EXP__createjjjj");
void dk__NEXT_EXP__create(u32 self, u32 id, u32, u32) {
    u32 obj, s3, s4, p;
    s32 i;
    if (dk__NEXT_EXP__isCreate(self, id)) {
        dk__NEXT_EXP__setNumber(self, id);
        return;
    }
    ((DkInfoNumber*)self)->value = id;
    s4 = func_0013e678();
    s3 = func_0013a7e8(0);
    obj = self + 48;
    dk__Sprite__create(obj, 4500, s3, s4, 48, 7);
    ((DkSprite*)obj)->parent = 0;
    dk__Obj2D__DoubleSuicideOn(obj);
    if (((DkSprite*)obj)->parent != 0) {
        ((DkSprite*)obj)->parent_seq = 0;
        dk__Obj2D__DoubleSuicideOn(obj);
        if (((DkSprite*)obj)->parent_seq != 0) {
            dk_sprite_set_parent(obj, 0);
        }
    }
    func_00138c40(obj, 0, ((DkInfoBase*)self)->pos_y);
    p = self + 456;
    for (i = 6; i >= 0; i--) {
        YI__SEQUENCE__Init(p, s3, s4);
        YI__SEQUENCE__SetNumber(p, 38);
        p += 344;
    }
    dk__NEXT_EXP__initNumber(self);
    dk__INFO_BASE__create(self, 14, func_0023aa78(self + 72), 4500, 7, 0);
}
}  // namespace n001521c8

// 00152318 (was src/anon/batch_w64.cpp)
namespace n00152318 {
typedef void (*VFn)(void*);
// 0x00137560: definition moved into src/anon/unit_001374c8.cpp

// ---------------------------------------------------------------------------
void dk__INFO_BASE__update(u8*) asm("dk__INFO_BASE__update");
s32 func_00139538(u8*) asm("func_00139538");
void func_00138c40(u8*, s32, u32) asm("func_00138c40");
void YI__SEQUENCE__Control(u8*) asm("YI__SEQUENCE__Control");
// HUD "next level" counter: runs the base update; if hidden it calls the hide handler,
// else it draws each digit of the number.
/*TARGET 00152318*/
void dk__NEXT_EXP__update(u8* p) asm("dk__NEXT_EXP__update");
void dk__NEXT_EXP__update(u8* p) {
    dk__INFO_BASE__update(p);
    if (func_00139538(p + 48)) {
        (*(VFn*)(*(u8**)p + 20))(p);
        return;
    }
    func_00138c40(p + 48, 0, ((DkInfoNumber*)p)->base.pos_y);
    for (s32 i = 0; i < ((DkInfoNumber*)p)->digit_count; i++) YI__SEQUENCE__Control(p + 456 + i * 344);
}
}  // namespace n00152318

// 001523b8 (was gap, never written)
namespace n001523b8 {
void dk__Obj2D__draw(u8*) asm("dk__Obj2D__draw");
void func_00138c50(u8*, s32*, s32*) asm("func_00138c50");
void func_00138cd0(u8*, s32*, s32*) asm("func_00138cd0");
void YI__SEQUENCE__Draw(u8*) asm("YI__SEQUENCE__Draw");
// Draws an info number: draws the base sprite, then each digit sprite at the window
// position plus its digit offset.
void func_001523b8(u8* p) asm("func_001523b8");
void func_001523b8(u8* p) {
    s32 i = 0;
    u8* w = p + 48;
    dk__Obj2D__draw(p);
    s32 x, y, dx, dy;
    dx = 0; dy = 0; x = 0; y = 0;
    func_00138c50(w, &x, &y);
    func_00138cd0(w, &dx, &dy);
    x += dx; y += dy;
    for (; i < ((DkInfoNumber*)p)->digit_count; i++) {
        u8* e = p + 456 + i * 344;
        ((YiSequence*)e)->x = x + ((DkInfoNumber*)p)->digit_x[i];
        ((YiSequence*)e)->y = y;
        YI__SEQUENCE__Draw(e);
    }
}
}  // namespace

// 00152498 (was src/anon/tiny_auto80_queue.cpp)
namespace n00152498 {
void dk__NEXT_EXP__initNumber(...) asm("dk__NEXT_EXP__initNumber");
u32 func_00138c10(...) asm("func_00138c10");
// Next EXP display: sets the shown number when it changed.
/*TARGET 00152498*/
void dk__NEXT_EXP__setNumber(Obj00152498* a0, u32 a1) asm("_Z23dk__NEXT_EXP__setNumberP11Obj00152498j");
void dk__NEXT_EXP__setNumber(Obj00152498* a0, u32 a1) {
    if (a0->field_b4c != a1) {
        func_00138c10((u8*)a0 + 48, (a0->field_b4c = a1, 48));
        dk__NEXT_EXP__initNumber((u32)a0);
    }
}
}  // namespace n00152498

// 001524e8 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n001524e8 {
u32 dk_obj2d_is_registered(u32, u32, u32, u32) asm("_Z22dk_obj2d_is_registeredjjjj");
// Returns whether the next EXP display is on screen.
/*TARGET 001524e8*/
u32 dk__NEXT_EXP__isCreate(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22dk__NEXT_EXP__isCreatejjjj");
u32 dk__NEXT_EXP__isCreate(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r4 = (u32)((s32)r4 + (48));
    u32 (*fp_call4_00139d78)(u32, u32, u32, u32) = dk_obj2d_is_registered;
    r2 = fp_call4_00139d78(r4, r5, r6, r7);
    return r2;
}
}  // namespace n001524e8

// 00152508 (was src/anon/batch_w59.cpp)
namespace n00152508 {
// 0x0010cce0: definition moved into src/anon/unit_0010b978.cpp

// --- 0013e2d8
u32 func_0013a7e8(u32) asm("func_0013a7e8");
// --- 00152508
u32 func_0013d7e0(void) asm("func_0013d7e0");
void func_00138d60(u8*, u32, u32, u32, u32, u32, u32) asm("func_00138d60");
void func_0023aa78(u8*) asm("func_0023aa78");
// Level up info: builds the message sprite (text 9000) at the given place with font size 14.
/*TARGET 00152508*/
void levelup_info_create_message(u8* p, u32 a, u32 b, u32 c, u32 d) asm("levelup_info_create_message");
void levelup_info_create_message(u8* p, u32 a, u32 b, u32 c, u32 d) {
    u32 r = func_0013a7e8(1);
    func_00138d60(p, 9000, r, func_0013d7e0(), a, c, 14);
    ((DkSpriteExLayout*)p)->sprite.pos_y = d;
    ((DkSpriteExLayout*)p)->font_size = 14;
    func_0023aa78(p + 24);
}
}  // namespace n00152508

// 00152598 (was src/anon/batch_w2.cpp)
namespace n00152598 {
struct Pair32 { u32 a, b; };
/*TARGET 00152598*/
u32 pair_get(u32 a0, s32 i, s32 second, Pair32* tbl) asm("pair_get");
u32 pair_get(u32 a0, s32 i, s32 second, Pair32* tbl) {  // pair_get
    if (!second) return tbl[i].a;
    return tbl[i].b;
}
}  // namespace n00152598

// 001525b8 (was src/anon/batch_w91.cpp)
namespace n001525b8 {
// --- 001525b8
extern char D_0034a678[] asm("D_0034a678");
extern char D_0034a698[] asm("D_0034a698");
u32 pair_get(u8*, u32, u32, char*) asm("pair_get");
void levelup_info_create_message(u8*, u32, u32, u32, u32) asm("levelup_info_create_message");
// Creates a level up info entry, picking the sprite pair table by mode and storing its
// arguments.
/*TARGET 001525b8*/
void levelup_info_create_q0_entry(u8* p, s32 mode, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f) asm("levelup_info_create_q0_entry");
void levelup_info_create_q0_entry(u8* p, s32 mode, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f) {
    u32 r = 0;
    switch (mode) {
    case 0: r = pair_get(p, e, c, D_0034a678); break;
    case 1: r = pair_get(p, e, c, D_0034a698); break;
    }
    ((DkSpriteExLayout*)p)->has_summon_pic = e;
    ((DkSpriteExLayout*)p)->summon_pic = d;
    ((DkSpriteExLayout*)p)->sub_msg = c;
    ((DkSpriteExLayout*)p)->main_msg = a;
    levelup_info_create_message(p, r, a, b, f);
}
}  // namespace n001525b8

// 00152688 (was src/anon/batch_w60.cpp)
namespace n00152688 {
extern char dk_levelup_summon_fmt[] asm("dk_levelup_summon_fmt");
void* YS__MESSAGE__Sprintf(void*, const char*, u32) asm("YS__MESSAGE__Sprintf");
void YS__MESSAGEDRAW__MESSAGEDRAW(void*, s32, void*, u32, s32) asm("YS__MESSAGEDRAW__MESSAGEDRAW");
void YS__MESSAGEDRAW__draw(void*, void*, void*, void*) asm("YS__MESSAGEDRAW__draw");
// Level up summon: draws the summon name message into the sprite.
/*TARGET 00152688*/
void dk__LEVEL_UP_SUMMON__draw(u8* a, void* b, void* c, void* d) asm("dk__LEVEL_UP_SUMMON__draw");
void dk__LEVEL_UP_SUMMON__draw(u8* a, void* b, void* c, void* d) {
    char name[16];
    u8 obj[96];
    void* r = YS__MESSAGE__Sprintf(name, dk_levelup_summon_fmt, ((DkSpriteExLayout*)a)->summon_pic);
    YS__MESSAGEDRAW__MESSAGEDRAW(obj, 1, r, ((DkSpriteExLayout*)a)->font_size, 0);
    YS__MESSAGEDRAW__draw(obj, b, c, d);
}
}  // namespace n00152688

// 00152718 (was src/anon/auto80_199_queue.cpp)
namespace n00152718 {
// Level-up info: draws the sub message line of a sprite layout at the given offset (17
// pixels below the sprite position), if it has one.
/*TARGET 00152718*/
void levelup_info_draw_sub_message(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z29levelup_info_draw_sub_messagejjjj");
void levelup_info_draw_sub_message(u32 spriteExLayout, u32 a1, u32 a2, u32 a3) {
    u8 buf[96];
    u32 s1 = spriteExLayout + 24;
    u32 s2 = a1;
    u32 s3 = a2;
    u32 s4 = a3;

    u32 n = ((DkSpriteExLayout*)spriteExLayout)->sub_msg;
    if (n == 0) {
        return;
    }

    volatile u32* vp = (u32*)spriteExLayout;
    u32 a1v = vp[107];
    u32 a3v = vp[106];
    YS__MESSAGEDRAW__MESSAGEDRAW(buf, a1v, n, a3v, 0);

    u32 s0 = s2 + func_0023aa18(s1);
    u32 v = func_0023aa38(s1);
    YS__MESSAGEDRAW__draw(buf, s0, s3 + v + 17, s4);
}
}  // namespace n00152718

// 001527b8 (was src/anon/auto80_199_queue.cpp)
namespace n001527b8 {
// Level up info: draws its main message text.
/*TARGET 001527b8*/
void levelup_info_draw_main_message(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z30levelup_info_draw_main_messagejjjj");
void levelup_info_draw_main_message(u32 spriteExLayout, u32 a1, u32 a2, u32 a3) {
    u8 buf[96];
    u32 s2 = a3;
    u32 s0 = a1;
    u32 s1 = a2;

    YS__MESSAGEDRAW__MESSAGEDRAW(buf, 1, ((DkSpriteExLayout*)spriteExLayout)->main_msg, ((DkSpriteExLayout*)spriteExLayout)->font_size, 1);
    YS__MESSAGEDRAW__draw(buf, s0, s1, s2);
}
}  // namespace n001527b8

// 00152820 (was src/anon/batch_w87.cpp)
namespace n00152820 {
// 0x0013bb58: definition moved into src/anon/unit_0013a8b8.cpp

// ---- 0x152820: screen rect of a sprite ----
void func_0023a9c0(void*, s32*, s32*) asm("func_0023a9c0");
u32 func_0023a918(void*) asm("func_0023a918");
s32 func_0023aa98(void*) asm("func_0023aa98");
// Works out the screen position of a level up info entry: left, top, right, bottom and
// color flags.
/*TARGET 00152820*/
void dk__LEVEL_UP__calcPos(u8* p, s32* x, s32* y, s32* r, s32* b, u32* fl) asm("dk__LEVEL_UP__calcPos");
void dk__LEVEL_UP__calcPos(u8* p, s32* x, s32* y, s32* r, s32* b, u32* fl) {
    s32 ox = 0;
    s32 oy = 0;
    u8* o = p + 24;
    func_0023a9c0(o, &ox, &oy);
    *fl = ((DkSpriteExLayout*)p)->flags;
    u32 v = func_0023a918(o);
    *fl = (*fl & 0xffffff) | (v & 0xff000000);
    *x = ((DkSpriteExLayout*)p)->sprite.pos_x + ox;
    *y = ((DkSpriteExLayout*)p)->sprite.pos_y + oy;
    *r = *x + func_0023aa98(o);
    *b = *y;
}
}  // namespace n00152820

// 00152910 (was src/anon/auto80_199_queue.cpp)
namespace n00152910 {
void levelup_info_draw_sub_message(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z29levelup_info_draw_sub_messagejjjj");
void levelup_info_draw_main_message(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z30levelup_info_draw_main_messagejjjj");
// Draws a level-up info entry: computes positions, draws the main message, the summon
// picture and the sub message.
/*TARGET 00152910*/
void levelup_info_draw_entry(u32 a0) asm("_Z23levelup_info_draw_entryj");
void levelup_info_draw_entry(u32 a0) {
    u32 s0 = a0;
    u32 v0;
    u32 v1;
    u32 v2;
    u32 v3;
    u32 v4;

    func_001390c0(s0);

    dk__LEVEL_UP__calcPos(s0, (u32)&v0, (u32)&v1, (u32)&v2, (u32)&v3, (u32)&v4);

    levelup_info_draw_main_message(s0, v0, v1, v4);
    dk__LEVEL_UP_SUMMON__draw(s0, v2, v3, v4);
    levelup_info_draw_sub_message(s0, v0, v1, v4);
}
}  // namespace n00152910

// 00152990 (was src/anon/batch_wcx.cpp)
namespace n00152990 {
// 0x0014ad58: definition moved into src/harata/libdk/fade.cpp
extern u8 D_0034a6b8[] asm("D_0034a6b8");
u32 pair_get(u8*, u32, u32, u8*) asm("pair_get");
void levelup_info_create_message(u8*, u32, u32, u32, u32) asm("levelup_info_create_message");
// Level up info: stores its values and creates the message of an entry.
/*TARGET 00152990*/
void levelup_info_create_q1_entry(u8* p, u32 a1, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g) asm("levelup_info_create_q1_entry");
void levelup_info_create_q1_entry(u8* p, u32 a1, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g)
{
    u32 r = pair_get(p, f, d, D_0034a6b8);
    ((DkSpriteExLayout*)p)->has_summon_pic = f;
    ((DkSpriteExLayout*)p)->summon_pic = e;
    ((DkSpriteExLayout*)p)->sub_msg = d;
    ((DkSpriteExLayout*)p)->main_msg = b;
    levelup_info_create_message(p, r, b, c, g);
}
}  // namespace n00152990

// 00152a30 (was src/anon/auto80_199_queue.cpp)
namespace n00152a30 {
void levelup_info_draw_sub_message(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z29levelup_info_draw_sub_messagejjjj");
void levelup_info_draw_main_message(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z30levelup_info_draw_main_messagejjjj");
// Draws the level-up info entry for a summon option: computes positions, draws the main
// message, the summon picture when one is set and then the sub message.
/*TARGET 00152a30*/
void levelup_info_draw_entry_opt_summon(u32 a0) asm("_Z34levelup_info_draw_entry_opt_summonj");
void levelup_info_draw_entry_opt_summon(u32 spriteExLayoutArg) {
    u32 spriteExLayout = spriteExLayoutArg;
    u32 v0;
    u32 v1;
    u32 v2;
    u32 v3;
    u32 v4;

    func_001390c0(spriteExLayout);
    dk__LEVEL_UP__calcPos(spriteExLayout, (u32)&v0, (u32)&v1, (u32)&v2, (u32)&v3, (u32)&v4);

    levelup_info_draw_main_message(spriteExLayout, v0, v1, v4);
    if (((DkSpriteExLayout*)spriteExLayout)->has_summon_pic != 0) {
        dk__LEVEL_UP_SUMMON__draw(spriteExLayout, v2, v3, v4);
    }
    levelup_info_draw_sub_message(spriteExLayout, v0, v1, v4);
}
}  // namespace n00152a30

// 00152ab8 (was src/anon/batch_w203.cpp)
namespace n00152ab8 {
void levelup_info_create_message(void*, u32, u32, u32, u32) asm("levelup_info_create_message");
struct W203C { u8 p[0x1b4]; u32 a, b, c, d; };
/*TARGET 00152ab8*/
void levelup_info_create_fixed_entry(W203C* a, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("levelup_info_create_fixed_entry");
void levelup_info_create_fixed_entry(W203C* a, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
  a->c = a5; a->b = a4; a->a = a2; a->d = a6;
  levelup_info_create_message(a, 108, a2, a3, a7);
}
}  // namespace n00152ab8

// 00152ae8 (was src/anon/auto80_199_queue.cpp)
namespace n00152ae8 {
void levelup_info_draw_main_message(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z30levelup_info_draw_main_messagejjjj");
// Draws a level up info entry without the sub lines: main message and the summon level
// line.
/*TARGET 00152ae8*/
void levelup_info_draw_entry_no_sub(u32 a0) asm("_Z30levelup_info_draw_entry_no_subj");
void levelup_info_draw_entry_no_sub(u32 a0) {
    u32 s0 = a0;
    u32 v0;
    u32 v1;
    u32 v2;
    u32 v3;
    u32 v4;

    func_001390c0(s0);
    dk__LEVEL_UP__calcPos(s0, (u32)&v0, (u32)&v1, (u32)&v2, (u32)&v3, (u32)&v4);

    levelup_info_draw_main_message(s0, v0, v1, v4);
    dk__LEVEL_UP_SUMMON__draw(s0, v2, v3, v4);
}
}  // namespace n00152ae8

// 00152b50 (was src/anon/batch_w2433.c)
namespace n00152b50 {
// 0x001cbe30: definition moved into src/anon/unit_001ca8e0.cpp

/* 00152b50: three sub-inits; fields keep the store order, the c rmw goes through a non-volatile cast */
s32 func_001391c8(void*, s32, s32) asm("func_001391c8");
typedef struct W2433_S { u32 a; volatile u32 b; volatile u32 c; volatile u32 d; volatile u32 e; } W2433_S;
typedef struct W2433_B {
    u8 pad[24]; W2433_S s1; u8 pad2[9644 - 24 - 20]; W2433_S s2; u8 pad3[12064 - 9644 - 20]; W2433_S s3;
} W2433_B;
// Level up info create: clears its three text slots (setting bit 0 of each slot's flag word) and
// builds its 2D object at priority 9000.
/*TARGET 00152b50*/
void dk__LEVELUP_INFO__create(W2433_B* p) asm("dk__LEVELUP_INFO__create");
void dk__LEVELUP_INFO__create(W2433_B* p) {
    { W2433_S* s1 = &p->s1; p->s1.a = 0; s1->b = 0; p->s1.c = 0; *(u32*)&s1->c |= 1; s1->d = 0; p->s1.e = 0; }
    { W2433_S* s2 = &p->s2; p->s2.a = 0; s2->b = 0; p->s2.c = 0; *(u32*)&s2->c |= 1; s2->d = 0; p->s2.e = 0; }
    { W2433_S* s3 = &p->s3; p->s3.a = 0; s3->b = 0; p->s3.c = 0; *(u32*)&s3->c |= 1; s3->d = 0; p->s3.e = 0; }
    func_001391c8(p, 9000, 0);
}
}  // namespace n00152b50

// 00152bd8 (was src/anon/batch_w2423.cpp)
namespace n00152bd8 {
// 00152bd8 (w2423): three ring-buffer queues. Queue reference plus the ready test written through self, expect on the loop-exit test.
struct W1631Entry {
    u8 pad0[0x1c4];
    s32 hasExt;     // 0x1c4
    s32 b;          // 0x1c8
    s32 a;          // 0x1cc
    s32 c;          // 0x1d0
    s32 d;          // 0x1d4
    u8 info[64];    // 0x1d8
    u8 ext[64];     // 0x218
};
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 levelup_info_create_q0_entry(W1631Entry*, s32, s32, void*, void*, s32, s32, s32) asm("levelup_info_create_q0_entry");
s32 levelup_info_create_q1_entry(W1631Entry*, s32, s32, void*, void*, s32, s32, s32) asm("levelup_info_create_q1_entry");
s32 levelup_info_create_fixed_entry(W1631Entry*, s32, s32, void*, void*, s32, s32, s32) asm("levelup_info_create_fixed_entry");
typedef s32 (*W1631EntryFn)(W1631Entry*, s32, s32, void*, void*, s32, s32, s32);
template <int N> struct W1631Ring {
    s32 w;
    s32 r;
    W1631Entry e[N];
    bool isEmpty() { return r == w; }
    W1631Entry* front() { return &e[r]; }
    W1631Entry* pop() {
        s32 idx = r;
        r = (idx + 1) % N;
        return &e[idx];
    }
};
template <int N> struct W1631Queue {
    W1631Entry* cur;
    s32 acc;
    u32 flags;
    W1631Ring<N> ring;
    template <W1631EntryFn fn> __attribute__((always_inline)) void process() {
        s32 i;
        cur = ring.front();
        for (i = 0; i < 4; i++) {
            W1631Entry* e = ring.pop();
            acc += fn(e, e->a, e->b, e->info, e->hasExt ? e->ext : 0, e->c, e->d, acc);
            s32 em = ring.isEmpty();
            if ((em)) break;
        }
        flags &= ~1;
    }
    __attribute__((always_inline)) void check() {
        if (cur && !dk_obj2d_is_registered(cur)) {
            cur = 0;
            acc = 0;
            flags |= 1;
        }
    }
};
struct W1631Disp {
    u8 pad0[0x18];
    W1631Queue<16> q0;  // 0x18
    W1631Queue<4> q1;   // 0x25ac
    W1631Queue<4> q2;   // 0x2f20
};
// Level-up info update: for each of the three queues (16, 4 and 4 entries) that is ready
// and not empty, creates the next queued level-up message, then updates the queue.
/*TARGET 00152bd8*/
void dk__LEVELUP_INFO__update(W1631Disp* self) asm("dk__LEVELUP_INFO__update");
void dk__LEVELUP_INFO__update(W1631Disp* self) {
    {
        W1631Queue<16>& q = self->q0;
        if (!self->q0.ring.isEmpty() && (s32)(self->q0.flags & 1) == 1) q.process<levelup_info_create_q0_entry>();
        q.check();
    }
    {
        W1631Queue<4>& q = self->q1;
        if (!self->q1.ring.isEmpty() && (s32)(self->q1.flags & 1) == 1) q.process<levelup_info_create_q1_entry>();
        q.check();
    }
    {
        W1631Queue<4>& q = self->q2;
        if (!self->q2.ring.isEmpty() && (s32)(self->q2.flags & 1) == 1) q.process<levelup_info_create_fixed_entry>();
        q.check();
    }
}
}  // namespace n00152bd8

// 00152f40 (was src/anon/batch_w3873_nsa.cpp)
namespace n00152f40 {
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_levelup_info_vtable[] asm("dk_levelup_info_vtable");
extern u8 levelup_info_vtable[] asm("levelup_info_vtable");
extern u8 levelup_info_opt_summon_vtable[] asm("levelup_info_opt_summon_vtable");
extern u8 levelup_info_no_sub_vtable[] asm("levelup_info_no_sub_vtable");
void func_0031a838(void*) asm("func_0031a838");
void func_00239700(void*) asm("func_00239700");
void func_0031cc28(void*) asm("func_0031cc28");
void dk__LEVELUP_INFO__create(void*) asm("dk__LEVELUP_INFO__create");
struct HeapA1577 { virtual void* Alloc(u32, u32); };
struct SysA1577 { u8 pad[20]; HeapA1577* heap; };
extern SysA1577* dk_obj2d_heap asm("dk_obj2d_heap");
struct M1_1577 { u8 d[12]; M1_1577() { func_0031a838(this); } };
struct M2_1577 { u8 d[384]; M2_1577() { func_00239700(this); } };
struct M3_1577 { u32 d; M3_1577() { func_0031cc28(this); } };
struct EA0_1577 { u32 vt; EA0_1577() { vt = (u32)dk_obj2d_vtable; } };
struct EA1577 : EA0_1577 { u32 f4, f8; M1_1577 m12; };
struct EBv1577 : EA1577 { EBv1577() { vt = (u32)dk_sprite_vtable; } };
struct EB1577 : EBv1577 {
    M2_1577 m24;
    u32 f408;
    u8 pad[188];
    EB1577() { f408 = 0; }
};
template <int K> struct EC1577 : EB1577 { EC1577(); };
template <> inline EC1577<0>::EC1577() { vt = (u32)levelup_info_vtable; }
template <> inline EC1577<1>::EC1577() { vt = (u32)levelup_info_opt_summon_vtable; }
template <> inline EC1577<2>::EC1577() { vt = (u32)levelup_info_no_sub_vtable; }
struct P1577 { u32 a, b; void clr() { a = 0; b = 0; } };
static inline void clrP(P1577& r) { r.b = 0; r.a = 0; }
template <int K, int N> struct In1577 {
    P1577 p;
    EC1577<K> e[N];
    In1577() { p.clr(); }
};
template <int K, int N> struct Grp1577 {
    M3_1577 s;
    In1577<K, N> in;
    u8 pad[8];
};
// The header derives from the same obj2d base as the sprites. The base constructor stores
// dk_obj2d_vtable first, and the compiler removes that store because the next one overwrites it.
struct ObjB1577 : EA0_1577 { u32 f4, f8, f12; ObjB1577() { f12 = 0; vt = (u32)dk_levelup_info_vtable; } };
struct Obj152f40 : ObjB1577 {
    u8 pad[16];
    Grp1577<0, 16> g0;
    Grp1577<1, 4> g1;
    Grp1577<2, 4> g2;
};
extern Obj152f40* dk_levelup_info_instance asm("dk_levelup_info_instance");
void dk__LEVELUP_INFO__init(void) asm("_Z22dk__LEVELUP_INFO__initv");
void dk__LEVELUP_INFO__init(void) {
    dk_levelup_info_instance = new (dk_obj2d_heap->heap->Alloc(14484, 0)) Obj152f40;
    dk__LEVELUP_INFO__create(dk_levelup_info_instance);
}
}  // namespace n00152f40

// 00153100 (was src/anon/batch_w21.cpp)
namespace n00153100 {
extern void** dk_levelup_info_instance asm("dk_levelup_info_instance");
/*TARGET 00153100*/
// 0x0014ad20: definition moved into src/harata/libdk/fade.cpp

// Release the object held in dk_levelup_info_instance (virtual slot 4) and clear the pointer.
void dk__LEVELUP_INFO__exit(void) asm("dk__LEVELUP_INFO__exit");
// 0x0014ad20: definition moved into src/harata/libdk/fade.cpp

// Release the object held in dk_levelup_info_instance (virtual slot 4) and clear the pointer.
void dk__LEVELUP_INFO__exit(void) {
    void** o = dk_levelup_info_instance;
    if (o) {
        (*(void (**)(void*))((u8*)*o + 16))(o);
        dk_levelup_info_instance = 0;
    }
}
}  // namespace n00153100

// 00153140 (was src/anon/tiny.cpp)
namespace n00153140 {
// memset
void func_00139858(s32) asm("_Z13func_00139858i");
/*TARGET 00153140*/
// 0x0013e8a8: definition moved into src/anon/unit_0013dfb8.cpp
void dk__LEVELUP_INFO__on(BD_VALUE* bd) asm("_Z20dk__LEVELUP_INFO__onP8BD_VALUE");
// 0x0013e8a8: definition moved into src/anon/unit_0013dfb8.cpp
void dk__LEVELUP_INFO__on(BD_VALUE* bd) { func_00139858(14); }
}  // namespace n00153140

// .rodata 0x36b244-0x36b250: gas pad + a format string that the code reads as extern D_
extern "C" const u32 D_0036b244 = 0;
extern const char R_0036b248[8] asm("dk_levelup_summon_fmt") __attribute__((aligned(4))) = "%2d";

