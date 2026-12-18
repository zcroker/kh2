/*
 * System overview: small helpers around the world search result (wlds_find_result).
 * What it does in the game: func_001c4050 runs wlds_find and stores a pointer to its result in
 *   field_keep_word; the static initialiser sets the result's three bytes and three halfwords to
 *   all ones (no result). Probably used to find a world/area record for the field.
 * Globals: wlds_find_result, field_keep_word.
 */
#include "../common/types.h"

// ---- 001c4050 gap (calls 001c3f58, then publishes the record pointer)
namespace n001c4050 {
void wlds_find(void) asm("wlds_find");
extern u8 wlds_find_result[] asm("wlds_find_result");
extern u8* field_keep_word asm("field_keep_word");
void func_001c4050(void) asm("func_001c4050");
void func_001c4050(void) {
    wlds_find();
    field_keep_word = wlds_find_result;
}
}  // namespace n001c4050

// ---- 001c4080 from src/anon/batch_w23.cpp
namespace n001c4080 {
void unit_001c4050__static_init_destruct(u32, u32, u32, u32) asm("_Z35unit_001c4050__static_init_destructjjjj");
struct Flags3 { u8 a[3]; u8 pad; u16 h[3]; };
extern Flags3 wlds_find_result asm("wlds_find_result");
// File static init: sets the world search result's three bytes and three halfwords to all ones.
void unit_001c4050__static_init_destruct(u32 a, u32 b, u32, u32) {
    if (b == 0xffff && a == 1) {
        u16* h = wlds_find_result.h;
        u8* c = wlds_find_result.a;
        c[1] = b; c[0] = b; c[2] = b;
        h[0] = b; h[1] = b; h[2] = b;
    }
}
}  // namespace n001c4080

// ---- 001c40c0 from src/anon/tiny_wrappers_more.cpp
namespace n001c40c0 {
u32 unit_001c4050__static_init_destruct(u32, u32, u32, u32) asm("_Z35unit_001c4050__static_init_destructjjjj");
u32 unit_001c4050__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26unit_001c4050__static_initjjjj");
u32 unit_001c4050__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return unit_001c4050__static_init_destruct(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace n001c40c0

