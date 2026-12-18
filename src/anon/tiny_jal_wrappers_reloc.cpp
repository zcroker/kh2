/*
 * System overview: auto-generated collection file of small wrapper functions (each mostly forwards
 *   to one other function), grouped by build options.
 * Not in the current build list (no object file is made from it); 27 unit files note that code came
 *   from here, so it is probably kept as a record of the earlier split.
 */
#include "../common/types.h"

u32 getGumiBattleStageNo(u32, u32, u32, u32);
u32 kn__FriendPersonality__FriendPersonality_base(u32, u32, u32, u32);
u32 kn__Motion__ctor(u32, u32, u32, u32);  // obj_ctor_347b88
u32 func_00138c10(u32, u32, u32, u32);
u32 dk__Ft4Base__Ft4Base(u32, u32, u32, u32);
u32 dk__RectBase__createPacket(u32, u32, u32, u32);
u32 YS__ENEMY__ENEMY_base(u32, u32, u32, u32);
u32 YS__SAVERAM_BATTLE__get_partram(u32, u32, u32, u32);
u32 YS__SAVERAM_BATTLE__get_formram(u32, u32, u32, u32);
u32 YS__ITEM__MakeMessage(u32, u32, u32, u32);
u32 YS__PRIZE__PRIZE(u32, u32, u32, u32);
u32 func_001ae9a0(u32, u32, u32, u32);
u32 YS__ZAKO__ZAKO_base(u32, u32, u32, u32);
u32 YS__MISSION__MISSION(u32, u32, u32, u32);
u32 request_pool_block64(u32, u32, u32, u32);  // request_pool_block64
u32 YS__MUTEX__is_lock(u32, u32, u32, u32);
u32 registry96_find_slot(u32, u32, u32, u32);
u32 YS__CROWDOBJ__CROWDOBJ_base(u32, u32, u32, u32);
u32 func_002361d0(u32, u32, u32, u32);
u32 func_00239870(u32, u32, u32, u32);
u32 Tz__MultiSeq__DeleteSeqArray(u32, u32, u32, u32);
u32 Ti__MGObj__release_work(u32, u32, u32, u32);
u32 obj_init_field1416_bit800(u32, u32, u32, u32);  // obj_init_field1416_bit800
u32 Ti__MGPlayer__MGPlayer_2(u32, u32, u32, u32);
u32 Ti__MGHachimitsuYukidama__MGHachimitsuYukidama(u32, u32, u32, u32);
u32 scePad2CreateSocket(u32, u32, u32, u32);
u32 scePrintf(u32, u32, u32, u32);

extern u8 saveram_battle;
extern u8 kn_tink_vtable;
extern u8 kn_motion_raw_vtable;
extern u8 dk_sprite_vtable;
extern u8 dk_sprite_image_vtable;
extern u8 dk_obj2d_vtable;
extern u8 dk_ft4_vtable;
extern u8 D_00349dc0;
extern u8 D_00349dd8;
extern u8 D_0034d7b0;
extern u8 D_00350d68;
extern u8 ys_zako_vtable;
extern u8 ys_largezako_vtable;
extern u8 ys_crowd_m_ex760_vtable;
extern u8 ys_prize_mu_vtable;
extern u8 ys_mutex_2;
extern u8 ys_prize_kind7_vtable;
extern u8 ys_prize_po_vtable;
extern u8 ys_prize_ca_vtable;
extern u8 ys_prize_tt_vtable;
extern u8 ys_prize_tr_vtable;
extern u8 ys_prize_colosseum_vtable;
extern u8 ys_prize_kind16_vtable;
extern u8 tz_multi_seq_vtable;
extern u8 ti_mini_game_vtable;
extern u8 ti_mg_oarashi_balloon_vtable;
extern u8 ti_mg_hachimitsu_pod_vtable;
extern u8 ti_mg_jump_player_vtable;
extern u8 ti_mg_jump_pooh_vtable;
extern u8 D_0036a070;
extern u8 D_003757e0;
extern u8 str_cdchgsys_illegal_call;
extern u8 ys_item_command_message_buffer;
extern u8 ys_mission_work;
extern u8 ys_selector_entries;
extern u8 D_01d5ba10;

// 00105f98: moved to src/common/world.cpp

u32 kn__Tink__Tink(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0011a460: definition moved into src/anon/unit_0011a260.cpp

u32 kn__Tink__Tink_2(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0011a490: definition moved into src/anon/unit_0011a260.cpp

u32 kn__MotionRAW__ctor_base(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001316c0: definition moved into src/anon/unit_00131418.cpp

u32 kn__MotionRAW__ctor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001316f0: definition moved into src/anon/unit_00131418.cpp

u32 dk__Ft4__Ft4(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0013ee58: definition moved into src/anon/unit_0013dfb8.cpp

u32 dk__Ft4__Ft4_2(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0013ee88: definition moved into src/anon/unit_0013dfb8.cpp

u32 rect_ctor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014b638: definition moved into src/anon/unit_0014b638.cpp

u32 rect_ctor_base(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014b668: definition moved into src/anon/unit_0014b638.cpp

u32 rect_sprite_ctor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014b7a8: definition moved into src/anon/unit_0014b7a8.cpp

u32 rect_sprite_ctor_base(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014b7f0: definition moved into src/anon/unit_0014b7a8.cpp

// 00167728: moved to src/anon/unit_00167358.cpp

// 0016e090: moved to src/anon/unit_0016d2e0.cpp

u32 func_001a00f0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001a00f0: definition moved into src/anon/unit_0019fb70.cpp

u32 func_001a11b0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001a11b0: definition moved into src/anon/unit_0019fb70.cpp

// 001a37e8: moved to src/anon/unit_001a2a50.cpp

u32 func_001aeb00(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001aeb00: definition moved into src/anon/unit_001ada38.cpp

u32 func_001aeb40(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001aeb40: definition moved into src/anon/unit_001ada38.cpp

// 001b1d20: moved to src/anon/unit_001b1d20.cpp

// 001b1d60: moved to src/anon/unit_001b1d20.cpp

// 001bb288: moved to src/yasui/libys/mission.cpp

// 001c11a8: moved to src/anon/unit_001c0638.cpp
u32 func_001c11a8(u32 a0, u32 a1, u32 a2, u32 a3);

u32 YS__LARGEZAKO__LARGEZAKO(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001c4120: definition moved into src/anon/unit_001c4120.cpp

u32 YS__CROWD_M_EX760__CROWD_M_EX760(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001c51a0: definition moved into src/anon/unit_001c5168.cpp

// 0x1c7bc8: moved to src/anon/unit_001c7bc8.cpp

u32 YS__PRIZE_KIND7__PRIZE_KIND7(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001ca678: definition moved into src/anon/unit_001ca638.cpp

u32 YS__PRIZE_PO__PRIZE_PO_base(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001cbb18: definition moved into src/anon/unit_001ca8e0.cpp

u32 YS__PRIZE_PO__PRIZE_PO(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001cbb58: definition moved into src/anon/unit_001ca8e0.cpp

// 001cc048: moved to src/anon/unit_001cc048.cpp

// 001ccdf8: moved to src/anon/unit_001cc868.cpp

// 001cce38: moved to src/anon/unit_001cc868.cpp

u32 YS__PRIZE_TR__PRIZE_TR_base(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d2810: definition moved into src/anon/unit_001d2810.cpp

u32 YS__PRIZE_TR__PRIZE_TR(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d2850: definition moved into src/anon/unit_001d2810.cpp

// 001d33e0: moved to src/anon/unit_001d30b0.cpp

u32 YS__PRIZE_COLOSSEUM__PRIZE_COLOSSEUM(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d7458: definition moved into src/anon/unit_001d7458.cpp

u32 YS__PRIZE_KIND16__PRIZE_KIND16(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001da1d8: definition moved into src/anon/unit_001d9d00.cpp

u32 Tz__MultiSeq__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3);  // 0028e000: moved to src/anon/unit_0028c878.cpp

u32 Tz__MultiSeq__dtor_complete(u32 a0, u32 a1, u32 a2, u32 a3);  // 0028e040: moved to src/anon/unit_0028c878.cpp

u32 func_002c9ed8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x2c9ed8: moved to src/anon/unit_002c9998.cpp


u32 Ti__MiniGame__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3);  // 002cea28: moved to src/taito/minigame_base.cpp (linked unit)

u32 Ti__MiniGame__dtor(u32 a0, u32 a1, u32 a2, u32 a3);  // 002cea68: moved to src/taito/minigame_base.cpp (linked unit)

u32 Ti__MGOarashiBalloon__MGOarashiBalloon(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002d6990: definition moved into src/anon/unit_002d62d0.cpp

u32 Ti__MGOarashiBalloon__MGOarashiBalloon_2(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002d69c8: definition moved into src/anon/unit_002d62d0.cpp

u32 Ti__MGHachimitsuPod__MGHachimitsuPod_2(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002db680: definition moved into src/anon/unit_002da040.cpp

u32 obj_ctor_basic(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002db6b0: definition moved into src/anon/unit_002da040.cpp

u32 Ti__MGJumpPlayer__ctor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002dd6d0: definition moved into src/anon/unit_002dd650.cpp

u32 Ti__MGJumpPooh__MGJumpPooh(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002dd700: definition moved into src/anon/unit_002dd650.cpp

u32 Ti__MGJumpPooh__MGJumpPooh_2(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002de750: definition moved into src/anon/unit_002de3c8.cpp

u32 obj_ctor_arg(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002de788: definition moved into src/anon/unit_002de3c8.cpp

u32 sceCdChgSys(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002f7fe8: definition moved into src/sdk/libcdvd_002f77b0.c

u32 dk__SpriteMessage__dtor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0031a2b0: definition moved into src/anon/unit_003197d0.cpp

u32 dk__SpriteImage__dtor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0031ab38: definition moved into src/anon/unit_003197d0.cpp

u32 dk__Sprite__dtor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0031abd8: definition moved into src/anon/unit_003197d0.cpp

u32 dk__Sprite__dtor_2(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0031acc0: definition moved into src/anon/unit_003197d0.cpp

u32 dk__Sprite3D__dtor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0031ad60: definition moved into src/anon/unit_003197d0.cpp

u32 dk__ReactionDecideSprite__dtor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0031af68: definition moved into src/anon/unit_003197d0.cpp

u32 dk__ScisSpriteMessage__dtor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0031c028: definition moved into src/anon/unit_0031b9e0.cpp

u32 dk__Sprite__dtor_3(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0031cd50: definition moved into src/anon/unit_0031b9e0.cpp

u32 dk__GAUGE_ONE__dtor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0031d6c0: definition moved into src/anon/unit_0031b9e0.cpp

u32 dk__BILLBOARD_DISABLE_REASON__dtor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0031d800: definition moved into src/anon/unit_0031b9e0.cpp

u32 sa__MUSICAL_CLEAR__dtor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00321da8: definition moved into src/anon/unit_00321728.cpp

u32 sa__MUSICAL_TARGET__dtor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x003228c8: definition moved into src/anon/unit_00321728.cpp

u32 Tz__LaySeq__dtor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00323b50: definition moved into src/anon/unit_00323978.cpp

u32 Tz__LaySeqMess__dtor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00323bf0: definition moved into src/anon/unit_00323978.cpp

u32 dk__Sprite__dtor_4(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00323c90: definition moved into src/anon/unit_00323978.cpp

u32 Tz__LightCur__dtor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00323d30: definition moved into src/anon/unit_00323978.cpp
