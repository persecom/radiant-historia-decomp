/* 33 functions from 0x02118234 to 0x021191F0 (main), found by ds-decomp. */
#include "common.h"
typedef struct { u8 pad[0x100]; u16 entries[128][4]; u8 tail[0x40]; } UnkOamBuffer;
extern UnkOamBuffer data_0216e274[];
typedef struct { u32 type; u16 first, last, unk_08, affineFirst, affineLast, affineLimit; u32 unk_10, full; } OamManager_2118234;
typedef void (*OamFn)(void *, u32, u32);
extern OamFn data_02155e9c[5];
extern void func_02003770(void *, u32, u32);
extern void func_020037d4(void *, u32, u32);
extern void func_02006dc4(void *, u32);
static inline u8 *GetOamEntries(u32 index) { return ((UnkOamBuffer *)data_0216e274)[index].pad + 0x100; }
extern u32 data_02145ba4;
extern void func_02006d8c(void *,u32);
extern void func_02008568(u32,void *,u32,u32,u32);
extern void func_02008e24(u32,void *,u32);

extern void func_02118234(void *);
extern void func_02118430(void *);
#pragma push
#pragma opt_peephole off
void func_02118234(void *arg0)
{
  u16 start;
  u16 end;
  OamFn fn;
  u16 i;
  u16 offset;
  u16 count;
  u8 *dst;
  int new_var;
  u8 *oam;
  u32 type;
  OamManager_2118234 *p = arg0;
  if (p->full != 0)
  {
    type = p->type;
    start = p->first;
    end = p->last;
    oam = GetOamEntries(type);
    i = ((end - start) + 1) * 8;
    new_var = start * 8;
    offset = new_var;
    func_02006dc4(oam + (start * 8), i);
    switch (type)
    {
      case 0:
        func_02003770(oam + new_var, offset, i);
        break;

      case 1:
        func_020037d4(oam + new_var, offset, i);
        break;

    }

    return;
  }
  else
  {
    u16 offset1;
    u16 count1;
    u8 *dst1;
    type = p->type;
    start = p->first;
    end = p->last;
    oam = GetOamEntries(type);
    dst1 = oam + (start * 8);
    count1 = (end - start) + 1;
    offset1 = start * 8;
    fn = data_02155e9c[type];
    for (i = 0; i < count1; i++)
    {
      fn(dst1, offset1, 6);
      offset1 += 8;
      dst1 += 8;
    }

  }
  {
    s32 t = 0;
    if (p->affineLimit <= (p->affineLast + 1))
    {
      if (p->affineFirst <= p->affineLast)
      {
        t = 1;
      }
    }
    if (t == 0)
    {
      return;
    }
  }
  {
    OamFn fn2;
    u16 i2;
    u16 offset2;
    u16 count2;
    u8 *dst2;
    type = p->type;
    oam = GetOamEntries(type);
    start = p->affineFirst;
    dst2 = oam + (start * 32);
    count2 = (((volatile OamManager_2118234 *) p)->affineLast - start) + 1;
    offset2 = start * 32;
    fn2 = data_02155e9c[type];
    for (i2 = 0; i2 < count2; i2++)
    {
      fn2(dst2 + 6, offset2 + 6, 2);
      fn2(dst2 + 14, offset2 + 14, 2);
      fn2(dst2 + 22, offset2 + 22, 2);
      fn2(dst2 + 30, offset2 + 30, 2);
      offset2 += 32;
      dst2 += 32;
    }

  }
}
#pragma push
#pragma opt_unroll_loops off
void func_02118430(void *arg0)
{
  u8 *p = arg0;
  if (*((u32 *) (p + 0x14)))
  {
    u32 size;
    u8 *dst;
    s32 valid = 0;
    u32 channel;
    if (((*((u16 *) (p + 8))) <= ((*((u16 *) (p + 6))) + 1)) && ((*((u16 *) (p + 4))) <= (*((u16 *) (p + 6)))))
    {
      valid = 1;
    }
    if (!valid)
    {
      size = 0;
    }
    else
    {
      size = ((u16) (((*((u16 *) (p + 6))) - (*((u16 *) (p + 4)))) + 1)) * 8;
    }
    dst = (u8 *)((*((u32 *) p)) * 0x540 + (u32)data_0216e274) + 0x100 + ((*((u16 *) (p + 4))) * 8);
    func_02006d8c(dst, size);
    channel = data_02145ba4;
    if (channel > 3)
    {
      channel = -1;
    }
    if (channel != (-1))
    {
      func_02008568(channel, dst, 0xc0, size, 1);
    }
    else
    {
      func_02008e24(0xc0, dst, size);
    }
  }
  else
  {
    u16 count = ((*((u16 *) (p + 6))) - (*((u16 *) (p + 4)))) + 1;
    u8 *dst = (u8 *)((*((u32 *) p)) * 0x540 + (u32)data_0216e274) + 0x100 + ((*((u16 *) (p + 4))) * 8);
    u16 i;
    for (i = 0; i < count; i++)
    {
      *((u16 *) dst) = 0xc0;
      dst += 8;
    }
  }
  *((u16 *) (p + 8)) = *((u16 *) (p + 4));
  *((u16 *) (p + 0xe)) = *((u16 *) (p + 0xa));
}
#pragma pop
