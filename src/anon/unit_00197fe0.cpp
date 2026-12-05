// YS::STDOBJ part (0x197fe0-0x198b88): the standard object's constructor, think/command hooks,
// picture and special-command helpers. The event slots that follow are unit_00198b88.cpp.
#include "../common/types.h"
#include "unit_00197fe0_obj.h"

struct Vec4 { f32 x, y, z, w; } __attribute__((aligned(16)));
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")

extern "C" s8 D_0036d0c8[];   // "comd" (0x36d0c8, right after this file's jump table)
#define ID4(s) ((s)[0] | ((s)[1] << 8) | ((s)[2] << 16) | ((s)[3] << 24))
static inline u32 Key4(s8* k) { return k[0] | k[1] << 8 | k[2] << 16 | k[3] << 24; }

extern "C" {
extern u8 D_00350388;
extern u8 D_003503e0[];
extern u8 ys_voice_ee_vtable[];
extern u8 D_0032f054;
extern StdGlobal34e948* ys_player;
void YS__OBJ__OBJ(void*, u32, u32*, s32, s32);
void* bar_find_nth(s32, s32, s32);
u8* bar_find_named(void*, s32, s32, s32);  // find_entry16_by_half_word
s32 obj_get_payload(s32);
void func_0017ebe8(void*, s32);
void func_00195858(void*, u32);
void YS__OBJOCC__init(void*, s32, u32);
void YS__SINGLETON_SE__SINGLETON_SE(void*);
void ryj__PAX__init(void*, s32);
s32 func_00180cd0(u8*);
s32 func_001805a8(u8*, u32);
void YS__MOTION__start_2(u8*, u32, f32, f32);
void YS__OBJ___OVR_initialize(u8*);
void motion_release(u8*);
void ryj__PAX__kill_all(u8*);
void ryj__PAX__ensure(u8*);
s32 YS__OBJ___OVR__destroy(u8*);
s32 YS__OBJ___OVR_check_leave(u8*);
s32 YS__VOICE__is_play(u32);
void* YS__OBJ__get_pos(void*);  // obj_get_attach_or_alt
void sound_create_se_at_pos(s32, void*);
void YS__VOICE__request(u32, u32, u32, u8*);
void YS__VOICE__exec(u32, u32, u32, u32);
void YS__SINGLETON_SE__exec(u8*, Vec4*);
void YS__OBJ___OVR_post_exec(u8*);
u8* func_001050d8(s32);
void YS__EVENT__EVENT(u8*, s32, s32);
void YS__EVENT__set_camera_target(u8*, u32);
s32 YS__EVENT__start(u8*);
void dk__Layout__create(s32, s32);
void YS__PLAYER_COMMAND__set_special_command(u8*, s32, u32, u32, u8*);
void recom_release_and_init(u8*);
void dk__COMMAND_DRAW__setCommandImage(u32, u32);
void dk__COMMAND_DRAW__resetCommandImage(void);
s32 bitset_test(u8*, u32);  // test_bit_by_index
s32 bitset_test_after_count(u8*, u32);  // test_bit_addressable
void YS__COLLISION_FLAG__enable(u8*, u32);

void func_00197fe0(u8* o, u32* a, u32 b, u32 c) {
    YS__OBJ__OBJ(o, *a | 0x40000000, a, b, c);
    *(void**)o = &D_00350388;
    ((StdObj*)o)->flags_588 |= 0x20;
}

struct JS_198040 { u8 pad[0x26]; u16 h[7]; };
JS_198040* get_data_1c7cc10(void);
u16 func_00198040(s32 a0) {
    JS_198040* p = get_data_1c7cc10();
    u16 r;
    if (a0 == 1) {
        switch (D_0032f054) {
        case 1: r = p->h[1]; break;
        default: r = p->h[0]; break;
        case 2: r = p->h[2]; break;
        case 3: r = p->h[3]; break;
        case 4: r = p->h[4]; break;
        case 5: r = p->h[5]; break;
        case 6: r = p->h[6]; break;
        }
    } else r = 0;
    return r;
}
}

class STDOBJ {
public:
    u8 raw[0xa00];
    STDOBJ(u32* a1, s32 a2, s32 a3);
};

STDOBJ::STDOBJ(u32* a1, s32 a2, s32 a3) {
    u8* p = (u8*)this;
    u8* s0 = p + 0x9BC;
    StdObjRes* s2 = &((StdObj*)p)->res;
    YS__OBJ__OBJ(p, *a1, a1, a2, a3);
    *(s32*)&((StdObj*)p)->se_bank = 0;
    ((StdObj*)p)->voice = 0;
    ((StdObj*)p)->vt = (u32)D_003503e0;
    *(s32*)&((StdObjVoice*)s0)->field_8 = -1;
    *(s32*)&((StdObjVoice*)s0)->field_14 = 0x1800;
    *(s32*)&((StdObjVoice*)s0)->field_4 = 0;
    *(s32*)&((StdObjVoice*)s0)->field_c = 0;
    *(s32*)&((StdObjVoice*)s0)->field_10 = 0;
    ((StdObj*)p)->voice_obj.vt = (u32)ys_voice_ee_vtable;
    YS__SINGLETON_SE__SINGLETON_SE(&((StdObj*)p)->se[0]);
    YS__SINGLETON_SE__SINGLETON_SE(&((StdObj*)p)->se[1]);
    *(s32*)&((StdObj*)p)->flags_588 |= 1;
    if (s2->bar != 0) {
        u8* v = (u8*)bar_find_nth(s2->bar, 0x12, 0);
        if (v != 0 && ((StdBarEntry*)v)->data != 0) {
            ryj__PAX__init(&((StdObj*)p)->pax, ((StdBarEntry*)v)->data);
        }
        v = (u8*)bar_find_nth(s2->bar, 0x22, 0);
        if (v != 0) {
            s32 t = ((StdBarEntry*)v)->data;
            if (t != 0) {
                *(s32*)&((StdObjVoice*)s0)->field_c = 0;
                *(s32*)&((StdObjVoice*)s0)->field_8 = -1;
                *(s32*)&((StdObjVoice*)s0)->field_14 = 0x1800;
                *(s32*)&((StdObjVoice*)s0)->field_10 = 0;
                ((StdObj*)p)->voice_obj.vt = (u32)ys_voice_ee_vtable;
                ((StdObjVoice*)s0)->data = (void*)t;  // a pointer field: no alias with the int stores
                *(s32*)&((StdObjVoice*)s0)->field_4 = 2;
                ((StdObj*)p)->voice = (u32)s0;
            }
        }
        *(s32*)&((StdObj*)p)->se_bank = obj_get_payload(s2->bar);
        v = (u8*)bar_find_nth(s2->bar, 0x26, 0);
        if (v != 0 && ((StdBarEntry*)v)->data != 0) {
            StdObjOcc* q = &((StdObj*)p)->occ;
            YS__OBJOCC__init(q, ((StdBarEntry*)v)->data, (u8)((((StdObjEntry*)a1)->flags_48 >> 6) & 1));
            ((StdObj*)p)->field_60c = q->field_c;
        }
    }
    if (s2->bar_14 != 0) {
        func_0017ebe8(((StdObj*)p)->motion, s2->bar_14);
    }
    u16 h = ((StdObj*)p)->entry->field_4e;
    if (h != 0) {
        func_00195858(((StdObj*)p)->sub_110, h);
    }
}

extern "C" {
void to_1b0250_field(u8* a0, u32 a1, u32 a2, u32 a3);

void YS__STDOBJ___OVR_initialize(u8* p) {
    u8* q = ((StdObj*)p)->motion;
    if (func_00180cd0(q) && func_001805a8(q, 0))
        YS__MOTION__start_2(q, 0, 0.0f, 0.0f);
    YS__OBJ___OVR_initialize(p);
}

s32 YS__STDOBJ___OVR__destroy(u8* s0) {
    u8* s1 = (u8*)&((StdObj*)s0)->pax;
    motion_release(((StdObj*)s0)->motion);
    if (((StdObj*)s0)->pax != 0) {
        ryj__PAX__kill_all(s1);
        ryj__PAX__ensure(s1);
    }
    return YS__OBJ___OVR__destroy(s0);
}

s32 YS__STDOBJ___OVR_check_leave(u8* s0) {
    if (YS__OBJ___OVR_check_leave(s0) == 0) {
        return 0;
    }
    s32 r = 0;
    if (((StdObj*)s0)->pax != 0) {
        if (((StdObj*)s0)->pax_8c != 0) {
            return r;
        }
    }
    ((void (*)(u8*))to_1b0250_field)(s0);
    u32 p = ((StdObj*)s0)->voice;
    if (p != 0) {
        if (YS__VOICE__is_play(p) != 0) {
            return r;
        }
    }
    r = 1;
    return r;
}

void YS__STDOBJ__call_se(u8* o, s32 id)
{
    u8* q = 0;
    if (id / 1000 == 500) {
        u32 fl = ((StdObj*)o)->flags_588;
        if (fl & 0x40) q = o;
        else if (fl & 4) q = ((StdObj*)o)->owner;
        if (q) {
            s16* e = ((StdObj*)q)->se_bank;
            s32 k = e ? e[1] : -1;
            if (k >= 0) id = id % 1000 + k * 1000;
        }
    }
    sound_create_se_at_pos(id, YS__OBJ__get_pos(o));
}

void YS__STDOBJ___OVR_voice(u8* self, u32 a1, u32 a2) {
    u32 p = ((StdObj*)self)->voice;
    if (p != 0) {
        YS__VOICE__request(p, a1, a2, self);
    }
}

void to_1b0250_field(u8* a0, u32 a1, u32 a2, u32 a3) {
    u32 t7 = ((StdObj*)a0)->voice;
    if (t7 != 0) {
        YS__VOICE__exec(t7, a1, a2, a3);
    }
}
}

void YS__STDOBJ___OVR_post_exec(u8* a, u32, u32, u32) asm("_Z26YS__STDOBJ___OVR_post_execjjjj");
void YS__STDOBJ___OVR_post_exec(u8* a, u32, u32, u32) {
    ((void (*)(u8*))to_1b0250_field)(a);
    Vec4 v;
    QCOPY(&v, YS__OBJ__get_pos(a));
    u8* p = (u8*)((StdObj*)a)->se;
    for (s32 i = 0; i < 2; i++, p += sizeof(StdObjSe)) YS__SINGLETON_SE__exec(p, &v);
    YS__OBJ___OVR_post_exec(a);
}

extern "C" {
struct Obj198 { u8 pad[1416]; u32 active : 1; };
Obj198* YS__OBJ__Each(Obj198*);
Obj198* obj_each_active(Obj198* p) {
    do {
        p = YS__OBJ__Each(p);
    } while (p != 0 && (u8)p->active == 0);
    return p;
}

s32 YS__STDOBJ__get_camera_data(u8* o, s8* b) {
    void* p = (void*)((StdObj*)o)->res.bar;
    u8* r;
    if (p && (r = bar_find_named(p, 22, b[0] | (b[1] << 8) | (b[2] << 16) | (b[3] << 24), 0)) != 0) return ((StdBarEntry*)r)->data;
    return 0;
}
}

s32 YS__STDOBJ__start_camera(u8* a0, s8* a1, u32 a2, u32) asm("_Z24YS__STDOBJ__start_camerajjjj");
s32 YS__STDOBJ__start_camera(u8* a0, s8* a1, u32 a2, u32) {
    s32 s2 = YS__STDOBJ__get_camera_data(a0, a1);
    u8* s1 = (u8*)&((StdObj*)a0)->pax;
    u8* s3 = func_001050d8(176);
    YS__EVENT__EVENT(s3, 11, s2);
    ((StdEvent*)s3)->field_8 = s1;
    if (a2 != 0) {
        YS__EVENT__set_camera_target(s3, a2);
    }
    return YS__EVENT__start(s3);
}

namespace YS {
class STDOBJ {
public:
    void show_picture(int);
    void set_special_command(int);
    void hook_command_image();
};
}

void YS::STDOBJ::show_picture(int a) {
    u8* p = (u8*)this;
    StdBarEntry* v = (StdBarEntry*)bar_find_nth(((StdObj*)p)->res.bar, 46, 0);
    dk__Layout__create(v->data, a);
}

void YS__STDOBJ__reset_special_command(u8* p, u32, u32, u32) asm("_Z33YS__STDOBJ__reset_special_commandjjjj");

void YS::STDOBJ::set_special_command(int cmd)
{
    u8* self = (u8*)this;
    ((void (*)(u8*))YS__STDOBJ__reset_special_command)(self);
    StdObjRes* sub = &((StdObj*)self)->res;
    StdBarEntry* r1 = (StdBarEntry*)bar_find_named((void*)sub->bar, 24, ID4(D_0036d0c8), 0);
    void* h = (void*)sub->bar;
    u32 a = r1->data;
    StdBarEntry* r2 = (StdBarEntry*)bar_find_named(h, 25, ID4(D_0036d0c8), 0);
    u8* o = ys_player->field_b44;
    YS__PLAYER_COMMAND__set_special_command(o, cmd, a, r2->data, self);
    recom_release_and_init(o + 2552);
    ((StdObj*)self)->flags_10c |= 0x800;
    ((StdObj*)self)->special_cmd_count += 1;
}

void YS__STDOBJ__reset_special_command(u8* p, u32, u32, u32)
{
    if (((StdObj*)p)->flags_10c & 0x800) {
        u8* o = ys_player->field_b44;
        ((void (*)(void*))(*(void***)o)[6])(o);
        ((StdObj*)p)->special_cmd_count -= 1;
        ((StdObj*)p)->flags_10c &= ~0x800;
    }
}

void YS::STDOBJ::hook_command_image()
{
    u8* p = (u8*)this;
    StdObjRes* q = &((StdObj*)p)->res;
    StdBarEntry* r1 = (StdBarEntry*)bar_find_named((void*)q->bar, 24, Key4(D_0036d0c8), 0);
    u32 k2 = Key4(D_0036d0c8);
    void* o = (void*)q->bar;
    u32 a = r1->data;
    u32 b = ((StdBarEntry*)bar_find_named(o, 25, k2, 0))->data;
    dk__COMMAND_DRAW__setCommandImage(a, b);
}

extern "C" {
void YS__STDOBJ__reset_command_image(void) { dk__COMMAND_DRAW__resetCommandImage(); }

void YS__STDOBJ__set_se(u8* o, s32 i, s32 v, s32 id) {
    s32 val;
    u8* e;
    if (id == 0) {
        s16* t = ((StdObj*)o)->se_bank;
        id = -1;
        if (t) id = t[1];
    }
    val = id * 1000 + v;
    e = (u8*)&((StdObj*)o)->se[i];
    ((StdObjSe*)e)->id = val;
}

typedef void (*Fn80)(u8*, u32, u32, u8*, u32);
void YS__STDOBJ__motion_attack_on(u8* p, u32 a, u32 b, u32 c)
{
    u8* q = ((StdObj*)p)->attack_bits;
    if (bitset_test(q, b) || !bitset_test_after_count(q, b)) {
        YS__COLLISION_FLAG__enable(((StdObj*)p)->collision_flag, b);
        (*(Fn80*)((u8*)((StdObj*)p)->vt + 80))(p, a, b, p, c);
    }
}
}
