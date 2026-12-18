/*
 * System overview: field objects, menu flags, teamwork buffers and the test talk and check jobs.
 * What it does in the game: YS::FIELDOBJ is the base of objects placed in the field; menu flags are
 *   bits checked and set by scripts; teamwork buffers are cached per key; the job code runs talk and
 *   check reactions (Sora and the NPC turn to face each other, a message window opens and the job
 *   waits for it).
 * Main functions: YS::FIELDOBJ constructors, MENUFLAG_Check, YS::MENUFLAG::Set,
 *   YS::TEAMWORK::Alloc, YS::SYSRC::check, talk, job_start_with_buffer, the job tasks,
 *   YS::TEST_LIBRETTO::Callback, win_wait_job_obj.
 * Globals: menuflag_bits, ys_status_flags, ys_fieldobj_vtable.
 */
#include "../common/types.h"
#include "../yasui/libys/target.hpp"
#include "../global/task.h"
#include "unit_00185d10_obj.h"
// View of YS::LOCKON (YsLockon in unit_0019ba60_obj.h).
struct LockonV { u8 pad_0x0[0x2c]; u32 field_2c; };

// 0x1a6a10-0x1a7588: a small buffer cache (8 entries keyed by id), field object
// helpers, menu flag bits, and two window "job" tasks that hold a target object while
// a window is open (job data in s_job, its YS::TARGET built by the static init).

struct V4 {
    f32 x, y, z, w;
    V4() {}
    V4& operator=(const V4& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    V4 operator-(const V4& o) const {
        V4 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(this), "r"(&o) : "memory");
        return r;
    }
} __attribute__((aligned(16)));

struct JobTask { u32 f0; u32 p; };
// Job buffer handle: pool and the buffer taken from it.
struct JobBuf { u32 pool; u32 buf; };
struct WinMsg { u16 type; u16 pad; u32 arg; };
struct WinTask { u8 pad[16]; u32 task; };
struct CacheEnt { u32 key; u8* buf; };
union U1a6a20 { u8* p; u32 u; };
struct S20 { u32 w[5]; };
struct Job { u8* obj; YS::TARGET tgt; };
struct JobW { u32 b; S20 s; };

static CacheEnt s_cache[8] asm("D_01c6cb30");
static s32 s_count asm("D_01c6cb70");
// The job's object pointer and its target are two file statics; the code reaches both
// through a Job view of the pointer's address.
static u8* s_job_obj asm("D_01c6cb78") __attribute__((aligned(8)));
static YS::TARGET s_job_tgt asm("D_01c6cb7c") __attribute__((aligned(4)));
#define s_job (*(Job*)((u8*)&s_job_tgt - 4))

extern u32 menuflag_bits[] asm("menuflag_bits");
extern u32 ys_status_flags asm("ys_status_flags");
extern u8 fieldobj_mark_history asm("fieldobj_mark_history");
extern void* ys_fieldobj_vtable[] asm("ys_fieldobj_vtable");

void* f_alloc(u32) asm("func_001050d8");
void f_free(u32) asm("func_00105110");
void f_memclr(void*, u32) asm("bzero");
void f_btlobj_ctor(u8*, u32, u32, u32) asm("func_001b3b70");
void* f_get_serial(void*) asm("_ZN2YS3OBJ10get_serialEv");
void f_history_set(void*, void*) asm("YS__HISTORY__set");
u8 f_history_test(void*, void*) asm("idset_group_contains");
void f_menuflag_changed(void) asm("YS__LINK_FLAG__Check");
void f_pool_free(u32) asm("YS__LIBRETTO__Free");
u32 f_pool_alive(u32, u32, u32, u32) asm("YS__LIBRETTO__exec");
u32 f_pool_alloc(u32, u32) asm("libretto_slot_alloc");
u8* f_task_start(s32, s32, u32, s32) asm("FIELD__CreateThread");
u32 f_rec_copy(u32) asm("YS__SELECTOR__SetPauseMode");
void f_rec_restore(u32) asm("func_001c11a8");
void f_lock(u32) asm("func_001b9c28");
void f_unlock(u32) asm("func_001b9c58");
void f_task_wait(u32, s32) asm("func_00102448");
u8 f_win_busy(void) asm("YS__COMMAND_ELEM__Get");
u8 f_win_wait(u8*, u32) asm("YS__OBJ__can_decide");

// ---- buffer cache ----

void YS__TEAMWORK__Init() asm("YS__TEAMWORK__Init");
void YS__TEAMWORK__Init() {
    s_count = 0;
}

// Teamwork buffer: returns the cached buffer for `key` (marking it used) or allocates
// and clears a new `n`+1 byte buffer and caches it.
u8* YS__TEAMWORK__Alloc(u32 key, u32 n) asm("YS__TEAMWORK__Alloc");
u8* YS__TEAMWORK__Alloc(u32 key, u32 n) {
    s32 i;
    CacheEnt* e;
    u8* b;
    for (i = 0; i < s_count; i++) {
        if (s_cache[i].key == key) {
            s_cache[i].buf[0] = 1;
            return s_cache[i].buf;
        }
    }
    n++;
    b = (u8*)f_alloc(n);
    f_memclr(b, n);
    e = &s_cache[s_count++];
    e->key = key;
    ((U1a6a20*)&e->buf)->u = (u32)b;
    return b;
}

void YS__TEAMWORK__FreeAll(void) {
    for (s32 i = 0; i < s_count; i++) f_free((u32)s_cache[i].buf);
    s_count = 0;
}

// ---- two object constructors ----

struct B600 { u32 lo : 3; u32 m : 4; u32 rest : 25; };
// Field object constructor: builds the battle object and sets field-object defaults.
void YS__FIELDOBJ__ctor_base(u8* p, u32 a, u32 b) asm("YS__FIELDOBJ__ctor_base");
void YS__FIELDOBJ__ctor_base(u8* p, u32 a, u32 b) {
    f_btlobj_ctor(p, a, 4, b);
    *(void**)p = ys_fieldobj_vtable;
    ((YsBtlObj*)p)->flags_588 |= 0x100;
    ((YsBtlObj*)p)->field_3b0 = 3;
    ((B600*)&((YsBtlObj*)p)->flags_600)->m = 1;
    ((YsBtlObj*)p)->field_abc[0] |= 4;
}

// Field object constructor: builds the battle object and sets field-object defaults.
void YS__FIELDOBJ__FIELDOBJ(u8* p, u32 a, u32 b) asm("YS__FIELDOBJ__FIELDOBJ");
void YS__FIELDOBJ__FIELDOBJ(u8* p, u32 a, u32 b) {
    f_btlobj_ctor(p, a, 4, b);
    *(void**)p = ys_fieldobj_vtable;
    ((YsBtlObj*)p)->flags_588 |= 0x100;
    ((YsBtlObj*)p)->field_3b0 = 3;
    ((B600*)&((YsBtlObj*)p)->flags_600)->m = 1;
    ((YsBtlObj*)p)->field_abc[0] |= 4;
}

// ---- field object history ----

void FIELDOBJ_mark_history(void*) asm("_ZN2YS8FIELDOBJ12mark_historyEv");
void FIELDOBJ_mark_history(void* o) {
    f_history_set(&fieldobj_mark_history, f_get_serial(o));
}

u32 FIELDOBJ_is_mark_history(void*) asm("_ZN2YS8FIELDOBJ15is_mark_historyEv");
u32 FIELDOBJ_is_mark_history(void* o) {
    return f_history_test(&fieldobj_mark_history, f_get_serial(o));
}

// ---- menu flags ----

void YS__MENUFLAG__Set(u32 n) asm("YS__MENUFLAG__Set");
void YS__MENUFLAG__Set(u32 n) {
    menuflag_bits[n >> 5] |= 1 << (n & 31);
    f_menuflag_changed();
}

void MENUFLAG_Reset(u32) asm("_ZN2YS8MENUFLAG5ResetEi");
void MENUFLAG_Reset(u32 n) {
    menuflag_bits[n >> 5] &= ~(1 << (n & 31));
}

// Returns whether the given menu flag bit is set.
u32 MENUFLAG_Check(u32) asm("_ZN2YS8MENUFLAG5CheckEi");
u32 MENUFLAG_Check(u32 n) {
    u32 idx = n >> 5;
    u32* p = (u32*)((u32)&menuflag_bits + (idx << 2));
    u32 bit = n & 31;
    u32 val = *p;
    u32 mask = 1u << bit;
    return (val & mask) != 0;
}

// ---- job pool handle ----

void job_buffer_free(JobBuf* jobBuf) asm("job_buffer_free");
void job_buffer_free(JobBuf* jobBuf) {
    u32 p = jobBuf->buf;
    if (p != 0u) f_pool_free(p);
}

void YS__SYSRC__dtor(u32 jobBuf) asm("YS__SYSRC__dtor");
void YS__SYSRC__dtor(u32 jobBuf) {
    u32 p = ((JobBuf*)jobBuf)->buf;
    if (p != 0u) f_pool_free(p);
}

// Test thread for the libretto: frees its job buffer once the job is done.
void YS__TEST_LIBRETTO__ExecThread(u32 jobBuf, u32 a1, u32 a2, u32 a3) {
    if (f_pool_alive(((JobBuf*)jobBuf)->buf, a1, a2, a3) == 0u) {
        f_pool_free(((JobBuf*)jobBuf)->buf);
        ((JobBuf*)jobBuf)->buf = 0;
    }
}

void f_job_poll(u32, u32) asm("_Z29YS__TEST_LIBRETTO__ExecThreadjjjj");
// Starts a job with a buffer (allocated if needed) and its settings.
void job_start_with_buffer(u32* p, u32 b, S20* src, u32 d, u32 e) asm("job_start_with_buffer");
void job_start_with_buffer(u32* p, u32 b, S20* src, u32 d, u32 e) {
    if (!p[1]) p[1] = f_pool_alloc(p[0], e);
    ((JobW*)&s_job_obj)->b = b;
    ((JobW*)&s_job_obj)->s = *src;
    ((TASK*)f_task_start(1, 15000, d, 4096))->user[0] = (u32)p;
}

void func_001a6ef0(JobTask* t) asm("func_001a6ef0");
s32 YS__TEST_LIBRETTO__Callback(WinMsg* m, WinTask* t) asm("YS__TEST_LIBRETTO__Callback");
// Starts a test check job.
void YS__SYSRC__check(u32 a0, u32 a1, u32 a2) asm("YS__SYSRC__check");
void YS__SYSRC__check(u32 a0, u32 a1, u32 a2) {
    f_rec_copy(12);
    f_lock(0);
    job_start_with_buffer((u32*)a0, a1, (S20*)a2, (u32)&func_001a6ef0, (u32)&YS__TEST_LIBRETTO__Callback);
}

// ---- job 1: hold the target while a window is open ----

V4 f_tgt_pos(YS::TARGET*) asm("YS__TARGET__get_pos");
V4* f_obj_pos(void*) asm("YS__OBJ__get_pos");
void f_obj_look(void*, const V4&) asm("YS__OBJ__set_wish_dir");
void f_npc_before(void*) asm("YS__NPC__before_check");
void f_npc_after(void*) asm("_ZN2YS3NPC11after_checkEv");
u32 f_event_exec(void) asm("_ZN2YS5EVENT6IsExecEv");

// Job task: turns the object toward its target, runs one step of the job and, when no
// event runs any more, unlocks and restores the saved state.
void func_001a6ef0(JobTask* t) asm("func_001a6ef0");
void func_001a6ef0(JobTask* t) {
    u32 p = t->p;
    YS::TARGET* tg = &s_job_tgt;
    u8* o = (u8*)tg->m_obj;
    V4 pos;
    pos = f_tgt_pos(tg);
    f_obj_look(((u8**)tg)[-1], pos - *f_obj_pos(((u8**)tg)[-1]));
    if (((YsBtlObj*)o)->flags_588 & 8) f_npc_before(o);
    f_job_poll(p, (u32)t);
    if (((YsBtlObj*)o)->flags_588 & 8) f_npc_after(o);
    if (!f_event_exec()) {
        f_unlock(0);
        f_rec_restore(12);
    }
}

// ---- job 1: window message handler ----

void* w_Alloc(u32) asm("_ZN4AREA5AllocEj");
struct Win;
struct WinVt { void* f[8]; void (*Close)(Win*); };
struct Win { WinVt* vt; u8 pad[0x6c]; s32 state; u8 pad2[0xb6c - 0x74]; };
void w_WinObj2D(void*, Win*) asm("_ZN2YS12WINDOW_OBJ2DC1EPNS_6WINDOWE");
s32 f_win_wait_arg(s32) asm("win_wait_job_obj");
void f_win_open_a(Win*, u32) asm("YS__WINDOW_CHECK__WINDOW_CHECK");
void f_win_open_b(Win*, u32) asm("YS__WINDOW_TALK__ctor_dup");
static inline bool w_IsOpen(Win* w) { return w->state != 3; }

// Libretto test callback: on an open message, opens a message window, waits until it
// closes or the wait ends, then closes it.
s32 YS__TEST_LIBRETTO__Callback(WinMsg* m, WinTask* t) asm("YS__TEST_LIBRETTO__Callback");
s32 YS__TEST_LIBRETTO__Callback(WinMsg* m, WinTask* t) {
    u32 task = t->task;
    if (m->type == 1) {
        u32 arg = m->arg;
        Win* w = (Win*)w_Alloc(0xb6c);
        f_win_open_a(w, arg);
        w_WinObj2D(w_Alloc(0x1c), w);
        while (w_IsOpen(w) && f_win_wait_arg(14)) f_task_wait(task, 0);
        w->vt->Close(w);
    }
    return 1;
}

// ---- job 2: party members face the target while the window is open ----

void func_001a7108(JobTask* t) asm("func_001a7108");
s32 func_001a7440(WinMsg* m, WinTask* t) asm("func_001a7440");

// Starts a test talk job.
void YS__SYSRC__talk(u32 a0, u32 a1, u32 a2) asm("YS__SYSRC__talk");
void YS__SYSRC__talk(u32 a0, u32 a1, u32 a2) {
    f_rec_copy(12);
    f_lock(0);
    job_start_with_buffer((u32*)a0, a1, (S20*)a2, (u32)&func_001a7108, (u32)&func_001a7440);
}

u8* f_party_get(s32) asm("_ZN2YS5PARTY3GetEi");
void f_member_face(u8*, f32, f32, f32) asm("_Z15YS__FADE__startjfff");
u32 f_npc_check(void*) asm("YS__NPC__talk_eye");
void f_tgt_lock(YS::TARGET*, u32) asm("dk__TalkCamera__create");
void f_tgt_unlock(void) asm("dk__TalkCamera__destroy");
V4 f_obj_dir(void*) asm("YS__OBJ__get_dir");
void f_npc_face(void*, V4*, f32) asm("YS__NPC__before_talk");
void f_npc_end(void*) asm("YS__NPC__after_talk");
void f_obj_set_dir(void*, const V4&) asm("_ZN2YS3OBJ7set_dirERKN2kn7FVectorE");
void f_motion_set(u8*, s32, f32, f32) asm("_Z19YS__MOTION__start_2iiff");
void f_texanm_start(void*, s32) asm("_ZN2YS3OBJ12texanm_startEi");
void f_texanm_stop(void*, s32) asm("_ZN2YS3OBJ11texanm_stopEi");

// Job task for the talk reaction command: turns Sora and the NPC to face each other,
// sets their motions and texture animations, runs the talk event and restores them
// afterwards.
void func_001a7108(JobTask* t) {
    u32 p = t->p;
    u8* o = (u8*)s_job_tgt.m_obj;
    V4 pos;
    V4 dir;
    s32 i;
    u8* m;
    *&((LockonV*)((YsBtlObj*)s_job_obj)->lockon)->field_2c |= 1;
    ys_status_flags |= 0x100;
    *&((YsBtlObj*)s_job_tgt.m_obj)->flags_108 |= 4;
    pos = f_tgt_pos(&((Job*)&s_job_obj)->tgt);
    f_obj_look(s_job_obj, pos - *f_obj_pos(s_job_obj));
    f_tgt_lock(&s_job_tgt, !(((YsBtlObj*)o)->flags_588 & 8) || f_npc_check(o));
    for (i = 0; i < 3; i++) {
        m = f_party_get(i);
        if (m && !(((YsBtlObj*)m)->flags_7f8 & 0x10)) f_member_face(((YsBtlObj*)m)->fade_82c_bytes, 1.0f, 0.0f, 10.0f);
    }
    dir = f_obj_dir(o);
    if (((YsBtlObj*)o)->flags_588 & 8) {
        f_npc_face(o, f_obj_pos(s_job_obj), 0.0f);
    } else {
        f_obj_set_dir(o, *f_obj_pos(s_job_obj) - *f_obj_pos(o));
    }
    f_motion_set(o + 320, 50, 0.0f, 0.0f);
    f_texanm_start(o, 33);
    f_job_poll(p, (u32)t);
    if (!f_event_exec()) {
        f_obj_set_dir(o, dir);
        f_texanm_stop(o, 33);
        if (((YsBtlObj*)o)->flags_588 & 8) f_npc_end(o);
        else f_motion_set(o + 320, 0, 0.0f, 0.0f);
        f_tgt_unlock();
        f_task_wait((u32)t, 0);
        for (i = 0; i < 3; i++) {
            m = f_party_get(i);
            if (m && !(((YsBtlObj*)m)->flags_7f8 & 0x10)) f_member_face(((YsBtlObj*)m)->fade_82c_bytes, 0.0f, 1.0f, 10.0f);
        }
        f_unlock(0);
        *&((LockonV*)((YsBtlObj*)s_job_obj)->lockon)->field_2c &= ~1;
        ys_status_flags &= ~0x100;
        *&((YsBtlObj*)s_job_tgt.m_obj)->flags_108 &= ~4;
        f_rec_restore(12);
    }
}

// ---- job 2: window message handler ----

s32 func_001a7440(WinMsg* m, WinTask* t) {
    u32 task = t->task;
    if (m->type == 1) {
        u32 arg = m->arg;
        Win* w = (Win*)w_Alloc(0xb6c);
        f_win_open_b(w, arg);
        w_WinObj2D(w_Alloc(0x1c), w);
        while (w_IsOpen(w) && f_win_wait_arg(10)) f_task_wait(task, 0);
        w->vt->Close(w);
    }
    return 1;
}

// Waits for a window job to finish.
u8 win_wait_job_obj(void) asm("win_wait_job_obj");
u8 win_wait_job_obj(void) {
    u32 v = f_win_busy();
    ((YsBtlObj*)s_job.obj)->field_9b0 = 0;
    return f_win_wait(s_job.obj, v);
}
