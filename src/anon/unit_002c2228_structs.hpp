/*
 * System overview (header): Data layout of dk::WM_LANDING (vtable 0x361c20), as built by the
 *   constructors 002c26f8/002c29d8 and torn down by 002c2cb8/002c2e88/002c3058. Member objects
 *   whose classes are not known yet are byte arrays at their offsets.
 * Used by: src/anon/unit_002c2228.cpp.
 * Types: WmLandingLyt, WmLandingImg, WmLandingLytView, WmLandingImgView, WmLandingEntryRec,
 *   WmKeyTable, WmLanding, WmKeyPair, WmKey.
 */
#pragma once
// Data layout of dk::WM_LANDING (vtable 0x361c20), as built by the constructors 002c26f8/002c29d8
// and torn down by 002c2cb8/002c2e88/002c3058. Member objects whose classes are not known yet are
// byte arrays at their offsets. Also the 16-byte worldmap key record (worldmap::Key, bsearch stride 16).
#include "../common/types.h"
#include <stddef.h>
#include "../harata/libdk/sprite_obj.h"
#include "../tozawa/light_cur_obj.h"
#include "../tozawa/layout_obj.h"
#include "../tozawa/layseq_obj.h"

#define U2C2228_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
#define U2C2228_SIZE(T, n) typedef char check_size_##T[(sizeof(T) == (n)) ? 1 : -1]

// Tz::LayMsg-like member (vtable at +0, field at +12), 76 bytes.
struct WmLandingLyt { u8 b[76]; };
// Member with three words cleared, a YI::IMAGE at +16 and colour triples at +436/+440, 448 bytes.
struct WmLandingImg { u8 b[448]; };
// Field views of WmLandingLyt and WmLandingImg (the members themselves stay byte arrays).
struct WmLandingLytView {
    u32 vt;             // 0x00 vtable word of the layout member
    u32 pad4[2];
    u32 field_c;        // 0x0c
    u8 pad10[76 - 0x10];
};
typedef char check_WmLandingLytView_size[(sizeof(WmLandingLytView) == 76) ? 1 : -1];
struct WmLandingImgView {
    u32 field_0;        // 0x000
    u32 field_4;        // 0x004
    u32 field_8;        // 0x008
    u32 pad_c;
    u8 image[416];      // 0x010 YI::IMAGE
    u32 field_1b0;      // 0x1b0
    u8 rgb_1b4[4];      // 0x1b4 colour triple
    u16 rgb16_1b8[4];   // 0x1b8 colour triple (u16)
};
U2C2228_CHECK(WmLandingImgView, image, 0x10);
U2C2228_CHECK(WmLandingImgView, field_1b0, 0x1b0);
U2C2228_CHECK(WmLandingImgView, rgb_1b4, 0x1b4);
U2C2228_CHECK(WmLandingImgView, rgb16_1b8, 0x1b8);
typedef char check_WmLandingImgView_size[(sizeof(WmLandingImgView) == 448) ? 1 : -1];
// Landing entry record returned by landing_find_entry_by_kind.
struct WmLandingEntryRec {
    u8 pad0[4];
    u16 msg_id;        // 0x4 message id (YS__MESSAGE__Get)
    u16 episode_id;        // 0x6 episode content id
};
U2C2228_CHECK(WmLandingEntryRec, msg_id, 0x4);
U2C2228_CHECK(WmLandingEntryRec, episode_id, 0x6);
// Key table at worldmap_key_table: a header and 16-byte entries searched with bsearch.
struct WmKeyTable {
    u32 field_0;        // 0x0
    u32 count;          // 0x4 number of 16-byte entries (bsearch length)
    u32 entries[4];     // 0x8 first 16-byte entry
};
U2C2228_CHECK(WmKeyTable, entries, 0x8);

struct WmLanding {
    u32 vtable;                   // 0x0000 vtable word of the landing menu
    u8 pad_0x4[0x8];
    u32 field_c;                  // 0x000c
    u8 pad_0x10[0x8];
    u32 field_18;                 // 0x0018
    TzLayout layout;              // 0x001c  Tz::Layout (IMAGE_FREEZE at 0x34, YI::LAYOUT at 0x4c)
    WmLandingLyt lyt[9];          // 0x00bc 9 layout members (76 bytes each)
    u32 select;                   // 0x0368  Tz::Select object, deleted in destroy
    TzLightCur light_cur;         // 0x036c  Tz::LightCur (built by func_0028d140)
    TzLaySeq ent_a[8];        // 0x0528 first list of up to 8 sequence entries (num_ent_a used)
    TzLaySeq ent_b[8];        // 0x12a8 second list of up to 8 sequence entries (num_ent_b used)
    u32 res_data;               // 0x2028 loaded resource data, released with func_00170950
    u32 story_kind;               // 0x202c probably the story / world kind the menu was opened for, cleared on create
    s32 exit_kind;                // 0x2030  0: none, 1: jump field (destroy)
    s32 state;                    // 0x2034 menu state (2 and 3 set by the close / exit paths), cleared on create
    u32 max_slot;               // 0x2038 probably the number of selectable slots, cleared on create
    s32 num_ent_a;                // 0x203c  used entries of ent_a
    s32 num_ent_b;                // 0x2040  used entries of ent_b
    u32 pending_action;               // 0x2044 action queued for the next update, 0 = none
    u8 pad_0x2048[0x8];
    WmLandingImg img[8];          // 0x2050 8 image members (448 bytes each, see WmLandingImgView)
    u8 pad_0x2e50[0x10];
    u8 obj_2e60[0x1b4];           // 0x2e60  vtable at +0, YI::SEQUENCE at +0x18, s32 at +0x188, word at +0x198
    u8 scroll_bar[0x34];          // 0x3014  Tz::ScrollBar
    u32 select2;                  // 0x3048  Tz::Select object, deleted in destroy when has_select2 is set
    u8 pad_0x304c[0x4];
    u32 has_select2;               // 0x3050 nonzero when select2 is owned and must be deleted in destroy
    u8 pad_0x3054[0xc];
    DkSprite seq[3];          // 0x3060 3 dk sprite members, destroyed as an array
    u8 exit_obj[0x4];             // 0x3528  colour triple (u8), passed to WM_EXIT::jumpField
    u8 rgb16_352c[0x8];           // 0x352c  colour triple (u16)
    u8 obj_3534[0x14];            // 0x3534  20-byte record (copied from the create argument; func_00190128)
    u32 menu_seq;               // 0x3548  first argument of menuitem_alloc_from_pool
    u32 menu_img;               // 0x354c  second argument of menuitem_alloc_from_pool
    u8 obj_3550[0x1b4];           // 0x3550  vtable at +0, YI::SEQUENCE at +0x18
};

U2C2228_CHECK(WmLanding, layout, 0x1c);
U2C2228_CHECK(WmLanding, lyt, 0xbc);
U2C2228_CHECK(WmLanding, select, 0x368);
U2C2228_CHECK(WmLanding, light_cur, 0x36c);
U2C2228_CHECK(WmLanding, ent_a, 0x528);
U2C2228_CHECK(WmLanding, ent_b, 0x12a8);
U2C2228_CHECK(WmLanding, res_data, 0x2028);
U2C2228_CHECK(WmLanding, exit_kind, 0x2030);
U2C2228_CHECK(WmLanding, state, 0x2034);
U2C2228_CHECK(WmLanding, num_ent_a, 0x203c);
U2C2228_CHECK(WmLanding, num_ent_b, 0x2040);
U2C2228_CHECK(WmLanding, pending_action, 0x2044);
U2C2228_CHECK(WmLanding, img, 0x2050);
U2C2228_CHECK(WmLanding, obj_2e60, 0x2e60);
U2C2228_CHECK(WmLanding, scroll_bar, 0x3014);
U2C2228_CHECK(WmLanding, select2, 0x3048);
U2C2228_CHECK(WmLanding, has_select2, 0x3050);
U2C2228_CHECK(WmLanding, seq, 0x3060);
U2C2228_CHECK(WmLanding, exit_obj, 0x3528);
U2C2228_CHECK(WmLanding, rgb16_352c, 0x352c);
U2C2228_CHECK(WmLanding, obj_3534, 0x3534);
U2C2228_CHECK(WmLanding, menu_seq, 0x3548);
U2C2228_CHECK(WmLanding, menu_img, 0x354c);
U2C2228_CHECK(WmLanding, obj_3550, 0x3550);
U2C2228_SIZE(WmLanding, 0x3704);

// worldmap key record (16 bytes): key, then three pairs of u16 ids.
struct WmKeyPair { u16 a, b; };
struct WmKey {
    u32 key;                      // 0x0 search key (bsearch compares this word)
    WmKeyPair pair[3];            // 0x4 three pairs of u16 ids for the key
};
U2C2228_CHECK(WmKey, pair, 0x4);
U2C2228_SIZE(WmKey, 16);
