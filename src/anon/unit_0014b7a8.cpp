/*
 * System overview: constructors of a rectangle sprite, a basic 2D drawing object.
 * What it does in the game: creates the sprite's GS drawing packet and sets its vtable, packet
 *   header fields and default values; used by menus and other 2D screens.
 * Main functions: rect_sprite_ctor and rect_sprite_ctor_base.
 * Connections: the 2D object library (dk::RectBase and dk::Sprite).
 */
// Linked unit 0x0014b7a8-0x0014b838 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include <stdarg.h>
typedef unsigned int u128 __attribute__((mode(TI)));
typedef unsigned int W1820u128 __attribute__((mode(TI)));
#include "../tozawa/menu_sound.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../harata/libdk/timer.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../harata/libdk/clock.hpp"

// 0014b7a8 (was src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n0014b7a8 {
u32 dk__RectBase__createPacket(u32, u32, u32, u32) asm("_Z26dk__RectBase__createPacketjjjj");
extern u8 D_00349dc0 asm("D_00349dc0");
// Rectangle sprite constructor: creates the GS packet and sets the vtable and packet
// header fields.
/*TARGET 0014b7a8*/
u32 rect_sprite_ctor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z16rect_sprite_ctorjjjj");
u32 rect_sprite_ctor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, result = 0u, r13 = 0u, r14 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    result = dk__RectBase__createPacket(r4, r5, r6, r7);
    r15 = (u32)&D_00349dc0;
    r13 = (u32)((s32)r16 + (256));
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    r14 = (u32)((s32)r16 + (32));
    r15 = (u32)((s32)0u + (13));
    *(u32*)((u32)r13 + (s32)(4)) = r14;
    *(u16*)((u32)r16 + (s32)(256)) = (u16)r15;
    *(u8*)((u32)r13 + (s32)(3)) = (u8)0u;
    return result;
}
}  // namespace n0014b7a8

// 0014b7f0 (was src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n0014b7f0 {
u32 dk__RectBase__createPacket(u32, u32, u32, u32) asm("_Z26dk__RectBase__createPacketjjjj");
extern u8 D_00349dc0 asm("D_00349dc0");
// Rectangle sprite base constructor: creates its packet and sets its vtable and
// defaults.
/*TARGET 0014b7f0*/
u32 rect_sprite_ctor_base(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21rect_sprite_ctor_basejjjj");
u32 rect_sprite_ctor_base(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, result = 0u, r13 = 0u, r14 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    result = dk__RectBase__createPacket(r4, r5, r6, r7);
    r15 = (u32)&D_00349dc0;
    r13 = (u32)((s32)r16 + (256));
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    r14 = (u32)((s32)r16 + (32));
    r15 = (u32)((s32)0u + (13));
    *(u32*)((u32)r13 + (s32)(4)) = r14;
    *(u16*)((u32)r16 + (s32)(256)) = (u16)r15;
    *(u8*)((u32)r13 + (s32)(3)) = (u8)0u;
    return result;
}
}  // namespace n0014b7f0

