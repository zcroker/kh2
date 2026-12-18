/*
 * System overview: the request queue of the menu unit loader (Tz::UnitLoad).
 * What it does in the game: unitload_add_ids adds the unit ids of a list to the load requests
 *   (skipping loaded or listed ones) and starts reading them; ring slots are assigned to ids not
 *   yet resident; isLoad / unitload_has_id say whether an id is queued; unitload_clear_table and
 *   unitload_reset_requests clear the queue and the current cache slot.
 * Globals: unit_load_cache. Connections: unit_00292620.cpp (loader init and buffers).
 */
#include "../common/types.h"
#include "../tozawa/load_data.hpp"

// 00292998 (from src/anon/batch_w84.cpp)
namespace n00292998 {
union GP { struct E16* p; u32 u; s16 h; };
union GS { s16 v; u32 u; };
struct E16 { u32 a, b, c, d; };
extern s16* unit_load_queue asm("unit_load_queue");
extern s32 unit_load_cache_count asm("unit_load_cache_count");
extern s16 unit_load_queue_count asm("unit_load_queue_count");
extern GS unit_load_cur_slot asm("unit_load_cur_slot");
extern u8 D_0035f4e2 asm("D_0035f4e2");
extern GP unit_load_cache asm("unit_load_cache");
void memset(void*, s32, u32) asm("memset");
// Clears the background menu file load queue and the current cache slot.
void unitload_reset_requests(void) asm("unitload_reset_requests");
void unitload_reset_requests(void) {
    unit_load_queue_count = 0;
    memset(unit_load_queue, 0, unit_load_cache_count * 4);
    s16 k = unit_load_queue[unit_load_queue_count * 2 + 1];
    unit_load_cur_slot.v = k;
    if (D_0035f4e2) {
        unit_load_cache.p[unit_load_cur_slot.v].a = 0;
        unit_load_cache.p[unit_load_cur_slot.v].b = 0;
        unit_load_cache.p[unit_load_cur_slot.v].d = 0;
        unit_load_cache.p[unit_load_cur_slot.v].c = 0;
    }
}
}  // namespace n00292998

// 00292a58 (from src/anon/batch_w14.cpp)
namespace n00292a58 {
void memset(void*, s32, s32) asm("memset");
void unitload_reset_requests(void) asm("unitload_reset_requests");
extern u16 unit_load_cur_slot asm("unit_load_cur_slot");
extern void* unit_load_cache asm("unit_load_cache");
extern s32 unit_load_cache_count asm("unit_load_cache_count");
// 0028e710: moved to src/anon/unit_0028c878.cpp

void unitload_clear_table(void) asm("unitload_clear_table");
void unitload_clear_table(void) {
    unit_load_cur_slot = 0;
    memset(unit_load_cache, 0, unit_load_cache_count << 4);
    unitload_reset_requests();
}
}  // namespace n00292a58

// 00292a90 (from src/anon/batch_w45.cpp)
namespace n00292a90 {
struct E16 { s32 id; u32 flag : 1; u32 pad[2]; };
extern s32 unit_load_queue_max asm("unit_load_queue_max");
extern E16* unit_load_cache asm("unit_load_cache");
// 0028ce98: moved to src/anon/unit_0028c878.cpp

s32 Tz__UnitLoad__isLoad(s32 id) asm("Tz__UnitLoad__isLoad");
s32 Tz__UnitLoad__isLoad(s32 id) {
    s32 r = 0;
    for (s32 i = 0; i < unit_load_queue_max; i++) {
        E16* e = &unit_load_cache[i];
        if ((u8)e->flag && e->id == id) { r = 1; break; }
    }
    return r;
}
}  // namespace n00292a90

// 00292af0 (from src/anon/batch_w1749.cpp)
namespace n00292af0 {
extern s16 unit_load_queue_count asm("unit_load_queue_count");
struct E4 { u16 id; u16 x; };
extern E4* unit_load_queue asm("unit_load_queue");
// Returns whether a unit with an id is in the load queue.
s32 unitload_has_id(s32 id) asm("unitload_has_id");
s32 unitload_has_id(s32 id)
{
    s32 r = 0;
    for (s32 i = 0; i < unit_load_queue_count; i++) {
        if (unit_load_queue[i].id == id) { r = 1; break; }
    }
    return r;
}
}  // namespace n00292af0

// 00292b40 (from src/anon/batch_wcx2.cpp)
namespace n00292b40 {
// 128-bit copies (lq/sq) are hand-written asm in the original.
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
struct VA14;
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
// --------------------
// Assign ring slots to the requested ids that are not already resident.
union Ent292b40 { s16 v; u8 c; };
union Slot292b40 { u32 w; struct { u16 id; u16 slot; } h; };
struct Res292b40 { s32 id; s32 used; s32 pad[2]; };
union U0035f4bc { s32 v; u8 c; };
extern U0035f4bc unit_load_cache_count asm("unit_load_cache_count");
union U0035f4d0 { s32 v; u8 c; };
extern U0035f4d0 unit_load_queue_max asm("unit_load_queue_max");
union U0035f4d4 { Res292b40* v; u8 c; };
extern U0035f4d4 unit_load_cache asm("unit_load_cache");
union U0035f4d8 { s16 v; u8 c; };
extern U0035f4d8 unit_load_cur_slot asm("unit_load_cur_slot");
union U0035f4dc { Slot292b40* v; u8 c; };
extern U0035f4dc unit_load_queue asm("unit_load_queue");
union U0035f4e0 { s16 v; u8 c; };
extern U0035f4e0 unit_load_queue_count asm("unit_load_queue_count");
s32 Tz__UnitLoad__isLoad(s16 id) asm("Tz__UnitLoad__isLoad");
s32 unitload_has_id(s16 id) asm("unitload_has_id");
void unitload_reset_requests(void) asm("unitload_reset_requests");
void Tz__UnitLoad__ReadCallback(void) asm("Tz__UnitLoad__ReadCallback");
// Adds the unit ids in `list` (`n` entries) to the load requests, skipping ones already
// loaded or listed, then starts reading them.
void unitload_add_ids(s16* list, s32 n) asm("unitload_add_ids");
void unitload_add_ids(s16* list, s32 n)
{
    Ent292b40 buf[unit_load_cache_count.v];
    s32 cnt, i, k;
    s32 mask;

    cnt = 0;
    for (i = 0; i < n; i++) {
        if (Tz__UnitLoad__isLoad(list[i])) continue;
        if (unitload_has_id(list[i])) continue;
        buf[cnt++].v = list[i];
    }
    if (cnt + unit_load_queue_count.v > unit_load_queue_max.v) {
        for (i = 0; i < n; i++) {
            for (k = 0; k < unit_load_queue_count.v; k++) {
                if (unit_load_queue.v[k].h.id == list[i]) {
                    buf[cnt++].v = list[i];
                    break;
                }
            }
        }
        unitload_reset_requests();
    }
    mask = 0;
    for (i = 0; i < unit_load_queue_max.v; i++) {
        k = 0;
        if (unit_load_cache.v[i].used) {
            for (k = 0; k < n; k++) {
                if (unit_load_cache.v[i].id == list[k]) break;
            }
        }
        if (!unit_load_cache.v[i].used || k >= n) mask |= 1 << i;
    }
    for (i = 0; i < cnt; i++) {
        for (k = 0; k < unit_load_queue_max.v; k++) {
            s32 p = unit_load_cur_slot.v + k;
            if (p >= unit_load_queue_max.v) p = 0;
            if ((mask >> p) & 1) {
                unit_load_cur_slot.v = p;
                mask &= ~(1 << p);
                break;
            }
        }
        {
            s16 b = buf[i].v;
            s32 e = unit_load_queue_count.v++;
            Slot292b40* tab = unit_load_queue.v;
            u16 d = unit_load_cur_slot.v++;
            tab[e].w = (d << 16) | (u16)b;
        }
        if (unit_load_cur_slot.v >= unit_load_queue_max.v) unit_load_cur_slot.v = 0;
    }
    Tz__UnitLoad__ReadCallback();
}
}  // namespace n00292b40

