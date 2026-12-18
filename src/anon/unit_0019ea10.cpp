/*
 * System overview: the screen blur effect (YS::BLUR), auto commands of the reaction command
 *   searcher (YS::RC_SEARCHER) and map effect start-up (YS::UNIT::Activate).
 * What it does in the game: starts a screen blur with a type, centre and rotation that fades in and
 *   stops when done; checks whether an automatic command (such as a reaction or an automatic limit)
 *   is allowed by its flag or item; starts the map effects chosen by a bit mask and applies the
 *   area's hidden groups.
 * Main functions: YS::BLUR::Init, exec, stop, blur_start; YS::RC_SEARCHER::CheckAutoCommand,
 *   set_limit_auto_command; YS::UNIT::Activate, ys_area_apply_hide_groups.
 * Connections: dk::Blur (unit_00149fa8.cpp), YS::FADE, YS::COMMAND_SLOT and YS::LIMIT_TABLE.
 */
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../yasui/libys/obj.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../yasui/libys/lockon.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "unit_0019ba60_obj.h"

// ---- 0019ea10 from src/anon/batch_w83.cpp
namespace n0019ea10 {
s32 func_001a3570(s32) asm("func_001a3570");
u32* func_00177860(void) asm("func_00177860");
s32 YS__COMMAND_SLOT__GetStatus(void*, void*, s32) asm("YS__COMMAND_SLOT__GetStatus");
static inline bool lt4(void* c, void* a) { return YS__COMMAND_SLOT__GetStatus(c, a, 0) < 4; }
// Auto command record: field_2 selects how field_0 / field_4 are checked.
struct AutoCmd { u16 field_0; u8 field_2; u8 field_3; u16 field_4; };
// Checks whether an auto command (such as a reaction) is allowed: its required flag or
// item is present, then compares priority.
bool YS__RC_SEARCHER__CheckAutoCommand(void* a, u8* b, void* c) asm("YS__RC_SEARCHER__CheckAutoCommand");
bool YS__RC_SEARCHER__CheckAutoCommand(void* a, u8* b, void* c) {
    u32* bits = func_00177860();
    switch (b[2]) {
    case 19: {
        u32 id = ((AutoCmd*)b)->field_4;
        if (!(bits[id >> 5] & (1 << (id & 31)))) return 0;
        break;
    }
    case 20:
        if (!func_001a3570(*(u16*)b)) return 0;
        break;
    }
    return lt4(c, a);
}
}  // namespace n0019ea10

// ---- 0019ead0 from src/anon/batch_w52.cpp
namespace n0019ead0 {
void func_00190128(void*) asm("func_00190128");
void* YS__LIMIT_TABLE__GetAutoCommand(u32, u16) asm("YS__LIMIT_TABLE__GetAutoCommand");
void func_00190878(void*, u32, u32) asm("func_00190878");
void YS__RC_SEARCHER__set(u8*, void*, void*, u32, u32) asm("YS__RC_SEARCHER__set");
// Sets the reaction command searcher to the automatic limit command of the target, if
// there is one.
u32 YS__RC_SEARCHER__set_limit_auto_command(u8* p, u32 b) asm("YS__RC_SEARCHER__set_limit_auto_command");
u32 YS__RC_SEARCHER__set_limit_auto_command(u8* p, u32 b) {
    u8 buf[32];
    void* o = YS__LIMIT_TABLE__GetAutoCommand(b, YS_RCS(p)->owner->field_26);
    if (o) {
        func_00190128(buf);
        func_00190878(buf, b, 0);
        YS__RC_SEARCHER__set(p, o, buf, 0, 0);
        return 1;
    }
    return 0;
}
}  // namespace n0019ead0

// ---- 0019eb60 from src/anon/batch_w46.cpp
namespace n0019eb60 {
void Activate46(char*) asm("_ZN2YS4UNIT8ActivateEPc");
extern u64 ys_area_hide_groups asm("ys_area_hide_groups");
void func_0015ee90(s32) asm("func_0015ee90");
// Starts every map effect whose bit is set.
void Activate46(char*) {
    for (s32 i = 0; i < 64; i++) {
        if ((u8)((ys_area_hide_groups >> i) & 1)) func_0015ee90(i);
    }
}
}  // namespace n0019eb60

// ---- 0019ebc0 from src/anon/batch_w47.cpp
namespace n0019ebc0 {
extern u64 ys_area_hide_groups asm("ys_area_hide_groups");
void func_0015ee10(s32) asm("func_0015ee10");
void ys_area_apply_hide_groups(void) asm("ys_area_apply_hide_groups");
void ys_area_apply_hide_groups(void) {
    for (s32 i = 0; i < 64; i++) if ((u8)((ys_area_hide_groups >> i) & 1)) func_0015ee10(i);
}
}  // namespace n0019ebc0

// ---- 0019ec20 from src/anon/batch_w28.cpp
namespace n0019ec20 {
void func_0019ec88(void*) asm("func_0019ec88");
void YS__BLUR__stop(void*) asm("YS__BLUR__stop");
void func_0019ec68(void) asm("func_0019ec68");
void func_00102c18(u32, u32, void (*)(void)) asm("func_00102c18");
extern u8 ys_blur_work[] asm("ys_blur_work");
// Sets up and stops the screen blur, then starts its task.
void YS__BLUR__Init(void) asm("YS__BLUR__Init");
void YS__BLUR__Init(void) {
    func_0019ec88(ys_blur_work);
    YS__BLUR__stop(ys_blur_work);
    func_00102c18(1, 0xa410, func_0019ec68);
}
}  // namespace n0019ec20

// ---- 0019ec68 gap function (unwritten; runs 0x19eda0 on the object at 0x350448)
namespace n0019ec68 {
extern u8 ys_blur_work[] asm("ys_blur_work");
void YS__BLUR__exec(u8*) asm("_Z14YS__BLUR__execj");
void func_0019ec68() asm("func_0019ec68");
void func_0019ec68() { YS__BLUR__exec(ys_blur_work); }
}  // namespace n0019ec68

// ---- 0019ec88 from src/anon/tiny_auto80_solver.cpp
namespace n0019ec88 {
void func_0019ec88(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_0019ec88jjjjjjjj");
// Fills a small settings block with its defaults.
void func_0019ec88(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_0019ec88jjjjjjjj");
void func_0019ec88(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    Init_0019ec88* p = (Init_0019ec88*)a0;
    u32 one = 1;
    u32 sev = 112;
    p->a = 0;
    p->b = 0;
    p->c = sev;
    p->d = one;
    p->e = one;
    p->f = 0;
    p->g = one;
}
}  // namespace n0019ec88

// ---- 0019ecb0 from src/anon/batch_w56.cpp
namespace n0019ecb0 {
void dk__Blur__setBlurType(s32) asm("dk__Blur__setBlurType");
void func_0014a768(u8) asm("func_0014a768");
void func_0014a788(u16, u16) asm("func_0014a788");
void dk__Blur__setBlurRot(f32, u32) asm("dk__Blur__setBlurRot");
void dk__Blur__setEnable(s32) asm("dk__Blur__setEnable");
void YS__FADE__start(u8*, f32, f32, f32) asm("YS__FADE__start");
struct BlurState { u32 started : 1; u32 rest : 31; void* on; u8 b8; u8 p9[3]; u16 x; u16 p0e; u16 y; u16 p12; f32 f20; u32 i24; u8 tail[4]; };
// Starts a blur effect: sets its type, centre, rotation and fades it in over `t`.
void blur_start(BlurState* self, f32 t) asm("_ZN2YS4BLUR5startEf");
void blur_start(BlurState* self, f32 t)
{
    self->started = 1;
    dk__Blur__setBlurType(self->on != 0);
    func_0014a768(self->b8);
    func_0014a788(self->x + 256, self->y + 208);
    dk__Blur__setBlurRot(self->f20, self->i24);
    dk__Blur__setEnable(1);
    YS__FADE__start((u8*)self + 28, 0.0f, 1.0f, t);
}
}  // namespace n0019ecb0

// ---- 0019ed48 from src/anon/tiny_auto80_fptr4.cpp
namespace n0019ed48 {
u32 dk__Blur__setEnable(u32, u32, u32, u32) asm("_Z19dk__Blur__setEnablejjjj");
// Stops a blur effect: clears its active flag and resets its state.
u32 YS__BLUR__stop(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z14YS__BLUR__stopjjjj");
u32 YS__BLUR__stop(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r13, r14, r15;
    r13 = (u32)((s32)0u + (-2));
    r15 = r4;
    r14 = *(u32*)((u32)r4 + (s32)(0));
    r14 = (u32)(r14 & r13);
    r4 = 0u;
    *(u32*)((u32)r15 + (s32)(0)) = r14;
    return dk__Blur__setEnable(r4, r5, r6, r7);
}
}  // namespace n0019ed48

// ---- 0019ed78 from src/anon/tiny_auto80_queue.cpp
namespace n0019ed78 {
void YS__FADE__start(u32, f32, f32, f32) asm("_Z15YS__FADE__startjfff");
void func_0019ed78(u32 blur, f32 duration) asm("_Z13func_0019ed78jf");
void func_0019ed78(u32 blur, f32 duration) {
    f32 durationArg = duration;
    YS__FADE__start((u32)((s32)blur + (28)), *(f32*)((u32)blur + (s32)(28)), 0.0f, durationArg);
}
}  // namespace n0019ed78

// ---- 0019eda0 from src/anon/auto80_199_queue.cpp
namespace n0019eda0 {
// YS::BLUR as YS__BLUR__exec reads it.
struct Blur {
    u32 flags;             // 0x00 bit 0 = started
    u32 field_4;           // 0x04
    s32 field_8;           // 0x08 scaled by the fade value, low byte goes to func_0014a768
    u8 pad_0xc[0x10];
    f32 fade;              // 0x1c YS::FADE, its first word is the current value
};
typedef char check_Blur_fade[((u32)&((Blur*)0)->fade == 0x1c) ? 1 : -1];
// Per-frame update of the screen blur: runs its fade and stops it when done.
void YS__BLUR__exec(u32 blurArg) asm("_Z14YS__BLUR__execj");
void YS__BLUR__exec(u32 blurArg) {
    u32 *blur = (u32 *)blurArg;
    u32 t7;
    f32 f1;
    f32 f0;
    s32 i0;

    t7 = blur[0];
    t7 = t7 & 1;
    if (t7 == 0) {
        return;
    }
    YS__FADE__exec((void *)((u8 *)blur + 28));                             
    f1 = ((Blur *)blur)->fade;
    if (f1 == 0.0f) {
        YS__BLUR__stop((u32)blur);
        return;
    }
    i0 = ((Blur *)blur)->field_8;
    f0 = (f32)i0;
    f0 = f0 * f1;
    i0 = (s32)f0;
    func_0014a768((u32)i0 & 0xff);
}
}  // namespace n0019eda0

// ---- 0019ee28 from src/anon/batch_w3702.cpp
namespace n0019ee28 {
union Cell00350448 { s32 i; f32 f; };
extern Cell00350448 ys_blur_work[9] asm("ys_blur_work");
extern f32 D_00350464 asm("D_00350464");
// Clears the blur effect settings at startup.
void YS__BLUR__static_init_destruct(u32, u32, u32, u32) asm("_Z30YS__BLUR__static_init_destructjjjj");
void YS__BLUR__static_init_destruct(u32 a, u32 b, u32, u32) {
    if (b == 0xffff && a == 1) {
        // union cells: the +0x20 float store and the +0 int store can alias, which keeps their order in sched2
        Cell00350448* p = ys_blur_work;
        f32 z = 0.0f;
        p[0].i = 0;
        D_00350464 = z;
        p[8].f = z;
    }
}
}  // namespace n0019ee28

// ---- 0019ee60 from src/anon/tiny_wrappers_more.cpp
namespace n0019ee60 {
u32 YS__BLUR__static_init_destruct(u32, u32, u32, u32) asm("_Z30YS__BLUR__static_init_destructjjjj");
u32 YS__BLUR__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21YS__BLUR__static_initjjjj");
u32 YS__BLUR__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__BLUR__static_init_destruct(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace n0019ee60

