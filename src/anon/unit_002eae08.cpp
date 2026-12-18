/*
 * System overview: an object action (Ts::ACTION_CARD), probably the movement of a card-like or
 *   flying object.
 * What it does in the game: Ts::ACTION_CARD::calc_movement returns the object's movement vector for
 *   the frame, and SetSpec stores seven tuning parameters (speeds and limits); two small helpers
 *   write parameters into the object.
 * Globals: the seven parameters at 0x3634e8 (one set by the static initialiser).
 * Connections: YS::OBJ (the game object base).
 */
#include "../common/types.h"
#include "../yasui/libys/obj_obj.h"
typedef unsigned int u128 __attribute__((mode(TI)));

// 128-bit vector with an asm self-checked assignment (non-POD: returned via hidden pointer)
struct Vec128 {
    u128 q;
    Vec128() {}
    Vec128(const Vec128& o) : q(o.q) {}
    Vec128& operator=(const Vec128& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
};

static inline f32 angle_pi_over_8() { return 0.392699063f; }

// Seven parameters at 0x3634e8-0x363503. D_003634f0 is set by this file's static initialiser
// (0x2eaee8, called by _GLOBAL__I_D_003634e8 at 0x2eaf18, a .ctors entry).
// YS::OBJ as seen by the YS::ACTION_CARD methods below.
struct TsCardObj : YsObj {
    u8 pad_0x9b4[0xabc - 0x9b4];
    u32 flags_abc;             // 0xabc
};
typedef char check_TsCardObj_flags_abc[((u32)&((TsCardObj*)0)->flags_abc == 0xabc) ? 1 : -1];

extern "C" {
f32 D_003634e8 = 4.0f;
f32 D_003634ec = 4.0f;
f32 D_003634f0 = angle_pi_over_8();
f32 D_003634f4 = 0.95f;
f32 D_003634f8 = 0.01f;
f32 D_003634fc = 100.0f;
f32 D_00363500 = 3.0f;

Vec128 kn__MotionPrototype0__calcLimitValue(u32, f32, f32);
Vec128 action_adjust_height_to_floor(u32, Vec128*, f32, f32);

/* ---- 002ead98 (gap): action method, sets flag 0x1000, clears the velocity, loads the default params ---- */
// The param stores use the cast form (*(f32*)&o->f): as plain field stores gcc reorders them.
void func_002ead98(u32, TsCardObj* o) {
    o->flags_abc |= 0x1000;
    asm volatile("vsub.xyzw $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(o->vel) : "memory");
    *(f32*)&o->move_speed_1 = D_003634e8;
    *(f32*)&o->move_speed_2 = D_003634ec;
    *(f32*)&o->turn_speed = D_003634f0;
}

/* ---- 002eadd8 (gap): action method, clears flag 0x1000, loads params from the table at +300 ---- */
void func_002eadd8(u32, TsCardObj* o) {
    union UF { u32 u; };
    ((UF*)&o->flags_abc)->u &= ~0x1000;
    f32* t = o->param_f;
    *(f32*)&o->move_speed_1 = t[0];
    *(f32*)&o->move_speed_2 = t[1];
    *(f32*)&o->turn_speed = t[3];
}

/* ---- 002eae08 ---- */
Vec128* Ts__ACTION_CARD__calc_movement(Vec128* out, u32 a1, u32 a2) {
    *out = kn__MotionPrototype0__calcLimitValue(a2, D_003634f4, 1.0f - D_003634f8);
    *out = action_adjust_height_to_floor(a2, out, D_003634fc, D_00363500);
    return out;
}

/* ---- 002eaea8 ---- */
void Ts__ACTION_CARD__SetSpec(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g) {
    D_003634e8 = a; D_003634ec = b; D_003634f0 = c; D_003634f4 = d;
    D_003634f8 = e; D_003634fc = f; D_00363500 = g;
}
}
