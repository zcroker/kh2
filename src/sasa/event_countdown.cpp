/*
 * System overview: event countdown and round number displays.
 * What it does in the game: shows the countdown that event scripts can start (a timer on screen,
 * probably for timed events and minigames) and the round number display, and ends the event
 * task when the countdown is over.
 * Main classes: sa::COUNTDOWN (end_event_task), sa::ROUND_NUMBER (create, update, destroy).
 * Key functions: sa__EVENT__set_bin_countdown, sa__EVENT__last_countdown, sa__EVENT__request_end,
 * sa__EVENT__checkStart, sa__EVENT__isJumpMode.
 * Globals: sa_countdown_vtable, sa_event_countdown_pending.
 * Connections: sa::EVENT (event scripts, event_layout.cpp), dk::Sprite, dk::SpriteImage,
 * dk::Obj2D, the task manager.
 */
// sa::COUNTDOWN: the countdown display of event scripts. Linked unit 0x22bda0-0x22c4b8.
#include "../common/types.h"

struct Sub {
    u8 pad0[0x18];
    u8 obj[0x16c];
    s32 state; /* 0x184 */
    s32 pad188;
    s32 f18c;
    s32 f190;
    u8 pad194[4];
};
struct Obj {
    u8 pad0[0x18];
    s32 f18;
    Sub sub[3];
};
struct Inp { u8 pad[0x18]; u8 cur[0x1a8]; u8 tail[1]; };
struct Th { u8 pad[4]; s32 f4; };
typedef struct Alloc8 { struct AllocVt8* vt; } Alloc8;
typedef struct AllocVt8 { void* (*alloc)(Alloc8*, s32, s32); } AllocVt8;
typedef struct Mgr8 { u8 pad[20]; Alloc8* a; } Mgr8;
typedef struct Arg8 { u8 pad[4]; s16 id; } Arg8;
typedef struct Elem8 { void* vt; u8 pad[8]; u8 err[12]; u8 m[0x198 - 24]; } Elem8;
typedef struct Big8 { void* vt; u8 pad[8]; u8 err[16]; Elem8 e[3]; } Big8;
typedef struct Obj8 { void* vt; u8 pad[8]; s32 f0c; u8 pad2[8]; u8 m18[0x1a0 - 0x18]; void* vt2; u8 pad3[8]; u8 err[0x1c0 - 0x1ac]; u8 img[0x370 - 0x1c0]; } Obj8;
typedef u8* (*AllocFn)(u8*, u32, u32);

extern "C" {
Th* func_00197df8();
void func_00150260(void*, void*, s32, s32*);
void func_0023a9c0(void*, s32*, s32*);
s32 func_0023aa18(void*);
s32 func_0023aa38(void*);
void dk__Sprite__create(void*, s32, s32, void*, s32, s32);
void dk__Obj2D__DoubleSuicideOn(void*);
void dk_sprite_set_parent(void*, s32);
void func_00139660(void*);
void func_00139688(void*);
void func_00138c10(void*, s32);
void func_00139598(void*);
s32 func_0023aa98(void*);
void func_00138c68(void*, s32, s32);
void dk__SpriteImage__create(void*, s32, s32, s32);
s32 yi_sequence_is_empty(void*, s32);
void sa__EVENT__request_end(s32);
void TASK__kill(u32);
void func_00102c18(s32, s32, void*);
void dk__Sprite__update(void*);
s32 func_00139538(void*);
void func_00139510(void*);
s32 sa__EVENT__checkStart(s16);
s32 sa__EVENT__isJumpMode(s16);
void func_00239700(void*);
void func_0031a838(void*);  // ErrorRaise
void func_002361a0(void*);  // YI::IMAGE::IMAGE
s32 dk_obj2d_is_registered(void*);
}

extern Mgr8* dk_obj2d_heap;
extern u8 dk_sprite_vtable[];
extern u8 dk_sprite_image_vtable[];
extern u8 dk_obj2d_vtable[];
extern u8 sa_round_number_vtable[];
extern u8 sa_countdown_vtable[];
extern s32 sa_event_countdown_pending;
extern u32 sa_event_countdown_mode;
extern s32 sa_event_round_number;

s32 D_0035e2f0[10] = { 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 };

// Event countdown: creates the countdown sprite and image for the given mode.
void func_0022bda0(u8* self, s32 mode, u32 flag) {
    flag &= 0xff;
    self[864] = flag;
    Th* t = func_00197df8();
    dk__SpriteImage__create(self + 416, 26000, *(s32*)t, 16);
    dk__Sprite__create(self, 26000, t->f4, self + 448, mode, 16);
    if (yi_sequence_is_empty(self + 24, mode) != 0) {
        self[864] = 0;
    }
}

void sa__COUNTDOWN__end_event_task(u32 a) {
    sa__EVENT__request_end(0);
    TASK__kill(a);
}

// Countdown end: queues the end-event task if the countdown finished (byte 864 is 1), then deletes
// the countdown object through its vtable.
void func_0022be58(u8* self) {
    if (self[864] == 1) {
        func_00102c18(1, 24989, (void*)sa__COUNTDOWN__end_event_task);
    }
    if (self != 0) {
        (*(void (**)(u8*))(*(u8**)self + 16))(self);
    }
}

// Countdown sprite step: updates the sprite and the number sprite inside it when it is shown.
void func_0022beb0(u8* self) {
    dk__Sprite__update(self);
    if (func_00139538(self) != 0) {
        func_00139510(self + 416);
    }
}

void sa__ROUND_NUMBER__create(Obj* self, void* a1, u8* a2);

// Event command that sets up a countdown display: checks the event can start,
// allocates the countdown layout and creates the round number widget.
void sa__EVENT__set_bin_countdown(Arg8* arg) {
    s32 n;
    Obj8* p;
    if (sa__EVENT__checkStart(arg->id)) return;
    if (sa__EVENT__isJumpMode(arg->id)) return;
    n = 1;
    sa_event_countdown_pending = 1;
    switch (sa_event_countdown_mode) {
    case 0: break;
    case 1: n = 1; break;
    case 2: n = 2; sa_event_countdown_pending = 2; break;
    case 3: n = 3; break;
    case 4: n = 4; break;
    case 5: n = 5; break;
    }
    {
        Alloc8* a = dk_obj2d_heap->a;
        p = (Obj8*)a->vt->alloc(a, 0x370, 0);
    }
    p->f0c = 0;
    p->vt = dk_sprite_vtable;
    {
    void* vb = dk_obj2d_vtable;
    func_00239700(p->m18);
    p->vt2 = vb;
    }
    p->vt = sa_countdown_vtable;
    func_0031a838(p->err);
    p->vt2 = dk_sprite_image_vtable;
    func_002361a0(p->img);
    func_0022bda0((u8*)p, n, 1);
    if (sa_event_round_number != -1) {
        Alloc8* a = dk_obj2d_heap->a;
        Big8* q = (Big8*)a->vt->alloc(a, 0x4e4, 0);
        Elem8* e;
        s32 i;
        q->vt = dk_obj2d_vtable;
        e = q->e;
        func_0031a838(q->err);
        q->vt = sa_round_number_vtable;
        for (i = 2; i != -1; i--) {
            e->vt = dk_obj2d_vtable;
            func_0031a838(e->err);
            e->vt = dk_sprite_vtable;
            func_00239700(e->m);
            e++;
        }
        sa__ROUND_NUMBER__create((Obj*)q, (void*)sa_event_round_number, (u8*)p);
    }
}

static inline u8* alloc_obj(s32 size) {
    u8* a = *(u8**)((u8*)dk_obj2d_heap + 20);
    return (**(AllocFn**)a)(a, size, 0);
}

// Creates the final countdown display object for an event.
void sa__EVENT__last_countdown(void) {
    s32 m = sa_event_countdown_pending;
    s32 mode;
    u8* obj;
    if (m == 0) return;
    mode = 0;
    if (m != 1) mode = m == 2 ? 5 : 0;
    sa_event_countdown_pending = 0;
    obj = alloc_obj(880);
    *(u32*)obj = (u32)dk_obj2d_vtable;
    func_0031a838(obj + 12);
    *(u32*)obj = (u32)dk_sprite_vtable;
    func_00239700(obj + 24);
    ((Obj8*)obj)->vt2 = dk_obj2d_vtable;
    *(u32*)obj = (u32)sa_countdown_vtable;
    func_0031a838(obj + 428);
    ((Obj8*)obj)->vt2 = dk_sprite_image_vtable;
    func_002361a0(obj + 448);
    func_0022bda0(obj, mode, 0);
}

// Creates the "round N" number display for an event countdown: allocates the
// sprites, links them to `parent_obj` and sets up their animation state.
void sa__ROUND_NUMBER__create(Obj* self, void* a1, u8* parent_obj) {
    s32 buf[3];
    s32 x, y;
    s32 i;
    s32 sum;
    Th* t;
    u8* p = parent_obj + 0x1c0;
    self->f18 = (s32)parent_obj;
    sum = 0;
    t = func_00197df8();
    func_00150260(D_0035e2f0, a1, 3, buf);
    func_0023a9c0(parent_obj + 0x18, &x, &y);
    x += func_0023aa18(parent_obj + 0x18);
    y += func_0023aa38(parent_obj + 0x18);
    {
        // Counting down with explicit stepping pointers (an index loop gets an iteration-count
        // prediction that swaps two saved registers).
        Sub* s = self->sub;
        s32* bp = buf;
        for (i = 2; i >= 0; i--) {
        dk__Sprite__create(s, 26000, t->f4, p, *bp, 16);
        s->f18c = (s32)parent_obj;
        dk__Obj2D__DoubleSuicideOn(s);
        if (s->f18c != 0) {
            s->f190 = 0;
            dk__Obj2D__DoubleSuicideOn(s);
            if (s->f190 != 0) {
                dk_sprite_set_parent(s, 0);
            }
        }
        func_00139660(s);
        func_00139688(s);
        s++; bp++;
    }
    }
    for (i = 2; i > 0; i--) {
        if (buf[i] != 7) break;
        func_00138c10(&self->sub[i], 17);
        func_00139598(&self->sub[i]);
    }
    for (i = 0; i < 3; i++) {
        if (self->sub[i].state != 17) {
            sum += func_0023aa98(self->sub[i].obj);
        }
    }
    x += sum / 2;
    for (i = 0; i < 3; i++) {
        Sub* s = &self->sub[i];
        if (s->state != 17) {
            x -= func_0023aa98(s->obj);
            func_00138c68(s, x, y);
        }
    }
}


// Destroys the round number display through its delete method.
void sa__ROUND_NUMBER__destroy(u8* p) {
    if (p != 0) {
        (*(void (**)(u8*))(*(u8**)p + 16))(p);
    }
}

// Round number update: if the main sprite is gone, updates the three digit sprites.
void sa__ROUND_NUMBER__update(u8* self) {
    if (dk_obj2d_is_registered(*(u8**)(self + 24)) != 0) {
        return;
    }
    u8* o = self;
    s32 i = 2;
    do {
        u8* s = o + 28;
        if (dk_obj2d_is_registered(s) != 0) {
            (*(void (**)(u8*))(*(u8**)(o + 28) + 20))(s);
        }
        i--;
        o += 408;
    } while (i >= 0);
}
