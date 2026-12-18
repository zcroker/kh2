/*
 * System overview: 2D layout animation sequences (YI::SEQUENCE).
 * What it does in the game: menus, HUD parts and windows are drawn from animated sequences of
 * sprites; this code steps a sequence through its frames, changes the shown number, and sets
 * scale and X/Y/Z rotation; it also reports play mode, total time, last frame and active position.
 * Main class: YI::SEQUENCE (Init, Calc, UpdateActive, SetNumber/ChangeNumber, SetScale/SetScaleX/
 * SetScaleY/SetScaleZ, SetXRotate/SetYRotate/SetZRotate, GetPlayMode, GetAllFrame).
 * Connections: YI::SPRITE (Control, SetGroup, SetRotate); used by YS windows (unit_001abb28.cpp),
 * the HUD (dk::) and the Tz menus.
 */
// Linked unit 0x00239988-0x0023bc58: YI::SEQUENCE (gap functions written here).
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../ishi/sequence_obj.h"
#include "../tozawa/menu_sound.hpp"
#include "../ishi/sequence.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/menu_obj.hpp"
#include "../tozawa/layout.hpp"
#include "../tozawa/laymsg.hpp"
#include "../tozawa/layfile.hpp"
#include "../tozawa/file_address_layout.hpp"
#include "../tozawa/mcard.hpp"

// 00239988 (was src/anon/batch_w275.cpp)
namespace n00239988 {
// 00228618: moved to src/anon/unit_00228618.cpp (linked unit)
void yi_sprite_attach_data(void*, void*) asm("yi_sprite_attach_data");
void YI__SPRITE__SetNormalMode(void*) asm("YI__SPRITE__SetNormalMode");
void yi_sequence_set_color(void*, f32, f32, f32, f32) asm("yi_sequence_set_color");
void YI__SEQUENCE__SetXRotate(void*, f32) asm("YI__SEQUENCE__SetXRotate");
void YI__SEQUENCE__SetYRotate(void*, f32) asm("YI__SEQUENCE__SetYRotate");
void YI__SEQUENCE__SetZRotate(void*, f32) asm("YI__SEQUENCE__SetZRotate");
void YI__SEQUENCE__SetScale(void*, f32, f32, f32) asm("YI__SEQUENCE__SetScale");
// Header of the sequence file that Init reads.
struct SeqFileHeader {
    u8 pad_0x0[0x20];
    s32 key_total;      // 0x20
    s32 keys_offset;    // 0x24
    s32 range_total;    // 0x28
    s32 ranges_offset;  // 0x2c
};
// Starts a 2D sequence from sequence data `d`: attaches the data, sets normal mode,
// colour, rotation and scale to their defaults. Returns nonzero on success.
/*TARGET 00239988*/
s32 YI__SEQUENCE__Init(u8* p, u8* d) asm("YI__SEQUENCE__Init");
s32 YI__SEQUENCE__Init(u8* p, u8* d) {
    YiSequence* s = (YiSequence*)p;
    SeqFileHeader* h = (SeqFileHeader*)d;
    yi_sprite_attach_data(p, d);
    s->draw_flags &= ~1;
    s->draw_flags &= ~4;
    s->flags.w &= ~8;
    s->keys = (SeqKey*)(d + h->keys_offset);
    s->ranges = (SeqRange*)(d + h->ranges_offset);
    s->key_total = h->key_total;
    s->range_total = h->range_total;
    s->active_rgba = 0x80808080;
    s->flags.w &= ~1;
    s->flags.w &= ~2;
    s->flags.w &= ~4;
    s->number = -1;
    s->active_scale_x = 1.0f;
    s->active_scale_y = 1.0f;
    *(u32*)&s->elapsed = 0;
    s->loop_count = 0;
    s->active_valid = 0;
    s->active_x = 0;
    s->active_y = 0;
    s->calced = 0;
    s->cur_keys = 0;
    s->cur_key_count = 0;
    *(u32*)&s->frame = 0;
    s->end_cb = 0;
    s->field_f0 = 0;
    YI__SPRITE__SetNormalMode(p);
    s->speed = 1.0f;
    s->time = 0.0f;
    yi_sequence_set_color(p, 1.0f, 1.0f, 1.0f, 1.0f);
    YI__SEQUENCE__SetXRotate(p, 0.0f);
    YI__SEQUENCE__SetYRotate(p, 0.0f);
    YI__SEQUENCE__SetZRotate(p, 0.0f);
    YI__SEQUENCE__SetScale(p, 1.0f, 1.0f, 1.0f);
    s->x = 0;
    s->y = 0;
    s->play_mode = 0;
    return 1;
}
}  // namespace n00239988

// 00239af8 (was src/anon/auto80_199_queue.cpp)
namespace n00239af8 {
/*TARGET 00239af8*/
// 0x00236c38: definition moved into src/anon/unit_00236180.cpp

u32 yi_sequence_get_last_frame(void* a0, u32 a1) asm("_Z26yi_sequence_get_last_framePvj");
// 0x00236c38: definition moved into src/anon/unit_00236180.cpp

u32 yi_sequence_get_last_frame(void* a0, u32 a1) {
    u8* s0;
    u8* sequence;
    s32 result;
    s32 t6;
    s32 t7;

    sequence = (u8*)a0;
    result = (s32)YI__SEQUENCE__GetAllFrame(a0, a1);  // find_entry_in_group

    s0 = (u8*)(a1 * 36u);
    s0 = (u8*)((u32)s0 + (u32)((YiSequence*)sequence)->ranges);
    t6 = ((SeqRange*)s0)->field_c;
    result -= 1;
    if (t6 != 0) {
        t7 = (t6 < result) ? 1 : 0;
        if (t7 != 0) {
            result = t6;
        }
    }
    return (u32)result;
}
}  // namespace n00239af8

// 00239b50 (was src/anon/batch_w36.cpp)
namespace n00239b50 {
// 0x002384f8: definition moved into src/anon/unit_002384f8.cpp

/*TARGET 00239b50*/
s32 YI__SEQUENCE__GetAllFrame(u8* p, s32 i) asm("YI__SEQUENCE__GetAllFrame");
s32 YI__SEQUENCE__GetAllFrame(u8* p, s32 i) {  // find_entry_in_group
    SeqRange* r = &((YiSequence*)p)->ranges[i];
    SeqKey* e = &((YiSequence*)p)->keys[r->first];
    s32 n = r->count;
    s32 m = 0;
    for (; n > 0; n--, e++) {
        s32 v = e->end;
        if (m < v) {
            if (e->flags & 0x8000) m = v - 1;
            else m = v;
        }
    }
    return m + 1;
}
}  // namespace n00239b50

// 00239bb8 (was src/anon/tiny_auto80_queue.cpp)
namespace n00239bb8 {
extern u8 dk_vsync_frame_time asm("dk_vsync_frame_time");
s32 YI__SEQUENCE__GetAllFrame(...) asm("YI__SEQUENCE__GetAllFrame");
/*TARGET 00239bb8*/
// 0x00237a68: definition moved into src/anon/unit_00237068.cpp

f32 yi_sequence_get_total_time(u8* a0) asm("_Z26yi_sequence_get_total_timePh");
// 0x00237a68: definition moved into src/anon/unit_00237068.cpp

f32 yi_sequence_get_total_time(u8* a0) {
    YiSequence* sequence = (YiSequence*)a0;
    s32 allFrame = YI__SEQUENCE__GetAllFrame((u32)a0);  // find_entry_in_group
    f32 result = (f32)allFrame;
    f32 f1 = *(f32*)((u8*)&dk_vsync_frame_time);
    f32 f2 = sequence->speed;
    result = result * f1;
    result = result * f2;
    return result;
}
}  // namespace n00239bb8

// 00239bf8 (was src/anon/tiny_auto80_queue.cpp)
namespace n00239bf8 {
u32 YI__SEQUENCE__ChangeNumber(...) asm("YI__SEQUENCE__ChangeNumber");
// Sets the number shown by a sequence, rebuilding its digits only when the value
// changes.
/*TARGET 00239bf8*/
void YI__SEQUENCE__SetNumber(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z23YI__SEQUENCE__SetNumberjjjjjjjj");
void YI__SEQUENCE__SetNumber(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15, r16;
    r15 = ((u32*)(u32)r4)[69];
    r16 = r4;
    if (r15 != r5) {
        ((void(*)())YI__SEQUENCE__ChangeNumber)();
        r15 = (u32)((s32)0u + (1));
        ((u32*)(u32)r16)[65] = 0u;
        ((u32*)(u32)r16)[63] = r15;
    }
}
}  // namespace n00239bf8

// 00239c38 (was src/anon/tiny_jal_wrappers_flex.cpp)
namespace n00239c38 {
u32 func_00239c38(u32, u32, u32, u32) asm("_Z13func_00239c38jjjj");
u32 YI__SEQUENCE__ChangeNumber(u32, u32, u32, u32) asm("_Z26YI__SEQUENCE__ChangeNumberjjjj");
/*TARGET 00239c38*/
// 0x001e51f0: definition moved into src/anon/unit_001e0cb8.cpp

u32 func_00239c38(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00239c38jjjj");
// 0x001e51f0: definition moved into src/anon/unit_001e0cb8.cpp

u32 func_00239c38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r2 = YI__SEQUENCE__ChangeNumber(r4, r5, r6, r7);
    r15 = (u32)((s32)0u + (1));
    *(u32*)((u32)r16 + (s32)(260)) = 0u;
    *(u32*)((u32)r16 + (s32)(252)) = r15;
    return r2;
}
}  // namespace n00239c38

// 00239c68 (was src/anon/batch_w62.cpp)
namespace n00239c68 {
// 0x002278e0: definition moved into src/anon/unit_00224780.cpp

s32 yi_sequence_get_last_frame(YiSequence*, u32) asm("yi_sequence_get_last_frame");
void YI__SEQUENCE__ChangeNumber(YiSequence* p, u32 a1, u32 a2, u32 a3) asm("_Z26YI__SEQUENCE__ChangeNumberjjjj");
// Changes a 2D sequence to animation `number`, resetting the loop counters and end time.
/*TARGET 00239c68*/
void YI__SEQUENCE__ChangeNumber(YiSequence* p, u32 a1, u32 a2, u32 a3) asm("_Z26YI__SEQUENCE__ChangeNumberjjjj");
void YI__SEQUENCE__ChangeNumber(YiSequence* p, u32 number, u32 a2, u32 a3) {
    p->calced = 0;
    SeqRange* e = &p->ranges[number];
    p->number = number;
    p->loops_left = e->loops;
    p->loop_start = e->loop_start;
    f32 v = yi_sequence_get_last_frame(p, number);
    p->end_time = v;
    if (v < p->time) p->time = v;
    p->calced = 0;
    p->loop_count = 0;
    p->end_time += 1.0f;
}
}  // namespace n00239c68

// 00239cf0 (was src/anon/auto200_999.cpp)
namespace n00239cf0 {
/*TARGET 00239cf0*/
// 002e9a00: moved to src/anon/unit_002e9a00.cpp

u32 yi_sequence_is_empty(u32 a0) asm("_Z20yi_sequence_is_emptyj");
// 002e9a00: moved to src/anon/unit_002e9a00.cpp

u32 yi_sequence_is_empty(u32 sequence) {
    s32 idx = ((YiSequence*)sequence)->number;
    s32 stride = 36;
    u32 base = (u32)((YiSequence*)sequence)->ranges;
    idx = idx * stride;
    SeqRange* p = (SeqRange*)(idx + base);
    u32 v = p->count;
    return v < 1;
}
}  // namespace n00239cf0

// 00239d10 (was src/ishi/sequence.cpp)
namespace YI { // method 00239d10
// Returns 1 if the sequence play mode is 1 or 2.
/*TARGET 00239d10*/
u32 SEQUENCE::GetPlayMode() {
    u32 v = ((YiSequence*)this)->play_mode;
    v = (u32)((s32)v + (-1));
    return (v < 2u);
}
}  // YI

// 00239d20 (was src/ishi/sequence.cpp)
namespace YI { // method 00239d20
/*TARGET 00239d20*/
u32 SEQUENCE::GetDrawMode() { return (((YiSequence*)this)->play_mode != 0); }
}  // YI

// 00239d30 (was src/anon/tiny_auto80_solver.cpp)
namespace n00239d30 {
u32 func_00239d30(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_00239d30jjjjjjjj");
// Returns 1 when the halfword at offset 4 of key `a1` of a sequence (36-byte keys) is 0, else 0
// (probably the looping check).
/*TARGET 00239d30*/
u32 func_00239d30(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_00239d30jjjjjjjj");
u32 func_00239d30(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)((s32)0u + (36));
    r5 = (u32)(r5 * r15);
    r15 = *(u32*)((u32)r4 + (s32)(180));
    r5 = (u32)(r5 + r15);
    r2 = (u32)(*(u16*)((u32)r5 + (s32)(4)));
    r2 = ((u32)r2 < 0x00000001u);
    return r2;
}
}  // namespace n00239d30

// 00239d50 (was src/anon/tiny_auto80_queue.cpp)
namespace n00239d50 {
// Sets the X rotation of a 2D sequence to `a1` and sets flag bit 0 when any of its three
// rotation angles is nonzero.
/*TARGET 00239d50*/
void YI__SEQUENCE__SetXRotate(u8* a0, f32 a1) asm("_Z24YI__SEQUENCE__SetXRotatePhf");
void YI__SEQUENCE__SetXRotate(u8* sequence, f32 a1) {
    u32 t5 = 0;
    ((YiSequence*)sequence)->rot[0] = a1;
    if (a1 != 0.0f) {
        goto set_one;
    }
    if (((YiSequence*)sequence)->rot[1] != 0.0f) {
        t5 = 1;
        goto patch_flags;
    }
    if (((YiSequence*)sequence)->rot[2] == 0.0f) {
        goto patch_flags;
    }
set_one:
    t5 = 1;
patch_flags:
    u32 t7 = ((YiSequence*)sequence)->flags.w;
    u32 t6 = 0xfffffffe;
    t7 = t7 & t6;
    t7 = t7 | t5;
    ((YiSequence*)sequence)->flags.w = t7;
}
}  // namespace n00239d50

// 00239da0 (was src/anon/tiny_auto80_queue.cpp)
namespace n00239da0 {
// Sets the Y rotation of a 2D sequence to `a1` and sets flag bit 0 when any of its three
// rotation angles is nonzero.
/*TARGET 00239da0*/
void YI__SEQUENCE__SetYRotate(u8* a0, f32 a1) asm("_Z24YI__SEQUENCE__SetYRotatePhf");
void YI__SEQUENCE__SetYRotate(u8* sequence, f32 a1) {
    u32 t5 = 0;
    f32 f0 = ((YiSequence*)sequence)->rot[0];
    ((YiSequence*)sequence)->rot[1] = a1;
    if (f0 != 0.0f) {
        goto set_one;
    }
    if (a1 != 0.0f) {
        t5 = 1;
        goto patch_flags;
    }
    if (((YiSequence*)sequence)->rot[2] == 0.0f) {
        goto patch_flags;
    }
set_one:
    t5 = 1;
patch_flags:
    u32 t7 = ((YiSequence*)sequence)->flags.w;
    u32 t6 = 0xfffffffe;
    t7 = t7 & t6;
    t7 = t7 | t5;
    ((YiSequence*)sequence)->flags.w = t7;
}
}  // namespace n00239da0

// 00239df0 (was src/anon/tiny_auto80_queue.cpp)
namespace n00239df0 {
// Sets the Z rotation of a 2D sequence to `a1` and sets flag bit 0 when any of its three
// rotation angles is nonzero.
/*TARGET 00239df0*/
void YI__SEQUENCE__SetZRotate(u8* a0, f32 a1) asm("_Z24YI__SEQUENCE__SetZRotatePhf");
void YI__SEQUENCE__SetZRotate(u8* sequence, f32 a1) {
    u32 t5 = 0;
    f32 f0 = ((YiSequence*)sequence)->rot[0];
    ((YiSequence*)sequence)->rot[2] = a1;
    if (f0 != 0.0f) {
        goto set_one;
    }
    f0 = ((YiSequence*)sequence)->rot[1];
    if (f0 != 0.0f) {
        goto set_one;
    }
    if (a1 == 0.0f) {
        goto patch_flags;
    }
set_one:
    t5 = 1;
patch_flags:
    u32 t7 = ((YiSequence*)sequence)->flags.w;
    u32 t6 = 0xfffffffe;
    t7 = t7 & t6;
    t7 = t7 | t5;
    ((YiSequence*)sequence)->flags.w = t7;
}
}  // namespace n00239df0

// 00239e40 (was gap)
namespace n00239e40 {
void func_00239e40(YiSequence* p, f32* x, f32* y, f32* z) asm("func_00239e40");
void func_00239e40(YiSequence* p, f32* x, f32* y, f32* z) {
    *x = p->scale[0];
    *y = p->scale[1];
    *z = p->scale[2];
}
}  // namespace n00239e40

// 00239e60 (was src/anon/batch_w63.cpp)
namespace n00239e60 {
// 0x00232348: definition moved into src/anon/unit_00231500.cpp

/*TARGET 00239e60*/
void YI__SEQUENCE__SetScale(u8* p, f32 x, f32 y, f32 z) asm("YI__SEQUENCE__SetScale");
void YI__SEQUENCE__SetScale(u8* p, f32 x, f32 y, f32 z) {
    YiSequence* s = (YiSequence*)p;
    s->scale[0] = x;
    s->scale[1] = y;
    s->scale[2] = z;
    s->flags.b.scaled = !(x == 1.0f && y == 1.0f && z == 1.0f);
}
}  // namespace n00239e60

// 00239eb8 (was src/anon/batch_w39.cpp)
namespace n00239eb8 {
// 0x0022e188: definition moved into src/anon/unit_0022d358.cpp

// --- 00239eb8
// Sets the scale x and flags whether the scale differs from (1, 1, 1).
/*TARGET 00239eb8*/
void YI__SEQUENCE__SetScaleX(YiSequence* p, f32 v) asm("YI__SEQUENCE__SetScaleX");
void YI__SEQUENCE__SetScaleX(YiSequence* p, f32 v) {
    p->scale[0] = v;
    p->flags.b.scaled = !(v == 1.0f && p->scale[1] == 1.0f && p->scale[2] == 1.0f);
}
}  // namespace n00239eb8

// 00239f18 (was src/anon/batch_w40.cpp)
namespace n00239f18 {
// Sets the sequence's Y scale and marks it as scaled if any scale is not 1.
/*TARGET 00239f18*/
void YI__SEQUENCE__SetScaleY(u8* p, f32 f) asm("YI__SEQUENCE__SetScaleY");
void YI__SEQUENCE__SetScaleY(u8* p, f32 f) {  // obj_set_float312_and_flags
    YiSequence* s = (YiSequence*)p;
    s->scale[1] = f;
    s->flags.b.scaled = !(s->scale[0] == 1.0f && f == 1.0f && s->scale[2] == 1.0f);
}
}  // namespace n00239f18

// 00239f78 (was src/anon/batch_w64.cpp)
namespace n00239f78 {
// ---------------------------------------------------------------------------
/*TARGET 00239f78*/
// Sets the scale z and flags whether the scale differs from (1,1,1).
void YI__SEQUENCE__SetScaleZ(u8* p, f32 f) asm("YI__SEQUENCE__SetScaleZ");
// Sets the scale z and flags whether the scale differs from (1,1,1).
void YI__SEQUENCE__SetScaleZ(u8* p, f32 f) {
    YiSequence* s = (YiSequence*)p;
    s->scale[2] = f;
    s32 b = 0;
    if (!(s->scale[0] == 1.0f && s->scale[1] == 1.0f && f == 1.0f)) b = 1;
    s->flags.b.scaled = b;
}
}  // namespace n00239f78

// 00239fd0 (was src/anon/batch_w253.cpp)
namespace n00239fd0 {
// 0x001128d0: definition moved into src/anon/unit_001117d8.cpp


u32 __fixunssfsi(f32) asm("__fixunssfsi");
void wt239(u8* a0, f32 r, f32 g, f32 b, f32 a) asm("_Z21yi_sequence_set_colorjjjj");
// Sets a 2D sequence's color multiplier (r, g, b, a); turns on color mode and packs it
// unless it is plain white.
/*TARGET 00239fd0*/
void wt239(u8* a0, f32 r, f32 g, f32 b, f32 a) asm("_Z21yi_sequence_set_colorjjjj");
void wt239(u8* a0, f32 r, f32 g, f32 b, f32 a) {
    YiSequence* s = (YiSequence*)a0;
    s->color[0] = r;
    s->color[1] = g;
    s->color[2] = b;
    s->color[3] = a;
    if (r != 1.0f || g != 1.0f || b != 1.0f || a != 1.0f) {
        s->flags.w |= 4;
        s->color_rgba = __fixunssfsi(r * 128.0f) | (__fixunssfsi(g * 128.0f) << 8) | (__fixunssfsi(b * 128.0f) << 16) | (__fixunssfsi(a * 128.0f) << 24);
    } else {
        s->flags.w &= ~4;
    }
}
}  // namespace n00239fd0

// 0023a0d8 (was src/anon/batch_w1702_nsa.cpp)
namespace n0023a0d8 {
/* YI::SEQUENCE key (0x90 bytes): each pair is {value at start, value at end} */
struct W1702Key {
    u32 flags;          /* 0x00 */
    s32 pad04;          /* 0x04 */
    s32 start;          /* 0x08 */
    s32 end;            /* 0x0c */
    s32 x[2];           /* 0x10 */
    s32 y[2];           /* 0x18 */
    s32 w[2];           /* 0x20 */
    s32 h[2];           /* 0x28 */
    f32 rx[2];          /* 0x30 */
    f32 ry[2];          /* 0x38 */
    f32 rz[2];          /* 0x40 */
    f32 scale[2];       /* 0x48 */
    f32 sx[2];          /* 0x50 */
    f32 sy[2];          /* 0x58 */
    f32 ease[4];        /* 0x60 */
    f32 ampX[2];        /* 0x70 */
    f32 ampY[2];        /* 0x78 */
    u16 freqX;          /* 0x80 */
    u16 freqY;          /* 0x82 */
    u32 pad84;          /* 0x84 */
    u8 col[2][4];       /* 0x88 */
};
/* YI::SEQUENCE (fields used by the key evaluator) */
struct W1702Seq {
    u8 pad00[0xb8];
    u32 mode;           /* 0xb8 */
    u8 padbc[8];
    W1702Key* keys;     /* 0xc4 */
    s32 numKeys;        /* 0xc8 */
    f32 time;           /* 0xcc */
    u32 padd0;
    u8 active;          /* 0xd4 */
    f32 scaleX;         /* 0xd8 */
    f32 scaleY;         /* 0xdc */
    u32 rgba;           /* 0xe0 */
    s32 posX;           /* 0xe4 */
    s32 posY;           /* 0xe8 */
    u8 padec[0x118 - 0xec];
    f32 colScale[4];    /* 0x118 */
    f32 rot[3];         /* 0x128 */
    f32 scale;          /* 0x134 */
    f32 sx;             /* 0x138 */
    f32 sy;             /* 0x13c */
};
/* the game's own __fixunssfsi (float to u32) asm("__fixunssfsi"); const like the libcall */
u32 __fixunssfsi(f32) asm("__fixunssfsi") __attribute__((const));
f32 sinf(f32) asm("sinf");
/* sinf */
f32 cosf(f32) asm("cosf");
/*TARGET 0023a0d8*/
/* cosf */

/* Finds the active key at seq->time and evaluates color, scale and position. */

void YI__SEQUENCE__UpdateActive(W1702Seq* seq) asm("YI__SEQUENCE__UpdateActive");
/* cosf */

/* Finds the active key at seq->time and evaluates color, scale and position. */

void YI__SEQUENCE__UpdateActive(W1702Seq* seq) {
    seq->active = 1;
    s32 n = seq->numKeys;
    W1702Key* k = seq->keys;
    for (; n > 0; n--, k++) {
        if ((k->flags & 2) == 0) continue;
        /* frame range of the key; the array stays on the stack */
        f32 range[2];
        f32 time = seq->time;
        range[0] = (f32)k->start;
        if (!(range[0] <= time)) continue;
        range[1] = (f32)k->end;
        if (!(time <= range[1])) continue;

        f32 len = range[1] - range[0];
        f32 t;
        if (len == 0.0f) t = 1.0f;
        else t = (time - range[0]) / len;

        u32 flags = k->flags;
        /* ease: cubic Bezier with control points 1, 1 - ease[1], 1 - ease[3], 0 */
        if ((flags & 1) == 0) {
            f32 u = 1.0f - t;
            f32 uu = u * u;
            f32 tt = t * t;
            t = 1.0f - (uu * u + uu * 3.0f * t * (1.0f - k->ease[1]) + u * 3.0f * tt * (1.0f - k->ease[3]) + tt * t * 0.0f);
        }

        u32 mode = seq->mode;
        if (mode & 4) {
            u32 c;
            if ((flags & 0x80) == 0) {
                c = __fixunssfsi((k->col[0][0] + (s32)((k->col[1][0] - k->col[0][0]) * t)) * seq->colScale[0])
                  | (__fixunssfsi((k->col[0][1] + (s32)((k->col[1][1] - k->col[0][1]) * t)) * seq->colScale[1]) << 8)
                  | (__fixunssfsi((k->col[0][2] + (s32)((k->col[1][2] - k->col[0][2]) * t)) * seq->colScale[2]) << 16)
                  | (__fixunssfsi((k->col[0][3] + (s32)((k->col[1][3] - k->col[0][3]) * t)) * seq->colScale[3]) << 24);
            } else {
                c = __fixunssfsi(k->col[0][0] * seq->colScale[0]) | (__fixunssfsi(k->col[0][1] * seq->colScale[1]) << 8)
                  | (__fixunssfsi(k->col[0][2] * seq->colScale[2]) << 16) | (__fixunssfsi(k->col[0][3] * seq->colScale[3]) << 24);
            }
            seq->rgba = c;
        } else if ((flags & 0x80) == 0) {
            seq->rgba = (k->col[0][0] + (s32)((k->col[1][0] - k->col[0][0]) * t))
                      | ((k->col[0][1] + (s32)((k->col[1][1] - k->col[0][1]) * t)) << 8)
                      | ((k->col[0][2] + (s32)((k->col[1][2] - k->col[0][2]) * t)) << 16)
                      | ((k->col[0][3] + (s32)((k->col[1][3] - k->col[0][3]) * t)) << 24);
        } else {
            seq->rgba = *(u32*)k->col[0];
        }

        if (mode & 2) {
            if ((k->flags & 0x40) == 0) {
                f32 s = seq->scale * (k->scale[0] + (k->scale[1] - k->scale[0]) * t);
                seq->scaleX = s * seq->sx * (k->sx[0] + (k->sx[1] - k->sx[0]) * t);
                seq->scaleY = s * seq->sy * (k->sy[0] + (k->sy[1] - k->sy[0]) * t);
            } else {
                seq->scaleX = seq->scale * seq->sx;
                seq->scaleY = seq->scale * seq->sy;
            }
        } else if ((k->flags & 0x40) == 0) {
            seq->scaleX = k->sx[0] + (k->sx[1] - k->sx[0]) * t;
            seq->scaleY = k->sy[0] + (k->sy[1] - k->sy[0]) * t;
        } else {
            seq->scaleX = 1.0f;
            seq->scaleY = 1.0f;
        }

        s32 x = k->x[0] + (s32)((k->x[1] - k->x[0]) * t);
        s32 y = k->y[0] + (s32)((k->y[1] - k->y[0]) * t);
        if ((k->flags & 0x10) == 0) {
            f32 ax = k->ampX[0] + (k->ampX[1] - k->ampX[0]) * t;
            f32 ay = k->ampY[0] + (k->ampY[1] - k->ampY[0]) * t;
            if ((k->flags & 8) == 0) {
                f32 a = t * 3.1415927f;
                x += (s32)(ax * sinf(a * k->freqX));
                y += (s32)(ay * sinf(a * k->freqY));
            } else {
                f32 a = t * 3.1415927f;
                x += (s32)(ax * cosf(a * k->freqX));
                y += (s32)(ay * cosf(a * k->freqY));
            }
        }

        f32 ox = (k->w[0] + (s32)((k->w[1] - k->w[0]) * t)) * seq->scaleX;
        f32 oy = (k->h[0] + (s32)((k->h[1] - k->h[0]) * t)) * seq->scaleY;
        f32 rx, ry, rz;
        /* the original tests this bit without a bool conversion */
        if ((seq->mode & 1) == 1) {
            if ((k->flags & 0x20) == 0) {
                f32 x0 = k->rx[0], y0 = k->ry[0], z0 = k->rz[0];
                rx = x0 + (k->rx[1] - x0) * t + seq->rot[0];
                ry = y0 + (k->ry[1] - y0) * t + seq->rot[1];
                rz = z0 + (k->rz[1] - z0) * t + seq->rot[2];
            } else {
                rx = seq->rot[0];
                ry = seq->rot[1];
                rz = seq->rot[2];
            }
        } else if ((k->flags & 0x20) == 0) {
            f32 x0 = k->rx[0], y0 = k->ry[0], z0 = k->rz[0];
            rx = x0 + (k->rx[1] - x0) * t;
            ry = y0 + (k->ry[1] - y0) * t;
            rz = z0 + (k->rz[1] - z0) * t;
        } else {
            seq->posX = x + (s32)ox;
            seq->posY = y + (s32)oy;
            return;
        }
        f32 sa = sinf(rx);
        f32 ca = cosf(rx);
        f32 sb = sinf(ry);
        f32 cb = cosf(ry);
        f32 sc = sinf(rz);
        f32 cc = cosf(rz);
        f32 sasb = sa * sb;
        f32 nsc = -sc;
        f32 m00 = cb * cc;
        f32 m01 = sasb * cc + ca * sc;
        f32 m10 = cb * nsc;
        f32 m11 = sasb * nsc + ca * cc;
        seq->posX = x + (s32)(ox * m00 + oy * m01);
        seq->posY = y + (s32)(ox * m10 + oy * m11);
        return;
    }
}
}  // namespace n0023a0d8

// 0023a8a8 (was gap)
namespace n0023a8a8 {
u32 YI__SEQUENCE__UpdateActive(...) asm("YI__SEQUENCE__UpdateActive");
// Returns the sequence's current X scale, updating it first if needed.
f32 func_0023a8a8(u8* a0) asm("func_0023a8a8");
f32 func_0023a8a8(u8* sequence) {
    YiSequence* s0 = (YiSequence*)sequence;
    if (((YiSequence*)sequence)->active_valid == 0) {
        YI__SEQUENCE__UpdateActive((u32)sequence);
    }
    return s0->active_scale_x;
}
}  // namespace n0023a8a8

// 0023a8e0 (was src/anon/tiny_auto80_queue.cpp)
namespace n0023a8e0 {
u32 YI__SEQUENCE__UpdateActive(...) asm("YI__SEQUENCE__UpdateActive");
// Returns the sequence's current Y scale, updating it first if needed.
/*TARGET 0023a8e0*/
f32 yi_sequence_get_active_scale_y(u8* a0) asm("_Z30yi_sequence_get_active_scale_yPh");
f32 yi_sequence_get_active_scale_y(u8* sequence) {
    YiSequence* s0 = (YiSequence*)sequence;
    if (((YiSequence*)sequence)->active_valid == 0) {
        YI__SEQUENCE__UpdateActive((u32)sequence);
    }
    return s0->active_scale_y;
}
}  // namespace n0023a8e0

// 0023a918 (was src/anon/tiny_auto80_queue.cpp)
namespace n0023a918 {
u32 YI__SEQUENCE__UpdateActive(...) asm("YI__SEQUENCE__UpdateActive");
// Returns a sequence's active color (active_rgba), updating the active state first when it is not
// valid.
/*TARGET 0023a918*/
u32 func_0023a918(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_0023a918jjjjjjjj");
u32 func_0023a918(u32 sequenceArg, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 sequence = sequenceArg, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)((YiSequence*)sequence)->active_valid;
    r16 = sequence;
    if (r15 == 0u) {
        r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__SEQUENCE__UpdateActive)(sequence, r5, r6, r7, r8, r9, r10, r11);
    }
    r2 = ((YiSequence*)r16)->active_rgba;
    return r2;
}
}  // namespace n0023a918

// 0023a950 (was src/anon/tiny_auto80_queue.cpp)
namespace n0023a950 {
u32 YI__SEQUENCE__UpdateActive(...) asm("YI__SEQUENCE__UpdateActive");
// Returns a sequence's active x position (active_x), updating the active state first when it is
// not valid.
/*TARGET 0023a950*/
u32 func_0023a950(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_0023a950jjjjjjjj");
u32 func_0023a950(u32 sequenceArg, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 sequence = sequenceArg, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)((YiSequence*)sequence)->active_valid;
    r16 = sequence;
    if (r15 == 0u) {
        r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__SEQUENCE__UpdateActive)(sequence, r5, r6, r7, r8, r9, r10, r11);
    }
    r2 = (u32)((YiSequence*)r16)->active_x;
    return r2;
}
}  // namespace n0023a950

// 0023a988 (was src/anon/tiny_auto80_queue.cpp)
namespace n0023a988 {
u32 YI__SEQUENCE__UpdateActive(...) asm("YI__SEQUENCE__UpdateActive");
// Sequence: updates the active state if it is not yet valid, then returns whether the
// sequence is active.
/*TARGET 0023a988*/
u32 func_0023a988(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_0023a988jjjjjjjj");
u32 func_0023a988(u32 sequenceArg, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 sequence = sequenceArg, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)((YiSequence*)sequence)->active_valid;
    r16 = sequence;
    if (r15 == 0u) {
        r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__SEQUENCE__UpdateActive)(sequence, r5, r6, r7, r8, r9, r10, r11);
    }
    r2 = (u32)((YiSequence*)r16)->active_y;
    return r2;
}
}  // namespace n0023a988

// 0023a9c0 (was src/anon/batch_w65.cpp)
namespace n0023a9c0 {
void SEQ_GetActiveXY(u8* p, s32* x, s32* y) asm("_ZN2YI8SEQUENCE11GetActiveXYEPiS1_");
// 0x00227da8: definition moved into src/anon/unit_00224780.cpp

void YI__SEQUENCE__UpdateActive(void*) asm("YI__SEQUENCE__UpdateActive");
// Returns the active point of the sequence, updating it if needed.
/*TARGET 0023a9c0*/
void SEQ_GetActiveXY(u8* p, s32* x, s32* y) asm("_ZN2YI8SEQUENCE11GetActiveXYEPiS1_");
void SEQ_GetActiveXY(u8* p, s32* x, s32* y) {
    if (!((YiSequence*)p)->active_valid) YI__SEQUENCE__UpdateActive(p);
    *x = ((YiSequence*)p)->active_x;
    *y = ((YiSequence*)p)->active_y;
}
}  // namespace n0023a9c0

// 0023aa18 (was src/anon/tiny_auto80_solver.cpp)
namespace n0023aa18 {
u32 func_0023aa18(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_0023aa18jjjjjjjj");
// Returns field 0x10 of the sequence's current range.
/*TARGET 0023aa18*/
u32 func_0023aa18(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_0023aa18jjjjjjjj");
u32 func_0023aa18(u32 sequence, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 idx = (u32)((YiSequence*)sequence)->number;
    SeqRange* base = ((YiSequence*)sequence)->ranges;
    return base[idx].field_10;
}
}  // namespace n0023aa18

// 0023aa38 (was src/anon/tiny_auto80_solver.cpp)
namespace n0023aa38 {
u32 func_0023aa38(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_0023aa38jjjjjjjj");
// Returns field 0x14 of the sequence's current range.
/*TARGET 0023aa38*/
u32 func_0023aa38(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_0023aa38jjjjjjjj");
u32 func_0023aa38(u32 sequence, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 idx = (u32)((YiSequence*)sequence)->number;
    SeqRange* base = ((YiSequence*)sequence)->ranges;
    return base[idx].field_14;
}
}  // namespace n0023aa38

// 0023aa58 (was src/anon/tiny_auto80_solver.cpp)
namespace n0023aa58 {
// Returns field 0x18 of the sequence's current range.
/*TARGET 0023aa58*/
u32 func_0023aa58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_0023aa58jjjjjjjj");
u32 func_0023aa58(u32 sequence, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 idx = (u32)((YiSequence*)sequence)->number;
    SeqRange* base = ((YiSequence*)sequence)->ranges;
    return base[idx].field_18;
}
}  // namespace n0023aa58

// 0023aa78 (was src/anon/tiny_auto80_solver.cpp)
namespace n0023aa78 {
// Returns field 0x1c of the sequence's current range.
/*TARGET 0023aa78*/
u32 func_0023aa78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_0023aa78jjjjjjjj");
u32 func_0023aa78(u32 sequence, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 idx = (u32)((YiSequence*)sequence)->number;
    SeqRange* base = ((YiSequence*)sequence)->ranges;
    return base[idx].field_1c;
}
}  // namespace n0023aa78

// 0023aa98 (was src/anon/tiny_auto80_solver.cpp)
namespace n0023aa98 {
u32 func_0023aa98(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_0023aa98jjjjjjjj");
// Returns field 0x20 of the sequence's current range.
/*TARGET 0023aa98*/
u32 func_0023aa98(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_0023aa98jjjjjjjj");
u32 func_0023aa98(u32 sequence, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 idx = (u32)((YiSequence*)sequence)->number;
    SeqRange* base = ((YiSequence*)sequence)->ranges;
    return base[idx].field_20;
}
}  // namespace n0023aa98

// 0023aab8 (was src/anon/batch_w319.cpp)
namespace n0023aab8 {
// 0x0013c190: definition moved into src/anon/unit_0013a8b8.cpp

s32 YI__SPRITE___GetScrollMode(...) asm("YI__SPRITE___GetScrollMode");
// Per-frame step of a 2D sequence: advances its frame time and works out the current
// key, handling loop and scroll modes.
/*TARGET 0023aab8*/
void YI__SEQUENCE__Calc(u8* p) asm("YI__SEQUENCE__Calc");
void YI__SEQUENCE__Calc(u8* p) {
    YiSequence* q = (YiSequence*)p;
    if (q->calced == 0) {
        s32 idx = q->number;
        SeqRange* e;
        SeqKey* first;
        s32 n;
        u32 s0;
        q->cur_number = idx;
        q->calced = 1;
        e = &q->ranges[idx];
        s0 = 0;
        q->cur_keys = q->keys + e->first;
        q->cur_key_count = e->count;
        n = e->count;
        first = q->keys + e->first;
        if (n > 0) {
            do {
                u32 f = first->flags;
                if (f & 4) s0 |= 1;
                if (first->field_84) s0 |= 2;
                if (!(f & 0x20)) s0 |= 4;
                if (!(f & 0x40)) s0 |= 8;
                if (!(f & 0x400)) s0 |= 0x10;
                if (YI__SPRITE___GetScrollMode(p, first->image)) s0 |= 0x20;
                if ((first->flags & 0x1010) != 0x1010) s0 |= 0x40;
                first++;
                if (s0 == 127) break;
            } while (--n > 0);
        }
        { SeqFlagBits* b = &q->flags.b;
        b->b4 = 0; b->b5 = 0; b->b6 = 0; b->b7 = 0; b->b8 = 0; b->b9 = 0; b->b10 = 0;
        if (!(s0 & 1)) b->b4 = 1;
        if (!(s0 & 2)) b->b5 = 1;
        if (!(s0 & 4)) b->b6 = 1;
        if (!(s0 & 8)) b->b7 = 1;
        if (!(s0 & 0x10)) b->b8 = 1;
        if (!(s0 & 0x20)) b->b9 = 1;
        if (!(s0 & 0x40)) b->b10 = 1; }
    }
    q->frame = (f32)(s32)q->time;
}
}  // namespace n0023aab8

// 0023acd8 (was src/anon/batch_wcx2.cpp)
namespace n0023acd8 {
// 0x001b8838: definition moved into src/anon/unit_001b87a0.cpp

extern f32 dk_vsync_frame_time asm("dk_vsync_frame_time");
void YI__SEQUENCE__Calc(u8*) asm("YI__SEQUENCE__Calc");
void func_00237ae8_x421(u8*) asm("YI__SPRITE__Control");
// Advances one 2D layout sequence by a frame: moves its time by the speed, handles the
// loop and end modes and calls the end callback when the sequence finishes.
/*TARGET 0023acd8*/
void YI__SEQUENCE__Control(u8* p) asm("YI__SEQUENCE__Control");
void YI__SEQUENCE__Control(u8* p)
{
    YiSequence* q = (YiSequence*)p;
    f32 d = dk_vsync_frame_time * q->speed;
    q->elapsed += d;
    switch (q->play_mode) {
    case 1:
        q->time = 0.0f;
        q->play_mode = 2;
        YI__SEQUENCE__Calc(p);
        func_00237ae8_x421(p);
        q->field_110 = 0;
        break;
    case 2:
        q->time += d;
        if (q->end_time <= q->time) {
            q->field_110 = 0;
            q->time = (f32)q->loop_start;
            if (q->loops_left) {
                q->loops_left--;
                q->loop_count++;
                if (q->loops_left == 0) {
                    q->play_mode = 3;
                    q->time = q->end_time - 1.0f;
                    SeqEndCb cb = q->end_cb;
                    if (cb) cb(q);
                }
            }
        }
        YI__SEQUENCE__Calc(p);
        func_00237ae8_x421(p);
        break;
    case 0:
    default:
        return;
    }
    q->active_valid = 0;
}
}  // namespace n0023acd8

// 0023ade0 (was src/anon/batch_w500.cpp)
namespace n0023ade0 {
// 2D sprite keyframe animation (YI__SEQUENCE__Draw draws one animated sprite).
// One keyframe of the track (0x90 bytes).
struct SprKey {
    u32 flags;        // 0x00
    s32 image;        // 0x04
    s32 start;        // 0x08 first frame
    s32 end;          // 0x0c last frame
    s32 x[2];         // 0x10
    s32 y[2];         // 0x18
    s32 u[2];         // 0x20
    s32 v[2];         // 0x28
    f32 pos[3][2];    // 0x30 (x0,x1,y0,y1,z0,z1)
    f32 scale[3][2];  // 0x48
    f32 ease[2][2];   // 0x60
    f32 amp[2][2];    // 0x70 wobble amplitude x, y
    u16 freq[2];      // 0x80 wobble frequency x, y
    s32 blend;        // 0x84
    u8 rgba[2][4];    // 0x88
};
struct SprAnim;
typedef void (*SprAnimCb)(SprAnim*, s32);
struct SprAnim {
    u8 pad00[0x10];
    union { u32 state; f32 stateF; };        // 0x10
    u8 pad14[0x40 - 0x14];
    void* image;      // 0x40
    u8 pad44[0x68 - 0x44];
    s32 imageNo;      // 0x68
    u8 pad6c[0x88 - 0x6c];
    u32 color;        // 0x88
    u8 pad8c[0xb8 - 0x8c];
    s32 mode;         // 0xb8
    u8 padbc[0xc4 - 0xbc];
    SprKey* keys;     // 0xc4
    s32 nkeys;        // 0xc8
    f32 time;         // 0xcc
    u32 baseColor;    // 0xd0
    u8 padd4[0xf0 - 0xd4];
    SprAnimCb cb;     // 0xf0
    u8 padf4[0xfc - 0xf4];
    s32 visible;      // 0xfc
    u8 pad100[0x110 - 0x100];
    s32 cbCount;      // 0x110
    u8 pad114[0x118 - 0x114];
    f32 colorMul[4];  // 0x118 r,g,b,a
    f32 ofs[3];       // 0x128
    f32 scl[3];       // 0x134
    u8 pad140[0x148 - 0x140];
    s32 px;           // 0x148
    s32 py;           // 0x14c
};
void YI_IMAGE_LoadImage(void*) asm("_ZN2YI5IMAGE9LoadImageEv");
u32 sceDmaGetChan(s32) asm("sceDmaGetChan");
void sceDmaSend(u32, void*) asm("sceDmaSend");
void YI__SPRITE__SetGroup(SprAnim*, s32) asm("YI__SPRITE__SetGroup");
void YI__SPRITE__SetRotate(SprAnim*, f32, f32, f32) asm("YI__SPRITE__SetRotate");
void YI__SPRITE__SetScale(SprAnim*, f32, f32, f32) asm("YI__SPRITE__SetScale");
void YI__SPRITE___Draw(SprAnim*, s32, s32, s32, s32) asm("YI__SPRITE___Draw");
void YI__SPRITE___Draw2(SprAnim*, s32, s32, s32, s32) asm("YI__SPRITE___Draw2");
f32 sinf(f32) asm("sinf");
f32 cosf(f32) asm("cosf");
u32 __fixunssfsi(f32)  asm("__fixunssfsi")__attribute__((const));
// __fixunssfsi (float -> u32)

extern u8 yi_image_upload_header0[] asm("yi_image_upload_header0");
extern u8 D_01dae590[][0x30] asm("D_01dae590");
extern u8 D_01dae5f0[][0x30] asm("D_01dae5f0");
#define ILERP(a, b, t) ((a) + (s32)((f32)((b) - (a)) * (t)))
#define FLERP(a, b, t) ((a) + ((b) - (a)) * (t))
// Draws one animated 2D sequence: for the current time works out each key's
// position, scale, rotation and colour (linear, bezier or wave easing), loads
// the image and draws the sprite.
/*TARGET 0023ade0*/
void YI__SEQUENCE__Draw(SprAnim* o) asm("YI__SEQUENCE__Draw");
void YI__SEQUENCE__Draw(SprAnim* o)
{
    if (o->visible == 0) return;
    if ((u32)(o->px + 0x200) > 0x600) return;
    if (o->py < -0x1a0) return;
    if (o->py > 0x340) return;

    if ((u8)((o->mode >> 3) & 1)) YI_IMAGE_LoadImage(o->image);
    u8* img = (u8*)o->image;
    sceDmaSend(sceDmaGetChan(2), img + 0x100);
    if (((o->state >> 1) & 1) == 1) sceDmaSend(sceDmaGetChan(2), yi_image_upload_header0);

    s32 n = o->nkeys;
    SprKey* k = o->keys;
    for (; n > 0; n--, k++) {
        f32 fr[2]; // key start/end frame (kept in memory like the original)
        fr[0] = (f32)k->start;
        if (!(fr[0] <= o->time)) continue;
        if (fr[0] == o->time && o->cb && (k->flags & 0x80000)) {
            o->cb(o, o->cbCount++);
        }
        fr[1] = (f32)k->end;
        if (fr[1] < o->time) continue;
        if (o->time == fr[1] && (k->flags & 0x8000)) continue;

        if (o->imageNo != k->image) YI__SPRITE__SetGroup(o, k->image);

        if (!(o->mode & 0x10)) {
            sceDmaSend(sceDmaGetChan(2), D_01dae590[(k->flags >> 2) & 1]);
        } else if (o->mode & 0x2000) {
            sceDmaSend(sceDmaGetChan(2), D_01dae590[1]);
        }
        if (!(o->mode & 0x20)) {
            sceDmaSend(sceDmaGetChan(2), D_01dae5f0[k->blend]);
        }

        f32 d = fr[1] - fr[0];
        f32 t;
        if (d != 0.0f) t = (o->time - fr[0]) / d;
        else t = 1.0f;

        // Unless the key is linear, ease t with a cubic Bezier (control points 1, 1-e0, 1-e1, 0).
        if ((k->flags & 1) != 1) {
            f32 u = 1.0f - t;
            f32 c3 = 3.0f;
            f32 tt = t * t;
            f32 uu = u * u;
            t = 1.0f - (uu * u + uu * c3 * t * (1.0f - k->ease[0][1])
                        + u * c3 * tt * (1.0f - k->ease[1][1]) + tt * t * 0.0f);
        }

        if ((o->mode & 1) == 1) {
            o->state &= ~8;
            if (k->flags & 0x20) {
                YI__SPRITE__SetRotate(o, o->ofs[0], o->ofs[1], o->ofs[2]);
            } else {
                f32 z = FLERP(k->pos[2][0], k->pos[2][1], t) + o->ofs[2];
                f32 y = FLERP(k->pos[1][0], k->pos[1][1], t) + o->ofs[1];
                f32 x = FLERP(k->pos[0][0], k->pos[0][1], t) + o->ofs[0];
                YI__SPRITE__SetRotate(o, x, y, z);
            }
        } else if (k->flags & 0x20) {
            o->state |= 8;
        } else {
            o->state &= ~8;
            f32 z = FLERP(k->pos[2][0], k->pos[2][1], t);
            f32 y = FLERP(k->pos[1][0], k->pos[1][1], t);
            f32 x = FLERP(k->pos[0][0], k->pos[0][1], t);
            YI__SPRITE__SetRotate(o, x, y, z);
        }

        if (o->mode & 2) {
            o->state &= ~0x10;
            if (k->flags & 0x40) {
                YI__SPRITE__SetScale(o, o->scl[0], o->scl[1], o->scl[2]);
            } else {
                f32 z = o->scl[2] * FLERP(k->scale[2][0], k->scale[2][1], t);
                f32 y = o->scl[1] * FLERP(k->scale[1][0], k->scale[1][1], t);
                f32 x = o->scl[0] * FLERP(k->scale[0][0], k->scale[0][1], t);
                YI__SPRITE__SetScale(o, x, y, z);
            }
        } else if (k->flags & 0x40) {
            o->state |= 0x10;
        } else {
            o->state &= ~0x10;
            f32 z = FLERP(k->scale[2][0], k->scale[2][1], t);
            f32 y = FLERP(k->scale[1][0], k->scale[1][1], t);
            f32 x = FLERP(k->scale[0][0], k->scale[0][1], t);
            YI__SPRITE__SetScale(o, x, y, z);
        }

        if (o->mode & 4) {
            o->state &= ~0x20;
            if (k->flags & 0x400) {
                o->color = o->baseColor;
            } else {
                if (k->flags & 0x80) {
                    u32 r = __fixunssfsi((f32)k->rgba[0][0] * o->colorMul[0]);
                    r |= __fixunssfsi((f32)k->rgba[0][3] * o->colorMul[3]) << 24;
                    u32 b = __fixunssfsi((f32)k->rgba[0][2] * o->colorMul[2]) << 16;
                    b |= __fixunssfsi((f32)k->rgba[0][1] * o->colorMul[1]) << 8;
                    r |= b;
                    o->color = r;
                } else {
                    u32 r = __fixunssfsi((f32)ILERP(k->rgba[0][0], k->rgba[1][0], t) * o->colorMul[0]);
                    r |= __fixunssfsi((f32)ILERP(k->rgba[0][3], k->rgba[1][3], t) * o->colorMul[3]) << 24;
                    u32 b = __fixunssfsi((f32)ILERP(k->rgba[0][2], k->rgba[1][2], t) * o->colorMul[2]) << 16;
                    b |= __fixunssfsi((f32)ILERP(k->rgba[0][1], k->rgba[1][1], t) * o->colorMul[1]) << 8;
                    r |= b;
                    o->color = r;
                }
            }
        } else if (k->flags & 0x400) {
            o->state |= 0x20;
        } else if (k->flags & 0x80) {
            o->state &= ~0x20;
            o->color = *(u32*)k->rgba[0];
        } else {
            o->state &= ~0x20;
            o->color = ILERP(k->rgba[0][0], k->rgba[1][0], t) | ((ILERP(k->rgba[0][3], k->rgba[1][3], t) << 24) | ((ILERP(k->rgba[0][2], k->rgba[1][2], t) << 16) | (ILERP(k->rgba[0][1], k->rgba[1][1], t) << 8)));
        }

        s32 x, y;
        if (o->mode & 0x400) {
            x = k->x[0];
            y = k->y[0];
        } else {
            x = ILERP(k->x[0], k->x[1], t);
            y = ILERP(k->y[0], k->y[1], t);
            if (!(k->flags & 0x10)) {
                f32 ax = FLERP(k->amp[0][0], k->amp[0][1], t);
                f32 ay = FLERP(k->amp[1][0], k->amp[1][1], t);
                if (!(k->flags & 8)) {
                    f32 a = t * 3.1415927f;
                    x += (s32)(ax * sinf(a * (f32)k->freq[0]));
                    y += (s32)(ay * sinf(a * (f32)k->freq[1]));
                } else {
                    f32 a = t * 3.1415927f;
                    x += (s32)(ax * cosf(a * (f32)k->freq[0]));
                    y += (s32)(ay * cosf(a * (f32)k->freq[1]));
                }
            }
        }

        s32 cu = 0, cv = 0;
        if (!(k->flags & 0x4000)) {
            cu = ILERP(k->u[0], k->u[1], t);
            cv = ILERP(k->v[0], k->v[1], t);
        }
        if (!(o->mode & 0x200)) {
            YI__SPRITE___Draw(o, o->px + x, o->py + y, cu, cv);
        } else {
            YI__SPRITE___Draw2(o, o->px + x, o->py + y, cu, cv);
        }
    }
}
}  // namespace n0023ade0


// 0023b798 (was gap): sequence clock: advance the frame, loop or stop at the end (YI::SEQUENCE update).
namespace n0023b798 {
struct Seq;
typedef void (*SeqCb)(Seq*);
struct Seq {
    u8 pad00[0x44];
    f32 speed;        // 0x44
    u8 pad48[0xd4 - 0x48];
    u8 dirty;         // 0xd4
    u8 padd5[0xec - 0xd5];
    SeqCb cb;         // 0xec
    u8 padf0[0xfc - 0xf0];
    s32 state;        // 0xfc
    f32 total;        // 0x100
    f32 frame;        // 0x104
    f32 end;          // 0x108
    s32 count;        // 0x10c
    s32 cbCount;      // 0x110
    u8 pad114[0x140 - 0x114];
    s32 loops;        // 0x140
    s32 loopStart;    // 0x144
};
extern f32 dk_vsync_frame_time asm("dk_vsync_frame_time");
void YI__SEQUENCE__Calc(Seq*) asm("YI__SEQUENCE__Calc");
void yi_sprite_advance_time(Seq*) asm("yi_sprite_advance_time");
// Advances a layout sequence by one frame: steps the time by its speed, handles loops
// and calls the callbacks when the end is reached.
void func_0023b798(Seq* o) asm("func_0023b798");
void func_0023b798(Seq* o) {
    f32 dt = dk_vsync_frame_time * o->speed;
    o->total += dt;
    s32 st = o->state;
    switch (st) {
    case 1:
        o->frame = 0;
        o->state = 2;
        yi_sprite_advance_time(o);
        o->dirty = 1;
        o->cbCount = 0;
        break;
    case 0: break;
    case 2: {
        f32 end = o->end;
        o->frame += dt;
        if (end <= o->frame) {
            o->frame = (f32)o->loopStart;
            o->cbCount = 0;
            if (o->loops) {
                o->loops--;
                o->count++;
                if (o->loops == 0) {
                    o->state = 3;
                    o->frame = end - 1.0f;
                    if (o->cb) o->cb(o);
                }
            }
        }
        YI__SEQUENCE__Calc(o);
        yi_sprite_advance_time(o);
        o->dirty = 1;
        break;
    }
    }
}
}  // namespace n0023b798

// 0023b8a8 (was gap): apply the keys at the current frame (scale, colour, sprite rect) without drawing.
namespace n0023b8a8 {
using n0023ade0::SprKey;
using n0023ade0::SprAnim;
using n0023ade0::YI_IMAGE_LoadImage;
using n0023ade0::sceDmaGetChan;
using n0023ade0::sceDmaSend;
using n0023ade0::YI__SPRITE__SetGroup;
using n0023ade0::YI__SPRITE__SetScale;
using n0023ade0::yi_image_upload_header0;
void YI__SPRITE__draw_offset(SprAnim*, s32, s32, s32, s32) asm("YI__SPRITE__draw_offset");
// Draws an animated 2D sprite: loads its image to VRAM by DMA if needed, then
// interpolates position, scale and colour between keys and draws it with the offset.
void func_0023b8a8(SprAnim* o) asm("func_0023b8a8");
void func_0023b8a8(SprAnim* o)
{
    if (o->visible == 0) return;
    if ((u32)(o->px + 0x200) > 0x600) return;
    if (o->py < -0x1a0) return;
    if (o->py > 0x340) return;

    if ((u8)((o->mode >> 3) & 1)) YI_IMAGE_LoadImage(o->image);
    u8* img = (u8*)o->image;
    sceDmaSend(sceDmaGetChan(2), img + 0x100);
    if (((o->state >> 1) & 1) == 1) sceDmaSend(sceDmaGetChan(2), yi_image_upload_header0);
    SprKey* k = o->keys;
    o->state |= 8;
    s32 n = o->nkeys;
    for (; n > 0; n--, k++) {
        f32 fr[2];
        fr[0] = (f32)k->start;
        if (!(fr[0] <= o->time)) continue;
        fr[1] = (f32)k->end;
        if (fr[1] < o->time) continue;
        if (o->time == fr[1] && (k->flags & 0x8000)) continue;

        if (o->imageNo != k->image) YI__SPRITE__SetGroup(o, k->image);

        f32 d = fr[1] - fr[0];
        f32 t;
        if (d != 0.0f) t = (o->time - fr[0]) / d;
        else t = 1.0f;

        if (k->flags & 0x40) {
            o->state |= 0x10;
        } else {
            o->state &= ~0x10;
            f32 z = FLERP(k->scale[2][0], k->scale[2][1], t);
            f32 y = FLERP(k->scale[1][0], k->scale[1][1], t);
            f32 x = FLERP(k->scale[0][0], k->scale[0][1], t);
            YI__SPRITE__SetScale(o, x, y, z);
        }

        if (k->flags & 0x400) {
            o->state |= 0x20;
        } else if (k->flags & 0x80) {
            o->state &= ~0x20;
            o->color = *(u32*)k->rgba[0];
        } else {
            o->state &= ~0x20;
            o->color = ILERP(k->rgba[0][0], k->rgba[1][0], t) | ((ILERP(k->rgba[0][3], k->rgba[1][3], t) << 24) | ((ILERP(k->rgba[0][2], k->rgba[1][2], t) << 16) | (ILERP(k->rgba[0][1], k->rgba[1][1], t) << 8)));
        }
        s32 y = o->py + ILERP(k->y[0], k->y[1], t);
        s32 v = ILERP(k->v[0], k->v[1], t);
        s32 u = ILERP(k->u[0], k->u[1], t);
        s32 x = o->px + ILERP(k->x[0], k->x[1], t);
        YI__SPRITE__draw_offset(o, x, y, u, v);
    }
}
}  // namespace n0023b8a8
