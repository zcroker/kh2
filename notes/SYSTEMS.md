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
