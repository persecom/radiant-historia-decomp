/* 13 functions from 0x020DAA60 to 0x020DB864 (main), found by ds-decomp. */
#include "common.h"

extern void func_020321cc(s32);
extern void func_020951b4(void);
extern s32 func_020deaf0(void *, s32, s32);
extern s32 func_0202e548(u8);
extern void func_02030878(void *, void *, s32, s32, s32, s32);
extern void func_020db35c(void *, s32);
extern void func_020de0a8(void *);
extern u8 *data_02160a6c;

extern u32 gLcgState[3];
extern u8 *data_02160244;
extern void func_0205b710(void *, s32);
extern void *func_02022558(void *, s32);
extern s32 func_020da4f0(void *, s32);
extern s32 func_020d3160(s32, s32, s32, s32);
extern void func_0206e7a0(u8, void *, void *, u16);
extern void func_0210d27c(s32);
extern void func_020bfd78(s32, s32, u32, s32, s32, void *, u16, s32);
extern void func_0206e990(s32, u16);
/* Compute and apply battle damage from attacker to defender: resist, crit, variance, HP, and floater. */
void func_020daa60(u8 *attacker, u8 *defender, u32 unused, u8 *move, u32 flags)
{
  u8 *def_stats = *((u8 **) (defender + 0x118));
  u32 flags78 = *((u32 *) (def_stats + 0x78));
  s32 mult = 100;
  u8 *atk_stats;
  s32 base_dmg;
  s32 crit_mult;
  s32 is_crit;
  s32 scale;
  s32 dmg;
  if (flags78 & 0x800000)
  {
    func_0205b710(defender, 0x9c);
    mult = 0;
  }
  else
    if (flags & 4)
  {
    if (flags78 & 0x1000000)
    {
      func_0205b710(defender, 0x9d);
      mult = 0;
    }
    else
      if ((*((u32 *) (def_stats + 0x8c))) & 1)
    {
      mult = *((s16 *) (((u8 *) func_02022558(*((void **) (def_stats + 0x60)), 0xa2)) + 6));
    }
  }
  else
    if (flags & 8)
  {
    if (flags78 & 0x2000000)
    {
      func_0205b710(defender, 0x9e);
      mult = 0;
    }
    else
      if ((*((u32 *) (def_stats + 0x8c))) & 2)
    {
      mult = *((s16 *) (((u8 *) func_02022558(*((void **) (def_stats + 0x60)), 0xa3)) + 6));
    }
  }
  def_stats = *((u8 **) (defender + 0x118));
  if (((*((u32 *) (def_stats + 0x8c))) & 0x10) && (mult != 0))
  {
    mult = *((s16 *) (((u8 *) func_02022558(*((void **) (def_stats + 0x60)), 0xa4)) + 6));
  }
  def_stats = *((u8 **) (defender + 0x118));
  if (((*((u32 *) (def_stats + 0x90))) & 0x20) && (mult == 100))
  {
    mult = *((s16 *) (def_stats + 0x9c));
  }
  atk_stats = *((u8 **) (attacker + 0x118));
  is_crit = 0;
  crit_mult = 100;
  if (func_020da4f0(attacker, (*((s16 *) (atk_stats + 0x7c))) + (*((s16 *) (atk_stats + 0x7e)))) != 0)
  {
    crit_mult = 150;
    is_crit = 1;
  }
  scale = func_020d3160(2, 0, 0, 0);
  if (flags & 1)
  {
    base_dmg = *((s32 *) (move + 0xc));
  }
  else
    if (flags & 2)
  {
    base_dmg = *((s32 *) (move + 0x8));
  }
  if (scale == 0)
  {
    scale = 1000;
  }
  dmg = scale * (base_dmg * mult);
  dmg = ((dmg / 100000) * crit_mult) / 100;
  gLcgState[0] = (gLcgState[1] * gLcgState[0]) + gLcgState[2];
  dmg = (dmg * ((u16) (((gLcgState[0] >> 16) * 5) >> 16) + 98)) / 100;
  if (dmg <= 0)
  {
    dmg = 1;
  }
  if (mult == 0)
  {
    dmg = 0;
  }
  {
    u8 *s = *((u8 **) (defender + 0x118));
    u32 f8c = *((u32 *) (s + 0x8c));
    u32 f90;
    if ((f8c & 8) && (!(f8c & 0x800)))
    {
      dmg = 0;
    }
    if (f8c & 0x200)
    {
      dmg = 0;
    }
    f90 = *((u32 *) (s + 0x90));
    if (f90 & 1)
    {
      dmg = 0;
    }
    if ((f90 & 2) && (flags & 4))
    {
      dmg = 0;
    }
    if ((f90 & 4) && (flags & 8))
    {
      dmg = 0;
    }
    if ((s[0] == 0) && ((*((u32 *) ((*((u8 **) (defender + 0x128))) + 0x18))) & 2))
    {
      u8 fx[0x18];
      dmg /= 2;
      *((u8 *) (fx + 0xc)) = 0;
      *((u16 *) (fx + 0xe)) = 0;
      *((u8 *) (fx + 0x10)) = 0;
      *((u16 *) (fx + 0x12)) = 0;
      *((u8 *) (fx + 0x14)) = 0;
      *((u32 *) (fx + 0x0)) = 0;
      *((u32 *) (fx + 0x4)) = 0;
      *((u32 *) (fx + 0x8)) = 0;
      func_0206e7a0(6, defender, fx, 0);
      func_0210d27c(0x6a);
    }
  }
  if ((mult == 0) && (!((*((u32 *) ((*((u8 **) (defender + 0x128))) + 0x18))) & 2)))
  {
    u8 fx[0x18];
    *((u8 *) (fx + 0xc)) = 0;
    *((u16 *) (fx + 0xe)) = 0;
    *((u8 *) (fx + 0x10)) = 0;
    *((u16 *) (fx + 0x12)) = 0;
    *((u8 *) (fx + 0x14)) = 1;
    *((u32 *) (fx + 0x0)) = 0;
    *((u32 *) (fx + 0x4)) = 0;
    *((u32 *) (fx + 0x8)) = 0;
    func_0206e7a0(6, defender, fx, 0);
    func_0210d27c(0x13);
  }
  atk_stats = *((u8 **) (attacker + 0x118));
  if ((*((u32 *) (atk_stats + 0x78))) & 8)
  {
    *((s16 *) (attacker + 0x1c4)) += (s16) dmg;
    *((u32 *) (atk_stats + 0x8c)) |= 0x400;
  }
  if (flags & 0x10)
  {
    *((s16 *) (defender + 0x1c6)) += (s16) dmg;
    return;
  }
  if (flags & 0x20)
  {
    s32 total;
    *((s16 *) (defender + 0x1c6)) += (s16) dmg;
    total = *((s16 *) (defender + 0x1c6));
    *((s32 *) ((*((u8 **) (defender + 0x118))) + 4)) -= total;
    if ((*((s32 *) ((*((u8 **) (defender + 0x118))) + 4))) <= 0)
    {
      *((s32 *) ((*((u8 **) (defender + 0x118))) + 4)) = 0;
    }
    if ((*((u32 *) (defender + 0x80))) & 0x800)
    {
      if ((*((s32 *) ((*((u8 **) (defender + 0x118))) + 4))) <= 0)
      {
        *((s32 *) ((*((u8 **) (defender + 0x118))) + 4)) = 1;
      }
    }
    if (data_02160244[0x16f] == 1)
    {
      func_020bfd78(0x80, 0x60, flags, 3, total, defender, *((u16 *) (defender + 0x90)), 2);
    }
    else
    {
      func_020bfd78(0x80, 0x60, flags, 1, total, defender, *((u16 *) (defender + 0x90)), 2);
    }
    return;
  }
  *((s32 *) ((*((u8 **) (defender + 0x118))) + 4)) -= dmg;
  if ((*((s32 *) ((*((u8 **) (defender + 0x118))) + 4))) <= 0)
  {
    *((s32 *) ((*((u8 **) (defender + 0x118))) + 4)) = 0;
  }
  if ((*((u32 *) (defender + 0x80))) & 0x800)
  {
    if ((*((s32 *) ((*((u8 **) (defender + 0x118))) + 4))) <= 0)
    {
      *((s32 *) ((*((u8 **) (defender + 0x118))) + 4)) = 1;
    }
  }
  if (data_02160244[0x16f] == 1)
  {
    func_020bfd78(0x80, 0x60, flags, 3, dmg, defender, *((u16 *) (defender + 0x90)), 2);
  }
  else
  {
    func_020bfd78(0x80, 0x60, flags, 1, dmg, defender, *((u16 *) (defender + 0x90)), 2);
  }
  if (is_crit != 0)
  {
    if ((*((u16 *) (defender + 0x8e))) == 0x353)
    {
      func_0206e990(0x87, *((u16 *) (defender + 0x90)));
    }
    else
    {
      func_0206e990(0x68, *((u16 *) (defender + 0x90)));
    }
  }
}
