/* The game's constructor and destructor tables, written from source.
   Makefile pastes this file into kh2.ld at the "@CTORS_DTORS@" line (ee-ld 2.12 has no INCLUDE
   inside SECTIONS). build_elf.py normalize copies both sections into kh2.elf and stops if a byte
   differs from the retail game. See notes/data.md.

   Retail layout (gcc 2.9 crtstuff): 0xFFFFFFFF, the entries in link (= address) order, 0.
   .ctors 0x37a4b4-0x37a6e8: 141 words = head + 139 constructors + end.
   .dtors 0x37a6e8-0x37a800:  70 words = head +  68 destructors  + end.
   Entries:
   - KEEP(unit.o(.ctors/.dtors)): a linked unit whose C++ source has static constructors; gcc wrote
     the one-word entry pointing at its local _GLOBAL__I_.../_GLOBAL__D_... function (98 entries).
   - LONG(ABSOLUTE(func_...)): the unit's source writes the static init/exit function as a plain global
     function, so the unit has no .ctors/.dtors entry of its own (109 entries). ABSOLUTE() is
     needed: ee-ld 2.12 writes a bare symbol in LONG() as its offset inside its own section.
   - Head and end words: crtbegin/crtend's list markers; no unit holds them.
   A unit that gains a .ctors/.dtors entry must be listed here at its place (by address); the
   catch-all KEEP(*(...)) would otherwise make the table too long and the build stops.
   No fixed address: .ctors starts at __kh2_ordered_end, the end of the game's code and data, which
   build_elf.py link-sections writes (retail 0x37a4b4 in the normal build; after the last placed
   section in the shift test), and .dtors follows it. Every entry is a relocation or a symbol value,
   so the tables follow the code when it moves. */

  . = __kh2_ordered_end;
  .ctors : {
    __CTOR_LIST__ = .;  /* crtstuff's name for the table start (data words point here) */
    LONG(0xFFFFFFFF)  /* list head (crtbegin; no unit) */
    KEEP(out/build/src/global/unit_00101d50.o(.ctors))  /* _GLOBAL__I_D_0032b91c */
    LONG(ABSOLUTE(FIELD__static_init))  /* src/common/unit_00102a70.cpp */
    KEEP(out/build/src/common/title.o(.ctors))  /* _GLOBAL__I_D_0032b9a0 */
    LONG(ABSOLUTE(MENU__static_init))  /* src/common/unit_001031b0.cpp */
    KEEP(out/build/src/common/gumibattle.o(.ctors))  /* _GLOBAL__I_D_0032ba48 */
    KEEP(out/build/src/common/gumimenu.o(.ctors))  /* _GLOBAL__I_D_0032ba90 */
    KEEP(out/build/src/common/area.o(.ctors))  /* _GLOBAL__I_D_0032bad8 */
    KEEP(out/build/src/common/saveram.o(.ctors))  /* _GLOBAL__I_func_00105748 */
    KEEP(out/build/src/common/shop.o(.ctors))  /* _GLOBAL__I_D_0033cb80 */
    LONG(ABSOLUTE(camera_global_ctors))  /* src/naka/libkn/camera.cpp */
    LONG(ABSOLUTE(unit_0010aef0__static_init))  /* src/anon/unit_0010aef0.cpp */
    LONG(ABSOLUTE(kn__Friend__static_init))  /* src/anon/unit_001117d8.cpp */
    LONG(ABSOLUTE(_Z23kn__Stitch__static_initjjjj))  /* src/anon/unit_001195a8.cpp */
    LONG(ABSOLUTE(func_0011c0e8))  /* src/anon/unit_0011b3f8.cpp */
    LONG(ABSOLUTE(_Z23kn__Motion__static_initjjjj))  /* src/anon/unit_00127a88.cpp */
    LONG(ABSOLUTE(_Z21kn__Vif1__static_initP8BD_VALUE))  /* src/anon/unit_00133cf0.cpp */
    KEEP(out/build/src/anon/unit_00134668.o(.ctors))  /* _GLOBAL__I_D_00347cc0 */
    KEEP(out/build/src/harata/libdk/bgm.o(.ctors))  /* _GLOBAL__I_D_00347d30 */
    LONG(ABSOLUTE(_Z22dk__Obj2D__static_initP8BD_VALUE))  /* src/anon/unit_001391c8.cpp */
    KEEP(out/build/src/harata/libdk/field2dd.o(.ctors))  /* _GLOBAL__I_D_00347fb0 */
    LONG(ABSOLUTE(unit_0013a8b8__static_init))  /* src/anon/unit_0013a8b8.cpp */
    LONG(ABSOLUTE(_Z26unit_00141100__static_initP8BD_VALUE))  /* src/anon/unit_00141100.cpp */
    LONG(ABSOLUTE(_Z23dk__Octree__static_initjjjj))  /* src/anon/unit_00142c90.cpp */
    LONG(ABSOLUTE(_Z26unit_00148ef0__static_initP8BD_VALUE))  /* src/anon/unit_00148ef0.cpp */
    KEEP(out/build/src/harata/libdk/area.o(.ctors))  /* _GLOBAL__I_D_00348d68 */
    LONG(ABSOLUTE(unit_00149fa8__static_init))  /* src/anon/unit_00149fa8.cpp */
    KEEP(out/build/src/harata/libdk/fade.o(.ctors))  /* _GLOBAL__I_func_0014a918 */
    LONG(ABSOLUTE(_Z26unit_0014c7f0__static_initjjjj))  /* src/anon/unit_0014c7f0.cpp */
    KEEP(out/build/src/anon/unit_0014d298.o(.ctors))  /* _GLOBAL__I_D_00349e28 */
    LONG(ABSOLUTE(_Z26unit_0014d680__static_initP8BD_VALUE))  /* src/anon/unit_0014d680.cpp */
    KEEP(out/build/src/harata/libdk/fpscamera.o(.ctors))  /* _GLOBAL__I_D_0034a3f0 */
    KEEP(out/build/src/anon/unit_00157688.o(.ctors))  /* _GLOBAL__I_func_00157688 */
    KEEP(out/build/src/yasui/libys/light.o(.ctors))  /* _GLOBAL__I_D_0034a998 */
    KEEP(out/build/src/harata/libdk/bookcamera.o(.ctors))  /* _GLOBAL__I_D_0034a9b0 */
    KEEP(out/build/src/harata/libdk/lightcyclecamera.o(.ctors))  /* _GLOBAL__I_D_0034a9f0 */
    KEEP(out/build/src/anon/unit_00159240.o(.ctors))  /* _GLOBAL__I_D_0034aa08 */
    KEEP(out/build/src/harata/libdk/talkcamera.o(.ctors))  /* _GLOBAL__I_D_0034aa10 */
    KEEP(out/build/src/harata/libdk/targetcamera.o(.ctors))  /* _GLOBAL__I_D_0034aa30 */
    LONG(ABSOLUTE(dk__MapColor__static_init))  /* src/anon/unit_0015cb18.cpp */
    KEEP(out/build/src/anon/unit_0015cdb0.o(.ctors))  /* _GLOBAL__I_D_0034af38 */
    KEEP(out/build/src/anon/unit_0015d440.o(.ctors))  /* _GLOBAL__I_D_0034af40 */
    LONG(ABSOLUTE(unit_0015e070__static_init))  /* src/anon/unit_0015e070.cpp */
    KEEP(out/build/src/harata/libdk/map_effect.o(.ctors))  /* _GLOBAL__I_D_0034c6f0 */
    KEEP(out/build/src/anon/unit_001611a8.o(.ctors))  /* _GLOBAL__I_func_001610c0 */
    LONG(ABSOLUTE(dk__ObjOcc__static_init))  /* src/anon/unit_00165db8.cpp */
    LONG(ABSOLUTE(_Z26unit_001664c0__static_initjjjj))  /* src/anon/unit_001664c0.cpp */
    KEEP(out/build/src/anon/unit_00167358.o(.ctors))  /* _GLOBAL__I_D_0034d3c0 */
    KEEP(out/build/src/yasui/libys/file.o(.ctors))  /* _GLOBAL__I_D_0034d800 */
    LONG(ABSOLUTE(_ZN3v2613func_0016d280Ejjjj))  /* src/anon/unit_0016c770.cpp */
    LONG(ABSOLUTE(YS__static_init))  /* src/anon/unit_0016d2e0.cpp */
    LONG(ABSOLUTE(_ZN2YS20trap_sysobj_is_existEP8BD_VALUE))  /* src/anon/unit_0016e8f8.cpp */
    LONG(ABSOLUTE(_Z21YS__trap2_static_initjjjj))  /* src/anon/unit_00171e58.cpp */
    KEEP(out/build/src/yasui/libys/player.o(.ctors))  /* _GLOBAL__I_func_00177dc8 */
    LONG(ABSOLUTE(YS__ACTION__static_init))  /* src/anon/unit_0017a8f8.cpp */
    KEEP(out/build/src/yasui/libys/friend.o(.ctors))  /* _GLOBAL__I__ZN2f021YS__FRIEND__ctor_baseEPhjj */
    KEEP(out/build/src/yasui/libys/areadata.o(.ctors))  /* _GLOBAL__I_D_0034ecc0 */
    KEEP(out/build/src/anon/unit_00182780.o(.ctors))  /* _GLOBAL__I_D_0034ed00 */
    LONG(ABSOLUTE(YS__ACT__static_init))  /* src/anon/unit_00188550.cpp */
    LONG(ABSOLUTE(_Z20YS__NPC__static_initjjjj))  /* src/yasui/libys/npc.cpp */
    KEEP(out/build/src/yasui/libys/damage.o(.ctors))  /* _GLOBAL__I_func_0018c8b8 */
    LONG(ABSOLUTE(_ZN2YS18trap_btlobj_targetEP8BD_VALUE))  /* src/anon/unit_0018d050.cpp */
    LONG(ABSOLUTE(_Z23YS__TARGET__static_initjjjj))  /* src/anon/unit_001900d0.cpp */
    KEEP(out/build/src/yasui/libys/status.o(.ctors))  /* _GLOBAL__I_D_0034f240 */
    KEEP(out/build/src/yasui/libys/message.o(.ctors))  /* _GLOBAL__I_func_00191f20 */
    LONG(ABSOLUTE(_Z20YS__OBJ__static_initjjjj))  /* src/anon/unit_00193be8.cpp */
    LONG(ABSOLUTE(_Z22YS__EVENT__static_initjjjj))  /* src/anon/unit_00196ca8.cpp */
    KEEP(out/build/src/anon/unit_00198e40.o(.ctors))  /* _GLOBAL__I_func_00198d50 */
    KEEP(out/build/src/anon/unit_001991a8.o(.ctors))  /* _GLOBAL__I_func_001991a8 */
    LONG(ABSOLUTE(YS__UNIT_GROUP__static_init))  /* src/anon/unit_00199688.cpp */
    LONG(ABSOLUTE(_Z21YS__BLUR__static_initjjjj))  /* src/anon/unit_0019ea10.cpp */
    LONG(ABSOLUTE(_Z26unit_0019fb70__static_initjjjj))  /* src/anon/unit_0019fb70.cpp */
    LONG(ABSOLUTE(unit_001a3d70__static_init))  /* src/anon/unit_001a3d70.cpp */
    LONG(ABSOLUTE(YS__PRIZE__static_init))  /* src/anon/unit_001a4db0.cpp */
    KEEP(out/build/src/yasui/libys/magic.o(.ctors))  /* _GLOBAL__I_D_00350800 */
    KEEP(out/build/src/anon/unit_001a6a10.o(.ctors))  /* _GLOBAL__I_func_001a6a10 */
    KEEP(out/build/src/yasui/libys/bg.o(.ctors))  /* _GLOBAL__I_D_00350990 */
    KEEP(out/build/src/anon/unit_001a82f0.o(.ctors))  /* _GLOBAL__I__Z25YS__TREASURE__TABLE___getjjjj */
    KEEP(out/build/src/anon/unit_001ab598.o(.ctors))  /* _GLOBAL__I_D_01c6cc60 */
    KEEP(out/build/src/anon/unit_001abb28.o(.ctors))  /* _GLOBAL__I_func_001abad8 */
    LONG(ABSOLUTE(_Z26unit_001ada38__static_initjjjj))  /* src/anon/unit_001ada38.cpp */
    LONG(ABSOLUTE(YS__LIGHT__static_init))  /* src/anon/unit_001b14d8.cpp */
    LONG(ABSOLUTE(YS__ITEMPIC__static_init))  /* src/anon/unit_001b1d20.cpp */
    LONG(ABSOLUTE(_Z26unit_001b6a50__static_initjjjj))  /* src/anon/unit_001b6a50.cpp */
    KEEP(out/build/src/anon/unit_001b82d8.o(.ctors))  /* _GLOBAL__I__Z27YS__LIBRETTO__make_filenamePc */
    KEEP(out/build/src/anon/unit_001b87a0.o(.ctors))  /* _GLOBAL__I__Z23progress_table_set_wldfjjjj */
    KEEP(out/build/src/yasui/libys/itemeffect.o(.ctors))  /* _GLOBAL__I__ZN2YS11ITEM_EFFECTC2EP3OBJjj */
    LONG(ABSOLUTE(YS__MISSION__static_init))  /* src/yasui/libys/mission.cpp */
    LONG(ABSOLUTE(_Z29YS__ATTACK_CHECK__static_initjjjj))  /* src/anon/unit_001bff88.cpp */
    LONG(ABSOLUTE(_Z26unit_001c0638__static_initjjjj))  /* src/anon/unit_001c0638.cpp */
    LONG(ABSOLUTE(_Z26unit_001c4050__static_initjjjj))  /* src/anon/unit_001c4050.cpp */
    LONG(ABSOLUTE(_Z26unit_001c4dc8__static_initjjjj))  /* src/anon/unit_001c4dc8.cpp */
    LONG(ABSOLUTE(_Z26unit_001c6c60__static_initjjjj))  /* src/anon/unit_001c6c60.cpp */
    LONG(ABSOLUTE(YS__PRIZEEFFECT__static_init))  /* src/anon/unit_001c7148.cpp */
    LONG(ABSOLUTE(YS__SUMMON__static_init))  /* src/yasui/libys/summon.cpp */
    KEEP(out/build/src/yasui/libys/mutex.o(.ctors))  /* _GLOBAL__I__ZN2YS5MUTEX4lockEi */
    LONG(ABSOLUTE(func_001cbfe8))  /* src/anon/unit_001ca8e0.cpp */
    LONG(ABSOLUTE(unit_001cd548__static_init))  /* src/anon/unit_001cd548.cpp */
    LONG(ABSOLUTE(_Z26unit_001cd660__static_initjjjj))  /* src/anon/unit_001cd660.cpp */
    LONG(ABSOLUTE(_Z34YS__ACTION_LM_DOLPHIN__static_initjjjj))  /* src/anon/unit_001d2810.cpp */
    KEEP(out/build/src/anon/unit_001d30b0.o(.ctors))  /* _GLOBAL__I_func_001d30b0 */
    KEEP(out/build/src/anon/unit_001d35e0.o(.ctors))  /* _GLOBAL__I_YS__BGHIT__check_line */
    LONG(ABSOLUTE(YS__CROWD_N_MU060__static_init))  /* src/anon/unit_001d63a8.cpp */
    LONG(ABSOLUTE(unit_001d7458__global_ctors))  /* src/anon/unit_001d7458.cpp */
    LONG(ABSOLUTE(_Z26unit_001d9d00__static_initjjjj))  /* src/anon/unit_001d9d00.cpp */
    KEEP(out/build/src/anon/unit_001dbbe0.o(.ctors))  /* _GLOBAL__I_D_00352ad0 */
    KEEP(out/build/src/anon/unit_001dd920.o(.ctors))  /* _GLOBAL__I_func_001dd920 */
    LONG(ABSOLUTE(_Z30ryj__PAX__MANAGER__static_initjjjj))  /* src/anon/unit_001deb58.cpp */
    KEEP(out/build/src/anon/unit_001e0398.o(.ctors))  /* _GLOBAL__I__ZN7PadWaveC2Ev */
    KEEP(out/build/src/rikeda/saveram_gumibattle.o(.ctors))  /* _GLOBAL__I__ZN3ryj18SAVERAM_GUMIBATTLEC2Ev */
    LONG(ABSOLUTE(_Z22sa__EVENT__static_initjjjj))  /* src/anon/unit_00224780.cpp */
    KEEP(out/build/src/sasa/event_layout.o(.ctors))  /* _GLOBAL__I__Z28sa__EVENT__getLayoutFileNamePc */
    KEEP(out/build/src/anon/unit_00241f20.o(.ctors))  /* _GLOBAL__I_src_anon_unit_00241f20.cppoKey7b */
    LONG(ABSOLUTE(_Z22Tz__CmTop__static_initjjjj))  /* src/anon/unit_00254020.cpp */
    LONG(ABSOLUTE(_Z25Tz__MenuItem__static_initjjjj))  /* src/anon/unit_0028bfc0.cpp */
    LONG(ABSOLUTE(_Z21sound_cpp_global_ctorjjjj))  /* src/anon/unit_002b9ab8.cpp */
    KEEP(out/build/src/anon/unit_002bac78.o(.ctors))  /* _GLOBAL__I_func_002bac78 */
    LONG(ABSOLUTE(se_cpp_global_ctor))  /* src/anon/unit_002bb8b0.cpp */
    LONG(ABSOLUTE(_Z26unit_002bebd0__static_initjjjj))  /* src/anon/unit_002bebd0.cpp */
    KEEP(out/build/src/anon/unit_002c1e80.o(.ctors))  /* _GLOBAL__I_func_002c1e80 */
    LONG(ABSOLUTE(_Z27dk__WM_LANDING__static_initjjjj))  /* src/anon/unit_002c4ca8.cpp */
    KEEP(out/build/src/worldmap/cameramanager.o(.ctors))  /* _GLOBAL__I__ZN8worldmap13CameraManagerC2Ev */
    LONG(ABSOLUTE(worldmap__Camera__static_init))  /* src/anon/unit_002c6420.cpp */
    LONG(ABSOLUTE(worldmap__CloseUpCamera__static_init))  /* src/anon/unit_002cac58.cpp */
    LONG(ABSOLUTE(_Z21Ti__Path__static_initjjjj))  /* src/taito/path.cpp */
    LONG(ABSOLUTE(_Z26Ti__MG_ALEscape__task_execjjjj))  /* src/anon/unit_002de3c8.cpp */
    KEEP(out/build/src/anon/unit_002e2d18.o(.ctors))  /* _GLOBAL__I_Ti__MG_EHSidecar__current_move_to_next_point */
    KEEP(out/build/src/anon/unit_002e2f08.o(.ctors))  /* _GLOBAL__I_func_002e2ed0 */
    LONG(ABSOLUTE(_Z26unit_002e5f70__static_initjjjj))  /* src/anon/unit_002e5f70.cpp */
    KEEP(out/build/src/anon/unit_002e7658.o(.ctors))  /* _GLOBAL__I__ZN10Flag2e7688C2Ev */
    LONG(ABSOLUTE(_Z15Ts__static_initjjjj))  /* src/anon/unit_002e7b10.cpp */
    KEEP(out/build/src/anon/unit_002e8b50.o(.ctors))  /* _GLOBAL__I_func_002e8b50 */
    KEEP(out/build/src/sugi/flare.o(.ctors))  /* _GLOBAL__I_D_01e2bfa0 */
    LONG(ABSOLUTE(Ts__ACTION_DICE__static_init))  /* src/anon/unit_002eaa68.cpp */
    KEEP(out/build/src/anon/unit_002eae08.o(.ctors))  /* _GLOBAL__I_D_003634e8 */
    KEEP(out/build/src/anon/unit_002ec5f8.o(.ctors))  /* _GLOBAL__I_func_002ec5f8 */
    LONG(ABSOLUTE(_Z26unit_002ecdb0__static_initjjjj))  /* src/anon/unit_002ecdb0.cpp */
    KEEP(out/build/src/menu/tutorial_widget.o(.ctors))  /* _GLOBAL__I__ZN4menu14TutorialWidgetC2Ei */
    KEEP(out/build/src/anon/unit_002ef6b0.o(.ctors))  /* _GLOBAL__I_D_003638c0 */
    KEEP(out/build/src/naka/libkn/trapfunctions.o(.ctors))  /* _GLOBAL__I__ZN2kn15trap_empty_funcEP8BD_VALUE */
    KEEP(*(.ctors))  /* none: every .ctors input is listed above (a new one makes the table too long) */
    LONG(0)  /* end of list (crtend; no unit) */
  }

  /* .dtors follows .ctors directly (retail 0x37a6e8). */
  .dtors : {
    __DTOR_LIST__ = .;  /* crt_dtors_ptr, the exit-time destructor cursor, starts at __DTOR_LIST__ + 4 */
    LONG(0xFFFFFFFF)  /* list head (crtbegin; no unit) */
    KEEP(out/build/src/common/gumimenu.o(.dtors))  /* _GLOBAL__D_D_0032ba90 */
    KEEP(out/build/src/common/saveram.o(.dtors))  /* _GLOBAL__D_func_00105748 */
    LONG(ABSOLUTE(func_00108048))  /* src/naka/libkn/camera.cpp */
    LONG(ABSOLUTE(func_00113608))  /* src/anon/unit_001117d8.cpp */
    LONG(ABSOLUTE(func_00119bd8))  /* src/anon/unit_001195a8.cpp */
    LONG(ABSOLUTE(func_0011c108))  /* src/anon/unit_0011b3f8.cpp */
    LONG(ABSOLUTE(func_00127ea8))  /* src/anon/unit_00127a88.cpp */
    LONG(ABSOLUTE(func_001345a0))  /* src/anon/unit_00133cf0.cpp */
    KEEP(out/build/src/anon/unit_00134668.o(.dtors))  /* _GLOBAL__D_D_00347cc0 */
    LONG(ABSOLUTE(func_0013a348))  /* src/anon/unit_001391c8.cpp */
    LONG(ABSOLUTE(func_00141438))  /* src/anon/unit_00141100.cpp */
    LONG(ABSOLUTE(func_00144430))  /* src/anon/unit_00142c90.cpp */
    KEEP(out/build/src/harata/libdk/area.o(.dtors))  /* _GLOBAL__D_D_00348d68 */
    LONG(ABSOLUTE(func_0014a8f8))  /* src/anon/unit_00149fa8.cpp */
    KEEP(out/build/src/harata/libdk/fade.o(.dtors))  /* _GLOBAL__D_func_0014a918 */
    KEEP(out/build/src/anon/unit_0014d298.o(.dtors))  /* _GLOBAL__D_D_00349e28 */
    LONG(ABSOLUTE(func_0014e2a0))  /* src/anon/unit_0014d680.cpp */
    KEEP(out/build/src/yasui/libys/light.o(.dtors))  /* _GLOBAL__D_D_0034a998 */
    KEEP(out/build/src/harata/libdk/bookcamera.o(.dtors))  /* _GLOBAL__D_D_0034a9b0 */
    KEEP(out/build/src/harata/libdk/targetcamera.o(.dtors))  /* _GLOBAL__D_D_0034aa30 */
    KEEP(out/build/src/anon/unit_0015cdb0.o(.dtors))  /* _GLOBAL__D_D_0034af38 */
    KEEP(out/build/src/anon/unit_0015d440.o(.dtors))  /* _GLOBAL__D_D_0034af40 */
    LONG(ABSOLUTE(func_0015eb88))  /* src/anon/unit_0015e070.cpp */
    KEEP(out/build/src/harata/libdk/map_effect.o(.dtors))  /* _GLOBAL__D_D_0034c6f0 */
    LONG(ABSOLUTE(func_001672a8))  /* src/anon/unit_001664c0.cpp */
    KEEP(out/build/src/anon/unit_00167358.o(.dtors))  /* _GLOBAL__D_D_0034d3c0 */
    LONG(ABSOLUTE(func_0016e8d8))  /* src/anon/unit_0016d2e0.cpp */
    LONG(ABSOLUTE(func_00175570))  /* src/anon/unit_00171e58.cpp */
    KEEP(out/build/src/yasui/libys/player.o(.dtors))  /* _GLOBAL__D_func_00177dc8 */
    LONG(ABSOLUTE(func_0017bf20))  /* src/anon/unit_0017a8f8.cpp */
    KEEP(out/build/src/anon/unit_00182780.o(.dtors))  /* _GLOBAL__D_D_0034ed00 */
    KEEP(out/build/src/yasui/libys/damage.o(.dtors))  /* _GLOBAL__D_func_0018c8b8 */
    LONG(ABSOLUTE(func_0018f120))  /* src/anon/unit_0018d050.cpp */
    LONG(ABSOLUTE(func_00194770))  /* src/anon/unit_00193be8.cpp */
    LONG(ABSOLUTE(func_0019ba40))  /* src/anon/unit_00199688.cpp */
    LONG(ABSOLUTE(func_001a3e50))  /* src/anon/unit_001a3d70.cpp */
    KEEP(out/build/src/yasui/libys/magic.o(.dtors))  /* _GLOBAL__D_D_00350800 */
    KEEP(out/build/src/yasui/libys/bg.o(.dtors))  /* _GLOBAL__D_D_00350990 */
    KEEP(out/build/src/anon/unit_001ab598.o(.dtors))  /* _GLOBAL__D_D_01c6cc60 */
    KEEP(out/build/src/anon/unit_001b87a0.o(.dtors))  /* _GLOBAL__D__Z23progress_table_set_wldfjjjj */
    LONG(ABSOLUTE(func_001bc288))  /* src/yasui/libys/mission.cpp */
    LONG(ABSOLUTE(func_001c2b38))  /* src/anon/unit_001c0638.cpp */
    LONG(ABSOLUTE(func_001c5148))  /* src/anon/unit_001c4dc8.cpp */
    LONG(ABSOLUTE(func_001c6e38))  /* src/anon/unit_001c6c60.cpp */
    LONG(ABSOLUTE(func_001c7b68))  /* src/anon/unit_001c7148.cpp */
    LONG(ABSOLUTE(func_001cd640))  /* src/anon/unit_001cd548.cpp */
    LONG(ABSOLUTE(gap_001dbbc0))  /* src/anon/unit_001d9d00.cpp */
    KEEP(out/build/src/anon/unit_001dbbe0.o(.dtors))  /* _GLOBAL__D_D_00352ad0 */
    KEEP(out/build/src/anon/unit_001dd920.o(.dtors))  /* _GLOBAL__D_func_001dd920 */
    KEEP(out/build/src/anon/unit_001e0398.o(.dtors))  /* _GLOBAL__D__ZN7PadWaveC2Ev */
    KEEP(out/build/src/rikeda/saveram_gumibattle.o(.dtors))  /* _GLOBAL__D__ZN3ryj18SAVERAM_GUMIBATTLEC2Ev */
    LONG(ABSOLUTE(func_00228470))  /* src/anon/unit_00224780.cpp */
    KEEP(out/build/src/sasa/event_layout.o(.dtors))  /* _GLOBAL__D__Z28sa__EVENT__getLayoutFileNamePc */
    LONG(ABSOLUTE(func_0028c858))  /* src/anon/unit_0028bfc0.cpp */
    LONG(ABSOLUTE(func_002bc958))  /* src/anon/unit_002bb8b0.cpp */
    LONG(ABSOLUTE(func_002c0840))  /* src/anon/unit_002bebd0.cpp */
    KEEP(out/build/src/anon/unit_002c1e80.o(.dtors))  /* _GLOBAL__D_func_002c1e80 */
    LONG(ABSOLUTE(func_002c53a8))  /* src/anon/unit_002c4ca8.cpp */
    LONG(ABSOLUTE(func_002c6e98))  /* src/anon/unit_002c6420.cpp */
    LONG(ABSOLUTE(func_002e18d8))  /* src/anon/unit_002de3c8.cpp */
    KEEP(out/build/src/anon/unit_002e2d18.o(.dtors))  /* _GLOBAL__D_Ti__MG_EHSidecar__current_move_to_next_point */
    KEEP(out/build/src/anon/unit_002e2f08.o(.dtors))  /* _GLOBAL__D_func_002e2ed0 */
    KEEP(out/build/src/anon/unit_002e7658.o(.dtors))  /* _GLOBAL__D__ZN10Flag2e7688C2Ev */
    LONG(ABSOLUTE(gap_002e8b30))  /* src/anon/unit_002e7b10.cpp */
    KEEP(out/build/src/anon/unit_002e8b50.o(.dtors))  /* _GLOBAL__D_func_002e8b50 */
    KEEP(out/build/src/sugi/flare.o(.dtors))  /* _GLOBAL__D_D_01e2bfa0 */
    KEEP(out/build/src/anon/unit_002ec5f8.o(.dtors))  /* _GLOBAL__D_func_002ec5f8 */
    KEEP(out/build/src/naka/libkn/trapfunctions.o(.dtors))  /* _GLOBAL__D__ZN2kn15trap_empty_funcEP8BD_VALUE */
    KEEP(*(.dtors))  /* none: every .dtors input is listed above */
    LONG(0)  /* end of list (crtend; no unit) */
  }
