/*
 * System overview: part of the menu scroll bar (Tz::ScrollBar).
 * What it does in the game: Tz::ScrollBar::SetPos stores the new list position, then sizes and
 *   places the bar: its length from the visible part of the list and its offset from the position.
 * Connections: used by the camp menu and Journal lists.
 */
// Linked unit 0x0028be78-0x0028bfc0 (scroll bar position update; was whole asm in src/anon/batch_w3884.s).
#include "../common/types.h"

namespace n0028be78 {
void multiseq_set_item_pair(s32, s32, s32, s32) asm("multiseq_set_item_pair");
struct Bar28b { s32 h; u8 p4[28]; s32 total; s32 disp; s32 pos; s32 size; s32 view; };
/*TARGET 0028be78*/
// Stores the new position, then places the bar: length = size / view * (disp / total) clamped to 1,
// offset = size / total * pos with pos clamped to total - disp. The position clamp comes after the
// ratio clamp in the source: written before it, the scheduler pulls `li a1,1` above the pos + disp add.
void Tz__ScrollBar__SetPos(Bar28b* p, s32 pos) asm("Tz__ScrollBar__SetPos");
void Tz__ScrollBar__SetPos(Bar28b* p, s32 pos) {
    s32 flag = 0;
    p->pos = pos;
    s32 disp = p->disp;
    s32 total = p->total;
    f32 r = (f32)disp / (f32)total;
    if (1.0f <= r) { r = 1.0f; flag = 1; }
    s32 n = pos;
    if (pos + disp >= total) n = total - disp;
    f32 sz = (f32)p->size;
    f32 q = sz / (f32)p->view * r;
    r = sz / (f32)total * (f32)n;
    s32 v = (s32)r;
    multiseq_set_item_pair(p->h, 1, 0, v);
    multiseq_set_item_pair(p->h, 2, 0, v);
    f32 w = (f32)p->view * q;
    n = v + (s32)w;
    if (flag) { if (w - (f32)n == 0.0f) n--; }
    multiseq_set_item_pair(p->h, 3, 0, n);
}
}  // namespace n0028be78
