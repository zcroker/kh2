#include "../common/types.h"

extern u8* D_0035f230;
extern s32 D_0035f01c;
extern s32 D_0035f010;
s32 func_00287bc0(void);
s32 func_0028b040(s32);
s32 func_002570a0(s32);
void func_0027aed8(s32, s32*, s32*);
u8* func_00281180(s32, s32);
u8* YS__ITEM_TABLE__Get(u16);
s32 kn__FriendSaveRam__item2index(u16);

typedef struct E8 { u32 a, b; } E8;
typedef struct H { u8 p[8]; s32 n; u32 pad; E8 e[1]; } H;
H* func_00294000(s32);
s32 func_002944d0(E8*);
s32 func_00276c18(void);

void Tz__CmAbility__GetFriendAbilityAI(void);  // 0x00279860: definition moved into src/anon/unit_002793b0.cpp

s32 Tz__JmBattle__isEnableBattleReport(void);  // 0x002a6500: definition moved into src/anon/unit_002a5a90.cpp
