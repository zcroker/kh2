#include "../common/types.h"
extern "C" {
extern void* D_0035f200;
s32 func_00242848(s32);
void Tz__Jiminy__LoadData(s32);
void Tz__Jiminy__SetLoopMainFrame();
void Tz__Jiminy__SetParentSeqNum(s32, s32);
s32 func_00276358();
s32 func_00276368();
s32 state_is_150();
void func_002765e8(s32, s32, s32);
void func_002766b0(s32);
s32 func_00276888();
void Tz__Jiminy__FadeOutHelp();
s32 func_00287bc0();
void func_00287c00(s32);
void func_00287c30();
void func_00287c90(s32);
void func_00287cc0(s32);
s32 func_00287cd0();
void func_00287da0();
s32 Tz__MenuBase__PadSE(s32, s32, s32, void*, s32);
void func_00287f90(s32);
void global_zero_4dwords();
s32 func_00288040();
s32 func_002891e8(void*);
s32 func_00289310(void*);
s32 func_00289380(void*);
s32 func_0028acc8(void*);
void func_0028af18(void*, s32);
s32 func_0028b038(void*);
void Tz__SelHist__FadeOut(s32);
void func_002925c0();
s32 func_00292630();
void Tz__JmCollection__Setup();
void Tz__JmAnsem__FadeOutAll();
void Tz__JmAnsem__LeaveAll();
void Tz__JmAnsem__SetupInfo();
extern char D_002a0518[];

void Tz__JmAnsem__CtrlTop(void);  // 0x0029f220: definition moved into src/anon/unit_0029f220.cpp

struct O26c;
struct V26c { void* f[6]; void (*draw)(O26c*, s32, s32, s32, s32, s32, s32); };
struct O26c { V26c* vt; };
struct B26c { u8 pad[0x198]; u8 a[4][0x198]; };
extern u8* D_0035f0f4;
extern s32 D_0035f010;
extern u8 D_0035f0f0;
extern s32 D_0035ef68;
extern s32 D_0035ef64;
extern s32 D_0035f03c;
O26c* func_00287dc0(void);
s32 func_00139d78(O26c*);
void func_0023d808(O26c*, s32);
void Tz__MenuObj__SetSyncPos(O26c*, s32);
s32 get_entry20_field16(s32, s32);
void func_00138c78(void*, s32*, s32*);
void Tz__MenuObj__SetProjectionPos(O26c*, s32, s32, s32);
void Tz__MenuObj__SetAdjustPos(O26c*, s32, s32, s32);
void func_0023e9c8(O26c*, s32, void*);
s32 func_0026d8c0(s32);
s32 func_00281538(s32, s32);
s32 Tz__MenuObj__isActive(O26c*, s32);
s32 func_002811e0(s32, s32);
s32 func_00281238(s32, s32);
void func_0023e858(f32, O26c*, s32);
void func_0023e8b8(f32, O26c*, s32);
void func_0023e8d8(f32, O26c*, s32);
s32 func_002811b0(s32, s32);
void Tz__MenuObj__SetHidePartAll(O26c*, s32, s32, s32);
void store_byte_2912(O26c*, s32, s32);
void Tz__MenuObj__SetColor(O26c*, s32, s32, s32, s32, s32);
void func_0028d8c0(void*, s32, s32, s32, s32, s32, s32, s32);
void Tz__MenuObj__SetDelaySprite(O26c*, s32, void*);

void Tz__CmParty__SetupPartyObj(void);  // 0x0026c140: definition moved into src/anon/unit_0026c140.cpp

extern void* D_0035f01c;
extern void* D_0035f018;
s32 func_00287c10();
s32 func_002631d8();
s32 func_00262e30();
s32 func_00281c30();
s32 Tz__ItemStat__isExist(void*);
void func_00281c50();
void func_00291288(void*);
void func_00262cb8();
void func_002631f8();
void Tz__CmItem__SetupStock();
void Tz__CmItem__SetupItemUseParty();
void func_00257718(s32);
s32 func_00262f18();
void func_00262f58();
s32 func_002637e8(s32);
void func_00287bd0(s32, s32);
void func_00261820();
void func_00281b30();
void func_0025f7d8();
void func_002631b0();
void Tz__CMenuHelp__FadeOut();
void func_00262c40();
void Tz__ItemPicDraw__ChkLoadEntry();
void func_00281e20();
extern char D_002638e0[];

void Tz__CmItem__CtrlItemUse(void);  // 0x00260ce0: definition moved into src/anon/unit_0025f6b8.cpp

}
