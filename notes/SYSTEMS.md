# Game systems index

One line per main game system: folder, file, what it does. Each file listed here starts with a
"System overview" comment with more detail (main classes, globals, links to other systems).
For address ranges see `notes/codemap/`. For structs see `notes/structs.md`.

| Folder | File | System |
|---|---|---|
| yasui/libys | `src/yasui/libys/player.cpp` | Sora: movement, attacks, abilities, magic casting, Drive gauge |
| yasui/libys | `src/yasui/libys/party.cpp` | Base of all party members: HP/MP, hits, combos, weapons, items |
| yasui/libys | `src/yasui/libys/friend.cpp` | Allies (Donald, Goofy, guests): spawning, AI hooks, auto-heal, Limits |
| yasui/libys | `src/yasui/libys/motion.cpp` | Animation playback, blending and queues for game objects |
| yasui/libys | `src/yasui/libys/npc.cpp` | Townspeople and other NPCs: routine walks, talking, giving way |
| yasui/libys | `src/yasui/libys/status.cpp` | Field/battle/boss mode, lock-on range, pause menu and radar locks |
| yasui/libys | `src/yasui/libys/magic.cpp` | Magic spells: loading, casting, MP costs, MP charge |
| yasui/libys | `src/yasui/libys/damage.cpp` | Per-hit damage records: direction, knockback, finishers |
| yasui/libys | `src/yasui/libys/mission.cpp` | Missions: start/end, success/failure, score, help messages |
| yasui/libys | `src/yasui/libys/progress.cpp` | Story progress flags and "can the player do X yet" checks |
| yasui/libys | `src/yasui/libys/areadata.cpp` | Per-area data file (.ard): spawns, events, area cost budget |
| common | `src/common/area.cpp` | Current world/area/entrance and map jumps between areas |
| common | `src/common/world.cpp` | World id table (two-letter codes) and Gummi stage links |
| common | `src/common/saveram.cpp` | The save data block, difficulty and game-complete flag |
| harata/libdk | `src/harata/libdk/map.cpp` | Level map: load/unload, visible groups, colour and fog tint |
| harata/libdk | `src/harata/libdk/bgobj.cpp` | Background objects and sky: animation, visibility, drawing |
| harata/libdk | `src/harata/libdk/targetcamera.cpp` | Lock-on camera |
| harata/libdk | `src/harata/libdk/fade.cpp` | Screen fades and widescreen cutscene masks |
| harata/libdk | `src/harata/libdk/bgm.cpp` | Background music: field and battle slots with crossfade |
| naka/libkn | `src/naka/libkn/camera.cpp` | Engine camera and projection matrices |
| naka/libkn | `src/naka/libkn/trapfunctions.cpp` | Native "trap" functions called by ally and object AI scripts |
| sasa | `src/sasa/event_layout.cpp` | Event commands: layouts, lights, fog, shake, vibration, fades |
| sasa | `src/sasa/musical_input.cpp` | Atlantica musical minigame: note input, judgement, score |
| taito | `src/taito/minigame_base.cpp` | Minigame framework (100 Acre Wood games and others) |
| taito | `src/taito/path.cpp` | Spline paths that objects and minigame pieces follow |
| tz (anon unit) | `src/anon/unit_002530c8.cpp` | Camp (pause) menu entry points and menu data loading |
| worldmap | `src/worldmap/cameramanager.cpp` | World map camera list |
| yasui/libys | `src/yasui/libys/lookat.cpp` | Head/eye look-at toward targets, facing cone tests |
| yasui/libys | `src/yasui/libys/message.cpp` | Message files (.bar): text lookup, control codes, measuring |
| yasui/libys | `src/yasui/libys/summon.cpp` | Summons: summon object, start/appear/leave threads |
| yasui/libys | `src/yasui/libys/bg.cpp` | Ground, line-of-sight and free-spot queries on field collision |
| yasui/libys | `src/yasui/libys/sacrifice.cpp` | Allies leaving and returning for Drive Forms and Summons |
| yasui/libys | `src/yasui/libys/file.cpp` | Disc file loader: request queue and reader thread |
| yasui/libys | `src/yasui/libys/itemeffect.cpp` | Using items: effect, hit and recovery |
| yasui/libys | `src/yasui/libys/effect.cpp` | System effect file (effect.bar) and effect spawning |
| yasui/libys | `src/yasui/libys/light.cpp` | Field light fade in/out values |
| yasui/libys | `src/yasui/libys/databuff.cpp` | 704 KB bump heap for loaded data files |
| harata/libdk | `src/harata/libdk/fpscamera.cpp` | First-person look-around camera |
| harata/libdk | `src/harata/libdk/bookcamera.cpp` | Book screen orbit camera and dangle camera |
| harata/libdk | `src/harata/libdk/bgse.cpp` | Area sound-effect banks and ambient background sound |
| harata/libdk | `src/harata/libdk/talkcamera.cpp` | Camera used while talking |
| harata/libdk | `src/harata/libdk/field2dd.cpp` | Field 2D files (.2dd): image and sequence tables |
| harata/libdk | `src/harata/libdk/mapfile.cpp` | Area map file name, loading and part accessors |
| harata/libdk | `src/harata/libdk/area.cpp` | Starts and ends an area's display systems |
| harata/libdk | `src/harata/libdk/map_effect.cpp` | Map effects, sky and group show/hide/recolour |
| harata/libdk | `src/harata/libdk/scopecamera.cpp` | First-person scope (aim) camera |
| sasa | `src/sasa/musical_score.cpp` | Atlantica musical minigame: score counters |
| sasa | `src/sasa/musical_combo.cpp` | Atlantica musical minigame: combo counter and gauge |
| sasa | `src/sasa/event_countdown.cpp` | Event countdown and round number displays |
| sasa | `src/sasa/event_movie.cpp` | Movie playback from event scripts |
| menu | `src/menu/tutorial_widget.cpp` | Tutorial window and the menu mode base |
| common | `src/common/title.cpp` | Title screen mode: overlay loading and flags |
| common | `src/common/gumimenu.cpp` | Gummi Ship menu mode: overlay loading and buffers |
| common | `src/common/gumibattle.cpp` | Gummi Ship battle mode: overlay, stage number, pause |
| sugi | `src/sugi/flare.cpp` | Pool of 30 flare objects pushed apart by collision |
| tz (anon unit) | `src/anon/unit_002588e8.cpp` | Save/Load menus, memory card, pause fades |
| tz (anon unit) | `src/anon/unit_00242478.cpp` | Config menu and other camp menu screens |
| ti (anon unit) | `src/anon/unit_002da040.cpp` | 100 Acre Wood honey hunt minigame |
| ti (anon unit) | `src/anon/unit_002de3c8.cpp` | 100 Acre Wood jumping minigame and the carpet escape (MG_ALEscape, probably Agrabah) |
| naka/libkn (anon unit) | `src/anon/unit_00114a90.cpp` | Ally personalities per guest character (Auron, Mulan, Beast, ...) and Stitch |
| naka/libkn (anon unit) | `src/anon/unit_0011c128.cpp` | Model objects: calc, draw, shadow, animation lists, part show/hide |
| naka/libkn (anon unit) | `src/anon/unit_00128480.cpp` | Motion evaluation: f-curves, constraints, expressions, IK, joints |
| naka/libkn (anon unit) | `src/anon/unit_00131418.cpp` | Raw motions, chunk files, animation work and texture animation |
| harata/libdk (anon unit) | `src/anon/unit_0013a8b8.cpp` | Monochrome effect, battle command menu drawing, gauge objects |
| harata/libdk (anon unit) | `src/anon/unit_0014ecb8.cpp` | Polygon sound sources, 2D layers and on-screen information windows |
| harata/libdk (anon unit) | `src/anon/unit_00153ea0.cpp` | HUD gauges: player HP/MP/Drive, ally gauges, enemy HP bars, faces |
| harata/libdk (anon unit) | `src/anon/unit_001614e8.cpp` | dk::Motion, camera tasks: cross-fades, multi-camera and screen blends |
| yasui/libys (anon unit) | `src/anon/unit_00169f98.cpp` | YS::OBJ base game object: init, exec, VM, bones, search, leave |
| yasui/libys (anon unit) | `src/anon/unit_0016e8f8.cpp` | Object entries (model/motion file loading) and the cache buffer heap |
| yasui/libys (anon unit) | `src/anon/unit_00171e58.cpp` | Script traps, part 2: object, camera, bg, light, prize and table traps |
| yasui/libys (anon unit) | `src/anon/unit_00183088.cpp` | Object movement: motion movement, collisions, falling, landing, turning |
| yasui/libys (anon unit) | `src/anon/unit_00185d10.cpp` | Enemies and battle objects: damage reactions, hit-back, action queue |
| yasui/libys (anon unit) | `src/anon/unit_0019fb70.cpp` | Blow-back action, mission traps, party attack checks and SHEET (battle stats) |
| yasui/libys (anon unit) | `src/anon/unit_001ada38.cpp` | Game over flow, voice loading/playback, IDX file table, recovery |
| yasui/libys (anon unit) | `src/anon/unit_001b2780.cpp` | Magic carpet actions, ride collision, Pierrot enemy, Limits, Drive change-in |
| yasui/libys (anon unit) | `src/anon/unit_001bc568.cpp` | Command menu logic: field/battle commands, shortcuts, overrides, prize boxes |
| yasui/libys (anon unit) | `src/anon/unit_001c0638.cpp` | Bonus levels, object attach, selector, mass effects/objects, tornado actions |
| yasui/libys (anon unit) | `src/anon/unit_001d7458.cpp` | Colosseum prizes, Stop effect, mission watch and mission 2D (timers, counters) |
| ppp (anon unit) | `src/anon/unit_001e0cb8.cpp` | Particle manager (partMng.c/pppPart.c) and the laser attacks built on it |
| ppp (anon unit) | `src/anon/unit_001e8ac8.cpp` | Particle programs (pppPart.c): run/draw, vertex emitters, matrices, model draws |
| ppp (anon unit) | `src/anon/unit_001ec098.cpp` | Particle programs (pppPart.c), part 2: random values and colours |
| draw (anon unit) | `src/anon/unit_0020f118.cpp` | Shape packet builders (draw/shape.c), part 1: model parts and GS tests |
| draw (anon unit) | `src/anon/unit_00213ea8.cpp` | Shape packet builders (draw/shape.c), part 2: model draw packets |
| draw (anon unit) | `src/anon/unit_0021aee8.cpp` | Shape packet builders (draw/shape.c), part 3: sprites and textured quads |
| sasa (anon unit) | `src/anon/unit_00224780.cpp` | Event (cutscene) core: start/end, event files, read buffers; Atlantica musical state |
| sasa (anon unit) | `src/anon/unit_0022d358.cpp` | Event commands: bg groups, widescreen mask, wall clip, messages, effects, splines |
| tz (anon unit) | `src/anon/unit_0023f5b8.cpp` | Layout messages and files, memory card save file info (Tz::MCard) |
| tz (anon unit) | `src/anon/unit_00254020.cpp` | Camp menu top page (Tz::CmTop): menu list, party, warnings, pad help |
| tz (anon unit) | `src/anon/unit_0025f6b8.cpp` | Camp menu Items page: stock list, use on party, discard, equip lists |
| tz (anon unit) | `src/anon/unit_0026c450.cpp` | Camp menu Party page (swap members), selector base, boot memory card check |
| tz (anon unit) | `src/anon/unit_00271e08.cpp` | Camp menu Customize page: ally AI and party settings |
| tz (anon unit) | `src/anon/unit_002748a0.cpp` | Jiminy's Journal screen frame: setup, main frame, L/R pages, help, world map read |
| tz (anon unit) | `src/anon/unit_0027a6d8.cpp` | Camp menu Abilities page (with AP gauge) and Config page control |
| tz (anon unit) | `src/anon/unit_0027f2b0.cpp` | Gummi Ship pause menu and game over screen, party info, item pictures |
| tz (anon unit) | `src/anon/unit_00288b00.cpp` | Menu selection lists (Tz::Select), layout sequences, save file object |
| tz (anon unit) | `src/anon/unit_0028c878.cpp` | Menu cursor, light cursor, menu layout helpers, multi-digit sequences |
| tz (anon unit) | `src/anon/unit_00292e60.cpp` | Menu background loading, weapon/party member change, Journal data and world select |
| tz (anon unit) | `src/anon/unit_002b3ac8.cpp` | Selector list base (CmSLBase) with warnings; puzzle checks; small help messages |
| ti (anon unit) | `src/anon/unit_002cf260.cpp` | Minigame object queue, minigame player and the Oarashi ("po_06") minigame camera |
| naka/libkn (anon unit) | `src/anon/unit_001117d8.cpp` | kn::Friend: ally targeting and attack helpers shared by party AI, script calls |
| naka/libkn (anon unit) | `src/anon/unit_00123990.cpp` | Multi-part models (kn::ModelMulti): calc, draw, shadows, silhouette, part lookup |
| harata/libdk (anon unit) | `src/anon/unit_001391c8.cpp` | 2D object manager (dk::Obj2D): update, pause groups, show/hide, destroy with task |
| harata/libdk (anon unit) | `src/anon/unit_0013fca8.cpp` | Field camera (dk::ObjCamera): follow/auto camera, first-person view, presets, home |
| harata/libdk (anon unit) | `src/anon/unit_00142c90.cpp` | Map octree: map polygon queries, line/sphere collision, culling, sky show/hide |
| harata/libdk (anon unit) | `src/anon/unit_00145600.cpp` | Map drawing setup: octree draw file, visible nodes, occlusion culling, draw lists |
| harata/libdk (anon unit) | `src/anon/unit_00147140.cpp` | Map drawing (dk::OctDrawFile): LOD, sort, map models, sky, object shadows |
| yasui/libys (anon unit) | `src/anon/unit_0016d2e0.cpp` | Script "trap" functions: screen fades, effects, progress flags, items, timers |
| yasui/libys (anon unit) | `src/anon/unit_0017c400.cpp` | Jump action (YS::ACTION_JUMP) and jump/rotation math helpers (YS::MATH) |
| yasui/libys (anon unit) | `src/anon/unit_0018d050.cpp` | Attacks: attack objects, hit checks against targets and the map, reflect, hit marks |
| yasui/libys (anon unit) | `src/anon/unit_0018f140.cpp` | Script trap functions for attacks, enemy damage, reflect, limits and magic cost |
| yasui/libys (anon unit) | `src/anon/unit_001900d0.cpp` | Targets (YS::TARGET): target search for lock-on, revenge, kind; camera collision |
| yasui/libys (anon unit) | `src/anon/unit_00196ca8.cpp` | Event start/run phases (YS::EVENT): fades, cache clear, camera, layers, skip |
| yasui/libys (anon unit) | `src/anon/unit_00199688.cpp` | Unit groups: spawning and despawning enemy/NPC groups per area, levels, signals |
| yasui/libys (anon unit) | `src/anon/unit_0019ba60.cpp` | Lock-on targeting, Scan (libra), reaction-command search and object state tests |
| yasui/libys (anon unit) | `src/anon/unit_001abb28.cpp` | Message windows: talk balloons, tutorials, check/system windows, credits, cursor |
| yasui/libys (anon unit) | `src/anon/unit_001b6a50.cpp` | Level up and EXP, Drive form change hooks, fly-jump action, object push-out collision |
| yasui/libys (anon unit) | `src/anon/unit_001b87a0.cpp` | World flags (progress parser/callbacks), command elements, object task execution |
| yasui/libys (anon unit) | `src/anon/unit_001ca8e0.cpp` | Minigame prizes (YS::PRIZE_PO) and their pick-up effects for the 100 Acre Wood games |
| yasui/libys (anon unit) | `src/anon/unit_001cf0b0.cpp` | Playable Mickey (YS::MICKEY) and the NM/gun player type (YS::NMPLAYER) |
| yasui/libys (anon unit) | `src/anon/unit_001d14e0.cpp` | Mission HUD logic: mission gauges, counters, 2D missions, combo counter; Atlantica player |
| yasui/libys (anon unit) | `src/anon/unit_001d9d00.cpp` | Crowd objects, puzzle (jigsaw) pieces, zones (box/cylinder), puzzle-piece prize |
| ryj (anon unit) | `src/anon/unit_001deb58.cpp` | PAX effect manager: bind effects to objects, colours, fades, sound positions |
| ppp (anon unit) | `src/anon/unit_00222aa8.cpp` | Particle programs: "megabirth" user draw controls for shapes and models, asserts |
| sasa (anon unit) | `src/anon/unit_00231500.cpp` | Event audio, voices and camera commands (sa::EVENT): voice language, BGSE, crossfades |
| ishi (anon unit) | `src/anon/unit_002335e8.cpp` | Memory card layer (YI::MCARD, was ishi/mcard.cpp): queued read/write/dir/format requests |
| ishi (anon unit) | `src/anon/unit_00239988.cpp` | 2D animation sequences (YI::SEQUENCE, was ishi/sequence.cpp): frames, scale, rotation |
| tz (anon unit) | `src/anon/unit_00247ff0.cpp` | World-specific pause screens MUMI and TRTE (was smenu_mu/smenu_tr) |
| tz (anon unit) | `src/anon/unit_00249ef0.cpp` | World-specific pause screens HBTE (was smenu_hb) and TRTE control, scores |
| tz (anon unit) | `src/anon/unit_0024cda8.cpp` | World-specific pause screen TTPT (was smenu_ttpt): item list, minigame scores |
| tz (anon unit) | `src/anon/unit_00250fb8.cpp` | World-specific pause screens CANA and ALCA (was smenu_cana): item select, layouts, messages |
| tz (anon unit) | `src/anon/unit_0025da20.cpp` | Load game menu (Tz::CmLoad): memory card slot check, save list, load, error prompts |
| tz (anon unit) | `src/anon/unit_00265580.cpp` | Camp menu Status page (Tz::CmStat) and Equipment page top list (Tz::CmEquip) |
| tz (anon unit) | `src/anon/unit_0026f0a0.cpp` | Camp menu Customize page, part 1: top list, ability/MP-drive/auto-replenish settings |
| tz (anon unit) | `src/anon/unit_0028f1e0.cpp` | Menu widgets: munny and play-time displays, selection history, help pictures, menu files |
| tz (anon unit) | `src/anon/unit_00295d28.cpp` | Jiminy's Journal Story and Report pages (incl. Roxas part), Journal top menu glue |
| tz (anon unit) | `src/anon/unit_002982f0.cpp` | Jiminy's Journal Album (photos) and Collection pages |
| tz (anon unit) | `src/anon/unit_0029d008.cpp` | Jiminy's Journal character dictionary and Ansem reports pages; menu glow |
| tz | `src/anon/unit_002a99c8.cpp` | Jiminy's Journal completion checks and "new" marks for each Journal category |
| worldmap (anon unit) | `src/anon/unit_002bebd0.cpp` | World map: Gummi ship movement, lock-on camera, symbols, events, message windows |
| ti (anon unit) | `src/anon/unit_002d2498.cpp` | Oarashi minigame objects, part 1: gimmick objects, prizes, vacuum and tornado |
| ti (anon unit) | `src/anon/unit_002d4548.cpp` | Oarashi minigame objects, part 2: the player (tornado attack), Piglet and the "Po" object |
| ti (anon unit) | `src/anon/unit_002d6f70.cpp` | Honey minigame (Ti::MGHachimitsu, 100 Acre Wood): course, camera, demo, collisions |
| ts (anon unit) | `src/anon/unit_002e7b10.cpp` | More script trap functions (was ys/traps.cpp): target searcher, skateboard, Larxene, prizes |
| ts (anon unit) | `src/anon/unit_002ecdb0.cpp` | Limit and special actions: Trinity shot, hover and Peter Pan limits, skateboard score |
| harata/libdk (anon unit) | `src/anon/unit_0031b9e0.cpp` | Linkonce copies: HUD sprite/gauge/panel constructors, destructors and draw helpers |
| harata/libdk (anon unit) | `src/anon/unit_003197d0.cpp` | Linkonce copies: HUD, command menu, lock-on and treasure info constructors/destructors |
| sasa (anon unit) | `src/anon/unit_00321728.cpp` | Linkonce copies: musical combo/target, menu objects, Jiminy dictionary init, cache lookup |
| yasui/libys (anon unit) | `src/anon/unit_0031f2f8.cpp` | Linkonce copies: message/tutorial window helpers, window object draw and destroy |
| ti (anon unit) | `src/anon/unit_00324808.cpp` | Linkonce copies: minigame players, world map widgets/cameras, menu widget and tutorial exit |
| yasui/libys (anon unit) | `src/anon/unit_0031e268.cpp` | Linkonce copies: tutorial pause, tutorial widget, party/battle object destructors |
| yasui/libys (anon unit) | `src/anon/unit_00320528.cpp` | Linkonce copies: YS::MISSION constructor, mission 2D parts, prize box and command objects |
| ti (anon unit) | `src/anon/unit_002e1908.cpp` | Aladdin carpet escape and sidecar path minigames: path following, cameras, AFP matrices |
| harata/libdk (anon unit) | `src/anon/unit_00141458.cpp` | Octree collision file (dk::OctCollFile): polygons, floor probes, line hits, bounding boxes |
| tz (anon unit) | `src/anon/unit_0026a900.cpp` | Camp menu Equipment page (weapons, armor, accessories, items) and Party page setup |
| yasui/libys (anon unit) | `src/anon/unit_001a9130.cpp` | Message text drawing (YS::MESSAGEDRAW, fonts), object data and save flags |
| tz (anon unit) | `src/anon/unit_00299920.cpp` | Jiminy's Journal collection pages and dictionary setup |
| ohori (anon unit) | `src/anon/unit_002b9ab8.cpp` | Sound system: BGM, sound effect banks, voices, world/area/field/Gummi init |
| tz (anon unit) | `src/anon/unit_00286d28.cpp` | Menu base class (modes, pad, exit), new ability marks, 2D Tron minigame menu |
| ppp (anon unit) | `src/anon/unit_00200578.cpp` | Effect draw matrices (pppRyj): world, no-rotation, front and wood matrices |
| ryj (anon unit) | `src/anon/unit_001dbfd8.cpp` | Effect handles (ryj::EFFECT): start, free, fade out, colour, fog, effect data and lists |
| tz (anon unit) | `src/anon/unit_002a5a90.cpp` | Jiminy's Journal battle report (records list) and synthesis page setup |
| yi (anon unit) | `src/anon/unit_002384f8.cpp` | 2D sprite drawing (YI::SPRITE) and layout sequence base, GIF/DMA packets |
| ti (anon unit) | `src/anon/unit_002e5f70.cpp` | AFP node animation (Ti::Afp), interval voices and TIM2 textures for minigames |
| ohori (anon unit) | `src/anon/unit_002bc978.cpp` | Sound effect bank slots, BGM file names and BGM read thread, menu sound pause |
| naka/libkn (anon unit) | `src/anon/unit_00120520.cpp` | Skeletal and BG model helpers (kn::ModelSKL, kn::ModelBG): parts, stealth, textures, shadow |
| tz (anon unit) | `src/anon/unit_0023e5d0.cpp` | Menu 3D objects (Tz::MenuObj) and layout sequences (Tz::Layout) |
| yasui/libys (anon unit) | `src/anon/unit_00194790.cpp` | Area info flags and BGM, battle camera data, ledge hang check, id sets |
| naka/libkn (anon unit) | `src/anon/unit_001085a8.cpp` | VU1 draw context and draw parameters (kn::VU1DrawContext, kn::DrawParam) |
| tz (anon unit) | `src/anon/unit_0024e7e8.cpp` | LMMU and TTMY menus: setup, control, draw, cursor marks, pause threads |
| draw (anon unit) | `src/anon/unit_0021e988.cpp` | Shape effect parts (Ke*): Lns, Crn, Clm, Fls parts, random bones, shape animation |
| tz (anon unit) | `src/anon/unit_002a1d38.cpp` | Jiminy's Journal treasure, puzzle piece and navigation lists |
| yasui/libys (anon unit) | `src/anon/unit_001d4f40.cpp` | Drive form levels, Anti form checks, event skip flags, area skip lists |
| ts (anon unit) | `src/anon/unit_002eaf38.cpp` | Skateboard actions: ride, jump, edge grind, tricks, score |
| yasui/libys (anon unit) | `src/anon/unit_00170f58.cpp` | Trap and system objects: attach, move to space, cannon params, MP use, fades |
| tz (anon unit) | `src/anon/unit_002853b8.cpp` | New/seen marks for items, magic and stats (Tz::CmNewFlg), ending windows |
| yasui/libys (anon unit) | `src/anon/unit_00180408.cpp` | Motion queries and effects: length, loops, IK adjust, motion sounds, capture |
| tz (anon unit) | `src/anon/unit_002a0908.cpp` | Jiminy's Journal character diagram page (cursor, names, new marks) |
| yasui/libys (header) | `src/yasui/libys/obj_obj.h` | The base game object (YS::OBJ), field layout only |
| yasui/libys (header) | `src/yasui/libys/objentry_obj.h` | The object entry record (one 0x60-byte row of the object table) |
| yasui/libys (header) | `src/yasui/libys/motion_obj.h` | The motion (animation) player embedded in every object, field layout only |
| yasui/libys (header) | `src/yasui/libys/stdobj_obj.h` | The standard object (YS::STDOBJ), field layout only |
| yasui/libys (header) | `src/yasui/libys/btlobj_obj.h` | The battle object (YS::BTLOBJ), field layout only |
| yasui/libys (header) | `src/yasui/libys/party_obj.h` | The party member object (YS::PARTY), field layout only |
| yasui/libys (header) | `src/yasui/libys/player_obj.h` | Sora's object (YS::PLAYER), field layout only |
| yasui/libys (header) | `src/yasui/libys/friend_obj.h` | The ally object (YS::FRIEND: Donald, Goofy, guest members), field layout only |
| yasui/libys (header) | `src/yasui/libys/npc_obj.h` | The townsperson object (YS::NPC), field layout only |
| yasui/libys (header) | `src/yasui/libys/prizebox_obj.h` | The prize object (YS::PRIZEBOX, probably orbs, munny and item drops) |
| yasui/libys (header) | `src/yasui/libys/sheet_obj.h` | The status sheet (YS::SHEET), field layout only |
| yasui/libys (header) | `src/yasui/libys/summon_obj.h` | Summons as summon.cpp sees them, field layout only |
| yasui/libys (header) | `src/yasui/libys/playercommand_obj.h` | The command menu object (YS::PLAYER_COMMAND / YS::FIELD_COMMAND), layout only |
| yasui/libys (header) | `src/yasui/libys/commandelem_obj.h` | Command records, field layout only |
| yasui/libys (header) | `src/yasui/libys/itemeffect_obj.h` | The item table entry as YS::ITEM_EFFECT reads it |
| yasui/libys (header) | `src/yasui/libys/target_obj.h` | The target record (YS::TARGET, 0x14 bytes), field layout only |
| yasui/libys (header) | `src/yasui/libys/voice_obj.h` | The voice player (YS::VOICE, 0x20 bytes), field layout only |
| yasui/libys (header) | `src/yasui/libys/mission_obj.h` | Missions and their on-screen parts, field layout only |
| yasui/libys (header) | `src/yasui/libys/window_obj.h` | Message and tutorial windows, field layout only |
| harata/libdk (header) | `src/harata/libdk/command_draw_obj.h` | The command menu drawing objects, field layout only |
| harata/libdk (header) | `src/harata/libdk/fade_obj.h` | The screen fade object (dk::Fade), field layout only |
| harata/libdk (header) | `src/harata/libdk/info_obj.h` | The HUD info panels, field layout only |
| harata/libdk (header) | `src/harata/libdk/lockon_obj.h` | The lock-on marker (dk::LockOn), field layout only |
| harata/libdk (header) | `src/harata/libdk/octfile_obj.h` | The octree draw file (dk::OctDrawFile), field layout only |
| harata/libdk (header) | `src/harata/libdk/sprite_obj.h` | 2D sprites (dk::Sprite family), field layout only |
| anon | `src/anon/atan2_001f6868_nosched.c` | Probably standalone helpers: ke_born_rnd_vec2_angle |
| anon | `src/anon/atan2_001f6eb8_nosched.c` | Probably standalone helpers: ke_born_pt_vec2_angle |
| anon | `src/anon/atan2_002223f0_nosched.c` | Probably standalone helpers: vec2_atan2 |
| anon | `src/anon/attractlist.cpp` | The out-of-line copy of LIST<ATTRACT>::Remove (0x3216c8), which ATTRACT's D1 destructor calls (its D2 copy inlines ...) |
| anon | `src/anon/auto200_999.cpp` | Auto-generated collection file of short functions from different systems, grouped by build options rather than by system |
| anon | `src/anon/batch_owner1025_lib2.cpp` | Collection file of short functions from different systems, grouped by build options rather than by system ... |
| anon | `src/anon/batch_w1.cpp` | Small file for func_00366db0, probably kept apart from its neighbours because it needs its own compile options ... |
| anon | `src/anon/batch_w110.cpp` | Collection file of short functions from different systems, grouped by build options rather than by system |
| anon | `src/anon/batch_w111.cpp` | Collection file of short functions from different systems, grouped by build options rather than by system |
| anon | `src/anon/batch_w112.cpp` | Collection file of short functions from different systems, grouped by build options rather than by system |
| anon | `src/anon/batch_w1336.c` | Small file for megabirth_model_birth (megabirth_model_birth: particle/effect spawn. Fills a 0xb0-byte particle ...) |
| anon | `src/anon/batch_w1627.cpp` | Collection file of short functions from different systems, grouped by build options rather than by system ... |
| anon | `src/anon/batch_w1657.cpp` | Collection file of short functions from different systems, grouped by build options rather than by system (libgcc ...) |
| anon | `src/anon/batch_w1685_gnsa.cpp` | Small file for se3d_calc_distance_volume (one function, -G0 -g -fno-strict-aliasing; .rodata at 0x374f90). VU0 ... |
| anon | `src/anon/batch_w1762_g.cpp` | Collection file of short functions from different systems, grouped by build options rather than by system (c++ ...) |
| anon | `src/anon/batch_w1790_gnsa.cpp` | Collection file of short functions from different systems, grouped by build options rather than by system |
| anon | `src/anon/batch_w2339_gnsa.c` | Small file for megabirth_model_calc (plain C (partMng family)), probably kept apart from its neighbours because it ... |
| anon | `src/anon/batch_w2346.c` | Small file for birth_2 (plain C (partMng family)), probably kept apart from its neighbours because it needs its ... |
| anon | `src/anon/batch_w2370_gnsa_nogcse.cpp` | Collection file of short functions from different systems, grouped by build options rather than by system |
| anon | `src/anon/batch_w2371_nsi.cpp` | Small file for kn::Stitch::set_screen_position, probably kept apart from its neighbours because it needs its own ... |
| anon | `src/anon/batch_w2428_nsa.c` | Small file for pppKeTkFadeDraw, probably kept apart from its neighbours because it needs its own compile options ... |
| anon | `src/anon/batch_w2436.c` | Small file for dk::OctCollFile::matchPolygonKind (flag test by kind. A linked unit: the switch's jump table is its ...) |
| anon | `src/anon/batch_w2474.c` | Small file for megabirth_model_filter_calc, probably kept apart from its neighbours because it needs its own ... |
| anon | `src/anon/batch_w267.cpp` | Collection file of short functions from different systems, grouped by build options rather than by system |
| anon | `src/anon/batch_w279.cpp` | Collection file of short functions from different systems, grouped by build options rather than by system |
| anon | `src/anon/batch_w281.cpp` | Collection file of short functions from different systems, grouped by build options rather than by system |
| anon | `src/anon/batch_w3683c_nsa.c` | Small file for pppRyjMegaBirthDraw, probably kept apart from its neighbours because it needs its own compile ... |
| anon | `src/anon/batch_w3686.c` | Small file for init_param, probably kept apart from its neighbours because it needs its own compile options (see ...) |
| anon | `src/anon/batch_w3693_mam.c` | Small file for Tz::MCard::ChkFileSize (tz__MCard__ChkFileSize: counts memory-card records that match the save ...) |
| anon | `src/anon/batch_w3703_nosched.c` | Small file for megabirth_model_set_matrix, probably kept apart from its neighbours because it needs its own ... |
| anon | `src/anon/batch_w3719_nsa.c` | Small file for func_00205798, func_00205d20 (builds the object's world matrix: zeroed scale matrix (scale from ...) |
| anon | `src/anon/batch_w3766_nosched.c` | Small file for gs_upload_image_blocks, probably kept apart from its neighbours because it needs its own compile ... |
| anon | `src/anon/batch_w3775_nsamam.cpp` | Small file for megabirth_filter_update, probably kept apart from its neighbours because it needs its own compile ... |
| anon | `src/anon/batch_w3780.c` | Small file for ppp_data_relocate (relocation fixup for a block of six offset tables: header at a1 (source) and a0 ...) |
| anon | `src/anon/batch_w3853b_nsa.c` | Small file for func_00202428, func_00202708, ryj_shipoly_build (ryj_shipoly_build (w3853) + gap func_00202428 ...) |
| anon | `src/anon/batch_w3854_nsa.c` | Small file for pppKeShpTail3, probably kept apart from its neighbours because it needs its own compile options ... |
| anon | `src/anon/batch_w3857_nsa.c` | Small file for func_00203400, ryj_shipoly_bone_build (ryj_shipoly_bone_build: particle trail update (sibling of ...) |
| anon | `src/anon/batch_w3860_nsa.c` | Small file for pppKeShpTail3X (pppKeShpTail3X: trail colour/position history update (sibling of 001f95d8 in ...) |
| anon | `src/anon/batch_w3869_gnsa_nogcse.cpp` | Small file for pppSnoMdlDttNormDraw (draws one coloured render entry (soft-double scale of ppp_proj_matrix.f56)) ... |
| anon | `src/anon/batch_w39.cpp` | Collection file of short functions from different systems, grouped by build options rather than by system (128-bit ...) |
| anon | `src/anon/batch_w3906.cpp` | Small file for dk::ObjCamera::collision_2 (segment collision probe; on a hit, push the end point out along the ...) |
| anon | `src/anon/batch_w48.cpp` | Collection file of short functions from different systems, grouped by build options rather than by system |
| anon | `src/anon/batch_w66.cpp` | Collection file of short functions from different systems, grouped by build options rather than by system |
| anon | `src/anon/batch_w7.cpp` | Collection file of short functions from different systems, grouped by build options rather than by system |
| anon | `src/anon/batch_w78.cpp` | Collection file of short functions from different systems, grouped by build options rather than by system |
| anon | `src/anon/batch_w89.cpp` | Collection file of short functions from different systems, grouped by build options rather than by system (16-byte ...) |
| anon | `src/anon/batch_wcx.cpp` | Collection file of short functions from different systems, grouped by build options rather than by system (shared ...) |
| anon | `src/anon/batch_wcx2.cpp` | Collection file of short functions from different systems, grouped by build options rather than by system (128-bit ...) |
| anon | `src/anon/sweep_00148b40_nsa.cpp` | Collection file of short functions from different systems, grouped by build options rather than by system |
| anon | `src/anon/sweep_002d9788_nsa.cpp` | Collection file of short functions from different systems, grouped by build options rather than by system |
| anon | `src/anon/tiny.cpp` | Auto-generated collection file of short functions from different systems, grouped by build options rather than by ... |
| anon | `src/anon/tiny_auto80.cpp` | Auto-generated collection file of short functions from different systems, grouped by build options rather than by system |
| anon | `src/anon/tiny_auto80_fptr0.cpp` | Auto-generated collection file of short functions from different systems, grouped by build options rather than by system |
| anon | `src/anon/tiny_auto80_fptr4.cpp` | Auto-generated collection file of short functions from different systems, grouped by build options rather than by system |
| anon | `src/anon/tiny_auto80_harvest8_force0.cpp` | Auto-generated collection file of short functions from different systems, grouped by build options rather than by system |
| anon | `src/anon/tiny_auto80_harvest_force0.cpp` | Auto-generated collection file of short functions from different systems, grouped by build options rather than by system |
| anon | `src/anon/tiny_auto80_queue.cpp` | Auto-generated collection file of short functions from different systems, grouped by build options rather than by system |
| anon | `src/anon/tiny_auto80_solver.cpp` | Auto-generated collection file of short functions from different systems, grouped by build options rather than by system |
| anon | `src/anon/tiny_jal_wrappers.cpp` | Auto-generated collection file of small wrapper functions (each mostly forwards to one other function), grouped by ... |
| anon | `src/anon/tiny_jal_wrappers_flex.cpp` | Auto-generated collection file of small wrapper functions (each mostly forwards to one other function), grouped by ... |
| anon | `src/anon/tiny_jal_wrappers_reloc.cpp` | Auto-generated collection file of small wrapper functions (each mostly forwards to one other function), grouped by ... |
| anon | `src/anon/tiny_wrappers_imp.cpp` | Auto-generated collection file of small wrapper functions (each mostly forwards to one other function), grouped by ... |
| anon | `src/anon/tiny_wrappers_more.cpp` | Auto-generated collection file of small wrapper functions (each mostly forwards to one other function), grouped by ... |
| anon | `src/anon/tiny_wrappers_more80_relaxed.cpp` | Auto-generated collection file of small wrapper functions (each mostly forwards to one other function), grouped by ... |
| anon | `src/anon/tiny_wrappers_more80_reloc.cpp` | Auto-generated collection file of small wrapper functions (each mostly forwards to one other function), grouped by ... |
| anon | `src/anon/tiny_wrappers_more_alt.cpp` | Auto-generated collection file of small wrapper functions (each mostly forwards to one other function), grouped by ... |
| anon | `src/anon/unit_00100228.cpp` | Probably standalone helpers: align_and_zero_fill |
| anon | `src/anon/unit_001002b0.cpp` | Functions of call_ |
| anon | `src/anon/unit_00105550.cpp` | Probably standalone helpers: swap_context_qregs, longjmp_qregs, setjmp_qregs |
| anon | `src/anon/unit_001056e8.cpp` | A stack of four jmpbuf pointers (grows down from index 4) used with the hand-written setjmp/longjmp at ... |
| anon | `src/anon/unit_00106490.cpp` | Random number helpers (0x106490-0x1065d8): srand wrapper, integer and float ranges |
| anon | `src/anon/unit_00108068.cpp` | GS packet helpers (0x108068-0x108438), incl. the never-written 0x1082f8 (copy of the GIF tag set-up 0x108398). ... |
| anon | `src/anon/unit_00109788.cpp` | One function between the whole-asm functions 0x109708 and 0x1097e8. Each function keeps the declarations of the ... |
| anon | `src/anon/unit_001097e8.cpp` | GS image upload |
| anon | `src/anon/unit_00109c30.cpp` | The VU1 draw queue and scene passes (kn::VU1Draw) |
| anon | `src/anon/unit_0010a918.cpp` | VU1 draw state helpers for shadows and model draw blocks (kn::VU1Draw) |
| anon | `src/anon/unit_0010aef0.cpp` | Static initialiser 0x10aef0 (partial asm, moved as is) and its _GLOBAL__I_ stub 0x10b418 as plain functions. ... |
| anon | `src/anon/unit_0010b450.cpp` | Position trails (kn::PositionBuffer) and vector pairs (kn::VecSet) |
| anon | `src/anon/unit_0010b978.cpp` | The party member base class (kn::Friend) |
| anon | `src/anon/unit_0010ce78.cpp` | Ally target choice and target loss checks (kn::Friend) |
| anon | `src/anon/unit_0010d900.cpp` | Functions of kn::Friend |
| anon | `src/anon/unit_0010dee8.cpp` | Party member enemy search and movement (kn::Friend, second part) |
| anon | `src/anon/unit_0010ef48.cpp` | Probably standalone helpers: kn_friend_choose_action |
| anon | `src/anon/unit_0010f338.cpp` | Ally (party member) helpers of kn::Friend |
| anon | `src/anon/unit_0010fb10.cpp` | Kn__Friend__emergencyAction (camera target pick), was whole asm (src/anon/asm_0010fb10.s). Byte-identical with -G0 ... |
| anon | `src/anon/unit_0010fea0.cpp` | Ally battle and follow behaviour (kn::Friend) |
| anon | `src/anon/unit_00110b00.cpp` | Party member warping and per-frame update (kn::Friend, third part) |
| anon | `src/anon/unit_00113628.cpp` | The ally AI personality base class (kn::FriendPersonality) |
| anon | `src/anon/unit_00113fb0.cpp` | Ally AI personality (kn::FriendPersonality) and the Donald and Goofy classes |
| anon | `src/anon/unit_00117778.cpp` | Functions of kn::Stitch |
| anon | `src/anon/unit_001178b8.cpp` | Stitch, the summon ally (kn::Stitch) |
| anon | `src/anon/unit_001182d0.cpp` | Stitch's ukulele attack and action scoring (kn::Stitch) |
| anon | `src/anon/unit_00118958.cpp` | Stitch's summon actions (kn::Stitch), second part |
| anon | `src/anon/unit_001195a8.cpp` | Stitch's shot effect and the end of his limit (kn::Stitch) |
| anon | `src/anon/unit_00119bf8.cpp` | Kn::Genie (a kn::FriendPersonality with its own vtables) |
| anon | `src/anon/unit_0011a260.cpp` | The AI personalities of Peter Pan, Tinker Bell and Chicken Little (summon and guest allies) |
| anon | `src/anon/unit_0011a660.cpp` | The Chicken Little ally (kn::ChickenLittle, a summon-like party member) |
| anon | `src/anon/unit_0011b3f8.cpp` | 4x4 matrix maths (kn::FMatrix) |
| anon | `src/anon/unit_0011f7a8.cpp` | Background (map) model drawing (kn::ModelBG::drawCommon) |
| anon | `src/anon/unit_00123138.cpp` | Extra draw passes of skeleton models (kn::ModelSKL) |
| anon | `src/anon/unit_00127a88.cpp` | Motion contexts (kn::Motion) |
| anon | `src/anon/unit_00127f40.cpp` | Functions of kn::MotionPrototype0 |
| anon | `src/anon/unit_00128040.cpp` | Joint limit clamp 0x128040 own unit: it |
| anon | `src/anon/unit_00130d18.cpp` | A procedural motion type (kn::MotionPrototype0) |
| anon | `src/anon/unit_00133cf0.cpp` | The VIF1 DMA packet path (kn::Vif1) |
| anon | `src/anon/unit_00134668.cpp` | Lights: single lights (LIGHT), the three-light set sent to VU1 (LIGHTSET) and a shadow camera |
| anon | `src/anon/unit_00144450.cpp` | Axis-aligned bounding boxes (dk::Aabbox) |
| anon | `src/anon/unit_001451e0.cpp` | Probably standalone helpers: cmp_halfword_triples |
| anon | `src/anon/unit_00148c50.cpp` | Functions of dk::OctDrawFile |
| anon | `src/anon/unit_00148ef0.cpp` | The shadow models of a room (dk::OctDrawFile::drawShadowModel) |
| anon | `src/anon/unit_00149fa8.cpp` | Field start helpers (dk::Field), the attract demo flag (dk::LoopDemo), soft reset (dk::SoftReset) and the full-screen blur (dk::Blur) |
| anon | `src/anon/unit_0014b150.cpp` | Dk::RectParamBase and the filled rectangle (0x14b150-0x14b518): the rectangle parameter constructor (both clones) ... |
| anon | `src/anon/unit_0014b518.c` | Rect pair helper (0x14b518-0x14b5e0), between unit_0014b150.cpp and rect.cpp: a C function |
| anon | `src/anon/unit_0014b638.cpp` | Functions of dk::Rect |
| anon | `src/anon/unit_0014b7a8.cpp` | Probably standalone helpers: rect_sprite_ctor, rect_sprite_ctor_base |
| anon | `src/anon/unit_0014b838.cpp` | GS packets for rectangle sprites and scissor areas |
| anon | `src/anon/unit_0014c7f0.cpp` | The play clock, timers and the vsync/frame timing (dk::Clock, dk::Vsync) |
| anon | `src/anon/unit_0014d298.cpp` | Two worker threads (0x14d298-0x14d680). Each runs a callback, then waits on its own semaphore; a shared semaphore ... |
| anon | `src/anon/unit_0014d680.cpp` | Display buffer set-up (the GS draw environment and frame buffers) |
| anon | `src/anon/unit_00153158.cpp` | The level-up info window (dk::LEVELUP_INFO) and point light colour and falloff helpers |
| anon | `src/anon/unit_00153678.cpp` | Point lights of the map and the dk::Layout menu layout object |
| anon | `src/anon/unit_00157688.cpp` | The player HUD gauge (dk::GAUGE_PLAYER), last part: HP, MP and Drive updates |
| anon | `src/anon/unit_00158050.cpp` | Dk gauge parts (0x158050-0x158450): a gauge sprite with a sound handle (0x158050-0x158138) and dk::GAUGE_PARTY ... |
| anon | `src/anon/unit_00159240.cpp` | The light-cycle follow camera, second file (0x159240-0x159790): follows the bike from behind, or from a fixed ... |
| anon | `src/anon/unit_0015a810.cpp` | On-screen billboards (dk::BILLBOARD_*) and view-blocking collision (dk::BlindCollision) |
| anon | `src/anon/unit_0015af48.cpp` | Dk__BILLBOARD__init: allocates the target-system objects through the heap allocator (a 0x24 list, a 0x1b8 object ...) |
| anon | `src/anon/unit_0015b100.cpp` | The EXP number display (dk::Exp) and billboard and radar creation |
| anon | `src/anon/unit_0015b7f8.cpp` | Functions of dk::RadarRect |
| anon | `src/anon/unit_0015bab8.cpp` | The radar (minimap), map colour and fog, and the map's background object list |
| anon | `src/anon/unit_0015cb18.cpp` | Functions of dk::MapColor |
| anon | `src/anon/unit_0015cdb0.cpp` | Dk::EventCamera (0x15cdb0-0x15d440): event camera state with spring-smoothed position, target and angles |
| anon | `src/anon/unit_0015d440.cpp` | (unit: 0x15d540-0x15d828): the field 2D-demo sequence player. It owns a YI::IMAGE (0x34af40) and a YI::SEQUENCE ... |
| anon | `src/anon/unit_0015d440a.cpp` | Functions of dk::KeyHoleJumpEffect |
| anon | `src/anon/unit_0015d828.cpp` | A full-screen 2D overlay panel (0x1340 bytes) built from dk rects: a clear rect at +16, a texture rect at +544 ... |
| anon | `src/anon/unit_0015e070.cpp` | Overlays that draw 3D models into 2D (dk::ModelSprite, dk::SpotBlend) |
| anon | `src/anon/unit_001611a8.cpp` | Dk::BgObj, last part (0x1610c0-0x1614a8; bgobj.cpp has the first part up to 0x1610c0): the re-light loop over all ... |
| anon | `src/anon/unit_00164578.cpp` | Sphere collision against the map (dk::OctCollFile) |
| anon | `src/anon/unit_001656b8.cpp` | Collision of moving map objects (dk::ObjOcc) and ledge finding |
| anon | `src/anon/unit_00165f70.cpp` | Unit 0x165f70-0x166148: polygon gather (one function). 0x166148 (whole asm, batch_w3933.s) follows; the rest of ... |
| anon | `src/anon/unit_00166148.cpp` | Dk__Tim2__loadImage: uploads a texture (two halves when size > 32767) and its CLUT, returns the TEX0 value. Row |
| anon | `src/anon/unit_001664c0.cpp` | Unit 0x1664c0-0x1672c8: texture/display helpers and the screen fade (D_004f4240), up to this file's _GLOBAL__D_ ... |
| anon | `src/anon/unit_00167358.cpp` | IOP module loading and game pad input (YS::PAD, YS::HARDPAD) |
| anon | `src/anon/unit_00168aa0.cpp` | Game start-up and area loading (YS::AreaInit and friends) plus BAR archive helpers |
| anon | `src/anon/unit_00169398.cpp` | The constructor of a game object class (vtable D_0034d850), probably the base YS object, in its two compiled copies |
| anon | `src/anon/unit_0016c770.cpp` | The script virtual machine objects (YS::VM) |
| anon | `src/anon/unit_0017a8f8.cpp` | A few default YS::ACTION methods that sit right after YS::PLAYER |
| anon | `src/anon/unit_0017bf40.cpp` | Commands (YS::COMMAND) and the idle action (YS::ACTION_IDLE) |
| anon | `src/anon/unit_0017e9d0.cpp` | Functions of YS::MOTION |
| anon | `src/anon/unit_00182780.cpp` | The player as YS__UNIT__ExecTask sees it (YS::BTLOBJ plus one word) |
| anon | `src/anon/unit_001855e0.cpp` | Weapons (YS::WEAPON and the weapon entry and moveset tables) and the enemy base class (YS::ENEMY) |
| anon | `src/anon/unit_00188550.cpp` | Yasui/libys battle objects, second part (0x188550-0x188848; plain -O2, unlike the first part) |
| anon | `src/anon/unit_00188848.cpp` | Battle save data records (YS::PARTRAM, YS::FORMRAM, YS::SAVERAM_BATTLE) |
| anon | `src/anon/unit_00189d38.cpp` | Animation attributes and collision shape tests (YS::ANMATR, YS::COLLISION) |
| anon | `src/anon/unit_00193038.cpp` | YS model object per-frame colour/shadow update and its helper 0x193330). The whole-asm function 0x193608 ... |
| anon | `src/anon/unit_00193608_nsa.cpp` | YS__OBJ__make_matrix (object world-matrix build), converted from whole asm. The vector/matrix helpers are the VU0 ... |
| anon | `src/anon/unit_00193be8.cpp` | YS::OBJ helpers for matrices, colour fades, fog, part colours and camera attachment |
| anon | `src/anon/unit_00195c80.cpp` | One function from an old _gnsa file. It |
| anon | `src/anon/unit_00195d00.cpp` | The ledge hang action, save points, unit scripts and event flags (YS::ACTION_HANG, YS::SAVEPOINT, YS::UNITSCRIPT, YS::EVENT) |
| anon | `src/anon/unit_00197fe0.cpp` | The standard game object (YS::STDOBJ), first part |
| anon | `src/anon/unit_00198b88.cpp` | Event slots, part 1 (0x198b88-0x198d50): reset, lookup and allocation of the 16 event slots |
| anon | `src/anon/unit_00198e40.cpp` | Event slots, part 2 (0x198e40-0x1991a8): slot setters, running a slot, and the slot array with its static ... |
| anon | `src/anon/unit_001991a8.cpp` | Event watches (0x1991a8-0x199688): up to four pending events, each fired once a watched object's HP ratio falls to ... |
| anon | `src/anon/unit_0019ee80.cpp` | Area exits (jumpers), place names and per-object attack slots (YS::JUMPER, YS::PLACE, YS::OBJ_ATTACK) |
| anon | `src/anon/unit_001a28f8.cpp` | Parameter block behind ys_pref_player (fields seen in this unit) |
| anon | `src/anon/unit_001a2a50.cpp` | Item use and item commands (YS::ITEM) |
| anon | `src/anon/unit_001a3d70.cpp` | YS::EFFECT file tail (0x1a3d70-0x1a3e70): the static initialiser / teardown of the effect work (0x1c6cae0, a ...) |
| anon | `src/anon/unit_001a3e70.cpp` | Attack objects and magic attacks (YS::ATTACK_OBJ, YS::ATTACK_MAGIC) |
| anon | `src/anon/unit_001a4db0.cpp` | The prize manager (YS::PRIZE), which drops and collects HP orbs, MP orbs, munny, Drive orbs and items |
| anon | `src/anon/unit_001a6a10.cpp` | Field objects, menu flags, teamwork buffers and the test talk and check jobs |
| anon | `src/anon/unit_001a8098.cpp` | Item and treasure tables, first part (0x1a8098-0x1a82b0): look-ups in the loaded item table (24-byte entries) and ... |
| anon | `src/anon/unit_001a82b0.cpp` | Functions of YS::TREASURE::TABLE |
| anon | `src/anon/unit_001a82f0.cpp` | Item and treasure tables, second part (0x1a82f0-0x1a85b8): opening a treasure, and a ring of the last 8 treasures ... |
| anon | `src/anon/unit_001a8618.cpp` | Treasure chests (YS::TREASURE_BOX) and the party member list (YS::MEMBER) |
| anon | `src/anon/unit_001a9110.cpp` | YS file 0x1a8618-0x1abad8, part |
| anon | `src/anon/unit_001aa980.c` | (one C function built without sched1). 001aa980: writes a two-word GIF tag header into the packet |
| anon | `src/anon/unit_001aaa08.cpp` | YS file 0x1a8618-0x1abad8, part |
| anon | `src/anon/unit_001aaea8.cpp` | YS file 0x1a8618-0x1abad8, part |
| anon | `src/anon/unit_001ab598.cpp` | YS file 0x1a8618-0x1abad8, part |
| anon | `src/anon/unit_001ad990.cpp` | Fade value helpers (set target, step toward 0 or 1). .rodata at 0x36d7a4 (1.0f only, 4-aligned), so this file ends ... |
| anon | `src/anon/unit_001b14d8.cpp` | Temporary light and fog effects (YS::LIGHT) |
| anon | `src/anon/unit_001b1d20.cpp` | Common enemies (YS::ZAKO), path buffers and item pictures (YS::ITEMPIC) |
| anon | `src/anon/unit_001b65e0.cpp` | (drive form change task). Notes for the next reader: - YS__SACRIFICE__IsExec takes no argument (see its definition ...) |
| anon | `src/anon/unit_001b82d8.cpp` | YS::LIBRETTO (0x1b82d8-0x1b87a0): loads the libretto table for the current language and runs its commands through ... |
| anon | `src/anon/unit_001ba7e0.cpp` | Missions (YS::MISSION), first part: the timed or scored challenges such as minigames and special battles |
| anon | `src/anon/unit_001c4050.cpp` | (calls 001c3f58, then publishes the record pointer) |
| anon | `src/anon/unit_001c4120.cpp` | Large enemies (YS::LARGEZAKO), the death request list and the EX660 crowd manager (YS::CROWD_M_EX660) |
| anon | `src/anon/unit_001c4dc8.cpp` | Message handler (75 = hit) |
| anon | `src/anon/unit_001c5168.cpp` | C2 (gap, 0x1c5168) and C1 (0x1c51a0) constructors of the spawner group (base ctor 0x1db8f8, vtable 0x351cd8). The ... |
| anon | `src/anon/unit_001c51d8.cpp` | YS__CROWD_M_EX760__Create: spawner. Picks 3 distinct slots with the 0x10dcd LCG, then spawns one node per point. ... |
| anon | `src/anon/unit_001c557c.cpp` | 0x1c5580 (gap function,): per-frame target/camera update. Unit flags: -G0 -fno-strict-aliasing -fmove-all-movables |
| anon | `src/anon/unit_001c5b90.cpp` | Crowd spawner and crowd particles (YS::CROWD_M_EX760), probably the stampede or crowd scenes where many small figures run past |
| anon | `src/anon/unit_001c6a28.cpp` | Spawner file, "drop at a random ground point" (state set by 0x1c6c60). Written from the retail disassembly; the ... |
| anon | `src/anon/unit_001c6c60.cpp` | End of the spawner file: state setter, static init (plain function), its _GLOBAL__I_ stub and the _GLOBAL__D_ stub ... |
| anon | `src/anon/unit_001c6e58.cpp` | First part of one original file (effect objects that fly out of D_01d498d0): the ctor pair, the manager z-sort ... |
| anon | `src/anon/unit_001c70e8.cpp` | Functions of YS::PRIZEEFFECT |
| anon | `src/anon/unit_001c7148.cpp` | The prize effects (YS::PRIZEEFFECT), the flying orb and munny objects; this is the rest of the file that unit_001c6e58.cpp starts |
| anon | `src/anon/unit_001c7bc8.cpp` | Effect-spawner object file (0x1c7b88-0x1c7f10). One instance lives at a time; its pointer is D_00351d98 and its ... |
| anon | `src/anon/unit_001c8e80.cpp` | The file after mutex.cpp. Its vtable is at 0x351ed0 (gap methods 0x1c8f68 and 0x1c8fc0 written here). No .rodata ... |
| anon | `src/anon/unit_001c91c8.cpp` | The lock-on dash action (YS::ACTION_LKDASH) |
| anon | `src/anon/unit_001c9ea0.cpp` | First part of the file with the vtable at 0x351f40 and the cached parameter pointer D_00351f34 (gap method ...) |
| anon | `src/anon/unit_001ca148.cpp` | Rest of the file that unit_001c9ea0.cpp starts ("dead_crash"). .rodata at 0x36e0d0 |
| anon | `src/anon/unit_001ca638.cpp` | Effect class with vtable 0x351f78 and instance pointer 0x351f68 (C2 constructor copy 0x1ca638 written here). Its ... |
| anon | `src/anon/unit_001cc048.cpp` | The prize manager of the Caribbean world (YS::PRIZE_CA, Port Royal) |
| anon | `src/anon/unit_001cc868.cpp` | Prize variants, second part: the prize vacuum (YS::PRIZE_CA) and the Twilight Town prize manager (YS::PRIZE_TT) |
| anon | `src/anon/unit_001cd078.cpp` | Last part of the PRIZE file before its static init (0x1cd078-0x1cd548): the HP-orb drop on hit, and the ... |
| anon | `src/anon/unit_001cd548.cpp` | PRIZE file tail (0x1cd548-0x1cd660): the static initialiser / teardown of the prize work object (0x1d499b0: member ...) |
| anon | `src/anon/unit_001cd660.cpp` | Lock-on priority targets, the attack chooser, preferences and crowd events (YS::PRIORITYTARGET, YS::CHOOSE_ATTACK, YS::PREF, YS::CROWD_EVENT) |
| anon | `src/anon/unit_001ce6e8.cpp` | The Light Cycle minigame in Space Paranoids (YS::LIGHTCYCLE and the light cycle player YS::TRPLAYER) |
| anon | `src/anon/unit_001d0cb8.cpp` | Sora's own overrides of the player class (YS::SORA) |
| anon | `src/anon/unit_001d12e8.cpp` | (was whole asm, never written in C): message handler. The result variable starts as the message pointer (r = ...) |
| anon | `src/anon/unit_001d30b0.cpp` | A registry of up to three 96-byte-entry tables (searched by key), plus a camera-matrix follower and its command setter |
| anon | `src/anon/unit_001d35e0.cpp` | Background-hit queries (line test, surface normal and attribute) and the attractor fields (ATTRACT) that pull ... |
| anon | `src/anon/unit_001dbbe0.cpp` | Functions of YS::CROWDEFFECT, Obj1dbc58 |
| anon | `src/anon/unit_001dd6a0.c` | Functions of ryj::EFFECT |
| anon | `src/anon/unit_001ddcf0.cpp` | The PAX particle effect manager (ryj::PAX) |
| anon | `src/anon/unit_001de9a8.cpp` | Functions of ryj::PAX::MANAGER |
| anon | `src/anon/unit_001e0398.cpp` | Pad vibration wave (0x1e0398-0x1e0808): two phases that drive the motors, and the task that runs it while the ... |
| anon | `src/anon/unit_001ef780.cpp` | Particle program commands for movement and loops (the "ppp" effect scripts) |
| anon | `src/anon/unit_001f0868.cpp` | Ppp oscillator programs |
| anon | `src/anon/unit_001f0cd8.cpp` | Particle program ("ppp") commands for part matrices, model draw requests and shining polygon splines |
| anon | `src/anon/unit_001f25d0.c` | Probably standalone helpers: drawDistShipoly |
| anon | `src/anon/unit_001f45f8.cpp` | Particle program commands for thunder effects and part transforms (the "ppp" effect scripts, Ke and Ei families) |
| anon | `src/anon/unit_001f5978.cpp` | Particle program ("ppp") spawn commands (the KeBornRnd family) |
| anon | `src/anon/unit_001f6298.cpp` | Ppp programs |
| anon | `src/anon/unit_001f6b68.cpp` | Ppp programs |
| anon | `src/anon/unit_001f7010.cpp` | Particle program ("ppp") commands for gradient-textured models (the KeMdlTfd family) |
| anon | `src/anon/unit_001f7b40.cpp` | A few particle program ("ppp") commands for model and shape drawing |
| anon | `src/anon/unit_001f87f0.cpp` | Ppp trail draw (plain variant). Walks the position ring of the trail work (owner + ofs[0] + 160) from the newest ... |
| anon | `src/anon/unit_001f8dd0.cpp` | Probably standalone helpers: pppKeShpTail2 |
| anon | `src/anon/unit_001f9010.cpp` | Ppp trail draw. Walks the position ring of the trail work (owner + ofs[0] + 160) from the newest entry and draws ... |
| anon | `src/anon/unit_001f95a8.cpp` | A ppp init (never written as a separate match, no layout.tsv row), alone between two files that are not linked ... |
| anon | `src/anon/unit_001fa1b8.cpp` | Particle program commands for lens flare and shape parts (the "ppp" effect scripts, Ke* family), the base versions of the lens parts |
| anon | `src/anon/unit_001fb350.cpp` | Particle program commands for lens flares and particle forces (the "ppp" effect scripts, Ke* family) |
| anon | `src/anon/unit_001fcaf8.cpp` | Probably standalone helpers: pppKeDMat, pppKeDMatFr |
| anon | `src/anon/unit_001fcd70.cpp` | Probably standalone helpers: pppKeDMatPht |
| anon | `src/anon/unit_001fd530.cpp` | Particle program ("ppp") model draw and scale commands (the Ts kinds) |
| anon | `src/anon/unit_001fe158.cpp` | Particle program ("ppp") commands for gradient-textured models (version 3) and type X shapes |
| anon | `src/anon/unit_001feb18.cpp` | Draws a trail of sprites along a ring buffer of points, fading colour and scale per step. The VU0 vector helpers ... |
| anon | `src/anon/unit_001ff0e0.cpp` | Ring init (was part of the whole-asm blob at 0x1fe8d8) |
| anon | `src/anon/unit_001ff110.cpp` | Probably standalone helpers: pppKeShpTail2X |
| anon | `src/anon/unit_001ff350.cpp` | Ppp trail draw with blend flags (sibling of 0x1f9010, same body plus the 0x800/0x400 flags and the optional second ...) |
| anon | `src/anon/unit_001ff928.cpp` | A ppp init (never written as a separate match, no layout.tsv row), alone between two files that are not linked ... |
| anon | `src/anon/unit_00201bb0.cpp` | Probably standalone helpers: ryj_shipoly_line_ends, ryj_shipoly_uv_rect |
| anon | `src/anon/unit_002029a0.cpp` | Probably standalone helpers: pppRyjDrawShipolyDes, ryj_shipoly_bone_spline_eval, ryj_shipoly_bone_spline_solve ... |
| anon | `src/anon/unit_00203408.c` | RyjProg/pppRyjDrawShipolyBone.c: trail/strip set-up and draw; set-up moved from src/anon/batch_wcx2_nsi.c, draw ... |
| anon | `src/anon/unit_002039c0.cpp` | Probably standalone helpers: megabirth_rand_spread_s8, pppRyjDrawShipolyBoneDes, megabirth_can_emit, vu0_rand01_a |
| anon | `src/anon/unit_00203b48.c` | The "megabirth" particle emitter physics (plain C) |
| anon | `src/anon/unit_00204dd8.cpp` | Probably standalone helpers: megabirth_mul_work_matrices, qsort_desc_f32_idx |
| anon | `src/anon/unit_002056b8.cpp` | Probably standalone helpers: pppRyjMegaBirthDes |
| anon | `src/anon/unit_00205d60.c` | 0x00205d60: particle/emitter draw. Per-entry scale matrices, then for each live point: packet alloc, colour from ... |
| anon | `src/anon/unit_002061d8.cpp` | Probably standalone helpers: ppp_entry_table_attach_src, ppp_entry_table_attach_src_b |
| anon | `src/anon/unit_00206388.c` | Part of the "MegaPlace" particle program (plain C): item buffers, lamp entries and the shape and model render lists |
| anon | `src/anon/unit_00206be8.cpp` | The "MegaPlace" particle programs of the ryj effects (shapes, models and lamps) |
| anon | `src/anon/unit_002086e0.cpp` | Probably standalone helpers: megabirth_model_reset_matrix, megabirth_model_update |
| anon | `src/anon/unit_002090c0.cpp` | The model emitter and Kekoto parts of the ryj particle programs |
| anon | `src/anon/unit_00209328.c` | Was whole asm). Projected sprite/quad -> GIF packet: two edge widths from the camera, 8 corners, colour scale + ... |
| anon | `src/anon/unit_00209d68.cpp` | Probably standalone helpers: megabirth_filter_can_emit, pppRyjDrawMatrixWorldDttCon ... |
| anon | `src/anon/unit_0020a090.c` | Strip particle init; moved from src/anon/batch_wcx2_nsi.c |
| anon | `src/anon/unit_0020a510.cpp` | Probably standalone helpers: megabirth_filter_emit |
| anon | `src/anon/unit_0020ad28.cpp` | The "MegaBirth" particle emitter of the ryj particle programs (the sprite version; the model version is in unit_0020c580.cpp) |
| anon | `src/anon/unit_0020bdb0.cpp` | Probably standalone helpers: megabirth_model_filter_emit |
| anon | `src/anon/unit_0020c580.cpp` | The "MegaBirth" model particle emitter of the ryj particle programs |
| anon | `src/anon/unit_0020d178.cpp` | Probably standalone helpers: pppSnoScaleAllCon |
| anon | `src/anon/unit_0020d528_gnsa_nogcse.cpp` | The GS packet builder for particle models with normals (pppSnoMdlDttNormDrawPacket) |
| anon | `src/anon/unit_0020dde8.cpp` | GS and DMA packet helpers of the effect renderer |
| anon | `src/anon/unit_0020e490.cpp` | Texture/CLUT upload wrappers and the GS clear packet builder |
| anon | `src/anon/unit_0020e758.cpp` | Packet node list inserts |
| anon | `src/anon/unit_0020e8b0.c` | (C, -fno-schedule-insns): GS packet fill before whole-asm 0x20e960 |
| anon | `src/anon/unit_0020e9f8.cpp` | Effect fog settings, the scratchpad packet stack and host file helpers |
| anon | `src/anon/unit_0020efe8.cpp` | Relocation wrappers, header table lookup and two VU0 random helpers |
| anon | `src/anon/unit_002200c0.c` | The textured strip (ribbon) builder of the particle effects |
| anon | `src/anon/unit_00221348.c` | The update of a branching bolt effect (KeThBP_Update), probably for thunder or lightning beams |
| anon | `src/anon/unit_00221e28.cpp` | Set-up, update and drawing of the branching bolt effects (KeThBP and KeThCp) |
| anon | `src/anon/unit_00222548.cpp` | Small VU0 vector maths helpers (KeVu0* and vec*) |
| anon | `src/anon/unit_00228490.cpp` | A musical (Atlantica) minigame object with vtable 0x35df98 |
| anon | `src/anon/unit_00228618.cpp` | Gauges of the Atlantica musical (rhythm) minigame (sa::MUSICAL_GAUGE3 and MUSICAL_GAUGE4) |
| anon | `src/anon/unit_002302c0.cpp` | Event (cutscene) splines, key curves and event commands (sa::EVENT) |
| anon | `src/anon/unit_00232f08.cpp` | Cutscene (event) commands for actors and motions (sa::EVENT) |
| anon | `src/anon/unit_00234f60.cpp` | The memory card request steps of YI::MCARD |
| anon | `src/anon/unit_00236180.cpp` | 2D images and frozen image sets for menus (YI::IMAGE, YI::IMAGE_FREEZE) |
| anon | `src/anon/unit_00236d98.cpp` | Texture slot allocator |
| anon | `src/anon/unit_00237068.cpp` | Menu sprites with groups, rotation and fades (YI::SPRITE) |
| anon | `src/anon/unit_0023bc58.cpp` | 2D menu layouts (YI::LAYOUT) and their animation sequences |
| anon | `src/anon/unit_0023c968.cpp` | The end of the 2D layout code (YI::LAYOUT) and pad vibration (YI::VIBRATION) |
| anon | `src/anon/unit_0023d260.cpp` | Shared menu set-up and 3D model objects in menus (Tz::MenuCommon, Tz::MenuObj) |
| anon | `src/anon/unit_0023e188.cpp` | Draw of the 4-slot model viewer (Mgr23da00 in unit_0023d260): sorts the active slots by kind, drops dead handles ... |
| anon | `src/anon/unit_0023e580.cpp` | Motion change of one slot of the 4-slot model viewer (Mgr23da00 in unit_0023d260), never written as a separate ... |
| anon | `src/anon/unit_00241e18.cpp` | Tz::MCard tail |
| anon | `src/anon/unit_00241f20.cpp` | Save-file name table, built by gcc's static initialiser (0x241f20) with its _GLOBAL__I_ stub (0x241f78) |
| anon | `src/anon/unit_00241fd0.cpp` | The system save data on the memory card (Tz::McSys) |
| anon | `src/anon/unit_00246f80.cpp` | Own flags: -fno-strength-reduce |
| anon | `src/anon/unit_00247198.cpp` | Two pause-menu screens: the HECO minigame records screen (Tz::HECO) and the Moogle shop menu (Tz::MUMI) |
| anon | `src/anon/unit_0024ba58.cpp` | Two world-specific pause menus, HBTE and TTPT (Tz:: menu classes; probably Hollow Bastion and Twilight Town special menus, guessed from the prefixes) |
| anon | `src/anon/unit_0024fbd0.cpp` | Two world-specific pause menus, LMMU and CANA (Tz:: menu classes; the comments link LMMU to Atlantica, probably the song/learn menu there) |
| anon | `src/anon/unit_00252fe8.cpp` | Functions of Tz::CampMenu |
| anon | `src/anon/unit_002584c8.cpp` | The pause key and the pause menu thread (Tz::Pause) |
| anon | `src/anon/unit_002632d0.cpp` | The Items page of the pause (camp) menu, the menu help window, the "item got" pause and shop data checks (Tz::CmItem, Tz::CMenuHelp, Tz::ItemGet, Tz::IShopInfo) |
| anon | `src/anon/unit_00263ee0.cpp` | Functions of Tz::IShopInfo |
| anon | `src/anon/unit_002640a8.cpp` | The Status page of the camp menu (Tz::CmStat) and shop item list helpers (Tz::IShopInfo) |
| anon | `src/anon/unit_00264be0.cpp` | The help list of the camp menu Status page (Tz::CmStat) |
| anon | `src/anon/unit_002653a0.c` | Functions of Tz::CmStat |
| anon | `src/anon/unit_00267e00.cpp` | Set-up of the camp menu Equipment page (Tz::CmEquip::SetupEquip) |
| anon | `src/anon/unit_00268b30.cpp` | The Equipment page of the camp menu (Tz::CmEquip) |
| anon | `src/anon/unit_00269a60.cpp` | The Equipment page of the pause (camp) menu (Tz::CmEquip) |
| anon | `src/anon/unit_0026c140.cpp` | Functions of Tz::CmParty |
| anon | `src/anon/unit_0026ee78.cpp` | Tz__CmCustom__SetupTop: creates up to four menu entry objects (one per active slot) and, for slot 0, a linked label |
| anon | `src/anon/unit_002713c8.cpp` | Functions of Tz::CmCustom |
| anon | `src/anon/unit_00271900.cpp` | Functions of Tz::CmCustom |
| anon | `src/anon/unit_002772c8.cpp` | Functions of Tz::CmAbility |
| anon | `src/anon/unit_00277708.cpp` | The Abilities page of the pause (camp) menu (Tz::CmAbility) |
| anon | `src/anon/unit_002788c0.cpp` | Menu sprite setup |
| anon | `src/anon/unit_00278dd0.cpp` | Functions of Tz::CmAbility |
| anon | `src/anon/unit_002793b0.cpp` | The Abilities page of the camp menu (Tz::CmAbility) |
| anon | `src/anon/unit_0027a108.cpp` | The ability list of the camp menu Abilities page (Tz::CmAbility), second part |
| anon | `src/anon/unit_0027ccf8.cpp` | Functions of Tz::CmConfig |
| anon | `src/anon/unit_0027d008.cpp` | Functions of Tz::CmConfig |
| anon | `src/anon/unit_0027d2e8.cpp` | Pause (camp) menu pages: Config, the graphics viewer and the simple status window (Tz::CmConfig, Tz::CmGra, Tz::SimpleStat) |
| anon | `src/anon/unit_0027e6e0.cpp` | Functions of Tz::SimpleStat |
| anon | `src/anon/unit_0027e920.cpp` | Functions of Tz::SimpleStat |
| anon | `src/anon/unit_00281cf0.cpp` | Item info lists and item pictures in menus (Tz::ItemInfo, Tz::ItemPicDraw) |
| anon | `src/anon/unit_002823b0.cpp` | Functions of Tz::ItemInfo |
| anon | `src/anon/unit_00282620.cpp` | Functions of Tz::ItemInfo |
| anon | `src/anon/unit_00282b00.cpp` | Functions of Tz::ItemInfo |
| anon | `src/anon/unit_00282c68.cpp` | The menu item info window and the camp menu tutorial page (Tz::ItemInfo, Tz::CmTutorial) |
| anon | `src/anon/unit_00283eb8.cpp` | Probably standalone helpers: cmtutorial_make_gra_name |
| anon | `src/anon/unit_00283f50.cpp` | Functions of Tz::CmTutorial, Tz::ChgMember |
| anon | `src/anon/unit_00284220.cpp` | The ending screen (Tz::Ending) |
| anon | `src/anon/unit_00285070.cpp` | Functions of Tz::Ending |
| anon | `src/anon/unit_002880b8.cpp` | The basic menu frame (Tz::MenuBasic) that hosts the camp (pause) menu and its sub menus |
| anon | `src/anon/unit_0028be78.cpp` | Scroll bar position update |
| anon | `src/anon/unit_0028bfc0.cpp` | Menu item sprites (Tz::MenuItem) and the scroll bar size |
| anon | `src/anon/unit_00290d68.c` | Functions of Tz::ItemStat |
| anon | `src/anon/unit_00290f78.cpp` | The item stat window of the menus (Tz::ItemStat) and menu data loading |
| anon | `src/anon/unit_00292620.cpp` | (gap: unwritten in the old code; the task end callback that LoadDataFlush installs) |
| anon | `src/anon/unit_00297b30.cpp` | Tz Jiminy journal: story list |
| anon | `src/anon/unit_0029b378.cpp` | The character pages of Jiminy's Journal (Tz::JmDic), world and character lists |
| anon | `src/anon/unit_0029ba88.cpp` | The Journal character dictionary pages (Tz::JmDic) |
| anon | `src/anon/unit_0029cdf8.c` | Rebuilds a list of up to 10 names: for each set bit i >= n of the list mask, looks up id (i-1, or 16 for bit 0) ... |
| anon | `src/anon/unit_0029f220.cpp` | The Ansem Reports page of Jiminy's Journal (Tz::JmAnsem) |
| anon | `src/anon/unit_0029f938.cpp` | Journal pages for the Ansem reports and the diagram (Tz::JmAnsem, Tz::JmDiagram) |
| anon | `src/anon/unit_002a3318.cpp` | Functions of Tz::JmTreasure |
| anon | `src/anon/unit_002a3648.cpp` | The treasure list of Jiminy's Journal (Tz::JmTreasure) |
| anon | `src/anon/unit_002a40c8.cpp` | The Journal treasure page and the start of the battle records page (Tz::JmTreasure, Tz::JmBattle) |
| anon | `src/anon/unit_002a4e38.cpp` | Jiminy list menu set-up |
| anon | `src/anon/unit_002a52b0.cpp` | Functions of Tz::JmBattle |
| anon | `src/anon/unit_002a5590.cpp` | Tz__JmBattle__SetupInfo : Jiminy battle page setup: two fade objects, the list item and the cursor objects, the ... |
| anon | `src/anon/unit_002a7308.cpp` | Journal pages for synthesis and minigames (Tz::JmSynthe, Tz::JmMiniGame) |
| anon | `src/anon/unit_002a8330.cpp` | List page setup . Flags: -G0 -g -fno-strict-aliasing. .rodata@00374c18: the two format strings |
| anon | `src/anon/unit_002a8748.cpp` | Functions of Tz::JmQuest, Tz::JmMiniGame |
| anon | `src/anon/unit_002a8ac8.cpp` | The Quest page of Jiminy's Journal (Tz::JmQuest) |
| anon | `src/anon/unit_002a9100.cpp` | Jump table builder |
| anon | `src/anon/unit_002a92a0.cpp` | The list of the Journal Quest page (Tz::JmQuest), second part |
| anon | `src/anon/unit_002a98a8.cpp` | Functions of Tz::JmQuest |
| anon | `src/anon/unit_002aeb28.cpp` | Functions of Tz::JmPuzzle |
| anon | `src/anon/unit_002aeba0.cpp` | The puzzle page of Jiminy's Journal (Tz::JmPuzzle), control part |
| anon | `src/anon/unit_002af418.cpp` | Tz__JmPuzzle__SetupSel: builds the ten list rows (two labels each), then counts the flagged entries. Row flags ... |
| anon | `src/anon/unit_002af748.cpp` | The Journal puzzle board and puzzle tutorial (Tz::JmPuzzle, second part) |
| anon | `src/anon/unit_002b05f8.c` | Functions of Tz::JmPuzzle |
| anon | `src/anon/unit_002b0950.cpp` | The Journal puzzle page (Tz::JmPuzzle) |
| anon | `src/anon/unit_002b1db8.cpp` | The puzzle page of Jiminy's Journal (Tz::JmPuzzle) |
| anon | `src/anon/unit_002b2a18.cpp` | The cursor and text of the Journal puzzle page (Tz::JmPuzzle), second part |
| anon | `src/anon/unit_002b3440.cpp` | Functions of Tz::JmPuzzle |
| anon | `src/anon/unit_002b60e8.cpp` | Helpers of the save/load menu (Tz::CmSLBase) and the synthesis recipe data (Tz::SyntheData) |
| anon | `src/anon/unit_002b6678.cpp` | Probably standalone helpers: ssl_bgm_transfer, ssl_wave_transfer, ssl_set_reverb_depth, SslInit and 7 more |
| anon | `src/anon/unit_002b6f28.cpp` | Sound command wrappers (the ssl_* functions) |
| anon | `src/anon/unit_002b823c.c` | Probably standalone helpers: ssl_get_iop_buffer |
| anon | `src/anon/unit_002b8274.cpp` | Sound driver RPC calls and voice streaming (the ssl_* and voice_stream_* functions) |
| anon | `src/anon/unit_002b95e8.cpp` | Probably standalone helpers: ssl_get_1e2a3c0, ssl_all_voice_stop, ssl_cmd41, ssl_cmd42 and 7 more |
| anon | `src/anon/unit_002bac78.cpp` | Request queue (0x2bac78-0x2bb070): up to 32 requests, run one after another by a task. Each request starts one of ... |
| anon | `src/anon/unit_002c0860.cpp` | Constructor (both clones) of a menu object (layout file + 3 + 1 + 2 sprites with parents), written in C++ from the ... |
| anon | `src/anon/unit_002c10e0.cpp` | The world map total info panel and the Gummi Ship routes on the world map (dk::WM_TOTAL_INFO, worldmap::Gumi, worldmap::Course) |
| anon | `src/anon/unit_002c1e80.cpp` | World map model widgets (worldmap::ObjWidget) |
| anon | `src/anon/unit_002c2228.cpp` | World map helpers and the world map landing menu (dk::WM_LANDING) |
| anon | `src/anon/unit_002c3638.cpp` | The destination list of the world map landing menu (dk::WM_LANDING::selectList) |
| anon | `src/anon/unit_002c3c90.cpp` | Input and drawing of the world map landing menu (dk::WM_LANDING) |
| anon | `src/anon/unit_002c44b8.c` | The list page builder of the world map landing menu (dk::WM_LANDING), in C |
| anon | `src/anon/unit_002c4ca8.cpp` | The end of the world map landing menu (dk::WM_LANDING) |
| anon | `src/anon/unit_002c53c8.cpp` | World map objects, exits and the Gummi Ship player on the world map (dk::WM_OBJ, dk::WM_EXIT, worldmap::Player) |
| anon | `src/anon/unit_002c6420.cpp` | World map cameras (worldmap::Camera and the object-following worldmap::ObjCamera) |
| anon | `src/anon/unit_002c6eb8.cpp` | World map warps and the first part of the landing info window (dk::WM_LANDING_INFO) |
| anon | `src/anon/unit_002c7e68.cpp` | The landing info window of the world map (dk::WM_LANDING_INFO), second part |
| anon | `src/anon/unit_002c87f8.cpp` | The landing info window for Gummi routes (dk::WM_GLANDING_INFO), first part |
| anon | `src/anon/unit_002c9998.cpp` | The Gummi route landing info window (dk::WM_GLANDING_INFO), second part |
| anon | `src/anon/unit_002ca0e0.cpp` | The Gummi route landing menu on the world map (dk::WM_GLANDING) |
| anon | `src/anon/unit_002cac58.cpp` | The world map close-up camera (worldmap::CloseUpCamera) |
| anon | `src/anon/unit_002cb200.cpp` | Dk::WM_GUMI (a YS::WORLDPOINT object on the world map) |
| anon | `src/anon/unit_002d62d0.cpp` | The Pooh "Oarashi" (windstorm) minigame objects in the 100 Acre Wood (Ti::MGOarashiPo, Ti::MGOarashiBalloon and the Pooh tornado actions) |
| anon | `src/anon/unit_002d9588.cpp` | Hachimitsu minigame: bump a gopher's hit counters, play the sound once all three counts add up, never written in C ... |
| anon | `src/anon/unit_002d96d8.cpp` | The player of the Pooh honey hunt minigame in the 100 Acre Wood (Ti::MGHachimitsuPlayer, "hachimitsu" is honey) |
| anon | `src/anon/unit_002dd650.cpp` | The jump minigame in the Hundred Acre Wood (Ti::MGJump), with Pooh as the player |
| anon | `src/anon/unit_002ddbf0.cpp` | Ti::MGJump jump set-up (vtable slot after YS::BTLOBJ; base 0x2d00d8), never written as a separate match. The VU0 ... |
| anon | `src/anon/unit_002de010.cpp` | Pre_exec wrapper of the Ti::MGJump object whose jump set-up (0x2ddbf0) and jump move (0x2de028) sit on either side ... |
| anon | `src/anon/unit_002de028.cpp` | S67 2026-11-27: MATCH (0 words). From S62 draft; fix = arg var x reused for clamp_angle result, branch-3 split ... |
| anon | `src/anon/unit_002e2d18.cpp` | Ti::MG_EHSidecar (the side-car shooting minigame), second part 0x2e2d18-0x2e2ed0 (after 0x2e2c98). Linked unit. ... |
| anon | `src/anon/unit_002e2f08.cpp` | Minigame unit sequence files and path-following script calls for trap objects (Ti::MGUnitSeq and the trap_* script built-ins) |
| anon | `src/anon/unit_002e3f58.cpp` | Quaternion maths and a springy cord (rope) simulation (Ti::Cord) |
| anon | `src/anon/unit_002e5518.cpp` | Drawing of cord objects (Ti::Cord), ropes or cloth strips |
| anon | `src/anon/unit_002e7658.cpp` | A work area with two parts (a flag and a state block), plus the axis vectors and +-pi/2 constants that this file's ... |
| anon | `src/anon/unit_002e8b50.cpp` | Ts traps (0x2e8b50-0x2e9248): script traps for attacks, flares, friends and Trinity shots, with one static work ... |
| anon | `src/anon/unit_002e9a00.cpp` | The target searcher (Ts::TARGET_SEARCHER) and a flying item helper |
| anon | `src/anon/unit_002ea2b8.cpp` | Two small lock-on action classes and movement helpers, including Ts::ACTION_TT_BALL_BLOW |
| anon | `src/anon/unit_002eaa68.cpp` | Lock-on callbacks and the dice actions (Ts::ACTION_DICE, DICEJUMP, DICEBLOW) |
| anon | `src/anon/unit_002eae08.cpp` | Functions of Ts::ACTION_CARD |
| anon | `src/anon/unit_002ec5f8.cpp` | The skateboard rail and edge states (Ts::ACTION_SKATEBOARDEDGE and Ts::ACTION_SKATEBOARDRIDEEDGE), the end of the skateboard action code |
| anon | `src/anon/unit_002ee8a8.cpp` | A model view object (model, light/camera block at +80, a motion sequencer at +456 with a 4-entry request queue). ... |
| anon | `src/anon/unit_002ef1f8.cpp` | Menu::LayoutWidget (graphics/message resources at +40/+64) and a layout sequence player (YI::SEQUENCE at +468 with ...) |
| anon | `src/anon/unit_002ef6b0.cpp` | Movie playback (the movie overlay "ovl_movie.x", its heap, the pause flag and the sound pause count). Linked unit ... |
| anon | `src/anon/unit_002ef8d0.cpp` | Starts a task once and clears the handle when the task ends. Linked unit |
| anon | `src/anon/unit_002ef938.cpp` | The "KH2S" save header (magic, region code, version, a random key and flags, then 152 words OR-ed from the save ...) |
| anon | `src/anon/unit_002efbb8.cpp` | The "COM" save header (magic, region code, version, flags). Linked unit |
| anon | `src/anon/unit_002efcc0.c` | Backwards LZ-style decompressor, in place: the stream ends with a key byte (after zero padding) and is read from ... |
| anon | `src/anon/unit_002efd68.cpp` | Motion and movement controllers for party members |
| anon | `src/anon/unit_002f12b0.cpp` | Game file 0x2f12b0-0x2f17e0: a timed turn of an object towards an angle, a random effect position around the ... |
| anon | `src/anon/unit_002f17e0.cpp` | Game file 0x2f17e0-0x2f1a68: the "70landing.bar" archive (loaded by name, entries looked up by kind) and small ... |
| anon | `src/anon/unit_002f1a68.cpp` | Game file 0x2f1a68-0x2f1b48: gumibattle/advice.bin (loaded into a static buffer; 64-byte entries after an 8-byte ...) |
| anon | `src/anon/unit_00323978.cpp` | Linkonce (template) copies of game code that the linker gathered after the toolchain libraries |
| anon | `src/anon/unit_00324380.cpp` | Linkonce (template) copies of game code that the linker gathered after the toolchain libraries |
| anon | `src/anon/unit_00324750.cpp` | Linkonce (template) copies of game code that the linker gathered after the toolchain libraries |
| anon | `src/anon/vsb_dump_owner1025_O0.c` | A linked unit (-O0 -G8): its three format strings are its own .sdata at 0x378ab0, read gp-relative |
| anon | `src/anon/vsb_owner1025_O0.cpp` | A linked unit (-O0 -G8): its strings are its own .rodata (0x374ec0) and .sdata (0x378ac8) |
| anon (header) | `src/anon/auto80_199_queue_decls.hpp` | Auto-collected declarations for auto80_199_queue.cpp. Keep this file generated-only |
| anon (header) | `src/anon/auto80_199_queue_structs.hpp` | Struct layouts used by src/anon/unit_002c4ca8.cpp, src/anon/unit_0011a660.cpp, src/anon/unit_002588e8.cpp |
| anon (header) | `src/anon/batch_w3853b_nsa.h` | C views for the ppp "shipoly" trail program (batch_w3853b_nsa.c). The ppp particle object is the same object as ... |
| anon (header) | `src/anon/cm_custom_work.hpp` | Tz::CmCustom work area (pointer at cm_custom_work): an 8-byte header followed by 8-byte entries. Code that indexes ... |
| anon (header) | `src/anon/jm_puzzle_work.hpp` | Tz::JmPuzzle work area (jm_puzzle_work, 0x98 bytes, cleared by JmPuzzle::InitInfo). Also viewed as S638 ... |
| anon (header) | `src/anon/simple_stat_structs.hpp` | Tz::SimpleStat table at D_00374050 (6-byte entries, indexed by D_0035f24c) |
| anon (header) | `src/anon/task_mgr_holder.hpp` | Object returned by func_00102c80 (only the task manager word is known) |
| anon (header) | `src/anon/tiny_auto80_queue_objs.hpp` | Object layouts for the small functions in tiny_auto80_queue.cpp. Each struct holds only the fields that this file ... |
| anon (header) | `src/anon/tiny_auto80_queue_structs.hpp` | Struct layouts used by src/anon/unit_002c4ca8.cpp, src/anon/unit_0011a660.cpp, src/anon/unit_002588e8.cpp |
| anon (header) | `src/anon/tiny_auto80_solver_structs.hpp` | Struct layouts used by src/anon/unit_0011a660.cpp, src/anon/unit_001900d0.cpp, src/anon/unit_001117d8.cpp |
| anon (header) | `src/anon/treasure_info_obj.hpp` | Struct layouts used by src/anon/unit_001374c8.cpp |
| anon (header) | `src/anon/unit_001085a8_structs.hpp` | Kn::VU1DrawContext: cached GS context registers (names from the set/get methods and the GS register ids passed to ...) |
| anon (header) | `src/anon/unit_0010b978_friend.hpp` | Kn::Friend object fields used by unit 0x0010b978 (accessors kn__Friend__*) |
| anon (header) | `src/anon/unit_0010f338_structs.hpp` | Layout of the kn::Friend object (and helpers) used by the functions in unit_0010f338.cpp. Names come from the ... |
| anon (header) | `src/anon/unit_001117d8_structs.hpp` | Layout of the kn::Friend object (a YS object) used by the functions in unit_001117d8.cpp. Same object as FrObj in ... |
| anon (header) | `src/anon/unit_00113628_structs.hpp` | Layouts seen through raw offsets in unit_00113628.cpp. kn::FriendPersonality and its parameter block are in ... |
| anon (header) | `src/anon/unit_00113fb0_structs.hpp` | Layouts seen through raw offsets in unit_00113fb0.cpp. kn::FriendPersonality and its parameter block come from ... |
| anon (header) | `src/anon/unit_00114a90_structs.hpp` | Layouts used through raw offsets in unit_00114a90.cpp (kn::FriendPersonality subclasses, kn::Stitch). Names are by ... |
| anon (header) | `src/anon/unit_001178b8_structs.hpp` | Data layout of kn::Stitch (a kn::FriendPersonality subclass) as used in unit_001178b8.cpp. ... |
| anon (header) | `src/anon/unit_0011c128_structs.hpp` | Field layouts used by src/anon/unit_0011c128.cpp (kn::ModelObj, kn::Model, kn::IKAdjust). Only the fields seen in ... |
| anon (header) | `src/anon/unit_00120520_structs.hpp` | Struct views used by unit_00120520 (kn::Model / kn::ModelSKL) |
| anon (header) | `src/anon/unit_00123990_structs.hpp` | Structs for src/anon/unit_00123990.cpp (kn::ModelMulti, kn::Motion and a matrix-holding object) |
| anon (header) | `src/anon/unit_00131418_structs.hpp` | Struct layouts used by src/anon/unit_00131418.cpp (kn:: animation works, chunks, Vif1 packet buffer) |
| anon (header) | `src/anon/unit_00138480_structs.hpp` | Objects returned by two getters used by dk__Pause__pause_thread (unit_00138480.cpp) |
| anon (header) | `src/anon/unit_001391c8_structs.hpp` | Data layout behind dk::Obj2D (the class in harata/libdk/obj2d.hpp has no fields) |
| anon (header) | `src/anon/unit_0013a8b8_structs.hpp` | Field layouts used by src/anon/unit_0013a8b8.cpp (dk::COMMAND_DRAW and the objects it reaches). Names are by ... |
| anon (header) | `src/anon/unit_0013dfb8_structs.hpp` | Full field view of dk::Ft4Base (see ../harata/libdk/ft4.hpp for the class) |
| anon (header) | `src/anon/unit_0013fca8_structs.hpp` | Struct layouts used by src/anon/unit_0013fca8.cpp (dk::ObjCamera work data at dk_obj_camera_instance) |
| anon (header) | `src/anon/unit_00141458_structs.hpp` | Layout of the dk octree collision object (dk::OctCollFile instance) used in unit_00141458.cpp. Offsets taken from ... |
| anon (header) | `src/anon/unit_00147140_structs.hpp` | Screen description read by dk__set_screen_offset |
| anon (header) | `src/anon/unit_0014b838_structs.hpp` | Struct views used by unit_0014b838 (dk::RectScis GS packets). Only the fields this unit touches are named; the ... |
| anon (header) | `src/anon/unit_0014d680_structs.hpp` | Draw buffer object used by the drawbuf_* functions in unit_0014d680.cpp (480 bytes). Names are by use where clear ... |
| anon (header) | `src/anon/unit_0014ecb8_structs.hpp` | The dk info panels used by unit_0014ecb8.cpp (INFO_BASE, TIMER, COUNTER, INFORMATION_WINDOW, MISSION_GAUGE ...) |
| anon (header) | `src/anon/unit_00153ea0.h` | Memory layouts of the dk gauge objects (FACE, GAUGE_ENEMY, GAUGE_FRIEND, GAUGE_PLAYER) as unit_00153ea0.cpp sees ... |
| anon (header) | `src/anon/unit_00158050_structs.hpp` | Field layouts for the dk gauge parts in unit_00158050.cpp (dk::GAUGE_ONE, dk::GAUGE_PARTY). Only offsets seen in ... |
| anon (header) | `src/anon/unit_0015a810_structs.hpp` | Dk::BILLBOARD objects used by unit_0015a810.cpp |
| anon (header) | `src/anon/unit_0015b100_structs.hpp` | Dk::Exp (0xb40 bytes): a dk::Sprite3D with up to 7 YI::SEQUENCE digits, as used by unit_0015b100.cpp |
| anon (header) | `src/anon/unit_0015bab8_structs.hpp` | Dk::Radar (0xbe0 bytes allocated) as used by unit_0015bab8.cpp |
| anon (header) | `src/anon/unit_0015e070_structs.hpp` | Struct views used by src/anon/unit_0015e070.cpp (dk::SpotBlend, dk::ModelSprite constructors) |
| anon (header) | `src/anon/unit_001614e8_structs.hpp` | Field layouts seen from src/anon/unit_001614e8.cpp (dk::Motion methods and small vector helpers). Only offsets ... |
| anon (header) | `src/anon/unit_001664c0_structs.hpp` | Layouts seen through raw offsets in unit_001664c0.cpp. Unclear fields are named by offset. The status object at ... |
| anon (header) | `src/anon/unit_00169f98_obj.h` | YS::OBJ layout as seen through raw offsets in unit_00169f98.cpp. Only fields that unit_00169f98.cpp touches are ... |
| anon (header) | `src/anon/unit_0016c770_vm.hpp` | YS::VM script VM object (64 bytes: YS__VM__alloc(64) + YS__VM__ctor). Fields are u32 because the |
| anon (header) | `src/anon/unit_0016d2e0_structs.hpp` | Small records reached through BD_VALUE script arguments in unit_0016d2e0.cpp |
| anon (header) | `src/anon/unit_0016e8f8_structs.hpp` | Struct layouts used by src/anon/unit_0016e8f8.cpp (YS::CACHE_BUFF header list) |
| anon (header) | `src/anon/unit_00170f58_obj.h` | Object layout as seen through raw offsets in unit_00170f58.cpp (YS script object traps). The trap argument bd[0] ... |
| anon (header) | `src/anon/unit_00171e58_obj.h` | YS::OBJ layout as seen through raw offsets in unit_00171e58.cpp (script trap functions). Trap arguments carry an ... |
| anon (header) | `src/anon/unit_0017bf40_obj.h` | Struct views used by unit_0017bf40.cpp (YS::COMMAND, YS::COMMAND_ELEM, YS::OBJ) |
| anon (header) | `src/anon/unit_0017c400_obj.h` | The YS::OBJ fields that unit_0017c400.cpp reads through a raw pointer (the jump action code). Names are by offset ... |
| anon (header) | `src/anon/unit_00183088_obj.h` | YS::OBJ layout as seen through raw offsets in unit_00183088.cpp (movement, ground and path helpers, YS::WEAPON ...) |
| anon (header) | `src/anon/unit_001855e0_obj.h` | YS::WEAPON and YS::ENEMY fields used by unit_001855e0.cpp (offsets from the code; unknown parts are padding) |
| anon (header) | `src/anon/unit_00185d10_obj.h` | YS::BTLOBJ and YS::ACT layouts as seen through raw offsets in unit_00185d10.cpp. Only the fields that ... |
| anon (header) | `src/anon/unit_00188848_structs.hpp` | YS::PARTRAM, YS::SAVERAM_BATTLE and the object fields YS::ANMATR touches (unit_00188848.cpp) |
| anon (header) | `src/anon/unit_00189d38_structs.hpp` | Data layouts used by src/anon/unit_00189d38.cpp |
| anon (header) | `src/anon/unit_0018d050_structs.hpp` | Battle object as seen by YS::ATTACK (attack owner / attack target) |
| anon (header) | `src/anon/unit_0018f140_structs.hpp` | Object layouts seen through raw offsets in unit_0018f140.cpp (YS battle traps). Only the fields this unit touches ... |
| anon (header) | `src/anon/unit_001900d0_structs.hpp` | Struct views used by unit_001900d0 (YS::TARGET helpers) |
| anon (header) | `src/anon/unit_00195d00_structs.hpp` | Small struct views used by unit_00195d00 (YS::SAVEPOINT and helpers) |
| anon (header) | `src/anon/unit_00196ca8_structs.hpp` | Data layouts used by src/anon/unit_00196ca8.cpp (YS::EVENT) |
| anon (header) | `src/anon/unit_00197fe0_obj.h` | YS::STDOBJ layout as seen through raw offsets in unit_00197fe0.cpp. Only fields that unit_00197fe0.cpp touches are ... |
| anon (header) | `src/anon/unit_00199688_structs.hpp` | Layouts of the YS::UNIT_GROUP object, its definition record and the battle object fields used in ... |
| anon (header) | `src/anon/unit_0019ba60_obj.h` | YS::OBJ, YS::LOCKON and YS::RC_SEARCHER layouts as seen through raw offsets in unit_0019ba60.cpp. Only the fields ... |
| anon (header) | `src/anon/unit_0019ee80_structs.hpp` | Struct views used by unit_0019ee80 (YS::OBJ_ATTACK helpers) |
| anon (header) | `src/anon/unit_0019fb70_structs.hpp` | Structs for src/anon/unit_0019fb70.cpp (YS::SHEET helpers). Field names follow the YS__SHEET__* functions that use ... |
| anon (header) | `src/anon/unit_001a2a50_structs.hpp` | Struct views used by src/anon/unit_001a2a50.cpp (YS::ITEM, YS::SHEET helpers) |
| anon (header) | `src/anon/unit_001a3e70_structs.hpp` | Field layouts for the YS attack objects in unit_001a3e70.cpp: the track attack (vtable 0x350758) and ... |
| anon (header) | `src/anon/unit_001a4db0_structs.hpp` | Data layouts used by src/anon/unit_001a4db0.cpp (YS::PRIZE helpers) |
| anon (header) | `src/anon/unit_001a9130_structs.hpp` | Struct views used by unit_001a9130 (YS::OBJDATA, BAR files, YS::MESSAGEDRAW, YS::FONT packets). Only the fields ... |
| anon (header) | `src/anon/unit_001abb28_structs.hpp` | Structs for src/anon/unit_001abb28.cpp (YS windows and their parts) |
| anon (header) | `src/anon/unit_001ada38_structs.hpp` | Structs for src/anon/unit_001ada38.cpp (YS game-over flow) |
| anon (header) | `src/anon/unit_001b14d8_obj.h` | YS::LIGHT effect record (40 bytes; 16 in the pool at D_01d44108, live ones linked from D_01d44100). Same layout as ... |
| anon (header) | `src/anon/unit_001b2780_obj.h` | Object layouts seen through raw offsets in unit_001b2780.cpp (carpet actions, BTLNPC/PIERROT, YS::LIMIT, CHANGEIN ...) |
| anon (header) | `src/anon/unit_001b6a50_structs.hpp` | Field layouts used by unit_001b6a50.cpp (YS::CHANGEFORM, YS::ACTION_FLYJUMP, YS::LEVELUP, YS::OBJCLSN). Offsets ... |
| anon (header) | `src/anon/unit_001b87a0_obj.h` | Fields of a YS::OBJ (any object on the ys_obj_list list) as used in unit_001b87a0.cpp. Only the fields this unit ... |
| anon (header) | `src/anon/unit_001bc568_obj.h` | Memory layouts used by unit_001bc568.cpp (YS::COMMAND_MENU, YS::PLAYER_COMMAND and the objects they point at). ... |
| anon (header) | `src/anon/unit_001c0638_structs.hpp` | Layout of the YS::OBJ fields that src/anon/unit_001c0638.cpp touches. Only fields seen in that file are named; the ... |
| anon (header) | `src/anon/unit_001c38c0_structs.hpp` | Small struct views used by unit_001c38c0 (YS::ACTION_AIRSLIDE / GLIDE / GLIDEHOVER) |
| anon (header) | `src/anon/unit_001c7148_structs.hpp` | YS::PRIZEEFFECT object as seen by unit_001c7148.cpp (W1972Obj in that file is another view) |
| anon (header) | `src/anon/unit_001c91c8_structs.hpp` | Data layouts used by unit_001c91c8.cpp (YS::ACTION_LKDASH). The acting object is a YS::OBJ seen through YsPartyObj ... |
| anon (header) | `src/anon/unit_001ca8e0_structs.hpp` | YS::PRIZEEFFECT_PO / YS::PRIZE_PO layouts as seen by unit_001ca8e0.cpp |
| anon (header) | `src/anon/unit_001cc868_obj.h` | Struct views used by unit_001cc868.cpp (YS::PRIZE_CA / YS::PRIZEEFFECT / YS::BTLOBJ) |
| anon (header) | `src/anon/unit_001cd660_structs.hpp` | Data layouts used by src/anon/unit_001cd660.cpp (YS::CHOOSE_ATTACK, YS::CROWD_EVENT) |
| anon (header) | `src/anon/unit_001ce6e8_structs.hpp` | YS OBJ (game object; player, TRPLAYER). Only the fields used in unit_001ce6e8.cpp |
| anon (header) | `src/anon/unit_001cf0b0_obj.h` | Object layouts seen through raw offsets in unit_001cf0b0.cpp (YS::NMPLAYER, YS::MICKEY, YS::SORA and the player ...) |
| anon (header) | `src/anon/unit_001d12e8_structs.hpp` | Struct views used by src/anon/unit_001d12e8.cpp (YS::SORA command and voice handlers) |
| anon (header) | `src/anon/unit_001d14e0_structs.hpp` | YS::MISSION2D and its subclasses (MISSION_TIMER, MISSION_COUNT, MISSION_GAUGE, COMBOCOUNTER) as seen from the ... |
| anon (header) | `src/anon/unit_001d35e0.hpp` | Struct layouts used by src/anon/unit_001d35e0.cpp |
| anon (header) | `src/anon/unit_001d3c08_structs.hpp` | Data layouts used by unit_001d3c08.cpp (YS::LIMIT_TABLE, YS::SPECIAL_COMMAND, YS::MISSION_SCORE). Reuses ... |
| anon (header) | `src/anon/unit_001d4f40_structs.hpp` | Layouts used by unit_001d4f40.cpp. Only the fields this unit touches are named |
| anon (header) | `src/anon/unit_001d68e0_obj.h` | Player object as seen from YS::INDICATION (only the fields used here) |
| anon (header) | `src/anon/unit_001d7458_mission.hpp` | Parts of the YS::MISSION object (YsMission, returned by func_001bbcb0) as seen from unit_001d7458.cpp: the timer ... |
| anon (header) | `src/anon/unit_001d9d00_structs.hpp` | Structs for src/anon/unit_001d9d00.cpp (YS::JIGSAWPIECE, YS::CROWDOBJ and helpers) |
| anon (header) | `src/anon/unit_001dbfd8_obj.h` | Ryj::EFFECT and ryj::EFFECT_DATA layouts as seen through raw offsets in unit_001dbfd8.cpp. Only fields that the ... |
| anon (header) | `src/anon/unit_001ddcf0_structs.hpp` | Struct layouts used by src/anon/unit_001ddcf0.cpp (ryj::PAX effect sets, users and managers) |
| anon (header) | `src/anon/unit_001e0cb8_obj.h` | Ryj::LAST_XEMNUS_LASER layouts as seen through raw offsets in unit_001e0cb8.cpp. Only fields that the unit touches ... |
| anon (header) | `src/anon/unit_001e8ac8_ppp.h` | PppPart layouts as seen through raw offsets in unit_001e8ac8.cpp. Only fields that the unit touches are named ... |
| anon (header) | `src/anon/unit_001f0868_structs.hpp` | PppDrawMdlLoopZ: work area (at the particle object's work + offs[2]) and its parameter record |
| anon (header) | `src/anon/unit_001f45f8_structs.h` | Work area layouts for unit_001f45f8 (ppp programs). Only touched fields are named |
| anon (header) | `src/anon/unit_001fa1b8_ppp.h` | Structs for the ppp programs in unit_001fa1b8.cpp (KeShpDtt, KeLnsLp, KeLnsArnd, KeLnsClm, KeLnsCrn, KeLnsFls) |
| anon (header) | `src/anon/unit_001fb350_obj.h` | Ppp particle program layouts as seen through raw offsets in unit_001fb350.cpp. Only fields that the unit touches ... |
| anon (header) | `src/anon/unit_00200578_structs.hpp` | Work areas of the pppRyj* matrix programs in unit_00200578.cpp. A program's i-th work area is at (u8*)obj + ... |
| anon (header) | `src/anon/unit_002039c0_structs.hpp` | Ppp work areas used by unit_002039c0.cpp |
| anon (header) | `src/anon/unit_00204dd8_structs.hpp` | Ppp MegaBirth (matrix head) program input record used by unit_00204dd8.cpp |
| anon (header) | `src/anon/unit_002090c0_structs.hpp` | Data layouts used by src/anon/unit_002090c0.cpp (pppRyjMegaBirthModel work area) |
| anon (header) | `src/anon/unit_0020ad28_structs.hpp` | Ppp MegaBirth filter records used by unit_0020ad28.cpp (pppRyjMegaBirthFilter, pppRyjDrawMegaBirth). The emitter ... |
| anon (header) | `src/anon/unit_0020c580_structs.hpp` | Ppp MegaBirth records used by unit_0020c580.cpp (pppRyjMegaBirthModelFilter, pppRyjDrawMegaBirthUserCtrl*). The ... |
| anon (header) | `src/anon/unit_0021e988_lns.h` | Layouts seen through raw offsets in unit_0021e988.cpp (KeLns* lens-flare code, ppp rotations, a flagged node ...) |
| anon (header) | `src/anon/unit_00221e28_structs.hpp` | Views of the KeTh* bullet-pool records used by unit_00221e28.cpp |
| anon (header) | `src/anon/unit_00224780_structs.hpp` | Layouts used by unit_00224780.cpp (sa::EVENT file reads, bgm commands, small heap). Names are by use where clear ... |
| anon (header) | `src/anon/unit_0022d358_structs.hpp` | Layouts used by the sa::EVENT bin-command handlers in unit_0022d358.cpp. Names are by use where clear, otherwise ... |
| anon (header) | `src/anon/unit_00231500_structs.hpp` | Layouts used by the sa::EVENT handlers in unit_00231500.cpp. Names are by use where clear, otherwise by offset |
| anon (header) | `src/anon/unit_00232f08_structs.hpp` | Small struct views used by unit_00232f08 (sa::EVENT sequence commands) |
| anon (header) | `src/anon/unit_00236180_image.hpp` | Raw layouts of YI::IMAGE (0x1a0 bytes) and YI::IMAGE_FREEZE (0x18 bytes) as used by src/anon/unit_00236180.cpp. ... |
| anon (header) | `src/anon/unit_00237068_structs.hpp` | Layout of the YI::SPRITE object used by the functions in unit_00237068.cpp. Names come from the setter/getter that ... |
| anon (header) | `src/anon/unit_0023c968_structs.hpp` | Struct layouts used by src/anon/unit_0023c968.cpp (YI::LAYOUT, YI::VIBRATION) |
| anon (header) | `src/anon/unit_0023e5d0_structs.hpp` | Field layouts for Tz::MenuObj and Tz::Layout as used in src/anon/unit_0023e5d0.cpp |
| anon (header) | `src/anon/unit_0023f5b8_mcard.hpp` | Memory card work area pointed to by m_card_info (allocated with 0xc68 bytes in Tz::MCard init) |
| anon (header) | `src/anon/unit_00242478_structs.hpp` | Field layouts for the Tz sub-menus in unit_00242478.cpp (SubMenu table, HEFT / HECO select items). Only offsets ... |
| anon (header) | `src/anon/unit_00247ff0_structs.hpp` | Struct layouts used by src/anon/unit_00247ff0.cpp (Tz MUMI / TRTE sub-menus). dk::Sprite and dk::SpriteMessage are ... |
| anon (header) | `src/anon/unit_0024cda8_structs.hpp` | Small struct views used by unit_0024cda8 (Tz::TTPT minigame select menu) |
| anon (header) | `src/anon/unit_00250fb8_structs.hpp` | Data layouts used by unit_00250fb8.cpp (Tz camp-menu parts: cana / ALCA screens). Sprites use DkSprite / ... |
| anon (header) | `src/anon/unit_00254020_structs.hpp` | Struct views used by unit_00254020 (Tz::CmTop camp menu) |
| anon (header) | `src/anon/unit_002588e8_structs.hpp` | Small struct views used by unit_002588e8 (Tz pause / save-load menus) |
| anon (header) | `src/anon/unit_002632d0_structs.hpp` | Data layouts used by src/anon/unit_002632d0.cpp that no shared header covers |
| anon (header) | `src/anon/unit_00265580_structs.hpp` | Structs for src/anon/unit_00265580.cpp (Tz::CmStat / Tz::CmEquip status menu). Only the fields this unit touches ... |
| anon (header) | `src/anon/unit_0026c450_structs.hpp` | Struct views used by unit_0026c450.cpp (Tz camp menu: party, selector) |
| anon (header) | `src/anon/unit_002748a0_structs.hpp` | Field layouts for the Jiminy menu objects in unit_002748a0.cpp (Tz::Jiminy). Only offsets seen in that file are ... |
| anon (header) | `src/anon/unit_0027a6d8_structs.hpp` | Small struct views used by unit_0027a6d8 (Tz::CmAbility camp menu page) |
| anon (header) | `src/anon/unit_0027f2b0_structs.hpp` | Field layouts for src/anon/unit_0027f2b0.cpp (gumi pause / game over menus, advice window, Tz::PartyInfo ...) |
| anon (header) | `src/anon/unit_00282c68_structs.hpp` | Struct views used by src/anon/unit_00282c68.cpp (Tz::ItemInfo, Tz::CmTutorial) |
| anon (header) | `src/anon/unit_00288b00_structs.hpp` | Data layouts used by src/anon/unit_00288b00.cpp (Tz::Select, Tz::LaySeq, Tz::LaySeqMess and helpers). Field names ... |
| anon (header) | `src/anon/unit_0028c878_structs.hpp` | Struct layouts used by src/anon/unit_0028c878.cpp (Tz menu sprites, LightCur, MultiSeq) |
| anon (header) | `src/anon/unit_0028f1e0.hpp` | Raw data layouts seen through unit_0028f1e0.cpp. Field names are offsets unless the use is clear from the code |
| anon (header) | `src/anon/unit_00295d28_structs.hpp` | Struct views used by unit_00295d28.cpp (Tz::JmReport / Tz::JmStory) |
| anon (header) | `src/anon/unit_002982f0_structs.hpp` | Struct views used by unit_002982f0.cpp (Tz::JmAlbum) |
| anon (header) | `src/anon/unit_0029d008_structs.hpp` | Data layouts used by src/anon/unit_0029d008.cpp (Tz::JmDic, Jiminy dictionary pages) |
| anon (header) | `src/anon/unit_002a0908_structs.hpp` | Jm_diagram_work / jm_diagram_layout records (Jiminy journal character diagram), unit_002a0908.cpp |
| anon (header) | `src/anon/unit_002a40c8_structs.hpp` | One world row of the Jiminy treasure list (8 bytes, 15 of them at 0x1000) |
| anon (header) | `src/anon/unit_002a5a90_structs.hpp` | Struct views used by unit_002a5a90.cpp (Tz::JmBattle / Tz::JmSynthe) |
| anon (header) | `src/anon/unit_002a7308_structs.hpp` | Struct views used by src/anon/unit_002a7308.cpp (Tz::JmSynthe) |
| anon (header) | `src/anon/unit_002a99c8_structs.hpp` | Jiminy journal flag block (0x968 bytes, allocated by Tz::JmNewInfo::Init; pointer at jm_new_info_flags, a second ...) |
| anon (header) | `src/anon/unit_002b0950_structs.hpp` | Struct views used by unit_002b0950.cpp (Tz::JmPuzzle) |
| anon (header) | `src/anon/unit_002b3ac8_structs.hpp` | Three sprite animation ids of one Tz::CmSLBase window |
| anon (header) | `src/anon/unit_002bb8b0_structs.hpp` | Data layouts used by unit_002bb8b0.cpp (SE3D / SOUND sound-effect nodes). Offsets come from the |
| anon (header) | `src/anon/unit_002be020_structs.hpp` | Struct layouts used by src/anon/unit_002be020.cpp (worldmap::Libretto, worldmap::Obj). worldmap::Libretto itself ... |
| anon (header) | `src/anon/unit_002bebd0_structs.hpp` | Layouts seen through raw offsets in unit_002bebd0.cpp |
| anon (header) | `src/anon/unit_002c10e0_structs.hpp` | Field layouts used by src/anon/unit_002c10e0.cpp (dk::WM_TOTAL_INFO, the worldmap::Player view seen by the ...) |
| anon (header) | `src/anon/unit_002c2228_structs.hpp` | Data layout of dk::WM_LANDING (vtable 0x361c20), as built by the constructors 002c26f8/002c29d8 and torn down by ... |
| anon (header) | `src/anon/unit_002c44b8.h` | C views of the dk sprite objects used by dk::WM_LANDING::createSelect (unit_002c44b8.c). C++ code should use ... |
| anon (header) | `src/anon/unit_002c53c8_obj.h` | Field layouts used by src/anon/unit_002c53c8.cpp (worldmap objects and worldmap::Player). Only the fields that ... |
| anon (header) | `src/anon/unit_002c6420_structs.hpp` | Worldmap::Camera / worldmap::ObjCamera (vtables worldmap_camera_vtable, D_00361dc8), as written by ... |
| anon (header) | `src/anon/unit_002c7e68_structs.hpp` | Dk::WM_LANDING_INFO (vtable dk_wm_landing_info_vtable, 0x1738 bytes: func_001050d8(5944) in start). Sprites (0x198 ...) |
| anon (header) | `src/anon/unit_002c9998_structs.hpp` | Struct views used by unit_002c9998 (dk::WM_GLANDING_INFO, 0x2590 bytes). Only the fields this unit touches are ... |
| anon (header) | `src/anon/unit_002ca0e0_structs.hpp` | Layouts seen through raw offsets in unit_002ca0e0.cpp (dk::WM_GLANDING, world map gummi landing menu) |
| anon (header) | `src/anon/unit_002cf260_structs.hpp` | Field layout of Ti::MGObj (minigame object, 0xb20 bytes = AllocR(2848)) as used in unit_002cf260.cpp |
| anon (header) | `src/anon/unit_002d4548_structs.hpp` | Layouts seen through raw offsets in unit_002d4548.cpp (Ti::MGOarashi minigame objects) |
| anon (header) | `src/anon/unit_002d62d0_structs.hpp` | Struct layouts used by src/anon/unit_002d62d0.cpp (Ti::MGOarashi actions and objects) |
| anon (header) | `src/anon/unit_002d96d8_structs.hpp` | Data layouts used by unit_002d96d8.cpp (Ti::MGHachimitsuPlayer, Pooh honey minigame). Offsets come from the |
| anon (header) | `src/anon/unit_002da040_structs.hpp` | Data layouts for the Hachimitsu (Pooh honey) minigame objects used by unit_002da040.cpp. Offsets come from the |
| anon (header) | `src/anon/unit_002dd650_structs.hpp` | Ti::MGJumpPlayer as seen by unit_002dd650.cpp: a YS::PLAYER followed by Ti::MG* player fields |
| anon (header) | `src/anon/unit_002de3c8_structs.hpp` | Data layouts for the Ti::MGJump (Pooh jump minigame) code in unit_002de3c8.cpp. Offsets come from the |
| anon (header) | `src/anon/unit_002e1908_structs.hpp` | Structs for src/anon/unit_002e1908.cpp (Ti::MG_EHSidecar, the side-car shooting minigame). Only the fields this ... |
| anon (header) | `src/anon/unit_002e2f08_structs.hpp` | Data layouts used by src/anon/unit_002e2f08.cpp (Ti::MGUnitSeq, Ti::MapPathOpt, Ti path traps) |
| anon (header) | `src/anon/unit_002e5f70_structs.hpp` | Ti::Tim2 as seen from its constructors in unit_002e5f70 (two quad blocks, then four words and a u64) |
| anon (header) | `src/anon/unit_002e7b10_structs.hpp` | YS::OBJ as seen by the Ts__trap_* script functions in unit_002e7b10 (any object kind). Only the fields this unit ... |
| anon (header) | `src/anon/unit_002e9a00_structs.hpp` | Ts::TARGET_SEARCHER and the YS::OBJ fields it reads (unit_002e9a00.cpp) |
| anon (header) | `src/anon/unit_002eaa68_structs.hpp` | Data layouts used by src/anon/unit_002eaa68.cpp (Ts::ACTION_DICE) |
| anon (header) | `src/anon/unit_002eaf38_structs.hpp` | YS::OBJ (the player riding the skateboard) as seen through raw offsets in unit_002eaf38.cpp. Only fields this unit ... |
| anon (header) | `src/anon/unit_002ecdb0_structs.hpp` | Menu widget tree node (menu__Widget__*): children in a singly linked list (children.head .. children.tail through ...) |
| anon (header) | `src/anon/unit_002ee8a8_structs.hpp` | Struct layouts used by src/anon/unit_002ee8a8.cpp (menu::ObjWidget and its menu::Motion sequencer) |
| anon (header) | `src/anon/unit_003197d0_structs.hpp` | Layouts of the dk widget objects torn down by the linkonce destructors in unit_003197d0.cpp. Names are by offset ... |
| anon (header) | `src/anon/unit_0031b9e0_structs.hpp` | Field layouts for objects used in unit_0031b9e0.cpp. Only offsets seen in that file are named; names say how the ... |
| anon (header) | `src/anon/unit_0031e268_structs.hpp` | Struct layouts used by src/anon/unit_0031e268.cpp |
| anon (header) | `src/anon/unit_0031f2f8_structs.hpp` | Struct layouts used by src/anon/unit_0031f2f8.cpp |
| anon (header) | `src/anon/unit_00320528_structs.hpp` | Structs for src/anon/unit_00320528.cpp (raw offsets turned into fields; bytes unchanged) |
| anon (header) | `src/anon/unit_00321728_structs.hpp` | Structs for src/anon/unit_00321728.cpp (raw offsets turned into fields; bytes unchanged) |
| anon (header) | `src/anon/unit_00323978_structs.hpp` | Struct layouts used by src/anon/unit_00323978.cpp |
| anon (header) | `src/anon/unit_00324808_structs.hpp` | Data layouts used by unit_00324808.cpp (linkonce copies: destructors and intrusive lists). YS::STDOBJ fields come ... |
| sdk | `src/sdk/eeloadfile.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/filestub.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/glue.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/iopheap.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/iopreset.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/kprintf.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/kprintf_00306e48.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libcdvd_002f6698.c` | Sony PS2 SDK rebuild, libcdvd |
| sdk | `src/sdk/libcdvd_002f6870.c` | Sony PS2 SDK rebuild, libcdvd |
| sdk | `src/sdk/libcdvd_002f77b0.c` | Sony PS2 SDK rebuild, libcdvd |
| sdk | `src/sdk/libdbc.c` | Sony PS2 SDK rebuild, libdbc |
| sdk | `src/sdk/libdma.c` | Sony PS2 SDK rebuild, libdma |
| sdk | `src/sdk/libgraph2.c` | Sony PS2 SDK rebuild, libgraph |
| sdk | `src/sdk/libgraph3.c` | Sony PS2 SDK rebuild, libgraph |
| sdk | `src/sdk/libgraph_002f1e18.c` | Sony PS2 SDK rebuild, libgraph |
| sdk | `src/sdk/libkernl_00305aa0.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_00305b40.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_00305f18.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_00306058.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_003064e8.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_00306580.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_00306600.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_00306698.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_003081d0.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_003086b8.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_00308730.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_00308b30.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_00308f00.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_003094b8.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_003096b8.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_00309860.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_0030ee00.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_0030ee98.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_0030ef20.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_0030f068.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_0030f0e0.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_0030f128.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_0030f250.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_0030f290.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_0030f500.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_0030f548.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_0030f688.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_0030fc60.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_0030ff58.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_0030ffd8.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_00310048.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_00310958.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_00310990.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_00310f38.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_00310fe0.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_00311310.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_00311368.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_00311460.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_003114f0.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_00366450.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_00366ad0.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_00366c10.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libkernl_00366dd0.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/libmc.c` | Sony PS2 SDK rebuild, libmc |
| sdk | `src/sdk/libpad2.c` | Sony PS2 SDK rebuild, libpad2 |
| sdk | `src/sdk/libvib.c` | Sony PS2 SDK rebuild, libvib |
| sdk | `src/sdk/libvu0_002f4298.c` | Sony PS2 SDK rebuild, libvu0 |
| sdk | `src/sdk/libvu0_002f4310.c` | Sony PS2 SDK rebuild, libvu0 |
| sdk | `src/sdk/libvu0_002f44e8.c` | Sony PS2 SDK rebuild, libvu0 |
| sdk | `src/sdk/libvu0_002f45f0.c` | Sony PS2 SDK rebuild, libvu0 |
| sdk | `src/sdk/libvu0_002f4820.c` | Sony PS2 SDK rebuild, libvu0 |
| sdk | `src/sdk/libvu0_002f49c0.c` | Sony PS2 SDK rebuild, libvu0 |
| sdk | `src/sdk/sdk_w1259.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/sdk_w1330.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/sdk_w1331.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/sdk_w2374.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/sdk_w2377.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/sdk_w2385.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/sdk_w2395.c` | Sony PS2 SDK rebuild, libkernl |
| sdk | `src/sdk/sdk_w2396.c` | Sony PS2 SDK rebuild, libgraph |
| sdk | `src/sdk/sifrpc_002f1b48.c` | Sony PS2 SDK rebuild, SIF RPC client |
| sdk | `src/sdk/sifrpc_002f1cc0.c` | Sony PS2 SDK rebuild, SIF RPC client |
| sdk | `src/sdk/sifrpc_002f1d30.c` | Sony PS2 SDK rebuild, SIF RPC client |
| sdk | `src/sdk/sifrpc_002f1da0.c` | Sony PS2 SDK rebuild, library |
| newlib/libc | `src/newlib/libc/abort.c` | newlib libc rebuild, standard C library routines |
| newlib/libc | `src/newlib/libc/abs.c` | newlib libc rebuild, standard C library routines |
| newlib/libc | `src/newlib/libc/atexit.c` | newlib libc rebuild, standard C library routines |
| newlib/libc | `src/newlib/libc/atoi.c` | newlib libc rebuild, standard C library routines |
| newlib/libc | `src/newlib/libc/bsearch.c` | newlib libc rebuild, standard C library routines |
| newlib/libc | `src/newlib/libc/bzero.c` | newlib libc rebuild, standard C library routines |
| newlib/libc | `src/newlib/libc/callocr.c` | newlib libc rebuild, reentrant (_r) routines that take the reent struct |
| newlib/libc | `src/newlib/libc/closer.c` | newlib libc rebuild, reentrant system-call wrappers (call the OS routine, store errno in the reent struct) |
| newlib/libc | `src/newlib/libc/ctype.h` | newlib libc rebuild, shared header: declarations and macros used by the files next to it |
| newlib/libc | `src/newlib/libc/dtoa.c` | newlib libc rebuild, reentrant (_r) routines that take the reent struct |
| newlib/libc | `src/newlib/libc/errno.c` | newlib libc rebuild, standard C library routines |
| newlib/libc | `src/newlib/libc/exit.c` | newlib libc rebuild, standard C library routines |
| newlib/libc | `src/newlib/libc/fflush.c` | newlib libc rebuild, standard C library routines |
| newlib/libc | `src/newlib/libc/findfp.c` | newlib libc rebuild, reentrant (_r) routines that take the reent struct |
| newlib/libc | `src/newlib/libc/fputs.c` | newlib libc rebuild, standard C library routines |
| newlib/libc | `src/newlib/libc/freer.c` | newlib libc rebuild, reentrant (_r) routines that take the reent struct |
| newlib/libc | `src/newlib/libc/fstatr.c` | newlib libc rebuild, reentrant system-call wrappers (call the OS routine, store errno in the reent struct) |
| newlib/libc | `src/newlib/libc/fvwrite.c` | newlib libc rebuild, standard C library routines |
| newlib/libc | `src/newlib/libc/fwalk.c` | newlib libc rebuild, standard C library routines |
| newlib/libc | `src/newlib/libc/index.c` | newlib libc rebuild, standard C library routines |
| newlib/libc | `src/newlib/libc/local.h` | newlib libc rebuild, shared header: declarations and macros used by the files next to it |
| newlib/libc | `src/newlib/libc/locale.c` | newlib libc rebuild, reentrant (_r) routines that take the reent struct |
| newlib/libc | `src/newlib/libc/lseekr.c` | newlib libc rebuild, reentrant system-call wrappers (call the OS routine, store errno in the reent struct) |
| newlib/libc | `src/newlib/libc/makebuf.c` | newlib libc rebuild, standard C library routines |
| newlib/libc | `src/newlib/libc/malloc.c` | newlib libc rebuild, standard C library routines |
| newlib/libc | `src/newlib/libc/mallocr.c` | newlib libc rebuild, reentrant (_r) routines that take the reent struct |
| newlib/libc | `src/newlib/libc/mbtowc_r.c` | newlib libc rebuild, reentrant (_r) routines that take the reent struct |
| newlib/libc | `src/newlib/libc/mlock.c` | newlib libc rebuild, standard C library routines |
| newlib/libc | `src/newlib/libc/mprec.c` | newlib libc rebuild, standard C library routines |
| newlib/libc | `src/newlib/libc/newlib.h` | newlib libc rebuild, shared header: declarations and macros used by the files next to it |
| newlib/libc | `src/newlib/libc/printf.c` | newlib libc rebuild, reentrant (_r) routines that take the reent struct |
| newlib/libc | `src/newlib/libc/puts.c` | newlib libc rebuild, reentrant (_r) routines that take the reent struct |
| newlib/libc | `src/newlib/libc/qsort.c` | newlib libc rebuild, standard C library routines |
| newlib/libc | `src/newlib/libc/rand.c` | newlib libc rebuild, standard C library routines |
| newlib/libc | `src/newlib/libc/readr.c` | newlib libc rebuild, reentrant system-call wrappers (call the OS routine, store errno in the reent struct) |
| newlib/libc | `src/newlib/libc/reent.c` | newlib libc rebuild, standard C library routines |
| newlib/libc | `src/newlib/libc/s_isinf.c` | newlib libc rebuild, standard C library routines |
| newlib/libc | `src/newlib/libc/s_isnan.c` | newlib libc rebuild, standard C library routines |
| newlib/libc | `src/newlib/libc/sbrkr.c` | newlib libc rebuild, reentrant system-call wrappers (call the OS routine, store errno in the reent struct) |
| newlib/libc | `src/newlib/libc/signal.c` | newlib libc rebuild, reentrant (_r) routines that take the reent struct |
| newlib/libc | `src/newlib/libc/signalr.c` | newlib libc rebuild, reentrant system-call wrappers (call the OS routine, store errno in the reent struct) |
| newlib/libc | `src/newlib/libc/sprintf.c` | newlib libc rebuild, reentrant (_r) routines that take the reent struct |
| newlib/libc | `src/newlib/libc/stdio.c` | newlib libc rebuild, standard C library routines |
| newlib/libc | `src/newlib/libc/strrchr.c` | newlib libc rebuild, standard C library routines |
| newlib/libc | `src/newlib/libc/strstr.c` | newlib libc rebuild, standard C library routines |
| newlib/libc | `src/newlib/libc/strtol.c` | newlib libc rebuild, reentrant (_r) routines that take the reent struct |
| newlib/libc | `src/newlib/libc/toupper.c` | newlib libc rebuild, standard C library routines |
| newlib/libc | `src/newlib/libc/vfprintf.c` | newlib libc rebuild, reentrant (_r) routines that take the reent struct |
| newlib/libc | `src/newlib/libc/vsprintf.c` | newlib libc rebuild, reentrant (_r) routines that take the reent struct |
| newlib/libc | `src/newlib/libc/writer.c` | newlib libc rebuild, reentrant system-call wrappers (call the OS routine, store errno in the reent struct) |
| newlib/libc | `src/newlib/libc/wsetup.c` | newlib libc rebuild, standard C library routines |
| newlib/libm | `src/newlib/libm/e_sqrt.c` | newlib libm (fdlibm) rebuild, IEEE-754 core routine |
| newlib/libm | `src/newlib/libm/ef_acos.c` | newlib libm (fdlibm) rebuild, IEEE-754 core routine (float) |
| newlib/libm | `src/newlib/libm/ef_asin.c` | newlib libm (fdlibm) rebuild, IEEE-754 core routine (float) |
| newlib/libm | `src/newlib/libm/ef_atan2.c` | newlib libm (fdlibm) rebuild, IEEE-754 core routine (float) |
| newlib/libm | `src/newlib/libm/ef_exp.c` | newlib libm (fdlibm) rebuild, IEEE-754 core routine (float) |
| newlib/libm | `src/newlib/libm/ef_fmod.c` | newlib libm (fdlibm) rebuild, IEEE-754 core routine (float) |
| newlib/libm | `src/newlib/libm/ef_log.c` | newlib libm (fdlibm) rebuild, IEEE-754 core routine (float) |
| newlib/libm | `src/newlib/libm/ef_pow.c` | newlib libm (fdlibm) rebuild, IEEE-754 core routine (float) |
| newlib/libm | `src/newlib/libm/ef_rem_pio2.c` | newlib libm (fdlibm) rebuild, IEEE-754 core routine (float) |
| newlib/libm | `src/newlib/libm/ef_sqrt.c` | newlib libm (fdlibm) rebuild, IEEE-754 core routine (float) |
| newlib/libm | `src/newlib/libm/fdlibm.h` | newlib libm rebuild, shared header: declarations and macros used by the files next to it |
| newlib/libm | `src/newlib/libm/kf_cos.c` | newlib libm (fdlibm) rebuild, kernel helper for the trig routines (float) |
| newlib/libm | `src/newlib/libm/kf_rem_pio2.c` | newlib libm (fdlibm) rebuild, kernel helper for the trig routines (float) |
| newlib/libm | `src/newlib/libm/kf_sin.c` | newlib libm (fdlibm) rebuild, kernel helper for the trig routines (float) |
| newlib/libm | `src/newlib/libm/kf_tan.c` | newlib libm (fdlibm) rebuild, kernel helper for the trig routines (float) |
| newlib/libm | `src/newlib/libm/s_atan.c` | newlib libm (fdlibm) rebuild, basic routine |
| newlib/libm | `src/newlib/libm/s_fabs.c` | newlib libm (fdlibm) rebuild, basic routine |
| newlib/libm | `src/newlib/libm/sf_atan.c` | newlib libm (fdlibm) rebuild, basic routine (float) |
| newlib/libm | `src/newlib/libm/sf_ceil.c` | newlib libm (fdlibm) rebuild, basic routine (float) |
| newlib/libm | `src/newlib/libm/sf_copysign.c` | newlib libm (fdlibm) rebuild, basic routine (float) |
| newlib/libm | `src/newlib/libm/sf_cos.c` | newlib libm (fdlibm) rebuild, basic routine (float) |
| newlib/libm | `src/newlib/libm/sf_fabs.c` | newlib libm (fdlibm) rebuild, basic routine (float) |
| newlib/libm | `src/newlib/libm/sf_floor.c` | newlib libm (fdlibm) rebuild, basic routine (float) |
| newlib/libm | `src/newlib/libm/sf_scalbn.c` | newlib libm (fdlibm) rebuild, basic routine (float) |
| newlib/libm | `src/newlib/libm/sf_sin.c` | newlib libm (fdlibm) rebuild, basic routine (float) |
| newlib/libm | `src/newlib/libm/sf_tan.c` | newlib libm (fdlibm) rebuild, basic routine (float) |
| newlib/libm | `src/newlib/libm/w_sqrt.c` | newlib libm (fdlibm) rebuild, wrapper that adds the errno/matherr handling |
| newlib/libm | `src/newlib/libm/wf_acos.c` | newlib libm (fdlibm) rebuild, wrapper that adds the errno/matherr handling (float) |
| newlib/libm | `src/newlib/libm/wf_asin.c` | newlib libm (fdlibm) rebuild, wrapper that adds the errno/matherr handling (float) |
| newlib/libm | `src/newlib/libm/wf_atan2.c` | newlib libm (fdlibm) rebuild, wrapper that adds the errno/matherr handling (float) |
| newlib/libm | `src/newlib/libm/wf_exp.c` | newlib libm (fdlibm) rebuild, wrapper that adds the errno/matherr handling (float) |
| newlib/libm | `src/newlib/libm/wf_fmod.c` | newlib libm (fdlibm) rebuild, wrapper that adds the errno/matherr handling (float) |
| newlib/libm | `src/newlib/libm/wf_log.c` | newlib libm (fdlibm) rebuild, wrapper that adds the errno/matherr handling (float) |
| newlib/libm | `src/newlib/libm/wf_pow.c` | newlib libm (fdlibm) rebuild, wrapper that adds the errno/matherr handling (float) |
| libgcc | `src/libgcc/_addsub_df.c` | libgcc (GCC runtime) rebuild, soft-float (fp-bit) arithmetic |
| libgcc | `src/libgcc/_compare_df.c` | libgcc (GCC runtime) rebuild, soft-float (fp-bit) compare |
| libgcc | `src/libgcc/_df_to_sf.c` | libgcc (GCC runtime) rebuild, soft-float (fp-bit) conversion |
| libgcc | `src/libgcc/_df_to_si.c` | libgcc (GCC runtime) rebuild, soft-float (fp-bit) conversion |
| libgcc | `src/libgcc/_df_to_usi.c` | libgcc (GCC runtime) rebuild, soft-float (fp-bit) conversion |
| libgcc | `src/libgcc/_div_df.c` | libgcc (GCC runtime) rebuild, soft-float (fp-bit) arithmetic |
| libgcc | `src/libgcc/_divdi3.c` | libgcc (GCC runtime) rebuild, 64-bit integer arithmetic for a 32-bit target |
| libgcc | `src/libgcc/_fixunsdfdi.c` | libgcc (GCC runtime) rebuild, soft-float (fp-bit) conversion |
| libgcc | `src/libgcc/_fixunssfdi.c` | libgcc (GCC runtime) rebuild, soft-float (fp-bit) conversion |
| libgcc | `src/libgcc/_floatdidf.c` | libgcc (GCC runtime) rebuild, soft-float (fp-bit) conversion |
| libgcc | `src/libgcc/_floatdisf.c` | libgcc (GCC runtime) rebuild, soft-float (fp-bit) conversion |
| libgcc | `src/libgcc/_fpcmp_parts_df.c` | libgcc (GCC runtime) rebuild, soft-float (fp-bit) compare |
| libgcc | `src/libgcc/_make_df.c` | libgcc (GCC runtime) rebuild, soft-float (fp-bit) helper that packs or unpacks the float/double format |
| libgcc | `src/libgcc/_make_sf.c` | libgcc (GCC runtime) rebuild, soft-float (fp-bit) helper that packs or unpacks the float/double format |
| libgcc | `src/libgcc/_moddi3.c` | libgcc (GCC runtime) rebuild, 64-bit integer arithmetic for a 32-bit target |
| libgcc | `src/libgcc/_mul_df.c` | libgcc (GCC runtime) rebuild, soft-float (fp-bit) arithmetic |
| libgcc | `src/libgcc/_muldi3.c` | libgcc (GCC runtime) rebuild, 64-bit integer arithmetic for a 32-bit target |
| libgcc | `src/libgcc/_pack_df.c` | libgcc (GCC runtime) rebuild, soft-float (fp-bit) helper that packs or unpacks the float/double format |
| libgcc | `src/libgcc/_pack_sf.c` | libgcc (GCC runtime) rebuild, soft-float (fp-bit) helper that packs or unpacks the float/double format |
| libgcc | `src/libgcc/_sf_to_df.c` | libgcc (GCC runtime) rebuild, soft-float (fp-bit) conversion |
| libgcc | `src/libgcc/_sf_to_usi.c` | libgcc (GCC runtime) rebuild, soft-float (fp-bit) conversion |
| libgcc | `src/libgcc/_si_to_df.c` | libgcc (GCC runtime) rebuild, soft-float (fp-bit) conversion |
| libgcc | `src/libgcc/_udivdi3.c` | libgcc (GCC runtime) rebuild, 64-bit integer arithmetic for a 32-bit target |
| libgcc | `src/libgcc/_umoddi3.c` | libgcc (GCC runtime) rebuild, 64-bit integer arithmetic for a 32-bit target |
| libgcc | `src/libgcc/_unpack_df.c` | libgcc (GCC runtime) rebuild, soft-float (fp-bit) helper that packs or unpacks the float/double format |
| libgcc | `src/libgcc/_unpack_sf.c` | libgcc (GCC runtime) rebuild, soft-float (fp-bit) helper that packs or unpacks the float/double format |
| libgcc | `src/libgcc/crtend.c` | libgcc (GCC runtime) rebuild, end-of-sections runtime stub |
| libgcc | `src/libgcc/ee-gthr.c` | libgcc (GCC runtime) rebuild, thread hooks used by the runtime |
| libgcc | `src/libgcc/fp-bit.h` | libgcc (GCC runtime) rebuild, shared header: declarations and macros used by the files next to it |
| libgcc | `src/libgcc/libgcc2.h` | libgcc (GCC runtime) rebuild, shared header: declarations and macros used by the files next to it |
| libgcc | `src/libgcc/udivmoddi4.h` | libgcc (GCC runtime) rebuild, shared header: declarations and macros used by the files next to it |
| libgcc | `src/libgcc/unwind-dw2-fde.c` | libgcc (GCC runtime) rebuild, DWARF2 exception unwinder |
| libgcc | `src/libgcc/unwind-dw2.c` | libgcc (GCC runtime) rebuild, DWARF2 exception unwinder |
| libsupc++ | `src/libsupc++/eh_alloc.cpp` | libsupc++ (GCC C++ runtime) rebuild, exception handling and RTTI support |
| libsupc++ | `src/libsupc++/eh_catch.cpp` | libsupc++ (GCC C++ runtime) rebuild, exception handling and RTTI support |
| libsupc++ | `src/libsupc++/eh_exception.cpp` | libsupc++ (GCC C++ runtime) rebuild, exception handling and RTTI support |
| libsupc++ | `src/libsupc++/eh_globals.cpp` | libsupc++ (GCC C++ runtime) rebuild, exception handling and RTTI support |
| libsupc++ | `src/libsupc++/eh_personality.cpp` | libsupc++ (GCC C++ runtime) rebuild, exception handling and RTTI support |
| libsupc++ | `src/libsupc++/eh_terminate.cpp` | libsupc++ (GCC C++ runtime) rebuild, exception handling and RTTI support |
| libsupc++ | `src/libsupc++/eh_throw.cpp` | libsupc++ (GCC C++ runtime) rebuild, exception handling and RTTI support |
| libsupc++ | `src/libsupc++/pure.cpp` | libsupc++ (GCC C++ runtime) rebuild, the handler called for a pure virtual call |
| libsupc++ | `src/libsupc++/tinfo.cpp` | libsupc++ (GCC C++ runtime) rebuild, RTTI type_info classes |
| libsupc++ | `src/libsupc++/unwind-cxx.h` | libsupc++ (GCC C++ runtime) rebuild, shared header: declarations and macros used by the files next to it |
| libsupc++ | `src/libsupc++/unwind-pe.h` | libsupc++ (GCC C++ runtime) rebuild, shared header: declarations and macros used by the files next to it |
| anon | `src/anon/unit_00119f48.cpp` | Functions of kn::Friend |
| anon | `src/anon/unit_001374c8.cpp` | The treasure and prize info windows (dk::TREASURE_INFO and its box, event and prize variants) |
| anon | `src/anon/unit_00138480.cpp` | The pause thread, boot set-up and the 2D sprite classes (dk::Pause, dk::Sprite, dk::SpriteMessage, dk::Sprite3D) |
| anon | `src/anon/unit_0013dfb8.cpp` | HUD helper sprites, the lock-on mark and flat textured quads (dk::LockOn, dk::CIRCLE_MASK, dk::Ft4Base, dk::Ft4) |
| anon | `src/anon/unit_0013ef70.cpp` | Screen transition effects and the object (field) camera (dk::JumpEffect, dk::FadeBlackJumpEffect, dk::ObjCamera) |
| anon | `src/anon/unit_00141100.cpp` | Unnamed functions, probably helpers of dk::ObjCamera (they call into it) |
| anon | `src/anon/unit_00165db8.cpp` | Functions of dk::ObjOcc |
| anon | `src/anon/unit_0019ea10.cpp` | The screen blur effect (YS::BLUR), auto commands of the reaction command searcher (YS::RC_SEARCHER) and map effect start-up (YS::UNIT::Activate) |
| anon | `src/anon/unit_001bc2a8.cpp` | Functions of YS::COMMAND_SLOT |
| anon | `src/anon/unit_001bff88.cpp` | Attack hit bookkeeping (YS::ATTACK_CHECK) |
| anon | `src/anon/unit_001c2b58.cpp` | Abilities (YS::ABILITY), hit marks (YS::HITMARK), player parameters and landing point flags |
| anon | `src/anon/unit_001c38c0.cpp` | The glide, glide hover and air slide actions of the player |
| anon | `src/anon/unit_001d2810.cpp` | The treasure prize manager of one world (YS::PRIZE_TR), the "dead Sora" action and the Atlantica dolphin ride action |
| anon | `src/anon/unit_001d3c08.cpp` | The Limit and summon table (YS::LIMIT_TABLE) and the special (reaction) command slot (YS::SPECIAL_COMMAND) |
| anon | `src/anon/unit_001d63a8.cpp` | Functions of YS::CROWD_N_MU060, YS::ANTI_FORM |
| anon | `src/anon/unit_001d68e0.cpp` | The command indication (YS::INDICATION), the summon table and summon levels, and mission options (YS::MISSION) |
| anon | `src/anon/unit_001dd2b8.cpp` | Functions of ryj::EFFECT, ryj |
| anon | `src/anon/unit_001dd920.cpp` | Functions of ryj::EFFECT |
| anon | `src/anon/unit_00292998.cpp` | Functions of Tz::UnitLoad |
| anon | `src/anon/unit_002bb070.cpp` | 3D sound nodes (SE3D) |
| anon | `src/anon/unit_002bb8b0.cpp` | Positioned 3D sound effects and voices (SE3D and SOUND node lists) |
| anon | `src/anon/unit_002bdb70.cpp` | Functions of worldmap::Libretto |
| anon | `src/anon/unit_002be020.cpp` | World map objects, story scenes ("libretto") and the world map manager |
