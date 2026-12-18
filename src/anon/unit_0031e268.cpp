/*
 * System overview: linkonce (inline and template) copies gathered by the linker after the toolchain
 * libraries, one namespace per old matched source.
 * What it holds: YS::TUTORIAL_PAUSE::update, menu::TutorialWidget::isClose, menu::Widget::unlink,
 * object init and shadow flag helpers, entry pools and list unlinks, and destructors of the
 * party, standard and battle objects, YS::VOICE, the magic attack object and the tutorial and
 * base windows.
 * Connections: window layouts in yasui/libys/window_obj.h; objects in yasui/libys/obj_obj.h.
 */
// Linked unit 0x0031e268: linkonce (template) copies of game code that the linker gathered after the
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
#include "./unit_0031e268_structs.hpp"


// 0031e268 (was src/anon/batch_w211.cpp)
namespace n0031e268 {
struct W211H { u8 c0, c1, c2, c3; f32 f; u32 z; u32 nx; };
/*TARGET 0031e268*/
// 0x0028b160: definition moved into src/anon/unit_00288b00.cpp

void obj_init_float_bytes(W211H* h) asm("obj_init_float_bytes");
// 0x0028b160: definition moved into src/anon/unit_00288b00.cpp

void obj_init_float_bytes(W211H* h) {
    h = (W211H*)((u8*)h + 4);
    s32 i = 7;
    do {
        *(u32*)((u8*)h - 4) = 0;
        u32 k = 128; h->c0 = k; h->c1 = k; h->c2 = k; h->c3 = k;
        h->f = 1.0f; h->z = 0; h++; i--;
    } while (i != -1);
}
}  // namespace n0031e268

// 0031e2b8 (was src/anon/misc_3.cpp)
namespace n0031e2b8 {
/*TARGET 0031e2b8*/
void func_0031e2b8(void* self) asm("_ZN9W1637TabBIvE5ClearEv");  // the out-of-line W1637Tab Clear() of unit_00169398.cpp
void func_0031e2b8(void* self) { ((S32Word*)self)->field_0 = 0; }
}  // namespace n0031e2b8

// 0031e2c0 (was src/anon/misc_3.cpp)
namespace n0031e2c0 {
/*TARGET 0031e2c0*/
void zero_one_word_b(void* self) asm("_Z15zero_one_word_bPv");
void zero_one_word_b(void* self) { ((S32Word*)self)->field_0 = 0; }
}  // namespace n0031e2c0

// 0031e2c8 (was src/anon/auto200_999.cpp)
namespace n0031e2c8 {
/*TARGET 0031e2c8*/
// 0x002bcf58: definition moved into src/anon/unit_002bc978.cpp

void list_unlink_off40_b(ListHead* listHead, u32 a1) asm("_Z19list_unlink_off40_bjj");
// 0x002bcf58: definition moved into src/anon/unit_002bc978.cpp

void list_unlink_off40_b(ListHead* listHead, u32 a1) {
    u32 first = listHead->first;
    u32 t5;

    if (a1 == first) {
        u32 t7n = ((LinkNode28*)a1)->next;
        t5 = 0;
        listHead->first = t7n;
    } else {
        u32 t6 = ((LinkNode28*)first)->next;
        if (t6 != a1) {
            do {
                u32 t7x = ((LinkNode28*)t6)->next;
                t5 = t6;
                if (t7x == a1) {
                    break;
                }
                t6 = t7x;
            } while (1);
        } else {
            t5 = first;
        }
        u32 t7n = ((LinkNode28*)a1)->next;
        ((LinkNode28*)t5)->next = t7n;
    }

    u32 t7c = listHead->last;
    if (a1 == t7c) {
        listHead->last = t5;
    }
    ((LinkNode28*)a1)->next = 0;
}
}  // namespace n0031e2c8

// 0031e328 (was src/anon/auto200_999.cpp)
namespace n0031e328 {
// Unlinks node `a1` from a doubly linked list whose link field is at offset 60.
/*TARGET 0031e328*/
void list_unlink_off60(u32 a0, u32 a1) asm("_Z17list_unlink_off60jj");
void list_unlink_off60(u32 listHead, u32 a1) {
    u32 first = ((ListHead*)listHead)->first;
    u32 t5;

    if (a1 == first) {
        u32 t7n = ((LinkNode3c*)a1)->next;
        t5 = 0;
        ((ListHead*)listHead)->first = t7n;
    } else {
        u32 t6 = ((LinkNode3c*)first)->next;
        if (t6 != a1) {
            do {
                u32 t7x = ((LinkNode3c*)t6)->next;
                t5 = t6;
                if (t7x == a1) {
                    break;
                }
                t6 = t7x;
            } while (1);
        } else {
            t5 = first;
        }
        u32 t7n = ((LinkNode3c*)a1)->next;
        ((LinkNode3c*)t5)->next = t7n;
    }

    u32 t7c = ((ListHead*)listHead)->last;
    if (a1 == t7c) {
        ((ListHead*)listHead)->last = t5;
    }
    ((LinkNode3c*)a1)->next = 0;
}
}  // namespace n0031e328

// 0031e388 (gap)
namespace n0031e388 {
typedef unsigned int u128_ __attribute__((mode(TI)));
/*TARGET 0031e388*/
void func_0031e388(void) asm("func_0031e388");
void func_0031e388(void) { u128_ a[2]; (void)a; }
}  // namespace n0031e388

// 0031e398 (was src/anon/batch_w87.cpp)
namespace n0031e398 {
// 0x0024e9c0: definition moved into src/anon/unit_0024e7e8.cpp

// ---- 0x2816f0: reset state and release three owned objects ----
typedef void (*VFn)(void*);
void func_00105110(void*) asm("func_00105110");
extern u8 ys_window_tutorial_vtable[] asm("ys_window_tutorial_vtable");
void func_00239870(void*) asm("func_00239870");
// ---- 0x31e398: deleting destructor ----
extern u8 ys_tutorial_pause_vtable[] asm("ys_tutorial_pause_vtable");
extern u8 menu_tutorial_widget_vtable[] asm("menu_tutorial_widget_vtable");
extern u8 menu_widget_vtable[] asm("menu_widget_vtable");
void big_obj_dtor_b(void*) asm("big_obj_dtor_b");
void menu__Window__dtor(void*) asm("menu__Window__dtor");
// Deleting destructor of the tutorial pause screen: destroys the tutorial window's items
// and sequence, the window base and the menu window, and frees it.
/*TARGET 0031e398*/
void YS__TUTORIAL_PAUSE__dtor_delete(u8* p) asm("YS__TUTORIAL_PAUSE__dtor_delete");
void YS__TUTORIAL_PAUSE__dtor_delete(u8* p) {
    void** q36 = (void**)&((Obj398*)p)->vt_24;
    u8* o = p + offsetof(Obj398, inner);
    *(void**)&((Obj398*)p)->vt = ys_tutorial_pause_vtable;
    *q36 = menu_tutorial_widget_vtable;
    *(void**)&((YsWindowBase*)o)->win.vt = ys_window_tutorial_vtable;
    if (o + offsetof(YsWindowTutorial, items)) {
        u8* e = o + sizeof(YsWindowTutorial);
        u8* b = o + offsetof(YsWindowTutorial, items);
        for (;;) {
            if (b == e) break;
            e -= sizeof(((YsWindowTutorial*)0)->items[0]);
            (**(VFn**)e)(e);
        }
    }
    func_00239870(o + offsetof(YsWindowTutorial, part.seq));
    big_obj_dtor_b(o);
    *q36 = menu_widget_vtable;
    menu__Window__dtor(p);
    func_00105110(p);
}
}  // namespace n0031e398

// 0031e460 (gap)
namespace n0031e460 {
typedef void (*VFn)(void*);
extern u8 ys_window_tutorial_vtable[] asm("ys_window_tutorial_vtable");
void func_00239870(void*) asm("func_00239870");
extern u8 ys_tutorial_pause_vtable[] asm("ys_tutorial_pause_vtable");
extern u8 menu_tutorial_widget_vtable[] asm("menu_tutorial_widget_vtable");
extern u8 menu_widget_vtable[] asm("menu_widget_vtable");
void big_obj_dtor_b(void*) asm("big_obj_dtor_b");
void menu__Window__dtor(void*) asm("menu__Window__dtor");
/*TARGET 0031e460*/
// Destructor (0x31e398 is the deleting one).
void func_0031e460(u8* p) asm("func_0031e460");
void func_0031e460(u8* p) {
    void** q36 = (void**)&((Obj398*)p)->vt_24;
    u8* o = p + offsetof(Obj398, inner);
    *(void**)&((Obj398*)p)->vt = ys_tutorial_pause_vtable;
    *q36 = menu_tutorial_widget_vtable;
    *(void**)&((YsWindowBase*)o)->win.vt = ys_window_tutorial_vtable;
    if (o + offsetof(YsWindowTutorial, items)) {
        u8* e = o + sizeof(YsWindowTutorial);
        u8* b = o + offsetof(YsWindowTutorial, items);
        for (;;) {
            if (b == e) break;
            e -= sizeof(((YsWindowTutorial*)0)->items[0]);
            (**(VFn**)e)(e);
        }
    }
    func_00239870(o + offsetof(YsWindowTutorial, part.seq));
    big_obj_dtor_b(o);
    *q36 = menu_widget_vtable;
    menu__Window__dtor(p);
    u32 t = (u32)p;
    (void)t;
}
}  // namespace n0031e460

// 0031e520 (was src/anon/batch_w46.cpp)
namespace n0031e520 {
struct VObj { void (**vt)(VObj*); };
// 002eecd0: moved to src/anon/unit_002ee8a8.cpp

// ---- 0031e520
s32 menu__TutorialWidget__isClose(u8*) asm("menu__TutorialWidget__isClose");
void menu__Widget__unlink(VObj*, u8*) asm("menu__Widget__unlink");
/*TARGET 0031e520*/
// list_unlink_and_clear
s32 YS__TUTORIAL_PAUSE__update(VObj* p) asm("YS__TUTORIAL_PAUSE__update");
// list_unlink_and_clear
s32 YS__TUTORIAL_PAUSE__update(VObj* p) {
    if (menu__TutorialWidget__isClose((u8*)p + offsetof(TutorialWidgetObj, m24))) {
        menu__Widget__unlink(p, (u8*)p + offsetof(TutorialWidgetObj, m24));  // list_unlink_and_clear
        if (p) p->vt[1](p);
        return 0;
    }
    return 1;
}
}  // namespace n0031e520

// 0031e590 (was src/anon/batch_wcx.cpp)
namespace n0031e590 {
typedef void (*VFn)(void*);
extern u8 ys_window_base_vtable[] asm("ys_window_base_vtable");
extern u8 yi_win_seq_vtable[] asm("yi_win_seq_vtable");
void func_00239870(u8*) asm("func_00239870");
void YI__SEQUENCE__dtor_base(u8*) asm("YI__SEQUENCE__dtor_base");
// set_vtbl_36eb28_then_call
void YS__WINDOW__dtor_base(u8*) asm("YS__WINDOW__dtor_base");
struct NoTail { ~NoTail() {} };
// Destructor body of a message window base: destroys its animation entries, its tail,
// page-turn cursor and frame sequences, then runs the window base destructor.
/*TARGET 0031e590*/
void big_obj_dtor_b(u8* p) asm("big_obj_dtor_b");
void big_obj_dtor_b(u8* p)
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
    func_00239870(p + offsetof(YsWindowBase, tail.seq));
    func_00239870(p + offsetof(YsWindowBase, turnpage.cursor.seq));
    func_00239870(p + offsetof(YsWindowBase, turnpage.seq));
    *(void**)&((YsWindowBase*)p)->frame.vt = yi_win_seq_vtable;
    YI__SEQUENCE__dtor_base(p + offsetof(YsWindowBase, frame));  // set_vtbl_36eb28_then_call
    YS__WINDOW__dtor_base(p);
}
}  // namespace n0031e590

// 0031e630 (was src/anon/batch_w19.cpp)
namespace n0031e630 {
void YI__SEQUENCE__dtor_base(void*) asm("YI__SEQUENCE__dtor_base");
// set_vtbl_36eb28_then_call
void func_00106420(void*) asm("func_00106420");
extern u8 yi_win_seq_vtable[] asm("yi_win_seq_vtable");
/*TARGET 0031e630*/
// 0x002d5dd0: definition moved into src/anon/unit_002d4548.cpp

// 002e7738: moved to src/anon/unit_002e7658.cpp

// Returns the callee's result when p[2] == 8 (result undefined otherwise, as in the original).
// 002ef1b8: moved to src/anon/unit_002ee8a8.cpp

// 002f09d8: moved to src/naka/libkn/trapfunctions.cpp

void YI__WIN_SEQ__dtor_delete(void** p) asm("YI__WIN_SEQ__dtor_delete");
// 0x002d5dd0: definition moved into src/anon/unit_002d4548.cpp

// 002e7738: moved to src/anon/unit_002e7658.cpp

// Returns the callee's result when p[2] == 8 (result undefined otherwise, as in the original).
// 002ef1b8: moved to src/anon/unit_002ee8a8.cpp

// 002f09d8: moved to src/naka/libkn/trapfunctions.cpp

void YI__WIN_SEQ__dtor_delete(void** p) {
    *p = yi_win_seq_vtable;
    YI__SEQUENCE__dtor_base(p);  // set_vtbl_36eb28_then_call
    func_00106420(p);
}
}  // namespace n0031e630

// 0031e668 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n0031e668 {
extern u8 yi_win_seq_vtable asm("yi_win_seq_vtable");
// 0x002369f0: definition moved into src/anon/unit_00236180.cpp

u32 YI__SEQUENCE__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23YI__SEQUENCE__dtor_basejjjj");
/*TARGET 0031e668*/
u32 YI__WIN_SEQ__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17YI__WIN_SEQ__dtorjjjj");
u32 YI__WIN_SEQ__dtor(u32 vtWordArg, u32 a1, u32 a2, u32 a3) {
    u32 vtWord = vtWordArg, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&yi_win_seq_vtable;
    ((VtWord*)vtWord)->vt = r15;
    u32 (*fp_call4_00239848)(u32, u32, u32, u32) = YI__SEQUENCE__dtor_base;
    r2 = fp_call4_00239848(vtWord, r5, r6, r7);
    return r2;
}
}  // namespace n0031e668

// 0031e690 (was src/anon/auto200_999.cpp)
namespace n0031e690 {
void YS__VOICE__dtor_base(u32) asm("_Z20YS__VOICE__dtor_basej");
void YS__ATTACK_CHECK__dtor(u32) asm("_Z22YS__ATTACK_CHECK__dtorj");
void YS__SINGLETON_SE__dtor(u32) asm("_Z22YS__SINGLETON_SE__dtorj");
void YS__OBJ__dtor_base(u32) asm("_Z18YS__OBJ__dtor_basej");
void YS__OBJ_ATTACK__clear(u32) asm("_Z21YS__OBJ_ATTACK__clearj");
void YS__VOICE_EE__dtor(u32) asm("_Z18YS__VOICE_EE__dtorj");
extern u32 ys_party_vtable asm("ys_party_vtable");
extern u32 ys_btlobj_vtable asm("ys_btlobj_vtable");
extern u32 ys_stdobj_vtable asm("ys_stdobj_vtable");
extern u32 ys_voice_iop_vtable asm("ys_voice_iop_vtable");
static inline u32 addr_D_0034e8b8() { return (u32)&ys_party_vtable; }
static inline u32 addr_D_0034ee08() { return (u32)&ys_btlobj_vtable; }
static inline u32 addr_D_003503e0() { return (u32)&ys_stdobj_vtable; }
static inline u32 addr_D_00350e60() { return (u32)&ys_voice_iop_vtable; }
// Destructor of the party object: destroys its voice, attack, sound and other sub-
// objects (second copy).
/*TARGET 0031e690*/
void YS__PARTY__dtor(u32 self) asm("_Z15YS__PARTY__dtorj");
void YS__PARTY__dtor(u32 self) {
    u32 c0 = addr_D_0034e8b8();
    u32 c2824 = addr_D_00350e60();
    ((SeOwner*)self)->voice_iop_vt = c2824;
    ((SeOwner*)self)->vt = c0;

    u32 seOwner = self;
    YS__VOICE__dtor_base(seOwner + offsetof(SeOwner, voice_iop_vt));

    ((SeOwner*)seOwner)->vt = addr_D_0034ee08();
    YS__OBJ_ATTACK__clear(seOwner + offsetof(SeOwner, attack_slots));  // array8_free_slots
    YS__ATTACK_CHECK__dtor(seOwner + offsetof(SeOwner, field_a50));

    ((SeOwner*)seOwner)->vt = addr_D_003503e0();
    if (seOwner != (u32)-offsetof(SeOwner, se_nodes)) {
        u32 s16 = seOwner + offsetof(SeOwner, se_nodes[2]);
        u32 s17 = seOwner + offsetof(SeOwner, se_nodes);
        do {
            if (s17 == s16) {
                break;
            }
            s16 -= 12;
            YS__SINGLETON_SE__dtor(s16);  // list_free_nodes
        } while (1);
    }

    YS__VOICE_EE__dtor(seOwner + offsetof(SeOwner, voice_vt));
    YS__OBJ__dtor_base(seOwner);
    u32 t = seOwner;
    (void)t;
}
}  // namespace n0031e690

// 0031e740 (was src/anon/auto80_199_queue.cpp)
namespace n0031e740 {
// Deleting destructor of the party object: destroys its voice handles, attack checks and
// singleton sound effect members, then frees the object.
/*TARGET 0031e740*/
void YS__PARTY__dtor_delete(u32 self) asm("_Z22YS__PARTY__dtor_deletej");
void YS__PARTY__dtor_delete(u32 self) {
    u32 c0 = addr_D_0034e8b8();
    u32 c2824 = addr_D_00350e60();
    ((SeOwner*)self)->voice_iop_vt = c2824;
    ((SeOwner*)self)->vt = c0;

    u32 seOwner = self;
    YS__VOICE__dtor_base(seOwner + offsetof(SeOwner, voice_iop_vt));

    ((SeOwner*)seOwner)->vt = addr_D_0034ee08();
    YS__OBJ_ATTACK__clear(seOwner + offsetof(SeOwner, attack_slots));  // array8_free_slots
    YS__ATTACK_CHECK__dtor(seOwner + offsetof(SeOwner, field_a50));

    ((SeOwner*)seOwner)->vt = addr_D_003503e0();
    if (seOwner != (u32)-offsetof(SeOwner, se_nodes)) {
        u32 s16 = seOwner + offsetof(SeOwner, se_nodes[2]);
        u32 s17 = seOwner + offsetof(SeOwner, se_nodes);
        do {
            if (s17 == s16) {
                break;
            }
            s16 -= 12;
            YS__SINGLETON_SE__dtor(s16);  // list_free_nodes
        } while (1);
    }

    YS__VOICE_EE__dtor(seOwner + offsetof(SeOwner, voice_vt));
    YS__OBJ__dtor_base(seOwner);
    func_00105110(seOwner);
}
}  // namespace n0031e740

// 0031e7f8 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n0031e7f8 {
extern u8 ys_voice_ee_vtable asm("ys_voice_ee_vtable");
// 0x001a9798: definition moved into src/anon/unit_001a9130.cpp

u32 YS__VOICE__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20YS__VOICE__dtor_basejjjj");
/*TARGET 0031e7f8*/
u32 YS__VOICE_EE__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18YS__VOICE_EE__dtorjjjj");
u32 YS__VOICE_EE__dtor(u32 vtWordArg, u32 a1, u32 a2, u32 a3) {
    u32 vtWord = vtWordArg, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&ys_voice_ee_vtable;
    ((VtWord*)vtWord)->vt = r15;
    u32 (*fp_call4_001b0188)(u32, u32, u32, u32) = YS__VOICE__dtor_base;
    r2 = fp_call4_001b0188(vtWord, r5, r6, r7);
    return r2;
}
}  // namespace n0031e7f8

// 0031e820 (was src/anon/auto80_199_queue.cpp)
namespace n0031e820 {
// Player destructor: tears down voice, attack and battle parts.
/*TARGET 0031e820*/
void YS__PLAYER__dtor(u32 self) asm("_Z16YS__PLAYER__dtorj");
void YS__PLAYER__dtor(u32 self) {
    u32 seOwner = self;
    ((SeOwner*)seOwner)->vt = addr_D_0034e8b8();
    YS__VOICE_IOP__dtor(seOwner + offsetof(SeOwner, voice_iop_vt));
    ((SeOwner*)seOwner)->vt = addr_D_0034ee08();
    YS__OBJ_ATTACK__clear(seOwner + offsetof(SeOwner, attack_slots));  // array8_free_slots
    YS__ATTACK_CHECK__dtor(seOwner + offsetof(SeOwner, field_a50));
    big_obj_dtor(seOwner);  // big_obj_dtor
    u32 t = seOwner;
    (void)t;
}
}  // namespace n0031e820

// 0031e878 (was src/anon/auto80_199_queue.cpp)
namespace n0031e878 {
// Player destructor (deleting): tears down voice, attack and battle parts, then frees
// it.
/*TARGET 0031e878*/
void YS__PLAYER__dtor_delete(u32 self) asm("_Z23YS__PLAYER__dtor_deletej");
void YS__PLAYER__dtor_delete(u32 self) {
    u32 seOwner = self;
    ((SeOwner*)seOwner)->vt = addr_D_0034e8b8();
    YS__VOICE_IOP__dtor(seOwner + offsetof(SeOwner, voice_iop_vt));
    ((SeOwner*)seOwner)->vt = addr_D_0034ee08();
    YS__OBJ_ATTACK__clear(seOwner + offsetof(SeOwner, attack_slots));  // array8_free_slots
    YS__ATTACK_CHECK__dtor(seOwner + offsetof(SeOwner, field_a50));
    big_obj_dtor(seOwner);  // big_obj_dtor
    u32 t = seOwner;
    (void)t;
    func_00105110(seOwner);
}
}  // namespace n0031e878

// 0031e8d8 (gap; copy of 0x00105a10, was src/common/unit_0031e8d8.cpp)
namespace n0031e8d8 {
/*TARGET 0031e8d8*/
void func_0031e8d8(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031e8d8");
void func_0031e8d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0031e8d8

// 0031e8e0 (was src/anon/tiny_jal_wrappers_flex.cpp)
namespace n0031e8e0 {
u32 YS__OBJ__get_target_pos(u32, u32, u32, u32) asm("_Z23YS__OBJ__get_target_posjjjj");
/*TARGET 0031e8e0*/
// 0x00303fc0: definition moved into src/newlib/libc/mprec.c

u32 SQEX__CDev__Engine__Sd__Driver__PS3__FilterPS3__UpdateParameters(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z64SQEX__CDev__Engine__Sd__Driver__PS3__FilterPS3__UpdateParametersjjjj");
// 0x00303fc0: definition moved into src/newlib/libc/mprec.c

u32 SQEX__CDev__Engine__Sd__Driver__PS3__FilterPS3__UpdateParameters(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r16 = 0u;
    r16 = r4;
    r2 = YS__OBJ__get_target_pos(r4, r5, r6, r7);
    r2 = r16;
    return r2;
}
}  // namespace n0031e8e0

// 0031e908 (gap; copy of 0x00105a10, was src/common/unit_0031e908.cpp)
namespace n0031e908 {
/*TARGET 0031e908*/
void func_0031e908(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031e908");
void func_0031e908(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0031e908

// 0031e910 (gap; copy of 0x00105a10, was src/common/unit_0031e910.cpp)
namespace n0031e910 {
/*TARGET 0031e910*/
void func_0031e910(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031e910");
void func_0031e910(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0031e910

// 0031e918 (gap; copy of 0x00105a10, was src/common/unit_0031e918.cpp)
namespace n0031e918 {
/*TARGET 0031e918*/
void func_0031e918(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031e918");
void func_0031e918(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0031e918

// 0031e920 (gap; copy of 0x00105a10, was src/common/unit_0031e920.cpp)
namespace n0031e920 {
/*TARGET 0031e920*/
void func_0031e920(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031e920");
void func_0031e920(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0031e920

// 0031e928 (gap; copy of 0x00105a10, was src/common/unit_0031e928.cpp)
namespace n0031e928 {
/*TARGET 0031e928*/
void func_0031e928(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031e928");
void func_0031e928(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0031e928

// 0031e930 (gap; copy of 0x00105a10, was src/common/unit_0031e930.cpp)
namespace n0031e930 {
/*TARGET 0031e930*/
void func_0031e930(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031e930");
void func_0031e930(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0031e930

// 0031e938 (was src/anon/tiny.cpp)
namespace n0031e938 {
/*TARGET 0031e938*/
// 0x002d1f40: definition moved into src/anon/unit_002cf260.cpp

// 002e7688: moved to src/anon/unit_002e7658.cpp

void store_zero_u32(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z14store_zero_u32jjjj");
// 0x002d1f40: definition moved into src/anon/unit_002cf260.cpp

// 002e7688: moved to src/anon/unit_002e7658.cpp

void store_zero_u32(u32 u32Word, u32 a1, u32 a2, u32 a3) {  // store_zero_u32
    (void)a1;
    (void)a2;
    (void)a3;
    ((U32Word*)u32Word)->field_0 = 0;
}
}  // namespace n0031e938

// 0031e940 (gap; copy of 0x00105a10, was src/common/unit_0031e940.cpp)
namespace n0031e940 {
/*TARGET 0031e940*/
void func_0031e940(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031e940");
void func_0031e940(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0031e940

// 0031e948 (was src/anon/auto80_199_queue.cpp)
namespace n0031e948 {
// Party member (friend) destructor: tears down voice, attack and battle parts.
/*TARGET 0031e948*/
void YS__FRIEND__dtor(u32 self) asm("_Z16YS__FRIEND__dtorj");
void YS__FRIEND__dtor(u32 self) {
    u32 seOwner = self;
    ((SeOwner*)seOwner)->vt = addr_D_0034e8b8();
    YS__VOICE_IOP__dtor(seOwner + offsetof(SeOwner, voice_iop_vt));
    ((SeOwner*)seOwner)->vt = addr_D_0034ee08();
    YS__OBJ_ATTACK__clear(seOwner + offsetof(SeOwner, attack_slots));  // array8_free_slots
    YS__ATTACK_CHECK__dtor(seOwner + offsetof(SeOwner, field_a50));
    big_obj_dtor(seOwner);  // big_obj_dtor
    u32 t = seOwner;
    (void)t;
}
}  // namespace n0031e948

// 0031e9a0 (was src/anon/auto80_199_queue.cpp)
namespace n0031e9a0 {
// Party member (friend) destructor (deleting): tears down voice, attack and battle
// parts, then frees it.
/*TARGET 0031e9a0*/
void YS__FRIEND__dtor_delete(u32 self) asm("_Z23YS__FRIEND__dtor_deletej");
void YS__FRIEND__dtor_delete(u32 self) {
    u32 seOwner = self;
    ((SeOwner*)seOwner)->vt = addr_D_0034e8b8();
    YS__VOICE_IOP__dtor(seOwner + offsetof(SeOwner, voice_iop_vt));
    ((SeOwner*)seOwner)->vt = addr_D_0034ee08();
    YS__OBJ_ATTACK__clear(seOwner + offsetof(SeOwner, attack_slots));  // array8_free_slots
    YS__ATTACK_CHECK__dtor(seOwner + offsetof(SeOwner, field_a50));
    big_obj_dtor(seOwner);  // big_obj_dtor
    u32 t = seOwner;
    (void)t;
    func_00105110(seOwner);
}
}  // namespace n0031e9a0

// 0031ea00 (gap; copy of 0x00319fb0, was src/anon/auto200_999.cpp)
namespace n0031ea00 {
void YS__VOICE__dtor_base(u32) asm("_Z20YS__VOICE__dtor_basej");
void YS__SINGLETON_SE__dtor(u32) asm("_Z22YS__SINGLETON_SE__dtorj");
void YS__OBJ__dtor_base(u32) asm("_Z18YS__OBJ__dtor_basej");
extern u32 ys_stdobj_vtable asm("ys_stdobj_vtable");
extern u32 ys_voice_ee_vtable asm("ys_voice_ee_vtable");
static inline u32 addr_D_003503e0() { return (u32)&ys_stdobj_vtable; }
static inline u32 addr_D_00350e48() { return (u32)&ys_voice_ee_vtable; }
// Destructor body of a game object: destroys its two sound entries, its voice and the
// base object (does not free the memory).
/*TARGET 0031ea00*/
void func_0031ea00(u32 self) asm("func_0031ea00");
void func_0031ea00(u32 self) {  // big_obj_dtor
    u32 seOwner = self;
    ((SeOwner*)seOwner)->vt = addr_D_003503e0();

    if (seOwner != (u32)-offsetof(SeOwner, se_nodes)) {
        u32 s16 = seOwner + offsetof(SeOwner, se_nodes[2]);
        u32 s17 = seOwner + offsetof(SeOwner, se_nodes);
        do {
            if (s17 == s16) {
                break;
            }
            s16 -= 12;
            YS__SINGLETON_SE__dtor(s16);  // list_free_nodes
        } while (1);
    }

    ((SeOwner*)seOwner)->voice_vt = addr_D_00350e48();
    YS__VOICE__dtor_base(seOwner + offsetof(SeOwner, voice_vt));
    YS__OBJ__dtor_base(seOwner);
    u32 t = seOwner;
    (void)t;
}
}  // namespace n0031ea00

// 0031ea80 (was src/anon/auto80_199_queue.cpp)
namespace n0031ea80 {
// Deleting destructor of a weapon object: runs the shared object teardown (its two sound
// entries, its voice and the base object) and frees it.
/*TARGET 0031ea80*/
void YS__WEAPON__dtor_delete(u32 self) asm("_Z23YS__WEAPON__dtor_deletej");
void YS__WEAPON__dtor_delete(u32 self) {
    u32 seOwner = self;
    ((SeOwner*)seOwner)->vt = addr_D_003503e0();

    if (seOwner != (u32)-offsetof(SeOwner, se_nodes)) {
        u32 s16 = seOwner + offsetof(SeOwner, se_nodes[2]);
        u32 s17 = seOwner + offsetof(SeOwner, se_nodes);
        do {
            if (s17 == s16) {
                break;
            }
            s16 -= 12;
            YS__SINGLETON_SE__dtor(s16);  // list_free_nodes
        } while (1);
    }

    ((SeOwner*)seOwner)->voice_vt = addr_D_00350e48();
    YS__VOICE__dtor_base(seOwner + offsetof(SeOwner, voice_vt));
    YS__OBJ__dtor_base(seOwner);
    u32 t = seOwner;
    (void)t;
    func_00105110(seOwner);
}
}  // namespace n0031ea80

// 0031eb08 (gap; copy of 0x0010f908, was src/anon/unit_0010f338.cpp)
namespace n0031eb08 {
/*TARGET 0031eb08*/
// 00292540: moved to src/anon/unit_00290f78.cpp
void func_0031eb08(u8* p) asm("func_0031eb08");
/*TARGET 0031eb08*/
// 00292540: moved to src/anon/unit_00290f78.cpp
void func_0031eb08(u8* p) asm("func_0031eb08");
// 00292540: moved to src/anon/unit_00290f78.cpp
void func_0031eb08(u8* p) { ((Flags10cObj*)p)->flags |= 0x700; }
}  // namespace n0031eb08

// 0031eb18 (was src/anon/tiny_jal_wrappers_flex.cpp)
namespace n0031eb18 {
u32 YS__OBJ__show_shadow(u32, u32, u32, u32) asm("_Z20YS__OBJ__show_shadowjjjj");
// Shows the object's shadow, clearing flag 0x100 before and flag 0x400 after.
/*TARGET 0031eb18*/
u32 obj_show_shadow_clear_flags(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27obj_show_shadow_clear_flagsjjjj");
u32 obj_show_shadow_clear_flags(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u, r16 = 0u;
    r14 = (u32)((s32)0u + (-257));
    r16 = r4;
    r15 = ((Flags10cObj*)r4)->flags;
    r15 = (u32)(r15 & r14);
    ((Flags10cObj*)r4)->flags = r15;
    r2 = YS__OBJ__show_shadow(r4, r5, r6, r7);
    r15 = ((Flags10cObj*)r16)->flags;
    r14 = (u32)((s32)0u + (-1025));
    r15 = (u32)(r15 & r14);
    ((Flags10cObj*)r16)->flags = r15;
    return r2;
}
}  // namespace n0031eb18

// 0031eb60 (gap; copy of 0x00105868, was src/common/saveram.cpp)
namespace n0031eb60 {
/*TARGET 0031eb60*/
s32 func_0031eb60(void* self) asm("func_0031eb60");
s32 func_0031eb60(void* self) { return ((Word_a00Obj*)self)->field_a00; }
}  // namespace n0031eb60

// 0031eb68 (was src/anon/batch_w30.cpp)
namespace n0031eb68 {
// strlen
extern u8 ys_btlobj_vtable[] asm("ys_btlobj_vtable");
void YS__OBJ_ATTACK__clear(void*) asm("YS__OBJ_ATTACK__clear");
// array8_free_slots
void YS__ATTACK_CHECK__dtor(void*) asm("YS__ATTACK_CHECK__dtor");
u8 big_obj_dtor(void*) asm("big_obj_dtor");
/*TARGET 0031eb68*/
s32 YS__ENEMY__dtor(u8* p) asm("YS__ENEMY__dtor");
s32 YS__ENEMY__dtor(u8* p) {
    *(void**)&((SeOwner*)p)->vt = ys_btlobj_vtable;
    YS__OBJ_ATTACK__clear(p + offsetof(SeOwner, attack_slots));  // array8_free_slots
    YS__ATTACK_CHECK__dtor(p + offsetof(SeOwner, field_a50));
    return big_obj_dtor(p);  // big_obj_dtor
}
}  // namespace n0031eb68

// 0031ebb0 (was src/anon/batch_w26.cpp)
namespace n0031ebb0 {
void area_free(void*) asm("_ZN4AREA4FreeEPv");
void YS__OBJ_ATTACK__clear(void*) asm("YS__OBJ_ATTACK__clear");
// array8_free_slots
void YS__ATTACK_CHECK__dtor(void*) asm("YS__ATTACK_CHECK__dtor");
u8 big_obj_dtor(void*) asm("big_obj_dtor");
extern u8 ys_btlobj_vtable[] asm("ys_btlobj_vtable");
/*TARGET 0031ebb0*/
void YS__ENEMY__dtor_delete(u8* o) asm("YS__ENEMY__dtor_delete");
void YS__ENEMY__dtor_delete(u8* o) {
    *(u8**)&((SeOwner*)o)->vt = ys_btlobj_vtable;
    YS__OBJ_ATTACK__clear(o + offsetof(SeOwner, attack_slots));  // array8_free_slots
    YS__ATTACK_CHECK__dtor(o + offsetof(SeOwner, field_a50));
    big_obj_dtor(o);  // big_obj_dtor
    area_free(o);
}
}  // namespace n0031ebb0

// 0031ebf8 (was src/anon/auto80_199_queue.cpp)
namespace n0031ebf8 {
// Destructor of a battle object: destroys its attack, sound effect and voice members,
// then the base object.
/*TARGET 0031ebf8*/
void YS__BTLOBJ__dtor(u32 self) asm("_Z16YS__BTLOBJ__dtorj");
void YS__BTLOBJ__dtor(u32 self) {
    u32 seOwner = self;
    ((SeOwner*)seOwner)->vt = addr_D_0034ee08();
    YS__OBJ_ATTACK__clear(seOwner + offsetof(SeOwner, attack_slots));  // array8_free_slots
    YS__ATTACK_CHECK__dtor(seOwner + offsetof(SeOwner, field_a50));

    ((SeOwner*)seOwner)->vt = addr_D_003503e0();
    if (seOwner != (u32)-offsetof(SeOwner, se_nodes)) {
        u32 s16 = seOwner + offsetof(SeOwner, se_nodes[2]);
        u32 s17 = seOwner + offsetof(SeOwner, se_nodes);
        do {
            if (s17 == s16) {
                break;
            }
            s16 -= 12;
            YS__SINGLETON_SE__dtor(s16);  // list_free_nodes
        } while (1);
    }

    ((SeOwner*)seOwner)->voice_vt = addr_D_00350e48();
    YS__VOICE__dtor_base(seOwner + offsetof(SeOwner, voice_vt));
    YS__OBJ__dtor_base(seOwner);
    u32 t = seOwner;
    (void)t;
}
}  // namespace n0031ebf8

// 0031ec98 (was src/anon/auto80_199_queue.cpp)
namespace n0031ec98 {
// Deleting destructor of a battle object: destroys its attack, sound effect and voice
// members, then frees it.
/*TARGET 0031ec98*/
void YS__BTLOBJ__dtor_delete(u32 self) asm("_Z23YS__BTLOBJ__dtor_deletej");
void YS__BTLOBJ__dtor_delete(u32 self) {
    u32 seOwner = self;
    ((SeOwner*)seOwner)->vt = addr_D_0034ee08();
    YS__OBJ_ATTACK__clear(seOwner + offsetof(SeOwner, attack_slots));  // array8_free_slots
    YS__ATTACK_CHECK__dtor(seOwner + offsetof(SeOwner, field_a50));

    ((SeOwner*)seOwner)->vt = addr_D_003503e0();
    if (seOwner != (u32)-offsetof(SeOwner, se_nodes)) {
        u32 s16 = seOwner + offsetof(SeOwner, se_nodes[2]);
        u32 s17 = seOwner + offsetof(SeOwner, se_nodes);
        do {
            if (s17 == s16) {
                break;
            }
            s16 -= 12;
            YS__SINGLETON_SE__dtor(s16);  // list_free_nodes
        } while (1);
    }

    ((SeOwner*)seOwner)->voice_vt = addr_D_00350e48();
    YS__VOICE__dtor_base(seOwner + offsetof(SeOwner, voice_vt));
    YS__OBJ__dtor_base(seOwner);
    u32 t = seOwner;
    (void)t;
    func_00105110(seOwner);
}
}  // namespace n0031ec98

// 0031ed38 (gap; copy of 0x00105a10, was src/common/unit_0031ed38.cpp)
namespace n0031ed38 {
/*TARGET 0031ed38*/
void func_0031ed38(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031ed38");
void func_0031ed38(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0031ed38

// 0031ed40 (gap; copy of 0x00105a10, was src/common/unit_0031ed40.cpp)
namespace n0031ed40 {
/*TARGET 0031ed40*/
void func_0031ed40(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031ed40");
void func_0031ed40(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0031ed40

// 0031ed48 (was src/anon/auto80_199_queue.cpp)
namespace n0031ed48 {
// Destructor body of an NPC object: destroys its two sound entries, its voice and the
// base object (does not free the memory).
/*TARGET 0031ed48*/
void YS__NPC__dtor(u32 self) asm("_Z13YS__NPC__dtorj");
void YS__NPC__dtor(u32 self) {
    u32 seOwner = self;
    ((SeOwner*)seOwner)->vt = addr_D_003503e0();

    if (seOwner != (u32)-offsetof(SeOwner, se_nodes)) {
        u32 s16 = seOwner + offsetof(SeOwner, se_nodes[2]);
        u32 s17 = seOwner + offsetof(SeOwner, se_nodes);
        do {
            if (s17 == s16) {
                break;
            }
            s16 -= 12;
            YS__SINGLETON_SE__dtor(s16);  // list_free_nodes
        } while (1);
    }

    ((SeOwner*)seOwner)->voice_vt = addr_D_00350e48();
    YS__VOICE__dtor_base(seOwner + offsetof(SeOwner, voice_vt));
    YS__OBJ__dtor_base(seOwner);
    u32 t = seOwner;
    (void)t;
}
}  // namespace n0031ed48

// 0031edc8 (was src/anon/auto80_199_queue.cpp)
namespace n0031edc8 {
// Deleting destructor of an NPC object: runs the shared object teardown (its two sound
// entries, its voice and the base object) and frees it.
/*TARGET 0031edc8*/
void YS__NPC__dtor_delete(u32 self) asm("_Z20YS__NPC__dtor_deletej");
void YS__NPC__dtor_delete(u32 self) {
    u32 seOwner = self;
    ((SeOwner*)seOwner)->vt = addr_D_003503e0();

    if (seOwner != (u32)-offsetof(SeOwner, se_nodes)) {
        u32 s16 = seOwner + offsetof(SeOwner, se_nodes[2]);
        u32 s17 = seOwner + offsetof(SeOwner, se_nodes);
        do {
            if (s17 == s16) {
                break;
            }
            s16 -= 12;
            YS__SINGLETON_SE__dtor(s16);  // list_free_nodes
        } while (1);
    }

    ((SeOwner*)seOwner)->voice_vt = addr_D_00350e48();
    YS__VOICE__dtor_base(seOwner + offsetof(SeOwner, voice_vt));
    YS__OBJ__dtor_base(seOwner);
    u32 t = seOwner;
    (void)t;
    func_00105110(seOwner);
}
}  // namespace n0031edc8

// 0031ee50 (gap; copy of 0x00105a10, was src/common/unit_0031ee50.cpp)
namespace n0031ee50 {
/*TARGET 0031ee50*/
void func_0031ee50(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031ee50");
void func_0031ee50(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0031ee50

// 0031ee58 (gap; copy of 0x00105a10, was src/common/unit_0031ee58.cpp)
namespace n0031ee58 {
/*TARGET 0031ee58*/
void func_0031ee58(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031ee58");
void func_0031ee58(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0031ee58

// 0031ee60 (gap; copy of 0x00105a10, was src/common/unit_0031ee60.cpp)
namespace n0031ee60 {
/*TARGET 0031ee60*/
void func_0031ee60(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031ee60");
void func_0031ee60(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n0031ee60

// 0031ee68 (was src/anon/auto200_999.cpp)
namespace n0031ee68 {
#define UNLINK_BODY(LinkT)                                                     \
    u32 t7 = ((ListHead*)a0)->first;                                           \
    u32 t5;                                                                    \
    if (a1 == t7) {                                                            \
        u32 t7n = ((LinkT*)a1)->next;                                          \
        t5 = 0;                                                                \
        ((ListHead*)a0)->first = t7n;                                          \
    } else {                                                                   \
        u32 t6 = ((LinkT*)t7)->next;                                           \
        if (t6 != a1) {                                                        \
            do {                                                               \
                u32 t7x = ((LinkT*)t6)->next;                                  \
                t5 = t6;                                                       \
                if (t7x == a1) {                                               \
                    break;                                                     \
                }                                                              \
                t6 = t7x;                                                      \
            } while (1);                                                       \
        } else {                                                               \
            t5 = t7;                                                           \
        }                                                                      \
        u32 t7n = ((LinkT*)a1)->next;                                          \
        ((LinkT*)t5)->next = t7n;                                              \
    }                                                                          \
    u32 t7c = ((ListHead*)a0)->last;                                           \
    if (a1 == t7c) {                                                           \
        ((ListHead*)a0)->last = t5;                                            \
    }                                                                          \
    ((LinkT*)a1)->next = 0;
/*TARGET 0031ee68*/
void list_unlink_off192(u32 a0, u32 a1) asm("_Z18list_unlink_off192jj");
void list_unlink_off192(u32 a0, u32 a1) { UNLINK_BODY(LinkNodeC0) }
}  // namespace n0031ee68

// 0031eec8 (gap)
namespace n0031eec8 {
/*TARGET 0031eec8*/
u32 func_0031eec8(u32 a, u16* b) asm("func_0031eec8");
u32 func_0031eec8(u32 a, u16* b) { a -= *b; return a; }
}  // namespace n0031eec8

// 0031eed8 (was src/anon/auto80_199_queue.cpp)
namespace n0031eed8 {
// Destructor body of a save point object: destroys its two sound entries, its voice and
// the base object (does not free the memory).
/*TARGET 0031eed8*/
void YS__SAVEPOINT__dtor(u32 self) asm("_Z19YS__SAVEPOINT__dtorj");
void YS__SAVEPOINT__dtor(u32 self) {
    u32 seOwner = self;
    ((SeOwner*)seOwner)->vt = addr_D_003503e0();

    if (seOwner != (u32)-offsetof(SeOwner, se_nodes)) {
        u32 s16 = seOwner + offsetof(SeOwner, se_nodes[2]);
        u32 s17 = seOwner + offsetof(SeOwner, se_nodes);
        do {
            if (s17 == s16) {
                break;
            }
            s16 -= 12;
            YS__SINGLETON_SE__dtor(s16);  // list_free_nodes
        } while (1);
    }

    ((SeOwner*)seOwner)->voice_vt = addr_D_00350e48();
    YS__VOICE__dtor_base(seOwner + offsetof(SeOwner, voice_vt));
    YS__OBJ__dtor_base(seOwner);
    u32 t = seOwner;
    (void)t;
}
}  // namespace n0031eed8

// 0031ef58 (was src/anon/auto80_199_queue.cpp)
namespace n0031ef58 {
// Deleting destructor of a save point object: runs the shared object teardown (its two
// sound entries, its voice and the base object) and frees it.
/*TARGET 0031ef58*/
void YS__SAVEPOINT__dtor_delete(u32 self) asm("_Z26YS__SAVEPOINT__dtor_deletej");
void YS__SAVEPOINT__dtor_delete(u32 self) {
    u32 seOwner = self;
    ((SeOwner*)seOwner)->vt = addr_D_003503e0();

    if (seOwner != (u32)-offsetof(SeOwner, se_nodes)) {
        u32 s16 = seOwner + offsetof(SeOwner, se_nodes[2]);
        u32 s17 = seOwner + offsetof(SeOwner, se_nodes);
        do {
            if (s17 == s16) {
                break;
            }
            s16 -= 12;
            YS__SINGLETON_SE__dtor(s16);  // list_free_nodes
        } while (1);
    }

    ((SeOwner*)seOwner)->voice_vt = addr_D_00350e48();
    YS__VOICE__dtor_base(seOwner + offsetof(SeOwner, voice_vt));
    YS__OBJ__dtor_base(seOwner);
    u32 t = seOwner;
    (void)t;
    func_00105110(seOwner);
}
}  // namespace n0031ef58

// 0031efe0 (gap; copy of 0x003207a0, was src/anon/tiny_auto80_fptr4.cpp)
namespace n0031efe0 {
u32 YS__OBJ__dtor_base(u32, u32, u32, u32) asm("_Z18YS__OBJ__dtor_basejjjj");
extern u8 D_00350388 asm("D_00350388");
/*TARGET 0031efe0*/
u32 func_0031efe0(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031efe0");
u32 func_0031efe0(u32 vtWordArg, u32 a1, u32 a2, u32 a3) {
    u32 vtWord = vtWordArg, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&D_00350388;
    ((VtWord*)vtWord)->vt = r15;
    u32 (*fp_call4_0016a358)(u32, u32, u32, u32) = YS__OBJ__dtor_base;
    r2 = fp_call4_0016a358(vtWord, r5, r6, r7);
    return r2;
}
}  // namespace n0031efe0

// 0031f008 (was src/anon/batch_w20.cpp)
namespace n0031f008 {
void func_00105110(void*) asm("func_00105110");
void YS__OBJ__dtor_base(void*) asm("YS__OBJ__dtor_base");
extern void* D_00350388[] asm("D_00350388");
/*TARGET 0031f008*/
// 0x002db8a8: definition moved into src/anon/unit_002da040.cpp

// 002ef180: moved to src/anon/unit_002ee8a8.cpp

// 002f0598: moved to src/anon/unit_002efd68.cpp

// 002f0a68: moved to src/naka/libkn/trapfunctions.cpp

void YS__OBJ__dtor_delete(void** p) asm("YS__OBJ__dtor_delete");
// 0x002db8a8: definition moved into src/anon/unit_002da040.cpp

// 002ef180: moved to src/anon/unit_002ee8a8.cpp

// 002f0598: moved to src/anon/unit_002efd68.cpp

// 002f0a68: moved to src/naka/libkn/trapfunctions.cpp

void YS__OBJ__dtor_delete(void** p) {
    *p = D_00350388;
    YS__OBJ__dtor_base(p);
    func_00105110(p);
}
}  // namespace n0031f008

// 0031f040 (gap; copy of 0x00319fb0, was src/anon/auto200_999.cpp)
namespace n0031f040 {
void YS__VOICE__dtor_base(u32) asm("_Z20YS__VOICE__dtor_basej");
void YS__SINGLETON_SE__dtor(u32) asm("_Z22YS__SINGLETON_SE__dtorj");
void YS__OBJ__dtor_base(u32) asm("_Z18YS__OBJ__dtor_basej");
extern u32 ys_stdobj_vtable asm("ys_stdobj_vtable");
extern u32 ys_voice_ee_vtable asm("ys_voice_ee_vtable");
static inline u32 addr_D_003503e0() { return (u32)&ys_stdobj_vtable; }
static inline u32 addr_D_00350e48() { return (u32)&ys_voice_ee_vtable; }
// Destructor body of a game object: destroys its two sound entries, its voice and the
// base object (does not free the memory).
/*TARGET 0031f040*/
void func_0031f040(u32 self) asm("func_0031f040");
void func_0031f040(u32 self) {  // big_obj_dtor
    u32 seOwner = self;
    ((SeOwner*)seOwner)->vt = addr_D_003503e0();

    if (seOwner != (u32)-offsetof(SeOwner, se_nodes)) {
        u32 s16 = seOwner + offsetof(SeOwner, se_nodes[2]);
        u32 s17 = seOwner + offsetof(SeOwner, se_nodes);
        do {
            if (s17 == s16) {
                break;
            }
            s16 -= 12;
            YS__SINGLETON_SE__dtor(s16);  // list_free_nodes
        } while (1);
    }

    ((SeOwner*)seOwner)->voice_vt = addr_D_00350e48();
    YS__VOICE__dtor_base(seOwner + offsetof(SeOwner, voice_vt));
    YS__OBJ__dtor_base(seOwner);
    u32 t = seOwner;
    (void)t;
}
}  // namespace n0031f040

// 0031f0c0 (was src/anon/auto80_199_queue.cpp)
namespace n0031f0c0 {
// Deleting destructor of a standard (generic) object: runs the shared object teardown
// (its two sound entries, its voice and the base object) and frees it.
/*TARGET 0031f0c0*/
void YS__STDOBJ__dtor_delete(u32 self) asm("_Z23YS__STDOBJ__dtor_deletej");
void YS__STDOBJ__dtor_delete(u32 self) {
    u32 seOwner = self;
    ((SeOwner*)seOwner)->vt = addr_D_003503e0();

    if (seOwner != (u32)-offsetof(SeOwner, se_nodes)) {
        u32 s16 = seOwner + offsetof(SeOwner, se_nodes[2]);
        u32 s17 = seOwner + offsetof(SeOwner, se_nodes);
        do {
            if (s17 == s16) {
                break;
            }
            s16 -= 12;
            YS__SINGLETON_SE__dtor(s16);  // list_free_nodes
        } while (1);
    }

    ((SeOwner*)seOwner)->voice_vt = addr_D_00350e48();
    YS__VOICE__dtor_base(seOwner + offsetof(SeOwner, voice_vt));
    YS__OBJ__dtor_base(seOwner);
    u32 t = seOwner;
    (void)t;
    func_00105110(seOwner);
}
}  // namespace n0031f0c0

// 0031f148 (gap)
namespace n0031f148 {
/*TARGET 0031f148*/
u32 func_0031f148(u32 a, u16* b) asm("func_0031f148");
u32 func_0031f148(u32 a, u16* b) { a -= *b; return a; }
}  // namespace n0031f148

// 0031f158 (gap)
namespace n0031f158 {
/*TARGET 0031f158*/
u32 func_0031f158(u32 a, u32* b) asm("func_0031f158");
u32 func_0031f158(u32 a, u32* b) { a -= *b; return a; }
}  // namespace n0031f158

// 0031f168 (was src/anon/batch_w1781_nsa.cpp)
namespace n0031f168 {
// 0x2c7060: moved to src/anon/unit_002c6eb8.cpp


struct W1781Ent616 { u8 d[616]; };
struct W1781Mgr616 { W1781Ent616 ent[64]; s32 list[64]; s32 count; };
// Returns the next pool entry after `p` that is not listed in the manager's used list,
// or 0 when none is left.
/*TARGET 0031f168*/
W1781Ent616* entry_pool_next_unused(W1781Mgr616* m, W1781Ent616* p) asm("entry_pool_next_unused");
W1781Ent616* entry_pool_next_unused(W1781Mgr616* m, W1781Ent616* p) {
    if (p) p++; else p = m->ent;
    while (p < &m->ent[64]) {
        s32 idx = p - m->ent;
        s32 i;
        for (i = 0; i < m->count; i++) {
            if (m->list[i] == idx) { p++; break; }
        }
        if (i == m->count) return p;
    }
    return 0;
}
}  // namespace n0031f168

// 0031f210 (gap; copy of 0x001b0188, was src/anon/unit_001ada38.cpp)
namespace n0031f210 {
u32 YS__ATTACK__dtor_base(u32, u32, u32, u32) asm("_Z21YS__ATTACK__dtor_basejjjj");
extern u8 ys_attack_magic_vtable asm("ys_attack_magic_vtable");
u32 func_0031f210(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031f210");
/*TARGET 0031f210*/
u32 func_0031f210(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0031f210");
u32 func_0031f210(u32 vtWordArg, u32 a1, u32 a2, u32 a3) {
    u32 vtWord = vtWordArg, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&ys_attack_magic_vtable;
    ((VtWord*)vtWord)->vt = r15;
    u32 (*fp_call4_0018d420)(u32, u32, u32, u32) = YS__ATTACK__dtor_base;
    r2 = fp_call4_0018d420(vtWord, r5, r6, r7);
    return r2;
}
}  // namespace n0031f210

// 0031f238 (was src/anon/batch_w21.cpp)
namespace n0031f238 {
void func_00105110(void*) asm("func_00105110");
void YS__ATTACK__dtor_base(void*) asm("YS__ATTACK__dtor_base");
extern u32 ys_attack_magic_vtable asm("ys_attack_magic_vtable");
/*TARGET 0031f238*/
// 0x002df160: definition moved into src/anon/unit_002de3c8.cpp

// 002f0da8: moved to src/naka/libkn/trapfunctions.cpp

// 002f0e60: moved to src/naka/libkn/trapfunctions.cpp

void YS__ATTACK_MAGIC__dtor_delete(void** p) asm("YS__ATTACK_MAGIC__dtor_delete");
// 0x002df160: definition moved into src/anon/unit_002de3c8.cpp

// 002f0da8: moved to src/naka/libkn/trapfunctions.cpp

// 002f0e60: moved to src/naka/libkn/trapfunctions.cpp

void YS__ATTACK_MAGIC__dtor_delete(void** p) {
    *p = &ys_attack_magic_vtable;
    YS__ATTACK__dtor_base(p);
    func_00105110(p);
}
}  // namespace n0031f238

// 0031f270 (gap)
namespace n0031f270 {
/*TARGET 0031f270*/
u8* func_0031f270(u8* d, u8* s) asm("func_0031f270");
u8* func_0031f270(u8* d, u8* s) {
    s += 224;
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
    return d;
}
}  // namespace n0031f270

// 0031f288 (gap)
namespace n0031f288 {
/*TARGET 0031f288*/
u32 func_0031f288(u32 a, u16* b) asm("func_0031f288");
u32 func_0031f288(u32 a, u16* b) { a -= *b; return a; }
}  // namespace n0031f288
