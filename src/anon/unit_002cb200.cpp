/*
 * System overview: world map Gummi points (dk::WM_GUMI, a YS::WORLDPOINT) and the landing list.
 * What it does in the game: the WM_GUMI constructors (two copies) set up the world point and pick
 *   its value from a table by part number; showCheck shows or hides the Gummi Ship symbol from its
 *   table entry; dk::WM_LANDING_LIST builds the list of reachable landing points of a type and
 *   returns the count.
 * Globals: dk_wm_gumi_part_table (the landing point table). Connections: the landing menu (unit_002c3638.cpp).
 */
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../taito/path.hpp"
#include "../yasui/libys/obj_obj.h"

// dk::WM_GUMI (a YS::WORLDPOINT object on the world map).
struct WmGumi : YsObj {
    u8 pad_0x9b4[0x48];
    s32 field_9fc;          // 0x9fc value from dk_wm_gumi_part_table for the object's part number
};
YS_OBJ_CHECK(WmGumi, field_9fc, 0x9fc);

// dk_wm_gumi_part_table rows (9 of 12 bytes).
struct WmGumiRow { s32 key; s32 entry; s32 val; };

// ---- 002cb200 from src/anon/batch_w1938_nsa.cpp
namespace n002cb200 {
struct W1938Info { u8 a; u8 b; u8 c[6]; s16 d; };
struct W1938Slot { s32 x0; s32 x4; s32 x8; u8 pad[0x1b0 - 12]; u32 flags; W1938Info info; u8 pad2[2]; };
struct W1938Mgr { W1938Slot slots[8]; s32 max; };
struct W1938Entry { u8 id; u8 type; u8 slot; u8 pad; };
struct W1938List { s32 x0; s32 count; W1938Entry e[1]; };
W1938List* YS__LANDING__GetList(void) asm("YS__LANDING__GetList");
s32 worldpoint_get_state(u8) asm("worldpoint_get_state");
W1938Info YS__WORLDPOINT__GetArea(u8) asm("YS__WORLDPOINT__GetArea");
s32 func_0019f880(u8, s32) asm("func_0019f880");
s32 func_002f18c8(W1938Entry*) asm("func_002f18c8");
s32 worldpoint_show_area_message(u8) asm("worldpoint_show_area_message");
// Builds the list of landing points for the world map: walks the landing table of the
// given `type` and writes the ids of the reachable points to `out`. Returns the count.
s32 dk__WM_LANDING_LIST__createLandingList(W1938Mgr* m, s32 type, s32* out) asm("dk__WM_LANDING_LIST__createLandingList");
s32 dk__WM_LANDING_LIST__createLandingList(W1938Mgr* m, s32 type, s32* out) {
    s32 n;
    s32 i;
    W1938List* l = YS__LANDING__GetList();
    n = 0;
    m->max = 0;
    for (i = 0; i < l->count; i++) {
        W1938Entry* e = &l->e[i];
        if (e->type == type) {
            s32 r = worldpoint_get_state(e->id);
            if (r) {
                if (m->max < e->slot) m->max = e->slot;
                W1938Slot* s = &m->slots[e->slot - 1];
                W1938Slot* t = &m->slots[e->slot];
                t[-1].flags |= 2;
                t[-1].info = YS__WORLDPOINT__GetArea(e->id);
                t[-1].x0 = func_0019f880(s->info.b, type);
                s->x8 = func_002f18c8(e);
                if (r == 2) {
                    t[-1].flags |= 1;
                    s->x4 = worldpoint_show_area_message(e->id);
                }
                n++;
            }
        }
    }
    *out = m->max;
    return n;
}
}  // namespace n002cb200

// ---- 002cb378 gap: C2 copy of the 0x2cb3f8 ctor
namespace n002cb378 {
extern WmGumiRow dk_wm_gumi_part_table[9] asm("dk_wm_gumi_part_table");
extern u8 dk_wm_gumi_vtable asm("dk_wm_gumi_vtable");
void wp_ctor_w1672(u8*, u32, u32, u32, u32) asm("dk__WM_OBJ__WM_OBJ_base");
s32 get_part_num_w1672(u8*) asm("_ZN2YS3OBJ12get_part_numEv");
// World map Gummi point constructor copy: sets up the world point and picks its value
// from a table by part number.
void func_002cb378(u8* p, u32 a1, u32 a2) asm("func_002cb378");
void func_002cb378(u8* p, u32 a1, u32 a2) {
    wp_ctor_w1672(p, a1, 5, a2, 1);
    ((WmGumi*)p)->field_9fc = 0;
    *(u32*)p = (u32)&dk_wm_gumi_vtable;
    s32 n = get_part_num_w1672(p);
    for (s32 i = 0; i < 9; i++) {
        if (n == dk_wm_gumi_part_table[i].key) { ((WmGumi*)p)->field_9fc = dk_wm_gumi_part_table[i].val; break; }
    }
}
}  // namespace n002cb378

// ---- 002cb3f8 from src/anon/batch_w1672.cpp
namespace n002cb3f8 {
extern WmGumiRow dk_wm_gumi_part_table[9] asm("dk_wm_gumi_part_table");
extern u8 dk_wm_gumi_vtable asm("dk_wm_gumi_vtable");
void wp_ctor_w1672(u8*, u32, u32, u32, u32) asm("dk__WM_OBJ__WM_OBJ_base");
s32 get_part_num_w1672(u8*) asm("_ZN2YS3OBJ12get_part_numEv");
// World map Gummi point constructor: sets up the world point and picks its value from a
// table by part number.
void dk__WM_GUMI__WM_GUMI(u8* p, u32 a1, u32 a2) asm("dk__WM_GUMI__WM_GUMI");
void dk__WM_GUMI__WM_GUMI(u8* p, u32 a1, u32 a2) {
    wp_ctor_w1672(p, a1, 5, a2, 1);
    ((WmGumi*)p)->field_9fc = 0;
    *(u32*)p = (u32)&dk_wm_gumi_vtable;
    s32 n = get_part_num_w1672(p);
    for (s32 i = 0; i < 9; i++) {
        if (n == dk_wm_gumi_part_table[i].key) { ((WmGumi*)p)->field_9fc = dk_wm_gumi_part_table[i].val; break; }
    }
}
}  // namespace n002cb3f8

// ---- 002cb478 gap: base call, then the 0x2cb4a0 update
namespace n002cb478 {
void dk__WM_OBJ___OVR_pre_exec(u8*) asm("dk__WM_OBJ___OVR_pre_exec");
void dk__WM_GUMI__showCheck(u8*) asm("_Z22dk__WM_GUMI__showCheckj");
void func_002cb478(u8* p) asm("func_002cb478");
void func_002cb478(u8* p) {
    dk__WM_OBJ___OVR_pre_exec(p);
    dk__WM_GUMI__showCheck(p);
}
}  // namespace n002cb478

// ---- 002cb4a0 from src/anon/auto80_199_queue.cpp
namespace n002cb4a0 {
// Shows or hides the Gummi Ship symbol on the world map depending on its table entry
// state.
void dk__WM_GUMI__showCheck(u32 a0) asm("_Z22dk__WM_GUMI__showCheckj");
void dk__WM_GUMI__showCheck(u32 a0) {
    u32 s0 = a0;
    u32 v0 = func_0016a070(a0);

    u8* p = &dk_wm_gumi_part_table;
    u8* end = p + 108;

    while (1) {
        u32 t7 = *(u32*)p;
        if (v0 == t7) {
            u8* obj = table_entry_ptr_b(((WmGumiRow*)p)->entry);                      
            if (*(u8*)obj < 2) {
                dk__WM_OBJ__hide_obj(s0);
                return;
            }
            dk__WM_OBJ__show_obj(s0);
            return;
        }

        p = p + 12;
        if ((s32)(u32)p < (s32)(u32)end) {
            continue;
        }
        return;
    }
}
}  // namespace n002cb4a0

// ---- 002cb528 gap: getter
namespace n002cb528 {
s32 func_002cb528(WmGumi* p) asm("func_002cb528");
s32 func_002cb528(WmGumi* p) {
    return p->field_9fc;
}
}  // namespace n002cb528

// ---- 002cb530 from src/anon/tiny.cpp
namespace n002cb530 {
void dk_wm_gumi_noop(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z15dk_wm_gumi_noopjjjj");
void dk_wm_gumi_noop(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n002cb530

