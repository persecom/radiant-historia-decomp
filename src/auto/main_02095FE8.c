/* 14 functions from 0x02095874 to 0x02096740 (main), found by ds-decomp. */
#include "common.h"
extern void func_02094990(s32,s32);
extern void func_0209491c(s32,s32,s32);
extern u8 *data_02160090;

extern u8 *data_02160110;
extern void *func_02093658(u16);
extern void func_02093424(void *, s32);
extern u8 *func_02095198(void);
extern void func_02093358(u16, s32, s32);
extern void func_02093510(void *, s32);
extern u8 func_020329d8(void);
extern void func_0209353c(s32, s32, s16);
extern void *func_020936f8(s32, s32, s32, s32, s32, s32, s32);
extern void func_020938b0(void *, s32, s32);

void func_0209368c(u16,s32,s32);

#pragma opt_propagation off

#pragma opt_propagation on
extern void func_02094990(s32,s32);
extern void func_0209491c(s32,s32,s32);
#pragma opt_propagation off

#pragma opt_propagation on

#pragma opt_lifetimes off

void func_02095fe8(u8 *arg0) {
    u8 *p2 = *(u8 **)(*(u8 **)(arg0 + 0x14) + 8);
    u8 *p1 = *(u8 **)arg0;
    s16 x, y;
    u8 color = 0x7b;
    s32 zero = 0;
    s32 mode = 0x1e;

    *(u16 *)(data_02160110 + 0xce) = *(u16 *)p2;
    data_02160110[0xd0] = p1[0x114];
    data_02160110[0xd1] = ((u8 (*)(u8 *))func_020329d8)(arg0);
    func_02093510(p2, 0xd);
    func_02093510(p2, 6);
    func_02093510(p2, 2);
    func_0209353c(mode, zero, (s16)(*(s16 *)(p2 + 0xe) - 2));
    p2 = func_02093658(mode);
    x = *(s16 *)(p2 + 0xc);
    y = *(s16 *)(p2 + 0xe);
    func_02093424(p2, 1);
    func_02093510(p2, color);
    func_020938b0(func_020936f8((u16)(*(u16 *)(p1 + 0x90) + 7), mode, x, y, zero, 4, color), 0xf, color);
}
void func_020960dc(void) {
    func_02093424(func_02093658(0x1e), 0);
}

void func_020960f4(void) {
u8 *p; s32 y,x; s32 id=*(s16 *)(data_02160110+0xce);
if(id==-1) return;
p=func_02093658((u16)id);
if(p) {
x=*(s16 *)(p+0xc); y=*(s16 *)(p+0xe);
func_020938b0(func_020936f8(14,*(u16 *)(data_02160110+0xce),x,y,3,2,13),1,13);
func_020938b0(func_020936f8(16,*(u16 *)(data_02160110+0xce),x,y,4,4,2),1,2);
func_020938b0(func_020936f8((u16)(data_02160110[0xd0]+1),*(u16 *)(data_02160110+0xce),x,y,2,4,6),1,6);
}
*(s16 *)(data_02160110+0xce)=-1;
}

void func_020961f8(u8 *arg0) {
    u8 *p = *(u8 **)(*(u8 **)(arg0 + 0x14) + 8);
    u8 *q = *(u8 **)arg0;
    *(u16 *)(data_02160110 + 0xce) = *(u16 *)p;
    data_02160110[0xd0] = q[0x114];
    data_02160110[0xd1] = ((u8 (*)(u8 *))func_020329d8)(arg0);
    func_02093510(p, 0xd);
    func_02093510(p, 6);
    func_02093510(p, 2);
}

void func_0209625c(void) {
u8 *node; u16 i=0; node=*(u8 **)(data_02160090+8);
while(node) {
u8 *q=*(u8 **)(node+0x14);
if(q) {
u8 *p=*(u8 **)(q+8);
s32 x,y; u16 id;
func_02093510(p,0x7c);func_02093510(p,0x7d);
x=*(s16 *)(p+0xc);y=*(s16 *)(p+0xe);id=*(u16 *)p;
if(i+1<=9) func_020938b0(func_020936f8((u16)((i+1)%10+0x55),id,x,y,0,4,0x7c),1,0x7c);
else func_020938b0(func_020936f8(0x5f,id,x,y,0,4,0x7d),1,0x7d);
}
i++;node=*(u8 **)(node+0x1c);
}
}

extern u8 *func_020935ec(void *, s32);
void func_02096360(s32 arg0) {
    u8 *node = *(u8 **)(data_02160090 + 8);

    while (node != NULL) {
        u8 *sub = *(u8 **)(node + 0x14);
        if (sub != NULL) {
            u8 *obj = *(u8 **)(sub + 8);
            s16 x = *(s16 *)(obj + 0xc);
            s16 y = *(s16 *)(obj + 0xe);
            u16 id = *(u16 *)(obj + 0);

            if (arg0 != 0) {
                if (*(u32 *)(*(u8 **)node + 0x80) & 0x1000) {
                    u8 *res = (u8 *)func_020936f8(0x60, id, x, y, 0, 4, 0x7e);
                    func_020938b0(res, 1, 0x7e);
                    if (func_020935ec(res, 0x77) != NULL) {
                        *(u32 *)(func_020935ec(res, 0x77) + 0x20) = 0;
                        *(u32 *)(func_020935ec(res, 0x78) + 0x20) = 0;
                        *(u32 *)(func_020935ec(res, 0x79) + 0x20) = 0;
                        *(u32 *)(func_020935ec(res, 0x7a) + 0x20) = 0;
                        *(u32 *)(func_020935ec(res, 0x10) + 0x20) = 0;
                        *(u32 *)(func_020935ec(res, 0x12) + 0x20) = 0;
                    }
                }
            } else {
                func_02093510(obj, 0x7e);
                if (func_020935ec(obj, 0x77) != NULL) {
                    u8 *p;
                    *(u32 *)(func_020935ec(obj, 0x77) + 0x20) = 1;
                    *(u32 *)(func_020935ec(obj, 0x78) + 0x20) = 1;
                    *(u32 *)(func_020935ec(obj, 0x79) + 0x20) = 1;
                    *(u32 *)(func_020935ec(obj, 0x7a) + 0x20) = 1;
                    *(u32 *)(func_020935ec(obj, 0x10) + 0x20) = 1;
                    p = func_020935ec(obj, 0x12);
                    if (p != NULL) {
                        *(u32 *)(p + 0x20) = 1;
                    }
                }
            }
        }
        node = *(u8 **)(node + 0x1c);
    }
}

#pragma opt_propagation on
void func_02096504(u8 *arg, s32 unused, s32 index) {
    u8 *p;
    s32 id;
    u16 i;
    s32 x, y;
    s32 base;
    if (!arg) return;
    p = *(u8 **)(arg + 8);
    id = *(u16 *)p;
    if (arg[0x16] & 1) return;
    arg[0x16] |= 1;
    y = *(s16 *)(p + 0xe);
    x = *(s16 *)(p + 0xc);
    func_020938b0(func_020936f8(0x53, id, x, (s16)(y - 16), 4, 4, 16), 1, 16);
    func_020938b0(func_020936f8(0x54, id, x, y, 4, 4, 18), 1, 18);
    func_020938b0(func_020936f8(0x25, id, x, y, 3, 4, 7), 1, 7);
    i = 0;
    func_02094990(index, 0);
    func_0209491c(index, 8, 1);
    base = index * 4 + 0x2b;
    do {
        u32 tag = i + 0x77;
        void *obj = func_020936f8((u16)(i + base), id, x, y, 3, 4, (u16)(tag & 0xffff));
        func_020938b0(obj, 1, (u16)tag);
        i++;
    } while (i < 4);
}
#pragma opt_propagation on
extern void *func_020936f8(s32, s32, s32, s32, s32, s32, s32);
extern void func_020938b0(void *, s32, s32);
extern void func_020932a8(s32, s16);
extern void func_02093444(s32);
void func_02096670(s32 arg0, s16 arg1) {
    if (arg0 == 0) {
        void *p;
        p = func_020936f8(0x61, 0x24, 0x56, 0, 0, 2, 0x7f);
        func_020938b0(p, 5, 0x7f);
        p = func_020936f8(0x62, 0x24, 0x56, 0, 0, 4, 0x80);
        func_020938b0(p, 5, 0x80);
    } else if (arg0 == 1) {
        func_020932a8(0x24, (s16)(arg1 + 0x56));
    } else if (arg0 == 2) {
        func_02093444(0x24);
    }
}

