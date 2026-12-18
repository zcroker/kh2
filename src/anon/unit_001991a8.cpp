/*
 * System overview: game signals and event watches (YS::SIGNAL).
 * What it does in the game: firing a signal opens the shop or a menu for those signals, else
 *   notifies the script, every object and the signal hook; event watches (up to four) fire a signal
 *   when a watched object's HP ratio falls to a limit or its gauge fills; a task polls them;
 *   watches can be added, removed (one or all for an event), moved to another object, and the pool
 *   is reset at start.
 * Globals: D_00350438.
 */
#include "../common/types.h"

// Event watches (0x1991a8-0x199688): up to four pending events, each fired once a watched
// object's HP ratio falls to a limit (type 0) or its gauge fills (type 1). A task polls them.

struct WATCH {
    s32 type;       // 0: hp ratio <= rate, 1: gauge full
    s32 event;      // 4
    s32 arg;        // 8
    u32 obj;        // 12
    f32 rate;       // 16
    WATCH* next;    // 20
};

struct WATCH_POOL {
    WATCH e[4];
    s32 free[4];
    s32 n;
    WATCH_POOL() {
        WATCH_POOL* p = this;
        s32 i;
        for (i = 0; i < 4; i++) p->free[i] = i;
        p->n = 4;
    }
    void reset() {
        for (s32 i = 0; i < 4; i++) free[i] = i;
        n = 4;
    }
    WATCH* alloc() { return &e[free[--n]]; }
};

struct WATCH_LIST {
    WATCH* head;
    WATCH* tail;
    WATCH_LIST() { clear(); }
    void clear() { head = 0; tail = 0; }
    void push_front(WATCH* p) {
        if (head == 0) {
            tail = p;
            head = p;
            p->next = 0;
        } else {
            p->next = head;
            head = p;
        }
    }
    WATCH* next(WATCH* p) {
        if (!p) return head;
        return p->next;
    }
};

static WATCH_POOL s_pool;
static WATCH_LIST s_list;

extern "C" {
extern s32 D_00350438;
void SHOP__StartMenu(s32);
void func_002430b0(s32);
s32 YS__OBJ__SearchBySerial(s32);
void unitscript_signal_callback(s32, s32);
void ys_obj_all_call_slot13(s32, s32);
s32 signal_hook_call(s32, s32);
s32 YS__OBJ__is_exist(u32) asm("_Z17YS__OBJ__is_existjjjj");
void func_00102c18(s32, s32, void*);

void event_watch_cancel(s32 event);
void func_00199280(void);

// Fires game signal `n` with argument `a`: shop signals open the shop menu, a set of
// menu signals open a menu, all others notify the script, every object and the signal
// hook. Returns 1, or the hook's result.
s32 YS__SIGNAL__Call(s32 n, s32 a) {
    s32 r = 1;
    event_watch_cancel(n);
    switch (n) {
    case 19:
    case 102: case 103: case 104: case 105: case 106: case 107: case 108: case 109:
    case 110: case 111: case 112: case 113: case 114: case 115: case 116: case 117:
    case 131: case 132: case 133: case 138:
        SHOP__StartMenu(n);
        break;
    case 22: case 70: case 79: case 87: case 88: case 89: case 98: case 100: case 101:
    case 118: case 129:
        func_002430b0(n);
        break;
    default:
        if ((n == 8 || n == 130) && a != 0) D_00350438 = YS__OBJ__SearchBySerial(a);
        unitscript_signal_callback(n, a);
        ys_obj_all_call_slot13(n, a);
        r = signal_hook_call(n, a);
        break;
    }
    return r;
}

// Runs the pending event watches: when a watched object meets its condition, fires the
// event's signal.
void func_00199280(void) {
    WATCH* e = 0;
    while ((e = s_list.next(e)) != 0) {
        u32 o;
        s32* st;
        switch (e->type) {
        case 1:
            o = e->obj;
            if (!YS__OBJ__is_exist(o)) continue;
            st = *(s32**)(o + 1164);
            if (!st) continue;
            if (st[0] > st[2]) continue;
            break;
        case 0:
            o = e->obj;
            if (!YS__OBJ__is_exist(o)) continue;
            st = *(s32**)(o + 1164);
            if (!st) continue;
            if (!((f32)st[0] / (f32)st[1] <= e->rate)) continue;
            break;
        default:
            continue;
        }
        YS__SIGNAL__Call(e->event, e->arg);
        return;
    }
}

// Takes a watch out of the list and gives its slot back to the pool.
static inline __attribute__((always_inline)) void watch_remove(WATCH* n) {
    WATCH* prev;
    WATCH* h = s_list.head;
    if (n == h) {
        s_list.head = n->next;
        prev = 0;
    } else {
        for (prev = h; prev->next != n; prev = prev->next) ;
        prev->next = n->next;
    }
    WATCH_LIST* l = &s_list;
    if ((n == l->tail)) l->tail = prev;
    n->next = 0;
    s_pool.free[s_pool.n++] = (s32)(n - s_pool.e);
}

// Removes every watch for this event.
void event_watch_cancel(s32 event) {
    WATCH* c;
    WATCH* n;
    for (c = s_list.next(0); c != 0; c = n) {
        n = s_list.next(c);
        if (c->event == event) watch_remove(c);
    }
}

// Event watch: adds a watch that fires an event when the object's HP ratio drops to
// `rate`.
void event_watch_add_hp_ratio(u32 obj, s32 event, s32 arg, f32 rate) {
    WATCH* e = s_pool.alloc();
    e->event = event;
    e->arg = arg;
    e->obj = obj;
    e->rate = rate;
    e->type = 0;
    s_list.push_front(e);
}

// Adds an event watch that fires when an object's gauge gets full.
void event_watch_add_gauge_full(u32 obj, s32 event, s32 arg) {
    WATCH* e = s_pool.alloc();
    e->type = 1;
    e->event = event;
    e->arg = arg;
    e->obj = obj;
    s_list.push_front(e);
}

// Resets the event watch pool and list and starts the watch task.
void YS__SIGNAL__Init(void) {
    s_pool.reset();
    s_list.clear();
    func_00102c18(1, 14500, (void*)func_00199280);
}

// Changes every pending event watch on one object so it watches a new object instead.
void YS__SIGNAL__Replace(u32 a, u32 b) {
    WATCH* e = 0;
    while ((e = s_list.next(e)) != 0) {
        if (e->obj == a) e->obj = b;
    }
}

}
