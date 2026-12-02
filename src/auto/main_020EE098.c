/* 8 functions from 0x020EE098 to 0x020EEEA4 (main), found by ds-decomp. */
#include "common.h"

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
extern void func_021168f8(u8 *, u8 *);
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
#pragma optimization_level 3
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
  s32 s1;
  s32 s2;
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
          u8 *p = new_var[0] + off;
          s32 v1;
          s32 v2;
          *((u32 *) (p + 0x0)) = ((((((*((u32 *) (new_var[1] + 0xc))) >> 3) | ((*((u32 *) (new_var[1] + 0x20))) << 26)) | 0x40000000) | ((*((u32 *) (new_var[1] + 0x18))) << 20)) | ((*((u32 *) (new_var[1] + 0x1c))) << 23)) | 0xf0000;
          v1 = (one << ((*((u32 *) (new_var[1] + 0x18))) + 3)) << 12;
          v2 = (one << ((*((u32 *) (new_var[1] + 0x1c))) + 3)) << 12;
          *((u32 *) (p + 0x4)) = (*((u32 *) (new_var[1] + 0x14))) >> (4 - (((*((u32 *) (new_var[1] + 0x20))) == 2) ? (one) : (zero)));
          if (i != 4)
          {
            *((u32 *) (p + 0x8)) = zero;
            *((u32 *) (p + 0xc)) = ((u32) ((u16) ((s16) (v2 >> 8)))) << 16;
            *((u32 *) (p + 0x10)) = ((u32) ((u16) ((s16) (v1 >> 8)))) | (((u32) ((u16) ((s16) (v2 >> 8)))) << 16);
            *((u32 *) (p + 0x14)) = (u32) ((u16) ((s16) (v1 >> 8)));
          }
          else
          {
            *((u32 *) (p + 0x8)) = ((u32) ((u16) ((s16) (v2 >> 8)))) << 16;
            *((u32 *) (p + 0xc)) = zero;
            *((u32 *) (p + 0x10)) = (u32) ((u16) ((s16) (v1 >> 8)));
            *((u32 *) (p + 0x14)) = ((u32) ((u16) ((s16) (v1 >> 8)))) | (((u32) ((u16) ((s16) (v2 >> 8)))) << 16);
          }
        }
      }
    }

    return 1;
  }
  return zero;
}
#pragma pop
u8 *func_020ee52c(s32 arg0) {
    u8 *node = NULL;
    for (; (node = (node != NULL) ? *(u8 **)(node + *(u16 *)(data_02160aec + 0xa) + 4) : *(u8 **)data_02160aec) != NULL;) {
        if (*(u16 *)(node + 0x24) == arg0) {
            return node;
        }
    }
    return NULL;
}

extern void func_0210c094(void *, void *, void *, void *);
void func_020ee574(void) {
s32 zero=0, half=1024, full=2048;
u8 *p=data_02160aec;
s32 off=0x58c74;
*(s32 *)(p+0x58c74)=full;
*(s32 *)(p+0x58c78)=half;
*(s32 *)(p+0x58c7c)=full;
*(s32 *)(p+0x58c80)=full;
*(s32 *)(p+0x58c84)=zero;
*(s32 *)(p+0x58c88)=zero;
*(s32 *)(p+0x58c8c)=zero;
*(s32 *)(p+0x58c90)=zero;
*(s32 *)(p+0x58c94)=full;
func_0210c094(p+(off+0),p+0x58c80,p+(off+24),p+(off+-12));
*(s32 *)(p+0x58ca4)=zero;
*(s32 *)(p+0x58ca8)=half;
*(s32 *)(p+0x58cac)=full;
*(s32 *)(p+0x58cb0)=zero;
*(s32 *)(p+0x58cb4)=zero;
*(s32 *)(p+0x58cb8)=zero;
*(s32 *)(p+0x58cbc)=full;
*(s32 *)(p+0x58cc0)=zero;
*(s32 *)(p+0x58cc4)=full;
func_0210c094(p+(off+48),p+0x58cb0,p+(off+72),p+(off+36));
*(s32 *)(p+0x58cd4)=zero;
*(s32 *)(p+0x58cd8)=half;
*(s32 *)(p+0x58cdc)=zero;
*(s32 *)(p+0x58ce0)=full;
*(s32 *)(p+0x58ce4)=zero;
*(s32 *)(p+0x58ce8)=zero;
*(s32 *)(p+0x58cec)=zero;
*(s32 *)(p+0x58cf0)=zero;
*(s32 *)(p+0x58cf4)=full;
func_0210c094(p+(off+96),p+0x58ce0,p+(off+120),p+(off+84));
*(s32 *)(p+0x58d04)=full;
*(s32 *)(p+0x58d08)=half;
*(s32 *)(p+0x58d0c)=zero;
*(s32 *)(p+0x58d10)=full;
*(s32 *)(p+0x58d14)=zero;
*(s32 *)(p+0x58d18)=full;
*(s32 *)(p+0x58d1c)=zero;
*(s32 *)(p+0x58d20)=zero;
*(s32 *)(p+0x58d24)=zero;
func_0210c094(p+(off+144),p+0x58d10,p+(off+168),p+(off+132));
}

extern s32 func_020ee098(void);
#pragma push
#pragma opt_lifetimes off
void func_020ee6c8(u32 arg0) {
    char name[0x30];
    struct {u32 low:8;u32 size:24;} header;
    u8 *decoded, *packed;
    u8 *src, *dst;
    void *file;
    s32 width;
    s32 y, x, j, k;
    s32 height = 0;
    func_020eec70();
    data_02160aec=func_0210c594(0x58d3c,data_02155c3c);
    func_021091b4();
    func_020ee574();
    *(s16 *)(data_02160aec+0x58d36)=0;
    *(s16 *)(data_02160aec+0x58d38)=0;
    *(u16 *)(data_02160aec+12)=arg0;
    if(arg0 != 0) {
        func_021167ac(data_02160aec,0);
        func_0210ca6c((u32)data_02151cd0,(u32)func_020ee098);
        func_02005e80(name,data_02151ce0);
        file=func_021092d8(name);
        if(func_02092ab0(file,(u16)arg0)!=0x400) {
            s16 w;
            *(s16 *)(data_02160aec+0x58d36)=func_02092994(file,0);
            w=*(s16 *)(data_02160aec+0x58d36);
            width=w;
            *(s16 *)(data_02160aec+0x58d38)=func_02092994(file,0);
            height=*(s16 *)(data_02160aec+0x58d38);
        }
        if(data_02160204[0x139]==1) {
            width=*(s16 *)(data_02160aec+0x58d36);
            height=*(s16 *)(data_02160aec+0x58d38);
            *(s16 *)(data_02160aec+0x58d36)=0x80;
            *(s16 *)(data_02160aec+0x58d38)=0x80;
            if(width>0x80 || height>0x80) {
                *(s16 *)(data_02160aec+0x58d36)=width;
                *(s16 *)(data_02160aec+0x58d38)=height;
            }
        }
        if(file != 0) func_021093b0(file);
        func_020e95ec(data_02160aec+0x58bf4);
        func_020e965c(data_02160aec+0x58bf4,data_02160aec+0x58c20);
        *(u32 *)(data_02160aec+0x58c2c)=0x1f00c0;
        packed=func_02109b14(func_0210eb98(data_02151cf4,arg0),0);
        func_021091b4();
        header.size=*(u32 *)packed>>8;
        decoded=func_0210c594(header.size,data_02155c3c);
        func_021091b4();
        func_02009150(packed,decoded);
        func_021091b4();
        if(decoded != 0) {
            src=decoded;
            dst=data_02160aec+0xbc8;
            for(y=0;y<height;y++) {
                for(x=0;x<width;x++) {
                    if(y<*(s16 *)(data_02160aec+0x58d38) && x<*(s16 *)(data_02160aec+0x58d36)) {
                        if(src[0]!=0x20) dst[0]=src[0]-0x40; else dst[0]=0xff;
                        if(src[1]!=0x20) dst[2]=src[1]-0x41; else dst[2]=0;
                        dst[3]=0; dst[4]=0;
                        if(src[2]!=0x20) {dst[3]=src[2]-0x20;dst[4]=src[2]-0x20;}
                        if(src[3]!=0x20) dst[1]=src[3]-0x40; else dst[1]=0xff;
                        if(src[4]!=0x20) dst[5]=src[4]-0x20; else dst[5]=0xff;
                        if(src[5]>=0x61 && src[5]<=0x7a) {dst[6]=src[5]-0x60;dst[7]=0x63;}
                        else if(src[5]>=0x41 && src[5]<=0x5a) {dst[6]=0;dst[7]=src[5]-0x40;}
                        else {dst[6]=0;dst[7]=0x63;}
                        src+=6;
                    } else {dst[0]=0xff;dst[1]=0xff;dst[3]=0;}
                    dst+=12;
                }
                if(data_02160204[0x139]==1 && width<*(s16 *)(data_02160aec+0x58d36)) {
                    for(j=0;j<*(s16 *)(data_02160aec+0x58d36)-width;j++) {
                        dst[0]=0xff;dst[1]=0xff;dst[3]=0;dst+=12;
                    }
                }
                src+=2;
            }
            if(data_02160204[0x139]==1 && height<*(s16 *)(data_02160aec+0x58d38)) {
                for(j=0;j<*(s16 *)(data_02160aec+0x58d38)-height;j++) {
                    for(k=0;k<*(s16 *)(data_02160aec+0x58d36);k++) {
                        dst[0]=0xff;dst[1]=0xff;dst[3]=0;dst+=12;
                    }
                }
            }
            if(decoded != 0) func_0210c5dc(decoded);
            func_021091b4();
        }
        if(packed != 0) func_0210c5dc(packed);
        func_021091b4();
        ((void (*)(s32,s32,s32,s32))func_020eedc8)(0,0,*(s16 *)(data_02160aec+0x58d36)-1,*(s16 *)(data_02160aec+0x58d38)-1);
        func_021091b4();
        func_020eedcc();
        func_021091b4();
        *(s16 *)(data_02160aec+0x58bd8)=0x7fff;
    } else {
        dst=data_02160aec+0xbc8;
        for(x=0;x<0x4000;x++) {*(s8 *)(dst+0)=-1;*(s8 *)(dst+1)=-1;dst[3]=0;dst+=12;}
    }
}
#pragma pop
void func_020eec70(void)
{
  u8 **pp = &data_02160aec;
  if ((*pp) != NULL)
  {
    if ((*((u16 *) ((*pp) + 0xc))) != 0)
    {
      u8 *node;
      func_0210eb80((*pp) + 0x58be4);
      node = *((u8 **) (*pp));
      while (node != NULL)
      {
        func_021168f8(*pp, node);
        func_0210eb80(node + 8);
        if (node != NULL)
        {
          func_0210c5dc(node);
        }
        node = *((u8 **) (*pp));
      }

      func_0210eb80((*pp) + 0x58be4);
      func_020e9620(((*(&data_02160aec)) + 0x58be4) + 0x10);
      func_020eed30(0);
    }
    if (data_02160aec != NULL)
    {
      func_0210c5dc(data_02160aec);
      data_02160aec = NULL;
    }
  }
  func_020f1e2c();
}

#pragma opt_propagation off
void func_020eed30(s32 arg0) {
    if (data_02160aec == NULL || *(u16 *)(data_02160aec + 0xc) == 0) {
        return;
    }
    if (arg0 != 0) {
        if (*(void **)data_02151c8c == NULL) {
            *(void **)data_02151c8c = func_020eeea4;
            func_0210dae0(data_02151c8c + 4);
            *(u32 *)(data_02160aec + 0x58bdc) = 1;
        }
    } else {
        if (*(void **)data_02151c8c != NULL) {
            func_0210db10(data_02151c8c + 4);
            *(void **)data_02151c8c = NULL;
            *(u32 *)(data_02160aec + 0x58bdc) = 0;
        }
    }
}
#pragma opt_propagation on
void func_020eedc8(void) {
}

void func_020eedcc(void) {
    u8 *base = data_02160aec;
    s32 minI = *(s16 *)(base + 0x58d36);
    s32 maxI = 0;
    s32 minJ = *(s16 *)(base + 0x58d38);
    s32 maxJ = 0;
    s32 i;
    s32 j;
    u8 *cell = base + 0xbc8;
    s32 ny;
    j = 0;
    if (minJ > 0) {
    ny = minI;
    do {
        for (i = 0; i < ny; i++) {
            if (*cell != 0) {
                if (minI > i) minI = i;
                if (maxI < i) maxI = i;
                if (minJ > j) minJ = j;
                if (maxJ < j) maxJ = j;
            }
            cell += 0xc;
        }
        j++;
    } while (j < *(volatile s16 *)(base + 0x58d38));
    }
    *(s32 *)(data_02160aec + 0x58bc8) = minI;
    *(s32 *)(data_02160aec + 0x58bcc) = maxI;
    *(s32 *)(data_02160aec + 0x58bd0) = minJ;
    *(s32 *)(data_02160aec + 0x58bd4) = maxJ;
}

