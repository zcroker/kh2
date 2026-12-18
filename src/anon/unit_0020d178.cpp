/*
 * System overview: small particle programs of the ryj effect system.
 * What it does in the game: pppSnoScaleAllCon probably applies a scale to all of an effect's parts;
 *   two helpers clear the program's work area when a part starts.
 * Connections: the other ppp particle programs (for example unit_001f45f8.cpp).
 */
// Linked unit 0x0020d178-0x0020d1d0 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "unit_001e8ac8_ppp.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>

// 0020d178 (was src/anon/tiny_wrappers_more.cpp)
namespace n0020d178 {
u32 pppMemClear(u32, u32, u32, u32) asm("_Z11pppMemClearjjjj");
/*TARGET 0020d178*/
// 0x001f4fe0: definition moved into src/anon/unit_001f45f8.cpp

u32 pppSnoScaleAllCon(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17pppSnoScaleAllConjjjj");
// 0x001f4fe0: definition moved into src/anon/unit_001f45f8.cpp

u32 pppSnoScaleAllCon(u32 a0, u32 a1, u32 a2, u32 a3) {
    return pppMemClear(((u32)(((u32)(a0) + (u32)(((u32)(*(u32*)((u32)(((u32)(*(u32*)((u32)(a1) + 12u)))) + 0u)))))) + 160u), 0x0000003cu, a2, a3);
}
}  // namespace n0020d178

// 0020d1a0 (was gap, written for the unit)
namespace n0020d1a0 {
// Work area (at PppPObj::work + program offset) cleared by these two programs.
struct PppWork0d1a0 {
    u64 field_0;  // 0x0
    u32 field_8;  // 0x8
};
void func_0020d1a0(PppPObj* self, u8* t) asm("func_0020d1a0");
void func_0020d1a0(PppPObj* self, u8* t) {
    PppWork0d1a0* w = (PppWork0d1a0*)(self->work + **(s32**)(t + 12));
    w->field_0 = 0;
    w->field_8 = 0;
}
void func_0020d1b8(PppPObj* self, u8* t) asm("func_0020d1b8");
void func_0020d1b8(PppPObj* self, u8* t) {
    PppWork0d1a0* w = (PppWork0d1a0*)(self->work + **(s32**)(t + 12));
    w->field_0 = 0;
    w->field_8 = 0;
}
}  // namespace n0020d1a0

