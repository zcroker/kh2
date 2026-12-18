/*
 * System overview: common enemies (YS::ZAKO), path buffers and item pictures (YS::ITEMPIC).
 * What it does in the game: the zako class is the base of the ordinary enemies (Heartless,
 *   Nobodies); its death handler sends a signal and drops prizes; path buffers are ring buffers of
 *   points that objects follow from waypoint to waypoint, built from unit paths.
 * Main functions: the YS::ZAKO constructors, YS__ZAKO___OVR__dead, the prize drop (func_001b1e00);
 *   path_buffer_ctor/push/free_all, path_next_waypoint, path_buffer_from_unit;
 *   YS__ITEMPIC__static_init_destruct.
 * Globals: ys_zako_vtable, the path buffer list, str_itempic_imd_fmt, ys_itempic_image_buf.
 * Connections: the YS enemy base and the prize (HP/MP/munny orb) objects.
 */
#include "../common/types.h"
#include <stddef.h>
#include "unit_00185d10_obj.h"  // YsBtlObj (YS::BTLOBJ), YsBtlCtl

// YS::ITEMPIC loader task.
struct ItemPicTask {
    u32 field_0;
    u32 item_no;   // 0x4 number printed into "itempic/item-%03d.imd"
};
typedef char check_ItemPicTask_item[(offsetof(ItemPicTask, item_no) == 0x4) ? 1 : -1];
// Path-buffer list node (list ys_path_buffer_list, linked at +0x18; same layout as Lnk below).
struct PathBufNode {
    u8 pad_0[0x14];
    void* buf;     // 0x14 freed with func_00105110
    u8* next;      // 0x18
};
typedef char check_PathBufNode_next[(offsetof(PathBufNode, next) == 0x18) ? 1 : -1];

// 0x1b1d20-0x1b2728: two object classes (ctor pairs storing the vtables 0x350e98 and 0x350f28,
// with their update hooks), the YS::ITEMPIC loader task ("itempic/item-%03d.imd", .bss buffer
// 0x1d44440) and the path-buffer list (nodes linked at +24 into ys_path_buffer_list) with its static
// initialiser 0x1b26e0 and _GLOBAL__I_ stub 0x1b2708. The two functions after the stub
// (0x1b2728, 0x1b2778) belong to the next file and stay outside.

typedef unsigned int u128 __attribute__((mode(TI)));
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
#define QCOPYN(d, s) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(d), "r"(s) : "$8", "memory")

// 001b1d20 (from src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n001b1d20 {
u32 YS__ENEMY__ENEMY_base(u32, u32, u32, u32) asm("YS__ENEMY__ENEMY_base");
u32 YS__ZAKO__ZAKO_base(u32, u32, u32, u32) asm("YS__ZAKO__ZAKO_base");
extern u8 ys_zako_vtable asm("ys_zako_vtable");
// Common enemy (zako) base constructor: builds the enemy base and sets the zako vtable
// and flags.
u32 YS__ZAKO__ZAKO_base(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__ZAKO__ZAKO_base");
u32 YS__ZAKO__ZAKO_base(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r2 = YS__ENEMY__ENEMY_base(r4, r5, r6, r7);
    r14 = ((YsBtlObj*)r16)->flags_588;
    r15 = (u32)&ys_zako_vtable;
    r14 = (u32)(r14 | 0x0800u);
    ((YsBtlObj*)r16)->vt = r15;
    ((YsBtlObj*)r16)->flags_588 = r14;
    return r2;
}
}  // namespace n001b1d20

// 001b1d60 (from src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n001b1d60 {
u32 YS__ENEMY__ENEMY_base(u32, u32, u32, u32) asm("YS__ENEMY__ENEMY_base");
extern u8 ys_zako_vtable asm("ys_zako_vtable");
// Common enemy (zako) constructor: builds the enemy base and sets the zako vtable and
// flags.
u32 YS__ZAKO__ZAKO(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__ZAKO__ZAKO");
u32 YS__ZAKO__ZAKO(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r2 = YS__ENEMY__ENEMY_base(r4, r5, r6, r7);
    r14 = ((YsBtlObj*)r16)->flags_588;
    r15 = (u32)&ys_zako_vtable;
    r14 = (u32)(r14 | 0x0800u);
    ((YsBtlObj*)r16)->vt = r15;
    ((YsBtlObj*)r16)->flags_588 = r14;
    return r2;
}
}  // namespace n001b1d60

// 001b1da0 (from src/anon/auto80_199_queue.cpp)
namespace n001b1da0 {
u32 func_0016bff0(...) asm("_ZN2YS3OBJ10get_serialEv");
u32 YS__SIGNAL__Call(...) asm("YS__SIGNAL__Call");
u32 YS__MOTION__start_2(...) asm("YS__MOTION__start_2");
void YS__ENEMY___OVR__dead(u32 a0) asm("YS__ENEMY___OVR__dead");
// Basic enemy death: sends signal 75 with its id; enemy kind 0x17 also starts death
// motion 16 first. Then runs the common enemy death.
void YS__ZAKO___OVR__dead(u32 a0) asm("YS__ZAKO___OVR__dead");
void YS__ZAKO___OVR__dead(u32 a0) {
    u32 btlObj = a0;

    u32 v0 = func_0016bff0(a0);
    YS__SIGNAL__Call(75, v0);

    f32 f12 = 0.0f;
    YsBtlCtl* btlCtl = (YsBtlCtl*)((u32)((YsBtlObj*)btlObj)->ctl_btl);
    u32 t7 = btlCtl->field_4;
    t7 ^= 0x17;
    if (t7 == 0) {
        ((void(*)(u32, u32, f32, f32))YS__MOTION__start_2)(btlObj + 320, 16, f12, f12);
    }

    return YS__ENEMY___OVR__dead(btlObj);
}
}  // namespace n001b1da0

// 001b1e00 (gap, never written): update hook of the 0x350e98 class
namespace n001b1e00 {
s32 func_0019baa8(u8*) asm("func_0019baa8");
void func_001cc160(u8*, u32) asm("func_001cc160");
void YS__PRIZEBOX__DropNmPresent(u8*, u32) asm("YS__PRIZEBOX__DropNmPresent");
void YS__BTLOBJ___OVR_leave_req(u8*) asm("YS__BTLOBJ___OVR_leave_req");
// Enemy leave: drops its prizes and presents when func_0019baa8 is 0 and bit 0x4 of flags_7f8 is
// set, then always runs the battle object leave request.
void func_001b1e00(u8* o) asm("func_001b1e00");
void func_001b1e00(u8* o) {
    if (func_0019baa8(o) == 0 && (((YsBtlObj*)o)->flags_7f8 & 4)) {
        func_001cc160(o, (u32)((YsBtlObj*)o)->prize_count);
        YS__PRIZEBOX__DropNmPresent(o, (u32)((YsBtlObj*)o)->present_count);
    }
    YS__BTLOBJ___OVR_leave_req(o);
}
}  // namespace n001b1e00

// 001b1e58 (from src/anon/tiny.cpp)
namespace n001b1e58 {
extern u32 ys_itempic_sequence_data asm("ys_itempic_sequence_data");
extern u32 ys_itempic_read_thread asm("ys_itempic_read_thread");
void YS__ITEMPIC__Init(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__ITEMPIC__Init");
void YS__ITEMPIC__Init(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    ys_itempic_sequence_data = a0;
    ys_itempic_read_thread = 0;
}
}  // namespace n001b1e58

// 001b1e70 (was src/yasui/libys/itempic.cpp)
namespace n001b1e70 {
u32 ITEMPIC_GetSequenceData() asm("_ZN2YS7ITEMPIC15GetSequenceDataEv");
extern u8 ys_itempic_sequence_data asm("ys_itempic_sequence_data");
u32 ITEMPIC_GetSequenceData() {
    return (u32)(*(u32*)((u32)&ys_itempic_sequence_data));
}
}  // namespace n001b1e70

// 001b1e80 (from src/anon/batch_w45.cpp)
namespace n001b1e80 {
struct Tk { u32 f0; s32 id; };
Tk* func_00102818_t(u32, u32, u32, void*, u32) asm("TASK_MANAGER__create_thread");
extern s32 ys_itempic_loaded_item asm("ys_itempic_loaded_item");
extern u32 D_0032b91c asm("D_0032b91c");
extern u32 ys_itempic_read_thread asm("ys_itempic_read_thread");
void YS__ITEMPIC__ReadImageThread(void) asm("YS__ITEMPIC__ReadImageThread");
// Starts a task to load the item picture, unless it is none or already loaded.
void YS__ITEMPIC__ReadImage(s32 id) asm("YS__ITEMPIC__ReadImage");
void YS__ITEMPIC__ReadImage(s32 id) {
    if (id == -1 || id == ys_itempic_loaded_item) return;
    Tk* t = func_00102818_t(D_0032b91c, 0, 0x55730, (void*)YS__ITEMPIC__ReadImageThread, 4096);
    ys_itempic_read_thread = (u32)t;
    t->id = id;
}
}  // namespace n001b1e80

// 001b1ee8 (from src/anon/batch_w85.cpp)
namespace n001b1ee8 {
extern s32 ys_itempic_image_state asm("ys_itempic_image_state");
extern u32 ys_itempic_loaded_item asm("ys_itempic_loaded_item");
extern char str_itempic_imd_fmt[] asm("str_itempic_imd_fmt");
extern u8 ys_itempic_image_buf[] asm("ys_itempic_image_buf");
extern u32 ys_itempic_use_count asm("ys_itempic_use_count");
extern u32 ys_itempic_read_thread asm("ys_itempic_read_thread");
void func_00102448(void*, s32) asm("func_00102448");
void sprintf(char*, const char*, ...) asm("sprintf");
void func_001688c8(char*) asm("func_001688c8");
void YS__FILE__ReadBack(char*, void*, s32, s32) asm("YS__FILE__ReadBack");
s32 func_001688b8(void) asm("func_001688b8");
// Item picture load thread: waits for the loader, loads the picture file of the item
// into the image buffer and records which item is shown.
void YS__ITEMPIC__ReadImageThread(u8* o) asm("YS__ITEMPIC__ReadImageThread");
void YS__ITEMPIC__ReadImageThread(u8* o) {
    char buf[48];
    u32 v;
    while (ys_itempic_image_state) func_00102448(o, 0);
    ys_itempic_image_state = 1;
    v = *(u32*)&((ItemPicTask*)o)->item_no;
    sprintf(buf, str_itempic_imd_fmt, v);
    func_001688c8(buf);
    YS__FILE__ReadBack(buf, ys_itempic_image_buf, 0, 0);
    while (func_001688b8()) func_00102448(o, 0);
    ys_itempic_loaded_item = v;
    ys_itempic_image_state = 0;
    ys_itempic_use_count = 0;
    ys_itempic_read_thread = 0;
}
s32 func_001688b8(void) asm("func_001688b8");
}  // namespace n001b1ee8

// 001b1fc8 (from src/anon/batch_w9.cpp)
namespace n001b1fc8 {
extern u32 ys_itempic_image_state asm("ys_itempic_image_state");
extern u32 ys_itempic_loaded_item asm("ys_itempic_loaded_item");
u32 YS__ITEMPIC__CanGetImageData(u32 a) asm("YS__ITEMPIC__CanGetImageData");
u32 YS__ITEMPIC__CanGetImageData(u32 a) {
    return ys_itempic_image_state == 0 && ys_itempic_loaded_item == a;
}
}  // namespace n001b1fc8

// 001b1ff0 (from src/anon/batch_w20.cpp)
namespace n001b1ff0 {
extern u32 ys_itempic_image_state asm("ys_itempic_image_state");
extern u32 ys_itempic_use_count asm("ys_itempic_use_count");
extern u8 ys_itempic_image_buf[] asm("ys_itempic_image_buf");
// Returns the item picture image buffer and marks it used; null for no picture.
u8* YS__ITEMPIC__GetImageData(s32 a) asm("YS__ITEMPIC__GetImageData");
u8* YS__ITEMPIC__GetImageData(s32 a) {
    if (a == -1) return 0;
    ys_itempic_image_state = 2;
    ys_itempic_use_count++;
    return ys_itempic_image_buf;
}
}  // namespace n001b1ff0

// 001b2028 (from src/anon/tiny_auto80_queue.cpp)
namespace n001b2028 {
void YS__ITEMPIC__FreeImageData() asm("YS__ITEMPIC__FreeImageData");
extern u32 ys_itempic_image_state asm("ys_itempic_image_state");
extern u32 ys_itempic_use_count asm("ys_itempic_use_count");
// Releases one use of the item picture image buffer; marks it free when no one uses it.
void YS__ITEMPIC__FreeImageData() {
    u32 v = ys_itempic_use_count - 1;
    if (((ys_itempic_use_count = v), v) == 0) {
        ys_itempic_image_state = 0;
    }
}
}  // namespace n001b2028

// 001b2050 (from src/anon/tiny_auto80_solver.cpp)
namespace n001b2050 {
u32 YS__ENEMYBASE__ENEMYBASE_base(u32, u32, u32, u32, u32, u32, u32, u32) asm("YS__ENEMYBASE__ENEMYBASE_base");
extern u8 D_00350f28 asm("D_00350f28");
// Enemy base constructor for an item picture class: builds the enemy base, sets its
// vtable and turns on flags 0x8000 and 4 with mode 3.
u32 func_001b2050(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("func_001b2050");
u32 func_001b2050(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    YsBtlObj* btlObj = (YsBtlObj*)a0;
    u32 r = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ENEMYBASE__ENEMYBASE_base)(a0, a1, a2, a3, a4, a5, a6, a7);
    u32 vtbl = (u32)&D_00350f28;
    u32 m1 = btlObj->flags_588;
    u32 m2 = btlObj->field_abc[0];
    btlObj->vt = vtbl;
    m1 |= 0x8000;
    m2 |= 4;
    btlObj->flags_588 = m1;
    u32 three = 3;
    btlObj->field_3b0 = three;
    btlObj->field_abc[0] = m2;
    return r;
}
}  // namespace n001b2050

// 001b20a0 (from src/anon/tiny_auto80_solver.cpp)
namespace n001b20a0 {
u32 YS__ENEMYBASE__ENEMYBASE_base(u32, u32, u32, u32, u32, u32, u32, u32) asm("YS__ENEMYBASE__ENEMYBASE_base");
extern u8 D_00350f28 asm("D_00350f28");
// Enemy base constructor for an item picture class: builds the enemy base, sets its
// vtable and turns on flags 0x8000 and 4 with mode 3.
u32 func_001b20a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("func_001b20a0");
u32 func_001b20a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    YsBtlObj* btlObj = (YsBtlObj*)a0;
    u32 r = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ENEMYBASE__ENEMYBASE_base)(a0, a1, a2, a3, a4, a5, a6, a7);
    u32 vtbl = (u32)&D_00350f28;
    u32 m1 = btlObj->flags_588;
    u32 m2 = btlObj->field_abc[0];
    btlObj->vt = vtbl;
    m1 |= 0x8000;
    m2 |= 4;
    btlObj->flags_588 = m1;
    u32 three = 3;
    btlObj->field_3b0 = three;
    btlObj->field_abc[0] = m2;
    return r;
}
}  // namespace n001b20a0

// 001b20f0 (from src/anon/tiny.cpp)
namespace n001b20f0 {
union BD_VALUE;
void YS__ACTION_JUMP__start(void*) asm("YS__ACTION_JUMP__start");
void YS__ACTION_HOP__start(BD_VALUE* bd) asm("YS__ACTION_HOP__start");
void YS__ACTION_HOP__start(BD_VALUE* bd) { YS__ACTION_JUMP__start(bd); }
}  // namespace n001b20f0

// 001b2108 (gap, never written)
namespace n001b2108 {
s32 YS__ACTION_JUMP__is_change_fall_motion(void*, u8*) asm("YS__ACTION_JUMP__is_change_fall_motion");
u8 YS__ACTION_JUMP__change_fall_motion(void*, u8*) asm("YS__ACTION_JUMP__change_fall_motion");
void func_001b2108(void* s, u8* o) asm("func_001b2108");
struct NoTail { ~NoTail() {} };
// Jump step: switches to the falling motion once the object starts falling.
void func_001b2108(void* s, u8* o) {
    NoTail nt;
    if (YS__ACTION_JUMP__is_change_fall_motion(s, o)) {
        if (0.0f <= ((YsBtlObj*)o)->vel[1] + ((YsBtlObj*)o)->field_f4 * 5.0f) YS__ACTION_JUMP__change_fall_motion(s, o);
    }
}
}  // namespace n001b2108

// 001b2170 (from src/anon/batch_w67.cpp)
namespace n001b2170 {
struct Vec4 {
    f32 x, y, z, w;
    Vec4() {}
    Vec4(const Vec4& o) { QCOPYN(this, &o); }
    Vec4& operator=(const Vec4& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
Vec4 kn__MotionPrototype0__calcLimitValue(u8*, f32, f32) asm("kn__MotionPrototype0__calcLimitValue");
// Hop movement: horizontal speed limit plus gravity on the vertical speed, capped at the
// max fall speed; scaled by frame time.
Vec4 YS__ACTION_HOP__calc_movement(void* self, u8* o) asm("YS__ACTION_HOP__calc_movement");
Vec4 YS__ACTION_HOP__calc_movement(void* self, u8* o)
{
    f32 y0 = *(f32*)&((YsBtlObj*)o)->vel[1];
    Vec4 r;
    r = kn__MotionPrototype0__calcLimitValue(o, ((YsBtlObj*)o)->field_f0, ((YsBtlObj*)o)->field_f0);
    f32 v = y0 + ((YsBtlObj*)o)->field_f4 * dk_vsync_func_frame_time;
    f32 m = ((YsBtlObj*)o)->field_120;
    f32 c;
    if (v < m) c = v; else c = m;
    *(f32*)&((YsBtlObj*)o)->vel[1] = c;
    r.y = c * dk_vsync_func_frame_time;
    return r;
}
}  // namespace n001b2170

// 001b2210 (from src/anon/batch_w85.cpp)
namespace n001b2210 {
struct Vec4 {
    f32 x, y, z, w;
    Vec4& operator=(const Vec4& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
void func_0017f5e0(u8*, s32, s32, f32, f32) asm("func_0017f5e0");
static inline void vu_scale_to(void* d, const void* s, f32 k) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(d), "r"(s), "f"(k) : "$8", "memory");
}
static inline f32 vu_normalize(void* v) {
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\t"
                 "vsqrt Q, $vf2x\n\tvwaitq\n\tcfc2 $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\t"
                 "vdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}
void YS__OBJ__set_prepare_jump(u8*, s32) asm("YS__OBJ__set_prepare_jump");
// Prepares a small jump (hop) for an object along `dir`: the horizontal speed comes from
// `dir.w`, the gravity from the height and `speed`, and `h` is stored as jump height.
void YS__OBJ__prepare_hop(u8* o, Vec4* dir, f32 speed, f32 h) asm("YS__OBJ__prepare_hop");
void YS__OBJ__prepare_hop(u8* o, Vec4* dir, f32 speed, f32 h) {
    f32 y = dir->y;
    f32 w = dir->w;
    f32 g;
    dir->y = 0.0f;
    vu_normalize(dir);
    g = (y + y) / (speed * speed);
    ((YsBtlObj*)o)->field_f0 = h;
    ((YsBtlObj*)o)->field_f4 = g;
    YS__OBJ__set_prepare_jump(o, 2);
    {
        Vec4* dst = (Vec4*)((YsBtlObj*)o)->field_c0;
        Vec4 t;
        vu_scale_to(&t, dir, w);
        *dst = t;
    }
    ((YsBtlObj*)o)->field_c0[3] = 1.0f;
    ((YsBtlObj*)o)->field_c0[1] = -g * speed;
}
}  // namespace n001b2210

// 001b2308 (from src/anon/batch_w45.cpp)
namespace n001b2308 {
struct Lnk { u32 f0; u32 f4; u32 f8; u32 f12; f32 f16; void* f20; void* next; };
struct LList { void* head; void* tail; };
void* func_001050d8(u32) asm("func_001050d8");
extern LList ys_path_buffer_list asm("ys_path_buffer_list");
// Path buffer constructor: allocates room for `n` points, sets the default spacing 50
// and adds the buffer to the global path buffer list.
void path_buffer_ctor_base(Lnk* a0, u32 n) asm("path_buffer_ctor_base");
void path_buffer_ctor_base(Lnk* a0, u32 n) {
    a0->f4 = 0;
    a0->f0 = n;
    a0->f16 = 50.0f;
    a0->f8 = 0;
    a0->f12 = 0;
    a0->f20 = func_001050d8(n << 4);
    LList* l = &ys_path_buffer_list;
    if (l->tail == 0) {
        l->tail = a0;
        l->head = a0;
        a0->next = 0;
    } else {
        ((Lnk*)l->tail)->next = a0;
        a0->next = 0;
        l->tail = a0;
    }
}
}  // namespace n001b2308

// 001b2380 (from src/anon/batch_w46.cpp)
namespace n001b2380 {
struct Buf1b2 { u32 n; u32 f4; u32 f8; u32 fc; f32 f10; void* data; void* next; };
struct List1b2 { void* head; void* tail; };
extern List1b2 ys_path_buffer_list asm("ys_path_buffer_list");
void* func_001050d8(u32) asm("func_001050d8");
// Path buffer constructor: allocates room for `n` points and adds the buffer to the
// global list.
void path_buffer_ctor(Buf1b2* p, u32 n) asm("path_buffer_ctor");
void path_buffer_ctor(Buf1b2* p, u32 n) {
    p->f4 = 0;
    p->n = n;
    p->f10 = 50.0f;
    p->f8 = 0;
    p->fc = 0;
    p->data = func_001050d8(n << 4);
    if (!ys_path_buffer_list.tail) { ys_path_buffer_list.tail = p; ys_path_buffer_list.head = p; p->next = 0; }
    else { ((Buf1b2*)ys_path_buffer_list.tail)->next = p; p->next = 0; ys_path_buffer_list.tail = p; }
}
}  // namespace n001b2380

// 001b23f8 (gap, never written): D2 of the path buffer; frees the data and unlinks the node
// (D1 0x1b2488 calls the out-of-line list remove 0x3201e8 instead).
namespace n001b23f8 {
struct Nd { u32 f0, f4, f8, fc; f32 f10; void* data; Nd* next; };
struct Ls { Nd* head; Nd* tail; };
extern Ls ys_path_buffer_list asm("ys_path_buffer_list");
void func_00105110(void*) asm("func_00105110");
// Frees a path buffer node and unlinks it from the global path buffer list.
void func_001b23f8(Nd* p) asm("func_001b23f8");
void func_001b23f8(Nd* p) {
    func_00105110(p->data);
    Nd* prev;
    if (p == ys_path_buffer_list.head) {
        ys_path_buffer_list.head = p->next;
        prev = 0;
    } else {
        prev = ys_path_buffer_list.head;
        while (prev->next != p) prev = prev->next;
        prev->next = p->next;
    }
    if (p == ys_path_buffer_list.tail) ys_path_buffer_list.tail = prev;
    p->next = 0;
}
}  // namespace n001b23f8

// 001b2488 (from src/anon/batch_w13.cpp)
namespace n001b2488 {
void func_00105110(void*) asm("func_00105110");
void list_unlink_off24(void*, void*) asm("list_unlink_off24");
extern u8 ys_path_buffer_list asm("ys_path_buffer_list");
void path_buffer_free(u8* p) asm("path_buffer_free");
void path_buffer_free(u8* p) {
    func_00105110(((PathBufNode*)p)->buf);
    list_unlink_off24(&ys_path_buffer_list, p);
}
}  // namespace n001b2488

// 001b24c0 (from src/anon/misc_1.cpp)
namespace n001b24c0 {
void func_001b24c0(void* self) asm("_Z13func_001b24c0Pv");
void func_001b24c0(void* self) {}
}  // namespace n001b24c0

// 001b24c8 (from src/anon/batch_w55.cpp)
namespace n001b24c8 {
extern u8* ys_path_buffer_list asm("ys_path_buffer_list");
void path_buffer_free(u8*) asm("path_buffer_free");
void func_00105110(void*) asm("func_00105110");
// Frees every path buffer in the path buffer list.
void path_buffer_free_all(void) asm("path_buffer_free_all");
void path_buffer_free_all(void) {
    u8* n = ys_path_buffer_list;
    while (n) {
        u8* next = ((PathBufNode*)n)->next;
        if (n) {
            path_buffer_free(n);
            func_00105110(n);
        }
        n = next;
    }
}
}  // namespace n001b24c8

// 001b2520 (from src/anon/batch_w56.cpp)
namespace n001b2520 {
struct Ring { s32 cap; s32 count; s32 head; u32 pad[2]; u128* buf; };
// Pushes a point into a path ring buffer, wrapping around and counting up to the size.
void path_buffer_push(Ring* r, u128* v) asm("path_buffer_push");
void path_buffer_push(Ring* r, u128* v)
{
    u128* d = r->buf + r->head;
    if (d != v) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(v) : "$8", "memory");
    s32 n = r->head + 1;
    r->count = n < r->count ? r->count : n;
    r->head = n % r->cap;
}
}  // namespace n001b2520

// 001b2578 (from src/anon/batch_w68.cpp)
namespace n001b2578 {
struct Vec128 {
    u128 q;
    Vec128() {}
    Vec128(const Vec128& o) : q(o.q) {}
    Vec128& operator=(const Vec128& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
};
static inline void vsub3(void* out, const void* a, const void* b) {
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(out), "r"(a), "r"(b) : "memory");
}
static inline f32 vlen(const void* v) {
    f32 d;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2 $8, $vi22\n\tmtc1 $8, %0\n\t.set reorder"
        : "=f"(d) : "r"(v) : "$8", "memory");
    return d;
}
struct Path29 { u32 f0; s32 n; u32 f8; s32 idx; f32 radius; Vec128* pts; };
// Returns the next path point, moving on when close enough.
Vec128* path_next_waypoint(Path29* p, Vec128* pos) asm("path_next_waypoint");
Vec128* path_next_waypoint(Path29* p, Vec128* pos) {
    Vec128 e;
    Vec128 d;
    vsub3(&d, &p->pts[p->idx], pos);
    e = d;
    if (vlen(&e) <= p->radius) p->idx = (p->idx + 1) % p->n;
    return &p->pts[p->idx];
}
}  // namespace n001b2578

// 001b2618 (from src/anon/batch_w77.cpp)
namespace n001b2618 {
struct Pt { f32 x, y, z; };
struct Src { u16 f0; u16 n; u8 pad[4]; Pt p[1]; };
Src* YS__UNIT__GetPath(void) asm("YS__UNIT__GetPath");
u8* func_001050d8(s32) asm("func_001050d8");
void path_buffer_ctor(u8*, u16) asm("path_buffer_ctor");
void path_buffer_push(u8*, f32*) asm("path_buffer_push");
// Builds a path buffer from the unit path: allocates it and copies every point (w = 1).
u8* path_buffer_from_unit(void) asm("path_buffer_from_unit");
u8* path_buffer_from_unit(void)
{
    s32 i = 0;
    Src* s = YS__UNIT__GetPath();
    u8* o = func_001050d8(28);
    path_buffer_ctor(o, s->n);
    for (; i < s->n; i++) {
        f32 v[4];
        v[0] = s->p[i].x;
        v[1] = s->p[i].y;
        v[2] = s->p[i].z;
        v[3] = 1.0f;
        path_buffer_push(o, v);
    }
    return o;
}
u8* func_001050d8(s32) asm("func_001050d8");
}  // namespace n001b2618

// 001b26e0 (from src/anon/batch_w10.cpp)
namespace n001b26e0 {
struct L26e0 { u32 a, b; };
extern L26e0 ys_path_buffer_list asm("ys_path_buffer_list");
void YS__ITEMPIC__static_init_destruct(u32, u32, u32, u32) asm("_Z33YS__ITEMPIC__static_init_destructjjjj");
// Static setup for item pictures: clears the path buffer list.
void YS__ITEMPIC__static_init_destruct(u32 a, u32 b, u32, u32) asm("_Z33YS__ITEMPIC__static_init_destructjjjj");
void YS__ITEMPIC__static_init_destruct(u32 a, u32 b, u32, u32) {
    if (b == 0xffff && a == 1) {
        ys_path_buffer_list.b = 0;
        ys_path_buffer_list.a = 0;
    }
}
}  // namespace n001b26e0

// 001b2708 (from src/anon/tiny_wrappers_more.cpp)
namespace n001b2708 {
u32 YS__ITEMPIC__static_init_destruct(u32, u32, u32, u32) asm("_Z33YS__ITEMPIC__static_init_destructjjjj");
u32 YS__ITEMPIC__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__ITEMPIC__static_init");
u32 YS__ITEMPIC__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__ITEMPIC__static_init_destruct(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace n001b2708

