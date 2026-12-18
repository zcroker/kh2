/*
 * System overview: the tutorial window and the menu mode base.
 * What it does in the game: shows a tutorial window (the help screens that explain a new
 * system) inside the menu framework, and the base menu::Mode that starts, initialises and
 * finalises a menu mode.
 * Main classes: menu::TutorialWidget (draw, update, isClose), menu::Mode (initialize, start,
 * finalize, get).
 * Globals: menu_tutorial_widget_vtable (0x363820) and the Mode vtable (0x363840).
 * Connections: YS::WINDOW_TUTORIAL and YS::WINDOW_BASE (the window drawing), menu::Widget,
 * GAME_MODE (current mode), PROC__start.
 */
#include "../common/types.h"
#include "../anon/unit_001abb28_structs.hpp"

// menu::TutorialWidget and menu::Mode (0x2ee588-0x2ee8a8). The vtables are at 0x363820
// (TutorialWidget) and 0x363840 (Mode); the constructors store vtable + 8.
extern u8 menu_tutorial_widget_vtable[];
extern u8 menu_mode_vtable[];

extern "C" {
void menu__Widget__ctor(void*);  // obj_ctor_3637e0 (base class constructor)
void YS__WINDOW_TUTORIAL__WINDOW_TUTORIAL(void*, s32);
void YS__WINDOW_BASE__update(void*);
void YS__WINDOW_BASE__close(void*);
void YS__WINDOW_TUTORIAL__draw(void*);
u32 GAME_MODE__getCurrent(void*);
void PROC__start(void*);
u32 func_001031b0(void);
void func_0014c9d8(s32, void*);
void func_0014df88(void);
void func_0014e0d8(void);
void zero_global_byte(void);
}

struct TutorialPos { s32 x, y; };
struct TutorialArg { s16 a, b; };
struct TASK;

// Game mode object returned by GAME_MODE__getCurrent (same layout as field_mode /
// gumi_battle_mode): only the word at 0x1c is known (set to 2 / 1 here).
struct GameModeObj {
    u8 pad_0x0[0x1c];
    s32 field_1c;  // 0x1c
};
typedef char check_GameModeObj_field_1c[(offsetof(GameModeObj, field_1c) == 0x1c) ? 1 : -1];

namespace menu {

struct TutorialWidget {
    u8 base[36];
    s32 state;  // 36
    s32 id;     // 40
    u8 widget[0x80];  // 44
    TutorialWidget(s32 a);
    s32 update();
    void draw(TutorialPos, TutorialArg);
};

// Tutorial widget constructor: builds the widget, sets its vtable and creates the tutorial window for the given
// id.
TutorialWidget::TutorialWidget(s32 a) {
    menu__Widget__ctor(this);
    id = a;
    state = 0;
    *(u32*)this = (u32)menu_tutorial_widget_vtable;
    YS__WINDOW_TUTORIAL__WINDOW_TUTORIAL(widget, a);
}

static inline bool is_phase(u8* w, s32 p) { return ((YsWindow*)w)->state == p; }

// Tutorial window update: once the window reaches phase 3 it starts closing, and once it
// reaches phase 7 the state becomes 2 (done). Always returns 1.
s32 TutorialWidget::update() {
    u8* w = widget;
    YS__WINDOW_BASE__update(w);
    switch (state) {
    case 0:
        if (is_phase(w, 3)) {
            YS__WINDOW_BASE__close(w);
            state = 1;
        }
        break;
    case 1:
        if (is_phase(w, 7)) state = 2;
        break;
    }
    return 1;
}

void TutorialWidget::draw(TutorialPos, TutorialArg) {
    YS__WINDOW_TUTORIAL__draw(widget);
}

}  // namespace menu

extern "C" u32 menu__TutorialWidget__isClose(menu::TutorialWidget* w) {  // obj_state_is_2
    return w->state == 2;
}

namespace menu {

struct Mode {
    u32 vptr;  // 0
    u32 f4;
    u8 f8;
    u8 pad9[11];
    u32 f14, f18, f1c, f20, f24, f28;
    u32 task;  // 44
    Mode();
    void start();
    void initialize(TASK*);
    void finalize();
};

// Menu mode constructor: fills in the default mode values and sets the menu mode vtable.
Mode::Mode() {
    f4 = 0;
    f8 = 77;
    f14 = 2;
    f1c = 0;
    f18 = 0x222e0;
    f20 = 0;
    f24 = 0;
    f28 = 4096;
    vptr = (u32)menu_mode_vtable;
}

}  // namespace menu

extern "C" menu::Mode* menu__Mode__get(void);

namespace menu {

// Tutorial mode start: remembers its task, starts the process and stores the current menu mode.
void Mode::start() {
    task = GAME_MODE__getCurrent(this);
    PROC__start(this);
    menu__Mode__get()->f4 = func_001031b0();
}

// Game mode init: pauses the menus and sets up the display for this mode.
void Mode::initialize(TASK* t) {
    func_0014c9d8(1, t);
    func_0014df88();
    func_0014e0d8();
    if (task) ((GameModeObj*)task)->field_1c = 2;
}

void Mode::finalize() {
    zero_global_byte();
    if (task) ((GameModeObj*)task)->field_1c = 1;
}

}  // namespace menu

// The menu mode object (0x1e2c088). This file's static initialiser (0x2ee850) constructs it;
// _GLOBAL__I_D_01e2c088 (0x2ee888) is its .ctors entry.
menu::Mode D_01e2c088;

extern "C" menu::Mode* menu__Mode__get(void) {  // get_data_1e2c088
    return &D_01e2c088;
}
