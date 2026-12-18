/*
 * System overview: linkonce (inline and template) copies gathered by the linker after the toolchain
 * libraries, one namespace per old matched source.
 * What it holds: YS::WINDOW_BASE::set_select, YS::WINDOW_OBJ2D draw and destroy,
 * YS::WINDOW_SYSTEM_TUTORIAL::page_end, helpers that set a window tail and tutorial part,
 * index pools and a list insert; destructors that touch the window base, tutorial and credit
 * windows, battle/enemy objects and YS::VOICE.
 * Connections: window layouts in yasui/libys/window_obj.h; the window code is in
 * unit_001abb28.cpp.
 */
// Linked unit 0x0031f2f8: linkonce (template) copies of game code that the linker gathered after the
// toolchain libraries. One namespace per old matched source.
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
#include "../tozawa/menu_sound.hpp"
#include "../global/misc.hpp"
#include "./unit_0031f2f8_structs.hpp"


// 0031f2f8 (gap; copy of 0x002cff98, was src/anon/unit_002cf260.cpp)
namespace n0031f2f8 {
void YS__OBJ_ATTACK__clear(void*) asm("YS__OBJ_ATTACK__clear");
// array8_free_slots
void YS__ATTACK_CHECK__dtor(void*) asm("YS__ATTACK_CHECK__dtor");
u8 big_obj_dtor(void*) asm("big_obj_dtor");
extern u8 ys_btlobj_vtable[] asm("ys_btlobj_vtable");
/*TARGET 0031f2f8*/
// 0x002beea8: definition moved into src/anon/unit_002bebd0.cpp

u8 func_0031f2f8(u8* o) asm("func_0031f2f8");
/*TARGET 0031f2f8*/
// 0x002beea8: definition moved into src/anon/unit_002bebd0.cpp

u8 func_0031f2f8(u8* o) asm("func_0031f2f8");
// 0x002beea8: definition moved into src/anon/unit_002bebd0.cpp

u8 func_0031f2f8(u8* o) {
    *(u8**)&((SeOwner*)o)->vt = ys_btlobj_vtable;
    YS__OBJ_ATTACK__clear(o + offsetof(SeOwner, attack_slots));  // array8_free_slots
    YS__ATTACK_CHECK__dtor(o + offsetof(SeOwner, field_a50));
    return big_obj_dtor(o);  // big_obj_dtor
}
}  // namespace n0031f2f8

// 0031f340 (was src/anon/batch_w27.cpp)
namespace n0031f340 {
void func_00105110(void*) asm("func_00105110");
// 002ceaa8: moved to src/taito/minigame_base.cpp (linked unit)

extern u32 ys_btlobj_vtable asm("ys_btlobj_vtable");
void YS__OBJ_ATTACK__clear(void*) asm("YS__OBJ_ATTACK__clear");
// array8_free_slots
void YS__ATTACK_CHECK__dtor(void*) asm("YS__ATTACK_CHECK__dtor");
void big_obj_dtor(void*) asm("big_obj_dtor");
/*TARGET 0031f340*/
void YS__FIELDOBJ__dtor_delete(u8* p) asm("YS__FIELDOBJ__dtor_delete");
void YS__FIELDOBJ__dtor_delete(u8* p) {
    *(void**)&((SeOwner*)p)->vt = &ys_btlobj_vtable;
    YS__OBJ_ATTACK__clear(p + offsetof(SeOwner, attack_slots));  // array8_free_slots
    YS__ATTACK_CHECK__dtor(p + offsetof(SeOwner, field_a50));
    big_obj_dtor(p);  // big_obj_dtor
    func_00105110(p);
}
}  // namespace n0031f340

// 0031f388 (was src/anon/auto80_199_queue.cpp)
namespace n0031f388 {
// Destructor body of a treasure chest object: destroys its two sound entries, its voice
// and the base object (does not free the memory).
/*TARGET 0031f388*/
void YS__TREASURE_BOX__dtor(u32 self) asm("_Z22YS__TREASURE_BOX__dtorj");
void YS__TREASURE_BOX__dtor(u32 self) {
    u32 seOwner = self;
    ((SeOwner*)seOwner)->vt = addr_D_003503e0();

    if (seOwner != (u32)-offsetof(SeOwner, se_nodes)) {
        u32 node = seOwner + offsetof(SeOwner, se_nodes[2]);
        u32 firstNode = seOwner + offsetof(SeOwner, se_nodes);
        do {
            if (firstNode == node) {
                break;
            }
            node -= 12;
            YS__SINGLETON_SE__dtor(node);  // list_free_nodes
        } while (1);
    }

    ((SeOwner*)seOwner)->voice_vt = addr_D_00350e48();
    YS__VOICE__dtor_base(seOwner + offsetof(SeOwner, voice_vt));
    YS__OBJ__dtor_base(seOwner);
    u32 t = seOwner;
    (void)t;
}
}  // namespace n0031f388

// 0031f408 (was src/anon/auto80_199_queue.cpp)
namespace n0031f408 {
// Deleting destructor of a treasure chest object: runs the shared object teardown (its
// two sound entries, its voice and the base object) and frees it.
/*TARGET 0031f408*/
void YS__TREASURE_BOX__dtor_delete(u32 self) asm("_Z29YS__TREASURE_BOX__dtor_deletej");
void YS__TREASURE_BOX__dtor_delete(u32 self) {
    u32 seOwner = self;
    ((SeOwner*)seOwner)->vt = addr_D_003503e0();

    if (seOwner != (u32)-offsetof(SeOwner, se_nodes)) {
        u32 node = seOwner + offsetof(SeOwner, se_nodes[2]);
        u32 firstNode = seOwner + offsetof(SeOwner, se_nodes);
        do {
            if (firstNode == node) {
                break;
            }
            node -= 12;
            YS__SINGLETON_SE__dtor(node);  // list_free_nodes
        } while (1);
    }

    ((SeOwner*)seOwner)->voice_vt = addr_D_00350e48();
    YS__VOICE__dtor_base(seOwner + offsetof(SeOwner, voice_vt));
    YS__OBJ__dtor_base(seOwner);
    u32 t = seOwner;
    (void)t;
    func_00105110(seOwner);
}
}  // namespace n0031f408

// 0031f490 (gap; copy of 0x001b0188, was src/anon/unit_001ada38.cpp)
namespace n0031f490 {
u32 YS__WINDOW__dtor_base(u32, u32, u32, u32) asm("_Z21YS__WINDOW__dtor_basejjjj");
extern u8 ys_window_credit_vtable asm("ys_window_credit_vtable");
u32 func_0031f490(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031f490");
/*TARGET 0031f490*/
u32 func_0031f490(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031f490");
u32 func_0031f490(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&ys_window_credit_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_001ac5b8)(u32, u32, u32, u32) = YS__WINDOW__dtor_base;
    r2 = fp_call4_001ac5b8(r4, r5, r6, r7);
    return r2;
}
}  // namespace n0031f490

// 0031f4b8 (was src/anon/batch_w22.cpp)
namespace n0031f4b8 {
void func_00105110(void*) asm("func_00105110");
// 002f1130: moved to src/naka/libkn/trapfunctions.cpp

// --- 0031f4b8
extern u32 ys_window_credit_vtable asm("ys_window_credit_vtable");
void YS__WINDOW__dtor_base(void*) asm("YS__WINDOW__dtor_base");
/*TARGET 0031f4b8*/
void YS__WINDOW_CREDIT__dtor(void** p) asm("YS__WINDOW_CREDIT__dtor");
void YS__WINDOW_CREDIT__dtor(void** p) {
    *p = &ys_window_credit_vtable;
    YS__WINDOW__dtor_base(p);
    func_00105110(p);
}
}  // namespace n0031f4b8

// 0031f4f0 (gap; copy of 0x0031e590, was src/anon/batch_wcx.cpp)
// shared by the functions below (was copied into each namespace)
struct NoTail;
struct NoTail { ~NoTail() {} };

namespace n0031f4f0 {
typedef void (*VFn)(void*);
extern u8 ys_window_base_vtable[] asm("ys_window_base_vtable");
extern u8 yi_win_seq_vtable[] asm("yi_win_seq_vtable");
void func_00239870(u8*) asm("func_00239870");
void YI__SEQUENCE__dtor_base(u8*) asm("YI__SEQUENCE__dtor_base");
// set_vtbl_36eb28_then_call
void YS__WINDOW__dtor_base(u8*) asm("YS__WINDOW__dtor_base");
// Destructor body of a message window (generic copy): destroys its animation entries,
// its tail, page-turn cursor and frame sequences, then runs the window base destructor.
/*TARGET 0031f4f0*/
void func_0031f4f0(u8* p) asm("func_0031f4f0");
void func_0031f4f0(u8* p)
{
    NoTail g;
    *(void**)&((YsWindowBase*)p)->win.vt = ys_window_base_vtable;
    if (p != (u8*)-offsetof(YsWindowBase, anime)) {
        u8* q = p + offsetof(YsWindowBase, anime_count);
        u8* a = p + offsetof(YsWindowBase, anime);
    loop:
        if (a == q) goto done;
        q -= sizeof(((YsWindowBase*)0)->anime[0]);
        (**(VFn**)q)(q);
        goto loop;
    }
done:
    func_00239870((u8*)&((YsWindowBase*)p)->tail.seq);
    func_00239870((u8*)&((YsWindowBase*)p)->turnpage.cursor.seq);
    func_00239870((u8*)&((YsWindowBase*)p)->turnpage.seq);
    *(void**)&((YsWindowBase*)p)->frame.vt = yi_win_seq_vtable;
    YI__SEQUENCE__dtor_base(p + offsetof(YsWindowBase, frame));  // set_vtbl_36eb28_then_call
    YS__WINDOW__dtor_base(p);
}
}  // namespace n0031f4f0

// 0031f590 (was src/anon/batch_w67.cpp)
namespace n0031f590 {
typedef void (*VFn)(void*);
void func_00239870(u8*) asm("func_00239870");
extern u8 ys_window_base_vtable[] asm("ys_window_base_vtable");
extern u8 yi_win_seq_vtable[] asm("yi_win_seq_vtable");
void YI__SEQUENCE__dtor_base(u8*) asm("YI__SEQUENCE__dtor_base");
// set_vtbl_36eb28_then_call
void YS__WINDOW__dtor_base(u8*) asm("YS__WINDOW__dtor_base");
void func_00105110(u8*) asm("func_00105110");
/*TARGET 0031f590*/
// 0031f590: destructor (four 344-byte members with virtual destructors)
void YS__WINDOW_BALLOON__dtor_delete(u8* o) asm("YS__WINDOW_BALLOON__dtor_delete");
// 0031f590: destructor (four 344-byte members with virtual destructors)
void YS__WINDOW_BALLOON__dtor_delete(u8* o)
{
    *(u8**)&((YsWindowBase*)o)->win.vt = ys_window_base_vtable;
    if (o + offsetof(YsWindowBase, anime)) {
        u8* p = o + offsetof(YsWindowBase, anime_count);
        for (;;) {
            if (o + offsetof(YsWindowBase, anime) == p) break;
            p -= sizeof(((YsWindowBase*)0)->anime[0]);
            (**(VFn**)p)(p);
        }
    }
    func_00239870((u8*)&((YsWindowBase*)o)->tail.seq);
    func_00239870((u8*)&((YsWindowBase*)o)->turnpage.cursor.seq);
    func_00239870((u8*)&((YsWindowBase*)o)->turnpage.seq);
    *(u8**)&((YsWindowBase*)o)->frame.vt = yi_win_seq_vtable;
    YI__SEQUENCE__dtor_base(o + offsetof(YsWindowBase, frame));  // set_vtbl_36eb28_then_call
    YS__WINDOW__dtor_base(o);
    func_00105110(o);
}
}  // namespace n0031f590

// 0031f638 (gap; copy of 0x0031e590, was src/anon/batch_wcx.cpp)
namespace n0031f638 {
typedef void (*VFn)(void*);
extern u8 ys_window_base_vtable[] asm("ys_window_base_vtable");
extern u8 yi_win_seq_vtable[] asm("yi_win_seq_vtable");
void func_00239870(u8*) asm("func_00239870");
void YI__SEQUENCE__dtor_base(u8*) asm("YI__SEQUENCE__dtor_base");
// set_vtbl_36eb28_then_call
void YS__WINDOW__dtor_base(u8*) asm("YS__WINDOW__dtor_base");
// Destructor body of a message window (generic copy): destroys its animation entries,
// its tail, page-turn cursor and frame sequences, then runs the window base destructor.
/*TARGET 0031f638*/
void func_0031f638(u8* p) asm("func_0031f638");
void func_0031f638(u8* p)
{
    NoTail g;
    *(void**)&((YsWindowBase*)p)->win.vt = ys_window_base_vtable;
    if (p != (u8*)-offsetof(YsWindowBase, anime)) {
        u8* q = p + offsetof(YsWindowBase, anime_count);
        u8* a = p + offsetof(YsWindowBase, anime);
    loop:
        if (a == q) goto done;
        q -= sizeof(((YsWindowBase*)0)->anime[0]);
        (**(VFn**)q)(q);
        goto loop;
    }
done:
    func_00239870((u8*)&((YsWindowBase*)p)->tail.seq);
    func_00239870((u8*)&((YsWindowBase*)p)->turnpage.cursor.seq);
    func_00239870((u8*)&((YsWindowBase*)p)->turnpage.seq);
    *(void**)&((YsWindowBase*)p)->frame.vt = yi_win_seq_vtable;
    YI__SEQUENCE__dtor_base(p + offsetof(YsWindowBase, frame));  // set_vtbl_36eb28_then_call
    YS__WINDOW__dtor_base(p);
}
}  // namespace n0031f638

// 0031f6d8 (was src/anon/batch_w68.cpp)
namespace n0031f6d8 {
typedef void (*VF)(void*);
void func_00239870(void*) asm("func_00239870");
// 001b2578: moved to src/anon/unit_001b1d20.cpp

/* ---- 0031f6d8: destructor body ---- */
extern void* ys_window_base_vtable asm("ys_window_base_vtable");
extern void* yi_win_seq_vtable asm("yi_win_seq_vtable");
void YI__SEQUENCE__dtor_base(void*) asm("YI__SEQUENCE__dtor_base");
// set_vtbl_36eb28_then_call
void YS__WINDOW__dtor_base(void*) asm("YS__WINDOW__dtor_base");
void func_00105110(void*) asm("func_00105110");
// Deleting destructor of the talk window: destroys its animation entries, tail and page-
// turn sequences and frame, unlinks it and frees it.
/*TARGET 0031f6d8*/
void YS__WINDOW_TALK__dtor_delete(u8* o) asm("YS__WINDOW_TALK__dtor_delete");
void YS__WINDOW_TALK__dtor_delete(u8* o) {
    ((YsWindowBase*)o)->win.vt_u = (u32)&ys_window_base_vtable;
    if (o + offsetof(YsWindowBase, anime)) {
        u8* p = o + offsetof(YsWindowBase, anime_count);
        u8* end = o + offsetof(YsWindowBase, anime);
    loop:
        if (end == p) goto done;
        p -= sizeof(((YsWindowBase*)0)->anime[0]);
        ((VF*)*(void**)p)[0](p);
        goto loop;
    }
done:
    func_00239870((u8*)&((YsWindowBase*)o)->tail.seq);
    func_00239870((u8*)&((YsWindowBase*)o)->turnpage.cursor.seq);
    func_00239870((u8*)&((YsWindowBase*)o)->turnpage.seq);
    *(void**)&((YsWindowBase*)o)->frame.vt = &yi_win_seq_vtable;
    YI__SEQUENCE__dtor_base(o + offsetof(YsWindowBase, frame));  // set_vtbl_36eb28_then_call
    YS__WINDOW__dtor_base(o);
    func_00105110(o);
}
}  // namespace n0031f6d8

// 0031f780 (gap; copy of 0x0031e590, was src/anon/batch_wcx.cpp)
namespace n0031f780 {
typedef void (*VFn)(void*);
extern u8 ys_window_base_vtable[] asm("ys_window_base_vtable");
extern u8 yi_win_seq_vtable[] asm("yi_win_seq_vtable");
void func_00239870(u8*) asm("func_00239870");
void YI__SEQUENCE__dtor_base(u8*) asm("YI__SEQUENCE__dtor_base");
// set_vtbl_36eb28_then_call
void YS__WINDOW__dtor_base(u8*) asm("YS__WINDOW__dtor_base");
// Destructor body of a message window (generic copy): destroys its animation entries,
// its tail, page-turn cursor and frame sequences, then runs the window base destructor.
/*TARGET 0031f780*/
void func_0031f780(u8* p) asm("func_0031f780");
void func_0031f780(u8* p)
{
    NoTail g;
    *(void**)&((YsWindowBase*)p)->win.vt = ys_window_base_vtable;
    if (p != (u8*)-offsetof(YsWindowBase, anime)) {
        u8* q = p + offsetof(YsWindowBase, anime_count);
        u8* a = p + offsetof(YsWindowBase, anime);
    loop:
        if (a == q) goto done;
        q -= sizeof(((YsWindowBase*)0)->anime[0]);
        (**(VFn**)q)(q);
        goto loop;
    }
done:
    func_00239870((u8*)&((YsWindowBase*)p)->tail.seq);
    func_00239870((u8*)&((YsWindowBase*)p)->turnpage.cursor.seq);
    func_00239870((u8*)&((YsWindowBase*)p)->turnpage.seq);
    *(void**)&((YsWindowBase*)p)->frame.vt = yi_win_seq_vtable;
    YI__SEQUENCE__dtor_base(p + offsetof(YsWindowBase, frame));  // set_vtbl_36eb28_then_call
    YS__WINDOW__dtor_base(p);
}
}  // namespace n0031f780

// 0031f820 (was src/anon/batch_wcx.cpp)
namespace n0031f820 {
typedef void (*VFn)(void*);
// 0031f820 / 0031c518: destructors (member arrays destroyed back to front)
extern u8 ys_window_base_vtable[] asm("ys_window_base_vtable");
extern u8 yi_win_seq_vtable[] asm("yi_win_seq_vtable");
void func_00239870(u8*) asm("func_00239870");
void YI__SEQUENCE__dtor_base(u8*) asm("YI__SEQUENCE__dtor_base");
// set_vtbl_36eb28_then_call
void YS__WINDOW__dtor_base(u8*) asm("YS__WINDOW__dtor_base");
void func_00105110(u8*) asm("func_00105110");
// Deleting destructor of the check (yes/no) message window: destroys its animation
// entries and sequences, runs the window base destructor and frees it.
/*TARGET 0031f820*/
void YS__WINDOW_CHECK__dtor_delete(u8* p) asm("YS__WINDOW_CHECK__dtor_delete");
void YS__WINDOW_CHECK__dtor_delete(u8* p)
{
    *(void**)&((YsWindowBase*)p)->win.vt = ys_window_base_vtable;
    if (p != (u8*)-offsetof(YsWindowBase, anime)) {
        u8* q = p + offsetof(YsWindowBase, anime_count);
        u8* a = p + offsetof(YsWindowBase, anime);
    loop1544:
        if (a == q) goto done1544;
        q -= sizeof(((YsWindowBase*)0)->anime[0]);
        (**(VFn**)q)(q);
        goto loop1544;
    }
done1544:
    func_00239870((u8*)&((YsWindowBase*)p)->tail.seq);
    func_00239870((u8*)&((YsWindowBase*)p)->turnpage.cursor.seq);
    func_00239870((u8*)&((YsWindowBase*)p)->turnpage.seq);
    *(void**)&((YsWindowBase*)p)->frame.vt = yi_win_seq_vtable;
    YI__SEQUENCE__dtor_base(p + offsetof(YsWindowBase, frame));  // set_vtbl_36eb28_then_call
    YS__WINDOW__dtor_base(p);
    func_00105110(p);
}
}  // namespace n0031f820

// 0031f8c8 (gap)
namespace n0031f8c8 {
/*TARGET 0031f8c8*/
void func_0031f8c8(u8* p) asm("func_0031f8c8");
void func_0031f8c8(u8* p) { ((Word70Obj*)p)->field_70 = 3; }
}  // namespace n0031f8c8

// 0031f8d8 (gap; copy of 0x00105a10, was src/common/unit_0031f8d8.cpp)
namespace n0031f8d8 {
/*TARGET 0031f8d8*/
void func_0031f8d8(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031f8d8");
void func_0031f8d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0031f8d8

// 0031f8e0 (gap; copy of 0x00105a10, was src/common/unit_0031f8e0.cpp)
namespace n0031f8e0 {
/*TARGET 0031f8e0*/
void func_0031f8e0(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031f8e0");
void func_0031f8e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0031f8e0

// 0031f8e8 (gap; copy of 0x00105a10, was src/common/unit_0031f8e8.cpp)
namespace n0031f8e8 {
/*TARGET 0031f8e8*/
void func_0031f8e8(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031f8e8");
void func_0031f8e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0031f8e8

// 0031f8f0 (gap; copy of 0x00105a10, was src/common/unit_0031f8f0.cpp)
namespace n0031f8f0 {
/*TARGET 0031f8f0*/
void func_0031f8f0(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031f8f0");
void func_0031f8f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0031f8f0

// 0031f8f8 (gap; copy of 0x00105a10, was src/common/unit_0031f8f8.cpp)
namespace n0031f8f8 {
/*TARGET 0031f8f8*/
void func_0031f8f8(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031f8f8");
void func_0031f8f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0031f8f8

// 0031f900 (gap; copy of 0x00105a10, was src/common/unit_0031f900.cpp)
namespace n0031f900 {
/*TARGET 0031f900*/
void func_0031f900(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031f900");
void func_0031f900(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0031f900

// 0031f908 (gap; copy of 0x00105a10, was src/common/unit_0031f908.cpp)
namespace n0031f908 {
/*TARGET 0031f908*/
void func_0031f908(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031f908");
void func_0031f908(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0031f908

// 0031f910 (was src/anon/tiny_auto80.cpp)
namespace n0031f910 {
/*TARGET 0031f910*/
void YS__WINDOW_OBJ2D__destroy(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z25YS__WINDOW_OBJ2D__destroyjjjj");
void YS__WINDOW_OBJ2D__destroy(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r14, r15;
    if (r4 != 0u) {
        r15 = *(u32*)((u32)r4 + (s32)(0));
        r14 = *(u32*)((u32)r15 + (s32)(16));
        ((void(*)(u32,u32,u32,u32))(u32)r14)(r4, r5, r6, r7);
    }
}
}  // namespace n0031f910

// 0031f940 (was src/anon/batch_w11.cpp)
namespace n0031f940 {
// 0x001da278: definition moved into src/anon/unit_001d9d00.cpp

typedef void (*VFn)(void*);
/*TARGET 0031f940*/
void YS__WINDOW_OBJ2D__draw(YsWindowObj2d* p) asm("YS__WINDOW_OBJ2D__draw");
void YS__WINDOW_OBJ2D__draw(YsWindowObj2d* p) {
    void* o = *(void**)&p->child;
    (*(VFn*)((*(u8**)o) + 16))(o);
}
}  // namespace n0031f940

// 0031f968 (was src/anon/auto80_199_queue.cpp)
namespace n0031f968 {
// Window 2D object destructor: destroys its child object first.
/*TARGET 0031f968*/
void YS__WINDOW_OBJ2D__dtor(u32 self) asm("_Z22YS__WINDOW_OBJ2D__dtorj");
void YS__WINDOW_OBJ2D__dtor(u32 self) {
    *(u32*)self = addr_D_00350c30();
    u32 s16 = self;

    u32 p = ((YsWindowObj2d*)self)->child;
    if (p != 0) {
        Fn_0031f968 fn = (Fn_0031f968)((WinChild*)p)->vt->dtor;
        fn(p);
    }

    *(u32*)s16 = addr_D_00347f98();
}
}  // namespace n0031f968

// 0031f9c0 (was src/anon/auto80_199_queue.cpp)
namespace n0031f9c0 {
// Window 2D object deleting destructor: deletes its child object and frees it.
/*TARGET 0031f9c0*/
void YS__WINDOW_OBJ2D__dtor_delete(u32 self) asm("_Z29YS__WINDOW_OBJ2D__dtor_deletej");
void YS__WINDOW_OBJ2D__dtor_delete(u32 self) {
    *(u32*)self = addr_D_00350c30();
    u32 s16 = self;

    u32 p = ((YsWindowObj2d*)self)->child;
    if (p != 0) {
        Fn_0031f9c0 fn = (Fn_0031f9c0)((WinChild*)p)->vt->dtor;
        fn(p);
    }

    *(u32*)s16 = addr_D_00347f98();
    func_00105110(s16);
}
}  // namespace n0031f9c0

// 0031fa18 (was src/anon/batch_wcx.cpp)
namespace n0031fa18 {
typedef void (*VFn)(void*);
extern u8 ys_window_base_vtable[] asm("ys_window_base_vtable");
extern u8 yi_win_seq_vtable[] asm("yi_win_seq_vtable");
void func_00239870(u8*) asm("func_00239870");
void YI__SEQUENCE__dtor_base(u8*) asm("YI__SEQUENCE__dtor_base");
// set_vtbl_36eb28_then_call
void YS__WINDOW__dtor_base(u8*) asm("YS__WINDOW__dtor_base");
void func_00105110(u8*) asm("func_00105110");
/*TARGET 0031fa18*/
// same shape as 0031f820
void YS__WINDOW_BASE__dtor_delete(u8* p) asm("YS__WINDOW_BASE__dtor_delete");
// same shape as 0031f820
void YS__WINDOW_BASE__dtor_delete(u8* p)
{
    *(void**)&((YsWindowBase*)p)->win.vt = ys_window_base_vtable;
    if (p != (u8*)-offsetof(YsWindowBase, anime)) {
        u8* q = p + offsetof(YsWindowBase, anime_count);
        u8* a = p + offsetof(YsWindowBase, anime);
    loop:
        if (a == q) goto done;
        q -= sizeof(((YsWindowBase*)0)->anime[0]);
        (**(VFn**)q)(q);
        goto loop;
    }
done:
    func_00239870((u8*)&((YsWindowBase*)p)->tail.seq);
    func_00239870((u8*)&((YsWindowBase*)p)->turnpage.cursor.seq);
    func_00239870((u8*)&((YsWindowBase*)p)->turnpage.seq);
    *(void**)&((YsWindowBase*)p)->frame.vt = yi_win_seq_vtable;
    YI__SEQUENCE__dtor_base(p + offsetof(YsWindowBase, frame));  // set_vtbl_36eb28_then_call
    YS__WINDOW__dtor_base(p);
    func_00105110(p);
}
}  // namespace n0031fa18

// 0031fac0 (gap; copy of 0x0031e590, was src/anon/batch_wcx.cpp)
namespace n0031fac0 {
typedef void (*VFn)(void*);
extern u8 ys_window_base_vtable[] asm("ys_window_base_vtable");
extern u8 yi_win_seq_vtable[] asm("yi_win_seq_vtable");
void func_00239870(u8*) asm("func_00239870");
void YI__SEQUENCE__dtor_base(u8*) asm("YI__SEQUENCE__dtor_base");
// set_vtbl_36eb28_then_call
void YS__WINDOW__dtor_base(u8*) asm("YS__WINDOW__dtor_base");
// Destructor body of a message window (generic copy): destroys its animation entries,
// its tail, page-turn cursor and frame sequences, then runs the window base destructor.
/*TARGET 0031fac0*/
void func_0031fac0(u8* p) asm("func_0031fac0");
void func_0031fac0(u8* p)
{
    NoTail g;
    *(void**)&((YsWindowBase*)p)->win.vt = ys_window_base_vtable;
    if (p != (u8*)-offsetof(YsWindowBase, anime)) {
        u8* q = p + offsetof(YsWindowBase, anime_count);
        u8* a = p + offsetof(YsWindowBase, anime);
    loop:
        if (a == q) goto done;
        q -= sizeof(((YsWindowBase*)0)->anime[0]);
        (**(VFn**)q)(q);
        goto loop;
    }
done:
    func_00239870((u8*)&((YsWindowBase*)p)->tail.seq);
    func_00239870((u8*)&((YsWindowBase*)p)->turnpage.cursor.seq);
    func_00239870((u8*)&((YsWindowBase*)p)->turnpage.seq);
    *(void**)&((YsWindowBase*)p)->frame.vt = yi_win_seq_vtable;
    YI__SEQUENCE__dtor_base(p + offsetof(YsWindowBase, frame));  // set_vtbl_36eb28_then_call
    YS__WINDOW__dtor_base(p);
}
}  // namespace n0031fac0

// 0031fb60 (was src/anon/tiny_wrappers_more.cpp)
namespace n0031fb60 {
u32 YS__CURSOR__set_pos(u32, u32, u32, u32) asm("_Z19YS__CURSOR__set_posjjjj");
/*TARGET 0031fb60*/
u32 YS__WINDOW_BASE__set_select(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27YS__WINDOW_BASE__set_selectjjjj");
u32 YS__WINDOW_BASE__set_select(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__CURSOR__set_pos((a0 + offsetof(YsWindowBase, turnpage.cursor)), a1, a2, a3);
}
}  // namespace n0031fb60

// 0031fb78 (was src/anon/tiny_wrappers_more.cpp)
namespace n0031fb78 {
u32 YS__WINDOW_BASE__set_tail(u32, u32, u32, u32) asm("_Z25YS__WINDOW_BASE__set_tailjjjj");
/*TARGET 0031fb78*/
u32 ys_window_set_tail(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18ys_window_set_tailjjjj");
u32 ys_window_set_tail(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__WINDOW_BASE__set_tail((a0 + offsetof(YsWindowBase, tail)), a1, a2, a3);
}
}  // namespace n0031fb78

// 0031fb90 (was src/anon/batch_w83.cpp)
namespace n0031fb90 {
void func_00105110(void*) asm("func_00105110");
struct E344 { virtual void f0(); u8 pad[340]; };
void func_00239870(void*) asm("func_00239870");
extern u32 ys_window_tutorial_vtable[] asm("ys_window_tutorial_vtable");
extern u32 ys_window_base_vtable[] asm("ys_window_base_vtable");
extern u32 yi_win_seq_vtable[] asm("yi_win_seq_vtable");
void YI__SEQUENCE__dtor_base(void*) asm("YI__SEQUENCE__dtor_base");
// set_vtbl_36eb28_then_call
void YS__WINDOW__dtor_base(void*) asm("YS__WINDOW__dtor_base");
/*TARGET 0031fb90*/
// Deleting destructor.
void YS__WINDOW_TUTORIAL__dtor_delete(u8* p) asm("YS__WINDOW_TUTORIAL__dtor_delete");
// Deleting destructor.
void YS__WINDOW_TUTORIAL__dtor_delete(u8* p) {
    ((YsWindowBase*)p)->win.vt_u = (u32)ys_window_tutorial_vtable;
    if (p + offsetof(YsWindowTutorial, items)) {
        E344* e = (E344*)(p + sizeof(YsWindowTutorial));
        for (;;) {
            if ((E344*)(p + offsetof(YsWindowTutorial, items)) == e) break;
            --e;
            e->f0();
        }
    }
    func_00239870((u8*)&((YsWindowTutorial*)p)->part.seq);
    ((YsWindowBase*)p)->win.vt_u = (u32)ys_window_base_vtable;
    if (p + offsetof(YsWindowBase, anime)) {
        E344* e = (E344*)(p + offsetof(YsWindowBase, anime_count));
        for (;;) {
            if ((E344*)(p + offsetof(YsWindowBase, anime)) == e) break;
            --e;
            e->f0();
        }
    }
    func_00239870((u8*)&((YsWindowBase*)p)->tail.seq);
    func_00239870((u8*)&((YsWindowBase*)p)->turnpage.cursor.seq);
    func_00239870((u8*)&((YsWindowBase*)p)->turnpage.seq);
    ((YsWindowBase*)p)->frame.vt = (u32)yi_win_seq_vtable;
    YI__SEQUENCE__dtor_base(p + offsetof(YsWindowBase, frame));  // set_vtbl_36eb28_then_call
    YS__WINDOW__dtor_base(p);
    func_00105110(p);
}
}  // namespace n0031fb90

// 0031fc78 (was src/anon/batch_w84.cpp)
namespace n0031fc78 {
typedef void (*VFn)(void*);
// Destructor: virtual-destroy two 4-element member arrays, then members and base.
struct E344 { VFn* vt; u8 pad[340]; };
extern void* ys_window_tutorial_vtable[] asm("ys_window_tutorial_vtable");
extern void* ys_window_base_vtable[] asm("ys_window_base_vtable");
extern void* yi_win_seq_vtable[] asm("yi_win_seq_vtable");
void func_00239870(void*) asm("func_00239870");
void YI__SEQUENCE__dtor_base(void*) asm("YI__SEQUENCE__dtor_base");
// set_vtbl_36eb28_then_call
void YS__WINDOW__dtor_base(void*) asm("YS__WINDOW__dtor_base");
// Full destructor of the tutorial window: tears down the page-turn sequence, frame and
// parts, then the base window.
/*TARGET 0031fc78*/
void YS__WINDOW_TUTORIAL__dtor_complete(u8* p) asm("YS__WINDOW_TUTORIAL__dtor_complete");
void YS__WINDOW_TUTORIAL__dtor_complete(u8* p) {
    NoTail nt;
    *(void**)&((YsWindowBase*)p)->win.vt = ys_window_tutorial_vtable;
    if (p + offsetof(YsWindowTutorial, items) != 0) {
        E344* q = (E344*)(p + sizeof(YsWindowTutorial));
        E344* b = (E344*)(p + offsetof(YsWindowTutorial, items));
        while (1) {
            if (b == q) break;
            --q;
            q->vt[0](q);
        }
    }
    func_00239870((u8*)&((YsWindowTutorial*)p)->part.seq);
    *(void**)&((YsWindowBase*)p)->win.vt = ys_window_base_vtable;
    if (p + offsetof(YsWindowBase, anime) != 0) {
        E344* q = (E344*)(p + offsetof(YsWindowBase, anime_count));
        E344* b = (E344*)(p + offsetof(YsWindowBase, anime));
        while (1) {
            if (b == q) break;
            --q;
            q->vt[0](q);
        }
    }
    func_00239870((u8*)&((YsWindowBase*)p)->tail.seq);
    func_00239870((u8*)&((YsWindowBase*)p)->turnpage.cursor.seq);
    func_00239870((u8*)&((YsWindowBase*)p)->turnpage.seq);
    *(void**)&((YsWindowBase*)p)->frame.vt = yi_win_seq_vtable;
    YI__SEQUENCE__dtor_base(p + offsetof(YsWindowBase, frame));  // set_vtbl_36eb28_then_call
    YS__WINDOW__dtor_base(p);
}
}  // namespace n0031fc78

// 0031fd60 (was src/anon/tiny_wrappers_more.cpp)
namespace n0031fd60 {
u32 ys_window_tutorial_part_set(u32, u32, u32, u32) asm("_Z27ys_window_tutorial_part_setjjjj");
/*TARGET 0031fd60*/
u32 ys_window_set_tutorial_part(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27ys_window_set_tutorial_partjjjj");
u32 ys_window_set_tutorial_part(u32 a0, u32 a1, u32 a2, u32 a3) {
    return ys_window_tutorial_part_set((a0 + offsetof(YsWindowTutorial, part)), a1, a2, a3);
}
}  // namespace n0031fd60

// 0031fd78 (was src/anon/batch_w23.cpp)
namespace n0031fd78 {
// 0x002fb900: definition moved into src/newlib/libm/sf_copysign.c

void YS__WINDOW_BASE__page_end(void*) asm("YS__WINDOW_BASE__page_end");
/*TARGET 0031fd78*/
void YS__WINDOW_SYSTEM_TUTORIAL__page_end(void* p) asm("YS__WINDOW_SYSTEM_TUTORIAL__page_end");
void YS__WINDOW_SYSTEM_TUTORIAL__page_end(void* p) {
    YS__WINDOW_BASE__page_end(p);
    (*(void (**)(void*))((*(u8**)p) + 32))(p);
}
}  // namespace n0031fd78

// 0031fdb0 (was src/anon/batch_w1671.cpp)
namespace n0031fdb0 {
// 00158f40: moved to src/harata/libdk/bookcamera.cpp

struct LNode_w1671 { u8 pad[0x7c]; LNode_w1671* next; };
struct LList_w1671 { LNode_w1671* head; LNode_w1671* tail; };
// Inserts a node into a single-linked list after `after` (at the head when 0).
/*TARGET 0031fdb0*/
void slist_insert_after(LList_w1671* l, LNode_w1671* after, LNode_w1671* n) asm("slist_insert_after");
void slist_insert_after(LList_w1671* l, LNode_w1671* after, LNode_w1671* n) {
    if (after == 0) {
        LNode_w1671* h = l->head;
        if (h == 0) { l->tail = n; l->head = n; n->next = 0; return; }
        n->next = h; l->head = n; return;
    }
    if (after == l->tail) { after->next = n; n->next = 0; l->tail = n; return; }
    n->next = after->next; after->next = n;
}
}  // namespace n0031fdb0

// 0031fe00 (was src/anon/auto200_999.cpp)
namespace n0031fe00 {
#define UNLINK_BODY(link_offset)                                               \
    u32 t7 = ((YsList2 *)a0)->head;                                            \
    u32 t5;                                                                    \
    if (a1 == t7) {                                                            \
        u32 t7n = *(u32 *)(a1 + (link_offset));                                \
        t5 = 0;                                                                \
        ((YsList2 *)a0)->head = t7n;                                           \
    } else {                                                                   \
        u32 t6 = *(u32 *)(t7 + (link_offset));                                 \
        if (t6 != a1) {                                                        \
            do {                                                               \
                u32 t7x = *(u32 *)(t6 + (link_offset));                        \
                t5 = t6;                                                       \
                if (t7x == a1) {                                               \
                    break;                                                     \
                }                                                              \
                t6 = t7x;                                                      \
            } while (1);                                                       \
        } else {                                                               \
            t5 = t7;                                                           \
        }                                                                      \
        u32 t7n = *(u32 *)(a1 + (link_offset));                                \
        *(u32 *)(t5 + (link_offset)) = t7n;                                    \
    }                                                                          \
    u32 t7c = ((YsList2 *)a0)->tail;                                           \
    if (a1 == t7c) {                                                           \
        ((YsList2 *)a0)->tail = t5;                                            \
    }                                                                          \
    *(u32 *)(a1 + (link_offset)) = 0;
/*TARGET 0031fe00*/
// 0031f298: LIST<YS::MAGIC>::Remove, now made by gcc in src/yasui/libys/magiclist.cpp
void list_unlink_off124(u32 a0, u32 a1) asm("_Z18list_unlink_off124jj");
// 0031f298: LIST<YS::MAGIC>::Remove, now made by gcc in src/yasui/libys/magiclist.cpp
void list_unlink_off124(u32 a0, u32 a1) { UNLINK_BODY(124) }
}  // namespace n0031fe00

// 0031fe60 (gap; copy of 0x003200f0, was src/anon/tiny_auto80_fptr4.cpp)
namespace n0031fe60 {
u32 func_0031fec0(u32, u32, u32, u32) asm("func_0031fec0");
extern u8 ys_pierrot_vtable asm("ys_pierrot_vtable");
/*TARGET 0031fe60*/
u32 func_0031fe60(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031fe60");
u32 func_0031fe60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&ys_pierrot_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_0031fec0)(u32, u32, u32, u32) = func_0031fec0;
    r2 = fp_call4_0031fec0(r4, r5, r6, r7);
    return r2;
}
}  // namespace n0031fe60

// 0031fe88 (was src/anon/batch_w11.cpp)
namespace n0031fe88 {
void func_00105110(void*) asm("func_00105110");
extern u32 ys_pierrot_vtable asm("ys_pierrot_vtable");
void func_0031fec0(void*) asm("func_0031fec0");
/*TARGET 0031fe88*/
void func_0031fe88(void** p) asm("func_0031fe88");
void func_0031fe88(void** p) {
    *p = &ys_pierrot_vtable;
    func_0031fec0(p);
    func_00105110(p);
}
}  // namespace n0031fe88

// 0031fec0 (was src/anon/auto80_199_queue.cpp)
namespace n0031fec0 {
// Deleting destructor of a battle object (linkonce copy): destroys its attack, sound
// effect and voice members.
/*TARGET 0031fec0*/
void func_0031fec0(u32 self) asm("_Z13func_0031fec0j");
void func_0031fec0(u32 self) {
    u32 seOwner = self;
    ((SeOwner*)seOwner)->vt = addr_D_0034ee08();
    YS__OBJ_ATTACK__clear(seOwner + offsetof(SeOwner, attack_slots));  // array8_free_slots
    YS__ATTACK_CHECK__dtor(seOwner + offsetof(SeOwner, field_a50));

    ((SeOwner*)seOwner)->vt = addr_D_003503e0();
    if (seOwner != (u32)-offsetof(SeOwner, se_nodes)) {
        u32 node = seOwner + offsetof(SeOwner, se_nodes[2]);
        u32 firstNode = seOwner + offsetof(SeOwner, se_nodes);
        do {
            if (firstNode == node) {
                break;
            }
            node -= 12;
            YS__SINGLETON_SE__dtor(node);  // list_free_nodes
        } while (1);
    }

    ((SeOwner*)seOwner)->voice_vt = addr_D_00350e48();
    YS__VOICE__dtor_base(seOwner + offsetof(SeOwner, voice_vt));
    YS__OBJ__dtor_base(seOwner);
    u32 t = seOwner;
    (void)t;
}
}  // namespace n0031fec0

// 0031ff60 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n0031ff60 {
u32 func_0031ffc0(u32, u32, u32, u32) asm("_Z13func_0031ffc0jjjj");
extern u8 ys_enemybase_vtable asm("ys_enemybase_vtable");
/*TARGET 0031ff60*/
u32 func_0031ff60(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0031ff60jjjj");
u32 func_0031ff60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&ys_enemybase_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_0031ffc0)(u32, u32, u32, u32) = func_0031ffc0;
    r2 = fp_call4_0031ffc0(r4, r5, r6, r7);
    return r2;
}
}  // namespace n0031ff60

// 0031ff88 (was src/anon/batch_w12.cpp)
namespace n0031ff88 {
void func_00105110(void*) asm("func_00105110");
void func_0031ffc0(void*) asm("func_0031ffc0");
extern u8 ys_enemybase_vtable asm("ys_enemybase_vtable");
/*TARGET 0031ff88*/
// Deleting destructor: reset vtable, run base dtor, free.
void func_0031ff88(void** p) asm("func_0031ff88");
// Deleting destructor: reset vtable, run base dtor, free.
void func_0031ff88(void** p) {
    *p = &ys_enemybase_vtable;
    func_0031ffc0(p);
    func_00105110(p);
}
}  // namespace n0031ff88

// 0031ffc0 (was src/anon/auto80_199_queue.cpp)
namespace n0031ffc0 {
// Destructor of a battle object (linkonce copy): destroys its attack, sound effect and
// voice members, then the base object.
/*TARGET 0031ffc0*/
void func_0031ffc0(u32 self) asm("_Z13func_0031ffc0j");
void func_0031ffc0(u32 self) {
    u32 seOwner = self;
    ((SeOwner*)seOwner)->vt = addr_D_0034ee08();
    YS__OBJ_ATTACK__clear(seOwner + offsetof(SeOwner, attack_slots));  // array8_free_slots
    YS__ATTACK_CHECK__dtor(seOwner + offsetof(SeOwner, field_a50));

    ((SeOwner*)seOwner)->vt = addr_D_003503e0();
    if (seOwner != (u32)-offsetof(SeOwner, se_nodes)) {
        u32 node = seOwner + offsetof(SeOwner, se_nodes[2]);
        u32 firstNode = seOwner + offsetof(SeOwner, se_nodes);
        do {
            if (firstNode == node) {
                break;
            }
            node -= 12;
            YS__SINGLETON_SE__dtor(node);  // list_free_nodes
        } while (1);
    }

    YS__VOICE_EE__dtor(seOwner + offsetof(SeOwner, voice_vt));
    YS__OBJ__dtor_base(seOwner);
    u32 t = seOwner;
    (void)t;
}
}  // namespace n0031ffc0

// 00320050 (was src/anon/batch_w13.cpp)
namespace n00320050 {
// set_vtbl_347940
void func_00106420(void*) asm("func_00106420");
void YS__VOICE__dtor_base(void*) asm("YS__VOICE__dtor_base");
extern void (*yi_mcard_command_table[])(void) asm("yi_mcard_command_table");
extern u8 ys_voice_iop_vtable asm("ys_voice_iop_vtable");
/*TARGET 00320050*/
void YS__VOICE_IOP__dtor_delete(void** p) asm("YS__VOICE_IOP__dtor_delete");
void YS__VOICE_IOP__dtor_delete(void** p) {
    *p = &ys_voice_iop_vtable;
    YS__VOICE__dtor_base(p);
    func_00106420(p);
}
}  // namespace n00320050

// 00320088 (gap; copy of 0x00320050, was src/anon/batch_w13.cpp)
namespace n00320088 {
// set_vtbl_347940
void func_00106420(void*) asm("func_00106420");
void YS__VOICE__dtor_base(void*) asm("YS__VOICE__dtor_base");
extern void (*yi_mcard_command_table[])(void) asm("yi_mcard_command_table");
extern u8 ys_voice_ee_vtable asm("ys_voice_ee_vtable");
/*TARGET 00320088*/
void func_00320088(void** p) asm("func_00320088");
void func_00320088(void** p) {
    *p = &ys_voice_ee_vtable;
    YS__VOICE__dtor_base(p);
    func_00106420(p);
}
}  // namespace n00320088

// 003200c0 (was src/anon/tiny_auto80_queue.cpp)
namespace n003200c0 {
// Fills a 16-entry free index list and sets its count to 16.
/*TARGET 003200c0*/
void index_pool_init16(u32* a0) asm("_Z17index_pool_init16Pj");
void index_pool_init16(u32* a0) {
    s32 index = 0;
    u32* slot = (u32*)((u8*)a0 + 640);
    while (1) {
        *slot = (u32)index;
        index += 1;
        if (index >= 16) {
            break;
        }
        slot += 1;
    }
    a0[704 / 4] = 16;
}
}  // namespace n003200c0

// 003200f0 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n003200f0 {
u32 func_0031fec0(u32, u32, u32, u32) asm("_Z13func_0031fec0jjjj");
extern u8 ys_pierrot_vtable asm("ys_pierrot_vtable");
/*TARGET 003200f0*/
u32 YS__ZAKO__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z14YS__ZAKO__dtorjjjj");
u32 YS__ZAKO__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&ys_pierrot_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_0031fec0)(u32, u32, u32, u32) = func_0031fec0;
    r2 = fp_call4_0031fec0(r4, r5, r6, r7);
    return r2;
}
}  // namespace n003200f0

// 00320118 (was src/anon/batch_w14.cpp)
namespace n00320118 {
void func_00105110(void*) asm("func_00105110");
void func_0031fec0(void*) asm("func_0031fec0");
extern u8 ys_pierrot_vtable[] asm("ys_pierrot_vtable");
/*TARGET 00320118*/
void YS__ZAKO__dtor_delete(u8* p) asm("YS__ZAKO__dtor_delete");
void YS__ZAKO__dtor_delete(u8* p) {
    *(u8**)p = ys_pierrot_vtable;
    func_0031fec0(p);
    func_00105110(p);
}
}  // namespace n00320118

// 00320150 (gap; copy of 0x002cff98, was src/anon/unit_002cf260.cpp)
namespace n00320150 {
void YS__OBJ_ATTACK__clear(void*) asm("YS__OBJ_ATTACK__clear");
// array8_free_slots
void YS__ATTACK_CHECK__dtor(void*) asm("YS__ATTACK_CHECK__dtor");
u8 big_obj_dtor(void*) asm("big_obj_dtor");
extern u8 ys_btlobj_vtable[] asm("ys_btlobj_vtable");
/*TARGET 00320150*/
// 0x002beea8: definition moved into src/anon/unit_002bebd0.cpp

u8 func_00320150(u8* o) asm("func_00320150");
/*TARGET 00320150*/
// 0x002beea8: definition moved into src/anon/unit_002bebd0.cpp

u8 func_00320150(u8* o) asm("func_00320150");
// 0x002beea8: definition moved into src/anon/unit_002bebd0.cpp

u8 func_00320150(u8* o) {
    *(u8**)&((SeOwner*)o)->vt = ys_btlobj_vtable;
    YS__OBJ_ATTACK__clear(o + offsetof(SeOwner, attack_slots));  // array8_free_slots
    YS__ATTACK_CHECK__dtor(o + offsetof(SeOwner, field_a50));
    return big_obj_dtor(o);  // big_obj_dtor
}
}  // namespace n00320150

// 00320198 (was src/anon/batch_w28.cpp)
namespace n00320198 {
void YS__OBJ_ATTACK__clear(void*) asm("YS__OBJ_ATTACK__clear");
// array8_free_slots
void YS__ATTACK_CHECK__dtor(void*) asm("YS__ATTACK_CHECK__dtor");
void big_obj_dtor(void*) asm("big_obj_dtor");
// big_obj_dtor
void func_00105110(void*) asm("func_00105110");
extern u8 ys_btlobj_vtable[] asm("ys_btlobj_vtable");
/*TARGET 00320198*/
void func_00320198(u8* p) asm("func_00320198");
void func_00320198(u8* p) {
    *(void**)&((SeOwner*)p)->vt = ys_btlobj_vtable;
    YS__OBJ_ATTACK__clear(p + offsetof(SeOwner, attack_slots));  // array8_free_slots
    YS__ATTACK_CHECK__dtor(p + offsetof(SeOwner, field_a50));
    big_obj_dtor(p);  // big_obj_dtor
    func_00105110(p);
}
}  // namespace n00320198

// 003201e0 (gap; copy of 0x00105a10, was src/common/unit_003201e0.cpp)
namespace n003201e0 {
/*TARGET 003201e0*/
void func_003201e0(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_003201e0");
void func_003201e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n003201e0

// 003201e8 (was src/anon/auto200_999.cpp)
namespace n003201e8 {
#define UNLINK_BODY(link_offset)                                               \
    u32 t7 = ((YsList2 *)a0)->head;                                            \
    u32 t5;                                                                    \
    if (a1 == t7) {                                                            \
        u32 t7n = *(u32 *)(a1 + (link_offset));                                \
        t5 = 0;                                                                \
        ((YsList2 *)a0)->head = t7n;                                           \
    } else {                                                                   \
        u32 t6 = *(u32 *)(t7 + (link_offset));                                 \
        if (t6 != a1) {                                                        \
            do {                                                               \
                u32 t7x = *(u32 *)(t6 + (link_offset));                        \
                t5 = t6;                                                       \
                if (t7x == a1) {                                               \
                    break;                                                     \
                }                                                              \
                t6 = t7x;                                                      \
            } while (1);                                                       \
        } else {                                                               \
            t5 = t7;                                                           \
        }                                                                      \
        u32 t7n = *(u32 *)(a1 + (link_offset));                                \
        *(u32 *)(t5 + (link_offset)) = t7n;                                    \
    }                                                                          \
    u32 t7c = ((YsList2 *)a0)->tail;                                           \
    if (a1 == t7c) {                                                           \
        ((YsList2 *)a0)->tail = t5;                                            \
    }                                                                          \
    *(u32 *)(a1 + (link_offset)) = 0;
/*TARGET 003201e8*/
void list_unlink_off24(u32 a0, u32 a1) asm("_Z17list_unlink_off24jj");
void list_unlink_off24(u32 a0, u32 a1) { UNLINK_BODY(24) }
}  // namespace n003201e8

// 00320248 (gap; copy of 0x002cff98, was src/anon/unit_002cf260.cpp)
namespace n00320248 {
void YS__OBJ_ATTACK__clear(void*) asm("YS__OBJ_ATTACK__clear");
// array8_free_slots
void YS__ATTACK_CHECK__dtor(void*) asm("YS__ATTACK_CHECK__dtor");
u8 big_obj_dtor(void*) asm("big_obj_dtor");
extern u8 ys_btlobj_vtable[] asm("ys_btlobj_vtable");
/*TARGET 00320248*/
// 0x002beea8: definition moved into src/anon/unit_002bebd0.cpp

u8 func_00320248(u8* o) asm("func_00320248");
/*TARGET 00320248*/
// 0x002beea8: definition moved into src/anon/unit_002bebd0.cpp

u8 func_00320248(u8* o) asm("func_00320248");
// 0x002beea8: definition moved into src/anon/unit_002bebd0.cpp

u8 func_00320248(u8* o) {
    *(u8**)&((SeOwner*)o)->vt = ys_btlobj_vtable;
    YS__OBJ_ATTACK__clear(o + offsetof(SeOwner, attack_slots));  // array8_free_slots
    YS__ATTACK_CHECK__dtor(o + offsetof(SeOwner, field_a50));
    return big_obj_dtor(o);  // big_obj_dtor
}
}  // namespace n00320248

// 00320290 (was src/anon/batch_w29.cpp)
namespace n00320290 {
void YS__OBJ_ATTACK__clear(void*) asm("YS__OBJ_ATTACK__clear");
// array8_free_slots
void YS__ATTACK_CHECK__dtor(void*) asm("YS__ATTACK_CHECK__dtor");
void big_obj_dtor(void*) asm("big_obj_dtor");
// big_obj_dtor
void func_00105110(void*) asm("func_00105110");
extern u8 ys_btlobj_vtable[] asm("ys_btlobj_vtable");
/*TARGET 00320290*/
// 0x00314190: definition moved into src/libgcc/_div_df.c

void YS__BTLNPC__dtor_delete(u8* p) asm("YS__BTLNPC__dtor_delete");
// 0x00314190: definition moved into src/libgcc/_div_df.c

void YS__BTLNPC__dtor_delete(u8* p) {
    *(void**)&((SeOwner*)p)->vt = ys_btlobj_vtable;
    YS__OBJ_ATTACK__clear(p + offsetof(SeOwner, attack_slots));  // array8_free_slots
    YS__ATTACK_CHECK__dtor(p + offsetof(SeOwner, field_a50));
    big_obj_dtor(p);  // big_obj_dtor
    func_00105110(p);
}
}  // namespace n00320290

// 003202d8 (was src/anon/auto80_199_queue.cpp)
namespace n003202d8 {
// Destructor of the Pierrot object: destroys its attack, sound effect and voice members,
// then the base object.
/*TARGET 003202d8*/
void YS__PIERROT__dtor(u32 self) asm("_Z17YS__PIERROT__dtorj");
void YS__PIERROT__dtor(u32 self) {
    u32 seOwner = self;
    ((SeOwner*)seOwner)->vt = addr_D_0034ee08();
    YS__OBJ_ATTACK__clear(seOwner + offsetof(SeOwner, attack_slots));  // array8_free_slots
    YS__ATTACK_CHECK__dtor(seOwner + offsetof(SeOwner, field_a50));

    ((SeOwner*)seOwner)->vt = addr_D_003503e0();
    if (seOwner != (u32)-offsetof(SeOwner, se_nodes)) {
        u32 node = seOwner + offsetof(SeOwner, se_nodes[2]);
        u32 firstNode = seOwner + offsetof(SeOwner, se_nodes);
        do {
            if (firstNode == node) {
                break;
            }
            node -= 12;
            YS__SINGLETON_SE__dtor(node);  // list_free_nodes
        } while (1);
    }

    YS__VOICE_EE__dtor(seOwner + offsetof(SeOwner, voice_vt));
    YS__OBJ__dtor_base(seOwner);
    u32 t = seOwner;
    (void)t;
}
}  // namespace n003202d8

// 00320368 (was src/anon/auto80_199_queue.cpp)
namespace n00320368 {
// Deleting destructor of the Pierrot object: destroys its attack, sound effect and voice
// members.
/*TARGET 00320368*/
void YS__PIERROT__dtor_delete(u32 self) asm("_Z24YS__PIERROT__dtor_deletej");
void YS__PIERROT__dtor_delete(u32 self) {
    u32 seOwner = self;
    ((SeOwner*)seOwner)->vt = addr_D_0034ee08();
    YS__OBJ_ATTACK__clear(seOwner + offsetof(SeOwner, attack_slots));  // array8_free_slots
    YS__ATTACK_CHECK__dtor(seOwner + offsetof(SeOwner, field_a50));

    ((SeOwner*)seOwner)->vt = addr_D_003503e0();
    if (seOwner != (u32)-offsetof(SeOwner, se_nodes)) {
        u32 node = seOwner + offsetof(SeOwner, se_nodes[2]);
        u32 firstNode = seOwner + offsetof(SeOwner, se_nodes);
        do {
            if (firstNode == node) {
                break;
            }
            node -= 12;
            YS__SINGLETON_SE__dtor(node);  // list_free_nodes
        } while (1);
    }

    YS__VOICE_EE__dtor(seOwner + offsetof(SeOwner, voice_vt));
    YS__OBJ__dtor_base(seOwner);
    u32 t = seOwner;
    (void)t;
    func_00105110(seOwner);
}
}  // namespace n00320368

// 00320400 (was src/anon/tiny.cpp)
namespace n00320400 {
/*TARGET 00320400*/
void func_00320400(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00320400jjjj");
void func_00320400(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    *(u32*)((u32)a0 + (0)) = 0;
}
}  // namespace n00320400

// 00320408 (gap)
namespace n00320408 {
/*TARGET 00320408*/
u32 func_00320408(u32 a, u16* b) asm("func_00320408");
u32 func_00320408(u32 a, u16* b) { a -= *b; return a; }
}  // namespace n00320408

// 00320418 (was src/anon/tiny_auto80_queue.cpp)
namespace n00320418 {
// Fills an 8-entry free index list and sets its count to 8.
/*TARGET 00320418*/
void index_pool_init8(u32* a0) asm("_Z16index_pool_init8Pj");
void index_pool_init8(u32* a0) {
    s32 index = 0;
    u32* slot = (u32*)((u8*)a0 + 160);
    while (1) {
        *slot = (u32)index;
        index += 1;
        if (index >= 8) {
            break;
        }
        slot += 1;
    }
    a0[192 / 4] = 8;
}
}  // namespace n00320418

// 00320448 (gap)
namespace n00320448 {
/*TARGET 00320448*/
u32 func_00320448(u32 a, u8* b) asm("func_00320448");
u32 func_00320448(u32 a, u8* b) { a -= *b; return a; }
}  // namespace n00320448

// 00320458 (gap)
namespace n00320458 {
/*TARGET 00320458*/
u32 func_00320458(u32 a, u16* b) asm("func_00320458");
u32 func_00320458(u32 a, u16* b) { a -= *b; return a; }
}  // namespace n00320458

// 00320468 (was src/anon/auto200_999.cpp)
namespace n00320468 {
#define UNLINK_BODY(link_offset)                                               \
    u32 t7 = ((YsList2 *)a0)->head;                                            \
    u32 t5;                                                                    \
    if (a1 == t7) {                                                            \
        u32 t7n = *(u32 *)(a1 + (link_offset));                                \
        t5 = 0;                                                                \
        ((YsList2 *)a0)->head = t7n;                                           \
    } else {                                                                   \
        u32 t6 = *(u32 *)(t7 + (link_offset));                                 \
        if (t6 != a1) {                                                        \
            do {                                                               \
                u32 t7x = *(u32 *)(t6 + (link_offset));                        \
                t5 = t6;                                                       \
                if (t7x == a1) {                                               \
                    break;                                                     \
                }                                                              \
                t6 = t7x;                                                      \
            } while (1);                                                       \
        } else {                                                               \
            t5 = t7;                                                           \
        }                                                                      \
        u32 t7n = *(u32 *)(a1 + (link_offset));                                \
        *(u32 *)(t5 + (link_offset)) = t7n;                                    \
    }                                                                          \
    u32 t7c = ((YsList2 *)a0)->tail;                                           \
    if (a1 == t7c) {                                                           \
        ((YsList2 *)a0)->tail = t5;                                            \
    }                                                                          \
    *(u32 *)(a1 + (link_offset)) = 0;
/*TARGET 00320468*/
void list_unlink_off2232(u32 a0, u32 a1) asm("_Z19list_unlink_off2232jj");
void list_unlink_off2232(u32 a0, u32 a1) { UNLINK_BODY(2232) }
}  // namespace n00320468
