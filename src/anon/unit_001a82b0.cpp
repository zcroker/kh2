/*
 * System overview: one function of the treasure chest table (YS::TREASURE::TABLE).
 * What it does in the game: YS::TREASURE::TABLE::Each steps through the 12-byte treasure entries:
 *   the first entry when given null, otherwise the next one, or null at the end.
 * Globals: the treasure table at ys_treasure_table.
 * Connections: the treasure chest code (YS::TREASURE) and the area data.
 */
// Linked unit 0x001a82b0-0x001a82f0.
#include "../common/types.h"

// 001a82b0 (was src/anon/batch_w2495_nsi.cpp)
namespace n001a82b0 {
// Iterate 12-byte entries of the table at ys_treasure_table (built without interblock scheduling).
struct E2495 { u8 d[12]; };
struct H2495 { u16 a; u16 n; E2495 e[1]; };
extern H2495* ys_treasure_table asm("ys_treasure_table");
// Steps through the treasure table: the first entry for null, else the next one, or null at the end.
/*TARGET 001a82b0*/
E2495* YS__TREASURE__TABLE__Each(E2495* p) asm("YS__TREASURE__TABLE__Each");
E2495* YS__TREASURE__TABLE__Each(E2495* p) {
    E2495* q;
    if (!p) { q = ys_treasure_table->e; }
    else { q = p + 1; if (q >= &ys_treasure_table->e[ys_treasure_table->n]) q = 0; }
    return q;
}
}  // namespace n001a82b0

