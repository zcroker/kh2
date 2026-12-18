/*
 * System overview: A linked unit (-O0 -G8): its three format strings are its own .sdata at
 *   0x378ab0, read gp-relative.
 * Functions: hex_dump.
 * Uses: printf.
 */
// 002b6550: a linked unit (-O0 -G8): its three format strings are its own .sdata at 0x378ab0, read gp-relative.
#include "../common/types.h"
void printf(const char*, ...);

/* hex dump: per row print the address, 16 bytes in hex, then the printable text */
void hex_dump(u8* p, s32 rows) {
    char text[17];
    s32 j;
    s32 i;
    for (i = 0; i < rows; i++) {
        printf("%08x : ", p);
        for (j = 0; j < 16; j++) {
            if (*p < 32 || *p >= 127) {
                text[j] = '.';
            } else {
                text[j] = *p;
            }
            printf("%02x ", *p++);
        }
        text[16] = 0;
        printf(" : %s\n", text);
    }
}
