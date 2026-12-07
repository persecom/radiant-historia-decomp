/* 28 functions from 0x0211A178 to 0x0211B0E8 (main), found by ds-decomp. */
#include "common.h"
typedef union {
 u32 word[2];
 struct { u32 unused0:13; u32 format:1; u32 unused1:14; u32 flipX:1; u32 flipY:1; u32 size:2;
 u32 tile:10; u32 unused2:2; u32 palette:4; u32 unused3:16; } bits;
} SpriteOam_1a8ac;
typedef struct { s32 width,height,format,palette,transparent,mapping; } SpriteTex_1a8ac;
static inline void set_tex_1a8ac(s32 format, u32 address, s32 width, s32 height, s32 transparent) {
 *(volatile u32 *)0x40004a8 = (format<<26)|(address>>3)|0x40000000|(width<<20)|(height<<23)|(transparent<<29);
}
extern u16 data_02144d84[][4];
extern u16 data_02144d6c[][4];
extern s32 data_02144db8[8];
extern s32 data_02144dd8[][4];
extern s32 data_02144e08[][4];
extern s32 data_02144db0[2];
extern u32 data_02145ba4;
void func_02006dc4(void *, u32);
void func_02008690(u32, void *, void *, u32, s32);
void func_02008e08(void *, void *, u32);
typedef struct { s32 v[6]; } Mtx23;

extern s32 data_0216f234[4];
extern u16 data_02155eb0[];
extern u16 data_0216f2c4[][4];
static inline s32 Active0211a3ac(void) {
 if(data_0216f234[1]==0 && data_02155eb0[0]!=0xfffe) return 1;
 return 0;
}
extern s32 data_0216f3d4[];
extern s32 data_0216f3d8[];
extern s32 data_0216f244[];
extern s32 data_0216f3c4[][6];
extern s32 data_0216f6c4[][6];
void func_0211a4e0(void *, void *, void *);
extern u32 data_02144d9c[5];
extern u32 data_021701d8[4];
extern u32 data_021701cc[3];
extern u16 data_02144e48[8];

typedef struct {
    u32 a;
    u32 b;
    u32 c;
} U32x3;

extern u32 data_02155ed0[4];


extern void func_0211c5fc(void);

s32 func_02001fc0(s32);

extern void func_0211c52c(void);

extern void func_02118e68(void *);
extern void func_02118e84(void *, s32, s32);
extern s32 func_0200283c(s32);
extern s32 func_020027d4(s32, s32, s32);

/* Configure VRAM destinations and source buffers for a cell-transfer state. */
void func_0211a5fc(s32 stateIndex, s32 textureDestination, s32 mainObjDestination, s32 subObjDestination, u32 destinationBytes, u32 objSource, u32 textureSource, u32 sourceBytes) {
    u8 *state = (u8 *)data_021701cc[CELL_TRANSFER_STATES_WORD] + stateIndex * CELL_TRANSFER_STATE_SIZE;
    func_02118e68(state);
    if (textureDestination != -1) {
        func_02118e84(state, 0, textureDestination);
    }
    if (mainObjDestination != -1) {
        func_02118e84(state, 1, mainObjDestination);
    }
    if (subObjDestination != -1) {
        func_02118e84(state, 2, subObjDestination);
    }
    *(u32 *)(state + CELL_TRANSFER_DESTINATION_BYTES) = destinationBytes;
    *(u32 *)(state + CELL_TRANSFER_OBJ_SOURCE) = objSource;
    *(u32 *)(state + CELL_TRANSFER_TEXTURE_SOURCE) = textureSource;
    *(u32 *)(state + CELL_TRANSFER_SOURCE_BYTES) = sourceBytes;
}

#pragma push
#pragma opt_propagation off
/* Register the cell-transfer pool and callback, then reset every state. */
void func_0211a698(u32 states, u32 count, u32 transferCallback) {
    u32 stateIndex = 0;
    u32 *manager = data_021701cc;

    manager[CELL_TRANSFER_COUNT_WORD] = count;
    manager[CELL_TRANSFER_STATES_WORD] = states;
    manager[CELL_TRANSFER_CALLBACK_WORD] = transferCallback;
    if (count == 0) {
        return;
    }
    do {
        u8 *state = (u8 *)states + stateIndex * CELL_TRANSFER_STATE_SIZE;
        func_02118e68(state);
        *(u32 *)(state + CELL_TRANSFER_DESTINATION_BYTES) = 0;
        *(u32 *)(state + CELL_TRANSFER_OBJ_SOURCE) = 0;
        *(u32 *)(state + CELL_TRANSFER_TEXTURE_SOURCE) = 0;
        *(u32 *)(state + CELL_TRANSFER_SOURCE_BYTES) = 0;
        *(u32 *)(state + CELL_TRANSFER_ACTIVE) = 0;
        *(u32 *)(state + CELL_TRANSFER_DRAWN_MASK) = 0;
        *(u32 *)(state + CELL_TRANSFER_REQUEST_MASK) = 0;
        *(u32 *)(state + CELL_TRANSFER_SOURCE_OFFSET) = 0;
        *(u32 *)(state + CELL_TRANSFER_BYTE_SIZE) = 0;
        stateIndex++;
    } while (stateIndex < count);
}
#pragma opt_propagation off
/* Queue requested cell-animation transfers for targets drawn during this frame. */
void func_0211a700(void) {
    u32 stateIndex;
    s32 target;
    u8 *state;
    u32 sourceBase;
    u32 transferKind;
    s32 shouldTransfer;
    s32 destination;
    for (stateIndex = 0; stateIndex < data_021701cc[CELL_TRANSFER_COUNT_WORD]; stateIndex++) {
        state = (u8 *)data_021701cc[CELL_TRANSFER_STATES_WORD] + stateIndex * CELL_TRANSFER_STATE_SIZE;
        if (*(u32 *)(state + CELL_TRANSFER_ACTIVE) != 0) {
            for (target = 0; target < CELL_TRANSFER_TARGET_COUNT; target++) {
                shouldTransfer = 0;
                if ((*(u32 *)(state + CELL_TRANSFER_REQUEST_MASK) & (1 << target)) && (*(u32 *)(state + CELL_TRANSFER_DRAWN_MASK) & (1 << target))) {
                    shouldTransfer = 1;
                }
                if (shouldTransfer) {
                    transferKind = data_02144d9c[target];
                    sourceBase = target == 0 ? *(u32 *)(state + CELL_TRANSFER_TEXTURE_SOURCE) : *(u32 *)(state + CELL_TRANSFER_OBJ_SOURCE);
                    destination = func_02118e8c(state, target);
                    if (((s32 (*)(u32, s32, u32, u32))data_021701cc[CELL_TRANSFER_CALLBACK_WORD])(transferKind, destination, sourceBase + *(u32 *)(state + CELL_TRANSFER_SOURCE_OFFSET), *(u32 *)(state + CELL_TRANSFER_BYTE_SIZE)) != 0) {
                        *(u32 *)(state + CELL_TRANSFER_REQUEST_MASK) &= ~(1 << target);
                    }
                }
            }
            *(u32 *)(state + CELL_TRANSFER_DRAWN_MASK) = 0;
        }
    }
}
#pragma opt_propagation on
/* Request a source range for all VRAM targets of a cell-transfer state. */
void func_0211a7ec(s32 stateIndex, u32 sourceOffset, u32 byteSize) {
    u8 *state = func_0211a5e4(stateIndex);
    *(u32 *)(state + CELL_TRANSFER_REQUEST_MASK) = -1;
    *(u32 *)(state + CELL_TRANSFER_SOURCE_OFFSET) = sourceOffset;
    *(u32 *)(state + CELL_TRANSFER_BYTE_SIZE) = byteSize;
}

/* Reserve the first inactive cell-transfer state, or return -1 when the pool is full. */
s32 func_0211a810(void) {
    u32 stateIndex = 0;
    u32 stateCount = data_021701cc[CELL_TRANSFER_COUNT_WORD];

    for (; stateIndex < stateCount; stateIndex++) {
        u8 *state = (u8 *)data_021701cc[CELL_TRANSFER_STATES_WORD] + stateIndex * CELL_TRANSFER_STATE_SIZE;
        if (*(u32 *)(state + CELL_TRANSFER_ACTIVE) != 1) {
            *(u32 *)(state + CELL_TRANSFER_ACTIVE) = 1;
            return stateIndex;
        }
    }
    return -1;
}

void func_0211a860(u32 stateIndex) {
    /* Clear a cell-transfer state and invalidate all three VRAM destinations. */
    u8 *state = (u8 *)data_021701cc[CELL_TRANSFER_STATES_WORD] + stateIndex * CELL_TRANSFER_STATE_SIZE;
    func_02118e68(state);
    *(u32 *)(state + CELL_TRANSFER_DESTINATION_BYTES) = 0;
    *(u32 *)(state + CELL_TRANSFER_OBJ_SOURCE) = 0;
    *(u32 *)(state + CELL_TRANSFER_TEXTURE_SOURCE) = 0;
    *(u32 *)(state + CELL_TRANSFER_SOURCE_BYTES) = 0;
    *(u32 *)(state + CELL_TRANSFER_ACTIVE) = 0;
    *(u32 *)(state + CELL_TRANSFER_DRAWN_MASK) = 0;
    *(u32 *)(state + CELL_TRANSFER_REQUEST_MASK) = 0;
    *(u32 *)(state + CELL_TRANSFER_SOURCE_OFFSET) = 0;
    *(u32 *)(state + CELL_TRANSFER_BYTE_SIZE) = 0;
}

#pragma push
#pragma opt_loop_invariants off
#pragma opt_propagation off
