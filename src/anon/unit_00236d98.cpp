/*
 * System overview: the image cache slot allocator (YI::IMAGE_CACHE::Load).
 * What it does in the game: gives an image a run of slots in the 64-entry cache table: nothing if
 *   it already owns one, else the first free run that fits, else frees the start of the table and
 *   takes slots from 0; then the image is loaded into video memory.
 * Globals: yi_image_cache_slots (24-byte slots: used, id, run length). Connections: YI::IMAGE,
 *   yi_image_exec_load and yi_image_set_vram.
 */
// Linked unit 0x00236d98-0x00237068 (texture slot allocator; was whole asm in src/anon/batch_w3875.s).
#include "../common/types.h"

namespace n00236d98 {
struct Slot236 { u8 used; u8 pad[3]; s32 id; s32 count; s32 pad2; s32 x; s32 y; };
struct Obj236 { u8 pad[0x194]; s32 slotId; };
extern Slot236 yi_image_cache_slots[64] asm("yi_image_cache_slots");
extern s32 yi_image_cache_inited asm("yi_image_cache_inited");
s32 YI__IMAGE__GetTexSize(Obj236*) asm("YI__IMAGE__GetTexSize");
void yi_image_set_vram(Obj236*, s32, s32) asm("yi_image_set_vram");
void yi_image_exec_load(Obj236*) asm("yi_image_exec_load");
/*TARGET 00236d98*/
// Gives the object a run of slots in the 64-entry table yi_image_cache_slots (24-byte slots: used, id, run length).
// 1. Already owns a run (a used slot with the object's id): nothing to do.
// 2. First fit: a free slot followed by count - 1 slots that are not in use.
// 3. Otherwise free everything up to the end of the run that covers slot count - 1 and take slots 0..count-1.
// The first-fit loop walks a pointer for the "used" test next to the index. Two things in it are needed for
// the match and look odd: the explicit guard + do/while (the pointer must be set after the guard), and the
// dead `p = 0` after the loop. cse2 picks the register that is mentioned last in the insn chain as the copy
// source for the other three slot pointers in the loop preheader, and that has to be the test pointer, while
// its increment has to come before the others in the latch (experiments log F66_00236d98).
void YI__IMAGE_CACHE__Load(Obj236* obj) asm("YI__IMAGE_CACHE__Load");
void YI__IMAGE_CACHE__Load(Obj236* obj) {
    s32 d, e, g, i, j, k2, k1;
    s32 n;
    s32 last;
    Slot236* p;

    for (i = 0; i < 64;) {
        Slot236* s = &yi_image_cache_slots[i];
        s32 id = obj->slotId;
        if (s->used != 0) {
            if (s->id == id) return;
            i += s->count;
        } else {
            i++;
        }
    }

    n = (YI__IMAGE__GetTexSize(obj) * 64 + 0x1fff) / 0x2000;

    i = 0;
    if (i < 65 - n) {
        p = yi_image_cache_slots;
        do {
            if (p->used == 0) {
                for (j = 1; j < n; j++) {
                    if (yi_image_cache_slots[i + j].used == 1) goto next;
                }
                for (j = 0; j < n; j++) {
                    yi_image_cache_slots[i + j].used = 1;
                    yi_image_cache_slots[i + j].id = -1;
                    yi_image_cache_slots[i + j].count = n;
                }
                k1 = yi_image_cache_inited;
                yi_image_cache_slots[i].id = k1;
                yi_image_cache_inited = k1 + 1;
                obj->slotId = k1;
                yi_image_set_vram(obj, yi_image_cache_slots[i].x, yi_image_cache_slots[i].y);
                yi_image_exec_load(obj);
                return;
            }
        next:
            p++;
            i++;
        } while (i < 65 - n);
    }
    p = 0;

    for (d = 0; d < 65 - n;) {
        if (yi_image_cache_slots[d].used != 0) {
            e = yi_image_cache_slots[d].count;
            d += e;
            if (e >= n) break;
        } else {
            d++;
        }
    }
    d = n - 1;
    while (yi_image_cache_slots[d].id == -1) d--;
    last = d + yi_image_cache_slots[d].count - 1;
    for (i = 0; i <= last; i++) {
        yi_image_cache_slots[i].used = 0;
        yi_image_cache_slots[i].id = 0;
    }
    for (g = 0; g < n; g++) {
        yi_image_cache_slots[g].used = 1;
        yi_image_cache_slots[g].id = -1;
        yi_image_cache_slots[g].count = n;
    }
    k2 = yi_image_cache_inited;
    yi_image_cache_slots[0].id = k2;
    yi_image_cache_inited = k2 + 1;
    obj->slotId = k2;
    yi_image_set_vram(obj, yi_image_cache_slots[0].x, yi_image_cache_slots[0].y);
    yi_image_exec_load(obj);
}
}  // namespace n00236d98
