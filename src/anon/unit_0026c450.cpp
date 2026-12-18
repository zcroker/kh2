/*
 * System overview: the camp menu's Party page and the selector base.
 * What it does in the game: shows the party, lets the player swap members in and out (with a
 * confirm window and warnings) and shows member info; the selector creates and places its
 * sequences and objects; it also draws the boot-time memory card check selection.
 * Main classes: Tz::CmParty (Ctrl, Setup2ndSel/Ctrl2ndSel, CtrlInfo, MakeInOutMemberName,
 * UpdateTopSelActive, cmparty_swap_members); Tz::Selector (Init/SelInit/CreateSeq/CreateObj/
 * AdjustSeqPos/LeaveAll); Title::BootMcChk::SelDraw; Tz::CmCustom::Init/Exit.
 * Connections: Tz::ChgMember for loading the new member (unit_00292e60.cpp), the camp menu top
 * (unit_00254020.cpp).
 */
// Linked unit 0x0026c450-0x0026ee78 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include <stdarg.h>
#include "../tozawa/cmenu_equip.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/cmenu_party.hpp"
#include "../tozawa/cmenu_selector.hpp"
#include "../tozawa/cmenu_slbase.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../tz/ui_accessors.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../tozawa/cmenu_custom.hpp"
#include "unit_0026c450_structs.hpp"

// Globals reached by address (symbols for the shiftable build).
extern u32 SR_0035f0f8 asm("D_0035f0f8");
extern u32 SR_0035f12c asm("cm_custom_work");
extern u8 SR_0035f129 asm("D_0035f129");

// 0026c450 (was src/anon/batch_w5.cpp)
namespace n0026c450 {
u32 func_00287dc0(void) asm("func_00287dc0");
void Tz__MenuObj__DestroyObj(u32) asm("Tz__MenuObj__DestroyObj");
/*TARGET 0026c450*/
void cmparty_destroy_menu_obj(void) asm("cmparty_destroy_menu_obj");
void cmparty_destroy_menu_obj(void) {
    Tz__MenuObj__DestroyObj(func_00287dc0());
}
}  // namespace n0026c450

// 0026c470 (was src/anon/batch_w120.cpp)
namespace n0026c470 {
s32 select_update_input(u32) asm("select_update_input");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_00287bc0(void) asm("func_00287bc0");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void func_00287c30(void) asm("func_00287c30");
s32 func_00289310(u32) asm("func_00289310");
void func_00287c90(s32) asm("func_00287c90");
s32 Tz__MenuBase__PadSE(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void func_00287da0(void) asm("func_00287da0");
s32 func_00288040(void) asm("func_00288040");
void global_zero_4dwords(void) asm("global_zero_4dwords");
// global_zero_4dwords
void Tz__SelHist__FadeOut(s32) asm("Tz__SelHist__FadeOut");
void func_00287c00(s32) asm("func_00287c00");
void func_00287cc0(s32) asm("func_00287cc0");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u32 camp_menu_confirm_sel asm("camp_menu_confirm_sel");
extern u8 D_0035f0f0 asm("D_0035f0f0");
s32 func_002938e0(void) asm("func_002938e0");
s32 func_002938f0(void) asm("func_002938f0");
void Tz__CmParty__SetupPartyObj(void) asm("Tz__CmParty__SetupPartyObj");
s32 func_00287dc0(void) asm("func_00287dc0");
s32 Tz__CmParty__isExistList(void) asm("Tz__CmParty__isExistList");
s32 dk_obj2d_is_registered(s32) asm("dk_obj2d_is_registered");
s32 Tz__SelHist__isExist(s32) asm("Tz__SelHist__isExist");
void func_0026cc30(void) asm("func_0026cc30");
void func_0028b1e8(u32, s32) asm("func_0028b1e8");
void func_0028f7e8(s32) asm("func_0028f7e8");
void func_00257708(s32) asm("func_00257708");
void Tz__CmTop__SetupTop(void) asm("Tz__CmTop__SetupTop");
void cmparty_reset_cursor_if_changed(void) asm("cmparty_reset_cursor_if_changed");
s32 cmparty_is_base_seq_313(void) asm("cmparty_is_base_seq_313");
void cmparty_set_base_seq_313(void) asm("cmparty_set_base_seq_313");
void func_0028fa98(s32) asm("func_0028fa98");
s32 func_0028afa8(u32) asm("func_0028afa8");
void func_0026d960(void) asm("func_0026d960");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void Tz__CmParty__Setup2ndSel(void) asm("Tz__CmParty__Setup2ndSel");
void Tz__MenuObj__DestroyObj(s32) asm("Tz__MenuObj__DestroyObj");
void select_clear_items(u32) asm("select_clear_items");
void Tz__CMenuHelp__FadeOut(void) asm("Tz__CMenuHelp__FadeOut");
// sync_global_index_if_changed
void func_0026cb90(void) asm("func_0026cb90");
// Control loop of the camp menu Party page: moves through the members, swaps them in or
// out of the party and leaves the page on cancel.
/*TARGET 0026c470*/
void Tz__CmParty__Ctrl(void) asm("Tz__CmParty__Ctrl");
void Tz__CmParty__Ctrl(void)
{
    s32 sel = select_update_input(camp_menu_list_sel);
    s32 st = func_00287cd0();
    if (st != 2 && func_002938e0() && func_002938f0() && D_0035f0f0) Tz__CmParty__SetupPartyObj();
    if (func_00287bc0() != 20) return;
    s32 item = func_00287dc0();
    if (st == 2) {
        if (Tz__CmParty__isExistList() || dk_obj2d_is_registered(item) || Tz__SelHist__isExist(0)) {
            if (sel != -1 || func_00289310(camp_menu_list_sel)) {
                menu_pad_mask_add(0);
                func_0026cc30();
            }
            return;
        }
        func_0028b1e8(camp_menu_confirm_sel, 0);
        func_00287c30();
        func_0028f7e8(0);
        func_00257708(0);
        Tz__CmTop__SetupTop();
        cmparty_reset_cursor_if_changed();
        return;
    }
    if ((sel != -1 || func_00289310(camp_menu_list_sel)) && !cmparty_is_base_seq_313()) {
        cmparty_set_base_seq_313();
        func_0028fa98(-1);
    }
    if (st == 0 && cmparty_is_base_seq_313()) func_00287c90(1);
    s32 n = func_0028afa8(camp_menu_list_sel);
    if (func_00242848(Tz__MenuBase__PadSE(sel, func_00289310(camp_menu_list_sel), 1, (s32)func_0026d960, 1)) == 0) {
        switch (sel) {
        case -1: break;
        case -4:
            func_00287da0();
            if (func_002938e0() && !func_002938f0()) Tz__MenuObj__DestroyObj(item);
            break;
        case -2:
            select_clear_items(camp_menu_confirm_sel);
            Tz__CMenuHelp__FadeOut();  // sync_global_index_if_changed
            Tz__SelHist__FadeOut(0);  // record884_refresh_by_index
            func_0026cb90();
            func_00287cc0(2);
            func_00287c00(0);
            if (func_002938e0() && !func_002938f0()) Tz__MenuObj__DestroyObj(item);
            break;
        default:
            if (sel >= 0 && sel < n) {
                func_00287bd0(22, 0);
                Tz__CmParty__Setup2ndSel();
            }
            break;
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n0026c470

// 0026c760 (was src/anon/batch_wcx.cpp)
namespace n0026c760 {
s32 func_002891e8(u8*) asm("func_002891e8");
s32 func_002892f8(u8*) asm("func_002892f8");
extern u8* camp_menu_list_sel asm("camp_menu_list_sel");
extern u8* camp_menu_confirm_sel asm("camp_menu_confirm_sel");
u32 Tz__Select__GetSelectDisable(u8*) asm("Tz__Select__GetSelectDisable");
void func_0028b1b0(u8*, u32) asm("func_0028b1b0");
s32 test_bit_field32(u8*, s32) asm("test_bit_field32");
// test_bit_field32
void Tz__Select__SetCurrent(u8*, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void func_00287cc0(s32) asm("func_00287cc0");
void cmparty_update_help_mess(void) asm("cmparty_update_help_mess");
// Sets up the second selection on the party screen: disables the current member, moves
// the cursor to the next free slot and updates the help text.
/*TARGET 0026c760*/
void Tz__CmParty__Setup2ndSel(void) asm("Tz__CmParty__Setup2ndSel");
void Tz__CmParty__Setup2ndSel(void)
{
    s32 j = 1;
    s32 i = func_002891e8(camp_menu_list_sel);
    j = (j << i) | Tz__Select__GetSelectDisable(camp_menu_list_sel);
    func_0028b1b0(camp_menu_confirm_sel, j);
    j = i + 1;
    if (!(j < func_002892f8(camp_menu_confirm_sel)) || test_bit_field32(camp_menu_confirm_sel, j)) j = i - 1;
    Tz__Select__SetCurrent(camp_menu_confirm_sel, j, 0, -1, -1);
    func_00287cc0(0);
    cmparty_update_help_mess();
}
}  // namespace n0026c760

// 0026c818 (was src/anon/batch_w111.cpp)
namespace n0026c818 {
extern void* camp_menu_confirm_sel asm("camp_menu_confirm_sel");
extern u8 D_0035f0f0 asm("D_0035f0f0");
s32 select_update_input(void*) asm("select_update_input");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_002938e0(void) asm("func_002938e0");
s32 func_002938f0(void) asm("func_002938f0");
void Tz__CmParty__SetupPartyObj(void) asm("Tz__CmParty__SetupPartyObj");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
void cmparty_update_help_mess(void) asm("cmparty_update_help_mess");
void func_00287c90(s32) asm("func_00287c90");
s32 func_002892f8(void*) asm("func_002892f8");
s32 func_00289310(void*) asm("func_00289310");
s32 Tz__MenuBase__PadSE(s32, s32, s32, void (*)(void), s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void cmparty_swap_members(void) asm("cmparty_swap_members");
void func_00287da0(void) asm("func_00287da0");
s32 func_00287dc0(void) asm("func_00287dc0");
void Tz__MenuObj__DestroyObj(s32) asm("Tz__MenuObj__DestroyObj");
s32 func_00288040(void) asm("func_00288040");
void global_zero_4dwords(void) asm("global_zero_4dwords");
// global_zero_4dwords
void func_0026d960(void) asm("func_0026d960");
/*TARGET 0026c818*/
// Menu update for this list: close handling, cursor feedback and entry dispatch.
void Tz__CmParty__Ctrl2ndSel(void) asm("Tz__CmParty__Ctrl2ndSel");
// Menu update for this list: close handling, cursor feedback and entry dispatch.
void Tz__CmParty__Ctrl2ndSel(void)
{
    s32 sel = select_update_input(camp_menu_confirm_sel);
    s32 st = func_00287cd0();
    if (func_002938e0() && func_002938f0() && D_0035f0f0) Tz__CmParty__SetupPartyObj();
    if (st == 2) {
        func_00287bd0(20, 0);
        func_00287cc0(1);
        cmparty_update_help_mess();
        return;
    }
    if (st == 0) func_00287c90(1);
    s32 n = func_002892f8(camp_menu_confirm_sel);
    if (!func_00242848(Tz__MenuBase__PadSE(sel, func_00289310(camp_menu_confirm_sel), 1, func_0026d960, 1))) {
        switch (sel) {
        case -2:
            func_00287c90(1);
            break;
        case -4:
            func_00287da0();
            if (func_002938e0() && !func_002938f0()) Tz__MenuObj__DestroyObj(func_00287dc0());
            break;
        case -1:
            break;
        default:
            if (sel >= 0 && sel < n) {
                cmparty_swap_members();
                func_00287c90(1);
            }
            break;
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n0026c818

// 0026c9c8 (was src/anon/batch_w5.cpp)
namespace Tz { // method 0026c9c8
// namespace YS

extern "C" void Tz__CmParty__Setup(void) asm("Tz__CmParty__Setup");
void func_00257708(u32) asm("func_00257708");
void cmparty_setup_member_change_confirm(void) asm("cmparty_setup_member_change_confirm");
// Builds the party page: sets it up and makes the member change confirm window.
/*TARGET 0026c9c8*/
void Tz_CmParty_CreateInfo() asm("_ZN2Tz7CmParty10CreateInfoEv");
void Tz_CmParty_CreateInfo() {
    Tz__CmParty__Setup();
    func_00257708(0);
    cmparty_setup_member_change_confirm();
}
}  // Tz

// 0026c9f0 (was src/anon/batch_w446.cpp)
namespace n0026c9f0 {
extern s32 camp_menu_confirm_sel asm("camp_menu_confirm_sel");
s32 select_update_input(s32) asm("select_update_input");
s32 func_00287cd0(void) asm("func_00287cd0");
void Tz__CmParty__Ctrl(void) asm("Tz__CmParty__Ctrl");
s32 cmparty_is_exist_warning(void) asm("cmparty_is_exist_warning");
void func_00287c30(void) asm("func_00287c30");
void cmparty_setup_second_select(void) asm("cmparty_setup_second_select");
void func_0028af18(s32, s32) asm("func_0028af18");
s32 Tz__CmTop__isLoopWarningWin(s32) asm("Tz__CmTop__isLoopWarningWin");
void func_00287c90(s32) asm("func_00287c90");
s32 func_00289310(s32) asm("func_00289310");
s32 Tz__MenuBase__PadSE(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void cmparty_fade_out_warning_win(void) asm("cmparty_fade_out_warning_win");
void func_00287c00(s32) asm("func_00287c00");
// Handles the info window of the camp menu Party page: runs the control, the warning
// window and the second selection.
/*TARGET 0026c9f0*/
void Tz__CmParty__CtrlInfo(void) asm("Tz__CmParty__CtrlInfo");
void Tz__CmParty__CtrlInfo(void) {
    s32 a = select_update_input(camp_menu_confirm_sel);
    s32 b = func_00287cd0();
    Tz__CmParty__Ctrl();
    if (b == 2) {
        if (cmparty_is_exist_warning() == 0) {
            func_00287c30();
            cmparty_setup_second_select();
            func_0028af18(camp_menu_confirm_sel, 115);
        }
        return;
    }
    if (b == 0) {
        if (Tz__CmTop__isLoopWarningWin(1)) func_00287c90(1);
    }
    if (b != 1) return;
    if (func_00242848(Tz__MenuBase__PadSE(a, func_00289310(camp_menu_confirm_sel), 0, 0, 1))) return;
    if (a == -2) goto L;
    if (a < -1) return;
    if (a == -1) return;
    if (a != 0) return;
L:
        cmparty_fade_out_warning_win();
        func_00287c00(20);
        func_00287c90(1);
}
}  // namespace n0026c9f0

// 0026cb38 (was src/anon/auto80_199_queue.cpp)
namespace n0026cb38 {
// Sets the help text of the party menu by mode and how many members are in the list.
/*TARGET 0026cb38*/
u32 cmparty_update_help_mess() asm("_Z24cmparty_update_help_messv");
u32 cmparty_update_help_mess() {
    u32 a0 = 0x846C;
    if (func_00287bc0() == 20) {
        if ((s32)func_002892f8(camp_menu_list_sel) < 3) {
            a0 = D_00373838;
        } else {
            a0 = D_00373834;
        }
    }
    return func_00263a58(a0, 1);
}
}  // namespace n0026cb38

// 0026cb90 (was src/anon/auto80_199_queue.cpp)
namespace n0026cb90 {
// Party page (modes 20/22): fades out the list frame (sequence 314) and the list select,
// and clears the confirm select.
/*TARGET 0026cb90*/
void func_0026cb90() asm("_Z13func_0026cb90v");
void func_0026cb90() {
    u32 v = func_00287bc0();
    if (v == 20 || v == 22) {
        u32 h = func_00256b68(1);
        func_0028dac8(h, 314);

        if (func_0028acc8(camp_menu_list_sel) != 0) {
            if (func_0028acb8(camp_menu_list_sel) == 0) {
                func_0028aa40(camp_menu_list_sel);
            }
        }

        if (func_0028acc8(camp_menu_confirm_sel) != 0) {
            select_clear_items(camp_menu_confirm_sel);
        }
    }
}
}  // namespace n0026cb90

// 0026cc30 (was src/anon/batch_w1601.cpp)
namespace n0026cc30 {
// 0028f280: moved to src/anon/unit_0028f1e0.cpp

// ---- g1.cpp
typedef void (*VFn26cc30)(u8*);
#define VCALL26cc30(p) ((VFn26cc30)((DkSprite*)(p))->vt[5])(p)
extern u8* cm_party_work asm("cm_party_work");
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s32 camp_menu_confirm_sel asm("camp_menu_confirm_sel");
s32 func_00287bc0(void) asm("func_00287bc0");
u8* func_00256b68(s32) asm("func_00256b68");
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
void func_00139510(u8*) asm("func_00139510");
s32 func_0028acc8(s32) asm("func_0028acc8");
void func_0028abe0(s32) asm("func_0028abe0");
void select_clear_items(s32) asm("select_clear_items");
void cmparty_destroy_menu_obj(void) asm("cmparty_destroy_menu_obj");
void cmparty_reset_cursor_if_changed(void) asm("cmparty_reset_cursor_if_changed");
void Tz_CmParty_LeaveList_26cc30(void) asm("_ZN2Tz7CmParty9LeaveListEv");
// Party page leave (mode 20): hides the frame, member sprites and labels, closes the
// list and confirm selects, destroys the 3D models and resets the top cursor if the
// party changed.
/*TARGET 0026cc30*/
void Tz_CmParty_LeaveList_26cc30(void) asm("_ZN2Tz7CmParty9LeaveListEv");
void Tz_CmParty_LeaveList_26cc30(void)
{
    s32 i;
    if (func_00287bc0() == 20) {
        u8* o = func_00256b68(1);
        if (dk_obj2d_is_registered(o)) VCALL26cc30(o);
        if (dk_obj2d_is_registered(cm_party_work)) func_00139510(cm_party_work);
        for (i = 0; i < 4; i++) {
            if (dk_obj2d_is_registered(cm_party_work + i * 408 + 408)) VCALL26cc30(cm_party_work + i * 408 + 408);
        }
        for (i = 0; i < 4; i++) {
            if (dk_obj2d_is_registered(cm_party_work + i * 436 + 2040)) VCALL26cc30(cm_party_work + i * 436 + 2040);
        }
        if (func_0028acc8(camp_menu_list_sel)) func_0028abe0(camp_menu_list_sel);
        if (func_0028acc8(camp_menu_confirm_sel)) select_clear_items(camp_menu_confirm_sel);
        cmparty_destroy_menu_obj();
        cmparty_reset_cursor_if_changed();
    }
}
}  // namespace n0026cc30

// 0026cda0 (was src/anon/batch_w95.cpp)
namespace n0026cda0 {
struct Vq {
    f32 x, y, z, w;
    Vq& operator=(const Vq& s) {
        if (this != &s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&s) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline Vq operator*(const Vq& a, f32 s) {
    Vq r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(s) : "$8", "memory");
    return r;
}
struct MPartA { u8 d[408]; };
struct MPartB { u8 d[436]; };
struct MenuParts { MPartA a[5]; MPartB b[4]; };
extern MenuParts* cm_party_work asm("cm_party_work");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
u8* func_00256b68(u32) asm("func_00256b68");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_0028acc8(u32) asm("func_0028acc8");
/*TARGET 0026cda0*/
// Non-zero while any of the menu's animated parts is still busy.
s32 Tz__CmParty__isExistList(void) asm("Tz__CmParty__isExistList");
// Non-zero while any of the menu's animated parts is still busy.
s32 Tz__CmParty__isExistList(void) {
    s32 i;
    s32 busy = dk_obj2d_is_registered(func_00256b68(1));
    if (busy) return busy;
    busy = dk_obj2d_is_registered(cm_party_work) != 0;
    if (busy) return busy;
    for (i = 0; i < 4; i++) {
        if (dk_obj2d_is_registered(&cm_party_work->a[i + 1])) busy = 1;
    }
    if (busy) return busy;
    for (i = 0; i < 4; i++) {
        if (dk_obj2d_is_registered(&cm_party_work->b[i])) {
            busy = 1;
            break;
        }
    }
    if (busy) return busy;
    if (camp_menu_list_sel) busy = func_0028acc8(camp_menu_list_sel) != 0;
    return busy;
}
}  // namespace n0026cda0

// 0026ceb0 (was src/anon/batch_w3903_nsamam.cpp)
namespace n0026ceb0 {
struct Big26c;
struct Item26c { u8 p0[0x18]; u8 sub[0x198 - 0x18]; union { Big26c* b; s32 v; } f198; u8 p19c[0x1b0 - 0x19c]; s32 state; };
struct Big26c { u8 p0[0xee8]; Item26c items[5]; u8 a[0x80]; u8 b[0x80]; };
extern "C" Big26c* cm_party_work;
extern Big26c* D_f0f4b asm("cm_party_work");
extern u8* cm_top_seq asm("cm_top_seq");
extern s32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern s32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern s32 camp_menu_lay asm("camp_menu_lay");
extern const s16 D_00373848[] asm("D_00373848");
extern s32 D_0037383c asm("D_0037383c");
extern s32 D_00373840 asm("D_00373840");
extern s32 D_0035eeb8 asm("D_0035eeb8");
extern u16 D_00373858[] asm("D_00373858");
void Tz__CmTop__SetupWarningWin(s32, s32) asm("Tz__CmTop__SetupWarningWin");
void Tz__CmTop__SetupWarningConfirm(s32) asm("Tz__CmTop__SetupWarningConfirm");
s32 func_0023aa78(void*) asm("func_0023aa78");
void func_0028d980(Item26c*, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d980");
void func_00138c68(Item26c*, s32, s32) asm("func_00138c68");
void func_0028dcc0(Item26c*, void*) asm("func_0028dcc0");
void Tz__CmParty__MakeInOutMemberName(void) asm("Tz__CmParty__MakeInOutMemberName");
s32 YS__MESSAGE__Get(u32) asm("YS__MESSAGE__Get");
s32 func_00293bc0(void) asm("func_00293bc0");
s32 YS__MEMBER__is_fix(s32, s32) asm("YS__MEMBER__is_fix");
s32 func_001a8c10(s32, s32) asm("func_001a8c10");
s32 YS__SUMMON_TABLE__has_any(void) asm("YS__SUMMON_TABLE__has_any");
static inline void setState26c(Item26c* p) { p->state = 2; }
// Sets up the "change party members?" check window on the camp menu Party page, with the
// names of the members going in and out.
/*TARGET 0026ceb0*/
void cmparty_setup_member_change_confirm(void) asm("cmparty_setup_member_change_confirm");
void cmparty_setup_member_change_confirm(void)
{
    s32 i, j;
    s32 n;
    u8* o;
    Tz__CmTop__SetupWarningWin(0x846d, 1);
    Tz__CmTop__SetupWarningConfirm(0);
    o = cm_top_seq;
    n = func_0023aa78(o + 24);
    for (i = 0; i < 3; i++) {
        func_0028d980(&cm_party_work->items[i], 30023, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, D_00373848[i], -1, -1, 0);
        func_00138c68(&cm_party_work->items[i], 0, n);
        setState26c(&cm_party_work->items[i]);
        func_0028dcc0(&cm_party_work->items[i], o);
        n += func_0023aa78(cm_party_work->items[i].sub);
    }
    j = 0;
    i = 3;
    do {
        s32 a = D_0037383c, c = D_00373840; s32 v = i != 3 ? c : a;
        func_0028d980(&cm_party_work->items[i], 30023, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, D_00373848[i], -1, v, 0);
        func_0028dcc0(&cm_party_work->items[i], &cm_party_work->items[j]);
        setState26c(&cm_party_work->items[i]);
        i++; j++;
    } while (i < 5);
    Tz__CmParty__MakeInOutMemberName();
    cm_party_work->items[0].f198.b = (Big26c*)cm_party_work->a;
    cm_party_work->items[1].f198.b = (Big26c*)cm_party_work->b;
    if (D_0035eeb8 == 2) {
        Item26c* p = &cm_party_work->items[2];
        p->f198.v = YS__MESSAGE__Get(0xcc69);
    } else {
        s32 h = func_00293bc0();
        for (i = 0; i < 4; i++) {
            if (i && YS__MEMBER__is_fix(h, i)) {
                s32 k = func_001a8c10(h, i);
                u16 id = D_00373858[k];
                if (k == 15) id = YS__SUMMON_TABLE__has_any() ? 0xcc9f : id;
                Item26c* p = &D_f0f4b->items[2];
                p->f198.v = YS__MESSAGE__Get(id);
            }
        }
    }
}
}  // namespace n0026ceb0

// 0026d168 (was src/anon/tiny.cpp)
namespace n0026d168 {
void func_00257530(s32) asm("_Z13func_00257530i");
/*TARGET 0026d168*/
// 0x0025f698: definition moved into src/anon/unit_0025da20.cpp
void cmparty_fade_out_warning_win(BD_VALUE* bd) asm("_Z28cmparty_fade_out_warning_winP8BD_VALUE");
// 0x0025f698: definition moved into src/anon/unit_0025da20.cpp
void cmparty_fade_out_warning_win(BD_VALUE* bd) { func_00257530(1); }
}  // namespace n0026d168

// 0026d180 (was src/anon/batch_w51.cpp)
namespace n0026d180 {
s32 func_002576d0(void) asm("func_002576d0");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
extern u8* cm_party_work asm("cm_party_work");
// Returns nonzero when the party menu has a warning on screen (the base check or any of
// the five warning sprites).
/*TARGET 0026d180*/
s32 cmparty_is_exist_warning(void) asm("cmparty_is_exist_warning");
s32 cmparty_is_exist_warning(void) {
    s32 r = func_002576d0();
    if (!r) {
        for (s32 i = 0; i < 5; i++) {
            if (dk_obj2d_is_registered(cm_party_work + i * 436 + 3816)) {
                r = 1;
                break;
            }
        }
    }
    return r;
}
}  // namespace n0026d180

// 0026d208 (was src/anon/batch_w8022.c)
namespace n0026d208 {
/* 0026d208 */


extern s32 D_0035f0f8 asm("D_0035f0f8");
extern u8* cm_party_work asm("cm_party_work");
extern char D_00373828[] asm("D_00373828");
s32 func_00293bc0(void) asm("func_00293bc0");
u32 func_001a8c10(s32, s32) asm("func_001a8c10");
s32 YS__MEMBER__is_fix(s32, s32) asm("YS__MEMBER__is_fix");
void memset(void*, s32, s32) asm("memset");
char* YS__MESSAGE__Sprintf(char*, char*) asm("YS__MESSAGE__Sprintf");
s32 func_002595e8(char*, char*) asm("func_002595e8");
s32 func_00192b30(char*) asm("func_00192b30");
void func_002595b8(s32, char*, s32) asm("func_002595b8");
s32 func_002595e0(void) asm("func_002595e0");
char* func_001b77a8(u32) asm("func_001b77a8");
// Builds the names of the party members that go in and out on the camp menu Party page,
// skipping members that are fixed, and formats them into the message text.
/*TARGET 0026d208*/
void Tz__CmParty__MakeInOutMemberName(void) asm("Tz__CmParty__MakeInOutMemberName");
void Tz__CmParty__MakeInOutMemberName(void) {
    u32 a[2][4];
    char buf[16];
    s32 i, k, n, found;
    u32 v;
    char* d;
    char* sep;
    s32 me = func_00293bc0();
    for (i = 0; i < 4; i++) { a[1][i] = 0; a[0][i] = 0; }
    n = 0;
    for (i = 0; i < 4; i++) {
        v = func_001a8c10(me, i);
        found = 0;
        if (v == 0) continue;
        for (k = 0; k < 4; k++) {
            if (func_001a8c10(D_0035f0f8, k) == v) { found = 1; break; }
        }
        if (found) continue;
        a[0][n] = v;
        if (YS__MEMBER__is_fix(me, i)) a[0][n] |= 0x80000000;
        n++;
    }
    memset(cm_party_work + 5996, 0, 128);
    i = 0;
    sep = YS__MESSAGE__Sprintf(buf, D_00373828);
    d = (char*)cm_party_work + 5996;
    for (; i < n; i++) {
        if (i != 0) { func_002595e8(d, sep); d += func_00192b30(sep); }
        if (a[0][i] & 0x80000000) { func_002595b8(10, d, 1); d += func_002595e0(); }
        char* s = func_001b77a8(a[0][i] & 0x7fffffff);
        func_002595e8(d, s);
        d += func_00192b30(s);
    }
    n = 0;
    for (i = 0; i < 4; i++) {
        v = func_001a8c10(D_0035f0f8, i);
        found = 0;
        if (v == 0) continue;
        for (k = 0; k < 4; k++) {
            if (func_001a8c10(me, k) == v) { found = 1; break; }
        }
        if (found) continue;
        a[1][n] = v;
        if (YS__MEMBER__is_fix(D_0035f0f8, i)) a[1][n] |= 0x80000000;
        n++;
    }
    memset(cm_party_work + 6124, 0, 128);
    i = 0;
    d = (char*)cm_party_work + 6124;
    for (; i < n; i++) {
        if (i != 0) { func_002595e8(d, sep); d += func_00192b30(sep); }
        if (a[1][i] & 0x80000000) { func_002595b8(10, d, 1); d += func_002595e0(); }
        char* s = func_001b77a8(a[1][i] & 0x7fffffff);
        func_002595e8(d, s);
        d += func_00192b30(s);
    }
}
}  // namespace n0026d208

// 0026d560 (was src/anon/auto80_199_queue.cpp)
namespace n0026d560 {
// Returns 1 when the party menu base sprite plays animation 313.
/*TARGET 0026d560*/
u32 cmparty_is_base_seq_313() asm("_Z23cmparty_is_base_seq_313v");
u32 cmparty_is_base_seq_313() {
    u32 result = 0;
    u32 sprite = func_00256b68(1);
    if (sprite != 0) {
        if (dk_obj2d_is_registered(sprite) != 0) {
            u32 v = ((DkSprite*)sprite)->anim;
            result = ((v ^ 0x139) < 1);
        }
    }
    return result;
}
}  // namespace n0026d560

// 0026d5c0 (was src/anon/auto80_199_queue.cpp)
namespace n0026d5c0 {
// Sets the party menu base sprite to animation 313 if it is not already playing.
/*TARGET 0026d5c0*/
void cmparty_set_base_seq_313() asm("_Z24cmparty_set_base_seq_313v");
void cmparty_set_base_seq_313() {
    u32 sprite = func_00256b68(1);
    if (sprite != 0) {
        if (dk_obj2d_is_registered(sprite) != 0) {
            if (((DkSprite*)sprite)->anim != 313) {
                func_00138c10(sprite, 313);
                ((DkSprite*)sprite)->sq_num = 0xFFFFFFFF;
            }
        }
    }
}
}  // namespace n0026d5c0

// 0026d620 (was src/anon/batch_wcx2.cpp)
namespace n0026d620 {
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
extern u8* cm_party_work asm("cm_party_work");
extern u32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern u32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern u32 camp_menu_lay asm("camp_menu_lay");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
u32 func_00256b68(s32) asm("func_00256b68");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 Tz__MenuCursor__isExist(u32) asm("Tz__MenuCursor__isExist");
void func_0028d8c0(u8*, s32, u32, u32, u32, s32, s32, s32) asm("func_0028d8c0");
void func_0028dcc0(u8*, u32) asm("func_0028dcc0");
u8* func_0028d0e0(u32) asm("func_0028d0e0");
void func_00138c78(u32, u32*, u32*) asm("func_00138c78");
void func_00138c68(u8*, u32, u32) asm("func_00138c68");
void func_00139510(u8*) asm("func_00139510");
// Camp menu Party page: shows the selection frame sprite on the cursor's current row
// (creating it if needed, moving it when `sync` is set), or hides it when there is no
// cursor.
/*TARGET 0026d620*/
void Tz__CmParty__UpdateTopSelActive(u32 w, u8 sync) asm("Tz__CmParty__UpdateTopSelActive");
void Tz__CmParty__UpdateTopSelActive(u32 w, u8 sync)
{
    s32 busy = dk_obj2d_is_registered(cm_party_work);
    u32 snd = func_00256b68(1);
    func_00287bc0();
    u32 a, b;
    if (Tz__MenuCursor__isExist(w)) {
        if (!busy) {
            func_0028d8c0(cm_party_work, 30015, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 317, -1, 0);
            func_0028dcc0(cm_party_work, snd);
            func_00138c78(((DkSprite*)func_0028d0e0(w))->parent, &a, &b);
            func_00138c68(cm_party_work, a, b);
        }
        if (sync) {
            func_00138c78(((DkSprite*)func_0028d0e0(w))->parent, &a, &b);
            func_00138c68(cm_party_work, a, b);
        }
    } else if (busy) {
        func_00139510(cm_party_work);
    }
}
}  // namespace n0026d620

// 0026d748 (was src/anon/batch_w1793.cpp)
namespace n0026d748 {
struct E436 { u8 pad[408]; u32 x; u8 pad2[24]; };
struct B0f4 { u8 pad[2040]; E436 e[8]; };
union U0f4 { B0f4* p; u32 u; };
extern U0f4 cm_party_work asm("cm_party_work");
extern u32 cm_top_party_info asm("cm_top_party_info");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u32 camp_menu_confirm_sel asm("camp_menu_confirm_sel");
s32 func_002891e8(u32) asm("func_002891e8");
u32 func_00293bc0() asm("func_00293bc0");
void YS__MEMBER__swap(u32, s32, s32) asm("YS__MEMBER__swap");
void partyinfo_rebuild(u32, u32) asm("partyinfo_rebuild");
u32 func_00287dc0() asm("func_00287dc0");
void Tz__MenuObj__SwapObj(u32, s32, s32) asm("Tz__MenuObj__SwapObj");
// Swaps the party members at the two selected list positions in the party, the menu data
// and the shown 3D models.
/*TARGET 0026d748*/
void cmparty_swap_members(void) asm("cmparty_swap_members");
void cmparty_swap_members(void) {
    s32 a = func_002891e8(camp_menu_list_sel);
    s32 b = func_002891e8(camp_menu_confirm_sel);
    u32 o = func_00293bc0();
    u32 t;
    YS__MEMBER__swap(o, a, b);
    partyinfo_rebuild(cm_top_party_info, o);
    E436* pa = &cm_party_work.p->e[a];
    t = pa->x;
    E436* pb0 = &cm_party_work.p->e[b];
    pa->x = pb0->x;
    E436* pb = &cm_party_work.p->e[b];
    pb->x = t;
    Tz__MenuObj__SwapObj(func_00287dc0(), a, b);
}
}  // namespace n0026d748

// 0026d808 (was src/anon/tiny.cpp)
namespace n0026d808 {
/*TARGET 0026d808*/
// 0x00264318: definition moved into src/anon/unit_002640a8.cpp

void func_0026d808(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0026d808jjjj");
// 0x00264318: definition moved into src/anon/unit_002640a8.cpp

void func_0026d808(u32 a0, u32 a1, u32 a2, u32 a3) {
    SR_0035f0f8 = (u32)a0;
}
}  // namespace n0026d808

// 0026d818 (was src/anon/batch_w1666.cpp)
namespace n0026d818 {
extern s32 D_0035f0f8 asm("D_0035f0f8");
/*TARGET 0026d818*/
// 0x0025f578: definition moved into src/anon/unit_0025da20.cpp
s32 func_0026d818(void) asm("func_0026d818");
// 0x0025f578: definition moved into src/anon/unit_0025da20.cpp
s32 func_0026d818(void) { return D_0035f0f8; }
}  // namespace n0026d818

// 0026d828 (was src/anon/auto80_199_queue.cpp)
namespace n0026d828 {
// Resets the camp menu top cursor if any of the 4 party slots differs from the saved
// party.
/*TARGET 0026d828*/
void cmparty_reset_cursor_if_changed() asm("_Z31cmparty_reset_cursor_if_changedv");
void cmparty_reset_cursor_if_changed() {
    s32 s1 = 0;
    u32 s2 = func_00293bc0();

    while (1) {
        u32 s0 = get_bits5_at(cm_party_member, (u32)s1);  // get_bits5_at
        u32 v = get_bits5_at(s2, (u32)s1);  // get_bits5_at
        s1 = s1 + 1;
        if (s0 != v) {
            Tz__CmTop__ResetCurPos();
            return;
        }
        if (s1 >= 4) {
            return;
        }
    }
}
}  // namespace n0026d828

// 0026d8c0 (was src/anon/batch_wcx.cpp)
namespace n0026d8c0 {
extern u32 cm_party_member asm("cm_party_member");
u32 func_00293bc0(void) asm("func_00293bc0");
s32 get_bits5_at(u32, s32) asm("get_bits5_at");
/*TARGET 0026d8c0*/
// get_bits5_at
s32 cmparty_find_old_member_slot(s32 x) asm("cmparty_find_old_member_slot");
// get_bits5_at
s32 cmparty_find_old_member_slot(s32 x)
{
    s32 r = -1;
    u32 a = func_00293bc0();
    for (s32 i = 0; i < 4; i++)
        if (get_bits5_at(cm_party_member, i) == get_bits5_at(a, x)) { r = i; break; }
    return r;
}
}  // namespace n0026d8c0

// 0026d960 (gap, written for the unit)
namespace n0026d960 {
s32 func_0026d960(void) asm("func_0026d960");
s32 func_0026d960(void) { return 1; }
}  // namespace n0026d960

// 0026d968 (was src/anon/batch_w1934_nsa.cpp)
namespace n0026d968 {
struct W1934Heap;
typedef void* (*W1934AllocFn)(W1934Heap*, u32, s32);
struct W1934Heap { W1934AllocFn* vt; };
struct W1934Mgr { u8 p0[20]; W1934Heap* heap; };
extern void* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_sprite_message_vtable[] asm("dk_sprite_message_vtable");
extern s32 selector_layout asm("selector_layout");
extern void* selector_sprites asm("selector_sprites");
extern void* selector_menu_obj asm("selector_menu_obj");
extern void* selector_sel asm("selector_sel");
extern void* D_0035f110 asm("D_0035f110");
union W1934U114 { s16* p; s16 h; };
extern W1934U114 D_0035f114 asm("D_0035f114");
extern s8 D_0035f120 asm("D_0035f120");
extern void* selector_help_gra asm("selector_help_gra");
void func_00287b18(s32, s32) asm("func_00287b18");
void func_00242618(s32, s32) asm("func_00242618");
void Tz__MenuCursor__SetPri(s32, s32) asm("Tz__MenuCursor__SetPri");
void* Tz__Select__Alloc(s32) asm("Tz__Select__Alloc");
void func_00239700(void*) asm("func_00239700");
s32 func_00103570(void) asm("func_00103570");
s16* func_001063f0(s32, s32) asm("func_001063f0");
static inline void* W1934Alloc(u32 n) { W1934Heap* h = ((W1934Mgr*)dk_obj2d_heap)->heap; return h->vt[0](h, n, 0); }
struct W1934B408 : DkSprite {  // dk::Sprite constructed in place (was a local u8 view of the same 0x198 bytes)
    W1934B408() { flags = 0; vt = (u32*)dk_sprite_vtable; func_00239700(&seq); }
    static void* operator new(unsigned int n) { return W1934Alloc(n); }
};
struct W1934C436 : W1934B408 {
    u32 f198; u8 p19c[24];
    W1934C436() { vt = (u32*)dk_sprite_message_vtable; f198 = 0; }
    ~W1934C436() {}
    static void* operator new[](unsigned int n) { return W1934Alloc(n); }
};
void func_0028d140(void*) asm("func_0028d140");
void Tz__HelpGra__HelpGra(void*) asm("Tz__HelpGra__HelpGra");
void select_init_with_tables(void*, s32, s32) asm("select_init_with_tables");
struct W1934X444 { u8 d[444]; W1934X444() { func_0028d140(this); } static void* operator new(unsigned int n) { return W1934Alloc(n); } };
struct W1934X832 { u8 d[832]; W1934X832() { Tz__HelpGra__HelpGra(this); } static void* operator new(unsigned int n) { return W1934Alloc(n); } };
struct W1934X56 { u8 d[56]; W1934X56(s32 a, s32 b) { select_init_with_tables(this, a, b); } static void* operator new(unsigned int n) { return Tz__Select__Alloc(n); } };
// Party selector init: sets menu mode, cursor priority and allocates the select list,
// sprite objects and the 9-entry member table.
/*TARGET 0026d968*/
void Tz__Selector__Init(void) asm("Tz__Selector__Init");
void Tz__Selector__Init(void)
{
    func_00287b18(2, 3);
    func_00242618(11, 1);
    Tz__MenuCursor__SetPri(30026, -1);
    selector_layout = 0;
    selector_sel = new W1934X56(8, 0);
    selector_sprites = new W1934C436[3];
    selector_menu_obj = new W1934B408;
    D_0035f110 = new W1934X444;
    selector_help_gra = new W1934X832;
    D_0035f114.p = func_001063f0(18, func_00103570());
    for (s32 i = 0; i < 9; i++) D_0035f114.p[i] = -1;
    if (D_0035f120 < 0) D_0035f120 = 0;
}
}  // namespace n0026d968

// 0026db60 (was src/anon/batch_w270.cpp)
namespace n0026db60 {
struct W270Heap { virtual void f0(); virtual void Free(void*); };
struct W270Mgr { u8 pad[20]; W270Heap* heap; };
extern W270Mgr* dk_obj2d_heap asm("dk_obj2d_heap");
struct W270Vo { virtual void f0(); virtual void f1(); virtual void f2(); virtual ~W270Vo(); };
struct W270Ae {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual ~W270Ae();
    u8 pad[432];
    void operator delete[](void* p) { dk_obj2d_heap->heap->Free(p); }
};
struct W270Sel;
extern W270Vo* selector_layout asm("selector_layout");
extern W270Ae* selector_sprites asm("selector_sprites");
extern W270Vo* selector_menu_obj asm("selector_menu_obj");
extern W270Sel* selector_sel asm("selector_sel");
extern W270Vo* D_0035f110 asm("D_0035f110");
extern u8* D_0035f114 asm("D_0035f114");
extern W270Vo* selector_help_gra asm("selector_help_gra");
// 0x0018a970: definition moved into src/anon/unit_00189d38.cpp
void W270_SelDtor(W270Sel*) asm("_ZN2Tz6SelectD1Ev");
void Tz__Select__Free(W270Sel*) asm("Tz__Select__Free");
void W270_dela(void*) asm("_ZdaPv");
u32 W270_SelExitImpl(...) asm("_ZN2Tz8Selector11SelExitImplEz");
// Party selector exit: frees its layout, buffers and selection list.
/*TARGET 0026db60*/
u32 W270_SelExitImpl(...) asm("_ZN2Tz8Selector11SelExitImplEz");
u32 W270_SelExitImpl(...) {
    if (selector_layout) { delete selector_layout; selector_layout = 0; }
    if (selector_sprites) { delete[] selector_sprites; selector_sprites = 0; }
    if (selector_menu_obj) { delete selector_menu_obj; selector_menu_obj = 0; }
    if (selector_sel) { W270Sel* p = selector_sel; W270_SelDtor(p); Tz__Select__Free(p); selector_sel = 0; }
    if (D_0035f110) { delete D_0035f110; D_0035f110 = 0; }
    if (D_0035f114) { W270_dela(D_0035f114); D_0035f114 = 0; }
    if (selector_help_gra) { delete selector_help_gra; selector_help_gra = 0; }
}
}  // namespace n0026db60

// 0026dcb8 (was src/anon/batch_w24.cpp)
namespace n0026dcb8 {
void Tz__Selector__Init(void) asm("Tz__Selector__Init");
void func_00287bd0(s32, s32) asm("func_00287bd0");
u32* func_00103eb0(void) asm("func_00103eb0");
void TASK_MANAGER__create_thread(u32, s32, s32, void (*)(void), s32) asm("TASK_MANAGER__create_thread");
void func_0026dd40(void) asm("func_0026dd40");
// Starts the party selector: initialises it, sets mode 0 and creates its thread.
/*TARGET 0026dcb8*/
void Tz__Selector__SelInit(void) asm("Tz__Selector__SelInit");
void Tz__Selector__SelInit(void) {
    Tz__Selector__Init();
    func_00287bd0(0, 0);
    TASK_MANAGER__create_thread(func_00103eb0()[1], 0, 2000, func_0026dd40, 4096);
}
}  // namespace n0026dcb8

// 0026dd00 (was src/tozawa/cmenu_selector.cpp)
namespace Tz { // method 0026dd00
/*TARGET 0026dd00*/
// 0028d0c8: moved to src/anon/unit_0028c878.cpp

// 0028d0e0: moved to src/anon/unit_0028c878.cpp

// 0028cbf8: moved to src/anon/unit_0028c878.cpp

// 0028cf98: moved to src/anon/unit_0028c878.cpp

u32 Tz_Selector_SelExit() asm("_ZN2Tz8Selector7SelExitEv");
u32 Tz_Selector_SelExit() { return Selector::SelExitImpl(); }
}  // Tz

// 0026dd18 (was src/anon/batch_w1.cpp)
namespace n0026dd18 {
extern s32 D_0035f118 asm("D_0035f118");
extern s32 selector_data asm("selector_data");
extern u8 D_0035f120 asm("D_0035f120");
/*TARGET 0026dd18*/
// 0x00263188: definition moved into src/anon/unit_0025f6b8.cpp

void Tz__Selector__SetSelectorData(s32 a0, s32 a1, s32 a2) asm("Tz__Selector__SetSelectorData");
// 0x00263188: definition moved into src/anon/unit_0025f6b8.cpp

void Tz__Selector__SetSelectorData(s32 a0, s32 a1, s32 a2) {  // store_session_globals
    D_0035f118 = a0;
    selector_data = a1;
    if (a2 >= 0) D_0035f120 = a2;
}
}  // namespace n0026dd18

// 0026dd40 (was src/tozawa/cmenu_selector.cpp)
namespace Tz { // method 0026dd40
// Runs the party member selector in its own pause thread until it finishes.
/*TARGET 0026dd40*/
void Tz_Selector_PauseThread(TASK* task) asm("_ZN2Tz8Selector11PauseThreadEP4TASK");
void Tz_Selector_PauseThread(TASK* task) {
    u32 s0 = (u32)task;
    PauseTaskSetup(s0);
    TaskYield(s0, 1);
    PauseTaskBegin();
    while (1) {
        if (PauseTaskIsDone(s0) != 0) {
            return;
        }
        PauseTaskUpdate();
        TaskYield(s0, 0);
    }
}
}  // Tz

// 0026dda0 (was src/anon/batch_w281.cpp)
namespace n0026dda0 {
// 0x0011b250: definition moved into src/anon/unit_0011a660.cpp

u8* menu_alloc_caller(s32) asm("menu_alloc_caller");
void func_0031a838(void*) asm("func_0031a838");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(void*) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
void YI__LAYOUT__LAYOUT(void*) asm("YI__LAYOUT__LAYOUT");
// obj_ctor_36eae8
void Tz__MenuUtil__CreateLay(void*, s32, s32, s32, s32, s32, s32, s32, s32) asm("Tz__MenuUtil__CreateLay");
void Tz__Selector__CreateObj(void) asm("Tz__Selector__CreateObj");
s32 func_00287bc0(void) asm("func_00287bc0");
void Tz__Selector__SetupSelector(void) asm("Tz__Selector__SetupSelector");
void* func_0023f1b0(void*) asm("func_0023f1b0");
void* YI__LAYOUT__SearchSequence(void*, s32, s32) asm("YI__LAYOUT__SearchSequence");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_0028dd28(void*, void*) asm("func_0028dd28");
s32 func_002892f8(void*) asm("func_002892f8");
void* func_002891b8(void*, s32) asm("func_002891b8");
void Tz__Selector__AdjustSeqPos(void) asm("Tz__Selector__AdjustSeqPos");
void func_0028af28(void*, s32) asm("func_0028af28");
void func_00287cc0(s32) asm("func_00287cc0");
extern u8* selector_layout asm("selector_layout");
extern u8* selector_sprites asm("selector_sprites");
extern void* selector_sel asm("selector_sel");
extern u8* D_0035f118 asm("D_0035f118");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
void PauseTaskBegin_impl(void) asm("_ZN2Tz14PauseTaskBeginEv");
// Begin step of the camp menu Party page: frozen background, layout and selector.
/*TARGET 0026dda0*/
void PauseTaskBegin_impl(void) asm("_ZN2Tz14PauseTaskBeginEv");
void PauseTaskBegin_impl(void) {
    u8* t = menu_alloc_caller(160);
    void* seq;
    s32 i;
    s32 off;
    s32 n;
    *(u32*)t = (u32)dk_obj2d_vtable;
    func_0031a838(t + 12);
    *(u32*)t = (u32)tz_layout_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(t + 24);  // obj_ctor_36eac8
    YI__LAYOUT__LAYOUT(t + 48);  // obj_ctor_36eae8
    selector_layout = t;
    Tz__MenuUtil__CreateLay(t, 30002, 0, 0, 0, -1, 0, 0, 0);
    Tz__Selector__CreateObj();
    if (!func_00287bc0()) Tz__Selector__SetupSelector();
    seq = YI__LAYOUT__SearchSequence(func_0023f1b0(selector_layout), 10, 0);
    for (i = 0, off = 0; i < 3; i++, off += 436) {
        if (dk_obj2d_is_registered(selector_sprites + off)) func_0028dd28(selector_sprites + off, seq);
    }
    n = func_002892f8(selector_sel);
    for (i = 0; i < n; i++) func_0028dd28(func_002891b8(selector_sel, i), seq);
    Tz__Selector__AdjustSeqPos();
    {
        u32 t = !(D_0035f118[37] & 1);
        s32 m = 32;
        if (t == 0) m = 96;
        func_0028af28(selector_sel, m);
    }
    func_00287cc0(1);
}
}  // namespace n0026dda0

// 0026df30 (was src/anon/batch_w316.cpp)
namespace n0026df30 {
struct I1E { u16 id; u16 h2; };
struct I1 { u8 b0; u8 b1; u8 n; u8 b3; I1E e[4]; u8 pad20[2]; s16 h22; u32 w24; };
extern u32 D_0035f118 asm("D_0035f118");
#define G118 ((I1*)D_0035f118)
extern u32 selector_sprites asm("selector_sprites");
extern u32* selector_data asm("selector_data");
extern u32 selector_layout asm("selector_layout");
extern u32 selector_sel asm("selector_sel");
extern u16* D_0035f114 asm("D_0035f114");
extern s8 D_0035f120 asm("D_0035f120");
void Tz__Selector__CreateSeq(s32, s32, s32) asm("Tz__Selector__CreateSeq");
void gspxy_x(void*) asm("_ZN2dk5Obj2D17getSeqPraramXYOffEv");
void SetDisableButton_x(void*, u32) asm("_ZN2Tz6Select16SetDisableButtonEj");
u8* Tz__MenuItem__start(s32, s32, s32, u32, u32, u32) asm("Tz__MenuItem__start");
void Tz__Select__Set(void*, void*, s32, s16*, s16*) asm("Tz__Select__Set");
void Tz__Select__SetCurrent(void*, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
// Sets up the selector of the camp menu Party page: creates the item sequences,
// positions and the current item.
/*TARGET 0026df30*/
void Tz__Selector__SetupSelector(void) asm("Tz__Selector__SetupSelector");
void Tz__Selector__SetupSelector(void) {
  s16 a[4];
  s16 b[4];
  s32 i, n, k;
  if (G118->h22 >= 0) Tz__Selector__CreateSeq(0, G118->h22, -1);
  if (G118->w24) {
    Tz__Selector__CreateSeq(1, 14, -1);
    gspxy_x((u8*)selector_sprites + 436);
    ((DkSpriteMessage*)selector_sprites)[1].align_type = 3;
    ((DkSpriteMessage*)selector_sprites)[1].text = G118->w24;
  }
  if (selector_data && *selector_data) Tz__Selector__CreateSeq(2, 13, -1);
  for (i = 0; i < 4; i++) { a[i] = 12; b[i] = 11; }
  n = G118->n;
  k = 0;
  for (i = 0; i < n; i++) {
    if (G118->e[i].id) {
      u8* v = Tz__MenuItem__start(12, 0, 0, selector_layout, G118->e[i].h2, 0);
      gspxy_x(v);
      ((DkSpriteMessage*)v)->align_type = 2;
      Tz__Select__Set((void*)selector_sel, v, k, a, b);
      D_0035f114[k++] = G118->e[i].id;
    }
  }
  if (k) {
    s32 x = D_0035f120;
    Tz__Select__SetCurrent((void*)selector_sel, x < 0 ? 0 : x, 1, 2, 2);
  } else {
    SetDisableButton_x((void*)selector_sel, 16);
  }
}
}  // namespace n0026df30

// 0026e140 (was src/anon/batch_w66.cpp)
namespace n0026e140 {
// 0x0010b568: definition moved into src/anon/unit_0010b450.cpp
// ---- 0013793c
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
// ---- 0026e140
extern u8* selector_sprites asm("selector_sprites");
extern u32 tz_menu_priority asm("tz_menu_priority");
extern u32 selector_layout asm("selector_layout");
void func_0028d980(u8*, u32, s32, s32, u32, u32, s32, s32, s32) asm("func_0028d980");
u32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
// Creates the animation sequence of selector entry i and sets its start number.
/*TARGET 0026e140*/
void Tz__Selector__CreateSeq(s32 i, u32 b, s32 c) asm("Tz__Selector__CreateSeq");
void Tz__Selector__CreateSeq(s32 i, u32 b, s32 c) {
    dk_obj2d_is_registered(selector_sprites + i * 436);
    func_0028d980(selector_sprites + i * 436, tz_menu_priority, 0, 0, selector_layout, b, -1, -1, 0);
    if (c >= 0) {
        DkSpriteMessage* e = (DkSpriteMessage*)(selector_sprites + i * 436);
        e->text = YS__MESSAGE__Get(c);
    }
}
}  // namespace n0026e140

// 0026e1e0 (was src/anon/batch_w273.cpp)
namespace n0026e1e0 {
struct Obj273;
struct Obj273Vt { void* p[6]; void (*f6)(Obj273*, s32, u32, s32, s32, s32, s32); };
struct Obj273 { Obj273Vt* vt; };
struct Pair273 { u32 a; s32 b; };
extern s32 tz_menu_priority asm("tz_menu_priority");
extern Pair273* selector_data asm("selector_data");
extern s32 selector_menu_obj asm("selector_menu_obj");
extern s32 selector_layout asm("selector_layout");
void func_0028d8c0(s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
Obj273* func_00287dc0(void) asm("func_00287dc0");
void func_0023d808(Obj273*, s32) asm("func_0023d808");
void func_0023e5d0(Obj273*, s32, s32) asm("func_0023e5d0");
void func_0023e858(Obj273*, s32, f32) asm("func_0023e858");
void func_0023e8b8(Obj273*, s32, f32) asm("func_0023e8b8");
void func_0023e8d8(Obj273*, s32, f32) asm("func_0023e8d8");
void func_0023e9c8(Obj273*, s32, s32) asm("func_0023e9c8");
// Creates the 3D model shown by the party member selector, placed and rotated in the
// menu.
/*TARGET 0026e1e0*/
void Tz__Selector__CreateObj(void) asm("Tz__Selector__CreateObj");
void Tz__Selector__CreateObj(void) {
  s32 n = tz_menu_priority - 1;
  if (selector_data == 0 || selector_data->a == 0 || selector_data->b == 0) return;
  func_0028d8c0(selector_menu_obj, n, 0, 0, selector_layout, 16, 17, 0);
  Obj273* o = func_00287dc0();
  func_0023d808(o, n);
  o->vt->f6(o, 0, selector_data->a | 0x20000000, -1, 2, 0, 0);
  func_0023e5d0(o, 0, selector_data->b);
  func_0023e858(o, 0, -100.0f);
  func_0023e8b8(o, 0, 0.0f);
  func_0023e8d8(o, 0, 0.0f);
  func_0023e9c8(o, 0, selector_menu_obj);
}
}  // namespace n0026e1e0

// 0026e340 (was src/anon/auto80_199_queue.cpp)
namespace n0026e340 {
// Party selector: calls leave on its menu object, then destroys it.
/*TARGET 0026e340*/
u32 selector_destroy_menu_obj() asm("_Z25selector_destroy_menu_objv");
u32 selector_destroy_menu_obj() {
    if (dk_obj2d_is_registered((u32)selector_menu_obj) != 0) {
        call_f5(selector_menu_obj);
    }

    if (dk_obj2d_is_registered((u32)selector_menu_obj) != 0) {
        call_f5(selector_menu_obj);
    }

    return Tz__MenuObj__DestroyObj(func_00287dc0());
}
}  // namespace n0026e340

// 0026e3b0 (was src/anon/batch_w316.cpp)
namespace n0026e3b0 {
extern u32 selector_sprites asm("selector_sprites");
extern u32 selector_sel asm("selector_sel");
void setOffsetPos_x(void*, s32, s32) asm("_ZN2dk6Sprite12setOffsetPosEii");
s32 u_call4_00139d78_x(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
s32 GetParamEx_x(void*) asm("_ZN2YI8SEQUENCE10GetParamExEv");
u8* GetItemPtr_x(void*, s32) asm("_ZN2Tz6Select10GetItemPtrEi");
s32 GetItemMax_x(void*) asm("_ZN2Tz6Select10GetItemMaxEv");
// Moves the sequence positions of each selector item to its offset position, so the list
// items line up.
/*TARGET 0026e3b0*/
void Tz__Selector__AdjustSeqPos(void) asm("Tz__Selector__AdjustSeqPos");
void Tz__Selector__AdjustSeqPos(void) {
  s32 w[11];
  s32 i, k, n, sum, x;
  for (i = 0; i < 11; i++) w[i] = 0;
  k = 0;
  for (i = 0; i < 3; i++) {
    if (u_call4_00139d78_x((u8*)selector_sprites + i * 436)) {
      w[k] = GetParamEx_x((u8*)selector_sprites + i * 436 + 24);
      k++;
    }
  }
  n = GetItemMax_x((void*)selector_sel);
  for (i = 0; i < n; i++) {
    w[k] = GetParamEx_x(GetItemPtr_x((void*)selector_sel, i) + 24);
    k++;
  }
  if (k < 2) return;
  sum = 0;
  for (i = 0; i < 11; i++) sum += w[i];
  x = -(sum / 2);
  k = 0;
  for (i = 0; i < 3; i++) {
    if (u_call4_00139d78_x((u8*)selector_sprites + i * 436)) {
      setOffsetPos_x((u8*)selector_sprites + i * 436, 0, x);
      x += w[k];
      k++;
    }
  }
  for (i = 0; i < n; i++) {
    setOffsetPos_x(GetItemPtr_x((void*)selector_sel, i), 0, x);
    x += w[k];
      k++;
  }
}
}  // namespace n0026e3b0

// 0026e5b8 (was src/anon/batch_w58.cpp)
namespace n0026e5b8 {
// Tz::PauseTaskIsDone
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_00287db0(void) asm("func_00287db0");
void MENU__pauseExit(void) asm("MENU__pauseExit");
void Tz__Selector__CtrlSelector(void*) asm("Tz__Selector__CtrlSelector");
void func_0026e8a0(void) asm("func_0026e8a0");
s32 PauseTaskIsDone(void* a) asm("_ZN2Tz15PauseTaskIsDoneEz");
// Party menu pause task step: exits the pause when finished, else runs the selector or
// the confirm step by mode; returns 1 when done.
/*TARGET 0026e5b8*/
s32 PauseTaskIsDone(void* a) asm("_ZN2Tz15PauseTaskIsDoneEz");
s32 PauseTaskIsDone(void* a) {
    s32 m = func_00287bc0();
    if (func_00287db0()) {
        MENU__pauseExit();
        return 1;
    }
    switch (m) {
    case 0: Tz__Selector__CtrlSelector(a); break;
    case 1: func_0026e8a0(); break;
    }
    return 0;
}
}  // namespace n0026e5b8

// .rodata 0x37387c
extern const u32 R_0037387c[1] asm("D_0037387c") __attribute__((aligned(4))) = { 0xb };

// 0026e638 (was src/anon/batch_w1605.cpp)
namespace n0026e638 {
struct F11c { u8 pad[24]; void (*fn)(s32, s32); };
s32 select_update_input(u32) asm("select_update_input");
void func_002892f8(u32) asm("func_002892f8");
s32 func_00289310(u32) asm("func_00289310");
s32 Tz__MenuBase__PadSE(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
void func_00258af0(s32) asm("func_00258af0");
void YS__MISSION__Quit(s32) asm("YS__MISSION__Quit");
void func_00242790(void) asm("func_00242790");
s32 mission_show_help_if_exec(void) asm("mission_show_help_if_exec");
void func_0026e840(void) asm("func_0026e840");
void func_00225e28(void) asm("func_00225e28");
void dk__BGSE__terminate(void) asm("dk__BGSE__terminate");
void func_002427c0(void) asm("func_002427c0");
void YS__EVENT__SetSkipFlag(void) asm("YS__EVENT__SetSkipFlag");
void func_00287da0(void) asm("func_00287da0");
void func_00242660(s32) asm("func_00242660");
extern u32 selector_sel asm("selector_sel");
extern s16* D_0035f114 asm("D_0035f114");
extern F11c* selector_data asm("selector_data");
extern s8 D_0035f120 asm("D_0035f120");
// Control loop of the selector (the small menu that leads to camp menu pages or quits a
// mission): reads input, plays the cursor sound and runs the chosen entry. `a0` probably
// picks the selector mode.
/*TARGET 0026e638*/
void Tz__Selector__CtrlSelector(s32 a0) asm("Tz__Selector__CtrlSelector");
void Tz__Selector__CtrlSelector(s32 a0) {
    s32 r = select_update_input(selector_sel);
    func_002892f8(selector_sel);
    s32 ret = Tz__MenuBase__PadSE(r, func_00289310(selector_sel), 1, 0, 0);
    switch (r) {
    case -4:
    case -2:
        func_00242790();
        func_00287da0();
        break;
    case -1:
        break;
    default:
        switch ((u16)D_0035f114[r]) {
        case 1:
            func_00258af0(3);
            break;
        case 3:
        case 4:
            YS__MISSION__Quit(D_0035f114[r]);
            break;
        case 6:
            func_00242790();
            break;
        case 10:
            func_00258af0(4);
            break;
        case 12:
            if (mission_show_help_if_exec()) func_0026e840();
            break;
        case 17:
            func_00258af0(1);
            break;
        default:
            if (selector_data && selector_data->fn) selector_data->fn(D_0035f114[r], a0);
            break;
        case 5:
        case 19:
            func_00225e28();
            dk__BGSE__terminate();
            func_00242790();
            func_002427c0();
            YS__EVENT__SetSkipFlag();
            break;
        }
        D_0035f120 = r;
        if (D_0035f114[r] != 12) func_00287da0();
        break;
    }
    if (ret) func_00242660(ret);
}
}  // namespace n0026e638

// 0026e840 (was src/tozawa/cmenu_selector.cpp)
namespace Tz { // method 0026e840
extern u32 selector_help_gra asm("selector_help_gra");
/*TARGET 0026e840*/
// 00290738: moved to src/anon/unit_0028f1e0.cpp

void Tz_Selector_SetupHelpGra() asm("_ZN2Tz8Selector12SetupHelpGraEv");
void Tz_Selector_SetupHelpGra() {
    u32 a;
    u32 b;
    Selector::GetHelpGraPos((u32)&a, (u32)&b);
    Selector::SetHelpGraMsg(selector_help_gra, 30027);
    Selector::CreateHelpGra(selector_help_gra, a, b, 0);
    MenuBase::NextModeToMode(1, 0);
    Selector::SetState(1);
}
}  // Tz

// 0026e8a0 (was src/tozawa/cmenu_selector.cpp)
namespace Tz { // method 0026e8a0
extern u32 selector_help_gra asm("selector_help_gra");
void func_0028dac8(...) asm("func_0028dac8");
// Selector task: in state 2 waits for the help graphics to finish, then goes back to
// mode 0 and state 1; otherwise on a confirm/cancel press plays the sound, starts the
// close animation and goes to state 2.
/*TARGET 0026e8a0*/
void Tz_Selector_Control(TASK*) asm("_ZN2Tz8Selector7ControlEP4TASK");
void Tz_Selector_Control(TASK*) {
    TzInputState* inputState = (TzInputState*)(MenuCursor::GetInputState(0));
    u32 v = Selector::GetState();
    if (v == 2) {
        if (Selector::HelpGraDone(selector_help_gra) == 0) {
            MenuBase::NextModeToMode(0, 0);
            Selector::SetState(1);
        }
        return;
    }
    u64 f = inputState->buttons;
    if ((f & 0xC) == 0) {
        return;
    }
    MenuSound::PlaySE(9, true);
    func_0028dac8(selector_help_gra, 1);
    Selector::SetState(2);
}
}  // Tz

// 0026e940 (was src/anon/batch_w285.cpp)
namespace n0026e940 {
struct TzObj285 { void (**vt)(TzObj285*); };
// 0x2c6eb8: moved to src/anon/unit_002c6eb8.cpp



extern TzObj285* selector_layout asm("selector_layout");
extern void* selector_sel asm("selector_sel");
extern void* D_0035f110 asm("D_0035f110");
extern u8 D_003738d8[] asm("D_003738d8");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_00287db0(void) asm("func_00287db0");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_0028ce38(void) asm("func_0028ce38");
void Tz__Selector__LeaveAll(void) asm("Tz__Selector__LeaveAll");
s32 func_0028acc8(void*) asm("func_0028acc8");
s32 Tz__MenuCursor__isExist(s32) asm("Tz__MenuCursor__isExist");
void Tz__MenuCursor__Create(s32, s32, s32, void*, s32, s32) asm("Tz__MenuCursor__Create");
s32 func_002891d0(void*) asm("func_002891d0");
void Tz__MenuCursor__SetParent(s32, s32) asm("Tz__MenuCursor__SetParent");
// record408_set_and_refresh
s32 func_0028d6e8(void*) asm("func_0028d6e8");
void Tz__LightCur__Create(void*, s32, s32, s32, void*, void*, s32) asm("Tz__LightCur__Create");
void Tz__LightCur__setParent(void*, s32) asm("Tz__LightCur__setParent");
// record_set_value_refresh
s32 func_00287bc0(void) asm("func_00287bc0");
void Title__BootMcChk__SelDraw(void*, s32) asm("Title__BootMcChk__SelDraw");
void record408_alloc_init(s32) asm("record408_alloc_init");
// record408_alloc_init
void func_0028d5d0(void*) asm("func_0028d5d0");
void PauseTaskUpdate_impl(void) asm("_ZN2Tz15PauseTaskUpdateEv");
// Per-frame update of the camp menu Party page: runs the selector, creates the cursor
// and leaves the page when done.
/*TARGET 0026e940*/
void PauseTaskUpdate_impl(void) asm("_ZN2Tz15PauseTaskUpdateEv");
void PauseTaskUpdate_impl(void) {
    s32 s = func_00287cd0();
    if (func_00287db0()) {
        if (dk_obj2d_is_registered(selector_layout)) selector_layout->vt[5](selector_layout);
        func_0028ce38();
        Tz__Selector__LeaveAll();
    }
    if (func_00287db0()) return;
    if (func_0028acc8(selector_sel) && s == 1) {
        if (Tz__MenuCursor__isExist(0) == 0) {
            Tz__MenuCursor__Create(0, 0, 0, selector_layout, 6, 6);
            Tz__MenuCursor__SetParent(0, func_002891d0(selector_sel));  // record408_set_and_refresh
            if (func_0028d6e8(D_0035f110) == 0) {
                Tz__LightCur__Create(D_0035f110, 30026, 0, 0, selector_layout, D_003738d8, 0);
            }
            Tz__LightCur__setParent(D_0035f110, func_002891d0(selector_sel));  // record_set_value_refresh
        }
    } else if (s == 2) {
        if (Tz__MenuCursor__isExist(0)) {
            record408_alloc_init(0);  // record408_alloc_init
            func_0028d5d0(D_0035f110);
        } else if (func_0028d6e8(D_0035f110)) {
            func_0028d5d0(D_0035f110);
        }
    }
    Title__BootMcChk__SelDraw(selector_sel, func_00287bc0());
}
}  // namespace n0026e940

// 0026eae8 (was src/anon/batch_w84.cpp)
namespace n0026eae8 {
s32 func_00289310(u32) asm("func_00289310");
u32 func_002891e8(u32) asm("func_002891e8");
void func_002890e0(u32, s32, s32, s32, s32) asm("func_002890e0");
void Tz__Select__SetSeqNum(u32, u32, s32, s32, s32, s32, s32) asm("Tz__Select__SetSeqNum");
s32 Tz__MenuCursor__isExist(u32) asm("Tz__MenuCursor__isExist");
u32 func_002891d0(u32) asm("func_002891d0");
void Tz__MenuCursor__SetParent(u32, u32) asm("Tz__MenuCursor__SetParent");
// record408_set_and_refresh
s32 func_0028d6e8(u32) asm("func_0028d6e8");
void Tz__LightCur__setParent(u32, u32) asm("Tz__LightCur__setParent");
// record_set_value_refresh
extern u32 D_0035f110 asm("D_0035f110");
// Boot memory card check: draws its selection list.
/*TARGET 0026eae8*/
void Title__BootMcChk__SelDraw(u32 a) asm("Title__BootMcChk__SelDraw");
void Title__BootMcChk__SelDraw(u32 a) {
    if (!func_00289310(a)) return;
    u32 s = func_002891e8(a);
    func_002890e0(a, 1, 2, 0, -1);
    Tz__Select__SetSeqNum(a, s, 1, 1, 2, 0, -1);
    if (Tz__MenuCursor__isExist(0)) Tz__MenuCursor__SetParent(0, func_002891d0(a));
    if (func_0028d6e8(D_0035f110)) Tz__LightCur__setParent(D_0035f110, func_002891d0(a));
}
}  // namespace n0026eae8

// 0026ebc0 (was src/anon/batch_w1593.cpp)
namespace n0026ebc0 {
typedef void (*VF1593)(void*);
struct VT1593 { void* f[8]; };
struct Obj1593 { VT1593* vt; };
// ---- 0026ebc0
struct Big1593 { Obj1593 o; u8 pad[0x1b4 - 4]; };
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void selector_destroy_menu_obj() asm("selector_destroy_menu_obj");
void func_0028abe0(void*) asm("func_0028abe0");
s32 func_0028acc8(void*) asm("func_0028acc8");
s32 func_0028d6e8(void*) asm("func_0028d6e8");
extern Big1593* selector_sprites asm("selector_sprites");
extern void* selector_sel asm("selector_sel");
extern Obj1593* D_0035f110 asm("D_0035f110");
// Party selector: calls leave on its selection and the three member sprites still on
// screen.
/*TARGET 0026ebc0*/
void Tz__Selector__LeaveAll(void) asm("Tz__Selector__LeaveAll");
void Tz__Selector__LeaveAll(void) {
    s32 i;
    if (func_0028acc8(selector_sel)) func_0028abe0(selector_sel);
    for (i = 0; i < 3; i++) {
        if (dk_obj2d_is_registered(&selector_sprites[i])) {
            ((VF1593)selector_sprites[i].o.vt->f[5])(&selector_sprites[i]);
        }
    }
    if (func_0028d6e8(D_0035f110)) ((VF1593)D_0035f110->vt->f[5])(D_0035f110);
    selector_destroy_menu_obj();
}
}  // namespace n0026ebc0

// 0026ec70 (was src/anon/batch_w18.cpp)
namespace n0026ec70 {
void func_0023fa08(void*, void*) asm("func_0023fa08");
// 0x00263d70: definition moved into src/anon/unit_002632d0.cpp


extern u8 lead_data_layfile[] asm("lead_data_layfile");
void* func_002537c8(u32) asm("func_002537c8");
void PauseTaskSetup(...) asm("_ZN2Tz14PauseTaskSetupEz");
/*TARGET 0026ec70*/
void PauseTaskSetup(...) asm("_ZN2Tz14PauseTaskSetupEz");
void PauseTaskSetup(...) {
    func_0023fa08(lead_data_layfile, func_002537c8(0));
}
}  // namespace n0026ec70

// 0026ec98 (was src/anon/batch_w2434.c)
namespace n0026ec98 {
// 0x0016f610: definition moved into src/anon/unit_0016e8f8.cpp

extern s32 cm_custom_work asm("cm_custom_work");
extern u8 D_0035f130 asm("D_0035f130");
extern s8 D_0035f129 asm("D_0035f129");
extern u8 D_0035f128 asm("D_0035f128");
extern s16 D_01e21ec0[2][4] asm("D_01e21ec0");
void Tz__CmCustom__Init(void) asm("Tz__CmCustom__Init");
// Resets the customize screen state and the per-slot defaults, then initializes it.
/*TARGET 0026ec98*/
void cmcustom_reset_and_init(void) asm("cmcustom_reset_and_init");
void cmcustom_reset_and_init(void) {
    s32 i, j;
    cm_custom_work = 0;
    D_0035f130 = 0;
    D_0035f128 = 0;
    D_0035f129 = -1;
    for (i = 0; i < 2; i++) {
        s32 k = (i != 0);
        for (j = 0; j < 4; j++) {
            D_01e21ec0[i][j] = 0x130 - k;
        }
    }
    Tz__CmCustom__Init();
}
}  // namespace n0026ec98

// 0026ed20 (was src/anon/tiny_jal_wrappers.cpp)
namespace n0026ed20 {
u32 Tz__CmCustom__Exit(u32, u32, u32, u32) asm("_Z18Tz__CmCustom__Exitjjjj");
/*TARGET 0026ed20*/
// 0x00263660: definition moved into src/anon/unit_002632d0.cpp

u32 cmcustom_exit_and_reset(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23cmcustom_exit_and_resetjjjj");
// 0x00263660: definition moved into src/anon/unit_002632d0.cpp

u32 cmcustom_exit_and_reset(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u;
    r2 = Tz__CmCustom__Exit(r4, r5, r6, r7);
    r14 = (u32)((s32)0u + (-1));
    SR_0035f129 = (u8)r14;
    return r2;
}
}  // namespace n0026ed20

// 0026ed48 (was src/anon/auto80_199_queue.cpp)
namespace n0026ed48 {
// Customize menu setup: allocates and clears its work memory the first time.
/*TARGET 0026ed48*/
void Tz__CmCustom__Init() asm("_Z18Tz__CmCustom__Initv");
void Tz__CmCustom__Init() {
    if (cm_custom_work != 0) {
        return;
    }

    u32 p = func_00103570();
    u32 obj = func_001063c0(152, p);
    cm_custom_work = obj;
    memset(obj, 0, 152);
}
}  // namespace n0026ed48

// 0026eda8 (was src/anon/tiny_auto80_queue.cpp)
namespace n0026eda8 {
u32 func_00106420(...) asm("func_00106420");
// Customize menu exit: frees its work memory.
/*TARGET 0026eda8*/
void Tz__CmCustom__Exit(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z18Tz__CmCustom__Exitjjjjjjjj");
void Tz__CmCustom__Exit(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15, r16;
    r15 = SR_0035f12c;
    r4 = r15;
    if (r15 != 0u) {
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
        SR_0035f12c = 0u;
    }
}
}  // namespace n0026eda8

// 0026ede0 (was src/anon/tiny_auto80_queue.cpp)
namespace n0026ede0 {
void cmcustom_fade_out_top_list(...) asm("cmcustom_fade_out_top_list");
void Tz__CmCustom__FadeOutAll(...) asm("Tz__CmCustom__FadeOutAll");
u32 func_00287db0(...) asm("func_00287db0");
u32 func_00287bc0(...) asm("func_00287bc0");
// 0x00263eb8: definition moved into src/anon/unit_002632d0.cpp

extern "C" u32 func_00256e80(...) asm("func_00256e80");
// Customize menu: fades out its windows when one of its modes is active.
/*TARGET 0026ede0*/
void cmcustom_fade_out_windows() asm("_Z25cmcustom_fade_out_windowsv");
void cmcustom_fade_out_windows() {
    if ((u32)(func_00287bc0() - 25u) >= 9u) {
        return;
    }
    cmcustom_fade_out_top_list();
    Tz__CmCustom__FadeOutAll();
    if (func_00287db0() == 0u) {
        return;
    }
    func_00256e80();
}
}  // namespace n0026ede0

// 0026ee30 (was src/tozawa/cmenu_custom.cpp)
namespace Tz { // method 0026ee30
u32 func_00287bc0() asm("func_00287bc0");
void cmcustom_leave_top_list() asm("cmcustom_leave_top_list");
void cmcustom_leave_list_all() asm("cmcustom_leave_list_all");
void func_00256ea8() asm("func_00256ea8");
// Leaves the Customize menu: removes the top list and the member lists, only when a Customize page is open.
/*TARGET 0026ee30*/
void Tz_CmCustom_LeaveAll() asm("_ZN2Tz8CmCustom8LeaveAllEv");
void Tz_CmCustom_LeaveAll() {
    if ((u32)(func_00287bc0() - 25u) >= 9u) {
        return;
    }
    cmcustom_leave_top_list();
    cmcustom_leave_list_all();
    func_00256ea8();
}
}  // Tz

// .rodata 0x3738d0-0x3738e0
extern const u32 R_003738d0[2] asm("D_003738d0") __attribute__((aligned(4))) = { 0xc, 0x0 };
extern const u32 R_003738d8[2] asm("D_003738d8") __attribute__((aligned(4))) = { 0x90007, 0x8 };
