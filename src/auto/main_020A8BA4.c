/* 19 functions from 0x020A84B8 to 0x020A94B8 (main), found by ds-decomp. */
#include "common.h"
extern u8 *data_02160078, *data_02160204;
extern u8 *data_02162880;
void func_020a87b0(void *arg0);
extern void func_0210fd24();
extern void func_0210fd38();
extern void func_0210fd94();


extern void func_0210c5dc(void *);
extern void func_0210dba0(void *);
extern void (*data_02156154)(void *);
extern u32 data_02160148[];
u32 func_020a8828(u32 arg0);
extern u32 data_02155c3c;
extern u32 (*data_02156150)(s32, s32, s32);
void *func_0210c594(s32, u32);
void func_02008e68(s32, void *, u32);
void func_020a8ba4(u8 *, s32, s32, s32);
s32 func_020a916c(s32);
void func_020a8a50();
void func_020a899c(void *);
void func_020a8750(void *);
void func_020a9058(void);
void func_0210db70(void *);

void func_0210dbd0(void *);

extern void func_0210dbe8(void *);

void func_020a8a84(void *);
void func_020a8ab8(u8 *);
void func_020a8958(void *);
void func_020a8d4c();

#pragma opt_propagation off

#pragma opt_propagation on

#pragma push
#pragma scheduling off

void func_020a8ba4(u8 *p, s32 x, s32 y, s32 ch) {
s32 zero = 0;
s32 width, n, skip, row, col, pixel, shift, valid;
u8 *dst, *src;
if(x < 0) valid = 0;
else if(x + func_020a916c(ch) > *(s32 *)(p+0x18)) valid = 0;
else if(y < 0) valid = 0;
else if(y + 12 > *(s32 *)(p+0x1c)) valid = 0;
else valid = 1;
if(!valid) return;
width = *(s32 *)(p+0x18);
dst = *(u8 **)(p+0x10) + (x >> 2) + y * (width >> 2);
shift = (x & 3)*2;
if(ch < 0) {src = (u8 *)data_02160148[33] + (ch<<4) + (ch<<3); n=2;}
else {src = (u8 *)data_02160148[33] + (ch<<5) + (ch<<2); n=3;}
skip = width - n*4;
for(row=0;row<12;row++) {
s32 sh=shift;
u8 *q = dst;
u8 value = *q;
for(col=zero;col<n;col++) {
u8 bits=*src++;
for(pixel=zero;pixel<4;pixel++) {
u32 v=bits&3;
bits = (u8)(bits >> 2);
{ u8 mask = ~(3<<sh); u8 part = v<<sh;
value &= mask;
value |= part; }
sh=(sh+2)&7;
if(sh==0) { *q=value; value=*++q; }
}
}
if(sh==0) *q=value;
dst = q + (skip >> 2);
}
for(row=0;row<12;row++) {
u32 line = y+row;
(*(u32 **)(p+0x50))[2+(line>>5)] |= 1 << (line&31);
}
}
#pragma pop
void func_020a8d4c(u8 *p, s32 x, s32 y, s32 ch)
{
  u32 *dst;
  u8 *src;
  s32 endx;
  s32 shift;
  s32 valid;
  s32 endy;
  s32 width;
  s32 col;
  s32 n;
  if (x < 0)
  {
    valid = 0;
  }
  else
    if ((x + func_020a916c(ch)) > (*((s32 *) (p + 0x18))))
  {
    valid = 0;
  }
  else
    if (y < 0)
  {
    valid = 0;
  }
  else
    if ((y + 12) > (*((s32 *) (p + 0x1c))))
  {
    valid = 0;
  }
  else
  {
    valid = 1;
  }
  if (!valid)
  {
    return;
  }
  shift = *((s32 *) (p + 0x30));
  src = (((u8 *) data_02160148[33]) + (ch << 5)) + (ch << 2);
  endy = y + 12;
  dst = *((u32 **) (p + 0x10));
  endx = x + 12;
  width = func_020a916c(ch) - 1;
  {
    u32 *bits = (*((u32 **) (p + 0x38))) + 2;
    u32 bit = ((y >> 3) << (*((s32 *) (p + 0x30)))) + (x >> 3);
    bits[bit >> 5] |= 1 << (bit & 31);
  }
  {
    u32 *bits = (*((u32 **) (p + 0x38))) + 2;
    u32 bit = (((y + 6) >> 3) << (*((s32 *) (p + 0x30)))) + (x >> 3);
    bits[bit >> 5] |= 1 << (bit & 31);
  }
  {
    u32 *bits = (*((u32 **) (p + 0x38))) + 2;
    u32 bit = (((y + 11) >> 3) << (*((s32 *) (p + 0x30)))) + (x >> 3);
    bits[bit >> 5] |= 1 << (bit & 31);
  }
  {
    u32 *bits = (*((u32 **) (p + 0x38))) + 2;
    u32 bit = ((y >> 3) << (*((s32 *) (p + 0x30)))) + ((x + width) >> 3);
    bits[bit >> 5] |= 1 << (bit & 31);
  }
  {
    u32 *bits = (*((u32 **) (p + 0x38))) + 2;
    u32 bit = (((y + 6) >> 3) << (*((s32 *) (p + 0x30)))) + ((x + width) >> 3);
    bits[bit >> 5] |= 1 << (bit & 31);
  }
  {
    u32 *bits = (*((u32 **) (p + 0x38))) + 2;
    u32 bit = (((y + 11) >> 3) << (*((s32 *) (p + 0x30)))) + ((x + width) >> 3);
    bits[bit >> 5] |= 1 << (bit & 31);
  }
  if (width > 8)
  {
    {
      u32 *bits = (*((u32 **) (p + 0x38))) + 2;
      u32 bit = ((y >> 3) << (*((s32 *) (p + 0x30)))) + ((x + (width >> 1)) >> 3);
      bits[bit >> 5] |= 1 << (bit & 31);
    }
    {
      u32 *bits = (*((u32 **) (p + 0x38))) + 2;
      u32 bit = (((y + 6) >> 3) << (*((s32 *) (p + 0x30)))) + ((x + (width >> 1)) >> 3);
      bits[bit >> 5] |= 1 << (bit & 31);
    }
    {
      u32 *bits = (*((u32 **) (p + 0x38))) + 2;
      u32 bit = (((y + 11) >> 3) << (*((s32 *) (p + 0x30)))) + ((x + (width >> 1)) >> 3);
      bits[bit >> 5] |= 1 << (bit & 31);
    }
  }
  n = 0;
  for (; y < endy; y++)
  {
    for (col = x; col < endx; col++)
    {
      u32 pixel = (src[n >> 2] >> ((n & 3) * 2)) & 3;
      long offset = ((col & (~7)) + (y & 7)) + ((y & (~7)) << shift);
      u32 sh = (col & 7) * 4;
      n++;
      dst[offset] &= ~(15 << sh);
      dst[offset] |= pixel << sh;
    }

  }

}

extern void func_0210fd24(u32 *, u32);
extern void func_0210fd38(u32 *, u32, u32, u32);
extern void func_0210fd94(u32 *);
extern void func_020a9068(u32);
void func_020a9058(void) {
    func_020a9068(0x1f);
}

void func_020a9068(u32 alpha) {
u8 *p=data_02162880;
s32 w,h;
s16 s,t;
*(volatile u32 *)0x40004a4=(alpha<<16)|0xc0;
*(volatile u32 *)0x4000480=0x7fff;
if(!*(s32 *)(p+0x40)) return;
w=*(s32 *)(p+0x18)<<12;
h=*(s32 *)(p+0x1c)<<12;
*(volatile u32 *)0x4000444=0;
*(volatile u32 *)0x40004a8=*(u32 *)(p+0x38);
*(volatile u32 *)0x40004ac=*(u32 *)(p+0x3c);
*(volatile u32 *)0x4000470=*(u32 *)(p+0x44);
*(volatile u32 *)0x4000470=*(u32 *)(p+0x48);
*(volatile u32 *)0x4000470=*(u32 *)(p+0x4c);
*(volatile u32 *)0x400046c=w;
*(volatile u32 *)0x400046c=h;
*(volatile u32 *)0x400046c=0x1000;
s=(s16)(w>>8);
t=(s16)(h>>8);
*(volatile u32 *)0x4000500=1;
*(volatile u32 *)0x4000488=0;
*(volatile u32 *)0x4000490=0;
*(volatile u32 *)0x4000488=(u16)t<<16;
*(volatile u32 *)0x4000490=0x10000;
*(volatile u32 *)0x4000488=(u16)s|((u16)t<<16);
*(volatile u32 *)0x4000490=0x10040;
*(volatile u32 *)0x4000488=(u16)s;
*(volatile u32 *)0x4000490=0x40;
*(volatile u32 *)0x4000504=0;
*(volatile u32 *)0x4000448=1;
}

extern s8 data_02150008[128];
extern u32 data_02160144;
s32 func_020a916c(s32 arg0) {
    s32 v = arg0 >= 0x80 ? 0xc : data_02150008[arg0];
    return v + data_02160144;
}

u16 func_020a9194(u8 **p) {
s32 c;
if (*p == 0) return 0xff00;
for (;;) {
c = *(*p)++;
if (c < 0xfd || c == 0xfe || ((u32)(c - 0xfa) <= 2)) {
switch(c) {
case 0xfe: c = *(*p)++ | 0x100; break;
case 0xfc: c = *(*p)++ | 0x200; break;
case 0xfb: c = *(*p)++ | 0x300; break;
case 0xfa: c = *(*p)++ | 0x400; break;
}
break;
}
if(c == 0xff) {
if (p[1] == 0) { --*p; c = 0xff00; break; }
*p = p[1]; p[1] = 0; continue;
}
c = *(*p)++ | ((u16)c << 8);
if(c >= 0xfd10 && c <= 0xfd13) {
p[1] = *p;
switch(c) {
case 0xfd10: *p = data_02160078+0x12; break;
case 0xfd11: *p = data_02160204+2; break;
case 0xfd12: *p = data_02160204+0x22; break;
case 0xfd13: *p = data_02160204+0x42; break;
}
continue;
}
break;
}
return c;
}

u16 func_020a932c(u8 **p) {
s32 c;
if (*p == 0) return 0xff00;
for (;;) {
c = *(*p)++;
if (c < 0xfd || c == 0xfe || ((u32)(c - 0xfa) <= 2)) {
switch(c) {
case 0xfe: c = *(*p)++ | 0x100; break;
case 0xfc: c = *(*p)++ | 0x200; break;
case 0xfb: c = *(*p)++ | 0x300; break;
case 0xfa: c = *(*p)++ | 0x400; break;
}
break;
}
if(c == 0xff) continue;
c = *(*p)++ | ((u16)c << 8);
if(c >= 0xfd10 && c <= 0xfd13) {
p[1] = *p;
switch(c) {
case 0xfd10: *p = data_02160078+0x12; break;
case 0xfd11: *p = data_02160204+2; break;
case 0xfd12: *p = data_02160204+0x22; break;
case 0xfd13: *p = data_02160204+0x42; break;
}
continue;
}
if (c == 0xfd14) c = 0xfd14;
else if (c == 0xfd00) c = 0xfd00;
break;
}
return c;
}

