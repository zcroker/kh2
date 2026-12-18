/*
 * System overview: part of the camp menu "Customize" page (Tz::CmCustom).
 * What it does in the game: Tz::CmCustom::SetupTop builds the top list of the page: up to four
 *   entries (shortcut sets, magic and others), one per active slot, with their "new" marks, and a
 *   linked label for the first slot.
 * Connections: the other Tz camp menu pages and the 2D sprite library.
 */
// Linked unit 0x0026ee78-0x0026f0a0.
// Tz__CmCustom__SetupTop: creates up to four menu entry objects (one per active slot) and, for slot 0, a linked label.
#include "../common/types.h"
extern "C" {
u8* func_00257770(void);
void Tz__SelHist__Create(s32, s32, s32);
s32 func_00281180(s32, s32);
s32 func_00281140(s32, s32);
s32 func_00257100(s32);
s32 func_00257070(s32);
void func_00288d80(s32, s32, s32, s32, s32, s32, s32, s32);
u8* func_002891b8(s32, s32);
void func_00288e08(s32, s32, s32, s32);
void func_00139620(u8*);
void func_001395f8(u8*);
s32 Tz__CmNewFlg__isMagicNew(s32);
s32 Tz__CmNewFlg__isMagicHist(s32);
void func_0028d8c0(u8*, s32, s32, s32, s32, s32, s32, s32);
void func_0028dcc0(u8*, u8*);
s32 func_0023aa18(u8*);
s32 func_0023aa38(u8*);
void func_00138c68(u8*, s32, s32);
void func_002891f0(s32, s32, s32, s32, s32);
void func_00287cc0(s32);
void func_00271900(void);
void func_00271b78(void);
extern s32 cm_top_party_info;
extern s32 camp_menu_list_sel;
extern s32 camp_menu_lay;
extern s32 camp_menu_lay_unit_seq;
extern s32 camp_menu_lay_unit_image;
extern s32 tz_menu_priority;
extern s32 D_003739ec;
extern s32 D_003739f0;
struct PartyItemV { u8 p0[0x198]; s32 f_198; };
void Tz__CmCustom__SetupTop(void) asm("Tz__CmCustom__SetupTop");
}
// Sets up the camp menu Customize page top: creates up to four entries (shortcut sets,
// magic and others) with their new marks.
void Tz__CmCustom__SetupTop(void)
{
    s32 i = 0;
    s32 n = 0;
    u8* base = func_00257770();
    Tz__SelHist__Create(0, -1, 0);
    u8* w = base;
    s32 save = tz_menu_priority;
    tz_menu_priority = 30017;
    for (; i < 4; i++) {
        if (func_00281180(cm_top_party_info, i)) {
            s32 a = func_00257100(0);
            s32 b = func_00257100(1);
            func_00288d80(camp_menu_list_sel, n, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, -1, a, b);
            u8* o = func_002891b8(camp_menu_list_sel, n);
            func_00288e08(camp_menu_list_sel, n, 0, -1);
            n++;
            func_00139620(o);
            ((PartyItemV*)o)->f_198 = func_00281140(cm_top_party_info, i);
            func_001395f8(o);
            if (i == 0) {
                s32 id = tz_menu_priority + 1;
                if (Tz__CmNewFlg__isMagicNew(-1)) {
                    s32 r = Tz__CmNewFlg__isMagicHist(-1);
                    u8* p;
                    s32 off;
                    off = 0x87d0;
                    off += (s32)w;
                    p = (u8*)off;
                    s32 c = r ? D_003739f0 : D_003739ec;
                    func_0028d8c0(p, id, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, c, -1, 0);
                    func_0028dcc0(p, o);
                    s32 x = func_0023aa18(o + 0x18);
                    func_00138c68(p, x, func_0023aa38(o + 0x18));
                }
            }
            w += 0x198;
        }
    }
    func_002891f0(camp_menu_list_sel, func_00257070(25), 1, 0, 2);
    func_00287cc0(0);
    tz_menu_priority = save;
    func_00271900();
    func_00271b78();
}
