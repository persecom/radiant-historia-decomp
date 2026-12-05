/* 30 functions from 0x0211BDE8 to 0x0211CDC8 (main), found by ds-decomp. */
#include "common.h"
#include "gx_registers.h"
#include "sbc_render.h"
typedef struct { s32 a,b,c,d; } Mat22_0211bd;
typedef struct { s32 x,y; } Vec2_0211bd;
typedef struct { u32 tile:10; u32 rest:22; } Tile_0211bd;
extern const s32 data_02144ed0[6];
extern void func_0211bb3c(void *,void *,void *);
extern const u16 data_02144d84[3][4], data_02144d6c[3][4];
extern void func_02002bd8(void *);
extern void func_0211ab48(s32, s32, s32, void *, void *, u32, u32);
typedef struct { u32 y:8; u32 flags:8; u32 x:9; u32 rest:3; u32 flipx:1; u32 flipy:1; u32 size:2; } Obj_0211c1f8;
static inline s16 ObjX_0211c1f8(const Obj_0211c1f8 *a) { s16 x=a->x; if(x>255)x |= 0xff00; return x; }
static inline s16 ObjY_0211c1f8(const Obj_0211c1f8 *a) { s16 y=a->y; if(y>127)y |= 0xff00; return y; }
typedef struct Unk_0211c424 { u16 x, y, z; } Unk_0211c424;
typedef struct State_0211c424 { u8 pad[0x30]; s32 enabled; u32 unk34; u16 x, y, z; } State_0211c424;
typedef struct List_0211c424 { u16 count; u16 pad; Unk_0211c424 *entries; } List_0211c424;
typedef struct Callbacks_0211c424 { u8 pad[0x20]; void (*before)(void *, void *, u16); void (*after)(void *, void *, u16); } Callbacks_0211c424;

extern void func_02008df0(s32, void *, s32);
extern u8 *data_021701f8;
s32 func_0211c5d4(u8 *);
static inline u16 FlipX_0211c1f8(u32 *p, s32 shape) {
    u16 x;
        if(func_0211c5d4(data_021701f8)) {
            s16 tx=ObjX_0211c1f8((Obj_0211c1f8 *)p);
            x=(u16)-(tx+data_02144d84[(shape&0xc000)>>14][(shape&0xc0000000)>>30]);
        }
        else x=(u16)ObjX_0211c1f8((Obj_0211c1f8 *)p);

    return x;
}
extern s32 func_0211ccb0(u8 *, u8 *);

typedef struct Unk_02155ef8 {
    u8 code;
    u8 pad[1];
    u16 id;
    u32 pad2;
} Unk_02155ef8;

typedef struct Unk_02155efc {
    void (*func)(void);
    u32 pad;
} Unk_02155efc;

extern s32 data_02155ed4;
extern Unk_02155ef8 data_02155ef8[];
extern Unk_02155efc data_02155efc[];
extern void func_02008e24(s32, void *, s32);
extern u32 data_02155ef4;
extern u32 data_02155ef0;
extern u32 data_02155eec;
extern void func_0211c424(void *, void *);
extern void func_0211bde8(void *, void *);
extern const u32 data_02144ee8[8];

extern void func_0211c1f8(void *);
s32 func_0211c5d4(u8 *);
s32 func_0211c5e8(u8 *);

#pragma scheduling off

#pragma push
#pragma opt_propagation off

#pragma pop

extern u8 *data_021701f8;

extern s32 func_021185c0(void *, s32);
extern u32 func_021185b8(void *, s32);
extern s32 func_0211860c(void *, s32);
extern u32 func_02118600(void *, s32);

void func_0211c624(u8 *renderer) {
    /* Activate a renderer and cache its texture or OBJ VRAM bases for the surface target. */
    u8 *imageProxy;
    s32 target;
    data_021701f8 = renderer;
    target = *(s32 *)(*(u8 **)renderer + RENDERER_SURFACE_TARGET);
    if (target == CHARACTER_GRAPHICS_TEXTURE) {
        volatile s32 *matrixRegisters = (volatile s32 *)0x04000440;
        s32 viewX, viewY;
        u8 *textureProxy;
        u32 textureBase = 0;
        matrixRegisters[0] = 0;
        matrixRegisters[1] = 0;
        viewX = (*(s32 **)renderer)[0]; viewY = (*(s32 **)renderer)[1];
        matrixRegisters[12] = -viewX; matrixRegisters[12] = -viewY; matrixRegisters[12] = 0;
        matrixRegisters[0] = 1;
        textureProxy = *(u8 **)(data_021701f8 + RENDERER_CORE_IMAGE_PROXY);
        if (func_021185c0(textureProxy, 0)) textureBase = func_021185b8(textureProxy, 0);
        *(u32 *)(renderer + RENDERER_CORE_TEXTURE_BASE) = textureBase;
        {
            u8 *paletteProxy = *(u8 **)(data_021701f8 + RENDERER_CORE_PALETTE_PROXY);
            u32 paletteBase = 0;
            if (func_0211860c(paletteProxy, 0)) paletteBase = func_02118600(paletteProxy, 0);
            *(u32 *)(renderer + RENDERER_CORE_PALETTE_BASE) = paletteBase;
        }
    } else {
        u32 objBase;
        imageProxy = *(u8 **)(renderer + RENDERER_CORE_IMAGE_PROXY);
        if (!func_021185c0(imageProxy, target)) objBase = 0;
        else {
            objBase = func_021185b8(imageProxy, target);
            objBase >>= ((*(s32 *)(imageProxy + RENDERER_IMAGE_OBJ_MAPPING) & RENDERER_OBJ_MAPPING_MASK) >> RENDERER_OBJ_MAPPING_SHIFT) + 5;
        }
        *(u32 *)(data_021701f8 + RENDERER_CORE_OBJ_BASE) = objBase;
    }
}

/* End the active renderer pass, restoring projection state or clearing OBJ caches. */
void func_0211c738(void) {
    if (*(s32 *)(*(u8 **)data_021701f8 + RENDERER_SURFACE_TARGET) == CHARACTER_GRAPHICS_TEXTURE) {
        *(volatile u32 *)G3_MATRIX_MODE_REGISTER = G3_MATRIX_PROJECTION;
        *(volatile u32 *)G3_MATRIX_POP_REGISTER = 1;
        *(volatile u32 *)G3_MATRIX_MODE_REGISTER = 1;
    } else {
        *(u32 *)(data_021701f8 + RENDERER_CORE_OBJ_BASE) = 0;
        *(u32 *)(data_021701f8 + 0x2C) = 0;
        *(u32 *)(data_021701f8 + 0x28) = 0;
    }
    data_021701f8 = NULL;
}

void func_0211c79c(void *cell) {
    /* Draw a cell through the active surface, honoring its before and after callbacks. */
    u8 *surface = *(u8 **)data_021701f8;
    if (*(s32 *)(surface + RENDERER_SURFACE_ACTIVE) == 0) {
        return;
    }
    *(s32 *)(data_021701f8 + RENDERER_CORE_DRAW_ENABLED) = 1;
    if (*(void (**)(void *, void *))(surface + RENDERER_SURFACE_BEFORE_CELL) != NULL) {
        (*(void (**)(void *, void *))(surface + RENDERER_SURFACE_BEFORE_CELL))(data_021701f8, cell);
    }
    if (*(s32 *)(data_021701f8 + RENDERER_CORE_DRAW_ENABLED) != 0) {
        switch (*(u32 *)(surface + RENDERER_SURFACE_TARGET)) {
            case CHARACTER_GRAPHICS_TEXTURE:
                func_0211c424(surface, cell);
                break;
            case CHARACTER_GRAPHICS_MAIN_OBJ:
            case CHARACTER_GRAPHICS_SUB_OBJ:
                func_0211bde8(surface, cell);
                break;
            case 3:
                break;
        }
    }
    if (*(void (**)(void *, void *))(surface + RENDERER_SURFACE_AFTER_CELL) != NULL) {
        (*(void (**)(void *, void *))(surface + RENDERER_SURFACE_AFTER_CELL))(data_021701f8, cell);
    }
}

u8 *func_0211a5e4(s32);
/* Draw a cell through surface callbacks and record which surface used its matrix cache. */
void func_0211c850(void *cell, s32 matrixCacheIndex) {
    u32 surfaceBit;
    u8 *surface = *(u8 **)data_021701f8;
    if (*(s32 *)(surface + CELL_SURFACE_ENABLED) == 0) return;
    *(s32 *)(data_021701f8 + CELL_RENDER_DRAW_ENABLED) = 1;
    if (*(void (**)(void *, void *))(surface + CELL_SURFACE_BEFORE))
        (*(void (**)(void *, void *))(surface + CELL_SURFACE_BEFORE))(data_021701f8, cell);
    if (*(s32 *)(data_021701f8 + CELL_RENDER_DRAW_ENABLED)) {
        if (matrixCacheIndex != CELL_MATRIX_CACHE_NONE) {
            surfaceBit = *(u32 *)(surface + RENDERER_SURFACE_TARGET);
            u8 *matrixCache = func_0211a5e4(matrixCacheIndex);
            *(u32 *)(matrixCache + CELL_MATRIX_SURFACES_USED) = (*(u32 *)(matrixCache + CELL_MATRIX_SURFACES_USED) & ~(1 << surfaceBit)) | (1 << surfaceBit);
        }
        switch (*(u32 *)(surface + RENDERER_SURFACE_TARGET)) {
        case CELL_SURFACE_TEXTURE: func_0211c424(surface, cell); break;
        case CELL_SURFACE_MAIN_OBJ: case CELL_SURFACE_SUB_OBJ: func_0211bde8(surface, cell); break;
        case CELL_SURFACE_INVALID: break;
        }
    }
    if (*(void (**)(void *, void *))(surface + CELL_SURFACE_AFTER))
        (*(void (**)(void *, void *))(surface + CELL_SURFACE_AFTER))(data_021701f8, cell);
}

/* Read the selected background's tilemap width and height in tiles. */
void func_0211c934(s32 *outWidth, s32 *outHeight, s32 background) {
    s32 layer = background & GX_BG_LAYER_MASK;
    s32 size = (*(volatile u16 *)data_02144ee8[background] & GX_BG_SIZE_MASK) >> GX_BG_SIZE_SHIFT;
    s32 mode;
    if (background <= GX_BG_MAIN_LAST) mode = *(volatile u32 *)GX_REG_DISPCNT & GX_BG_MODE_MASK;
    else mode = *(volatile u32 *)GXS_REG_DISPCNT & GX_BG_MODE_MASK;
    if ((layer == 2 && (mode == 2 || mode >= 4)) || (layer == 3 && mode >= 1)) {
        s32 sideTiles = GX_BG_AFFINE_BASE_TILES << size;
        *outWidth = sideTiles;
        *outHeight = sideTiles;
    } else {
        *outWidth = (size & 1) ? GX_BG_TEXT_LARGE_TILES : GX_BG_TEXT_SMALL_TILES;
        *outHeight = (size & 2) ? GX_BG_TEXT_LARGE_TILES : GX_BG_TEXT_SMALL_TILES;
    }
}

s32 func_0211c9c8(u8 *animationResource, u8 *model) {
    /* Return the word-aligned allocation size for the model's animation mapping. */
    if (animationResource == NULL || model == NULL) {
        return 0;
    }
    switch (*animationResource) {
        case ANIMATION_CATEGORY_MATERIAL:
            return (((model[MODEL_MATERIAL_COUNT] << 1) + MATERIAL_ANIM_OBJECT_SIZE_BIAS) & ~3);
        case ANIMATION_CATEGORY_JOINT:
        case ANIMATION_CATEGORY_VISIBILITY:
            return (((model[ANIMATION_MODEL_NODE_COUNT] << 1) + MATERIAL_ANIM_OBJECT_SIZE_BIAS) & ~3);
        default:
            return 0;
    }
}

void func_0211ca28(u8 *animationObject, u8 *animationResource, u32 model, s32 textureBase) {
    /* Initialize an animation object and dispatch the matching resource-format initializer. */
    u32 formatIndex;
    *(u32 *)(animationObject + 0x0) = 0;
    *(u32 *)(animationObject + MATERIAL_ANIM_RESOURCE) = (u32)animationResource;
    *(u32 *)(animationObject + RESOURCE_CHAIN_NEXT) = 0;
    animationObject[RESOURCE_CHAIN_PRIORITY] = 0x7f;
    *(u32 *)(animationObject + 0x4) = 0x1000;
    *(u32 *)(animationObject + 0x14) = textureBase;
    animationObject[0x19] = 0;
    *(u32 *)(animationObject + MATERIAL_ANIM_EVALUATOR) = 0;
    for (formatIndex = 0; formatIndex < (u32)data_02155ed4; formatIndex++) {
        if (animationResource[0] == data_02155ef8[formatIndex].code && *(u16 *)(animationResource + 2) == data_02155ef8[formatIndex].id) {
            if (data_02155efc[formatIndex].func != NULL) {
                ((void (*)(u8 *, u8 *, u32))data_02155efc[formatIndex].func)(animationObject, animationResource, model);
            }
            return;
        }
    }
}

/* Clear a render object and install its model and default animation blend callbacks. */
void func_0211cac0(u8 *renderObject, u32 model) {
    func_02008e24(0, renderObject, NITRO_RENDER_OBJECT_SIZE);
    *(u32 *)(renderObject + NITRO_RENDER_MATERIAL_BLEND) = data_02155ef4;
    *(u32 *)(renderObject + NITRO_RENDER_JOINT_BLEND) = data_02155ef0;
    *(u32 *)(renderObject + NITRO_RENDER_VISIBILITY_BLEND) = data_02155eec;
    *(u32 *)(renderObject + NITRO_RENDER_MODEL) = model;
}

void func_0211cb14(u8 **list, u8 *chain) {
    /* Splice a resource chain into the list according to its first node's priority. */
    u8 *head = *list;
    u8 *previous, *current, *tail;
    if (head == NULL) {
        *list = chain;
        return;
    }
    current = *(u8 **)(head + RESOURCE_CHAIN_NEXT);
    if (current == NULL) {
        if (head[RESOURCE_CHAIN_PRIORITY] > chain[RESOURCE_CHAIN_PRIORITY]) {
            tail = chain;
            while (*(u8 **)(tail + RESOURCE_CHAIN_NEXT) != NULL) {
                tail = *(u8 **)(tail + RESOURCE_CHAIN_NEXT);
            }
            *(u8 **)(tail + RESOURCE_CHAIN_NEXT) = head;
            *list = chain;
        } else {
            *(u8 **)(head + RESOURCE_CHAIN_NEXT) = chain;
        }
        return;
    }
    previous = head;
    while (current != NULL) {
        if (current[RESOURCE_CHAIN_PRIORITY] >= chain[RESOURCE_CHAIN_PRIORITY]) {
            tail = chain;
            while (*(u8 **)(tail + RESOURCE_CHAIN_NEXT) != NULL) {
                tail = *(u8 **)(tail + RESOURCE_CHAIN_NEXT);
            }
            *(u8 **)(previous + RESOURCE_CHAIN_NEXT) = chain;
            *(u8 **)(tail + RESOURCE_CHAIN_NEXT) = current;
            return;
        }
        previous = current;
        current = *(u8 **)(current + RESOURCE_CHAIN_NEXT);
    }
    *(u8 **)(previous + RESOURCE_CHAIN_NEXT) = chain;
}

/* Accumulate enabled animation targets into the render object's target bitset. */
void func_0211cbcc(u32 *targetBits, u8 *animation) {
    while (animation != NULL) {
        s32 targetIndex;
        for (targetIndex = 0; targetIndex < *(u8 *)(animation + NITRO_ANIM_MAP_COUNT); targetIndex++) {
            if (*(u16 *)(animation + NITRO_ANIM_MAP + targetIndex * 2) & NITRO_ANIM_MAP_ENABLED) {
                targetBits[targetIndex >> 5] |= 1 << (targetIndex & 0x1F);
            }
        }
        animation = *(u8 **)(animation + NITRO_ANIM_NEXT);
    }
}

/* Add an animation chain and its target mask to the matching render-object category. */
void func_0211cc30(u8 *renderObject, u8 *animation) {
    u8 *resource;
    if (animation == NULL) {
        return;
    }
    resource = *(u8 **)(animation + NITRO_ANIMATION_RESOURCE);
    if (resource == NULL) {
        return;
    }
    switch (*resource) {
    case NITRO_ANIMATION_MATERIAL:
        func_0211cbcc((u32 *)(renderObject + NITRO_RENDER_MATERIAL_TARGETS), animation);
        func_0211cb14((u8 **)(renderObject + NITRO_RENDER_MATERIAL_ANIMATIONS), animation);
        break;
    case NITRO_ANIMATION_JOINT:
        func_0211cbcc((u32 *)(renderObject + NITRO_RENDER_JOINT_TARGETS), animation);
        func_0211cb14((u8 **)(renderObject + NITRO_RENDER_JOINT_ANIMATIONS), animation);
        break;
    case NITRO_ANIMATION_VISIBILITY:
        func_0211cbcc((u32 *)(renderObject + NITRO_RENDER_VISIBILITY_TARGETS), animation);
        func_0211cb14((u8 **)(renderObject + NITRO_RENDER_VISIBILITY_ANIMATIONS), animation);
        break;
    }
}

/* Unlink an animation from its chain, clearing its next link when found. */
s32 func_0211ccb0(u8 *listHead, u8 *animation) {
    u8 *current;
    u8 *previous = *(u8 **)listHead;
    if (previous == NULL) {
        return 0;
    }
    if (previous == animation) {
        *(void **)listHead = *(void **)(previous + RESOURCE_CHAIN_NEXT);
        *(void **)(animation + RESOURCE_CHAIN_NEXT) = NULL;
        return 1;
    }
    while ((current = *(u8 **)(previous + RESOURCE_CHAIN_NEXT)) != NULL) {
        if (current == animation) {
            *(void **)(previous + RESOURCE_CHAIN_NEXT) = *(void **)(current + RESOURCE_CHAIN_NEXT);
            *(void **)(current + RESOURCE_CHAIN_NEXT) = NULL;
            return 1;
        }
        previous = current;
    }
    return 0;
}

/* Remove an animation from any category and request a rebuild of the target masks. */
void func_0211cd24(u8 *renderObject, u8 *animation) {
    if (func_0211ccb0(renderObject + NITRO_RENDER_MATERIAL_ANIMATIONS, animation) == 0 &&
        func_0211ccb0(renderObject + NITRO_RENDER_JOINT_ANIMATIONS, animation) == 0 &&
        func_0211ccb0(renderObject + NITRO_RENDER_VISIBILITY_ANIMATIONS, animation) == 0) {
        return;
    }
    *(u32 *)renderObject |= SBC_OBJECT_ANIMATION_MASKS_DIRTY;
}

void func_0211cd78(u8 *arg0) {
    *(s32 *)(arg0 + 0x20) = 0;
    arg0[0x24] = 0;
    arg0[0x25] = 0;
}

u32 func_0211cd8c(u8 *arg0) {
    if (arg0 != NULL) {
        return (u32)*(u16 *)(arg0 + 0xc) << 3;
    }
    return 0;
}

u32 func_0211cda0(u8 *arg0) {
    if (arg0 != NULL) {
        return (u32)*(u16 *)(arg0 + 0x1c) << 3;
    }
    return 0;
}

void func_0211cdb4(u8 *arg0, s32 arg1, s32 arg2) {
    if (arg1 != 0) {
        *(s32 *)(arg0 + 0x8) = arg1;
    }
    if (arg2 != 0) {
        *(s32 *)(arg0 + 0x18) = arg2;
    }
}

