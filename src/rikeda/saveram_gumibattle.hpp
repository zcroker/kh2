#pragma once

#include "../common/types.h"

// One gumi battle record (64 bytes). 54 of them: 9 worlds x 3 missions, twice.
struct GB_REC {
    u8 pad0[24];
    u8 a;           // 0x18 world index
    u8 b;           // 0x19 mission 1..3
    u8 pad1a[6];
    f32 rate;       // 0x20 treasure rate (0..100)
    u8 pad24[28];
};

// Data layout of ryj::SAVERAM_GUMIBATTLE (the class itself declares no members).
struct SAVERAM_GUMIBATTLE_DATA {
    GB_REC rec[54];       // 0x000 9 worlds x 3 missions, twice
    u8 block_counts[0x100];  // 0xd80 byte counters (saveram_gumibattle_add_initial)
    u32 field_e80[20];    // 0xe80 cleared by the constructor
    u32 field_ed0[4];     // 0xed0 cleared by the constructor
};
typedef char check_SAVERAM_GUMIBATTLE_DATA_d80[((u32)&((SAVERAM_GUMIBATTLE_DATA*)0)->block_counts == 0xd80) ? 1 : -1];
typedef char check_SAVERAM_GUMIBATTLE_DATA_e80[((u32)&((SAVERAM_GUMIBATTLE_DATA*)0)->field_e80 == 0xe80) ? 1 : -1];
typedef char check_SAVERAM_GUMIBATTLE_DATA_ed0[((u32)&((SAVERAM_GUMIBATTLE_DATA*)0)->field_ed0 == 0xed0) ? 1 : -1];

// YS::TARGET built on the stack by trap_obj_target_radius (64 bytes).
struct GB_TARGET {
    u8 pad_0[0x20];
    u32 col_20;           // 0x20 collision record filled by YS__TARGET__make_collision
    f32 col_24;           // 0x24 radius read back from the collision record
    u8 pad_28[4];
    u32 field_2c;         // 0x2c cleared before make_collision
    u8 pad_30[0x10];
};
typedef char check_GB_TARGET_2c[((u32)&((GB_TARGET*)0)->field_2c == 0x2c) ? 1 : -1];

extern "C" {
void saveram_gumibattle_add_initial(u8* p);
void gumibattle_records_init_ids(GB_REC* p);
}

namespace ryj {

    class SAVERAM_GUMIBATTLE {
    public:
     SAVERAM_GUMIBATTLE();
     void new_game(void);
     GB_REC* get_record(s32 a0, s32 a1, bool a2);
     f32 get_all_treasure_complete(void);
     bool is_treasure_complete(void);
    };

}  // namespace ryj

