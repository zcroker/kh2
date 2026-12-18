/*
 * System overview: event (cutscene and script) commands for screen effects.
 * What it does in the game: commands that cutscenes and scripted scenes run: show a 2D layout,
 * light changes, fog and black fog, screen shake, pad vibration, blur, glow, focus, fades,
 * hiding field objects, turning the sky off, pausing objects and mission effects; also the
 * treasure sequence command.
 * Main class: sa::EVENT (the event command set; set_bin_* reads one command record).
 * Key functions: layout_read_set/getLayoutFileName, callTag/set_bin_tag, set_bin_light/light_ctrl,
 * set_bin_fog/set_bin_black_fog/blackFogTask, set_bin_shake/shakeTask, set_bin_vib_data/vibTask,
 * set_bin_seq_blur/glow/focus/fade, set_bin_hide_fobj, set_bin_sky_off, set_bin_seq_obj_pause,
 * set_bin_seq_treasure, set_bin_seq_mission_effect.
 * Connections: dk::Fade, dk::Blur, dk::Glow, dk::Shake, dk::MapColor and dk::Map (harata) do
 * the work; YI::VIBRATION for the pad; YS::TREASURE, YS::STATUS and YS::OBJ for game state.
 */
// sa::EVENT layout, tag, treasure, light and screen commands. Linked unit 0x22c4b8-0x22cf18.
#include "../common/types.h"
#include "event_layout.hpp"

struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct Seg { V4 a, b; };

struct W291S22 { u8 pad[4]; s16 a; s16 b; s16 c; };
struct W291W22 { s32 x; };

struct Ent { s16 id; s16 start; s16 end; s16 f6; u8 data[84]; };
struct Tbl { u32 f0; s16 n; s16 f6; Ent e[1]; };
struct Act { u8 p0[1704]; s32 f1704; u8 p1708[196]; void* f1904; };
union AP { Act* p; s32 i; };
struct Obj { u8 p0[8]; AP act; };

struct C22cc38 { u8 pad[4]; s16 id; s16 v; u16 type; };

struct S4 {
    s32 a;
    s16 h;
    u8 b6;
    u8 b7;
    u8 p8[4];
};

namespace dk { struct TREASURE_INFO { static void openEventInfo(int); }; }

extern "C" {
void sprintf(char*, const char*, ...);  // sprintf
void func_002ff3fc(char*);
void func_00170518(char*, s32, s32);
s32 sa__EVENT__checkStart(s32);
s32 sa__EVENT__isJumpMode(s32);
void func_00153f08(char*, u16);
s32 ryj__PAX__start(W291W22*, s32, s32, s32, s32, s32);
s32 func_001dc9d0(s32);
s32 func_001dc9e0(s32);
s32 func_001dc7e8(s32);
void func_001dc840(s32);
void func_001dc920(s32);
void func_001dc978(s32, f32);
s32 ryj__PAX__each_group(W291W22*, s32, s32);
s32 func_00227ca8(void*);
void func_00144490(Seg*, f32, f32, f32, f32, f32, f32);
void YS__CROWD_N_MU060__MakeBow(Seg*);
void TASK__kill(void*);
void YS__SIGNAL__Call(s32, s32);
void sa__MUSICAL__result(s32);
u32 sa__EVENT__getEventPriority(void);
u8* func_00102c18(s32, u32, void*);
void YS__TREASURE__IsInfoEmpty(void);
Obj* func_00227d10(s32);
s32 YS__OBJ__is_valid(Act*);
s32 event_idx_find_data(s32);
u32 func_001050c8(void);
u8* func_001063c0(s32, u32);
void func_0023cd68(u8*);
void YI__VIBRATION__Create(u8*);
s32 YI__VIBRATION__IsBusy(u8*);
s32 func_0014ac08(void);
s32 func_0014abd8(void);
s32 func_0014aba8(void);
void func_0014aa58(s32, s32, s32);
void dk__Fade__fadeIn(s32, s32, s32);
void func_0014a768(u8);
void func_0014a788(u16, u16);
f32 func_00227c78(u8*);
void dk__Blur__setBlurRot(s16, f32);
void dk__Blur__setBlurType(s32);
void dk__Blur__setEnable(s32);
void YS__STATUS__StopStart(void);
void YS__STATUS__StopEnd(void);
void dk__Glow__on(void);
void dk__Glow__off(void);
void screen_effect_start(s32, s32);
void screen_effect_stop(void);
}

extern u32 region_data_language;
extern W291W22* sa_event_mission_effect_pax;
extern s32 sa_event_mission_effect;
extern u32 D_0035de8c;
extern Tbl* sa_event_light_table;
extern s32 sa_event_frame;
extern f32 dk_vsync_func_frame_time;

static char sa_event_layout_file_name[48] asm("sa_event_layout_file_name");

// Builds the path of an event layout file (.2ld) for the game's language.
char* sa__EVENT__getLayoutFileName(char* name) {
    sprintf(sa_event_layout_file_name, "event/layout/%s/%s.2ld", region_data_language, name);
    func_002ff3fc(sa_event_layout_file_name);
    return sa_event_layout_file_name;
}

void sa__EVENT__layout_read_set(char* name) {
    func_00170518(sa__EVENT__getLayoutFileName(name), -200, 0);
}

// Cutscene command: shows a 2D layout file by name, unless skipping.
void sa__EVENT__set_bin_seq_layout_noname(u8* a0) {
    EvCmdUH* c = (EvCmdUH*)a0;
    if (sa__EVENT__checkStart(c->start) != 0) {
        return;
    }
    if (sa__EVENT__isJumpMode(c->start) != 0) {
        return;
    }
    func_00153f08(sa__EVENT__getLayoutFileName(c->name), c->field_6);
}

s32 event_mission_effect_is_alive(void);

// Event command that starts a mission effect (PAX) at a set position/rotation,
// unless one is already running.
void sa__EVENT__set_bin_seq_mission_effect(W291S22* s) {
    if (sa__EVENT__checkStart(s->a)) return;
    if (sa__EVENT__isJumpMode(s->a)) return;
    W291W22* w = sa_event_mission_effect_pax;
    if (!w) return;
    if (!w->x) return;
    switch (s->c) {
    case 0:
        sa_event_mission_effect = ryj__PAX__start(w, s->b, 1, 3, 0x9c41, 0);
        break;
    case 1:
        if (sa_event_mission_effect && event_mission_effect_is_alive() && func_001dc9d0(sa_event_mission_effect) && func_001dc9e0(sa_event_mission_effect) && func_001dc7e8(sa_event_mission_effect))
            func_001dc840(sa_event_mission_effect);
        break;
    case 2:
        if (sa_event_mission_effect && event_mission_effect_is_alive() && func_001dc9d0(sa_event_mission_effect) && func_001dc9e0(sa_event_mission_effect))
            func_001dc978(sa_event_mission_effect, 8.0f);
        break;
    case 3:
        if (sa_event_mission_effect && event_mission_effect_is_alive() && func_001dc9d0(sa_event_mission_effect) && func_001dc9e0(sa_event_mission_effect))
            func_001dc920(sa_event_mission_effect);
        break;
    }
}

// Returns whether the event mission effect still exists.
s32 event_mission_effect_is_alive(void) {
    s32 group = 0;
    while ((group = ryj__PAX__each_group(sa_event_mission_effect_pax, 0, group)) != 0) {
        if (sa_event_mission_effect == group) return 1;
    }
    return 0;
}

void sa__EVENT__callTag(s32 a);

// Event command that calls an event tag when its start time is reached
// (skipped in jump mode).
void func_0022c7c0(u8* cmd) {
    EvCmdH* c = (EvCmdH*)cmd;
    if (sa__EVENT__checkStart(c->start) != 0) {
        return;
    }
    if (sa__EVENT__isJumpMode(c->start) != 0) {
        return;
    }
    s32 tag = func_00227ca8(c->data_8);
    if (tag >= 100) {
        sa__EVENT__callTag(tag);
        return;
    }
    u32 fp = D_0035de8c;
    if (fp == 0) {
        return;
    }
    ((void (*)(s32))fp)(tag);
}

// The casts through f32* keep the original load/store order (plain field access reschedules).
void sa__mu060Task(u8* p) {
    Seg s;
    f32 z = 0.0f;
    f32 y = *(f32*)&((TASK*)p)->work;
    func_00144490(&s, -18000.0f, z, y - 187.5f, 18000.0f, z, y + 187.5f);
    YS__CROWD_N_MU060__MakeBow(&s);
    *(f32*)&((TASK*)p)->work -= 375.0f;
    *(f32*)&((TASK*)p)->arg_f -= dk_vsync_func_frame_time;
    if (*(f32*)&((TASK*)p)->arg_f < z) TASK__kill(p);
}

// Runs a tagged event action: signals, the musical result, or starts the musical tasks
// used by the Atlantica scenes.
void sa__EVENT__callTag(s32 a) {
    switch (a) {
    case 101: YS__SIGNAL__Call(135, 0); break;
    case 100: sa__MUSICAL__result(135); break;
    case 200: {
        TASK* o = (TASK*)func_00102c18(1, sa__EVENT__getEventPriority(), (void*)sa__mu060Task);
        o->arg_f = 64.0f;
        o->work_f = -6850.0f;
        break;
    }
    }
}

// Event command: opens the treasure info window for an event (skipped in jump mode).
void func_0022c998(u8* cmd) {
    EvCmdUH* c = (EvCmdUH*)cmd;
    if (sa__EVENT__checkStart(c->start) != 0) {
        return;
    }
    if (sa__EVENT__isJumpMode(c->start) != 0) {
        return;
    }
    YS__TREASURE__IsInfoEmpty();
    dk::TREASURE_INFO::openEventInfo(c->field_6);
}

void sa__EVENT__set_bin_light(u32 light_table) { sa_event_light_table = (Tbl*)light_table; }

// Per-frame event light control: for each light entry whose time window is
// active, applies its settings to the target object.
void sa__EVENT__light_ctrl(void) {
    Tbl* t = sa_event_light_table;
    if (!t) return;
    s32 cur = sa_event_frame;
    Ent* e = t->e;
    s32 n = t->n;
    for (s32 i = 0; i < n; i++, e++) {
        s32 a = e->start;
        void* d = e->data;
        s32 b = e->end;
        if (sa__EVENT__isJumpMode(a)) continue;
        if (cur < a) continue;
        if (!(cur < b)) continue;
        Obj* o = func_00227d10(e->id);
        if (!o || !o->act.p) continue;
        if (!YS__OBJ__is_valid(o->act.p)) continue;
        s32 data_idx = event_idx_find_data(e->id);
        o->act.p->f1704 = data_idx;
        o->act.p->f1904 = d;
    }
}

void sa__EVENT__vibTask(u8* a0);
void sa__EVENT__vibTaskFinalizer(u8* a0);

// Event command: starts a controller vibration task with the command's data (skipped in
// jump mode).
void sa__EVENT__set_bin_vib_data(u8* p) {
    EvCmdH* c = (EvCmdH*)p;
    if (sa__EVENT__checkStart(c->start)) return;
    if (sa__EVENT__isJumpMode(c->start)) return;
    TASK* o = (TASK*)func_00102c18(1, sa__EVENT__getEventPriority(), (void*)sa__EVENT__vibTask);
    o->finalizer_p = (void*)sa__EVENT__vibTaskFinalizer;
    u8* z = func_001063c0(4, func_001050c8());
    func_0023cd68(z);
    o->work_p = z;
    YI__VIBRATION__Create(c->data_8);
}

// Event vibration task: waits until the controller vibration ends, then releases its
// object and kills itself.
void sa__EVENT__vibTask(u8* task) {
    TASK* t = (TASK*)task;
    EvVObj* p = t->work_obj;
    if (YI__VIBRATION__IsBusy(task) != 0) {
        return;
    }
    if (p != 0) {
        p->vtbl[1](p);
    }
    t->work_p = 0;
    TASK__kill(task);
}

// Event vibration task cleanup: deletes its object if set.
void sa__EVENT__vibTaskFinalizer(u8* task) {
    EvVObj* p = ((TASK*)task)->work_obj;
    if (p != 0) {
        p->vtbl[1](p);
    }
}

// Event command that starts a fade in or fade out (black or white, on one of the fade
// layers).
void sa__EVENT__set_bin_seq_fade(C22cc38* c) {
    if (sa__EVENT__checkStart(c->id)) return;
    switch (c->type) {
    case 0: dk__Fade__fadeIn(func_0014ac08(), c->v, 0); break;
    case 1: func_0014aa58(func_0014ac08(), c->v, 0); break;
    case 2: func_0014aa58(func_0014ac08(), c->v, 1); break;
    case 3: dk__Fade__fadeIn(func_0014abd8(), c->v, 0); break;
    case 4: func_0014aa58(func_0014abd8(), c->v, 0); break;
    case 5: dk__Fade__fadeIn(func_0014ac08(), c->v, 1); break;
    case 6: func_0014aa58(func_0014aba8(), c->v, 1); break;
    case 7: dk__Fade__fadeIn(func_0014aba8(), c->v, 1); break;
    }
}

// Event command that turns screen blur on (with its type, center and rotation) or off.
void sa__EVENT__set_bin_seq_blur(u8* o) {
    EvCmdB* c = (EvCmdB*)o;
    if (sa__EVENT__checkStart(c->start)) return;
    s32 a;
    if (!c->field_6) {
        func_0014a768(c->field_7);
        func_0014a788(c->u.h.field_c >> 1, c->u.h.field_e >> 1);
        if (func_00227c78(c->data_8) != 0.0f) dk__Blur__setBlurRot(c->u.h.field_10, func_00227c78(c->data_8));
        dk__Blur__setBlurType(1);
        a = 1;
    } else a = 0;
    dk__Blur__setEnable(a);
}

// Event command: pauses or resumes objects.
void sa__EVENT__set_bin_seq_obj_pause(u8* cmd) {
    EvCmdB* c = (EvCmdB*)cmd;
    if (sa__EVENT__checkStart(c->start) != 0) {
        return;
    }
    if (c->field_6 == 0) {
        YS__STATUS__StopStart();
    } else {
        YS__STATUS__StopEnd();
    }
}

// Event command: turns the glow effect on or off.
void sa__EVENT__set_bin_seq_glow(u8* cmd) {
    EvCmdB* c = (EvCmdB*)cmd;
    if (sa__EVENT__checkStart(c->start) != 0) {
        return;
    }
    if (c->field_6 == 0) {
        dk__Glow__on();
    } else {
        dk__Glow__off();
    }
}

// Event command: unless the start check blocks it, starts the screen effect from the data at p8
// (byte 6 zero) or stops it.
void sa__EVENT__set_bin_seq_focus(S4* p) {
    int new_var;
    if (sa__EVENT__checkStart(p->h) == 0) {
        if (p->b6 == 0) {
            u8 b = p->b7;
            new_var = b == 0;
            screen_effect_start(func_00227ca8(&p->p8), new_var);
        } else {
            screen_effect_stop();
        }
    }
}

// ---- effect (pax) commands
struct EFFECT {
    s32 a, b, c, d, e, f;
    EFFECT() { a = 0; b = 0; c = 0; d = 0; e = 0; f = 0; }
    ~EFFECT() {}
};
static EFFECT sa_event_shake asm("sa_event_shake");

union UUd098 { f32* p; s16 h; u32 u; u8 c; };
struct P22d098 { u8 pad[4]; s16 h4; s16 h6; u8 x8[4]; u8 x12[4]; };

extern "C" {
s32 dk__Shake__exec(void*);
void func_002f1460(void*, s32, f32, f32, f32, f32);
s32 value_approach_step_frame(void*);
void dk__MapColor__setFogFar(f32);
void func_00106420(void*);
void obj_set_lerp_params(f32*, f32, f32, f32);
void dk__MapColor__setFog(u32, u8, u8, u8, u8, u8);
void dk__Map__hideSky(void);
void dk__Map__showSky(void);
void YS__OBJ__Hide(s32);
void YS__OBJ__Show(s32);
}

void sa__shakeTask(u8* a) {
    if (!dk__Shake__exec(&sa_event_shake)) TASK__kill(a);
}

// Event command: shakes the camera from data.
void sa__EVENT__set_bin_shake(s16* p) {
    EvCmdShake* c = (EvCmdShake*)p;
    if (sa__EVENT__checkStart(c->start)) return;
    if (sa__EVENT__isJumpMode(c->start)) return;
    f32 h = (f32)c->field_c;
    func_002f1460(&sa_event_shake, c->field_e, (f32)c->field_6, (f32)c->field_8, (f32)c->field_a, h + h);
    func_00102c18(1, 29999, (void*)sa__shakeTask);
}

// Event task that moves the fog far distance over time; ends and frees its work data
// when done.
void sa__EVENT__blackFogTask(u8* task) {
    TASK* t = (TASK*)task;
    f32* s = t->work_fp;
    if (value_approach_step_frame(s) != 0) {
        goto done;
    }
    dk__MapColor__setFogFar(*s);
    func_00106420(s);
    t->work_p = 0;
    TASK__kill(task);
    return;
done:
    dk__MapColor__setFogFar(*s);
}

// Event black fog task cleanup: frees its work memory if set.
void sa__EVENT__blackFogTaskFinalizer(u8* task) {
    void* p = ((TASK*)task)->work_p;
    if (p == 0) {
        return;
    }
    func_00106420(p);
}

// Event command: black fog. In jump mode sets the fog far distance at once, otherwise
// starts a task that blends the fog from the start to the end distance over the given
// time.
void sa__EVENT__set_bin_black_fog(P22d098* p) {
    if (sa__EVENT__checkStart(p->h4)) return;
    s32 id = sa__EVENT__getEventPriority();
    if (!sa__EVENT__isJumpMode(p->h4)) {
        TASK* task = (TASK*)func_00102c18(1, id, (void*)sa__EVENT__blackFogTask);
        task->finalizer_p = (void*)sa__EVENT__blackFogTaskFinalizer;
        f32* o = (f32*)func_001063c0(12, func_001050c8());
        ((UUd098*)o)[0].u = 0; ((UUd098*)o)[1].u = 0; o[2] = 1.0f;
        ((UUd098*)&task->work)->p = o;
        f32 a = ((UUd098*)&p->h6)->h;
        f32 x = func_00227c78(p->x8);
        a = a + a;
        obj_set_lerp_params(o, x, func_00227c78(p->x12), a);
    } else {
        dk__MapColor__setFogFar(func_00227c78(p->x12));
    }
}

// Event command: sets the map fog color and range at the command's start time.
void sa__EVENT__set_bin_fog(u8* p) {
    EvCmdB* c = (EvCmdB*)p;
    if (sa__EVENT__checkStart(c->start)) return;
    u32 fog_color = func_00227ca8(c->data_8);
    dk__MapColor__setFog(fog_color, c->u.b[0], c->u.b[1], c->u.b[2], c->field_6, c->field_7);
}

// Event command: hides or shows the map sky.
void sa__EVENT__set_bin_sky_off(u8* cmd) {
    EvCmdH* c = (EvCmdH*)cmd;
    if (sa__EVENT__checkStart(c->start) != 0) {
        return;
    }
    if (c->field_6 == 0) {
        dk__Map__hideSky();
    } else {
        dk__Map__showSky();
    }
}

// Event command: hides or shows the field objects of group 2000.
void sa__EVENT__set_bin_hide_fobj(u8* cmd) {
    EvCmdH* c = (EvCmdH*)cmd;
    if (sa__EVENT__checkStart(c->start) != 0) {
        return;
    }
    if (c->field_6 == 0) {
        YS__OBJ__Hide(2000);
        return;
    }
    YS__OBJ__Show(2000);
}
