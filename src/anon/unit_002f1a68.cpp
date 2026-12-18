/*
 * System overview: Game file 0x2f1a68-0x2f1b48: gumibattle/advice.bin (loaded into a static buffer;
 *   64-byte entries after an 8-byte header) and a flag bitset test/set on the bit array at
 *   0x33cae8.
 * Functions: bitmask_test, entry_ptr, gumi_advice_count, gumi_advice_load, func_002f1a68,
 *   func_002f1b10.
 * Uses: YS::FILE.
 */
#include "../common/types.h"

// Game file 0x2f1a68-0x2f1b48: gumibattle/advice.bin (loaded into a static buffer; 64-byte
// entries after an 8-byte header) and a flag bitset test/set on the bit array at 0x33cae8.

extern "C" {
void YS__FILE__ReadBack(const char*, void*, void (*)(void), u32);
extern u32 gumibattle_advice_flag_bits[];
}

const char* D_00363c28 = "gumibattle/advice.bin";
u8* D_00363c2c;
// Load buffer for advice.bin (size not known; the next known .bss object is at 0x1e2d960).
static u8 D_01e2c100[0x1860] __attribute__((aligned(64)));

extern "C" {

void func_002f1a68(void) {
    D_00363c2c = D_01e2c100;
}

void gumi_advice_load(void) {
    D_00363c2c = 0;
    YS__FILE__ReadBack(D_00363c28, D_01e2c100, func_002f1a68, 0);
}

typedef struct GumiAdviceHdrV { u32 f_0; u32 count; } GumiAdviceHdrV;
u32 gumi_advice_count(void) {
    return ((GumiAdviceHdrV*)D_00363c2c)->count;
}

u8* entry_ptr(u32 n) {
    return D_00363c2c + (n << 6) + 8;
}

bool bitmask_test(u32 n) {
    return (gumibattle_advice_flag_bits[n >> 5] & (1 << (n & 31))) != 0;
}

void func_002f1b10(u32* n) {
    gumibattle_advice_flag_bits[*n >> 5] |= 1 << (*n & 31);
}

}
