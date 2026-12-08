/* 12 functions from 0x020CDCE8 to 0x020CEC8C (main), found by ds-decomp. */
#include "common.h"
typedef struct { s16 entries[12][14]; } SpriteTable12_020cdf18;
typedef struct { s16 entries[11][14]; } SpriteTable11_020cdf18;
extern const SpriteTable12_020cdf18 data_021447c0;
extern const SpriteTable11_020cdf18 data_0214468c;
extern u32 data_02155c3c;
extern void *func_0210c594(u32, u32);
extern void func_021167f0(void *, void *);
typedef struct { s16 field[10]; } DigitSprite;
extern const DigitSprite data_02144678;
static inline void set_digit_size(DigitSprite *s, s16 width, s16 height) {
 s->field[3]=width; s->field[4]=height;
 s->field[8]=width; s->field[9]=height;
}
extern void func_020a3bbc(void);
extern void func_021098ac(void *);


extern u8 *data_02160078;
extern u8 *func_02021f10(u32);
extern u8 data_021512f0;
extern u8 *data_02160238;
extern s16 data_02162908[4];
extern void func_020cec8c(void);
extern void *func_020cda08(u32, u16);
typedef struct { u16 v[4]; } U16x4_020ce170;
extern const U16x4_020ce170 data_02144650;
extern const U16x4_020ce170 data_02144670;
extern u8 *func_020cdc8c(u16, u32);
extern void func_020a8810(void *, s32);
extern void func_020c738c(void *, s32, s32);
void func_020ce664(s32 arg0, s16 arg1, s16 arg2, s16 arg3, u8 arg4);
void func_020ceb74(s32 *arg0, s32 *arg1, s32 *arg2, s32 arg3);

typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    u32 f8;
    s32 fc;
    s32 f10;
} Unk738;
extern void func_020a994c(void *);
extern void func_020a9610(void *, s32, s32, s32, s32, s32);
extern void func_020a98ac(void *);
extern void func_020a98f4(void *);
#pragma push
#pragma scheduling off
void func_020cdce8(s32 value, s16 x, s16 y, s16 z, s8 spacing, u16 kind, unsigned char align, u8 count)
{
  DigitSprite sprite = data_02144678;
  s32 n = value;
  DigitSprite *new_var;
  s8 width;
  s8 height;
  u8 digits = 0;
  u8 i;
  s16 padding;
  switch (kind)
  {
    case 7:
      width = 6;
      height = 8;
      break;

    case 18:

    case 19:
      width = 8;
      height = 10;
      break;

  }

  for (;;)
  {
    if (n == 0)
    {
      break;
    }
    digits++;
    { const s32 divisor = 10; n = n / divisor; }
  }

  if (digits == 0)
  {
    digits = 1;
  }
  func_020a3bbc();
  padding = count - digits;
  for (i = 0; i < padding; i++)
  {
    sprite.field[1] = 0;
    sprite.field[2] = 0;
    new_var = &sprite;
    sprite.field[3] = width;
    sprite.field[4] = height;
    new_var->field[8] = width;
    sprite.field[9] = height;
    sprite.field[6] = y;
    sprite.field[5] = x + ((-(width + spacing)) * (digits + i));
    sprite.field[7] = z + 101;
    func_021098ac(new_var);
  }

  *((volatile u32 *) 0x40004a4) = 0x1f00c0;
  for (i = 0; i < digits; i++)
  {
    sprite.field[3] = width;
    sprite.field[4] = height;
    sprite.field[8] = width;
    sprite.field[9] = height;
    sprite.field[2] = 0;
    {
      u8 digit = value % 10;
      value /= 10;
      sprite.field[1] = digit * width;
    }
    if (align)
    {
      new_var=&sprite;
      new_var->field[5] = x + (i * (-(width + spacing)));
    }
    else
    {
      s32 left = (digits - 1) * (width + spacing);
      s32 off = (i * (-(width + spacing))) + left;
      sprite.field[5] = off + x;
    }
    sprite.field[6] = y;
    sprite.field[7] = z + 101;
    func_021098ac(&sprite);
  }

}
#pragma pop
