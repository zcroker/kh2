/*
 * System overview: field start helpers (dk::Field), the attract demo flag (dk::LoopDemo), soft
 *   reset (dk::SoftReset) and the full-screen blur (dk::Blur).
 * What it does in the game: maps area numbers to world ids and starts the world map or the title
 *   screen (waiting for the fade and loading); remembers whether the looping attract demo is playing;
 *   runs the soft-reset task that watches for the reset button combination; and draws a full-screen
 *   blur sprite with alpha, size, rotation and type settings.
 * Main functions: dk::Field::WorldMapStart, TitleStart, execTitle_task, init; dk::LoopDemo::set,
 *   reset, isLoopDemo; the soft-reset task and dk::SoftReset::disable; dk::Blur::init, update,
 *   setBlurAlpha, setBlurXYSize, setBlurRot, setBlurType, setBlurFlag.
 * Globals: field_task_manager, dk_loop_demo_flag, dk_soft_reset_disabled, dk_blur_ft4,
 *   dk_blur_type.
 */
#include "../common/types.h"

// dk Field / LoopDemo / SoftReset / Blur (0x149fa8-0x14a918): the field start helpers (area id lookup,
// world-map and title start), the loop-demo and soft-reset flags, the soft-reset task and the full-screen
// blur sprite. Every symbol is bound by asm label. Globals stay where they are (extern).

typedef void (*Fn0)(u8*);

// ---- Field ----
struct AreaPair { u32 value; u32 key; };
extern AreaPair D_0036b028[] asm("D_0036b028");

// 00149fa8: area number -> world id.
u32 area_pair_lookup(u32 key) asm("area_pair_lookup");
u32 area_pair_lookup(u32 key) {
    AreaPair* p = D_0036b028;
    for (s32 i = 0; i < 15; i++, p++) {
        if (key == p->key) return p->value;
    }
    return 0;
}

struct S10 { u8 a, b, c; u16 d, e, f; };
void YS__SIGNAL__Call(s32, s32) asm("YS__SIGNAL__Call");
u8* func_001058e8(void) asm("func_001058e8");
u8 func_00149fa8_b(s32) asm("area_pair_lookup");
void AREA__MapJump(S10*, u32, s32, s32, s32) asm("AREA__MapJump");

// 00149fe0: dk::Field::WorldMapStart
void dk__Field__WorldMapStart(s32 a, u32 b) asm("dk__Field__WorldMapStart");
void dk__Field__WorldMapStart(s32 a, u32 b) {
    YS__SIGNAL__Call(33, 0);
    S10 s;
    u16 m = 0xffff;
    s.a = m;
    s.b = m;
    s.c = m;
    s.d = m;
    s.e = m;
    s.f = m;
    if (a < 0) a = func_001058e8()[12];
    func_001058e8()[12] = 15; s.a = 15;
    func_001058e8()[13] = 0; s.b = 0;
    u8* g = func_001058e8();
    u8 r = func_00149fa8_b(a);
    g[14] = r;
    s.c = r;
    AREA__MapJump(&s, b | 1, 0, 0, 0);
}

void func_0014df88(void) asm("func_0014df88");
void func_0014e0d8(void) asm("func_0014e0d8");
u8* func_0014aba8(void) asm("func_0014aba8");
void func_0014aa58(u8*, u32, u32) asm("func_0014aa58");
void func_00102448(u8*, u32) asm("func_00102448");
u8* func_00103070(void) asm("func_00103070");

// 0014a0a0: dk::Field::execTitle_task
struct FieldV { u8 pad_0[0xfc]; u32 f_fc; };
struct TitleTaskV { u32 f_0; u8 f_4; };
static inline bool ready_14a0a0() { return ((FieldV*)func_0014aba8())->f_fc == 4; }
// Title task: waits for the fade and loading, then starts the title screen.
void dk__Field__execTitle_task(u8* p) asm("dk__Field__execTitle_task");
void dk__Field__execTitle_task(u8* p) {
    if (((TitleTaskV*)p)->f_4 == 0) {
        func_0014df88();
        func_0014e0d8();
        func_0014aa58(func_0014aba8(), 15, 0);
        while (!ready_14a0a0()) func_00102448(p, 0);
    }
    u8* o = func_00103070();
    (**(Fn0**)o)(o);
}

u8* TASK_MANAGER__create_thread(u32, s32, u32, void*, s32) asm("TASK_MANAGER__create_thread");
extern u32 field_task_manager asm("field_task_manager");

// 0014a138: dk::Field::TitleStart
void TitleStart(bool flag) asm("_ZN2dk5Field10TitleStartEb");
void TitleStart(bool flag) {
    u8* t = TASK_MANAGER__create_thread(field_task_manager, 0, 0x493e0, (void*)dk__Field__execTitle_task, 4096);
    t[4] = flag;
}

void dk__Field2DD__initField(void) asm("dk__Field2DD__initField");
u8* func_00102c18(u32, u32, void*) asm("func_00102c18");
void func_0014a830(u8* p) asm("_ZN2dk4Blur9blur_taskEP4TASK");
void dk__createFieldFadeTask(void) asm("dk__createFieldFadeTask");
void dk__Monochrome__setEffectCommonRead(u32) asm("dk__Monochrome__setEffectCommonRead");
void worldmap__Manager__readPackEnable(void) asm("worldmap__Manager__readPackEnable");

// 0014a188: dk::Field::init
void dk__Field__init(void) asm("dk__Field__init");
void dk__Field__init(void) {
    dk__Field2DD__initField();
    u8* r = func_00102c18(0, 0x124f8, (void*)func_0014a830);
    r[4] = 0;
    dk__createFieldFadeTask();
    dk__Monochrome__setEffectCommonRead(1);
    worldmap__Manager__readPackEnable();
}

// ---- LoopDemo / soft reset flags ----
extern u8 dk_loop_demo_flag asm("dk_loop_demo_flag");
extern u8 softreset_task_stop_flag asm("softreset_task_stop_flag");
extern u8 D_0034926a asm("D_0034926a");
extern u8 dk_soft_reset_disabled asm("dk_soft_reset_disabled");
extern u8 D_0034926b_a[] asm("dk_soft_reset_disabled");  // [1] is the byte at 0x34926c

// 0014a1d0: dk::LoopDemo::set (never written before)
void LoopDemo_set(void) asm("_ZN2dk8LoopDemo3setEv");
void LoopDemo_set(void) { dk_loop_demo_flag = 1; }

// 0014a1e0: dk::LoopDemo::reset
void dk__LoopDemo__reset(void) asm("dk__LoopDemo__reset");
void dk__LoopDemo__reset(void) { dk_loop_demo_flag = 0; }

void func_00138480(u32) asm("func_00138480");

// 0014a1f0: dk::LoopDemo::isLoopDemo
u8 LoopDemo_isLoopDemo(void) asm("_ZN2dk8LoopDemo10isLoopDemoEv");
u8 LoopDemo_isLoopDemo(void) {
    if (dk_loop_demo_flag == 1) func_00138480(0);
    return dk_loop_demo_flag;
}

void softreset_task_request_stop(void) asm("softreset_task_request_stop");
void softreset_task_request_stop(void) { softreset_task_stop_flag = 1; }
void zero_global_byte_b(void) asm("zero_global_byte_b");
void zero_global_byte_b(void) { softreset_task_stop_flag = 0; }
u8 softreset_task_stop_requested(void) asm("softreset_task_stop_requested");
u8 softreset_task_stop_requested(void) { return softreset_task_stop_flag; }

s32 ssl_get_1e2a3c0(void) asm("ssl_get_1e2a3c0");
s32 cd_get_last_error(void) asm("cd_get_last_error");
s32 sceCdDiskReady(s32) asm("sceCdDiskReady");
void pad_ports_send_tag_all(s32) asm("pad_ports_send_tag_all");
void dk__Vsync__update_frame_time(void) asm("dk__Vsync__update_frame_time");

// 0014a268: reset buttons held
bool softreset_should_pause(void) asm("softreset_should_pause");
bool softreset_should_pause(void) { return ssl_get_1e2a3c0() == 1; }

// 0014a290
bool softreset_can_resume(void) asm("softreset_can_resume");
bool softreset_can_resume(void) {
    bool r = 0;
    if (ssl_get_1e2a3c0() != 1) r = cd_get_last_error() == 0;
    return r;
}

// 0014a2c8
bool cd_disk_is_ready(void) asm("cd_disk_is_ready");
bool cd_disk_is_ready(void) { return sceCdDiskReady(1) == 2; }

// 0014a2f0: wait one frame
void softreset_wait_frame(void) asm("softreset_wait_frame");
void softreset_wait_frame(void) {
    pad_ports_send_tag_all(0);
    dk__Vsync__update_frame_time();
}

s32 get_global_359e0c(void) asm("get_global_359e0c");
void Tz__MenuSound__SetPause(s32) asm("Tz__MenuSound__SetPause");
void func_0014c9d8(s32) asm("func_0014c9d8");
void func_0014c9f0(s32) asm("func_0014c9f0");
void movie_sound_pause_request(s32) asm("movie_sound_pause_request");
void func_00242790(void) asm("func_00242790");

// 0014a310: soft-reset task (never written before)
void func_0014a310(void) asm("func_0014a310");
void func_0014a310(void) {
    s32 reset = 0;
    s32 paused = 0;
    s32 loop = 1;
    s32 r = 0;
    do {
        if (softreset_task_stop_requested()) return;
        if (softreset_should_pause()) reset = 1;
        if (softreset_can_resume()) reset = 0;
        if (!paused && reset == 1) {
            r = get_global_359e0c();
            Tz__MenuSound__SetPause(1);
            if (!r) {
                func_0014c9d8(1);
                func_0014c9d8(1);
            }
            movie_sound_pause_request(1);
            paused = 1;
        }
        if (paused == 1) {
            if (!reset) {
                paused = 0;
                D_0034926a = 1;
            }
        }
        if (reset) {
            softreset_wait_frame();
        } else {
            if (D_0034926a) {
                do {
                    if (cd_disk_is_ready()) {
                        D_0034926a = 0;
                        if (!r) func_0014c9f0(1);
                        movie_sound_pause_request(0);
                        func_00242790();
                        break;
                    }
                    softreset_wait_frame();
                } while (D_0034926a);
            }
            loop = 0;
        }
    } while (loop);
}

extern u32 D_0032b91c asm("D_0032b91c");
void func_00102788(u32, u32, u32, void (*)(void)) asm("func_00102788");

// 0014a470: start the soft-reset task
void softreset_task_start(void) asm("softreset_task_start");
void softreset_task_start(void) {
    D_0034926a = 0;
    zero_global_byte_b();
    func_00102788(D_0032b91c, 0, 0x1c908, func_0014a310);
}

// 0014a4b0: dk::SoftReset::disable
void SoftReset_disable(void) asm("_ZN2dk9SoftReset7disableEv");
void SoftReset_disable(void) { dk_soft_reset_disabled = 1; }
void dk__SoftReset__enable(void) asm("dk__SoftReset__enable");
void dk__SoftReset__enable(void) { dk_soft_reset_disabled = 0; }
// 0014a4d0, 0014a4e0: never written before
u8 func_0014a4d0(void) asm("func_0014a4d0");
u8 func_0014a4d0(void) { return dk_soft_reset_disabled; }
u8 func_0014a4e0(void) asm("func_0014a4e0");
u8 func_0014a4e0(void) { return D_0034926b_a[1]; }
void func_0014a4f0(void) asm("func_0014a4f0");
void func_0014a4f0(void) { D_0034926b_a[1] = 0; }

// ---- Blur ----
extern u8 dk_blur_ft4[] asm("dk_blur_ft4");
extern f32 dk_blur_rot_speed asm("dk_blur_rot_speed");
extern s32 dk_blur_rot_frames asm("dk_blur_rot_frames");
extern f32 dk_blur_rot_timer asm("dk_blur_rot_timer");
extern u8 dk_blur_enable asm("dk_blur_enable");
extern u8 dk_blur_type asm("dk_blur_type");
extern u8 D_0034939e asm("D_0034939e");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
void f14a500_setRot(void*, f32) asm("_ZN2dk7Ft4Base6setRotEf");
f32 dk__Ft4Base__getRot(void*) asm("dk__Ft4Base__getRot");
void f14a500_setGsTex0(void*, u64) asm("_ZN2dk7Ft4Base9setGsTex0Ey");
void dk__Ft4Base__setGsTex1(void*, s64) asm("dk__Ft4Base__setGsTex1");
void f14a500_setGsUV(void*, u64, u64, u64, u64) asm("_ZN2dk7Ft4Base7setGsUVEyyyy");
void dk__Ft4__drawPacket(void*) asm("dk__Ft4__drawPacket");
void f14a500_setXY(void*, s16, s16) asm("_ZN2dk13RectParamBase5setXYEss");
void f14a500_loadImage(u32) asm("_ZN2dk9loadImageEj");
void f14a500_storeImage(void) asm("_ZN2dk10storeImageEv");
f32 f14a500_FixRadian(f32) asm("_ZN2YS4MATH9FixRadianEf");

// 0014a500: dk::Blur::update
void dk__Blur__update(void) asm("dk__Blur__update");
void dk__Blur__update(void)
{
    if (!dk_blur_enable) {
        D_0034939e = 1;
        return;
    }
    if (dk_blur_type == 1) {
        if (D_0034939e == 1) {
            f14a500_storeImage();
            D_0034939e = 0;
        }
        f14a500_loadImage(320);
        f14a500_setGsUV(dk_blur_ft4, 0x80008, 0x82008, 0x1a080008, 0x1a082008);
        f14a500_setGsTex0(dk_blur_ft4, 0x2000000264122800ULL);
        dk__Ft4Base__setGsTex1(dk_blur_ft4, 0);
    } else {
        f14a500_setGsUV(dk_blur_ft4, 0x80008, 0x82008, 0x1c080008, 0x1c082008);
        f14a500_setGsTex0(dk_blur_ft4, 0x2000000264120000ULL);
        dk__Ft4Base__setGsTex1(dk_blur_ft4, 96);
    }
    f14a500_setXY(dk_blur_ft4, 256, 208);
    f32 rot;
    if (dk_blur_rot_speed == 0.0f) rot = 0.0f;
    else {
        rot = dk__Ft4Base__getRot(dk_blur_ft4);
        if ((s32)dk_blur_rot_timer < dk_blur_rot_frames) {
            rot += dk_blur_rot_speed * dk_vsync_func_frame_time;
            rot = f14a500_FixRadian(rot);
            dk_blur_rot_timer += dk_vsync_func_frame_time;
        }
    }
    f14a500_setRot(dk_blur_ft4, rot);
    dk__Ft4__drawPacket(dk_blur_ft4);
    if (dk_blur_type == 1) f14a500_storeImage();
}

void func_0014b208(u8*, s32, s32) asm("func_0014b208");
void func_0013edd0(u8*, f32) asm("func_0013edd0");
void func_0014b248(u8*, s32) asm("func_0014b248");
void func_0013ee38(u8*, s32) asm("func_0013ee38");

// 0014a6e0: dk::Blur::init
void dk__Blur__init(void) asm("dk__Blur__init");
void dk__Blur__init(void) {
    dk_blur_rot_frames = 1;
    dk_blur_type = 0;
    dk_blur_rot_speed = 0;
    dk_blur_rot_timer = 0;
    func_0014b208(dk_blur_ft4, 256, 208);
    func_0013edd0(dk_blur_ft4, 0.0f);
    func_0014b248(dk_blur_ft4, 112);
    func_0013ee38(dk_blur_ft4, 340);
    dk_blur_enable = 0;
}

// 0014a768: dk::Blur::setBlurAlpha
void Blur_setBlurAlpha(u8 a) asm("_ZN2dk4Blur12setBlurAlphaEh");
void Blur_setBlurAlpha(u8 a) { func_0014b248(dk_blur_ft4, a); }

// 0014a788: dk::Blur::setBlurXYSize
void Blur_setBlurXYSize(u16 x, u16 y) asm("_ZN2dk4Blur13setBlurXYSizeEtt");
void Blur_setBlurXYSize(u16 x, u16 y) { func_0014b208(dk_blur_ft4, (u16)(x * 2), (u16)(y * 2)); }

// 0014a7b8: dk::Blur::setBlurRot
void dk__Blur__setBlurRot(s32 n, f32 rot) asm("dk__Blur__setBlurRot");
void dk__Blur__setBlurRot(s32 n, f32 rot) {
    if (n == 0) dk_blur_rot_frames = 1;
    else dk_blur_rot_frames = n;
    dk_blur_rot_speed = rot;
    dk_blur_rot_timer = 0;
}

// 0014a7e8: dk::Blur::setBlurType
void dk__Blur__setBlurType(u8 t) asm("dk__Blur__setBlurType");
void dk__Blur__setBlurType(u8 t) { dk_blur_type = t; }

// 0014a7f8: dk::Blur::setBlurFlag
void dk__Blur__setEnable(u8 f) asm("_Z19dk__Blur__setEnablejjjj");
void dk__Blur__setEnable(u8 f) {
    dk_blur_enable = f;
    if (f == 0) dk__Blur__setBlurRot(1, 0.0f);
}

// 0014a830: dk::Blur::blur_task
void func_0014a830(u8* p) {
    if (p[4] == 0) {
        dk__Blur__init();
        p[4] = 1;
    }
    dk__Blur__update();
}

void dk__Ft4__Ft4_2(void*) asm("dk__Ft4__Ft4_2");
extern u32 D_00349270_w asm("dk_blur_ft4");
extern u8 dk_rect_param_base_vtable[] asm("dk_rect_param_base_vtable");

// 0014a868: static init/destroy of the blur sprite (built by the sprite C1 0x13ee88, destroyed by the
// inline base dtor that only sets vptr 0x348698).
void unit_00149fa8__static_init_and_destroy(int a, int b) asm("_Z38unit_00149fa8__static_init_and_destroyii");
void unit_00149fa8__static_init_and_destroy(int a, int b) {
    if (b == 0xffff && a == 1) dk__Ft4__Ft4_2(dk_blur_ft4);
    if (b == 0xffff && a == 0) D_00349270_w = (u32)dk_rect_param_base_vtable;
}

// 0014a8d8: _GLOBAL__I_ stub; 0014a8f8: _GLOBAL__D_ stub (never written before)
void unit_00149fa8__static_init(void) asm("unit_00149fa8__static_init");
void unit_00149fa8__static_init(void) { unit_00149fa8__static_init_and_destroy(1, 0xffff); }
void func_0014a8f8(void) asm("func_0014a8f8");
void func_0014a8f8(void) { unit_00149fa8__static_init_and_destroy(0, 0xffff); }
