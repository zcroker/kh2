# Naming worklist (next wave)

Made on 2026-12-05 from the repo files only (no build). Inputs: `functions.tsv`, `linked_units.tsv`,
the C/C++/asm sources of the linked units, `src/data/*.c` (function pointer tables),
`src/data/ctors_dtors.ld`, `notes/e3/e3_names.tsv`, `notes/function_names.tsv`, `notes/codemap/*.md`.

## Counts

- Placeholder names in `functions.tsv` (name contains `func_`, `target_` or `sub_` plus an address): 3610.
  This includes mangled placeholders such as `_Z16wtarget_00109450jjjj`.
- Placeholders whose definition was found in a linked unit source: 3437.
- Evidence found per kind (a function can have several):
  - has a named caller: 1604
  - calls a named function: 1867
  - uses a text string (not inline asm text): 20
  - sits in a function pointer table in src/data: 250
  - has an unapplied E3 hint: 400
  - has an unapplied notes/function_names.tsv suggestion: 562
- Proposed names in part 2: 470 (sure 96, likely 374).
- Placeholders with no evidence at all (part 3): 848.

How "named" is judged: a function whose `functions.tsv` name is not a placeholder. Callers and callees are
found by reading call sites in the linked unit sources (C/C++ function bodies, and `jal`/`j` in `.s` units),
after following `asm("symbol")` aliases and `#define` renames. Calls made only through pointers are not seen.

## 1. Units ranked by number of placeholders

Subsystem comes from the section headings and unit rows of `notes/codemap/*.md` (by address).
Columns: placeholders in the unit, how many of them got a proposal in part 2, how many have no evidence.

| # | unit | placeholders | proposed | no evidence | subsystem |
|---|---|---|---|---|---|
| 1 | `src/anon/unit_001e0cb8.cpp` | 94 | 8 | 29 | ryj effects: `ryj::LASER::attack/move/exec`, `ryj::LAST_XEMNUS_LASER::init/ExecTask... |
| 2 | `src/anon/unit_0013a8b8.cpp` | 54 | 3 | 10 | dk command menu and gauge drawing: `dk::COMMAND_DRAW` (29 named), `dk::COMMAND_ONE`, `dk::GAUGE_DRAW`, `d... |
| 3 | `src/anon/unit_00224780.cpp` | 53 | 8 | 20 | sa MUSICAL: `sa::MUSICAL` core: `setSuccess`, `getSuccessNg` |
| 4 | `src/anon/unit_001ada38.cpp` | 46 | 3 | 11 | YS game objects (libys) |
| 5 | `src/anon/unit_0031b9e0.cpp` | 42 | 1 | 15 | Linkonce tail |
| 6 | `src/anon/unit_00114a90.cpp` | 39 | 5 | 17 | kn party member AI: `kn::Auron` (41 `func_`) |
| 7 | `src/anon/unit_00153ea0.cpp` | 39 | 1 | 8 | dk HUD: `dk::GAUGE_PLAYER`, `GAUGE_FRIEND`, `GAUGE_ENEMY`, `dk::FACE`, `dk::Ca... |
| 8 | `src/anon/unit_002da040.cpp` | 37 | 2 | 5 | Ti (taito) minigames |
| 9 | `src/anon/unit_0014ecb8.cpp` | 36 | 1 | 7 | dk HUD: `dk::INFORMATION`, `INFORMATION_WINDOW`, `COUNTER`, `MISSION_GAUGE`, `... |
| 10 | `src/anon/unit_00131418.cpp` | 34 | 9 | 10 | kn math, models and motion: `kn::MotionRAW` (35 `func_`) |
| 11 | `src/anon/unit_0023f5b8.cpp` | 34 | 10 | 4 | Tz menu framework |
| 12 | `src/anon/unit_001614e8.cpp` | 33 | 3 | 11 | dk map objects and dk::Motion: `dk::Motion` (34 `func_`) |
| 13 | `src/anon/unit_001d7458.cpp` | 32 | 2 | 13 | YS game objects (libys) |
| 14 | `(none)` | 32 | 0 | 31 | - |
| 15 | `src/anon/unit_003197d0.cpp` | 29 | 3 | 8 | Linkonce tail |
| 16 | `src/anon/unit_00324808.cpp` | 29 | 1 | 0 | Linkonce tail |
| 17 | `src/anon/unit_002748a0.cpp` | 28 | 2 | 0 | Tz camp (pause) menu |
| 18 | `src/anon/unit_002bc978.cpp` | 28 | 3 | 10 | Sound |
| 19 | `src/anon/unit_0031e268.cpp` | 28 | 4 | 2 | Linkonce tail |
| 20 | `src/anon/unit_00242478.cpp` | 27 | 2 | 3 | Tz Munny, sound, config and world sub-menus |
| 21 | `src/anon/unit_00321728.cpp` | 27 | 4 | 0 | Linkonce tail |
| 22 | `src/anon/unit_001abb28.cpp` | 26 | 1 | 2 | YS game objects (libys) |
| 23 | `src/anon/unit_002de3c8.cpp` | 26 | 1 | 2 | Ti (taito) minigames |
| 24 | `src/anon/unit_00320528.cpp` | 26 | 0 | 2 | Linkonce tail |
| 25 | `src/anon/unit_0028c878.cpp` | 25 | 4 | 4 | Tz camp menu core |
| 26 | `src/anon/unit_002b6f28.cpp` | 25 | 1 | 3 | Sound |
| 27 | `src/anon/unit_00133cf0.cpp` | 24 | 3 | 11 | kn math, models and motion: `kn::Vif1` packet buffer (25 of 32 are `func_`) |
| 28 | `src/anon/unit_0031f2f8.cpp` | 24 | 2 | 4 | Linkonce tail |
| 29 | `src/yasui/libys/mission.cpp` | 23 | 3 | 1 | YS game objects (libys) |
| 30 | `src/anon/unit_001117d8.cpp` | 22 | 3 | 12 | kn party member AI: `calc_formation`, `getPartner` (21 `func_`) |
| 31 | `src/anon/unit_0011c128.cpp` | 22 | 2 | 7 | kn math, models and motion: `kn::IKAdjust` (23 `func_`) |
| 32 | `src/anon/unit_0014d680.cpp` | 22 | 1 | 6 | dk 2D rectangles, timer, threads, display: display set-up: GS reset, draw environment packets, frame capture on `... |
| 33 | `src/anon/unit_00199688.cpp` | 22 | 4 | 7 | YS drawing, world info, events, signals: `YS::SOUNDINFO`, `YS::UNIT_GROUP` (20 `func_`) |
| 34 | `src/anon/unit_0027f2b0.cpp` | 22 | 3 | 1 | Tz camp (pause) menu |
| 35 | `src/anon/unit_00288b00.cpp` | 22 | 2 | 2 | Tz camp menu core |
| 36 | `src/anon/unit_0028f1e0.cpp` | 22 | 3 | 4 | Tz camp menu core |
| 37 | `src/anon/unit_00185d10.cpp` | 21 | 2 | 4 | YS units, movement, weapons, enemies, NPCs: `YS::ENEMY` (Init, Each, dead; 20 `func_`) |
| 38 | `src/yasui/libys/npc.cpp` | 21 | 1 | 5 | YS units, movement, weapons, enemies, NPCs: `YS::NPC` (19 `func_`) |
| 39 | `src/anon/unit_0019ba60.cpp` | 21 | 7 | 0 | YS drawing, world info, events, signals: `YS::OBJ` queries (`is_exist`, `is_hit_bg`), `YS::LOCKON`, `YS::RC_SEA... |
| 40 | `src/anon/unit_001bc568.cpp` | 21 | 3 | 1 | YS game objects (libys) |
| 41 | `src/anon/unit_001d9d00.cpp` | 21 | 2 | 8 | YS game objects (libys) |
| 42 | `src/anon/unit_00265580.cpp` | 21 | 2 | 3 | Tz camp (pause) menu |
| 43 | `src/anon/unit_00250fb8.cpp` | 20 | 2 | 0 | Tz Munny, sound, config and world sub-menus |
| 44 | `src/anon/unit_002ecdb0.cpp` | 20 | 3 | 5 | Ts (sugi) trap functions, actions, menu::Widget |
| 45 | `src/anon/unit_001c0638.cpp` | 19 | 3 | 9 | YS game objects (libys) |
| 46 | `src/anon/unit_001dbfd8.cpp` | 19 | 4 | 3 | ryj effects: `ryj::EFFECT_DATA::Setup/Shift`, `ryj::EFFECT` |
| 47 | `src/anon/unit_002588e8.cpp` | 19 | 1 | 0 | Tz camp (pause) menu |
| 48 | `src/anon/unit_002cf260.cpp` | 19 | 0 | 6 | Ti (taito) minigames |
| 49 | `src/anon/unit_0013fca8.cpp` | 18 | 1 | 4 | dk ObjCamera |
| 50 | `src/anon/unit_00145600.cpp` | 18 | 1 | 9 | dk map collision and map drawing: `dk::OctDrawFile` (frustum, cache, quickSort, drawObjectAll) |
| 51 | `src/taito/path.cpp` | 18 | 4 | 2 | Ti (taito) minigames |
| 52 | `src/anon/unit_001664c0.cpp` | 17 | 3 | 4 | GS texture helpers |
| 53 | `src/anon/unit_00195d00.cpp` | 17 | 3 | 4 | YS drawing, world info, events, signals: `YS::ACTION_HANG`, `YS::SAVEPOINT` (16 `func_`) |
| 54 | `src/anon/unit_00254020.cpp` | 17 | 4 | 2 | Tz camp (pause) menu |
| 55 | `src/anon/unit_0025f6b8.cpp` | 17 | 2 | 0 | Tz camp (pause) menu |
| 56 | `src/anon/unit_0026c450.cpp` | 17 | 0 | 1 | Tz camp (pause) menu |
| 57 | `src/anon/unit_00292e60.cpp` | 17 | 2 | 5 | Tz camp menu core |
| 58 | `src/anon/unit_002b8274.cpp` | 17 | 0 | 3 | Sound |
| 59 | `src/anon/unit_0013ef70.cpp` | 16 | 1 | 2 | dk command menu and gauge drawing: `dk::JumpEffect` (area-change effect) |
| 60 | `src/anon/unit_00142c90.cpp` | 16 | 2 | 7 | dk map collision and map drawing: `dk::Octree` |
| 61 | `src/harata/libdk/targetcamera.cpp` | 16 | 6 | 5 | dk special cameras: `dk::TargetCamera` (16 of 19 placeholders) |
| 62 | `src/anon/unit_0019fb70.cpp` | 16 | 4 | 5 | YS drawing, world info, events, signals: `YS::ACTION_BLOW` and more (runs past this range) |
| 63 | `src/anon/unit_001d4f40.cpp` | 16 | 4 | 2 | YS game objects (libys) |
| 64 | `src/anon/unit_00271e08.cpp` | 16 | 0 | 0 | Tz camp (pause) menu |
| 65 | `src/anon/unit_0027a6d8.cpp` | 16 | 3 | 1 | Tz camp (pause) menu |
| 66 | `src/anon/unit_0029d008.cpp` | 16 | 3 | 0 | Tz Jiminy's journal |
| 67 | `src/anon/unit_002bebd0.cpp` | 16 | 2 | 3 | World map |
| 68 | `src/anon/unit_00147140.cpp` | 15 | 4 | 1 | dk map collision and map drawing: `dk::OctDrawFile` (frustum, cache, quickSort, drawObjectAll) |
| 69 | `src/harata/libdk/fade.cpp` | 15 | 7 | 6 | dk map file, area, field modes, fade: `dk::Fade::fadeOut`, `dk::getAllFade` (19 of 24 placeholders) |
| 70 | `src/anon/unit_0016e8f8.cpp` | 15 | 2 | 2 | YS object base, script VM and traps: `YS::OBJENTRY` (load/read requests), `YS::CACHE_BUFF` |
| 71 | `src/yasui/libys/player.cpp` | 15 | 0 | 3 | YS actors: `YS::PLAYER` (`start_player_camera`) |
| 72 | `src/anon/unit_0019ee80.cpp` | 15 | 4 | 1 | YS drawing, world info, events, signals: `YS::JUMPER` (14 `func_`) |
| 73 | `src/anon/unit_001b6a50.cpp` | 15 | 4 | 5 | YS game objects (libys) |
| 74 | `src/harata/libdk/mapfile.cpp` | 14 | 7 | 3 | dk map file, area, field modes, fade: `dk::MapFile` getters (12 `func_`; names proposed in `function_names.t... |
| 75 | `src/yasui/libys/party.cpp` | 14 | 1 | 1 | YS actors: `YS::PARTY` (party member object) |
| 76 | `src/yasui/libys/message.cpp` | 14 | 2 | 3 | YS battle: `YS::MESSAGE::Set`, `YS::STOP_TABLE::Get` (15 `func_`) |
| 77 | `src/anon/unit_00194790.cpp` | 14 | 1 | 5 | YS drawing, world info, events, signals: `YS::AREAINFO`, `YS::BATTLE`, `YS::HISTORY`, `sys_table_set_arif` |
| 78 | `src/anon/unit_001d14e0.cpp` | 14 | 2 | 1 | YS game objects (libys) |
| 79 | `src/anon/unit_001deb58.cpp` | 14 | 6 | 4 | ryj effects: `ryj::PAX::init/create_user/create_bind`, `ryj::PAX::MANAGER::bind/bin... |
| 80 | `src/anon/unit_002632d0.cpp` | 14 | 2 | 3 | Tz camp (pause) menu |

428 more units hold the other 1709 placeholders (1 to 14 each).

## 2. Proposed names

Where each proposal comes from:

| source | sure | likely | rule |
|---|---|---|---|
| E3 hint | 34 | 230 | c_identifier of an unapplied `notes/e3/e3_names.tsv` row. `sure`: tier `med` / `sim-*-med` (not `sim-low` or sandwich) and both nearest named functions by address are in the same class. `likely`: other mid tiers, or a `sim-low`/sandwich hint backed by at least one same-class neighbour, caller or callee. Weak `sim-low` hints with no backing are not proposed (they stay in the evidence). |
| vtable slot | 0 | 5 | The function fills slot N of a function pointer table in `src/data`. The table's named slots are mostly one class C, and slot N is method M in other tables that share at least 2 other slots (same function or same method name). Name `C__M`. The class can be wrong when the table belongs to a subclass whose own slots are still unnamed. |
| .ctors/.dtors | 62 | 0 | The function is listed in `.ctors` or `.dtors` in `src/data/ctors_dtors.ld`, so it is the unit's static constructor/destructor (role is sure). Name: the E3 `__sti__`/`__std__` name when there is one, else `<main class of the unit>__static_init/exit`, else `<unit file>__static_init/exit`. gcc makes one per source file, so the class part only says which unit it is. |
| function_names.tsv | 0 | 139 | Unapplied `medium` suggestion from the older deepseek pass (descriptive names; names with addresses or words like routine/stub skipped). Weakest group: check each one against the code. |

All proposed names are plain C identifiers, unique, and not used in `functions.tsv` today. To apply after
review: copy the wanted rows into a TSV as they are (rename_fn.py reads addr and name and keeps the rest of
the line as evidence text) and run
`tools/rename_fn.py --check NAMES.tsv`, then without `--check`. Nothing here was applied.

```tsv
# addr	proposed_name	confidence	evidence
00111060	kn__Friend__warpCntrl	sure	E3 med tier: kn::Friend::warpCntrl(); nearest named functions kn__Friend__forceWarp / kn__Friend__normal_exec (2 of 2 in class kn::Friend); calls YS::PARTY::star
001110e8	kn__Friend__warpCntrl_2	sure	E3 sim-rerun-med tier: kn::Friend::warpCntrl(); nearest named functions kn__Friend__forceWarp / kn__Friend__normal_exec (2 of 2 in class kn::Friend); calls or is called by kn::Friend::searchWarpPoint; calls YS::STATUS::IsBattleMode, kn::Friend::searchWarpPoint
001124e8	kn__Friend__setWarpLevel	sure	E3 med tier: kn::Friend::setWarpLevel(kn::Friend::WARP_LEVEL); nearest named functions kn__Friend__Init / kn__Friend__getFriendSaveRam (2 of 2 in class kn::Friend); called by Ts::trap_friend_set_warp_level
00128480	kn__MotionPrototype0__setConstantValue	sure	E3 sim-med tier: kn::MotionPrototype0::setConstantValue(kn::ModelObj*); nearest named functions kn__MotionPrototype0__dtor_delete / kn__MotionPrototype0__getTimeIndex (2 of 2 in class kn::MotionPrototype0); calls or is called by kn::MotionPrototype0::calc; called by kn::MotionPrototype0::calc
00130c18	kn__MotionPrototype0__setConstraintActivation	sure	E3 sim-med tier: kn::MotionPrototype0::setConstraintActivation(float); nearest named functions kn__MotionPrototype0__evalExpression / kn__MotionPrototype0__calc (2 of 2 in class kn::MotionPrototype0); calls or is called by kn::MotionPrototype0::calc; called by kn::MotionPrototype0::calc
001372d8	dk__BGM__checkFieldBgm	sure	E3 sim-med tier: dk::BGM::checkFieldBgm(TASK*); nearest named functions dk__BGM__typeChange / dk__BGM__GameOver (2 of 2 in class dk::BGM); calls SOUND::bgmFadeOut, SOUND::bgmPlay
0013a6f8	dk__Field2DD__initArea	sure	E3 sim-med tier: dk::Field2DD::initArea(); nearest named functions dk__Field2DD__initField / dk__Field2DD__getImd (2 of 2 in class dk::Field2DD); calls bar_count_type, bar_find_nth
00149c40	dk__Area__initMap	sure	E3 med tier: dk::Area::initMap(unsigned long long); nearest named functions dk__Area__readData / dk__Area__init (2 of 2 in class dk::Area)
00159b40	dk__TalkCamera__create	sure	E3 sim-high tier: dk::TalkCamera::create(YS::TARGET*, bool); nearest named functions dk__TalkCamera__update / dk__TalkCamera__ensureTask (2 of 2 in class dk::TalkCamera); calls dk::ObjCamera::cancelSubjective, to_161f48_arg1
00159dc0	dk__TargetCamera__checkVisibleObject	sure	E3 med tier: dk::TargetCamera::checkVisibleObject(kn::FVector const&, int*); nearest named functions dk__TargetCamera__getTargetPos / dk__TargetCamera__updateCollision (2 of 2 in class dk::TargetCamera)
0015a158	dk__TargetCamera__control	sure	E3 med tier: dk::TargetCamera::control(YS::PAD*, dk::ObjCamera*); nearest named functions dk__TargetCamera__getTargetPos / dk__TargetCamera__updateCollision (2 of 2 in class dk::TargetCamera); called by dk::ReactionCamera::update
0015a260	dk__TargetCamera__updateTargetCamera	sure	E3 high tier: dk::TargetCamera::updateTargetCamera(dk::ObjCamera*, kn::FVector const&, float); nearest named functions dk__TargetCamera__getTargetPos / dk__TargetCamera__updateCollision (2 of 2 in class dk::TargetCamera); called by dk::ReactionCamera::update
0015a528	dk__TargetCamera__checkEyeCollision	sure	E3 med tier: dk::TargetCamera::checkEyeCollision(dk::ObjCamera*); nearest named functions dk__TargetCamera__updateCollision / dk__TargetCamera__change (2 of 2 in class dk::TargetCamera); called by dk::ReactionCamera::update
0015a638	dk__TargetCamera__create	sure	E3 high tier: dk::TargetCamera::create(YS::TARGET*); nearest named functions dk__TargetCamera__updateCollision / dk__TargetCamera__change (2 of 2 in class dk::TargetCamera); called by YS::LOCKON::set_player
00168370	YS__FILE__Write	sure	E3 sim-sib-med tier: YS::FILE::Write(char const*, void*, unsigned int); nearest named functions YS__FILE__ReadBar / YS__FILE__ReadBack (2 of 2 in class YS::FILE)
0018cae0	YS__DAMAGE__is_killboss	sure	E3 sim-med tier: YS::DAMAGE::is_killboss() const; nearest named functions YS__DAMAGE__is_finish / YS__DAMAGE__is_normal (2 of 2 in class YS::DAMAGE); called by YS::BTLOBJ::_OVR_is_withstand
0018ce08	YS__DAMAGE__set_dir	sure	E3 med tier: YS::DAMAGE::set_dir(); nearest named functions YS__DAMAGE__is_count_combo / YS__DAMAGE__is_player_attack (2 of 2 in class YS::DAMAGE); calls or is called by YS::DAMAGE::set; called by YS::DAMAGE::set; calls YS::OBJ::get_pos
0019e848	YS__RC_SEARCHER__check_auto	sure	E3 sim-high tier: YS::RC_SEARCHER::check_auto(YS::PLAYER*, unsigned short const*, int); nearest named functions YS__RC_SEARCHER__check_auto_summon / YS__RC_SEARCHER__CheckAutoCommand (2 of 2 in class YS::RC_SEARCHER); calls or is called by YS::RC_SEARCHER::check_auto_summon; called by YS::RC_SEARCHER::check_auto_summon
001c7048	YS__PRIZEEFFECT__phase_land	sure	E3 sim-med tier: YS::PRIZEEFFECT::phase_land(bool); nearest named functions YS__PRIZEEFFECT__PRIZEEFFECT / YS__PRIZEEFFECT__Init (2 of 2 in class YS::PRIZEEFFECT); calls obj_init_from_src
001fa950	pppKeLnsClm	sure	E3 sim-med tier: pppKeLnsClm; nearest named functions pppKeLnsArndCon / pppKeLnsClmCon (2 of 2 share its name prefix); called by pppKeLnsClmT
00225248	sa__VIEWER__hideAllTask	sure	E3 med tier: sa::VIEWER::hideAllTask(TASK*); nearest named functions sa__VIEWER__checkMusicalhideAll / sa__VIEWER__isMusicalInputAllOk (2 of 2 in class sa::VIEWER)
00229d90	sa__MUSICAL_COMBO__close	sure	E3 sim-med tier: sa::MUSICAL_COMBO::close(); nearest named functions sa__MUSICAL_COMBO__update / sa__MUSICAL_COMBO__showFace (2 of 2 in class sa::MUSICAL_COMBO); calls dk::Obj2D::leave; slot 7 of D_0035e1b8[16] (data_0035e020.c)
0022d3a8	sa__EVENT__system_start	sure	E3 med tier: sa::EVENT::system_start(sa::BIN_SYSTEM_START&, TASK*); nearest named functions sa__EVENT__system_prestart / sa__EVENT__system_game_speed (2 of 2 in class sa::EVENT); calls or is called by sa::EVENT::event_file; called by sa::EVENT::event_file
0022d3b8	sa__EVENT__seq_event_end_frame	sure	E3 med tier: sa::EVENT::seq_event_end_frame(sa::BIN_EVENT_END_FRAME&); nearest named functions sa__EVENT__system_prestart / sa__EVENT__system_game_speed (2 of 2 in class sa::EVENT); calls or is called by sa::EVENT::event_file; called by sa::EVENT::event_file
0022d9b0	sa__EVENT__set_bin_seq_wait_message	sure	E3 med tier: sa::EVENT::set_bin_seq_wait_message(sa::BIN_SEQ_WAIT_MESSAGE&, TASK*); nearest named functions sa__EVENT__set_bin_seq_mes / sa__EVENT__set_bin_effect_delete (2 of 2 in class sa::EVENT); calls or is called by sa::EVENT::checkStart, sa::EVENT::event_ctrl, sa::EVENT::isJumpMode; called by sa::EVENT::event_ctrl; calls AREA::Alloc, YS::WINDOW_OBJ2D, sa::EVENT::checkStart +3
00230de0	sa__EVENT__calcValue	sure	E3 sim-med tier: sa::EVENT::calcValue(int, float, sa::BIN_CAMERA_DATA_ENC_WK*, sa::BIN_CAMERA_DATA_ENC_WK*); nearest named functions sa__EVENT__set_bin_seq_pos_move / sa__EVENT__calcValue_enc (2 of 2 in class sa::EVENT)
00230f10	sa__EVENT__calcValue_2	sure	E3 sim-med tier: sa::EVENT::calcValue(float, sa::BIN_CAMERA_DATA_ENC_WK*, int, sa::BIN_CAMERA_DATA_ENC_WK*); nearest named functions sa__EVENT__set_bin_seq_pos_move / sa__EVENT__calcValue_enc (2 of 2 in class sa::EVENT); calls or is called by sa::EVENT::calcValue_enc, sa::EVENT::calcValue_objDefault, sa::EVENT::spline_ctrl; called by sa::EVENT::calcValue_enc, sa::EVENT::calcValue_objDefault, sa::EVENT::spline_ctrl
002330b0	sa__EVENT__motionCallback	sure	E3 med tier: sa::EVENT::motionCallback(YS::BINARC*, unsigned int, void*); nearest named functions sa__EVENT__motion_ctrl / sa__EVENT__getMotionFileName (2 of 2 in class sa::EVENT)
00233e58	YI__MCARD__End	sure	E3 med tier: YI::MCARD::End(); nearest named functions YI__MCARD__Init / YI__MCARD__isIdle (2 of 2 in class YI::MCARD); called by ttarget0_002b47a0
002420d0	Tz__McSys__InitKH2	sure	E3 med tier: Tz::McSys::InitKH2(); nearest named functions Tz__McSys__randomize_buffer / Tz__McSys__SetGameClear (2 of 2 in class Tz::McSys); called by Tz::CmSave::CtrlSysSave
00242110	Tz__McSys__Update	sure	E3 sim-rerun-med tier: Tz::McSys::Update(); nearest named functions Tz__McSys__SetGameClear / Tz__McSys__isEnableDataKH2 (2 of 2 in class Tz::McSys); calls or is called by Tz::McSys::isGameClearKH2, Tz::McSys::randomize_tail; called by Tz::CmSave::CtrlSysSave; calls SysDataKH2::SetGameClear, Tz::McSys::isGameClearKH2, Tz::McSys::randomize_tail
002421c0	Tz__McSys__InitKH2_2	sure	E3 sim-rerun-med tier: Tz::McSys::InitKH2(); nearest named functions Tz__McSys__isEnableDataKH2 / Tz__McSys__isGameClearKH2 (2 of 2 in class Tz::McSys); calls or is called by Tz::McSys::randomize_buffer; called by Tz::CmSave::CtrlSysSave; calls SysDataKH2::Init, Tz::McSys::randomize_buffer
00252c20	Tz__ALCA__Control	sure	E3 med tier: Tz::ALCA::Control(); nearest named functions Tz__ALCA__SetLayList / Tz__ALCA__SetNextLay (2 of 2 in class Tz::ALCA); calls or is called by Tz::ALCA::ChgMode, Tz::ALCA::SetMess, Tz::ALCA::SetNextLay; calls Tz::ALCA::ChgMode, Tz::ALCA::SetMess, Tz::ALCA::SetNextLay +6
002edf68	menu__Widget__Widget_2	sure	E3 sim-med tier: menu::Widget::Widget(); nearest named functions menu__Widget__ctor / menu__Widget__link (2 of 2 in class menu::Widget); called by worldmap::Libretto::ctor
00102470	TASK__sleep_2	likely	E3 sim-sib-med tier: TASK::sleep(float); nearest named functions Tz::TaskYield / TASK__kill (1 of 2 in class TASK); called by YS::CHANGEFORM::exec, YS::LIBRETTO::CodeParser, worldmap::Libretto::parse
00103560	MENU__getReserveType	likely	E3 sim-sib-med tier: MENU::getReserveType(); nearest named functions MENU__getType / Tz::LoadDataGetSystem (1 of 2 in class MENU); called by Tz::CampMenu::Start
00109450	kn__VU1Draw__unlinkModel	likely	E3 sim-low tier: kn::VU1Draw::unlinkModel(kn::ModelObj const*); nearest named functions kn__VU1Draw__setModePacket / kn__VU1Draw__checkVRAM (2 of 2 in class kn::VU1Draw); calls or is called by kn::VU1Draw::checkVRAM; called by kn::VU1Draw::checkVRAM, to_109450_zero
0010ab80	kn__VU1Draw__frameBuffer2Texture	likely	E3 sim-rerun-med tier: kn::VU1Draw::frameBuffer2Texture(); nearest named functions kn__VU1Draw__shadowTextureSoft / get_global_34ed4 (1 of 2 in class kn::VU1Draw); calls kn::Vif1::addGsDirectPacket
0010c9f8	YS__TEST_ACTION__ActionHop	likely	E3 sim-med tier: YS::TEST_ACTION::ActionHop(int); nearest named functions kn__Friend__jump / set_bit_and_fields (0 of 2 in class YS::TEST_ACTION); called by kn::Friend::battleAction; calls YS::MOTION::start_2, YS::OBJ::prepare_hop, cosf +1
00112c58	kn__Friend__isStartLeave	likely	E3 med tier: kn::Friend::isStartLeave(); nearest named functions friend_obj_list_get / kn__Friend__is_party (1 of 2 in class kn::Friend)
00114c30	kn__Pin__Pin	likely	E3 sim-vt-med tier: kn::Pin::Pin(kn::Friend*, kn::FriendParam*); nearest named functions kn__Auron__deletingDtor / kn__Mulan__Mulan (0 of 2 in class kn::Pin)
001151f8	kn__Beast__Beast	likely	E3 sim-vt-callsite tier: kn::Beast::Beast(kn::Friend*, kn::FriendParam*); nearest named functions kn__Sparrow__exec_damage / kn__Friend__stitch_exec (0 of 2 in class kn::Beast)
00115240	kn__Tron__Tron	likely	E3 sim-rerun-high tier: kn::Tron::Tron(kn::Friend*, kn::FriendParam*); nearest named functions kn__Sparrow__exec_damage / kn__Friend__stitch_exec (0 of 2 in class kn::Tron)
00115350	kn__Jack__Jack	likely	E3 sim-vt-med tier: kn::Jack::Jack(kn::Friend*, kn::FriendParam*); nearest named functions kn__Sparrow__exec_damage / kn__Friend__stitch_exec (0 of 2 in class kn::Jack)
00115738	kn__Riku__Riku	likely	E3 sim-med tier: kn::Riku::Riku(kn::Friend*, kn::FriendParam*); nearest named functions kn__Sparrow__exec_damage / kn__Friend__stitch_exec (0 of 2 in class kn::Riku)
0011bfa0	kn__RotTransPers	likely	E3 sim-sib-med tier: kn::RotTransPers(kn::FVector&, kn::FMatrix const&, kn::FVector const&, int); nearest named functions kn__FMatrix__inverse44 / angle_wrap_pi (0 of 2 in class kn)
0011cdf0	kn__ModelObj__drawImmediate	likely	E3 sim-low tier: kn::ModelObj::drawImmediate(kn::ProjectionCamera const&, kn::FMatrix const&, kn::DrawParam*, int); nearest named functions kn__ModelObj__drawWithDisplayFlag / kn__ModelObj__matrixSwap (2 of 2 in class kn::ModelObj); called by dk::ModelSprite::draw, dk::SpotBlend::draw, menu::ObjWidget::draw; calls draw_reset_bound_texture, get_and_set_global_34ed4, kn::Camera +11
0011e260	kn__ModelObj__bindTexture	likely	E3 sim-low tier: kn::ModelObj::bindTexture(void*); nearest named functions kn__ModelObj__drawShadow / kn__ModelObj__addAnimation (2 of 2 in class kn::ModelObj); calls or is called by kn::ModelObj::addAnimation, kn::ModelObj::synchronizeAnimation; called by Tz::MenuObj::CreateObj, dk::BgObj::ctor_a, dk::BgObj::ctor_b +1; calls kn::ModelObj::addAnimation, kn::ModelObj::synchronizeAnimation
00127a88	kn__Motion__duplicateMotionContext	likely	E3 sim-low tier: kn::Motion::duplicateMotionContext(kn::ModelObj*, ALLOCATOR*); nearest named functions kn__Motion__calc / kn__Motion__destroyMotionContext (2 of 2 in class kn::Motion); called by YS::MOTION::exec; calls memcpy
00131f48	kn__textureSetup	likely	E3 sim-med tier: kn::textureSetup(void*); nearest named functions kn__MotionRAW__getPosition / entry_ptr_from_header (0 of 2 in class kn); called by bar_rebase
00132330	kn__AnimationWork__getOuter	likely	E3 sim-low tier: kn::AnimationWork::getOuter() const; nearest named functions kn__AnimationWork__dtor_delete / kn__AnimationWork__getType (2 of 2 in class kn::AnimationWork); called by kn::ModelObj::synchronizeAnimation
00132348	kn__AnimationWork__setData	likely	E3 sim-low tier: kn::AnimationWork::setData(kn::Chunk*); nearest named functions kn__AnimationWork__getType / kn__AnimationWork__getNext (2 of 2 in class kn::AnimationWork); slot 2 of D_00347c00[9] (data_00344800.c)
00132360	kn__AnimationWork__getSync	likely	E3 sim-low tier: kn::AnimationWork::getSync() const; nearest named functions kn__AnimationWork__setNext / kn__AnimationWork__setRatio (2 of 2 in class kn::AnimationWork); called by kn::ModelObj::synchronizeAnimation
00132cb8	kn__TEXAnmWork__swap	likely	E3 sim-sandwich tier: kn::TEXAnmWork::swap(); nearest named functions entry144_sub_ptr / kn__TEXAnmWork__getPixelData (1 of 2 in class kn::TEXAnmWork); called by kn::ModelObj::draw_
00132cd0	kn__TEXAnmWork__getX	likely	E3 sim-sandwich tier: kn::TEXAnmWork::getX() const; nearest named functions entry144_sub_ptr / kn__TEXAnmWork__getPixelData (1 of 2 in class kn::TEXAnmWork); called by kn::ModelSKL::drawNormal, kn::ModelSKL::setTexture
00132d00	kn__TEXAnmWork__getY	likely	E3 sim-low tier: kn::TEXAnmWork::getY() const; nearest named functions entry144_sub_ptr / kn__TEXAnmWork__getPixelData (1 of 2 in class kn::TEXAnmWork); called by kn::ModelSKL::drawNormal, kn::ModelSKL::setTexture
00132d30	kn__TEXAnmWork__getW	likely	E3 sim-sandwich tier: kn::TEXAnmWork::getW() const; nearest named functions entry144_sub_ptr / kn__TEXAnmWork__getPixelData (1 of 2 in class kn::TEXAnmWork); called by kn::ModelSKL::drawNormal, kn::ModelSKL::setTexture
00132d60	kn__TEXAnmWork__getH	likely	E3 sim-low tier: kn::TEXAnmWork::getH() const; nearest named functions entry144_sub_ptr / kn__TEXAnmWork__getPixelData (1 of 2 in class kn::TEXAnmWork); called by kn::ModelSKL::drawNormal, kn::ModelSKL::setTexture
00133e50	kn__Vif1PacketBuffer__addEndPacket	likely	E3 sim-sib-med tier: kn::Vif1PacketBuffer::addEndPacket(kn::VIF1LABEL, unsigned int, unsigned int, unsigned int); nearest named functions kn__Vif1__releasePacketBuffer / poll_timer_status (0 of 2 in class kn::Vif1PacketBuffer); called by kn::VU1Draw::close; calls forward_sub24_to_1338e8, forward_sub24_to_133980
001342a8	kn__Vif1__closeImmediatePacket	likely	E3 sim-rerun2-med tier: kn::Vif1::closeImmediatePacket(); nearest named functions poll_timer_status / kn__Vif1__addGsDirectPacket (1 of 2 in class kn::Vif1)
001363a0	gb__SE__Load	likely	E3 sim-rerun2-high tier: gb::SE::Load(TASK*); nearest named functions kn__EffectObserver__getIndex / gm__GUMI_MENU__init (0 of 2 in class gb::SE); called by dk::BGSE::areaRead; calls dk::BGSE::readFileThread, get_global_1c9408c, sound_get_seb_filename +3
001369f0	dk__BGSE__fieldInit	likely	E3 sim-low tier: dk::BGSE::fieldInit(); nearest named functions dk__BGSE__fieldExit / dk__BGSE__terminate (2 of 2 in class dk::BGSE); calls or is called by dk::BGSE::areaRead; called by dk::BGSE::areaRead
00137890	dk__TREASURE_INFO__update	likely	E3 sim-low tier: dk::TREASURE_INFO::update(); nearest named functions dk__TREASURE_BOX_INFO__update / dk__TREASURE_EVENT_INFO__destroy (0 of 2 in class dk::TREASURE_INFO); calls or is called by dk::TREASURE_INFO::createEventInfo; called by dk::TREASURE_INFO::createEventInfo; calls dk::Field2DD::getSqd, dk::SpriteMessage::create
0013aed8	dk__COMMAND_ONE__exit	likely	E3 sim-low tier: dk::COMMAND_ONE::exit(); nearest named functions dk__COMMAND_ONE__init / dk__COMMAND_DRAW__COMMAND_DRAW (1 of 2 in class dk::COMMAND_ONE); called by u_call0_0013b458; calls _ZdlPv
0013b838	dk__COMMAND_DRAW__initSpecialCommand	likely	E3 sim-low tier: dk::COMMAND_DRAW::initSpecialCommand(); nearest named functions entry168_by_index / table_by_arg_flags (0 of 2 in class dk::COMMAND_DRAW); calls or is called by dk::COMMAND_DRAW::update; called by dk::COMMAND_DRAW::update
0013f198	dk__FadeBlackJumpEffect__jumpEffectOut_task	likely	E3 sim-rerun-med tier: dk::FadeBlackJumpEffect::jumpEffectOut_task(TASK*); nearest named functions dk__JumpEffect__outClear / dk__JumpEffect__out (0 of 2 in class dk::FadeBlackJumpEffect); calls TASK::kill, dk::JumpEffect::outFinal, dk::getAllFade
001400b0	dk__ObjCamera__springDamp	likely	E3 sim-low tier: dk::ObjCamera::springDamp(kn::FVector const&, kn::FVector const&, kn::FVector const&, float, float, float, float); nearest named functions dk__ObjCamera__objective_control / dk__ObjCamera__auto_camera (2 of 2 in class dk::ObjCamera); calls fabsf, obj_clamp_max, obj_clamp_min
001431e8	dk__Octree__showSky	likely	E3 sim-low tier: dk::Octree::showSky(); nearest named functions dk__Octree__destroy / dk__Octree__setSkipAll (2 of 2 in class dk::Octree); called by dk::Map::showSky
00146390	dk__OctDrawFile__setNotScisGroup	likely	E3 sim-low tier: dk::OctDrawFile::setNotScisGroup(int, int&); nearest named functions dk__OctDrawFile__drawObject / dk__OctDrawFile__drawTree (2 of 2 in class dk::OctDrawFile); calls or is called by dk::OctDrawFile::drawTree, dk::OctDrawFile::occlusionCulling; called by dk::OctDrawFile::drawTree; calls array_push_short, dk::OctDrawFile::occlusionCulling
00147240	dk__OctDrawFile__drawOneObject	likely	E3 sim-low tier: dk::OctDrawFile::drawOneObject(dk::ObjDrawList*, float); nearest named functions dk__OctDrawFile__cacheFindDrawObject / dk__OctDrawFile__quickSort (2 of 2 in class dk::OctDrawFile); calls sa::EVENT::isSceneEventExec
00147a68	dk__OctDrawFile__isAlphaSprite	likely	E3 sim-low tier: dk::OctDrawFile::isAlphaSprite(dk::ObjDrawList*); nearest named functions dk__OctDrawFile__calcCameraRelative / copy_bytes_232_to_12 (1 of 2 in class dk::OctDrawFile); calls or is called by dk::OctDrawFile::drawObjectAll; called by dk::OctDrawFile::drawObjectAll
00148528	dk__OctDrawFile__showSky	likely	E3 sim-low tier: dk::OctDrawFile::showSky(); nearest named functions dk__OctDrawFile__drawModel / dk__OctDrawFile__drawSkyObject (2 of 2 in class dk::OctDrawFile)
00148a08	dk__OctDrawFile__drawRequestOneObject	likely	E3 sim-low tier: dk::OctDrawFile::drawRequestOneObject(dk::ObjDrawList*); nearest named functions dk__OctDrawFile__calcObjZ / dk__MapFile__getMapModelAddress (1 of 2 in class dk::OctDrawFile)
00148c50	dk__OctDrawFile__selectShadowGroup	likely	E3 sim-low tier: dk::OctDrawFile::selectShadowGroup(int, dk::Aabbox&, int&, int, dk::ObjDrawList**); nearest named functions dk__OctDrawFile__calcObjZ / dk__MapFile__getMapModelAddress (1 of 2 in class dk::OctDrawFile); calls dk::Aabbox::intersectInBox
00148e40	dk__OctDrawFile__drawShadowObject	likely	E3 sim-low tier: dk::OctDrawFile::drawShadowObject(dk::ObjDrawList*, dk::ObjDrawList**, int&); nearest named functions dk__OctDrawFile__calcObjZ / dk__MapFile__getMapModelAddress (1 of 2 in class dk::OctDrawFile); calls or is called by dk::OctDrawFile::drawObjectAll; called by dk::OctDrawFile::drawObjectAll
00148ef0	dk__OctDrawFile__drawShadowModel	likely	E3 sim-low tier: dk::OctDrawFile::drawShadowModel(dk::ObjDrawList**, int); nearest named functions dk__OctDrawFile__calcObjZ / dk__MapFile__getMapModelAddress (1 of 2 in class dk::OctDrawFile); calls or is called by dk::OctDrawFile::drawObjectAll, dk::OctDrawFile::occlusionCulling, dk::OctDrawFile::sethitTableAddress; called by dk::OctDrawFile::drawObjectAll; calls dk::OctDrawFile::occlusionCulling, dk::OctDrawFile::sethitTableAddress, kn::DrawParam::DrawParam +1
001491d8	dk__MapFile__MapFile	likely	E3 sim-med tier: dk::MapFile::MapFile(); nearest named functions dk__OctDrawFile__calcObjZ / dk__MapFile__getMapModelAddress (1 of 2 in class dk::MapFile)
001492d8	dk__MapFile__getPlxAddress	likely	E3 sim-rerun-med tier: dk::MapFile::getPlxAddress() const; nearest named functions dk__MapFile__getBopAddress / entry_get_78 (1 of 2 in class dk::MapFile); called by dk::Octree::create
001492e0	dk__MapFile__getPaxAddress	likely	E3 sim-rerun-med tier: dk::MapFile::getPaxAddress() const; nearest named functions dk__MapFile__getBopAddress / entry_get_78 (1 of 2 in class dk::MapFile); called by dk::Map::create
001493e8	dk__MapFile__setMapFile	likely	E3 sim-sib-med tier: dk::MapFile::setMapFile(char const*); nearest named functions dk__MapFile__buildMapFileName / dk__Area__readData (1 of 2 in class dk::MapFile)
00149428	dk__MapFile__readRequest	likely	E3 med tier: dk::MapFile::readRequest(); nearest named functions dk__MapFile__buildMapFileName / dk__Area__readData (1 of 2 in class dk::MapFile)
00149448	dk__MapFile__init	likely	E3 med tier: dk::MapFile::init(); nearest named functions dk__MapFile__buildMapFileName / dk__Area__readData (1 of 2 in class dk::MapFile)
00149bd0	dk__MapFile__exit	likely	E3 med tier: dk::MapFile::exit(); nearest named functions dk__MapFile__buildMapFileName / dk__Area__readData (1 of 2 in class dk::MapFile)
00149be8	dk__Area__setMapFile	likely	E3 sim-rerun2-med tier: dk::Area::setMapFile(char const*); nearest named functions dk__MapFile__buildMapFileName / dk__Area__readData (1 of 2 in class dk::Area)
00149cb8	dk__Area__start	likely	E3 med tier: dk::Area::start(); nearest named functions dk__Area__init / dk__Field__WorldMapStart (1 of 2 in class dk::Area)
00149db8	dk__Area__exit	likely	E3 sim-sandwich tier: dk::Area::exit(); nearest named functions dk__Area__init / dk__Field__WorldMapStart (1 of 2 in class dk::Area); called by AREA::Exit
00149de0	dk__Area__cacheBuffDestroy	likely	E3 med tier: dk::Area::cacheBuffDestroy(AREA const*); nearest named functions dk__Area__init / dk__Field__WorldMapStart (1 of 2 in class dk::Area)
00149ec0	dk__Area__finalizer	likely	E3 high tier: dk::Area::finalizer(AREA const*); nearest named functions dk__Area__init / dk__Field__WorldMapStart (1 of 2 in class dk::Area); called by AREA::Exit
0014a9a0	dk__Fade__fadeSetup	likely	E3 high tier: dk::Fade::fadeSetup(unsigned int); nearest named functions clear_fields_244_260 / dk__Fade__fadeOut (1 of 2 in class dk::Fade); calls dk::RectBase::setGsAlpha, dk::RectParamBase::setColor
0014aa80	dk__Fade__fadeIn	likely	E3 high tier: dk::Fade::fadeIn(unsigned int, bool); nearest named functions dk__Fade__fadeOut / dk__getAllFade (1 of 2 in class dk::Fade); called by Ti::MGHachimitsu::run_command, YS::EVENT::phase_end, YS::EVENT::phase_fadein +11
0014acd8	dk__allFadeDisable	likely	E3 med tier: dk::allFadeDisable(); nearest named functions dk__getWideMaskBeforeFade / obj_init_fields_14b150 (1 of 2 in class dk); called by Tz::CmGra::Init
0014ace8	dk__allFadeEnable	likely	E3 sim-low tier: dk::allFadeEnable(); nearest named functions dk__getWideMaskBeforeFade / obj_init_fields_14b150 (1 of 2 in class dk); called by Tz::CmGra::Exit
0014ad20	dk__createFadeTask	likely	E3 sim-low tier: dk::createFadeTask(); nearest named functions dk__getWideMaskBeforeFade / obj_init_fields_14b150 (1 of 2 in class dk); calls TASK_MANAGER::create_task
0014ad58	dk__initWide	likely	E3 sim-high tier: dk::initWide(); nearest named functions dk__getWideMaskBeforeFade / obj_init_fields_14b150 (1 of 2 in class dk); calls dk::RectParamBase::setWidthHeight, dk::RectParamBase::setXY
0014ae10	dk__createFieldFadeTask	likely	E3 sim-high tier: dk::createFieldFadeTask(); nearest named functions dk__getWideMaskBeforeFade / obj_init_fields_14b150 (1 of 2 in class dk); called by dk::Field::init; calls FIELD::CreateTask, clear_fields_244_260
001515b0	dk__TIMER__forceLeave	likely	E3 sim-low tier: dk::TIMER::forceLeave(); nearest named functions dk__TIMER__close / scale_ratio_2888_2880 (1 of 2 in class dk::TIMER); calls or is called by dk::TIMER::update; called by dk::TIMER::update; calls dk::Obj2D::leave, u_call4_00139d78
00154b18	dk__GAUGE_ENEMY__end	likely	E3 sim-low tier: dk::GAUGE_ENEMY::end(); nearest named functions dk__GAUGE_ENEMY__update / dk__GAUGE_ENEMY__cure (2 of 2 in class dk::GAUGE_ENEMY); calls or is called by dk::GAUGE_ENEMY::create; called by dk::GAUGE_ENEMY::create; calls dk::Obj2D::setLocalPauseGroup
00158920	dk__ScopeCamera__setTargetPos	likely	E3 sim-rerun-med tier: dk::ScopeCamera::setTargetPos(kn::FVector const&); nearest named functions YS__LIGHT__fadein / dk__ScopeCamera__destroy (1 of 2 in class dk::ScopeCamera); called by YS::trap_camera_set_scope_target_pos
00159368	dk__OctCollFile__calcOnPos	likely	E3 sim-med tier: dk::OctCollFile::calcOnPos(unsigned short, dk::CollisionParam*, kn::FVector const&); nearest named functions dk__LightCycleCamera__create / dk__TalkCamera__update (0 of 2 in class dk::OctCollFile); called by dk::ObjCamera::update; calls Tz::MenuCursor::GetInputState, YS::OBJ::get_pos
00159790	dk__TalkCamera__calcCamera	likely	E3 high tier: dk::TalkCamera::calcCamera(dk::ObjCamera*); nearest named functions dk__LightCycleCamera__create / dk__TalkCamera__update (1 of 2 in class dk::TalkCamera); calls YS::MATH::FixRadian, YS::OBJ::get_pos, YS::TARGET::make_talk_camera_collision +3
00159c20	dk__TalkCamera__destroy	likely	E3 med tier: dk::TalkCamera::destroy(); nearest named functions dk__TalkCamera__ensureTask / dk__TargetCamera__getTargetPos (1 of 2 in class dk::TalkCamera); calls FIELD::CreateTask, to_161f48_arg1
0015a708	dk__TargetCamera__destroy	likely	E3 sim-high tier: dk::TargetCamera::destroy(); nearest named functions dk__TargetCamera__change / dk__BlindCollision__init (1 of 2 in class dk::TargetCamera); called by worldmap::LockOnCamera::end
0015b7f8	dk__RadarRect__createRect	likely	E3 med tier: dk::RadarRect::createRect(); nearest named functions dk__Radar__create / dk__RadarRect__updateRect (1 of 2 in class dk::RadarRect); called by dk::Radar::create
0015c6d0	dk__Ray__intersectPolygon	likely	E3 sim-med tier: dk::Ray::intersectPolygon(dk::Polygon&, dk::Plane const&, kn::FVector&) const; nearest named functions dk__ObjEntry__hide / dk__MapColor__setFogFar (0 of 2 in class dk::Ray); called by dk::Octree::create
0015d2e8	dk__EventCamera__lookAt	likely	E3 med tier: dk::EventCamera::lookAt(kn::FVector const&, kn::FVector const&, float, float, kn::Projection::WorH, bool, bool, bool); nearest named functions dk__EventCamera__resetEventInterpolation / dk__KeyHoleJumpEffect__jumpEffectOut_task (1 of 2 in class dk::EventCamera); called by sa::EVENT::camera_ctrl; calls YS::MATH::FixRadian, dk::ObjCamera::collision_2, kn::Camera::lookAtRoll +4
0015de98	dk__Glow__create	likely	E3 sim-sib-med tier: dk::Glow::create(); nearest named functions dk__KeyHoleJumpEffect__in / dk__Glow__destroy (1 of 2 in class dk::Glow)
0015df68	dk__Glow__createArea	likely	E3 med tier: dk::Glow::createArea(); nearest named functions dk__KeyHoleJumpEffect__in / dk__Glow__destroy (1 of 2 in class dk::Glow); calls or is called by dk::Glow::on; calls YS::AREAINFO::IsGlow, dk::Glow::on, u_tail0_0015e038
0015ef38	dk__Map__getModelObj	likely	E3 sim-low tier: dk::Map::getModelObj(); nearest named functions dk__Map__getPax / dk__Map__setAnimationSpeedRatio (2 of 2 in class dk::Map)
00161538	dk__Motion__initMotionTime	likely	E3 sim-low tier: dk::Motion::initMotionTime(); nearest named functions dk__Motion__dtor / dk__Motion__calc (2 of 2 in class dk::Motion)
00161770	dk__Motion__setBoundingBox	likely	E3 sim-low tier: dk::Motion::setBoundingBox(); nearest named functions dk__Motion__addTime / dk__Camera__setNoKick (1 of 2 in class dk::Motion); calls or is called by dk::Motion::start; called by dk::Motion::start; calls dk::Aabbox::set
001620a8	dk__Camera__createMultiCameraTask	likely	E3 med tier: dk::Camera::createMultiCameraTask(); nearest named functions dk__Camera__isMultiCrossFade / vec3_dot_plus_scale (1 of 2 in class dk::Camera); calls or is called by dk::Camera::crossFadeStartTask; called by dk::Camera::crossFadeStartTask; calls FIELD::CreateTask, kn::setCameraMulti
00164578	dk__OctCollFile__collisionSphere	likely	E3 sim-sandwich tier: dk::OctCollFile::collisionSphere(dk::CollisionParam*, dk::Sphere&, float, unsigned short, int&, kn::FVector const&); nearest named functions dk__OctCollFile__collideWithWorld / dk__OctCollFile__collisionSphere_2 (2 of 2 in class dk::OctCollFile); calls or is called by dk::OctCollFile::collideWithWorld, dk::OctCollFile::collisionSphere_2; called by dk::OctCollFile::collisionSphere_2; calls dk::Aabbox, dk::OctCollFile::collideWithWorld
00164c70	dk__OctCollFile__setMatrix	likely	E3 sim-low tier: dk::OctCollFile::setMatrix(kn::FMatrix const&); nearest named functions dk__OctCollFile__collisionSphere_2 / dk__OctCollFile__getDanglePoint (2 of 2 in class dk::OctCollFile); calls or is called by dk::OctCollFile::getDanglePoint; called by dk::OctCollFile::getDanglePoint
00165f70	dk__OctCollFile__selectOcclusionFrustum	likely	E3 sim-med tier: dk::OctCollFile::selectOcclusionFrustum(kn::FVector&, dk::OcclusionFrustum*, int&, dk::ViewFrustum&); nearest named functions dk__ObjOcc__each / gs_load_image (0 of 2 in class dk::OctCollFile); calls or is called by dk::OctCollFile::createPolygon; called by dk::Octree::buildOcclusionFrustum, pppGetBbox; calls dk::OctCollFile::createPolygon, mat4_transform_vecs
001665d8	dk__Tim2__getWidthHeight	likely	E3 sim-med tier: dk::Tim2::getWidthHeight(void*, int&, int&, unsigned int&, unsigned int&, int&, int&); nearest named functions dk__ObjOcc__each / gs_load_image (0 of 2 in class dk::Tim2)
00166da8	__sti___9_model_cpp_9c2e5057	likely	E3 sim-med tier: __sti___9_model_cpp_9c2e5057; nearest named functions int_div_float / iop_load_module (0 of 2 in class ::sti)
00167658	YS__PAD__clear	likely	E3 sim-sib-med tier: YS::PAD::clear(unsigned long long); nearest named functions pad_set_repeat_timing / pad_update_button_state (0 of 2 in class YS::PAD); called by Tz::MenuBase::SavePadInit, pad_lock, pad_read_port +3
00169398	YS__OBJ__OBJ	likely	E3 sim-high tier: YS::OBJ::OBJ(unsigned int, YS::OBJENTRY const*, unsigned int, kn::FVector const&, float); nearest named functions YS__AreaFinalizer / YS__OBJ__get_entry_id (1 of 2 in class YS::OBJ); called by YS::PRIZEBOX::PRIZEBOX
0016a108	YS__MOTIONSET__get_motion	likely	E3 sim-rerun2-med tier: YS::MOTIONSET::get_motion(int) const; nearest named functions YS__OBJ__get_weight / YS__OBJ__start_vm (0 of 2 in class YS::MOTIONSET)
0016a2e0	YS__OBJ__destroy	likely	E3 sim-low tier: YS::OBJ::destroy(); nearest named functions clear_15_words_at1976 / YS__OBJ___OVR__destroy (0 of 2 in class YS::OBJ); calls or is called by YS::OBJ::DestroyTask; called by YS::FRIEND::_OVR_force_destroy, YS::OBJ::DestroyTask, YS::WEAPON::force_destroy
0016c168	YS__OBJ__footstep	likely	E3 sim-low tier: YS::OBJ::footstep(int); nearest named functions YS__OBJ__get_face / YS__OBJ__collect_collisions18 (2 of 2 in class YS::OBJ); calls or is called by YS::OBJ::get_ground, YS::OBJ::get_part_num, YS::OBJ::get_pos; called by YS::ACTION_IDLE::control; calls YS::OBJ::get_ground, YS::OBJ::get_part_num, YS::OBJ::get_pos +2
0016cc18	YS__VM__syscallback	likely	E3 sim-low tier: YS::VM::syscallback(int, BD_VALUE*, int, YS::VM*); nearest named functions YS__VM__call / YS__VM__callback (2 of 2 in class YS::VM); calls or is called by YS::VM::callback, YS::VM::ctor, YS::VM::dtor; called by YS::VM::callback; calls YS::VM::ctor, YS::VM::dtor, YS::VM::exec +1
0016d968	gm__GUMI__GetPlaneInfo	likely	E3 sim-med tier: gm::GUMI::GetPlaneInfo(int, int, kn::FMatrix const&, kn::FVector const&); nearest named functions trap_vector_angle / trap_vector_dot_normalized (0 of 2 in class gm::GUMI); calls fmatrix_set_identity
0016e3e0	YS__trap_effect_dir	likely	E3 sim-low tier: YS::trap_effect_dir(BD_VALUE*); nearest named functions YS__trap_effect_fadeout / YS__trap_effect_set_color (2 of 2 in class YS); calls atexit, fmatrix_set_identity, kn::FMatrix::rotateXYZ +1
0016fab0	YS__CACHE_BUFF__SetPlayerBlockSize	likely	E3 sim-low tier: YS::CACHE_BUFF::SetPlayerBlockSize(int, int); nearest named functions set_table_word / YS__CACHE_BUFF__heap_alloc (1 of 2 in class YS::CACHE_BUFF)
00170e18	YS__CACHE_BUFF__GetFree	likely	E3 sim-low tier: YS::CACHE_BUFF::GetFree(); nearest named functions YS__CACHE_BUFF__WaitFlush / YS__CACHE_BUFF__Dump (2 of 2 in class YS::CACHE_BUFF); calls or is called by YS::CACHE_BUFF::Flush; called by YS::CACHE_BUFF::Flush
00170f98	YS__trap_sysobj_appear	likely	E3 sim-low tier: YS::trap_sysobj_appear(BD_VALUE*); nearest named functions YS__trap_sysobj_is_exist / YS__trap_sysobj_moveto (2 of 2 in class YS); calls YS::OBJENTRY::Appear, atexit
00172368	YS__trap_obj_hover	likely	E3 sim-low tier: YS::trap_obj_hover(BD_VALUE*); nearest named functions YS__trap_obj_flyjump / YS__trap_obj_is_hover (2 of 2 in class YS); calls YS::OBJ::hover
001734b0	YS__trap_bg_set_uvscroll_speed_task	likely	E3 sim-low tier: YS::trap_bg_set_uvscroll_speed_task(TASK*); nearest named functions YS__trap_bg_set_belt_conveyor / YS__trap_bg_set_uvscroll_speed (2 of 2 in class YS); calls TASK::kill, kn::ModelObj::setAnimationSpeedRatio
00173918	YS__trap_obj_get_moved	likely	E3 sim-sandwich tier: YS::trap_obj_get_moved(BD_VALUE*); nearest named functions YS__trap_obj_is_air / YS__trap_obj_is_motion_in_loop (2 of 2 in class YS); calls atexit
00173e38	YS__trap_obj_act_shout	likely	E3 sim-low tier: YS::trap_obj_act_shout(BD_VALUE*); nearest named functions YS__trap_obj_move_request / YS__trap_obj_star (2 of 2 in class YS)
00175108	YS__trap_sheet_set_element_rate	likely	E3 sim-sandwich tier: YS::trap_sheet_set_element_rate(BD_VALUE*); nearest named functions YS__trap_sheet_add_munny / YS__trap_sheet_attack_level (2 of 2 in class YS)
00175328	YS__trap_prize_appear_num	likely	E3 sim-sandwich tier: YS::trap_prize_appear_num(BD_VALUE*); nearest named functions YS__trap_prize_num_ca / YS__trap_tutorial_pause (2 of 2 in class YS)
00177540	YS__PARTY__get_weapon_matrix	likely	E3 sim-low tier: YS::PARTY::get_weapon_matrix(int, kn::FMatrix&); nearest named functions YS__PARTY__exec_hook / YS__PARTY__appear_weapon (2 of 2 in class YS::PARTY); calls or is called by YS::PARTY::_OVR_initialize; called by YS::PARTY::_OVR_initialize
0017aad0	__sti___10_action_cpp_23cfd07e	likely	E3 sim-high tier: __sti___10_action_cpp_23cfd07e; nearest named functions table_word_get / YS__COMMAND__clear (0 of 2 in class ::sti); calls obj_init_with_floats, set_vtbl_362d20
0017ec30	YS__MOTION__hook	likely	E3 sim-low tier: YS::MOTION::hook(int); nearest named functions YS__MOTION__free_mset / YS__MOTION__id_to_num (2 of 2 in class YS::MOTION); calls or is called by YS::MOTION::id_to_num; called by YS::trap_obj_check_flag; calls YS::MOTION::id_to_num, YS::MOTIONSET::is_player
0017fd20	YS__MOTION__is_magic_exec	likely	E3 sim-low tier: YS::MOTION::is_magic_exec(); nearest named functions YS__MOTION__calc / YS__MOTION__sync (2 of 2 in class YS::MOTION); called by YS::ACTION_LKDASH::check_cancel
00180e28	YS__MOTION__exec_effect	likely	E3 sim-low tier: YS::MOTION::exec_effect(); nearest named functions YS__MOTION__link_effect / YS__PROGRESS__Read (1 of 2 in class YS::MOTION); calls or is called by YS::MOTION::exec; called by YS::MOTION::exec; calls ryj::EFFECT::is_alive
00182838	YS__UNIT__UNIT	likely	E3 sim-rerun-med tier: YS::UNIT::UNIT(unsigned int, void*, bool); nearest named functions pool_alloc / YS__UNIT__activate (1 of 2 in class YS::UNIT)
00182910	YS__UNIT__ReadRequest_2	likely	E3 sim-rerun-med tier: YS::UNIT::ReadRequest(); nearest named functions pool_alloc / YS__UNIT__activate (1 of 2 in class YS::UNIT)
001881f8	YS__ACT__push	likely	E3 sim-low tier: YS::ACT::push(char const*); nearest named functions YS__ACT__pri_start / YS__ACT__child_push (2 of 2 in class YS::ACT); calls or is called by YS::ACT::child_push; called by YS::ACT::child_push
00188398	YS__ACT__wedge	likely	E3 sim-low tier: YS::ACT::wedge(char const*); nearest named functions YS__ACT__callback / YS__ACT__is_exist (2 of 2 in class YS::ACT); calls or is called by YS::ACT::callback, YS::ACT::listen, YS::ACT::start; called by YS::ACT::callback, YS::ACT::listen, YS::ACT::start +1
00188a28	YS__PARTRAM__add_item	likely	E3 sim-low tier: YS::PARTRAM::add_item(int); nearest named functions YS__PARTRAM__set_item_max / YS__PARTRAM__recharge (2 of 2 in class YS::PARTRAM); called by YS::ITEM::Get
00189068	YS__SAVERAM_BATTLE__get_kill_count_pt	likely	E3 sim-low tier: YS::SAVERAM_BATTLE::get_kill_count_pt(int); nearest named functions YS__SAVERAM_BATTLE__get_partram / YS__SAVERAM_BATTLE__inc_kill_count (2 of 2 in class YS::SAVERAM_BATTLE); calls or is called by YS::SAVERAM_BATTLE::inc_kill_count; called by Tz::JmInfo::FindDefeatCount, YS::SAVERAM_BATTLE::inc_kill_count
00190a80	YS__TARGET__search_revenge	likely	E3 sim-low tier: YS::TARGET::search_revenge(YS::OBJ*); nearest named functions YS__TARGET__SetBeforePlayer / YS__TARGET__search_lockon (2 of 2 in class YS::TARGET); calls or is called by YS::TARGET::set_obj; calls YS::PRIORITYTARGET::set, YS::TARGET::set_obj, get_byte74
00191a38	YS__STATUS__StopEnd	likely	E3 sim-sandwich tier: YS::STATUS::StopEnd(); nearest named functions YS__STATUS__StopStart / YS__STATUS__IsDisableZone (2 of 2 in class YS::STATUS); called by sa::EVENT::set_bin_seq_obj_pause
001920f0	YS__MESSAGE__GetData	likely	E3 sim-low tier: YS::MESSAGE::GetData(int); nearest named functions u_tail4_00192048 / YS__MESSAGE__GetFilename (1 of 2 in class YS::MESSAGE); calls or is called by YS::MESSAGE::Sprintf; called by u_tail4_00192048; calls YS::MESSAGE::Sprintf
00192818	YS__MESSAGE___get_page_size	likely	E3 sim-low tier: YS::MESSAGE::_get_page_size(YS::FONT const*, YS::MESSAGE::STYLE&, YS::MESSAGE::SIZE&) const; nearest named functions to_192528 / YS__MESSAGE__get_line_length (1 of 2 in class YS::MESSAGE); called by YS::MESSAGEDRAW::draw_line; calls to_192528
00194468	YS__OBJ__show_shadow	likely	E3 sim-low tier: YS::OBJ::show_shadow(); nearest named functions YS__OBJ__is_mirror / YS__OBJ__set_parts_color (2 of 2 in class YS::OBJ); called by Ts::trap_obj_set_scissoring, kn::Stitch::end_limit, sa::EVENT::set_kage_seq
001948c0	YS__AREAINFO__IsMonochrome	likely	E3 sim-sandwich tier: YS::AREAINFO::IsMonochrome(int, int); nearest named functions YS__AREAINFO__IsIndoor / YS__AREAINFO__IsNoShadow (2 of 2 in class YS::AREAINFO); called by dk::Monochrome::exit, dk::Monochrome::init
00196328	YS__WORLDPOINT__GetArea	likely	E3 sim-low tier: YS::WORLDPOINT::GetArea(int); nearest named functions YS__WORLDPOINT__SysInit / YS__WORLDPOINT__AreaToNum (2 of 2 in class YS::WORLDPOINT)
00197ea8	__sti___9_event_cpp_66d8e5fe	likely	E3 med tier: __sti___9_event_cpp_66d8e5fe; nearest named functions YS__EVENT__ContinueControlOff / YS__STDOBJ__STDOBJ_base (0 of 2 in class ::sti)
00198aa8	YS__STDOBJ__play_singleton_se	likely	E3 sim-sandwich tier: YS::STDOBJ::play_singleton_se(int, int, int); nearest named functions YS__STDOBJ__reset_command_image / YS__STDOBJ__motion_attack_on (2 of 2 in class YS::STDOBJ); called by YS::ANMATR::CheckRangeCallback
001991a8	YS__SIGNAL__Call	likely	E3 sim-low tier: YS::SIGNAL::Call(int, int); nearest named functions event_slot_static_init_destruct / YS__SIGNAL__Init (1 of 2 in class YS::SIGNAL); called by Ti::MGHachimitsu::run_command, Ti::MGOarashiPlayer::_OVR_exec_command_player, Ts::SKATEBOARDSCORE::add_count +19; calls SHOP::StartMenu, Tz::SubMenu::Start, YS::OBJ::SearchBySerial
0019ab80	YS__UNIT_GROUP__init_signal	likely	E3 sim-low tier: YS::UNIT_GROUP::init_signal(); nearest named functions YS__UNIT_GROUP__leave_enemy / YS__UNIT_GROUP__repeat (2 of 2 in class YS::UNIT_GROUP); calls or is called by YS::UNIT_GROUP::dead_enemy, YS::UNIT_GROUP::leave_enemy; called by YS::UNIT_GROUP::dead_enemy, YS::UNIT_GROUP::leave_enemy
0019b3d0	YS__UNIT_GROUP__get_in_rtn_appeal_zone	likely	E3 sim-low tier: YS::UNIT_GROUP::get_in_rtn_appeal_zone(kn::FVector&); nearest named functions YS__UNIT_GROUP__get_path_by_id / YS__UNIT_GROUP__appear_npc (2 of 2 in class YS::UNIT_GROUP); called by YS::NPC::check_in_zone
0019c158	YS__OBJ__is_entry_fly	likely	E3 sim-low tier: YS::OBJ::is_entry_fly(); nearest named functions YS__OBJ__can_land / YS__OBJ__is_straddle (2 of 2 in class YS::OBJ)
0019c590	YS__OBJ__is_hide_shadow	likely	E3 sim-low tier: YS::OBJ::is_hide_shadow(); nearest named functions YS__OBJ__is_disable_rc / YS__OBJ__is_hide (2 of 2 in class YS::OBJ); calls or is called by YS::OBJ::is_hide, YS::OBJ::is_stop; called by YS::OBJ::is_hide, YS::OBJ::is_stop; calls YS::SUMMON::GetMode
001a0678	YS__trap_score_update	likely	E3 sim-sandwich tier: YS::trap_score_update(BD_VALUE*); nearest named functions YS__trap_mission_set_combo_counter_warning_se / YS__trap_score_get (2 of 2 in class YS); calls YS::SCORE::update
001a2438	YS__SHEET__set_element_rate	likely	E3 sim-low tier: YS::SHEET::set_element_rate(int, int); nearest named functions YS__SHEET__adjust_combo_damage / count_div4_compare (1 of 2 in class YS::SHEET)
001a34e0	YS__ITEM__ReduceBackyard	likely	E3 sim-low tier: YS::ITEM::ReduceBackyard(int, int); nearest named functions YS__ITEM__Reduce / Tz::JmInfo::HasAnsemEntry (1 of 2 in class YS::ITEM); calls or is called by YS::ITEM::Reduce; called by YS::ITEM::Reduce, YS::PARTRAM::recharge; calls YS::ITEM_TABLE::Get
001a3958	OvlShop__ItemShop__GetStockItem	likely	E3 sim-med tier: OvlShop::ItemShop::GetStockItem(); nearest named functions YS__ITEM__GetForm / YS__EFFECT__Read (0 of 2 in class OvlShop::ItemShop); called by YS::ITEM::GetForm; calls YS::ITEM_TABLE::Each
001a89f0	YS__MEMBER__TABLE__InitArea_2	likely	E3 sim-rerun-med tier: YS::MEMBER::TABLE::InitArea(); nearest named functions YS__MEMBER__TABLE__InitArea / get_data_1c7cc10 (1 of 2 in class YS::MEMBER::TABLE); calls or is called by YS::MEMBER::TABLE::InitArea; called by YS::AreaInit; calls YS::MEMBER::TABLE::InitArea
001b1b58	YS__MOTION__get_trans_direct	likely	E3 sim-med tier: YS::MOTION::get_trans_direct(float); nearest named functions YS__LIGHT__destroy / YS__LIGHT__set_color (0 of 2 in class YS::MOTION); called by YS::LIGHT::Exec; calls YS::FADE::exec
001b24c8	YS__VACUUM__Exit	likely	E3 sim-med tier: YS::VACUUM::Exit(); nearest named functions YS__OBJ__prepare_hop / YS__ACTION_CARPET__jump (0 of 2 in class YS::VACUUM); called by YS::AreaExit; calls AREA::Free
001ba340	YS__ITEM_EFFECT__exec	likely	E3 sim-high tier: YS::ITEM_EFFECT::exec(); nearest named functions YS__ITEM_EFFECT / gb__GOAL_EVENT__key_start (0 of 2 in class YS::ITEM_EFFECT)
001baa58	YS__MISSION__MISSION	likely	E3 sim-high tier: YS::MISSION::MISSION(int, char const*); nearest named functions item_effect_static_init / YS__MISSION__prepare (1 of 2 in class YS::MISSION); calls or is called by YS::MISSION::OptionInit, YS::MISSION::Start; called by YS::MISSION::Start; calls YS::CACHE_BUFF::ReadRequest, YS::LIMIT_TABLE::is_summon, YS::MISSION2D::init +4
001bfda0	YS__PARTS_COLOR__make_draw_color	likely	E3 sim-med tier: YS::PARTS_COLOR::make_draw_color(YS::COLOR const&); nearest named functions YS__PARTS_COLOR__get_work / YS__ATTACK_CHECK__Init (1 of 2 in class YS::PARTS_COLOR); called by YS::OBJ::draw; calls YS::FADE::exec
001c6400	YS__DEADREQUEST__Dead	likely	E3 sim-med tier: YS::DEADREQUEST::Dead(); nearest named functions D_001c6108 / YS__CROWD_M_EX760__ActionAppear (0 of 2 in class YS::DEADREQUEST); called by D_001c6108
001c6f10	YS__PRIZEOBJ__appear	likely	E3 sim-med tier: YS::PRIZEOBJ::appear(YS::PRIZEEFFECT::PARAM const*, kn::FVector const&, bool (*)(YS::MASSEFFECT*)); nearest named functions YS__MASSEFFECT__MANAGER__exec_zsort / YS__PRIZEEFFECT__PRIZEEFFECT (0 of 2 in class YS::PRIZEOBJ); calls YS::SIZEBLOCK::alloc
001c71b8	YS__PAD__make_trigger	likely	E3 sim-med tier: YS::PAD::make_trigger(unsigned long long); nearest named functions YS__PRIZEEFFECT__Init / u_call4_001c73e0 (0 of 2 in class YS::PAD)
001cd4c0	YS__CONTINUE__Save	likely	E3 sim-low tier: YS::CONTINUE::Save(); nearest named functions YS__CONTINUE__Load / YS__PRIORITYTARGET__clear (1 of 2 in class YS::CONTINUE); calls YS::MISSION::IsExec
001d1720	YS__MISSION2D__deactivate	likely	E3 sim-low tier: YS::MISSION2D::deactivate(); nearest named functions YS__MISSION2D__activate / YS__MISSION2D__check_warning (2 of 2 in class YS::MISSION2D); called by YS::MISSION_COUNT::set, YS::MISSION_GAUGE::set
001d1760	YS__MISSION2D__set_param	likely	E3 sim-low tier: YS::MISSION2D::set_param(int, int, int); nearest named functions YS__MISSION2D__activate / YS__MISSION2D__check_warning (2 of 2 in class YS::MISSION2D); calls or is called by YS::MISSION2D::check_warning; called by YS::MISSION2D::check_warning
001d5470	YS__MISSION_CAMERA__set	likely	E3 sim-low tier: YS::MISSION_CAMERA::set(YS::BINARC const*, YS::CODE const*); nearest named functions YS__MISSION_TABLE__Init / YS__MISSION_CAMERA__start (1 of 2 in class YS::MISSION_CAMERA); called by YS::MISSION::CodeParser; calls YS::IMAGE_DATA::set_by_bar, bar_find_nth
001d5730	YS__MOTION__end	likely	E3 sim-med tier: YS::MOTION::end(); nearest named functions YS__SINGLETON_SE__dtor / YS__SINGLETON_SE__exec (0 of 2 in class YS::MOTION); called by YS::SINGLETON_SE::dtor, YS::SINGLETON_SE::exec; calls SOUND::destroySe
001d5bb8	YS__FORM_LEVEL__GetTable	likely	E3 sim-low tier: YS::FORM_LEVEL::GetTable(int, YS::FORMRAM const*); nearest named functions sys_table_set_fmlv / YS__FORM_LEVEL__GetSummonTable (1 of 2 in class YS::FORM_LEVEL); calls Tz::JmInfo::HasAnsemEntry, YS::ITEM::FormToItem
001d7e00	YS__ENEMYBASE___OVR_initialize	likely	E3 sim-low tier: YS::ENEMYBASE::_OVR_initialize(); nearest named functions YS__ENEMYBASE__ENEMYBASE / YS__ENEMYBASE___OVR__dead (1 of 2 in class YS::ENEMYBASE); calls YS::STDOBJ::_OVR_initialize; slot 2 of D_00350ce0[34] (data_003509b0.c)
001db510	YS__ZONE__calc_rtn_action_point	likely	E3 sim-low tier: YS::ZONE::calc_rtn_action_point(kn::FVector&); nearest named functions YS__ZONE__Create / sys_table_set_enmp (1 of 2 in class YS::ZONE); called by YS::NPC::RTN_ACTION::lot
001dccc8	ryj__EFFECT__is_delete	likely	E3 sim-low tier: ryj::EFFECT::is_delete(); nearest named functions ryj__EFFECT__is_draw / ryj__EFFECT__TexCommonLoaded (2 of 2 in class ryj::EFFECT); calls or is called by ryj::EFFECT::Calc; called by ryj::EFFECT::Calc
001dcfb0	ryj__EFFECT__Free	likely	E3 sim-med tier: ryj::EFFECT::Free(unsigned int); nearest named functions ryj__menu_free_effect_callback / ryj__EFFECT__Create (1 of 2 in class ryj::EFFECT); calls or is called by ryj::EFFECT::free; calls ryj::EFFECT::free
001e0fe8	ryj__LASER__explosion	likely	E3 sim-low tier: ryj::LASER::explosion(); nearest named functions ryj__LASER__attack / ryj__LASER__strike (2 of 2 in class ryj::LASER)
001e1e40	ryj__LAST_XEMNUS_LASER__exec_attack	likely	E3 sim-low tier: ryj::LAST_XEMNUS_LASER::exec_attack(); nearest named functions ryj__LAST_XEMNUS_LASER__setup / ryj__LAST_XEMNUS_LASER__LAST_XEMNUS_LASER (2 of 2 in class ryj::LAST_XEMNUS_LASER); calls SOUND::createSe, ryj::LASER::attack
001e2450	ryj__LAST_XEMNUS_LASER__sort_pos_list	likely	E3 sim-low tier: ryj::LAST_XEMNUS_LASER::sort_pos_list(kn::FVector*, int); nearest named functions ryj__LAST_XEMNUS_LASER__setup / ryj__LAST_XEMNUS_LASER__LAST_XEMNUS_LASER (2 of 2 in class ryj::LAST_XEMNUS_LASER); calls kn::getCamera
001e3690	pppGetPdata	likely	E3 sim-med tier: pppGetPdata(_pppMngSt*); nearest named functions ppp_counted_list_skip / pppMoveDpd (0 of 2 share its name prefix); called by pppStartPartMng; calls ppp_counted_list_items
001e4320	dpd_set_monochrome_rsd_data	likely	E3 sim-med tier: dpd_set_monochrome_rsd_data(int*); nearest named functions pppMoveDpd / obj_clear_header (0 of 2 share its name prefix); calls ryj_assert_fail_msg
001e4e18	pppInitDpd	likely	E3 sim-med tier: pppInitDpd(char*); nearest named functions pppMoveDpd / obj_clear_header (0 of 2 share its name prefix)
001e8330	pppRunPartDraw	likely	E3 sim-med tier: pppRunPartDraw(_pppMngSt*, int); nearest named functions pppMovePdt / pppGetRotMatrixXYZ (0 of 2 share its name prefix)
001e8ac8	pppRunPartExec	likely	E3 sim-med tier: pppRunPartExec(_pppMngSt*); nearest named functions pppMovePdt / pppGetRotMatrixXYZ (0 of 2 share its name prefix); calls pppCreatePObject; strings "pdv != NULL"
001f1870	get_st_2	likely	E3 sim-rerun2-med tier: get_st(PEiDrawShipoly*, float*, float*, float*, float*); nearest named functions pppMatrixLoopZYX / pppEiDrawShipolyDes (0 of 2 share its name prefix)
001f1978	drawShipoly	likely	E3 sim-rerun2-high tier: drawShipoly; nearest named functions pppMatrixLoopZYX / pppEiDrawShipolyDes (0 of 2 share its name prefix); calls dma_wait_and_send
001f25d0	drawDistShipoly	likely	E3 sim-rerun2-high tier: drawDistShipoly; nearest named functions pppMatrixLoopZYX / pppEiDrawShipolyDes (0 of 2 share its name prefix); calls dma_wait_and_send
001f5f10	pppKeBornRnd3_Born	likely	E3 sim-sandwich tier: pppKeBornRnd3_Born; nearest named functions pppKeBornRnd2 / pppKeBornRnd3 (2 of 2 share its name prefix); calls KeVu0CopyVecXYZ, pppCreatePObject, sceVu0ApplyMatrix +2
001f7e90	op_shape_draw	likely	E3 sim-med tier: op_shape_draw(tagOSHAPE_VU1*, OSHAPE_IN*, int); nearest named functions pppKeMdlDttDraw / pppKeShpTail (0 of 2 share its name prefix); called by pppKeMdlDttDraw
002223f0	calc_3	likely	E3 sim-med tier: calc(VRyjMegaBirthModelFilter*, PRyjMegaBirthModelFilter*, _PARTICLE_DATA*, VColor*, _PARTICLE_COLOR*); nearest named functions KeThCp_Init / KeVu0RndI (0 of 2 share its name prefix); calls ::subdf3, ::truncdfsf2, atan +2
00225328	sa__EVENT__set_bgm_volume_continue	likely	E3 sim-low tier: sa::EVENT::set_bgm_volume_continue(sa::BIN_SEQ_BGM&, TASK*); nearest named functions sa__VIEWER__isMusicalInputAllOk / sa__EVENT__set_bgm_seq (1 of 2 in class sa::EVENT); calls or is called by sa::EVENT::event_file; called by sa::EVENT::event_file
00228518	sa__MUSICAL_CLEAR__startClear	likely	E3 sim-low tier: sa::MUSICAL_CLEAR::startClear(); nearest named functions sa__MUSICAL_CLEAR__destroy / sa__MUSICAL_GAUGE4__create (1 of 2 in class sa::MUSICAL_CLEAR); called by sa::MUSICAL::result; calls YI::SEQUENCE, sa::VIEWER::callMusicalSe
00228590	sa__MUSICAL_CLEAR__startFailed	likely	E3 sim-low tier: sa::MUSICAL_CLEAR::startFailed(); nearest named functions sa__MUSICAL_CLEAR__destroy / sa__MUSICAL_GAUGE4__create (1 of 2 in class sa::MUSICAL_CLEAR); called by sa::MUSICAL::result; calls ErrorRaise, YI::SEQUENCE, sa::VIEWER::callMusicalSe
0022acf8	sa__MUSICAL_INPUT__close	likely	E3 sim-low tier: sa::MUSICAL_INPUT::close(); nearest named functions sa__MUSICAL_INPUT__update / sa__MUSICAL_INPUT__scorePrint (2 of 2 in class sa::MUSICAL_INPUT); calls dk::Obj2D::leave; slot 7 of D_0035e238[18] (data_0035e020.c)
0022b948	sa__MUSICAL_2D__exit	likely	E3 sim-sandwich tier: sa::MUSICAL_2D::exit(); nearest named functions sa__MUSICAL_2D__leave / sa__MUSICAL_2D__free (2 of 2 in class sa::MUSICAL_2D); called by sa::EVENT::musical_2d_free, sa::EVENT::musical_end
0022bd80	sa__EVENT__initSecretMovie	likely	E3 sim-low tier: sa::EVENT::initSecretMovie(); nearest named functions sa__EVENT__set_bin_seq_movie / sa__COUNTDOWN__create (1 of 2 in class sa::EVENT); calls or is called by sa::EVENT::event_init, sa::EVENT::set_bin_seq_movie; called by sa::EVENT::event_init, sa::EVENT::set_bin_seq_movie
0022bd90	sa__EVENT__isSecretMovie	likely	E3 med tier: sa::EVENT::isSecretMovie(); nearest named functions sa__EVENT__set_bin_seq_movie / sa__COUNTDOWN__create (1 of 2 in class sa::EVENT); calls or is called by sa::EVENT::event_end_sub; called by sa::EVENT::event_end_sub
0022e160	sa__EVENT__effectCallback	likely	E3 sim-low tier: sa::EVENT::effectCallback(void*, unsigned int, void*); nearest named functions sa__EVENT__deleteChackEffectTask / sa__EVENT__getPaxFileName (2 of 2 in class sa::EVENT); calls ryj::PAX::Setup
0022e368	sa__EVENT__set_effect_wk	likely	E3 sim-low tier: sa::EVENT::set_effect_wk(sa::BIN_EFFECT_SEQ&); nearest named functions sa__EVENT__leaveAllEffect / sa__EVENT__set_kage_seq (2 of 2 in class sa::EVENT); calls or is called by sa::EVENT::set_effect_seq; called by sa::EVENT::set_effect_seq
0022f4f0	sa__EVENT__getSkeltonName	likely	E3 sim-low tier: sa::EVENT::getSkeltonName(int); nearest named functions sa__EVENT__entry_ctrl / sa__EVENT__set_chara (2 of 2 in class sa::EVENT); calls or is called by sa::EVENT::motion_read_set, sa::EVENT::set_seq_blend_motion; called by sa::EVENT::motion_read_set, sa::EVENT::set_seq_blend_motion
00230878	sa__EVENT__set_spline_point_data_set	likely	E3 sim-low tier: sa::EVENT::set_spline_point_data_set(sa::BIN_SPLINE_POINT&); nearest named functions sa__EVENT__spline_ctrl / sa__EVENT__objMoveTask (2 of 2 in class sa::EVENT); calls or is called by sa::EVENT::event_file; called by sa::EVENT::event_file
002308c8	sa__EVENT__set_bin_spline_seq	likely	E3 sim-low tier: sa::EVENT::set_bin_spline_seq(sa::BIN_SPLINE_SEQ&); nearest named functions sa__EVENT__spline_ctrl / sa__EVENT__objMoveTask (2 of 2 in class sa::EVENT); calls or is called by sa::EVENT::event_ctrl; called by sa::EVENT::event_ctrl
00230d78	sa__EVENT__set_camera_seq	likely	E3 sim-low tier: sa::EVENT::set_camera_seq(sa::BIN_CAMERA_SEQ&); nearest named functions sa__EVENT__set_bin_seq_pos_move / sa__EVENT__calcValue_enc (2 of 2 in class sa::EVENT); calls or is called by sa::EVENT::event_ctrl; called by sa::EVENT::event_ctrl
00232110	sa__EVENT__set_bin_seq_cameraCollision	likely	E3 sim-low tier: sa::EVENT::set_bin_seq_cameraCollision(sa::BIN_SEQ_CAMERA_COLLISION&, TASK*); nearest named functions sa__EVENT__set_bin_seq_start_camera / sa__EVENT__playerOffsetCameraTask (2 of 2 in class sa::EVENT); calls or is called by sa::EVENT::event_file; called by sa::EVENT::event_file
00232348	Tz__Config__isVoiceJP	likely	E3 sim-sib-high tier: Tz::Config::isVoiceJP(); nearest named functions sa__EVENT__set_player_offset_camera / sa__EVENT__getAudioFileName (0 of 2 in class Tz::Config); called by sa::EVENT::getAudioFileName; calls REGION::Get
002325f0	sa__EVENT__isTTPacheVoicePlay	likely	E3 sim-low tier: sa::EVENT::isTTPacheVoicePlay(sa::READ_WK*); nearest named functions sa__EVENT__set_audio_data / decrement_global_clamped (1 of 2 in class sa::EVENT); calls SOUND::voicePlay, sprintf, strncmp
00236a50	YI__IMAGE_FREEZE__Reset	likely	E3 sim-sib-med tier: YI::IMAGE_FREEZE::Reset(); nearest named functions YI__IMAGE_FREEZE__dtor_delete / Tz::MenuBasic::SetGraRes (1 of 2 in class YI::IMAGE_FREEZE)
00236d10	YI__IMAGE_CACHE__Reset	likely	E3 sim-med tier: YI::IMAGE_CACHE::Reset(); nearest named functions YI__IMAGE_FREEZE__GetImage / YI__IMAGE_CACHE__Clear (1 of 2 in class YI::IMAGE_CACHE)
00236d98	YI__IMAGE_CACHE__Load	likely	E3 sim-low tier: YI::IMAGE_CACHE::Load(YI::IMAGE*); nearest named functions YI__IMAGE_CACHE__Clear / YI__SPRITE__Init (1 of 2 in class YI::IMAGE_CACHE); called by YI::IMAGE::LoadImage; calls YI::IMAGE::GetTexSize
002373a8	YI__SPRITE__SetNormalMode	likely	E3 sim-low tier: YI::SPRITE::SetNormalMode(); nearest named functions YI__SPRITE__dtor_delete / YI__SPRITE__SetGroupX (2 of 2 in class YI::SPRITE); called by YI::SEQUENCE::Init
0023c0f8	YI__LAYOUT__Reset	likely	E3 sim-sib-med tier: YI::LAYOUT::Reset(); nearest named functions YI__LAYOUT__dtor_delete / Tz::MenuBasic::SetMesRes (1 of 2 in class YI::LAYOUT)
0023d438	Tz__MenuObj__MenuObj	likely	E3 sim-low tier: Tz::MenuObj::MenuObj(int); nearest named functions Tz__MenuCommon__NewGame / Tz__MenuObj__Init (1 of 2 in class Tz::MenuObj); calls or is called by Tz::MenuObj::Init; calls Tz::MenuObj::Init, kn::Camera::Camera, kn::Projection::Projection
0023ebe0	Tz__MenuObj__SwapObj	likely	E3 sim-low tier: Tz::MenuObj::SwapObj(int, int); nearest named functions Tz__MenuObj__SetSyncPos / Tz__MenuObj__isActive (2 of 2 in class Tz::MenuObj)
0023ec48	Tz__DrawObj__GetBoneMatrix	likely	E3 sim-med tier: Tz::DrawObj::GetBoneMatrix(int); nearest named functions Tz__MenuObj__SetCopyDrawBuff / set_global_byte1 (0 of 2 in class Tz::DrawObj); called by ryj::PAX::MANAGER::get_obj_data; calls kn::ModelObj::getPartMatrix
0023ed00	Tz__MenuPad__Push	likely	E3 sim-sib-med tier: Tz::MenuPad::Push(int); nearest named functions Tz__MenuObj__SetCopyDrawBuff / set_global_byte1 (0 of 2 in class Tz::MenuPad); called by Tz::MenuBase::Init; calls pad_push_button_map
0023f5b8	Tz__LayMsg__setMsg_2	likely	E3 sim-low tier: Tz::LayMsg::setMsg(int, int); nearest named functions Tz__LayMsg__create / Tz__LayMsg__setMsg (2 of 2 in class Tz::LayMsg); calls or is called by Tz::LayMsg::create; called by Tz::LayMsg::create, Tz::SmHelpMsg::SetMsg; calls u_call4_00139d78
00241160	Tz__MCard__ChkLocalInfo	likely	E3 sim-low tier: Tz::MCard::ChkLocalInfo(); nearest named functions Tz__MCard__UpdateLocalInfo / Tz__MCard__ClrLocalInfo (2 of 2 in class Tz::MCard); calls or is called by Tz::MCard::GetSystemMode; called by Tz::CmSave::CtrlDataSave, Tz::CmSave::CtrlSysSave; calls Tz::MCard::GetSystemMode, strcmp, strlen
00241358	Tz__MCard__GetErrorFname	likely	E3 sim-sandwich tier: Tz::MCard::GetErrorFname(); nearest named functions Tz__MCard__ClrLocalInfo / Tz__MCard__GetLoadPos (2 of 2 in class Tz::MCard); called by Tz::CmSave::CtrlDataSave, Tz::CmSave::CtrlSysSave; calls strcpy
00241850	Tz__MCard__SetSaveTime	likely	E3 sim-low tier: Tz::MCard::SetSaveTime(int, int); nearest named functions Tz__MCard__SetSizeFullInfo / store_global_bool_converted (1 of 2 in class Tz::MCard); called by Tz::CmLoad::CtrlLoadList, Tz::CmSave::CtrlLoadList; calls memset
00244938	Tz__TRTE__GetLayPic	likely	E3 sim-med tier: Tz::TRTE::GetLayPic(int); nearest named functions Tz__HEFT__DrawSelector / Tz__HEFT__UpdateScore (0 of 2 in class Tz::TRTE); called by Tz::HEFT::CreateNewMark, Tz::HEFT::Setup; calls YS::MENUFLAG::Check
0024dea8	OvlShop__ItemShop__DeleteSelectorItem	likely	E3 sim-med tier: OvlShop::ItemShop::DeleteSelectorItem(); nearest named functions Tz__TTPT__DrawSelector / ttpt_push_cursor_pos (0 of 2 in class OvlShop::ItemShop); called by Tz::TTPT::Draw; calls Tz::Select::GetItemMax, Tz::Select::isCreated
00250fb8	Tz__CANA__isExistAll	likely	E3 sim-low tier: Tz::CANA::isExistAll(); nearest named functions Tz__CANA__Init / Tz__CANA__PauseThread (2 of 2 in class Tz::CANA); calls or is called by Tz::CANA::Control; called by Tz::CANA::Control; calls u_call4_00139d78
00256f18	Title__NewGame__CtrlMode	likely	E3 sim-med tier: Title::NewGame::CtrlMode(TASK*); nearest named functions Tz__CmTop__LeavePadHelp / Tz__CmTop__ResetCurPos (0 of 2 in class Title::NewGame); called by Tz::CmTop::Control, Tz::CmTop::Draw; calls Tz::Select::GetItemMax, Tz::Select::isCreated
002577b0	dk__GAUGE_ENEMY__start	likely	E3 sim-rerun2-high tier: dk::GAUGE_ENEMY::start(int, int); nearest named functions u_call4_00257780 / u_call4_00257910 (0 of 2 in class dk::GAUGE_ENEMY); calls u_call4_00139d78
00258b28	Tz__CmLoad__isDataLoadSuccess	likely	E3 sim-rerun2-med tier: Tz::CmLoad::isDataLoadSuccess(); nearest named functions Tz__Pause__SetSelectorData / Tz__Pause__StartFade (0 of 2 in class Tz::CmLoad)
0025f588	OvlShop__CmSynthe__UpdateHelpMess	likely	E3 sim-med tier: OvlShop::CmSynthe::UpdateHelpMess(); nearest named functions Tz__CmLoad__DrawSelector / Tz__CmItem__FadeOutAll (0 of 2 in class OvlShop::CmSynthe); called by Tz::CmLoad::CtrlList, Tz::CmLoad::CtrlSlot, Tz::CmLoad::DrawSelector; calls Tz::CMenuHelp::Create, Tz::CMenuHelp::Create_2, Tz::CMenuHelp::Leave +3
002674b8	Tz__CmStat__Cur2SelPos	likely	E3 sim-low tier: Tz::CmStat::Cur2SelPos(int); nearest named functions Tz__CmStat__GetSelMsg / Tz__CmStat__ChgSelChara (2 of 2 in class Tz::CmStat); calls or is called by Tz::CmStat::ChgSelChara; called by Tz::CmStat::ChgSelChara
00276888	Tz__Jiminy__isExistSeqTbl	likely	E3 sim-low tier: Tz::Jiminy::isExistSeqTbl(); nearest named functions Tz__Jiminy__LeaveSeqTbl / Tz__Jiminy__isFullOpen (2 of 2 in class Tz::Jiminy); called by Tz::JmAlbum::Control, Tz::JmAlbum::PhotoControl, Tz::JmAnsem::CtrlInfo +18; calls u_call4_00139d78
0027a7e0	OvlShop__ItemShop__FadeOutAll	likely	E3 sim-med tier: OvlShop::ItemShop::FadeOutAll(); nearest named functions Tz__CmAbility__UpdateNew / Tz__CmAbility__isWorldLK (0 of 2 in class OvlShop::ItemShop); called by Tz::CmAbility::CtrlTop, Tz::CmStat::FadeOutAll; calls Tz::CmTop::GetListBuffer, Tz::LeadDataIsActive, Tz::LeadDataLeave +5
0027ad80	Title__EvView__isExistPage	likely	E3 sim-med tier: Title::EvView::isExistPage(); nearest named functions Tz__CmAbility__FadeOutAbilityList / Tz__CmAbility__Cur2AbiltyType (0 of 2 in class Title::EvView); called by Tz::CmAbility::CtrlAbility; calls Tz::CmTop::GetListBuffer, Tz::LeadDataIsActive, Tz::Select::isCreated +1
0027fba0	Tz__GumiPause__Draw	likely	E3 sim-low tier: Tz::GumiPause::Draw(); nearest named functions Tz__GumiPause__CtrlAdvice / Tz__CmConfig__DrawUpdate (1 of 2 in class Tz::GumiPause); calls Tz::CmConfig::DrawUpdate, Tz::CmItem::isPadHelpVisible, Tz::Select::Destroy +6
00283ab8	Tz__CmTutorial__isDrawType	likely	E3 sim-low tier: Tz::CmTutorial::isDrawType(int); nearest named functions worldmap__Key__getCloseNum / Tz__CmTutorial__isNewGet (1 of 2 in class Tz::CmTutorial); calls or is called by Tz::CmTutorial::isNewGet; called by Tz::CmAbility::DrawUpdate, Tz::CmAbility::SetupAbility, Tz::CmAbility::SetupSel +6; calls YS::PROGRESS::CheckFlag
00283e48	Tz__CmTutorial__SetFadeOut	likely	E3 sim-low tier: Tz::CmTutorial::SetFadeOut(); nearest named functions Tz__CmTutorial__GetDrawList / Tz__CmTutorial__Setup (2 of 2 in class Tz::CmTutorial); calls or is called by Tz::CmTutorial::Ctrl; called by Tz::CmTutorial::Ctrl
002856c8	Title__NewGame__FadeOutWin	likely	E3 sim-med tier: Title::NewGame::FadeOutWin(); nearest named functions Tz__Ending__CreateWin / Tz__Ending__SelCtrl (0 of 2 in class Title::NewGame); called by Tz::Ending::CtrlInfo; calls Tz::Select::FadeOut, Tz::Select::Start, Tz::Select::isCreated +1
0028d0f8	Tz__LightCur__LightCur	likely	E3 sim-med tier: Tz::LightCur::LightCur(); nearest named functions Tz__MenuCursor__GetSprite / Tz__ItemStat (0 of 2 in class Tz::LightCur); calls YI::SEQUENCE
002922e0	Tz__ItemStat__CalcElem	likely	E3 sim-low tier: Tz::ItemStat::CalcElem(int&, int, int, int, YS::SHEET const*); nearest named functions Tz__ItemStat__UpdateNextStat / find_or_default_offset (1 of 2 in class Tz::ItemStat); calls or is called by Tz::ItemStat::UpdateNextStat; called by Tz::ItemStat::UpdateNextStat; calls YS::ITEM_TABLE::Get, find_or_default_offset
00294288	Tz__JmNewInfo__CheckStory	likely	E3 med tier: Tz::JmNewInfo::CheckStory(); nearest named functions Tz__JmInfo__isEnableStory / Tz__JmInfo__isEnableAlbum (0 of 2 in class Tz::JmNewInfo); calls Tz::JmInfo::GetData, Tz::JmInfo::isEnableStory
0029a820	Tz__JmMiniGame__Init	likely	E3 sim-med tier: Tz::JmMiniGame::Init(); nearest named functions Tz__JmCollection__SelCheck / Tz__JmDic__Exit (0 of 2 in class Tz::JmMiniGame); calls Tz::LoadDataAlloc, Tz::LoadDataGetSystem
0029aa30	Tz__JmDic__FadeOutAll	likely	E3 sim-low tier: Tz::JmDic::FadeOutAll(); nearest named functions Tz__JmDic__Exit / Tz__JmDic__LeaveAll (2 of 2 in class Tz::JmDic); calls or is called by Tz::JmDic::CtrlCharaInfo, Tz::JmDic::CtrlCharaSel, Tz::JmDic::CtrlWorldSel; called by Tz::Jiminy::FadeOutAll, Tz::JmDic::CtrlCharaInfo, Tz::JmDic::CtrlCharaSel +1; calls Tz::MenuBase::GetMode
002a4d48	Tz__JmBattle__Exit	likely	E3 sim-low tier: Tz::JmBattle::Exit(); nearest named functions Tz__JmTreasure__AdjustCurPos / Tz__JmBattle__FadeOutAll (1 of 2 in class Tz::JmBattle); calls _ZdlPv
002a7f20	Tz__JmInfo__GetWorldOpenCnt	likely	E3 sim-low tier: Tz::JmInfo::GetWorldOpenCnt(); nearest named functions Tz__JmMiniGame__ChkMGameInfo / Tz__JmMiniGame__CreateList (0 of 2 in class Tz::JmInfo); calls or is called by Tz::JmInfo::GetData; called by Tz::JmMiniGame::UpdateList, Tz::JmMiniGame::UpdateNewMark; calls Tz::JmInfo::GetData
002b9ab8	SslSetReverbDepth	likely	E3 sim-sib-med tier: SslSetReverbDepth(int); nearest named functions ssl_all_voice_stop / u_tail0_002b9ad0 (0 of 2 share its name prefix); called by dk::BGSE::areaRead, u_tail0_002b9ad0
002bd788	worldmap__CameraManager__execTask	likely	E3 sim-rerun-med tier: worldmap::CameraManager::execTask(TASK*); nearest named functions Tz::MenuSound::ResetPauseImpl / worldmap__Libretto__ctor (0 of 2 in class worldmap::CameraManager); called by Tz::Ending::SoundSetup; calls TASK_MANAGER::create_task
002bf618	worldmap__Symbol___OVR_applyState	likely	E3 sim-low tier: worldmap::Symbol::_OVR_applyState(); nearest named functions worldmap__Symbol___OVR_checkState / worldmap__Symbol__setState (2 of 2 in class worldmap::Symbol); calls or is called by worldmap::Symbol::setState; calls table_entry_ptr_b, worldmap::Symbol::setState
002c1dc0	worldmap__Course__applyStateAll	likely	E3 sim-med tier: worldmap::Course::applyStateAll(); nearest named functions worldmap__Gumi__getCourseName / worldmap__ObjWidget__draw (0 of 2 in class worldmap::Course); called by worldmap::Manager::initialize, worldmap::Obj::applyStateAll; calls YS::COURSE::Get, worldmap::BG::hideGroup, worldmap::BG::hideObj +2
002c1f08	worldmap__ObjWidget__ObjWidget	likely	E3 sim-rerun-med tier: worldmap::ObjWidget::ObjWidget(unsigned int); nearest named functions worldmap__Gumi__getCourseName / worldmap__ObjWidget__draw (1 of 2 in class worldmap::ObjWidget); called by worldmap::Libretto::appearObj; calls AREA::GetAllocator
002c4390	dk__mitem_draw	likely	E3 med tier: dk::mitem_draw(int, int, unsigned int, unsigned int, dk::SpriteMessage*); nearest named functions dk__WM_LANDING__draw / dk__WM_LANDING__createSelect (0 of 2 in class dk); calls Tz::JmReport::GetData, Tz::Select::GetPtr2Idx, YI::SEQUENCE::GetParamEx +5
002cb200	dk__WM_LANDING_LIST__createLandingList	likely	E3 med tier: dk::WM_LANDING_LIST::createLandingList(int, int&); nearest named functions worldmap__CloseUpCamera__end / Ti__Path__ctor (0 of 2 in class dk::WM_LANDING_LIST); called by dk::WM_LANDING::create; calls YS::LANDING::GetList, YS::LANDING::get_imd, YS::PLACE::Get
002cb4a0	dk__WM_GUMI__showCheck	likely	E3 sim-rerun-med tier: dk::WM_GUMI::showCheck(); nearest named functions worldmap__CloseUpCamera__end / Ti__Path__ctor (0 of 2 in class dk::WM_GUMI); calls YS::OBJ::get_part_num, dk::WM_OBJ::hide_obj, dk::WM_OBJ::show_obj +1
002e60c0	kn__clearZBuffer	likely	E3 sim-rerun2-med tier: kn::clearZBuffer(); nearest named functions Ti__Tim2__init / Ti__Tim2__make_packet (0 of 2 in class kn); calls kn::Vif1::addGsDirectPacket
002e71a0	calc_4	likely	E3 sim-med tier: calc(_pppPObject*, PRyjDrawShipolyBone*, _pppCtrlTable*); nearest named functions Ti__Afp__calc_all_matrix / to_2e7458 (0 of 2 share its name prefix); called by Ti::MG_ALEscape::task_update_camera; calls Ti::Afp::getData
002edca0	Ts__OBJATTACH__Replace	likely	E3 med tier: Ts::OBJATTACH::Replace(YS::OBJ*, YS::OBJ*); nearest named functions Ts__XEMNAS__Get / Ts__ACTION_LIB__HeightFromFloor (0 of 2 in class Ts::OBJATTACH); called by YS::CHANGEFORM::exec; calls YS::OBJ::Each, YS::OBJ::attach_replace, YS::OBJ::is_attach
002ef618	menu__ImageWidget__clearCache	likely	E3 sim-sib-med tier: menu::ImageWidget::clearCache(); nearest named functions menu__LayoutWidget__draw / MOVIE__init (0 of 2 in class menu::ImageWidget); called by menu::LayoutWidget::draw
002ef8d0	SINGLETON_TASK__start	likely	E3 sim-high tier: SINGLETON_TASK::start(TASK_MANAGER*); nearest named functions Tz::MenuSound::isPauseActive / SysDataKH2__Init (0 of 2 in class SINGLETON_TASK); called by YS::EVENT::phase_fadeout, YS::EVENT::start; calls TASK_MANAGER::create_task
002eff90	kn__ACTION_FRIEND_FLY__control	likely	E3 med tier: kn::ACTION_FRIEND_FLY::control(YS::OBJ*); nearest named functions kn__calc_motion_start_offset / kn__ACTION_FRIEND_FLY_BLOW__control (0 of 2 in class kn::ACTION_FRIEND_FLY); calls Axa::InnerProductXYZ, YS::MOTION::start_2, YS::OBJ::get_dir +3; slot 6 of A4[12] (data_00361f64.c)
002f0640	kn__ACTION_CHICKENLITTLE_FPS__party_jump	likely	E3 sim-high tier: kn::ACTION_CHICKENLITTLE_FPS::party_jump(YS::OBJ*, bool); nearest named functions kn__ACTION_FRIEND_FLY_BLOW__control / kn__trap_empty_func (0 of 2 in class kn::ACTION_CHICKENLITTLE_FPS); calls YS::ACTION_IDLE::Jump, YS::MOTION::start_2, YS::OBJ::prepare_jump; slot 8 of A4[10] (data_00361f64.c)
0031e520	YS__TUTORIAL_PAUSE__update	likely	E3 sim-med tier: YS::TUTORIAL_PAUSE::update(); nearest named functions W1637TabB / YI__WIN_SEQ__dtor_delete (0 of 2 in class YS::TUTORIAL_PAUSE); calls menu::TutorialWidget::isClose, menu::Widget::unlink
00322790	sa__MUSICAL_INPUT__start	likely	E3 sim-med tier: sa::MUSICAL_INPUT::start(int); nearest named functions sa__MUSICAL_COMBO__dtor_delete / sa__MUSICAL_TARGET__dtor (0 of 2 in class sa::MUSICAL_INPUT); calls ErrorRaise, YI::SEQUENCE
00324448	gm__FRONTDIROBJ__Create	likely	E3 sim-med tier: gm::FRONTDIROBJ::Create(kn::MemoryAllocator*); nearest named functions Tz__HelpGra__dtor_delete / sa__MUSICAL_SCORE5__init (0 of 2 in class gm::FRONTDIROBJ); calls ErrorRaise, YI::SEQUENCE
00102cf0	FIELD__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/common/unit_00102a70.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (3 of 5) are FIELD::*)
00103f48	MENU__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/common/unit_001031b0.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (22 of 27) are MENU::*)
0010b418	unit_0010aef0__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_0010aef0.cpp, so it is the unit static constructor function (role sure; name part from unit file src/anon/unit_0010aef0.cpp)
001135e8	kn__Friend__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_001117d8.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (23 of 29) are kn::Friend::*)
00119bb8	kn__Stitch__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_001195a8.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (2 of 2) are kn::Stitch::*)
00127e88	kn__Motion__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_00127a88.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (2 of 3) are kn::Motion::*)
00134580	kn__Vif1__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_00133cf0.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (7 of 8) are kn::Vif1::*)
0013a328	dk__Obj2D__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_001391c8.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (48 of 50) are dk::Obj2D::*)
0013df98	unit_0013a8b8__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_0013a8b8.cpp, so it is the unit static constructor function (role sure; name part from unit file src/anon/unit_0013a8b8.cpp)
00141418	unit_00141100__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_00141100.cpp, so it is the unit static constructor function (role sure; name part from unit file src/anon/unit_00141100.cpp)
00144410	dk__Octree__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_00142c90.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (31 of 33) are dk::Octree::*)
00149188	unit_00148ef0__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_00148ef0.cpp, so it is the unit static constructor function (role sure; name part from unit file src/anon/unit_00148ef0.cpp)
0014a8d8	unit_00149fa8__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_00149fa8.cpp, so it is the unit static constructor function (role sure; name part from unit file src/anon/unit_00149fa8.cpp)
0014d278	unit_0014c7f0__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_0014c7f0.cpp, so it is the unit static constructor function (role sure; name part from unit file src/anon/unit_0014c7f0.cpp)
0014e280	unit_0014d680__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_0014d680.cpp, so it is the unit static constructor function (role sure; name part from unit file src/anon/unit_0014d680.cpp)
0015cd90	dk__MapColor__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_0015cb18.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (2 of 4) are dk::MapColor::*)
0015eb68	unit_0015e070__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_0015e070.cpp, so it is the unit static constructor function (role sure; name part from unit file src/anon/unit_0015e070.cpp)
00165f50	dk__ObjOcc__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_00165db8.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (2 of 2) are dk::ObjOcc::*)
00167288	unit_001664c0__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_001664c0.cpp, so it is the unit static constructor function (role sure; name part from unit file src/anon/unit_001664c0.cpp)
0016e8b8	YS__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_0016d2e0.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (50 of 62) are YS::*)
0017bf00	YS__ACTION__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_0017a8f8.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (4 of 5) are YS::ACTION::*)
00188828	YS__ACT__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_00188550.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (4 of 4) are YS::ACT::*)
0018c898	YS__NPC__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/yasui/libys/npc.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (19 of 22) are YS::NPC::*)
00191738	YS__TARGET__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_001900d0.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (23 of 24) are YS::TARGET::*)
00194750	YS__OBJ__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_00193be8.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (19 of 19) are YS::OBJ::*)
00197f60	YS__EVENT__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_00196ca8.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (32 of 33) are YS::EVENT::*)
0019ba20	YS__UNIT_GROUP__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_00199688.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (24 of 28) are YS::UNIT_GROUP::*)
0019ee60	YS__BLUR__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_0019ea10.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (6 of 8) are YS::BLUR::*)
001a2898	unit_0019fb70__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_0019fb70.cpp, so it is the unit static constructor function (role sure; name part from unit file src/anon/unit_0019fb70.cpp)
001a3e30	unit_001a3d70__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_001a3d70.cpp, so it is the unit static constructor function (role sure; name part from unit file src/anon/unit_001a3d70.cpp)
001a5b38	YS__PRIZE__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_001a4db0.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (11 of 13) are YS::PRIZE::*)
001aba98	YS__FONT__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_001ab598.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (3 of 3) are YS::FONT::*)
001b0428	unit_001ada38__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_001ada38.cpp, so it is the unit static constructor function (role sure; name part from unit file src/anon/unit_001ada38.cpp)
001b1d00	YS__LIGHT__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_001b14d8.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (6 of 6) are YS::LIGHT::*)
001b2708	YS__ITEMPIC__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_001b1d20.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (7 of 13) are YS::ITEMPIC::*)
001b82b8	unit_001b6a50__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_001b6a50.cpp, so it is the unit static constructor function (role sure; name part from unit file src/anon/unit_001b6a50.cpp)
001bc268	YS__MISSION__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/yasui/libys/mission.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (23 of 25) are YS::MISSION::*)
001c0618	YS__ATTACK_CHECK__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_001bff88.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (12 of 12) are YS::ATTACK_CHECK::*)
001c2b18	unit_001c0638__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_001c0638.cpp, so it is the unit static constructor function (role sure; name part from unit file src/anon/unit_001c0638.cpp)
001c40c0	unit_001c4050__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_001c4050.cpp, so it is the unit static constructor function (role sure; name part from unit file src/anon/unit_001c4050.cpp)
001c5128	unit_001c4dc8__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_001c4dc8.cpp, so it is the unit static constructor function (role sure; name part from unit file src/anon/unit_001c4dc8.cpp)
001c6e18	unit_001c6c60__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_001c6c60.cpp, so it is the unit static constructor function (role sure; name part from unit file src/anon/unit_001c6c60.cpp)
001c7b48	YS__PRIZEEFFECT__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_001c7148.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (4 of 5) are YS::PRIZEEFFECT::*)
001c8d60	YS__SUMMON__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/yasui/libys/summon.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (14 of 15) are YS::SUMMON::*)
001cd620	unit_001cd548__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_001cd548.cpp, so it is the unit static constructor function (role sure; name part from unit file src/anon/unit_001cd548.cpp)
001ce6c8	unit_001cd660__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_001cd660.cpp, so it is the unit static constructor function (role sure; name part from unit file src/anon/unit_001cd660.cpp)
001d3090	YS__ACTION_LM_DOLPHIN__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_001d2810.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (3 of 6) are YS::ACTION_LM_DOLPHIN::*)
001d68c0	YS__CROWD_N_MU060__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_001d63a8.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (3 of 4) are YS::CROWD_N_MU060::*)
001dbba0	unit_001d9d00__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_001d9d00.cpp, so it is the unit static constructor function (role sure; name part from unit file src/anon/unit_001d9d00.cpp)
001e0378	ryj__PAX__MANAGER__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_001deb58.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (11 of 14) are ryj::PAX::MANAGER::*)
00228450	sa__EVENT__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_00224780.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (58 of 85) are sa::EVENT::*)
00258190	Tz__CmTop__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_00254020.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (50 of 54) are Tz::CmTop::*)
0028c838	Tz__MenuItem__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_0028bfc0.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (4 of 5) are Tz::MenuItem::*)
002c0820	unit_002bebd0__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_002bebd0.cpp, so it is the unit static constructor function (role sure; name part from unit file src/anon/unit_002bebd0.cpp)
002c5388	dk__WM_LANDING__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_002c4ca8.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (8 of 8) are dk::WM_LANDING::*)
002c6e78	worldmap__Camera__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_002c6420.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (2 of 4) are worldmap::Camera::*)
002cb1e0	worldmap__CloseUpCamera__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_002cac58.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (4 of 4) are worldmap::CloseUpCamera::*)
002ce938	Ti__Path__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/taito/path.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (29 of 32) are Ti::Path::*)
002e7638	unit_002e5f70__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_002e5f70.cpp, so it is the unit static constructor function (role sure; name part from unit file src/anon/unit_002e5f70.cpp)
002e8b10	Ts__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_002e7b10.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (44 of 44) are Ts::*)
002ead78	Ts__ACTION_DICE__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_002eaa68.cpp, so it is the unit static constructor function (role sure; name part from most named functions in the unit (4 of 6) are Ts::ACTION_DICE::*)
002ee568	unit_002ecdb0__static_init	sure	listed in .ctors (ctors_dtors.ld) for src/anon/unit_002ecdb0.cpp, so it is the unit static constructor function (role sure; name part from unit file src/anon/unit_002ecdb0.cpp)
00169f98	YS__OBJ___OVR_initialize	likely	vtable D_003512e8 slot 2 of 20 (data_003509b0.c); its named slots are mostly YS::OBJ::*; the same slot is ::_OVR_initialize in 20 other vtable(s) of the same layout
001aea60	YS__BTLOBJ__dead	likely	vtable D_00350ce0 slot 23 of 34 (data_003509b0.c); its named slots are mostly YS::BTLOBJ::*; the same slot is ::dead in 8 other vtable(s) of the same layout
0031f408	YS__OBJ___delete	likely	vtable D_003509c0 slot 1 of 22 (data_003509b0.c); its named slots are mostly YS::OBJ::*; the same slot is ::_delete in 1 other vtable(s) of the same layout
0031fe88	YS__BTLOBJ___delete	likely	vtable D_00350ce0 slot 1 of 34 (data_003509b0.c); its named slots are mostly YS::BTLOBJ::*; the same slot is ::_delete in 1 other vtable(s) of the same layout
00321de8	dk__Obj2D__dtor	likely	vtable D_0035e028 slot 3 of 10 (data_0035e020.c); its named slots are mostly dk::Obj2D::*; the same slot is ::dtor in 1 other vtable(s) of the same layout
0018efe8	set_flag_80_when_ne2	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YS__ATTACK_WORK__draw_refmark; called by YS::ATTACK_WORK::draw_refmark
00196618	scan_global_records	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named)
00196698	clear_halfword_table	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YS__PROGRESS__SetFlag; called by YS::PROGRESS::SetFlag
0019a9e0	byte48_ge100	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YS__UNIT_GROUP__dead_enemy, YS__UNIT_GROUP__leave_enemy; called by YS::UNIT_GROUP::dead_enemy, YS::UNIT_GROUP::leave_enemy
0019ca28	obj_init_from_a1	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YS__LOCKON__start; called by YS::LOCKON::start; calls YS::TARGET::make_collision
0019cbe8	release_field32	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YS__LOCKON__libra, YS__LOCKON__release; called by YS::LOCKON::libra, YS::LOCKON::release
0019d228	release_field24	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YS__LOCKON__release, YS__LOCKON__update_mark; called by YS::LOCKON::release, YS::LOCKON::update_mark
0019d380	match_global_entry	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YS__LOCKON__Cure, YS__LOCKON__Damage; called by YS::LOCKON::Cure, YS::LOCKON::Damage
0019ee80	set_bit_in_table	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named)
0019f5a8	find_empty_entry12	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named)
0019f6f0	find_entry12_flag_b	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named)
0019f740	find_entry12_flag	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named)
001a1c30	compare_float_fields	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YS__SHEET__add_drive_time; called by YS::SHEET::add_drive_time
001a5af0	get_byte_global_table	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YS__PRIZE__Appear; called by YS::PRIZE::Appear
001a9780	get_flag_bit0	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YS__OBJDATA__get_kna; called by YS::OBJDATA::get_kna
001aae90	get_byte_from_global	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YS__MESSAGEDRAW__draw_line; called by YS::MESSAGEDRAW::draw_line
001ad280	obj_init_at3280	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YS__WINDOW_SYSTEM_TUTORIAL__WINDOW_SYSTEM_TUTORIAL; called by YS::WINDOW_SYSTEM_TUTORIAL::WINDOW_SYSTEM_TUTORIAL; calls YI::SEQUENCE, YS::MESSAGEDRAW::set_font_size, YS::WINDOW_TUTORIAL::WINDOW_TUTORIAL
001adc08	sum_offsets	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named)
001b6d88	increment_byte_mod3	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named)
001b75b0	index_by_arg_table	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YS__LEVELUP__INFO__show, YS__LEVELUP__INFO__show_bonus; called by YS::LEVELUP::INFO::show, YS::LEVELUP::INFO::show_bonus
001b7fd0	check_two_globals	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named)
001bb9f0	check_then_global	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YS__GAMEOVER__GAMEOVER; called by YS::GAMEOVER::GAMEOVER; calls YS::MISSION::IsExec
001bc0d0	store_field728	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YS__MISSION__Failed, YS__MISSION__complete; called by YS::MISSION::Failed, YS::MISSION::complete, YS::MISSION::exec
001bd3a0	init_6_entries	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YS__FIELD_COMMAND__init_area, YS__PLAYER_COMMAND__PLAYER_COMMAND; called by YS::FIELD_COMMAND::init_area, YS::PLAYER_COMMAND::PLAYER_COMMAND, YS::PLAYER_COMMAND::exec; calls YS::PLAYER_COMMAND::clear_override
001bfca0	is_result_0x883	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YS__PRIZEBOX__get; called by YS::PRIZEBOX::get; calls YS::OBJ::get_entry_id
001c0c80	entry12_by_index	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YS__SHEET__set; called by YS::SHEET::set
001c16a0	dispatch_field4	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YS__MASSEFFECT__MANAGER__exec; called by YS::MASSEFFECT::MANAGER::exec; calls ryj::EFFECT::set_reference_pos
001c3888	test_bit_by_halfword	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by worldmap__Symbol__appearEpisode; called by worldmap::Symbol::appearEpisode
001c5f78	is_vtable_field_eq_5bd	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YS__CROWD_M_EX760__AppearObj, YS__CROWD_M_EX760___Blow; called by YS::CROWD_M_EX760::AppearObj, YS::CROWD_M_EX760::_Blow
001c6748	set_byte80_handler	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by D_001c6108; called by D_001c6108
001c7148	copy_quad_or_read	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); calls dk::Octree::collisionToMap
001c9100	is_field340_eq195	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YS__ACTION_LKDASH__check_cancel; called by YS::ACTION_LKDASH::check_cancel
001cd520	copy_9_bytes_const	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by MENU__ExecMapJump; called by MENU::ExecMapJump
001cf0b0	float2608_negative	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named)
001d3000	pick_float_by_range	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YS__ACTION_LM_DOLPHIN__control; called by YS::ACTION_LM_DOLPHIN::control
001d30c0	request_pool_block8	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YS__EVENT__EVENT; called by YS::EVENT::EVENT; calls bsearch
001d30f8	store_pair	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YS__EVENT__set_camera_target, YS__MISSION_CAMERA__start; called by YS::EVENT::set_camera_target, YS::MISSION_CAMERA::start
001d5460	is_byte8_eq30	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YS__MISSION_TABLE__is_colosseum, YS__MISSION__Quit; called by YS::MISSION::Quit, YS::MISSION_TABLE::is_colosseum
001d7638	entry16_lookup	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YS__PRIZE_COLOSSEUM__AppearTable; called by YS::PRIZE_COLOSSEUM::AppearTable; calls YS::MISSION::AddCountForce, YS::MISSION::IsExec, YS::WORLDWORK::Get
001dc698	set_flag_bit21	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named)
001dc700	set_flag_bit22	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by ryj__PAX__MANAGER__get_obj_data, ryj__PAX__unbind; called by ryj::PAX::MANAGER::get_obj_data, ryj::PAX::unbind
001de948	vtable_call_slot0_d	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by ryj__PAX__create_bind, ryj__PAX__create_user; called by ryj::PAX::create_bind, ryj::PAX::create_user
001e0128	vtable_call_slot0_c	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by ryj__PAX__MANAGER__MANAGER; called by ryj::PAX::MANAGER::MANAGER
001e0158	vtable_call_slot4_c	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named)
001e0188	vtable_call_slot0_b	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by ryj__PAX__MANAGER__MANAGER_2; called by ryj::PAX::MANAGER::MANAGER_2
001e01b8	vtable_call_slot4_b	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by ryj__PAX__MANAGER__dtor_delete; called by ryj::PAX::MANAGER::dtor_delete
001e02f8	store_global_object	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by ryj__PAX__TaskStart; called by ryj::PAX::TaskStart
001e08c8	copy_80_bytes_unaligned	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named)
001e0dc8	clear_entry_field60	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named)
00221f98	pop_free_node	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by KeThBP_Update, KeThCp_AddBp; called by KeThBP_Update, KeThCp_AddBp
00222678	vec2_max_element	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named)
002226a0	vec2_copy_into	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named)
00222710	vec2_dst_add	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named)
00222750	vec3_dst_add	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by KeBornPtCmlp, pppKeGrvEff; called by KeBornPtCmlp, pppKeGrvEff
00222770	vec2_dst_sub	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named)
00225530	set_global_byte1_D	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by sa__EVENT__set_bgm_seq; called by sa::EVENT::set_bgm_seq
00225eb8	aligned_alloc_list	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by sa__EVENT__readBgmBuffAlloc, sa__EVENT__readBuffAlloc; called by sa::EVENT::readBgmBuffAlloc, sa::EVENT::readBuffAlloc
00226f90	zero_global_block	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by sa__EVENT__event_init; called by sa::EVENT::event_init
00226fa8	clear_and_call	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by sa__EVENT__event_init; called by sa::EVENT::event_init
00227bd8	scan_for_pair	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by sa__EVENT__set_effect_seq; called by sa::EVENT::set_effect_seq
0022b7f0	snprintf_buf_c	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by sa__MUSICAL_2D__init, sa__MUSICAL_2D__read; called by sa::MUSICAL_2D::init, sa::MUSICAL_2D::read; calls sprintf, strlen
002314c0	copy_floats_to_global	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by sa__EVENT__camera_ctrl; called by sa::EVENT::camera_ctrl
002376d8	entry_set_index104	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by YI__SEQUENCE__Draw; called by YI::SEQUENCE::Draw
0023d2c8	store_globals_two_c	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__CmLoad__CtrlDataLoad, Tz__CmSave__CtrlDataSave; called by Tz::CmLoad::CtrlDataLoad, Tz::CmSave::CtrlDataSave
0023d7c8	init_if_unset	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__MenuObj__dtor_delete; called by Tz::MenuObj::dtor_delete
0023f740	entry_set_field68	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__LayMsg__create; called by Tz::LayMsg::create; calls u_call4_00139d78
0023fb58	vtable_call_slot0_flags	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named)
0023fb90	vtable_call_if_ptr	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named)
002409b8	record_checksum_a	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__MCard__CopySaveRam2DataBuff; called by Tz::MCard::CopySaveRam2DataBuff; calls crc_byte_update, set_global_crc_m1
00240a08	record_update_a	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__CmLoad__CtrlLoadList, Tz__CmSave__CtrlLoadList; called by Tz::CmLoad::CtrlLoadList, Tz::CmSave::CtrlLoadList
00241670	checksum_2pass	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__CmSave__CtrlDataSave, Tz__CmSave__CtrlSysSave; called by Tz::CmSave::CtrlDataSave, Tz::CmSave::CtrlSysSave; calls crc_byte_update, set_global_crc_m1
00244db8	loop1_global_record	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__HEFT__Draw, Tz__HEFT__LeaveAll; called by Tz::HEFT::Draw, Tz::HEFT::LeaveAll; calls u_call4_00139d78
0024ac38	entry36_by_index	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); calls Tz::TRTE::GetSeqInfo
0024f2d0	refresh_global_record	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__TTMY__Control, Tz__TTMY__Draw; called by Tz::TTMY::Control, Tz::TTMY::Draw; calls u_call4_00139d78
00256b80	record408_by_index_b	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); calls u_call4_00139d78
00262f18	check_state_129_and	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__CmItem__CtrlItemUse; called by Tz::CmItem::CtrlItemUse
00263160	is_field796_eq300	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__CmItem__CtrlItemUseParty; called by Tz::CmItem::CtrlItemUseParty; calls Tz::CmTop::GetListBuffer
00263660	is_halfword14_set	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__CmItem__SetupItemUse; called by Tz::CmItem::SetupItemUse; calls Tz::CmItem::isSoraOnly
002636b0	compare_global_count	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__CmItem__SetupItemUseParty; called by Tz::CmItem::SetupItemUseParty; calls Tz::CmItem::isSoraOnly
002670f8	first_set_bit_index	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__CmStat__ChgSelChara, Tz__CmStat__SetupTop; called by Tz::CmStat::ChgSelChara, Tz::CmStat::SetupTop
00275e68	handle_negative_arg	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__JmCollection__Setup, Tz__JmReport__Setup; called by Tz::JmCollection::Setup, Tz::JmReport::Setup; calls u_call4_00139d78, u_tail4_00192048
0027bf20	entry8_halfword_calc	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__CmAbility__SelCheck, Tz__CmAbility__UpdateSelList; called by Tz::CmAbility::SelCheck, Tz::CmAbility::UpdateSelList
002804f0	clear_global_call6	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named)
002811e0	get_entry20_half8	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__CmParty__SetupPartyObj, Tz__CmTop__SetupPartyObj; called by Tz::CmParty::SetupPartyObj, Tz::CmTop::SetupPartyObj
00287ad0	reset_globals_chain	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__Pause__Control; called by Tz::Pause::Control
00287b30	reset_globals_pair	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__MenuBase__Init; called by Tz::MenuBase::Init
00287c78	store_global_m1_pair	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named)
00287d08	zero_globals_pair	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__MenuBase__Init; called by Tz::MenuBase::Init
00288c58	alloc_two_fields	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); calls Tz::Select::Alloc
0028b120	entry_mod_index	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named)
0028e4c8	entry380_by_index	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__LeadDataStart; called by Tz::LeadDataStart
0028e8b8	entry_alloc_3args	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__ScrollBar__Create, Tz__ScrollBar__SetMax; called by Tz::ScrollBar::Create, Tz::ScrollBar::SetMax, Tz::ScrollBar::SetPos; calls u_call4_00139d78
0028eb88	obj_set_floats_pair	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__ScrollBar__Create, Tz__ScrollBar__SetMax; called by Tz::ScrollBar::Create, Tz::ScrollBar::SetMax; calls u_call4_00139d78
0028ffe8	obj_process_field0	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__CmSave__Draw, Tz__CmTop__Draw; called by Tz::CmSave::Draw, Tz::CmTop::Draw; calls dk::Sprite::setNum, u_call4_00139d78
00290300	obj_release_via_vtable	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by ttarget0_002b47a0; called by ttarget0_002b47a0
00290508	obj_process_arg	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__CmSave__Draw, Tz__CmTop__Draw; called by Tz::CmSave::Draw, Tz::CmTop::Draw; calls dk::Sprite::setNum, u_call4_00139d78
002914a8	lookup_record_by_arg	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__ItemStat__CheckParam; called by Tz::ItemStat::CheckParam; calls YS::ITEM_TABLE::Get
002937c0	clear_flag_and_check	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__CmParty__Setup, Tz__CmTop__SetupTop; called by Tz::CmParty::Setup, Tz::CmTop::SetupTop, Tz::CmTutorial::Ctrl; calls TASK_MANAGER::create_thread, Tz::ChgMember::isLoadFinish, YS::CACHE_BUFF::Clear +1
00299260	select_id_by_state_c	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__JmAlbum__PhotoSetup, Tz__JmAlbum__Setup; called by Tz::JmAlbum::PhotoSetup, Tz::JmAlbum::Setup; calls Tz::JmReport::DrawMessage, Tz::MenuBase::GetMode
0029e050	report_error_block	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__JmDic__CtrlZoom; called by Tz::JmDic::CtrlZoom; calls Tz::Jiminy::GetSeqTbl, Tz::Select::FadeOut
0029e298	entry408_by_index	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__JmDic__CtrlCharaInfo, Tz__JmDic__CtrlZoom; called by Tz::JmDic::CtrlCharaInfo, Tz::JmDic::CtrlZoom; calls Tz::Jiminy::GetSeqTbl, u_call4_00139d78
0029ec40	find_halfword_in_table	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__JmDic__ZoomYrot; called by Tz::JmDic::ZoomYrot
002a03a0	select_id_by_state_b	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__JmAnsem__SetupInfo, Tz__JmAnsem__SetupTop; called by Tz::JmAnsem::SetupInfo, Tz::JmAnsem::SetupTop; calls Tz::JmReport::DrawMessage, Tz::MenuBase::GetMode
002a3910	select_id_by_check	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__JmTreasure__Setup, Tz__JmTreasure__SetupPieceInfo; called by Tz::JmTreasure::Setup, Tz::JmTreasure::SetupPieceInfo; calls Tz::JmReport::DrawMessage
002a65a0	select_id_by_state	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__JmBattle__SetupInfo, Tz__JmBattle__SetupTop; called by Tz::JmBattle::SetupInfo, Tz::JmBattle::SetupTop; calls Tz::JmReport::DrawMessage, Tz::MenuBase::GetMode
002a92a0	obj_type8_entry	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__JmQuest__UpdateList, Tz__JmQuest__UpdateNewMark; called by Tz::JmQuest::UpdateList, Tz::JmQuest::UpdateNewMark; calls Tz::JmInfo::GetData
002b1660	check_global_blocks	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__JmPuzzle__CtrlItemGet; called by Tz::JmPuzzle::CtrlItemGet; calls u_call4_00139d78
002b5658	global_obj_teardown	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__CmLoad__CashLoad, Tz__CmLoad__CtrlList; called by Tz::CmLoad::CashLoad, Tz::CmLoad::CtrlList, Tz::CmSave::CtrlList; calls Tz::CmSLBase::LeaveListItem, Tz::LeadDataIsActive, Tz::ScrollBar::Leave +3
002b740c	store_args_return_zero	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by SE3D__checkVolume; called by SE3D::checkVolume
002bd230	store_global_pair_bool	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by SOUND__readBgmThread, sa__EVENT__set_bgm_send; called by SOUND::readBgmThread, sa::EVENT::set_bgm_send
002bd7d8	global_cleanup	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Tz__Ending__SoundBufferFree; called by Tz::Ending::SoundBufferFree; calls to_1025f8
002c2598	search_list_first	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by dk__WM_LANDING__createSelect, dk__WM_LANDING__selectList; called by dk::WM_LANDING::createSelect, dk::WM_LANDING::selectList; calls u_tail4_00192048
002c2688	search_list_by_key	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by dk__WM_LANDING__createSelect, dk__WM_LANDING__selectList; called by dk::WM_LANDING::createSelect, dk::WM_LANDING::selectList
002cd3e0	obj_insert_quad	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Ti__Path__exec, Ti__Path__reset_active_path; called by Ti::Path::exec, Ti::Path::reset_active_path; calls YS::OBJ::get_pos
002cd428	ring_insert_entry	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Ti__Path__reset_active_path; called by Ti::Path::reset_active_path; calls Ti::Path::calc_curve_speed, Ti::Path::last_point, get_sum_fields_minus1
002cd878	obj_process_float_b	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Ti__Path__init_slope; called by Ti::Path::init_slope; calls Ti::Path::calc_curve_pos
002d48b8	float_bucket_index_d	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Ti__MGOarashiGimObj___OVR_exec; called by Ti::MGOarashiGimObj::_OVR_exec
002d7630	clear_obj_fields	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Ti__MGHachimitsu__MGHachimitsu; called by Ti::MGHachimitsu::MGHachimitsu; calls Ti::MGHachimitsu::reset_course
002dc248	const_minus_field112	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Ti__ACTION_PO_JUMP_PLAYER__control; called by Ti::ACTION_PO_JUMP_PLAYER::control; calls Ti::MGJump::config
002dd280	get_float_indexed	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (reviewed disassembly; behaviour as named); called by Ti__ACTION_PO_JUMP_PLAYER__exec_land_balloon; called by Ti::ACTION_PO_JUMP_PLAYER::exec_land_balloon; calls Ti::MGJump::config
002e0870	scale_float_sq	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (stores field32^2 / (2*a3[0]) into a1); called by Ti__ACTION_PO_JUMP_PLAYER__exec_land_balloon; called by Ti::ACTION_PO_JUMP_PLAYER::exec_land_balloon
002e3260	lookup_entry_by_half	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (scans entries at +16 matching masked a1); called by Ti__MGObj__appear, Ti__MGObj__exec_appear; called by Ti::MGObj::appear, Ti::MGObj::exec_appear
002e3f58	obj_init_floats_b	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (zeroes words 0..8 and stores constant at +12)
002e3f78	obj_init_floats_a	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (zeroes floats 0..8 and stores constant at +12)
002e9a38	scan_records_by_pair	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (scans records matching fields at +28 and +32); called by Ts__TARGET_SEARCHER__add, Ts__TARGET_SEARCHER__operator_call; called by Ts::TARGET_SEARCHER::add, Ts::TARGET_SEARCHER::operator_call
002eba78	obj_set_floats_272_276_b	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (stores two float constants, calls with 253); called by Ts__ACTION_SKATEBOARD__control; called by Ts::ACTION_SKATEBOARD::control; calls Ts::ACTION_SKATEBOARD::change_motion
002ef988	switch_two_codes	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (calls 0x105c30 then selects 21333 or 20554); called by SysDataKH2__Init, u_call4_002ef9e0; called by SysDataKH2::Init, u_call4_002ef9e0; calls REGION::Get
002eff58	check_halfwindow	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (tests (f272+f276)*0.5 <= f28)
00319930	clear_20words_blocks	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (zeroes 20 words then 3 words at +80); called by SAVERAM__Init; called by SAVERAM::Init
003199d0	clear_fields_and_blocks	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (zeroes fields 0..12 and 3 blocks from +16); called by SAVERAM__Init; called by SAVERAM::Init
00319d30	zero_4_words	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (zeroes four consecutive words); called by init_18x4_entries; called by init_18x4_entries
0031c8e8	obj_dtor_parts_b	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (sets vtable, destroys part +24, base dtor); calls YI::SEQUENCE, dk::Obj2D::dtor_base
0031e268	obj_init_float_bytes	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (sets floats and bytes 128 across 8 entries)
0031e328	list_unlink_off60	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (unlinks a1 from list using next field at +60); called by YS__CACHE_BUFF__ReadRequestSub, YS__CACHE_BUFF__clearLink; called by YS::CACHE_BUFF::ReadRequestSub, YS::CACHE_BUFF::clearLink
0031e590	big_obj_dtor_b	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (sets vtable 0x35_0bb0, destroys parts at +2920); calls YI::SEQUENCE, YI::SEQUENCE::dtor_base, YS::WINDOW::dtor_base
00321c50	list_unlink_off40	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (unlinks a1 from list using next field at +40)
00322ba8	obj_dtor_parts	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (destroys parts at +56 and +192); calls kn::DrawParam::DrawParam, ryj::PAX
00324718	list_contains_id	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (walks list from a0 testing first word == a1); called by se3d_node_is_playing, se3d_node_set_pos; called by se3d_node_is_playing, se3d_node_set_pos
00325840	list_unlink_off32	likely	notes/function_names.tsv deepseek-pass2 medium suggestion (unlinks a1 from list using next field at +32); called by menu__Window__dtor_delete; called by menu::Window::dtor_delete
```

## 3. Placeholders with no evidence

No named caller, no named callee, no text string, no table slot, no E3 hint and no function_names.tsv
suggestion. Total 848. These need reading the code (or their callers once those are named).

| unit | no-evidence placeholders | of all placeholders in unit |
|---|---|---|
| `not in any linked unit` | 31 | 32 |
| `src/anon/unit_001e0cb8.cpp` | 29 | 94 |
| `src/anon/unit_00224780.cpp` | 20 | 53 |
| `src/anon/unit_00114a90.cpp` | 17 | 39 |
| `src/anon/unit_0031b9e0.cpp` | 15 | 42 |
| `src/anon/unit_001d7458.cpp` | 13 | 32 |
| `src/anon/unit_001117d8.cpp` | 12 | 22 |
| `src/anon/unit_00133cf0.cpp` | 11 | 24 |
| `src/anon/unit_001614e8.cpp` | 11 | 33 |
| `src/anon/unit_001ada38.cpp` | 11 | 46 |
| `src/anon/unit_00131418.cpp` | 10 | 34 |
| `src/anon/unit_0013a8b8.cpp` | 10 | 54 |
| `src/anon/unit_0015cdb0.cpp` | 10 | 12 |
| `src/anon/unit_002bc978.cpp` | 10 | 28 |
| `src/anon/unit_00145600.cpp` | 9 | 18 |
| `src/anon/unit_001c0638.cpp` | 9 | 19 |
| `src/anon/unit_00149fa8.cpp` | 8 | 11 |
| `src/anon/unit_00153ea0.cpp` | 8 | 39 |
| `src/anon/unit_001d9d00.cpp` | 8 | 21 |
| `src/anon/unit_002e7658.cpp` | 8 | 12 |
| `src/anon/unit_003197d0.cpp` | 8 | 29 |
| `src/anon/unit_0011c128.cpp` | 7 | 22 |
| `src/anon/unit_00142c90.cpp` | 7 | 16 |
| `src/anon/unit_0014ecb8.cpp` | 7 | 36 |
| `src/anon/unit_00182780.cpp` | 7 | 10 |
| `src/anon/unit_00199688.cpp` | 7 | 22 |
| `src/anon/unit_001d30b0.cpp` | 7 | 11 |
| `src/anon/unit_00134668.cpp` | 6 | 10 |
| `src/harata/libdk/fade.cpp` | 6 | 15 |
| `src/anon/unit_0014d680.cpp` | 6 | 22 |
| `src/anon/unit_001b1d20.cpp` | 6 | 12 |
| `src/anon/unit_002cf260.cpp` | 6 | 19 |
| `src/sdk/libpad2.c` | 6 | 14 |
| `src/anon/unit_00144450.cpp` | 5 | 7 |
| `src/harata/libdk/targetcamera.cpp` | 5 | 16 |
| `src/yasui/libys/npc.cpp` | 5 | 21 |
| `src/anon/unit_00194790.cpp` | 5 | 14 |
| `src/anon/unit_0019fb70.cpp` | 5 | 16 |
| `src/anon/unit_001b6a50.cpp` | 5 | 15 |
| `src/anon/unit_001c7148.cpp` | 5 | 9 |
| `src/anon/unit_001ce6e8.cpp` | 5 | 8 |
| `src/anon/unit_00292e60.cpp` | 5 | 17 |
| `src/anon/unit_002da040.cpp` | 5 | 37 |
| `src/anon/unit_002e3f58.cpp` | 5 | 14 |
| `src/anon/unit_002ecdb0.cpp` | 5 | 20 |
| `src/anon/unit_0013fca8.cpp` | 4 | 18 |
| `src/anon/unit_00153158.cpp` | 4 | 6 |
| `src/anon/unit_0015cb18.cpp` | 4 | 7 |
| `src/anon/unit_0015d828.cpp` | 4 | 6 |
| `src/anon/unit_001664c0.cpp` | 4 | 17 |
| `src/anon/unit_00185d10.cpp` | 4 | 21 |
| `src/anon/unit_00195d00.cpp` | 4 | 17 |
| `src/anon/unit_001c2b58.cpp` | 4 | 8 |
| `src/anon/unit_001deb58.cpp` | 4 | 14 |
| `src/anon/unit_001f0cd8.cpp` | 4 | 5 |
| `src/anon/unit_0023f5b8.cpp` | 4 | 34 |
| `src/anon/unit_0025da20.cpp` | 4 | 9 |
| `src/anon/unit_0028c878.cpp` | 4 | 25 |
| `src/anon/unit_0028f1e0.cpp` | 4 | 22 |
| `src/anon/unit_002c6420.cpp` | 4 | 6 |
| `src/anon/unit_002e5f70.cpp` | 4 | 12 |
| `src/anon/unit_0031f2f8.cpp` | 4 | 24 |
| `src/common/title.cpp` | 3 | 3 |
| `src/common/gumimenu.cpp` | 3 | 5 |
| `src/anon/unit_00123990.cpp` | 3 | 10 |
| `src/harata/libdk/mapfile.cpp` | 3 | 14 |
| `src/anon/unit_0014d298.cpp` | 3 | 8 |
| `src/anon/unit_00153678.cpp` | 3 | 6 |
| `src/anon/unit_001611a8.cpp` | 3 | 4 |
| `src/yasui/libys/file.cpp` | 3 | 7 |
| `src/anon/unit_0016d2e0.cpp` | 3 | 6 |
| `src/yasui/libys/player.cpp` | 3 | 15 |
| `src/yasui/libys/motion.cpp` | 3 | 13 |
| `src/yasui/libys/areadata.cpp` | 3 | 4 |
| `src/yasui/libys/message.cpp` | 3 | 14 |
| `src/anon/unit_00198e40.cpp` | 3 | 7 |
| `src/anon/unit_001991a8.cpp` | 3 | 5 |
| `src/anon/unit_001a9130.cpp` | 3 | 11 |
| `src/yasui/libys/summon.cpp` | 3 | 12 |
| `src/anon/unit_001d2810.cpp` | 3 | 9 |
| `src/anon/unit_001dbfd8.cpp` | 3 | 19 |
| `src/anon/unit_002029a0.cpp` | 3 | 3 |
| `src/anon/unit_00213ea8.cpp` | 3 | 3 |
| `src/anon/unit_0021aee8.cpp` | 3 | 6 |
| `src/anon/unit_002335e8.cpp` | 3 | 8 |
| `src/anon/unit_00237068.cpp` | 3 | 9 |
| `src/anon/unit_00241fd0.cpp` | 3 | 7 |
| `src/anon/unit_00242478.cpp` | 3 | 27 |
| `src/anon/unit_002530c8.cpp` | 3 | 10 |
| `src/anon/unit_002632d0.cpp` | 3 | 14 |
| `src/anon/unit_00265580.cpp` | 3 | 21 |
| `src/anon/unit_002b3ac8.cpp` | 3 | 6 |
| `src/anon/unit_002b6f28.cpp` | 3 | 25 |
| `src/anon/unit_002b8274.cpp` | 3 | 17 |
| `src/anon/unit_002bebd0.cpp` | 3 | 16 |
| `src/anon/unit_002e2d18.cpp` | 3 | 3 |
| `src/anon/unit_002e8b50.cpp` | 3 | 3 |
| `src/sugi/flare.cpp` | 3 | 5 |
| `src/menu/tutorial_widget.cpp` | 3 | 3 |
| `src/anon/unit_00323978.cpp` | 3 | 13 |
| `src/anon/unit_001002b0.cpp` | 2 | 4 |
| `src/common/unit_00102a70.cpp` | 2 | 3 |
| `src/anon/unit_00108068.cpp` | 2 | 3 |
| `src/anon/unit_0010aef0.cpp` | 2 | 2 |
| `src/anon/unit_0010b450.cpp` | 2 | 2 |
| `src/anon/unit_00113fb0.cpp` | 2 | 2 |
| `src/anon/unit_001195a8.cpp` | 2 | 2 |
| `src/anon/unit_00127a88.cpp` | 2 | 6 |
| `src/harata/libdk/bgm.cpp` | 2 | 7 |
| `src/anon/unit_001391c8.cpp` | 2 | 8 |
| `src/anon/unit_0013dfb8.cpp` | 2 | 6 |
| `src/anon/unit_0013ef70.cpp` | 2 | 16 |
| `src/anon/unit_00141100.cpp` | 2 | 2 |
| `src/harata/libdk/area.cpp` | 2 | 8 |
| `src/anon/unit_0014b838.cpp` | 2 | 11 |
| `src/anon/unit_0014c7f0.cpp` | 2 | 11 |
| `src/harata/libdk/fpscamera.cpp` | 2 | 6 |
| `src/anon/unit_00157688.cpp` | 2 | 5 |
| `src/yasui/libys/light.cpp` | 2 | 3 |
| `src/harata/libdk/bookcamera.cpp` | 2 | 3 |
| `src/harata/libdk/lightcyclecamera.cpp` | 2 | 2 |
| `src/anon/unit_00159240.cpp` | 2 | 6 |
| `src/harata/libdk/talkcamera.cpp` | 2 | 5 |
| `src/anon/unit_0015d440.cpp` | 2 | 2 |
| `src/anon/unit_0015e070.cpp` | 2 | 2 |
| `src/harata/libdk/map_effect.cpp` | 2 | 5 |
| `src/anon/unit_00165db8.cpp` | 2 | 2 |
| `src/anon/unit_00167358.cpp` | 2 | 4 |
| `src/anon/unit_00169f98.cpp` | 2 | 11 |
| `src/anon/unit_0016c770.cpp` | 2 | 3 |
| `src/anon/unit_0016e8f8.cpp` | 2 | 15 |
| `src/anon/unit_00171e58.cpp` | 2 | 8 |
| `src/yasui/libys/friend.cpp` | 2 | 5 |
| `src/anon/unit_001855e0.cpp` | 2 | 4 |
| `src/anon/unit_00188550.cpp` | 2 | 3 |
| `src/anon/unit_00188848.cpp` | 2 | 9 |
| `src/yasui/libys/damage.cpp` | 2 | 5 |
| `src/anon/unit_0018d050.cpp` | 2 | 7 |
| `src/anon/unit_0018f140.cpp` | 2 | 2 |
| `src/anon/unit_001900d0.cpp` | 2 | 9 |
| `src/yasui/libys/status.cpp` | 2 | 9 |
| `src/anon/unit_00193be8.cpp` | 2 | 5 |
| `src/anon/unit_00196ca8.cpp` | 2 | 8 |
| `src/anon/unit_0019ea10.cpp` | 2 | 4 |
| `src/anon/unit_001a4db0.cpp` | 2 | 7 |
| `src/anon/unit_001abb28.cpp` | 2 | 26 |
| `src/anon/unit_001b14d8.cpp` | 2 | 5 |
| `src/anon/unit_001bff88.cpp` | 2 | 3 |
| `src/anon/unit_001c4050.cpp` | 2 | 2 |
| `src/anon/unit_001c4dc8.cpp` | 2 | 2 |
| `src/anon/unit_001c6c60.cpp` | 2 | 3 |
| `src/anon/unit_001ca8e0.cpp` | 2 | 11 |
| `src/anon/unit_001d4f40.cpp` | 2 | 16 |
| `src/anon/unit_001d63a8.cpp` | 2 | 3 |
| `src/anon/unit_00200578.cpp` | 2 | 2 |
| `src/anon/unit_00203b48.c` | 2 | 3 |
| `src/sasa/event_layout.cpp` | 2 | 4 |
| `src/anon/unit_00236180.cpp` | 2 | 8 |
| `src/anon/unit_0023c968.cpp` | 2 | 2 |
| `src/anon/unit_00241f20.cpp` | 2 | 2 |
| `src/anon/unit_00254020.cpp` | 2 | 17 |
| `src/anon/unit_00288b00.cpp` | 2 | 22 |
| `src/anon/unit_00290f78.cpp` | 2 | 11 |
| `src/anon/unit_002b9ab8.cpp` | 2 | 9 |
| `src/anon/unit_002bac78.cpp` | 2 | 2 |
| `src/anon/unit_002bb070.cpp` | 2 | 8 |
| `src/anon/unit_002c10e0.cpp` | 2 | 8 |
| `src/anon/unit_002c1e80.cpp` | 2 | 5 |
| `src/anon/unit_002c4ca8.cpp` | 2 | 2 |
| `src/worldmap/cameramanager.cpp` | 2 | 3 |
| `src/anon/unit_002cac58.cpp` | 2 | 2 |
| `src/taito/path.cpp` | 2 | 18 |
| `src/anon/unit_002de3c8.cpp` | 2 | 26 |
| `src/anon/unit_002e2f08.cpp` | 2 | 5 |
| `src/anon/unit_002e7b10.cpp` | 2 | 3 |
| `src/anon/unit_002eaa68.cpp` | 2 | 7 |
| `src/anon/unit_002eae08.cpp` | 2 | 3 |
| `src/anon/unit_002ec5f8.cpp` | 2 | 6 |
| `src/anon/unit_002ef1f8.cpp` | 2 | 8 |
| `src/anon/unit_002ef6b0.cpp` | 2 | 6 |
| `src/naka/libkn/trapfunctions.cpp` | 2 | 4 |
| `src/sdk/libkernl_00306698.c` | 2 | 9 |
| `src/anon/unit_0031e268.cpp` | 2 | 28 |
| `src/anon/unit_00320528.cpp` | 2 | 26 |
| `src/common/unit_001031b0.cpp` | 1 | 5 |
| `src/common/gumibattle.cpp` | 1 | 3 |
| `src/common/area.cpp` | 1 | 3 |
| `src/common/world.cpp` | 1 | 2 |
| `src/anon/unit_001085a8.cpp` | 1 | 7 |
| `src/anon/unit_0010f338.cpp` | 1 | 5 |
| `src/anon/unit_001178b8.cpp` | 1 | 5 |
| `src/harata/libdk/bgse.cpp` | 1 | 8 |
| `src/anon/unit_001374c8.cpp` | 1 | 5 |
| `src/anon/unit_00141458.cpp` | 1 | 8 |
| `src/anon/unit_00147140.cpp` | 1 | 15 |
| `src/anon/unit_00148ef0.cpp` | 1 | 3 |
| `src/anon/unit_0015a810.cpp` | 1 | 3 |
| `src/harata/libdk/bgobj.cpp` | 1 | 7 |
| `src/yasui/libys/party.cpp` | 1 | 14 |
| `src/anon/unit_0017a8f8.cpp` | 1 | 2 |
| `src/anon/unit_00180408.cpp` | 1 | 8 |
| `src/anon/unit_00183088.cpp` | 1 | 6 |
| `src/anon/unit_00189d38.cpp` | 1 | 6 |
| `src/anon/unit_00195c80.cpp` | 1 | 1 |
| `src/anon/unit_0019ee80.cpp` | 1 | 15 |
| `src/anon/unit_001a3d70.cpp` | 1 | 2 |
| `src/anon/unit_001aa980.c` | 1 | 1 |
| `src/anon/unit_001ab598.cpp` | 1 | 4 |
| `src/anon/unit_001b2780.cpp` | 1 | 11 |
| `src/anon/unit_001b82d8.cpp` | 1 | 5 |
| `src/anon/unit_001b87a0.cpp` | 1 | 4 |
| `src/yasui/libys/itemeffect.cpp` | 1 | 2 |
| `src/yasui/libys/mission.cpp` | 1 | 23 |
| `src/anon/unit_001bc568.cpp` | 1 | 21 |
| `src/anon/unit_001c4120.cpp` | 1 | 4 |
| `src/anon/unit_001c5168.cpp` | 1 | 1 |
| `src/anon/unit_001c5b90.cpp` | 1 | 9 |
| `src/anon/unit_001c6e58.cpp` | 1 | 3 |
| `src/anon/unit_001c7bc8.cpp` | 1 | 5 |
| `src/anon/unit_001ca638.cpp` | 1 | 6 |
| `src/anon/unit_001cc048.cpp` | 1 | 5 |
| `src/anon/unit_001cc868.cpp` | 1 | 6 |
| `src/anon/unit_001cd078.cpp` | 1 | 4 |
| `src/anon/unit_001cd548.cpp` | 1 | 2 |
| `src/anon/unit_001cd660.cpp` | 1 | 6 |
| `src/anon/unit_001d14e0.cpp` | 1 | 14 |
| `src/anon/unit_001d3c08.cpp` | 1 | 6 |
| `src/anon/unit_001dbbe0.cpp` | 1 | 1 |
| `src/anon/unit_001dd920.cpp` | 1 | 3 |
| `src/anon/unit_001ddcf0.cpp` | 1 | 7 |
| `src/rikeda/saveram_gumibattle.cpp` | 1 | 3 |
| `src/anon/unit_001e8ac8.cpp` | 1 | 5 |
| `src/anon/unit_001f45f8.cpp` | 1 | 1 |
| `src/anon/unit_00201bb0.cpp` | 1 | 2 |
| `src/anon/batch_w2339_gnsa.c` | 1 | 1 |
| `src/anon/unit_002086e0.cpp` | 1 | 2 |
| `src/anon/unit_0020dde8.cpp` | 1 | 6 |
| `src/anon/unit_0020e758.cpp` | 1 | 4 |
| `src/anon/unit_0020e8b0.c` | 1 | 1 |
| `src/anon/unit_0020e9f8.cpp` | 1 | 7 |
| `src/anon/batch_w3780.c` | 1 | 1 |
| `src/anon/unit_0020efe8.cpp` | 1 | 1 |
| `src/anon/unit_0020f118.cpp` | 1 | 5 |
| `src/sasa/musical_2d.cpp` | 1 | 3 |
| `src/anon/unit_0022d358.cpp` | 1 | 13 |
| `src/anon/unit_002384f8.cpp` | 1 | 3 |
| `src/tozawa/crc.cpp` | 1 | 2 |
| `src/anon/unit_0026a900.cpp` | 1 | 11 |
| `src/anon/unit_0026c450.cpp` | 1 | 17 |
| `src/anon/unit_0027a6d8.cpp` | 1 | 16 |
| `src/anon/unit_0027f2b0.cpp` | 1 | 22 |
| `src/anon/unit_00281cf0.cpp` | 1 | 7 |
| `src/anon/unit_00282c68.cpp` | 1 | 11 |
| `src/anon/unit_0028bfc0.cpp` | 1 | 4 |
| `src/anon/unit_002a7308.cpp` | 1 | 7 |
| `src/anon/unit_002b95e8.cpp` | 1 | 10 |
| `src/anon/unit_002c53c8.cpp` | 1 | 4 |
| `src/anon/unit_002c7e68.cpp` | 1 | 2 |
| `src/anon/unit_002c9998.cpp` | 1 | 3 |
| `src/taito/minigame_base.cpp` | 1 | 2 |
| `src/anon/unit_002d4548.cpp` | 1 | 14 |
| `src/anon/unit_002d62d0.cpp` | 1 | 13 |
| `src/anon/unit_002ea2b8.cpp` | 1 | 2 |
| `src/anon/unit_002eaf38.cpp` | 1 | 13 |
| `src/anon/unit_002ef938.cpp` | 1 | 3 |
| `src/anon/unit_002efcc0.c` | 1 | 1 |
| `src/sdk/libdma.c` | 1 | 1 |
| `src/sdk/sdk_asm_002f44e8.s` | 1 | 1 |
| `src/sdk/libvu0_002f4820.c` | 1 | 1 |
| `src/sdk/libcdvd_002f6870.c` | 1 | 10 |
| `src/newlib/libm/w_sqrt.c` | 1 | 1 |
| `src/sdk/libkernl_00305aa0.c` | 1 | 2 |
| `src/sdk/sdk_asm_00305e70.s` | 1 | 1 |
| `src/sdk/sdk_asm_00305fb0.s` | 1 | 1 |
| `src/sdk/sdk_asm_0030a3b0.s` | 1 | 1 |
| `src/anon/unit_00324750.cpp` | 1 | 1 |

## 4. Evidence for placeholders without a proposal

Placeholders that have some evidence but no proposed name, top 25 units only (by placeholder count).
Format: addr, current name, evidence.

### `src/anon/unit_001e0cb8.cpp` (57)

- 001e0cb8 `func_001e0cb8`: called by ryj::LAST_XEMNUS_LASER::init
- 001e0d08 `func_001e0d08`: called by ryj::LASER::move
- 001e0d68 `func_001e0d68`: called by ryj::LASER::attack
- 001e0de8 `func_001e0de8`: called by ryj::LAST_XEMNUS_LASER::setup; calls entry64_by_field32, entry64_by_field32_b
- 001e0f90 `func_001e0f90`: calls entry64_by_field32
- 001e1160 `func_001e1160`: calls entry64_by_field32_b, kn::FMatrix::rotateY
- 001e1638 `func_001e1638`: calls ryj::LASER::move
- 001e1728 `func_001e1728`: calls ryj::LASER::exec
- 001e1ce0 `func_001e1ce0`: calls ryj::LAST_XEMNUS_LASER::setup
- 001e2130 `func_001e2130`: calls ryj::LASER::attack
- 001e2298 `func_001e2298`: called by ryj::LAST_XEMNUS_LASER::ExecTask; calls YS::OBJ::is_exist
- 001e23b0 `func_001e23b0`: called by ryj::LASER::check_obj_hit; calls ::udivdi3
- 001e2660 `func_001e2660`: called by ryj::LASER::check_obj_hit
- 001e26b8 `func_001e26b8`: calls ::udivdi3
- 001e27c0 `func_001e27c0`: called by ryj::LAST_XEMNUS_LASER::Start; calls ryj::LAST_XEMNUS_LASER::init
- 001e2998 `func_001e2998`: calls AREA::Free
- 001e2b50 `func_001e2b50`: called by pppInitPartRender
- 001e2b68 `func_001e2b68`: called by pppPartDrawReady
- 001e2b78 `func_001e2b78`: calls pppAlloc
- 001e2b90 `func_001e2b90`: called by pppPartDraw
- 001e2bc8 `func_001e2bc8`: called by pppInitPartRender
- 001e2c00 `func_001e2c00`: called by ryj::EFFECT::free, ryj::EFFECT::kill, ryj::EFFECT::start; function_names.tsv low: guard_null_b
- 001e2c90 `func_001e2c90`: called by dma_wait_and_send, fill_words, hw_regs_setup +4; calls ryj_assert_fail_msg
- 001e3468 `func_001e3468`: calls sceVu0ApplyMatrix
- 001e3c18 `func_001e3c18`: called by pppPartDraw; calls ppp_counted_list_items
- 001e3c98 `func_001e3c98`: calls ryj_assert_fail_msg; E3 sim-low: pppInitVram()
- 001e3e48 `func_001e3e48`: calls ryj_assert_fail_msg; E3 sim-low: dpd_set_object_data(_pppMngSt*)
- 001e4028 `func_001e4028`: calls ryj_assert_fail_msg; E3 sim-low: dpd_set_shape_tex(int*, unsigned char*, short, short)
- 001e41e0 `func_001e41e0`: called by pppPartCalc, pppPartDraw; calls ppp_counted_list_items, ppp_counted_list_skip; function_names.tsv low: routine_1e41e0
- 001e4f00 `func_001e4f00`: calls ppp_counted_list_items, ppp_counted_list_skip
- 001e4f40 `func_001e4f40(void*)`: called by ryj::EFFECT_DATA::Setup; calls pppInitPdt, pppMoveDpd, ppp_counted_list_items; function_names.tsv medium: routine_1e4f40
- 001e50a8 `func_001e50a8`: called by ryj::EFFECT_DATA::Shift; calls pppMoveDpd, pppMovePdt, ppp_counted_list_items
- 001e51f0 `func_001e51f0`: E3 sim-low: pppDisposeTexCommon()
- 001e5220 `func_001e5220`: calls FlushCache, sceGsExecLoadImage, sceGsSetDefLoadImage
- 001e52b8 `func_001e52b8`: calls FlushCache, sceGsExecLoadImage, sceGsSetDefLoadImage; function_names.tsv medium: routine_1e52b8
- 001e5458 `func_001e5458`: called by pppPartDraw; calls ppp_counted_list_items, ppp_counted_list_skip; E3 sim-low: pppRyjMegaBirth
- 001e5610 `func_001e5610`: calls ppp_counted_list_items, ppp_counted_list_skip
- 001e5718 `func_001e5718`: called by pppPartDraw; calls ppp_counted_list_items, ppp_counted_list_skip
- 001e5898 `func_001e5898`: calls ppp_counted_list_items, ppp_counted_list_skip
- 001e5990 `func_001e5990`: calls obj_clear_header
- ... 17 more

### `src/anon/unit_0013a8b8.cpp` (42)

- 0013a8b8 `func_0013a8b8`: called by bar_rebase, bar_relocate
- 0013a9f8 `func_0013a9f8`: called by AREA::mainThread; calls dk::Monochrome::isMonochrome
- 0013aca0 `func_0013aca0`: called by dk::COMMAND_DRAW::open; calls dk::COMMAND_ONE::start
- 0013afe8 `func_0013afe8`: calls YI::SEQUENCE
- 0013b128 `func_0013b128`: called by dk::COMMAND_DRAW::resetCommandImageTask
- 0013b1a0 `func_0013b1a0`: calls dk::Obj2D::create
- 0013b258 `_Z13func_0013b258Pvi`: called by dk::COMMAND_DRAW::start
- 0013b260 `func_0013b260`: called by dk::COMMAND_DRAW::start; calls dk::COMMAND_DRAW::create
- 0013b298 `func_0013b298`: called by dk::COMMAND_DRAW::open
- 0013b2b8 `func_0013b2b8`: called by YS::PLAYER_COMMAND::check_alpha
- 0013b2d8 `func_0013b2d8`: called by dk::COMMAND_DRAW::drawBG, dk::COMMAND_DRAW::resetSpecialCommandImage, dk::COMMAND_DRAW::setCommandImage +1
- 0013b2e8 `func_0013b2e8`: called by dk::COMMAND_DRAW::recom
- 0013b2f8 `func_0013b2f8`: calls dk::COMMAND_DRAW::on
- 0013b320 `func_0013b320`: called by YS::PLAYER_COMMAND::hide; calls dk::COMMAND_DRAW::off
- 0013b3f8 `func_0013b3f8`: called by dk::Field2DD::restartCommand; calls dk::COMMAND_DRAW::create, dk::COMMAND_DRAW::on
- 0013b570 `func_0013b570`: called by dk::COMMAND_DRAW::start, u_call0_0013b458; calls MENU::isRunning, dk::Obj2D::pushManager, dk::Obj2D::selectManager; function_names.tsv low: call_103b38
- 0013b5a8 `func_0013b5a8`: called by dk::COMMAND_DRAW::start, u_call0_0013b458; calls MENU::isRunning, dk::Obj2D::popManager
- 0013b9e0 `func_0013b9e0`: called by dk::COMMAND_DRAW::drawCurrent, dk::COMMAND_DRAW::getTitleSeq; calls obj_state_is_5; E3 sim-low: dk::COMMAND_DRAW::getTitleSeq(int, int, bool&, int, int&, int&); E3 name dk__COMMAND_DRAW__getTitleSeq already used by another function
- 0013bb58 `func_0013bb58`: called by dk::COMMAND_DRAW::drawCommandPage; calls dk::COMMAND_DRAW::getTitleSeq, dk::COMMAND_DRAW::open
- 0013c6b8 `func_0013c6b8`: calls obj_has_sub
- 0013c720 `func_0013c720`: called by YS::PLAYER_COMMAND::exec
- 0013c820 `func_0013c820`: called by dk::COMMAND_DRAW::drawCurrentIcon, dk::COMMAND_DRAW::shortCut; calls dk::COMMAND_DRAW::open, dk::Obj2D::hide
- 0013c878 `func_0013c878`: called by dk::COMMAND_DRAW::update
- 0013c888 `func_0013c888`: called by dk::COMMAND_DRAW::update
- 0013c900 `func_0013c900`: called by dk::COMMAND_DRAW::update
- 0013cdc8 `func_0013cdc8`: called by dk::COMMAND_DRAW::recom; calls YI::SEQUENCE::GetParamEx
- 0013d1d0 `func_0013d1d0`: calls dk::Obj2D::localHide
- 0013d208 `func_0013d208`: calls dk::COMMAND_DRAW::getShortCutType, dk::COMMAND_DRAW::getSqd, dk::Sprite::create +4
- 0013d2d0 `func_0013d2d0`: calls dk::COMMAND_DRAW::getShortCutType, dk::COMMAND_DRAW::getSqd, dk::Sprite::create +4
- 0013d390 `func_0013d390`: called by dk::COMMAND_DRAW::drawBG; calls dk::COMMAND_DRAW::getShortCutType, dk::COMMAND_DRAW::isCommandSkip, dk::Sprite::setNum
- 0013d4c8 `func_0013d4c8`: called by dk::COMMAND_DRAW::resetSpecialCommandImage, dk::COMMAND_DRAW::setCommandImage, dk::COMMAND_DRAW::setSpecialCommandImage; calls dk::COMMAND_DRAW::resetBGskip; function_names.tsv low: routine_13d4c8
- 0013dab0 `func_0013dab0`: called by YS::SHEET::show; calls dk::GAUGE_DRAW::on
- 0013dbe0 `_Z16wtarget_0013dbe0jjjj`: called by dk::GAUGE::init
- 0013dc38 `func_0013dc38`: called by dk::GAUGE::create
- 0013dc78 `func_0013dc78(unsigned int, unsigned int, unsigned int)`: called by dk::GAUGE::cure
- 0013dd18 `func_0013dd18`: called by dk::GAUGE::getObj
- 0013dd48 `func_0013dd48`: function_names.tsv low: call_with_a1_b
- 0013dd78 `func_0013dd78`: function_names.tsv low: call_with_a1
- 0013dde8 `func_0013dde8`: called by YS::INDICATION::end
- 0013de08 `func_0013de08`: called by YS::PARTY::_OVR_exec_damage; calls dk::GAUGE::findObjIndex
- ... 2 more

### `src/anon/unit_00224780.cpp` (26)

- 002249a8 `func_002249a8`: called by sa::EVENT::musical_2d_init
- 00224cf0 `func_00224cf0`: calls sa::EVENT::checkMusicalMemory
- 00224f38 `func_00224f38`: called by sa::EVENT::set_bin_musical_target; calls FIELD::CreateTask
- 002252b0 `func_002252b0`: called by sa::EVENT::event_endThread; calls bgm_slot_set_volume, get_global_byte_36de29
- 00225788 `func_00225788`: called by sa::EVENT::event_file; calls SOUND::getBgmFileName, Tz::TaskYield, YS::FILE::IsReading +3
- 00225a68 `func_00225a68`: calls sa::EVENT::isCacheBuffFlusing
- 00225d30 `func_00225d30`: calls MOVIE::functionCall, Tz::MenuSound::isPauseActive, sa::EVENT::checkEnd +2
- 00226050 `func_00226050`: called by sa::EVENT::event_file
- 00226978 `func_00226978`: called by dk::SoftReset::softReset_thread; calls sa::EVENT::Init
- 00226ce8 `func_00226ce8`: calls Tz::TaskYield, YS::CACHE_BUFF::IsFlushing, sa::EVENT::event_end_sub +4
- 00226d88 `func_00226d88`: calls dk::Pause::disable, dk::SoftReset::disable
- 00226dc8 `func_00226dc8`: called by sa::EVENT::checkEnd, sa::EVENT::event_endThread; calls FIELD::CreateThread, SOUND::destroyEventSe, sa::EVENT::audio_free +2
- 00226e60 `func_00226e60`: called by YS::trap_camera_apply_pos; calls YS::EVENT::IsExec
- 00226ea0 `func_00226ea0`: called by sa::EVENT::event_run; calls sa::EVENT::event_end_sub
- 00226ee8 `func_00226ee8`: called by sa::EVENT::event_init; calls sa::EVENT::readWaitInit
- 00227078 `func_00227078`: called by sa::EVENT::EventTaskFinalizer
- 00227118 `_Z13func_00227118Pv`: called by YS::EVENT::set_camera_target
- 00227130 `func_00227130`: called by sa::EVENT::event_run; calls strcpy, strlen
- 002272a8 `func_002272a8`: called by sa::EVENT::event_run
- 00227858 `func_00227858`: called by sa::EVENT::readBgmBuffAlloc, sa::EVENT::readBuffAlloc
- 002278e0 `func_002278e0`: called by sa::EVENT::audio_ctrl, sa::EVENT::audio_free, sa::EVENT::read_se_data; function_names.tsv low: routine_2278e0
- 00227950 `func_00227950`: calls TASK::kill
- 00227cd8 `func_00227cd8`: called by sa::EVENT::playerOffsetCameraTask
- 00227d58 `func_00227d58`: called by sa::EVENT::light_ctrl
- 00227da8 `func_00227da8`: called by sa::EVENT::set_chara
- 00228240 `func_00228240`: called by sa::EVENT::event_task_create; calls to_1025f8; function_names.tsv medium: check_globals_8644

### `src/anon/unit_001ada38.cpp` (33)

- 001adb80 `func_001adb80`: called by YS::RECOV::Exec; calls YS::SHEET::_add_hp, YS::SHEET::max_mp
- 001adbc0 `func_001adbc0`: called by YS::RECOV::Exec; calls YS::SHEET::AllocPlayer, YS::SHEET::Free, YS::SHEET::max_drive
- 001adc48 `func_001adc48`: calls FlushCache
- 001adcf8 `func_001adcf8`: called by YS::FILE::Init; calls WORLD::GetName, YS::FILE::ReadBack, sceCdCallback +1
- 001adea8 `func_001adea8(void*)`: called by YS::FILE::LoadGumiIndex; calls YS::FILE::ReadBack
- 001adf00 `func_001adf00`: called by YS::FILE::Read; calls FlushCache, sceCdRead, to_306698_arg10; E3 sim-low: YS::SELECTOR::Get(int)
- 001ae010 `func_001ae010`: calls strcmp, strrchr; E3 sim-low: YS::SIGNAL::ClearReserve(int)
- 001ae0a0 `func_001ae0a0`: calls sceCdRead, to_306698_arg10
- 001ae1b0 `_Z16wtarget_001ae1b0jjjj`: E3 sim-low: YS::SIGNAL_HOOK::set_menu_flag(int)
- 001ae1e0 `func_001ae1e0`: E3 sim-low: YS::SIGNAL_HOOK::set_progress_flag(int)
- 001ae270 `func_001ae270`: calls strlen
- 001ae308 `func_001ae308`: function_names.tsv low: routine_1ae308
- 001ae460 `func_001ae460`: function_names.tsv low: routine_1ae460
- 001ae4c0 `func_001ae4c0`: calls sceCdRead, to_306698_arg10; function_names.tsv low: routine_1ae4c0
- 001ae590 `func_001ae590`: function_names.tsv low: routine_1ae590
- 001ae620 `func_001ae620`: calls sif_wait, to_306698_arg10; function_names.tsv low: call_2f71b0
- 001ae650 `func_001ae650`: calls sif_wait; function_names.tsv low: call_2f7e60
- 001ae690 `func_001ae690`: calls sceGsSyncV
- 001ae7d0 `func_001ae7d0`: calls sceCdRead, to_306698_arg10
- 001ae8d8 `func_001ae8d8`: calls sceCdRead, to_306698_arg10
- 001aeae0 `func_001aeae0`: called by YS::AreaStart
- 001aebf0 `func_001aebf0`: called by YS::AreaInit
- 001af290 `func_001af290`: calls AREA::Alloc, YS::GAMEOVER::GAMEOVER
- 001af2e8 `func_001af2e8`: calls AREA::Alloc, YS::GAMEOVER::GAMEOVER
- 001af328 `func_001af328`: calls AREA::Alloc, YS::GAMEOVER::GAMEOVER
- 001af360 `func_001af360`: calls AREA::Alloc, YS::GAMEOVER::GAMEOVER
- 001af778 `func_001af778`: called by YS::GAMEOVER::exec; calls YS::CACHE_BUFF::Alloc, YS::GAMEOVER::get_motion; function_names.tsv medium: call_1708f8_global
- 001afa50 `_Z16wtarget_001afa50jjjj`: called by sys_table_set_vtbl
- 001afa88 `func_001afa88`: called by YS::VOICE::Change, YS::VOICE::Read; calls Tz::TaskYield; function_names.tsv medium: routine_1afa88
- 001afe70 `func_001afe70`: called by YS::PARTY::_OVR_voice; calls YS::VOICE::GetTableNum
- 001affe0 `func_001affe0`: calls ::udivdi3
- 001b0148 `func_001b0148`: calls YS::VOICE::GetPartyNum
- 001b03b0 `_Z16wtarget_001b03b0jjjj`: calls W1637TabA

### `src/anon/unit_0031b9e0.cpp` (26)

- 0031b9e0 `func_0031b9e0`: called by dk::ObjOcc::collisionDown, dk::Octree::getOnPolygonInfo_2; function_names.tsv low: obj_clear_flags
- 0031bab8 `func_0031bab8`: called by dk::OctDrawFile::dtor; function_names.tsv medium: obj_ctor_3486a8
- 0031bc58 `func_0031bc58`: calls YI::IMAGE, YI::SEQUENCE
- 0031bcf8 `func_0031bcf8`: calls YI::IMAGE, YI::SEQUENCE
- 0031bd98 `func_0031bd98`: calls YI::IMAGE, YI::SEQUENCE; function_names.tsv low: routine_31bd98
- 0031be70 `func_0031be70`: calls ErrorRaise, YI::SEQUENCE
- 0031bed8 `func_0031bed8`: calls YI::SEQUENCE
- 0031bf50 `func_0031bf50`: calls YI::SEQUENCE
- 0031c0b8 `func_0031c0b8`: calls free
- 0031c928 `func_0031c928`: calls YI::SEQUENCE, dk::Obj2D::dtor_base, free
- 0031c980 `func_0031c980`: function_names.tsv medium: vtable_dtor_347e40_b
- 0031c9a8 `func_0031c9a8`: calls free
- 0031c9f8 `func_0031c9f8`: function_names.tsv medium: vtable_dtor_347e40
- 0031ca20 `func_0031ca20`: calls free
- 0031ca70 `func_0031ca70`: calls free
- 0031cc30 `func_0031cc30`: calls YS::MESSAGE::dup, YS::MESSAGE::get_size
- 0031cd50 `func_0031cd50`: calls YI::SEQUENCE; function_names.tsv low: obj_set_vtbl_347f98_b
- 0031d0f8 `func_0031d0f8`: calls dk::FACE::dtor
- 0031d1b8 `func_0031d1b8`: calls dk::FACE::dtor, free
- 0031d490 `func_0031d490`: calls free; E3 sim-low: dk::GAUGE_ENEMY::~GAUGE_ENEMY()
- 0031d770 `func_0031d770`: calls free
- 0031d7c0 `func_0031d7c0`: E3 sim-sandwich: dk::BILLBOARD_GUIDE::~BILLBOARD_GUIDE()
- 0031daf0 `func_0031daf0`: called by ctarget0_0015c0f8; calls dk::RectScis::RectScis
- 0031db80 `func_0031db80`: calls free
- 0031dc78 `func_0031dc78`: calls dk::Ft4::dtor, set_vtbl_3486a8, set_vtbl_348c08_b
- 0031dd50 `func_0031dd50`: function_names.tsv medium: obj_ctor_35b810

### `src/anon/unit_00114a90.cpp` (17)

- 00114ca0 `func_00114ca0`: slot 0 of D_003467b8[13] (data_00344800.c); E3 sim-vt-med: kn::Pin::~Pin()
- 00114cc8 `func_00114cc8`: calls AREA::Free, kn::FriendPersonality::dtor_base; slot 1 of D_003467b8[13] (data_00344800.c); E3 sim-vt-med: kn::Pin::~Pin()
- 001151b0 `func_001151b0`: E3 sim-low: kn::TEXAnmData::destroySurface()
- 00115268 `func_00115268`: slot 0 of D_00346e80[13] (data_00344800.c); E3 sim-vt-med: kn::Tron::~Tron()
- 00115290 `func_00115290`: calls AREA::Free, kn::FriendPersonality::dtor_base; slot 1 of D_00346e80[13] (data_00344800.c); E3 sim-vt-med: kn::Tron::~Tron()
- 00115308 `func_00115308`: E3 sim-med: kn::Goofy::Goofy(kn::Friend*, kn::FriendParam*); E3 name kn__Goofy__Goofy already used by another function
- 00115398 `func_00115398`: E3 sim-med: kn::Goofy::~Goofy()
- 001153c0 `func_001153c0`: slot 0 of D_00347050[13] (data_00344800.c); E3 sim-vt-med: kn::Jack::~Jack()
- 001153e8 `func_001153e8`: calls AREA::Free, kn::FriendPersonality::dtor_base; slot 1 of D_00347050[13] (data_00344800.c); E3 sim-vt-med: kn::Jack::~Jack()
- 00115538 `func_00115538`: slot 0 of D_00347220[13] (data_00344800.c)
- 00115560 `func_00115560`: calls AREA::Free, kn::FriendPersonality::dtor_base; slot 1 of D_00347220[13] (data_00344800.c)
- 00115690 `func_00115690`: slot 0 of D_003473c8[13] (data_00344800.c)
- 001156b8 `func_001156b8`: calls AREA::Free, kn::FriendPersonality::dtor_base; slot 1 of D_003473c8[13] (data_00344800.c); E3 sim-high: kn::Goofy::~Goofy()
- 001157a8 `func_001157a8`: slot 0 of D_00347550[13] (data_00344800.c); E3 sim-vt-med: kn::Riku::~Riku()
- 001157d0 `func_001157d0`: calls AREA::Free, kn::FriendPersonality::dtor_base; slot 1 of D_00347550[13] (data_00344800.c); E3 sim-vt-med: kn::Riku::~Riku()
- 001168c0 `func_001168c0`: called by kn::Stitch::lick; calls dpcmp, f_atan2f, fptodp; function_names.tsv low: routine_1168c0
- 00116d08 `func_00116d08`: called by kn::Stitch::lick; calls YS::MATH::FixRadian, fabsf; function_names.tsv low: routine_116d08

### `src/anon/unit_00153ea0.cpp` (30)

- 00153ea0 `func_00153ea0`: called by dk::Camera::singleCrossFadeStart; calls YS::CACHE_BUFF::Alloc, dk::CacheBuffLayout::create
- 00154100 `func_00154100`: called by dk::FACE::getFaceSed; calls YI::IMAGE::GetClutSize, YI::IMAGE::GetTexSize, dk::GAUGE_DRAW::getImage
- 00154450 `func_00154450`: calls dk::GAUGE_ENEMY::cure
- 001544b0 `func_001544b0`: calls dk::Obj2D::localHide, dk::Obj2D::localShow
- 001548a8 `func_001548a8`: calls dk::Obj2D::localShow
- 00154910 `func_00154910`: called by dk::GAUGE_ENEMY::damage
- 00154930 `func_00154930`: called by dk::GAUGE_ENEMY::damage
- 00154950 `func_00154950`: called by dk::GAUGE_ENEMY::update; calls dk::GAUGE_ENEMY::updateHP, dk::Obj2D::localHide
- 00154af0 `func_00154af0`: calls dk::Obj2D::resetLocalPauseGroup
- 00154b40 `func_00154b40`: called by YS::LOCKON::libra
- 00154cd0 `func_00154cd0`: calls YS::MATH::FixRadian, dk::Ft4Base::setRot, dk::RectParamBase::setWidthHeight +2
- 00154de8 `func_00154de8`: calls YS::MATH::FixRadian, dk::Ft4Base::setRot, dk::RectParamBase::setWidthHeight +2
- 00155300 `func_00155300`: calls dk::FACE::reload, dk::GAUGE::getObj, dk::GAUGE_FRIEND::reload
- 00155390 `_Z16wtarget_00155390jjjj`: calls dk::FACE::setFaceType_2, dk::GAUGE_FRIEND::getBaseSqNum, dk::Sprite::setNum
- 001554a8 `func_001554a8`: calls dk::GAUGE_FRIEND::cure
- 001554c0 `func_001554c0`: called by dk::GAUGE_FRIEND::update; calls dk::COMMAND_DRAW::isCommandSkip, dk::GAUGE_FRIEND::getBaseSqNum, dk::Sprite::setNum
- 00155658 `func_00155658`: called by dk::GAUGE_FRIEND::update; calls int_div_float
- 001556c0 `func_001556c0`: called by dk::GAUGE_FRIEND::update
- 00155758 `func_00155758`: called by dk::GAUGE_PLAYER::createCircle; calls YS::MATH::FixRadian
- 00155830 `func_00155830`: called by dk::GAUGE_PLAYER::createBar; calls YS::MATH::FixRadian
- 00155ab0 `func_00155ab0`: called by dk::GAUGE_PLAYER::updateMP; calls YI::SEQUENCE::SetScaleY, dk::Sprite::setOffsetPos
- 00155b58 `func_00155b58`: called by dk::GAUGE_PLAYER::updateMP; calls YI::SEQUENCE::SetScaleY, dk::Sprite::setOffsetPos
- 00155fc0 `func_00155fc0`: called by dk::GAUGE_PLAYER::createDrive, dk::GAUGE_PLAYER::reload, dk::GAUGE_PLAYER::returnNormal +2
- 00156010 `func_00156010`: called by dk::GAUGE_PLAYER::checkDispDrive, dk::GAUGE_PLAYER::updateDrive
- 001560a8 `func_001560a8`: called by dk::GAUGE_PLAYER::getDriveTimeStatus, dk::GAUGE_PLAYER::updateDrive
- 001564b0 `func_001564b0`: called by dk::GAUGE_PLAYER::create; calls Tz::Select::BeginLeave, Tz::Select::SetFlag, dk::Sprite::create
- 00156540 `func_00156540`: called by dk::GAUGE_PLAYER::updateMP; calls dk::GAUGE_PLAYER::getDriveInSqNum, dk::Obj2D::localShow, dk::Sprite::setNum
- 001565a8 `func_001565a8`: called by dk::GAUGE_PLAYER::updateMP; calls dk::Obj2D::localHide
- 00157160 `func_00157160`: calls TASK::kill, YS::FRIEND::Get, dk::GAUGE_PLAYER::checkSummonFaceTask
- 001574d8 `func_001574d8`: calls dk::GAUGE_PLAYER::setSummonFace

### `src/anon/unit_002da040.cpp` (30)

- 002da3d8 `func_002da3d8`: calls YS::OBJ::is_attach, is_field340_eq14, kn::FMatrix; slot 42 of A4[46] (data_00361f64.c)
- 002daa50 `func_002daa50`: calls Ti::LFlag::set, obj_init_field1416_bit800
- 002dab08 `func_002dab08`: slot 0 of A4[34] (data_00361f64.c)
- 002dab30 `func_002dab30`: calls AREA::Free; slot 1 of A4[34] (data_00361f64.c)
- 002dabd0 `func_002dabd0`: calls YS::OBJ::_OVR_exec; slot 5 of A4[34] (data_00361f64.c); E3 sim-med: YS::OBJ::VTABLE<Ti::MGHachimitsuGimObj>::exec(YS::OBJ*)
- 002dac50 `func_002dac50`: calls Ti::LFlag::set, obj_init_field1416_bit800
- 002dad18 `func_002dad18`: slot 0 of A4[36] (data_00361f64.c)
- 002dad40 `func_002dad40`: calls AREA::Free; slot 1 of A4[36] (data_00361f64.c)
- 002db530 `func_002db530`: function_names.tsv low: obj_set_vtbl_36
- 002db558 `func_002db558`: slot 0 of A4[36] (data_00361f64.c)
- 002db580 `func_002db580`: calls AREA::Free; slot 1 of A4[36] (data_00361f64.c)
- 002db680 `func_002db680`: calls Ti::MGHachimitsuYukidama::MGHachimitsuYukidama
- 002db708 `func_002db708`: slot 0 of A4[36] (data_00361f64.c)
- 002db730 `func_002db730`: calls AREA::Free; slot 1 of A4[36] (data_00361f64.c)
- 002db7d0 `func_002db7d0`: calls Ti::MGHachimitsuPod::set_run_effect, YS::OBJ::_OVR_exec; slot 5 of A4[36] (data_00361f64.c)
- 002db808 `func_002db808`: calls obj_init_field1416_bit800
- 002db8a8 `func_002db8a8`: calls to_2e7458
- 002db8e8 `func_002db8e8`: calls to_2e7458; slot 0 of A4[34] (data_00361f64.c)
- 002db928 `func_002db928`: calls AREA::Free, to_2e7458; slot 1 of A4[34] (data_00361f64.c)
- 002dc2b8 `func_002dc2b8`: calls Ti::Cord::Cord, Ti::MGJump::reset, Ti::MiniGame::create_task +10
- 002dc748 `func_002dc748`: calls Ti::MiniGame::dtor_base, in_even_range; slot 0 of A4[8] (data_00361f64.c)
- 002dc808 `func_002dc808`: called by Ti::MGJumpPlayer::_OVR_exec; calls Ti::MGJump::config
- 002dceb0 `func_002dceb0`: calls Ti::MGJump::config
- 002dcf18 `func_002dcf18`: calls Ti::MGJump::config
- 002dd140 `func_002dd140`: calls AREA::MapJump
- 002dd1b0 `func_002dd1b0`: calls Ti::MGJump::task_exec
- 002dd218 `func_002dd218`: calls Ti::Cord::init
- 002dd250 `func_002dd250`: called by Ti::ACTION_PO_JUMP_PLAYER::exec_land_balloon, Ti::ACTION_PO_JUMP_PLAYER::start; calls Ti::MGJump::config; function_names.tsv low: call_2dc7c8
- 002dd2b0 `func_002dd2b0`: called by Ti::ACTION_PO_JUMP_PLAYER::exec_land_balloon; calls Ti::MGJump::config
- 002dd348 `_Z16wtarget_002dd348jjjj`: calls Ti::MGJump::get_move_range

### `src/anon/unit_0014ecb8.cpp` (28)

- 0014ecf8 `func_0014ecf8`: called by dk::POLYGONSE::createSe
- 0014f0b0 `func_0014f0b0`: called by dk::Vsync::gameSpeedTask; E3 sim-low: dk::MapColor::blackFog(float)
- 0014f0e0 `func_0014f0e0`: called by sa::EVENT::blackFogTask, sa::EVENT::objMoveTask; function_names.tsv low: float_compare_call
- 0014f300 `func_0014f300(void*)`: called by dk::LAYER_MISSION::init; calls ErrorRaise, YI::SEQUENCE
- 0014f688 `func_0014f688`: calls dk::TIMER::createBase
- 0014f748 `func_0014f748`: calls u_call4_00139d78
- 0014f788 `func_0014f788`: called by YS::MISSION_WATCH::activate
- 0014f890 `func_0014f890`: calls u_call4_00139d78
- 0014f8d0 `func_0014f8d0`: called by YS::COMBOCOUNTER::activate, YS::MISSION_COUNT::activate; calls dk::COUNTER::create; function_names.tsv low: routine_14f8d0
- 0014fa48 `func_0014fa48`: called by YS::MISSION_GAUGE::activate; calls dk::MISSION_GAUGE::create
- 00150648 `func_00150648`: calls dk::COUNTER::releaseAlert
- 00150660 `func_00150660`: called by dk::COUNTER::create
- 00150e00 `_Z16wtarget_00150e00jjjj`: called by dk::TIMER::createBase; calls YI::IMAGE::ClutGray, YI::IMAGE::InitLoadImage, YI::SEQUENCE::Control +12
- 00151100 `func_00151100`: called by dk::TIMER::update
- 001514e8 `func_001514e8`: calls dk::Sprite::setNum, dk::TIMER::init
- 00151bd8 `func_00151bd8`: called by dk::MISSION_GAUGE::create
- 001520c0 `func_001520c0`: called by dk::GET_MUNNY::create; calls dk::GET_MUNNY::initNumber, dk::Sprite::setNum
- 00152100 `func_00152100`: called by dk::GET_MUNNY::create
- 00152498 `func_00152498`: called by dk::NEXT_EXP::create; calls dk::NEXT_EXP::initNumber, dk::Sprite::setNum
- 001524e8 `func_001524e8`: called by dk::NEXT_EXP::create
- 00152508 `func_00152508`: calls YI::SEQUENCE::GetParamCr, dk::Field2DD::getSqd, dk::GAUGE_DRAW::getImage +1
- 001525b8 `func_001525b8`: calls pair_get
- 00152718 `func_00152718`: calls YI::SEQUENCE::GetParamX, YI::SEQUENCE::GetParamY, YS::MESSAGEDRAW::MESSAGEDRAW +1
- 001527b8 `func_001527b8`: calls YS::MESSAGEDRAW::MESSAGEDRAW, YS::MESSAGEDRAW::draw; function_names.tsv low: routine_1527b8
- 00152910 `func_00152910`: calls dk::LEVEL_UP::calcPos, dk::LEVEL_UP_SUMMON::draw, dk::SpriteMessage::draw
- 00152990 `func_00152990`: calls pair_get
- 00152a30 `func_00152a30`: calls dk::LEVEL_UP::calcPos, dk::LEVEL_UP_SUMMON::draw, dk::SpriteMessage::draw
- 00152ae8 `func_00152ae8`: calls dk::LEVEL_UP::calcPos, dk::LEVEL_UP_SUMMON::draw, dk::SpriteMessage::draw

### `src/anon/unit_00131418.cpp` (15)

- 001319d8 `func_001319d8`: called by YI::IMAGE::ClutGray; calls atexit
- 00131e80 `func_00131e80`: called by bar_relocate; E3 sim-low: kn::rgb2gray(kn::Texture*)
- 00131f40 `_Z13func_00131f40Pv`: called by bar_release
- 00132368 `_Z13func_00132368Pvi`: called by kn::ModelObj::synchronizeAnimation
- 00132390 `func_00132390`: called by kn::ModelBG::drawCommon, kn::ModelSKL::drawNormal
- 00132720 `func_00132720`: called by kn::TEXAnmWork::play, kn::TEXAnmWork::set; calls kn::vrand_range
- 00132c68 `func_00132c68`: called by kn::TEXAnmWork::getActiveTEXAnmWork, kn::TEXAnmWork::getPixelData, kn::TEXAnmWork::getSequenceNo +6; function_names.tsv low: release_child
- 001333c8 `func_001333c8`: called by kn::UVScrollWork::play
- 001334a8 `func_001334a8`: called by kn::ModelBG::drawCommon, kn::ModelSKL::drawNormal; calls ::fixunssfsi
- 00133570 `func_00133570`: calls kn::Vif1PacketBuffer::releasePacketBuffer
- 00133690 `func_00133690`: called by kn::Vif1PacketBuffer::setPacketBuffer; calls u_call4_001336f8
- 001337f0 `_Z16wtarget_001337f0jjjj`: called by forward_sub24_to_1337f0, kn::VU1Draw::makeSendImagePacket
- 001338e8 `func_001338e8`: called by forward_sub24_to_1338e8
- 00133980 `_Z16wtarget_00133980jjjj`: called by forward_sub24_to_133980
- 00133bd0 `func_00133bd0`: calls entry16_init_flag96

### `src/anon/unit_0023f5b8.cpp` (20)

- 0023f628 `func_0023f628`: calls u_call4_00139d78
- 0023f660 `func_0023f660`: calls u_call4_00139d78
- 0023f688 `func_0023f688`: called by Tz::CmComm::CreatePlace, Tz::LayMsg::create, Tz::SmHelpMsg::Create; calls u_call4_00139d78; function_names.tsv low: routine_23f688
- 0023f6c0 `func_0023f6c0`: called by Tz::CANA::Setup, Tz::CmComm::CreatePlace, Tz::LayMsg::create +3; calls u_call4_00139d78; function_names.tsv low: routine_23f6c0
- 0023f7e0 `func_0023f7e0`: calls Tz::LayFile::Init; function_names.tsv low: obj_set_vtbl_36ebd8_then
- 0023fad0 `func_0023fad0`: called by Tz::JmPuzzle::LeaveAll, Tz::JmReport::LeaveAll, Tz::JmWorldSel::LeaveAll +2; function_names.tsv low: call_170950_field4
- 0023fb00 `func_0023fb00`: called by MENU::pauseExecTask
- 0023fb28 `func_0023fb28`: called by MENU::finalize
- 0023fc40 `func_0023fc40`: called by hbte_push_cursor_pos, mumi_push_cursor_pos, queue_push_word +3; calls memcpy; function_names.tsv low: routine_23fc40
- 0023fcd0 `func_0023fcd0`: called by hbte_pop_cursor_pos, heco_pop_cursor_pos, mumi_pop_cursor_pos +3; calls memcpy; function_names.tsv low: routine_23fcd0
- 0023fdc0 `func_0023fdc0`: called by ttarget0_002b47a0
- 002402e0 `func_002402e0`: called by Tz::MCard::GetFname; calls REGION::Get; function_names.tsv low: call_105c30
- 002408d0 `func_002408d0`: called by Tz::CmSave::CtrlChkFreeSize, Tz::CmSave::CtrlList, Tz::MCard::ChkFileSize +1; calls round_up_1024; function_names.tsv low: routine_2408d0
- 00241528 `func_00241528`: called by Tz::CmSave::CtrlDataSave, Tz::CmSave::CtrlSysSave; calls YI::MCARD::EntryDelete, strlen; function_names.tsv low: routine_241528
- 00241568 `func_00241568`: called by Tz::CmSave::CtrlDataSave, Tz::CmSave::CtrlSysSave; calls YI::MCARD::EntryMakeFile; function_names.tsv low: routine_241568
- 002415a0 `func_002415a0`: called by Tz::CmLoad::CtrlDataLoad, Tz::CmLoad::CtrlLoadList, Tz::CmSave::CtrlDataSave +2; calls YI::MCARD::EntryRead; function_names.tsv low: routine_2415a0
- 00241608 `func_00241608`: called by Tz::CmSave::CtrlDataSave, Tz::CmSave::CtrlSysSave; calls YI::MCARD::EntryWrite; function_names.tsv low: routine_241608
- 002416d8 `func_002416d8`: calls Tz::MCard::GetSystemMode; function_names.tsv low: routine_2416d8
- 002418b8 `func_002418b8`: called by Tz::CmSLBase::SetupList
- 002419e8 `func_002419e8`: called by Tz::CmSave::CtrlList

### `src/anon/unit_001614e8.cpp` (19)

- 00161540 `_Z13func_00161540Pvi`: called by dk::BgObj::ctor_a, dk::BgObj::ctor_b
- 00161548 `func_00161548`: called by dk::Motion::start; calls bar_find_nth
- 001616d8 `func_001616d8`: called by dk::Motion::Motion, dk::Motion::start; calls fmatrix_set_identity
- 001616f0 `func_001616f0`: called by dk::Motion::addTime
- 001617c8 `func_001617c8`: called by dk::Camera::createSingleCameraTask
- 001619e8 `func_001619e8`: called by dk::Camera::crossFadeStartTask; calls TASK_MANAGER::killTasks, getFieldMode
- 00161a10 `func_00161a10`: calls kn::setCameraNumber
- 00161a28 `func_00161a28`: calls kn::setCameraNumber
- 00162070 `func_00162070`: calls dk::Camera::crossFadeStart
- 001623b0 `func_001623b0`: called by dk::Camera::crossFadeStartTask, sa::EVENT::event_end_sub; calls TASK_MANAGER::killTasks, getFieldMode; function_names.tsv low: call_102c80
- 00162408 `func_00162408`: called by dk::OctCollFile::getOnPolygon
- 001628d8 `func_001628d8`: called by dk::OctCollFile::getLineCrossPolygon
- 00162a88 `func_00162a88`: calls dk::Aabbox::getCenter
- 00162b68 `func_00162b68`: called by dk::POLYGONSE::calc
- 00162bb0 `func_00162bb0`: called by dk::OctCollFile::collideWithWorld, dk::POLYGONSE::calc; function_names.tsv low: routine_162bb0
- 00162c28 `func_00162c28`: called by dk::OctCollFile::collideWithWorld, dk::POLYGONSE::calc; calls atexit
- 00163168 `func_00163168`: called by dk::POLYGONSE::calc
- 00163210 `func_00163210`: E3 sim-low: dk::Fog::checkDisable()
- 00163650 `func_00163650`: function_names.tsv low: vec3_diff_quads

### `src/anon/unit_001d7458.cpp` (17)

- 001d7458 `func_001d7458`: called by YS::MASSOBJ::Create; calls YS::PRIZE::PRIZE
- 001d74c8 `func_001d74c8`: slot 0 of D_003527f0[26] (data_003509b0.c)
- 001d74f8 `func_001d74f8`: calls AREA::Free, u_call4_001a4e30; slot 1 of D_003527f0[26] (data_003509b0.c)
- 001d7970 `func_001d7970`: called by YS::BATTLE::SysInit
- 001d7cd0 `func_001d7cd0`: called by YS::ENEMY::ENEMY; calls YS::OBJ::is_kinoko, YS::PIERROT; function_names.tsv low: routine_1d7cd0
- 001d7ec8 `func_001d7ec8`: called by YS::PARTY::PARTY, YS::PARTY::ctor_b; function_names.tsv medium: call_1d7f10_index
- 001d8010 `func_001d8010`: calls YS::MISSION::GetCurrent, YS::MISSION::IsExec, YS::MISSION::activate_2d
- 001d8070 `func_001d8070`: called by YS::MISSION::Deactivate2d
- 001d8248 `func_001d8248`: called by YS::MISSION::CodeParser
- 001d8550 `func_001d8550`: called by YS::MISSION::CodeParser
- 001d8908 `func_001d8908`: calls YS::MISSION2D::disable, YS::MISSION::GetCurrent, YS::MISSION::IsExec
- 001d93f0 `func_001d93f0`: called by YS::MISSION::CodeParser
- 001d94f8 `func_001d94f8`: called by YS::JUMPER::exec; calls YS::MEMBER::get_part, YS::SAVERAM_BATTLE::get_partram, get_bits5_at +1; E3 sim-low: YS::UNDRESS::Exec(YS::MEMBER, YS::MEMBER const*)
- 001d9630 `func_001d9630`: calls YS::ITEM::Get; function_names.tsv low: routine_1d9630
- 001d9980 `_Z16wtarget_001d9980jjjj`: called by YS::BATTLE_REPORT::GetResultPicture; calls SAVERAM::GetGameLevel, Tz::Jiminy::GetAccomplishmentRate
- 001d9a18 `_Z16wtarget_001d9a18jjjj`: calls ::udivdi3
- 001d9b40 `func_001d9b40`: called by YS::AREADATA::SETINDEX::parse_code; calls ::udivdi3

### `(none)` (1)

- 01f18014 `_Z16wtarget_01f18014jjjj`: called by D_001043e8, D_001044f0

### `src/anon/unit_003197d0.cpp` (18)

- 00319df8 `func_00319df8`: calls AREA::Free, YS::OBJ_ATTACK::clear, YS::VOICE_IOP::dtor +1
- 00319e90 `func_00319e90`: called by YS::OBJ::get_move_to_space_pos, kn::Friend::canWarp
- 00319f60 `func_00319f60`: slot 18 of D_003509c0[22] (data_003509b0.c); E3 sim-low: YS::OBJ::VTABLE<kn::Friend>::show(YS::OBJ*)
- 0031a030 `func_0031a030`: slot 20 of D_00350ce0[34] (data_003509b0.c)
- 0031a048 `func_0031a048`: calls YS::OBJ_ATTACK::combo_start; slot 19 of D_00350ce0[34] (data_003509b0.c); E3 sim-med: YS::STDOBJ::VTABLE<kn::Friend>::attack_combo_start(YS::STDOBJ*)
- 0031a060 `_Z13func_0031a060Pv`: called by kn::Stitch::Stitch
- 0031a1a0 `func_0031a1a0`: function_names.tsv low: routine_31a1a0
- 0031a350 `func_0031a350`: called by u_call0_00137fb8; calls ErrorRaise, YI::IMAGE, YI::SEQUENCE
- 0031a6d0 `func_0031a6d0`: calls free
- 0031a790 `func_0031a790`: calls dk::TREASURE_BOX_INFO::dtor, dk::TREASURE_PRIZE_INFO::dtor
- 0031a830 `_Z13func_0031a830Pv`: called by dk::ObjOcc::init, dk::OctDrawFile::OctDrawFile, dk::WM_LANDING::WM_LANDING +1
- 0031a850 `func_0031a850`: E3 sim-high: dk::TREASURE_INFO_BASE::operator=(dk::TREASURE_INFO_BASE const&)
- 0031acc0 `func_0031acc0`: called by Tz::JmDiagram::Exit, Tz::JmDic::Exit, Tz::JmPuzzle::Exit +1; calls YI::SEQUENCE; function_names.tsv low: obj_set_vtbl_chain
- 0031ad00 `func_0031ad00`: calls YI::SEQUENCE
- 0031ae58 `func_0031ae58`: calls bar_count_type, bar_find_nth
- 0031b3b8 `func_0031b3b8`: called by ttarget0_0013d820; calls ErrorRaise, YI::IMAGE, YI::SEQUENCE; function_names.tsv low: routine_31b3b8
- 0031b4f0 `func_0031b4f0`: called by ttarget0_0013d820; calls YI::SEQUENCE
- 0031b7c8 `func_0031b7c8`: E3 sim-vt-med: dk::RectParamBase::~RectParamBase()

### `src/anon/unit_00324808.cpp` (28)

- 00324808 `func_00324808`: calls YS::OBJ_ATTACK::clear, YS::SINGLETON_SE::dtor, YS::VOICE_EE::dtor +1
- 00324898 `func_00324898`: calls AREA::Free, YS::OBJ_ATTACK::clear, YS::SINGLETON_SE::dtor +2
- 00324938 `func_00324938`: calls YS::OBJ_ATTACK::clear, big_obj_dtor
- 00324980 `func_00324980`: calls AREA::Free, YS::OBJ_ATTACK::clear, big_obj_dtor
- 00324a30 `func_00324a30`: calls AREA::Free
- 00324b08 `func_00324b08`: calls AREA::Free, YS::OBJ_ATTACK::clear, big_obj_dtor
- 00324d50 `func_00324d50`: called by obj_ctor_copy
- 00324eb8 `func_00324eb8`: calls YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base, u_call4_0016a358
- 00324f38 `func_00324f38`: calls AREA::Free, YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base +1
- 00325040 `func_00325040`: calls AREA::Free, YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base +1
- 00325158 `func_00325158`: calls AREA::Free, YS::OBJ_ATTACK::clear, YS::VOICE_IOP::dtor +1
- 003251f8 `func_003251f8`: calls AREA::Free
- 00325218 `func_00325218`: calls YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base, u_call4_0016a358
- 00325298 `func_00325298`: calls AREA::Free, YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base +1
- 003253e0 `func_003253e0`: slot 0 of A4[44] (data_00361f64.c)
- 00325408 `func_00325408`: calls AREA::Free, u_call4_002d0f38; slot 1 of A4[44] (data_00361f64.c)
- 00325498 `func_00325498`: slot 1 of A4[46] (data_00361f64.c)
- 00325528 `func_00325528`: slot 0 of A4[46] (data_00361f64.c)
- 00325550 `func_00325550`: calls AREA::Free, u_call4_002d0f38; slot 1 of A4[46] (data_00361f64.c)
- 00325590 `func_00325590`: slot 18 of A4[22] (data_00361f64.c)
- 003255b8 `func_003255b8`: calls _ZdlPv, set_vtbl_362d20; slot 19 of A4[22] (data_00361f64.c)
- 00325618 `func_00325618`: calls _ZdlPv, set_vtbl_362d20; slot 19 of A4[22] (data_00361f64.c)
- 00325678 `func_00325678`: calls _ZdlPv, set_vtbl_362d20; slot 19 of A4[22] (data_00361f64.c)
- 003256c0 `func_003256c0`: slot 10 of A4[12] (data_00361f64.c)
- 00325700 `func_00325700`: calls YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base, u_call4_0016a358; slot 0 of A4[22] (data_00361f64.c)
- 00325780 `func_00325780`: calls AREA::Free, YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base +1; slot 1 of A4[22] (data_00361f64.c)
- 00325818 `func_00325818`: slot 1 of A4[6] (data_00361f64.c)
- 003259a0 `func_003259a0`: calls YI::SEQUENCE, YI::WIN_SEQ::dtor, YS::WINDOW::dtor_base +1; slot 1 of A4[8] (data_00361f64.c); E3 sim-high: YS::WINDOW_TUTORIAL::~WINDOW_TUTORIAL()

### `src/anon/unit_002748a0.cpp` (26)

- 00274e08 `func_00274e08`: called by Tz::Jiminy::PauseThread, Tz::Jiminy::WMInit; calls YS::MESSAGE::Init; function_names.tsv medium: call_192290_when_bit2
- 00274e50 `func_00274e50`: called by Tz::Jiminy::PauseThread; calls YS::MESSAGE::Exit; function_names.tsv medium: flag_bits_4_2
- 00275af8 `func_00275af8`: called by Tz::Jiminy::Setup; calls Tz::MenuCursor::Create, u_call4_00139d78
- 00275c78 `func_00275c78`: called by Tz::Jiminy::FadeOutAll; calls Tz::Select::FadeOut
- 00275cb8 `func_00275cb8`: called by Tz::Jiminy::LeaveAll; calls dk::Obj2D::leave, u_call4_00139d78
- 00275dd0 `func_00275dd0`: called by Tz::JmCollection::Control, Tz::JmReport::Control; function_names.tsv medium: report_49_52
- 00275e08 `func_00275e08`: calls dk::Obj2D::leave, u_call4_00139d78
- 00275ec8 `func_00275ec8`: calls u_call4_00139d78
- 00275f08 `func_00275f08`: calls u_call4_00139d78, u_tail4_00192048
- 00276300 `func_00276300`: called by Tz::Jiminy::FadeOutAll; calls Tz::Jiminy::SetParentSeqNum
- 00276368 `_Z16ctarget_00276368jjjj`: called by Tz::Jiminy::SetParentSeqNum, Tz::JmAlbum::Control, Tz::JmAlbum::PhotoControl +20; calls u_call4_00139d78
- 002763c8 `func_002763c8`: called by Tz::Jiminy::LeaveAll
- 00276410 `func_00276410`: called by Tz::Jiminy::PauseThread; calls Tz::CmSLBase::GetLeadMesId, Tz::LeadDataSetText
- 00276438 `func_00276438`: called by Tz::Jiminy::Control, Tz::Jiminy::Draw; calls Tz::Select::GetItemMax, Tz::Select::isCreated; function_names.tsv low: routine_276438
- 00276578 `func_00276578`: called by Tz::JmWorldSel::Control
- 00276598 `func_00276598`: called by Tz::Jiminy::Setup
- 00276a18 `func_00276a18`: called by Tz::Jiminy::LeaveSeqTbl; calls u_call4_00139d78; function_names.tsv low: routine_276a18
- 00276a90 `func_00276a90`: calls u_call4_00139d78; function_names.tsv low: routine_276a90
- 00276b10 `func_00276b10`: called by Tz::Jiminy::LeaveSeqTbl; calls u_call4_00139d78
- 00276b90 `func_00276b90`: calls u_call4_00139d78; function_names.tsv low: routine_276b90
- 00276df8 `func_00276df8`: called by Tz::Jiminy::CreateHelp; calls u_call4_00139d78; function_names.tsv medium: refresh_block_3812
- 00276e28 `func_00276e28`: called by Tz::Jiminy::Draw, Tz::Jiminy::LeaveAll; calls dk::Obj2D::leave; function_names.tsv medium: check_global_3556_then_276df8
- 00276f38 `func_00276f38`: calls u_call4_00139d78
- 00276f60 `func_00276f60`: calls dk::Obj2D::leave, u_call4_00139d78
- 00276fe8 `func_00276fe8`: calls Tz::CmAbility::Init
- 00277008 `func_00277008`: calls Tz::CmAbility::Exit

### `src/anon/unit_002bc978.cpp` (15)

- 002bc978 `func_002bc978`: E3 sim-low: __std___6_se_cpp_3f78209c
- 002bc988 `_Z13func_002bc988Pv`: called by SE_BANK::getBackGroundBank
- 002bca78 `func_002bca78`: called by sound_set_se_impl; calls find_entry12_set_field
- 002bcb60 `func_002bcb60`: called by sound_set_se_impl; calls find_entry12_set_field, table_find_two_words
- 002bcc60 `func_002bcc60`: called by SOUND::setSeEventBank; calls SE_BANK::objectClear, SE_BANK::objectDestroy, find_entry12_set_field
- 002bccd8 `func_002bccd8`: called by SOUND::setGumiSe; calls find_entry12_set_field, table_find_word
- 002bd188 `func_002bd188`: calls ssl_clear_bank
- 002bd1c0 `func_002bd1c0`: calls ssl_clear_bank
- 002bd218 `func_002bd218`: called by u_tail0_002b9ad0
- 002bd250 `func_002bd250`: called by dk::BGM::typeHold
- 002bd680 `func_002bd680`: called by Tz::MenuSound::SetPause
- 002bd730 `func_002bd730`: called by Tz::Ending::SoundSetup
- 002bd760 `func_002bd760`: called by Tz::Ending::CtrlInfo; function_names.tsv low: call_with_a2_b
- 002bd870 `func_002bd870`: calls YS::FILE::ReadBack_2; E3 sim-low: worldmap::CameraManager::update()
- 002bda38 `func_002bda38`: calls YS::CACHE_BUFF::Clear, YS::CACHE_BUFF::Free, YS::LIBRETTO::Free +1

### `src/anon/unit_0031e268.cpp` (22)

- 0031e2c8 `func_0031e2c8`: called by YS::VM::stop
- 0031e398 `func_0031e398`: calls AREA::Free, YI::SEQUENCE; E3 sim-med: YS::TUTORIAL_PAUSE::~TUTORIAL_PAUSE()
- 0031e690 `func_0031e690`: calls YS::OBJ_ATTACK::clear, YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base +2
- 0031e740 `func_0031e740`: calls AREA::Free, YS::OBJ_ATTACK::clear, YS::SINGLETON_SE::dtor +3
- 0031e820 `func_0031e820`: calls YS::OBJ_ATTACK::clear, YS::VOICE_IOP::dtor, big_obj_dtor
- 0031e878 `func_0031e878`: calls AREA::Free, YS::OBJ_ATTACK::clear, YS::VOICE_IOP::dtor +1; E3 sim-low: YS::OBJ::VTABLE<kn::Friend>::_delete(YS::OBJ*)
- 0031e948 `func_0031e948`: calls YS::OBJ_ATTACK::clear, YS::VOICE_IOP::dtor, big_obj_dtor
- 0031e9a0 `func_0031e9a0`: calls AREA::Free, YS::OBJ_ATTACK::clear, YS::VOICE_IOP::dtor +1
- 0031ea80 `func_0031ea80`: calls AREA::Free, YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base +1; E3 sim-rerun-high: YS::OBJ::VTABLE<YS::PRIZEOBJ>::_delete(YS::OBJ*)
- 0031eb68 `func_0031eb68`: calls YS::OBJ_ATTACK::clear, big_obj_dtor
- 0031ebb0 `func_0031ebb0`: calls AREA::Free, YS::OBJ_ATTACK::clear, big_obj_dtor
- 0031ebf8 `func_0031ebf8`: calls YS::OBJ_ATTACK::clear, YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base +1
- 0031ec98 `func_0031ec98`: calls AREA::Free, YS::OBJ_ATTACK::clear, YS::SINGLETON_SE::dtor +2
- 0031ed48 `func_0031ed48`: calls YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base, u_call4_0016a358
- 0031edc8 `func_0031edc8`: calls AREA::Free, YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base +1
- 0031ee68 `func_0031ee68`: function_names.tsv medium: list_unlink_off192
- 0031eed8 `func_0031eed8`: calls YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base, u_call4_0016a358
- 0031ef58 `func_0031ef58`: calls AREA::Free, YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base +1; E3 sim-high: YS::OBJ::VTABLE<YS::STDOBJ>::_delete(YS::OBJ*)
- 0031f008 `func_0031f008`: calls AREA::Free, u_call4_0016a358
- 0031f0c0 `func_0031f0c0`: calls AREA::Free, YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base +1; E3 sim-high: YS::OBJ::VTABLE<YS::TREASURE_BOX>::_delete(YS::OBJ*)
- 0031f168 `func_0031f168`: called by YS::SHEET::AllocParty
- 0031f238 `func_0031f238`: calls AREA::Free

### `src/anon/unit_00242478.cpp` (22)

- 002427d8 `func_002427d8`: called by Tz::MUMI::CtrlTop
- 00242908 `func_00242908`: called by Tz::CmLoad::CtrlDataLoad, YS::CONTINUE::Load; calls Tz::Config::isVibration, YI::VIBRATION::Disable, YI::VIBRATION::Enable
- 00242980 `func_00242980`: calls getSaveRam
- 002429c0 `func_002429c0`: calls getSaveRam
- 00242a68 `func_00242a68`: called by Tz::CmConfig::GetConfig; calls getSaveRam; function_names.tsv medium: get_bits1_2
- 00242a90 `func_00242a90`: called by Tz::CmConfig::SetConfig; calls getSaveRam
- 00243020 `func_00243020`: called by MENU::exec, Tz::SubMenu::Start; calls MENU::getType, MENU::isPauseMenu, MENU::isRunning +1
- 00243130 `func_00243130`: calls YS::CACHE_BUFF::Free
- 00243150 `func_00243150`: called by Tz::MenuBasic::MenuThread, Tz::SubMenu::Init; function_names.tsv low: global_short_check_b
- 00243190 `func_00243190`: called by Tz::SubMenu::Start; E3 sim-low: Tz::TimeDraw::isExist()
- 002442b8 `func_002442b8`: called by Tz::HEFT::Control; calls Tz::MenuBase::IncSMode, Tz::MenuBase::NextModeToMode, Tz::MenuBase::PadSE +12
- 00244888 `func_00244888`: called by Tz::HEFT::Draw; calls Tz::Select::GetItemMax, Tz::Select::isCreated
- 00244988 `func_00244988`: called by Tz::HEFT::CtrlTop; calls Tz::Select::GetCurrent, global_flag_nonzero
- 002449c0 `func_002449c0`: called by Tz::HEFT::Setup; calls Tz::Select::SetCurrent, global_flag_nonzero
- 00244a10 `func_00244a10`: called by Tz::HEFT::Setup; calls Tz::Jiminy::isFullOpen, YS::MINIGAME::GetScore
- 00244a60 `func_00244a60`: called by Tz::HEFT::Setup; calls Tz::HEFT::UpdateScore, Tz::MenuCursor::Create, YS::MENUFLAG::Check +3
- 00244ee8 `func_00244ee8`: called by Tz::HEFT::Draw, Tz::HEFT::DrawSelector, Tz::HEFT::LoopAll +3; function_names.tsv low: guard_null_arg
- 00246708 `func_00246708`: called by Tz::HECO::Control, Tz::HECO::Draw; calls Tz::Select::GetItemMax, Tz::Select::isCreated; function_names.tsv medium: teardown_global_4832
- 00246868 `func_00246868`: called by Tz::HECO::CtrlSel, Tz::HECO::Cur2SelPos, Tz::HECO::DrawSelector +1; function_names.tsv low: call_246840
- 002468a0 `func_002468a0`: called by Tz::HECO::Draw, Tz::HECO::DrawSelector, Tz::HECO::LoopAll +1; calls Tz::SubMenu::GetCallSignal; function_names.tsv low: routine_2468a0
- 002469a0 `func_002469a0`: called by Tz::HECO::CreateNewMark, Tz::HECO::CtrlSel, Tz::HECO::DrawSelector +5; calls Tz::HECO::Cur2SelPos; function_names.tsv low: loop_count_3
- 00246a08 `func_00246a08`: called by Tz::HECO::Setup; calls Tz::Jiminy::isFullOpen, Tz::SubMenu::GetCallSignal, YS::MINIGAME::GetScore

### `src/anon/unit_00321728.cpp` (23)

- 003217b0 `func_003217b0`: calls YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base, u_call4_0016a358; slot 0 of D_00352780[24] (data_003509b0.c)
- 00321830 `func_00321830`: calls AREA::Free, YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base +1; slot 1 of D_00352780[24] (data_003509b0.c); E3 sim-rerun2-high: YS::OBJ::VTABLE<YS::SHOPPOINT>::_delete(YS::OBJ*)
- 003218c8 `func_003218c8`: calls YS::OBJ_ATTACK::clear, big_obj_dtor; slot 0 of D_00352878[32] (data_003509b0.c)
- 00321910 `func_00321910`: calls AREA::Free, YS::OBJ_ATTACK::clear, big_obj_dtor; slot 1 of D_00352878[32] (data_003509b0.c); E3 sim-high: YS::OBJ::VTABLE<YS::PIERROT>::_delete(YS::OBJ*)
- 00321958 `func_00321958`: calls YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base, u_call4_0016a358; slot 0 of D_00352908[22] (data_003509b0.c)
- 003219d8 `func_003219d8`: calls AREA::Free, YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base +1; slot 1 of D_00352908[22] (data_003509b0.c)
- 00321b00 `func_00321b00`: calls AREA::Free; slot 1 of D_00352a20[6] (data_003509b0.c)
- 00321b48 `func_00321b48`: calls YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base, u_call4_0016a358; slot 0 of D_00352a78[22] (data_003509b0.c)
- 00321bc8 `func_00321bc8`: calls AREA::Free, YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base +1; slot 1 of D_00352a78[22] (data_003509b0.c)
- 00321e60 `func_00321e60`: slot 4 of D_0035e028[10] (data_0035e020.c)
- 00321ef8 `func_00321ef8`: slot 3 of D_0035e050[8] (data_0035e020.c)
- 00321f70 `func_00321f70`: slot 4 of D_0035e050[8] (data_0035e020.c)
- 00322008 `func_00322008`: slot 3 of D_0035e168[10] (data_0035e020.c)
- 00322080 `func_00322080`: slot 4 of D_0035e168[10] (data_0035e020.c)
- 00322118 `func_00322118`: slot 4 of D_0035e190[10] (data_0035e020.c)
- 003221b0 `func_003221b0`: slot 3 of D_0035e190[10] (data_0035e020.c)
- 00322418 `func_00322418`: calls ErrorRaise, YI::SEQUENCE
- 00322608 `func_00322608`: calls YI::SEQUENCE, dk::Obj2D::dtor_base; slot 4 of D_0035e238[18] (data_0035e020.c); E3 sim-sib-med: sa::MUSICAL_INPUT::~MUSICAL_INPUT()
- 00322a98 `func_00322a98`: slot 3 of D_0035e320[8] (data_0035e020.c)
- 00322b10 `func_00322b10`: slot 4 of D_0035e320[8] (data_0035e020.c)
- 00322e18 `func_00322e18`: slot 4 of D_0035ebb8[8] (data_0035e020.c)
- 00323408 `func_00323408`: called by Tz::CmParty::Init
- 003237e0 `func_003237e0`: called by Tz::SimpleStat::Init

### `src/anon/unit_001abb28.cpp` (23)

- 001abb28 `func_001abb28`: calls YI::SEQUENCE, YI::SEQUENCE::Init, YS::FONT::GetImage +1; function_names.tsv medium: obj_ctor_1abb28
- 001abb78 `func_001abb78`: called by YS::TURNPAGE::set; calls YI::SEQUENCE::SetNumber
- 001abba8 `func_001abba8`: called by YS::TURNPAGE::draw; calls YI::SEQUENCE::Control, YI::SEQUENCE::Draw
- 001abd10 `_Z16wtarget_001abd10jjjj`: called by YS::WINDOW_BASE::set_select
- 001abd30 `func_001abd30`: calls YI::SEQUENCE, YI::SEQUENCE::Init, YS::FONT::GetImage +1
- 001abd90 `func_001abd90`: called by YS::WINDOW_BASE::WINDOW_BASE; calls YI::SEQUENCE, YI::SEQUENCE::Init, YS::FONT::GetImage +1; function_names.tsv medium: obj_ctor_1abd90
- 001abe48 `_Z16ctarget_001abe48jjjj`: called by YS::WINDOW_BASE::page_end; calls YI::SEQUENCE::SetNumber
- 001abf00 `func_001abf00`: calls YI::SEQUENCE::GetPlayMode
- 001abfd8 `func_001abfd8`: calls YI::SEQUENCE, YI::SEQUENCE::Init, YS::FONT::GetImage +1
- 001ac028 `func_001ac028`: called by YS::WINDOW_BASE::WINDOW_BASE; calls YI::SEQUENCE, YI::SEQUENCE::Init, YS::FONT::GetImage +1; function_names.tsv medium: obj_ctor_1ac028
- 001ac0d0 `func_001ac0d0`: called by YS::WINDOW_BASE::update; calls YI::SEQUENCE::SetNumber
- 001ac108 `func_001ac108`: called by YS::WINDOW_BASE::_draw; calls YI::SEQUENCE::Control, YI::SEQUENCE::Draw
- 001ac1d0 `func_001ac1d0`: called by YS::WINDOW_BASE::update; calls YI::SEQUENCE::GetPlayMode
- 001ac208 `func_001ac208`: calls YI::SEQUENCE, YI::SEQUENCE::Init, YS::FONT::GetImage +1
- 001ac2a8 `_Z16wtarget_001ac2a8jjjj`: calls YI::SEQUENCE::SetNumber
- 001ac310 `func_001ac310`: called by YS::WINDOW_TUTORIAL::draw; calls YI::SEQUENCE::Control, YI::SEQUENCE::Draw
- 001ac378 `func_001ac378`: called by YS::WINDOW_BASE::WINDOW_BASE, YS::WINDOW_CREDIT::WINDOW_CREDIT; calls YS::FONTSTYLE::Get, YS::MESSAGEDRAW::MESSAGEDRAW, u_tail4_00192048
- 001ac858 `func_001ac858`: calls YS::MESSAGEDRAW::set_window
- 001ac970 `func_001ac970`: called by YS::WINDOW_BALLOON::WINDOW_BALLOON, YS::WINDOW_CHECK::WINDOW_CHECK, YS::WINDOW_TALK::WINDOW_TALK; calls YI::SEQUENCE, YI::SEQUENCE::Init, YI::SEQUENCE::SetNumber +3; strings "CDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`"; function_names.tsv low: routine_1ac970
- 001ad0f8 `func_001ad0f8`: called by YS::WINDOW_BALLOON::open_window, YS::WINDOW_TALK::open_window, YS::trap_message_open +1; function_names.tsv low: routine_1ad0f8
- 001ad330 `func_001ad330`: called by worldmap::MessageWidget::MessageWidget; calls YI::SEQUENCE, YS::MESSAGEDRAW::set_font_size, YS::WINDOW_TUTORIAL::WINDOW_TUTORIAL; function_names.tsv low: routine_1ad330
- 001ad4a8 `func_001ad4a8`: calls YS::MESSAGEDRAW::set_page, YS::WINDOW_BASE::set_tail
- 001ad5f0 `func_001ad5f0`: calls YS::SELECTOR::SetPauseMode, dk::Timer::pauseOn

### `src/anon/unit_002de3c8.cpp` (23)

- 002de750 `func_002de750`: calls obj_init_field1416_bit800
- 002de7e8 `func_002de7e8`: slot 0 of A4[36] (data_00361f64.c)
- 002de810 `func_002de810`: calls AREA::Free; slot 1 of A4[36] (data_00361f64.c)
- 002deaa0 `func_002deaa0`: slot 19 of A4[20] (data_00361f64.c)
- 002deda8 `func_002deda8`: called by Ti::ACTION_PO_JUMP::control, Ti::ACTION_PO_JUMP_PLAYER::control; calls YS::OBJ::get_pos
- 002df0d8 `func_002df0d8`: slot 16 of A4[22] (data_00361f64.c)
- 002df140 `func_002df140`: function_names.tsv low: routine_2df140
- 002df160 `func_002df160`: called by Ti::ACTION_PO_JUMP::start
- 002df198 `_Z13func_002df198Pv`: called by Ti::ACTION_PO_JUMP_PLAYER::check_collision
- 002df1a0 `_Z13func_002df1a0Pv`: called by Ti::ACTION_PO_JUMP::start
- 002df1a8 `func_002df1a8`: function_names.tsv low: to_2dd348_global
- 002dfac0 `func_002dfac0`: calls obj_init_with_floats
- 002dfb10 `func_002dfb10`: calls obj_init_with_floats
- 002e0898 `func_002e0898`: calls Ti::Cord::get_vertical_pos, fabsf; slot 9 of A4[22] (data_00361f64.c)
- 002e0be0 `func_002e0be0`: calls AREA::GetAllocator, Ti::Afp::Afp, Ti::MapPathOpt::MapPathOpt +9
- 002e0ec8 `func_002e0ec8`: calls Ti::Afp::dtor, Ti::MiniGame::dtor_base, _ZdlPv; slot 0 of A4[14] (data_00361f64.c)
- 002e1020 `func_002e1020`: called by Ti::MG_ALEscape::MG_ALEscape; calls Ti::MG_ALEscape::player_control_ok
- 002e10d0 `func_002e10d0`: called by Ti::ACTION_AL_ESCAPE::control, Ti::ACTION_AL_ESCAPE_CARPET::control; function_names.tsv low: call_with_flag1
- 002e1108 `func_002e1108`: called by Ti::ACTION_AL_ESCAPE::control
- 002e1140 `func_002e1140`: called by Ti::ACTION_AL_ESCAPE_CARPET::control; function_names.tsv low: obj_call_2e71a0
- 002e13d8 `func_002e13d8(int)`: calls Ti::Afp::calc_all_matrix
- 002e1440 `func_002e1440`: called by Ti::MG_ALEscape::_check_collision; calls fabsf
- 002e1770 `func_002e1770`: calls Ti::MG_ALEscape::task_update_camera

### `src/anon/unit_00320528.cpp` (24)

- 003207a0 `func_003207a0`: slot 0 of D_003512e8[20] (data_003509b0.c)
- 003207c8 `func_003207c8`: calls AREA::Free, u_call4_0016a358; slot 1 of D_003512e8[20] (data_003509b0.c); E3 sim-med: YS::OBJ::VTABLE<YS::MASSOBJ>::_delete(YS::OBJ*)
- 00320938 `func_00320938`: calls YS::ACTION_TORNADO::CalcMovement; slot 7 of D_00351348[12] (data_003509b0.c)
- 00320968 `func_00320968`: calls YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base, u_call4_0016a358; slot 0 of D_003513a8[24] (data_003509b0.c)
- 003209e8 `func_003209e8`: calls AREA::Free, YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base +1; slot 1 of D_003513a8[24] (data_003509b0.c); E3 med: YS::OBJ::VTABLE<YS::PRIZE>::_delete(YS::OBJ*)
- 00320af0 `func_00320af0`: calls AREA::Free, YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base +1; slot 1 of D_00351408[24] (data_003509b0.c)
- 00320bc0 `func_00320bc0`: calls AREA::Free, YS::OBJ_ATTACK::clear, big_obj_dtor; slot 1 of D_00351468[34] (data_003509b0.c)
- 00320c58 `func_00320c58`: slot 0 of D_00351580[32] (data_003509b0.c)
- 00320c80 `func_00320c80`: calls AREA::Free, u_call4_0031ffc0; slot 1 of D_00351580[32] (data_003509b0.c)
- 00320d30 `func_00320d30`: calls AREA::Free, YS::SINGLETON_SE::dtor, YS::VOICE_EE::dtor +1; slot 1 of D_00351618[22] (data_003509b0.c)
- 00320da8 `func_00320da8`: calls YS::SINGLETON_SE::dtor, YS::VOICE_EE::dtor, u_call4_0016a358; slot 0 of D_00351cd8[24] (data_003509b0.c)
- 00320e20 `func_00320e20`: calls AREA::Free, YS::SINGLETON_SE::dtor, YS::VOICE_EE::dtor +1; slot 1 of D_00351cd8[24] (data_003509b0.c)
- 00320e98 `func_00320e98`: calls YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base, u_call4_0016a358; slot 0 of D_00351d38[24] (data_003509b0.c)
- 00320f18 `func_00320f18`: calls AREA::Free, YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base +1; slot 1 of D_00351d38[24] (data_003509b0.c)
- 00320fa8 `func_00320fa8`: calls YS::OBJ_ATTACK::clear, YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base +2; E3 sim-med: YS::OBJ::VTABLE<YS::PLAYER>::_delete(YS::OBJ*); function_names.tsv low: routine_320fa8
- 003211c0 `func_003211c0`: calls YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base, u_call4_0016a358; slot 0 of D_00352140[26] (data_003509b0.c)
- 00321240 `func_00321240`: calls AREA::Free, YS::SINGLETON_SE::dtor, YS::VOICE::dtor_base +1; slot 1 of D_00352140[26] (data_003509b0.c)
- 00321338 `func_00321338`: calls AREA::Free, YS::OBJ_ATTACK::clear, YS::SINGLETON_SE::dtor +2; slot 1 of D_003521e0[42] (data_003509b0.c)
- 003213a8 `func_003213a8`: calls YS::OBJ_ATTACK::clear, YS::VOICE_IOP::dtor, big_obj_dtor; slot 0 of D_00352288[42] (data_003509b0.c)
- 00321400 `func_00321400`: calls AREA::Free, YS::OBJ_ATTACK::clear, YS::VOICE_IOP::dtor +1; slot 1 of D_00352288[42] (data_003509b0.c)
- 00321498 `func_00321498`: calls YS::OBJ_ATTACK::clear, YS::VOICE_IOP::dtor, big_obj_dtor; slot 0 of D_00352410[42] (data_003509b0.c)
- 003214f0 `func_003214f0`: calls AREA::Free, YS::OBJ_ATTACK::clear, YS::VOICE_IOP::dtor +1; slot 1 of D_00352410[42] (data_003509b0.c)
- 003215a8 `func_003215a8`: calls AREA::Free, YS::OBJ_ATTACK::clear, YS::VOICE_IOP::dtor +1; slot 1 of D_003524b8[42] (data_003509b0.c); E3 sim-high: YS::OBJ::VTABLE<YS::PARTY>::_delete(YS::OBJ*)
- 00321648 `func_00321648`: calls YS::MISSION_GAUGE::destroy, _ZdlPv; slot 7 of D_00352560[10] (data_003509b0.c)

### `src/anon/unit_0028c878.cpp` (17)

- 0028d188 `func_0028d188`: called by Tz::ItemStat, Tz::LightCur::Create
- 0028d708 `func_0028d708`: calls dk::Obj2D::resetSeqAlphaOnly, dk::Sprite::setColorRate
- 0028d730 `func_0028d730`: calls Tz::Select::GetItemMax, Tz::Select::GetItemPtr
- 0028dba0 `func_0028dba0`: calls Tz::Select::IsSeqDone, Tz::Select::isCreated
- 0028e0d8 `func_0028e0d8`: called by Tz::CmComm::CreateMunnyTime, Tz::ScrollBar::Create; calls Tz::MultiSeq::InitSqd, Tz::MultiSeq::create, dk::Obj2D::create; function_names.tsv low: routine_28e0d8
- 0028e190 `func_0028e190`: calls Tz::MultiSeq::setExMode, Tz::MultiSeq::setParent
- 0028e650 `func_0028e650`: calls u_call4_00139d78
- 0028e6c0 `func_0028e6c0`: calls YI::SEQUENCE::GetLoopMode, u_call4_00139d78
- 0028e748 `func_0028e748`: called by Tz::ScrollBar::Create; function_names.tsv low: routine_28e748
- 0028e798 `func_0028e798`: called by Tz::ScrollBar::Create; function_names.tsv low: routine_28e798
- 0028e820 `func_0028e820`: calls u_call4_00139d78
- 0028e920 `func_0028e920`: calls u_call4_00139d78
- 0028e970 `func_0028e970`: calls u_call4_00139d78
- 0028e9d0 `func_0028e9d0`: calls YI::SEQUENCE::GetActiveXY, u_call4_00139d78
- 0028ea30 `func_0028ea30`: calls YI::SEQUENCE::GetActiveXY, u_call4_00139d78
- 0028eb00 `func_0028eb00`: calls u_call4_00139d78
- 0028eb38 `func_0028eb38`: calls u_call4_00139d78

