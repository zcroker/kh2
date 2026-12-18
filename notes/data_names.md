# Proposed names for data labels (D_xxxxxxxx)

Status: 367 of the 374 proposals are applied (marked `applied: name` in the tables, in snake_case);
7 are skipped (marked `skipped`; reasons in "Apply names" at the end).

## How this list was made

- Every `D_xxxxxxxx` token in `src/` (not `src/data/`) was counted: 3988 different labels,
  60546 uses. The "uses" column is that count (it also counts extern lines and comments).
- The type comes from the definition in `src/data/*.c` (or a unit file). "bss (no definition)"
  means the address is above 0x37a800: no file defines it; the build gives it its address only
  from the name (see section 6).
- Evidence is from named functions in `src/` and from the data itself (vtable entries, strings
  read from the retail ELF, table contents).
- `sure`: a named getter/setter returns or stores exactly this label, or a vtable holds the
  class's own destructor / methods, or the data contents leave no doubt.
- `likely`: the label is used almost only by one class or module and its role is read from the
  code (selector, layout, work buffer, ...). Check one use before applying.
- Names use `Module_role` or `Class_vtable` (C++ `::` written as `_`). No name here is used by
  any identifier in `src/` or `functions.tsv` today (checked; `rand_seed` was taken by a
  function, so the seed is `rand_state`).

## Vtable naming rule

A table is named after the class whose deleting destructor (`X__dtor_delete`,
`X__deletingDtor`, `D0`) or destructor (`X__dtor`) it holds. If it has no destructor entry, it is
named after the one class whose own methods or `_OVR_` overrides it holds (all others are base
classes such as YS::OBJ, YS::STDOBJ, Ti::MGObj, dk::Obj2D). Tables whose entries are all
`func_xxxxxxxx` or only base-class methods are not named.

## 1. Vtables and object method tables

| address | proposed name | type (where defined) | conf | uses | evidence |
|---|---|---|---|---|---|
| D_00347f98 | dk_Obj2D_vtable (applied: `dk_obj2d_vtable`) | void *[6] (data_00347cf4.c) | sure | 816 | vtable: deleting dtor dk__Obj2D::dtor_delete |
| D_00347e60 | dk_Sprite_vtable (applied: `dk_sprite_vtable`) | void *[8] (data_00347cf4.c) | sure | 796 | vtable: deleting dtor dk__Sprite::dtor_delete |
| D_0035eb98 | Tz_Layout_vtable (applied: `tz_layout_vtable`) | Fn[8] (data_0035e020.c) | sure | 204 | vtable: deleting dtor Tz__Layout::dtor_delete |
| D_00347e80 | dk_SpriteImage_vtable (applied: `dk_sprite_image_vtable`) | void *[8] (data_00347cf4.c) | sure | 100 | vtable: deleting dtor dk__SpriteImage::dtor_delete |
| D_00350e48 | YS_VOICE_EE_vtable (applied: `ys_voice_ee_vtable`) | void *[6] (data_003509b0.c) | sure | 54 | vtable: dtor YS__VOICE_EE::dtor |
| D_00351228 | YS_PLAYER_COMMAND_vtable (applied: `ys_player_command_vtable`) | void *[8] (data_003509b0.c) | sure | 34 | vtable: deleting dtor YS__PLAYER_COMMAND::dtor_delete |
| D_0035f3a0 | Tz_SaveFile_vtable (applied: `tz_save_file_vtable`) | void *[2] (data_0035ecc8.c) | sure | 33 | vtable: deleting dtor Tz__SaveFile::dtor_delete |
| D_00348608 | dk_GAUGE_PARTY_vtable (applied: `dk_gauge_party_vtable`) | void *[12] (data_00347cf4.c) | sure | 33 | vtable: deleting dtor dk__GAUGE_PARTY::dtor_delete |
| D_00350e60 | YS_VOICE_IOP_vtable (applied: `ys_voice_iop_vtable`) | void *[6] (data_003509b0.c) | sure | 32 | vtable: deleting dtor YS__VOICE_IOP::dtor_delete |
| D_00347848 | kn_Tink_vtable (applied: `kn_tink_vtable`) | void *[14] (data_00344800.c) | sure | 31 | vtable: deleting dtor kn__Tink::dtor_delete |
| D_00347bd8 | kn_MotionRAW_vtable (applied: `kn_motion_raw_vtable`) | void *[10] (data_00344800.c) | sure | 31 | vtable: deleting dtor kn__MotionRAW::dtor_delete |
| D_003629e8 | Ti_MGJump_vtable (applied: `ti_mg_jump_vtable`) | void *[8] (data_00361f64.c) | sure | 30 | vtable: deleting dtor Ti__MGJump::dtor_delete |
| D_00362158 | Ti_MGOarashi_vtable (applied: `ti_mg_oarashi_vtable`) | void *[14] (data_00361f64.c) | sure | 28 | vtable: dtor Ti__MGOarashi::dtor |
| D_003461e8 | kn_Donald_vtable (applied: `kn_donald_vtable`) | void *[14] (data_00344800.c) | sure | 28 | vtable: deleting dtor kn__Donald::dtor_delete |
| D_00346658 | kn_Auron_vtable (applied: `kn_auron_vtable`) | void *[14] (data_00344800.c) | sure | 28 | vtable: deleting dtor kn__Auron::dtor_delete |
| D_00346b08 | kn_Aladdin_vtable (applied: `kn_aladdin_vtable`) | void *[14] (data_00344800.c) | sure | 28 | vtable: deleting dtor kn__Aladdin::dtor_delete |
| D_00346cd8 | kn_Sparrow_vtable (applied: `kn_sparrow_vtable`) | void *[14] (data_00344800.c) | sure | 28 | vtable: deleting dtor kn__Sparrow::dtor_delete |
| D_00347a28 | kn_ModelSKL_vtable (applied: `kn_model_skl_vtable`) | void *[26] (data_00344800.c) | sure | 28 | vtable: deleting dtor kn__ModelSKL::dtor_delete |
| D_00347c30 | kn_TEXAnmWork_vtable (applied: `kn_tex_anm_work_vtable`) | void *[12] (data_00344800.c) | sure | 28 | vtable: deleting dtor kn__TEXAnmWork::dtor_delete |
| D_00347c60 | kn_UVScrollWork_vtable (applied: `kn_uv_scroll_work_vtable`) | void *[10] (data_00344800.c) | sure | 28 | vtable: deleting dtor kn__UVScrollWork::dtor_delete |
| D_003464b0 | kn_Goofy_vtable (applied: `kn_goofy_vtable`) | void *[14] (data_00344800.c) | sure | 27 | vtable: deleting dtor kn__Goofy::dtor_delete |
| D_00346960 | kn_Mulan_vtable (applied: `kn_mulan_vtable`) | void *[14] (data_00344800.c) | sure | 27 | vtable: deleting dtor kn__Mulan::dtor_delete |
| D_00347808 | kn_Peterpan_vtable (applied: `kn_peterpan_vtable`) | void *[12] (data_00344800.c) | sure | 27 | vtable: deleting dtor kn__Peterpan::dtor_delete |
| D_003479a8 | kn_ModelBG_vtable (applied: `kn_model_bg_vtable`) | void *[26] (data_00344800.c) | sure | 27 | vtable: deleting dtor kn__ModelBG::dtor_delete |
| D_00347bb0 | kn_MotionPrototype0_vtable (applied: `kn_motion_prototype0_vtable`) | void *[10] (data_00344800.c) | sure | 27 | vtable: deleting dtor kn__MotionPrototype0::dtor_delete |
| D_0035ebd8 | Tz_LayFile_vtable (applied: `tz_lay_file_vtable`) | Fn[2] (data_0035e020.c) | sure | 27 | vtable: deleting dtor Tz__LayFile::dtor_delete |
| D_003477a0 | kn_Genie_vtable (applied: `kn_genie_vtable`) | void *[14] (data_00344800.c) | sure | 25 | vtable: deleting dtor kn__Genie::dtor_delete |
| D_0034a800 | dk_FACE_vtable (applied: `dk_face_vtable`) | void *[8] (data_00347cf4.c) | sure | 25 | vtable: deleting dtor dk__FACE::dtor_delete |
| D_003525e8 | YS_COMBOCOUNTER_vtable (applied: `ys_combocounter_vtable`) | void *[10] (data_003509b0.c) | sure | 24 | vtable: deleting dtor YS__COMBOCOUNTER::dtor_delete |
| D_00362060 | Ti_MGPlayer_vtable (applied: `ti_mg_player_vtable`) | void *[44] (data_00361f64.c) | sure | 24 | vtable: dtor Ti__MGPlayer::dtor |
| D_00362eb8 | Ti_MG_EHSidecar_vtable (applied: `ti_mg_eh_sidecar_vtable`) | void *[14] (data_00361f64.c) | sure | 24 | vtable: deleting dtor Ti__MG_EHSidecar::dtor_delete |
| D_00352a38 | YS_SIZEBLOCK_vtable (applied: `ys_sizeblock_vtable`) | void *[10] (data_003509b0.c) | sure | 23 | vtable: deleting dtor YS__SIZEBLOCK::dtor_delete |
| D_0035f4b0 | Tz_MenuFile_vtable (applied: `tz_menu_file_vtable`) | void *[2] (data_0035ecc8.c) | sure | 23 | vtable: deleting dtor Tz__MenuFile::dtor_delete |
| D_00361980 | worldmap_MessageWidget_vtable (applied: `worldmap_message_widget_vtable`) | void *[6] (data_0035ecc8.c) | sure | 23 | vtable: deleting dtor worldmap__MessageWidget::dtor_delete |
| D_00345cf8 | kn_FriendPersonality_vtable (applied: `kn_friend_personality_vtable`) | void *[14] (data_00344800.c) | sure | 23 | vtable: deleting dtor kn__FriendPersonality::dtor_delete |
| D_0035eac8 | YI_IMAGE_FREEZE_vtable (applied: `yi_image_freeze_vtable`) | Fn[4] (data_0035e020.c) | sure | 23 | vtable: deleting dtor YI__IMAGE_FREEZE::dtor_delete |
| D_0035eae8 | YI_SPRITE_vtable (applied: `yi_sprite_vtable`) | Fn[4] (data_0035e020.c) | sure | 23 | vtable: deleting dtor YI__SPRITE::dtor_delete |
| D_0035eb08 | YI_LAYOUT_vtable (applied: `yi_layout_vtable`) | Fn[2] (data_0035e020.c) | sure | 23 | vtable: deleting dtor YI__LAYOUT::dtor_delete |
| D_0034c750 | dk_BgObj_vtable (applied: `dk_bg_obj_vtable`) | void *[6] (data_0034b248.c) | sure | 22 | vtable: dtor dk__BgObj::dtor |
| D_00363808 | menu_Window_vtable (applied: `menu_window_vtable`) | void *[8] (data_00361f64.c) | sure | 21 | vtable: deleting dtor menu__Window::dtor_delete |
| D_00347940 | kn_Model_vtable (applied: `kn_model_vtable`) | void *[26] (data_00344800.c) | sure | 21 | vtable: deleting dtor kn__Model::dtor_delete |
| D_00350bf0 | YS_WINDOW_CREDIT_vtable (applied: `ys_window_credit_vtable`) | void *[16] (data_003509b0.c) | sure | 20 | vtable: dtor YS__WINDOW_CREDIT::dtor |
| D_00350c50 | YS_WINDOW_vtable (applied: `ys_window_vtable`) | void *[14] (data_003509b0.c) | sure | 20 | vtable: dtor YS__WINDOW::dtor |
| D_00362230 | Ti_MGOarashiGimObj_vtable (skipped) | void *[36] (data_00361f64.c) | likely | 20 | vtable: Ti::MGOarashiGimObj::_OVR_initialize/_OVR_exec overrides (slot 1 is Ti::MGOarashi::dtor_delete, probably a shared body) |
| D_00361de8 | dk_WM_LANDING_INFO_vtable (applied: `dk_wm_landing_info_vtable`) | void *[6] (data_0035ecc8.c) | sure | 20 | vtable: dtor dk__WM_LANDING_INFO::dtor |
| D_003478b0 | kn_ChickenLittle_vtable (applied: `kn_chicken_little_vtable`) | void *[16] (data_00344800.c) | sure | 20 | vtable: dtor kn__ChickenLittle::dtor |
| D_0035ead8 | YI_IMAGE_vtable (applied: `yi_image_vtable`) | Fn[4] (data_0035e020.c) | sure | 20 | vtable: deleting dtor YI__IMAGE::dtor_delete |
| D_003486d8 | dk_Ft4_vtable (applied: `dk_ft4_vtable`) | void *[6] (data_00347cf4.c) | sure | 20 | vtable: deleting dtor dk__Ft4::dtor_delete |
| D_0035f440 | Tz_MultiSeq_vtable (applied: `tz_multi_seq_vtable`) | void *[6] (data_0035ecc8.c) | sure | 19 | vtable: deleting dtor Tz__MultiSeq::dtor_delete |
| D_003476f0 | kn_Stitch_vtable (applied: `kn_stitch_vtable`) | void *[14] (data_00344800.c) | sure | 19 | vtable: dtor kn__Stitch::dtor |
| D_00347a90 | kn_ModelMulti_vtable (applied: `kn_model_multi_vtable`) | void *[24] (data_00344800.c) | sure | 19 | vtable: deleting dtor kn__ModelMulti::dtor_delete |
| D_00347b88 | kn_Motion_vtable (applied: `kn_motion_vtable`) | void *[10] (data_00344800.c) | sure | 19 | vtable: deleting dtor kn__Motion::dtor_delete |
| D_00347c00 | kn_AnimationWork_vtable (applied: `kn_animation_work_vtable`) | void *[12] (data_00344800.c) | sure | 19 | vtable: deleting dtor kn__AnimationWork::dtor_delete |
| D_00362dc8 | Ti_MG_ALEscape_vtable (applied: `ti_mg_al_escape_vtable`) | void *[14] (data_00361f64.c) | sure | 18 | vtable: deleting dtor Ti__MG_ALEscape::dtor_delete |
| D_0035eb40 | YI_VIBRATION_vtable (applied: `yi_vibration_vtable`) | Fn[2] (data_0035e020.c) | sure | 18 | vtable: deleting dtor YI__VIBRATION::dtor_delete |
| D_003625a8 | Ti_MGHachimitsu_vtable (applied: `ti_mg_hachimitsu_vtable`) | void *[14] (data_00361f64.c) | sure | 17 | vtable: deleting dtor Ti__MGHachimitsu::dtor_delete |
| D_00348590 | dk_COMMAND_DRAW_vtable (applied: `dk_command_draw_vtable`) | void *[8] (data_00347cf4.c) | sure | 17 | vtable: deleting dtor dk__COMMAND_DRAW::dtor_delete |
| D_00350e78 | YS_VOICE_vtable (applied: `ys_voice_vtable`) | void *[4] (data_003509b0.c) | sure | 16 | vtable: deleting dtor YS__VOICE::dtor_delete |
| D_0034a958 | dk_GAUGE_ONE_vtable (applied: `dk_gauge_one_vtable`) | void *[6] (data_00347cf4.c) | sure | 16 | vtable: deleting dtor dk__GAUGE_ONE::dtor_delete |
| D_0034c6e0 | dk_SpotBlend_vtable (applied: `dk_spot_blend_vtable`) | void *[4] (data_0034b248.c) | sure | 15 | vtable: deleting dtor dk__SpotBlend::dtor_delete |
| D_0034c720 | dk_Sky_vtable (applied: `dk_sky_vtable`) | void *[6] (data_0034b248.c) | sure | 15 | vtable: deleting dtor dk__Sky::dtor_delete |
| D_003619a8 | worldmap_RootWindow_vtable (applied: `worldmap_root_window_vtable`) | void *[8] (data_0035ecc8.c) | sure | 14 | vtable: dtor worldmap__RootWindow::dtor |
| D_0034a548 | dk_COUNTER_vtable (applied: `dk_counter_vtable`) | void *[8] (data_00347cf4.c) | sure | 14 | vtable: deleting dtor dk__COUNTER::dtor_delete |
| D_0034a568 | dk_INFORMATION_WINDOW_vtable (applied: `dk_information_window_vtable`) | void *[6] (data_00347cf4.c) | sure | 14 | vtable: deleting dtor dk__INFORMATION_WINDOW::dtor_delete |
| D_00361f70 | Ti_MiniGame_vtable (applied: `ti_mini_game_vtable`) | void *[12] (data_00361f64.c) | sure | 13 | vtable: deleting dtor Ti__MiniGame::dtor_delete |
| D_0034a618 | dk_GET_MUNNY_vtable (applied: `dk_get_munny_vtable`) | void *[6] (data_00347cf4.c) | sure | 13 | vtable: deleting dtor dk__GET_MUNNY::dtor_delete |
| D_0034a660 | dk_NEXT_EXP_vtable (applied: `dk_next_exp_vtable`) | void *[6] (data_00347cf4.c) | sure | 13 | vtable: deleting dtor dk__NEXT_EXP::dtor_delete |
| D_00347d90 | dk_TREASURE_EVENT_INFO_vtable (applied: `dk_treasure_event_info_vtable`) | void *[8] (data_00347cf4.c) | sure | 12 | vtable: deleting dtor dk__TREASURE_EVENT_INFO::dtor_delete |
| D_00347dd0 | dk_TREASURE_BOX_INFO_vtable (applied: `dk_treasure_box_info_vtable`) | void *[14] (data_00347cf4.c) | sure | 12 | vtable: deleting dtor dk__TREASURE_BOX_INFO::dtor_delete |
| D_003485b0 | dk_COMMAND_ONE_vtable (applied: `dk_command_one_vtable`) | void *[8] (data_00347cf4.c) | sure | 12 | vtable: deleting dtor dk__COMMAND_ONE::dtor_delete |
| D_003486b0 | dk_LockOn_vtable (applied: `dk_lock_on_vtable`) | void *[10] (data_00347cf4.c) | sure | 12 | vtable: deleting dtor dk__LockOn::dtor_delete |
| D_0034a5d0 | dk_MISSION_GAUGE_vtable (applied: `dk_mission_gauge_vtable`) | void *[6] (data_00347cf4.c) | sure | 12 | vtable: deleting dtor dk__MISSION_GAUGE::dtor_delete |
| D_0035e1b8 | sa_MUSICAL_COMBO_vtable (applied: `sa_musical_combo_vtable`) | Fn[16] (data_0035e020.c) | sure | 11 | vtable: deleting dtor sa__MUSICAL_COMBO::dtor_delete |
| D_0034a5b0 | dk_TIMER_vtable (applied: `dk_timer_vtable`) | void *[8] (data_00347cf4.c) | sure | 11 | vtable: deleting dtor dk__TIMER::dtor_delete |
| D_00361fc8 | Ti_MGObj_vtable (applied: `ti_mg_obj_vtable`) | void *[34] (data_00361f64.c) | sure | 10 | vtable: dtor Ti__MGObj::dtor |
| D_0035eb60 | Tz_MenuObj_vtable (applied: `tz_menu_obj_vtable`) | Fn[8] (data_0035e020.c) | sure | 10 | vtable: deleting dtor Tz__MenuObj::dtor_delete |
| D_0034ab80 | dk_Exp_vtable (applied: `dk_exp_vtable`) | void *[32] (data_00347cf4.c) | sure | 10 | vtable: deleting dtor dk__Exp::dtor_delete |
| D_0035f490 | Tz_HelpGra_vtable (applied: `tz_help_gra_vtable`) | void *[8] (data_0035ecc8.c) | sure | 9 | vtable: deleting dtor Tz__HelpGra::dtor_delete |
| D_0034aad8 | dk_BILLBOARD_PLACE_vtable (applied: `dk_billboard_place_vtable`) | void *[8] (data_00347cf4.c) | sure | 9 | vtable: deleting dtor dk__BILLBOARD_PLACE::dtor_delete |
| D_00350af0 | YS_WINDOW_CHECK_vtable (applied: `ys_window_check_vtable`) | void *[16] (data_003509b0.c) | sure | 8 | vtable: deleting dtor YS__WINDOW_CHECK::dtor_delete |
| D_00350b30 | YS_WINDOW_TALK_vtable (applied: `ys_window_talk_vtable`) | void *[16] (data_003509b0.c) | sure | 8 | vtable: deleting dtor YS__WINDOW_TALK::dtor_delete |
| D_00361a80 | worldmap_LockOnCamera_vtable (applied: `worldmap_lock_on_camera_vtable`) | void *[4] (data_0035ecc8.c) | sure | 8 | vtable: deleting dtor worldmap__LockOnCamera::dtor_delete |
| D_0034c6c8 | dk_ModelSprite_vtable (applied: `dk_model_sprite_vtable`) | void *[6] (data_0034b248.c) | sure | 8 | vtable: deleting dtor dk__ModelSprite::dtor_delete |
| D_00350c30 | YS_WINDOW_OBJ2D_vtable (applied: `ys_window_obj2d_vtable`) | void *[8] (data_003509b0.c) | sure | 7 | vtable: deleting dtor YS__WINDOW_OBJ2D::dtor_delete |
| D_00363860 | menu_ObjWidget_vtable (applied: `menu_obj_widget_vtable`) | void *[8] (data_00361f64.c) | sure | 7 | vtable: deleting dtor menu__ObjWidget::dtor_delete |
| D_00361e60 | worldmap_CloseUpCamera_vtable (applied: `worldmap_close_up_camera_vtable`) | void *[4] (data_0035ecc8.c) | sure | 7 | vtable: deleting dtor worldmap__CloseUpCamera::dtor_delete |
| D_0035e340 | sa_COUNTDOWN_vtable (applied: `sa_countdown_vtable`) | Fn[6] (data_0035e020.c) | sure | 7 | vtable: deleting dtor sa__COUNTDOWN::dtor_delete |
| D_00350b70 | YS_WINDOW_BALLOON_vtable (applied: `ys_window_balloon_vtable`) | void *[16] (data_003509b0.c) | sure | 5 | vtable: deleting dtor YS__WINDOW_BALLOON::dtor_delete |
| D_003529d8 | YS_ZONE_CYLINDER_vtable (applied: `ys_zone_cylinder_vtable`) | void *[6] (data_003509b0.c) | sure | 5 | vtable: dtor YS__ZONE_CYLINDER::dtor |
| D_003529f0 | YS_ZONE_INFINITY_vtable (applied: `ys_zone_infinity_vtable`) | void *[6] (data_003509b0.c) | sure | 5 | vtable: dtor YS__ZONE_INFINITY::dtor |
| D_00352a08 | YS_ZONE_BOX_vtable (applied: `ys_zone_box_vtable`) | void *[6] (data_003509b0.c) | sure | 5 | vtable: dtor YS__ZONE_BOX::dtor |
| D_0034a440 | dk_ScisSpriteMessage_vtable (applied: `dk_scis_sprite_message_vtable`) | void *[6] (data_00347cf4.c) | sure | 5 | vtable: deleting dtor dk__ScisSpriteMessage::dtor_delete |
| D_00351260 | YS_FIELD_COMMAND_vtable (applied: `ys_field_command_vtable`) | void *[10] (data_003509b0.c) | sure | 4 | vtable: deleting dtor YS__FIELD_COMMAND::dtor_delete |
| D_0035df98 | sa_MUSICAL_CLEAR_vtable (applied: `sa_musical_clear_vtable`) | void *[6] (data_00354bd0.c) | sure | 4 | vtable: dtor sa__MUSICAL_CLEAR::dtor |
| D_0035e2a8 | sa_MUSICAL_TARGET_vtable (applied: `sa_musical_target_vtable`) | Fn[16] (data_0035e020.c) | sure | 4 | vtable: deleting dtor sa__MUSICAL_TARGET::dtor_delete |
| D_00347db0 | dk_TREASURE_PRIZE_INFO_vtable (applied: `dk_treasure_prize_info_vtable`) | void *[8] (data_00347cf4.c) | sure | 4 | vtable: deleting dtor dk__TREASURE_PRIZE_INFO::dtor_delete |
| D_00347e18 | dk_Sprite3D_vtable (applied: `dk_sprite3d_vtable`) | void *[10] (data_00347cf4.c) | sure | 4 | vtable: deleting dtor dk__Sprite3D::dtor_delete |
| D_003485d0 | dk_ReactionDecideSprite_vtable (applied: `dk_reaction_decide_sprite_vtable`) | void *[6] (data_00347cf4.c) | sure | 4 | vtable: dtor dk__ReactionDecideSprite::dtor |
| D_0034a7a0 | dk_CacheBuffLayout_vtable (applied: `dk_cache_buff_layout_vtable`) | void *[8] (data_00347cf4.c) | sure | 4 | vtable: deleting dtor dk__CacheBuffLayout::dtor_delete |
| D_0034a7c0 | dk_Layout_vtable (applied: `dk_layout_vtable`) | void *[6] (data_00347cf4.c) | sure | 4 | vtable: deleting dtor dk__Layout::dtor_delete |
| D_0034aaf8 | dk_BILLBOARD_DISABLE_REASON_vtable (applied: `dk_billboard_disable_reason_vtable`) | void *[8] (data_00347cf4.c) | sure | 3 | vtable: deleting dtor dk__BILLBOARD_DISABLE_REASON::dtor_delete |
| D_0035eaf8 | YI_SEQUENCE_vtable (applied: `yi_sequence_vtable`) | Fn[4] (data_0035e020.c) | sure | 32 | vtable: holds YI::SEQUENCE deleting dtor (_ZN2YI8SEQUENCED0Ev) |
| D_00347e40 | dk_SpriteMessage_vtable (applied: `dk_sprite_message_vtable`) | void *[8] (data_00347cf4.c) | sure | 187 | vtable: dk::SpriteMessage::update and dk::SpriteMessage::draw, dk::Obj2D::leave |
| D_00361da8 | worldmap_Camera_vtable (applied: `worldmap_camera_vtable`) | void *[4] (data_0035ecc8.c) | likely | 70 | vtable: worldmap::Camera::update; used by worldmap::LockOnCamera/ObjCamera/CloseUpCamera ctors |
| D_00350bb0 | YS_WINDOW_BASE_vtable (applied: `ys_window_base_vtable`) | void *[16] (data_003509b0.c) | likely | 66 | vtable: only YS::WINDOW_BASE / YS::WINDOW methods (page_end, draw, update, set_select, close) |
| D_00350ab0 | YS_WINDOW_TUTORIAL_vtable (applied: `ys_window_tutorial_vtable`) | void *[16] (data_003509b0.c) | likely | 39 | vtable: YS::WINDOW_TUTORIAL::draw over YS::WINDOW_BASE methods |
| D_00352560 | YS_MISSION_GAUGE_vtable (applied: `ys_mission_gauge_vtable`) | void *[10] (data_003509b0.c) | likely | 36 | vtable: YS::MISSION_GAUGE::init/deactivate/reset_warning |
| D_003525c8 | YS_MISSION2D_vtable (applied: `ys_mission2d_vtable`) | void *[8] (data_003509b0.c) | likely | 35 | vtable: YS::MISSION2D::init/set_warning |
| D_00362428 | Ti_MGOarashiPo_vtable (applied: `ti_mg_oarashi_po_vtable`) | void *[36] (data_00361f64.c) | sure | 31 | obj method table: Ti::MGOarashiPo::_OVR_initialize/_OVR_pre_exec |
| D_00362908 | Ti_MGHachimitsuPo_vtable (applied: `ti_mg_hachimitsu_po_vtable`) | void *[34] (data_00361f64.c) | sure | 31 | obj method table: Ti::MGHachimitsuPo::_OVR_initialize/_OVR_pre_exec/_OVR_post_exec |
| D_00362ad8 | Ti_MGJumpPooh_vtable (applied: `ti_mg_jump_pooh_vtable`) | void *[36] (data_00361f64.c) | sure | 31 | obj method table: YS::OBJ::VTABLE<MGJumpPooh>::post_exec |
| D_003627c8 | Ti_MGHachimitsuGopher_vtable (applied: `ti_mg_hachimitsu_gopher_vtable`) | void *[36] (data_00361f64.c) | sure | 30 | obj method table: Ti::MGHachimitsuGopher::_OVR_pre_exec/_OVR_exec |
| D_00362a20 | Ti_MGJumpPlayer_vtable (applied: `ti_mg_jump_player_vtable`) | void *[46] (data_00361f64.c) | sure | 24 | obj method table: Ti::MGJumpPlayer::_OVR_initialize/_OVR_exec |
| D_003622c0 | Ti_MGOarashiPlayer_vtable (applied: `ti_mg_oarashi_player_vtable`) | void *[44] (data_00361f64.c) | sure | 20 | obj method table: Ti::MGOarashiPlayer::_OVR_initialize/_OVR_pre_exec |
| D_003625e0 | Ti_MGHachimitsuPlayer_vtable (applied: `ti_mg_hachimitsu_player_vtable`) | void *[46] (data_00361f64.c) | sure | 16 | obj method table: Ti::MGHachimitsuPlayer::_OVR_initialize/_OVR_pre_exec |
| D_00362d20 | Ti_ACTION_PO_JUMP_vtable (applied: `ti_action_po_jump_vtable`) | void *[20] (data_00361f64.c) | sure | 65 | action method table: Ti::ACTION_PO_JUMP::start/control |
| D_00362c18 | Ti_ACTION_PO_JUMP_PLAYER_vtable (applied: `ti_action_po_jump_player_vtable`) | void *[22] (data_00361f64.c) | sure | 22 | action method table: Ti::ACTION_PO_JUMP_PLAYER::start/control |
| D_00362c70 | Ti_ACTION_PO_JUMP_ROO_vtable (applied: `ti_action_po_jump_roo_vtable`) | void *[22] (data_00361f64.c) | sure | 16 | action method table: Ti::ACTION_PO_JUMP_ROO::start |
| D_00362cc8 | Ti_ACTION_PO_JUMP_TIGGER_vtable (applied: `ti_action_po_jump_tigger_vtable`) | void *[22] (data_00361f64.c) | sure | 21 | action method table: Ti::ACTION_PO_JUMP_TIGGER::control |
| D_00352360 | YS_MICKEY_vtable (applied: `ys_mickey_vtable`) | void *[40] (data_003509b0.c) | sure | 20 | obj method table: YS::OBJ::VTABLE<MICKEY>::initialize/_delete, YS::MICKEY::_OVR_pre_exec |
| D_003521e0 | YS_TRPLAYER_vtable (applied: `ys_trplayer_vtable`) | void *[42] (data_003509b0.c) | sure | 13 | obj method table: YS::OBJ::VTABLE<TRPLAYER>::initialize, YS::TRPLAYER::_OVR_exec |
| D_00352410 | YS_SORA_vtable (applied: `ys_sora_vtable`) | void *[42] (data_003509b0.c) | likely | 8 | obj method table: YS::SORA::_OVR_exec over YS::PLAYER methods |
| D_00352060 | YS_PRIZE_CA_vtable (applied: `ys_prize_ca_vtable`) | void *[24] (data_003509b0.c) | sure | 16 | obj method table: YS::OBJ::VTABLE<PRIZE_CA> methods |
| D_00363828 | menu_TutorialWidget_vtable (applied: `menu_tutorial_widget_vtable`) | void *[8] (data_00361f64.c) | sure | 19 | vtable: menu::TutorialWidget::update/draw |
| D_00361bf0 | worldmap_ObjWidget_vtable (applied: `worldmap_obj_widget_vtable`) | void *[6] (data_0035ecc8.c) | likely | 20 | vtable: worldmap::ObjWidget::draw, menu::ObjWidget::update |
| D_00361e10 | dk_WM_GLANDING_INFO_vtable (applied: `dk_wm_glanding_info_vtable`) | void *[6] (data_0035ecc8.c) | likely | 18 | vtable: dk::WM_GLANDING_INFO::update |
| D_00361e38 | dk_WM_GLANDING_vtable (applied: `dk_wm_glanding_vtable`) | void *[6] (data_0035ecc8.c) | likely | 18 | vtable: dk::WM_GLANDING::draw |
| D_00361aa0 | dk_WM_TOTAL_INFO_vtable (applied: `dk_wm_total_info_vtable`) | void *[8] (data_0035ecc8.c) | likely | 14 | vtable: dk::WM_TOTAL_INFO::update |
| D_00361c20 | dk_WM_LANDING_vtable (applied: `dk_wm_landing_vtable`) | void *[8] (data_0035ecc8.c) | likely | 10 | vtable: dk::WM_LANDING::destroy/update |
| D_0034a820 | dk_GAUGE_ENEMY_vtable (applied: `dk_gauge_enemy_vtable`) | void *[6] (data_00347cf4.c) | likely | 13 | vtable: dk::GAUGE_ENEMY::update over dk::INFO_BASE::destroy |
| D_0034a848 | dk_GAUGE_FRIEND_vtable (applied: `dk_gauge_friend_vtable`) | void *[12] (data_00347cf4.c) | likely | 13 | vtable: dk::GAUGE_FRIEND::update |
| D_0034a920 | dk_GAUGE_PLAYER_vtable (applied: `dk_gauge_player_vtable`) | void *[14] (data_00347cf4.c) | likely | 13 | vtable: dk::GAUGE_PLAYER::reload/damageMiddle... |
| D_0034a700 | dk_LEVELUP_INFO_vtable (applied: `dk_levelup_info_vtable`) | void *[8] (data_00347cf4.c) | likely | 11 | vtable: dk::LEVELUP_INFO::update |
| D_0034af08 | dk_Radar_vtable (applied: `dk_radar_vtable`) | void *[6] (data_00347cf4.c) | likely | 10 | vtable: dk::Radar::update/draw |
| D_0035f420 | Tz_LightCur_vtable (applied: `tz_light_cur_vtable`) | void *[8] (data_0035ecc8.c) | sure | 16 | vtable: Tz::LightCur::update/draw |
| D_0035e190 | sa_MUSICAL_SCORE_vtable (applied: `sa_musical_score_vtable`) | Fn[10] (data_0035e020.c) | sure | 15 | vtable: sa::MUSICAL_SCORE::destroy/update |
| D_0035f380 | Tz_LaySeq_vtable (applied: `tz_lay_seq_vtable`) | void *[8] (data_0035ecc8.c) | likely | 14 | vtable: Tz::LaySeq::update, dk::Sprite::draw |

## 2. Trap tables, particle tables, strings

| address | proposed name | type (where defined) | conf | uses | evidence |
|---|---|---|---|---|---|
| D_0035e380 | YI_MCARD_command_table (applied: `yi_mcard_command_table`) | Fn[16] (data_0035e020.c) | likely | 46 | Fn[16]: memory card command handlers, slot 1 = YI::MCARD::command_get_info |
| D_0034dd00 | bd_trap_table_1 (applied: `bd_trap_table_1`) | struct BdMethod[369] (data_0034d848.c) | sure | 0 | struct BdMethod[369] {func, nargs}: script (BD) trap functions trap_obj_set_rot, trap_obj_set_wish_dir, YS::trap_sysobj_moveto ...; entry 1 of D_0034dbf8 |
| D_0034d8b0 | bd_trap_table_0 (applied: `bd_trap_table_0`) | struct BdMethod[105] (data_0034d848.c) | likely | 0 | struct BdMethod[105]; entry 0 of D_0034dbf8 |
| D_0034ef30 | bd_trap_table_2 (applied: `bd_trap_table_2`) | defined in a unit or rodata | likely | 2 | ntraptable::TRAP[98] (src/anon/unit_0018f140.cpp); entry 2 of D_0034dbf8 |
| D_003504e0 | bd_trap_table_4 (applied: `bd_trap_table_4`) | struct BdMethod[60] (data_0034d848.c) | sure | 0 | struct BdMethod[60]: YS::trap_event_is_exec ... (event traps); entry 4 of D_0034dbf8 |
| D_00363060 | bd_trap_table_6 (applied: `bd_trap_table_6`) | void *[48] (data_00361f64.c) | sure | 0 | void*[48] {func, nargs} pairs: Ts::trap_prize_appear, Ts::trap_target_searcher_init, Ts::trap_obj_stop; entry 6 of D_0034dbf8 |
| D_003632a0 | bd_trap_table_7 (applied: `bd_trap_table_7`) | defined in a unit or rodata | likely | 0 | struct PK: Ts::trap_attack_hit_mark_pos ...; entry 7 of D_0034dbf8 |
| D_00352b88 | bd_trap_table_8 (applied: `bd_trap_table_8`) | defined in a unit or rodata | sure | 1 | ryj::TRAP[9]: ryj::trap_obj_target_radius, ryj::trap_obj_set_xyzrot (src/rikeda/saveram_gumibattle.cpp); entry 8 of D_0034dbf8 |
| D_0034dbf8 | bd_trap_tables (applied: `bd_trap_tables`) | void *[12] (data_0034d848.c) | likely | 16 | void*[12] list of the trap tables above (index = trap table number); passed as &D_0034dbf8 to func_001da558 (BD VM setup) |
| D_00354bf0 | ppp_program_table (applied: `ppp_program_table`) | PppProgram[244] (data_00354bd0.c) | sure | 8 | PppProgram[244]: name string + up to 9 handlers per particle program (pppDummyFunc, pppKeThRes, ...). Comment in data_00354bd0.c says so |
| D_00359a20 | ppp_sin_table (applied: `ppp_sin_table`) | float[2586] (data_00354bd0.c) | sure | 39 | float table 0.0, 0.00153398 (= sin(2pi/4096)), ...; read as sin [(a>>4)&0xfff] and cos [((a+0x4000)>>4)&0xfff] in ppp_rot_matrix_x/y. 4096 entries; D_0035c288 is a label inside it (entry 2586) and should become ppp_sin_table+0x2868 or be dropped |
| D_0036e978 | str_RyjAssertion_failed (applied: `str_ryj_assertion_failed`) | defined in a unit or rodata | sure | 103 | rodata "RyjAssertion failed: %s\n"; printf'd by ryj_assert_fail_msg, pppLoopEnd |
| D_0036e998 | str_assert_file_line (applied: `str_assert_file_line`) | defined in a unit or rodata | sure | 103 | rodata "   File %s, Line %u\n"; printf'd after D_0036e978 |
| D_0036e9d0 | str_partMng_c (applied: `str_part_mng_c`) | defined in a unit or rodata | sure | 111 | rodata "partMng.c": file name passed to the ryj assert helper in ppp part code |

## 3. 03system / progress table pointers

| address | proposed name | type (where defined) | conf | uses | evidence |
|---|---|---|---|---|---|
| D_003528f8 | sys_ptya (applied: `sys_ptya`) | unsigned int (data_003509b0.c) | sure | 11 | sys_table_set_ptya stores the 03system ptya table pointer |
| D_01c61af0 | sys_arif (applied: `sys_arif`) | bss (no definition; 0x01c61af0) | sure | 7 | sys_table_set_arif |
| D_01c6cc50 | sys_ftst (applied: `sys_ftst`) | bss (no definition; 0x01c6cc50) | sure | 5 | sys_table_set_ftst |
| D_01d48cb4 | sys_lvup (applied: `sys_lvup`) | bss (no definition; 0x01d48cb4) | sure | 8 | sys_table_set_lvup |
| D_01d48d98 | sys_cmd (applied: `sys_cmd`) | bss (no definition; 0x01d48d98) | sure | 9 | sys_table_set_cmd |
| D_01d49358 | sys_bons (applied: `sys_bons`) | bss (no definition; 0x01d49358) | sure | 12 | sys_table_set_bons |
| D_01d49360 | sys_btlv (applied: `sys_btlv`) | bss (no definition; 0x01d49360) | sure | 18 | sys_table_set_btlv |
| D_01d49510 | sys_patn (applied: `sys_patn`) | bss (no definition; 0x01d49510) | sure | 8 | sys_table_set_patn |
| D_01d49558 | sys_sklt (applied: `sys_sklt`) | bss (no definition; 0x01d49558) | sure | 7 | sys_table_set_sklt |
| D_01d4955c | sys_plrp (applied: `sys_plrp`) | bss (no definition; 0x01d4955c) | sure | 10 | sys_table_set_plrp |
| D_01d5ba04 | sys_rcct (applied: `sys_rcct`) | bss (no definition; 0x01d5ba04) | sure | 7 | sys_table_set_rcct |
| D_01d5ba0c | sys_evtp (applied: `sys_evtp`) | bss (no definition; 0x01d5ba0c) | sure | 4 | sys_table_set_evtp |
| D_01d5ba28 | sys_limt (applied: `sys_limt`) | bss (no definition; 0x01d5ba28) | sure | 37 | sys_table_set_limt; read by YS::LIMIT_TABLE::SummonRead and GetLimitEntry |
| D_01d5ba70 | sys_fmlv (applied: `sys_fmlv`) | bss (no definition; 0x01d5ba70) | sure | 7 | sys_table_set_fmlv |
| D_01d5ba98 | sys_sumn (applied: `sys_sumn`) | bss (no definition; 0x01d5ba98) | sure | 22 | sys_table_set_sumn |
| D_01d5baac | sys_enmp (applied: `sys_enmp`) | bss (no definition; 0x01d5baac) | sure | 10 | sys_table_set_enmp |
| D_01d48d90 | progress_wldf (applied: `progress_wldf`) | bss (no definition; 0x01d48d90) | sure | 17 | progress_table_set_wldf |
| D_01d49560 | progress_epsd (applied: `progress_epsd`) | bss (no definition; 0x01d49560) | sure | 20 | progress_table_set_epsd |
| D_01d49568 | progress_wlds (applied: `progress_wlds`) | bss (no definition; 0x01d49568) | sure | 7 | progress_table_set_wlds |
| D_01d5ba6c | progress_link (applied: `progress_link`) | bss (no definition; 0x01d5ba6c) | sure | 8 | progress_table_set_link |

## 4. Particle (ppp) globals

| address | proposed name | type (where defined) | conf | uses | evidence |
|---|---|---|---|---|---|
| D_01d9e6e0 | ppp_part_mng (applied: `ppp_part_mng`) | bss (no definition; 0x01d9e6e0) | likely | 578 | bss pointer: current particle part manager (comment "Particle part manager (336 bytes; the current one is D_01d9e6e0)"); getter GDev |
| D_01d9e6e8 | ppp_cur_pobj (applied: `ppp_cur_pobj`) | bss (no definition; 0x01d9e6e8) | likely | 752 | bss pointer: current particle object made by pppCreatePObject (comment in source); getter GCur; ->view, ->f64 matrices |
| D_01d9e6e4 | ppp_data_header (applied: `ppp_data_header`) | bss (no definition; 0x01d9e6e4) | likely | 309 | bss pointer: loaded ppp resource header (sets at +0x10, shapes at +0x14 per comments); set to &D_01d9e6b8 |
| D_01d9ea9c | ppp_stop (applied: `ppp_stop`) | bss (no definition; 0x01d9ea9c) | likely | 388 | bss int: getter GStop; ppp handlers return early when non-zero |
| D_01d9e840 | ppp_view_matrix (applied: `ppp_view_matrix`) | bss (no definition; 0x01d9e840) | likely | 144 | bss matrix: camera view matrix (comment on 0021f0d8 "D_01d9e840 view"); multiplied with object matrices in pppSetUp |
| D_01d9e8c0 | ppp_proj_matrix (applied: `ppp_proj_matrix`) | bss (no definition; 0x01d9e8c0) | likely | 186 | bss matrix: projection (comment "D_01d9e8c0 projection"); FMTX |
| D_01d9e360 | KeLns_default_head (applied: `ke_lns_default_head`) | bss (no definition; 0x01d9e360) | likely | 164 | bss: empty/default KeLns drawer head (KeLnsClm/Arnd/Crn/Fls _Init set obj = &D_01d9e360) |
| D_01da8cd0 | ppp_perf_counters (applied: `ppp_perf_counters`) | bss (no definition; 0x01da8cd0) | likely | 98 | bss MdlCounters[]: used by pppPartDrawReady, ppp_format_performance, pppPrintPerformance |

## 5. Other globals, by module

| address | proposed name | type (where defined) | conf | uses | evidence |
|---|---|---|---|---|---|
| D_003638d0 | rand_state (applied: `rand_state`) | defined in a unit or rodata | sure | 257 | int: Rand/rnd do seed *= 69069 (0x10dcd) and return it |
| D_0034e948 | YS_player (applied: `ys_player`) | unsigned int (data_0034d848.c) | sure | 404 | player object pointer: getters OBJ_GetPlayer and player return it |
| D_00352400 | YS_sora (applied: `ys_sora`) | char[16] (data_003509b0.c) | sure | 12 | getter SORA_Get returns it |
| D_0034ed04 | YS_UNIT_player (applied: `ys_unit_player`) | u8* (unit_00182780.cpp) | sure | 9 | YS::UNIT::SetPlayer stores its argument here |
| D_00341708 | kn_Friend_partyChara (applied: `kn_friend_party_chara`) | void *[6] (data_00340000.c) | sure | 121 | void*[6]: Friend::getPartyChara(index) returns D_00341708[index]; kn::Friend::setPartyCharaAddress fills it |
| D_003a9040 | kn_Friend_warpPoints (applied: `kn_friend_warp_points`) | bss (no definition; 0x003a9040) | sure | 29 | kn::Friend::addWarpPoint / invalidateWarpPoint pass &D_003a9040 to kn::PositionBuffer |
| D_01c60528 | FRIEND_table (applied: `friend_table`) | bss (no definition; 0x01c60528) | sure | 27 | FRIEND_Get(index) returns word index of this table |
| D_00349e0c | dk_Vsync_gameSpeed (applied: `dk_vsync_game_speed`) | float (data_00347cf4.c) | sure | 18 | float: dk::Vsync::initGameSpeed sets 1.0f; setGameSpeed stores its argument |
| D_00349e10 | dk_Vsync_funcFrameTime (applied: `dk_vsync_func_frame_time`) | float (data_00347cf4.c) | sure | 709 | float (709 uses): dk::Vsync::getFuncFrameTime returns it; set to frame time * game speed, capped at 6.0f; timers subtract it each frame |
| D_00349e14 | dk_Vsync_frameTime (applied: `dk_vsync_frame_time`) | float (data_00347cf4.c) | likely | 70 | float: frame time before the game-speed multiply (same Vsync code) |
| D_00349e18 | dk_Vsync_invFuncFrameTime (applied: `dk_vsync_inv_func_frame_time`) | float (data_00347cf4.c) | likely | 40 | float: set to 1.0f / D_00349e10 |
| D_00349e08 | dk_Vsync_count (skipped) | int (data_00347cf4.c) | likely | 20 | volatile int: cleared in func_0014cfc8, used as frame time source in the Vsync code |
| D_00347f80 | dk_Obj2D_heap (applied: `dk_obj2d_heap`) | int (data_00347cf4.c) | likely | 631 | pointer: dk::Obj2D operator new allocates through D_00347f80->a / ->heap; set in dk::Obj2D::menuInit area |
| D_00347ff8 | dk_Monochrome_mode (applied: `dk_monochrome_mode`) | int (data_00347cf4.c) | sure | 20 | Monochrome::isMonochrome returns D_00347ff8 == 1 |
| D_00347fb0 | dk_Field2DD_files (applied: `dk_field2dd_files`) | defined in a unit or rodata | sure | 15 | Field2DD::getImd/getSqd(index) read D_00347fb0.e[index].imd/.sqd |
| D_00347fd8 | dk_Field2DD_commandFiles (applied: `dk_field2dd_command_files`) | defined in a unit or rodata | sure | 16 | Field2DD::getSqdCommand reads D_00347fd8.e[0].sqd |
| D_00347ff4 | dk_Field2DD_readConfigCommand (applied: `dk_field2dd_read_config_command`) | u8 (field2dd.cpp) | sure | 5 | dk::Field2DD::isReadConfigCommand returns it |
| D_00347d30 | dk_BGSE_bgmSlots (applied: `dk_bgse_bgm_slots`) | defined in a unit or rodata | sure | 20 | bgm_slot_get_volume/set_volume/set_id/set_cur index D_00347d30[i] |
| D_003b8b38 | dk_BGSE_backGroundSeBank (applied: `dk_bgse_back_ground_se_bank`) | bss (no definition; 0x003b8b38) | sure | 8 | dk::BGSE::getBackGroundSeBank returns it |
| D_00348710 | dk_ObjCamera_instance (applied: `dk_obj_camera_instance`) | int[17] (data_00347cf4.c) | sure | 35 | ObjCamera::getInstance returns &D_00348710 |
| D_00348750 | dk_ObjCamera_mode (applied: `dk_obj_camera_mode`) | defined in a unit or rodata | sure | 5 | ObjCamera::getMode returns it (inside the instance at +0x40) |
| D_003485f0 | dk_GAUGE_DRAW_friend1 (applied: `dk_gauge_draw_friend1`) | int (data_00347cf4.c) | sure | 17 | GAUGE_DRAW::getFriend1 returns it |
| D_00348638 | dk_GAUGE_work (applied: `dk_gauge_work`) | int[8] (data_00347cf4.c) | likely | 49 | int[8]: &D_00348638 passed to every dk::GAUGE create/init helper |
| D_003484a0 | dk_COMMAND_DRAW_instance (applied: `dk_command_draw_instance`) | int (data_00347cf4.c) | likely | 91 | pointer: dk::COMMAND_DRAW object (->sprite, ->special_image); set from dk::COMMAND_DRAW::create |
| D_00349268 | dk_LoopDemo_flag (applied: `dk_loop_demo_flag`) | unsigned char[2] (data_00347cf4.c) | sure | 7 | LoopDemo_set sets 1, dk::LoopDemo::reset sets 0 |
| D_0034926b | dk_SoftReset_disabled (applied: `dk_soft_reset_disabled`) | defined in a unit or rodata | sure | 7 | SoftReset_disable sets 1, dk::SoftReset::enable sets 0 |
| D_0034939d | dk_Blur_type (applied: `dk_blur_type`) | unsigned char[1] (data_00347cf4.c) | sure | 9 | dk::Blur::setBlurType stores it |
| D_003493a0 | dk_Fade_all (applied: `dk_fade_all`) | defined in a unit or rodata | sure | 16 | getAllFade returns it |
| D_003494b0 | dk_Fade_3d (applied: `dk_fade_3d`) | defined in a unit or rodata | sure | 11 | get3DFade returns it |
| D_00349a00 | dk_Fade_wideMaskBefore (applied: `dk_fade_wide_mask_before`) | defined in a unit or rodata | sure | 11 | getWideMaskBeforeFade returns it |
| D_00349dec | dk_Timer_pauseFlags (applied: `dk_timer_pause_flags`) | int (data_00347cf4.c) | sure | 16 | Timer_pauseOn / Timer_pauseOff set/clear bits |
| D_0034a998 | dk_LIGHT_fadeout (applied: `dk_light_fadeout`) | f32 (light.cpp) | sure | 8 | LIGHT::fadeout stores its value |
| D_0034a99c | dk_LIGHT_fadein (applied: `dk_light_fadein`) | f32 (light.cpp) | sure | 8 | LIGHT::fadein stores its value |
| D_0034c6f0 | dk_Map_pax (applied: `dk_map_pax`) | defined in a unit or rodata | sure | 26 | Map::getPax returns &D_0034c6f0 |
| D_0034c70c | dk_Map_paxExist (applied: `dk_map_pax_exist`) | defined in a unit or rodata | sure | 25 | Map::isPaxExist returns it |
| D_0034c710 | dk_Map_groupMask (applied: `dk_map_group_mask`) | defined in a unit or rodata | sure | 20 | dk::Map::isOnGroup(g) tests bit g |
| D_00348804 | dk_Octree_collFile (applied: `dk_octree_coll_file`) | int (data_00347cf4.c) | likely | 64 | pointer passed as first arg to dk::OctCollFile::getDanglePoint/isExistPolygon/intersectLine from dk::Octree |
| D_00348800 | dk_Octree_drawFile (applied: `dk_octree_draw_file`) | int (data_00347cf4.c) | likely | 56 | pointer passed to dk::OctDrawFile::findDrawObject/clearObjDrawList/calcViewFrustumMatrix |
| D_004f3694 | dk_fogDefault (applied: `dk_fog_default`) | bss (no definition; 0x004f3694) | sure | 26 | getFogDefault returns &D_004f3694 |
| D_00361f60 | Ti_MiniGame_current (applied: `ti_mini_game_current`) | defined in a unit or rodata | likely | 445 | pointer: current Ti::MiniGame (get_global_361f60 returns != 0; Ti::MiniGame::bbox_is_visible and Ti::MGOarashi camera code read it) |
| D_003617fc | worldmap_Libretto_current (applied: `worldmap_libretto_current`) | int (data_0035ecc8.c) | sure | 42 | Libretto::isExec returns D_003617fc != 0 |
| D_00361800 | dk_WM_COMMON_worldMap (applied: `dk_wm_common_world_map`) | int[4] (data_0035ecc8.c) | sure | 10 | dk::WM_COMMON::isWorldMap returns D_00361800 != 0 |
| D_00361998 | worldmap_RootWindow_instance (applied: `worldmap_root_window_instance`) | int[4] (data_0035ecc8.c) | sure | 23 | RootWindow::get returns it |
| D_0032ba14 | MENU_allocator (applied: `menu_allocator`) | int (data_00329790.c) | sure | 119 | MENU::CreateAllocator sets it (func_00106178(p, 0x40000)); Alloc254/Alloc259/new call D_0032ba14->vt->alloc |
| D_0032b9cc | TITLE_allocator (applied: `title_allocator`) | Allocator* (title.cpp) | sure | 11 | TITLE::GetAllocator returns it; TITLE::Alloc uses it |
| D_0032bb1c | AREA_allocator (applied: `area_allocator`) | defined in a unit or rodata | sure | 15 | AREA::GetAllocator returns it; AREA::Alloc uses it |
| D_0032b9a0 | TITLE_mode (applied: `title_mode`) | defined in a unit or rodata | sure | 15 | getTitleMode returns &D_0032b9a0; TITLE::CreateTask uses .manager |
| D_0032ba90 | GUMIMENU_mode (applied: `gumimenu_mode`) | defined in a unit or rodata | sure | 14 | getGumiMenuMode returns &D_0032ba90; GUMIMENU::CreateTask uses .manager |
| D_0032ba48 | gumiBattleMode (applied: `gumi_battle_mode`) | defined in a unit or rodata | sure | 22 | getGumiBattleMode returns &D_0032ba48 |
| D_0032ba7c | gumiBattleStageNo (applied: `gumi_battle_stage_no`) | u32 (gumibattle.cpp) | sure | 3 | getGumiBattleStageNo / setGumiBattleStageNo |
| D_0032ba78 | pauseParam (applied: `pause_param`) | PauseParam* (gumibattle.cpp) | sure | 11 | GetPauseParam returns it |
| D_0032b9ec | MENU_taskManager (applied: `menu_task_manager`) | unsigned int[6] (data_00329790.c) | likely | 5 | MENU::CreateThread passes it to TASK_MANAGER::create_thread |
| D_0032bb20 | AREA_mapJumpExec (applied: `area_map_jump_exec`) | defined in a unit or rodata | sure | 10 | AREA::IsMapJumpExec returns D_0032bb20 != 0 |
| D_0032bae0 | area_current (applied: `area_current`) | defined in a unit or rodata | likely | 207 | u8 world + u8 area (D_0032bae1) of the current map: compared with 2056/781, passed to YS::AREAINFO::Get, AREA::setCurrent writes it |
| D_0032bb30 | save_data (applied: `save_data`) | defined in a unit or rodata | likely | 187 | big save block: YS::LEVELUP::AddExp, set_flag_impl, SUMMON::LeaveTink (.summon_form) write into it; halfword table at +0x3948 |
| D_0032e020 | saveram_battle (applied: `saveram_battle`) | defined in a unit or rodata | likely | 144 | passed to YS::SAVERAM_BATTLE::inc_kill_count / get_partram / get_formram |
| D_0032dec0 | MENUFLAG_bits (applied: `menuflag_bits`) | defined in a unit or rodata | sure | 11 | MENUFLAG_Reset clears bit n of D_0032dec0[n>>5] |
| D_0032df30 | SAVEFLAG_bits (applied: `saveflag_bits`) | defined in a unit or rodata | sure | 16 | YS::SAVEFLAG::Set sets bit n of D_0032df30[n>>5] |
| D_0032dfd0 | JIGSAW_bits (applied: `jigsaw_bits`) | defined in a unit or rodata | sure | 10 | YS::JIGSAW::is_get tests D_0032dfd0[id].w bits |
| D_0032f274 | MAGIC_mpDriveBits (applied: `magic_mp_drive_bits`) | defined in a unit or rodata | sure | 9 | MAGIC::MpDriveEnable clears bit a |
| D_0034f240 | YS_STATUS_flags (applied: `ys_status_flags`) | defined in a unit or rodata | likely | 177 | bit field: YS::STATUS::StopStart sets 0x20; YS::STATUS::CheckEnemy, trap_pax_start test bits |
| D_01c61958 | YS_STATUS_mode (applied: `ys_status_mode`) | bss (no definition; 0x01c61958) | sure | 11 | STATUS::GetMode returns it; IsBattleMode = != 0 |
| D_01c61964 | YS_STATUS_prizeRatio (applied: `ys_status_prize_ratio`) | bss (no definition; 0x01c61964) | sure | 6 | STATUS::SetPrizeRatio stores it |
| D_01c61968 | YS_STATUS_lockOnRatio (applied: `ys_status_lock_on_ratio`) | bss (no definition; 0x01c61968) | sure | 5 | STATUS::GetLockOnRatio returns it |
| D_01c6196c | YS_STATUS_lockOutRange (applied: `ys_status_lock_out_range`) | bss (no definition; 0x01c6196c) | sure | 4 | STATUS::GetLockOutRange returns it |
| D_0035037c | YS_EVENT_current (applied: `ys_event_current`) | unsigned int[3] (data_0034d848.c) | likely | 87 | EVENT_IsExec returns D_0035037c != 0; YS::EVENT::GetJumpArea uses D_0035037c + 12 |
| D_0034dca0 | YS_CACHE_BUFF_list (applied: `ys_cache_buff_list`) | unsigned int[2] (data_0034d848.c) | likely | 109 | list header (.first/.last/.head/.tail) walked by YS::CACHE_BUFF::Link/clearLink/SearchByName/remove_header |
| D_00352134 | YS_PREF_table (applied: `ys_pref_table`) | unsigned int[3] (data_003509b0.c) | sure | 8 | YS::PREF::Get searches D_00352134 by kind |
| D_00352130 | YS_PREF_player (applied: `ys_pref_player`) | unsigned int (data_003509b0.c) | likely | 224 | pref record (->range, ->lockRange) read by YS::TARGET::search_lockon; set from YS::PREF::Get(2, ...) |
| D_01d49968 | SUMMON_mode (applied: `summon_mode`) | bss (no definition; 0x01d49968) | sure | 17 | SUMMON_GetMode returns it |
| D_00350df8 | YS_VOICE_readEnd (applied: `ys_voice_read_end`) | unsigned int[2] (data_003509b0.c) | sure | 19 | YS::VOICE::ReadEnd clears it |
| D_00352770 | YS_EVENT_SKIP_skipFlag (applied: `ys_event_skip_skip_flag`) | char[16] (data_003509b0.c) | sure | 12 | YS::EVENT_SKIP::ResetSkipFlag clears it |
| D_01c60888 | YS_WEAPON_ENTRY_table (applied: `ys_weapon_entry_table`) | bss (no definition; 0x01c60888) | sure | 8 | YS::WEAPON_ENTRY::SysInit stores its argument |
| D_01c6088c | YS_WEAPON_MSET_table (applied: `ys_weapon_mset_table`) | bss (no definition; 0x01c6088c) | sure | 7 | YS::WEAPON_MSET::SysInit stores its argument |
| D_0036d468 | YS_ITEM_magicToItem (applied: `ys_item_magic_to_item`) | const u16[6] (unit_001a2a50.cpp) | sure | 3 | YS::ITEM::MagicToItem returns D_0036d468[a0] |
| D_00363c40 | sceGs_gparam (applied: `sce_gs_gparam`) | defined in a unit or rodata | sure | 3 | sceGsGetGParam returns &D_00363c40 (libgraph) |
| D_01e35980 | sceSif_sreg (applied: `sce_sif_sreg`) | bss (no definition; 0x01e35980) | sure | 7 | sceSifGetSreg(i) returns D_01e35980[i] (libkernl) |
| D_00363c24 | YS_LANDING_list (applied: `ys_landing_list`) | defined in a unit or rodata | sure | 4 | YS::LANDING::GetList returns it |
| D_01dae43c | MCARD_resultInfoRoot (applied: `mcard_result_info_root`) | bss (no definition; 0x01dae43c) | sure | 9 | MCARD::GetResultInfoRoot returns it |
| D_01dae44c | MCARD_resultChangeDir (applied: `mcard_result_change_dir`) | bss (no definition; 0x01dae44c) | sure | 10 | MCARD::GetResultChangeDir returns it |
| D_01dae478 | MCARD_port (applied: `mcard_port`) | bss (no definition; 0x01dae478) | likely | 49 | passed as port to sceMcOpen/GetDir/GetInfo/Format in YI::MCARD commands |
| D_01dae47c | MCARD_slot (applied: `mcard_slot`) | bss (no definition; 0x01dae47c) | likely | 49 | paired with D_01dae478, set to the slot |
| D_0035e360 | YI_MCARD_queueHead (applied: `yi_mcard_queue_head`) | int (data_0035e020.c) | likely | 83 | (x + 1) & 63 ring index in YI::MCARD::queue_* functions |
| D_0035e364 | YI_MCARD_queueTail (applied: `yi_mcard_queue_tail`) | int (data_0035e020.c) | likely | 44 | second (t + 1) & 63 ring index next to D_0035e360 |
| D_0035e374 | YI_MCARD_cmdStep (applied: `yi_mcard_cmd_step`) | int (data_0035e020.c) | likely | 74 | step of the command state machine (comment at 00234f60 "D_0035e374 = step") |
| D_0035ec94 | MCard_info (applied: `m_card_info`) | int (data_0035e020.c) | sure | 175 | MCard::GetMCInfo returns it; Tz::MCard::SetFreeSize writes +2 |
| D_0035eca8 | MCard_systemMode (applied: `m_card_system_mode`) | defined in a unit or rodata | sure | 6 | MCard::SetSystemMode stores it |
| D_0035f2f8 | MenuBase_mode (applied: `menu_base_mode`) | int (data_0035ecc8.c) | sure | 30 | MenuBase::GetMode |
| D_0035f300 | MenuBase_nextMode (applied: `menu_base_next_mode`) | int (data_0035ecc8.c) | sure | 15 | MenuBase::GetNextMode / SetNextMode |
| D_0035f304 | MenuBase_sMode (applied: `menu_base_s_mode`) | int (data_0035ecc8.c) | sure | 29 | MenuBase::IncSMode, Selector::GetState / SetState |
| D_0035f30c | MenuBase_phase (applied: `menu_base_phase`) | int[2] (data_0035ecc8.c) | sure | 21 | MenuBase::GetPhase / SetPhase |
| D_0035f31c | MenuBase_menuObj (applied: `menu_base_menu_obj`) | int (data_0035ecc8.c) | sure | 17 | MenuBase::GetMenuObj |
| D_0035f2e8 | MenuBase_signal (applied: `menu_base_signal`) | int (data_0035ecc8.c) | sure | 16 | MenuBase::SetSignal |
| D_0035eeb0 | CampMenu_worldMapType (applied: `camp_menu_world_map_type`) | int (data_0035ecc8.c) | sure | 7 | Tz::CampMenu::SetWorldMapType stores it |
| D_0035eebc | CampMenu_jmStartMenu (applied: `camp_menu_jm_start_menu`) | int (data_0035ecc8.c) | sure | 7 | CampMenu::SetJmStartMenu stores it |
| D_0035ef58 | CMData_backRead (applied: `cm_data_back_read`) | int[2] (data_0035ecc8.c) | sure | 21 | CMData::isBackRead returns it |
| D_0035f010 | CmTop_partyInfo (applied: `cm_top_party_info`) | int (data_0035ecc8.c) | sure | 260 | CmTop_GetPartyInfo returns it; CmTop_GetItemInfo returns word +4 |
| D_0035f038 | CmTop_listBuffer (applied: `cm_top_list_buffer`) | int (data_0035ecc8.c) | sure | 83 | CmTop_GetListBuffer returns it |
| D_0035ef78 | CmTop_curPos (applied: `cm_top_cur_pos`) | int[38] (data_0035ecc8.c) | sure | 18 | CmTop_GetCurPos(index) reads s16 [index] |
| D_0035f01c | CampMenu_listSel (applied: `camp_menu_list_sel`) | int (data_0035ecc8.c) | likely | 884 | Tz::Select (new Obj56(38,1), Tz::Select::Alloc); the list selector of CmAbility/CmEquip/CmCustom/CmTop (884 uses) |
| D_0035f020 | CampMenu_subSel (applied: `camp_menu_sub_sel`) | int (data_0035ecc8.c) | likely | 99 | second Tz::Select (new Obj56(38,1)); CmItem::SetupItemUseParty, CmStat::SetupHelp |
| D_0035f024 | CampMenu_confirmSel (applied: `camp_menu_confirm_sel`) | int (data_0035ecc8.c) | likely | 140 | Tz::Select (new Obj56(38,0)); CmTop::SetupWarningConfirm, CmParty |
| D_0035f03c | CampMenu_layout (applied: `camp_menu_lay`) | int (data_0035ecc8.c) | likely | 299 | layout object (vt->f10 to delete); used with D_0035ef64/D_0035ef68 by CmTop::Draw, CmAbility, CmEquip |
| D_0035f04c | CampMenu_scrollBar (applied: `camp_menu_scroll_bar`) | int (data_0035ecc8.c) | likely | 166 | Tz::ScrollBar (new Obj52; Tz::ScrollBar::Create/SetPos) |
| D_0035f0ec | CmEquip_work (applied: `cm_equip_work`) | int (data_0035ecc8.c) | likely | 57 | CmEquip_Init sets it; Tz::CmEquip reads it (getter Mnu) |
| D_0035f0e4 | CmStat_work (applied: `cm_stat_work`) | int (data_0035ecc8.c) | likely | 146 | Tz::CmStat::UpdateTopListNum/GetTopSelector/UpdateHelpMess |
| D_0035f0f4 | CmParty_work (applied: `cm_party_work`) | int (data_0035ecc8.c) | likely | 90 | Tz::CmParty::Setup/Exit/isExistList |
| D_0035f12c | CmCustom_work (applied: `cm_custom_work`) | int (data_0035ecc8.c) | likely | 142 | Tz::CmCustom::ChangeAutoReplenishment / SetIndiCustomDefaultPos |
| D_0035f230 | CmAbility_work (applied: `cm_ability_work`) | int (data_0035ecc8.c) | likely | 270 | Tz::CmAbility::Init clears it; SortAbilityInfo / GetAbilityInfo / UpdateSelList read it |
| D_0035f234 | CmConfig_work (applied: `cm_config_work`) | int (data_0035ecc8.c) | sure | 55 | Tz::CmConfig::Init allocates it (10 bytes); Tz::Config::SetCamera* read it |
| D_0035f2e4 | CmNewFlg_bits (applied: `cm_new_flg_bits`) | int (data_0035ecc8.c) | likely | 89 | bit table for Tz::CmNewFlg::isAbilityNewMember/isItemNew |
| D_0035f2b8 | CmTutorial_work (skipped) | int (data_0035ecc8.c) | likely | 71 | Tz::CmTutorial |
| D_0035f034 | CmTop_seq (applied: `cm_top_seq`) | int (data_0035ecc8.c) | likely | 58 | new Seq436 in Tz::CmTop |
| D_0035f050 | CmTop_lightCur (applied: `cm_top_light_cur`) | int (data_0035ecc8.c) | likely | 54 | Tz::LightCur (new Obj444, Tz::LightCur::Create/setParent) in Tz::CmTop |
| D_0035f64c | CmSL_listSel (applied: `cm_sl_list_sel`) | int (data_0035ecc8.c) | likely | 176 | selector (new List(4,1)) for Tz::CmSave/CmLoad list |
| D_0035f650 | CmSL_confirmSel (applied: `cm_sl_confirm_sel`) | int (data_0035ecc8.c) | likely | 131 | selector (new List(2,0)) for Tz::CmSave yes/no and error confirm |
| D_0035f654 | CmSL_warningWin (applied: `cm_sl_warning_win`) | int (data_0035ecc8.c) | likely | 59 | Tz::CmSLBase warning window object |
| D_0035f664 | CmSL_layout (applied: `cm_sl_layout`) | int (data_0035ecc8.c) | likely | 95 | layout (Tz::MenuUtil::CreateLay) in Tz::CmSave/CmLoad Setup/Draw |
| D_0035f67c | CmSL_lightCur (applied: `cm_sl_light_cur`) | int (data_0035ecc8.c) | likely | 68 | Tz::LightCur (new Obj444) in Tz::CmLoad/CmSave |
| D_0035f6cc | CmSL_seqNumTbl (applied: `cm_sl_seq_num_tbl`) | int (data_0035ecc8.c) | sure | 52 | Tz::CmSLBase::InitSeqNumTbl stores its argument |
| D_0035f648 | CmSL_dummySeq (applied: `cm_sl_dummy_seq`) | int (data_0035ecc8.c) | sure | 18 | Tz::CmSLBase::InitDummySeq stores its argument |
| D_0035f6d0 | CmSL_warningWinWait (applied: `cm_sl_warning_win_wait`) | int[2] (data_0035ecc8.c) | sure | 23 | Tz::CmSLBase::ResetWarningWinWait clears it |
| D_0035f1fc | Jiminy_menuInfo (applied: `jiminy_menu_info`) | int (data_0035ecc8.c) | sure | 50 | Tz_Jiminy_GetMenuInfo returns it |
| D_0035f204 | Jiminy_parent (applied: `jiminy_parent`) | int (data_0035ecc8.c) | sure | 46 | Tz_Jiminy_GetParent returns it |
| D_0035f21c | Jiminy_seqTbl (applied: `jiminy_seq_tbl`) | int (data_0035ecc8.c) | sure | 92 | Tz_Jiminy_GetSeqTbl returns it |
| D_0035f138 | Jiminy_worldNo (applied: `jiminy_world_no`) | defined in a unit or rodata | sure | 11 | Tz_Jiminy_InitWorldNo stores it |
| D_0035f144 | Jiminy_parentAnimMode (applied: `jiminy_parent_anim_mode`) | int (data_0035ecc8.c) | sure | 15 | Tz_Jiminy_GetParentAnimMode returns it |
| D_0035f158 | Jiminy_curPos (applied: `jiminy_cur_pos`) | int[41] (data_0035ecc8.c) | sure | 17 | Tz_Jiminy_GetCurPos(index) reads s16 [index] |
| D_0035f200 | Jiminy_listSel (applied: `jiminy_list_sel`) | int (data_0035ecc8.c) | likely | 648 | Tz::Select (new Cur(18,1)) used by every Tz::Jm* page (JmBattle, JmAnsem, JmStory, JmPuzzle ...) |
| D_0035f210 | Jiminy_layout (applied: `jiminy_layout`) | int (data_0035ecc8.c) | likely | 344 | layout object used with D_0035f14c/D_0035f148 by the Jm* pages |
| D_0035f214 | Jiminy_scrollBar (applied: `jiminy_scroll_bar`) | int (data_0035ecc8.c) | likely | 107 | Tz::ScrollBar (Create/SetPos) in Jm* pages |
| D_0035f20c | Jiminy_mainFrame (applied: `jiminy_main_frame`) | int (data_0035ecc8.c) | likely | 92 | Tz::Jiminy::SetupMainFrameLR / SetMainFrameLRMess |
| D_0035f218 | Jiminy_lightCur (applied: `jiminy_light_cur`) | int (data_0035ecc8.c) | likely | 46 | Tz::LightCur in Tz_Jiminy_CreateLightCursor |
| D_0035f610 | JmNewInfo_flags (applied: `jm_new_info_flags`) | int (data_0035ecc8.c) | likely | 182 | JmSram* (0x968 bytes, comment: allocated by Tz::JmNewInfo::Init); is*New bit tests |
| D_0035f620 | JmComplete_flags (applied: `jm_complete_flags`) | int (data_0035ecc8.c) | likely | 104 | JmSram* used by Tz::JmComplete::Check*; same layout as D_0035f610 (comment) |
| D_0035f638 | JmPuzzle_work (applied: `jm_puzzle_work`) | int[2] (data_0035ecc8.c) | likely | 171 | Tz::JmPuzzle::CtrlPad / PieceSel / UpdateCursor |
| D_0035f634 | JmPuzzle_cursor (applied: `jm_puzzle_cursor`) | int (data_0035ecc8.c) | likely | 119 | Tz::JmPuzzle::ShowCursor / HideCursor / CreateCursor |
| D_0035f5d4 | JmDiagram_work (applied: `jm_diagram_work`) | int (data_0035ecc8.c) | likely | 117 | Tz::JmDiagram::MoveCursor / Setup / CalcSelIdx |
| D_0035f5d8 | JmDiagram_layout (applied: `jm_diagram_layout`) | int (data_0035ecc8.c) | likely | 73 | layout in Tz::JmDiagram |
| D_0035f5ac | JmDic_work (applied: `jm_dic_work`) | int (data_0035ecc8.c) | likely | 130 | Tz::JmDic::UpdateCharaSel / MovePage (->names, ->ids) |
| D_0035f5b0 | JmDic_charaInfo (applied: `jm_dic_chara_info`) | int (data_0035ecc8.c) | likely | 76 | Tz::JmDic::CreateCharaInfo / ChkScrollMark |
| D_0035f5e4 | JmTreasure_work (applied: `jm_treasure_work`) | int (data_0035ecc8.c) | likely | 159 | Tz::JmTreasure::GetPieceList / GetTreasureList / GetNaviList |
| D_0035f5e8 | JmTreasure_list (applied: `jm_treasure_list`) | int (data_0035ecc8.c) | likely | 88 | Tz::JmTreasure::CreateList / LeaveList (9-row list, comment at 002a3ba8) |
| D_0035f5ec | JmBattle_work (applied: `jm_battle_work`) | int (data_0035ecc8.c) | likely | 77 | Tz::JmBattle::MovePage / SetupInfo / UpdateTopList |
| D_0035f5d0 | JmAnsem_work (applied: `jm_ansem_work`) | int (data_0035ecc8.c) | likely | 77 | Tz::JmAnsem::MovePage / GetHaveReport (comment: up to 10 entries) |
| D_0035f594 | JmStory_work (skipped) | int (data_0035ecc8.c) | likely | 54 | Tz::JmStory |
| D_0035f598 | JmAlbum_work (skipped) | int (data_0035ecc8.c) | likely | 58 | Tz::JmAlbum (s16 ids, count) |
| D_0035f520 | JmAlbum_imageNames (applied: `jm_album_image_names`) | void *[20] (data_0035ecc8.c) | sure | 8 | JmAlbum::GetImageName(index) returns word [index] |
| D_0035f570 | JmInfo_init (applied: `jm_info_init`) | int (data_0035ecc8.c) | sure | 23 | JmInfo::isInit returns D_0035f570 != 0 |
| D_0035f608 | JmQuest_work (skipped) | int (data_0035ecc8.c) | likely | 53 | Tz::JmQuest |
| D_0035f600 | JmMiniGame_work (applied: `jm_mini_game_work`) | int (data_0035ecc8.c) | likely | 42 | Tz::JmMiniGame / JmSynthe (0x104 bytes) |
| D_0035f248 | SimpleStat_work (applied: `simple_stat_work`) | int (data_0035ecc8.c) | likely | 98 | Tz::SimpleStat::Create/Leave/UpdateNum |
| D_0035f254 | GumiGameOver_sel (applied: `gumi_game_over_sel`) | int (data_0035ecc8.c) | likely | 84 | selector in Tz::GumiGameOver::Setup/Control |
| D_0035f250 | GumiGameOver_layout (applied: `gumi_game_over_layout`) | int (data_0035ecc8.c) | likely | 71 | layout (Tz::MenuUtil::CreateLay) in Tz::GumiGameOver / GumiPause |
| D_0035f260 | GumiPause_work (applied: `gumi_pause_work`) | int (data_0035ecc8.c) | likely | 62 | Tz::GumiPause (LoadDataAlloc(88)) |
| D_0035f2cc | Ending_work (applied: `ending_work`) | int (data_0035ecc8.c) | likely | 59 | Tz::Ending (new Lay8360) |
| D_0035f2dc | Ending_sel (applied: `ending_sel`) | int (data_0035ecc8.c) | likely | 57 | Tz::Select (new Obj56(2,0)) in Tz::Ending |
| D_0035f4d4 | UnitLoad_cache (applied: `unit_load_cache`) | int (data_0035ecc8.c) | likely | 60 | Tz::UnitLoad (alloc D_0035f4bc * 16) |
| D_0035f4f4 | ChgMember_member (applied: `chg_member_member`) | int (data_0035ecc8.c) | sure | 16 | ChgMember::GetMember returns it |
| D_0035f4f0 | ChgWeapon_pause (applied: `chg_weapon_pause`) | int (data_0035ecc8.c) | sure | 9 | Tz::ChgWeapon::SetPause sets 1 |
| D_0035f6d8 | SyntheData_mixDataFname (applied: `synthe_data_mix_data_fname`) | void * (data_0035ecc8.c) | sure | 9 | SyntheData_GetMixDataFname returns it |
| D_0035f3f8 | MenuCursor_sel (applied: `menu_cursor_sel`) | int (data_0035ecc8.c) | sure | 31 | MenuCursor::isInit returns D_0035f3f8 != 0 |
| D_0035f40c | MenuCursor_pri (applied: `menu_cursor_prio`) | int (data_0035ecc8.c) | sure | 27 | MenuCursor::GetPri(index) reads word [index] |
| D_0035f10c | Selector_sel (applied: `selector_sel`) | int (data_0035ecc8.c) | likely | 45 | selector (new W1934X56(8,0)) in Tz::Selector / PauseTaskBegin |
| D_0035ed20 | HECO_topSel (applied: `heco_top_sel`) | int (data_0035ecc8.c) | likely | 96 | Tz::Select used by Tz::HECO::Setup/CtrlTop (Tz::Select::SetCurrent) |
| D_0035ed24 | HECO_sel (applied: `heco_sel`) | int (data_0035ecc8.c) | likely | 41 | Tz::Select used by Tz::HECO::SetupSel |
| D_0035ed40 | HECO_selInfo (applied: `heco_sel_info`) | int (data_0035ecc8.c) | likely | 85 | Tz::HECO::CleateSelInfo / UpdateScore |
| D_0035ece8 | HEFT_topSel (applied: `heft_top_sel`) | int (data_0035ecc8.c) | likely | 83 | Tz::HEFT::Setup/CtrlTop selector |
| D_0035ecec | HEFT_sel (applied: `heft_sel`) | int (data_0035ecc8.c) | likely | 51 | Tz::HEFT::SetupSel selector |
| D_0035ed70 | TRTE_topSel (applied: `trte_top_sel`) | int (data_0035ecc8.c) | likely | 81 | Tz::TRTE::Setup/CtrlTop selector |
| D_0035ed74 | TRTE_sel (applied: `trte_sel`) | int (data_0035ecc8.c) | likely | 49 | Tz::TRTE::SetupSel selector |
| D_0035edcc | TTPT_topSel (applied: `ttpt_top_sel`) | int (data_0035ecc8.c) | likely | 79 | Tz::TTPT::Setup/CtrlTop selector |
| D_0035edd0 | TTPT_sel (applied: `ttpt_sel`) | int (data_0035ecc8.c) | likely | 39 | Tz::TTPT::SetupSel selector |
| D_0035ed4c | MUMI_topSel (applied: `mumi_top_sel`) | int (data_0035ecc8.c) | likely | 77 | Tz::MUMI::Setup/CtrlTop selector |
| D_0035ed50 | MUMI_sel (applied: `mumi_sel`) | int (data_0035ecc8.c) | likely | 52 | Tz::MUMI::SetupSel selector |
| D_0035eda8 | HBTE_topSel (applied: `hbte_top_sel`) | int (data_0035ecc8.c) | likely | 74 | Tz::HBTE::Setup/CtrlTop selector |
| D_0035edac | HBTE_sel (applied: `hbte_sel`) | int (data_0035ecc8.c) | likely | 41 | Tz::HBTE::SetupSel selector |
| D_0035ee34 | LMMU_topSel (applied: `lmmu_top_sel`) | int (data_0035ecc8.c) | likely | 70 | Tz::LMMU::Setup/CtrlTop selector |
| D_0035ee38 | LMMU_sel (applied: `lmmu_sel`) | int (data_0035ecc8.c) | likely | 38 | Tz::LMMU::SetupSel selector |
| D_0035ee58 | CANA_topSel (applied: `cana_top_sel`) | int (data_0035ecc8.c) | likely | 46 | Tz::CANA::ControlMenu/Setup selector |
| D_0035ee5c | CANA_sel (applied: `cana_sel`) | int (data_0035ecc8.c) | likely | 52 | Tz::CANA::ControlSel/SetupSel selector |
| D_0035ee04 | TTMY_sel (applied: `ttmy_sel`) | int (data_0035ecc8.c) | likely | 39 | Tz::TTMY::CtrlMenu selector |
| D_003638c0 | MenuSound_pauseActive (applied: `menu_sound_pause_active`) | defined in a unit or rodata | sure | 7 | MenuSound::isPauseActive returns it |
| D_0035ecd4 | MenuSound_bgSe (applied: `menu_sound_bg_se`) | int (data_0035ecc8.c) | sure | 10 | MenuSound::PlayBgSE stores SOUND::createSe() |
| D_003616e4 | seAlertPlay (applied: `se_alert_play`) | int (data_0035ecc8.c) | sure | 5 | isSeAlertPlay returns it |
| D_003616f0 | SE3D_disabled (applied: `se3d_disabled`) | int (data_0035ecc8.c) | sure | 10 | SE3DDisable sets 1, SE3DEnable sets 0 |
| D_01e2aa80 | SOUND_nodeList (applied: `sound_node_list`) | bss (no definition; 0x01e2aa80) | likely | 85 | list head walked by ct_next/nextA (SOUND::calcSe3D, se3d_node_destroy) |
| D_01e2a410 | SE_BANK_table (applied: `se_bank_table`) | bss (no definition; 0x01e2a410) | likely | 63 | used by SE_BANK::setFieldMode/clearField/backGroundClear/backGroundDestroy |
| D_0034d6c0 | pad_ports_logical (applied: `pad_ports_logical`) | defined in a unit or rodata | likely | 38 | pad_lock_all / pad_update_logical_all loop over it |
| D_0034d3c0 | pad_ports (applied: `pad_ports`) | defined in a unit or rodata | likely | 33 | pad_read_all_ports / pad_init_ports loop over it |
| D_00347c88 | kn_Vif1_packetBuffer (applied: `kn_vif1_packet_buffer`) | int[9] (data_00344800.c) | sure | 99 | kn::Vif1::addGsDirectPacket/closeGsRegisterPacket pass &D_00347c88 to kn::Vif1PacketBuffer |
| D_00352ae0 | ryj_EFFECT_list (applied: `ryj_effect_list`) | defined in a unit or rodata | likely | 75 | list walked by ryj::EFFECT::SortEffect/DrawTask/CalcTask |
| D_0035dcfc | sa_EVENT_entryPool (applied: `sa_event_entry_pool`) | unsigned int (data_00354bd0.c) | likely | 88 | new PoolH[96] in sa::EVENT; entry_ctrl, leaveAllActor/Obj |
| D_0035de90 | sa_EVENT_channels (applied: `sa_event_channels`) | unsigned int[8] (data_00354bd0.c) | likely | 75 | [8][32] W1696Chan; sa::EVENT::set_objcamera_event_in |
| D_01d48cb0 | YS_LIMIT_current (skipped) | bss (no definition; 0x01d48cb0) | likely | 69 | YS::LIMIT::exec/destroy (->flags) |
## Labels left out on purpose

- Anchor labels used only as a base for big offsets: `D_00330000`, `D_00340000`, `D_00350000`,
  `D_00360000`, `D_01d60000` (code writes `&D_00340000 - 13580`). They are not real objects.
  Rename the target objects instead, or leave them.
- Labels inside another object: `D_0035c288` (entry 2586 of the sin table `D_00359a20`),
  `D_00349e0c`..`D_00349e18` are separate floats so they are fine.
- Camp-menu and Jiminy layout arguments `D_0035ef64`, `D_0035ef68`, `D_0035ef6c`,
  `D_0035f148`, `D_0035f14c` (start at -1, set to 0/1/31 or 0/5; passed together to
  `func_0028d8c0` and `Tz__Select__SetItem`). Role not clear yet; named getters W1714R0/R1 only.
- The many YS::MASSEFFECT::MANAGER method tables (`D_00351ff0`, `D_00352678`, `D_00351f78`,
  `D_003527f0`, `D_00352970`, `D_003520d0`, `D_00351da8`, `D_00351d38`): all hold the same base
  methods; the class of each is not known.
- `D_00350a70`: holds both `YS__WINDOW_BASE__dtor` and `YS__WINDOW_TUTORIAL__dtor`.
- Abstract-base vtables with `__cxa_pure_virtual` and only `func_` entries (`D_00352a20`,
  `D_00348d58`, `D_00349b40`) and small two-entry tables (`D_00348698`, `D_00352b48`).
- The 244 ppp program name strings (`D_0036efd8` = "pppDummyFunc", `D_0036efe8` = "pppKeThRes",
  ...) referenced from `ppp_program_table`. They can be named by rule (`str_<text>`) by a tool
  that reads the string from the ELF; they are not listed one by one.

## 6. Tool support needed: tools/rename_data.py

`tools/rename_fn.py` renames functions only (it edits `functions.tsv` and placeholder function
names). A data rename tool must handle these places. Counts are from this tree.

1. **Input.** A TSV `addr<TAB>new_name<TAB>evidence`, like rename_fn.py. Refuse: a name that is
   not a plain C identifier, a C/C++ keyword, a `D_`/`func_` placeholder, a name already used in
   `src/` or `functions.tsv`, duplicate rows, an address below 0x325bd0 (code). `functions.tsv`
   has 345 rows named `D_xxxxxxxx` at code addresses; those are function names and must not be
   touched.
2. **Data files** `src/data/*.c`: the definition (`type D_x[n] AT(...) = {...}`), `extern`
   lines, and uses inside other tables (for example `D_0034dbf8` lists `D_0034dd00`). Rename on
   word boundaries only.
3. **Unit sources** (`.c .cpp .h .hpp`): definitions that live in a unit (for example
   `D_0034ef30` in `src/anon/unit_0018f140.cpp`, `D_00352b88` in
   `src/rikeda/saveram_gumibattle.cpp`), `extern` declarations, and all uses.
4. **asm aliases.** `extern T D_x asm("D_x");` is very common (11732 `asm("D_...")` strings).
   Also C-side names with a suffix that alias the label: `extern s32 D_0032ba14_i
   asm("D_0032ba14");` (597 different suffixed names such as `_i`, `_sel`, `_g`, `_p`,
   `_6b0d0`). The asm string must change; the suffixed C name may become `new_name_i` or stay,
   but must not be caught by a plain word-boundary replace of `D_x` (it does not match, which is
   right).
5. **Inline asm text** inside strings: `%hi(D_x)`, `%lo(D_x)`, `D_x+0x10`.
6. **.s files** under `src/` (30 files use D_ labels): `.globl D_x`, `lui ... %hi(D_x)`,
   `.word D_x`, labels `D_x:`.
7. **Linker files**: `src/data/ctors_dtors.ld` (73 D_ names). `out/generated/symbols.ld` and
   `symbols_link.ld` are generated by `tools/build_elf.py`; do not edit them, but see 8.
8. **Address of a renamed label.** Today `build_elf.collect_source_addr_aliases` uses
   `D_ADDR_RE` to read the address out of every `D_xxxxxxxx` name in the source and writes
   `PROVIDE(D_x = 0x...)` into symbols.ld. After a rename that is gone. That is fine when a data
   unit or linked unit defines the label (the linker places it). It breaks for labels that no
   file defines: all bss labels (address >= 0x37a800, for example the ppp globals `D_01d9e6e0`)
   and rodata labels that sit in a unit's string literals (for example `D_0036e978`, which lies
   in the `.rodata` of `src/anon/unit_001e0cb8.cpp`). So the tool needs a registry, for example
   `data_names.tsv` (`name<TAB>addr`), and `write_symbols_ld` must emit `PROVIDE(name = addr)`
   from it (and refuse a conflict with a placed definition at another address).
9. **Mangled aliases.** `FUNC_ADDR_DECL_RE` builds mangled aliases from declarations such as
   `func_00102670(D_0032b91c, D_003617f4)` (symbols.ld has 985 such names, e.g.
   `_Z13func_0010267010D_0032b91c10D_003617f4`). They are generated from source each build, so
   they follow a rename. No literal mangled string with a D_ name exists in `src/` today.
10. **tools/gen_data.py** names labels from `out/generated/symbols.ld` at that address, else
    `D_<addr>`. With the registry in symbols.ld, regenerated data files keep the new names.
11. **Comments** mention D_ names in many places; renaming them too keeps notes readable.
12. **Check.** Like rename_fn.py: `--check` prints the changes; after writing, re-run the build's
    source resolution and refuse if any function or data section moves to another source file.
    A full build and the byte check confirm the result (not run here).

## Apply names

Applied with `tools/rename_data.py` (rows in `scratch/data_names_applied.tsv` of the work folder:
`addr<TAB>new_name<TAB>evidence`). The tool does what section 6 asks:

- renames `D_ADDR` on word boundaries in every `src/` file (.c .cpp .h .hpp .s .S .ld): definitions,
  externs, uses, `asm("D_ADDR")` strings, inline asm, comments. Suffixed C-side aliases
  (`D_ADDR_i`) keep their C name; their asm string follows the rename.
- renames the `D_ADDR<TAB>ADDR` row of `functions.tsv` when the registry lists the label (80 rows).
- adds `name<TAB>addr<TAB>evidence` to the new registry `data_names.tsv`; `build_elf.py
  write_symbols_ld` emits `PROVIDE(name = addr)` for each row (error on a conflicting address), so
  labels no object defines keep their address. The Makefile rebuilds symbols.ld when it changes.
- refuses code addresses, addresses `functions.tsv` gives another name, names already used anywhere
  in `src/`/`functions.tsv`/`data_names.tsv`, non-identifiers, keywords, placeholders, duplicates,
  and labels inside section names or mangled symbols. `--check` reports only; after writing it
  regenerates symbols.ld in memory and reverts all files unless every new name is bound to its
  address and function sources are unchanged.

Names can change code: gcc 3.2 output depends on symbol names in a few fragile functions (stack
slots moved in FUN_00260808 and Tz::MenuCursor::Init with `camp_menu_layout` / `menu_cursor_pri`).
Those two labels are `camp_menu_lay` and `menu_cursor_prio` instead (both tested to match). Always
finish a rename with a clean `make` and `cmp`; on a mismatch, find the label with
coord/tools/variants.sh (one variant per label reverted) and pick another name.

Names were converted to snake_case (`dk_Obj2D_vtable` -> `dk_obj2d_vtable`, `YS_VOICE_EE_vtable` ->
`ys_voice_ee_vtable`). Skipped:

- `D_00361980` (worldmap_MessageWidget_vtable): was registered as func_00361980; fixed and applied 2026-12-19 (experiments/misfiled_func_1219.md)
- `D_00362230` (Ti_MGOarashiGimObj_vtable): vtable slot 1 is Ti::MGOarashi::dtor_delete; class unclear
- `D_00349e08` (dk_Vsync_count): role guessed (cleared in an unnamed func, "used as frame time source")
- `D_0035f2b8` (CmTutorial_work): evidence is only "Tz::CmTutorial"
- `D_0035f594` (JmStory_work): evidence is only "Tz::JmStory"
- `D_0035f598` (JmAlbum_work): evidence is only "Tz::JmAlbum"
- `D_0035f608` (JmQuest_work): evidence is only "Tz::JmQuest"
- `D_01d48cb0` (YS_LIMIT_current): "current" is a guess; evidence only exec/destroy ->flags
