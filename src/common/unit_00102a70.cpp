#include "types.h"

// Field mode (0x102a70-0x102d10): set-up and clean-up of the field (the hooks of the field mode
// object at 0x32b968, which TASK_MANAGER builds tasks for), its task helpers and its static
// initialiser. The object (0x32b968), the "keep" word (0x32b994) and the field flag (0x32b998) are
// reached as data; the static initialiser fills the object with plain stores.

struct TASK;

extern "C" {
void pad_set_button_map(s32);
void* func_00102508_r(void*, u32) asm("_ZN12TASK_MANAGER6CreateEPvj");
extern u8 D_0038aa50[];
struct FieldMode { u32 vt; void* manager; u8 pad8[24]; void* setup; void* ensure; u32 f28; };
extern FieldMode D_0032b968_m asm("field_mode");
void AREA__ClearMapJumpExec(void);
void func_00102b68_v(void) asm("field_init_sound");
void dk__Field__init(void);
void gb__PLAYER_CAMERA__exec(void);
extern u8 D_0032b998_b asm("field_flag");
void func_00170a50(void);
void YS__FieldInit(void);
extern u32 D_0032b994_w asm("field_keep_word");
void area_start_thread(u32);
void area_start_by_entrance(u8, u8, u8);
extern u8 save_data[];
extern s8 area_last_arrived;
void func_00226a70(void);
void jump_effect_out_set_exist(void);
void dk__JumpEffect__outByType(s32);

// 0x102a70 (not in the layout): field set-up.
void func_00102a70(TASK* t) {
    pad_set_button_map(1);
    D_0032b968_m.manager = func_00102508_r(D_0038aa50, 0x14000);
    AREA__ClearMapJumpExec();
    func_00102b68_v();
    dk__Field__init();
    gb__PLAYER_CAMERA__exec();
    if (D_0032b998_b) func_00170a50();
    YS__FieldInit();
    if (D_0032b994_w) {
        area_start_thread(D_0032b994_w);
        D_0032b994_w = 0;
    } else {
        area_start_by_entrance(save_data[12], save_data[13], save_data[14]);
    }
    func_00226a70();
    jump_effect_out_set_exist();
    dk__JumpEffect__outByType(1);
    area_last_arrived = -1;
}

// 0x102b48 (not in the layout): clears the field flag.
void func_00102b48(void) {
    D_0032b998_b = 0;
}
}

extern u32 field_flag;
extern "C" {
void field_request_cache_destroy(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 one = (u32)((s32)1);
    *(u8*)&field_flag = (u8)one;
}
}

u32 dk__BGSE__init();
u32 SOUND__fieldInit();
u32 dk__BGM__init();
extern "C" u32 field_init_sound(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call0_002b9e80)() = SOUND__fieldInit;
    r2 = fp_call0_002b9e80();
    u32 (*fp_call0_00136968)() = dk__BGSE__init;
    r2 = fp_call0_00136968();
    return dk__BGM__init();
}

extern "C" {
// 0x102b90 (not in the layout): field clean-up.
void dk__BGSE__fieldExit(void);
void func_00136b00(void);
void AREA__Exit(void);
void func_002b9e80_v(void) asm("SOUND__fieldInit");
void func_00102448(TASK*, s32);  // Tz::TaskYield
// Field exit task: stops area sounds, leaves the area and ends the task.
void func_00102b90(TASK* t) {
    dk__BGSE__fieldExit();
    func_00136b00();
    AREA__Exit();
    func_002b9e80_v();
    func_00102448(t, 1);
}
}

// 0x102bd8: installs the field hooks.
extern "C" {
void func_00102b58_v(void) asm("field_request_cache_destroy");
void func_00102b90_v(void) asm("func_00102b90");
void func_00102a70_v(void) asm("func_00102a70");
}
struct W2039Hooks {
    u8 pad[0x20];
    void (*f20)(void);
    void (*f24)(void);
    inline void Set() { f20 = func_00102a70_v; f24 = func_00102b90_v; }
};
struct W2039Flag { s32 a; inline void Clear() { a = 0; } };

extern "C" {
extern W2039Hooks D_0032b968_h asm("field_mode");
extern W2039Flag D_0032b994_f asm("field_keep_word");

// Field start-up: sets up the field state.
void FIELD__Init(void) {
    D_0032b968_h.Set();
    D_0032b994_f.Clear();
    func_00102b58_v();
}
}

// 0x102c18: FIELD::CreateTask(int, int, void (*)(TASK*)).
u32 func_00102788(u32, u32, u32, u32);
extern "C" u32 field_task_manager;
u32 func_00102c18(u32 a0, u32 a1, u32 a2, u32 a3) asm("_ZN5FIELD10CreateTaskEiiPFvP4TASKE");
u32 func_00102c18(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_00102788(((u32)(*(u32*)((u32)((u32)&field_task_manager)))), a0, a1, a2);
}

// 0x102c48: creates a coroutine task on the field's manager.
extern "C" {
void TASK_MANAGER__create_thread(u32, u32, u32, u32, u32);
extern u32 field_task_manager;
void FIELD__CreateThread(u32 a, u32 b, u32 c, u32 d) {
    TASK_MANAGER__create_thread(field_task_manager, a, b, c, d);
}
}

// 0x102c80: getFieldMode().
extern u32 field_mode;
u32 func_00102c80(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z12getFieldModev");
u32 func_00102c80(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)&field_mode;
}

// 0x102c90: the static initialiser (fills the field mode object).
struct S102c90 {
    void* vt;
    u32 f4;
    u8 f8;
    u8 pad9[11];
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f32;
    u32 f36;
    u32 f40;
};
extern S102c90 D_0032b968_s asm("field_mode");
extern u32 proc_vtable;
// Static constructor for the field task manager settings.
void field_static_init_destruct(u32 a, u32 b, u32, u32) asm("_Z26field_static_init_destructjjjj");
void field_static_init_destruct(u32 a, u32 b, u32, u32) {
    if (b == 0xffff && a == 1) {
        D_0032b968_s.vt = &proc_vtable;
        D_0032b968_s.f4 = 0;
        D_0032b968_s.f8 = 70;
        D_0032b968_s.f20 = a;
        D_0032b968_s.f24 = 0x1fbd0;
        D_0032b968_s.f28 = 0;
        D_0032b968_s.f32 = 0;
        D_0032b968_s.f36 = 0;
        D_0032b968_s.f40 = 14336;
    }
}

// 0x102cf0: its _GLOBAL__I_ stub.
u32 func_00102c90_u(u32, u32, u32, u32) asm("_Z26field_static_init_destructjjjj");
extern "C" u32 FIELD__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_00102c90_u(0x00000001u, 0x0000ffffu, a2, a3);
}
