/*
 * System overview: the title screen mode.
 * What it does in the game: loads the title screen overlay (ovl_title.x), gives it its memory,
 * creates the title task and thread, and keeps the title flags (for example whether a cleared
 * game save was found, TITLE__SetFindClearKH2).
 * Key functions: TITLE__BootInit, Init, CreateTask, CreateThread, Alloc, Free, GetAllocator,
 * SetFindClearKH2, getTitleMode, title_get_flag_bit0/title_clear_flag_bit0.
 * Globals: the title mode object (0x32b9a0, a TASK).
 * Connections: YS::FILE (ReadBackReserved) and YS::CACHE_BUFF for the overlay, the task manager,
 * the pad lock, the draw buffer clear colour. Its siblings are gumimenu.cpp and gumibattle.cpp.
 */
#include "./types.h"

// Title mode (0x102d10-0x103100): loads the ovl_title.x overlay and keeps the title flags.

struct TASK;

struct Allocator {
    struct VT {
        void* (*alloc)(Allocator*, u32, void*);
        void (*free)(Allocator*, void*);
    }* vt;
};

// The title mode object (0x32b9a0). Its vtable is TASK's (0x32b930).
extern u32 proc_vtable;
struct TitleMode {
    u32 vt;          // 0
    u32 manager;     // 4 (TASK_MANAGER*)
    u8 f8;           // 8
    u8 pad9[11];
    u32 f14, f18, f1c;
    void* setup;     // 32
    void* ensure;    // 36
    u32 f28;         // 40
    TitleMode() {
        manager = 0; f1c = 0; setup = 0; ensure = 0;
        f28 = 0x1000; f8 = 84; f18 = 0x1fbd0; f14 = 1;
        vt = (u32)&proc_vtable;
    }
};

struct TitleSave { u8 b[8]; };


TitleMode title_mode;
Allocator* title_allocator = 0;
TitleSave D_0032b9d0 = {{0}};
union TitleFlags {
    s32 w;
    struct {
        u32 active : 1;
        u32 bit1 : 1;
        u32 bit2 : 1;
        u32 bit3 : 1;
    } b;
};
TitleFlags title_flags __attribute__((aligned(4))) = {1};  // title flags
s8 D_0032b9dc = 0;

extern "C" {
void zero_global_byte(void);
void dbuf_set_clear_color(s32, s32, s32);
void pad_lock_all(void);
u32 YS__CACHE_BUFF__FixAlloc(u32);
Allocator* func_00106178(u32, u32);
void YS__FILE__ReadBackReserved(const char*, s32, s32);
s32 func_001688b8(void);
void func_00102448(TASK*, s32);  // Tz::TaskYield
void func_003058a0(u32);  // FlushCache
void func_01f18014(u32, void*);
void func_00170c00(Allocator*);
void func_00170320(u32);
void memset(void*, s32, u32);  // memset
u32 func_00102788(u32, s32, s32, void*);  // TASK_MANAGER::create_task
u32 TASK_MANAGER__create_thread(u32, s32, s32, void*, u32);
}

namespace TITLE {

// Title screen setup task: clears the screen, locks the pad, gives the title overlay 4
// MB and loads ovl_title.x.
void Setup(TASK* t) {
    zero_global_byte();
    dbuf_set_clear_color(0, 0, 0);
    pad_lock_all();
    title_allocator = func_00106178(YS__CACHE_BUFF__FixAlloc(0x400000), 0x400000);
    YS__FILE__ReadBackReserved("ovl_title.x", 0, 0);
    while (func_001688b8()) func_00102448(t, 0);
    func_003058a0(2);
    D_0032b9dc = 1;
    func_01f18014(0, &title_mode);
}

// Title screen exit: stops the title overlay and frees its memory.
void Ensure(TASK*) {
    func_003058a0(2);
    func_01f18014(1, &title_mode);
    Allocator* a = title_allocator;
    D_0032b9dc = 0;
    func_00170c00(a);
    func_00170320(0);
    title_allocator = 0;
}

}  // namespace TITLE

extern "C" {

void TITLE__Init(void) {
    title_mode.setup = (void*)TITLE::Setup;
    title_mode.ensure = (void*)TITLE::Ensure;
}

// Title boot init: sets the title flags and clears the title state.
void TITLE__BootInit(void) {
    title_flags.w |= 1;
    title_flags.w &= ~4;
    title_flags.w &= ~8;
    title_flags.w &= ~16;
    memset(&D_0032b9d0, 0, sizeof(D_0032b9d0));
}

Allocator* TITLE__GetAllocator(void) { return title_allocator; }

void* TITLE__Alloc(u32 size) {
    return title_allocator->vt->alloc(title_allocator, size, __builtin_return_address(0));
}

void TITLE__Free(void* p) {
    title_allocator->vt->free(title_allocator, p);
}

u32 TITLE__CreateTask(s32 flags, s32 priority, void* fn) {
    return func_00102788(title_mode.manager, flags, priority, fn);
}

u32 TITLE__CreateThread(s32 flags, s32 priority, void* fn, u32 stack_size) {
    return TASK_MANAGER__create_thread(title_mode.manager, flags, priority, fn, stack_size);
}

u32 title_get_flag_bit0(void) { return title_flags.w & 1; }
void title_clear_flag_bit0(void) { title_flags.w &= ~1; }
s32 func_00102f98(void) { return 1; }
s32 title_has_b9dc(void) { return D_0032b9dc != 0; }
void func_00102fb0(TitleSave* p) { D_0032b9d0 = *p; }
void func_00102fd0(TitleSave* p) { *p = D_0032b9d0; }
void TITLE__SetFindClearKH2(u8 on) { title_flags.b.bit2 = on != 0; }
void func_00103018(u8 on) { title_flags.b.bit3 = on != 0; }
u32 func_00103040(void) { return (title_flags.w >> 2) & 1; }
u32 func_00103058(void) { return (title_flags.w >> 3) & 1; }

}

TitleMode* getTitleMode() {
    return &title_mode;
}
