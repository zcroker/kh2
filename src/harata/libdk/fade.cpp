/*
 * System overview: screen fades.
 * What it does in the game: fade to/from black or white between areas and in events, the 3D
 * fade, and the widescreen (letterbox) masks used in cutscenes.
 * Main class: dk::Fade (seven global Fade rectangles at 0x3493a0, 0x110 bytes each).
 * Key functions: Fade (ctor), fadeIn/fadeOut/fadeSetup, update, createFadeTask/
 * createFieldFadeTask, allFadeEnable/allFadeDisable, getAllFade/get3DFade/
 * getWideMaskBeforeFade, initWide.
 * Globals: the Fade objects and the pause flag, defined at the end of the file.
 * Connections: used by AREA (src/common/area.cpp) on map jumps, by event commands
 * (sasa/event_layout.cpp) and by YS::FADE in the yasui object code.
 */
// dk::Fade (0x14a918-0x14b150): screen fades (7 global Fade rectangles at 0x3493a0, 0x110 bytes each).
// Linked unit from the C2 copy of the ctor (0x14a918) to the static initialiser 0x14aed0 and its
// _GLOBAL__I_/_GLOBAL__D_ stubs; the objects and the pause flag are defined at the end of the file.
#include "../../common/types.h"
#include "fade.hpp"

extern "C" {
extern u8 dk_fade_all[];  // all-screen fade
extern u8 dk_fade_3d[];  // 3D fade
extern u8 dk_fade_wide_bar_top_1[];
extern u8 dk_fade_wide_bar_bottom_1[];
extern u8 dk_fade_wide_bar_top_2[];
extern u8 dk_fade_wide_bar_bottom_2[];
extern u8 dk_fade_wide_mask_before[];  // wide mask before fade
extern u8 dk_fade_all_disabled;    // update paused flag
extern u8 dk_rect_vtable[];  // Fade vtable
extern f32 dk_vsync_frame_time;   // frame step (1.0f)
extern u32 D_0032b91c;

void rect_ctor(void*);  // RectBase C2 ctor
void clear_fields_244_260(void*);
void Fade_setColor(void*, u32, u32, u32, u32) asm("_ZN2dk13RectParamBase8setColorEhhhh");
void Fade_setGsAlpha(void*, u64) asm("_ZN2dk8RectBase10setGsAlphaEy");
void func_0014b1e0(u8*, s32, s32);
void func_0014b208(u8*, s32, s32);
u32 func_00102788(u32, u32, u32, void (*)(void));
void func_00102c18(s32, s32, void (*)(void));
}

// 0x14a918: dk::Fade C2 ctor (same body as the C1)
extern "C" void func_0014a918(void** p) {
    rect_ctor(p);
    *p = dk_rect_vtable;
    clear_fields_244_260(p);
}

// 0x14a950: dk::Fade C1 ctor
extern "C" void dk__Fade__Fade(void** p) {
    rect_ctor(p);
    *p = dk_rect_vtable;
    clear_fields_244_260(p);
}

// 0x14a988: reset the fade state
extern "C" void clear_fields_244_260(void* v) {
    DkFadeData* p = (DkFadeData*)v;
    p->count = 0;
    p->white = 0;
    p->state = 0;
    p->t = 0.0f;
    p->scale = 0.0f;
}

// 0x14a9a0: dk::Fade::fadeSetup
extern "C" void dk__Fade__fadeSetup(char* p, u32 n) {
    if (!n) n = 1;
    float f = (float)(n << 1);
    ((DkFadeData*)p)->t = f;
    ((DkFadeData*)p)->scale = 128.0f / f;
    if (((DkFadeData*)p)->white == 0) {
        Fade_setColor(p, 0, 0, 0, 0);
        Fade_setGsAlpha(p, 68);
    } else {
        Fade_setColor(p, 255, 255, 255, 0);
        Fade_setGsAlpha(p, 72);
    }
}

namespace n0014aa58 {
class Fade {
public:
    void fadeOut(u32 a0, bool a1) asm("_ZN2dk4Fade7fadeOutEjb");
    u8 pad[244];
    bool f_f4;
    u8 pad2[7];
    s32 f_fc;
};
extern "C" void func_0014a9a0_f(Fade*, u32) asm("dk__Fade__fadeSetup");

// 0x14aa58: dk::Fade::fadeOut
void Fade::fadeOut(u32 frames, bool white) {
    f_f4 = white;
    f_fc = 3;
    func_0014a9a0_f(this, frames);
}
}  // namespace n0014aa58

// 0x14aa80: dk::Fade::fadeIn
extern "C" void dk__Fade__fadeIn(char* p, u32 n, u8 c) {
    ((DkFadeData*)p)->state = 1;
    ((DkFadeData*)p)->white = c;
    ((DkFadeData*)p)->count = 1;
    dk__Fade__fadeSetup(p, n);
}

namespace n0014aaa8 {
struct W14aaa8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    u8 pad[15];
    u8 alpha;
    u8 pad2[228];
    s32 count;
    s32 state;
    f32 t;
    f32 scale;
};
void dk__Fade__update(W14aaa8* p) asm("_Z16dk__Fade__updatejjjj");

// 0x14aaa8: dk::Fade::update
void dk__Fade__update(W14aaa8* p) {
    switch (p->state) {
    case 0:
        return;
    case 1:
        if (p->count == 0) p->state = 2;
        p->count--;
        p->alpha = 0x80;
        break;
    case 2:
        p->t -= dk_vsync_frame_time;
        p->alpha = (s32)(p->scale * p->t);
        if (p->t <= 0.0f) {
            p->alpha = 0;
            p->state = 0;
        }
        break;
    case 3:
        p->t -= dk_vsync_frame_time;
        p->alpha = 0x80 - (s32)(p->scale * p->t);
        if (p->t <= 0.0f) {
            p->alpha = 0x80;
            p->state = 4;
        }
        break;
    case 4:
        break;
    }
    p->v2();
}
}  // namespace n0014aaa8

extern "C" void Fade_update(u8*) asm("_Z16dk__Fade__updatejjjj");

// 0x14aba8-0x14ac08: the fade objects
extern "C" u32 getAllFade(void) asm("_ZN2dk10getAllFadeEv");
extern "C" u32 getAllFade(void) { return (u32)dk_fade_all; }
extern "C" u32 get_data_359840(void) { return (u32)dk_fade_wide_bar_top_2; }
extern "C" u32 get_data_359950(void) { return (u32)dk_fade_wide_bar_bottom_2; }
extern "C" u32 get3DFade(void) asm("_ZN2dk9get3DFadeEv");
extern "C" u32 get3DFade(void) { return (u32)dk_fade_3d; }
extern "C" u32 get_data_3595a0(void) { return (u32)dk_fade_wide_bar_top_1; }
extern "C" u32 get_data_3596b0(void) { return (u32)dk_fade_wide_bar_bottom_1; }
extern "C" u32 getWideMaskBeforeFade(void) asm("_ZN2dk21getWideMaskBeforeFadeEv");
extern "C" u32 getWideMaskBeforeFade(void) { return (u32)dk_fade_wide_mask_before; }

// 0x14ac18: task: update the all-screen fade unless paused
extern "C" void fade_update_all_screen(void) {
    if (dk_fade_all_disabled == 0) {
        Fade_update(dk_fade_all);
        return;
    }
}

// 0x14ac48 .. 0x14acb0: tasks that update the other fades
extern "C" void fade_update_3d(void) { Fade_update(dk_fade_3d); }
extern "C" void func_0014ac68(void) {
    Fade_update(dk_fade_wide_bar_top_1);
    Fade_update(dk_fade_wide_bar_bottom_1);
}
extern "C" void fade_update_wide_masks(void) { Fade_update(dk_fade_wide_mask_before); }
extern "C" void func_0014acb0(void) {
    Fade_update(dk_fade_wide_bar_top_2);
    Fade_update(dk_fade_wide_bar_bottom_2);
}

// 0x14acd8 / 0x14ace8: pause / resume the all-screen fade
extern "C" void dk__allFadeDisable(void) { dk_fade_all_disabled = 1; }
extern "C" void dk__allFadeEnable(void) { dk_fade_all_disabled = 0; }

// 0x14acf8
extern "C" void fade_reset_all_screen(void) {
    dk__allFadeEnable();
    clear_fields_244_260(dk_fade_all);
}

// 0x14ad20: reset and start the all-screen fade task
extern "C" void dk__createFadeTask(void) {
    fade_reset_all_screen();
    func_00102788(D_0032b91c, 0, 0x50910, fade_update_all_screen);
}

// 0x14ad58: place the four letterbox bars
extern "C" void dk__initWide(void) {
    func_0014b1e0(dk_fade_wide_bar_top_1, 0, 0);
    func_0014b208(dk_fade_wide_bar_top_1, 512, 35);
    func_0014b1e0(dk_fade_wide_bar_bottom_1, 0, 381);
    func_0014b208(dk_fade_wide_bar_bottom_1, 512, 35);
    func_0014b1e0(dk_fade_wide_bar_top_2, 0, 0);
    func_0014b208(dk_fade_wide_bar_top_2, 512, 35);
    func_0014b1e0(dk_fade_wide_bar_bottom_2, 0, 381);
    func_0014b208(dk_fade_wide_bar_bottom_2, 512, 35);
}

// 0x14ae10: reset the fades and start their tasks
extern "C" void dk__createFieldFadeTask(void) {
    clear_fields_244_260(dk_fade_wide_bar_top_1);
    clear_fields_244_260(dk_fade_wide_bar_bottom_1);
    clear_fields_244_260(dk_fade_wide_bar_top_2);
    clear_fields_244_260(dk_fade_wide_bar_bottom_2);
    clear_fields_244_260(dk_fade_wide_mask_before);
    clear_fields_244_260(dk_fade_3d);
    dk__initWide();
    func_00102c18(0, 80000, fade_update_3d);
    func_00102c18(0, 80000, func_0014ac68);
    func_00102c18(0, 0x19640, fade_update_wide_masks);
    func_00102c18(0, 0x19a28, func_0014acb0);
}

// The seven fade objects and the pause flag (.data 0x3493a0-0x349b11). gcc makes the static
// initialiser 0x14aed0 (C1 ctor 0x14a950 for each) and its I/D stubs; the inline dtor puts back the
// RectBase vtable and calls the out-of-line base dtor 0x31bb08.
namespace fade_objs {
extern u8 dk_rect_base_vtable[] asm("dk_rect_base_vtable");  // RectBase vtable
void RectBase_dtor(void*) asm("set_vtbl_3486a8");
struct FadeObj {
    u8 b[0x110];
    FadeObj() { dk__Fade__Fade((void**)this); }
    ~FadeObj()
    {
        *(u8**)this = dk_rect_base_vtable;
        void (*d)(void*) = RectBase_dtor;  // called, not tail-jumped, as in retail
        d(this);
    }
};
FadeObj s_all asm("dk_fade_all");
FadeObj s_3d asm("dk_fade_3d");
FadeObj s_bar0 asm("dk_fade_wide_bar_top_1");
FadeObj s_bar1 asm("dk_fade_wide_bar_bottom_1");
FadeObj s_bar2 asm("dk_fade_wide_bar_top_2");
FadeObj s_bar3 asm("dk_fade_wide_bar_bottom_2");
FadeObj s_wide asm("dk_fade_wide_mask_before");
u8 s_paused asm("dk_fade_all_disabled");
}  // namespace fade_objs
