/* 33 functions from 0x02118234 to 0x021191F0 (main), found by ds-decomp. */
#include "common.h"
static inline s32 size_02118a54(s32 n) { switch(n) { case 1:return 0; case 2:return 1; case 4:return 2; case 8:return 3; case 16:return 4; case 32:return 5; default:return 0; } }
typedef CharacterGraphicsResource Unk02118A54;
typedef CharacterImageProxy Unk02118A54Out;
static inline void init_02118a54(Unk02118A54Out *p, u32 format, u32 zero, u32 type) { p->format=format; p->zero=zero; p->one=1; p->type=type; }
static inline s32 has_02118f24_data(u8 *p) { s32 r = 1; if (!*(void **)(p + 12)) r = 0; return r; }
static inline s32 has_02118f24_handle(u8 *p) { return *(s32 *)(p + 0x38) != -1; }

extern void func_02117df4(void *);
extern s32 func_02117d80(void *);
extern s32 func_02117d74(void *, void *);
extern u8 data_0216f234[16];
extern u8 data_0216f3d4[];
extern u8 data_0216f3d8[];
extern u8 data_0216f3c4[];
extern u8 data_0216f6c4[];
extern u32 data_0216f244[];
typedef struct {
    u32 w[6];
} S_02119150;

extern void func_02118234(void *);
extern void func_02118430(void *);

extern void func_02006dc4(void *, u32);
extern void func_0200439c(void);
extern void func_020043f8(void *, u32, u32);
extern void func_02004544(void);
extern void func_02003830(void *, u32, u32);
extern void func_02003894(void *, u32, u32);

#pragma opt_propagation off
/* Upload character graphics to the selected VRAM target and initialize its image proxy. */
void func_02118624(void *resource, u32 vramOffset, u32 target, void *imageProxy) {
    const Unk02118A54 *image = resource;
    Unk02118A54Out *proxy = imageProxy;
    u32 mapType = image->type;
    u32 zero = 0;
    s32 unusedWidthResult;

    switch (target) {
        case CHARACTER_GRAPHICS_TEXTURE:
            break;
        case CHARACTER_GRAPHICS_MAIN_OBJ:
            *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & 0xffcfffef) | mapType;
            break;
        case CHARACTER_GRAPHICS_SUB_OBJ:
            *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & 0xffcfffef) | mapType;
            break;
    }

    func_02006dc4(image->data, image->size);

    switch (target) {
        case CHARACTER_GRAPHICS_TEXTURE:
            func_0200439c();
            func_020043f8(image->data, vramOffset, image->size);
            func_02004544();
            break;
        case CHARACTER_GRAPHICS_MAIN_OBJ:
            func_02003830(image->data, vramOffset, image->size);
            break;
        case CHARACTER_GRAPHICS_SUB_OBJ:
            func_02003894(image->data, vramOffset, image->size);
            break;
    }

    if (image->type == 0) {
        s32 height = size_02118a54(image->height);
        s32 width = image->width;
        proxy->height = height;
        proxy->width = size_02118a54(width);
    } else {
        u32 height = ((volatile Unk02118A54 *)image)->height, width = image->width;
        proxy->height = height;
        proxy->width = width;
    }

    { u32 format = ((volatile Unk02118A54 *)image)->format, one = 1, type = image->type;
      proxy->format = format;
      proxy->zero = zero;
      proxy->one = one;
      proxy->type = type;
    }
    func_021185b0((s32 *)imageProxy, target, (s32)vramOffset);
}
/* Upload character graphics and record dimensions, format, and VRAM location in the image proxy. */
void func_0211883c(void *resource, u32 vramOffset, u32 target, void *imageProxy) {
    const CharacterGraphicsResource *image = resource;
    CharacterImageProxy *proxy = imageProxy;
    u32 mapType = image->type;
    u32 zero = 0;
    s32 unusedWidthResult;

    switch (target) {
        case CHARACTER_GRAPHICS_TEXTURE:
            break;
        case CHARACTER_GRAPHICS_MAIN_OBJ:
            *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & 0xffcfffef) | mapType;
            break;
        case CHARACTER_GRAPHICS_SUB_OBJ:
            *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & 0xffcfffef) | mapType;
            break;
    }

    func_02006dc4(image->data, image->size);

    switch (target) {
        case CHARACTER_GRAPHICS_TEXTURE:
            func_0200439c();
            func_020043f8(image->data, vramOffset, image->size);
            func_02004544();
            break;
        case CHARACTER_GRAPHICS_MAIN_OBJ:
            func_02003830(image->data, vramOffset, image->size);
            break;
        case CHARACTER_GRAPHICS_SUB_OBJ:
            func_02003894(image->data, vramOffset, image->size);
            break;
    }

    if (image->type == 0) {
        s32 height = size_02118a54(image->height);
        s32 width = image->width;
        proxy->height = height;
        proxy->width = size_02118a54(width);
    } else {
        u32 height = ((volatile CharacterGraphicsResource *)image)->height, width = image->width;
        proxy->height = height;
        proxy->width = width;
    }

    { u32 format = ((volatile CharacterGraphicsResource *)image)->format, one = 1, type = image->type;
      proxy->format = format;
      proxy->zero = zero;
      proxy->one = one;
      proxy->type = type;
    }
    func_021185b0((s32 *)imageProxy, target, (s32)vramOffset);
}
#pragma opt_propagation on
#pragma opt_propagation off
/* Flush character graphics and initialize proxy metadata without uploading VRAM. */
void func_02118a54(void *resource, u32 vramOffset, s32 target, void *imageProxy) {
    const CharacterGraphicsResource *image=resource;
    CharacterImageProxy *proxy=imageProxy;
    u32 mapType;
    u32 zero = 0;
    s32 unusedWidthResult;

    func_02006dc4(image->data, image->size);
    mapType = image->type;
    switch (target) {
        case CHARACTER_GRAPHICS_TEXTURE:
            break;
        case CHARACTER_GRAPHICS_MAIN_OBJ:
            *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & 0xffcfffef) | mapType;
            break;
        case CHARACTER_GRAPHICS_SUB_OBJ:
            *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & 0xffcfffef) | mapType;
            break;
    }
    if (image->type == 0) {
        s32 height = size_02118a54(image->height);
        s32 width=image->width;
        proxy->height=height;
        proxy->width=size_02118a54(width);
    } else {
        u32 height=((volatile CharacterGraphicsResource *)image)->height, width=image->width;
        proxy->height = height;
        proxy->width = width;
    }
    { u32 format=((volatile CharacterGraphicsResource *)image)->format, one=1, type=image->type;
    proxy->format = format;
    proxy->zero = zero;
    proxy->one = one;
    proxy->type = type;
    }
    func_021185b0((s32 *)imageProxy, target, (s32)vramOffset);
}
#pragma opt_propagation on
extern void func_02004138(void);
extern void func_02004180(void *,u32,u32);
extern void func_020041f0(void);
extern void func_020036b8(void *,u32,u32);
extern void func_020042e4(void);
extern void func_020042fc(void *,u32,u32);
extern void func_02004364(void);
extern void func_02003714(void *,u32,u32);
extern void func_02004588(void);
extern void func_020045bc(void *,u32,u32);
extern void func_0200462c(void);
extern void func_021185f4(void *,s32,u32);
/* Flush and upload palette data, then record its format and VRAM location in the proxy. */
void func_02118c14(u32 *palette, u32 vramOffset, s32 target, u32 *proxy) {
    void *data = (void *)palette[PALETTE_DATA_PIXELS]; u32 size = palette[PALETTE_DATA_SIZE];
    func_02006dc4(data, size);
    switch (target) {
    case PALETTE_TARGET_MAIN_OBJ:
        if (palette[PALETTE_DATA_EXTENDED]) { func_02004138(); func_02004180(data, vramOffset, size); func_020041f0(); }
        else func_020036b8(data, vramOffset, size);
        break;
    case PALETTE_TARGET_SUB_OBJ:
        if (palette[PALETTE_DATA_EXTENDED]) { func_020042e4(); func_020042fc(data, vramOffset, size); func_02004364(); }
        else func_02003714(data, vramOffset, size);
        break;
    case PALETTE_TARGET_TEXTURE:
        func_02004588(); func_020045bc(data, vramOffset, size); func_0200462c(); break;
    }
    { u32 format = ((volatile u32 *)palette)[PALETTE_DATA_FORMAT], extended = ((volatile u32 *)palette)[PALETTE_DATA_EXTENDED]; proxy[0] = format; proxy[1] = extended; }
    func_021185f4(proxy, target, vramOffset);
}

#pragma scheduling off
/* Upload packed palette blocks to their indexed VRAM slots and initialize the palette proxy. */
void func_02118d0c(u32 *__restrict palette, void *indexMap, u32 vramOffset, s32 target, u32 *paletteProxy) {
    u32 blockBytes = (palette[PALETTE_DATA_FORMAT] == PALETTE_FORMAT_16_COLORS) ? PALETTE_16_COLOR_BYTES : PALETTE_256_COLOR_BYTES;
    u32 blockCount = *(u16 *)indexMap;
    u32 sourceOffset;
    u32 sourceData;
    u32 destinationOffset;
    u16 block;

    for (block = 0; block < blockCount; block++) {
        u16 paletteIndex = (*(u16 **)((u8 *)indexMap + 4))[block];
        sourceData = palette[PALETTE_DATA_PIXELS];
        sourceOffset = blockBytes * block;
        destinationOffset = blockBytes * paletteIndex;
        func_02006dc4((void *)sourceData, palette[PALETTE_DATA_SIZE]);
        switch (target) {
        case PALETTE_TARGET_MAIN_OBJ:
            if (palette[PALETTE_DATA_EXTENDED]) {
                func_02004138();
                func_02004180((void *)(sourceData + sourceOffset), vramOffset + destinationOffset, blockBytes);
                func_020041f0();
            } else {
                func_020036b8((void *)(sourceData + sourceOffset), vramOffset + destinationOffset, blockBytes);
            }
            break;
        case PALETTE_TARGET_SUB_OBJ:
            if (palette[PALETTE_DATA_EXTENDED]) {
                func_020042e4();
                func_020042fc((void *)(sourceData + sourceOffset), vramOffset + destinationOffset, blockBytes);
                func_02004364();
            } else {
                func_02003714((void *)(sourceData + sourceOffset), vramOffset + destinationOffset, blockBytes);
            }
            break;
        case PALETTE_TARGET_TEXTURE:
            func_02004588();
            func_020045bc((void *)(sourceData + sourceOffset), vramOffset + destinationOffset, blockBytes);
            func_0200462c();
            break;
        }
    }
    {
        u32 format = palette[PALETTE_DATA_FORMAT], extended = palette[PALETTE_DATA_EXTENDED];
        paletteProxy[0] = format;
        paletteProxy[1] = extended;
    }
    func_021185f4(paletteProxy, target, vramOffset);
}
#pragma scheduling on
void func_02118e68(s32 *arg0) {
    s32 i;
    for (i = 0; i < 3; i++) {
        arg0[i] = -1;
    }
}

void func_02118e84(s32 *arg0, s32 arg1, s32 arg2) {
    arg0[arg1] = arg2;
}

s32 func_02118e8c(s32 *arg0, s32 arg1) {
    return arg0[arg1];
}

/* Set translation on an SRT cell transform and mark the component present. */
void func_02118e94(u8 *transform, u16 translationX, u16 translationY) {
    if (*(s32 *)transform == CELL_SRT_CONTROL_TYPE) {
        *(u16 *)(transform + CELL_SRT_TRANSLATION_X) = translationX;
        *(u16 *)(transform + CELL_SRT_TRANSLATION_Y) = translationY;
        *(u16 *)(transform + CELL_SRT_COMPONENT_FLAGS) |= CELL_SRT_HAS_TRANSLATION;
    }
}

void func_02118eb4(u8 *arg0, u16 arg1) {
    if (*(s32 *)arg0 == 1) {
        *(u16 *)(arg0 + 0x10) = arg1;
        *(u16 *)(arg0 + 0x12) |= 4;
    }
}

void func_02118ed0(u8 *arg0, u32 arg1, u32 arg2) {
    if (*(s32 *)arg0 == 1) {
        *(u32 *)(arg0 + 4) = arg1;
        *(u32 *)(arg0 + 8) = arg2;
        *(u16 *)(arg0 + 0x12) |= 2;
    }
}

extern void func_02118efc(void *);
extern void func_02008df0(s32, void *, s32);
extern void func_02117d9c(void *);
extern void func_0211a5fc(void *, s32, s32, s32, u32, s32, s32, s32);
extern void func_021190bc(void *, void *);
void func_02118eec(u32 *arg0, u32 arg1) {
    *arg0 = arg1;
    func_02118efc(arg0);
}

/* Reset the cell transform to unit scale with zero rotation and translation. */
void func_02118efc(void *transform) {
    u8 *transformBytes = (u8 *)transform;
    func_02008df0(0, transformBytes + 4, 0x18);
    *(s32 *)(transformBytes + 4) = 0x1000;
    *(s32 *)(transformBytes + 8) = 0x1000;
}

extern u8 *func_02117bd4(void *);
extern u32 func_021176b0(void *, u32);
extern void func_0211a7ec(s32, u32, u32);
#pragma opt_propagation off
void func_02118f24(void *animation) {
    /* Apply the current cell frame's transform and optional VRAM transfer range. */
    u8 *controller = animation, *frameContent, *cellBank, *transferTable;
    u32 contentKind;
    if (*(u16 *)(*(u8 **)(controller + CELL_ANIM_CURRENT_FRAME) + CELL_FRAME_DURATION) == 0) return;
    frameContent = func_02117bd4(controller);
    cellBank = *(u8 **)(controller + CELL_ANIM_BANK);
    *(u32 *)(controller + CELL_ANIM_CURRENT_CELL) = func_021176b0(cellBank, *(u16 *)frameContent);
    contentKind = *(u32 *)(*(u8 **)(controller + CELL_ANIM_SEQUENCE) + 4) & 255;
    func_02118eec((u32 *)(controller + CELL_ANIM_TRANSFORM), 1);
    if (contentKind != 0) {
        if (contentKind == 2)
            ((void (*)(u8 *, s32, s32))func_02118e94)(controller + CELL_ANIM_TRANSFORM, *(s16 *)(frameContent + 4), *(s16 *)(frameContent + 6));
        else {
            func_02118ed0(controller + CELL_ANIM_TRANSFORM, *(u32 *)(frameContent + 4), *(u32 *)(frameContent + 8));
            func_02118eb4(controller + CELL_ANIM_TRANSFORM, *(u16 *)(frameContent + 2));
            ((void (*)(u8 *, s32, s32))func_02118e94)(controller + CELL_ANIM_TRANSFORM, *(s16 *)(frameContent + 12), *(s16 *)(frameContent + 14));
        }
    }
    transferTable = *(u8 **)(cellBank + 12);
    if (has_02118f24_data(cellBank)) {
        if (has_02118f24_handle(controller)) {
            u32 *transferRange = (u32 *)(*(u8 **)(transferTable + 4) + *(u16 *)frameContent * 8);
            func_0211a7ec(*(volatile s32 *)(controller + CELL_ANIM_TRANSFER_HANDLE), transferRange[0], transferRange[1]);
        }
    }
}
#pragma opt_propagation on
/* Initialize cell animation without a VRAM transfer handle and apply its first sequence frame. */
void func_02119000(u8 *animationStorage, void *sequence, void *cellBank) {
    u8 *animation = animationStorage;
    *(void **)(animation + CELL_ANIM_BANK) = cellBank;
    *(s32 *)(animation + CELL_ANIM_TRANSFER_HANDLE) = -1;
    func_02118eec((u32 *)(animation + CELL_ANIM_TRANSFORM), 1);
    func_02117d9c(animation);
    func_021190bc(animation, sequence);
}

/* Initialize a cell animation, its VRAM transfer destinations, and its starting sequence. */
void func_0211903c(u8 *animation, void *sequence, u8 *cellBank, void *transferHandle, s32 textureDestination, s32 mainObjDestination, s32 subObjDestination, s32 objSource, s32 textureSource, s32 sourceBytes) {
    func_0211a5fc(transferHandle, textureDestination, mainObjDestination, subObjDestination, **(u32 **)(cellBank + 0xc), objSource, textureSource, sourceBytes);
    *(void **)(animation + CELL_ANIM_BANK) = cellBank;
    *(void **)(animation + CELL_ANIM_TRANSFER_HANDLE) = transferHandle;
    func_02118eec((u32 *)(animation + CELL_ANIM_TRANSFORM), 1);
    func_02117d9c(animation);
    func_021190bc(animation, sequence);
}

extern void func_02117e4c(void *, void *);
extern void func_02118f24(void *);
void func_021190bc(void *arg0, void *arg1) {
    func_02117e4c(arg0, arg1);
    func_02118f24(arg0);
}

void func_021190d4(u8 *animation, u32 sequence)
{
  /* Switch cell-animation sequences, preserving the frame index when it remains valid. */
  void *frameIndex = func_02117d80(animation);
  *((u32 *) (animation - -CELL_ANIM_SEQUENCE)) = sequence;
  if (func_02117d74(animation, frameIndex) == 0)
  {
    func_02117df4(animation);
  }
  func_02118f24(animation);
}

extern s32 func_02117be0(void *);
extern void func_02008df0(s32, void *, s32);
extern void func_02117d9c(void *);
extern void func_0211a5fc(void *, s32, s32, s32, u32, s32, s32, s32);
/* Apply the cell animation's current frame when advancing it changes frames. */
void func_02119110(void *animation) {
    if (func_02117be0(animation) != 0) {
        func_02118f24(animation);
    }
}

/* Restart playback from the sequence's starting frame and apply that cell. */
void func_02119130(u8 *animation) {
    func_02117df4(animation);
    *(u32 *)(animation + CELL_ANIM_PLAYING) = 1;
    func_02118f24(animation);
}

#pragma optimization_level 3
/* Reset the current 2D matrix stack slot, or only its translation in translation-only mode. */
void func_02119150(void) {
    u32 stackIndex = *(u32 *)(data_0216f234 + 0xc);
    if (*(u32 *)(data_0216f234 + 4) != 0) {
        *(u32 *)(data_0216f3d4 + stackIndex * 0x18) = 0;
        *(u32 *)(data_0216f3d8 + stackIndex * 0x18) = 0;
    } else {
        Affine2DWords *matrix = &((Affine2DWords *)data_0216f3c4)[stackIndex];
        matrix->w[0] = 0x1000;
        matrix->w[1] = 0;
        matrix->w[2] = 0;
        matrix->w[3] = 0x1000;
        matrix->w[4] = 0;
        matrix->w[5] = 0;
        ((Affine2DWords *)data_0216f6c4)[stackIndex] = *matrix;
    }
    data_0216f244[stackIndex] = 0;
}
#pragma optimization_level 4
