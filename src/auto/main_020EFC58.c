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
s32 func_020f0154(u16 arg0) {
    u8 flag = 0;
    s32 tmp;
    void *file = NULL;
    u8 *mgr = NULL;
    u8 *node = NULL;
    s32 zero = 0;
    volatile s32 result;
    char name[50];
    char path[50];
    s32 found;
    char *p;

    if (!data_02160af0) return 0;

    ((s32 *)&data_02160af0)[1] = 0;
    ((s32 *)&data_02160af0)[2] = 0;
    ((s32 *)&data_02160af0)[3] = 0;
    ((s32 *)&data_02160af0)[4] = 0;
    ((s32 *)&data_02160af0)[7] = 0;
    mgr = func_0210af8c();
    func_02108ffc();

    if (arg0 != 0 && arg0 < 1000) {
        func_02005e80(name, data_02151d10);
        file = func_021092d8(name);
        if (!file) { mgr = mgr; }
        found = func_02092ab0(file, arg0);
        if (found != -1) {
            ((s32 *)&data_02160af0)[1] = func_0210cd20(file, 0);
            ((s32 *)&data_02160af0)[2] = func_0210cd20(file, 0);
            ((s32 *)&data_02160af0)[3] = func_0210cd20(file, 0);
            ((s32 *)&data_02160af0)[4] = func_0210cd20(file, 0);
            ((s32 *)&data_02160af0)[7] = func_0210cdfc(file, 0);
        }
        func_02005e80(name, data_02151d20, ((s32 *)&data_02160af0)[1]);
        func_02005e80(path, data_02151d24, ((s32 *)&data_02160af0)[2]);
        p = name;
        for (;;) { if (*p == '.') break; p++; }
        if (func_020123f0(p, data_02151d28) == 0) {
            flag = 1;
        }
        if (flag == 0) {
            func_0210b8f8(mgr, (u32)name, (u32)path, 0);
        } else {
            func_0210ba48(mgr, (u32)name, (u32)path, 0);
        }
        func_02108ffc();
        func_0210b0ac(mgr);
    } else if (arg0 > 0x2710 && arg0 < 0x2b01) {
        func_02005e80(name, data_02151d30);
        file = func_021092d8(name);
        if (!file) { mgr = mgr; }
        found = func_02092ab0(file, arg0);
        if (found != -1) {
            ((s32 *)&data_02160af0)[1] = func_0210cd20(file, 0);
            ((s32 *)&data_02160af0)[2] = func_0210cd20(file, 0);
            ((s32 *)&data_02160af0)[3] = func_0210cd20(file, 0);
            ((s32 *)&data_02160af0)[4] = func_0210cd20(file, 0);
            ((s32 *)&data_02160af0)[7] = func_0210cdfc(file, 0);
        }
        func_02005e80(name, data_02151d44, ((s32 *)&data_02160af0)[1]);
        func_02005e80(path, data_02151d48, ((s32 *)&data_02160af0)[2]);
        func_0210bbc8(mgr, (u32)name, (u32)path, 0);
        func_02120c34(*(u8 **)(mgr + 0x54), 1);
        func_0210b080(mgr);
        func_02108ffc();
    }

    *(u8 *)(mgr + 0x134) = 0;
    *(u16 *)(mgr + 0x1b8) = arg0;
    SetScale_020f0154(mgr, ((s32 *)&data_02160af0)[7]);
    *(u32 *)(mgr + 0xf4) = 1;
    *(u16 *)(mgr + 0x94) = 0x8000;
    *(u16 *)(mgr + 0x96) = 0x8000;
    *(u32 *)(mgr + 0xf4) = 1;
    *(u32 *)(mgr + 0xf8) = 1;
    node = func_0210c594(0x58, data_02155c3c);
    func_02108ffc();
    *(u32 *)(node + 0x10) = arg0;

    if (arg0 > 0x2af8) {
        *(u32 *)(mgr + 0x1a8) = (u32)func_020eff58;
        *(u32 *)(node + 0) = (u32)mgr;
        *(u32 *)(node + 0x18) = 0;
    } else if (arg0 > 0x2710) {
        *(u32 *)(mgr + 0x1a8) = (u32)func_020eff58;
        *(u32 *)(mgr + 0x104) = 0x1000;
        *(u32 *)(node + 0) = (u32)mgr;
        if (arg0 != 0x2774) {
            result = func_020f1a1c(mgr, 0);
            *(u32 *)(node + 0) = (u32)mgr;
            if (result != 0) {
                *(u32 *)(node + 0x18) = 1;
                ((Flags_020f0154 *)(mgr + 0x1a4))->bit3 = 1;
                ((Flags_020f0154 *)(mgr + 0x1a4))->bit5 = 1;
            } else {
                *(u32 *)(node + 0x18) = 0;
            }
            result = func_020f1a1c(mgr, 1);
            if (result != 0) {
                *(u32 *)(node + 0x1c) = 1;
                ((Flags_020f0154 *)(mgr + 0x1a4))->bit4 = 1;
                ((Flags_020f0154 *)(mgr + 0x1a4))->bit6 = 1;
            } else {
                *(u32 *)(node + 0x1c) = 0;
            }
        }
        if (arg0 == 0x2774) {
            func_020f18ec(mgr, 0x385);
            *(u32 *)(node + 0x18) = 1;
        }
        mgr = mgr;
    } else if (arg0 != 0 && arg0 < 0x3e8) {
        tmp = func_020f1b70(mgr, 0);
        *(u32 *)(node + 0) = (u32)mgr;
        if (tmp != 0) {
            *(u32 *)(node + 0x18) = 1;
            ((Flags_020f0154 *)(mgr + 0x1a4))->bit3 = 1;
            ((Flags_020f0154 *)(mgr + 0x1a4))->bit5 = 1;
        } else {
            *(u32 *)(node + 0x18) = 0;
        }
        tmp = func_020f1b70(mgr, 1);
        if (tmp != 0) {
            *(u32 *)(node + 0x1c) = 1;
            ((Flags_020f0154 *)(mgr + 0x1a4))->bit4 = 1;
            ((Flags_020f0154 *)(mgr + 0x1a4))->bit6 = 1;
        } else {
            *(u32 *)(node + 0x1c) = 0;
        }
    } else {
        tmp = func_020f1a1c(mgr, 0);
        *(u32 *)(node + 0) = (u32)mgr;
        if (tmp != 0) {
            *(u32 *)(node + 0x18) = 1;
            ((Flags_020f0154 *)(mgr + 0x1a4))->bit3 = 1;
            ((Flags_020f0154 *)(mgr + 0x1a4))->bit5 = 1;
        } else {
            *(u32 *)(node + 0x18) = 0;
        }
        tmp = func_020f1a1c(mgr, 1);
        if (tmp != 0) {
            *(u32 *)(node + 0x1c) = 1;
            ((Flags_020f0154 *)(mgr + 0x1a4))->bit4 = 1;
            ((Flags_020f0154 *)(mgr + 0x1a4))->bit6 = 1;
        } else {
            *(u32 *)(node + 0x1c) = 0;
        }
    }

    func_021167f0(data_02160af0 + 0x64, node);
    if (file) {
        func_021093b0(file);
        file = NULL;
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

