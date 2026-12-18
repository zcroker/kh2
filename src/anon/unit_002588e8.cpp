/*
 * System overview: Save/Load menus and the memory card (plus pause fades).
 * What it does in the game: the save and load screens (slot list, "save over this file?",
 * not enough space, card errors) and the memory card work behind them: checking the card and
 * its system data, free space, making the save file and icon, reading and writing the data.
 * It also has the pause fade helpers.
 * Main classes: Tz::CmSave (Init, Setup, Control, Draw, Exit and the Ctrl* states such as
 * CtrlSlot, CtrlDataSave, CtrlChkFreeSize, CtrlErrorConfirm), Tz::CmLoad, Tz::CmSLBase (the
 * shared save/load list base), Tz::CmComm (confirm windows, item and pad icons, munny and time),
 * Tz::MCard and Tz::McSys (save file names, directory info, icon.sys, save RAM copy),
 * YI::MCARD (the card driver: format, make dir/file, read, write, delete results),
 * Pause (StartFade, EndFade, isPause, isExistFade, isLoopFade, SetNextMenu).
 * Connections: Tz menu helpers (Select, MenuCursor, CMenuHelp, TimeDraw, MunnyDraw, Layout),
 * YI::LAYOUT and YI::IMAGE_CACHE, YS::CACHE_BUFF, the save RAM (src/common/saveram.cpp),
 * MENU__pauseExit, the camp menu (GetWorldMapType).
 */
// Linked unit 0x002588e8-0x0025da20 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../tozawa/cmenu_pause.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../tz/ui_accessors.hpp"
#include "../tozawa/item_info.hpp"
#include "../tozawa/multi_seq.hpp"
#include "../tozawa/party_info.hpp"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "unit_00153ea0.h"
#include "unit_0028f1e0.hpp"
#include "unit_0023e5d0_structs.hpp"
#include "tiny_auto80_queue_objs.hpp"
#include "unit_002588e8_structs.hpp"

// 002588e8 (was src/anon/batch_w1594.cpp)
namespace n002588e8 {
struct O25;
struct O25V { u8 pad[20]; void (*f)(O25*); };
struct O25 { O25V* vt; u8 pad[384]; s32 id; };
s32 dk_obj2d_is_registered(O25*) asm("dk_obj2d_is_registered");
void func_00138c10(O25*, s32) asm("func_00138c10");
void func_0028d8c0(O25*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
extern O25* pause_bg_sprite asm("pause_bg_sprite");
extern s32 pause_layout asm("pause_layout");
// Creates, changes or removes the pause menu background sprite (`a` < 0 removes it).
/*TARGET 002588e8*/
void Tz__Pause__CreateBg(s32 a) asm("Tz__Pause__CreateBg");
void Tz__Pause__CreateBg(s32 a) {
    if (a >= 0) {
        if (!dk_obj2d_is_registered(pause_bg_sprite)) {
            func_0028d8c0(pause_bg_sprite, 30001, 0, 0, pause_layout, a, -1, 0);
            return;
        }
        if (pause_bg_sprite->id != a) {
            func_00138c10(pause_bg_sprite, a);
        }
    } else if (dk_obj2d_is_registered(pause_bg_sprite)) {
        pause_bg_sprite->vt->f(pause_bg_sprite);
    }
}
}  // namespace n002588e8

// 002589b0 (was src/anon/batch_w1590.cpp)
namespace n002589b0 {
struct W1590Obj;
struct W1590VT { void* f[5]; void (*fn)(W1590Obj*); };
struct W1590Obj { W1590VT* vt; };
s32 dk_obj2d_is_registered(W1590Obj*) asm("dk_obj2d_is_registered");
extern W1590Obj* pause_layout asm("pause_layout");
extern W1590Obj* pause_bg_sprite asm("pause_bg_sprite");
// Closes the pause menu background and its layout.
/*TARGET 002589b0*/
void pause_leave_bg(void) asm("pause_leave_bg");
void pause_leave_bg(void) {
    if (pause_bg_sprite && dk_obj2d_is_registered(pause_bg_sprite)) {
        pause_bg_sprite->vt->fn(pause_bg_sprite);
    }
    if (pause_layout && dk_obj2d_is_registered(pause_layout)) {
        pause_layout->vt->fn(pause_layout);
    }
}
}  // namespace n002589b0

// 00258a30 (was src/anon/batch_w29.cpp)
namespace n00258a30 {
u32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
extern u32 pause_bg_sprite asm("pause_bg_sprite");
extern u32 pause_layout asm("pause_layout");
// Returns 1 while the pause background sprite or the pause layout is still registered.
/*TARGET 00258a30*/
u32 pause_bg_exists(void) asm("pause_bg_exists");
u32 pause_bg_exists(void) {
    u32 r = 0;
    if (pause_bg_sprite) r = dk_obj2d_is_registered(pause_bg_sprite) != 0;
    if (!r && pause_layout) r = dk_obj2d_is_registered(pause_layout) != 0;
    return r;
}
}  // namespace n00258a30

// 00258a88 (was src/anon/batch_w7.cpp)
namespace n00258a88 {
u32 func_002537c8(u32) asm("func_002537c8");
void func_0023fa08(u32, u32) asm("func_0023fa08");
extern u32 pause_layfile asm("pause_layfile");
/*TARGET 00258a88*/
void pause_set_lead_mes(void) asm("pause_set_lead_mes");
void pause_set_lead_mes(void) {
    func_0023fa08(pause_layfile, func_002537c8(0));
}
}  // namespace n00258a88

// 00258ab0 (was gap)
// shared by the functions below (was copied into each namespace)
struct E32;
struct VecD;
struct E32 { u32 a, b, flags; u8 pad[20]; };
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));

namespace n00258ab0 {
extern u8 D_0035f070 asm("D_0035f070");
extern u8 D_0035f0b0 asm("D_0035f0b0");
extern u8 D_0035f0b1 asm("D_0035f0b1");
extern u8 D_0035f0b2 asm("D_0035f0b2");
extern u32 mcard_mcsys asm("mcard_mcsys");
extern u32 cm_sl_list_sel asm("cm_sl_list_sel");
extern u8 D_00372f20[] asm("D_00372f20");
extern u8 D_00372eb8[] asm("D_00372eb8");
void Tz__CmSLBase__InitLayUnit(s32, s32) asm("Tz__CmSLBase__InitLayUnit");
void Tz__CmSLBase__InitDummySeq(s32) asm("Tz__CmSLBase__InitDummySeq");
void Tz__CmSLBase__InitSeqNumTbl(void*) asm("Tz__CmSLBase__InitSeqNumTbl");
void Tz__CmComm__InitConfirmMess(void*) asm("Tz__CmComm__InitConfirmMess");
void Tz__CmSLBase__Init() asm("Tz__CmSLBase__Init");
void Tz__McSys__SetGameClear(u32, s32) asm("Tz__McSys__SetGameClear");
u8* func_00103eb0() asm("func_00103eb0");
void TASK_MANAGER__create_thread(u32, u32, u32, u32, u32) asm("TASK_MANAGER__create_thread");
void zero_global_byte_b() asm("zero_global_byte_b");
void func_002b47a0() asm("func_002b47a0");
s32 YS__CACHE_BUFF__IsFlushing() asm("YS__CACHE_BUFF__IsFlushing");
void func_00170888(u32) asm("func_00170888");
void Tz__CMData__FreeDataIdx(s32) asm("Tz__CMData__FreeDataIdx");
void Tz__CmComm__DataLoad(s32) asm("Tz__CmComm__DataLoad");
void Tz__CmComm__DataLoadWait(s32, u32) asm("Tz__CmComm__DataLoadWait");
void func_002b63a8() asm("_ZN2Tz8CmSLBase11SetLeadDataEv");
void softreset_task_request_stop() asm("softreset_task_request_stop");
void func_00102448(u32, s32) asm("func_00102448");
void Tz__CmSave__Setup() asm("Tz__CmSave__Setup");
void func_00242618(s32, s32) asm("func_00242618");
void YI__IMAGE_CACHE__Clear() asm("YI__IMAGE_CACHE__Clear");
void YI__MCARD__Control() asm("YI__MCARD__Control");
s32 Tz__CmSave__Control() asm("Tz__CmSave__Control");
void Tz__CmSave__Draw() asm("Tz__CmSave__Draw");
void menu_data_block1_ensure_loaded(u32) asm("menu_data_block1_ensure_loaded");
void YI__MCARD__Sync(s32) asm("YI__MCARD__Sync");
s32 func_00233e60() asm("func_00233e60");
void Tz__CmLoad__Setup() asm("Tz__CmLoad__Setup");
s32 Tz__CmLoad__Control() asm("Tz__CmLoad__Control");
void Tz__CmLoad__Draw() asm("Tz__CmLoad__Draw");
s64 func_00287bc0_l() asm("func_00287bc0");
s32 func_0028b040(u32) asm("func_0028b040");
E32* func_00241f10() asm("func_00241f10");
void func_002598b8(u32) asm("func_002598b8");
void func_0025d7f8(u32) asm("func_0025d7f8");

void func_00258ab0() asm("func_00258ab0");
void func_00258ab0() { D_0035f070 = 1; }

}  // namespace n00258ab0

// 00258ac0 (was src/anon/tiny_jal_wrappers_flex.cpp)
namespace n00258ac0 {
extern u8 pause_layout asm("pause_layout");
u32 dk_obj2d_is_registered(u32, u32, u32, u32) asm("_Z22dk_obj2d_is_registeredjjjj");
/*TARGET 00258ac0*/
u32 pause_get_bg_layout(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19pause_get_bg_layoutjjjj");
u32 pause_get_bg_layout(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r16 = 0u;
    r4 = *(u32*)((u32)&pause_layout);
    r2 = dk_obj2d_is_registered(r4, r5, r6, r7);
    r2 = *(u32*)((u32)&pause_layout);
    return r2;
}
}  // namespace n00258ac0

// 00258af0 (was src/tozawa/cmenu_pause.cpp)
namespace Tz { // method 00258af0
extern s16 tz_pause_next_menu_id asm("tz_pause_next_menu_id");  // pause next-menu id (u16 at pause_menu_active + 6)
/*TARGET 00258af0*/
void Pause::SetNextMenu(s32 nextMenu) {
    tz_pause_next_menu_id = (u16)nextMenu;
}
}  // Tz

// 00258b00 (was src/anon/tiny_wrappers_more80_relaxed.cpp)
namespace n00258b00 {
u32 func_00138480(u32, u32, u32, u32) asm("_Z13func_00138480jjjj");
extern u8 D_0035f080 asm("D_0035f080");
extern u8 D_0035f084 asm("D_0035f084");
// Stores two values and calls a 2D sprite setup with id 0.
/*TARGET 00258b00*/
u32 func_00258b00(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00258b00jjjj");
u32 func_00258b00(u32 a0, u32 a1, u32 a2, u32 a3) {
    *(u32*)((u32)((u32)&D_0035f080)) = (u32)(a0);
    *(u32*)((u32)((u32)&D_0035f084)) = (u32)(a1);
    return func_00138480(0x00000000u, a1, a2, a3);
}
}  // namespace n00258b00

// 00258b28 (was src/anon/batch_w1666.cpp)
namespace n00258b28 {
extern u8 D_0035f06b asm("D_0035f06b");
/*TARGET 00258b28*/
void func_00258b28(s32 a) asm("func_00258b28");
void func_00258b28(s32 a) { D_0035f06b = a; }
}  // namespace n00258b28

// 00258b38 (was src/tozawa/cmenu_pause.cpp)
namespace Tz { // method 00258b38
u32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
extern u32 pause_fade_sprite asm("pause_fade_sprite");
extern u32 pause_layout asm("pause_layout");
extern u32 pause_fade_end_cb asm("pause_fade_end_cb");
// Starts the pause menu fade in and remembers the callback to run when it ends.
/*TARGET 00258b38*/
void Pause::StartFade(void (*cb)()) {
    u32 callback = (u32)cb;
    dk_obj2d_is_registered((u32)pause_fade_sprite);
    CreateFadeObject((u32)pause_fade_sprite, 30036, 0, 0, pause_layout, 5, 1, 0);
    YiSequence* seq = &((DkSprite*)pause_fade_sprite)->seq;  // the union member form (flags.w) costs 2 instructions
    u32 seqFlags = *(u32*)&seq->flags;
    seqFlags |= 8u;
    *(u32*)&seq->flags = seqFlags;
    ((DkSprite*)pause_fade_sprite)->field_195 = 1;
    pause_fade_end_cb = callback;
}
}  // Tz

// 00258bc0 (was src/tozawa/cmenu_pause.cpp)
namespace Tz { // method 00258bc0
u32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
void func_00138c10(u32, u32) asm("func_00138c10");
extern u32 pause_fade_sprite asm("pause_fade_sprite");
extern u32 pause_fade_end_cb asm("pause_fade_end_cb");
// Ends the pause screen fade: starts the fade sprite's fade animation and stores the callback to run after it.
/*TARGET 00258bc0*/
void Pause::EndFade(void (*cb)()) {
    u32 callback = (u32)cb;
    dk_obj2d_is_registered((u32)pause_fade_sprite);
    func_00138c10((u32)pause_fade_sprite, 4);
    ((DkSprite*)pause_fade_sprite)->sq_num = -1;
    pause_fade_end_cb = callback;
}
}  // Tz

// 00258c18 (was src/tozawa/cmenu_pause.cpp)
namespace Tz { // method 00258c18
u32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
extern u32 pause_fade_sprite asm("pause_fade_sprite");
// Returns whether the pause menu fade sprite is still registered.
/*TARGET 00258c18*/
u32 Pause::isExistFade() {
    u32 r14 = pause_fade_sprite;
    u32 result = 0u;
    if (r14 != 0u) {
        result = dk_obj2d_is_registered(r14);
    }
    return result;
}
}  // Tz

// 00258c48 (was src/tozawa/cmenu_pause.cpp)
namespace Tz { // method 00258c48
u32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
// Pause menu: returns true while the fade sprite is in its loop sequence.
/*TARGET 00258c48*/
u32 Pause::isLoopFade() {
    u32 r4 = *(u32*)((u32)&pause_fade_sprite);
    u32 result = dk_obj2d_is_registered(r4);
    u32 r15 = *(u32*)((u32)&pause_fade_sprite);
    result = *(u32*)((u32)r15 + (s32)(388));
    result = (u32)(result ^ 0x0001u);
    result = ((u32)result < 0x00000001u);
    return result;
}
}  // Tz

// 00258c80 (was src/anon/auto80_199_queue.cpp)
namespace n00258c80 {
// Runs the callback stored for the end of the pause fade, once the fade sprite has
// finished.
/*TARGET 00258c80*/
void pause_run_end_fade_callback(void) asm("_Z27pause_run_end_fade_callbackv");
void pause_run_end_fade_callback(void) {
    if (pause_fade_end_cb != 0) {
        if (dk_obj2d_is_registered(pause_fade_sprite) != 0) {
            if (func_00258c48() == 0) {
                return;
            }
        }

        ((void(*)(void))pause_fade_end_cb)();
        pause_fade_end_cb = 0;
    }
}
}  // namespace n00258c80

// 00258cd8 (was src/tozawa/cmenu_pause.cpp)
namespace Tz { // method 00258cd8
extern u32 pause_menu_active asm("pause_menu_active");
/*TARGET 00258cd8*/
bool Pause::isPause() {
    s32 v = *(s8*)&pause_menu_active;
    return v != 0;
}
}  // Tz

// 00258ce8 (was src/anon/batch_w30.cpp)
namespace n00258ce8 {
// int_to_float_scaled
extern u16 cm_comm_confirm_msg_ids[3] asm("cm_comm_confirm_msg_ids");
// Sets the three confirmation message ids for the save/load screen (defaults when `a` is
// null).
/*TARGET 00258ce8*/
void Tz__CmComm__InitConfirmMess(u16* a) asm("Tz__CmComm__InitConfirmMess");
void Tz__CmComm__InitConfirmMess(u16* a) {
    if (!a) {
        cm_comm_confirm_msg_ids[0] = 0x9fcf;
        cm_comm_confirm_msg_ids[1] = 0x9fd0;
        cm_comm_confirm_msg_ids[2] = 0x9fd1;
        return;
    }
    u16* d = cm_comm_confirm_msg_ids;
    s32 i;
    for (i = 2; i >= 0; i--) {
        *d++ = *a++;
    }
}
}  // namespace n00258ce8

// 00258d40 (was src/anon/tiny_more2.cpp)
namespace n00258d40 {
extern u32 cm_comm_num_blank_seq asm("cm_comm_num_blank_seq");
extern u32 cm_comm_munny_digit_seq asm("cm_comm_munny_digit_seq");
/*TARGET 00258d40*/
void set_short_pair(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z14set_short_pairjjjj");
void set_short_pair(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a2; (void)a3; *(u16*)&cm_comm_num_blank_seq=(u16)a0; *(u16*)&cm_comm_munny_digit_seq=(u16)a1; }
}  // namespace n00258d40

// 00258d58 (was src/anon/batch_w2.cpp)
namespace n00258d58 {
extern s16 cm_comm_num_blank_seq asm("cm_comm_num_blank_seq");
extern s16 cm_comm_time_separator_seq asm("cm_comm_time_separator_seq");
extern s16 cm_comm_time_digit_seq asm("cm_comm_time_digit_seq");
// Stores the munny and play time values shown on the save screen.
/*TARGET 00258d58*/
void timedraw_set_values(s32 a, s32 b, s32 c) asm("timedraw_set_values");
void timedraw_set_values(s32 a, s32 b, s32 c) {
    cm_comm_num_blank_seq = a;
    cm_comm_time_separator_seq = b;
    cm_comm_time_digit_seq = c;
}
}  // namespace n00258d58

// 00258d78 (was src/anon/batch_w65.cpp)
namespace n00258d78 {
void set_short_pair(u32, u32) asm("set_short_pair");
void timedraw_set_values(u32, u32, u32) asm("timedraw_set_values");
/*TARGET 00258d78*/
void timedraw_set_all(u32 a, u32 b, u32 c, u32 d) asm("timedraw_set_all");
void timedraw_set_all(u32 a, u32 b, u32 c, u32 d) {
    set_short_pair(a, c);
    timedraw_set_values(a, b, d);
}
}  // namespace n00258d78

// 00258dc8 (was src/anon/batch_w8.cpp)
namespace n00258dc8 {
extern s16 cm_comm_num_blank_seq asm("cm_comm_num_blank_seq");
extern s16 cm_comm_time_separator_seq asm("cm_comm_time_separator_seq");
extern s16 cm_comm_munny_digit_seq asm("cm_comm_munny_digit_seq");
extern s16 cm_comm_time_digit_seq asm("cm_comm_time_digit_seq");
// Clears the saved munny and play time values shown on the save screen.
/*TARGET 00258dc8*/
void Tz__CmComm__ResetMunnyAndTime(void) asm("Tz__CmComm__ResetMunnyAndTime");
void Tz__CmComm__ResetMunnyAndTime(void) {
    cm_comm_num_blank_seq = -1;
    cm_comm_time_separator_seq = -1;
    cm_comm_munny_digit_seq = -1;
    cm_comm_time_digit_seq = -1;
}
}  // namespace n00258dc8

// 00258df0 (was src/anon/batch_w1594.cpp)
namespace n00258df0 {
u32 func_002424a0(void) asm("func_002424a0");
void Tz__MultiSeq__setMultiNum(s32, u16*, s32, s32) asm("Tz__MultiSeq__setMultiNum");
extern u16 cm_comm_num_blank_seq asm("cm_comm_num_blank_seq");
extern u16 cm_comm_munny_digit_seq asm("cm_comm_munny_digit_seq");
void Tz__CmComm__SetDrawMunnies(s32 a) asm("_Z12func_00258df0i");
// Shows the player's munny in a six-digit counter, blank leading zeros.
/*TARGET 00258df0*/
void Tz__CmComm__SetDrawMunnies(s32 a) asm("_Z12func_00258df0i");
void Tz__CmComm__SetDrawMunnies(s32 a) {
    u16 buf[6];
    s32 i;
    for (i = 5; i >= 0; i--) buf[5 - i] = cm_comm_num_blank_seq;
    u32 v = func_002424a0();
    for (i = 0; i < 6; i++) {
        u32 d = v % 10;
        v = v / 10;
        if (i != 0 && d == 0 && v == 0) break;
        buf[i] = d + cm_comm_munny_digit_seq;
    }
    Tz__MultiSeq__setMultiNum(a, buf, 6, -1);
}
}  // namespace n00258df0

// 00258eb8 (was src/anon/batch_w1601.cpp)
namespace n00258eb8 {
// ---- b3.cpp
extern u16 cm_comm_num_blank_seq asm("cm_comm_num_blank_seq");
extern u16 cm_comm_time_separator_seq asm("cm_comm_time_separator_seq");
extern u16 cm_comm_time_digit_seq asm("cm_comm_time_digit_seq");
void func_0014cbe0(u32*, u32*, u32*, u32*) asm("func_0014cbe0");
void Tz__MultiSeq__setMultiNum(s32, u16*, s32, s32) asm("Tz__MultiSeq__setMultiNum");
void func_00258eb8_i(s32 a) asm("_Z23Tz__CmComm__SetDrawTimei");
// Save/load menu: builds the play time as digits (minutes, a separator, then up to 3
// hour digits without leading zeros) and sets them on number sprite `a`.
/*TARGET 00258eb8*/
void func_00258eb8_i(s32 a) asm("_Z23Tz__CmComm__SetDrawTimei");
void func_00258eb8_i(s32 a)
{
  u16 buf[16];
  u32 h, m, s, f;
  s32 i, j, n;
  u16* p = buf;
  for (i = 8; i >= 0; i--) *p++ = cm_comm_num_blank_seq;
  func_0014cbe0(&h, &m, &s, &f);
  n = 0;
  for (i = 0; i < 2; i++) {
    u32 v, lead; s32 nd;
    if (i == 0) { v = m; nd = 2; lead = *(volatile u32*)&h; } else { v = h; lead = 0; nd = 3; }
    if (i != 0) buf[n++] = cm_comm_time_separator_seq;
    for (j = 0; j < nd; j++) {
      u32 r = v % 10;
      v = v / 10;
      if (i != 0 && j != 0 && r == 0 && v == 0 && lead == 0) break;
      buf[n++] = r + cm_comm_time_digit_seq;
    }
    if (j < nd) break;
  }
  Tz__MultiSeq__setMultiNum(a, buf, 9, -1);
}
}  // namespace n00258eb8

// 00259020 (was src/anon/auto80_199_queue.cpp)
namespace n00259020 {
/*TARGET 00259020*/
void func_00259020(
    u32 a0,
    u32 a1,
    u32 a2,
    u32 a3,
    u32 a4,
    u32 a5,
    u32 a6,
    u32 a7
) asm("_Z13func_00259020jjjjjjjj");
void func_00259020(
    u32 a0,
    u32 a1,
    u32 a2,
    u32 a3,
    u32 a4,
    u32 a5,
    u32 a6,
    u32 a7
) {
    u32 multiSeq = a0;
    u32 parent = a1;

    multiseq_create_list(multiSeq, a2, a3, a4, a5, a6, a7);

    func_001395e8(multiSeq);
    func_00139610(multiSeq);
    Tz__MultiSeq__setParamXYToOffset(multiSeq, parent);
    Tz__MultiSeq__setParent(multiSeq, parent);
    func_00139660(multiSeq);
    func_00139688(multiSeq);
    dk__Obj2D__DoubleSuicideOn(multiSeq);
    func_0028ebf0(multiSeq, 3);
}
}  // namespace n00259020

// 002590b0 (was src/anon/auto80_199_queue.cpp)
namespace n002590b0 {
// Save menu: creates a message layout with the current message and sets its draw flags.
/*TARGET 002590b0*/
void func_002590b0(u32 a0) asm("_Z13func_002590b0j");
void func_002590b0(u32 a0) {
    u32 layMsg = a0;

    Tz__LayMsg__create(layMsg);
    u32 v0 = func_0019f880(-1, -1);
    func_0023f618(layMsg, v0);
    func_001395f8(layMsg);
    laybase_set_field48(layMsg, 1);
    laybase_set_field28(layMsg, 1);
}
}  // namespace n002590b0

// 00259108 (was src/anon/batch_w1606.cpp)
namespace n00259108 {
void Tz__Select__SetItem(s32, s32, s32, s32, s32, s32, u16*, u16*) asm("Tz__Select__SetItem");
u8* func_002891b8(s32, s32) asm("func_002891b8");
s32 func_0023aa78(u8*) asm("func_0023aa78");
s32 func_0023aa98(u8*) asm("func_0023aa98");
void Tz__Select__SetExOffset(s32, s32, s32, s32) asm("Tz__Select__SetExOffset");
void func_00139620(u8*) asm("func_00139620");
void func_0028af28(s32, s32) asm("func_0028af28");
void Tz__Select__SetCurrent(s32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void Tz__Select__SetSelectMax(s32, s32) asm("Tz__Select__SetSelectMax");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern u16 D_0035f098[2][4] asm("D_0035f098");
extern u16 cm_comm_confirm_msg_ids[] asm("cm_comm_confirm_msg_ids");
// Creates a yes/no style confirm selector: sets its items from `src`, alignment and
// offsets, the current entry and the entry count.
/*TARGET 00259108*/
void Tz__CmComm__CreateConfirmSelector(s32 o, s32 id, s32 a2, s32 a3, s32 a4, s32 two, u16* src) asm("Tz__CmComm__CreateConfirmSelector");
void Tz__CmComm__CreateConfirmSelector(s32 o, s32 id, s32 a2, s32 a3, s32 a4, s32 two, u16* src) {
    u32 vals[2];
    s32 sid = id;
    s32 b2 = a2;
    s32 b3 = a3;
    s32 save = tz_menu_priority;
    tz_menu_priority = id < 0 ? save : id;
    s32 kind = 64;
    s32 n;
    s32 i;
    if (two == 0) {
        n = 1;
        vals[0] = cm_comm_confirm_msg_ids[0];
        kind = 67;
    } else {
        n = 2;
        vals[0] = cm_comm_confirm_msg_ids[2];
        vals[1] = cm_comm_confirm_msg_ids[1];
    }
    for (i = 0; i < 2; i++) {
        s32 k;
        for (k = 0; k < 3; k++) D_0035f098[i][k] = src[k];
        D_0035f098[i][3] = 0xffff;
        if (i + 1 >= 2) D_0035f098[i][2] = src[3];
    }
    for (i = 0; i < n; i++) {
        Tz__Select__SetItem(o, i, b2, b3, a4, vals[i] | 0x8000, D_0035f098[0], D_0035f098[1]);
        s32 x = func_0023aa78(func_002891b8(o, i) + 24);
        s32 y = func_0023aa98(func_002891b8(o, i) + 24);
        Tz__Select__SetExOffset(o, i, x, 0);
        func_00139620(func_002891b8(o, i));
        ((DkSpriteMessage*)func_002891b8(o, i))->align_type = 2;
        DkSpriteMessage* p = (DkSpriteMessage*)func_002891b8(o, i);
        p->text_off_x = y;
        p->text_off_y = 0;
    }
    func_0028af28(o, kind);
    Tz__Select__SetCurrent(o, 0, 1, 0, 2);
    Tz__Select__SetSelectMax(o, -1);
    if (sid >= 0) tz_menu_priority = save;
}
}  // namespace n00259108

// 00259350 (was src/anon/batch_w47.cpp)
namespace n00259350 {
s32 entry16_get_flag_bit(u32) asm("entry16_get_flag_bit");
// entry16_get_flag_bit
s32 entry16_get_bit1(u32) asm("entry16_get_bit1");
// entry16_get_bit1
s32 func_00253918(void) asm("func_00253918");
s32 Tz__CMData__BackRead(u32, s32) asm("Tz__CMData__BackRead");
// Returns 1 when the save slot's flag bit or bit 1 is set; otherwise 0 while func_00253918 reports
// busy, else 1 when the back read returns 0.
/*TARGET 00259350*/
s32 Tz__CmComm__DataLoad(u32 a) asm("Tz__CmComm__DataLoad");
s32 Tz__CmComm__DataLoad(u32 a) {
    if (entry16_get_flag_bit(a)) return 1;
    if (entry16_get_bit1(a)) return 1;
    if (func_00253918()) return 0;
    return Tz__CMData__BackRead(a, 0) == 0;
}
}  // namespace n00259350

// 002593b8 (was src/anon/batch_w1592.cpp)
namespace n002593b8 {
s32 entry16_get_flag_bit(void*) asm("entry16_get_flag_bit");
s32 entry16_get_bit1(void*) asm("entry16_get_bit1");
s32 func_00253918(void) asm("func_00253918");
s32 Tz__CMData__BackRead(void*, s32) asm("Tz__CMData__BackRead");
void func_00102448(void*, s32) asm("func_00102448");
// Waits (yielding the task) until a menu data file has finished loading; returns 1 when
// it is ready.
/*TARGET 002593b8*/
s32 Tz__CmComm__DataLoadWait(void* a, void* t) asm("Tz__CmComm__DataLoadWait");
s32 Tz__CmComm__DataLoadWait(void* a, void* t) {
    if (entry16_get_flag_bit(a)) return 1;
    if (!entry16_get_bit1(a)) {
    top:
        if (!func_00253918() && !Tz__CMData__BackRead(a, 0)) goto out;
        func_00102448(t, 0); goto top;
    }
out:
    if (!entry16_get_flag_bit(a)) { func_00102448(t, 0); goto out; }
    return 1;
}
}  // namespace n002593b8

// 00259460 (was src/anon/batch_w1756.cpp)
namespace n00259460 {
struct E6_w1756 { s16 id; s16 a; s16 b; };
extern E6_w1756 cm_comm_item_icon_table[] asm("cm_comm_item_icon_table");
// Returns the icon number for item kind `id` (second icon when `f` is set), default 11.
/*TARGET 00259460*/
s32 Tz__CmComm__GetItemIcon(s32 id, u8 f) asm("Tz__CmComm__GetItemIcon");
s32 Tz__CmComm__GetItemIcon(s32 id, u8 f)
{
    s32 r = 11;
    s32 i;
    for (i = 0; cm_comm_item_icon_table[i].id >= 0; i++) {
        if (cm_comm_item_icon_table[i].id == id) {
            if (f) r = cm_comm_item_icon_table[i].b; else r = cm_comm_item_icon_table[i].a;
            break;
        }
    }
    return r;
}
}  // namespace n00259460

// 002594b8 (was src/anon/batch_w31.cpp)
namespace n002594b8 {
// 0022c4b8: moved to src/sasa/event_layout.cpp (linked unit)

struct KV { s16 k; u16 v; };
extern KV cm_comm_item_icon_msg_table[] asm("cm_comm_item_icon_msg_table");
/*TARGET 002594b8*/
// Map key to value through a table terminated by a negative key; -1 if absent.
int Tz__CmComm__GetItemIconMsgId(int k) asm("Tz__CmComm__GetItemIconMsgId");
// Map key to value through a table terminated by a negative key; -1 if absent.
int Tz__CmComm__GetItemIconMsgId(int k) {
    int r = -1;
    for (s32 i = 0; cm_comm_item_icon_msg_table[i].k >= 0; i++) {
        if (cm_comm_item_icon_msg_table[i].k == k) {
            r = cm_comm_item_icon_msg_table[i].v;
            break;
        }
    }
    return r;
}
}  // namespace n002594b8

// 00259510 (was src/anon/batch_w41.cpp)
namespace n00259510 {
struct W41KV { s16 key, val; };
extern W41KV cm_comm_pad_icon_table[] asm("cm_comm_pad_icon_table");
// Returns the pad icon number for a key, or 11 when not found.
/*TARGET 00259510*/
s32 Tz__CmComm__GetPadIcon(s32 k) asm("Tz__CmComm__GetPadIcon");
s32 Tz__CmComm__GetPadIcon(s32 k) {
    s32 r = 11;
    for (s32 i = 0; cm_comm_pad_icon_table[i].key != -1; i++) {
        if (cm_comm_pad_icon_table[i].key == k) { r = cm_comm_pad_icon_table[i].val; break; }
    }
    return r;
}
}  // namespace n00259510

// 00259570 (was src/anon/batch_w55.cpp)
namespace n00259570 {
u32 Tz__CmComm__GetItemIcon(u32, u8) asm("Tz__CmComm__GetItemIcon");
void func_002595b8(u32, u32, u8) asm("func_002595b8");
/*TARGET 00259570*/
void cmcomm_item_font_icon(u32 a, u32 b, u8 c, u8 d) asm("cmcomm_item_font_icon");
void cmcomm_item_font_icon(u32 a, u32 b, u8 c, u8 d) {
    func_002595b8(Tz__CmComm__GetItemIcon(a, c), b, d);
}
}  // namespace n00259570

// 002595b8 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n002595b8 {
// Writes an icon control code (9) with icon `a0` into a message buffer, optionally
// ending the string; returns the buffer.
/*TARGET 002595b8*/
u32 func_002595b8(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002595b8jjjj");
u32 func_002595b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)((s32)0u + (9));
    *(u8*)((u32)r5 + (s32)(1)) = (u8)r4;
    *(u8*)((u32)r5 + (s32)(0)) = (u8)r15;
    r6 = (u32)(r6 & 0x00ffu);
    r2 = r5;
    if (r6 != 0u) {
        *(u8*)((u32)r5 + (s32)(2)) = (u8)0u;
    }
    return r2;
}
}  // namespace n002595b8

// 002595e0 (was src/tz/ui_accessors.cpp)
namespace Tz { // method 002595e0
/*TARGET 002595e0*/
s64 CmComm::GetIconMsgSize() { return 2; }
}  // Tz

// 002595e8 (was src/anon/tiny_jal_wrappers_flex.cpp)
namespace n002595e8 {
u32 func_00192c90(u32, u32, u32, u32) asm("_Z13func_00192c90jjjj");
/*TARGET 002595e8*/
u32 func_002595e8(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002595e8jjjj");
u32 func_002595e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r16 = 0u;
    r16 = r4;
    r4 = r5;
    r5 = r16;
    r2 = func_00192c90(r4, r5, r6, r7);
    r2 = r16;
    return r2;
}
}  // namespace n002595e8

// 00259618 (was src/anon/auto80_199_queue.cpp)
namespace n00259618 {
// Builds the name message of item `itemId` into `resultArg`, with its icon when `a2` is
// set. Returns the buffer.
/*TARGET 00259618*/
u32 func_00259618(u32 a0, u32 resultArg, u32 a2) asm("_Z13func_00259618jjj");
u32 func_00259618(u32 a0, u32 resultArg, u32 a2) {
    u32 s0 = a2 & 0xff;
    u32 itemId = a0;
    u32 result = resultArg;

    u8* p = YS__ITEM_TABLE__Get(itemId);  // table24_find_by_id

    s32 a2v = -1;
    if (s0 != 0) {
        a2v = (s32)Tz__CmComm__GetItemIcon((u32)p[2], s0);
    }

    YS__ITEM__MakeMessage(result, itemId, a2v);
    return result;
}
}  // namespace n00259618

// 00259680 (was gap)
namespace n00259680 {
extern u8 D_0035f070 asm("D_0035f070");
extern u8 D_0035f0b0 asm("D_0035f0b0");
extern u8 D_0035f0b1 asm("D_0035f0b1");
extern u8 D_0035f0b2 asm("D_0035f0b2");
extern u32 mcard_mcsys asm("mcard_mcsys");
extern u32 cm_sl_list_sel asm("cm_sl_list_sel");
extern u8 D_00372f20[] asm("D_00372f20");
extern u8 D_00372eb8[] asm("D_00372eb8");
void Tz__CmSLBase__InitLayUnit(s32, s32) asm("Tz__CmSLBase__InitLayUnit");
void Tz__CmSLBase__InitDummySeq(s32) asm("Tz__CmSLBase__InitDummySeq");
void Tz__CmSLBase__InitSeqNumTbl(void*) asm("Tz__CmSLBase__InitSeqNumTbl");
void Tz__CmComm__InitConfirmMess(void*) asm("Tz__CmComm__InitConfirmMess");
void Tz__CmSLBase__Init() asm("Tz__CmSLBase__Init");
void Tz__McSys__SetGameClear(u32, s32) asm("Tz__McSys__SetGameClear");
u8* func_00103eb0() asm("func_00103eb0");
void TASK_MANAGER__create_thread(u32, u32, u32, u32, u32) asm("TASK_MANAGER__create_thread");
void zero_global_byte_b() asm("zero_global_byte_b");
void func_002b47a0() asm("func_002b47a0");
s32 YS__CACHE_BUFF__IsFlushing() asm("YS__CACHE_BUFF__IsFlushing");
void func_00170888(u32) asm("func_00170888");
void Tz__CMData__FreeDataIdx(s32) asm("Tz__CMData__FreeDataIdx");
void Tz__CmComm__DataLoad(s32) asm("Tz__CmComm__DataLoad");
void Tz__CmComm__DataLoadWait(s32, u32) asm("Tz__CmComm__DataLoadWait");
void func_002b63a8() asm("_ZN2Tz8CmSLBase11SetLeadDataEv");
void softreset_task_request_stop() asm("softreset_task_request_stop");
void func_00102448(u32, s32) asm("func_00102448");
void Tz__CmSave__Setup() asm("Tz__CmSave__Setup");
void func_00242618(s32, s32) asm("func_00242618");
void YI__IMAGE_CACHE__Clear() asm("YI__IMAGE_CACHE__Clear");
void YI__MCARD__Control() asm("YI__MCARD__Control");
s32 Tz__CmSave__Control() asm("Tz__CmSave__Control");
void Tz__CmSave__Draw() asm("Tz__CmSave__Draw");
void menu_data_block1_ensure_loaded(u32) asm("menu_data_block1_ensure_loaded");
void YI__MCARD__Sync(s32) asm("YI__MCARD__Sync");
s32 func_00233e60() asm("func_00233e60");
void Tz__CmLoad__Setup() asm("Tz__CmLoad__Setup");
s32 Tz__CmLoad__Control() asm("Tz__CmLoad__Control");
void Tz__CmLoad__Draw() asm("Tz__CmLoad__Draw");
s64 func_00287bc0_l() asm("func_00287bc0");
s32 func_0028b040(u32) asm("func_0028b040");
E32* func_00241f10() asm("func_00241f10");
void func_002598b8(u32) asm("func_002598b8");
void func_0025d7f8(u32) asm("func_0025d7f8");

u32 func_00259680(u32 a) asm("func_00259680");
u32 func_00259680(u32 a) { return a < 18; }

}  // namespace n00259680

// 00259690 (was src/anon/auto80_199_queue.cpp)
namespace n00259690 {
// Load screen init: sets the list layout, dummy sequence, sequence table and confirm
// messages, then starts the menu thread.
/*TARGET 00259690*/
u32 Tz__CmLoad__Init(void) asm("_Z16Tz__CmLoad__Initv");
u32 Tz__CmLoad__Init(void) {
    Tz__CmSLBase__InitLayUnit(0, 0);  // store_globals_two_b
    Tz__CmSLBase__InitDummySeq(19);  // store_global_word_b
    Tz__CmSLBase__InitSeqNumTbl((void*)&D_00372f20);  // store_global_word
    Tz__CmComm__InitConfirmMess((void*)&D_00372eb8);
    Tz__CmSLBase__Init();

    D_0035f0b0 = 1;
    D_0035f0b2 = 0;
    D_0035f0b1 = 0;

    u32 v0 = func_00103eb0();
    u32 a0 = ((Ta80Sys*)v0)->task_mgr;
    return TASK_MANAGER__create_thread(a0, 0, 2000, (u32)&D_002598b8, 4096);
}
}  // namespace n00259690

// 00259710 (was src/anon/tiny_jal_tail_wrappers.cpp)
namespace n00259710 {
u32 zero_global_byte_b() asm("_Z18zero_global_byte_bv");
u32 func_002b47a0() asm("_Z13func_002b47a0v");
/*TARGET 00259710*/
u32 Tz__CmLoad__Exit(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z16Tz__CmLoad__Exitjjjj");
u32 Tz__CmLoad__Exit(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = zero_global_byte_b();  // zero_global_byte_b
    return func_002b47a0();
}
}  // namespace n00259710

// 00259730 (was gap)
namespace n00259730 {
extern u8 D_0035f070 asm("D_0035f070");
extern u8 D_0035f0b0 asm("D_0035f0b0");
extern u8 D_0035f0b1 asm("D_0035f0b1");
extern u8 D_0035f0b2 asm("D_0035f0b2");
extern u32 mcard_mcsys asm("mcard_mcsys");
extern u32 cm_sl_list_sel asm("cm_sl_list_sel");
extern u8 D_00372f20[] asm("D_00372f20");
extern u8 D_00372eb8[] asm("D_00372eb8");
void Tz__CmSLBase__InitLayUnit(s32, s32) asm("Tz__CmSLBase__InitLayUnit");
void Tz__CmSLBase__InitDummySeq(s32) asm("Tz__CmSLBase__InitDummySeq");
void Tz__CmSLBase__InitSeqNumTbl(void*) asm("Tz__CmSLBase__InitSeqNumTbl");
void Tz__CmComm__InitConfirmMess(void*) asm("Tz__CmComm__InitConfirmMess");
void Tz__CmSLBase__Init() asm("Tz__CmSLBase__Init");
void Tz__McSys__SetGameClear(u32, s32) asm("Tz__McSys__SetGameClear");
u8* func_00103eb0() asm("func_00103eb0");
void TASK_MANAGER__create_thread(u32, u32, u32, u32, u32) asm("TASK_MANAGER__create_thread");
void zero_global_byte_b() asm("zero_global_byte_b");
void func_002b47a0() asm("func_002b47a0");
s32 YS__CACHE_BUFF__IsFlushing() asm("YS__CACHE_BUFF__IsFlushing");
void func_00170888(u32) asm("func_00170888");
void Tz__CMData__FreeDataIdx(s32) asm("Tz__CMData__FreeDataIdx");
void Tz__CmComm__DataLoad(s32) asm("Tz__CmComm__DataLoad");
void Tz__CmComm__DataLoadWait(s32, u32) asm("Tz__CmComm__DataLoadWait");
void func_002b63a8() asm("_ZN2Tz8CmSLBase11SetLeadDataEv");
void softreset_task_request_stop() asm("softreset_task_request_stop");
void func_00102448(u32, s32) asm("func_00102448");
void Tz__CmSave__Setup() asm("Tz__CmSave__Setup");
void func_00242618(s32, s32) asm("func_00242618");
void YI__IMAGE_CACHE__Clear() asm("YI__IMAGE_CACHE__Clear");
void YI__MCARD__Control() asm("YI__MCARD__Control");
s32 Tz__CmSave__Control() asm("Tz__CmSave__Control");
void Tz__CmSave__Draw() asm("Tz__CmSave__Draw");
void menu_data_block1_ensure_loaded(u32) asm("menu_data_block1_ensure_loaded");
void YI__MCARD__Sync(s32) asm("YI__MCARD__Sync");
s32 func_00233e60() asm("func_00233e60");
void Tz__CmLoad__Setup() asm("Tz__CmLoad__Setup");
s32 Tz__CmLoad__Control() asm("Tz__CmLoad__Control");
void Tz__CmLoad__Draw() asm("Tz__CmLoad__Draw");
s64 func_00287bc0_l() asm("func_00287bc0");
s32 func_0028b040(u32) asm("func_0028b040");
E32* func_00241f10() asm("func_00241f10");
void func_002598b8(u32) asm("func_002598b8");
void func_0025d7f8(u32) asm("func_0025d7f8");

// Save screen setup: sets the layout units, sequences and confirm messages, then starts
// the base list screen.
void func_00259730() asm("func_00259730");
void func_00259730() {
    Tz__CmSLBase__InitLayUnit(0, 0);
    Tz__CmSLBase__InitDummySeq(19);
    Tz__CmSLBase__InitSeqNumTbl(D_00372f20);
    Tz__CmComm__InitConfirmMess(D_00372eb8);
    Tz__CmSLBase__Init();
    D_0035f0b0 = 1;
    D_0035f0b2 = 1;
    Tz__McSys__SetGameClear(mcard_mcsys, 1);
    TASK_MANAGER__create_thread(((Ta80Sys*)func_00103eb0())->task_mgr, 0, 2000, (u32)func_002598b8, 4096);
}

}  // namespace n00259730

// 002597c0 (was gap)
namespace n002597c0 {
extern u8 D_0035f070 asm("D_0035f070");
extern u8 D_0035f0b0 asm("D_0035f0b0");
extern u8 D_0035f0b1 asm("D_0035f0b1");
extern u8 D_0035f0b2 asm("D_0035f0b2");
extern u32 mcard_mcsys asm("mcard_mcsys");
extern u32 cm_sl_list_sel asm("cm_sl_list_sel");
extern u8 D_00372f20[] asm("D_00372f20");
extern u8 D_00372eb8[] asm("D_00372eb8");
void Tz__CmSLBase__InitLayUnit(s32, s32) asm("Tz__CmSLBase__InitLayUnit");
void Tz__CmSLBase__InitDummySeq(s32) asm("Tz__CmSLBase__InitDummySeq");
void Tz__CmSLBase__InitSeqNumTbl(void*) asm("Tz__CmSLBase__InitSeqNumTbl");
void Tz__CmComm__InitConfirmMess(void*) asm("Tz__CmComm__InitConfirmMess");
void Tz__CmSLBase__Init() asm("Tz__CmSLBase__Init");
void Tz__McSys__SetGameClear(u32, s32) asm("Tz__McSys__SetGameClear");
u8* func_00103eb0() asm("func_00103eb0");
void TASK_MANAGER__create_thread(u32, u32, u32, u32, u32) asm("TASK_MANAGER__create_thread");
void zero_global_byte_b() asm("zero_global_byte_b");
void func_002b47a0() asm("func_002b47a0");
s32 YS__CACHE_BUFF__IsFlushing() asm("YS__CACHE_BUFF__IsFlushing");
void func_00170888(u32) asm("func_00170888");
void Tz__CMData__FreeDataIdx(s32) asm("Tz__CMData__FreeDataIdx");
void Tz__CmComm__DataLoad(s32) asm("Tz__CmComm__DataLoad");
void Tz__CmComm__DataLoadWait(s32, u32) asm("Tz__CmComm__DataLoadWait");
void func_002b63a8() asm("_ZN2Tz8CmSLBase11SetLeadDataEv");
void softreset_task_request_stop() asm("softreset_task_request_stop");
void func_00102448(u32, s32) asm("func_00102448");
void Tz__CmSave__Setup() asm("Tz__CmSave__Setup");
void func_00242618(s32, s32) asm("func_00242618");
void YI__IMAGE_CACHE__Clear() asm("YI__IMAGE_CACHE__Clear");
void YI__MCARD__Control() asm("YI__MCARD__Control");
s32 Tz__CmSave__Control() asm("Tz__CmSave__Control");
void Tz__CmSave__Draw() asm("Tz__CmSave__Draw");
void menu_data_block1_ensure_loaded(u32) asm("menu_data_block1_ensure_loaded");
void YI__MCARD__Sync(s32) asm("YI__MCARD__Sync");
s32 func_00233e60() asm("func_00233e60");
void Tz__CmLoad__Setup() asm("Tz__CmLoad__Setup");
s32 Tz__CmLoad__Control() asm("Tz__CmLoad__Control");
void Tz__CmLoad__Draw() asm("Tz__CmLoad__Draw");
s64 func_00287bc0_l() asm("func_00287bc0");
s32 func_0028b040(u32) asm("func_0028b040");
E32* func_00241f10() asm("func_00241f10");
void func_002598b8(u32) asm("func_002598b8");
void func_0025d7f8(u32) asm("func_0025d7f8");

// Leaves the save screen: clears its flags and frees the save/load base.
void func_002597c0() asm("func_002597c0");
void func_002597c0() {
    zero_global_byte_b();
    func_002b47a0();
    D_0035f0b2 = 0;
}

}  // namespace n002597c0

// 002597f0 (was src/anon/auto80_199_queue.cpp)
namespace n002597f0 {
// Leaves (closes) all parts of the Save/Load menu: selector, warning window, munny
// display and other parts. Returns a status.
/*TARGET 002597f0*/
u32 func_002597f0(void) asm("_Z13func_002597f0v");
u32 func_002597f0(void) {
    if (dk_obj2d_is_registered(cm_sl_layout) != 0) {
        Obj002597f0* obj = (Obj002597f0*)cm_sl_layout;
        obj->vtbl->fn20(obj);
    }

    if (func_0028acc8(cm_sl_list_sel) != 0) {
        func_0028abe0(cm_sl_list_sel);
    }

    if (func_0028acc8(cm_sl_confirm_sel) != 0) {
        func_0028abe0(cm_sl_confirm_sel);
    }

    global_obj_teardown();
    Tz__CmSLBase__LeaveWarningWin();
    func_0028f7e8(-1);
    func_0028d620(cm_sl_light_cur);
    func_00263d28();
    munnydraw_leave_parts(D_0035f66c);
    timedraw_leave_parts(cm_sl_time_draw);
    func_0028ce38();
    return Tz__CmSLBase__DeleteSelectorItem();
}
}  // namespace n002597f0

// 002598b8 (was gap)
namespace n002598b8 {
extern u8 D_0035f070 asm("D_0035f070");
extern u8 D_0035f0b0 asm("D_0035f0b0");
extern u8 D_0035f0b1 asm("D_0035f0b1");
extern u8 D_0035f0b2 asm("D_0035f0b2");
extern u32 mcard_mcsys asm("mcard_mcsys");
extern u32 cm_sl_list_sel asm("cm_sl_list_sel");
extern u8 D_00372f20[] asm("D_00372f20");
extern u8 D_00372eb8[] asm("D_00372eb8");
void Tz__CmSLBase__InitLayUnit(s32, s32) asm("Tz__CmSLBase__InitLayUnit");
void Tz__CmSLBase__InitDummySeq(s32) asm("Tz__CmSLBase__InitDummySeq");
void Tz__CmSLBase__InitSeqNumTbl(void*) asm("Tz__CmSLBase__InitSeqNumTbl");
void Tz__CmComm__InitConfirmMess(void*) asm("Tz__CmComm__InitConfirmMess");
void Tz__CmSLBase__Init() asm("Tz__CmSLBase__Init");
void Tz__McSys__SetGameClear(u32, s32) asm("Tz__McSys__SetGameClear");
u8* func_00103eb0() asm("func_00103eb0");
void TASK_MANAGER__create_thread(u32, u32, u32, u32, u32) asm("TASK_MANAGER__create_thread");
void zero_global_byte_b() asm("zero_global_byte_b");
void func_002b47a0() asm("func_002b47a0");
s32 YS__CACHE_BUFF__IsFlushing() asm("YS__CACHE_BUFF__IsFlushing");
void func_00170888(u32) asm("func_00170888");
void Tz__CMData__FreeDataIdx(s32) asm("Tz__CMData__FreeDataIdx");
void Tz__CmComm__DataLoad(s32) asm("Tz__CmComm__DataLoad");
void Tz__CmComm__DataLoadWait(s32, u32) asm("Tz__CmComm__DataLoadWait");
void func_002b63a8() asm("_ZN2Tz8CmSLBase11SetLeadDataEv");
void softreset_task_request_stop() asm("softreset_task_request_stop");
void func_00102448(u32, s32) asm("func_00102448");
void Tz__CmSave__Setup() asm("Tz__CmSave__Setup");
void func_00242618(s32, s32) asm("func_00242618");
void YI__IMAGE_CACHE__Clear() asm("YI__IMAGE_CACHE__Clear");
void YI__MCARD__Control() asm("YI__MCARD__Control");
s32 Tz__CmSave__Control() asm("Tz__CmSave__Control");
void Tz__CmSave__Draw() asm("Tz__CmSave__Draw");
void menu_data_block1_ensure_loaded(u32) asm("menu_data_block1_ensure_loaded");
void YI__MCARD__Sync(s32) asm("YI__MCARD__Sync");
s32 func_00233e60() asm("func_00233e60");
void Tz__CmLoad__Setup() asm("Tz__CmLoad__Setup");
s32 Tz__CmLoad__Control() asm("Tz__CmLoad__Control");
void Tz__CmLoad__Draw() asm("Tz__CmLoad__Draw");
s64 func_00287bc0_l() asm("func_00287bc0");
s32 func_0028b040(u32) asm("func_0028b040");
E32* func_00241f10() asm("func_00241f10");
void func_002598b8(u32) asm("func_002598b8");
void func_0025d7f8(u32) asm("func_0025d7f8");

// Runs the save menu as a blocking loop with key `key`: flushes the cache, loads the
// menu data, stops soft reset, waits for the pending task, sets up the save screen and
// loops control, memory card and draw until it ends.
void func_002598b8(u32 key) {
    if (YS__CACHE_BUFF__IsFlushing()) func_00170888(key);
    Tz__CMData__FreeDataIdx(1);
    Tz__CmComm__DataLoad(1);
    Tz__CmComm__DataLoadWait(1, key);
    func_002b63a8();
    softreset_task_request_stop();
    func_00102448(key, 1);
    for (;;) {
        if (!D_0035f0b1) break;
        func_00102448(key, 0);
    }
    Tz__CmSave__Setup();
    func_00242618(11, 1);
    for (;;) {
        YI__IMAGE_CACHE__Clear();
        YI__MCARD__Control();
        if (Tz__CmSave__Control()) break;
        Tz__CmSave__Draw();
        func_00102448(key, 0);
    }
}

}  // namespace n002598b8

// 00259998 (was src/anon/batch_w1609.cpp)
namespace n00259998 {
struct AllocVt259 { void* (*alloc)(void* self, u32 size, void* ra); };
struct AllocObj259 { AllocVt259* vt; };
struct Holder259 { u8 pad[20]; AllocObj259* al; };
extern Holder259* dk_obj2d_heap asm("dk_obj2d_heap");
extern AllocObj259* menu_allocator asm("menu_allocator");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern u8 D_0035ebb8[] asm("D_0035ebb8");
extern u8* cm_sl_layout asm("cm_sl_layout");
extern u8* D_0035f668 asm("D_0035f668");
extern void* D_0035f66c asm("D_0035f66c");
extern void* cm_sl_time_draw asm("cm_sl_time_draw");
extern s32 D_0035f674 asm("D_0035f674");
extern u8 D_0035f0b2 asm("D_0035f0b2");
extern u8 D_00372e70[] asm("D_00372e70");
extern u8 D_00372e78[] asm("D_00372e78");
extern u8 D_00372e80[] asm("D_00372e80");
extern u8 D_00372e88[] asm("D_00372e88");
extern u8 D_00372ec0[] asm("D_00372ec0");
extern u8 D_00372ec8[] asm("D_00372ec8");
u8* menu_alloc_caller(u32 size) asm("menu_alloc_caller");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(u8* p) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
void YI__LAYOUT__LAYOUT(u8* p) asm("YI__LAYOUT__LAYOUT");
s32 func_0023f948(s32, s32) asm("func_0023f948");
void Tz__MenuUtil__CreateLay(u8* a, u32 b, u32 c, u32 d, u32 e, u32 f, s32 g, u32 h, u32 i) asm("Tz__MenuUtil__CreateLay");
void Tz__Layout__SetImageCache(u8* p) asm("Tz__Layout__SetImageCache");
void Tz__SelHist__Init(u32 a, u32 b, u8* c, u8* d, u8* e) asm("Tz__SelHist__Init");
void Tz__CMenuHelp__Init(u32 a, u32 b, u8* c, u8* d, u8* e) asm("Tz__CMenuHelp__Init");
void func_002590b0(u8* a, u32 b, u8* c, u8* d, u8* e, s32 f, u32 g, u32 h) asm("func_002590b0");
void func_0023f618(u8*, s32) asm("func_0023f618");
s32 YS__MESSAGE__Get(u32) asm("YS__MESSAGE__Get");
u8* GetLayout259(u8* p) asm("func_0023f1b0");
u32 func_0023c4b8(u8* p, u32 a) asm("func_0023c4b8");
u32 func_00236ca8(u32 p, u32 a) asm("func_00236ca8");
void Tz__MunnyDraw__MunnyDraw(void* p, u32 a, u32 b, u8* c) asm("Tz__MunnyDraw__MunnyDraw");
void Tz__MunnyDraw__Create(void* p, u32 a, u32 b, u32 c, u32 d) asm("Tz__MunnyDraw__Create");
void Tz__TimeDraw__TimeDraw(void* p, u32 a, u32 b, u32 c, u8* d) asm("Tz__TimeDraw__TimeDraw");
void Tz__TimeDraw__Create(void* p, u32 a, u32 b, u32 c, u32 d) asm("Tz__TimeDraw__Create");
void Tz__MenuCommon__GetLastAccessSlot(s32*) asm("Tz__MenuCommon__GetLastAccessSlot");
void func_00240b90(s32) asm("func_00240b90");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_00287bc0(void) asm("func_00287bc0");
void cmsave_setup_confirm(void) asm("cmsave_setup_confirm");
void Tz__CmSLBase__SetupSlot(void) asm("Tz__CmSLBase__SetupSlot");
static inline void* Alloc259(u32 size) { return menu_allocator->vt->alloc(menu_allocator, size, __builtin_return_address(0)); }
enum E259 { E0, E1, E2 };
// Sets up the Save menu: allocates its layouts and the frozen screen image, creates the
// image cache, select history and help window.
/*TARGET 00259998*/
void Tz__CmSave__Setup(void) asm("Tz__CmSave__Setup");
void Tz__CmSave__Setup(void)
{
    s32 h;
    u8* o = menu_alloc_caller(160);
    ((TzLayout*)o)->flags = 0;
    *(u8**)o = tz_layout_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(o + 24);
    YI__LAYOUT__LAYOUT(o + 48);
    cm_sl_layout = o;
    Tz__MenuUtil__CreateLay(cm_sl_layout, 30039, 0, 0, 0, 1, func_0023f948(D_0035f674, 0), 0, 0);
    Tz__Layout__SetImageCache(cm_sl_layout);
    Tz__SelHist__Init(0, 0, cm_sl_layout, D_00372e80, D_00372ec0);
    Tz__CMenuHelp__Init(0, 0, cm_sl_layout, D_00372e70, D_00372ec8);
    AllocObj259* al = dk_obj2d_heap->al;
    u8* m = (u8*)al->vt->alloc(al, 76, 0);
    ((TzObj2DHead*)m)->field_c = 0;
    *(u8**)m = D_0035ebb8;
    D_0035f668 = m;
    func_002590b0(m, 30040, cm_sl_layout, D_00372e70, D_00372e78, -1, 0, 0);
    if (D_0035f0b2) func_0023f618(D_0035f668, YS__MESSAGE__Get(0xce7b));
    u32 seq = func_0023c4b8(GetLayout259(cm_sl_layout), 0);
    u32 img = func_00236ca8(((YiLayout259*)GetLayout259(cm_sl_layout))->image_freeze, 0);
    void* p = Alloc259(20);
    Tz__MunnyDraw__MunnyDraw(p, 19, 28, D_00372e88);
    D_0035f66c = p;
    Tz__MunnyDraw__Create(p, 30045, seq, img, 0);
    void* q = Alloc259(20);
    Tz__TimeDraw__TimeDraw(q, 19, 48, 38, D_00372e88 + 6);
    cm_sl_time_draw = q;
    Tz__TimeDraw__Create(q, 30045, seq, img, 0);
    Tz__MenuCommon__GetLastAccessSlot(&h);
    func_00240b90(h);
    func_00287bd0(D_0035f0b2 != 0, 0);
    func_00287cc0(0);
    switch ((E259)func_00287bc0()) {
    case E0:
        Tz__CmSLBase__SetupSlot();
        break;
    case E1:
        cmsave_setup_confirm();
        break;
    }
}
}  // namespace n00259998

// 00259c60 (was src/anon/batch_w2402_g.cpp)
namespace n00259c60 {
extern s32 cm_sl_confirm_sel asm("cm_sl_confirm_sel");
extern s32 cm_sl_layout asm("cm_sl_layout");
extern s32 cm_sl_time_draw asm("cm_sl_time_draw");
void MENU__pauseExit(void) asm("MENU__pauseExit");
s32 dk_obj2d_is_registered(s32) asm("dk_obj2d_is_registered");
s32 func_00233e60(void) asm("func_00233e60");
void YI__MCARD__Sync(s32) asm("YI__MCARD__Sync");
s32 func_0023f0c0(s32) asm("func_0023f0c0");
void Tz__CmSave__CtrlTop(void) asm("Tz__CmSave__CtrlTop");
void Tz__CmSave__CtrlSlot(void) asm("Tz__CmSave__CtrlSlot");
void cmsave_ctrl_card_check(void) asm("cmsave_ctrl_card_check");
void Tz__CmSave__CtrlErrorConfirm(void) asm("Tz__CmSave__CtrlErrorConfirm");
void Tz__CmSave__CtrlYesNo(void) asm("Tz__CmSave__CtrlYesNo");
void Tz__CmSave__CtrlSlotCheck(void) asm("Tz__CmSave__CtrlSlotCheck");
void cmsave_ctrl_check_size(void) asm("cmsave_ctrl_check_size");
void Tz__CmSave__CtrlCheckSys(void) asm("Tz__CmSave__CtrlCheckSys");
void Tz__CmSave__CtrlLoadList(void) asm("Tz__CmSave__CtrlLoadList");
void Tz__CmSave__CtrlChkFreeSize(void) asm("Tz__CmSave__CtrlChkFreeSize");
void Tz__CmSave__CtrlList(void) asm("Tz__CmSave__CtrlList");
void Tz__CmSave__CtrlChkDataSize(void) asm("Tz__CmSave__CtrlChkDataSize");
void Tz__CmSave__CtrlDataSave(void) asm("Tz__CmSave__CtrlDataSave");
void Tz__CmSave__CtrlSysSave(void) asm("Tz__CmSave__CtrlSysSave");
void Tz__CmSave__CtrlWMapConfirm(void) asm("Tz__CmSave__CtrlWMapConfirm");
void cmsave_map_jump_when_faded(void) asm("cmsave_map_jump_when_faded");
void func_0025cd78(void) asm("func_0025cd78");
void cmsave_leave_windows(void) asm("cmsave_leave_windows");
u32 func_00287bc0(void) asm("func_00287bc0");
void Tz__MenuBase__SaveMode(void) asm("Tz__MenuBase__SaveMode");
s32 func_00287db0(void) asm("func_00287db0");
s32 func_0028acc8(s32) asm("func_0028acc8");
void func_00290420(s32) asm("func_00290420");
s32 timedraw_is_exist(s32) asm("timedraw_is_exist");
s32 func_002b55e0(void) asm("func_002b55e0");
void func_002b5af0(void) asm("func_002b5af0");
void Tz__CmSLBase__DeleteSelectorItem(void) asm("Tz__CmSLBase__DeleteSelectorItem");
// Main control step of the save screen: runs the current save state (slot list,
// overwrite confirm, writing to the card) and returns nonzero when the menu should
// close.
/*TARGET 00259c60*/
s32 Tz__CmSave__Control(void) asm("Tz__CmSave__Control");
s32 Tz__CmSave__Control(void) {
    Tz__MenuBase__SaveMode();
    Tz__CmSLBase__DeleteSelectorItem();
    if (func_00287db0()) {
        YI__MCARD__Sync(0);
        if (!func_00233e60()) return 0;
        if (dk_obj2d_is_registered(cm_sl_layout) || func_002b55e0() || func_0028acc8(cm_sl_confirm_sel)) return 0;
        func_002b5af0();
        cmsave_leave_windows();
        MENU__pauseExit();
        return 1;
    } else {
        if (timedraw_is_exist(cm_sl_time_draw)) func_00290420(cm_sl_time_draw);
        if (dk_obj2d_is_registered(cm_sl_layout) == 0 || func_0023f0c0(cm_sl_layout) == 1) {
            switch (func_00287bc0()) {
            case 0: Tz__CmSave__CtrlTop(); break;
            case 1: Tz__CmSave__CtrlSlot(); break;
            case 2: cmsave_ctrl_card_check(); break;
            case 3: Tz__CmSave__CtrlCheckSys(); break;
            case 4: Tz__CmSave__CtrlLoadList(); break;
            case 9: Tz__CmSave__CtrlSlotCheck(); break;
            case 11: cmsave_ctrl_check_size(); break;
            case 12: Tz__CmSave__CtrlList(); break;
            case 8: case 13: Tz__CmSave__CtrlYesNo(); break;
            case 14: Tz__CmSave__CtrlSysSave(); break;
            case 15: Tz__CmSave__CtrlDataSave(); break;
            case 19: Tz__CmSave__CtrlWMapConfirm(); break;
            case 20: Tz__CmSave__CtrlChkDataSize(); break;
            case 21: Tz__CmSave__CtrlChkFreeSize(); break;
            case 5: case 7: case 10: case 22: Tz__CmSave__CtrlErrorConfirm(); break;
            case 23: cmsave_map_jump_when_faded(); break;
            case 24: func_0025cd78(); break;
            }
        }
    }
    return 0;
}
}  // namespace n00259c60

// 00259e90 (was src/anon/batch_w259.cpp)
namespace n00259e90 {
struct E259 { u8 p0[8]; u8 f8[10]; u16 h18; u8 p1[16]; };
// 0x001cfbd8: definition moved into src/anon/unit_001cf0b0.cpp

extern E259 cm_sl_slot_items[] asm("cm_sl_slot_items");
extern void* cm_sl_list_sel asm("cm_sl_list_sel");
extern u32 cm_sl_layout asm("cm_sl_layout");
s32 Tz__CampMenu__GetWorldMapType(void) asm("Tz__CampMenu__GetWorldMapType");
// get_global_36ee90
void Tz__Select__SetItem(void*, s32, s32, s32, u32, u32, E259*, void*) asm("Tz__Select__SetItem");
void Tz__Select__SetExOffset(void*, s32, s32, s32) asm("Tz__Select__SetExOffset");
u32 func_002891b8(void*, s32) asm("func_002891b8");
void func_00139620(u32) asm("func_00139620");
void func_001395f8(u32) asm("func_001395f8");
void Tz__Select__SetCurrent(void*, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void func_0028af18(void*, s32) asm("func_0028af18");
// Save/load screen: sets up the slot list entries (one only on certain world map types).
/*TARGET 00259e90*/
void Tz__CmSLBase__SetupSlot(void) asm("Tz__CmSLBase__SetupSlot");
void Tz__CmSLBase__SetupSlot(void) {
    for (s32 i = 0; i < 2; i++) {
        if (i == 1 && Tz__CampMenu__GetWorldMapType() == 2) break;
        Tz__Select__SetItem(cm_sl_list_sel, i, 0, 0, cm_sl_layout, cm_sl_slot_items[i].h18, &cm_sl_slot_items[i], cm_sl_slot_items[i].f8);
        Tz__Select__SetExOffset(cm_sl_list_sel, i, 0, -1);
        func_00139620(func_002891b8(cm_sl_list_sel, i));
        func_001395f8(func_002891b8(cm_sl_list_sel, i));
    }
    Tz__Select__SetCurrent(cm_sl_list_sel, 0, 1, 0, 2);
    func_0028af18(cm_sl_list_sel, 115);
}
}  // namespace n00259e90

// 00259fb8 (was src/anon/batch_wcx2.cpp)
namespace n00259fb8 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
// --------------------
extern s32 D_0035f64c_259 asm("cm_sl_list_sel");
s32 func_00289380_x9644(s32) asm("select_update_input");
s32 func_00287cd0() asm("func_00287cd0");
s32 func_0028acc8_x9646(s32) asm("func_0028acc8");
s32 func_00289310_x9647(s32) asm("func_00289310");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void func_0028abe0_x9649(s32) asm("func_0028abe0");
void func_00287c30() asm("func_00287c30");
s32 func_00287bc0() asm("func_00287bc0");
void func_002b5af0() asm("func_002b5af0");
void func_0028f7e8(s32) asm("func_0028f7e8");
void cmsave_setup_confirm() asm("cmsave_setup_confirm");
s32 func_0028ae28_x9655(s32, s32) asm("func_0028ae28");
void func_0028ab20_x9656(s32) asm("func_0028ab20");
void func_00287cc0(s32) asm("func_00287cc0");
void cmsave_update_help_mess() asm("cmsave_update_help_mess");
void Tz__CmSave__SelCheck() asm("Tz__CmSave__SelCheck");
s32 func_00287df0_259(s32, s32, s32, void (*)(), s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void Tz__CMenuHelp__FadeOut() asm("Tz__CMenuHelp__FadeOut");
void func_00287da0() asm("func_00287da0");
void func_0028aa40(s32) asm("func_0028aa40");
void func_00287c00(s32) asm("func_00287c00");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_0025ca78() asm("func_0025ca78");
s32 func_00288040() asm("func_00288040");
void global_zero_4dwords() asm("global_zero_4dwords");
// Control loop of the Save menu top: picks the slot list or the confirm step, or leaves
// the menu.
/*TARGET 00259fb8*/
void Tz__CmSave__CtrlTop() asm("Tz__CmSave__CtrlTop");
void Tz__CmSave__CtrlTop() {
    s32 r = func_00289380_x9644(D_0035f64c_259);
    s32 a = func_00287cd0();
    if (a == 2) {
        if (func_0028acc8_x9646(D_0035f64c_259)) {
            if (r != -1 || func_00289310_x9647(D_0035f64c_259)) {
                menu_pad_mask_add(0);
                func_0028abe0_x9649(D_0035f64c_259);
            }
            return;
        }
        func_00287c30();
        if (func_00287bc0() != 1) return;
        func_002b5af0();
        func_0028f7e8(1);
        cmsave_setup_confirm();
        return;
    }
    if (r != -1 || func_00289310_x9647(D_0035f64c_259)) {
        if (!func_0028ae28_x9655(D_0035f64c_259, 0)) func_0028ab20_x9656(D_0035f64c_259);
    }
    if (!a && func_0028ae28_x9655(D_0035f64c_259, 0)) {
        func_00287cc0(1);
        cmsave_update_help_mess();
    }
    if (!func_00242848(func_00287df0_259(r, func_00289310_x9647(D_0035f64c_259), 1, Tz__CmSave__SelCheck, 1))) {
        switch (r) {
        case -4: case -2:
            Tz__CMenuHelp__FadeOut();
            func_00287da0();
            break;
        case -3: case -1:
            break;
        case 0:
            func_0028aa40(D_0035f64c_259);
            func_00287cc0(2);
            func_00287c00(1);
            Tz__CMenuHelp__FadeOut();
            break;
        case 1:
            func_00287bd0(19, 0);
            func_0025ca78();
            break;
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n00259fb8

// 0025a1d0 (was src/anon/batch_w9.cpp)
namespace n0025a1d0 {
void OvlShop__ItemShop__SetupConfirm(void) asm("OvlShop__ItemShop__SetupConfirm");
void Tz__SelHist__Create(u32, u32, u32) asm("Tz__SelHist__Create");
void func_00240be0(void) asm("func_00240be0");
extern u16 D_00372eea asm("D_00372eea");
// Sets up the save screen confirm window and its selection history.
/*TARGET 0025a1d0*/
void cmsave_setup_confirm(void) asm("cmsave_setup_confirm");
void cmsave_setup_confirm(void) {
    OvlShop__ItemShop__SetupConfirm();
    Tz__SelHist__Create(0, D_00372eea, 0);
    func_00240be0();
}
}  // namespace n0025a1d0

// 0025a200 (was src/anon/batch_wcx2.cpp)
namespace n0025a200 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
// --------------------
extern s32 D_0035f64c_25a asm("cm_sl_list_sel");
s32 func_00289380_x10375(s32) asm("select_update_input");
s32 func_00287cd0() asm("func_00287cd0");
s32 func_0028acc8_x10377(s32) asm("func_0028acc8");
s32 func_00289310_x10378(s32) asm("func_00289310");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void func_0028abe0_x10380(s32) asm("func_0028abe0");
void func_00287c30() asm("func_00287c30");
s32 func_00287bc0() asm("func_00287bc0");
void func_002b5af0() asm("func_002b5af0");
void func_0028f7e8(s32) asm("func_0028f7e8");
void Tz__CmSLBase__SetupSlot() asm("Tz__CmSLBase__SetupSlot");
void func_00240be0() asm("func_00240be0");
void Tz__CmSLBase__SetupSlotCheck() asm("Tz__CmSLBase__SetupSlotCheck");
extern u8 D_0035f0b2 asm("D_0035f0b2");
void Tz__SelHist__FadeOut(s32) asm("Tz__SelHist__FadeOut");
void func_00240b90(s32) asm("func_00240b90");
s32 func_0028ae28_x10391(s32, s32) asm("func_0028ae28");
void func_0028ab20_x10392(s32) asm("func_0028ab20");
void func_00287cc0(s32) asm("func_00287cc0");
void cmsave_update_help_mess() asm("cmsave_update_help_mess");
void Tz__CmSave__SelCheck() asm("Tz__CmSave__SelCheck");
s32 func_00287df0_25a(s32, s32, s32, void (*)(), s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void Tz__CMenuHelp__FadeOut() asm("Tz__CMenuHelp__FadeOut");
void func_00287da0() asm("func_00287da0");
void func_0028aa40(s32) asm("func_0028aa40");
void func_00287c00(s32) asm("func_00287c00");
s32 func_00288040() asm("func_00288040");
void global_zero_4dwords() asm("global_zero_4dwords");
// Control loop of the save slot list: moves the cursor between slots, checks the memory
// card and goes to the "save over this file?" check or back.
/*TARGET 0025a200*/
void Tz__CmSave__CtrlSlot() asm("Tz__CmSave__CtrlSlot");
void Tz__CmSave__CtrlSlot() {
    s32 r = func_00289380_x10375(D_0035f64c_25a);
    s32 a = func_00287cd0();
    if (a == 2) {
        if (func_0028acc8_x10377(D_0035f64c_25a)) {
            if (r != -1 || func_00289310_x10378(D_0035f64c_25a)) {
                menu_pad_mask_add(0);
                func_0028abe0_x10380(D_0035f64c_25a);
            }
            return;
        }
        func_00287c30();
        s32 s = func_00287bc0();
        if (s == 0) {
            func_0028f7e8(0);
            Tz__CmSLBase__SetupSlot();
        } else if (s == 2) {
            func_002b5af0();
            func_0028f7e8(1);
            func_00240be0();
            Tz__CmSLBase__SetupSlotCheck();
        }
        return;
    }
    if (r != -1 || func_00289310_x10378(D_0035f64c_25a)) {
        if (!func_0028ae28_x10391(D_0035f64c_25a, 0)) func_0028ab20_x10392(D_0035f64c_25a);
    }
    if (!a && func_0028ae28_x10391(D_0035f64c_25a, 0)) {
        func_00287cc0(1);
        cmsave_update_help_mess();
    }
    if (!func_00242848(func_00287df0_25a(r, func_00289310_x10378(D_0035f64c_25a), 1, Tz__CmSave__SelCheck, 1))) {
        switch (r) {
        case -2:
            if (!D_0035f0b2) goto other;
        case -4:
            Tz__CMenuHelp__FadeOut();
            func_00287da0();
            break;
        case -3: case -1:
            break;
        other:
            func_0028aa40(D_0035f64c_25a);
            func_00287cc0(2);
            func_00287c00(0);
            Tz__SelHist__FadeOut(0);
            Tz__CMenuHelp__FadeOut();
            break;
        case 0: case 1:
            func_00240b90(r);
            func_00287c00(2);
            func_0028aa40(D_0035f64c_25a);
            func_00287cc0(2);
            Tz__CMenuHelp__FadeOut();
            break;
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n0025a200

// 0025a468 (was src/anon/batch_w1604.cpp)
namespace n0025a468 {
extern s32 cm_sl_warning_win asm("cm_sl_warning_win");
s32 Tz__MenuUtil__SprtIsLoop(s32) asm("Tz__MenuUtil__SprtIsLoop");
s32 func_00287cd0(void) asm("func_00287cd0");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_00240ba0(void) asm("func_00240ba0");
u32 func_00287d30(void) asm("func_00287d30");
s32 YI__MCARD__Sync(s32) asm("YI__MCARD__Sync");
void store_global_bool_converted(s32) asm("store_global_bool_converted");
s32 YI__MCARD__GetFreeCluster(s32, s32) asm("YI__MCARD__GetFreeCluster");
s32 func_002348a8(s32, s32) asm("func_002348a8");
s32 YI__MCARD__GetCardType(s32, s32) asm("YI__MCARD__GetCardType");
s32 YI__MCARD__GetFormat(s32, s32) asm("YI__MCARD__GetFormat");
void Tz__CmSLBase__SetWarningMess(s32, s32) asm("Tz__CmSLBase__SetWarningMess");
void func_00287d20(s32) asm("func_00287d20");
void Tz__MCard__SetFreeSize(s32) asm("Tz__MCard__SetFreeSize");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00241450(s32) asm("func_00241450");
void Tz__CmSLBase__SetupWarningConfirm(s32) asm("Tz__CmSLBase__SetupWarningConfirm");
void func_00234570(s32, s32) asm("func_00234570");
s32 func_00288040(void) asm("func_00288040");
void global_zero_4dwords(void) asm("global_zero_4dwords");
// Per-frame memory card check on the save screen: reads the card type, format
// and free space, and shows a warning when a save is not possible.
/*TARGET 0025a468*/
void cmsave_ctrl_card_check(void) asm("cmsave_ctrl_card_check");
void cmsave_ctrl_card_check(void)
{
    if (!Tz__MenuUtil__SprtIsLoop(cm_sl_warning_win)) return;
    if (func_00287cd0() == 0) func_00287cc0(1);
    s32 h = func_00240ba0();
    switch (func_00287d30()) {
    case 0:
        if (YI__MCARD__Sync(0) == 0) {
            s32 m;
            s32 r;
            store_global_bool_converted(0);
            r = YI__MCARD__GetFreeCluster(h, 0);
            switch (func_002348a8(h, 0)) {
            case 3:
                goto bad;
            case 4:
                Tz__CmSLBase__SetWarningMess(0x8aae, h);
                r = -1;
                m = 6;
                break;
            default:
                if (YI__MCARD__GetCardType(h, 0) != 2) {
                bad:
                    Tz__CmSLBase__SetWarningMess(0xb85d, h);
                    r = -1;
                    m = 2;
                } else if (!YI__MCARD__GetFormat(h, 0)) {
                    store_global_bool_converted(1);
                    m = 5;
                } else {
                    Tz__CmSLBase__SetWarningMess(0x8a89, h);
                    m = 1;
                }
                break;
            }
            func_00287d20(m);
            Tz__MCard__SetFreeSize(r);
        }
        break;
    case 1:
        func_00287bd0(4, 0);
        func_00287d20(10);
        func_00241450(1);
        break;
    case 2:
        Tz__CmSLBase__SetupWarningConfirm(0);
        func_00287bd0(5, 0);
        func_00234570(h, 0);
        break;
    case 3:
        Tz__CmSLBase__SetupWarningConfirm(1);
        func_00287bd0(8, 0);
        func_00234570(h, 0);
        break;
    case 5:
        func_00287bd0(11, 0);
        break;
    case 6:
        Tz__CmSLBase__SetupWarningConfirm(0);
        func_00287bd0(7, 0);
        func_00234570(h, 0);
        break;
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n0025a468

// 0025a660 (was src/anon/batch_wcx2.cpp)
namespace n0025a660 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
// ---- 0025a660
extern void* cm_sl_confirm_sel asm("cm_sl_confirm_sel");
extern u8 D_0035f0b0 asm("D_0035f0b0");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 select_update_input(void* s) asm("select_update_input");
s32 func_00287c10(void) asm("func_00287c10");
s32 func_0028acc8_a660(void* s) asm("func_0028acc8");
s32 func_00289310_a660(void* s) asm("func_00289310");
void func_0028abe0_a660(void* s) asm("func_0028abe0");
void Tz__CmSLBase__LeaveWarningWin(void) asm("Tz__CmSLBase__LeaveWarningWin");
bool func_002b55e0(void) asm("func_002b55e0");
s32 YI__MCARD__Sync(s32 a) asm("YI__MCARD__Sync");
s32 func_00233e60(void) asm("func_00233e60");
void func_00287c30(void) asm("func_00287c30");
void func_00287d20(s32 a) asm("func_00287d20");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_002b5af0(void) asm("func_002b5af0");
void func_0028f7e8(s32 a) asm("func_0028f7e8");
void cmsave_setup_confirm(void) asm("cmsave_setup_confirm");
void global_zero_4dwords(void) asm("global_zero_4dwords");
// global_zero_4dwords
void func_00240be0(void) asm("func_00240be0");
s32 Tz__CmSLBase__isExistWarningWin(void) asm("Tz__CmSLBase__isExistWarningWin");
void Tz__CmSLBase__ResetWarningWinWait(void) asm("Tz__CmSLBase__ResetWarningWinWait");
// zero_global_byte_c
s32 func_00240ba0_a660(void) asm("func_00240ba0");
s32 func_002348a8_a660(s32 slot, s32 a) asm("func_002348a8");
void func_002b5108_a660(u32 msg, s32 slot) asm("Tz__CmSLBase__SetWarningMess");
void func_00287c00(s32 m) asm("func_00287c00");
void func_002b5558(void) asm("func_002b5558");
void func_00287cc0(s32 s) asm("func_00287cc0");
void func_00234570_a660(s32 slot, void* p) asm("func_00234570");
void func_00287bd0(s32 a, s32 b) asm("func_00287bd0");
s32 Tz__CmSLBase__isWarningWinWait(void) asm("Tz__CmSLBase__isWarningWinWait");
// get_global_byte_c
s32 func_0028ae28(void* s, s32 a) asm("func_0028ae28");
s32 Tz__MenuBase__PadSE(s32 a, s32 b, s32 c, s32 d, s32 e) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32 a) asm("func_00242848");
void func_002b4ee0(void) asm("func_002b4ee0");
void Tz__SelHist__FadeOut(s32 a) asm("Tz__SelHist__FadeOut");
/*TARGET 0025a660*/
// record884_refresh_by_index

// Memory-card menu: per-frame state update.
void Tz__CmSave__CtrlErrorConfirm(void) asm("Tz__CmSave__CtrlErrorConfirm");
// record884_refresh_by_index

// Memory-card menu: per-frame state update.
void Tz__CmSave__CtrlErrorConfirm(void) {
    s32 cur;
    s32 st = func_00287cd0();
    if (st == 2) {
        cur = select_update_input(cm_sl_confirm_sel);
        s32 next = func_00287c10();
        s32 r;
        if (next == st) r = func_0028acc8_a660(cm_sl_confirm_sel);
        else r = Tz__CmSLBase__isExistWarningWin();
        if (r) {
            if (cur == -1 && !func_00289310_a660(cm_sl_confirm_sel)) return;
            if (next == 2) func_0028abe0_a660(cm_sl_confirm_sel);
            else Tz__CmSLBase__LeaveWarningWin();
            return;
        }
        bool ok = 1;
        if (next == 1 || next == 2) ok = !func_002b55e0();
        if (ok) {
            if (next == 1) {
                YI__MCARD__Sync(0);
                if (!func_00233e60()) return;
            }
            func_00287c30();
            func_00287d20(0);
            s32 m = func_00287bc0();
            if (m == 1) {
                func_002b5af0();
                func_0028f7e8(1);
                cmsave_setup_confirm();
            } else if (m == 2) {
                func_00240be0();
            }
            global_zero_4dwords();  // global_zero_4dwords
        }
        D_0035f0b0 = 1;
        return;
    }
    func_0028acc8_a660(cm_sl_confirm_sel);
    if (!YI__MCARD__Sync(0)) {
        Tz__CmSLBase__ResetWarningWinWait();  // zero_global_byte_c
        if (D_0035f0b0) {
            s32 slot = func_00240ba0_a660();
            if (func_002348a8_a660(slot, 0) != 3) {
                if (func_00287bc0() == 5) {
                    func_002b5108_a660(0x8a89, slot);
                    func_00287c00(2);
                    func_0028abe0_a660(cm_sl_confirm_sel);
                    func_002b5558();
                    func_00287cc0(2);
                }
                func_00234570_a660(slot, 0);
                return;
            }
            if (func_00287bc0() != 5) {
                func_002b5108_a660(0xb85d, slot);
                func_00287bd0(5, func_00287cd0());
                func_00234570_a660(slot, 0);
                return;
            }
            func_00234570_a660(slot, 0);
        }
    }
    if (Tz__CmSLBase__isWarningWinWait()) return;
    if (st == 0 && func_0028ae28(cm_sl_confirm_sel, 0)) func_00287cc0(1);
    if (st != 1) return;
    cur = select_update_input(cm_sl_confirm_sel);
    if (func_00242848(Tz__MenuBase__PadSE(cur, func_00289310_a660(cm_sl_confirm_sel), 0, 0, 1))) return;
    s32 m = func_00287bc0();
    switch (cur) {
    case -1:
        break;
    case -2:
    case 0:
        if (m == 10 || m == 22) {
            func_00287c00(12);
        } else {
            func_002b5558();
            func_00287c00(1);
            Tz__SelHist__FadeOut(1);  // record884_refresh_by_index
        }
        func_002b4ee0();
        func_00287cc0(2);
        break;
    }
}
}  // namespace n0025a660

// 0025aa10 (was src/anon/batch_w1614.cpp)
namespace n0025aa10 {
extern s32 cm_sl_confirm_sel asm("cm_sl_confirm_sel");
extern s32 cm_sl_list_sel asm("cm_sl_list_sel");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 select_update_input(s32) asm("select_update_input");
s32 func_00287c10(void) asm("func_00287c10");
s32 func_0028acc8(s32) asm("func_0028acc8");
s32 Tz__CmSLBase__isExistWarningWin(void) asm("Tz__CmSLBase__isExistWarningWin");
s32 func_00289310(s32) asm("func_00289310");
void func_0028abe0(s32) asm("func_0028abe0");
void Tz__CmSLBase__LeaveWarningWin(void) asm("Tz__CmSLBase__LeaveWarningWin");
void YI__MCARD__Sync(s32) asm("YI__MCARD__Sync");
s32 func_00233e60(void) asm("func_00233e60");
void func_00287c30(void) asm("func_00287c30");
void func_00287d20(s32) asm("func_00287d20");
s32 func_00240ba0(void) asm("func_00240ba0");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_002b5af0(void) asm("func_002b5af0");
void func_0028f7e8(s32) asm("func_0028f7e8");
void cmsave_setup_confirm(void) asm("cmsave_setup_confirm");
void global_zero_4dwords(void) asm("global_zero_4dwords");
void Tz__CmSLBase__SetupWarningConfirm(s32) asm("Tz__CmSLBase__SetupWarningConfirm");
void Tz__CmSLBase__SetWarningMess(s32, s32) asm("Tz__CmSLBase__SetWarningMess");
void YI__MCARD__EntryFormat(s32, s32) asm("YI__MCARD__EntryFormat");
void func_00241450(s32) asm("func_00241450");
void func_002400f8(s32) asm("func_002400f8");
bool func_0028acc8b(s32) asm("func_0028acc8");
s32 func_00233e70b(s32) asm("YI__MCARD__Sync");
void Tz__CmSLBase__ResetWarningWinWait(void) asm("Tz__CmSLBase__ResetWarningWinWait");
s32 func_002348a8(s32, s32) asm("func_002348a8");
void func_00234570(s32, s32) asm("func_00234570");
void func_00287c00(s32) asm("func_00287c00");
s32 Tz__CmSLBase__isWarningWinWait(void) asm("Tz__CmSLBase__isWarningWinWait");
s32 func_0028ae28(s32, s32) asm("func_0028ae28");
void func_00287cc0(s32) asm("func_00287cc0");
s32 Tz__MenuBase__PadSE(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void func_002b4ee0(void) asm("func_002b4ee0");
void func_0028aa40(s32) asm("func_0028aa40");
void func_002b5558(void) asm("func_002b5558");
void Tz__SelHist__FadeOut(s32) asm("Tz__SelHist__FadeOut");
static inline __attribute__((always_inline)) bool chk(s32 st)
{
    if (st == 1) return !func_0028acc8b(cm_sl_list_sel);
    return true;
}
// Per-frame control of the "save over this file?" yes/no prompt: waits for the
// answer, then starts the save or goes back to the slot list.
/*TARGET 0025aa10*/
void Tz__CmSave__CtrlYesNo(void) asm("Tz__CmSave__CtrlYesNo");
void Tz__CmSave__CtrlYesNo(void)
{
    s32 mode = func_00287cd0();
    if (mode == 2) {
        s32 r = select_update_input(cm_sl_confirm_sel);
        s32 st = func_00287c10();
        s32 c;
        if (st == 9 || st == 14) c = func_0028acc8(cm_sl_confirm_sel);
        else c = Tz__CmSLBase__isExistWarningWin();
        if (c) {
            if (r != -1 || func_00289310(cm_sl_confirm_sel)) {
                if (st == 9 || st == 14) func_0028abe0(cm_sl_confirm_sel);
                else Tz__CmSLBase__LeaveWarningWin();
            }
            return;
        }
        if (!chk(st)) return;
        if (st == 1) {
            YI__MCARD__Sync(0);
            if (!func_00233e60()) return;
        }
        func_00287c30();
        func_00287d20(0);
        s32 h = func_00240ba0();
        s32 m = func_00287bc0();
        if (m == 1) {
            func_002b5af0();
            func_0028f7e8(1);
            cmsave_setup_confirm();
        } else if (m == 5) {
            Tz__CmSLBase__SetupWarningConfirm(0);
        } else if (m == 9) {
            Tz__CmSLBase__SetWarningMess(0x8a8f, h);
            func_00287d20(20);
            YI__MCARD__EntryFormat(h, 0);
        } else if (m == 14) {
            func_00241450(1);
            Tz__CmSLBase__SetWarningMess(0x8a90, h);
            func_00287d20(70);
            func_002400f8(1);
        }
        global_zero_4dwords();
        return;
    }
    func_0028acc8(cm_sl_confirm_sel);
    if (!func_00233e70b(0)) {
        Tz__CmSLBase__ResetWarningWinWait();
        s32 h = func_00240ba0();
        if (func_002348a8(h, 0) != 3) {
            func_00234570(h, 0);
        } else {
            Tz__CmSLBase__SetWarningMess(0xb85d, h);
            func_00287c00(5);
            func_00234570(h, 0);
            func_0028abe0(cm_sl_confirm_sel);
            func_00287cc0(2);
            return;
        }
    }
    if (Tz__CmSLBase__isWarningWinWait()) return;
    if (mode == 0 && func_0028ae28(cm_sl_confirm_sel, 0)) func_00287cc0(1);
    if (mode != 1) return;
    s32 r = select_update_input(cm_sl_confirm_sel);
    if (func_00242848(Tz__MenuBase__PadSE(r, func_00289310(cm_sl_confirm_sel), 0, 0, 1))) return;
    s32 m = func_00287bc0();
    switch (r) {
    case -1:
        break;
    case -2:
    case 0:
        if (m == 8 || m == 13) func_00287c00(12);
    b:
        func_002b4ee0();
    c:
        func_0028aa40(cm_sl_confirm_sel);
        func_00287cc0(2);
        break;
    case 1:
        if (m == 8) {
            func_00287c00(9);
            goto c;
        }
        if (m == 13) {
            func_00287c00(14);
            goto c;
        }
        func_002b5558();
        func_00287c00(1);
        Tz__SelHist__FadeOut(1);
        goto b;
    }
}
}  // namespace n0025aa10

// 0025adf0 (was src/anon/batch_wcx2.cpp)
namespace n0025adf0 {
extern u8 D_0035f0b0 asm("D_0035f0b0");
s32 func_00287cd0(void) asm("func_00287cd0");
u32 func_00240ba0(void) asm("func_00240ba0");
s32 func_002b4ff8(void) asm("func_002b4ff8");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_00287d30(void) asm("func_00287d30");
s32 YI__MCARD__Sync(s32) asm("YI__MCARD__Sync");
s32 YI__MCARD__GetResultFormat(void) asm("YI__MCARD__GetResultFormat");
void store_global_bool_converted(s32) asm("store_global_bool_converted");
// store_global_bool_converted
void func_00234570(u32, s32) asm("func_00234570");
void func_00287d20(s32) asm("func_00287d20");
s32 func_002348a8(u32, s32) asm("func_002348a8");
u32 YI__MCARD__GetFreeCluster(u32, s32) asm("YI__MCARD__GetFreeCluster");
// entry32_word
void Tz__MCard__SetFreeSize(u32) asm("Tz__MCard__SetFreeSize");
// global_store_half2
void func_00241450(s32) asm("func_00241450");
void Tz__CmSLBase__SetWarningMess(s32, u32) asm("Tz__CmSLBase__SetWarningMess");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_002400f8(s32) asm("func_002400f8");
void Tz__CmSLBase__SetupWarningConfirm(s32) asm("Tz__CmSLBase__SetupWarningConfirm");
s32 func_00288040(void) asm("func_00288040");
void global_zero_4dwords(void) asm("global_zero_4dwords");
/*TARGET 0025adf0*/
// global_zero_4dwords
void Tz__CmSave__CtrlSlotCheck(void) asm("Tz__CmSave__CtrlSlotCheck");
// global_zero_4dwords
void Tz__CmSave__CtrlSlotCheck(void)
{
    s32 open = func_00287cd0();
    u32 w = func_00240ba0();
    if (!func_002b4ff8()) return;
    if (!open) func_00287cc0(1);
    s32 done = 0;
    switch (func_00287d30()) {
    case 20:
        if (YI__MCARD__Sync(0)) break;
        if (YI__MCARD__GetResultFormat()) {
            done = 1;
            break;
        }
        store_global_bool_converted(0);  // store_global_bool_converted
        func_00234570(w, 0);
        func_00287d20(21);
        break;
    case 21:
        if (YI__MCARD__Sync(0)) break;
        w = func_00240ba0();
        if (func_002348a8(w, 0) != 3) {
            Tz__MCard__SetFreeSize(YI__MCARD__GetFreeCluster(w, 0));  // global_store_half2
            func_00241450(1);
            Tz__CmSLBase__SetWarningMess(0x8a90, w);
            func_00287bd0(14, 0);
            func_00287d20(70);
            func_002400f8(1);
        } else {
            done = 1;
        }
        break;
    }
    if (done) {
        Tz__CmSLBase__SetWarningMess(0x8a95, w);
        func_00287bd0(7, 0);
        Tz__CmSLBase__SetupWarningConfirm(0);
        D_0035f0b0 = 0;
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n0025adf0

// 0025af70 (was src/anon/batch_w81.cpp)
namespace n0025af70 {
s32 func_00287bc0(void) asm("func_00287bc0");
// --- 0025af70
extern u8 D_00372ea0[] asm("D_00372ea0");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 Tz__CmSLBase__isExistWarningWin(void) asm("Tz__CmSLBase__isExistWarningWin");
s32 func_00287c10(void) asm("func_00287c10");
void YI__MCARD__Sync(u32) asm("YI__MCARD__Sync");
s32 func_00233e60(void) asm("func_00233e60");
void func_00287c30(void) asm("func_00287c30");
void func_00287d20(u32) asm("func_00287d20");
void Tz__CmSLBase__SetupList(u8*, u32) asm("Tz__CmSLBase__SetupList");
void func_00287cc0(u32) asm("func_00287cc0");
void Tz__MCard__SetFreeSize(u32) asm("Tz__MCard__SetFreeSize");
// global_store_half2
void Tz__MCard__SetSizeFullInfo(void) asm("Tz__MCard__SetSizeFullInfo");
void func_002b4ee0(void) asm("func_002b4ee0");
void func_00287c00(u32) asm("func_00287c00");
// Save menu "check card space" step: once the memory card answer is in (mode 2) and no
// warning is shown, finishes the check and, in mode 12, sets up the slot list; otherwise
// starts the check (8000 KB needed), marks full slots and moves to mode 12.
/*TARGET 0025af70*/
void cmsave_ctrl_check_size(void) asm("cmsave_ctrl_check_size");
void cmsave_ctrl_check_size(void) {
    s32 m = func_00287cd0();
    if (m == 2) {
        if (Tz__CmSLBase__isExistWarningWin()) return;
        if (func_00287c10() == 1) {
            YI__MCARD__Sync(0);
            if (!func_00233e60()) return;
        }
        func_00287c30();
        func_00287d20(0);
        if (func_00287bc0() == 12) Tz__CmSLBase__SetupList(D_00372ea0, 0);
        return;
    }
    if (m == 0) func_00287cc0(1);
    Tz__MCard__SetFreeSize(8000);  // global_store_half2
    Tz__MCard__SetSizeFullInfo();
    func_002b4ee0();
    func_00287c00(12);
    func_00287cc0(2);
}
}  // namespace n0025af70

// 0025b050 (was src/anon/batch_w291.cpp)
namespace n0025b050 {
// 0022c590: moved to src/sasa/event_layout.cpp (linked unit)

extern u8 D_0035f0b0 asm("D_0035f0b0");
s32 func_00240ba0() asm("func_00240ba0");
s32 func_00287cd0() asm("func_00287cd0");
s32 func_002b4ff8() asm("func_002b4ff8");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_00241a48() asm("func_00241a48");
void func_00287bd0(s32, s32) asm("func_00287bd0");
s32 func_00287d30() asm("func_00287d30");
s32 Tz__MCard__GetFnameBuffer() asm("Tz__MCard__GetFnameBuffer");
void Tz__MCard__GetFname(s32, s32, s32) asm("Tz__MCard__GetFname");
void func_00241450(s32) asm("func_00241450");
void func_00287d20(s32) asm("func_00287d20");
s32 YI__MCARD__Sync(s32) asm("YI__MCARD__Sync");
s32 func_00234798() asm("func_00234798");
s32 func_00234758() asm("func_00234758");
void Tz__MCard__GetDirInfo(s32) asm("Tz__MCard__GetDirInfo");
void Tz__CmSLBase__SetWarningMess(s32, s32) asm("Tz__CmSLBase__SetWarningMess");
void Tz__CmSLBase__SetupWarningConfirm(s32) asm("Tz__CmSLBase__SetupWarningConfirm");
s32 Tz__MCard__CheckSystem(s32) asm("Tz__MCard__CheckSystem");
void Tz__MCard__ResetFindSystem() asm("Tz__MCard__ResetFindSystem");
s32 func_00288040() asm("func_00288040");
void global_zero_4dwords() asm("global_zero_4dwords");
/*TARGET 0025b050*/
// global_zero_4dwords
void Tz__CmSave__CtrlCheckSys() asm("Tz__CmSave__CtrlCheckSys");
// global_zero_4dwords
void Tz__CmSave__CtrlCheckSys()
{
    s32 r;
    s32 a = func_00240ba0();
    s32 st = func_00287cd0();
    if (st == 2) return;
    if (!func_002b4ff8()) return;
    if (st == 0) func_00287cc0(1);
    if (!func_00241a48()) { func_00287bd0(21, 0); return; }
    switch (func_00287d30()) {
    case 90:
        Tz__MCard__GetFname(Tz__MCard__GetFnameBuffer(), 0, 1);
        func_00241450(0);
        func_00287d20(91);
        break;
    case 91:
        if (YI__MCARD__Sync(0)) break;
        if (func_00234798()) goto give;
        Tz__MCard__GetDirInfo(-4);
        func_00287d20(92);
        break;
    case 92: {
        if (YI__MCARD__Sync(0)) break;
        r = func_00234758();
        if (r == 0) { func_00287d20(93); break; }
        if (r == 1) goto fail;
    give:
        Tz__CmSLBase__SetWarningMess(0x8a8c, a);
        func_00287bd0(7, 0);
        Tz__CmSLBase__SetupWarningConfirm(0);
        D_0035f0b0 = 0;
        break;
    }
    case 93:
        if (!Tz__MCard__CheckSystem(1)) {
    fail:
            Tz__MCard__ResetFindSystem();
        }
        func_00287bd0(21, 0);
        break;
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n0025b050

// 0025b218 (was src/anon/batch_w2428.cpp)
namespace n0025b218 {
s32 YI__MCARD__Sync(s32) asm("YI__MCARD__Sync");
s32 func_00234758(void) asm("func_00234758");
s32 func_00234798(void) asm("func_00234798");
s32 YI__MCARD__GetResultRead(void) asm("YI__MCARD__GetResultRead");
void func_002349c8(s32, s32) asm("func_002349c8");
void Tz__MCard__MakeFname(s32) asm("Tz__MCard__MakeFname");
s32 savedata_is_valid(s32) asm("savedata_is_valid");
s32 func_00240ba0(void) asm("func_00240ba0");
void func_00240bc0(s32) asm("func_00240bc0");
s32 Tz__MCard__GetPos(void) asm("Tz__MCard__GetPos");
void Tz__MCard__SetFileInfo(s32, s32, s32) asm("Tz__MCard__SetFileInfo");
void Tz__MCard__GetDirInfo(s32) asm("Tz__MCard__GetDirInfo");
s32 Tz__MCard__UpdateDirInfo(void) asm("Tz__MCard__UpdateDirInfo");
void Tz__MCard__AddDirInfoStat(s32, s32) asm("Tz__MCard__AddDirInfoStat");
s32 Tz__MCard__GetLoadPos(void) asm("Tz__MCard__GetLoadPos");
void func_00241450(s32) asm("func_00241450");
void mcard_read_entry(s32, s32, s32) asm("mcard_read_entry");
void Tz__MCard__SetSaveTime(s32, s32) asm("Tz__MCard__SetSaveTime");
s32 Tz__MCard__ChkFileSize(s32) asm("Tz__MCard__ChkFileSize");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_00287cd0(void) asm("func_00287cd0");
void func_00287d20(s32) asm("func_00287d20");
s32 func_00287d30(void) asm("func_00287d30");
void global_zero_4dwords(void) asm("global_zero_4dwords");
s32 func_00288040(void) asm("func_00288040");
void Tz__CmSLBase__SetupWarningConfirm(s32) asm("Tz__CmSLBase__SetupWarningConfirm");
s32 func_002b4ff8(void) asm("func_002b4ff8");
void Tz__CmSLBase__SetWarningMess(s32, s32) asm("Tz__CmSLBase__SetWarningMess");
extern s8 D_0035f0b0 asm("D_0035f0b0");
// Per-frame control of the slot list on the load side of the save menu: reads
// the card folder info, moves the cursor and picks a slot.
/*TARGET 0025b218*/
void Tz__CmSave__CtrlLoadList(void) asm("Tz__CmSave__CtrlLoadList");
void Tz__CmSave__CtrlLoadList(void)
{
    s32 h = func_00240ba0();
    s32 st = func_00287cd0();
    s32 r;
    if (st == 2) return;
    if (!func_002b4ff8()) return;
    if (st == 0) func_00287cc0(1);
    switch (func_00287d30()) {
    case 10:
        if (YI__MCARD__Sync(0)) break;
        if (func_00234798()) goto E;
        Tz__MCard__GetDirInfo(-1);
        func_00287d20(11);
        break;
    case 11:
        if (YI__MCARD__Sync(0)) break;
        if (func_00234758()) goto E;
        if (Tz__MCard__UpdateDirInfo() <= 0) goto X;
        func_00287d20(12);
        break;
    case 12:
        func_00241450(1);
        func_00287d20(13);
        break;
    case 13:
        if (YI__MCARD__Sync(0)) break;
        if (func_00234798()) goto E;
        func_00287d20(14);
        break;
    case 14:
        st = Tz__MCard__GetLoadPos();
        if (st < 0) {
        X:
            func_00287bd0(3, 0);
            func_00287d20(90);
            break;
        }
        func_00240bc0(st);
        Tz__MCard__MakeFname(st);
        func_00241450(0);
        func_00287d20(15);
        break;
    case 15:
        if (YI__MCARD__Sync(0)) break;
        r = func_00234798();
        if (r == 0) {
            Tz__MCard__GetDirInfo(-5);
            func_00287d20(16);
            break;
        }
        if (r == 2) goto E;
        Tz__MCard__AddDirInfoStat(-1, 2);
    G:
        Tz__MCard__SetFileInfo(Tz__MCard__GetPos(), 0, 32);
        func_00287d20(12);
        break;
    case 16:
        if (!YI__MCARD__Sync(0)) {
            r = func_00234758();
            if (r == 0) {
                st = Tz__MCard__GetLoadPos();
                func_00240bc0(st);
                Tz__MCard__MakeFname(st);
                Tz__MCard__SetSaveTime(Tz__MCard__GetPos(), 0);
                mcard_read_entry(2, 0, 0);
                func_00287d20(17);
            } else if (r == 1) {
                Tz__MCard__SetFileInfo(Tz__MCard__GetPos(), 0, 32);
                func_00287d20(12);
            } else {
                Tz__CmSLBase__SetWarningMess(0x8a8c, h);
                func_00287bd0(7, 0);
                Tz__CmSLBase__SetupWarningConfirm(0);
                D_0035f0b0 = 0;
            }
        }
    case 17:
        if (YI__MCARD__Sync(0)) break;
        Tz__MCard__AddDirInfoStat(-1, 2);
        r = YI__MCARD__GetResultRead();
        if (r == 0) {
            func_00287d20(18);
            break;
        }
        if (r == 1) { Tz__MCard__SetFileInfo(Tz__MCard__GetPos(), 0, 32); func_00287d20(12); break; }
        if (r != 3) goto E;
    H:
        Tz__MCard__SetFileInfo(Tz__MCard__GetPos(), 0, 32);
        func_00287d20(14);
        break;
    case 18:
        if (!savedata_is_valid(0)) goto H;
        Tz__MCard__GetDirInfo(-4);
        func_00287d20(19);
        break;
    case 19:
        if (YI__MCARD__Sync(0)) break;
        r = func_00234758();
        if (r == 0) {
            func_002349c8(h, 0);
            st = Tz__MCard__ChkFileSize(1) ? 16 : 32;
            Tz__MCard__SetFileInfo(Tz__MCard__GetPos(), 0, st);
            func_00287d20(14);
            break;
        }
        if (r == 1) { Tz__MCard__SetFileInfo(Tz__MCard__GetPos(), 0, 32); func_00287d20(12); break; }
    E:
        Tz__CmSLBase__SetWarningMess(0x8a8c, h);
        func_00287bd0(7, 0);
        Tz__CmSLBase__SetupWarningConfirm(0);
        D_0035f0b0 = 0;
        break;
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n0025b218

// 0025b5e0 (was src/anon/batch_w1580_g.cpp)
namespace n0025b5e0 {
void func_00287cc0(s32) asm("func_00287cc0");
extern u8 D_00372ea0[] asm("D_00372ea0");
void func_00234570(s32, s32) asm("func_00234570");
s32 mcard_calc_file_size(s32) asm("mcard_calc_file_size");
s32 func_00240ba0(void) asm("func_00240ba0");
void Tz__MCard__SetSizeFullInfo(void) asm("Tz__MCard__SetSizeFullInfo");
s32 Tz__MCard__isEnableData(void) asm("Tz__MCard__isEnableData");
s32 func_00241a48(void) asm("func_00241a48");
s16* func_00241f10(void) asm("func_00241f10");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287c00(s32) asm("func_00287c00");
void func_00287c30(void) asm("func_00287c30");
s32 func_00287cd0(void) asm("func_00287cd0");
void func_00287d20(s32) asm("func_00287d20");
void Tz__CmSLBase__SetupWarningConfirm(s32) asm("Tz__CmSLBase__SetupWarningConfirm");
void func_002b4ee0(void) asm("func_002b4ee0");
s32 Tz__CmSLBase__isExistWarningWin(void) asm("Tz__CmSLBase__isExistWarningWin");
void Tz__CmSLBase__SetWarningMess(s32, s32) asm("Tz__CmSLBase__SetWarningMess");
void Tz__CmSLBase__SetupList(void*, s32) asm("Tz__CmSLBase__SetupList");
// Control step of the save screen while it checks free space on the memory card: shows
// the "not enough space" warning or goes on to the slot list.
/*TARGET 0025b5e0*/
void Tz__CmSave__CtrlChkFreeSize(void) asm("Tz__CmSave__CtrlChkFreeSize");
void Tz__CmSave__CtrlChkFreeSize(void) {
    s32 x = func_00240ba0();
    s32 m = func_00287cd0();
    if (m == 2) {
        if (Tz__CmSLBase__isExistWarningWin() == 0) {
            func_00287c30();
            func_00287d20(0);
            s32 k = func_00287bc0();
            func_00287cc0(0);
            if (k == 12) {
                Tz__MCard__SetSizeFullInfo();
                Tz__CmSLBase__SetupList(D_00372ea0, 0);
            }
        }
        return;
    }
    if (m == 0) {
        func_00287cc0(1);
    }
    s32 lt = func_00241f10()[1] < mcard_calc_file_size(0);
    s32 ok = lt == 0;
    if ((Tz__MCard__isEnableData() && func_00241a48()) ||
        (Tz__MCard__isEnableData() && !(func_00241f10()[1] < mcard_calc_file_size(2)))) {
        ok = 1;
    } else if (func_00241a48()) {
        if (!(func_00241f10()[1] < mcard_calc_file_size(1))) ok = 1;
    }
    if (ok) {
        func_002b4ee0();
        func_00287c00(12);
        func_00287cc0(2);
    } else {
        func_00234570(x, 0);
        Tz__CmSLBase__SetWarningMess(0xC6C8, x);
        func_00287bd0(7, 0);
        Tz__CmSLBase__SetupWarningConfirm(0);
    }
}
}  // namespace n0025b5e0

// 0025b7b8 (was src/anon/batch_wcx2.cpp)
namespace n0025b7b8 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
// ---- 0025b7b8
extern void* cm_sl_list_sel asm("cm_sl_list_sel");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 select_update_input(void* s) asm("select_update_input");
s32 func_00289310_b7b8(void* s) asm("func_00289310");
s32 YI__MCARD__Sync(s32 a) asm("YI__MCARD__Sync");
bool func_002b55e0(void) asm("func_002b55e0");
void global_obj_teardown(void) asm("global_obj_teardown");
void func_00287c30(void) asm("func_00287c30");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_0028af18_b7b8(void* s, u32 a) asm("func_0028af18");
void func_0028f7e8(s32 a) asm("func_0028f7e8");
void cmsave_setup_confirm(void) asm("cmsave_setup_confirm");
s32 func_00240ba0_b7b8(void) asm("func_00240ba0");
s32 func_002b5490(void) asm("func_002b5490");
void func_002b54f8(void) asm("func_002b54f8");
void func_00287cc0(s32 s) asm("func_00287cc0");
void cmsave_update_help_mess(void) asm("cmsave_update_help_mess");
s32 func_002348a8_b7b8(s32 slot, s32 a) asm("func_002348a8");
void func_00234570_b7b8(s32 slot, void* p) asm("func_00234570");
void Tz__CmSave__SelCheck(void) asm("Tz__CmSave__SelCheck");
s32 func_00287df0_b7b8(s32 a, s32 b, s32 c, void (*d)(void), s32 e) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32 a) asm("func_00242848");
s32 func_0028afa8_b7b8(void* s) asm("func_0028afa8");
void func_00240bc0(s32 a) asm("func_00240bc0");
void Tz__CmSLBase__SetupWarningWin(s32 a) asm("Tz__CmSLBase__SetupWarningWin");
s32 func_002419e8(void) asm("func_002419e8");
void func_002b5108_b7b8(u32 msg, s32 slot) asm("Tz__CmSLBase__SetWarningMess");
void Tz__CmSLBase__SetupWarningConfirm(s32 a) asm("Tz__CmSLBase__SetupWarningConfirm");
void func_00287bd0(s32 a, s32 b) asm("func_00287bd0");
void Tz__CMenuHelp__FadeOut(void) asm("Tz__CMenuHelp__FadeOut");
// sync_global_index_if_changed
s32 func_00288040(void) asm("func_00288040");
void global_zero_4dwords(void) asm("global_zero_4dwords");
// global_zero_4dwords
s32 Tz__MCard__isBrokenData(s32 a) asm("Tz__MCard__isBrokenData");
struct SaveEnt { u16 a; s16 b; u8 pad[4]; u32 flags; u8 pad2[20]; };
SaveEnt* func_00241f10(void) asm("func_00241f10");
s32 mcard_calc_file_size(s32 a) asm("mcard_calc_file_size");
void func_00241450(s32 a) asm("func_00241450");
void func_00287d20(s32 a) asm("func_00287d20");
s32 Tz__MCard__isFileUse(s32 a) asm("Tz__MCard__isFileUse");
void func_002400f8(s32 a) asm("func_002400f8");
void func_00287da0(void) asm("func_00287da0");
void func_002b5558(void) asm("func_002b5558");
void func_00287c00(s32 m) asm("func_00287c00");
void Tz__SelHist__FadeOut(s32 a) asm("Tz__SelHist__FadeOut");
/*TARGET 0025b7b8*/
// record884_refresh_by_index

// Memory-card load menu: per-frame state update.
void Tz__CmSave__CtrlList(void) asm("Tz__CmSave__CtrlList");
// record884_refresh_by_index

// Memory-card load menu: per-frame state update.
void Tz__CmSave__CtrlList(void) {
    s32 cur = select_update_input(cm_sl_list_sel);
    s32 st = func_00287cd0();
    s32 slot = func_00240ba0_b7b8();
    if (st == 2) {
        YI__MCARD__Sync(0);
        if (func_002b55e0()) {
            if (cur == -1 && !func_00289310_b7b8(cm_sl_list_sel)) return;
            global_obj_teardown();
            return;
        }
        func_00287c30();
        s32 m = func_00287bc0();
        func_0028af18_b7b8(cm_sl_list_sel, 115);
        if (m == 1) {
            func_0028f7e8(1);
            cmsave_setup_confirm();
        }
        return;
    }
    if (cur != -1 || func_00289310_b7b8(cm_sl_list_sel)) {
        if (!func_002b5490()) func_002b54f8();
    }
    if (st == 0 && func_002b5490()) {
        func_00287cc0(1);
        cmsave_update_help_mess();
    }
    if (!YI__MCARD__Sync(0)) {
        if (func_002348a8_b7b8(slot, 0) != 3) {
            func_00234570_b7b8(slot, 0);
        } else {
            Tz__CmSLBase__SetupWarningWin(-1);
            Tz__CmSLBase__SetupWarningConfirm(0);
            func_002b5108_b7b8(0xb85d, slot);
            func_00287bd0(5, 0);
            func_00234570_b7b8(slot, 0);
            Tz__CMenuHelp__FadeOut();  // sync_global_index_if_changed
            return;
        }
    }
    if (!func_00242848(func_00287df0_b7b8(cur, func_00289310_b7b8(cm_sl_list_sel), 1, Tz__CmSave__SelCheck, 1))) {
        switch (cur) {
        case -2:
            func_002b5558();
            func_00287cc0(2);
            func_00287c00(1);
            Tz__SelHist__FadeOut(1);  // record884_refresh_by_index
            Tz__CMenuHelp__FadeOut();  // sync_global_index_if_changed
            break;
        case -4:
            Tz__CMenuHelp__FadeOut();  // sync_global_index_if_changed
            func_00287da0();
            break;
        case -1:
            break;
        default:
            if (cur >= 0 && cur < func_0028afa8_b7b8(cm_sl_list_sel)) {
                func_00240bc0(cur);
                Tz__CmSLBase__SetupWarningWin(-1);
                if (func_002419e8()) {
                    func_002b5108_b7b8(0x8aa6, slot);
                    Tz__CmSLBase__SetupWarningConfirm(1);
                    func_00287bd0(8, 0);
                    func_00234570_b7b8(slot, 0);
                } else if (Tz__MCard__isBrokenData(cur) && func_00241f10()->b < mcard_calc_file_size(0)) {
                    func_00241450(1);
                    func_002b5108_b7b8(0x8a90, slot);
                    func_00287bd0(20, 0);
                    func_00287d20(60);
                } else if (Tz__MCard__isFileUse(cur)) {
                    func_00241450(1);
                    func_002b5108_b7b8(0x8aa4, slot);
                    func_00287bd0(13, 0);
                    Tz__CmSLBase__SetupWarningConfirm(1);
                    func_00234570_b7b8(slot, 0);
                } else if (((McFileEntry*)((u8*)func_00241f10() + (cur << 5)))->flags & 0x40) {
                    func_002b5108_b7b8(0xc6c8, slot);
                    func_00287bd0(22, 0);
                    Tz__CmSLBase__SetupWarningConfirm(0);
                } else {
                    func_00241450(1);
                    func_002b5108_b7b8(0x8a90, slot);
                    func_00287bd0(14, 0);
                    func_00287d20(70);
                    func_002400f8(1);
                }
                Tz__CMenuHelp__FadeOut();  // sync_global_index_if_changed
            }
            break;
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n0025b7b8

// 0025bbe0 (was src/anon/batch_w1576.cpp)
namespace n0025bbe0 {
extern u8 D_0035f0b0 asm("D_0035f0b0");
s32 func_00240ba0(void) asm("func_00240ba0");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_002b4ff8(void) asm("func_002b4ff8");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_00287d30(void) asm("func_00287d30");
s32 YI__MCARD__Sync(s32) asm("YI__MCARD__Sync");
s32 func_00234798(void) asm("func_00234798");
s32 func_00234758(void) asm("func_00234758");
void func_00241450(s32) asm("func_00241450");
void func_00287d20(s32) asm("func_00287d20");
s32 Tz__MCard__ChkFileSize(s32) asm("Tz__MCard__ChkFileSize");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_002400f8(s32) asm("func_002400f8");
void Tz__CmSLBase__SetWarningMess(s32, s32) asm("Tz__CmSLBase__SetWarningMess");
void Tz__CmSLBase__SetupWarningConfirm(s32) asm("Tz__CmSLBase__SetupWarningConfirm");
void Tz__MCard__GetDirInfo(s32) asm("Tz__MCard__GetDirInfo");
void func_00234570(s32, s32) asm("func_00234570");
// Save menu step that checks there is space for the save data on the memory card,
// showing a warning if the card is full or missing.
/*TARGET 0025bbe0*/
void Tz__CmSave__CtrlChkDataSize(void) asm("Tz__CmSave__CtrlChkDataSize");
void Tz__CmSave__CtrlChkDataSize(void) {
    s32 fail = 0;
    s32 id = func_00240ba0();
    s32 st = func_00287cd0();
    if (st == 2) return;
    if (func_002b4ff8() == 0) return;
    if (st == 0) func_00287cc0(1);
    switch (func_00287d30()) {
    case 0x3c:
        if (YI__MCARD__Sync(0) == 0) {
            if (func_00234798() != 0) {
                fail = 1;
            } else {
                func_00241450(0);
                func_00287d20(0x3d);
            }
        }
        break;
    case 0x3e:
        if (YI__MCARD__Sync(0) == 0) {
            if (func_00234758() != 0) {
                fail = 1;
            } else if (Tz__MCard__ChkFileSize(0) != 0) {
                func_00287bd0(0xe, 0);
                func_00287d20(0x46);
                func_002400f8(1);
            } else {
                Tz__CmSLBase__SetWarningMess(0xc6c8, id);
                func_00287bd0(0x16, 0);
                Tz__CmSLBase__SetupWarningConfirm(0);
            }
        }
        break;
    case 0x3d:
        if (YI__MCARD__Sync(0) == 0) {
            if (func_00234798() != 0) {
                fail = 1;
            } else {
                Tz__MCard__GetDirInfo(-4);
                func_00287d20(0x3e);
            }
        }
        break;
    }
    if (fail) {
        Tz__CmSLBase__SetupWarningConfirm(0);
        Tz__CmSLBase__SetWarningMess(0x8a8b, id);
        func_00287bd0(7, 0);
        func_00234570(id, 0);
        D_0035f0b0 = 0;
    }
}
}  // namespace n0025bbe0

// 0025bd98 (was src/anon/batch_w1707.cpp)
namespace n0025bd98 {
extern u8 D_0035f0b0 asm("D_0035f0b0");
extern u8 D_0035f0b2 asm("D_0035f0b2");
extern s32 D_0035f674 asm("D_0035f674");
s32 func_00240ba0(void) asm("func_00240ba0");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 Tz__CmSLBase__isExistWarningWin(void) asm("Tz__CmSLBase__isExistWarningWin");
s32 func_00287c10(void) asm("func_00287c10");
s32 YI__MCARD__Sync(s32) asm("YI__MCARD__Sync");
s32 func_00233e60(void) asm("func_00233e60");
void func_00287c30(void) asm("func_00287c30");
void func_00287d20(s32) asm("func_00287d20");
s32 func_00287bc0(void) asm("func_00287bc0");
void Tz__CmSLBase__UpdateListMess(s32) asm("Tz__CmSLBase__UpdateListMess");
void cmsave_fade_out_sound(void) asm("cmsave_fade_out_sound");
void func_00287cc0(s32) asm("func_00287cc0");
void Tz__MCard__GetSystemMode(void) asm("Tz__MCard__GetSystemMode");
s32 func_002b4ff8(void) asm("func_002b4ff8");
s32 func_00287d30(void) asm("func_00287d30");
s32 func_00234798(void) asm("func_00234798");
s32 func_00234758(void) asm("func_00234758");
s32 YI__MCARD__GetResultMakeDir(void) asm("YI__MCARD__GetResultMakeDir");
s32 YI__MCARD__GetResultMakeFile(void) asm("YI__MCARD__GetResultMakeFile");
s32 YI__MCARD__GetResultDelete(void) asm("YI__MCARD__GetResultDelete");
s32 YI__MCARD__GetResultRead(void) asm("YI__MCARD__GetResultRead");
s32 YI__MCARD__GetResultWrite(void) asm("YI__MCARD__GetResultWrite");
s32 Tz__MCard__GetPos(void) asm("Tz__MCard__GetPos");
void Tz__MCard__GetDirInfo(s32) asm("Tz__MCard__GetDirInfo");
s32 func_002349c8(s32, s32) asm("func_002349c8");
void func_002414c0(void) asm("func_002414c0");
void func_00241450(s32) asm("func_00241450");
void Tz__MCard__MakeFname(s32) asm("Tz__MCard__MakeFname");
void Tz__MCard__UpdateLocalInfo(void) asm("Tz__MCard__UpdateLocalInfo");
u32 Tz__MCard__ChkLocalInfo(void) asm("Tz__MCard__ChkLocalInfo");
s32 Tz__MCard__GetErrorFname(void) asm("Tz__MCard__GetErrorFname");
void mcard_delete_current_file(void) asm("mcard_delete_current_file");
void mcard_read_entry(s32, s32, s32) asm("mcard_read_entry");
void mcard_make_current_file(s32) asm("mcard_make_current_file");
void Tz__MCard__ClrLocalInfo(void) asm("Tz__MCard__ClrLocalInfo");
s32 func_0028b8d0(s32) asm("func_0028b8d0");
s32 savedata_crc_equal(s32) asm("savedata_crc_equal");
void mcard_write_save_entry(s32, s32, s32) asm("mcard_write_save_entry");
void Tz__MCard__MakeIconsys(s32, s32) asm("Tz__MCard__MakeIconsys");
void Tz__MCard__CopySaveRam2DataBuff(s32) asm("Tz__MCard__CopySaveRam2DataBuff");
void func_00234570(s32, s32) asm("func_00234570");
s32 func_002348a8(s32, s32) asm("func_002348a8");
s32 YI__MCARD__GetFreeCluster(s32, s32) asm("YI__MCARD__GetFreeCluster");
void Tz__MCard__SetFreeSize(s32) asm("Tz__MCard__SetFreeSize");
void Tz__MCard__SetDataBuff2MCInfo(s32) asm("Tz__MCard__SetDataBuff2MCInfo");
void Tz__MCard__SetSizeFullInfo(void) asm("Tz__MCard__SetSizeFullInfo");
void store_globals_two_c(s32, s32) asm("store_globals_two_c");
void func_00242618(s32, s32) asm("func_00242618");
void func_002b4ee0(void) asm("func_002b4ee0");
void func_00287c00(s32) asm("func_00287c00");
void Tz__CmSLBase__SetupWarningConfirm(s32) asm("Tz__CmSLBase__SetupWarningConfirm");
void Tz__CmSLBase__SetWarningMess(s32, s32) asm("Tz__CmSLBase__SetWarningMess");
void func_00287bd0(s32, s32) asm("func_00287bd0");
// Runs the save flow for a game data slot each frame: waits for the card,
// makes the folder, writes the slot, updates the slot list message and
// handles errors.
/*TARGET 0025bd98*/
void Tz__CmSave__CtrlDataSave(void) asm("Tz__CmSave__CtrlDataSave");
void Tz__CmSave__CtrlDataSave(void) {
    s32 fail = 0;
    s32 id = func_00240ba0();
    u32 flags;
    if (func_00287cd0() == 2) {
        if (Tz__CmSLBase__isExistWarningWin() != 0) return;
        if (func_00287c10() == 1) {
            YI__MCARD__Sync(0);
            if (func_00233e60() == 0) return;
        }
        func_00287c30();
        func_00287d20(0);
        s32 next = func_00287bc0();
        if (next == 12 || next == 24) {
            Tz__CmSLBase__UpdateListMess(0);
            if (next == 24) cmsave_fade_out_sound();
            func_00287cc0(0);
        }
        return;
    }
    Tz__MCard__GetSystemMode();
    if (func_002b4ff8() == 0) return;
    if (func_00287cd0() == 0) func_00287cc0(1);
    switch (func_00287d30()) {
    case 30:
        if (YI__MCARD__Sync(0) == 0) {
            if (func_00234798() != 0) {
                fail = 1;
            } else {
                Tz__MCard__GetDirInfo(Tz__MCard__GetPos());
                func_00287d20(31);
            }
        }
        break;
    case 31:
        if (YI__MCARD__Sync(0) == 0) {
            if (func_00234758() != 0) {
                fail = 1;
            } else if (func_002349c8(id, 0) <= 0) {
                func_002414c0();
                func_00287d20(32);
            } else {
                func_00241450(0);
                func_00287d20(33);
            }
        }
        break;
    case 32:
        if (YI__MCARD__Sync(0) == 0) {
            if (YI__MCARD__GetResultMakeDir() != 0) {
                fail = 1;
            } else {
                Tz__MCard__MakeFname(Tz__MCard__GetPos());
                func_00241450(0);
                func_00287d20(33);
            }
        }
        break;
    case 33:
        if (YI__MCARD__Sync(0) == 0) {
            if (func_00234798() != 0) {
                fail = 1;
            } else {
                Tz__MCard__GetDirInfo(-4);
                func_00287d20(34);
            }
        }
        break;
    case 34:
        if (YI__MCARD__Sync(0) == 0) {
            if (func_00234758() != 0) {
                fail = 1;
            } else {
                Tz__MCard__UpdateLocalInfo();
                flags = Tz__MCard__ChkLocalInfo();
                if (flags & 0xff0) {
                    Tz__MCard__GetErrorFname();
                    mcard_delete_current_file();
                    func_00287d20(35);
                } else {
                    Tz__MCard__MakeFname(-2);
                    if (!(flags & 2)) {
                        mcard_make_current_file(0);
                        func_00287d20(37);
                    } else {
                        mcard_read_entry(1, 0, 0);
                        func_00287d20(36);
                    }
                }
            }
        }
        break;
    case 35:
        if (YI__MCARD__Sync(0) == 0) {
            if (YI__MCARD__GetResultDelete() != 0) {
                fail = 1;
            } else {
                Tz__MCard__ClrLocalInfo();
                if (Tz__MCard__GetErrorFname() < 0) {
                    flags = Tz__MCard__ChkLocalInfo();
                    Tz__MCard__MakeFname(-2);
                    if (!(flags & 2)) {
                        mcard_make_current_file(0);
                        func_00287d20(37);
                    } else {
                        mcard_read_entry(1, 0, 0);
                        func_00287d20(36);
                    }
                } else {
                    mcard_delete_current_file();
                }
            }
        }
        break;
    case 36:
        if (YI__MCARD__Sync(0) == 0) {
            if (YI__MCARD__GetResultRead() != 0) {
                fail = 1;
            } else if (savedata_crc_equal(func_0028b8d0(D_0035f674)) != 0) {
                Tz__MCard__MakeFname(-3);
                mcard_make_current_file(0);
                func_00287d20(39);
            } else {
                mcard_write_save_entry(1, 0, func_0028b8d0(D_0035f674));
                func_00287d20(38);
            }
        }
        break;
    case 37:
        if (YI__MCARD__Sync(0) == 0) {
            if (YI__MCARD__GetResultMakeFile() != 0) {
                fail = 1;
            } else {
                mcard_write_save_entry(1, 0, func_0028b8d0(D_0035f674));
                func_00287d20(38);
            }
        }
        break;
    case 38:
        if (YI__MCARD__Sync(0) == 0) {
            if (YI__MCARD__GetResultWrite() != 0) {
                fail = 1;
            } else {
                Tz__MCard__MakeFname(-3);
                flags = Tz__MCard__ChkLocalInfo();
                if (!(flags & 1)) {
                    mcard_make_current_file(0);
                    func_00287d20(39);
                } else {
                    Tz__MCard__MakeIconsys(0, Tz__MCard__GetPos());
                    mcard_write_save_entry(0, 0, 0);
                    func_00287d20(40);
                }
            }
        }
        break;
    case 39:
        if (YI__MCARD__Sync(0) == 0) {
            if (YI__MCARD__GetResultMakeFile() != 0) {
                fail = 1;
            } else {
                Tz__MCard__MakeIconsys(0, Tz__MCard__GetPos());
                mcard_write_save_entry(0, 0, 0);
                func_00287d20(40);
            }
        }
        break;
    case 40:
        if (YI__MCARD__Sync(0) == 0) {
            if (YI__MCARD__GetResultWrite() != 0) {
                fail = 1;
            } else {
                Tz__MCard__MakeFname(Tz__MCard__GetPos());
                Tz__MCard__CopySaveRam2DataBuff(0);
                flags = Tz__MCard__ChkLocalInfo();
                if (flags & 4) {
                    mcard_write_save_entry(2, 0, 0);
                    func_00287d20(42);
                } else {
                    mcard_make_current_file(0);
                    func_00287d20(41);
                }
            }
        }
        break;
    case 41:
        if (YI__MCARD__Sync(0) == 0) {
            if (YI__MCARD__GetResultMakeFile() != 0) {
                fail = 1;
            } else {
                mcard_write_save_entry(2, 0, 0);
                func_00287d20(42);
            }
        }
        break;
    case 42:
        if (YI__MCARD__Sync(0) == 0) {
            if (YI__MCARD__GetResultWrite() != 0) {
                fail = 1;
            } else {
                func_00234570(id, 0);
                func_00287d20(43);
            }
        }
        break;
    case 43:
        if (YI__MCARD__Sync(0) == 0) {
            id = func_00240ba0();
            if (func_002348a8(id, 0) == 3) {
                fail = 1;
            } else {
                Tz__MCard__SetFreeSize(YI__MCARD__GetFreeCluster(id, 0));
                Tz__MCard__SetDataBuff2MCInfo(-1);
                Tz__MCard__SetSizeFullInfo();
                store_globals_two_c(id, Tz__MCard__GetPos());
                func_00242618(12, 1);
                func_002b4ee0();
                func_00287c00(D_0035f0b2 != 0 ? 24 : 12);
                func_00287cc0(2);
                func_00287d20(0);
            }
        }
        break;
    }
    if (fail) {
        Tz__CmSLBase__SetupWarningConfirm(0);
        Tz__CmSLBase__SetWarningMess(0x8a8b, id);
        func_00287bd0(7, 0);
        func_00234570(id, 0);
        D_0035f0b0 = 0;
    }
}
}  // namespace n0025bd98

// 0025c3c0 (was src/anon/batch_w1708.cpp)
namespace n0025c3c0 {
extern u8 D_0035f0b0 asm("D_0035f0b0");
extern s32 mcard_mcsys asm("mcard_mcsys");
extern s32 D_0035f674 asm("D_0035f674");
s32 func_00240ba0(void) asm("func_00240ba0");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 Tz__CmSLBase__isExistWarningWin(void) asm("Tz__CmSLBase__isExistWarningWin");
s32 func_002b4ff8(void) asm("func_002b4ff8");
void func_00287c30(void) asm("func_00287c30");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_00287d30(void) asm("func_00287d30");
void Tz__MCard__GetSystemMode(void) asm("Tz__MCard__GetSystemMode");
s32 func_001058e8(void) asm("func_001058e8");
s32 func_001058d8(s32) asm("func_001058d8");
s32 Tz__McSys__isGameClearKH2(s32) asm("Tz__McSys__isGameClearKH2");
void Tz__McSys__SetGameClear(s32, s32) asm("Tz__McSys__SetGameClear");
s32 YI__MCARD__Sync(s32) asm("YI__MCARD__Sync");
s32 func_00234758(void) asm("func_00234758");
s32 func_00234798(void) asm("func_00234798");
s32 YI__MCARD__GetResultMakeDir(void) asm("YI__MCARD__GetResultMakeDir");
s32 YI__MCARD__GetResultMakeFile(void) asm("YI__MCARD__GetResultMakeFile");
s32 YI__MCARD__GetResultDelete(void) asm("YI__MCARD__GetResultDelete");
s32 YI__MCARD__GetResultRead(void) asm("YI__MCARD__GetResultRead");
s32 YI__MCARD__GetResultWrite(void) asm("YI__MCARD__GetResultWrite");
s32 func_002349c8(s32, s32) asm("func_002349c8");
s32 func_002348a8(s32, s32) asm("func_002348a8");
s32 YI__MCARD__GetFreeCluster(s32, s32) asm("YI__MCARD__GetFreeCluster");
void func_00234570(s32, s32) asm("func_00234570");
void func_00241450(s32) asm("func_00241450");
void func_00287d20(s32) asm("func_00287d20");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287c00(s32) asm("func_00287c00");
void func_002400f8(s32) asm("func_002400f8");
void Tz__CmSLBase__SetWarningMess(s32, s32) asm("Tz__CmSLBase__SetWarningMess");
void Tz__CmSLBase__SetupWarningConfirm(s32) asm("Tz__CmSLBase__SetupWarningConfirm");
s32 Tz__MCard__GetPos(void) asm("Tz__MCard__GetPos");
void Tz__MCard__GetDirInfo(s32) asm("Tz__MCard__GetDirInfo");
void Tz__MCard__MakeFname(s32) asm("Tz__MCard__MakeFname");
void Tz__MCard__MakeIconsys(s32, s32) asm("Tz__MCard__MakeIconsys");
void Tz__MCard__SetFreeSize(s32) asm("Tz__MCard__SetFreeSize");
void func_002414c0(void) asm("func_002414c0");
void Tz__MCard__UpdateLocalInfo(void) asm("Tz__MCard__UpdateLocalInfo");
u32 Tz__MCard__ChkLocalInfo(void) asm("Tz__MCard__ChkLocalInfo");
void Tz__MCard__ClrLocalInfo(void) asm("Tz__MCard__ClrLocalInfo");
s32 Tz__MCard__GetErrorFname(void) asm("Tz__MCard__GetErrorFname");
void mcard_delete_current_file(void) asm("mcard_delete_current_file");
void mcard_make_current_file(s32) asm("mcard_make_current_file");
void mcard_read_entry(s32, s32, s32) asm("mcard_read_entry");
void mcard_write_save_entry(s32, s32, s32) asm("mcard_write_save_entry");
s32 savedata_crc_equal(s32) asm("savedata_crc_equal");
s32 func_00241a48(void) asm("func_00241a48");
void Tz__MCard__SetFindSystem(void) asm("Tz__MCard__SetFindSystem");
s32 Tz__McSys__InitKH2(s32) asm("Tz__McSys__InitKH2");
void Tz__McSys__Update(s32) asm("Tz__McSys__Update");
s32 Tz__McSys__isEnableDataKH2(s32) asm("Tz__McSys__isEnableDataKH2");
void Tz__McSys__InitKH2_2(s32) asm("Tz__McSys__InitKH2_2");
s32 func_0028b8d0(s32) asm("func_0028b8d0");
s32 func_0028b8d8(s32) asm("func_0028b8d8");
// Runs the save flow for the system file each frame: checks the memory card,
// makes the save folder if needed, writes the file and shows errors
// (no card, full card, write failed). Also stores the game-clear flag.
/*TARGET 0025c3c0*/
void Tz__CmSave__CtrlSysSave(void) asm("Tz__CmSave__CtrlSysSave");
void Tz__CmSave__CtrlSysSave(void) {
    s32 fail = 0;
    s32 id = func_00240ba0();
    u32 flags;
    if (func_00287cd0() == 2) {
        if (Tz__CmSLBase__isExistWarningWin() != 0) return;
        func_00287c30();
        func_00287d20(0);
        if (func_00287bc0() != 0xf) return;
        func_00241450(1);
        func_00287bd0(0xf, 0);
        func_00287d20(0x1e);
        func_002400f8(0);
        func_00287cc0(0);
        return;
    }
    Tz__MCard__GetSystemMode();
    if (func_002b4ff8() == 0) return;
    if (func_00287cd0() == 0) {
        func_00287cc0(1);
        if (func_001058d8(func_001058e8()) != 0 && Tz__McSys__isGameClearKH2(mcard_mcsys) == 0) {
            Tz__McSys__SetGameClear(mcard_mcsys, 1);
        }
    }
    switch (func_00287d30()) {
    case 0x46:
        if (YI__MCARD__Sync(0) == 0) {
            if (func_00234798() != 0) {
                fail = 1;
            } else {
                Tz__MCard__GetDirInfo(Tz__MCard__GetPos());
                func_00287d20(0x47);
            }
        }
        break;
    case 0x47:
        if (YI__MCARD__Sync(0) == 0) {
            if (func_00234758() != 0) {
                fail = 1;
            } else if (func_002349c8(id, 0) <= 0) {
                func_002414c0();
                func_00287d20(0x48);
            } else {
                func_00241450(0);
                func_00287d20(0x49);
            }
        }
        break;
    case 0x48:
        if (YI__MCARD__Sync(0) == 0) {
            if (YI__MCARD__GetResultMakeDir() != 0) {
                fail = 1;
            } else {
                Tz__MCard__MakeFname(Tz__MCard__GetPos());
                func_00241450(0);
                func_00287d20(0x49);
            }
        }
        break;
    case 0x49:
        if (YI__MCARD__Sync(0) == 0) {
            if (func_00234798() != 0) {
                fail = 1;
            } else {
                Tz__MCard__GetDirInfo(-4);
                func_00287d20(0x4a);
            }
        }
        break;
    case 0x4a:
        if (YI__MCARD__Sync(0) == 0) {
            if (func_00234758() != 0) {
                fail = 1;
            } else {
                Tz__MCard__UpdateLocalInfo();
                flags = Tz__MCard__ChkLocalInfo();
                if (flags & 0xff0) {
                    Tz__MCard__GetErrorFname();
                    mcard_delete_current_file();
                    func_00287d20(0x4b);
                } else {
                    Tz__MCard__MakeFname(-2);
                    if (!(flags & 2)) {
                        mcard_make_current_file(0);
                        func_00287d20(0x4d);
                    } else {
                        mcard_read_entry(1, 0, 0);
                        func_00287d20(0x4c);
                    }
                }
            }
        }
        break;
    case 0x4b:
        if (YI__MCARD__Sync(0) == 0) {
            if (YI__MCARD__GetResultDelete() != 0) {
                fail = 1;
            } else {
                Tz__MCard__ClrLocalInfo();
                if (Tz__MCard__GetErrorFname() < 0) {
                    flags = Tz__MCard__ChkLocalInfo();
                    Tz__MCard__MakeFname(-2);
                    if (!(flags & 2)) {
                        mcard_make_current_file(0);
                        func_00287d20(0x4d);
                    } else {
                        mcard_read_entry(1, 0, 0);
                        func_00287d20(0x4c);
                    }
                } else {
                    mcard_delete_current_file();
                }
            }
        }
        break;
    case 0x4c:
        if (YI__MCARD__Sync(0) == 0) {
            if (YI__MCARD__GetResultRead() != 0) {
                fail = 1;
            } else if (savedata_crc_equal(func_0028b8d0(D_0035f674)) != 0) {
                Tz__MCard__MakeFname(-3);
                mcard_make_current_file(0);
                func_00287d20(0x4f);
            } else {
                mcard_write_save_entry(1, 0, func_0028b8d8(D_0035f674));
                func_00287d20(0x4e);
            }
        }
        break;
    case 0x4d:
        if (YI__MCARD__Sync(0) == 0) {
            if (YI__MCARD__GetResultMakeFile() != 0) {
                fail = 1;
            } else {
                mcard_write_save_entry(1, 0, func_0028b8d8(D_0035f674));
                func_00287d20(0x4e);
            }
        }
        break;
    case 0x4e:
        if (YI__MCARD__Sync(0) == 0) {
            if (YI__MCARD__GetResultWrite() != 0) {
                fail = 1;
            } else {
                Tz__MCard__MakeFname(-3);
                flags = Tz__MCard__ChkLocalInfo();
                bool no = !(flags & 1);
                if (no) {
                    mcard_make_current_file(0);
                    func_00287d20(0x4f);
                } else {
                    Tz__MCard__MakeIconsys(0, Tz__MCard__GetPos());
                    mcard_write_save_entry(0, 0, 0);
                    func_00287d20(0x50);
                }
            }
        }
        break;
    case 0x4f:
        if (YI__MCARD__Sync(0) == 0) {
            if (YI__MCARD__GetResultMakeFile() != 0) {
                fail = 1;
            } else {
                Tz__MCard__MakeIconsys(0, Tz__MCard__GetPos());
                mcard_write_save_entry(0, 0, 0);
                func_00287d20(0x50);
            }
        }
        break;
    case 0x50:
        if (YI__MCARD__Sync(0) == 0) {
            if (YI__MCARD__GetResultWrite() != 0) {
                fail = 1;
            } else {
                Tz__MCard__MakeFname(Tz__MCard__GetPos());
                flags = Tz__MCard__ChkLocalInfo();
                if (!(flags & 4)) {
                    mcard_make_current_file(0);
                    func_00287d20(0x51);
                } else if (flags & 2) {
                    bool no = !(flags & 1);
                    if (no) {
                        Tz__McSys__InitKH2_2(mcard_mcsys);
                        func_00287d20(0x53);
                    } else {
                        mcard_read_entry(2, 0, Tz__McSys__InitKH2(mcard_mcsys));
                        func_00287d20(0x52);
                    }
                } else {
                    Tz__McSys__InitKH2_2(mcard_mcsys);
                    func_00287d20(0x53);
                }
            }
        }
        break;
    case 0x51:
        if (YI__MCARD__Sync(0) == 0) {
            if (YI__MCARD__GetResultMakeFile() != 0) {
                fail = 1;
            } else {
                Tz__McSys__InitKH2_2(mcard_mcsys);
                func_00287d20(0x53);
            }
        }
        break;
    case 0x52:
        if (YI__MCARD__Sync(0) == 0) {
            if (YI__MCARD__GetResultRead() != 0) {
                fail = 1;
            } else if (Tz__McSys__isEnableDataKH2(mcard_mcsys) != 0) {
                func_00287d20(0x53);
            } else {
                Tz__McSys__InitKH2_2(mcard_mcsys);
                func_00287d20(0x53);
            }
        }
        break;
    case 0x53:
        Tz__McSys__Update(mcard_mcsys);
        mcard_write_save_entry(2, 0, Tz__McSys__InitKH2(mcard_mcsys));
        func_00287d20(0x54);
        break;
    case 0x54:
        if (YI__MCARD__Sync(0) == 0) {
            if (YI__MCARD__GetResultWrite() != 0) {
                fail = 1;
            } else {
                func_00234570(id, 0);
                func_00287d20(0x55);
            }
        }
        break;
    case 0x55:
        if (YI__MCARD__Sync(0) == 0) {
            id = func_00240ba0();
            if (func_002348a8(id, 0) == 3) {
                fail = 1;
            } else {
                Tz__MCard__SetFreeSize(YI__MCARD__GetFreeCluster(id, 0));
                if (func_00241a48() == 0) Tz__MCard__SetFindSystem();
                func_00287c00(0xf);
                func_00287d20(0);
                func_00287cc0(2);
            }
        }
        break;
    }
    if (fail) {
        Tz__CmSLBase__SetupWarningConfirm(0);
        Tz__CmSLBase__SetWarningMess(0x8a8b, id);
        func_00287bd0(7, 0);
        func_00234570(id, 0);
        D_0035f0b0 = 0;
        func_002400f8(0);
    }
}
}  // namespace n0025c3c0

// 0025ca78 (was src/anon/auto80_199_queue.cpp)
namespace n0025ca78 {
// Builds the save/load "yes/no" confirm selector, places it and updates the help message.
/*TARGET 0025ca78*/
u32 func_0025ca78(void) asm("_Z13func_0025ca78v");
u32 func_0025ca78(void) {
    Tz__CmComm__CreateConfirmSelector(cm_sl_confirm_sel, 30064, 0, 0, cm_sl_layout, 1, (u32)&D_00372e98);
    func_00288f48(cm_sl_confirm_sel, 128, 64, 0, 0);
    func_0028af28(cm_sl_confirm_sel, 64);
    func_00287cc0(0);
    return cmsave_update_help_mess();
}
}  // namespace n0025ca78

// 0025caf0 (was src/anon/batch_w292.cpp)
namespace n0025caf0 {
// 0x002add90: definition moved into src/anon/unit_002a99c8.cpp

extern s32 cm_sl_confirm_sel asm("cm_sl_confirm_sel");
s32 select_update_input(s32) asm("select_update_input");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_0028acc8(s32) asm("func_0028acc8");
s32 func_00289310(s32) asm("func_00289310");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void func_0028abe0(s32) asm("func_0028abe0");
void func_00287c30(void) asm("func_00287c30");
void cmsave_update_help_mess(void) asm("cmsave_update_help_mess");
s32 func_0028ae28(s32, s32) asm("func_0028ae28");
void func_0028ab20(s32) asm("func_0028ab20");
void func_00287cc0(s32) asm("func_00287cc0");
s32 Tz__MenuBase__PadSE(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void func_0028aa40(s32) asm("func_0028aa40");
void func_00287c00(s32) asm("func_00287c00");
void cmsave_start_fade_out(void) asm("cmsave_start_fade_out");
void func_00287bd0(s32, s32) asm("func_00287bd0");
// Control step of the save screen's world map save confirm window: reads the yes/no
// input and goes on or back.
/*TARGET 0025caf0*/
void Tz__CmSave__CtrlWMapConfirm(void) asm("Tz__CmSave__CtrlWMapConfirm");
void Tz__CmSave__CtrlWMapConfirm(void)
{
    s32 a = select_update_input(cm_sl_confirm_sel);
    s32 st = func_00287cd0();
    if (st == 2) {
        if (func_0028acc8(cm_sl_confirm_sel)) {
            if (a != -1 || func_00289310(cm_sl_confirm_sel)) {
                menu_pad_mask_add(0);
                func_0028abe0(cm_sl_confirm_sel);
            }
        } else {
            func_00287c30();
            cmsave_update_help_mess();
        }
        return;
    }
    if (a != -1 || func_00289310(cm_sl_confirm_sel)) {
        if (!func_0028ae28(cm_sl_confirm_sel, 0)) func_0028ab20(cm_sl_confirm_sel);
    }
    if (st == 0 && func_0028ae28(cm_sl_confirm_sel, 0)) func_00287cc0(1);
    if (func_00242848(Tz__MenuBase__PadSE(a, func_00289310(cm_sl_confirm_sel), 1, 0, 1))) return;
    switch (a) {
    case -1:
        break;
    case -2:
    case 0:
        func_0028aa40(cm_sl_confirm_sel);
        func_00287cc0(2);
        func_00287c00(0);
        break;
    case 1:
        cmsave_start_fade_out();
        func_00287bd0(23, 0);
        break;
    }
}
}  // namespace n0025caf0

// 0025ccc0 (was src/anon/batch_w10.cpp)
namespace n0025ccc0 {
void* func_0014aba8(void) asm("func_0014aba8");
void func_0014aa58(void*, s32, s32) asm("func_0014aa58");
void func_00287cc0(s32) asm("func_00287cc0");
/*TARGET 0025ccc0*/
void cmsave_start_fade_out(void) asm("cmsave_start_fade_out");
void cmsave_start_fade_out(void) {
    func_0014aa58(func_0014aba8(), 15, 0);
    func_00287cc0(0);
}
}  // namespace n0025ccc0

// 0025ccf0 (was src/anon/tiny_auto80_queue.cpp)
namespace n0025ccf0 {
void func_00103c80(...) asm("func_00103c80");
void func_002597f0(...) asm("func_002597f0");
void func_00287da0(...) asm("_ZN2Tz8MenuBase7SetExitEv");
u32 func_00287cc0(...) asm("func_00287cc0");
u32 func_0014aba8(...) asm("func_0014aba8");
// Save menu: when the screen has faded out, closes the menu and starts the map jump.
/*TARGET 0025ccf0*/
void cmsave_map_jump_when_faded() asm("_Z26cmsave_map_jump_when_fadedv");
void cmsave_map_jump_when_faded() {
    u32 v0 = func_0014aba8();
    u32 t7 = ((Obj_0014aba8*)v0)->v252;
    t7 ^= 4;
    if (t7 == 0) {
        func_00103c80(1);
        func_00287cc0(2);
        func_00287da0();
        func_002597f0();
    }
}
}  // namespace n0025ccf0

// 0025cd40 (was src/anon/batch_w19.cpp)
namespace n0025cd40 {
void* func_0014aba8(void) asm("func_0014aba8");
void func_0014aa58(void*, s32, s32) asm("func_0014aa58");
void sound_stream_fade(s32) asm("sound_stream_fade");
void func_00287cc0(s32) asm("func_00287cc0");
// Leaving the save screen: calls func_0014aa58 with 15 (probably a music fade), fades the sound
// stream with 60 and clears the menu state.
/*TARGET 0025cd40*/
void cmsave_fade_out_sound(void) asm("cmsave_fade_out_sound");
void cmsave_fade_out_sound(void) {
    func_0014aa58(func_0014aba8(), 15, 0);
    sound_stream_fade(60);
    func_00287cc0(0);
}
}  // namespace n0025cd40

// 0025cd78 (was src/anon/auto80_199_queue.cpp)
namespace n0025cd78 {
u32 func_002597f0(void) asm("_Z13func_002597f0v");
// When the fade has finished (fade state 4), shuts down the ending screen: stops the
// menu, frees its parts and the ending sound buffer.
/*TARGET 0025cd78*/
void func_0025cd78(void) asm("_Z13func_0025cd78v");
void func_0025cd78(void) {
    u32 v0 = func_0014aba8();
    u32 t7 = ((Obj_0014aba8*)v0)->v252;
    t7 = t7 ^ 4;

    s32 a0v = 3;
    if (t7 != 0) {
        return;
    }

    func_00103c80(a0v);
    func_00287cc0(2);
    func_00287da0();
    func_002597f0();
    func_00288658(-1, -1);
    Tz__Ending__SoundBufferFree();
}
}  // namespace n0025cd78

// 0025cde0 (was src/anon/batch_w1709.cpp)
namespace n0025cde0 {
struct W1709Layout;
struct W1709Select;
struct W1709LightCur { u8 pad[0x18c]; s32 item; };
extern W1709Select* cm_sl_list_sel asm("cm_sl_list_sel");
extern W1709Select* cm_sl_confirm_sel asm("cm_sl_confirm_sel");
extern W1709Layout* cm_sl_layout asm("cm_sl_layout");
extern W1709LightCur* cm_sl_light_cur asm("cm_sl_light_cur");
extern s32 cm_sl_lay_unit_seq asm("cm_sl_lay_unit_seq");
extern s32 cm_sl_lay_unit_image asm("cm_sl_lay_unit_image");
extern s32 D_0035f66c asm("D_0035f66c");
extern s32 cm_sl_time_draw asm("cm_sl_time_draw");
extern u16 D_00372ec0[] asm("D_00372ec0");
u32 mb_GetMode(void) asm("_ZN2Tz8MenuBase7GetModeEv");
s32 mb_GetNextMode(void) asm("_ZN2Tz8MenuBase11GetNextModeEv");
u32 ci_isPadHelpVisible(void) asm("_ZN2Tz6CmItem16isPadHelpVisibleEv");
s32 obj_isActive(W1709Layout*) asm("_Z22dk_obj2d_is_registeredjjjj");
s32 lay_getNum(W1709Layout*) asm("_ZN2Tz6Layout6getNumEv");
void lay_setNum(W1709Layout*, s32, s32) asm("_ZN2Tz6Layout6setNumEii");
s32 sel_isCreated(W1709Select*) asm("_ZN2Tz6Select9isCreatedEz");
s32 sel_isFadeOut(W1709Select*) asm("_ZN2Tz6Select9isFadeOutEv");
void sel_Start(W1709Select*) asm("_ZN2Tz6Select5StartEz");
s32 sel_GetCurrentItemPtr(W1709Select*) asm("_ZN2Tz6Select17GetCurrentItemPtrEv");
void cmsl_FadeOutWarningWin(void) asm("_ZN2Tz8CmSLBase17FadeOutWarningWinEv");
void cmsl_FadeOutList(void) asm("_ZN2Tz8CmSLBase11FadeOutListEv");
void sh_FadeOutAll(void) asm("_ZN2Tz7SelHist10FadeOutAllEv");
void lc_FadeOut(W1709LightCur*) asm("_ZN2Tz8LightCur7FadeOutEv");
void lc_Leave(W1709LightCur*) asm("_ZN2Tz8LightCur5LeaveEv");
s32 lc_isExist(W1709LightCur*) asm("_ZN2Tz8LightCur7isExistEv");
void help_Leave(void) asm("_ZN2Tz9CMenuHelp5LeaveEv");
void mc_DeleteAll(...) asm("_ZN2Tz10MenuCursor9DeleteAllEz");
s32 slr_GetState(void) asm("_ZN2Tz8Selector8GetStateEv");
void obj_process_field0(s32, s32) asm("obj_process_field0");
void obj_process_arg(s32, s32) asm("obj_process_arg");
void Tz__CmSLBase__DeleteSelectorItem(void) asm("Tz__CmSLBase__DeleteSelectorItem");
s32 Tz__MenuCursor__isExist(s32) asm("Tz__MenuCursor__isExist");
void record408_alloc_init(s32) asm("record408_alloc_init");
void Tz__MenuCursor__Create(s32, s32, s32, W1709Layout*, s32, s32) asm("Tz__MenuCursor__Create");
void Tz__MenuCursor__SetParent(s32, s32) asm("Tz__MenuCursor__SetParent");
void Tz__MenuCursor__SetType(s32, s32) asm("Tz__MenuCursor__SetType");
s32 get_table_entry(s32) asm("get_table_entry");
void Tz__LightCur__Create(W1709LightCur*, s32, s32, s32, W1709Layout*, u16*, s32) asm("Tz__LightCur__Create");
void Tz__LightCur__setParent(W1709LightCur*, s32) asm("Tz__LightCur__setParent");
void cmsave_update_list_cursor(W1709Select*, u32, s32) asm("cmsave_update_list_cursor");
static inline s32 W1709_UseSubCursor(W1709Select* sel) {
    if (sel != cm_sl_list_sel && sel_isCreated(cm_sl_list_sel)) return 1;
    return 0;
}
// Draws the save menu and handles its closing: fades out the warning window,
// slot list, help and other parts when the menu leaves.
/*TARGET 0025cde0*/
void Tz__CmSave__Draw(void) asm("Tz__CmSave__Draw");
void Tz__CmSave__Draw(void) {
    u32 mode = mb_GetMode();
    W1709Select* sel;
    s32 sub;

    if (ci_isPadHelpVisible()) {
        if (obj_isActive(cm_sl_layout)) {
            if (lay_getNum(cm_sl_layout) != 2) lay_setNum(cm_sl_layout, 2, -1);
        }
        if (sel_isCreated(cm_sl_list_sel) && !sel_isFadeOut(cm_sl_list_sel)) sel_Start(cm_sl_list_sel);
        if (sel_isCreated(cm_sl_confirm_sel) && !sel_isFadeOut(cm_sl_confirm_sel)) sel_Start(cm_sl_confirm_sel);
        cmsl_FadeOutWarningWin();
        cmsl_FadeOutList();
        sh_FadeOutAll();
        lc_FadeOut(cm_sl_light_cur);
        help_Leave();
        obj_process_field0(D_0035f66c, 1);
        obj_process_arg(cm_sl_time_draw, 1);
        mc_DeleteAll();
    }
    Tz__CmSLBase__DeleteSelectorItem();
    if (ci_isPadHelpVisible()) return;

    switch (mode) {
    case 0: case 1: case 12:
        sel = cm_sl_list_sel;
        break;
    default:
        sel = 0;
        break;
    case 5: case 7: case 8: case 10: case 13: case 19: case 22:
        sel = cm_sl_confirm_sel;
        break;
    }

    if (sel == 0) {
        if (mode == 15 || mode == 9 || mode == 20 || mode == 14) {
            if (!Tz__MenuCursor__isExist(1)) record408_alloc_init(1);
            if (!Tz__MenuCursor__isExist(0)) {
                Tz__MenuCursor__Create(0, 0, 0, cm_sl_layout, 12, 10);
                Tz__MenuCursor__SetParent(0, sel_GetCurrentItemPtr(cm_sl_list_sel));
                Tz__MenuCursor__SetType(0, 1);
            } else if (get_table_entry(0) != 1) {
                Tz__MenuCursor__SetType(0, 1);
            }
        } else {
            mc_DeleteAll();
        }
        lc_Leave(cm_sl_light_cur);
        return;
    }

    sub = W1709_UseSubCursor(sel);

    if (sel_isCreated(sel) && slr_GetState() == 1) {
        if (!Tz__MenuCursor__isExist(sub)) {
            Tz__MenuCursor__Create(sub, 0, 0, cm_sl_layout, 12, 10);
            Tz__MenuCursor__SetParent(sub, sel_GetCurrentItemPtr(sel));
            if (!lc_isExist(cm_sl_light_cur))
                Tz__LightCur__Create(cm_sl_light_cur, 0x7571, 0, 0, cm_sl_layout, D_00372ec0, 0);
            if (sub) {
                if (!Tz__MenuCursor__isExist(0)) {
                    Tz__MenuCursor__Create(0, cm_sl_lay_unit_image, cm_sl_lay_unit_seq, cm_sl_layout, 12, 10);
                    Tz__MenuCursor__SetParent(0, sel_GetCurrentItemPtr(cm_sl_list_sel));
                }
                Tz__MenuCursor__SetType(0, 1);
            }
            Tz__LightCur__setParent(cm_sl_light_cur, sel_GetCurrentItemPtr(sel));
        } else {
            if (get_table_entry(sub) == 1) Tz__MenuCursor__SetType(sub, 0);
            if (!lc_isExist(cm_sl_light_cur)) {
                Tz__LightCur__Create(cm_sl_light_cur, 0x7571, 0, 0, cm_sl_layout, D_00372ec0, 0);
                Tz__LightCur__setParent(cm_sl_light_cur, sel_GetCurrentItemPtr(sel));
            }
        }
    } else if (slr_GetState() == 2) {
        if ((mode == 13 || mode == 8) && mb_GetNextMode() != 12) {
            if (Tz__MenuCursor__isExist(sub)) record408_alloc_init(sub);
            if (lc_isExist(cm_sl_light_cur)) lc_FadeOut(cm_sl_light_cur);
        } else {
            if (Tz__MenuCursor__isExist(sub)) {
                record408_alloc_init(sub);
                if (sub) {
                    Tz__MenuCursor__SetType(0, 0);
                    Tz__LightCur__setParent(cm_sl_light_cur, sel_GetCurrentItemPtr(cm_sl_list_sel));
                } else {
                    lc_FadeOut(cm_sl_light_cur);
                }
            } else if (lc_isExist(cm_sl_light_cur)) {
                if (sub) {
                    Tz__LightCur__setParent(cm_sl_light_cur, sel_GetCurrentItemPtr(cm_sl_list_sel));
                } else {
                    lc_FadeOut(cm_sl_light_cur);
                }
            }
        }
        if (sub && sel_isFadeOut(cm_sl_list_sel) && Tz__MenuCursor__isExist(0)) {
            record408_alloc_init(0);
            lc_FadeOut(cm_sl_light_cur);
        }
    }

    if (sub && sel_isCreated(sel) && slr_GetState() == 0 && lc_isExist(cm_sl_light_cur)) {
        s32 item = cm_sl_light_cur->item;
        if (item != sel_GetCurrentItemPtr(sel))
            Tz__LightCur__setParent(cm_sl_light_cur, sel_GetCurrentItemPtr(sel));
    }

    switch (mode) {
    case 0: case 1: case 5: case 7: case 8: case 10: case 12: case 13: case 19:
        cmsave_update_list_cursor(sel, mode, sub);
        break;
    }
}
}  // namespace n0025cde0

// 0025d3c8 (was src/anon/batch_w1598.cpp)
namespace n0025d3c8 {
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_00289310(u32) asm("func_00289310");
void func_002890e0(u32, s32, s32, s32, s32) asm("func_002890e0");
u32 func_002891e8(u32) asm("func_002891e8");
void Tz__Select__SetSeqNum(u32, u32, s32, s32, s32, s32, s32) asm("Tz__Select__SetSeqNum");
s32 func_00289358(u32) asm("func_00289358");
void Tz__CmSLBase__UpdateListMess(s32) asm("Tz__CmSLBase__UpdateListMess");
s32 Tz__MenuCursor__isExist(u32) asm("Tz__MenuCursor__isExist");
u32 func_002891d0(u32) asm("func_002891d0");
void Tz__MenuCursor__SetParent(u32, u32) asm("Tz__MenuCursor__SetParent");
s32 func_0028d6e8(u32) asm("func_0028d6e8");
void Tz__LightCur__setParent(u32, u32) asm("Tz__LightCur__setParent");
void cmsave_update_help_mess(void) asm("cmsave_update_help_mess");
extern u32 cm_sl_light_cur asm("cm_sl_light_cur");
// Save menu: updates the slot list cursor and the message of the selected slot.
/*TARGET 0025d3c8*/
void cmsave_update_list_cursor(u32 a0, s32 a1, u32 a2) asm("cmsave_update_list_cursor");
void cmsave_update_list_cursor(u32 a0, s32 a1, u32 a2) {
    if (func_00287cd0() != 1) return;
    if (!func_00289310(a0)) return;
    func_002890e0(a0, 1, 2, 0, -1);
    Tz__Select__SetSeqNum(a0, func_002891e8(a0), 1, 1, 2, 0, -1);
    if (a1 == 12 && func_00289358(a0)) Tz__CmSLBase__UpdateListMess(0);
    if (Tz__MenuCursor__isExist(a2)) Tz__MenuCursor__SetParent(a2, func_002891d0(a0));
    if (func_0028d6e8(cm_sl_light_cur)) Tz__LightCur__setParent(cm_sl_light_cur, func_002891d0(a0));
    cmsave_update_help_mess();
}
}  // namespace n0025d3c8

// 0025d4e8 (was src/anon/auto80_199_queue.cpp)
namespace n0025d4e8 {
// Hides the save menu windows: the main window, the munny and play time displays and the
// history list.
/*TARGET 0025d4e8*/
void cmsave_leave_windows(void) asm("_Z20cmsave_leave_windowsv");
void cmsave_leave_windows(void) {
    if (dk_obj2d_is_registered(D_0035f668) != 0) {
        Obj0025d4e8* obj = (Obj0025d4e8*)D_0035f668;
        obj->vtbl->fn20(obj);
    }

    if (munnydraw_is_exist(D_0035f66c) != 0) {
        munnydraw_leave_parts(D_0035f66c);
    }

    if (timedraw_is_exist(cm_sl_time_draw) != 0) {
        timedraw_leave_parts(cm_sl_time_draw);
    }

    Tz__SelHist__LeaveAll();
}
}  // namespace n0025d4e8

// 0025d560 (was src/anon/batch_w1594.cpp)
namespace n0025d560 {
u32 func_00287bc0(void) asm("func_00287bc0");
u32 func_0028b040(u32) asm("func_0028b040");
void hash_with_seed_choice(u32, u32, u32, u32) asm("hash_with_seed_choice");
u32 Tz__CMenuHelp__Create_2(u32, u32) asm("Tz__CMenuHelp__Create_2");
u32 func_00263a58(u32, u32) asm("func_00263a58");
u32 func_00263d28(void) asm("func_00263d28");
extern u32 cm_sl_list_sel asm("cm_sl_list_sel");
extern u32 cm_save_help_msg_buf asm("cm_save_help_msg_buf");
extern u16 cm_save_help_msg_table[] asm("cm_save_help_msg_table");
// Save/load menu: sets the help text for the current mode: the slot description in the
// slot list, fixed messages for modes 19 and 12, a formatted message for mode 1,
// otherwise clears it.
/*TARGET 0025d560*/
u32 cmsave_update_help_mess(void) asm("cmsave_update_help_mess");
u32 cmsave_update_help_mess(void) {
    u32 v0 = func_00287bc0();
    u32 id;
    if (v0 == 0) {
        v0 = func_0028b040(cm_sl_list_sel);
        return func_00263a58(cm_save_help_msg_table[v0], 1);
    }
    id = 0x8A82;
    if (v0 == 19) {
        return func_00263a58(id, 1);
    }
    if (v0 == 1) {
        u32 a3 = func_0028b040(cm_sl_list_sel);
        hash_with_seed_choice(cm_save_help_msg_buf, 512, 0xB85A, a3);
        return Tz__CMenuHelp__Create_2(cm_save_help_msg_buf, 1);
    }
    if (v0 == 12) {
        return func_00263a58(0x8AA1, 1);
    }
    return func_00263d28();
}
}  // namespace n0025d560

// 0025d620 (was src/anon/batch_w55.cpp)
namespace n0025d620 {
s32 func_00287bc0(void) asm("func_00287bc0");
s32 Tz__CampMenu__GetWorldMapType(void) asm("Tz__CampMenu__GetWorldMapType");
// Returns whether the save option can be picked in the current menu mode: always in
// modes 1 and 12, in mode 0 only if not on the world map (when `a` is set), never
// otherwise.
/*TARGET 0025d620*/
s32 Tz__CmSave__SelCheck(s32 a) asm("Tz__CmSave__SelCheck");
s32 Tz__CmSave__SelCheck(s32 a) {
    s32 r = 1;
    switch (func_00287bc0()) {
    case 0:
        if (a && Tz__CampMenu__GetWorldMapType()) r = 0;
        break;
    case 1:
    case 12:
        r = 1;
        break;
    default:
        r = 0;
        break;
    }
    return r;
}
}  // namespace n0025d620

// 0025d6a0 (was gap)
namespace n0025d6a0 {
extern u8 D_0035f070 asm("D_0035f070");
extern u8 D_0035f0b0 asm("D_0035f0b0");
extern u8 D_0035f0b1 asm("D_0035f0b1");
extern u8 D_0035f0b2 asm("D_0035f0b2");
extern u32 mcard_mcsys asm("mcard_mcsys");
extern u32 cm_sl_list_sel asm("cm_sl_list_sel");
extern u8 D_00372f20[] asm("D_00372f20");
extern u8 D_00372eb8[] asm("D_00372eb8");
void Tz__CmSLBase__InitLayUnit(s32, s32) asm("Tz__CmSLBase__InitLayUnit");
void Tz__CmSLBase__InitDummySeq(s32) asm("Tz__CmSLBase__InitDummySeq");
void Tz__CmSLBase__InitSeqNumTbl(void*) asm("Tz__CmSLBase__InitSeqNumTbl");
void Tz__CmComm__InitConfirmMess(void*) asm("Tz__CmComm__InitConfirmMess");
void Tz__CmSLBase__Init() asm("Tz__CmSLBase__Init");
void Tz__McSys__SetGameClear(u32, s32) asm("Tz__McSys__SetGameClear");
u8* func_00103eb0() asm("func_00103eb0");
void TASK_MANAGER__create_thread(u32, u32, u32, u32, u32) asm("TASK_MANAGER__create_thread");
void zero_global_byte_b() asm("zero_global_byte_b");
void func_002b47a0() asm("func_002b47a0");
s32 YS__CACHE_BUFF__IsFlushing() asm("YS__CACHE_BUFF__IsFlushing");
void func_00170888(u32) asm("func_00170888");
void Tz__CMData__FreeDataIdx(s32) asm("Tz__CMData__FreeDataIdx");
void Tz__CmComm__DataLoad(s32) asm("Tz__CmComm__DataLoad");
void Tz__CmComm__DataLoadWait(s32, u32) asm("Tz__CmComm__DataLoadWait");
void func_002b63a8() asm("_ZN2Tz8CmSLBase11SetLeadDataEv");
void softreset_task_request_stop() asm("softreset_task_request_stop");
void func_00102448(u32, s32) asm("func_00102448");
void Tz__CmSave__Setup() asm("Tz__CmSave__Setup");
void func_00242618(s32, s32) asm("func_00242618");
void YI__IMAGE_CACHE__Clear() asm("YI__IMAGE_CACHE__Clear");
void YI__MCARD__Control() asm("YI__MCARD__Control");
s32 Tz__CmSave__Control() asm("Tz__CmSave__Control");
void Tz__CmSave__Draw() asm("Tz__CmSave__Draw");
void menu_data_block1_ensure_loaded(u32) asm("menu_data_block1_ensure_loaded");
void YI__MCARD__Sync(s32) asm("YI__MCARD__Sync");
s32 func_00233e60() asm("func_00233e60");
void Tz__CmLoad__Setup() asm("Tz__CmLoad__Setup");
s32 Tz__CmLoad__Control() asm("Tz__CmLoad__Control");
void Tz__CmLoad__Draw() asm("Tz__CmLoad__Draw");
s64 func_00287bc0_l() asm("func_00287bc0");
s32 func_0028b040(u32) asm("func_0028b040");
E32* func_00241f10() asm("func_00241f10");
void func_002598b8(u32) asm("func_002598b8");
void func_0025d7f8(u32) asm("func_0025d7f8");

void func_0025d6a0() asm("func_0025d6a0");
void func_0025d6a0() { D_0035f0b1 = 0; }

}  // namespace n0025d6a0

// 0025d6b0 (was src/anon/auto80_199_queue.cpp)
namespace n0025d6b0 {
// Opens the save screen: sets its layouts, animation table and confirmation messages,
// then starts its menu thread.
/*TARGET 0025d6b0*/
u32 Tz__CmSave__Init(void) asm("_Z16Tz__CmSave__Initv");
u32 Tz__CmSave__Init(void) {
    Tz__CmSLBase__InitLayUnit(0, 0);  // store_globals_two_b
    Tz__CmSLBase__InitDummySeq(19);  // store_global_word_b
    Tz__CmSLBase__InitSeqNumTbl((u32)&cm_save_seq_num_table);  // store_global_word
    Tz__CmComm__InitConfirmMess((u32)&cm_save_confirm_mess);
    Tz__CmSLBase__Init();

    D_0035f0b3 = 1;
    D_0035f0b4 = 0;

    u32* v0 = (u32*)func_00103eb0();
    return TASK_MANAGER__create_thread(v0[1], 0, 2000, (u32)&func_0025d7f8, 4096);
}
}  // namespace n0025d6b0

// 0025d728 (was src/anon/tiny_jal_tail_wrappers.cpp)
namespace n0025d728 {
u32 zero_global_byte_b() asm("_Z18zero_global_byte_bv");
u32 func_002b47a0() asm("_Z13func_002b47a0v");
/*TARGET 0025d728*/
u32 Tz__CmSave__Exit(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z16Tz__CmSave__Exitjjjj");
u32 Tz__CmSave__Exit(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = zero_global_byte_b();  // zero_global_byte_b
    return func_002b47a0();
}
}  // namespace n0025d728

// 0025d748 (was src/anon/auto80_199_queue.cpp)
namespace n0025d748 {
// Closes the save/load menu windows: removes the layout and both selections, the warning
// window, the light cursor and the selector items. Returns the last call's result.
/*TARGET 0025d748*/
u32 cmsave_destroy_windows(void) asm("_Z22cmsave_destroy_windowsv");
u32 cmsave_destroy_windows(void) {
    if (dk_obj2d_is_registered((void*)cm_sl_layout) != 0) {
        u32 t7 = cm_sl_layout;
        u32 t6 = *(u32*)t7;
        ((void (*)(u32))(((Ta80Vtbl*)t6)->slot_14))(t7);
    }

    if (func_0028acc8(cm_sl_list_sel) != 0) {
        func_0028abe0(cm_sl_list_sel);
    }

    if (func_0028acc8(cm_sl_confirm_sel) != 0) {
        func_0028abe0(cm_sl_confirm_sel);
    }

    global_obj_teardown();
    Tz__CmSLBase__LeaveWarningWin();
    func_0028f7e8(-1);
    func_0028d620(cm_sl_light_cur);
    func_00263d28();
    func_0028ce38();
    return Tz__CmSLBase__DeleteSelectorItem();
}
}  // namespace n0025d748

// 0025d7f8 (was gap)
namespace n0025d7f8 {
extern u8 D_0035f070 asm("D_0035f070");
extern u8 D_0035f0b0 asm("D_0035f0b0");
extern u8 D_0035f0b1 asm("D_0035f0b1");
extern u8 D_0035f0b2 asm("D_0035f0b2");
extern u32 mcard_mcsys asm("mcard_mcsys");
extern u32 cm_sl_list_sel asm("cm_sl_list_sel");
extern u8 D_00372f20[] asm("D_00372f20");
extern u8 D_00372eb8[] asm("D_00372eb8");
void Tz__CmSLBase__InitLayUnit(s32, s32) asm("Tz__CmSLBase__InitLayUnit");
void Tz__CmSLBase__InitDummySeq(s32) asm("Tz__CmSLBase__InitDummySeq");
void Tz__CmSLBase__InitSeqNumTbl(void*) asm("Tz__CmSLBase__InitSeqNumTbl");
void Tz__CmComm__InitConfirmMess(void*) asm("Tz__CmComm__InitConfirmMess");
void Tz__CmSLBase__Init() asm("Tz__CmSLBase__Init");
void Tz__McSys__SetGameClear(u32, s32) asm("Tz__McSys__SetGameClear");
u8* func_00103eb0() asm("func_00103eb0");
void TASK_MANAGER__create_thread(u32, u32, u32, u32, u32) asm("TASK_MANAGER__create_thread");
void zero_global_byte_b() asm("zero_global_byte_b");
void func_002b47a0() asm("func_002b47a0");
s32 YS__CACHE_BUFF__IsFlushing() asm("YS__CACHE_BUFF__IsFlushing");
void func_00170888(u32) asm("func_00170888");
void Tz__CMData__FreeDataIdx(s32) asm("Tz__CMData__FreeDataIdx");
void Tz__CmComm__DataLoad(s32) asm("Tz__CmComm__DataLoad");
void Tz__CmComm__DataLoadWait(s32, u32) asm("Tz__CmComm__DataLoadWait");
void func_002b63a8() asm("_ZN2Tz8CmSLBase11SetLeadDataEv");
void softreset_task_request_stop() asm("softreset_task_request_stop");
void func_00102448(u32, s32) asm("func_00102448");
void Tz__CmSave__Setup() asm("Tz__CmSave__Setup");
void func_00242618(s32, s32) asm("func_00242618");
void YI__IMAGE_CACHE__Clear() asm("YI__IMAGE_CACHE__Clear");
void YI__MCARD__Control() asm("YI__MCARD__Control");
s32 Tz__CmSave__Control() asm("Tz__CmSave__Control");
void Tz__CmSave__Draw() asm("Tz__CmSave__Draw");
void menu_data_block1_ensure_loaded(u32) asm("menu_data_block1_ensure_loaded");
void YI__MCARD__Sync(s32) asm("YI__MCARD__Sync");
s32 func_00233e60() asm("func_00233e60");
void Tz__CmLoad__Setup() asm("Tz__CmLoad__Setup");
s32 Tz__CmLoad__Control() asm("Tz__CmLoad__Control");
void Tz__CmLoad__Draw() asm("Tz__CmLoad__Draw");
s64 func_00287bc0_l() asm("func_00287bc0");
s32 func_0028b040(u32) asm("func_0028b040");
E32* func_00241f10() asm("func_00241f10");
void func_002598b8(u32) asm("func_002598b8");
void func_0025d7f8(u32) asm("func_0025d7f8");

// Background step of the save/load screen: waits for the cache flush, loads or frees the
// menu data and runs the memory card control.
void func_0025d7f8(u32 key) {
    if (YS__CACHE_BUFF__IsFlushing()) func_00170888(key);
    Tz__CMData__FreeDataIdx(1);
    Tz__CmComm__DataLoad(1);
    menu_data_block1_ensure_loaded(key);
    func_002b63a8();
    softreset_task_request_stop();
    for (;;) {
        YI__MCARD__Control();
        YI__MCARD__Sync(0);
        if (func_00233e60()) break;
        func_00102448(key, 0);
    }
    func_00102448(key, 1);
    Tz__CmLoad__Setup();
    func_00242618(11, 1);
    for (;;) {
        YI__IMAGE_CACHE__Clear();
        YI__MCARD__Control();
        if (Tz__CmLoad__Control()) break;
        Tz__CmLoad__Draw();
        func_00102448(key, 0);
    }
    for (;;) {
        YI__MCARD__Control();
        YI__MCARD__Sync(0);
        if (func_00233e60()) break;
        func_00102448(key, 0);
    }
}

}  // namespace n0025d7f8

// 0025d918 (was src/anon/batch_w90.cpp)
namespace n0025d918 {
// 0025d918: create the menu object and set up its layers.
u8* menu_alloc_caller(u32) asm("menu_alloc_caller");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(void*) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
// obj_ctor_36eac8
void YI__LAYOUT__LAYOUT(void*) asm("YI__LAYOUT__LAYOUT");
// obj_ctor_36eae8
s32 func_0023f948(void*, s32) asm("func_0023f948");
void Tz__MenuUtil__CreateLay(void*, s32, s32, s32, s32, s32, s32, s32, s32) asm("Tz__MenuUtil__CreateLay");
void Tz__Layout__SetImageCache(void*) asm("Tz__Layout__SetImageCache");
void Tz__SelHist__Init(s32, s32, void*, void*, void*) asm("Tz__SelHist__Init");
void Tz__CMenuHelp__Init(s32, s32, void*, void*, void*) asm("Tz__CMenuHelp__Init");
// store_globals_and_init
void Tz__MenuCommon__GetLastAccessSlot(u32*) asm("Tz__MenuCommon__GetLastAccessSlot");
// store_global_test_result
void func_00240b90(u32) asm("func_00240b90");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
void cmload_setup_confirm(void) asm("cmload_setup_confirm");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern u8* cm_sl_layout asm("cm_sl_layout");
extern void* D_0035f674 asm("D_0035f674");
extern u8 D_00373100[] asm("D_00373100");
extern u8 D_00373108[] asm("D_00373108");
extern u8 D_00373130[] asm("D_00373130");
extern u8 D_00373138[] asm("D_00373138");
// Sets up the Load menu: creates its layout, the selection history and help text,
// selects the last used memory card slot, sets the start mode and builds the confirm
// window.
/*TARGET 0025d918*/
void Tz__CmLoad__Setup(void) asm("Tz__CmLoad__Setup");
void Tz__CmLoad__Setup(void)
{
    u8* o = menu_alloc_caller(160);
    ((TzLayout*)o)->flags = 0;
    *(void**)o = tz_layout_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(o + 24);  // obj_ctor_36eac8
    YI__LAYOUT__LAYOUT(o + 48);  // obj_ctor_36eae8
    cm_sl_layout = o;
    s32 v = func_0023f948(D_0035f674, 1);
    Tz__MenuUtil__CreateLay(cm_sl_layout, 30039, 0, 0, 0, 1, v, 0, 0);
    Tz__Layout__SetImageCache(cm_sl_layout);
    Tz__SelHist__Init(0, 0, cm_sl_layout, D_00373108, D_00373130);
    Tz__CMenuHelp__Init(0, 0, cm_sl_layout, D_00373100, D_00373138);  // store_globals_and_init
    u32 tmp;
    Tz__MenuCommon__GetLastAccessSlot(&tmp);  // store_global_test_result
    func_00240b90(tmp);
    func_00287bd0(1, 0);
    func_00287cc0(0);
    cmload_setup_confirm();
}
}  // namespace n0025d918

