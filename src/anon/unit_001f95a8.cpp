/*
 * System overview: the init step of one ryj particle program.
 * What it does in the game: when an effect part starts, sets the first field of its work to 31 and
 *   clears the rest.
 * Connections: the same init appears in unit_001ff928.cpp and unit_001ff0e0.cpp.
 */
// Linked unit 0x1f95a8-0x1f95d8: a ppp init (never written as a separate match, no layout.tsv row),
// alone between two files that are not linked yet. Stores rotated: gcc emits the last zero store first.
#include "../common/types.h"
namespace n001f95a8 {
struct S { u8 a, b; u16 c, d, e; };
// Effect part init: sets the first field of its work to 31 and the rest to 0.
void func_001f95a8(u8* o, u8* t) asm("func_001f95a8");
void func_001f95a8(u8* o, u8* t) {
    S* s = (S*)(o + (*(s32**)(t + 12))[0] + 160);
    s->a = 31;
    s->c = 0;
    s->d = 0;
    s->e = 0;
    s->b = 0;
}
}  // namespace n001f95a8
