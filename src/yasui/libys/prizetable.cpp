#include "prizetable.hpp"

// YS::PRIZETABLE (0x1a5b58-0x1a5c08): the prize table, 24-byte entries sorted by id.

extern "C" {
void* bsearch(s32, void*, s32, s32, void*);  // bsearch
f32 float_to_int_2(f32);
extern char D_0031f288[];   // the id comparator (an out-of-line inline function)
}

struct PRIZE_FILE { u32 magic; s32 n; u8 e[1]; };

static PRIZE_FILE* s_table;

namespace YS {

void PRIZETABLE::Init(void* t) {
    s_table = (PRIZE_FILE*)t;
}

// Finds the prize table entry for an id, using entry 72 if it is missing.
void* PRIZETABLE::Get(s32 id) {
    void* entry = bsearch(id, s_table->e, s_table->n, 24, D_0031f288);
    if (!entry) entry = bsearch(72, s_table->e, s_table->n, 24, D_0031f288);
    return entry;
}

s32 PRIZETABLE::get_num(s32 i, f32 rate) {
    return (s32)float_to_int_2((f32)((u8*)this)[i + 2] * rate);
}

}  // namespace YS
