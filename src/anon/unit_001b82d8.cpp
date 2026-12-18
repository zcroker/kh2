/*
 * System overview: the libretto runner (YS::LIBRETTO), small story scripts tied to areas.
 * What it does in the game: loads the libretto table file for the current world and language (a
 *   count then 8-byte entries sorted for bsearch); a pool of 8 slots runs the commands: a slot is
 *   taken with a key and callback, set up from the table entry and given back when done; CodeParser
 *   runs one command (sleep, send a signal, start a fade-in or call a function).
 * Globals: area_current. Connections: YS::SIGNAL and the fade code; the world map libretto is
 *   separate (unit_002bdb70.cpp).
 */
#include "../common/types.h"

// YS::LIBRETTO (0x1b82d8-0x1b87a0): loads the libretto table for the current language and
// runs its commands through a pool of eight slots.

struct LibrettoSlot {
    u32 key;     // 0
    u32 count;   // 4
    u32 cur;     // 8
    s32 (*fn)(void*, LibrettoSlot*);  // 12
    s32 id;      // 16
    LibrettoSlot() { key = 0; count = 0; }
};

// Libretto table data: a count, then 8-byte entries sorted for bsearch.
struct LibrettoEntry {
    u16 field_0;     // 0 bsearch key
    u16 count;       // 2 command count (LibrettoSlot::count)
    u32 data_off;    // 4 byte offset of the entry's data from the table start
};
struct LibrettoTable {
    u32 field_0;     // 0
    u32 count;       // 4 number of entries
    LibrettoEntry entries[1];  // 8
};
typedef char check_LibrettoEntry_data_off[(((u32)&((LibrettoEntry*)0)->data_off) == 4) ? 1 : -1];
typedef char check_LibrettoTable_entries[(((u32)&((LibrettoTable*)0)->entries) == 8) ? 1 : -1];

extern "C" void func_00320408(void);           // bsearch compare
extern "C" void index_pool_init8(void* pool);     // reset the free list

struct LibrettoPool {
    LibrettoSlot slot[8];
    s32 free[8];   // 160
    s32 nfree;     // 192
    LibrettoPool() { index_pool_init8(this); }
};

extern "C" {
u32 func_00105ee8(u8);
void sprintf(char*, const char*, u32);  // sprintf
void func_00170518(char*, s32, s32);
u32 func_001708f8(char*, s32);
u8* bar_find_nth(u32, s32, s32);  // entry_array_find_nth
void func_00170950(u32);
u8* bsearch(u32, u8*, u32, u32, void (*)(void));  // bsearch
u32 ys_code_list_each(u32, s32 (*)(void*, LibrettoSlot*), LibrettoSlot*);
void TASK__sleep_2(f32, s32);
s32 YS__SIGNAL__Call(s32, s32);
s32 func_0014aba8(void);
void func_0014aa58(s32, s32, s32);
void dk__Fade__fadeIn(s32, s32, s32);
}
extern u8 area_current;           // language
extern const char* ys_libretto_filename_fmt_ptr;  // libretto file name format

static u32 ys_libretto_table_handle __attribute__((aligned(4)));  // table handle
static u8* ys_libretto_table_data __attribute__((aligned(4)));  // table data
static LibrettoPool ys_libretto_pool;

void YS__LIBRETTO__make_filename(char* buf) {
    sprintf(buf, ys_libretto_filename_fmt_ptr, func_00105ee8(area_current));
}

// Reads the libretto file for the current area.
void YS__LIBRETTO__Read(void) {
    char buf[48];
    YS__LIBRETTO__make_filename(buf);
    func_00170518(buf, 1040, 0);
}

namespace YS {
namespace LIBRETTO {

// Loads the libretto table file for the current world and marks all 8 libretto slots as
// free.
void Init() {
    char buf[48];
    YS__LIBRETTO__make_filename(buf);
    ys_libretto_table_handle = func_001708f8(buf, -1);
    ys_libretto_table_data = *(u8**)(bar_find_nth(ys_libretto_table_handle, 2, 0) + 8);
    for (s32 i = 0; i < 8; i++) ys_libretto_pool.free[i] = i;
    ys_libretto_pool.nfree = 8;
}

void Ensure() {
    func_00170950(ys_libretto_table_handle);
}

}  // namespace LIBRETTO
}  // namespace YS

extern "C" {

u8* YS__LIBRETTO__init(u32 key) {
    return bsearch(key, ys_libretto_table_data + 8, ((LibrettoTable*)ys_libretto_table_data)->count, 8, func_00320408);
}

u32 YS__LIBRETTO__get_entry_data(u32 key) {
    LibrettoEntry* e = (LibrettoEntry*)YS__LIBRETTO__init(key);
    return (u32)(ys_libretto_table_data + e->data_off);
}

// Libretto slot set-up: loads the libretto entry for the key and stores its entry count,
// the callback and a cleared position.
void libretto_slot_init(LibrettoSlot* s, u32 key, s32 (*fn)(void*, LibrettoSlot*)) {
    u8* e = YS__LIBRETTO__init(key);
    s->key = key;
    if (e) s->count = ((LibrettoEntry*)e)->count;
    else s->count = 0;
    s->fn = fn;
    s->cur = 0;
    s->id = 0;
}

}

struct LibrettoCmd { u16 type; u16 pad; union { f32 f; s32 i; } v; };

extern "C" s32 YS__LIBRETTO__CodeParser(LibrettoCmd* c, LibrettoSlot* x);

// Runs the libretto (party member stat list) code for the given id.
u32 YS__LIBRETTO__exec(LibrettoSlot* p, s32 id) {
    if (!p->count) return 0;
    p->id = id;
    if (!p->cur) p->cur = YS__LIBRETTO__get_entry_data(p->key);
    p->cur = ys_code_list_each(p->cur, (s32 (*)(void*, LibrettoSlot*))YS__LIBRETTO__CodeParser, p);
    return p->cur != 0;
}

extern "C" {

// Runs one libretto (story script) command: sleeps, sends a signal, starts a fade-in or
// calls its function, by command type. Returns the result.
s32 YS__LIBRETTO__CodeParser(LibrettoCmd* c, LibrettoSlot* x) {
    s32 t;
    switch (c->type) {
    case 2:
        TASK__sleep_2(c->v.f, x->id);
        return 1;
    case 3:
        YS__SIGNAL__Call(c->v.i, 0);
        return 1;
    case 4:
        return 0;
    case 5:
        t = (s32)(c->v.f * 0.5f);
        func_0014aa58(func_0014aba8(), t, 0);
        return 1;
    case 6:
        t = (s32)(c->v.f * 0.5f);
        dk__Fade__fadeIn(func_0014aba8(), t, 0);
        return 1;
    case 7:
        t = (s32)(c->v.f * 0.5f);
        func_0014aa58(func_0014aba8(), t, 1);
        return 1;
    case 8:
        t = (s32)(c->v.f * 0.5f);
        dk__Fade__fadeIn(func_0014aba8(), t, 1);
        return 1;
    default:
        return x->fn(c, x);
    }
}

// Takes a free libretto slot and sets it up with the given key and callback.
LibrettoSlot* libretto_slot_alloc(u32 key, s32 (*fn)(void*, LibrettoSlot*)) {
    LibrettoPool* pool = &ys_libretto_pool;
    LibrettoSlot* s = &pool->slot[pool->free[--pool->nfree]];
    libretto_slot_init(s, key, fn);
    return s;
}

// Gives a libretto slot back to the free list.
void YS__LIBRETTO__Free(LibrettoSlot* e) {
    s32 n = ys_libretto_pool.nfree;
    ys_libretto_pool.nfree = n + 1;
    ys_libretto_pool.free[n] = e - ys_libretto_pool.slot;
}

}
