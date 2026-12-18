/*
 * System overview: Item and treasure tables, first part (0x1a8098-0x1a82b0): look-ups in the loaded
 *   item table (24-byte entries) and treasure table (12-byte entries), and a ring of the last 8
 *   treasures opened.
 * Classes: YS::ITEM_TABLE (3), YS::TREASURE::TABLE (2).
 * Functions: YS::ITEM_TABLE::Get, YS::ITEM_TABLE::get_param, YS::TREASURE::TABLE::Get,
 *   YS::TREASURE::TABLE::GetEvent, YS::ITEM_TABLE::Each, sys_table_set_item, sys_table_set_trsr,
 *   func_001a8158, func_001a8168.
 * Uses: item_stat_find, sys_table_set_item_stat.
 */
#include "../common/types.h"

// Item and treasure tables, first part (0x1a8098-0x1a82b0): look-ups in the loaded item table (24-byte
// entries) and treasure table (12-byte entries), and a ring of the last 8 treasures opened.

namespace YS {
// One item table entry (24 bytes).
struct ITEM_TABLE {
    u16 id;       // 0
    u8 type;       // 2
    u8 flags;
    u16 f_4;      // 4
    u16 f_6;      // 6
    u16 a;        // 8
    u16 b;        // 10
    u8 pad12[8];
    u16 c;        // 20
    u16 pad22;
    static const ITEM_TABLE* Each(const ITEM_TABLE* p);
};
}  // namespace YS

struct ITEM_FILE {
    u32 magic;
    s32 n;
    YS::ITEM_TABLE e[1];
};

// One treasure entry (12 bytes).
struct TBOX {
    u16 id;       // 0
    u16 item;     // 2
    u8 type;      // 4: 0 box, 1 event
    u8 world;     // 5
    u8 room;      // 6
    u8 no;        // 7
    u8 pad8[2];
    u16 flag;     // 10: bit in the opened-flags array (0: none)
};

struct TBOX_FILE {
    u16 pad;
    u16 n;
    TBOX e[1];
};

struct RING_ENT { u32 a; u32 b; u32 c; };

struct RING {
    s32 head;
    s32 tail;
    RING_ENT e[8];
    RING() { head = 0; tail = 0; }
};

// 0x1a82b0 (the treasure table iterator) stays a separate function: it only matches without
// interblock scheduling. The second part is unit_001a82f0.cpp.
extern "C" {
ITEM_FILE* D_01c6cb90 __attribute__((aligned(8)));
TBOX_FILE* D_01c6cb98 __attribute__((aligned(8)));
}
#define s_item D_01c6cb90
#define s_tbox D_01c6cb98

extern "C" {
extern void* ys_player;
extern u32 D_0032dedc[];
void sys_table_set_item_stat(void*);
s32 item_stat_find(u32);
u32 YS__MESSAGE__Get(u32);
u32 func_0016a070(void*);
s32 YS__ITEM__WhereGet(u32, u32, u32);
void YS__ITEM__Get(u32, s32, u32);
void YS__ITEMPIC__ReadImage(u32);
void dk__TREASURE_INFO__openBoxInfo(u32, u32);

void sys_table_set_item(ITEM_FILE* f) {
    s_item = f;
    sys_table_set_item_stat(&f->e[f->n]);
}

// Returns the item table entry with the given id, or 0.
YS::ITEM_TABLE* YS__ITEM_TABLE__Get(u32 id) {
    ITEM_FILE* t = s_item;
    s32 n = t->n;
    YS::ITEM_TABLE* e = t->e;
    for (s32 i = 0; i < n; i++, e++) {
        if (e->id == id) return e;
    }
    return 0;
}
}

// Steps through the item table: returns the first entry for null, else the next one or null at the end.
const YS::ITEM_TABLE* YS::ITEM_TABLE::Each(const ITEM_TABLE* p) {
    if (!p) return s_item->e;
    p++;
    return p < &s_item->e[s_item->n] ? p : 0;
}

extern "C" {
s32 func_001a8158(void) {
    return s_item->n;
}

s32 func_001a8168(YS::ITEM_TABLE* p) {
    return p - s_item->e;
}

// Returns the stat entry of an item: by its equip id for equipment types, by its other id for types 14-15, else
// 0.
s32 YS__ITEM_TABLE__get_param(u8* p) {
    switch (p[2]) {
    case 2 ... 13: return item_stat_find(((YS::ITEM_TABLE*)p)->f_6);
    case 14 ... 15: return item_stat_find(((YS::ITEM_TABLE*)p)->f_4);
    }
    return 0;
}

void sys_table_set_trsr(TBOX_FILE* f) {
    s_tbox = f;
}

// Finds a treasure box by world, room and number.
TBOX* YS__TREASURE__TABLE__Get(u32 world, u32 room, u32 no) {
    s32 i;
    TBOX* e = s_tbox->e;
    for (i = 0; i < s_tbox->n; i++, e++) {
        if (!e->type && e->world == world && e->room == room && e->no == no) return e;
    }
    return 0;
}

// Finds the treasure box table entry of event type with the given id.
TBOX* YS__TREASURE__TABLE__GetEvent(u32 id) {
    TBOX_FILE* t = s_tbox;
    TBOX* e = t->e;
    for (s32 i = 0; i < t->n; i++, e++)
        if (e->type == 1 && e->id == id) return e;
    return 0;
}

}
