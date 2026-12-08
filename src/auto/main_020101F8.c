/* 34 functions from 0x020101F8 to 0x020111D4 (main), found by ds-decomp. */
#include "common.h"
extern u32 data_0215cdf0[4];
extern void func_0201088c(void);

extern s32 func_0200a6e4(s32, s32, s32);
extern void WaitByLoop(s32);

extern u8 data_0215f78c[148];
extern void func_01ff8000(void);
extern u32 func_02007490(void);
extern u32 func_020108d8(u32, void *, u32, u32);
extern s32 func_020081e0(void);
extern u8 *func_0200f9a4(void);
extern s32 func_02005df8(void);
extern void func_0200f9b0(u16);
extern void func_0200fa20(u16);
extern void func_02005e50(u16);

extern void func_0201076c(void);
extern void func_02010f58();
extern void func_02010f20(void);
extern void func_0200fc34(u32, u32);
extern void func_0200e8a8(void);
extern void func_02010fa8(s32, s32);
extern void func_0201082c(u32);
extern void func_0200fddc();
typedef struct { u32 field_0; } ZeroTarget_0215f120;
typedef struct {
    u16 field_0;
    u8 pad_2[3];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 pad_6[2];
    u32 field_8;
} CtrdgInfo_02011054;
typedef struct {
    u8 pad_0[0xac];
    u32 field_ac;
    u8 pad_b0[2];
    u8 field_b2;
    u8 pad_b3[0xb];
    u16 field_be;
} CtrdgRom_02011054;
static inline void set_zero_0210b10(ZeroTarget_0215f120 *p, u32 v) { p->field_0 = v; }
extern u8 data_0215f120[1312];
static inline void set_status_020101f8(u32 status) { (*(ZeroTarget_0215f120 **)data_0215f120)->field_0 = status; }
extern void func_020059e4(u32);
extern void func_02005a14(u32);
extern void func_020059b4(u32);
extern u32 func_02008128(void);
extern void func_0200813c(u32);
extern void func_020057e8(u32, void *);
extern u8 data_0215f760[16];
extern u8 data_0215f770[28];
extern void *func_0200fe28(u32);
extern void func_0200fe64(u32, u32, u32);
extern void func_0200fe80(u32, u32, u32);
extern void func_02010e40(void);

extern u32 data_0215fa20[3];
extern u8 data_0215f660[256];
extern u8 data_0215f120[1312];
extern void func_0200ff10(void *, s32, s32);
extern void func_02000b64(void *);
extern void func_0200f95c(void);
extern u32 func_0200fb6c(void);
extern void func_02008414(void);
extern void func_0200fd64(void *, s32, u32, u32);
extern void func_02010060(void);
extern void func_0200fca4(void (*)(void), u32);
extern void func_020101f8(void *);

extern void func_0200fb84(void);
#pragma push
#pragma opt_lifetimes off
void func_020101f8(void *arg)
{
  u8 *p = *((u8 **) data_0215f120);
  s32 value = (s32) arg;
  u32 flag;
  u32 kind;
  u32 version;
  func_02008f74(p + 0x18, 0, 0x48);
  *((s32 *) (p + 4)) = value;
  *((u32 *) (p + 0x58)) = 0x203f;
  if (value == 0)
  {
    return;
  }
  flag = 1 << ((value >> 8) & 255);
  kind = value & 255;
  version = (value >> 16) & 255;
  *((u32 *) (p + 0x18)) = flag;
  p[0x54] = 255;
  if (kind == 1)
  {
    switch (flag)
    {
      case 0x200:
        *((u32 *) (p + 0x24)) = 16;
        *((u32 *) (p + 0x28)) = 1;
        *((u32 *) (p + 0x2c)) = 5;
        p[0x54] = 240;
        break;

      case 0x2000:
        *((u32 *) (p + 0x24)) = 32;
        *((u32 *) (p + 0x28)) = 2;
        *((u32 *) (p + 0x2c)) = 5;
        p[0x54] = 0;
        break;

      case 0x10000:
        *((u32 *) (p + 0x24)) = 128;
        *((u32 *) (p + 0x28)) = 2;
        *((u32 *) (p + 0x2c)) = 10;
        p[0x54] = 0;
        break;

      case 0x20000:
        *((u32 *) (p + 0x24)) = 256;
        *((u32 *) (p + 0x28)) = 3;
        *((u32 *) (p + 0x2c)) = 5;
        p[0x54] = 0;
        break;

      default:
        goto invalid;

    }

    *((u32 *) (p + 0x1c)) = *((u32 *) (p + 0x24));
    *((u32 *) (p + 0x58)) |= 0x140;
    *((u32 *) (p + 0x58)) |= 0x4200;
    return;
  }
  else
    if (kind == 2)
  {
    switch (flag)
    {
      case 0x40000:

      case 0x80000:

      case 0x100000:
        *((u32 *) (p + 0x30)) = 25;
        *((u32 *) (p + 0x34)) = 300;
        *((u32 *) (p + 0x50)) = 300;
        *((u32 *) (p + 0x40)) = 5000;
        *((u32 *) (p + 0x58)) |= 0x480;
        break;

      case 0x200000:
        *((u32 *) (p + 0x30)) = 23;
        *((u32 *) (p + 0x34)) = 300;
        *((u32 *) (p + 0x40)) = 500;
        *((u32 *) (p + 0x44)) = 5000;
        *((u32 *) (p + 0x38)) = 10000;
        *((u32 *) (p + 0x3c)) = 60000;
        p[0x54] = 0;
        *((u32 *) (p + 0x58)) |= 0x480;
        *((u32 *) (p + 0x58)) |= 0x5000;
        break;

      case 0x400000:
        *((u32 *) (p + 0x40)) = 600;
        *((u32 *) (p + 0x44)) = 3000;
        *((u32 *) (p + 0x48)) = 70;
        *((u32 *) (p + 0x4c)) = 150;
        *((u32 *) (p + 0x38)) = 23000;
        *((u32 *) (p + 0x3c)) = 800000;
        p[0x54] = (*((u32 *) (p + 0x24))) * 0;
        *((u32 *) (p + 0x20)) = 4096;
        *((u32 *) (p + 0x58)) |= 0xd000;
        break;

      case 0x800000:
        if (version == 0)
      {
        *((u32 *) (p + 0x40)) = 1000;
        *((u32 *) (p + 0x44)) = 3000;
        *((u32 *) (p + 0x38)) = 68000;
        *((u32 *) (p + 0x3c)) = 160000;
        p[0x54] = 0;
        *((u32 *) (p + 0x58)) |= 0x5000;
      }
      else
        if (version == 1)
      {
        *((u32 *) (p + 0x40)) = 1000;
        *((u32 *) (p + 0x44)) = 3000;
        *((u32 *) (p + 0x38)) = 68000;
        *((u32 *) (p + 0x3c)) = 160000;
        p[0x54] = 0x84;
        *((u32 *) (p + 0x58)) |= 0x5000;
      }
        break;

      default:
        goto invalid;

    }

    *((u32 *) (p + 0x1c)) = 0x10000;
    *((u32 *) (p + 0x24)) = 256;
    *((u32 *) (p + 0x28)) = 3;
    *((u32 *) (p + 0x2c)) = 5;
    *((u32 *) (p + 0x58)) |= 0xb40;
    return;
  }
  else
    if (kind == 3)
  {
    if ((flag == 0x2000) || (flag == 0x8000))
    {
      *((u32 *) (p + 0x24)) = flag;
      *((u32 *) (p + 0x1c)) = flag;
      *((u32 *) (p + 0x28)) = 2;
      p[0x54] = 0;
      *((u32 *) (p + 0x58)) |= 0x140;
      *((u32 *) (p + 0x58)) |= 0x4200;
      return;
    }
  }
  invalid:
#pragma opt_scheduling off
  *((u32 *) (p + 4)) = 0;
  *((u32 *) (p + 0x18)) = 0;
  *((u32 *)*(u8 **)data_0215f120) = 3;
#pragma opt_scheduling on
}
#pragma pop
