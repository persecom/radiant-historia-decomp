/* 9 functions from 0x020783E8 to 0x02079374 (main), found by ds-decomp. */
#include "common.h"
extern s32 data_02170248[], data_02170204[];
extern void func_02002028(s32);
extern s64 func_02001fd0(void);
extern const s16 gSinCosTable[];
extern u32 data_02155c3c;
extern void *func_0210c594(u32, u32);
extern void *func_02046f90(u32, u16);
extern void func_020477dc(void *, u32, u32);
extern void func_021167f0(void *, void *);
extern u64 data_02162658[3];
static inline u32 random_02078e1c(u32 limit) {
    u64 value = data_02162658[1] * data_02162658[0] + data_02162658[2];
    data_02162658[0] = value;
    return (u32)(((u64)(u32)(value >> 32) * limit) >> 32);
}
extern u32 gLcgState[3];
extern u32 data_0216244c[43];
extern u64 data_02162658[3];
extern void func_0206e8f0(u32, void *, u32);
extern u32 gLcgState[3];
extern u32 data_0216244c[43];
extern u64 data_02162658[3];
extern void func_0206e8f0(u32, void *, u32);

typedef struct Vec3_02078d8c {
    s32 x;
    s32 y;
    s32 z;
} Vec3_02078d8c;

typedef struct Obj_02078d8c {
    Vec3_02078d8c pos;
    u8 pad_0c[0x91];
    u8 unk_9d;
} Obj_02078d8c;

typedef struct Mgr_02078d8c {
    u8 pad_00[0x68];
    Obj_02078d8c *unk_68;
} Mgr_02078d8c;

typedef struct Node_020789ec {
    u8 pad_00[0x28];
    void *unk_28;
} Node_020789ec;

typedef struct Mgr_020789ec {
    u8 pad_00[0x7c];
    Node_020789ec *unk_7c;
} Mgr_020789ec;

extern Mgr_020789ec *gFieldMgr;
extern Mgr_02078d8c *data_021600ac;

void linked_list_remove(Node_020789ec **, Node_020789ec *);
void func_02047490(void *);
void func_0210c5dc(void *);
s32 func_0210c2f4(Obj_02078d8c *, Vec3_02078d8c *);

extern u16 data_02162908[];
extern u8 *data_02160200;
extern u16 data_021628fa[];
extern s32 func_02044c98(void);
extern void func_02002128(void *, void *, void *);
extern void func_020020f8(void *, void *, void *);
static inline u8 rect_hit_020783e8(s32 tx, s32 ty, s32 x0, s32 x1, s32 y0, s32 y1)
{
    return (u8) ((((tx >= x0) && (tx <= x1)) && (ty >= y0)) && (ty <= y1));
}
#pragma push
#pragma opt_lifetimes off
#pragma opt_register_coloring off
void func_020783e8(u8 *arg0)
{
  u8 *p00ac;
  s32 ty;
  s32 tx;
  u32 flags;
  u8 *p68;
  int new_var = 0xac;
  s32 dx;
  s32 dy;
  if (data_02162908[2] != 0)
  {
    *((u32 *) (arg0 + 0xac)) &= ~0x400000;
    new_var = 0xac;
    *((u32 *) (arg0 + new_var)) &= ~0x800000;
    *((u32 *) (arg0 + 0xac)) &= ~0x8000000;
    if (func_02044c98() != 0)
    {
      return;
    }
    flags = *((u32 *) (data_02160200 + 0x34));
    tx = *((s16 *) (&data_02162908[0]));
    ty = *((s16 *) (&data_02162908[1]));
    if (((flags & 0x10) != 0) && (u8) ((((tx >= 0xe0) && (tx <= 0x100)) && (ty >= 0xa0)) && (ty <= 0xc0)))
    {
      *((u32 *) (arg0 + new_var)) |= 0x400000;
      return;
    }
    if ((flags & 0x20) && (u8) ((((tx >= 0xb8) && (tx <= 0xd8)) && (ty >= 0xa0)) && (ty <= 0xc0)))
    {
      *((u32 *) (arg0 + new_var)) |= 0x800000;
      return;
    }
    p00ac = (u8 *) data_021600ac;
    if ((*((s32 *) (p00ac + 0x844))) == 1)
    {
      s32 *r = (s32 *) (p00ac + 0x84c);
      if ((u8) ((((tx >= r[0]) && (tx <= r[2])) && (ty >= r[1])) && (ty <= r[3])))
      {
        *((u32 *) (arg0 + new_var)) |= 0x2000000;
        *((s32 *) (((u8 *) data_021600ac) + 0x848)) = 1;
        return;
      }
      r = (s32 *) (p00ac + 0x85c);
      if ((u8) ((((tx >= r[0]) && (tx <= r[2])) && (ty >= r[1])) && (ty <= r[3])))
      {
        *((u32 *) (arg0 + 0xac)) |= 0x2000000;
        *((s32 *) (((u8 *) data_021600ac) + 0x848)) = 1;
        return;
      }
    }
    if ((*((s32 *) (p00ac + 0x884))) == 1)
    {
      s32 *r = (s32 *) (p00ac + 0x88c);
      if ((u8) ((((tx >= r[0]) && (tx <= r[2])) && (ty >= r[1])) && (ty <= r[3])))
      {
        *((u32 *) (arg0 + 0xac)) |= 0x8000000;
        *((s32 *) (((u8 *) data_021600ac) + 0x888)) = 1;
        return;
      }
      r = (s32 *) (p00ac + 0x89c);
      if ((u8) ((((tx >= r[0]) && (tx <= r[2])) && (ty >= r[1])) && (ty <= r[3])))
      {
        *((u32 *) (arg0 + 0xac)) |= 0x8000000;
        *((s32 *) (((u8 *) data_021600ac) + 0x888)) = 1;
        return;
      }
    }
    if ((u8) ((((tx >= 0) && (tx <= 0x2e)) && (ty >= 0xb3)) && (ty <= 0xc0)))
    {
      return;
    }
    p68 = *((u8 **) (p00ac + 0x68));
    {
      s32 *pos = (s32 *) (p68 + 0xfc);
      s32 x0 = pos[0] - 0x46;
      s32 x1 = pos[0] + 0x46;
      s32 y0 = pos[1] - 0x36;
      s32 y1 = pos[1] + 0x2a;
      if ((u8) ((((tx >= x0) && (tx <= x1)) && (ty >= y0)) && (ty <= y1)))
      {
        *((u32 *) (p68 + new_var)) |= 0x80;
      }
      else
      {
        *((u32 *) (p68 + 0xac)) &= ~0x80;
      }
    }
    {
      u16 *t = data_02162908;
      dx = (*((s32 *) (arg0 + 0xfc))) - t[0];
      dy = (*((s32 *) (arg0 + 0x100))) - t[1];
      if (dx < 0)
      {
        dx = -dx;
      }
      if (dx <= 8)
      {
        if (dy < 0)
        {
          dy = -dy;
        }
        if (dy <= 8)
        {
          return;
        }
      }
    }
    {
      s32 v4[3] = {0, 0, 0};
      s32 v3[3] = {0, 0, 0};
      s32 v2[3];
      s32 v1[3];
      s32 v0[3];
      v4[0] = *((s32 *) (arg0 + 0xfc));
      v4[2] = *((s32 *) (arg0 + 0x100));
      v3[0] = ((u16 *) data_02162908)[0];
      v3[2] = ((u16 *) data_02162908)[1];
      func_02002128(v4, v3, v2);
      v1[0] = *((s32 *) (arg0 + 0));
      v1[1] = *((s32 *) (arg0 + 4));
      v1[2] = *((s32 *) (arg0 + 8));
      v1[0] >>= 12;
      v1[1] >>= 12;
      v1[2] >>= 12;
      func_020020f8(v1, v2, v0);
      *((s32 *) (arg0 + 0x24)) = v0[0] << 12;
      *((s32 *) (arg0 + 0x28)) = v0[1] << 12;
      *((s32 *) (arg0 + 0x2c)) = v0[2] << 12;
      *((u32 *) (arg0 + new_var)) |= 0x40;
    }
  }
  else
  {
    if (data_021628fa[0] == 0) {
      *(u32 *)(arg0 + 0xac) &= ~0x400000;
      *(u32 *)(arg0 + 0xac) &= ~0x8000000;
      *(u32 *)(arg0 + 0xac) &= ~0x800000;
      *(u32 *)(arg0 + 0xac) &= ~0x2000000;
    } else {
      *(u32 *)(arg0 + 0xac) &= ~0x2000000;
      return;
    }
  }
}
#pragma pop
