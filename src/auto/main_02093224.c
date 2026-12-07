/* 16 functions from 0x02092CA0 to 0x020938B0 (main), found by ds-decomp. */
#include "common.h"
#include "sprite_manager.h"

typedef struct List_02092cec {
    void *head;
    void *tail;
    u32 unk8;
} List_02092cec;

extern u8 *data_02160110;
extern s32 data_02155c3c;
void linked_list_remove(void *, void *);
void func_0210c5dc(void *);

static inline void ClearList_02092cec(List_02092cec *list) {
    void *node;
    while ((node = list->head) != NULL) {
        linked_list_remove(list, node);
        if (node != NULL) {
            func_0210c5dc(node);
        }
    }
}
void *func_02093658(u16);
void func_02093444(u16);
void *func_0210c594(s32, s32);
void func_021167ac(void *, s32);
void func_020f5114(void *, s32);

extern u8 *data_02160a6c;
extern char data_02148754[];
extern char data_02148774[];
extern char data_02148794[];
extern char data_021487b8[];
extern char data_021487dc[];
extern char data_021487fc[];
extern char data_0214881c[];
extern char data_02148840[];
extern char data_02148864[];
extern s32 func_020bd490(s32, u8);
extern void func_020ddbcc(void);
extern void *func_020ddb90(u16);
extern void func_02005e80(void *, const char *, ...);
extern void *func_021092d8(void *);
extern s32 func_02092ab0(void *, u16);
extern void *func_0210cd20(void *, s32);
extern void func_021093b0(void *);
extern void func_021167f0(void *, void *);
extern void func_0210a4a0(void);
extern void func_020f4870(void);
extern void *func_0210a4cc(void);
extern s32 func_020f1ffc(void *, const char *, s32, void *);
extern void *func_0210a7b4(void);
extern s32 func_020f2104(void *, const char *, s32, void *);
extern void func_020f4860(void *);
#pragma push
#pragma optimization_level 4
#pragma opt_scheduling off

#pragma pop

void func_02093224(s32 filterValue) {
    /* Destroy sprite groups 10 through 21 whose filter field matches the requested value. */
    u16 groupIndex;
    for (groupIndex = 0; groupIndex < 0xc; groupIndex++) {
        u16 groupId = (u16)(groupIndex + 10);
        u8 *group = (u8 *)func_02093658(groupId);
        if (group != NULL && *(s32 *)(group + 8) == filterValue) {
            func_02093444(groupId);
        }
    }
}

/* Allocate a sprite group and initialize its intrusive quad list. */
void *func_02093278(void) {
    u8 *group = (u8 *)func_0210c594(UI_SPRITE_GROUP_BYTES, data_02155c3c);
    func_021167ac(group + UI_SPRITE_GROUP_QUADS, UI_GROUP_QUAD_LINK_OFFSET);
    return group;
}

/* Reposition a sprite group, preserving quad offsets and culling by the group origin. */
void func_020932a8(u16 groupId, s16 x, s16 y) {
    u8 *group = (u8 *)func_02093658(groupId);
    s16 oldX, oldY;
    u8 *quad;
    if (group == NULL) {
        return;
    }
    oldX = *(s16 *)(group + UI_SPRITE_GROUP_X);
    oldY = *(s16 *)(group + UI_SPRITE_GROUP_Y);
    *(s16 *)(group + UI_SPRITE_GROUP_X) = x;
    *(s16 *)(group + UI_SPRITE_GROUP_Y) = y;
    quad = *(u8 **)(group + UI_SPRITE_GROUP_QUADS);
    while (quad != NULL) {
        s16 offsetX = (s16)(oldX - *(s32 *)(quad + UI_GROUP_QUAD_X));
        s16 offsetY = (s16)(oldY - *(s32 *)(quad + UI_GROUP_QUAD_Y));
        *(s32 *)(quad + UI_GROUP_QUAD_X) = x - offsetX;
        *(s32 *)(quad + UI_GROUP_QUAD_Y) = y - offsetY;
        if (x > -64 && x < UI_GROUP_SCREEN_WIDTH && y > -32 && y < UI_GROUP_SCREEN_HEIGHT) {
            func_020f5114(quad, 1);
        } else {
            func_020f5114(quad, 0);
        }
        quad = *(u8 **)(quad + UI_GROUP_QUAD_NEXT);
    }
}

void func_02093358(u16 groupId, s16 deltaX, s16 deltaY) {
    /* Move a sprite group and update each quad's visibility against screen bounds. */
    u8 *group = (u8 *)func_02093658(groupId);
    u8 *quad;
    if (group == NULL) {
        return;
    }
    *(s16 *)(group + UI_SPRITE_GROUP_X) += deltaX;
    *(s16 *)(group + UI_SPRITE_GROUP_Y) += deltaY;
    quad = *(u8 **)(group + UI_SPRITE_GROUP_QUADS);
    if (quad == NULL) {
        return;
    }
    do {
        *(s32 *)(quad + UI_GROUP_QUAD_X) += deltaX;
        *(s32 *)(quad + UI_GROUP_QUAD_Y) += deltaY;
        func_020f5114(quad, 0);
        if (*(s32 *)(quad + UI_GROUP_QUAD_X) + *(u16 *)(quad + UI_GROUP_QUAD_WIDTH) > 0 && *(s32 *)(quad + UI_GROUP_QUAD_X) < UI_GROUP_SCREEN_WIDTH &&
            *(s32 *)(quad + UI_GROUP_QUAD_Y) + *(u16 *)(quad + UI_GROUP_QUAD_HEIGHT) > 0 && *(s32 *)(quad + UI_GROUP_QUAD_Y) < UI_GROUP_SCREEN_HEIGHT) {
            func_020f5114(quad, 1);
        } else {
            func_020f5114(quad, 0);
        }
        quad = *(u8 **)(quad + UI_GROUP_QUAD_NEXT);
    } while (quad != NULL);
}

void func_020f4f04(void *);
void *func_020935ec(void *, s32);
/* Set visibility directly on every quad in the sprite group. */
void func_02093424(u8 *spriteGroup, s32 visible) {
    u8 *quad = *(u8 **)(spriteGroup + UI_SPRITE_GROUP_QUADS);
    while (quad != NULL) {
        *(s32 *)(quad + SPRITE_VISIBLE) = visible;
        quad = *(u8 **)(quad + UI_GROUP_QUAD_NEXT);
    }
}

void func_02093444(u16 groupId) {
    /* Destroy every quad in the sprite group, then unlink and free the group. */
    u8 *group = (u8 *)func_02093658(groupId);
    if (group == NULL) {
        return;
    }
    while (*(void **)(group + UI_SPRITE_GROUP_QUADS) != NULL) {
        void *quad = *(void **)(group + UI_SPRITE_GROUP_QUADS);
        linked_list_remove(group + UI_SPRITE_GROUP_QUADS, quad);
        func_020f4f04(quad);
    }
    linked_list_remove(data_02160110 + 0x90, group);
    if (group != NULL) {
        func_0210c5dc(group);
    }
}

void func_020934ac(u8 *group) {
    /* Destroy the group's quads, then unlink and free the sprite group. */
    if (group == NULL) {
        return;
    }
    while (*(void **)(group + UI_SPRITE_GROUP_QUADS) != NULL) {
        void *quad = *(void **)(group + UI_SPRITE_GROUP_QUADS);
        linked_list_remove(group + UI_SPRITE_GROUP_QUADS, quad);
        func_020f4f04(quad);
    }
    linked_list_remove(data_02160110 + UI_SPRITE_GROUP_REGISTRY, group);
    if (group != NULL) {
        func_0210c5dc(group);
    }
}

/* Remove the quad with the requested ID from its sprite group and destroy it. */
void func_02093510(u8 *spriteGroup, s32 quadId) {
    void *quad = func_020935ec(spriteGroup, quadId);
    if (quad != NULL) {
        linked_list_remove(spriteGroup + UI_SPRITE_GROUP_QUADS, quad);
        func_020f4f04(quad);
    }
}

void func_0209353c(u16 groupId, s16 x, s16 y) {
    /* Reposition the group's quads, preserving offsets and culling by the group origin. */
    u8 *group = (u8 *)func_02093658(groupId);
    s16 oldX, oldY;
    u8 *quad;
    if (group == NULL) {
        return;
    }
    oldX = *(s16 *)(group + UI_SPRITE_GROUP_X);
    oldY = *(s16 *)(group + UI_SPRITE_GROUP_Y);
    *(s16 *)(group + UI_SPRITE_GROUP_X) = x;
    *(s16 *)(group + UI_SPRITE_GROUP_Y) = y;
    quad = *(u8 **)(group + UI_SPRITE_GROUP_QUADS);
    while (quad != NULL) {
        s16 offsetX = (s16)(oldX - *(s32 *)(quad + UI_GROUP_QUAD_X));
        s16 offsetY = (s16)(oldY - *(s32 *)(quad + UI_GROUP_QUAD_Y));
        *(s32 *)(quad + UI_GROUP_QUAD_X) = x - offsetX;
        *(s32 *)(quad + UI_GROUP_QUAD_Y) = y - offsetY;
        if (x > -64 && x < UI_GROUP_SCREEN_WIDTH && y > -32 && y < UI_GROUP_SCREEN_HEIGHT) {
            func_020f5114(quad, 1);
        } else {
            func_020f5114(quad, 0);
        }
        quad = *(u8 **)(quad + UI_GROUP_QUAD_NEXT);
    }
}

void *func_020935ec(void *spriteGroup, s32 quadId) {
    /* Find a quad by ID within a sprite group. */
    u8 *quad;
    if (spriteGroup == NULL) {
        return NULL;
    }
    quad = *(u8 **)((u8 *)spriteGroup + UI_SPRITE_GROUP_QUADS);
    while (quad != NULL) {
        if (*(s32 *)(quad + UI_GROUP_QUAD_ID) == quadId) {
            return quad;
        }
        quad = *(u8 **)(quad + UI_GROUP_QUAD_NEXT);
    }
    return NULL;
}

void *func_02092c1c(void);
void *func_02092c38(void);
u8 *func_02093624(s32 quadId) {
    /* Find a quad by ID in the global quad list. */
    u8 *quad = (u8 *)func_02092c1c();
    while (quad != NULL) {
        if (*(s32 *)(quad + 0x14) == quadId) {
            return quad;
        }
        quad = *(u8 **)(quad + 0x40);
    }
    return NULL;
}

void *func_02093658(u16 groupId) {
    /* Find a sprite group by ID in the global group registry. */
    u8 *group = (u8 *)func_02092c38();
    while (group != NULL) {
        if (*(u16 *)group == groupId) {
            return group;
        }
        group = *(u8 **)(group + 0x1c);
    }
    return NULL;
}

/* Set one quad's palette in a sprite group and refresh its packed OAM attributes. */
void func_0209368c(u16 groupId, s32 palette, s32 quadId) {
    u8 *group = (u8 *)func_02093658(groupId);
    u8 *quad;
    if (group == NULL) {
        return;
    }
    quad = *(u8 **)(group + UI_SPRITE_GROUP_QUADS);
    while (quad != NULL) {
        if (*(s32 *)(quad + UI_GROUP_QUAD_ID) == quadId) {
            u8 *sprite = *(u8 **)quad;
            *(s32 *)(sprite + UI_SPRITE_PALETTE) = palette;
            *(u32 *)sprite = (*(u32 *)(sprite + UI_SPRITE_OBJECT_MODE) << UI_SPRITE_OBJECT_MODE_SHIFT) | (*(u32 *)sprite & ~UI_SPRITE_OBJECT_MODE_MASK);
            *(u16 *)(sprite + UI_SPRITE_ATTRIBUTE_2) = (*(u16 *)(sprite + UI_SPRITE_ATTRIBUTE_2) & ~UI_SPRITE_PALETTE_MASK) | (palette << UI_SPRITE_PALETTE_SHIFT);
            return;
        }
        quad = *(u8 **)(quad + UI_GROUP_QUAD_NEXT);
    }
}

extern void *func_020f4d40(void *);
extern void *func_020f4c2c(void *);
extern void *func_020f4ec4(void);
extern s32 func_020f50bc(void *,void *,void *);
extern void func_021167f0(void *,void *);
