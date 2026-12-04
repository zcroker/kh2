/* found by decomp-permuter (nightly.py) */
extern "C" {


typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef signed long long s64;
typedef float f32;
union BD_VALUE
{
  s32 i;
  f32 f;
  void *p;
  u32 u;
};
u8 *YS__ITEM_TABLE__Get(void);
s32 Tz__IShopInfo__GetItemStat(void);  // 0x002642a8: definition moved into src/anon/unit_002640a8.cpp

}
