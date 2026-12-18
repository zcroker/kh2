#include "./types.h"

// REGION (0x105af8-0x105c68): finds the disc's region from the product code in SYSTEM.CNF.

extern "C" {
const char* region_language;                        // language
const char* region_data_language;                        // voice language
const char* region_system_cnf_path = "\\SYSTEM.CNF;1";
s32 region_mode;                                // region (1-8)
const char* region_language_codes[8] = { "jp", "us", "uk", "it", "sp", "gr", "fr", "fm" };
const char* region_product_codes[8][3] = {
    { "SLPM", "662", "33" },
    { "SLUS", "210", "05" },
    { "SLES", "541", "14" },
    { "SLES", "542", "34" },
    { "SLES", "542", "35" },
    { "SLES", "542", "33" },
    { "SLES", "542", "32" },
    { "SLPM", "666", "75" },
};

void cd_search_file_retry(void*, const char*);
void cd_read_retry(u32, u32, void*);
s32 strncmp(const void*, const void*, u32);
}

namespace REGION {

const char** GetProductCode(s32 i);

// Region setup: sets the region mode and picks the text and data language codes for it.
void Init(s32 mode) {
    region_mode = mode;
    region_language = region_language_codes[mode - 1];
    switch (mode) {
    case 3: region_data_language = region_language_codes[1]; break;
    case 8: region_data_language = region_language_codes[0]; break;
    default: region_data_language = region_language; break;
    }
}

// Reads SYSTEM.CNF and picks the region whose product code it names.
void Detect(void) {
    u32 info[12];
    u8 buf[2048];
    s32 i;
    cd_search_file_retry(info, region_system_cnf_path);
    cd_read_retry(info[0], (info[1] + 2047) >> 11, buf);
    for (i = 1; i < 9; i++) {
        if (strncmp(buf + 16, GetProductCode(i)[0], 4) == 0 &&
            strncmp(buf + 21, GetProductCode(i)[1], 3) == 0 &&
            strncmp(buf + 25, GetProductCode(i)[2], 2) == 0) {
            Init(i);
            return;
        }
    }
}

s32 Get(void) {
    return region_mode;
}

s32 IsDebug(void) {
    return 0;
}

const char** GetProductCode(s32 i) {
    return region_product_codes[i - 1];
}

}  // namespace REGION
