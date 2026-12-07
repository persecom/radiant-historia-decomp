/* 12 functions from 0x020EFC58 to 0x020F0AEC (main), found by ds-decomp. */
#include "common.h"

extern u8 *data_02160af0;
extern u32 data_02155c3c;
extern void func_021167f0(void *, void *);
extern u8 *func_0210c594(s32, u32);
extern void func_021167ac(void *, s32);
extern void func_0210d9e4(void *);
extern void func_0210dae0(void *);
extern void func_0210db40(void *);
extern void func_020f0a58(void);
extern void func_020f0aec(void);
extern void func_020f0fd0(void);

typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Unk_Vec3_020f07b0;
typedef struct {
    u8 pad[0x1a4];
    u16 flags;
} Unk_020f0154;
static inline void FileCheck_020f0154(void) {}
static inline void SetScale_020f0154(u8 *mgr, s32 scale) { *(s32 *)(mgr + 0x78) = scale; *(s32 *)(mgr + 0x7c) = scale; *(s32 *)(mgr + 0x80) = scale; }
typedef struct { u16 pad:3; u16 bit3:1; u16 bit4:1; u16 bit5:1; u16 bit6:1; u16 rest:9; } Flags_020f0154;
extern u8 data_02162618[];
extern void linked_list_remove(void *, void *);
extern void func_0210b4cc(void *);
extern void func_0210c5dc(void *);
extern void func_0210b860(void **);

extern u8 *data_02160aec;
/* Update a terrain cell's type and edge variant from its neighboring terrain types. */
void func_020efc58(u8 *cell, s32 cellX, s32 cellY) {
    u8 cellType = cell[FIELD_CELL_TYPE];
    if (cellType == FIELD_CELL_NONE || cellType == 0) {
        cell[FIELD_CELL_TYPE] = FIELD_CELL_NONE;
    } else if ((s32)cellType + 0x40 > 0x45 && (s32)cellType + 0x40 != 0x48 && (s32)cellType + 0x40 != 0x49 && (s32)cellType + 0x40 != 0x4a) {
        s32 neighborTypes[8];
        s32 neighborIndex;
        s32 dx, dy;
        s32 neighborBit = 0;
        u32 neighborMask = 0;
        for (neighborIndex = 0; neighborIndex < 8; neighborIndex++) {
            neighborTypes[neighborIndex] = 0;
        }
        for (dy = -1; dy < 2; dy++) {
            for (dx = -1; dx < 2; dx++) {
                if (dx != 0 || dy != 0) {
                    s32 cellIndex = (cellX + dx) + *(s16 *)(data_02160aec + FIELD_TERRAIN_ROW_STRIDE) * (cellY + dy);
                    if (cellIndex >= 0 && cellIndex < FIELD_TERRAIN_CELL_CAPACITY) {
                        u8 neighborType = *(u8 *)(data_02160aec + cellIndex * FIELD_TERRAIN_CELL_SIZE + FIELD_TERRAIN_CELLS);
                        if ((s32)neighborType + 0x40 >= 0x42 && (s32)neighborType + 0x40 <= 0x45) {
                            neighborMask |= 1 << neighborBit;
                            neighborTypes[neighborBit] = neighborType;
                        }
                    }
                }
                neighborBit++;
            }
        }
        if (((neighborMask & FIELD_NEIGHBOR_SOUTH) && (neighborMask & FIELD_NEIGHBOR_EAST)) ||
            ((neighborMask & FIELD_NEIGHBOR_SOUTH) && (neighborMask & FIELD_NEIGHBOR_WEST)) ||
            ((neighborMask & FIELD_NEIGHBOR_NORTH) && (neighborMask & FIELD_NEIGHBOR_EAST)) ||
            ((neighborMask & FIELD_NEIGHBOR_NORTH) && (neighborMask & FIELD_NEIGHBOR_WEST))) {
            s32 repeatedType = 0;
            s32 firstType = 0;
            for (neighborIndex = 0; neighborIndex < 8; neighborIndex++) {
                if (neighborTypes[neighborIndex] != 0) {
                    if (firstType != 0) {
                        if (firstType == neighborTypes[neighborIndex]) {
                            repeatedType = 1;
                        }
                    } else {
                        firstType = neighborTypes[neighborIndex];
                    }
                }
            }
            if (repeatedType != 0) {
                cell[FIELD_CELL_TYPE] = 0x1a;
            }
        }
    }

    if (cell[FIELD_CELL_TYPE] == FIELD_CELL_NONE || cell[FIELD_CELL_TYPE] < 6) {
        cell[FIELD_CELL_EDGE_VARIANT] = FIELD_CELL_NONE;
        return;
    }

    {
        u8 *terrain = data_02160aec;
        s32 neighborY;
        s32 neighborBit = 0;
        u32 neighborMask = 0;
        s32 dy, dx;
        for (dy = -1; dy < 2; dy++) {
            neighborY = cellY + dy;
            for (dx = -1; dx < 2; dx++) {
                if (dx != 0 || dy != 0) {
                    s32 cellIndex = (cellX + dx) + *(s16 *)(terrain + FIELD_TERRAIN_ROW_STRIDE) * neighborY;
                    if (cellIndex >= 0 && cellIndex < FIELD_TERRAIN_CELL_CAPACITY) {
                        u8 neighborType = *(u8 *)(terrain + cellIndex * FIELD_TERRAIN_CELL_SIZE + FIELD_TERRAIN_CELLS);
                        if (neighborType > 1 && neighborType < 6) {
                            neighborMask |= 1 << neighborBit;
                        }
                    }
                }
                neighborBit++;
            }
        }
        if ((neighborMask & FIELD_NEIGHBOR_SOUTH) && (neighborMask & FIELD_NEIGHBOR_EAST)) {
            cell[FIELD_CELL_EDGE_VARIANT] = 1;
            return;
        }
        if ((neighborMask & FIELD_NEIGHBOR_SOUTH) && (neighborMask & FIELD_NEIGHBOR_WEST)) {
            cell[FIELD_CELL_EDGE_VARIANT] = 2;
            return;
        }
        if ((neighborMask & FIELD_NEIGHBOR_NORTH) && (neighborMask & FIELD_NEIGHBOR_EAST)) {
            cell[FIELD_CELL_EDGE_VARIANT] = 3;
            return;
        }
        if ((neighborMask & FIELD_NEIGHBOR_NORTH) && (neighborMask & FIELD_NEIGHBOR_WEST)) {
            cell[FIELD_CELL_EDGE_VARIANT] = 4;
            return;
        }
        if (neighborMask & FIELD_NEIGHBOR_NORTH) {
            cell[FIELD_CELL_EDGE_VARIANT] = 5;
            return;
        }
        if (neighborMask & FIELD_NEIGHBOR_SOUTH) {
            cell[FIELD_CELL_EDGE_VARIANT] = 6;
            return;
        }
        if (neighborMask & FIELD_NEIGHBOR_EAST) {
            cell[FIELD_CELL_EDGE_VARIANT] = 7;
            return;
        }
        if (neighborMask & FIELD_NEIGHBOR_WEST) {
            cell[FIELD_CELL_EDGE_VARIANT] = 8;
        } else {
            cell[FIELD_CELL_EDGE_VARIANT] = FIELD_CELL_NONE;
        }
    }
}

void func_020eff58(void) {
}

/* Allocate the model manager and register its update and model-render callbacks. */
void func_020eff5c(s32 registerAlternateDrawPass) {
    s32 updatePriority = 0x3f3;
    if (data_02160af0 != NULL) {
        return;
    }
    data_02160af0 = func_0210c594(0x80, data_02155c3c);
    func_021167ac(data_02160af0 + 0x64, 0x48);
    func_021167ac(data_02160af0 + 0x70, 0x50);
    *(void (**)(void))(data_02160af0 + 0x0) = func_020f0a58;
    *(s32 *)(data_02160af0 + 0x4) = updatePriority;
    func_0210d9e4(data_02160af0);
    *(void (**)(void))(data_02160af0 + 0x14) = func_020f0aec;
    *(s32 *)(data_02160af0 + 0x18) = updatePriority - 9;
    func_0210dae0(data_02160af0 + 0x14);
    if (registerAlternateDrawPass == 1) {
        *(void (**)(void))(data_02160af0 + 0x28) = func_020f0aec;
        *(s32 *)(data_02160af0 + 0x2c) = updatePriority - 9;
        func_0210db40(data_02160af0 + 0x28);
    }
    *(void (**)(void))(data_02160af0 + 0x3c) = func_020f0fd0;
    *(s32 *)(data_02160af0 + 0x40) = 0x3ea;
    func_0210dae0(data_02160af0 + 0x3c);
    if (registerAlternateDrawPass == 1) {
        *(void (**)(void))(data_02160af0 + 0x50) = func_020f0fd0;
        *(s32 *)(data_02160af0 + 0x54) = 0x3ea;
        func_0210db40(data_02160af0 + 0x50);
    }
    *(u8 *)(data_02160af0 + 0x7c) = 0;
    *(u8 *)(data_02160af0 + 0x7d) = 0;
}

extern void func_020f09d4(void *);
extern void func_020f0984(u32 *);
extern void func_0210da14(void *);
extern void func_0210db10(void *);
extern void func_0210db58(void *);
/* Release both model lists and unregister the manager's update and draw callbacks. */
void func_020f0090(s32 unregisterAlternateDrawPass) {
    if (data_02160af0 == NULL) {
        return;
    }
    while (*(void **)(data_02160af0 + FIELD_MODEL_SECOND_LIST) != NULL) {
        func_020f09d4(*(void **)(data_02160af0 + FIELD_MODEL_SECOND_LIST));
    }
    while (*(u32 **)(data_02160af0 + FIELD_MODEL_LIST) != NULL) {
        func_020f0984(*(u32 **)(data_02160af0 + FIELD_MODEL_LIST));
    }
    func_0210da14(data_02160af0);
    func_0210db10(data_02160af0 + FIELD_MODEL_DRAW_CALLBACK);
    func_0210db10(data_02160af0 + FIELD_MODEL_SECOND_DRAW_CALLBACK);
    if (unregisterAlternateDrawPass == 1) {
        func_0210db58(data_02160af0 + FIELD_MODEL_ALTERNATE_DRAW_CALLBACK);
        func_0210db58(data_02160af0 + FIELD_MODEL_ALTERNATE_SECOND_DRAW_CALLBACK);
    }
    if (data_02160af0 != NULL) {
        func_0210c5dc(data_02160af0);
        data_02160af0 = NULL;
    }
}

extern u8 *func_0210af8c(void);
extern void func_02108ffc(void);
#pragma optimization_level 0
extern void func_02005e80(char *, const char *, ...);
extern void *func_021092d8(char *);
extern s32 func_02092ab0(void *, s32);
extern s32 func_0210cd20(void *, s32);
extern s32 func_0210cdfc(void *, s32);
extern s32 func_020123f0(const char *, const char *);
extern void func_0210b8f8(u8 *, u32, u32, u32);
extern void func_0210ba48(u8 *, u32, u32, u32);
extern void func_0210bbc8(u8 *, u32, u32, u32);
extern void func_0210b0ac(u8 *);
extern void func_02120c34(u8 *, u32);
extern void func_021093b0(void *);
extern s32 func_020f1a1c(u8 *, s32);
extern s32 func_020f1b70(u8 *, s32);
extern void func_020f18ec(u8 *, s32);
extern char data_02151d10[], data_02151d20[], data_02151d24[], data_02151d28[], data_02151d30[], data_02151d44[], data_02151d48[];
void func_0210b080(u8 *);
/* Load a scene model and its animation slots from CSV metadata, then register the resource. */
s32 func_020f0154(u16 resourceId) {
    u8 compressedModel = 0;
    s32 animationLoaded;
    void *csv = NULL;
    u8 *modelInstance = NULL;
    u8 *resourceNode = NULL;
    s32 zero = 0;
    volatile s32 loadResult;
    char modelPath[SCENE_MODEL_RESOURCE_PATH_BYTES];
    char texturePath[SCENE_MODEL_RESOURCE_PATH_BYTES];
    s32 matchingRow;
    char *extension;

    if (!data_02160af0) return 0;

    ((s32 *)&data_02160af0)[SCENE_MODEL_CSV_MODEL_PATH_WORD] = 0;
    ((s32 *)&data_02160af0)[SCENE_MODEL_CSV_TEXTURE_PATH_WORD] = 0;
    ((s32 *)&data_02160af0)[SCENE_MODEL_CSV_ANIMATION_A_WORD] = 0;
    ((s32 *)&data_02160af0)[SCENE_MODEL_CSV_ANIMATION_B_WORD] = 0;
    ((s32 *)&data_02160af0)[SCENE_MODEL_CSV_SCALE_WORD] = 0;
    modelInstance = func_0210af8c();
    func_02108ffc();

    if (resourceId != 0 && resourceId < 1000) {
        func_02005e80(modelPath, data_02151d10);
        csv = func_021092d8(modelPath);
        if (!csv) { modelInstance = modelInstance; }
        matchingRow = func_02092ab0(csv, resourceId);
        if (matchingRow != -1) {
            ((s32 *)&data_02160af0)[SCENE_MODEL_CSV_MODEL_PATH_WORD] = func_0210cd20(csv, 0);
            ((s32 *)&data_02160af0)[SCENE_MODEL_CSV_TEXTURE_PATH_WORD] = func_0210cd20(csv, 0);
            ((s32 *)&data_02160af0)[SCENE_MODEL_CSV_ANIMATION_A_WORD] = func_0210cd20(csv, 0);
            ((s32 *)&data_02160af0)[SCENE_MODEL_CSV_ANIMATION_B_WORD] = func_0210cd20(csv, 0);
            ((s32 *)&data_02160af0)[SCENE_MODEL_CSV_SCALE_WORD] = func_0210cdfc(csv, 0);
        }
        func_02005e80(modelPath, data_02151d20, ((s32 *)&data_02160af0)[SCENE_MODEL_CSV_MODEL_PATH_WORD]);
        func_02005e80(texturePath, data_02151d24, ((s32 *)&data_02160af0)[SCENE_MODEL_CSV_TEXTURE_PATH_WORD]);
        extension = modelPath;
        for (;;) { if (*extension == '.') break; extension++; }
        if (func_020123f0(extension, data_02151d28) == 0) {
            compressedModel = 1;
        }
        if (compressedModel == 0) {
            func_0210b8f8(modelInstance, (u32)modelPath, (u32)texturePath, 0);
        } else {
            func_0210ba48(modelInstance, (u32)modelPath, (u32)texturePath, 0);
        }
        func_02108ffc();
        func_0210b0ac(modelInstance);
    } else if (resourceId > 0x2710 && resourceId < 0x2b01) {
        func_02005e80(modelPath, data_02151d30);
        csv = func_021092d8(modelPath);
        if (!csv) { modelInstance = modelInstance; }
        matchingRow = func_02092ab0(csv, resourceId);
        if (matchingRow != -1) {
            ((s32 *)&data_02160af0)[SCENE_MODEL_CSV_MODEL_PATH_WORD] = func_0210cd20(csv, 0);
            ((s32 *)&data_02160af0)[SCENE_MODEL_CSV_TEXTURE_PATH_WORD] = func_0210cd20(csv, 0);
            ((s32 *)&data_02160af0)[SCENE_MODEL_CSV_ANIMATION_A_WORD] = func_0210cd20(csv, 0);
            ((s32 *)&data_02160af0)[SCENE_MODEL_CSV_ANIMATION_B_WORD] = func_0210cd20(csv, 0);
            ((s32 *)&data_02160af0)[SCENE_MODEL_CSV_SCALE_WORD] = func_0210cdfc(csv, 0);
        }
        func_02005e80(modelPath, data_02151d44, ((s32 *)&data_02160af0)[SCENE_MODEL_CSV_MODEL_PATH_WORD]);
        func_02005e80(texturePath, data_02151d48, ((s32 *)&data_02160af0)[SCENE_MODEL_CSV_TEXTURE_PATH_WORD]);
        func_0210bbc8(modelInstance, (u32)modelPath, (u32)texturePath, 0);
        func_02120c34(*(u8 **)(modelInstance + 0x54), 1);
        func_0210b080(modelInstance);
        func_02108ffc();
    }

    *(u8 *)(modelInstance + 0x134) = 0;
    *(u16 *)(modelInstance + SCENE_MODEL_RESOURCE_ID) = resourceId;
    SetScale_020f0154(modelInstance, ((s32 *)&data_02160af0)[SCENE_MODEL_CSV_SCALE_WORD]);
    *(u32 *)(modelInstance + 0xf4) = 1;
    *(u16 *)(modelInstance + 0x94) = 0x8000;
    *(u16 *)(modelInstance + 0x96) = 0x8000;
    *(u32 *)(modelInstance + 0xf4) = 1;
    *(u32 *)(modelInstance + 0xf8) = 1;
    resourceNode = func_0210c594(SCENE_MODEL_INSTANCE_BYTES, data_02155c3c);
    func_02108ffc();
    *(u32 *)(resourceNode + SCENE_MODEL_NODE_RESOURCE_ID) = resourceId;

    if (resourceId > 0x2af8) {
        *(u32 *)(modelInstance + 0x1a8) = (u32)func_020eff58;
        *(u32 *)(resourceNode + 0) = (u32)modelInstance;
        *(u32 *)(resourceNode + SCENE_MODEL_INSTANCE_FIELD_18) = 0;
    } else if (resourceId > 0x2710) {
        *(u32 *)(modelInstance + 0x1a8) = (u32)func_020eff58;
        *(u32 *)(modelInstance + 0x104) = 0x1000;
        *(u32 *)(resourceNode + 0) = (u32)modelInstance;
        if (resourceId != 0x2774) {
            loadResult = func_020f1a1c(modelInstance, 0);
            *(u32 *)(resourceNode + 0) = (u32)modelInstance;
            if (loadResult != 0) {
                *(u32 *)(resourceNode + SCENE_MODEL_INSTANCE_FIELD_18) = 1;
                ((Flags_020f0154 *)(modelInstance + 0x1a4))->bit3 = 1;
                ((Flags_020f0154 *)(modelInstance + 0x1a4))->bit5 = 1;
            } else {
                *(u32 *)(resourceNode + SCENE_MODEL_INSTANCE_FIELD_18) = 0;
            }
            loadResult = func_020f1a1c(modelInstance, 1);
            if (loadResult != 0) {
                *(u32 *)(resourceNode + SCENE_MODEL_INSTANCE_FIELD_1C) = 1;
                ((Flags_020f0154 *)(modelInstance + 0x1a4))->bit4 = 1;
                ((Flags_020f0154 *)(modelInstance + 0x1a4))->bit6 = 1;
            } else {
                *(u32 *)(resourceNode + SCENE_MODEL_INSTANCE_FIELD_1C) = 0;
            }
        }
        if (resourceId == 0x2774) {
            func_020f18ec(modelInstance, 0x385);
            *(u32 *)(resourceNode + SCENE_MODEL_INSTANCE_FIELD_18) = 1;
        }
        modelInstance = modelInstance;
    } else if (resourceId != 0 && resourceId < 0x3e8) {
        animationLoaded = func_020f1b70(modelInstance, 0);
        *(u32 *)(resourceNode + 0) = (u32)modelInstance;
        if (animationLoaded != 0) {
            *(u32 *)(resourceNode + SCENE_MODEL_INSTANCE_FIELD_18) = 1;
            ((Flags_020f0154 *)(modelInstance + 0x1a4))->bit3 = 1;
            ((Flags_020f0154 *)(modelInstance + 0x1a4))->bit5 = 1;
        } else {
            *(u32 *)(resourceNode + SCENE_MODEL_INSTANCE_FIELD_18) = 0;
        }
        animationLoaded = func_020f1b70(modelInstance, 1);
        if (animationLoaded != 0) {
            *(u32 *)(resourceNode + SCENE_MODEL_INSTANCE_FIELD_1C) = 1;
            ((Flags_020f0154 *)(modelInstance + 0x1a4))->bit4 = 1;
            ((Flags_020f0154 *)(modelInstance + 0x1a4))->bit6 = 1;
        } else {
            *(u32 *)(resourceNode + SCENE_MODEL_INSTANCE_FIELD_1C) = 0;
        }
    } else {
        animationLoaded = func_020f1a1c(modelInstance, 0);
        *(u32 *)(resourceNode + 0) = (u32)modelInstance;
        if (animationLoaded != 0) {
            *(u32 *)(resourceNode + SCENE_MODEL_INSTANCE_FIELD_18) = 1;
            ((Flags_020f0154 *)(modelInstance + 0x1a4))->bit3 = 1;
            ((Flags_020f0154 *)(modelInstance + 0x1a4))->bit5 = 1;
        } else {
            *(u32 *)(resourceNode + SCENE_MODEL_INSTANCE_FIELD_18) = 0;
        }
        animationLoaded = func_020f1a1c(modelInstance, 1);
        if (animationLoaded != 0) {
            *(u32 *)(resourceNode + SCENE_MODEL_INSTANCE_FIELD_1C) = 1;
            ((Flags_020f0154 *)(modelInstance + 0x1a4))->bit4 = 1;
            ((Flags_020f0154 *)(modelInstance + 0x1a4))->bit6 = 1;
        } else {
            *(u32 *)(resourceNode + SCENE_MODEL_INSTANCE_FIELD_1C) = 0;
        }
    }

    func_021167f0(data_02160af0 + SCENE_MODEL_RESOURCE_LIST, resourceNode);
    if (csv) {
        func_021093b0(csv);
        csv = NULL;
    }
    func_02108ffc();
    return 1;
}
#pragma optimization_level 4
extern u8 *func_0210c594(s32, u32);
extern void func_021167f0(void *, void *);
/* Append an instance of the last loaded scene model, preserving its animation availability. */
void func_020f07b0(Unk_Vec3_020f07b0 position, u32 resourceId, u16 instanceId) {
    u8 *resource = NULL;
    u8 *resourceNode = *(u8 **)(data_02160af0 + SCENE_MODEL_RESOURCE_LIST);
    u8 *instance;
    while (resourceNode != NULL) {
        resource = *(u8 **)resourceNode;
        resourceNode = *(u8 **)(resourceNode + SCENE_MODEL_RESOURCE_NEXT);
    }
    if (resource == NULL) {
        return;
    }
    if (resourceId <= SCENE_MODEL_INSTANCE_RESOURCE_MIN_EXCLUSIVE || resourceId >= SCENE_MODEL_LAST_RESOURCE_INSTANCE_MAX_EXCLUSIVE) {
        return;
    }
    instance = func_0210c594(SCENE_MODEL_INSTANCE_BYTES, data_02155c3c);
    *(Unk_Vec3_020f07b0 *)(instance + SCENE_MODEL_INSTANCE_POSITION) = position;
    *(u32 *)(instance + SCENE_MODEL_INSTANCE_ID) = instanceId;
    if (*(u32 *)(resource + SCENE_MODEL_RESOURCE_FIELD_FC) != 0) {
        *(u32 *)(instance + SCENE_MODEL_INSTANCE_FIELD_18) = 1;
    }
    if (*(u32 *)(resource + SCENE_MODEL_RESOURCE_FIELD_100) != 0) {
        *(u32 *)(instance + SCENE_MODEL_INSTANCE_FIELD_1C) = 1;
    }
    *(u8 **)instance = resource;
    func_021167f0(data_02160af0 + SCENE_MODEL_INSTANCE_LIST, instance);
}

/* Find a loaded scene model by resource ID and append an instance at the requested position. */
void func_020f0898(Unk_Vec3_020f07b0 position, u32 resourceId, u16 instanceId) {
    u8 *instance = NULL;
    u8 *resourceNode = *(u8 **)(data_02160af0 + SCENE_MODEL_RESOURCE_LIST);
    u8 *resource;

    while (resourceNode != NULL) {
        if (*(u16 *)(*(u8 **)resourceNode + SCENE_MODEL_RESOURCE_ID) == resourceId) {
            break;
        }
        resourceNode = *(u8 **)(resourceNode + SCENE_MODEL_RESOURCE_NEXT);
    }

    if (resourceNode == NULL) {
        return;
    }

    resource = *(u8 **)resourceNode;
    if (resourceId > SCENE_MODEL_INSTANCE_RESOURCE_MIN_EXCLUSIVE && resourceId < SCENE_MODEL_INSTANCE_RESOURCE_MAX_EXCLUSIVE) {
        instance = func_0210c594(SCENE_MODEL_INSTANCE_BYTES, data_02155c3c);
        *(Unk_Vec3_020f07b0 *)(instance + SCENE_MODEL_INSTANCE_POSITION) = position;
        *(u32 *)(instance + SCENE_MODEL_INSTANCE_ID) = instanceId;
        if (*(u32 *)(resource + SCENE_MODEL_RESOURCE_FIELD_FC) != 0) {
            *(u32 *)(instance + SCENE_MODEL_INSTANCE_FIELD_18) = 1;
        }
        if (*(u32 *)(resource + SCENE_MODEL_RESOURCE_FIELD_100) != 0) {
            *(u32 *)(instance + SCENE_MODEL_INSTANCE_FIELD_1C) = 1;
        }
        *(u8 **)instance = resource;
    }
    func_021167f0(data_02160af0 + SCENE_MODEL_INSTANCE_LIST, instance);
}

