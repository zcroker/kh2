#include "../common/types.h"
extern "C" {
struct Slot272 { u8 p0[3]; s8 b3; u8 p4[7]; s8 bb; };
struct Pair272 { u16 a; u16 b; u16 c; u16 d; };
struct Rec272 { u16 a; u16 id; };
extern s32 D_0035f01c;
extern s32 D_0035f014;
extern u8* D_0035f12c;
extern s32 D_003739c4;
extern s32 D_003739c8;
extern u16 D_00373a80[];
extern u16 D_00373a90[];
extern Pair272 D_00373af8[];
s32 func_00287bc0(void);
u8* func_00257770(void);
s32 func_0028b040(s32);
s32 func_002570a0(s32);
s32 Tz__CmCustom__CurPos2CustomType(s32);
Rec272* Tz__CmCustom__GetFriendInfo(s32, s32);
u8* func_00273140(s32);
u8* func_00281f20(s32);
u8* YS__ITEM_TABLE__Get(u32);
u32 func_00192048(s32);
s32 func_00192c90(u32, u8*);
void Tz__CMenuHelp__Create_2(u8*, s32);
struct S2b2 { u8 pad[0x34]; s32 idx:8; u32 flag:1; u32 rest:23; };
struct I2b2 { u32 lo:26; u32 b26:1; u32 b27:1; u32 hi:4; };
struct L2b2 { s8 cols; s8 rows; s16 step; };
struct F2b2 { u32 b0:3; u32 b3:1; u32 b4:9; u32 b13:1; u32 hi:18; };
struct Sub2b2 { u8 pad[0xb8]; F2b2 f; };
struct O2b2 { u8 pad[0x18]; Sub2b2 sub; u8 pad2[0x195 - 0x18 - 0xbc]; u8 b195; u8 pad3[2]; };
extern S2b2* D_0035f638;
extern O2b2* D_0035f634;
extern s32 D_0035f3d4;
extern s32 D_0035f210;
extern const L2b2 D_00374cd0[];
void Tz__JmPuzzle__RequestGraLoad(s32);
s32 func_00292630(void);
u8* func_002766d0(void);
I2b2* Tz__JmPuzzle__GetImageInfo(s32);
void Tz__JmPuzzle__FileAlloc(void);
s32 func_0023f1b0(s32);
s32 func_0023c4b8(s32, s32);
s32 func_0023f988(void*, s32);
void YI__IMAGE__Init(void*, s32);
void dk__Sprite__create(void*, s32, s32, void*, s32, s32);
void func_00139620(void*);
void func_0028dcc0(void*, void*);
void func_00138c68(void*, s32, s32);
void Tz__JmPuzzle__CalcUV(u32, s32, s32, void*);
void YI__SPRITE__SetDirextUV(void*, void*, void*);
void Tz__JmPuzzle__UpdatePiece(s32);
void Tz__JmPuzzle__CreateCursor(void);
void Tz__JmPuzzle__ShowCursor(s32);
void Tz__JmPuzzle__UpdateCursor(s32);

}

extern "C" {
// Looks up the message id for the current menu mode and draws that message.
// Partial inline asm (asm_review.tsv): register pins for id/mode/has/k/t/i/o and one pinned subu.
void Tz__CmCustom__UpdateHelpMess(void);  // 0x00272c90: definition moved into src/anon/unit_00271e08.cpp

// Builds a grid of menu entries (rows x cols from the D_00374cd0 layout table) and lays them out.
void Tz__JmPuzzle__UpdateGra(void);  // 0x002b24c8: definition moved into src/anon/unit_002b1db8.cpp
}
