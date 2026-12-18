/*
 * System overview: the ending screen (Tz::Ending).
 * What it does in the game: probably after the credits, shows the ending window with its layout, title, icon
 *   and message text, streams its sound, keeps the parts on their loop animations and then opens one
 *   of two follow-up windows.
 * Main functions: the ending start (func_00284088) and thread (func_00284738), Tz__Ending__Setup/
 *   SoundSetup/SoundBufferFree/Control/LoopAll/LeaveAll, ending_leave_all_if_exist.
 * Globals: ending_layout and the ending work, dk_obj2d_heap, the sprite and sprite message vtables.
 * Connections: the sound stream functions and the Tz layout classes.
 */
// Linked unit 0x00284088-0x00285070 (0x284088 was whole asm; one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "./tiny_auto80_queue_objs.hpp"
#include "./unit_0023f5b8_mcard.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../tozawa/cmenu_newflg.hpp"
#include "../tozawa/cmenu_slbase.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/cmenu_selector.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../tz/ui_accessors.hpp"
#include "../tozawa/cmenu_item.hpp"

// 00284088 (was whole asm, src/anon/asm_00284088.s)
// Init of the ending menu. Plain C++ with real classes: class operator new (menu heap through a
// virtual Alloc), inline constructors calling the out-of-line ones, and `D_x = new T;` statements
// (same idiom as 0x253ba8).
namespace n00284088 {
struct Heap4088 { virtual void* Alloc(u32 size, void* ra); };
struct Sys4088 { u8 pad[20]; Heap4088* heap; };
extern Sys4088* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_sprite_message_vtable[] asm("dk_sprite_message_vtable");
void func_00287b18(s32, s32) asm("func_00287b18");
s32 func_002887c8(void) asm("func_002887c8");
void func_002ba848(s32) asm("func_002ba848");
void dk__BGSE__terminate(void) asm("dk__BGSE__terminate");
void set_flag(void) asm("_ZN2YS13TEST_PROGRESS8set_flagEi");
void TITLE__SetFindClearKH2(s32) asm("TITLE__SetFindClearKH2");
void func_0023f800(void*) asm("func_0023f800");
void func_00323978(void*) asm("func_00323978");
void func_0028d140(void*) asm("func_0028d140");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void* Tz__Select__Alloc(u32) asm("Tz__Select__Alloc");
void select_init_with_tables(void*, s32, s32) asm("select_init_with_tables");
void func_00239700(void*) asm("func_00239700");
s32 func_00103570(void) asm("func_00103570");
void* func_001063c0(u32, s32) asm("func_001063c0");
struct Th4088 { s32 f0; s32 f4; };
Th4088* func_00103eb0(void) asm("func_00103eb0");
void TASK_MANAGER__create_thread(s32, s32, s32, void (*)(void), s32) asm("TASK_MANAGER__create_thread");
void func_00284738(void) asm("_Z13func_00284738j");

struct MenuObj {
    static void* operator new(u32 size) { return dk_obj2d_heap->heap->Alloc(size, 0); }
};
struct Lay28 { u8 b[28]; Lay28() { func_0023f800(this); } static void* operator new(u32 n, s32 sys) { return func_001063c0(n, sys); } };
struct Lay8360 { u8 b[8360]; Lay8360() { func_00323978(this); } static void* operator new(u32 n, s32 sys) { return func_001063c0(n, sys); } };
struct Seq408 : MenuObj, DkSprite {  // dk::Sprite (DkSprite) built in place; MenuObj only supplies operator new
    Seq408() { flags = 0; vt = (u32*)dk_sprite_vtable; func_00239700(&seq); }
};
struct Seq436 : Seq408 {
    s32 f408; u8 pad412[24];
    Seq436() { f408 = 0; vt = (u32*)dk_sprite_message_vtable; }
};
struct Obj56 { u8 b[56]; Obj56(s32 a, s32 c) { select_init_with_tables(this, a, c); } static void* operator new(u32 n) { return Tz__Select__Alloc(n); } };
struct Obj444 : MenuObj { u8 b[444]; Obj444() { func_0028d140(this); } };

extern s32 ending_sound_buffer asm("ending_sound_buffer");
extern Lay28* D_0035f2c4 asm("D_0035f2c4");
extern s32 ending_layout asm("ending_layout");
extern Lay8360* ending_work asm("ending_work");
extern u8 D_0035f2d0 asm("D_0035f2d0");
extern s32 D_0035f2d4 asm("D_0035f2d4");
extern Seq436* ending_win_msg asm("ending_win_msg");
extern Obj56* ending_sel asm("ending_sel");
extern Obj444* D_0035f2e0 asm("D_0035f2e0");

// Starts the ending screen: sets the menu mode; on first run stops the sound, ends the
// background sound and sets the "game cleared" title flag; then allocates the ending
// layouts, work, window, select and starts its menu thread.
void func_00284088(void) asm("func_00284088");
void func_00284088(void) {
    func_00287b18(4, 3);
    if (!func_002887c8()) {
        func_002ba848(960);
        dk__BGSE__terminate();
        ending_sound_buffer = 0;
        set_flag();
        TITLE__SetFindClearKH2(1);
    }
    D_0035f2c4 = new (func_00103570()) Lay28;
    ending_layout = 0;
    ending_work = new (func_00103570()) Lay8360;
    D_0035f2d0 = 0;
    ending_win_msg = new Seq436;
    ending_sel = new Obj56(2, 0);
    D_0035f2e0 = new Obj444;
    D_0035f2d4 = 0;
    func_00287bd0(0, 0);
    TASK_MANAGER__create_thread(func_00103eb0()->f4, 0, 2000, func_00284738, 4096);
}
}  // namespace n00284088

// 00284220 (was src/anon/perm_00284220.cpp)
namespace n00284220 {
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef void (*W1572_VFn)(void *);
typedef struct W1572_VObj
{
  W1572_VFn *vt;
} W1572_VObj;
extern W1572_VObj *D_0035f2c4 asm("D_0035f2c4");
extern W1572_VObj *ending_layout asm("ending_layout");
extern u8 *ending_work asm("ending_work");
extern s32 D_0035f2d4 asm("D_0035f2d4");
extern W1572_VObj *ending_win_msg asm("ending_win_msg");
extern s32 ending_sel asm("ending_sel");
extern W1572_VObj *D_0035f2e0 asm("D_0035f2e0");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
void func_00285460(void) asm("func_00285460");
void Tz__Ending__SoundBufferFree(void) asm("Tz__Ending__SoundBufferFree");
void dk__Sprite__dtor_2(void *) asm("dk__Sprite__dtor_2");
void func_00239870(void *) asm("func_00239870");
void dk__Obj2D__dtor_base(void *) asm("dk__Obj2D__dtor_base");
void func_00106420(void *) asm("func_00106420");
void func_00288b00(s32) asm("func_00288b00");
void Tz__Select__Free(s32) asm("Tz__Select__Free");
// Frees the ending window: its sound buffer, sprites, 2D objects and list.
/*TARGET 00284220*/
void ending_free_window(void) asm("ending_free_window");
void ending_free_window(void)
{
  u8 *o;
  W1572_VObj *p;
  W1572_VObj *q;
  s32 h;
  if (o)
  {
    func_00285460();
  }
  else
  {
    func_00285460();
  }
  if (D_0035f2d4 != 1)
  {
    Tz__Ending__SoundBufferFree();
  }
  if (D_0035f2c4)
  {
    D_0035f2c4->vt[1](D_0035f2c4);
    D_0035f2c4 = 0;
  }
  if (ending_layout)
  {
    ending_layout->vt[4](ending_layout);
    ending_layout = 0;
  }
  o = ending_work;
  if (o)
  {
    if (o + 4360)
    {
      p = (W1572_VObj *) (o + 7848);
      top1:
      if (((W1572_VObj *) (o + 4360)) == p)
      {
        goto out1;
      }

      p = (W1572_VObj *) (((u8 *) p) - 436);
      p->vt[3](p);
      goto top1;
    }
    out1:
    if (o + 872)
    {
      q = (W1572_VObj *) (o + 4360);
      top2:
      if (((W1572_VObj *) (o + 872)) == q)
      {
        goto out2;
      }

      q = (W1572_VObj *) (((u8 *) q) - 436);
      q->vt[3](q);
      goto top2;
    }

    out2:
    dk__Sprite__dtor_2(o + 436);

    *((u32 *) o) = (u32) dk_sprite_vtable;
    func_00239870(o + 24);
    dk__Obj2D__dtor_base(o);
    func_00106420(o);
    ending_work = 0;
  }
  if (ending_win_msg)
  {
    ending_win_msg->vt[4](ending_win_msg);
    ending_win_msg = 0;
  }
  h = ending_sel;
  if (h)
  {
    func_00288b00(h);
    Tz__Select__Free(h);
    ending_sel = 0;
  }
  if (D_0035f2e0)
  {
    D_0035f2e0->vt[4](D_0035f2e0);
    D_0035f2e0 = 0;
  }
}
}  // namespace n00284220

// 002843c0 (was src/anon/tiny_auto80_queue.cpp)
namespace n002843c0 {
u32 Tz__Ending__LeaveAll(...) asm("Tz__Ending__LeaveAll");
u32 Tz__Ending__isExistAll(...) asm("Tz__Ending__isExistAll");
// Leaves the ending screens when any of them still exists.
/*TARGET 002843c0*/
void ending_leave_all_if_exist(void) asm("_Z25ending_leave_all_if_existv");
void ending_leave_all_if_exist(void) {
    if (Tz__Ending__isExistAll() != 0u) {
        Tz__Ending__LeaveAll();
    }
}
}  // namespace n002843c0

// 002843e8 (was src/anon/batch_w269.cpp)
namespace n002843e8 {
typedef void (*VF269)(u8*);
#define VCALL269(p) ((*(VF269*)(*(u8**)(p) + 20))(p))
extern u8* ending_layout asm("ending_layout");
extern u8* ending_work asm("ending_work");
extern u8* ending_win_msg asm("ending_win_msg");
extern u8* ending_sel asm("ending_sel");
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
void func_00139510(u8*) asm("func_00139510");
s32 func_0028acc8(u8*) asm("func_0028acc8");
void func_0028abe0(u8*) asm("func_0028abe0");
// Closes every part of the ending screen: layout, sprites, message window and selection
// list.
/*TARGET 002843e8*/
void Tz__Ending__LeaveAll(void) asm("Tz__Ending__LeaveAll");
void Tz__Ending__LeaveAll(void) {
    s32 i;
    if (dk_obj2d_is_registered(ending_layout)) VCALL269(ending_layout);
    if (dk_obj2d_is_registered(ending_work)) func_00139510(ending_work);
    if (dk_obj2d_is_registered(ending_work + 436)) func_00139510(ending_work + 436);
    for (i = 0; i < 8; i++) {
        if (dk_obj2d_is_registered(ending_work + i * 436 + 872)) VCALL269(ending_work + i * 436 + 872);
        if (dk_obj2d_is_registered(ending_work + i * 436 + 4360)) VCALL269(ending_work + i * 436 + 4360);
    }
    if (dk_obj2d_is_registered(ending_win_msg)) VCALL269(ending_win_msg);
    if (func_0028acc8(ending_sel)) func_0028abe0(ending_sel);
}
}  // namespace n002843e8

// 00284538 (was src/anon/batch_w94.cpp)
namespace n00284538 {
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_0028acc8(void*) asm("func_0028acc8");
extern u8* ending_layout asm("ending_layout");
extern u8* ending_work asm("ending_work");
extern u8* ending_win_msg asm("ending_win_msg");
extern u8* ending_sel asm("ending_sel");
typedef void (*VFn284)(u8*);
#define VCALL20(o) (*(VFn284*)(*(u8**)(o) + 20))(o)
// Returns nonzero while any part of the ending screen still exists (layout, work
// sprites, window message, select); also hides the 16 row sprites on the way.
/*TARGET 00284538*/
s32 Tz__Ending__isExistAll(void) asm("Tz__Ending__isExistAll");
s32 Tz__Ending__isExistAll(void) {
    s32 r = dk_obj2d_is_registered(ending_layout);
    if (r) goto out;
    r = dk_obj2d_is_registered(ending_work);
    if (r) goto out;
    r = dk_obj2d_is_registered(ending_work + 436);
    if (r) goto out;
    for (s32 i = 0; i < 8; i++) {
        if (dk_obj2d_is_registered(ending_work + i * 436 + 872)) VCALL20(ending_work + i * 436 + 872);
        if (dk_obj2d_is_registered(ending_work + i * 436 + 4360)) VCALL20(ending_work + i * 436 + 4360);
    }
    if (r) goto out;
    r = dk_obj2d_is_registered(ending_win_msg);
    if (r) goto out;
    r = func_0028acc8(ending_sel);
out:
    return r;
}
}  // namespace n00284538

// 00284650 (was src/anon/batch_w86.cpp)
namespace n00284650 {
struct Item { u8 p[436]; };
struct Tri { s8 a, b, anim; };
extern void* ending_layout asm("ending_layout");
extern Item* ending_work asm("ending_work");
extern Tri D_00374360[] asm("D_00374360");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_002854c0(void) asm("func_002854c0");
void func_0023f070(void*, s32, s32) asm("func_0023f070");
void func_00138c10(void*, s32) asm("func_00138c10");
// Ending screen loop: keeps the layout and its sprites on their loop animations.
/*TARGET 00284650*/
void Tz__Ending__LoopAll(void) asm("Tz__Ending__LoopAll");
void Tz__Ending__LoopAll(void)
{
    dk_obj2d_is_registered(ending_layout);
    func_0023f070(ending_layout, D_00374360[func_002854c0()].anim, -1);
    dk_obj2d_is_registered(&ending_work[0]);
    func_00138c10(&ending_work[0], 2);
    dk_obj2d_is_registered(&ending_work[1]);
    func_00138c10(&ending_work[1], 8);
    for (s32 i = 0; i < 8; i++) {
        dk_obj2d_is_registered(&ending_work[i + 2]);
        func_00138c10(&ending_work[i + 2], 5);
    }
}
}  // namespace n00284650

// 00284738 (was src/anon/auto80_199_queue.cpp)
namespace n00284738 {
// 0x0016fba0: definition moved into src/anon/unit_0016e8f8.cpp

void func_00170888(u32 a0) asm("_Z13func_00170888j");
// Thread of the ending screen: waits for the cache, loads the data, sets up the ending
// and its sound, then runs its control loop.
/*TARGET 00284738*/
void func_00284738(u32 a0) asm("_Z13func_00284738j");
void func_00284738(u32 a0) {
    u32 s0 = a0;

    if (YS__CACHE_BUFF__IsFlushing(s0) != 0) {
        func_00170888(s0);
    }

    ending_load_menu_file();
    func_00170888(s0);
    func_00102448(s0, 1);
    ending_init_info_and_layout();
    Tz__Ending__Setup();

    if (D_0035f2d0 == 0) {
        Tz__Ending__SoundSetup();
    }

    while (1) {
        YI__IMAGE_CACHE__Clear();  // clear_64_entries_24
        if (Tz__Ending__Control() != 0) {
            return;
        }
        Tz__Ending__Draw();
        func_00102448(s0, 0);
    }
}
}  // namespace n00284738

// 002847e0 (was src/anon/batch_w1715_nsa.cpp)
namespace n002847e0 {
struct W1715_Sub { u8 pad[0xb8]; u32 flags; };
struct W1715_Sprite {
    u8 pad0[0x18];
    W1715_Sub sub;          /* 0x18 */
    u8 pad1[0x195 - 0x18 - 0xbc];
    u8 visible;             /* 0x195 */
    u8 pad2[2];
    s32 text;               /* 0x198 */
    u8 pad3[0x1b0 - 0x19c];
    s32 mode;               /* 0x1b0 */
};
struct W1715_Menu {
    W1715_Sprite title;         /* 0x0 */
    W1715_Sprite frame;         /* 0x1b4 */
    W1715_Sprite icon[8];       /* 0x368 */
    W1715_Sprite label[8];      /* 0x1108 */
    char buf[8][64];            /* 0x1ea8: text lines */
};
struct W1715_Pos { s8 x; s8 pad; s8 y; };
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern void* D_0035f2c4 asm("D_0035f2c4");
extern u8* ending_layout asm("ending_layout");
extern W1715_Menu* ending_work asm("ending_work");
extern u8 D_0035f2d0 asm("D_0035f2d0");
extern W1715_Pos D_00374360[] asm("D_00374360");
extern u16 D_00374388[] asm("D_00374388");
extern u16 D_00374398[] asm("D_00374398");
extern u16 D_003743a0[] asm("D_003743a0");
extern u8 D_003743b0[] asm("D_003743b0");
extern u16 D_003743b8[] asm("D_003743b8");
extern char str_d_percent_ending[] asm("str_d_percent_ending");
extern char str_d_ending[] asm("str_d_ending");
extern char str_space_d_ending[] asm("str_space_d_ending");
void func_002854b0(void) asm("func_002854b0");
u8* menu_alloc_caller(u32) asm("menu_alloc_caller");
void func_0031a838(u8*) asm("func_0031a838");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(u8*) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
void YI__LAYOUT__LAYOUT(u8*) asm("YI__LAYOUT__LAYOUT");
s32 func_002854c0(void) asm("func_002854c0");
s32 func_0023f948(void*, s32) asm("func_0023f948");
s32 func_0023f908(void*, s32) asm("func_0023f908");
void Tz__MenuUtil__CreateLay(u8*, s32, s32, s32, s32, s32, s32, s32, s32) asm("Tz__MenuUtil__CreateLay");
void Tz__Layout__SetImageCache(u8*) asm("Tz__Layout__SetImageCache");
void func_0028d980(W1715_Sprite*, s32, s32, s32, u8*, s32, s32, s32, s32) asm("func_0028d980");
void func_00139620(W1715_Sprite*) asm("func_00139620");
void func_001395f8(W1715_Sprite*) asm("func_001395f8");
s32 YS__MESSAGE__Get(u32) asm("YS__MESSAGE__Get");
void memset(void*, s32, s32) asm("memset");
s32 func_0023aa78(W1715_Sub*) asm("func_0023aa78");
s32 func_0023aa18(W1715_Sub*) asm("func_0023aa18");
s32 func_0023aa38(W1715_Sub*) asm("func_0023aa38");
void func_00138c68(W1715_Sprite*, s32, s32) asm("func_00138c68");
void func_0028dcc0(W1715_Sprite*, W1715_Sprite*) asm("func_0028dcc0");
u8* func_001058e8(void) asm("func_001058e8");
s32 func_00105868(u8*) asm("func_00105868");
void func_00192c90(s32, char*) asm("func_00192c90");
s32 func_00192c40(s32, char*) asm("func_00192c40");
char* YS__MESSAGE__Sprintf(char*, const char*, s32) asm("YS__MESSAGE__Sprintf");
s32 func_00192b30(char*) asm("func_00192b30");
s32 func_00276fd0(void) asm("func_00276fd0");
f32 ryj__SAVERAM_GUMIBATTLE__get_all_treasure_complete(u8*) asm("ryj__SAVERAM_GUMIBATTLE__get_all_treasure_complete");
s32 func_002887c8(void) asm("func_002887c8");
void Tz__Ending__LoopAll(void) asm("Tz__Ending__LoopAll");
void func_00288750(void (*)(void)) asm("func_00288750");
static inline void W1715_SetFlag(W1715_Sub* s) { s->flags |= 8; }
// Sets up the ending window: loads its layout, title, icon and message text.
/*TARGET 002847e0*/
void Tz__Ending__Setup(void) asm("Tz__Ending__Setup");
void Tz__Ending__Setup(void)
{
    s32 i, n, best, bi;
    s32 off;
    u16* tbl;
    u8* o = menu_alloc_caller(0xa0);
    *(u8**)o = dk_obj2d_vtable;
    func_0031a838(o + 12);
    *(u8**)o = tz_layout_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(o + 24);
    YI__LAYOUT__LAYOUT(o + 48);
    ending_layout = o;
    best = func_002854c0();
    s32 a = func_0023f948(D_0035f2c4, 0);
    s32 b = func_0023f908(D_0035f2c4, 0);
    Tz__MenuUtil__CreateLay(ending_layout, 30002, 0, 0, D_00374360[best].x, D_00374360[best].y, a, b, 0);
    Tz__Layout__SetImageCache(ending_layout);

    W1715_Sprite* s = &ending_work->title;
    func_0028d980(s, 30011, 1, 1, ending_layout, 1, 2, -1, 0);
    func_00139620(s);
    func_001395f8(s);
    s->mode = 2;
    s->text = YS__MESSAGE__Get(0xcc24);
    s->visible = 1;
    W1715_SetFlag(&s->sub);

    s = &ending_work->frame;
    func_0028d980(s, 30011, 1, 1, ending_layout, 7, 8, -1, 0);
    func_00139620(s);
    func_001395f8(s);
    s->mode = 2;
    s->text = YS__MESSAGE__Get(0xcebf);
    s->visible = 1;
    W1715_SetFlag(&s->sub);

    memset(ending_work->buf, 0, 0x200);
    tbl = D_00374388;
    off = 0;
    for (i = 0; i < 8; i++) {
        s = (W1715_Sprite*)((u8*)ending_work->icon + off);
        func_0028d980(s, 30011, 1, 1, ending_layout, 4, 5, -1, 0);
        s32 h = func_0023aa78(&s->sub);
        s32 x = func_0023aa18(&s->sub);
        s32 y = func_0023aa38(&s->sub);
        func_00138c68(s, 0, h * i);
        func_00139620(s);
        func_001395f8(s);
        s->text = YS__MESSAGE__Get(*tbl++);
        s->visible = 1;
        W1715_SetFlag(&s->sub);

        s = (W1715_Sprite*)((u8*)ending_work->label + off);
        func_0028d980(s, 30012, 1, 1, ending_layout, 10, -1, -1, 0);
        func_0028dcc0(s, (W1715_Sprite*)((u8*)ending_work->icon + off));
        off += sizeof(W1715_Sprite);
        func_00139620(s);
        func_001395f8(s);
        s->mode = 1;
        func_00138c68(s, x, y);
        s->text = (s32)ending_work->buf[i];
        s->visible = 1;
        W1715_SetFlag(&s->sub);
    }

    u8* sv = func_001058e8();
    u16* st = (u16*)(sv + 0x3fce);
    char* p = ending_work->buf[0];
    n = func_00105868(func_001058e8());
    func_00192c90(YS__MESSAGE__Get(D_00374398[n]), p);
    p = ending_work->buf[1];
    YS__MESSAGE__Sprintf(p, str_d_percent_ending, func_00276fd0());
    p = ending_work->buf[2];
    YS__MESSAGE__Sprintf(p, str_d_percent_ending, (s32)ryj__SAVERAM_GUMIBATTLE__get_all_treasure_complete(func_001058e8() + 0x100e0));
    p = ending_work->buf[3];
    n = func_00192b30(YS__MESSAGE__Sprintf(p, str_d_ending, st[1]));
    func_00192c90(YS__MESSAGE__Get(0xcc20), p + n);
    p = ending_work->buf[4];
    n = func_00192b30(YS__MESSAGE__Sprintf(p, str_d_ending, ((McSaveBuf*)func_001058e8())->field_3db2));
    func_00192c90(YS__MESSAGE__Get(0xcc20), p + n);

    best = -1;
    bi = 0;
    p = ending_work->buf[5];
    for (i = 1; i < 7; i++) {
        if (best < st[3 + i]) {
            best = st[3 + i];
            bi = i;
        }
    }
    n = func_00192c40(YS__MESSAGE__Get(D_003743a0[bi]), p);
    n += func_00192b30(YS__MESSAGE__Sprintf(p + n, str_space_d_ending, best));
    func_00192c90(YS__MESSAGE__Get(0xcc20), p + n);

    p = ending_work->buf[6];
    n = func_00192b30(YS__MESSAGE__Sprintf(p, str_d_ending, st[9]));
    func_00192c90(YS__MESSAGE__Get(0xcc20), p + n);

    best = -1;
    bi = 0;
    p = ending_work->buf[7];
    i = 0;
    do {
        u8 c = D_003743b0[i];
        if (best < st[10 + c]) {
            best = st[10 + c];
            bi = c;
        }
    } while (++i < 4);
    n = func_00192c40(YS__MESSAGE__Get(D_003743b8[bi]), p);
    n += func_00192b30(YS__MESSAGE__Sprintf(p + n, str_space_d_ending, best));
    func_00192c90(YS__MESSAGE__Get(0xcc20), p + n);

    if (func_002887c8()) {
        Tz__Ending__LoopAll();
        D_0035f2d0 = 1;
        func_00288750(func_002854b0);
    }
}
}  // namespace n002847e0

// 00284e40 (was src/anon/batch_w44.cpp)
namespace n00284e40 {
typedef u32 (*AllocFn)(void*, u32, s32);
void* func_00103580(void) asm("func_00103580");
void sound_stream_init(u32) asm("sound_stream_init");
void sound_stream_start(void*, s32, s32, s32) asm("sound_stream_start");
// 0x00269ef8: definition moved into src/anon/unit_00269a60.cpp

extern u32 ending_sound_buffer asm("ending_sound_buffer");
extern u8 str_vagstream_end_piano_vas[] asm("str_vagstream_end_piano_vas");
// Ending credits: allocates and starts the sound stream.
/*TARGET 00284e40*/
void Tz__Ending__SoundSetup(void) asm("Tz__Ending__SoundSetup");
void Tz__Ending__SoundSetup(void) {
    void** o = (void**)func_00103580();
    u32 v = (**(AllocFn**)o)(o, 0x48800, 0);
    u32 a = (v + 63) & ~63;
    ending_sound_buffer = v;
    sound_stream_init(a);
    sound_stream_start(str_vagstream_end_piano_vas, 16383, 0, 0);
}
}  // namespace n00284e40

// 00284ea8 (was src/anon/batch_w25.cpp)
namespace n00284ea8 {
struct VObj { void (**vt)(...); };
typedef void (*VFn)(void*, void*);
extern u32 ending_sound_buffer asm("ending_sound_buffer");
void global_cleanup(void) asm("global_cleanup");
VObj* func_00103580(void) asm("func_00103580");
// Ending: cleans up and frees the ending sound buffer.
/*TARGET 00284ea8*/
void Tz__Ending__SoundBufferFree(void) asm("Tz__Ending__SoundBufferFree");
void Tz__Ending__SoundBufferFree(void) {
    global_cleanup();
    VObj* o = func_00103580();
    ((VFn)o->vt[1])(o, (void*)ending_sound_buffer);
    ending_sound_buffer = 0;
}
}  // namespace n00284ea8

// 00284ef0 (was src/anon/batch_w87.cpp)
namespace n00284ef0 {
// ---- 0x284ef0 ----
void Tz__MenuBase__SaveMode(void) asm("Tz__MenuBase__SaveMode");
// copy_globals_3words
s32 func_00287db0(void) asm("func_00287db0");
extern s32 D_0035f2d4 asm("D_0035f2d4");
extern u8 D_0035f2d0 asm("D_0035f2d0");
s32 Tz__Ending__isExistAll(void) asm("Tz__Ending__isExistAll");
u8* func_0014aba8(void) asm("func_0014aba8");
void Tz__Ending__LeaveAll(void) asm("Tz__Ending__LeaveAll");
void MENU__pauseExit(void) asm("MENU__pauseExit");
s32 func_00287bc0(void) asm("func_00287bc0");
void Tz__Ending__CtrlInfo(void) asm("Tz__Ending__CtrlInfo");
void ending_open_followup_window(void) asm("ending_open_followup_window");
// Ending screen control: when closing, waits for all parts to go (leaving them after the
// fade in phase 2), then leaves the pause menu and returns 1; otherwise runs the top or
// info page.
/*TARGET 00284ef0*/
s32 Tz__Ending__Control(void) asm("Tz__Ending__Control");
s32 Tz__Ending__Control(void) {
    Tz__MenuBase__SaveMode();  // copy_globals_3words
    if (func_00287db0()) {
        if (D_0035f2d4 == 2 && Tz__Ending__isExistAll()) {
            if ((((Obj_0014aba8*)func_0014aba8())->v252 ^ 4) == 0) Tz__Ending__LeaveAll();
            return 0;
        }
        if (Tz__Ending__isExistAll()) return 0;
        MENU__pauseExit();
        return 1;
    }
    if (D_0035f2d0) return 0;
    switch (func_00287bc0()) {
    case 0: ending_open_followup_window(); break;
    case 1: case 2: Tz__Ending__CtrlInfo(); break;
    }
    return 0;
}
}  // namespace n00284ef0

// 00284fd8 (was src/anon/batch_w64.cpp)
namespace n00284fd8 {
// 0x002630d8: definition moved into src/anon/unit_0025f6b8.cpp

// ---------------------------------------------------------------------------
u8* func_00167f18(s32) asm("func_00167f18");
extern u8* ending_work asm("ending_work");
void func_00242618(s32, s32) asm("func_00242618");
void Tz__Ending__CreateWin(s32, s32) asm("Tz__Ending__CreateWin");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
// After the ending window's animation reaches state 8, opens one of two follow-up
// windows (messages 0xceca or 0xcecb) depending on the event flags 4 or 8 and switches
// menu mode.
/*TARGET 00284fd8*/
void ending_open_followup_window(void) asm("ending_open_followup_window");
void ending_open_followup_window(void) {
    Ta80Obj167f18* v = (Ta80Obj167f18*)func_00167f18(0);
    if (((DkSprite*)(ending_work + 436))->anim != 8) return;
    u64 fl = v->field_8;
    if (fl & 4) {
        func_00242618(8, 1);
        Tz__Ending__CreateWin(0xceca, 0);
        func_00287bd0(1, 0);
        func_00287cc0(0);
    } else if (fl & 8) {
        func_00242618(8, 1);
        Tz__Ending__CreateWin(0xcecb, 1);
        func_00287bd0(2, 0);
        func_00287cc0(0);
    }
}
}  // namespace n00284fd8

