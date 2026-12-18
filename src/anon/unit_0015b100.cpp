/*
 * System overview: the EXP number display (dk::Exp) and billboard and radar creation.
 * What it does in the game: when enemies give experience, an EXP number appears at a 3D position
 *   with animated digits; the billboard code shows the guide with the area name ("???" when unknown),
 *   the place name from the map data and the "can't do that" reason; the radar is created with its 16
 *   rectangles.
 * Main functions: dk::Exp::init, create, update, print, draw, getSeqNumber;
 *   dk::BILLBOARD::DrawGuide, exit, billboard_draw_place_from_map, billboard_show_disable_reason;
 *   Radar_create.
 * Globals: dk_exp_vtable, dk_sprite_vtable.
 * Connections: the billboards in unit_0015a810.cpp and the radar in unit_0015bab8.cpp.
 * Struct layouts: src/anon/unit_0015b100_structs.hpp.
 */
// Linked unit (extracted from the matched per-function sources).
#include "../common/types.h"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "./unit_0015b100_structs.hpp"

// ---- 0x0015b100 (src/anon/batch_wcx.cpp)
namespace n0015b100 {
extern void* D_0034aaa8 asm("D_0034aaa8");
extern void* dk_billboard_place asm("dk_billboard_place");
extern void* dk_billboard_disable_reason asm("dk_billboard_disable_reason");
extern void* D_0034aaa0 asm("D_0034aaa0");
typedef void (*VFn)(void*);
#define VDEL(o) if (o) { ((*(VFn**)o)[4])(o); o = 0; }
void dk__BILLBOARD__exit(void*) asm("_Z19dk__BILLBOARD__exitPv");
// Billboard shutdown: deletes the four billboard objects.
void dk__BILLBOARD__exit(void*) asm("dk__BILLBOARD__exit");
void dk__BILLBOARD__exit(void*)
{
    VDEL(D_0034aaa8);
    VDEL(dk_billboard_place);
    VDEL(dk_billboard_disable_reason);
    VDEL(D_0034aaa0);
}
}  // namespace n0015b100

// ---- 0x0015b1b0 (src/anon/batch_w2372.cpp)
namespace n0015b1b0 {
extern char D_004f3608[] asm("D_004f3608");
extern void* D_0034aaa0 asm("D_0034aaa0");
s32 ys_area_is_known_or_flagged(void*, void*) asm("ys_area_is_known_or_flagged");
char* func_0019f880(void*, void*) asm("func_0019f880");
char* YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
s32 func_00192c40(char*, char*) asm("func_00192c40");
void dk__BILLBOARD_BASE__create(void*, char*, s32, f32) asm("dk__BILLBOARD_BASE__create");
// Shows the guide billboard with the area name (or "???" when unknown), optionally with
// an extra line.
void dk__BILLBOARD__DrawGuide(void* a, void* b, u8 c) asm("dk__BILLBOARD__DrawGuide");
void dk__BILLBOARD__DrawGuide(void* a, void* b, u8 c) {
    s32 n;
    if (ys_area_is_known_or_flagged(b, a)) {
        n = func_00192c40(func_0019f880(a, b), D_004f3608);
    } else {
        n = func_00192c40(YS__MESSAGE__Get(0x82b8), D_004f3608);
    }
    if (c) {
        n += func_00192c40(YS__MESSAGE__Get(0x8add), D_004f3608 + n);
    }
    D_004f3608[n] = 0;
    dk__BILLBOARD_BASE__create(D_0034aaa0, D_004f3608, 16, 0.0f);
}
}  // namespace n0015b1b0

// ---- 0x0015b268 (src/anon/batch_w40.cpp)
namespace n0015b268 {
struct S15b { u8 pad[436]; f32 f; };
union U15b { S15b* p; f32 f; };
extern s32 dk_billboard_disable_reason_count asm("dk_billboard_disable_reason_count");
extern U15b dk_billboard_disable_reason asm("dk_billboard_disable_reason");
void dk__BILLBOARD__DrawDisableReason(S15b*, u32) asm("dk__BILLBOARD__DrawDisableReason");
void dk_billboard_disable_reason_set(S15b*, u32) asm("dk_billboard_disable_reason_set");
// Billboard: shows why an action is disabled, creating the message the first time.
void billboard_show_disable_reason(u32 a, f32 f) asm("billboard_show_disable_reason");
void billboard_show_disable_reason(u32 a, f32 f) {
    if (dk_billboard_disable_reason_count == 0) {
        dk__BILLBOARD__DrawDisableReason(dk_billboard_disable_reason.p, a);
        dk_billboard_disable_reason_count++;
    } else {
        dk_billboard_disable_reason.p->f = f;
        dk_billboard_disable_reason_set(dk_billboard_disable_reason.p, a);
    }
}
}  // namespace n0015b268

// ---- 0x0015b2d0 (src/anon/batch_w57.cpp)
namespace n0015b2d0 {
extern u32  dk_billboard_mapfile asm("dk_billboard_mapfile");
extern u32 D_0034aaa8 asm("D_0034aaa8");
extern u32 dk_billboard_place asm("dk_billboard_place");
u32 mapfile_get_bar24_data(u32) asm("mapfile_get_bar24_data");
u32 mapfile_get_bar25_data(u32) asm("mapfile_get_bar25_data");
u32 func_0019f880(s32, s32) asm("func_0019f880");
void dk__BILLBOARD_BASE__create(u32, u32, u32, f32) asm("dk__BILLBOARD_BASE__create");
void dk__BILLBOARD__DrawPlace(u32, u32, u32) asm("dk__BILLBOARD__DrawPlace");
// Billboard: draws the place name from the map data, or a default billboard.
void billboard_draw_place_from_map(void) asm("billboard_draw_place_from_map");
void billboard_draw_place_from_map(void) {
    u32 a = mapfile_get_bar24_data(dk_billboard_mapfile);
    u32 b = mapfile_get_bar25_data(dk_billboard_mapfile);
    if (!a || !b) {
        dk__BILLBOARD_BASE__create(D_0034aaa8, func_0019f880(-1, -1), 20, 120.0f);
    } else {
        dk__BILLBOARD__DrawPlace(dk_billboard_place, a, b);
    }
}
}  // namespace n0015b2d0

// ---- 0x0015b368 (src/anon/batch_w96.cpp)
namespace n0015b368 {
u32 func_0013a7e8(u32) asm("func_0013a7e8");
void dk__Sprite__create(u32, u32, u32, u32, u32, u32) asm("dk__Sprite__create");
void YI__SEQUENCE__Init(u32, u32, u32) asm("YI__SEQUENCE__Init");
void YI__SEQUENCE__SetNumber(u32, u32) asm("YI__SEQUENCE__SetNumber");
s32 dk__Exp__getSeqNumber(void*, u32, s32*) asm("dk__Exp__getSeqNumber");
s32 func_0023aa98(u32) asm("func_0023aa98");
extern u8 D_0034ab50[] asm("D_0034ab50");
// Creates the EXP number display: sprite, sequence and digits.
void dk__Exp__create(u32 self, u32 a1, u32 a2, u32 a3) asm("dk__Exp__create");
void dk__Exp__create(u32 self, u32 a1, u32 a2, u32 a3) {
    s32 ids[8];
    s32 sum = 0;
    s32 i = 0;
    s32 half, v;
    u32 s5 = func_0013a7e8(0);
    dk__Sprite__create(self, 3800, s5, a2, a1, 15);
    ((DkExpLayout*)self)->digit_count = dk__Exp__getSeqNumber(D_0034ab50, a3, ids);
    for (; i < ((DkExpLayout*)self)->digit_count; i++) {
        u32 p = (u32)&((DkExpLayout*)self)->digits[i];
        YI__SEQUENCE__Init(p, s5, a2);
        YI__SEQUENCE__SetNumber(p, ids[i]);
        sum += func_0023aa98(p);
    }
    v = func_0023aa98((u32)&((DkExpLayout*)self)->sprite.seq);
    i = 0;
    sum += v;
    half = sum / 2;
    sum = 0;
    ((DkExpLayout*)self)->sprite.offset_x = half - v;
    for (; i < ((DkExpLayout*)self)->digit_count; i++) {
        ((DkExpLayout*)self)->digit_x[i] = sum - half;
        sum += func_0023aa98((u32)&((DkExpLayout*)self)->digits[i]);
    }
}
}  // namespace n0015b368

// ---- 0x0015b4c0 (src/anon/batch_w16.cpp)
namespace n0015b4c0 {
typedef void (*VFn1)(void*, void*);
void* func_001050c8(void*) asm("func_001050c8");
void area_allocator_free(void* p) asm("area_allocator_free");
void area_allocator_free(void* p) {
    void* o = func_001050c8(p);
    ((*(VFn1**)o)[1])(o, p);
}
}  // namespace n0015b4c0

// ---- 0x0015b4f8 (src/anon/batch_w63.cpp)
namespace n0015b4f8 {
void sprintf(char*, const char*, ...) asm("sprintf");
extern char dk_exp_seq_number_fmt[] asm("dk_exp_seq_number_fmt");
// Converts number `v` to its digits and maps each to an animation number from `tbl`;
// returns the digit count.
s32 dk__Exp__getSeqNumber(s32* tbl, s32 v, s32* out) asm("dk__Exp__getSeqNumber");
s32 dk__Exp__getSeqNumber(s32* tbl, s32 v, s32* out) {
    char buf[16];
    sprintf(buf, dk_exp_seq_number_fmt, v);
    s32 n = 0;
    for (s32 i = 0; i < 16; i++) {
        if (!buf[i]) break;
        u32 d = buf[i] - '0';
        *out++ = tbl[d];
        n++;
    }
    return n;
}
}  // namespace n0015b4f8

// ---- 0x0015b578 (src/anon/auto80_199_queue.cpp)
namespace n0015b578 {
void dk__Sprite3D__update(u32 a0) asm("dk__Sprite3D__update");
// Updates the EXP number display: advances each digit sequence, then updates the 3D
// sprite.
void dk__Exp__update(u32 expLayout) asm("dk__Exp__update");
void dk__Exp__update(u32 expLayout) {
    u32 s1 = 0;
    u32 s2 = expLayout;
    u32 digits;
    s32 n;

    n = ((DkExpLayout*)expLayout)->digit_count;
    if (n > 0) {
        digits = (u32)((DkExpLayout*)expLayout)->digits;
        do {
            YI__SEQUENCE__Control(digits);
            s1 += 1;
            n = ((DkExpLayout*)s2)->digit_count;
            if ((s32)s1 < n) {
                digits += 344;
                continue;
            }
            break;
        } while (1);
    }
    dk__Sprite3D__update(s2);
}
}  // namespace n0015b578

// ---- 0x0015b5d8 (src/anon/auto80_199_queue.cpp)
namespace n0015b5d8 {
// Draws the experience (EXP) layout: updates it and draws its sequence.
void func_0015b5d8(u32 expLayout) asm("_ZN2dk3Exp4drawEv");
void func_0015b5d8(u32 expLayout) {
    DkExpLayout* s1 = (DkExpLayout*)expLayout;
    s32 n;
    u32 s3;
    u32 digitX;
    u32 digits;
    u32 v;
    u32 posX;
    u32 posY;

    n = ((DkExpLayout*)expLayout)->exp_value;
    if (n <= 0) {
        return;
    }
    if (n > 0x003d0900) {
        return;
    }

    func_00139170();
    s3 = 0;
    if (s1->digit_count <= 0) {
        return;
    }
    digitX = (u32)s1->digit_x;
    digits = (u32)s1->digits;

    do {
        v = *(u32*)digitX;
        posX = s1->sprite.pos_x;
        posY = s1->sprite.pos_y;
        s3 += 1;
        digitX += 4;
        ((YiSequence*)digits)->x = posX + v;
        ((YiSequence*)digits)->y = posY;
        YI__SEQUENCE__Draw(digits);
        if ((s32)s3 < s1->digit_count) {
            digits += 344;
            continue;
        }
        break;
    } while (1);
}
}  // namespace n0015b5d8

// ---- 0x0015b680 (src/anon/batch_w88.cpp)
namespace n0015b680 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
static inline void QCOPY(void* d, const void* s) {
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
u32 func_001050c8(void) asm("func_001050c8");
u8* func_001063c0(u32, u32) asm("func_001063c0");
void func_00239700(u8*) asm("func_00239700");
u32 func_0013e678(void) asm("func_0013e678");
void dk__Exp__create(u8*, u32, u32, u32) asm("dk__Exp__create");
void dk__Sprite3D__setPos(u8*, V4*) asm("dk__Sprite3D__setPos");
void dk__INFORMATION__openNextExp(u32) asm("dk__INFORMATION__openNextExp");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_exp_vtable[] asm("dk_exp_vtable");
// Shows an experience number at a 3D position: allocates the experience sprite with its
// digits and places it in 3D space.
void dk__Exp__print(V4* pos, u32 a, u32 b) asm("dk__Exp__print");
void dk__Exp__print(V4* pos, u32 a, u32 b) {
    u8* o = func_001063c0(2880, func_001050c8());
    ((DkExpLayout*)o)->sprite.flags = 0;
    *(u32*)o = (u32)dk_sprite_vtable;
    func_00239700((u8*)&((DkExpLayout*)o)->sprite.seq);
    ((DkExpLayout*)o)->exp_value = 0;
    *(u32*)o = (u32)dk_exp_vtable;
    u8* q = (u8*)((DkExpLayout*)o)->digits;
    for (s32 i = 6; i != -1; i--, q += 344) func_00239700(q);
    dk__Exp__create(o, 16, func_0013e678(), a);
    V4 t;
    QCOPY(&t, pos);
    dk__Sprite3D__setPos(o, &t);  // vec_copy_at416_if_diff
    dk__INFORMATION__openNextExp(b);
}
}  // namespace n0015b680

// ---- 0x0015b770 (src/anon/tiny.cpp)
namespace n0015b770 {
void func_0015b770(u32 a0, u32 a1, u32 a2, u32 a3) asm("_ZN2dk3Exp4initEv");
void func_0015b770(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0015b770

// ---- 0x0015b778 (gap, written here)
namespace n0015b778 {
extern "C" void func_0015b778(void) {}
}

// ---- 0x0015b780 (src/anon/batch_w4.cpp)
namespace n0015b780 {
void func_00139858(s32) asm("func_00139858");
void dk__Obj2D__resetPauseGroup(s32) asm("dk__Obj2D__resetPauseGroup");
void dk__Exp__on(void) asm("dk__Exp__on");
void dk__Exp__on(void) {
    func_00139858(15);
    dk__Obj2D__resetPauseGroup(15);
}
}  // namespace n0015b780

// ---- 0x0015b7a0 (src/anon/batch_w5.cpp)
namespace n0015b7a0 {
void dk__Obj2D__hideGroup(u32) asm("dk__Obj2D__hideGroup");
void dk__Obj2D__setPauseGroup(u32) asm("dk__Obj2D__setPauseGroup");
void dk__Exp__off(void) asm("dk__Exp__off");
void dk__Exp__off(void) {
    dk__Obj2D__hideGroup(15);
    dk__Obj2D__setPauseGroup(15);
}
}  // namespace n0015b7a0

// ---- 0x0015b7c0 (src/anon/batch_w11.cpp)
namespace n0015b7c0 {
struct RadarS { u8 pad[2928]; void* data; s32 n; };
void dk__RadarRect__createRect(void*) asm("dk__RadarRect__createRect");
void dk__RadarRect__updateRect(void*) asm("dk__RadarRect__updateRect");
void Radar_create(RadarS*, void*) asm("_ZN2dk5Radar6createEPv");
// Creates the minimap radar with 16 rectangles and draws them once.
void Radar_create(RadarS* self, void* data) asm("_ZN2dk5Radar6createEPv");
void Radar_create(RadarS* self, void* data) {
    self->data = data;
    self->n = 16;
    dk__RadarRect__createRect(self);
    dk__RadarRect__updateRect(self);
}
}  // namespace n0015b7c0
