/*
 * System overview: pause (camp) menu pages: Config, the graphics viewer and the simple status
 *   window (Tz::CmConfig, Tz::CmGra, Tz::SimpleStat).
 * What it does in the game: the Config page lists options with two or more choices and shows the
 *   current setting of each; the graphics viewer runs in its own pause thread until closed; the
 *   simple status window is the small HP/MP box used in menus.
 * Main functions: Tz__CmConfig__FadeOutAll, CmConfig_GetSelSeq, cmconfig_get_option_table and the
 *   list show/hide helpers; Tz__CmGra__Exit/PauseThread and cmgra_control; Tz__SimpleStat__Init/
 *   Exit/Create.
 * Globals: cm_config_work, camp_menu_list_sel, camp_menu_lay, tz_menu_priority.
 * Connections: the camp top menu (CmTop) and the Tz layout and sprite classes.
 */
// Linked unit 0x0027d2e8-0x0027dee8 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../tozawa/cmenu_ability.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../tozawa/cmenu_tutorial.hpp"
#include "../tozawa/cmenu_selector.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../harata/libdk/obj2d.hpp"
#include "../tozawa/cmenu_config.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../tozawa/simple_stat.hpp"
#include "unit_0028f1e0.hpp"

// 0027d2e8 (was src/anon/auto80_199_queue.cpp)
namespace n0027d2e8 {
// Config menu: only when the menu mode is 36, starts closing the config parts and hides the scroll
// bar if it is shown.
/*TARGET 0027d2e8*/
void Tz__CmConfig__FadeOutAll(void) asm("_Z24Tz__CmConfig__FadeOutAllv");
void Tz__CmConfig__FadeOutAll(void) {
    u32 s0 = func_00257770();
    u32 t = func_00287bc0();
    if (t == 36) {
        func_0028dac8(s0, 235);
        if (func_0028be58(camp_menu_scroll_bar) != 0) {
            func_0028bdb8(camp_menu_scroll_bar);
        }
    }
}
}  // namespace n0027d2e8

// 0027d350 (was src/anon/auto80_199_queue.cpp)
namespace n0027d350 {
// Config page: hides the list, its selection and scroll bar.
/*TARGET 0027d350*/
void cmconfig_leave_list(void) asm("_Z19cmconfig_leave_listv");
void cmconfig_leave_list(void) {
    cmtop_leave_list_all();

    if (func_0028acc8(camp_menu_list_sel) != 0) {
        func_0028abe0(camp_menu_list_sel);
    }

    if (func_0028be58(camp_menu_scroll_bar) != 0) {
        func_0028be18(camp_menu_scroll_bar);
    }
}
}  // namespace n0027d350

// 0027d3b0 (was src/anon/auto80_199_queue.cpp)
namespace n0027d3b0 {
// Returns nonzero if any part of the config menu (top objects, the list or the scroll
// bar) is still shown.
/*TARGET 0027d3b0*/
u32 cmconfig_is_exist_list(void) asm("_Z22cmconfig_is_exist_listv");
u32 cmconfig_is_exist_list(void) {
    u32 result = cmtop_any_obj_exists();
    if (result == 0) {
        u32 p = camp_menu_list_sel;
        if (p != 0) {
            result = func_0028acc8(p);
            result = (result != 0);
        }
        if (result == 0) {
            result = func_0028be58(camp_menu_scroll_bar);
            result = (result != 0);
        }
    }
    return result;
}
}  // namespace n0027d3b0

// 0027d408 (was src/tozawa/cmenu_top.cpp)
namespace Tz { // method 0027d408
// record884_type_index
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
// Returns 1 when the pause top menu base sprite plays animation 234.
/*TARGET 0027d408*/
u32 CmTop_isExistListAll() asm("_Z13func_0027d408v");
u32 CmTop_isExistListAll() {
    u32 r16 = CmTop::GetTopBase();
    u32 r2 = dk_obj2d_is_registered(r16);
    u32 r4 = 0u;
    if (r2 != 0u) {
        u32 anim = ((DkSprite*)(r16))->anim;
        anim = (u32)(anim ^ 0x00eau);
        r4 = ((u32)anim < 0x00000001u);
    }
    return r4;
}
}  // Tz

// 0027d450 (was src/anon/batch_w1583_g.cpp)
namespace n0027d450 {
s32 func_00257770(void) asm("func_00257770");
s32 dk_obj2d_is_registered(s32) asm("dk_obj2d_is_registered");
void func_0028da70(s32, s32) asm("func_0028da70");
// Plays animation 234 on the camp config list sprite.
/*TARGET 0027d450*/
void cmconfig_set_list_seq_234(void) asm("cmconfig_set_list_seq_234");
void cmconfig_set_list_seq_234(void) {
    s32 p = func_00257770();
    dk_obj2d_is_registered(p);
    func_0028da70(p, 0xEA);
}
}  // namespace n0027d450

// 0027d488 (was src/tozawa/cmenu_config.cpp)
namespace Tz { // method 0027d488
extern s8* cm_config_work asm("cm_config_work");
u32 func_00257770(...) asm("func_00257770");
// Config page: returns the sprite of the current setting of option `group`.
/*TARGET 0027d488*/
u32 CmConfig_GetSelSeq(s32 group, s32 item) asm("_Z13func_0027d4881a1b");
u32 CmConfig_GetSelSeq(s32 group, s32 item) {
    u32 s0 = (u32)item;
    u32 s1 = (u32)group;
    u32 base = func_00257770();
    u32 t = s1 + s0;
    s1 <<= 2;
    if (t != 9) {
        s1 = (u32)((s32)s1 + (s32)cm_config_work[t]);
    }
    return base + (s1 * 436) + 13840;
}
}  // Tz

// 0027d4f0 (was src/anon/tiny_auto80_queue.cpp)
namespace n0027d4f0 {
extern u8  cm_config_option_values1 asm("cm_config_option_values1");
extern u8  cm_config_option_values2 asm("cm_config_option_values2");
extern u8  cm_config_option_values_default asm("cm_config_option_values_default");
extern u8  cm_config_option_table asm("cm_config_option_table");
// Config menu: returns one of three value tables for an option, picked by the option's kind (1, 2
// or anything else).
/*TARGET 0027d4f0*/
u32 cmconfig_get_option_table(u32 option) asm("_Z25cmconfig_get_option_tablej");
u32 cmconfig_get_option_table(u32 option) {
    s16 v = *(s16*)((u32)&cm_config_option_table + option * 20u);
    if (v == 1) {
        return (u32)&cm_config_option_values1;
    }
    if (v == 2) {
        return (u32)&cm_config_option_values2;
    }
    return (u32)&cm_config_option_values_default;
}
}  // namespace n0027d4f0

// 0027d540 (was src/anon/auto80_199_queue.cpp)
namespace n0027d540 {
/*TARGET 0027d540*/
struct CfgHelpV { u8 p0[12]; u16 f_c; };
// Updates the Config help text for the selected row and its current setting.
void cmconfig_update_help_mess(void) asm("_Z25cmconfig_update_help_messv");
void cmconfig_update_help_mess(void) {
    u32 i = func_0028b040(camp_menu_list_sel);
    s32 t = (s32)(i * 10u);
    s32 n = (s32)cm_config_work[i];
    t += n;
    CfgHelpV* p = (CfgHelpV*)((u32)&cm_config_option_table + ((u32)t << 1));
    func_00263a58(p->f_c, 1);
}
}  // namespace n0027d540

// 0027d598 (was src/anon/batch_w12.cpp)
namespace n0027d598 {
void Tz__CmConfig__UpdateList(void*) asm("Tz__CmConfig__UpdateList");
void cmconfig_update_help_mess(void) asm("cmconfig_update_help_mess");
void Tz__CmConfig__UpdateActive(void) asm("Tz__CmConfig__UpdateActive");
void cmconfig_update_enable_button(s32) asm("cmconfig_update_enable_button");
s32 JmReport_GetData(s16*) asm("_ZN2Tz8JmReport7GetDataEj");
// Camp config: after the cursor moves, updates the list, help text, active entry and enabled buttons.
/*TARGET 0027d598*/
void cmconfig_on_select_change(void* p) asm("cmconfig_on_select_change");
void cmconfig_on_select_change(void* p) {
    Tz__CmConfig__UpdateList(p);
    cmconfig_update_help_mess();
    Tz__CmConfig__UpdateActive();
    cmconfig_update_enable_button(JmReport_GetData((s16*)p));
}
}  // namespace n0027d598

// 0027d5d8 (was src/anon/batch_w320.cpp)
namespace n0027d5d8 {
struct E1e21ef0 { s32 f0; s16 h4; };
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern u32 camp_menu_lay asm("camp_menu_lay");
extern u32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern u32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern u8* cm_top_light_cur asm("cm_top_light_cur");
extern E1e21ef0* D_01e21ef0 asm("D_01e21ef0");
u8* func_00257770(void) asm("func_00257770");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_0028acc8(u32) asm("func_0028acc8");
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
void func_00139510(u8*) asm("func_00139510");
s32 func_002891e8(u32) asm("func_002891e8");
s32 func_0028b038(u32) asm("func_0028b038");
E1e21ef0* cmconfig_get_option_table(s32) asm("cmconfig_get_option_table");
void func_0028d8c0(u8*, s32, u32, u32, u32, s32, s32, s32) asm("func_0028d8c0");
s32 func_0027d488(s32, s32) asm("func_0027d488");
void func_0028dcc0(u8*, s32) asm("func_0028dcc0");
s32 func_00289358(u32) asm("func_00289358");
void func_00138c10(u8*, s32) asm("func_00138c10");
void dk__Obj2D__DoubleSuicideOn(u8*) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(u8*, s32) asm("dk_sprite_set_parent");
u8* func_002891d0(u32) asm("func_002891d0");
void Tz__LightCur__setParent(u8*, s32) asm("Tz__LightCur__setParent");
/*TARGET 0027d5d8*/
// record_set_value_refresh
void Tz__CmConfig__UpdateActive(void) asm("Tz__CmConfig__UpdateActive");
// record_set_value_refresh
void Tz__CmConfig__UpdateActive(void)
{
    u8* base = func_00257770();
    s32 mode = func_00287cd0();
    if (!func_0028acc8(camp_menu_list_sel)) return;
    if (mode == 1) {
        u8* w = base + 816;
        s32 a = func_002891e8(camp_menu_list_sel);
        s32 b = func_0028b038(camp_menu_list_sel);
        D_01e21ef0 = cmconfig_get_option_table(a + b);
        if (!dk_obj2d_is_registered(w)) {
            func_0028d8c0(w, tz_menu_priority + 1, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, D_01e21ef0->h4, -1, 0);
            func_0028dcc0(w, func_0027d488(a, b));
            return;
        }
        s32 cur = ((DkSprite*)(w))->parent;
        if (cur == func_0027d488(a, b) && !func_00289358(camp_menu_list_sel)) return;
        func_00138c10(w, D_01e21ef0->h4);
        ((DkSprite*)(w))->parent = func_0027d488(a, b);
        dk__Obj2D__DoubleSuicideOn(w);
        if (((DkSprite*)(w))->parent) {
            ((DkSprite*)(w))->parent_seq = 0;
            dk__Obj2D__DoubleSuicideOn(w);
            if (((DkSprite*)(w))->parent_seq) dk_sprite_set_parent(w, 0);
        }
        if (!dk_obj2d_is_registered(cm_top_light_cur)) return;
        s32 v = ((DkSprite*)(cm_top_light_cur))->parent;
        if (v == ((DkSprite*)(func_002891d0(camp_menu_list_sel)))->parent) return;
        Tz__LightCur__setParent(cm_top_light_cur, ((DkSprite*)(func_002891d0(camp_menu_list_sel)))->parent);  // record_set_value_refresh
    } else {
        u8* w = base + 816;
        if (dk_obj2d_is_registered(w)) func_00139510(w);
    }
}
}  // namespace n0027d5d8

// 0027d810 (was src/anon/auto80_199_queue.cpp)
namespace n0027d810 {
// Config menu: turns two list buttons off for item 9 and on for others.
/*TARGET 0027d810*/
void cmconfig_update_enable_button(u32 item) asm("_Z29cmconfig_update_enable_buttonj");
void cmconfig_update_enable_button(u32 item) {
    u32 buttonMask = func_0028af88(camp_menu_list_sel);
    if (item == 9) {
        buttonMask &= 0xfff3ffffu;
    } else {
        buttonMask |= 0x000c0000u;
    }
    func_0028af18(camp_menu_list_sel, buttonMask);
}
}  // namespace n0027d810

// 0027d868 (was src/anon/batch_w278.cpp)
namespace n0027d868 {
struct ITbl278 { s16 max; u8 pad[18]; };
extern s32 camp_menu_list_sel asm("camp_menu_list_sel");
extern s8* cm_config_work asm("cm_config_work");
extern ITbl278 cm_config_option_table[] asm("cm_config_option_table");
s32 func_0028b040(s32) asm("func_0028b040");
void YI__VIBRATION__Enable() asm("YI__VIBRATION__Enable");
// set_global_word1
void YI__VIBRATION__Disable() asm("YI__VIBRATION__Disable");
// zero_global_d
void ssl_set_output_mode(s32) asm("ssl_set_output_mode");
// Changes the current Config option by one step in direction `dir`: toggles values such
// as vibration and the sound output mode.
/*TARGET 0027d868*/
void Tz__CmConfig__ChgConfig(u8 dir) asm("Tz__CmConfig__ChgConfig");
void Tz__CmConfig__ChgConfig(u8 dir) {
    s32 k = func_0028b040(camp_menu_list_sel);
    s32 v = cm_config_work[k];
    if (dir) {
        v--;
        if (v < 0) v = cm_config_option_table[k].max - 1;
    } else {
        v++;
        if (!(v < cm_config_option_table[k].max)) v = 0;
    }
    cm_config_work[k] = v;
    if (k == 6) {
        if (cm_config_work[6] == 0) YI__VIBRATION__Enable();  // set_global_word1
        else YI__VIBRATION__Disable();  // zero_global_d
    } else if (k == 7) {
        s8 m = cm_config_work[7];
        if (m == 2) v = 0;
        else v = (m == 1) ? 2 : 1;
        ssl_set_output_mode(v);
    }
    if (k == 0) {
        s8* p = cm_config_work;
        if (p[0] == 1 && p[1] == 1) p[1] = 0;
    } else if (k == 1) {
        s8* p = cm_config_work;
        if (p[0] == 1 && p[1] == 1) p[0] = 0;
    }
}
}  // namespace n0027d868

// 0027d9e8 (was unwritten gap)
namespace n0027d9e8 {
s32 func_0027d9e8(void) asm("func_0027d9e8");
s32 func_0027d9e8(void) { return 0; }
}  // namespace n0027d9e8

// 0027d9f0 (was src/anon/auto80_199_queue.cpp)
namespace n0027d9f0 {
// Record returned by func_00103eb0; the word at 4 is passed to TASK_MANAGER__create_thread.
struct Obj103eb0 { u32 field_0; u32 field_4; };
void Tz__CmGra__PauseThread(u32 a0) asm("_Z22Tz__CmGra__PauseThreadj");
// Creates the help image object for the camp menu.
/*TARGET 0027d9f0*/
void func_0027d9f0(void) asm("_Z13func_0027d9f0v");
void func_0027d9f0(void) {
    TzHeapHolder* root = (TzHeapHolder*)(*(u32*)&dk_obj2d_heap);
    u32 obj = (u32)root->heap;
    u32 fn = **(u32**)obj;
    u32 s0 = ((u32 (*)(u32, u32, u32))fn)(obj, 832, 0);
    u32 v = Tz__HelpGra__HelpGra(s0);
    D_0035f238 = s0;
    v = func_00103eb0();
    TASK_MANAGER__create_thread(((Obj103eb0*)v)->field_4, 0, 2000, (u32)Tz__CmGra__PauseThread, 4096);
    dk__allFadeDisable();
}
}  // namespace n0027d9f0

// 0027da60 (was src/anon/auto80_199_queue.cpp)
namespace n0027da60 {
// Leaves the camp menu graphics view: re-enables fades and deletes the current graphics
// object.
/*TARGET 0027da60*/
void Tz__CmGra__Exit(void) asm("_Z15Tz__CmGra__Exitv");
void Tz__CmGra__Exit(void) {
    dk__allFadeEnable();

    u32 p = D_0035f238;
    if (p != 0) {
        u32 vt = *(u32*)p;
        u32 fn = ((u32*)vt)[4];
        ((void (*)(u32))fn)(p);
        D_0035f238 = 0;
    }

    D_0035f23c = 0;
    D_0035f240 = 0;
}
}  // namespace n0027da60

// 0027dab8 (was src/anon/auto80_199_queue.cpp)
namespace n0027dab8 {
// Runs the camp menu graphics viewer in its own pause thread until it closes.
/*TARGET 0027dab8*/
void Tz__CmGra__PauseThread(u32 task) asm("_Z22Tz__CmGra__PauseThreadj");
void Tz__CmGra__PauseThread(u32 task) {
    func_00102448(task, 1);
    Tz__CmGra__Setup();
    func_00242618(11, 1);
    while (true) {
        YI__IMAGE_CACHE__Clear();  // clear_64_entries_24
        if (cmgra_control() != 0) {
            break;
        }
        func_0027dbd8();
        func_00102448(task, 0);
    }
}
}  // namespace n0027dab8

// 0027db28 (was src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n0027db28 {
u32 func_00290668(u32, u32, u32, u32) asm("_Z13func_00290668jjjj");
extern u8 D_0035f238 asm("D_0035f238");
extern u8 D_0035f240 asm("D_0035f240");
extern u8 D_0035f23c asm("D_0035f23c");
/*TARGET 0027db28*/
u32 Tz__CmGra__Setup(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z16Tz__CmGra__Setupjjjj");
u32 Tz__CmGra__Setup(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_00290668(((u32)(*(u32*)((u32)((u32)&D_0035f238)))), ((u32)(*(u32*)((u32)((u32)&D_0035f240)))), ((u32)(*(u32*)((u32)((u32)&D_0035f23c)))), 0x00000000u);
}
}  // namespace n0027db28

// 0027db58 (was src/anon/batch_w59.cpp)
namespace n0027db58 {
// 0x00263960: definition moved into src/anon/unit_002632d0.cpp

// --- 0027db58
u8* func_00167f18(u32) asm("func_00167f18");
// Record returned by func_00167f18(0); bits 2-3 of the doubleword at 8 are tested.
struct Obj167f18 { u8 pad_0[8]; u64 field_8; };
u32 func_00287db0(void) asm("func_00287db0");
u32 func_00290740(u32) asm("func_00290740");
void MENU__pauseExit(void) asm("MENU__pauseExit");
void func_00242618(u32, u32) asm("func_00242618");
void func_00287da0(void) asm("func_00287da0");
extern u32 D_0035f238 asm("D_0035f238");
// Camp menu graphics viewer control: exits the pause when done, or closes on the cancel
// button.
/*TARGET 0027db58*/
u32 cmgra_control(void) asm("cmgra_control");
u32 cmgra_control(void) {
    Obj167f18* o = (Obj167f18*)func_00167f18(0);
    if (func_00287db0()) {
        if (func_00290740(D_0035f238)) return 0;
        MENU__pauseExit();
        return 1;
    }
    if (o->field_8 & 0xc) {
        func_00242618(9, 1);
        func_00287da0();
    }
    return 0;
}
}  // namespace n0027db58

// 0027dbd8 (was src/anon/tiny_auto80_queue.cpp)
namespace n0027dbd8 {
extern u32 D_0035f238 asm("D_0035f238");
u32 func_00287db0(...) asm("func_00287db0");
u32 func_0028dac8(...) asm("func_0028dac8");
// Config menu: when the menu is in its active state, sets a part of the config layout to
// state 1.
/*TARGET 0027dbd8*/
u32 func_0027dbd8(u32 a0, u32 a1) asm("_Z13func_0027dbd8jj");
u32 func_0027dbd8(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15;
    r2 = ((u32(*)())func_00287db0)();
    r5 = (u32)((s32)0u + (1));
    if (r2 != 0u) {
        r4 = D_0035f238;
        r2 = ((u32(*)(u32,u32))func_0028dac8)(r4, r5);
    }
    return r2;
}
}  // namespace n0027dbd8

// 0027dc08 (was src/anon/tiny_more2.cpp)
namespace n0027dc08 {
extern u32 D_0035f23c asm("D_0035f23c");
extern u32 D_0035f240 asm("D_0035f240");
/*TARGET 0027dc08*/
// 0x00258d40: definition moved into src/anon/unit_002588e8.cpp

void set_pair_globals(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z16set_pair_globalsjjjj");
// 0x00258d40: definition moved into src/anon/unit_002588e8.cpp

void set_pair_globals(u32 first,u32 second,u32 a2,u32 a3) { (void)a2; (void)a3; D_0035f240 = first; D_0035f23c = second; }
}  // namespace n0027dc08

// 0027dc20 (was src/anon/auto200_999.cpp)
namespace n0027dc20 {
extern u32 D_0035f23c asm("D_0035f23c");
extern u32 D_0035f240 asm("D_0035f240");
/*TARGET 0027dc20*/
void Tz__CmGra__GetData(u32 *outFirst, u32 *outSecond) asm("_Z18Tz__CmGra__GetDataPjS_");
void Tz__CmGra__GetData(u32 *outFirst, u32 *outSecond) {
    *outFirst = D_0035f240;
    *outSecond = D_0035f23c;
}
}  // namespace n0027dc20

// 0027dc40 (was src/anon/batch_w84.cpp)
namespace n0027dc40 {
typedef void (*VFn)(void*);
struct VObj { VFn* vt; };
// 0x0026eae8: definition moved into src/anon/unit_0026c450.cpp

// Creates the manager object and a 4-element array of 5116-byte entries.
struct Heap20 { u8 _0[20]; VObj* a; };
extern Heap20* dk_obj2d_heap asm("dk_obj2d_heap");
extern void* dk_sprite_vtable[] asm("dk_sprite_vtable");
extern void* simple_stat_sprite asm("simple_stat_sprite");
extern u8* simple_stat_work asm("simple_stat_work");
extern u8 simple_stat_index asm("simple_stat_index");
extern u8 D_0035f24d asm("D_0035f24d");
extern u8 D_0035f24e asm("D_0035f24e");
void func_00239700(void*) asm("func_00239700");
u32 func_00103570(void) asm("func_00103570");
u8* func_001063f0(u32, u32) asm("func_001063f0");
void func_003237e0(void*) asm("func_003237e0");
typedef u8* (*AllocFn)(void*, u32, u32);
// Inits the simple status display: creates its sprite and 4 work blocks, and clears the
// selected indexes (0xff).
/*TARGET 0027dc40*/
void Tz__SimpleStat__Init(void) asm("Tz__SimpleStat__Init");
void Tz__SimpleStat__Init(void) {
    VObj* h = dk_obj2d_heap->a;
    u8* o = ((AllocFn*)h->vt)[0](h, 408, 0);
    ((DkSprite*)(o))->flags = 0;
    *(void**)o = dk_sprite_vtable;
    func_00239700(((DkSprite*)(o))->seq);
    simple_stat_sprite = o;
    u8* m = func_001063f0(20468, func_00103570());
    *(u32*)m = 4;
    u8* arr = m + 4;
    u8* q = arr;
    for (s32 i = 3; i != -1; i--) {
        func_003237e0(q);
        q += 5116;
    }
    simple_stat_work = arr;
    simple_stat_index = 0xff;
    D_0035f24d = 0xff;
    D_0035f24e = 0xff;
}
}  // namespace n0027dc40

// 0027dd18 (was src/anon/batch_w1603.cpp)
namespace n0027dd18 {
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
void func_00239870(void*) asm("_ZN2YI8SEQUENCED1Ev");
u8 dk__Obj2D__dtor_base(void*) asm("dk__Obj2D__dtor_base");
void dk__Sprite__dtor(void*) asm("dk__Sprite__dtor");
struct Poly {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~Poly();
};
struct X : Poly { u8 pad[432]; };
struct Y : Poly { u8 pad[404]; };
struct X0 {
    u8 pad[436];
    ~X0() { *(void**)this = dk_sprite_vtable; func_00239870(pad + 24); dk__Obj2D__dtor_base(this); }
};
struct Y0 {
    u8 pad[408];
    ~Y0() { dk__Sprite__dtor(this); }
};
struct Group {
    X0 m0;
    Y0 m436;
    Y a844[2];
    Y a1660[2];
    X a2476[3];
    X a3784[3];
    u8 tail[24];
};
extern Poly* simple_stat_sprite asm("simple_stat_sprite");
extern Group* simple_stat_work asm("simple_stat_work");
extern s8 simple_stat_index asm("simple_stat_index");
extern s8 D_0035f24d asm("D_0035f24d");
extern s8 D_0035f24e asm("D_0035f24e");
// Frees the simple status sprite and work area and resets its indexes.
/*TARGET 0027dd18*/
void Tz__SimpleStat__Exit(void) asm("Tz__SimpleStat__Exit");
void Tz__SimpleStat__Exit(void) {
    if (simple_stat_sprite) { delete simple_stat_sprite; simple_stat_sprite = 0; }
    if (simple_stat_work) { delete[] simple_stat_work; simple_stat_work = 0; }
    simple_stat_index = -1;
    D_0035f24d = -1;
    D_0035f24e = -1;
}
}  // namespace n0027dd18


// 0027dee8 (was whole asm src/anon/batch_w3904.s; O22 2026-11-26)
// Status panel builder: name, frame, then per row a label, a value text and (style 0 / 5) a bar and a gauge.
// The value colour and the gauge id are one variable (d); the MP label id and MP gauge id are variables (mp, g99), so
// the early if-conversion sees registers; the bar/gauge calls read the three resource handles through reference
// accessors (loop.c hoists them like retail). The label-text row test is a signed int flag tested with < 1: gcc
// predicts it not taken (row 0 rare), which gives retail's block frequencies (s4/s5 global-alloc tie).
namespace n0027dee8 {
struct W1714Spr {
    u8 pad0[0x18];
    u8 seq[0x180];
};
struct W1714Obj {
    u8 pad0[0x18];
    u8 seq[0x180];
    char* text;      // 0x198
    u8 pad19c[0xc];
    s32 size;        // 0x1a8
    u8 pad1ac[4];
    s32 mode;        // 0x1b0
};
struct W1714Panel {
    W1714Obj name;        // 0x000
    W1714Spr frame;       // 0x1b4
    W1714Spr bar[2];      // 0x34c
    W1714Spr gauge[2];    // 0x67c
    W1714Obj label[3];    // 0x9ac
    W1714Obj value[3];    // 0xec8
    char str[3][8];       // 0x13e4
};
struct W1714Pos { s16 x; s16 y; s16 z; };

s32 Tz__SimpleStat__isExist(void) asm("Tz__SimpleStat__isExist");
void Tz__SimpleStat__UpdateNum(void) asm("Tz__SimpleStat__UpdateNum");
s32 func_00281100(s32) asm("func_00281100");
char* func_00281140(s32, s32) asm("func_00281140");
void func_0028d8c0(void*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void func_0028d980(void*, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d980");
void func_0028dcc0(void*, void*) asm("func_0028dcc0");
s32 func_0023aa18(void*) asm("func_0023aa18");
s32 func_0023aa38(void*) asm("func_0023aa38");
s32 func_0023aa58(void*) asm("func_0023aa58");
s32 func_0023aa78(void*) asm("func_0023aa78");
s32 func_0023aa98(void*) asm("func_0023aa98");
void func_00138c68(void*, s32, s32) asm("func_00138c68");
void func_00139620(void*) asm("func_00139620");
void func_001395f8(void*) asm("func_001395f8");
s32 func_00257140(s32) asm("func_00257140");
char* YS__MESSAGE__Get(u32) asm("YS__MESSAGE__Get");
extern s32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern s32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern s32 cm_top_party_info asm("cm_top_party_info");
extern s32 camp_menu_lay asm("camp_menu_lay");
extern W1714Obj* simple_stat_sprite asm("simple_stat_sprite");
extern W1714Panel* simple_stat_work asm("simple_stat_work");
extern s8 simple_stat_index asm("simple_stat_index");
extern s8 D_0035f24d asm("D_0035f24d");
extern s8 D_0035f24e asm("D_0035f24e");
extern const s32 D_00374044 asm("D_00374044");
extern const s32 D_00374048 asm("D_00374048");
extern const W1714Pos simple_stat_table[] asm("simple_stat_table");
extern const s16 D_00374060[] asm("D_00374060");
extern const u16 D_00374070[] asm("D_00374070");

static inline s32& W1714R0() { return camp_menu_lay_unit_image; }
static inline s32& W1714R1() { return camp_menu_lay_unit_seq; }
static inline s32& W1714R2() { return camp_menu_lay; }
static inline void W1714SetText(W1714Obj* o, char* s) { o->text = s; }
static inline void W1714SetSize(W1714Obj* o, s32 v) { o->size = v; }
static inline void W1714SetMode(W1714Obj* o, s32 v) { o->mode = v; }
// Creates the small status window (HP, MP and similar) using the given layout,
// style and type: sets up its texts, numbers and mode.
void Tz__SimpleStat__Create(s32 layout, s32 style, s32 type) asm("Tz__SimpleStat__Create");
void Tz__SimpleStat__Create(s32 layout, s32 style, s32 type) {
    s32 i;
    s32 count;
    s32 h;
    s32 w;
    s32 size;
    s32 px;
    s32 py;
    s32 lh;
    s32 n;
    s32 j;
    s32 x, y, t, c, d;
    s32 mp, g99;

    mp = 0xb9fe;
    g99 = 99;
    Tz__SimpleStat__isExist();
    simple_stat_index = layout;
    D_0035f24d = style;
    D_0035f24e = type;
    if (type == 4) {
        count = func_00281100(cm_top_party_info);
    } else {
        count = 1;
    }
    func_0028d8c0(simple_stat_sprite, 0x753b, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay,
                  simple_stat_table[simple_stat_index].x, simple_stat_table[simple_stat_index].z, 0);
    h = func_0023aa78(simple_stat_sprite->seq);
    w = func_0023aa98(simple_stat_sprite->seq);
    for (i = 0; i < count; i++) {
        func_0028d980(&simple_stat_work[i], 0x753c, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay,
                      (D_0035f24d != 5) ? D_00374044 : D_00374048, -1, -1, 0);
        if (simple_stat_index == 0) {
            y = 0;
            x = w * (count - i);
        } else {
            y = h * (i / 2);
            x = w * (i % 2);
        }
        func_00138c68(&simple_stat_work[i], x, y);
        func_00139620(&simple_stat_work[i]);
        func_0028dcc0(&simple_stat_work[i], simple_stat_sprite);
        if (type == 4) {
            t = i;
        } else {
            t = D_0035f24e;
        }
        W1714SetText(&simple_stat_work[i].name, func_00281140(cm_top_party_info, t));
        W1714SetMode(&simple_stat_work[i].name, 2);
        func_0028d8c0(&simple_stat_work[i].frame, 0x753c, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay,
                      D_00374060[D_0035f24d], -1, 0);
        func_00139620(&simple_stat_work[i].frame);
        func_0028dcc0(&simple_stat_work[i].frame, &simple_stat_work[i]);
        px = func_0023aa18(simple_stat_work[i].frame.seq);
        py = func_0023aa38(simple_stat_work[i].frame.seq);
        size = func_0023aa58(simple_stat_work[i].frame.seq);
        lh = func_0023aa78(simple_stat_work[i].frame.seq);
        n = 3;
        if (D_0035f24d != 0) {
            n = 1;
        }
        for (j = 0; j < n; j++) {
            if (D_0035f24d == 0) {
                if (j == 0) {
                    c = d = 2;
                } else if (j == 1) {
                    c = d = 4;
                } else {
                    c = d = 6;
                }
            } else {
                c = 0;
                d = 2;
            }
            func_0028d980(&simple_stat_work[i].label[j], 0x753c, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay,
                          func_00257140(c), -1, -1, 0);
            func_00139620(&simple_stat_work[i].label[j]);
            y = lh * j;
            func_00138c68(&simple_stat_work[i].label[j], 0, y);
            W1714SetSize(&simple_stat_work[i].label[j], size);
            func_001395f8(&simple_stat_work[i].label[j]);
            func_0028dcc0(&simple_stat_work[i].label[j], &simple_stat_work[i].frame);
            if (D_0035f24d == 0) {
                s32 z = j != 0;
                if (z < 1) {
                    t = D_00374070[0];
                } else {
                    t = (j == 1) ? 0xb9fd : mp;
                }
            } else {
                t = D_00374070[D_0035f24d];
            }
            y += py;
            W1714SetText(&simple_stat_work[i].label[j], YS__MESSAGE__Get(t));
            func_0028d980(&simple_stat_work[i].value[j], 0x753c, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay,
                          func_00257140(d), -1, -1, 0);
            func_00139620(&simple_stat_work[i].value[j]);
            func_00138c68(&simple_stat_work[i].value[j], px, y);
            W1714SetSize(&simple_stat_work[i].value[j], size);
            func_001395f8(&simple_stat_work[i].value[j]);
            func_0028dcc0(&simple_stat_work[i].value[j], &simple_stat_work[i].frame);
            simple_stat_work[i].str[j][0] = 0;
            W1714SetText(&simple_stat_work[i].value[j], simple_stat_work[i].str[j]);
            W1714SetMode(&simple_stat_work[i].value[j], 1);
            func_0028dcc0(&simple_stat_work[i].value[j], &simple_stat_work[i].frame);
            t = j;
            switch (D_0035f24d) {
            case 0:
                c = 95;
                if (j == 0) continue;
                d = (j == 1) ? 98 : g99;
                t = j - 1;
                break;
            case 5:
                c = 97;
                d = 96;
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            default:
                c = -1;
                d = 100;
                break;
            }
            if (c >= 0) {
                func_0028d8c0(&simple_stat_work[i].bar[t], 0x753c, W1714R0(), W1714R1(), W1714R2(), c, -1, 0);
                func_00139620(&simple_stat_work[i].bar[t]);
                y = lh * j;
                func_00138c68(&simple_stat_work[i].bar[t], 0, y);
                func_0028dcc0(&simple_stat_work[i].bar[t], &simple_stat_work[i].frame);
            }
            func_0028d8c0(&simple_stat_work[i].gauge[t], 0x753d, W1714R0(), W1714R1(), W1714R2(), d, -1, 0);
            func_00139620(&simple_stat_work[i].gauge[t]);
            y = lh * j;
            func_00138c68(&simple_stat_work[i].gauge[t], 0, y);
            func_0028dcc0(&simple_stat_work[i].gauge[t], &simple_stat_work[i].frame);
        }
    }
    Tz__SimpleStat__UpdateNum();
}
}  // namespace n0027dee8
