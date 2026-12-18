/*
 * System overview: effect fog settings, the scratchpad packet stack and host file helpers.
 * What it does in the game: resets the particle fog table and colour and sets the fog colour, range
 *   and clamp; packets are built in a stack allocator that frees only its top block (and crashes on
 *   purpose otherwise); debug helpers read a whole host file or get its size.
 * Main functions: ppp_fog_set_color, ppp_fog_set_range, ppp_fog_set_clamp, spr_alloc,
 *   spr_alloc_reset, spr_free, host_file_read_all.
 * Globals: ppp_work_stack, ppp_work_stack_depth.
 */
// Linked unit 0x0020e960-0x0020edd0: fog reset, fog/colour setters, packet stack allocator, file size helpers (.rodata 0x3707b0).
#include "../common/types.h"
typedef unsigned int u128 __attribute__((mode(TI)));
typedef unsigned int w3728_u128 __attribute__((mode(TI)));
#include "tiny_auto80_solver_structs.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"

// 0020e960 (was whole asm, src/anon/asm_0020e960.s)
namespace n0020e960 {
// Fog table: sixteen separately named floats (fog a/b, max, min, ...). Named fields, not an array: with f32 m[16]
// the m[0] store counts as overlapping its neighbour m[1] and is scheduled one slot early.
struct FogTable { f32 f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12, f13, f14, f15; };
extern FogTable ppp_fog_params asm("ppp_fog_params");
extern u8 ppp_fog_color[3] asm("ppp_fog_color");
/*TARGET 0020e960*/
// Resets the fog table and the fog colour (grey 0x80). The colour is one chained assignment at the end
// (it stores [2] first and [0] last) and f5 is written before f4: both orders show in the retail schedule.
void u_call0_0020e960(void) asm("_Z16u_call0_0020e960v");
void u_call0_0020e960(void) {
    f32 z = 0.0f;
    ppp_fog_params.f0 = z;
    ppp_fog_params.f1 = z;
    ppp_fog_params.f2 = 255.0f;
    ppp_fog_params.f3 = z;
    ppp_fog_params.f5 = z;
    ppp_fog_params.f4 = z;
    ppp_fog_params.f6 = 255.0f;
    ppp_fog_params.f7 = 255.0f;
    ppp_fog_params.f8 = 0.79999995f;
    ppp_fog_params.f9 = -32.0f;
    ppp_fog_params.f10 = 128.0f;
    ppp_fog_params.f11 = z;
    ppp_fog_params.f12 = z;
    ppp_fog_params.f13 = 128.0f;
    ppp_fog_params.f14 = 128.0f;
    ppp_fog_params.f15 = z;
    ppp_fog_color[0] = ppp_fog_color[1] = ppp_fog_color[2] = 0x80;
}
}  // namespace n0020e960

// 0020e9f8 (was src/anon/batch_w211.cpp)
namespace n0020e9f8 {
struct W211Q { f32 a; f32 b; };
extern W211Q ppp_fog_params asm("ppp_fog_params");
// 0x001e1df8: definition moved into src/anon/unit_001e0cb8.cpp

void ppp_fog_set_range(f32 a, f32 b) asm("_Z17ppp_fog_set_rangejjjj");
/*TARGET 0020e9f8*/
void ppp_fog_set_range(f32 a, f32 b) asm("_Z17ppp_fog_set_rangejjjj");
void ppp_fog_set_range(f32 a, f32 b) {
    f32 x = b * 255.0f;
    b = b - a;
    ppp_fog_params.a = -255.0f / b;
    ppp_fog_params.b = x / b;
}
}  // namespace n0020e9f8

// 0020ea48 (was src/anon/batch_w5.cpp)
namespace n0020ea48 {
extern u8 ppp_fog_color[3] asm("ppp_fog_color");
// Sets the particle fog color.
/*TARGET 0020ea48*/
void ppp_fog_set_color(u8 a, u8 b, u8 c) asm("ppp_fog_set_color");
void ppp_fog_set_color(u8 a, u8 b, u8 c) {
    ppp_fog_color[0] = a;
    ppp_fog_color[1] = b;
    ppp_fog_color[2] = c;
}
}  // namespace n0020ea48

// 0020ea70 (was src/anon/batch_w8.cpp)
namespace n0020ea70 {
// Store two byte arguments as floats into ppp_fog_params (+8, +12).
struct S359110 { u32 pad[2]; f32 x; f32 y; };
extern S359110 ppp_fog_params asm("ppp_fog_params");
// Sets the particle fog clamp values.
/*TARGET 0020ea70*/
void ppp_fog_set_clamp(u32 a0, u32 a1, u32, u32) asm("_Z17ppp_fog_set_clampjjjj");
void ppp_fog_set_clamp(u32 a0, u32 a1, u32, u32) {
    u8 y = a0;
    u8 x = a1;
    ppp_fog_params.x = x;
    ppp_fog_params.y = y;
}
}  // namespace n0020ea70

// 0020eaa0 (was gap)
namespace n0020eaa0 {
void func_0020eaa0(void) asm("func_0020eaa0");
void func_0020eaa0(void) {}
}  // namespace n0020eaa0

// 0020eaa8 (was gap)
namespace n0020eaa8 {
void func_0020eaa8(void) asm("func_0020eaa8");
void func_0020eaa8(void) {}
}  // namespace n0020eaa8

// 0020eab0 (was gap)
namespace n0020eab0 {
void func_0020eab0(void) asm("func_0020eab0");
void func_0020eab0(void) {}
}  // namespace n0020eab0

// 0020eab8 (was gap)
namespace n0020eab8 {
void func_0020eab8(void) asm("func_0020eab8");
void func_0020eab8(void) {}
}  // namespace n0020eab8

// 0020eac0 (was src/anon/batch_w9.cpp)
namespace n0020eac0 {
extern u32 ppp_work_stack_high asm("ppp_work_stack_high");
extern u32 ppp_work_stack asm("ppp_work_stack");
extern u32 ppp_work_stack_high_depth asm("ppp_work_stack_high_depth");
extern u32 ppp_work_stack_depth asm("ppp_work_stack_depth");
// Resets the scratchpad work stack allocator.
/*TARGET 0020eac0*/
void spr_alloc_reset(void) asm("spr_alloc_reset");
void spr_alloc_reset(void) {
    ppp_work_stack = 0x70000000;
    ppp_work_stack_high = 0x70004000;
    ppp_work_stack_depth = 0;
    ppp_work_stack_high_depth = 0;
}
}  // namespace n0020eac0

// 0020eaf0 (was gap)
namespace n0020eaf0 {
void func_0020eaf0(void) asm("func_0020eaf0");
void func_0020eaf0(void) {}
}  // namespace n0020eaf0

// 0020eaf8 (was src/anon/batch_w40.cpp)
namespace n0020eaf8 {
extern s32 ppp_work_stack_depth asm("ppp_work_stack_depth");
extern s32 ppp_work_stack[] asm("ppp_work_stack");
extern s32 ppp_work_stack_high_depth asm("ppp_work_stack_high_depth");
extern s32 ppp_work_stack_high[] asm("ppp_work_stack_high");
/*TARGET 0020eaf8*/
// Stack allocator push: returns the current top and records top + size.
s32 spr_alloc(s32 size) asm("spr_alloc");
// Stack allocator push: returns the current top and records top + size.
s32 spr_alloc(s32 size) {
    s32 i = ppp_work_stack_depth;
    if (i < 31) {
        s32 cur = ppp_work_stack[i];
        s32 end = cur + size;
        if (!(ppp_work_stack_high[ppp_work_stack_high_depth] < end)) {
            ppp_work_stack_depth = ++i;
            ppp_work_stack[i] = end;
            return cur;
        }
    }
    *(s32*)0 = 0;
    return 0;
}
}  // namespace n0020eaf8

// 0020eb70 (was gap)
namespace n0020eb70 {
extern s32 ppp_work_stack[] asm("ppp_work_stack");
extern s32 ppp_work_stack_high_depth asm("ppp_work_stack_high_depth");
extern s32 ppp_work_stack_high[] asm("ppp_work_stack_high");
// Stack allocator push from the top end: returns top - size and records the old top.
s32 func_0020eb70(s32 size) asm("func_0020eb70");
s32 func_0020eb70(s32 size) {
    s32 i = ppp_work_stack_high_depth;
    if (i < 31) {
        s32 cur = ppp_work_stack_high[i];
        s32 p = cur - size;
        if (!(p < ppp_work_stack[i])) {
            ppp_work_stack_high_depth = ++i;
            ppp_work_stack_high[i] = cur;
            return p;
        }
    }
    *(s32*)0 = 0;
    return 0;
}
}  // namespace n0020eb70

// 0020ebd8 (was src/anon/batch_w23.cpp)
namespace n0020ebd8 {
// 0x001d9c68: definition moved into src/anon/unit_001d7458.cpp

extern s32 ppp_work_stack_depth asm("ppp_work_stack_depth");
extern s32 ppp_work_stack[] asm("ppp_work_stack");
// Frees the top block of the packet work stack; freeing anything else crashes on
// purpose.
/*TARGET 0020ebd8*/
void spr_free(s32 v) asm("spr_free");
void spr_free(s32 v) {
    s32 n = ppp_work_stack_depth;
    if (n > 0 && ppp_work_stack[n] - ppp_work_stack[n - 1] == v) {
        ppp_work_stack_depth = n - 1;
        return;
    }
    *(u32*)0 = 0;
}
}  // namespace n0020ebd8

// 0020ec18 (was gap)
namespace n0020ec18 {
extern s32 ppp_work_stack_high_depth asm("ppp_work_stack_high_depth");
extern s32 ppp_work_stack_high[] asm("ppp_work_stack_high");
// Pops the last allocation of the packet stack allocator when its size is `v`; crashes
// on purpose otherwise.
void func_0020ec18(s32 v) asm("func_0020ec18");
void func_0020ec18(s32 v) {
    s32 n = ppp_work_stack_high_depth;
    if (n > 0) {
        s32 b = ppp_work_stack_high[n];
        s32 a = ppp_work_stack_high[n - 1];
        if (a - b == v) {
            ppp_work_stack_high_depth = n - 1;
            return;
        }
    }
    *(u32*)0 = 0;
}
}  // namespace n0020ec18

// 0020ec58 (was gap)
namespace n0020ec58 {
extern u8 ppp_work_stack[] asm("ppp_work_stack");
extern s32 ppp_work_stack_high_depth asm("ppp_work_stack_high_depth");
extern s32 ppp_work_stack_high[] asm("ppp_work_stack_high");
s32 func_0020ec58(s32 size) asm("func_0020ec58");
s32 func_0020ec58(s32 size) {
    return (ppp_work_stack_high[ppp_work_stack_high_depth + 1] < (s32)(ppp_work_stack + size)) ? -1 : 0;
}
}  // namespace n0020ec58

// 0020ec90 (was gap)
namespace n0020ec90 {
extern s32 ppp_work_stack_depth asm("ppp_work_stack_depth");
extern s32 ppp_work_stack[] asm("ppp_work_stack");
extern u8 ppp_work_stack_high[] asm("ppp_work_stack_high");
s32 func_0020ec90(s32 size) asm("func_0020ec90");
s32 func_0020ec90(s32 size) {
    return ((s32)(ppp_work_stack_high - size) < ppp_work_stack[ppp_work_stack_depth + 1]) ? -1 : 0;
}
}  // namespace n0020ec90

// 0020ecc8 (was src/anon/auto80_199_queue.cpp)
namespace n0020ecc8 {
// Debug host file read: opens file `path`, reads it all into `a1` and returns its size
// (0 if the read was short). Crashes on purpose if the file cannot be opened.
/*TARGET 0020ecc8*/
u32 host_file_read_all(u32 path, u32 a1) asm("_Z18host_file_read_alljj");
u32 host_file_read_all(u32 path, u32 a1) {
    u32 s18 = a1;
    s32 fd = sceOpen(path, 1);
    if (fd < 0) {
        *(u32*)0 = 0;
        return 0;
    }

    s32 result = sceLseek(fd, 0, 2);
    sceLseek(fd, 0, 0);

    s32 t = sceRead(fd, s18, result);
    if ((result ^ t) != 0) {
        result = 0;
    }

    sceClose(fd);
    func_003058a0(0);
    return (u32)result;
}
}  // namespace n0020ecc8

// 0020ed68 (was gap)
namespace n0020ed68 {
// Size of a file (0 and a crash store when it does not open).
s32 func_0020ed68(u32 name) asm("func_0020ed68");
s32 func_0020ed68(u32 name) {
    s32 fd = sceOpen(name, 1);
    if (fd < 0) {
        *(u32*)0 = 0;
        return 0;
    }
    s32 n = sceLseek(fd, 0, 2);
    sceClose(fd);
    return n;
}
}  // namespace n0020ed68

