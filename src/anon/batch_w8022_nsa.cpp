#include "../common/types.h"
struct W8022_Al { virtual void* alloc(u32, void*); };
inline void* operator new[](unsigned int sz, W8022_Al* a) { return a->alloc(sz, 0); }
extern "C" {
void func_00239700(void*);
extern u8 D_00347e60;
}
struct W8022_T {
    u32 vt; u8 p4[8]; u32 f12; u8 p16[8]; u8 sub[384];
    W8022_T() { f12 = 0; vt = (u32)&D_00347e60; func_00239700(sub); }
    ~W8022_T();
};
extern "C" {
void func_00287b18(s32, s32);
void* Tz__Select__Alloc(s32);
void func_002889f0(void*, s32, s32);
void func_00288f48(void*, s32, s32, s32, s32);
void Tz__SmHelpMsg__SmHelpMsg(void*);
void Tz__MenuCursor__SetPri(s32, s32);
u8* func_00103eb0(void);
void TASK_MANAGER__create_thread(u32, s32, s32, void*, s32);
void func_0024f698(void);
typedef void* (*AllocFn)(void*, u32, void*);
extern void** D_0032ba14;
extern u8* D_00347f80;
extern void* D_0035ee34;
extern void* D_0035ee38;
extern s32 D_0035ee3c, D_0035ee40, D_0035ee44;
extern W8022_T* D_0035ee48;
extern void* D_0035ee4c;
extern u8 D_0035ee50, D_0035ee51;
void Tz__LMMU__Init(void);  // 0x0024f398: definition moved into src/anon/unit_0024e7e8.cpp
}
