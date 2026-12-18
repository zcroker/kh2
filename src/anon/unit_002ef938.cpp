/*
 * System overview: the "KH2S" system save header (SysDataKH2).
 * What it does in the game: builds the header (magic, region code, version 1, a random key and
 *   flags), checks it when loading, keeps the "game cleared" flag, and ORs 152 words of progress
 *   bits from the save data into it, so the system file remembers progress over all saves.
 * Main functions: SysDataKH2::Init, get_region_code (Japan, US or Europe), isValidHeader,
 *   isGameClear/SetGameClear, MergeProgress, Update and the word-merge helpers.
 * Connections: the save/load screens and the memory card code.
 */
#include "../common/types.h"

// 0x2ef938-0x2efbb8: the "KH2S" save header (magic, region code, version, a random key and
// flags, then 152 words OR-ed from the save RAM). Linked unit.

s32 REGION_Get(void) asm("_ZN6REGION3GetEv");
u8* getSaveRam(void) asm("_Z10getSaveRamv");
s32 rand_n(s32) asm("_Z9kn__vrandPv");
void memset_w(void*, s32, u32) asm("_Z6memsetjjjj");

struct SaveHeader2ef938 {
    u32 magic;        // 'KH2S'
    u16 region;
    u16 version;
    u8 key[8];
    u32 flags;        // bit 0: done, bits 1-31: seed
    u32 data[152];
};

extern "C" {

u16 get_region_code(void);

// Fills in a new "KH2S" save header: magic, region code, version 1, cleared data.
void SysDataKH2__Init(SaveHeader2ef938* h) {
    h->magic = 0x5332484b;
    h->region = get_region_code();
    h->version = 1;
    memset_w((u8*)h + 16, 0, 612);
}

// Returns the region code for the save header (Japan, US or Europe).
u16 get_region_code(void) {
    u16 r = 0x5355;
    switch (REGION_Get()) {
    case 2: break;
    case 1: case 8: r = 0x504a; break;
    default: r = 0x5545; break;
    }
    return r;
}

// Returns 1 when a "KH2S" save header has the right magic, region and version 1.
s32 SysDataKH2__isValidHeader(SaveHeader2ef938* h) {
    s32 r = 0;
    if (h->magic == 0x5332484b && h->region == get_region_code())
        r = h->version == 1;
    return r;
}

// Returns 1 if the system save header is valid and the game clear flag is set.
s32 SysDataKH2__isGameClear(SaveHeader2ef938* h) {
    s32 r = 0;
    if (SysDataKH2__isValidHeader(h))
    {
        u32 t = h->flags & 1;
        r = t != 0;
    }
    return r;
}

void SysDataKH2__SetGameClear(SaveHeader2ef938* h) {
    h->flags |= 1;
}

// Fills the save header key with 8 random bytes and sets random flags (keeping bit 0).
void SysDataKH2__MergeProgress(SaveHeader2ef938* h) {
    u8* k = h->key;
    s32 i = 7;
    do {
        *k = rand_n(255);
        i--;
        k++;
    } while (i >= 0);
    u32 v = rand_n(-1);
    h->flags = (h->flags & 1) | (v << 1);
}

// Merges the save data's 152 word bit field into the system save header with OR.
void SysDataKH2__Update(SaveHeader2ef938* h) {
    u32* s = (u32*)(getSaveRam() + 7312);
    u32* d = h->data;
    u32 i;
    for (i = 0; i < 152; i++)
        *d++ |= *s++;
}

void save_header_kh2s_update(SaveHeader2ef938* h) {
    SysDataKH2__Update(h);
    SysDataKH2__MergeProgress(h);
}

// ORs the 152 word bit field of the KH2S save header into the output.
void save_header_kh2s_merge_words(SaveHeader2ef938* h, u32* out) {
    u32* s = h->data;
    s32 i;
    for (i = 151; i >= 0; i--)
        *out++ |= *s++;
}

}
