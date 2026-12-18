/*
 * System overview: event (cutscene) commands, second group.
 * What it does in the game: the event script commands that show or hide background groups, turn
 * the widescreen mask on, set wall clipping, show timed or wait-for-button message boxes, and
 * start, sequence and delete effects (.pax files) during a cutscene; spline helpers move things
 * along hermite and B-spline curves.
 * Main functions: sa::EVENT::set_bin_bg_grupe, set_bin_wide_mask/set_bin_wide/initWide/isWide,
 * set_bin_wall_clip, initMessage/ensureMessage, set_bin_seq_mes/set_bin_seq_wait_message,
 * set_bin_effect_delete/set_effect_seq/effectCallback/effect_read_set/leaveAllEffect,
 * getPaxFileName; event_hermite_eval/event_bspline_eval/event_spline_eval_segment.
 * Connections: the event core (unit_00224780.cpp) and src/sasa/event_layout.cpp; probably uses
 * ryj::PAX for the effects (getPaxFileName).
 */
// Linked unit 0x0022d358-0x002302c0 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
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
#include "../sasa/event.hpp"
#include "../tozawa/menu_sound.hpp"
#include "./unit_0022d358_structs.hpp"
#include "./unit_00224780_structs.hpp"  // ReadWk

// 0022d358 (was src/anon/tiny_auto80_queue.cpp)
namespace n0022d358 {
extern u8 D_0035de44 asm("D_0035de44");
void sa__EVENT__fixAlloc(...) asm("sa__EVENT__fixAlloc");
// 0x0013f330: definition moved into src/anon/unit_0013ef70.cpp

extern "C" u32 func_00102448(...) asm("func_00102448");
// 0022d238: moved to src/sasa/event_layout.cpp (linked unit)

extern "C" u32 YS__EVENT__IsExecPreEvent(...) asm("YS__EVENT__IsExecPreEvent");
// Event start task: waits until the pre-event has finished, then sets the event flag and
// allocates event memory.
/*TARGET 0022d358*/
void func_0022d358(u32 a0) asm("_Z13func_0022d358j");
void func_0022d358(u32 a0) {
    u32 s0 = a0;
    while (true) {
        if (YS__EVENT__IsExecPreEvent() == 0) {
            break;
        }
        func_00102448(s0, 0);
    }
    *(u8*)((u8*)&D_0035de44) = 1;
    sa__EVENT__fixAlloc();
}
}  // namespace n0022d358

// 0022d3a8 (was src/anon/tiny_more2.cpp)
namespace n0022d3a8 {
extern u32 D_0035de40 asm("D_0035de40");
/*TARGET 0022d3a8*/
void sa__EVENT__system_start(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z23sa__EVENT__system_startjjjj");
void sa__EVENT__system_start(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; s32 v=((EvCmd*)a0)->start_id; D_0035de40=(u32)v; }
}  // namespace n0022d3a8

// 0022d3b8 (was src/anon/tiny_more2.cpp)
namespace n0022d3b8 {
extern u32 sa_event_end_frame asm("sa_event_end_frame");
/*TARGET 0022d3b8*/
void sa__EVENT__seq_event_end_frame(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z30sa__EVENT__seq_event_end_framejjjj");
void sa__EVENT__seq_event_end_frame(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; s32 v=((EvCmd*)a0)->start_id; sa_event_end_frame=(u32)v; }
}  // namespace n0022d3b8

// 0022d3c8 (was src/anon/auto80_199_queue.cpp)
namespace n0022d3c8 {
/*TARGET 0022d3c8*/
// 0022d288: moved to src/sasa/event_layout.cpp (linked unit)

void func_0022d3c8(u32 a0) asm("_Z13func_0022d3c8j");
// 0022d288: moved to src/sasa/event_layout.cpp (linked unit)

void func_0022d3c8(u32 a0) {
    u32 s17 = a0;
    f32 f0;
    f32 f12;
    f32 f13;
    f32 f14;
    f32 f20;

    if (sa__EVENT__checkStart(((EvCmdU*)a0)->start_id) != 0) {
        return;
    }
    if (sa__EVENT__isJumpMode(((EvCmdU*)s17)->start_id) != 0) {  // flag_query_by_index
        return;
    }
    f0 = func_00227c78(s17 + 8);
    f20 = f0;
    f13 = f0;
    f14 = (f32)(((EvCmdU*)s17)->arg_6);
    f12 = D_0035de48;
    func_0014cde0(f12, f13, f14);
    D_0035de48 = f20;
}
}  // namespace n0022d3c8

// 0022d440 (was src/anon/batch_w1781_nsa.cpp)
namespace n0022d440 {
// 00228918: moved to src/anon/unit_00228618.cpp (linked unit)

struct W1781VObj {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10();
};
struct W1781Ent40 { s32 a; s32 b; W1781VObj* obj; u8 pad[28]; };
extern W1781Ent40* sa_event_entry_pool asm("sa_event_entry_pool");
void YS__OBJ__is_valid(W1781VObj*) asm("YS__OBJ__is_valid");
void sa__EVENT__clearMotionCtrlWk(s32) asm("sa__EVENT__clearMotionCtrlWk");
// Removes every actor of an event: calls each entry object's leave method and clears its
// motion control slot.
/*TARGET 0022d440*/
void sa__EVENT__leaveAllActor(void) asm("sa__EVENT__leaveAllActor");
void sa__EVENT__leaveAllActor(void) {
    if (sa_event_entry_pool != 0) {
        for (s32 i = 0; i < 96; i++) {
            if (sa_event_entry_pool[i].obj != 0) {
                YS__OBJ__is_valid(sa_event_entry_pool[i].obj);
                sa_event_entry_pool[i].obj->v10();
                sa_event_entry_pool[i].obj = 0;
                sa__EVENT__clearMotionCtrlWk(sa_event_entry_pool[i].b);
            }
        }
    }
}
}  // namespace n0022d440

// 0022d4e8 (was src/anon/batch_w238.cpp)
namespace n0022d4e8 {
extern void sa__EVENT__chara_read_set(void*, s32, s32) asm("sa__EVENT__chara_read_set");
extern char* sa_event_entry_pool asm("sa_event_entry_pool");
struct EE_22d4e8 { s32 a; s32 b; char pad[14]; u8 f; char z[17]; };
// Reloads the actors of an event: re-reads the character file of each active entry
// flagged in the list.
/*TARGET 0022d4e8*/
void sa__EVENT__reloadActor(char* a) asm("sa__EVENT__reloadActor");
void sa__EVENT__reloadActor(char* a) {
    if (sa_event_entry_pool) {
        for (s32 i = 0; i < 96; i++) {
            EE_22d4e8* e = (EE_22d4e8*)((u32)(i * 40) + (u32)sa_event_entry_pool);
            s32 x = e->a;
            if (x == -1) continue;
            s32 y = e->b;
            if (a[y + 6] != 0 && e->f == 1)
                sa__EVENT__chara_read_set((char*)e + 23, x, y);
        }
    }
}
}  // namespace n0022d4e8

// 0022d598 (was src/anon/auto80_199_queue.cpp)
namespace n0022d598 {
// 0x0016fba0: definition moved into src/anon/unit_0016e8f8.cpp

void func_00170888(u32 a0) asm("_Z13func_00170888j");
// Event command: reloads the event actors: hides them all, waits, frees memory and loads
// them again.
/*TARGET 0022d598*/
void func_0022d598(u32 evCmd, u32 a1) asm("_Z13func_0022d598jj");
void func_0022d598(u32 evCmd, u32 a1) {
    u32 s16v = evCmd;
    u32 s17 = a1;

    if (sa__EVENT__checkStart(((EvCmd*)evCmd)->start_id) != 0) {
        return;
    }
    sa__EVENT__leaveAllActor();
    sa__EVENT__waitMessageOn();
    func_00102448(s17, 2);
    func_00170320(-200);
    sa__EVENT__reloadActor(s16v);
    func_00170888(s17);
    sa__EVENT__waitMessageOff();
}
}  // namespace n0022d598

// 0022d618 (was src/anon/auto80_199_queue.cpp)
namespace n0022d618 {
// Event command: shows (arg 7 set) or hides map background group arg 6.
/*TARGET 0022d618*/
void sa__EVENT__set_bin_bg_grupe(u32 evCmd) asm("_Z27sa__EVENT__set_bin_bg_grupej");
void sa__EVENT__set_bin_bg_grupe(u32 evCmd) {
    EvCmdB* s16v = (EvCmdB*)evCmd;
    s32 a4;

    if (sa__EVENT__checkStart(((EvCmd*)evCmd)->start_id) != 0) {
        return;
    }
    if (s16v->arg_7 == 0) {
        func_0015ee10(s16v->arg_6);
        return;
    }
    a4 = s16v->arg_6;
    if (dk__Map__isOnGroup(a4) != 0) {  // test_bit_global64
        return;
    }
    func_0015ee90(s16v->arg_6);
}
}  // namespace n0022d618

// 0022d688 (was src/anon/tiny_auto80_queue.cpp)
namespace n0022d688 {
extern u8 sa_event_wide_on asm("sa_event_wide_on");
u32 get_data_359840(...) asm("get_data_359840");
// get_data_359840
extern "C" u32 get_data_359950(...) asm("get_data_359950");
u32 dk__Fade__fadeIn(...) asm("dk__Fade__fadeIn");
// Event command: fades in the wide screen masks and clears the wide flag.
/*TARGET 0022d688*/
void sa__EVENT__set_bin_wide_mask() asm("_Z28sa__EVENT__set_bin_wide_maskv");
void sa__EVENT__set_bin_wide_mask() {
    u32 v0 = get_data_359840();  // get_data_359840
    dk__Fade__fadeIn(v0, 1, 0);
    v0 = get_data_359950();  // get_data_359950
    dk__Fade__fadeIn(v0, 1, 0);
    *(u8*)((u8*)&sa_event_wide_on) = 0;
}
}  // namespace n0022d688

// 0022d6d8 (was src/sasa/event.cpp)
namespace sa { // method 0022d6d8
extern u8 sa_event_wide_on asm("sa_event_wide_on");
u32 get_data_359840(...) asm("get_data_359840");
// get_data_359840
extern "C" u32 get_data_359950(...) asm("get_data_359950");
// get_data_359950
extern "C" void func_0014aa58(...) asm("func_0014aa58");
// Turns on the cutscene wide-screen bars: starts both bar fades (func_0014aa58 with 1, 0) and sets
// the wide flag.
/*TARGET 0022d6d8*/
void EVENT::wide_on() {
    u32 v0 = get_data_359840();  // get_data_359840
    func_0014aa58(v0, 1, 0);
    v0 = get_data_359950();  // get_data_359950
    func_0014aa58(v0, 1, 0);
    *(u8*)((u8*)&sa_event_wide_on) = 1;
}
}  // sa

// 0022d728 (was src/anon/tiny_auto80_queue.cpp)
namespace n0022d728 {
u32 sa__EVENT__checkStart(...) asm("sa__EVENT__checkStart");
void sa__EVENT__set_bin_wide_mask() asm("_Z28sa__EVENT__set_bin_wide_maskv");
void func_0022d6d8() asm("_ZN2sa5EVENT7wide_onEv");
// Event command: turns the widescreen (letterbox) mask on or off.
/*TARGET 0022d728*/
void sa__EVENT__set_bin_wide(u8* evCmd) asm("_Z23sa__EVENT__set_bin_widePh");
void sa__EVENT__set_bin_wide(u8* evCmd) {
    u8* s0 = evCmd;
    if (sa__EVENT__checkStart((u32)((EvCmd*)evCmd)->start_id) != 0) {
        return;
    }
    if (((EvCmd*)s0)->arg_6 == 0) {
        sa__EVENT__set_bin_wide_mask();
    } else {
        func_0022d6d8();
    }
}
}  // namespace n0022d728

// 0022d778 (was src/anon/tiny_auto80_queue.cpp)
namespace n0022d778 {
void dk__Octree__wallClipOn(...) asm("dk__Octree__wallClipOn");
void dk__Octree__wallClipOff(...) asm("dk__Octree__wallClipOff");
u32 sa__EVENT__checkStart(...) asm("sa__EVENT__checkStart");
// Event command: turns map wall clipping on or off.
/*TARGET 0022d778*/
void sa__EVENT__set_bin_wall_clip(u8* evCmd) asm("_Z28sa__EVENT__set_bin_wall_clipPh");
void sa__EVENT__set_bin_wall_clip(u8* evCmd) {
    u8* s0 = evCmd;
    if (sa__EVENT__checkStart((u32)((EvCmd*)evCmd)->start_id) != 0) {
        return;
    }
    if (((EvCmd*)s0)->arg_6 == 0) {
        dk__Octree__wallClipOn();
    } else {
        dk__Octree__wallClipOff();
    }
}
}  // namespace n0022d778

// 0022d7c8 (was src/anon/tiny.cpp)
namespace n0022d7c8 {
/*TARGET 0022d7c8*/
// 0022c9f0: moved to src/sasa/event_layout.cpp (linked unit)

void sa__EVENT__initWide(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19sa__EVENT__initWidejjjj");
// 0022c9f0: moved to src/sasa/event_layout.cpp (linked unit)

extern u8 sa_event_wide_on asm("sa_event_wide_on");
void sa__EVENT__initWide(u32 a0, u32 a1, u32 a2, u32 a3) {
    sa_event_wide_on = (u8)0;
}
}  // namespace n0022d7c8

// 0022d7d8 (was src/anon/tiny.cpp)
namespace n0022d7d8 {
/*TARGET 0022d7d8*/
u32 sa__EVENT__isWide(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17sa__EVENT__isWidejjjj");
extern u8 sa_event_wide_on asm("sa_event_wide_on");
u32 sa__EVENT__isWide(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)(sa_event_wide_on);
}
}  // namespace n0022d7d8

// 0022d7e8 (was src/anon/batch_w19.cpp)
namespace n0022d7e8 {
struct Slot8 { u32 a; s16 b, c; };
extern Slot8 sa_event_message_slots[32] asm("sa_event_message_slots");
// Clears the 32 event message slots.
/*TARGET 0022d7e8*/
void sa__EVENT__initMessage(void) asm("sa__EVENT__initMessage");
void sa__EVENT__initMessage(void) {
    s32 i;
    for (i = 0; i < 32; i++) {
        sa_event_message_slots[i].a = 0;
        sa_event_message_slots[i].b = -1;
        sa_event_message_slots[i].c = -1;
    }
}
}  // namespace n0022d7e8

// 0022d820 (was src/anon/batch_w57.cpp)
namespace n0022d820 {
extern void (**crt_dtors_ptr)() asm("crt_dtors_ptr");
// 001a4e30: moved to src/anon/unit_001a4db0.cpp

// Release every live entry of the 32-slot table.
struct Ent22 { void** obj; u32 x; };
extern Ent22 sa_event_message_slots[32] asm("sa_event_message_slots");
// Ends all event message objects.
/*TARGET 0022d820*/
void sa__EVENT__ensureMessage(void) asm("sa__EVENT__ensureMessage");
void sa__EVENT__ensureMessage(void) {
    for (s32 i = 0; i < 32; i++) {
        if (sa_event_message_slots[i].obj) {
            (*(void (**)(void*))((u8*)*sa_event_message_slots[i].obj + 32))(sa_event_message_slots[i].obj);
            sa_event_message_slots[i].obj = 0;
        }
    }
}
}  // namespace n0022d820

// 0022d880 (was src/anon/batch_w1835_nsa.cpp)
namespace n0022d880 {
struct W1835VObj;
struct W1835VTbl { u8 pad[0x20]; void (*release)(W1835VObj*); };
struct W1835VObj { W1835VTbl* vt; };
struct W1835Slot { W1835VObj* p; s16 b; s16 a; };
struct W1835Req { u8 pad[4]; s16 id; s16 a; s16 b; s16 mode; };
extern W1835Slot sa_event_message_slots[32] asm("sa_event_message_slots");
s32 sa__EVENT__checkStart(s16) asm("sa__EVENT__checkStart");
s32 sa__EVENT__isJumpMode(s16) asm("sa__EVENT__isJumpMode");
W1835VObj* func_001050d8(s32) asm("func_001050d8");
void YS__WINDOW_CREDIT__WINDOW_CREDIT(W1835VObj*, s16) asm("YS__WINDOW_CREDIT__WINDOW_CREDIT");
void func_001ac7c8(W1835VObj*, W1835VObj*) asm("func_001ac7c8");
/*TARGET 0022d880*/
// 001a7a48: moved to src/yasui/libys/bg.cpp

void sa__EVENT__set_bin_seq_mes(W1835Req* a) asm("sa__EVENT__set_bin_seq_mes");
// 001a7a48: moved to src/yasui/libys/bg.cpp

void sa__EVENT__set_bin_seq_mes(W1835Req* a) {
    s32 i;
    if (sa__EVENT__checkStart(a->id) != 0) return;
    if (sa__EVENT__isJumpMode(a->id) != 0) return;
    if (a->mode == 0) {
        for (i = 0; i < 32; i++) {
            W1835Slot* s = &sa_event_message_slots[i];
            if (s->p == 0) {
                s16 v = a->b;
                W1835VObj* o = func_001050d8(0x84);
                YS__WINDOW_CREDIT__WINDOW_CREDIT(o, v);
                func_001ac7c8(func_001050d8(0x1c), o);
                s->p = o;
                s->a = a->a;
                s->b = a->b;
                return;
            }
        }
    } else {
        for (i = 0; i < 32; i++) {
            W1835Slot* s = &sa_event_message_slots[i];
            if (s->p != 0 && s->a == a->a && s->b == a->b) {
                s->p->vt->release(s->p);
                s->p = 0;
                return;
            }
        }
    }
}
}  // namespace n0022d880

// 0022d9b0 (was src/anon/perm_0022d9b0.cpp)
namespace n0022d9b0 {
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
struct WinSlot
{
  void **obj;
  s16 id;
  s16 group;
};
extern WinSlot sa_event_message_slots[32] asm("sa_event_message_slots");
struct WinReq
{
  u32 _0;
  s16 idx;
  s16 group;
  s16 id;
  s16 mode;
  s16 kind;
};
void *W1688_area_alloc(u32) asm("_ZN4AREA5AllocEj");
void W1688_obj2d_ctor(void *self, void *win) asm("_ZN2YS12WINDOW_OBJ2DC1EPNS_6WINDOWE");
void func_00102448(u32, s32) asm("_ZN2Tz9TaskYieldEz");
void YS__WINDOW_BALLOON__ctor_dup(void *, s32, s32) asm("YS__WINDOW_BALLOON__ctor_dup");
void YS__WINDOW_TUTORIAL__WINDOW_TUTORIAL(void *, s32) asm("YS__WINDOW_TUTORIAL__WINDOW_TUTORIAL");
void sa__EVENT__waitMessageOn(void) asm("sa__EVENT__waitMessageOn");
void sa__EVENT__waitMessageOff(void) asm("sa__EVENT__waitMessageOff");
s32 sa__EVENT__isJumpMode(s32) asm("sa__EVENT__isJumpMode");
s32 sa__EVENT__checkStart(s32) asm("sa__EVENT__checkStart");
inline static bool W1688_busy(void **o)
{
  return (*((s32 *) (((u8 *) o) + 0x70))) != 3;
}
// Event command: opens a message window (balloon or tutorial window) for the
// cutscene and makes the event wait until the message is closed.
/*TARGET 0022d9b0*/
void sa__EVENT__set_bin_seq_wait_message(WinReq *req, u32 task) asm("sa__EVENT__set_bin_seq_wait_message");
void sa__EVENT__set_bin_seq_wait_message(WinReq *req, u32 task)
{
  s32 i;
  if (sa__EVENT__checkStart(req->idx) != 0)
  {
    return;
  }
  if (sa__EVENT__isJumpMode(req->idx) != 0)
  {
    return;
  }
  i = 0;
  switch (req->mode)
  {
    case 0:
      for (; i < 32; i++)
    {
      if (sa_event_message_slots[i].obj == 0)
      {
        switch (req->kind)
        {
          case 0:
          {
            s16 id = req->id;
            void* w = W1688_area_alloc(0xb6c);
            YS__WINDOW_BALLOON__ctor_dup(w, id, 0);
            W1688_obj2d_ctor(W1688_area_alloc(0x1c), w);
            sa_event_message_slots[i].obj = (void **) w;
            break;
          }

          case 1:
            if (req->group)
          {
            s16 id = req->id;
            void* w = W1688_area_alloc(0x1230);
            YS__WINDOW_TUTORIAL__WINDOW_TUTORIAL(w, id);
            W1688_obj2d_ctor(W1688_area_alloc(0x1c), w);
            sa_event_message_slots[i].obj = (void **) w;
            break;
          }
          else
          {
            s16 id = req->id;
            void* w = W1688_area_alloc(0x1230);
            YS__WINDOW_TUTORIAL__WINDOW_TUTORIAL(w, id);
            W1688_obj2d_ctor(W1688_area_alloc(0x1c), w);
            sa_event_message_slots[i].obj = (void **) w;
            break;
          }

        }

        sa_event_message_slots[i].group = req->group;
        sa_event_message_slots[i].id = req->id;
        return;
      }
    }

      break;

    case 1:
    {
      WinSlot *e = sa_event_message_slots;
      for (; i < 32; i++, e++)
      {
        if ((e->obj && (e->group == req->group)) && (e->id == req->id))
        {
          (*((void (**)(void *)) (((u8 *) (*e->obj)) + 32)))(e->obj);
          e->obj = 0;
          break;
        }
      }

    }

    case 2:
      for (i = 0; i < 32; i++)
    {
      if ((sa_event_message_slots[i].obj && (sa_event_message_slots[i].group == req->group)) && (sa_event_message_slots[i].id == req->id))
      {
        if (sa__EVENT__isJumpMode(req->idx) != 0)
        {
          return;
        }
        while (W1688_busy(sa_event_message_slots[i].obj))
        {
          sa__EVENT__waitMessageOn();
          func_00102448(task, 0);
        }

        sa__EVENT__waitMessageOff();
        return;
      }
    }

      break;

  }

}
}  // namespace n0022d9b0

// 0022dc30 (was gap)
namespace n0022dc30 {
struct E52 { s32 a; s32 id; u8 pad[44]; };
struct E84 { s32 state; u8 pad[8]; s32 id; u8 pad2[68]; };
extern E52* sa_event_effect_wk asm("sa_event_effect_wk");
extern E84* sa_event_read_wk asm("sa_event_read_wk");
u32 delChk(E52*) asm("func_0022e110");
void event_read_wk_free(E84*) asm("event_read_wk_free");
void TASK__kill(u8*) asm("TASK__kill");
// Event cleanup task: waits until every event effect slot is freed and finished read
// buffers are released, then kills itself.
void func_0022dc30(u8* t) asm("func_0022dc30");
void func_0022dc30(u8* t) {
    if (sa_event_effect_wk == 0) return;
    for (s32 i = 0; i < 96; i++) {
        if (sa_event_effect_wk[i].id != -1) {
            if (delChk(&sa_event_effect_wk[i])) return;
        }
    }
    for (s32 i = 0; i < 128; i++) {
        if (sa_event_read_wk[i].id != -1 && sa_event_read_wk[i].state == 2) event_read_wk_free(&sa_event_read_wk[i]);
    }
    TASK__kill(t);
}
}  // namespace n0022dc30

// 0022dd40 (was src/anon/batch_w13.cpp)
namespace n0022dd40 {
s32 sa__EVENT__checkStart(s32) asm("sa__EVENT__checkStart");
void func_00102c18(s32, s32, void*) asm("func_00102c18");
void func_0022dc30(void) asm("func_0022dc30");
extern void (*yi_mcard_command_table[])(void) asm("yi_mcard_command_table");
/*TARGET 0022dd40*/
// 0x001e27c0: definition moved into src/anon/unit_001e0cb8.cpp

void sa__EVENT__set_bin_effect_delete(u8* p) asm("sa__EVENT__set_bin_effect_delete");
// 0x001e27c0: definition moved into src/anon/unit_001e0cb8.cpp

void sa__EVENT__set_bin_effect_delete(u8* p) {
    if (sa__EVENT__checkStart(((EvCmd*)p)->start_id) == 0) {
        func_00102c18(1, 0x17318, (void*)func_0022dc30);
    }
}
}  // namespace n0022dd40

// 0022dd80 (was src/anon/batch_w1689_nsa.cpp)
namespace n0022dd80 {
struct EffObj { u8 pad[0x230]; void* owner; };
struct EffSlot { s32 w0; s32 w4; EffObj* obj; u8 pad[28]; };
extern EffSlot* sa_event_entry_pool asm("sa_event_entry_pool");
struct Res { u8 pad[0x14]; s32 w14; };
struct Ent {
    s32 w0;
    s32 key;
    s16 h8;
    u8 pad_a[2];
    void* eff;
    u8 sub[0x20];
    s16 slot;
};
struct Cmd { u8 pad[4]; s16 h4; u8 p6[2]; s16 h8; s16 ha; s16 hc; s16 type; s16 h10; };
s32 sa__EVENT__checkStart(s32) asm("sa__EVENT__checkStart");
s32 sa__EVENT__isJumpMode(s32) asm("sa__EVENT__isJumpMode");
Ent* event_effect_wk_find(s32) asm("event_effect_wk_find");
s32 event_effect_is_alive(Ent*) asm("event_effect_is_alive");
Res* find_loaded_read_wk(s32, s32) asm("find_loaded_read_wk");
void YS__OBJ__is_valid(EffObj*) asm("YS__OBJ__is_valid");
void* ryj__PAX__start(void*, s32, s32, s32, s32, EffObj*) asm("ryj__PAX__start");
void sa__EVENT__set_effect_wk(Cmd*) asm("sa__EVENT__set_effect_wk");
void eff_setup_1dddd0(void*, s32) asm("_Z14ryj__PAX__initjjjj");
s32 eff_is_loop(void*) asm("_ZN3ryj6EFFECT7is_loopEv");
void eff_loop_end_kill(void*) asm("_ZN3ryj6EFFECT13loop_end_killEv");
void eff_kill(void*) asm("_ZN3ryj6EFFECT4killEv");
void eff_fadeout_kill(void*, f32) asm("_ZN3ryj6EFFECT12fadeout_killEf");
s32 eff_is_alive(void*) asm("_ZN3ryj6EFFECT8is_aliveEv");
s32 eff_is_active(void*) asm("_ZN3ryj6EFFECT9is_activeEv");
// Event command: starts, stops or fades out an effect in the cutscene, linked
// to an object, and keeps track of it in the event effect slots.
/*TARGET 0022dd80*/
void sa__EVENT__set_effect_seq(Cmd* c) asm("sa__EVENT__set_effect_seq");
void sa__EVENT__set_effect_seq(Cmd* c) {
    if (sa__EVENT__checkStart(c->h4) || sa__EVENT__isJumpMode(c->h4)) return;
    switch (c->type) {
    case 0: {
        Ent* e = event_effect_wk_find(c->h8);
        Res* r = find_loaded_read_wk(e->w0, 2);
        if (e->slot == -1) {
            eff_setup_1dddd0(e->sub, r->w14);
            e->eff = ryj__PAX__start(e->sub, e->h8, 1, 3, 0, 0);
        } else {
            EffSlot* s = &sa_event_entry_pool[e->slot];
            eff_setup_1dddd0(e->sub, r->w14);
            EffObj* obj = s->obj;
            YS__OBJ__is_valid(obj);
            obj->owner = e->sub;
            e->eff = ryj__PAX__start(e->sub, e->h8, 1, 3, 0, obj);
        }
        break;
    }
    case 5: {
        Ent* e = event_effect_wk_find(c->h8);
        eff_setup_1dddd0(e->sub, find_loaded_read_wk(e->w0, 2)->w14);
        EffSlot* s = &sa_event_entry_pool[e->slot];
        EffObj* obj = s->obj;
        YS__OBJ__is_valid(obj);
        obj->owner = e->sub;
        break;
    }
    case 4:
        sa__EVENT__set_effect_wk(c);
        break;
    default: {
        Ent* e = event_effect_wk_find(c->h8);
        void* f;
        switch (c->type) {
        case 1:
            if (event_effect_is_alive(e)) {
                f = e->eff;
                if (eff_is_alive(f) && eff_is_active(f) && eff_is_loop(f)) eff_kill(f);
            }
            break;
        case 6:
            if (event_effect_is_alive(e)) {
                f = e->eff;
                if (eff_is_alive(f) && eff_is_active(f)) eff_kill(f);
            }
            break;
        case 3:
            if (event_effect_is_alive(e)) {
                f = e->eff;
                if (eff_is_alive(f) && eff_is_active(f)) eff_fadeout_kill(f, c->h10);
            }
            break;
        case 2:
            if (event_effect_is_alive(e)) {
                f = e->eff;
                if (eff_is_alive(f) && eff_is_active(f)) eff_loop_end_kill(f);
            }
            break;
        }
        break;
    }
    }
}
}  // namespace n0022dd80

// 0022e0a8 (was src/anon/batch_w46.cpp)
namespace n0022e0a8 {
// 0022d1d8: moved to src/sasa/event_layout.cpp (linked unit)

// ---- 0022e0a8
u32 ryj__PAX__each_group(u8*, u32, u32) asm("ryj__PAX__each_group");
// Returns whether the event effect group still exists among the effect groups.
/*TARGET 0022e0a8*/
s32 event_effect_is_alive(u8* p) asm("event_effect_is_alive");
s32 event_effect_is_alive(u8* p) {
    u32 v = 0;
    while ((v = ryj__PAX__each_group(((EvEffect*)p)->groups, 0, v))) {
        if (((EvEffect*)p)->group == v) return 1;
    }
    return 0;
}
}  // namespace n0022e0a8

// 0022e110 (was src/anon/tiny_auto80_queue.cpp)
namespace n0022e110 {
u32 ryj__PAX__each_group(...) asm("ryj__PAX__each_group");
u32 func_001de568(...) asm("func_001de568");
// Returns 1 if the event entry's pax effect is active and still has a running group;
// otherwise 0.
/*TARGET 0022e110*/
u32 func_0022e110(u8* a0) asm("_Z13func_0022e110Ph");
u32 func_0022e110(u8* a0) {
    u8* s0 = a0 + 16;
    u32 v0 = func_001de568((u32)s0);
    u32 result;
    if (v0 == 0) {
        goto zero;
    }
    v0 = ryj__PAX__each_group((u32)s0, 0, 0);
    if (v0 != 0) {
        result = 1;
        goto out;
    }
zero:
    result = 0;
out:
    return result;
}
}  // namespace n0022e110

// 0022e160 (was src/anon/batch_w16.cpp)
namespace n0022e160 {
void read_wk_loaded_cb(u32, u32, u8*) asm("read_wk_loaded_cb");
void ryj__PAX__Setup(u32) asm("ryj__PAX__Setup");
/*TARGET 0022e160*/
void sa__EVENT__effectCallback(u32 a, u32 b, u8* c) asm("sa__EVENT__effectCallback");
void sa__EVENT__effectCallback(u32 a, u32 b, u8* c) {
    read_wk_loaded_cb(a, b, c);
    ryj__PAX__Setup(((ReadWk*)c)->buf);
}
}  // namespace n0022e160

// 0022e188 (was src/anon/batch_w39.cpp)
namespace n0022e188 {
// --- 0022e188
// Builds prefix + s + suffix in a static buffer.
extern char sa_event_pax_file_name_buf[] asm("sa_event_pax_file_name_buf");
extern char str_event_effect_dir[] asm("str_event_effect_dir");
extern char str_pax_ext[] asm("str_pax_ext");
void strcat(char*, const char*) asm("strcat");
void strlen(char*) asm("strlen");
/*TARGET 0022e188*/
// strlen
char* sa__EVENT__getPaxFileName(const char* s) asm("sa__EVENT__getPaxFileName");
// strlen
char* sa__EVENT__getPaxFileName(const char* s) {
    sa_event_pax_file_name_buf[0] = 0;
    strcat(sa_event_pax_file_name_buf, str_event_effect_dir);
    strcat(sa_event_pax_file_name_buf, s);
    strcat(sa_event_pax_file_name_buf, str_pax_ext);
    strlen(sa_event_pax_file_name_buf);  // strlen
    return sa_event_pax_file_name_buf;
}
}  // namespace n0022e188

// 0022e1f8 (was src/anon/batch_w51.cpp)
namespace n0022e1f8 {
u32* sa__EVENT__get_free_read_wk(u32) asm("sa__EVENT__get_free_read_wk");
void strcpy(void*, u32) asm("strcpy");
u32 sa__EVENT__getPaxFileName(u32) asm("sa__EVENT__getPaxFileName");
u32 func_00227870(u32, void*, u32) asm("func_00227870");
void YS__FILE__ReadBack(u32, u32, void*, void*) asm("YS__FILE__ReadBack");
void sa__EVENT__effectCallback(void) asm("sa__EVENT__effectCallback");
// Event loader: requests an effect (.pax) file into a free read buffer.
/*TARGET 0022e1f8*/
void sa__EVENT__effect_read_set(u32 a0, u32 a1) asm("sa__EVENT__effect_read_set");
void sa__EVENT__effect_read_set(u32 a0, u32 a1) {
    u32* o = sa__EVENT__get_free_read_wk(a0);
    o[3] = a1;
    o[0] = 2;
    o[4] = (u32)-1;
    strcpy(o + 12, a0);
    u32 s = sa__EVENT__getPaxFileName(a0);
    u32 r = func_00227870(s, o, 0);
    o[5] = r;
    YS__FILE__ReadBack(s, r, (void*)sa__EVENT__effectCallback, o);
}
}  // namespace n0022e1f8

// 0022e288 (was src/anon/batch_w68.cpp)
namespace n0022e288 {
/* ---- 001dde40: unlink n from the list ---- */
struct LNode { u32 used; u32 pad[4]; LNode* next; };
void ryj__PAX__ensure(LNode* n) asm("ryj__PAX__ensure");
/* ---- 0022e288 ---- */
struct E12 { u32 f0; s32 id; u32 f8; u32 fc; u8 node[36]; };
union U12 { E12* p; s32 i; };
extern U12 sa_event_effect_wk asm("sa_event_effect_wk");
s32 func_001de568(void*) asm("func_001de568");
// Cutscene: ends every running effect in the 96-entry event effect list and clears the
// list.
/*TARGET 0022e288*/
void sa__EVENT__leaveAllEffect(void) asm("sa__EVENT__leaveAllEffect");
void sa__EVENT__leaveAllEffect(void) {
    s32 i;
    if (!sa_event_effect_wk.p) return;
    for (i = 0; i < 96; i++) {
        if (sa_event_effect_wk.p[i].id == -1) continue;
        if (func_001de568(sa_event_effect_wk.p[i].node)) ryj__PAX__ensure((LNode*)sa_event_effect_wk.p[i].node);
        sa_event_effect_wk.p[i].fc = 0;
        sa_event_effect_wk.p[i].id = -1;
    }
}
}  // namespace n0022e288

// 0022e330 (was src/anon/batch_w11.cpp)
namespace n0022e330 {
struct E22e { u32 a; s32 key; u8 pad[44]; };
extern E22e* sa_event_effect_wk asm("sa_event_effect_wk");
// Finds the event effect work with a key among the 96.
/*TARGET 0022e330*/
E22e* event_effect_wk_find(s32 key) asm("event_effect_wk_find");
E22e* event_effect_wk_find(s32 key) {
    E22e* e = sa_event_effect_wk;
    s32 i;
    for (i = 0; i < 96; i++, e++) {
        if (e->key == key) return e;
    }
    return 0;
}
}  // namespace n0022e330

// 0022e368 (was src/anon/batch_wcx2.cpp)
namespace n0022e368 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
// ---- 0022e368
union UA_0022e368 { s32 i; s16 s; u16 h; };
struct E_0022e368 { UA_0022e368 a; UA_0022e368 b; UA_0022e368 c; UA_0022e368 d; u8 pad2[30]; u16 e; u8 pad3[4]; };
union UG_0022e368 { E_0022e368* p; s32 i; u16 h; };
extern UG_0022e368 D_0035dcf4_e368 asm("sa_event_effect_wk");
// Event command: stores an effect entry (ids and frame) in the first free of 96 event
// effect slots.
/*TARGET 0022e368*/
void sa__EVENT__set_effect_wk(UA_0022e368* a0) asm("sa__EVENT__set_effect_wk");
void sa__EVENT__set_effect_wk(UA_0022e368* a0) {
    for (s32 i = 0; i < 96; i++) {
        if (D_0035dcf4_e368.p[i].b.i == -1) {
            D_0035dcf4_e368.p[i].b.i = ((UA_0022e368*)((u8*)a0 + 8))->s;
            D_0035dcf4_e368.p[i].a.i = ((UA_0022e368*)((u8*)a0 + 10))->s;
            D_0035dcf4_e368.p[i].c.h = ((UA_0022e368*)((u8*)a0 + 12))->h;
            ((UA_0022e368*)&D_0035dcf4_e368.p[i].e)->h = ((UA_0022e368*)((u8*)a0 + 4))->h;
            D_0035dcf4_e368.p[i].d.i = 0;
            return;
        }
    }
}
}  // namespace n0022e368
#undef QCOPY

// 0022e3e8 (was src/anon/auto80_199_queue.cpp)
namespace n0022e3e8 {
// Event command: shows (arg a set) or hides the shadow of event entry arg 8.
/*TARGET 0022e3e8*/
void sa__EVENT__set_kage_seq(u32 evCmd) asm("_Z23sa__EVENT__set_kage_seqj");
void sa__EVENT__set_kage_seq(u32 evCmd) {
    EvCmd* s16v = (EvCmd*)evCmd;
    u32 evEntryWork;
    u32 p;
    u32 q;

    if (sa__EVENT__checkStart(((EvCmd*)evCmd)->start_id) != 0) {
        return;
    }
    evEntryWork = func_00227d10(s16v->arg_8);
    YS__OBJ__is_valid(((EvEntryWork*)evEntryWork)->obj);  // list_contains_ptr
    if (s16v->arg_a != 0) {
        YS__OBJ__show_shadow(((EvEntryWork*)evEntryWork)->obj);
        return;
    }
    p = ((EvEntryWork*)evEntryWork)->obj;
    q = ((EvActor*)p)->flags_10c;
    q = q | 0x200;
    ((EvActor*)p)->flags_10c = q;
}
}  // namespace n0022e3e8

// 0022e468 (was src/anon/auto80_199_queue.cpp)
namespace n0022e468 {
// Event command: turns IK on or off for an event object for the command's frame range.
/*TARGET 0022e468*/
void sa__EVENT__set_ik_seq(u32 evCmd) asm("_Z21sa__EVENT__set_ik_seqj");
void sa__EVENT__set_ik_seq(u32 evCmd) {
    EvCmd* s16v = (EvCmd*)evCmd;
    u32 evEntryWork;
    u32 p;
    u32 q;
    s32 d;

    if (sa__EVENT__checkStart(((EvCmd*)evCmd)->start_id) != 0) {
        return;
    }
    evEntryWork = func_00227d10(s16v->arg_8);
    YS__OBJ__is_valid(((EvEntryWork*)evEntryWork)->obj);  // list_contains_ptr
    d = 0xbfff0000;
    d = d | 0xffff;
    if (s16v->arg_a != 0) {
        EvActor* evActor = (EvActor*)((EvEntryWork*)evEntryWork)->obj;
        u32 q1 = evActor->flags_108;
        q1 = q1 & (u32)d;
        evActor->flags_108 = q1;
        goto L0022e4c0;
    }
    p = ((EvEntryWork*)evEntryWork)->obj;
    q = ((EvActor*)p)->flags_108;
    q = q | 0x40000000;
    ((EvActor*)p)->flags_108 = q;
L0022e4c0:
    return;
}
}  // namespace n0022e468

// 0022e4f0 (was src/anon/batch_w83.cpp)
namespace n0022e4f0 {
s32 sa__EVENT__checkStart(s32) asm("sa__EVENT__checkStart");
u8* func_00227d10(s32) asm("func_00227d10");
void YS__OBJ__is_valid(void*) asm("YS__OBJ__is_valid");
// list_contains_ptr
double fptodp(f32) asm("fptodp");
// float_to_double
double fabs(double) asm("fabs");
f32 __truncdfsf2(double) asm("__truncdfsf2");
// double_trunc
struct Rot { s16 pad0, pad1; s16 a, b, nx, ny, nz; };
struct Hold { u8 pad[8]; f32* o; };
/*TARGET 0022e4f0*/
// Wrap each rotation component through double helpers, optionally negating it.
void sa__EVENT__set_mirror_seq(Rot* r) asm("sa__EVENT__set_mirror_seq");
// Wrap each rotation component through double helpers, optionally negating it.
void sa__EVENT__set_mirror_seq(Rot* r) {
    if (sa__EVENT__checkStart(r->a)) return;
    Hold* v = (Hold*)func_00227d10(r->b);
    YS__OBJ__is_valid(v->o);  // list_contains_ptr
    f32* o = v->o;
    o[12] = __truncdfsf2(fabs(fptodp(o[12])));  // double_trunc
    if (r->nx) { v->o[12] = -v->o[12];  }
    o = v->o;
    o[13] = __truncdfsf2(fabs(fptodp(o[13])));  // double_trunc
    if (r->ny) { v->o[13] = -v->o[13];  }
    o = v->o;
    o[14] = __truncdfsf2(fabs(fptodp(o[14])));  // double_trunc
    if (r->nz) v->o[14] = -v->o[14];
}
}  // namespace n0022e4f0

// 0022e5f8 (was src/anon/auto80_199_queue.cpp)
namespace n0022e5f8 {
// Event command: starts a fade on event entry arg 6 with the three values read from the
// command.
/*TARGET 0022e5f8*/
void func_0022e5f8(u32 evCmd) asm("_Z13func_0022e5f8j");
void func_0022e5f8(u32 evCmd) {
    u32 s18 = evCmd;
    u32 s16v;
    u32 obj;
    f32 f0;
    f32 f20;
    f32 f21;

    if (sa__EVENT__checkStart(((EvCmd*)evCmd)->start_id) != 0) {
        return;
    }
    s16v = func_00227d10(((EvCmd*)s18)->arg_6);
    YS__OBJ__is_valid(((EvEntryWork*)s16v)->obj);  // list_contains_ptr
    obj = ((EvEntryWork*)s16v)->obj;
    f21 = func_00227c78(s18 + 8);
    obj = obj + 2248;
    f20 = func_00227c78(s18 + 12);
    f0 = func_00227c78(s18 + 16);
    YS__FADE__start(obj, f21, f20, f0);
}
}  // namespace n0022e5f8

// 0022e6b0 (was src/anon/batch_w45.cpp)
namespace n0022e6b0 {
void YS__OBJ__is_valid(u8*) asm("YS__OBJ__is_valid");
/*TARGET 0022e6b0*/
// 0022c758: moved to src/sasa/event_layout.cpp (linked unit)

void sa__EVENT__setScale(s32 which, u8* a1, f32 f) asm("sa__EVENT__setScale");
// 0022c758: moved to src/sasa/event_layout.cpp (linked unit)

void sa__EVENT__setScale(s32 which, u8* evActor, f32 f) {
    YS__OBJ__is_valid(evActor);  // list_contains_ptr
    switch (which) {
    case 0: ((EvActor*)evActor)->scale[1] = f; break;
    case 1: ((EvActor*)evActor)->scale[2] = f; break;
    case 2: ((EvActor*)evActor)->scale[0] = f; break;
    }
}
}  // namespace n0022e6b0

// 0022e728 (was gap)
namespace n0022e728 {
s32 YS__OBJ__is_valid(u32) asm("YS__OBJ__is_valid");
s32 value_approach_step_frame(f32*) asm("value_approach_step_frame");
void sa__EVENT__setScale(s32, u32, f32) asm("sa__EVENT__setScale");
void func_00106420(f32*) asm("func_00106420");
void TASK__kill(u8*) asm("TASK__kill");
// Task that changes an object's scale over time during an event; when finished it frees
// its work data and ends itself.
void func_0022e728(u8* t) asm("func_0022e728");
void func_0022e728(u8* t) {
    u32 obj = ((TASK*)t)->obj;
    if (!YS__OBJ__is_valid(obj)) return;
    f32* v = (f32*)((TASK*)t)->work;
    s32 which = ((TASK*)t)->which;
    if (value_approach_step_frame(v) == 0) {
        sa__EVENT__setScale(which, obj, v[0]);
        func_00106420(v);
        ((TASK*)t)->work = 0;
        TASK__kill(t);
    } else {
        sa__EVENT__setScale(which, obj, v[0]);
    }
}
}  // namespace n0022e728

// 0022e7e8 (was src/anon/tiny_auto80_queue.cpp)
namespace n0022e7e8 {
u32 func_00106420(...) asm("func_00106420");
// Event object scale task cleanup: frees its work memory if set.
/*TARGET 0022e7e8*/
void sa__EVENT__objScaleTaskFinalizer(u32* a0) asm("_Z32sa__EVENT__objScaleTaskFinalizerPj");
void sa__EVENT__objScaleTaskFinalizer(u32* a0) {
    u32 t7 = a0[2];
    if (t7 == 0) {
        return;
    }
    func_00106420(t7);
}
}  // namespace n0022e7e8

// 0022e818 (was src/anon/batch_w279.cpp)
namespace n0022e818 {
// 00179718: moved to src/yasui/libys/player.cpp

// ---- sa__EVENT__set_scale_seq
s32 sa__EVENT__checkStart(s32) asm("sa__EVENT__checkStart");
s32 sa__EVENT__getEventPriority(void) asm("sa__EVENT__getEventPriority");
// limit_15000_or_25000
u8* sa_entry_work_get(s32) asm("_ZN2sa5EVENT14entry_work_getEi");
void YS__OBJ__is_valid(u32) asm("YS__OBJ__is_valid");
// list_contains_ptr
s32 sa__EVENT__isJumpMode(s32) asm("sa__EVENT__isJumpMode");
// flag_query_by_index
u8* field_create_task(s32, s32, void (*)(void*)) asm("_ZN5FIELD10CreateTaskEiiPFvP4TASKE");
void* area_get_allocator(void) asm("_ZN4AREA12GetAllocatorEv");
f32* tz_load_data_alloc(u32, void*) asm("_ZN2Tz13LoadDataAllocEjj");
f32 sa_get_float(void*) asm("_ZN2sa5EVENT9get_floatEPv");
void obj_set_lerp_params(f32*, f32, f32, f32) asm("obj_set_lerp_params");
// obj_set_lerp_params
void sa__EVENT__setScale(s32, u32, f32) asm("sa__EVENT__setScale");
void sa__EVENT__objScaleTaskFinalizer(void*) asm("sa__EVENT__objScaleTaskFinalizer");
void func_0022e728(void*) asm("func_0022e728");
union W279H { s16 h; u8 c; };
union W279P { f32* p; u8 c; };
// Event command: scales an event object over time from its start frame, using a task to
// interpolate.
/*TARGET 0022e818*/
void sa__EVENT__set_scale_seq(u8* s) asm("sa__EVENT__set_scale_seq");
void sa__EVENT__set_scale_seq(u8* s) {
    if (sa__EVENT__checkStart(((EvCmd*)s)->start_id)) return;
    s32 a = sa__EVENT__getEventPriority();  // limit_15000_or_25000
    EvEntryWork* b = (EvEntryWork*)sa_entry_work_get(((EvCmd*)s)->arg_6);
    YS__OBJ__is_valid(b->obj);  // list_contains_ptr
    if (!sa__EVENT__isJumpMode(((EvCmd*)s)->start_id)) {  // flag_query_by_index
        u8* t = field_create_task(1, a, func_0022e728);
        ((TASK*)t)->finalizer = (u32)sa__EVENT__objScaleTaskFinalizer;
        ((TASK*)t)->obj = b->obj;
        f32* v = tz_load_data_alloc(12, area_get_allocator());
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 1.0f;
        ((W279P*)(t + 8))->p = v;
        ((TASK*)t)->which = ((EvCmdScale*)s)->which;
        f32 h = ((EvCmdScale*)s)->lerp_time;
        f32 x = sa_get_float(s + 8);
        h = h * 2.0f;
        f32 y = sa_get_float(s + 12);
        obj_set_lerp_params(v, x, y, h);  // obj_set_lerp_params
    } else {
        sa__EVENT__setScale(((EvCmdScale*)s)->which, b->obj, sa_get_float(s + 12));
    }
}
}  // namespace n0022e818

// 0022e998 (was src/anon/auto80_199_queue.cpp)
namespace n0022e998 {
// Event turn task: runs the turn until done, then frees its work data and kills itself.
/*TARGET 0022e998*/
void func_0022e998(u32 task) asm("_Z13func_0022e998j");
void func_0022e998(u32 task) {
    u32 evEntryWork = task;
    u32 s16v = ((TASK*)task)->work;

    if (dk__Turn__exec(s16v) != 0) {
        return;
    }
    func_00106420(s16v);
    ((EvEntryWork*)evEntryWork)->obj = 0;
    TASK__kill(evEntryWork);
}
}  // namespace n0022e998

// 0022e9f8 (was src/anon/tiny_auto80_queue.cpp)
namespace n0022e9f8 {
u32 func_00106420(...) asm("func_00106420");
// Event object turn task cleanup: frees its work memory if set.
/*TARGET 0022e9f8*/
void sa__EVENT__objTurnTaskFinalizer(u32* a0) asm("_Z31sa__EVENT__objTurnTaskFinalizerPj");
void sa__EVENT__objTurnTaskFinalizer(u32* a0) {
    u32 t7 = a0[2];
    if (t7 == 0) {
        return;
    }
    func_00106420(t7);
}
}  // namespace n0022e9f8

// 0022ea28 (was src/anon/batch_w94.cpp)
namespace n0022ea28 {
s32 sa__EVENT__checkStart(s32) asm("sa__EVENT__checkStart");
u32 sa__EVENT__getEventPriority(void) asm("sa__EVENT__getEventPriority");
// limit_15000_or_25000
u8* func_00227d10(s16) asm("func_00227d10");
void YS__OBJ__is_valid(u32) asm("YS__OBJ__is_valid");
// list_contains_ptr
s32 sa__EVENT__isJumpMode(s16) asm("sa__EVENT__isJumpMode");
// flag_query_by_index
void func_0022e998(void) asm("func_0022e998");
void sa__EVENT__objTurnTaskFinalizer(void) asm("sa__EVENT__objTurnTaskFinalizer");
u8* func_00102c18(s32, u32, void (*)(void)) asm("func_00102c18");
u32 func_001050c8(void) asm("func_001050c8");
u8* func_001063c0(s32, u32) asm("func_001063c0");
f32 func_00227c78(u8*) asm("func_00227c78");
void dk__Turn__start(u8*, u32, s32, f32, f32) asm("dk__Turn__start");
void func_0016aeb8(u32, f32) asm("func_0016aeb8");
union Slot { u8* p; s16 h; };
// Event command: starts a turn of an event object, as a task unless the event is being
// skipped.
/*TARGET 0022ea28*/
void sa__EVENT__set_turn_seq(u8* p) asm("sa__EVENT__set_turn_seq");
void sa__EVENT__set_turn_seq(u8* p) {
    if (sa__EVENT__checkStart(((EvCmd*)p)->start_id)) return;
    u32 parent = sa__EVENT__getEventPriority();  // limit_15000_or_25000
    EvEntryWork* m = (EvEntryWork*)func_00227d10(((EvCmd*)p)->arg_6);
    YS__OBJ__is_valid(m->obj);  // list_contains_ptr
    if (sa__EVENT__isJumpMode(((EvCmd*)p)->start_id) == 0) {  // flag_query_by_index
        u8* o = func_00102c18(1, parent, func_0022e998);
        *(void (**)(void))(o + 48) = sa__EVENT__objTurnTaskFinalizer;
        u8* n = func_001063c0(24, func_001050c8());
        ((Slot*)(o + 8))->p = n;
        dk__Turn__start(n, m->obj, ((EvCmd*)p)->arg_8, func_00227c78(p + 12), ((EvCmd*)p)->arg_a * 2.0f);
    } else {
        func_0016aeb8(m->obj, 3.1415927f - func_00227c78(p + 12) * 0.017453292f);
    }
}
}  // namespace n0022ea28

// 0022eb80 (was src/anon/batch_w1975_nsa.cpp)
namespace n0022eb80 {
#define W1975_QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
#define W1975_QCOPY4(d, s) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory")
struct W1975V {
    f32 x, y, z, w;
    W1975V() {}
    W1975V(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    W1975V(const W1975V& o) { W1975_QCOPY(this, &o); }
    W1975V& operator=(const W1975V& o) { if (this != &o) W1975_QCOPY(this, &o); return *this; }
    void scale(f32 s) {
        asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(this), "r"(this), "f"(s) : "$8", "memory");
    }
    f32 normalize() {
        f32 len;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
    void zero() { asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(this) : "memory"); }
} __attribute__((aligned(16)));
struct W1975M {
    W1975V r[4];
    W1975M() {}
    W1975M& operator=(const W1975M& o) { if (this != &o) W1975_QCOPY4(this, &o); return *this; }
    W1975V operator*(const W1975V& v) const {
        W1975V o;
        asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\t.set noreorder\n\tsqc2 $vf5, 0(%0)\n\t.set reorder" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
    W1975V apply3(const W1975V& v) const {
        W1975V o;
        asm volatile("lqc2 $vf4, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tvmulax.xyz ACC, $vf1, $vf4x\n\tvmadday.xyz ACC, $vf2, $vf4y\n\tvmaddz.xyz $vf4, $vf3, $vf4z\n\tsqc2 $vf4, 0(%0)" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
inline void* operator new(unsigned int, void* p) { return p; }
void W1975_identity(W1975M*) asm("_Z20fmatrix_set_identityPv");
void W1975_rotateX(W1975M*, f32) asm("_ZN2kn7FMatrix7rotateXEf");
void W1975_rotateZ(W1975M*, f32) asm("_ZN2kn7FMatrix7rotateZEf");
f32 W1975_FixRadian(f32) asm("_ZN2YS4MATH9FixRadianEf");
// sa__EVENT__set_lookat_seq types
struct W1975Ev { s16 h0; s16 h2; s16 h4; s16 h6; s32 f8; s32 f12; s16 h16; s16 h18; };
struct W1975Work { u8 pad[8]; u8* p8; };
f32 W1975_Ev_get_float(void*) asm("_ZN2sa5EVENT9get_floatEPv");
W1975Work* W1975_Ev_entry_work_get(s32) asm("_ZN2sa5EVENT14entry_work_getEi");
// The mangled name lists only the f32, but the call passes a vector pointer in a1 as well.
void W1975_LookAt_release(u8*, f32, W1975V*) asm("_ZN2YS6LOOKAT7releaseEf");
extern s8 sa_event_lookat_up_guard asm("sa_event_lookat_up_guard");
extern W1975V sa_event_lookat_up_vector asm("sa_event_lookat_up_vector");
s32 sa__EVENT__checkStart(s32) asm("sa__EVENT__checkStart");
void YS__OBJ__is_valid(u8*) asm("YS__OBJ__is_valid");
void func_002fd188(void (*)(void)) asm("func_002fd188");
void func_0022f8e8(void) asm("func_0022f8e8");
void YS__LOOKAT__start_dir(u8*, f32, W1975V*, s32) asm("YS__LOOKAT__start_dir");
/*TARGET 0022eb80*/
// 0x001e1160: definition moved into src/anon/unit_001e0cb8.cpp

// sa_event_lookat_up_vector is a function-local static (guard sa_event_lookat_up_guard, empty atexit dtor func_0022f8e8).
void sa__EVENT__set_lookat_seq(W1975Ev* self) asm("sa__EVENT__set_lookat_seq");
// 0x001e1160: definition moved into src/anon/unit_001e0cb8.cpp

// sa_event_lookat_up_vector is a function-local static (guard sa_event_lookat_up_guard, empty atexit dtor func_0022f8e8).
void sa__EVENT__set_lookat_seq(W1975Ev* self) {
    W1975Work* w;
    f32 rx, rz;
    W1975V v;
    W1975M m;
    if (sa__EVENT__checkStart(self->h4) != 0) return;
    w = W1975_Ev_entry_work_get(self->h6);
    YS__OBJ__is_valid(w->p8);
    if (!sa_event_lookat_up_guard) {
        sa_event_lookat_up_guard = 1;
        new (&sa_event_lookat_up_vector) W1975V(0.0f, 1.0f, 0.0f, 1.0f);
        func_002fd188(func_0022f8e8);
    }
    f32 k = 0.017453292f;
    f32 az = W1975_Ev_get_float(&self->f12) * k;
    f32 ax = W1975_Ev_get_float(&self->f8) * k;
    rz = W1975_FixRadian(az);
    rx = W1975_FixRadian(ax);
    W1975_identity(&m);
    W1975_rotateX(&m, rx);
    W1975_rotateZ(&m, rz);
    v = m * sa_event_lookat_up_vector;
    v.normalize();
    if (self->h18 == 0) YS__LOOKAT__start_dir(w->p8 + 1184, (f32)self->h16 * 2.0f, &v, 0);
    else W1975_LookAt_release(w->p8 + 1184, (f32)self->h16 * 2.0f, &v);
}
}  // namespace n0022eb80
#undef W1975_QCOPY
#undef W1975_QCOPY4

// 0022ed70 (was gap)
namespace n0022ed70 {
s32 YS__OBJ__is_valid(u8*) asm("YS__OBJ__is_valid");
s32 value_approach_step_frame(f32*) asm("value_approach_step_frame");
void func_00106420(f32*) asm("func_00106420");
void TASK__kill(u8*) asm("TASK__kill");
// Event task that changes an actor value (probably its alpha/fade) over time; ends and
// frees its work data when done.
void func_0022ed70(u8* t) asm("func_0022ed70");
void func_0022ed70(u8* t) {
    u8* obj = (u8*)((TASK*)t)->obj;
    if (!YS__OBJ__is_valid(obj)) return;
    f32* v = (f32*)((TASK*)t)->work;
    if (value_approach_step_frame(v) == 0) {
        ((EvActor*)obj)->field_9a8 = v[0];
        func_00106420(v);
        ((TASK*)t)->work = 0;
        TASK__kill(t);
    } else {
        ((EvActor*)obj)->field_9a8 = v[0];
    }
}
}  // namespace n0022ed70

// 0022ee00 (was src/anon/tiny_auto80_queue.cpp)
namespace n0022ee00 {
u32 func_00106420(...) asm("func_00106420");
// Event shadow alpha task cleanup: frees its work memory if set.
/*TARGET 0022ee00*/
void sa__EVENT__shadowAlphaTaskFinalizer(u32* a0) asm("_Z35sa__EVENT__shadowAlphaTaskFinalizerPj");
void sa__EVENT__shadowAlphaTaskFinalizer(u32* a0) {
    u32 t7 = a0[2];
    if (t7 == 0) {
        return;
    }
    func_00106420(t7);
}
}  // namespace n0022ee00

// 0022ee30 (was src/anon/batch_w259.cpp)
namespace n0022ee30 {
struct A22e { u8 p[4]; s16 h4; s16 h6; u8 b8; u8 b9; s16 h10; };
struct B22e { u8 p[2472]; f32 f2472; };
struct C22e { u8 p[8]; B22e* f8; };
struct W22e { u32 f0; u32 f4; f32 f8; };
struct V22e { u32 f0; B22e* f4; union { W22e* p; u32 u; f32 f; } f8; u8 p[36]; B22e* f48; };
// 0x00259e90: definition moved into src/anon/unit_002588e8.cpp

s32 sa__EVENT__checkStart(s32) asm("sa__EVENT__checkStart");
void* sa__EVENT__getEventPriority(void) asm("sa__EVENT__getEventPriority");
// limit_15000_or_25000
C22e* func_00227d10(s32) asm("func_00227d10");
void YS__OBJ__is_valid(B22e*) asm("YS__OBJ__is_valid");
// list_contains_ptr
s32 sa__EVENT__isJumpMode(s32) asm("sa__EVENT__isJumpMode");
// flag_query_by_index
V22e* func_00102c18(s32, void*, void*) asm("func_00102c18");
void* func_001050c8(void) asm("func_001050c8");
W22e* func_001063c0(s32, void*) asm("func_001063c0");
void obj_set_lerp_params(W22e*, f32, f32, f32) asm("obj_set_lerp_params");
// obj_set_lerp_params
void func_0022ed70(void) asm("func_0022ed70");
void sa__EVENT__shadowAlphaTaskFinalizer(void) asm("sa__EVENT__shadowAlphaTaskFinalizer");
// Event command: changes an event entry's shadow alpha: in jump mode sets it at once,
// otherwise starts a task that blends it from the start to the end value over the given
// time.
/*TARGET 0022ee30*/
void sa__EVENT__set_shadow_alpha_seq(A22e* a) asm("sa__EVENT__set_shadow_alpha_seq");
void sa__EVENT__set_shadow_alpha_seq(A22e* a) {
    if (sa__EVENT__checkStart(a->h4)) return;
    void* s = sa__EVENT__getEventPriority();  // limit_15000_or_25000
    C22e* c = func_00227d10(a->h6);
    YS__OBJ__is_valid(c->f8);  // list_contains_ptr
    if (!sa__EVENT__isJumpMode(a->h4)) {  // flag_query_by_index
    V22e* v = func_00102c18(1, s, (void*)func_0022ed70);
    v->f48 = (B22e*)sa__EVENT__shadowAlphaTaskFinalizer;
    v->f4 = c->f8;
    W22e* w = func_001063c0(12, func_001050c8());
    w->f0 = 0;
    w->f4 = 0;
    w->f8 = 1.0f;
    v->f8.p = w;
    obj_set_lerp_params(w, (f32)a->b8, (f32)a->b9, (f32)a->h10 * 2.0f);  // obj_set_lerp_params
    } else {
        c->f8->f2472 = (f32)a->b9;
    }
}
}  // namespace n0022ee30

// 0022ef50 (was src/anon/auto80_199_queue.cpp)
namespace n0022ef50 {
// Event command that shows or hides parts of an actor's model.
/*TARGET 0022ef50*/
void sa__EVENT__set_part_seq(u32 evCmd) asm("_Z23sa__EVENT__set_part_seqj");
void sa__EVENT__set_part_seq(u32 evCmd) {
    u32 s17 = evCmd;
    u32 s16v;
    u32 p;

    if (sa__EVENT__checkStart(((EvCmd*)evCmd)->start_id) != 0) {
        return;
    }
    s16v = func_00227d10(((EvCmd*)s17)->arg_8);
    YS__OBJ__is_valid(((EvEntryWork*)s16v)->obj);  // list_contains_ptr
    p = ((EvEntryWork*)s16v)->obj;
    kn__ModelObj__setDisplayFlag(((EvActor*)p)->model, s17 + 10);
}
}  // namespace n0022ef50

// 0022efb8 (was src/anon/batch_w47.cpp)
namespace n0022efb8 {
// The original reloads p->f4 after the first store (no strict aliasing); the
// union destination reproduces that.
struct S22e { u8 pad[4]; s16 f4; u8 pad6[2]; u8 f8; u8 f9; s16 f10; s16 f12; };
union U22 { s32 i; s16 h; };
struct R22e { u8 pad[12]; U22 f12; U22 f16; u8 f20; u8 f21; };
s32 sa__EVENT__checkStart(s32) asm("sa__EVENT__checkStart");
R22e* func_00227d10(s32) asm("func_00227d10");
// Event command: starts a fade of an alpha value over frames.
/*TARGET 0022efb8*/
void sa__EVENT__set_alpha_seq(S22e* p) asm("sa__EVENT__set_alpha_seq");
void sa__EVENT__set_alpha_seq(S22e* p) {
    if (sa__EVENT__checkStart(p->f4)) return;
    R22e* r = func_00227d10(p->f12);
    r->f12.i = p->f4;
    r->f16.i = p->f4 + p->f10;
    r->f20 = p->f8;
    r->f21 = p->f9;
}
}  // namespace n0022efb8

// 0022f018 (was src/anon/batch_w295.cpp)
namespace n0022f018 {
struct T40 { s32 w0; s32 w4; u32 w8; u8 pad[28]; };
struct T52 { s32 w0; s32 w4; u8 pad[38]; s16 h46; s16 h48; u8 pad2[2]; };
extern T40* sa_event_entry_pool asm("sa_event_entry_pool");
extern T52* sa_event_effect_wk asm("sa_event_effect_wk");
extern s32 sa_event_frame asm("sa_event_frame");
s32 sa__EVENT__checkStart(s32) asm("sa__EVENT__checkStart");
void ut_1c0d38(u32, u32, s32, s32) asm("_Z15YS__OBJ__attachjjjj");
struct S { u8 pad[4]; s16 h4; u8 p6[2]; s16 h8; s16 h10; s16 h12; s16 h14; s16 h16; };
// Event command: attaches one object to another for a range of frames (the attach
// sequence), once the start frame is reached.
/*TARGET 0022f018*/
void sa__EVENT__set_attach_seq(S* s) asm("sa__EVENT__set_attach_seq");
void sa__EVENT__set_attach_seq(S* s) {
  s32 b, a, i;
  if (sa__EVENT__checkStart(s->h4)) return;
  b = -1; a = -1;
  switch (s->h16) {
  case 1: {
    T40* e = sa_event_entry_pool;
    for (i = 0; i < 96; i++, e++) { if (e->w0 != -1 && e->w4 == s->h10) { a = i; break; } }
    e = sa_event_entry_pool;
    for (i = 0; i < 96; i++, e++) { if (e->w0 != -1 && e->w4 == s->h8) { b = i; break; } }
    break; }
  case 0: {
    T40* e = sa_event_entry_pool;
    for (i = 0; i < 96; i++, e++) { if (e->w0 != -1 && e->w4 == s->h8) { b = i; break; } }
    s32 d = sa_event_frame;
    T52* f = sa_event_effect_wk;
    for (i = 0; i < 96; i++, f++) {
      if (f->w4 != -1 && f->w4 == s->h10 && f->w0 == s->h14 && !(d < f->h46)) { a = i; break; }
    }
    break; }
  }
  if (b < 0) return;
  if (a < 0) return;
  switch (s->h16) {
  case 0: sa_event_effect_wk[a].h48 = b; break;
  case 1: ut_1c0d38(sa_event_entry_pool[a].w8, sa_event_entry_pool[b].w8, s->h12, 0); break;
  }
}
}  // namespace n0022f018

// 0022f200 (was src/anon/auto80_199_queue.cpp)
namespace n0022f200 {
// Event command: changes the background colour of an event object over the command's
// frame range.
/*TARGET 0022f200*/
void sa__EVENT__set_bgcol_seq(u32 evCmd) asm("_Z24sa__EVENT__set_bgcol_seqj");
void sa__EVENT__set_bgcol_seq(u32 evCmd) {
    EvCmd* s16v = (EvCmd*)evCmd;
    u32 evEntryWork;
    u32 p;
    u32 q;
    s32 mask = -2;

    if (sa__EVENT__checkStart(((EvCmd*)evCmd)->start_id) != 0) {
        return;
    }
    evEntryWork = func_00227d10(s16v->arg_8);
    YS__OBJ__is_valid(((EvEntryWork*)evEntryWork)->obj);  // list_contains_ptr
    if (s16v->arg_a != 0) {
        EvActor* evActor = (EvActor*)((EvEntryWork*)evEntryWork)->obj;
        u32 q1 = evActor->flags_108;
        q1 = q1 & (u32)mask;
        evActor->flags_108 = q1;
        goto L0022f254;
    }
    p = ((EvEntryWork*)evEntryWork)->obj;
    q = ((EvActor*)p)->flags_108;
    q = q | 0x1;
    ((EvActor*)p)->flags_108 = q;
L0022f254:
    return;
}
}  // namespace n0022f200

// 0022f280 (was src/anon/auto80_199_queue.cpp)
namespace n0022f280 {
// Event command: unless sa__EVENT__checkStart returns nonzero, calls func_00194070 (when arg_a is 1) or
// func_00194088 with arg_8 on the event object; probably sets or clears a flag.
/*TARGET 0022f280*/
void func_0022f280(u32 evCmd) asm("_Z13func_0022f280j");
void func_0022f280(u32 evCmd) {
    u32 s16v = evCmd;
    u32 evEntryWork;

    if (sa__EVENT__checkStart(((EvCmd*)evCmd)->start_id) != 0) {
        return;
    }
    evEntryWork = func_00227d10(((EvCmd*)s16v)->arg_6);
    YS__OBJ__is_valid(((EvEntryWork*)evEntryWork)->obj);  // list_contains_ptr
    if (((EvCmdB*)s16v)->arg_a == 1) {
        func_00194070(((EvEntryWork*)evEntryWork)->obj, ((EvCmdB*)s16v)->arg_8);
    } else {
        func_00194088(((EvEntryWork*)evEntryWork)->obj, ((EvCmdB*)s16v)->arg_8);
    }
}
}  // namespace n0022f280

// 0022f308 (was src/anon/batch_wcx.cpp)
namespace n0022f308 {
typedef void (*VFn)(u8*);
// 0x001ea100: definition moved into src/anon/unit_001e8ac8.cpp
s32 sa__EVENT__checkStart(s16) asm("sa__EVENT__checkStart");
u8* func_00227d10(s16) asm("func_00227d10");
void YS__OBJ__is_valid(u8*) asm("YS__OBJ__is_valid");
// list_contains_ptr
s32 func_001c0cd8(u8*) asm("func_001c0cd8");
void func_001c0e60(u8*) asm("func_001c0e60");
void sa__EVENT__clearMotionCtrlWk(s16) asm("sa__EVENT__clearMotionCtrlWk");
void event_free_read_wk_task(void) asm("event_free_read_wk_task");
u8* func_00102c18(s32, s32, void (*)(void)) asm("func_00102c18");
union HP { s16 h[4]; u8* q; };
// Event command: frees the memory sequence of an event entry, removes its object and
// clears its motion control slot.
/*TARGET 0022f308*/
void sa__EVENT__set_bin_seq_mem(HP* hp) asm("sa__EVENT__set_bin_seq_mem");
void sa__EVENT__set_bin_seq_mem(HP* hp)
{
    s16* p = hp->h;
    if (sa__EVENT__checkStart(p[2])) return;
    EvEntryWork* e = (EvEntryWork*)func_00227d10(p[3]);
    YS__OBJ__is_valid((u8*)e->obj);  // list_contains_ptr
    if (func_001c0cd8((u8*)e->obj)) func_001c0e60((u8*)e->obj);
    (*(VFn*)(*(u8**)e->obj + 40))((u8*)e->obj);
    e->obj = 0;
    sa__EVENT__clearMotionCtrlWk(hp->h[3]);
    ((TASK*)func_00102c18(1, 0xa7ee, event_free_read_wk_task))->arg_s = hp->h[3];
}
}  // namespace n0022f308

// 0022f3a8 (was src/anon/batch_w3911.cpp)
namespace n0022f3a8 {
struct Obj { u8 pad[943]; u8 a; };
struct Ent { s32 id; s32 pad4; Obj* obj; s32 start; s32 end; u8 from; u8 to; u8 pad[18]; };
extern Ent* sa_event_entry_pool asm("sa_event_entry_pool");
extern s32 sa_event_frame asm("sa_event_frame");
void YS__OBJ__is_valid(Obj*) asm("YS__OBJ__is_valid");
/*TARGET 0022f3a8*/
// Fade each live entry's object value from 'from' to 'to' over [start, end).
// The FULL path is written in both arms so CSE shares one hi(sa_event_entry_pool) and
// cross-jumping merges the copies into the original's single out-of-line block.
void sa__EVENT__entry_ctrl(void) asm("sa__EVENT__entry_ctrl");
// Fade each live entry's object value from 'from' to 'to' over [start, end).
// The FULL path is written in both arms so CSE shares one hi(sa_event_entry_pool) and
// cross-jumping merges the copies into the original's single out-of-line block.
void sa__EVENT__entry_ctrl(void)
{
    if (sa_event_entry_pool == 0) return;
    s32 now = sa_event_frame;
    for (s32 i = 0; i < 96; i++) {
        Ent* e = (Ent*)(i*40 + (u32)sa_event_entry_pool);
        if (e->id == -1 || e->obj == 0) continue;
        Obj* o = e->obj;
        s32 st = e->start;
        if (st < 0 || now < st) continue;
        s32 en = e->end;
        if (now < en) {
            if (st != en) {
                u8 v = (s32)((f32)(now - st) * (f32)(e->to - e->from) / (f32)(en - st) + (f32)e->from);
                YS__OBJ__is_valid(o);
                sa_event_entry_pool[i].obj->a = v;
            } else {
                YS__OBJ__is_valid(o);
                sa_event_entry_pool[i].obj->a = sa_event_entry_pool[i].to;
            }
        } else {
            YS__OBJ__is_valid(o);
            sa_event_entry_pool[i].obj->a = sa_event_entry_pool[i].to;
        }
    }
}
}  // namespace n0022f3a8

// 0022f4f0 (was src/anon/batch_w12.cpp)
namespace n0022f4f0 {
extern u8* sa_event_entry_pool asm("sa_event_entry_pool");
// Returns the skeleton name of the event entry with the given id, or null.
/*TARGET 0022f4f0*/
u8* sa__EVENT__getSkeltonName(s32 id) asm("sa__EVENT__getSkeltonName");
u8* sa__EVENT__getSkeltonName(s32 id) {
    u8* p = sa_event_entry_pool;
    s32 i;
    for (i = 0; i < 96; i++, p += 40)
        if (*(s32*)p == id) return p + 23;
    return 0;
}
}  // namespace n0022f4f0

// 0022f528 (was src/anon/batch_w225.cpp)
namespace n0022f528 {
void strcpy(void*, void*) asm("strcpy");
void event_idx_add(void*) asm("event_idx_add");
// 0x001904f0: definition moved into src/anon/unit_001900d0.cpp

struct K_w225 { s32 a, b, c, d, e; u8 f0, f1, f2, f3; u8 g[24]; };
// Event command: adds an event index entry with the command's start id and arg_6; the name at
// offset 8 is only copied into an unused temporary.
/*TARGET 0022f528*/
void sa__EVENT__set_chara(u8* o) asm("sa__EVENT__set_chara");
void sa__EVENT__set_chara(u8* o) {
    {
        K_w225 t; t.a = -1; t.b = -1; t.c = 0; t.f2 = 0; t.f3 = 0;
        strcpy(&t.f3, o + 8);
    }
    K_w225 k; k.a = ((EvCmd*)o)->start_id; k.b = ((EvCmd*)o)->arg_6; k.c = 0; k.d = -1; k.e = -1; k.f0 = 0; k.f1 = 0;
    event_idx_add(&k);
}
}  // namespace n0022f528

// 0022f5a0 (was src/anon/batch_w50.cpp)
namespace n0022f5a0 {
void YS__OBJENTRY__ReadRequest(u32, s32, s32) asm("YS__OBJENTRY__ReadRequest");
u8* func_00227d10(u32) asm("func_00227d10");
/*TARGET 0022f5a0*/
void sa__EVENT__chara_read_set(u32 a, u32 b, u32 c) asm("sa__EVENT__chara_read_set");
void sa__EVENT__chara_read_set(u32 a, u32 b, u32 c) {
    YS__OBJENTRY__ReadRequest(b | 0x40000000, -1, 30);
    func_00227d10(c)[22] = 1;
}
}  // namespace n0022f5a0

// 0022f5e8 (was src/anon/batch_w85.cpp)
namespace n0022f5e8 {
struct Obj22f;
struct Obj22fvt { u8 pad[40]; void (*f40)(Obj22f*); };
struct Obj22f { Obj22fvt* vt; };
void YS__OBJ__is_valid(Obj22f*) asm("YS__OBJ__is_valid");
// list_contains_ptr
void sa__EVENT__clearMotionCtrlWk(u32) asm("sa__EVENT__clearMotionCtrlWk");
struct Ent22f { s32 id; u32 f4; Obj22f* obj; u8 pad[28]; };
union Tbl22f { Ent22f* p; u8 c; };
extern Tbl22f sa_event_entry_pool asm("sa_event_entry_pool");
/*TARGET 0022f5e8*/
// releases every live entry; returns whether any was released
s32 sa__EVENT__leaveAllObj(void) asm("sa__EVENT__leaveAllObj");
// releases every live entry; returns whether any was released
s32 sa__EVENT__leaveAllObj(void) {
    s32 r = 0;
    s32 i;
    if (!sa_event_entry_pool.p) return 0;
    for (i = 0; i < 96; i++) {
        if (sa_event_entry_pool.p[i].obj) {
            YS__OBJ__is_valid(sa_event_entry_pool.p[i].obj);  // list_contains_ptr
            sa_event_entry_pool.p[i].obj->vt->f40(sa_event_entry_pool.p[i].obj);
            sa_event_entry_pool.p[i].obj = 0;
            sa__EVENT__clearMotionCtrlWk(sa_event_entry_pool.p[i].f4);
            sa_event_entry_pool.p[i].id = -1;
            r = 1;
        }
    }
    return r;
}
}  // namespace n0022f5e8

// 0022f6b8 (was src/anon/batch_w84.cpp)
namespace n0022f6b8 {
// Converts a degree rotation (y offset by 180) to radians and applies it.
void YS__OBJ__set_xyzrot(void*, f32*) asm("YS__OBJ__set_xyzrot");
void func_0016aeb8(void*, f32) asm("func_0016aeb8");
s32 func_002283b0(void*, f32*) asm("func_002283b0");
static inline void DegToRad(u8* p, f32* v) {
    v[0] = v[0] * 0.0174532924f;
    v[1] = (v[1] + 180.0f) * 0.0174532924f;
    v[2] = -(v[2] * 0.0174532924f);
    YS__OBJ__set_xyzrot(p, v);
}
// Event command: sets an actor's rotation in degrees (only the Y angle when the other
// two are zero).
/*TARGET 0022f6b8*/
void sa__EVENT__set_rot(u8* p, f32* v) asm("sa__EVENT__set_rot");
void sa__EVENT__set_rot(u8* p, f32* v) {
    if (((EvActor*)p)->flags_588 & 0x800000) {
        DegToRad(p, v);
        return;
    }
    if ((v[0] == 0.0f && v[2] == 0.0f) || !func_002283b0(p, v)) {
        func_0016aeb8(p, v[1] * 0.0174532924f);
        return;
    }
    DegToRad(p, v);
}
}  // namespace n0022f6b8

// 0022f7c0 (was src/anon/batch_w92.cpp)
namespace n0022f7c0 {
// ---- 22f7c0 ----
struct V22f {
    f32 x, y, z, w;
    V22f() {}
    V22f(const V22f& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
} __attribute__((aligned(16)));
struct E22f { s32 f0; s32 id; void* obj; u32 pad[7]; };
s32 sa__EVENT__checkStart(u16) asm("sa__EVENT__checkStart");
void YS__OBJ__is_valid(void*) asm("YS__OBJ__is_valid");
// list_contains_ptr
f32 func_00227c78(u8*) asm("func_00227c78");
void YS__OBJ__reset_pos(void*, V22f) asm("YS__OBJ__reset_pos");
void sa__EVENT__set_rot(void*, V22f*) asm("sa__EVENT__set_rot");
extern E22f* sa_event_entry_pool asm("sa_event_entry_pool");
// Event command: places a binary-set object at its start position and rotation when the
// start frame is reached.
/*TARGET 0022f7c0*/
void sa__EVENT__set_bin_seq_posi(u8* s) asm("sa__EVENT__set_bin_seq_posi");
void sa__EVENT__set_bin_seq_posi(u8* s) {
    if (sa__EVENT__checkStart(((EvCmdPosi*)s)->start_id)) return;
    if (((EvCmdPosi*)s)->field_4) return;
    f32 one = 1.0f;
    for (s32 i = 0; i < 96; i++) {
        E22f* e = (E22f*)((u32)(i * 40) + (u32)sa_event_entry_pool);
        if (e->f0 < 0) continue;
        if (((EvCmdPosi*)s)->entry_id != e->id) continue;
        void* o = e->obj;
        YS__OBJ__is_valid(o);  // list_contains_ptr
        V22f a, unused, b;
        (void)&unused;
        a.x = func_00227c78(s + 8);
        a.y = func_00227c78(s + 12);
        a.z = func_00227c78(s + 16);
        a.w = one;
        b.x = func_00227c78(s + 20);
        b.y = func_00227c78(s + 24);
        b.z = func_00227c78(s + 28);
        b.w = one;
        YS__OBJ__reset_pos(o, a);
        sa__EVENT__set_rot(o, &b);
        return;
    }
}
}  // namespace n0022f7c0

// 0022f8e8 (was gap)
namespace n0022f8e8 {
void func_0022f8e8(void) asm("func_0022f8e8");
void func_0022f8e8(void) {}
}  // namespace n0022f8e8

// 0022f8f0 (was src/anon/tiny_auto80_queue.cpp)
namespace n0022f8f0 {
/*TARGET 0022f8f0*/
f32 vec4_dot(f32* a0, f32* a1) asm("_Z8vec4_dotPfS_");
f32 vec4_dot(f32* a0, f32* a1) {  // vec4_dot
    return a0[0] * a1[0] + a0[1] * a1[1] + a0[2] * a1[2] + a0[3] * a1[3];
}
}  // namespace n0022f8f0

// 0022f928 (was src/anon/batch_w1690_nsa.cpp)
namespace n0022f928 {
inline void* operator new(unsigned int, void* p) { return p; }
struct W1690Vec {
    f32 x, y, z, w;
    W1690Vec() {}
    W1690Vec(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    W1690Vec(const W1690Vec& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    W1690Vec& operator=(const W1690Vec& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct W1690Mtx {
    W1690Vec r0, r1, r2, r3;
    W1690Mtx(const W1690Vec& a, const W1690Vec& b, const W1690Vec& c, const W1690Vec& d) : r0(a), r1(b), r2(c), r3(d) {}
    W1690Vec operator*(const W1690Vec& v) const {
        W1690Vec o;
        asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
struct W1690Pt { f32 x, y, z; };
extern s8 event_hermite_basis_guard asm("event_hermite_basis_guard");
extern W1690Mtx event_hermite_basis_matrix asm("event_hermite_basis_matrix");
void func_00230d68(void) asm("func_00230d68");
void func_002fd188(void (*)(void)) asm("func_002fd188");
f32 vec4_dot(const W1690Vec*, const W1690Vec*) asm("vec4_dot");
/*TARGET 0022f928*/
// Cubic Hermite interpolation: p0, p1 are the end points, t0, t1 the tangents.
// The basis matrix is a function-local static (guard event_hermite_basis_guard, empty atexit dtor func_00230d68).
void event_hermite_eval(W1690Pt* out, W1690Pt* p0, W1690Pt* p1, W1690Pt* t0, W1690Pt* t1, f32 t) asm("event_hermite_eval");
// Cubic Hermite interpolation: p0, p1 are the end points, t0, t1 the tangents.
// The basis matrix is a function-local static (guard event_hermite_basis_guard, empty atexit dtor func_00230d68).
void event_hermite_eval(W1690Pt* out, W1690Pt* p0, W1690Pt* p1, W1690Pt* t0, W1690Pt* t1, f32 t)
{
    if (!event_hermite_basis_guard) {
        W1690Vec r0(2.0f, -2.0f, 1.0f, 1.0f);
        W1690Vec r1(-3.0f, 3.0f, -2.0f, -1.0f);
        W1690Vec r2(0.0f, 0.0f, 1.0f, 0.0f);
        W1690Vec r3(1.0f, 0.0f, 0.0f, 0.0f);
        new (&event_hermite_basis_matrix) W1690Mtx(r0, r1, r2, r3);
        event_hermite_basis_guard = 1;
        func_002fd188(func_00230d68);
    }
    f32 t2 = t * t;
    W1690Vec v(t2 * t, t2, t, 1.0f);
    v = event_hermite_basis_matrix * v;
    W1690Vec x(p0->x, p1->x, t0->x, t1->x);
    W1690Vec y(p0->y, p1->y, t0->y, t1->y);
    W1690Vec z(p0->z, p1->z, t0->z, t1->z);
    out->x = vec4_dot(&v, &x);
    out->y = vec4_dot(&v, &y);
    out->z = vec4_dot(&v, &z);
}
}  // namespace n0022f928

// 0022fb98 (was src/anon/batch_w1691_nsa.cpp)
namespace n0022fb98 {
// Uniform cubic B-spline point evaluation (needs -fno-strict-aliasing: the four freed
// basis-row temporaries are merged into one stack slot, which fixes the local layout).
inline void* operator new(unsigned int, void* p) { return p; }
#define W1691_QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct W1691Vec {
    f32 x, y, z, w;
    W1691Vec() {}
    W1691Vec(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    W1691Vec(const W1691Vec& o) { W1691_QCOPY(this, &o); }
    W1691Vec& operator=(const W1691Vec& o) { if (this != &o) W1691_QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
struct W1691Mtx {
    W1691Vec r0, r1, r2, r3;
    W1691Mtx(const W1691Vec& a, const W1691Vec& b, const W1691Vec& c, const W1691Vec& d) : r0(a), r1(b), r2(c), r3(d) {}
    // VU0 matrix * column vector.
    W1691Vec operator*(const W1691Vec& v) const {
        W1691Vec o;
        asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
struct W1691Point { f32 x, y, z; };
f32 vec4_dot(const W1691Vec* a, const W1691Vec* b) asm("vec4_dot");
// vec4_dot
extern s8 event_bspline_basis_guard asm("event_bspline_basis_guard");
// basis-matrix init guard
extern W1691Mtx event_bspline_basis_matrix asm("event_bspline_basis_matrix");
// B-spline basis matrix
void func_00230d70(void) asm("func_00230d70");
// basis-matrix destructor (empty)
void func_002fd188(void (*)(void)) asm("func_002fd188");
/*TARGET 0022fb98*/
// atexit-style registration

// out = B-spline point at parameter t for control points p0..p3.
void event_bspline_eval(W1691Point* out, f32 t, const W1691Point* p0, const W1691Point* p1, const W1691Point* p2, const W1691Point* p3) asm("event_bspline_eval");
// atexit-style registration

// out = B-spline point at parameter t for control points p0..p3.
void event_bspline_eval(W1691Point* out, f32 t, const W1691Point* p0, const W1691Point* p1, const W1691Point* p2, const W1691Point* p3) {
    if (!event_bspline_basis_guard) {
        W1691Vec r0(-1.0f / 6, 0.5f, -0.5f, 1.0f / 6);
        W1691Vec r1(0.5f, -1.0f, 0.5f, 0.0f);
        W1691Vec r2(-0.5f, 0.0f, 0.5f, 0.0f);
        W1691Vec r3(1.0f / 6, 2.0f / 3, 1.0f / 6, 0.0f);
        new (&event_bspline_basis_matrix) W1691Mtx(r0, r1, r2, r3);
        event_bspline_basis_guard = 1;
        func_002fd188(func_00230d70);
    }
    W1691Vec c(t * t * t, t * t, t, 1.0f);
    c = event_bspline_basis_matrix * c;
    W1691Vec px(p0->x, p1->x, p2->x, p3->x);
    W1691Vec py(p0->y, p1->y, p2->y, p3->y);
    W1691Vec pz(p0->z, p1->z, p2->z, p3->z);
    out->x = vec4_dot(&c, &px);
    out->y = vec4_dot(&c, &py);
    out->z = vec4_dot(&c, &pz);
}
}  // namespace n0022fb98
#undef W1691_QCOPY

// 0022fe08 (was src/anon/batch_w1692_nsa.cpp)
namespace n0022fe08 {
// Curve evaluation for a looping key list (0x0022fe08). VU0 vector ops are inline asm.
struct SplV3 { f32 x, y, z; };
struct SplVec {
    f32 x, y, z, w;
    SplVec() {}
    SplVec(f32 x_, f32 y_, f32 z_, f32 w_) { x = x_; y = y_; z = z_; w = w_; }
    SplVec& operator=(const SplVec& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline SplVec operator*(const SplVec& v, f32 k) {
    SplVec r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
                 : : "r"(&r), "r"(&v), "f"(k) : "$8", "memory");
    return r;
}
static inline SplVec operator-(const SplVec& a, const SplVec& b) {
    SplVec r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline SplVec operator+(const SplVec& a, const SplVec& b) {
    SplVec r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
// One key: position plus outgoing and incoming Bezier control points.
struct SplKey { SplV3 pos; SplV3 out; SplV3 in; f32 pad; };
struct Spline { u8 pad0[6]; s16 num; s16 type; u8 pad1[6]; SplKey key[1]; };
#define SPL_VEC(v) (v).x, (v).y, (v).z, 0.0f
void event_hermite_eval(SplVec* out, const SplVec* p0, const SplVec* p1, const SplVec* m0, const SplVec* m1, f32 t) asm("event_hermite_eval");
void event_bspline_eval(SplVec* out, const SplVec* a, const SplVec* b, const SplVec* c, const SplVec* d, f32 t) asm("event_bspline_eval");
// Evaluates segment `idx` of an event camera spline at `t` (0-1) into `out`, using
// Hermite or B-spline maths depending on the spline kind.
/*TARGET 0022fe08*/
void event_spline_eval_segment(SplVec* out, f32 t, Spline* s, s32 idx) asm("event_spline_eval_segment");
void event_spline_eval_segment(SplVec* out, f32 t, Spline* s, s32 idx) {
    s32 n = s->num;
    s32 i = idx % n;
    s32 ip = (i + n - 1) % n;
    s32 i1 = (i + 1) % n;
    s32 i2 = (i + 2) % n;
    SplVec m0, m1;
    SplKey* k = s->key;

    switch (s->type) {
    case 0: { // linear
        SplVec a(SPL_VEC(k[i].pos));
        SplVec b(SPL_VEC(k[i1].pos));
        *out = a * (1.0f - t) + b * t;
        break;
    }
    case 1: { // Bezier, converted to Hermite tangents
        SplVec a(SPL_VEC(k[i].out));
        SplVec b(SPL_VEC(k[i].pos));
        SplVec c(SPL_VEC(k[i1].pos));
        SplVec d(SPL_VEC(k[i1].in));
        m0 = (a - b) * 3.0f;
        m1 = (c - d) * 3.0f;
        event_hermite_eval(out, &b, &c, &m0, &m1, t);
        break;
    }
    case 2: { // uniform B-spline
        SplVec a(SPL_VEC(k[ip].pos));
        SplVec b(SPL_VEC(k[i].pos));
        SplVec c(SPL_VEC(k[i1].pos));
        SplVec d(SPL_VEC(k[i2].pos));
        event_bspline_eval(out, &a, &b, &c, &d, t);
        break;
    }
    case 3: { // Catmull-Rom
        SplVec a(SPL_VEC(k[i1].pos));
        SplVec b(SPL_VEC(k[ip].pos));
        SplVec c(SPL_VEC(k[i2].pos));
        SplVec d(SPL_VEC(k[i].pos));
        m0 = (a - b) * 0.5f;
        m1 = (c - d) * 0.5f;
        event_hermite_eval(out, &d, &a, &m0, &m1, t);
        break;
    }
    }
}
}  // namespace n0022fe08
#undef SPL_VEC

// 00230260 (was src/anon/batch_w2367.cpp)
namespace n00230260 {
struct W2367Vec3 { f32 x, y, z; };
// 0x0018a100: definition moved into src/anon/unit_00189d38.cpp

// Yaw that faces from a towards b, written as (0, yaw, 0).
f32 f_atan2f(f32, f32) asm("f_atan2f");
f32 FixRadian_w2367(f32) asm("_ZN2YS4MATH9FixRadianEf");
// Works out the Y rotation that faces from point a to point b.
/*TARGET 00230260*/
void calc_rot_y_toward(W2367Vec3* a, W2367Vec3* b, W2367Vec3* out) asm("calc_rot_y_toward");
void calc_rot_y_toward(W2367Vec3* a, W2367Vec3* b, W2367Vec3* out) {
    f32 t = f_atan2f(b->x - a->x, b->z - a->z);
    t = 3.14159274f - t;
    t = FixRadian_w2367(t);
    out->x = 0; out->y = t; out->z = 0;
}
}  // namespace n00230260

