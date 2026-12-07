/* 32 functions from 0x02106928 to 0x021078D0 (main), found by ds-decomp. */
#include "common.h"
#include "screen_texture.h"
#include "gx_registers.h"
#include "quad_renderer.h"
#include "card_transfer.h"

typedef AnimatedOverlayQuad UnkNode_02106aa0;

typedef struct UnkStruct_02106928 {
    void (*unk00)(void);
    s32 unk04;
    u8 unk08[0xC];
    void (*drawCallback)(void);
    s32 unk18;
    u8 unk1c[0xC];
    u8 resourceList[0xC];
    UnkNode_02106aa0 *quadListHead;
    u8 unk38[0x8];
} UnkStruct_02106928;

extern u32 data_02155968;
extern u32 data_02155c3c;
extern UnkStruct_02106928 *data_02161064;
extern u8 *data_02161068;
extern u8 data_02161088[28];
extern u32 *data_02161070[];

extern void func_0200fa3c(u16);
extern void *func_0210c594(s32, u32);
extern void func_0210d9e4(void *);
extern void func_021167ac(void *, s32);
extern void func_021167f0(void *, void *);
extern void func_02106aa0(void);
extern void func_02106b18(void);
extern void func_02118234(void *);
extern void func_02118570(void *);
extern void *func_0203be60(void *, void *, void *);
extern void func_0210c5dc(void *);
extern void linked_list_remove(void *, void *);
extern void func_0200f858(void);
extern u32 func_02005df8(void);
extern void func_021071fc(void);
extern void func_021098ac(void *);
extern void func_02005e80(char *, char *, ...);
extern void func_0210701c(u16);
extern void func_0201064c(void *);
extern void func_0210721c(void);
extern u32 data_0216106c;
extern void func_02117f54(u32, u32, u32, u32);
extern void func_02118008(u32, u32, u32, u32);
extern void func_020105e0(u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern s32 func_020106a0(void);
extern s32 func_020106ac(void);
extern char data_02155974[];
extern char data_0215597c[];
extern void *func_0210ad14(void *, void *, void *);
extern s32 func_0210ab44(void **, char *, s32 *);
extern s32 func_021177fc(void *, void **);
extern s32 func_02117878(void *, void **);

/* Initialize the animated overlay's update/draw tasks and resource and quad lists. */
void func_02106928(void) {
    if (data_02161064 != NULL) {
        return;
    }
    data_02161064 = func_0210c594(0x40, data_02155c3c);
    data_02161064->unk00 = func_02106aa0;
    data_02161064->unk04 = 0x3f3;
    func_0210d9e4(data_02161064);
    data_02161064->drawCallback = func_02106b18;
    data_02161064->unk18 = 0x3f3;
    func_0210d9e4(&data_02161064->drawCallback);
    func_021167ac(&data_02161064->resourceList, 8);
    func_021167ac(&data_02161064->quadListHead, 0x2c);
}

extern void func_0210eb80(void *);
extern void func_0210da14(void *);
/* Release texture resources and animated quads, then unregister both renderer callbacks. */
void func_021069c4(void) {
    if (data_02161064 == NULL) {
        return;
    }
    while (*(void **)data_02161064->resourceList != NULL) {
        void *resourceNode = *(void **)data_02161064->resourceList;
        linked_list_remove(data_02161064->resourceList, resourceNode);
        func_0210eb80(*(void **)resourceNode);
        if (*(void **)resourceNode != NULL) {
            func_0210c5dc(*(void **)resourceNode);
            *(void **)resourceNode = NULL;
        }
        if (resourceNode != NULL) {
            func_0210c5dc(resourceNode);
        }
    }
    while (data_02161064->quadListHead != NULL) {
        void *quadNode = data_02161064->quadListHead;
        linked_list_remove(&data_02161064->quadListHead, quadNode);
        if (quadNode != NULL) {
            func_0210c5dc(quadNode);
        }
    }
    func_0210da14(data_02161064);
    func_0210da14(&data_02161064->drawCallback);
    if (data_02161064 != NULL) {
        func_0210c5dc(data_02161064);
        data_02161064 = NULL;
    }
}

/* Advance the position and dimensions of every animated overlay quad. */
void func_02106aa0(void) {
    AnimatedOverlayQuad *quad = data_02161064->quadListHead;
    while (quad != NULL) {
        quad->x += (s16)quad->deltaX;
        quad->y += (s16)quad->deltaY;
        quad->width += (s16)quad->deltaWidth;
        quad->height += (s16)quad->deltaHeight;
        quad = quad->next;
    }
}

/* Draw visible animated overlay quads with nonzero alpha and display dimensions. */
void func_02106b18(void) {
    UnkNode_02106aa0 *quad;
    s16 descriptor[10];

    quad = data_02161064->quadListHead;
    if (quad == NULL) {
        return;
    }
    do {
        if (quad->unk02 != 0 && quad->unk26 != 0 && quad->width != 0 && quad->height != 0) {
            *(volatile u32 *)QUAD_GX_POLYGON_ATTR = (u32)(quad->unk26 << 16) | QUAD_POLYGON_CULL_NONE;
            func_0210701c(quad->unk03);
            descriptor[QUAD_DESC_FLAGS] = QUAD_DESC_EXPLICIT_DISPLAY_SIZE;
            descriptor[QUAD_DESC_TEXTURE_X] = quad->unk04;
            descriptor[QUAD_DESC_TEXTURE_Y] = quad->unk06;
            descriptor[QUAD_DESC_TEXTURE_WIDTH] = quad->unk08;
            descriptor[QUAD_DESC_TEXTURE_HEIGHT] = quad->unk0a;
            descriptor[QUAD_DESC_POSITION_X] = quad->x;
            descriptor[QUAD_DESC_POSITION_Y] = quad->y;
            descriptor[QUAD_DESC_POSITION_Z] = quad->unk24;
            descriptor[QUAD_DESC_DISPLAY_WIDTH] = quad->width;
            descriptor[QUAD_DESC_DISPLAY_HEIGHT] = quad->height;
            func_021098ac(descriptor);
        }
        quad = quad->next;
    } while (quad != NULL);
}

void func_02106bec(s16 *descriptor) {
    /* Create a visible animated overlay quad from its texture, bounds, depth, alpha and ID. */
    UnkNode_02106aa0 *quad;
    if (data_02161064 == NULL) {
        return;
    }
    quad = func_0210c594(0x34, data_02155c3c);
    quad->unk03 = descriptor[OVERLAY_QUAD_TEXTURE];
    quad->unk04 = descriptor[OVERLAY_QUAD_TEXTURE_X];
    quad->unk06 = descriptor[OVERLAY_QUAD_TEXTURE_Y];
    quad->unk08 = descriptor[OVERLAY_QUAD_TEXTURE_WIDTH];
    quad->unk0a = descriptor[OVERLAY_QUAD_TEXTURE_HEIGHT];
    quad->x = descriptor[OVERLAY_QUAD_X];
    quad->y = descriptor[OVERLAY_QUAD_Y];
    quad->width = descriptor[OVERLAY_QUAD_WIDTH];
    quad->height = descriptor[OVERLAY_QUAD_HEIGHT];
    quad->unk24 = descriptor[OVERLAY_QUAD_Z] + OVERLAY_QUAD_DEPTH_BIAS;
    quad->unk26 = descriptor[OVERLAY_QUAD_ALPHA];
    quad->unk00 = descriptor[OVERLAY_QUAD_ID];
    quad->unk02 = 1;
    func_021167f0(&data_02161064->quadListHead, quad);
}

AnimatedOverlayQuad *func_02106c9c(u16 quadId) {
    /* Find the first animated overlay quad with the requested caller-supplied ID. */
    AnimatedOverlayQuad *quad;
    if (data_02161064 == NULL) {
        return NULL;
    }
    quad = data_02161064->quadListHead;
    while (quad != NULL) {
        if (*(u16 *)quad == quadId) {
            return quad;
        }
        quad = quad->next;
    }
    return NULL;
}

extern char data_02155950[];
extern char data_02155960[];
extern char data_02155964[];
extern void *func_021092d8(void *);
extern s32 func_020f685c(void *, s32);
extern s32 func_02109444(void *);
extern char *func_020f68bc(void *, void *);
extern void func_021093b0(void *);
extern void *func_02106f6c(void *, u16);
/* Find and load a screen texture using paths and DS dimension codes from CSV. */
u8 func_02106ce4(u16 textureId) {
    char texturePath[0x40];
    char palettePath[0x40];
    u8 found = 0;
    s32 *config = NULL;
    void *csv = func_021092d8(data_02155950);

    if (csv != NULL) {
        do {
            if (textureId == func_020f685c(csv, 0)) {
                found = 1;
                break;
            }
        } while (func_02109444(csv) != 0);

        if (found != 0) {
            char *field;
            config = (s32 *)func_0210c594(SCREEN_TEXTURE_CONFIG_SIZE, data_02155c3c);

            field = func_020f68bc(csv, data_02155960);
            if (field[0] != '!') {
                func_02005e80(texturePath, field);
                *(char **)&config[SCREEN_TEXTURE_PATH] = texturePath;
            } else {
                found = 0;
            }

            field = func_020f68bc(csv, data_02155964);
            if (field[0] != '!') {
                func_02005e80(palettePath, field);
                *(char **)&config[SCREEN_TEXTURE_PALETTE_PATH] = palettePath;
            } else {
                found = 0;
            }

            switch (func_020f685c(csv, 0)) {
                case 8:     config[SCREEN_TEXTURE_WIDTH] = 0; break;
                case 16:    config[SCREEN_TEXTURE_WIDTH] = 1; break;
                case 32:    config[SCREEN_TEXTURE_WIDTH] = 2; break;
                case 64:    config[SCREEN_TEXTURE_WIDTH] = 3; break;
                case 128:   config[SCREEN_TEXTURE_WIDTH] = 4; break;
                case 256:   config[SCREEN_TEXTURE_WIDTH] = 5; break;
                case 512:   config[SCREEN_TEXTURE_WIDTH] = 6; break;
                case 1024:  config[SCREEN_TEXTURE_WIDTH] = 7; break;
                default:    found = 0;  break;
            }

            switch (func_020f685c(csv, 0)) {
                case 8:     config[SCREEN_TEXTURE_HEIGHT] = 0; break;
                case 16:    config[SCREEN_TEXTURE_HEIGHT] = 1; break;
                case 32:    config[SCREEN_TEXTURE_HEIGHT] = 2; break;
                case 64:    config[SCREEN_TEXTURE_HEIGHT] = 3; break;
                case 128:   config[SCREEN_TEXTURE_HEIGHT] = 4; break;
                case 256:   config[SCREEN_TEXTURE_HEIGHT] = 5; break;
                case 512:   config[SCREEN_TEXTURE_HEIGHT] = 6; break;
                case 1024:  config[SCREEN_TEXTURE_HEIGHT] = 7; break;
                default:    found = 0;  break;
            }

            config[SCREEN_TEXTURE_UNK_10] = func_020f685c(csv, 0);
        }

        func_021093b0(csv);
    }

    if (found != 0) {
        found = (u8)func_02106f6c(config, textureId);
    }
    return found;
}

/* Load a texture/palette resource and register it under the supplied texture ID. */
void *func_02106f6c(void *config, u16 textureId) {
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
        func_021167f0(&data_02161064->resourceList, node);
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

void func_0210701c(u16 textureId) {
    UnkStruct_02106928 *renderer;
    u8 *node;

    /* Bind the renderer texture with this ID and reset vertex color to white. */
    renderer = data_02161064;
    if (renderer == NULL) return;
    node = *(u8 **)renderer->resourceList;
    if (node == NULL) return;
    for (;;) {
        if (*(u16 *)(node + TEXTURE_RESOURCE_NODE_ID) == textureId) {
            u8 *texture = *(u8 **)node;
            *(volatile u32 *)FIELD_TEXTURE_IMAGE_PORT = (*(u32 *)(texture + TEXTURE_RESOURCE_VRAM_OFFSET) >> 3) | (*(u32 *)(texture + TEXTURE_RESOURCE_FORMAT) << 26) |
                                          FIELD_TEXTURE_TRANSFORM_TEXCOORD | (*(u32 *)(texture + TEXTURE_RESOURCE_WIDTH_SHIFT) << 20) |
                                          (*(u32 *)(texture + TEXTURE_RESOURCE_HEIGHT_SHIFT) << 23) | FIELD_TEXTURE_COLOR_ZERO_TRANSPARENT;
            *(volatile u32 *)FIELD_TEXTURE_PALETTE_PORT = *(u32 *)(texture + TEXTURE_PALETTE_VRAM_OFFSET) >> (4 - (*(u32 *)(texture + TEXTURE_RESOURCE_FORMAT) == FIELD_TEXTURE_FORMAT_FOUR_COLOR));
            *(volatile u32 *)FIELD_TEXTURE_COLOR_PORT = FIELD_TEXTURE_COLOR_WHITE;
            return;
        }
        node = *(u8 **)(node + TEXTURE_RESOURCE_NODE_NEXT);
        if (node == NULL) return;
    }
}

void func_021070c4(void) {
    /* Allocate the overlay rectangle registry and initialize its empty intrusive list. */
    data_02161068 = func_0210c594(OVERLAY_RECTANGLE_REGISTRY_BYTES, data_02155c3c);
    func_021167ac(data_02161068 + OVERLAY_RECTANGLE_LIST, OVERLAY_RECTANGLE_LINK_OFFSET);
    data_02161068[0] = 0;
}

void func_02107104(void) {
    /* Remove and free every rectangle, then release the rectangle registry. */
    while (*(void **)(data_02161068 + OVERLAY_RECTANGLE_LIST) != NULL) {
        void *rectangle = *(void **)(data_02161068 + OVERLAY_RECTANGLE_LIST);
        linked_list_remove(data_02161068 + OVERLAY_RECTANGLE_LIST, rectangle);
        if (rectangle != NULL) {
            func_0210c5dc(rectangle);
        }
    }
    if (data_02161068 != NULL) {
        func_0210c5dc(data_02161068);
        data_02161068 = NULL;
    }
}

void func_02107168(s32 x, s32 y, s32 width, s32 height, s32 id) {
    /* Append rectangle bounds and a caller-supplied ID to the overlay registry. */
    OverlayRectangle *rectangle = (OverlayRectangle *)func_0210c594(OVERLAY_RECTANGLE_RECORD_BYTES, data_02155c3c);
    rectangle->left = x;
    rectangle->right = x + width;
    rectangle->top = y;
    rectangle->bottom = y + height;
    rectangle->id = id;
    func_021167f0(data_02161068 + OVERLAY_RECTANGLE_LIST, rectangle);
}

/* Initialize card access, reserve a lock ID, and configure backup storage while locked. */
void func_021071cc(void *backupType) {
    func_0200f858();
    data_02155968 = func_02005df8();
    func_021071fc();
    func_0201064c(backupType);
    func_0210721c();
}

void func_021071fc(void) {
    /* Acquire the backup card lock using the reserved owner ID. */
    func_0200fa3c((u16)data_02155968);
}

extern void func_0200fa4c(u16);
/* Release backup storage ownership using the game's reserved card lock ID. */
void func_0210721c(void) {
    func_0200fa4c((u16)data_02155968);
}

s32 func_0210723c(void) {
    /* Test backup access by reading one byte and waiting for completion. */
    u8 probeByte = 0;
    s32 result;
    func_021071fc();
    func_020105e0(0, (u32)&probeByte, 1, 0, 0, 1, CARD_COMMAND_READ, 1, CARD_TRANSFER_READ);
    result = func_020106a0();
    func_0210721c();
    return result;
}

u32 func_02107294(void) {
    /* Poll asynchronous backup I/O and unlock backup access once it completes. */
    if (data_0216106c != 0) {
        if (func_020106ac() != 0) {
            data_0216106c = 0;
            func_0210721c();
        }
    }
    return data_0216106c;
}

/* Lock backup access and start an asynchronous write with readback verification. */
void func_021072d0(u32 backupOffset, u32 sourceAddress, u32 byteCount) {
    func_021071fc();
    data_0216106c = 1;
    func_020105e0(sourceAddress, backupOffset, byteCount, 0, 0, 1, 8, 10, CARD_TRANSFER_WRITE_VERIFY);
}

/* Lock backup access and start an asynchronous read into the destination buffer. */
void func_02107334(u32 backupOffset, u32 destinationAddress, u32 byteCount) {
    func_021071fc();
    data_0216106c = 1;
    func_020105e0(backupOffset, destinationAddress, byteCount, 0, 0, 1, CARD_COMMAND_READ, 1, CARD_TRANSFER_READ);
}

extern char data_0215596c[];
extern void func_02005e80(char *, char *, ...);
extern void *func_0210aa5c(u32 *, char *, u32 *);
void *func_02107390(void) {
    /* Allocate an empty container for background files and their decoded resource blocks. */
    ScreenBackgroundResource *resource = (ScreenBackgroundResource *)func_0210c594(sizeof(ScreenBackgroundResource), data_02155c3c);
    resource->paletteFile = 0;
    resource->characterFile = 0;
    resource->screenFile = 0;
    resource->screenData = 0;
    resource->characterData = 0;
    resource->paletteData = 0;
    resource->characterPosition = 0;
    resource->paletteCompression = 0;
    return resource;
}

void func_021073d0(ScreenBackgroundResource *resource) {
    /* Free the palette, character and screen files, then their resource container. */
    if (resource == NULL) {
        return;
    }
    if (resource->paletteFile != NULL) {
        func_0210c5dc(resource->paletteFile);
        resource->paletteFile = NULL;
    }
    if (resource->characterFile != NULL) {
        func_0210c5dc(resource->characterFile);
        resource->characterFile = NULL;
    }
    if (resource->screenFile != NULL) {
        func_0210c5dc(resource->screenFile);
        resource->screenFile = NULL;
    }
    if (resource != NULL) {
        func_0210c5dc(resource);
    }
}

/* Load the named NSCR file and retain its allocation and decoded screen data. */
s32 func_02107438(u8 *backgroundResource, char *baseName) {
    char filePath[SCREEN_MAP_PATH_CAPACITY];
    u32 fileSize;
    u32 screenData = 0;
    void *screenFile;
    func_02005e80(filePath, data_0215596c, baseName);
    screenFile = func_0210aa5c(&screenData, filePath, &fileSize);
    if (screenFile == NULL) {
        return 0;
    }
    *(void **)(backgroundResource + SCREEN_MAP_FILE) = screenFile;
    *(u32 *)(backgroundResource + SCREEN_MAP_DATA) = screenData;
    return 1;
}

/* Load an NCGR file and retain its character data and optional position metadata. */
BOOL func_02107494(u8 *resource, char *basePath) {
    char path[SCREEN_CHARACTER_PATH_CAPACITY];
    u32 fileBytes;
    void *characterData = NULL;
    void *positionData = NULL;
    void *file;

    func_02005e80(path, data_02155974, basePath);
    file = func_0210ad14(&characterData, path, &fileBytes);
    if (file == NULL) {
        return 0;
    }
    if (func_021177fc(file, &positionData) == 0) {
        positionData = NULL;
    }
    *(void **)(resource + SCREEN_CHARACTER_FILE) = file;
    *(void **)(resource + SCREEN_CHARACTER_DATA) = characterData;
    *(void **)(resource + SCREEN_CHARACTER_POSITION) = positionData;
    return 1;
}

/* Load an NCLR palette and retain its optional palette-compression metadata. */
BOOL func_02107514(u8 *resource, char *basePath) {
    char path[SCREEN_PALETTE_PATH_CAPACITY];
    u32 fileSize;
    void *paletteData = NULL;
    void *compressionInfo = NULL;
    void *file;

    func_02005e80(path, data_0215597c, basePath);
    file = (void *)func_0210ab44(&paletteData, path, &fileSize);
    if (file == NULL) {
        return 0;
    }
    if (func_02117878(file, &compressionInfo) == 0) {
        compressionInfo = NULL;
    }
    *(void **)(resource + SCREEN_PALETTE_FILE) = file;
    *(void **)(resource + SCREEN_PALETTE_DATA) = paletteData;
    *(void **)(resource + SCREEN_PALETTE_COMPRESSION) = compressionInfo;
    return 1;
}

BOOL func_02107594(u8 *resource, char *screenPath, char *characterPath, char *palettePath) {
    /* Load the screen map and any requested character and palette resources. */
    if (!func_02107438(resource, screenPath)) {
        return 0;
    }
    if (characterPath != NULL) {
        if (!func_02107494(resource, characterPath)) {
            return 0;
        }
    }
    if (palettePath != NULL) {
        if (!func_02107514(resource, palettePath)) {
            return 0;
        }
    }
    return 1;
}

/* Clear the selected engine's background transform registration and free its allocation. */
void func_021075fc(void *transformAllocation, s32 engine) {
    if (engine != 0) {
        if (engine == 1) {
            data_02161070[5] = NULL;
        }
    } else {
        data_02161070[0] = NULL;
    }
    if (transformAllocation != NULL) {
        func_0210c5dc(transformAllocation);
    }
}

extern void func_02002880(void *, void *, u32, u32, u32, u32);
void func_0210763c(void) {
    /* Upload dirty affine transforms for both engines, then clear their pending flags. */
    if (data_02161070[BG_AFFINE_MAIN_BG2_SLOT] != NULL && data_02161070[BG_AFFINE_MAIN_BG2_SLOT][BG_AFFINE_DIRTY_WORD] != 0) {
        func_02002880((void *)GX_REG_BG2PA, data_02161070[BG_AFFINE_MAIN_BG2_SLOT], data_02161070[BG_AFFINE_MAIN_BG2_SLOT][BG_AFFINE_CENTER_X_WORD], data_02161070[BG_AFFINE_MAIN_BG2_SLOT][BG_AFFINE_CENTER_Y_WORD], data_02161070[BG_AFFINE_MAIN_BG2_SLOT][BG_AFFINE_ORIGIN_X_WORD], data_02161070[BG_AFFINE_MAIN_BG2_SLOT][BG_AFFINE_ORIGIN_Y_WORD]);
    }
    if (data_02161070[BG_AFFINE_MAIN_BG3_SLOT] != NULL && data_02161070[BG_AFFINE_MAIN_BG3_SLOT][BG_AFFINE_DIRTY_WORD] != 0) {
        func_02002880((void *)GX_REG_BG3PA, data_02161070[BG_AFFINE_MAIN_BG3_SLOT], data_02161070[BG_AFFINE_MAIN_BG3_SLOT][BG_AFFINE_CENTER_X_WORD], data_02161070[BG_AFFINE_MAIN_BG3_SLOT][BG_AFFINE_CENTER_Y_WORD], data_02161070[BG_AFFINE_MAIN_BG3_SLOT][BG_AFFINE_ORIGIN_X_WORD], data_02161070[BG_AFFINE_MAIN_BG3_SLOT][BG_AFFINE_ORIGIN_Y_WORD]);
    }
    if (data_02161070[BG_AFFINE_SUB_BG2_SLOT] != NULL && data_02161070[BG_AFFINE_SUB_BG2_SLOT][BG_AFFINE_DIRTY_WORD] != 0) {
        func_02002880((void *)GXS_REG_BG2PA, data_02161070[BG_AFFINE_SUB_BG2_SLOT], data_02161070[BG_AFFINE_SUB_BG2_SLOT][BG_AFFINE_CENTER_X_WORD], data_02161070[BG_AFFINE_SUB_BG2_SLOT][BG_AFFINE_CENTER_Y_WORD], data_02161070[BG_AFFINE_SUB_BG2_SLOT][BG_AFFINE_ORIGIN_X_WORD], data_02161070[BG_AFFINE_SUB_BG2_SLOT][BG_AFFINE_ORIGIN_Y_WORD]);
    }
    if (data_02161070[BG_AFFINE_SUB_BG3_SLOT] != NULL && data_02161070[BG_AFFINE_SUB_BG3_SLOT][BG_AFFINE_DIRTY_WORD] != 0) {
        func_02002880((void *)GXS_REG_BG3PA, data_02161070[BG_AFFINE_SUB_BG3_SLOT], data_02161070[BG_AFFINE_SUB_BG3_SLOT][BG_AFFINE_CENTER_X_WORD], data_02161070[BG_AFFINE_SUB_BG3_SLOT][BG_AFFINE_CENTER_Y_WORD], data_02161070[BG_AFFINE_SUB_BG3_SLOT][BG_AFFINE_ORIGIN_X_WORD], data_02161070[BG_AFFINE_SUB_BG3_SLOT][BG_AFFINE_ORIGIN_Y_WORD]);
    }
    if (data_02161070[BG_AFFINE_MAIN_BG2_SLOT] != NULL) {
        data_02161070[BG_AFFINE_MAIN_BG2_SLOT][BG_AFFINE_DIRTY_WORD] = 0;
    }
    if (data_02161070[BG_AFFINE_MAIN_BG3_SLOT] != NULL) {
        data_02161070[BG_AFFINE_MAIN_BG3_SLOT][BG_AFFINE_DIRTY_WORD] = 0;
    }
    if (data_02161070[BG_AFFINE_SUB_BG2_SLOT] != NULL) {
        data_02161070[BG_AFFINE_SUB_BG2_SLOT][BG_AFFINE_DIRTY_WORD] = 0;
    }
    if (data_02161070[BG_AFFINE_SUB_BG3_SLOT] != NULL) {
        data_02161070[BG_AFFINE_SUB_BG3_SLOT][BG_AFFINE_DIRTY_WORD] = 0;
    }
}

void func_02107774(void) {
    /* Upload available BG2 and BG3 scroll coordinates to the sub display engine. */
    u32 *scroll = data_02161070[BG_SCROLL_SUB_BG2_SLOT];
    if (scroll != NULL) {
        *(volatile u32 *)GXS_REG_BG2_OFFSET = (scroll[0] & GX_BG_SCROLL_MASK) | ((scroll[1] << GX_BG_SCROLL_Y_SHIFT) & GX_BG_SCROLL_Y_MASK);
    }
    scroll = data_02161070[BG_SCROLL_SUB_BG3_SLOT];
    if (scroll != NULL) {
        *(volatile u32 *)GXS_REG_BG3_OFFSET = (scroll[0] & GX_BG_SCROLL_MASK) | ((scroll[1] << GX_BG_SCROLL_Y_SHIFT) & GX_BG_SCROLL_Y_MASK);
    }
}

/* Reserve all 128 sprite entries and 32 affine matrices for this OAM manager's bank. */
void func_021077f0(u32 manager, u32 bank) {
    func_02117f54(manager, 0, 0x7f, bank);
    ((void (*)(u32, u32, u32))func_02118008)(manager, 0, 0x1f);
}

/* Upload the renderer's OAM range twice, then reset its sprite and affine allocation cursors. */
void func_02107820(void) {
    func_02118234(data_02161088);
    func_02118570(data_02161088);
}

extern u8 data_021610a4[28];
void func_02107840(void) {
    /* Upload the sub-engine OAM ranges twice, then reset their allocation state. */
    func_02118234(data_021610a4);
    func_02118570(data_021610a4);
}

extern u32 *data_02161070[];
#pragma push
#pragma opt_lifetimes on
