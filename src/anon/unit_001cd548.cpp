/*
 * System overview: the end of the PRIZE file (drops such as HP orbs, munny and items).
 * What it does in the game: the static constructor/destructor builds or clears the prize work
 *   object at start-up: the battle save data, Gummi battle data and edit-save members, then two
 *   0xffff-filled id structs.
 * Main functions: wt_001cd548 (the static init/teardown body) and its _GLOBAL__I_ / _GLOBAL__D_
 *   stubs.
 * Connections: the rest of the prize file is unit_001cc048.cpp, unit_001cc868.cpp and
 *   unit_001cd078.cpp; the work object itself stays data.
 */
#include "../common/types.h"

// PRIZE file tail (0x1cd548-0x1cd660): the static initialiser / teardown of the prize work object
// (0x1d499b0: member constructors, then the two 0xffff-filled id structs at 0x1d5a970/0x1d5a974)
// and its _GLOBAL__I_ / _GLOBAL__D_ stubs. The object stays data; the rest of the file is
// unit_001cc048.cpp, unit_001cc868.cpp and unit_001cd078.cpp.

struct G1cd548 { u8 pad0[12]; u8 a; u8 pad1[9456 - 13]; u8 b; u8 pad2[16364 - 9457]; u8 c;
    u8 pad3[16796 - 16365]; u8 d; u8 pad4[21920 - 16797]; u8 e; u8 pad5[0x100e0 - 21921]; u8 f; };
extern G1cd548 ys_continue_save_data;

extern "C" {
void clear_18x64_entries(void*);
void YS__SAVERAM_BATTLE__SAVERAM_BATTLE_C1(void*);
void init_18x4_entries(void*);
void clear_19_words(void*);
void Ts__EDITSAVE__ctor_b(void*);
void ryj__SAVERAM_GUMIBATTLE__SAVERAM_GUMIBATTLE(void*);
void f_002e77a0(void*) asm("_Z13func_002e77a0Pv");
// Static constructor/destructor of the prize file: builds or clears the battle save
// data, Gummi battle data and edit-save objects.
void wt_001cd548(u32 init, u32 prio, u32, u32) asm("_Z35unit_001cd548__static_init_destructjjjj");
void wt_001cd548(u32 init, u32 prio, u32, u32)
{
    if (prio == 0xffff && init == 1) {
        /* member constructors */
        G1cd548* g = &ys_continue_save_data;
        clear_18x64_entries(&g->a);
        YS__SAVERAM_BATTLE__SAVERAM_BATTLE_C1(&g->b);
        init_18x4_entries(&g->c);
        clear_19_words(&g->d);
        Ts__EDITSAVE__ctor_b(&g->e);
        ryj__SAVERAM_GUMIBATTLE__SAVERAM_GUMIBATTLE(&g->f);
        /* the two id structs' ctors fill a, b, c with 0xffff (prio); the store
           order (c, c, a, a, b, b) needs hand-written instructions */
        u32 t4, t5, t6, t7;
        asm volatile("lui %2,%%hi(ys_continue_point)\n\t"
                     "lui %3,%%hi(D_01d5a974)\n\t"
                     "addiu %1,%2,%%lo(ys_continue_point)\n\t"
                     "addiu %0,%3,%%lo(D_01d5a974)\n\t"
                     "sb %4,2(%1)\n\t"
                     "sh %4,4(%0)\n\t"
                     "sh %4,%%lo(D_01d5a974)(%3)\n\t"
                     "sb %4,%%lo(ys_continue_point)(%2)\n\t"
                     "sb %4,1(%1)\n\t"
                     "sh %4,2(%0)"
                     : "=&r"(t4), "=&r"(t5), "=&r"(t6), "=&r"(t7) : "r"(prio) : "memory");
    }
    struct NoTail { ~NoTail() {} } nt;
    if (prio == 0xffff && init == 0) {
        G1cd548* g = &ys_continue_save_data;
        f_002e77a0(&g->e);
    }
}

// 0x1cd620: the _GLOBAL__I_ stub.
u32 func_001cd548_u(u32, u32, u32, u32) asm("_Z35unit_001cd548__static_init_destructjjjj");
u32 unit_001cd548__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_001cd548_u(0x00000001u, 0x0000ffffu, a2, a3);
}

// 0x1cd640 (not in the layout): the _GLOBAL__D_ stub.
u32 func_001cd640(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_001cd548_u(0x00000000u, 0x0000ffffu, a2, a3);
}
}
