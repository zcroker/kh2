/*
 * System overview: the task side of the effect manager (ryj::EFFECT).
 * What it does in the game: create_tasks makes the three effect tasks (update, draw, end) with
 *   their priorities; DrawTask sorts the effects, prepares particle drawing and draws each visible
 *   effect's parts; the end task frees effects marked for deletion or marks those whose end flag is
 *   set; StartTask, StopTask and DestroyTask control the tasks; clear_all_flag_4000000 sets flag
 *   0x4000000 on every effect (probably to end them all).
 * Connections: the update task and sort are in unit_001dd2b8.cpp; the particle ("ppp") programs do
 *   the drawing.
 */
#include "../common/types.h"
#include "../ryj/effect.hpp"
#include "../ryj/effect_data.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "tiny_auto80_solver_structs.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "unit_001dbfd8_obj.h"

// ---- 001dd920 from src/anon/batch_w93.cpp
namespace n001dd920 {
struct W93Dr;
struct W93DrVt { void* a; void* b; void (*draw)(W93Dr*); };
struct W93Dr { W93DrVt* vt; };
struct W93Sp { u8 pad[4]; s32 type; s32 flags; u8 p2[20 - 12]; W93Dr* dr; u8 p3[28 - 24]; u32 tex; u8 p4[40 - 32]; W93Sp* next; };
extern u8 ryj_effect_tex_common_loaded asm("ryj_effect_tex_common_loaded");
extern u8 ryj_effect_task_stopped asm("ryj_effect_task_stopped");
extern W93Sp* ryj_effect_list asm("ryj_effect_list");
void ryj__EFFECT__SortEffect(void) asm("ryj__EFFECT__SortEffect");
void qwbuf_reset_get_base(void) asm("qwbuf_reset_get_base");
void pppPartDrawReady(void) asm("pppPartDrawReady");
s32 func_001dc9d0(W93Sp*) asm("func_001dc9d0");
void func_001dc878(W93Sp*) asm("func_001dc878");
s32 ryj__EFFECT__is_draw(W93Sp*) asm("ryj__EFFECT__is_draw");
void pppInitDraw(void) asm("pppInitDraw");
void ryj__EFFECT__set_ppp_reference(W93Sp*) asm("ryj__EFFECT__set_ppp_reference");
void pppSetUp(u32) asm("pppSetUp");
s32 pppPartDraw(u32) asm("pppPartDraw");
void pppDeleteMng(u32) asm("pppDeleteMng");
void func_001e6af8(void) asm("func_001e6af8");
void zero_global_byte_f(void) asm("zero_global_byte_f");
struct W93NoTail { ~W93NoTail() {} };
// Draws all effects: sorts them, prepares the particle drawing and draws each visible
// effect's particle parts.
void ryj__EFFECT__DrawTask(void) asm("ryj__EFFECT__DrawTask");
void ryj__EFFECT__DrawTask(void)
{
    W93NoTail keep;
    if (ryj_effect_task_stopped) return;
    if (!ryj_effect_tex_common_loaded) return;
    s32 any = 0;
    ryj__EFFECT__SortEffect();
    qwbuf_reset_get_base();
    pppPartDrawReady();
    W93Sp* next;
    for (W93Sp* o = ryj_effect_list; o; o = next) {
        next = o->next;
        if (!func_001dc9d0(o)) continue;
        if ((u8)((o->flags >> 26) & 1)) continue;
        if (o->type == 4) {
            o->dr->vt->draw(o->dr);
            any = 1;
            func_001dc878(o);
        } else {
            if (!o->tex) continue;
            if (!ryj__EFFECT__is_draw(o)) continue;
            if (any) {
                pppInitDraw();
                any = 0;
            }
            ryj__EFFECT__set_ppp_reference(o);
            pppSetUp(o->tex);
            if (pppPartDraw(o->tex)) continue;
            pppDeleteMng(o->tex);                        
            o->tex = 0;
            o->flags |= 0x10000;
        }
    }
    func_001e6af8();
    zero_global_byte_f();                       
}
}  // namespace n001dd920

// ---- 001dda78 from src/anon/batch_wcx.cpp
namespace n001dda78 {
typedef void (*VFn)(RyjEffectObj*);
extern RyjEffectObj* ryj_effect_list asm("ryj_effect_list");
s32 func_001dc9d0(RyjEffectObj*) asm("func_001dc9d0");
s32 state_gate_flags(RyjEffectObj*) asm("state_gate_flags");
// Effect cleanup task: for each effect that is not busy or kept, frees it if marked for
// deletion, or marks it when its end flag is set.
void ryj__EFFECT__DestroyTask(void) asm("ryj__EFFECT__DestroyTask");
void ryj__EFFECT__DestroyTask(void)
{
    RyjEffectObj* n = ryj_effect_list;
    if (!n) return;
    do {
        RyjEffectObj* nx = n->next;
        if (func_001dc9d0(n)) goto next;
        if ((u8)(((s32)n->flags >> 26) & 1)) goto next;
        if (!state_gate_flags(n)) {
            u32 f = n->flags;
            if (f & 0x100000) {
                if (n) (*(VFn*)(n->vt + 4))(n);
            } else if ((u8)(f & 1)) {
                n->flags = f | 0x100000;
            }
        }
    next:
        n = nx;
    } while (n);
}
}  // namespace n001dda78

// ---- 001ddb30 manual (gap: run 0x1dda78 twice)
namespace n001ddb30 {
void ryj__EFFECT__DestroyTask(u8*) asm("ryj__EFFECT__DestroyTask");
void func_001ddb30(u8* o) asm("func_001ddb30");
void func_001ddb30(u8* o) { ryj__EFFECT__DestroyTask(o); ryj__EFFECT__DestroyTask(o); }
}  // namespace n001ddb30

// ---- 001ddb58 from src/anon/tiny.cpp
namespace n001ddb58 {
extern u32 ryj_effect_task_stopped asm("ryj_effect_task_stopped");
void ryj__EFFECT__StopTask(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21ryj__EFFECT__StopTaskjjjj");
void ryj__EFFECT__StopTask(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = (u32)((s32)1);
    *(u8*)&ryj_effect_task_stopped = (u8)v;
}
}  // namespace n001ddb58

// ---- 001ddb68 from src/anon/tiny.cpp
namespace n001ddb68 {
void ryj__EFFECT__StartTask(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22ryj__EFFECT__StartTaskjjjj");
extern u8 D_00352af1_g asm("ryj_effect_task_stopped");
void ryj__EFFECT__StartTask(u32 a0, u32 a1, u32 a2, u32 a3) {
    D_00352af1_g = 0;

}
}  // namespace n001ddb68

// ---- 001ddb78 from src/anon/batch_w64.cpp
namespace n001ddb78 {
u8* func_00102788_p(void*, u32, u32, void*) asm("func_00102788");
extern char D_001dd2b8[] asm("D_001dd2b8");
extern char D_001dd920[] asm("D_001dd920");
extern char D_001dda78[] asm("D_001dda78");
extern char D_001ddb30[] asm("D_001ddb30");
// Creates the three effect tasks (update, draw, end) with their priorities.
u8* ryj__EFFECT__create_tasks(void* a0, u32 a1, u32 a2, u32 a3, u32 a4) asm("ryj__EFFECT__create_tasks");
u8* ryj__EFFECT__create_tasks(void* a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    func_00102788_p(a0, a1, a2, D_001dd2b8);
    func_00102788_p(a0, a1, a3, D_001dd920);
    u8* r = func_00102788_p(a0, a1, a4, D_001dda78);
    *(void**)(r + 48) = D_001ddb30;
    return r;
}
}  // namespace n001ddb78

// ---- 001ddc08 from src/anon/batch_w14.cpp
namespace n001ddc08 {
extern RyjEffectObj* ryj_effect_list asm("ryj_effect_list");
// Sets flag 0x4000000 on every effect (probably to end them all).
void ryj__EFFECT__set_all_flag_4000000(void) asm("ryj__EFFECT__set_all_flag_4000000");
void ryj__EFFECT__set_all_flag_4000000(void) {
    RyjEffectObj* p;
    for (p = ryj_effect_list; p; p = p->next) {
        p->flags |= 0x4000000;
    }
}
}  // namespace n001ddc08

// ---- 001ddc48 from src/anon/batch_w20.cpp
namespace n001ddc48 {
extern RyjEffectObj* ryj_effect_list asm("ryj_effect_list");
void ryj__EFFECT__clear_all_flag_4000000(void) asm("ryj__EFFECT__clear_all_flag_4000000");
void ryj__EFFECT__clear_all_flag_4000000(void) {
    for (RyjEffectObj* n = ryj_effect_list; n; n = n->next)
        n->flags &= ~0x4000000;
}
}  // namespace n001ddc48

// ---- 001ddc88 manual (the effect list; gcc makes the static init and both stubs)
namespace n001ddc88 {
struct EFFLIST {
    void* head;
    void* tail;
    EFFLIST() { tail = 0; head = 0; }
    ~EFFLIST() {}
};
EFFLIST ryj_effect_list asm("ryj_effect_list");
}  // namespace n001ddc88

// ---- 001ddcb0 dropped: gcc makes the _GLOBAL__I_ stub

