/* 11 functions from 0x020EB180 to 0x020EC12C (main), found by ds-decomp. */
#include "common.h"
static inline s32 has_02118f24_data(u8 *p) { s32 r = 1; if (!*(void **)(p + 12)) r = 0; return r; }
extern s32 data_02162834[3];
void func_02117be0(void *, s32);
void *func_021176b0(void *, u16);
void func_02118eec(void *, s32);
void func_02118e94(void *, s16, s16);
void func_0211a7ec(s32, u32, u32);

extern u8 *data_02160aa4;
extern void (*data_02156154)(void *);
extern s32 data_02155c3c;
void func_0210dba0(void *);
void func_0210dbe8(void *);
void func_0210c5dc(void *);
void func_0211a700(void *);
void *func_0210c594(s32, s32);
void *func_02108844(void);
void *func_0211a810(void);
void func_0211a860(void *);
void func_02108594(void *);
extern s32 func_021086d4();
extern void *func_02117630(u8 *, u32);
extern void func_0211903c(void *, void *, void *, void *, s32, s32, s32, s32, s32, s32);
void func_020ebc94(u8 *, u32, s32);
void func_020eb3dc(void);
u32 func_02124cf8(u32, u32, u32);
void func_0210db70(void *);
void func_0210dbd0(void *);
#pragma push
#pragma opt_common_subs off
#pragma peephole on
#pragma optimization_level 4
void func_020eb180(u32 arg0, s32 arg1) {
 u32 mode = arg0;
 u8 *p;
 s32 enabled = arg1;
 u8 **state = &data_02160aa4;
 if ((*state) != 0) return;
 (*state) = func_0210c594(0x44, data_02155c3c);
 *(u32 *)((*state) + 0) = 0;
 *(u32 *)((*state) + 4) = 0;
 *(u32 *)((*state) + 8) = 0;
 *(u32 *)((*state) + 12) = 0;
 *(u32 *)((*state) + 16) = 0;
 *(u32 *)((*state) + 20) = 0;
 *(u32 *)((*state) + 0x18) = 1;
 if (mode == 0) {
 *(u32 *)((*state) + 0) = func_02124cf8(0x4000,0,0);
 *(u32 *)((*state) + 4) = (u16)*(u32 *)((*state) + 0) * 8;
 }
 if (mode <= 1) {
 *(u32 *)((*state) + 8) = func_02124cf8(0x8000,0,0);
 p = (*state);
 *(u32 *)(p + 12) = (u16)*(u32 *)(p + 8) * 8;
 }
 if (mode == 2) {
 *(u32 *)((*state) + 8) = func_02124cf8(0x20000,0,0);
 *(u32 *)((*state) + 12) = (u16)*(u32 *)((*state) + 8) * 8;
 *(u32 *)((*state) + 16) = func_02124cf8(0x4000,0,0);
 *(u32 *)((*state) + 20) = (u16)*(u32 *)((*state) + 16) * 8;
 }
 if (mode == 3) {
 *(u32 *)((*state) + 8) = func_02124cf8(0x8000,0,0);
 *(u32 *)((*state) + 12) = (u16)*(u32 *)((*state) + 8) * 8;
 }
 *(void (**)(void))((*state) + 0x1c) = func_020eb3dc;
 *(u32 *)((*state) + 0x20) = 0x3eb;
 func_0210db70((*state) + 0x1c);
 if (enabled == 1) {
 *(void (**)(void))((*state) + 0x30) = func_020eb3dc;
 *(u32 *)((*state) + 0x34) = 0x3eb;
 func_0210dbd0((*state) + 0x30);
 }
}
#pragma pop
void func_020eb344(s32 allocationMode, s32 secondaryTaskEnabled) {
    /* Release graphics allocation keys, unregister tasks and free their shared state. */
    if (allocationMode == 0) {
        data_02156154(*(void **)data_02160aa4);
    }
    data_02156154(*(void **)(data_02160aa4 + GRAPHICS_RESOURCE_SECOND_KEY));
    data_02156154(*(void **)(data_02160aa4 + GRAPHICS_RESOURCE_THIRD_KEY));
    func_0210dba0(data_02160aa4 + GRAPHICS_RESOURCE_PRIMARY_TASK);
    if (secondaryTaskEnabled == 1) {
        func_0210dbe8(data_02160aa4 + GRAPHICS_RESOURCE_SECONDARY_TASK);
    }
    if (data_02160aa4 != NULL) {
        func_0210c5dc(data_02160aa4);
        data_02160aa4 = NULL;
    }
}

void func_020eb3dc(void) {
    /* Process queued cell transfers when the graphics task is enabled. */
    void *transferEnabled = *(void **)(data_02160aa4 + GRAPHICS_RESOURCE_CELL_TRANSFER_ENABLED);
    if (transferEnabled != NULL) {
        func_0211a700(transferEnabled);
    }
}

void *func_020eb400(void) {
    /* Create an empty 2D character resource with its sprite and cell-transfer slot. */
    u8 *resource = (u8 *)func_0210c594(CHARACTER2D_RESOURCE_BYTES, data_02155c3c);
    *(u32 *)(resource + CHARACTER2D_RESOURCE_UNK18) = 1;
    *(u16 *)(resource + CHARACTER2D_RESOURCE_UNK1C) = 1;
    *(u32 *)(resource + CHARACTER2D_RESOURCE_FILE) = 0;
    *(u32 *)(resource + CHARACTER2D_RESOURCE_DATA) = 0;
    *(void **)(resource + CHARACTER2D_RESOURCE_SPRITE) = func_02108844();
    *(void **)(resource + CHARACTER2D_RESOURCE_TRANSFER) = func_0211a810();
    return resource;
}

extern void func_02005e80(char *, const char *, ...);
extern void *func_021092d8(char *);
extern char data_021518c8[], data_021518e8[], data_02151900[], data_02151918[];
extern char data_02151934[];
extern char data_02151950[];
extern char data_0215196c[];
extern char data_0215198c[];
extern char data_021519b0[];
extern char data_021519c4[];
extern char data_021519d8[];
extern char data_021519f4[];
extern char data_02151a10[];
extern char data_02151a24[];
extern char data_02151a38[];
extern char data_02151a54[];
extern char data_02151a70[];
extern char data_02151a88[];
extern char data_02151aa0[];
extern char data_02151abc[];
extern char data_02151adc[];
extern char data_02151ae8[];
extern char data_02151af4[];
extern char data_02151afc[];
extern char data_02151b04[];
extern u32 data_02160ab4;
extern s32 func_02092ab0(void *, u32);
extern u32 func_0210cd20(void *, s32);
extern void func_02108ffc(void);
extern void *func_0210a4cc(void);
extern void *func_0210a7b4(void);
extern s32 func_0210a7e4(void *, char *, s32);
extern void *func_02109b14(char *, void *);
extern void func_02009354(void *, void *);
extern void func_02009230(void *, void *);
extern void func_02117774(void *, void **);
extern void func_02118a54(void *, s32, s32, void *);
extern void *func_0210aad0(void **, char *, u32 *);
extern void *func_0210abb8(void **, char *, u32 *);
extern void *func_0210ac2c(void **, char *, u32 *);
extern void func_021093b0(void *);
extern u8 *func_02109f3c(void *);
extern void *func_020ec00c(u8 *);
#pragma optimization_level 0
