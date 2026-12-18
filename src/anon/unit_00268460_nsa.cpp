// func_00268460 (row -G0, _nsa = -fno-strict-aliasing). The s16/u16 tables at 0x3736f8-0x373800 are const (.rodata).
// "nine" holds the 9 of both cnt < 9 and mode == 9 (permuter find, team w4038); with it the cmove n = cnt lands after func_00257130 like retail.
#include "../common/types.h"
extern "C" {
// Layout/sprite object view (built by func_0028d980): fields touched in this unit.
struct Lay268460 { u8 pad0[0x198]; s32 field_198; u8 pad19c[0x14]; s32 field_1b0; void* field_1b4; };
struct Res268460 { u8 pad0[0x28]; s32 image_freeze; };
extern s32 D_0035f010;
extern s32 D_0035f0ec;
extern s32 tz_menu_priority;
extern s32 camp_menu_lay_unit_image;
extern s32 camp_menu_lay_unit_seq;
extern s32 D_0035f03c;
extern s32 D_0035ef6c;
extern s32 D_0035f01c;
extern s32 D_0035f04c;
extern const s16 D_003736f8[];
extern const s16 cm_equip_type_table[][3];
extern const s16 D_003737b8[];
extern const s16 D_003737c8[][3];
extern const s16 D_00373800[];
extern const u16 D_003737e8[2][5];
void func_0026a9f8(void);
u8* func_00257770(void);
s32 func_00287bc0(void);
s32 func_002570a0(s32);
s32 func_00269508(s32);
s32 func_00257070(s32);
s32 func_00281198(s32, s32);
void func_00282240(s32, s32, s32);
void func_00282620(s32);
void func_00282d70(s32);
void func_00282cb8(s32, s32);
s32 func_00281f18(s32);
void func_0028f4d8(s32, s32, s32);
void func_0028d8c0(void*, s32, s32, s32, s32, s32, s32, s32);
void func_0028d980(void*, s32, s32, s32, s32, s32, s32, s32, s32);
void func_00139620(void*);
void func_001395f8(void*);
void func_0028dcc0(void*, void*);
s32 func_00257130(void);
s32 func_00281f30(s32);
u8* func_00281f20(s32);
s32 func_00257158(u16, u8, s32);
s32 func_00257140(s32);
void func_00268b30(s32);
void func_00288d80(s32, s32, s32, s32, s32, s32, u16*, u16*);
u8* func_002891b8(s32, s32);
s32 func_0023aa78(void*);
s32 func_0023aa18(void*);
s32 func_0023aa38(void*);
void func_00288e08(s32, s32, s32, s32);
void func_00138c68(void*, s32, s32);
void func_00138c10(void*, s32);
u8* func_0023f1b0(s32);
s32 func_0023c4b8(u8*, s32);
s32 func_00236ca8(s32, s32);
s32 func_002570f0(void);
void func_0028bae0(s32, s32, s32, s32, s32, s32, s32, u8*, s32);
void func_002817d8(s32, s32, s32, s32, s32, s32, s32);
void func_00281e70(void*);
void func_002677d8(void);
void func_0028af90(s32, s32);
void func_00268c68(void);
void func_0028b218(s32, s32);
void func_0028b248(s32, s32);
s32 func_00283ab8(s32);
s32 func_0028af88(s32);
void func_0028af18(s32, s32);
void func_00256cc0(s32, s32, s32);
void func_00287cc0(s32);
void func_0026a5a0(void);
void func_0026a900(void);

// Camp menu page setup (probably the equip/item list page): builds the list
// objects, text and layouts.
void func_00268460(void) {
    s32 id;
    s32 idx;
    s32 nine;
    s32 cnt;
    s32 slot;
    s32 mode;
    u8* base;
    s32 i = 0;
    s32 six;
    s32 n;
    s32 r;
    s32 h;
    base = func_00257770();
    mode = func_00287bc0();
    slot = func_002570a0(2);
    idx = func_00269508(slot);
    u16 cols[2][4];
    for (; i < 2; i++) {
        for (s32 k = 0; k < 4; k++) cols[i][k] = D_003737e8[i][idx];
    }
    r = func_00281198(D_0035f010, func_00257070(1)) + 1;
    func_00282240(D_0035f0ec, r, D_003736f8[idx]);
    if (mode == 9) {
        func_00282620(D_0035f0ec);
        func_00282d70(D_0035f0ec);
    }
    func_00282cb8(D_0035f0ec, idx);
    cnt = func_00281f18(D_0035f0ec);
    if ((u32)(mode - 5) < 2) {
        if (cnt == 0) cnt = 1;
    } else {
        cnt++;
    }
    func_0028f4d8(2, -1, 0);
    six = 6;
    n = 8;
    id = tz_menu_priority;
    func_0028d8c0(base, id, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, D_0035f03c, cm_equip_type_table[idx][0], cm_equip_type_table[idx][2], 0);
    u8* title = base + 0x660;
    id++;
    func_0028d980(title, id, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, D_0035f03c, D_003737b8[idx], -1, -1, 0);
    u8* info = base + 0x5ef0;
    nine = 9;
    func_00139620(title);
    s32 lt9 = cnt < nine;
    func_0028dcc0(title, base);
    if (lt9) n = cnt;
    s32 tab = func_00281f30(func_00257130());
    r = func_00257130();
    u8* ep = func_00281f20(r);
    six = slot * six;
    six += (s32)ep;
#define ent ((u8*)six)
    func_0028d980(info, id + 1, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, D_0035f03c, func_00257140(func_00257158(*(u16*)ent, ent[2], ent[3] != 0)), -1, -1, 0);
    ((Lay268460*)info)->field_198 = tab + slot * 80 + 16;
    func_0028dcc0(info, title);
    func_00139620(info);
    func_001395f8(info);
    func_00268b30(id);
    for (i = 0; i < n; i++) {
        func_00288d80(D_0035f01c, i, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, D_0035f03c, -1, cols[0], cols[1]);
        u8* row = base + 0x87d0 + i * 408;
        u8* o = func_002891b8(D_0035f01c, i);
        u8* q = o + 24;
        h = func_0023aa78(q);
        s32 r2 = func_0023aa18(q);
        s32 r0 = func_0023aa38(q);
        func_00288e08(D_0035f01c, i, 0, h);
        func_00139620(o);
        ((Lay268460*)o)->field_1b4 = (void*)func_0026a9f8;
        func_0028dcc0(func_002891b8(D_0035f01c, i), base);
        func_0028d8c0(row, id + 2, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, D_0035f03c, D_0035ef6c, -1, 0);
        func_0028dcc0(row, o);
        func_00138c68(row, r2, r0);
    }
    if ((u32)(mode - 5) < 2) {
        s16 ofs = D_00373800[idx];
        for (i = 0; i < n; i++) {
            u8* p = base + i * 436;
            u8* w = p + 0xd30;
            func_0028d980(w, id, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, D_0035f03c, ofs, -1, -1, 0);
            h = func_0023aa78(p + 0xd48);
            func_00138c10(w, D_0035ef6c);
            func_00138c68(w, 0, h * i);
            func_00139620(w);
            func_0028dcc0(w, base);
            func_001395f8(w);
            ((Lay268460*)w)->field_1b0 = 2;
        }
    }
    n = 8;
    s32 a = func_0023c4b8(func_0023f1b0(D_0035f03c), camp_menu_lay_unit_image);
    if (lt9) n = cnt;
    Res268460* t = (Res268460*)func_0023f1b0(D_0035f03c);
    s32 y = camp_menu_lay_unit_seq;
    s32 b = func_00236ca8(t->image_freeze, y);
    func_0028bae0(D_0035f04c, id, a, b, func_002570f0(), cnt, n, base, 0);
    id = tz_menu_priority;
    u8* help = base + 0xb350;
    func_0028d980(help, id, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, D_0035f03c, D_003737c8[idx][0], D_003737c8[idx][2], -1, 0);
    func_002817d8(30015, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, D_0035f03c, 0, 0, 0);
    func_00281e70(help);
    func_002677d8();
    if (!lt9) func_0028af90(D_0035f01c, cnt);
    func_00268c68();
    func_0028b218(D_0035f01c, 1);
    func_0028b248(D_0035f01c, 8);
    if ((mode == nine && func_00283ab8(0)) || (mode == 6 && func_00283ab8(3))) {
        func_0028af18(D_0035f01c, func_0028af88(D_0035f01c) | 0x400);
        func_00256cc0(0xcbdd, -1, -1);
    }
    func_00287cc0(0);
    func_0026a5a0();
    func_0026a900();
}
}
