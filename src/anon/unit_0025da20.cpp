/*
 * System overview: the Load menu (Tz::CmLoad).
 * What it does in the game: the screen to load a saved game: checks the memory card slot, shows
 * the save list, loads the chosen data, and shows confirm and error messages.
 * Main class: Tz::CmLoad (Setup, Control, CtrlSlot/CtrlSlotCheck, CtrlList/CtrlLoadList,
 * CtrlDataLoad, CtrlErrorConfirm, Draw, UpdateHelpMess).
 * Connections: Tz::CmComm (DataLoad/DataLoadWait/InitConfirmMess), Tz::CMData, Tz::CMenuHelp,
 * TASK_MANAGER::create_thread, MENU::pauseExit; the save menus are in unit_002588e8.cpp, the
 * memory card layer in unit_002335e8.cpp.
 */
// Linked unit 0x0025da20-0x0025f6b8 (one namespace per old matched source; class methods in their own namespace).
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

// 0025da20 (was src/anon/batch_w2412_g.cpp)
namespace n0025da20 {
extern s32 cm_sl_confirm_sel asm("cm_sl_confirm_sel");
extern s32 cm_sl_layout asm("cm_sl_layout");
void MENU__pauseExit(void) asm("MENU__pauseExit");
s32 dk_obj2d_is_registered(s32) asm("dk_obj2d_is_registered");
s32 func_00233e60(void) asm("func_00233e60");
void YI__MCARD__Sync(s32) asm("YI__MCARD__Sync");
s32 func_0023f0c0(s32) asm("func_0023f0c0");
void Tz__CmLoad__CtrlSlot(void) asm("Tz__CmLoad__CtrlSlot");
void Tz__CmLoad__CtrlSlotCheck(void) asm("Tz__CmLoad__CtrlSlotCheck");
void Tz__CmLoad__CtrlErrorConfirm(void) asm("Tz__CmLoad__CtrlErrorConfirm");
void cmload_ctrl_check_size(void) asm("cmload_ctrl_check_size");
void Tz__CmLoad__CtrlLoadList(void) asm("Tz__CmLoad__CtrlLoadList");
void Tz__CmLoad__CtrlList(void) asm("Tz__CmLoad__CtrlList");
void Tz__CmLoad__CtrlDataLoad(void) asm("Tz__CmLoad__CtrlDataLoad");
void func_0025ee88(void) asm("func_0025ee88");
void cmload_selhist_leave_all(void) asm("cmload_selhist_leave_all");
u32 func_00287bc0(void) asm("func_00287bc0");
void Tz__MenuBase__SaveMode(void) asm("Tz__MenuBase__SaveMode");
s32 func_00287db0(void) asm("func_00287db0");
s32 func_0028acc8(s32) asm("func_0028acc8");
s32 func_002b55e0(void) asm("func_002b55e0");
void func_002b5af0(void) asm("func_002b5af0");
void Tz__CmSLBase__DeleteSelectorItem(void) asm("Tz__CmSLBase__DeleteSelectorItem");
// Per-frame control of the Load menu: runs the memory card checks and selector and
// returns its state.
/*TARGET 0025da20*/
s32 Tz__CmLoad__Control(void) asm("Tz__CmLoad__Control");
s32 Tz__CmLoad__Control(void) {
    Tz__MenuBase__SaveMode();
    Tz__CmSLBase__DeleteSelectorItem();
    if (func_00287db0()) {
        YI__MCARD__Sync(0);
        if (!func_00233e60()) return 0;
        if (dk_obj2d_is_registered(cm_sl_layout) || func_002b55e0() || func_0028acc8(cm_sl_confirm_sel)) return 0;
        func_002b5af0();
        cmload_selhist_leave_all();
        MENU__pauseExit();
        return 1;
    } else {
        if (dk_obj2d_is_registered(cm_sl_layout) == 0 || func_0023f0c0(cm_sl_layout) == 1) {
            switch (func_00287bc0()) {
            case 1: Tz__CmLoad__CtrlSlot(); break;
            case 2: Tz__CmLoad__CtrlSlotCheck(); break;
            case 4: Tz__CmLoad__CtrlLoadList(); break;
            case 5: case 7: Tz__CmLoad__CtrlErrorConfirm(); break;
            case 11: cmload_ctrl_check_size(); break;
            case 12: Tz__CmLoad__CtrlList(); break;
            case 18: Tz__CmLoad__CtrlDataLoad(); break;
            case 23: func_0025ee88(); break;
            }
        }
    }
    return 0;
}
}  // namespace n0025da20

// 0025dba8 (was src/anon/batch_w16.cpp)
namespace n0025dba8 {
void OvlShop__ItemShop__SetupConfirm(void) asm("OvlShop__ItemShop__SetupConfirm");
void func_00240be0(void) asm("func_00240be0");
void Tz__SelHist__Create(u32, u32, u32) asm("Tz__SelHist__Create");
// Sets up the load screen confirm window and its selection history.
/*TARGET 0025dba8*/
void cmload_setup_confirm(void) asm("cmload_setup_confirm");
void cmload_setup_confirm(void) {
    OvlShop__ItemShop__SetupConfirm();
    func_00240be0();
    Tz__SelHist__Create(0, 0x8a7f, 0);
}
}  // namespace n0025dba8

// 0025dbd8 (was src/anon/batch_wcx2.cpp)
namespace n0025dbd8 {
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
// --------------------
extern s32 D_0035f64c_25d asm("cm_sl_list_sel");
s32 func_00289380_x10468(s32) asm("select_update_input");
s32 func_00287cd0() asm("func_00287cd0");
s32 func_0028acc8_x10470(s32) asm("func_0028acc8");
s32 func_00289310_x10471(s32) asm("func_00289310");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void func_0028abe0_x10473(s32) asm("func_0028abe0");
void func_00287c30() asm("func_00287c30");
s32 func_00287bc0() asm("func_00287bc0");
void func_002b5af0() asm("func_002b5af0");
void func_0028f7e8(s32) asm("func_0028f7e8");
void func_00240be0() asm("func_00240be0");
void Tz__CmSLBase__SetupSlotCheck() asm("Tz__CmSLBase__SetupSlotCheck");
void Tz__SelHist__FadeOut(s32) asm("Tz__SelHist__FadeOut");
void func_00240b90(s32) asm("func_00240b90");
s32 func_0028ae28_x10484(s32, s32) asm("func_0028ae28");
void func_0028ab20_x10485(s32) asm("func_0028ab20");
void func_00287c90(s32) asm("func_00287c90");
void Tz__CmLoad__UpdateHelpMess() asm("Tz__CmLoad__UpdateHelpMess");
void func_0025f610() asm("func_0025f610");
s32 func_00287df0_25d(s32, s32, s32, void (*)(), s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void Tz__CMenuHelp__FadeOut() asm("Tz__CMenuHelp__FadeOut");
void func_00287da0() asm("func_00287da0");
void func_0028aa40(s32) asm("func_0028aa40");
void func_00287c00(s32) asm("func_00287c00");
s32 func_00288040() asm("func_00288040");
void global_zero_4dwords() asm("global_zero_4dwords");
// Control loop of the Load menu slot list: moves the cursor between slots and goes to
// the load check or back.
/*TARGET 0025dbd8*/
void Tz__CmLoad__CtrlSlot() asm("Tz__CmLoad__CtrlSlot");
void Tz__CmLoad__CtrlSlot() {
    s32 r = func_00289380_x10468(D_0035f64c_25d);
    s32 a = func_00287cd0();
    if (a == 2) {
        if (func_0028acc8_x10470(D_0035f64c_25d)) {
            if (r != -1 || func_00289310_x10471(D_0035f64c_25d)) {
                menu_pad_mask_add(0);
                func_0028abe0_x10473(D_0035f64c_25d);
            }
            return;
        }
        func_00287c30();
        if (func_00287bc0() == 2) {
            func_002b5af0();
            func_0028f7e8(1);
            func_00240be0();
            Tz__CmSLBase__SetupSlotCheck();
        }
        return;
    }
    if (r != -1 || func_00289310_x10471(D_0035f64c_25d)) {
        if (!func_0028ae28_x10484(D_0035f64c_25d, 0)) func_0028ab20_x10485(D_0035f64c_25d);
    }
    if (!a && func_0028ae28_x10484(D_0035f64c_25d, 0)) {
        func_00287c90(1);
        Tz__CmLoad__UpdateHelpMess();
    }
    if (!func_00242848(func_00287df0_25d(r, func_00289310_x10471(D_0035f64c_25d), 1, func_0025f610, 1))) {
        switch (r) {
        case -4: case -2:
            Tz__SelHist__FadeOut(0);
            Tz__CMenuHelp__FadeOut();
            func_00287da0();
            break;
        case -3: case -1:
            break;
        case 0: case 1:
            func_00240b90(r);
            func_00287c00(2);
            func_0028aa40(D_0035f64c_25d);
            func_00287c90(1);
            Tz__CMenuHelp__FadeOut();
            break;
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n0025dbd8

// 0025dde8 (was src/anon/batch_w1602.cpp)
namespace n0025dde8 {
extern u32 cm_sl_warning_win asm("cm_sl_warning_win");
s32 Tz__MenuUtil__SprtIsLoop(u32) asm("Tz__MenuUtil__SprtIsLoop");
s32 func_00287cd0(void) asm("func_00287cd0");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_00240ba0(void) asm("func_00240ba0");
s32 func_00287d30(void) asm("func_00287d30");
s32 YI__MCARD__Sync(s32) asm("YI__MCARD__Sync");
s32 YI__MCARD__GetFreeCluster(s32, s32) asm("YI__MCARD__GetFreeCluster");
s32 func_002348a8(s32, s32) asm("func_002348a8");
s32 YI__MCARD__GetCardType(s32, s32) asm("YI__MCARD__GetCardType");
s32 YI__MCARD__GetFormat(s32, s32) asm("YI__MCARD__GetFormat");
void Tz__CmSLBase__SetWarningMess(s32, s32) asm("Tz__CmSLBase__SetWarningMess");
void func_00287d20(s32) asm("func_00287d20");
void Tz__MCard__SetFreeSize(s32) asm("Tz__MCard__SetFreeSize");
s32 func_00288040(void) asm("func_00288040");
void global_zero_4dwords(void) asm("global_zero_4dwords");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00241450(s32) asm("func_00241450");
void Tz__CmSLBase__SetupWarningConfirm(s32) asm("Tz__CmSLBase__SetupWarningConfirm");
void func_00234570(s32, s32) asm("func_00234570");
// Load menu memory card check: syncs with the card and checks its type, format and free
// space, showing the right warning message or going on to the slot list.
/*TARGET 0025dde8*/
void Tz__CmLoad__CtrlSlotCheck(void) asm("Tz__CmLoad__CtrlSlotCheck");
void Tz__CmLoad__CtrlSlotCheck(void) {
    if (!Tz__MenuUtil__SprtIsLoop(cm_sl_warning_win)) return;
    if (func_00287cd0() == 0) func_00287cc0(1);
    s32 slot = func_00240ba0();
    switch (func_00287d30()) {
    case 0:
        if (!YI__MCARD__Sync(0)) {
            s32 n = YI__MCARD__GetFreeCluster(slot, 0);
            s32 m;
            switch (func_002348a8(slot, 0)) {
            case 4:
                Tz__CmSLBase__SetWarningMess(0x8aae, slot);
                n = -1;
                m = 6;
                break;
            default:
                if (YI__MCARD__GetCardType(slot, 0) == 2) goto ok;
            case 3:
                Tz__CmSLBase__SetWarningMess(0xb85d, slot);
                n = -1;
                m = 2;
                break;
            ok:
                m = 5;
                if (YI__MCARD__GetFormat(slot, 0)) {
                    Tz__CmSLBase__SetWarningMess(0x8a89, slot);
                    m = 1;
                }
                break;
            }
            func_00287d20(m);
            Tz__MCard__SetFreeSize(n);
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
        func_00234570(slot, 0);
        break;
    case 5:
        func_00287bd0(11, 0);
        break;
    case 6:
        Tz__CmSLBase__SetupWarningConfirm(0);
        func_00287bd0(7, 0);
        func_00234570(slot, 0);
        break;
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n0025dde8

// 0025dfb0 (was src/anon/batch_w1613.cpp)
namespace n0025dfb0 {
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_00289310(s32) asm("func_00289310");
s32 func_00242848(s32) asm("func_00242848");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_00287c00(s32) asm("func_00287c00");
void func_00287c30(void) asm("func_00287c30");
void func_00287cc0(s32) asm("func_00287cc0");
s32 Tz__MenuBase__PadSE(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
void global_zero_4dwords(void) asm("global_zero_4dwords");
s32 func_00288040(void) asm("func_00288040");
s32 select_update_input(s32) asm("select_update_input");
s32 func_0028acc8(s32) asm("func_0028acc8");
void Tz__SelHist__FadeOut(s32) asm("Tz__SelHist__FadeOut");
// 0x002af0a0: definition moved into src/anon/unit_002aeba0.cpp

s32 func_00233e60(void) asm("func_00233e60");
s32 YI__MCARD__Sync(s32) asm("YI__MCARD__Sync");
s32 func_002348a8(s32, s32) asm("func_002348a8");
void func_00234570(s32, s32) asm("func_00234570");
s32 func_00240ba0(void) asm("func_00240ba0");
void func_00240be0(void) asm("func_00240be0");
void cmload_setup_confirm(void) asm("cmload_setup_confirm");
void func_00287bd0(s32, s32) asm("func_00287bd0");
s32 func_00287c10(void) asm("func_00287c10");
void func_00287d20(s32) asm("func_00287d20");
s32 func_0028abe0(s32) asm("func_0028abe0");
s32 func_0028ae28(s32, s32) asm("func_0028ae28");
void func_0028f7e8(s32) asm("func_0028f7e8");
void func_002b4ee0(void) asm("func_002b4ee0");
void Tz__CmSLBase__LeaveWarningWin(void) asm("Tz__CmSLBase__LeaveWarningWin");
s32 Tz__CmSLBase__isExistWarningWin(void) asm("Tz__CmSLBase__isExistWarningWin");
s32 Tz__CmSLBase__isWarningWinWait(void) asm("Tz__CmSLBase__isWarningWinWait");
void Tz__CmSLBase__ResetWarningWinWait(void) asm("Tz__CmSLBase__ResetWarningWinWait");
void Tz__CmSLBase__SetWarningMess(s32, s32) asm("Tz__CmSLBase__SetWarningMess");
void Tz__CmSLBase__SetupList(void*, s32) asm("Tz__CmSLBase__SetupList");
void func_002b5558(void) asm("func_002b5558");
bool func_002b55e0(void) asm("func_002b55e0");
void func_002b5af0(void) asm("func_002b5af0");
extern u8 D_0035f0b3 asm("D_0035f0b3");
extern s32 cm_sl_confirm_sel asm("cm_sl_confirm_sel");
extern u8 D_00373110[] asm("D_00373110");
// Per-frame control of the load error prompt (card missing or damaged):
// waits for the answer, then retries the card or leaves.
/*TARGET 0025dfb0*/
void Tz__CmLoad__CtrlErrorConfirm(void) asm("Tz__CmLoad__CtrlErrorConfirm");
void Tz__CmLoad__CtrlErrorConfirm(void)
{
    s32 sel;
    s32 st = func_00287cd0();
    if (st == 2) {
        sel = select_update_input(cm_sl_confirm_sel);
        s32 m = func_00287c10();
        s32 r;
        if (m == st) r = func_0028acc8(cm_sl_confirm_sel);
        else r = Tz__CmSLBase__isExistWarningWin();
        if (r) {
            if (sel != -1 || func_00289310(cm_sl_confirm_sel)) {
                if (m == 2) {
                    func_0028abe0(cm_sl_confirm_sel);
                    return;
                }
                Tz__CmSLBase__LeaveWarningWin();
            }
            return;
        }
        bool ok = 1;
        if ((u32)(m - 1) < 2) ok = !func_002b55e0();
        if (ok) {
            sel = 1;
            if (m == sel) {
                YI__MCARD__Sync(0);
                if (!func_00233e60()) return;
            }
            func_00287c30();
            func_00287d20(0);
            s32 t = func_00287bc0();
            if (t == sel) {
                func_002b5af0();
                func_0028f7e8(1);
                cmload_setup_confirm();
            } else if (t == 12) {
                Tz__CmSLBase__SetupList(D_00373110, 1);
            } else if (t == 2) {
                func_00240be0();
            }
            global_zero_4dwords();
        }
        D_0035f0b3 = 1;
        return;
    }
    if (!YI__MCARD__Sync(0)) {
        if (D_0035f0b3) {
            s32 h = func_00240ba0();
            if (func_002348a8(h, 0) != 3) {
                if (func_00287bc0() == 5) {
                    Tz__CmSLBase__SetWarningMess(0x8a89, h);
                    func_00287c00(2);
                    func_0028abe0(cm_sl_confirm_sel);
                    func_002b5558();
                    func_00287cc0(2);
                }
                func_00234570(h, 0);
                return;
            }
            if (func_00287bc0() != 5) {
                Tz__CmSLBase__SetWarningMess(0xb85d, h);
                func_00287bd0(5, func_00287cd0());
                func_00234570(h, 0);
                return;
            }
            func_00234570(h, 0);
        }
        Tz__CmSLBase__ResetWarningWinWait();
    }
    if (Tz__CmSLBase__isWarningWinWait()) return;
    if (st == 0) {
        if (func_0028ae28(cm_sl_confirm_sel, 0)) func_00287cc0(1);
        sel = -1;
    } else {
        sel = select_update_input(cm_sl_confirm_sel);
    }
    s32 k = func_00287bc0();
    if (!func_00242848(Tz__MenuBase__PadSE(sel, func_00289310(cm_sl_confirm_sel), 0, 0, 1))) {
        switch (sel) {
        case -1: break;
        case -2:
        case 0:
            if (k == 10) {
                func_00287c00(12);
            } else {
                func_002b5558();
                func_00287c00(1);
                Tz__SelHist__FadeOut(1);
            }
            func_002b4ee0();
            func_00287cc0(2);
            break;
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n0025dfb0

// 0025e370 (was src/anon/batch_w82.cpp)
namespace n0025e370 {
extern u8 D_00373110[] asm("D_00373110");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 Tz__CmSLBase__isExistWarningWin(void) asm("Tz__CmSLBase__isExistWarningWin");
s32 func_00287c10(void) asm("func_00287c10");
void YI__MCARD__Sync(s32) asm("YI__MCARD__Sync");
s32 func_00233e60(void) asm("func_00233e60");
void func_00287c30(void) asm("func_00287c30");
void func_00287d20(s32) asm("func_00287d20");
s32 func_00287bc0(void) asm("func_00287bc0");
void Tz__CmSLBase__SetupList(u8*, s32) asm("Tz__CmSLBase__SetupList");
void func_00287cc0(s32) asm("func_00287cc0");
void Tz__MCard__SetFreeSize(s32) asm("Tz__MCard__SetFreeSize");
// global_store_half2
void Tz__MCard__SetSizeFullInfo(void) asm("Tz__MCard__SetSizeFullInfo");
void func_002b4ee0(void) asm("func_002b4ee0");
void func_00287c00(s32) asm("func_00287c00");
// Load menu: memory card size check step. Mode 2 waits for the warning window and card
// sync, then moves on (showing the list in mode 12); otherwise sets the needed free size
// to 8000, updates the card info and switches to mode 12.
/*TARGET 0025e370*/
void cmload_ctrl_check_size(void) asm("cmload_ctrl_check_size");
void cmload_ctrl_check_size(void)
{
    s32 v = func_00287cd0();
    if (v == 2) {
        if (Tz__CmSLBase__isExistWarningWin()) return;
        if (func_00287c10() == 1) {
            YI__MCARD__Sync(0);
            if (!func_00233e60()) return;
        }
        func_00287c30();
        func_00287d20(0);
        if (func_00287bc0() == 12) Tz__CmSLBase__SetupList(D_00373110, 1);
        return;
    }
    if (v == 0) func_00287cc0(1);
    Tz__MCard__SetFreeSize(8000);  // global_store_half2
    Tz__MCard__SetSizeFullInfo();
    func_002b4ee0();
    func_00287c00(12);
    func_00287cc0(2);
}
}  // namespace n0025e370

// 0025e450 (was src/anon/batch_w3698.cpp)
namespace n0025e450 {
s32 func_00233e60(void) asm("func_00233e60");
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
void Tz__MCard__SetSizeFullInfo(void) asm("Tz__MCard__SetSizeFullInfo");
void Tz__MCard__SetSaveTime(s32, s32) asm("Tz__MCard__SetSaveTime");
s32 Tz__MCard__ChkFileSize(s32) asm("Tz__MCard__ChkFileSize");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287c00(s32) asm("func_00287c00");
s32 func_00287c10(void) asm("func_00287c10");
void func_00287c30(void) asm("func_00287c30");
void func_00287c90(s32) asm("func_00287c90");
s32 func_00287cd0(void) asm("func_00287cd0");
void func_00287d20(s32) asm("func_00287d20");
s32 func_00287d30(void) asm("func_00287d30");
void global_zero_4dwords(void) asm("global_zero_4dwords");
s32 func_00288040(void) asm("func_00288040");
void func_0028f7e8(s32) asm("func_0028f7e8");
void cmload_setup_confirm(void) asm("cmload_setup_confirm");
void Tz__CmSLBase__SetupWarningConfirm(s32) asm("Tz__CmSLBase__SetupWarningConfirm");
void func_002b4ee0(void) asm("func_002b4ee0");
s32 Tz__CmSLBase__isExistWarningWin(void) asm("Tz__CmSLBase__isExistWarningWin");
s32 func_002b4ff8(void) asm("func_002b4ff8");
void Tz__CmSLBase__SetWarningMess(s32, s32) asm("Tz__CmSLBase__SetWarningMess");
void Tz__CmSLBase__SetupList(void*, s32) asm("Tz__CmSLBase__SetupList");
void func_002b5af0(void) asm("func_002b5af0");
extern u8 D_00373110 asm("D_00373110");
extern s8 D_0035f0b3 asm("D_0035f0b3");
// Per-frame control of the Load slot list: checks the memory card, moves the
// cursor, and opens the confirm prompt when a slot is chosen.
/*TARGET 0025e450*/
void Tz__CmLoad__CtrlLoadList(void) asm("Tz__CmLoad__CtrlLoadList");
void Tz__CmLoad__CtrlLoadList(void)
{
    s32 h = func_00240ba0();
    s32 st = func_00287cd0();
    s32 r;
    if (st == 2) {
        if (Tz__CmSLBase__isExistWarningWin()) return;
        if (func_00287c10() == 1) {
            YI__MCARD__Sync(0);
            if (!func_00233e60()) return;
        }
        func_00287c30();
        func_00287d20(0);
        r = func_00287bc0();
        if (r == 1) {
            func_002b5af0();
            func_0028f7e8(1);
            cmload_setup_confirm();
            return;
        }
        if (r == 12) {
            Tz__MCard__SetSizeFullInfo();
            Tz__CmSLBase__SetupList(&D_00373110, 1);
        }
        return;
    }
    if (!func_002b4ff8()) return;
    if (st == 0) func_00287c90(1);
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
        if (Tz__MCard__UpdateDirInfo() > 0) {
            func_00287d20(12);
            break;
        }
    F:
        func_002b4ee0();
        func_00287c00(12);
        func_00287c90(1);
        break;
    case 12:
        func_00241450(1);
        func_00287d20(13);
        break;
    case 13:
        if (YI__MCARD__Sync(0)) goto C14;
        if (func_00234798()) goto E2;
        func_00287d20(14);
    case 14:
    C14:
        st = Tz__MCard__GetLoadPos();
        if (st < 0) goto F;
        func_00240bc0(st);
        Tz__MCard__MakeFname(st);
        func_00241450(0);
        func_00287d20(15);
        break;
    E2:
        Tz__CmSLBase__SetWarningMess(0x8a8c, h);
        func_00287bd0(7, 0);
        Tz__CmSLBase__SetupWarningConfirm(0);
        D_0035f0b3 = 0;
        goto C14;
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
        Tz__MCard__SetFileInfo(Tz__MCard__GetPos(), 0, 32);
        func_00287d20(12);
        break;
    G:
        Tz__MCard__SetFileInfo(Tz__MCard__GetPos(), 0, 32);
        func_00287d20(12);
        break;
    case 16:
        if (YI__MCARD__Sync(0)) break;
        st = func_00234758();
        if (st == 0) {
            st = Tz__MCard__GetLoadPos();
            func_00240bc0(st);
            Tz__MCard__MakeFname(st);
            Tz__MCard__SetSaveTime(Tz__MCard__GetPos(), 0);
            mcard_read_entry(2, 0, 0);
            func_00287d20(17);
            break;
        }
    K:
        if (st == 1) goto G;
        goto E;
    case 17:
        if (YI__MCARD__Sync(0)) break;
        Tz__MCard__AddDirInfoStat(-1, 2);
        r = YI__MCARD__GetResultRead();
        if (r == 0) {
            func_00287d20(18);
            break;
        }
        if (r == 1) goto G;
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
        st = func_00234758();
        if (st != 0) {
            if (st == 1) goto G;
            goto E;
        }
        func_002349c8(h, 0);
        st = Tz__MCard__ChkFileSize(1) ? 16 : 32;
        Tz__MCard__SetFileInfo(Tz__MCard__GetPos(), 0, st);
        func_00287d20(14);
        break;
    E:
        Tz__CmSLBase__SetWarningMess(0x8a8c, h);
        func_00287bd0(7, 0);
        Tz__CmSLBase__SetupWarningConfirm(0);
        D_0035f0b3 = 0;
        break;
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n0025e450

// 0025e8a0 (was src/anon/batch_w120.cpp)
namespace n0025e8a0 {
s32 select_update_input(u32) asm("select_update_input");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_00287c30(void) asm("func_00287c30");
void func_0028af18(u32, s32) asm("func_0028af18");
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
void func_0028f7e8(s32) asm("func_0028f7e8");
s32 func_0028afa8(u32) asm("func_0028afa8");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void Tz__CMenuHelp__FadeOut(void) asm("Tz__CMenuHelp__FadeOut");
extern u32 cm_sl_list_sel asm("cm_sl_list_sel");
s32 func_00240ba0(void) asm("func_00240ba0");
s32 func_002b55e0(void) asm("func_002b55e0");
void global_obj_teardown(void) asm("global_obj_teardown");
void func_002b5af0(void) asm("func_002b5af0");
void cmload_setup_confirm(void) asm("cmload_setup_confirm");
s32 func_002b5490(void) asm("func_002b5490");
void func_002b54f8(void) asm("func_002b54f8");
void Tz__CmLoad__UpdateHelpMess(void) asm("Tz__CmLoad__UpdateHelpMess");
s32 YI__MCARD__Sync(s32) asm("YI__MCARD__Sync");
s32 func_002348a8(s32, s32) asm("func_002348a8");
void func_00234570(s32, s32) asm("func_00234570");
void Tz__CmSLBase__SetupWarningWin(s32) asm("Tz__CmSLBase__SetupWarningWin");
void Tz__CmSLBase__SetupWarningConfirm(s32) asm("Tz__CmSLBase__SetupWarningConfirm");
void Tz__CmSLBase__SetWarningMess(s32, s32) asm("Tz__CmSLBase__SetWarningMess");
void func_0025f610(void) asm("func_0025f610");
void func_002b5558(void) asm("func_002b5558");
void func_00240bc0(s32) asm("func_00240bc0");
s32 Tz__MCard__isFileUse(s32) asm("Tz__MCard__isFileUse");
void func_00241450(s32) asm("func_00241450");
void func_00287d20(s32) asm("func_00287d20");
// Per-frame control of the Load screen list: moves the cursor, opens the
// confirm prompt for a slot or leaves the screen.
/*TARGET 0025e8a0*/
void Tz__CmLoad__CtrlList(void) asm("Tz__CmLoad__CtrlList");
void Tz__CmLoad__CtrlList(void)
{
    s32 sel = select_update_input(cm_sl_list_sel);
    s32 st = func_00287cd0();
    s32 w = func_00240ba0();
    if (st == 2) {
        if (func_002b55e0()) {
            if (sel != -1 || func_00289310(cm_sl_list_sel)) global_obj_teardown();
            return;
        }
        func_00287c30();
        s32 k = func_00287bc0();
        func_0028af18(cm_sl_list_sel, 115);
        if (k != 1) return;
        func_002b5af0();
        func_0028f7e8(1);
        cmload_setup_confirm();
        return;
    }
    if ((sel != -1 || func_00289310(cm_sl_list_sel)) && !func_002b5490()) func_002b54f8();
    if (st == 0 && func_002b5490()) {
        func_00287c90(1);
        Tz__CmLoad__UpdateHelpMess();
    }
    if (!YI__MCARD__Sync(0)) {
        if (func_002348a8(w, 0) != 3) {
            func_00234570(w, 0);
        } else {
            Tz__CmSLBase__SetupWarningWin(-1);
            Tz__CmSLBase__SetupWarningConfirm(0);
            Tz__CmSLBase__SetWarningMess(0xb85d, w);
            func_00287bd0(5, 0);
            func_00234570(w, 0);
            Tz__CMenuHelp__FadeOut();  // sync_global_index_if_changed
            return;
        }
    }
    if (func_00242848(Tz__MenuBase__PadSE(sel, func_00289310(cm_sl_list_sel), 1, (s32)func_0025f610, 1)) == 0) {
        switch (sel) {
        case -1: break;
        case -4:
            Tz__CMenuHelp__FadeOut();  // sync_global_index_if_changed
            func_00287da0();
            break;
        case -2:
            func_002b5558();
            func_00287c90(1);
            func_00287c00(1);
            Tz__SelHist__FadeOut(1);  // record884_refresh_by_index
            Tz__CMenuHelp__FadeOut();  // sync_global_index_if_changed
            break;
        default:
            if (sel >= 0 && sel < func_0028afa8(cm_sl_list_sel)) {
                func_00240bc0(sel);
                Tz__CmSLBase__SetupWarningWin(-1);
                if (Tz__MCard__isFileUse(sel)) {
                    func_00241450(1);
                    Tz__CmSLBase__SetWarningMess(0x8a91, w);
                    func_00287bd0(18, 0);
                    func_00287d20(50);
                    func_00234570(w, 0);
                }
                Tz__CMenuHelp__FadeOut();  // sync_global_index_if_changed
            }
            break;
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n0025e8a0

// 0025ebb0 (was src/anon/batch_w1609.cpp)
namespace n0025ebb0 {
extern u8 D_0035f0b3 asm("D_0035f0b3");
void continue_save(void) asm("continue_save");
s32 func_00233e60(void) asm("func_00233e60");
s32 YI__MCARD__Sync(s32) asm("YI__MCARD__Sync");
void func_00234570(s32, s32) asm("func_00234570");
s32 func_00234798(void) asm("func_00234798");
s32 YI__MCARD__GetResultRead(void) asm("YI__MCARD__GetResultRead");
void store_globals_two_c(s32, s32) asm("store_globals_two_c");
void Tz__MCard__MakeFname(s32) asm("Tz__MCard__MakeFname");
void Tz__MCard__CopyDataBuff2SaveRam(s32) asm("Tz__MCard__CopyDataBuff2SaveRam");
s32 func_00240ba0(void) asm("func_00240ba0");
s32 Tz__MCard__GetPos(void) asm("Tz__MCard__GetPos");
void func_00241450(s32) asm("func_00241450");
void mcard_read_entry(s32, s32, s32) asm("mcard_read_entry");
void func_00242618(s32, s32) asm("func_00242618");
void config_apply_vibration_sound(void) asm("config_apply_vibration_sound");
void Tz__CmTop__ResetCurPos(void) asm("Tz__CmTop__ResetCurPos");
void cmload_start_fade_out(void) asm("cmload_start_fade_out");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287c00(s32) asm("func_00287c00");
s32 func_00287c10(void) asm("func_00287c10");
void func_00287c30(void) asm("func_00287c30");
void func_00287c90(s32) asm("func_00287c90");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_00287cd0(void) asm("func_00287cd0");
void func_00287d20(s32) asm("func_00287d20");
s32 func_00287d30(void) asm("func_00287d30");
void Tz__CmSLBase__SetupWarningConfirm(s32) asm("Tz__CmSLBase__SetupWarningConfirm");
void func_002b4ee0(void) asm("func_002b4ee0");
s32 Tz__CmSLBase__isExistWarningWin(void) asm("Tz__CmSLBase__isExistWarningWin");
s32 func_002b4ff8(void) asm("func_002b4ff8");
void Tz__CmSLBase__SetWarningMess(s32, s32) asm("Tz__CmSLBase__SetWarningMess");
void Tz__CmSLBase__UpdateListMess(s32) asm("Tz__CmSLBase__UpdateListMess");
// Per-frame control of loading a slot: waits for the memory card read, updates
// the list message and fades out when the load is done.
/*TARGET 0025ebb0*/
void Tz__CmLoad__CtrlDataLoad(void) asm("Tz__CmLoad__CtrlDataLoad");
void Tz__CmLoad__CtrlDataLoad(void)
{
    s32 flag = 0;
    s32 h = func_00240ba0();
    if (func_00287cd0() == 2) {
        if (Tz__CmSLBase__isExistWarningWin()) return;
        if (func_00287c10() == 1) {
            YI__MCARD__Sync(0);
            if (!func_00233e60()) return;
        }
        func_00287c30();
        func_00287d20(0);
        s32 r = func_00287bc0();
        if (r == 12) {
            Tz__CmSLBase__UpdateListMess(1);
            func_00287cc0(0);
        } else if (r == 23) {
            cmload_start_fade_out();
        }
        return;
    }
    if (!func_002b4ff8()) return;
    if (func_00287cd0() == 0) func_00287c90(1);
    switch (func_00287d30()) {
    case 50:
        if (YI__MCARD__Sync(0) == 0) {
            if (func_00234798()) flag = 1;
            else {
                Tz__MCard__MakeFname(Tz__MCard__GetPos());
                func_00241450(0);
                func_00287d20(51);
            }
        }
        break;
    case 52:
        if (YI__MCARD__Sync(0) == 0) {
            if (YI__MCARD__GetResultRead()) flag = 1;
            else {
                Tz__MCard__CopyDataBuff2SaveRam(0);
                config_apply_vibration_sound();
                s32 a = func_00240ba0();
                store_globals_two_c(a, Tz__MCard__GetPos());
                func_00242618(13, 1);
                func_002b4ee0();
                func_00287c00(23);
                func_00287c90(1);
                func_00287d20(0);
                Tz__CmTop__ResetCurPos();
                continue_save();
            }
        }
        break;
    case 51:
        if (YI__MCARD__Sync(0) == 0) {
            if (func_00234798()) flag = 1;
            else {
                Tz__MCard__MakeFname(Tz__MCard__GetPos());
                mcard_read_entry(2, 0, 0);
                func_00287d20(52);
            }
        }
        break;
    }
    if (flag) {
        Tz__CmSLBase__SetupWarningConfirm(0);
        Tz__CmSLBase__SetWarningMess(0x8a8d, h);
        func_00287bd0(7, 0);
        func_00234570(h, 0);
        D_0035f0b3 = 0;
    }
}
}  // namespace n0025ebb0

// 0025ee58 (was src/anon/batch_w1587.cpp)
namespace n0025ee58 {
u8* func_0014aba8(void) asm("func_0014aba8");
void func_0014aa58(void*, s32, s32) asm("func_0014aa58");
void func_00287cc0(s32) asm("func_00287cc0");
/*TARGET 0025ee58*/
void cmload_start_fade_out(void) asm("cmload_start_fade_out");
void cmload_start_fade_out(void) {
    func_0014aa58(func_0014aba8(), 15, 0);
    func_00287cc0(0);
}
}  // namespace n0025ee58

// 0025ee88 (was src/anon/auto80_199_queue.cpp)
namespace n0025ee88 {
u32 cmsave_destroy_windows(void) asm("_Z22cmsave_destroy_windowsv");
// Load menu: when the screen has faded out, closes the menu and destroys its windows.
/*TARGET 0025ee88*/
void func_0025ee88(void) asm("_Z13func_0025ee88v");
void func_0025ee88(void) {
    if ((func_0014aba8()->v252 ^ 4) != 0) {
        return;
    }

    func_00103c80(2);
    D_0035f0b4 = 1;
    func_00287cc0(2);
    func_00287da0();
    cmsave_destroy_windows();
}
}  // namespace n0025ee88

// 0025eee8 (was src/anon/batch_w3862.cpp)
namespace n0025eee8 {
struct W3862Layout;
struct W3862Select;
struct W3862LightCur { u8 pad[0x18c]; s32 item; };
extern W3862Select* cm_sl_list_sel asm("cm_sl_list_sel");
extern W3862Select* cm_sl_confirm_sel asm("cm_sl_confirm_sel");
extern W3862Layout* cm_sl_layout asm("cm_sl_layout");
extern W3862LightCur* cm_sl_light_cur asm("cm_sl_light_cur");
extern s32 cm_sl_lay_unit_seq asm("cm_sl_lay_unit_seq");
extern s32 cm_sl_lay_unit_image asm("cm_sl_lay_unit_image");
extern u16 D_00373130[] asm("D_00373130");
u32 mb_GetMode(void) asm("_ZN2Tz8MenuBase7GetModeEv");
s32 mb_GetNextMode(void) asm("_ZN2Tz8MenuBase11GetNextModeEv");
u32 ci_isPadHelpVisible(void) asm("_ZN2Tz6CmItem16isPadHelpVisibleEv");
s32 obj_isActive(W3862Layout*) asm("_Z22dk_obj2d_is_registeredjjjj");
s32 lay_getNum(W3862Layout*) asm("_ZN2Tz6Layout6getNumEv");
void lay_setNum(W3862Layout*, s32, s32) asm("_ZN2Tz6Layout6setNumEii");
s32 sel_isCreated(W3862Select*) asm("_ZN2Tz6Select9isCreatedEz");
s32 sel_isFadeOut(W3862Select*) asm("_ZN2Tz6Select9isFadeOutEv");
void sel_Start(W3862Select*) asm("_ZN2Tz6Select5StartEz");
s32 sel_GetCurrentItemPtr(W3862Select*) asm("_ZN2Tz6Select17GetCurrentItemPtrEv");
void cmsl_FadeOutWarningWin(void) asm("_ZN2Tz8CmSLBase17FadeOutWarningWinEv");
void cmsl_FadeOutList(void) asm("_ZN2Tz8CmSLBase11FadeOutListEv");
void sh_FadeOutAll(void) asm("_ZN2Tz7SelHist10FadeOutAllEv");
void lc_FadeOut(W3862LightCur*) asm("_ZN2Tz8LightCur7FadeOutEv");
void lc_Leave(W3862LightCur*) asm("_ZN2Tz8LightCur5LeaveEv");
s32 lc_isExist(W3862LightCur*) asm("_ZN2Tz8LightCur7isExistEv");
void help_Leave(void) asm("_ZN2Tz9CMenuHelp5LeaveEv");
void mc_DeleteAll(...) asm("_ZN2Tz10MenuCursor9DeleteAllEz");
s32 slr_GetState(void) asm("_ZN2Tz8Selector8GetStateEv");
void Tz__CmSLBase__DeleteSelectorItem(void) asm("Tz__CmSLBase__DeleteSelectorItem");
s32 Tz__MenuCursor__isExist(s32) asm("Tz__MenuCursor__isExist");
void record408_alloc_init(s32) asm("record408_alloc_init");
void Tz__MenuCursor__Create(s32, s32, s32, W3862Layout*, s32, s32) asm("Tz__MenuCursor__Create");
void Tz__MenuCursor__SetParent(s32, s32) asm("Tz__MenuCursor__SetParent");
void Tz__MenuCursor__SetType(s32, s32) asm("Tz__MenuCursor__SetType");
s32 get_table_entry(s32) asm("get_table_entry");
void Tz__LightCur__Create(W3862LightCur*, s32, s32, s32, W3862Layout*, u16*, s32) asm("Tz__LightCur__Create");
void Tz__LightCur__setParent(W3862LightCur*, s32) asm("Tz__LightCur__setParent");
void Tz__CmLoad__DrawSelector(W3862Select*, u32, s32) asm("Tz__CmLoad__DrawSelector");
static inline s32 W3862_UseSubCursor(W3862Select* sel) {
    if (sel != cm_sl_list_sel && sel_isCreated(cm_sl_list_sel)) return 1;
    return 0;
}
/*TARGET 0025eee8*/
// Menu cursor/light-cursor upkeep for the current menu mode (sibling of Tz__CmSave__Draw).
void Tz__CmLoad__Draw(void) asm("Tz__CmLoad__Draw");
// Menu cursor/light-cursor upkeep for the current menu mode (sibling of Tz__CmSave__Draw).
void Tz__CmLoad__Draw(void) {
    u32 mode = mb_GetMode();
    W3862Select* sel;
    s32 sub;

    if (ci_isPadHelpVisible()) {
        if (obj_isActive(cm_sl_layout)) {
            if (lay_getNum(cm_sl_layout) != 2) lay_setNum(cm_sl_layout, 2, -1);
        }
        if (sel_isCreated(cm_sl_list_sel) && !sel_isFadeOut(cm_sl_list_sel)) sel_Start(cm_sl_list_sel);
        if (sel_isCreated(cm_sl_confirm_sel) && !sel_isFadeOut(cm_sl_confirm_sel)) sel_Start(cm_sl_confirm_sel);
        cmsl_FadeOutList();
        cmsl_FadeOutWarningWin();
        sh_FadeOutAll();
        lc_FadeOut(cm_sl_light_cur);
        help_Leave();
        mc_DeleteAll();
    }
    Tz__CmSLBase__DeleteSelectorItem();
    if (ci_isPadHelpVisible()) return;

    switch (mode) {
    case 1: case 12:
        sel = cm_sl_list_sel;
        break;
    default:
        sel = 0;
        break;
    case 5: case 7: case 11: case 16:
        sel = cm_sl_confirm_sel;
        break;
    }

    if (sel == 0) {
        if (mode == 18) {
            record408_alloc_init(1);
        } else {
            mc_DeleteAll();
        }
        lc_Leave(cm_sl_light_cur);
        return;
    }

    sub = W3862_UseSubCursor(sel);

    if (sel_isCreated(sel) && slr_GetState() == 1) {
        if (!Tz__MenuCursor__isExist(sub)) {
            Tz__MenuCursor__Create(sub, 0, 0, cm_sl_layout, 12, 10);
            Tz__MenuCursor__SetParent(sub, sel_GetCurrentItemPtr(sel));
            if (!lc_isExist(cm_sl_light_cur))
                Tz__LightCur__Create(cm_sl_light_cur, 0x7571, 0, 0, cm_sl_layout, D_00373130, 0);
            if (sub) {
                if (Tz__MenuCursor__isExist(0)) {
                    Tz__MenuCursor__SetType(0, 1);
                } else {
                    Tz__MenuCursor__Create(0, cm_sl_lay_unit_image, cm_sl_lay_unit_seq, cm_sl_layout, 12, 10);
                    Tz__MenuCursor__SetParent(0, sel_GetCurrentItemPtr(cm_sl_list_sel));
                }
            }
            Tz__LightCur__setParent(cm_sl_light_cur, sel_GetCurrentItemPtr(sel));
        } else {
            if (get_table_entry(sub) == 1) Tz__MenuCursor__SetType(sub, 0);
            if (!lc_isExist(cm_sl_light_cur)) {
                Tz__LightCur__Create(cm_sl_light_cur, 0x7571, 0, 0, cm_sl_layout, D_00373130, 0);
                Tz__LightCur__setParent(cm_sl_light_cur, sel_GetCurrentItemPtr(sel));
            }
        }
    } else if (slr_GetState() == 2) {
        if (mb_GetMode() == 16 && mb_GetNextMode() != 12) {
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
            if (sub && sel_isFadeOut(cm_sl_list_sel) && Tz__MenuCursor__isExist(0)) {
                record408_alloc_init(0);
                lc_FadeOut(cm_sl_light_cur);
            }
        }
    }

    if (sub && sel_isCreated(sel) && slr_GetState() == 0 && lc_isExist(cm_sl_light_cur)) {
        s32 item = cm_sl_light_cur->item;
        if (item != sel_GetCurrentItemPtr(sel))
            Tz__LightCur__setParent(cm_sl_light_cur, sel_GetCurrentItemPtr(sel));
    }

    switch (mode) {
    case 0: case 1: case 5: case 7: case 11: case 12: case 16:
        Tz__CmLoad__DrawSelector(sel, mode, sub);
        break;
    }
}
}  // namespace n0025eee8

// 0025f430 (was src/anon/batch_w1598.cpp)
namespace n0025f430 {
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
void Tz__CmLoad__UpdateHelpMess(void) asm("Tz__CmLoad__UpdateHelpMess");
extern u32 cm_sl_light_cur asm("cm_sl_light_cur");
extern u32 cm_sl_list_sel asm("cm_sl_list_sel");
// Load menu: updates the slot list cursor and the message of the selected slot.
/*TARGET 0025f430*/
void Tz__CmLoad__DrawSelector(u32 a0, s32 a1, u32 a2) asm("Tz__CmLoad__DrawSelector");
void Tz__CmLoad__DrawSelector(u32 a0, s32 a1, u32 a2) {
    if (func_00287cd0() != 1) return;
    if (!func_00289310(a0)) return;
    func_002890e0(a0, 1, 2, 0, -1);
    Tz__Select__SetSeqNum(a0, func_002891e8(a0), 1, 1, 2, 0, -1);
    if (a1 == 12 && func_00289358(cm_sl_list_sel)) Tz__CmSLBase__UpdateListMess(1);
    if (Tz__MenuCursor__isExist(a2)) Tz__MenuCursor__SetParent(a2, func_002891d0(a0));
    if (func_0028d6e8(cm_sl_light_cur)) Tz__LightCur__setParent(cm_sl_light_cur, func_002891d0(a0));
    Tz__CmLoad__UpdateHelpMess();
}
}  // namespace n0025f430

// 0025f550 (was src/anon/tiny.cpp)
namespace n0025f550 {
void Tz__SelHist__LeaveAll(void*) asm("_Z21Tz__SelHist__LeaveAllPv");
/*TARGET 0025f550*/
void cmload_selhist_leave_all(BD_VALUE* bd) asm("_Z24cmload_selhist_leave_allP8BD_VALUE");
void cmload_selhist_leave_all(BD_VALUE* bd) { Tz__SelHist__LeaveAll(bd); }
}  // namespace n0025f550

// 0025f568 (was src/anon/batch_w1666.cpp)
namespace n0025f568 {
extern u8 D_0035f0b4 asm("D_0035f0b4");
/*TARGET 0025f568*/
u8 func_0025f568(void) asm("func_0025f568");
u8 func_0025f568(void) { return D_0035f0b4; }
}  // namespace n0025f568

// 0025f578 (was src/anon/batch_w1666.cpp)
namespace n0025f578 {
extern u8 D_0035f0b4 asm("D_0035f0b4");
/*TARGET 0025f578*/
void func_0025f578(void) asm("func_0025f578");
void func_0025f578(void) { D_0035f0b4 = 0; }
}  // namespace n0025f578

// 0025f588 (was src/anon/auto80_199_queue.cpp)
namespace n0025f588 {
// Updates the help text of the load screen depending on the menu mode (slot list,
// confirm or default).
/*TARGET 0025f588*/
u32 Tz__CmLoad__UpdateHelpMess(void) asm("_Z26Tz__CmLoad__UpdateHelpMessv");
u32 Tz__CmLoad__UpdateHelpMess(void) {
    u32 mode = func_00287bc0();

    if (mode == 1) {
        u32 a3 = func_0028b040(cm_sl_list_sel);
        hash_with_seed_choice(cm_save_help_msg_buf, 512, 0xB85B, a3);  // hash_with_seed_choice
        return Tz__CMenuHelp__Create_2(cm_save_help_msg_buf, 1);
    }

    if (mode == 12) {
        return func_00263a58(0x8AA2, 1);
    }

    return func_00263d28();
}
}  // namespace n0025f588

// 0025f610 (was gap)
namespace n0025f610 {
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
struct E32 { u32 a, b, flags; u8 pad[20]; };
E32* func_00241f10() asm("func_00241f10");
void func_002598b8(u32) asm("func_002598b8");
void func_0025d7f8(u32) asm("func_0025d7f8");

struct SlEntV { u32 f_0, f_4, f_8; };
// Returns 1 if the save/load screen should allow the current slot (mode 1, or mode 12
// with a valid slot), else 0.
s32 func_0025f610() asm("func_0025f610");
s32 func_0025f610() {
    s32 r = 1;
    s64 m = func_00287bc0_l();
    if (m != 1) {
        if (m == 12) {
            func_0028b040(cm_sl_list_sel);
            u8* t = (u8*)func_00241f10();
            t += func_0028b040(cm_sl_list_sel) << 5;
            if (!(((SlEntV*)t)->f_8 & 0x10)) r = 0;
        } else r = 0;
    }
    return r;
}

}  // namespace n0025f610

// 0025f698 (was src/anon/tiny.cpp)
namespace n0025f698 {
void cmitem_set_category(s32) asm("cmitem_set_category");
/*TARGET 0025f698*/
// 0022b930: moved to src/sasa/musical_2d.cpp (linked unit)
void cmitem_bd_reset_category(BD_VALUE* bd) asm("_Z24cmitem_bd_reset_categoryP8BD_VALUE");
// 0022b930: moved to src/sasa/musical_2d.cpp (linked unit)
void cmitem_bd_reset_category(BD_VALUE* bd) { cmitem_set_category(0); }
}  // namespace n0025f698

// 0025f6b0 (was src/anon/misc_2.cpp)
namespace n0025f6b0 {
/*TARGET 0025f6b0*/
void func_0025f6b0(void* self) asm("_Z13func_0025f6b0Pv");
void func_0025f6b0(void* self) {}
}  // namespace n0025f6b0

