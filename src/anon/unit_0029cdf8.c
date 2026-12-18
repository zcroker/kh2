/*
 * System overview: Rebuilds a list of up to 10 names: for each set bit i >= n of the list mask,
 *   looks up id (i-1, or 16 for bit 0), writes its name into names[k], links it to entry k and sets
 *   sprite k from D_00374ad4/ad0.
 * Classes: Tz::JmDic (1).
 * Functions: Tz::JmDic::UpdateWorldSel.
 * Uses: Tz::JmNewInfo, Tz::JmWorldSel, Tz::MenuUtil, Tz::ScrollBar, YS::MESSAGE, jiminy_list_sel,
 *   jiminy_scroll_bar, jm_dic_work, memset.
 */
// 0029cdf8: rebuilds a list of up to 10 names: for each set bit i >= n of the list mask, looks up id (i-1, or 16 for bit 0),
// writes its name into names[k], links it to entry k and sets sprite k from D_00374ad4/ad0. Built with -fmove-all-movables (_mam).
#include "../common/types.h"
typedef struct Spr9cd { u8 pad[408]; } Spr9cd;
typedef struct Big9cd { u8 pad[0xa998]; Spr9cd spr[10]; } Big9cd;
typedef struct Lst9cd { s32 mask; u8 pad[260]; char names[10][64]; } Lst9cd;
typedef struct Ent9cd { u8 pad[408]; char* name; } Ent9cd;
Big9cd* func_002766d0(void);
s32 func_0028b038(u32);
void Tz__ScrollBar__SetPos(u32, s32);
void func_00138c10(Spr9cd*, u32);
void memset(void*, s32, s32);
s32 func_0028afa8(u32);
s32 Tz__JmWorldSel__GetId2WorldName(s32, s32);
s32 func_002954e0(s32);
s32 YS__MESSAGE__Get(s32);
void func_00192c90(s32, char*);
void Tz__MenuUtil__MakeQuestionStr(s32, char*, s32);
Ent9cd* func_002891b8(u32, s32);
s32 Tz__JmNewInfo__isWorldCharaNew(s32);
s32 Tz__JmNewInfo__isWorldCharaHist(s32);
extern u32 jiminy_list_sel;
extern u32 jiminy_scroll_bar;
extern Lst9cd* jm_dic_work;
extern u32 D_00374ad0;
extern u32 D_00374ad4;
// Refreshes the world select list on the Journal character pages: fills the world names,
// sprites and the scroll bar position.
void Tz__JmDic__UpdateWorldSel(void) {
    Big9cd* b = func_002766d0();
    s32 n = func_0028b038(jiminy_list_sel);
    s32 i, k, cnt, v;
    Tz__ScrollBar__SetPos(jiminy_scroll_bar, n);
    for (i = 0; i < 10; i++) func_00138c10(&b->spr[i], 2);
    memset(jm_dic_work->names, 0, 640);
    k = 0;
    cnt = func_0028afa8(jiminy_list_sel);
    if (cnt >= 11) cnt = 10;
    i = 0;
    v = k < cnt;
    if (v) {
      Spr9cd* sp = b->spr;
      for (; i < 19 && k < cnt; i++) {
        if (i < n) continue;
        if ((u8)((u32)(jm_dic_work->mask >> i) & 1)) {
            s32 id = i ? i - 1 : 16;
            s32 h = Tz__JmWorldSel__GetId2WorldName(id, 1);
            v = func_002954e0(id);
            if (v) func_00192c90(YS__MESSAGE__Get(h), jm_dic_work->names[k]);
            else Tz__MenuUtil__MakeQuestionStr(h, jm_dic_work->names[k], 64);
            func_002891b8(jiminy_list_sel, k)->name = jm_dic_work->names[k];
            if (v && Tz__JmNewInfo__isWorldCharaNew(id)) {
                s32 r = Tz__JmNewInfo__isWorldCharaHist(id);
                func_00138c10(sp, r ? D_00374ad4 : D_00374ad0);
            }
            k++;
            sp++;
        }
      }
    }
}
