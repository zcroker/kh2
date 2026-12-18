/*
 * System overview: the Gummi Ship menu mode (loader).
 * What it does in the game: loads the Gummi Ship menu overlay (ovl_gumimenu.x), gives it three
 * work buffers, sets the pad button map and holds the mode object that the task manager runs.
 * The overlay's own code (gm::GUMI_MENU) is not in this file.
 * Key functions: GUMIMENU__Init, GUMIMENU__CreateTask, gumimenu_create_thread,
 * gumimenu_get_allocator, gumimenu_get_buf/gumimenu_get_buf0, gumimenu_get_flag, getGumiMenuMode.
 * Globals: the gumi menu mode object (0x32ba90, a TASK).
 * Connections: YS::FILE (LoadGumiIndex, ReadBackReserved), YS::CACHE_BUFF, the task manager.
 * See gumibattle.cpp (Gummi Ship flight) and title.cpp (same loader pattern).
 */
#include "./types.h"

// Gumi menu mode (0x104318-0x104910): loads the ovl_gumimenu.x overlay, gives it three work
// buffers, and holds the mode object that the task manager runs. The overlay's own code
// (gm::GUMI_MENU, gumimenu.hpp) is not part of this file.

struct TASK;

// The gumi menu mode object (0x32ba90). Its vtable is TASK's (0x32b930).
extern u32 proc_vtable;
struct GumiMenuMode {
    u32 vt;          // 0
    u32 manager;     // 4 (TASK_MANAGER*)
    u8 f8;           // 8
    u8 pad9[11];
    u32 f14, f18, f1c;
    void* setup;     // 32
    void* ensure;    // 36
    u32 f28;         // 40
    GumiMenuMode() {
        manager = 0;
        f1c = 0;
        setup = 0;
        ensure = 0;
        f28 = 0x3000;
        f8 = 71;
        f18 = 160000;
        f14 = 1;
        vt = (u32)&proc_vtable;
    }
};

// Axis vectors and +-pi/2, from a shared header.
struct Vec4f {
    f32 x, y, z, w;
    Vec4f(f32 ax, f32 ay, f32 az, f32 aw) { x = ax; y = ay; z = az; w = aw; }
    ~Vec4f() {}
};

static inline f32 half_pi() { return 1.5707963f; }

static Vec4f s_up(0.0f, 1.0f, 0.0f, 0.0f);
static Vec4f s_down(0.0f, -1.0f, 0.0f, 0.0f);
static Vec4f s_left(-1.0f, 0.0f, 0.0f, 0.0f);
static Vec4f s_right(1.0f, 0.0f, 0.0f, 0.0f);
static Vec4f s_front(0.0f, 0.0f, 1.0f, 0.0f);
static Vec4f s_back(0.0f, 0.0f, -1.0f, 0.0f);
static f32 s_rotUp __attribute__((aligned(4))) = half_pi();
static f32 s_rotDown __attribute__((aligned(4))) = -half_pi();
static f32 s_rotLeft __attribute__((aligned(4))) = -half_pi();
static f32 s_rotRight __attribute__((aligned(4))) = half_pi();

static u8 s_buf0[0x800] __attribute__((aligned(64)));
static u8 s_buf[2][0x400] __attribute__((aligned(64)));

GumiMenuMode gumimenu_mode;
void* gumimenu_allocator0 = 0;
void* gumimenu_allocator1 = 0;
void* gumimenu_allocator2 = 0;
void* gumimenu_allocator3 = 0;
u8 gumimenu_buf_flags[3] = {0, 0, 0};

extern "C" {
void pad_set_button_map(s32);
void YS__FILE__ReadBackReserved(const char*, s32, s32);
void func_00170888(TASK*);
void func_003058a0(s32);  // FlushCache
void YS__FILE__LoadGumiIndex(void);
u8* YS__CACHE_BUFF__FixAlloc(u32);   // alloc_align128
void* func_00106178(void*, u32);
void func_01f18014(s32, void*);
void YS__CACHE_BUFF__WaitFlush(void);
void func_00170c00(void*);
void func_00170320(s32);
u32 func_00102788(u32, u32, u32, u32);
void TASK_MANAGER__create_thread(u32, u32, u32, u32, u32);

// Work buffer i (0: 2 KB, 1-2: 1 KB).
u8* func_00104318(s32 i) {
    if (i == 0) return s_buf0;
    return s_buf[i - 1];
}

u8 gumimenu_get_flag(s32 i) {
    return gumimenu_buf_flags[i];
}

void func_00104358(s32 i, u8 flag) {
    gumimenu_buf_flags[i] = flag;
}

// Returns the first Gummi menu buffer if it is ready, else null.
u8* gumimenu_get_buf0(void) {
    u8 ok = gumimenu_get_flag(0);
    u8* buf = 0;
    if (ok) buf = s_buf0;
    return buf;
}

u8* gumimenu_get_buf(s32 i) {
    if (!gumimenu_get_flag(i + 1)) return 0;
    return s_buf[i];
}

// Gummi Ship menu mode set-up task: sets the pad map, loads the ovl_gumimenu.x overlay
// and the Gummi index, creates its four allocators, clears the buffer flags and starts
// the menu mode.
void D_001043e8(TASK* task) {
    pad_set_button_map(4);
    YS__FILE__ReadBackReserved("ovl_gumimenu.x", 0, 0);
    func_00170888(task);
    func_003058a0(2);
    YS__FILE__LoadGumiIndex();
    func_00170888(task);
    gumimenu_allocator0 = func_00106178(YS__CACHE_BUFF__FixAlloc(0xb00000), 0xb00000);
    u8* p = YS__CACHE_BUFF__FixAlloc(0x1e0000);
    gumimenu_allocator1 = func_00106178(p, 0x40000);
    p += 0x40000;
    gumimenu_allocator2 = func_00106178(p, 0x180000);
    p += 0x180000;
    gumimenu_allocator3 = func_00106178(p, 0x20000);
    for (s32 i = 0; i < 3; i++) gumimenu_buf_flags[i] = 0;
    func_01f18014(0, &gumimenu_mode);
}

// Gummi menu exit: waits for cache flushes, unloads the overlay, frees two of the overlay
// allocators and clears all three pointers.
void D_001044f0(void) {
    YS__CACHE_BUFF__WaitFlush();
    func_003058a0(2);
    func_01f18014(1, &gumimenu_mode);
    func_00170c00(gumimenu_allocator1);
    func_00170c00(gumimenu_allocator0);
    func_00170320(0);
    gumimenu_allocator2 = 0;
    gumimenu_allocator1 = 0;
    gumimenu_allocator0 = 0;
}

void GUMIMENU__Init(void) {
    gumimenu_mode.setup = (void*)D_001043e8;
    gumimenu_mode.ensure = (void*)D_001044f0;
}

u32 GUMIMENU__CreateTask(u32 flags, u32 priority, u32 fn) {
    return func_00102788(gumimenu_mode.manager, flags, priority, fn);
}

void gumimenu_create_thread(u32 a, u32 b, u32 c, u32 d) {
    TASK_MANAGER__create_thread(gumimenu_mode.manager, a, b, c, d);
}
}

GumiMenuMode* getGumiMenuMode(void) {
    return &gumimenu_mode;
}

extern "C" {
void* gumimenu_get_allocator(void) { return gumimenu_allocator0; }
void* func_00104610(void) { return gumimenu_allocator1; }
void* func_00104620(void) { return gumimenu_allocator2; }
void* func_00104630(void) { return gumimenu_allocator3; }
}
