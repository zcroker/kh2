/*
 * System overview: the standard game object (YS::STDOBJ), first part.
 * What it does in the game: most placed objects and characters are standard objects; this part
 *   builds one (base object, sound, PAX effect), starts its first motion, starts camera events and
 *   pictures from its files, sets and removes the special (reaction) command it gives the player,
 *   hooks its command image, sets its sound effects and turns attack collision on for a motion.
 * Main functions: the STDOBJ constructor, _OVR_initialize, start_camera, show_picture,
 *   set_special_command, reset_special_command, hook_command_image, set_se, motion_attack_on.
 * Globals: ys_stdobj_vtable, ys_voice_ee_vtable, ys_player.
 * Connections: the event slots that follow are in unit_00198b88.cpp.
 */
// YS::STDOBJ part (0x197fe0-0x198b88): the standard object's constructor, think/command hooks,
// picture and special-command helpers. The event slots that follow are unit_00198b88.cpp.
#include "../common/types.h"
#include "unit_00197fe0_obj.h"

struct Vec4 { f32 x, y, z, w; } __attribute__((aligned(16)));
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")

extern "C" s8 str_tag_comd2[];   // "comd" (0x36d0c8, right after this file's jump table)
#define ID4(s) ((s)[0] | ((s)[1] << 8) | ((s)[2] << 16) | ((s)[3] << 24))
static inline u32 Key4(s8* k) { return k[0] | k[1] << 8 | k[2] << 16 | k[3] << 24; }

extern "C" {
extern u8 D_00350388;
extern u8 ys_stdobj_vtable[];
extern u8 ys_voice_ee_vtable[];
extern u8 save_current_form_id;
extern StdGlobal34e948* ys_player;
void YS__OBJ__OBJ(void*, u32, u32*, s32, s32);
void* bar_find_nth(s32, s32, s32);
u8* bar_find_named(void*, s32, s32, s32);  // find_entry16_by_half_word
s32 obj_get_payload(s32);
void YS__MOTION__set_mset(void*, s32);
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

// Builds a standard actor object.
void YS__OBJENTRY__actor_obj_ctor(u8* o, u32* a, u32 b, u32 c) {
    YS__OBJ__OBJ(o, *a | 0x40000000, a, b, c);
    *(void**)o = &D_00350388;
    ((StdObj*)o)->flags_588 |= 0x20;
}

struct JS_198040 { u8 pad[0x26]; u16 h[7]; };
JS_198040* get_data_1c7cc10(void);
// Returns a 16-bit value for kind 1 picked from the current game data by mode save_current_form_id
// (0-6); 0 for other kinds.
u16 func_00198040(s32 kind) {
    JS_198040* p = get_data_1c7cc10();
    u16 result;
    if (kind == 1) {
        switch (save_current_form_id) {
        case 1: result = p->h[1]; break;
        default: result = p->h[0]; break;
        case 2: result = p->h[2]; break;
        case 3: result = p->h[3]; break;
        case 4: result = p->h[4]; break;
        case 5: result = p->h[5]; break;
        case 6: result = p->h[6]; break;
        }
    } else result = 0;
    return result;
}
}

class STDOBJ {
public:
    u8 raw[0xa00];
    STDOBJ(u32* a1, s32 a2, s32 a3);
};

// Constructor of a standard game object (YS::STDOBJ): builds the base object, sound,
// PAX effect and collision parts from the object entry and sets its motion set.
STDOBJ::STDOBJ(u32* objEntry, s32 a2, s32 a3) {
    u8* p = (u8*)this;
    u8* voice = p + 0x9BC;
    YsObjRes* res = &((StdObj*)p)->res;
    YS__OBJ__OBJ(p, *objEntry, objEntry, a2, a3);
    *(s32*)&((StdObj*)p)->se_bank = 0;
    ((StdObj*)p)->voice = 0;
    ((StdObj*)p)->vt = (u32)ys_stdobj_vtable;
    *(s32*)&((YsVoice*)voice)->request_id = -1;
    *(s32*)&((YsVoice*)voice)->field_14 = 0x1800;
    *(s32*)&((YsVoice*)voice)->active = 0;
    *(s32*)&((YsVoice*)voice)->request_priority = 0;
    *(s32*)&((YsVoice*)voice)->field_10 = 0;
    ((StdObj*)p)->voice_obj.vt = (u32)ys_voice_ee_vtable;
    YS__SINGLETON_SE__SINGLETON_SE(&((StdObj*)p)->se[0]);
    YS__SINGLETON_SE__SINGLETON_SE(&((StdObj*)p)->se[1]);
    *(s32*)&((StdObj*)p)->flags_588 |= 1;
    if (res->bar != 0) {
        u8* v = (u8*)bar_find_nth(res->bar, 0x12, 0);
        if (v != 0 && ((BarEntry*)v)->data != 0) {
            ryj__PAX__init(&((StdObj*)p)->pax, ((BarEntry*)v)->data);
        }
        v = (u8*)bar_find_nth(res->bar, 0x22, 0);
        if (v != 0) {
            s32 t = ((BarEntry*)v)->data;
            if (t != 0) {
                *(s32*)&((YsVoice*)voice)->request_priority = 0;
                *(s32*)&((YsVoice*)voice)->request_id = -1;
                *(s32*)&((YsVoice*)voice)->field_14 = 0x1800;
                *(s32*)&((YsVoice*)voice)->field_10 = 0;
                ((StdObj*)p)->voice_obj.vt = (u32)ys_voice_ee_vtable;
                ((YsVoice*)voice)->data = (void*)t;  // a pointer field: no alias with the int stores
                *(s32*)&((YsVoice*)voice)->active = 2;
                ((StdObj*)p)->voice = (u32)voice;
            }
        }
        *(s32*)&((StdObj*)p)->se_bank = obj_get_payload(res->bar);
        v = (u8*)bar_find_nth(res->bar, 0x26, 0);
        if (v != 0 && ((BarEntry*)v)->data != 0) {
            YsObjOcc* q = &((StdObj*)p)->occ;
            YS__OBJOCC__init(q, ((BarEntry*)v)->data, (u8)((((YsObjEntry*)objEntry)->flags16 >> 6) & 1));
            ((StdObj*)p)->field_60c = q->field_c;
        }
    }
    if (res->bar_14 != 0) {
        YS__MOTION__set_mset(((StdObj*)p)->motion, res->bar_14);
    }
    u16 h = ((StdObj*)p)->entry->field_4e;
    if (h != 0) {
        func_00195858(((StdObj*)p)->sub_110, h);
    }
}

extern "C" {
void to_1b0250_field(u8* a0, u32 a1, u32 a2, u32 a3);

// Standard object init: starts motion 0 if it has one, then runs the base object init.
void YS__STDOBJ___OVR_initialize(u8* p) {
    u8* q = ((StdObj*)p)->motion;
    if (func_00180cd0(q) && func_001805a8(q, 0))
        YS__MOTION__start_2(q, 0, 0.0f, 0.0f);
    YS__OBJ___OVR_initialize(p);
}

// Standard object destroy: releases its motion, kills its effects and runs the base
// destroy.
s32 YS__STDOBJ___OVR__destroy(u8* stdObj) {
    u8* pax = (u8*)&((StdObj*)stdObj)->pax;
    motion_release(((StdObj*)stdObj)->motion);
    if (((StdObj*)stdObj)->pax != 0) {
        ryj__PAX__kill_all(pax);
        ryj__PAX__ensure(pax);
    }
    return YS__OBJ___OVR__destroy(stdObj);
}

// Standard object leave check: returns 1 only when the base check passes, no sound (pax)
// is still playing and no voice is playing; also runs a cleanup on the way.
s32 YS__STDOBJ___OVR_check_leave(u8* stdObj) {
    if (YS__OBJ___OVR_check_leave(stdObj) == 0) {
        return 0;
    }
    s32 r = 0;
    if (((StdObj*)stdObj)->pax != 0) {
        if (((StdObj*)stdObj)->pax_8c != 0) {
            return r;
        }
    }
    ((void (*)(u8*))to_1b0250_field)(stdObj);
    u32 p = ((StdObj*)stdObj)->voice;
    if (p != 0) {
        if (YS__VOICE__is_play(p) != 0) {
            return r;
        }
    }
    r = 1;
    return r;
}

// Plays sound `id` at the object. Ids 500xxx are swapped to the owner's own sound bank
// (bank number from the object or its owner).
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

// Standard object voice: requests a voice clip if the object has a voice.
void YS__STDOBJ___OVR_voice(u8* self, u32 a1, u32 a2) {
    u32 p = ((StdObj*)self)->voice;
    if (p != 0) {
        YS__VOICE__request(p, a1, a2, self);
    }
}

// Runs the object's voice handler if it has one (plays its voice lines).
void to_1b0250_field(u8* stdObj, u32 a1, u32 a2, u32 a3) {
    u32 voice = ((StdObj*)stdObj)->voice;
    if (voice != 0) {
        YS__VOICE__exec(voice, a1, a2, a3);
    }
}
}

// Standard object post-update: runs the base update and the object's two looping sounds
// at its position.
void YS__STDOBJ___OVR_post_exec(u8* a, u32, u32, u32) asm("_Z26YS__STDOBJ___OVR_post_execjjjj");
void YS__STDOBJ___OVR_post_exec(u8* a, u32, u32, u32) {
    ((void (*)(u8*))to_1b0250_field)(a);
    Vec4 v;
    QCOPY(&v, YS__OBJ__get_pos(a));
    u8* p = (u8*)((StdObj*)a)->se;
    for (s32 i = 0; i < 2; i++, p += sizeof(YsSingletonSe)) YS__SINGLETON_SE__exec(p, &v);
    YS__OBJ___OVR_post_exec(a);
}

extern "C" {
struct Obj198 { u8 pad[1416]; u32 active : 1; };
Obj198* YS__OBJ__Each(Obj198*);
// Returns the next active object after the given one.
Obj198* obj_each_active(Obj198* p) {
    do {
        p = YS__OBJ__Each(p);
    } while (p != 0 && (u8)p->active == 0);
    return p;
}

// Finds the camera data with the given 4-character name in the object's resources.
s32 YS__STDOBJ__get_camera_data(u8* o, s8* b) {
    void* p = (void*)((StdObj*)o)->res.bar;
    u8* r;
    if (p && (r = bar_find_named(p, 22, b[0] | (b[1] << 8) | (b[2] << 16) | (b[3] << 24), 0)) != 0) return ((BarEntry*)r)->data;
    return 0;
}
}

// Starts a camera event from a standard object's camera data.
s32 YS__STDOBJ__start_camera(u8* stdObj, s8* a1, u32 a2, u32) asm("_Z24YS__STDOBJ__start_camerajjjj");
s32 YS__STDOBJ__start_camera(u8* stdObj, s8* a1, u32 a2, u32) {
    s32 cameraData = YS__STDOBJ__get_camera_data(stdObj, a1);
    u8* pax = (u8*)&((StdObj*)stdObj)->pax;
    u8* stdEvent = func_001050d8(176);
    YS__EVENT__EVENT(stdEvent, 11, cameraData);
    ((StdEvent*)stdEvent)->pax = pax;
    if (a2 != 0) {
        YS__EVENT__set_camera_target(stdEvent, a2);
    }
    return YS__EVENT__start(stdEvent);
}

namespace YS {
class STDOBJ {
public:
    void show_picture(int);
    void set_special_command(int);
    void hook_command_image();
};
}

// Shows a picture layout from a standard object's files.
void YS::STDOBJ::show_picture(int a) {
    StdObj* p = (StdObj*)((u8*)this);
    BarEntry* v = (BarEntry*)bar_find_nth(p->res.bar, 46, 0);
    dk__Layout__create(v->data, a);
}

void YS__STDOBJ__reset_special_command(u8* p, u32, u32, u32) asm("_Z33YS__STDOBJ__reset_special_commandjjjj");

// Sets object special command `cmd`: resets the old one, reads the command data from the
// object's resource file and gives it to the player's command menu.
void YS::STDOBJ::set_special_command(int cmd)
{
    u8* self = (u8*)this;
    ((void (*)(u8*))YS__STDOBJ__reset_special_command)(self);
    YsObjRes* sub = &((StdObj*)self)->res;
    BarEntry* r1 = (BarEntry*)bar_find_named((void*)sub->bar, 24, ID4(str_tag_comd2), 0);
    void* h = (void*)sub->bar;
    u32 a = r1->data;
    BarEntry* r2 = (BarEntry*)bar_find_named(h, 25, ID4(str_tag_comd2), 0);
    u8* o = ys_player->command;
    YS__PLAYER_COMMAND__set_special_command(o, cmd, a, r2->data, self);
    recom_release_and_init(o + 2552);
    ((StdObj*)self)->flags_10c |= 0x800;
    ((StdObj*)self)->special_cmd_count += 1;
}

// Removes the special command this object gave the player and lowers its count.
void YS__STDOBJ__reset_special_command(u8* p, u32, u32, u32)
{
    if (((StdObj*)p)->flags_10c & 0x800) {
        u8* o = ys_player->command;
        ((void (*)(void*))(*(void***)o)[6])(o);
        ((StdObj*)p)->special_cmd_count -= 1;
        ((StdObj*)p)->flags_10c &= ~0x800;
    }
}

// Hooks a standard object's command image: finds the BAR entries of types 24 and 25 with the
// command image name and passes their data to dk__COMMAND_DRAW__setCommandImage.
void YS::STDOBJ::hook_command_image()
{
    u8* p = (u8*)this;
    YsObjRes* q = &((StdObj*)p)->res;
    BarEntry* r1 = (BarEntry*)bar_find_named((void*)q->bar, 24, Key4(str_tag_comd2), 0);
    u32 k2 = Key4(str_tag_comd2);
    void* o = (void*)q->bar;
    u32 a = r1->data;
    u32 b = ((BarEntry*)bar_find_named(o, 25, k2, 0))->data;
    dk__COMMAND_DRAW__setCommandImage(a, b);
}

extern "C" {
void YS__STDOBJ__reset_command_image(void) { dk__COMMAND_DRAW__resetCommandImage(); }

// Sets sound effect `i` of a standard object to id*1000+v, using the object's own sound
// bank when `id` is 0.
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
    ((YsSingletonSe*)e)->id = val;
}

typedef void (*Fn80)(u8*, u32, u32, u8*, u32);
// Turns on an attack's collision for a motion part when its bits allow.
void YS__STDOBJ__motion_attack_on(u8* p, u32 a, u32 b, u32 c)
{
    u8* q = ((StdObj*)p)->attack_bits;
    if (bitset_test(q, b) || !bitset_test_after_count(q, b)) {
        YS__COLLISION_FLAG__enable(((StdObj*)p)->collision_flag, b);
        (*(Fn80*)((u8*)((StdObj*)p)->vt + 80))(p, a, b, p, c);
    }
}
}
