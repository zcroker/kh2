/*
 * System overview: world flags, command elements and object task loop.
 * What it does in the game: world flags hold the per-world story state; this code parses flag
 * codes, runs progress callbacks and updated-flag actions, and clears Gummi stages. It also
 * checks whether a command (attack, magic, item) can be used or chosen, and runs all object
 * tasks each frame (exec, hide, destroy, finalizers).
 * Main classes: YS::WORLDFLAG (Get, GetUpdateFlag, CodeParser, ProgressCallback, exec,
 * exec_updated, set_state_list, ClearGumiStage); YS::COMMAND_ELEM (Get, can_use, can_decide,
 * is_invalid); YS::OBJ (ExecAllTask, ExecAllTaskFinalizer, DestroyTask, Hide, link, sys_exec).
 * Connections: TASK_MANAGER, YS::MOTION/CalcMotion, YS::EFFECT, YS::CHANGEFORM/CHANGEIN,
 * YS::MAGIC, YS::FRIEND::AutoHeal, YS::DARKNESS, YS::ITEM_TABLE.
 */
// Linked unit 0x001b87a0-0x001ba138: YS world flags + command queue, object list helpers, the object update task,
// YS object lists (update, sweep, control-off bits) and their static init (one namespace per old matched source).
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"
#include <stdarg.h>
#include "../tozawa/menu_sound.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "unit_001b87a0_obj.h"

// 001b87a0 (was src/anon/tiny.cpp)
namespace n001b87a0 {
extern u32 progress_wldf asm("progress_wldf");
void progress_table_set_wldf(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23progress_table_set_wldfjjjj");
void progress_table_set_wldf(u32 a0, u32 a1, u32 a2, u32 a3) {
    progress_wldf = (u32)a0;
}
}  // namespace n001b87a0

// 001b87b0 (was src/anon/batch_w24.cpp)
namespace n001b87b0 {
void YS__WORLDFLAG__reset(void) asm("_Z20YS__WORLDFLAG__resetv");
void YS__WORLDFLAG__Set(s32) asm("YS__WORLDFLAG__Set");
void YS__WORLDFLAG__exec_updated(void) asm("YS__WORLDFLAG__exec_updated");
struct B288 { u32 w[8]; u8 _20[255]; u8 flag; };
extern B288 ys_worldflag_bits asm("ys_worldflag_bits");
// Clears all world flags, then sets flag 0 and runs the flag update handlers.
void YS__WORLDFLAG__reset(void) asm("_Z20YS__WORLDFLAG__resetv");
void YS__WORLDFLAG__reset(void) {
    B288* b = &ys_worldflag_bits;
    u32* w = b->w;
    for (s32 i = 7; i >= 0;) {
        *w = 0;
        i--;
        w++;
    }
    b->flag = 0;
    YS__WORLDFLAG__Set(0);
    YS__WORLDFLAG__exec_updated();
}
}  // namespace n001b87b0

// 001b8800 (was src/anon/batch_w16.cpp)
namespace n001b8800 {
// scan_list_by_half
u8 bsearch(u32, void*, u32, u32, void*) asm("bsearch");
extern u32* progress_wldf asm("progress_wldf");
extern u8 D_00320448 asm("D_00320448");
u8 YS__WORLDFLAG__Get(u32 a) asm("YS__WORLDFLAG__Get");
u8 YS__WORLDFLAG__Get(u32 a) {
    u32* p = progress_wldf;
    return bsearch(a, p + 2, p[1], 16, &D_00320448);
}
}  // namespace n001b8800

// 001b8838 (was src/anon/batch_wcx2.cpp)
namespace n001b8838 {
// 0x001ae0a0: definition moved into src/anon/unit_001ada38.cpp

struct Q18 { u32 bits[8]; u8 queue[255]; u8 count; };
extern Q18 ys_worldflag_bits asm("ys_worldflag_bits");
s32 func_001b8958(s32) asm("func_001b8958");
u8* YS__WORLDFLAG__Get(s32) asm("YS__WORLDFLAG__Get");
s32 func_00181550(void) asm("func_00181550");
// Sets world flag bit `code` and adds it to the change queue. Does nothing when the bit is already
// set, or for codes 37, 42, 45 and 46 when their paired flag is set; type-1 flags skip the queue
// when func_00181550 returns nonzero.
void YS__WORLDFLAG__Set(s32 code) asm("YS__WORLDFLAG__Set");
void YS__WORLDFLAG__Set(s32 code)
{
    Q18* q = &ys_worldflag_bits;
    switch (code) {
    case 37:
        if (func_001b8958(115)) return;
        break;
    case 42:
        if (func_001b8958(86)) return;
        break;
    case 45:
        if (func_001b8958(84)) return;
        break;
    case 46:
        if (func_001b8958(114)) return;
        break;
    }
    u32* w = &ys_worldflag_bits.bits[(u32)code >> 5];
    u32 v = *w;
    u32 m = 1 << (code & 31);
    if (v & m) return;
    *w = v | m;
    if (YS__WORLDFLAG__Get(code)[1] == 1 && func_00181550()) return;
    q->queue[q->count++] = code;
}
}  // namespace n001b8838

// 001b8958 (was src/anon/auto200_999.cpp)
namespace n001b8958 {
extern u8 ys_worldflag_bits asm("ys_worldflag_bits");
// World flags: returns whether the given story flag bit is set.
u32 WORLDFLAG_Check(s32 a0) asm("_ZN2YS9WORLDFLAG5CheckEi");
u32 WORLDFLAG_Check(s32 a0) {
    u32 v = (u32)a0;
    u32 idx = v >> 5;
    u32 *p = (u32 *)((u8 *)&ys_worldflag_bits + (idx << 2));
    u32 bit = v & 31;
    u32 val = *p;
    u32 mask = 1u << bit;
    return (val & mask) != 0;
}
}  // namespace n001b8958

// 001b8988 (was src/anon/batch_w65.cpp)
namespace n001b8988 {
extern struct { u8 v; } D_01d48d94 asm("D_01d48d94");
extern u8* progress_wldf asm("progress_wldf");
void YS__WORLDFLAG__exec_cmd(void) asm("YS__WORLDFLAG__exec_cmd");
void ys_code_list_each(void*, void (*)(void), s32) asm("ys_code_list_each");
// Runs a world flag's code list with the given value.
void YS__WORLDFLAG__exec(u8* p, u8 v) asm("YS__WORLDFLAG__exec");
void YS__WORLDFLAG__exec(u8* p, u8 v) {
    D_01d48d94.v = v;
    s32 o = ((U1b87a0WorldFlag*)p)->code_ofs;
    if (o) ys_code_list_each(progress_wldf + o, YS__WORLDFLAG__exec_cmd, 0);
}
}  // namespace n001b8988

// 001b89d0 (was src/anon/batch_w2039.cpp)
namespace n001b89d0 {
struct Ent_b { u16 id; u16 pad; };
struct Cmd_b { u16 op; u16 n; Ent_b e[1]; };
struct Obj_b { u8 b0, b1, b2, b3; };
Obj_b* table_entry_ptr_b(u16) asm("table_entry_ptr_b");
void flag_entry_set_state(Obj_b*, s32) asm("flag_entry_set_state");
void YS__WORLDFLAG__set_state_list(Cmd_b*, s32) asm("YS__WORLDFLAG__set_state_list");
void YS__WORLDFLAG__CodeParser(Cmd_b*, s32) asm("YS__WORLDFLAG__CodeParser");
void landing_flag_set_both(u16) asm("landing_flag_set_both");
void landing_flag_clear_second(u16) asm("landing_flag_clear_second");
void YS__DARKNESS__Set(u16) asm("YS__DARKNESS__Set");
extern u8 D_0032fcc9 asm("D_0032fcc9");
extern u8 D_01d48d94 asm("D_01d48d94");
// 002e2a30: moved to src/anon/unit_002e1908.cpp

s32 YS__WORLDFLAG__exec_cmd(Cmd_b* p) asm("YS__WORLDFLAG__exec_cmd");
// 002e2a30: moved to src/anon/unit_002e1908.cpp

s32 YS__WORLDFLAG__exec_cmd(Cmd_b* p)
{
    s32 i;
    Obj_b* o;
    switch (p->op) {
    case 1: YS__WORLDFLAG__set_state_list(p, 0); break;
    case 2: YS__WORLDFLAG__set_state_list(p, 1); break;
    case 3: YS__WORLDFLAG__set_state_list(p, 2); break;
    case 4:
        for (i = 0; i < p->n; i++) {
            o = table_entry_ptr_b(p->e[i].id);
            flag_entry_set_state(o, 2);
            o->b3 &= ~2;
        }
        break;
    case 5:
        for (i = 0; i < p->n; i++) {
            o = table_entry_ptr_b(p->e[i].id);
            o->b3 |= 2;
        }
        break;
    case 6:
        for (i = 0; i < p->n; i++) {
            o = table_entry_ptr_b(p->e[i].id);
            o->b3 |= 1;
        }
        break;
    case 7: YS__WORLDFLAG__set_state_list(p, 3); break;
    case 8: YS__WORLDFLAG__CodeParser(p, 0); break;
    case 9: YS__WORLDFLAG__CodeParser(p, 1); break;
    case 10: YS__WORLDFLAG__CodeParser(p, 2); break;
    case 11: YS__WORLDFLAG__CodeParser(p, 3); break;
    case 12:
        for (i = 0; i < p->n; i++)
            landing_flag_set_both(p->e[i].id);
        break;
    case 13:
        for (i = 0; i < p->n; i++)
            landing_flag_clear_second(p->e[i].id);
        break;
    case 15:
        if (D_01d48d94)
            YS__DARKNESS__Set(p->e[0].id);
        D_0032fcc9 = *(u8*)&p->e[0];
        break;
    }
    return 1;
}
}  // namespace n001b89d0

// 001b8bf8 (was src/anon/auto80_199_queue.cpp)
namespace n001b8bf8 {
// 001b8348 YS::LIBRETTO::Init: moved to src/anon/unit_001b82d8.cpp

// 001b8450: moved to src/anon/unit_001b82d8.cpp

// 001b8718: static initialiser, now made by gcc in src/anon/unit_001b82d8.cpp

void YS__WORLDFLAG__set_state_list(u32 a0, u32 a1) asm("_Z29YS__WORLDFLAG__set_state_listjj");
// 001b8348 YS::LIBRETTO::Init: moved to src/anon/unit_001b82d8.cpp

// 001b8450: moved to src/anon/unit_001b82d8.cpp

// 001b8718: static initialiser, now made by gcc in src/anon/unit_001b82d8.cpp

void YS__WORLDFLAG__set_state_list(u32 a0, u32 a1) {
    u32 index = 0;
    n001b89d0::Cmd_b* cmd = (n001b89d0::Cmd_b*)a0;
    u32 state = a1;
    if (((n001b89d0::Cmd_b*)a0)->n != 0) {
        u32 entry = a0 + 4;
        do {
            u32 flagEntry = table_entry_ptr_b(((n001b89d0::Ent_b*)entry)->id);  // table_entry_ptr_b
            index = index + 1;
            entry = entry + 4;
            flag_entry_set_state(flagEntry, state);
        } while ((s32)index < (s32)cmd->n);
    }
}
}  // namespace n001b8bf8

// 001b8c70 (was src/anon/auto80_199_queue.cpp)
namespace n001b8c70 {
// World flag code: sets each flag listed in the command to `a1`.
void YS__WORLDFLAG__CodeParser(u32 a0, u32 a1) asm("_Z25YS__WORLDFLAG__CodeParserjj");
void YS__WORLDFLAG__CodeParser(u32 a0, u32 a1) {
    u32 index = 0;
    n001b89d0::Cmd_b* cmd = (n001b89d0::Cmd_b*)a0;
    u32 value = a1;
    if (((n001b89d0::Cmd_b*)a0)->n != 0) {
        u32 entry = a0 + 4;
        do {
            n001b89d0::Obj_b* flagObj = (n001b89d0::Obj_b*)func_001c2b58(((n001b89d0::Ent_b*)entry)->id);
            index = index + 1;
            flagObj->b0 = (u8)value;
            if (!((s32)index < (s32)cmd->n)) {
                break;
            }
            entry = entry + 4;
        } while (true);
    }
}
}  // namespace n001b8c70

// 001b8ce0 (was src/anon/batch_w52.cpp)
namespace n001b8ce0 {
// 0x0019ead0: definition moved into src/anon/unit_0019ea10.cpp

struct E1b8 {
    u8 id;
    u8 pad[3];
    u32 key;
    u32 c, d;
};
struct T1b8 {
    u32 a;
    s32 n;
    E1b8 e[1];
};
extern T1b8* progress_wldf asm("progress_wldf");
void YS__WORLDFLAG__Set(u8) asm("YS__WORLDFLAG__Set");
// Progress callback: sets every world flag that is tied to the given progress key.
void YS__WORLDFLAG__ProgressCallback(u32 key) asm("YS__WORLDFLAG__ProgressCallback");
void YS__WORLDFLAG__ProgressCallback(u32 key) {
    E1b8* e = progress_wldf->e;
    s32 i;
    for (i = 0; i < progress_wldf->n; i++, e++) {
        if (e->key == key) YS__WORLDFLAG__Set(e->id);
    }
}
}  // namespace n001b8ce0

// 001b8d60 (was src/anon/batch_w12.cpp)
namespace n001b8d60 {
extern u8 ys_worldflag_bits[] asm("ys_worldflag_bits");
// Copies out the list of changed world flags and clears the change count; returns the count.
u8 YS__WORLDFLAG__GetUpdateFlag(u8* dst) asm("YS__WORLDFLAG__GetUpdateFlag");
u8 YS__WORLDFLAG__GetUpdateFlag(u8* dst) {
    s32 i;
    u8 n = ys_worldflag_bits[287];
    ys_worldflag_bits[287] = 0;
    for (i = 0; i < n; i++) dst[i] = ys_worldflag_bits[32 + i];
    return n;
}
}  // namespace n001b8d60

// 001b8da0 (was src/anon/auto80_199_queue.cpp)
namespace n001b8da0 {
// Runs the handlers of every world flag changed since the last update.
void YS__WORLDFLAG__exec_updated() asm("_Z27YS__WORLDFLAG__exec_updatedv");
void YS__WORLDFLAG__exec_updated() {
    u8 buf[256];
    u32 index = 0;
    u32 updateFlag = YS__WORLDFLAG__GetUpdateFlag(buf);
    if ((s32)updateFlag > 0) {
        do {
            u32 flag = YS__WORLDFLAG__Get(buf[index]);
            index = index + 1;
            YS__WORLDFLAG__exec(flag, 0);
        } while ((s32)index < (s32)updateFlag);
    }
}
}  // namespace n001b8da0

// 001b8e00 (was src/anon/batch_w48.cpp)
namespace n001b8e00 {
// 001ac310: moved to src/anon/unit_001abb28.cpp

s32 func_00181550(s32) asm("func_00181550");
s32 func_001b8958(s32) asm("func_001b8958");
void YS__WORLDFLAG__Set(s32) asm("YS__WORLDFLAG__Set");
extern s16 ys_worldflag_gumi_stage_flags[][2] asm("ys_worldflag_gumi_stage_flags");
// Marks a Gummi stage as cleared: sets its world flag (the alternate one when func_00181550(i) is
// set) if it is not set yet.
void YS__WORLDFLAG__ClearGumiStage(s32 i) asm("YS__WORLDFLAG__ClearGumiStage");
void YS__WORLDFLAG__ClearGumiStage(s32 i) {
    s32 v;
    if (func_00181550(i)) v = ys_worldflag_gumi_stage_flags[i][1];
    else v = ys_worldflag_gumi_stage_flags[i][0];
    if (v < 0) return;
    if (func_001b8958(v)) return;
    YS__WORLDFLAG__Set(v);
}
}  // namespace n001b8e00

// 001b8e78 (was src/anon/tiny.cpp)
namespace n001b8e78 {
extern u32 sys_cmd asm("sys_cmd");
void sys_table_set_cmd(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17sys_table_set_cmdjjjj");
void sys_table_set_cmd(u32 a0, u32 a1, u32 a2, u32 a3) {
    sys_cmd = (u32)a0;
}
}  // namespace n001b8e78

// 001b8e88 (was src/anon/batch_w62.cpp)
namespace n001b8e88 {
// Local whose (empty) destructor keeps the final call from becoming a tail call.
struct NoTail { ~NoTail() {} };
struct Tbl1d5 { u32 f0; u32 n; u8 data[1]; };
extern Tbl1d5* sys_cmd asm("sys_cmd");
extern u8 D_00320458[] asm("D_00320458");
struct R1b8 { u16 h0; u16 h2; s16 h4; };
R1b8* bsearch(u32, u8*, u32, u32, u8*) asm("bsearch");
u32 func_001a67b0(s32) asm("func_001a67b0");
void YS__COMMAND_ELEM__Get(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21YS__COMMAND_ELEM__Getjjjj");
// Looks up a system command; for a kind-2 command that points elsewhere, also looks up
// the command it links to.
void YS__COMMAND_ELEM__Get(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21YS__COMMAND_ELEM__Getjjjj");
void YS__COMMAND_ELEM__Get(u32 a0, u32 a1, u32 a2, u32 a3) {
    NoTail g;
    R1b8* r = bsearch(a0, sys_cmd->data, sys_cmd->n, 48, D_00320458);
    if (r->h2 != 2) return;
    if (r->h0 == r->h2) return;
    Tbl1d5* t = sys_cmd;
    bsearch(func_001a67b0(r->h4), t->data, t->n, 48, D_00320458);
}
}  // namespace n001b8e88

// 001b8f10 (was src/anon/batch_w1795.cpp)
namespace n001b8f10 {
struct W1795V4 { f32 x, y, z, w;
  W1795V4() {}
  W1795V4& operator=(const W1795V4& o) { if (this != &o) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
} __attribute__((aligned(16)));
// VU0 helpers: vector subtract, multiply and 3-component dot product.
static inline W1795V4 operator-(const W1795V4& a, const W1795V4& b) {
    W1795V4 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline W1795V4 operator*(const W1795V4& a, const W1795V4& b) {
    W1795V4 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
struct W1795Ob2 { u8 pad[0x1f]; u8 kind; };
// 0x0018a250: definition moved into src/anon/unit_00189d38.cpp

s32 YS__OBJ__can_decide(s32, W1795Ob2*) asm("YS__OBJ__can_decide");
s32 W1795_ctarget(s32) asm("_Z17YS__OBJ__is_existjjjj");
// Returns whether a command element can be chosen now, by kind.
s32 YS__COMMAND_ELEM__can_decide(W1795Ob2* o, s32 a, s32* p) asm("YS__COMMAND_ELEM__can_decide");
s32 YS__COMMAND_ELEM__can_decide(W1795Ob2* o, s32 a, s32* p) {
    switch (o->kind) {
    case 0: if (YS__OBJ__can_decide(a, o)) return 1; break;
    case 1: if (p) W1795_ctarget(*p); if (YS__OBJ__can_decide(*p, o)) return 1; break;
    case 2: if (p) W1795_ctarget(*p); if (YS__OBJ__can_decide(a, o) && YS__OBJ__can_decide(*p, o)) return 1; break;
    }
    return 0;
}
}  // namespace n001b8f10

// 001b8fd8 (was src/anon/tiny_auto80_queue.cpp)
namespace n001b8fd8 {
// World flag record check: returns 1 when the record's field_6 is neither -1 nor 4, else 0.
u32 func_001b8fd8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_001b8fd8jjjjjjjj");
u32 func_001b8fd8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r14 = (u32)(s32)(((U1b87a0Rec8fd8*)r4)->field_6);
    r15 = (u32)((s32)0u + (-1));
    r2 = 0u;
    if (r14 != r15) {
        r15 = (u32)(r14 ^ 0x0004u);
        r2 = ((u32)0u < (u32)r15);
    }
    return r2;
}
}  // namespace n001b8fd8

// 001b8ff8 (was src/anon/batch_w1786.cpp)
namespace n001b8ff8 {
struct W1786Flags { u8 pad[0xc]; s32 fl;
  u8 bd(s32 n) { return fl >> n; } };
s32 YS__OBJ__is_jump(s32) asm("YS__OBJ__is_jump");
s32 W1786_IsBattleMode() asm("_ZN2YS6STATUS12IsBattleModeEv");
extern s32 ys_status_flags asm("ys_status_flags");
// Returns 1 if a command can not be used now (for example not in the air or not in battle).
s32 YS__COMMAND_ELEM__is_invalid(W1786Flags* o, s32 a1) asm("YS__COMMAND_ELEM__is_invalid");
s32 YS__COMMAND_ELEM__is_invalid(W1786Flags* o, s32 a1) {
    s32 r = 0;
    if (((o->bd(1) & 1) && YS__OBJ__is_jump(a1)) || ((o->bd(16) & 1) && !W1786_IsBattleMode()) || ((o->bd(5) & 1) == 0 && (ys_status_flags & 2))) r = 1;
    return r;
}
}  // namespace n001b8ff8

// 001b90a8 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n001b90a8 {
extern u8 save_data asm("save_data");
// Returns a saved 16-bit world value for this record's index.
u32 halfword_table_3948(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19halfword_table_3948jjjj");
u32 halfword_table_3948(u32 a0, u32 a1, u32 a2, u32 a3) {  // halfword_table_3948
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r14, r15;
    r14 = (u32)(((U1b87a0Rec90a8*)r4)->field_26);
    r15 = (u32)&save_data;
    r14 = (u32)(r14 << 1);
    r14 = (u32)(r14 + r15);
    r2 = (u32)(*(u16*)((u32)r14 + (s32)(14664)));
    return r2;
}
}  // namespace n001b90a8

// 001b90c8 (was src/anon/batch_w7.cpp)
namespace n001b90c8 {
u32 func_001a36e0(u32) asm("func_001a36e0");
u32 YS__ITEM_TABLE__Get(u32) asm("YS__ITEM_TABLE__Get");
// table24_find_by_id
void YS__COMMAND_ELEM__Get(u32) asm("YS__COMMAND_ELEM__Get");
// COMMAND_ELEM GetForm
void command_elem_get_form(u32 a0) asm("_ZN2YS12COMMAND_ELEM7GetFormEi");
void command_elem_get_form(u32 a0) asm("_ZN2YS12COMMAND_ELEM7GetFormEi");
void command_elem_get_form(u32 a0) {
    U1b87a0ItemEntry* p = (U1b87a0ItemEntry*)YS__ITEM_TABLE__Get(func_001a36e0(a0));  // table24_find_by_id
    YS__COMMAND_ELEM__Get(p->command_id);
}
}  // namespace n001b90c8

// 001b90f0 (was src/anon/batch_w87.cpp)
namespace n001b90f0 {
// 0x00196540: definition moved into src/anon/unit_00195d00.cpp

// ---- 0x1b90f0 ----
s32 func_0016a080(void*) asm("func_0016a080");
// Returns 1 if command element `o` can be used by party member `p` (not in form 12 and
// not blocked by flags for the current form or character), otherwise 0.
s32 YS__COMMAND_ELEM__can_use(YsCommandElem* o, u8* p) asm("YS__COMMAND_ELEM__can_use");
s32 YS__COMMAND_ELEM__can_use(YsCommandElem* o, u8* p) {
    U1b87a0Obj* q = (U1b87a0Obj*)p;
    if (q->form_id == 12) return 0;
    if ((q->flags_588 & 0x1000000) && q->field_b70) {
        if (o->flags & 0x8000) return 0;
    } else {
        switch (func_0016a080(p)) {
        case 1: if (o->flags & 0x400) return 0; break;
        case 14: if (o->flags & 0x800) return 0; break;
        case 20: if (o->flags & 0x1000) return 0; break;
        case 27: if (o->flags & 0x2000) return 0; break;
        }
    }
    return 1;
}
}  // namespace n001b90f0

// 001b91d0 (was src/anon/auto80_199_queue.cpp)
namespace n001b91d0 {
// Returns bit `a1` of a command element's flag word, following the element's link to its
// base element first when it has one.
u32 func_001b91d0(u32 a0, u32 a1) asm("_Z13func_001b91d0jj");
u32 func_001b91d0(u32 a0, u32 a1) {
    u32 shift = a1;
    YsCommandElem* commandElem = (YsCommandElem*)a0;
    YsCommandElem* e = (YsCommandElem*)a0;
    u16 kind = e->kind;
    u16 field0 = e->id;
    if (field0 != kind) {
        u32 elem = YS__COMMAND_ELEM__Get(kind);
        u32 (*rec)(u32, u32) = func_001b91d0;
        u32 out = rec(elem, shift);
        return out;
    }
    s32 bits = (u32)commandElem->bits_2c;
    bits = bits >> shift;
    bits = bits & 1;
    u32 v = (u8)bits;
    return v;
}
}  // namespace n001b91d0

// 001b9230 (was src/anon/auto80_199_queue.cpp)
namespace n001b9230 {
// Sets up the object system: starts the object tasks, creates the friend task manager
// and registers its update callback, inits allies, starts the object task loop, the
// action system and object collision.
void func_001b9230() asm("_Z13func_001b9230v");
void func_001b9230() {
    ys_control_off_bits = 0;
    D_00351210 = 0;

    u32 v0 = func_00102c18(1, 20000, (u32)&D_001b92d0);
    ((TASK*)v0)->finalizer = (u32)&D_001b92f8;
    v0 = func_001050c8();
    v0 = TASK_MANAGER__allocTask(v0);

    ys_task_manager = v0;
    func_00102788(v0, 0, 5, (u32)&D_001b9670);
    kn__Friend__Init();

    v0 = func_00102c18(1, 0x00016378, (u32)&D_001b9880);
    ((TASK*)v0)->finalizer = (u32)&D_001b99b0;
    YS__ACT__Init();
    return YS__OBJOCC__Init();
}
}  // namespace n001b9230

// 001b92d0 (was src/anon/batch_w8.cpp)
namespace n001b92d0 {
void YS__EFFECT__Exec(void) asm("YS__EFFECT__Exec");
u8 TASK_MANAGER__execAllTasks(u32) asm("TASK_MANAGER__execAllTasks");
extern u32 ys_task_manager asm("ys_task_manager");
u32 YS__OBJ__ExecAllTask(void) asm("YS__OBJ__ExecAllTask");
u32 YS__OBJ__ExecAllTask(void) {
    YS__EFFECT__Exec();
    return TASK_MANAGER__execAllTasks(ys_task_manager);
}
}  // namespace n001b92d0

// 001b92f8 (was src/anon/batch_w63.cpp)
namespace n001b92f8 {
typedef void (*VFn)(void*);
void YS__OBJ__DetachAll(void) asm("YS__OBJ__DetachAll");
void YS__LIMIT__DestroyGlobal(void) asm("YS__LIMIT__DestroyGlobal");
void TASK_MANAGER__destroy(u32) asm("TASK_MANAGER__destroy");
extern u8* ys_obj_list asm("ys_obj_list");
extern u32 ys_task_manager asm("ys_task_manager");
static inline U1b87a0Obj* b9next(U1b87a0Obj* n) {
    if (!n) return (U1b87a0Obj*)ys_obj_list;
    return n->next;
}
// Object shutdown: detaches all objects, destroys limits and objects, and the object
// task manager.
void YS__OBJ__ExecAllTaskFinalizer(void) asm("YS__OBJ__ExecAllTaskFinalizer");
void YS__OBJ__ExecAllTaskFinalizer(void) {
    YS__OBJ__DetachAll();
    YS__LIMIT__DestroyGlobal();
    U1b87a0Obj* n = 0;
    while ((n = b9next(n))) {
        if (!(n->flags_108 & 0x80000)) (*(VFn*)(n->vt_bytes + 40))(n);
    }
    TASK_MANAGER__destroy(ys_task_manager);
}
}  // namespace n001b92f8

// 001b9380 (was src/anon/batch_w66.cpp)
namespace n001b9380 {
// 001b1ab8: moved to src/anon/unit_001b14d8.cpp
// ---- 001b9380
struct O1b9 { u8 pad[2228]; O1b9* next; u8 pad2[245]; u8 prio; };
struct List1b9 { O1b9* head; O1b9* tail; };
extern List1b9 ys_obj_list asm("ys_obj_list");
static inline O1b9* Next1b9(O1b9* n) { if (!n) return ys_obj_list.head; return n->next; }
// Links an object into the object task list, sorted by priority.
void YS__OBJ__link(O1b9* o) asm("YS__OBJ__link");
void YS__OBJ__link(O1b9* o) {
    O1b9* prev = 0;
    O1b9* n = 0;
    while ((n = Next1b9(n))) {
        if (o->prio <= n->prio) break;
        prev = n;
    }
    if (!prev) {
        if (!ys_obj_list.head) {
            ys_obj_list.tail = o;
            ys_obj_list.head = o;
            o->next = 0;
        } else {
            o->next = ys_obj_list.head;
            ys_obj_list.head = o;
        }
    } else if (prev == ys_obj_list.tail) {
        prev->next = o;
        o->next = 0;
        ys_obj_list.tail = o;
    } else {
        o->next = prev->next;
        prev->next = o;
    }
}
}  // namespace n001b9380

// 001b9420 (was src/anon/batch_w323.cpp)
namespace n001b9420 {
typedef s32 (*VF)(void*);
#define VC(o) ((VF)((*(void***)self)[(o) / 4]))(self)
typedef void (*VV_)(void*);
#define VV(o) ((VV_)((*(void***)self)[(o) / 4]))(self)
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
extern u32 ys_status_flags asm("ys_status_flags");
struct List1d4 { U1b87a0Obj* head; U1b87a0Obj* tail; };
extern List1d4 ys_obj_exec_list asm("ys_obj_exec_list");
s32 objIsLeave(void*) asm("_ZN2YS3OBJ8is_leaveEv");
s32 objIsDummy(void*) asm("_ZN2YS3OBJ11is_dummyobjEv");
s32 ctarget(void*) asm("_Z16YS__OBJ__is_stopjjjj");
void YS__STOP__exec(void*) asm("YS__STOP__exec");
void YS__OBJ__exec_fades(void*) asm("YS__OBJ__exec_fades");
void YS__MOTION__add_time(void*, f32) asm("YS__MOTION__add_time");
void YS__MOTION__exec(void*) asm("YS__MOTION__exec");
void YS__OBJ__move(void*) asm("YS__OBJ__move");
void kn__ModelObj__playAnimation(u32, f32) asm("kn__ModelObj__playAnimation");
// System step of an object each frame: unless it is leaving or a dummy, runs the stop
// timer, adds the motion time, plays the animation, moves it and runs its fades.
void YS__OBJ__sys_exec(U1b87a0Obj* self) asm("YS__OBJ__sys_exec");
void YS__OBJ__sys_exec(U1b87a0Obj* self) {
    f32 dt = dk_vsync_func_frame_time;
    if (self->flags_108 & 0x10000000) {
        if (VC(36)) VV(40);
    }
    if (objIsLeave(self)) {
        self->flags_7f8 |= 0x100;
    } else {
        if (!(self->flags_7f8 & 0x80)) VV(8);
        YS__STOP__exec(self->stop);
        if (!ctarget(self) && !(ys_status_flags & 0x20)) {
            if (objIsDummy(self)) {
                VV(20);
            } else {
                VV(12);
                if (!(self->flags_10c & 0x400000)) {
                    YS__MOTION__add_time((u8*)self + 320, dt);
                    if (self->flags_7f8 & 2) kn__ModelObj__playAnimation(self->model, dt);
                }
                VV(16);
                if (VC(64)) VV(20);
                VV(24);
                YS__MOTION__exec((u8*)self + 320);
                YS__OBJ__move(self);
            }
            YS__OBJ__exec_fades(self);
            if ((self->fade_82c[0] == 0.0f && (self->flags_7f8 & 0x10)) || self->field_8d0 == 0.0f) VV(32);
        } else {
            if (!objIsDummy(self)) YS__MOTION__exec((u8*)self + 320);
        }
        if (!objIsLeave(self)) {
            if (!ys_obj_exec_list.tail) {
                ys_obj_exec_list.tail = self;
                ys_obj_exec_list.head = self;
                self->exec_next = 0;
            } else {
                ys_obj_exec_list.tail->exec_next = self;
                self->exec_next = 0;
                ys_obj_exec_list.tail = self;
            }
        }
    }
    self->flags_7f8 |= 0x800;
    self->flags_7f8 &= ~0x2000;
}
}  // namespace n001b9420

// 001b9670 (object update task; was never written)
namespace n001b9670 {
struct QW { u32 w[4]; } __attribute__((aligned(16)));
struct M44 {
    QW r[4];
    M44& operator=(const M44& o) {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                         : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct CamBase { u8 pad[16]; };
struct Cam : CamBase, M44 {};
extern u8* ys_obj_list asm("ys_obj_list");
extern u32 D_00351210 asm("D_00351210");
extern M44 D_003511d0 asm("D_003511d0");
void YS__STATUS__update_battle_mode(void) asm("YS__STATUS__update_battle_mode");
s32 func_001c0cd8(U1b87a0Obj*) asm("func_001c0cd8");
void YS__OBJ__sys_exec(U1b87a0Obj*) asm("YS__OBJ__sys_exec");
void YS__OBJ__CalcMotion(void) asm("YS__OBJ__CalcMotion");
s32 func_0019baa8(U1b87a0Obj*) asm("func_0019baa8");
void YS__OBJ__draw(U1b87a0Obj*) asm("YS__OBJ__draw");
void YS__FRIEND__AutoHeal(void) asm("YS__FRIEND__AutoHeal");
Cam* kn__getCamera(s32) asm("kn__getCamera");
static inline U1b87a0Obj* Next(U1b87a0Obj* n) { if (!n) return (U1b87a0Obj*)ys_obj_list; return n->next; }
// Main per-frame object task loop: updates the battle mode, runs every object's exec,
// motion and draw steps, the party auto-heal and the camera.
void func_001b9670(void) asm("func_001b9670");
void func_001b9670(void) {
    U1b87a0Obj* o = 0;
    s32 c = 0;
    YS__STATUS__update_battle_mode();
    while ((o = Next(o))) {
        D_00351210 = (u32)o;
        if (o->field_800 != 0 && !func_001c0cd8(o)) YS__OBJ__sys_exec(o);
        else c++;
    }
    YS__OBJ__CalcMotion();
    while (c > 0) {
        s32 prev = c;
        while ((o = Next(o))) {
            D_00351210 = (u32)o;
            if (*(u32*)&o->flags_7f8 & 0x800) continue;
            if (!func_001c0cd8(o) || (o->parent_1b87a0->flags_7f8 & 0x800)) {
                YS__OBJ__sys_exec(o);
                c--;
            }
        }
        if (c == prev) {
            while ((o = Next(o))) func_001c0cd8(o);
        }
    }
    YS__OBJ__CalcMotion();
    U1b87a0Obj* p = 0;
    while ((p = Next(p))) {
        D_00351210 = (u32)p;
        if (!(*(u32*)&p->flags_7f8 & 0x800)) continue;
        if (!func_0019baa8(p) && p->model) YS__OBJ__draw(p);
        p->flags_7f8 &= ~0x800;
        p->flags_7f8 &= ~0x100;
    }
    D_00351210 = 0;
    YS__FRIEND__AutoHeal();
    M44 tmp; QW tmp2; (void)tmp; (void)tmp2;
    M44* m = kn__getCamera(1);
    D_003511d0 = *m;
}
}

// 001b9880 (was src/anon/batch_w1673.cpp)
namespace n001b9880 {
struct O1b9880 { void** vt; u8 pad[0x104]; u32 flags; u8 pad2[0x8b4-0x10c]; O1b9880* next; };
struct L1b9880 { O1b9880* head; O1b9880* tail; };
extern L1b9880 ys_obj_list asm("ys_obj_list");
extern L1b9880 D_01d48da8 asm("D_01d48da8");
void YS__OBJ__destroy(O1b9880*) asm("YS__OBJ__destroy");
static inline O1b9880* Next1b9880(O1b9880* o) { if (!o) return ys_obj_list.head; return o->next; }
// Destroys every object marked for deletion in the object task list.
void YS__OBJ__DestroyTask() asm("YS__OBJ__DestroyTask");
void YS__OBJ__DestroyTask() {
    O1b9880* p = D_01d48da8.head;
    while (p) {
        O1b9880* n = p->next;
        YS__OBJ__destroy(p);
        if (p) ((void (*)(O1b9880*))p->vt[1])(p);
        p = n;
    }
    D_01d48da8.head = 0;
    D_01d48da8.tail = 0;
    for (p = Next1b9880(0); p; ) {
        O1b9880* n = Next1b9880(p);
        if (p->flags & 0x80000) {
            O1b9880* prev;
            if (p == ys_obj_list.head) {
                prev = 0;
                ys_obj_list.head = p->next;
            } else {
                prev = ys_obj_list.head;
                while (prev->next != p) prev = prev->next;
                prev->next = p->next;
            }
            if (p == ys_obj_list.tail) ys_obj_list.tail = prev;
            p->next = 0;
            if (!D_01d48da8.tail) {
                D_01d48da8.tail = p;
                D_01d48da8.head = p;
                p->next = 0;
            } else {
                D_01d48da8.tail->next = p;
                p->next = 0;
                D_01d48da8.tail = p;
            }
        }
        p = n;
    }
}
}  // namespace n001b9880

// 001b99b0 (never written before): task callback, runs the object sweep twice.
namespace n001b99b0 {
void sweep(s32) asm("YS__OBJ__DestroyTask");
void func_001b99b0(void) asm("func_001b99b0");
void func_001b99b0(void) {
    sweep(0);
    sweep(0);
}
}  // namespace n001b99b0

// 001b99d0 (was src/anon/batch_w3769.cpp)
namespace n001b99d0 {
struct Nd2Sub { u8 pad[0x7f8]; u32 flags; };
struct Nd2 {
    u8 pad0[0x570];
    Nd2Sub* sub;
    u8 pad1[0x800 - 0x574];
    s32 dead;
    u8 pad2[0x8b8 - 0x804];
    Nd2* next;
};
struct Nd2List { Nd2* head; Nd2* tail; };
extern Nd2List ys_obj_exec_list asm("ys_obj_exec_list");
void func_001b9b28(Nd2*) asm("func_001b9b28");
s32 func_001c0cd8(Nd2*) asm("func_001c0cd8");
void list_unlink_off2232(Nd2List*, Nd2*) asm("list_unlink_off2232");
// Unlinks every node flagged dead, then repeatedly sweeps the list, releasing nodes that
// func_001c0cd8 rejects or whose 0x100 flag is set, until the list is empty.
// Pins: p in s1 and h in t7 give the original's register rotation; hb is the list's high
// half held in s5 before the sweep loop's entry test, as the original hoists it.
void YS__OBJ__CalcMotion(void) asm("YS__OBJ__CalcMotion");
// less-asm (shiftable step 5): this function is asm so that the list address in s5 is
// %hi/%lo relocations, not the number 0x1d50000 (it moves when the build grows). The C
// below matched only with that number: gcc hoists the constant's lui into the delay slot of
// the first beqz. Plain C (while ((h = ys_obj_exec_list.head) != 0)) gives lui t6 + move s5,t6
// (5 diffs, permuter did not fix it); an asm lui is never put in a delay slot (2 diffs).
#if 0
// Runs the motion update for all objects in the active list, removing dead ones from the
// list.
void YS__OBJ__CalcMotion(void)
{
    register Nd2* p asm("$17");
    Nd2* n;
    Nd2* q;
    Nd2* qn;
    Nd2* it;
    register Nd2* h asm("$15");
    for (p = ys_obj_exec_list.head; p; p = n) {
        n = p->next;
        if (p->dead) {
            func_001b9b28(p);
            Nd2* prev;
            if (p == ys_obj_exec_list.head) {
                ys_obj_exec_list.head = p->next;
                prev = 0;
            } else {
                prev = ys_obj_exec_list.head;
                while (prev->next != p) prev = prev->next;
                prev->next = p->next;
            }
            if (p == ys_obj_exec_list.tail) ys_obj_exec_list.tail = prev;
            p->next = 0;
        }
    }
    u32 hb = 0x1d50000; // %hi(ys_obj_exec_list)
    asm("" : "+r"(hb));
    while ((h = ((Nd2List*)(hb - 29264))->head) != 0) {
        for (it = q = h; q; q = qn) {
            qn = !it ? ys_obj_exec_list.head : it->next;
            it = qn;
            if (!func_001c0cd8(q) || (q->sub->flags & 0x100)) {
                func_001b9b28(q);
                list_unlink_off2232(&ys_obj_exec_list, q);
            }
        }
    }
}
#endif
asm(".set push\n\t.set noreorder\n\t.set noat\n\t.globl YS__OBJ__CalcMotion\n\t.type YS__OBJ__CalcMotion, @function\n\t.ent YS__OBJ__CalcMotion\n"
    "YS__OBJ__CalcMotion:\n"
    "\taddiu\t$29,$29,-64\n"
    "\tlui\t$15,%hi(ys_obj_exec_list)\n"
    "\tsd\t$16,0($29)\n"
    "\tsd\t$17,8($29)\n"
    "\tsd\t$18,16($29)\n"
    "\tsd\t$19,24($29)\n"
    "\tsd\t$20,32($29)\n"
    "\tsd\t$21,40($29)\n"
    "\tsd\t$31,48($29)\n"
    "\tlw\t$17,%lo(ys_obj_exec_list)($15)\n"
    "\tbeqz\t$17,.L_cm_12b4\n"
    "\tlui\t$21,%hi(ys_obj_exec_list)\n"
    "\tmove\t$18,$15\n"
    ".L_cm_1264:\n"
    "\tlw\t$15,2048($17)\n"
    "\tbeqz\t$15,.L_cm_12a8\n"
    "\tlw\t$16,2232($17)\n"
    "\tjal\tfunc_001b9b28\n"
    "\tmove\t$4,$17\n"
    "\tlui\t$14,%hi(ys_obj_exec_list)\n"
    "\tlw\t$15,%lo(ys_obj_exec_list)($14)\n"
    "\tbnel\t$17,$15,.L_cm_1354\n"
    "\tlw\t$14,2232($15)\n"
    "\tlw\t$15,2232($17)\n"
    "\tmove\t$13,$0\n"
    "\tsw\t$15,%lo(ys_obj_exec_list)($14)\n"
    ".L_cm_1294:\n"
    "\taddiu\t$14,$18,%lo(ys_obj_exec_list)\n"
    "\tlw\t$15,4($14)\n"
    "\tbeql\t$17,$15,.L_cm_12a4\n"
    "\tsw\t$13,4($14)\n"
    ".L_cm_12a4:\n"
    "\tsw\t$0,2232($17)\n"
    ".L_cm_12a8:\n"
    "\tbnez\t$16,.L_cm_1264\n"
    "\tmove\t$17,$16\n"
    "\tlui\t$21,%hi(ys_obj_exec_list)\n"
    ".L_cm_12b4:\n"
    "\tlw\t$15,%lo(ys_obj_exec_list)($21)\n"
    "\tbeqz\t$15,.L_cm_1334\n"
    "\tld\t$16,0($29)\n"
    "\tmove\t$17,$15\n"
    ".L_cm_12c4:\n"
    "\tbeqz\t$15,.L_cm_1324\n"
    "\tmove\t$18,$15\n"
    "\tlui\t$19,%hi(ys_obj_exec_list)\n"
    "\tmove\t$20,$19\n"
    ".L_cm_12d4:\n"
    "\tbnezl\t$18,.L_cm_12e0\n"
    "\tlw\t$16,2232($18)\n"
    "\tlw\t$16,%lo(ys_obj_exec_list)($20)\n"
    ".L_cm_12e0:\n"
    "\tmove\t$4,$17\n"
    "\tjal\tfunc_001c0cd8\n"
    "\tmove\t$18,$16\n"
    "\tbeqz\t$2,.L_cm_1308\n"
    "\tmove\t$4,$17\n"
    "\tlw\t$14,1392($17)\n"
    "\tlw\t$15,2040($14)\n"
    "\tandi\t$15,$15,0x100\n"
    "\tbeqz\t$15,.L_cm_131c\n"
    "\tnop\n"
    ".L_cm_1308:\n"
    "\tjal\tfunc_001b9b28\n"
    "\tnop\n"
    "\tmove\t$5,$17\n"
    "\tjal\tlist_unlink_off2232\n"
    "\taddiu\t$4,$19,%lo(ys_obj_exec_list)\n"
    ".L_cm_131c:\n"
    "\tbnez\t$16,.L_cm_12d4\n"
    "\tmove\t$17,$16\n"
    ".L_cm_1324:\n"
    "\tlw\t$15,%lo(ys_obj_exec_list)($21)\n"
    "\tbnez\t$15,.L_cm_12c4\n"
    "\tmove\t$17,$15\n"
    "\tld\t$16,0($29)\n"
    ".L_cm_1334:\n"
    "\tld\t$17,8($29)\n"
    "\tld\t$18,16($29)\n"
    "\tld\t$19,24($29)\n"
    "\tld\t$20,32($29)\n"
    "\tld\t$21,40($29)\n"
    "\tld\t$31,48($29)\n"
    "\tjr\t$31\n"
    "\taddiu\t$29,$29,64\n"
    ".L_cm_1354:\n"
    "\tbeq\t$14,$17,.L_cm_1378\n"
    "\tmove\t$13,$15\n"
    ".L_cm_135c:\n"
    "\tlw\t$15,2232($14)\n"
    "\tmove\t$13,$14\n"
    "\tnop\n"
    "\tnop\n"
    "\tnop\n"
    "\tbne\t$15,$17,.L_cm_135c\n"
    "\tmove\t$14,$15\n"
    ".L_cm_1378:\n"
    "\tlw\t$15,2232($17)\n"
    "\tb\t.L_cm_1294\n"
    "\tsw\t$15,2232($13)\n"
    "\tnop\n"
    "\t.end YS__OBJ__CalcMotion\n\t.size YS__OBJ__CalcMotion, .-YS__OBJ__CalcMotion\n\t.set pop");
}  // namespace n001b99d0

// 001b9b28 (was src/anon/auto80_199_queue.cpp)
namespace n001b9b28 {
// 0x001b9230: definition moved into src/anon/unit_001b87a0.cpp

void func_001b9b28(u32 a0) asm("_Z13func_001b9b28j");
// 0x001b9230: definition moved into src/anon/unit_001b87a0.cpp

void func_001b9b28(u32 obj) {
    D_00351210 = obj;

    if (func_0019c768(obj) == 0) {
        if (func_001c0cd8(obj) != 0) {
            YS__OBJ__make_matrix((u32)((U1b87a0Obj*)obj)->parent_1b87a0);
        }

        YS__OBJ__make_matrix(obj);
        YS__MOTION__calc(obj + 320, obj + 1712);

        if (func_0019c470(obj) == 0) {
            YS__OBJOCC__set_matrix(obj + 2048, obj);
        }

        u32 t7 = ((U1b87a0Obj*)obj)->clsn_510;
        if (t7 != 0) {
            YS__OBJCLSN__set(t7);
        }
    }

    U1b87a0Obj* o = (U1b87a0Obj*)obj;
    o->flags_7f8 = o->flags_7f8 | 0x500;
}
}  // namespace n001b9b28

// 001b9bc8 (was src/anon/batch_wcx2.cpp)
namespace n001b9bc8 {
// ---- 001b9bc8
extern u8* ys_obj_list asm("ys_obj_list");
s32 func_0019baa8(u8*) asm("func_0019baa8");
static inline u8* Next_001b9bc8(u8* n) { if (!n) return ys_obj_list; return (u8*)((U1b87a0Obj*)n)->next; }
u8* ct_001b9bc8(u8* p) asm("_Z13YS__OBJ__Eachjjjj");
u8* ct_001b9bc8(u8* p) asm("_Z13YS__OBJ__Eachjjjj");
u8* ct_001b9bc8(u8* p) {
    while ((p = Next_001b9bc8(p)) && func_0019baa8(p)) {}
    return p;
}
}  // namespace n001b9bc8

// 001b9c28 (was src/anon/batch_w7.cpp)
namespace n001b9c28 {
extern u32 ys_control_off_bits[] asm("ys_control_off_bits");
// 0x001b90c8: definition moved into src/anon/unit_001b87a0.cpp

// Sets control-off bit i in the global bitset.
void control_off(s32 i) asm("_ZN2YS3OBJ10ControlOffEi");
void control_off(s32 i) asm("_ZN2YS3OBJ10ControlOffEi");
void control_off(s32 i) {
    ys_control_off_bits[(u32)i >> 5] |= 1 << (i & 31);
}
}  // namespace n001b9c28

// 001b9c58 (was src/anon/tiny_auto80_solver.cpp)
namespace n001b9c58 {
void func_001b9c58(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_001b9c58jjjjjjjj");
extern u8 ys_control_off_bits asm("ys_control_off_bits");
// Clears bit `a0` in the world flag bit table.
void func_001b9c58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_001b9c58jjjjjjjj");
void func_001b9c58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 idx = a0 >> 5;
    u32 base = (u32)&ys_control_off_bits;
    idx <<= 2;
    idx += base;
    a0 &= 31;
    u32 mask = 1;
    u32 val = *(u32*)idx;
    mask <<= a0;
    mask = ~mask;
    val &= mask;
    *(u32*)idx = val;
}
}  // namespace n001b9c58

// 001b9c90 (was src/anon/batch_w66.cpp)
namespace n001b9c90 {
// 0x001b9380: definition moved into src/anon/unit_001b87a0.cpp
// ---- 001b9c90
u32 func_0016a040(U1b87a0Obj*) asm("func_0016a040");
s32 func_00105300(void) asm("func_00105300");
extern u32 ys_control_off_bits[] asm("ys_control_off_bits");
// Returns whether an object may be controlled now (not locked by flags or the script).
s32 YS__OBJ___OVR_is_control(U1b87a0Obj* p) asm("YS__OBJ___OVR_is_control");
s32 YS__OBJ___OVR_is_control(U1b87a0Obj* p) {
    s32 r = 0;
    u32 id = func_0016a040(p);
    if (!(ys_control_off_bits[id >> 5] & (1 << (id & 31))) && !(p->flags_10c & 0x200000) && !func_00105300()) {
        if (func_0016a040(p) || (p->flags_7f8 & 0x80)) r = 1;
    }
    return r;
}
}  // namespace n001b9c90

// 001b9d40 (was src/anon/batch_w47.cpp)
namespace n001b9d40 {
// 001b84b8: moved to src/anon/unit_001b82d8.cpp

s32 YS__OBJ__can_control(U1b87a0Obj* p) asm("YS__OBJ__can_control");
// 001b84b8: moved to src/anon/unit_001b82d8.cpp

s32 YS__OBJ__can_control(U1b87a0Obj* p) {  // vtable_call_slot64_flags
    s32 r = 0;
    if ((*(s32 (**)(U1b87a0Obj*))(p->vt_bytes + 64))(p)) {
        u32 f = p->flags_160;
        s32 t = 0;
        if (f & 4) goto one;
        if (f & 8) goto one;
        if (!(f & 16)) goto done;
    one:
        t = 1;
    done:
        r = t;
    }
    return r;
}
}  // namespace n001b9d40

// 001b9db0 (was src/anon/batch_w93.cpp)
namespace n001b9db0 {
// Loads the field's map resource, publishes it, and folds its flags into the global field state.
// 001bacd0: moved to src/anon/unit_001ba7e0.cpp

struct W93Ob;
struct W93ObVt { u8 pad[40]; void (*kill)(W93Ob*); u8 p2[60 - 44]; s32 (*prio)(W93Ob*); };
struct W93Ob { W93ObVt* vt; u8 pad[264 - 4]; u32 flags; u8 p2[768 - 268]; u8 f768[2228 - 768]; W93Ob* next; };
void YS__PRIZE__ClearAll(void) asm("YS__PRIZE__ClearAll");
void YS__PRIZEBOX__ClearAll(void) asm("YS__PRIZEBOX__ClearAll");
void YS__OBJ__DetachAll(void) asm("YS__OBJ__DetachAll");
void YS__LIMIT__DestroyGlobal(void) asm("YS__LIMIT__DestroyGlobal");
void YS__CHANGEIN__Stop(void) asm("YS__CHANGEIN__Stop");
void YS__CHANGEFORM__End(void) asm("YS__CHANGEFORM__End");
void YS__SUMMON__Stop(void) asm("YS__SUMMON__Stop");
void YS__MAGIC__ClearAll(void) asm("YS__MAGIC__ClearAll");
void func_001ba740(void) asm("func_001ba740");
void YS__ATTACK__Exit(void) asm("YS__ATTACK__Exit");
void func_001d6c58(void) asm("func_001d6c58");
extern W93Ob* ys_obj_list asm("ys_obj_list");
extern u8 str_event[] asm("str_event");
void func_00188120(void*, void*) asm("func_00188120");
s32 func_001c0cd8(W93Ob*) asm("func_001c0cd8");
void YS__OBJ__reset_first_pos(W93Ob*) asm("YS__OBJ__reset_first_pos");
static inline W93Ob* W93Next(W93Ob* o) { if (!o) return ys_obj_list; return o->next; }
// Runs the per-frame subsystem updates, then culls or refreshes every live object by priority.
void YS__OBJ__LeaveAll(s32 lim) asm("YS__OBJ__LeaveAll");
// Runs the per-frame subsystem updates, then culls or refreshes every live object by priority.
void YS__OBJ__LeaveAll(s32 lim)
{
    W93Ob* o = 0;
    YS__PRIZE__ClearAll(); YS__PRIZEBOX__ClearAll(); YS__OBJ__DetachAll(); YS__LIMIT__DestroyGlobal();
    YS__CHANGEIN__Stop(); YS__CHANGEFORM__End(); YS__SUMMON__Stop(); YS__MAGIC__ClearAll();
    func_001ba740(); YS__ATTACK__Exit(); func_001d6c58();
    while ((o = W93Next(o))) {
        if (o->flags & 0x80000) continue;
        if (o->vt->prio(o) >= lim) {
            o->vt->kill(o);
        } else {
            func_00188120(o->f768, str_event);
            if (!func_001c0cd8(o)) YS__OBJ__reset_first_pos(o);
        }
    }
}
}  // namespace n001b9db0

// 001b9ee8 (was src/anon/batch_w59.cpp)
namespace n001b9ee8 {
// --- 001b9ee8
extern u8* ys_obj_list asm("ys_obj_list");
static inline U1b87a0Obj* Next1b9(U1b87a0Obj* o) {
    if (!o) return (U1b87a0Obj*)ys_obj_list;
    return o->next;
}
// Hides every object (skipping those with flag 0x20) whose draw level is below lim.
void YS__OBJ__Hide(s32 lim) asm("YS__OBJ__Hide");
void YS__OBJ__Hide(s32 lim) {
    U1b87a0Obj* o = 0;
    while ((o = Next1b9(o))) {
        if (o->flags_588 & 0x20) continue;
        typedef s32 (*Fn)(U1b87a0Obj*);
        if ((*(Fn*)(o->vt_bytes + 60))(o) < lim) o->flags_10c |= 0x80;
    }
}
}  // namespace n001b9ee8

// 001b9f80 (was src/anon/batch_wcx.cpp)
namespace n001b9f80 {
extern u8* ys_obj_list asm("ys_obj_list");
static inline U1b87a0Obj* NextB(U1b87a0Obj* n) { if (!n) return (U1b87a0Obj*)ys_obj_list; return n->next; }
typedef s32 (*Fn60)(U1b87a0Obj*);
// Shows every object whose draw level is below lv.
void YS__OBJ__Show(s32 lv) asm("YS__OBJ__Show");
void YS__OBJ__Show(s32 lv)
{
    U1b87a0Obj* n = 0;
    while ((n = NextB(n))) {
        if (n->flags_588 & 0x20) continue;
        if ((*(Fn60*)(n->vt_bytes + 60))(n) < lv) n->flags_10c &= ~0x80;
    }
}
}  // namespace n001b9f80

// 001ba020 (never written before): empty function.
namespace n001ba020 {
void func_001ba020(void) asm("func_001ba020");
void func_001ba020(void) {}
}  // namespace n001ba020

// 001ba028 (was src/anon/batch_w23.cpp)
namespace n001ba028 {
// 0x001af360: definition moved into src/anon/unit_001ada38.cpp

struct L1b { u8 pad[2228]; L1b* next; };
extern L1b* ys_obj_list asm("ys_obj_list");
static inline L1b* list1b_next(L1b* n) { if (!n) return ys_obj_list; return n->next; }
static inline bool list1b_has(L1b* o) {
    L1b* n = 0;
    while ((n = list1b_next(n)) != 0) {
        if (n == o) return true;
    }
    return false;
}
// Is o in the list?
u8 YS__OBJ__is_valid(L1b* o) asm("YS__OBJ__is_valid");
// Is o in the list?
u8 YS__OBJ__is_valid(L1b* o) {  // list_contains_ptr
    return list1b_has(o);
}
}  // namespace n001ba028

// File statics: the object lists (live, dying, update order) and the control-off bitset.
// gcc makes the static initialiser (0x1ba060) and the _GLOBAL__I_/_GLOBAL__D_ stubs.
namespace nstatics {
struct ObjList {
    u8* head;
    u8* tail;
    ObjList() { head = 0; tail = 0; }
    ~ObjList() {}
};
struct CtrlBits {
    u32 w;
    CtrlBits() { w = 0; }
};
static ObjList s_list0 asm("ys_obj_list");
static ObjList s_list1 asm("D_01d48da8");
static ObjList s_list2 asm("ys_obj_exec_list");
static CtrlBits s_ctrl asm("ys_control_off_bits");
}  // namespace nstatics
