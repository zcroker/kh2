#include "../common/types.h"
extern "C" {
s32 func_00287cd0(s32);
s32 func_002891d0(s32);
void func_002891e8(s32);
s32 func_00289310(s32);
s32 func_00289358(s32);
void Tz__MenuCursor__SetParent(s32, s32);
s32 Tz__MenuCursor__isExist(s32);
void Tz__LightCur__setParent(s32, s32);
s32 func_0028d6e8(s32);
void func_00295668(s32, u32, s32);
void func_00296ea8(s32, u32, s32);
void func_00297878(s32, u32, s32);
void Tz__JmAlbum__DrawUpdate(s32, u32, s32);
void func_0029a718(s32, u32, s32);
void func_0029cd70(s32, u32, s32);
void Tz__JmAnsem__DrawUpdate(s32, u32, s32);
void Tz__JmBattle__DrawUpdate(s32, u32, s32);
void Tz__JmMiniGame__DrawUpdate(s32, u32, s32);
void Tz__JmQuest__DrawUpdate(s32, u32, s32);
extern s32 D_0035f218;

void OvlShop__ItemShop__DrawSelector(s32 a0, u32 a1, s32 a2);  // 0x002756f8: definition moved into src/anon/unit_002748a0.cpp

void func_00138c10(u8*, s32);
void func_00138c68(u8*, s32, s32);
void YS__MESSAGE__Sprintf(u8*, u32*, s32);
s32 func_0023aa18(u8*);
s32 func_0023aa38(u8*);
void func_0028dcc0(u8*, u8*);
s32 func_00291370(u8*, s32);
u8* find_or_default_offset(u8*, s32);
extern u32 D_00374498;
extern u32 D_003744a0;

void Tz__ItemStat__UpdateNewItem(u8* obj, s32 mode, s32 id1, s32 id2, s32 mask);  // 00291918: moved to src/anon/unit_00290f78.cpp

struct Info { u8 pad[0x18]; s32 mask; u8 pad2[2]; s8 b1e; s8 b1f; };
s32 func_00266c70(void);
union InfoP { Info* p; s32 i; };
extern InfoP D_0035f0e4;

void func_00266df8(u32 arg0);  // 0x00266df8: definition moved into src/anon/unit_00265580.cpp
}
