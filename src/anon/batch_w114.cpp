#include "../common/types.h"

extern "C" {
void dk__RectBase__createPacket(u8*);
}

// ---- 0014c5a0: constructor filling a 17-entry parameter table
struct ParamEnt { u16 type; u8 pad; u8 flag; void* ptr; u32 p8, pc; };
struct ParamObj { void* vt; u8 pad[28]; u8 data[224]; ParamEnt e[17]; };
extern "C" {
extern void* D_00349d78[];
extern u8 D_00349b50[]; extern u8 D_00349b70[]; extern u8 D_00349b90[]; extern u8 D_00349bb0[];
extern u8 D_00349bd0[]; extern u8 D_00349bf0[]; extern u8 D_00349c10[]; extern u8 D_00349c30[];
extern u8 D_00349d50[];
}
static inline void setEnt(ParamEnt* e, u8 f, void* q) { e->flag = f; e->ptr = q; }
extern "C" {
void func_0014c5a0(ParamObj* p);
}
void func_0014c5a0(ParamObj* p);  // 0x0014c5a0: definition moved into src/anon/unit_0014b838.cpp

// ---- 00150be8
extern "C" {
void func_001396b0(u8*);
void func_0031a260(u8*, s32);
void func_00139660(u8*);
void func_00139688(u8*);
void func_00138c40(u8*, s32, u32);
void func_00138c68(u8*, s32, s32);
s32 func_0023aa98(u8*);
}
static inline void settle(u8* m) {
    func_001396b0(m);
    if (*(u32*)(m + 396)) {
        *(u32*)(m + 400) = 0;
        func_001396b0(m);
        if (*(u32*)(m + 400)) func_0031a260(m, 0);
    }
}
extern "C" {
void dk__TIMER__init(u8* p);
}
void dk__TIMER__init(u8* p);  // 0x00150be8: definition moved into src/anon/unit_0014ecb8.cpp

// ---- 001379e0
extern "C" {
extern f32 D_00349e14;
void func_001396b0(u8*);
void func_0031a260(u8*, s32);
s32 YS__ITEMPIC__CanGetImageData(s32);
u32 YS__ITEMPIC__GetImageData(s32);
u32 func_001b1e70(void);
void dk__SpriteImage__create(u8*, s32, u32, s32);
void dk__Sprite__create(u8*, s32, u32, u8*, s32, s32);
void YI__IMAGE__SetTexBP(u8*, s32);  // obj_set4_then_call
void YI__IMAGE__SetClutBP(u8*, s32);  // obj_set32_then_call
void YI__IMAGE__InitLoadImage(u8*);  // obj_dispatch_bitfield64
void func_00139598(u8*);
void func_001395a8(u8*);
void dk__Sprite__update(u8*);
u8* func_00167f18(s32);
void func_002ba2e8(s32, s32);
void func_00138c10(u8*, u32);
}
// Per-frame update: lazily loads the model on first use, then counts down a timer.
extern "C" {
void dk__TREASURE_EVENT_INFO__update(u8* p);
}
void dk__TREASURE_EVENT_INFO__update(u8* p);  // 0x001379e0: definition moved into src/anon/unit_001374c8.cpp

// ---- 00276888
extern "C" {
extern u8* D_0035f21c;
s32 func_00139d78(u8*);
s32 func_00276a90(void);
s32 func_00276b90(void);
}
// Returns nonzero while any of the menu models/effects is still busy.
extern "C" {
s32 func_00276888(void);
}
s32 func_00276888(void);  // 0x00276888: definition moved into src/anon/unit_002748a0.cpp

// ---- 0027e770
typedef void (*VFn10)(u8*);
extern "C" {
extern u8* D_0035f244;
extern u8* D_0035f248;
s32 func_00139d78(u8*);
void func_00139510(u8*);
}
static inline void vstop(u8* o) { (*(VFn10*)((*(u8**)o) + 20))(o); }
// Stops every active effect/model of the four panel groups.
extern "C" {
void Tz__SimpleStat__Leave(void);
}
void Tz__SimpleStat__Leave(void);  // 0x0027e770: definition moved into src/anon/unit_0027e6e0.cpp

// ---- 0023d820
struct SubT { u8 pad[12]; u32 items[16]; };
struct Slot11 {
    u8 pad0[48]; u8* handle; u8 pad52[60]; u8* obj; u8 pad116[76]; u32 f192; u8 pad196[12];
    SubT sub; u8 pad284[32]; u8 active; u8 pad317[3];
};
struct Mgr11 {
    void* vt; u8 pad4[1628]; Slot11 slots[4]; u8 pad2912[4]; u8 order[4]; u32 f2920; s32 count;
    u8 pad2928[2368]; u32 a[4]; u32 b[4]; u32 c[4]; u8 pad5344[0]; u8 busy; u8 f5345; u8 f5346;
};
typedef void (*VFn11)(Mgr11*);
typedef void (*VRel11)(u8*, u32, u8*);
extern "C" {
s32 func_00139d78(u8*);
u32 func_00103580(void);
void func_001dc920(u32);
void ryj__PAX__ensure(u32*);
void func_001a9350(u8*);
void func_00106420(u8*);
void Tz__MenuObj__SetAdjustPos(Mgr11*, s32, s32, s32);  // store_2halfwords_2928
void ryj__EFFECT__DestroyTask(s32);
}
// Releases every active slot (handles, items, owned object) and resets the slot order.
extern "C" {
void Tz__MenuObj__DestroyObj(Mgr11* p);
}
void Tz__MenuObj__DestroyObj(Mgr11* p);  // 0x0023d820: definition moved into src/anon/unit_0023d260.cpp

// ---- 00298c60
struct List12 { s32 count; s16 items[1]; };
extern "C" {
extern s8 D_0035f5a0;
extern List12* D_0035f598;
u32 func_002983d8(s32);
s32 func_00294348(u32);
void Tz__JmAlbum__UpdateNewMark(void);
}
static inline s32 usable12(s32 i) { return func_00294348(func_002983d8(D_0035f598->items[i])); }
// Moves the list cursor to the next/previous usable entry (dir -10 = forward), wrapping around.
extern "C" {
void Tz__JmAlbum__MovePage(s32 dir);
}
void Tz__JmAlbum__MovePage(s32 dir);  // 0x00298c60: definition moved into src/anon/unit_002982f0.cpp

// ---- 00273368
extern "C" {
extern s32 D_0035f3d4;
extern u32 D_0035ef68;
extern u32 D_0035ef64;
extern u32 D_0035f03c;
extern u32 D_0035f01c;
extern s16 D_00373a60[];
u8* func_00257770(void);
s32 func_00139d78(u8*);
s32 func_00287bc0(void);
s32 Tz__MenuCursor__isExist(u8*);
void func_00139510(u8*);
void func_00256c40(void);
u32 func_002570a0(s32);
s32 Tz__CmCustom__CurPos2CustomType(u32);
void func_0028d8c0(u8*, s32, u32, u32, u32, s32, s32, s32);
void func_0028dcc0(u8*, u8*);
u8* func_0028d0e0(u8*);
void func_00138c78(u32, s32*, s32*);
void func_00138c68(u8*, s32, s32);
u32 func_0028b040(u32);
void func_00256bb0(u8*);
}
// Updates the target-cursor effect for the given actor and starts/stops the prompt.
extern "C" {
void Tz__CmCustom__UpdateTopSelActive(u8* p, u8 flag);
}
void Tz__CmCustom__UpdateTopSelActive(u8* p, u8 flag);  // 0x00273368: definition moved into src/anon/unit_00271e08.cpp
