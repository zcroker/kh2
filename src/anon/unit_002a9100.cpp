/*
 * System overview: part of the Journal's quest page (Tz::JmQuest).
 * What it does in the game: Tz::JmQuest::ChkQuestInfo builds the display table from the usable
 *   quest rows: a key row when the id changes, a group row when the value changes, then the row
 *   itself.
 * Globals: jm_quest_work (the quest page work area).
 * Connections: the other Journal (Jm) pages.
 */
// Linked unit 0x002a9100-0x002a92a0 (jump table builder; was whole asm in src/anon/batch_w3874.s).
#include "../common/types.h"

namespace n002a9100 {
struct JmEnt { s8 id; s8 idx; u16 val; };
struct JmTable { s32 count; JmEnt e[192]; };
struct JmSrc { u16 id; u16 val; u8 pad[12]; };
struct JmData { u8 pad[8]; s32 count; s32 pad2; JmSrc src[1]; };
extern JmTable* jm_quest_work asm("jm_quest_work");
JmData* JmInfo_GetData(s32) asm("_ZN2Tz6JmInfo7GetDataEi");
void memset(void*, u32, u32) asm("_Z6memsetjjjj");
s32 Tz__JmQuest__GetQuestStat(JmSrc*) asm("Tz__JmQuest__GetQuestStat");
/*TARGET 002a9100*/
// Builds the table from the usable source rows: a key row (idx -1, val 0) when the id changes, a group
// row (idx -1) when the val changes, then the row itself (idx = source index).
// Plain stores through the global, no helpers. The preheader order (move s7,s4 before li s6,-1) is the
// loop pass hoisting the compare's %hi(jm_quest_work) in its first run, which this 70-insn loop only gets
// with -fmove-all-movables; the reloads after each store need -fno-strict-aliasing.
void Tz__JmQuest__ChkQuestInfo(void) asm("Tz__JmQuest__ChkQuestInfo");
void Tz__JmQuest__ChkQuestInfo(void) {
    s32 n = 0;
    s32 i = 0;
    JmData* d = JmInfo_GetData(8);
    JmSrc* src = d->src;
    memset(jm_quest_work, 0, 0x304);
    for (; i < d->count; i++) {
        JmSrc* s = &src[i];
        if (Tz__JmQuest__GetQuestStat(s) == 0) continue;
        if (n == 0 || jm_quest_work->e[n - 1].id != s->id) {
            jm_quest_work->e[n].id = s->id;
            jm_quest_work->e[n].idx = -1;
            jm_quest_work->e[n].val = 0;
            n++;
        }
        if (jm_quest_work->e[n - 1].val != s->val) {
            jm_quest_work->e[n].id = s->id;
            jm_quest_work->e[n].idx = -1;
            jm_quest_work->e[n].val = s->val;
            n++;
        }
        jm_quest_work->e[n].id = s->id;
        jm_quest_work->e[n].idx = i;
        jm_quest_work->e[n].val = s->val;
        n++;
    }
    jm_quest_work->count = n;
}
}  // namespace n002a9100
