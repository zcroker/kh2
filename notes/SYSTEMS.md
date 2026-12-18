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
