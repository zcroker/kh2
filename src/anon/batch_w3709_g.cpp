// 00265c78: -g build. YS__MESSAGE__Sprintf returns s32 (printf-like); that is what fixes the case 1-5 load order (rank_for_schedule dep count).
#include "../common/types.h"
extern "C" {
u8* func_001058e8();
s32 func_00287bc0();
s32 func_0028b040(u32);
u32 func_002670a0(s32);
u32 func_00257070(s32);
u8* func_00281180(u32, s32);
s32 YS__MESSAGE__Sprintf(u8*, const char*, ...);
s32 YS__PARTRAM__get_next_exp(u32, u32);
u8 func_00267150(s32);
u8* YS__SAVERAM_BATTLE__get_formram(u8*, u32);
u8 func_001d5c70(u32, u8*);
u8* func_001d5c10(u32, u8*);
u8 YS__FORM_LEVEL__GetSummonExp();
u8* YS__FORM_LEVEL__GetSummonTable();
extern u32 D_0035f01c;
extern u32 D_0035f010;
extern u8* D_0035f0e4;
extern const char D_00373370[];
extern const char D_00373378[];
extern const char D_00373380[];

void Tz__CmStat__UpdateTopListNum(void);  // 0x00265c78: definition moved into src/anon/unit_00265580.cpp
}
