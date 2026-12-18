/*
 * System overview (header): menu widget tree node (menu__Widget__*): children in a singly linked
 *   list (children.head .. children.tail through next), each child points back to its parent.
 * Used by: src/anon/unit_002ecdb0.cpp.
 * Types: MenuWidgetList, MenuWidget, ActObj2ecdb0, Effect2ed508, MenuMode, EffectSrc2ed508,
 *   Obj2edca0, Obj2eda10.
 */
#pragma once

#include "../global/task.h"
#include "../common/types.h"
#include <stddef.h>

#define U2ECDB0_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// menu widget tree node (menu__Widget__*): children in a singly linked list
// (children.head .. children.tail through next), each child points back to its parent.
struct MenuWidget;
struct MenuWidgetList {
    MenuWidget* head;         // 0x00 first child, 0 = no children
    MenuWidget* tail;         // 0x04 last child (append point)
};

struct MenuWidget {
    void* vtbl;               // 0x00 vtable pointer
    u32 flags;                // 0x04 bit 0 and bit 1: widget hidden (drawAll skips it)
    MenuWidgetList children;  // 0x08 child widget list
    s32 x;                    // 0x10 x offset relative to the parent (added up in drawAll)
    s32 y;                    // 0x14 y offset relative to the parent
    u8 col[4];                // 0x18 RGBA colour, multiplied into the parent colour in drawAll
    MenuWidget* parent;       // 0x1c parent widget, 0 for the root
    MenuWidget* next;         // 0x20 next sibling in the parent's children list
};
U2ECDB0_CHECK(MenuWidget, flags, 0x4);
U2ECDB0_CHECK(MenuWidget, children, 0x8);
U2ECDB0_CHECK(MenuWidget, parent, 0x1c);
U2ECDB0_CHECK(MenuWidget, next, 0x20);

// action object passed to the Ts__ACTION_* methods (second argument)
struct ActObj2ecdb0 {
    u8 pad_0x0[0x20];
    f32 vel[4];               // 0x20 (cleared with VU0)
    u8 pad_0x30[0xc0];
    f32 field_f0;             // 0xf0
    u8 pad_0xf4[0x1c];
    f32 field_110;            // 0x110
    f32 field_114;            // 0x114
    u8 pad_0x118[4];
    f32 field_11c;            // 0x11c
    u8 pad_0x120[8];
    f32 base_height;            // 0x128 (copied to 0xf0)
    f32* field_12c;           // 0x12c
};
U2ECDB0_CHECK(ActObj2ecdb0, vel, 0x20);
U2ECDB0_CHECK(ActObj2ecdb0, field_f0, 0xf0);
U2ECDB0_CHECK(ActObj2ecdb0, field_110, 0x110);
U2ECDB0_CHECK(ActObj2ecdb0, field_114, 0x114);
U2ECDB0_CHECK(ActObj2ecdb0, field_11c, 0x11c);
U2ECDB0_CHECK(ActObj2ecdb0, base_height, 0x128);
U2ECDB0_CHECK(ActObj2ecdb0, field_12c, 0x12c);

// effect object set up by Ts__TRINITY_SHOT_EFFECT__setup/Ts__TRINITY_SHOT_EFFECT__setup_2 and Ts__TRINITY_SHOT_EFFECT__init
struct Effect2ed508 {
    u8 pad_0x0[0x14];
    u8 field_14;              // 0x14
    u8 field_15;              // 0x15 (set from 0x58)
    u8 field_16;              // 0x16
    u8 pad_0x17[0x39];
    u32 field_50;             // 0x50
    u8 field_54;              // 0x54
    u8 pad_0x55[3];
    f32 life_timer;             // 0x58 (counts down, object ends below 0)
    f32 field_5c;             // 0x5c
    u32 field_60;             // 0x60
    u8 field_64[0x14];        // 0x64 (initialised by func_00190128)
    u32 field_78;             // 0x78
};
U2ECDB0_CHECK(Effect2ed508, field_14, 0x14);
U2ECDB0_CHECK(Effect2ed508, field_15, 0x15);
U2ECDB0_CHECK(Effect2ed508, field_16, 0x16);
U2ECDB0_CHECK(Effect2ed508, field_50, 0x50);
U2ECDB0_CHECK(Effect2ed508, field_54, 0x54);
U2ECDB0_CHECK(Effect2ed508, life_timer, 0x58);
U2ECDB0_CHECK(Effect2ed508, field_5c, 0x5c);
U2ECDB0_CHECK(Effect2ed508, field_60, 0x60);
U2ECDB0_CHECK(Effect2ed508, field_64, 0x64);
U2ECDB0_CHECK(Effect2ed508, field_78, 0x78);

// object returned by menu__Mode__get
struct MenuMode {
    void* vtbl;               // 0x00 vtable pointer
    u32 field_4;              // 0x04
    u8 pad_0x8[0x14];
    u32 field_1c;             // 0x1c
};
U2ECDB0_CHECK(MenuMode, field_4, 0x4);
U2ECDB0_CHECK(MenuMode, field_1c, 0x1c);

// source object passed to Ts__TRINITY_SHOT_EFFECT__setup/Ts__TRINITY_SHOT_EFFECT__setup_2
struct EffectSrc2ed508 {
    u8 pad_0x0[0x9f4];
    u32 field_9f4;            // 0x9f4
};
U2ECDB0_CHECK(EffectSrc2ed508, field_9f4, 0x9f4);


// object walked by Ts__OBJATTACH__Replace (YS__OBJ__Each)
struct Obj2edca0 {
    u8 pad_0x0[0x570];
    u32 field_570;            // 0x570 (compared with the key)
};
U2ECDB0_CHECK(Obj2edca0, field_570, 0x570);

// 4-byte object allocated in Ts__SKATEBOARDSCORE__Start and cleared by Ts__SKATEBOARDSCORE__ctor
struct Obj2eda10 {
    u32 field_0;              // 0x00
};
U2ECDB0_CHECK(Obj2eda10, field_0, 0x0);
