# Struct headers: catalogue, comparison and merge plan

Snapshot of the repo at commit `db17d0db` (5 Dec 2026). This note covers the 87 struct headers that helpers added next to units: every `src/anon/unit_*` header (`*_structs.hpp`, `*_obj.h`, `*_obj.hpp`, `*_ppp.h`, `*_vm.hpp`, `*_mission.hpp`, `*_seq.hpp`, `*_image.hpp`, `*_friend.hpp`, `*_lns.h`, `unit_XXXXXXXX.h/.hpp`) plus the struct headers added in the last three days outside `src/anon` (`src/global/task.h`, `src/harata/libdk/bgobj_data.h`, `src/naka/libkn/memoryallocator.hpp`, `src/sasa/event_layout.hpp`, `src/anon/treasure_info_obj.hpp`, `src/yasui/libys/{areadata.h,friend_obj.h,mission_obj.h,motion_obj.h,npc_obj.h,party_obj.h,player_obj.h,summon_obj.h}`, `src/yasui/libys/unit_data_path.hpp`).

How the facts were gathered:
- Offsets and sizes come from the compiler, not from comments: each header was compiled on its own with `clang++ --target=mipsel-linux-gnu -Xclang -fdump-record-layouts` (32-bit MIPS little endian, same sizes and alignment as the EE for these plain types). All 87 headers compiled without errors; 569 structs were found.
- "Game class" comes from the comment above each struct or at the top of its header. Where a class is only likely (same size and same destructor family, but no comment naming it), the section says so.
- "Used by" is every file under `src/` that `#include`s the header.

In short: **47 game classes (or shared records) have two or more views.** Eight struct names are defined twice with different layouts: `YsObj` (3 headers), `YsSheet`, `YsMotion`, `OctDrawFile`, `Obj2DData`, `EvCmdB`, `BarEntry`, `YsTrapRef`.

Already shared (no work needed): `src/yasui/libys/party_obj.h` (`YsPartyObj`) is included by `player_obj.h`, `summon_obj.h`, `mission_obj.h` and `motion_obj.h`; `unit_00185d10_obj.h` is included by `unit_00170f58_obj.h` and `unit_0018f140_structs.hpp`; `unit_001b2780_obj.h` by `unit_001d7458` and `unit_0018f140_structs.hpp`; `unit_0014ecb8_structs.hpp` by `unit_003197d0` and `unit_0031b9e0_structs.hpp`; `unit_00239988_seq.hpp` by `unit_0027f2b0_structs.hpp`; `unit_001fb350_obj.h` by `unit_001e8ac8_ppp.h`; `unit_0031e268_structs.hpp` by `unit_0031f2f8_structs.hpp`; `unit_00321728_structs.hpp` by `unit_00320528`; `unit_0022d358_structs.hpp` by `unit_00224780_structs.hpp`; `unit_002da040_structs.hpp` by `unit_002de3c8_structs.hpp`; `unit_00113628_structs.hpp` by `unit_00113fb0_structs.hpp`.

## 1. Catalogue

### 1a. Views grouped by game class

Rows for YI::SEQUENCE, dk::Sprite, dk::SpriteMessage and YS::SHEET describe the views before the merge of 5 Dec 2026 (section 3e); those structs no longer exist. Only classes that have two or more views are listed here. Size is `sizeof` as the compiler lays the struct out (clang, MIPS 32-bit little endian).

| Game class | Header | Struct | Size | Used by |
|---|---|---|---|---|
| YS::OBJ and its subclasses | `src/anon/unit_00169f98_obj.h` | `U169Obj` | 0xad0 | unit_00169f98 |
| YS::OBJ and its subclasses | `src/anon/unit_00170f58_obj.h` | `U170Obj` | 0xb90 | unit_00170f58 |
| YS::OBJ and its subclasses | `src/anon/unit_00171e58_obj.h` | `YsTrapObj` | 0xb48 | unit_00171e58 |
| YS::OBJ and its subclasses | `src/anon/unit_0017c400_obj.h` | `YsObj17c400` | 0x7fc | unit_0017c400 |
| YS::OBJ and its subclasses | `src/anon/unit_00183088_obj.h` | `YsMoveObj` | 0xa08 | unit_00183088 |
| YS::OBJ and its subclasses | `src/anon/unit_001ada38_structs.hpp` | `U1ada38Obj` | 0xb54 | unit_001ada38 |
| YS::OBJ and its subclasses | `src/anon/unit_001b87a0_obj.h` | `U1b87a0Obj` | 0xb74 | unit_001b87a0 |
| YS::OBJ and its subclasses | `src/anon/unit_001c0638_structs.hpp` | `YsObjU1c0` | 0xac0 | unit_001c0638 |
| YS::OBJ and its subclasses | `src/anon/unit_0019ba60_obj.h` | `YsObj` | 0xb4c | unit_0019ba60 |
| YS::OBJ and its subclasses | `src/anon/unit_0019fb70_structs.hpp` | `YsObj` | 0x158 | unit_0019fb70 |
| YS::OBJ and its subclasses | `src/anon/unit_001ce6e8_structs.hpp` | `YsObj` | 0xb78 | unit_001ce6e8 |
| YS::OBJ and its subclasses | `src/anon/unit_002eaf38_structs.hpp` | `TsSkateObj` | 0xb50 | unit_002eaf38 |
| YS::OBJ and its subclasses | `src/anon/unit_002d4548_structs.hpp` | `MGOAnyObj` | 0xaf4 | unit_002d4548 |
| YS::OBJ and its subclasses | `src/anon/unit_001bc568_obj.h` | `YsCmdObj` | 0xb54 | unit_001bc568 |
| YS::OBJ and its subclasses | `src/anon/unit_001bc568_obj.h` | `YsPrizeBox` | 0x9f0 | unit_001bc568 |
| YS::OBJ and its subclasses | `src/anon/unit_00185d10_obj.h` | `YsBtlObj` | 0xb44 | unit_00170f58_obj.h, unit_00185d10, unit_0018f140_structs.hpp |
| YS::OBJ and its subclasses | `src/anon/unit_0018f140_structs.hpp` | `YsBtlObjAf4` | 0xaf8 | unit_0018f140 |
| YS::OBJ and its subclasses | `src/anon/unit_00199688_structs.hpp` | `UgBtlObj` | 0xaac | unit_00199688 |
| YS::OBJ and its subclasses | `src/anon/unit_0019fb70_structs.hpp` | `YsSheetOwner` | 0xb54 | unit_0019fb70 |
| YS::OBJ and its subclasses | `src/anon/unit_001b2780_obj.h` | `YsU1bObj` | 0xb50 | unit_001b2780, unit_001d7458, unit_0018f140_structs.hpp |
| YS::OBJ and its subclasses | `src/anon/unit_00197fe0_obj.h` | `StdObj` | 0xafc | unit_00197fe0 |
| YS::OBJ and its subclasses | `src/anon/unit_002c53c8_obj.h` | `WmObj` | 0xa00 | unit_002c53c8 |
| YS::OBJ and its subclasses | `src/anon/unit_002bebd0_structs.hpp` | `WmSymbol` | 0xafc | unit_002bebd0 |
| YS::OBJ and its subclasses | `src/yasui/libys/party_obj.h` | `YsPartyObj` | 0xb44 | mission_obj.h, party, summon_obj.h, player_obj.h, motion_obj.h |
| YS::OBJ and its subclasses | `src/yasui/libys/friend_obj.h` | `YsFriendObj` | 0xb50 | friend |
| YS::OBJ and its subclasses | `src/yasui/libys/player_obj.h` | `YsPlayerObj` | 0xb68 | player |
| YS::OBJ and its subclasses | `src/yasui/libys/summon_obj.h` | `YsSumObj` | 0xd00 | summon |
| YS::OBJ and its subclasses | `src/yasui/libys/npc_obj.h` | `YsNpc` | 0xb34 | npc |
| YS::OBJ and its subclasses | `src/anon/unit_0010b978_friend.hpp` | `FriendObj10b978` | 0xc6c | unit_0010b978 |
| YS::OBJ and its subclasses | `src/anon/unit_0010f338_structs.hpp` | `FrObj` | 0xcf4 | unit_0010f338 |
| YS::OBJ and its subclasses | `src/anon/unit_00113628_structs.hpp` | `FpFriend` | 0xa08 | unit_00113628, unit_00113fb0_structs.hpp |
| YS::OBJ and its subclasses | `src/anon/unit_001cf0b0_obj.h` | `Ys1cfPlayer` | 0xb70 | unit_001cf0b0 |
| YS::OBJ and its subclasses | `src/anon/unit_001d14e0_structs.hpp` | `LmPlayer` | 0xb48 | unit_001d14e0 |
| YS::OBJ and its subclasses | `src/anon/unit_002c53c8_obj.h` | `WmPlayer` | 0xbdc | unit_002c53c8 |
| YS::OBJ and its subclasses | `src/anon/unit_002d4548_structs.hpp` | `MGOPlayer` | 0xc40 | unit_002d4548 |
| YS::OBJ and its subclasses | `src/anon/unit_002cf260_structs.hpp` | `MGObjFields` | 0xb20 | unit_002cf260 |
| YS::OBJ and its subclasses | `src/anon/unit_002d4548_structs.hpp` | `MGOPiglet` | 0xc8c | unit_002d4548 |
| YS::OBJ and its subclasses | `src/anon/unit_002d4548_structs.hpp` | `MGOPo` | 0xb3c | unit_002d4548 |
| YS::OBJ and its subclasses | `src/anon/unit_002da040_structs.hpp` | `HmObj` | 0xb14 | unit_002de3c8_structs.hpp, unit_002da040 |
| YS::OBJ and its subclasses | `src/anon/unit_002da040_structs.hpp` | `HmPod` | 0xb18 | unit_002de3c8_structs.hpp, unit_002da040 |
| YS::OBJ and its subclasses | `src/anon/unit_002da040_structs.hpp` | `HmPo` | 0xbf4 | unit_002de3c8_structs.hpp, unit_002da040 |
| YS::OBJ and its subclasses | `src/anon/unit_002da040_structs.hpp` | `HmGopher` | 0xb60 | unit_002de3c8_structs.hpp, unit_002da040 |
| YS::OBJ and its subclasses | `src/anon/unit_002da040_structs.hpp` | `HmPlayer` | 0xd20 | unit_002de3c8_structs.hpp, unit_002da040 |
| YS::OBJ and its subclasses | `src/anon/unit_002de3c8_structs.hpp` | `MgJumpGimObj` | 0xbf8 | unit_002de3c8 |
| YS::OBJ entry record (object at YS::OBJ+0x08) | `src/anon/unit_00169f98_obj.h` | `U169ObjEntry` | 0x58 | unit_00169f98 |
| YS::OBJ entry record (object at YS::OBJ+0x08) | `src/anon/unit_0016e8f8_structs.hpp` | `YsObjEntry` | 0x60 | unit_0016e8f8 |
| YS::OBJ entry record (object at YS::OBJ+0x08) | `src/anon/unit_00197fe0_obj.h` | `StdObjEntry` | 0x50 | unit_00197fe0 |
| YS::OBJ entry record (object at YS::OBJ+0x08) | `src/anon/unit_0019ba60_obj.h` | `YsObjInfo` | 0x4a | unit_0019ba60 |
| YS::SHEET | `src/anon/unit_00153ea0.h` | `DkGaugeSheet` | 0x254 | unit_00153ea0 |
| YS::SHEET | `src/anon/unit_00185d10_obj.h` | `YsSheet` | 0x490 | unit_00170f58_obj.h, unit_00185d10, unit_0018f140_structs.hpp |
| YS::SHEET | `src/anon/unit_0019fb70_structs.hpp` | `YsSheet` | 0x268 | unit_0019fb70 |
| YS::SHEET | `src/anon/unit_001b2780_obj.h` | `YsU1bSheet` | 0x268 | unit_001b2780, unit_001d7458, unit_0018f140_structs.hpp |
| YS::SHEET | `src/anon/unit_001cf0b0_obj.h` | `Ys1cfSheet` | 0x1b4 | unit_001cf0b0 |
| YS::SHEET | `src/yasui/libys/friend_obj.h` | `YsFriendSheet` | 0x1e0 | friend |
| YS::SHEET | `src/yasui/libys/friend_obj.h` | `YsFriendSheetObj` | 0x260 | friend |
| YS::SHEET | `src/yasui/libys/player_obj.h` | `YsPlayerSheet` | 0x260 | player |
| YS::SHEET | `src/yasui/libys/summon_obj.h` | `YsSumSheet` | 0x8 | summon |
| YS::SHEET | `src/anon/unit_0010f338_structs.hpp` | `FrSheet` | 0x188 | unit_0010f338 |
| YS::MOTION | `src/anon/unit_00171e58_obj.h` | `YsTrapMotion` | 0x18 | unit_00171e58 |
| YS::MOTION | `src/anon/unit_0019fb70_structs.hpp` | `YsMotion` | 0x18 | unit_0019fb70 |
| YS::MOTION | `src/yasui/libys/friend_obj.h` | `YsFriendMotion` | 0x18 | friend |
| YS::MOTION | `src/anon/unit_002eaf38_structs.hpp` | `TsSkateMotion` | 0x24 | unit_002eaf38 |
| YS::MOTION | `src/anon/unit_00180408_structs.hpp` | `YsMotion180` | 0x198 | unit_00180408 |
| YS::MOTION | `src/anon/unit_001cf0b0_obj.h` | `Ys1cfMotion` | 0x198 | unit_001cf0b0 |
| YS::MOTION | `src/yasui/libys/motion_obj.h` | `YsMotion` | 0x14c | unit_001b2780, motion, player |
| YS::PLAYER_COMMAND / YS::FIELD_COMMAND (object at player+0xb44) | `src/anon/unit_0019ba60_obj.h` | `YsObjCommand` | 0x9ec | unit_0019ba60 |
| YS::PLAYER_COMMAND / YS::FIELD_COMMAND (object at player+0xb44) | `src/anon/unit_001bc568_obj.h` | `YsCmdPlayer` | 0xab4 | unit_001bc568 |
| YS::PLAYER_COMMAND / YS::FIELD_COMMAND (object at player+0xb44) | `src/anon/unit_001cf0b0_obj.h` | `Ys1cfCommand` | 0xa40 | unit_001cf0b0 |
| YS::PLAYER_COMMAND / YS::FIELD_COMMAND (object at player+0xb44) | `src/yasui/libys/player_obj.h` | `YsPlayerCommand` | 0xa40 | player |
| YS::PLAYER_COMMAND / YS::FIELD_COMMAND (object at player+0xb44) | `src/anon/unit_00171e58_obj.h` | `YsTrapCommand` | 0xa20 | unit_00171e58 |
| YS::PLAYER_COMMAND / YS::FIELD_COMMAND (object at player+0xb44) | `src/anon/unit_002c53c8_obj.h` | `WmFieldCommand` | 0xa28 | unit_002c53c8 |
| YS::PLAYER_COMMAND / YS::FIELD_COMMAND (object at player+0xb44) | `src/anon/unit_0013a8b8_structs.hpp` | `CmdDrawPlayerCmd` | 0xa28 | unit_0013a8b8 |
| YS::COMMAND_ELEM | `src/anon/unit_0013a8b8_structs.hpp` | `CmdElem` | 0x10 | unit_0013a8b8 |
| YS::COMMAND_ELEM | `src/anon/unit_001b87a0_obj.h` | `U1b87a0CommandElem` | 0x30 | unit_001b87a0 |
| YS::COMMAND_ELEM | `src/anon/unit_001bc568_obj.h` | `YsCmdElem` | 0x1e | unit_001bc568 |
| YS::COMMAND_SLOT | `src/anon/unit_0019ba60_obj.h` | `YsCommandSlot` | 0xc | unit_0019ba60 |
| YS::COMMAND_SLOT | `src/anon/unit_001bc568_obj.h` | `YsCmdSlot` | 0xc | unit_001bc568 |
| YS::TARGET | `src/anon/unit_0010b978_friend.hpp` | `FriendTarget10b978` | 0x14 | unit_0010b978 |
| YS::TARGET | `src/anon/unit_0018f140_structs.hpp` | `YsTarget18f` | 0x14 | unit_0018f140 |
| YS::TARGET | `src/anon/unit_002c53c8_obj.h` | `WmTarget` | 0x14 | unit_002c53c8 |
| YS::TARGET | `src/anon/unit_002c53c8_obj.h` | `WmQuad` | 0x10 | unit_002c53c8 |
| YS::VOICE | `src/anon/unit_00197fe0_obj.h` | `StdObjVoice` | 0x20 | unit_00197fe0 |
| YS::VOICE | `src/anon/unit_001ada38_structs.hpp` | `U1ada38Voice` | 0x1c | unit_001ada38 |
| YS::VOICE | `src/anon/unit_001b2780_obj.h` | `YsLimitVoice` | 0x20 | unit_001b2780, unit_001d7458, unit_0018f140_structs.hpp |
| YS::VOICE | `src/yasui/libys/party_obj.h` | `YsPartyVoice` | 0x20 | mission_obj.h, party, summon_obj.h, player_obj.h, motion_obj.h |
| YS::MISSION_GAUGE | `src/anon/unit_001d7458_mission.hpp` | `YsMissionGauge` | 0x34 | unit_001d7458 |
| YS::MISSION_GAUGE | `src/anon/unit_001b2780_obj.h` | `YsLimitGauge` | 0x30 | unit_001b2780, unit_001d7458, unit_0018f140_structs.hpp |
| YS::MISSION2D | `src/anon/unit_001d14e0_structs.hpp` | `Mission2D` | 0x40 | unit_001d14e0 |
| YS::MISSION2D | `src/anon/unit_00320528_structs.hpp` | `Mission2D320` | 0x2c | unit_00320528 |
| YS::MISSION2D | `src/anon/unit_001d7458_mission.hpp` | `YsMission2dHead` | 0x10 | unit_001d7458 |
| YS::WINDOW_BASE | `src/anon/unit_001abb28_structs.hpp` | `YsWindowBase` | 0xb6c | unit_001abb28 |
| YS::WINDOW_BASE | `src/anon/unit_0031f2f8_structs.hpp` | `WinBaseMembers` | 0xb70 | unit_0031f2f8 |
| YS::WINDOW_BASE | `src/anon/unit_0031e268_structs.hpp` | `Win590` | 0xb68 | unit_0031f2f8_structs.hpp, unit_0031e268 |
| YS::WINDOW_OBJ2D | `src/anon/unit_001abb28_structs.hpp` | `YsWindowObj2d` | 0x1c | unit_001abb28 |
| YS::WINDOW_OBJ2D | `src/anon/unit_0031f2f8_structs.hpp` | `WinObj2d` | 0x1c | unit_0031f2f8 |
| YS::WINDOW_TUTORIAL | `src/anon/unit_001abb28_structs.hpp` | `YsWindowTutorial` | 0x1230 | unit_001abb28 |
| YS::WINDOW_TUTORIAL | `src/anon/unit_0031e268_structs.hpp` | `Win398Inner` | 0x1230 | unit_0031f2f8_structs.hpp, unit_0031e268 |
| YI::SEQUENCE | `src/anon/unit_001abb28_structs.hpp` | `YiSeq` | 0x158 | unit_001abb28 |
| YI::SEQUENCE | `src/anon/unit_0014ecb8_structs.hpp` | `DkSequenceLayout` | 0x158 | unit_003197d0, unit_0014ecb8, unit_0031b9e0_structs.hpp |
| YI::SEQUENCE | `src/anon/unit_0031b9e0_structs.hpp` | `DkSeqElem` | 0x158 | unit_0031b9e0 |
| YI::SEQUENCE | `src/anon/unit_00239988_seq.hpp` | `SeqObj` | 0x150 | unit_0027f2b0_structs.hpp, unit_00239988 |
| YI::SEQUENCE | `src/anon/unit_0028c878_structs.hpp` | `Seq878` | 0x17c | unit_0028c878 |
| dk::Sprite (0x198 bytes) | `src/anon/unit_0014ecb8_structs.hpp` | `DkSpriteLayout` | 0x198 | unit_003197d0, unit_0014ecb8, unit_0031b9e0_structs.hpp |
| dk::Sprite (0x198 bytes) | `src/anon/unit_00153ea0.h` | `DkSprite` | 0x198 | unit_00153ea0 |
| dk::Sprite (0x198 bytes) | `src/anon/unit_0027f2b0_structs.hpp` | `GpSprite` | 0x198 | unit_0027f2b0 |
| dk::Sprite (0x198 bytes) | `src/anon/unit_00288b00_structs.hpp` | `SelectItemSprite` | 0x198 | unit_00288b00 |
| dk::Sprite (0x198 bytes) | `src/anon/unit_0028c878_structs.hpp` | `Spr878` | 0x198 | unit_0028c878 |
| dk::Sprite (0x198 bytes) | `src/anon/unit_0031b9e0_structs.hpp` | `DkSprite198` | 0x198 | unit_0031b9e0 |
| dk::Sprite (0x198 bytes) | `src/anon/unit_003197d0_structs.hpp` | `DkObj408` | 0x198 | unit_003197d0 |
| dk::Sprite (0x198 bytes) | `src/anon/unit_00321728_structs.hpp` | `Elem408_321` | 0x198 | unit_00320528, unit_00321728 |
| dk::Sprite (0x198 bytes) | `src/anon/unit_002c2228_structs.hpp` | `WmLandingSeq` | 0x198 | unit_002c2228 |
| dk::Sprite (0x198 bytes) | `src/anon/unit_0028f1e0.hpp` | `Obj2DData` | 0x198 | unit_0028f1e0 |
| dk::SpriteMessage / text sprite (0x1b4 bytes) | `src/anon/unit_0028f1e0.hpp` | `SpriteMsgData` | 0x1b4 | unit_0028f1e0 |
| dk::SpriteMessage / text sprite (0x1b4 bytes) | `src/anon/unit_0027f2b0_structs.hpp` | `GpTextSprite` | 0x1b4 | unit_0027f2b0 |
| dk::SpriteMessage / text sprite (0x1b4 bytes) | `src/anon/unit_002ca0e0_structs.hpp` | `GLandingItem` | 0x1b4 | unit_002ca0e0 |
| dk::SpriteMessage / text sprite (0x1b4 bytes) | `src/anon/unit_00321728_structs.hpp` | `Elem436_321` | 0x1b4 | unit_00320528, unit_00321728 |
| Tz::LaySeq | `src/anon/unit_00288b00_structs.hpp` | `LaySeqData` | 0x1b0 | unit_00288b00 |
| Tz::LaySeq | `src/anon/unit_002c2228_structs.hpp` | `WmLandingEnt` | 0x1b0 | unit_002c2228 |
| Tz::LightCur | `src/anon/unit_0028c878_structs.hpp` | `LightCur878` | 0x1bc | unit_0028c878 |
| Tz::LightCur | `src/anon/unit_002ca0e0_structs.hpp` | `WMGlandingLightCur` | 0x1bc | unit_002ca0e0 |
| Tz::Layout | `src/anon/unit_0023e5d0_structs.hpp` | `LayoutFull` | 0xa0 | unit_0023e5d0 |
| Tz::Layout | `src/anon/unit_002ca0e0_structs.hpp` | `WMGlandingLayout` | 0xa0 | unit_002ca0e0 |
| dk::COUNTER | `src/anon/unit_0014ecb8_structs.hpp` | `DkCounterLayout` | 0x1824 | unit_003197d0, unit_0014ecb8, unit_0031b9e0_structs.hpp |
| dk::COUNTER | `src/anon/unit_0031b9e0_structs.hpp` | `DkCounter` | 0x1800 | unit_0031b9e0 |
| dk::TIMER | `src/anon/unit_0014ecb8_structs.hpp` | `DkTimerLayout` | 0x19b0 | unit_003197d0, unit_0014ecb8, unit_0031b9e0_structs.hpp |
| dk::TIMER | `src/anon/unit_0031b9e0_structs.hpp` | `DkTimer` | 0x199c | unit_0031b9e0 |
| dk::INFORMATION_WINDOW | `src/anon/unit_0014ecb8_structs.hpp` | `DkInfoWindowLayout` | 0x3e0 | unit_003197d0, unit_0014ecb8, unit_0031b9e0_structs.hpp |
| dk::INFORMATION_WINDOW | `src/anon/unit_0031b9e0_structs.hpp` | `DkInfoWindow` | 0x3c8 | unit_0031b9e0 |
| dk::GET_MUNNY / dk::NEXT_EXP | `src/anon/unit_0014ecb8_structs.hpp` | `DkInfoNumberLayout` | 0xb54 | unit_003197d0, unit_0014ecb8, unit_0031b9e0_structs.hpp |
| dk::GET_MUNNY / dk::NEXT_EXP | `src/anon/unit_0031b9e0_structs.hpp` | `DkNumberPanel` | 0xb30 | unit_0031b9e0 |
| dk::MISSION_GAUGE | `src/anon/unit_0014ecb8_structs.hpp` | `DkMissionGaugeLayout` | 0xb54 | unit_003197d0, unit_0014ecb8, unit_0031b9e0_structs.hpp |
| dk::MISSION_GAUGE | `src/anon/unit_0031b9e0_structs.hpp` | `DkMissionGauge` | 0xb40 | unit_0031b9e0 |
| dk::COMMAND_DRAW | `src/anon/unit_0013a8b8_structs.hpp` | `CmdDrawData` | 0x2b8 | unit_0013a8b8 |
| dk::COMMAND_DRAW | `src/anon/unit_003197d0_structs.hpp` | `DkCommandDraw` | 0x120 | unit_003197d0 |
| dk::COMMAND_ONE | `src/anon/unit_0013a8b8_structs.hpp` | `CmdOneData` | 0x310 | unit_0013a8b8 |
| dk::COMMAND_ONE | `src/anon/unit_003197d0_structs.hpp` | `DkCommandOne` | 0x1b8 | unit_003197d0 |
| dk::LockOn | `src/anon/unit_0013dfb8_structs.hpp` | `LockOnFields` | 0x380 | unit_0013dfb8 |
| dk::LockOn | `src/anon/unit_003197d0_structs.hpp` | `DkLockOn` | 0x1dc | unit_003197d0 |
| dk INFORMATION (0x3cf0 bytes) | `src/anon/unit_003197d0_structs.hpp` | `DkInformation` | 0x3cf0 | unit_003197d0 |
| dk INFORMATION (0x3cf0 bytes) | `src/anon/unit_0031b9e0_structs.hpp` | `DkObj0034a920` | 0x3cf0 | unit_0031b9e0 |
| object torn down by func_0031b3b8 (0x15a0 bytes) | `src/anon/unit_003197d0_structs.hpp` | `DkWidget3b8` | 0x15a0 | unit_003197d0 |
| object torn down by func_0031b3b8 (0x15a0 bytes) | `src/anon/unit_0031b9e0_structs.hpp` | `DkObj0034a848` | 0x15a0 | unit_0031b9e0 |
| 0x350-byte sprite element (dk::FACE size) | `src/anon/unit_00153ea0.h` | `DkFace` | 0x350 | unit_00153ea0 |
| 0x350-byte sprite element (dk::FACE size) | `src/anon/unit_003197d0_structs.hpp` | `DkObj848` | 0x350 | unit_003197d0 |
| 0x350-byte sprite element (dk::FACE size) | `src/anon/unit_0031b9e0_structs.hpp` | `DkElem350` | 0x350 | unit_0031b9e0 |
| 0x350-byte sprite element (dk::FACE size) | `src/anon/unit_00321728_structs.hpp` | `Elem848_321` | 0x350 | unit_00320528, unit_00321728 |
| 0x19c / 0x250-byte elements | `src/anon/unit_003197d0_structs.hpp` | `DkObj412` | 0x19c | unit_003197d0 |
| 0x19c / 0x250-byte elements | `src/anon/unit_0031b9e0_structs.hpp` | `DkElem19c` | 0x19c | unit_0031b9e0 |
| 0x19c / 0x250-byte elements | `src/anon/unit_003197d0_structs.hpp` | `DkObj592` | 0x250 | unit_003197d0 |
| 0x19c / 0x250-byte elements | `src/anon/unit_0031b9e0_structs.hpp` | `DkElem250` | 0x250 | unit_0031b9e0 |
| object with flag word at 0x10c (0x110 bytes) | `src/anon/unit_003197d0_structs.hpp` | `Flags10c` | 0x110 | unit_003197d0 |
| object with flag word at 0x10c (0x110 bytes) | `src/anon/unit_0031e268_structs.hpp` | `Flags10cObj` | 0x110 | unit_0031f2f8_structs.hpp, unit_0031e268 |
| big_obj_dtor object, vtable D_0034e8b8 family (0xb0c bytes) | `src/anon/unit_0031e268_structs.hpp` | `SeOwner` | 0xb0c | unit_0031f2f8_structs.hpp, unit_0031e268 |
| big_obj_dtor object, vtable D_0034e8b8 family (0xb0c bytes) | `src/anon/unit_00320528_structs.hpp` | `Obj34e8b8_320` | 0xb0c | unit_00320528 |
| dk::OctDrawFile | `src/anon/unit_00145600_obj.hpp` | `OctDrawFile` | 0x5378 | unit_00145600 |
| dk::OctDrawFile | `src/anon/unit_00147140_structs.hpp` | `OctDrawFile` | 0x5380 | unit_00147140 |
| dk::OctDrawFile draw object | `src/anon/unit_00145600_obj.hpp` | `OdfNode` | 0x120 | unit_00145600 |
| dk::OctDrawFile draw object | `src/anon/unit_00147140_structs.hpp` | `OctDrawObj` | 0x128 | unit_00147140 |
| dk::Obj2D data | `src/anon/unit_001391c8_structs.hpp` | `Obj2DData` | 0x18 | unit_001391c8 |
| dk::Obj2D data | `src/anon/unit_0028f1e0.hpp` | `Obj2DData` | 0x198 | unit_0028f1e0 |
| kn::FriendPersonality parameter block | `src/anon/unit_00113628_structs.hpp` | `FpParam` | 0xb0 | unit_00113628, unit_00113fb0_structs.hpp |
| kn::FriendPersonality parameter block | `src/anon/unit_00113fb0_structs.hpp` | `FpTuning` | 0x8c | unit_00113fb0 |
| Ti::MGJump | `src/anon/unit_002da040_structs.hpp` | `MgJump` | 0x8078 | unit_002de3c8_structs.hpp, unit_002da040 |
| Ti::MGJump | `src/anon/unit_002de3c8_structs.hpp` | `MgJumpObj` | 0x8078 | unit_002de3c8 |
| Ti::MGJump settings (func_002dc7c8) | `src/anon/unit_002da040_structs.hpp` | `MgJumpCfg` | 0xb8 | unit_002de3c8_structs.hpp, unit_002da040 |
| Ti::MGJump settings (func_002dc7c8) | `src/anon/unit_002de3c8_structs.hpp` | `MgJumpConfig` | 0x108 | unit_002de3c8 |
| Ti::MGJump settings (func_002dc7c8) | `src/anon/unit_002d4548_structs.hpp` | `MGOConfig` | 0x108 | unit_002d4548 |
| ppp part manager / state at D_01d9e6e0 | `src/anon/unit_001e0cb8_obj.h` | `PppPartMng` | 0x150 | unit_001e0cb8 |
| ppp part manager / state at D_01d9e6e0 | `src/anon/unit_001e8ac8_ppp.h` | `PppMng8ac8` | 0x150 | unit_001e8ac8, unit_001ec098 |
| ppp part manager / state at D_01d9e6e0 | `src/anon/unit_001fa1b8_ppp.h` | `PppMgr` | 0xb0 | unit_001fa1b8 |
| ppp part manager / state at D_01d9e6e0 | `src/anon/unit_001fb350_obj.h` | `PppState` | 0xb0 | unit_001e8ac8_ppp.h, unit_001fb350 |
| ppp particle object (0xa4 bytes) | `src/anon/unit_001e8ac8_ppp.h` | `PppPObj8ac8` | 0xa4 | unit_001e8ac8, unit_001ec098 |
| ppp particle object (0xa4 bytes) | `src/anon/unit_001fb350_obj.h` | `PppObj` | 0xa4 | unit_001e8ac8_ppp.h, unit_001fb350 |
| global object D_00347f80 (0x18 bytes) | `src/anon/unit_0031b9e0_structs.hpp` | `Sys00347f80` | 0x18 | unit_0031b9e0 |
| global object D_00347f80 (0x18 bytes) | `src/anon/unit_00321728_structs.hpp` | `HeapRoot321` | 0x18 | unit_00320528, unit_00321728 |
| global object D_00347f80 (0x18 bytes) | `src/anon/unit_002ca0e0_structs.hpp` | `U2ca0e0Root` | 0x18 | unit_002ca0e0 |
| BAR archive entry | `src/yasui/libys/areadata.h` | `BarEntry` | 0x10 | areadata |
| BAR archive entry | `src/yasui/libys/motion_obj.h` | `YsBarEntry` | 0x10 | unit_001b2780, motion, player |
| BAR archive entry | `src/anon/unit_00197fe0_obj.h` | `StdBarEntry` | 0xc | unit_00197fe0 |
| BAR archive entry | `src/anon/unit_00288b00_structs.hpp` | `BarEntry` | 0xc | unit_00288b00 |
| BAR archive entry | `src/anon/unit_003197d0_structs.hpp` | `BarEntryView` | 0xc | unit_003197d0 |
| task made by func_00102c18 / TASK_MANAGER__create_thread | `src/global/task.h` | `TASK` | 0x48 | unit_001022c0 |
| task made by func_00102c18 / TASK_MANAGER__create_thread | `src/anon/unit_001ada38_structs.hpp` | `YsGameOverTask` | 0x34 | unit_001ada38 |
| task made by func_00102c18 / TASK_MANAGER__create_thread | `src/anon/unit_001b2780_obj.h` | `YsU1bTask` | 0x34 | unit_001b2780, unit_001d7458, unit_0018f140_structs.hpp |
| task made by func_00102c18 / TASK_MANAGER__create_thread | `src/anon/unit_001b87a0_obj.h` | `U1b87a0Task` | 0x34 | unit_001b87a0 |
| task made by func_00102c18 / TASK_MANAGER__create_thread | `src/anon/unit_0022d358_structs.hpp` | `EvObjTask` | 0x34 | unit_0022d358, unit_00224780_structs.hpp |
| task made by func_00102c18 / TASK_MANAGER__create_thread | `src/sasa/event_layout.hpp` | `EvTask` | 0x34 | event_layout |
| task made by func_00102c18 / TASK_MANAGER__create_thread | `src/anon/unit_002ecdb0_structs.hpp` | `Task2edb38` | 0x34 | unit_002ecdb0 |
| task made by func_00102c18 / TASK_MANAGER__create_thread | `src/yasui/libys/summon_obj.h` | `YsSumTask` | 0x34 | summon |
| sa::EVENT command records | `src/anon/unit_0022d358_structs.hpp` | `EvCmd` | 0xc | unit_0022d358, unit_00224780_structs.hpp |
| sa::EVENT command records | `src/anon/unit_0022d358_structs.hpp` | `EvCmdU` | 0xa | unit_0022d358, unit_00224780_structs.hpp |
| sa::EVENT command records | `src/anon/unit_0022d358_structs.hpp` | `EvCmdB` | 0xc | unit_0022d358, unit_00224780_structs.hpp |
| sa::EVENT command records | `src/sasa/event_layout.hpp` | `EvCmdH` | 0xc | event_layout |
| sa::EVENT command records | `src/sasa/event_layout.hpp` | `EvCmdUH` | 0xc | event_layout |
| sa::EVENT command records | `src/sasa/event_layout.hpp` | `EvCmdB` | 0x12 | event_layout |
| script trap object reference | `src/anon/unit_00171e58_obj.h` | `YsTrapRef` | 0x8 | unit_00171e58 |
| script trap object reference | `src/anon/unit_0018f140_structs.hpp` | `YsTrapRef` | 0x8 | unit_0018f140 |

### 1b. Every struct header (one row per header)

"Class named in header" is the class the header comment names. "Used by" is every file that includes the header.

| Header | Class named in header | Structs (size) | Used by |
|---|---|---|---|
| `src/anon/treasure_info_obj.hpp` | dk::TREASURE_ | TreasureSpriteBase (0x198), TreasureSubImage (0x20), TreasureObj (0x520), TreasurePrizeEntry (0x1dc), TreasureInfoMgr (0x4790) | unit_001374c8 |
| `src/anon/unit_001085a8_structs.hpp` | kn::VU1DrawContext Vif1::setGsRegisterPacket | KnVU1DrawContext (0x38), GsAdPair (0x10), KnPartsColorEntry (0x8), KnDrawParam (0x38) | unit_001085a8 |
| `src/anon/unit_0010b978_friend.hpp` | YS::TARGET kn::Friend | FriendTarget10b978 (0x14), FriendObj10b978 (0xc6c) | unit_0010b978 |
| `src/anon/unit_0010f338_structs.hpp` | kn::Friend | FrKind (0x8), FrSheet (0x188), FrActRange (0x3c), FrRelPos (0x30), FrObj (0xcf4) | unit_0010f338 |
| `src/anon/unit_00113628_structs.hpp` | kn::FriendPersonality | FpParam (0xb0), FpFriend (0xa08), FpData (0x14) | unit_00113628, unit_00113fb0_structs.hpp |
| `src/anon/unit_00113fb0_structs.hpp` | kn::FriendPersonality | FpMoveRange (0x8), FpTuning (0x8c), AbilityItemEntry (0x10), FrSaveRam (0x20) | unit_00113fb0 |
| `src/anon/unit_0011c128_structs.hpp` | kn::ModelObj kn::Model kn::IKAdjust | KnModelObj (0x128), KnDataNode (0x10), KnModel (0x10), KnIKAdjust (0x20) | unit_0011c128 |
| `src/anon/unit_00131418_structs.hpp` | - | U131418_VObj (0x4), U131418_Chunk (0x8), U131418_AnimationWork (0x24), U131418_TEXAnmWork (0x280), U131418_TexAnmData (0x28), U131418_UVScrollWork (0x2c), U131418_Vif1PacketBuffer (0x24), U131418_DmaTag (0x10), U131418_GsReg (0x10), U131418_MotionRawData (0x30), U131418_MotionRAW (0x8) | unit_00131418 |
| `src/anon/unit_001391c8_structs.hpp` | dk::Obj2D | Obj2DData (0x18), Obj2DList (0x8), Obj2DManager (0x70), Obj2DTask (0x34) | unit_001391c8 |
| `src/anon/unit_0013a8b8_structs.hpp` | dk::COMMAND_DRAW | CmdDrawPlayerCmd (0xa28), CmdDrawSprite (0x198), CmdDrawData (0x2b8), CmdOneData (0x310), CmdOnePool (0x6ed4), CmdSpritePool (0x3384), GaugeSlots (0x18), CmdMenuEntry (0xc), CmdMenu (0x70), CmdElem (0x10) | unit_0013a8b8 |
| `src/anon/unit_0013dfb8_structs.hpp` | dk::Ft4Base | Ft4Fields (0x120), CircleMaskFields (0x248), LockOnFields (0x380), LockOnPoolFields (0x1fa8), LockOnImageFields (0x10) | unit_0013dfb8 |
| `src/anon/unit_0013fca8_structs.hpp` | dk::ObjCamera | ObjCamTarget (0x118), ObjCamData (0xe4), ObjCamInput (0x40) | unit_0013fca8 |
| `src/anon/unit_00145600_obj.hpp` | dk::OctDrawFile | OdfNode (0x120), OdfSlot (0x30), OdfDrawEntry (0x8), OctDrawFile (0x5378) | unit_00145600 |
| `src/anon/unit_00147140_structs.hpp` | dk::OctDrawFile | OctDrawObj (0x128), OctDrawGroup (0x8), OctDrawFile (0x5380), DkScreenOffset (0x18) | unit_00147140 |
| `src/anon/unit_0014ecb8_structs.hpp` | YI::SEQUENCE | DkSequenceLayout (0x158), DkSpriteLayout (0x198), DkSpriteExLayout (0x1c4), DkInfoBaseLayout (0x30), DkTimerLayout (0x19b0), DkCounterLayout (0x1824), DkInfoWindowLayout (0x3e0), DkMissionGaugeLayout (0xb54), DkInfoNumberLayout (0xb54) | unit_003197d0, unit_0014ecb8, unit_0031b9e0_structs.hpp |
| `src/anon/unit_00153ea0.h` | YS::SHEET | DkGaugeSheet (0x254), DkGaugeOwner (0x58c), DkSprite (0x198), DkFace (0x350), DkGaugeEnemy (0x3ce4), DkGaugeParty (0x390), DkGaugeFriend (0x15a4), DkGaugePlayer (0x3cfc), DkGaugeTask (0x8) | unit_00153ea0 |
| `src/anon/unit_00169f98_obj.h` | YS::OBJ | U169ObjEntry (0x58), U169UnitData (0x34), U169ObjCtl (0xc), U169Obj (0xad0) | unit_00169f98 |
| `src/anon/unit_0016c770_vm.hpp` | YS::VM | YsVm (0x40), YsVmList (0x8), YsVmOwner (0x48c), YsRefBlock (0x14), YsHeapVt (0x8), YsHeap (0x4) | unit_0016c770 |
| `src/anon/unit_0016e8f8_structs.hpp` | YS::CACHE_BUFF | YsCacheHeader (0x40), YsObjEntry (0x60) | unit_0016e8f8 |
| `src/anon/unit_00170f58_obj.h` | - | U170Sub8 (0x54), U170Obj (0xb90) | unit_00170f58 |
| `src/anon/unit_00171e58_obj.h` | YS::OBJ | YsTrapCtl (0xc), YsTrapSub818Rec (0x4), YsTrapSub818 (0xc), YsTrapCommand (0xa20), YsTrapMotion (0x18), YsTrapObj (0xb48), YsTrapRef (0x8), YsTrapUnk174b48 (0x28), YsTrapUnk175130 (0x250), YsTrapBeltTask (0x14) | unit_00171e58 |
| `src/anon/unit_0017c400_obj.h` | YS::OBJ | YsObj17c400 (0x7fc) | unit_0017c400 |
| `src/anon/unit_00180408_structs.hpp` | YS::MOTION | YsMotionSe (0x8), YsMotion180 (0x198), YsMotionOwner180 (0x2d8) | unit_00180408 |
| `src/anon/unit_00183088_obj.h` | YS::OBJ YS::WEAPON | YsMoveCtl (0xc), YsMoveObj (0xa08) | unit_00183088 |
| `src/anon/unit_00185d10_obj.h` | YS::BTLOBJ YS::ACT | YsBtlCtl (0xc), YsBtlObj (0xb44), YsActEnt (0x8), YsAct (0xa0), YsSheetSub12c (0x20), YsSheet (0x490) | unit_00170f58_obj.h, unit_00185d10, unit_0018f140_structs.hpp |
| `src/anon/unit_0018f140_structs.hpp` | - | YsTrapRef (0x8), YsBtlObjAf4 (0xaf8), YsTarget18f (0x14), YsObj18f4a0Sub (0x10), YsObj18f4a0 (0x2c), YsAttackPos18f (0xc), YsAttackSub18f (0x5), YsAttack18f (0x114), YsObj190038 (0x30) | unit_0018f140 |
| `src/anon/unit_00197fe0_obj.h` | YS::STDOBJ | StdObjEntry (0x50), StdBarEntry (0xc), StdObjOcc (0x10), StdObjRes (0x18), StdObjVoice (0x20), StdObjSe (0xc), StdObj (0xafc), StdGlobal34e948 (0xb48) | unit_00197fe0 |
| `src/anon/unit_00199688_structs.hpp` | YS::UNIT_GROUP | UgDefEntry (0x40), UgDef (0x6c), UnitGroup (0x34), UgBtlObj (0xaac) | unit_00199688 |
| `src/anon/unit_0019ba60_obj.h` | YS::OBJ YS::LOCKON YS::RC_SEARCHER | YsObjInfo (0x4a), YsObjCtl (0xc), YsObjCommand (0x9ec), YsObjSub130 (0x6c), YsObj (0xb4c), YsLockon (0x30), YsRcOwner (0x4), YsRcSearcher (0x54), YsCommandSlot (0xc), YsRecom (0x30) | unit_0019ba60 |
| `src/anon/unit_0019fb70_structs.hpp` | YS::SHEET YS::BTLOBJ | YsSheetOwner (0xb54), YsSheet (0x268), YsParam (0x90), YsObjAction (0x8), YsMotion (0x18), YsObj (0x158), YsAttackParam (0x30), YsAttackTable (0x38), YsSheetPool (0x9b04) | unit_0019fb70 |
| `src/anon/unit_001abb28_structs.hpp` | YI::SEQUENCE | YiSeq (0x158), YsCursor (0x16c), YsTurnPage (0x2c8), YsWinTail (0x15c), YsWinTutorialPart (0x164), YsMessageDraw (0x50), YsWord (0x4), YsWindow (0x84), YsWindowBase (0xb6c), YsWindowTutorial (0x1230), YsWindowObj2d (0x1c), YsPadState (0x10) | unit_001abb28 |
| `src/anon/unit_001ada38_structs.hpp` | - | YsGameOverSub (0x1c), YsGameOverTask (0x34), YsGameOver (0x50), U1ada38IdxEntry (0x10), U1ada38CdFile (0xc), U1ada38VoiceWait (0x8), U1ada38Voice (0x1c), U1ada38Param (0xe0), U1ada38ObjSub670 (0x10c), U1ada38Obj (0xb54) | unit_001ada38 |
| `src/anon/unit_001b2780_obj.h` | YS::LIMIT YS::OBJ | YsU1bObj (0xb50), YsU1bSheet (0x268), YsU1bTask (0x34), YsLimitData (0x2c), YsLimitPax (0x1c), YsLimitCount (0x40), YsLimitGauge (0x30), YsLimitVoice (0x20), YsLimit (0xd8), YsChangeIn (0xc), YsChangeForm (0x20), YsOccEntry (0x90) | unit_001b2780, unit_001d7458, unit_0018f140_structs.hpp |
| `src/anon/unit_001b87a0_obj.h` | YS::OBJ | U1b87a0Obj (0xb74), U1b87a0WorldFlag (0x10), U1b87a0ItemEntry (0x12), U1b87a0CommandElem (0x30), U1b87a0Task (0x34), U1b87a0Rec8fd8 (0x7), U1b87a0Rec90a8 (0x28) | unit_001b87a0 |
| `src/anon/unit_001bc568_obj.h` | YS::COMMAND_MENU YS::PLAYER_COMMAND | YsCmdObjSub (0xc), YsCmdObj (0xb54), YsCmdElem (0x1e), YsCmdSlot (0xc), YsCmdMenu (0x74), YsCmdPad (0x10), YsCmdOverride (0x24), YsCmdPlayer (0xab4), YsPrizeBox (0x9f0) | unit_001bc568 |
| `src/anon/unit_001c0638_structs.hpp` | YS::OBJ YsObjU1c0::field_c | YsObjU1c0Info (0xc), YsObjU1c0Node (0xf0), YsObjU1c0List (0x8), YsMassEffectElemU1c0 (0x28), YsMassEffectU1c0 (0x38), YsObjU1c0 (0xac0), SysTableU1c0 (0xc) | unit_001c0638 |
| `src/anon/unit_001ce6e8_structs.hpp` | - | YsObjParam (0x30), YsObj (0xb78), LightCycle (0x3c) | unit_001ce6e8 |
| `src/anon/unit_001cf0b0_obj.h` | YS::NMPLAYER YS::MICKEY YS::SORA YS::SHEET | Ys1cfSheet (0x1b4), Ys1cfCommand (0xa40), Ys1cfMotion (0x198), Ys1cfPlayer (0xb70), Ys1cfNmPlayer (0xba8), Ys1cfWord (0x4), Ys1cfMickey (0xb98), Ys1cfSora (0xb74), Ys1cfMsg (0x1e), Ys1cfPause (0x1c) | unit_001cf0b0 |
| `src/anon/unit_001d14e0_structs.hpp` | YS::MISSION2D | Mission2D (0x40), LmPlayerW5 (0x14), LmPlayer (0xb48), KnLimitParam (0x30), KnLimitObj (0x130), InfoWinUser (0x2c), SearchTable (0xc) | unit_001d14e0 |
| `src/anon/unit_001d35e0.hpp` | - | ATTRACT_VEC (0x10), ATTRACT (0x34) | attractlist, unit_001d35e0 |
| `src/anon/unit_001d7458_mission.hpp` | YS::MISSION | YsMissionPartFlags (0x4), YsMissionTimer (0x2c), YsMissionCount (0x38), YsMissionGauge (0x34), YsMissionWatch (0x34), YsMissionCombo (0x40), YsMission2dHead (0x10), YsMissionParts (0x2cc), YsMissionPartParam (0x14), YsStopEntry (0x8), YsStopData (0x24), YsStopKind (0x4), YsStopKindTable (0xc), YsColosseumRecord (0x1c), YsEnemyBaseGroup (0x81c) | unit_001d7458 |
| `src/anon/unit_001dbfd8_obj.h` | ryj::EFFECT ryj::EFFECT_DATA | RyjEffectObj (0x38), RyjEffectDataEntry (0x20), RyjEffectDataHdr (0x30) | unit_001dbfd8 |
| `src/anon/unit_001e0cb8_obj.h` | ryj::LAST_XEMNUS_LASER RyjXLaserMng::slots RyjLaser::slot | RyjLaserSlot (0x40), RyjLaser (0x30), RyjXLaserPart (0x10), RyjXLaserMng (0xe10), PppPartMng (0x150), PppHeapBlk (0x10), PppHeap (0x10), PppDecTimer (0x10), PppImageHdr (0x20), PppRec3e48 (0x18), PppRecHdr (0x10), PppRec4028 (0xc), PppPdtHdr (0x14), PppPdtNode (0x28), PppHandler (0x14), PppPartDataHdr (0x8), PppGlobal1d9eab4 (0x8) | unit_001e0cb8 |
| `src/anon/unit_001e8ac8_ppp.h` | PppMng8ac8::emit | PppEmit8ac8 (0x10), PppMng8ac8 (0x150), PppPObj8ac8 (0xa4), PppPrmCreate8ac8 (0x14), PppPrmHdr8ac8 (0x8), PppWorkVtMime8ac8 (0x10), PppPrmVtx8ac8 (0x10), PppSet8ac8 (0x24) | unit_001e8ac8, unit_001ec098 |
| `src/anon/unit_001fa1b8_ppp.h` | - | PppPrgCtx (0x10), PppMgr (0xb0), PppWork1fa5f8 (0x10), PppPObj (0x10), PppPrmHdr (0x4), PppPrmLnsLp (0x10), PppWorkLnsLp (0xac), PppPrmLnsShp (0x18), PppWorkLnsShp (0xc), PppWorkLnsShp2 (0x10), PppShpHdr (0x14), PppDataHdr (0x18), PppMtxBlk (0x4c) | unit_001fa1b8 |
| `src/anon/unit_001fb350_obj.h` | PppCmd::offs | PppObj (0xa4), PppCmd (0x10), PppIn (0x10), PppState (0xb0), KeLnsWork (0x30), KeLnsClmWork (0x4c), KeLnsLpWork (0xc4), Work_fbd60 (0x8), Work_fbf70 (0xc), Work_fc158 (0x8), Work_fc530 (0x14), Work_fc598 (0x10), Work_fc658 (0x8c) | unit_001e8ac8_ppp.h, unit_001fb350 |
| `src/anon/unit_0021e988_lns.h` | - | KeLnsObj (0xb0), KeLnsHead (0xc), PppRotAngles (0xc), KeShpHdr (0x14), KeShpState (0x4), FlagNode (0x40), FlagNodeOwner (0x1c) | unit_0021e988 |
| `src/anon/unit_00224780_structs.hpp` | sa::EVENT | ReadWk (0x54), HeapBlk (0x10), HeapDesc (0xc), EvCmdName (0x20), IdxEntry (0x28) | unit_00224780 |
| `src/anon/unit_0022d358_structs.hpp` | sa::EVENT | EvCmd (0xc), EvCmdU (0xa), EvCmdB (0xc), EvCmdPosi (0x28), EvCmdScale (0x14), EvEntryWork (0x28), EvActor (0x9ac), EvObjTask (0x34) | unit_0022d358, unit_00224780_structs.hpp |
| `src/anon/unit_00236180_image.hpp` | YI::IMAGE YI::IMAGE_FREEZE | YiImageRaw (0x1a0), YiImageFreezeRaw (0x18) | unit_00236180 |
| `src/anon/unit_00237068_structs.hpp` | YI::SPRITE | YiSprGroupEnt (0x14), YiSprGroupIdx (0x4), YiSprite (0xa0) | unit_00237068 |
| `src/anon/unit_00239988_seq.hpp` | YI::SEQUENCE | SeqKey (0x90), SeqRange (0x24), SeqFlagBits (0x4), SeqObj (0x150) | unit_0027f2b0_structs.hpp, unit_00239988 |
| `src/anon/unit_0023e5d0_structs.hpp` | Tz::MenuObj Tz::Layout | MenuObjSlot (0x140), MenuObjLayout (0x14e4), LayoutFull (0xa0) | unit_0023e5d0 |
| `src/anon/unit_0027f2b0_structs.hpp` | Tz::PartyInfo | GpBase (0x18), GpSprite (0x198), GpTextSprite (0x1b4), GpAdvice (0x520), PartyEntry (0x14), PartyInfoData (0x58) | unit_0027f2b0 |
| `src/anon/unit_00288b00_structs.hpp` | Tz::Select Tz::LaySeq Tz::LaySeqMess | SelectSeqEntry (0x8), SelectItemSprite (0x198), SelectData (0x38), LaySeqData (0x1b0), LaySeqMessData (0x1cc), LayoutData4c (0x50), LayFileData (0x24), BarEntry (0xc), VCallObj (0x4) | unit_00288b00 |
| `src/anon/unit_0028c878_structs.hpp` | YI::SEQUENCE | Seq878 (0x17c), Spr878 (0x198), LightCur878 (0x1bc), MultiSeq878 (0x3c), SprInfo878 (0x50) | unit_0028c878 |
| `src/anon/unit_0028f1e0.hpp` | dk::Obj2D YI::SEQUENCE | Obj2DData (0x198), SpriteMsgData (0x1b4), SelHistEntry (0x374), ItemStatData (0x2b20) | unit_0028f1e0 |
| `src/anon/unit_002a99c8_structs.hpp` | Tz::JmNewInfo | JmSram (0x968), JmDataHdr (0x10), TreasureEnt (0xa) | unit_002a99c8 |
| `src/anon/unit_002bebd0_structs.hpp` | worldmap::MessageWidget | WmMsgBox (0x74), WmMessageWidget (0x2c), WmRootWindow (0xa0), WmActionShip (0x144), WmSymbol (0xafc), WmLayerObj (0x30), WmSys (0xb44) | unit_002bebd0 |
| `src/anon/unit_002c2228_structs.hpp` | dk::WM_LANDING worldmap::Key Tz::L | WmLandingLyt (0x4c), WmLandingEnt (0x1b0), WmLandingImg (0x1c0), WmLandingSeq (0x198), WmLanding (0x3704), WmKeyPair (0x4), WmKey (0x10) | unit_002c2228 |
| `src/anon/unit_002c53c8_obj.h` | worldmap::Player | WmExitTask (0x8), WmObj (0xa00), WmQuad (0x10), WmTarget (0x14), WmTargetSrc (0x18), WmCmdSlot (0x30), WmFieldCommand (0xa28), WmPlayer (0xbdc) | unit_002c53c8 |
| `src/anon/unit_002ca0e0_structs.hpp` | dk::WM_GLANDING Tz::Layout | WMGlandingLayout (0xa0), WMGlandingLightCur (0x1bc), WMGlanding (0x28c), GLandingItem (0x1b4), U2ca0e0Heap (0x4), U2ca0e0Root (0x18) | unit_002ca0e0 |
| `src/anon/unit_002cf260_structs.hpp` | Ti::MGObj | MGObjFields (0xb20) | unit_002cf260 |
| `src/anon/unit_002d4548_structs.hpp` | Ti::MGOarashi | MGOPlayerInfo (0x8), MGOPlayer (0xc40), MGOPiglet (0xc8c), MGOPo (0xb3c), MGOConfig (0x108), MGOAnyObj (0xaf4) | unit_002d4548 |
| `src/anon/unit_002da040_structs.hpp` | HmObj::entry | HmEntry (0x24), HmObj (0xb14), HmPod (0xb18), HmPo (0xbf4), HmGopher (0xb60), HmPlayer (0xd20), MgJumpCfg (0xb8), MgJump (0x8078) | unit_002de3c8_structs.hpp, unit_002da040 |
| `src/anon/unit_002de3c8_structs.hpp` | Ti::MGJump | MgJumpConfig (0x108), MgJumpObj (0x8078), MgALEscape (0x7c), ActPoJump (0x58), MgJumpGimObj (0xbf8) | unit_002de3c8 |
| `src/anon/unit_002eaf38_structs.hpp` | YS::OBJ | TsSkateAction (0x8), TsSkateMotion (0x24), TsSkateObj (0xb50) | unit_002eaf38 |
| `src/anon/unit_002ecdb0_structs.hpp` | - | MenuWidgetList (0x8), MenuWidget (0x24), ActObj2ecdb0 (0x130), Effect2ed508 (0x7c), MenuMode (0x20), EffectSrc2ed508 (0x9f8), Task2edb38 (0x34), Obj2edca0 (0x574), Obj2eda10 (0x4) | unit_002ecdb0 |
| `src/anon/unit_003197d0_structs.hpp` | - | DkObj408 (0x198), DkObj412 (0x19c), DkObj848 (0x350), DkObj592 (0x250), DkObj336 (0x150), DkWidgetHead (0x394), DkInformation (0x3cf0), DkWidget3b8 (0x15a0), DkWidget4f0 (0x3cc0), Clear319930 (0xd0), Clear3199d0 (0x244), Flags10c (0x110), DkObj448 (0x1c0), DkTreasureInfo (0x39c), DkAllocHolder (0x18), DkVtObj (0x4), DkCommandDraw (0x120), DkVt592 (0x144), DkLockOn (0x1dc), DkCommandOne (0x1b8), BarEntryView (0xc), DkFwdObj (0x8), DkVtSlots (0x10), DkWordPair (0x8), DkWord10 (0x14), YsVoiceOwner (0x9c0) | unit_003197d0 |
| `src/anon/unit_0031b9e0_structs.hpp` | - | F112 (0x4), F116 (0x4), Obj0031b9e0 (0x84), Obj0031e158 (0x124), Allocator00347f80Vt (0x8), Allocator00347f80 (0x4), Sys00347f80 (0x18), DkSprite198 (0x198), DkPanelBase0 (0x30), DkPanelBase30 (0x20), DkPanelHead (0x1f0), DkCounter (0x1800), DkMissionGauge (0xb40), DkTimer (0x199c), DkSeqElem (0x158), DkNumberPanel (0xb30), DkInfoWindow (0x3c8), DkElem350 (0x350), DkElem19c (0x19c), DkElem250 (0x250), DkObj0034a920 (0x3cf0), DkSprite0034a440 (0x200), DkObj0034a848 (0x15a0) | unit_0031b9e0 |
| `src/anon/unit_0031e268_structs.hpp` | - | SeNode12 (0xc), SeOwner (0xb0c), ListHead (0x8), LinkNode28 (0x2c), LinkNode3c (0x40), LinkNodeC0 (0xc4), Flags10cObj (0x110), Word_a00Obj (0xa04), Win590 (0xb68), VtWord (0x4), S32Word (0x4), U32Word (0x4), TutorialWidgetObj (0x28), Win398Inner (0x1230), Obj398 (0x1280) | unit_0031f2f8_structs.hpp, unit_0031e268 |
| `src/anon/unit_0031f2f8_structs.hpp` | YS::WINDOW_OBJ2D | WinObj2d (0x1c), Word70Obj (0x74), WinBaseMembers (0xb70) | unit_0031f2f8 |
| `src/anon/unit_00320528_structs.hpp` | YS::MISSION2D | Mission2D320 (0x2c), Mission38_320 (0x38), Mission34_320 (0x34), MissionObj320 (0x2e8), Obj34e8b8_320 (0xb0c), Ent8_320 (0x8), Table8_320 (0x10), Half320 (0x2), VObjP320 (0x4) | unit_00320528 |
| `src/anon/unit_00321728_structs.hpp` | - | VObj321 (0x4), VObjVt321 (0x18), AllocVt321 (0x8), HeapRoot321 (0x18), Node12_321 (0xc), Obj3503e0 (0x9f4), Elem436_321 (0x1b4), Elem408_321 (0x198), MusicalBase321 (0x1b8), Musical35e1b8_321 (0xa28), Musical35e238_321 (0x13f8), Countdown321 (0x1d0), List321 (0x8), Elem848_321 (0x350) | unit_00320528, unit_00321728 |
| `src/global/task.h` | - | TASK_CO (0x104), TASK (0x48), TASK_MANAGER (0x120) | unit_001022c0 |
| `src/harata/libdk/bgobj_data.h` | dk::BgObj | BgObjData (0x2d8) | bgobj |
| `src/naka/libkn/memoryallocator.hpp` | kn::MemoryAllocator | MemBlock (0x10), MemoryAllocatorVtbl (0x1c), MemoryAllocator (0x24) | memoryallocator |
| `src/sasa/event_layout.hpp` | sa::EVENT EVENT::checkStart | EvCmdH (0xc), EvCmdUH (0xc), EvCmdB (0x12), EvCmdShake (0x10), EvVObj (0x4), EvTask (0x34) | event_layout |
| `src/yasui/libys/areadata.h` | - | BarEntry (0x10), AreaChunk (0x4), AreaCodeHead (0x4), AreaUnitSetCode (0x8), AreaUnitSubCode (0x8) | areadata |
| `src/yasui/libys/friend_obj.h` | YS::FRIEND YS::PARTY | YsFriendSub (0xc), YsFriendRec (0x1c), YsFriendInfo (0x60), YsFriendCfg (0x16c), YsFriendEntry (0x4e), YsFriendSheet (0x1e0), YsFriendMotion (0x18), YsFriendSheetObj (0x260), YsFriendObj (0xb50) | friend |
| `src/yasui/libys/mission_obj.h` | YS::MISSION | YsMissionInfo (0x1c), YsMissionSub (0x1c), YsMission (0x534) | unit_001d7458_mission.hpp, mission |
| `src/yasui/libys/motion_obj.h` | YS::MOTION YsPartyObj::motion_140 | YsMotionReq (0x14), YsBarEntry (0x10), YsMotionList (0x8), YsMotion (0x14c) | unit_001b2780, motion, player |
| `src/yasui/libys/npc_obj.h` | YS::NPC | YsNpcVObj (0x4), YsNpcRtnAction (0x60), YsNpcFade (0x8), YsNpc (0xb34) | npc |
| `src/yasui/libys/party_obj.h` | YS::PARTY | YsPartyVoice (0x20), YsPartyObj (0xb44) | mission_obj.h, party, summon_obj.h, player_obj.h, motion_obj.h |
| `src/yasui/libys/player_obj.h` | YS::PLAYER YS::PARTY | YsPlayerC (0xc), YsPlayerSheet (0x260), YsPlayerCommand (0xa40), YsPlayerObj (0xb68) | player |
| `src/yasui/libys/summon_obj.h` | - | YsSumObj (0xd00), YsSumSheet (0x8), YsSumParam (0x8c), YsSumEntry (0x10), YsSumTask (0x34), YsSumGlobal (0x3528) | summon |
| `src/yasui/libys/unit_data_path.hpp` | - | (no structs) | path.hpp |

## 2. Field-by-field comparison

For each class, rows are byte offsets where **two or more** views name a field (padding is skipped). "Status" says whether the views agree:

- `same` : one name, one type kind.
- `names differ` : same type kind, different names.
- `TYPE DIFFERS` : different type kinds (float vs integer, pointer vs integer, struct vs scalar, or different widths). Merging these can change the machine code (for example `lw` vs `lwc1`, `lb` vs `lbu`, or pointer scaling), so they need care.
- `sign differs` : same width, signed in one view and unsigned in another (changes `lb`/`lbu`, `lh`/`lhu`, `slt`/`sltu`).

"Proposed name" is the clearest name already in use (a name that says what the field is beats `field_XXX`; ties go to the name used by most views; trailing `_<hex offset>` is dropped).

### YS::OBJ and its subclasses

All views of a YS::OBJ-based object (YS::OBJ itself and BTLOBJ, STDOBJ, PRIZEBOX, PARTY, FRIEND, PLAYER, NPC, worldmap and Ti::MG* objects). YS::PRIZEBOX names its own fields from 0x9b4 (item) and YS::STDOBJ from 0x9b4 (se_bank) (unit_001bc568_obj.h, unit_00197fe0_obj.h), so the YS::OBJ base ends at or before 0x9b4. Rows at 0x9b4 and above compare different subclasses and are not true conflicts unless the views are the same subclass.

Views: `U169Obj` (unit_00169f98_obj.h, 0xad0); `U170Obj` (unit_00170f58_obj.h, 0xb90); `YsTrapObj` (unit_00171e58_obj.h, 0xb48); `YsObj17c400` (unit_0017c400_obj.h, 0x7fc); `YsMoveObj` (unit_00183088_obj.h, 0xa08); `U1ada38Obj` (unit_001ada38_structs.hpp, 0xb54); `U1b87a0Obj` (unit_001b87a0_obj.h, 0xb74); `YsObjU1c0` (unit_001c0638_structs.hpp, 0xac0); `YsObj@0019ba60` (unit_0019ba60_obj.h, 0xb4c); `YsObj@0019fb70` (unit_0019fb70_structs.hpp, 0x158); `YsObj@001ce6e8` (unit_001ce6e8_structs.hpp, 0xb78); `TsSkateObj` (unit_002eaf38_structs.hpp, 0xb50); `MGOAnyObj` (unit_002d4548_structs.hpp, 0xaf4); `YsCmdObj` (unit_001bc568_obj.h, 0xb54); `YsPrizeBox` (unit_001bc568_obj.h, 0x9f0); `YsBtlObj` (unit_00185d10_obj.h, 0xb44); `YsBtlObjAf4` (unit_0018f140_structs.hpp, 0xaf8); `UgBtlObj` (unit_00199688_structs.hpp, 0xaac); `YsSheetOwner` (unit_0019fb70_structs.hpp, 0xb54); `YsU1bObj` (unit_001b2780_obj.h, 0xb50); `StdObj` (unit_00197fe0_obj.h, 0xafc); `WmObj` (unit_002c53c8_obj.h, 0xa00); `WmSymbol` (unit_002bebd0_structs.hpp, 0xafc); `YsPartyObj` (party_obj.h, 0xb44); `YsFriendObj` (friend_obj.h, 0xb50); `YsPlayerObj` (player_obj.h, 0xb68); `YsSumObj` (summon_obj.h, 0xd00); `YsNpc` (npc_obj.h, 0xb34); `FriendObj10b978` (unit_0010b978_friend.hpp, 0xc6c); `FrObj` (unit_0010f338_structs.hpp, 0xcf4); `FpFriend` (unit_00113628_structs.hpp, 0xa08); `Ys1cfPlayer` (unit_001cf0b0_obj.h, 0xb70); `LmPlayer` (unit_001d14e0_structs.hpp, 0xb48); `WmPlayer` (unit_002c53c8_obj.h, 0xbdc); `MGOPlayer` (unit_002d4548_structs.hpp, 0xc40); `MGObjFields` (unit_002cf260_structs.hpp, 0xb20); `MGOPiglet` (unit_002d4548_structs.hpp, 0xc8c); `MGOPo` (unit_002d4548_structs.hpp, 0xb3c); `HmObj` (unit_002da040_structs.hpp, 0xb14); `HmPod` (unit_002da040_structs.hpp, 0xb18); `HmPo` (unit_002da040_structs.hpp, 0xbf4); `HmGopher` (unit_002da040_structs.hpp, 0xb60); `HmPlayer` (unit_002da040_structs.hpp, 0xd20); `MgJumpGimObj` (unit_002de3c8_structs.hpp, 0xbf8)

Shared offsets: 116 (names differ at 21, type or sign differs at 72). Offsets named by only one view: 106. **Sizes differ:** 0x158, 0x7fc, 0x9f0, 0xa00, 0xa08, 0xaac, 0xac0, 0xad0, 0xaf4, 0xaf8, 0xafc, 0xb14, 0xb18, 0xb20, 0xb34, 0xb3c, 0xb44, 0xb48, 0xb4c, 0xb50, 0xb54, 0xb60, 0xb68, 0xb70, 0xb74, 0xb78, 0xb90, 0xbdc, 0xbf4, 0xbf8, 0xc40, 0xc6c, 0xc8c, 0xcf4, 0xd00, 0xd20.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `u32 vt`: U169Obj, U1ada38Obj, YsObjU1c0, YsBtlObj, YsU1bObj, StdObj, YsPartyObj, YsFriendObj, YsSumObj, Ys1cfPlayer<br>`void ** vt`: U170Obj, YsTrapObj, YsMoveObj, YsObj@0019ba60, WmPlayer<br>`u8 * vt`: U1b87a0Obj, YsPlayerObj<br>`void * vtable`: YsObj@001ce6e8, YsNpc, LmPlayer<br>`void ** vtbl`: YsCmdObj, YsPrizeBox, HmObj, HmPod, HmPo, HmGopher, HmPlayer, MgJumpGimObj<br>`u32 vtbl`: WmObj<br>`void * vtbl`: MGObjFields | TYPE DIFFERS | `vt` |
| 0x8 | `U169ObjEntry * entry`: U169Obj<br>`U170Sub8 * field_8`: U170Obj<br>`YsObjInfo * info`: YsObj@0019ba60<br>`StdObjEntry * entry`: StdObj<br>`u8 * field_8`: YsPartyObj, YsNpc | names differ | `entry` |
| 0xc | `U169ObjCtl * ctl`: U169Obj<br>`YsTrapCtl * ctl`: YsTrapObj<br>`u8 * info`: YsObj17c400<br>`YsMoveCtl * ctl`: YsMoveObj<br>`YsObjU1c0Info * field_c`: YsObjU1c0<br>`YsObjCtl * ctl`: YsObj@0019ba60<br>`YsObjAction * action`: YsObj@0019fb70<br>`TsSkateAction * action`: TsSkateObj<br>`YsCmdObjSub * field_c`: YsCmdObj<br>`YsBtlCtl * ctl`: YsBtlObj<br>`u8 * field_c`: YsU1bObj, YsPartyObj, FriendObj10b978<br>`YsFriendSub * field_c`: YsFriendObj<br>`YsPlayerC * field_c`: YsPlayerObj<br>`YsNpcVObj * field_c`: YsNpc<br>`FrKind * kind`: FrObj<br>`MGOPlayerInfo * info`: MGOPlayer | names differ | `ctl` |
| 0x10 | `f32[4] field_10`: YsObj17c400, YsObj@0019ba60, YsObj@001ce6e8, YsPlayerObj, FriendObj10b978, MGOPo<br>`f32[4] movement`: YsMoveObj<br>`f32[4] pos`: Ys1cfPlayer | names differ | `pos` |
| 0x1c | `f32 field_1c`: YsNpc, MGOPlayer | same | `field_1c` |
| 0x20 | `f32[4] field_20`: YsObj17c400, YsMoveObj, TsSkateObj, YsPartyObj, YsPlayerObj, WmPlayer<br>`f32[4] velocity`: YsObj@0019fb70<br>`f32[4] vel`: YsPrizeBox<br>`f32[4] dir`: YsBtlObj | names differ | `vel` |
| 0x80 | `u32 field_80`: U169Obj<br>`u8[128] pax_80`: YsTrapObj<br>`u8[96] pax_80`: YsU1bObj<br>`u32 pax`: StdObj<br>`u8[24] field_80`: YsSumObj | TYPE DIFFERS | `pax` |
| 0xd0 | `f32 field_d0`: YsObj17c400, YsMoveObj, YsObj@0019fb70, TsSkateObj | same | `field_d0` |
| 0xd4 | `f32 field_d4`: YsObj17c400, YsObj@0019fb70, TsSkateObj<br>`u32 field_d4`: YsMoveObj | TYPE DIFFERS | `field_d4` |
| 0xd8 | `f32 field_d8`: YsObj17c400, YsMoveObj | same | `field_d8` |
| 0xdc | `f32 field_dc`: YsObj17c400<br>`u32 field_dc`: YsMoveObj | TYPE DIFFERS | `field_dc` |
| 0xe0 | `f32 field_e0`: YsMoveObj, YsU1bObj | same | `field_e0` |
| 0xf0 | `f32 field_f0`: YsObj@0019fb70, YsU1bObj | same | `field_f0` |
| 0xf8 | `f32 field_f8`: YsPartyObj, YsPlayerObj | same | `field_f8` |
| 0x100 | `s32 field_100`: YsTrapObj, YsObj17c400, TsSkateObj, YsNpc, FriendObj10b978<br>`u32 field_100`: YsU1bObj | sign differs | `field_100` |
| 0x104 | `s32 field_104`: YsTrapObj, TsSkateObj, YsPartyObj, YsNpc, FriendObj10b978<br>`u32 field_104`: YsObj17c400, YsU1bObj | sign differs | `field_104` |
| 0x108 | `u32 flags_108`: U169Obj, YsTrapObj, YsObj17c400, YsMoveObj, U1b87a0Obj, YsObj@0019ba60, TsSkateObj, YsPrizeBox, YsBtlObj, YsU1bObj, WmObj, YsPartyObj, YsSumObj, Ys1cfPlayer, MGObjFields<br>`u32 flags`: YsObj@0019fb70, HmObj, HmPod, HmPo, HmGopher, HmPlayer, MgJumpGimObj<br>`u32 field_108`: YsNpc, FriendObj10b978, MGOPo | names differ | `flags` |
| 0x10c | `u32 flags_10c`: YsObj17c400, YsMoveObj, U1b87a0Obj, YsObj@0019ba60, YsObj@001ce6e8, TsSkateObj, YsBtlObj, YsU1bObj, StdObj, WmObj, YsPartyObj, YsPlayerObj, Ys1cfPlayer, MGObjFields | same | `flags_10c` |
| 0x110 | `u8[48] field_110`: YsTrapObj<br>`f32 field_110`: YsObj@001ce6e8, TsSkateObj<br>`u8[48] sub_110`: StdObj | TYPE DIFFERS | `field_110` |
| 0x118 | `f32 field_118`: U169Obj, TsSkateObj, FriendObj10b978 | same | `field_118` |
| 0x12c | `YsObjParam * param`: YsObj@001ce6e8<br>`f32 * field_12c`: TsSkateObj<br>`u8 * field_12c`: YsBtlObj<br>`YsFriendRec * field_12c`: YsFriendObj | names differ | `param` |
| 0x130 | `YsObjSub130 * field_130`: YsObj@0019ba60<br>`u8 * field_130`: YsPartyObj | same | `field_130` |
| 0x140 | `u8[20] motion`: U170Obj<br>`struct YsTrapMotion motion`: YsTrapObj<br>`u8[32] motion`: YsObj17c400, YsObj@001ce6e8, MGOPlayer<br>`u8[40] motion`: YsMoveObj<br>`u8[24] motion`: YsObjU1c0<br>`struct YsMotion motion`: YsObj@0019fb70<br>`struct TsSkateMotion motion`: TsSkateObj<br>`u32[8] motion`: YsBtlObj<br>`u8[40] motion_140`: YsU1bObj<br>`u8[820] motion`: StdObj<br>`u8[20] motion_140`: YsPartyObj, YsPlayerObj<br>`struct YsFriendMotion motion`: YsFriendObj<br>`u8[448] motion_140`: YsSumObj<br>`u8[844] motion`: FriendObj10b978<br>`struct Ys1cfMotion motion`: Ys1cfPlayer<br>`u8[980] motion`: LmPlayer<br>`u8[1756] motion`: HmObj, HmPod, HmPo, HmGopher, HmPlayer, MgJumpGimObj | TYPE DIFFERS | `motion` |
| 0x154 | `s32 field_154`: U170Obj, YsPartyObj, YsPlayerObj | same | `field_154` |
| 0x158 | `s32 field_158`: YsTrapObj, YsPartyObj | same | `field_158` |
| 0x160 | `u32 flags_160`: U170Obj, YsTrapObj, YsObj17c400, U1b87a0Obj, YsObjU1c0, YsObj@0019ba60, YsObj@001ce6e8, YsBtlObj, YsPartyObj, YsFriendObj, YsPlayerObj, FrObj<br>`u32 field_160`: MGOPlayer | names differ | `flags_160` |
| 0x168 | `u32 flags_168`: YsObj17c400, YsMoveObj, YsU1bObj, YsPartyObj | same | `flags_168` |
| 0x238 | `u8 flags_238`: YsTrapObj<br>`u8 field_238`: MGOPlayer | names differ | `flags_238` |
| 0x23c | `u8 * field_23c`: TsSkateObj, YsPartyObj | same | `field_23c` |
| 0x300 | `struct YsAct act`: U170Obj<br>`u8[276] field_300`: YsTrapObj<br>`u8[176] act_300`: YsU1bObj<br>`u8[396] field_300`: YsSumObj<br>`u8[416] field_300`: YsNpc | TYPE DIFFERS | `act` |
| 0x3b0 | `s32 field_3b0`: U170Obj, YsPartyObj, MGObjFields<br>`u32 field_3b0`: YsMoveObj, YsU1bObj | sign differs | `field_3b0` |
| 0x47c | `u8[8] coll_flag_47c`: YsTrapObj<br>`u8[12] attack_bits`: StdObj | names differ | `attack_bits` |
| 0x484 | `u32 vm`: U169Obj, YsU1bObj<br>`u32 msg_target`: YsTrapObj, YsPartyObj<br>`u8 * msg_target`: YsBtlObj | TYPE DIFFERS | `vm` |
| 0x488 | `u32 field_488`: U169Obj<br>`s32 special_cmd_count`: StdObj | sign differs | `special_cmd_count` |
| 0x48c | `u32 sheet`: U169Obj<br>`s32 field_48c`: YsTrapObj, FriendObj10b978<br>`u8 * sheet`: YsObj@0019ba60, YsCmdObj, YsBtlObj, YsU1bObj, YsPartyObj, YsFriendObj, YsSumObj<br>`YsPlayerSheet * sheet`: YsPlayerObj<br>`FrSheet * sheet`: FrObj<br>`Ys1cfSheet * sheet`: Ys1cfPlayer | TYPE DIFFERS | `sheet` |
| 0x4a0 | `u8[352] lookat_4a0`: YsTrapObj<br>`u8[120] field_4a0`: YsPartyObj<br>`u8[232] field_4a0`: YsNpc | names differ | `lookat` |
| 0x508 | `u32 path`: U169Obj<br>`u8 * path`: YsMoveObj<br>`void * path`: TsSkateObj | TYPE DIFFERS | `path` |
| 0x510 | `u32 clsn_510`: U169Obj<br>`u32 clsn`: U1b87a0Obj<br>`s32 * field_510`: YsObj@0019ba60 | TYPE DIFFERS | `clsn` |
| 0x514 | `u8 field_514`: YsObj17c400, TsSkateObj, YsU1bObj, LmPlayer | same | `field_514` |
| 0x518 | `u8[88] stop_518`: U1b87a0Obj<br>`u8[112] stop`: YsBtlObj<br>`u8[112] field_518`: YsPartyObj | names differ | `stop` |
| 0x540 | `f32[4] field_540`: U169Obj, YsObjU1c0<br>`f32[4] pos`: YsMoveObj, MGOPlayer | names differ | `pos` |
| 0x550 | `f32[3] xyzrot`: U169Obj<br>`f32[4] field_550`: YsMoveObj, YsObjU1c0, YsObj@001ce6e8<br>`f32 field_550`: MGOPlayer | names differ | `xyzrot` |
| 0x55c | `f32 field_55c`: U169Obj, FriendObj10b978 | same | `field_55c` |
| 0x570 | `u8 * field_570`: YsMoveObj, YsFriendObj<br>`U1b87a0Obj * parent`: U1b87a0Obj<br>`YsObjU1c0 * attach_parent`: YsObjU1c0 | names differ | `parent` |
| 0x588 | `u32 flags_588`: U169Obj, U170Obj, YsObj17c400, YsMoveObj, U1ada38Obj, U1b87a0Obj, YsObjU1c0, YsObj@0019ba60, TsSkateObj, YsCmdObj, YsPrizeBox, YsBtlObj, UgBtlObj, YsU1bObj, StdObj, WmSymbol, YsPartyObj, YsFriendObj, YsPlayerObj, YsSumObj, Ys1cfPlayer, LmPlayer, WmPlayer, MGObjFields<br>`u32 field_588`: MGOAnyObj, YsNpc<br>`u32 flags`: YsSheetOwner | names differ | `flags` |
| 0x58c | `u32 flags_58c`: YsObj@001ce6e8, YsU1bObj | same | `flags_58c` |
| 0x600 | `u32 field_600`: YsTrapObj, YsNpc<br>`s64 field_600`: YsMoveObj<br>`u64 flags_600`: YsObjU1c0<br>`u32 flags_600`: YsU1bObj, YsPartyObj | TYPE DIFFERS | `field_600` |
| 0x60c | `s32 field_60c`: YsObjU1c0, StdObj | same | `field_60c` |
| 0x66c | `f32 wish_dir`: U169Obj<br>`f32 field_66c`: YsMoveObj | names differ | `wish_dir` |
| 0x670 | `u32 field_670`: U169Obj, U1b87a0Obj, YsPartyObj<br>`u32 model_670`: YsTrapObj<br>`struct U1ada38ObjSub670 field_670`: U1ada38Obj<br>`struct YsObjU1c0Node attach_node`: YsObjU1c0 | TYPE DIFFERS | `model` |
| 0x768 | `u32 flags_768`: YsTrapObj, YsObjU1c0, YsFriendObj, YsPlayerObj, YsSumObj | same | `flags_768` |
| 0x7a0 | `u8[112] objdata`: YsMoveObj<br>`struct StdObjRes res`: StdObj | TYPE DIFFERS | `res` |
| 0x7ac | `u32 field_7ac`: U169Obj<br>`s32 field_7ac`: YsU1bObj | sign differs | `field_7ac` |
| 0x7f8 | `u32 flags_7f8`: U169Obj, YsTrapObj, YsObj17c400, U1b87a0Obj, YsObjU1c0, YsObj@0019ba60, YsBtlObj, UgBtlObj, YsU1bObj, YsPartyObj, YsFriendObj, YsPlayerObj, FrObj<br>`u32 field_7f8`: YsNpc | names differ | `flags_7f8` |
| 0x800 | `u32[4] occ`: U170Obj<br>`s32 field_800`: U1b87a0Obj<br>`struct StdObjOcc occ`: StdObj | TYPE DIFFERS | `occ` |
| 0x810 | `u32 field_810`: U170Obj, YsMoveObj, YsSumObj | same | `field_810` |
| 0x818 | `u32 field_818`: U169Obj, YsBtlObj<br>`YsTrapSub818 * field_818`: YsTrapObj<br>`u8 * unit_group`: YsMoveObj<br>`u8 * field_818`: YsNpc | TYPE DIFFERS | `unit_group` |
| 0x81c | `u32[3] unit_arg`: U169Obj<br>`u8 * field_81c`: YsNpc<br>`HmEntry * entry`: HmObj, HmPod, HmPo, HmGopher, HmPlayer, MgJumpGimObj | TYPE DIFFERS | `entry` |
| 0x828 | `u32 clsn_828`: U169Obj<br>`u32 clsn`: YsMoveObj<br>`s32 * field_828`: YsObj@0019ba60<br>`u32 field_828`: YsBtlObj | TYPE DIFFERS | `clsn` |
| 0x82c | `f32 field_82c`: U1b87a0Obj<br>`u8[636] fade`: UgBtlObj<br>`u8[392] fade_82c`: YsU1bObj<br>`struct YsNpcFade field_82c`: YsNpc | TYPE DIFFERS | `field_82c` |
| 0x860 | `u8[104] jump_vel`: YsTrapObj<br>`f32[4] jump_vel`: YsMoveObj, TsSkateObj | TYPE DIFFERS | `jump_vel` |
| 0x8b0 | `u32 field_8b0`: U169Obj, YsMoveObj | same | `field_8b0` |
| 0x9b4 | `u32 item`: YsPrizeBox<br>`u8 * field_9b4`: YsU1bObj<br>`s16 * se_bank`: StdObj | TYPE DIFFERS | `item` |
| 0x9b8 | `f32 scale_base`: YsPrizeBox<br>`u32 voice`: StdObj<br>`u8 * voice`: YsPartyObj | TYPE DIFFERS | `voice` |
| 0x9bc | `f32 time`: YsPrizeBox<br>`struct StdObjVoice voice_obj`: StdObj | TYPE DIFFERS | `time` |
| 0x9f4 | `u8 * owner`: YsMoveObj<br>`YsMassEffectU1c0 * mass_effect`: YsObjU1c0<br>`u8[20] target`: YsBtlObj<br>`u8[200] field_9f4`: YsU1bObj<br>`u32 field_9f4`: WmObj, YsPartyObj<br>`u8[220] field_9f4`: YsPlayerObj<br>`struct FriendTarget10b978 target`: FriendObj10b978<br>`u32[5] field_9f4`: FpFriend<br>`struct LmPlayerW5 field_9f4`: LmPlayer<br>`struct WmTarget target`: WmPlayer<br>`u8[508] field_9f4`: MGOPlayer | TYPE DIFFERS | `target` |
| 0x9f8 | `u32 field_9f8`: YsMoveObj<br>`u32 effect`: WmObj | names differ | `effect` |
| 0xa00 | `u32 field_a00`: YsMoveObj<br>`u8 field_a00`: YsNpc | TYPE DIFFERS | `field_a00` |
| 0xa08 | `u8[156] attack`: YsBtlObj<br>`f32 field_a08`: YsNpc<br>`u8[72] attack_a08`: Ys1cfPlayer | TYPE DIFFERS | `attack` |
| 0xa30 | `f32 field_a30`: YsObj@001ce6e8<br>`s32 field_a30`: YsNpc | TYPE DIFFERS | `field_a30` |
| 0xaa8 | `s32 field_aa8`: U170Obj, YsBtlObj<br>`u32 group_id`: UgBtlObj | sign differs | `group_id` |
| 0xaac | `u32 field_aac`: YsObjU1c0<br>`s32 field_aac`: YsBtlObj | sign differs | `field_aac` |
| 0xab8 | `s32 field_ab8`: YsObjU1c0<br>`u32 field_ab8`: YsBtlObj | sign differs | `field_ab8` |
| 0xabc | `u32 flags_abc`: U170Obj, U1ada38Obj, Ys1cfPlayer, WmPlayer<br>`s32[3] field_abc`: YsBtlObj<br>`u32[3] mask_abc`: YsU1bObj | sign differs | `mask` |
| 0xac8 | `u32 field_ac8`: U169Obj<br>`s32 field_ac8`: YsTrapObj, YsBtlObj | sign differs | `field_ac8` |
| 0xacc | `u32 field_acc`: U169Obj<br>`s32 field_acc`: YsCmdObj, YsBtlObj | sign differs | `field_acc` |
| 0xad0 | `f32[4] hitback`: YsBtlObj<br>`f32[4] field_ad0`: YsPlayerObj | names differ | `hitback` |
| 0xae4 | `u8 * field_ae4`: YsBtlObj<br>`u32 attacker`: YsU1bObj<br>`u8 field_ae4`: WmSymbol<br>`s32 field_ae4`: YsPartyObj | TYPE DIFFERS | `attacker` |
| 0xae8 | `u32 field_ae8`: YsU1bObj<br>`f32 field_ae8`: YsPartyObj | TYPE DIFFERS | `field_ae8` |
| 0xaec | `u32 field_aec`: YsU1bObj, YsPartyObj | same | `field_aec` |
| 0xaf0 | `u8[4] field_af0`: MGOAnyObj<br>`u32 field_af0`: YsPartyObj<br>`u32 mg_flags`: MGObjFields<br>`u8[28] lflag`: HmObj, HmPod, HmPo, HmGopher, HmPlayer, MgJumpGimObj | TYPE DIFFERS | `lflag` |
| 0xaf4 | `f32 field_af4`: YsBtlObjAf4<br>`u8 field_af4`: YsPartyObj, Ys1cfPlayer<br>`u32 field_af4`: MGObjFields | TYPE DIFFERS | `field_af4` |
| 0xaf8 | `s32[17] field_af8`: YsTrapObj<br>`u8 * owner`: StdObj<br>`u8 * field_af8`: WmSymbol<br>`u8 *[2] field_af8`: YsPartyObj<br>`u32[2] weapon`: YsFriendObj<br>`u32 field_af8`: MGObjFields | TYPE DIFFERS | `owner` |
| 0xb00 | `f32 field_b00`: YsPartyObj, YsNpc<br>`u32 ref1_data`: MGObjFields | TYPE DIFFERS | `ref1_data` |
| 0xb04 | `u8 field_b04`: YsPartyObj<br>`u32[1] option_flags`: YsNpc | TYPE DIFFERS | `option_flags` |
| 0xb08 | `struct YsPartyVoice voice_b08`: YsPartyObj<br>`u8 * field_b08`: YsNpc<br>`u8[48] voice_b08`: Ys1cfPlayer<br>`u32 field_b08`: MGObjFields | TYPE DIFFERS | `voice` |
| 0xb0c | `s32 field_b0c`: YsNpc<br>`u32 handle_b0c`: MGObjFields<br>`u32 run_effect`: HmObj, HmPod, HmPo, HmGopher, HmPlayer, MgJumpGimObj | sign differs | `run_effect` |
| 0xb10 | `f32[9] time_param`: YsNpc<br>`s32 hibernate_count`: MGObjFields | TYPE DIFFERS | `time_param` |
| 0xb14 | `s32 run_effect_id`: HmPod, HmPo<br>`u8 * balloon`: HmGopher | TYPE DIFFERS | `run_effect_id` |
| 0xb18 | `f32 horizontal_pos`: HmPo<br>`u8 active`: HmGopher | TYPE DIFFERS | `active` |
| 0xb1c | `u8 field_b1c`: HmPo<br>`s32 field_b1c`: HmGopher | TYPE DIFFERS | `field_b1c` |
| 0xb20 | `f32[4] field_b20`: MGOPo, HmPo<br>`f32[4] vel`: HmGopher | names differ | `vel` |
| 0xb28 | `s32 field_b28`: YsPartyObj, YsPlayerObj | same | `field_b28` |
| 0xb30 | `f32[4] dir`: MGOPiglet<br>`u32 field_b30`: MGOPo<br>`f32[4] ofs`: HmGopher | TYPE DIFFERS | `dir` |
| 0xb38 | `u32 field_b38`: YsFriendObj, Ys1cfPlayer, WmPlayer<br>`u64 * field_b38`: YsPlayerObj<br>`u8[4] voice`: MGOPo | TYPE DIFFERS | `voice` |
| 0xb3c | `u32 field_b3c`: YsTrapObj, Ys1cfPlayer<br>`f32 follow_angle`: YsFriendObj<br>`u32 indication`: YsPlayerObj | TYPE DIFFERS | `indication` |
| 0xb40 | `u8 * lockon`: U170Obj, YsBtlObj<br>`u32 field_b40`: YsTrapObj, YsPartyObj<br>`u32 * field_b40`: YsObj@0019ba60<br>`u8 * field_b40`: YsCmdObj, YsPlayerObj, LmPlayer, WmPlayer<br>`f32 stun_timer`: YsFriendObj<br>`void * lockon`: Ys1cfPlayer<br>`f32[4] base`: HmGopher | TYPE DIFFERS | `lockon` |
| 0xb44 | `YsTrapCommand * command`: YsTrapObj<br>`YsObjCommand * command`: YsObj@0019ba60<br>`YsObj * field_b44`: YsObj@001ce6e8<br>`s32 field_b44`: TsSkateObj<br>`void * field_b44`: YsU1bObj, LmPlayer<br>`s32 pax`: YsFriendObj<br>`YsPlayerCommand * command`: YsPlayerObj<br>`Ys1cfCommand * command`: Ys1cfPlayer<br>`WmFieldCommand * field_cmd`: WmPlayer | TYPE DIFFERS | `command` |
| 0xb48 | `s32 field_b48`: YsObj@0019ba60<br>`s32 slot`: YsFriendObj<br>`u32 field_b48`: YsPlayerObj | sign differs | `slot` |
| 0xb4c | `s32 field_b4c`: TsSkateObj, YsPlayerObj<br>`u8 field_b4c`: YsU1bObj, YsFriendObj | TYPE DIFFERS | `field_b4c` |
| 0xb50 | `s32 field_b50`: U1ada38Obj, U1b87a0Obj, YsCmdObj, YsSheetOwner, Ys1cfPlayer<br>`s32 kind`: YsPlayerObj<br>`u32 magic`: FriendObj10b978<br>`f32[4] rot`: HmGopher | TYPE DIFFERS | `rot` |
| 0xb54 | `void * barrier_effect`: YsPlayerObj<br>`u32 area_buf`: FriendObj10b978 | TYPE DIFFERS | `area_buf` |
| 0xb58 | `s32 field_b58`: YsPlayerObj<br>`u32 obj_observer`: FriendObj10b978 | sign differs | `obj_observer` |
| 0xb5c | `f32 field_b5c`: YsPlayerObj<br>`u32 effect_observer`: FriendObj10b978 | TYPE DIFFERS | `effect_observer` |
| 0xb60 | `u32 lkdash_effect`: YsPlayerObj<br>`void * field_b60`: FriendObj10b978<br>`f32[4] field_b60`: HmPo | TYPE DIFFERS | `lkdash_effect` |
| 0xb68 | `u32 field_b68`: YsObj@001ce6e8, YsSumObj | same | `field_b68` |
| 0xb70 | `struct kn::FVector field_b70`: U170Obj<br>`s32 field_b70`: U1b87a0Obj<br>`s32 turn_state`: YsObj@001ce6e8<br>`u8[84] warp`: WmPlayer | TYPE DIFFERS | `warp` |
| 0xb7c | `u32 flags_b7c`: FriendObj10b978<br>`u32 flags`: FrObj | names differ | `flags` |
| 0xb80 | `struct kn::FVector field_b80`: U170Obj<br>`u8[48] field_b80`: FriendObj10b978 | TYPE DIFFERS | `field_b80` |
| 0xbd0 | `u32 dash_effect`: WmPlayer<br>`f32 field_bd0`: HmPo | TYPE DIFFERS | `dash_effect` |
| 0xbf0 | `f32 field_bf0`: FrObj, MGOPlayer, HmPo<br>`HmPo * po`: HmPlayer | TYPE DIFFERS | `po` |
| 0xbf4 | `HmPod * pod`: HmPlayer<br>`f32 freeze_time`: MgJumpGimObj | TYPE DIFFERS | `pod` |
| 0xc20 | `u32[4] inertia`: FrObj<br>`f32[4] face_dir`: MGOPlayer | TYPE DIFFERS | `inertia` |
| 0xc30 | `s16 field_c30`: FriendObj10b978<br>`u32 field_c30`: MGOPlayer | TYPE DIFFERS | `field_c30` |
| 0xc34 | `u8 field_c34`: FriendObj10b978<br>`u32 field_c34`: MGOPlayer | TYPE DIFFERS | `field_c34` |
| 0xc38 | `struct FriendTarget10b978 cmd_target`: FriendObj10b978<br>`u32 tornado_obj`: MGOPlayer | TYPE DIFFERS | `cmd_target` |

### YS::OBJ entry record (object at YS::OBJ+0x08)

Read by YS::OBJ::get_* methods.

Views: `U169ObjEntry` (unit_00169f98_obj.h, 0x58); `YsObjEntry` (unit_0016e8f8_structs.hpp, 0x60); `StdObjEntry` (unit_00197fe0_obj.h, 0x50); `YsObjInfo` (unit_0019ba60_obj.h, 0x4a)

Shared offsets: 5 (names differ at 1, type or sign differs at 1). Offsets named by only one view: 10. **Sizes differ:** 0x4a, 0x50, 0x58, 0x60.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `u32 id`: U169ObjEntry, YsObjEntry | same | `id` |
| 0x4 | `u8 type`: U169ObjEntry, YsObjEntry | same | `type` |
| 0x48 | `u8 flags`: YsObjEntry<br>`u16 flags_48`: YsObjInfo | TYPE DIFFERS | `flags` |
| 0x4c | `u16 part_num`: U169ObjEntry<br>`u16 field_4c`: YsObjEntry | names differ | `part_num` |
| 0x4e | `u16 field_4e`: U169ObjEntry, YsObjEntry, StdObjEntry | same | `field_4e` |

### YS::SHEET

**Merged (5 Dec 2026)** into `src/yasui/libys/sheet_obj.h` (`YsSheet`); see section 3e. The table below is the pre-merge comparison.

Status sheet at YS::OBJ+0x48c. Pool element size is 0x268 (unit_0019fb70_structs.hpp).

Views: `DkGaugeSheet` (unit_00153ea0.h, 0x254); `YsSheet@00185d10` (unit_00185d10_obj.h, 0x490); `YsSheet@0019fb70` (unit_0019fb70_structs.hpp, 0x268); `YsU1bSheet` (unit_001b2780_obj.h, 0x268); `Ys1cfSheet` (unit_001cf0b0_obj.h, 0x1b4); `YsFriendSheet` (friend_obj.h, 0x1e0); `YsFriendSheetObj` (friend_obj.h, 0x260); `YsPlayerSheet` (player_obj.h, 0x260); `YsSumSheet` (summon_obj.h, 0x8); `FrSheet` (unit_0010f338_structs.hpp, 0x188)

Shared offsets: 14 (names differ at 7, type or sign differs at 3). Offsets named by only one view: 18. **Sizes differ:** 0x8, 0x188, 0x1b4, 0x1e0, 0x254, 0x260, 0x268, 0x490.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `u32 field_0`: DkGaugeSheet, Ys1cfSheet<br>`s32 hp`: YsSheet@0019fb70, FrSheet | sign differs | `hp` |
| 0x4 | `u32 field_4`: DkGaugeSheet, Ys1cfSheet<br>`s32 max_hp`: YsSheet@0019fb70, FrSheet<br>`s32 field_4`: YsPlayerSheet, YsSumSheet | sign differs | `max_hp` |
| 0x180 | `s32 mp`: YsSheet@0019fb70, FrSheet | same | `mp` |
| 0x184 | `s32 max_mp`: YsSheet@0019fb70, FrSheet | same | `max_mp` |
| 0x1af | `u8 field_1af`: DkGaugeSheet, Ys1cfSheet, YsPlayerSheet<br>`u8 drive_form`: YsSheet@0019fb70 | names differ | `drive_form` |
| 0x1b0 | `u8 drive_gauge`: YsSheet@0019fb70<br>`u8 field_1b0`: Ys1cfSheet | names differ | `drive_gauge` |
| 0x1b1 | `u8 field_1b1`: DkGaugeSheet, Ys1cfSheet<br>`u8 drive_count`: YsSheet@0019fb70 | names differ | `drive_count` |
| 0x1b2 | `u8 drive_count_max`: YsSheet@0019fb70<br>`u8 field_1b2`: Ys1cfSheet | names differ | `drive_count_max` |
| 0x1b3 | `u8 field_1b3`: DkGaugeSheet, YsSheet@0019fb70 | same | `field_1b3` |
| 0x1b4 | `f32 field_1b4`: DkGaugeSheet, YsPlayerSheet<br>`f32 drive_time`: YsSheet@0019fb70 | names differ | `drive_time` |
| 0x1b8 | `f32 field_1b8`: DkGaugeSheet<br>`f32 drive_time_max`: YsSheet@0019fb70 | names differ | `drive_time_max` |
| 0x250 | `u32 flags_250`: DkGaugeSheet, YsPlayerSheet<br>`u32 flags`: YsSheet@0019fb70 | names differ | `flags` |
| 0x25c | `YsSheetOwner * owner`: YsSheet@0019fb70<br>`u32 owner`: YsU1bSheet<br>`u8 * field_25c`: YsFriendSheetObj<br>`u8 * owner`: YsPlayerSheet | TYPE DIFFERS | `owner` |
| 0x264 | `u8 * field_264`: YsSheet@0019fb70, YsU1bSheet | same | `field_264` |

### YS::MOTION

Two kinds of view: the small motion member embedded at YS::OBJ+0x140, and the full motion object.

Views: `YsTrapMotion` (unit_00171e58_obj.h, 0x18); `YsMotion@0019fb70` (unit_0019fb70_structs.hpp, 0x18); `YsFriendMotion` (friend_obj.h, 0x18); `TsSkateMotion` (unit_002eaf38_structs.hpp, 0x24); `YsMotion180` (unit_00180408_structs.hpp, 0x198); `Ys1cfMotion` (unit_001cf0b0_obj.h, 0x198); `YsMotion@motion_obj` (motion_obj.h, 0x14c)

Shared offsets: 15 (names differ at 3, type or sign differs at 2). Offsets named by only one view: 13. **Sizes differ:** 0x18, 0x24, 0x14c, 0x198.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `u32 field_0`: YsTrapMotion<br>`u8 * mset`: YsMotion180, YsMotion@motion_obj | TYPE DIFFERS | `mset` |
| 0x4 | `u32 field_4`: YsTrapMotion<br>`u8 * field_4`: YsMotion180, YsMotion@motion_obj | TYPE DIFFERS | `field_4` |
| 0x8 | `u8 * obj`: YsMotion180, YsMotion@motion_obj | same | `obj` |
| 0xc | `u8 * anim`: YsMotion180, YsMotion@motion_obj | same | `anim` |
| 0x10 | `u32 anmatr`: YsMotion180, YsMotion@motion_obj | same | `anmatr` |
| 0x14 | `s32 motion_id`: YsMotion@0019fb70<br>`s32 field_14`: YsFriendMotion, Ys1cfMotion<br>`s32 id`: TsSkateMotion<br>`s32 cur`: YsMotion180, YsMotion@motion_obj | names differ | `cur` |
| 0x20 | `u32 flags`: TsSkateMotion<br>`u32 anmatr_20`: YsMotion180 | names differ | `flags` |
| 0x24 | `u32 flags_24`: YsMotion180, YsMotion@motion_obj | same | `flags_24` |
| 0x30 | `f32 time`: YsMotion180, YsMotion@motion_obj | same | `time` |
| 0x34 | `f32 hold`: YsMotion180, YsMotion@motion_obj | same | `hold` |
| 0xf0 | `u32 field_f0`: YsMotion180, YsMotion@motion_obj | same | `field_f0` |
| 0xfc | `u32 field_fc`: YsMotion180, YsMotion@motion_obj | same | `field_fc` |
| 0x100 | `u32 field_100`: YsMotion180, YsMotion@motion_obj | same | `field_100` |
| 0x148 | `s32 * ref`: YsMotion180, YsMotion@motion_obj | same | `ref` |
| 0x194 | `void (*)(void *) on_end`: YsMotion180<br>`void * callback_194`: Ys1cfMotion | names differ | `on_end` |

### YS::PLAYER_COMMAND / YS::FIELD_COMMAND (object at player+0xb44)

Views: `YsObjCommand` (unit_0019ba60_obj.h, 0x9ec); `YsCmdPlayer` (unit_001bc568_obj.h, 0xab4); `Ys1cfCommand` (unit_001cf0b0_obj.h, 0xa40); `YsPlayerCommand` (player_obj.h, 0xa40); `YsTrapCommand` (unit_00171e58_obj.h, 0xa20); `WmFieldCommand` (unit_002c53c8_obj.h, 0xa28); `CmdDrawPlayerCmd` (unit_0013a8b8_structs.hpp, 0xa28)

Shared offsets: 9 (names differ at 5, type or sign differs at 2). Offsets named by only one view: 20. **Sizes differ:** 0x9ec, 0xa20, 0xa28, 0xa40, 0xab4.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x8 | `u32 field_8`: YsCmdPlayer<br>`u32 flags_8`: YsPlayerCommand | names differ | `field_8` |
| 0xc | `u32 field_c`: YsPlayerCommand<br>`u8[1184] field_c`: WmFieldCommand | TYPE DIFFERS | `field_c` |
| 0x20 | `u32 flags`: YsCmdPlayer, CmdDrawPlayerCmd<br>`u32 flags_20`: YsTrapCommand | names differ | `flags` |
| 0x8c0 | `YsCmdMenu ** sp`: YsCmdPlayer<br>`u32 ** cur`: CmdDrawPlayerCmd | names differ | `sp` |
| 0x9e0 | `YsObj * owner`: YsObjCommand<br>`YsCmdObj * obj`: YsCmdPlayer<br>`u8 * owner`: YsPlayerCommand | names differ | `owner` |
| 0x9e8 | `u8 * field_9e8`: YsObjCommand<br>`YsCmdMenu *[4] stack`: YsCmdPlayer<br>`u32 *[4] menus`: CmdDrawPlayerCmd | names differ | `stack` |
| 0x9f8 | `u8[32] field_9f8`: YsCmdPlayer<br>`struct WmCmdSlot slot`: WmFieldCommand | TYPE DIFFERS | `slot` |
| 0xa1e | `u16 field_a1e`: YsTrapCommand, CmdDrawPlayerCmd | same | `field_a1e` |
| 0xa30 | `f32[4] field_a30`: Ys1cfCommand, YsPlayerCommand | same | `field_a30` |

### YS::COMMAND_ELEM

Record returned by YS::COMMAND_ELEM::Get.

Views: `CmdElem` (unit_0013a8b8_structs.hpp, 0x10); `U1b87a0CommandElem` (unit_001b87a0_obj.h, 0x30); `YsCmdElem` (unit_001bc568_obj.h, 0x1e)

Shared offsets: 3 (names differ at 1, type or sign differs at 1). Offsets named by only one view: 6. **Sizes differ:** 0x10, 0x1e, 0x30.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `u16 field_0`: U1b87a0CommandElem, YsCmdElem | same | `field_0` |
| 0x2 | `u16 field_2`: U1b87a0CommandElem<br>`u16 kind`: YsCmdElem | names differ | `kind` |
| 0xc | `s32 flags`: CmdElem<br>`u32 flags_c`: U1b87a0CommandElem | sign differs | `flags` |

### YS::COMMAND_SLOT

12 bytes.

Views: `YsCommandSlot` (unit_0019ba60_obj.h, 0xc); `YsCmdSlot` (unit_001bc568_obj.h, 0xc)

Shared offsets: 4 (names differ at 3, type or sign differs at 0). Offsets named by only one view: 2.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `u16 field_0`: YsCommandSlot<br>`u16 flags`: YsCmdSlot | names differ | `flags` |
| 0x2 | `u16 field_2`: YsCommandSlot<br>`u16 id`: YsCmdSlot | names differ | `id` |
| 0x4 | `u8 field_4`: YsCommandSlot, YsCmdSlot | same | `field_4` |
| 0x5 | `u8 field_5`: YsCommandSlot<br>`u8 state`: YsCmdSlot | names differ | `state` |

### YS::TARGET

0x14 bytes.

Views: `FriendTarget10b978` (unit_0010b978_friend.hpp, 0x14); `YsTarget18f` (unit_0018f140_structs.hpp, 0x14); `WmTarget` (unit_002c53c8_obj.h, 0x14); `WmQuad` (unit_002c53c8_obj.h, 0x10)

Shared offsets: 2 (names differ at 1, type or sign differs at 1). Offsets named by only one view: 1. **Sizes differ:** 0x10, 0x14.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `u32 obj`: FriendTarget10b978<br>`u32 a`: WmTarget<br>`u32[4] v`: WmQuad | names differ | `a` |
| 0x4 | `u32[4] field_4`: FriendTarget10b978<br>`struct WmQuad b`: WmTarget | TYPE DIFFERS | `b` |

### YS::VOICE

Views: `StdObjVoice` (unit_00197fe0_obj.h, 0x20); `U1ada38Voice` (unit_001ada38_structs.hpp, 0x1c); `YsLimitVoice` (unit_001b2780_obj.h, 0x20); `YsPartyVoice` (party_obj.h, 0x20)

Shared offsets: 7 (names differ at 3, type or sign differs at 1). Offsets named by only one view: 1. **Sizes differ:** 0x1c, 0x20.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `u32 vt`: StdObjVoice, YsLimitVoice, YsPartyVoice | same | `vt` |
| 0x4 | `s32 field_4`: StdObjVoice<br>`s32 active`: YsPartyVoice | names differ | `active` |
| 0x8 | `s32 field_8`: StdObjVoice, YsPartyVoice<br>`s32 field_08`: U1ada38Voice | names differ | `field_8` |
| 0xc | `s32 field_c`: StdObjVoice, YsPartyVoice<br>`s32 field_0c`: U1ada38Voice | names differ | `field_c` |
| 0x10 | `s32 field_10`: StdObjVoice, U1ada38Voice, YsPartyVoice | same | `field_10` |
| 0x14 | `s32 field_14`: StdObjVoice, U1ada38Voice, YsPartyVoice | same | `field_14` |
| 0x1c | `void * data`: StdObjVoice<br>`s32 bank`: YsPartyVoice | TYPE DIFFERS | `data` |

### YS::MISSION_GAUGE

Views: `YsMissionGauge` (unit_001d7458_mission.hpp, 0x34); `YsLimitGauge` (unit_001b2780_obj.h, 0x30)

Shared offsets: 3 (names differ at 1, type or sign differs at 2). Offsets named by only one view: 3. **Sizes differ:** 0x30, 0x34.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `u32 vtbl`: YsMissionGauge<br>`void * vt`: YsLimitGauge | TYPE DIFFERS | `vt` |
| 0xc | `union YsMissionPartFlags flags`: YsMissionGauge<br>`u32 field_c`: YsLimitGauge | TYPE DIFFERS | `flags` |
| 0x2c | `f32 value`: YsMissionGauge<br>`f32 field_2c`: YsLimitGauge | names differ | `value` |

### YS::MISSION2D

Views: `Mission2D` (unit_001d14e0_structs.hpp, 0x40); `Mission2D320` (unit_00320528_structs.hpp, 0x2c); `YsMission2dHead` (unit_001d7458_mission.hpp, 0x10)

Shared offsets: 3 (names differ at 0, type or sign differs at 2). Offsets named by only one view: 12. **Sizes differ:** 0x10, 0x2c, 0x40.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `void * vtable`: Mission2D<br>`u32 vtbl`: YsMission2dHead | TYPE DIFFERS | `vtbl` |
| 0x8 | `u32 field_8`: Mission2D, Mission2D320 | same | `field_8` |
| 0xc | `u32 flags`: Mission2D<br>`u8[32] sub_c`: Mission2D320<br>`union YsMissionPartFlags flags`: YsMission2dHead | TYPE DIFFERS | `flags` |

### YS::WINDOW_BASE

Views: `YsWindowBase` (unit_001abb28_structs.hpp, 0xb6c); `WinBaseMembers` (unit_0031f2f8_structs.hpp, 0xb70); `Win590` (unit_0031e268_structs.hpp, 0xb68)

Shared offsets: 4 (names differ at 0, type or sign differs at 4). Offsets named by only one view: 9. **Sizes differ:** 0xb68, 0xb6c, 0xb70.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `struct YsWindow win`: YsWindowBase<br>`u32 vt`: Win590 | TYPE DIFFERS | `vt` |
| 0x84 | `struct YiSeq frame`: YsWindowBase<br>`u32 seq_vt`: Win590 | TYPE DIFFERS | `frame` |
| 0x4ac | `struct YsWinTail tail`: YsWindowBase<br>`u8[1728] tail`: WinBaseMembers | TYPE DIFFERS | `tail` |
| 0x608 | `YiSeq[4] anime`: YsWindowBase<br>`u8[4][344] items`: Win590 | TYPE DIFFERS | `anime` |

### YS::WINDOW_OBJ2D

Views: `YsWindowObj2d` (unit_001abb28_structs.hpp, 0x1c); `WinObj2d` (unit_0031f2f8_structs.hpp, 0x1c)

Shared offsets: 2 (names differ at 0, type or sign differs at 2). Offsets named by only one view: 1.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `void * vt`: YsWindowObj2d<br>`u32 vt`: WinObj2d | TYPE DIFFERS | `vt` |
| 0x18 | `YsWindow * window`: YsWindowObj2d<br>`u32 child`: WinObj2d | TYPE DIFFERS | `child` |

### YS::WINDOW_TUTORIAL

Win398Inner has the same size (0x1230); it is a likely match, not a proven one.

Views: `YsWindowTutorial` (unit_001abb28_structs.hpp, 0x1230); `Win398Inner` (unit_0031e268_structs.hpp, 0x1230)

Shared offsets: 2 (names differ at 0, type or sign differs at 2). Offsets named by only one view: 2.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `struct YsWindowBase base`: YsWindowTutorial<br>`struct Win590 base`: Win398Inner | TYPE DIFFERS | `base` |
| 0xcd0 | `YiSeq[4] items`: YsWindowTutorial<br>`u8[4][344] items2`: Win398Inner | TYPE DIFFERS | `items` |

### YI::SEQUENCE

**Merged (5 Dec 2026)** into `src/ishi/sequence_obj.h` (`YiSequence`); see section 3e. The table below is the pre-merge comparison.

Array stride 0x158. Seq878 (0x17c) is a MultiSeq slot that holds a sequence.

Views: `YiSeq` (unit_001abb28_structs.hpp, 0x158); `DkSequenceLayout` (unit_0014ecb8_structs.hpp, 0x158); `DkSeqElem` (unit_0031b9e0_structs.hpp, 0x158); `SeqObj` (unit_00239988_seq.hpp, 0x150); `Seq878` (unit_0028c878_structs.hpp, 0x17c)

Shared offsets: 4 (names differ at 2, type or sign differs at 2). Offsets named by only one view: 38. **Sizes differ:** 0x150, 0x158, 0x17c.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `void * vt`: YiSeq<br>`u32 vt`: DkSeqElem | TYPE DIFFERS | `vt` |
| 0x114 | `u32 field_114`: YiSeq<br>`s32 number`: SeqObj<br>`s32 field_114`: Seq878 | sign differs | `number` |
| 0x148 | `s32 x`: YiSeq<br>`s32 pos_x`: DkSequenceLayout<br>`s32 field_148`: SeqObj | names differ | `x` |
| 0x14c | `s32 y`: YiSeq<br>`s32 pos_y`: DkSequenceLayout<br>`s32 field_14c`: SeqObj | names differ | `y` |

### dk::Sprite (0x198 bytes)

**Merged (5 Dec 2026)** into `src/harata/libdk/sprite_obj.h` (`DkSprite`); see section 3e. The table below is the pre-merge comparison.

vtable D_00347e60, a word at +0xc, a sequence at +0x18.

Views: `DkSpriteLayout` (unit_0014ecb8_structs.hpp, 0x198); `DkSprite` (unit_00153ea0.h, 0x198); `GpSprite` (unit_0027f2b0_structs.hpp, 0x198); `SelectItemSprite` (unit_00288b00_structs.hpp, 0x198); `Spr878` (unit_0028c878_structs.hpp, 0x198); `DkSprite198` (unit_0031b9e0_structs.hpp, 0x198); `DkObj408` (unit_003197d0_structs.hpp, 0x198); `Elem408_321` (unit_00321728_structs.hpp, 0x198); `WmLandingSeq` (unit_002c2228_structs.hpp, 0x198); `Obj2DData` (unit_0028f1e0.hpp, 0x198)

Shared offsets: 8 (names differ at 2, type or sign differs at 4). Offsets named by only one view: 7.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `struct GpBase base`: GpSprite<br>`void * vt`: Spr878<br>`u32 vt`: DkSprite198, DkObj408, Elem408_321<br>`u8[408] b`: WmLandingSeq<br>`u32 vtbl`: Obj2DData | TYPE DIFFERS | `vt` |
| 0xc | `u32 flags`: Spr878<br>`u32 field_c`: DkSprite198, DkObj408, Elem408_321, Obj2DData | names differ | `flags` |
| 0x18 | `struct DkSequenceLayout seq`: DkSpriteLayout, DkSprite198<br>`struct SeqObj seq`: GpSprite<br>`u8[364] seq`: Spr878, Obj2DData<br>`u8[384] sub_18`: DkObj408<br>`u8[384] m18`: Elem408_321 | TYPE DIFFERS | `seq` |
| 0x184 | `s32 field_184`: DkSprite, GpSprite, SelectItemSprite, Spr878, Obj2DData | same | `field_184` |
| 0x188 | `s32 field_188`: DkSpriteLayout, GpSprite, SelectItemSprite, Spr878, Obj2DData<br>`s32 sq_num`: DkSprite | names differ | `sq_num` |
| 0x18c | `u32 parent`: DkSpriteLayout<br>`void * parent`: DkSprite<br>`s32 parent`: GpSprite<br>`u32 field_18c`: Spr878 | TYPE DIFFERS | `parent` |
| 0x190 | `u32 field_190`: DkSpriteLayout, Spr878<br>`s32 field_190`: DkSprite, GpSprite | sign differs | `field_190` |
| 0x194 | `u8 field_194`: DkSpriteLayout, DkSprite, GpSprite, SelectItemSprite | same | `field_194` |

### dk::SpriteMessage / text sprite (0x1b4 bytes)

**Merged (5 Dec 2026)** into `src/harata/libdk/sprite_obj.h` (`DkSpriteMessage`); see section 3e. The table below is the pre-merge comparison.

vtable D_00347e40.

Views: `SpriteMsgData` (unit_0028f1e0.hpp, 0x1b4); `GpTextSprite` (unit_0027f2b0_structs.hpp, 0x1b4); `GLandingItem` (unit_002ca0e0_structs.hpp, 0x1b4); `Elem436_321` (unit_00321728_structs.hpp, 0x1b4)

Shared offsets: 4 (names differ at 2, type or sign differs at 1). Offsets named by only one view: 5.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `struct Obj2DData obj`: SpriteMsgData<br>`struct GpSprite spr`: GpTextSprite<br>`u32 vt`: Elem436_321 | TYPE DIFFERS | `vt` |
| 0x18 | `u8[368] field_18`: GLandingItem<br>`u8[384] m18`: Elem436_321 | names differ | `m18` |
| 0x198 | `u32 field_198`: SpriteMsgData, Elem436_321<br>`u32 text`: GpTextSprite | names differ | `text` |
| 0x1b0 | `s32 field_1b0`: GpTextSprite, GLandingItem | same | `field_1b0` |

### Tz::LaySeq

Views: `LaySeqData` (unit_00288b00_structs.hpp, 0x1b0); `WmLandingEnt` (unit_002c2228_structs.hpp, 0x1b0)

Shared offsets: 0 (names differ at 0, type or sign differs at 0). Offsets named by only one view: 7.


### Tz::LightCur

Views: `LightCur878` (unit_0028c878_structs.hpp, 0x1bc); `WMGlandingLightCur` (unit_002ca0e0_structs.hpp, 0x1bc)

Shared offsets: 1 (names differ at 0, type or sign differs at 1). Offsets named by only one view: 11.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `struct Spr878 base`: LightCur878<br>`void * vtbl`: WMGlandingLightCur | TYPE DIFFERS | `base` |

### Tz::Layout

Views: `LayoutFull` (unit_0023e5d0_structs.hpp, 0xa0); `WMGlandingLayout` (unit_002ca0e0_structs.hpp, 0xa0)

Shared offsets: 3 (names differ at 2, type or sign differs at 1). Offsets named by only one view: 6.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `u32 vtable`: LayoutFull<br>`void * vtbl`: WMGlandingLayout | TYPE DIFFERS | `vtbl` |
| 0x18 | `u8[24] field_18`: LayoutFull<br>`u8[24] image_freeze`: WMGlandingLayout | names differ | `image_freeze` |
| 0x30 | `u8[92] layout`: LayoutFull<br>`u8[112] yi_layout`: WMGlandingLayout | names differ | `layout` |

### dk::COUNTER

Views: `DkCounterLayout` (unit_0014ecb8_structs.hpp, 0x1824); `DkCounter` (unit_0031b9e0_structs.hpp, 0x1800)

Shared offsets: 2 (names differ at 0, type or sign differs at 2). Offsets named by only one view: 13. **Sizes differ:** 0x1800, 0x1824.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `struct DkInfoBaseLayout base`: DkCounterLayout<br>`struct DkPanelHead head`: DkCounter | TYPE DIFFERS | `base` |
| 0x348 | `struct DkSpriteLayout frame`: DkCounterLayout<br>`DkSprite198[13] sprites`: DkCounter | TYPE DIFFERS | `frame` |

### dk::TIMER

Views: `DkTimerLayout` (unit_0014ecb8_structs.hpp, 0x19b0); `DkTimer` (unit_0031b9e0_structs.hpp, 0x199c)

Shared offsets: 2 (names differ at 0, type or sign differs at 2). Offsets named by only one view: 6. **Sizes differ:** 0x199c, 0x19b0.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `struct DkInfoBaseLayout base`: DkTimerLayout<br>`struct DkPanelHead head`: DkTimer | TYPE DIFFERS | `base` |
| 0x1f0 | `DkSpriteLayout[10] digits`: DkTimerLayout<br>`DkSprite198[10] sprites_a`: DkTimer | TYPE DIFFERS | `digits` |

### dk::INFORMATION_WINDOW

Views: `DkInfoWindowLayout` (unit_0014ecb8_structs.hpp, 0x3e0); `DkInfoWindow` (unit_0031b9e0_structs.hpp, 0x3c8)

Shared offsets: 3 (names differ at 0, type or sign differs at 3). Offsets named by only one view: 3. **Sizes differ:** 0x3c8, 0x3e0.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `struct DkInfoBaseLayout base`: DkInfoWindowLayout<br>`u32 vt`: DkInfoWindow | TYPE DIFFERS | `vt` |
| 0x30 | `struct DkSpriteExLayout window`: DkInfoWindowLayout<br>`struct DkSprite198 obj_30`: DkInfoWindow | TYPE DIFFERS | `window` |
| 0x230 | `struct DkSpriteLayout cursor`: DkInfoWindowLayout<br>`struct DkSprite198 sprite_230`: DkInfoWindow | TYPE DIFFERS | `cursor` |

### dk::GET_MUNNY / dk::NEXT_EXP

Views: `DkInfoNumberLayout` (unit_0014ecb8_structs.hpp, 0xb54); `DkNumberPanel` (unit_0031b9e0_structs.hpp, 0xb30)

Shared offsets: 3 (names differ at 0, type or sign differs at 3). Offsets named by only one view: 4. **Sizes differ:** 0xb30, 0xb54.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `struct DkInfoBaseLayout base`: DkInfoNumberLayout<br>`u32 vt`: DkNumberPanel | TYPE DIFFERS | `vt` |
| 0x30 | `struct DkSpriteLayout sprite`: DkInfoNumberLayout<br>`struct DkSprite198 sprite_30`: DkNumberPanel | TYPE DIFFERS | `sprite` |
| 0x1c8 | `DkSequenceLayout[7] digits`: DkInfoNumberLayout<br>`DkSeqElem[7] seqs`: DkNumberPanel | TYPE DIFFERS | `seqs` |

### dk::MISSION_GAUGE

Views: `DkMissionGaugeLayout` (unit_0014ecb8_structs.hpp, 0xb54); `DkMissionGauge` (unit_0031b9e0_structs.hpp, 0xb40)

Shared offsets: 2 (names differ at 0, type or sign differs at 2). Offsets named by only one view: 7. **Sizes differ:** 0xb40, 0xb54.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `struct DkInfoBaseLayout base`: DkMissionGaugeLayout<br>`struct DkPanelHead head`: DkMissionGauge | TYPE DIFFERS | `base` |
| 0x348 | `struct DkSpriteLayout frame`: DkMissionGaugeLayout<br>`DkSprite198[5] sprites`: DkMissionGauge | TYPE DIFFERS | `frame` |

### dk::COMMAND_DRAW

Views: `CmdDrawData` (unit_0013a8b8_structs.hpp, 0x2b8); `DkCommandDraw` (unit_003197d0_structs.hpp, 0x120)

Shared offsets: 2 (names differ at 1, type or sign differs at 1). Offsets named by only one view: 23. **Sizes differ:** 0x120, 0x2b8.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `void * vtable`: CmdDrawData<br>`void * vt`: DkCommandDraw | names differ | `vt` |
| 0x104 | `struct CmdDrawSprite sprite`: CmdDrawData<br>`void * vt_104`: DkCommandDraw | TYPE DIFFERS | `sprite` |

### dk::COMMAND_ONE

Views: `CmdOneData` (unit_0013a8b8_structs.hpp, 0x310); `DkCommandOne` (unit_003197d0_structs.hpp, 0x1b8)

Shared offsets: 2 (names differ at 1, type or sign differs at 1). Offsets named by only one view: 8. **Sizes differ:** 0x1b8, 0x310.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `struct CmdDrawSprite sprite`: CmdOneData<br>`void * vt`: DkCommandOne | TYPE DIFFERS | `vt` |
| 0x1b4 | `u8[344] seq`: CmdOneData<br>`u8[4] sub_1b4`: DkCommandOne | names differ | `seq` |

### dk::LockOn

Views: `LockOnFields` (unit_0013dfb8_structs.hpp, 0x380); `DkLockOn` (unit_003197d0_structs.hpp, 0x1dc)

Shared offsets: 1 (names differ at 0, type or sign differs at 1). Offsets named by only one view: 6. **Sizes differ:** 0x1dc, 0x380.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x1c0 | `u8[448] sub`: LockOnFields<br>`void * vt_1c0`: DkLockOn | TYPE DIFFERS | `sub` |

### dk INFORMATION (0x3cf0 bytes)

Same size; DkObj0034a920 and DkInformation are both destructor views.

Views: `DkInformation` (unit_003197d0_structs.hpp, 0x3cf0); `DkObj0034a920` (unit_0031b9e0_structs.hpp, 0x3cf0)

Shared offsets: 11 (names differ at 0, type or sign differs at 11). Offsets named by only one view: 2.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `struct DkWidgetHead head`: DkInformation<br>`u32 vt`: DkObj0034a920 | TYPE DIFFERS | `vt` |
| 0x394 | `struct DkObj408 m394`: DkInformation<br>`struct DkSprite198 sprite_394`: DkObj0034a920 | TYPE DIFFERS | `sprite` |
| 0x52c | `struct DkObj408 m52c`: DkInformation<br>`struct DkSprite198 sprite_52c`: DkObj0034a920 | TYPE DIFFERS | `sprite` |
| 0x6c4 | `DkObj408[2] a6c4`: DkInformation<br>`DkSprite198[2] sprites_6c4`: DkObj0034a920 | TYPE DIFFERS | `a6c4` |
| 0x9f4 | `DkObj408[2] a9f4`: DkInformation<br>`DkSprite198[2] sprites_9f4`: DkObj0034a920 | TYPE DIFFERS | `a9f4` |
| 0xd24 | `DkObj408[2] ad24`: DkInformation<br>`DkSprite198[2] sprites_d24`: DkObj0034a920 | TYPE DIFFERS | `ad24` |
| 0x1054 | `DkObj408[2] b054`: DkInformation<br>`DkSprite198[2] sprites_1054`: DkObj0034a920 | TYPE DIFFERS | `sprites` |
| 0x1390 | `DkObj848[2] a1390`: DkInformation<br>`DkElem350[2] elems_1390`: DkObj0034a920 | TYPE DIFFERS | `a1390` |
| 0x1a30 | `DkObj412[15] a1a30`: DkInformation<br>`DkElem19c[15] elems_1a30`: DkObj0034a920 | TYPE DIFFERS | `a1a30` |
| 0x3260 | `struct DkObj336 m3260`: DkInformation<br>`u32 vt_3260`: DkObj0034a920 | TYPE DIFFERS | `m3260` |
| 0x33b0 | `DkObj592[4] a33b0`: DkInformation<br>`DkElem250[4] elems_33b0`: DkObj0034a920 | TYPE DIFFERS | `a33b0` |

### object torn down by func_0031b3b8 (0x15a0 bytes)

Same size and destructor family.

Views: `DkWidget3b8` (unit_003197d0_structs.hpp, 0x15a0); `DkObj0034a848` (unit_0031b9e0_structs.hpp, 0x15a0)

Shared offsets: 3 (names differ at 0, type or sign differs at 3). Offsets named by only one view: 1.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `struct DkWidgetHead head`: DkWidget3b8<br>`u32 vt`: DkObj0034a848 | TYPE DIFFERS | `vt` |
| 0x394 | `DkObj412[4] a394`: DkWidget3b8<br>`DkElem19c[4] elems_394`: DkObj0034a848 | TYPE DIFFERS | `a394` |
| 0xa10 | `DkObj592[5] aa10`: DkWidget3b8<br>`DkElem250[5] elems_a10`: DkObj0034a848 | TYPE DIFFERS | `aa10` |

### 0x350-byte sprite element (dk::FACE size)

DkFace is 0x350 and its arrays use stride 848; the others are destructor views of 0x350 elements.

Views: `DkFace` (unit_00153ea0.h, 0x350); `DkObj848` (unit_003197d0_structs.hpp, 0x350); `DkElem350` (unit_0031b9e0_structs.hpp, 0x350); `Elem848_321` (unit_00321728_structs.hpp, 0x350)

Shared offsets: 2 (names differ at 1, type or sign differs at 1). Offsets named by only one view: 7.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `struct DkSprite spr`: DkFace<br>`u32 vt`: DkObj848, DkElem350, Elem848_321 | TYPE DIFFERS | `vt` |
| 0x1a0 | `u8[416] image`: DkFace<br>`u8[432] sub_1a0`: DkObj848 | names differ | `image` |

### 0x19c / 0x250-byte elements

Views: `DkObj412` (unit_003197d0_structs.hpp, 0x19c); `DkElem19c` (unit_0031b9e0_structs.hpp, 0x19c); `DkObj592` (unit_003197d0_structs.hpp, 0x250); `DkElem250` (unit_0031b9e0_structs.hpp, 0x250)

Shared offsets: 2 (names differ at 0, type or sign differs at 0). Offsets named by only one view: 3. **Sizes differ:** 0x19c, 0x250.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `u32 vt`: DkObj412, DkElem19c, DkObj592, DkElem250 | same | `vt` |
| 0xc | `u8[12] sub_c`: DkObj412<br>`u8[20] sub_c`: DkObj592 | same | `sub_c` |

### object with flag word at 0x10c (0x110 bytes)

Views: `Flags10c` (unit_003197d0_structs.hpp, 0x110); `Flags10cObj` (unit_0031e268_structs.hpp, 0x110)

Shared offsets: 1 (names differ at 1, type or sign differs at 0). Offsets named by only one view: 0.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x10c | `u32 flags_10c`: Flags10c<br>`u32 flags`: Flags10cObj | names differ | `flags` |

### big_obj_dtor object, vtable D_0034e8b8 family (0xb0c bytes)

Views: `SeOwner` (unit_0031e268_structs.hpp, 0xb0c); `Obj34e8b8_320` (unit_00320528_structs.hpp, 0xb0c)

Shared offsets: 2 (names differ at 1, type or sign differs at 0). Offsets named by only one view: 4.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `u32 vt`: SeOwner, Obj34e8b8_320 | same | `vt` |
| 0xb08 | `u32 voice_iop_vt`: SeOwner<br>`u32 sub_vt`: Obj34e8b8_320 | names differ | `sub_vt` |

### dk::OctDrawFile

Views: `OctDrawFile@00145600` (unit_00145600_obj.hpp, 0x5378); `OctDrawFile@00147140` (unit_00147140_structs.hpp, 0x5380)

Shared offsets: 2 (names differ at 0, type or sign differs at 2). Offsets named by only one view: 18. **Sizes differ:** 0x5378, 0x5380.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x5370 | `u32 sky_obj`: OctDrawFile@00145600<br>`OctDrawObj * sky_obj`: OctDrawFile@00147140 | TYPE DIFFERS | `sky_obj` |
| 0x5374 | `u32 sky_obj_alt`: OctDrawFile@00145600<br>`OctDrawObj * sky_obj_alt`: OctDrawFile@00147140 | TYPE DIFFERS | `sky_obj_alt` |

### dk::OctDrawFile draw object

Linked into OctDrawFile slot lists.

Views: `OdfNode` (unit_00145600_obj.hpp, 0x120); `OctDrawObj` (unit_00147140_structs.hpp, 0x128)

Shared offsets: 3 (names differ at 1, type or sign differs at 0). Offsets named by only one view: 16. **Sizes differ:** 0x120, 0x128.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0xf8 | `u32 flags`: OdfNode, OctDrawObj | same | `flags` |
| 0x110 | `OdfNode * next`: OdfNode<br>`OctDrawObj * next`: OctDrawObj | same | `next` |
| 0x11c | `u16 draw_index`: OdfNode<br>`u16 group`: OctDrawObj | names differ | `group` |

### dk::Obj2D data

Name clash: two different structs are both called Obj2DData.

Views: `Obj2DData@001391c8` (unit_001391c8_structs.hpp, 0x18); `Obj2DData@0028f1e0.hpp` (unit_0028f1e0.hpp, 0x198)

Shared offsets: 2 (names differ at 1, type or sign differs at 1). Offsets named by only one view: 7. **Sizes differ:** 0x18, 0x198.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `void * vtable`: Obj2DData@001391c8<br>`u32 vtbl`: Obj2DData@0028f1e0.hpp | TYPE DIFFERS | `vtbl` |
| 0xc | `u32 flags`: Obj2DData@001391c8<br>`u32 field_c`: Obj2DData@0028f1e0.hpp | names differ | `flags` |

### kn::FriendPersonality parameter block

FpTuning is the block FpData::param points at, the same block as FpParam.

Views: `FpParam` (unit_00113628_structs.hpp, 0xb0); `FpTuning` (unit_00113fb0_structs.hpp, 0x8c)

Shared offsets: 4 (names differ at 0, type or sign differs at 0). Offsets named by only one view: 10. **Sizes differ:** 0x8c, 0xb0.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x70 | `f32 field_70`: FpParam, FpTuning | same | `field_70` |
| 0x74 | `f32 field_74`: FpParam, FpTuning | same | `field_74` |
| 0x78 | `f32 field_78`: FpParam, FpTuning | same | `field_78` |
| 0x7c | `f32 field_7c`: FpParam, FpTuning | same | `field_7c` |

### Ti::MGJump

Views: `MgJump` (unit_002da040_structs.hpp, 0x8078); `MgJumpObj` (unit_002de3c8_structs.hpp, 0x8078)

Shared offsets: 3 (names differ at 0, type or sign differs at 1). Offsets named by only one view: 6.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x80 | `s32 field_80`: MgJump, MgJumpObj | same | `field_80` |
| 0x8070 | `u32 use_alt_config`: MgJump<br>`s32 use_alt_config`: MgJumpObj | sign differs | `use_alt_config` |
| 0x8074 | `s32 combo_count`: MgJump, MgJumpObj | same | `combo_count` |

### Ti::MGJump settings (func_002dc7c8)

Views: `MgJumpCfg` (unit_002da040_structs.hpp, 0xb8); `MgJumpConfig` (unit_002de3c8_structs.hpp, 0x108); `MGOConfig` (unit_002d4548_structs.hpp, 0x108)

Shared offsets: 11 (names differ at 6, type or sign differs at 0). Offsets named by only one view: 21. **Sizes differ:** 0xb8, 0x108.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `f32 field_0`: MgJumpCfg, MgJumpConfig | same | `field_0` |
| 0x10 | `f32[12] field_10`: MgJumpCfg, MgJumpConfig | same | `field_10` |
| 0x40 | `f32[13] field_40`: MgJumpCfg, MgJumpConfig | same | `field_40` |
| 0x74 | `f32 field_74`: MgJumpCfg, MgJumpConfig | same | `field_74` |
| 0xa0 | `f32 field_a0`: MgJumpCfg, MgJumpConfig<br>`f32 separate_hold_time`: MGOConfig | names differ | `field_a0` |
| 0xa4 | `f32 field_a4`: MgJumpCfg, MgJumpConfig<br>`f32 separate_blend_time`: MGOConfig | names differ | `field_a4` |
| 0xa8 | `f32 field_a8`: MgJumpCfg, MgJumpConfig<br>`f32 separate_speed_end`: MGOConfig | names differ | `field_a8` |
| 0xb4 | `f32 field_b4`: MgJumpCfg, MgJumpConfig | same | `field_b4` |
| 0xcc | `f32 voice_param`: MgJumpConfig<br>`f32 field_cc`: MGOConfig | names differ | `voice_param` |
| 0x100 | `f32 roo_way_b`: MgJumpConfig<br>`f32 field_100`: MGOConfig | names differ | `roo_way_b` |
| 0x104 | `f32 roo_near_dist`: MgJumpConfig<br>`f32 field_104`: MGOConfig | names differ | `roo_near_dist` |

### ppp part manager / state at D_01d9e6e0

Views: `PppPartMng` (unit_001e0cb8_obj.h, 0x150); `PppMng8ac8` (unit_001e8ac8_ppp.h, 0x150); `PppMgr` (unit_001fa1b8_ppp.h, 0xb0); `PppState` (unit_001fb350_obj.h, 0xb0)

Shared offsets: 6 (names differ at 2, type or sign differs at 2). Offsets named by only one view: 26. **Sizes differ:** 0xb0, 0x150.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x30 | `f32[4] s`: PppMgr<br>`f32[4] col_scale`: PppState | names differ | `s` |
| 0x74 | `u8 * first`: PppPartMng, PppMng8ac8 | same | `first` |
| 0x80 | `u32 field_80`: PppPartMng<br>`PppEmit8ac8 * emit`: PppMng8ac8<br>`u8 * tbl`: PppState | TYPE DIFFERS | `tbl` |
| 0x84 | `u8 field_84`: PppPartMng<br>`u8 loop`: PppMng8ac8 | names differ | `loop` |
| 0x85 | `u8 loop_end`: PppPartMng, PppMng8ac8 | same | `loop_end` |
| 0xa8 | `u8 mode`: PppPartMng<br>`u64 flags`: PppMng8ac8, PppMgr, PppState | TYPE DIFFERS | `flags` |

### ppp particle object (0xa4 bytes)

Views: `PppPObj8ac8` (unit_001e8ac8_ppp.h, 0xa4); `PppObj` (unit_001fb350_obj.h, 0xa4)

Shared offsets: 2 (names differ at 0, type or sign differs at 0). Offsets named by only one view: 9.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0xc | `s32 id`: PppPObj8ac8, PppObj | same | `id` |
| 0xa0 | `u8[1] work`: PppPObj8ac8, PppObj | same | `work` |

### global object D_00347f80 (0x18 bytes)

Views: `Sys00347f80` (unit_0031b9e0_structs.hpp, 0x18); `HeapRoot321` (unit_00321728_structs.hpp, 0x18); `U2ca0e0Root` (unit_002ca0e0_structs.hpp, 0x18)

Shared offsets: 1 (names differ at 0, type or sign differs at 1). Offsets named by only one view: 0.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x14 | `Allocator00347f80 * alloc`: Sys00347f80<br>`u32 alloc`: HeapRoot321<br>`U2ca0e0Heap * heap`: U2ca0e0Root | TYPE DIFFERS | `alloc` |

### BAR archive entry

Name clash: BarEntry is 0x10 in areadata.h and 0xc in unit_00288b00_structs.hpp.

Views: `BarEntry@areadata` (areadata.h, 0x10); `YsBarEntry` (motion_obj.h, 0x10); `StdBarEntry` (unit_00197fe0_obj.h, 0xc); `BarEntry@00288b00` (unit_00288b00_structs.hpp, 0xc); `BarEntryView` (unit_003197d0_structs.hpp, 0xc)

Shared offsets: 4 (names differ at 2, type or sign differs at 2). Offsets named by only one view: 1. **Sizes differ:** 0xc, 0x10.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `u16 type`: BarEntry@areadata<br>`u32 field_0`: YsBarEntry, BarEntryView | TYPE DIFFERS | `type` |
| 0x4 | `u32 name`: BarEntry@areadata<br>`u32 field_4`: YsBarEntry, BarEntryView | names differ | `name` |
| 0x8 | `u32 data`: BarEntry@areadata, YsBarEntry<br>`s32 data`: StdBarEntry<br>`u32 field_8`: BarEntry@00288b00, BarEntryView | sign differs | `data` |
| 0xc | `u32 size`: BarEntry@areadata<br>`u32 field_c`: YsBarEntry | names differ | `size` |

### task made by func_00102c18 / TASK_MANAGER__create_thread

task.h TASK is the 72-byte task; the 0x34 views are the thread block.

Views: `TASK` (task.h, 0x48); `YsGameOverTask` (unit_001ada38_structs.hpp, 0x34); `YsU1bTask` (unit_001b2780_obj.h, 0x34); `U1b87a0Task` (unit_001b87a0_obj.h, 0x34); `EvObjTask` (unit_0022d358_structs.hpp, 0x34); `EvTask` (event_layout.hpp, 0x34); `Task2edb38` (unit_002ecdb0_structs.hpp, 0x34); `YsSumTask` (summon_obj.h, 0x34)

Shared offsets: 5 (names differ at 0, type or sign differs at 5). Offsets named by only one view: 8. **Sizes differ:** 0x34, 0x48.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `u32 fn`: TASK<br>`u32 field_0`: YsU1bTask<br>`u8[4] unk_0`: EvTask | TYPE DIFFERS | `fn` |
| 0x4 | `u8 * arg`: YsU1bTask<br>`u32 obj`: EvObjTask<br>`f32 field_4`: EvTask | TYPE DIFFERS | `arg` |
| 0x8 | `u32 field_8`: YsU1bTask<br>`u32 work`: EvObjTask<br>`union EvTask::(unnamed at ./src/sasa/event_layout.hpp:71:5) work`: EvTask | TYPE DIFFERS | `work` |
| 0xc | `s32 which`: EvObjTask<br>`u8[36] unk_c`: EvTask | TYPE DIFFERS | `which` |
| 0x30 | `u32 exit_fn`: TASK<br>`void * field_30`: YsGameOverTask<br>`void (*)(void) finalizer`: YsU1bTask<br>`u32 finalizer`: U1b87a0Task, EvObjTask<br>`void * finalizer`: EvTask<br>`u32 field_30`: Task2edb38<br>`void * end_hook`: YsSumTask | TYPE DIFFERS | `finalizer` |

### sa::EVENT command records

Name clash: EvCmdB is 0xc in unit_0022d358_structs.hpp and 0x12 in event_layout.hpp.

Views: `EvCmd` (unit_0022d358_structs.hpp, 0xc); `EvCmdU` (unit_0022d358_structs.hpp, 0xa); `EvCmdB@0022d358` (unit_0022d358_structs.hpp, 0xc); `EvCmdH` (event_layout.hpp, 0xc); `EvCmdUH` (event_layout.hpp, 0xc); `EvCmdB@event_layout` (event_layout.hpp, 0x12)

Shared offsets: 6 (names differ at 0, type or sign differs at 5). Offsets named by only one view: 1. **Sizes differ:** 0xa, 0xc, 0x12.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `u8[4] unk_0`: EvCmdH, EvCmdUH, EvCmdB@event_layout | same | `unk_0` |
| 0x4 | `s16 start_id`: EvCmd, EvCmdB@0022d358<br>`u16 start_id`: EvCmdU<br>`s16 start`: EvCmdH, EvCmdUH, EvCmdB@event_layout | sign differs | `start` |
| 0x6 | `s16 arg_6`: EvCmd<br>`u16 arg_6`: EvCmdU<br>`s8 arg_6`: EvCmdB@0022d358<br>`s16 field_6`: EvCmdH<br>`u16 field_6`: EvCmdUH<br>`u8 field_6`: EvCmdB@event_layout | TYPE DIFFERS | `arg_6` |
| 0x7 | `s8 arg_7`: EvCmdB@0022d358<br>`u8 field_7`: EvCmdB@event_layout | sign differs | `arg_7` |
| 0x8 | `s16 arg_8`: EvCmd<br>`u16 arg_8`: EvCmdU, EvCmdB@0022d358<br>`u8[4] data_8`: EvCmdH, EvCmdB@event_layout<br>`char[4] name`: EvCmdUH | TYPE DIFFERS | `arg_8` |
| 0xa | `s16 arg_a`: EvCmd<br>`s8 arg_a`: EvCmdB@0022d358 | TYPE DIFFERS | `arg_a` |

### script trap object reference

Name clash: YsTrapRef is defined in two headers.

Views: `YsTrapRef@00171e58` (unit_00171e58_obj.h, 0x8); `YsTrapRef@0018f140` (unit_0018f140_structs.hpp, 0x8)

Shared offsets: 2 (names differ at 0, type or sign differs at 0). Offsets named by only one view: 0.

| Offset | Views (type name: views) | Status | Proposed name |
|---|---|---|---|
| 0x0 | `u32 field_0`: YsTrapRef@00171e58, YsTrapRef@0018f140 | same | `field_0` |
| 0x4 | `YsTrapObj * obj`: YsTrapRef@00171e58<br>`YsBtlObj * obj`: YsTrapRef@0018f140 | same | `obj` |

## 3. Merge plan

### 3a. Rules that keep every merge byte-identical

A struct view only changes the machine code through the type of each field that the code touches, the offsets, `sizeof`, and alignment. So a merge is safe when, for every unit that switches to the shared header:

1. **Every offset the unit uses stays the same.** The compiler checks this: keep (or add) a `typedef char check_...[(offsetof(T, f) == 0x..) ? 1 : -1]` line for every field (most headers already do this).
2. **The field type the unit sees stays the same kind.** These change code and must not be "unified" blindly (they are the `TYPE DIFFERS` / `sign differs` rows in section 2):
   - `f32` vs `u32`/`s32` (`lwc1` vs `lw`), `u8` vs `s8` and `u16` vs `s16` (`lbu`/`lb`, `lhu`/`lh`), signed vs unsigned compares (`slt`/`sltu`) and shifts (`sra`/`srl`).
   - pointer vs `u32` (pointer arithmetic scales by the pointee size; `u32` does not).
   - `u64`/`u128` vs smaller (load width, and the struct's alignment).
   Where two units need different types at one offset, keep one canonical member and let the odd unit cast at the use site, or put an anonymous union of same-size members at that offset (a union does not change layout). Do not change the unit's expression shape while doing so.
3. **`sizeof` and alignment stay the same** wherever the unit uses them (arrays, pool strides, `new`, `memset(.., sizeof)`, stack locals of that type). A canonical struct must have the real class size; a view that was shorter or longer than the class (see "Sizes differ" in section 2) only stays safe if that unit never takes its `sizeof`. Examples found by a quick search for `sizeof` of these views: `unit_00197fe0.cpp`, and the size checks in `unit_0016e8f8_structs.hpp`, `unit_0031b9e0_structs.hpp`, `unit_0014ecb8_structs.hpp`, `unit_00153ea0.h`, `unit_0019fb70_structs.hpp`. Grep each unit before switching it.
4. **One unit per step.** Switch one unit to the shared header, rename its field uses (mechanical, by offset), rebuild that unit only, and compare its object with the old one (`tools/objdiff.py` or a byte compare of `.text`/`.data`). Only then do the next unit. Run the full build and the ELF hash check at the end of each class (not now: make is off while the machine is busy).
5. **Rename clashing names first.** Eight struct names have two layouts (list at the top). Two headers that define the same name cannot be included in one unit, so give each a temporary unit-local name (or put the canonical one in place) before any shared include is added.
6. **Canonical field names:** use the "Proposed name" column from section 2 (the clearest name already in use; `field_<hex>` only where no view knows the use). Keep the old name as a comment for one round so later helpers can follow the history.

### 3b. Canonical header and name per class

Convention already used in the repo: the field layout lives in `<class header>_obj.h` next to the class header (for example `src/yasui/libys/party_obj.h` next to `party.hpp`, `src/harata/libdk/bgobj_data.h` next to `bgobj.hpp`), and the struct is called `<Prefix><Class>`.

| Game class | Canonical header | Canonical struct | Views to fold in (section 2) | Main conflicts to settle first |
|---|---|---|---|---|
| YS::OBJ base (0x0 to 0x9b3) | `src/yasui/libys/obj_obj.h` (new, next to `obj.hpp`) | `YsObj` | 44 views (section 2, first table) | 0x0 vtable typed `u32`, `void**`, `u8*`, `void*`; 0x48c `sheet` typed `u32`, `s32`, `u8*` and three sheet pointer types; 0x140 motion member typed as byte arrays of 20 to 820 bytes and three struct types; 0x80, 0xd4, 0xdc, 0x110, 0x300 typed differently. `YsObj` is also the name of three different views today (`unit_0019ba60_obj.h` 0xb4c, `unit_0019fb70_structs.hpp` 0x158, `unit_001ce6e8_structs.hpp` 0xb78). |
| YS::STDOBJ | `src/yasui/libys/stdobj_obj.h` | `YsStdObj : YsObj` | `StdObj`, `WmObj` (worldmap object on STDOBJ), `WmSymbol` | 0x9b4 to 0x9dc names (`se_bank`, `voice`, `voice_obj`, `se`) |
| YS::BTLOBJ | `src/yasui/libys/btlobj_obj.h` | `YsBtlObj` | `YsBtlObj`, `YsBtlObjAf4`, `UgBtlObj`, `YsSheetOwner`, `YsU1bObj` | sizes 0xaac to 0xb54 seen; real size not yet proven |
| YS::PARTY / FRIEND / PLAYER | keep `party_obj.h`, `friend_obj.h`, `player_obj.h` | `YsPartyObj`, `YsFriendObj`, `YsPlayerObj` | `FriendObj10b978`, `FrObj`, `FpFriend` (kn::Friend), `YsCmdObj`, `Ys1cfPlayer`, `LmPlayer`, `WmPlayer`, `MGOPlayer`, `HmPlayer`, `YsSumObj` | 0x9f4 (`field_9f4`, `target`, `owner`, `mass_effect`), 0xb44 command pointer types |
| YS::PRIZEBOX | `src/yasui/libys/prizebox_obj.h` | `YsPrizeBox` | `YsPrizeBox` only (move it out of `unit_001bc568_obj.h`) | none |
| Ti::MG* objects | `src/taito/mg_obj_obj.h` (next to `mg_obj.hpp`) | `TiMgObj` | `MGObjFields`, `HmObj`, `HmPod`, `HmPo`, `HmGopher`, `MgJumpGimObj`, `MGOPiglet`, `MGOPo` | 0x108 named `flags` here and `flags_108` elsewhere |
| YS::OBJ entry record | `src/yasui/libys/objentry_obj.h` | `YsObjEntry` | `U169ObjEntry`, `YsObjEntry`, `StdObjEntry`, `YsObjInfo` | sizes 0x4a/0x50/0x58/0x60 (partial views); the real size is the stride the entry table uses |
| YS::SHEET | `src/yasui/libys/sheet_obj.h` | `YsSheet` (0x268, the pool element size in `unit_0019fb70_structs.hpp`) | 10 views | 0x0/0x4 `hp`/`max_hp` are `s32` in two views and `u32 field_0/field_4` in two others (sign); 0x25c `owner` typed 4 ways. `YsSheet` in `unit_00185d10_obj.h` is 0x490 bytes, larger than a sheet, and its only fields are at 0x12c and 0x48c; 0x48c is `YS::OBJ.sheet`, so this view may really be a YS::OBJ. Check before merging. |
| YS::MOTION | keep `src/yasui/libys/motion_obj.h` | `YsMotion` (full object, 0x14c+); add `YsObjMotion` for the member at YS::OBJ+0x140 | `YsMotion180`, `Ys1cfMotion` (0x198) into `YsMotion`; `YsTrapMotion`, `YsMotion@0019fb70`, `YsFriendMotion` (0x18), `TsSkateMotion` (0x24) into `YsObjMotion` | the embedded member is 0x14 to 0x28 bytes in different views; `TsSkateMotion` (0x24) runs into 0x160, which other views name `flags_160` |
| YS::PLAYER_COMMAND / FIELD_COMMAND | `src/yasui/libys/playercommand_obj.h` | `YsPlayerCommand` | `YsObjCommand`, `YsCmdPlayer`, `Ys1cfCommand`, `YsPlayerCommand`, `YsTrapCommand`, `WmFieldCommand`, `CmdDrawPlayerCmd` | sizes 0x9ec to 0xab4; field_command (`WmFieldCommand`, 0xa28) may be a subclass |
| YS::COMMAND_ELEM, YS::COMMAND_SLOT | `src/yasui/libys/commandelem_obj.h` | `YsCommandElem`, `YsCommandSlot` | `CmdElem`, `U1b87a0CommandElem`, `YsCmdElem`; `YsCommandSlot`, `YsCmdSlot` | elem sizes 0x10/0x1e/0x30 |
| YS::TARGET | `src/yasui/libys/target_obj.h` | `YsTarget` (0x14) | `FriendTarget10b978`, `YsTarget18f`, `WmTarget`, `WmQuad` (0x10) | 0x0 typed differently |
| YS::VOICE | `src/yasui/libys/voice_obj.h` | `YsVoice` | `StdObjVoice`, `U1ada38Voice`, `YsLimitVoice`, `YsPartyVoice` | size 0x1c vs 0x20 |
| YS::MISSION2D, YS::MISSION_GAUGE | keep `src/yasui/libys/mission_obj.h` | `YsMission2D`, `YsMissionGauge` | `Mission2D`, `Mission2D320`, `YsMission2dHead`; `YsMissionGauge`, `YsLimitGauge` | gauge 0x34 vs 0x30 |
| YS::WINDOW_BASE / OBJ2D / TUTORIAL | `src/yasui/libys/window_obj.h` | `YsWindowBase`, `YsWindowObj2d`, `YsWindowTutorial` | `YsWindowBase`, `WinBaseMembers`, `Win590` (likely); `YsWindowObj2d`, `WinObj2d`; `YsWindowTutorial`, `Win398Inner` (likely) | base size 0xb6c (ctor) vs 0xb70 vs 0xb68 |
| YI::SEQUENCE | `src/ishi/sequence_obj.h` (next to `sequence.hpp`) | `YiSequence` (0x158) | `YiSeq`, `DkSequenceLayout`, `DkSeqElem`, `SeqObj` (0x150, short view), `Seq878` (slot that holds one) | 0x0 vtable typing |
| dk::Sprite, dk::SpriteMessage | `src/harata/libdk/sprite_obj.h` (next to `sprite.hpp`) | `DkSprite` (0x198), `DkSpriteMessage` (0x1b4) | 10 sprite views, 4 text-sprite views | `Obj2DData` in `unit_0028f1e0.hpp` is a 0x198 sprite, not the 0x18 `Obj2DData` of `unit_001391c8_structs.hpp` (rename) |
| Tz::LaySeq, Tz::LightCur, Tz::Layout | `src/tozawa/layseq_obj.h`, `src/tozawa/light_cur_obj.h`, `src/tozawa/layout_obj.h` | `TzLaySeq`, `TzLightCur`, `TzLayout` | `LaySeqData`, `WmLandingEnt`; `LightCur878`, `WMGlandingLightCur`; `LayoutFull`, `WMGlandingLayout` | few shared offsets; merge is mostly a union of fields |
| dk::COUNTER, TIMER, INFORMATION_WINDOW, GET_MUNNY/NEXT_EXP, MISSION_GAUGE | `src/harata/libdk/info_obj.h` (next to `info_base.hpp`) | `DkCounter`, `DkTimer`, `DkInfoWindow`, `DkInfoNumber`, `DkMissionGauge` | the `*Layout` views of `unit_0014ecb8_structs.hpp` and the destructor views of `unit_0031b9e0_structs.hpp` | **sizes differ in every pair** (COUNTER 0x1824 vs 0x1800, TIMER 0x19b0 vs 0x199c, INFORMATION_WINDOW 0x3e0 vs 0x3c8, GET_MUNNY 0xb54 vs 0xb30, MISSION_GAUGE 0xb54 vs 0xb40); settle the real size from the allocation call first |
| dk::COMMAND_DRAW, COMMAND_ONE, LockOn | `src/harata/libdk/command_draw_obj.h`, `src/harata/libdk/lockon_obj.h` | `DkCommandDraw`, `DkCommandOne`, `DkLockOn` | `CmdDrawData`/`DkCommandDraw`, `CmdOneData`/`DkCommandOne`, `LockOnFields`/`DkLockOn` | sizes differ (0x2b8 alloc vs 0x120; 0x310 vs 0x1b8; 0x380 vs 0x1dc): the `unit_003197d0` views are shorter destructor views |
| dk::OctDrawFile | `src/harata/libdk/octfile_obj.h` (next to `octfile.hpp`) | `DkOctDrawFile`, `DkOctDrawObj` | `OctDrawFile` x2, `OdfNode`/`OctDrawObj` | size 0x5378 vs 0x5380 (`unit_00147140_structs.hpp` names `table_count` at 0x537c); 0x5370/0x5374 `u32` vs `OctDrawObj*`; node 0x11c `draw_index` vs `group`; node size 0x120 vs 0x128 |
| kn::FriendPersonality | `src/naka/libkn/friend_personality_obj.h` | `KnFriendPersonality`, `KnFriendPersonalityParam` | `FpData`; `FpParam`, `FpTuning` | param size 0xb0 vs 0x8c |
| Ti::MGJump | `src/taito/mg_jump_obj.h` | `TiMgJump`, `TiMgJumpConfig` (0x108) | `MgJump`, `MgJumpObj`; `MgJumpCfg` (0xb8), `MgJumpConfig` (0x108), `MGOConfig` (0x108, Ti::MGOarashi, same getter shape; check it is the same block) | names at 3 offsets |
| ppp manager / particle object | `src/ryj/ppp_obj.h` | `PppMng` (0x150), `PppPObj` (0xa4) | `PppPartMng`, `PppMng8ac8`, `PppMgr` and `PppState` (0xb0, short views of the same global D_01d9e6e0); `PppPObj8ac8`, `PppObj` | 0xb0 vs 0x150 |
| global D_00347f80, BAR entry, task, event records | `src/common/` or the existing file | `SysRoot`, `BarEntry` (0x10), `TASK_THREAD` (0x34) in `src/global/task.h`, `EvCmd*` in `src/sasa/event_layout.hpp` | see section 2 | `BarEntry` 0x10 vs 0xc; `EvCmdB` 0xc vs 0x12 |

### 3c. Order of merges

Small, two-view, few-user classes first (they prove the method and cost little), then the big families from the inside out (records first, then the objects that point at them).

1. **Rename the eight clashing names** (`YsObj`, `YsSheet`, `YsMotion`, `OctDrawFile`, `Obj2DData`, `EvCmdB`, `BarEntry`, `YsTrapRef`) so no two layouts share a name. Pure renames inside one unit each; no layout change.
2. **dk::OctDrawFile** (2 units: `unit_00145600`, `unit_00147140`). Settle 0x537c / size 0x5380 first.
3. **Small records:** YS::TARGET, YS::COMMAND_SLOT, YS::COMMAND_ELEM, YS::VOICE, YS::MISSION_GAUGE / MISSION2D, YS::WINDOW_OBJ2D, BAR entry, task block, the D_00347f80 root, ppp particle object.
4. **YI::SEQUENCE**, then **dk::Sprite / dk::SpriteMessage** (they embed a sequence), then **Tz::LaySeq / LightCur / Layout** and the **dk info panels** (COUNTER, TIMER, ...), which embed sprites and sequences.
5. **YS::SHEET** (after checking the `unit_00185d10_obj.h` view), then **YS::MOTION** (split the embedded member from the full object).
6. **YS::PLAYER_COMMAND / FIELD_COMMAND.**
7. **YS::OBJ base** (`obj_obj.h`): first only the rows marked `same` and `names differ`; then the `TYPE DIFFERS` rows one at a time; then switch units one by one (the views with the most fields first: `YsPartyObj`, `YsMoveObj`, `YsObjU1c0`, `U169Obj`, `YsU1bObj`, `YsTrapObj`, `YsPlayerObj`).
8. **Subclasses on top of `YsObj`:** STDOBJ, BTLOBJ, PRIZEBOX, PARTY/FRIEND/PLAYER (switch `party_obj.h` to derive from `YsObj`), NPC, summon, worldmap, Ti::MG*.

### 3d. Top merges by value

Value = how many separate views go away times how many units then share one name for the same field.

1. **YS::OBJ base and subclasses**: 44 views in 34 headers; 116 offsets named by two or more views; most-used class in the game code.
2. **YS::SHEET**: 10 views in 9 headers; HP/MP/drive fields named in one view and `field_XXX` in others.
3. **dk::Sprite + YI::SEQUENCE family** (with SpriteMessage, LaySeq, LightCur): 23 views (10 sprite, 5 sequence, 4 text sprite, 2 LaySeq, 2 LightCur) used by about 12 units in the menu and HUD code.
4. **YS::PLAYER_COMMAND**: 7 views, 7 units.
5. **YS::MOTION**: 7 views, 9 users; also fixes the embedded-member vs object confusion.

dk::OctDrawFile is the best first merge to prove the method: two views, two units, one real size question.

### 3e. Merge status (5 Dec 2026)

Each merged class has one definition in its canonical header; the old view structs were deleted and their users renamed
(type names and field names, by offset). Every step was checked with `make -j8` (MATCHED!) and `cmp kh2.elf SLPM_666.75`.

| Game class | Canonical header | Struct | Views folded in (deleted) | Kept, and why |
|---|---|---|---|---|
| YI::SEQUENCE | `src/ishi/sequence_obj.h` | `YiSequence` (0x158), with `SeqKey`, `SeqRange`, `SeqFlagBits` | `SeqObj` (its header `unit_00239988_seq.hpp` was removed), `YiSeq`, `DkSequenceLayout`, `DkSeqElem`, `U250Seq` | `Seq878` (unit_0028c878): a MultiSeq slot that holds a sequence, not a sequence. |
| dk::Sprite | `src/harata/libdk/sprite_obj.h` (included by `sprite.hpp`) | `DkSprite` (0x198) | `dk::SpriteLayout`, `DkSpriteLayout`, `DkSprite` (unit_00153ea0), `GpSprite`, `SelectItemSprite`, `Spr878`, `DkSprite198`, `DkObj408`, `Elem408_321`, `WmLandingSeq`, `Obj2DData` (unit_0028f1e0), `TreasureSpriteBase`, `WmTiSeqObj`, `CmdDrawSprite` | `GpBase` (unit_0027f2b0): the 0x18-byte dk::Obj2D base, also cast onto Tz::Layout there (belongs with `Obj2DData` of unit_001391c8, the dk::Obj2D class). `DkSprite44b8` (unit_002c44b8.h): view for a C file; `sprite_obj.h` is C++ only. Local structs inside .cpp files (for example `W2417_B` in unit_00321728.cpp, with a constructor the match needs) were left alone. |
| dk::SpriteMessage | `src/harata/libdk/sprite_obj.h` | `DkSpriteMessage` (0x1b4) | `dk::SpriteMessageLayout`, `GpTextSprite`, `SpriteMsgData`, `GLandingItem`, `Elem436_321`, `TzSelItem` | `DkSpriteMsg44b8` (C view, as above). |
| dk::Sprite3D | `src/harata/libdk/sprite_obj.h` | `DkSprite3D` | `dk::Sprite3DLayout` | none |
| YS::SHEET | `src/yasui/libys/sheet_obj.h` | `YsSheet` (0x268), with `YsPartyParam`, `YsPartyAbility`, `YsSheetSub12c` (moved from party_obj.h / unit_00185d10_obj.h) | `YsSheet` (unit_0019fb70), `YsPartySheet`, `YsPlayerSheet`, `YsFriendSheet`, `YsFriendSheetObj`, `YsSumSheet`, `DkGaugeSheet`, `YsU1bSheet`, `Ys1cfSheet`, `FrSheet`, and the hp/mp/0x12c part of `YsSheet` (unit_00185d10_obj.h) | `YsSheetMpdrive` (unit_00185d10_obj.h): `YS::SHEET::mpdrive` reads a word at this+0x48c, past the end of a 0x268-byte sheet (0x48c is `YS::OBJ.sheet`, so the function's `this` may really be the object; check when YS::OBJ is merged). `YsSheetOwner` (unit_0019fb70) stays: it is a YS::BTLOBJ view, part of the YS::OBJ merge. |
| YS::OBJ (base part 0x000-0x9b3) | `src/yasui/libys/obj_obj.h` (entry record: `objentry_obj.h`) | `YsObj` (0x9b4), with `YsAct`, `YsActEnt`, `YsObjEntry`; views derive as `struct View : YsObj { fields from 0x9b4 }` | base fields of `U169Obj`, `U170Obj`, `YsObj17c400`, `YsBtlObj`, `YsBtlObjAf4`, `UgBtlObj`, `StdObj`, `YsObj` (unit_0019ba60, now `YsObj19ba60`), `YsObj` (unit_001ce6e8, now `YsObj1ce6e8`), `YsU1bObj`, `U1b87a0Obj`, `WmSymbol` (`YsObj17c400` is now a typedef of `YsObj`); entry views `U169ObjEntry`, `YsObjEntry` (unit_0016e8f8), `StdObjEntry`, `YsObjInfo`, `U170Sub8` | Second pass (5 Dec): `WmPlayer`, `WmObj`, `LmPlayer`, `YsCmdObj`, `YsPrizeBox`, `FpFriend`, `FriendObj10b978`, `FrObj`, `YsNpc`, `YsPartyObj`, `YsPlayerObj`, `YsSumObj`, `YsSheetOwner`, `MGOAnyObj`, `MGOPlayer`, `MGOPiglet`, `MGOPo` and `MGObjFields` now derive from `YsObj` too (30 views in all). Third pass (5 Dec): `YsFriendObj`, `Ys1cfPlayer`, `YsTrapObj`, `TsSkateObj` and `U1ada38Obj` derive from `YsObj` too. Their own YS::MOTION structs (`YsFriendMotion`, `Ys1cfMotion`, `YsTrapMotion`, `TsSkateMotion`) and `U1ada38ObjSub670` stay as typed views reached through a cast of `&obj->motion` / `&obj->attach_node`; plain fields became the base names (`motion_id`, `motion_4`, `flags_160`, `movement`). `YsObjU1c0` and `YsMoveObj` derive from `YsObj` too: they read 0x600 as 64 bits, and a `u64` member would make `YsObj` 8-aligned and change its size, so those two reads are `*(u64*)&o->flags_600` / `*(s64*)&o->flags_600`. Every YS::OBJ view in section 1a now derives from `YsObj` (`MgYsObj` in unit_002de3c8_structs.hpp, a short partial view, is left). `HmObj`, `HmPod`, `HmPo`, `HmGopher`, `HmPlayer` and `MgJumpGimObj` now derive from `YsObj` as well (HM_OBJ_FIELDS holds only 0x9b4..0xb14; `flags` -> `flags_108`, `entry` -> `mg_entry`). Offsets that views typed differently are unions in `obj_obj.h` (suffix `_u`, `_s`, `_f`, `_p`, `_w` or the view name). |
| YS::MOTION | `src/yasui/libys/motion_obj.h` (included by `obj_obj.h`; no longer includes `party_obj.h`, so motion.cpp, player.cpp and unit_001b2780.cpp include `party_obj.h` themselves) | `YsMotion` (0x198), with `YsMotionReq`, `YsMotionList`, `YsMotionSe` (moved from unit_00180408_structs.hpp), `YsBarEntry`; `YsObj` gains `YsMotion motion_obj` in its 0x140 union (YsObj stays 0x9b4, align 4) | `YsMotion180` and `YsMotionOwner180` (header `unit_00180408_structs.hpp` removed; the owner is now `YsObj::motion_obj`), `Ys1cfMotion` (`callback_194` -> `on_end`), `YsTrapMotion`, `YsMotion` (unit_0019fb70, `motion_id` -> `cur`), `YsFriendMotion` (`field_14` -> `cur`), `TsSkateMotion` (`id` -> `cur`; 0x20 `flags` is `anmatr_20`), `MgYsMotion` (unit_002de3c8, `field_14`/`field_30` -> `cur`/`time`); users that cast `&obj->motion` now use `&obj->motion_obj` | Byte-array `motion[...]` members of partial YS::OBJ views that do not derive from `YsObj` (`YsObj19fb70` keeps `u8 motion[0x18]` so its size does not change; `MgYsObj`, unit_002d96d8, unit_001855e0, unit_0017bf40, unit_00195d00, unit_00188848, unit_002c10e0) stay as they are: they belong to the YS::OBJ merge of those views. |
| YS::PLAYER_COMMAND / FIELD_COMMAND | `src/yasui/libys/playercommand_obj.h` | `YsPlayerCommand` (0xab4), with `YsCmdSlot`, `YsCmdMenu`, `YsCmdPad`, `YsCmdOverride` (moved from unit_001bc568_obj.h) and `WmCmdSlot` (YS::RECOM view at 0x9f8, moved from unit_002c53c8_obj.h); unions at 0x8 (`field_8`/`field_8b`,`field_9`), 0x8c0 (`sp`/`sp_u32`), 0x9e0 (`obj`/`owner`), 0x9e8 (`stack`/`stack_u32`/`stack_u8`), 0x9f8 (`slot`/`field_9f8`..`field_a24`) | struct bodies deleted, names kept as `typedef YsPlayerCommand X`: `YsObjCommand`, `YsCmdPlayer`, `Ys1cfCommand`, `YsTrapCommand`, `WmFieldCommand`, `CmdDrawPlayerCmd`, `WmActCmd` (unit_002c10e0); `YsPlayerCommand` moved out of player_obj.h; `YsAnmObj::command` (unit_00188848) now points at it. Renames: `flags_8`->`field_8`, `flags_20`->`flags`, `field_9e8`->`stack_u8`, `menus`->`stack_u32`, `cur`->`sp_u32`, `menu_67c`->`&menu[14]`, Wm `menu`->`&menu[10]`, Wm `field_c` (u8[]) -> `&field_c`. Ys1cfCommand's `aligned(16)` on `field_a30` dropped (matches without it). | `YsAnmFlags` stays (still the view of the object at YS::OBJ+0xc). Untyped `void*`/`u8*`/`s32` members at +0xb44 (YsU1bObj, StdGlobal34e948, LmPlayer, TsSkateObj) left as they are. |
| dk::OctDrawFile | `src/harata/libdk/octfile_obj.h` | `DkOctDrawFile` (0x5380), `DkOctDrawObj` (0x128), `DkOctSlot` (0x30), `DkOctDrawEntry` (0x8) | `OctDrawFile`, `OdfNode`, `OdfSlot`, `OdfDrawEntry` (header `unit_00145600_obj.hpp` removed); `OctDrawFile`, `OctDrawObj`, `OctDrawGroup` (unit_00147140_structs.hpp, which now holds only `DkScreenOffset`) | none. Local structs in unit_00147140.cpp (`Mgr`, `NodeW`, `W1790Node`, ...) were left alone. |
| YS::TARGET | `src/yasui/libys/target_obj.h` | `YsTarget` (0x14), with `YsTargetTail` (the 16 bytes after `obj`) | `FriendTarget10b978`, `YsTarget18f`, `WmTarget`, `WmQuad` | `WmTargetSrc` (unit_002c53c8_obj.h): a wrapper `{ u32 f0; YsTarget r; }`, not a target. The class with methods stays in `target.hpp` (`YS::TARGET`, m_ names); flat word arrays in `YsRcSearcher` / `YsRecom` (unit_0019ba60_obj.h) left as they are. |
| YS::COMMAND_ELEM, YS::COMMAND_SLOT | `src/yasui/libys/commandelem_obj.h` | `YsCommandElem` (0x30), `YsCommandSlot` (0xc) | `CmdElem`, `U1b87a0CommandElem`, `YsCmdElem`; `YsCommandSlot` (unit_0019ba60), `YsCmdSlot` | `YsRcSearcher.slot` (unit_0019ba60_obj.h) is still a `u16` start of a slot inside a flat view. |
| YS::VOICE | `src/yasui/libys/voice_obj.h` | `YsVoice` (0x20) | `StdObjVoice`, `U1ada38Voice`, `YsLimitVoice`, `YsPartyVoice` | none |
| YS::MISSION2D, YS::MISSION_GAUGE | `src/yasui/libys/mission_obj.h` (no longer includes `party_obj.h`; mission.cpp includes it itself) | `YsMission2D` (0x2c), `YsMissionGauge : YsMission2D` (0x34), with `YsMissionPartFlags` (moved from unit_001d7458_mission.hpp) | `Mission2D320` and `Mission34_320` (unit_00320528), `YsMission2dHead` and `YsMissionGauge` (unit_001d7458_mission.hpp), `YsLimitGauge` (unit_001b2780_obj.h; YS::LIMIT grows to 0xdc, no unit takes its size) | `Mission2D` (unit_001d14e0_structs.hpp) stays as a subclass view `struct Mission2D : YsMission2D` (0x40): it overlays MISSION_COUNT, MISSION_GAUGE and COMBOCOUNTER words 0x2c..0x3c. `YsMissionTimer/Count/Watch/Combo` (unit_001d7458_mission.hpp) not merged (other classes). |
| YS::WINDOW_BASE / OBJ2D / TUTORIAL | `src/yasui/libys/window_obj.h` (moved from unit_001abb28_structs.hpp, with `YsWindow`, `YsCursor`, `YsTurnPage`, `YsWinTail`, `YsWinTutorialPart`, `YsMessageDraw`, `YsWord`) | `YsWindowBase` (0xb6c), `YsWindowTutorial` (0x1230), `YsWindowObj2d` (0x1c) | `Win590`, `Win398Inner` (unit_0031e268_structs.hpp), `WinObj2d`, `WinBaseMembers` (unit_0031f2f8_structs.hpp). Old byte members map to `turnpage.seq` (m1e4), `turnpage.cursor` (select), `turnpage.cursor.seq` (m350), `tail.seq` (m4b0), `anime` (items), `frame.vt` (seq_vt), `YsWindowTutorial::part` / `part.seq` / `items` (field_b6c, mb78, items2). The destructors' end-of-array pointer `sizeof(Win590)` (0xb68) is now `offsetof(YsWindowBase, anime_count)`. | none |
| dk::COUNTER, TIMER, INFORMATION_WINDOW, GET_MUNNY/NEXT_EXP, MISSION_GAUGE | `src/harata/libdk/info_obj.h` | `DkCounter` (0x1824), `DkTimer` (0x19b0), `DkInfoWindow` (0x3e0), `DkInfoNumber` (0xb54), `DkMissionGauge` (0xb54), with `DkInfoBase` (dk::INFO_BASE, 0x30), `DkPanelBase30` (0x20 second base at 0x30) and `DkSpriteExLayout` (moved) | `DkInfoBaseLayout`, `DkTimerLayout`, `DkCounterLayout`, `DkInfoWindowLayout`, `DkInfoNumberLayout`, `DkMissionGaugeLayout` (unit_0014ecb8_structs.hpp, which now only includes info_obj.h); `DkPanelBase0`, `DkPanelHead`, `DkCounter`, `DkTimer`, `DkInfoWindow`, `DkNumberPanel`, `DkMissionGauge` (unit_0031b9e0_structs.hpp). Sizes are the *Layout sizes (the destructor views stopped short; no unit takes `sizeof`). Renames: `head.base0` -> `base`, `head.base30`/`head.field_50` -> `base30`/`field_50`, `sprites_a` -> `digits`, `sprite_30` -> `sprite`, `obj_30` -> `window.sprite`, `sprite_230` -> `cursor`, number/window `vt`/`field_c` -> `base.vt`/`base.field_c`; COUNTER `frame`/`alert` -> `sprites[0]`/`sprites[1]` (digit rows are `sprites[2..6]`, `[7..11]`), MISSION_GAUGE `frame`/`alert` -> `sprites[0]`/`sprites[4]`. | none (`DkRadar` in unit_0015bab8_structs.hpp now embeds `DkInfoBase`). |
| Tz::LaySeq | `src/tozawa/layseq_obj.h` | `TzLaySeq : DkSprite` (0x1b0) | `LaySeqData` (unit_00288b00; `field_18c`/`field_190` -> the DkSprite names `parent`/`parent_seq`), `WmLandingEnt` (unit_002c2228, was `u8 b[432]`; `ent_x[i].b` -> `(u8*)&ent_x[i]`) | none |
| Tz::LightCur | `src/tozawa/light_cur_obj.h` | `TzLightCur : DkSprite` (0x1bc) | `LightCur878` (unit_0028c878; `base.anim`/`base.flags` -> `anim`/`flags`), `WMGlandingLightCur` (unit_002ca0e0; `vtbl` -> `vt`, `field_18` -> `(u8*)&seq`); also `WmLanding::obj_36c` (unit_002c2228, same ctor func_0028d140), now `TzLightCur light_cur` | `W1709LightCur` (local struct inside unit_002588e8.cpp, `s32 item` at 0x18c) left alone. |
| Tz::Layout | `src/tozawa/layout_obj.h` | `TzLayout` (0xa0; dk::Obj2D words at 0x0-0x17, `image_freeze` 0x18, `layout` 0x30 (0x5c bytes), `num`, `nextNum`, `changed`, `shown_num`) | `LayoutFull` (unit_0023e5d0; `field_c` -> `flags`), `WMGlandingLayout` (unit_002ca0e0; `vtbl` -> `vt`, `field_c` -> `&flags`, `yi_layout` -> `layout`), `LayoutLayout` (tozawa/layout.hpp, used by Layout::getNum/getNextNum); also the flat fields at WmLanding+0x1c (`vtable_1c`, `obj_28`, `image_freeze`, `layout`), now `TzLayout layout` | `W1709Layout` (local in unit_002588e8.cpp, opaque) left alone. |
| dk::COMMAND_DRAW | `src/harata/libdk/command_draw_obj.h` | `DkCommandDraw` (0x2b8; Obj2D words 0x0-0x17, `DkSprite sprite` at 0x104) | `CmdDrawData` (unit_0013a8b8; `vtable` -> `vt`, `field_c` -> `flags`), `DkCommandDraw` (unit_003197d0 destructor view, 0x120; `vt_104` -> `sprite.vt`, `sub_11c` -> `(u8*)&sprite.seq`) | none |
| dk::COMMAND_ONE | `src/harata/libdk/command_draw_obj.h` | `DkCommandOne` (0x310; `DkSprite sprite`, second sequence `u8 seq[0x158]` at 0x1b4) | `CmdOneData` (unit_0013a8b8; `CmdOnePool::e` now `DkCommandOne[36]`), `DkCommandOne` (unit_003197d0, 0x1b8; `vt` -> `sprite.vt`, `sub_18` -> `(u8*)&sprite.seq`, `sub_1b4` -> `seq`) | `seq` stays a byte array (unit_0013a8b8 passes it as `void*`). |
| dk::LockOn | `src/harata/libdk/lockon_obj.h` | `DkLockOn` (0x380; `DkSprite sprite`, `s32 field_1b0`, `u32 field_1b4`, second `DkSprite sub` at 0x1c0) | `LockOnFields` (unit_0013dfb8; `scale` -> `sprite.field_180`), `DkLockOn` (unit_003197d0, 0x1dc; `vt`/`vt_1c0`/`sub_18`/`sub_1d8` -> `sprite.vt`/`sub.vt`/`sprite.seq`/`sub.seq`); `LockOnPoolFields::elems` now `DkLockOn[9]` | Not built on `DkSprite3D`: that struct is 0x1b4 with `u32 field_1b0`, and LockOn reads 0x1b0 as signed (`(f32)` conversion). |
| ppp part manager | `src/ryj/ppp_obj.h` | `PppMng` (0x150), with `PppEmit` (0x10, was `PppEmit8ac8`) | `PppPartMng` (unit_001e0cb8; `field_84` -> `loop`), `PppMng8ac8`, `PppMgr` (unit_001fa1b8, 0xb0; `s` -> `col_scale`), `PppState` (unit_001fb350, 0xb0); type names replaced in all users (19 .cpp files, 8 headers) | Unions: 0x80 `emit` (`PppEmit*`) / `tbl` (`u8*`) / `field_80` (`u32`); 0xa8 `flags` (`u64`) / `{ mode, stop }` (u8, unit_001e0cb8). PppMng is now 8-aligned for unit_001e0cb8 too; no unit changed. |
| ppp particle object | `src/ryj/ppp_obj.h` | `PppPObj` (0xa4 + work areas) | `PppPObj8ac8`, `PppObj` (unit_001fb350; `field_4` -> `owner_p`; `field_9d` added), `PppPObj` (unit_001fa1b8, 0x10 short view with only `id`) | `PppPObjC` (batch_w3853b_nsa.h): view for a C file; `ppp_obj.h` is used from C++ only. |
| kn::FriendPersonality | `src/naka/libkn/friend_personality_obj.h` (included by unit_00113628/00114a90 structs and `kn/friend_personality.hpp`) | `KnFriendPersonality` (0x14), `KnFriendPersonalityParam` (0xb0), with `FpMoveRange` and `KnChickenLittle : KnFriendPersonality` (0x14..0x34: `flags`, `lockon`) | `FpData`, `FpParam` (unit_00113628_structs.hpp), `FpTuning`, `FpMoveRange` (unit_00113fb0_structs.hpp), `FriendPersonalityHead` (unit_00114a90_structs.hpp), `KnFriendPersonality` (kn/friend_personality.hpp), `kn::FriendPersonalityLayout` (naka/libkn/friend_personality.hpp). Renames: `vt` -> `vtbl`, `field_c` -> `action_tbl_size` (`s32`, was `u32`), `field_10`/`vt2` -> `action_tbl` (`s32`); setObj stores `(u32)v`. The param block is 0xb0 (FpTuning's 0x8c stopped at `away_distance`). | none (`FpFriend`, `AbilityItemEntry`, `FrSaveRam`, `KnCameraView` are other classes). |
| Ti::MGJump | `src/taito/mg_jump_obj.h` (included by `mg_jump.hpp` and unit_002da040_structs.hpp) | `TiMgJump` (0x8078; new `s32 config` at 0x70 from `MGJumpLayout::configValue`), `TiMgJumpConfig` (0x108) | `MgJump`, `MgJumpCfg` (unit_002da040_structs.hpp), `MgJumpObj`, `MgJumpConfig` (unit_002de3c8_structs.hpp), `Ti::MGJumpLayout` (mg_jump.hpp). 0x8070 is `s32` (MgJump had `u32`; only tested and set to 0/1). | `MGOConfig` (unit_002d4548_structs.hpp): not the same block. `Ti::MGOarashi::config` (0x2d1878) returns `this+0x64` of Ti::MGOarashi, `Ti::MGJump::config` (0x2dc7c8) returns `this+0x70` of Ti::MGJump (where MGJump has `fov` at 0x64); 0xac is a tornado timer there and `freeze_time` here. Same size 0x108, probably the common minigame settings file format, different data. |
| BAR archive entry | `src/common/bar_entry.h` (included by `areadata.h`, `motion_obj.h`, unit_00197fe0_obj.h, unit_00288b00_structs.hpp, unit_003197d0_structs.hpp) | `BarEntry` (0x10: `type`, `field_2`, `name`, `data`, `size`) | `BarEntry` (areadata.h, moved), `YsBarEntry` (motion_obj.h), `StdBarEntry` (unit_00197fe0_obj.h; `data` was `s32`), `BarEntry` (unit_00288b00_structs.hpp, 0xc), `BarEntryView` (unit_003197d0_structs.hpp and a local copy in unit_001ada38.cpp); `field_8` -> `data`. The 0xc views stopped after `data`; no unit takes their size. | none |
| task (TASK_MANAGER__create_thread / func_00102c18) | `src/global/task.h` | `TASK` (72 bytes). The 0x34 views were this task, not a separate thread block: 0x30 is `TASK::exit_fn` (the hook TASK__finish calls). `exit_fn` is now the 0x30 union `finalizer` (`u32`) / `finalizer_p` (`void*`) / `finalizer_fn` (`void (*)()`); `user[8]` at 0x04 is a union with the named words `arg`/`obj`/`arg_s`/`arg_f` (0x04), `work`/`work_p`/`work_f`/`work_fp`/`work_obj` (0x08), `which` (0x0c) | `YsGameOverTask` (`field_30` -> `finalizer_p`), `YsU1bTask` (`field_8` -> `work`, `finalizer` -> `finalizer_fn`), `U1b87a0Task`, `EvObjTask` (`arg` -> `arg_s`), `EvTask` (`field_4` -> `arg_f`, `work.f/.p/.obj/.fp` -> `work_f/_p/_obj/_fp`, `finalizer` -> `finalizer_p`), `Task2edb38` (`field_30` -> `finalizer`), `YsSumTask` (`end_hook` -> `finalizer_p`) | Local `struct TASK` views inside .cpp files (unit_001391c8, unit_00196ca8, unit_002ef8d0, bgobj.cpp) left alone: those units do not include task.h. |
| global D_00347f80 (dk_obj2d_heap) | `src/common/sysroot.h` | `SysRoot` (0x18; 0x14 union `alloc` (`SysAllocator*`) / `alloc_u` (`u32`)), `SysAllocator` (0x0 union `vt` / `vtbl`), `SysAllocatorVt` | `Sys00347f80`, `Allocator00347f80`, `Allocator00347f80Vt` (unit_0031b9e0_structs.hpp), `HeapRoot321`, `AllocVt321` (unit_00321728_structs.hpp; `alloc` -> `alloc_u`, AllocVt321's `u32 free` read through a function-pointer cast, same code), `U2ca0e0Root`, `U2ca0e0Heap` (unit_002ca0e0_structs.hpp; `heap` -> `alloc`) | Local holder views in .cpp files (`Holder259` in unit_002588e8, `Holder` in unit_002c9998) not touched. |
| YS::STDOBJ | `src/yasui/libys/stdobj_obj.h` | `YsStdObj : YsObj` (0x9f4: `se_bank` / `se_bank_p` union, `voice`, `voice_obj`, `se[2]`), with `YsSingletonSe` (old `StdObjSe`) | the STDOBJ part of `StdObj`; `WmObj` (unit_002c53c8_obj.h) and `WmSymbol` (unit_002bebd0_structs.hpp; its constructor calls YS__STDOBJ__STDOBJ_base) now derive from `YsStdObj`. Size 0x9f4: WmObj has its own field at 0x9f4, and the STDOBJ destructor only tears down the voice and the two SE nodes. | `StdObj` (unit_00197fe0_obj.h) stays as `struct StdObj : YsStdObj` with `flags_abc` (0xabc) and `owner` (0xaf8): STDOBJ code (call_se, special commands) reads these subclass fields. `SeOwner` (unit_0031e268_structs.hpp, big_obj_dtor view, does not derive from YsObj) left. |
| YS::BTLOBJ | `src/yasui/libys/btlobj_obj.h` | `YsBtlObj : YsStdObj` (0xb44, size of the old view; real size not proven). Unions: 0xaa8 `field_aa8` / `group_id`, 0xabc `field_abc[3]` (`s32`) / `mask_abc[3]` (`u32`), 0xae4 `field_ae4` (`u8*`) / `attacker` (`u32`); new `field_ae8`, `field_aec`, `field_af4` | `YsBtlObj` (moved out of unit_00185d10_obj.h), `YsBtlObjAf4` (unit_0018f140_structs.hpp; `U18F_AF4` now uses YsBtlObj), `UgBtlObj` (now `typedef YsBtlObj UgBtlObj`); `YsSheetOwner` (0xb54, `field_b50`) and `YsU1bObj` (0xb50, `field_b44`, `field_b4c`) now derive from `YsBtlObj` (YsU1bObj `field_9b4` -> `se_bank_p`, `field_9f4` -> `target`) | none |
| YS::PRIZEBOX | `src/yasui/libys/prizebox_obj.h` (included by unit_001bc568_obj.h) | `YsPrizeBox : YsObj` (0x9f0) | moved out of unit_001bc568_obj.h unchanged | none |

Type conflicts and how they were settled (all checked by the match):
- YsMission2D 0x0 is a union `vt` (`void*`) / `vtbl` (`u32`, old `vt_word`); 0x4 `field_4` / `field_4p`; 0xc..0x2c is a union of `sub_c[0x20]` (sub-object built by func_00320400) and the named words; 0xc is `flags` (`YsMissionPartFlags`) / `flags_w` (`u32`, old Mission2D::flags and YsLimitGauge::field_c). `field_8` must stay outside any union: as a member of a union of structs unit_00320528's store order changed (21 bytes in `__sti___11_mission_cpp_fcee223a`), so YsLimitGauge's `image[2]` became `field_4` / `field_8`.
- YsWindow 0x0 and YsWindowObj2d 0x0 are unions `vt` (`void*`) / `vt_u` (`u32`); YsWindowObj2d 0x18 is `window` (`YsWindow*`) / `child` (`u32`, unit_0031f2f8).
- DkInfoBase 0x0 is a union `vtbl` (`void*`, unit_0014ecb8 / unit_0015bab8) / `vt` (`u32`, the constructors and destructors of unit_0031b9e0); 0xc `field_c` is `s32` (DkPanelBase0 had `u32`, only zero stores).
- dk::Sprite 0x0 `vt` is `u32*`; 0x18c `parent` and 0x190 `parent_seq` are `u32` (views had `void*`, `s32`, `u8*`); 0xc `flags` is `u32` (one view had `s32`). No unit changed.
- dk::SpriteMessage 0x19c, 0x1a0, 0x1ac, 0x1b0 are `s32` (dk::SpriteMessageLayout had `u32`; 30 users still match).
- Views that typed the sequence as a byte array now take `(u8*)&s->seq` where the code passes it to a `u8*`/`u32*` parameter (26 places); the code is the same.
- YiSequence 0x10 is `draw_flags` (old `DkSequenceLayout::flags`); 0xb8 is the `flags` union (`flags.w` for the old `flags_b8` / `U250Seq::flags`).
- YsSheet 0x244 and 0x25c are unions: `partram` (`YsPartyParam*`) / `partram_bytes` (`u8*`, unit_0019fb70 and unit_00265580 index it by byte; using the typed pointer there changed the code), `owner` (`u8*`) / `owner_obj` (`YsSheetOwner*`, unit_0019fb70). hp/max_hp/mp/max_mp are `s32` (three views had `u32`; no unit changed).
- dk::Sprite 0x4 to 0x14 now carry the dk::Obj2D names (`next`, `next_queue`, `group`, `task`) from `Obj2DData` in unit_001391c8_structs.hpp.
- dk::OctDrawFile size is 0x5380 (dk__Octree__create allocates 0x5380); 0x537c is `table_count`, 0x5378 unknown. 0x5370/0x5374 are `DkOctDrawObj*` (unit_00145600 now casts the `u32` it stores). unit_00147140's `groups[]` at 0x4364 was the `flags` half of `draw_list[]` at 0x4360, so `groups[0].flags` became `draw_list[0].flags`. Draw object 0x11c is `draw_index` (old `OdfNode::draw_index` / `OctDrawObj::group`), 0x11f is `table_slot` (old `OctDrawObj::slot`, renamed so it does not clash with the `u16 slot` at 0x118). The old `field_1b0` byte array is now `field_1b0[0xc0]` + `frustums[0x500]` so `n_occl` at 0x770 can sit beside it.
- YsTarget 0x4 is a union: `tail` (`YsTargetTail`, unit_002c53c8 copies it as one struct) / `field_4`, `field_8`, `id` (0xc, old `YsTarget18f::field_c`), `field_10`.
- YsCommandElem 0xc `flags` is `s32` (unit_001b87a0 had `u32 flags_c`, only tested with masks; no unit changed); 0x2 is `kind`. YsCommandSlot takes the `YsCmdSlot` layout and names (`flags`, `id`, `state`, `u32 field_8`), so it is now 4-aligned (unit_0019ba60's view was 2-aligned); no unit changed.
- YsVoice 0x1c is a union `data` (`void*`, unit_00197fe0 needs a pointer store) / `bank` (`s32`, party). 0x4 is `active`, 0x18 `field_18` (from U1ada38Voice).

### 3f. Per-function namespace copies folded (18 Dec 2026)

A unit split into one namespace per function often had the same view struct copied into each namespace. Where every copy
was textually identical (checked by script; layouts from `-fdump-record-layouts`), the copies were deleted and one
definition was put at file scope above the first of those namespaces (plus forward declarations); the namespaces now find it by
normal lookup. Layouts and sizes are unchanged; full build MATCHED! and `cmp kh2.elf SLPM_666.75` clean.
The full list of duplicate groups found that day is in the coordination repo (`experiments/struct_dups_1218.md`).

| Unit | Structs (copies removed) | Probably |
|---|---|---|
| unit_002c6eb8.cpp | `W1722LayFile`, `W1722Sprite`, `W1722SpriteMsg`, `W1722Lay`, `W1722Menu` (2 each) | dk::Sprite (0x198) / SpriteMessage / Tz::Layout (0xa0) views; W1722Sprite and W1722SpriteMsg folded into `DkSprite`/`DkSpriteMessage` on 19 Dec (3g) |
| unit_002c87f8.cpp | `W2c90c8` (2) | dk::Sprite view (0x198, `parent` typed `W2c90c8*`); replaced by `DkSprite` on 19 Dec (3g) |
| unit_001900d0.cpp | `W1655QW`, `W1655Prm`, `W1655ObjVt`, `W1655Obj` (0x58c), `W1655Tgt`, `W1655Elem`, `W1655Hit` (3 each, plus 3 forward declarations) | |
| unit_0019fb70.cpp | `W1635Gauge`, `W1635Drive`, `W1635SheetData`, `W1635Obj`, `W1635Sheet` (2-4 each) | `W1635Sheet` (0x264) is a short YS::SHEET view (data@0x244 = `YsSheet::partram`, owner@0x25c); not folded into `YsSheet` because of the size |
| unit_00222aa8.cpp | `PrtReq` (3) | |
| unit_001cf0b0.cpp | `W8008Vt`, `W8008Sub`, `W8008Obj` (2-4 each) | |
| unit_0010ef48.cpp | `E1882` (3) | |

Tried and left alone: `MotHeader`/`MotPose`/`MotCtx`/`MotVec` in unit_00128480 (one of the 3 copies differs), `Node139` (unit_001391c8),
`W1633Sprite` (unit_00153ea0) (copies differ); `W8009Pool` (unit_001d9d00) uses the namespace-local `W8009Al`.
Cross-name candidates still open (YS::PLAYER views `Ys1cfPlayer`/`LmPlayer`/`YsU1bObj` vs `YsPlayerObj`; dk::Sprite local views) are listed in that experiment file.

**Batch 2 (18 Dec 2026, later).** The same fold, done by script (`tools/hoist_dups.py` in the coordination repo) over every
.cpp: 360 more groups in 131 units. Rules: (1) a struct is folded when at least two of its in-file copies are identical once
comments and whitespace are ignored; the copy with the longest text (most comments, including the `//` lines directly above it)
is kept. (2) If some copies differ, only the identical majority is folded (33 groups); a namespace with a different copy keeps it,
and its local definition hides the file-scope one. (3) A struct is skipped if its body names a type, typedef, macro or
`extern` declared inside a namespace (found by a check plus a compile of each file; the offending struct is dropped and the
file retried). Field names were never changed: copies that differ, including copies that only name fields differently, were
left apart. unit_002cac58.cpp was left alone (error outside the moved block). Full build MATCHED!, `cmp` clean.

Folded structs, by unit (file-scope block starts with `// shared by the functions below`):
- batch_wcx.cpp: V4 E344 S151 B32 M4 E12 S20 Seg S10 E56 S36 NoTail T96 E6
- unit_00108068.cpp: GifTag Pkt
- unit_0010b978.cpp: VecD
- unit_0010ef48.cpp: E1882 C1882 L1882 M1882 S1882
- unit_00113fb0.cpp: Ent2364 Tbl2364 Own2364
- unit_00114a90.cpp: VecD
- unit_001178b8.cpp: Q NoTail
- unit_0011b3f8.cpp: NM269
- unit_0011c128.cpp: VecD NoTail
- unit_00127f40.cpp: E64 H3 P3
- unit_00128480.cpp: MotVec MotExpr MotConstraint MotHeader
- unit_0013a8b8.cpp: Pair8
- unit_00142c90.cpp: VecD NoTail
- unit_00144450.cpp: Box
- unit_0014b838.cpp: Spr ParamEnt ParamObj
- unit_00153ea0.cpp: W1632Seq W1632Sprite W1633Owner2
- unit_001614e8.cpp: Fade Q Pair V
- unit_00169f98.cpp: Vec4
- unit_0016c770.cpp: W1809HeapVt W1809Heap W1809InfoC8 W1809RefC8 W1809ObjC8 VObj Obj Arg
- unit_00170f58.cpp: O171
- unit_00171e58.cpp: Q16 Key Elem64 Vec4
- unit_0017a8f8.cpp: Q16
- unit_0017bf40.cpp: VObj Obj Arg Tk
- unit_0017c400.cpp: Q16
- unit_0017e9d0.cpp: E7e9d0 P7e9d0
- unit_00180408.cpp: VObj Obj Arg
- unit_00183088.cpp: Vq Task104 Vec4 Obj11 HasF4 U11_CurObj U21_DObjVt U21_DObj U23_W80Vec U24_W80Vec U24_W80Param U24_W80Eff U24_W80Own
- unit_001900d0.cpp: W1655QW W1655Prm W1655ObjVt W1655Obj W1655Tgt W1655Elem W1655Hit W1655Best
- unit_00196ca8.cpp: VecD
- unit_00199688.cpp: W2380Hdr W2380Rec W2380Blk P199
- unit_0019ee80.cpp: W1753Pair W1753Sub W1753S1
- unit_0019fb70.cpp: W1545V4 W1834E12 W1834H4 W1834P2 W1834Grp W1834Big W1635Gauge W1635Drive W1635SheetData W1635Obj W1635Sheet
- unit_001a9130.cpp: VecD VA14
- unit_001aaa08.cpp: S1aae28
- unit_001abb28.cpp: NoTail
- unit_001ada38.cpp: VecD
- unit_001b2780.cpp: Q16 QWord NoTail Obj1b4 Sub72 Sub168 VecD W8021Sub W8021Owner W8021Obj W8021T
- unit_001bc568.cpp: VecD
- unit_001c0638.cpp: SysTableLvpmRef W8021Pool NdB LLB LsB VObj
- unit_001c2b58.cpp: VecD
- unit_001c38c0.cpp: W1830QW
- unit_001c4120.cpp: E16f
- unit_001cd660.cpp: Vq Lockon V4
- unit_001ce6e8.cpp: Vq
- unit_001cf0b0.cpp: W1807V4s W1807Cam Vq VecD VA14 NoTail W8008Vt W8008Sub W8008Obj
- unit_001d14e0.cpp: QW1d2
- unit_001d2810.cpp: VecD VA14 QW1d2
- unit_001d9d00.cpp: VObj1db7d0 S1db7d0
- unit_001de9a8.cpp: Bits
- unit_001deb58.cpp: NoTail
- unit_001e0cb8.cpp: NoTail
- unit_001e8ac8.cpp: PMng PObj PDesc V Slot Sys Sys2 Arg1 Arg2 Col
- unit_001ec098.cpp: PMng M W1573_RandArg W1573_T1 W1572_C8 W1572_Arg8 W1572_C16 W1572_Arg16 W1835V3 W1835Src W264In8 W264In16
- unit_001ef780.cpp: M O C V
- unit_001f0868.cpp: XfCtx2
- unit_001f45f8.cpp: W1760S2 W1760S3
- unit_001f7010.cpp: F7Gs F7Idx F7Ctx F7Mot F7Req F7Tex S VecD
- unit_001fa1b8.cpp: S Prm Spr
- unit_001fb350.cpp: In
- unit_001fcaf8.cpp: PppPrgOffV
- unit_001fcd70.cpp: Prm Slot Sys Sys2 Arg2 Col
- unit_001fd530.cpp: In M Prm Slot Sys Sys2 Arg2 Col Mtx
- unit_001fe158.cpp: PDesc
- unit_00200578.cpp: M_w271
- unit_00209d68.cpp: NoTail
- unit_0020ad28.cpp: VG EmG
- unit_0020c580.cpp: VG EmG
- unit_0021e988.cpp: V4r M4r DrawReq CamBlk
- unit_00222aa8.cpp: PrtReq PrtMtx PrtWork PrtState PrtFrame PrtAnim PrtAnimRef PrtBank
- unit_002302c0.cpp: VecD
- unit_002335e8.cpp: V3 Q234460
- unit_00236180.cpp: W1886GSrc W1886GDst
- unit_00237068.cpp: Sub6_247 Obj237 E237
- unit_002384f8.cpp: W1699Pkt W1699AD W1699UV W1699XYZ W1699Vtx W1699Quad W1699GifTag W1699Rect W1699Spr W1699Tex
- unit_0023f5b8.cpp: SaveStackV
- unit_00241fd0.cpp: W1587_S
- unit_00242478.cpp: VecD Alloc Holder AV AO AH DV DO Ent36
- unit_00247ff0.cpp: Ent36 VecD
- unit_00249ef0.cpp: VecD
- unit_0024ba58.cpp: VecD
- unit_0024cda8.cpp: VecD
- unit_0024e7e8.cpp: VecD
- unit_0024fbd0.cpp: VecD
- unit_00250fb8.cpp: Sub30 Obj30
- unit_00254020.cpp: VecD VA14
- unit_002588e8.cpp: E32 VecD
- unit_0025f6b8.cpp: VecD
- unit_00268b30.cpp: VecD
- unit_00269a60.cpp: E6
- unit_00282620.cpp: Item282 List282
- unit_002853b8.cpp: Flags
- unit_00286d28.cpp: Save
- unit_00288b00.cpp: G1 ListCur
- unit_0028c878.cpp: VecD
- unit_0028f1e0.cpp: VObj
- unit_00292e60.cpp: VecD
- unit_00295d28.cpp: Ent
- unit_0029b378.cpp: Lay Obj Cur
- unit_002a0908.cpp: VecD
- unit_002a1d38.cpp: E8 Big Lay BigV Pad2a23a0 Ent8 EntTbl
- unit_002a7308.cpp: E436
- unit_002a99c8.cpp: VecD
- unit_002b3ac8.cpp: VecD
- unit_002b8274.cpp: Ctl78 Obj78
- unit_002bb8b0.cpp: w1736_Node
- unit_002bebd0.cpp: VecD
- unit_002c2228.cpp: Id3b2c29d8 Id3h2c29d8 VecD
- unit_002c3c90.cpp: VecD
- unit_002c87f8.cpp: W2c90c8 WP2c90c8 Rec2c90c8 M2c90c8
- unit_002c9998.cpp: E284
- unit_002cf260.cpp: NoTail
- unit_002d4548.cpp: Vq
- unit_002d96d8.cpp: V Snd
- unit_002da040.cpp: V Z B W2040Ent W2040Obj
- unit_002dd650.cpp: C J K
- unit_002e1908.cpp: VecD Rec57 Obj57
- unit_002e2f08.cpp: Vec4
- unit_002e5f70.cpp: KV PathKey
- unit_002e7b10.cpp: VecD QV O
- unit_002e9a00.cpp: T VecD
- unit_002ecdb0.cpp: C4 O2ed HT
- unit_0031f2f8.cpp: NoTail
- unit_00321728.cpp: VecD
- camera.cpp: W1966Pad W1966I3 W1966Pair
- path.cpp: W1779Node W1779List
- friend.cpp: VObj Obj Arg
- lookat.cpp: Q16
- motion.cpp: VObj Obj Arg W1638Vq W1638AnimVt W1638Anim W1638Req W1638Queue W1638Motion
- party.cpp: VObj Obj Arg W1621Rec20
- player.cpp: VObj Obj Arg
- progress.cpp: E1815d0 E1817

**Batch 3 (19 Dec 2026): copies that differ only in field names.** Script `mn.py` (team scratch; same fold as batch 2): a group
qualifies when its copies have the same token sequence except for field names (and method parameter names), so types, order,
array sizes, attributes and methods all match. One copy is kept at file scope (or the existing file-scope copy from batch 2 is
reused); for each field the most descriptive name among the copies wins (a real name beats `field_XX`/`unk_XX`/`pad`; single
letters `a`..`h` lose to `x`/`y`/`z`/`w` and two-letter names); uses through the dropped copies were renamed (`->`/`.` accesses in
that namespace, checked by compiling each file and comparing its disassembly with the HEAD build). Full build MATCHED!, `cmp` clean.
- unit_001fcd70.cpp, unit_001fd530.cpp: `V` (f32 x6) `a b c d e f` -> `x vx ax y vy ay` (in 001fd530 a third copy with other types stays local)
- unit_001c7148.cpp: `Vq` (copies differed only in the `operator=` parameter name)
- unit_001d7458.cpp: `Bits1536` bitfields -> `lo kind hi` (`v` -> `kind`)
- unit_002e5f70.cpp: `PathKey` -> `pos rot` (the batch-2 file-scope copy called the second key `pad`)
- unit_00145600.cpp: `Ent28` -> `active id pad`; name conflict `flag` vs `active` (one use each), kept `active`
- bgobj.cpp: `Box` (QWord x2) -> `mn mx` (no field accesses; the other copy used `a b`)
Left apart: `VObj` (unit_0011c128 4 copies, unit_001deb58 2: `vt`/`vtbl`) and `V4` (unit_00171e58: `a b c d`/`x y z w`): a
file-scope copy would clash with `VObj` (`u32* vtbl`) and `V4` (`u32 x..`) in auto80_199_queue_decls.hpp, whose types differ.
`MotCtx` (unit_00128480, `scl`/`workScale`): uses the namespace-local `MotHeader`/`MotMtx`. Only these 11 groups in the tree differ
by names alone; the rest of the ~190 differing groups differ in field types, field count, methods (copy constructors, QCOPY macro
variants) or are different views that share a name, so they need a type decision rather than a rename.

### 3g. Cross-name views merged into the canonical struct (19 Dec 2026)

Each view was compared field by field with the canonical struct (offset, size, type). Prefix/subset views were replaced
by the canonical type at every use; offsets the canonical struct covered with padding were split into named members
(an access through the old view only ever touched those bytes). Every affected object was rebuilt and its code and data
compared with the previous build; full build MATCHED! and `cmp kh2.elf SLPM_666.75` clean. No size or layout changed.

| View (unit) | Now | Notes |
|---|---|---|
| `W1635Sheet` 0x264 (unit_0019fb70) | `YsSheet` | New canonical members: `gauge[1]` (union with `hp`/`max_hp`/`field_8`; calc_damage indexes it), `damage_max` 0x198, `damage_min` 0x19c, `taken_max` 0x1a0, `taken_min` 0x1a4, `field_1fc`, `low_hp_rate` 0x240, `partram_raw` (union with `partram`), `extra_item` 0x248. `drive` (0x260) is `saveram` cast to the local `W1635Drive`. `W1635SheetData` renamed `YsPartyParamRaw` (byte view of the partram row). |
| `W1635Obj` (unit_0019fb70) | `YsSheetOwner` | sheet 0x48c, flags 0x588 (`flags_588`), 0xb50 (`field_b50`). |
| `W2c90c8` (unit_002c87f8) | `DkSprite` | `parent` was a self pointer; now stored as `(u32)p`. Sequence calls take `&s->seq`. |
| `W1722Sprite`, `W1722SpriteMsg` (unit_002c6eb8) | `DkSprite`, `DkSpriteMessage` | `m188`=`sq_num`, `m190`=`parent_seq`, `m198`=`text`, `m1b0`=`align_type`. |
| `MCObj878`, `W1934B408`, `W2417_A`, `W1925_T`, `W8022_T`, `Seq408` (x2) | `struct X : DkSprite` | These views carry constructors/operator new, so they stay as thin derived classes with no fields of their own. `Seq408 : MenuObj, DkSprite` (MenuObj is empty and only supplies operator new). |

Left apart:
- `Ys1cfPlayer` (0xb70): bigger than `YsPlayerObj` (0xb68), not a prefix; its 0xa08..0xac0 attack/flags fields fall inside
  `YsPlayerObj::target`; `field_b38` u32 vs `u64*`, command `Ys1cfCommand*` vs `YsPlayerCommand*`.
- `LmPlayer` (0xb48): a prefix, but has a struct `LmPlayerW5` at 0x9f4 where `YsPlayerObj` has `u8 target[0xdc]` (struct vs bytes).
- `YsU1bObj`, `YsSheetOwner`: derive from `YsBtlObj` (via `YsStdObj`), not from `YsPlayerObj`'s base chain; their 0xb44
  command is `void*`. Merging needs a player class built on `YsBtlObj` or unions in `YsObj`.
- `W1934C436`, `Seq436` (DkSpriteMessage-sized, derived from the merged ctor views): kept as derived views (`f408`/`f198` = `text`).
