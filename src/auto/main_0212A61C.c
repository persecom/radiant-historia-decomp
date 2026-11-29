/* 57 functions from 0x02129A6C to 0x0212A9FC (main), found by ds-decomp. */
#include "common.h"
extern char data_02156a84[], data_02156aa4[], data_02156ac4[], data_02156ae4[];
extern void func_0212be08(void *,void *);
extern s32 func_0212b5ac(void *,s32,void *,void *,void *,void *,void *,void *,void *,void *);
extern s32 func_0212b72c(void *,s32,void *,void *);
extern s32 func_0212b69c(void *,s32,void *);
extern s32 func_0212b7ac(void *,s32,void *,void *);
extern s32 func_0212b8e0(void *,s32,void *,void *,void *,void *,void *,void *,void *);
extern s32 func_0212bad8(void *,s32,void *,void *,void *,void *);
extern void func_02129708(void *,s32,s32);
extern void func_0212bda8(char *);
extern s32 data_02156a80;
extern char data_02156b30[];
extern char data_02156b38[];
extern void func_02132c40(void *,s32,const char *,...);
extern s16 data_02145088[];

extern void func_021297c0(void *, u32, u32, u32, u32);
extern void func_021297f8(void *, u32, u32, u32, u32);
extern void func_02129830(void *);
extern void func_0212a71c(u16 *, s16 *, s32);

extern void func_0213807c(void);
extern void func_02129624(void);
extern void func_02129a50(void);
extern void func_02129798(void *);
extern void func_02013878(void *, s32, u32);
extern void func_0212a0e4();
extern void *memset(void *, int, unsigned long);
extern u32 data_021735a4[244];
extern u8 data_0217358c[12];
extern volatile u32 data_02173974[2];
extern s32 func_02129db4(void *, void *, u32);

#pragma intrinsics on

#pragma intrinsics off

#pragma opt_propagation off

#pragma opt_propagation on
void *func_0212965c(void);
void func_02129d80(u8 *);

void func_02129724(void *,void *,void *);
void func_0212976c(void *,s32,s32,s32);
s32 func_0212a2dc(u8 *,u32,s16 *,s16 *,s16 *);

extern void func_02129624(void);
extern void func_02129a50(void);

extern char data_02156b08[];
extern void func_0212bda8(char *);
extern void func_02129748(void *, void *, void *);
extern void func_0212977c(void *, void *, void *, void *);
extern void func_02129724(void *, void *, void *);
extern void func_0212976c(void *, s32, s32, s32);

extern u64 _s32_div_f(s32, s32);

extern u64 _s32_div_f(s32, s32);
extern void func_0212984c(void *);
extern void func_02129878(void *);

#pragma scheduling off

#pragma scheduling on

#pragma scheduling off

void func_0212a61c(u8 *p) {
s32 remaining, end, format;
format = *(s32 *)(p+0x50);
s32 count = *(s32 *)(p+0x4c) / format;
remaining = *(s32 *)(p+0x70);
s32 unit = *(s32 *)(p+0x58);
s32 start = *(s32 *)(p+0x68);
s32 length = *(s32 *)(p+0x6c);
s32 rounded = remaining + (u32)unit - 1;
s32 limit = rounded / unit;
s32 pad = unit - 1 - rounded % unit;
end = *(s32 *)(p+0x60);
s32 blocks = ((s32)((u32)unit) + (end-start) - 1)/unit;
s32 span = blocks * unit;
s32 max;
if (limit < blocks) {
start += span;
if (start-pad < end) blocks++;
}
if (remaining < length) length += pad;
max = length/unit;
count = count <= max ? count : max;
count = count <= limit ? count : limit;
count = count <= blocks ? count : blocks;
if (format == 2) func_0212a5d4(p,count);
else func_0212a594(p,count);
}
void func_0212a71c(u16 *arg0, s16 *arg1, s32 arg2) {
    if (arg2 > 0) {
        do {
            *arg0++ = *arg1++;
        } while (--arg2 > 0);
    }
}

extern s32 func_021297b8(u32);
extern void func_021298a8(u32);
extern void func_0212a61c(u8 *);
extern void func_0212a788(u8 *);
extern void func_02129a14(u8 *);
extern void func_0212a864(u8 *);
extern void func_0212a944(u8 *);
void func_0212a73c(u16 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_0212a71c(arg0, arg0 + arg1, arg3);
    func_0212a71c(arg0 + arg2, arg0 + (arg2 + arg1), arg3);
}

void func_0212a774(u16 *arg0, u32 arg1, u32 arg2, s32 arg3) {
    func_0212a71c(arg0, arg0 + arg1, arg3);
}

extern void *func_0212988c(void *);
extern void func_0212a73c(u16 *, s32, s32, s32);
extern void func_0212a774(u16 *, u32, u32, s32);
void func_0212a788(u8 *self) {
 s32 f58=*(s32 *)(self+0x58);
 s32 b=*(s32 *)(self+0x54);
 s32 c;
 s32 a=*(s32 *)(self+0x70)+f58-1;
 s32 f68=*(s32 *)(self+0x68);
 s32 f5c=*(s32 *)(self+0x5c);
 s32 f40=*(s32 *)(self+0x40);
 s32 f44=*(s32 *)(self+0x44);
 s32 n,q1,q2;
 s32 r4;
 r4=f58-1-a%f58;
 n=(s32)func_0212988c(*(void **)(self+8));
 c=*(s32 *)(self+0x50);
 q1=n*f58/c;
 q2=a/f58;
 if(q2*c<=n) q1-=r4;
 *(s32 *)(self+0x90)=q1;
 *(s32 *)(self+0x94)=n*b;
 if(f68+q1<f40)return;
 f68+=q1; f68-=f40;
 if(*(s32 *)(self+0x50)==2)func_0212a73c((u16 *)f5c,f40,f44,f68);
 else func_0212a774((u16 *)f5c,f40,f44,f68);
}

void func_0212a864(u8 *arg0) {
    if (*(u32 *)(arg0 + 4) == 1) {
        if (func_021297b8(*(u32 *)(arg0 + 8)) == 0) {
            ((void (*)(u32, u8 *, u8 *, u8 *))(*(u32 *)(arg0 + 0x78)))(
                *(u32 *)(arg0 + 0x7c), arg0 + 0x68, arg0 + 0x6c, arg0 + 0x70);
            func_0212a61c(arg0);
            *(u32 *)(arg0 + 4) = 2;
        }
    }
    if (*(u32 *)(arg0 + 4) == 2) {
        func_021298a8(*(u32 *)(arg0 + 8));
        if (func_021297b8(*(u32 *)(arg0 + 8)) == 3) {
            func_0212a788(arg0);
            func_02129878((void *)*(u32 *)(arg0 + 8));
            ((void (*)(u32, u32, u32))*(u32 *)(arg0 + 0x80))(
                *(u32 *)(arg0 + 0x84), *(u32 *)(arg0 + 0x94), *(u32 *)(arg0 + 0x90));
            *(u32 *)(arg0 + 4) = 3;
        }
    }
}

void func_0212a904(u8 *arg0) {
    s16 val = *(s16 *)(arg0 + 0x98);
    if (val == 0) {
        func_0212a864(arg0);
    } else if (val == 10) {
        func_02129a14(arg0);
    }
    if (*(u32 *)(arg0 + 0xec) != 0) {
        func_0212a944(arg0);
    }
}

void func_0212a944(u8 *arg0) {
    u32 count = *(u32 *)(arg0 + 0x90);
    s32 delta = *(u32 *)(arg0 + 0x94) - *(u32 *)(arg0 + 0xe4);
    if (delta < 0) {
        delta = 0x7fffffff - *(u32 *)(arg0 + 0xe4) + *(u32 *)(arg0 + 0x94);
    }
    ((void (*)(u32, s32, u32))(*(u32 *)(arg0 + 0xec)))(
        *(u32 *)(arg0 + 0xf0), delta, *(s8 *)(arg0 + 0xe) * (count << 1));
    *(u32 *)(arg0 + 0xe4) = *(u32 *)(arg0 + 0x94);
}

void func_0212a98c(void) {
    data_02173974[1]++;
    if (data_02173974[1] == 1) {
        data_02173974[0] = 0;
    }
}

void func_0212a9b4(void) {
    data_02173974[1]--;
    if (data_02173974[1] == 0) {
        data_02173974[0] = 0;
    }
}

void func_0212a9dc(void) {
    func_0213807c();
}

extern void func_0213808c(void);
void func_0212a9e8(void) {
    func_0213808c();
}

void func_0212a9f4(void) {
}

void func_0212a9f8(void) {
}

