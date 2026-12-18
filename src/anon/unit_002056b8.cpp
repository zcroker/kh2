/*
 * System overview: start and end of the RyjMegaBirth particle program (ryj effects).
 * What it does in the game: the init resets the part's matrix, counters and the shared matrix;
 *   pppRyjMegaBirthDes frees the effect's buffers when it ends.
 * Main functions: func_002056b8 (init), pppRyjMegaBirthDes (teardown).
 * Connections: the emit steps in unit_0020a510.cpp and unit_0020bdb0.cpp; the work area sits at obj
 *   + PppCmd::offs[2] + 0xa0.
 */
// Linked unit 0x002056b8-0x00205798 (one namespace per old matched source; class methods in their own namespace).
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
#include "unit_001fb350_obj.h"   // PppCmd (offs[] = work area offsets)

// Work area of the RyjMegaBirth program (at obj + PppCmd::offs[2] + 0xa0).
typedef unsigned int u128g __attribute__((mode(TI)));
struct EmG { f32 m[4][4]; u128g v; u8* parts; u8* p84; u8* p88; s32 count; u16 h96; u16 h98; };
typedef char check_EmG_parts[(offsetof(EmG, parts) == 80) ? 1 : -1];
typedef char check_EmG_p88[(offsetof(EmG, p88) == 88) ? 1 : -1];

// 002056b8 (was gap, written for the unit)
namespace n002056b8 {
extern f32 D_01da8b50[4][4] asm("D_01da8b50");
void sceVu0UnitMatrix(f32 (*)[4]) asm("sceVu0UnitMatrix");
// Effect program init: resets the part's matrix, counters and the shared matrix.
void func_002056b8(u8* base, PppCmd* c) asm("func_002056b8");
void func_002056b8(u8* base, PppCmd* c) {
    EmG* e = (EmG*)(base + c->offs[2] + 160);
    sceVu0UnitMatrix(e->m);
    e->v = 0;
    e->parts = 0;
    e->p84 = 0;
    e->p88 = 0;
    e->count = 0;
    e->h96 = 0;
    e->h98 = 0;
    void (*f)(f32 (*)[4]) = sceVu0UnitMatrix;
    f(D_01da8b50);
}
}  // namespace n002056b8

// 00205718 (was src/anon/batch_w61.cpp)
namespace n00205718 {
void pppFree(u32, u32) asm("pppFree");
extern u32 ppp_data_header asm("ppp_data_header");
// Particle teardown: frees the megabirth effect's buffers.
/*TARGET 00205718*/
void pppRyjMegaBirthDes(u8* a0, PppCmd* a1) asm("pppRyjMegaBirthDes");
void pppRyjMegaBirthDes(u8* a0, PppCmd* a1) {
    EmG* s = (EmG*)(a0 + (u32)a1->offs[2] + 160);
    if (s->parts) { pppFree(ppp_data_header, (u32)s->parts); s->parts = 0; }
    if (s->p84) { pppFree(ppp_data_header, (u32)s->p84); s->p84 = 0; }
    if (s->p88) { pppFree(ppp_data_header, (u32)s->p88); s->p88 = 0; }
}
}  // namespace n00205718

