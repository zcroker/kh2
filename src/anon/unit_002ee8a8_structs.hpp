/*
 * The menu model view widget (menu::ObjWidget, 0x208 bytes): a menu::Widget that shows a 3D model
 * with a projection and a menu::Motion. menu::Motion (0x40 bytes) has a busy flag and a small
 * queue of up to four motion entries with write and read indexes. Used by unit_002ee8a8.cpp.
 */
// Struct layouts used by src/anon/unit_002ee8a8.cpp (menu::ObjWidget and its menu::Motion sequencer).
#ifndef UNIT_002EE8A8_STRUCTS_HPP
#define UNIT_002EE8A8_STRUCTS_HPP

#include "../common/types.h"
#include "unit_001085a8_structs.hpp"

#define U2EE8A8_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

struct VObj;
struct VObjVt { void* a; void* b; s32 (*get)(VObj*); };
struct VObj { VObjVt* vt; };

struct QEnt2ee8a8 { u32 id; f32 len; };
struct SeqQ2ee8a8 {
    s32 w[2];            // write index, read index
    QEnt2ee8a8 q[4];  // queued motion entries (up to 4)
};
// menu::Motion (0x40 bytes).
struct Seq2ee8a8 {
    u32 busy : 1;  // set while a motion is playing
    u32 rest : 31;  // remaining bits of the state word
    u8* user;            // +4
    VObj* src;           // +8
    u32 target;          // +12
    f32 t;               // +16
    f32 len;             // +20
    SeqQ2ee8a8 queue;    // +24
};

// menu::ObjWidget (0x208 bytes): a menu::Widget with a model, a projection, a matrix, a
// kn::DrawParam and a menu::Motion.
struct MenuObjWidget {
    u32 vt;                  // 0x000 vtable (menu_obj_widget_vtable)
    u8 pad_0x4[0x20];
    u32 field_24;            // 0x024 cleared by the constructor
    u32 model_no;            // 0x028 constructor argument a (passed to objdata vtable slots 9 and 10)
    u8 objdata[0x18];        // 0x02c YS::OBJDATA
    s32 model;               // 0x044 kn::ModelObj (made by objdata vtable slot 9)
    u8 pad_0x48[0x8];
    u8 projection[0x100];    // 0x050 kn::Projection
    f32 matrix[4][4];        // 0x150 identity; row 3 set to (0, 0, 500, 1)
    KnDrawParam draw;        // 0x190 kn::DrawParam
    Seq2ee8a8 motion;        // 0x1c8 menu::Motion
};
U2EE8A8_CHECK(MenuObjWidget, model_no, 0x28);
U2EE8A8_CHECK(MenuObjWidget, objdata, 0x2c);
U2EE8A8_CHECK(MenuObjWidget, model, 0x44);
U2EE8A8_CHECK(MenuObjWidget, projection, 0x50);
U2EE8A8_CHECK(MenuObjWidget, matrix, 0x150);
U2EE8A8_CHECK(MenuObjWidget, draw, 0x190);
U2EE8A8_CHECK(MenuObjWidget, motion, 0x1c8);
typedef char check_size_MenuObjWidget[(sizeof(MenuObjWidget) == 0x208) ? 1 : -1];

// YS::ANMATR range event (texture animation when type == 23).
struct AnmatrRangeEv {
    u8 pad_0x0[4];
    u8 type;                 // 0x4 event type (23 = texture animation)
    u8 pad_0x5;
    u16 texanm_id;             // 0x6 texanm id for type 23
};
// YS::ANMATR trigger event (sound effect when type == 8).
struct AnmatrTriggerEv {
    u8 pad_0x0[2];
    u8 type;                 // 0x2 event type (8 = sound effect)
    u8 pad_0x3;
    u16 se_hi;             // 0x4 se number / 1000
    u16 se_lo;             // 0x6 se number % 1000
};
U2EE8A8_CHECK(AnmatrRangeEv, texanm_id, 0x6);
U2EE8A8_CHECK(AnmatrTriggerEv, se_lo, 0x6);

#endif
