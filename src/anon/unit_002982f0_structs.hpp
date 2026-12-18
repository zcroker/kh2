/*
 * The Album page of Jiminy's Journal (Tz::JmAlbum). An album entry has the message ids of the
 * screen text and the first list row; the Tz::JmNewInfo work holds the album "seen" bits per
 * world. Used by unit_002982f0.cpp.
 */
#ifndef UNIT_002982F0_STRUCTS_HPP
#define UNIT_002982F0_STRUCTS_HPP
// Struct views used by unit_002982f0.cpp (Tz::JmAlbum).
#include "../common/types.h"
#include <stddef.h>

// Album entry returned by func_002983d8.
struct JmAlbumEntry {
    u8 pad_0[8];
    u16 msg_id;   // 0x08 message id for the screen text
    u16 row_msg_id;   // 0x0a message id for the first list row
};
typedef char check_JmAlbumEntry_field_8[(offsetof(JmAlbumEntry, msg_id) == 0x8) ? 1 : -1];
typedef char check_JmAlbumEntry_field_a[(offsetof(JmAlbumEntry, row_msg_id) == 0xa) ? 1 : -1];

// Tz::JmNewInfo work (func_002a9d68).
struct JmNewInfoWork {
    u8 pad_0[0x44];
    u32 album_flags[1];  // 0x44 album "seen" bits, indexed by world word + bit / 32 (Tz::JmNewInfo::SetAlbumFlg)
};
typedef char check_JmNewInfoWork_album_flags[(offsetof(JmNewInfoWork, album_flags) == 0x44) ? 1 : -1];

#endif
