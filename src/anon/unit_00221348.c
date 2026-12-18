/*
 * System overview: the update of a branching bolt effect (KeThBP_Update), probably for thunder or
 *   lightning beams.
 * What it does in the game: each frame ages and moves the nodes of the effect, grows new branches
 *   and frees the nodes that have died.
 * Main functions: KeThBP_Update.
 * Connections: the KeThBP and KeThCp set-up and draw code in unit_00221e28.cpp. The build is one
 *   alignment nop away from the original (see the best-version notes next to this file).
 */
/* w4025 (2026-12-06) best for 00221348 KeThBP_Update: 1 diff line vs retail (an extra .p2align 3 nop before the
   "src = src->next" block, 0x2218dc). Built on w4009 (see 00221348_best_w4009.c for its header and change list).
   Flags: C, -O2 -G0 -fno-strict-aliasing.
   w4025 fixed the sibling-insert sched2 tie: "((TLink*)&it->child)->next = c;" makes both stores TLink fields
   (next vs pprev), so alias.c nonoverlapping_component_refs_p drops the store->store dependence; sw s0,24(s3)
   falls from priority 5 to 3 and addiu t7,s3,24 issues first, as in retail.
   Left: compute_alignments here sees zero edge probabilities (see the .bbro dump), so a block is aligned only when
   freq > 10 * freq(previous block) and prev <= entry/2. Ours: 2402 vs 86 (n0=n1=0 block), ratio 27.9. The ratio is
   (main-loop iterations x P(block per iteration)) / 0.25; with the two loop-exit edges predicted at 5% each it
   cannot go below ~6x10. for(;;), do-while(1), goto loop and src=src->next forms give the same CFG and ratio. */
#include "../common/types.h"
typedef struct TV TV;
typedef struct TM TM;
typedef struct TNode TNode;
typedef struct TItem TItem;
typedef struct TSrc TSrc;
typedef struct TParam TParam;
typedef struct TObj TObj;
typedef struct TKey TKey;
typedef struct TW TW;
typedef struct TLink TLink;
struct TLink { TNode* next; TNode** pprev; };

// Trail (ribbon) emitter update: advances the ring of trail points behind a moving source, bends the
// direction towards the current target point with random jitter, and spawns child trails.

struct TV { f32 x, y, z, w; } __attribute__((aligned(16)));
struct TM { TV r[4]; };
struct TItem {                 // 48 bytes
    TV pos;                    // 0x00 (w = 1)
    u8 pad10[8];
    TNode* child;              // 0x18
    f32 width;                 // 0x1c
    TV dir;                    // 0x20
};
struct TSrc {                  // path point
    TV pos;                    // 0x00 (pos.w = mode)
    f32 near_;                 // 0x10
    f32 base;                  // 0x14
    f32 dist;                  // 0x18
    TSrc* next;                // 0x1c
};
struct TNode {
    TNode* next;               // 0x00
    TNode* prev;               // 0x04
    TLink sib;                 // 0x08 sibling list (children of one trail point)
    u8 pad10[4];
    TSrc* src;                 // 0x14
    f32 time;                  // 0x18
    u16 base;                  // 0x1c
    u8 count;                  // 0x1e
    u8 pad1f[0x11];
    f32 age;                   // 0x30
    u16 start;                 // 0x34
    u8 end;                    // 0x36
    u8 cap;                    // 0x37
    u16 n0;                    // 0x38
    u8 pad3a[2];
    u16 n1;                    // 0x3c
    u16 flags;                 // 0x3e
    TItem items[1];            // 0x40
};
struct TParam {
    u8 pad0[0x20];
    f32 step;                  // 0x20
    f32 follow;                // 0x24
    f32 jitter;                // 0x28
    f32 bend;                  // 0x2c
    u8 pad30[4];
    f32 speed;                 // 0x34
    u8 pad38[4];
    f32 spread;                // 0x3c
    u8 maxCount;               // 0x40
    u8 spawnMask;              // 0x41
    u8 maxLen;                 // 0x42
};
struct TObj {
    TM mtx;                    // 0x00
    TNode* node;               // 0x40
    TSrc* src;                 // 0x44
    u8* pool;                  // 0x48
    TParam* param;             // 0x4c
};
struct TKey { TNode* p; u8 b; };
struct TW { f32 step, len, s, bend, near_, dist, base, mode; };

typedef void (*TRot)(TM*, TM*, f32);


extern TRot vu0_rot_matrix_axis_funcs[];
void func_00220088(TItem*, u32);
void func_002f3f88(TV*, void*);
void func_002226b8(void*, TV*);
void func_002f3f10(TV*, TV*, TV*);
f32 func_002229a0(TV*);
void func_002f3d98(TV*, TV*);
void func_002f3ed0(f32, TV*, TV*, TV*);
s32 func_00222568(void);
void func_002f3cd8(TV*, TM*, TV*);
void func_002f3f40(f32, TV*, TV*);
void func_002f3ef8(TV*, TV*, TV*);
TNode* func_00221f98(u8*);
void func_00221e28(TKey*);

// Updates a branching thunder/beam effect each frame: ages and moves its
// nodes, grows new branches up to the maximum count and length, adds jitter
// and frees nodes that end.
void KeThBP_Update(TObj* obj) {
    TM rm;
    TV d;
    TV dir;
    TV cur;
    TV tgt;
    TW w;
    TV pdir;
    TV ppos;
    TV step;
    TKey key;
    s32 r;
    f32 wd;
    TNode* node = obj->node;
    u32 fl;
    TItem* items;
    s32 base, iStart, head, last, cap, mask, spawn, norm;
    u32 of = node->flags;
    fl = (u16)of;
    if (fl & 0x800) {
        fl |= 0x40;
        fl &= ~0x800;
    }
    if (fl & 8) {
        if (!(fl & 0x20)) {
            fl |= 0x10;
            node->flags = fl;
            return;
        }
        fl &= ~8;
        fl |= 0x100;
    }
    f32 t = node->time;
    items = node->items;
    iStart = (s32)t;
    spawn = 0;
    base = node->base;
    cap = node->cap;
    mask = obj->param->spawnMask;
    if (mask != 255) spawn = node->count < obj->param->maxCount;
    norm = (u16)(of & 0x400);
    f32 tEnd = t + obj->param->speed;
    s32 iEnd = (s32)tEnd;
    s32 i = iEnd - iStart;
    s32 adv = i;
    s32 cnt;
    if (!(fl & 2)) {
        t = tEnd;
        if (!(fl & 4) && !(iEnd < obj->param->maxLen)) {
            if (fl & 0x80) fl |= 0x20;
            if (!(fl & 0x20)) {
                t = obj->param->maxLen;
                adv = iEnd - obj->param->maxLen;
                i -= adv;
            } else {
                adv = iEnd - obj->param->maxLen;
                fl |= 4;
                fl &= ~0x200;
            }
        }
        cnt = i;
    } else {
        cnt = 0;
    }
    u32 dead = fl & 0x20;
    TSrc* src;
    if (!dead) {
        adv = 0;
        if (fl & 0x100) {
            src = obj->src;
            node->src = src;
        } else {
            src = node->src;
        }
    } else {
        base += adv;
        src = node->src;
        if (!src) {
            node->flags = of | 0x10;
            return;
        }
        if (!(base < iStart)) {
            node->flags = of | 0x10;
            return;
        }
    }
    s32 idx = node->start;
    TItem* it = &items[idx];
    for (i = adv; i > 0; i--) {
        func_00220088(it, dead);
        idx++;
        it++;
        if (idx == cap) {
            idx = 0;
            it = items;
        }
    }
    node->start = idx;
    node->age += (f32)adv;
    head = iStart - base;
    last = head + cnt;
    i = 0;
    w.step = obj->param->step;
    w.bend = obj->param->bend;
    w.near_ = src->near_;
    w.dist = src->dist;
    w.base = src->base;
    w.mode = src->pos.w;
    func_002f3f88(&tgt, src);
    func_002226b8(&dir, &it->dir);
    dir.w = 0.0f;
    func_002f3f88(&cur, it);
    if ((fl & 0x120) == 0x100) {
        func_002f3f10(&d, &tgt, &cur);
        w.len = func_002229a0(&d);
        w.s = w.bend;
        if (w.len < w.near_) w.s = w.bend + (w.base - w.base * (w.len - w.dist) / (w.near_ - w.dist));
        func_002f3d98(&d, &d);
        func_002f3ed0(w.s, &dir, &d, &dir);
        if (norm) func_002f3d98(&dir, &dir);
        r = func_00222568();
        vu0_rot_matrix_axis_funcs[r % 3](&rm, &obj->mtx, obj->param->jitter * (f32)(r % 1001 - 500) / 500.0f);
        func_002f3cd8(&dir, &rm, &dir);
        func_002f3ed0(obj->param->follow, &dir, &dir, &it->dir);
        if (norm) func_002f3d98(&dir, &dir);
    }
    for (;;) {
        f32 zero = 0.0f;
        func_002f3f10(&d, &tgt, &cur);
        w.len = func_002229a0(&d);
        if ((w.mode != zero && src->dist < w.len) || (w.mode == zero && w.len < src->dist)) {
            TSrc* nx = src->next;
            if (!nx) {
                node->end = idx;
                t = base + i;
                i++;
                fl |= 0x800;
                while (!(head < i)) {
                    idx++;
                    it++;
                    if (idx == cap) {
                        idx = 0;
                        it = items;
                    }
                    func_00220088(it, fl & 0x20);
                    i++;
                }
                if (fl & 0x80) fl |= 0x20;
                goto done;
            }
            src = nx;
            func_002f3f88(&tgt, src);
            if (i == 0) node->src = src;
            w.near_ = src->near_;
            w.dist = src->dist;
            w.base = src->base;
            w.mode = src->pos.w;
        }
        i++;
        if (last < i) {
            node->end = idx;
            goto done;
        }
        TItem* prev = it;
        idx++;
        if (idx == cap) {
            idx = 0;
            it = items;
        } else {
            it++;
        }
        func_002f3f88(&ppos, &cur);
        func_002226b8(&pdir, &dir);
        func_002f3f40(w.step, &step, &dir);
        func_002f3ef8(&cur, &cur, &step);
        func_002226b8(it, &cur);
        w.s = w.bend;
        if (w.len < w.near_) w.s = w.bend + (w.base - w.base * (w.len - w.dist) / (w.near_ - w.dist));
        func_002f3d98(&d, &d);
        func_002f3ed0(w.s, &dir, &d, &dir);
        if (norm) func_002f3d98(&dir, &dir);
        r = func_00222568();
        vu0_rot_matrix_axis_funcs[r % 3](&rm, &obj->mtx, obj->param->jitter * (f32)(r % 1001 - 500) / 500.0f);
        func_002f3cd8(&dir, &rm, &dir);
        if (!(head < i)) {
            func_002f3ed0(obj->param->follow, &dir, &dir, &it->dir);
            if (norm) func_002f3d98(&dir, &dir);
            wd = ((f32)r / 2147483520.0f + (f32)r / 2147483520.0f + -1.0f) * obj->param->spread;
            wd += prev->width;
            if (1.0f < wd) wd = 1.0f;
            else if (wd < 0.0f) wd = 0.0f;
            it->width += (wd - it->width) * obj->param->follow;
            { TNode* c; for (c = it->child; c; c = c->sib.next) {
                TItem* ci = &c->items[c->start];
                func_002226b8(&ci->pos, &ppos);
                func_002226b8(&ci->dir, &pdir);
                ci->width = it->width;
                c->src = src;
            } }
        } else {
            it->child = 0;
            it->pos.w = 1.0f;
            wd = ((f32)r / 2147483520.0f + (f32)r / 2147483520.0f + -1.0f) * obj->param->spread;
            wd += prev->width;
            if (1.0f < wd) wd = 1.0f;
            else if (wd < 0.0f) wd = 0.0f;
            it->width = wd;
            if (spawn && !(r & mask)) {
                TNode* c = func_00221f98(obj->pool);
                if (c) {
                    node->count++;
                    key.p = c;
                    key.b = obj->pool[1];
                    func_00221e28(&key);
                    c->src = src;
                    c->flags |= node->flags & 0x1400;
                    c->count = node->count;
                    c->age = node->age + (f32)iStart + (f32)i - (f32)head;
                    func_002226b8(&c->items[0].pos, &ppos);
                    func_002226b8(&c->items[0].dir, &pdir);
                    c->items[0].width = prev->width;
                    TNode* h = node->next;
                    if (h) h->prev = c;
                    c->next = h;
                    c->prev = node;
                    node->next = c;
                    TLink* l = &c->sib;
                    TNode* f = it->child;
                    if (f) f->sib.pprev = &l->next;
                    l->next = f;
                    ((TLink*)&it->child)->next = c;
                    l->pprev = &it->child;
                } else {
                    spawn = 0;
                }
                if (!(node->count < obj->param->maxCount)) spawn = 0;
            }
        }
        func_002226b8(&it->dir, &dir);
    }
done:
    ;
    i = node->start;
    idx = node->end;
    if (i < idx) {
        node->n1 = 0;
        node->n0 = idx - i + 1;
    } else if (idx < i) {
        node->n1 = idx + 1;
        node->n0 = node->cap - i;
    } else {
        node->n0 = 0;
        node->n1 = 0;
    }
    node->time = t;
    node->base = base;
    node->flags = fl;
}
