/* 13 functions from 0x0211DDAC to 0x0211EA84 (main), found by ds-decomp. */
#include "common.h"
#include "sbc_render.h"
typedef struct {u32 x,y;} Pair_0211e3ec;
extern u8 data_02170464[];
extern const u32 data_02144f08[];
extern u8 data_021701fc[];
extern void *data_02170460;

extern void func_02008e24(u32, void *, u32);
extern void func_02008e68(void *, u32, u32);
extern u32 data_02155f54[];
extern u32 data_02155f48[];
extern u32 data_02155f60[];
extern void func_0211de7c(void *, void *);

extern void (*data_02156070[])(void *, u32);
extern void (*data_02155f80[])(void *);
extern void (*data_02155f90[])(void *);

extern void func_021205ec(u32, void *, u32);

#pragma push
#pragma opt_lifetimes off

#pragma push
#pragma optimization_level 2

#pragma pop

/* Dispatch the SBC material command unless the current material can be reused. */
void func_0211e860(u8 *state, u32 command) {
    u32 flags = *(u32 *)(state + 8);
    u8 *commandBytes;
    u8 materialIndex;
    u8 *materialTable;
    u8 *material;
    if (flags & SBC_SKIP_NODE) goto advance;
    commandBytes = *(u8 **)state;
    materialIndex = commandBytes[1];
    if (flags & SBC_STATE_VISIBLE) goto parse;
    if (!(flags & SBC_STATE_MATERIAL_VALID)) goto parse;
    if (materialIndex == state[SBC_CURRENT_MATERIAL_ID]) goto advance;
parse:
    materialTable = *(u8 **)(state + SBC_MATERIAL_TABLE);
    if (materialTable != NULL) {
        u8 *dictionary = materialTable + 4;
        u32 *entry;
        if (dictionary != NULL && materialIndex < materialTable[5]) {
            u16 entryOffset = *(u16 *)(materialTable + 10);
            u16 entrySize = *(u16 *)(dictionary + entryOffset);
            entry = (u32 *)(dictionary + entryOffset + 4 + entrySize * materialIndex);
        } else entry = NULL;
        if (entry != NULL) {
            material = materialTable + *entry;
            goto got_material;
        }
    }
    material = NULL;
got_material:
    ((void (*)(void *, u32, void *, u32))data_02155f80[*(u16 *)material])(state, command, material, materialIndex);
advance:
    *(u8 **)state += 2;
}

extern void func_02120534(void *, u32);
/* Submit a shape's display list with the configured SBC callback stages. */
void func_0211e910(u8 *state, u32 unused, u8 *shape) {
    u32 timing = *(void **)(state + SBC_SHAPE_CALLBACK) != NULL ? state[SBC_SHAPE_CALLBACK_TIMING] : 0;
    u32 handled;
    (void)unused;
    if (timing == SBC_CALLBACK_BEFORE) {
        *(u32 *)(state + 8) &= ~SBC_STATE_CALLBACK_HANDLED;
        (*(void (**)(void *))(state + SBC_SHAPE_CALLBACK))(state);
        timing = *(void **)(state + SBC_SHAPE_CALLBACK) != NULL ? state[SBC_SHAPE_CALLBACK_TIMING] : 0;
        handled = *(u32 *)(state + 8) & SBC_STATE_CALLBACK_HANDLED;
    } else {
        handled = 0;
    }
    if (!handled) {
        if (!(*(u32 *)(state + 8) & SBC_SUPPRESS_GEOMETRY)) {
            func_02120534(shape + *(u32 *)(shape + SBC_SHAPE_DISPLAY_LIST_OFFSET), *(u32 *)(shape + SBC_SHAPE_DISPLAY_LIST_SIZE));
        }
    }
    if (timing == SBC_CALLBACK_MIDDLE) {
        *(u32 *)(state + 8) &= ~SBC_STATE_CALLBACK_HANDLED;
        (*(void (**)(void *))(state + SBC_SHAPE_CALLBACK))(state);
        timing = *(void **)(state + SBC_SHAPE_CALLBACK) != NULL ? state[SBC_SHAPE_CALLBACK_TIMING] : 0;
    }
    if (timing == SBC_CALLBACK_AFTER) {
        *(u32 *)(state + 8) &= ~SBC_STATE_CALLBACK_HANDLED;
        (*(void (**)(void *))(state + SBC_SHAPE_CALLBACK))(state);
    }
}

/* Dispatch the indexed SBC shape when the current node is visible. */
void func_0211e9e4(u8 *state, u32 command) {
    u32 flags = *(u32 *)(state + 8);
    if (!(flags & SBC_SKIP_NODE) && (flags & SBC_STATE_VISIBLE) && !(flags & SBC_STATE_SKIP_SHAPE)) {
        u8 *commandBytes = *(u8 **)state;
        u8 shapeIndex = commandBytes[1];
        u8 *dictionary = *(u8 **)(state + SBC_SHAPE_TABLE);
        u8 *shape;
        if (dictionary != NULL) {
            u32 *entry;
            if (dictionary != NULL && shapeIndex < *(u8 *)(dictionary + 1)) {
                u16 entryOffset = *(u16 *)(dictionary + 6);
                u16 entrySize = *(u16 *)(dictionary + entryOffset);
                entry = (u32 *)(dictionary + entryOffset + 4 + entrySize * shapeIndex);
            } else {
                entry = NULL;
            }
            if (entry != NULL) {
                shape = dictionary + *entry;
                goto got_shape;
            }
        }
        shape = NULL;
got_shape:
        ((void (*)(u8 *, u32, u8 *, u8))data_02155f90[*(u16 *)shape])(state, command, shape, shapeIndex);
    }
    *(u8 **)state += 2;
}

