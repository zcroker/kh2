/*
 * System overview: the party member models on the camp menu Party page.
 * What it does in the game: Tz::CmParty::SetupPartyObj creates or updates the 3D models of the
 *   party members (sync, projection and position adjustments from an entry table) and reuses the
 *   slot of an old member when one is found.
 * Connections: Tz::MenuObj (menu model objects), camp_menu_lay, cm_party_work, cm_top_party_info.
 * Globals: the .rodata table at 0x373814-0x373878.
 */
// Linked unit 0x0026c140-0x0026c450 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include <stdarg.h>
#include "../tozawa/cmenu_equip.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/cmenu_party.hpp"
#include "../tozawa/cmenu_selector.hpp"
#include "../tozawa/cmenu_slbase.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../tz/ui_accessors.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../tozawa/cmenu_custom.hpp"

// 0026c140 (was src/anon/batch_w1611.cpp)
namespace n0026c140 {
struct O26c;
struct V26c { void* f[6]; void (*draw)(O26c*, s32, s32, s32, s32, s32, s32); };
struct O26c { V26c* vt; };
extern u8* cm_party_work asm("cm_party_work");
extern s32 cm_top_party_info asm("cm_top_party_info");
extern u8 D_0035f0f0 asm("D_0035f0f0");
extern s32 camp_menu_lay_unit_image asm("camp_menu_lay_unit_image");
extern s32 camp_menu_lay_unit_seq asm("camp_menu_lay_unit_seq");
extern s32 camp_menu_lay asm("camp_menu_lay");
O26c* func_00287dc0(void) asm("func_00287dc0");
s32 dk_obj2d_is_registered(O26c*) asm("dk_obj2d_is_registered");
void func_0023d808(O26c*, s32) asm("func_0023d808");
void Tz__MenuObj__SetSyncPos(O26c*, s32) asm("Tz__MenuObj__SetSyncPos");
s32 get_entry20_field16(s32, s32) asm("get_entry20_field16");
void func_00138c78(void*, s32*, s32*) asm("func_00138c78");
void Tz__MenuObj__SetProjectionPos(O26c*, s32, s32, s32) asm("Tz__MenuObj__SetProjectionPos");
void Tz__MenuObj__SetAdjustPos(O26c*, s32, s32, s32) asm("Tz__MenuObj__SetAdjustPos");
void func_0023e9c8(O26c*, s32, void*) asm("func_0023e9c8");
s32 cmparty_find_old_member_slot(s32) asm("cmparty_find_old_member_slot");
s32 func_00281538(s32, s32) asm("func_00281538");
s32 Tz__MenuObj__isActive(O26c*, s32) asm("Tz__MenuObj__isActive");
s32 party_info_entry_field4(s32, s32) asm("party_info_entry_field4");
s32 func_00281238(s32, s32) asm("func_00281238");
void func_0023e858(f32, O26c*, s32) asm("func_0023e858");
void func_0023e8b8(f32, O26c*, s32) asm("func_0023e8b8");
void func_0023e8d8(f32, O26c*, s32) asm("func_0023e8d8");
s32 func_002811b0(s32, s32) asm("func_002811b0");
void Tz__MenuObj__SetHidePartAll(O26c*, s32, s32, s32) asm("Tz__MenuObj__SetHidePartAll");
void store_byte_2912(O26c*, s32, s32) asm("store_byte_2912");
void Tz__MenuObj__SetColor(O26c*, s32, s32, s32, s32, s32) asm("Tz__MenuObj__SetColor");
void func_0028d8c0(void*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void Tz__MenuObj__SetDelaySprite(O26c*, s32, void*) asm("Tz__MenuObj__SetDelaySprite");
// Creates or updates the party member models on the camp menu Party page: sets their
// sync, projection and adjust positions from the entry table.
/*TARGET 0026c140*/
void Tz__CmParty__SetupPartyObj(void) asm("Tz__CmParty__SetupPartyObj");
void Tz__CmParty__SetupPartyObj(void) {
    s32 x, y;
    s32 i;
    u8 flag = 0;
    O26c* o = func_00287dc0();
    if (!dk_obj2d_is_registered(o)) {
        func_0023d808(o, 0x7545);
        Tz__MenuObj__SetSyncPos(o, 1);
        y = 0;
        x = 0;
        for (i = 0; i < 4; i++) {
            if (get_entry20_field16(cm_top_party_info, i)) {
                func_00138c78(cm_party_work + i * 0x1b4 + 0x7f8, &x, &y);
                Tz__MenuObj__SetProjectionPos(o, i, 0, 0x8a);
                Tz__MenuObj__SetAdjustPos(o, i, (s16)x, (s16)(y - 0x8a));
                func_0023e9c8(o, i, cm_party_work + i * 0x1b4 + 0x7f8);
            }
        }
    }
    y = 0;
    x = 0;
    for (i = 0; i < 4; i++) {
        s32 c = 16;
        s32 id = cmparty_find_old_member_slot(i);
        if (!get_entry20_field16(cm_top_party_info, id)) continue;
        if (!func_00281538(cm_top_party_info, id) || Tz__MenuObj__isActive(o, id)) {
            if (!func_00281538(cm_top_party_info, id)) flag = 1;
            continue;
        }
        if (i != 0 && party_info_entry_field4(cm_top_party_info, id) == 3) c = 15;
        o->vt->draw(o, id, func_00281238(cm_top_party_info, id) | 0x20000000, 0x8b, 2, 0, 0x8a);
        func_0023e858(-100.0f, o, id);
        func_0023e8b8(0.0f, o, id);
        func_0023e8d8(0.0f, o, id);
        if (func_002811b0(cm_top_party_info, id) == 8) Tz__MenuObj__SetHidePartAll(o, id, 20, 32);
        store_byte_2912(o, id, c);
        Tz__MenuObj__SetColor(o, id, 96, 96, 96, -1);
        if (D_0035f0f0) {
            func_0028d8c0(cm_party_work + id * 0x198 + 0x198, c, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 125, -1, 0);
            Tz__MenuObj__SetDelaySprite(o, id, cm_party_work + id * 0x198 + 0x198);
        }
    }
    D_0035f0f0 = flag;
}
}  // namespace n0026c140

// .rodata 0x373814-0x373878
extern const u32 R_00373814[5] asm("D_00373814") __attribute__((aligned(4))) = { 0x2, 0x4, 0x80000000, 0xa, 0x0 };
extern const u32 R_00373828[1] asm("D_00373828") __attribute__((aligned(4))) = { 0x202020 };
extern const u32 R_0037382c[1] asm("D_0037382c") __attribute__((aligned(4))) = { 0x13e };
extern const u32 R_00373830[1] asm("D_00373830") __attribute__((aligned(4))) = { 0x13f };
extern const u32 R_00373834[1] asm("D_00373834") __attribute__((aligned(4))) = { 0x846b };
extern const u32 R_00373838[1] asm("D_00373838") __attribute__((aligned(4))) = { 0xbb88 };
extern const u32 R_0037383c[1] asm("D_0037383c") __attribute__((aligned(4))) = { 0x846e };
extern const u32 R_00373840[2] asm("D_00373840") __attribute__((aligned(4))) = { 0x846f, 0x0 };
extern const u32 R_00373848[4] asm("D_00373848") __attribute__((aligned(4))) = { 0x10000, 0x7b007b, 0x7b, 0x0 };
extern const u32 R_00373858[8] asm("D_00373858") __attribute__((aligned(4))) = { 0x0, 0x0, 0x84730000, 0x84758474, 0x84778476, 0x84798478, 0x847b847a, 0x847c0000 };

