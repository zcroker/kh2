/*
 * System overview: part of the camp menu "Config" page (Tz::CmConfig).
 * What it does in the game: Tz::CmConfig::UpdateList refreshes the option list: for each option it
 *   sets the text and current value and marks the selected one.
 * Connections: Tz::CmConfig::CreateList (unit_0027ccf8.cpp) builds the list first.
 */
#include "../common/types.h"
struct W1610Cl { u8 pad[24]; u8 sub[384]; s32 txt; s32 h; s32 z; u8 pad2[436 - 420]; };
struct W1610Lb { s32 v; u8 pad2[436 - 4]; };
struct W1610Bs { u8 pad[3784]; W1610Lb lb[9]; u8 pad2[13840 - 3784 - 9 * 436]; W1610Cl cl[36]; };
struct W1610Rc { s16 n; s16 id; u16 ids[8]; };
struct W1610Pr { s16 on; s16 off; };
extern "C" {
extern s32 camp_menu_list_sel;
extern s32 camp_menu_scroll_bar;
extern s32 D_0035ef6c;
extern s8* cm_config_work;
extern const W1610Rc cm_config_option_table[];
extern const W1610Pr cm_config_option_values1;
extern const W1610Pr cm_config_option_values2;
extern const W1610Pr cm_config_option_values_default;
W1610Bs* func_00257770(void);
s32 func_0028b038(s32);
void func_0028be78(s32, s32);
void func_00138c10(void*, s32);
s32 YS__MESSAGE__Get(u16);
s32 func_0023aa78(void*);
s32 func_0023aa98(void*);
void func_00138c78(void*, s32*, s32*);
void func_00138c68(void*, s32, s32);
void* func_0027d488(s32, s32);
void* func_002891b8(s32, s32);
void func_0028dcc0(void*, void*);
void Tz__CmConfig__UpdateActive(void);
static inline s16 getN(s32 r) { return cm_config_option_table[r].n; }
// Refreshes the camp menu Config list: for each option sets its text and current value
// and marks the selected one.
void Tz__CmConfig__UpdateList(void) {
    s32 j, k;
    W1610Bs* b;
    const W1610Pr* pr;
    s32 idx;
    W1610Cl* c;
    s32 count;
    count = 9;
    b = func_00257770();
    idx = func_0028b038(camp_menu_list_sel);
    func_0028be78(camp_menu_scroll_bar, idx);
    for (j = 0; j < count; j++) {
        for (k = 0; k < 4; k++) {
            c = &b->cl[j * 4 + k];
            func_00138c10(c, D_0035ef6c);
            c->txt = 0;
        }
    }
    for (j = 0; j < count; j++) {
        b->lb[j].v = YS__MESSAGE__Get(cm_config_option_table[idx + j].id);
    }
    for (j = 0; j < count; j++) {
        s32 r = idx + j;
        if (cm_config_option_table[r].n == 1) pr = &cm_config_option_values1;
        else if (cm_config_option_table[r].n == 2) pr = &cm_config_option_values2;
        else pr = &cm_config_option_values_default;
        for (k = 0; k < getN(r); k++) {
            c = &b->cl[j * 4 + k];
            s32 x, y;
            s32 a1; if (r == count || cm_config_work[r] == k) a1 = pr->on; else a1 = pr->off; func_00138c10(c, a1);
            s32 w = func_0023aa78(c->sub);
            s32 h = func_0023aa98(c->sub);
            func_00138c78(c, &x, &y);
            func_00138c68(c, w * k, y);
            u16 id;
            if (r != count) id = cm_config_option_table[r].ids[k]; else id = cm_config_option_table[r].ids[cm_config_work[r]];
            c->txt = YS__MESSAGE__Get(id);
            c->h = h;
            c->z = 0;
        }
    }
    for (j = 0; j < count; j++) {
        void* t = func_0027d488(j, idx);
        func_0028dcc0(func_002891b8(camp_menu_list_sel, j), t);
    }
    Tz__CmConfig__UpdateActive();
}
}
