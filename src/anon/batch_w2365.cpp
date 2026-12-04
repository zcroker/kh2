#include "../common/types.h"

// ---- 0019ad00: does the table hold a type-2 entry with this id?
struct W2365_Ent { u8 type; u8 pad1[0x13]; u8 id; u8 pad2[0x2b]; };          // 64 bytes
struct W2365_Tbl { u8 pad0[4]; u16 count; u8 pad1[0x42]; W2365_Ent e[1]; };    // entries at +0x48
struct W2365_Own { u8 pad0[8]; W2365_Tbl* tbl; };

// ---- 001ce248: look up a resource by its 4-character tag
struct W2365_Res { u32 f0; u32 f4; u32 data; };
extern u32 D_00352134;

// ---- 001cebb0: create the object and its task
struct TASK;
typedef void (*W2365_TaskFn)(TASK*);
struct W2365_Task { u8 pad[0x30]; W2365_TaskFn next; };
void* W2365_AreaAlloc(u32) asm("_ZN4AREA5AllocEj");
W2365_Task* W2365_CreateTask(s32, s32, W2365_TaskFn) asm("_ZN5FIELD10CreateTaskEiiPFvP4TASKE");
struct W2365_Obj;

extern "C" {
W2365_Res* bar_find_named(u32, s32, s32, s32);  // find_entry16_by_half_word
void func_001ce8b8(W2365_Obj*);
void YS__LIGHTCYCLE__Exec(TASK*);
void func_001cec28(TASK*);
}

struct W2365_Obj {
    u8 data[60];
    static void* operator new(unsigned int n) { return W2365_AreaAlloc(n); }
    W2365_Obj() { func_001ce8b8(this); }
};
extern W2365_Obj* D_003521d0;

// Arguments of an inline wrapper are evaluated left to right (the global first).
static inline __attribute__((always_inline)) W2365_Res* W2365_Find(u32 h, s32 kind, s32 tag)
{
    return bar_find_named(h, kind, tag, 0);
}

extern "C" {

s32 func_0019ad00(W2365_Own* o, s32 id);  // 0x0019ad00: definition moved into src/anon/unit_00199688.cpp

// 001ce248: moved to src/anon/unit_001cd660.cpp
u32 YS__PREF__Get(s32 kind, const s8* p);

void YS__LIGHTCYCLE__Init(void);  // 0x001cebb0: definition moved into src/anon/unit_001ce6e8.cpp

}
