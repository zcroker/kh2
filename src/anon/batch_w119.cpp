#include "../common/types.h"
extern "C" {
extern u32 D_0035f634;
extern u32 D_0035f14c;
extern u32 D_0035f148;
extern u32 D_0035f210;
extern u8* D_0035f638;
extern u8 D_00374ce8[];
u16* Tz__JmPuzzle__GetImageInfo(s32);  // list_entry_by_index_checked
u8* YS__ITEM_TABLE__Get(u32);  // table24_find_by_id
void func_00281cf0(u32);
void func_0028d8c0(u8*, s32, u32, u32, u32, s32, s32, s32);
void func_0028d980(u8*, s32, u32, u32, u32, s32, s32, s32, s32);
void func_00139620(u8*);
void func_001395f8(u8*);
void func_00139688(u8*);
u32 func_00192048(u32);
u32 func_001a37e8(u32, s32);
void func_00192c90(u32, u8*);
s32 func_0023aa18(u8*);
s32 func_0023aa38(u8*);
void func_0028dcc0(u8*, u8*);
void func_00138c68(u8*, s32, s32);
void Tz__ItemPicDraw__SetData(s32, u32, u32, u32, s32, s32, u8*);  // store_globals_quad
void store_global_and_clear_flag(u8*);  // store_global_and_clear_flag
void func_00281e20(void);
void func_00242618(s32, s32);
void func_00287cc0(s32);
// Sets up a menu screen: title/background layouts, the selected entry's name and icon.
void Tz__JmPuzzle__SetupItemGet(void);  // 0x002b12a0: definition moved into src/anon/unit_002b0950.cpp

struct Gauge {
    u8* lay;
    u8* link;
    u16 tbl[3][4];
    s32 maxv;
    s32 cur;
    s32 f40;
    s32 w0;
    s32 w1;
};
void func_0028be58(Gauge*);
void func_0028e0d8(u8*, s32, s32, s32, u16*, s32, s32);
void Tz__MultiSeq__setMultiNextNum(u8*, u16*, s32);
u8* func_0028e798(u8*, s32);
s32 func_0023aa58(u8*);
double fptodp(f32);  // float_to_double
s32 dpcmp(double, double);  // double_compare
void func_0028e748(u8*, s32, u8*);
s32 func_0023aa18(u8*);
s32 func_0023aa38(u8*);
void Tz__MultiSeq__setParent(u8*, u8*);
void Tz__MultiSeq__setOffsetPos(u8*, s32, s32);
void func_00139660(u8*);
void func_00139688(u8*);
void func_0028eb88(u8*, s32, f32, f32);
void func_0028e8b8(u8*, s32, s32, s32);
// Gauge layout setup: copies the frame table, links the bar and scales it by cur/total (clamped to 1).
void Tz__ScrollBar__Create(Gauge* g, s32 a, s32 b, s32 c, u16 (*src)[4], s32 total, s32 cur, u8* link);  // 0x0028bae0: definition moved into src/anon/unit_00288b00.cpp
}
