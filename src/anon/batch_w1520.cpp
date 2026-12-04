#include "../common/types.h"

extern "C" {

struct Node139 { u32 f0; Node139* next; u8 pad8[8]; s32 id; };
struct List139 { u32 f0; Node139* head; };
extern List139* D_00347f80;
static inline Node139* nextNode(Node139* o) {
    List139* l = D_00347f80;
    if (!o) return l->head;
    return o->next;
}
void hide139(Node139*) asm("_ZN2dk5Obj2D4hideEv");
void lshow139(Node139*) asm("_ZN2dk5Obj2D9localShowEv");
void dk__Obj2D__setPause(Node139*);
void dk__Obj2D__resetPause(Node139*);
void dk__Obj2D__resetLocalPause(Node139*);
void func_001398d0_i(s32 id) asm("_Z13func_001398d0i");
void func_001398d0_i(s32 id);  // 0x001398d0: definition moved into src/anon/unit_001393c8.cpp
void func_00139948(s32 id);  // 0x00139948: definition moved into src/anon/unit_001393c8.cpp
void dk__Obj2D__setPauseGroup(s32 id);  // 0x00139a38: definition moved into src/anon/unit_001393c8.cpp
void dk__Obj2D__resetPauseGroup(s32 id);  // 0x00139ab0: definition moved into src/anon/unit_001393c8.cpp
void dk__Obj2D__resetLocalPauseGroup(s32 id);  // 0x00139ba0: definition moved into src/anon/unit_001393c8.cpp


s32 func_001948c0(s32, s32);
void func_0013a690_x(void) asm("_ZN2dk8Field2DD16ensureMonochromeEv");
void dk__Monochrome__setEffectCommonRead(s32);
void destroyAll(void) asm("_ZN2YS10CACHE_BUFF10DestroyAllEv");
extern s32 D_00347ff8;
extern u8 D_00347ffc;
static inline s32 conv2(s32 v) { if (v == 0xffff) v = -1; return v; }
void dk__Monochrome__exit(u8* p);  // 0x0013a958: definition moved into src/anon/unit_0013a8b8.cpp
}
