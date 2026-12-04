#include "../common/types.h"
struct Alloc878 { virtual void* Alloc(int, int); virtual void Free(void*); };
struct Heap878 { u8 pad[20]; Alloc878* a; };
extern "C" Heap878* D_00347f80;
extern "C" u8 D_00347e60[];
extern "C" void func_00239700(void*);
struct MCObj878 {
    void* vt; u8 p4[8]; u32 f0c; u8 p10[8]; u8 m[384];
    MCObj878() { f0c = 0; vt = D_00347e60; func_00239700(m); }
    ~MCObj878() {}
    static void* operator new[](unsigned int n) { return D_00347f80->a->Alloc(n, 0); }
};
union F878 { s32 i; void* p; MCObj878* o; s32* q; u8 c; };
struct MCSave878 { F878 a0, a4, a8, ac, a10, a14, a18; };
extern "C" {
extern s32 D_0035f3f8;
extern MCObj878* D_0035f3fc;
extern s32* D_0035f400;
extern s32 D_0035f404;
extern s32* D_0035f408;
union G40c { s32* p; s32 i; };
extern G40c D_0035f40c;
extern s32 D_0035f410;
union G414 { MCSave878* p; s32 i; };
extern G414 D_0035f414;
void* func_001063c0(s32, s32);
s32* func_001063f0(s32, s32);
void Tz__MenuCursor__Init(s32 heap, s32 n);  // 0028c878: moved to src/anon/unit_0028c878.cpp
}

extern "C" {
struct E818 { s16 id; s8 a; s8 b; s32 pad; };
struct T818 { u8 pad0[4]; s8 x4; u8 pad5[3]; E818 e[1]; };
struct O818 { u8 pad[18]; u8 n; u8 pad2[33]; u16 a[8]; u16 b[8]; u8 pad3[161]; u8 c[1]; };
struct H818 { u8 pad[580]; O818* o; };
s32 func_00287bc0(void);
s32 func_0028b040(u32);
s32 func_002570a0(s32);
H818* func_00281180(u32, s32);
s32 kn__FriendSaveRam__item2index(s32);
void Tz__CmEquip__SortItem(s32);
void func_00270c70(s32);
void func_002713c8(void);
void func_00273a28(void);
extern u32 D_0035f01c;
extern u32 D_0035f010;
extern T818* D_0035f12c;
static inline s32 tf(s32 x) { return x != 0; }
void Tz__CmCustom__ChangeAutoReplenishment(void);  // 0x00273818: definition moved into src/anon/unit_00271e08.cpp
}
