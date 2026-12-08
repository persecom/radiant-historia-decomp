/* 47 functions from 0x0200C6B0 to 0x0200D63C (main), found by ds-decomp. */
#include "common.h"

extern s32 func_0200d510(u8 *);
extern s32 func_02010f10(void);
extern void func_0200b710(u32 *, u32);
extern s32 func_0200b6c8(u32 *, u32, u32);
extern s32 func_02010c40();
extern void func_0200d534(u32 *);
extern const u8 data_0213e964[];
extern u32 data_0215ef98[2];

extern s32 func_0200c248(void *, void *, u32);
extern s32 func_0200cb40(void *, s32, s32);
extern void func_0200b888(void *);
extern void *func_0200f998(void *);
extern u8 *func_0200d500(u8 *, s32);
extern void func_02009008(void *, void *, u32);
extern u32 data_0215ef98[2];
extern void func_0200f9b0(u16);
extern void func_0200fa20(u16);
extern void func_0200c2a8(void *, u32);
extern void *func_0200b6b8(void *);
extern u32 func_02012348(void *);
extern u8 data_02145c08[];
#pragma push
#pragma opt_reorder off
#pragma opt_lifetimes off
s32 func_0200c6b0(u8 *arg0)
{
  u8 entry[148];
  u32 ctx[18];
  void *arc = *((void **) (arg0 + 8));
  u32 id;
  u32 dir;
  u32 i;

  u32 n;
  signed long remaining;
  void *new_var2;
  u32 parent;
  u32 len;
  u8 *dst;
  u32 pos;
  s32 cmd = 3;
  s32 sync = 1;
  func_0200b888(ctx);
  *((void **) (((u8 *) ctx) + 8)) = arc;
  if ((((*((u32 *) (arg0 + 12))) & 32) ? (sync) : (0)) != 0)
  {
    dir = *((u16 *) (arg0 + 36));
    id = 0x10000;
  }
  else
  {
    id = *((u32 *) (arg0 + 32));
    dir = 0x10000;
    i = 0;
    n = i;
    for (;; i++)
    {
      func_0200c2a8(ctx, i);
      *((void **) (((u8 *) ctx) + 48)) = entry;
      if (i == 0)
      {
        n = *((u32 *) (((u8 *) ctx) + 44));
      }
      *((u32 *) (((u8 *) ctx) + 52)) = 1;
      while (func_0200cb40(ctx, cmd, sync) == 0)
      {
        if (((*((u32 *) (entry + 12))) == 0) && ((*((u32 *) (entry + 4))) == id))
        {
          dir = *((u16 *) (((u8 *) ctx) + 36));
          break;
        }
      }

      if (dir != 0x10000)
      {
        break;
      }
      if ((i + 1) >= n)
      {
        break;
      }
    }

  }
  if (dir == 0x10000)
  {
    *((u16 *) (arg0 + 56)) = 0;
    return 11;
  }
  parent = dir;
  len = func_02012348(func_0200b6b8(arc)) + 2;
  func_0200c2a8(ctx, dir);
  if (id != 0x10000)
  {
    len += *((u32 *) (entry + 16));
  }
  while (parent != 0)
  {
    func_0200c2a8(ctx, *((u32 *) (((u8 *) ctx) + 44)));
    *((void **) (((u8 *) ctx) + 48)) = entry;
    *((u32 *) (((u8 *) ctx) + 52)) = 1;
    while (func_0200cb40(ctx, cmd, sync) == 0)
    {
      if (((*((u32 *) (entry + 12))) != 0) && ((*((u16 *) (entry + 4))) == parent))
      {
        len += (*((u32 *) (entry + 16))) + 1;
        break;
      }
    }

    parent = *((u16 *) (((u8 *) ctx) + 36));
  }

  dst = *((u8 **) (arg0 + 48));
  *((u16 *) (arg0 + 56)) = len + 1;
  *((u16 *) (arg0 + 58)) = dir;
  parent = (u32) ctx;
  sync = 1;
  if (dst && ((*((u32 *) (arg0 + 52))) >= ((u32) (*((u16 *) (arg0 + 56))))))
  {
    remaining = *((u16 *) (arg0 + 56));
    arg0 = func_0200b6b8(arc);
    len = func_02012348(arg0);
    func_02009008(arg0, dst, len);
    pos = 0;
    pos += len;
    new_var2 = (u32 *) ((u8 *)parent);
    func_02009008(data_02145c08, dst + pos, 2);
    func_0200c2a8(new_var2, dir);
    if (id != 0x10000)
    {
      *((void **) (((u8 *) ctx) + 48)) = entry;
      *((u32 *) (((u8 *) ctx) + 52)) = 0;
      {
        s32 res = func_0200cb40(((u8 *)parent), 3, sync);
        while (res == 0)
        {
          if (((*((u32 *) (entry + 12))) == 0) && ((*((u32 *) (entry + 4))) == id))
          {
            break;
          }
          res = func_0200cb40(((u8 *)parent), 3, sync);
        }

      }
      id = (*((u32 *) (entry + 16))) + 1;
      func_02009008(entry + 20, (dst + remaining) - id, id);
      remaining -= id;
    }
    else
    {
      (dst + remaining)[-1] = 0;
      remaining--;
    }
    new_var2 = (void *)((u32)ctx + (dir >> 31));
    while (dir != 0)
    {
      func_0200c2a8(new_var2, *((u32 *) (((u8 *) ctx) + 44)));
      *((void **) (((u8 *) ctx) + 48)) = entry;
      *((u32 *) (((u8 *) ctx) + 52)) = 0;
      (dst + remaining)[-1] = '/';
      remaining--;
      while (func_0200cb40(new_var2, 3, sync) == 0)
      {
        if (((*((u32 *) (entry + 12))) != 0) && ((*((u16 *) (entry + 4))) == dir))
        {
          dir = *((u32 *) (entry + 16));
          func_02009008(entry + 20, (dst + remaining) - dir, dir);
          remaining -= dir;
          break;
        }
      }

      dir = *((u16 *) (((u8 *) ctx) + 36));
    }

  }
  return 0;
}
#pragma pop
