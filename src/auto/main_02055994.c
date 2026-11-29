/* 12 functions from 0x02054E14 to 0x02055E14 (main), found by ds-decomp. */
#include "common.h"

typedef struct { s32 x, y, z; } Vec_0205530c;
extern const s16 data_0213a394[];
static inline s16 Sin_0205530c(s32 a) { return data_0213a394[((a % 65536) >> 4)*2]; }
static inline s16 Cos_0205530c(s32 a) { return data_0213a394[((a % 65536) >> 4)*2+1]; }
static inline void SetVec_0205530c(Vec_0205530c *dst, s32 x, s32 y, s32 z) { dst->x=x; dst->y=y; dst->z=z; }
static inline void AddVec_0205530c(Vec_0205530c *dst, const Vec_0205530c *a, const Vec_0205530c *b) { dst->x = a->x+b->x; dst->y = a->y+b->y; dst->z = a->z+b->z; }
static inline void CopyVec_0205530c(Vec_0205530c *dst, const Vec_0205530c *src) { dst->x = src->x; dst->y = src->y; dst->z = src->z; }
static inline s16 Table_02055564(s32 index) { return data_0213a394[index]; }

typedef struct {
    void *f0;
    u32 f4[4];
} UnkEntry_02055c90;

typedef struct {
    UnkEntry_02055c90 entries[2];
} UnkData_02055c90;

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

extern u32 data_0216263c[3];
extern void func_02052844(void *, s32, s32);
extern void func_0210d27c(s32);
extern s32 func_020ddc8c(void *, void *);
extern void func_020477dc(void *, s32, s32);
extern void func_020495fc(void *, s32);
extern void func_02050b0c(void *, s32);
extern void func_0205103c(void *);
extern void func_020510e8(void *);
extern void func_02051344(void *);
extern void func_0205196c(void *);

void *func_02055dd8(u16);
#pragma push
#pragma optimization_level 3

void func_02055994(void)
{
  struct { u8 *p; int zero; int one; } s;
  u8 i;
  u8 *new_var;
  u16 *new_var3;
  u8 j;
  u8 k;
  u8 *n;
  int new_var2;
  s.p = data_021600c0;
  s.zero = 0;
  s.one = 1;
  if (!s.p[0])
  {
    return;
  }
  switch (s.p[1])
  {
    case 0:
      for (i = 0; i < 2; i++)
    {
      n = func_02055dd8(i);
      *((s16 *) (n + 10)) = s.zero;
      n[2] = s.one;
    }

      n = func_02055dd8(2);
      *((s16 *) (n + 16)) = 4;
      new_var = s.p + 2;
      new_var3 = (u16 *) new_var;
      *((s16 *) (n + 12)) = 125;
      *new_var3 = s.zero;
      s.p[1] = s.one;
      break;

    case 1:
      for (j = 0; j < 2; j++)
    {
      n = func_02055dd8(j);
      (*((s16 *) (n + 10)))++;
    }

      if ((*((u16 *) new_var)) >= 18)
    {
      n = func_02055dd8(2);
      n[2] = s.one;
      new_var2 = s.zero;
      *((u16 *) (s.p + 2)) = new_var2;
      s.p[1] = 2;
    }
      break;

    case 2:
      n = func_02055dd8(2);
      *((s16 *) (n + 16)) += 4;
      *((s16 *) (n + 12)) -= 2;
      if ((*((s16 *) (n + 16))) >= 84)
    {
      s.p[1] = 3;
      *new_var3 = s.zero;
    }
      break;

    case 3:
      if ((*new_var3) > 6)
    {
      s.p[1] = 4;
    }
      break;

    case 4:
      n = func_02055dd8(3);
      n[2] = s.one;
      *((s16 *) (n + 6)) = 14;
      *((s32 *) (n + 24)) = 0xe000;
      s.p[1] = 5;
      break;

    case 5:
      n = func_02055dd8(3);
      --(*((s16 *) (n + 6)));
      *((s32 *) (n + 24)) -= 0x1000;
      if (!(*((s32 *) (n + 24))))
    {
      s.p[1] = 6;
      *((u16 *) (s.p + 2)) = s.zero;
    }
      break;

    case 6:
      if ((*((u16 *) (s.p + 2))) >= 64)
    {
      s.p[1] = 7;
    }
      break;

    case 7:
      j = s.zero;
      for (k = 0; k < 4; k++)
      {
        n = func_02055dd8(k);
        if (n[2])
        {
          j = s.one;
          if ((*((s16 *) (n + 18))) >= 2)
          {
            *((s16 *) (n + 18)) -= 2;
          }
          else
          {
            n[2] = s.zero;
          }
        }
      }

      if (!j)
    {
      s.p[1] = 8;
    }
      break;

    case 8:
      func_020558b4();
      return;

  }

  ++(*((u16 *) (s.p + 2)));
}
#pragma pop
void func_02055bac(void) {
u8 *node = *(u8 **)(data_021600c0 + 0x34);
s16 sp[10];
if (node == NULL) return;
do {
if (node[2] != 0 && node[0x26] != 0) {
*(volatile u32 *)0x040004a4 = (node[0x26] << 16) | 0xc0;
func_02055e14(node[3]);
sp[0] = 1;
sp[1] = *(s16 *)(node + 4);
sp[2] = *(s16 *)(node + 6);
sp[3] = *(s16 *)(node + 8);
sp[4] = *(s16 *)(node + 10);
sp[5] = *(s16 *)(node + 12) + (*(s32 *)(node + 20) >> 12);
sp[6] = *(s16 *)(node + 14) + (*(s32 *)(node + 24) >> 12);
sp[7] = *(s16 *)(node + 36);
sp[8] = *(s16 *)(node + 16) + (*(s32 *)(node + 28) >> 12);
sp[9] = *(s16 *)(node + 18) + (*(s32 *)(node + 32) >> 12);
func_021098ac(sp);
}
node = *(u8 **)(node + 0x30);
} while (node != NULL);
}

void func_02055c90(s32 arg0) {
    UnkData_02055c90 buf;
    u8 unk8[0x28];
    u8 unk0[0x8];
    u8 i;

    buf = data_0213f31c;
    for (i = 0; i < 2; i++) {
        if (i == 1) {
            func_02005e80(buf.entries[i].f0, data_02146550, arg0);
        }
        func_02055d28(&buf.entries[i], i);
    }
    func_02124e68(unk8);
    func_0212501c(unk0);
}

void *func_02055d28(void *arg0, u16 arg1) {
    u8 *p1;
    void *result;
    u8 *p2;
    p1 = func_0210c594(0x1c, data_02155c3c);
    p2 = func_0210c594(0x10, data_02155c3c);
    result = func_0203be60(p1, *(void **)arg0, *(void **)arg0);
    if (result != NULL) {
        *(s32 *)(p1 + 0x10) = *(s32 *)((u8 *)arg0 + 0x8);
        *(s32 *)(p1 + 0x14) = *(s32 *)((u8 *)arg0 + 0xc);
        *(s32 *)(p1 + 0x18) = *(s32 *)((u8 *)arg0 + 0x10);
        *(void **)p2 = p1;
        *(u16 *)(p2 + 0x4) = arg1;
        func_021167f0(data_021600c0 + 0x40, p2);
    } else {
        if (p1 != NULL) {
            func_0210c5dc(p1);
        }
        if (p2 != NULL) {
            func_0210c5dc(p2);
        }
    }
    return result;
}

extern void *func_0203be60(void *, void *, void *);
extern void func_021167f0(void *, void *);
extern void func_0210c5dc(void *);
void *func_02055dd8(u16 arg0) {
    u8 *node = *(u8 **)(data_021600c0 + 0x34);
    while (node != NULL) {
        if (*(u16 *)node == arg0) {
            return node;
        }
        node = *(u8 **)(node + 0x30);
    }
    return NULL;
}

