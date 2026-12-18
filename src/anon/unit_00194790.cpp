/*
 * System overview: area info (YS::AREAINFO), battle camera data and the hang (ledge) action check.
 * What it does in the game: reads the per-area info flags (indoor, glow, monochrome, no shadow,
 * known, show the navigation map) and sets the area BGM; gives the battle camera data; tests
 * whether an object can grab and hang from a ledge; keeps small id sets and an id history.
 * Main functions: YS::AREAINFO (Init, Get, IsIndoor, IsGlow, IsMonochrome, IsNoShadow,
 * IsKnown, IsShowNavimap, SetBgm), YS::BATTLE::GetCameraData, YS::ACTION_HANG (Check, end),
 * YS::HISTORY (set, next), YS::SPEC constructor, idset256_* helpers.
 * Connections: system init calls (YS::PREF, YS::MAGIC, YS::BATTLE, YS::PRIZETABLE SysInit).
 */
// Linked unit 0x194790-0x195c80 (YS, after the previous file's I/D stubs at 0x194750/0x194770):
// area info, battle camera data, queue/solver wrappers, the climb/ledge test (0x1958d0).
// Gap functions written: 0x1949f8, 0x195318, 0x195778 (C2 copy of the 0x1957e8 ctor),
// 0x195c08.
// Flags: -G0 -fno-strict-aliasing (old _nsa copies 0x1955a8).
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/menu_sound.hpp"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "../yasui/libys/obj_obj.h"

// Set of up to 256 16-bit ids (idset256_*; 0x208 bytes).
struct IdSet256 {
    u32 field_0;        // 0x0
    u32 field_4;        // 0x4
    u16 ids[256];       // 0x8
};
// Four id sets and a word (idset_group_*).
struct IdSetGroup {
    IdSet256 sets[4];   // 0x0
    u32 field_820;      // 0x820
    u32 field_824;      // 0x824
};
// Parameter block behind ys_pref_player (fields seen in this unit).
struct U194790Pref {
    u8 pad_0x0[0x14];
    f32 field_14;       // 0x14 copied into YS::SPEC word 4
};
YS_OBJ_CHECK(IdSet256, ids, 0x8);
typedef char check_IdSet256_size[(sizeof(IdSet256) == 0x208) ? 1 : -1];
YS_OBJ_CHECK(IdSetGroup, field_824, 0x824);
YS_OBJ_CHECK(U194790Pref, field_14, 0x14);

// ---- 00194790 from src/anon/tiny.cpp
namespace n00194790 {
void sys_table_set_arif(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18sys_table_set_arifjjjj");
extern u8 sys_arif asm("sys_arif");
void sys_table_set_arif(u32 a0, u32 a1, u32 a2, u32 a3) {
    *(u32*)((u32)&sys_arif) = (u32)a0;
}
}  // namespace n00194790

// ---- 001947a0 from src/anon/tiny_jal_tail_wrappers.cpp
namespace n001947a0 {
u32 _Z17ctarget0_00194980v() asm("_Z13func_00194980v");
u32 YS__AREAINFO__SetBgm() asm("_Z20YS__AREAINFO__SetBgmv");
u32 _ZN2YS8AREAINFO4InitEv(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_001947a0jjjj");
extern u8 D_01c61af5 asm("D_01c61af5");
// Area info init: clears a flag, sets up the area targets and starts the area music.
u32 _ZN2YS8AREAINFO4InitEv(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u;
    *(u8*)((u32)&D_01c61af5) = (u8)0u;
    r2 = _Z17ctarget0_00194980v();
    return YS__AREAINFO__SetBgm();
}
}  // namespace n001947a0

// ---- 001947c0 from src/anon/batch_w46.cpp
namespace n001947c0 {
u8* YS__AREAINFO__Get(s32 a, s32 b, u32, u32) asm("_Z17YS__AREAINFO__Getjjjj");
struct E194 { u16 n; u16 off; };
struct T194 { u32 pad; s32 n; E194 e[1]; };
extern u8 area_current asm("area_current");
extern T194* sys_arif asm("sys_arif");
// Returns the area info record of area `a` in world `b` (current area or world when
// negative), or 0.
u8* YS__AREAINFO__Get(s32 a, s32 b, u32, u32) {
    u8* g = &area_current;
    if (a < 0) a = g[1];
    if (b < 0) b = g[0];
    if (b >= 0) {
        T194* t = sys_arif;
        if (b < t->n && a >= 0 && a < t->e[b].n) return (u8*)t + t->e[b].off + a * 64;
    }
    return 0;
}
}  // namespace n001947c0

// ---- 00194830 from src/anon/batch_w25.cpp
namespace n00194830 {
u32 YS__AREAINFO__test_bit(u32, u32, u32, u32) asm("_Z22YS__AREAINFO__test_bitjjjj");
u32* YS__AREAINFO__Get(u32, u32, u32, u32) asm("YS__AREAINFO__Get");
// Tests a bit of an area info entry.
u32 YS__AREAINFO__test_bit(u32 a, u32 b, u32 c, u32 d) {
    u32* r = YS__AREAINFO__Get(a, b, c, d);
    if (r) {
        if (*r & (1 << c)) return 1;
        return 0;
    }
    return 0;
}
}  // namespace n00194830

// ---- 00194878 from src/anon/tiny_auto80_fptr4.cpp
namespace n00194878 {
u32 _Z22YS__AREAINFO__test_bitjjjj(u32, u32, u32, u32) asm("_Z22YS__AREAINFO__test_bitjjjj");
// Returns whether the area is flagged as known (visited).
u32 YS__AREAINFO__IsKnown(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21YS__AREAINFO__IsKnownjjjj");
u32 YS__AREAINFO__IsKnown(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r6 = 0u;
    u32 (*fp_call4_00194830)(u32, u32, u32, u32) = _Z22YS__AREAINFO__test_bitjjjj;
    r2 = fp_call4_00194830(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00194878

// ---- 00194898 from src/anon/tiny_auto80_fptr4.cpp
namespace n00194898 {
u32 _Z22YS__AREAINFO__test_bitjjjj(u32, u32, u32, u32) asm("_Z22YS__AREAINFO__test_bitjjjj");
// Returns 1 if the current area is indoors.
u32 YS__AREAINFO__IsIndoor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22YS__AREAINFO__IsIndoorjjjj");
u32 YS__AREAINFO__IsIndoor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r4 = (u32)((s32)0u + (-1));
    r5 = (u32)((s32)0u + (-1));
    r6 = (u32)((s32)0u + (1));
    u32 (*fp_call4_00194830)(u32, u32, u32, u32) = _Z22YS__AREAINFO__test_bitjjjj;
    r2 = fp_call4_00194830(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00194898

// ---- 001948c0 from src/anon/tiny_auto80_fptr4.cpp
namespace n001948c0 {
u32 _Z22YS__AREAINFO__test_bitjjjj(u32, u32, u32, u32) asm("_Z22YS__AREAINFO__test_bitjjjj");
// Returns whether the area is flagged as monochrome.
u32 YS__AREAINFO__IsMonochrome(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26YS__AREAINFO__IsMonochromejjjj");
u32 YS__AREAINFO__IsMonochrome(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r6 = (u32)((s32)0u + (2));
    u32 (*fp_call4_00194830)(u32, u32, u32, u32) = _Z22YS__AREAINFO__test_bitjjjj;
    r2 = fp_call4_00194830(r4, r5, r6, r7);
    return r2;
}
}  // namespace n001948c0

// ---- 001948e0 from src/anon/tiny_auto80_fptr4.cpp
namespace n001948e0 {
u32 _Z22YS__AREAINFO__test_bitjjjj(u32, u32, u32, u32) asm("_Z22YS__AREAINFO__test_bitjjjj");
// Area info: returns whether the current area has the "no shadow" flag set.
u32 _ZN2YS8AREAINFO10IsNoShadowEv(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_001948e0jjjj");
u32 _ZN2YS8AREAINFO10IsNoShadowEv(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r4 = (u32)((s32)0u + (-1));
    r5 = (u32)((s32)0u + (-1));
    r6 = (u32)((s32)0u + (3));
    u32 (*fp_call4_00194830)(u32, u32, u32, u32) = _Z22YS__AREAINFO__test_bitjjjj;
    r2 = fp_call4_00194830(r4, r5, r6, r7);
    return r2;
}
}  // namespace n001948e0

// ---- 00194908 from src/anon/tiny_auto80_fptr4.cpp
namespace n00194908 {
u32 _Z22YS__AREAINFO__test_bitjjjj(u32, u32, u32, u32) asm("_Z22YS__AREAINFO__test_bitjjjj");
// Returns 1 if the current area has the glow flag.
u32 YS__AREAINFO__IsGlow(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20YS__AREAINFO__IsGlowjjjj");
u32 YS__AREAINFO__IsGlow(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r4 = (u32)((s32)0u + (-1));
    r5 = (u32)((s32)0u + (-1));
    r6 = (u32)((s32)0u + (4));
    u32 (*fp_call4_00194830)(u32, u32, u32, u32) = _Z22YS__AREAINFO__test_bitjjjj;
    r2 = fp_call4_00194830(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00194908

// ---- 00194930 from src/anon/batch_w50.cpp
namespace n00194930 {
extern u8 area_current[] asm("area_current");
extern u8 save_data[] asm("save_data");
u8* YS__AREAINFO__Get(u32, u32) asm("YS__AREAINFO__Get");
void ys_area_bgm_set(void*) asm("ys_area_bgm_set");
void YS__AREAINFO__SetBgm(void) asm("YS__AREAINFO__SetBgm");
void YS__AREAINFO__SetBgm(void) {
    u8* v = YS__AREAINFO__Get(area_current[1], area_current[0]);
    ys_area_bgm_set(v + save_data[area_current[0] + 9196] * 4 + 16);
}
}  // namespace n00194930

// ---- 00194980 from src/anon/batch_w2363.cpp
namespace n00194980 {
struct Entry2363 { u8 pad[50]; u16 id; };
extern u8 D_01c61af4 asm("D_01c61af4");
Entry2363* ctarget_001947c0_w2363(s32 a, s32 b) asm("_Z17YS__AREAINFO__Getjjjj");
s32 has_ansem_entry_w2363(u32 id) asm("_ZN2Tz6JmInfo13HasAnsemEntryEj");
// Checks only the first entry of the current table: stores 1 in D_01c61af4 when its id is nonzero
// and it is owned, else 0.
void ctarget0_00194980(void) asm("_Z17ctarget0_00194980v");
void ctarget0_00194980(void)
{
    u8 found = 0;
    Entry2363* e = ctarget_001947c0_w2363(-1, -1);

    while (e->id != 0 && has_ansem_entry_w2363(e->id) > 0) {
        found = 1;
        break;
    }
    D_01c61af4 = found;
}
}  // namespace n00194980

// ---- 001949d0 from src/anon/auto200_999.cpp
namespace n001949d0 {
extern u8 D_01c61af4 asm("D_01c61af4");
extern u8 D_01c61af5 asm("D_01c61af5");
// Returns whether the area shows the navigation map.
u32 YS__AREAINFO__IsShowNavimap() asm("_Z27YS__AREAINFO__IsShowNavimapv");
u32 YS__AREAINFO__IsShowNavimap() {
    u32 ret = 0;
    if (D_01c61af4 != 0) {
        ret = D_01c61af5 < 1;
    }
    return ret;
}
}  // namespace n001949d0

// ---- 001949f8 gap: set flag byte 0x1c61af5
namespace n001949f8 {
extern u8 D_01c61af5 asm("D_01c61af5");
void func_001949f8() asm("func_001949f8");
void func_001949f8() { D_01c61af5 = 1; }
}  // namespace n001949f8

// ---- 00194a08 from src/anon/tiny_jal_wrappers.cpp
namespace n00194a08 {
u32 YS__AREAINFO__Get(u32, u32, u32, u32) asm("_Z17YS__AREAINFO__Getjjjj");
// Returns a byte of the current area's info.
u32 ys_areainfo_current_byte52(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26ys_areainfo_current_byte52jjjj");
u32 ys_areainfo_current_byte52(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r4 = (u32)((s32)0u + (-1));
    r5 = (u32)((s32)0u + (-1));
    r2 = YS__AREAINFO__Get(r4, r5, r6, r7);
    r2 = (u32)(*(u8*)((u32)r2 + (s32)(52)));
    return r2;
}
}  // namespace n00194a08

// ---- 00194a30 from src/anon/batch_wcx2.cpp
namespace n00194a30 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
struct VA14;
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
struct V2e8d08 {
    f32 x, y, z, w;
    V2e8d08() {}
    V2e8d08& operator=(const V2e8d08& o) { if (this != &o) QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
struct BarEnt194a30 { u32 f0; u32 f4; void* data; };
void* func_001b1490__194a30(void*) asm("YS__DATABUFF__ReadBar");
BarEnt194a30* bar_find_named__194a30(void*, s32, s32, s32) asm("bar_find_named");
BarEnt194a30* bar_find_nth__194a30(void*, s32, s32) asm("bar_find_nth");
void Tz__IShopInfo__SetDataPtr__194a30(void*) asm("Tz__IShopInfo__SetDataPtr");
extern void* ys_system_data_file_name asm("ys_system_data_file_name");
extern void* ys_battle_data_file_name asm("ys_battle_data_file_name");
extern void* ys_system_data_file asm("ys_system_data_file");
extern void* ys_battle_data_file asm("ys_battle_data_file");
void YS__WEAPON_ENTRY__SysInit__194a30(void*) asm("YS__WEAPON_ENTRY__SysInit");
void YS__WEAPON_MSET__SysInit__194a30(void*) asm("YS__WEAPON_MSET__SysInit");
void sys_table_set_arif__194a30(void*) asm("sys_table_set_arif");
void sys_table_set_atkp__194a30(void*) asm("sys_table_set_atkp");
void YS__PRIZETABLE__Init__194a30(void*) asm("YS__PRIZETABLE__Init");
void YS__MAGIC__SysInit__194a30(void*) asm("YS__MAGIC__SysInit");
void sys_table_set_item__194a30(void*) asm("sys_table_set_item");
void sys_table_set_trsr__194a30(void*) asm("sys_table_set_trsr");
void sys_table_set_memt__194a30(void*) asm("sys_table_set_memt");
void sys_table_set_ftst__194a30(void*) asm("sys_table_set_ftst");
void sys_table_set_vtbl__194a30(void*) asm("sys_table_set_vtbl");
void YS__ITEMPIC__Init__194a30(void*) asm("YS__ITEMPIC__Init");
void sys_table_set_lvup__194a30(void*) asm("sys_table_set_lvup");
void sys_table_set_cmd__194a30(void*) asm("sys_table_set_cmd");
void sys_table_set_bons__194a30(void*) asm("sys_table_set_bons");
void sys_table_set_btlv__194a30(void*) asm("sys_table_set_btlv");
void sys_table_set_lvpm__194a30(void*) asm("sys_table_set_lvpm");
void sys_table_set_patn__194a30(void*) asm("sys_table_set_patn");
void sys_table_set_sklt__194a30(void*) asm("sys_table_set_sklt");
void sys_table_set_plrp__194a30(void*) asm("sys_table_set_plrp");
void func_001ce1a0__194a30(void*) asm("YS__PREF__Init");
void sys_table_set_rcct__194a30(void*) asm("sys_table_set_rcct");
void sys_table_set_evtp__194a30(void*) asm("sys_table_set_evtp");
void sys_table_set_limt__194a30(void*) asm("sys_table_set_limt");
void sys_table_set_vbrt__194a30(void*) asm("sys_table_set_vbrt");
void sys_table_set_fmlv__194a30(void*) asm("sys_table_set_fmlv");
void sys_table_set_sumn__194a30(void*) asm("sys_table_set_sumn");
void sys_table_set_stop__194a30(void*) asm("sys_table_set_stop");
void sys_table_set_ptya__194a30(void*) asm("sys_table_set_ptya");
void sys_table_set_enmp__194a30(void*) asm("sys_table_set_enmp");
extern char str_tag_pref[] asm("str_tag_pref");
extern char str_tag_rcct[] asm("str_tag_rcct");
extern char str_tag_cmd[] asm("str_tag_cmd");
extern char str_tag_went[] asm("str_tag_went");
extern char str_tag_wmst[] asm("str_tag_wmst");
extern char str_tag_arif[] asm("str_tag_arif");
extern char str_tag_item[] asm("str_tag_item");
extern char str_tag_trsr[] asm("str_tag_trsr");
extern char str_tag_memt[] asm("str_tag_memt");
extern char str_tag_ftst[] asm("str_tag_ftst");
extern char str_tag_ipic[] asm("str_tag_ipic");
extern char str_tag_sklt[] asm("str_tag_sklt");
extern char str_tag_evtp[] asm("str_tag_evtp");
extern char str_tag_atkp[] asm("str_tag_atkp");
extern char str_tag_ptya[] asm("str_tag_ptya");
extern char str_tag_enmp[] asm("str_tag_enmp");
extern char str_tag_przt[] asm("str_tag_przt");
extern char str_tag_vtbl[] asm("str_tag_vtbl");
extern char str_tag_lvup[] asm("str_tag_lvup");
extern char str_tag_bons[] asm("str_tag_bons");
extern char str_tag_btlv[] asm("str_tag_btlv");
extern char str_tag_lvpm[] asm("str_tag_lvpm");
extern char str_tag_patn[] asm("str_tag_patn");
extern char str_tag_plrp[] asm("str_tag_plrp");
extern char str_tag_limt[] asm("str_tag_limt");
extern char str_tag_sumn[] asm("str_tag_sumn");
extern char str_tag_magc[] asm("str_tag_magc");
extern char str_tag_vbrt[] asm("str_tag_vbrt");
extern char str_tag_fmlv[] asm("str_tag_fmlv");
extern char str_tag_stop[] asm("str_tag_stop");
static inline s32 Tag194a30(char* s) { return s[0] | (s[1] << 8) | (s[2] << 16) | (s[3] << 24); }
// One-time setup of the battle system: finds the battle tables in the system archive
// (reaction commands, commands, weapons and so on) and registers them.
void YS__BATTLE__SysInit(void) asm("YS__BATTLE__SysInit");
void YS__BATTLE__SysInit(void)
{
    void* b;
    BarEnt194a30* e;
    ys_system_data_file = b = func_001b1490__194a30(ys_system_data_file_name);
    func_001ce1a0__194a30(bar_find_named__194a30(b, 1, Tag194a30(str_tag_pref), 0)->data);
    sys_table_set_rcct__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_rcct), 0)->data);
    sys_table_set_cmd__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_cmd), 0)->data);
    YS__WEAPON_ENTRY__SysInit__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_went), 0)->data);
    YS__WEAPON_MSET__SysInit__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_wmst), 0)->data);
    sys_table_set_arif__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_arif), 0)->data);
    sys_table_set_item__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_item), 0)->data);
    sys_table_set_trsr__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_trsr), 0)->data);
    sys_table_set_memt__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_memt), 0)->data);
    sys_table_set_ftst__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_ftst), 0)->data);
    YS__ITEMPIC__Init__194a30(bar_find_named__194a30(b, 25, Tag194a30(str_tag_ipic), 0)->data);
    e = bar_find_nth__194a30(b, 41, 0);
    if (e && e->data) Tz__IShopInfo__SetDataPtr__194a30(e->data);
    sys_table_set_sklt__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_sklt), 0)->data);
    sys_table_set_evtp__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_evtp), 0)->data);
    ys_battle_data_file = b = func_001b1490__194a30(ys_battle_data_file_name);
    sys_table_set_atkp__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_atkp), 0)->data);
    sys_table_set_ptya__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_ptya), 0)->data);
    sys_table_set_enmp__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_enmp), 0)->data);
    YS__PRIZETABLE__Init__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_przt), 0)->data);
    sys_table_set_vtbl__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_vtbl), 0)->data);
    sys_table_set_lvup__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_lvup), 0)->data);
    sys_table_set_bons__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_bons), 0)->data);
    sys_table_set_btlv__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_btlv), 0)->data);
    sys_table_set_lvpm__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_lvpm), 0)->data);
    sys_table_set_patn__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_patn), 0)->data);
    sys_table_set_plrp__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_plrp), 0)->data);
    sys_table_set_limt__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_limt), 0)->data);
    sys_table_set_sumn__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_sumn), 0)->data);
    YS__MAGIC__SysInit__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_magc), 0)->data);
    sys_table_set_vbrt__194a30(bar_find_named__194a30(b, 1, Tag194a30(str_tag_vbrt), 0)->data);
    sys_table_set_fmlv__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_fmlv), 0)->data);
    sys_table_set_stop__194a30(bar_find_named__194a30(b, 2, Tag194a30(str_tag_stop), 0)->data);
}
}  // namespace n00194a30

// ---- 00195318 gap: read word 0x1c61af8
namespace n00195318 {
extern u32 ys_system_data_file asm("ys_system_data_file");
u32 func_00195318() asm("func_00195318");
u32 func_00195318() { return ys_system_data_file; }
}  // namespace n00195318

// ---- 00195328 from src/anon/tiny_auto80_queue.cpp
namespace n00195328 {
u32 bar_find_nth(...) asm("bar_find_nth");
u32 _ZN2YS6BATTLE13GetCameraDataEi(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_00195328jjjjjjjj");
extern u8 ys_battle_data_file asm("ys_battle_data_file");
// Returns the battle camera data entry `a0` (type 22) from the battle data file, or 0.
u32 _ZN2YS6BATTLE13GetCameraDataEi(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r6 = r4;
    r5 = (u32)((s32)0u + (22));
    r4 = *(u32*)((u32)&ys_battle_data_file);
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bar_find_nth)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = 0u;
    if (r2 != 0u) {
        r15 = *(u32*)((u32)r2 + (s32)(8));
    }
    r2 = r15;
    return r2;
}
}  // namespace n00195328

// ---- 00195360 from src/anon/batch_w2376.cpp
namespace n00195360 {
struct Rec_195360 { u8 pad[8]; s32 v; };
struct Pair_195360 { s32 a, b; };
Rec_195360* bar_find_named(s32, s32, s32, s32) asm("bar_find_named");
extern s32 ys_battle_data_file asm("ys_battle_data_file");
extern s8 str_tag_lmgg[] asm("str_tag_lmgg");
static inline s32 tag_195360(const s8* s) { return s[0] | (s[1] << 8) | (s[2] << 16) | (s[3] << 24); }
static inline Rec_195360* find_195360(s32 g, s32 id) { return bar_find_named(g, id, tag_195360(str_tag_lmgg), 0); }
// Reads two area info values (records 0x18 and 0x19) into a pair.
void area_info_get_pair_18_19(Pair_195360* out) asm("area_info_get_pair_18_19");
void area_info_get_pair_18_19(Pair_195360* out) {
    Rec_195360* a = find_195360(ys_battle_data_file, 0x18);
    Rec_195360* b = find_195360(ys_battle_data_file, 0x19);
    s32 x = a->v; s32 y = b->v;
    out->a = x; out->b = y;
}
}  // namespace n00195360

// ---- 00195430 from src/anon/tiny_auto80_queue.cpp
namespace n00195430 {
// Inits an id set: sets its first word to -1 and clears its count and its 256 u16 slots.
void _Z13idset256_initjjjj(u32 a0) asm("_Z13idset256_initj");
void _Z13idset256_initjjjj(u32 a0) {
    u32 t7 = (u32)-1;
    *(u32*)((u32)a0 + (s32)(4)) = 0u;
    *(u32*)((u32)a0 + (s32)(0)) = t7;
    u32 t6 = 255u;
    t7 = (u32)((s32)a0 + (8));
L0:
    *(u16*)((u32)t7 + (s32)(0)) = 0u;
    t6 = (u32)((s32)t6 + (-1));
    if ((s32)t6 >= 0) {
        t7 = (u32)((s32)t7 + (2));
        goto L0;
    }
}
}  // namespace n00195430

// ---- 00195468 from src/anon/batch_w22.cpp
namespace n00195468 {
// Returns the slot of the key in a 256-entry id set, or -1.
s32 idset256_find(u32, u32, u32, u32) asm("_Z13idset256_findjjjj");
s32 idset256_find(u32 a, u32 key, u32, u32) {
    s16* q = (s16*)(a + 8);
    for (s32 i = 0; i < 256; i++) {
        if (q[i] == (s32)key) return i;
    }
    return -1;
}
}  // namespace n00195468

// ---- 001954a0 from src/anon/batch_w27.cpp
namespace n001954a0 {
void idset256_add(u32, u32, u32, u32) asm("_Z12idset256_addjjjj");
s32 idset256_contains(void*) asm("idset256_contains");
s32 _Z13idset256_findjjjj(void*, u32) asm("_Z13idset256_findjjjj");
// Adds an id to a 256-entry id set if it is not already there and there is a free slot.
void idset256_add(u32 a, u32 b, u32, u32) {
    u8* p = (u8*)a;
    if (idset256_contains(p) == 0) {
        s32 i = _Z13idset256_findjjjj(p, 0);
        if (i >= 0) ((IdSet256*)p)->ids[i] = b;
    }
}
}  // namespace n001954a0

// ---- 001954f8 from src/anon/tiny_auto80_queue.cpp
namespace n001954f8 {
u32 _Z13idset256_findjjjj(...) asm("_Z13idset256_findjjjj");
// Removes an id from a 256-entry id set.
void _Z15idset256_removejjjj(u32 a0, u32 a1) asm("_Z15idset256_removejj");
void _Z15idset256_removejjjj(u32 a0, u32 a1) {
    u32 s0 = a0;
    s32 v0 = (s32)_Z13idset256_findjjjj(a0, a1);
    if (v0 >= 0) {
        u32 t7 = (u32)((u32)v0 << 1);
        t7 = (u32)(t7 + s0);
        *(u16*)((u32)t7 + (s32)(8)) = 0u;
    }
}
}  // namespace n001954f8

// ---- 00195530 from src/anon/tiny_jal_wrappers.cpp
namespace n00195530 {
u32 _Z13idset256_findjjjj(u32, u32, u32, u32) asm("_Z13idset256_findjjjj");
// Returns whether the id is in a 256-entry id set.
u32 idset256_contains(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17idset256_containsjjjj");
u32 idset256_contains(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = _Z13idset256_findjjjj(r4, r5, r6, r7);
    r2 = (u32)(~(0u | r2));
    r2 = (u32)(r2 >> 31);
    return r2;
}
}  // namespace n00195530

// ---- 00195558 from src/anon/batch_w52.cpp
namespace n00195558 {
void _Z13idset256_initjjjj(u8*) asm("_Z13idset256_initjjjj");
// Clears the four id sets of the group and its count.
void idset_group_init(u8* p) asm("idset_group_init");
void idset_group_init(u8* p) {
    u8* q;
    for (q = p; (s32)q < (s32)(p + 2080); q += 520) _Z13idset256_initjjjj(q);
    ((IdSetGroup*)p)->field_824 = 0;
}
}  // namespace n00195558

// ---- 001955a8 from src/anon/batch_w1832_nsa.cpp
namespace n001955a8 {
struct Entry1832 { s32 id; s32 time; u8 pad[0x200]; };
struct Cache1832 { Entry1832 e[4]; Entry1832* cur; s32 counter; };
extern u8 D_0032bae1 asm("D_0032bae1");
void _Z13idset256_initjjjj(Entry1832*) asm("_Z13idset256_initjjjj");
// Advances the history cache by `range`: moves the current entry and updates the timed
// ids.
void YS__HISTORY__next(Cache1832* c, s32 range) asm("YS__HISTORY__next");
void YS__HISTORY__next(Cache1832* c, s32 range) {
    Entry1832* e = c->e;
    Entry1832* found = 0;
    Entry1832* lru = c->e;
    u8 id = D_0032bae1;
    s32 i;
    c->cur = 0;
    for (i = 3; i >= 0; i--, e++) {
        if (e->id == id && e->time >= c->counter - range && (found == 0 || found->time < e->time)) {
            c->cur = e;
            found = e;
        }
        if (e->id < 0 || (lru->id >= 0 && e->time < lru->time)) lru = e;
    }
    if (found == 0) {
        c->cur = lru;
        _Z13idset256_initjjjj(lru);
        c->cur->id = id;
        found = c->cur;
    } else {
        for (i = 0; i < 4; i++) {
            if (c->e[i].time < found->time) { c->e[i].time++; found = c->cur; }
        }
    }
    found->time = c->counter++;
}
}  // namespace n001955a8

// ---- 001956d0 from src/anon/tiny_wrappers_more.cpp
namespace n001956d0 {
u32 _Z12idset256_addjjjj(u32, u32, u32, u32) asm("_Z12idset256_addjjjj");
u32 YS__HISTORY__set(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z16YS__HISTORY__setjjjj");
u32 YS__HISTORY__set(u32 a0, u32 a1, u32 a2, u32 a3) {
    return _Z12idset256_addjjjj(((u32)(*(u32*)((u32)(a0) + 2080u))), a1, a2, a3);
}
}  // namespace n001956d0

// ---- 001956e8 from src/anon/tiny_wrappers_more.cpp
namespace n001956e8 {
u32 _Z15idset256_removejjjj(u32, u32, u32, u32) asm("_Z15idset256_removejjjj");
u32 idset_group_remove(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18idset_group_removejjjj");
u32 idset_group_remove(u32 a0, u32 a1, u32 a2, u32 a3) {
    return _Z15idset256_removejjjj(((u32)(*(u32*)((u32)(a0) + 2080u))), a1, a2, a3);
}
}  // namespace n001956e8

// ---- 00195700 from src/anon/tiny_auto80_fptr4.cpp
namespace n00195700 {
u32 idset256_contains(u32, u32, u32, u32) asm("_Z17idset256_containsjjjj");
// Returns whether the id is in the area's group id set.
u32 idset_group_contains(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20idset_group_containsjjjj");
u32 idset_group_contains(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r4 = *(u32*)((u32)r4 + (s32)(2080));
    u32 (*fp_call4_00195530)(u32, u32, u32, u32) = idset256_contains;
    r2 = fp_call4_00195530(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00195700

// ---- 00195720 from src/anon/tiny_wrappers_more.cpp
namespace n00195720 {
u32 _Z13idset256_initjjjj(u32, u32, u32, u32) asm("_Z13idset256_initjjjj");
u32 idset_group_clear_current(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z25idset_group_clear_currentjjjj");
u32 idset_group_clear_current(u32 a0, u32 a1, u32 a2, u32 a3) {
    return _Z13idset256_initjjjj(((u32)(*(u32*)((u32)(a0) + 2080u))), a1, a2, a3);
}
}  // namespace n00195720

// ---- 00195738 from src/anon/tiny.cpp
namespace n00195738 {
void idset_groups_init_all(void*) asm("_Z21idset_groups_init_allPv");
void ys_trap_idset_groups_init(BD_VALUE* bd) asm("_Z25ys_trap_idset_groups_initP8BD_VALUE");
void ys_trap_idset_groups_init(BD_VALUE* bd) { idset_groups_init_all(bd); }
}  // namespace n00195738

// ---- 00195750 from src/anon/batch_w2.cpp
namespace n00195750 {
extern u8 ys_unit_group_table[] asm("ys_unit_group_table");
extern u8 fieldobj_mark_history[] asm("fieldobj_mark_history");
void idset_group_init(void*) asm("idset_group_init");
void idset_groups_init_all(void) asm("idset_groups_init_all");
void idset_groups_init_all(void) {
    idset_group_init(ys_unit_group_table);
    idset_group_init(fieldobj_mark_history);
}
}  // namespace n00195750

// ---- 00195778 gap: C2 copy of the ctor at 0x1957e8
namespace n00195778 {
union U195 { u8* p; f32 f; };
extern U195 ys_pref_player asm("ys_pref_player");
// Same as YS__SPEC__SPEC: fills a spec block with the default values and one value from
// the player preferences.
void func_00195778(f32* p) asm("func_00195778");
void func_00195778(f32* p) {
    p[0] = 2.0f;
    p[1] = 8.0f;
    p[2] = 160.0f;
    p[3] = 0.19634955f;
    p[4] = ((U194790Pref*)ys_pref_player.p)->field_14;
    p[6] = 0.95f;
    p[5] = 0;
    p[7] = 0;
    p[8] = 0;
}
}  // namespace n00195778

// ---- 001957e8 from src/anon/batch_w40.cpp
namespace n001957e8 {
union U195 { u8* p; f32 f; };
extern U195 ys_pref_player asm("ys_pref_player");
// Fills a spec block with default values (sizes 2, 8, 160, an angle of about 11 degrees,
// a 0.95 factor) and copies one value from the player preferences.
void YS__SPEC__SPEC(f32* p) asm("YS__SPEC__SPEC");
void YS__SPEC__SPEC(f32* p) {
    p[0] = 2.0f;
    p[1] = 8.0f;
    p[2] = 160.0f;
    p[3] = 0.19634955f;
    p[4] = ((U194790Pref*)ys_pref_player.p)->field_14;
    p[6] = 0.95f;
    p[5] = 0;
    p[7] = 0;
    p[8] = 0;
}
}  // namespace n001957e8

// ---- 00195858 from src/anon/batch_w48.cpp
namespace n00195858 {
f32* YS__PREF__Party(u32) asm("_Z15YS__PREF__Partyj");
u32 YS__PREF__Player(u32) asm("_Z16YS__PREF__Playerj");
// Copies party movement settings (speeds and related values) for character `a1` into a
// work block.
void u_call4_00195858(u32 a0, u32 a1, u32, u32) asm("_Z16u_call4_00195858jjjj");
void u_call4_00195858(u32 a0, u32 a1, u32, u32) {
    f32* o = (f32*)a0;
    *(f32**)(o + 7) = YS__PREF__Party(a1);
    *(f32**)(o + 8) = (f32*)YS__PREF__Player(a1);

    f32* m = *(f32**)(o + 7);
    o[0] = m[0];
    o[1] = m[1];
    o[2] = m[2];
    o[3] = m[3];
    o[5] = m[8];
    o[6] = m[10];
}
}  // namespace n00195858

// ---- 001958d0 from src/anon/batch_w1618.cpp
namespace n001958d0 {
struct W1618V {
    f32 x, y, z, w;
    W1618V() {}
    W1618V(const W1618V& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    W1618V& operator=(const W1618V& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    W1618V operator-(const W1618V& b) const {
        W1618V r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    W1618V operator+(const W1618V& b) const {
        W1618V r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    W1618V operator*(f32 s) const {
        W1618V r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(this), "f"(s) : "$8", "memory");
        return r;
    }
    f32 length() const {
        f32 len;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
    f32 normalize() {
        f32 len;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
} __attribute__((aligned(16)));

struct W1618Box {
    f32 mn[3];
    f32 mx[3];
    W1618Box();
};

// Climb/ledge parameters (pointer at obj+0x12c).
struct W1618Ledge { u8 pad[0x10]; f32 drop; f32 minHeight; };
// Collision body at obj+0x590.
struct W1618Body { u8 pad[0x20]; f32 radius; };
// Global collision settings (ys_pref_player).
struct W1618Cfg { u8 pad[8]; f32 below; f32 above; f32 margin; };
struct W1618Flags { u64 lo:33; u64 noStep:1; u64 hi:30; };

struct W1618Obj;
struct W1618Obj {
    bool canStep() const { return !f600.noStep; }
    u8 pad0[0x10c];
    u32 flags;
    u8 pad110[0x12c - 0x110];
    W1618Ledge* ledge;
    u8 pad130[0x590 - 0x130];
    W1618Body body;
    u8 pad5b4[0x600 - 0x5b4];
    W1618Flags f600;
    u8 pad608[0xb34 - 0x608];
    u8 colB34[4];
};

// BGM slot table at 0x347d30 (16 bytes per slot).
struct W1618Bgm { s32 f0; s32 id; s32 vol; u32 flags; };
// Sequence/stream request filled from a slot.
struct W1618Req { u32 f0; s32 handle; s32 id; s32 slot; void* alloc; };

extern W1618Cfg* ys_pref_player asm("ys_pref_player");
void W1618Box_init(W1618Box*) asm("_ZN2dk6Aabbox4initEv");
void W1618Box_set(W1618Box*, f32, f32, f32, f32, f32, f32) asm("_ZN2dk6Aabbox3setEffffff");
W1618V* YS__OBJ__get_pos(W1618Obj*) asm("YS__OBJ__get_pos");
W1618V YS__OBJ__get_dir(W1618Obj*) asm("YS__OBJ__get_dir");
s32 dk__Octree__getDanglePoint(W1618V*, W1618Box*, W1618V*, W1618V*, W1618V*, W1618V*, u8*) asm("dk__Octree__getDanglePoint");
f32 W1618_get_step_height(W1618Obj*) asm("_ZN2YS3OBJ15get_step_heightEv");
bool YS__OBJ__check_hang(W1618Obj*, const W1618V&) asm("YS__OBJ__check_hang");
void W1618_set_dir(W1618Obj*, const W1618V&) asm("_ZN2YS3OBJ7set_dirERKN2kn7FVectorE");
void W1618_set_pos(W1618Obj*, const W1618V&) asm("_ZN2YS3OBJ7set_posERKN2kn7FVectorE");
void W1618_change_action(W1618Obj*, s32) asm("_ZN2YS3OBJ13change_actionENS_6ACTION2IDE");
inline W1618Box::W1618Box() { W1618Box_init(this); }
// Checks whether an object can grab a ledge (hang): looks for a ledge point in front of
// it in the octree, checks the step height and, if found, sets its position, direction
// and the hang action. Returns true if it starts hanging.
bool YS__ACTION_HANG__Check(W1618Obj* o) asm("YS__ACTION_HANG__Check");
bool YS__ACTION_HANG__Check(W1618Obj* o) {
    W1618V pos;
    W1618V hit;
    W1618V d;
    W1618V dir;
    W1618V ea;
    W1618V eb;
    W1618Box box;
    W1618Ledge* l = o->ledge;
    if (!l || l->minHeight == 0.0f || (o->flags & 0x4000)) return 0;
    f32 drop = l->drop;
    W1618Body* b = &o->body;
    f32 r = b->radius + ys_pref_player->margin;
    pos = *YS__OBJ__get_pos(o);
    pos.y -= drop;
    W1618Box_set(&box, pos.x - r, pos.y - ys_pref_player->below, pos.z - r,
                 pos.x + r, pos.y + ys_pref_player->above, pos.z + r);
    dir = YS__OBJ__get_dir(o);
    if (!dk__Octree__getDanglePoint(&pos, &box, &hit, &ea, &eb, &dir, o->colB34)) return 0;
    if (hit.y < box.mn[1] || box.mx[1] < hit.y) return 0;
    if (o->canStep()) {
        if (W1618_get_step_height(o) - hit.y < l->minHeight) return 0;
    }
    d = hit - pos;
    d.y = 0.0f;
    if (r < d.length()) return 0;
    d = eb - ea;
    d.y = 0.0f;
    d.normalize();
    dir.x = -d.z;
    dir.y = 0.0f;
    dir.z = d.x;
    d = dir * -b->radius;
    d.y = drop;
    if (!YS__OBJ__check_hang(o, hit + d)) return 0;
    W1618_set_dir(o, dir);
    W1618_set_pos(o, hit + d);
    W1618_change_action(o, 2);
    return 1;
}
}  // namespace n001958d0

// ---- 00195c08 gap
namespace n00195c08 {
void YS__MOTION__start_2(u8*, u32, f32, f32) asm("YS__MOTION__start_2");
void dk__DangleCamera__create() asm("dk__DangleCamera__create");
void func_00195c08(u8*, u8* o) asm("func_00195c08");
void func_00195c08(u8*, u8* o) {
    YS__MOTION__start_2(o + 320, 7, 0.0f, 0.0f);
    if (((YsObj*)o)->flags_588 & 0x80) dk__DangleCamera__create();
}
}  // namespace n00195c08

// ---- 00195c58 from src/anon/batch_w1727.cpp
namespace n00195c58 {
void dk__DangleCamera__destroy(void*) asm("dk__DangleCamera__destroy");
void YS__ACTION_HANG__end(void* a0, YsObj* obj) asm("YS__ACTION_HANG__end");
void YS__ACTION_HANG__end(void* a0, YsObj* obj) {
    if (obj->flags_588 & 0x80) dk__DangleCamera__destroy(a0);
}
}  // namespace n00195c58

