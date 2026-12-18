/*
 * System overview: the base game object (YS::OBJ), field layout only.
 * What it models: every object in the field (Sora, party, enemies, NPCs, prize boxes, gimmicks)
 * starts with this 0x9b4-byte block; each class view derives from YsObj and adds its own fields.
 * Main struct: YsObj. Main fields: vtable (0x000), entry record (0x008, YsObjEntry), controller
 * object (0x00c), movement/vel, draw matrix (0x040), jump and move speed values, YS::MOTION
 * (0x140),
 * YS::ACT action queue (0x300), collision and attack bits, YS::SHEET pointer (0x48c), pos/xyzrot
 * (0x540), the attach node and child list (0x670/0x760), effect handles, YS::FADE (0x82c).
 * Also here: YsAct/YsActEnt (action queue), YsObjNode lists, YsObjRes, YsObjOcc, YsFade.
 * Connections: objentry_obj.h and motion_obj.h are embedded; stdobj_obj.h builds on it.
 */
#pragma once
// YS::OBJ base part (0x000 to 0x9b3): the one shared field layout. YS::STDOBJ and YS::PRIZEBOX name
// their own fields from 0x9b4, so the base ends there; every object view derives from YsObj
// (`struct View : YsObj { fields from 0x9b4 }`).
//
// Where views typed one offset differently, the offset is an anonymous union with one member per type
// (the code that reads it needs that exact type to match): the main name carries the most common type,
// the others add a suffix (_u unsigned, _s signed, _f float, _p byte pointer, _w word array, or the
// name of the view that uses it). Embedded sub-objects (YS::MOTION at 0x140, YS::ACT at 0x300, the
// attach node at 0x670, YS::FADE at 0x82c) are unions of the sub-object and the flat fields that some
// views read directly; a byte array member names the start of a sub-object whose size is not proven.
#include "../../common/types.h"
#include "objentry_obj.h"
#include "motion_obj.h"
#include <stddef.h>

#define YS_OBJ_CHECK(T, f, off) typedef char check_##T##_##f[(((u32)&((T*)0)->f) == (off)) ? 1 : -1]

struct YsSheet;          // sheet_obj.h

// View-specific types still referenced from the base (one view each; fold in when that class merges).
struct U170Obj;          // unit_00170f58_obj.h
struct U1b87a0Obj;       // unit_001b87a0_obj.h
struct YsObjU1c0;        // unit_001c0638_structs.hpp
struct YsObjU1c0Info;
struct U169ObjCtl;       // unit_00169f98_obj.h
struct YsTrapCtl;        // unit_00171e58_obj.h
struct YsTrapSub818;
struct YsMoveCtl;        // unit_00183088_obj.h
struct YsObjAction;      // unit_0019fb70_structs.hpp
struct YsObjCtl;         // unit_0019ba60_obj.h
struct YsObjSub130;
struct YsBtlCtl;         // unit_00185d10_obj.h
struct YsFriendSub;      // friend_obj.h
struct YsFriendRec;
struct YsPlayerC;        // party_obj.h
struct YsNpcVObj;        // npc_obj.h
struct YsCmdObjSub;      // unit_001bc568_obj.h
struct MGOPlayerInfo;    // unit_002d4548_structs.hpp
struct TsSkateAction;    // unit_002eaf38_structs.hpp
struct FrKind;           // unit_0010f338_structs.hpp
struct YsObjParam;       // unit_001ce6e8_structs.hpp
struct HmEntry;          // unit_002da040_structs.hpp

// YS::ACT entry (action queue slot).
struct YsActEnt {
    u32 id;                // 0x0
    u32 flags;             // 0x4 bit 0 set by child_push
};

// YS::ACT (action queue of an object; embedded at YS::OBJ+0x300).
struct YsAct {
    s32 rd;                // 0x00
    s32 wr;                // 0x04 write index into ent[], wraps mod 16 (rd == wr: queue empty)
    YsActEnt ent[16];      // 0x08 ring buffer of queued action entries
    u8* owner;             // 0x88 link record; word at +4 is the YsBtlObj
    u32 table;             // 0x8c action table handle searched by YS__ACT__TABLE__search
    u8* desc;              // 0x90 current action descriptor (has a priority byte), 0 = none
    u32 field_94;          // 0x94
    u32 field_98;          // 0x98
    u32 flags_9c;          // 0x9c bit 0: queue locked (push returns early), bit 2: blocks the action check
};
YS_OBJ_CHECK(YsAct, ent, 0x8);
YS_OBJ_CHECK(YsAct, owner, 0x88);
YS_OBJ_CHECK(YsAct, desc, 0x90);
YS_OBJ_CHECK(YsAct, flags_9c, 0x9c);
typedef char check_YsAct_size[(sizeof(YsAct) == 0xa0) ? 1 : -1];

// Attach node (YS::OBJ+0x670, 0xf0 bytes), linked into the parent's children list (YS::OBJ+0x760).
struct YsObjNode {
    u8 pad_0x0[0xec];
    YsObjNode* next;       // 0xec next node in the parent's children list
};
struct YsObjNodeList {
    YsObjNode* head;       // 0x0
    YsObjNode* tail;       // 0x4 last node (append point)
};
typedef char check_YsObjNode_size[(sizeof(YsObjNode) == 0xf0) ? 1 : -1];

// Resource record at YS::OBJ+0x7a0.
struct YsObjRes {
    u8 pad_0x0[0x10];
    s32 bar;               // 0x10 bar archive searched by bar_find_nth / bar_find_named
    s32 bar_14;            // 0x14 passed to YS__MOTION__set_mset
};
typedef char check_YsObjRes_size[(sizeof(YsObjRes) == 0x18) ? 1 : -1];

// YS::OBJOCC at YS::OBJ+0x800.
struct YsObjOcc {
    u8 pad_0x0[0xc];
    s32 field_c;           // 0x0c copied to YS::OBJ+0x60c after init
};

// YS::FADE value pair (YS::OBJ+0x82c).
struct YsFade {
    f32 field_0;           // 0x00
    f32 field_4;           // 0x04 current value
};

struct YsObj {
    union {                         // 0x000 vtable (ys_party_vtable family)
        u32 vt;  // vtable as a raw word
        void** vtbl;  // vtable as a function pointer array
        u8* vt_bytes;  // vtable as bytes
        void* vtable;  // vtable as an opaque pointer
    };
    U170Obj* ref_obj;               // 0x004 referenced / owning object, probably the linked parent YS::OBJ
    union {                         // 0x008 entry record
        YsObjEntry* entry;  // object entry record (objentry)
        u8* entry_bytes;  // byte view of entry
        s32* entry_words;  // word view of entry
    };
    union {                         // 0x00c controller / action object (has a vtable)
        u8* ctl;  // controller as raw bytes
        U169ObjCtl* ctl_169;  // controller view for unit_00169 objects
        YsTrapCtl* ctl_trap;  // controller view for trap objects
        YsMoveCtl* ctl_move;  // controller view for YS::MOVE objects
        YsObjU1c0Info* ctl_1c0;  // controller view for attachable (unit_001c0) objects
        YsObjAction* ctl_action;  // controller view as YS::OBJ action
        YsObjCtl* ctl_ba60;  // controller view for unit_0019ba60 objects
        YsBtlCtl* ctl_btl;  // controller view for battle objects
        YsFriendSub* ctl_friend;  // controller view for party members (friend)
        YsPlayerC* ctl_player;  // controller view for the player
        YsNpcVObj* ctl_npc;  // controller view for NPCs
        YsCmdObjSub* ctl_cmd;  // controller view for command objects
        MGOPlayerInfo* ctl_mgo;  // controller view for minigame (MGO) players
        TsSkateAction* ctl_skate;  // controller view for skateboard actions
        FrKind* ctl_fr;  // controller view for friend kind
    };
    f32 movement[4];                // 0x010 vector (w: speed, set by YS::ACTION_LKDASH)
    f32 vel[4];                     // 0x020 velocity vector, units per frame
    u8 pad_0x30[0xc];
    f32 scale;                      // 0x03c uniform model scale, 1.0 = normal
    union {                         // 0x040 4x4 matrix (YS__OBJ__make_draw_matrix)
        f32 mtx_40[16];  // whole 4x4 matrix as 16 floats
        struct {
            f32 field_40[4];        // 0x040 row 0 (passed to kn__ModelObj__calcWithMatrix)
            u8 pad_0x50[0x10];
            f32 field_60;           // 0x060
            u8 pad_0x64[4];
            f32 field_68;           // 0x068
            u8 pad_0x6c[4];
            f32 mtx_pos[4];         // 0x070 row 3 (translation)
        };
    };
    union {                         // 0x080 YS::PAX handle / sub-object start
        u32 pax;  // YS::PAX handle, 0 = none
        u8 pax_80[0xc];  // YS::PAX sub-object bytes
    };
    u32 pax_8c;                     // 0x08c second PAX handle, 0 = none (checked by StdObj)
    u8 pad_0x90[8];
    s32 field_98;                   // 0x098
    u8 field_9c[0x24];              // 0x09c
    f32 field_c0[4];                // 0x0c0
    f32 jump_time;                   // 0x0d0 frames elapsed since the jump started
    union {
        f32 jump_up_time;               // 0x0d4 frame count of the rising phase (compared with jump_time)
        u32 jump_up_time_u;  // raw-word view of jump_up_time
    };
    f32 field_d8;                   // 0x0d8
    union {
        f32 field_dc;               // 0x0dc
        u32 field_dc_u;
    };
    f32 jump_start_y;                   // 0x0e0 Y position where the jump began
    u8 pad_0xe4[0xc];
    union {
        f32 field_f0;               // 0x0f0 timer (YS::ACTION_LKDASH counts it down)
        u8* field_f0_ptr;
    };
    f32 field_f4;                   // 0x0f4
    f32 field_f8;                   // 0x0f8
    u32 field_fc;                   // 0x0fc
    union {
        s32 jump_fall_motion;              // 0x100 motion number played while falling (set by the trap VM)
        u32 jump_fall_motion_u;  // unsigned view of jump_fall_motion
    };
    union {
        s32 jump_land_motion;              // 0x104 motion number played on landing (set by the trap VM)
        u32 jump_land_motion_u;  // unsigned view of jump_land_motion
    };
    u32 flags_108;                  // 0x108 state bit flags (bit 0 set by YS_PARTY and HmObj code)
    u32 flags_10c;                  // 0x10c second state bit-flag word
    union {
        f32 move_speed_1;           // 0x110 first movement speed parameter (walk, probably)
        u8 sub_110[4];              // 0x110 sub-object start (0x30 bytes in two views)
    };
    f32 move_speed_2;               // 0x114 second movement speed parameter (run, probably)
    f32 jump_height;                  // 0x118 jump height parameter
    f32 turn_speed;                 // 0x11c 4th param after move_speed_1/2, jump_height (skate s_turn_small/s_turn_big)
    f32 field_120;                  // 0x120
    u8 pad_0x124[8];
    union {                         // 0x12c parameter record (f32 at 0x24 and 0x28)
        u8* param;  // parameter record as raw bytes
        YsObjParam* param_ce6e8;  // parameter record view (unit_001ce6e8)
        YsFriendRec* param_friend;  // parameter record view for party members
        f32* param_f;  // parameter record as floats
    };
    union {
        u8* field_130;              // 0x130
        YsObjSub130* field_130_ba60;
    };
    u8 pad_0x134[0xc];
    union {                         // 0x140 YS::MOTION (0x198 bytes; full layout: YsMotion in motion_obj.h)
        u8 motion[0x198];  // YS::MOTION as raw bytes
        u32 motion_w[0x66];  // YS::MOTION as words
        YsMotion motion_obj;        // 0x140 the same bytes as a typed YS::MOTION
        struct {
            u32 motion_mset;        // 0x140 (YsMotion.mset)
            u32 motion_4;           // 0x144 (YsMotion.hook)
            u8 pad_0x148[0xc];
            s32 motion_id;          // 0x154 current motion number (YsMotion.cur)
            s32 field_158;          // 0x158
            u8 pad_0x15c[4];
            u32 flags_160;          // 0x160 motion state bit flags (bits 0x4, 0x200, 0x4000 tested)
            u32 flags_164;          // 0x164 motion bit flags
            u32 flags_168;          // 0x168 motion bit flags
            u8 pad_0x16c[4];
            f32 field_170;          // 0x170
            u8 pad_0x174[0xc];
            s32 field_180;          // 0x180
            u8 pad_0x184[0x30];
            f32 field_1b4;          // 0x1b4
            u8 pad_0x1b8[0x7c];
            f32 field_234;          // 0x234
            u8 flags_238;           // 0x238 bit array tested by the trap VM (bit n-1 for argument n)
            u8 flags_239;           // 0x239 second bit array tested by the trap VM (bit n-1 for argument n)
            u8 pad_0x23a[2];
            u8* field_23c;          // 0x23c another object (checked with YS__OBJ__is_exist)
            u32 field_240;          // 0x240
            u8 pad_0x244[0x90];
            void* motion_callback;  // 0x2d4 called when the motion ends
        };
    };
    u8 pad_0x2d8[0x28];
    union {                         // 0x300 YS::ACT
        YsAct act;  // typed YS::ACT action queue
        u8 act_bytes[0xa0];  // byte view of act
        struct {
            u8 pad_0x300[0x90];
            u32 field_390;          // 0x390 (YsAct.desc)
        };
    };
    u32 listen_a;                   // 0x3a0 set from the YS__ACT__ExecTask queue entry (word 0)
    u32 listen_b;                   // 0x3a4 set from the YS__ACT__ExecTask queue entry (word 1)
    f32 listen_delay;               // 0x3a8 random delay (queue entry time * rand) before the deferred ACT::listen
    u8 pad_0x3ac[3];
    u8 field_3af;                   // 0x3af
    union {
        s32 field_3b0;              // 0x3b0
        u32 field_3b0_u;
    };
    u8 pad_0x3b4[0x60];
    u8 pair_flags[0x60];             // 0x414
    u8 collision_flag[8];           // 0x474 YS::COLLISION_FLAG (passed to YS__COLLISION_FLAG__enable)
    u8 attack_bits[8];              // 0x47c (12 bytes in YS::STDOBJ)
    union {
        u32 vm;                     // 0x484 YS::VM script context, 0 = none
        u8* vm_p;  // pointer view of vm
    };
    union {
        s32 special_cmd_count;      // 0x488 number of active special commands (incremented / decremented by StdObj)
        u32 special_cmd_count_u;  // unsigned view of special_cmd_count
    };
    union {                         // 0x48c YS::SHEET (save, is_mpdrive)
        YsSheet* sheet;  // typed YS::SHEET pointer
        u8* sheet_p;  // byte view of sheet
        u32 sheet_u;  // raw-word view of sheet
        s32 sheet_s;  // signed view of sheet
    };
    u32 field_490;                  // 0x490
    u8 pad_0x494[0xc];
    u8 lookat[0x60];                // 0x4a0 YS::LOOKAT (passed to YS__LOOKAT__make_to_face)
    u32 field_500;                  // 0x500
    u8 pad_0x504[4];
    union {
        u8* path;                   // 0x508 movement path record, 0 = none
        u32 path_u;  // raw-word view of path
        void* path_vp;  // opaque view of path
    };
    s32 field_50c;                  // 0x50c
    union {
        u32 clsn_510;               // 0x510 YS::OBJCLSN handle, 0 = none (freed with YS__OBJCLSN__free)
        s32* clsn_510_p;  // pointer view of clsn_510
    };
    u8 field_514;                   // 0x514
    u8 pad_0x515[3];
    u8 stop[0x28];                  // 0x518 YS::STOP (passed to YS__STOP__end_all)
    f32 pos[4];                     // 0x540 world position (x, y, z, w)
    f32 xyzrot[3];                  // 0x550 rotation angles in radians (x, y, z)
    f32 yaw;                  // 0x55c facing angle in radians (YS__MATH__TurnRadian)
    u8 pad_0x560[0x10];
    union {
        u8* parent;                 // 0x570 attach parent
        U1b87a0Obj* parent_1b87a0;  // parent view as a unit_001b87a0 object
        YsObjU1c0* parent_1c0;  // parent view as an attachable object
    };
    u16 attach_arg;                 // 0x574 argument given to the attach call
    u16 attach_flags;               // 0x576 attach option bits (bit 1 and bit 2 tested)
    s32 detach_state;                  // 0x578 state to set when detached (passed to func_0016bd60)
    s32 detach_vm;                  // 0x57c YS::VM to call back on detach, 0 = none
    s32 detach_cb;                  // 0x580 VM callback id for detach_vm (YS__VM__syscallback)
    s32 detach_arg;                  // 0x584 argument passed to the detach callback
    u32 flags_588;                  // 0x588 main object bit flags (battle / party state)
    u32 flags_58c;                  // 0x58c bit mask word (bit 0 set by YS::MOVE code)
    union {
        f32 detach_pos[4];           // 0x590 position at detach time (map-collision checked)
        u8 field_590_bytes[0x10];   // 0x590 passed to func_00319e90 (size unknown)
    };
    f32 field_5a0[4];               // 0x5a0
    f32 field_5b0;                  // 0x5b0
    u8 pad_0x5b4[0xc];
    f32 field_5c0[4];               // 0x5c0
    f32 barrier_pos[4];            // 0x5d0 barrier effect position (PLAYER::exec_barrier_effect)
    u8 pad_0x5e0[0x12];
    u16 barrier_id;                 // 0x5f2 barrier collision id, 0xffff = none (exec_barrier_effect)
    u16 message_wall_id;            // 0x5f4 0xffff = none (PLAYER::check_message_wall)
    u8 pad_0x5f6[6];
    f32 field_5fc;                  // 0x5fc
    u32 flags_600;                  // 0x600 bit-field word (two views read it as 64 bits)
    u8 pad_0x604[8];
    s32 field_60c;                  // 0x60c
    union {
        f32 field_610;              // 0x610 written as a float or as 0
        u32 field_610_u;
    };
    u8 pad_0x614[0x1c];
    f32 up[4];                      // 0x630 up vector
    u8 pad_0x640[8];
    u32 field_648;                  // 0x648
    u8 pad_0x64c[0x18];
    u32 clsn_ids[2];               // 0x664 two collision words (YS__COLLISION__set)
    f32 wish_dir;                   // 0x66c wanted facing direction in radians (turned toward over time)
    union {                         // 0x670 attach node
        YsObjNode attach_node;  // typed attach node
        struct {
            u32 model;              // 0x670 model handle (kn model object)
            u8 pad_0x674[4];
            u32 flags_678;          // 0x678 model bit flags (bit 0x10 set by YS_PARTY)
            u8 pad_0x67c[0x1c];
            u32 field_698;          // 0x698
            u8 pad_0x69c[0x14];
            f32 mtx_6b0[16];        // 0x6b0 draw matrix (YS__OBJ__make_draw_matrix)
            u8 pad_0x6f0[0x40];
            f32 field_730[4];       // 0x730 copy of row 3 of mtx_40
            u8 aabb[0x20];          // 0x740
        };
    };
    YsObjNodeList children;         // 0x760 attached objects (their attach_node)
    u32 flags_768;                  // 0x768 bit 0x1000 set while a camera is attached
    u8 pad_0x76c[8];
    f32 field_774;                  // 0x774
    u32 field_778;                  // 0x778
    u8 pad_0x77c[0x14];
    u32 camera_790;                 // 0x790 kn::FMatrix* (YS::OBJ::attach_camera)
    u8 pad_0x794[0xc];
    union {                         // 0x7a0 resource record
        YsObjRes res;  // typed resource record
        struct {
            u8 objdata[0xc];        // 0x7a0 object data header bytes
            union {
                u32 objdata_bar;      // 0x7ac bar archive handle of the object data
                s32 objdata_bar_s;  // signed view of objdata_bar
            };
        };
    };
    u32 effect_7b8[16];             // 0x7b8 effect handles (ryj__EFFECT__set_color)
    u32 flags_7f8;                  // 0x7f8 object bit flags (bit 2 tested by the trap VM)
    u8 se_count;                   // 0x7fc bit 0 alternates the call_se id; ++ per call (unit_001b2780)
    u8 pad_0x7fd[3];
    union {                         // 0x800 YS::OBJOCC
        YsObjOcc occ;
        u32 occ_w[4];  // word view of occ
        struct {
            s32 field_800;          // 0x800
            u8 pad_0x804[8];
            s32 field_80c;          // 0x80c
        };
    };
    union {
        u32 field_810;              // 0x810
        s32 field_810_s;
    };
    u8 pad_0x814[4];
    union {
        u8* unit_group;             // 0x818 YS::UNIT_GROUP the object belongs to, 0 = none
        u32 unit_group_u;  // raw-word view of unit_group
        YsTrapSub818* unit_group_trap;  // unit_group view for trap objects
    };
    union {
        u32 unit_arg[3];            // 0x81c unit data (_OVR_set_unit_data)
        u8* unit_arg_p;  // pointer view of unit_arg
        HmEntry* mg_entry;          // 0x81c Ti::MG* entry record
    };
    union {
        u32 clsn_828;               // 0x828 second YS::OBJCLSN handle, 0 = none
        s32* clsn_828_p;  // pointer view of clsn_828
    };
    union {                         // 0x82c YS::FADE (word 0 is the value)
        f32 fade_82c[2];  // value pair as floats
        u8 fade_82c_bytes[8];  // byte view of the fade
        YsFade fade;
    };
    u8 fade_834[0xc];               // 0x834 YS::FADE sub-object (YS__FADE__start; size unknown)
    f32 prev_pos[4];                // 0x840 position on the previous frame (moved check against pos)
    u8 field_850[0x10];             // 0x850
    union {
        f32 jump_vel[4];           // 0x860 vector (jump direction source in YS::ACTION_LKDASH)
        u8 field_860_bytes[0x20];
    };
    f32 move_request[4];            // 0x880 requested move vector (w: speed)
    f32 first_pos[4];               // 0x890 initial (spawn) position (w used as a parameter)
    f32 field_8a0[4];               // 0x8a0
    u32 field_8b0;                  // 0x8b0
    U1b87a0Obj* next;               // 0x8b4 next object in the global object list
    U1b87a0Obj* exec_next;          // 0x8b8 next object in ys_obj_exec_list, 0 = tail
    u8 pad_0x8bc[4];
    f32 fade_8c0[2];                // 0x8c0 YS::FADE fog (word 0 is the value)
    union {
        f32 fade_8c8[2];            // 0x8c8 YS::FADE (word 0 passed to YS__OBJ__exec_fade)
        u8 fade_8c8_bytes[8];  // byte view of fade_8c8
    };
    f32 field_8d0;                  // 0x8d0
    u8 pad_0x8d4[4];
    u32 coll_data;                  // 0x8d8 YS::COLLISION_DATA handle, 0 = none
    u8 pad_0x8dc[0xd4];
    union {
        u8* field_9b0;              // 0x9b0
        f32 field_9b0_f;
    };
};
YS_OBJ_CHECK(YsObj, entry, 0x8);
YS_OBJ_CHECK(YsObj, ctl, 0xc);
YS_OBJ_CHECK(YsObj, movement, 0x10);
YS_OBJ_CHECK(YsObj, vel, 0x20);
YS_OBJ_CHECK(YsObj, scale, 0x3c);
YS_OBJ_CHECK(YsObj, mtx_40, 0x40);
YS_OBJ_CHECK(YsObj, field_60, 0x60);
YS_OBJ_CHECK(YsObj, mtx_pos, 0x70);
YS_OBJ_CHECK(YsObj, pax, 0x80);
YS_OBJ_CHECK(YsObj, field_98, 0x98);
YS_OBJ_CHECK(YsObj, field_c0, 0xc0);
YS_OBJ_CHECK(YsObj, jump_start_y, 0xe0);
YS_OBJ_CHECK(YsObj, field_f0, 0xf0);
YS_OBJ_CHECK(YsObj, flags_108, 0x108);
YS_OBJ_CHECK(YsObj, move_speed_1, 0x110);
YS_OBJ_CHECK(YsObj, field_120, 0x120);
YS_OBJ_CHECK(YsObj, param, 0x12c);
YS_OBJ_CHECK(YsObj, motion, 0x140);
YS_OBJ_CHECK(YsObj, motion_obj, 0x140);
YS_OBJ_CHECK(YsObj, motion_id, 0x154);
YS_OBJ_CHECK(YsObj, flags_160, 0x160);
YS_OBJ_CHECK(YsObj, field_180, 0x180);
YS_OBJ_CHECK(YsObj, field_1b4, 0x1b4);
YS_OBJ_CHECK(YsObj, field_234, 0x234);
YS_OBJ_CHECK(YsObj, field_23c, 0x23c);
YS_OBJ_CHECK(YsObj, motion_callback, 0x2d4);
YS_OBJ_CHECK(YsObj, act, 0x300);
YS_OBJ_CHECK(YsObj, field_390, 0x390);
YS_OBJ_CHECK(YsObj, listen_a, 0x3a0);
YS_OBJ_CHECK(YsObj, listen_delay, 0x3a8);
YS_OBJ_CHECK(YsObj, field_3af, 0x3af);
YS_OBJ_CHECK(YsObj, pair_flags, 0x414);
YS_OBJ_CHECK(YsObj, attack_bits, 0x47c);
YS_OBJ_CHECK(YsObj, sheet, 0x48c);
YS_OBJ_CHECK(YsObj, lookat, 0x4a0);
YS_OBJ_CHECK(YsObj, path, 0x508);
YS_OBJ_CHECK(YsObj, field_514, 0x514);
YS_OBJ_CHECK(YsObj, stop, 0x518);
YS_OBJ_CHECK(YsObj, pos, 0x540);
YS_OBJ_CHECK(YsObj, yaw, 0x55c);
YS_OBJ_CHECK(YsObj, parent, 0x570);
YS_OBJ_CHECK(YsObj, flags_588, 0x588);
YS_OBJ_CHECK(YsObj, field_5b0, 0x5b0);
YS_OBJ_CHECK(YsObj, barrier_id, 0x5f2);
YS_OBJ_CHECK(YsObj, field_5fc, 0x5fc);
YS_OBJ_CHECK(YsObj, flags_600, 0x600);
YS_OBJ_CHECK(YsObj, field_610, 0x610);
YS_OBJ_CHECK(YsObj, up, 0x630);
YS_OBJ_CHECK(YsObj, field_648, 0x648);
YS_OBJ_CHECK(YsObj, wish_dir, 0x66c);
YS_OBJ_CHECK(YsObj, model, 0x670);
YS_OBJ_CHECK(YsObj, mtx_6b0, 0x6b0);
YS_OBJ_CHECK(YsObj, aabb, 0x740);
YS_OBJ_CHECK(YsObj, children, 0x760);
YS_OBJ_CHECK(YsObj, field_774, 0x774);
YS_OBJ_CHECK(YsObj, res, 0x7a0);
YS_OBJ_CHECK(YsObj, objdata_bar, 0x7ac);
YS_OBJ_CHECK(YsObj, flags_768, 0x768);
YS_OBJ_CHECK(YsObj, camera_790, 0x790);
YS_OBJ_CHECK(YsObj, objdata, 0x7a0);
YS_OBJ_CHECK(YsObj, effect_7b8, 0x7b8);
YS_OBJ_CHECK(YsObj, flags_7f8, 0x7f8);
YS_OBJ_CHECK(YsObj, occ, 0x800);
YS_OBJ_CHECK(YsObj, field_80c, 0x80c);
YS_OBJ_CHECK(YsObj, unit_group, 0x818);
YS_OBJ_CHECK(YsObj, unit_arg, 0x81c);
YS_OBJ_CHECK(YsObj, clsn_828, 0x828);
YS_OBJ_CHECK(YsObj, fade_82c, 0x82c);
YS_OBJ_CHECK(YsObj, prev_pos, 0x840);
YS_OBJ_CHECK(YsObj, jump_vel, 0x860);
YS_OBJ_CHECK(YsObj, field_8b0, 0x8b0);
YS_OBJ_CHECK(YsObj, fade_8c0, 0x8c0);
YS_OBJ_CHECK(YsObj, coll_data, 0x8d8);
YS_OBJ_CHECK(YsObj, field_9b0, 0x9b0);
typedef char check_YsObj_size[(sizeof(YsObj) == 0x9b4) ? 1 : -1];
