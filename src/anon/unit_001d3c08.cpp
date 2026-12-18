/*
 * System overview: the Limit and summon table (YS::LIMIT_TABLE) and the special (reaction) command
 *   slot (YS::SPECIAL_COMMAND).
 * What it does in the game: decides which Limits and summons Sora can use right now, loads their
 *   files before use, builds the Limit command menu (enabled, disabled or hidden entries), picks the
 *   limit an ally uses on his own, and keeps the best score per limit; the special command part sets
 *   and clears the reaction command and its picture on the battle command menu.
 * Main functions: SummonRead/ReadById/CheckRead (loading), is_enable/can_exec/CanExec, MakeMenu,
 *   Get/GetLimitEntry, update_score, GetAutoCommand, YS__SPECIAL_COMMAND__set/reset.
 * Globals: sys_limt (the limit table from the system data), ys_player, area_current, the limit file
 *   name buffer and format, region_language.
 * Connections: the player and party objects (YS::OBJ), the battle command menu, and the file cache.
 * Struct layouts: src/anon/unit_001d3c08_structs.hpp.
 */
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/menu_sound.hpp"
#include "unit_001d3c08_structs.hpp"

// 001d3c08 (from src/anon/tiny.cpp)
namespace n001d3c08 {
extern u32 sys_limt asm("sys_limt");
void sys_table_set_limt(u32 a0, u32 a1, u32 a2, u32 a3) asm("sys_table_set_limt");
void sys_table_set_limt(u32 a0, u32 a1, u32 a2, u32 a3) {
    sys_limt = (u32)a0;
}
} // n001d3c08

// 001d3c18 (from src/anon/auto80_199_queue.cpp)
namespace n001d3c18 {
// Limit or summon table: starts loading the file for this entry and, if it has an object
// entry, that object's files too.
void YS__LIMIT_TABLE__SummonRead(u32 limitDataArg) asm("YS__LIMIT_TABLE__SummonRead");
void YS__LIMIT_TABLE__SummonRead(u32 limitDataArg) {
    u32 limitData = limitDataArg;
    u32 filename = YS__LIMIT_TABLE__get_filename(limitData);
    YS__CACHE_BUFF__ReadRequestApdx(filename, 5000, 7, 0);

    u32 p = ((YsLimitData*)limitData)->objentry;
    if (p != 0) {
        YS__OBJENTRY__ReadRequest(p, 5000, 7);
    }
}
} // n001d3c18

// 001d3c78 (from src/anon/perm_001d3c78.cpp)
namespace n001d3c78 {
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
struct O3c_sub
{
  u8 pad[8];
  s32 f8;
};
struct O3c
{
  u8 pad0[0xc];
  O3c_sub *f0c;
  u8 pad1[0x588 - 0x10];
  s32 f588;
  u8 pad2[0xb50 - 0x58c];
  s32 fb50;
};
struct V3c
{
  u8 b0;
  u8 b1;
  u8 b2;
  u8 b3;
  u16 h4;
};
extern O3c *ys_player asm("ys_player");
extern u8 area_current asm("area_current");
s32 YS__PARTY__GetByPart(u8) asm("YS__PARTY__GetByPart");
u32 *func_00177860(s32) asm("_ZN2YS5PARTY11get_abilityEv");
s32 YS__OBJ__is_exist(s32) asm("_Z17YS__OBJ__is_existjjjj");
V3c *YS__ITEM_TABLE__Get(u16) asm("YS__ITEM_TABLE__Get");
s32 func_001c8ab0() asm("_ZN2YS6SUMMON7GetModeEv");
s32 func_001d3f80(u8 *) asm("_ZN2YS7MISSION12GetLimitCostEi");
inline static u32 bit3c(u32 *b, u32 n)
{
  return b[n >> 5] & (1 << (n & 31));
}
// Tells whether the limit command in record `p` can be used now: checks that
// the needed party member is present and the item/ability conditions.
// Returns non-zero when it is enabled.
s32 YS__LIMIT_TABLE__is_enable(u8 *p) asm("YS__LIMIT_TABLE__is_enable");
s32 YS__LIMIT_TABLE__is_enable(u8 *p)
{
  O3c *o = ys_player;
  s32 i;
  u16 id;
  V3c *v;
  s32 r;
  if (!(o->f588 & 0x1000000))
  {
    goto ret0;
  }
  {
    u8 k = p[0x2c];
    if ((k != 0) && (area_current != k))
    {
      r = 0;
      goto ret0;
    }
    if ((!func_001d3f80(p)) && func_001c8ab0())
    {
      r = 0;
      goto out;
    }
    if (o->f0c->f8 & 0x20)
    {
      r = 0;
      goto out;
    }
    for (i = 0; i < 3; i++)
    {
      s32 c = p[i + 1];
      if ((u8) c)
      {
        if ((o->fb50 == 7) && (((u32) (c - 2)) < 2))
        {
          r = 0;
          goto out;
        }
        if (!YS__OBJ__is_exist(YS__PARTY__GetByPart(c)))
        {
          r = 0;
          goto out;
        }
      }
    }

    id = *((u16 *) (p + 0x2a));
    if (!id)
    {
      r = 1;
      goto out;
    }
    v = YS__ITEM_TABLE__Get(id);
    if (v->b2 != 0x13)
    {
      goto ret1;
    }
    if (!bit3c(func_00177860(YS__PARTY__GetByPart(p[1])), v->h4))
    {
      r = 0;
      goto out;
    }
    ret1:
    r = 1;

    goto out;
  }
  ret0:
  r = 0;

  out:
  return r;

}
} // n001d3c78

// 001d3de0 (from src/anon/auto80_199_queue.cpp)
namespace n001d3de0 {
u32 func_00170978(u32 a0) asm("func_00170978");
// Returns the cache buffer status of a limit attack's files (probably whether they are
// loaded).
u32 func_001d3de0(u32 limitDataArg) asm("func_001d3de0");
u32 func_001d3de0(u32 limitDataArg) {
    u32 limitData = limitDataArg;
    u32 result;
    u32 b;
    u8 c;

    if (func_00170978(YS__LIMIT_TABLE__get_filename(limitData)) == 0) {
        result = 0;
        goto end;
    }

    result = ((YsLimitData*)limitData)->objentry;
    if (result == 0) {
        goto set1;
    }

    b = YS__OBJENTRY__GetCacheBuffStatus(result, 0);
    b = b & 1u;
    c = (u8)b;
    b = c;
    if (b != 0) {
        result = 0;
        goto end;
    }

set1:
    result = 1;
end:
    return result;
}
} // n001d3de0

// 001d3e40 (from src/anon/batch_w90.cpp)
namespace n001d3e40 {
s32 YS__OBJ__is_exist(void*) asm("YS__OBJ__is_exist");
u32 YS__LIMIT_TABLE__get_filename(void*) asm("YS__LIMIT_TABLE__get_filename");
s32 func_00170978(u32) asm("func_00170978");
s32 func_001a9758(u32, s32) asm("func_001a9758");
u32 func_0017df58(s32) asm("func_0017df58");
s32 YS__FRIEND__can_sacrifice_leave(u32) asm("YS__FRIEND__can_sacrifice_leave");
u8* YS__PARTY__GetByPart(u8) asm("YS__PARTY__GetByPart");
s32 func_0017e310(void*) asm("func_0017e310");
// Returns 1 if a Limit can be used: its file is loaded, its object entry is ready, both
// allies can leave, and the party members it needs are available.
s32 YS__LIMIT_TABLE__can_exec(u8* self) asm("YS__LIMIT_TABLE__can_exec");
s32 YS__LIMIT_TABLE__can_exec(u8* self)
{
    if (func_00170978(YS__LIMIT_TABLE__get_filename(self)) != 2) return 0;
    if (((YsLimitData*)self)->objentry && !func_001a9758(((YsLimitData*)self)->objentry, 0)) return 0;
    for (s32 i = 0; i < 2; i++) {
        u32 o = func_0017df58(i);
        if (YS__OBJ__is_exist((void*)o) && !YS__FRIEND__can_sacrifice_leave(o)) return 0;
    }
    for (s32 i = 0; i < 3; i++) {
        u8 c = self[1 + i];
        if (c) {
            u8* p = YS__PARTY__GetByPart(c);
            if ((((YsPartyObj*)p)->flags_588 & 0x4000) && !func_0017e310(p)) return 0;
        }
    }
    return 1;
}
} // n001d3e40

// 001d3f38 (from src/anon/batch_w27.cpp)
namespace n001d3f38 {
// Limit table: returns 0 for three limit commands that do not change the idle pose, else
// 1.
s32 YS__LIMIT_TABLE__is_change_idle(u8* p) asm("YS__LIMIT_TABLE__is_change_idle");
s32 YS__LIMIT_TABLE__is_change_idle(u8* p) {
    switch (((YsLimitData*)p)->command_id) {
    case 282:
    case 344:
    case 484:
        return 0;
    }
    return 1;
}
} // n001d3f38

// 001d3f80 (from src/anon/tiny_leaf.cpp)
namespace n001d3f80 {
// Probably returns whether the second party member is in a small id range (0 to 4 after
// adding 56).
u32 func_001d3f80(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_001d3f80");
u32 func_001d3f80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = (u32)(((YsLimitData*)r4)->party[1]);
    r2 = (u32)((s32)r2 + (56));
    r2 = (u32)(r2 & 0x00ffu);
    r2 = ((u32)r2 < 0x00000005u);
    return r2;
}
} // n001d3f80

// 001d3f98 (from src/anon/batch_w28.cpp)
namespace n001d3f98 {
void sprintf(void*, const char*, u32, void*) asm("sprintf");
extern u8 ys_limit_filename_buf[] asm("ys_limit_filename_buf");
extern char ys_limit_filename_fmt[] asm("ys_limit_filename_fmt");
extern u32 region_language asm("region_language");
u8* YS__LIMIT_TABLE__get_filename(u8* p) asm("YS__LIMIT_TABLE__get_filename");
u8* YS__LIMIT_TABLE__get_filename(u8* p) {
    sprintf(ys_limit_filename_buf, ys_limit_filename_fmt, region_language, p + 4);
    return ys_limit_filename_buf;
}
} // n001d3f98

// 001d3fe0 (from src/anon/batch_w63.cpp)
namespace n001d3fe0 {
s32 YS__LIMIT_TABLE__is_enable(void*) asm("YS__LIMIT_TABLE__is_enable");
struct T64 { u32 f0; s32 count; u8 e[1][64]; };
extern T64* sys_limt asm("sys_limt");
// Finds the enabled limit whose command id matches; null if none.
u8* YS__LIMIT_TABLE__Get(u32 id) asm("YS__LIMIT_TABLE__Get");
u8* YS__LIMIT_TABLE__Get(u32 id) {
    for (s32 i = 0; i < sys_limt->count; i++) {
        u8* e = sys_limt->e[i];
        if (YS__LIMIT_TABLE__is_enable(e) && ((YsLimitData*)e)->command_id == id) return e;
    }
    return 0;
}
} // n001d3fe0

// 001d4078 (from src/anon/batch_w98.cpp)
namespace n001d4078 {
struct E1d4 { u8 kind; u8 pad[39]; u16 id; u8 pad2[22]; };
struct T1d4 { u32 f0; s32 n; E1d4 e[1]; };
extern T1d4* sys_limt asm("sys_limt");
extern u32 D_00352738[4] asm("D_00352738");
void YS__LIMIT_TABLE__SummonRead(E1d4*) asm("YS__LIMIT_TABLE__SummonRead");
// Loads the limit (summon) data for limit `id`: id 609 loads the four entries listed in
// a fixed table, any other id loads its matching entry from the limit table.
void YS__LIMIT_TABLE__ReadById(u32 id) asm("YS__LIMIT_TABLE__ReadById");
void YS__LIMIT_TABLE__ReadById(u32 id) {
    s32 i, j;
    if (id == 609) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < sys_limt->n; j++) {
                E1d4* e = &sys_limt->e[j];
                if (e->id == D_00352738[i]) {
                    YS__LIMIT_TABLE__SummonRead(e);
                    break;
                }
            }
        }
        return;
    }
    for (i = 0; i < sys_limt->n; i++) {
        E1d4* e = &sys_limt->e[i];
        if (e->id == id) {
            YS__LIMIT_TABLE__SummonRead(e);
            return;
        }
    }
}
} // n001d4078

// 001d4180 (from src/anon/batch_w97.cpp)
namespace n001d4180 {
struct Ent1d4 { u8 id; u8 pad[63]; };
struct Mgr1d4 { u32 f0; s32 count; Ent1d4 ent[1]; };
extern Mgr1d4* sys_limt asm("sys_limt");
s32 YS__CACHE_BUFF__IsFlushing(void) asm("YS__CACHE_BUFF__IsFlushing");
s32 is_halfword42_zero(Ent1d4*) asm("is_halfword42_zero");
s32 YS__LIMIT_TABLE__is_enable(Ent1d4*) asm("YS__LIMIT_TABLE__is_enable");
s32 func_001d3de0(Ent1d4*) asm("func_001d3de0");
void func_00170320(s32) asm("func_00170320");
void YS__LIMIT_TABLE__SummonRead(Ent1d4*) asm("YS__LIMIT_TABLE__SummonRead");
void func_00170888(u32) asm("func_00170888");
// Loads limit data: if any enabled limit (one per id) is not yet loaded, loads all
// enabled limit entries into the cache buffer.
void YS__LIMIT_TABLE__CheckRead(void) asm("YS__LIMIT_TABLE__CheckRead");
void YS__LIMIT_TABLE__CheckRead(void) {
    u32 mask = 0;
    s32 n = 0;
    s32 any = 0;
    u8 idx[16];
    if (YS__CACHE_BUFF__IsFlushing()) return;
    s32 i;
    for (i = 0; i < sys_limt->count; i++) {
        Ent1d4* e = &sys_limt->ent[i];
        if (mask & (1 << e->id)) continue;
        if (is_halfword42_zero(e)) continue;
        if (!YS__LIMIT_TABLE__is_enable(e)) continue;
        mask |= 1 << e->id;
        idx[n++] = i;
        if (!func_001d3de0(e)) any = 1;
    }
    if (!any) return;
    func_00170320(5000);
    for (i = 0; i < n; i++) YS__LIMIT_TABLE__SummonRead(&sys_limt->ent[idx[i]]);
    func_00170888(0);
}
} // n001d4180

// 001d42d0 (from src/anon/batch_w98.cpp)
namespace n001d42d0 {
struct E1d4 { u8 kind; u8 pad[39]; u16 id; u8 pad2[22]; };
struct T1d4 { u32 f0; s32 n; E1d4 e[1]; };
extern T1d4* sys_limt asm("sys_limt");
struct Ent1d4 { u8 pad[2]; u16 id; u8 cnt; u8 kind; u8 pad2[6]; };
struct List1d4 { u8 pad[8]; s32 n; Ent1d4 e[1]; };
void func_001bc778(void*) asm("func_001bc778");
void YS__COMMAND_MENU__add(void*, u16, s32, s32) asm("YS__COMMAND_MENU__add");
s32 YS__LIMIT_TABLE__CanExec(void) asm("YS__LIMIT_TABLE__CanExec");
s32 func_001b58a8(void) asm("func_001b58a8");
s32 func_001d3f80(E1d4*) asm("func_001d3f80");
s32 is_halfword42_zero(E1d4*) asm("is_halfword42_zero");
s32 YS__LIMIT_TABLE__is_enable(E1d4*) asm("YS__LIMIT_TABLE__is_enable");
s32 YS__LIMIT_TABLE__can_exec(E1d4*) asm("YS__LIMIT_TABLE__can_exec");
// Builds the Limit command menu: one entry per limit type that is enabled, disabled
// (state 5) when it cannot be used now.
void YS__LIMIT_TABLE__MakeMenu(List1d4*, u32, u32, u32) asm("_Z25YS__LIMIT_TABLE__MakeMenujjjj");
void YS__LIMIT_TABLE__MakeMenu(List1d4* L, u32, u32, u32) {
    u32 mask = 0;
    s32 x = YS__LIMIT_TABLE__CanExec();
    func_001bc778(L);
    if (func_001b58a8()) return;
    for (s32 i = 0; i < sys_limt->n; i++) {
        E1d4* e = &sys_limt->e[i];
        if (func_001d3f80(e)) continue;
        if (is_halfword42_zero(e)) continue;
        if (!YS__LIMIT_TABLE__is_enable(e)) continue;
        u32 b = 1 << e->kind;
        if (mask & b) continue;
        mask |= b;
        YS__COMMAND_MENU__add(L, e->id, 0, 1);
        if (x && YS__LIMIT_TABLE__can_exec(e)) continue;
        *(s8*)&L->e[L->n - 1].kind = 5;
    }
}
} // n001d42d0

// 001d4420 (from src/anon/batch_w3727.cpp)
namespace n001d4420 {
struct O_w3727 { u8 pad[0x48c]; s32 x; };
extern O_w3727* ys_player asm("ys_player");
extern u8 D_00351eb8 asm("D_00351eb8");
bool YS__OBJ__is_exist(O_w3727*) asm("YS__OBJ__is_exist");
bool func_001b58a8() asm("func_001b58a8");
s32 func_001c8ab0() asm("func_001c8ab0");
bool YS__MUTEX__is_lock(void*, s32) asm("YS__MUTEX__is_lock");
bool dk__ObjCamera__isMode7() asm("dk__ObjCamera__isMode7");
bool func_001917c0() asm("func_001917c0");
s32 YS__SHEET__is_mpdrive(s32) asm("YS__SHEET__is_mpdrive");
// Returns 1 if Sora can use a limit now: he must exist and have a stat sheet, and no
// blocking state may be active (event, locked mutex, camera mode 7, command check
// failing); he must also not be in MP charge.
s32 YS__LIMIT_TABLE__CanExec() asm("YS__LIMIT_TABLE__CanExec");
s32 YS__LIMIT_TABLE__CanExec() {
    O_w3727* o = ys_player;
    s32 r;
    if (YS__OBJ__is_exist(o) && o->x) goto body;
fail:
    r = 0;
done:
    return r;
body:
    if (func_001b58a8()) goto fail;
    if (func_001c8ab0() != 2) { bool b = !YS__MUTEX__is_lock(&D_00351eb8, 0); if (!b) goto fail; }
    if (dk__ObjCamera__isMode7()) goto fail;
    if (!func_001917c0()) { r = 0; goto done; }
    r = !YS__SHEET__is_mpdrive(o->x);
    goto done;
}
} // n001d4420

// 001d44d8 (from src/anon/batch_w29.cpp)
namespace n001d44d8 {
struct LimitEntry { u8 pad[40]; u16 id; u8 pad2[22]; };
struct LimitTbl { u32 f0; s32 count; LimitEntry e[1]; };
LimitEntry* GetLimitEntry(s32 id) asm("_ZN2Tz6JmInfo13GetLimitEntryEz");
extern LimitTbl* sys_limt asm("sys_limt");
// Finds the limit entry with the given id; null if none.
LimitEntry* GetLimitEntry(s32 id) {
    for (s32 i = 0; i < sys_limt->count; i++) {
        if (sys_limt->e[i].id == id) return &sys_limt->e[i];
    }
    return 0;
}
} // n001d44d8

// 001d4528 (from src/anon/batch_w3.cpp)
namespace n001d4528 {
s32 YS__ITEM__GetNum(u16, u8) asm("YS__ITEM__GetNum");
u32 item_entry_is_owned(u8* p) asm("item_entry_is_owned");
u32 item_entry_is_owned(u8* p) { return YS__ITEM__GetNum(((YsLimitData*)p)->item_id, p[1]) > 0; }
} // n001d4528

// 001d4550 (from src/anon/tiny_auto80_fptr4.cpp)
namespace n001d4550 {
extern u8 save_data asm("save_data");
// Limit or mission: returns the best score saved for this entry.
u32 func_001d4550(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_001d4550");
u32 func_001d4550(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r14, r15;
    r14 = (u32)(((YsLimitData*)r4)->best_score_idx);
    r15 = (u32)&save_data;
    r14 = (u32)(r14 << 1);
    r14 = (u32)(r14 + r15);
    r2 = (u32)(*(u16*)((u32)r14 + (s32)(15688)));
    return r2;
}
} // n001d4550

// 001d4570 (from src/anon/tiny_auto80_queue.cpp)
namespace n001d4570 {
struct LimitScoreV { u8 pad_0[8]; u16 f_8; };
extern u8 save_data asm("save_data");
// Raises the saved best score of a limit to the new score if the new one is higher.
void YS__LIMIT_TABLE__update_score(u8* a0, u32 a1) asm("YS__LIMIT_TABLE__update_score");
void YS__LIMIT_TABLE__update_score(u8* a0, u32 a1) {
    u8* limitScoreV = (u8*)((u32)&save_data + (a0[0] << 1));
    limitScoreV += 15680;
    if ((s32)((LimitScoreV*)limitScoreV)->f_8 < (s32)a1) {
        ((LimitScoreV*)limitScoreV)->f_8 = (u16)a1;
    }
}
} // n001d4570

// 001d45a0 (from src/anon/batch_w329.cpp)
namespace n001d45a0 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct E { u8 b0; u8 b1; u8 pad[38]; u16 h28; u8 pad2[22]; };
struct Tbl { u32 a; s32 n; E e[1]; };
struct X { u8 pad[16]; u32 w10; };
struct Z { u16 h0; };
extern u32 rand_state asm("rand_state");
extern Tbl* sys_limt asm("sys_limt");
s32 YS__LIMIT_TABLE__CanExec(void) asm("YS__LIMIT_TABLE__CanExec");
s32 YS__LIMIT_TABLE__is_enable(E*) asm("YS__LIMIT_TABLE__is_enable");
s32 YS__LIMIT_TABLE__can_exec(E*) asm("YS__LIMIT_TABLE__can_exec");
void* func_0017e668(u8) asm("func_0017e668");
X* func_00177860(void*) asm("func_00177860");
V4* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
Z* YS__COMMAND_ELEM__Get(u16) asm("YS__COMMAND_ELEM__Get");
s32 YS__COMMAND_SLOT__GetStatus(Z*, void*, s32) asm("YS__COMMAND_SLOT__GetStatus");
static inline bool Near(Z* z, void* a) { return YS__COMMAND_SLOT__GetStatus(z, a, 0) < 4; }
// Finds the limit command an ally can use automatically right now (from the limit table,
// range and target checks). Returns the command, or 0.
Z* YS__LIMIT_TABLE__GetAutoCommand(void* self, u32 id) asm("YS__LIMIT_TABLE__GetAutoCommand");
Z* YS__LIMIT_TABLE__GetAutoCommand(void* self, u32 id) {
    if (!YS__LIMIT_TABLE__CanExec()) return 0;
    s32 cnt = 0;
    Z* arr[sys_limt->n];

    for (s32 i = 0; i < sys_limt->n; i++) {
        E* e = &sys_limt->e[i];
        if (e->b1 == 1) continue;
        if (!YS__LIMIT_TABLE__is_enable(e)) continue;
        if (!YS__LIMIT_TABLE__can_exec(e)) continue;
        void* o = func_0017e668(e->b1);
        if (!(func_00177860(o)->w10 & 2)) continue;
        V4* p1 = YS__OBJ__get_pos(o);
        V4* p2 = YS__OBJ__get_pos(self);
        V4 d;
        asm volatile("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)" : : "r"(p1), "r"(p2), "r"(&d) : "memory");
        d.y = 0.0f;
        f32 len;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(len) : "r"(&d) : "$8", "memory");
        if (len > 500.0f) continue;
        Z* z = YS__COMMAND_ELEM__Get(e->h28);
        if (!Near(z, self)) continue;
        if (z->h0 == id) return z;
        arr[cnt] = z;
        cnt++;
    }
    if (cnt > 0) {
        rand_state *= 0x10dcd;
        u32 m = cnt;
        s32 idx = (u64)rand_state / ((0x100000000ull + (m - 1)) / m);
        return arr[idx];
    }
    return 0;
}
} // n001d45a0

// 001d4808 (from src/anon/tiny_leaf.cpp)
namespace n001d4808 {
// Returns whether the limit has no item id.
u32 is_halfword42_zero(u32 a0, u32 a1, u32 a2, u32 a3) asm("is_halfword42_zero");
u32 is_halfword42_zero(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = (u32)(((YsLimitData*)r4)->item_id);
    r2 = ((u32)r2 < 0x00000001u);
    return r2;
}
} // n001d4808

// 001d4818 (from src/anon/batch_w64.cpp)
namespace n001d4818 {
struct B4 { u8 b[4]; };
extern B4 ys_special_command_table[] asm("ys_special_command_table");
extern B4 ys_special_command_type3_init[] asm("ys_special_command_type3_init");
void dk__COMMAND_DRAW__setSpecialCommandImage(u32, u32) asm("dk__COMMAND_DRAW__setSpecialCommandImage");
// Sets the special (reaction) command and its picture; kind 3 also clears its sub slots.
void YS__SPECIAL_COMMAND__set(u32* p, s32 a1, u32 a2, u32 a3, u32 a4) asm("YS__SPECIAL_COMMAND__set");
void YS__SPECIAL_COMMAND__set(u32* p, s32 a1, u32 a2, u32 a3, u32 a4) {
    p[0] = a1;
    dk__COMMAND_DRAW__setSpecialCommandImage(a2, a3);
    p[1] = a4;
    if (a1 == 3) {
        for (u32 i = 0; i < 3; i++) ys_special_command_table[i] = ys_special_command_type3_init[i];
    }
}
} // n001d4818

// 001d48b0 (from src/anon/tiny_auto80_queue.cpp)
namespace n001d48b0 {
struct Obj { u32 f0; u32 f4; };
void dk__COMMAND_DRAW__resetSpecialCommandImage(Obj*) asm("dk__COMMAND_DRAW__resetSpecialCommandImage");
// Clears the special command slot and resets its picture on the battle command menu, if one is set.
void YS__SPECIAL_COMMAND__reset(Obj* o) asm("YS__SPECIAL_COMMAND__reset");
void YS__SPECIAL_COMMAND__reset(Obj* o) {
    if (o->f0 != 0) {
        dk__COMMAND_DRAW__resetSpecialCommandImage(o);
        o->f0 = 0;
        o->f4 = 0;
    }
}
} // n001d48b0

// 001d48e8 (from src/anon/auto80_199_queue.cpp)
namespace n001d48e8 {
// Returns 1 when the special command check passes; otherwise clears the pending special
// command on the linked object (if any) and returns 0.
u32 func_001d48e8(u32* a0) asm("func_001d48e8");
u32 func_001d48e8(u32* a0) {
    u32* s0 = a0;
    if (s0[0] == 0) {
        return 0;
    }
    if (YS__SPECIAL_COMMAND___check() != 0) {
        return 1;
    }
    u32 p = s0[1];
    if (p != 0) {
        YS__STDOBJ__reset_special_command(p);
    }
    return 0;
}
} // n001d48e8

// 001d4940 (from src/anon/batch_w1572.cpp)
namespace n001d4940 {
extern char ys_special_command_menu_type1[] asm("ys_special_command_menu_type1");
extern char ys_special_command_menu_type4[] asm("ys_special_command_menu_type4");
extern char ys_special_command_menu_type5[] asm("ys_special_command_menu_type5");
extern char ys_special_command_menu_type6[] asm("ys_special_command_menu_type6");
extern char ys_special_command_menu_type7[] asm("ys_special_command_menu_type7");
extern char ys_special_command_menu_type8[] asm("ys_special_command_menu_type8");
extern char ys_special_command_menu_type9[] asm("ys_special_command_menu_type9");
extern char ys_special_command_menu_type12[] asm("ys_special_command_menu_type12");
extern char ys_special_command_table[] asm("ys_special_command_table");
void func_00190878(void*, s32, s32) asm("func_00190878");
s32 YS__OBJ__is_exist(s32) asm("YS__OBJ__is_exist");
void func_001bc778(void*) asm("func_001bc778");
void YS__COMMAND_MENU__make_by_table(void*, const char*, s32, void*) asm("YS__COMMAND_MENU__make_by_table");
s32 YS__SPECIAL_COMMAND__make_skateboard_menu(void*, void*, void*) asm("YS__SPECIAL_COMMAND__make_skateboard_menu");
s32 func_001d4bd8(void*, void*, void*) asm("func_001d4bd8");
struct S { u32 type; s32 id; s32 pad; char buf[1]; };
struct NoTail { ~NoTail(){} };
// Checks the special (situation) commands: builds the command menu from the table for
// skateboards and other special cases. Returns nonzero if a menu was made.
s32 YS__SPECIAL_COMMAND___check(S* p, void* a1, void* a2) asm("YS__SPECIAL_COMMAND___check");
s32 YS__SPECIAL_COMMAND___check(S* p, void* a1, void* a2) {
    NoTail nt;
    s32 r;
    if (p->id != 0) {
        r = 0;
        if (YS__OBJ__is_exist(p->id) == 0) return r;
    }
    r = 1;
    if (p->type == 10) return r;
    func_001bc778(a2);
    switch (p->type) {
    case 1: YS__COMMAND_MENU__make_by_table(a2, ys_special_command_menu_type1, 3, 0); break;
    case 2: return YS__SPECIAL_COMMAND__make_skateboard_menu(p, a1, a2);
    case 3: YS__COMMAND_MENU__make_by_table(a2, ys_special_command_table, 3, 0); break;
    case 4: YS__COMMAND_MENU__make_by_table(a2, ys_special_command_menu_type4, 2, 0); break;
    case 5: YS__COMMAND_MENU__make_by_table(a2, ys_special_command_menu_type5, 3, 0); break;
    case 6: YS__COMMAND_MENU__make_by_table(a2, ys_special_command_menu_type6, 1, 0); break;
    case 7: YS__COMMAND_MENU__make_by_table(a2, ys_special_command_menu_type7, 1, 0); break;
    case 8: YS__COMMAND_MENU__make_by_table(a2, ys_special_command_menu_type8, 1, 0); break;
    case 9: YS__COMMAND_MENU__make_by_table(a2, ys_special_command_menu_type9, 3, 0); break;
    case 11: return func_001d4bd8(p, a1, a2);
    case 12: func_00190878(p->buf, p->id, 0); YS__COMMAND_MENU__make_by_table(a2, ys_special_command_menu_type12, 3, p->buf); break;
    }
    return 1;
}
} // n001d4940

// 001d4ae0 (from src/anon/batch_w77.cpp)
namespace n001d4ae0 {
extern char ys_skateboard_command_menu1[] asm("ys_skateboard_command_menu1");
extern char ys_skateboard_command_menu2[] asm("ys_skateboard_command_menu2");
extern char ys_skateboard_command_menu3[] asm("ys_skateboard_command_menu3");
void func_00190878(u8*, u32, s32) asm("func_00190878");
void YS__COMMAND_MENU__make_by_table(u32, const char*, s32, u8*) asm("YS__COMMAND_MENU__make_by_table");
// Builds the skateboard command menu (from one of the skateboard command tables) when
// the player is riding a board; returns 0 otherwise.
s32 YS__SPECIAL_COMMAND__make_skateboard_menu(u8* a, u8* b, u32 c) asm("YS__SPECIAL_COMMAND__make_skateboard_menu");
s32 YS__SPECIAL_COMMAND__make_skateboard_menu(u8* a, u8* b, u32 c)
{
    U1d3c08SkateUser* u = (U1d3c08SkateUser*)b;
    if (!(u->party.flags_160 & 0x4000) || !u->skate_cmd_table) return 0;
    func_00190878(a + 12, ((U1d3c08CmdMenu*)a)->field_4, 0);
    switch (u->skate_cmd_table) {
    case 1: YS__COMMAND_MENU__make_by_table(c, ys_skateboard_command_menu1, 3, a + 12); break;
    case 2: YS__COMMAND_MENU__make_by_table(c, ys_skateboard_command_menu2, 3, a + 12); break;
    case 3: YS__COMMAND_MENU__make_by_table(c, ys_skateboard_command_menu3, 3, a + 12); break;
    }
    return 1;
}
} // n001d4ae0

// 001d4bb8 (from src/anon/tiny_auto80_solver.cpp)
namespace n001d4bb8 {
void YS__SPECIAL_COMMAND__set_entry_488(u32, u32, u32, u32, u32, u32, u32, u32) asm("YS__SPECIAL_COMMAND__set_entry_488");
extern u8 ys_special_command_table asm("ys_special_command_table");
// Stores a special command entry in the special command table.
void YS__SPECIAL_COMMAND__set_entry_488(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("YS__SPECIAL_COMMAND__set_entry_488");
void YS__SPECIAL_COMMAND__set_entry_488(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)&ys_special_command_table;
    r4 = (u32)(r4 << 2);    r14 = (u32)((s32)0u + (488));
    r4 = (u32)(r4 + r15);
    ((U1d3c08SpecialEntry*)r4)->field_0 = (u16)r14;
}
} // n001d4bb8

// 001d4bd8 (from src/anon/auto80_199_queue.cpp)
namespace n001d4bd8 {
// When the object with entry 2113 exists, targets it and adds three commands (ids 1, 617 and 618)
// to command menu `a2`. Returns 1 if added, else 0.
u32 func_001d4bd8(u32 a0, u32 a1, u32 a2) asm("func_001d4bd8");
u32 func_001d4bd8(u32 a0, u32 a1, u32 a2) {
    u32 s17 = a0 + 12;
    u32 s18 = a2;
    u32 s16 = YS__OBJ__SearchByEntry(2113);
    u32 ret = 0;

    if (YS__OBJ__is_exist(s16) == 0) {
        return ret;
    }

    func_00190878(s17, s16, 0);

    u8* e0 = YS__COMMAND_MENU__add(s18, 1, 0, 1);
    e0[6] = 1;

    u8* e1 = YS__COMMAND_MENU__add(s18, 617, s17, 1);
    e1[6] = 3;

    u8* e2 = YS__COMMAND_MENU__add(s18, 618, s17, 1);
    e2[6] = 4;

    ret = 1;
    return ret;
}
} // n001d4bd8

// 001d4c98 (from src/anon/batch_w62.cpp)
namespace n001d4c98 {
void YS__MISSION2D__init(u8*, s32) asm("YS__MISSION2D__init");
void func_001d19e8(u8*, s32) asm("func_001d19e8");
void func_001d16e8(u8*, u32, u32) asm("func_001d16e8");
extern u8 ys_mission2d_vtable[] asm("ys_mission2d_vtable");
extern u8 ys_mission_score_vtable[] asm("ys_mission_score_vtable");
// Mission score constructor: runs the mission 2D base setup, switches to the score
// vtable, clears 128 score entries and resets the score display.
void YS__MISSION_SCORE__MISSION_SCORE(u8* p) asm("YS__MISSION_SCORE__MISSION_SCORE");
void YS__MISSION_SCORE__MISSION_SCORE(u8* p) {
    Mission2D* m = (Mission2D*)p;
    m->field_4 = 0;
    *(u32*)p = (u32)ys_mission2d_vtable;
    m->field_8 = 0;
    m->flags_w = 0;
    YS__MISSION2D__init(p, -1);
    m->dk_counter = 0;
    *(u32*)p = (u32)ys_mission_score_vtable;
    u8* e = p + 57;
    for (s32 i = 127; i >= 0; i--) {
        *e = 0;
        e += 4;
    }
    func_001d19e8(p, -1);
    func_001d16e8(p, 0, 12);
}
} // n001d4c98

// 001d4d28 (from src/anon/batch_w65.cpp)
namespace n001d4d28 {
extern u8 ys_mission2d_vtable[] asm("ys_mission2d_vtable");
extern u8 ys_mission_score_vtable[] asm("ys_mission_score_vtable");
void func_00320400(void*) asm("func_00320400");
void YS__MISSION2D__init(void*, s32) asm("YS__MISSION2D__init");
void func_001d19e8(void*, s32) asm("func_001d19e8");
void func_001d16e8(void*, s32, s32) asm("func_001d16e8");
// Mission score widget constructor: runs the 2D mission base setup, sets the mission
// score vtable, clears the 128 per-entry flag bytes, then resets the score and its
// range.
void YS__MISSION_SCORE__MISSION_SCORE_base(u32* p) asm("YS__MISSION_SCORE__MISSION_SCORE_base");
void YS__MISSION_SCORE__MISSION_SCORE_base(u32* p) {
    p[1] = 0;
    p[0] = (u32)ys_mission2d_vtable;
    p[2] = 0;
    func_00320400(p + 3);
    YS__MISSION2D__init(p, -1);
    p[12] = 0;
    p[0] = (u32)ys_mission_score_vtable;
    u8* q = (u8*)p + 57;
    s32 i;
    for (i = 127; i >= 0; i--) { *q = 0; q += 4; }
    func_001d19e8(p, -1);
    func_001d16e8(p, 0, 12);
}
} // n001d4d28

// 001d4dc0 (from src/anon/batch_w19.cpp)
namespace n001d4dc0 {
// Opens a mission score display with its values.
void YS__MISSION_SCORE__open(u32* p, u32 a, u32 b, u32 c) asm("YS__MISSION_SCORE__open");
void YS__MISSION_SCORE__open(u32* p, u32 a, u32 b, u32 c) {
    p[0x238 / 4] = a;
    p[0x18 / 4] = 9999;
    p[0x23c / 4] = b;
    p[0x240 / 4] = c;
    p[0x2c / 4] = 0;
    ((void (*)(u32*))((u32*)p[0])[1])(p);
}
} // n001d4dc0

// 001d4e00 (from src/anon/tiny_auto80_solver.cpp)
namespace n001d4e00 {
u32 dk__INFORMATION__openCounter(u32, u32, u32, u32, u32, u32, u32, u32) asm("dk__INFORMATION__openCounter");
u32 func_001d16f8(u32, u32, u32, u32, u32, u32, u32, u32) asm("func_001d16f8");
// Mission 2D setup: runs the base function func_001d16f8, then opens an information counter
// (dk__INFORMATION__openCounter) with the mission's values and stores and returns it.
u32 func_001d4e00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("func_001d4e00");
u32 func_001d4e00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 mission2D = a0;
    ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001d16f8)(a0, a1, a2, a3, a4, a5, a6, a7);
    u32 r4 = ((Mission2D*)mission2D)->field_4;
    u32 r9 = mission2D + 44;
    u32 r5 = ((Mission2D*)mission2D)->field_8;
    u32 r10 = mission2D + 24;
    u32 r6 = ((Mission2D*)mission2D)->field_20;
    u32 r7 = 0;
    u32 r11 = ((Mission2D*)mission2D)->field_24;
    u32 r8 = 4;
    u32 ret = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__INFORMATION__openCounter)(r4, r5, r6, r7, r8, r9, r10, r11);
    ((Mission2D*)mission2D)->dk_counter = ret;
    return ret;
}
} // n001d4e00

// 001d4e50 (from src/anon/perm_001d4e50.cpp)
namespace n001d4e50 {
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
struct S1d4e50
{
  u8 busy;
  u8 age;
  u16 id;
};
struct M1d4e50
{
  u8 pad[56];
  S1d4e50 slot[128];
};
struct K1d4e50
{
  u16 id;
  u8 pad[0x28];
  u16 f2a;
};
void YS__MISSION_COUNT__add_decayed(M1d4e50 *, u16, u8) asm("YS__MISSION_COUNT__add_decayed");
// Mission score step: adds a decayed amount to the mission counter for the event in `k`
// (probably points that shrink over time).
void YS__MISSION_SCORE__on_exec(M1d4e50 *m, K1d4e50 *k) asm("YS__MISSION_SCORE__on_exec");
void YS__MISSION_SCORE__on_exec(M1d4e50 *m, K1d4e50 *k)
{
  u16 id;
  S1d4e50 *best;
  s32 i;
  S1d4e50 *s;
  S1d4e50 *hit;
  S1d4e50 *c;
  u8 a;
  if (k->f2a == 0)
  {
    return;
  }
  id = k->id;
  best = 0;
  i = 0;
  s = m->slot;
  for (; i < 128; i++, s++)
  {
    c = s;
    if ((c->busy == 0) && (c->id == id))
    {
      hit = c;
      goto found;
    }
    if ((best == 0) || (best->age > c->age))
    {
      best = c;
    }
  }

  best->id = id;
  best->busy = 0;
  best->age = 0;
  c = best;
  hit = c;
  found:
  a = hit->age;

  hit->age = a + 1;
  YS__MISSION_COUNT__add_decayed(m, k->f2a, a);
}
} // n001d4e50

// 001d4ef0 (from src/anon/batch_w30.cpp)
namespace n001d4ef0 {
u8* table_find_or_add(void*, s32, u32) asm("table_find_or_add");
void YS__MISSION_COUNT__add_decayed(void*, u32, u32) asm("YS__MISSION_COUNT__add_decayed");
// Mission score: counts a hit by attack type and adds its score.
void YS__MISSION_SCORE__on_attack(u8* p, u8* a) asm("YS__MISSION_SCORE__on_attack");
void YS__MISSION_SCORE__on_attack(u8* p, u8* a) {
    u8* v = table_find_or_add(p + 56, 1, a[0]);
    u32 c = v[1];
    v[1] = c + 1;
    YS__MISSION_COUNT__add_decayed(p, ((U1d3c08Attack*)a)->mission_score, c);
}
} // n001d4ef0

