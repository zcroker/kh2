/*
 * System overview: the system save data on the memory card (Tz::McSys).
 * What it does in the game: keeps a 1 KB system data block next to the saves; it records whether
 *   the game was cleared, updates its header and fills its tail with random words (probably padding
 *   or a check value), and builds a new system save when none exists.
 * Main functions: the Tz::McSys constructors and destructor, InitKH2_2, Update, SetGameClear,
 *   isGameClearKH2, randomize_tail.
 * Connections: SysDataKH2, SysDataCOM, save_header_kh2s_update and the memory card code.
 */
// Linked unit 0x00241f98-0x002422b8 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../tozawa/munny.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../tozawa/config.hpp"
#include "../tozawa/sub_menu.hpp"
#include "../tozawa/smenu_he.hpp"
#include "../tozawa/smenu_heco.hpp"

// Tz::McSys head: the word at +4 is the SysDataKH2 save data handle passed to SysDataKH2__* / save_header_kh2s_*.
struct TzMcSysKH2 {
    u32 field_0;      // 0x0
    u32 sys_data;     // 0x4 SysDataKH2 handle
};
typedef char check_TzMcSysKH2_sys_data[((u32)&((TzMcSysKH2*)0)->sys_data == 4) ? 1 : -1];

// 00241f98 (was unwritten gap: C2 twin of 0x241fd0)
// shared by the functions below (was copied into each namespace)
struct W1587_S;
struct W1587_S { u32 a; u8* b; };

namespace n00241f98 {
void Tz__McSys__randomize_buffer(void*) asm("Tz__McSys__randomize_buffer");
u8* func_001063f0_n(u32 size, u32 heap) asm("func_001063f0");
// Memory card system constructor (second copy): stores the heap, allocates a 1 KB buffer and randomises it.
void func_00241f98(W1587_S* p, u32 a1) asm("func_00241f98");
void func_00241f98(W1587_S* p, u32 a1) {
    p->a = a1;
    p->b = func_001063f0_n(0x400, a1);  /* a1 is also the heap for the buffer */
    Tz__McSys__randomize_buffer(p);
}
}  // namespace n00241f98

// 00241fd0 (was src/anon/batch_w1587.cpp)
namespace n00241fd0 {
// 0x0027c4d8: definition moved into src/anon/unit_0027a6d8.cpp

void Tz__McSys__randomize_buffer(void*) asm("Tz__McSys__randomize_buffer");
u8* func_001063f0_n(u32 size, u32 heap) asm("func_001063f0");
// Memory card system constructor: stores the heap, allocates a 1 KB buffer and randomises it.
/*TARGET 00241fd0*/
void Tz__McSys__McSys(W1587_S* p, u32 a1) asm("Tz__McSys__McSys");
void Tz__McSys__McSys(W1587_S* p, u32 a1) {
    p->a = a1;
    p->b = func_001063f0_n(0x400, a1);  /* a1 is also the heap for the buffer */
    Tz__McSys__randomize_buffer(p);
}
}  // namespace n00241fd0

// 00242008 (was unwritten gap: twin of 0x242048)
namespace n00242008 {
void func_00106450(void*) asm("func_00106450");
struct Q { u32 a; void* p; };
// Frees a buffer and clears its fields.
void func_00242008(Q* q) asm("func_00242008");
void func_00242008(Q* q) {
    void* p = q->p;
    if (p) {
        func_00106450(p);
        q->p = 0;
    }
    q->a = 0;
}
}  // namespace n00242008

// 00242048 (was src/anon/tiny_auto80_queue.cpp)
namespace n00242048 {
u32 func_00106450(...) asm("func_00106450");
// Memory card system destructor: frees its work data.
/*TARGET 00242048*/
void Tz__McSys__dtor(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z15Tz__McSys__dtorjjjjjjjj");
void Tz__McSys__dtor(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15, r16;
    r16 = r4;
    r15 = *(u32*)((u32)r4 + (s32)(4));
    r4 = r15;
    if (r15 != 0u) {
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106450)(r4, r5, r6, r7, r8, r9, r10, r11);
        *(u32*)((u32)r16 + (s32)(4)) = 0u;
    }
    *(u32*)((u32)r16 + (s32)(0)) = 0u;
}
}  // namespace n00242048

// 00242088 (was src/anon/batch_w30.cpp)
namespace n00242088 {
u32 kn__vrand(s32) asm("kn__vrand");
/*TARGET 00242088*/
// 0022af48: moved to src/sasa/musical_input.cpp (linked unit)

void Tz__McSys__randomize_buffer(u8* p) asm("Tz__McSys__randomize_buffer");
// 0022af48: moved to src/sasa/musical_input.cpp (linked unit)

void Tz__McSys__randomize_buffer(u8* p) {
    u32* d = *(u32**)(p + 4);
    s32 i;
    for (i = 255; i >= 0; i--) {
        *d++ = kn__vrand(-1);
    }
}
}  // namespace n00242088

// 002420d0 (was src/anon/misc_2.cpp)
namespace n002420d0 {
/*TARGET 002420d0*/
s32 Tz__McSys__InitKH2(void* self) asm("_Z18Tz__McSys__InitKH2Pv");
s32 Tz__McSys__InitKH2(void* self) { return (s32)((TzMcSysKH2*)self)->sys_data; }
}  // namespace n002420d0

// 002420d8 (was src/anon/tiny_auto80_queue.cpp)
namespace n002420d8 {
extern u32 D_0035ecb8 asm("D_0035ecb8");
// Sets or clears the "game cleared" flag in the memory card system data.
/*TARGET 002420d8*/
void Tz__McSys__SetGameClear(u32 a0, u32 a1) asm("_Z23Tz__McSys__SetGameClearjj");
void Tz__McSys__SetGameClear(u32 a0, u32 a1) {
    (void)a0;
    a1 &= 0xFF;
    if (a1 != 0) {
        u32 t7 = D_0035ecb8;
        t7 |= 1;
        D_0035ecb8 = t7;
        return;
    }
    u32 t6 = D_0035ecb8;
    t6 &= (u32)-2;
    D_0035ecb8 = t6;
}
}  // namespace n002420d8

// 00242110 (was src/anon/auto80_199_queue.cpp)
namespace n00242110 {
// Memory card system data update: updates the header, random tail and the game clear
// flag.
/*TARGET 00242110*/
void Tz__McSys__Update(u32 a0) asm("_Z17Tz__McSys__Updatej");
void Tz__McSys__Update(u32 a0) {
    u32 s18 = Tz__McSys__isGameClearKH2(a0);
    u32 sys_data = ((TzMcSysKH2*)a0)->sys_data;
    save_header_kh2s_update(sys_data);
    Tz__McSys__randomize_tail(a0);
    if (s18 != 0) {
        SysDataKH2__SetGameClear(sys_data);
    }
}
}  // namespace n00242110

// 00242180 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00242180 {
u32 SysDataKH2__isValidHeader(u32, u32, u32, u32) asm("_Z25SysDataKH2__isValidHeaderjjjj");
/*TARGET 00242180*/
u32 Tz__McSys__isEnableDataKH2(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26Tz__McSys__isEnableDataKH2jjjj");
u32 Tz__McSys__isEnableDataKH2(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r4 = *(u32*)((u32)r4 + (s32)(4));
    u32 (*fp_call4_002ef9e0)(u32, u32, u32, u32) = SysDataKH2__isValidHeader;
    r2 = fp_call4_002ef9e0(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00242180

// 002421a0 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n002421a0 {
u32 SysDataCOM__isValidHeader(u32, u32, u32, u32) asm("_Z25SysDataCOM__isValidHeaderjjjj");
/*TARGET 002421a0*/
u32 mcsys_is_valid_header(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21mcsys_is_valid_headerjjjj");
u32 mcsys_is_valid_header(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r4 = *(u32*)((u32)r4 + (s32)(4));
    u32 (*fp_call4_002efc10)(u32, u32, u32, u32) = SysDataCOM__isValidHeader;
    r2 = fp_call4_002efc10(r4, r5, r6, r7);
    return r2;
}
}  // namespace n002421a0

// 002421c0 (was src/anon/batch_w17.cpp)
namespace n002421c0 {
void Tz__McSys__randomize_buffer(void*) asm("Tz__McSys__randomize_buffer");
void SysDataKH2__Init(u32) asm("SysDataKH2__Init");
// Fills a new KH2 system save: randomises its buffer and writes a new header.
/*TARGET 002421c0*/
void Tz__McSys__InitKH2_2(u8* p) asm("Tz__McSys__InitKH2_2");
void Tz__McSys__InitKH2_2(u8* p) {
    u32 s = ((TzMcSysKH2*)p)->sys_data;
    Tz__McSys__randomize_buffer(p);
    SysDataKH2__Init(s);
}
}  // namespace n002421c0

// 002421e8 (was src/anon/batch_w65.cpp)
namespace n002421e8 {
u32 SysDataKH2__isGameClear(u32) asm("SysDataKH2__isGameClear");
extern volatile u32 D_0035ecb8 asm("D_0035ecb8");
// Returns 1 when the KH2 system save says the game was cleared, or a debug flag is set.
/*TARGET 002421e8*/
s32 Tz__McSys__isGameClearKH2(u8* p) asm("Tz__McSys__isGameClearKH2");
s32 Tz__McSys__isGameClearKH2(u8* p) {
    s32 r = 0;
    if (SysDataKH2__isGameClear(((TzMcSysKH2*)p)->sys_data) || (u8)(D_0035ecb8 & 1)) r = 1;
    return r;
}
}  // namespace n002421e8

// 00242238 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00242238 {
u32 sysdata_com_header_flags_set(u32, u32, u32, u32) asm("_Z28sysdata_com_header_flags_setjjjj");
/*TARGET 00242238*/
u32 func_00242238(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00242238jjjj");
u32 func_00242238(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r4 = *(u32*)((u32)r4 + (s32)(4));
    u32 (*fp_call4_002efc70)(u32, u32, u32, u32) = sysdata_com_header_flags_set;
    r2 = fp_call4_002efc70(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00242238

// 00242258 (was src/anon/tiny_auto80_queue.cpp)
namespace n00242258 {
u32 kn__vrand(...) asm("kn__vrand");
// Memory card system data: fills 99 words of the tail with random values (probably
// padding or a checksum seed).
/*TARGET 00242258*/
void Tz__McSys__randomize_tail(u32 a0) asm("_Z25Tz__McSys__randomize_tailj");
void Tz__McSys__randomize_tail(u32 a0) {
    s32 s1 = 98;
    u32 sys_data = ((TzMcSysKH2*)a0)->sys_data;
    u32 s0 = sys_data + 628;
    do {
        *(u32*)s0 = kn__vrand((u32)-1);
        s1 -= 1;
        s0 += 4;
    } while (s1 >= 0);
}
}  // namespace n00242258

// 002422a0 (was src/anon/tiny_wrappers_more.cpp)
namespace n002422a0 {
u32 save_header_kh2s_merge_words(u32, u32, u32, u32) asm("_Z28save_header_kh2s_merge_wordsjjjj");
/*TARGET 002422a0*/
u32 obj_save_header_merge_words(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27obj_save_header_merge_wordsjjjj");
u32 obj_save_header_merge_words(u32 a0, u32 a1, u32 a2, u32 a3) {
    return save_header_kh2s_merge_words(((u32)(*(u32*)((u32)(a0) + 4u))), a1, a2, a3);
}
}  // namespace n002422a0

