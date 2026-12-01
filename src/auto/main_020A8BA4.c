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

#pragma push
#pragma opt_propagation off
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
row = 0;
do {
s32 sh=shift;
u8 *q = dst;
u8 bits;
u8 value = *q;
col = zero;
if (n > 0) {
do {
bits=*src++;
pixel = zero;
do {
s32 next = (s32)bits >> 2;
u8 v = bits & 3;
bits = (u8)next;
{ u8 mask = ~(3u<<sh); u8 part = v<<sh;
value &= mask;
value |= part; }
sh=(sh+2)&7;
if(sh==0) { *q++=value; value=*q; }
} while (++pixel < 4);
} while (++col < n);
}
if(sh==0) *q=value;
dst = q + (skip >> 2);
} while (++row < 12);
row = 0;
do {
u32 line = y+row;
(*(u32 **)(p+0x50))[2+(line>>5)] |= 1 << (line&31);
} while (++row < 12);
}
#pragma pop
