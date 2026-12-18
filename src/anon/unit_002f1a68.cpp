/*
 * System overview: the advice (hint) text data of the Gummi ship battles.
 * What it does in the game: loads gumibattle/advice.bin into a static buffer and returns its entry
 *   count and the 64-byte entries (after an 8-byte header); two helpers test and set bits in a flag
 *   bit array, probably recording which advice was already shown.
 * Main functions: gumi_advice_load, gumi_advice_count, entry_ptr, bitmask_test and the bit setter.
 * Globals: the advice.bin load buffer and the bit array at 0x33cae8.
 */
#include "../common/types.h"

// Game file 0x2f1a68-0x2f1b48: gumibattle/advice.bin (loaded into a static buffer; 64-byte
// entries after an 8-byte header) and a flag bitset test/set on the bit array at 0x33cae8.

extern "C" {
void YS__FILE__ReadBack(const char*, void*, void (*)(void), u32);
extern u32 gumibattle_advice_flag_bits[];
}

const char* gumi_advice_file_name = "gumibattle/advice.bin";
u8* gumi_advice_data;
// Load buffer for advice.bin (size not known; the next known .bss object is at 0x1e2d960).
static u8 gumi_advice_buf[0x1860] __attribute__((aligned(64)));

extern "C" {

void func_002f1a68(void) {
    gumi_advice_data = gumi_advice_buf;
}

void gumi_advice_load(void) {
    gumi_advice_data = 0;
    YS__FILE__ReadBack(gumi_advice_file_name, gumi_advice_buf, func_002f1a68, 0);
}

typedef struct GumiAdviceHdrV { u32 f_0; u32 count; } GumiAdviceHdrV;
u32 gumi_advice_count(void) {
    return ((GumiAdviceHdrV*)gumi_advice_data)->count;
}

u8* entry_ptr(u32 n) {
    return gumi_advice_data + (n << 6) + 8;
}

bool bitmask_test(u32 n) {
    return (gumibattle_advice_flag_bits[n >> 5] & (1 << (n & 31))) != 0;
}

void func_002f1b10(u32* n) {
    gumibattle_advice_flag_bits[*n >> 5] |= 1 << (*n & 31);
}

}
