/* 17 functions from 0x02045E60 to 0x02046E30 (main), found by ds-decomp. */
#include "common.h"
extern u8 *data_0216020c, *data_02160aec;
extern u16 data_02162908[];
extern u32 data_0216281c;
extern u8 *func_020becfc(void);
extern u8 *func_02044f70(void);
extern u8 *func_020f0aa4(s32);
extern void func_020581b8(void), func_02058a08(void), func_02059128(void), func_02058e08(void), func_02059700(void);
extern s32 func_02059abc(void), func_0205a464(void);
extern void func_020bdcc0(s32),func_020bdd84(s32),func_02108eec(s32,s32),func_020a18f8(void);


extern u32 data_02155c3c;
extern u8 *data_021600b8;
extern void *func_0210c594(s32, u32);
extern void func_021167ac(void *, s32);
extern void func_021168f8(void *, void *);
extern void func_020a994c(void *);
extern void func_020a98a0(void *);
extern void func_02046760(u8 *);
extern void func_020f58c0(void *);
typedef struct {
    u16 unk[7];
} Unk14;
extern const Unk14 data_0213f2e4;
typedef struct {
    u16 unk[10];
} Unk20;
extern const Unk20 data_0213f308;
extern u8 *data_02160204;
extern u8 data_021464f8[36];
extern u8 *data_021600ac;
extern void func_0210eb98(void *, u16, u16);
extern u16 func_020f57e8(void);
extern void func_021167f0(void *, void *);
extern void func_021098ac(void *);
extern u8 *data_021600bc;
extern void func_0204798c(void);
extern void func_02051ef4(void);
extern void func_0210d9e4(void *);
extern void func_0210dae0(void *);

extern u8 *data_021600b0;
extern const Unk20 data_0213f2f4;
extern void func_0209dfdc(void);
extern void func_020a3bbc(s32);
extern void func_020a2574(void);
extern void func_021099f8(void *);
extern void func_020469ac(void);
extern void func_0204690c(u32, s32);
extern void func_020a2534(void);
#pragma optimization_level 3
void func_02045e60(s32 unused_arg)
{
  s32 zero;
  u8 *mode;
  s32 *pos;
  u8 *system;
  s32 *new_var;
  u8 *state = data_021600ac;
  pos = *((s32 **) (state + 0x68));
  system = func_020becfc();
  mode = func_02044f70();
  zero = 0;
  u8 *obj;
  if (data_02160204[0x7e])
  {
    goto done;
  }
  *((s32 *) (data_021600b0 + 0xa0)) = zero;
  switch (*((u32 *) (state + 0x10)))
  {
    case 0:
    case 1:
    case 2:
    case 3:
    case 5:
    case 6:
    case 8:
    case 9:
    case 10:
    case 11:
      break;
    case 4:
      if (data_02162908[2] == 0)
      {
        *((s32 *) (state + 0x10)) = zero;
      }
      break;
    case 7:
      *((u32 *) (data_021600b0 + 0xa0)) |= 1;
      break;
    case 12:
      if ((*((s32 *) (mode + 4))) == 2000)
      {
        func_020581b8();
      }
      else if ((*((s32 *) (mode + 4))) == 2001)
      {
        if ((*((u32 *) (mode + 12))) & 2)
        {
          func_02058a08();
        }
        else if ((*((u32 *) (mode + 12))) & 4)
        {
          func_02059128();
        }
      }
      break;
  }
  if (((((*((s32 *) (mode + 4))) == 2001) && (!((*((u32 *) (mode + 12))) & 2))) && (!((*((u32 *) (mode + 12))) & 4))) && (!((*((u32 *) (mode + 12))) & 8)))
  {
    func_02058e08();
  }
  if ((*((s32 *) (mode + 4))) == 2000)
  {
    obj = data_0216020c;
    if (obj[0xd0] & 1)
    {
      if (obj[0xd0] & 2)
      {
        *((volatile s16 *) (obj + 0xd2)) += 4;
        *((s32 *) (obj + 0xd4)) = (*((volatile s16 *) (obj + 0xd2))) + 0x8000;
        if ((*((s32 *) (obj + 0xd4))) > 0x8300)
        {
          obj[0xd0] &= 0xfd;
          obj[0xd0] |= 4;
        }
      }
      else if (obj[0xd0] & 4)
      {
        *((volatile s16 *) (obj + 0xd2)) -= 4;
        *((s32 *) (obj + 0xd4)) = (*((volatile s16 *) (obj + 0xd2))) + 0x8000;
        if ((*((s32 *) (obj + 0xd4))) < 0x7e80)
        {
          obj[0xd0] &= 0xfb;
          obj[0xd0] |= 2;
        }
      }
    }
  }
  else if ((*((s32 *) (mode + 4))) == 2001)
  {
    u8 *entry;
    s32 *anim;
    *((s32 *) (data_0216020c + 0xd4)) = 0x8000;
    entry = func_020f0aa4(501);
    if (entry)
    {
      u32 i = 0;
      *((s32 *) (entry + 28)) = i;
      anim = *((s32 **) ((*((u8 **) entry)) + 256));
      if ((*((s32 **) ((*((u8 **) entry)) + 256))) && (!((*((u16 *) (func_020becfc() + 216))) & 1)))
      {
        for (; i < data_0216281c; i++)
        {
          *anim += 4096;
        }
        if ((*anim) >= 0x6a4000)
        {
          *anim = zero;
        }
      }
    }
    if ((*((u32 *) (mode + 12))) & 2)
    {
      if (!((*((u16 *) (system + 216))) & 1))
      {
        func_02059700();
      }
    }
    else
    {
      do
      {
      }
      while (0);
      if ((*((u32 *) (mode + 12))) & 4)
      {
        if (!func_02059abc())
        {
          *((s32 *) mode) = 2;
          data_02160204[216] = 2;
          func_02108eec(0, 1000);
          func_02108eec(1, 1000);
          *((s32 *) (data_021600ac + 12)) = 1;
        }
      }
      else if ((*((u32 *) (mode + 12))) & 8)
      {
        if (!func_0205a464())
        {
          func_020bdcc0(2);
          func_020bdd84(2);
          data_02160204[216] = 2;
          data_02160204[285] |= 1;
          func_02108eec(0, 1000);
          func_02108eec(1, 1000);
          *((s32 *) (data_021600ac + 12)) = 1;
        }
      }
    }
  }
  *((s32 *) (data_02160aec + 0x58d28)) = pos[0];
  *((s32 *) (data_02160aec + 0x58d2c)) = pos[1];
  *((s32 *) (data_02160aec + 0x58d30)) = pos[2];
  obj = data_0216020c;
  if (obj)
  {
    s32 z = *((s32 *) (obj + 0xb4));
    s32 x = *((s32 *) (obj + 0xac));
    s32 y = *((s32 *) (obj + 0xb0));
    if ((*((s32 *) (mode + 4))) != 2001)
    {
      *((s32 *) (obj + 0xa0)) = x - 0x8000;
      new_var = (s32 *) (obj + 0xa4);
      *new_var = z - 0xa000;
      *((s32 *) (obj + 0xa8)) = y + 0x80000;
    }
    else
    {
      *((s32 *) (obj + 0xa0)) = x << 12;
      *new_var = z << 12;
      *((s32 *) (obj + 0xa8)) = y << 12;
    }
  }
  done:
  func_020a18f8();
}
