/*
 * System overview: auto-generated collection file of small wrapper functions (each mostly forwards
 *   to one other function), grouped by build options.
 * Not in the current build list (no object file is made from it); 20 unit files note that code came
 *   from here, so it is probably kept as a record of the earlier split.
 * Classes touched: YS::LANDING (1).
 */
#include "../common/types.h"

u32 func_00102508(u32, u32, u32, u32);
u32 func_00102788(u32, u32, u32, u32);
u32 func_00105110(u32, u32, u32, u32);
u32 func_00106420(u32, u32, u32, u32);
u32 kn__PositionBuffer__entry(u32, u32, u32, u32);
u32 kn__PositionBuffer__invalidate(u32, u32, u32, u32);
u32 kn__Vif1PacketBuffer__setPacketBuffer(u32, u32, u32, u32);
u32 kn__Vif1PacketBuffer__releasePacketBuffer(u32, u32, u32, u32);
u32 kn__Vif1PacketBuffer__saveCurrent(u32, u32, u32, u32);
u32 kn__Vif1PacketBuffer__restoreCurrent(u32, u32, u32, u32);
u32 kn__Vif1PacketBuffer__getCurrent(u32, u32, u32, u32);
u32 kn__Vif1PacketBuffer__getUsedSize(u32, u32, u32, u32);
u32 kn__Vif1PacketBuffer__openGsRegisterPacket(u32, u32, u32, u32);
u32 kn__Vif1PacketBuffer__setGsRegisterPacket(u32, u32, u32, u32);
u32 kn__Vif1PacketBuffer__closeGsRegisterPacket(u32, u32, u32, u32);
u32 kn__Vif1PacketBuffer__restoreTop(u32, u32, u32, u32);
u32 kn__Vif1PacketBuffer__addGsDirectPacket(u32, u32, u32, u32);
u32 forward_sub24_to_133848(u32, u32, u32, u32);  // forward_sub24_to_133848
u32 kn__Vif1__addGsDirectPacket(u32, u32, u32, u32);
u32 dk__GAUGE__clearObjs(u32, u32, u32, u32);
u32 dk__GAUGE__setObj(u32, u32, u32, u32);
u32 dk__GAUGE__clearObj(u32, u32, u32, u32);
u32 dk__GAUGE__resetFlag(u32, u32, u32, u32);
u32 dk__GAUGE__getObjAt(u32, u32, u32, u32);
u32 dk__ObjCamera__update(u32, u32, u32, u32);
u32 dk__OctCollFile__getPolygon(u32, u32, u32, u32);
u32 dk__OctCollFile__getPlane(u32, u32, u32, u32);
u32 dk__OctCollFile__getVertex(u32, u32, u32, u32);
u32 dk__OctCollFile__getBoundingBox(u32, u32, u32, u32);
u32 dk_octdrawfile_set_sky_object(u32, u32, u32, u32);
u32 dk__OctDrawFile__insertDrawObject(u32, u32, u32, u32);
u32 func_00149370(u32, u32, u32, u32);
u32 dk__MapFile__setMapFile(u32, u32, u32, u32);
u32 dk__Fade__update(u32, u32, u32, u32);
u32 func_0014b248(u32, u32, u32, u32);
u32 func_00170518(u32, u32, u32, u32);
u32 YS__SAVERAM_BATTLE__set_partram(u32, u32, u32, u32);
u32 YS__MISSION__complete(u32, u32, u32, u32);
u32 YS__PRIORITYTARGET__clear(u32, u32, u32, u32);
u32 offset_table_get_or_default(u32, u32, u32, u32);
u32 YS__INDICATION__init_field(u32, u32, u32, u32);
u32 YS__INDICATION__init_area(u32, u32, u32, u32);
u32 counter_inc_cap99(u32, u32, u32, u32);
u32 area_lottery_reset(u32, u32, u32, u32);
u32 shake_wave_set(u32, u32, u32, u32);
u32 shake_wave_update(u32, u32, u32, u32);
u32 Tz__LayFile__Init(u32, u32, u32, u32);
u32 func_00290668(u32, u32, u32, u32);
u32 voice_stream_fade(u32, u32, u32, u32);
u32 se_bank_lookup_loaded(u32, u32, u32, u32);
u32 sceVu0MulMatrix(u32, u32, u32, u32);
u32 bzero(u32, u32, u32, u32);
u32 memset(u32, u32, u32, u32);
u32 _signal_r(u32, u32, u32, u32);
u32 sprintf(u32, u32, u32, u32);
u32 _strtol_r(u32, u32, u32, u32);
u32 _setlocale_r(u32, u32, u32, u32);
u32 list_unlink_off80(u32, u32, u32, u32);

extern u8 D_0032ba38;
extern u8 area_current;
extern u8 saveram_battle;
extern u8 kn_memory_allocator_vtable;
extern u8 kn_camera_vtable;
extern u8 D_00340f30;
extern u8 kn_friend_personality_vtable;
extern u8 kn_model_vtable;
extern u8 kn_motion_vtable;
extern u8 kn_animation_work_vtable;
extern u8 kn_vif1_packet_buffer;
extern u8 dk_gauge_work;
extern u8 dk_rect_param_base_vtable;
extern u8 dk_obj_camera_instance;
extern u8 D_00348d58;
extern u8 D_00348d68;
extern u8 dk_blur_ft4;
extern u8 dk_fade_3d;
extern u8 dk_fade_wide_mask_before;
extern u8 D_00352a20;
extern u8 D_00352b60;
extern u8 yi_image_vtable;
extern u8 yi_sprite_vtable;
extern u8 yi_vibration_vtable;
extern u8 tz_lay_file_vtable;
extern u8 landing_bar_file_name;
extern u8 worldmap_camera_vtable;
extern u8 ti_action_po_jump_vtable;
extern u8 D_00363410;
extern u8 menu_widget_vtable;
extern u8 std_type_info_vtable;
extern u8 str_gumibattle_advice_imz_fmt;
extern u8 str_minigame_bar_fmt;
extern u8 D_0039ea50;
extern u8 kn_vu1draw_fb2tex_packet;
extern u8 kn_friend_warp_points;
extern u8 dk_dbuf_buffer;
extern u8 ys_player_res;
extern u8 D_01c60d10;
extern u8 D_01d48dc0;
extern u8 ys_attack_check_list;
extern u8 D_01d5baa0;
extern u8 D_01d9e900;
extern u8 se_bank_table;

// 00102c18: FIELD::CreateTask, moved to src/common/unit_00102a70.cpp

// 00102f08: moved to src/common/title.cpp

// 001031b0: MENU::CreateTaskManager, moved to src/common/unit_001031b0.cpp

// 00103b48: moved to src/common/unit_001031b0.cpp

// 00103e78: moved to src/common/unit_001031b0.cpp

// 00104588: moved to src/common/gumimenu.cpp

// 00105d78: moved to src/common/shop.cpp

u32 register_static_buffer(u32 a0, u32 a1, u32 a2, u32 a3);  // 0010a5f0: moved to src/anon/unit_00109c30.cpp

u32 kn__VU1Draw__frameBuffer2Texture(u32 a0, u32 a1, u32 a2, u32 a3);  // 0010ab80: moved to src/anon/unit_0010a918.cpp

u32 kn__Friend__invalidateWarpPoint(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00111000: definition moved into src/anon/unit_00110b00.cpp

u32 kn__Friend__addWarpPoint(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00111020: definition moved into src/anon/unit_00110b00.cpp

u32 kn__FriendPersonality__deletingDtor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00113688: definition moved into src/anon/unit_00113628.cpp

u32 kn__Vif1__setPacketBuffer(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00133cf0: definition moved into src/anon/unit_00133cf0.cpp

u32 kn__Vif1__releasePacketBuffer(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00133d18: definition moved into src/anon/unit_00133cf0.cpp

u32 kn__Vif1__saveCurrent(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00133f20: definition moved into src/anon/unit_00133cf0.cpp

u32 kn__Vif1__restoreCurrent(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00133f40: definition moved into src/anon/unit_00133cf0.cpp

u32 kn__Vif1__getUsedSize(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00133f60: definition moved into src/anon/unit_00133cf0.cpp

u32 kn__Vif1__getCurrent(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00134258: definition moved into src/anon/unit_00133cf0.cpp

u32 kn__Vif1__addGsDirectPacket(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001342c8: definition moved into src/anon/unit_00133cf0.cpp

u32 vif1_add_cnt_tag(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00134320: definition moved into src/anon/unit_00133cf0.cpp

u32 kn__Vif1__openGsRegisterPacket(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00134408: definition moved into src/anon/unit_00133cf0.cpp

u32 kn__Vif1__setGsRegisterPacket(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00134428: definition moved into src/anon/unit_00133cf0.cpp

u32 kn__Vif1__closeGsRegisterPacket(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00134450: definition moved into src/anon/unit_00133cf0.cpp

u32 kn__Vif1__restoreTop(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00134470: definition moved into src/anon/unit_00133cf0.cpp

u32 kn__Vif1__addFlushTag(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00134490: definition moved into src/anon/unit_00133cf0.cpp

u32 gauge_global_reset_flag(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0013dd78: definition moved into src/anon/unit_0013a8b8.cpp

u32 func_0013dda0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0013dda0: definition moved into src/anon/unit_0013a8b8.cpp

u32 dk__GAUGE__create(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0013ddc0: definition moved into src/anon/unit_0013a8b8.cpp

u32 gauge_global_clear_obj(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0013dde8: definition moved into src/anon/unit_0013a8b8.cpp

u32 func_00140cc8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00140cc8: definition moved into src/anon/unit_0013fca8.cpp

u32 dk__Octree__insertDrawObject(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00143398: definition moved into src/anon/unit_00142c90.cpp

u32 state_set_slot(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001433c0: definition moved into src/anon/unit_00142c90.cpp

u32 dk_octree_get_bounding_box(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001434d0: definition moved into src/anon/unit_00142c90.cpp

u32 dk__Octree__getPolygon(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00143ea8: definition moved into src/anon/unit_00142c90.cpp

u32 dk__Octree__getPlane(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00143ec8: definition moved into src/anon/unit_00142c90.cpp

u32 dk__Octree__getVertex(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00143f50: definition moved into src/anon/unit_00142c90.cpp

// 00149350: moved to src/harata/libdk/mapfile.cpp

// 00149be8: moved to src/harata/libdk/area.cpp

u32 func_0014a768(u32 a0, u32 a1, u32 a2, u32 a3);  // 0014a768: moved to src/anon/unit_00149fa8.cpp

u32 fade_update_3d(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014ac48: definition moved into src/harata/libdk/fade.cpp

u32 fade_update_wide_masks(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014ac90: definition moved into src/harata/libdk/fade.cpp

// 0014e118: moved to src/anon/unit_0014d680.cpp

// 0016e0c8: moved to src/anon/unit_0016d2e0.cpp

// 00179bc8: moved to src/yasui/libys/player.cpp

// 00179be8: moved to src/yasui/libys/player.cpp

u32 func_001913b8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001913b8: definition moved into src/anon/unit_001900d0.cpp

// 001a3a50: moved to src/yasui/libys/effect.cpp

// 001ba138: moved to src/yasui/libys/worldwork.cpp

// 001bb740: moved to src/yasui/libys/mission.cpp

u32 YS__ATTACK_CHECK__dtor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001c0248: definition moved into src/anon/unit_001bff88.cpp

// 001ce2d8: moved to src/anon/unit_001cd660.cpp
u32 YS__PREF__Player(u32 a0, u32 a1, u32 a2, u32 a3);

// 001ce300: moved to src/anon/unit_001cd660.cpp
u32 to_1ce2a0_index_minus1(u32 a0, u32 a1, u32 a2, u32 a3);

// 001ce328: moved to src/anon/unit_001cd660.cpp
u32 YS__PREF__Party(u32 a0, u32 a1, u32 a2, u32 a3);

// 001ce350: moved to src/anon/unit_001cd660.cpp
u32 YS__PREF__Magic(u32 a0, u32 a1, u32 a2, u32 a3);

u32 battle_report_counter_inc(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d96c0: definition moved into src/anon/unit_001d7458.cpp

u32 area_lottery_reset_global(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d9ad8: definition moved into src/anon/unit_001d7458.cpp

// 001e0428: moved to src/anon/unit_001e0398.cpp

// 001e0670: moved to src/anon/unit_001e0398.cpp

u32 pppDrawMatrix(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001eb2a0: definition moved into src/anon/unit_001e8ac8.cpp

u32 pppDrawMatrixLoop(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001f0400: definition moved into src/anon/unit_001ef780.cpp

u32 layfile_construct(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0023f7e0: definition moved into src/anon/unit_0023f5b8.cpp

u32 func_0023f800(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0023f800: definition moved into src/anon/unit_0023f5b8.cpp


u32 Tz__CmGra__Setup(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0027db28: definition moved into src/anon/unit_0027d2e8.cpp

u32 format_gumi_advice_path(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00280420: definition moved into src/anon/unit_0027f2b0.cpp

u32 se_bank_lookup_loaded_default(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002ba810: definition moved into src/anon/unit_002b9ab8.cpp

u32 sound_stream_fade(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002bd760: definition moved into src/anon/unit_002bc978.cpp

u32 func_002ceae8(u32 a0, u32 a1, u32 a2, u32 a3);  // 002ceae8: moved to src/taito/minigame_base.cpp (linked unit)

u32 YS__LANDING__ReadRequest(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_00170518(((u32)(*(u32*)&landing_bar_file_name)), 0x000003b6u, 0x00000000u, a3);
}

u32 signal(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002fed30: definition moved into src/newlib/libc/signal.c

u32 strtol(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002ffbb0: definition moved into src/newlib/libc/strtol.c

u32 setlocale(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x003037c0: definition moved into src/newlib/libc/locale.c

u32 YS__ZONE_BOX__dtor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00321a70: definition moved into src/anon/unit_00321728.cpp

u32 YS__ZONE_INFINITY__dtor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00321aa0: definition moved into src/anon/unit_00321728.cpp

u32 YS__ZONE_CYLINDER__dtor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00321ad0: definition moved into src/anon/unit_00321728.cpp

u32 func_00321b00(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00321b00: definition moved into src/anon/unit_00321728.cpp

u32 worldmap__Camera__dtor_delete(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x003251f8: definition moved into src/anon/unit_00324808.cpp
