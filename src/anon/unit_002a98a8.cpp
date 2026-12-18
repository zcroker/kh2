/*
 * System overview: part of the Journal's quest page (Tz::JmQuest).
 * What it does in the game: Tz::JmQuest::UpdateNewMark marks the visible quests (up to 10) that are
 *   not finished and not yet seen as seen, so their "new" mark goes away.
 * Connections: the quest list builder in unit_002a9100.cpp and the other Journal pages.
 */
// Linked unit 0x002a98a8-0x002a99c8 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include <stdarg.h>
#include "../tozawa/jm_newinfo.hpp"
#include "../tozawa/jm_complete.hpp"
#include "../tozawa/jm_puzzle.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"

// 002a98a8 (was src/anon/batch_w3776_nsr.cpp)
namespace n002a98a8 {
struct Ent4 { u8 a; s8 b; u8 c, d; };
struct Tbl { s32 count; Ent4 e[1]; };
u8* func_002a9d68(void) asm("func_002a9d68");
void func_00287bc0(void) asm("func_00287bc0");
s32 func_0028b038(u32) asm("func_0028b038");
u32 obj_type8_entry(s32) asm("obj_type8_entry");
s32 Tz__JmQuest__GetQuestStat(u32) asm("Tz__JmQuest__GetQuestStat");
void Tz__JmNewInfo__SetQuestFlg(s32) asm("Tz__JmNewInfo__SetQuestFlg");
extern u32 jiminy_list_sel asm("jiminy_list_sel");
extern Tbl* jm_quest_work asm("jm_quest_work");
// Journal quest page: for the up to 10 visible quests that are not finished (state 3)
// and not yet seen, marks them as seen.
void Tz__JmQuest__UpdateNewMark(void) asm("Tz__JmQuest__UpdateNewMark");
void Tz__JmQuest__UpdateNewMark(void) {
    u8* p = func_002a9d68();
    func_00287bc0();
    s32 base = func_0028b038(jiminy_list_sel);
    s32 n = jm_quest_work->count;
    if (n > 10) n = 10;
    s32 i;
    for (i = 0; i < n;) {
        s32 k = base + i;
        i++;
        s32 c = jm_quest_work->e[k].b;
        if (c < 0) continue;
        if (Tz__JmQuest__GetQuestStat(obj_type8_entry(c)) == 3) continue;
        s32 d = jm_quest_work->e[k].b;
        u32* bits = (u32*)(p + 148);
        if (bits[(u32)d >> 5] & (1 << (d & 31))) continue;
        Tz__JmNewInfo__SetQuestFlg(d);
    }
}
}  // namespace n002a98a8

