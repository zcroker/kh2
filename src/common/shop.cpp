#include "./types.h"

// SHOP (0x105c68-0x105ee8): the shop mode. Loads ovl_shop.x and runs it as a task mode.

struct TASK;

// The shop mode object (0x33cb80). Its vtable is TASK's (0x32b930).
extern u32 proc_vtable;
struct ShopMode {
    u32 vt;          // 0
    u32 manager;     // 4 (TASK_MANAGER*)
    u8 f8;           // 8
    u8 pad9[11];
    u32 f14, f18, f1c;
    void* setup;     // 32
    void* ensure;    // 36
    u32 f28;         // 40
    ShopMode() {
        f1c = 0;
        setup = 0;
        ensure = 0;
        f28 = 0x1000;
        f8 = 84;
        f14 = 2;
        f18 = 0x222e0;
        manager = 0;
        vt = (u32)&proc_vtable;
    }
};

struct S32b968 { u8 pad[28]; s32 f28; };

ShopMode shop_mode;
s32 shop_signal = -1;   // signal
u8 shop_start_pending = 0;

extern "C" {
extern S32b968 field_mode;
extern u32 D_0032b984;
void pad_lock_all(TASK*);
void func_0014c9d8(s32);
void func_0014df88(void);
void func_0014e0d8(void);
void YS__FILE__ReadBackReserved(const char*, s32, s32);
s32 func_001688b8(void);
void func_00102448(TASK*, s32);  // Tz::TaskYield
void func_003058a0(s32, s32);    // FlushCache
void func_01f18014(s32, void*);
void zero_global_byte(void);
void func_0014c9f0(s32);
void pad_unlock_all(void);
s32 func_00103b38(s32);
void PROC__start(void*);
u32 func_00102788(u32, u32, u32, u32);
void TASK_MANAGER__create_thread(u32, u32, u32, u32, u32);
}

namespace SHOP {

// Shop start task: locks the pad, stops field sounds, loads the shop overlay ovl_shop.x
// and starts it.
void Start(TASK* task) {
    pad_lock_all(task);
    func_0014c9d8(1);
    func_0014df88();
    func_0014e0d8();
    if (field_mode.f28) field_mode.f28 = 2;
    YS__FILE__ReadBackReserved("ovl_shop.x", 0, 0);
    while (func_001688b8()) func_00102448(task, 0);
    func_003058a0(2, 0);
    func_01f18014(0, &shop_mode);
}

// Shop task end: clears the shop signal, unlocks the pad and marks the shop as closed.
void Ensure(TASK* task) {
    shop_signal = -1;
    zero_global_byte();
    func_0014c9f0(1);
    pad_unlock_all();
    D_0032b984 = 1;
    shop_start_pending = 0;
}

void Init(void) {
    shop_mode.setup = (void*)Start;
    shop_mode.ensure = (void*)Ensure;
}

u32 CreateTask(u32 flags, u32 priority, u32 fn) {
    return func_00102788(shop_mode.manager, flags, priority, fn);
}

void CreateTaskThread(u32 flags, u32 priority, u32 fn, u32 stack_size) {
    TASK_MANAGER__create_thread(shop_mode.manager, flags, priority, fn, stack_size);
}

// Opens the shop menu with the given signal unless a menu is already open.
void StartMenu(s32 a) {
    if (func_00103b38(a) == 0 && (D_0032b984 ^ 2) != 0) {
        shop_start_pending = 1;
        shop_signal = a;
        PROC__start(&shop_mode);
    }
}

s32 GetSignal(void) {
    return shop_signal;
}

ShopMode* GetMode(void) {
    return &shop_mode;
}

}  // namespace SHOP
