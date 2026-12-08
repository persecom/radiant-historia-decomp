/* 25 functions from 0x020A28E0 to 0x020A3814 (main), found by ds-decomp. */
#include "common.h"
typedef struct {u32 words[156];} Table_020a3244;
extern const Table_020a3244 data_021430e0;
extern u8 data_0214e304[],data_0214f1f0[],data_0214fd14[],data_0214fcf8[],data_0214fcdc[],data_0214fcc0[],data_0214fca4[],data_0214fd30[],data_0214fd4c[],data_0214fd68[],data_0214fd84[],data_02149d64[],data_02149e18[],data_0214d508[],data_02149da0[],data_02149dc8[],data_0214eb24[],data_0214d738[],data_0214dff8[],data_0214da1c[],data_0214e624[],data_0214dd00[],data_0214d3e0[],data_0214d430[],data_0214d490[],data_02149df0[],data_02149d78[],data_0214fda0[],data_0214fdb8[],data_0214fdd0[],data_0214fde8[],data_0214fe00[];
extern u8 data_02148b08[], data_02148b1c[], data_02148b28[], data_02148b34[];
extern void *func_02092a40(void *, int);
extern u32 *func_02107390(void);
extern int func_02107594(void *, void *, void *, void *);
extern void func_021073d0(void *);
extern void func_0211b96c(u32, u32, u32, u32, u32, u32, u32, u32);
extern u8 data_02148ac8[];
extern u8 data_02148ae4[];
extern u8 data_02148aec[];
extern s32 func_02092ab0(void *, u16);
extern s32 func_02092994(void *, s32);
extern s32 func_020bdba0(u16);
extern void func_02005e80(void *, void *, ...);

typedef struct {
    u32 data[0x294 / 4];
} UnkStruct_02142e34;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u32 unk10;
    u32 unk14;
    u32 unk18;
} UnkStruct_020a3128;

extern u32 data_02155c3c;
extern u32 data_02160128;
extern u32 data_021600b0[2];
extern u8 data_02148ee0[];
extern u8 data_02149174[];
extern u8 data_02149188[];
extern void *func_021092d8(void *);
extern s32 func_020f685c(void *, s32);
extern s32 func_02109444(void *);
extern void func_021093b0(void *);
extern const UnkStruct_02142e34 data_02142e34;
extern s32 func_020a2f34(void);
extern s32 func_020a2fe4(void);
extern void *func_020a36ac(void *, s32);
extern void *func_020a3814(void *, s32, void *);
extern void func_021167ac(void *, u32);
extern void *func_0210c594(u32, u32);
extern void func_021167f0(void *, void *);
extern void linked_list_remove(void *, void *);
extern void func_0210c5dc(void *);
extern u16 func_020a30d4(u16);
extern void func_020a2eb4(void);
extern void func_020a2ee4(void);
extern void func_0203be4c(void *);
extern void func_020a3128(u16);

extern s32 func_020a2fa0(void);

#pragma push
#pragma optimization_level 2

#pragma push
#pragma optimization_level 2
void func_020a3128(u16 arg0) {
UnkStruct_020a3128 *d; u32 idx;
if(arg0==0)return;
d=*(UnkStruct_020a3128 **)data_02160128;
idx=arg0-1;
u8 *fmt=(u8 *)&d->unk18;
s32 offset=idx*sizeof(*d);
*(volatile u32 *)0x040004a8=(((((d[idx].unk4>>3)|(d[idx].unk18<<26))|0x40000000)|(d[idx].unk10<<20))|(d[idx].unk14<<23))|0x20000000;
*(volatile u32 *)0x040004ac=((volatile UnkStruct_020a3128 *)d)[idx].unkC>>(4-((*(volatile u32 *)(fmt+offset))==2));
d[idx].unk18=d[idx].unk18;
*(volatile u32 *)0x04000480=0x7fff;
}
#pragma pop
#pragma optimization_level 3
extern u32 *data_0216012c;
extern void func_02108ffc(void);
extern u32 func_0203c0d8(void);
extern void func_020a3244(s32);
extern void func_0203c1c0(u32, u32, u32);
extern void func_020a3bb8(void);
extern void *func_0203be10(s32);
extern void func_0203be60(void *, s32, s32);
extern void func_0203bef0();
extern void func_0203bfdc();
/* Create the UI sprite callback manager once, load the screen's entries, and register its tasks. */
void func_020a31c8(s32 screenMode) {
    if (data_0216012c != 0) {
        return;
    }
    data_0216012c = func_0210c594(4, data_02155c3c);
    func_02108ffc();
    *data_0216012c = func_0203c0d8();
    **(u32 **)data_0216012c = (u32)func_020a3bb8;
    func_020a3244(screenMode);
    func_0203c1c0(*data_0216012c, UI_SPRITE_SELECTION_TASK_PRIORITY, UI_SPRITE_UPDATE_TASK_PRIORITY);
}

extern void *func_020a3730(void *,s32);
extern int func_020bd490(int,u8);
extern void *func_020a39ac(void *,int,void *);
/* Select and build the UI sprite/texture entry table for a screen mode. */
void func_020a3244(s32 mode) {
    Table_020a3244 local_entries;
    s32 entry_count = 0;
    void *table = 0;
    void *extended = 0;

    if (mode == 0) {
        entry_count = 40;
        table = data_0214e304;
    } else if (mode == 1) {
        for (entry_count = 0; entry_count < 3; entry_count++) {
            if (func_020bd490(0, (u8)entry_count)) {
                switch (func_020bd490(1, (u8)entry_count)) {
                case 1:
                    *(void **)(data_0214f1f0 + entry_count * 20 + 0xa78) = data_0214fca4;
                    break;
                case 2:
                    *(void **)(data_0214f1f0 + entry_count * 20 + 0xa78) = data_0214fcc0;
                    break;
                case 3:
                    *(void **)(data_0214f1f0 + entry_count * 20 + 0xa78) = data_0214fcdc;
                    break;
                case 4:
                    *(void **)(data_0214f1f0 + entry_count * 20 + 0xa78) = data_0214fcf8;
                    break;
                case 5:
                    *(void **)(data_0214f1f0 + entry_count * 20 + 0xa78) = data_0214fd14;
                    break;
                case 7:
                    *(void **)(data_0214f1f0 + entry_count * 20 + 0xa78) = data_0214fd30;
                    break;
                case 8:
                    *(void **)(data_0214f1f0 + entry_count * 20 + 0xa78) = data_0214fd4c;
                    break;
                case 0:
                    *(void **)(data_0214f1f0 + entry_count * 20 + 0xa78) = data_0214fd68;
                    break;
                }
            } else
                *(void **)(data_0214f1f0 + entry_count * 20 + 0xa78) = data_0214fd84;
        }
        entry_count = 137;
        table = data_0214f1f0;
    } else if (mode == 2) {
        local_entries = data_021430e0;
        entry_count = 26;
        extended = &local_entries;
    } else if (mode == 9) {
        entry_count = 1;
        table = data_02149d64;
    } else if (mode == 10) {
        entry_count = 3;
        table = data_02149e18;
    } else if (mode == 3) {
        entry_count = 28;
        table = data_0214d508;
    } else if (mode == 6) {
        entry_count = 2;
        table = data_02149da0;
    } else if (mode == 11) {
        entry_count = 2;
        table = data_02149dc8;
    } else if (mode == 4) {
        entry_count = 87;
        table = data_0214eb24;
    } else if (mode == 12) {
        entry_count = 37;
        table = data_0214d738;
    } else if (mode == 13) {
        entry_count = 39;
        table = data_0214dff8;
    } else if (mode == 14) {
        entry_count = 37;
        table = data_0214da1c;
    } else if (mode == 15) {
        entry_count = 64;
        table = data_0214e624;
    } else if (mode == 16) {
        entry_count = 38;
        table = data_0214dd00;
    } else if (mode == 17) {
        entry_count = 3;
        table = data_0214d3e0;
    } else if (mode == 18) {
        entry_count = 4;
        extended = data_0214d430;
    } else if (mode == 19) {
        entry_count = 6;
        table = data_0214d490;
    } else if (mode == 20) {
        entry_count = 2;
        table = data_02149df0;
    } else if (mode == 21) {
        entry_count = 2;
        table = data_02149d78;
    }

    if (mode == 2)
        *(void **)(*(u8 **)data_0216012c + 0x30) = func_020a3730(extended, (u16)entry_count);
    else if (mode == 18)
        *(void **)(*(u8 **)data_0216012c + 0x30) = func_020a3730(extended, (u16)entry_count);
    else if (mode == 12) {
        *(void **)(*(u8 **)data_0216012c + 0x30) = func_020a3814(table, (u16)entry_count, data_0214fda0);
    } else if (mode == 4) {
        *(void **)(*(u8 **)data_0216012c + 0x30) = func_020a3814(table, (u16)entry_count, data_0214fdb8);
    } else if (mode == 0) {
        func_02108ffc();
        *(void **)(*(u8 **)data_0216012c + 0x30) = func_020a3814(table, (u16)entry_count, data_0214fdd0);
    } else if (mode == 15) {
        *(void **)(*(u8 **)data_0216012c + 0x30) = func_020a3814(table, (u16)entry_count, data_0214fde8);
    } else if (mode == 1)
        *(void **)(*(u8 **)data_0216012c + 0x30) = func_020a39ac(table, (u16)entry_count, data_0214fe00);
    else
        *(void **)(*(u8 **)data_0216012c + 0x30) = func_020a36ac(table, (u16)entry_count);
}

/* Load texture/palette pairs from descriptors, defaulting the palette name to the texture name. */
void *func_020a36ac(void *descriptors, s32 entryCount) {
    s32 entryIndex;
    void *resources;
    void *resource;
    resources = func_0203be10(entryCount);
    resource = resources;
    entryIndex = 0;
    if (entryCount > 0) for (; entryIndex < entryCount; entryIndex++) {
        u8 *descriptor = (u8 *)descriptors + entryIndex * 0x14;
        s32 paletteName = *(s32 *)(descriptor + 4);
        if (paletteName == 0) {
            s32 textureName = *(s32 *)descriptor;
            func_0203be60(resource, textureName, textureName);
        } else {
            s32 textureName = *(s32 *)descriptor;
            func_0203be60(resource, textureName, paletteName);
        }
        *(u32 *)((u8 *)resource + 0x10) = *(u32 *)(descriptor + 8);
        *(u32 *)((u8 *)resource + 0x14) = *(u32 *)(descriptor + 0xc);
        *(u32 *)((u8 *)resource + 0x18) = *(u32 *)(descriptor + 0x10);
        resource = (u8 *)resource + 0x1c;
    }
    return resources;
}

void *func_020a3730(void *requests, s32 textureCount) {
    s32 textureIndex;
    void *textures;
    void *texture;
    /* Load texture requests using their selected compression and copy GPU format metadata. */
    textures = func_0203be10(textureCount);
    texture = textures;
    textureIndex = 0;
    if (textureCount > 0 && textureIndex < textureCount) {
        do {
            u8 *request = (u8 *)requests + textureIndex * TEXTURE_REQUEST_BYTES;
            s32 compression = request[TEXTURE_REQUEST_COMPRESSION];
            if (compression == TEXTURE_COMPRESSION_LZ) {
                s32 imageName = *(s32 *)request;
                func_0203bef0(texture, imageName, imageName);
            } else if (compression == TEXTURE_COMPRESSION_HUFFMAN) {
                s32 imageName = *(s32 *)request;
                func_0203bfdc(texture, imageName, imageName);
            } else {
                s32 paletteName = *(s32 *)(request + 4);
                if (paletteName == 0) {
                    s32 imageName = *(s32 *)request;
                    func_0203be60(texture, imageName, imageName);
                } else {
                    s32 imageName = *(s32 *)request;
                    func_0203be60(texture, imageName, paletteName);
                }
            }
            *(u32 *)((u8 *)texture + TEXTURE_RESOURCE_WIDTH_SHIFT) = *(u32 *)(request + TEXTURE_REQUEST_WIDTH_SHIFT);
            *(u32 *)((u8 *)texture + TEXTURE_RESOURCE_HEIGHT_SHIFT) = *(u32 *)(request + TEXTURE_REQUEST_HEIGHT_SHIFT);
            *(u32 *)((u8 *)texture + TEXTURE_RESOURCE_FORMAT) = *(u32 *)(request + TEXTURE_REQUEST_FORMAT);
            texture = (u8 *)texture + TEXTURE_RESOURCE_BYTES;
            textureIndex++;
        } while (textureIndex < textureCount);
    }
    return textures;
}

extern u32 data_02155c3c;
extern void *func_0210c594(u32, u32);
extern u32 data_021600b0[2];
extern void func_021167f0(void *, void *);
extern void linked_list_remove(void *, void *);
extern void func_0210c5dc(void *);
extern void func_020a2eb4(void);
extern void func_020a2ee4(void);
extern void func_0203be4c(void *);
/* Copy bytes forward and return the destination; nonpositive lengths copy nothing. */
u8 *func_020a37f0(u8 *destination, const s8 *source, s32 bytesRemaining) {
    u8 *writePosition = destination;
    while (bytesRemaining > 0) {
        *writePosition++ = *source++;
        bytesRemaining--;
    }
    return destination;
}

