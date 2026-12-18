/*
 * System overview: part of the camp menu "Config" page (Tz::CmConfig).
 * What it does in the game: Tz::CmConfig::CreateList builds the list of options (camera, vibration,
 *   sound and the like) with their current values.
 * Connections: Tz::CmConfig::UpdateList (unit_0027d008.cpp) refreshes the same list; the option
 *   values come from the system config data.
 */
#include "../common/types.h"
#include "../harata/libdk/sprite_obj.h"
extern "C" {
extern s32 tz_menu_priority;
extern s32 camp_menu_lay_unit_image;
extern s32 camp_menu_lay_unit_seq;
extern s32 D_0035ef6c;
extern s32 camp_menu_lay;
extern s32 camp_menu_list_sel;
extern s8* cm_config_work;
extern const s16 cm_config_option_values_default[2];
u8* func_00257770(void);
void func_0028d8c0(void*, s32, s32, s32, s32, s32, s32, s32);
void func_0028d980(void*, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_0023aa78(void*);
s32 func_0023aa98(void*);
void func_0028dcc0(void*, void*);
void func_00138c68(void*, s32, s32);
void func_00138c10(void*, s32);
void func_00139620(void*);
void func_00139688(void*);
void func_00288d80(s32, s32, s32, s32, s32, s32, s16*, s16*);
void* func_002891b8(s32, s32);
void* func_0027d488(s32, s32);

// Builds the list of options in the camp menu Config page with their current values.
void Tz__CmConfig__CreateList(void) {
    s32 i;
    s16 arr[4];
    s32 h;
    u8* p = func_00257770();
    s32 k = tz_menu_priority;
    s32 n = k - 2;
    func_0028d8c0(p, n, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 233, 234, 0);
    n = k - 1;
    for (i = 0; i < 9; i++) {
        u8* e = p + i * 0x1b4 + 0xd30;
        func_0028d980(e, n, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 279, -1, -1, 0);
        h = func_0023aa78(e + 0x18);
        func_0028dcc0(e, p);
        func_00138c68(e, 0, i * h);
        func_00139620(e);
        func_00139688(e);
        ((DkSpriteMessage*)e)->align_type = 2;
    }
    const s16* tb = cm_config_option_values_default;
    const s16* tb2 = cm_config_option_values_default;
    for (i = 0; i < 9; i++) {
        s32 c;
        for (c = 0; c < 4; c++) {
            u8* e = p + i * 0x6d0 + c * 0x1b4 + 0x3610;
            s16 col;
            s32 w, hh;
            if (i == 9) col = tb2[0];
            else if (cm_config_work[i] == c) col = tb[0];
            else col = tb[1];
            func_0028d980(e, n, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, col, -1, -1, 0);
            func_0028dcc0(e, p);
            w = func_0023aa78(e + 0x18);
            hh = func_0023aa98(e + 0x18);
            func_00138c10(e, D_0035ef6c);
            func_00138c68(e, w * c, i * h);
            func_00139620(e);
            func_00139688(e);
            ((DkSpriteMessage*)e)->text_off_x = hh;
            ((DkSpriteMessage*)e)->text_off_y = 0;
            ((DkSpriteMessage*)e)->align_type = 2;
        }
    }
    for (i = 0; i < 4; i++) arr[i] = D_0035ef6c;
    for (i = 0; i < 9; i++) {
        void* v;
        func_00288d80(camp_menu_list_sel, i, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, -1, arr, arr);
        func_00139620(func_002891b8(camp_menu_list_sel, i));
        v = func_0027d488(i, 0);
        func_0028dcc0(func_002891b8(camp_menu_list_sel, i), v);
    }
}
}
