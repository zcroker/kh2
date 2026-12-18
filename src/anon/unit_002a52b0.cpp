/*
 * System overview: control of the Jiminy's Journal battle records list (Tz::JmBattle::CtrlTop).
 * What it does in the game: each frame moves the cursor, opens a record or goes back to the parent
 *   page.
 * Connections: Tz::Jiminy, Tz::JmCollection, Tz::SelHist, jiminy_list_sel and menu_pad_mask_add;
 *   the page setup is in unit_002a4e38.cpp.
 */
// Linked unit 0x002a52b0-0x002a5590.
#include "../common/types.h"

// 002a52b0 (was src/anon/batch_w120.cpp)
namespace n002a52b0 {
// 00180f28: moved to src/yasui/libys/progress.cpp


extern u32 jiminy_list_sel asm("jiminy_list_sel");
s32 select_update_input(u32) asm("select_update_input");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_00287bc0(void) asm("func_00287bc0");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
s32 func_00292630(void) asm("func_00292630");
void func_00287c30(void) asm("func_00287c30");
void func_0028af18(u32, s32) asm("func_0028af18");
s32 func_00276358(void) asm("func_00276358");
void Tz__Jiminy__SetParentSeqNum(s32, s32) asm("Tz__Jiminy__SetParentSeqNum");
void Tz__Jiminy__LoadData(s32) asm("Tz__Jiminy__LoadData");
// state_dispatch_0_1_2
void func_002925c0(void) asm("func_002925c0");
void Tz__JmCollection__Setup(void) asm("Tz__JmCollection__Setup");
s32 func_00289310(u32) asm("func_00289310");
s32 state_is_150(void) asm("state_is_150");
// state_is_150
void Tz__Jiminy__SetLoopMainFrame(void) asm("Tz__Jiminy__SetLoopMainFrame");
void func_00287c90(s32) asm("func_00287c90");
s32 Tz__MenuBase__PadSE(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void func_00287da0(void) asm("func_00287da0");
s32 func_00288040(void) asm("func_00288040");
void global_zero_4dwords(void) asm("global_zero_4dwords");
// global_zero_4dwords
void Tz__SelHist__FadeOut(s32) asm("Tz__SelHist__FadeOut");
void Tz__Jiminy__FadeOutHelp(void) asm("Tz__Jiminy__FadeOutHelp");
void func_00287c00(s32) asm("func_00287c00");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_002891e8(u32) asm("func_002891e8");
s32 func_0028b038(u32) asm("func_0028b038");
void func_002765e8(s32, s32, s32) asm("func_002765e8");
// 0x0026c470: definition moved into src/anon/unit_0026c450.cpp


s32 jiminy_battle_records_is_exist_stub(void) asm("jiminy_battle_records_is_exist_stub");
void func_002a67a8(void) asm("func_002a67a8");
void func_002a4df8(void) asm("func_002a4df8");
void func_002766b0(s32) asm("func_002766b0");
void Tz__JmBattle__SetupInfo(void) asm("Tz__JmBattle__SetupInfo");
void Tz__JmBattle__SelCheck(void) asm("Tz__JmBattle__SelCheck");
void Tz__JmBattle__FadeOutAll(void) asm("Tz__JmBattle__FadeOutAll");
// Per-frame control of the Journal battle records list: moves the cursor,
// opens a record or goes back to the parent page.
/*TARGET 002a52b0*/
void Tz__JmBattle__CtrlTop(void) asm("Tz__JmBattle__CtrlTop");
void Tz__JmBattle__CtrlTop(void)
{
    s32 sel = select_update_input(jiminy_list_sel);
    s32 st = func_00287cd0();
    func_00287bc0();
    if (st == 2) {
        if (jiminy_battle_records_is_exist_stub()) {
            if (sel != -1) {
                menu_pad_mask_add(0);
                func_002a67a8();
            }
            return;
        }
        if (func_00292630()) return;
        func_002a4df8();
        func_00287c30();
        s32 k = func_00287bc0();
        func_0028af18(jiminy_list_sel, 115);
        Tz__Jiminy__SetParentSeqNum(func_00276358(), 0);
        if (k == 13) {
            Tz__Jiminy__LoadData(13);  // state_dispatch_0_1_2
            func_002925c0();
            func_002766b0(0);
            Tz__JmCollection__Setup();
            return;
        }
        if (k == 38) Tz__JmBattle__SetupInfo();
        return;
    }
    if ((sel != -1 || func_00289310(jiminy_list_sel)) && !state_is_150()) {
        Tz__Jiminy__SetParentSeqNum(0, 2);
        Tz__Jiminy__SetLoopMainFrame();
    }
    if (st == 0 && state_is_150()) func_00287c90(1);  // state_is_150
    if (func_00242848(Tz__MenuBase__PadSE(sel, func_00289310(jiminy_list_sel), 1, (s32)Tz__JmBattle__SelCheck, 1)) == 0) {
        switch (sel) {
        case -1: break;
        case -4: {
            s32 a = func_00287bc0();
            s32 b = func_002891e8(jiminy_list_sel);
            func_002765e8(a, b, func_0028b038(jiminy_list_sel));
            func_00287da0();
            break;
        }
        case -2: {
            Tz__SelHist__FadeOut(0);  // record884_refresh_by_index
            Tz__JmBattle__FadeOutAll();
            Tz__Jiminy__FadeOutHelp();
            Tz__Jiminy__SetParentSeqNum(1, 1);
            func_00287c00(13);
            func_00287cc0(2);
            s32 a = func_00287bc0();
            s32 b = func_002891e8(jiminy_list_sel);
            func_002765e8(a, b, func_0028b038(jiminy_list_sel));
            break;
        }
        default: {
            Tz__JmBattle__FadeOutAll();
            Tz__Jiminy__FadeOutHelp();
            Tz__Jiminy__SetParentSeqNum(0, 1);
            func_00287c00(38);
            func_00287cc0(2);
            s32 a = func_00287bc0();
            s32 b = func_002891e8(jiminy_list_sel);
            func_002765e8(a, b, func_0028b038(jiminy_list_sel));
            break;
        }
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n002a52b0

