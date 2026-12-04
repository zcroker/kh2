#include "../common/types.h"
extern "C" {
struct Res { u32 f0; u32 f4; u32 data; };
extern void* D_0034ec68;
extern u32 D_0034ec70[19];
extern s8 D_0036c600[8], D_0036c608[8], D_0036c610[8], D_0036c618[8], D_0036c620[8], D_0036c628[8];
void* YS__DATABUFF__ReadBar(void*);
Res* bar_find_nth(void*, s32, s32);  // entry_array_find_nth
Res* bar_find_named(void*, s32, s32, s32);  // find_entry16_by_half_word
void func_00196608(u32);
void progress_table_set_wldf(u32);
void progress_table_set_epsd(u32);
void progress_table_set_wlds(u32);
void func_001c8e80(u32);
void progress_table_set_link(u32);
void func_002c22a8(u32);

static inline u32 TAG(const s8* s) { return s[0] | (s[1] << 8) | (s[2] << 16) | (s[3] << 24); }

// 00180f28: moved to src/yasui/libys/progress.cpp


extern u32 D_0035f200;
s32 func_00289380(u32);
s32 func_00287cd0(void);
s32 func_00287bc0(void);
s32 func_00276368(void);
s32 func_0028acc8(u32);
s32 func_00276888(void);
void func_00287f90(s32);
void Tz__JmSynthe__LeaveAll(void);
s32 func_00292630(void);
void func_00287c30(void);
void func_0028af18(u32, s32);
void func_00276690(s32);
s32 func_00276358(void);
void Tz__Jiminy__SetParentSeqNum(s32, s32);
void Tz__Jiminy__LoadData(s32);  // state_dispatch_0_1_2
void func_002925c0(void);
void Tz__JmCollection__Setup(void);
s32 func_00289310(u32);
s32 state_is_150(void);  // state_is_150
void Tz__Jiminy__SetLoopMainFrame(void);
void func_00287c90(s32);
s32 Tz__MenuBase__PadSE(s32, s32, s32, s32, s32);
s32 func_00242848(s32);
void func_00287da0(void);
s32 func_00288040(void);
void global_zero_4dwords(void);  // global_zero_4dwords
void Tz__SelHist__FadeOut(s32);  // record884_refresh_by_index
void Tz__JmSynthe__FadeOutAll(void);
void Tz__Jiminy__FadeOutHelp(void);
void func_00287c00(s32);
void func_00287cc0(s32);
s32 func_002891e8(u32);
s32 func_0028b038(u32);
void func_002765e8(s32, s32, s32);

// Menu tick: handles the confirm/cancel states of this page.
void Tz__JmSynthe__Control(void);  // 0x002a6be0: definition moved into src/anon/unit_002a5a90.cpp


extern u32 D_0035f01c;
extern u32 D_0035f024;
extern u8 D_0035f0f0;
s32 func_002938e0(void);
s32 func_002938f0(void);
void Tz__CmParty__SetupPartyObj(void);
s32 func_00287dc0(void);
s32 Tz__CmParty__isExistList(void);
s32 func_00139d78(s32);
s32 Tz__SelHist__isExist(s32);
void func_0026cc30(void);
void func_0028b1e8(u32, s32);
void func_0028f7e8(s32);
void func_00257708(s32);
void Tz__CmTop__SetupTop(void);
void func_0026d828(void);
s32 func_0026d560(void);
void func_0026d5c0(void);
void func_0028fa98(s32);
s32 func_0028afa8(u32);
void func_0026d960(void);
void func_00287bd0(s32, s32);
void func_0026c760(void);
void Tz__MenuObj__DestroyObj(s32);
void func_00288e88(u32);
void Tz__CMenuHelp__FadeOut(void);  // sync_global_index_if_changed
void func_0026cb90(void);

void Tz__CmParty__Ctrl(void);  // 0x0026c470: definition moved into src/anon/unit_0026c450.cpp


s32 func_002a6718(void);
void func_002a67a8(void);
void func_002a4df8(void);
void func_002766b0(s32);
void Tz__JmBattle__SetupInfo(void);
void Tz__JmBattle__SelCheck(void);
void Tz__JmBattle__FadeOutAll(void);

void Tz__JmBattle__CtrlTop(void);  // 0x002a52b0: definition moved into src/anon/unit_002a52b0.cpp


struct SelState { u32 f0; s8 cur; };
extern SelState* D_0035f5ac;
s32 func_00287c10(void);
void Tz__JmDic__LeaveAll(s32);
void Tz__JmDic__SetupCharaSel(void);
void Tz__JmDic__SelCheck(void);
void func_0029aa30(void);
s8 Tz__JmDic__GetCur2World(s32);
s32 Tz__JmWorldSel__GetId2WorldName(s32, s32);
void func_0028fb28(s32, s32);

void Tz__JmDic__CtrlWorldSel(void);  // 0x0029b378: definition moved into src/anon/unit_0029b378.cpp


extern u32 D_0035f64c;
s32 func_00240ba0(void);
s32 func_002b55e0(void);
void func_002b5658(void);
void func_002b5af0(void);
void func_0025dba8(void);
s32 func_002b5490(void);
void func_002b54f8(void);
void func_0025f588(void);
s32 YI__MCARD__Sync(s32);
s32 func_002348a8(s32, s32);
void func_00234570(s32, s32);
void Tz__CmSLBase__SetupWarningWin(s32);
void Tz__CmSLBase__SetupWarningConfirm(s32);
void Tz__CmSLBase__SetWarningMess(s32, s32);
void func_0025f610(void);
void func_002b5558(void);
void func_00240bc0(s32);
s32 Tz__MCard__isFileUse(s32);
void func_00241450(s32);
void func_00287d20(s32);

void Tz__CmLoad__CtrlList(void);  // 0x0025e8a0: definition moved into src/anon/unit_0025da20.cpp
}
