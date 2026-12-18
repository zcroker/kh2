/*
 * System overview: small file for Tz::MCard::ChkFileSize (tz__MCard__ChkFileSize: counts
 *   memory-card records that match the save table), probably kept apart from its neighbours because
 *   it needs its own compile options (see the file name suffix).
 * 1 function is built from this file.
 * Classes touched: Tz::MCard (1).
 */
#include "../common/types.h"

/* Tz__MCard__ChkFileSize: counts memory-card records that match the save table. Built with -fmove-all-movables (_mam). */
typedef struct Rec { u8 pad[16]; s32 val; u8 pad2[12]; char name[32]; } Rec;
typedef struct Ent { char* name; s32 val; } Ent;
typedef struct Cur { s8 a, b; } Cur;
extern Cur* m_card_info;
extern Rec* mcard_dir_entries;
extern char* mcard_fname_buf;
extern char str_mcard_dotdot[];
extern char str_mcard_dot[];
extern Ent mcard_file_size_table[];
extern Ent D2_01dae688[] asm("mcard_file_size_table");
void Tz__MCard__MakeFname(s32);
s32 mcard_gftmax_w8017(s32, s32) asm("_ZN2YI5MCARD15GetFileTableMaxEii");
s32 strcmp(const char*, const char*);
s32 round_up_1024(s32);
s32 mcard_calc_file_size(s32);
s32 Tz__MCard__ChkFileSize(s32 mode)
{
    s32 cnt = 0;
    s32 sum = 0;
    Rec* r = mcard_dir_entries;
    s32 i, n, j;
    Tz__MCard__MakeFname(m_card_info->b);
    n = mcard_gftmax_w8017(m_card_info->a, 0);
    for (i = 0; i < n; i++, r++) {
        if (strcmp(r->name, str_mcard_dotdot) && strcmp(r->name, str_mcard_dot)) {
            Ent* e = mcard_file_size_table;
            sum += round_up_1024(r->val);
            if (strcmp(r->name, mcard_fname_buf) == 0) {
                if (mode == 0) {
                    { s32 rv = r->val; while (0); /* empty loop: its notes keep r->val loaded before e[2].val, as the original */ if (__builtin_expect(rv >= e[2].val, 0)) cnt++; }
                } else if (r->val == D2_01dae688[2].val) cnt++;
            } else {
                for (j = 0; j < 2; j++, e++) {
                    if (!strcmp(r->name, e->name)) {
                        if (mode == 0) {
                            if (r->val >= e->val) cnt++;
                        } else if (r->val == e->val) cnt++;
                    }
                }
            }
        }
    }
    s32 res;
    if (mode == 0) {
        res = 0;
        if (3 == cnt || sum >= mcard_calc_file_size(0)) res = 1;
    } else res = cnt == 3;
    return res;
}
