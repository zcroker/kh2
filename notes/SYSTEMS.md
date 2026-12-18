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
