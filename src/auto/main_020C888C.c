/* 52 functions from 0x020C83F4 to 0x020C93F4 (main), found by ds-decomp. */
#include "common.h"
typedef struct Row_020c9000 { u16 id; s16 dir; u16 mask; } Row_020c9000;
typedef struct Table_020c9000 { u16 v[6]; } Table_020c9000;
extern const Table_020c9000 data_0214460c;
extern u16 data_021626a6;
s32 func_020c70c0(void *, u16);
void func_020c9404(u8 *);
s32 func_020c6fe4(void *);
void func_020c96b4(u8 *, void *);
u16 func_020c9744(u8 *, void *);
void func_020c7090(void *, s32);
void func_020c9348(u8 *, s32);
typedef struct { s16 data[24]; } Unk_020c8c08;
extern const Unk_020c8c08 data_02144618;
static inline s32 contains_020c8650(s32 x, s32 y, s32 right, s32 bottom, s32 tx, s32 ty) { if(tx>=x && tx<=right && ty>=y && ty<=bottom) return 1; return 0; }
extern const u16 data_02144600[6];

extern void func_020c6f14(void);
extern void func_0210c5dc(void *);
extern void func_020c8dc0(void *, s32, s32);
extern void func_020a9610(void *, s32, s32, void *, s32, s32);
extern void func_020a98ac(void *);
extern void func_020a98f4(void *);
extern void func_0203bc34(s32, void *, s32, s32, s32, s32);
extern void func_020a98a0(void *);
extern void *data_02155c3c;
extern void *func_0210c594(s32, void *);
extern void func_020a9830(void *, void *, s32, s32, s32, s32);
extern s32 func_020c73c0(void *);
extern void func_020c9b64(void *);
extern u32 func_020c9c34(void *);
extern void *func_020c9c10(void *, u16);
extern void func_020c7f6c(void *, s32, s32);
extern void func_020c8008(void *, u8);
extern void func_020c9bb8(void *);
extern void func_020c9000(u8 *);
extern void func_020c8f20(u8 *);
extern void func_020c80ac(u8 *, s32, s32);
extern u8 *func_020c9b24(void *, s32, s32);
extern void func_020c8b58(u8 *, u8 *);

extern void func_020c8548(u8 *, s32);
extern void func_020c8558(u8 *, s32);

extern void func_020c9940(void *);
extern void func_020a9544(void *);

extern void func_020a8810(void *);
extern void func_020a30c4(u16);

extern u16 data_021628fa[];
extern u16 data_021628f8;
extern s16 data_02162908[];
extern s32 func_020c73d8(void *);
extern void func_020c738c(void *, s32, s32);

extern void func_020c6dbc(void *);
void func_020c8794(u8 *arg0);

extern void func_020c8818(void *);

#pragma scheduling off

#pragma push
#pragma optimization_level 3
#pragma opt_lifetimes off
#pragma opt_propagation off
void func_020c888c(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *obj;
    s32 y;
    s32 x;
    u16 i;
    u32 count = func_020c9c34(*(void **)(arg0 + 0x54));
    for (i = 0; i < count; i++) {
        obj = func_020c9c10(*(void **)(arg0 + 0x54), i);
        if (obj != NULL) {
            ((void (*)(u8 *))(*(void **)(obj + 0x28)))(obj);
            x = arg1 + (*(s16 *)(obj + 0x3a) - *(s16 *)(arg0 + 0x58));
            y = arg2 + (*(s16 *)(obj + 0x3c) - *(s16 *)(arg0 + 0x5a));
            x = (x << 16) >> 16;
            y = (y << 16) >> 16;
            ((void (*)(u8 *, s32))(*(void **)(obj + 0x10)))(obj, x);
            ((void (*)(u8 *, s32))(*(void **)(obj + 0x14)))(obj, y);
        }
    }
    *(s16 *)(arg0 + 0x58) = arg1;
    *(s16 *)(arg0 + 0x5a) = arg2;
    func_020c7f6c(arg0, arg1, arg2);
}
#pragma pop
extern void func_020c888c(u8 *, s32, s32);
