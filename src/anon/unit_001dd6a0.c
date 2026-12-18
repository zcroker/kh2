/*
 * System overview: one function of the ryj effect manager (ryj::EFFECT).
 * What it does in the game: ryj::EFFECT::SortEffect probably reorders the active effects (for
 *   example by draw priority or depth) before they are drawn.
 * Connections: the rest of the ryj effect library (PAX particles, effect managers).
 */
#include "../common/types.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct Node {
    u8 pad0[4];
    s32 type;
    u8 pad8[0x14];
    s32 id;
    u8 pad20[8];
    struct Node* next;
} Node;
typedef struct { Node* head; Node* tail; } NodeList;
extern s32 ryj_effect_count;
struct Alloc;
typedef struct {
    void* (*alloc)(struct Alloc*, s32, s32);
    void (*free)(struct Alloc*, void*);
} AllocVt;
typedef struct Alloc { AllocVt* vt; } Alloc;
extern NodeList ryj_effect_list;
extern Alloc* ryj_effect_allocator;
u8* kn__getCamera(s32);
f32* ryj__EFFECT__get_data(Node*);
Vec* func_001dc5f8(Node*);
s32 func_001dc9d0(Node*);
s32 pppIsDrawFirst(s32);
s32 pppIsDrawLast(s32);
void ryj__qsort_effect(Node**, f32*, s32, s32);

static inline Node* nextNode(Node* n) { if (!n) return ryj_effect_list.head; return n->next; }

/* Depth-sort the effect node list: compute a key per node, sort, relink. */
void ryj__EFFECT__SortEffect(void)
{
    Node** nodes;
    f32* keys;
    Vec* view;
    Node* n;
    s32 i;
    f32 farZ;
    if (ryj_effect_count < 2) return;
    farZ = 1000000.0f;
    n = 0;
    i = 0;
    nodes = (Node**)ryj_effect_allocator->vt->alloc(ryj_effect_allocator, ryj_effect_count * 4, 0);
    keys = (f32*)ryj_effect_allocator->vt->alloc(ryj_effect_allocator, ryj_effect_count * 4, 0);
    view = (Vec*)(kn__getCamera(0) + 16);
    for (; (n = nextNode(n)) != 0; i++) {
        s32 v;
        nodes[i] = n;
        if (n->type == 4) {
            f32* q = ryj__EFFECT__get_data(n);
            keys[i] = q[1];
        } else if (func_001dc9d0(n)) {
          if ((v = pppIsDrawFirst(n->id)) != 0) {
            keys[i] = farZ - (f32)v;
          } else if ((v = pppIsDrawLast(n->id)) != 0) {
            keys[i] = (f32)v + 0.0f;
          } else {
            Vec r;
            Vec* p = func_001dc5f8(n);
            /* VU0 macro code: transform point by view matrix */
            asm volatile(".set noreorder\n\tlqc2 $vf5, 0(%1)\n\tlqc2 $vf1, 0(%2)\n\tlqc2 $vf2, 16(%2)\n\tlqc2 $vf3, 32(%2)\n\tlqc2 $vf4, 48(%2)\n\t"
                 "vmulax.xyz ACC, $vf1, $vf5x\n\tvmadday.xyz ACC, $vf2, $vf5y\n\tvmaddaz.xyz ACC, $vf3, $vf5z\n\t"
                 "vmaddw.xyz $vf5, $vf4, $vf0w\n\tvmove.w $vf5, $vf0\n\tsqc2 $vf5, 0(%0)\n\t.set reorder"
                 : : "r"(&r), "r"(p), "r"(view) : "memory");
            keys[i] = r.z;
          }
        } else {
            keys[i] = 0.0f;
        }
    }
    ryj__qsort_effect(nodes, keys, 0, ryj_effect_count - 1);
    ryj_effect_list.head = 0;
    ryj_effect_list.tail = 0;
    for (i = 0; i < ryj_effect_count; i++) {
        Node* p = nodes[i];
        if (ryj_effect_list.tail == 0) {
            ryj_effect_list.tail = p;
            ryj_effect_list.head = p;
            p->next = 0;
        } else {
            ryj_effect_list.tail->next = p;
            p->next = 0;
            ryj_effect_list.tail = p;
        }
    }
    ryj_effect_allocator->vt->free(ryj_effect_allocator, nodes);
    ryj_effect_allocator->vt->free(ryj_effect_allocator, keys);
}
