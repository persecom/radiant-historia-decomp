/* 8 functions from 0x020EE098 to 0x020EEEA4 (main), found by ds-decomp. */
#include "common.h"
#include "map_block_texture.h"

extern u8 *data_02160aec;
extern u32 data_02155c3c;
extern char data_02151cd0[];
extern u8 *data_02160204;
extern void func_020eec70(void);
extern void *func_0210c594(u32, u32);
extern void func_021091b4(void);
extern void func_0210ca6c(u32, u32);
extern void *func_021092d8(char *);
extern s32 func_02092ab0(void *, s32);
extern s32 func_02092994(void *, s32);
extern void func_021093b0(void *);
extern void func_020e95ec(void *);
extern void func_020e965c(u8 *, u8 *);
extern char *func_0210eb98(const char *, ...);
extern void *func_02109b14(const char *, s32);
extern char data_02151ce0[], data_02151cf4[];
extern void func_021167ac(void *, s32);
extern void func_020eedc8(void);
extern void func_020eedcc(void);
extern void func_02009150(void *, void *);
extern u8 data_02151c8c[20];
extern void func_0210eb80(u8 *);
extern void linked_list_remove(u8 *, u8 *);
extern void func_0210c5dc(u8 *);
extern void func_020e9620(u8 *);
extern void func_020eed30(s32);
extern void func_020f1e2c(void);
extern void func_0210dae0(u8 *);
extern void func_0210db10(u8 *);
extern void func_020eeea4(void);
extern char data_02151ca0[];
extern char data_02151ca4[];
extern char data_02151cb8[];
extern char data_02151ccc[];
extern s32 func_0210cc54(const char *);
extern s32 func_0210cd90(s32);
extern void *func_0210c518(u32, void *);
extern void func_02008e68(s32, void *, s32);
extern void func_02005e80(char *, const char *, ...);
extern s32 func_0210e7f0(char *, void *);
extern s32 func_0210e848(char *, void *);
extern void func_021167f0(void *, void *);

u8 *func_020ee52c(s32 arg0);
#pragma push
#pragma opt_loop_invariants off
s32 func_020ee098(void)
{
  struct S24
  {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
    u32 f;
  };
  s32 zero = 0;
  s32 id;
  s32 flag;
  s32 one = 1;
  long s1;
  long s2;
  s32 s3;
  s32 f2;
  s32 f3;
  s32 zero2;
  s32 i;
  u8 *new_var[2];
  char name[0x40];
  if (func_0210cc54(data_02151ca0) != 0)
  {
    id = func_0210cd90(zero);
    flag = 0x20;
    s1 = func_0210cd90(flag);
    if ((id % 10) != 1)
    {
      flag = 0x10;
    }
    s2 = func_0210cd90(flag);
    s3 = func_0210cd90(0x10);
    zero2 = 0;
    one = func_0210cd90(zero2);
    if (id == 0)
    {
      return zero2;
    }
    if (func_020ee52c(id) != NULL)
    {
      return zero2;
    }
    switch (s1)
    {
      case 8:
        flag = zero2;
        break;

      case 0x10:
        flag = 1;
        break;

      case 0x20:
        flag = 2;
        break;

      case 0x40:
        flag = 3;
        break;

      case 0x80:
        flag = 4;
        break;

      case 0x100:
        flag = 5;
        break;

      default:
        return 0;

    }

    switch (s2)
    {
      case 8:
        f2 = 0;
        break;

      case 0x10:
        f2 = 1;
        break;

      case 0x20:
        f2 = 2;
        break;

      case 0x40:
        f2 = 3;
        break;

      case 0x80:
        f2 = 4;
        break;

      case 0x100:
        f2 = 5;
        break;

      default:
        return 0;

    }

    switch (s3)
    {
      case 0:
        f3 = zero2;
        break;

      case 4:
        f3 = 2;
        break;

      case 0x10:
        f3 = 3;
        break;

      default:
        return 0;

    }

    new_var[1] = func_0210c518(0x28, (void *) data_02155c3c);
    if (new_var[1] == NULL)
    {
      return 0;
    }
    func_02008e68(zero, new_var[1], 0x28);
    func_02005e80(name, data_02151ca4, id);
    if (func_0210e7f0(name, new_var[1] + 8) == 0)
    {
      return zero;
    }
    if (one == 0)
    {
      one = id;
    }
    func_02005e80(name, data_02151cb8, one);
    if (func_0210e848(name, new_var[1] + 0x10) == 0)
    {
      return 0;
    }
    *((u32 *) (new_var[1] + 0x18)) = flag;
    *((u32 *) (new_var[1] + 0x1c)) = f2;
    *((u32 *) (new_var[1] + 0x20)) = f3;
    *((u16 *) (new_var[1] + 0x24)) = id;
    func_021167f0(data_02160aec, new_var[1]);
    return 1;
  }
  if (func_0210cc54(data_02151ccc) != 0)
  {
    i = zero;
    new_var[0] = (u8 *) (((u32) (data_02160aec + 0x10)) + (func_0210cd90(i) * 0x78));
    for (; i < 5; i++)
    {
      id = func_0210cd90(zero);
      if (id == 0)
      {
        switch (i)
        {
          case 2:
            *((struct S24 *) (new_var[0] + 0x30)) = *((struct S24 *) new_var[0]);
            break;

          case 3:
            *((struct S24 *) (new_var[0] + 0x48)) = *((struct S24 *) (new_var[0] + 0x30));
            break;

          case 4:
            *((struct S24 *) (new_var[0] + 0x60)) = *((struct S24 *) (new_var[0] + 0x48));
            break;

          default:
            return zero;

        }

      }
      else
      {
        new_var[1] = func_020ee52c(id);
        if (new_var[1] == NULL)
        {
          return zero;
        }
        {
          u32 off = i * 0x18;
          u32 *p = (u32 *)(new_var[0] + off);
          s32 v1;
          s32 v2;
          s16 x;
          *((u32 *) (p + 0x0)) = ((((((*((u32 *) (new_var[1] + 0xc))) >> 3) | ((*((u32 *) (new_var[1] + 0x20))) << 26)) | 0x40000000) | ((*((u32 *) (new_var[1] + 0x18))) << 20)) | ((*((u32 *) (new_var[1] + 0x1c))) << 23)) | 0xf0000;
          v1 = (one << ((*((u32 *) (new_var[1] + 0x18))) + 3)) << 12;
          v2 = (one << ((*((u32 *) (new_var[1] + 0x1c))) + 3)) << 12;
          *((u32 *) ((u8 *)p + 0x4)) = (*((u32 *) (new_var[1] + 0x14))) >> (4 - (((*((u32 *) (new_var[1] + 0x20))) == 2) ? (one) : (zero)));
          ;
          if (i != 4)
          {
            *((u32 *) ((u8 *)p + 0x8)) = zero;
            *((u32 *) ((u8 *)p + 0xc)) = ((u32) ((u16) ((s16) (v2 >> 8)))) << 16;
            *((u32 *) ((u8 *)p + 0x10)) = ((u32) ((u16) ((s16) (v1 >> 8)))) | (((u32) ((u16) ((s16) (v2 >> 8)))) << 16);
            *((u32 *) ((u8 *)p + 0x14)) = (u32) ((u16) ((s16) (v1 >> 8)));
          }
          else
          {
            *((u32 *) ((u8 *)p + 0x8)) = ((u32) ((u16) ((s16) (v2 >> 8)))) << 16;
            *((u32 *) ((u8 *)p + 0xc)) = zero;
            *((u32 *) ((u8 *)p + 0x10)) = (u32) ((u16) ((s16) (v1 >> 8)));
            *((u32 *) ((u8 *)p + 0x14)) = ((u32) ((u16) ((s16) (v1 >> 8)))) | (((u32) ((u16) ((s16) (v2 >> 8)))) << 16);
          }
        }
      }
    }

    return 1;
  }
  return zero;
}
#pragma pop
/* Find the loaded map block texture with the requested resource ID. */
u8 *func_020ee52c(s32 textureId) {
    u8 *texture = NULL;
    for (; (texture = (texture != NULL) ? *(u8 **)(texture + *(u16 *)(data_02160aec + INTRUSIVE_LIST_LINK_OFFSET) + INTRUSIVE_LINK_NEXT) : *(u8 **)data_02160aec) != NULL;) {
        if (*(u16 *)(texture + MAP_BLOCK_TEXTURE_ID) == textureId) {
            return texture;
        }
    }
    return NULL;
}

extern void func_0210c094(void *, void *, void *, void *);
/* Initialize four triangular effect faces and compute their cross-product normals. */
void func_020ee574(void) {
s32 zero=0, faceHeight=EFFECT_FACE_HEIGHT, halfExtent=EFFECT_FACE_HALF_EXTENT;
u8 *effectManager=data_02160aec;
s32 firstVertexOffset=EFFECT_FACE_FIRST_VERTEX;
*(s32 *)(effectManager+EFFECT_FACE_FIRST_VERTEX)=halfExtent;
*(s32 *)(effectManager+0x58c78)=faceHeight;
*(s32 *)(effectManager+0x58c7c)=halfExtent;
*(s32 *)(effectManager+0x58c80)=halfExtent;
*(s32 *)(effectManager+0x58c84)=zero;
*(s32 *)(effectManager+0x58c88)=zero;
*(s32 *)(effectManager+0x58c8c)=zero;
*(s32 *)(effectManager+0x58c90)=zero;
*(s32 *)(effectManager+0x58c94)=halfExtent;
func_0210c094(effectManager+(firstVertexOffset+0),effectManager+0x58c80,effectManager+(firstVertexOffset+24),effectManager+(firstVertexOffset+-12));
*(s32 *)(effectManager+0x58ca4)=zero;
*(s32 *)(effectManager+0x58ca8)=faceHeight;
*(s32 *)(effectManager+0x58cac)=halfExtent;
*(s32 *)(effectManager+0x58cb0)=zero;
*(s32 *)(effectManager+0x58cb4)=zero;
*(s32 *)(effectManager+0x58cb8)=zero;
*(s32 *)(effectManager+0x58cbc)=halfExtent;
*(s32 *)(effectManager+0x58cc0)=zero;
*(s32 *)(effectManager+0x58cc4)=halfExtent;
func_0210c094(effectManager+(firstVertexOffset+48),effectManager+0x58cb0,effectManager+(firstVertexOffset+72),effectManager+(firstVertexOffset+36));
*(s32 *)(effectManager+0x58cd4)=zero;
*(s32 *)(effectManager+0x58cd8)=faceHeight;
*(s32 *)(effectManager+0x58cdc)=zero;
*(s32 *)(effectManager+0x58ce0)=halfExtent;
*(s32 *)(effectManager+0x58ce4)=zero;
*(s32 *)(effectManager+0x58ce8)=zero;
*(s32 *)(effectManager+0x58cec)=zero;
*(s32 *)(effectManager+0x58cf0)=zero;
*(s32 *)(effectManager+0x58cf4)=halfExtent;
func_0210c094(effectManager+(firstVertexOffset+96),effectManager+0x58ce0,effectManager+(firstVertexOffset+120),effectManager+(firstVertexOffset+84));
*(s32 *)(effectManager+0x58d04)=halfExtent;
*(s32 *)(effectManager+0x58d08)=faceHeight;
*(s32 *)(effectManager+0x58d0c)=zero;
*(s32 *)(effectManager+0x58d10)=halfExtent;
*(s32 *)(effectManager+0x58d14)=zero;
*(s32 *)(effectManager+0x58d18)=halfExtent;
*(s32 *)(effectManager+0x58d1c)=zero;
*(s32 *)(effectManager+0x58d20)=zero;
*(s32 *)(effectManager+0x58d24)=zero;
func_0210c094(effectManager+(firstVertexOffset+144),effectManager+0x58d10,effectManager+(firstVertexOffset+168),effectManager+(firstVertexOffset+132));
}

extern s32 func_020ee098(void);
#pragma push
#pragma opt_lifetimes off
