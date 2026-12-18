/*
 * System overview: constructors of ryj::PAX::MANAGER, the object that drives one particle (PAX)
 *   effect for its owner.
 * What it does in the game: stores the owner object, the effect info and the scale, and sets up a
 *   reference position when the info asks for it.
 * Main functions: ryj__PAX__MANAGER__MANAGER_base and ryj__PAX__MANAGER__MANAGER (two identical
 *   bodies, the base and complete constructors).
 * Connections: the ryj effect library (ryj::EFFECT, PAX particle files) and the owning game object.
 */
// Linked unit 0x001de9a8-0x001deb58 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"

// 001de9a8 (was src/anon/batch_owner1021_gnsa_nogcse.cpp)
// shared by the functions below (was copied into each namespace)
struct Bits;
// 001de9a8 and 001dea80: two identical bodies, built with -g -fno-strict-aliasing -fno-gcse.
struct Bits { u32 b0:1; u32 p1:15; u32 b16:1; u32 b17:1; u32 rest:14; };

namespace n001de9a8 {
struct Info { u32 pad[4]; union { u32 w; s32 sw; Bits f; } fl; };
struct Obj { u8 pad[0x40]; s32 m40; Info* m44; s32 m48; s32 m4c; f32 m50; s32 m54; s32 m58; s32 m5c; };
s32 pax_heap_alloc_2(s32) asm("pax_heap_alloc_2");
void pax_ref_pos_init_nop(s32) asm("pax_ref_pos_init_nop");
void ryj__EFFECT__set_reference_pos(s32, s32, s32) asm("ryj__EFFECT__set_reference_pos");
// Particle effect manager base constructor: stores its owner, info and scale, and sets
// up the reference position when the info asks for it.
/*TARGET 001de9a8*/
void ryj__PAX__MANAGER__MANAGER_base(Obj* o, s32 a1, Info* a2, s32 a3, f32 f) asm("ryj__PAX__MANAGER__MANAGER_base");
void ryj__PAX__MANAGER__MANAGER_base(Obj* o, s32 a1, Info* a2, s32 a3, f32 f) {
    o->m40 = a1; o->m44 = a2; o->m48 = a3; o->m50 = f; o->m4c = 0; o->m54 = -1; o->m58 = 0; o->m5c = 0;
    if ((u8)a2->fl.f.b0) o->m5c = 1;
    if (a2->fl.w & 0x20000) o->m5c |= 2;
    if (a2->fl.w & 0x10000) {
        s32 p = pax_heap_alloc_2(0x40);
        pax_ref_pos_init_nop(p);
        o->m58 = p;
        ryj__EFFECT__set_reference_pos(o->m40, p + 0x20, 2);
        o->m5c |= 4;
    }
}
}  // namespace n001de9a8

// 001dea80 (was src/anon/batch_owner1021_gnsa_nogcse.cpp)
namespace n001dea80 {
struct Info { u32 pad[4]; union { u32 w; s32 sw; Bits f; } fl; };
struct Obj { u8 pad[0x40]; s32 m40; Info* m44; s32 m48; s32 m4c; f32 m50; s32 m54; s32 m58; s32 m5c; };
s32 pax_heap_alloc_2(s32) asm("pax_heap_alloc_2");
void pax_ref_pos_init_nop(s32) asm("pax_ref_pos_init_nop");
void ryj__EFFECT__set_reference_pos(s32, s32, s32) asm("ryj__EFFECT__set_reference_pos");
// Particle effect manager constructor: stores its owner, info and scale, and sets up the
// reference position when the info asks for it.
/*TARGET 001dea80*/
void ryj__PAX__MANAGER__MANAGER(Obj* o, s32 a1, Info* a2, s32 a3, f32 f) asm("ryj__PAX__MANAGER__MANAGER");
void ryj__PAX__MANAGER__MANAGER(Obj* o, s32 a1, Info* a2, s32 a3, f32 f) {
    o->m40 = a1; o->m44 = a2; o->m48 = a3; o->m50 = f; o->m4c = 0; o->m54 = -1; o->m58 = 0; o->m5c = 0;
    if ((u8)a2->fl.f.b0) o->m5c = 1;
    if (a2->fl.w & 0x20000) o->m5c |= 2;
    if (a2->fl.w & 0x10000) {
        s32 p = pax_heap_alloc_2(0x40);
        pax_ref_pos_init_nop(p);
        o->m58 = p;
        ryj__EFFECT__set_reference_pos(o->m40, p + 0x20, 2);
        o->m5c |= 4;
    }
}
}  // namespace n001dea80

