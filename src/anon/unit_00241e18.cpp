/*
 * System overview: the end of the memory card (save/load) screen code (Tz::MCard).
 * What it does in the game: picks a random available entry seeded from the play time (probably a
 *   hint or background picture), and MCard::ChgWorldName tells whether world 4's name is revealed
 *   yet, so save files show the right world name.
 * Connections: the rest of Tz::MCard and the story flags.
 */
// Linked unit 0x00241e18-0x00241f20: Tz::MCard tail.
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../ishi/sequence.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/menu_obj.hpp"
#include "../tozawa/layout.hpp"
#include "../tozawa/laymsg.hpp"
#include "../tozawa/layfile.hpp"
#include "../tozawa/file_address_layout.hpp"
#include "../tozawa/mcard.hpp"

// 00241e18 (was src/anon/auto80_199_queue.cpp)
namespace n00241e18 {
// Picks a random available entry for the memory card screen (probably a hint or
// picture), seeded from the play time. Returns its index.
/*TARGET 00241e18*/
u32 mcard_pick_random_available_entry(void) asm("_Z33mcard_pick_random_available_entryv");
u32 mcard_pick_random_available_entry(void) {
    u32 picks[8];
    u16* entry = D_003717a8;
    s32 index = 0;
    u32* outPick = picks;
    u32 count = 0;

    do {
        u32 available;
        u16 firstId = entry[0];
        if (firstId != 0) {
            available = func_00181500(firstId);
            if (available == 0) {
                available = 1;
                goto decided;
            }
        }
        available = func_00181500(entry[1]);
decided:
        if (available != 0) {
            *outPick = index;
            count += 1;
            outPick += 1;
        }
        index += 1;
        entry = (u16*)((u8*)entry + 4);
    } while (index < 8);

    u32 playTime = dk__Clock__getPlayTime();
    u32 pick = playTime % count;
    return picks[pick];
}
}  // namespace n00241e18

// 00241ed8 (was src/tozawa/mcard.cpp)
namespace Tz { // method 00241ed8
u32 func_00181500(...) asm("func_00181500");
// Returns 1 when world `world` is world 4 and its name has been revealed (story flag);
// used to swap the world name on save files.
/*TARGET 00241ed8*/
u32 MCard::ChgWorldName(s32 world) {
    u32 r14 = (u32)world;
    u32 result = 0u;
    u32 r15 = 4u;
    u32 r4 = 4235u;
    if (r14 == r15) {
        result = func_00181500(r4);
        result = ((u32)0u < (u32)result);
    }
    result = ((u32)0u < (u32)result);
    return result;
}
}  // Tz

// 00241f10 (was src/tozawa/mcard.cpp)
namespace Tz { // method 00241f10
extern u32 m_card_info asm("m_card_info");
/*TARGET 00241f10*/
void* MCard::GetMCInfo() { return reinterpret_cast<void*>(m_card_info); }
}  // Tz

