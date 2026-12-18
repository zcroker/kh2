/*
 * System overview: A linked unit (-O0 -G8): its strings are its own .rodata (0x374ec0) and .sdata
 *   (0x378ac8).
 * Functions: vsb_find_voice.
 * Uses: hex_dump, printf, strcmp.
 */
// 002b9404: a linked unit (-O0 -G8): its strings are its own .rodata (0x374ec0) and .sdata (0x378ac8).
// The ESC[44m prefix string is shared with unit_002b6678.cpp's .rodata (one string pool in the original
// object), so it is named here: debug_frame_prefix_fmt.
#include "../common/types.h"
extern "C" {
struct Pak { u8 magic[8]; u16 pad8; u16 f10; s32 count; };
extern s32 main_frame_counter;
extern const char debug_frame_prefix_fmt[]; /* "\x1b[44m%06d:\x1b[0m", in unit_002b6678.cpp's .rodata */
s32 strcmp(const void*, const char*);
void printf(const char*, ...);
void hex_dump(void*, s32);
// Searches a voice bank (`data`) for voice entry `idx`: checks the "IopVoice" header,
// then writes the entry's byte size to `size` and its kind to `kind`. Prints a debug
// dump on a bad header. Returns the entry offset, or a negative value on failure
// (probably).
s32 vsb_find_voice(void* data, s32 idx, u32* size, u16* kind)
{
    Pak* h;
    u32* p;
    s32 off;
    h = (Pak*)data;
    if (strcmp(h, "IopVoice")) {
        printf(debug_frame_prefix_fmt, main_frame_counter);
        printf("Vsb data error ee_buff(%08x)no(%2d)\n", data, idx);
        printf("\x1b[41m");
        hex_dump(data, 4);
        printf("\x1b[0m");
        return -1;
    }
    if (idx >= h->count) {
        printf(debug_frame_prefix_fmt, main_frame_counter);
        printf("Vsb voice number error ee_buff(%08x)no(%2d)max(%d)\n", data, idx, h->count);
        return -1;
    }
    *kind = h->f10;
    p = (u32*)((u8*)data + idx * 8 + 16);
    off = *p++;
    *size = *p++;
    if (off < 0) {
        printf(debug_frame_prefix_fmt, main_frame_counter);
        printf("Vsb voice number error ee_buff(%08x)no(%2d)max(%d)\n", data, idx, h->count);
        return -1;
    }
    return (s32)((u8*)data + h->count * 8 + off + 16);
}
}
