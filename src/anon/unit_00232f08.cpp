/*
 * System overview: cutscene (event) commands for actors and motions (sa::EVENT).
 * What it does in the game: during an event the script hands objects to the cutscene (actor flags),
 *   loads their motion files into read slots, plays blended motion sequences, moves objects along an
 *   arc, and spawns mobs and save points as the event asks.
 * Main functions: sa::EVENT::setActorParam, getMotionFileName, motion_read_set, motion_ctrl,
 *   motionCallback, set_seq_blend_motion, set_seq_mob, set_seq_save_point, yi_reset_all.
 * Globals: sa_event_motion_ctrl_wk, dk_vsync_func_frame_time.
 * Connections: the event player and YS objects.
 * Struct layouts: src/anon/unit_00232f08_structs.hpp.
 */
// Linked unit 0x00232f08-0x002335e8 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../sasa/event.hpp"
#include "../tozawa/menu_sound.hpp"
#include "./unit_00232f08_structs.hpp"
#include "../yasui/libys/obj_obj.h"

// 00232f08 (was src/anon/match_00232f08_mam.cpp)
namespace n00232f08 {
struct W1573_Q {
    u8 d[16];
    W1573_Q& operator=(const W1573_Q& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct W1573_P12 { u8 pad[20]; void* arc; };
struct W1573_E {
    s32 id;
    s32 pad4;
    u8* obj;
    W1573_P12* p12;
    f32 timer;
    s32 pad20;
    s16 a;
    s16 b;
    s32 pad28;
    W1573_Q vec;
    u8 flag;
    u8 pad49[15];
};
extern W1573_E* sa_event_motion_ctrl_wk asm("sa_event_motion_ctrl_wk");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
void YS__OBJ__is_valid(u8*) asm("YS__OBJ__is_valid");
W1573_Q* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
void motion_start(void*, void*, f32, f32) asm("_ZN2YS6MOTION5startEPNS_6BINARCEff");
s32 obj_is_attach(u8*) asm("_ZN2YS3OBJ9is_attachEv");
void obj_set_pos(u8*, W1573_Q*) asm("_ZN2YS3OBJ7set_posERKN2kn7FVectorE");
// Controls an object's motion during an event (cutscene): starts its motion and moves it
// along an arc or to a position over a timer.
/*TARGET 00232f08*/
void sa__EVENT__motion_ctrl(void) asm("sa__EVENT__motion_ctrl");
void sa__EVENT__motion_ctrl(void)
{
    s32 i;

    if (sa_event_motion_ctrl_wk == 0) return;

    for (i = 0; i < 64; i++) {
        W1573_E* e = &sa_event_motion_ctrl_wk[i];
        if (e->id == -1) continue;
        if (e->obj == 0) continue;
        if (e->b != -1) {
            if (e->flag == 1) {
                YS__OBJ__is_valid(e->obj);
                e->vec = *YS__OBJ__get_pos(e->obj);
                e->flag = 0;
            }
            f32 b2 = (f32)e->b + (f32)e->b;
            f32 a2 = (f32)e->a + (f32)e->a;
            if (b2 < e->timer) {
                f32 t = (f32)(s32)e->timer;
                t = t - b2;
                if (t < 2.0f) t = 2.0f;
                t = t + a2;
                YS__OBJ__is_valid(e->obj);
                motion_start(e->obj + 320, e->p12->arc, 0.0f, t);
                if (obj_is_attach(e->obj) == 0) obj_set_pos(e->obj, &e->vec);
                e->timer = t;
            }
        }
        e->timer = e->timer + dk_vsync_func_frame_time;
    }
}
}  // namespace n00232f08

// .rodata 0x37136c-0x371388: strings read by 0x2330c8 as extern D_.
extern const u32 R_0037136c[1] asm("D_0037136c") __attribute__((aligned(4))) = { 0x0 };
extern const u32 R_00371370[2] asm("str_anm_dir") __attribute__((aligned(4))) = { 0x2f6d6e61, 0x0 };
extern const u32 R_00371378[2] asm("D_00371378") __attribute__((aligned(4))) = { 0x2f, 0x0 };
extern const u32 R_00371380[2] asm("str_anb_ext") __attribute__((aligned(4))) = { 0x626e612e, 0x0 };

// 002330b0 (was src/anon/tiny.cpp)
namespace n002330b0 {
void read_wk_loaded_cb(void*) asm("_Z17read_wk_loaded_cbPv");
/*TARGET 002330b0*/
void sa__EVENT__motionCallback(BD_VALUE* bd) asm("_Z25sa__EVENT__motionCallbackP8BD_VALUE");
void sa__EVENT__motionCallback(BD_VALUE* bd) { read_wk_loaded_cb(bd); }
}  // namespace n002330b0

// 002330c8 (was src/anon/batch_w86.cpp)
namespace n002330c8 {
extern char sa_event_motion_file_name[] asm("sa_event_motion_file_name");
extern char str_anm_dir[] asm("str_anm_dir");
extern char D_00371378[] asm("D_00371378");
extern char str_anb_ext[] asm("str_anb_ext");
char* strcat(char*, const char*) asm("strcat");
void strlen(char*) asm("strlen");
/*TARGET 002330c8*/
// strlen
char* sa__EVENT__getMotionFileName(const char* path, const char* name) asm("sa__EVENT__getMotionFileName");
// strlen
char* sa__EVENT__getMotionFileName(const char* path, const char* name)
{
    char buf[48];
    sa_event_motion_file_name[0] = 0;
    strcat(sa_event_motion_file_name, str_anm_dir);
    s32 i = 0;
    const char* p;
    char* q;
    char c;
    do {
        p = path + i;
        q = buf + i;
        c = *p;
        i++;
        *q = c;
    } while (c != '/');
    *q = 0;
    strcat(sa_event_motion_file_name, buf + 4);
    strcat(sa_event_motion_file_name, D_00371378);
    strcat(sa_event_motion_file_name, name);
    strcat(sa_event_motion_file_name, p);
    strcat(sa_event_motion_file_name, str_anb_ext);
    strlen(sa_event_motion_file_name);  // strlen
    strlen(buf);  // strlen
    return sa_event_motion_file_name;
}
}  // namespace n002330c8

// 002331a0 (was src/anon/batch_w8010.cpp)
namespace n002331a0 {
// ---- 002331a0
struct Wk { s32 a; s32 b; u8 c; u8 pad[3]; s32 d; s32 e; s32 f; u8 pad2[8]; char n1[16]; char n2[16]; };
Wk* sa__EVENT__get_free_read_wk() asm("sa__EVENT__get_free_read_wk");
char* sa__EVENT__getSkeltonName(s32) asm("sa__EVENT__getSkeltonName");
char* strcpy(char*, const char*) asm("strcpy");
char* sa__EVENT__getMotionFileName(char*, char*) asm("sa__EVENT__getMotionFileName");
s32 readBuffAlloc_w8010(char*, Wk*, s32) asm("_ZN2sa5EVENT13readBuffAllocEPcPNS_7READ_WKENS_11EVENT_ALLOC10ALLOC_TYPEE");
void sa__EVENT__motionCallback() asm("sa__EVENT__motionCallback");
void YS__FILE__ReadBarBack(char*, s32, void (*)(), Wk*) asm("YS__FILE__ReadBarBack");
// Event motion load: takes a free read slot, stores the motion name and skeleton,
// allocates a buffer and starts loading the motion file in the background.
/*TARGET 002331a0*/
void sa__EVENT__motion_read_set(char* name, s32 type, s32 id, s32 d, s32 flag) asm("sa__EVENT__motion_read_set");
void sa__EVENT__motion_read_set(char* name, s32 type, s32 id, s32 d, s32 flag) {
    Wk* w = sa__EVENT__get_free_read_wk();
    w->d = d;
    w->a = w->b = 1;
    w->c = flag != 0;
    w->e = id;
    char* s = sa__EVENT__getSkeltonName(id);
    char* dst = w->n1;
    strcpy(dst, s);
    strcpy(w->n2, name);
    s = sa__EVENT__getSkeltonName(id);
    char* p = sa__EVENT__getMotionFileName(name, s);
    s32 r = readBuffAlloc_w8010(p, w, type);
    w->f = r;
    YS__FILE__ReadBarBack(p, r, sa__EVENT__motionCallback, w);
}
}  // namespace n002331a0

// 00233280 (was src/sasa/event.cpp)
namespace sa { // method 00233280
// Event: sets the actor flags on an object so the cutscene controls it.
/*TARGET 00233280*/
void EVENT::setActorParam(YS::OBJ* obj) {
    YsObj* o = (YsObj*)this;  // the flags written are YS::OBJ fields of this
    u32 flags108 = o->flags_108;
    u32 flags768 = o->flags_768;
    flags108 |= 0x40000003u;
    flags768 |= 0x6010u;
    o->flags_108 = flags108;
    o->flags_768 = flags768;
    (void)obj;
}
}  // sa

// 002332a8 (was src/anon/batch_wcx2.cpp)
namespace n002332a8 {
struct Vec4 { f32 x, y, z, w; } __attribute__((aligned(16)));
// 0x001b4dd0: definition moved into src/anon/unit_001b2780.cpp

struct Ev18 { u32 res; u8 pad[4]; u8* obj; };
struct Sn18 { u8 pad[4]; u16 id; u8 pad2[2]; u16 sy; u8 pad3[4]; s16 kind; s16 sx; u8 arg[2]; };
s32 sa__EVENT__checkStart(u16) asm("sa__EVENT__checkStart");
Ev18* func_00227d10(s16) asm("func_00227d10");
u8* YS__OBJENTRY__Appear(u32, Vec4*, f32) asm("YS__OBJENTRY__Appear");
void YS__OBJ__is_valid(u8*) asm("YS__OBJ__is_valid");
// list_contains_ptr
void func_00233280(u8*) asm("func_00233280");
u32 event_motion_wk_get_free(void) asm("event_motion_wk_get_free");
u32 event_motion_wk_find(s16) asm("event_motion_wk_find");
u32 sa__EVENT__getSkeltonName(u32) asm("sa__EVENT__getSkeltonName");
u8* sa__EVENT__get_read_wk_by_name_sub(u32, s32, u8*) asm("sa__EVENT__get_read_wk_by_name_sub");
u8* func_00102c18(s32, s32, void (*)()) asm("func_00102c18");
void event_free_read_wk_task() asm("event_free_read_wk_task");
void sa__EVENT__setDeleteMarkTask() asm("sa__EVENT__setDeleteMarkTask");
void func_0017f430(u8*, u32, f32, f32) asm("func_0017f430");
void event_motion_wk_setup(u32, Sn18*, Ev18*, u8*) asm("event_motion_wk_setup");
// Event script command: plays a blended motion sequence on an event actor. Spawns the
// actor if needed, loads its skeleton motion, schedules the cleanup tasks, applies the
// motion with the scale and sets up the motion work.
/*TARGET 002332a8*/
void sa__EVENT__set_seq_blend_motion(Sn18* p) asm("sa__EVENT__set_seq_blend_motion");
void sa__EVENT__set_seq_blend_motion(Sn18* p)
{
    if (sa__EVENT__checkStart(p->id)) return;
    Ev18* e = func_00227d10(p->kind);
    u32 h;
    if (!e->obj) {
        Vec4 v;
        asm volatile("sqc2 $vf0, 0(%0)" : : "r"(&v) : "memory");
        e->obj = YS__OBJENTRY__Appear(e->res | 0x40000000, &v, 3.1415925f);
        YS__OBJ__is_valid(e->obj);  // list_contains_ptr
        func_00233280(e->obj);
        h = event_motion_wk_get_free();
    } else {
        h = event_motion_wk_find(p->kind);
    }
    u8* s = sa__EVENT__get_read_wk_by_name_sub(sa__EVENT__getSkeltonName(e->res), 1, p->arg);
    *(s32*)&((TASK*)func_00102c18(1, 0xa7ee, event_free_read_wk_task))->arg_f = p->kind;
    if (!((EvReadWk*)s)->field_8) *(u8**)&((TASK*)func_00102c18(1, 0xa7f3, sa__EVENT__setDeleteMarkTask))->arg_f = s;
    u8* o = e->obj;
    YS__OBJ__is_valid(o);  // list_contains_ptr
    func_0017f430(o + 320, ((EvReadWk*)s)->binarc, (f32)p->sx * 2.0f, (f32)p->sy * 2.0f);
    event_motion_wk_setup(h, p, e, s);
}
}  // namespace n002332a8

// 00233410 (was src/anon/batch_w51.cpp)
namespace n00233410 {
void YS__OBJ__is_valid(u32) asm("YS__OBJ__is_valid");
u32 sa__EVENT__checkStart(u16) asm("sa__EVENT__checkStart");
u32* func_00227d10(s16) asm("func_00227d10");
u32 YS__OBJENTRY__Appear(u32, void*, f32) asm("YS__OBJENTRY__Appear");
void func_00233280(u32) asm("func_00233280");
typedef unsigned int u128 __attribute__((mode(TI)));
// Cutscene command: spawns the save point object for a sequence if it is not already
// there.
/*TARGET 00233410*/
void sa__EVENT__set_seq_save_point(u8* p) asm("sa__EVENT__set_seq_save_point");
void sa__EVENT__set_seq_save_point(u8* p) {
    if (sa__EVENT__checkStart(((EvCmdH*)p)->start)) return;
    u32* e = func_00227d10(((EvCmdH*)p)->field_6);
    if (e[2]) return;
    u128 v;
    asm volatile("sqc2 $vf0, 0(%0)" : : "r"(&v) : "memory");
    e[2] = YS__OBJENTRY__Appear(e[0] | 0x40000000, &v, 3.1415925f);
    YS__OBJ__is_valid(e[2]);  // list_contains_ptr
    func_00233280(e[2]);
}
}  // namespace n00233410

// 00233490 (was src/anon/batch_w88.cpp)
namespace n00233490 {
// 16-byte aligned vector / matrix used with VU0 macro code.
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
s32 sa__EVENT__checkStart(u16) asm("sa__EVENT__checkStart");
u8* func_00227d10(s16) asm("func_00227d10");
f32 func_00227c78(u8*) asm("func_00227c78");
u32 func_00227ca8(u8*) asm("func_00227ca8");
u32 YS__OBJENTRY__Appear(u32, V4*, f32) asm("YS__OBJENTRY__Appear");
// 0x001cf9e0: definition moved into src/anon/unit_001cf0b0.cpp

typedef void (*VF233490)(u8*, V4*, u32);
// Event command: makes a mob object appear at the given position (unless started already
// or present), then sets its direction and rotation through its vtable.
/*TARGET 00233490*/
void sa__EVENT__set_seq_mob(u8* p) asm("sa__EVENT__set_seq_mob");
void sa__EVENT__set_seq_mob(u8* p) {
    if (sa__EVENT__checkStart(((EvCmdH*)p)->start)) return;
    EvObjEnt* o = (EvObjEnt*)(func_00227d10(((EvCmdH*)p)->field_6));
    if (o->obj) return;
    V4 a, b;
    a.x = func_00227c78(p + 8);
    a.y = func_00227c78(p + 12);
    a.z = func_00227c78(p + 16);
    o->obj = (u8*)YS__OBJENTRY__Appear(o->res | 0x40000000, &a, func_00227c78(p + 36) * 0.017453292f);
    b.x = func_00227c78(p + 24);
    b.y = func_00227c78(p + 28);
    b.z = func_00227c78(p + 32);
    u32 r = func_00227ca8(p + 20);
    u8* q = o->obj;
    ((VF233490*)((EvVObj*)q)->vtbl)[22](q, &b, r);
}
}  // namespace n00233490

// 00233580 (was src/anon/tiny_auto80_fptr0.cpp)
namespace n00233580 {
u32 memcard_system_init() asm("_Z19memcard_system_initv");
u32 yi_image_upload_headers_init() asm("_Z28yi_image_upload_headers_initv");
u32 YI__IMAGE_FREEZE__Reset() asm("_Z23YI__IMAGE_FREEZE__Resetv");
u32 YI__IMAGE_CACHE__Reset() asm("_Z22YI__IMAGE_CACHE__Resetv");
u32 yi_sprite_reset() asm("_Z15yi_sprite_resetv");
u32 sprite_gs_reg_packets_init() asm("_Z26sprite_gs_reg_packets_initv");
u32 YI__LAYOUT__Reset() asm("_Z17YI__LAYOUT__Resetv");
u32 YI__VIBRATION__Reset() asm("_Z20YI__VIBRATION__Resetv");
/*TARGET 00233580*/
// 0x001e2bc8: definition moved into src/anon/unit_001e0cb8.cpp

u32 yi_reset_all(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z12yi_reset_alljjjj");
// 0x001e2bc8: definition moved into src/anon/unit_001e0cb8.cpp

u32 yi_reset_all(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call0_00233c98)() = memcard_system_init;
    r2 = fp_call0_00233c98();
    u32 (*fp_call0_00236200)() = yi_image_upload_headers_init;
    r2 = fp_call0_00236200();
    u32 (*fp_call0_00236a50)() = YI__IMAGE_FREEZE__Reset;
    r2 = fp_call0_00236a50();
    u32 (*fp_call0_00236d10)() = YI__IMAGE_CACHE__Reset;
    r2 = fp_call0_00236d10();
    u32 (*fp_call0_00237278)() = yi_sprite_reset;
    r2 = fp_call0_00237278();
    u32 (*fp_call0_002398d0)() = sprite_gs_reg_packets_init;
    r2 = fp_call0_002398d0();
    u32 (*fp_call0_0023c0f8)() = YI__LAYOUT__Reset;
    r2 = fp_call0_0023c0f8();
    return YI__VIBRATION__Reset();
}
}  // namespace n00233580

// 002335d0 (was gap)
namespace n002335d0 {
u32 func_00233580_w(void) asm("_Z12yi_reset_alljjjj");
u32 func_002335d0(void) asm("func_002335d0");
u32 func_002335d0(void) { return func_00233580_w(); }
}  // namespace n002335d0

