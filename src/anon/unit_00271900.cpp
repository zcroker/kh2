/*
 * System overview: the top list of the camp menu Customize page (Tz::CmCustom::CreateTopList).
 * What it does in the game: builds the 18 menu tiles, each a base sprite plus two overlays, laid
 *   out two per row.
 * Connections: camp_menu_lay and dk_obj2d_is_registered; the item lines are in unit_002713c8.cpp.
 */
// Linked unit 0x00271900-0x00271b78 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../tozawa/menu_sound.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../tozawa/cmenu_custom.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"

// 00271900 (was src/anon/batch_w3794_mam.cpp)
namespace n00271900 {
extern s32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern s32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern s32 camp_menu_lay asm("camp_menu_lay");
extern s32 D_0035ef6c asm("D_0035ef6c");
u8* func_00257770(void) asm("func_00257770");
void dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
s32 func_00257140(s32) asm("func_00257140");
void func_0028d980(u8*, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d980");
void func_0028d8c0(u8*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
s32 func_0023aa98(u8*) asm("func_0023aa98");
s32 func_0023aa78(u8*) asm("func_0023aa78");
s32 func_0023aa18(u8*) asm("func_0023aa18");
s32 func_0023aa38(u8*) asm("func_0023aa38");
void func_00139620(u8*) asm("func_00139620");
void func_00139688(u8*) asm("func_00139688");
void func_001395f8(u8*) asm("func_001395f8");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
void func_00138c10(u8*, s32) asm("func_00138c10");
struct Ent271900V { u8 p0[3808]; s32 f_ee0; };
/*TARGET 00271900*/
// Builds the 18 menu tiles: a base sprite plus two overlays per tile, laid out
// two per row.
void Tz__CmCustom__CreateTopList(void) asm("Tz__CmCustom__CreateTopList");
// Builds the 18 menu tiles: a base sprite plus two overlays per tile, laid out
// two per row.
void Tz__CmCustom__CreateTopList(void) {
    s32 i;
    u8* g = func_00257770();
    u8* e;
    dk_obj2d_is_registered(g);
    func_0028d8c0(g, 30013, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 140, 141, 100);
    i = 0;
    e = g;
    do {
        u8* p = e + 13840;
        u8* b = e + 13864;
        u8* q = e + 24304;
        u8* r = e + 3376;
        s32 w, h, x, y, id;
        func_0028d980(p, 30014, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 150, -1, -1, 100);
        w = func_0023aa98(b);
        h = func_0023aa78(b);
        x = func_0023aa18(b);
        y = func_0023aa38(b);
        func_00138c10(p, D_0035ef6c);
        func_00138c68(p, (i % 2) * w, (i++ / 2) * h);
        func_0028dcc0(p, g);
        func_00139688(p);
        func_00139620(p);
        id = func_00257140(0);
        func_0028d980(q, 30015, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, id, -1, -1, 100);
        func_0028dcc0(q, p);
        func_00139620(q);
        func_001395f8(q);
        func_0028d980(r, 30015, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, id, -1, -1, 100);
        func_0028dcc0(r, p);
        func_00138c68(r, x, y);
        func_00139620(r);
        func_001395f8(r);
        ((Ent271900V*)e)->f_ee0 = 1;
        e += 436;
    } while (i < 18);
}
}  // namespace n00271900

// 00271b58 (was src/anon/tiny_jal_tail_wrappers.cpp)
namespace n00271b58 {
u32 func_00270c70() asm("_Z13func_00270c70v");
u32 func_002713c8() asm("_Z13func_002713c8v");
/*TARGET 00271b58*/
// 0x0025d728: definition moved into src/anon/unit_002588e8.cpp

u32 func_00271b58(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00271b58jjjj");
// 0x0025d728: definition moved into src/anon/unit_002588e8.cpp

u32 func_00271b58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = func_00270c70();
    return func_002713c8();
}
}  // namespace n00271b58

