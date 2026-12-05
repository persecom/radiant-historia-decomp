/* 12 functions from 0x02054E14 to 0x02055E14 (main), found by ds-decomp. */
#include "common.h"
#include "quad_renderer.h"
#include "screen_texture.h"

typedef struct { s32 x, y, z; } Vec_0205530c;
extern const s16 gSinCosTable[];
static inline s16 Sin_0205530c(s32 a) { return gSinCosTable[((a % 65536) >> 4)*2]; }
static inline s16 Cos_0205530c(s32 a) { return gSinCosTable[((a % 65536) >> 4)*2+1]; }
static inline void SetVec_0205530c(Vec_0205530c *dst, s32 x, s32 y, s32 z) { dst->x=x; dst->y=y; dst->z=z; }
static inline void AddVec_0205530c(Vec_0205530c *dst, const Vec_0205530c *a, const Vec_0205530c *b) { dst->x = a->x+b->x; dst->y = a->y+b->y; dst->z = a->z+b->z; }
static inline void CopyVec_0205530c(Vec_0205530c *dst, const Vec_0205530c *src) { dst->x = src->x; dst->y = src->y; dst->z = src->z; }
static inline s16 Table_02055564(s32 index) { return gSinCosTable[index]; }

typedef FieldHudTextureConfigs UnkData_02055c90;

extern u8 *data_021600ac;
extern u8 *data_021600c0;
extern u32 data_02155c3c;
extern const UnkData_02055c90 data_0213f31c;
extern char data_02146550[];

extern void func_02002128(void *, void *, void *);
extern s32 func_02002388(void *, void *);
extern void func_02002274(void *, void *);
extern void func_020020f8(void *, void *, void *);
extern void *func_0210c594(u32, u32);
extern void func_0210d9e4(void *);
extern void func_021167ac(void *, s32);
extern void func_02055994(void);
extern void func_02055bac(void);
extern void func_02055c90(s32);
extern void func_02055ebc(void);
extern void func_02005e80(void *, const char *, ...);
extern void *func_02055d28(void *, u16);
extern void func_02124e68(void *);
extern void func_0212501c(void *);
extern void *func_0203be60(void *, void *, void *);
extern void func_021167f0(void *, void *);
extern void func_0210c5dc(void *);

extern u32 gLcgState[3];
extern void func_02052844(void *, s32, s32);
extern void func_0210d27c(s32);
extern s32 func_020ddc8c(void *, void *);
extern void func_020477dc(void *, s32, s32);
extern void func_020495fc(void *, s32);
extern void func_02050b0c(void *, s32);
extern void func_0205103c(void *);
extern void func_020510e8(void *);
extern void actor_resolve_collisions(void *);
extern void actor_resolve_prop_collisions(void *);

void *func_02055dd8(u16);
#pragma push
#pragma optimization_level 4
#pragma opt_strength_reduction off

#pragma pop

/* Draw visible HUD elements with their animated position, dimensions, and alpha. */
void func_02055bac(void) {
    u8 *element = *(u8 **)(data_021600c0 + HUD_ELEMENT_LIST);
    s16 quad[10];
    if (element == NULL) return;
    do {
        if (element[HUD_ELEMENT_VISIBLE] != 0 && element[HUD_ELEMENT_ALPHA] != 0) {
            *(volatile u32 *)QUAD_GX_POLYGON_ATTR = (element[HUD_ELEMENT_ALPHA] << 16) | QUAD_POLYGON_CULL_NONE;
            func_02055e14(element[HUD_ELEMENT_TEXTURE]);
            quad[QUAD_DESC_FLAGS] = QUAD_DESC_EXPLICIT_DISPLAY_SIZE;
            quad[QUAD_DESC_TEXTURE_X] = *(s16 *)(element + HUD_ELEMENT_TEXTURE_X);
            quad[QUAD_DESC_TEXTURE_Y] = *(s16 *)(element + HUD_ELEMENT_TEXTURE_Y);
            quad[QUAD_DESC_TEXTURE_WIDTH] = *(s16 *)(element + HUD_ELEMENT_TEXTURE_WIDTH);
            quad[QUAD_DESC_TEXTURE_HEIGHT] = *(s16 *)(element + HUD_ELEMENT_TEXTURE_HEIGHT);
            quad[QUAD_DESC_POSITION_X] = *(s16 *)(element + HUD_ELEMENT_POSITION_X) + (*(s32 *)(element + HUD_ELEMENT_DELTA_X) >> 12);
            quad[QUAD_DESC_POSITION_Y] = *(s16 *)(element + HUD_ELEMENT_POSITION_Y) + (*(s32 *)(element + HUD_ELEMENT_DELTA_Y) >> 12);
            quad[QUAD_DESC_POSITION_Z] = *(s16 *)(element + HUD_ELEMENT_POSITION_Z);
            quad[QUAD_DESC_DISPLAY_WIDTH] = *(s16 *)(element + HUD_ELEMENT_DISPLAY_WIDTH) + (*(s32 *)(element + HUD_ELEMENT_DELTA_WIDTH) >> 12);
            quad[QUAD_DESC_DISPLAY_HEIGHT] = *(s16 *)(element + HUD_ELEMENT_DISPLAY_HEIGHT) + (*(s32 *)(element + HUD_ELEMENT_DELTA_HEIGHT) >> 12);
            func_021098ac(quad);
        }
        element = *(u8 **)(element + HUD_ELEMENT_NEXT);
    } while (element != NULL);
}

/* Load the fixed and area-specific HUD textures, then snapshot allocation counters. */
void func_02055c90(s32 areaId) {
    FieldHudTextureConfigs textureConfigs;
    u8 allocatorCounters[0x28];
    u8 allocationTotals[0x8];
    u8 textureIndex;

    textureConfigs = data_0213f31c;
    for (textureIndex = 0; textureIndex < 2; textureIndex++) {
        if (textureIndex == 1) {
            func_02005e80(textureConfigs.entries[textureIndex].texturePath, data_02146550, areaId);
        }
        func_02055d28(&textureConfigs.entries[textureIndex], textureIndex);
    }
    func_02124e68(allocatorCounters);
    func_0212501c(allocationTotals);
}

/* Load a texture/palette resource and register it in the HUD texture list. */
void *func_02055d28(void *config, u16 textureId) {
    u8 *resource;
    void *loaded;
    u8 *node;
    resource = func_0210c594(SCREEN_TEXTURE_RESOURCE_SIZE, data_02155c3c);
    node = func_0210c594(SCREEN_TEXTURE_NODE_SIZE, data_02155c3c);
    loaded = func_0203be60(resource, *(void **)config, *(void **)config);
    if (loaded != NULL) {
        *(s32 *)(resource + SCREEN_TEXTURE_RESOURCE_WIDTH) = *(s32 *)((u8 *)config + 0x8);
        *(s32 *)(resource + SCREEN_TEXTURE_RESOURCE_HEIGHT) = *(s32 *)((u8 *)config + 0xc);
        *(s32 *)(resource + SCREEN_TEXTURE_RESOURCE_FORMAT) = *(s32 *)((u8 *)config + 0x10);
        *(void **)node = resource;
        *(u16 *)(node + SCREEN_TEXTURE_NODE_ID) = textureId;
        func_021167f0(data_021600c0 + HUD_TEXTURE_RESOURCE_LIST, node);
    } else {
        if (resource != NULL) {
            func_0210c5dc(resource);
        }
        if (node != NULL) {
            func_0210c5dc(node);
        }
    }
    return loaded;
}

extern void *func_0203be60(void *, void *, void *);
extern void func_021167f0(void *, void *);
extern void func_0210c5dc(void *);
/* Find a HUD element by its identifier in the active element list. */
void *func_02055dd8(u16 elementId) {
    u8 *element = *(u8 **)(data_021600c0 + HUD_ELEMENT_LIST);
    while (element != NULL) {
        if (*(u16 *)element == elementId) {
            return element;
        }
        element = *(u8 **)(element + HUD_ELEMENT_NEXT);
    }
    return NULL;
}

