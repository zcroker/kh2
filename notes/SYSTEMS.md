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
| ti (anon unit) | `src/anon/unit_002de3c8.cpp` | 100 Acre Wood jumping and escape minigames |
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
| draw (anon unit) | `src/anon/unit_0020f118.cpp` | Shape packet builders (draw/shape.c), part 2: model parts and GS tests |
| draw (anon unit) | `src/anon/unit_00213ea8.cpp` | Shape packet builders (draw/shape.c), part 3: model draw packets |
| draw (anon unit) | `src/anon/unit_0021aee8.cpp` | Shape packet builders (draw/shape.c), part 1: sprites and textured quads |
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
