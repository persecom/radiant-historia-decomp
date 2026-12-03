/* 5 functions from 0x020A1234 to 0x020A18F8 (main), found by ds-decomp. */
#include "common.h"
extern u8 *data_021600ac;
extern u8 *data_02160204;
extern void func_0209f3a0(int);
extern void func_020a25c8(void);
extern void func_020f1dfc(int,int);
extern void func_0209ed00(void);
extern void func_020ec98c(int);
extern void func_02046448(void);

extern u8 *data_021600b0;
extern void func_020a1750(u32 arg0);

typedef UiButtonQuad UnkSprite_020A1564;

extern const UnkSprite_020A1564 data_02142c54;
extern const UnkSprite_020A1564 data_02142cf4;
extern void func_020a3bbc(s32);
extern void func_021098ac(UnkSprite_020A1564 *);

void func_020a1234(s32 index,s32 start,s32 end,s32 y) {
UnkSprite_020A1564 d=data_02142cf4;
u8 *p=data_021600b0;
s16 x;
*(s8*)(p+0x206+index*12)&=~1;
x=start+(end-start)* *(s16*)(p+0x204+index*12)/7;
if(*(s32*)(p+0x200+index*12)==1) {
if(*(s16*)(p+0x204+index*12)<7) ++*(s16*)(p+0x204+index*12);
else *(s8*)(p+0x206+index*12)|=1;
} else if(*(s32*)(p+0x200+index*12)==0) {
if(*(s16*)(p+0x204+index*12)>0) --*(s16*)(p+0x204+index*12);
}
s8 *flags=(s8*)(p+0x206);
if((flags[index*12]&2)||(flags[index*12]&4))func_020a3bbc(24);else func_020a3bbc(23);
d.textureX=0;d.textureY=0;d.textureWidth=4;d.textureHeight=16;d.x=x;d.y=y;d.z=115;d.width=4;d.height=16;
func_021098ac(&d);
if((flags[index*12]&2)||(flags[index*12]&4))func_020a3bbc(24);else func_020a3bbc(23);
d.textureX=4;d.textureY=0;d.textureWidth=41;d.textureHeight=16;d.x=x+4;d.y=y;d.z=115;d.width=73;d.height=16;
func_021098ac(&d);
if((flags[index*12]&2)||(flags[index*12]&4))func_020a3bbc(24);else func_020a3bbc(23);
d.textureX=46;d.textureY=0;d.textureWidth=6;d.textureHeight=16;d.x=x+77;d.y=y;d.z=115;d.width=6;d.height=16;
func_021098ac(&d);
if((flags[index*12]&2)||(flags[index*12]&4))func_020a3bbc(26);else func_020a3bbc(25);
if(index==0){d.textureY=0;d.textureX=0;}else if(index==1){d.textureX=12;d.textureY=11;}
d.textureWidth=12;d.textureHeight=11;d.x=x+2;s32 py=y+2;d.y=py;d.z=116;d.width=12;d.height=11;
func_021098ac(&d);
if((flags[index*12]&2)||(flags[index*12]&4))func_020a3bbc(28);else func_020a3bbc(27);
if(index==0){d.textureX=58;d.textureWidth=57;d.x=x+20;d.width=57;}
else if(index==1){d.textureX=8;d.textureWidth=45;d.x=x+18;d.width=45;}
d.textureY=12;d.textureHeight=12;d.y=py;d.z=116;d.height=12;
func_021098ac(&d);
if(flags[index*12]&4)flags[index*12]&=~4;
}

void func_020a1564(s32 arg0, s32 arg1) {
    UnkSprite_020A1564 s = data_02142c54;
    s8 *p = (s8 *)data_021600b0;

    if (arg1 == 1) {
        s8 flags = p[0x22a];
        if ((flags & 2) || (flags & 4)) {
            if (flags & 4) {
                p[0x22a] &= ~4;
            }
            func_020a3bbc(0x1f);
        } else {
            func_020a3bbc(0x1e);
        }
        s.textureY = 0;
        s.textureX = 0;
        s.textureWidth = 0x10;
        s.textureHeight = 0xe;
        s.x = 0xa;
        s.y = 0x50;
        s.width = 0x10;
        s.height = 0xe;
        func_021098ac(&s);
        func_020a3bbc(0x20);
        s.textureY = 0;
        s.textureX = 0;
        s.textureWidth = 8;
        s.textureHeight = 0xc;
        s.x = 0;
        s.y = 0x51;
        s.width = 8;
        s.height = 0xc;
        func_021098ac(&s);
    }

    if (arg0 == 1) {
        s8 flags = p[0x236];
        if ((flags & 2) || (flags & 4)) {
            if (flags & 4) {
                p[0x236] &= ~4;
            }
            func_020a3bbc(0x1f);
        } else {
            func_020a3bbc(0x1e);
        }
        s.textureX = 0x10;
        s.textureY = 0;
        s.textureWidth = 0x10;
        s.textureHeight = 0xe;
        s.x = 0xe7;
        s.y = 0x50;
        s.width = 0x10;
        s.height = 0xe;
        func_021098ac(&s);
        func_020a3bbc(0x20);
        s.textureX = 8;
        s.textureY = 0;
        s.textureWidth = 8;
        s.textureHeight = 0xc;
        s.x = 0xf9;
        s.y = 0x51;
        s.width = 8;
        s.height = 0xc;
        func_021098ac(&s);
    }
}

u32 func_020a1734(u32 arg0) {
    return (arg0 >= 1 && arg0 <= 8) ? 1 : 0;
}

void func_020a1750(u32 state) {
u8 *p=data_021600b0;
switch(state) {
case 0: *(u16 *)(p+0xe0)=0; break;
case 2:
*(u16 *)(p+0x126)=0; *(u16 *)(p+0x128)=0; *(u16 *)(p+0x12a)=0;
*(u16 *)(p+0x12c)=0; *(u16 *)(p+0x12e)=0; *(u16 *)(p+0x130)=0;
*(u16 *)(p+0xe0)|=1;
func_0209f3a0(0);
*(int *)(data_021600ac+0x10)=11; break;
case 3: {
s32 index;
p[0x1bc]=2;
index=*(s16 *)(p+0x1c6)*5+*(s16 *)(p+0x1c8);
*(s16 *)(p+0x24e + index*40)&=~0x100;
state=4; break;
}
case 5: {
u8 old;
func_020a25c8();
func_020f1dfc(0x3e5,1);
*(u16 *)(p+0xe0)=(*(u16 *)(p+0xe0)|1)&0xfffd;
func_0209ed00();
func_0209f3a0(1);
func_020ec98c(0);
old=data_02160204[0xd6];
data_02160204[0xd6]=19;
func_02046448();
data_02160204[0xd6]=old; break;
}
case 4:
func_020f1dfc(0x3e5,0);
func_020ec98c(1);
*(u16 *)(p+0xe0)=(*(u16 *)(p+0xe0)|2)&0xfffe;
p[0x1bc]=0; p[0x1c4]=0; break;
}
*(u16 *)(p+0xde)=state;
}

void func_020a18c8(u16 arg0) {
    u8 *ptr = data_021600b0;
    func_020a1750(0xc);
    *(u16 *)(ptr + 0x1a8) = 0;
    *(u16 *)(ptr + 0x1a6) = arg0;
}

