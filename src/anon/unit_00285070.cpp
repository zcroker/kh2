/*
 * System overview: the ending info screen (Tz::Ending).
 * What it does in the game: CtrlInfo waits for the window, fades out and stops the streamed sound;
 *   Draw creates the menu cursor and light cursor and attaches them to their parent.
 * Connections: Tz::MenuCursor, Tz::LightCur, Tz::Select, ending_layout and sound_stream_fade.
 */
// Linked unit 0x00285070-0x002853b8 (one namespace per old matched source; class methods in their own namespace).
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
#include "../tozawa/cmenu_newflg.hpp"
#include "../tozawa/cmenu_slbase.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/cmenu_selector.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../tz/ui_accessors.hpp"
#include "../tozawa/cmenu_item.hpp"

// 00285070 (was src/anon/batch_w1583_g.cpp)
namespace n00285070 {
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 Tz__Ending__isExistWin(void) asm("Tz__Ending__isExistWin");
s32 func_00287c10(void) asm("func_00287c10");
void func_00287da0(void) asm("func_00287da0");
void func_00288658(s32, s32) asm("func_00288658");
void Tz__MenuBasic__StartFade(void (*)(void)) asm("Tz__MenuBasic__StartFade");
void Tz__Ending__LeaveAll(void) asm("Tz__Ending__LeaveAll");
void func_00103c80(s32) asm("func_00103c80");
s32 func_0014aba8(void) asm("func_0014aba8");
void func_0014aa58(s32, s32, s32) asm("func_0014aa58");
void sound_stream_fade(s32) asm("sound_stream_fade");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
s32 Tz__Ending__SelCtrl(void) asm("Tz__Ending__SelCtrl");
s32 func_0028ae28(s32, s32) asm("func_0028ae28");
void func_00287c00(s32) asm("func_00287c00");
void Tz__Ending__FadeOutWin(void) asm("Tz__Ending__FadeOutWin");
extern s32 D_0035f2d4 asm("D_0035f2d4");
extern s32 ending_sel asm("ending_sel");
// Control step of the ending info screen: waits for the window, fades out and stops the
// streamed sound.
/*TARGET 00285070*/
void Tz__Ending__CtrlInfo(void) asm("Tz__Ending__CtrlInfo");
void Tz__Ending__CtrlInfo(void) {
    s32 s2 = func_00287bc0();
    s32 s0 = func_00287cd0();
    if (s0 == 2) {
        if (Tz__Ending__isExistWin()) return;
        if (func_00287c10()) {
            func_00287da0();
            if (s2 == 1) {
                func_00288658(4, 10);
                Tz__MenuBasic__StartFade(Tz__Ending__LeaveAll);
                D_0035f2d4 = s2;
            } else {
                func_00103c80(3);
                func_0014aa58(func_0014aba8(), 0xF, 0);
                sound_stream_fade(0x3C);
                D_0035f2d4 = s0;
            }
        }
        func_00287bd0(0, 0);
        func_00287cc0(1);
    } else {
        s32 s1 = Tz__Ending__SelCtrl();
        if (func_0028ae28(ending_sel, 0) && s0 != 1) func_00287cc0(1);
        if (s1 == -1) return;
        if (s1 == 1) func_00287c00(3);
        else if (s2 == 1) func_00287c00(3);
        else func_00287c00(0);
        Tz__Ending__FadeOutWin();
        func_00287cc0(2);
    }
}
}  // namespace n00285070

// 002851e0 (was src/anon/batch_w1583_g.cpp)
namespace n002851e0 {
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_00287cd0(void) asm("func_00287cd0");
extern s32 ending_sel asm("ending_sel");
s32 Tz__MenuCursor__isExist(s32) asm("Tz__MenuCursor__isExist");
void Tz__MenuCursor__Create(s32, s32, s32, s32, s32, s32) asm("Tz__MenuCursor__Create");
s32 func_002891d0(s32) asm("func_002891d0");
void Tz__MenuCursor__SetParent(s32, s32) asm("Tz__MenuCursor__SetParent");
s32 func_0028d6e8(s32) asm("func_0028d6e8");
void Tz__LightCur__Create(s32, s32, s32, s32, s32, void*, s32) asm("Tz__LightCur__Create");
void Tz__LightCur__setParent(s32, s32) asm("Tz__LightCur__setParent");
s32 func_00289310(s32) asm("func_00289310");
s32 func_002891e8(s32) asm("func_002891e8");
void func_002890e0(s32, s32, s32, s32, s32) asm("func_002890e0");
void Tz__Select__SetSeqNum(s32, s32, s32, s32, s32, s32, s32) asm("Tz__Select__SetSeqNum");
void func_0028ce38(void) asm("func_0028ce38");
void func_0028d5d0(s32) asm("func_0028d5d0");
extern s32 ending_layout asm("ending_layout");
extern s32 D_0035f2e0 asm("D_0035f2e0");
extern u8 D_00374380[] asm("D_00374380");
// Draws the ending screen: creates the menu cursor and light cursor and attaches them to
// their parent.
/*TARGET 002851e0*/
void Tz__Ending__Draw(void) asm("Tz__Ending__Draw");
void Tz__Ending__Draw(void) {
    s32 a = func_00287bc0();
    s32 st = func_00287cd0();
    if ((u32)(a - 1) >= 2) return;
    if (st == 1) {
        if (!Tz__MenuCursor__isExist(0)) {
            Tz__MenuCursor__Create(0, 0, 0, ending_layout, 8, 8);
            Tz__MenuCursor__SetParent(0, func_002891d0(ending_sel));
            if (!func_0028d6e8(D_0035f2e0)) {
                Tz__LightCur__Create(D_0035f2e0, 0x754A, 0, 0, ending_layout, D_00374380, 0);
                Tz__LightCur__setParent(D_0035f2e0, func_002891d0(ending_sel));
            }
        }
        if (func_00289310(ending_sel)) {
            s32 n = func_002891e8(ending_sel);
            func_002890e0(ending_sel, 1, 2, 0, -1);
            Tz__Select__SetSeqNum(ending_sel, n, 1, 1, 2, 0, -1);
            if (Tz__MenuCursor__isExist(0)) Tz__MenuCursor__SetParent(0, func_002891d0(ending_sel));
            if (func_0028d6e8(D_0035f2e0)) Tz__LightCur__setParent(D_0035f2e0, func_002891d0(ending_sel));
        }
    } else if (st == 2) {
        if (Tz__MenuCursor__isExist(0)) {
            func_0028ce38();
            func_0028d5d0(D_0035f2e0);
        }
    }
}
}  // namespace n002851e0

