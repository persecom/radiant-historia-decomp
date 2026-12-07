/* 28 functions from 0x0211A178 to 0x0211B0E8 (main), found by ds-decomp. */
#include "common.h"
#include "gx_registers.h"
#include "screen_blit.h"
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

#pragma push
#pragma opt_propagation off

#pragma opt_propagation off

#pragma opt_propagation on

#pragma push
#pragma opt_loop_invariants off
#pragma opt_propagation off

#pragma opt_propagation on
#pragma pop

void func_0211ab04(u32 arg0) {
    data_021701d8[2] = arg0;
}

void func_0211ab14(void) {
    data_021701d8[1] = 0;
}

void func_0211ab28(u32 arg0) {
    data_02155ed0[0] = arg0;
}

extern u32 data_02155ed0[4];
u32 func_0211ab38(void) {
    return data_02155ed0[0];
}

extern void func_0211a8ac(void *, void *, void *, void *, s32 *);
extern u16 data_02144d84[][4];
extern u16 data_02144d6c[][4];
#pragma push
#pragma opt_lifetimes off
void func_0211ab48(s32 x, s32 y, s32 z, const u32 *oam, void *textureInfo, void *imageAddress, void *paletteAddress) {
    /* Render an OAM sprite as a textured 3D quad, centering double-size affine sprites. */
    s32 textureRect[6];
    u32 attributes;
    u32 transformMode;

    func_0211a8ac(oam, textureInfo, imageAddress, paletteAddress, &textureRect[0]);

    attributes = *oam;
    transformMode = attributes & 0x300;
    if (transformMode != 0x100 && transformMode != 0x300) {
        transformMode |= attributes & 0x30000000;
    }
    if (transformMode == 0x300) {
        u32 shapeAndSize = attributes & 0xc000c000;
        u32 size = (shapeAndSize & 0xc0000000) >> 30;
        s32 shape = (s32)(shapeAndSize & 0xc000) >> 14;
        u16 height, width;
        width = *(u16 *)((u8 *)data_02144d84 + shape*8 + size*2);
        height = *(u16 *)((u8 *)data_02144d6c + shape*8 + size*2);
        s32 translatedZ = data_021701d8[2] ? ((s32)data_021701d8[1] + (z << 12)) : (z << 12);
        *(volatile s32 *)GX_REG_MTX_TRANSLATE = (x + ((s32)width >> 1)) << 12;
        *(volatile s32 *)GX_REG_MTX_TRANSLATE = (y + ((s32)height >> 1)) << 12;
        *(volatile s32 *)GX_REG_MTX_TRANSLATE = translatedZ;
    } else {
        s32 translatedZ = data_021701d8[2] ? ((s32)data_021701d8[1] + (z << 12)) : (z << 12);
        *(volatile s32 *)GX_REG_MTX_TRANSLATE = x << 12;
        *(volatile s32 *)GX_REG_MTX_TRANSLATE = y << 12;
        *(volatile s32 *)GX_REG_MTX_TRANSLATE = translatedZ;
    }

    {
        s32 quadWidth = textureRect[4];
        s32 quadHeight = textureRect[5];
        *(volatile s32 *)GX_REG_MTX_SCALE = quadWidth << 12;
        *(volatile s32 *)GX_REG_MTX_SCALE = quadHeight << 12;
        *(volatile s32 *)GX_REG_MTX_SCALE = 0x1000;
    }
    *(volatile s32 *)GX_REG_BEGIN = 1;

    *(volatile u32 *)GX_REG_TEXCOORD = (u16)(s16)(textureRect[0] >> 8) | ((u32)(u16)(s16)(textureRect[3] >> 8) << 16);
    *(volatile u32 *)GX_REG_VERTEX_XY = 0x10000;

    *(volatile u32 *)GX_REG_TEXCOORD = (u16)(s16)(textureRect[2] >> 8) | ((u32)(u16)(s16)(textureRect[3] >> 8) << 16);
    *(volatile u32 *)GX_REG_VERTEX_XY = 0x10040;

    *(volatile u32 *)GX_REG_TEXCOORD = (u16)(s16)(textureRect[2] >> 8) | ((u32)(u16)(s16)(textureRect[1] >> 8) << 16);
    *(volatile u32 *)GX_REG_VERTEX_XY = 0x00040;

    *(volatile u32 *)GX_REG_TEXCOORD = (u16)(s16)(textureRect[0] >> 8) | ((u32)(u16)(s16)(textureRect[1] >> 8) << 16);
    *(volatile u32 *)GX_REG_VERTEX_XY = 0x00000;

    *(volatile s32 *)GX_REG_END = 0;

    if (data_021701d8[2]) {
        data_021701d8[1] += data_02155ed0[0];
    }
}
#pragma pop
extern u32 data_021701d8[4];
void func_0211ad90(u32 arg0) {
    data_021701d8[0] = arg0;
}

void func_0211ada0(void) {
    data_021701d8[0] = 0;
}

/* Return the first background size that fits, falling back to the final record. */
u8 *func_0211adb4(u8 *sizeTable, s32 width, s32 height) {
    s32 sizeIndex;
    for (sizeIndex = 0; sizeIndex < 4; sizeIndex++) {
        u8 *sizeRecord = sizeTable + sizeIndex * BG_SIZE_LOOKUP_RECORD_BYTES;
        if (width <= *(u16 *)sizeRecord && height <= *(u16 *)(sizeRecord + BG_SIZE_LOOKUP_HEIGHT)) {
            return sizeRecord;
        }
    }
    return sizeTable + 3 * BG_SIZE_LOOKUP_RECORD_BYTES;
}

/* Remap the main background mode through a table while preserving BG0's 3D source. */
s32 func_0211adf4(u8 *modeMap) {
    u32 currentMode = *(volatile u32 *)GX_REG_DISPCNT & GX_BG_MODE_MASK;
    s32 mappedMode = modeMap[currentMode];
    s32 is3d = (*(volatile u32 *)GX_REG_DISPCNT & GX_BG0_SOURCE_3D_BIT) ? 1 : 0;
    s32 bg0Source = 1;
    if (is3d == 0) {
        bg0Source = 0;
    }
    if (mappedMode >= GX_BG_MODE_TABLE_FLAG) {
        mappedMode -= GX_BG_MODE_TABLE_FLAG;
    }
    return func_020027d4(GX_DISPLAY_MODE_GRAPHICS, mappedMode, bg0Source);
}

/* Remap the sub-engine background mode through the supplied mode table. */
s32 func_0211ae38(u8 *modeMap) {
    u32 currentMode = *(volatile u32 *)GXS_REG_DISPCNT & GX_BG_MODE_MASK;
    s32 mappedMode = modeMap[currentMode];

    if (mappedMode >= GX_BG_MODE_TABLE_FLAG) {
        mappedMode -= GX_BG_MODE_TABLE_FLAG;
    }
    return func_0200283c(mappedMode);
}

void func_02003ff8(void);
void func_02004084(void *, u32, u32);
void func_020040f8(void);
void func_0200422c(void);
void func_02004244(void *, u32, u32);
void func_020042ac(void);
/* Upload extended background palettes, optionally remapping individual palette blocks. */
void func_0211ae60(s32 bank,u32 *paletteData,u8 *indexMap){
 u32 sourceAddress;
 u32 bankOffset=bank<<13;
 s32 paletteIndex;
 u32 destinationIndex;
 u32 blockSize;
 void (*beginUpload)(void);
 void (*endUpload)(void);
 void (*copyPalette)(void *,u32,u32);
 func_02006dc4((void *)paletteData[PALETTE_DATA_PIXELS],paletteData[PALETTE_DATA_SIZE]);
 if(bank<=3){beginUpload=func_02003ff8;copyPalette=func_02004084;endUpload=func_020040f8;}
 else {beginUpload=func_0200422c;copyPalette=func_02004244;endUpload=func_020042ac;bankOffset-=0x8000;}
 if(indexMap){
 s32 paletteCount;
 switch(paletteData[PALETTE_DATA_FORMAT]){case PALETTE_FORMAT_16_COLORS:blockSize=PALETTE_16_COLOR_BYTES;break;case 4:blockSize=PALETTE_256_COLOR_BYTES;break;default:blockSize=0;break;}
 paletteCount=*(u16 *)indexMap;
 for(paletteIndex=0;paletteIndex<paletteCount;paletteIndex++){
 destinationIndex=(*(u16 **)(indexMap+4))[paletteIndex];
 sourceAddress=paletteData[PALETTE_DATA_PIXELS];
 beginUpload();
 copyPalette((void *)(blockSize*paletteIndex+sourceAddress),blockSize*destinationIndex+bankOffset,blockSize);
 endUpload();
 }
 }else {beginUpload();copyPalette((void *)paletteData[PALETTE_DATA_PIXELS],bankOffset,paletteData[PALETTE_DATA_SIZE]);endUpload();}
}

/* Upload palette data to palette RAM, optionally remapping palette slots. */
void func_0211af90(s32 bank, u32 *paletteData, u8 *paletteMap) {
 s32 paletteSize=bank;
 u8 *destination;
 u8 *map=paletteMap;
 u32 *palette=paletteData;
 s32 paletteCount, paletteIndex;
 func_02006dc4((void *)palette[3],palette[2]);
  if(paletteSize<=3) destination=(u8 *)PALETTE_RAM_MAIN; else destination=(u8 *)PALETTE_RAM_SUB;
 if(map){
 switch(palette[0]) {case PALETTE_FORMAT_16:paletteSize=PALETTE_16_BYTES;break;case PALETTE_FORMAT_256:paletteSize=PALETTE_256_BYTES;break;default:paletteSize=0;break;}
 paletteCount=*(u16 *)map;
 for(paletteIndex=0;paletteIndex<paletteCount;paletteIndex++){
 u32 destinationOffset=(*(u16 **)(map+4))[paletteIndex]*paletteSize;
 u32 sourceOffset=paletteSize*paletteIndex;
 u32 dmaChannel=data_02145ba4;
 u8 *source=(u8 *)palette[3];
 if(dmaChannel>PALETTE_DMA_CHANNEL_MAX) dmaChannel=-1;
 if(dmaChannel!=-1) func_02008690(dmaChannel,source+sourceOffset,destination+destinationOffset,paletteSize,1);
 else func_02008e08(source+sourceOffset,destination+destinationOffset,paletteSize);
 }
 }else{
 u32 dmaChannel=data_02145ba4;
 u32 byteCount=palette[2];
 void *source=(void *)palette[3];
 if(dmaChannel>PALETTE_DMA_CHANNEL_MAX)dmaChannel=-1;
 if(dmaChannel!=-1)func_02008690(dmaChannel,source,destination,byteCount,1);
 else func_02008e08(source,destination,byteCount);
 }
}

/* Resolve the extended palette slot selected by a background's control register. */
u32 func_0211b0bc(u32 background) {
    u16 controlRegisterOffset = data_02144e48[background];
    if (controlRegisterOffset == 0) {
        return background;
    }
    if (*(u16 *)(controlRegisterOffset + GX_REG_DISPCNT) & GX_BG_EXT_PALETTE_SLOT_SELECT) {
        return background + GX_BG_EXT_PALETTE_SLOT_DELTA;
    }
    return background;
}

