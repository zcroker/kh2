/*
 * System overview: weapons (YS::WEAPON and the weapon entry and moveset tables) and the enemy base
 *   class (YS::ENEMY).
 * What it does in the game: a weapon object attaches to its owner, appears with a fade-in, leaves
 *   and detaches, and its entry is looked up per character and weapon item; the enemy base sets up
 *   enemy flags, counts its timer before the battle update and checks Brave Form level gain on damage.
 * Main functions: YS::WEAPON::appear, is_equip, attack_combo_start, the leave and update steps,
 *   YS::WEAPON_ENTRY::Get, the YS::ENEMY constructors, enemy_new, YS::ENEMY::_OVR_pre_exec.
 * Globals: ys_weapon_entry_table, ys_weapon_mset_table, ys_enemy_vtable.
 * Connections: sits between unit_00183088.cpp and unit_00185d10.cpp in the YS::OBJ code.
 */
#include "../common/types.h"
#include "unit_001855e0_obj.h"  // YsWeapon, YsEnemy

// 0x1855e0-0x185d10: YS::OBJ, between src/anon/unit_00183088.cpp and src/anon/unit_00185d10.cpp: OBJ vtable
// entries (incl. the never-written 0x1855e0, 0x185658, 0x185688 and 0x185cb8) and helpers. Each function
// keeps the declarations of the source it was matched in (namespace rN); every symbol is bound by asm label.

// 001855e0 .. 00185688 (never written before; OBJ vtable entries)
namespace r_gap {
s32 _ZN2YS3OBJ9is_attachEv(u8*) asm("_ZN2YS3OBJ9is_attachEv");
void _ZN2YS3OBJ6detachEv(u8*) asm("_ZN2YS3OBJ6detachEv");
void YS__MOTION__unsync(u8*, u8*) asm("YS__MOTION__unsync");
void YS__OBJ___OVR_leave(u8*) asm("YS__OBJ___OVR_leave");
void YS__MOTION__free_mset(u8*) asm("YS__MOTION__free_mset");
void YS__STDOBJ___OVR__destroy(u8*) asm("YS__STDOBJ___OVR__destroy");
u32 motion_is_no_motion(u8*) asm("_ZN2YS6MOTION12is_no_motionEv");
void YS__OBJ__set_fog(u8*, s32, s32, s32, f32, f32) asm("YS__OBJ__set_fog");
void YS__PARTY__show_hilt(u8*) asm("YS__PARTY__show_hilt");
s32 _ZN2YS3OBJ7is_hideEv(u8*) asm("_ZN2YS3OBJ7is_hideEv");
void YS__WEAPON__appear(u8*) asm("YS__WEAPON__appear");
void YS__OBJ___OVR_exec(u8*) asm("YS__OBJ___OVR_exec");
void YS__WEAPON__locus(u8*) asm("YS__WEAPON__locus");
struct Flags72 { u16 lo : 7; u16 b7 : 1; u16 hi : 8; };
static inline u8 B7(u8* p) { return ((Flags72*)p)->b7; }

// Weapon leave: detaches it from its owner, unsyncs its motion and clears the owner's
// weapon slot.
void func_001855e0(u8* o) asm("func_001855e0");
void func_001855e0(u8* o) {
    u8* m = o + 320;
    if (*(u32*)m && _ZN2YS3OBJ9is_attachEv(o)) {
        _ZN2YS3OBJ6detachEv(o);
        YS__MOTION__unsync(((YsWeapon*)o)->owner->motion, m);
    }
    ((YsWeapon*)o)->owner->field_af8[((YsWeapon*)o)->slot] = 0;
    YS__OBJ___OVR_leave(o);
}

void func_00185658(u8* o) asm("func_00185658");
void func_00185658(u8* o) {
    YS__MOTION__free_mset(o + 320);
    YS__STDOBJ___OVR__destroy(o);
}

// Weapon update: with no motion it resets the fog, calls vtable slot 17 and may show the owner's
// hilt; when attached it reappears if hidden and the owner state is 0 or 3; otherwise runs the
// normal object update. Always updates the trail (locus).
void func_00185688(u8* o) asm("func_00185688");
void func_00185688(u8* o) {
    if (motion_is_no_motion(o + 320)) {
        YS__OBJ__set_fog(o, 255, 255, 255, 1.0f, 0.0f);
        ((void (*)(u8*))(*(void***)o)[17])(o);
        if (B7((u8*)&((YsWeapon*)o)->info->bits)) YS__PARTY__show_hilt((u8*)((YsWeapon*)o)->owner);
    } else if (_ZN2YS3OBJ9is_attachEv(o)) {
        s32 t = ((YsWeapon*)o)->field_570->field_15c;
        if (t == 0 || t == 3) {
            if (_ZN2YS3OBJ7is_hideEv(o)) YS__WEAPON__appear(o);
        }
    } else {
        YS__OBJ___OVR_exec(o);
    }
    YS__WEAPON__locus(o);
}
}  // namespace r_gap

// 00185770 (src/anon/batch_w99.cpp)
namespace r0 {
void YS__OBJ__start_pax(u8*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
struct Info1857 { s32 id; u8 pad[68]; u16 bits; };
struct Obj1857;
struct VT1857 { u8 pad[72]; void (*f72)(Obj1857*); };
struct Obj1857 { VT1857* vt; u32 pad; Info1857* info; u8 pad2[256]; u32 flags; u8 pad3[2276]; u32 w2548; };
void func_0016ac38_185770(Obj1857*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
void YS__OBJ__set_fog(Obj1857*, s32, s32, s32, f32, f32) asm("YS__OBJ__set_fog");  // obj_set_bytes_and_lerp
s32 lockon_is_blocked(u32) asm("lockon_is_blocked");
void YS__PARTY__hide_hilt(u32) asm("YS__PARTY__hide_hilt");
static inline bool Flag1857(Obj1857* o) { return (o->info->bits >> 7) & 1; }

// Weapon appear: shows the weapon and fades it in (weapon 114 appears at once); then
// hides or shows it depending on its owner's state, and hides the hilt if needed.
void YS__WEAPON__appear(Obj1857* o)
{
    func_0016ac38_185770(o, 0, 1, 0, 0);
    if (o->info->id == 114) {
        YS__OBJ__set_fog(o, 255, 255, 255, 1.0f, 0.0f);  // obj_set_bytes_and_lerp
    } else {
        YS__OBJ__set_fog(o, 255, 255, 255, 0.0f, 0.0f);  // obj_set_bytes_and_lerp
        YS__OBJ__set_fog(o, 255, 255, 255, 1.0f, 16.0f);  // obj_set_bytes_and_lerp
    }
    if (lockon_is_blocked(o->w2548)) {
        o->flags &= ~0x100;
        o->flags &= ~0x400;
    }
    else o->vt->f72(o);
    if (Flag1857(o)) YS__PARTY__hide_hilt(o->w2548);
}
}  // namespace r0

// 00185880 (src/anon/tiny.cpp)
namespace r1 {

extern u8 ys_weapon_entry_table asm("ys_weapon_entry_table");
void YS__WEAPON_ENTRY__SysInit(u32 a0, u32 a1, u32 a2, u32 a3) {
    *(u32*)((u32)&ys_weapon_entry_table) = (u32)a0;
}
}  // namespace r1

// 00185890 (src/anon/batch_w58.cpp)
namespace r2 {
extern u32* ys_weapon_entry_table asm("ys_weapon_entry_table");
u8* YS__ITEM_TABLE__Get(u32) asm("YS__ITEM_TABLE__Get");  // table24_find_by_id

struct ItemEntV { u32 f_0; u16 f_4; };
// Finds the weapon entry for a character and weapon item.
u32 YS__WEAPON_ENTRY__Get(s32 a, u32 b) {
    if (a == 0 || b == 0 || ys_weapon_entry_table[a] == 0) return 0;
    ItemEntV* v = (ItemEntV*)YS__ITEM_TABLE__Get(b);  // table24_find_by_id
    u32* t = ys_weapon_entry_table;
    u32* q = &t[t[a]];
    return q[v->f_4];
}
}  // namespace r2

// 00185910 (src/anon/tiny.cpp)
namespace r3 {

extern u8 ys_weapon_mset_table asm("ys_weapon_mset_table");
void YS__WEAPON_MSET__SysInit(u32 a0, u32 a1, u32 a2, u32 a3) {
    *(u32*)((u32)&ys_weapon_mset_table) = (u32)a0;
}
}  // namespace r3

extern "C" const char str_obj_mset_fmt[16] = "obj/%s.mset";

// 00185920 (src/anon/batch_w47.cpp)
namespace r4 {
extern u8* ys_weapon_mset_table asm("ys_weapon_mset_table");
extern char ys_weapon_mset_filename_buf[] asm("ys_weapon_mset_filename_buf");
extern char str_obj_mset_fmt[] asm("str_obj_mset_fmt");
void _Z7sprintfjjjj(char*, const char*, ...) asm("_Z7sprintfjjjj");

// Builds the file name of a weapon motion set entry, or 0 when it is empty.
char* YS__WEAPON_MSET__GetFilename(s32 i, s32 j, char* buf) {
    u8* row = ys_weapon_mset_table + i * 64;
    char* s = (char*)(j * 32 + (u32)row);
    if (!*s) return 0;
    if (!buf) buf = ys_weapon_mset_filename_buf;
    _Z7sprintfjjjj(buf, str_obj_mset_fmt, s);
    return buf;
}
}  // namespace r4

// 00185988 (src/anon/batch_wcx.cpp)
namespace r5 {
typedef void (*VFn)(void*);
#define VDEL(o) if (o) { (*(VFn*)(*(u8**)o + 16))(o); o = 0; }
u32 YS__OBJ__start_pax(u8*, s32, s32, s32, s32) asm("YS__OBJ__start_pax");
typedef void (*Fn84)(u8*, s32, s32);
typedef void (*FreeFn)(u8*, u8*);
s32 _ZN2YS3OBJ7is_hideEv(u8*) asm("_ZN2YS3OBJ7is_hideEv");
s32 _ZN3ryj6EFFECT9is_activeEv(u32) asm("_ZN3ryj6EFFECT9is_activeEv");
void _ZN3ryj6EFFECT8loop_endEv(u32) asm("_ZN3ryj6EFFECT8loop_endEv");

// Starts or stops the weapon's swing trail effect when the trail flag or visibility
// changes.
void YS__WEAPON__locus(u8* p)
{
    u32 h = ((YsWeapon*)p)->locus;
    if (!h) {
        if (_ZN2YS3OBJ7is_hideEv(p)) return;
        if (((YsWeapon*)p)->flags_160 & 0x800) ((YsWeapon*)p)->locus = YS__OBJ__start_pax(p, 10, 1, 0, 0);
        return;
    }
    if (_ZN3ryj6EFFECT9is_activeEv(h)) {
        if (!_ZN2YS3OBJ7is_hideEv(p) && (((YsWeapon*)p)->flags_160 & 0x800)) return;
        _ZN3ryj6EFFECT8loop_endEv(((YsWeapon*)p)->locus);
    }
    ((YsWeapon*)p)->locus = 0;
}
}  // namespace r5

// 00185a28 (src/anon/batch_w16.cpp)
namespace r6 {
typedef void (*VFn)(void*);
typedef void (*VFn1)(void*, void*);
void YS__OBJ__destroy(void*) asm("YS__OBJ__destroy");

// Destroys a weapon right away: runs its end methods, then destroys the object.
void YS__WEAPON__force_destroy(void* p) {
    (*(VFn*)(*(u8**)p + 68))(p);
    (*(VFn*)(*(u8**)p + 40))(p);
    YS__OBJ__destroy(p);
}
}  // namespace r6

// 00185a68 (src/anon/batch_w17.cpp)
namespace r7 {
typedef void (*VFn4)(void*, u32, u32, void*);

void YS__WEAPON__create_attack_obj(u8* p, u32 a, u32 b) {
    void* o = ((YsWeapon*)p)->owner;
    (*(VFn4*)((*(u8**)o) + 80))(o, a, b, p);
}
}  // namespace r7

// 00185a98 (src/anon/batch_w4.cpp)
namespace r8 {

// Virtual call: (*(p+0x9f4))->vfunc[19]().
void YS__WEAPON__attack_combo_start(u8* p) {
    void** o = (void**)((YsWeapon*)p)->owner;
    ((void (*)(void*))((void**)*o)[19])(o);
}
}  // namespace r8

// 00185ac0 (src/anon/tiny_auto80_queue.cpp)
namespace r9 {
typedef u32  (*Fn_002cf1b8)(u32, u32);
extern "C" u32 _ZN2YS3OBJ9is_attachEv(...) asm("_ZN2YS3OBJ9is_attachEv");

// Weapon: returns 1 unless it has a motion but is not attached.
u32 YS__WEAPON__is_equip(u32 weapon) {
    s32 result = (u32)0u;
    if (*(u32*)((YsWeapon*)weapon)->motion == 0u) goto L1;
    if (_ZN2YS3OBJ9is_attachEv() == 0u) goto L0;
L1:
    result = 1u;
L0:
    return (u32)result;
}
}  // namespace r9

// 00185b00 (src/anon/batch_w36.cpp)
namespace r10 {
typedef void (*VFn)(void*);
u32 dk__OctCollFile__getPolygon(u32, u32, u32, u32) asm("_Z27dk__OctCollFile__getPolygonjjjj");
void YS__ENEMY__ENEMY_base(u32, u32, u32, u32) asm("_Z21YS__ENEMY__ENEMY_basejjjj");
u32 YS__NPC__get_start_rtn_action(u32, u32, u32, u32) asm("_Z29YS__NPC__get_start_rtn_actionjjjj");
extern s8 D_00457458 asm("D_00457458");
extern u8 D_00457460[] asm("D_00457460");
void atexit(void*) asm("atexit");  // pool_alloc_block
void func_00142c88(void) asm("func_00142c88");
void dk__OctCollFile__createPolygon(u8*, u32, u8*) asm("dk__OctCollFile__createPolygon");  // collect_entry_ptrs_by_halves
void YS__ENEMYBASE__ENEMYBASE_base(u8*) asm("YS__ENEMYBASE__ENEMYBASE_base");
extern u8 ys_enemy_vtable[] asm("ys_enemy_vtable");
s32 get_byte74(u8*) asm("get_byte74");  // get_byte74
u32 dk__OctCollFile__getPolygon(u32 a0, u32 a1, u32, u32) asm("dk__OctCollFile__getPolygon");

// Enemy base constructor: sets the enemy vtable, flags and defaults.
void YS__ENEMY__ENEMY_base(u32 a0, u32, u32, u32) {
    u8* p = (u8*)a0;
    YS__ENEMYBASE__ENEMYBASE_base(p);
    ((YsEnemy*)p)->timer_u = 0;
    *(void**)p = ys_enemy_vtable;
    ((YsEnemy*)p)->flags_588 |= 0x10;
    ((YsEnemy*)p)->field_af4 = 100.0f;
    if (get_byte74(p) == 2) ((YsEnemy*)p)->flags_abc |= 0x8000;
}
}  // namespace r10

// 00185b70 (src/anon/batch_w37.cpp)
namespace r11 {
void atexit(void (*)(void)) asm("atexit");  // pool_alloc_block
typedef s32 (*VFn)(void*);
typedef void (*VFn0)(void*);
void YS__ENEMYBASE__ENEMYBASE_base(void*) asm("YS__ENEMYBASE__ENEMYBASE_base");
s32 get_byte74(void*) asm("get_byte74");  // get_byte74
extern u8 ys_enemy_vtable[] asm("ys_enemy_vtable");

// Enemy constructor: builds the enemy base and sets its vtable and enemy flags.
void YS__ENEMY__ENEMY(u8* p) {
    YS__ENEMYBASE__ENEMYBASE_base(p);
    ((YsEnemy*)p)->timer_u = 0;
    *(void**)p = ys_enemy_vtable;
    ((YsEnemy*)p)->flags_588 |= 0x10;
    ((YsEnemy*)p)->field_af4 = 100.0f;
    if (get_byte74(p) == 2) ((YsEnemy*)p)->flags_abc |= 0x8000;
}
}  // namespace r11

// 00185be0 (src/anon/auto80_199_queue.cpp)
namespace r12 {
typedef void (*Fn0)(void);
typedef void (*Fn2)(u32, u32);
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
struct VObj {
    u32* vtbl;

};
typedef u32 (*VCall48)(VObj*);
struct Obj {
    u32* vtbl;

};
typedef void (*VCall4)(Obj*, u32);
u32 _ZN4AREA5AllocEj(...) asm("_ZN4AREA5AllocEj");
void YS__ENEMY__ENEMY(u32 a0, u32 a1, u32 a2, float a3) asm("YS__ENEMY__ENEMY");
typedef void (*FnA0)(u32);
typedef void (*VirtCall)(u32 a0, u32 a1, u32 a2);
typedef void (*VirtCall2)(u32 a0, u32 a1);
typedef u32 (*Fn001c9110)(u32);
struct Arg {
    u8 pad[40];

u32 flags;

};
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef void (*Cb)(u32);
typedef void (*Fn_001d8270)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8310)(u32 a0);
typedef void (*Fn_001d8470)(u32 a0);
typedef void (*Fn_001d8578)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8bd0)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d9288)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef u32 (*Func_001db610_cb)(u32, u32);
typedef void (*Fn1)(u32);
typedef void (*Fn_0028e080)(u32, u32);
typedef void (*VFn)(u32);
typedef void (*VCall20)(void*);
typedef void (*VCall16)(void*);
typedef u32 (*Method1)(u32);
typedef void (*VFn73d8)(u32 a0, u8 a1, u32 a2);
typedef void (*Fn_0031d8f8)(u32, u32);
typedef void (*Fn_0031d9b8)(u32);
typedef void (*Fn_0031f968)(u32);
typedef void (*Fn_0031f9c0)(u32);
typedef void (*Fn_00321de8)(u32);
typedef void (*Fn_00321e60_dtor)(u32);
typedef void (*Fn_00321e60_mgr)(u32, u32);
typedef void (*Fn_00321ef8)(u32);
typedef void (*Fn_00321f70_dtor)(u32);
typedef void (*Fn_00321f70_mgr)(u32, u32);
typedef void (*Fn_00322008)(u32);
typedef void (*Fn_00322080_dtor)(u32);
typedef void (*Fn_00322080_mgr)(u32, u32);
typedef void (*Fn_00322118_dtor)(u32);
typedef void (*Fn_00322118_mgr)(u32, u32);
typedef void (*Fn_003221b0)(u32);
typedef void (*Fn_00322908)(u32, u32);
typedef void (*Fn_00322a98)(u32);
typedef void (*Fn_00322a10)(u32, u32);
typedef void (*Fn_00322b10_dtor)(u32);
typedef void (*Fn_00322b10_mgr)(u32, u32);
typedef void (*FnMgr)(u32, u32);

// Creates an enemy object in area memory.
u32 enemy_new(u32 a0, u32 a1, float a2) {
    u32 result = _ZN4AREA5AllocEj(2816);
    YS__ENEMY__ENEMY(result, a0, a1, a2);
    return result;
}
}  // namespace r12

// 00185c48 (src/anon/batch_w42.cpp)
namespace r13 {
typedef unsigned int u128  asm("u128")__attribute__((mode(TI)));
void LoadDataFree(...) asm("_ZdlPv");
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void change_action(void*, s32) asm("_ZN2YS3OBJ13change_actionENS_6ACTION2IDE");
void vm_call(u32, s32, void*, s32) asm("_ZN2YS2VM4callEiP8BD_VALUEi");
void vm_callback(u32, s32, void*, s32, void*) asm("_ZN2YS2VM8callbackEiP8BD_VALUEiPS0_");
u32 vm_start(void*, void*) asm("_ZN2YS2VM5StartEPvPNS_3OBJE");
void btlobj_pre_exec(void*) asm("_ZN2YS6BTLOBJ13_OVR_pre_execEv");
void collision_make(void*, s32, f32, f32) asm("_ZN2YS9COLLISION4makeEiff");
s32 has_ansem_entry(u32) asm("_ZN2Tz6JmInfo13HasAnsemEntryEj");
u8* item_each(void*) asm("_ZN2YS10ITEM_TABLE4EachEPKS0_");
void command_menu_clear(void*) asm("_ZN2YS12COMMAND_MENU5clearEv");
void mission_add_count(s32, s32) asm("_ZN2YS7MISSION8AddCountEii");
u128* effect_color(void*) asm("_ZN3ryj6EFFECT5colorEv");
void YI__SEQUENCE__SetNumber(void*, s32) asm("_Z23YI__SEQUENCE__SetNumberjjjj");
void menu_help_leave(void) asm("_ZN2Tz9CMenuHelp5LeaveEv");
void ssl_bgm_stop(void) asm("_Z12ssl_bgm_stopjjjj");
u8* oarashi_config(void*) asm("_ZN2Ti9MGOarashi6configEv");
f32 acos_2f8aa0(f32) asm("_ZN3Axa15InnerProductXYZERKNS_8FVECTOR4ES2_");
void lay_file_build_data(void*, void*) asm("strcpy");
void select_begin_leave(void*) asm("dk__Obj2D__DoubleSuicideOn");
void select_set_flag(void*, s32) asm("dk_sprite_set_parent");
s32 YS__ACT__can_control(void*) asm("YS__ACT__can_control");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");

// Enemy pre-update: counts down its timer while it can be controlled, then runs the
// battle object pre-update.
void YS__ENEMY___OVR_pre_exec(u8* p)
{
    if (YS__ACT__can_control(((YsEnemy*)p)->act) && !(((YsEnemy*)p)->act_flags & 4)) {
        f32* t = &((YsEnemy*)p)->timer;
        if (0.0f < *t) {
            *t -= dk_vsync_func_frame_time;
            if (*t < 0.0f) *t = 0.0f;
        }
    }
    btlobj_pre_exec(p);
}
}  // namespace r13

// 00185cb8 (never written before; OBJ vtable entry)
namespace r_cb8 {
void YS__FORM_LEVEL__CheckBrave(u8*, u8*) asm("YS__FORM_LEVEL__CheckBrave");
void YS__PIERROT___OVR_exec_damage(u8*, u8*) asm("YS__PIERROT___OVR_exec_damage");
void func_00185cb8(u8* o, u8* b) asm("func_00185cb8");
struct AtkDataV { u8 pad_0[0x2a]; u8 f_2a; };
// Enemy damage: adds to its timer, checks the Brave Form drive gain and runs the base damage.
void func_00185cb8(u8* o, u8* b) {
    ((YsEnemy*)o)->timer += (f32)((AtkDataV*)*(u8**)(b + 32))->f_2a;
    YS__FORM_LEVEL__CheckBrave(o, b);
    YS__PIERROT___OVR_exec_damage(o, b);
}
}  // namespace r_cb8
