/*
 * System overview: the simple status window in the menus (Tz::SimpleStat).
 * What it does in the game: UpdateNum updates the numbers (level, HP, MP and their maximums) for up
 *   to four members and scales the bars; Loop runs the window each frame; isExist is true while any
 *   of its sprites is still registered; simple_stat_anim_is_current checks a sprite's sequence; a
 *   helper maps a key to a value in a static id table.
 * Globals: simple_stat_table, simple_stat_sprite, simple_stat_work.
 * Connections: YI::SEQUENCE, YS::MESSAGE and the dk_obj2d sprites. Build: -fmove-all-movables.
 */
// Linked unit 0x0027e920-0x0027ee48 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../harata/libdk/sprite_obj.h"
#include "simple_stat_structs.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../tozawa/cmenu_ability.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../tozawa/cmenu_tutorial.hpp"
#include "../tozawa/cmenu_selector.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../harata/libdk/obj2d.hpp"
#include "../tozawa/cmenu_config.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../tozawa/simple_stat.hpp"

// 0027e920 (was src/anon/batch_w3769_mam.cpp)
namespace n0027e920 {
// Built with -fmove-all-movables: the two 5116 constants each inner loop's start offset is
// multiplied by stay in their own saved registers (s6/s7) hoisted out of the outer loop.
struct E27A { u8 d[0x1b4]; };
struct E27B { u8 d[0x198]; };
struct O27 { E27A a; E27B b[5]; E27A c[6]; u8 pad[24]; };
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
extern void* simple_stat_sprite asm("simple_stat_sprite");
extern O27* simple_stat_work asm("simple_stat_work");
/*TARGET 0027e920*/
// Returns the first nonzero dk_obj2d_is_registered result over simple_stat_sprite and, for each of the four
// entries of simple_stat_work, its a, b[0], b[1]/b[3], b[2]/b[4], then c[0]/c[3] .. c[2]/c[5].
s32 Tz__SimpleStat__isExist(void) asm("Tz__SimpleStat__isExist");
// Returns the first nonzero dk_obj2d_is_registered result over simple_stat_sprite and, for each of the four
// entries of simple_stat_work, its a, b[0], b[1]/b[3], b[2]/b[4], then c[0]/c[3] .. c[2]/c[5].
s32 Tz__SimpleStat__isExist(void)
{
    s32 i, j;
    s32 r = dk_obj2d_is_registered(simple_stat_sprite);
    for (i = 0; i < 4 && r == 0; i++) {
        r = dk_obj2d_is_registered(&simple_stat_work[i].a);
        if (r == 0) r = dk_obj2d_is_registered(&simple_stat_work[i].b[0]);
        for (j = 0; j < 2 && r == 0; j++) {
            r = dk_obj2d_is_registered(&simple_stat_work[i].b[j + 1]);
            if (r == 0) r = dk_obj2d_is_registered(&simple_stat_work[i].b[j + 3]);
        }
        for (j = 0; j < 3 && r == 0; j++) {
            r = dk_obj2d_is_registered(&simple_stat_work[i].c[j]);
            if (r == 0) r = dk_obj2d_is_registered(&simple_stat_work[i].c[j + 3]);
        }
    }
    return r;
}
}  // namespace n0027e920

// 0027ea78 (was src/anon/auto80_199_queue.cpp)
namespace n0027ea78 {
// Simple status: returns true if the sprite shows the sequence of the current entry.
/*TARGET 0027ea78*/
u32 simple_stat_anim_is_current(void) asm("_Z27simple_stat_anim_is_currentv");
u32 simple_stat_anim_is_current(void) {
    dk_obj2d_is_registered(simple_stat_sprite);
    u32 v = ((DkSprite*)simple_stat_sprite)->anim;
    s32 i = (s32)simple_stat_index;
    s32 off = i * 6;
    SimpleStatEnt* p = (SimpleStatEnt*)((u32)&simple_stat_table + off);
    s32 y = (s32)p->field_4;
    return ((v ^ (u32)y) == 0);
}
}  // namespace n0027ea78

// 0027ead0 (was src/anon/batch_w20.cpp)
namespace n0027ead0 {
void func_0028da70(void*, s32) asm("func_0028da70");
extern u8* simple_stat_sprite asm("simple_stat_sprite");
extern s8 simple_stat_index asm("simple_stat_index");
struct E374050 { u8 pad[4]; s16 v; };
extern E374050 simple_stat_table[] asm("simple_stat_table");
/*TARGET 0027ead0*/
void Tz__SimpleStat__Loop(void) asm("Tz__SimpleStat__Loop");
void Tz__SimpleStat__Loop(void) {
    func_0028da70(simple_stat_sprite, simple_stat_table[simple_stat_index].v);
}
}  // namespace n0027ead0

// 0027eb10 (was src/anon/batch_w1606.cpp)
namespace n0027eb10 {
struct Ent { u8 pad0[0x694]; u8 g0[0x82c - 0x694]; u8 g1[0x13e4 - 0x82c]; char s0[8]; char s1[8]; char s2[8]; };
struct Sub { u8 pad[0xf]; u8 lv; };
struct Obj {
    s32 hp; s32 hpmax; u8 pad8[0x180 - 8]; s32 mp; s32 mpmax;
    u16 a188; u16 a18a; u16 a18c; u16 a18e; u8 pad190[0x1b0 - 0x190]; u8 b1b0; u8 b1b1;
    u8 pad1b2[0x244 - 0x1b2]; Sub* sub;
};
s32 func_00281100(s32) asm("func_00281100");
Obj* func_00281180(s32, s32) asm("func_00281180");
void YS__MESSAGE__Sprintf(char*, const char*, ...) asm("YS__MESSAGE__Sprintf");
void YI__SEQUENCE__SetScaleY(f32, u8*) asm("YI__SEQUENCE__SetScaleY");
extern s32 cm_top_party_info asm("cm_top_party_info");
extern Ent* simple_stat_work asm("simple_stat_work");
extern u8 D_0035f24d asm("D_0035f24d");
extern s8 D_0035f24e asm("D_0035f24e");
extern char str_d_simple_stat[] asm("str_d_simple_stat");
extern char str_d_slash_d_simple_stat[] asm("str_d_slash_d_simple_stat");
// Updates the numbers in the simple stat window (level, HP, MP and their maximums) and
// scales the bars.
/*TARGET 0027eb10*/
void Tz__SimpleStat__UpdateNum(void) asm("Tz__SimpleStat__UpdateNum");
void Tz__SimpleStat__UpdateNum(void) {
    s32 n = D_0035f24e == 4 ? func_00281100(cm_top_party_info) : 1;
    s32 i;
    for (i = 0; i < n; i++) {
        s32 k = D_0035f24e;
        if (k == 4) k = i;
        Obj* o = func_00281180(cm_top_party_info, k);
        switch (D_0035f24d) {
        case 0:
            YS__MESSAGE__Sprintf((char*)(i * 5116 + (u32)simple_stat_work + 0x13e4), str_d_simple_stat, o->sub->lv);
            { s32 hm = o->hpmax; YS__MESSAGE__Sprintf((char*)(i * 5116 + (u32)simple_stat_work + 0x13ec), str_d_slash_d_simple_stat, o->hp, hm); }
            YS__MESSAGE__Sprintf((char*)(i * 5116 + (u32)simple_stat_work + 0x13f4), str_d_slash_d_simple_stat, o->mp, o->mpmax);
            YI__SEQUENCE__SetScaleY((f32)o->hp / (f32)o->hpmax, simple_stat_work[i].g0);
            YI__SEQUENCE__SetScaleY((f32)o->mp / (f32)o->mpmax, simple_stat_work[i].g1);
            break;
        case 1:
            YS__MESSAGE__Sprintf((char*)(i * 5116 + (u32)simple_stat_work + 0x13e4), str_d_simple_stat, o->a188);
            break;
        case 2:
            YS__MESSAGE__Sprintf((char*)(i * 5116 + (u32)simple_stat_work + 0x13e4), str_d_simple_stat, o->a18c);
            break;
        case 3:
            YS__MESSAGE__Sprintf((char*)(i * 5116 + (u32)simple_stat_work + 0x13e4), str_d_simple_stat, o->a18a);
            break;
        case 4:
            YS__MESSAGE__Sprintf((char*)(i * 5116 + (u32)simple_stat_work + 0x13e4), str_d_simple_stat, o->a18e);
            break;
        case 5:
            YS__MESSAGE__Sprintf((char*)(i * 5116 + (u32)simple_stat_work + 0x13e4), str_d_simple_stat, o->b1b1);
            YI__SEQUENCE__SetScaleY((f32)o->b1b0 / 100.0f, simple_stat_work[i].g0);
            break;
        }
    }
}
}  // namespace n0027eb10

// 0027ed48 (was src/anon/batch_w80.cpp)
namespace n0027ed48 {
// ---- unit 15 (good27e.cpp)
struct U15_IdMap { s16 val; s16 key; };
struct U15_IdMapTbl { U15_IdMap e[15]; };
extern const U15_IdMapTbl D_00374008 asm("D_00374008");
// Returns the value mapped to `key` in a static id table, or -1.
/*TARGET 0027ed48*/
s32 copy_static_data(s32 key) asm("copy_static_data");
s32 copy_static_data(s32 key) {  // copy_static_data
    U15_IdMapTbl t = D_00374008;
    s32 i;
    s32 r = -1;
    for (i = 0; t.e[i].key >= 0; i++) {
        if (t.e[i].key == key) { r = t.e[i].val; break; }
    }
    return r;
}
}  // namespace n0027ed48

