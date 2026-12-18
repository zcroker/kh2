/*
 * System overview: battle object "acts" (YS::ACT), second part of the yasui/libys battle objects.
 * What it does in the game: the act task runs queued shouts (up to 64), each heard by every object
 *   at once or after a random delay; Init clears the shout list and starts the task; end ends all
 *   acts and deletes the script VMs; can_control is true when a battle object can take player
 *   control (action table, not locked, not in a fresh damage motion); another check looks at the
 *   owner's parent and jump state.
 * Globals: ys_act_shout_list. Build: plain -O2.
 */
#include "../common/types.h"
#include "../yasui/libys/obj_obj.h"

// yasui/libys battle objects, second part (0x188550-0x188848; plain -O2, unlike the first part).

// ==== from src/anon/batch_w100.cpp
namespace src0 {
}
namespace w100_a11 { 
struct E11 { u32 a; u32 b; f32 t; }; }
namespace src0 {
}
namespace w100_a11 { extern E11 ys_act_shout_list[64] asm("ys_act_shout_list"); }
namespace src0 {
}
namespace w100_a11 { extern u32 rand_state asm("rand_state"); }
namespace src0 {
}
namespace w100_a11 { u8* YS__OBJ__Each(u8*) asm("YS__OBJ__Each"); }
namespace src0 {
}
namespace w100_a11 { void YS__ACT__listen(u8*, E11*) asm("YS__ACT__listen"); }
namespace src0 {

}

// 188550
namespace src0 {
using namespace w100_a11;
// Runs queued shouts (up to 64): each shout is heard by every object at once, or after a
// random delay up to its time. Clears the shout after use.
void YS__ACT__ExecTask(void) asm("YS__ACT__ExecTask");
void YS__ACT__ExecTask(void) {
    E11* e = ys_act_shout_list;
    s32 i;
    for (i = 0; i < 64; i++, e++) {
        u8* p;
        if (!e->a) return;
        p = 0;
        while ((p = YS__OBJ__Each(p)) != 0) {
            if (e->t <= 0.0f) {
                YS__ACT__listen(p + 768, e);
                continue;
            }
            u32 a = e->a, b = e->b;
            *(u32*)&((YsObj*)p)->listen_a = a;
            *(u32*)&((YsObj*)p)->listen_b = b;
            rand_state *= 0x10dcd;
            ((YsObj*)p)->listen_delay = (f32)rand_state * 2.3283064365386963e-10f * e->t;
        }
        e->a = 0;
    }
}
}

// ==== from src/anon/batch_w39.cpp
namespace src1 {
void func_00102788(u32, u32, u32, void (*)(void)) asm("func_00102788");


               
struct S188 { u32 a; u32 b; u32 c; };
extern S188 ys_act_shout_list[] asm("ys_act_shout_list");
extern u32 D_01c60bc0 asm("D_01c60bc0");
extern u32 ys_task_manager asm("ys_task_manager");
void YS__ACT__ExecTask(void) asm("YS__ACT__ExecTask");

}

// 188670
namespace src1 {
// Clears the act shout list and starts the act task.
void YS__ACT__Init(void) asm("YS__ACT__Init");
void YS__ACT__Init(void) {
    for (int i = 0; i < 64; i++) ys_act_shout_list[i].a = 0;
    D_01c60bc0 = 0;
    func_00102788(ys_task_manager, 0, 0, YS__ACT__ExecTask);
}
}

// ==== from src/anon/batch_w48.cpp
namespace src2 {
s32 func_001c0cd8(void*) asm("func_001c0cd8");
s32 YS__OBJ__is_jump(void*) asm("YS__OBJ__is_jump");

}

// 1886d0
namespace src2 {
// Returns 1 when the owner's parent has flag 0x200 clear and either func_001c0cd8 is set for it or
// it is not jumping.
s32 func_001886d0(u8* o) asm("func_001886d0");
s32 func_001886d0(u8* o) {
    s32 r = 0;
    if (func_001c0cd8(*(void**)(*(u8**)(o + 136) + 4)) != 0 || YS__OBJ__is_jump(*(void**)(*(u8**)(o + 136) + 4)) == 0) {
        u32 m = ((YsObj*)*(u8**)(*(u8**)(o + 136) + 4))->flags_160 & 0x200;
        r = m == 0;
    }
    return r;
}
}

// ==== from src/anon/tiny_jal_tail_wrappers.cpp
namespace src3 {
u32 func_00187b90() asm("func_00187b90");
u32 YS__VM__list_delete_all() asm("YS__VM__list_delete_all");

}

// 188738
namespace src3 {
// Ends all acts and deletes all script VMs.
u32 YS__ACT__end(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__ACT__end");
u32 YS__ACT__end(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = func_00187b90();
    return YS__VM__list_delete_all();
}
}

// ==== from src/anon/batch_w57.cpp
namespace src4 {


struct B156 { u8 p[140]; u32 table; u8 pad_0x90[8]; s32 field_98; u32 bit:1; };  // YS::ACT (YsAct) with flags_9c bit 0
u32 act_owner_has_battle_flag_40000(void) asm("act_owner_has_battle_flag_40000");
u32 YS__ACT__is_damage_motion(void*) asm("YS__ACT__is_damage_motion");

}

// 188758
namespace src4 {
// Returns 1 when a battle object can take player control: it has an action table, is not
// locked, and is not in a damage motion (or has been in it long enough).
u32 YS__ACT__can_control(B156* t) asm("YS__ACT__can_control");
u32 YS__ACT__can_control(B156* t) {
    u32 r = 0;
    if (t->table) {
        u8 b = t->bit;
        if (!b) {
            if (!act_owner_has_battle_flag_40000()) {
                if (t->field_98 >= 300 || !YS__ACT__is_damage_motion(t)) r = 1;
            }
        }
    }
    return r;
}
}

// ==== from src/anon/tiny_auto80_queue.cpp
namespace src5 {
extern u8 ys_act_shout_list asm("ys_act_shout_list");

}

// 1887d8
namespace src5 {
// Static init of the action file: clears the 64-entry shout list.
void YS__ACT__static_init_destruct(u32 a0, u32 a1) asm("YS__ACT__static_init_destruct");
void YS__ACT__static_init_destruct(u32 a0, u32 a1) {
    if (a1 == 0xffffu) {
        if (a0 == (u32)1u) {
            u32* p = (u32*)(u32)&ys_act_shout_list;
            for (s32 i = (s32)63; i != -1; i = i - 1) {
                *p = 0u;
                p = (u32*)((u32)p + (s32)12);
            }
        }
    }
}
}

// ==== from src/anon/tiny_wrappers_more.cpp
namespace src6 {
u32 YS__ACT__static_init_destruct(u32, u32, u32, u32) asm("YS__ACT__static_init_destruct");

}

// 188828
namespace src6 {
u32 YS__ACT__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__ACT__static_init");
u32 YS__ACT__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__ACT__static_init_destruct(0x00000001u, 0x0000ffffu, a2, a3);
}
}

