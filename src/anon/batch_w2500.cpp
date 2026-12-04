#include "../common/types.h"
extern "C" {
u8* func_001a1728(s32, s32);
void YS__SHEET__Free(u8*);
s32 func_00291370(u8*, s32);
s32 func_0023aa78(u8*);
s32 func_0023aa98(u8*);
s32 func_0023aa18(u8*);
s32 func_0023aa38(u8*);
void func_00138c10(u8*, s32);
void func_00138c68(u8*, s32, s32);
void YS__MESSAGE__Sprintf(char*, const char*, ...);
extern char D_00374498[];
extern char D_003744a0[];

void func_00291ba8(u8* w, s32 mode, s32 a2, s32 a3, s32 a4, s32 mask);  // 00291ba8: moved to src/anon/unit_00290f78.cpp
}
namespace w1606n {
struct Ent { u16 id; u8 a; s8 b; u8 c; u8 d; u8 e; s8 f; };
struct Tbl { s16 mask; u8 p2[5]; s8 count; u8 p8[4]; Ent ent[1]; };
struct Item { u16 x; u16 next; };
struct Sub { u16 id; };
union TblP { Tbl* p; s16 h; };
struct Obj { u8 pad[580]; Sub* sub; };
}
using namespace w1606n;
extern "C" {
s32 func_00287bc0(void);
s32 func_0028b040(s32);
s32 func_002570a0(s32);
void func_0027aed8(s32, s32*, s32*);
Obj* func_00281180(s32, s32);
s32 YS__ITEM_TABLE__Get(s32);
Item* YS__ITEM_TABLE__get_param(s32);
s32 func_00281388(s32);
s32 func_002814b0(s32);
extern s32 D_0035f010;
extern s32 D_0035f01c;
extern TblP D_0035f230;

static inline void addEnt(s32 n, s32 id) {
    D_0035f230.p->ent[n].id = id;
    D_0035f230.p->ent[n].a = 1;
    D_0035f230.p->ent[n].b = -1;
    D_0035f230.p->ent[n].c = 3;
    D_0035f230.p->ent[n].d = 0;
    D_0035f230.p->ent[n].f = -1;
}

void Tz__CmAbility__GetWeaponAbilityInfo(void);  // 0x00279620: definition moved into src/anon/unit_002793b0.cpp
}
