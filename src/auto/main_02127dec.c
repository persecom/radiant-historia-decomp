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

#pragma optimization_level 2

extern void func_02127904(void *, u32, s32);
extern void func_021279b4(void *, u32, s32);
extern s32 func_02136b08(u32, s32);
extern void func_0212a9e8(void);
extern void func_02128030();
extern u8 data_021566c8[44];
extern u8 data_021566f4[44];

extern u8 data_02156720[], data_0215674c[];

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
#pragma optimization_level 4

extern void *func_02127e18(void *, s32);
extern void *func_02127ad0(void *, void *, s32);
extern void (*data_02173428[])(void *);

/* Create a mono stream player in the supplied work buffer between middleware hooks. */
void *func_02127dec(void *workBuffer, s32 workBufferSize) {
    void *player;
    func_0212a9f4();
    player = func_02127e18(workBuffer, workBufferSize);
    func_0212a9f8();
    return player;
}

/* Create a mono stream player using the caller's work buffer. */
void *func_02127e18(void *workBuffer, s32 workBufferSize) {
    void *player = func_02127ad0((void *)1, workBuffer, workBufferSize);
    if (player == NULL) {
        return NULL;
    }
    return player;
}

/* Notify the optional middleware callback before destroying an ADXT player. */
void func_02127e38(void *playback) {
    if (data_02173428[3] != NULL) {
        data_02173428[3](playback);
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

