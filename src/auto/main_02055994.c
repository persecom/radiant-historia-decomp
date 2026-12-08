/* 12 functions from 0x02054E14 to 0x02055E14 (main), found by ds-decomp. */
#include "common.h"

typedef struct { s32 x, y, z; } Vec_0205530c;
extern const s16 gSinCosTable[];
static inline s16 Sin_0205530c(s32 a) { return gSinCosTable[((a % 65536) >> 4)*2]; }
static inline s16 Cos_0205530c(s32 a) { return gSinCosTable[((a % 65536) >> 4)*2+1]; }
static inline void SetVec_0205530c(Vec_0205530c *dst, s32 x, s32 y, s32 z) { dst->x=x; dst->y=y; dst->z=z; }
static inline void AddVec_0205530c(Vec_0205530c *dst, const Vec_0205530c *a, const Vec_0205530c *b) { dst->x = a->x+b->x; dst->y = a->y+b->y; dst->z = a->z+b->z; }
static inline void CopyVec_0205530c(Vec_0205530c *dst, const Vec_0205530c *src) { dst->x = src->x; dst->y = src->y; dst->z = src->z; }
static inline s16 Table_02055564(s32 index) { return gSinCosTable[index]; }

typedef struct {
    void *f0;
    u32 f4[4];
} UnkEntry_02055c90;

typedef struct {
    UnkEntry_02055c90 entries[2];
} UnkData_02055c90;

typedef struct {
    u8 active;
    u8 state;
    u16 timer;
} State_02055994;

typedef struct {
    u8 _0[2];
    u8 f2;
    u8 _3[3];
    s16 f6;
    s16 f8;
    s16 f10;
    s16 f12;
    u8 _14[2];
    s16 f16;
    s16 f18;
    u8 _20[4];
    s32 f24;
} Entry_02055994;

extern u8 *data_021600ac;
extern u8 *data_021600c0;
extern u32 data_02155c3c;
extern const UnkData_02055c90 data_0213f31c;
extern char data_02146550[];

extern void func_02002128(void *, void *, void *);
extern s32 func_02002388(void *, void *);
extern void func_02002274(void *, void *);
extern void func_020020f8(void *, void *, void *);
extern void *func_0210c594(u32, u32);
extern void func_0210d9e4(void *);
extern void func_021167ac(void *, s32);
extern void func_02055994(void);
extern void func_02055bac(void);
extern void func_02055c90(s32);
extern void func_02055ebc(void);
extern void func_02005e80(void *, const char *, ...);
extern void *func_02055d28(void *, u16);
extern void func_02124e68(void *);
extern void func_0212501c(void *);
extern void *func_0203be60(void *, void *, void *);
extern void func_021167f0(void *, void *);
extern void func_0210c5dc(void *);

extern u32 gLcgState[3];
extern void func_02052844(void *, s32, s32);
extern void func_0210d27c(s32);
extern s32 func_020ddc8c(void *, void *);
extern void func_020477dc(void *, s32, s32);
extern void func_020495fc(void *, s32);
extern void func_02050b0c(void *, s32);
extern void func_0205103c(void *);
extern void func_020510e8(void *);
extern void actor_resolve_collisions(void *);
extern void actor_resolve_prop_collisions(void *);

void *func_02055dd8(u16);
#pragma push
#pragma optimization_level 4
#pragma opt_strength_reduction off
void func_02055994(void)
{
  u8 *p = data_021600c0;
  u8 i;
      u8 *new_var = p;
  u8 j;
  u8 k;
  u8 *n;
  if (!p[0])
  {
    return;
  }
  switch (p[1])
  {
    case 0:
      for (i = 0; i < 2; i++)
      {
        n = func_02055dd8(i);
        *((s16 *) (n + 10)) = 0;
        n[2] = 1;
      }
      n = func_02055dd8(2);
      *((s16 *) (n + 16)) = 4;
      new_var = p;
      *((s16 *) (n + 12)) = 125;
      *((u16 *) (p + 2)) = 0;
      p[1] = 1;
      break;
    case 1:
      for (j = 0; j < 2; j++)
      {
        n = func_02055dd8(j);
        (*((s16 *) (n + 10)))++;
      }
      if ((*((u16 *) (new_var + 2))) >= 18)
      {
        n = func_02055dd8(2);
        n[2] = 1;
        *((u16 *) (p + 2)) = 0;
        p[1] = 2;
      }
      break;
    case 2:
      n = func_02055dd8(2);
      *((s16 *) (n + 16)) += 4;
      *((s16 *) (n + 12)) -= 2;
      if ((*((s16 *) (n + 16))) >= 84)
      {
        p[1] = 3;
        *((u16 *) (p + 2)) = 0;
      }
      break;
    case 3:
      if ((*((u16 *) (p + 2))) > 6)
      {
        p[1] = 4;
      }
      break;
    case 4:
      n = func_02055dd8(3);
      n[2] = 1;
      *((s16 *) (n + 6)) = 14;
      *((s32 *) (n + 24)) = 0xe000;
      p[1] = 5;
      break;
    case 5:
      n = func_02055dd8(3);
      --(*((s16 *) (n + 6)));
      *((s32 *) (n + 24)) -= 0x1000;
      if (!(*((s32 *) (n + 24))))
      {
        p[1] = 6;
        *((u16 *) (p + 2)) = 0;
      }
      break;
    case 6:
      if ((*((u16 *) (p + 2))) >= 64)
      {
        p[1] = 7;
      }
      break;
    case 7:
      j = 0;
      for (k = 0; k < 4; k++)
      {
        n = func_02055dd8(k);
        if (n[2])
        {
          j = 1;
          if ((*((s16 *) (n + 18))) >= 2)
          {
            *((s16 *) (n + 18)) -= 2;
          }
          else
          {
            n[2] = 0;
          }
        }
      }
      if (!j)
      {
        p[1] = 8;
      }
      break;
    case 8:
      func_020558b4();
      return;
  }
  ++(*((u16 *) (p + 2)));
}
#pragma pop
