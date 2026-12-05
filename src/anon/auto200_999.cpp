#include "../common/types.h"
#include "../tozawa/menu_sound.hpp"

u32 dk__Ft4Base__createPacket(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__MapFile__setAreaName(u32, u32, u32, u32);
void obj_init_fields_14b150(u32, u32, u32, u32, u32, u32, u32, u32);  // obj_init_fields_14b150
u32 kn__EffectObserver__clear(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__PLAYER__ctor_b(...);
u32 YS__UNIT__SetPlayer(...);  // store_global_35ed04
u32 YS__BTLOBJ__ctor_base(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001b3b70(u32, u32, u32, u32, u32, u32, u32, u32);
void obj_init_float_const(void *);  // obj_init_float_const
void YS__MESSAGEDRAW__set_font_size(void *, u32);
u32 func_001aae68(u32);
void YS__VOICE__dtor_base(u32);
void YS__VOICE__request(u32, u32, u32, u32);
void YS__MISSION__prepare(u32);
void YS__STOP__start(u32);
void to_1025f8(u32, u32);  // to_1025f8
u32 func_00102788(u32, u32, u32, u32);
void YS__ATTACK_CHECK__dtor(u32);
void YS__ATTACK_CHECK__unhit(u32, u32);
void YS__MASSEFFECT__MANAGER__clear(u32);
void YS__SINGLETON_SE__dtor(u32);  // list_free_nodes
void func_002361a0(...);
u32 func_00239700(...);
void func_00239870(u32);
void func_002579e0(void);
void func_0028abe0(u32);
void func_0028be18(u32);
u32 func_0028acc8(u32);
u32 func_0028be58(u32);
u32 func_002cf268(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Ti__MGObj__clear_fields(u32, u32, u32, u32, u32, u32, u32, u32);
void func_0016a358(u32);
void YS__OBJ_ATTACK__clear(u32);  // array8_free_slots
void abort(void) __attribute__((noreturn));
u32 func_00290738(...);
void YS__VOICE_EE__dtor(u32);
void timer_clear_all();
typedef void (*Fn_00322908)(u32, u32);
extern u8 D_0014c7f0;
extern u8 D_0032f234;
extern u8 D_01c61af4;
extern u8 D_01c61af5;
extern u32 D_01c6cba0;
extern u8 D_01c60bf0;
extern u8 D_01c60d50;
extern u32 D_01d49320;
extern u8 D_0032da20;
extern u32 D_0032b91c;
extern u8 saveflag_bits;
extern u8 D_0032fae4;
extern u8 D_0032fb68;
extern u8 D_00340ed0;
extern u32 dk_obj2d_heap;
extern u8 D_00347d18;
extern u32 D_00347e08;
extern u8 kn_model_vtable;
extern u8 D_003486f0;
extern u8 dk_sprite_vtable;
extern u8 dk_obj2d_vtable;
extern u32 ys_cache_buff_list;
extern u32 D_00352bd0;
extern u32 D_0034e8b8;
extern u32 D_0034ee08;
extern u32 ys_event_current;
extern u32 D_003503e0;
extern u8 D_00350000;
extern u32 ys_voice_ee_vtable;
extern u32 ys_voice_iop_vtable;
extern u8 D_00351100;
extern u32 D_00351d98;
extern u32 sys_ptya;
extern u32 tz_help_gra_vtable;
extern u32 camp_menu_list_sel;
extern u32 camp_menu_scroll_bar;
extern u32 D_0035de5c;
extern u8 D_0035de54;
extern s32 D_0035de2c;
extern u16 D_0035ef70;
extern u32 D_0035f23c;
extern u32 D_0035f240;
extern u32 menu_base_phase;
extern u32 D_0035f310;
extern u32 m_card_info;
extern s16 D_0035ecc8;
extern u32 D_0035f578;
extern u8 cm_top_cur_pos;
extern u8 D_00360000;
extern u8 D_003616f8;
extern u8 ti_mg_obj_vtable;
extern u8 ti_mg_player_vtable;
extern u8 D_003637e0;
extern f32 D_0036c1a0;
extern f32 D_0036c554;
extern f32 D_0036ce98;
extern f32 D_0036ce9c;
extern u8 D_0035eee0;
extern f32 D_003760a0;
extern f32 D_003760a4;
extern s16 D_003717c8;
extern u8 D_004f36a8;
extern u8 D_004f3700;
extern u32 D_004f6290;

static inline u32 addr_D_00347e60() { return (u32)&dk_sprite_vtable; }
static inline u32 addr_D_00347f98() { return (u32)&dk_obj2d_vtable; }
static inline u32 addr_D_0034e8b8() { return (u32)&D_0034e8b8; }
static inline u32 addr_D_0034ee08() { return (u32)&D_0034ee08; }
static inline u32 addr_D_003503e0() { return (u32)&D_003503e0; }
static inline u32 addr_D_00350e48() { return (u32)&ys_voice_ee_vtable; }
static inline u32 addr_D_00350e60() { return (u32)&ys_voice_iop_vtable; }

// 00135e10: moved to src/naka/libkn/effect_observer.cpp

u32 dk__Ft4Base__Ft4Base_2(u32 a0);  // 0x0013e900: definition moved into src/anon/unit_0013dfb8.cpp

void mapcolor_get_saved_rgba(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                   u32 a7);  // 0x0015cb18: definition moved into src/anon/unit_0015cb18.cpp

void dk_MapColor_getOnColorTable(u32, u32) asm(
    "_ZN2dk8MapColor15getOnColorTableEPhi");
void dk_MapColor_getOnColorTable(u32 a0, u32 a1);  // 0x0015cb78: definition moved into src/anon/unit_0015cb18.cpp

// 001570a0: moved to src/anon/unit_00153ea0.cpp
u32 gauge_player_mode_entered_4(u8 *a0);

u32 dk__Tim2__getWidthHeight(u32 a0, u32 *a1, u32 *a2, u32 *a3, u32 *a4, u32 *a5,
                  u32 *a6);  // 0x001665d8: definition moved into src/anon/unit_001664c0.cpp

u32 ys_cache_all_priority_high();  // 0x00170e18: definition moved into src/anon/unit_0016e8f8.cpp

void menu__Widget__Widget_2(u32 a0);  // 0x002edf68: definition moved into src/anon/unit_002ecdb0.cpp

void kn__IKAdjust__terminate(u32 a0);  // 0x0011c210: definition moved into src/anon/unit_0011c128.cpp

void kn__Friend__searchEnemy_limit(u32 a0, u32 *a1, u32 *a2);  // 0x0010dee8: definition moved into src/anon/unit_0010dee8.cpp

u8* fde_read_uleb128(u8* a0, u64* a1);  // 0x00100430: definition moved into src/libgcc/unwind-dw2-fde.c

u8* read_uleb128(u8 *a0, u64 *a1);  // 0x00316f38: definition moved into src/libgcc/unwind-dw2.c

void kn__VU1Draw__getFogColor(u8 *a0, u8 *a1, u8 *a2);  // 0010a800: moved to src/anon/unit_00109c30.cpp

void kn_friend_push_action_history(u32 a0, u32 a1);  // 0x0010ef28: definition moved into src/anon/unit_0010dee8.cpp

u64 kn__IKAdjust__is_terminator(u32 a0);  // 0x0011c230: definition moved into src/anon/unit_0011c128.cpp

void kn__Model__ctor(u32 a0, u32 a1);  // 0x0011ee18: definition moved into src/anon/unit_0011c128.cpp

u32 dk__Timer__init();  // 0x0014c908: definition moved into src/anon/unit_0014c7f0.cpp

void dk_RectParamBase_setColor(u32, u32, u32, u32,
                               u32) asm("_ZN2dk13RectParamBase8setColorEhhhh");
// 0014b220: moved to src/anon/unit_0014b150.cpp

void dk__RectScis__setScis(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0);  // 0x0014bb00: definition moved into src/anon/unit_0014b838.cpp

// 0014dd60: moved to src/anon/unit_0014d680.cpp

// 001493b8: moved to src/harata/libdk/mapfile.cpp

// 0018cae0: moved to src/yasui/libys/damage.cpp

u32 YS__ATTACK__is_guard(u32 a0);  // 0x0018f010: definition moved into src/anon/unit_0018d050.cpp

// 00192f78: moved to src/yasui/libys/message.cpp

// 00192f98: moved to src/yasui/libys/message.cpp

// 00192498: moved to src/yasui/libys/message.cpp

u32 YS__SAVERAM_BATTLE__get_formram(u32 a0, u32 a1, u32, u32);  // 0x00189200: definition moved into src/anon/unit_00188848.cpp

u32 func_001977d8();  // 0x001977d8: definition moved into src/anon/unit_00195d00.cpp

u32 YS__EVENT__CanStart();  // 0x00197800: definition moved into src/anon/unit_00195d00.cpp

u32 YS__PLAYER_COMMAND__mask_ab0_test(u32 a0, u32 a1);  // 0x001bf140: definition moved into src/anon/unit_001bc568.cpp

f32 YS__OBJ__get_weight(u32 a0);  // 0x0016a0a0: definition moved into src/anon/unit_00169f98.cpp

// 0016ced0: moved to src/anon/unit_0016c770.cpp

void YS__OBJ__stop(u32 a0);  // 0x0016c568: definition moved into src/anon/unit_00169f98.cpp

// 0017c400: moved to src/anon/unit_0017c400.cpp

// 001878e8: moved to src/anon/unit_00185d10.cpp

// 00187e20: moved to src/anon/unit_00185d10.cpp
u32 func_00187e20(u32 a0);

// 0018c8b8: moved to src/yasui/libys/damage.cpp

// 0018ca10: moved to src/yasui/libys/damage.cpp

void YS_TARGET_free(u32 a0) asm("_ZN2YS6TARGET4freeEv");
void YS_TARGET_free(u32 a0);  // 0x00190840: definition moved into src/anon/unit_001900d0.cpp

namespace Tz {
// 0x00242708: definition moved into src/anon/unit_00242478.cpp
}  // namespace Tz

// 0017d130: moved to src/anon/unit_0017c400.cpp

u32 bitset_test(u32 a0, u32 a1);  // 0x0019f528: definition moved into src/anon/unit_0019ee80.cpp

u32 find_empty_entry12(u32 a0);  // 0x0019f5a8: definition moved into src/anon/unit_0019ee80.cpp

u32 YS__OBJ__can_subjective(u32 a0);  // 0x0019c498: definition moved into src/anon/unit_0019ba60.cpp

u32 YS__MESSAGEDRAW__AlignDrawPos(u32 a0, u32 a1);  // 0x001aa6f0: definition moved into src/anon/unit_001a9130.cpp

u32 test_bit_global_array(u32 a0);  // 0x002943b0: definition moved into src/anon/unit_00292e60.cpp

u32 YS__OBJ__is_pirate_shade(u32 a0, u32, u32, u32);  // 0x0019c440: definition moved into src/anon/unit_0019ba60.cpp

u32 offset_table_has_entry(u32 a0);  // 0x001d7f10: definition moved into src/anon/unit_001d7458.cpp

// 0x1c7ee0: moved to src/anon/unit_001c7bc8.cpp

// 001badd8: YS::MISSION::Prepare, moved to src/anon/unit_001ba7e0.cpp

void ppp_draw_mdl_loop_z_init(u32 a0, u32 a1);  // 0x001f0868: definition moved into src/anon/unit_001f0868.cpp

// 00198630: moved to src/anon/unit_00197fe0.cpp

// 00190128: YS::TARGET::TARGET(), moved to src/yasui/libys/target.cpp

void YS__OBJ__detach_camera(u32 a0);  // 0x00194668: definition moved into src/anon/unit_00193be8.cpp

u32 YS_OBJ_get_draw_color(u32) asm("_ZN2YS3OBJ14get_draw_colorEv");
u32 YS_OBJ_get_draw_color(u32 a0);  // 0x001946f0: definition moved into src/anon/unit_00193be8.cpp

u32 YS__AREAINFO__IsShowNavimap();  // 0x001949d0: definition moved into src/anon/unit_00194790.cpp

void worldpoint_set_flag(u32 a0);  // 0x001963c8: definition moved into src/anon/unit_00195d00.cpp

// 00198e70: moved to src/anon/unit_00198e40.cpp

// 00198ea8: moved to src/anon/unit_00198e40.cpp

void YS__COLLISION_FLAG__enable(u32 a0, u32 a1);  // 0x0019f490: definition moved into src/anon/unit_0019ee80.cpp

void YS__SHEET__max_drive(u32 a0);  // 0x001a1c70: definition moved into src/anon/unit_0019fb70.cpp

void func_001a1d40(u32 a0, f32 f12);  // 0x001a1d40: definition moved into src/anon/unit_0019fb70.cpp

// 001a3888: moved to src/anon/unit_001a2a50.cpp

// 001a84f0: moved to src/anon/unit_001a82f0.cpp

void YS__MEMBER__swap(u32 a0, u32 a1, u32 a2);  // 0x001a8ff8: definition moved into src/anon/unit_001a8618.cpp

void sa__EVENT__setJumpMode(u32 a0);  // 0x00226f78: definition moved into src/anon/unit_00224780.cpp

u32 Tz__CmTop__isEnableSelector(u32 a0);  // 0x00258068: definition moved into src/anon/unit_00254020.cpp

void Tz__CmGra__GetData(u32 *a0, u32 *a1);  // 0x0027dc20: definition moved into src/anon/unit_0027d2e8.cpp

void decrement_global_clamped();  // 0x00232718: definition moved into src/anon/unit_00231500.cpp

u32 entry16_get_flag_bit(u32 a0);  // 0x002538f8: definition moved into src/anon/unit_002530c8.cpp

void dbc_debug_printf(u32, ...);  // 0x002f5c48: definition moved into src/sdk/libdbc.c

u32 bit_test_idx(u32 a0, u32 a1, u32 a2);  // 0x00282228: definition moved into src/anon/unit_00281cf0.cpp

void reset_global_pair_0_m1();  // 0x00287d08: definition moved into src/anon/unit_00286d28.cpp

void dk__WM_OBJ__show_obj(u32 a0);  // 0x002c5628: definition moved into src/anon/unit_002c53c8.cpp

void _Unwind_SetGR(u32 a0, u32 a1, u64 a2);  // 0x003191d0: definition moved into src/libgcc/unwind-dw2.c

void crowd_particle_hide(u32 a0);  // 0x001c6c60: definition moved into src/anon/unit_001c6c60.cpp

void clear_entry_field60(u32 a0);  // 0x001e0dc8: definition moved into src/anon/unit_001e0cb8.cpp

void Ts__TARGET_SEARCHER__init(u32 a0, u32 a1);  // 002e9a00: moved to src/anon/unit_002e9a00.cpp

u32 yi_sequence_is_empty(u32 a0);  // 0x00239cf0: definition moved into src/anon/unit_00239988.cpp

namespace dk {
class Pause {
  public:
    static void disable(s32);
};
class Ft4Base {
  public:
    void setGsUV(u64, u64, u64, u64);
};
class ObjCamera {
  public:
    void returnMode();
};
class RectBase {
  public:
    void setGsUV(u64, u64);
};

// 0x00138480: definition moved into src/anon/unit_00138480.cpp

// 0x0013ee40: definition moved into src/anon/unit_0013dfb8.cpp

// 0x00140dd0: definition moved into src/anon/unit_0013fca8.cpp

// 0014b5e8: moved to src/harata/libdk/rect.cpp
} // namespace dk

void bitset_set_bit_off4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                   u32 a7);  // 0x0019f4b8: definition moved into src/anon/unit_0019ee80.cpp

void YS__MESSAGEDRAW__MESSAGEDRAW(u32 *a0, u32 a1, u32 a2, u32 a3, u32 a4);  // 0x001a98e8: definition moved into src/anon/unit_001a9130.cpp

// 001d3328: moved to src/anon/unit_001d30b0.cpp

u32 YS__PIERROT__PIERROT(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                  u32 a7);  // 0x001b3bb8: definition moved into src/anon/unit_001b2780.cpp

namespace YS {
struct SAVEFLAG {
    static u32 Check(u32);
};
struct WORLDFLAG {
    static u32 Check(s32);
};

// 0x1a91c8 YS::SAVEFLAG::Check: definition moved into src/anon/unit_001a9130.cpp (linked unit).

// 0x001b8958: definition moved into src/anon/unit_001b87a0.cpp
} // namespace YS

// 001c09c0: moved to src/anon/unit_001c0638.cpp
u32 YS__BONUSLEVEL__is_flag_set(u32 a0);

u32 mission_flag_test(u32 a0);  // 0x001d5668: definition moved into src/anon/unit_001d4f40.cpp

void mission_flag_set(u32 a0);  // 0x001d5698: definition moved into src/anon/unit_001d4f40.cpp

void YS__CHANGEIN__Stop();  // 0x001b6038: definition moved into src/anon/unit_001b2780.cpp

u32 pppPartMngIsWaiting(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001e6d08: definition moved into src/anon/unit_001e0cb8.cpp

void pppCreateHeap(u32 a0, u32 a1, u32 a2);  // 0x001e7650: definition moved into src/anon/unit_001e0cb8.cpp

void Tz__CmTop__ResetCurPos();  // 0x00257000: definition moved into src/anon/unit_00254020.cpp

void SE_BANK__objectClear(u32 *a0);  // 0x002bcf58: definition moved into src/anon/unit_002bc978.cpp

void list_unlink_off40_b(u32 a0, u32 a1);  // 0x0031e2c8: definition moved into src/anon/unit_0031e268.cpp

void list_unlink_off60(u32 a0, u32 a1);  // 0x0031e328: definition moved into src/anon/unit_0031e268.cpp

#define UNLINK_BODY(link_offset)                                               \
    u32 t7 = *(u32 *)a0;                                                       \
    u32 t5;                                                                    \
    if (a1 == t7) {                                                            \
        u32 t7n = *(u32 *)(a1 + (link_offset));                                \
        t5 = 0;                                                                \
        *(u32 *)a0 = t7n;                                                      \
    } else {                                                                   \
        u32 t6 = *(u32 *)(t7 + (link_offset));                                 \
        if (t6 != a1) {                                                        \
            do {                                                               \
                u32 t7x = *(u32 *)(t6 + (link_offset));                        \
                t5 = t6;                                                       \
                if (t7x == a1) {                                               \
                    break;                                                     \
                }                                                              \
                t6 = t7x;                                                      \
            } while (1);                                                       \
        } else {                                                               \
            t5 = t7;                                                           \
        }                                                                      \
        u32 t7n = *(u32 *)(a1 + (link_offset));                                \
        *(u32 *)(t5 + (link_offset)) = t7n;                                    \
    }                                                                          \
    u32 t7c = *(u32 *)(a0 + 4);                                                \
    if (a1 == t7c) {                                                           \
        *(u32 *)(a0 + 4) = t5;                                                 \
    }                                                                          \
    *(u32 *)(a1 + (link_offset)) = 0;

void list_unlink_off192(u32 a0, u32 a1);  // 0x0031ee68: definition moved into src/anon/unit_0031e268.cpp
// 0031f298: LIST<YS::MAGIC>::Remove, now made by gcc in src/yasui/libys/magiclist.cpp
void list_unlink_off124(u32 a0, u32 a1);  // 0x0031fe00: definition moved into src/anon/unit_0031f2f8.cpp
void list_unlink_off24(u32 a0, u32 a1);  // 0x003201e8: definition moved into src/anon/unit_0031f2f8.cpp
void list_unlink_off2232(u32 a0, u32 a1);  // 0x00320468: definition moved into src/anon/unit_0031f2f8.cpp
// 003204c8: LIST<YS::ITEM_EFFECT>::Remove, now made by gcc in src/yasui/libys/itemeffectlist.cpp
void list_unlink_off80(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00320828: definition moved into src/anon/unit_00320528.cpp
void list_unlink_off36(u32 a0, u32 a1);  // 0x003208a8: definition moved into src/anon/unit_00320528.cpp
// 003216c8: LIST<ATTRACT>::Remove, now made by gcc in src/anon/attractlist.cpp
void list_unlink_off40(u32 a0, u32 a1);  // 0x00321c50: definition moved into src/anon/unit_00321728.cpp
void list_unlink_node(u32 a0, u32 a1);  // 0x00321ce8: definition moved into src/anon/unit_00321728.cpp

#undef UNLINK_BODY

void cmcustom_leave_top_list();  // 0x00271e80: definition moved into src/anon/unit_00271e08.cpp

void Tz__CmAbility__LeaveSelList();  // 0x0027a180: definition moved into src/anon/unit_0027a108.cpp

void cmcustom_leave_list_all();  // 0x002723e0: definition moved into src/anon/unit_00271e08.cpp

void Tz__HelpGra__HelpGra(u32 self);  // 00290610: moved to src/anon/unit_0028f1e0.cpp

u32 Ti__MGObj__MGObj(u32 a0);  // 0x002cff00: definition moved into src/anon/unit_002cf260.cpp

u32 Ti__MGPlayer__MGPlayer(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002d0ef0: definition moved into src/anon/unit_002cf260.cpp

void dk__SpriteMessage__dtor_delete(u32 self);  // 0x0031a2f0: definition moved into src/anon/unit_003197d0.cpp

void dk__Sprite__dtor_delete(u32 self);  // 0x0031ac18: definition moved into src/anon/unit_003197d0.cpp

void dk__Sprite__dtor_delete_2(u32 self);  // 0x0031ad00: definition moved into src/anon/unit_003197d0.cpp

void dk__Sprite3D__dtor_delete(u32 self);  // 0x0031ada0: definition moved into src/anon/unit_003197d0.cpp

void dk__ScisSpriteMessage__dtor_delete(u32 self);  // 0x0031bfc8: definition moved into src/anon/unit_0031b9e0.cpp

void dk__GAUGE_ONE__dtor_delete(u32 self);  // 0x0031d700: definition moved into src/anon/unit_0031b9e0.cpp

void dk__BILLBOARD_DISABLE_REASON__dtor_delete(u32 self);  // 0x0031d840: definition moved into src/anon/unit_0031b9e0.cpp

void big_obj_dtor(u32 self);  // 0x00319fb0: definition moved into src/anon/unit_003197d0.cpp

void YS__PARTY__dtor(u32 self);  // 0x0031e690: definition moved into src/anon/unit_0031e268.cpp

u32 gxx_size_of_encoded_value(u32 a0);  // 0x003149e8: definition moved into src/libsupc++/eh_personality.cpp

u32 size_of_encoded_value(u32 a0);  // 0x00316e20: definition moved into src/libgcc/unwind-dw2.c
