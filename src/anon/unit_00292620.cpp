/*
 * System overview: the menu unit loader (Tz::UnitLoad), which loads menu files in the background.
 * What it does in the game: Init allocates the cache, queue and file name buffers, sized from a
 *   table entry; Exit clears the counters and frees them; another function sets up the buffers
 *   (free size, queue length capped by the cache count, slot pointers); another removes finished
 *   requests from the load queue and clears the cache slot when it empties. Tz::LoadDataIsFlushing
 *   is true while load data is still being flushed, and a gap function is the task end callback
 *   that LoadDataFlush installs.
 * Connections: the rest of the loader is in unit_00292998.cpp; the menus use it to stream data.
 */
#include "../common/types.h"
#include "../tozawa/load_data.hpp"

// 00292620 (gap: unwritten in the old code; the task end callback that LoadDataFlush installs)
namespace n00292620 {
extern u8 tz_load_data_flushing asm("tz_load_data_flushing");
void func_00292620() asm("func_00292620");
void func_00292620() { tz_load_data_flushing = 0; }
}  // namespace n00292620

// 00292630 (from src/anon/batch_w44.cpp)
namespace n00292630 {
s32 LoadDataIsFlushing(void) asm("_ZN2Tz18LoadDataIsFlushingEv");
u8* func_00103eb0(void) asm("func_00103eb0");
s32 TASK_MANAGER__hasTask(void*, void*) asm("TASK_MANAGER__hasTask");
void func_00292608(void) asm("func_00292608");
s32 YS__CACHE_BUFF__IsFlushing(void) asm("YS__CACHE_BUFF__IsFlushing");
extern u8 tz_load_data_flushing asm("tz_load_data_flushing");
// Tz::LoadDataIsFlushing(): true while load data is still being flushed.
s32 LoadDataIsFlushing(void) {
    s32 r = tz_load_data_flushing;
    if (TASK_MANAGER__hasTask(*(void**)(func_00103eb0() + 4), (void*)func_00292608)) return 1;
    if (!r) r = YS__CACHE_BUFF__IsFlushing();
    return r;
}
}  // namespace n00292630


// 00292690 (from src/tozawa/load_data.cpp)
namespace n00292690 {
// plain functions bound by asm label: other files define methods named Clear
void YS_CACHE_BUFF_Clear(s32) asm("_ZN2YS10CACHE_BUFF5ClearEi");
void LoadData_Clear(s32 priority) asm("_ZN2Tz8LoadData5ClearEi");
void LoadData_Clear(s32 priority) { YS_CACHE_BUFF_Clear(priority); }
}  // namespace n00292690

// 002926a8 (from src/tozawa/load_data.cpp)
namespace n002926a8 {
void* YS_CACHE_BUFF_Alloc(char const*, s32) asm("_ZN2YS10CACHE_BUFF5AllocEPKci");
void* LoadData_CacheAlloc(const char* path) asm("_ZN2Tz8LoadData10CacheAllocEPKc");
void* LoadData_CacheAlloc(const char* path) {
    return YS_CACHE_BUFF_Alloc(path, -1);
}
}  // namespace n002926a8

// 002926c0 (from src/anon/batch_w85.cpp)
namespace n002926c0 {
extern s32 unit_load_type asm("unit_load_type");
extern s32 unit_load_cache_count asm("unit_load_cache_count");
extern s32 unit_load_slot_size asm("unit_load_slot_size");
extern s32 unit_load_buffer asm("unit_load_buffer");
extern s32 unit_load_buffer_size asm("unit_load_buffer_size");
extern s32 unit_load_queue_max asm("unit_load_queue_max");
extern void* unit_load_cache asm("unit_load_cache");
extern void* unit_load_queue asm("unit_load_queue");
extern void* unit_load_fname asm("unit_load_fname");
extern "C" s8 unit_load_config_table[][2];
u32 func_00103570(void) asm("func_00103570");
void* func_001063f0(s32, u32) asm("func_001063f0");
void memset(void*, s32, s32) asm("memset");
// Menu unit loader init: allocates the cache, queue and file name buffers sized from
// table entry `idx`.
void Tz__UnitLoad__Init(s32 idx) asm("Tz__UnitLoad__Init");
void Tz__UnitLoad__Init(s32 idx) {
    unit_load_type = idx;
    unit_load_cache_count = unit_load_config_table[idx][0];
    unit_load_slot_size = unit_load_config_table[idx][1] << 11;
    unit_load_buffer = 0;
    unit_load_buffer_size = 0;
    unit_load_queue_max = 0;
    unit_load_cache = func_001063f0(unit_load_cache_count * 16, func_00103570());
    memset(unit_load_cache, 0, unit_load_cache_count * 16);
    unit_load_queue = func_001063f0(unit_load_cache_count * 4, func_00103570());
    memset(unit_load_queue, 0, unit_load_cache_count * 4);
    unit_load_fname = func_001063f0(128, func_00103570());
    memset(unit_load_fname, 0, 128);
}
}  // namespace n002926c0

// 002927b8 (from src/anon/batch_wcx.cpp)
namespace n002927b8 {
extern u32 unit_load_cache_count asm("unit_load_cache_count"); extern u32 unit_load_slot_size asm("unit_load_slot_size"); extern u32 unit_load_type asm("unit_load_type"); extern u32 unit_load_buffer asm("unit_load_buffer"); extern u32 unit_load_buffer_size asm("unit_load_buffer_size"); extern u32 unit_load_queue_max asm("unit_load_queue_max");
extern u16 unit_load_cur_slot asm("unit_load_cur_slot"); extern u16 unit_load_queue_count asm("unit_load_queue_count");
extern u8 D_0035f4e2 asm("D_0035f4e2");
extern void* unit_load_cache asm("unit_load_cache");
extern void* unit_load_queue asm("unit_load_queue");
extern void* unit_load_fname asm("unit_load_fname");
void func_00106450(void*) asm("func_00106450");
// Shuts down the menu unit loader: clears the counters and frees the cache, queue and
// file name buffers.
void Tz__UnitLoad__Exit(void) asm("Tz__UnitLoad__Exit");
void Tz__UnitLoad__Exit(void)
{
    unit_load_cache_count = 0;
    unit_load_slot_size = 0;
    unit_load_type = 0;
    unit_load_cur_slot = 0;
    unit_load_queue_count = 0;
    unit_load_queue_max = 0;
    unit_load_buffer = 0;
    unit_load_buffer_size = 0;
    D_0035f4e2 = 0;
    if (unit_load_cache) { func_00106450(unit_load_cache); unit_load_cache = 0; }
    if (unit_load_queue) { func_00106450(unit_load_queue); unit_load_queue = 0; }
    if (unit_load_fname) { func_00106450(unit_load_fname); unit_load_fname = 0; }
}
}  // namespace n002927b8

// 00292870 (from src/anon/batch_w65.cpp)
namespace n00292870 {
s32 get_global_ptr_1dae6c0(void) asm("get_global_ptr_1dae6c0");
s32 Tz__CMData__GetFreeSize(void) asm("Tz__CMData__GetFreeSize");
void unitload_clear_table(void) asm("unitload_clear_table");
extern s32 unit_load_buffer asm("unit_load_buffer");
extern s32 unit_load_buffer_size asm("unit_load_buffer_size");
extern s32 unit_load_slot_size asm("unit_load_slot_size");
extern s32 unit_load_cache_count asm("unit_load_cache_count");
extern s16 unit_load_queue_count asm("unit_load_queue_count");
extern s16 unit_load_cur_slot asm("unit_load_cur_slot");
extern u8 D_0035f4e2 asm("D_0035f4e2");
extern s32 unit_load_queue_max asm("unit_load_queue_max");
// Sets up the unit load buffers: free size, queue length (capped by the cache count) and
// slot pointers.
void unitload_init_buffers(void) asm("unitload_init_buffers");
void unitload_init_buffers(void) {
    unit_load_buffer = get_global_ptr_1dae6c0();  // get_global_ptr_1dae6c0
    unit_load_buffer_size = Tz__CMData__GetFreeSize();
    unit_load_queue_max = unit_load_buffer_size / unit_load_slot_size;
    if (unit_load_queue_max > unit_load_cache_count) unit_load_queue_max = unit_load_cache_count;
    unit_load_buffer_size = 0;
    unit_load_cur_slot = 0;
    unit_load_queue_count = 0;
    D_0035f4e2 = 0;
    unitload_clear_table();
}
}  // namespace n00292870


// 002928f0 (gap function, not written before): count down the load-data step counter; at zero,
// clear the current entry of the 16-byte table
namespace g002928f0 {
struct E16 { s32 a, b, c, d; };
struct E4 { s16 x, y; };
extern u16 unit_load_queue_count asm("unit_load_queue_count");
extern E4* unit_load_queue asm("unit_load_queue");
extern u8 D_0035f4e2 asm("D_0035f4e2");
extern s16 unit_load_cur_slot asm("unit_load_cur_slot");
extern E16* unit_load_cache asm("unit_load_cache");
// Removes `n` finished requests from the background menu file load queue and clears the
// cache slot when the queue empties.
void func_002928f0(s32 n) asm("func_002928f0");
void func_002928f0(s32 n) {
    s16 c = unit_load_queue_count;
    if (c == 0) return;
    unit_load_queue_count -= n;
    s16 nc = unit_load_queue_count;
    s16 y = unit_load_queue[nc].y;
    unit_load_cur_slot = y;
    if (!D_0035f4e2) return;
    if (nc != 0) return;
    unit_load_cache[y].a = 0;
    unit_load_cache[unit_load_cur_slot].b = 0;
    unit_load_cache[unit_load_cur_slot].d = 0;
    unit_load_cache[unit_load_cur_slot].c = 0;
}
}  // namespace g002928f0
