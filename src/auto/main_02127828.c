/* 40 functions from 0x02126F50 to 0x02127E74 (main), found by ds-decomp. */
#include "common.h"
static inline void init_playback_02127ad0(u8 *obj) {
    *(s16 *)(obj + 0x46) = 0;
    obj[0x6c] = 1;
    *(s32 *)(obj + 0x54) = 0;
    *(s32 *)(obj + 0x58) = 0;
    *(s32 *)(obj + 0x5c) = 0;
    *(s16 *)(obj + 0x60) = 0;
    *(s32 *)(obj + 0x64) = 0;
    *(s16 *)(obj + 0x68) = 0;
    *(s16 *)(obj + 0x6a) = 0;
    obj[0x6d] = 1;
    obj[0x72] = 0;
    *(s32 *)(obj + 0x88) = 0;

}

extern void func_0212a9f4(void);
extern void func_0212a9f8(void);

extern u8 data_0215665c[60];
extern void *func_02127dec(void *, s32);
extern void *func_02127a9c(void *, void *, s32);
extern void *func_02127ad0(void *, void *, s32);
extern void func_02127e58(void *);
extern void func_0212c3b0(void *);
extern void func_021277f4();
extern void func_02126c20(void *);
extern void func_02127600(void *);
extern u8 data_021565f0[52];
extern u8 data_02156624[56];
extern void (*data_02173428[])(void *);
extern void func_02127e74(void *);

extern void func_02127600(void *);
extern double func_0201e690(double);
extern double func_0201e518(double);
extern double func_0201dea0(double);
extern double func_0201e69c(double);
extern double func_0201e6b4(double);
extern double func_0201e6c0(double, double);

#pragma push
#pragma optimization_level 4

#pragma pop

extern void func_0212789c();
extern void func_02126c20(void *);
extern u8 data_021565f0[52];
extern u8 data_02156624[56];

extern void func_02139bbc(void *);
extern void func_021278d8();
extern void func_02127988();
extern void func_02127904(void *, u32, s32);
extern void func_021279b4(void *, u32, s32);
extern void func_0212824c(void *);

extern void func_0212879c(void *);
extern void func_021287d0(void *);

extern s32 func_021282cc(void *);
extern void func_021284bc(void *, s32);

extern s32 func_02128530(void *);

extern void func_0212869c(void *);

extern u8 data_02145040[];
extern u8 data_02156698[48];
extern void func_0212bda8(void *);
extern void func_02132bf8(void *, s32, void *);
extern void func_02128880();

extern void *func_02013858(void *, const void *, s32);

extern void func_02127828(void *, void *, s32, s32);
extern void func_021278c0(void *, void *);

#pragma push
#pragma optimization_level 4

void func_02127828(void *arg0, void *arg1, s32 arg2, s32 arg3)
{
  u8 *new_var;
  u8 *new_var2;
  if ((arg0 == NULL) || (arg1 == NULL))
  {
    func_0212bda8(data_02156698);
    return;
  }
  func_0212824c(arg0);
  func_02132bf8(*((void **) (((u8 *) arg0) + 0xac)), 0x100, arg1);
  new_var = (u8 *) arg0;
  *((void **) (new_var + 0xb0)) = *((void **) (new_var + 0xac));
  *((s32 *) (new_var + 0xb4)) = 0;
  *((s32 *) (((u8 *) arg0) + 0xb8)) = arg2;
  new_var2 = ((u8 *) arg0) + 0xbc;
  *((s32 *) new_var2) = arg3;
  *(((u8 *) arg0) + 2) = 0;
  *(((u8 *) arg0) + 0xa8) = (*(((u8 *) arg0) + 1) = 1);
  *(((u8 *) arg0) + 1) = 1;
  func_02128880(arg0);
}
#pragma pop
void func_0212789c(void *arg0, void *arg1) {
    func_0212a9f4();
    func_021278c0(arg0, arg1);
    func_0212a9f8();
}

extern void func_02127904(void *, u32, s32);
extern void func_021279b4(void *, u32, s32);
extern s32 func_02136b08(u32, s32);
extern void func_0212a9e8(void);
extern void func_02128030();
extern u8 data_021566c8[44];
extern u8 data_021566f4[44];
void func_021278c0(void *arg0, void *arg1) {
    func_02127828(arg0, arg1, 0, 0xfffff);
}

void func_021278d8(arg0, arg1, arg2)
void *arg0;
u32 arg1, arg2;
{
    func_0212a9f4();
    func_02127904(arg0, arg1, arg2);
    func_0212a9f8();
}

void func_02127904(void *arg0, u32 arg1, s32 arg2) {
    s32 ret;
    if (arg0 == NULL || arg1 == 0 || arg2 < 0) {
        func_0212bda8(data_021566c8);
        return;
    }
    func_0212824c(arg0);
    func_0212a9dc();
    ret = func_02136b08(arg1, arg2);
    if (ret == 0) {
        func_0212a9e8();
        func_0212bda8(data_021566f4);
        return;
    }
    *(u8 *)((u8 *)arg0 + 2) = 2;
    func_02128030(arg0, ret);
    func_02128880(arg0, 0);
    func_0212a9e8();
}

void func_02127988(arg0, arg1, arg2)
void *arg0;
u32 arg1, arg2;
{
    func_0212a9f4();
    func_021279b4(arg0, arg1, arg2);
    func_0212a9f8();
}

extern u8 data_02156720[], data_0215674c[];
void func_021279b4(void *arg0,u32 arg1,s32 arg2) {
s32 v, count,off,ret;
if(arg0==0 || arg1==0 || arg2<0){func_0212bda8(data_02156720);return;}
func_0212824c(arg0);
v=*(s32 *)(arg1+4);
count=((v>>24)&255)|((v>>8)&0xff00)|((v<<8)&0xff0000)|(v<<24);
if(arg2>=count)return;if(arg2<0)return;
func_0212a9dc();
v=*(s32 *)(arg1+arg2*8+8);
off=((v>>24)&255)|((v>>8)&0xff00)|((v<<8)&0xff0000)|(v<<24);
ret=func_02136b08(arg1+off,0x40000000);
if(ret==0){func_0212a9e8();func_0212bda8(data_0215674c);return;}
*((u8 *)arg0+2)=2;func_02128030(arg0,ret);func_02128880(arg0,0);func_0212a9e8();
}

void *func_02127a9c(void *arg0, void *arg1, s32 arg2) {
    void *ret;
    func_0212a9f4();
    ret = func_02127ad0(arg0, arg1, arg2);
    func_0212a9f8();
    return ret;
}

extern u8 data_02156780[40];
extern u8 data_02173ad4[784];
extern u8 data_021567a8[44];
extern u8 data_021567d4[48];
extern void func_02013878(void *, s32, s32);
extern void *func_0213737c(void *, s32, s32);
extern void *func_0212d9cc(void *, s32);
extern void *func_0212c660(void *, s32, void *);
extern void *func_0212eaec(void *, s32, void *);
extern void *func_0212e5e4(void *);
extern void func_0212e5f4(void *, void *);
extern void func_021288a4(void *);
extern void func_02128578(void *, s32);
#pragma push
#pragma optimization_level 3
#pragma opt_schedule off
extern f32 func_0201f884(s32);
extern f32 func_020201f4(f32, f32);
extern s32 func_0201ff0c(f32);
#pragma push
#pragma opt_lifetimes off
void *func_02127ad0(void *arg0, void *arg1, s32 arg2) {
    u8 *obj;
    s32 i;
    s32 j;
    s32 k;
    s16 zero;
    s32 n = (s32)arg0;
    u32 aligned = ((u32)arg1 + 0x3f) & ~0x3f;
    s32 size = arg2 - (aligned - (u32)arg1);
    s32 ch_size;
    if (n < 0 || arg1 == NULL || arg2 < 0) {
        func_0212bda8(data_02156780);
        return NULL;
    }
    for (i = 0; i < 4; i++) {
        if (((s8 *)data_02173ad4)[i * 0xc4] == 0) break;
    }
    if (i == 4) {
        func_0212bda8(data_021567a8);
        return NULL;
    }
    obj = &data_02173ad4[i * 0xc4];
    j = 0;
    func_02013878(obj, j, 0xc4);
    obj[3] = n;
    ch_size = n * 0x1460;
    *(u32 *)(obj + 0x20) = aligned + (ch_size << 1);
    *(s32 *)(obj + 0x24) = ((size - (ch_size << 1) - 0x124) / 0x800) * 0x800;
    if (*(s32 *)(obj + 0x24) < 0) {
        func_0212bda8(data_021567d4);
        return NULL;
    }
    *(s32 *)(obj + 0x28) = 0x24;
    *(u32 *)(obj + 0xac) = *(u32 *)(obj + 0x20) + (*(s32 *)(obj + 0x24) + 0x24);
    *(u32 *)(obj + 0x2c) = aligned;
    *(s32 *)(obj + 0x30) = 0x800;
    *(s32 *)(obj + 0x34) = 0x860;
    *(s32 *)(obj + 0x14) = 0;
    *(void **)(obj + 0x10) = func_0213737c(*(void **)(obj + 0x20), *(s32 *)(obj + 0x24), *(s32 *)(obj + 0x28));
    if (*(void **)(obj + 0x10) == NULL) {
        func_02127e74(obj);
        return NULL;
    }
    *(void **)(obj + 8) = func_0212d9cc(*(void **)(obj + 0x10), 0);
    if (*(void **)(obj + 8) == NULL) {
        func_02127e74(obj);
        return NULL;
    }
    for (; j < n; j++) {
        void *tmp = func_0213737c(
            (u8 *)(*(u32 *)(obj + 0x2c) + *(s32 *)(obj + 0x34) * j * 2),
            *(s32 *)(obj + 0x30) * 2,
            (*(s32 *)(obj + 0x34) - *(s32 *)(obj + 0x30)) * 2
        );
        *(void **)((obj + j * 4) + 0x18) = tmp;
        if (tmp == NULL) {
            func_02127e74(obj);
            return NULL;
        }
    }
    *(void **)(obj + 4) = func_0212c660(*(void **)(obj + 0x10), n, obj + 0x18);
    if (*(void **)(obj + 4) == NULL) {
        func_02127e74(obj);
        return NULL;
    }
    *(void **)(obj + 0xc) = func_0212eaec(obj + 0x18, n, (u8 *)(aligned + n * 0x10c0));
    if (*(void **)(obj + 0xc) == NULL) {
        func_02127e74(obj);
        return NULL;
    }
    *(void **)(obj + 0x94) = func_0212e5e4(*(void **)(obj + 0x10));
    if (*(void **)(obj + 0x94) == NULL) {
        func_02127e74(obj);
        return NULL;
    }
    func_0212e5f4(*(void **)(obj + 0x94), *(void **)(obj + 8));
    func_0212a9dc();
    *(u32 *)(obj + 0x38) = ((u32 *)data_02173428)[5];
    *(s16 *)(obj + 0x3c) = *(s32 *)(obj + 0x24) / 0x800;
    *(s16 *)(obj + 0x3e) = (s16)func_0201ff0c(func_020201f4(0.85f, func_0201f884(*(volatile s16 *)(obj + 0x3c))));
    *(s16 *)(obj + 0x40) = 0;
    for (k = 0; k < n; k++) {
        *(s16 *)(obj + 0x42 + k * 2) = -128;
    }
    zero = (s16)(k - n);
    *(s16 *)(obj + 0x46) = zero;
    obj[0x6c] = 1;
    *(s32 *)(obj + 0x54) = zero;
    *(s32 *)(obj + 0x58) = zero;
    *(s32 *)(obj + 0x5c) = zero;
    *(s16 *)(obj + 0x60) = zero;
    *(s32 *)(obj + 0x64) = zero;
    *(s16 *)(obj + 0x68) = zero;
    *(s16 *)(obj + 0x6a) = zero;
    obj[0x6d] = 1;
    obj[0x72] = zero;
    *(s32 *)(obj + 0x88) = zero;
    func_021288a4(obj);
    func_02128578(obj, 1);
    obj[0] = 1;
    func_0212a9e8();
    return obj;
}
#pragma pop
extern void *func_02127e18(void *, s32);
extern void *func_02127ad0(void *, void *, s32);
extern void (*data_02173428[])(void *);
void *func_02127dec(void *arg0, s32 arg1) {
    void *ret;
    func_0212a9f4();
    ret = func_02127e18(arg0, arg1);
    func_0212a9f8();
    return ret;
}

void *func_02127e18(void *arg0, s32 arg1) {
    void *ret = func_02127ad0((void *)1, arg0, arg1);
    if (ret == NULL) {
        return NULL;
    }
    return ret;
}

void func_02127e38(void *arg0) {
    if (data_02173428[3] != NULL) {
        data_02173428[3](arg0);
    }
}

extern void func_0212a9f4(void);
extern void func_02127e74(void *);
extern void func_0212a9f8(void);
void func_02127e58(void *arg0) {
    func_0212a9f4();
    func_02127e74(arg0);
    func_0212a9f8();
}

