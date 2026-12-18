/*
 * System overview: the per-area data file (ard/<area>.ard).
 * What it does in the game: when Sora enters an area, loads its .ard file and runs its set-up code:
 * which enemies, treasure and event objects appear, which events can start, and the area's
 * "cost" budget (how many enemies/magic effects can be active at once).
 * Main class: YS::AREADATA, with the nested SETINDEX (the set-up code parser) and CODE records.
 * Key functions: Init/InitSet/Destroy, GetUnitData (spawn data), GetEventData, SETINDEX::parse/
 * parse_code/signal_hook (the event code dispatcher), AddCost/CanAddCost/GetCostRatio/GetCostRest.
 * Globals: .data at 0x34ecc0, .bss at 0x1c60530 (the current area id starts as all -1).
 * Connections: reads files through YS::FILE and YS::CACHE; spawns objects through YS::UNIT;
 * YS::HISTORY and YS::RECOV for once-only events and recovery points; YS::MAGIC (magic.cpp) uses
 * the cost pool. AREA (src/common/area.cpp) decides which area is current.
 */
#include "../../common/types.h"
#include <stdarg.h>
#include "areadata.h"

// YS::AREADATA (0x181ad0-0x182780): the area data file (ard/<area>.ard): loading, the event
// code dispatcher, the area set-up and the magic cost pool, plus the file's static initialiser
// (the current area id starts as all -1). Each function keeps the declarations of the source it
// was matched in (namespace gN); every symbol is bound by asm label.

// ---- .data (0x34ecc0)
extern "C" {
u64 D_0034ecc0 = 0;
u64 ys_area_hide_groups = 0;
s32 D_0034ecd0 = 0;
s32 D_0034ecd4 = 0;
s32 D_0034ecd8 = 0;
s32 D_0034ecdc = 0;
s32 D_0034ece0 = 0;
s32 ys_message_wall_msg_id = 0;
s32 ys_player_camera_type = 0;
s32 D_0034ecec = 0;
s32 D_0034ecf0 = 0;
void* ys_areadata_buffer = 0;
}

// ---- .bss (0x1c60530)
struct Flags3 { u8 a[3]; u8 pad; u16 h[3]; };
extern Flags3 D_01c60530_init asm("ys_areadata_area");
static inline void AreaIdReset(u16 b) {
    u16* h = D_01c60530_init.h;
    u8* c = D_01c60530_init.a;
    c[1] = b; c[0] = b; c[2] = b;
    h[0] = b; h[1] = b; h[2] = b;
}
struct AREA_ID {
    u8 a[3];
    u16 h[3];
    AREA_ID() { AreaIdReset(0xffff); }
};
static AREA_ID s_area asm("ys_areadata_area");
static f32 s_costMax asm("ys_areadata_cost_max");
static f32 s_cost asm("ys_areadata_cost");
static u64 s_flagsOn asm("ys_areadata_flags_on");
static u64 s_flagsOff asm("ys_areadata_flags_off");
static s32 s_light asm("ys_areadata_light");
static char s_path[40] asm("ys_areadata_path");

// ---- .rodata
extern "C" const char str_ard_fmt[] = "ard/%s.ard";

// 181ad0
namespace g0 {
struct Name10 { u16 c[5]; };
extern Name10 ys_areadata_area asm("ys_areadata_area");
extern void* ys_areadata_buffer asm("ys_areadata_buffer");
extern char str_ard_fmt[] asm("str_ard_fmt");
s32 func_001051a0(void*, const char*) asm("func_001051a0");
void func_00170c00(void*) asm("func_00170c00");
s32 func_00105140(const char*, s32) asm("func_00105140");
void sprintf(char*, const char*, ...) asm("sprintf");
s32 func_001688c8(const char*) asm("func_001688c8");
void* YS__CACHE_BUFF__FixAlloc(s32) asm("YS__CACHE_BUFF__FixAlloc");  // alloc_align128
void YS__FILE__ReadBarBack(const char*, void*, s32, s32) asm("YS__FILE__ReadBarBack");

// Load a named file into a 2 KB-aligned buffer unless it is already loaded.
void YS__AREADATA__Init(const char* name) asm("YS__AREADATA__Init");
void YS__AREADATA__Init(const char* name) {
    char buf[48];
    if (func_001051a0(&ys_areadata_area, name)) return;
    if (ys_areadata_buffer) func_00170c00(ys_areadata_buffer);
    sprintf(buf, str_ard_fmt, func_00105140(name, 0));
    ys_areadata_buffer = YS__CACHE_BUFF__FixAlloc((func_001688c8(buf) + 2047) & ~2047);  // alloc_align128
    YS__FILE__ReadBarBack(buf, ys_areadata_buffer, 0, 0);
    ys_areadata_area = *(const Name10*)name;
}
}  // namespace g0

extern "C" {
char* ys_areadata_menu_prefix = "menu/";
}

// 181ba0
namespace YS {
class AREADATA {
public:
    void Destroy() asm("_ZN2YS8AREADATA7DestroyEv");
};
void AREADATA::Destroy() {}
}  // namespace YS

// 181ba8 .. 181c28
namespace g1 {
u32 bar_find_named(...) asm("bar_find_named");  // find_entry16_by_half_word

// Returns the data of unit entry `unit_id` (type 12) in the loaded area data file, or 0.
u32 YS__AREADATA__GetUnitData(u32 unit_id, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("YS__AREADATA__GetUnitData");
u32 YS__AREADATA__GetUnitData(u32 unit_id, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = unit_id, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, entry, data;
    r6 = r4;
    r5 = (u32)((s32)0u + (12));
    r7 = 0u;
    r4 = (u32)::ys_areadata_buffer;
    entry = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bar_find_named)(r4, r5, r6, r7, r8, r9, r10, r11);
    data = 0u;
    if (entry != 0u) {
        data = ((BarEntry*)entry)->data;
    }
    entry = data;
    return entry;
}

// Returns the data of entry `entry_id` (type 3) in the loaded area data file, or 0.
u32 YS__AREADATA__find_type3(u32 entry_id, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("YS__AREADATA__find_type3");
u32 YS__AREADATA__find_type3(u32 entry_id, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = entry_id, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, entry, data;
    r6 = r4;
    r5 = (u32)((s32)0u + (3));
    r7 = 0u;
    r4 = (u32)::ys_areadata_buffer;
    entry = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bar_find_named)(r4, r5, r6, r7, r8, r9, r10, r11);
    data = 0u;
    if (entry != 0u) {
        data = ((BarEntry*)entry)->data;
    }
    entry = data;
    return entry;
}
}  // namespace g1

// 181c28
namespace g2 {
u32 bar_find_named(u32 a0, u32 a1, u32 a2, u32 a3) asm("bar_find_named");
extern u32 ys_areadata_buffer asm("ys_areadata_buffer");

// Returns the data of the event script entry (type 22) named by a 4-character tag in the
// loaded area data file.
u32 YS__AREADATA__find_type22_by_tag(const s8 *tag) asm("YS__AREADATA__find_type22_by_tag");
u32 YS__AREADATA__find_type22_by_tag(const s8 *tag) {
    s32 byte1 = (s32)tag[1];
    s32 byte3 = (s32)tag[3];
    s32 byte2 = (s32)tag[2];
    byte1 <<= 8;
    s32 tag_word = (s32)tag[0];
    byte3 <<= 24;
    byte2 <<= 16;
    tag_word |= byte3;
    u32 bar = ys_areadata_buffer;
    byte2 |= byte1;
    BarEntry* ret = (BarEntry*)bar_find_named(bar, 22, (u32)(tag_word | byte2), 0);  // find_entry16_by_half_word
    return ret->data;
}
}  // namespace g2

// 181c80 YS::AREADATA::GetEventData
namespace g3 {
u32 bar_find_named(...) asm("bar_find_named");  // find_entry16_by_half_word

// Returns the data of the event script entry `event_id` (type 22) in the loaded area
// data file, or 0.
u32 func_00181c80(u32 event_id, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_ZN2YS8AREADATA12GetEventDataEj");
u32 func_00181c80(u32 event_id, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = event_id, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, entry, data;
    r6 = r4;
    r5 = (u32)((s32)0u + (22));
    r7 = 0u;
    r4 = (u32)::ys_areadata_buffer;
    entry = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bar_find_named)(r4, r5, r6, r7, r8, r9, r10, r11);
    data = 0u;
    if (entry != 0u) {
        data = ((BarEntry*)entry)->data;
    }
    entry = data;
    return entry;
}
}  // namespace g3

// 181cc0 chunk_find
namespace g4 {
void func_00181d30(s16*, s16*, s16*) asm("_ZNK2YS8AREADATA8SETINDEX5parseEPKNS0_4CODEES4_");

// Finds an area data chunk by id and runs it.
void chunk_find(s16* base, s32 id) asm("chunk_find");
void chunk_find(s16* base, s32 id) {  // chunk_find
    AreaChunk* p = (AreaChunk*)base;
    while (p->id != -1) {
        AreaChunk* n = (AreaChunk*)((u8*)p + p->size);
        if (p->id == id) { func_00181d30(base, (s16*)(p + 1), (s16*)n); return; }
        p = n;
    }
}
}  // namespace g4

// 181d30 YS::AREADATA::SETINDEX::parse
namespace g5 {
u32 YS__AREADATA__SETINDEX__parse_code(u32 a0, u32 a1) asm("YS__AREADATA__SETINDEX__parse_code");

// Runs the area set-up code from `code` to `code_end` one command at a time; stops if a
// command says so.
void func_00181d30(u32 self, u32 code, u32 code_end) asm("_ZNK2YS8AREADATA8SETINDEX5parseEPKNS0_4CODEES4_");
void func_00181d30(u32 self, u32 code, u32 code_end) {
    u32 cur = code;
    u32 end = code_end;
    u32 self_copy = self;

    if (cur < end) {
        do {
            if (YS__AREADATA__SETINDEX__parse_code(self_copy, cur) == 0) {
                return;
            }
            s16 off = ((AreaCodeHead*)cur)->n;
            cur = cur + ((s32)off << 2) + 4;
        } while (cur < end);
    }
}
}  // namespace g5

// 181da0: area event code dispatcher
namespace g6 {
struct W1639Code {
    u16 op;
    s16 n;
    s32 arg[1];
};
extern u64 D_0034ecc0 asm("D_0034ecc0");
extern u64 ys_area_hide_groups asm("ys_area_hide_groups");
extern s32 D_0034ecd0 asm("D_0034ecd0");
extern s32 D_0034ecd4 asm("D_0034ecd4");
extern s32 D_0034ecd8 asm("D_0034ecd8");
extern s32 D_0034ecdc asm("D_0034ecdc");
extern s32 D_0034ece0 asm("D_0034ece0");
extern s32 ys_message_wall_msg_id asm("ys_message_wall_msg_id");
extern s32 ys_player_camera_type asm("ys_player_camera_type");
extern s32 D_0034ecec asm("D_0034ecec");
extern s32 D_0034ecf0 asm("D_0034ecf0");
extern s32 ys_areadata_buffer asm("ys_areadata_buffer");
extern char* ys_areadata_menu_prefix asm("ys_areadata_menu_prefix");
extern u32 ys_status_flags asm("ys_status_flags");
extern u32 rand_state asm("rand_state");
extern f32 ys_areadata_cost_max asm("ys_areadata_cost_max");
union W1639Bits { u64 v; s16 h; u8 c; };
extern W1639Bits ys_areadata_flags_on asm("ys_areadata_flags_on");
extern W1639Bits ys_areadata_flags_off asm("ys_areadata_flags_off");
extern s32 ys_areadata_light asm("ys_areadata_light");
extern char ys_areadata_path[] asm("ys_areadata_path");
extern char* region_language asm("region_language");
extern char* region_data_language asm("region_data_language");
extern u8 area_current[] asm("area_current");
extern u8 D_0032bae2 asm("D_0032bae2");

void YS__UNIT__Entry(s32, s32) asm("YS__UNIT__Entry");
u64 __udivdi3(u64, u64) asm("__udivdi3");
BarEntry* bar_find_nth(s32, s32, s32) asm("bar_find_nth");
void YS__UNIT__EntryScript(s32) asm("YS__UNIT__EntryScript");
void YS__AREADATA__SETINDEX__signal_hook(void) asm("YS__AREADATA__SETINDEX__signal_hook");
s32 func_001a8bd0(s32) asm("func_001a8bd0");
void party_slot_get_member_info(s32, s32) asm("party_slot_get_member_info");
void ys_area_bgm_set(s32*) asm("ys_area_bgm_set");
void func_001bb288(s32, s32*) asm("func_001bb288");
s32 strlen(const char*) asm("strlen");
s32 strncmp(const char*, const char*, s32) asm("strncmp");
void sprintf(char*, const char*, ...) asm("sprintf");
void func_00170518(char*, s32, s32) asm("func_00170518");
s32 W1639_CheckFlag(s32) asm("_ZN2YS8PROGRESS9CheckFlagEi");
void W1639_SetFlag(s32) asm("_ZN2YS8PROGRESS7SetFlagEi");
void W1639_ParseIndex(void*, s32*, W1639Code*) asm("_ZNK2YS8AREADATA8SETINDEX5parseEPKNS0_4CODEES4_");
void YS__RECOV__Exec(s32) asm("YS__RECOV__Exec");
s32 area_lottery_visit(u8*) asm("area_lottery_visit");

// Interpreter for one opcode of an area "set index" script: spawns units and
// scripts, sets area BGM, checks/sets story flags, runs recovery and area visit
// lottery. Takes the parser state and the decoded code; returns nonzero to
// keep parsing (probably 0 to stop).
s32 YS__AREADATA__SETINDEX__parse_code(void* self, W1639Code* code) asm("YS__AREADATA__SETINDEX__parse_code");
s32 YS__AREADATA__SETINDEX__parse_code(void* self, W1639Code* code)
{
    s32 i;
    switch (code->op) {
    case 0:
        for (i = 0; i < code->n; i++) YS__UNIT__Entry(code->arg[i], 0);
        break;
    case 1:
        D_0034ecc0 = (u32)code->arg[0] | ((u64)(u32)code->arg[1] << 32);
        break;
    case 2: {
        u32 n = code->n;
        u32 rnd = rand_state *= 0x10dcd;
        YS__UNIT__Entry(code->arg[(s32)__udivdi3(rnd, __udivdi3((u64)(n - 1) + 0x100000000ULL, n))], 0);
        break;
    }
    case 3: {
        u32 rnd = rand_state *= 0x10dcd;
        if ((u32)(s32)__udivdi3(rnd, 0x28f5c29) < (u32)code->arg[0]) {
            YS__UNIT__Entry(code->arg[1], 0);
            return 0;
        }
        break;
    }
    case 4:
        ys_areadata_cost_max = (f32)(u32)code->arg[0];
        break;
    case 5:
        D_0034ecd0 = code->arg[0];
        break;
    case 6:
        D_0034ecd8 = code->arg[0];
        break;
    case 7:
        D_0034ecdc = code->arg[0];
        break;
    case 9:
        YS__UNIT__Entry(code->arg[0], 1);
        break;
    case 10: {
        BarEntry* entry = bar_find_nth(ys_areadata_buffer, -1, code->arg[0]);
        if (entry && entry->data) YS__UNIT__EntryScript(entry->data);
        break;
    }
    case 11:
        ys_area_hide_groups = (u32)code->arg[0] | ((u64)(u32)code->arg[1] << 32);
        break;
    case 12:
        YS__AREADATA__SETINDEX__signal_hook();
        break;
    case 14:
        D_0034ece0 = code->arg[0];
        break;
    case 15:
        party_slot_get_member_info(func_001a8bd0(-1), code->arg[0]);
        break;
    case 16:
        ys_area_bgm_set(code->arg);
        break;
    case 17:
        ys_message_wall_msg_id = code->arg[0];
        break;
    case 18:
        D_0034ecd4 = code->arg[0];
        break;
    case 19:
        ys_player_camera_type = code->arg[0];
        break;
    case 20:
        ys_status_flags |= 4;
        break;
    case 21:
        func_001bb288(code->arg[0], &code->arg[1]);
        break;
    case 22: {
        const char* s = (const char*)code->arg;
        if (strncmp(s, ys_areadata_menu_prefix, strlen(ys_areadata_menu_prefix)) == 0)
            sprintf(ys_areadata_path, s, region_language);
        else
            sprintf(ys_areadata_path, s, region_data_language);
        func_00170518(ys_areadata_path, 950, 0);
        break;
    }
    case 23:
        ys_status_flags |= 0x10;
        break;
    case 24:
        D_0034ecec = ((s32*)code->arg)[0];
        D_0034ecf0 = ((s32*)code->arg)[1];
        break;
    case 25:
        for (i = 0; i < code->n; i++) {
            code = (W1639Code*)((s32*)code + 1);
            if (!W1639_CheckFlag(*(s32*)code)) W1639_SetFlag(*(s32*)code);
        }
        break;
    case 26:
        for (i = 0; i < code->n; i++) {
            code = (W1639Code*)((s32*)code + 1);
            ys_areadata_flags_on.v |= (u64)1 << *(s32*)code;
        }
        break;
    case 27:
        for (i = 0; i < code->n; i++) {
            code = (W1639Code*)((s32*)code + 1);
            ys_areadata_flags_off.v |= (u64)1 << *(s32*)code;
        }
        break;
    case 28:
        if (code->arg[0] == D_0032bae2)
            W1639_ParseIndex(self, &code->arg[1], (W1639Code*)&code->arg[code->n]);
        break;
    case 29:
        for (i = 0; i < code->n; i++) YS__RECOV__Exec(code->arg[i]);
        break;
    case 30:
        ys_areadata_light = code->arg[0];
        break;
    case 31:
        if (area_lottery_visit(area_current)) {
            YS__UNIT__Entry(code->arg[0], 0);
            return 0;
        }
        break;
    }
    return 1;
}
}  // namespace g6

// 182280: unit set-up codes
namespace g7 {
struct T182280 { u8 pad_0x0[0x34]; u8 field_34[0x14]; s32 a; s32 b; s32 c; u32 flags; };
typedef char check_T182280_field_34[(offsetof(T182280, field_34) == 0x34) ? 1 : -1];
typedef char check_T182280_a[(offsetof(T182280, a) == 0x48) ? 1 : -1];
T182280* signal_hook_get_or_add(s32, s32) asm("signal_hook_get_or_add");
void event_slot_set_flag(T182280*, u32, s32) asm("event_slot_set_flag");
void func_0019ef90_x8227(void*, u8*) asm("script_place_desc_fill");
void event_slot_set_se(T182280*, s32) asm("event_slot_set_se");
void event_slot_set_bgm(T182280*, s32) asm("event_slot_set_bgm");
void event_slot_set_resources(T182280*, s32, u8*) asm("event_slot_set_resources");

// Registers an event signal hook from area data: finds or adds a hook slot and
// stores its flag, sound effect, BGM and resource settings.
void YS__AREADATA__SETINDEX__signal_hook(void* unused, u8* p) asm("YS__AREADATA__SETINDEX__signal_hook");
void YS__AREADATA__SETINDEX__signal_hook(void* unused, u8* p) {
    u8* end = p + ((AreaUnitSetCode*)p)->n * 4 + 4;
    T182280* o = signal_hook_get_or_add(((AreaUnitSetCode*)p)->id0, ((AreaUnitSetCode*)p)->id1);
    p += 8;
    while (p < end) {
        switch (((AreaUnitSubCode*)p)->op) {
        case 0:
            event_slot_set_flag(o, ((AreaUnitSubCode*)p)->word, ((AreaUnitSubCode*)p)->arg);
            p += 8;
            break;
        case 1:
            func_0019ef90_x8227(o->field_34, (u8*)&((AreaUnitSubCode*)p)->word);
            p += 16;
            break;
        case 2:
            event_slot_set_se(o, ((AreaUnitSubCode*)p)->arg);
            p += 4;
            break;
        case 3:
            event_slot_set_bgm(o, ((AreaUnitSubCode*)p)->arg);
            p += 4;
            break;
        case 4:
            o->a = ((AreaUnitSubCode*)p)->arg;
            p += 4;
            break;
        case 5:
            o->b = ((AreaUnitSubCode*)p)->arg;
            p += 4;
            break;
        case 6:
            event_slot_set_resources(o, ((AreaUnitSubCode*)p)->arg, (u8*)&((AreaUnitSubCode*)p)->word);
            p = p + ((AreaUnitSubCode*)p)->arg * 4 + 4;
            break;
        case 7:
            o->c = ((AreaUnitSubCode*)p)->arg;
            p += 4;
            break;
        case 8:
            o->flags |= 1;
            p += 4;
            break;
        }
    }
}
}  // namespace g7

// chunk ids of the three area parts
extern "C" const char str_areadata_chunk_map[8] = "map";
extern "C" const char str_areadata_chunk_btl[8] = "btl";
extern "C" const char str_areadata_chunk_evt[8] = "evt";

// 1823d0: area set-up
namespace g8 {
extern s32 D_0034ecd0 asm("D_0034ecd0");
extern s32 D_0034ecd4 asm("D_0034ecd4");
extern s32 D_0034ecec asm("D_0034ecec");
extern s32 D_0034ecf0 asm("D_0034ecf0");
extern s32 ys_message_wall_msg_id asm("ys_message_wall_msg_id");
extern s64 D_0034ecc0 asm("D_0034ecc0");
extern s64 ys_area_hide_groups asm("ys_area_hide_groups");
extern s32 D_0034ecdc asm("D_0034ecdc");
extern s32 D_0034ecd8 asm("D_0034ecd8");
extern s32 ys_player_camera_type asm("ys_player_camera_type");
extern s32 D_0034ece0 asm("D_0034ece0");
extern u32 ys_areadata_buffer asm("ys_areadata_buffer");
extern f32 ys_areadata_cost_max asm("ys_areadata_cost_max");
extern s32 ys_areadata_cost asm("ys_areadata_cost");
extern s64 ys_areadata_flags_on asm("ys_areadata_flags_on");
extern s64 ys_areadata_flags_off asm("ys_areadata_flags_off");
extern s32 ys_areadata_light asm("ys_areadata_light");
extern const char str_areadata_chunk_map[] asm("str_areadata_chunk_map");
extern const char str_areadata_chunk_btl[] asm("str_areadata_chunk_btl");
extern const char str_areadata_chunk_evt[] asm("str_areadata_chunk_evt");
extern u8 ys_unit_group_table[] asm("ys_unit_group_table");
extern u8 fieldobj_mark_history[] asm("fieldobj_mark_history");
void YS__UNIT__ClearPlayer(void) asm("YS__UNIT__ClearPlayer");
BarEntry* bar_find_named(u32, s32, u32, s32) asm("bar_find_named");  // find_entry16_by_half_word
void chunk_find(u32, u16) asm("chunk_find");
void YS__HISTORY__next(void*, s32) asm("YS__HISTORY__next");
void bonus_level_set(s32) asm("bonus_level_set");
#define FCC_3d0(s) ((s)[0] | ((s)[1] << 8) | ((s)[2] << 16) | ((s)[3] << 24))
// Initialises the area "set" data on area entry: clears the player unit, finds
// the area data chunks and applies the set ids in `set_ids`, advancing history.
void YS__AREADATA__InitSet(u16* set_ids) asm("YS__AREADATA__InitSet");
void YS__AREADATA__InitSet(u16* set_ids)
{
    BarEntry* e;
    D_0034ecd0 = 0;
    ys_areadata_cost_max = 10000.0f;
    D_0034ecd4 = 0;
    D_0034ecec = 0;
    D_0034ecf0 = 0;
    ys_message_wall_msg_id = -1;
    D_0034ecc0 = -1;
    ys_area_hide_groups = 0;
    ys_areadata_cost = 0;
    D_0034ecd8 = 3;
    D_0034ecdc = 4;
    D_0034ece0 = 0;
    ys_player_camera_type = 0;
    ys_areadata_flags_on = 0;
    ys_areadata_flags_off = 0;
    ys_areadata_light = 0;
    YS__UNIT__ClearPlayer();
    if ((e = bar_find_named(ys_areadata_buffer, 13, FCC_3d0(str_areadata_chunk_map), 0)) != 0) { u32 chunk = e->data; chunk_find(chunk, set_ids[0]); }
    if ((e = bar_find_named(ys_areadata_buffer, 13, FCC_3d0(str_areadata_chunk_btl), 0)) != 0) { u32 chunk = e->data; chunk_find(chunk, set_ids[1]); }
    if ((e = bar_find_named(ys_areadata_buffer, 13, FCC_3d0(str_areadata_chunk_evt), 0)) != 0) { u32 chunk = e->data; chunk_find(chunk, set_ids[2]); }
    if (!D_0034ecd0) D_0034ecd0 = 0x280000;
    if (!D_0034ecd4) D_0034ecd4 = 0x100000;
    if (!D_0034ecec) D_0034ecec = 0x80000;
    if (!D_0034ecf0) D_0034ecf0 = 0x20000;
    bool big = set_ids[0] >= 51;
    if (big) {
        D_0034ecd8 = 0;
        D_0034ecdc = 0;
    }
    YS__HISTORY__next(ys_unit_group_table, D_0034ecd8);
    YS__HISTORY__next(fieldobj_mark_history, D_0034ecdc);
    bonus_level_set(ys_areadata_light);
    D_0034ecc0 = (D_0034ecc0 | ys_areadata_flags_on) & ~ys_areadata_flags_off;
}
#undef FCC_3d0
}  // namespace g8

// 182690 YS::AREADATA::CanAddCost
namespace g9 {
f32 YS__AREADATA__GetCostRest() asm("YS__AREADATA__GetCostRest");

// Returns whether the cost fits within the area's remaining object cost.
u32 func_00182690(f32 f12) asm("_ZN2YS8AREADATA10CanAddCostEf");
u32 func_00182690(f32 f12) {
    f32 f20 = f12;
    if (f20 <= YS__AREADATA__GetCostRest()) {  // global_float_diff
        return 1u;
    }
    return 0u;
}
}  // namespace g9

// 1826c8 YS::AREADATA::AddCost
namespace g10 {
extern f32 ys_areadata_cost asm("ys_areadata_cost");

// Adds to the area load cost.
void func_001826c8(f32 f12) asm("_ZN2YS8AREADATA7AddCostEf");
void func_001826c8(f32 f12) {
    f32 f0 = ys_areadata_cost;
    f0 = (f32)(f0 + f12);
    ys_areadata_cost = f0;
}
}  // namespace g10

// 1826e0: cost left
namespace g11 {
extern f32 ys_areadata_cost_max asm("ys_areadata_cost_max");
extern f32 ys_areadata_cost asm("ys_areadata_cost");

f32 YS__AREADATA__GetCostRest() asm("YS__AREADATA__GetCostRest");
f32 YS__AREADATA__GetCostRest() {  // global_float_diff
    return ys_areadata_cost_max - ys_areadata_cost;
}

// 1826f8: cost used / cost max
f32 YS__AREADATA__GetCostRatio(u32, u32, u32, u32, u32, u32, u32, u32) asm("YS__AREADATA__GetCostRatio");
f32 YS__AREADATA__GetCostRatio(u32, u32, u32, u32, u32, u32, u32, u32) {
    return ys_areadata_cost / ys_areadata_cost_max;
}
}  // namespace g11
