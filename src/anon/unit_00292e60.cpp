/*
 * System overview: menu background loading, party/weapon changes and Journal data.
 * What it does in the game: loads item and face images in the background for the menus, loads new
 * weapon models and party member data when they are changed in the menu, and holds the Journal's
 * data files, story log, diagram flags, world select page and report page.
 * Main classes: Tz::UnitLoad (ReadCallback/BackReadItem/BackReadFace/GetAddr/SetFname/isReading);
 * Tz::ChgWeapon (Init/Exit/LoadWeaponThread/Set/Update/isPause); Tz::ChgMember (Init/Exit/
 * ChkChangeMember/isLoadExec/isLoadFinish); Tz::JMData (MakeFname/LoadObjRequest/CacheAlloc);
 * Tz::JmInfo (Init/SetLeadData/GetStoryLog/isWorldOpen/isEnableDiagram); Tz::JmWorldSel (Setup/
 * Control/UpdateWorldName/GetId2Info/GetId2WorldName); Tz::JmReport (Init/Exit/Setup).
 * Connections: TASK_MANAGER for load threads, YS::OBJENTRY::ReadRequest, YS::PROGRESS::CheckFlag,
 * Tz::Jiminy (unit_002748a0.cpp), Tz::Select.
 */
// Linked unit 0x00292e60-0x002958b0 (Tz unit load, ChgMember, JmData, JmInfo, JmWorldSel).
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../tozawa/unitload.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../tozawa/chg_member.hpp"
#include "../tozawa/jm_data.hpp"
#include "../tozawa/jm_album.hpp"
#include "../tozawa/jm_info.hpp"
#include "../tozawa/file_address_layout.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../global/task.h"
#include "tiny_auto80_queue_objs.hpp"

// Globals reached by address (symbols for the shiftable build).
extern u32 SR_0035f4f4 asm("chg_member_member");
extern u32 SR_0035f570 asm("jm_info_init");
extern u32 SR_0035f574 asm("jm_info_data_file");
extern u8 SR_0035f4e2 asm("D_0035f4e2");
extern u8 SR_0035f4f0 asm("chg_weapon_pause");
extern u8 SR_0035f4f8 asm("chg_party_request_flag");
extern u8 SR_0035f4f9 asm("chg_member_load_exec");
extern u8 SR_0035f4fa asm("chg_member_init_info_set");
extern u8 SR_0035f581 asm("jm_world_sel_gra_created");
extern u8 SR_0035f591 asm("jm_report_panels_created");

// 00292e60 (gap: load-done callback)
namespace g00292e60 {
// Read request handed to the unit-load read callback.
struct UnitLoadReq {
    u32 field_0;
    s32 done;   // set to 1 by the callback
    u32 field_8;   // gets the callback's a1
    s32 field_c;   // callback does nothing when 0
};
extern s16 unit_load_queue_count asm("unit_load_queue_count");
extern u8 D_0035f4e2 asm("D_0035f4e2");
void unitload_queue_pop_front(void) asm("unitload_queue_pop_front");
s32 Tz__UnitLoad__ReadCallback(void) asm("Tz__UnitLoad__ReadCallback");
// Unit load callback: marks a request as done, pops it from the queue and starts the
// next read.
void cb(u32 a0, u32 a1, u8* a2) asm("D_00292e60");
void cb(u32 a0, u32 a1, u8* a2) {
    UnitLoadReq* r = (UnitLoadReq*)a2;
    if (r && r->field_c) {
        r->field_8 = a1;
        r->done = 1;
    }
    D_0035f4e2 = 0;
    unitload_queue_pop_front();
    if (unit_load_queue_count) Tz__UnitLoad__ReadCallback();
}
}  // namespace g00292e60

// 00292eb0 (was src/anon/batch_w47.cpp)
namespace n00292eb0 {
// 0028d068: moved to src/anon/unit_0028c878.cpp

s32 func_00293200(void) asm("func_00293200");
extern s16 unit_load_queue_count asm("unit_load_queue_count");
extern s32 unit_load_type asm("unit_load_type");
u8 Tz__UnitLoad__BackReadItem(void) asm("Tz__UnitLoad__BackReadItem");
u8 Tz__UnitLoad__BackReadFace(void) asm("Tz__UnitLoad__BackReadFace");
// Background load step: returns -1 while busy, else reads the next queued item or face picture.
/*TARGET 00292eb0*/
s32 Tz__UnitLoad__ReadCallback(void) asm("Tz__UnitLoad__ReadCallback");
s32 Tz__UnitLoad__ReadCallback(void) {
    if (func_00293200()) return -1;
    if (!unit_load_queue_count) return 0;
    if (!unit_load_type) return Tz__UnitLoad__BackReadItem();
    return Tz__UnitLoad__BackReadFace();
}
}  // namespace n00292eb0

// 00292f18 (was src/anon/batch_w91.cpp)
namespace n00292f18 {
// 00290198: moved to src/anon/unit_0028f1e0.cpp

// --- 00292f18
struct E16 { u32 a; u32 b; u32 c; u32 d; };
union GE91 { E16* p; u32 u; };
union GU91 { u32 v; u8 c; };
union GS91 { s32 v; u8 c; };
extern u32* unit_load_queue asm("unit_load_queue");
extern GE91 unit_load_cache asm("unit_load_cache");
extern GU91 unit_load_buffer asm("unit_load_buffer");
extern GS91 unit_load_slot_size asm("unit_load_slot_size");
extern u8 D_0035f4e2 asm("D_0035f4e2");
extern char str_itempic_item_imd_fmt[] asm("str_itempic_item_imd_fmt");
extern u8 D_00292e60[] asm("D_00292e60");
void sprintf(char*, char*, ...) asm("sprintf");
void YS__FILE__ReadBack(char*, u32, u8*, E16*) asm("YS__FILE__ReadBack");
// Starts a background read of the next queued item picture file into its cache slot.
/*TARGET 00292f18*/
u32 Tz__UnitLoad__BackReadItem(void) asm("Tz__UnitLoad__BackReadItem");
u32 Tz__UnitLoad__BackReadItem(void) {
    char buf[32];
    s32 v = *unit_load_queue;
    u32 lo = v & 0xffff;
    s32 hi = v >> 16;
    sprintf(buf, str_itempic_item_imd_fmt, lo);
    unit_load_cache.p[hi].a = lo;
    unit_load_cache.p[hi].b = 2;
    unit_load_cache.p[hi].d = unit_load_buffer.v + hi * unit_load_slot_size.v;
    unit_load_cache.p[hi].c = 0;
    YS__FILE__ReadBack(buf, unit_load_cache.p[hi].d, D_00292e60, &unit_load_cache.p[hi]);
    D_0035f4e2 = 1;
    return 0;
}
}  // namespace n00292f18

// 00292fe8 (was src/anon/batch_w249.cpp)
namespace n00292fe8 {
// 00192990: moved to src/yasui/libys/message.cpp
struct Ent292 { s32 a; s32 b; s32 c; s32 d; };
union G292p { Ent292* p; s32* q; void* v; s32 i; u8 c; };
extern G292p unit_load_fname asm("unit_load_fname");
extern G292p unit_load_queue asm("unit_load_queue");
extern G292p unit_load_cache asm("unit_load_cache");
extern G292p unit_load_slot_size asm("unit_load_slot_size");
extern G292p unit_load_buffer asm("unit_load_buffer");
extern u8 D_0035f4e2 asm("D_0035f4e2");
void strlen(void*) asm("strlen");
// strlen
void YS__FILE__ReadBack_2(void*, s32, s32, u16, void*, void*) asm("YS__FILE__ReadBack_2");
void func_00292e60(void) asm("func_00292e60");
// Starts a background read of the next queued face picture from the face file into its
// cache slot.
/*TARGET 00292fe8*/
s32 Tz__UnitLoad__BackReadFace(void) asm("Tz__UnitLoad__BackReadFace");
s32 Tz__UnitLoad__BackReadFace(void) {
    strlen(unit_load_fname.v);  // strlen
    s32 v = *unit_load_queue.q;
    s32 hi = v >> 16;
    s32 lo = v & 0xffff;
    unit_load_cache.p[hi].a = lo;
    unit_load_cache.p[hi].b = 2;
    unit_load_cache.p[hi].d = unit_load_buffer.i + hi * unit_load_slot_size.i;
    unit_load_cache.p[hi].c = 0;
    YS__FILE__ReadBack_2(unit_load_fname.v, unit_load_cache.p[hi].d, lo * unit_load_slot_size.i / 2048, unit_load_slot_size.i / 2048, (void*)func_00292e60, &unit_load_cache.p[hi]);
    D_0035f4e2 = 1;
    return 0;
}
}  // namespace n00292fe8

// 002930d8 (was src/anon/batch_w42.cpp)
namespace n002930d8 {
// 0028d008: moved to src/anon/unit_0028c878.cpp

// 002930d8: drop the first element of a global list
union Count293 { s16 n; u32 w; };
union List293 { u32* p; u32 w; };
extern Count293 unit_load_queue_count asm("unit_load_queue_count");
extern List293 unit_load_queue asm("unit_load_queue");
// Removes the first entry from the unit load queue.
/*TARGET 002930d8*/
void unitload_queue_pop_front(void) asm("unitload_queue_pop_front");
void unitload_queue_pop_front(void)
{
    s16 n = unit_load_queue_count.n;
    if (n == 0) return;
    if (n >= 2) {
        for (s32 i = 1; i < unit_load_queue_count.n; i++) unit_load_queue.p[i - 1] = unit_load_queue.p[i];
    }
    unit_load_queue_count.n--;
}
}  // namespace n002930d8

// 00293148 (was src/anon/batch_w46.cpp)
namespace n00293148 {
// 0028e350: moved to src/anon/unit_0028c878.cpp

// ---- 00293148
struct E293 { s32 id; u32 on : 1; u32 pad; u32 val; };
extern s32 unit_load_queue_max asm("unit_load_queue_max");
extern E293* unit_load_cache asm("unit_load_cache");
// Returns the loaded address of a background unit file by id, or 0 when it is not loaded.
/*TARGET 00293148*/
u32 Tz__UnitLoad__GetAddr(s32 id) asm("Tz__UnitLoad__GetAddr");
u32 Tz__UnitLoad__GetAddr(s32 id) {
    for (s32 i = 0; i < unit_load_queue_max; i++) {
        E293* e = &unit_load_cache[i];
        if ((u8)e->on && e->id == id) return e->val;
    }
    return 0;
}
}  // namespace n00293148

// 002931a8 (was src/anon/auto80_199_queue.cpp)
namespace n002931a8 {
/*TARGET 002931a8*/
// 002911f8: moved to src/anon/unit_00290f78.cpp

void Tz__UnitLoad__SetFname(u32 a0) asm("_Z22Tz__UnitLoad__SetFnamej");
// 002911f8: moved to src/anon/unit_00290f78.cpp

void Tz__UnitLoad__SetFname(u32 a0) {
    u32 s16 = a0;
    strlen();  // strlen
    if (strcmp(unit_load_fname, s16) != 0) {  // strcmp
        unitload_clear_table();
    }
    strcpy(unit_load_fname, s16);
}
}  // namespace n002931a8

// 00293200 (was src/tozawa/unitload.cpp)
namespace Tz { // method 00293200
u32 func_001688b8() asm("func_001688b8");
// Returns 1 while menu files are still being read (the loader is busy or the read flag
// SR_0035f4e2 is set), otherwise 0.
/*TARGET 00293200*/
u32 UnitLoad::isReading() {
    u32 result;
    if (func_001688b8() != 0) {
        goto set1;
    }
    result = 0;
    {
        u32 t6 = SR_0035f4e2;
        if (t6 == 0) {
            goto out;
        }
    }
set1:
    result = 1;
out:
    return result;
}
}  // Tz

// 00293240 (was src/anon/batch_wcx.cpp)
namespace n00293240 {
union GP { s16* p; s16 h; };
extern GP chg_weapon_req_table asm("chg_weapon_req_table");
extern GP chg_weapon_org_table asm("chg_weapon_org_table");
u32 func_00103570(void) asm("func_00103570");
s16* func_001063f0(s32, u32) asm("func_001063f0");
void Tz__ChgWeapon__ResetPause(void) asm("Tz__ChgWeapon__ResetPause");
// Sets up the weapon swap request and original tables (8 entries of 3 values, all -1)
// and resets the pause state.
/*TARGET 00293240*/
void Tz__ChgWeapon__Init(void) asm("Tz__ChgWeapon__Init");
void Tz__ChgWeapon__Init(void)
{
    chg_weapon_req_table.p = func_001063f0(48, func_00103570());
    chg_weapon_org_table.p = func_001063f0(48, func_00103570());
    for (s32 i = 0; i < 8; i++) {
        chg_weapon_req_table.p[i * 3 + 0] = -1;
        chg_weapon_req_table.p[i * 3 + 1] = -1;
        chg_weapon_req_table.p[i * 3 + 2] = -1;
        chg_weapon_org_table.p[i * 3 + 0] = -1;
        chg_weapon_org_table.p[i * 3 + 1] = -1;
        chg_weapon_org_table.p[i * 3 + 2] = -1;
    }
    Tz__ChgWeapon__ResetPause();
}
}  // namespace n00293240

// 002932f8 (was src/anon/auto80_199_queue.cpp)
namespace n002932f8 {
// Frees the weapon swap request and original tables and resets the pause state.
/*TARGET 002932f8*/
void Tz__ChgWeapon__Exit(void) asm("_Z19Tz__ChgWeapon__Exitv");
void Tz__ChgWeapon__Exit(void) {
    if (chg_weapon_req_table != 0) {
        func_00106450(chg_weapon_req_table);
        chg_weapon_req_table = 0;
    }

    if (chg_weapon_org_table != 0) {
        func_00106450(chg_weapon_org_table);
        chg_weapon_org_table = 0;
    }

    Tz__ChgWeapon__ResetPause();
}
}  // namespace n002932f8

// 00293350 (was src/anon/batch_w41.cpp)
namespace n00293350 {
// record408_alloc_init
// 0028ce38: moved to src/anon/unit_0028c878.cpp

u8* func_00103eb0(void) asm("func_00103eb0");
u32* TASK_MANAGER__create_thread(u32, u32, u32, void (*)(void), u32) asm("TASK_MANAGER__create_thread");
void Tz__ChgWeapon__LoadWeaponThread(void) asm("Tz__ChgWeapon__LoadWeaponThread");
// Starts the weapon change background load thread with three arguments.
/*TARGET 00293350*/
void chgweapon_start_load_thread(u32 a, u32 b, u32 c) asm("chgweapon_start_load_thread");
void chgweapon_start_load_thread(u32 a, u32 b, u32 c) {
    u32* r = TASK_MANAGER__create_thread(((Ta80Sys*)func_00103eb0())->task_mgr, 0, 0x222e0, Tz__ChgWeapon__LoadWeaponThread, 4096);
    r[1] = a;
    r[2] = b;
    r[3] = c;
}
}  // namespace n00293350

// 002933b8 (was src/anon/tiny_wrappers_more.cpp)
namespace n002933b8 {
u32 YS__PARTY__ChangeWeapon(u32, u32, u32, u32) asm("_Z23YS__PARTY__ChangeWeaponjjjj");
/*TARGET 002933b8*/
// 00292550: moved to src/anon/unit_00290f78.cpp

u32 Tz__ChgWeapon__LoadWeaponThread(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z31Tz__ChgWeapon__LoadWeaponThreadjjjj");
// 00292550: moved to src/anon/unit_00290f78.cpp

u32 Tz__ChgWeapon__LoadWeaponThread(u32 a0, u32 a1, u32 a2, u32 a3) {
    TASK* t = (TASK*)a0;
    return YS__PARTY__ChangeWeapon(a0, t->user[0], t->user[1], t->user[2]);
}
}  // namespace n002933b8

// 002933d8 (was src/anon/batch_w1598.cpp)
namespace n002933d8 {
// 0x0025f430: definition moved into src/anon/unit_0025da20.cpp

struct P6 { s16 x, y, z; };
extern P6* chg_weapon_req_table asm("chg_weapon_req_table");
union UP6 { P6* p; s16 h; };
extern UP6 D_0035f4ec_ asm("chg_weapon_org_table");
#define chg_weapon_org_table D_0035f4ec_.p
// Looks up a weapon change entry by the key pair (`a0`, `a1`) in a table and fills `a3`;
// probably used when a party member's weapon is changed in the menu.
/*TARGET 002933d8*/
void Tz__ChgWeapon__Set(s32 a0, s32 a1, s32 a2, P6* a3) asm("Tz__ChgWeapon__Set");
void Tz__ChgWeapon__Set(s32 a0, s32 a1, s32 a2, P6* a3) {  // table_find_pair
    s32 i;
    s32 found = -1;
    if (!a3) a3 = chg_weapon_req_table;
    for (i = 0; i < 8; i++) {
        if (a3[i].x == a0 && a3[i].y == a1) {
            a3[i].x = a0;
            a3[i].y = a1;
            a3[i].z = a2;
            found = i;
            break;
        }
    }
    if (found < 0) {
        for (i = 0; i < 8; i++) {
            if (a3[i].x < 0) {
                a3[i].x = a0;
                a3[i].y = a1;
                a3[i].z = a2;
                found = i;
                break;
            }
        }
    }
    if (a3 == chg_weapon_org_table) return;
    for (i = 0; i < 8; i++) {
        if (chg_weapon_org_table[i].x == a3[found].x && chg_weapon_org_table[i].y == a3[found].y && chg_weapon_org_table[i].z == a3[found].z) {
            a3[found].x = -1;
            a3[found].y = -1;
            a3[found].z = -1;
            return;
        }
    }
}
}  // namespace n002933d8
#undef chg_weapon_org_table

// 00293500 (was src/anon/batch_w1587.cpp)
namespace n00293500 {
extern u32 chg_weapon_org_table asm("chg_weapon_org_table");
u32 Tz__ChgWeapon__Set(u32 a0, u32 a1, u32 a2, u32 a3) asm("Tz__ChgWeapon__Set");
/*TARGET 00293500*/
// 0x00276fe8: definition moved into src/anon/unit_002748a0.cpp

void Tz__ChgWeapon__SetOrg(u32 a0, u32 a1, u32 a2) asm("Tz__ChgWeapon__SetOrg");
// 0x00276fe8: definition moved into src/anon/unit_002748a0.cpp

void Tz__ChgWeapon__SetOrg(u32 a0, u32 a1, u32 a2) { Tz__ChgWeapon__Set(a0, a1, a2, chg_weapon_org_table); }
}  // namespace n00293500

// 00293520 (was src/anon/batch_w95.cpp)
namespace n00293520 {
struct Vq {
    f32 x, y, z, w;
    Vq& operator=(const Vq& s) {
        if (this != &s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&s) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline Vq operator*(const Vq& a, f32 s) {
    Vq r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(s) : "$8", "memory");
    return r;
}
struct SeReq { s16 id; s16 pass; s16 arg; };
struct TaskInfo { u32 a; u32 name; };
// 0x00287910: definition moved into src/anon/unit_00286d28.cpp

extern u8 chg_weapon_pause asm("chg_weapon_pause");
union SeReqRef { SeReq* p; s16 h; };
extern SeReqRef chg_weapon_req_table asm("chg_weapon_req_table");
TaskInfo* func_00103eb0(void) asm("func_00103eb0");
s32 TASK_MANAGER__hasTask(u32, void (*)(void)) asm("TASK_MANAGER__hasTask");
// list_contains_id
void Tz__ChgWeapon__LoadWeaponThread(void) asm("Tz__ChgWeapon__LoadWeaponThread");
u32* func_001a8bd0(s32) asm("func_001a8bd0");
u32 func_001a8c10(u32*, s32) asm("func_001a8c10");
void chgweapon_start_load_thread(s16, s16, s16) asm("chgweapon_start_load_thread");
// Per-frame update of a weapon change in the menu: when the old load task is done,
// starts loading the new weapon model.
/*TARGET 00293520*/
void Tz__ChgWeapon__Update(void) asm("Tz__ChgWeapon__Update");
void Tz__ChgWeapon__Update(void) {
    if (chg_weapon_pause) return;
    if (TASK_MANAGER__hasTask(func_00103eb0()->name, Tz__ChgWeapon__LoadWeaponThread)) return;
    s32 id = func_001a8c10(func_001a8bd0(-1), 3);
    s32 found = -1;
    for (s32 pass = 0; pass < 2; pass++) {
        for (s32 i = 0; i < 8; i++) {
            if (chg_weapon_req_table.p[i].id == id) {
                chg_weapon_req_table.p[i].id = -1;
                chg_weapon_req_table.p[i].pass = -1;
                chg_weapon_req_table.p[i].arg = -1;
            } else if (chg_weapon_req_table.p[i].id >= 0 && chg_weapon_req_table.p[i].pass == pass) {
                found = i;
                break;
            }
        }
        if (found >= 0) break;
    }
    if (found >= 0) {
        chgweapon_start_load_thread(chg_weapon_req_table.p[found].id, chg_weapon_req_table.p[found].pass, chg_weapon_req_table.p[found].arg);
        chg_weapon_req_table.p[found].id = -1;
        chg_weapon_req_table.p[found].pass = -1;
        chg_weapon_req_table.p[found].arg = -1;
    }
}
}  // namespace n00293520

// 00293668 (was src/anon/batch_w44.cpp)
namespace n00293668 {
u8* func_00103eb0(void) asm("func_00103eb0");
s32 TASK_MANAGER__hasTask(void*, void*) asm("TASK_MANAGER__hasTask");
void Tz__ChgWeapon__LoadWeaponThread(void) asm("Tz__ChgWeapon__LoadWeaponThread");
// Tz::LoadDataIsFlushing(): true while load data is still being flushed.
// 00292630: moved to src/anon/unit_00292620.cpp

extern s16* chg_weapon_req_table asm("chg_weapon_req_table");
// Returns 1 while a weapon change is pending (the loader task is running or a change
// request is queued).
/*TARGET 00293668*/
s32 Tz__ChgWeapon__isExist(void) asm("Tz__ChgWeapon__isExist");
s32 Tz__ChgWeapon__isExist(void) {
    s32 r = 0;
    if (!TASK_MANAGER__hasTask((void*)((Ta80Sys*)func_00103eb0())->task_mgr, (void*)Tz__ChgWeapon__LoadWeaponThread)) {  // list_contains_id
        s16* p = chg_weapon_req_table;
        for (s32 i = 0; i < 8; i++, p += 3) {
            if (*p >= 0) { r = 1; break; }
        }
    } else {
        r = 1;
    }
    return r;
}
}  // namespace n00293668

// 002936d8 (was src/anon/batch_w1587.cpp)
namespace n002936d8 {
extern u8 chg_weapon_pause asm("chg_weapon_pause");
/*TARGET 002936d8*/
void Tz__ChgWeapon__SetPause(void) asm("Tz__ChgWeapon__SetPause");
void Tz__ChgWeapon__SetPause(void) { chg_weapon_pause = 1; }
}  // namespace n002936d8

// 002936e8 (was src/anon/tiny.cpp)
namespace n002936e8 {
/*TARGET 002936e8*/
// 0x0028b248: definition moved into src/anon/unit_00288b00.cpp

void Tz__ChgWeapon__ResetPause(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z25Tz__ChgWeapon__ResetPausejjjj");
// 0x0028b248: definition moved into src/anon/unit_00288b00.cpp

void Tz__ChgWeapon__ResetPause(u32 a0, u32 a1, u32 a2, u32 a3) {
    SR_0035f4f0 = (u8)0;
}
}  // namespace n002936e8

// 002936f8 (was src/anon/tiny.cpp)
namespace n002936f8 {
/*TARGET 002936f8*/
u32 Tz__ChgWeapon__isPause(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22Tz__ChgWeapon__isPausejjjj");
u32 Tz__ChgWeapon__isPause(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)(SR_0035f4f0);
}
}  // namespace n002936f8

// 00293708 (was src/anon/batch_w1590_g.cpp)
namespace n00293708 {
struct W1590C4 { u8 b[4]; };
u32 func_00103570(void) asm("func_00103570");
void* func_001063c0(s32, u32) asm("func_001063c0");
void YS__MEMBER__MEMBER(void*) asm("YS__MEMBER__MEMBER");
W1590C4* func_001a8bd0(s32) asm("func_001a8bd0");
extern W1590C4* chg_member_member asm("chg_member_member");
extern u8 chg_party_request_flag asm("chg_party_request_flag");
extern u8 chg_member_load_exec asm("chg_member_load_exec");
extern u8 chg_member_init_info_set asm("chg_member_init_info_set");
// Party change menu setup: resets its flags and makes a copy of the current party member
// list.
/*TARGET 00293708*/
void Tz__ChgMember__Init(void) asm("Tz__ChgMember__Init");
void Tz__ChgMember__Init(void) {
    W1590C4* p;
    chg_member_init_info_set = 1;
    chg_party_request_flag = 0;
    chg_member_load_exec = 0;
    p = (W1590C4*)func_001063c0(4, func_00103570());
    YS__MEMBER__MEMBER(p);
    chg_member_member = p;
    *p = *func_001a8bd0(-1);
}
}  // namespace n00293708

// 00293780 (was src/anon/tiny_auto80_queue.cpp)
namespace n00293780 {
// 0x00277070: definition moved into src/anon/unit_002748a0.cpp

extern "C" u32 func_00106450(...) asm("func_00106450");
// Party change screen exit: frees its memory.
/*TARGET 00293780*/
void Tz__ChgMember__Exit() asm("_Z19Tz__ChgMember__Exitv");
void Tz__ChgMember__Exit() {
    u32 p = SR_0035f4f4;
    if (p != 0) {
        func_00106450((void*)p);
        SR_0035f4f4 = 0;
    }
    SR_0035f4f8 = 0;
}
}  // namespace n00293780

// 002937c0 (was src/anon/batch_w60.cpp)
namespace n002937c0 {
extern u8 chg_party_request_flag asm("chg_party_request_flag");
extern u8 chg_member_load_exec asm("chg_member_load_exec");
extern u8 chg_member_init_info_set asm("chg_member_init_info_set");
s32 func_002938f0(void) asm("func_002938f0");
void func_00170320(s32) asm("func_00170320");
u8* func_00103eb0(void) asm("func_00103eb0");
void TASK_MANAGER__create_thread(u32, s32, u32, void (*)(), s32) asm("TASK_MANAGER__create_thread");
void func_00293848() asm("func_00293848");
/*TARGET 002937c0*/
// 0x00287430: definition moved into src/anon/unit_00286d28.cpp

void chgmember_start_load_thread(void) asm("chgmember_start_load_thread");
// 0x00287430: definition moved into src/anon/unit_00286d28.cpp

void chgmember_start_load_thread(void) {
    if (func_002938f0()) {
        chg_member_load_exec = 0;

    }
    if (chg_member_load_exec == 0) {
        chg_member_load_exec = 1;
        chg_party_request_flag = 0;
        chg_member_init_info_set = 0;
        func_00170320(5100);
        TASK_MANAGER__create_thread(((Ta80Sys*)func_00103eb0())->task_mgr, 0, 0x222e0, func_00293848, 4096);
    }
}
}  // namespace n002937c0

// 00293848 (gap: party member task)
namespace g00293848 {
u32* func_001a8bd0(s32) asm("func_001a8bd0");
s32 get_bits5_at(void*, s32) asm("get_bits5_at");
u32 party_info_get_entry_id(s32) asm("party_info_get_entry_id");
void YS__OBJENTRY__ReadRequest(u32, u32, u32) asm("YS__OBJENTRY__ReadRequest");
void func_00170888(u32) asm("func_00170888");
// Background task: requests the models of the current party members (four slots, skipping member
// id 18), then ends with func_00170888.
void task(u32 a0) asm("D_00293848");
void task(u32 a0) {
    u32* m = func_001a8bd0(-1);
    s32 i;
    for (i = 0; i < 4; i++) {
        if (get_bits5_at(m, i) != 18) {
            YS__OBJENTRY__ReadRequest(party_info_get_entry_id(i) | 0x20000000, 5100, 30);
        }
    }
    func_00170888(a0);
}
}  // namespace g00293848

// 002938e0 (was src/tozawa/chg_member.cpp)
namespace Tz { // method 002938e0
extern u8 chg_member_load_exec asm("chg_member_load_exec");
/*TARGET 002938e0*/
u32 ChgMember::isLoadExec() {
    (void)chg_member_load_exec;
    return (u32)(SR_0035f4f9);
}
}  // Tz

// 002938f0 (was src/tozawa/chg_member.cpp)
namespace Tz { // method 002938f0
extern u8 chg_member_load_exec asm("chg_member_load_exec");
u32 TASK_MANAGER__hasTask(...) asm("TASK_MANAGER__hasTask");
// list_contains_id
extern "C" u32 func_00103eb0(...) asm("func_00103eb0");
u32 YS__CACHE_BUFF__IsFlushing(...) asm("YS__CACHE_BUFF__IsFlushing");
extern u8 D_00293848 asm("D_00293848");
// Party change menu: returns true once its loading task and cache flush are done.
/*TARGET 002938f0*/
u32 ChgMember::isLoadFinish() {
    if (chg_member_load_exec == 0) {
        return 0;
    }
    if (TASK_MANAGER__hasTask(((Ta80Sys*)func_00103eb0())->task_mgr, (u32)&D_00293848) != 0) {  // list_contains_id
        return 0;
    }
    return (YS__CACHE_BUFF__IsFlushing() ^ 1) & 0xff;
}
}  // Tz

// 00293948 (was src/anon/batch_w110.cpp)
namespace n00293948 {
struct JmSrc { u8 pad[18]; u16 f18; u16 f20; };
JmSrc* get_data_1c7cc10(void) asm("get_data_1c7cc10");
struct ReqObj { u32 f0; u32 f4; u32 f8; u32 f12; };
struct SysA { u32 f0; u32 f4; };
struct Tbl16 { u8 pad[16]; u16 v[1]; };
extern u8 chg_party_request_flag asm("chg_party_request_flag");
extern void* chg_member_member asm("chg_member_member");
void* func_001a8bd0(s32) asm("func_001a8bd0");
void func_00170320(s32) asm("func_00170320");
s32 get_bits5_at(void*, s32) asm("get_bits5_at");
// get_bits5_at
void YS__MEMBER__swap(void*, s32, s32) asm("YS__MEMBER__swap");
// swap_bytes
s32 func_00253598(void) asm("func_00253598");
SysA* func_00103eb0(void) asm("func_00103eb0");
ReqObj* TASK_MANAGER__create_thread(u32, s32, s32, void*, s32) asm("TASK_MANAGER__create_thread");
u32 func_001a8c10(void*, s32) asm("func_001a8c10");
u32 func_0017e668(u32) asm("func_0017e668");
void func_00293b08(void) asm("func_00293b08");
/*TARGET 00293948*/
// Starts the party-change request once (flag chg_party_request_flag) when the slot setup differs.
u8 Tz__ChgMember__ChkChangeMember(void) asm("Tz__ChgMember__ChkChangeMember");
// Starts the party-change request once (flag chg_party_request_flag) when the slot setup differs.
u8 Tz__ChgMember__ChkChangeMember(void) {
    void* cur = func_001a8bd0(-1);
    if (chg_party_request_flag) return chg_party_request_flag;
    func_00170320(5100);
    chg_party_request_flag = 1;
    if (get_bits5_at(cur, 1) != get_bits5_at(chg_member_member, 1) && get_bits5_at(cur, 2) != get_bits5_at(chg_member_member, 2))
        YS__MEMBER__swap(cur, 1, 2);  // swap_bytes
    s32 k = get_bits5_at(cur, 3);  // get_bits5_at
    if (k != 18) {
        s32 i;
        for (i = 0; i < 4; i++) {
            if (i != 0 && get_bits5_at(chg_member_member, i) == k) break;
        }
        if (i != 3) {
            if (func_00253598()) {
                ReqObj* o = TASK_MANAGER__create_thread(func_00103eb0()->f4, 0, 0x222e0, (void*)func_00293b08, 6144);
                Tbl16* t = (Tbl16*)get_data_1c7cc10();  // get_data_1c7cc10
                u16 v = t->v[get_bits5_at(func_001a8bd0(-1), 3)];
                o->f4 = func_0017e668(func_001a8c10(func_001a8bd0(-1), i));
                o->f8 = v;
                o->f12 = func_001a8c10(func_001a8bd0(-1), i);
            } else {
                YS__MEMBER__swap(cur, i, 3);  // swap_bytes
            }
        }
    }
    return chg_party_request_flag;
}
}  // namespace n00293948

// 00293b08 (gap: member change task)
namespace g00293b08 {
u32* func_001a8bd0(s32) asm("func_001a8bd0");
void YS__CHANGEIN__CHANGEIN(void*, s32, s32, s32) asm("YS__CHANGEIN__CHANGEIN");
void YS__CHANGEIN__exec(void*, u8*) asm("YS__CHANGEIN__exec");
void party_move_member_to_last(u32*, s32) asm("party_move_member_to_last");
void func_00170888(u8*) asm("func_00170888");
// Weapon change task: when a form id is set, runs that form change (CHANGEIN) and calls
// func_00170888; then moves party member user[2] to the last slot.
void task(u8* p) asm("D_00293b08");
void task(u8* p) {
    u8 buf[16];
    TASK* task = (TASK*)p;
    s32 t = (s32)task->user[0];
    if (t) {
        YS__CHANGEIN__CHANGEIN(buf, 1, t, (s32)task->user[1]);
        YS__CHANGEIN__exec(buf, p);
        func_00170888(p);
    }
    party_move_member_to_last(func_001a8bd0(-1), (s32)task->user[2]);
}
}  // namespace g00293b08

// 00293b70 (was src/anon/batch_w11.cpp)
namespace n00293b70 {
// 0028cc08: moved to src/anon/unit_0028c878.cpp

u8* func_00103eb0(void) asm("func_00103eb0");
u8 TASK_MANAGER__hasTask(u32, void (*)(void)) asm("TASK_MANAGER__hasTask");
// list_contains_id
void func_00293b08(void) asm("func_00293b08");
u32 ChgMember_isExec(void) asm("_ZN2Tz9ChgMember18isExecChangeMemberEv");
/*TARGET 00293b70*/
u32 ChgMember_isExec(void) asm("_ZN2Tz9ChgMember18isExecChangeMemberEv");
u32 ChgMember_isExec(void) {
    return TASK_MANAGER__hasTask(((Ta80Sys*)func_00103eb0())->task_mgr, func_00293b08);  // list_contains_id
}
}  // namespace n00293b70

// 00293ba0 (was src/anon/tiny.cpp)
namespace n00293ba0 {
/*TARGET 00293ba0*/
u32 Tz__ChgMember__isInitInfo(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z25Tz__ChgMember__isInitInfojjjj");
u32 Tz__ChgMember__isInitInfo(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)(SR_0035f4fa);
}
}  // namespace n00293ba0

// 00293bb0 (was src/anon/tiny.cpp)
namespace n00293bb0 {
extern u32 chg_member_init_info_set asm("chg_member_init_info_set");
/*TARGET 00293bb0*/
// 0x0028b200: definition moved into src/anon/unit_00288b00.cpp

void Tz__ChgMember__SetInitInfo(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26Tz__ChgMember__SetInitInfojjjj");
// 0x0028b200: definition moved into src/anon/unit_00288b00.cpp

void Tz__ChgMember__SetInitInfo(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = (u32)((s32)1);
    *(u8*)&chg_member_init_info_set = (u8)v;
}
}  // namespace n00293bb0

// 00293bc0 (was src/tozawa/chg_member.cpp)
namespace Tz { // method 00293bc0
extern u32 chg_member_member asm("chg_member_member");
/*TARGET 00293bc0*/
// 0x00284048: definition moved into src/anon/unit_00283f50.cpp

void* ChgMember::GetMember() { return reinterpret_cast<void*>(chg_member_member); }
}  // Tz

// 00293bd0 (was src/anon/auto80_199_queue.cpp)
namespace n00293bd0 {
// Loads a Journal image file (name built from `a0` and `a1`) into the menu image cache.
/*TARGET 00293bd0*/
/*AMBIG*/ void func_00293bd0(u32 a0, u32 a1, u32 a2);
void func_00293bd0(u32 a0, u32 a1, u32 a2) {
    u8 buf[128];
    u32 v = a2 & 0xff;
    if (v == 0) {
        YS__CACHE_BUFF__IsFlushing();
    }
    Tz__JMData__MakeFname(buf, a0, a1);
    u32 msg = 5100;
    msg = (a0 != 0) ? 5101 : msg;
    func_00292568(buf, msg, v);
}
}  // namespace n00293bd0

// 00293c40 (was src/tozawa/jm_data.cpp)
namespace Tz { // method 00293c40
u32 func_00292630(...) asm("func_00292630");
u32 func_0016e920(...) asm("func_0016e920");
u32 YS__OBJENTRY__make_mdlx_path(...) asm("YS__OBJENTRY__make_mdlx_path");
void YS__CACHE_BUFF__remove_by_name(...) asm("YS__CACHE_BUFF__remove_by_name");
void YS__OBJENTRY__ReadRequest(...) asm("YS__OBJENTRY__ReadRequest");
extern u8 tz_load_data_flushing asm("tz_load_data_flushing");
// Journal: requests the model of object entry `a0`, removing its cached copy first when
// asked.
/*TARGET 00293c40*/
void JMData::LoadObjRequest(s32 a0, bool a1) {
    u32 flag = (u32)a1 & 0xff;
    func_00292630((u32)a0);
    if (flag != 0) {
        u32 v = func_0016e920((u32)a0 | 0x30000000);
        v = YS__OBJENTRY__make_mdlx_path(v, 0);
        YS__CACHE_BUFF__remove_by_name(v);
    }
    YS__OBJENTRY__ReadRequest((u32)a0 | 0x30000000, 5103, 30);
    tz_load_data_flushing = 1;
}
}  // Tz

// 00293cb8 (was src/anon/batch_w77.cpp)
namespace n00293cb8 {
extern const char* jiminy_bar_name[] asm("jiminy_bar_name");
extern const char* jiminy_ext_2ld asm("jiminy_ext_2ld");
extern const char* jiminy_ext_bin asm("jiminy_ext_bin");
void func_00253b30(char*, const char*) asm("func_00253b30");
void strcat(char*, const char*) asm("strcat");
// Builds a Journal data file name in `buf` from the file type `k` name, adding the name
// `s` and a .2ld or .bin extension for types 2-5.
/*TARGET 00293cb8*/
void Tz__JMData__MakeFname(char* buf, s32 k, const char* s) asm("Tz__JMData__MakeFname");
void Tz__JMData__MakeFname(char* buf, s32 k, const char* s)
{
    func_00253b30(buf, jiminy_bar_name[k]);
    if (k == 2 && s) {
        strcat(buf, s);
        strcat(buf, jiminy_ext_2ld);
    } else if (k == 3) {
        strcat(buf, s);
        strcat(buf, jiminy_ext_bin);
    } else if (k == 4) {
        strcat(buf, s);
        strcat(buf, jiminy_ext_2ld);
    } else if (k == 5) {
        strcat(buf, s);
        strcat(buf, jiminy_ext_bin);
    }
}
}  // namespace n00293cb8

// 00293d80 (was src/tozawa/jm_data.cpp)
namespace Tz { // method 00293d80
u32 func_00292690(...) asm("_ZN2Tz8LoadData5ClearEi");
// Clears a Journal data load slot, default id 5100.
/*TARGET 00293d80*/
u32 JMData::Clear(s32 which) {
    u32 r15 = (u32)which;
    u32 r4 = 5100u;
    if (r15 != 0u) r4 = r15;
    return func_00292690(r4);
}
}  // Tz

// 00293da0 (was src/tozawa/jm_data.cpp)
namespace Tz { // method 00293da0
u32 YS__CACHE_BUFF__RemoveByPriority(u32) asm("YS__CACHE_BUFF__RemoveByPriority");
/*TARGET 00293da0*/
u32 JMData::Destroy(s32 which) { return YS__CACHE_BUFF__RemoveByPriority((u32)which); }
}  // Tz

// 00293db8 (was src/tozawa/jm_data.cpp)
namespace Tz { // method 00293db8
void Tz__JMData__MakeFname(...) asm("Tz__JMData__MakeFname");
u32 func_002926a8(...) asm("func_002926a8");
// Builds a Journal data file name and allocates a cache entry for it.
/*TARGET 00293db8*/
u32 JMData::CacheAlloc(s32 a0, const char* a1) {
    u8 tmp[128];
    Tz__JMData__MakeFname(tmp, (u32)a0, (u32)a1);
    return func_002926a8(tmp);
}
}  // Tz

// 00293de8 (was src/tozawa/jm_album.cpp)
namespace Tz { // method 00293de8
extern u32 jm_album_image_names asm("jm_album_image_names");
/*TARGET 00293de8*/
u32 JmAlbum::GetImageName(u32 index) {
    return *(u32*)((u32)&jm_album_image_names + (index << 2));
}
}  // Tz

// 00293e00 (was src/anon/batch_w239.cpp)
namespace n00293e00 {
void* func_001063c0(s32, s32) asm("func_001063c0");
void func_002907c0(void*, s32, s32) asm("func_002907c0");
extern s32 jm_info_init asm("jm_info_init");
extern void* jm_info_data_file asm("jm_info_data_file");
extern u32* D_0035f578 asm("D_0035f578");
// Sets up the Journal info data: a 10-entry list and a cleared 16-word table.
/*TARGET 00293e00*/
void Tz__JmInfo__Init(s32 a) asm("Tz__JmInfo__Init");
void Tz__JmInfo__Init(s32 a) {
    jm_info_init = a;
    void* p = func_001063c0(24, jm_info_init);
    func_002907c0(p, jm_info_init, 10);
    jm_info_data_file = p;
    u32* q = (u32*)func_001063c0(64, jm_info_init);
    u32* t = q;
    for (s32 i = 15; i >= 0; i--) *t++ = 0;
    s32 j = 15;
    D_0035f578 = q;
    u32* r = *(u32* volatile*)&D_0035f578;
    for (; j >= 0; j--) *r++ = 0;
}
}  // namespace n00293e00

// 00293eb0 (was src/tozawa/jm_info.cpp)
namespace Tz { // method 00293eb0
extern u32 jm_info_init asm("jm_info_init");
extern u32 jm_info_data_file asm("jm_info_data_file");
extern u32 D_0035f578 asm("D_0035f578");
void LoadDataFree(...) asm("_ZdlPv");
/*TARGET 00293eb0*/
// 00290940: moved to src/anon/unit_0028f1e0.cpp

void JmInfo::Exit() {
    if (jm_info_data_file != 0) {
        if (IsLoaded(jm_info_data_file) != 0) {
            Unload(jm_info_data_file);
        }
    }
    if (jm_info_data_file != 0) {
        u32 p = jm_info_data_file;
        ((void (*)(u32))(((u32*)*(u32*)p)[1]))(p);  // vtable slot 1
        jm_info_data_file = 0;
    }
    if (D_0035f578 != 0) {
        LoadDataFree(D_0035f578);
        D_0035f578 = 0;
    }
    jm_info_init = 0;
}
}  // Tz

// 00293f40 (was src/anon/tiny_auto80_queue.cpp)
namespace n00293f40 {
// Allocates memory from the Journal info allocator (virtual slot 0) with the caller address as tag.
/*TARGET 00293f40*/
u32 jminfo_alloc(u32 a0) asm("_Z12jminfo_allocj");
u32 jminfo_alloc(u32 a0) {
    u32 obj = SR_0035f570;
    u32 vtbl = *(u32*)obj;
    u32 fn = *(u32*)vtbl;
    u32 ra = (u32)__builtin_return_address(0);
    return ((u32(*)(u32, u32, u32))fn)(obj, a0, ra);
}
}  // namespace n00293f40

// 00293f78 (was src/anon/batch_w17.cpp)
namespace n00293f78 {
typedef void (*VFn2)(void*, void*);
extern void* jm_info_init asm("jm_info_init");
// Frees memory from the Journal info allocator (virtual slot 1).
/*TARGET 00293f78*/
void jminfo_free(void* a) asm("jminfo_free");
void jminfo_free(void* a) {
    if (a) {
        void* o = jm_info_init;
        (*(VFn2*)((*(u8**)o) + 4))(o, a);
    }
}
}  // namespace n00293f78

// 00293fb0 (was src/tozawa/jm_info.cpp)
namespace Tz { // method 00293fb0
extern u32 jm_info_init asm("jm_info_init");
/*TARGET 00293fb0*/
u32 JmInfo::isInit() { return (jm_info_init != 0); }
}  // Tz

// 00293fc0 (was src/anon/batch_w18.cpp)
namespace n00293fc0 {
// 0x0026ec70: definition moved into src/anon/unit_0026c450.cpp

extern void* jm_info_data_file asm("jm_info_data_file");
void func_00290940(void*) asm("func_00290940");
u32 func_00293db8(u32, u32) asm("func_00293db8");
void Tz__MenuFile__buildData(void*, u32, u32) asm("Tz__MenuFile__buildData");
/*TARGET 00293fc0*/
void Tz__JmInfo__SetLeadData(void) asm("Tz__JmInfo__SetLeadData");
void Tz__JmInfo__SetLeadData(void) {
    func_00290940(jm_info_data_file);
    Tz__MenuFile__buildData(jm_info_data_file, func_00293db8(0, 0), 43);
}
}  // namespace n00293fc0

// 00294000 (was src/tozawa/jm_info.cpp)
namespace Tz { // method 00294000
/*TARGET 00294000*/
u32 JmInfo::GetData(s32 index) {
    u32 r5 = (u32)index;
    u32 r4 = SR_0035f574;
    return GetDataImpl(r4, r5);
}
}  // Tz

// 00294020 (was src/anon/batch_w1935.cpp)
namespace n00294020 {
typedef struct R3_w { u8 pad[4]; u16 id; u8 pad2[0x1e]; } R3_w;
typedef struct E5_w { u16 id; u8 pad[6]; } E5_w;
typedef struct R5_w { u8 pad[5]; s8 n; u8 pad2[2]; s32 off; } R5_w;
typedef struct T_w { u8 pad[8]; s32 n; u8 pad2[4]; } T_w;
T_w* func_00294000(s32) asm("func_00294000");
s32 func_00294368(R3_w*) asm("func_00294368");
s32 Tz__JmInfo__isEnableDiagramChara(R5_w*) asm("Tz__JmInfo__isEnableDiagramChara");
extern u32* D_0035f578 asm("D_0035f578");
// Fills the bits of the Journal diagram characters that are enabled into `bits`.
/*TARGET 00294020*/
void jm_diagram_get_enabled_bits(u32* bits) asm("jm_diagram_get_enabled_bits");
void jm_diagram_get_enabled_bits(u32* bits)
{
    if (bits == 0) bits = D_0035f578;
    T_w* t = func_00294000(3);
    R3_w* r3 = (R3_w*)(t + 1);
    u32* p = bits;
    for (s32 k = 15; k >= 0; k--) *p++ = 0;
    s32 i;
    u16 id;
    for (i = 0; i < t->n; i++) {
        if (func_00294368(&r3[i])) {
            id = r3[i].id;
            u32* w = bits + (id >> 5);
            *w |= 1 << (id & 0x1f);
        }
    }
    T_w* t5 = func_00294000(5);
    R5_w* r5 = (R5_w*)(t5 + 1);
    for (i = 0; i < t5->n; i++) {
        if (Tz__JmInfo__isEnableDiagramChara(&r5[i])) {
            E5_w* e = (E5_w*)((u8*)t5 + r5[i].off);
            for (s32 j = 0; j < r5[i].n; j++) {
                id = e[j].id;
                u32* w = bits;
                w += id >> 5;
                *w |= 1 << (id & 0x1f);
            }
        }
    }
}
}  // namespace n00294020

// 002941a8 (was src/tozawa/jm_info.cpp)
namespace Tz { // method 002941a8
// Journal: returns true if a world is open (worlds 16 and up always are, others need
// their progress flag).
/*TARGET 002941a8*/
u32 JmInfo::isWorldOpen(JmWorldDataInfo const* info) {
    u32 world = (u32)(s32)info->world;
    world = ((s32)world < (16));
    u32 result = 1u;
    if (world != 0u) {
        u32 r4 = (u32)info->progress_flag;
        result = YS::PROGRESS::CheckFlag((s32)r4);
    }
    return result;
}
}  // Tz

// 002941d8 (was src/tozawa/jm_info.cpp)
namespace Tz { // method 002941d8
// Journal info: returns whether a world shows its changed name, by checking the story
// progress flag stored for it (0 if none).
/*TARGET 002941d8*/
u32 JmInfo::isWorldChgName(JmWorldDataInfo const* info) {
    u32 result = 0u;
    u32 chgname_flag = (u32)info->chgname_flag;
    u32 r4 = chgname_flag;
    if (chgname_flag != 0u) {
        result = YS::PROGRESS::CheckFlag((s32)r4);
    }
    return result;
}
}  // Tz

// 00294208 (was src/anon/batch_w48.cpp)
namespace n00294208 {
// 0x00275f08: definition moved into src/anon/unit_002748a0.cpp

u8* func_00294000(s32) asm("func_00294000");
u8 func_002941d8(u8*) asm("func_002941d8");
// Journal: returns the story log entry for an id, or 0.
/*TARGET 00294208*/
s32 Tz__JmInfo__GetStoryLog(s32 id) asm("Tz__JmInfo__GetStoryLog");
s32 Tz__JmInfo__GetStoryLog(s32 id) {
    u8* t = func_00294000(0);
    s32 n = ((Tz::JmDataTable*)t)->count;
    u8* e = t + 16;
    for (s32 i = 0; i < n; i++, e += 16) {
        if (*(s8*)e == id) return func_002941d8(e);
    }
    return 0;
}
}  // namespace n00294208

// 00294268 (was src/tozawa/jm_info.cpp)
namespace Tz { // method 00294268
// Returns 1 when the Journal story entry's story progress flag is set.
/*TARGET 00294268*/
u32 JmInfo::isEnableStory(JmStoryDataInfo const* info) {
    u32 r4 = (u32)info->progress_flag;
    u32 result = YS::PROGRESS::CheckFlag((s32)r4);
    result = ((u32)0u < (u32)result);
    return result;
}
}  // Tz

// 00294288 (was src/anon/batch_wcx2.cpp)
// shared by the functions below (was copied into each namespace)
struct VecD;
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));

namespace n00294288 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
// ---- 00295158
u8* func_00294000(u32) asm("func_00294000");
// ---- 00294288
union UH_294288 { u16 h; u32 i; };
s32 func_00294268(u8*) asm("func_00294268");
// Finds the story title and text message ids for world `id` in the Journal story table
// (a default message when not found).
/*TARGET 00294288*/
void jminfo_get_story_msg_ids(s32 id, u32* a, u32* b) asm("jminfo_get_story_msg_ids");
void jminfo_get_story_msg_ids(s32 id, u32* a, u32* b) {
    u8* t = func_00294000(1);
    *b = 0x8adc;
    *a = 0x8adc;
    u8* base = t + 16;
    for (s32 i = 0; i < ((Tz::JmDataTable*)t)->count; i++) {
        u8* e = base + i * 12;
        if (*(s8*)e == id && func_00294268(e)) {
            *a = ((UH_294288*)(e + 4))->h;
            *b = ((UH_294288*)(e + 6))->h;
        }
    }
}
}  // namespace n00294288
#undef QCOPY

// 00294348 (was src/tozawa/jm_info.cpp)
namespace Tz { // method 00294348
// Returns 1 when the Journal album entry's story progress flag is set.
/*TARGET 00294348*/
u32 JmInfo::isEnableAlbum(JmAlbumDataInfo const* info) {
    u32 r4 = (u32)info->progress_flag;
    u32 result = YS::PROGRESS::CheckFlag((s32)r4);
    result = ((u32)0u < (u32)result);
    return result;
}
}  // Tz

// 00294368 (was src/tozawa/jm_info.cpp)
namespace Tz { // method 00294368
// Returns how many times the character in a Journal entry has been defeated (only for
// entries with the defeat count flag), else 0.
/*TARGET 00294368*/
u32 JmInfo::GetDefeatCnt(JmCharaDataInfo const* info) {
    u32 flags = (u32)info->flags;
    flags = (u32)(flags & 0x0800u);
    u32 result = 0u;
    if (flags != 0u) {
        u32 r4 = (u32)info->chara;
        result = GetCharaData(r4);
        u32 r16 = (u32)(*(u16*)((u32)result + (s32)(76)));
        result = JiminyGetBase();
        r4 = (u32)((s32)result + (9456));
        result = FindDefeatCount(r4, r16);
    }
    return result;
}
}  // Tz

// 002943b0 (was src/anon/auto200_999.cpp)
namespace n002943b0 {
extern u32* D_0035f578 asm("D_0035f578");
/*TARGET 002943b0*/
// 0x001aa6f0: definition moved into src/anon/unit_001a9130.cpp

u32 test_bit_global_array(u32 a0) asm("_Z21test_bit_global_arrayj");
// 0x001aa6f0: definition moved into src/anon/unit_001a9130.cpp

u32 test_bit_global_array(u32 a0) {  // test_bit_global_array
    u32 bit = ((Ta80BitIdx*)a0)->bit;
    return (D_0035f578[bit >> 5] & (1 << (bit & 31))) != 0;
}
}  // namespace n002943b0

// 002943e8 (was src/tozawa/jm_info.cpp)
namespace Tz { // method 002943e8
// Returns 1 when the Ansem Report entry is owned.
/*TARGET 002943e8*/
u32 JmInfo::isHaveAnsem(JmAnsemDataInfo const* info) {
    u32 r4 = (u32)info->id;
    u32 result = HasAnsemEntry(r4);
    result = ((u32)0u < (u32)result);
    return result;
}
}  // Tz

// 00294408 (was src/anon/batch_w40.cpp)
namespace n00294408 {
// 002914a8: moved to src/anon/unit_00290f78.cpp

s32 func_00181500(u16) asm("func_00181500");
s32 func_001a3570(u16) asm("func_001a3570");
// Returns 1 when a Journal diagram entry is enabled, by story flag or count, unless its block flag is set.
/*TARGET 00294408*/
s32 Tz__JmInfo__isEnableDiagram(u16* p) asm("Tz__JmInfo__isEnableDiagram");
s32 Tz__JmInfo__isEnableDiagram(u16* p) {
    s32 r = 0;
    if (((Tz::JmDiagramDataInfo*)p)->type != 2) { if (func_00181500(p[0])) r = 1; }
    else r = func_001a3570(p[0]) > 0;
    if (p[1] && func_00181500(p[1])) r = 0;
    return r;
}
}  // namespace n00294408

// 00294480 (was src/anon/batch_w25.cpp)
namespace n00294480 {
// 0x00284ea8: definition moved into src/anon/unit_00284220.cpp

s32 func_00181500(u16) asm("func_00181500");
s32 func_001a3570(u16) asm("func_001a3570");
// Journal: returns 1 if a character diagram entry is unlocked (by a story flag or a
// count).
/*TARGET 00294480*/
s32 Tz__JmInfo__isEnableDiagramChara(u16* o) asm("Tz__JmInfo__isEnableDiagramChara");
s32 Tz__JmInfo__isEnableDiagramChara(u16* o) {  // record_lookup_success
    s32 r = 0;
    if (((s8*)o)[6] != 2) {
        if (func_00181500(o[0])) r = 1;
    } else {
        r = func_001a3570(o[0]) > 0;
    }
    return r;
}
}  // namespace n00294480

// 002944d0 (was src/tozawa/jm_info.cpp)
namespace Tz { // method 002944d0
// Returns 1 when the Journal limit entry with this id is enabled.
/*TARGET 002944d0*/
u32 JmInfo::isEnableLimit(JmLimitDataInfo const* info) {
    u32 r4 = (u32)info->id;
    u32 result = GetLimitEntry(r4);
    r4 = result;
    result = IsLimitEnabled(r4);
    result = ((s32)0u < (s32)result);
    return result;
}
}  // Tz

// 002944f8 (was src/anon/batch_w1583_g.cpp)
namespace n002944f8 {
s32 func_00103570(void) asm("func_00103570");
s32 func_001063c0(s32, s32) asm("func_001063c0");
void func_0023f800(s32) asm("func_0023f800");
extern s32 jm_world_sel_layfile asm("jm_world_sel_layfile");
extern u8 jm_world_sel_file_requested asm("jm_world_sel_file_requested");
extern u8 jm_world_sel_gra_created asm("jm_world_sel_gra_created");
/*TARGET 002944f8*/
// 0x0027d450: definition moved into src/anon/unit_0027d2e8.cpp
void Tz__JmWorldSel__Init(void) asm("Tz__JmWorldSel__Init");
// 0x0027d450: definition moved into src/anon/unit_0027d2e8.cpp
void Tz__JmWorldSel__Init(void) {
    jm_world_sel_file_requested = 0;
    jm_world_sel_gra_created = 0;
    s32 r = func_001063c0(0x1C, func_00103570());
    func_0023f800(r);
    jm_world_sel_layfile = r;
}
}  // namespace n002944f8

// 00294550 (was src/anon/batch_w26.cpp)
namespace n00294550 {
extern u8 jm_world_sel_file_requested asm("jm_world_sel_file_requested");
extern u8 jm_world_sel_gra_created asm("jm_world_sel_gra_created");
extern void* jm_world_sel_layfile asm("jm_world_sel_layfile");
struct Obj { void (**vt)(Obj*); };
/*TARGET 00294550*/
// 0028e6c0: moved to src/anon/unit_0028c878.cpp

void Tz__JmWorldSel__Exit(void) asm("Tz__JmWorldSel__Exit");
// 0028e6c0: moved to src/anon/unit_0028c878.cpp

void Tz__JmWorldSel__Exit(void) {
    jm_world_sel_file_requested = 0;
    jm_world_sel_gra_created = 0;
    Obj* o = (Obj*)jm_world_sel_layfile;
    if (o) {
        o->vt[1](o);
        jm_world_sel_layfile = 0;
    }
}
}  // namespace n00294550

// 002945a0 (was src/anon/misc_2.cpp)
namespace n002945a0 {
/*TARGET 002945a0*/
// 0x0028b8d8: definition moved into src/anon/unit_00288b00.cpp

void Tz__JmWorldSel__FadeOutAll(void* self) asm("_Z26Tz__JmWorldSel__FadeOutAllPv");
// 0x0028b8d8: definition moved into src/anon/unit_00288b00.cpp

void Tz__JmWorldSel__FadeOutAll(void* self) {}
}  // namespace n002945a0

// 002945a8 (was src/anon/tiny_auto80_queue.cpp)
namespace n002945a8 {
u32 func_00274ac8(...) asm("_ZN2Tz6Jiminy13JmCommonLeaveEv");
u32 func_00287bc0(...) asm("func_00287bc0");
u32 Tz__JmWorldSel__LeaveAll(...) asm("Tz__JmWorldSel__LeaveAll");
// Journal world select: when no menu mode is running, closes all world select parts and
// clears its state flag.
/*TARGET 002945a8*/
u32 jmworldsel_leave_on_mode0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z25jmworldsel_leave_on_mode0jjjjjjjj");
u32 jmworldsel_leave_on_mode0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())func_00287bc0)();
    if (r2 == 0u) {
        r2 = ((u32(*)())Tz__JmWorldSel__LeaveAll)();
        r2 = ((u32(*)())func_00274ac8)();
        SR_0035f581 = (u8)0u;
    }
    return r2;
}
}  // namespace n002945a8

// 002945e8 (was src/anon/batch_w3805_nsamam.cpp)
namespace n002945e8 {
void func_00138c10(u8*, s32) asm("func_00138c10");
void func_00139620(u8*) asm("func_00139620");
void func_00275a80(void) asm("func_00275a80");
void Tz__Jiminy__SetMainFrameLRMess(s32, s32) asm("Tz__Jiminy__SetMainFrameLRMess");
void Tz__Jiminy__GetMainFrameLRMess(s32, s32*, s32*) asm("Tz__Jiminy__GetMainFrameLRMess");
u8* func_00276348(void) asm("func_00276348");
s8* func_00276568(void) asm("func_00276568");
void func_00276588(s32) asm("func_00276588");
u8* func_002766d0(void) asm("func_002766d0");
s32 func_00276c18(void) asm("func_00276c18");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_00287cc0(s32) asm("func_00287cc0");
void Tz__Select__SetItem(s32, s32, s32, s32, s32, s32, u16*, u16*) asm("Tz__Select__SetItem");
void select_clear_items(s32) asm("select_clear_items");
u8* func_002891b8(s32, s32) asm("func_002891b8");
void Tz__Select__SetCurrent(s32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
s32 func_0028af88(s32) asm("func_0028af88");
void func_0028af18(s32, s32) asm("func_0028af18");
void Tz__Select__SetSelectMax(s32, s32) asm("Tz__Select__SetSelectMax");
void obj_setup_from_args(s32, s32, s32) asm("obj_setup_from_args");
void Tz__Select__Set2DMode(s32, s32) asm("Tz__Select__Set2DMode");
void func_0028d8c0(u8*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
struct T294 { u8 pad[8]; s32 n; };
T294* func_00294000(s32) asm("func_00294000");
s32 func_002941a8(s8*) asm("func_002941a8");
void Tz__JmWorldSel__AdjustSelectorPos(void) asm("Tz__JmWorldSel__AdjustSelectorPos");
void Tz__JmWorldSel__FileAlloc(void) asm("Tz__JmWorldSel__FileAlloc");
void Tz__JmWorldSel__CreateGra(s32) asm("Tz__JmWorldSel__CreateGra");
s32 Tz__JmWorldSel__GetId2CurPos(s32) asm("Tz__JmWorldSel__GetId2CurPos");
void Tz__JmWorldSel__DrawUpdate(void) asm("Tz__JmWorldSel__DrawUpdate");
s32 Tz__JmNewInfo__isWorldNew(s32) asm("Tz__JmNewInfo__isWorldNew");
s32 Tz__JmNewInfo__isWorldHist(s32) asm("Tz__JmNewInfo__isWorldHist");
s32 Tz__JmComplete__isWorldComp(s32) asm("Tz__JmComplete__isWorldComp");
extern s32 jiminy_item_image asm("jiminy_item_image");
extern s32 jiminy_item_seq asm("jiminy_item_seq");
extern s32 D_0035f150 asm("D_0035f150");
extern u16 D150h asm("D_0035f150");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
extern s32 jiminy_layout asm("jiminy_layout");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 jm_world_sel_mark_seq_new asm("jm_world_sel_mark_seq_new");
extern s32 jm_world_sel_mark_seq_hist asm("jm_world_sel_mark_seq_hist");
struct Sub208 { u8 pad[184]; s32 flags; };
struct E408 { u8 pad[24]; Sub208 sub; u8 pad2[408 - 212]; };
struct B408 { u8 pad[30360]; E408 e[64]; };
// Sets up the Journal world select list: loads its file and fills one row per
// world the player has visited.
/*TARGET 002945e8*/
void Tz__JmWorldSel__Setup(void) asm("Tz__JmWorldSel__Setup");
void Tz__JmWorldSel__Setup(void)
{
    u16 arr[2][4];
    s32 a, b;
    s32 i = 0;
    T294* t;
    s8* ents;
    u8* w = func_00276348();
    u8* base = func_002766d0();
    func_00276588(0);
    select_clear_items(jiminy_list_sel);
    Tz__JmWorldSel__FileAlloc();
    func_00275a80();
    Tz__Jiminy__GetMainFrameLRMess(func_00287bc0(), &a, &b);
    Tz__Jiminy__SetMainFrameLRMess(a, b);
    t = func_00294000(0);
    ents = (s8*)t + 16;
    do {
        u16* p = (u16*)(i * 8 + (u32)arr);
        s32 j = 3;
        do {
            *p = D150h;
            j--;
            p++;
        } while (j >= 0);
        i++;
    } while (i < 2);
    u8* q = base;
    i = 0;
    s32 v2 = tz_menu_priority + 2;
    s32 v3 = tz_menu_priority + 3;
    do {
        Tz__Select__SetItem(jiminy_list_sel, i, jiminy_item_seq, jiminy_item_image, jiminy_layout, -1, arr[0], arr[1]);
        u8* o = func_002891b8(jiminy_list_sel, i++);
        func_00139620(o);
        func_0028dcc0(o, w);
        u8* e = q + 30360;
        func_0028d8c0(e, v2, jiminy_item_seq, jiminy_item_image, jiminy_layout, D_0035f150, -1, 0);
        func_0028dcc0(e, o);
        ((Sub208*)(q + 30360 + 24))->flags |= 8;
        e = q + 0xa998;
        q += 408;
        func_0028d8c0(e, v3, jiminy_item_seq, jiminy_item_image, jiminy_layout, D_0035f150, -1, 0);
        func_0028dcc0(e, o);
        { Sub208* s = (Sub208*)(e + 24); s->flags |= 8; }
    } while (i < 18);
    B408* bb = (B408*)base;
    s32 cnt = 0;
    s32 n = t->n;
    if (n > 0) {
        i = n;
        s8* e = ents;
        do {
            if (*e < 16) {
                s32 r = func_002941a8(e);
                s32 c = *e;
                if (r || func_00276c18()) {
                    func_00138c10(func_002891b8(jiminy_list_sel, cnt), 173);
                    ((DkSprite*)func_002891b8(jiminy_list_sel, cnt))->sq_num = -1;
                    if (r) {
                        if (Tz__JmNewInfo__isWorldNew(c)) func_00138c10((u8*)&bb->e[cnt + 32], Tz__JmNewInfo__isWorldHist(c) ? jm_world_sel_mark_seq_hist : jm_world_sel_mark_seq_new);
                        if (Tz__JmComplete__isWorldComp(c)) func_00138c10((u8*)&bb->e[cnt], 176);
                    }
                    cnt++;
                }
            }
            e += 16;
        } while (--i);
    }
    Tz__JmWorldSel__CreateGra(0);
    s32 c = *func_00276568();
    if (c < 0) c = 15;
    Tz__Select__SetCurrent(jiminy_list_sel, Tz__JmWorldSel__GetId2CurPos(c), 0, -1, -1);
    obj_setup_from_args(jiminy_list_sel, 6, 3);
    Tz__Select__Set2DMode(jiminy_list_sel, 1);
    Tz__Select__SetSelectMax(jiminy_list_sel, cnt);
    func_0028af18(jiminy_list_sel, func_0028af88(jiminy_list_sel) | 0x3000);
    Tz__JmWorldSel__AdjustSelectorPos();
    Tz__JmWorldSel__DrawUpdate();
    func_00287cc0(0);
}
}  // namespace n002945e8

// 00294998 (was src/anon/perm_00294998.cpp)
namespace n00294998 {
typedef unsigned char u8;
typedef signed int s32;
extern s32 jiminy_list_sel asm("jiminy_list_sel");
s32 func_0028afa8(s32) asm("_ZN2Tz6Select12GetSelectMaxEv");
u8 *func_002891b8(s32, s32) asm("_ZN2Tz6Select10GetItemPtrEi");
s32 func_0023aa78(u8 *) asm("_ZN2YI8SEQUENCE10GetParamCrEv");
s32 func_0023aa98(u8 *) asm("_ZN2YI8SEQUENCE10GetParamExEv");
void func_00138c68(u8 *, s32, s32) asm("_ZN2dk6Sprite12setOffsetPosEii");
inline int inline_fn(s32 arg0, int arg1)
{
  return arg0 + arg1;
}
// Adjusts the selector position of the Journal world select page to the current entry.
/*TARGET 00294998*/
void Tz__JmWorldSel__AdjustSelectorPos(void) asm("Tz__JmWorldSel__AdjustSelectorPos");
void Tz__JmWorldSel__AdjustSelectorPos(void)
{
  s32 row = 0;
  s32 n = func_0028afa8(jiminy_list_sel);
  s32 a = func_0023aa78(func_002891b8(jiminy_list_sel, 0) + 24);
  s32 b = func_0023aa98(func_002891b8(jiminy_list_sel, 0) + 24);
  s32 cols = (n < 7) ? (n) : (6);
  s32 x0;
  s32 rows = inline_fn((n % 6) != 0, n / 6);
  x0 = -((b * (cols - 1)) / 2);
  s32 y0 = -((a * (rows - 1)) / 2);
  s32 i;
  for (; row < rows; row++)
  {
    if (n < inline_fn(row * 6, 6))
    {
      x0 = -((b * ((n % 6) - 1)) / 2);
    }
    for (i = 0; i < cols; i++)
    {
      func_00138c68(func_002891b8(jiminy_list_sel, inline_fn(row * 6, i)), inline_fn(x0, i * b), y0 + (row * a));
    }

  }

}
}  // namespace n00294998

// 00294b80 (was src/anon/batch_w1584_g.cpp)
namespace n00294b80 {
extern u8 D_00295710[] asm("D_00295710");
s32 select_update_input(s32) asm("select_update_input");
s32 func_00287cd0() asm("func_00287cd0");
s32 Tz__Jiminy__isExistParent() asm("Tz__Jiminy__isExistParent");
s32 Tz__Jiminy__isExistSeqTbl() asm("Tz__Jiminy__isExistSeqTbl");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void jmworldsel_leave_on_mode0() asm("jmworldsel_leave_on_mode0");
s32 func_00292630() asm("func_00292630");
void func_00287c30() asm("func_00287c30");
void func_0028b0e0(s32) asm("func_0028b0e0");
void func_0028af18(s32, s32) asm("func_0028af18");
void Tz__Jiminy__LoadData(s32) asm("Tz__Jiminy__LoadData");
void func_002925c0() asm("func_002925c0");
s32 func_00276358() asm("func_00276358");
void Tz__Jiminy__SetParentSeqNum(s32, s32) asm("Tz__Jiminy__SetParentSeqNum");
void Tz__JmReport__Setup() asm("Tz__JmReport__Setup");
void Tz__JmCollection__Setup() asm("Tz__JmCollection__Setup");
void Tz__JmWorldSel__UpdateLoad() asm("Tz__JmWorldSel__UpdateLoad");
s32 func_00289310(s32) asm("func_00289310");
s32 state_is_150() asm("state_is_150");
void Tz__Jiminy__SetLoopMainFrame() asm("Tz__Jiminy__SetLoopMainFrame");
void func_00287c90(s32) asm("func_00287c90");
void jmworldsel_update_sel_mess() asm("jmworldsel_update_sel_mess");
void jmworldsel_show_help_48cb() asm("jmworldsel_show_help_48cb");
s32 Tz__MenuBase__PadSE(s32, s32, s32, void*, s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32) asm("func_00242848");
void func_00287da0() asm("func_00287da0");
s32 func_00288040() asm("func_00288040");
void global_zero_4dwords() asm("global_zero_4dwords");
void Tz__Jiminy__GetMainFrameLRMode(s32, s32*, s32*) asm("Tz__Jiminy__GetMainFrameLRMode");
void Tz__Jiminy__FadeOutHelp() asm("Tz__Jiminy__FadeOutHelp");
void func_00287c00(s32) asm("func_00287c00");
void func_00287cc0(s32) asm("func_00287cc0");
s32 Tz__JmWorldSel__GetCur2Id(s32) asm("Tz__JmWorldSel__GetCur2Id");
void jiminy_menu_info_set_field0(s32) asm("jiminy_menu_info_set_field0");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
s32 func_00287bc0() asm("func_00287bc0");
// Per-frame control of the Journal world select list: moves the cursor, loads
// the chosen world's data and goes back to the parent page.
/*TARGET 00294b80*/
void Tz__JmWorldSel__Control(void) asm("Tz__JmWorldSel__Control");
void Tz__JmWorldSel__Control(void) {
    s32 r = select_update_input(jiminy_list_sel);
    s32 st = func_00287cd0();
    s32 m = func_00287bc0();
    if (st == 2) {
        if (Tz__Jiminy__isExistParent() != 0 || Tz__Jiminy__isExistSeqTbl() != 0) {
            if (r != -1) {
                menu_pad_mask_add(0);
                jmworldsel_leave_on_mode0();
            }
            return;
        }
        if (func_00292630() != 0) return;
        jmworldsel_leave_on_mode0();
        func_00287c30();
        m = func_00287bc0();
        func_0028b0e0(jiminy_list_sel);
        func_0028af18(jiminy_list_sel, 0x73);
        Tz__Jiminy__LoadData(m);
        func_002925c0();
        Tz__Jiminy__SetParentSeqNum(func_00276358(), 0);
        if (m == st) {
            Tz__JmReport__Setup();
        } else if (m == 13) {
            Tz__JmCollection__Setup();
        }
        return;
    }
    Tz__JmWorldSel__UpdateLoad();
    if ((r != -1 || func_00289310(jiminy_list_sel) != 0) && state_is_150() == 0) {
        Tz__Jiminy__SetParentSeqNum(0, 2);
        Tz__Jiminy__SetLoopMainFrame();
    }
    if (st == 0 && state_is_150() != 0) {
        func_00287c90(1);
        jmworldsel_update_sel_mess();
        jmworldsel_show_help_48cb();
    }
    if (func_00242848(Tz__MenuBase__PadSE(r, func_00289310(jiminy_list_sel), 1, D_00295710, 1)) == 0) {
        s32 x;
        s32 a;
        s32 b0, b1;
        switch (r) {
        case -4:
        case -2:
            func_00287da0();
            break;
        case -1:
            break;
        case -9:
        case -8:
            Tz__Jiminy__GetMainFrameLRMode(m, &b0, &b1);
            if (r == -8) {
                x = b1;
                a = 0;
            } else {
                x = b0;
                a = 1;
            }
            Tz__Jiminy__SetParentSeqNum(a, 1);
            Tz__Jiminy__FadeOutHelp();
            func_00287c00(x);
            func_00287cc0(2);
            break;
        default:
            if (r >= 0) {
                r = Tz__JmWorldSel__GetCur2Id(r);
                jiminy_menu_info_set_field0(r);
                Tz__Jiminy__SetParentSeqNum(0, 1);
                Tz__Jiminy__FadeOutHelp();
                func_00287c00(r < 15 ? 2 : 13);
                func_00287cc0(2);
            }
            break;
        }
    }
    if (func_00288040() != 0) {
        global_zero_4dwords();
    }
}
}  // namespace n00294b80

// 00294e48 (was src/anon/batch_w47.cpp)
namespace n00294e48 {
extern u32 jm_world_sel_layfile asm("jm_world_sel_layfile");
extern u8 jm_world_sel_file_requested asm("jm_world_sel_file_requested");
void func_0023f900(u32) asm("func_0023f900");
s32 func_00292630(void) asm("func_00292630");
u32 func_00293db8(s32, s32) asm("func_00293db8");
void func_0023fa08(u32, u32) asm("func_0023fa08");
// Starts loading the Journal world select layout file when nothing else is loading.
/*TARGET 00294e48*/
void Tz__JmWorldSel__FileAlloc(void) asm("Tz__JmWorldSel__FileAlloc");
void Tz__JmWorldSel__FileAlloc(void) {
    func_0023f900(jm_world_sel_layfile);
    if (func_00292630()) return;
    func_0023fa08(jm_world_sel_layfile, func_00293db8(1, 0));
    jm_world_sel_file_requested = 1;
}
}  // namespace n00294e48

// 00294ea8 (was src/anon/auto80_199_queue.cpp)
namespace n00294ea8 {
// Journal world select: frees its layout file and data if loaded.
/*TARGET 00294ea8*/
void Tz__JmWorldSel__LeaveAll(void) asm("_Z24Tz__JmWorldSel__LeaveAllv");
void Tz__JmWorldSel__LeaveAll(void) {
    if (jm_world_sel_file_requested != 0) {
        if (func_0023f900(jm_world_sel_layfile) != 0) {
            layfile_free_data(jm_world_sel_layfile);
        }
    }
    func_00293d80(5101);
    jm_world_sel_file_requested = 0;
}
}  // namespace n00294ea8

// 00294f00 (was src/anon/batch_wcx2.cpp)
namespace n00294f00 {
// ---- 00294f00
extern bool jm_world_sel_file_requested asm("jm_world_sel_file_requested");
extern bool jm_world_sel_gra_created asm("jm_world_sel_gra_created");
void Tz__JmWorldSel__FileAlloc() asm("Tz__JmWorldSel__FileAlloc");
void Tz__JmWorldSel__CreateGra(u32) asm("Tz__JmWorldSel__CreateGra");
// Journal world select load step: allocates the file if needed, then creates the pictures once it has loaded.
/*TARGET 00294f00*/
void Tz__JmWorldSel__UpdateLoad() asm("Tz__JmWorldSel__UpdateLoad");
void Tz__JmWorldSel__UpdateLoad() {
    if (jm_world_sel_file_requested && jm_world_sel_gra_created) return;
    if (!jm_world_sel_file_requested) Tz__JmWorldSel__FileAlloc();
    if (jm_world_sel_file_requested && !jm_world_sel_gra_created) Tz__JmWorldSel__CreateGra(1);
}
}  // namespace n00294f00

// 00294f78 (was src/anon/batch_w3875_nsamam.cpp)
namespace n00294f78 {
extern u8 jm_world_sel_file_requested asm("jm_world_sel_file_requested");
extern u8 jm_world_sel_gra_created asm("jm_world_sel_gra_created");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 jiminy_layout asm("jiminy_layout");
extern s32 jm_world_sel_layfile asm("jm_world_sel_layfile");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
u8* func_002766d0() asm("func_002766d0");
u8* func_00294000(u32) asm("func_00294000");
s32 func_002941a8(u8*) asm("func_002941a8");
s32 func_00276c18() asm("func_00276c18");
s32 func_0023f1b0(s32) asm("func_0023f1b0");
s32 func_0023c4b8(s32, s32) asm("func_0023c4b8");
s32 func_0023f988(s32, s32) asm("func_0023f988");
void YI__IMAGE__Init(u8*, s32) asm("YI__IMAGE__Init");
void dk__Sprite__create(u8*, s32, s32, u8*, s32, s32) asm("dk__Sprite__create");
void func_00139620(u8*) asm("func_00139620");
u8* func_002891b8(s32, s32) asm("func_002891b8");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
// Creates the world pictures in the Journal world select: loads the image for each world
// and creates its sprite. `flag` probably forces a reload.
/*TARGET 00294f78*/
void Tz__JmWorldSel__CreateGra(u8 flag) asm("Tz__JmWorldSel__CreateGra");
void Tz__JmWorldSel__CreateGra(u8 flag) {
    u8* w = func_002766d0();
    if (!jm_world_sel_file_requested) return;
    if (jm_world_sel_gra_created) return;
    s32 v;
    s32 cnt = 0;
    u8* t = func_00294000(0);
    s32 n = ((Tz::JmDataTable*)t)->count;
    v = tz_menu_priority + 1;
    u8* base = t + 16;
    if (n > 0) {
    u8* e = base;
    u8* a = w + 0xDCA0;
    s32 c = n;
    u8* o = w;
    u8* a2 = a;
    do {
        if (*(s8*)e < 16) {
            s32 r = func_002941a8(e);
            if (r || func_00276c18()) {
                s32 k = *(s8*)e;
                if (r == 0) k = 16;
                s32 x = func_0023c4b8(func_0023f1b0(jiminy_layout), 2);
                YI__IMAGE__Init(a, func_0023f988(jm_world_sel_layfile, k));
                a[400] = 1;
                s32 q, m;
                if (flag) { q = 1; m = 2; } else { q = 2; m = -1; }
                u8* p = o + 0x4398;
                dk__Sprite__create(p, v, x, a2, q, 0);
                a += 416;
                ((DkSprite*)(o + 0x4398))->sq_num = m;
                func_00139620(p);
                a2 += 416;
                o[0x452d] = 1;
                ((DkSprite*)(o + 0x4398))->seq.flags.w |= 8;
                s32 cc = cnt++;
                o += 408;
                func_0028dcc0(p, func_002891b8(jiminy_list_sel, cc));
            }
        }
        e += 16;
    } while (--c);
    }
    jm_world_sel_gra_created = 1;
}
}  // namespace n00294f78

// 00295158 (was src/anon/batch_wcx2.cpp)
namespace n00295158 {
// ---- 00295158
u8* func_00294000(u32) asm("func_00294000");
s32 func_002941a8(u8*) asm("func_002941a8");
s32 func_00276c18() asm("func_00276c18");
// Returns the Journal world table index for list position `k`, counting only worlds that
// are open. -1 if none.
/*TARGET 00295158*/
s32 Tz__JmWorldSel__GetCur2Idx(s32 k) asm("Tz__JmWorldSel__GetCur2Idx");
s32 Tz__JmWorldSel__GetCur2Idx(s32 k) {
    s32 cnt = -1;
    s32 res = -1;
    u8* t = func_00294000(0);
    u8* base = t + 16;
    for (s32 i = 0; i < ((Tz::JmDataTable*)t)->count; i++) {
        u8* e = base + i * 16;
        if (*(s8*)e < 16 && (func_002941a8(e) || func_00276c18())) {
            cnt++;
            if (k == cnt) { res = i; break; }
        }
    }
    return res;
}
}  // namespace n00295158

// 00295228 (was src/anon/batch_w31.cpp)
namespace n00295228 {
u8* func_00294000(int) asm("func_00294000");
int Tz__JmWorldSel__GetCur2Idx(u32) asm("Tz__JmWorldSel__GetCur2Idx");
/*TARGET 00295228*/
// 0x00281f90: definition moved into src/anon/unit_00281cf0.cpp

s8 Tz__JmWorldSel__GetCur2Id(u32 x) asm("Tz__JmWorldSel__GetCur2Id");
// 0x00281f90: definition moved into src/anon/unit_00281cf0.cpp

s8 Tz__JmWorldSel__GetCur2Id(u32 x) {
    u8* base = func_00294000(0) + 16;
    return *(s8*)(base + Tz__JmWorldSel__GetCur2Idx(x) * 16);
}
}  // namespace n00295228

// 00295270 (was src/anon/batch_w1768.cpp)
namespace n00295270 {
typedef struct JmE { u16 a0, a2, a4, a6, a8, aa, ac, ae; } JmE;
u8* func_00294000(s32) asm("func_00294000");
s32 func_002941d8(JmE*) asm("func_002941d8");
s32 Tz__JmWorldSel__GetCur2Idx(s32) asm("Tz__JmWorldSel__GetCur2Idx");
// Returns the message id of a world's name in the Journal world list (two variants by
// `b` and unlock state).
/*TARGET 00295270*/
u16 Tz__JmWorldSel__UpdateWorldName(s32 a, u8 b) asm("Tz__JmWorldSel__UpdateWorldName");
u16 Tz__JmWorldSel__UpdateWorldName(s32 a, u8 b) {
    JmE* base = (JmE*)(func_00294000(0) + 16);
    a = Tz__JmWorldSel__GetCur2Idx(a);
    a = (s32)(base + a);
    if (b) {
        if (func_002941d8((JmE*)a)) return ((JmE*)a)->ac;
        return ((JmE*)a)->a6;
    }
    if (func_002941d8((JmE*)a)) return ((JmE*)a)->aa;
    return ((JmE*)a)->a4;
}
}  // namespace n00295270

// 002952f8 (was src/anon/batch_w79.cpp)
namespace n002952f8 {
struct E16 { s8 id; u8 pad[15]; };
struct T294 { u8 pad[8]; s32 n; u8 pad12[4]; struct E16 e[1]; };
struct T294* func_00294000(s32) asm("func_00294000");
s32 func_002941a8(void*) asm("func_002941a8");
s32 func_00276c18(void) asm("func_00276c18");
/*TARGET 002952f8*/
// 0x001d61b8: definition moved into src/anon/unit_001d4f40.cpp

s32 Tz__JmWorldSel__GetId2CurPos(s32 id) asm("Tz__JmWorldSel__GetId2CurPos");
// 0x001d61b8: definition moved into src/anon/unit_001d4f40.cpp

s32 Tz__JmWorldSel__GetId2CurPos(s32 id) {
    s32 i = 0;
    s32 k = -1;
    s32 r = -1;
    struct T294* t = func_00294000(0);
    struct E16* e = t->e;
    for (; i < t->n; i++) {
        if (e[i].id < 20 && (func_002941a8(&e[i]) != 0 || func_00276c18() != 0)) {
            k++;
            if (e[i].id == id) {
                r = k;
                break;
            }
        }
    }
    return r;
}
}  // namespace n002952f8

// 002953c8 (was src/anon/batch_w48.cpp)
namespace n002953c8 {
// 0x00275f08: definition moved into src/anon/unit_002748a0.cpp

u8* func_00294000(s32) asm("func_00294000");
struct E2953 { s8 id; u8 pad[15]; };
// Returns the Journal world list entry with id `id` (or the end of the list).
/*TARGET 002953c8*/
E2953* Tz__JmWorldSel__GetId2Info(s32 id) asm("Tz__JmWorldSel__GetId2Info");
E2953* Tz__JmWorldSel__GetId2Info(s32 id) {
    u8* t = func_00294000(0);
    s32 n = ((Tz::JmDataTable*)t)->count;
    E2953* e = (E2953*)(t + 16);
    s32 i;
    for (i = 0; i < n; i++) {
        if (e[i].id == id) break;
    }
    return &e[i];
}
}  // namespace n002953c8

// 00295430 (was src/anon/batch_wcx2.cpp)
namespace n00295430 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
// 0x001eaf50: definition moved into src/anon/unit_001e8ac8.cpp

// --------------------
struct E295430 { s8 key; u8 pad[3]; u16 a, b; u8 pad8[2]; u16 c, d; u8 pade[2]; };
struct T295430 { u8 pad[8]; s32 n; u8 pad2[4]; E295430 e[1]; };
T295430* func_00294000_295430(s32) asm("func_00294000");
s32 func_002941d8(E295430*) asm("func_002941d8");
// Returns the world name message id for world `key` from the Journal world table; `alt`
// picks the second name set, and an entry flag switches between the two names of each
// set.
/*TARGET 00295430*/
u16 Tz__JmWorldSel__GetId2WorldName(s32 key, u8 alt) asm("Tz__JmWorldSel__GetId2WorldName");
u16 Tz__JmWorldSel__GetId2WorldName(s32 key, u8 alt)
{
    T295430* t = func_00294000_295430(0);
    s32 idx = -1;
    E295430* e = t->e;
    for (s32 i = 0; i < t->n; i++) {
        if (e[i].key == key) {
            idx = i;
            break;
        }
    }
    if (alt) {
        E295430* r = &e[idx];
        return func_002941d8(r) ? r->d : r->b;
    } else {
        E295430* r = &e[idx];
        return func_002941d8(r) ? r->c : r->a;
    }
}
}  // namespace n00295430
#undef QCOPY

// 002954e0 (was src/anon/batch_w5.cpp)
namespace Tz { // method 002954e0
u32 Tz__JmWorldSel__GetId2Info(s32) asm("Tz__JmWorldSel__GetId2Info");
u8 func_002941a8(u32) asm("func_002941a8");
// 0x0026c9c8: definition moved into src/anon/unit_0026c450.cpp
class JmWorldSel { public: static u32 isWorldOpen(s32); };
/*TARGET 002954e0*/
u32 JmWorldSel::isWorldOpen(s32 world) {
    return func_002941a8(Tz__JmWorldSel__GetId2Info(world));
}
}  // Tz

// 00295508 (was src/anon/batch_w8018_g.c)
namespace n00295508 {
extern s32 jiminy_list_sel asm("jiminy_list_sel");
s32 jm_set_part_message(s32, s32, s32) asm("jm_set_part_message");
s32 jiminy_set_main_frame_mess(s32) asm("jiminy_set_main_frame_mess");
s32 func_002766d0() asm("func_002766d0");
s32 func_0028b040(s32) asm("func_0028b040");
s32 Tz__MenuUtil__MakeQuestionStr(s32, s32, s32) asm("Tz__MenuUtil__MakeQuestionStr");
s32 Tz__JmWorldSel__UpdateWorldName(s32, s32) asm("Tz__JmWorldSel__UpdateWorldName");
s32 func_002956c0(s32) asm("func_002956c0");
// Updates the Journal world select message: the world name, or "???" when the world is
// not open yet.
/*TARGET 00295508*/
void jmworldsel_update_sel_mess(void) asm("jmworldsel_update_sel_mess");
void jmworldsel_update_sel_mess(void) {
    s32 base = func_002766d0();
    s32 v = func_0028b040(jiminy_list_sel);
    s32 s2 = Tz__JmWorldSel__UpdateWorldName(v, 0);
    s32 p;
    if (func_002956c0(v) != 0) {
        jm_set_part_message(s2, base + 0x110A0, 0x40);
        return;
    }
    p = base + 0x110A0;
    p = Tz__MenuUtil__MakeQuestionStr(s2, p, 0x40);
    jiminy_set_main_frame_mess(p);
}
}  // namespace n00295508

// 002955a8 (was src/anon/batch_w85.cpp)
namespace n002955a8 {
// 002926c0: moved to src/anon/unit_00292620.cpp

extern void* jiminy_list_sel asm("jiminy_list_sel");
s32 func_0028afa8(void*) asm("func_0028afa8");
s32 func_0028b040(void*) asm("func_0028b040");
u8* func_002891b8(void*, s32) asm("func_002891b8");
void func_00138c10(void*, s32) asm("func_00138c10");
// Journal world select: marks only the selected row with the highlighted sequence.
/*TARGET 002955a8*/
void Tz__JmWorldSel__DrawUpdate(void) asm("Tz__JmWorldSel__DrawUpdate");
void Tz__JmWorldSel__DrawUpdate(void) {
    s32 i = 0;
    s32 n = func_0028afa8(jiminy_list_sel);
    s32 cur = func_0028b040(jiminy_list_sel);
    for (; i < n; i++) {
        if (((DkSprite*)func_002891b8(jiminy_list_sel, i))->anim == 172) func_00138c10(func_002891b8(jiminy_list_sel, i), 173);
        if (i == cur) func_00138c10(func_002891b8(jiminy_list_sel, i), 172);
    }
}
}  // namespace n002955a8

// 00295668 (was src/anon/tiny_auto80_queue.cpp)
namespace n00295668 {
void jmworldsel_update_sel_mess(...) asm("jmworldsel_update_sel_mess");
void Tz__JmWorldSel__DrawUpdate(...) asm("Tz__JmWorldSel__DrawUpdate");
u32 func_00289310() asm("_ZN2Tz6Select12isCursorMoveEv");
// Updates the Journal world select message and drawing when the cursor has moved.
/*TARGET 00295668*/
void jmworldsel_on_cursor_move() asm("_Z25jmworldsel_on_cursor_movev");
void jmworldsel_on_cursor_move() {
    if (func_00289310() == 0) {
        return;
    }
    jmworldsel_update_sel_mess();
    Tz__JmWorldSel__DrawUpdate();
}
}  // namespace n00295668

// 002956a0 (was src/anon/tiny_wrappers_more.cpp)
namespace n002956a0 {
u32 func_00276c50(u32, u32, u32, u32) asm("_Z13func_00276c50jjjj");
/*TARGET 002956a0*/
u32 jmworldsel_show_help_48cb(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z25jmworldsel_show_help_48cbjjjj");
u32 jmworldsel_show_help_48cb(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_00276c50(0x000048cbu, 0x00000000u, a2, a3);
}
}  // namespace n002956a0

// 002956c0 (was src/anon/batch_w29.cpp)
namespace n002956c0 {
s32 SelCheck(s32 i) asm("_ZN2Tz10JmWorldSel8SelCheckEi");
u8* func_00294000(u32) asm("func_00294000");
s32 Tz__JmWorldSel__GetCur2Idx(s32) asm("Tz__JmWorldSel__GetCur2Idx");
u8 func_002941a8(u8*) asm("func_002941a8");
/*TARGET 002956c0*/
// 0x00258a30: definition moved into src/anon/unit_002588e8.cpp

// 0028d140: moved to src/anon/unit_0028c878.cpp

s32 SelCheck(s32 i) asm("_ZN2Tz10JmWorldSel8SelCheckEi");
// 0x00258a30: definition moved into src/anon/unit_002588e8.cpp

// 0028d140: moved to src/anon/unit_0028c878.cpp

s32 SelCheck(s32 i) {
    u8* b = func_00294000(0) + 16;
    return func_002941a8(b + Tz__JmWorldSel__GetCur2Idx(i) * 16);
}
}  // namespace n002956c0

// 00295710 (was src/anon/batch_wcx.cpp)
namespace n00295710 {
s32 func_00287bc0(void) asm("func_00287bc0");
void Tz__Jiminy__GetMainFrameLRMode(u32, s32*, s32*) asm("Tz__Jiminy__GetMainFrameLRMode");
s32 func_00276568(void) asm("func_00276568");
s32 func_002956c0(s32) asm("func_002956c0");
// Returns whether Journal entry `a` can be selected: the two page tabs depend on the
// main frame mode and count, other entries use the entry check.
/*TARGET 00295710*/
s32 jiminy_entry_is_selectable(s32 a) asm("jiminy_entry_is_selectable");
s32 jiminy_entry_is_selectable(s32 a)
{
    s32 r = 0;
    u32 o = func_00287bc0();
    if ((u32)(a + 9) < 2) {
        s32 x, y;
        Tz__Jiminy__GetMainFrameLRMode(o, &x, &y);
        s32 v = a == -8 ? y : x;
        s32 c = *(s8*)func_00276568();
        if (v != 2) r = 1;
        else if ((u32)c < 15) r = 1;
    } else if (a >= 0) {
        r = func_002956c0(a);
    }
    return r;
}
}  // namespace n00295710

// 002957b8 (was src/anon/batch_w1589_g.cpp)
namespace n002957b8 {
s32 func_00103570(void) asm("func_00103570");
void* func_001063c0(s32, s32) asm("func_001063c0");
void func_0023f800(void*) asm("func_0023f800");
extern u8 jm_report_file_requested asm("jm_report_file_requested");
extern u8 jm_report_panels_created asm("jm_report_panels_created");
extern void* jm_report_layfile asm("jm_report_layfile");
// Journal report setup: creates its layout file object.
/*TARGET 002957b8*/
void Tz__JmReport__Init(void) asm("Tz__JmReport__Init");
void Tz__JmReport__Init(void)
{
    void* o;
    jm_report_file_requested = 0;
    jm_report_panels_created = 0;
    o = func_001063c0(28, func_00103570());
    func_0023f800(o);
    jm_report_layfile = o;
}
}  // namespace n002957b8

// 00295810 (was src/anon/batch_w27.cpp)
namespace n00295810 {
// 002908f0: moved to src/anon/unit_0028f1e0.cpp

extern u8 jm_report_file_requested asm("jm_report_file_requested");
extern u8 jm_report_panels_created asm("jm_report_panels_created");
extern void** jm_report_layfile asm("jm_report_layfile");
// Closes the Journal report screen and releases its file.
/*TARGET 00295810*/
void Tz__JmReport__Exit(void) asm("Tz__JmReport__Exit");
void Tz__JmReport__Exit(void) {
    jm_report_file_requested = 0;
    jm_report_panels_created = 0;
    if (jm_report_layfile) {
        (*(void (**)(void*))(*(u8**)jm_report_layfile + 4))(jm_report_layfile);
        jm_report_layfile = 0;
    }
}
}  // namespace n00295810

// 00295860 (was src/anon/misc_2.cpp)
namespace n00295860 {
/*TARGET 00295860*/
void Tz__JmReport__FadeOutAll(void* self) asm("_Z24Tz__JmReport__FadeOutAllPv");
void Tz__JmReport__FadeOutAll(void* self) {}
}  // namespace n00295860

// 00295868 (was src/anon/tiny_auto80_queue.cpp)
namespace n00295868 {
u32 func_00274ac8(...) asm("_ZN2Tz6Jiminy13JmCommonLeaveEv");
u32 func_00287bc0(...) asm("func_00287bc0");
u32 Tz__JmReport__LeaveAll(...) asm("Tz__JmReport__LeaveAll");
// Closes the Journal report screen when in mode 1 or 2.
/*TARGET 00295868*/
u32 jmreport_leave_on_mode1_2(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z25jmreport_leave_on_mode1_2jjjjjjjj");
u32 jmreport_leave_on_mode1_2(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())func_00287bc0)();
    r2 = (u32)((s32)r2 + (-1));
    r2 = ((u32)r2 < 0x00000002u);
    if (r2 != 0u) {
        r2 = ((u32(*)())Tz__JmReport__LeaveAll)();
        r2 = ((u32(*)())func_00274ac8)();
        SR_0035f591 = (u8)0u;
    }
    return r2;
}
}  // namespace n00295868


// 002958b0 (was whole asm src/anon/batch_w3949.s)
namespace n002958b0 {
u8* jm_parent(void) asm("_ZN2Tz6Jiminy9GetParentEv");
u8* jm_seqtbl(void) asm("_ZN2Tz6Jiminy9GetSeqTblEv");
void jm_cover(s32) asm("_ZN2Tz6Jiminy8SetCoverEi");
void jm_mainframe(void) asm("_ZN2Tz6Jiminy14SetupMainFrameEv");
void select_clear_items(s32) asm("select_clear_items");
void Tz__JmReport__FileAlloc(void) asm("Tz__JmReport__FileAlloc");
void Tz__Jiminy__GetMainFrameLRMess(s32, s32*, s32*) asm("Tz__Jiminy__GetMainFrameLRMess");
void Tz__Jiminy__SetMainFrameLRMess(s32, s32) asm("Tz__Jiminy__SetMainFrameLRMess");
s32 Tz__JmWorldSel__GetId2WorldName(s32, s32) asm("Tz__JmWorldSel__GetId2WorldName");
void jm_set_part_message(s32) asm("jm_set_part_message");
void pz_cfo(void*, s32, s32, s32, s32, s32, s32, s32) asm("_ZN2Tz5Pause16CreateFadeObjectEz");
void obj_xyoff(void*) asm("_ZN2dk5Obj2D17getSeqPraramXYOffEv");
void mc_as(void*, void*) asm("_ZN2Tz10MenuCursor12AttachSpriteEz");
s32 yi_cr(void*) asm("_ZN2YI8SEQUENCE10GetParamCrEv");
void sel_set(s32) asm("_ZN2Tz8Selector8SetStateEi");
s32 mb_mode(void) asm("_ZN2Tz8MenuBase7GetModeEv");
s32 jm_curpos(s32) asm("_ZN2Tz6Jiminy9GetCurPosEi");
void jm_savecur(s32, s32, s32) asm("_ZN2Tz6Jiminy10SaveCurPosEiii");
s8* jm_info(void) asm("_ZN2Tz6Jiminy11GetMenuInfoEv");
u32 sel_gen(s32) asm("_ZN2Tz6Select15GetEnableButtonEv");
void sel_sen(s32, u32) asm("_ZN2Tz6Select15SetEnableButtonEj");
void jr_draw(void) asm("_ZN2Tz8JmReport10DrawUpdateEPNS_6SelectEii");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 jiminy_item_seq asm("jiminy_item_seq");
extern s32 jiminy_item_image asm("jiminy_item_image");
extern s32 jiminy_layout asm("jiminy_layout");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
struct Obj { u8 pad[408]; void* x198; u8 pad2[8]; s32 x1a4; u8 pad3[4]; s32 x1ac; s32 x1b0; u8 pad4[4]; };
void Tz__Select__SetItem(s32, s32, s32, s32, s32, s32, s16*, s16*) asm("Tz__Select__SetItem");
Obj* sel_item(s32, s32) asm("_ZN2Tz6Select10GetItemPtrEi");
void reset_alpha(void*) asm("_ZN2dk5Obj2D17resetSeqAlphaOnlyEv");
void set_off(Obj*, s32, s32) asm("_ZN2dk6Sprite12setOffsetPosEii");
void mc_create(void*, s32, s32, s32, s32, s32, s32, s32, s32) asm("_ZN2Tz10MenuCursor6CreateEz");
void Tz__Select__SetCurrent(s32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void Tz__JmReport__CreateGra(s32) asm("Tz__JmReport__CreateGra");
void jmreport_set_story_mess(void) asm("jmreport_set_story_mess");
void Tz__JmReport__SetupSelMess(void) asm("Tz__JmReport__SetupSelMess");
struct Cur { u8 pad[432]; s32 x1b0; };
// Sets up the Journal report page: loads its file, sets the main frame text
// and world name, and creates the list.
/*TARGET 002958b0*/
void Tz__JmReport__Setup(void) asm("Tz__JmReport__Setup");
void Tz__JmReport__Setup(void) {
    s16 h[2][4];
    s32 a, b;
    s32 i = 0;
    s32 cr;
    u8* par = jm_parent();
    u8* seq = jm_seqtbl();
    u8* A;
    u8* B;
    jm_cover(1);
    select_clear_items(jiminy_list_sel);
    Tz__JmReport__FileAlloc();
    jm_mainframe();
    Tz__Jiminy__GetMainFrameLRMess(mb_mode(), &a, &b);
    Tz__Jiminy__SetMainFrameLRMess(a, b);
    jm_set_part_message(Tz__JmWorldSel__GetId2WorldName(*jm_info(), 0));
    for (i = 0; i < 2; i++)
        for (s32 j = 0; j < 4; j++) h[i][j] = 3;
    s32 n = tz_menu_priority - 1;
    pz_cfo(seq, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, 159, -1, 0);
    i = 0;
    obj_xyoff(seq);
    mc_as(seq, par);
    A = seq + 816;
    pz_cfo(A, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, 169, -1, 0);
    obj_xyoff(A);
    mc_as(A, par);
    B = seq + 1632;
    mc_create(B, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, 167, -1, -1, 0);
    reset_alpha(B);
    mc_as(B, par);
    Cur* c1 = (Cur*)(seq + 2068);
    mc_create(c1, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, 3, -1, -1, 0);
    obj_xyoff(c1);
    mc_as(c1, B);
    c1->x1b0 = 2;
    u8* c2 = seq + 2504;
    mc_create(c2, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, 168, -1, -1, 0);
    reset_alpha(c2);
    mc_as(c2, par);
    Cur* c3 = (Cur*)(seq + 2940);
    mc_create(c3, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, 3, -1, -1, 0);
    obj_xyoff(c3);
    mc_as(c3, c2);
    c3->x1b0 = 2;
    cr = yi_cr(seq + 24);
    n = tz_menu_priority;
    for (i = 0; i < 9; i++) {
        Tz__Select__SetItem(jiminy_list_sel, i, jiminy_item_seq, jiminy_item_image, jiminy_layout, -1, h[0], h[1]);
        Obj* it = sel_item(jiminy_list_sel, i);
        obj_xyoff(it);
        mc_as(it, seq);
        set_off(it, 0, i * cr);
        u8* e = seq + 30360 + i * 408;
        pz_cfo(e, n + 1, jiminy_item_seq, jiminy_item_image, jiminy_layout, 3, -1, 0);
        mc_as(e, it);
        e = seq + 0xa998 + i * 408;
        pz_cfo(e, n + 2, jiminy_item_seq, jiminy_item_image, jiminy_layout, 3, -1, 0);
        mc_as(e, it);
    }
    Tz__JmReport__CreateGra(0);
    Tz__Select__SetCurrent(jiminy_list_sel, jm_curpos(mb_mode()), 0, -1, -1);
    jm_savecur(mb_mode(), 0, 0);
    jmreport_set_story_mess();
    Tz__JmReport__SetupSelMess();
    sel_sen(jiminy_list_sel, sel_gen(jiminy_list_sel) | 0x3000);
    jr_draw();
    sel_set(0);
}
}  // namespace n002958b0
