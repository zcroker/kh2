/*
 * System overview: the Drive form change task (YS::CHANGEFORM).
 * What it does in the game: runs a Drive form change: plays the change effect and light, swaps the
 *   player model and motion to the new form, and releases the party members used up by the change.
 * Connections: YS::SACRIFICE (IsExec, src/yasui/libys/sacrifice.cpp), YS::OBJ, and Sora's command
 *   handler (unit_001d12e8.cpp) which starts it. Globals: D_00351eb8, ys_blur_work.
 * Notes: the comments list the declaration details that were needed for a byte match.
 */
// Linked unit 0x001b65e0-0x001b6a50 (drive form change task; was whole asm in src/anon/asm_001b65e0.s).
// Notes for the next reader:
//  - YS__SACRIFICE__IsExec takes no argument (see its definition in src/yasui/libys/sacrifice.cpp). Old drafts passed the task
//    to it, which made the scheduler pull the wait call's arguments of the first loop into the last test block.
//  - YS__OBJ__is_valid is declared with a 64-bit (long) parameter here. This is a guess that only changes register
//    allocation order: the load of c->obj becomes a load plus a tied copy inside the second wait loop, which keeps the
//    live-range copy of `task` for that loop behind `task` itself, so both stay in s3. The emitted code for the call is
//    the same `lw a0,0(s2)` either way.
//  - zero is read through an int so that gcse does not turn the later `mov.s f12,f20` into a constant load.
//  - The 16-byte copies use the lq/sq operator= idiom of the neighbouring units.
#include "../common/types.h"

namespace n001b65e0 {
extern "C" {
struct __attribute__((aligned(16))) W1624Q { f32 f[4];
    inline W1624Q& operator=(const W1624Q& rhs) {
        if (this == &rhs) return *this;
        asm("lq $8, 0(%1);sq $8, 0(%0);" : : "r"(this), "r"(&rhs) : "t0", "memory");
        return *this; } };
struct W1624Cam { W1624Q pos; f32 a, b, c, d, e; };
typedef struct W1624Obj W1624Obj;
typedef struct W1624ObjVt { void* _00[8]; void (*release)(W1624Obj*); } W1624ObjVt;
typedef struct W1624SubVt { void* _00[3]; void (*init)(void*, W1624Obj*, f32); } W1624SubVt;
typedef struct W1624Sub { W1624SubVt* vt; } W1624Sub;
struct W1624Obj {
    W1624ObjVt* vt; u8 _004[8]; W1624Sub* sub; u8 _010[16]; W1624Q pos; u8 _030[0x90];
    W1624Cam cam; u8 _0f0[0x50]; u8 motion[0x41c]; f32 f55c; u8 _560[0x298]; u32 f7f8; u8 _7fc[0x2cc];
    s32 fac8; s32 facc; u8 _ad0[0x68]; s32 fb38; u8 _b3c[4]; s32 fb40; u8 _b44[0x28]; s32 mode;
};
typedef struct W1624Eff { u8 _00[0x10]; u32 flags; } W1624Eff;
typedef struct W1624Change { W1624Obj* obj; s32 form; s32 id; u32 flags; W1624Eff* eff; u8 _14[8]; u8 restore; } W1624Change;
typedef struct W1624Fade { u8 _00[0x0c]; s32 f0c; s32 f10; } W1624Fade;
extern u8 D_00351eb8[];
extern W1624Fade ys_blur_work;
bool YS__MUTEX__is_lock(void*, s32);
void func_001c8d80(void*, s32);
W1624Eff* func_001b1928(s32);
void YS__LIGHT__set_color(W1624Eff*, s32, s32, s32, s32, f32);
void TASK__sleep_2(void*, f32);
void func_0019ec88(W1624Fade*);
void func_0019ecb0(W1624Fade*, f32);
void YS__CACHE_BUFF__WaitFlush(void*);
void func_00170320(s32);
void func_0016ef28(s32);
void func_00170888(void*);
s32 YS__OBJ__is_exist(W1624Obj*);
s32 YS__MOTION__is_in_loop(void*);
s32 YS__SACRIFICE__IsExec(void);
void func_00102448(void*, s32);
void fade_to_zero(W1624Eff*, f32);
void func_0019ed78(W1624Fade*, f32);
void func_0019ca20(s32);
void* func_001050d8(u32);
void* func_0016e920(s32);
s32 YS__OBJ__get_pos(W1624Obj*);
void YS__SORA__SORA(W1624Obj*, void*, s32, s32, s32, f32);
void YS__MOTION__start_2(void*, s32, f32, f32);
void YS__CHANGEFORM__dtor(W1624Change*);
void YS__TARGET__Replace(W1624Obj*, W1624Obj*);
void YS__SIGNAL__Replace(W1624Obj*, W1624Obj*);
void ryj__PAX__Rebind(W1624Obj*, W1624Obj*);
void YS__ATTACK__Replace(W1624Obj*, W1624Obj*);
void YS__EVENT__Replace(W1624Obj*, W1624Obj*);
void YS__LOOKAT__Replace(W1624Obj*, W1624Obj*);
void Ts__OBJATTACH__Replace(W1624Obj*, W1624Obj*);
void kn__Friend__setPartyCharaAddress(void);
s32 YS__OBJ__is_valid(long);
void YS__SACRIFICE__WaitStable(void*);

static inline bool W1624IsForm(W1624Change* c) { if (c->form == 0) return 0; if (c->form < 7) return 1; return 0; }
static inline bool W1624NoFlag(void* p, s32 i) { return !YS__MUTEX__is_lock(p, i); }

// Runs a Drive form change: plays the change effect and light, swaps the
// player model and motion to the new form, and releases the party members
// used up by the change.
/*TARGET 001b65e0*/
void YS__CHANGEFORM__exec(W1624Change* c, void* task, u32 x, u32 y) asm("_Z20YS__CHANGEFORM__execjjjj");
void YS__CHANGEFORM__exec(W1624Change* c, void* task, u32 x, u32 y)
{
    f32 zero;
    s32 two;
    W1624Cam cam;
    W1624Q pos;
    W1624Obj* n;
    void* info;
    s32 m;
    s32 iz = 0; zero = *(f32*)&iz;
    cam.pos.f[0] = zero; cam.pos.f[1] = zero; cam.pos.f[2] = zero; cam.pos.f[3] = zero;
    cam.a = zero; cam.b = zero; cam.c = zero; cam.d = zero; cam.e = zero;

    if (W1624IsForm(c)) {
        if (W1624NoFlag(D_00351eb8, 0)) func_001c8d80(D_00351eb8, 0);
        c->eff = func_001b1928(0);
        c->eff->flags |= 2;
        two = 2;
        YS__LIGHT__set_color(c->eff, 48, 48, 48, 128, 12.0f);
        TASK__sleep_2(task, 30.0f);
        func_0019ec88(&ys_blur_work);
        ys_blur_work.f0c = two;
        ys_blur_work.f10 = two;
        func_0019ecb0(&ys_blur_work, zero);
        YS__CACHE_BUFF__WaitFlush(task);
        func_00170320(5000);
        func_0016ef28(c->form);
        func_00170888(task);
        
                while (YS__OBJ__is_exist(c->obj) && !YS__MOTION__is_in_loop(c->obj->motion) && YS__SACRIFICE__IsExec())
                func_00102448(task, 0);

        func_00102448(task, 2);
        fade_to_zero(c->eff, 15.0f);
        c->eff = 0;
        func_0019ed78(&ys_blur_work, 20.0f);
    }
    if (!YS__OBJ__is_exist(c->obj)) return;

    cam = c->obj->cam;
    pos = c->obj->pos;
    if (c->obj->fb40) {
        func_0019ca20(c->obj->fb40);
        c->obj->fb40 = 0;
    }
    c->obj->vt->release(c->obj);
    n = (W1624Obj*)func_001050d8(0xb80);
    info = func_0016e920(c->id);
    m = YS__OBJ__get_pos(c->obj);
    YS__SORA__SORA(n, info, c->form, c->obj->fb38, m, c->obj->f55c);
    c->flags |= 8;
    n->fac8 = c->obj->fac8;
    c->obj->fac8 = 0;
    n->facc = c->obj->facc;
    c->obj->facc = 0;
    if (c->obj->f7f8 & 4) {
        YS__MOTION__start_2(c->obj->motion, 0, 0.0f, 0.0f);
        n->mode = 3;
    } else if (c->form < 7) {
        u32 fl = c->flags & 1;
        if (fl) {
            if (c->form == 0) {
                n->sub->vt->init(n->sub, n, 0.0f);
                if (c->flags & 2) n->cam = cam;
                n->pos = pos;
                n->pos.f[1] = 0.0f;
            }
            n->mode = 2;
        } else {
            n->mode = 1;
        }
    }
    YS__CHANGEFORM__dtor(c);
    YS__TARGET__Replace(c->obj, n);
    YS__SIGNAL__Replace(c->obj, n);
    ryj__PAX__Rebind(c->obj, n);
    YS__ATTACK__Replace(c->obj, n);
    YS__EVENT__Replace(c->obj, n);
    YS__LOOKAT__Replace(c->obj, n);
    Ts__OBJATTACH__Replace(c->obj, n);
    kn__Friend__setPartyCharaAddress();
    c->flags |= 4;
    while (YS__OBJ__is_valid((long)c->obj)) func_00102448(task, 0);
    func_00102448(task, 2);
    if (c->restore) {
        func_00170888(task);
        YS__SACRIFICE__WaitStable(task);
    }
}
}
}  // namespace n001b65e0
