/* 15 functions from 0x020D9E48 to 0x020DAA60 (main), found by ds-decomp. */
#include "common.h"
extern s32 func_020db864(void *,void *,s32),func_0202c668(void *,s32,s32);
extern u8 *func_02023108(void *);
u8 *func_02064cb8(u32,s32);
u8 *func_02026d70(u8 *,u8 *,s32);
extern u8 *data_02160080;

extern u8 *data_02160258;
extern s32 data_02151fcc;
extern u32 gLcgState[3];
extern s32 func_02002404(s32, s32);
extern void actor_set_anim_state(void *, s32, s32);
extern u8 *data_02160080;
extern void func_020d626c(void *, void *);
extern void func_020223f8(void *, s32);
extern void func_02026ddc(void *);

void func_020d9e48(u32 *arg0, u32 *arg1) {
    s32 dx = (s32)arg1[0] - (s32)arg0[0];
    s32 dy = (s32)arg1[2] - (s32)arg0[2];
    *(u16 *)(data_02160258 + 0x48) = func_02002404(dy, dx);
}

void func_020d9e7c(void) {
    u8 *p = data_02160258;
    *(u32 *)(p + 0x7c) &= ~1;
    *(u32 *)(p + 0x88) &= ~2;
    *(u32 *)(p + 0x88) &= ~8;
}

BOOL func_020da008(s32);
BOOL func_020d9ea8(u32 flags,s32 arg1) {
u8 *p=data_02160258;
if(flags) *(u32 *)(p+0x88)|=flags;
if(*(u32 *)(p+0x88)&0x80000000) *(u32 *)(p+0x88)=0;
if(*(u32 *)(p+0x88)&2) *(u32 *)(p+0x88)&=~1;
if(*(u32 *)(p+0x88)&0x10) *(u32 *)(p+0x88)&=~8;
if(arg1!=0) {
s32 value=0;
if(arg1>=0x30) {
if(arg1>0x30 && arg1<=0x88) value=*(u16 *)(data_02160258+0x90)+*(u16 *)(data_02160258+0x94);
else if(arg1>0x88) value=*(u16 *)(data_02160258+0x90)+*(u16 *)(data_02160258+0x92);
}
if(*(u32 *)(p+0x88)&0x10) {
if(arg1==0x30) value=*(u16 *)(data_02160258+0x90);
}
if(value!=0 && !(*(u32 *)(p+0x88)&0x20)) {
func_020da008(value);
*(u32 *)(p+0x88)|=0x10;
}
}
if(*(u32 *)(p+0x88)&1) {
data_02151fcc-=0x20000;
if((data_02151fcc>>12)<0x200) {
data_02151fcc=0x200000;
*(u32 *)(p+0x88)&=~1;
}
} else if(*(u32 *)(p+0x88)&8) {
data_02151fcc+=0x20000;
if((data_02151fcc>>12)>*(u16 *)(data_02160258+0x90)) {
data_02151fcc=*(u16 *)(data_02160258+0x90)<<12;
*(u32 *)(p+0x88)&=~8;
}
}
return (*(u32 *)(p+0x88)&flags)!=0;
}

BOOL func_020da008(s32 arg0) {
    if (data_02151fcc - arg0 < 0) {
        data_02151fcc += 0x20000;
        if (data_02151fcc > (arg0 << 12)) data_02151fcc = arg0 << 12;
    } else {
        data_02151fcc -= 0x20000;
        if (data_02151fcc < (arg0 << 12)) data_02151fcc = arg0 << 12;
    }
    return data_02151fcc == (arg0 << 12);
}

BOOL func_020da060(s32 arg0) {
    s32 *p = (s32 *)data_02160258;
    s32 dx = p[0] - p[3];
    s32 dy;
    s32 dz;
    if (dx < 0) dx = -dx;
    dy = p[1] - p[4];
    if (dy < 0) dy = -dy;
    dz = p[2] - p[5];
    if (dx < 0x5000 && dy <= (arg0 << 12)) {
        if (dz < 0) dz = -dz;
        if (dz < 0x5000) {
            return TRUE;
        }
    }
    return FALSE;
}

void func_020da0c8(s32 arg0) {
    data_02151fcc = arg0 << 12;
}

extern s32 func_020d2e14(s32, s32);
extern void func_0202b6ec(void);
extern void func_0202b398(void);
extern void func_0202b41c(void);
extern void func_0202e4cc(void);
extern s32 func_020981fc(u16);
extern void func_02108ffc(void);
extern u16 func_020329d8(void *);
extern void func_020d0a40(s32);
extern u8 *data_0216011c;
extern u8 *data_02160244;
extern u8 *data_02160090;
void func_020da0dc(void) {
    u8 *node;
    u8 *obj;
    u8 flag;

    func_020d2e14(3, 1);
    func_0202b6ec();
    func_0202b398();
    func_0202b41c();
    func_0202e4cc();
    if (func_020981fc(6) != 0) {
        *(u16 *)(data_0216011c + 0x2c) = *(u16 *)(data_0216011c + 0x3e);
        *(u16 *)(data_0216011c + 0x38) = *(u16 *)(data_0216011c + 0x40);
    }
    *(u16 *)(data_02160244 + 0x108) = 0;
    *(u16 *)(data_02160244 + 0x108) = 1;
    func_02108ffc();
    node = *(u8 **)(data_02160090 + 0x30);
    while (node != NULL) {
        obj = *(u8 **)(node + 0);
        if (obj != NULL) {
            flag = *(u8 *)(obj + 0x17);
            if (flag == 0) {
                *(u16 *)(node + 4) = func_020329d8(*(void **)(obj + 0xc));
            } else if (flag == 3) {
                *(u16 *)(node + 4) = func_020329d8(*(void **)(obj + 0xc));
            } else {
                *(u16 *)(node + 4) = 99;
            }
        }
        node = *(u8 **)(node + 0xc);
    }
    func_020d0a40(4);
}

#pragma push
#pragma opt_propagation off
