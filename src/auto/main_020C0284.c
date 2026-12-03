/* 15 functions from 0x020C0284 to 0x020C11F4 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    s16 unk[10];
} Unk20;

static inline void SetRect_020c0660(Unk20 *p, s16 x, s16 y, s16 w, s16 h, s16 dw, s16 dh) {
p->unk[1]=x;p->unk[2]=y;p->unk[3]=w;p->unk[4]=h;p->unk[8]=dw;p->unk[9]=dh;
}
extern const Unk20 data_02143dcc;
extern const Unk20 data_02143e30;
extern const Unk20 data_02143df4;
extern const Unk20 data_02143e1c;
typedef struct {
    s32 data[16];
} Unk64;
extern const Unk64 data_02143e4c;
typedef struct {
    s32 data[286];
} Unk1144;
extern const Unk1144 data_02143e8c;
s32 _s32_div_f(s32,s32);
extern u8 *data_02160a6c;
extern void func_020a3bbc(s32);
extern void func_021098ac(void *);

extern void func_0210c5dc(void *);
extern u32 data_02155c3c;
extern void *data_02160218;
extern void *func_0210c594(u32, u32);
extern s32 func_020dd9b4(void *, u32 *);
extern s32 func_02117d80();
extern s32 func_020dddfc(void *, void *, s32);
extern void func_020020f8(void *, void *, void *);
extern void update_field_objects(void);
extern void func_0210d9e4(void *);
extern void func_021167ac(void *, s32);
extern void func_021167f0(void *, void *);
void func_020c0284(s32 x, s32 y, s32 arg2, s32 value, s16 size) {
    s32 divisor;
    s16 index, width, height;
    s32 growth;
    Unk20 buf = data_02143df4;
    *(volatile u32 *)0x40004a4 = 0x1f0080;
    if (value <= 6) {
        func_020a3bbc(0x70);
    } else if (value <= 12) {
        func_020a3bbc(0x71);
    } else if (value <= 18) {
        func_020a3bbc(0x72);
    } else if (value <= 24) {
        func_020a3bbc(0x73);
    } else {
        func_020a3bbc(0x74);
    }
    buf.unk[1] = 0;
    buf.unk[2] = 0;
    growth = size * 3;
    width = 15 + growth;
    height = 16 + growth;
    if (size == 0) {
        buf.unk[3] = width;
        buf.unk[4] = height;
    } else {
        buf.unk[3] = 15;
        buf.unk[4] = 16;
    }
    buf.unk[7] = arg2 + 0x2bf;
    buf.unk[8] = width;
    buf.unk[9] = height;
    divisor = 1;
    index = 0;
    do {
        s16 current;
        if (divisor == 1) {
            current = value % 10;
        } else {
            current = (value / divisor) % 10;
        }
        buf.unk[1] = current * 15;
        buf.unk[5] = x - index * width - ((s16)growth >> 1);
        buf.unk[6] = y - ((s16)growth >> 1);
        func_021098ac(&buf);
        index++;
        divisor = (s16)divisor * (s16)10;
        if (value < divisor) {
            divisor = -1;
        }
    } while (divisor > 0);
}

void func_020c0454(u8 *arg0, s32 arg1) {
Unk20 buf=data_02143e1c;
s32 percent;
s32 width;
if(!arg1) return;
percent=_s32_div_f(*(s32 *)(*(u8 **)(arg0+0x118)+4)*100,*(s32 *)(*(u8 **)(arg0+0x118)+8));
*(volatile u32 *)0x40004a4=0x1f00c0;
func_020a3bbc(0x20);
buf.unk[1]=0;buf.unk[2]=0;buf.unk[3]=0xc2;buf.unk[4]=5;
buf.unk[8]=0xc2;buf.unk[9]=5;buf.unk[5]=4;buf.unk[6]=0xb7;
func_021098ac(&buf);
if(*(s32 *)(*(u8 **)(arg0+0x118)+4)<=0) return;
buf.unk[7]++;
width=percent*192/100;
buf.unk[1]=0;buf.unk[2]=5;buf.unk[3]=width;buf.unk[4]=3;
buf.unk[8]=width;buf.unk[9]=3;buf.unk[5]=5;buf.unk[6]=0xb8;
func_021098ac(&buf);
}

void func_020c0588(void){
Unk20 buf=data_02143dcc;
*(volatile u32 *)0x040004a4=0x001f00c0;
func_020a3bbc(0x64);
buf.unk[1]=0;buf.unk[2]=0;buf.unk[3]=0x20;buf.unk[4]=0x20;buf.unk[8]=0x20;buf.unk[9]=0x20;
{
u8 *obj=*(u8 **)((u8 *)data_02160a6c+0x70);
while(obj!=NULL){
if(*(u32 *)(obj+0x80)&0x4000){
u8 *p=*(u8 **)(obj+0x1a4);
buf.unk[5]=*(u32 *)(obj+0xfc)-0x10;
buf.unk[6]=*(u32 *)(obj+0x100)-*(u32 *)(p+4)-0x20;
func_021098ac(&buf);
}
obj=*(u8 **)(obj+0x13c);
}
}
}

#pragma push
#pragma opt_propagation off
