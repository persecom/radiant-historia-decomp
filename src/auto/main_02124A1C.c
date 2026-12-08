/* 45 functions from 0x021241A4 to 0x021251A0 (main), found by ds-decomp. */
#include "common.h"

typedef struct { u32 f[6]; } Row24;
extern Row24 data_0215617c[];
extern u32 data_02156160[];
extern u16 data_02173170;
extern u32 data_02156150;
extern u32 data_02156154;
extern void func_021205ec(u32, void *, s32);
extern void (*data_02156130[8])(s32 *, u8 *);
extern void (*data_02156110[8])(s32 *, u8 *);

extern void func_02003c78(void);
extern void func_02002058(s32, s32);
extern s32 func_02001ff4(void);
extern void func_02124c78(void);
extern u32 func_02124cf8();
extern Row24 data_02156194, data_021561ac;
extern Row24 *data_02156168[];

extern int func_02124e60(void);

#pragma push
#pragma opt_strength_reduction off

#pragma pop

#pragma scheduling off

#pragma scheduling on

#pragma push
#pragma scheduling off

#pragma push
#pragma optimization_level 1

#pragma optimization_level 4
#pragma opt_propagation off

#pragma opt_propagation off

#pragma opt_propagation on

typedef struct {
    u32 flags;
    u8 _pad04[0x14];
    u32 f18;
    u32 f1c;
    u16 f20;
    u16 f22;
    u32 f24;
    u32 f28;
    u8 _pad2c[4];
    s32 scaleS;
    s32 scaleT;
} TexState_02124a1c;
#pragma opt_propagation off
void func_02124a1c(u8 *arg0) {
    s32 data[19];
    register s32 zero = 0;
    register s32 one;
    register u32 two=2, three=3;
    u32 idx;
    s32 scale;
    if (*(u32 *)arg0 & 8) {
        data[0] = 0x101610;
    } else {
        data[0] = 0x101810;
    }
    one = 0x1000;
    if (*(u32 *)arg0 & 1) {
        *(u32 *)(arg0 + 0x1c) = one;
        *(u32 *)(arg0 + 0x18) = one;
    }
    if (*(u32 *)arg0 & 2) {
        *(u16 *)(arg0 + 0x20) = 0;
    }
    data[17] = one;
    if (*(u32 *)arg0 & 2) {
        *(u16 *)(arg0 + 0x22) = 0x1000;
    }
    if (*(u32 *)arg0 & 4) {
        *(u32 *)(arg0 + 0x28) = 0;
        *(u32 *)(arg0 + 0x24) = 0;
    }
    idx = *(u32 *)arg0 & 7;
    data[16] = zero;
    data[13] = zero;
    data[12] = zero;
    data[11] = zero;
    data[10] = zero;
    data[9] = zero;
    data[8] = zero;
    data[5] = zero;
    data[4] = zero;
    data[1] = three;
    data[18] = two;
    ((void (*)(s32 *, u8 *))data_02156130[idx])(&data[2], arg0);
    scale = *(s32 *)(arg0 + 0x30);
    if (scale != 0x1000) {
        data[2] = (s32)(((s64)scale * data[2]) >> 12);
        data[3] = (s32)(((s64)scale * data[3]) >> 12);
        data[14] = (s32)(((s64)scale * data[14]) >> 12);
    }
    scale = *(s32 *)(arg0 + 0x34);
    if (scale != 0x1000) {
        data[6] = (s32)(((s64)scale * data[6]) >> 12);
        data[7] = (s32)(((s64)scale * data[7]) >> 12);
        data[15] = (s32)(((s64)scale * data[15]) >> 12);
    }
    func_021205ec(data[0], (s32 *)((u8 *)data + 4), 0x12);
}
#pragma opt_propagation on
s32 func_02124b90(void) {
    return 0;
}

s32 func_02124b98(void) {
    return -1;
}

s32 func_02124ba0(void) {
    return 0;
}

s32 func_02124ba8(void) {
    return -1;
}

extern u32 data_02173174[];
extern u32 (*data_02156158)(u32, s32, s32);
extern s32 (*data_0215615c)(void);
extern void func_02125038(void);
extern u32 func_02124ef8(u32, s32, s32);
extern s32 func_02125014(void);
/* Set the five texture VRAM regions in allocation priority order. */
void func_02124bb0(s32 firstRegion, s32 secondRegion, s32 thirdRegion, s32 fourthRegion, s32 fifthRegion) {
    data_02156160[TEXTURE_VRAM_PRIORITY_FIRST] = (u32)&data_0215617c[firstRegion];
    data_02156160[TEXTURE_VRAM_PRIORITY_SECOND] = (u32)&data_0215617c[secondRegion];
    data_02156160[TEXTURE_VRAM_PRIORITY_THIRD] = (u32)&data_0215617c[thirdRegion];
    data_02156160[TEXTURE_VRAM_PRIORITY_FOURTH] = (u32)&data_0215617c[fourthRegion];
    data_02156160[TEXTURE_VRAM_PRIORITY_FIFTH] = (u32)&data_0215617c[fifthRegion];
}

/* Initialize texture VRAM region priority for the slot count and optionally install allocator callbacks. */
void func_02124bf8(u32 slotCount, s32 installCallbacks) {
    if (slotCount <= 2) {
        func_02124bb0(4, 3, 2, 0, 1);
    } else {
        func_02124bb0(4, 3, 0, 2, 1);
    }
    data_02173170 = slotCount;
    func_02124c78();
    if (installCallbacks != 0) {
        data_02156150 = (u32)func_02124cf8;
        data_02156154 = (u32)func_02124e60;
    }
}

/* Reset texture VRAM allocation edges and enable regions for the configured slot count. */
void func_02124c78(void) {
    s32 enabledRegionCount = (data_02173170 > 1) ? data_02173170 + 1 : data_02173170;
    s32 regionIndex;
    for (regionIndex = 0; regionIndex < TEXTURE_VRAM_REGION_COUNT; regionIndex++) {
        if (regionIndex < enabledRegionCount) {
            data_0215617c[regionIndex].f[TEXTURE_VRAM_REGION_ENABLED] = 1;
        } else {
            data_0215617c[regionIndex].f[TEXTURE_VRAM_REGION_ENABLED] = 0;
        }
        if (data_0215617c[regionIndex].f[TEXTURE_VRAM_REGION_HALF_SIZE] != 0) {
            data_0215617c[regionIndex].f[TEXTURE_VRAM_LOW_EDGE] = 0;
            data_0215617c[regionIndex].f[TEXTURE_VRAM_HIGH_EDGE] = TEXTURE_VRAM_HALF_REGION_SIZE;
        } else {
            data_0215617c[regionIndex].f[TEXTURE_VRAM_LOW_EDGE] = 0;
            data_0215617c[regionIndex].f[TEXTURE_VRAM_HIGH_EDGE] = TEXTURE_VRAM_FULL_REGION_SIZE;
        }
    }
}

#pragma opt_strength_reduction off
