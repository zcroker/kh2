/*
 * System overview: game start-up and area loading (YS::AreaInit and friends) plus BAR archive
 *   helpers.
 * What it does in the game: starts the game systems (files, pads, data buffer, progress), and on
 *   entering an area clears the per-area work, queues the area files (libretto, effects, prizes),
 *   reads them and frees the per-area systems again on exit; BAR archives are relocated after loading
 *   and released with their nested models and sound banks.
 * Main functions: YS::AreaInit, AreaReadRequest, AreaRead, AreaStart, AreaExit, FieldInit,
 *   ys_area_init_clear_work, bar_relocate, bar_rebase, bar_release, bar_count_type, bar_find_named,
 *   YS::BINARC::get_file_num.
 * Globals: area_current, ys_status_flags.
 * Connections: YS::UNIT, YS::AREADATA, YS::ATTACK, YS::EFFECT and the data buffer.
 */
// Linked unit 0x00168aa0-0x00169398.
#include "../common/types.h"
#include <stdarg.h>
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"

// 00168aa0 (was src/anon/batch_w23.cpp)
namespace n00168aa0 {
// 00157aa0: moved to src/anon/unit_00157688.cpp

struct E16 { u16 id; u8 pad[14]; };
struct T168 { u32 pad; s32 n; u32 pad2[2]; E16 e[1]; };
// Counts the archive entries with a given type id.
/*TARGET 00168aa0*/
s32 bar_count_type(T168* t, u32 id) asm("bar_count_type");
s32 bar_count_type(T168* t, u32 id) {
    s32 c = 0;
    s32 i;
    for (i = 0; i < t->n; i++) {
        if (t->e[i].id == id) c++;
    }
    return c;
}
}  // namespace n00168aa0

// 00168ad8 (was src/anon/batch_w40.cpp)
namespace n00168ad8 {
// 0x00166968: definition moved into src/anon/unit_001664c0.cpp

struct E168 { u16 id; u16 pad; s32 val; u32 x, y; };
struct T168 { u32 f0; s32 count; u32 f8, fc; E168 e[1]; };
/*TARGET 00168ad8*/
// Counts entries matching (id, val); id -1 matches any id.
void YS__BINARC__get_file_num(T168* t, s32* out, s32 id, s32 v) asm("YS__BINARC__get_file_num");
// Counts entries matching (id, val); id -1 matches any id.
void YS__BINARC__get_file_num(T168* t, s32* out, s32 id, s32 v) {  // scan_entries_to_out
    *out = 0;
    for (s32 i = 0; i < t->count; i++) {
        if ((id == -1 || t->e[i].id == id) && t->e[i].val == v) (*out)++;
    }
}
}  // namespace n00168ad8

// 00168b38 (was src/anon/batch_w63.cpp)
namespace n00168b38 {
// 00167f38: moved to src/anon/unit_00167358.cpp

struct E16 { u16 id; u16 pad; u32 w[3]; };
struct H16 { u32 f0; s32 count; u32 pad[2]; E16 e[1]; };
/*TARGET 00168b38*/
// Returns the n-th entry with the given id (id -1 matches any).
E16* bar_find_nth(H16* h, s32 id, s32 n) asm("bar_find_nth");
// Returns the n-th entry with the given id (id -1 matches any).
E16* bar_find_nth(H16* h, s32 id, s32 n) {  // entry_array_find_nth
    s32 i = 0;
    if (h->count > 0) {
        E16* e = h->e;
        do {
            if (id == -1 || e->id == id) {
                if (--n == -1) return e;
            }
            i++;
            e++;
        } while (i < h->count);
    }
    return 0;
}
}  // namespace n00168b38

// 00168b88 (was src/anon/batch_w41.cpp)
namespace n00168b88 {
struct W41Ent16 { u16 id; u16 pad; s32 val; u32 x, y; };
struct W41Tbl { u32 f0; s32 n; u32 f8, fc; W41Ent16 e[1]; };
/*TARGET 00168b88*/
// 0x00139b28: definition moved into src/anon/unit_001393c8.cpp

// 0014d478: moved to src/anon/unit_0014d298.cpp

// 00159130: moved to src/harata/libdk/lightcyclecamera.cpp

W41Ent16* bar_find_named(W41Tbl* t, s32 id, s32 val, s32 k) asm("bar_find_named");
// 0x00139b28: definition moved into src/anon/unit_001393c8.cpp

// 0014d478: moved to src/anon/unit_0014d298.cpp

// 00159130: moved to src/harata/libdk/lightcyclecamera.cpp

W41Ent16* bar_find_named(W41Tbl* t, s32 id, s32 val, s32 k) {  // find_entry16_by_half_word
    for (s32 i = 0; i < t->n; i++) {
        if (id == -1 || t->e[i].id == id) {
            if (t->e[i].val == val) {
                if (--k == -1) return &t->e[i];
            }
        }
    }
    return 0;
}
}  // namespace n00168b88

// 00168be8 (was src/anon/batch_wcx2.cpp)
namespace n00168be8 {
// --------------------
struct Rel168Ent { u16 type; u16 flags; u32 pad; u32 ofs; u32 size; };
struct Rel168Hdr { u32 pad; s32 count; u32 base; u32 pad2; Rel168Ent e[1]; };
void kn__modelSetup(u32) asm("kn__modelSetup");
void color_tree_relocate(u32) asm("color_tree_relocate");
void dk_monochrome_apply(u32) asm("dk_monochrome_apply");
void ryj__EFFECT_DATA__Setup(u32) asm("ryj__EFFECT_DATA__Setup");
void kn_motion_construct_by_type(u32) asm("kn_motion_construct_by_type");
void ryj__PAX__Setup(u32) asm("ryj__PAX__Setup");
// Relocates a BAR archive after loading: fixes up the offsets of each entry and runs the
// setup for each entry type (models, motions, effects, PAX and so on). Recursive for
// nested archives.
/*TARGET 00168be8*/
void bar_relocate(Rel168Hdr* h) asm("bar_relocate");
void bar_relocate(Rel168Hdr* h) {
    s32 i;
    if (h->base != 0) return;
    h->base = (u32)h;
    for (i = 0; i < h->count; i++) {
        if (h->e[i].size == 0) {
            h->e[i].ofs = 0;
            continue;
        }
        u32 p = h->base + h->e[i].ofs;
        h->e[i].ofs = p;
        if (h->e[i].flags & 1) continue;
        switch (h->e[i].type) {
        case 1: case 17: case 20: case 30: case 46:
            bar_relocate((Rel168Hdr*)p);
            break;
        case 4:
            kn__modelSetup(p);
            break;
        case 7:
            color_tree_relocate(p);
            dk_monochrome_apply(p);
            break;
        case 8:
            ryj__EFFECT_DATA__Setup(p);
            break;
        case 9:
            kn_motion_construct_by_type(p);
            break;
        case 18:
            ryj__PAX__Setup(p);
            break;
        }
    }
}
}  // namespace n00168be8

// 00168d08 (was src/anon/batch_w1831_nsa.cpp)
namespace n00168d08 {
// 00168d08: relocates a block's entry pointers after a move and recurses into sub-blocks.
struct W1831Ent { u8 hdr[16]; u16 type; u16 flags; u32 pad; u8* ptr; u32 size; };
struct W1831Blk { u32 f0; s32 count; W1831Blk* base; u32 fc; };
void kn__modelShift(u8*) asm("kn__modelShift");
void chunk_tree_rebase(u8*) asm("chunk_tree_rebase");
void dk_monochrome_apply(u8*) asm("dk_monochrome_apply");
void ryj__EFFECT_DATA__Shift(u8*) asm("ryj__EFFECT_DATA__Shift");
void kn_motion_construct_by_type_thunk(u8*) asm("kn_motion_construct_by_type_thunk");
void ryj__PAX__Shift(u8*) asm("ryj__PAX__Shift");
void SOUND__destroyVsbVoiceBank(u8*) asm("SOUND__destroyVsbVoiceBank");
/*TARGET 00168d08*/
// The second argument is the entry's old pointer; the code never reads it but passes it on.
void bar_rebase(W1831Blk* b, u8* x) asm("bar_rebase");
// The second argument is the entry's old pointer; the code never reads it but passes it on.
void bar_rebase(W1831Blk* b, u8* x) {
    s32 i;
    s32 d = (u8*)b - (u8*)b->base;
    b->base = b;
    for (i = 0; i < b->count; i++) {
        W1831Ent* e = (W1831Ent*)(i * 16 + (u32)b);
        s32 used = e->size != 0;  // signed "< 1" test on the 0/1 value: needed for the register order
        if (used < 1) continue;
        u8* o = e->ptr;
        u8* p = o + d;
        e->ptr = p;
        if (e->flags & 1) continue;
        switch (e->type) {
        case 1: case 17: case 20: case 30: case 46:
            bar_rebase((W1831Blk*)p, o);
            break;
        case 4:
            kn__modelShift(p);
            break;
        case 7:
            chunk_tree_rebase(p);
            dk_monochrome_apply(p);
            break;
        case 8:
            ryj__EFFECT_DATA__Shift(p);
            break;
        case 9:
            kn_motion_construct_by_type_thunk(p);
            break;
        case 18:
            ryj__PAX__Shift(p);
            break;
        case 34:
            SOUND__destroyVsbVoiceBank(p);
            break;
        }
    }
}
}  // namespace n00168d08

// 00168e30 (was src/anon/batch_wcx2.cpp)
namespace n00168e30 {
// --------------------
struct Rel168eEnt { u16 type; u16 flags; u32 pad; u32 ofs; u32 size; };
struct Rel168eHdr { u32 pad; s32 count; u32 base; u32 pad2; Rel168eEnt e[1]; };
void func_0011f3b8_x8152(u32) asm("kn__modelDestroy");
void func_00131f40(u32) asm("func_00131f40");
void call_vtable_slot0(u32) asm("call_vtable_slot0");
void SOUND__destroyVsbVoiceBank(u32) asm("SOUND__destroyVsbVoiceBank");
// Releases a bar archive `h`: walks its entries, releases nested bars, models and sound
// banks.
/*TARGET 00168e30*/
void bar_release(Rel168eHdr* h) asm("bar_release");
void bar_release(Rel168eHdr* h) {
    s32 i;
    h->base = (u32)h;
    for (i = 0; i < h->count; i++) {
        if (h->e[i].size == 0) continue;
        if (h->e[i].flags & 1) continue;
        u32 p = h->e[i].ofs;
        switch (h->e[i].type) {
        case 1: case 17: case 20: case 30: case 46:
            bar_release((Rel168eHdr*)p);
            break;
        case 4:
            func_0011f3b8_x8152(p);
            break;
        case 7:
            func_00131f40(p);
            break;
        case 9:
            call_vtable_slot0(p);
            break;
        case 34:
            SOUND__destroyVsbVoiceBank(p);
            break;
        }
    }
}
}  // namespace n00168e30

// 00168f18 (was src/anon/auto80_199_queue.cpp)
namespace n00168f18 {
// Game system start-up: inits files, pads and the data buffer, then loads object
// entries, progress, battle, VM, world points, sound info, local sets, mission table,
// fonts, messages and jigsaw data.
/*TARGET 00168f18*/
u32 func_00168f18() asm("_Z13func_00168f18v");
u32 func_00168f18() {
    YS__FILE__Init(0xFFFFFFFFu);
    pad_system_init();
    databuff_attach();
    YS__OBJENTRY__Load();
    YS__PROGRESS__Read();
    YS__BATTLE__SysInit();
    YS__VMCOMMON__Init();
    YS__WORLDPOINT__SysInit();
    YS__SOUNDINFO__Init();
    YS__LOCALSET__SysInit();
    YS__MISSION_TABLE__Init();
    YS__FONT__Init();
    func_0019f790();
    YS__MESSAGE__SysInit();
    YS__JIGSAW__Init();
    return databuff_detach();
}
}  // namespace n00168f18

// 00168fa8 (was src/anon/tiny_auto80_fptr0.cpp)
namespace n00168fa8 {
u32 YS__PLAYER__FieldInit() asm("_Z21YS__PLAYER__FieldInitv");
u32 YS__JUMPER__FieldInit() asm("_Z21YS__JUMPER__FieldInitv");
u32 YS__EVENT_SKIP__FieldInit() asm("_Z25YS__EVENT_SKIP__FieldInitv");
/*TARGET 00168fa8*/
// 0x0014f2d8: definition moved into src/anon/unit_0014ecb8.cpp

u32 YS__FieldInit(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13YS__FieldInitjjjj");
// 0x0014f2d8: definition moved into src/anon/unit_0014ecb8.cpp

extern u32 ys_area_loaded_id asm("ys_area_loaded_id");
// Field start: resets a global and runs the player, jumper and event skip field init.
u32 YS__FieldInit(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r14;
    r14 = (u32)((s32)0u + (-1));
    ys_area_loaded_id = r14;
    u32 (*fp_call0_00179bc8)() = YS__PLAYER__FieldInit;
    r2 = fp_call0_00179bc8();
    u32 (*fp_call0_0019ef60)() = YS__JUMPER__FieldInit;
    r2 = fp_call0_0019ef60();
    return YS__EVENT_SKIP__FieldInit();
}
}  // namespace n00168fa8

// 00168fd8 (was src/anon/auto80_199_queue.cpp)
namespace n00168fd8 {
// Clears the per-area work when entering an area: trap id groups, system table slots and
// world work, plus extra cleanup for world 13.
/*TARGET 00168fd8*/
void ys_area_init_clear_work(u32 a0) asm("_Z23ys_area_init_clear_workj");
void ys_area_init_clear_work(u32 a0) {
    ys_trap_idset_groups_init();
    sys_table_vtbl_reset_slots();
    YS__WORLDWORK__Clear();  // to_2fd310_block

    s32 t5 = 13;
    if ((s32)a0 == t5) {
        func_00170a50();
        return;
    }
    if ((s32)ys_area_loaded_id == t5) {
        func_00170a50();
    }
}
}  // namespace n00168fd8

// 00169030 (was src/anon/batch_w97.cpp)
namespace n00169030 {
// 00158300: moved to src/anon/unit_00158050.cpp

// ---- 00169030
struct Area169 { u8 id; u8 pad[3]; u8 f4[1]; };
extern Area169 area_current asm("area_current");
extern u32 ys_area_loaded_id asm("ys_area_loaded_id");
void YS__FILE__Init(u32) asm("YS__FILE__Init");
s32 func_001688b8(void) asm("func_001688b8");
void func_00102448(u32, s32) asm("func_00102448");
void ys_area_init_clear_work(u32) asm("ys_area_init_clear_work");
void YS__OBJENTRY__reset_request_ids(void) asm("YS__OBJENTRY__reset_request_ids");
void YS__AREADATA__Init(Area169*) asm("YS__AREADATA__Init");
void func_00170320(s32) asm("func_00170320");
void YS__SELECTOR__AreaInit(void) asm("YS__SELECTOR__AreaInit");
void YS__STATUS__Reset(void) asm("YS__STATUS__Reset");
void YS__MISSION__Init(void) asm("YS__MISSION__Init");
void signal_hook_pool_init(void) asm("signal_hook_pool_init");
void YS__LOCALSET__select(Area169*) asm("YS__LOCALSET__select");
void func_001947a0(void) asm("func_001947a0");
void YS__AREADATA__InitSet(void*) asm("YS__AREADATA__InitSet");
void YS__MEMBER__TABLE__InitArea_2(void) asm("YS__MEMBER__TABLE__InitArea_2");
void YS__EVENT__Init(void) asm("YS__EVENT__Init");
void YS__TREASURE__Init(void) asm("YS__TREASURE__Init");
void YS__MUTEX__Init(void) asm("YS__MUTEX__Init");
void YS__RECOV__Exec(u32) asm("YS__RECOV__Exec");
// Initialises the game state for entering area `a`: files, object entries, area data,
// selector and status.
/*TARGET 00169030*/
void YS__AreaInit(u32 a) asm("YS__AreaInit");
void YS__AreaInit(u32 a) {
    Area169* ar = &area_current;
    if (ar->id != ys_area_loaded_id) {
        YS__FILE__Init(ar->id);
        while (func_001688b8()) func_00102448(a, 0);
        ys_area_init_clear_work(ar->id);
        ys_area_loaded_id = ar->id;
    }
    YS__OBJENTRY__reset_request_ids();
    YS__AREADATA__Init(ar);
    while (func_001688b8()) func_00102448(a, 0);
    func_00170320(-200);
    YS__SELECTOR__AreaInit();
    YS__STATUS__Reset();
    YS__MISSION__Init();
    signal_hook_pool_init();
    YS__LOCALSET__select(ar);
    func_001947a0();
    YS__AREADATA__InitSet(ar->f4);
    YS__MEMBER__TABLE__InitArea_2();
    YS__EVENT__Init();
    YS__TREASURE__Init();
    YS__MUTEX__Init();
    YS__RECOV__Exec(11);
}
}  // namespace n00169030

// 00169148 (was src/anon/batch_w6.cpp)
namespace n00169148 {
void ys_area_read(void* task) asm("_ZN2YS8AreaReadEP4TASK");
// 0x001671e8: definition moved into src/anon/unit_001664c0.cpp

void func_00170888(void*) asm("func_00170888");
void func_001badd8(void) asm("func_001badd8");
void func_001afaf0(void*) asm("func_001afaf0");
// Area read task: reads the area cache, mission data and area data.
/*TARGET 00169148*/
void ys_area_read(void* task) asm("_ZN2YS8AreaReadEP4TASK");
void ys_area_read(void* task) {
    func_00170888(task);
    func_001badd8();
    func_001afaf0(task);
}
}  // namespace n00169148

// 00169178 (was src/anon/batch_w65.cpp)
namespace n00169178 {
// 0x00137630: definition moved into src/anon/unit_001374c8.cpp

// Rebuild the cached text when the current value changes.
extern u8 area_current asm("area_current");
// 0x00166618: definition moved into src/anon/unit_001664c0.cpp

extern u32 ys_status_flags asm("ys_status_flags");
void func_00192260(u32, s32) asm("func_00192260");
void YS__LIBRETTO__Read(void) asm("YS__LIBRETTO__Read");
void YS__EFFECT__Read(void) asm("YS__EFFECT__Read");
void func_001a64c0(void) asm("func_001a64c0");
void YS__PRIZE__Read(void) asm("YS__PRIZE__Read");
void YS__PRIZEBOX__Read(void) asm("YS__PRIZEBOX__Read");
void YS__UNIT__ReadRequest(void) asm("YS__UNIT__ReadRequest");
void func_001c8838(s32) asm("func_001c8838");
void YS__MISSION__ReadRequest(void) asm("YS__MISSION__ReadRequest");
// Queues the files needed by the current area: libretto, effects, prizes and, unless the
// area is a special mode (flags 0x200/0x400), prize boxes, units, missions and other
// data.
/*TARGET 00169178*/
void YS__AreaReadRequest(void) asm("YS__AreaReadRequest");
void YS__AreaReadRequest(void) {
    func_00192260(area_current, 1040);
    YS__LIBRETTO__Read();
    YS__EFFECT__Read();
    if (!(ys_status_flags & 0x80000)) func_001a64c0();
    YS__PRIZE__Read();
    u32 v = ys_status_flags;
    if (v & 0x200) {
    } else if (v & 0x400) {
    } else {
        YS__PRIZEBOX__Read();
    }
    YS__UNIT__ReadRequest();
    func_001c8838(1);
    YS__MISSION__ReadRequest();
}
}  // namespace n00169178

// 00169210 (was src/anon/batch_w79.cpp)
namespace n00169210 {
u32 func_001050c8(void) asm("func_001050c8");
extern char area_current[] asm("area_current");
void func_00192290(u8, s32) asm("func_00192290");
void YS__WINDOW__Init(void) asm("YS__WINDOW__Init");
void func_001b8348(void) asm("func_001b8348");
void YS__VM__Init(u32) asm("YS__VM__Init");
void YS__TARGET__Init(void) asm("YS__TARGET__Init");
void func_001b9230(void) asm("func_001b9230");
void func_0017dec0(void) asm("func_0017dec0");
void YS__ENEMY__Init(void) asm("YS__ENEMY__Init");
void enemy_dead_pax_globals_clear(void) asm("enemy_dead_pax_globals_clear");
void YS__UNITSCRIPT__Init(void) asm("YS__UNITSCRIPT__Init");
void sheet_pool_init(void) asm("sheet_pool_init");
void YS__ATTACK__Init(void) asm("YS__ATTACK__Init");
void YS__MAGIC__Init(void) asm("YS__MAGIC__Init");
void YS__SIGNAL__Init(void) asm("YS__SIGNAL__Init");
void YS__TEAMWORK__Init(void) asm("YS__TEAMWORK__Init");
void YS__LIGHT__Init(void) asm("YS__LIGHT__Init");
void YS__BLUR__Init(void) asm("YS__BLUR__Init");
void YS__LIMIT__Init(void) asm("YS__LIMIT__Init");
void YS__PLAYER__AreaInit(void) asm("YS__PLAYER__AreaInit");
void YS__SUMMON__Init(void) asm("YS__SUMMON__Init");
void vacuum_area_init_nop(void) asm("vacuum_area_init_nop");
void YS__EVENT_SKIP__ResetSkipFlag(void) asm("YS__EVENT_SKIP__ResetSkipFlag");
void YS__EFFECT__Init(void) asm("YS__EFFECT__Init");
void YS__ITEM_EFFECT__Init(void) asm("YS__ITEM_EFFECT__Init");
void YS__PRIZE__Init(void) asm("YS__PRIZE__Init");
void func_001b24c0(void) asm("func_001b24c0");
void YS__UNIT__ActivateAll(void) asm("YS__UNIT__ActivateAll");
/*TARGET 00169210*/
// 00105b58: moved to src/common/region.cpp

// 00149cb8: moved to src/harata/libdk/area.cpp

void YS__AreaStart(void) asm("YS__AreaStart");
// 00105b58: moved to src/common/region.cpp

// 00149cb8: moved to src/harata/libdk/area.cpp

void YS__AreaStart(void) {
    func_00192290(area_current[0], 2);
    YS__WINDOW__Init();
    func_001b8348();
    YS__VM__Init(func_001050c8());
    YS__TARGET__Init();
    func_001b9230();
    func_0017dec0();
    YS__ENEMY__Init();
    enemy_dead_pax_globals_clear();
    YS__UNITSCRIPT__Init();
    sheet_pool_init();
    YS__ATTACK__Init();
    YS__MAGIC__Init();
    YS__SIGNAL__Init();
    YS__TEAMWORK__Init();
    YS__LIGHT__Init();
    YS__BLUR__Init();
    YS__LIMIT__Init();
    YS__PLAYER__AreaInit();
    YS__SUMMON__Init();
    vacuum_area_init_nop();
    YS__EVENT_SKIP__ResetSkipFlag();
    YS__EFFECT__Init();
    YS__ITEM_EFFECT__Init();
    YS__PRIZE__Init();
    func_001b24c0();
    YS__UNIT__ActivateAll();
}
}  // namespace n00169210

// 00169308 (was src/anon/batch_w32.cpp)
namespace n00169308 {
void YS__MAGIC__ClearAll(void) asm("YS__MAGIC__ClearAll");
void func_001ba740(void) asm("func_001ba740");
void path_buffer_free_all(void) asm("path_buffer_free_all");
void func_001bb468(void) asm("func_001bb468");
void YS__MESSAGE__Exit(s32) asm("YS__MESSAGE__Exit");
void func_001b83d0(void) asm("func_001b83d0");
void func_00197be8(void) asm("func_00197be8");
// 0x00148638: definition moved into src/anon/unit_00147140.cpp

// 00158450: moved to src/harata/libdk/cameraconfig.cpp

void AreaExit(void) asm("_ZN2YS8AreaExitEv");
/*TARGET 00169308*/
void AreaExit(void) asm("_ZN2YS8AreaExitEv");
void AreaExit(void) {
    YS__MAGIC__ClearAll();
    func_001ba740();
    path_buffer_free_all();
    func_001bb468();
    YS__MESSAGE__Exit(2);
    func_001b83d0();
    func_00197be8();
}
}  // namespace n00169308

// 00169350 (was src/anon/tiny_auto80_fptr0.cpp)
namespace n00169350 {
u32 func_0016c770() asm("_Z13func_0016c770v");
u32 YS__UNIT__DeleteAll() asm("_Z19YS__UNIT__DeleteAllv");
u32 YS__ATTACK__Exit() asm("_Z16YS__ATTACK__Exitv");
u32 func_001a3b08() asm("_Z13func_001a3b08v");
u32 YS__LIMIT__DestroyGlobal() asm("_Z24YS__LIMIT__DestroyGlobalv");
u32 ATTRACT_delete_all() asm("_Z18ATTRACT_delete_allv");
u32 YS__TEAMWORK__FreeAll() asm("_Z21YS__TEAMWORK__FreeAllv");
// Frees the per-area game systems: limits, attacks, script VMs, units, attract objects
// and teamwork data.
/*TARGET 00169350*/
u32 func_00169350(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00169350jjjj");
u32 func_00169350(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call0_001b5400)() = YS__LIMIT__DestroyGlobal;
    r2 = fp_call0_001b5400();
    u32 (*fp_call0_001a3b08)() = func_001a3b08;
    r2 = fp_call0_001a3b08();
    u32 (*fp_call0_0018d790)() = YS__ATTACK__Exit;
    r2 = fp_call0_0018d790();
    u32 (*fp_call0_0016c770)() = func_0016c770;
    r2 = fp_call0_0016c770();
    u32 (*fp_call0_00182d80)() = YS__UNIT__DeleteAll;
    r2 = fp_call0_00182d80();
    u32 (*fp_call0_001d3b68)() = ATTRACT_delete_all;
    r2 = fp_call0_001d3b68();
    return YS__TEAMWORK__FreeAll();
}
}  // namespace n00169350

