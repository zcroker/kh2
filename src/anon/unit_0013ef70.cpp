/*
 * System overview: screen transition effects and the object (field) camera (dk::JumpEffect,
 *   dk::FadeBlackJumpEffect, dk::ObjCamera).
 * What it does in the game: map jumps play a transition (keyhole, normal, fade to black) on the way
 *   out and in through small tasks; the field camera follows its target object with a spring-damper,
 *   works out the eye position from the look point and angles, and keeps default field of view and
 *   roll.
 * Main functions: the fade task, dk__JumpEffect__outByType/inByType, the fade-to-black jump tasks;
 *   dk__ObjCamera__reset/setDefaultFovRoll/initAngle/resetVectors/setTargetFromObj/calcEyeTarget,
 *   vec_spring_damper_step.
 * Globals: field_task_manager, dk_vsync_func_frame_time.
 * Connections: the area map jump (src/common/area.cpp) uses these transitions.
 */
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../harata/libdk/lockon.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../tozawa/dbg_smenu.hpp"
#include "../harata/libdk/objcamera.hpp"
#include "../harata/libdk/fade_obj.h"
#include "unit_0013fca8_structs.hpp"
#include "task_mgr_holder.hpp"  // TaskMgrHolder (func_00102c80)

#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")

// ---- 0013ef70 from src/anon/tiny.cpp
namespace n0013ef70 {
extern u32 dk_jump_effect_out_exist asm("dk_jump_effect_out_exist");
void jump_effect_out_set_exist(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z25jump_effect_out_set_existjjjj");
void jump_effect_out_set_exist(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = (u32)((s32)1);
    *(u8*)&dk_jump_effect_out_exist = (u8)v;
}
}  // namespace n0013ef70

// ---- 0013ef80 from src/anon/tiny.cpp
extern u8 D_00348700_g asm("dk_jump_effect_out_exist");
namespace n0013ef80 {
u32 dk__JumpEffect__outIsExist(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26dk__JumpEffect__outIsExistjjjj");
u32 dk__JumpEffect__outIsExist(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)D_00348700_g;

}
}  // namespace n0013ef80

// ---- 0013ef90 from src/anon/auto80_199_queue.cpp
namespace n0013ef90 {
// Fade task: starts a fade in one of two ways by a flag, then kills itself.
u32 func_0013ef90(u32 a0) asm("_Z13func_0013ef90j");
u32 func_0013ef90(u32 a0) {
    func_0014df88(a0);
    if ((dk_jump_effect_type & 0x40000000) == 0) {
        func_0014e0d8(216);
    } else {
        func_0014e098();
    }
    return TASK__kill(a0);
}
}  // namespace n0013ef90

// ---- 0013efe8 from src/anon/batch_w18.cpp
namespace n0013efe8 {
extern u8 dk_jump_effect_out_exist asm("dk_jump_effect_out_exist");
extern void* field_task_manager asm("field_task_manager");
void func_0013ef90(void) asm("func_0013ef90");
void func_00102788(void*, u32, u32, void*) asm("func_00102788");
void dk__JumpEffect__outInit(void) asm("dk__JumpEffect__outInit");
void dk__JumpEffect__outInit(void) {
    dk_jump_effect_out_exist = 0;
    func_00102788(field_task_manager, 0, 300000, (void*)func_0013ef90);
}
}  // namespace n0013efe8

// ---- 0013f020 from src/anon/tiny.cpp
namespace n0013f020 {
extern u32 dk_jump_effect_out_exist asm("dk_jump_effect_out_exist");
void func_0013f020(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0013f020jjjj");
void func_0013f020(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = (u32)((s32)1);
    *(u8*)&dk_jump_effect_out_exist = (u8)v;
}
}  // namespace n0013f020

// ---- 0013f030 from src/harata/libdk/drawframe.cpp
namespace dk {
extern "C" void drawFrameEnable_clear_raw(void) asm("_Z16zero_global_bytev");
void clearDrawFrameEnable() { drawFrameEnable_clear_raw(); }
}  // namespace dk

// ---- 0013f048 from src/tozawa/dbg_smenu.cpp
namespace Tz {
void DbgSMenu::SignalCall() {}
}  // namespace Tz

// ---- 0013f050 from src/anon/batch_w53.cpp
namespace n0013f050 {
extern s32 dk_jump_effect_type asm("dk_jump_effect_type");
void dk__JumpEffect__out(void) asm("dk__JumpEffect__out");
void dk__KeyHoleJumpEffect__out(void) asm("dk__KeyHoleJumpEffect__out");
void dk__FadeBlackJumpEffect__out(void) asm("dk__FadeBlackJumpEffect__out");
void dk__StopJumpEffect__out(void) asm("dk__StopJumpEffect__out");
// Starts the exit side of a screen transition of type `a`: keyhole, normal, fade to
// black or stop. A negative value is only stored.
void dk__JumpEffect__outByType(s32 a) asm("dk__JumpEffect__outByType");
void dk__JumpEffect__outByType(s32 a) {
    if (a < 0) {
        dk_jump_effect_type = a & 0x7fffffff;
        return;
    }
    dk_jump_effect_type = a;
    a &= 0x3fffffff;
    if (a == 1) goto L1;
    if (a == 0) goto L0;
    if (a == 2) goto L2;
    if (a != 3) return;
    dk__StopJumpEffect__out();
    return;
L2:
    dk__FadeBlackJumpEffect__out();
    return;
L0:
    dk__KeyHoleJumpEffect__out();
    return;
L1:
    dk__JumpEffect__out();
}
}  // namespace n0013f050

// ---- 0013f0d0 from src/anon/batch_w50.cpp
namespace n0013f0d0 {
s32 YS__SIGNAL__Call(s32, s32) asm("YS__SIGNAL__Call");
void func_0013f030(void) asm("func_0013f030");
void func_0013f048(void) asm("func_0013f048");
extern u32 dk_jump_effect_type asm("dk_jump_effect_type");
void dk__JumpEffect__in(void) asm("dk__JumpEffect__in");
void dk__KeyHoleJumpEffect__in(void) asm("dk__KeyHoleJumpEffect__in");
void dk__FadeBlackJumpEffect__in(void) asm("dk__FadeBlackJumpEffect__in");
void dk__StopJumpEffect__in(void) asm("dk__StopJumpEffect__in");
// Starts the map jump transition effect by type (normal, keyhole, fade to black or
// stop), or skips it.
void dk__JumpEffect__inByType(void) asm("dk__JumpEffect__inByType");
void dk__JumpEffect__inByType(void) {
    if (YS__SIGNAL__Call(0, 0)) {
        func_0013f030();
        func_0013f048();
        return;
    }
    switch (dk_jump_effect_type & 0x3fffffff) {
    case 1: dk__JumpEffect__in(); break;
    case 0: dk__KeyHoleJumpEffect__in(); break;
    case 2: dk__FadeBlackJumpEffect__in(); break;
    case 3: dk__StopJumpEffect__in(); break;
    }
}
}  // namespace n0013f0d0

// ---- 0013f160 from src/anon/batch_w19.cpp
namespace n0013f160 {
void func_0013f030(void) asm("func_0013f030");
void func_0013f048(void) asm("func_0013f048");
void* func_0014aba8(void) asm("func_0014aba8");
void dk__Fade__fadeIn(void*, s32, s32) asm("dk__Fade__fadeIn");
// Jump effect: clears its state and fades the screen in.
void jumpeffect_outclear(void) asm("_ZN2dk10JumpEffect8outClearEv");
void jumpeffect_outclear(void) {
    func_0013f030();
    func_0013f048();
    dk__Fade__fadeIn(func_0014aba8(), 1, 0);
}
}  // namespace n0013f160

// ---- 0013f198 from src/anon/tiny_auto80_queue.cpp
namespace n0013f198 {
u32 TASK__kill(...) asm("TASK__kill");
u32 func_0013f020(...) asm("func_0013f020");
u32 func_0014aba8(...) asm("func_0014aba8");
// Fade-to-black jump effect task: waits for the fade out, then kills itself and runs the
// jump.
void dk__FadeBlackJumpEffect__jumpEffectOut_task(u32 a0) asm("_Z43dk__FadeBlackJumpEffect__jumpEffectOut_taskj");
void dk__FadeBlackJumpEffect__jumpEffectOut_task(u32 a0) {
    u32 s0 = a0;
    DkFade* fade = (DkFade*)func_0014aba8();
    u32 state = fade->state;
    state = (u32)(state ^ 4u);
    if (state == 0u) {
        TASK__kill(s0);
        func_0013f020();
        return;
    }
}
}  // namespace n0013f198

// ---- 0013f1e8 from src/anon/tiny_auto80_queue.cpp
namespace n0013f1e8 {
u32 TASK__kill(...) asm("TASK__kill");
u32 func_0013f048(...) asm("func_0013f048");
u32 func_0014aba8(...) asm("func_0014aba8");
// Jump effect task: when the fade is done, kills itself and finishes the jump.
void dk_jump_effect_wait_fade_task(u32 a0) asm("_Z29dk_jump_effect_wait_fade_taskj");
void dk_jump_effect_wait_fade_task(u32 a0) {
    u32 s0 = a0;
    DkFade* fade = (DkFade*)func_0014aba8();
    u32 state = fade->state;
    if (state == 0u) {
        TASK__kill(s0);
        func_0013f048();
        return;
    }
}
}  // namespace n0013f1e8

// ---- 0013f230 from src/anon/auto80_199_queue.cpp
namespace n0013f230 {
// Starts the area jump fade out: sets up the jump, adds the jump effect task and fades
// the screen out.
u32 dk__JumpEffect__out(void) asm("_Z19dk__JumpEffect__outv");
u32 dk__JumpEffect__out(void) {
    dk__JumpEffect__outInit();
    u32 v0 = func_00102c80();
    u32 task_mgr = ((TaskMgrHolder*)v0)->task_mgr;
    u32 a2 = 0x00040000;
    u32 a3 = (u32)&dk__FadeBlackJumpEffect__jumpEffectOut_task;
    func_00102788(task_mgr, 0, a2 | 0x93E0, a3);
    v0 = func_0014aba8();
    return func_0014aa58(v0, 15, 0);
}
}  // namespace n0013f230

// ---- 0013f288 from src/anon/auto80_199_queue.cpp
namespace n0013f288 {
// Starts the area jump fade in: adds the wait task and fades the screen in.
u32 dk__JumpEffect__in(void) asm("_Z18dk__JumpEffect__inv");
u32 dk__JumpEffect__in(void) {
    func_0013f030();
    u32 v0 = func_00102c80();
    u32 task_mgr = ((TaskMgrHolder*)v0)->task_mgr;
    u32 a2 = 0x00040000;
    u32 a3 = (u32)&dk_jump_effect_wait_fade_task;
    func_00102788(task_mgr, 1, a2 | 0x93E0, a3);
    v0 = func_0014aba8();
    return dk__Fade__fadeIn(v0, 15, 0);
}
}  // namespace n0013f288

// ---- 0013f2e0 gap (jump effect out task)
namespace n0013f2e0 {
u8* getAllFade(void) asm("_ZN2dk10getAllFadeEv");
void taskEnd(void*) asm("TASK__kill");
void outFinal(void) asm("_ZN2dk10JumpEffect8outFinalEv");
// Fade black jump effect: when the fade is done, ends the task and finishes the jump.
void func_0013f2e0(void* t) asm("func_0013f2e0");
void func_0013f2e0(void* t) {
    bool done = (s32)((DkFade*)getAllFade())->state == 4;
    if (done) {
        taskEnd(t);
        outFinal();
    }
}
}  // namespace n0013f2e0

// ---- 0013f330 from src/anon/tiny_auto80_queue.cpp
namespace n0013f330 {
u32 TASK__kill(...) asm("TASK__kill");
u32 func_0013f048(...) asm("func_0013f048");
u32 func_0014aba8(...) asm("func_0014aba8");
// Fade-to-black jump task: when the fade is done, kills itself and finishes the jump.
void dk__FadeBlackJumpEffect__jumpEffectIn_task(u32 a0) asm("_Z42dk__FadeBlackJumpEffect__jumpEffectIn_taskj");
void dk__FadeBlackJumpEffect__jumpEffectIn_task(u32 a0) {
    u32 s0 = a0;
    DkFade* fade = (DkFade*)func_0014aba8();
    u32 state = fade->state;
    if (state == 0u) {
        TASK__kill(s0);
        func_0013f048();
        return;
    }
}
}  // namespace n0013f330

// ---- 0013f378 from src/anon/auto80_199_queue.cpp
namespace n0013f378 {
// Starts the fade-to-black area jump: sets up the jump, adds the fade-out task and fades
// the screen out.
u32 dk__FadeBlackJumpEffect__out(void) asm("_Z28dk__FadeBlackJumpEffect__outv");
u32 dk__FadeBlackJumpEffect__out(void) {
    dk__JumpEffect__outInit();
    u32 v0 = func_00102c80();
    u32 task_mgr = ((TaskMgrHolder*)v0)->task_mgr;
    u32 a2 = 0x00040000;
    u32 a3 = (u32)&func_0013f2e0;
    func_00102788(task_mgr, 0, a2 | 0x93E0, a3);
    v0 = func_0014aba8();
    return func_0014aa58(v0, 15, 1);
}
}  // namespace n0013f378

// ---- 0013f3d0 from src/anon/auto80_199_queue.cpp
namespace n0013f3d0 {
// Starts the fade-to-black area jump fade in: adds the wait task and fades the screen
// in.
u32 dk__FadeBlackJumpEffect__in(void) asm("_Z27dk__FadeBlackJumpEffect__inv");
u32 dk__FadeBlackJumpEffect__in(void) {
    func_0013f030();
    u32 v0 = func_00102c80();
    u32 task_mgr = ((TaskMgrHolder*)v0)->task_mgr;
    u32 a2 = 0x00040000;
    u32 a3 = (u32)&dk__FadeBlackJumpEffect__jumpEffectIn_task;
    func_00102788(task_mgr, 1, a2 | 0x93E0, a3);
    v0 = func_0014aba8();
    return dk__Fade__fadeIn(v0, 15, 1);
}
}  // namespace n0013f3d0

// ---- 0013f428 gap
namespace n0013f428 {
void taskEnd(void*) asm("TASK__kill");
void outFinal(void) asm("_ZN2dk10JumpEffect8outFinalEv");
void func_0013f428(void* t) asm("func_0013f428");
void func_0013f428(void* t) {
    outFinal();
    taskEnd(t);
}
}  // namespace n0013f428

// ---- 0013f450 from src/anon/batch_w26.cpp
namespace n0013f450 {
inline void* operator new(unsigned int, void* p) { return p; }
void loadImage(u32) asm("_ZN2dk9loadImageEj");
void TaskYield(...) asm("_ZN2Tz9TaskYieldEz");
void SignalCall(void) asm("_ZN2Tz8DbgSMenu10SignalCallEv");
// Jump effect in task: loads image 216 over two frames, then sends the signal.
void jumpEffectIn_task(void*) asm("_ZN2dk14StopJumpEffect17jumpEffectIn_taskEP4TASK");
void jumpEffectIn_task(void* task) {
    loadImage(216);
    TaskYield(task, 0);
    loadImage(216);
    TaskYield(task, 0);
    SignalCall();
}
}  // namespace n0013f450

// ---- 0013f498 from src/anon/batch_w21.cpp
namespace n0013f498 {
void dk__JumpEffect__outInit(void) asm("dk__JumpEffect__outInit");
u8* func_00102c80(void) asm("func_00102c80");
void func_00102788(u32, u32, u32, void*) asm("func_00102788");
void func_0013f428(void) asm("func_0013f428");
void dk__StopJumpEffect__out(void) asm("dk__StopJumpEffect__out");
void dk__StopJumpEffect__out(void) {
    dk__JumpEffect__outInit();
    func_00102788(((TaskMgrHolder*)func_00102c80())->task_mgr, 0, 300000, (void*)func_0013f428);
}
}  // namespace n0013f498

// ---- 0013f4d8 from src/anon/batch_w13.cpp
namespace n0013f4d8 {
void func_0013f030(void) asm("func_0013f030");
void* func_00102c80(void) asm("func_00102c80");
void TASK_MANAGER__create_thread(u32, s32, u32, void*, s32) asm("TASK_MANAGER__create_thread");
void func_0013f450(void) asm("func_0013f450");
// Starts the stop jump effect thread.
void dk__StopJumpEffect__in(void) asm("dk__StopJumpEffect__in");
void dk__StopJumpEffect__in(void) {
    func_0013f030();
    TaskMgrHolder* v = (TaskMgrHolder*)((u8*)func_00102c80());
    TASK_MANAGER__create_thread(v->task_mgr, 1, 0x493e0, (void*)func_0013f450, 4096);
}
}  // namespace n0013f4d8

// ---- 0013f518 gap (C2 copy of 0x13f538)
namespace n0013f518 {
// Object camera: clears the target, the warp and home requests, the preset and the mode.
void func_0013f518(ObjCamData* a0, u32 a1, u32 a2, u32 a3) asm("func_0013f518");
void func_0013f518(ObjCamData* a0, u32 a1, u32 a2, u32 a3) {
    ObjCamData* c = a0;
    *(volatile u32*)&c->target = 0u;
    c->warp_request = (u8)0u;
    *(volatile u8*)&c->home_request = (u8)0u;
    c->field_3b = (u8)0u;
    *(volatile u32*)&c->preset = 0u;
    *(volatile u32*)&c->mode = 0u;
}
}  // namespace n0013f518

// ---- 0013f538 from src/anon/tiny_auto80.cpp
namespace n0013f538 {
struct W538 { u8 pad0[56]; u8 b38; u8 b39; u8 b3a; u8 b3b; u32 w3c; u32 w40; u32 w44; };
// Clears the camera's state fields.
void dk__ObjCamera__clearState(W538* a0, u32 a1, u32 a2, u32 a3) asm("_Z25dk__ObjCamera__clearStatejjjj");
void dk__ObjCamera__clearState(W538* a0, u32 a1, u32 a2, u32 a3) {
    a0->b38 = 0;
    a0->b39 = 0;
    a0->b3b = 0;
    a0->w3c = 0;
    a0->w40 = 0;
    a0->w44 = 0;
}
}  // namespace n0013f538

// ---- 0013f558 from src/anon/batch_w51.cpp
namespace n0013f558 {
f32 dk__ObjCamera__getTargetYaw(void*) asm("dk__ObjCamera__getTargetYaw");
void dk__ObjCamera__setTargetFromObj(void*) asm("dk__ObjCamera__setTargetFromObj");
void dk__ObjCamera__calcEyeTarget(void*, void*, u32) asm("dk__ObjCamera__calcEyeTarget");
void dk__ObjCamera__setDefaultFovRoll(void*) asm("dk__ObjCamera__setDefaultFovRoll");
void dk__ObjCamera__initAngle(void*) asm("dk__ObjCamera__initAngle");
void dk__ObjCamera__resetVectors(void*) asm("dk__ObjCamera__resetVectors");
// Resets the field camera: clears its state flags, offset vector and default roll, and
// if it has a target, takes the target's yaw and recomputes eye/target, default FOV and
// roll, angles and vectors.
void dk__ObjCamera__reset(u8* p) asm("dk__ObjCamera__reset");
void dk__ObjCamera__reset(u8* p) {
    p[57] = 0;
    p[58] = 1;
    p[56] = 0;
    p[59] = 0;
    asm volatile("sqc2 $vf0, 0(%0)" : : "r"(p + 160) : "memory");
    *(u32*)&((ObjCamData*)p)->default_roll = 0;
    if (((ObjCamData*)p)->target) {
        f32 x = dk__ObjCamera__getTargetYaw(p);
        ((ObjCamData*)p)->target_yaw = x;
        ((ObjCamData*)p)->yaw = x;
        dk__ObjCamera__setTargetFromObj(p);
        dk__ObjCamera__calcEyeTarget(p, p + 128, 0);
        dk__ObjCamera__setDefaultFovRoll(p);
        dk__ObjCamera__initAngle(p);
        dk__ObjCamera__resetVectors(p);
    }
}
}  // namespace n0013f558

// ---- 0013f5f0 from src/anon/tiny_leaf_fpu.cpp
namespace n0013f5f0 {
// Camera: makes the preset field of view and roll the default ones.
void dk__ObjCamera__setDefaultFovRoll(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z32dk__ObjCamera__setDefaultFovRolljjjj");
void dk__ObjCamera__setDefaultFovRoll(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3;
    f32 f0 = 0.0f, f1 = 0.0f;
    f0 = ((ObjCamData*)r4)->preset_fov;
    f1 = ((ObjCamData*)r4)->preset_roll;
    ((ObjCamData*)r4)->default_fov = f0;
    ((ObjCamData*)r4)->default_roll = f1;
}
}  // namespace n0013f5f0

// ---- 0013f608 from src/anon/batch_w22.cpp
namespace n0013f608 {
f32 func_0017ce10(f32) asm("func_0017ce10");
// Object camera: sets its start angles from the current angles, wrapping the yaw.
void dk__ObjCamera__initAngle(f32* p) asm("dk__ObjCamera__initAngle");
void dk__ObjCamera__initAngle(f32* p) {
    f32 a = p[13];
    p[41] = a;
    p[40] = p[12];
    p[41] = func_0017ce10(a);
}
}  // namespace n0013f608

// ---- 0013f648 from src/anon/batch_w60.cpp
namespace n0013f648 {
struct QWord {
    u32 v[4];
    QWord() {}
    QWord(const QWord& o) { QCOPY(this, &o); }
    QWord& operator=(const QWord& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
void dk__ObjCamera__initAngle(void*) asm("dk__ObjCamera__initAngle");
// Object camera reset: resets its angles and copies its current vectors to the start and goal vectors.
void dk__ObjCamera__resetVectors(QWord* p) asm("dk__ObjCamera__resetVectors");
void dk__ObjCamera__resetVectors(QWord* p) {
    dk__ObjCamera__initAngle(p);
    p[1] = p[7] = p[6];
    p[0] = p[9] = p[8];
    p[2] = p[11] = p[10];
}
}  // namespace n0013f648

// ---- 0013f6e8 from src/anon/batch_w99.cpp
namespace n0013f6e8 {
struct V10ce {
    f32 x, y, z, w;
    V10ce& operator=(const V10ce& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
static inline V10ce operator-(const V10ce& a, const V10ce& b)
{
    V10ce r;
    asm(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
struct V13f6 {
    f32 x, y, z, w;
    V13f6() {}
    V13f6(const V13f6& o) { QCOPY(this, &o); }
    V13f6& operator=(const V13f6& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
    V13f6& operator*=(f32 s)
    {
        asm("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
            : : "r"(this), "f"(s) : "$8", "memory");
        return *this;
    }
    V13f6& operator+=(const V13f6& o)
    {
        asm("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
            : : "r"(this), "r"(&o) : "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline V13f6 operator-(const V13f6& a, const V13f6& b)
{
    V13f6 r;
    asm("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
        : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline V13f6 operator*(const V13f6& v, f32 s)
{
    V13f6 r;
    asm(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(&r), "r"(&v), "f"(s) : "$8", "memory");
    return r;
}
static inline f32 Length13f6(const V13f6& v)
{
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\t"
        "vsqrt Q, $vf1x\n\tvwaitq\n\tcfc2 $8, $vi22\n\tmtc1 $8, %0"
        : "=f"(r) : "r"(&v) : "$8", "memory");
    return r;
}
static inline f32 Dot13f6(const V13f6& a, const V13f6& b)
{
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\t"
        "vaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0"
        : "=f"(r) : "r"(&a), "r"(&b) : "$8", "memory");
    return r;
}
static inline f32 Normalize13f6(V13f6& v)
{
    register f32 len asm("$f2");
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\t"
        "vsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\t"
        "vdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
        : "=f"(len) : "r"(&v) : "$8", "memory");
    return len;
}
// Spring-damper step: pulls `pos` toward the rest distance from `anchor` with spring `k`
// and damping `c` over `dt`. Returns the new position.
V13f6 vec_spring_damper_step(V13f6* pos, V13f6* anchor, V13f6* vel, f32 dt, f32 k, f32 c, f32 rest) asm("vec_spring_damper_step");
V13f6 vec_spring_damper_step(V13f6* pos, V13f6* anchor, V13f6* vel, f32 dt, f32 k, f32 c, f32 rest)
{
    V13f6 d;
    V13f6 v;
    d = *pos - *anchor;
    v = (*vel - *anchor) * dt;
    f32 len = Length13f6(d);
    if (len != 0.0f) {
        f32 f = k * (rest - len) + c * (Dot13f6(d, v) / len);
        Normalize13f6(d);
        d *= f * dt;
        *pos += d;
    }
    return *pos;
}
}  // namespace n0013f6e8

// ---- 0013f828 from src/anon/batch_w217.cpp
namespace n0013f828 {
u32* YS__OBJ__get_pos(u32) asm("YS__OBJ__get_pos");
// Object camera: copies the target object's position into the camera target and lowers its Y by
// 170.
void dk__ObjCamera__setTargetFromObj(u32* t) asm("dk__ObjCamera__setTargetFromObj");
void dk__ObjCamera__setTargetFromObj(u32* t) {
    u32* s0 = t + 32;
    u32* v = YS__OBJ__get_pos(t[17]);
    if (s0 != v) asm volatile("lq $8,0(%1)\n\tsq $8,0(%0)" :: "r"(s0), "r"(v) : "$8", "memory");
    ((f32*)t)[33] = ((f32*)t)[33] - 170.0f;
}
}  // namespace n0013f828

// ---- 0013f888 from src/anon/batch_w95.cpp
namespace n0013f888 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct M4 { V4 r[4]; } __attribute__((aligned(16)));
static inline void QCOPY_FN(void* d, const void* s) {
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
static inline void VAssign(V4* d, V4* s) {
    if (d != s) QCOPY_FN(d, s);
}
static inline void ApplyM(V4* d, M4* m, V4* v) {
    asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)" : : "r"(d), "r"(m), "r"(v) : "memory");
}
static inline void ApplyTo(V4* d, M4* m, V4* v) { V4 t; ApplyM(&t, m, v); VAssign(d, &t); }
static inline void VAddTo(V4* d, V4* a, V4* b) {
    V4 t;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&t), "r"(a), "r"(b) : "memory");
    VAssign(d, &t);
}
struct Vq {
    f32 x, y, z, w;
    Vq& operator=(const Vq& s) {
        if (this != &s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&s) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline Vq operator-(const Vq& a, const Vq& b) {
    Vq r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
struct SaveBig { u64 d[0x10fc0 / 8]; } __attribute__((aligned(16)));
static inline Vq operator*(const Vq& a, f32 s) {
    Vq r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(s) : "$8", "memory");
    return r;
}
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
extern f32 D_004573dc asm("D_004573dc");
void fmatrix_set_identity(M4*) asm("fmatrix_set_identity");
void func_0011b720(M4*, f32) asm("func_0011b720");
f32 YS__MATH__TurnRadian(f32, f32, f32) asm("YS__MATH__TurnRadian");
void dk__ObjCamera__resetVectors(u8*) asm("dk__ObjCamera__resetVectors");
// Field camera: works out the eye position from look point `pos`, turning the yaw toward
// the target yaw (or snapping when `mode` is 1), placing the eye at the camera radius
// and a height that rises with distance.
void dk__ObjCamera__calcEyeTarget(u8* p, V4* pos, u8 mode) asm("dk__ObjCamera__calcEyeTarget");
void dk__ObjCamera__calcEyeTarget(u8* p, V4* pos, u8 mode) {
    ObjCamData* c = (ObjCamData*)p;
    f32 d = c->radius - c->min_radius;
    f32 h = c->height_coef * (d * d);
    if (mode == 1) c->yaw = c->target_yaw;
    else {
        f32 dt = dk_vsync_func_frame_time;
        c->yaw = YS__MATH__TurnRadian(c->yaw, c->target_yaw, D_004573dc * dt);
    }
    V4 v;
    v.w = v.y = v.x = 0.0f;
    v.z = c->radius;
    M4 m;
    fmatrix_set_identity(&m);
    func_0011b720(&m, c->yaw);
    ApplyTo(&v, &m, &v);
    VAddTo((V4*)c->eye_target, pos, &v);
    c->eye_target[1] = pos->y - -150.0f - h;
    if (mode == 1) dk__ObjCamera__resetVectors(p);
}
}  // namespace n0013f888

