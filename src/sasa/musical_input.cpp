/*
 * System overview: the Atlantica musical minigame, note input and scoring.
 * What it does in the game: in the Atlantica songs, the player presses buttons in time with the
 * circles; this file draws the circles, judges each press as Excellent, Good or Bad, adds the
 * score, fills the gauge and shows the four-part score display and the singers' faces.
 * Main classes: sa::MUSICAL_INPUT, sa::CIRCLE_MASK_INPUT, sa::MUSICAL_COMBO.
 * Key functions: create/close/update, createCircle/createCircleSize, ExcellentScore/
 * GoodScore/BadScore and their *Print display functions, scorePrint, updateGauge,
 * initFace/setFace, printTask.
 * Globals: vtables at 0x35e238 and 0x35e280.
 * Connections: sa::MUSICAL score data (musical_score.cpp), combos (musical_combo.cpp); drawn with
 * dk::Sprite/dk::Sprite3D/dk::Rect/dk::GAUGE (harata 2D code).
 */
// sa::MUSICAL_INPUT: note input, judgement and the 4-part score display of the musical (Atlantica)
// minigame (vtables 0x35e238, 0x35e280). Linked unit 0x229e58-0x22b558; the note task at 0x22b108
// ends the file.
#include "../common/types.h"

struct W1636Vec {
    f32 x, y, z, w;
    W1636Vec() {}
    W1636Vec(const W1636Vec& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
} __attribute__((aligned(16)));
struct W1636Sprite;
struct W1636SpriteVt {
    void* pad0[7];
    void (*hide)(W1636Sprite*);
    void* pad20;
    void (*setCount)(W1636Sprite*, s32);
    void (*setLength)(W1636Sprite*, s32);
    void (*setMark)(W1636Sprite*, s32);
    void (*setGreat)(W1636Sprite*, s32);
    void (*setPos)(W1636Sprite*, s32);
    void (*setOn)(W1636Sprite*);
    void (*setOff)(W1636Sprite*);
};
struct W1636Sprite { W1636SpriteVt* vt; };
struct W1636Note {
    u32 unk0;
    s32 mode;
    s32 start;
    u32 unkc, unk10;
    s32 end;
    s32 limit;
    f32 time;
    u32 unk20;
    s32 id;
    u32 bone;
    W1636Sprite* spr;
    s32 se;
    s32 sound;
    u8 hit;
    s32 count;
};
struct W1636Task { u32 unk0; W1636Note* note; };
struct W1636Pad { u32 unk0, unk4; u64 bits; };
struct W1636Ent { u32 unk0, unk4; u32 obj; };

struct W1636Spr {
    u8 pad0[384];
    f32 alpha;          // 0x180
    u8 pad184[4];
    u32 field_188;      // 0x188
    struct W1636Score* parent; // 0x18c
    u32 settled;        // 0x190
    u32 field_194;      // 0x194
    s32 gauge_max;      // 0x198 (face: gauge size, used by createCircleSize)
};
struct W1636Rect { u8 pad[256]; };
// sa::CIRCLE_MASK_INPUT (0x350 bytes): dk::Obj2D base, a Ft4 and two Rects.
struct W1636Group {
    u8 obj[32];         // 0x0, dk::Obj2D
    W1636Rect r0;       // 0x20, dk::Ft4 (0x120 bytes with pad120)
    u8 pad120[32];
    W1636Rect r1;       // 0x140
    W1636Rect r2;       // 0x240
    struct W1636Score* owner; // 0x340, position source
    s32 rings_active;      // 0x344, 1 = r1/r2 are set up and drawn
    u8 pad348[8];
    void setZ2(u32 z);
    void setRot(f32 a);
    static void rect(void* o, void* r, s32 x, s32 y, s32 w, s32 h);
};
struct W1636Score {
    W1636Spr base;
    u8 pad19c[28];
    W1636Spr bar[3];
    u8 pad68c[4];
    W1636Group grp[4];
    W1636Spr face;
    s32 gauge_value_2;     // 0x156c, gauge value
    s32 count;          // 0x1570, gauge value (gauge_max of face minus input, clamped at 0)
    s32 gauge_value_1;     // 0x1574, gauge value
    s32 type;           // 0x1578
    u8 pad157c[4];
};
#define W1636_CHECK(T, f, o) typedef char check_##T##_##f[((unsigned int)&((T*)0)->f == (o)) ? 1 : -1]
W1636_CHECK(W1636Spr, field_188, 0x188);
W1636_CHECK(W1636Spr, parent, 0x18c);
W1636_CHECK(W1636Spr, gauge_max, 0x198);
W1636_CHECK(W1636Group, r1, 0x140);
W1636_CHECK(W1636Group, owner, 0x340);
W1636_CHECK(W1636Group, rings_active, 0x344);
W1636_CHECK(W1636Score, bar, 0x1b8);
W1636_CHECK(W1636Score, grp, 0x690);
W1636_CHECK(W1636Score, face, 0x13d0);
W1636_CHECK(W1636Score, count, 0x1570);
W1636_CHECK(W1636Score, type, 0x1578);
typedef char check_W1636Group_size[(sizeof(W1636Group) == 0x350) ? 1 : -1];
typedef char check_W1636Score_size[(sizeof(W1636Score) == 0x1580) ? 1 : -1];

struct Q16 { u32 w[4]; } __attribute__((aligned(16)));
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")

struct Heap2;
struct Heap2Vt { void* (*alloc)(Heap2*, u32, u32); };
struct Heap2 { Heap2Vt* vt; };
struct HeapOwner { u8 pad[20]; Heap2* heap; };
struct ItemSlot { void* vt; u8 pad4[8]; u8 a[12]; u8 b[384]; };
struct ItemPanel { void* vt; u8 pad4[8]; u32 f12; u8 pad16[8]; ItemSlot slot[7]; };
union HeapOwnerRef { HeapOwner* p; s32 i; };

extern "C" {
extern f32 dk_vsync_func_frame_time;
extern u8 D_00340000[];
extern HeapOwnerRef dk_obj2d_heap;
extern u8 sa_musical_score_vtable[];
extern u8 dk_obj2d_vtable[];
extern u8 dk_sprite_vtable[];
s32 func_00225e48(void);
W1636Ent* func_00227d10(s32);
s32 YS__OBJ__is_valid(u32);
W1636Vec YS__OBJ__get_bone_pos(f32, u32, u32);
void func_00105110(void*);
void TASK__kill(void*);
W1636Pad* func_00167f18(s32);
void musical_combo_pending_set(s32);
void dk__Sprite3D__setPos(void*, ...);
void c_create(void*, s32, s32) asm("_ZN2dk5Obj2D6createEii");
void c_setRot(void*, f32) asm("_ZN2dk7Ft4Base6setRotEf");
void c_setCenterXY(void*, s32, s32) asm("_ZN2dk7Ft4Base11setCenterXYEii");
void c_ftGsTest(void*, u64) asm("_ZN2dk7Ft4Base9setGsTestEy");
void c_ftGsPrim(void*, u64) asm("_ZN2dk7Ft4Base9setGsPrimEy");
void c_setWH(void*, u16, u16) asm("_ZN2dk13RectParamBase14setWidthHeightEtt");
void c_rcGsPrim(void*, u64) asm("_ZN2dk8RectBase9setGsPrimEy");
void c_rcGsTest(void*, u64) asm("_ZN2dk8RectBase9setGsTestEy");
void func_0023a9c0(void*, s32*, s32*);
void func_00138c50(void*, s32*, s32*);
void func_0014b1e0(void*, s16, s16);
void dk__RectParamBase__getXY(void*, u16*, u16*);
void dk__Ft4__drawPacket(void*);
void dk__Rect__drawPacket(void*);
void sa__MUSICAL_INPUT__ctor(void*);
f32 func_0017ce10(f32);
void dk__Obj2D__DoubleSuicideOn(void*);
void dk_sprite_set_parent(void*, s32);
u32 func_0022b720(void);
u32 func_0022b9e0(void);
void dk__GAUGE_ONE__create(void*, s32, u32, u32, s32, s32, s32);
void dk__Sprite__create(void*, s32, u32, u32, s32, s32);
s32 dk_obj2d_is_registered(void*);
void func_0014b200(void*, u32);
void func_00138c10(void*, s32);
void dk__Sprite3D__update(void*);
void func_00139510(void*);
s32 sa__MUSICAL__getStage(void);
void func_0031a838(void*);
void func_00239700(void*);
void sa__MUSICAL_SCORE__create(void*, u32, s32*, u8*);
void func_00229678(void*, u32, s32);
u32 sa__MUSICAL_TARGET__create(s32);
void func_002251c8(s32);
void sa__MUSICAL__setSuccess(s32);
void sa__MUSICAL__addScore(s32);
void sa__MUSICAL__setSuccessNg(s32);
void sa__MUSICAL__clearCombo(s32);

void* sa__MUSICAL_INPUT__BadPrint(void*);
void sa__MUSICAL_INPUT__BadScore(s32);
void sa__MUSICAL_INPUT__GoodScore(s32);
u32 sa__MUSICAL_INPUT__GoodPrint(void*);
void sa__MUSICAL_INPUT__ExcellentScore(s32);
u32 sa__MUSICAL_INPUT__ExcellentPrint(void*);
void sa__MUSICAL_INPUT__create(W1636Score* s, s32 type);
}

s32 D_0035e1f8[14] = { 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7a, 0x7b, 0x70, -1, 0 };

// Per-frame task for a combo note in the rhythm minigame: checks hit timing and
// rates it Bad/Good/Excellent, adds the matching score, shows the result sprite
// at the target bone and updates the pending combo.
void sa__MUSICAL_COMBO__printTask(W1636Task* t)
{
    if (func_00225e48()) goto done;
    {
        W1636Note* n = t->note;
        s32* pcount = &n->count;
        f32* ptime = &n->time;
        s32 now = (s32)(n->time * 0.5f);
        s32 max = n->mode < 4 ? 3 : 5;
        s32 start = n->start;
        s32 end = n->end;
        s32 limit = n->limit;
        s32 se = n->se;
        u32 bone = n->bone;
        s32 sound = n->sound;
        W1636Sprite* spr = n->spr;
        W1636Ent* e = func_00227d10(n->id);
        if (e == 0) return;
        if (e->obj == 0) return;
        if (!YS__OBJ__is_valid(e->obj)) return;
        W1636Vec pos = YS__OBJ__get_bone_pos(1.0f, e->obj, bone);
        if (now >= limit) {
            if (!n->hit) {
                sa__MUSICAL_INPUT__BadPrint(&pos);
                sa__MUSICAL_INPUT__BadScore(se);
            }
            spr->vt->hide(spr);
            func_00105110(n);
            t->note = 0;
            goto done;
        }
        s32 before = now < start;
        if (!before && now <= end && (func_00167f18(0)->bits & 4)) {
            if (*pcount < max) {
                sa__MUSICAL_INPUT__GoodScore(se);
                sa__MUSICAL_INPUT__GoodPrint(&pos);
            } else {
                sa__MUSICAL_INPUT__ExcellentScore(se);
                sa__MUSICAL_INPUT__ExcellentPrint(&pos);
            }
            musical_combo_pending_set(sound);
            (*pcount)++;
            n->hit = 1;
        }
        spr->vt->setLength(spr, end - start);
        spr->vt->setPos(spr, 0);
        if (!before) {
            spr->vt->setPos(spr, now - start);
            if (now <= end) spr->vt->setOn(spr);
            else spr->vt->setOff(spr);
        }
        ((void (*)(W1636Sprite*, W1636Vec))dk__Sprite3D__setPos)(spr, pos);
        *ptime += dk_vsync_func_frame_time;
        return;
    }
done:
    TASK__kill(t);
}

// Creates the circle mask graphic for a rhythm input with `rings_active` rings:
// sets GS primitive and test modes, size and centre for each ring.
void sa__CIRCLE_MASK_INPUT__create(W1636Group* p, s32 a1, s32 rings_active, s32 a3) {
    c_create(p, a1, a3);
    p->rings_active = rings_active;
    c_ftGsPrim(&p->r0, 4);
    c_setRot(&p->r0, 0.0f);
    c_ftGsTest(&p->r0, 0x32001);
    if (rings_active == 0) {
        c_setWH(&p->r0, 100, 100);
        return;
    }
    c_setWH(&p->r0, 64, 64);
    c_setCenterXY(&p->r0, -32, -32);
    c_rcGsPrim(&p->r1, 6);
    c_rcGsTest(&p->r1, 0x32001);
    c_setWH(&p->r1, 64, 64);
    c_rcGsPrim(&p->r2, 6);
    c_rcGsTest(&p->r2, 0x32001);
    c_setWH(&p->r2, 64, 64);
}

// Signatures that take u8* keep the mangled names the data tables (data_0035e020) link against.
void func_0022a200(u8* group_ptr) {
    W1636Group* g = (W1636Group*)group_ptr;
    W1636Score* owner = g->owner;
    if (owner != 0) {
        s32 x, y, ox, oy;
        func_0023a9c0(&owner->base.pad0[24], &x, &y);
        func_00138c50(g->owner, &ox, &oy);
        s32 X = ox + x;
        s32 Y = oy + y;
        func_0014b1e0(&g->r0, X, Y);
        if (g->rings_active == 1) {
            u16 rx, ry;
            dk__RectParamBase__getXY(&g->r1, &rx, &ry);
            func_0014b1e0(&g->r1, rx + X, ry + Y);
            dk__RectParamBase__getXY(&g->r2, &rx, &ry);
            func_0014b1e0(&g->r2, rx + X, ry + Y);
        }
    }
    dk__Ft4__drawPacket(&g->r0);
    if (g->rings_active == 1) {
        dk__Rect__drawPacket(&g->r1);
        dk__Rect__drawPacket(&g->r2);
    }
}

// Creates an Atlantica rhythm input object of the given type.
void* musical_input_new(s32 type) {
    Heap2* h = dk_obj2d_heap.p->heap;
    W1636Score* o = (W1636Score*)h->vt->alloc(h, sizeof(W1636Score), 0);
    sa__MUSICAL_INPUT__ctor(o);
    sa__MUSICAL_INPUT__create(o, type);
    return o;
}

extern const f32 D_003710d0 = 4.0f;

// Computes the sizes and offsets of the parts of timing ring `n` at x position
// `x`; writes them to the output pointers.
s32 sa__MUSICAL_INPUT__createCircleSize(s32 n, f32 x, s32* a, s32* b, s32* c, s32* d, s32* e, s32* f, s32* g, s32* h, f32* out)
{
    f32 r = (f32)n / D_003710d0;
    f32 ang = (x + r) * (90.0f / r * 0.017453292f);
    *out = ang;
    *out = func_0017ce10(ang);
    if (x < r) {
        *a = 0; *b = 0; *c = 64; *d = 50; *e = -64; *f = -50; *g = 64; *h = 100;
        return 1;
    }
    if (x < r + r) {
        *a = 0; *b = -50; *c = 0; *d = 0; *e = -64; *f = -50; *g = 64; *h = 100;
        return 2;
    }
    if (x < r * 3.0f) {
        *a = 0; *b = 50; *c = 0; *d = 0; *e = -64; *f = -50; *g = 64; *h = 50;
        return 3;
    }
    *a = 0; *b = -50; *c = 0; *d = 0; *e = 0; *f = -50; *g = 64; *h = 50;
    return 4;
}

void W2023_hide(void*) asm("_ZN2dk5Obj2D9localHideEv");
void W2023_show(void*) asm("_ZN2dk5Obj2D9localShowEv");
void W2023_call4(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void W2023_setRot(void*, f32) asm("_ZN2dk7Ft4Base6setRotEf");
void W2023_setXY(void*, s16, s16) asm("_ZN2dk13RectParamBase5setXYEss");
void W2023_setZ(void*, u32) asm("_ZN2dk13RectParamBase4setZEj");
void W2023_setWH(void*, u16, u16) asm("_ZN2dk13RectParamBase14setWidthHeightEtt");
inline void W1636Group::setZ2(u32 z)
{
    W2023_call4(obj);
    W2023_setZ(&r1, z);
    W2023_setZ(&r2, z);
}
inline void W1636Group::setRot(f32 a)
{
    W2023_call4(obj);
    W2023_setRot(&r0, a);
}
inline void W1636Group::rect(void* o, void* r, s32 x, s32 y, s32 w, s32 h)
{
    W2023_call4(o);
    W2023_setXY(r, x, y);
    W2023_setWH(r, w, h);
}

// Sets up the circle (timing ring) widget `i` of a rhythm input at x position
// `x` with z orders `z1`/`z2`, sizing and rotating its parts, then shows it.
void sa__MUSICAL_INPUT__createCircle(W1636Score* s, s32 i, u32 z1, u32 z2, f32 x)
{
    s32 h;
    f32 rot;
    s32 a, b, c, d, e, f, g;
    W2023_hide(s->grp[i].obj);
    switch (sa__MUSICAL_INPUT__createCircleSize(s->face.gauge_max, x, &a, &b, &c, &d, &e, &f, &g, &h, &rot)) {
    case 0:
        break;
    case 1:
        s->grp[i].setZ2(z1);
        break;
    case 2:
        s->grp[i].setZ2(z1);
        break;
    case 3:
        s->grp[i].setZ2(z1);
        break;
    case 4:
        s->grp[i].setZ2(z2);
        break;
    }
    W1636Group* p = &s->grp[i];
    p->setRot(rot);
    W1636Group::rect(p->obj, &p->r1, a, b, c, d);
    W1636Group::rect(p->obj, &p->r2, e, f, g, h);
    W2023_show(p->obj);
}

inline static void W1636_setParent(W1636Spr* s, W1636Score* p)
{
    s->parent = p;
    dk__Obj2D__DoubleSuicideOn(s);
    if (s->parent)
    {
        s->settled = 0;
        dk__Obj2D__DoubleSuicideOn(s);
        if (s->settled)
            dk_sprite_set_parent(s, 0);
    }
}

inline static void W1636_setZ(W1636Group* g, u32 z)
{
    dk_obj2d_is_registered(g);
    func_0014b200(&g->r0, z);
    func_0014b200(&g->r1, z);
    func_0014b200(&g->r2, z);
}

inline static void W1636_attach(W1636Group* g, W1636Score* s)
{
    dk_obj2d_is_registered(g);
    g->owner = s;
}

// Creates the on-screen widgets for a rhythm-minigame input prompt of the given
// `type`: the circle mask, the gauge and the button-face sprites, and attaches
// them to the score layout.
void sa__MUSICAL_INPUT__create(W1636Score* s, s32 type)
{
    s32 a = 0;
    s32 b = 0;
    s32 c = 0;
    s->type = type;
    u32 img = func_0022b720();
    u32 sqd = func_0022b9e0();
    switch (s->type)
    {
    case 0:
        if (s)
        {
            b = 103;
            a = 90;
            c = 127;
            break;
        }
        else
        {
            b = 103;
            a = 90;
            c = 127;
            break;
        }

    case 1:
        b = 104;
        a = 91;
        c = 130;
        break;

    case 2:

    case 4:
        b = 105;
        a = 92;
        c = 97;
        break;

    case 3:
        b = 106;
        a = 93;
        c = 98;
        break;
    }

    sa__CIRCLE_MASK_INPUT__create(&s->grp[0], 2500, 0, 11);
    sa__CIRCLE_MASK_INPUT__create(&s->grp[3], 2500, 1, 11);
    dk__GAUGE_ONE__create(&s->bar[2], 2500, sqd, img, a, 100, 11);
    sa__CIRCLE_MASK_INPUT__create(&s->grp[2], 2500, 1, 11);
    dk__GAUGE_ONE__create(&s->bar[1], 2500, sqd, img, 101, 500, 11);
    sa__CIRCLE_MASK_INPUT__create(&s->grp[1], 2500, 1, 11);
    dk__GAUGE_ONE__create(&s->bar[0], 2500, sqd, img, 102, 700, 11);
    dk__Sprite__create(&s->face, 2500, sqd, img, c, 11);
    dk__Sprite__create(&s->base, 2499, sqd, img, b, 11);
    W1636_setZ(&s->grp[0], 0);
    W1636_setZ(&s->grp[3], 200);
    W1636_setZ(&s->grp[2], 600);
    W1636_setZ(&s->grp[1], 800);
    s32 i;
    for (i = 0; i < 3; i++)
    {
        W1636_setParent(&s->bar[i], s);
    }

    s32 j;
    for (j = 0; j < 4; j++)
    {
        W1636_attach(&s->grp[j], s);
    }

    W1636_setParent(&s->face, s);
    W1636_setParent(&s->base, 0);
    s->count = 0;
    s->base.alpha = 1.0f;
}

s32 musical_score_is_type4(W1636Score* score) { return score->type == 4; }

// Atlantica song: sets up the button face sprite for score type 4.
void sa__MUSICAL_INPUT__initFace(W1636Score* score) {
    s32 is_type4 = musical_score_is_type4(score);
    if (is_type4 != 0) {
        func_00138c10(&score->face, 98);
    }
}

// Musical: for type 4 scores, when `show` is 0 sets the face sprite to animation 100 (field_188 =
// 97); otherwise does nothing.
void sa__MUSICAL_INPUT__setFace(u8* p, u32 show) {
    W1636Score* score = (W1636Score*)p;
    if (musical_score_is_type4(score) == 0) {
        return;
    }
    if (show != 0) {
        return;
    }
    W1636Spr* s = &score->face;
    func_00138c10(s, 100);
    s->field_188 = 97;
}

void func_0022ac30(u8* score, s32 v) { ((W1636Score*)score)->face.gauge_max = v; }
void func_0022ac38(u8* score, s32 v) { ((W1636Score*)score)->gauge_value_2 = v; }
void func_0022ac40(u8* score, s32 v) { ((W1636Score*)score)->gauge_value_1 = v; }
// Atlantica song: sets the counter to the gauge maximum minus a value (not below 0).
void func_0022ac48(u8* p, s32 v) {
    W1636Score* score = (W1636Score*)p;
    s32 d = score->face.gauge_max - v;
    if (d < 0) d = 0;
    score->count = d;
}

// Atlantica song: rebuilds the gauge circles from the current counts.
void sa__MUSICAL_INPUT__updateGauge(W1636Score* score) {
    sa__MUSICAL_INPUT__createCircle(score, 3, 200, 0, (f32)score->count);
    sa__MUSICAL_INPUT__createCircle(score, 2, 600, 0, (f32)score->gauge_value_2);
    sa__MUSICAL_INPUT__createCircle(score, 1, 800, 0, (f32)score->gauge_value_1);
}

void sa__MUSICAL_INPUT__update(void* p) {
    sa__MUSICAL_INPUT__updateGauge((W1636Score*)p);
    dk__Sprite3D__update(p);
}

static inline void call20(u8* a0) {
    (*(void (**)(u8*))(*(u8**)a0 + 20))(a0);
}

// Closes a rhythm input prompt: releases its bar, group and face widgets.
void sa__MUSICAL_INPUT__close(u8* a0) {
    // One pointer walks both arrays, as in the original loop shape.
    u8* s = a0;
    s32 i = 2;
    call20(a0);
    do {
        call20((u8*)((W1636Score*)s)->bar);
        i--;
        s += sizeof(W1636Spr);
    } while (i >= 0);
    s = a0;
    i = 3;
    do {
        call20((u8*)((W1636Score*)s)->grp);
        i--;
        s += sizeof(W1636Group);
    } while (i >= 0);
    func_00139510(&((W1636Score*)a0)->face);
}

// Shows the score popup `n` for a rhythm input: allocates the layout and creates
// the score digits.
void sa__MUSICAL_INPUT__scorePrint(s32 n, u32 b) {
    if (n <= 0) return;
    if (sa__MUSICAL__getStage() != 5) return;
    s32 cnt = n;
    Heap2* h = dk_obj2d_heap.p->heap;
    ItemPanel* o = (ItemPanel*)h->vt->alloc(h, 2900, 0);
    o->f12 = 0;
    o->vt = sa_musical_score_vtable;
    ItemSlot* s = o->slot;
    for (s32 i = 6; i != -1; i--) {
        s->vt = dk_obj2d_vtable;
        func_0031a838(s->a);
        s->vt = dk_sprite_vtable;
        func_00239700(s->b);
        s++;
    }
    sa__MUSICAL_SCORE__create(o, 6, &cnt, (u8*)D_0035e1f8);
    func_00229678(o, b, cnt);
}

// Musical event: creates the "excellent" target print and plays its sound.
u32 sa__MUSICAL_INPUT__ExcellentPrint(void* v) {
    u32 r = sa__MUSICAL_TARGET__create(142);
    Q16 t;
    QCOPY(&t, v);
    dk__Sprite3D__setPos((void*)r, &t);
    func_002251c8(12101);
    return r;
}

// Musical event: creates the "good" target print and plays its sound.
u32 sa__MUSICAL_INPUT__GoodPrint(void* q) {
    u32 v = sa__MUSICAL_TARGET__create(141);
    Q16 t;
    QCOPY(&t, q);
    dk__Sprite3D__setPos((void*)v, &t);
    func_002251c8(12102);
    return v;
}

// Musical event: creates the "bad" target print.
void* sa__MUSICAL_INPUT__BadPrint(void* p) {
    u8 tmp[16] __attribute__((aligned(16)));
    void* v = (void*)sa__MUSICAL_TARGET__create(140);
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(tmp), "r"(p) : "$8", "memory");
    dk__Sprite3D__setPos(v, tmp);
    func_002251c8(12103);
    return v;
}

void sa__MUSICAL_INPUT__ExcellentScore(s32 a) {
    sa__MUSICAL__setSuccess(a);
    sa__MUSICAL_INPUT__GoodScore((s32)((f32)a * 1.5f));
}

// Atlantica musical: adds a note's score (never negative in stage 5) and returns it.
s32 func_0022afe8_impl(s32 a0) asm("sa__MUSICAL_INPUT__GoodScore");
s32 func_0022afe8_impl(s32 a0) {
    s32 s0 = a0;
    s32 v = sa__MUSICAL__getStage();
    if (v == 5) {
        if (s0 <= 0) {
            s0 = 0;
        }
    }
    sa__MUSICAL__addScore(s0);
    return s0;
}

// Atlantica song: records a hit or miss; in stage 3 adds -n to the score, in stage 5 adds -n only
// when that is positive; returns -n (0 in other stages).
s32 func_0022b028_impl(s32 n) asm("sa__MUSICAL_INPUT__BadScore");
s32 func_0022b028_impl(s32 n) {
    sa__MUSICAL__setSuccessNg(n);
    if (sa__MUSICAL__getStage() == 3) {
        n = -n;
        sa__MUSICAL__addScore(n);
    } else if (sa__MUSICAL__getStage() == 5) {
        n = -n;
        if (n > 0) sa__MUSICAL__addScore(n);
    } else {
        n = 0;
    }
    return n;
}

// Atlantica musical: clears the combo and prints Excellent or Bad for a note, then
// updates the score.
void func_0022b0a0(s32 a0, void* a1) {
    sa__MUSICAL__clearCombo(a0);
    s32 n = func_0022b028_impl(a0);
    u32 v;
    if (n > 0) {
        v = sa__MUSICAL_INPUT__ExcellentPrint(a1);
    } else {
        v = (u32)sa__MUSICAL_INPUT__BadPrint(a1);
    }
    sa__MUSICAL_INPUT__scorePrint(n, v);
}

// 0022b108: the note task (gap function, never written before). Same data block as sa__MUSICAL_COMBO__printTask.
extern "C" {
s32 get_global_36dad0(void);
W1636Pad* entry384_get(s32);
s32 isMusicalInputAllOk(void) asm("_ZN2sa6VIEWER19isMusicalInputAllOkEv");
void musical_add_combo(void);
void func_002248c0_v(void) asm("sa__MUSICAL__clearCombo");
s32 func_0022afa0_r(s32) asm("sa__MUSICAL_INPUT__ExcellentScore");
s32 func_0022afe8_r(s32) asm("sa__MUSICAL_INPUT__GoodScore");
}
// Per-frame task for one note of the rhythm (musical) minigame input: tracks the
// note's timing window against the button state, follows the target bone, and
// prints Good/Bad results, adds score and combo. Probably also hides the marker
// when the note expires.
void func_0022b108(W1636Task* t) asm("func_0022b108");
void func_0022b108(W1636Task* t)
{
    if (func_00225e48()) goto done;
    {
        W1636Note* n;
        s32* pcount;
        f32* ptime;
        s32 now;
        s32 start;
        s32 a;
        s32 b;
        s32 end;
        s32 limit;
        s32 next;
        s32 se;
        s32 sound;
        s32 type;
        s32 mode;
        u32 bone;
        W1636Sprite* spr;
        s32 hit;
        s32 rank;
        s32 w;
        n = t->note;
        hit = 0;
        rank = 0;
        w = get_global_36dad0();
        pcount = (s32*)&n->unk20;
        ptime = &n->time;
        now = (s32)(n->time * 0.5f);
        start = n->start;
        next = start + w * (s32)n->unk20;
        a = n->unkc;
        b = n->unk10;
        end = n->end;
        limit = n->limit;
        se = n->se;
        sound = n->sound;
        type = n->unk0;
        mode = n->mode;
        bone = n->bone;
        spr = n->spr;
        W1636Ent* e = func_00227d10(n->id);
        if (e == 0) return;
        if (e->obj == 0) return;
        if (!YS__OBJ__is_valid(e->obj)) return;
        W1636Vec pos = YS__OBJ__get_bone_pos(1.0f, e->obj, bone);
        if (now >= limit) {
            spr->vt->hide(spr);
            if (!n->hit) func_0022b0a0(se, &pos);
            func_00105110(n);
            t->note = 0;
            goto done;
        }
        W1636Pad* pad = entry384_get(0);
        W1636Pad* in = func_00167f18(0);
        if (!n->hit) {
            if (now >= a) {
                if (now >= b) {
                    if (now <= end && end - 3 < now) rank = 2;
                    else rank = now < end;
                }
                switch (type) {
                case 5:
                    if (pad->bits & 0x1000) hit = 1;
                    break;
                case 0: case 1: case 3: case 4:
                    if (pad->bits & 0x8000) hit = 1;
                    break;
                default:
                    if (in->bits & 4) hit = 1;
                    break;
                }
                if (isMusicalInputAllOk()) {
                    hit = 1;
                    rank = 2;
                }
                if (hit == 1) {
                    switch (rank) {
                    case 0:
                        func_0022b0a0(se, &pos);
                        break;
                    case 1: {
                        func_002248c0_v();
                        s32 v = func_0022afe8_r(se);
                        sa__MUSICAL_INPUT__scorePrint(v, v > 0 ? sa__MUSICAL_INPUT__GoodPrint(&pos) : (u32)sa__MUSICAL_INPUT__BadPrint(&pos));
                        musical_combo_pending_set(sound);
                        break;
                    }
                    case 2: {
                        musical_add_combo();
                        s32 v = func_0022afa0_r(se);
                        sa__MUSICAL_INPUT__scorePrint(v, v > 0 ? sa__MUSICAL_INPUT__ExcellentPrint(&pos) : (u32)sa__MUSICAL_INPUT__BadPrint(&pos));
                        musical_combo_pending_set(sound);
                        break;
                    }
                    }
                    n->hit = 1;
                }
            }
        }
        s32 before = now < start;
        if (!before && now >= next) {
            s32 k = mode - ++*pcount;
            if (k >= 0) spr->vt->setCount(spr, k);
        }
        spr->vt->setLength(spr, end - start);
        s32 r = end - b;
        spr->vt->setMark(spr, r);
        spr->vt->setGreat(spr, r - 3);
        spr->vt->setPos(spr, 0);
        if (!before) spr->vt->setPos(spr, now - start);
        ((void (*)(W1636Sprite*, W1636Vec))dk__Sprite3D__setPos)(spr, pos);
        *ptime += dk_vsync_func_frame_time;
        return;
    }
done:
    TASK__kill(t);
}
