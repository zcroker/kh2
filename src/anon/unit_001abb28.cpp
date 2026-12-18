/*
 * System overview: message windows (YS::WINDOW family).
 * What it does in the game: the windows that show text: talk windows and speech balloons with a
 * tail, tutorial and system tutorial windows, the yes/no check window, the staff credits window,
 * page turning and the blinking cursor.
 * Main classes: YS::WINDOW (Init, close, destroy, draw), YS::WINDOW_BASE (draw, page_end,
 * set_tail, set_type), YS::WINDOW_TALK, YS::WINDOW_BALLOON (open_window), YS::WINDOW_TUTORIAL,
 * YS::WINDOW_SYSTEM_TUTORIAL, YS::WINDOW_CHECK, YS::WINDOW_CREDIT (update), YS::TURNPAGE (set,
 * exec, get_play_mode), YS::CURSOR (start, set_pos, draw).
 * Connections: YS::MESSAGEDRAW (text layout), YS::FONT, YI::SEQUENCE and YI::WIN_SEQ (window
 * graphics), YS::SELECTOR pause mode.
 */
// YS windows (0x1abad8-0x1ad990): the small window parts (text line, cursor, page arrow, icon,
// position helpers), the window base (YS::WINDOW: ctor C2/C1, dtor D2/D0, on a priority-sorted
// list at 0x1c6ced0), YS::WINDOW_OBJ2D, the menu/tutorial windows built on them, and the list's
// static init. Each matched function keeps the struct view it was matched with (one namespace per
// view); every symbol is bound by asm label. The vtables stay retail data.
#include "../common/types.h"
#include "unit_001abb28_structs.hpp"

struct WList { void* head; void* tail; WList() { tail = 0; head = 0; } };
static WList ys_window_list asm("ys_window_list");  // all windows, sorted by priority (+120), link at +124

namespace c {  // common callees
void func_00239700(void*) asm("func_00239700");
u32 YS__FONT__GetSequence(void) asm("YS__FONT__GetSequence");
u32 func_001ab800(void) asm("func_001ab800");
void YI__SEQUENCE__Init(void*, u32, u32) asm("YI__SEQUENCE__Init");
void YI__SEQUENCE__SetNumber(void*, u32) asm("YI__SEQUENCE__SetNumber");
s32 func_00239d10(void*) asm("func_00239d10");
void YI__SEQUENCE__Control(void*) asm("YI__SEQUENCE__Control");
void YI__SEQUENCE__Draw(void*) asm("YI__SEQUENCE__Draw");
void func_002ba2e8(s32, s32) asm("func_002ba2e8");
}

namespace w24 {
void func_00239700(u32*) asm("func_00239700");
s32 YS__FONT__GetSequence(void) asm("YS__FONT__GetSequence");
s32 func_001ab800(void) asm("func_001ab800");
void YI__SEQUENCE__Init(u32*, s32, s32) asm("YI__SEQUENCE__Init");
// 001abad8 (gap): first copy of the same constructor (C2/C1 twins are byte-identical)
void func_001abad8(u32* p) asm("func_001abad8");
void func_001abad8(u32* p) {
    YsCursor* c = (YsCursor*)p;
    c->state = 0;
    func_00239700((u32*)&c->seq);
    s32 a = YS__FONT__GetSequence();
    s32 b = func_001ab800();
    YI__SEQUENCE__Init((u32*)&c->seq, a, b);
}
}

namespace w24 {
void func_00239700(u32*) asm("func_00239700");
s32 YS__FONT__GetSequence(void) asm("YS__FONT__GetSequence");
s32 func_001ab800(void) asm("func_001ab800");
void YI__SEQUENCE__Init(u32*, s32, s32) asm("YI__SEQUENCE__Init");
// Text cursor constructor: sets up its animation sequence from the font.
void YS__CURSOR__ctor(u32* p) asm("YS__CURSOR__ctor");
void YS__CURSOR__ctor(u32* p) {
    YsCursor* c = (YsCursor*)p;
    c->state = 0;
    func_00239700((u32*)&c->seq);
    s32 a = YS__FONT__GetSequence();
    s32 b = func_001ab800();
    YI__SEQUENCE__Init((u32*)&c->seq, a, b);
}
}

namespace tw1 {
u32 YI__SEQUENCE__SetNumber(u32, u32, u32, u32) asm("YI__SEQUENCE__SetNumber");
// Starts a cursor at its first item.
u32 YS__CURSOR__start(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__CURSOR__start");
u32 YS__CURSOR__start(u32 a0, u32 a1, u32 a2, u32 a3) {
    YsCursor* c = (YsCursor*)a0;
    c->cur = 0;
    c->state = 1;
    return YI__SEQUENCE__SetNumber((u32)&c->seq, 1, a2, a3);
}
}

namespace w1745 {
void YI__SEQUENCE__Control(void*) asm("YI__SEQUENCE__Control");
void YI__SEQUENCE__Draw(void*) asm("YI__SEQUENCE__Draw");
// Draws a cursor sprite at its position.
void YS__CURSOR__draw(YsCursor* a) asm("YS__CURSOR__draw");
void YS__CURSOR__draw(YsCursor* a) {
    YiSequence* s = &a->seq;
    YI__SEQUENCE__Control(s);
    s32 c = a->x;
    s32 d = a->y;
    s->x = c;
    s->y = d;
    YI__SEQUENCE__Draw(s);
}
}

namespace w99 {
struct Pad1abb { u64 d0; u64 trig; };
void func_002ba2e8(s32, s32) asm("func_002ba2e8");
void YI__SEQUENCE__SetNumber(u8*, s32) asm("YI__SEQUENCE__SetNumber");
s32 func_00239d10(u8*) asm("func_00239d10");
void YS__SIGNAL__Call(u32, s32) asm("YS__SIGNAL__Call");
void func_001ac728(u8*) asm("func_001ac728");
// Per-frame update of a message window cursor: moves it with the pad, sets its sequence
// number and signals the choice.
void YS__CURSOR__exec(YsCursor* s, u8* q, Pad1abb* pad) asm("YS__CURSOR__exec");
void YS__CURSOR__exec(YsCursor* s, u8* q, Pad1abb* pad)
{
    switch (s->state) {
    case 1: {
        u64 t = pad->trig;
        if (t & 4) {
            func_002ba2e8(2, 0);
            YI__SEQUENCE__SetNumber((u8*)&s->seq, 0);
            s->state = 2;
        } else if ((t & 0x10) && s->cur > 0) {
            func_002ba2e8(1, 0);
            s->cur--;
        } else if ((t & 0x20) && s->cur + 1 < ((YsWindow*)q)->msg.choice_count) {
            func_002ba2e8(1, 0);
            s->cur++;
        }
        break;
    }
    case 2:
        if (!func_00239d10((u8*)&s->seq)) {
            YS__SIGNAL__Call(s->field_8, 0);
            func_001ac728(q);
            s->state = 0;
        }
        break;
    }
}
}

namespace gap1 {
// The part is on.
s32 func_001abd00(YsCursor* p) asm("func_001abd00");
s32 func_001abd00(YsCursor* p) { return (u32)p->state != 0; }
}

namespace taq1 {
// Sets a cursor's position if it is on the given item.
void YS__CURSOR__set_pos(YsCursor* p, u32 id, u32 a, u32 b, u32 c) asm("_Z19YS__CURSOR__set_posjjjj");
void YS__CURSOR__set_pos(YsCursor* p, u32 id, u32 a, u32 b, u32 c) {
    if ((u32)p->cur == id) {
        p->field_8 = a;
        p->x = b;
        p->y = c;
    }
}
}

namespace w49 {
void func_00239700(u8*) asm("func_00239700");
void YS__CURSOR__ctor(u8*) asm("YS__CURSOR__ctor");
u32 YS__FONT__GetSequence(void) asm("YS__FONT__GetSequence");
u32 func_001ab800(void) asm("func_001ab800");
void YI__SEQUENCE__Init(u8*, u32, u32) asm("YI__SEQUENCE__Init");
// Page turn icon constructor: sets up its sequence and cursor.
void YS__TURNPAGE__ctor_base(YsTurnPage* p) asm("YS__TURNPAGE__ctor_base");
void YS__TURNPAGE__ctor_base(YsTurnPage* p) {
    YsTurnPage* t = p;
    t->mode = 0;
    func_00239700((u8*)&t->seq);
    YS__CURSOR__ctor((u8*)&t->cursor);
    u32 a = YS__FONT__GetSequence();
    YI__SEQUENCE__Init((u8*)&t->seq, a, func_001ab800());
}
// Page turn icon constructor: sets up its sequence and cursor.
void YS__TURNPAGE__ctor(u8* p) asm("YS__TURNPAGE__ctor");
void YS__TURNPAGE__ctor(u8* p) {
    YsTurnPage* t = (YsTurnPage*)p;
    t->mode = 0;
    func_00239700((u8*)&t->seq);
    YS__CURSOR__ctor((u8*)&t->cursor);
    u32 x = YS__FONT__GetSequence();
    YI__SEQUENCE__Init((u8*)&t->seq, x, func_001ab800());
}
}

namespace w32 {
void YI__SEQUENCE__SetNumber(s32*, s32) asm("YI__SEQUENCE__SetNumber");
void YS__CURSOR__start(u8*, s32) asm("YS__CURSOR__start");
// Sets the page turn icon mode: none, page arrow or blinking cursor.
void YS__TURNPAGE__set(YsTurnPage* p, s32 t) asm("YS__TURNPAGE__set");
void YS__TURNPAGE__set(YsTurnPage* p, s32 t) {
    p->mode = t;
    switch (t) {
    case 0: break;
    case 1: YI__SEQUENCE__SetNumber((s32*)&p->seq, 65); break;
    case 2: YS__CURSOR__start((u8*)&p->cursor, 65); break;
    }
}
}

namespace taq2 {
void YI__SEQUENCE__SetNumber(u32, u32) asm("YI__SEQUENCE__SetNumber");
// Page turn mark: sets its animation when in mode 1.
void func_001abe48(YsTurnPage* a0) asm("_Z16ctarget_001abe48jjjj");
void func_001abe48(YsTurnPage* a0) {
    if ((u32)a0->mode == 1u) {
        YI__SEQUENCE__SetNumber((u32)&a0->seq, 66);
    }
}
}

namespace w63 {
void func_002ba2e8(s32, s32) asm("func_002ba2e8");
void func_001ac728(u32) asm("func_001ac728");
void YS__CURSOR__exec(u8*) asm("YS__CURSOR__exec");
// Page turn handler: in mode 1 a confirm button press turns the page with a sound; in
// mode 2 it runs the cursor.
void YS__TURNPAGE__exec(YsTurnPage* a0, u32 a1, YsPadState* a2) asm("YS__TURNPAGE__exec");
void YS__TURNPAGE__exec(YsTurnPage* a0, u32 a1, YsPadState* a2) {
    switch (a0->mode) {
    case 0:
        break;
    case 1:
        if (a2->trig & 0x40c) {
            func_002ba2e8(24, 0);
            func_001ac728(a1);
        }
        break;
    case 2:
        YS__CURSOR__exec((u8*)&a0->cursor);
        break;
    }
}
}

namespace w19 {
u8 func_00239d10(void*) asm("func_00239d10");
u32 YS__TURNPAGE__get_play_mode(YsTurnPage* p) asm("YS__TURNPAGE__get_play_mode");
u32 YS__TURNPAGE__get_play_mode(YsTurnPage* p) {
    if (p->mode == 1) return func_00239d10(&p->seq);
    return 0;
}
}

namespace wcx1 {
void YI__SEQUENCE__Control(u8*) asm("YI__SEQUENCE__Control");
void YI__SEQUENCE__Draw(u8*) asm("YI__SEQUENCE__Draw");
void YS__CURSOR__draw(u8*, u32, u32) asm("YS__CURSOR__draw");
// Draws the page-turn marker of a message window at `a`,`b`: mode 1 an animated
// sequence, mode 2 a cursor, mode 0 nothing.
void YS__TURNPAGE__draw(YsTurnPage* p, u32 a, u32 b) asm("YS__TURNPAGE__draw");
void YS__TURNPAGE__draw(YsTurnPage* p, u32 a, u32 b)
{
    YiSequence* q = &p->seq;
    switch (p->mode) {
    case 0:
        break;
    case 1:
        YI__SEQUENCE__Control((u8*)q);
        q->x = a;
        q->y = b;
        YI__SEQUENCE__Draw((u8*)q);
        break;
    case 2:
        YS__CURSOR__draw((u8*)&p->cursor, a, b);
        break;
    }
}
}

namespace w25 {
void func_00239700(void*) asm("func_00239700");
u32 YS__FONT__GetSequence(void) asm("YS__FONT__GetSequence");
u32 func_001ab800(void) asm("func_001ab800");
void YI__SEQUENCE__Init(void*, u32, u32) asm("YI__SEQUENCE__Init");
// Speech balloon tail constructor (base variant): sets it hidden and binds its sequence to the font image.
void ys_window_tail_ctor_base(YsWinTail* o) asm("ys_window_tail_ctor_base");
void ys_window_tail_ctor_base(YsWinTail* o) {
    o->on = 0;
    func_00239700(&o->seq);
    u32 x = YS__FONT__GetSequence();
    u32 y = func_001ab800();
    YI__SEQUENCE__Init(&o->seq, x, y);
}
}

namespace w26 {
void func_00239700(void*) asm("func_00239700");
void* YS__FONT__GetSequence(void) asm("YS__FONT__GetSequence");
void* font_get_image(void) asm("_ZN2YS4FONT8GetImageEv");
void YI__SEQUENCE__Init(void*, void*, void*) asm("YI__SEQUENCE__Init");
// Speech balloon tail constructor: sets it hidden and binds its animation sequence to the font image.
void ys_window_tail_ctor(u8* p) asm("ys_window_tail_ctor");
void ys_window_tail_ctor(u8* p) {
    YsWinTail* t = (YsWinTail*)p;
    t->on = 0;
    func_00239700(&t->seq);
    void* a = YS__FONT__GetSequence();
    YI__SEQUENCE__Init(&t->seq, a, font_get_image());
}
}

namespace w33 {
void YI__SEQUENCE__SetNumber(u8*, u32) asm("YI__SEQUENCE__SetNumber");
// Window tail: sets which side and kind of speech balloon tail to show and picks its
// sequence number.
void YS__WINDOW_BASE__set_tail(u32 a, u32 b, u32 c, u32 d) asm("_Z25YS__WINDOW_BASE__set_tailjjjj");
void YS__WINDOW_BASE__set_tail(u32 a, u32 b, u32 c, u32 d) {
    YsWinTail* p = (YsWinTail*)a;
    p->on = b;
    p->field_1 = c;
    p->mode = d;
    if (!b) return;
    u32 n = (b * 4 + c) * 2;
    n = (s32)d >= 4 ? n + 33 : n + 37;
    YI__SEQUENCE__SetNumber((u8*)&p->seq, n);
}
}

namespace taq3 {
void YI__SEQUENCE__SetNumber(u32, u32) asm("YI__SEQUENCE__SetNumber");
// Speech balloon tail: steps its animation to the next picture while shown.
void ys_window_tail_next_frame(u8* winTail) asm("ys_window_tail_next_frame");
void ys_window_tail_next_frame(u8* winTail) {
    YiSequence* p = &((YsWinTail*)winTail)->seq;
    if (((YsWinTail*)winTail)->on != 0u) {
        YI__SEQUENCE__SetNumber((u32)p, p->number + 1u);
    }
}
}

namespace w89 {
struct W108 { u8 on; u8 b1; u8 mode : 8; };
extern f32 ys_window_tail_x_ratios[4] asm("ys_window_tail_x_ratios");
void YI__SEQUENCE__Control(u8*) asm("YI__SEQUENCE__Control");
void YI__SEQUENCE__Draw(u8*) asm("YI__SEQUENCE__Draw");
// Positions a child widget relative to (x, y) using the alignment mode.
void ys_window_tail_draw(W108* o, s32 x, s32 y, s32 w, s32 h) asm("ys_window_tail_draw");
void ys_window_tail_draw(W108* o, s32 x, s32 y, s32 w, s32 h) {
    if (!o->on) return;
    if (o->mode < 4) y -= h / 2;
    else y += h / 2;
    x += (s32)(w * ys_window_tail_x_ratios[o->mode & 3]);
    YiSequence* p = &((YsWinTail*)o)->seq;
    YI__SEQUENCE__Control((u8*)p);
    p->x = x;
    p->y = y;
    YI__SEQUENCE__Draw((u8*)p);
}
}

namespace w20 {
s32 func_00239d10(u8*) asm("func_00239d10");
u32 ys_window_tail_is_playing(YsWinTail* p) asm("ys_window_tail_is_playing");
u32 ys_window_tail_is_playing(YsWinTail* p) {
    if (!p->on) return 0;
    return func_00239d10((u8*)&p->seq) != 0;
}
}

namespace w27 {
void func_00239700(void*) asm("func_00239700");
u32 YS__FONT__GetSequence(void) asm("YS__FONT__GetSequence");
u32 func_001ab800(void) asm("func_001ab800");
void YI__SEQUENCE__Init(void*, u32, u32) asm("YI__SEQUENCE__Init");
// Tutorial window part constructor (base variant): sets it hidden and binds its sequence to the font image.
void ys_window_tutorial_part_ctor_base(YsWinTutorialPart* p) asm("ys_window_tutorial_part_ctor_base");
void ys_window_tutorial_part_ctor_base(YsWinTutorialPart* p) {
    p->on = 0;
    func_00239700(&p->seq);
    u32 a = YS__FONT__GetSequence();
    u32 b = func_001ab800();
    YI__SEQUENCE__Init(&p->seq, a, b);
}
}

namespace w28 {
void func_00239700(u8*) asm("func_00239700");
u32 YS__FONT__GetSequence(void) asm("YS__FONT__GetSequence");
u32 func_001ab800(void) asm("func_001ab800");
void YI__SEQUENCE__Init(u8*, u32, u32) asm("YI__SEQUENCE__Init");
// Tutorial window part constructor: sets it hidden and binds its animation sequence to the font image.
void ys_window_tutorial_part_ctor(u8* p) asm("ys_window_tutorial_part_ctor");
void ys_window_tutorial_part_ctor(u8* p) {
    YsWinTutorialPart* t = (YsWinTutorialPart*)p;
    t->on = 0;
    func_00239700((u8*)&t->seq);
    u32 a = YS__FONT__GetSequence();
    YI__SEQUENCE__Init((u8*)&t->seq, a, func_001ab800());
}
}

namespace w44a {
void YI__SEQUENCE__SetNumber(u32*, u32) asm("YI__SEQUENCE__SetNumber");
// Sets a tutorial window part: its picture number, shown flag and position.
void ys_window_tutorial_part_set(u32 a, u32 b, u32 c, u32 d) asm("_Z27ys_window_tutorial_part_setjjjj");
void ys_window_tutorial_part_set(u32 a, u32 b, u32 c, u32 d) {
    YsWinTutorialPart* t = (YsWinTutorialPart*)a;
    if (b) YI__SEQUENCE__SetNumber((u32*)&t->seq, b + 1);
    t->on = b;
    t->x = c;
    t->y = d;
}
}

namespace w48 {
void YI__SEQUENCE__Control(u8*) asm("YI__SEQUENCE__Control");
void YI__SEQUENCE__Draw(u8*) asm("YI__SEQUENCE__Draw");
// Draws one part of a tutorial window: steps its sequence animation and draws it at the
// part's position.
void ys_window_tutorial_part_draw(YsWinTutorialPart* o) asm("ys_window_tutorial_part_draw");
void ys_window_tutorial_part_draw(YsWinTutorialPart* o) {
    if (o->on == 0) return;
    YiSequence* s = &o->seq;
    YI__SEQUENCE__Control((u8*)s);
    u32 a = o->x;
    u32 b = o->y;
    s->x = a;
    s->y = b;
    YI__SEQUENCE__Draw((u8*)s);
}
}

// ---- YS::WINDOW base: ctor C2 0x1ac378 (list insert inlined), C1 0x1ac4c0 (calls the list's
// out-of-line insert 0x31fdb0), dtor D2 0x1ac5b8 (unlink inlined), D1 0x1ac630, D0 0x1ac660.
namespace w1879 {
struct Node { void* vt; s32 f4; s32 f8; u8 sub[0x58]; s32 f64; s32 pad68; s32 f6c; s32 f70; s32 f74; s32 f78; Node* next; s32 f80; };
struct List { Node* head; Node* tail; };
extern u8 ys_window_vtable[] asm("ys_window_vtable");
extern List ys_window_list asm("ys_window_list");
s32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
void YS__MESSAGEDRAW__MESSAGEDRAW(void*, s32, s32, s32, s32) asm("YS__MESSAGEDRAW__MESSAGEDRAW");
s32 func_001a9808(s32, s32) asm("func_001a9808");
void slist_insert_after(List*, Node*, Node*) asm("slist_insert_after");
static inline Node* nextOf(Node* p) { return p ? p->next : ys_window_list.head; }
// Constructor of a message window: sets up its message drawer, the message text, the
// priority and its place in the window list.
void YS__WINDOW__WINDOW(Node* self, s32 a1, s32 a2, s32 a3, s32 pri, s32 b4, s32 b8) asm("YS__WINDOW__WINDOW");
void YS__WINDOW__WINDOW(Node* self, s32 a1, s32 a2, s32 a3, s32 pri, s32 b4, s32 b8) {
    self->f4 = b4;
    self->f8 = b8;
    self->vt = ys_window_vtable;
    YS__MESSAGEDRAW__MESSAGEDRAW(self->sub, a1, YS__MESSAGE__Get(a3), 0, 0);
    self->f6c = func_001a9808(a2, -1);
    self->f64 = 3;
    self->f80 = a3;
    self->f70 = 0;
    self->f74 = 0;
    self->f78 = pri;
    Node* p = 0;
    Node* prev = 0;
    for (; (p = nextOf(p)) != 0; prev = p) {
        if (pri < p->f78) break;
    }
    if (prev == 0) {
        if (ys_window_list.head == 0) {
            ys_window_list.tail = self;
            ys_window_list.head = self;
            self->next = 0;
        } else {
            self->next = ys_window_list.head;
            ys_window_list.head = self;
        }
    } else if (prev == ys_window_list.tail) {
        prev->next = self;
        self->next = 0;
        ys_window_list.tail = self;
    } else {
        self->next = prev->next;
        prev->next = self;
    }
}
// Window constructor: sets the window vtable, creates its message drawer with message
// `a3`, sets its frame and priority, and inserts it into the window list ordered by
// priority.
void func_001ac4c0(Node* self, s32 a1, s32 a2, s32 a3, s32 pri, s32 b4, s32 b8) asm("func_001ac4c0");
void func_001ac4c0(Node* self, s32 a1, s32 a2, s32 a3, s32 pri, s32 b4, s32 b8) {
    self->f4 = b4;
    self->f8 = b8;
    self->vt = ys_window_vtable;
    YS__MESSAGEDRAW__MESSAGEDRAW(self->sub, a1, YS__MESSAGE__Get(a3), 0, 0);
    self->f6c = func_001a9808(a2, -1);
    self->f64 = 3;
    self->f80 = a3;
    self->f70 = 0;
    self->f74 = 0;
    self->f78 = pri;
    Node* p = 0;
    Node* prev = 0;
    for (; (p = nextOf(p)) != 0; prev = p) {
        if (pri < p->f78) break;
    }
    slist_insert_after(&ys_window_list, prev, self);
}
}

namespace w1521 {
struct W1521Node { void* vt; u8 pad[0x78]; W1521Node* next; };
struct W1521NodeList { W1521Node* first; W1521Node* cur; };
extern W1521NodeList ys_window_list asm("ys_window_list");
extern u8 ys_window_vtable asm("ys_window_vtable");
// Base window destructor: unlinks the window from the window list (fixing the current
// pointer) and resets its vtable.
void YS__WINDOW__dtor_base(W1521Node* p) asm("YS__WINDOW__dtor_base");
void YS__WINDOW__dtor_base(W1521Node* p) {
    W1521Node* prev;
    p->vt = &ys_window_vtable;
    if (p == ys_window_list.first) {
        prev = 0;
        ys_window_list.first = p->next;
    } else {
        W1521Node* q; W1521Node* n;
        prev = ys_window_list.first;
        q = prev->next;
        if (q != p) {
            do { n = q->next; prev = q; q = n; } while (n != p);
        }
        prev->next = p->next;
    }
    if (p == ys_window_list.cur) ys_window_list.cur = prev;
    p->next = 0;
}
}

// shared by the functions below (was copied into each namespace)
struct NoTail;
struct NoTail { ~NoTail() {} };

namespace w17 {
extern u32 ys_window_vtable asm("ys_window_vtable");
extern u8 ys_window_list asm("ys_window_list");
void list_unlink_off124(void*, void*) asm("list_unlink_off124");
void func_00105110(void*) asm("_ZN4AREA4FreeEPv");
// Window destructor: removes it from the window list.
void func_001ac630(void** p) asm("func_001ac630");
void func_001ac630(void** p) {
    NoTail keep_frame;
    *p = &ys_window_vtable;
    list_unlink_off124(&ys_window_list, p);
}
// Window destructor: removes it from the window list and frees it.
void YS__WINDOW__dtor(void** p) asm("YS__WINDOW__dtor");
void YS__WINDOW__dtor(void** p) {
    *p = &ys_window_vtable;
    list_unlink_off124(&ys_window_list, p);
    func_00105110(p);
}
}

namespace ta80 {
typedef void (*VF)(u32, u32, u32, u32);
// Destroys a window through its delete method, if it exists.
void YS__WINDOW__destroy(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__WINDOW__destroy");
void YS__WINDOW__destroy(u32 a0, u32 a1, u32 a2, u32 a3) {
    if (a0 != 0u) {
        (*(VF*)(*(u32*)a0 + 8))(a0, a1, a2, a3);
    }
}
}

namespace tw2 {
u32 YS__MESSAGEDRAW__draw(u32, u32, u32, u32) asm("YS__MESSAGEDRAW__draw");
u32 YS__WINDOW__draw(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__WINDOW__draw");
u32 YS__WINDOW__draw(u32 a0, u32 a1, u32 a2, u32 a3) {
    YsWindow* w = (YsWindow*)a0;
    return YS__MESSAGEDRAW__draw((u32)&w->msg, w->x, w->y, *w->field_6c);
}
}

namespace w11 {
void YS__SIGNAL__Call(s32, u32) asm("YS__SIGNAL__Call");
void YS__WINDOW__close(YsWindow* p) asm("YS__WINDOW__close");
void YS__WINDOW__close(YsWindow* p) {
    p->state = 4;
    YS__SIGNAL__Call(34, p->id);
}
}

namespace taq4 {
u32 messagedraw_try_next_page(u32) asm("messagedraw_try_next_page");
// YS::MESSAGEDRAW::next_page
void func_001ac728(u32 a0) asm("func_001ac728");
void func_001ac728(u32 a0) {
    u32* p = (u32*)a0;
    if (messagedraw_try_next_page((u32)&((YsWindow*)p)->msg) != 0u) {
        ((YsWindow*)p)->state = 1;
        return;
    }
    ((void (*)(u32))(*(u32*)p[0]))(a0);
}
}

namespace w1 {
void YS__WINDOW__Init(void) asm("YS__WINDOW__Init");
void YS__WINDOW__Init(void) {
    ys_window_list.tail = 0;
    ys_window_list.head = 0;
}
}

// ---- YS::WINDOW_OBJ2D ctor C2 0x1ac790 / C1 0x1ac7c8
namespace obj2d {
u32 func_001391c8(u32, u32, u32, u32) asm("func_001391c8");
extern u8 ys_window_obj2d_vtable asm("ys_window_obj2d_vtable");
// Window 2D object constructor (second copy): binds it to its window, sets its vtable and builds the 2D part.
u32 func_001ac790(u32 a0, u32 window, u32 a2, u32 a3) asm("func_001ac790");
u32 func_001ac790(u32 a0, u32 window, u32 a2, u32 a3) {
    YsWindowObj2d* o = (YsWindowObj2d*)a0;
    o->window = (YsWindow*)window;
    o->field_c = 0;
    o->vt = &ys_window_obj2d_vtable;
    return func_001391c8(a0, (u32)((YsWindow*)window)->priority + 25000u, 0, a3);
}
// Window 2D object constructor: binds it to its window, sets its vtable and builds the 2D object part.
u32 func_001ac7c8(u32 a0, u32 window, u32 a2, u32 a3) asm("_ZN2YS12WINDOW_OBJ2DC1EPNS_6WINDOWE");
u32 func_001ac7c8(u32 a0, u32 window, u32 a2, u32 a3) {
    YsWindowObj2d* o = (YsWindowObj2d*)a0;
    o->window = (YsWindow*)window;
    o->field_c = 0;
    o->vt = &ys_window_obj2d_vtable;
    return func_001391c8(a0, (u32)((YsWindow*)window)->priority + 25000u, 0, a3);
}
// Run the window's step, then its own step once the window reached state 7.
struct W;
struct WVt { void* f[5]; void (*step)(W*); };
struct W { WVt* vt; u8 pad[108]; s32 state; };
struct O { WVt* vt; u8 pad[20]; W* win; };
// Window step: runs the inner window, then this window's step once it is done (state 7).
void func_001ac800(O* o) asm("func_001ac800");
void func_001ac800(O* o) {
    o->win->vt->step(o->win);
    bool done = o->win->state == 7;
    if (done) o->vt->step((W*)o);
}
}

namespace w34 {
void YS__WINDOW__WINDOW(u8*, u32, u32, u32, u32, u32, u32) asm("YS__WINDOW__WINDOW");
void YS__MESSAGEDRAW__set_window(u8*, u8*) asm("YS__MESSAGEDRAW__set_window");
extern u8 ys_window_credit_vtable[] asm("ys_window_credit_vtable");
// Sets up the credits window and links its message drawer to it.
void YS__WINDOW_CREDIT__ctor_base(YsWindow* p, u32 a) asm("YS__WINDOW_CREDIT__ctor_base");
void YS__WINDOW_CREDIT__ctor_base(YsWindow* p, u32 a) {
    YS__WINDOW__WINDOW((u8*)p, 4, 3, a, 0, 256, 365);
    p->draw_mode = 4;
    p->vt = ys_window_credit_vtable;
    YS__MESSAGEDRAW__set_window((u8*)&p->msg, (u8*)p);
}
}

namespace w35 {
void YS__WINDOW__WINDOW(void*, u32, u32, u32, u32, u32, u32) asm("YS__WINDOW__WINDOW");
void YS__MESSAGEDRAW__set_window(void*, void*) asm("YS__MESSAGEDRAW__set_window");
extern u8 ys_window_credit_vtable[] asm("ys_window_credit_vtable");
// Credits window constructor: builds the window and sets its draw mode and vtable.
void YS__WINDOW_CREDIT__WINDOW_CREDIT(YsWindow* p, u32 a1) asm("YS__WINDOW_CREDIT__WINDOW_CREDIT");
void YS__WINDOW_CREDIT__WINDOW_CREDIT(YsWindow* p, u32 a1) {
    YS__WINDOW__WINDOW(p, 4, 3, a1, 0, 256, 365);
    p->draw_mode = 4;
    p->vt = ys_window_credit_vtable;
    YS__MESSAGEDRAW__set_window(&p->msg, p);
}
}

namespace a80 {
void func_001ac728(u32) asm("func_001ac728");
// Credits message window update: state 0 opens it, state 1 waits for the message flag
// and then advances it, state 4 closes it (state 7).
void YS__WINDOW_CREDIT__update(YsWindow* a0) asm("YS__WINDOW_CREDIT__update");
void YS__WINDOW_CREDIT__update(YsWindow* a0) {
    s32 state = a0->state;
    if (state == 1) goto L_state1;
    if (state < 2) {
        if (state == 0) {
            a0->state = 1;
        }
        return;
    }
    if (state == 4) {
        a0->state = 7;
    }
    return;

L_state1:
    u32 flags = a0->msg.flags;
    flags = flags & 1;
    flags = (u8)flags;
    if (flags == 0) {
        return;
    }
    func_001ac728((u32)a0);
}
}

namespace w96 {
void YS__WINDOW__WINDOW(u32, u32, u32, u32, u32, u32, u32) asm("YS__WINDOW__WINDOW");
void YI__SEQUENCE__SEQUENCE_base(u32) asm("YI__SEQUENCE__SEQUENCE_base");
void YS__TURNPAGE__ctor(u32) asm("YS__TURNPAGE__ctor");
void ys_window_tail_ctor(u32) asm("ys_window_tail_ctor");
void func_00239700(u32) asm("func_00239700");
u32 YS__FONT__GetSequence(void) asm("YS__FONT__GetSequence");
u32 func_001ab800(void) asm("func_001ab800");
void YI__SEQUENCE__Init(u32, u32, u32) asm("YI__SEQUENCE__Init");
void YI__SEQUENCE__SetNumber(u32, u32) asm("YI__SEQUENCE__SetNumber");
void YS__MESSAGEDRAW__set_window(u32, u32) asm("YS__MESSAGEDRAW__set_window");
extern u8 ys_window_base_vtable[] asm("ys_window_base_vtable");
extern u8 yi_win_seq_vtable[] asm("yi_win_seq_vtable");
struct Rgb_w96 { u8 c[3]; };
extern Rgb_w96 ys_window_kind_colour_table[] asm("ys_window_kind_colour_table");
// Constructor: base init, vtables, four child panels, colour from a kind table.
void YS__WINDOW_BASE__ctor_base(u32 self, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 kind) asm("YS__WINDOW_BASE__ctor_base");
void YS__WINDOW_BASE__ctor_base(u32 self, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 kind) {
    u32 p;
    YsWindowBase* w = (YsWindowBase*)self;
    YS__WINDOW__WINDOW(self, a1, a2, a3, a4, a5, a6);
    w->win.vt = ys_window_base_vtable;
    YI__SEQUENCE__SEQUENCE_base((u32)&w->frame);
    w->kind = kind;
    w->frame.vt = yi_win_seq_vtable;
    YS__TURNPAGE__ctor((u32)&w->turnpage);
    w->child = 0;
    ys_window_tail_ctor((u32)&w->tail);
    p = (u32)w->anime;
    for (s32 k = 3; k != -1; k--) {
        func_00239700(p);
        p += sizeof(YiSequence);
    }
    w->anime_count = 0;
    {
        u32 a = YS__FONT__GetSequence();
        YI__SEQUENCE__Init((u32)&w->frame, a, func_001ab800());
    }
    YI__SEQUENCE__SetNumber((u32)&w->frame, ys_window_kind_colour_table[(u32)w->kind].c[0]);
    for (s32 i = 0; i < 4; i++) {
        u32 a = YS__FONT__GetSequence();
        YI__SEQUENCE__Init((u32)&w->anime[i], a, func_001ab800());
    }
    YS__MESSAGEDRAW__set_window((u32)&w->win.msg, self);
}
}

namespace w97 {
void YS__WINDOW__WINDOW(u8*, u32, u32, u32, s32, u32, u32) asm("YS__WINDOW__WINDOW");
void YI__SEQUENCE__SEQUENCE_base(u8*) asm("YI__SEQUENCE__SEQUENCE_base");
void YS__TURNPAGE__ctor(u8*) asm("YS__TURNPAGE__ctor");
void ys_window_tail_ctor(u8*) asm("ys_window_tail_ctor");
void func_00239700(u8*) asm("func_00239700");
u32 YS__FONT__GetSequence(void) asm("YS__FONT__GetSequence");
u32 func_001ab800(void) asm("func_001ab800");
void YI__SEQUENCE__Init(u8*, u32, u32) asm("YI__SEQUENCE__Init");
void YI__SEQUENCE__SetNumber(u8*, u8) asm("YI__SEQUENCE__SetNumber");
void YS__MESSAGEDRAW__set_window(u8*, u8*) asm("YS__MESSAGEDRAW__set_window");
extern u8 ys_window_base_vtable[] asm("ys_window_base_vtable");
extern u8 yi_win_seq_vtable[] asm("yi_win_seq_vtable");
extern u8 ys_window_kind_colour_table[][3] asm("ys_window_kind_colour_table");
// Constructor of a message window: builds the window, its sequences, the page-turn mark
// and tail, and the font sequence for `kind`.
void YS__WINDOW_BASE__WINDOW_BASE(u8* p, u32 a1, u32 a2, u32 a3, s32 a4, u32 a5, u32 a6, u32 kind) asm("YS__WINDOW_BASE__WINDOW_BASE");
void YS__WINDOW_BASE__WINDOW_BASE(YsWindowBase* p, u32 a1, u32 a2, u32 a3, s32 a4, u32 a5, u32 a6, u32 kind) {
    YS__WINDOW__WINDOW((u8*)p, a1, a2, a3, a4, a5, a6);
    p->win.vt = ys_window_base_vtable;
    YI__SEQUENCE__SEQUENCE_base((u8*)&p->frame);
    p->kind = kind;
    p->frame.vt = yi_win_seq_vtable;
    YS__TURNPAGE__ctor((u8*)&p->turnpage);
    p->child = 0;
    ys_window_tail_ctor((u8*)&p->tail);
    {
        u8* e = (u8*)p->anime;
        s32 i = 3;
        do { func_00239700(e); i--; e += sizeof(YiSequence); } while (i != -1);
    }
    p->anime_count = 0;
    {
        u32 x = YS__FONT__GetSequence();
        YI__SEQUENCE__Init((u8*)&p->frame, x, func_001ab800());
    }
    YI__SEQUENCE__SetNumber((u8*)&p->frame, ys_window_kind_colour_table[(u32)p->kind][0]);
    for (s32 i = 0; i < 4; i++) {
        u32 x = YS__FONT__GetSequence();
        YI__SEQUENCE__Init((u8*)&p->anime[i], x, func_001ab800());
    }
    YS__MESSAGEDRAW__set_window((u8*)&p->win.msg, (u8*)p);
}
}

namespace perm {
struct Sub;
struct SubVt { u8 pad[32]; void (*fn)(Sub*); };
struct Sub { SubVt* vt; u8 pad[108]; s32 state; };
struct Ent3 { u8 b0; u8 b1; u8 b2; };
struct Sub12 { u32 bit : 1; u8 pad[28]; s32 f32; };
struct T {
    u8 pad0[12];
    Sub12 s12;
    u8 pad1[(112 - 12) - (sizeof(Sub12))];
    s32 state;
    u8 pad2[132 - 116];
    u8 s132[476 - 132];
    s32 f476;
    u8 s480[1192 - 480];
    Sub* f1192;
    u8 s1196[4];
};
extern Ent3 ys_window_kind_colour_table[] asm("ys_window_kind_colour_table");
s32 func_00167f18(s32) asm("func_00167f18");
s32 func_00239d10(void*) asm("func_00239d10");
void YI__SEQUENCE__SetNumber(void*, u32) asm("YI__SEQUENCE__SetNumber");
void YS__MESSAGEDRAW__check_open_window(void*) asm("YS__MESSAGEDRAW__check_open_window");
void YS__TURNPAGE__set(void*, s32) asm("YS__TURNPAGE__set");
void YS__TURNPAGE__exec(void*, T*, s32) asm("YS__TURNPAGE__exec");
void func_001ac728(T*) asm("func_001ac728");
void ys_window_tail_next_frame(void*) asm("ys_window_tail_next_frame");
s32 ys_window_tail_is_playing(void*) asm("ys_window_tail_is_playing");
inline static u8 isEnd(Sub* s) { return s->state == 3; }
// Per-frame update of a message window: checks whether it is open, sets the page number,
// runs the page turn and the balloon tail animation.
void YS__WINDOW_BASE__update(T* t) asm("YS__WINDOW_BASE__update");
void YS__WINDOW_BASE__update(T* t)
{
    s32 r = func_00167f18(0);
    int new_var;
    switch (t->state)
    {
    case 0:
        if (func_00239d10(t->s132)) return;
        YI__SEQUENCE__SetNumber(t->s132, ys_window_kind_colour_table[t->f476].b1);
        t->state = 1;
        break;
    case 1:
    {
        Sub12* q = &t->s12;
        if (!((u8)q->bit)) return;
        YS__MESSAGEDRAW__check_open_window(q);
        if (t->f1192) YS__TURNPAGE__set(t->s480, 0);
        else if (q->f32 > 0) YS__TURNPAGE__set(t->s480, 2);
        else YS__TURNPAGE__set(t->s480, 1);
        t->state = 2;
        break;
    }
    case 2:
    {
        Sub* s = t->f1192;
        new_var = 0 == s;
        if (new_var) {
            YS__TURNPAGE__exec(t->s480, t, r);
            return;
        }
        if (isEnd(s)) {
            s->vt->fn(s);
            func_001ac728(t);
        }
        return;
    }
    case 3:
        return;
    case 4:
        ys_window_tail_next_frame(t->s1196);
        t->state = 5;
        break;
    case 5:
        if (ys_window_tail_is_playing(t->s1196)) return;
        YI__SEQUENCE__SetNumber(t->s132, ys_window_kind_colour_table[t->f476].b2);
        t->state = 6;
        break;
    case 6:
        if (func_00239d10(t->s132)) return;
        t->state = 7;
        break;
    }
}
}

namespace flex {
u32 func_001abe48(u32, u32, u32, u32) asm("_Z16ctarget_001abe48jjjj");
// Window page end: starts turning the page and sets the window to state 3.
u32 YS__WINDOW_BASE__page_end(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__WINDOW_BASE__page_end");
u32 YS__WINDOW_BASE__page_end(u32 a0, u32 a1, u32 a2, u32 a3) {
    YsWindowBase* w = (YsWindowBase*)a0;
    u32 r = func_001abe48((u32)&w->turnpage, a1, a2, a3);
    w->win.state = 3;
    return r;
}
}

namespace tiny {
union BD_VALUE { s32 i; f32 f; void* p; u32 u; };
void YS__WINDOW__close(BD_VALUE*) asm("YS__WINDOW__close");
void YS__WINDOW_BASE__close(BD_VALUE* bd) asm("YS__WINDOW_BASE__close");
void YS__WINDOW_BASE__close(BD_VALUE* bd) { YS__WINDOW__close(bd); }
}

namespace wcx2 {
u32 func_001ab800(void) asm("func_001ab800");
void to_236830(u32) asm("to_236830");
void YI__IMAGE__ResetGS(void) asm("YI__IMAGE__ResetGS");
void YI__WIN_SEQ__SetSize(u8*, u32, u32) asm("YI__WIN_SEQ__SetSize");
void YI__SEQUENCE__Control(u8*) asm("YI__SEQUENCE__Control");
void YI__SEQUENCE__Draw(u8*) asm("YI__SEQUENCE__Draw");
void ys_window_tail_draw(u8*, u32, u32, u32, u32) asm("ys_window_tail_draw");
void YS__WINDOW__draw(YsWindowBase*) asm("YS__WINDOW__draw");
void YS__TURNPAGE__draw(u8*, u32, u32) asm("YS__TURNPAGE__draw");
void YI__SEQUENCE__SetNumber(u8*, s32) asm("YI__SEQUENCE__SetNumber");
// Draws a message window: its frame, tail, page-turn mark and animation.
void YS__WINDOW_BASE___draw(YsWindowBase* o, u32 a, u32 b, u32 c, u32 d, u32 e) asm("YS__WINDOW_BASE___draw");
void YS__WINDOW_BASE___draw(YsWindowBase* o, u32 a, u32 b, u32 c, u32 d, u32 e)
{
    to_236830(func_001ab800());
    if (!e) e = o->win.width;
    YiSequence* s = &o->frame;
    YI__WIN_SEQ__SetSize((u8*)s, e, o->win.height);
    YI__SEQUENCE__Control((u8*)s);
    s->x = a;
    s->y = b;
    YI__SEQUENCE__Draw((u8*)s);
    if (o->win.state > 0) ys_window_tail_draw((u8*)&o->tail, a, b, o->win.width, o->win.height);
    if ((u32)(o->win.state - 1) < 5) {
        YS__WINDOW__draw(o);
        if (o->win.state >= 2) YS__TURNPAGE__draw((u8*)&o->turnpage, c, d);
        s32 i;
        for (i = 0; i < o->anime_count; i++) {
            YI__SEQUENCE__Control((u8*)&o->anime[i]);
            YI__SEQUENCE__Draw((u8*)&o->anime[i]);
        }
        for (i = o->anime_count; i < 4; i++) YI__SEQUENCE__SetNumber((u8*)&o->anime[i], 0);
        o->anime_count = 0;
    }
    func_001ab800();
    YI__IMAGE__ResetGS();
}
}

namespace w41 {
void YS__WINDOW_BASE___draw(YsWindow*, u32, u32, u32, u32, u32) asm("YS__WINDOW_BASE___draw");
// Window: draws the window box (centred differently in draw mode 2).
void YS__WINDOW_BASE__draw(YsWindow* r) asm("YS__WINDOW_BASE__draw");
void YS__WINDOW_BASE__draw(YsWindow* r) {
    u32 dummy;  // dead store after the second call keeps it from being a tail call
    if (r->draw_mode == 2) {
        YS__WINDOW_BASE___draw(r, r->x, r->y + r->height / 2, r->x + r->width / 2, r->y + r->height, 0);
        return;
    }
    YS__WINDOW_BASE___draw(r, r->x, r->y, r->x + r->width / 2, r->y + r->height / 2, 0);
    dummy = 0;
}
}

namespace w44b {
s32 YI__SEQUENCE__SetNumber(void*, u32) asm("YI__SEQUENCE__SetNumber");
struct B3 { u8 a, b, c; };
extern B3 ys_window_kind_colour_table[] asm("ys_window_kind_colour_table");
// Only the first arm is a tail call: the function falls off the end otherwise.
s32 YS__WINDOW_BASE__set_type(YsWindowBase* o, s32 n) asm("YS__WINDOW_BASE__set_type");
s32 YS__WINDOW_BASE__set_type(YsWindowBase* o, s32 n) {
    if (n == o->kind) return;
    o->kind = n;
    if ((u32)o->win.state == 0) return YI__SEQUENCE__SetNumber(&o->frame, ys_window_kind_colour_table[n].a);
    YI__SEQUENCE__SetNumber(&o->frame, ys_window_kind_colour_table[n].b);
}
}

namespace w42 {
void YI__SEQUENCE__SetNumber(void*, s32) asm("_Z23YI__SEQUENCE__SetNumberjjjj");
// Append an entry at a 4.4 fixed-point position.
void YS__WINDOW_BASE__draw_anime(YsWindowBase* p, s32 x, s32 y, s32 a3) asm("YS__WINDOW_BASE__draw_anime");
void YS__WINDOW_BASE__draw_anime(YsWindowBase* p, s32 x, s32 y, s32 a3)
{
    YiSequence* e = &p->anime[p->anime_count++];
    YI__SEQUENCE__SetNumber(e, a3 + 10);
    e->x = (x - 0x7000) >> 4;
    e->y = (y - 0x7300) >> 4;
}
}

namespace w217 {
extern u32 ys_window_balloon_vtable asm("ys_window_balloon_vtable");
void YS__WINDOW_BASE__ctor_base(u32*, u32, u32, u32, u32, u32, u32, u32) asm("YS__WINDOW_BASE__ctor_base");
// Sets up a speech balloon window.
void YS__WINDOW_BALLOON__WINDOW_BALLOON(YsWindow* t, u32 a1, u32 a2) asm("YS__WINDOW_BALLOON__WINDOW_BALLOON");
void YS__WINDOW_BALLOON__WINDOW_BALLOON(YsWindow* t, u32 a1, u32 a2) {
    YS__WINDOW_BASE__ctor_base((u32*)t, 3, 5, a1, a2, 128, 104, 0);
    t->vt = &ys_window_balloon_vtable;
    t->field_68.f = 1.0f;
}
// Sets up a speech balloon window.
void YS__WINDOW_BALLOON__ctor_dup(YsWindow* t, u32 a1, u32 a2) asm("YS__WINDOW_BALLOON__ctor_dup");
void YS__WINDOW_BALLOON__ctor_dup(YsWindow* t, u32 a1, u32 a2) {
    YS__WINDOW_BASE__ctor_base((u32*)t, 3, 5, a1, a2, 128, 104, 0);
    t->vt = &ys_window_balloon_vtable;
    t->field_68.f = 1.0f;
}
}

namespace w1764 {
void* W1764_AREA_Alloc(u32) asm("_ZN4AREA5AllocEj");
void YS__WINDOW_BALLOON__ctor_dup(void*, s32, s32) asm("YS__WINDOW_BALLOON__ctor_dup");
// Opens a speech balloon as a child window of the given window.
void YS__WINDOW_BALLOON__open_window(YsWindowBase* a0, s32 a1, s32 a2, s32 a3) asm("YS__WINDOW_BALLOON__open_window");
void YS__WINDOW_BALLOON__open_window(YsWindowBase* a0, s32 a1, s32 a2, s32 a3) {
    YsWindow* o = (YsWindow*)W1764_AREA_Alloc(sizeof(YsWindowBase));
    YS__WINDOW_BALLOON__ctor_dup(o, a3, 0);
    a0->child = o;
    o->x = a1;
    o->y = a2;
}
}

namespace w54 {
void YS__WINDOW_BASE__ctor_base(void*, s32, s32, s32, s32, s32, s32, s32) asm("YS__WINDOW_BASE__ctor_base");
extern u8 ys_window_check_vtable[] asm("ys_window_check_vtable");
// Sets up a check window (a small text window used to confirm something).
void YS__WINDOW_CHECK__ctor_base(YsWindow* p, s32 a1) asm("YS__WINDOW_CHECK__ctor_base");
void YS__WINDOW_CHECK__ctor_base(YsWindow* p, s32 a1) {
    YS__WINDOW_BASE__ctor_base(p, 3, 4, a1, 0, 256, 32, 3);
    p->field_68.s = 0;
    p->draw_mode = 2;
    p->vt = ys_window_check_vtable;
}
}

namespace w55 {
void YS__WINDOW_BASE__ctor_base(u8*, u32, u32, u32, u32, u32, u32, u32) asm("YS__WINDOW_BASE__ctor_base");
extern u8 ys_window_check_vtable[] asm("ys_window_check_vtable");
// Sets up a check window (a small text window used to confirm something).
void YS__WINDOW_CHECK__WINDOW_CHECK(YsWindow* p, u32 b) asm("YS__WINDOW_CHECK__WINDOW_CHECK");
void YS__WINDOW_CHECK__WINDOW_CHECK(YsWindow* p, u32 b) {
    YS__WINDOW_BASE__ctor_base((u8*)p, 3, 4, b, 0, 256, 32, 3);
    p->field_68.u = 0;
    p->draw_mode = 2;
    p->vt = ys_window_check_vtable;
}
}

namespace wcx3 {
extern u8 ys_window_tutorial_vtable[] asm("ys_window_tutorial_vtable");
void YS__WINDOW_BASE__ctor_base(u8*, s32, s32, u32, s32, s32, s32, s32) asm("YS__WINDOW_BASE__ctor_base");
void ys_window_tutorial_part_ctor(u8*) asm("ys_window_tutorial_part_ctor");
void func_00239700(u8*) asm("func_00239700");
void YS__MESSAGEDRAW__set_font_size(u8*, s32) asm("YS__MESSAGEDRAW__set_font_size");
// Tutorial window base constructor: same setup as the main tutorial window constructor.
void YS__WINDOW_TUTORIAL__ctor_base(u8* p, u32 a) asm("YS__WINDOW_TUTORIAL__ctor_base");
void YS__WINDOW_TUTORIAL__ctor_base(u8* p, u32 a)
{
    YsWindowTutorial* t = (YsWindowTutorial*)p;
    YS__WINDOW_BASE__ctor_base(p, 0, 6, a, 0, 256, 52, 4);
    t->base.win.vt = ys_window_tutorial_vtable;
    ys_window_tutorial_part_ctor((u8*)&t->part);
    u8* q = (u8*)t->items;
    for (s32 k = 3; k != -1; k--) { func_00239700(q); q += sizeof(YiSequence); }
    YS__MESSAGEDRAW__set_font_size((u8*)&t->base.win.msg, 16);
    t->base.win.field_68.u = 0;
    t->base.win.y += t->base.win.height >> 1;
}
// Tutorial window constructor: window base setup, its parts and sequences and font size
// 16, centered vertically.
void YS__WINDOW_TUTORIAL__WINDOW_TUTORIAL(u8* p, u32 a) asm("YS__WINDOW_TUTORIAL__WINDOW_TUTORIAL");
void YS__WINDOW_TUTORIAL__WINDOW_TUTORIAL(u8* p, u32 a)
{
    YsWindowTutorial* t = (YsWindowTutorial*)p;
    YS__WINDOW_BASE__ctor_base(p, 0, 6, a, 0, 256, 52, 4);
    t->base.win.vt = ys_window_tutorial_vtable;
    ys_window_tutorial_part_ctor((u8*)&t->part);
    u8* q = (u8*)t->items;
    for (s32 k = 3; k != -1; k--) { func_00239700(q); q += sizeof(YiSequence); }
    YS__MESSAGEDRAW__set_font_size((u8*)&t->base.win.msg, 16);
    t->base.win.field_68.u = 0;
    t->base.win.y += t->base.win.height >> 1;
}
}

namespace w29 {
void YS__WINDOW_BASE___draw(u32*, u32, u32, u32, u32, u32) asm("YS__WINDOW_BASE___draw");
void ys_window_tutorial_part_draw(u8*) asm("ys_window_tutorial_part_draw");
// Tutorial window draw: draws the window frame around its centre.
void YS__WINDOW_TUTORIAL__draw(u32* p) asm("YS__WINDOW_TUTORIAL__draw");
void YS__WINDOW_TUTORIAL__draw(u32* p) {
    YsWindowTutorial* t = (YsWindowTutorial*)p;
    YsWindow* w = &t->base.win;
    YS__WINDOW_BASE___draw(p, w->x, w->y, w->x + (w->width >> 1), w->y + (w->height >> 1), 432);
    ys_window_tutorial_part_draw((u8*)&t->part);
}
}

namespace w43 {
void YS__WINDOW_BASE__ctor_base(u8*, u32, u32, u32, u32, u32, u32, u32) asm("YS__WINDOW_BASE__ctor_base");
extern void* ys_window_talk_vtable[] asm("ys_window_talk_vtable");
void YS__WINDOW_BASE__set_tail(void*, s32, s32, s32) asm("_Z25YS__WINDOW_BASE__set_tailjjjj");
void YS__MESSAGEDRAW__set_page(void*, u32) asm("YS__MESSAGEDRAW__set_page");
// Talk window constructor: sets up the base window, the draw mode, the speech balloon
// tail and the first page.
void YS__WINDOW_TALK__WINDOW_TALK(u8* p, u32 a) asm("YS__WINDOW_TALK__WINDOW_TALK");
void YS__WINDOW_TALK__WINDOW_TALK(u8* p, u32 a) {
    YsWindowBase* w = (YsWindowBase*)p;
    YS__WINDOW_BASE__ctor_base(p, 3, 5, a, 0, 256, 336, 0);
    w->win.field_68.u = 0;
    w->win.draw_mode = 3;
    w->win.vt = ys_window_talk_vtable;
    YS__WINDOW_BASE__set_tail(&w->tail, 1, 1, 0);
    YsMessageDraw* q = &w->win.msg;
    YS__MESSAGEDRAW__set_page(q, q->page);
}
}

namespace w44c {
void YS__WINDOW_BASE__ctor_base(u8*, u32, u32, u32, u32, u32, u32, u32) asm("YS__WINDOW_BASE__ctor_base");
extern u8 ys_window_talk_vtable[] asm("ys_window_talk_vtable");
void YS__WINDOW_BASE__set_tail(void*, s32, s32, s32) asm("_Z25YS__WINDOW_BASE__set_tailjjjj");
void YS__MESSAGEDRAW__set_page(void*, u32) asm("YS__MESSAGEDRAW__set_page");
// Talk window constructor: sets up the base window, the draw mode, the speech balloon
// tail and the first page.
void YS__WINDOW_TALK__ctor_dup(u8* o, u32 a) asm("YS__WINDOW_TALK__ctor_dup");
void YS__WINDOW_TALK__ctor_dup(u8* o, u32 a) {
    YsWindowBase* w = (YsWindowBase*)o;
    YS__WINDOW_BASE__ctor_base(o, 3, 5, a, 0, 256, 336, 0);
    w->win.field_68.u = 0;
    w->win.draw_mode = 3;
    w->win.vt = ys_window_talk_vtable;
    YS__WINDOW_BASE__set_tail(&w->tail, 1, 1, 0);
    YsMessageDraw* b = &w->win.msg;
    YS__MESSAGEDRAW__set_page(b, b->page);
}
}

namespace w1769 {
void* func_001050d8(u32) asm("_ZN4AREA5AllocEj");
void YS__WINDOW_BALLOON__ctor_dup(void*, s32, s32) asm("YS__WINDOW_BALLOON__ctor_dup");
void func_001ac7c8(void*, void*) asm("_ZN2YS12WINDOW_OBJ2DC1EPNS_6WINDOWE");
// Opens a talk window.
void YS__WINDOW_TALK__open_window(YsWindowBase* p, s32 a1, s32 a2, s32 a3) asm("YS__WINDOW_TALK__open_window");
void YS__WINDOW_TALK__open_window(YsWindowBase* p, s32 a1, s32 a2, s32 a3) {
    YsWindow* o = (YsWindow*)func_001050d8(sizeof(YsWindowBase));
    YS__WINDOW_BALLOON__ctor_dup(o, a3, 0);
    func_001ac7c8(func_001050d8(0x1C), o);
    p->child = o;
    o->x = a1;
    o->y = a2;
}
}

namespace w31 {
void YS__WINDOW_TUTORIAL__ctor_base(void*) asm("YS__WINDOW_TUTORIAL__ctor_base");
extern void* ys_window_system_tutorial_vtable[] asm("ys_window_system_tutorial_vtable");
extern u8 D_00350a56 asm("D_00350a56");
void YS__SELECTOR__SetPauseMode(int) asm("YS__SELECTOR__SetPauseMode");
void func_0014c9d8(int) asm("func_0014c9d8");
// System tutorial window constructor: builds the tutorial window, sets its vtable and pauses the game.
void YS__WINDOW_SYSTEM_TUTORIAL__WINDOW_SYSTEM_TUTORIAL(void** p) asm("YS__WINDOW_SYSTEM_TUTORIAL__WINDOW_SYSTEM_TUTORIAL");
void YS__WINDOW_SYSTEM_TUTORIAL__WINDOW_SYSTEM_TUTORIAL(void** p) {
    YS__WINDOW_TUTORIAL__ctor_base(p);
    ((YsWindow*)p)->vt = ys_window_system_tutorial_vtable;
    D_00350a56 = 1;
    YS__SELECTOR__SetPauseMode(12);
    func_0014c9d8(8);
}
}

namespace w32b {
void YS__WINDOW_TUTORIAL__ctor_base(void*) asm("YS__WINDOW_TUTORIAL__ctor_base");
void YS__SELECTOR__SetPauseMode(s32) asm("YS__SELECTOR__SetPauseMode");
void func_0014c9d8(s32) asm("func_0014c9d8");
extern u8 ys_window_system_tutorial_vtable[] asm("ys_window_system_tutorial_vtable");
extern u8 D_00350a56 asm("D_00350a56");
// System tutorial window constructor: builds the tutorial window, sets its vtable and pauses the game.
void YS__WINDOW_SYSTEM_TUTORIAL__ctor_dup(void** p) asm("YS__WINDOW_SYSTEM_TUTORIAL__ctor_dup");
void YS__WINDOW_SYSTEM_TUTORIAL__ctor_dup(void** p) {
    YS__WINDOW_TUTORIAL__ctor_base(p);
    ((YsWindow*)p)->vt = ys_window_system_tutorial_vtable;
    D_00350a56 = 1;
    YS__SELECTOR__SetPauseMode(12);
    func_0014c9d8(8);
}
}

namespace w87 {
typedef void (*VFn)(void*);
extern u8 ys_window_system_tutorial_vtable[] asm("ys_window_system_tutorial_vtable");
extern u8 ys_window_tutorial_vtable[] asm("ys_window_tutorial_vtable");
extern u8 ys_window_base_vtable[] asm("ys_window_base_vtable");
extern u8 D_00350a56 asm("D_00350a56");
void func_001c11a8(s32) asm("func_001c11a8");
void func_0014c9f0(s32) asm("func_0014c9f0");
void func_00239870(void*) asm("func_00239870");
void YI__WIN_SEQ__dtor(void*) asm("YI__WIN_SEQ__dtor");
void YS__WINDOW__dtor_base(void*) asm("YS__WINDOW__dtor_base");
// Base destructor of the tutorial system window: frees its items and parts, then runs
// the window destructor.
void YS__WINDOW_SYSTEM_TUTORIAL__dtor_base(YsWindowTutorial* p) asm("YS__WINDOW_SYSTEM_TUTORIAL__dtor_base");
void YS__WINDOW_SYSTEM_TUTORIAL__dtor_base(YsWindowTutorial* p) {
    NoTail keep_frame;
    p->base.win.vt = ys_window_system_tutorial_vtable;
    D_00350a56 = 0;
    func_001c11a8(12);
    func_0014c9f0(8);
    p->base.win.vt = ys_window_tutorial_vtable;
    if (p->items) {
        u8* e = (u8*)(p->items + 4);
        u8* b = (u8*)p->items;
        for (;;) {
            if (b == e) break;
            e -= sizeof(YiSequence);
            (**(VFn**)e)(e);
        }
    }
    func_00239870(&p->part.seq);
    p->base.win.vt = ys_window_base_vtable;
    if (p->base.anime) {
        u8* e = (u8*)(p->base.anime + 4);
        u8* b = (u8*)p->base.anime;
        for (;;) {
            if (b == e) break;
            e -= sizeof(YiSequence);
            (**(VFn**)e)(e);
        }
    }
    func_00239870(&p->base.tail.seq);
    func_00239870(&p->base.turnpage.cursor.seq);
    func_00239870(&p->base.turnpage.seq);
    YI__WIN_SEQ__dtor(&p->base.frame);
    YS__WINDOW__dtor_base(p);
}
}

namespace w88 {
typedef void (*Dtor)(u8*);
extern u8 ys_window_system_tutorial_vtable[] asm("ys_window_system_tutorial_vtable");
extern u8 ys_window_tutorial_vtable[] asm("ys_window_tutorial_vtable");
extern u8 ys_window_base_vtable[] asm("ys_window_base_vtable");
extern u8 D_00350a56 asm("D_00350a56");
void func_001c11a8(s32) asm("func_001c11a8");
void func_0014c9f0(s32) asm("func_0014c9f0");
void func_00239870(void*) asm("func_00239870");
void YI__WIN_SEQ__dtor(void*) asm("YI__WIN_SEQ__dtor");
void YS__WINDOW__dtor_base(void*) asm("YS__WINDOW__dtor_base");
// Destructor of the system tutorial window: releases its items and sequences, then the
// base window.
void YS__WINDOW_SYSTEM_TUTORIAL__dtor(YsWindowTutorial* o) asm("YS__WINDOW_SYSTEM_TUTORIAL__dtor");
void YS__WINDOW_SYSTEM_TUTORIAL__dtor(YsWindowTutorial* o) {
    NoTail g;
    o->base.win.vt = ys_window_system_tutorial_vtable;
    D_00350a56 = 0;
    func_001c11a8(12);
    func_0014c9f0(8);
    o->base.win.vt = ys_window_tutorial_vtable;
    if ((u8*)o->items != 0) {
        u8* e = (u8*)(o->items + 4);
    l1:
        if ((u8*)o->items != e) { e -= sizeof(YiSequence); (**(Dtor**)e)(e); goto l1; }
    }
    func_00239870(&o->part.seq);
    o->base.win.vt = ys_window_base_vtable;
    if ((u8*)o->base.anime != 0) {
        u8* e = (u8*)(o->base.anime + 4);
    l2:
        if ((u8*)o->base.anime != e) { e -= sizeof(YiSequence); (**(Dtor**)e)(e); goto l2; }
    }
    func_00239870(&o->base.tail.seq);
    func_00239870(&o->base.turnpage.cursor.seq);
    func_00239870(&o->base.turnpage.seq);
    YI__WIN_SEQ__dtor(&o->base.frame);
    YS__WINDOW__dtor_base(o);
}
}

namespace w80 {
struct U21_DObj;
struct U21_DObjVt { void (*dtor)(U21_DObj*); };
struct U21_DObj { U21_DObjVt* vt; u8 pad[340]; };
extern u8 ys_window_tutorial_vtable[] asm("ys_window_tutorial_vtable");
extern u8 ys_window_base_vtable[] asm("ys_window_base_vtable");
extern u8 ys_window_system_tutorial_vtable[] asm("ys_window_system_tutorial_vtable");
extern u8 D_00350a56 asm("D_00350a56");
void func_00105110(void*) asm("_ZN4AREA4FreeEPv");
void func_00239870(u8*) asm("func_00239870");
void YI__WIN_SEQ__dtor(u8*) asm("YI__WIN_SEQ__dtor");
void YS__WINDOW__dtor_base(u8*) asm("YS__WINDOW__dtor_base");
void func_001c11a8(u32) asm("func_001c11a8");
void func_0014c9f0(u32) asm("func_0014c9f0");
#define U21_W80_DTOR_ARR(base, off, n) \
    if ((u32)(base) != (u32)-(off)) { \
        U21_DObj* e_ = (U21_DObj*)((base) + (off)) + (n); \
        U21_DObj* b_ = (U21_DObj*)((base) + (off)); \
        for (;;) { \
            if (b_ == e_) break; \
            e_--; \
            e_->vt->dtor(e_); \
        } \
    }
// Deleting destructor of the tutorial window: clears the tutorial flag, restores two
// display states, destroys its item and frame sequences, unlinks it and frees it.
void YS__WINDOW_SYSTEM_TUTORIAL__dtor_delete(u8* o) asm("YS__WINDOW_SYSTEM_TUTORIAL__dtor_delete");
void YS__WINDOW_SYSTEM_TUTORIAL__dtor_delete(u8* o) {
    YsWindowTutorial* t = (YsWindowTutorial*)o;
    t->base.win.vt = ys_window_system_tutorial_vtable;
    D_00350a56 = 0;
    func_001c11a8(12);
    func_0014c9f0(8);
    t->base.win.vt = ys_window_tutorial_vtable;
    U21_W80_DTOR_ARR(o, offsetof(YsWindowTutorial, items), 4)
    func_00239870((u8*)&t->part.seq);
    t->base.win.vt = ys_window_base_vtable;
    U21_W80_DTOR_ARR(o, offsetof(YsWindowTutorial, base.anime), 4)
    func_00239870((u8*)&t->base.tail.seq);
    func_00239870((u8*)&t->base.turnpage.cursor.seq);
    func_00239870((u8*)&t->base.turnpage.seq);
    YI__WIN_SEQ__dtor((u8*)&t->base.frame);
    YS__WINDOW__dtor_base(o);
    func_00105110(o);
}
}

namespace tiny2 {
extern u8 D_00350a56 asm("D_00350a56");
// YS::WINDOW_SYSTEM_TUTORIAL::IsOpen
u32 func_001ad938(void) asm("_ZN2YS22WINDOW_SYSTEM_TUTORIAL6IsOpenEv");
u32 func_001ad938(void) { return D_00350a56; }
}
