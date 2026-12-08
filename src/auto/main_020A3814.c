/* 10 functions from 0x020A3814 to 0x020A47C8 (main), found by ds-decomp. */
#include "common.h"
extern void *func_0203be10(s32);
extern void func_0210fe1c(void *, u32, char *, s32);
extern void func_02108ffc(void);
extern void func_020a37f0(void *, void *, u32);
extern void func_0210e9e8(void *, s32, u32, void *);
extern void func_0210ea6c(void *, s32, u32, void *);

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkc;
    u32 unk10;
    u32 unk14;
    u32 unk18;
} UnkStruct_020a3bbc;

extern void **data_0216012c;
extern void func_0203c168(void *);
extern void func_0210c5dc(void *);
extern void func_021098ac(void *);

typedef struct {
    u16 unk0;
    u16 unk2;
} UnkPair_021430cc;

typedef struct {
    void *unk0;
    u32 unk4;
    void *unk8;
    u32 unkc;
} UnkStruct_020a473c;

extern UnkPair_021430cc data_021430cc[5];
extern u32 data_02155c3c;
extern UnkStruct_020a473c *data_02160130;
extern char data_0214fe18[];
extern char data_0214fe38[];
extern char data_0214fe40[];
extern void *func_0210c594(s32, u32);
extern void *func_02109c60(char *, u32 *);
extern void func_02005e80(char *, const char *, ...);
extern u16 data_021430c8[2];
extern u8 *data_02160204;
extern void func_020a3ce8(s16 *);
extern void func_020a48d0(s32, s32, s32, s32, s32, s32, s32);

static inline void draw_quad_020a3d8c(s16 a0, s16 a1, s16 a2, s16 a3, s16 a4, s16 a5, s16 a6, s16 a7, s16 a8) {
    s16 buf[9];
    buf[0] = a0;
    buf[1] = a1;
    buf[2] = a2;
    buf[3] = a3;
    buf[4] = a4;
    buf[5] = a5;
    buf[6] = a6;
    buf[7] = a7;
    buf[8] = a8;
    func_020a3ce8(buf);
}

/* Load texture and palette pairs from aligned bundle blocks, then copy their drawing metadata. */
void *func_020a3814(void *specifications,s32 textureCount,char *path) {
    u32 fileSize;
    u8 skipHeader[TEXTURE_BUNDLE_HEADER_BYTES], blockHeader[TEXTURE_BUNDLE_HEADER_BYTES];
    u8 *textures;
    u8 *fileData;
    u8 *texture,*block;
    s32 textureIndex;
    u32 *spec;
    textures=func_0203be10(textureCount);
    texture=textures;
    fileData=func_02109c60(path,&fileSize);
    func_0210fe1c(fileData,fileSize,path,1);
    func_02108ffc();
    block=fileData;
    for(textureIndex=0;textureIndex<textureCount;textureIndex++) {
        if(textureIndex!=0) {
            func_020a37f0(skipHeader,block,TEXTURE_BUNDLE_HEADER_BYTES);
            block=block+TEXTURE_BUNDLE_HEADER_BYTES+((*(s32 *)(skipHeader+TEXTURE_BUNDLE_SIZE_OFFSET)+TEXTURE_BUNDLE_ALIGNMENT_MASK)/TEXTURE_BUNDLE_ALIGNMENT)*TEXTURE_BUNDLE_ALIGNMENT;
        }
        func_020a37f0(blockHeader,block,TEXTURE_BUNDLE_HEADER_BYTES);
        if(block+TEXTURE_BUNDLE_HEADER_BYTES==0) return 0;
        spec=(u32 *)((u8 *)specifications+textureIndex*TEXTURE_BUNDLE_SPEC_BYTES);
        func_0210e9e8(block+TEXTURE_BUNDLE_HEADER_BYTES,*(s32 *)(blockHeader+TEXTURE_BUNDLE_SIZE_OFFSET),spec[0],texture);
        func_020a37f0(skipHeader,block,TEXTURE_BUNDLE_HEADER_BYTES);
        block=block+TEXTURE_BUNDLE_HEADER_BYTES+((*(s32 *)(skipHeader+TEXTURE_BUNDLE_SIZE_OFFSET)+TEXTURE_BUNDLE_ALIGNMENT_MASK)/TEXTURE_BUNDLE_ALIGNMENT)*TEXTURE_BUNDLE_ALIGNMENT;
        func_020a37f0(blockHeader,block,TEXTURE_BUNDLE_HEADER_BYTES);
        if(spec[1]==0) {
            if(block+TEXTURE_BUNDLE_HEADER_BYTES==0) return 0;
            func_0210ea6c(block+TEXTURE_BUNDLE_HEADER_BYTES,*(s32 *)(blockHeader+TEXTURE_BUNDLE_SIZE_OFFSET),spec[0],texture+TEXTURE_BUNDLE_PALETTE_RECORD);
        } else {
            if(block+TEXTURE_BUNDLE_HEADER_BYTES==0) return 0;
            func_0210ea6c(block+TEXTURE_BUNDLE_HEADER_BYTES,*(s32 *)(blockHeader+TEXTURE_BUNDLE_SIZE_OFFSET),spec[1],texture+TEXTURE_BUNDLE_PALETTE_RECORD);
        }
        *(u32 *)(texture+TEXTURE_BUNDLE_WIDTH_OFFSET)=spec[2];
        *(u32 *)(texture+TEXTURE_BUNDLE_HEIGHT_OFFSET)=spec[3];
        *(u32 *)(texture+TEXTURE_BUNDLE_FORMAT_OFFSET)=spec[4];
        texture+=TEXTURE_BUNDLE_RECORD_BYTES;
    }
    func_02108ffc();
    if(fileData) func_0210c5dc(fileData);
    return textures;
}

extern void func_0203be60(void *, u32, u32);
extern void func_021091b4(void);
void *func_020a39ac(void *specifications,s32 textureCount,char *path) {
/* Load texture/palette pairs from texture bundle, except entries 134–136 loaded by name. */
u32 fileSize;
u8 skipHeader[TEXTURE_BUNDLE_HEADER_BYTES], blockHeader[TEXTURE_BUNDLE_HEADER_BYTES];
u8 *textures;
u8 *fileData;
u8 *texture,*block;
s32 textureIndex;
u32 *spec;
textures=func_0203be10(textureCount);
texture=textures;
fileData=func_02109c60(path,&fileSize);
func_0210fe1c(fileData,fileSize,path,1);
func_02108ffc();
block=fileData;
for(textureIndex=0;textureIndex<textureCount;textureIndex++) {
if ((u32)(textureIndex-TEXTURE_BUNDLE_EXTERNAL_FIRST)<=TEXTURE_BUNDLE_EXTERNAL_RANGE) {
spec=(u32 *)((u8 *)specifications+textureIndex*TEXTURE_BUNDLE_SPEC_BYTES);
if(spec[1]==0) func_0203be60(texture,spec[0],spec[0]);
else func_0203be60(texture,spec[0],spec[1]);
} else {
if(textureIndex!=0) {
func_020a37f0(skipHeader,block,TEXTURE_BUNDLE_HEADER_BYTES);
block=block+TEXTURE_BUNDLE_HEADER_BYTES+((*(s32 *)(skipHeader+TEXTURE_BUNDLE_SIZE_OFFSET)+TEXTURE_BUNDLE_ALIGNMENT_MASK)/TEXTURE_BUNDLE_ALIGNMENT)*TEXTURE_BUNDLE_ALIGNMENT;
}
func_020a37f0(blockHeader,block,TEXTURE_BUNDLE_HEADER_BYTES);
if(block+TEXTURE_BUNDLE_HEADER_BYTES==0) return 0;
spec=(u32 *)((u8 *)specifications+textureIndex*TEXTURE_BUNDLE_SPEC_BYTES);
func_0210e9e8(block+TEXTURE_BUNDLE_HEADER_BYTES,*(s32 *)(blockHeader+TEXTURE_BUNDLE_SIZE_OFFSET),spec[0],texture);
func_020a37f0(skipHeader,block,TEXTURE_BUNDLE_HEADER_BYTES);
block=block+TEXTURE_BUNDLE_HEADER_BYTES+((*(s32 *)(skipHeader+TEXTURE_BUNDLE_SIZE_OFFSET)+TEXTURE_BUNDLE_ALIGNMENT_MASK)/TEXTURE_BUNDLE_ALIGNMENT)*TEXTURE_BUNDLE_ALIGNMENT;
func_020a37f0(blockHeader,block,TEXTURE_BUNDLE_HEADER_BYTES);
if(spec[1]==0) {
if(block+TEXTURE_BUNDLE_HEADER_BYTES==0) return 0;
func_0210ea6c(block+TEXTURE_BUNDLE_HEADER_BYTES,*(s32 *)(blockHeader+TEXTURE_BUNDLE_SIZE_OFFSET),spec[0],texture+TEXTURE_BUNDLE_PALETTE_RECORD);
} else {
if(block+TEXTURE_BUNDLE_HEADER_BYTES==0) return 0;
func_0210ea6c(block+TEXTURE_BUNDLE_HEADER_BYTES,*(s32 *)(blockHeader+TEXTURE_BUNDLE_SIZE_OFFSET),spec[1],texture+TEXTURE_BUNDLE_PALETTE_RECORD);
}
}
*(u32 *)(texture+TEXTURE_BUNDLE_WIDTH_OFFSET)=spec[2];
*(u32 *)(texture+TEXTURE_BUNDLE_HEIGHT_OFFSET)=spec[3];
*(u32 *)(texture+TEXTURE_BUNDLE_FORMAT_OFFSET)=spec[4];
texture+=TEXTURE_BUNDLE_RECORD_BYTES;
}
func_021091b4();
if(fileData) func_0210c5dc(fileData);
return textures;
}

void func_020a3b84(void) {
    /* Destroy the menu texture selection, then free and clear its owner. */
    func_0203c168(*data_0216012c);
    if (data_0216012c != NULL) {
        func_0210c5dc(data_0216012c);
        data_0216012c = NULL;
    }
}

void func_020a3bb8(void) {
}

#pragma push
#pragma optimization_level 2
void func_020a3bbc(s32 arg0)
{
  UnkStruct_020a3bbc *base = *((UnkStruct_020a3bbc **) (((u8 *) (*data_0216012c)) + 0x30));
  u32 *fmt = (u32 *)((u8 *)base + 0x18 + arg0 * 28);
  *((volatile u32 *) 0x040004a8) = (((((base[arg0].unk4 >> 3) | (base[arg0].unk18 << 26)) | 0x40000000) | (base[arg0].unk10 << 20)) | (base[arg0].unk14 << 23)) | 0x20000000;
  *((volatile u32 *) 0x040004ac) = base[arg0].unkc >> (4 - ((*fmt) == 2));
  base[arg0].unk18 = base[arg0].unk18;
  *((volatile u32 *) 0x04000480) = 0x7fff;
}
#pragma pop
