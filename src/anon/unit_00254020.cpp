/*
 * System overview: the camp (pause) menu's top page.
 * What it does in the game: builds and runs the top page of the pause menu: the list of menu
 * entries, the party panel, munny and play time, the help message line, shortcut info, pad help
 * and warning windows; it also initialises the menu system's sub-pages.
 * Main class: Tz::CmTop (Setup, SetupTop, SetupPartyObj, Control, CtrlTop, Draw, DrawSelector,
 * UpdateHelpMess, SetupWarningWin/SetupWarningConfirm, CreatePadHelp, LeaveAll, PauseThread,
 * GetCurPos/GetCurTopPos, GetItemFontColor).
 * Globals: menu work data around 0x35ef60-0x35f064; warning-window positions 0x372a00/0x372a08.
 * Connections: Tz::MenuCursor, Tz::LightCur, Tz::Select, Tz::ScrollBar, Tz::CmParty, Tz::CmStat,
 * Tz::CmConfig, Tz::CmTutorial, Tz::ChgMember, Tz::ChgWeapon, Tz::CMData; dk::Sprite and
 * dk::Obj2D for drawing; YI::SEQUENCE; entry points are in unit_002530c8.cpp.
 */
// Linked unit 0x00253ba8-0x002582f8 (0x253ba8 and 0x2581b0 were whole asm).
#include "../common/types.h"
#include "../tozawa/cmenu_selector.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../harata/libdk/obj2d.hpp"
#include "../harata/libdk/sprite.hpp"
#include <stdarg.h>
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../tozawa/menu_sound.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "unit_00265580_structs.hpp"  // DkSpriteMessage, DkSprite, TzLayoutHead
#include "../ishi/sequence_obj.h"      // YiSequence (YI::SEQUENCE)
#include "unit_00254020_structs.hpp"
#include "unit_002588e8_structs.hpp"   // TzObj2DHead
#include "tiny_auto80_queue_objs.hpp"  // Ta80Vtbl, Ta80Sys

// Warning-window position pairs camp_warning_window_pos0 / camp_warning_window_pos1 (also viewed as Pt8 / P257 below).
struct CmWarnPos { s16 field_0; s16 field_2; s16 field_4; s16 field_6; };

// 00253ba8 (was whole asm, src/anon/batch_w3908.s)
// Menu system init. Plain C++ once it is written with real classes: virtual Alloc calls, class
// operator new / new[] and inline constructors (the C-style emulation with function-pointer
// structs never scheduled the allocator loads like retail), globals reset in address order.
namespace n00253ba8 {
struct Heap3ba8 { virtual void* Alloc(u32 size, void* ra); };
struct Sys3ba8 { u8 pad[20]; Heap3ba8* heap; };
extern Sys3ba8* dk_obj2d_heap asm("dk_obj2d_heap");
extern Heap3ba8* menu_allocator asm("menu_allocator");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_sprite_message_vtable[] asm("dk_sprite_message_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 D_0035ef60 asm("D_0035ef60");
extern s32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern s32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern s32 D_0035ef6c asm("D_0035ef6c");
extern s16 cm_top_enabled_selectors asm("cm_top_enabled_selectors");
void func_00177710(void) asm("func_00177710");
void func_001a3710(void) asm("func_001a3710");
void func_00287b18(s32, s32) asm("func_00287b18");
void Tz__CMData__FreeDataIdx(s32) asm("Tz__CMData__FreeDataIdx");
void Tz__CmComm__DataLoad(s32) asm("Tz__CmComm__DataLoad");
void Tz__MenuCursor__SetPri(s32, s32) asm("Tz__MenuCursor__SetPri");
s32 func_001a8bd0(s32) asm("func_001a8bd0");
void func_00280eb0(void*, s32) asm("func_00280eb0");
void item_info_ctor_b(void*) asm("item_info_ctor_b");
s32 func_00103570(void) asm("func_00103570");
void* func_001063c0(u32, s32) asm("func_001063c0");
void itemstat_ctor_b(void*) asm("itemstat_ctor_b");
void* Tz__Select__Alloc(u32) asm("Tz__Select__Alloc");
void select_init_with_tables(void*, s32, s32) asm("select_init_with_tables");
void func_00239700(void*) asm("func_00239700");
void Tz__ScrollBar__ctor(void*) asm("Tz__ScrollBar__ctor");
void func_0028d140(void*) asm("func_0028d140");
void func_0031a838(void*) asm("func_0031a838");
void sa__MUSICAL_SCORE2__init(void*) asm("sa__MUSICAL_SCORE2__init");
void cmnewflg_create_work(void) asm("cmnewflg_create_work");
void cmitem_bd_reset_category(void) asm("cmitem_bd_reset_category");
void func_002675e8(void) asm("func_002675e8");
void Tz__CmParty__Init(void) asm("Tz__CmParty__Init");
void Tz__CmStat__Init(void) asm("Tz__CmStat__Init");
void cmcustom_reset_and_init(void) asm("cmcustom_reset_and_init");
void cmability_reset_and_init(void) asm("cmability_reset_and_init");
void Tz__CmConfig__Init(void) asm("Tz__CmConfig__Init");
void Tz__CmTutorial__Init(void) asm("Tz__CmTutorial__Init");
void Tz__UnitLoad__Init(s32) asm("Tz__UnitLoad__Init");
void Tz__ItemPicDraw__Init(void) asm("Tz__ItemPicDraw__Init");
void Tz__SimpleStat__Init(void) asm("Tz__SimpleStat__Init");
void Tz__ChgMember__Init(void) asm("Tz__ChgMember__Init");
void Tz__ChgWeapon__Init(void) asm("Tz__ChgWeapon__Init");
void Tz__ChgWeapon__SetPause(void) asm("Tz__ChgWeapon__SetPause");
void Tz__CmTop__ChkCurPos(void) asm("Tz__CmTop__ChkCurPos");
void Tz__CmTop__SaveOrgInfo(void) asm("Tz__CmTop__SaveOrgInfo");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
s32 Tz__CmTutorial__isNewGet(void) asm("Tz__CmTutorial__isNewGet");
struct Th3ba8 { s32 f0; s32 f4; };
Th3ba8* func_00103eb0(void) asm("func_00103eb0");
void Tz__CmTop__PauseThread(void) asm("Tz__CmTop__PauseThread");
void TASK_MANAGER__create_thread(s32, s32, s32, void (*)(void), s32) asm("TASK_MANAGER__create_thread");

// Allocated from the main heap; the allocator gets this function's return address.
struct MainObj {
    static void* operator new(u32 size) { return menu_allocator->Alloc(size, __builtin_return_address(0)); }
};
// Allocated from the menu system's own heap.
struct MenuObj {
    static void* operator new(u32 size) { return dk_obj2d_heap->heap->Alloc(size, 0); }
    static void* operator new[](u32 size) { return dk_obj2d_heap->heap->Alloc(size, 0); }
};
// 408-byte sequence holder (vtable 0x347e60, YI::SEQUENCE at +24). The destructor makes new[] keep a count.
struct Seq408 : MenuObj, DkSprite {  // dk::Sprite (DkSprite) built in place; MenuObj only supplies operator new
    Seq408() { flags = 0; vt = (u32*)dk_sprite_vtable; func_00239700(&seq); }
    ~Seq408();
};
struct Seq436 : MenuObj {
    void* vt; u8 pad4[8]; s32 f12; u8 pad16[8]; u8 seq[384]; s32 f408; u8 pad412[24];
    Seq436() { vt = dk_obj2d_vtable; func_0031a838(&f12); vt = dk_sprite_vtable; func_00239700(seq); f408 = 0; vt = dk_sprite_message_vtable; }
};
struct Obj88 : MainObj { u8 b[88]; Obj88(s32 x) { func_00280eb0(this, x); } };
struct Obj4196 : MainObj { u8 b[4196]; Obj4196() { item_info_ctor_b(this); } void func_00281f40(Obj88*) asm("func_00281f40"); };
struct Lay11084 { u8 b[11084]; Lay11084() { itemstat_ctor_b(this); } static void* operator new(u32 n, s32 sys) { return func_001063c0(n, sys); } };
struct Obj56 { u8 b[56]; Obj56(s32 a, s32 c) { select_init_with_tables(this, a, c); } static void* operator new(u32 n) { return Tz__Select__Alloc(n); } };
struct Obj52 : MainObj { u8 b[52]; Obj52() { Tz__ScrollBar__ctor(this); } };
struct Obj444 : MenuObj { u8 b[444]; Obj444() { func_0028d140(this); } };
struct Lay47212 { u8 b[47212]; Lay47212() { sa__MUSICAL_SCORE2__init(this); } static void* operator new(u32 n, s32 sys) { return func_001063c0(n, sys); } };

extern Obj88* cm_top_party_info asm("cm_top_party_info");
extern Obj4196* D_0035f014 asm("D_0035f014");
extern Lay11084* D_0035f018 asm("D_0035f018");
extern Obj56* camp_menu_list_sel asm("camp_menu_list_sel");
extern Obj56* camp_menu_sub_sel asm("camp_menu_sub_sel");
extern Obj56* camp_menu_confirm_sel asm("camp_menu_confirm_sel");
extern Seq408* D_0035f028 asm("D_0035f028");
extern Seq408* D_0035f02c asm("D_0035f02c");
extern Seq408* D_0035f030 asm("D_0035f030");
extern Seq436* cm_top_seq asm("cm_top_seq");
extern Lay47212* cm_top_list_buffer asm("cm_top_list_buffer");
extern s32 camp_menu_lay asm("camp_menu_lay");
extern s32 D_0035f040 asm("D_0035f040");
extern s32 D_0035f044 asm("D_0035f044");
extern s32 cm_top_time_draw asm("cm_top_time_draw");
extern Obj52* camp_menu_scroll_bar asm("camp_menu_scroll_bar");
extern Obj444* cm_top_light_cur asm("cm_top_light_cur");
extern u8 D_0035f054 asm("D_0035f054");
extern u8 D_0035f055 asm("D_0035f055");
extern u8 D_0035f057 asm("D_0035f057");
extern u8 D_0035f05b asm("D_0035f05b");
extern u8 D_0035f05c asm("D_0035f05c");

// Opens the camp (pause) menu top page: frees and reloads the menu data, resets the page
// state, sets the cursor priority and creates the party info, item and new-flag work
// objects.
/*TARGET 00253ba8*/
void camp_menu_top_open(void) asm("camp_menu_top_open");
void camp_menu_top_open(void) {
    func_00177710();
    func_001a3710();
    func_00287b18(38, 3);
    Tz__CMData__FreeDataIdx(2);
    Tz__CmComm__DataLoad(2);

    camp_menu_lay_unit_seq = 0;
    camp_menu_lay_unit_image = 1;
    D_0035ef6c = 31;
    camp_menu_lay = 0;
    D_0035f040 = 0;
    D_0035f044 = 0;
    cm_top_time_draw = 0;
    camp_menu_scroll_bar = 0;
    cm_top_light_cur = 0;
    D_0035f054 = 0;
    D_0035f055 = 1;
    D_0035f057 = 0;

    Tz__MenuCursor__SetPri(30026, -1);
    cm_top_party_info = new Obj88(func_001a8bd0(-1));
    D_0035f014 = new Obj4196;
    D_0035f018 = new (func_00103570()) Lay11084;
    D_0035f014->func_00281f40(cm_top_party_info);
    camp_menu_list_sel = new Obj56(38, 1);
    camp_menu_sub_sel = new Obj56(38, 1);
    camp_menu_confirm_sel = new Obj56(38, 0);
    D_0035f028 = new Seq408[3];
    D_0035f02c = new Seq408;
    D_0035f030 = new Seq408;
    camp_menu_scroll_bar = new Obj52;
    cm_top_light_cur = new Obj444;
    cm_top_seq = new Seq436;
    cm_top_list_buffer = new (func_00103570()) Lay47212;
    cmnewflg_create_work();
    cmitem_bd_reset_category();
    func_002675e8();
    Tz__CmParty__Init();
    Tz__CmStat__Init();
    cmcustom_reset_and_init();
    cmability_reset_and_init();
    Tz__CmConfig__Init();
    Tz__CmTutorial__Init();
    Tz__UnitLoad__Init(0);
    Tz__ItemPicDraw__Init();
    Tz__SimpleStat__Init();
    Tz__ChgMember__Init();
    Tz__ChgWeapon__Init();
    Tz__ChgWeapon__SetPause();
    Tz__CmTop__ChkCurPos();
    Tz__CmTop__SaveOrgInfo();
    func_00287bd0(0, 0);
    func_00287cc0(0);
    D_0035ef60 = 0;
    cm_top_enabled_selectors = 0;
    D_0035f05b = Tz__CmTutorial__isNewGet() != 0;
    D_0035f05c = 0;
    TASK_MANAGER__create_thread(func_00103eb0()->f4, 0, 2000, Tz__CmTop__PauseThread, 4096);
}
}  // namespace n00253ba8

// 00254020 (was src/anon/batch_w1616.cpp)
namespace n00254020 {
struct VT4020 {
    void* f0;
    void (*f4)(void*, void*);
    void* f8;
    void (*fC)(void*);
    void (*f10)(void*);
};
struct VO4020 { VT4020* vt; };
extern u8 D_0035f055 asm("D_0035f055");
extern u8 D_0035ef60 asm("D_0035ef60");
extern u8 D_0035f05b asm("D_0035f05b");
extern VO4020* menu_allocator asm("menu_allocator");
extern u8* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern void* cm_top_party_info asm("cm_top_party_info");
extern void* D_0035f014 asm("D_0035f014");
extern void* D_0035f018 asm("D_0035f018");
extern void* camp_menu_list_sel asm("camp_menu_list_sel");
extern void* camp_menu_sub_sel asm("camp_menu_sub_sel");
extern void* camp_menu_confirm_sel asm("camp_menu_confirm_sel");
extern u8* D_0035f028 asm("D_0035f028");
extern VO4020* D_0035f02c asm("D_0035f02c");
extern VO4020* D_0035f030 asm("D_0035f030");
extern VO4020* cm_top_seq asm("cm_top_seq");
extern u8* cm_top_list_buffer asm("cm_top_list_buffer");
extern VO4020* camp_menu_lay asm("camp_menu_lay");
extern VO4020* D_0035f040 asm("D_0035f040");
extern void* D_0035f044 asm("D_0035f044");
extern void* cm_top_time_draw asm("cm_top_time_draw");
extern void* camp_menu_scroll_bar asm("camp_menu_scroll_bar");
extern VO4020* cm_top_light_cur asm("cm_top_light_cur");
void partyinfo_bd_destroy(void*) asm("partyinfo_bd_destroy");
void itemstat_dtor_b(void*) asm("itemstat_dtor_b");
void func_00106420(void*) asm("func_00106420");
void item_info_dtor(void*) asm("item_info_dtor");
void func_00288b00(void*) asm("func_00288b00");
void Tz__Select__Free(void*) asm("Tz__Select__Free");
void party_exit_three_parts(void*) asm("party_exit_three_parts");
void dk__Sprite__dtor_2(void*) asm("dk__Sprite__dtor_2");
void dk__Sprite__dtor(void*) asm("dk__Sprite__dtor");
void func_00239870(void*) asm("func_00239870");
void Tz__MunnyDraw__dtor(void*) asm("Tz__MunnyDraw__dtor");
void obj_release_via_vtable(void*) asm("obj_release_via_vtable");
void Tz__ScrollBar__dtor(void*) asm("Tz__ScrollBar__dtor");
void cmnewflg_commit_temp_flags(void) asm("cmnewflg_commit_temp_flags");
void cmcustom_exit_and_reset(void) asm("cmcustom_exit_and_reset");
void func_0025f6b0(void) asm("func_0025f6b0");
void Tz__CmEquip__Exit(void) asm("Tz__CmEquip__Exit");
void Tz__CmParty__Exit(void) asm("Tz__CmParty__Exit");
void Tz__CmStat__Exit(void) asm("Tz__CmStat__Exit");
void cmability_bd_exit(void) asm("cmability_bd_exit");
void Tz__CmConfig__Exit(void) asm("Tz__CmConfig__Exit");
void cm_tutorial_destroy(void) asm("cm_tutorial_destroy");
void Tz__SelHist__Exit(void) asm("Tz__SelHist__Exit");
void Tz__CMenuHelp__Exit(void) asm("Tz__CMenuHelp__Exit");
void Tz__UnitLoad__Exit(void) asm("Tz__UnitLoad__Exit");
void Tz__ItemPicDraw__Exit(void) asm("Tz__ItemPicDraw__Exit");
void Tz__SimpleStat__Exit(void) asm("Tz__SimpleStat__Exit");
void Tz__ChgWeapon__Exit(void) asm("Tz__ChgWeapon__Exit");
void Tz__ChgMember__Exit(void) asm("Tz__ChgMember__Exit");
void YS__PARTY__MenuOut(void) asm("YS__PARTY__MenuOut");
void ExitPartyImpl_4020(void) asm("_ZN2Tz5CmTop13ExitPartyImplEz");
// Closes the pause menu top page: frees the party info, item info, sprites,
// munny display, scroll bar and every sub page (equip, party, status, custom,
// abilities), and commits the "new" flags.
/*TARGET 00254020*/
void ExitPartyImpl_4020(void) asm("_ZN2Tz5CmTop13ExitPartyImplEz");
void ExitPartyImpl_4020(void) {
    void* p;
    u8* o;
    u8* q;
    u8* r;

    D_0035f055 = 1;
    D_0035ef60 = 0;
    D_0035f05b = 0;
    p = cm_top_party_info;
    if (p) {
        partyinfo_bd_destroy(p);
        menu_allocator->vt->f4(menu_allocator, p);
        cm_top_party_info = 0;
    }
    p = D_0035f018;
    if (p) {
        itemstat_dtor_b(p);
        func_00106420(p);
        D_0035f018 = 0;
    }
    p = D_0035f014;
    if (p) {
        item_info_dtor(p);
        menu_allocator->vt->f4(menu_allocator, p);
        D_0035f014 = 0;
    }
    p = camp_menu_list_sel;
    if (p) {
        func_00288b00(p);
        Tz__Select__Free(p);
        camp_menu_list_sel = 0;
    }
    p = camp_menu_sub_sel;
    if (p) {
        func_00288b00(p);
        Tz__Select__Free(p);
        camp_menu_sub_sel = 0;
    }
    p = camp_menu_confirm_sel;
    if (p) {
        func_00288b00(p);
        Tz__Select__Free(p);
        camp_menu_confirm_sel = 0;
    }
    if (D_0035f02c) {
        D_0035f02c->vt->f10(D_0035f02c);
        D_0035f02c = 0;
    }
    if (D_0035f028) {
        q = D_0035f028 + ((s32*)D_0035f028)[-1] * 408;
        for (;;) {
            r = D_0035f028;
            if (r == q) break;
            q -= 408;
            (*(VT4020**)q)->fC(q);
        }
        {
            VO4020* a = *(VO4020**)(dk_obj2d_heap + 20);
            a->vt->f4(a, r - 4);
        }
        D_0035f028 = 0;
    }
    if (D_0035f030) {
        D_0035f030->vt->f10(D_0035f030);
        D_0035f030 = 0;
    }
    if (cm_top_seq) {
        cm_top_seq->vt->f10(cm_top_seq);
        cm_top_seq = 0;
    }
    o = cm_top_list_buffer;
    if (o) {
        party_exit_three_parts(o + 0xb350);
        if (o + 0x87d0) {
            q = o + 0xae10;
            {
                u8* e = o + 0x87d0;
            l1:
                if (e == q) goto l1x;
                q -= 408;
                (*(VT4020**)q)->fC(q);
                goto l1;
            l1x:;
            }
        }
        if (o + 24304) {
            q = o + 0x87d0;
            {
                u8* e = o + 24304;
            l2:
                if (e == q) goto l2x;
                q -= 436;
                (*(VT4020**)q)->fC(q);
                goto l2;
            l2x:;
            }
        }
        if (o + 13840) {
            q = o + 24304;
            {
                u8* e = o + 13840;
            l3:
                if (e == q) goto l3x;
                q -= 436;
                (*(VT4020**)q)->fC(q);
                goto l3;
            l3x:;
            }
        }
        if (o + 3376) {
            q = o + 13840;
            {
                u8* e = o + 3376;
            l4:
                if (e == q) goto l4x;
                q -= 436;
                (*(VT4020**)q)->fC(q);
                goto l4;
            l4x:;
            }
        }
        dk__Sprite__dtor_2(o + 2940);
        dk__Sprite__dtor_2(o + 2504);
        dk__Sprite__dtor_2(o + 2068);
        dk__Sprite__dtor_2(o + 1632);
        dk__Sprite__dtor(o + 1224);
        dk__Sprite__dtor(o + 816);
        dk__Sprite__dtor(o + 408);
        *(u32*)o = (u32)dk_sprite_vtable;
        func_00239870(o + 24);
        *(u32*)o = (u32)dk_obj2d_vtable;
        func_00106420(o);
        cm_top_list_buffer = 0;
    }
    if (camp_menu_lay) {
        camp_menu_lay->vt->f10(camp_menu_lay);
        camp_menu_lay = 0;
    }
    if (D_0035f040) {
        D_0035f040->vt->f10(D_0035f040);
        D_0035f040 = 0;
    }
    p = D_0035f044;
    if (p) {
        Tz__MunnyDraw__dtor(p);
        menu_allocator->vt->f4(menu_allocator, p);
        D_0035f044 = 0;
    }
    p = cm_top_time_draw;
    if (p) {
        obj_release_via_vtable(p);
        menu_allocator->vt->f4(menu_allocator, p);
        cm_top_time_draw = 0;
    }
    p = camp_menu_scroll_bar;
    if (p) {
        Tz__ScrollBar__dtor(p);
        menu_allocator->vt->f4(menu_allocator, p);
        camp_menu_scroll_bar = 0;
    }
    if (cm_top_light_cur) {
        cm_top_light_cur->vt->f10(cm_top_light_cur);
        cm_top_light_cur = 0;
    }
    cmnewflg_commit_temp_flags();
    cmcustom_exit_and_reset();
    func_0025f6b0();
    Tz__CmEquip__Exit();
    Tz__CmParty__Exit();
    Tz__CmStat__Exit();
    cmability_bd_exit();
    Tz__CmConfig__Exit();
    cm_tutorial_destroy();
    Tz__SelHist__Exit();
    Tz__CMenuHelp__Exit();
    Tz__UnitLoad__Exit();
    Tz__ItemPicDraw__Exit();
    Tz__SimpleStat__Exit();
    Tz__ChgWeapon__Exit();
    Tz__ChgMember__Exit();
    YS__PARTY__MenuOut();
}
}  // namespace n00254020

// 00254508 (was unwritten gap)
namespace n00254508 {
extern u8 D_0035f05b asm("D_0035f05b");
void camp_menu_top_open(void) asm("camp_menu_top_open");
s32 func_0026d818(void) asm("func_0026d818");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
// Opens the pause top menu in mode 20 or 21, depending on a menu check.
void func_00254508(void) asm("func_00254508");
void func_00254508(void) {
    camp_menu_top_open();
    func_00287bd0(func_0026d818() ? 21 : 20, 0);
    func_00287cc0(0);
    D_0035f05b = 0;
}
}  // namespace

// 00254550 (was src/tozawa/cmenu_top.cpp)
namespace Tz { namespace n00254550 { // method (was CmTop::ExitParty)
/*TARGET 00254550*/
u32 CmTop_ExitParty() asm("_ZN2Tz5CmTop9ExitPartyEv");
u32 CmTop_ExitParty() { return CmTop::ExitPartyImpl(); }
} }  // Tz

// 00254568 (was src/anon/batch_w1595.cpp)
namespace n00254568 {
// 0x00252ad8: definition moved into src/anon/unit_00250fb8.cpp

s32 func_00281100(s32) asm("func_00281100");
s32 func_002811b0(s32, s32) asm("func_002811b0");
s32 func_001058e8() asm("func_001058e8");
u16* YS__SAVERAM_BATTLE__get_partram(s32, s32) asm("YS__SAVERAM_BATTLE__get_partram");
void Tz__ChgWeapon__SetOrg(s32, s32, u32) asm("Tz__ChgWeapon__SetOrg");
s32 func_00281480(s32, s32) asm("func_00281480");
s32 func_002815b8() asm("func_002815b8");
s32 func_00281388(s32) asm("func_00281388");
u32 func_002814b0(s32) asm("func_002814b0");
extern s32 cm_top_party_info asm("cm_top_party_info");
// Pause top menu: remembers each party member's current weapon and equipment so changes
// can be detected on exit.
/*TARGET 00254568*/
void Tz__CmTop__SaveOrgInfo(void) asm("Tz__CmTop__SaveOrgInfo");
void Tz__CmTop__SaveOrgInfo(void) {
    s32 i = 0;
    s32 n = func_00281100(cm_top_party_info);
    for (; i < n; i++) {
        s32 e = func_002811b0(cm_top_party_info, i);
        Tz__ChgWeapon__SetOrg(e, 0, *YS__SAVERAM_BATTLE__get_partram(func_001058e8() + 9456, e));
        if (func_00281480(cm_top_party_info, i)) {
            s32 o = func_002815b8();
            if (func_00281388(o)) Tz__ChgWeapon__SetOrg(e, 1, func_002814b0(o));
        }
    }
}
}  // namespace n00254568

// 00254648 (was src/anon/batch_w99.cpp)
namespace n00254648 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct V13f6 {
    f32 x, y, z, w;
    V13f6() {}
    V13f6(const V13f6& o) { QCOPY(this, &o); }
    V13f6& operator=(const V13f6& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
    V13f6& operator*=(f32 s)
    {
        asm("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
            : : "r"(this), "f"(s) : "$8", "memory");
        return *this;
    }
    V13f6& operator+=(const V13f6& o)
    {
        asm("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
            : : "r"(this), "r"(&o) : "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline V13f6 operator-(const V13f6& a, const V13f6& b)
{
    V13f6 r;
    asm("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
        : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
extern u8 D_0035f05c asm("D_0035f05c");
extern u32 cm_top_party_info asm("cm_top_party_info");
void Tz__CmComm__DataLoadWait(s32, u32) asm("Tz__CmComm__DataLoadWait");
void cmtop_set_lead_text(void) asm("cmtop_set_lead_text");
void func_00274ea0(void) asm("func_00274ea0");
void func_00170888(u32) asm("func_00170888");
u32 func_00103570(void) asm("func_00103570");
void func_00274ee8(u32) asm("func_00274ee8");
void Tz__JmNewInfo__Init(void) asm("Tz__JmNewInfo__Init");
u8 Tz__JmNewInfo__isAnyNew(void) asm("Tz__JmNewInfo__isAnyNew");
void func_002a9d30(void) asm("func_002a9d30");
void func_00274f50(void) asm("func_00274f50");
void func_00102448(u32, s32) asm("func_00102448");
void Tz__CmTop__Setup(void) asm("Tz__CmTop__Setup");
void func_00242618(s32, s32) asm("func_00242618");
s32 Tz__ChgMember__isInitInfo(void) asm("Tz__ChgMember__isInitInfo");
s32 func_002938e0(void) asm("func_002938e0");
s32 func_002938f0(void) asm("func_002938f0");
u32 func_00293bc0(void) asm("func_00293bc0");
void partyinfo_rebuild(u32, u32) asm("partyinfo_rebuild");
void Tz__ChgMember__SetInitInfo(void) asm("Tz__ChgMember__SetInitInfo");
void YI__IMAGE_CACHE__Clear(void) asm("YI__IMAGE_CACHE__Clear");
// clear_64_entries_24
void Tz__ChgWeapon__Update(void) asm("Tz__ChgWeapon__Update");
s32 Tz__CmTop__Control(void) asm("Tz__CmTop__Control");
void Tz__CmTop__Draw(void) asm("Tz__CmTop__Draw");
// Thread that runs the camp (pause) menu: waits for data loading, sets the lead text,
// checks the Journal for new entries and runs the menu loop.
/*TARGET 00254648*/
void Tz__CmTop__PauseThread(u32 a) asm("Tz__CmTop__PauseThread");
void Tz__CmTop__PauseThread(u32 a)
{
    Tz__CmComm__DataLoadWait(2, a);
    cmtop_set_lead_text();
    func_00274ea0();
    func_00170888(a);
    func_00274ee8(func_00103570());
    Tz__JmNewInfo__Init();
    D_0035f05c = Tz__JmNewInfo__isAnyNew();
    func_002a9d30();
    func_00274f50();
    func_00102448(a, 1);
    Tz__CmTop__Setup();
    func_00242618(11, 1);
    for (;;) {
        if (!Tz__ChgMember__isInitInfo() && func_002938e0() && func_002938f0()) {
            partyinfo_rebuild(cm_top_party_info, func_00293bc0());
            Tz__ChgMember__SetInitInfo();
        }
        YI__IMAGE_CACHE__Clear();  // clear_64_entries_24
        Tz__ChgWeapon__Update();
        if (Tz__CmTop__Control()) break;
        Tz__CmTop__Draw();
        func_00102448(a, 0);
    }
}
}  // namespace n00254648

// 00254770 (was src/anon/batch_wcx2.cpp)
// shared by the functions below (was copied into each namespace)
struct VecD;
struct VA14;
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));

namespace n00254770 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
// 0x00226478: definition moved into src/anon/unit_00224780.cpp

// ---- 00254770
struct AllocVt254 { void* (*alloc)(void* self, u32 size, void* ra); };
struct AllocObj254 { AllocVt254* vt; };
struct Holder254 { u8 pad[20]; AllocObj254* al; };
extern u8 D_0035f057 asm("D_0035f057");
extern u8* g_menuObj254 asm("camp_menu_lay");
extern u8* D_0035f040 asm("D_0035f040");
extern void* g_sel0_254 asm("D_0035f044");
extern void* g_sel1_254 asm("cm_top_time_draw");
extern u32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern u32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern u32 D_0035f018 asm("D_0035f018");
extern Holder254* dk_obj2d_heap asm("dk_obj2d_heap");
extern AllocObj254* menu_allocator asm("menu_allocator");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern u8 D_0035ebb8[] asm("D_0035ebb8");
extern u8 D_00372988[] asm("D_00372988");
extern u8 D_00372a18[] asm("D_00372a18");
extern u8 cm_top_font_color_seq_table[] asm("cm_top_font_color_seq_table");
extern u8 D_003729a8[] asm("D_003729a8");
extern u8 D_003729b0[] asm("D_003729b0");
extern u8 D_003729b8[] asm("D_003729b8");
extern u8 D_00372990[] asm("D_00372990");
extern u8 D_00372998[] asm("D_00372998");
extern u16 D_00372aa6 asm("D_00372aa6");
u8* menu_alloc_caller(u32 size) asm("menu_alloc_caller");
void func_0031a838(u8* p) asm("func_0031a838");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(u8* p) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
// obj_ctor_36eac8
void YI__LAYOUT__LAYOUT(u8* p) asm("YI__LAYOUT__LAYOUT");
// obj_ctor_36eae8
void Tz__MenuUtil__CreateLay(u8* a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i) asm("Tz__MenuUtil__CreateLay");
void Tz__Layout__SetImageCache(u8* p) asm("Tz__Layout__SetImageCache");
void func_00290cf0(u32 a, u8* b, u32 c, u32 d, s32 e, u8* f, u8* g) asm("func_00290cf0");
void Tz__SelHist__Init(u32 a, u32 b, u8* c, u8* d, u8* e) asm("Tz__SelHist__Init");
void Tz__CMenuHelp__Init(u32 a, u32 b, u8* c, u8* d, u8* e) asm("Tz__CMenuHelp__Init");
// store_globals_and_init
void func_002590b0(u8* a, u32 b, u8* c, u8* d, u8* e, s32 f, u32 g, u32 h) asm("func_002590b0");
u8* GetLayout254(u8* p) asm("func_0023f1b0");
u32 func_0023c4b8(u8* p, u32 a) asm("func_0023c4b8");
u32 func_00236ca8(u32 p, u32 a) asm("func_00236ca8");
void Tz__MunnyDraw__MunnyDraw(void* p, u32 a, u32 b, u8* c) asm("Tz__MunnyDraw__MunnyDraw");
void Tz__MunnyDraw__Create(void* p, u32 a, u32 b, u32 c, u32 d) asm("Tz__MunnyDraw__Create");
void Tz__TimeDraw__TimeDraw(void* p, u32 a, u32 b, u32 c, u8* d) asm("Tz__TimeDraw__TimeDraw");
void Tz__TimeDraw__Create(void* p, u32 a, u32 b, u32 c, u32 d) asm("Tz__TimeDraw__Create");
void unitload_init_buffers(void) asm("unitload_init_buffers");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_0028fb28(u32 a, u32 b) asm("func_0028fb28");
void func_00257050(u32 a, u32 b, u32 c) asm("func_00257050");
void Tz__CmParty__Setup(void) asm("Tz__CmParty__Setup");
void func_0026c9c8(void) asm("func_0026c9c8");
void Tz__CmTop__SetupTop(void) asm("Tz__CmTop__SetupTop");
s32 func_002887c8(void) asm("func_002887c8");
void cmtop_restore_top_page(void) asm("cmtop_restore_top_page");
void func_002551a8(void) asm("func_002551a8");
void func_00288750(void (*fn)(void)) asm("func_00288750");
static inline void* Alloc254(u32 size) { return menu_allocator->vt->alloc(menu_allocator, size, __builtin_return_address(0)); }
/*TARGET 00254770*/
// Build the menu layout objects for this screen and start its fade.
void Tz__CmTop__Setup(void) asm("Tz__CmTop__Setup");
// Build the menu layout objects for this screen and start its fade.
void Tz__CmTop__Setup(void) {
    D_0035f057 = 0;
    u8* o = menu_alloc_caller(160);
    *(u8**)o = dk_obj2d_vtable;
    func_0031a838(o + 12);
    *(u8**)o = tz_layout_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(o + 24);  // obj_ctor_36eac8
    YI__LAYOUT__LAYOUT(o + 48);  // obj_ctor_36eae8
    g_menuObj254 = o;
    AllocObj254* al = dk_obj2d_heap->al;
    u8* m = (u8*)al->vt->alloc(al, 76, 0);
    ((TzObj2DHead*)m)->field_c = 0;
    *(u8**)m = D_0035ebb8;
    D_0035f040 = m;
    Tz__MenuUtil__CreateLay(g_menuObj254, 30002, 0, 0, 0, 1, 0, 0, 0);
    Tz__Layout__SetImageCache(g_menuObj254);
    func_00290cf0(D_0035f018, g_menuObj254, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, tz_menu_priority + 3, D_00372a18, cm_top_font_color_seq_table);
    Tz__SelHist__Init(camp_menu_lay_unit_seq, camp_menu_lay_unit_image, g_menuObj254, D_003729a8, D_003729b0);
    Tz__CMenuHelp__Init(camp_menu_lay_unit_seq, camp_menu_lay_unit_image, g_menuObj254, D_00372988, D_003729b8);  // store_globals_and_init
    func_002590b0(D_0035f040, 30003, g_menuObj254, D_00372988, D_00372990, -1, 0, 0);
    u32 seq = func_0023c4b8(GetLayout254(g_menuObj254), camp_menu_lay_unit_image);
    TzLayoutHead* lay = (TzLayoutHead*)GetLayout254(g_menuObj254);
    u32 id = camp_menu_lay_unit_seq;
    u32 img = func_00236ca8((u32)lay->image_freeze, id);
    void* p = Alloc254(20);
    Tz__MunnyDraw__MunnyDraw(p, 31, 51, D_00372998);
    g_sel0_254 = p;
    Tz__MunnyDraw__Create(p, 30011, seq, img, 0);
    p = Alloc254(20);
    Tz__TimeDraw__TimeDraw(p, 31, 71, 61, D_00372998 + 6);
    g_sel1_254 = p;
    Tz__TimeDraw__Create(p, 30011, seq, img, 0);
    unitload_init_buffers();
    s32 mode = func_00287bc0();
    if (mode == 20 || mode == 21) {
        func_0028fb28(0, D_00372aa6);
        func_00257050(0, 3, 0);
        if (mode == 20) Tz__CmParty__Setup();
        else func_0026c9c8();
    } else {
        Tz__CmTop__SetupTop();
    }
    if (func_002887c8()) {
        cmtop_restore_top_page();
        D_0035f057 = 1;
        func_00288750(func_002551a8);
    }
}
}  // namespace n00254770

// 00254ab8 (was src/anon/batch_wcx2.cpp)
namespace n00254ab8 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
// 0x002d0290: definition moved into src/anon/unit_002cf260.cpp

// ---- 00254ab8
struct ListVt254 { void* f[6]; void (*setItem)(void* self, s32 i, u32 a, s32 b, s32 c, s32 y, u32 col); };
struct List254 { ListVt254* vt; };
extern u8* D_0035f02c asm("D_0035f02c");
extern u8* D_0035f030_4ab8 asm("D_0035f030");
extern void* D_0035f010_4ab8 asm("cm_top_party_info");
extern u32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern u32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern u32 camp_menu_lay asm("camp_menu_lay");
extern u8 D_0035f056 asm("D_0035f056");
extern u8 D_0035ef60 asm("D_0035ef60");
extern u32 D_00372974 asm("D_00372974");
extern u32 D_00372970 asm("D_00372970");
s32 func_00139d78_4ab8(u8* p) asm("dk_obj2d_is_registered");
void func_0028d8c0(u8* q, s32 id, u32 a, u32 b, u32 c, s32 d, s32 e, s32 f) asm("func_0028d8c0");
u8* func_00256b68_4ab8(s32 a) asm("func_00256b68");
List254* func_00287dc0_4ab8(void) asm("func_00287dc0");
void func_0023d808(List254* l, s32 id) asm("func_0023d808");
s32 func_00281100_4ab8(void* p) asm("func_00281100");
s32 get_entry20_field16(void* p, s32 i) asm("get_entry20_field16");
// get_entry20_field16
s32 func_00281538(void* p, s32 i) asm("func_00281538");
s32 Tz__MenuObj__isActive(List254* l, s32 i) asm("Tz__MenuObj__isActive");
s32 party_info_entry_field4(void* p, s32 i) asm("party_info_entry_field4");
u32 func_00281238(void* p, s32 i) asm("func_00281238");
s32 func_0027aa78(void) asm("func_0027aa78");
void func_0023e858(List254* l, s32 i, f32 f) asm("func_0023e858");
void func_0023e8b8(List254* l, s32 i, f32 f) asm("func_0023e8b8");
void func_0023e8d8(List254* l, s32 i, f32 f) asm("func_0023e8d8");
s32 func_002811b0(void* p, s32 i) asm("func_002811b0");
void Tz__MenuObj__SetHidePartAll(List254* l, s32 i, s32 a, s32 b) asm("Tz__MenuObj__SetHidePartAll");
void store_byte_2912(List254* l, s32 i, s32 k) asm("store_byte_2912");
// store_byte_2912
void Tz__MenuObj__SetColor(List254* l, s32 i, s32 a, s32 b, s32 c, s32 d) asm("Tz__MenuObj__SetColor");
void func_0023e9c8(List254* l, s32 i, u8* p) asm("func_0023e9c8");
void Tz__MenuObj__SetDelaySprite(List254* l, s32 i, u8* p) asm("Tz__MenuObj__SetDelaySprite");
// Creates or updates the party member models shown on the camp menu top page, using the
// party info entries.
/*TARGET 00254ab8*/
void Tz__CmTop__SetupPartyObj(void) asm("Tz__CmTop__SetupPartyObj");
void Tz__CmTop__SetupPartyObj(void) {
    u8 any = 0;
    s32 y = 0;
    if (!func_00139d78_4ab8(D_0035f02c)) func_0028d8c0(D_0035f02c, 30003, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 46, 47, 0);
    u8* o = func_00256b68_4ab8(0);
    if (!func_00139d78_4ab8(o)) func_0028d8c0(o, 30002, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 116, -1, 0);
    List254* lst = func_00287dc0_4ab8();
    if (!func_00139d78_4ab8((u8*)lst)) func_0023d808(lst, 30008);
    s32 n = func_00281100_4ab8(D_0035f010_4ab8);
    if (n >= 4) n = 3;
    s32 step = (n * 98 - 98) / n;
    for (s32 i = 0; i < 4; i++) {
        if (i == 3) break;
        s32 k = 16;
        switch (i) {
        case 0:
            y = 47;
            k = 17;
            break;
        case 1:
            y = 145;
            break;
        case 2:
            y = 243;
            break;
        }
        if (!get_entry20_field16(D_0035f010_4ab8, i)) continue;
        if (!func_00281538(D_0035f010_4ab8, i) || Tz__MenuObj__isActive(lst, i)) {
            if (!func_00281538(D_0035f010_4ab8, i)) any = 1;
            continue;
        }
        if (i != 0 && party_info_entry_field4(D_0035f010_4ab8, i) == 3) k = 0;
        y -= step;
        u32 a = func_00281238(D_0035f010_4ab8, i);
        u32 col = func_0027aa78() ? D_00372974 : D_00372970;
        lst->vt->setItem(lst, i, a | 0x20000000, 139, 2, y, col);
        func_0023e858(lst, i, -100.0f);
        func_0023e8b8(lst, i, 0.0f);
        func_0023e8d8(lst, i, 0.0f);
        if (func_002811b0(D_0035f010_4ab8, i) == 8) Tz__MenuObj__SetHidePartAll(lst, i, 20, 32);
        store_byte_2912(lst, i, k);  // store_byte_2912
        Tz__MenuObj__SetColor(lst, i, 96, 96, 96, -1);
        func_0023e9c8(lst, i, D_0035f02c);
        if (D_0035ef60) {
            if (!func_00139d78_4ab8(D_0035f030_4ab8)) func_0028d8c0(D_0035f030_4ab8, k, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 125, -1, 0);
            Tz__MenuObj__SetDelaySprite(lst, i, D_0035f030_4ab8);
        }
    }
    if (!any && !D_0035f056) D_0035f056 = 1;
    D_0035ef60 = any;
}
}  // namespace n00254ab8

// 00254e60 (was src/anon/batch_wcx.cpp)
namespace n00254e60 {
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
// word_table_372368
void func_00138c10(u8*, s32) asm("func_00138c10");
// 0x0024f1a0: definition moved into src/anon/unit_0024e7e8.cpp
extern u8* D_0035f02c asm("D_0035f02c");
extern u8 D_0035f056 asm("D_0035f056");
void func_0028dac8(u8*, s32) asm("func_0028dac8");
s32 cmtop_part_exists(s32) asm("cmtop_part_exists");
u8* func_00256b68(s32) asm("func_00256b68");
u32 func_00287dc0(void) asm("func_00287dc0");
void Tz__MenuObj__DestroyObj(u32) asm("Tz__MenuObj__DestroyObj");
// Top pause menu: fades out the top part and its 3D model when leaving.
/*TARGET 00254e60*/
void cmtop_fade_out_top_part(void) asm("cmtop_fade_out_top_part");
void cmtop_fade_out_top_part(void)
{
    if (dk_obj2d_is_registered(D_0035f02c)) func_0028dac8(D_0035f02c, 48);
    if (!cmtop_part_exists(0)) return;
    u8* o = func_00256b68(0);
    if (((DkSprite*)o)->anim != 117) { func_00138c10(o, 117); ((DkSprite*)o)->sq_num = -1; }
    if (D_0035f056) return;
    Tz__MenuObj__DestroyObj(func_00287dc0());
}
}  // namespace n00254e60

// 00254f08 (was src/anon/auto80_199_queue.cpp)
namespace n00254f08 {
/*TARGET 00254f08*/
// 0x00253b30: definition moved into src/anon/unit_002530c8.cpp

void cmtop_leave_top_and_base_sprite(void) asm("_Z31cmtop_leave_top_and_base_spritev");
// 0x00253b30: definition moved into src/anon/unit_002530c8.cpp

void cmtop_leave_top_and_base_sprite(void) {
    if (dk_obj2d_is_registered(D_0035f02c) != 0) {
        Obj00254f08* obj = (Obj00254f08*)D_0035f02c;
        obj->vtbl->fn20(obj);
    }

    if (cmtop_part_exists(0) != 0) {
        Obj00254f08* obj2 = (Obj00254f08*)func_00256b68(0);
        obj2->vtbl->fn20(obj2);
    }

    u32 v0 = func_00287dc0();
    Tz__MenuObj__DestroyObj(v0);
}
}  // namespace n00254f08

// 00254f80 (was src/anon/batch_wcx2.cpp)
namespace n00254f80 {
struct Ob50 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
};
extern Ob50* D_0035f03c__80579 asm("camp_menu_lay");
extern Ob50* D_0035f030 asm("D_0035f030");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u32 camp_menu_sub_sel asm("camp_menu_sub_sel");
extern u32 camp_menu_confirm_sel asm("camp_menu_confirm_sel");
extern u32 cm_top_light_cur asm("cm_top_light_cur");
extern u32 D_0035f044 asm("D_0035f044");
extern u32 cm_top_time_draw asm("cm_top_time_draw");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_0028acc8(u32) asm("func_0028acc8");
void func_0028abe0(u32) asm("func_0028abe0");
void cmtop_leave_top_and_base_sprite(void) asm("cmtop_leave_top_and_base_sprite");
void Tz__SelHist__LeaveAll(void) asm("Tz__SelHist__LeaveAll");
void func_0028d620(u32) asm("func_0028d620");
void func_00263d28(void) asm("func_00263d28");
void cmtop_leave_list_all(void) asm("cmtop_leave_list_all");
void func_00256c40(void) asm("func_00256c40");
void func_00256ea8(void) asm("func_00256ea8");
void munnydraw_leave_parts(u32) asm("munnydraw_leave_parts");
void timedraw_leave_parts(u32) asm("timedraw_leave_parts");
void global_zero_4dwords(void) asm("global_zero_4dwords");
// global_zero_4dwords
void func_0028ce38(void) asm("func_0028ce38");
void cmtop_leave_menuobj_munny_time(void) asm("cmtop_leave_menuobj_munny_time");
void func_0025f750(void) asm("func_0025f750");
void func_00267768(void) asm("func_00267768");
void func_0026bbf8(void) asm("func_0026bbf8");
void func_0026ee30(void) asm("func_0026ee30");
void func_00277128(void) asm("func_00277128");
void func_0027c570(void) asm("func_0027c570");
void Tz__CmTutorial__FadeOutAll(void) asm("Tz__CmTutorial__FadeOutAll");
void Tz__SimpleStat__Leave(void) asm("Tz__SimpleStat__Leave");
void Tz__CmStat__LeaveAll(void) asm("Tz__CmStat__LeaveAll");
// Hides all parts of the camp menu top page: the top and base sprites, the selector
// history, the lists and the side windows.
/*TARGET 00254f80*/
void Tz__CmTop__LeaveAll(void) asm("Tz__CmTop__LeaveAll");
void Tz__CmTop__LeaveAll(void)
{
    if (dk_obj2d_is_registered(D_0035f03c__80579)) D_0035f03c__80579->v5();
    if (func_0028acc8(camp_menu_list_sel)) func_0028abe0(camp_menu_list_sel);
    if (func_0028acc8(camp_menu_sub_sel)) func_0028abe0(camp_menu_sub_sel);
    if (func_0028acc8(camp_menu_confirm_sel)) func_0028abe0(camp_menu_confirm_sel);
    if (dk_obj2d_is_registered(D_0035f030)) D_0035f030->v5();
    cmtop_leave_top_and_base_sprite();
    Tz__SelHist__LeaveAll();
    func_0028d620(cm_top_light_cur);
    func_00263d28();
    cmtop_leave_list_all();
    func_00256c40();
    func_00256ea8();
    munnydraw_leave_parts(D_0035f044);
    timedraw_leave_parts(cm_top_time_draw);
    global_zero_4dwords();  // global_zero_4dwords
    func_0028ce38();
    cmtop_leave_menuobj_munny_time();
    func_0025f750();
    func_00267768();
    func_0026bbf8();
    func_0026ee30();
    func_00277128();
    func_0027c570();
    Tz__CmTutorial__FadeOutAll();
    Tz__SimpleStat__Leave();
    Tz__CmStat__LeaveAll();
}
}  // namespace n00254f80

// 002550e8 (was src/anon/auto80_199_queue.cpp)
namespace n002550e8 {
// Camp menu top page: returns the layout, list, munny and time displays to their normal
// state and sets the side sprite back to animation 47.
/*TARGET 002550e8*/
void cmtop_restore_top_page(void) asm("_Z22cmtop_restore_top_pagev");
void cmtop_restore_top_page(void) {
    if (dk_obj2d_is_registered(camp_menu_lay) != 0) {
        u32 v0 = func_0023f0c0(camp_menu_lay);
        if (v0 != 1) {
            func_0023f070(camp_menu_lay, 1, -1);
        }
    }

    if (func_0028acc8(camp_menu_list_sel) != 0) {
        func_0028ab20(camp_menu_list_sel);
    }

    munnydraw_restore_seq(D_0035f044);
    timedraw_restore_seq(cm_top_time_draw);

    if (dk_obj2d_is_registered(D_0035f02c) != 0) {
        u32 p = D_0035f02c;
        if ((u32)((DkSprite*)p)->anim != 47) {
            func_00138c10(p, 47);
            ((DkSprite*)D_0035f02c)->sq_num = -1;
        }
    }
}
}  // namespace n002550e8

// 002551a8 (was unwritten gap)
namespace n002551a8 {
extern u8 D_0035f057 asm("D_0035f057");
void func_002551a8(void) asm("func_002551a8");
void func_002551a8(void) { D_0035f057 = 0; }
}  // namespace

// 002551b8 (was src/anon/batch_w1614.cpp)
namespace n002551b8 {
struct Ent36 { u8 pad[8]; u8 text[10]; u16 id; u8 pad2[16]; };
extern Ent36 cm_top_sel_seq_table[] asm("cm_top_sel_seq_table");
extern s8 D_0035f05b asm("D_0035f05b");
extern s8 D_0035f05c asm("D_0035f05c");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u32 camp_menu_sub_sel asm("camp_menu_sub_sel");
extern u32 camp_menu_confirm_sel asm("camp_menu_confirm_sel");
extern u8* cm_top_list_buffer asm("cm_top_list_buffer");
extern u32 camp_menu_lay asm("camp_menu_lay");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern u32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern u32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern u16 cm_top_enabled_selectors asm("cm_top_enabled_selectors");
extern s32 D_00372968 asm("D_00372968");
extern s32 D_0037296c asm("D_0037296c");
void chgmember_start_load_thread(void) asm("chgmember_start_load_thread");
void func_00288f48(u32, s32, s32, s32, s32) asm("func_00288f48");
void func_0028b1e8(u32, s32) asm("func_0028b1e8");
s32 Tz__CmTop__GetEnbableSelector(void) asm("Tz__CmTop__GetEnbableSelector");
void Tz__Select__SetItem(u32, s32, u32, u32, u32, u16, Ent36*, u8*) asm("Tz__Select__SetItem");
void Tz__Select__SetExOffset(u32, s32, u32, s32) asm("Tz__Select__SetExOffset");
u8* func_002891b8(u32, s32) asm("func_002891b8");
void func_00139620(u8*) asm("func_00139620");
void func_001395f8(u8*) asm("func_001395f8");
u32 func_0023aa18(u8*) asm("func_0023aa18");
u32 func_0023aa38(u8*) asm("func_0023aa38");
s32 Tz__CmNewFlg__isItemNew(s32) asm("Tz__CmNewFlg__isItemNew");
s32 Tz__CmNewFlg__isItemHist(s32) asm("Tz__CmNewFlg__isItemHist");
s32 Tz__CmNewFlg__isAbilityNewMember(s32, s32) asm("Tz__CmNewFlg__isAbilityNewMember");
s32 Tz__CmNewFlg__isAbilityNewForm(s32, s32) asm("Tz__CmNewFlg__isAbilityNewForm");
s32 Tz__CmNewFlg__isAbilityHistMember(s32, s32) asm("Tz__CmNewFlg__isAbilityHistMember");
s32 Tz__CmNewFlg__isAbilityHistForm(s32, s32) asm("Tz__CmNewFlg__isAbilityHistForm");
s32 Tz__CmNewFlg__isMagicNew(s32) asm("Tz__CmNewFlg__isMagicNew");
s32 Tz__CmNewFlg__isMagicHist(s32) asm("Tz__CmNewFlg__isMagicHist");
s32 Tz__CmNewFlg__isStatNew(s32) asm("Tz__CmNewFlg__isStatNew");
s32 cmnew_entry_is_seen(s32) asm("cmnew_entry_is_seen");
void func_0028d8c0(u8*, s32, u32, u32, u32, s32, s32, s32) asm("func_0028d8c0");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
void func_00138c68(u8*, u32, u32) asm("func_00138c68");
s32 func_00257070(s32) asm("func_00257070");
s32 cmtop_bitmask_rank(s32) asm("cmtop_bitmask_rank");
void Tz__Select__SetCurrent(u32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void Tz__CmTop__SetupPartyObj(void) asm("Tz__CmTop__SetupPartyObj");
void Tz__SimpleStat__Create(s32, s32, s32) asm("Tz__SimpleStat__Create");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void cmtutorial_start(s32, s32) asm("cmtutorial_start");
// Sets up the camp menu top page: starts the party member load thread and fills the main
// command list (Items, Abilities, Customize, Party, Status, Journal, Config) with the
// enabled entries and new marks.
/*TARGET 002551b8*/
void Tz__CmTop__SetupTop(void) asm("Tz__CmTop__SetupTop");
void Tz__CmTop__SetupTop(void)
{
    if (!D_0035f05b) chgmember_start_load_thread();
    func_00288f48(camp_menu_list_sel, 16, 32, 0, 0);
    func_00288f48(camp_menu_sub_sel, 16, 32, 0, 0);
    func_00288f48(camp_menu_confirm_sel, 16, 32, 0, 0);
    s32 n = 0;
    s32 r;
    func_0028b1e8(camp_menu_confirm_sel, 0);
    cm_top_enabled_selectors = Tz__CmTop__GetEnbableSelector();
    s32 k = tz_menu_priority + 1;
    for (s32 i = 0; i < 8; i++) {
        if (((cm_top_enabled_selectors >> i) ^ 1) & 1 & 0xff) continue;
        r = -1;
        Ent36* e = (Ent36*)((u8*)(i * 36) + (u32)cm_top_sel_seq_table);
        Tz__Select__SetItem(camp_menu_list_sel, n, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, e->id, e, (u8*)(i * 36) + (u32)cm_top_sel_seq_table[0].text);
        Tz__Select__SetExOffset(camp_menu_list_sel, n, 0, -1);
        u8* o = func_002891b8(camp_menu_list_sel, n);
        func_00139620(o);
        func_001395f8(o);
        u32 a = func_0023aa18(o + 24);
        u32 b = func_0023aa38(o + 24);
        if (i == 0) {
            if (Tz__CmNewFlg__isItemNew(-1)) r = Tz__CmNewFlg__isItemHist(-1) ? D_0037296c : D_00372968;
        } else if (i == 1) {
            if (Tz__CmNewFlg__isAbilityNewMember(-1, -1) || Tz__CmNewFlg__isAbilityNewForm(-1, -1)) {
                if (Tz__CmNewFlg__isAbilityHistMember(-1, -1)) r = Tz__CmNewFlg__isAbilityHistForm(-1, -1) ? D_0037296c : D_00372968;
                else r = D_00372968;
            }
        } else if (i == 2) {
            if (Tz__CmNewFlg__isMagicNew(-1)) r = Tz__CmNewFlg__isMagicHist(-1) ? D_0037296c : D_00372968;
        } else if (i == 4) {
            if (Tz__CmNewFlg__isStatNew(-1)) r = cmnew_entry_is_seen(-1) ? D_0037296c : D_00372968;
        } else if (i == 5) {
            if (D_0035f05c) r = 50;
        }
        if (r >= 0) {
            func_0028d8c0(cm_top_list_buffer + i * 408 + 0x87d0, k, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, r, -1, 0);
            func_0028dcc0(cm_top_list_buffer + i * 408 + 0x87d0, o);
            func_00138c68(cm_top_list_buffer + i * 408 + 0x87d0, a, b);
        }
        n++;
    }
    r = cmtop_bitmask_rank(func_00257070(0));
    if (r < 0) r = 0;
    Tz__Select__SetCurrent(camp_menu_list_sel, r, 1, 0, 2);
    Tz__CmTop__SetupPartyObj();
    Tz__SimpleStat__Create(0, 0, 4);
    if (D_0035f05b) {
        r = func_00287bc0();
        func_00287bd0(37, 0);
        cmtutorial_start(-1, r);
        D_0035f05b = 0;
    }
}
}  // namespace n002551b8

// 00255588 (was src/anon/batch_w1580_g.cpp)
namespace n00255588 {
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_0023f070(void*, s32, s32) asm("func_0023f070");
s32 func_0023f0c0(void*) asm("func_0023f0c0");
s32 func_00287db0(void) asm("func_00287db0");
struct W1580Word4 { u8 b[4]; };
extern void* camp_menu_lay asm("camp_menu_lay");
extern void* cm_top_time_draw asm("cm_top_time_draw");
extern W1580Word4 D_0035f060 asm("D_0035f060");
void MENU__pauseExit(void) asm("MENU__pauseExit");
void dk__Field2DD__restartCommand(void) asm("dk__Field2DD__restartCommand");
s32 dk__Field2DD__isReadConfigCommand(void) asm("dk__Field2DD__isReadConfigCommand");
s32 func_001688b8(void) asm("func_001688b8");
W1580Word4* func_001a8bd0(s32) asm("func_001a8bd0");
void Tz__CmTop__LeaveAll(void) asm("Tz__CmTop__LeaveAll");
void cmtop_leave_menuobj_munny_time(void) asm("cmtop_leave_menuobj_munny_time");
void cmtop_clear_select_items(void) asm("cmtop_clear_select_items");
void Tz__MenuBase__SaveMode(void) asm("Tz__MenuBase__SaveMode");
void* func_00287dc0(void) asm("func_00287dc0");
s32 Tz__MenuBase__isPressAnyKey(void) asm("Tz__MenuBase__isPressAnyKey");
void func_00290420(void*) asm("func_00290420");
s32 timedraw_is_exist(void*) asm("timedraw_is_exist");
s32 Tz__ChgWeapon__isExist(void) asm("Tz__ChgWeapon__isExist");
void Tz__ChgWeapon__ResetPause(void) asm("Tz__ChgWeapon__ResetPause");
s32 Tz__ChgWeapon__isPause(void) asm("Tz__ChgWeapon__isPause");
s32 func_002938e0(void) asm("func_002938e0");
s32 func_002938f0(void) asm("func_002938f0");
s32 Tz__ChgMember__ChkChangeMember(void) asm("Tz__ChgMember__ChkChangeMember");
s32 func_00293b70(void) asm("func_00293b70");
void Tz__CmTop__CtrlTop(void) asm("Tz__CmTop__CtrlTop");
void Tz__CmItem__CtrlTop(void) asm("Tz__CmItem__CtrlTop");
void Tz__CmEquip__SetupEquip(void) asm("Tz__CmEquip__SetupEquip");
void func_002691f8(void) asm("func_002691f8");
void Tz__CmEquip__CtrlAbilityWarning(void) asm("Tz__CmEquip__CtrlAbilityWarning");
void Tz__CmEquip__CtrlEquip(void) asm("Tz__CmEquip__CtrlEquip");
void Tz__CmItem__CtrlStock(void) asm("Tz__CmItem__CtrlStock");
void Tz__CmItem__CtrlItemUse(void) asm("Tz__CmItem__CtrlItemUse");
void Tz__CmItem__CtrlItemUseParty(void) asm("Tz__CmItem__CtrlItemUseParty");
void Tz__CmItem__CtrlItemUseWarning(void) asm("Tz__CmItem__CtrlItemUseWarning");
void Tz__CmItem__CtrlItemDumpConfirm(void) asm("Tz__CmItem__CtrlItemDumpConfirm");
void Tz__CmAbility__CtrlSel(void) asm("Tz__CmAbility__CtrlSel");
void Tz__CmAbility__CtrlTop(void) asm("Tz__CmAbility__CtrlTop");
void Tz__CmAbility__CtrlAbility(void) asm("Tz__CmAbility__CtrlAbility");
void Tz__CmParty__Ctrl(void) asm("Tz__CmParty__Ctrl");
void Tz__CmParty__CtrlInfo(void) asm("Tz__CmParty__CtrlInfo");
void Tz__CmParty__Ctrl2ndSel(void) asm("Tz__CmParty__Ctrl2ndSel");
void Tz__CmStat__CtrlTop(void) asm("Tz__CmStat__CtrlTop");
void Tz__CmStat__CtrlHelp(void) asm("Tz__CmStat__CtrlHelp");
void Tz__CmCustom__CtrlTop(void) asm("Tz__CmCustom__CtrlTop");
void Tz__CmCustom__CtrlCustomList(void) asm("Tz__CmCustom__CtrlCustomList");
void Tz__CmCustom__CtrlAutoConfirm(void) asm("Tz__CmCustom__CtrlAutoConfirm");
void Tz__CmCustom__CtrlCustom(void) asm("Tz__CmCustom__CtrlCustom");
void Tz__CmConfig__Ctrl(void) asm("Tz__CmConfig__Ctrl");
void Tz__CmTutorial__Ctrl(void) asm("Tz__CmTutorial__Ctrl");
/*TARGET 00255588*/
// 0x00251a70: definition moved into src/anon/unit_00250fb8.cpp

s32 Tz__CmTop__Control(void) asm("Tz__CmTop__Control");
// 0x00251a70: definition moved into src/anon/unit_00250fb8.cpp

s32 Tz__CmTop__Control(void) {
    Tz__MenuBase__SaveMode();
    cmtop_clear_select_items();
    if (func_00287db0()) {
        if (!func_002938f0()) return 0;
        if (dk_obj2d_is_registered(func_00287dc0())) return 0;
        if (Tz__ChgMember__ChkChangeMember() && !func_00293b70() && Tz__ChgWeapon__isPause()) {
            Tz__ChgWeapon__ResetPause();
            return 0;
        }
        if (func_002938e0() && !func_002938f0()) return 0;
        if (func_00293b70()) return 0;
        if (func_001688b8()) return 0;
        if (Tz__ChgWeapon__isExist()) return 0;
        if (dk_obj2d_is_registered(camp_menu_lay)) return 0;
        if (dk__Field2DD__isReadConfigCommand()) dk__Field2DD__restartCommand();
        cmtop_leave_menuobj_munny_time();
        Tz__CmTop__LeaveAll();
        D_0035f060 = *func_001a8bd0(-1);
        MENU__pauseExit();
        return 1;
    }
    if (timedraw_is_exist(cm_top_time_draw)) func_00290420(cm_top_time_draw);
    if (dk_obj2d_is_registered(camp_menu_lay) && func_0023f0c0(camp_menu_lay) != 1) {
        if (Tz__MenuBase__isPressAnyKey()) func_0023f070(camp_menu_lay, 1, -1);
        else return 0;
    }
    switch (func_00287bc0()) {
    case 0: Tz__CmTop__CtrlTop(); break;
    case 1: Tz__CmItem__CtrlTop(); break;
    case 2: Tz__CmEquip__SetupEquip(); break;
    case 3: func_002691f8(); break;
    case 4: Tz__CmEquip__CtrlAbilityWarning(); break;
    case 5: case 6: case 7: case 8: case 9: Tz__CmEquip__CtrlEquip(); break;
    case 10: Tz__CmItem__CtrlStock(); break;
    case 11: Tz__CmItem__CtrlItemUse(); break;
    case 12: Tz__CmItem__CtrlItemUseParty(); break;
    case 13: Tz__CmItem__CtrlItemUseWarning(); break;
    case 14: Tz__CmItem__CtrlItemDumpConfirm(); break;
    case 15: Tz__CmAbility__CtrlSel(); break;
    case 16: Tz__CmAbility__CtrlTop(); break;
    case 17: case 18: case 19: Tz__CmAbility__CtrlAbility(); break;
    case 20: Tz__CmParty__Ctrl(); break;
    case 21: Tz__CmParty__CtrlInfo(); break;
    case 22: Tz__CmParty__Ctrl2ndSel(); break;
    case 23: Tz__CmStat__CtrlTop(); break;
    case 24: Tz__CmStat__CtrlHelp(); break;
    case 25: Tz__CmCustom__CtrlTop(); break;
    case 26: case 27: Tz__CmCustom__CtrlCustomList(); break;
    case 28: Tz__CmCustom__CtrlAutoConfirm(); break;
    case 29: case 30: case 31: case 32: case 33: Tz__CmCustom__CtrlCustom(); break;
    case 36: Tz__CmConfig__Ctrl(); break;
    case 37: Tz__CmTutorial__Ctrl(); break;
    }
    return 0;
}
}  // namespace n00255588

// 00255900 (was src/anon/batch_w1616.cpp)
namespace n00255900 {
s32 select_update_input(void*) asm("select_update_input");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_002938e0(void) asm("func_002938e0");
s32 func_002938f0(void) asm("func_002938f0");
void Tz__CmTop__SetupPartyObj(void) asm("Tz__CmTop__SetupPartyObj");
void* func_00287dc0(void) asm("func_00287dc0");
void Tz__MenuObj__DestroyObj(void*) asm("Tz__MenuObj__DestroyObj");
s32 func_0028acc8(void*) asm("func_0028acc8");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 Tz__SimpleStat__isExist(void) asm("Tz__SimpleStat__isExist");
s32 cmtop_list_find_registered(void) asm("cmtop_list_find_registered");
s32 func_00289310(void*) asm("func_00289310");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void func_0028abe0(void*) asm("func_0028abe0");
void Tz__SimpleStat__Leave(void) asm("Tz__SimpleStat__Leave");
void func_00287c30(void) asm("func_00287c30");
s32 func_00287bc0(void) asm("func_00287bc0");
void cmitem_setup_top(s32) asm("cmitem_setup_top");
void Tz__CmAbility__SetupTop(s32) asm("Tz__CmAbility__SetupTop");
void Tz__CmParty__Setup(void) asm("Tz__CmParty__Setup");
void Tz__CmStat__SetupTop(s32) asm("Tz__CmStat__SetupTop");
void Tz__CmCustom__SetupTop(void) asm("Tz__CmCustom__SetupTop");
void Tz__CmConfig__Setup(void) asm("Tz__CmConfig__Setup");
s32 func_0028ae28(void*, s32) asm("func_0028ae28");
void func_0028ab20(void*) asm("func_0028ab20");
void Tz__SimpleStat__Loop(void) asm("Tz__SimpleStat__Loop");
void Tz__CmTop__UpdateHelpMess(void) asm("Tz__CmTop__UpdateHelpMess");
void func_00287c90(s32) asm("func_00287c90");
s32 Tz__MenuBase__PadSE(s32, s32, s32, void (*)(void), s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void func_00258118(void) asm("func_00258118");
u8* func_002891b8(void*, s32) asm("func_002891b8");
void func_0028fb68(s32, s32) asm("func_0028fb68");
s32 nth_set_bit_index(s32) asm("nth_set_bit_index");
void func_00257050(s32, s32, s32) asm("func_00257050");
void func_002535b0(s32) asm("func_002535b0");
void func_00288658(s32, s32) asm("func_00288658");
void Tz__MenuBasic__StartFade(void (*)(void)) asm("Tz__MenuBasic__StartFade");
void Tz__CmTop__LeaveAll(void) asm("Tz__CmTop__LeaveAll");
void func_00287da0(void) asm("func_00287da0");
void func_00287c00(s32) asm("func_00287c00");
void func_0028aa40(void*) asm("func_0028aa40");
void Tz__CMenuHelp__FadeOut(void) asm("Tz__CMenuHelp__FadeOut");
void cmtop_fade_out_top_part(void) asm("cmtop_fade_out_top_part");
void func_0027e6e0(void) asm("func_0027e6e0");
s32 func_002891e8(void*) asm("func_002891e8");
s32 func_00288040(void) asm("func_00288040");
void global_zero_4dwords(void) asm("global_zero_4dwords");
extern void* camp_menu_list_sel asm("camp_menu_list_sel");
extern u8 D_0035f056 asm("D_0035f056");
extern u8 D_0035f057 asm("D_0035f057");
extern u8 D_0035ef60 asm("D_0035ef60");
// Per-frame control of the pause menu top list: moves the cursor, opens the
// chosen page and updates the party display.
/*TARGET 00255900*/
void Tz__CmTop__CtrlTop(void) asm("Tz__CmTop__CtrlTop");
void Tz__CmTop__CtrlTop(void) {
    s32 r;
    s32 mode;
    void* obj;
    s32 k;

    r = D_0035f057 ? -1 : select_update_input(camp_menu_list_sel);
    mode = func_00287cd0();
    if ((func_002938e0() && func_002938f0()) || !D_0035f056) {
        if (D_0035ef60) {
            if (mode != 2) Tz__CmTop__SetupPartyObj();
            else Tz__MenuObj__DestroyObj(func_00287dc0());
        }
    }
    if (D_0035f057) return;
    obj = func_00287dc0();
    if (mode == 2) {
        if (func_0028acc8(camp_menu_list_sel) || dk_obj2d_is_registered(obj) || Tz__SimpleStat__isExist() || cmtop_list_find_registered()) {
            if (r != -1 || func_00289310(camp_menu_list_sel)) {
                menu_pad_mask_add(0);
                func_0028abe0(camp_menu_list_sel);
                Tz__SimpleStat__Leave();
            }
            return;
        }
        func_00287c30();
        k = func_00287bc0();
        if (k == 1) cmitem_setup_top(-1);
        else if (k == 15) Tz__CmAbility__SetupTop(-1);
        else if (k == 20) Tz__CmParty__Setup();
        else if (k == 23) Tz__CmStat__SetupTop(1);
        else if (k == 25) Tz__CmCustom__SetupTop();
        else if (k == 36) Tz__CmConfig__Setup();
        return;
    }
    if ((r != -1 || func_00289310(camp_menu_list_sel)) && !func_0028ae28(camp_menu_list_sel, 0)) {
        func_0028ab20(camp_menu_list_sel);
        Tz__SimpleStat__Loop();
    }
    if (mode == 0 && func_0028ae28(camp_menu_list_sel, 0)) {
        Tz__CmTop__UpdateHelpMess();
        func_00287c90(1);
    }
    if (!func_00242848(Tz__MenuBase__PadSE(r, func_00289310(camp_menu_list_sel), 1, func_00258118, 1))) {
        switch (r) {
        default:
            k = -1;
            func_0028fb68(0, (s32)((DkSpriteMessage*)func_002891b8(camp_menu_list_sel, r))->text);
            func_00257050(0, nth_set_bit_index(r), 0);
            switch (nth_set_bit_index(r)) {
            case 0:
                k = 1;
                break;
            case 1:
                k = 15;
                break;
            case 2:
                k = 25;
                break;
            case 3:
                k = 20;
                break;
            case 4:
                k = 23;
                break;
            case 5:
            case 6:
                k = -1;
                func_002535b0(nth_set_bit_index(r) == 5 ? 1 : 2);
                func_00288658(2, 0);
                Tz__MenuBasic__StartFade(Tz__CmTop__LeaveAll);
                func_00287da0();
                if (func_002938e0() && !func_002938f0()) Tz__MenuObj__DestroyObj(obj);
                break;
            case 7:
                k = 36;
                break;
            }
            if (k >= 0) {
                func_00287c00(k);
                func_0028aa40(camp_menu_list_sel);
                Tz__CMenuHelp__FadeOut();
                cmtop_fade_out_top_part();
                func_0027e6e0();
                func_00287c90(1);
            }
            break;
        case -1:
            break;
        case -2:
        case -4:
            func_00287da0();
            func_00257050(0, nth_set_bit_index(func_002891e8(camp_menu_list_sel)), 0);
            if (func_002938e0() && !func_002938f0()) Tz__MenuObj__DestroyObj(obj);
            break;
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n00255900

// 00255df0 (was src/anon/batch_w501.cpp)
namespace n00255df0 {
struct VObj;
// Menu/pad-help selector update (Tz menu): keeps the three Select lists,
// the menu cursor slots and the LightCur in sync with the menu mode.

struct SelItem {
    u8 pad[0x18c];
    void* sub;      // 0x18c
    s32 active;     // 0x190
};
struct VObjVt {
    void* f[5];
    void (*update)(VObj*); // 0x14
};
struct VObj {
    VObjVt* vt;
};
struct LightCur {
    VObjVt* vt;
    u8 pad[0x188];
    void* target;   // 0x18c
};
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_00287db0(void) asm("func_00287db0");
s32 func_002887c8(void) asm("func_002887c8");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_0023f0c0(u32) asm("func_0023f0c0");
void func_0023f070(u32, s32, s32) asm("func_0023f070");
s32 func_0028acc8(u32) asm("func_0028acc8");
s32 func_0028acb8(u32) asm("func_0028acb8");
SelItem* func_002891b8(u32, s32) asm("func_002891b8");
void func_0028aa40(u32) asm("func_0028aa40");
void cmtop_fade_out_top_part(void) asm("cmtop_fade_out_top_part");
void func_0028f7a0(void) asm("func_0028f7a0");
void func_0028d5d0(LightCur*) asm("func_0028d5d0");
void obj_process_field0(u32, s32) asm("obj_process_field0");
void obj_process_arg(u32, s32) asm("obj_process_arg");
void func_0025f6b8(void) asm("func_0025f6b8");
void func_002676e8(void) asm("func_002676e8");
void func_0026bbe0(void) asm("func_0026bbe0");
void cmcustom_fade_out_windows(void) asm("cmcustom_fade_out_windows");
void Tz__CmAbility__FadeOutAll(void) asm("Tz__CmAbility__FadeOutAll");
void cmconfig_fade_out_in_mode36(void) asm("cmconfig_fade_out_in_mode36");
void cmtutorial_fade_out_in_mode37(void) asm("cmtutorial_fade_out_in_mode37");
void func_0027e6e0(void) asm("func_0027e6e0");
void Tz__CmStat__FadeOutAll(void) asm("Tz__CmStat__FadeOutAll");
void func_00263d28(void) asm("func_00263d28");
void global_zero_4dwords(void) asm("global_zero_4dwords");
void func_0028ce38(void) asm("func_0028ce38");
void cmtop_clear_select_items(void) asm("cmtop_clear_select_items");
u32 global_ptr_by_flag32(void) asm("global_ptr_by_flag32");
SelItem* func_002891d0(u32) asm("func_002891d0");
void func_00258080(s32*, s32*) asm("func_00258080");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 Tz__MenuCursor__isExist(s32) asm("Tz__MenuCursor__isExist");
void Tz__MenuCursor__Create(s32, u32, u32, u32, s32, s32) asm("Tz__MenuCursor__Create");
void Tz__MenuCursor__SetParent(s32, void*) asm("Tz__MenuCursor__SetParent");
s32 func_0028d6e8(LightCur*) asm("func_0028d6e8");
void Tz__LightCur__Create(LightCur*, s32, u32, u32, u32, void*, s32) asm("Tz__LightCur__Create");
void Tz__MenuCursor__SetType(s32, s32) asm("Tz__MenuCursor__SetType");
void Tz__LightCur__setParent(LightCur*, void*) asm("Tz__LightCur__setParent");
s32 get_table_entry(s32) asm("get_table_entry");
void record408_alloc_init(s32) asm("record408_alloc_init");
void Tz__CmTop__DrawSelector(u32, s32, s32) asm("Tz__CmTop__DrawSelector");
s32 func_00289310(u32) asm("func_00289310");
void Tz__CmEquip__UpdateTopSelActive(s32, s32) asm("Tz__CmEquip__UpdateTopSelActive");
void Tz__CmParty__UpdateTopSelActive(s32, s32) asm("Tz__CmParty__UpdateTopSelActive");
void Tz__CmCustom__UpdateTopSelActive(s32, s32) asm("Tz__CmCustom__UpdateTopSelActive");
void Tz__CmAbility__UpdateTopSelActive(s32, s32) asm("Tz__CmAbility__UpdateTopSelActive");
void Tz__CmItem__UpdateTopSelActive(s32, s32) asm("Tz__CmItem__UpdateTopSelActive");
extern u32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern u32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern u32 camp_menu_list_sel asm("camp_menu_list_sel");
extern u32 camp_menu_sub_sel asm("camp_menu_sub_sel");
extern u32 camp_menu_confirm_sel asm("camp_menu_confirm_sel");
extern VObj* D_0035f030 asm("D_0035f030");
extern u32 camp_menu_lay asm("camp_menu_lay");
extern u32 D_0035f044 asm("D_0035f044");
extern u32 cm_top_time_draw asm("cm_top_time_draw");
extern LightCur* cm_top_light_cur asm("cm_top_light_cur");
extern u8 D_0035f054 asm("D_0035f054");
extern u8 D_0035f055 asm("D_0035f055");
extern u8 D_003729b0[] asm("D_003729b0");
static inline u8 isBusy(SelItem* it)
{
    u8 busy = 0;
    if (it->active || it->sub) busy = 1;
    return busy;
}
#define START_IF_IDLE(sel)                                          \
    if (func_0028acc8(sel) && !func_0028acb8(sel)) {                \
        if (!isBusy(func_002891b8(sel, 0))) func_0028aa40(sel);     \
    }
// Draws the pause menu top page and whichever sub page is open, and runs the
// menu's 2D objects.
/*TARGET 00255df0*/
void Tz__CmTop__Draw(void) asm("Tz__CmTop__Draw");
void Tz__CmTop__Draw(void)
{
    s32 mode = func_00287bc0();

    if (func_00287db0()) {
        if (!func_002887c8()) {
            if (dk_obj2d_is_registered((void*)camp_menu_lay)) {
                if (func_0023f0c0(camp_menu_lay) != 2) func_0023f070(camp_menu_lay, 2, -1);
            }
            START_IF_IDLE(camp_menu_list_sel)
            START_IF_IDLE(camp_menu_sub_sel)
            START_IF_IDLE(camp_menu_confirm_sel)
            cmtop_fade_out_top_part();
            func_0028f7a0();
            func_0028d5d0(cm_top_light_cur);
            obj_process_field0(D_0035f044, 1);
            obj_process_arg(cm_top_time_draw, 1);
            func_0025f6b8();
            func_002676e8();
            func_0026bbe0();
            cmcustom_fade_out_windows();
            Tz__CmAbility__FadeOutAll();
            cmconfig_fade_out_in_mode36();
            cmtutorial_fade_out_in_mode37();
            func_0027e6e0();
            Tz__CmStat__FadeOutAll();
        }
        if (dk_obj2d_is_registered(D_0035f030)) D_0035f030->vt->update(D_0035f030);
        func_00263d28();
        global_zero_4dwords();
        func_0028ce38();
    }
    cmtop_clear_select_items();
    if (func_00287db0()) return;

    u32 sel;
    if (mode == 3 || mode == 4 || mode == 22 || mode == 21 || mode == 28 || mode == 13 || mode == 14) {
        sel = camp_menu_confirm_sel;
    } else if (mode == 12) {
        sel = camp_menu_sub_sel;
    } else if (mode == 24) {
        sel = global_ptr_by_flag32();
    } else {
        sel = camp_menu_list_sel;
    }

    s32 n;
    if (sel == camp_menu_sub_sel) n = 1;
    else if (sel == camp_menu_confirm_sel && func_0028acc8(camp_menu_list_sel)) n = (mode == 13) ? 2 : 1;
    else n = 0;
    if (mode == 21 || mode == 24) n = 0;

    if (D_0035f054 == 0) {
        void* target = 0;
        if (func_0028acc8(sel)) {
            if (mode == 36) target = func_002891d0(sel)->sub;
            else target = func_002891d0(sel);
        }
        s32 px, py;
        func_00258080(&px, &py);
        if (func_0028acc8(sel) && func_00287cd0() == 1) {
            if (!Tz__MenuCursor__isExist(n)) {
                Tz__MenuCursor__Create(n, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, px, py);
                Tz__MenuCursor__SetParent(n, func_002891d0(sel));
                if (!func_0028d6e8(cm_top_light_cur))
                    Tz__LightCur__Create(cm_top_light_cur, 30026, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, D_003729b0, 0);
                if (n != 0) {
                    for (s32 i = 0; i < n; i++) {
                        if (Tz__MenuCursor__isExist(i)) {
                            Tz__MenuCursor__SetType(i, 1);
                        } else {
                            u32 s;
                            if (i == 0) s = camp_menu_list_sel;
                            else s = (sel == camp_menu_confirm_sel) ? camp_menu_sub_sel : camp_menu_confirm_sel;
                            Tz__MenuCursor__Create(i, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, px, py);
                            Tz__MenuCursor__SetParent(i, func_002891d0(s));
                            Tz__MenuCursor__SetType(i, 1);
                        }
                    }
                }
                Tz__LightCur__setParent(cm_top_light_cur, target);
            }
        } else if (func_00287cd0() == 2 && D_0035f055 == 0) {
            if (Tz__MenuCursor__isExist(n)) {
                if (n == 0) {
                    if (get_table_entry(0) != 1) Tz__MenuCursor__SetType(0, 1);
                }
            } else {
                Tz__MenuCursor__Create(n, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, px, py);
                Tz__MenuCursor__SetParent(n, func_002891d0(sel));
                Tz__MenuCursor__SetType(n, 1);
                if (!func_0028d6e8(cm_top_light_cur))
                    Tz__LightCur__Create(cm_top_light_cur, 30026, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, D_003729b0, 0);
            }
        } else if (func_00287cd0() == 2 && D_0035f055 != 0) {
            if (Tz__MenuCursor__isExist(n)) {
                record408_alloc_init(n);
                if (n != 0) {
                    Tz__MenuCursor__SetType(n - 1, 0);
                    if (mode == 36) target = func_002891d0(camp_menu_list_sel)->sub;
                    else target = func_002891d0(camp_menu_list_sel);
                    Tz__LightCur__setParent(cm_top_light_cur, target);
                } else {
                    func_0028d5d0(cm_top_light_cur);
                }
            } else if (func_0028d6e8(cm_top_light_cur)) {
                if (n != 0) {
                    if (mode == 36) target = func_002891d0(camp_menu_list_sel)->sub;
                    else if (mode == 13) target = func_002891d0(camp_menu_sub_sel);
                    else target = func_002891d0(camp_menu_list_sel);
                    Tz__LightCur__setParent(cm_top_light_cur, target);
                } else {
                    func_0028d5d0(cm_top_light_cur);
                }
            }
            if (n != 0) {
                if (func_0028acb8(camp_menu_list_sel) && Tz__MenuCursor__isExist(0)) {
                    record408_alloc_init(0);
                    func_0028d5d0(cm_top_light_cur);
                }
            }
        }
        if (n != 0 && func_0028acc8(sel) && func_00287cd0() == 0 && func_0028d6e8(cm_top_light_cur)
            && cm_top_light_cur->target != target) {
            Tz__LightCur__setParent(cm_top_light_cur, target);
        }
    } else {
        if (Tz__MenuCursor__isExist(n)) func_0028ce38();
        if (func_0028d6e8(cm_top_light_cur)) cm_top_light_cur->vt->update((VObj*)cm_top_light_cur);
    }

    if (mode < 0) return;
    if (mode < 37) {
        Tz__CmTop__DrawSelector(sel, mode, n);
        if (mode == 2 || mode == 5 || mode == 6 || mode == 7 || mode == 8 || mode == 9) {
            Tz__CmEquip__UpdateTopSelActive(0, func_00289310(sel));
        } else if (mode == 20 || mode == 22) {
            Tz__CmParty__UpdateTopSelActive(n, func_00289310(sel));
        } else if (mode == 26 || mode == 27 || mode == 29 || mode == 30 || mode == 31 || mode == 32 || mode == 33) {
            Tz__CmCustom__UpdateTopSelActive(0, func_00289310(sel));
        } else if (mode >= 16 && mode <= 19) {
            Tz__CmAbility__UpdateTopSelActive(0, func_00289310(sel));
        } else if (mode >= 11 && mode <= 13) {
            Tz__CmItem__UpdateTopSelActive(n, func_00289310(sel));
        }
    }
}
}  // namespace n00255df0

// 002566f0 (was src/anon/batch_w1613.cpp)
namespace n002566f0 {
void Tz__CmTop__UpdateHelpMess(void) asm("Tz__CmTop__UpdateHelpMess");
void cmitem_on_select_change(s32, s32, s32) asm("cmitem_on_select_change");
void Tz__CmStat__DrawUpdate(s32, s32, s32) asm("Tz__CmStat__DrawUpdate");
s32 func_00267270(void) asm("func_00267270");
void Tz__CmEquip__DrawUpdate(s32, s32, s32) asm("Tz__CmEquip__DrawUpdate");
void Tz__CmCustom__DrawUpdate(s32, s32, s32) asm("Tz__CmCustom__DrawUpdate");
void Tz__CmAbility__DrawUpdate(s32, s32, s32) asm("Tz__CmAbility__DrawUpdate");
void cmconfig_on_select_change(s32, s32, s32) asm("cmconfig_on_select_change");
s32 func_00287cd0(void) asm("func_00287cd0");
void Tz__Select__SetSeqNum(s32, s32, s32, s32, s32, s32, s32) asm("Tz__Select__SetSeqNum");
void func_002890e0(s32, s32, s32, s32, s32) asm("func_002890e0");
void* func_002891d0(s32) asm("func_002891d0");
s32 func_002891e8(s32) asm("func_002891e8");
s32 func_00289310(s32) asm("func_00289310");
s32 func_00289358(s32) asm("func_00289358");
void Tz__MenuCursor__SetParent(s32, void*) asm("Tz__MenuCursor__SetParent");
s32 Tz__MenuCursor__isExist(s32) asm("Tz__MenuCursor__isExist");
void Tz__LightCur__setParent(s32, void*) asm("Tz__LightCur__setParent");
s32 func_0028d6e8(s32) asm("func_0028d6e8");
extern s32 cm_top_light_cur asm("cm_top_light_cur");
// Draws the selector of the camp menu top page: sets the selector state and attaches the
// cursor to it.
/*TARGET 002566f0*/
void Tz__CmTop__DrawSelector(s32 a0, s32 a1, s32 a2) asm("Tz__CmTop__DrawSelector");
void Tz__CmTop__DrawSelector(s32 a0, s32 a1, s32 a2) {
    s32 s1 = func_00289310(a0);
    if (func_00287cd0() != 1) return;
    if (s1 == 0 && a1 == 24) s1 = func_00267270();
    if (s1 != 0) {
        s32 s4 = func_002891e8(a0);
        if (a1 != 2 && a1 != 5 && a1 != 6 && a1 != 7 && a1 != 8 && a1 != 9) {
            func_002890e0(a0, 1, 2, 0, -1);
            Tz__Select__SetSeqNum(a0, s4, 1, 1, 2, 0, -1);
        }
        if (Tz__MenuCursor__isExist(a2) != 0) {
            Tz__MenuCursor__SetParent(a2, func_002891d0(a0));
        }
        if (func_0028d6e8(cm_top_light_cur) != 0) {
            void* p;
            if (a1 == 36) p = (void*)((DkSprite*)func_002891d0(a0))->parent;
            else p = func_002891d0(a0);
            Tz__LightCur__setParent(cm_top_light_cur, p);
        }
    }
    if (s1 == 0 && func_00289358(a0) == 0) return;
    if (a1 == 0) { Tz__CmTop__UpdateHelpMess(); return; }
    if (a1 == 1 || a1 == 10 || a1 == 11 || a1 == 12 || a1 == 13 || a1 == 14) { cmitem_on_select_change(a0, a1, a2); return; }
    if ((u32)(a1 - 15) < 5) { Tz__CmAbility__DrawUpdate(a0, a1, a2); return; }
    if (a1 == 2 || a1 == 5 || a1 == 6 || a1 == 7 || a1 == 8 || a1 == 9) { Tz__CmEquip__DrawUpdate(a0, a1, a2); return; }
    if ((u32)(a1 - 25) < 3 || a1 == 29 || a1 == 30 || a1 == 31 || a1 == 32 || a1 == 33) { Tz__CmCustom__DrawUpdate(a0, a1, a2); return; }
    if (a1 == 36) { cmconfig_on_select_change(a0, 36, a2); return; }
    if ((u32)(a1 - 23) < 2) { Tz__CmStat__DrawUpdate(a0, a1, a2); return; }
}
}  // namespace n002566f0

// 00256a58 (was src/anon/batch_wcx2.cpp)
namespace n00256a58 {
// --------------------
struct E256a58 { u8 pad[20]; u16 id; u8 pad2[14]; };
extern s32 D_0035f01c_256 asm("camp_menu_list_sel");
extern E256a58 cm_top_sel_seq_table[] asm("cm_top_sel_seq_table");
s32 func_0028b040_x10886(s32) asm("func_0028b040");
s32 nth_set_bit_index(s32) asm("nth_set_bit_index");
void func_00263a58(s32, s32) asm("func_00263a58");
/*TARGET 00256a58*/
void Tz__CmTop__UpdateHelpMess() asm("Tz__CmTop__UpdateHelpMess");
void Tz__CmTop__UpdateHelpMess() {
    func_00263a58(cm_top_sel_seq_table[nth_set_bit_index(func_0028b040_x10886(D_0035f01c_256))].id, 1);
}
}  // namespace n00256a58

// 00256aa0 (was src/anon/auto80_199_queue.cpp)
namespace n00256aa0 {
// Camp menu top page: removes the menu object, the side sprite, the munny and time
// displays and the selection history.
/*TARGET 00256aa0*/
void cmtop_leave_menuobj_munny_time(void) asm("_Z30cmtop_leave_menuobj_munny_timev");
void cmtop_leave_menuobj_munny_time(void) {
    u32 s0 = func_00287dc0();
    if (dk_obj2d_is_registered(s0) != 0) {
        Tz__MenuObj__DestroyObj(s0);
    }

    if (dk_obj2d_is_registered(D_0035f040) != 0) {
        Obj00256aa0* obj = (Obj00256aa0*)D_0035f040;
        obj->vtbl->fn20(obj);
    }

    if (munnydraw_is_exist(D_0035f044) != 0) {
        munnydraw_leave_parts(D_0035f044);
    }

    if (timedraw_is_exist(cm_top_time_draw) != 0) {
        timedraw_leave_parts(cm_top_time_draw);
    }

    Tz__SelHist__LeaveAll();
}
}  // namespace n00256aa0

// 00256b40 (was src/anon/batch_w6.cpp)
namespace n00256b40 {
u32 func_002537c8(u32) asm("func_002537c8");
void func_0023fa08(void*, u32) asm("func_0023fa08");
extern u8 lead_data_layfile asm("lead_data_layfile");
/*TARGET 00256b40*/
void cmtop_set_lead_text(void) asm("cmtop_set_lead_text");
void cmtop_set_lead_text(void) {
    func_0023fa08(&lead_data_layfile, func_002537c8(2));
}
}  // namespace n00256b40

// 00256b68 (was src/tozawa/cmenu_top.cpp)
namespace Tz { namespace n00256b68 { // method (was CmTop::GetBaseSprite)
class Sprite;
extern u32 D_0035f028 asm("D_0035f028");
/*TARGET 00256b68*/
// 0x0027d408: definition moved into src/anon/unit_0027d2e8.cpp

dk::Sprite* CmTop_GetBaseSprite(s32 index) asm("_ZN2Tz5CmTop13GetBaseSpriteEi");
dk::Sprite* CmTop_GetBaseSprite(s32 index) {
    u32 base = D_0035f028;
    return reinterpret_cast<dk::Sprite*>(base + ((u32)index * 408));
}
} }  // Tz

// 00256b80 (was src/anon/batch_w6.cpp)
namespace n00256b80 {
struct S408 { u8 d[408]; };
u8 dk_obj2d_is_registered(S408*) asm("dk_obj2d_is_registered");
extern S408* D_0035f028 asm("D_0035f028");
/*TARGET 00256b80*/
u32 cmtop_part_exists(s32 i) asm("cmtop_part_exists");
u32 cmtop_part_exists(s32 i) {
    return dk_obj2d_is_registered(&D_0035f028[i]);
}
}  // namespace n00256b80

// 00256bb0 (was src/tozawa/cmenu_top.cpp)
namespace Tz { namespace n00256bb0 { // method (was CmTop::CreateShortCutInfo)
class Sprite;
extern u32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern u32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern u32 camp_menu_lay asm("camp_menu_lay");
// record884_type_index
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
// Top pause menu: creates the shortcut info text sprite if it is not shown yet.
/*TARGET 00256bb0*/
void CmTop_CreateShortCutInfo(dk::Sprite* sprite) asm("_ZN2Tz5CmTop18CreateShortCutInfoEPN2dk6SpriteE");
void CmTop_CreateShortCutInfo(dk::Sprite* sprite) {
    u32 s1 = (u32)sprite;
    u32 spriteMessage = CmTop::GetTopBase() + 2504;
    if (dk_obj2d_is_registered(spriteMessage) == 0) {
        u32 v0 = MenuCursor::GetPri(0);
        MenuCursor::Create(spriteMessage, v0, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 24, -1, 0x8454, 0);
        ((DkSpriteMessage*)spriteMessage)->align_type = 2;
    }
    MenuCursor::AttachSprite(spriteMessage, s1);
}
} }  // Tz

// 00256c40 (was src/tozawa/cmenu_top.cpp)
namespace Tz { namespace n00256c40 { // method (was CmTop::LeaveShortCutInfo)
// record884_type_index
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
void dk__Obj2D__DoubleSuicideOn(...) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(...) asm("dk_sprite_set_parent");
// Hides the shortcut info of the camp menu top page (unlinks its parent first).
/*TARGET 00256c40*/
void CmTop_LeaveShortCutInfo() asm("_ZN2Tz5CmTop17LeaveShortCutInfoEv");
void CmTop_LeaveShortCutInfo() {
    u32 sprite = CmTop::GetTopBase() + 2504;
    if (dk_obj2d_is_registered(sprite) != 0) {
        ((DkSprite*)sprite)->parent = 0;
        dk__Obj2D__DoubleSuicideOn(sprite);
        if (((DkSprite*)sprite)->parent != 0) {
            ((DkSprite*)sprite)->parent_seq = 0;
            dk__Obj2D__DoubleSuicideOn(sprite);
            if (((DkSprite*)sprite)->parent_seq != 0) {
                dk_sprite_set_parent(sprite, 0);
            }
        }
        ((dk::Obj2D*)sprite)->leave();
    }
}
} }  // Tz

// 00256cc0 (was src/anon/batch_w1893.cpp)
namespace n00256cc0 {
// 00168068: moved to src/anon/unit_00167358.cpp

// --- 00256cc0
extern u8 D_00372940[] asm("D_00372940");
extern u32 tz_menu_priority asm("tz_menu_priority");
extern u32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern u32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern u32 camp_menu_lay asm("camp_menu_lay");
u8* func_00257770(void) asm("func_00257770");
u32 YS__MESSAGE__Sprintf(u8*, u8*) asm("YS__MESSAGE__Sprintf");
s32 func_00192b30(u32) asm("func_00192b30");
u32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
s32 func_00192c90(u32, u8*) asm("func_00192c90");
void memcpy(u8*, u8*, s32) asm("memcpy");
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
void func_0028d980(u8*, u32, u32, u32, u32, s32, s32, s32, s32) asm("func_0028d980");
// Creates the pad help text on the camp menu top page (button hints) from message 0xb290
// and its arguments.
/*TARGET 00256cc0*/
void Tz__CmTop__CreatePadHelp(s32 a, s32 b, s32 c) asm("Tz__CmTop__CreatePadHelp");
void Tz__CmTop__CreatePadHelp(s32 a, s32 b, s32 c)
{
    u8 sep[16];
    s32 len = 0;
    u8* base = func_00257770();
    s32 seplen = func_00192b30(YS__MESSAGE__Sprintf(sep, D_00372940));
    u8* buf = base + 0xb290;
    if (c >= 0) {
        len = func_00192c90(YS__MESSAGE__Get(c), buf) - 1;
    }
    if (b >= 0) {
        if (len != 0) {
            memcpy(buf + len, sep, seplen);
            len += seplen;
        }
        len = len + func_00192c90(YS__MESSAGE__Get(b), buf + len) - 1;
    }
    if (a >= 0) {
        if (len != 0) {
            memcpy(buf + len, sep, seplen);
            len += seplen;
        }
        func_00192c90(YS__MESSAGE__Get(a), buf + len);
    }
    u8* o = base + 2940;
    if (!dk_obj2d_is_registered(o)) {
        u32 x = tz_menu_priority;
        func_0028d980(o, x, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 237, 238, -1, 0);
        ((DkSpriteMessage*)o)->text = (u32)buf;
        ((DkSpriteMessage*)o)->align_type = 1;
    }
}
}  // namespace n00256cc0

// 00256e30 (was src/tozawa/cmenu_top.cpp)
namespace Tz { namespace n00256e30 { // method (was CmTop::LoopPadHelp)
// record884_type_index
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
void func_0028da70(...) asm("func_0028da70");
// Steps the pause top page pad help sprite animation when it is registered.
/*TARGET 00256e30*/
void CmTop_LoopPadHelp() asm("_ZN2Tz5CmTop11LoopPadHelpEv");
void CmTop_LoopPadHelp() {
    u32 padHelp = CmTop::GetTopBase() + 2940;
    u32 registered = dk_obj2d_is_registered(padHelp);
    if (registered != 0) {
        func_0028da70(padHelp, 238);
    }
}
} }  // Tz

// 00256e80 (was src/tozawa/cmenu_top.cpp)
namespace Tz { namespace n00256e80 { // method (was CmTop::FadeOutPadHelp)
void func_0028dac8(...) asm("func_0028dac8");
/*TARGET 00256e80*/
void CmTop_FadeOutPadHelp() asm("_ZN2Tz5CmTop14FadeOutPadHelpEv");
void CmTop_FadeOutPadHelp() {
    func_0028dac8(CmTop::GetTopBase() + 2940, 239);
}
} }  // Tz

// 00256ea8 (was src/tozawa/cmenu_top.cpp)
namespace Tz { namespace n00256ea8 { // method (was CmTop::LeavePadHelp)
// record884_type_index
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
// Removes the pause top page pad help sprite when it is registered.
/*TARGET 00256ea8*/
void CmTop_LeavePadHelp() asm("_ZN2Tz5CmTop12LeavePadHelpEv");
void CmTop_LeavePadHelp() {
    u32 padHelp = CmTop::GetTopBase() + 2940;
    if (dk_obj2d_is_registered(padHelp) != 0) {
        ((dk::Obj2D*)padHelp)->leave();
    }
}
} }  // Tz

// 00256ef0 (was src/anon/batch_w5.cpp)
namespace n00256ef0 {
// 0x00226f90: definition moved into src/anon/unit_00224780.cpp

u8* func_00257770(void) asm("func_00257770");
u8 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
/*TARGET 00256ef0*/
u32 cmtop_list_obj_exists(void) asm("cmtop_list_obj_exists");
u32 cmtop_list_obj_exists(void) {
    return dk_obj2d_is_registered(func_00257770() + 2940);
}
}  // namespace n00256ef0

// 00256f18 (was src/anon/batch_w90.cpp)
namespace n00256f18 {
s32 func_0028acc8(void*) asm("func_0028acc8");
// 0x00248900: definition moved into src/anon/unit_00247ff0.cpp

// 00256f18
extern void* camp_menu_list_sel asm("camp_menu_list_sel");
extern void* camp_menu_sub_sel asm("camp_menu_sub_sel");
extern void* camp_menu_confirm_sel asm("camp_menu_confirm_sel");
s32 func_002892f8(void*) asm("func_002892f8");
void select_clear_items(void*) asm("select_clear_items");
// Clears the items of the three pause top select lists when they have items and are not busy.
/*TARGET 00256f18*/
void cmtop_clear_select_items(void) asm("cmtop_clear_select_items");
void cmtop_clear_select_items(void)
{
    if (camp_menu_list_sel) { s32 s = func_002892f8(camp_menu_list_sel); if (!func_0028acc8(camp_menu_list_sel) && s) select_clear_items(camp_menu_list_sel); }
    if (camp_menu_sub_sel) { s32 s = func_002892f8(camp_menu_sub_sel); if (!func_0028acc8(camp_menu_sub_sel) && s) select_clear_items(camp_menu_sub_sel); }
    if (camp_menu_confirm_sel) { s32 s = func_002892f8(camp_menu_confirm_sel); if (!func_0028acc8(camp_menu_confirm_sel) && s) select_clear_items(camp_menu_confirm_sel); }
}
}  // namespace n00256f18

// 00257000 (was src/anon/auto200_999.cpp)
namespace n00257000 {
extern u8 cm_top_cur_pos asm("cm_top_cur_pos");
/*TARGET 00257000*/
// 0x001e7650: definition moved into src/anon/unit_001e0cb8.cpp

void Tz__CmTop__ResetCurPos() asm("_Z22Tz__CmTop__ResetCurPosv");
// 0x001e7650: definition moved into src/anon/unit_001e0cb8.cpp

void Tz__CmTop__ResetCurPos() {
    s32 c = 0;
    s32 d = 0;
    do {
        u16 *p = (u16 *)((u8 *)&cm_top_cur_pos + d);
        s32 e = 37;
        do {
            *p = 0u;
            e -= 1;
            p += 1;
        } while (e >= 0);
        c += 1;
        d += 76;
    } while (c < 2);
}
}  // namespace n00257000

// 00257050 (was src/anon/tiny_auto80_solver.cpp)
namespace n00257050 {
extern u8 cm_top_cur_pos asm("cm_top_cur_pos");
/*TARGET 00257050*/
void func_00257050(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_00257050jjjjjjjj");
void func_00257050(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)&cm_top_cur_pos;
    r4 = (u32)(r4 << 1);    r4 = (u32)(r4 + r15);
    *(u16*)((u32)r4 + (s32)(0)) = (u16)r5;
    *(u16*)((u32)r4 + (s32)(76)) = (u16)r6;
}
}  // namespace n00257050

// 00257070 (was src/tozawa/cmenu_top.cpp)
namespace Tz { namespace n00257070 { // method (was CmTop::GetCurPos)
extern u32 cm_top_cur_pos asm("cm_top_cur_pos");
/*TARGET 00257070*/
s32 CmTop_GetCurPos(s32 index) asm("_ZN2Tz5CmTop9GetCurPosEi");
s32 CmTop_GetCurPos(s32 index) {
    return (s32)(*(s16*)((u32)&cm_top_cur_pos + ((u32)index << 1)));
}
} }  // Tz

// 00257088 (was src/tozawa/cmenu_top.cpp)
namespace Tz { namespace n00257088 { // method (was CmTop::GetCurTopPos)
extern u32 cm_top_cur_pos asm("cm_top_cur_pos");
/*TARGET 00257088*/
s32 CmTop_GetCurTopPos(s32 index) asm("_ZN2Tz5CmTop12GetCurTopPosEi");
s32 CmTop_GetCurTopPos(s32 index) {
    CmTopCurPos* p = (CmTopCurPos*)((u32)&cm_top_cur_pos + ((u32)index << 1));
    return (s32)(p->top[0]);
}
} }  // Tz

// 002570a0 (was src/tozawa/cmenu_top.cpp)
namespace Tz { namespace n002570a0 { // method (was CmTop::GetSelectPos)
/*TARGET 002570a0*/
s32 CmTop_GetSelectPos(s32 index) asm("_ZN2Tz5CmTop12GetSelectPosEi");
s32 CmTop_GetSelectPos(s32 index) {
    return (s32)(CmTop::GetCurPos(index) + CmTop::GetCurTopPos(index));
}
} }  // Tz

// 002570e0 (was src/tozawa/cmenu_top.cpp)
namespace Tz { namespace n002570e0 { // method (was CmTop::GetTopSelSeqTbl)
extern u16 cm_top_sel_seq_table asm("cm_top_sel_seq_table");
/*TARGET 002570e0*/
u16* CmTop_GetTopSelSeqTbl() asm("_ZN2Tz5CmTop15GetTopSelSeqTblEv");
u16* CmTop_GetTopSelSeqTbl() { return (u16*)&cm_top_sel_seq_table; }
} }  // Tz

// 002570f0 (was src/tozawa/cmenu_top.cpp)
namespace Tz { namespace n002570f0 { // method (was CmTop::GetScrBarSeqTbl)
extern u32 cm_top_scroll_bar_seq_table asm("cm_top_scroll_bar_seq_table");
/*TARGET 002570f0*/
void* CmTop_GetScrBarSeqTbl() asm("_ZN2Tz5CmTop15GetScrBarSeqTblEv");
void* CmTop_GetScrBarSeqTbl() { return &cm_top_scroll_bar_seq_table; }
} }  // Tz

// 00257100 (was src/tozawa/cmenu_top.cpp)
namespace Tz { namespace n00257100 { // method (was CmTop::GetTopPlateSeqTbl)
extern u32 cm_top_top_plate_seq_table asm("cm_top_top_plate_seq_table");
/*TARGET 00257100*/
void* CmTop_GetTopPlateSeqTbl(s32 index) asm("_ZN2Tz5CmTop17GetTopPlateSeqTblEi");
void* CmTop_GetTopPlateSeqTbl(s32 index) {
    return reinterpret_cast<void*>((u32)&cm_top_top_plate_seq_table + ((u32)index << 3));
}
} }  // Tz

// 00257118 (was src/tozawa/cmenu_top.cpp)
namespace Tz { namespace n00257118 { // method (was CmTop::GetTopPlate2SeqTbl)
extern u32 cm_top_plate2_seq_table asm("cm_top_plate2_seq_table");
/*TARGET 00257118*/
void* CmTop_GetTopPlate2SeqTbl(s32 index) asm("_ZN2Tz5CmTop18GetTopPlate2SeqTblEi");
void* CmTop_GetTopPlate2SeqTbl(s32 index) {
    return reinterpret_cast<void*>((u32)&cm_top_plate2_seq_table + ((u32)index << 3));
}
} }  // Tz

// 00257130 (was src/tozawa/cmenu_top.cpp)
namespace Tz { namespace n00257130 { // method (was CmTop::GetItemInfo)
extern u32 D_0035f014 asm("D_0035f014");  // cm_top_party_info + 4
/*TARGET 00257130*/
void* CmTop_GetItemInfo() asm("_ZN2Tz5CmTop11GetItemInfoEv");
void* CmTop_GetItemInfo() {
    return reinterpret_cast<void*>(D_0035f014);
}
} }  // Tz

// 00257140 (was src/tozawa/cmenu_top.cpp)
namespace Tz { namespace n00257140 { // method (was CmTop::GetFontColorSeqNum)
extern u32 cm_top_font_color_seq_table asm("cm_top_font_color_seq_table");
/*TARGET 00257140*/
s32 CmTop_GetFontColorSeqNum(s32 index) asm("_ZN2Tz5CmTop18GetFontColorSeqNumEi");
s32 CmTop_GetFontColorSeqNum(s32 index) {
    return (s32)(*(s16*)((u32)&cm_top_font_color_seq_table + ((u32)index << 1)));
}
} }  // Tz

// 00257158 (was src/anon/batch_w52.cpp)
namespace n00257158 {
u8* YS__ITEM_TABLE__Get(u32) asm("YS__ITEM_TABLE__Get");
// table24_find_by_id
s32 func_001a6598(u16) asm("func_001a6598");
// Returns the camp menu font colour for item `id`: plain items get colour 3 (or 0) when
// `b` is set, type 18 items depend on their state, others 0.
/*TARGET 00257158*/
s32 Tz__CmTop__GetItemFontColor(u32 id, s32 a, u8 b) asm("Tz__CmTop__GetItemFontColor");
s32 Tz__CmTop__GetItemFontColor(u32 id, s32 a, u8 b) {
    if (!id) return 0;
    u8* e = YS__ITEM_TABLE__Get(id);  // table24_find_by_id
    u8 t = e[2];
    if (t == 0) {
        if (b) {
            s32 r = 3;
            if (a) r = 0;
            return r;
        }
        return 0;
    }
    if (t == 18) return func_001a6598(((CmItemEnt*)e)->field_4) == 2 ? b != 0 : 0;
    return 0;
}
}  // namespace n00257158

// 002571e0 (was src/anon/perm_002571e0.cpp)
namespace n002571e0 {
typedef unsigned char u8;
typedef signed int s32;
struct W1950Obj
{
  u8 pad[0x18c];
  s32 f18c;
  s32 f190;
};
struct W1950Mgr
{
  u8 pad[0x18];
  u8 sub[1];
};
void func_00138c68(W1950Obj *, s32, s32) asm("_ZN2dk6Sprite12setOffsetPosEii");
void func_00138c78(W1950Obj *, s32 *, s32 *) asm("_ZN2dk6Sprite12getOffsetPosERiS1_");
void dk__Obj2D__DoubleSuicideOn(W1950Obj *) asm("dk__Obj2D__DoubleSuicideOn");
s32 dk_obj2d_is_registered(W1950Mgr *) asm("_Z22dk_obj2d_is_registeredjjjj");
s32 func_0023aa18(void *) asm("_ZN2YI8SEQUENCE9GetParamXEv");
s32 func_0023aa38(void *) asm("_ZN2YI8SEQUENCE9GetParamYEv");
void Tz__CmComm__CreateConfirmSelector(void *, s32, s32, s32, s32, s32, void *) asm("Tz__CmComm__CreateConfirmSelector");
void func_00288f48(void *, s32, s32, s32, s32) asm("_ZN2Tz6Select10SetMoveKeyEiiii");
W1950Obj *func_002891b8(void *, s32) asm("_ZN2Tz6Select10GetItemPtrEi");
s32 func_002892f8(void *) asm("_ZN2Tz6Select10GetItemMaxEv");
void func_0028af28(void *, s32) asm("_ZN2Tz6Select16SetDisableButtonEj");
void dk_sprite_set_parent(W1950Obj *, s32) asm("dk_sprite_set_parent");
extern s32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern s32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern s32 camp_menu_lay asm("camp_menu_lay");
extern void *camp_menu_confirm_sel asm("camp_menu_confirm_sel");
extern W1950Mgr *cm_top_seq asm("cm_top_seq");
extern u8 D_00372a10[] asm("D_00372a10");
// Opens the warning confirm window on the camp menu top page (the yes/no box for message
// 0x7549 and similar), creating the selector and its sprites.
/*TARGET 002571e0*/
void Tz__CmTop__SetupWarningConfirm(s32 arg0) asm("Tz__CmTop__SetupWarningConfirm");
void Tz__CmTop__SetupWarningConfirm(s32 arg0)
{
  s32 i;
  s32 x;
  s32 y;
  W1950Mgr **new_var;
  W1950Obj *o;
  Tz__CmComm__CreateConfirmSelector(camp_menu_confirm_sel, 0x7549, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, arg0, D_00372a10);
  func_00288f48(camp_menu_confirm_sel, 0x80, 0x40, 0, 0);
  func_0028af28(camp_menu_confirm_sel, 0x40);
  if (dk_obj2d_is_registered(cm_top_seq) == 0)
  {
    return;
  }
  for (i = 0; i < func_002892f8(camp_menu_confirm_sel); i++)
  {
    new_var = &cm_top_seq;
    o = func_002891b8(camp_menu_confirm_sel, i);
    o->f18c = (s32) (*new_var);
    dk__Obj2D__DoubleSuicideOn(o);
    if (o->f18c != 0)
    {
      o->f190 = 0;
      dk__Obj2D__DoubleSuicideOn(o);
      if (o->f190 != 0)
      {
        dk_sprite_set_parent(o, 0);
 do { } while (0);
      }
    }
    func_00138c78(func_002891b8(camp_menu_confirm_sel, i), &x, &y);
    x += func_0023aa18(cm_top_seq->sub);
    y += func_0023aa38(cm_top_seq->sub);
    func_00138c68(func_002891b8(camp_menu_confirm_sel, i), x, y);
    dk__Obj2D__DoubleSuicideOn(func_002891b8(camp_menu_confirm_sel, i));
  }

}
}  // namespace n002571e0

// 00257388 (was src/anon/batch_w89.cpp)
namespace n00257388 {
struct VObj2 { void (**vt)(VObj2*); };
struct Pt8 { s16 x, p, y, q; };
extern u32 cm_top_seq asm("cm_top_seq");
extern Pt8 camp_warning_window_pos0 asm("camp_warning_window_pos0");
extern Pt8 camp_warning_window_pos1 asm("camp_warning_window_pos1");
extern u32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern u32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern u32 camp_menu_lay asm("camp_menu_lay");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_0028d980(u32, u32, u32, u32, u32, s32, s32, u32, u32) asm("func_0028d980");
void func_00139620(u32) asm("func_00139620");
// Top pause menu: creates the warning window with one of two messages.
/*TARGET 00257388*/
void Tz__CmTop__SetupWarningWin(u32 a0, s32 a1) asm("Tz__CmTop__SetupWarningWin");
void Tz__CmTop__SetupWarningWin(u32 a0, s32 a1) {
    if (dk_obj2d_is_registered((void*)cm_top_seq)) ((VObj2*)cm_top_seq)->vt[5]((VObj2*)cm_top_seq);
    Pt8* t = !a1 ? &camp_warning_window_pos0 : &camp_warning_window_pos1;
    func_0028d980(cm_top_seq, 30022, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, t->x, t->y, a0, 0);
    func_00139620(cm_top_seq);
    ((DkSpriteMessage*)cm_top_seq)->align_type = 2;
    YiSequence* s = (YiSequence*)(cm_top_seq + 24);
    s->flags.w |= 8;
}
}  // namespace n00257388

// 00257458 (was src/anon/batch_w81.cpp)
namespace n00257458 {
typedef void (*VFnV81)(...);
struct VObjV81 { VFnV81* vt; };
s32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
// 0x00252c20: definition moved into src/anon/unit_00250fb8.cpp

// --- 00257458
extern u32 cm_top_seq asm("cm_top_seq");
extern u32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern u32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern u32 camp_menu_lay asm("camp_menu_lay");
struct P257 { s16 x, y, z, w; };
extern P257 camp_warning_window_pos0 asm("camp_warning_window_pos0");
extern P257 camp_warning_window_pos1 asm("camp_warning_window_pos1");
void func_0028d980(u32, u32, u32, u32, u32, s32, s32, s32, u32) asm("func_0028d980");
void func_00139620(u32) asm("func_00139620");
// Pause top menu: opens the warning window with text `a` at one of two positions chosen by `b`,
// replacing the window already on screen.
/*TARGET 00257458*/
void Tz__CmTop__SetupWarningWin_2(u32 a, s32 b) asm("Tz__CmTop__SetupWarningWin_2");
void Tz__CmTop__SetupWarningWin_2(u32 a, s32 b) {
    if (dk_obj2d_is_registered(cm_top_seq)) (*(VObjV81*)cm_top_seq).vt[5](cm_top_seq);
    P257* p;
    if (b == 0) p = &camp_warning_window_pos0; else p = &camp_warning_window_pos1;
    func_0028d980(cm_top_seq, 30022, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, p->x, p->z, -1, 0);
    ((DkSpriteMessage*)cm_top_seq)->text = a;
    func_00139620(cm_top_seq);
    ((DkSpriteMessage*)cm_top_seq)->align_type = 2;
    YiSequence* q = (YiSequence*)((u8*)cm_top_seq + 24);
    q->flags.w |= 8;
}
}  // namespace n00257458

// 00257530 (was src/anon/auto80_199_queue.cpp)
namespace n00257530 {
// Camp menu top page: plays the warning window animation for side `a0` and opens the
// confirm selection if it is not already open.
/*TARGET 00257530*/
void func_00257530(u32 a0) asm("_Z13func_00257530j");
void func_00257530(u32 a0) {
    u8* p;

    if (a0 != 0) {
        goto nonzero;
    }
    p = &camp_warning_window_pos0;
    goto cont;

nonzero:
    p = &camp_warning_window_pos1;

cont:
    func_0028dac8(cm_top_seq, ((CmWarnPos*)p)->field_2);

    if (func_0028acc8(camp_menu_confirm_sel) != 0) {
        if (func_0028acb8(camp_menu_confirm_sel) == 0) {
            func_0028aa40(camp_menu_confirm_sel);
        }
    }
}
}  // namespace n00257530

// 002575a8 (was src/tozawa/cmenu_top.cpp)
namespace Tz { namespace n002575a8 { // method (was CmTop::LeaveWarningWin)
extern u32 camp_menu_confirm_sel asm("camp_menu_confirm_sel");
extern u32 cm_top_seq asm("cm_top_seq");
// record884_type_index
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
u32 func_0028acc8(...) asm("func_0028acc8");
void func_0028abe0(...) asm("func_0028abe0");
// Top pause menu: closes the warning window and its confirm list.
/*TARGET 002575a8*/
void CmTop_LeaveWarningWin() asm("_ZN2Tz5CmTop15LeaveWarningWinEv");
void CmTop_LeaveWarningWin() {
    if (dk_obj2d_is_registered(cm_top_seq) != 0) {
        ObjCmTopWarningWin* obj = (ObjCmTopWarningWin*)cm_top_seq;
        obj->vtbl->fn20(obj);
    }

    if (func_0028acc8(camp_menu_confirm_sel) != 0) {
        func_0028abe0(camp_menu_confirm_sel);
    }
}
} }  // Tz

// 00257610 (was src/anon/auto80_199_queue.cpp)
namespace n00257610 {
// Pause menu top page: returns 1 if the warning window for side `a0` is shown and the
// menu sequence sprite is playing its loop animation.
/*TARGET 00257610*/
u32 Tz__CmTop__isLoopWarningWin(u32 a0) asm("_Z27Tz__CmTop__isLoopWarningWinj");
u32 Tz__CmTop__isLoopWarningWin(u32 a0) {
    u32 s0 = a0;
    if (func_002576d0(a0) == 0) {
        return 0;
    }

    u8* p;
    if (s0 != 0) {
        goto nonzero;
    }
    p = &camp_warning_window_pos0;
    goto cont;

nonzero:
    p = &camp_warning_window_pos1;

cont:
    s32 t4 = ((CmWarnPos*)p)->field_4;
    u32 anim = (u32)((DkSprite*)cm_top_seq)->anim;
    u32 result = anim ^ (u32)t4;
    result = (result < 1) ? 1u : 0u;
    return result;
}
}  // namespace n00257610

// 00257670 (was src/tozawa/cmenu_top.cpp)
namespace Tz { namespace n00257670 { // method (was CmTop::LoopWarningWin)
extern u32 cm_top_seq asm("cm_top_seq");
extern u8 camp_warning_window_pos0 asm("camp_warning_window_pos0");
extern u8 camp_warning_window_pos1 asm("camp_warning_window_pos1");
void func_0028da70(...) asm("func_0028da70");
// Camp menu top: shows warning window `which` (0 or 1) if enabled, by setting its
// sequence.
/*TARGET 00257670*/
void CmTop_LoopWarningWin(s32 which) asm("_ZN2Tz5CmTop14LoopWarningWinEi");
void CmTop_LoopWarningWin(s32 which) {
    u32 warnIndex = (u32)which;
    if (CmTop::IsWarningEnabled(warnIndex) == 0) {
        return;
    }

    u8* p;
    if (warnIndex != 0u) {
        goto nonzero;
    }
    p = &camp_warning_window_pos0;
    goto cont;

nonzero:
    p = &camp_warning_window_pos1;

cont:
    func_0028da70(cm_top_seq, ((CmWarnPos*)p)->field_4);
}
} }  // Tz

// 002576d0 (was src/anon/batch_w17.cpp)
namespace n002576d0 {
u32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
// 0x00246968: definition moved into src/anon/unit_00242478.cpp

extern u32 cm_top_seq asm("cm_top_seq");
extern u32 camp_menu_confirm_sel asm("camp_menu_confirm_sel");
u32 func_0028acc8(u32) asm("func_0028acc8");
u32 IsWarningEnabled(...) asm("_ZN2Tz5CmTop16IsWarningEnabledEz");
// Returns 1 while the pause top warning sprite or its confirm cursor is active.
/*TARGET 002576d0*/
u32 IsWarningEnabled(...) asm("_ZN2Tz5CmTop16IsWarningEnabledEz");
u32 IsWarningEnabled(...) {
    u32 r = dk_obj2d_is_registered((void*)cm_top_seq);
    if (r == 0) r = func_0028acc8(camp_menu_confirm_sel);
    return r;
}
}  // namespace n002576d0

// 00257708 (was src/tozawa/cmenu_top.cpp)
namespace Tz { namespace n00257708 { // method (was CmTop::SetHideCursor)
extern u8 D_0035f054 asm("D_0035f054");
/*TARGET 00257708*/
void CmTop_SetHideCursor(bool value) asm("_ZN2Tz5CmTop13SetHideCursorEb");
void CmTop_SetHideCursor(bool value) {
    u32 v = (u32)value & 0xffu;
    *(u8*)&D_0035f054 = (u8)v;
}
} }  // Tz

// 00257718 (was src/tozawa/cmenu_top.cpp)
namespace Tz { namespace n00257718 { // method (was CmTop::SetDelCursor)
extern u8 D_0035f055 asm("D_0035f055");
/*TARGET 00257718*/
void CmTop_SetDelCursor(bool value) asm("_ZN2Tz5CmTop12SetDelCursorEb");
void CmTop_SetDelCursor(bool value) {
    u32 v = (u32)value & 0xffu;
    D_0035f055 = (u8)v;
}
} }  // Tz

// 00257728 (was src/tozawa/cmenu_top.cpp)
namespace Tz { namespace n00257728 { // method (was CmTop::DelCursor)
extern u32 cm_top_light_cur asm("cm_top_light_cur");
// Pause menu top page: deletes all menu cursors, including the light cursor if it is
// still alive.
/*TARGET 00257728*/
void CmTop_DelCursor() asm("_ZN2Tz5CmTop9DelCursorEv");
void CmTop_DelCursor() {
    MenuCursor::DeleteAll();
    if (MenuCursor::isAlive(cm_top_light_cur) != 0) {
        u32 t7 = cm_top_light_cur;
        Ta80Vtbl* t6 = (Ta80Vtbl*)(*(u32*)t7);
        u32 t5 = t6->slot_14;
        ((void(*)(u32))t5)(t7);
    }
}
} }  // Tz

// 00257770 (was src/tozawa/cmenu_top.cpp)
namespace Tz { namespace n00257770 { // method (was CmTop::GetListBuffer)
extern u32 cm_top_list_buffer asm("cm_top_list_buffer");
/*TARGET 00257770*/
void* CmTop_GetListBuffer() asm("_ZN2Tz5CmTop13GetListBufferEv");
void* CmTop_GetListBuffer() { return reinterpret_cast<void*>(cm_top_list_buffer); }
} }  // Tz

// 00257780 (was src/anon/tiny_auto80_queue.cpp)
namespace n00257780 {
u32 cmtop_any_sub_obj_exists(...) asm("cmtop_any_sub_obj_exists");
u32 cmtop_any_list_obj_exists(...) asm("cmtop_any_list_obj_exists");
// Returns whether any object of the pause menu top page still exists.
/*TARGET 00257780*/
u32 cmtop_any_obj_exists(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z20cmtop_any_obj_existsjjjjjjjj");
u32 cmtop_any_obj_exists(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())cmtop_any_sub_obj_exists)();
    if (r2 == 0u) {
        r2 = ((u32(*)())cmtop_any_list_obj_exists)();
    }
    return r2;
}
}  // namespace n00257780

// 002577b0 (was src/anon/batch_w3732.cpp)
namespace n002577b0 {
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
extern u8* cm_top_list_buffer asm("cm_top_list_buffer");
/*TARGET 002577b0*/
// 002577b0: runs check dk_obj2d_is_registered over every slot of the cm_top_list_buffer block (7 singles, then 24 rows of 4);
// returns the first nonzero result. The loop result lives in its own variable and leaves by break: that keeps
// a return copy at the loop exit until register allocation, so the exits lose their loop-exit mark and reorg
// fills them from the epilogue (bnezl + ld s0) like the original.
s32 cmtop_any_sub_obj_exists(void) asm("cmtop_any_sub_obj_exists");
// 002577b0: runs check dk_obj2d_is_registered over every slot of the cm_top_list_buffer block (7 singles, then 24 rows of 4);
// returns the first nonzero result. The loop result lives in its own variable and leaves by break: that keeps
// a return copy at the loop exit until register allocation, so the exits lose their loop-exit mark and reorg
// fills them from the epilogue (bnezl + ld s0) like the original.
s32 cmtop_any_sub_obj_exists(void) {
    s32 i;
    s32 r = 0;
    s32 t;
    if (cm_top_list_buffer) {
        r = dk_obj2d_is_registered(cm_top_list_buffer);
        if (r) return r;
        r = dk_obj2d_is_registered(cm_top_list_buffer + 0x198);
        if (r) return r;
        r = dk_obj2d_is_registered(cm_top_list_buffer + 0x330);
        if (r) return r;
        r = dk_obj2d_is_registered(cm_top_list_buffer + 0x4c8);
        if (r) return r;
        r = dk_obj2d_is_registered(cm_top_list_buffer + 0x660);
        if (r) return r;
        r = dk_obj2d_is_registered(cm_top_list_buffer + 0x814);
        if (r) return r;
        r = dk_obj2d_is_registered(cm_top_list_buffer + 0x9c8);
        if (r) return r;
        for (i = 0; i < 24; i++) {
            t = dk_obj2d_is_registered(cm_top_list_buffer + i * 0x1b4 + 0xd30);
            if (t) break;
            t = dk_obj2d_is_registered(cm_top_list_buffer + i * 0x1b4 + 0x3610);
            if (t) break;
            t = dk_obj2d_is_registered(cm_top_list_buffer + i * 0x1b4 + 0x5ef0);
            if (t) break;
            t = dk_obj2d_is_registered(cm_top_list_buffer + i * 0x198 + 0x87d0);
            if (t) break;
        }
        return t;
    }
    return r;
}
}  // namespace n002577b0

// 00257910 (was src/anon/auto80_199_queue.cpp)
namespace n00257910 {
// Returns nonzero if any of the three camp menu top list window sprites is registered.
/*TARGET 00257910*/
u32 cmtop_any_list_obj_exists(void) asm("_Z25cmtop_any_list_obj_existsv");
u32 cmtop_any_list_obj_exists(void) {
    u32 result = dk_obj2d_is_registered(cm_top_list_buffer + 0xb350);
    if (result != 0) {
        return result;
    }

    result = dk_obj2d_is_registered(cm_top_list_buffer + 0xb504);
    if (result != 0) {
        return result;
    }

    u32 r3 = dk_obj2d_is_registered(cm_top_list_buffer + 0xb6b8);
    result = r3;
    return result;
}
}  // namespace n00257910

// 00257970 (was src/anon/batch_w49.cpp)
namespace n00257970 {
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
// 0x0024f240: definition moved into src/anon/unit_0024e7e8.cpp

extern u8* cm_top_list_buffer asm("cm_top_list_buffer");
/*TARGET 00257970*/
void cmtop_list_find_registered(void) asm("cmtop_list_find_registered");
void cmtop_list_find_registered(void) {
    for (s32 i = 0; i < 24; i++)
        if (dk_obj2d_is_registered(cm_top_list_buffer + i * 408 + 0x87d0)) break;
}
}  // namespace n00257970

// 002579e0 (was src/anon/tiny_jal_tail_wrappers.cpp)
namespace n002579e0 {
u32 cmtop_leave_list_objs() asm("_Z21cmtop_leave_list_objsv");
u32 Tz__CmTop__LeaveListSubWin() asm("_Z26Tz__CmTop__LeaveListSubWinv");
/*TARGET 002579e0*/
u32 cmtop_leave_list_all(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20cmtop_leave_list_alljjjj");
u32 cmtop_leave_list_all(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = cmtop_leave_list_objs();
    return Tz__CmTop__LeaveListSubWin();
}
}  // namespace n002579e0

// 00257a00 (was src/anon/batch_w295.cpp)
namespace n00257a00 {
// 0x0022f018: definition moved into src/anon/unit_0022d358.cpp
typedef void (*VF5)(void*);
struct O408a { VF5* vt; u8 pad[404]; };
struct O436a { VF5* vt; u8 pad[432]; };
struct W5 { O408a a[5]; u8 p0[28]; O436a b[2]; O436a x; O436a c[24]; O436a d[24]; O436a e[24]; O408a f[24]; };
extern W5* cm_top_list_buffer asm("cm_top_list_buffer");
s32 chk_139d78(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void lv_139510(void*) asm("_ZN2dk5Obj2D5leaveEv");
void cmtop_leave_list_objs(void) asm("_Z21cmtop_leave_list_objsv");
// Hides every registered sprite of the camp menu top list (headers, both columns and the
// 24 list rows).
/*TARGET 00257a00*/
void cmtop_leave_list_objs(void) asm("_Z21cmtop_leave_list_objsv");
void cmtop_leave_list_objs(void) {
  s32 i;
  if (chk_139d78(&cm_top_list_buffer->a[0])) lv_139510(&cm_top_list_buffer->a[0]);
  if (chk_139d78(&cm_top_list_buffer->a[1])) lv_139510(&cm_top_list_buffer->a[1]);
  if (chk_139d78(&cm_top_list_buffer->a[2])) lv_139510(&cm_top_list_buffer->a[2]);
  if (chk_139d78(&cm_top_list_buffer->a[3])) lv_139510(&cm_top_list_buffer->a[3]);
  if (chk_139d78(&cm_top_list_buffer->a[4])) lv_139510(&cm_top_list_buffer->a[4]);
  if (chk_139d78(&cm_top_list_buffer->b[0])) lv_139510(&cm_top_list_buffer->b[0]);
  if (chk_139d78(&cm_top_list_buffer->b[1])) lv_139510(&cm_top_list_buffer->b[1]);
  for (i = 0; i < 24; i++) {
    if (chk_139d78(&cm_top_list_buffer->c[i])) cm_top_list_buffer->c[i].vt[5](&cm_top_list_buffer->c[i]);
    if (chk_139d78(&cm_top_list_buffer->d[i])) cm_top_list_buffer->d[i].vt[5](&cm_top_list_buffer->d[i]);
    if (chk_139d78(&cm_top_list_buffer->e[i])) cm_top_list_buffer->e[i].vt[5](&cm_top_list_buffer->e[i]);
    if (chk_139d78(&cm_top_list_buffer->f[i])) cm_top_list_buffer->f[i].vt[5](&cm_top_list_buffer->f[i]);
  }
}
}  // namespace n00257a00

// 00257be0 (was src/anon/batch_w61.cpp)
namespace n00257be0 {
// 0x002282f0: definition moved into src/anon/unit_00224780.cpp

s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_00139510(void*) asm("func_00139510");
extern u8* cm_top_list_buffer asm("cm_top_list_buffer");
void Tz__CmTop__LeaveListSubWin(void*) asm("_Z26Tz__CmTop__LeaveListSubWinPv");
// Removes the pause top page sub window sprites that are registered.
/*TARGET 00257be0*/
void Tz__CmTop__LeaveListSubWin(void*) asm("_Z26Tz__CmTop__LeaveListSubWinPv");
void Tz__CmTop__LeaveListSubWin(void*) {
    if (dk_obj2d_is_registered(cm_top_list_buffer + 0xb350)) func_00139510(cm_top_list_buffer + 0xb350);
    if (dk_obj2d_is_registered(cm_top_list_buffer + 0xb504)) func_00139510(cm_top_list_buffer + 0xb504);
    if (dk_obj2d_is_registered(cm_top_list_buffer + 0xb6b8)) func_00139510(cm_top_list_buffer + 0xb6b8);
}
}  // namespace n00257be0

// 00257c78 (was src/anon/batch_wcx2.cpp)
namespace n00257c78 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
extern u8 area_current asm("area_current");
// 0x0024c6a0: definition moved into src/anon/unit_0024ba58.cpp

extern u32 cm_top_party_info asm("cm_top_party_info");
extern s8 D_0035f058 asm("D_0035f058");
extern s8 D_0035f059 asm("D_0035f059");
extern s8 D_0035f05a asm("D_0035f05a");
extern s8 D_0035f064 asm("D_0035f064");
extern u8 D_0035f060[] asm("D_0035f060");
s32 func_00281100(u32) asm("func_00281100");
s32 func_002813b8(void) asm("func_002813b8");
s32 func_0027aa78(void) asm("func_0027aa78");
u8* func_001a8bd0(s32) asm("func_001a8bd0");
s32 get_bits5_at(u8*, s32) asm("get_bits5_at");
// get_bits5_at
void Tz__CmTop__ResetCurPos(void) asm("Tz__CmTop__ResetCurPos");
// Checks the camp menu top page cursor: resets it when the entry it points at is no
// longer available.
/*TARGET 00257c78*/
void Tz__CmTop__ChkCurPos(void) asm("Tz__CmTop__ChkCurPos");
void Tz__CmTop__ChkCurPos(void)
{
    s32 i = 0;
    s32 cnt = 0;
    s32 cur = func_00281100(cm_top_party_info);
    s32 m = func_002813b8();
    for (; i < 7; i++) cnt += (m >> i) & 1;
    s32 flag = func_0027aa78() != 0;
    s32 d = 0;
    if (cur != D_0035f058 || D_0035f059 != cnt || D_0035f05a != flag || D_0035f064 != area_current) d = 1;
    s32 chg = d;
    if (!d && cur == D_0035f058) {
        u8* a = func_001a8bd0(-1);
        for (i = 0; i < 4; i++) {
            if (get_bits5_at(D_0035f060, i) != get_bits5_at(a, i)) {  // get_bits5_at
                chg = 1;
                break;
            }
        }
    }
    if (chg) Tz__CmTop__ResetCurPos();
    D_0035f059 = cnt;
    D_0035f05a = flag;
    D_0035f058 = cur;
    D_0035f064 = area_current;
}
}  // namespace n00257c78

// 00257e00 (was src/anon/batch_w3699.cpp)
namespace n00257e00 {
struct Ent { u8 pad[0x1c]; s8 a[4]; s8 b[4]; };
struct Sub { u8 pad[0x54]; u16 f54; };
struct Obj2 { u8 pad[0x244]; Sub* p244; };
extern Ent cm_top_sel_seq_table[] asm("cm_top_sel_seq_table");
extern void* cm_top_party_info asm("cm_top_party_info");
s32 func_001a6d08(s32) asm("func_001a6d08");
s32 func_00281100(void*) asm("func_00281100");
Obj2* func_00281180(void*, s32) asm("func_00281180");
s32 func_00181500(s32) asm("func_00181500");
// Returns which entries of the camp menu top page can be chosen right now (bit mask),
// from story flags and the party state.
/*TARGET 00257e00*/
s32 Tz__CmTop__GetEnbableSelector(void) asm("Tz__CmTop__GetEnbableSelector");
s32 Tz__CmTop__GetEnbableSelector(void) {
    s32 i, j;
    s32 ok;
    s32 mask = 0;
    for (i = 0; i < 8; i++) {
        if (i == 1) continue;
        Ent* e = &cm_top_sel_seq_table[i];
        ok = 1;
        {
            s8* p;
            j = 0;
            p = e->a;
            for (; j < 4; j++) {
                s8 c = *p++;
                if (c < 0) break;
                if (func_001a6d08(c) == 0) { ok = 0; break; }
            }
        }
        if (!ok) continue;
        Ent* f;
        for (j = 0, f = &cm_top_sel_seq_table[i]; j < 4; j++) {
            s8 c = *(f->b + j);
            if (c < 0) break;
            if (func_001a6d08(c) != 0) { ok = 0; break; }
        }
        if (ok) mask |= 1 << i;
    }
    ok = 0;
    for (i = 0; i < func_00281100(cm_top_party_info); i++) {
        ok = (func_00281180(cm_top_party_info, i)->p244->f54 & 0x7fff) != 0;
        if (ok) break;
    }
    if (ok) {
        if (func_00181500(0x817) && !func_00181500(0x849)) ok = 0;
        if (ok) mask |= 2;
    }
    return mask;
}
}  // namespace n00257e00

// 00257fa8 (was src/anon/batch_w28.cpp)
namespace n00257fa8 {
extern u16 cm_top_enabled_selectors asm("cm_top_enabled_selectors");
/*TARGET 00257fa8*/
// Index of the n-th set bit (of 8) in the mask, or -1.
s32 nth_set_bit_index(s32 n) asm("nth_set_bit_index");
// Index of the n-th set bit (of 8) in the mask, or -1.
s32 nth_set_bit_index(s32 n) {  // nth_set_bit_index
    s32 r = -1;
    s32 m = cm_top_enabled_selectors;
    s32 c = 0;
    for (s32 i = 0; i < 8; i++) {
        if ((u8)((m >> i) & 1)) {
            if (c == n) { r = i; break; }
            c++;
        }
    }
    return r;
}
}  // namespace n00257fa8

// 00257ff8 (was src/anon/batch_w29.cpp)
namespace n00257ff8 {
extern u16 cm_top_enabled_selectors asm("cm_top_enabled_selectors");
/*TARGET 00257ff8*/
// Rank of bit n among the set bits of cm_top_enabled_selectors (-1 if not set).
s32 cmtop_bitmask_rank(s32 n) asm("cmtop_bitmask_rank");
// Rank of bit n among the set bits of cm_top_enabled_selectors (-1 if not set).
s32 cmtop_bitmask_rank(s32 n) {
    s32 r = -1;
    s32 m = cm_top_enabled_selectors;
    s32 k = 0;
    for (s32 i = 0; i < 8; i++) {
        if ((u8)((m >> i) & 1)) {
            if (i == n) { r = k; break; }
            k++;
        }
    }
    return r;
}
}  // namespace n00257ff8

// 00258048 (was src/tozawa/cmenu_top.cpp)
namespace Tz { namespace n00258048 { // method (was CmTop::GetSram)
u32 getSaveRam() asm("_Z10getSaveRamv");
/*TARGET 00258048*/
u32 CmTop_GetSram() asm("_ZN2Tz5CmTop7GetSramEv");
u32 CmTop_GetSram() {
    u32 result = getSaveRam();
    result = (u32)((s32)result + 16808);
    return result;
}
} }  // Tz

// 00258068 (was src/anon/auto200_999.cpp)
namespace n00258068 {
extern u16 cm_top_enabled_selectors asm("cm_top_enabled_selectors");
/*TARGET 00258068*/
// 0x00226f78: definition moved into src/anon/unit_00224780.cpp

u32 Tz__CmTop__isEnableSelector(u32 a0) asm("_Z27Tz__CmTop__isEnableSelectorj");
// 0x00226f78: definition moved into src/anon/unit_00224780.cpp

u32 Tz__CmTop__isEnableSelector(u32 a0) {  // get_global_bit
    s32 v = cm_top_enabled_selectors;
    v >>= a0;
    v &= 1;
    u8 ret = (u8)v;
    return ret;
}
}  // namespace n00258068

// 00258080 (was src/anon/batch_w53.cpp)
namespace n00258080 {
extern s8 D_00372958[] asm("D_00372958");
s32 func_00287bc0(void) asm("func_00287bc0");
/*TARGET 00258080*/
// 0x00252618: definition moved into src/anon/unit_00250fb8.cpp

// Look the current id up in a -1 terminated table.
void func_00258080(s32* a, s32* b) asm("func_00258080");
// 0x00252618: definition moved into src/anon/unit_00250fb8.cpp

// Look the current id up in a -1 terminated table.
void func_00258080(s32* a, s32* b) {
    s32 v = func_00287bc0();
    bool found = false;
    for (s32 i = 0; D_00372958[i] >= 0; i++) {
        if (v == D_00372958[i]) {
            found = true;
            break;
        }
    }
    if (!found) {
        *a = 25;
        *b = 23;
    } else {
        *a = 22;
        *b = 21;
    }
}
}  // namespace n00258080

// 00258108 (was src/tozawa/cmenu_top.cpp)
namespace Tz { namespace n00258108 { // method (was CmTop::GetPartyInfo)
extern u32 cm_top_party_info asm("cm_top_party_info");
/*TARGET 00258108*/
void* CmTop_GetPartyInfo() asm("_ZN2Tz5CmTop12GetPartyInfoEv");
void* CmTop_GetPartyInfo() { return reinterpret_cast<void*>(cm_top_party_info); }
} }  // Tz

// 00258118 (was unwritten gap)
namespace n00258118 {
s32 func_00258118(void) asm("func_00258118");
s32 func_00258118(void) { return 1; }
}  // namespace

// 00258120 (was src/anon/tiny_auto80_queue.cpp)
namespace n00258120 {
u32 YS__MEMBER__MEMBER(...) asm("YS__MEMBER__MEMBER");
// obj_set_header_bytes
extern u8 D_0035f060 asm("D_0035f060");
// Static constructor that sets up a global member data block.
/*TARGET 00258120*/
void func_00258120(u32 a0, u32 a1) asm("_Z13func_00258120jj");
void func_00258120(u32 a0, u32 a1) {
    u32 t7 = 0xffffu;
    if (a1 != t7) {
        return;
    }
    t7 = 1u;
    if (a0 != t7) {
        return;
    }
    u32 t0 = (u32)&D_0035f060;
    a0 = t0;
    YS__MEMBER__MEMBER(a0);  // obj_set_header_bytes
}
}  // namespace n00258120

// 00258158 (was src/anon/batch_w18.cpp)
namespace n00258158 {
u8 dk__Sprite__dtor_2(void*) asm("dk__Sprite__dtor_2");
// Destroys the three sprites of a party entry.
/*TARGET 00258158*/
u8 party_exit_three_parts(u8* p) asm("party_exit_three_parts");
u8 party_exit_three_parts(u8* p) {
    dk__Sprite__dtor_2(p + 872);
    dk__Sprite__dtor_2(p + 436);
    return dk__Sprite__dtor_2(p);
}
}  // namespace n00258158

// 00258190 (was src/anon/tiny_wrappers_more.cpp)
namespace n00258190 {
u32 func_00258120(u32, u32, u32, u32) asm("_Z13func_00258120jjjj");
/*TARGET 00258190*/
// 0x002422a0: definition moved into src/anon/unit_00241fd0.cpp


u32 Tz__CmTop__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22Tz__CmTop__static_initjjjj");
// 0x002422a0: definition moved into src/anon/unit_00241fd0.cpp


u32 Tz__CmTop__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_00258120(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace n00258190

// 002581b0 (was whole asm, never written in C): CmTop init. The layout file object is built with a
// new-expression (operator new on the heap, then the Tz::LayFile constructor), which gives retail's store order.
void* operator new(unsigned int, u32) asm("func_001063c0");
namespace Tz {
class LayFile {
public:
    LayFile();
    u8 pad[28];
};
}  // namespace Tz
namespace n002581b0 {
struct AV { void* (*alloc)(void*, u32, u32); };
struct AO { AV* vt; };
struct AH { u8 pad[20]; AO* a; };
extern AH* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 pause_menu_active asm("pause_menu_active");
extern u8 D_0035f069 asm("D_0035f069");
extern u8 D_0035f06a asm("D_0035f06a");
extern s8 D_0035f06b asm("D_0035f06b");
extern s16 D_0035f06c asm("D_0035f06c");
extern s16 tz_pause_next_menu_id asm("tz_pause_next_menu_id");
extern void* pause_layfile asm("pause_layfile");
extern void* pause_layout asm("pause_layout");
extern void* pause_bg_sprite asm("pause_bg_sprite");
extern void* pause_fade_sprite asm("pause_fade_sprite");
void movie_sound_pause_request(s32) asm("movie_sound_pause_request");
u32 func_00103570(void) asm("func_00103570");
void* func_001063c0(s32, u32) asm("func_001063c0");
void func_0023f800(void*) asm("func_0023f800");
void func_00239700(u8*) asm("func_00239700");
void Tz__Selector__SetSelectorData(s32, s32, s32) asm("Tz__Selector__SetSelectorData");
u8* func_00103eb0(void) asm("func_00103eb0");
void TASK_MANAGER__create_thread(u32, s32, s32, void (*)(u32), s32) asm("TASK_MANAGER__create_thread");
void func_00258468(u32) asm("func_00258468");
static inline u8* mk(void) { AO* a = dk_obj2d_heap->a; u8* p = (u8*)a->vt->alloc(a, 408, 0); *(u8**)p = dk_sprite_vtable; ((DkSprite*)p)->flags = 0; func_00239700(p + 24); return p; }
// Camp menu start: pauses movie sound, allocates the layout file and sprites, resets the
// selector and starts the menu thread.
void func_002581b0(void) asm("func_002581b0");
void func_002581b0(void) {
    pause_menu_active = 1;
    movie_sound_pause_request(1);
    pause_layfile = new (func_00103570()) Tz::LayFile;
    pause_layout = 0;
    pause_bg_sprite = mk();
    D_0035f06c = 9;
    pause_fade_sprite = mk();
    tz_pause_next_menu_id = -1;
    Tz__Selector__SetSelectorData(0, 0, -1);
    D_0035f069 = 0;
    D_0035f06a = 0;
    D_0035f06b = 0;
    TASK_MANAGER__create_thread(((Ta80Sys*)func_00103eb0())->task_mgr, 0, 1998, func_00258468, 4096);
}
}
