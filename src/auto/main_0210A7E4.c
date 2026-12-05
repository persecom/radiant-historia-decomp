/* 25 functions from 0x0210A7E4 to 0x0210B7A4 (main), found by ds-decomp. */
#include "common.h"
typedef struct { u32 flags; u8 pad4[0x30]; u32 field34, field38; } Header_0210b4cc;
static inline void Set34_0210b4cc(Header_0210b4cc *p, u32 value) {
p->field34=value;
if(!p->field38)p->flags &= ~1;
}
static inline void Set38_0210b4cc(Header_0210b4cc *p, u32 value) {
p->field38=value;
if(!p->field38)p->flags &= ~1;
}
extern u8 data_02155c00[];
extern void (*data_02156154)(u32);
extern void func_02005e80(void *,void *,...);
extern void *func_0210ab44(void *,s32,s32);
extern u32 func_0210f20c(void *,u32,u32,u32);
extern void func_0210e3dc(void);
extern s32 func_0211860c(void *,s32);
extern u32 func_02118600(void *,s32);

extern u8 data_02155c08[8];
extern u8 data_02155c10[8];
extern void *data_0215615c;
extern void func_0210c5dc(void *);
extern void *func_02109b14(s32, s32);
extern s32 func_02109f84(void *);
extern s32 func_02117774(void *, void *);
extern s32 func_021178d4(void *, void *);
extern void *func_02117904(void *, u32);
extern void *func_0210eb98(void *, s32);
extern s32 func_0210f3ec(void *, s32);
extern void *func_0210a7b4(void);
extern s32 func_0210a7e4(void *, s32, s32);
extern void func_0210f3ac(void *, void *, s32);
extern u32 data_02155c3c;
extern void *func_0210c518(u32, u32);
void func_0210b0ac(u8 *);
extern void func_0210b848(void *);
extern void func_02006dc4(u32, u32);
extern u32 *func_0210a4b4(void);
extern u32 *func_0210a4c0(void);
extern void func_0211883c(void *, u32, s32, u32);
extern void func_02118624(void *, u32, s32, u32);
extern s32 func_02117878(void *, u32 *);
extern void func_02118d0c(void *, u32, s32, s32, u32);
extern void func_02118c14(void *, s32, s32, u32);
extern void func_02008e68(s32, void *, u32);
extern void func_0210afcc(void *);
extern void func_021167ac(void *, s32);
extern void func_0210dae0(void *);
extern u32 data_02155c18[];
extern u8 data_02162618[];
extern u8 data_02162624[];
extern u8 data_02162648[];
extern void func_02120bb0(void *);
static inline void call_bb0_0210b27c(u8 *field, void *data) { func_02120bb0(data); }
extern u8 *func_02120fe4(s32, s32);
extern u8 *func_02120b8c(void *, u8 *, u32);

typedef struct {
    u16 bit0 : 1;
    u16 bit1 : 1;
    u16 bit2 : 1;
    u16 bit3 : 1;
    u16 bit4 : 1;
    u16 bit5 : 1;
    u16 bit6 : 1;
    u16 bit7 : 1;
    u16 bit8 : 1;
    u16 pad9 : 7;
} Flags_0210afcc;

typedef struct {
    u8 pad[0x80];
    u16 arr[0x10];
    u16 pad_a0;
    u16 unkA2;
    Flags_0210afcc flags;
} Unk_0210afcc;
typedef struct { u8 pad[0x100]; Unk_0210afcc sub; } Unk_0210b300;

extern void func_0210b300();
extern u8 data_02170248[];
extern void func_02120754(void *,s32,s32,u32);
extern void func_021205ec(u32,const void *,u32);
extern void func_0211e078(void *);
/* Load an NCLR palette, allocate texture-palette VRAM when needed, and upload its colors. */
s32 func_0210a7e4(void *resource,s32 baseName,s32 vramType) {
    void *allocation;
    u32 *palette=resource;
    u32 zero;
    u32 *paletteData;
    u32 compressionInfo;
    u32 paletteSize;
    u8 fileName[256];
    func_02005e80(fileName,data_02155c00,baseName);
    zero=0;
    paletteData=0;
    compressionInfo=0;
    allocation=func_0210ab44(&paletteData,(s32)fileName,(s32)&paletteSize);
    if(!allocation)return zero;
    if(!func_02117878(allocation,&compressionInfo))compressionInfo=zero;
    func_02006dc4(paletteData[PALETTE_DATA_PIXELS],paletteData[PALETTE_DATA_SIZE]);
    if(vramType==0) {
        palette[PALETTE_RESOURCE_VRAM_KEY]=func_0210f20c(fileName,(paletteSize+3)&~3,paletteSize<=8,zero);
        if(palette[PALETTE_RESOURCE_VRAM_KEY]==0) {
            data_02156154(palette[PALETTE_RESOURCE_VRAM_KEY]);
            if(allocation)func_0210c5dc(allocation);
            return 0;
        }
        palette[PALETTE_RESOURCE_VRAM_ADDRESS]=(u16)palette[PALETTE_RESOURCE_VRAM_KEY]*8;
        func_0210e3dc();
        if(compressionInfo)func_02118d0c(paletteData,compressionInfo,palette[PALETTE_RESOURCE_VRAM_ADDRESS],zero,(u32)palette);
        else func_02118c14(paletteData,palette[PALETTE_RESOURCE_VRAM_ADDRESS],zero,(u32)palette);
        if(func_0211860c(palette,zero))palette[PALETTE_RESOURCE_LOADED_ADDRESS]=func_02118600(palette,zero);
    }
    else {
        if(compressionInfo)func_02118d0c(paletteData,compressionInfo,0,vramType,(u32)palette);
        else func_02118c14(paletteData,0,vramType,(u32)palette);
    }
    if(allocation)func_0210c5dc(allocation);
    return 1;
}

/* Return the cached NCLR palette, loading and caching it on first use. */
void *func_0210a984(s32 baseName) {
    void *palette = func_0210f3ec(func_0210eb98(data_02155c08, baseName), 1);
    if (palette == NULL) {
        palette = func_0210a7b4();
        if (palette == NULL) {
            return NULL;
        }
        if (!func_0210a7e4(palette, baseName, 0)) {
            if (palette != NULL) {
                func_0210c5dc(palette);
            }
            return NULL;
        }
        func_0210f3ac(func_0210eb98(data_02155c10, baseName), palette, 1);
        *(s32 *)((u8 *)palette + 0x20) = 1;
    }
    return palette;
}

void func_0210aa14(void *palette) {
    /* Release the VRAM key and memory of a palette that is not owned by the cache. */
    void *vramKey;
    if (palette == NULL) {
        return;
    }
    if (*(s32 *)((u8 *)palette + PALETTE_RESOURCE_CACHE_FLAG_OFFSET) != 0) {
        return;
    }
    vramKey = *(void **)((u8 *)palette + PALETTE_RESOURCE_VRAM_KEY * 4);
    if (vramKey != NULL) {
        ((void (*)(void *))data_0215615c)(vramKey);
    }
    if (palette != NULL) {
        func_0210c5dc(palette);
    }
}

void *func_0210aa5c(void *screenDataOut, s32 fileName, s32 sizeOut) {
    /* Load screen graphics, unpacking a new file or returning its cached screen block. */
    void *file;
    file = func_02109b14(fileName, sizeOut);
    if (file != NULL) {
        if (func_02109f84(file) == 0) {
            if (func_021178d4(file, screenDataOut) == 0) {
                if (file != NULL) {
                    func_0210c5dc(file);
                    file = NULL;
                }
            }
        } else {
            *(void **)screenDataOut = (u8 *)func_02117904(file, NITRO_SCREEN_BLOCK_SIGNATURE) + NITRO_RESOURCE_BLOCK_HEADER_BYTES;
        }
    }
    return file;
}

void *func_0210aad0(void *characterDataOut, s32 fileName, s32 sizeOut) {
    /* Load character graphics, unpacking a newly loaded file or reusing cached character data. */
    void *file;
    file = func_02109b14(fileName, sizeOut);
    if (file != NULL) {
        if (func_02109f84(file) == 0) {
            if (func_02117774(file, characterDataOut) == 0) {
                if (file != NULL) {
                    func_0210c5dc(file);
                    file = NULL;
                }
            }
        } else {
            *(void **)characterDataOut = (u8 *)func_02117904(file, NITRO_CHARACTER_BLOCK_SIGNATURE) + 8;
        }
    }
    return file;
}

/* Load an NCLR file and expose its palette block, fixing offsets only for an unshared resource. */
void *func_0210ab44(void *paletteOut, s32 fileName, s32 sizeOut) {
    void *fileData;
    fileData = func_02109b14(fileName, sizeOut);
    if (fileData != NULL) {
        if (func_02109f84(fileData) == 0) {
            if (func_0211783c(fileData, paletteOut) == 0) {
                if (fileData != NULL) {
                    func_0210c5dc(fileData);
                    fileData = NULL;
                }
            }
        } else {
            *(void **)paletteOut = (u8 *)func_02117904(fileData, NITRO_PALETTE_BLOCK_SIGNATURE) + NITRO_RESOURCE_BLOCK_HEADER_BYTES;
        }
    }
    return fileData;
}

/* Load an NCER cell bank, fixing its offsets only when the resource is unshared. */
void *func_0210abb8(void *cellBankOut, s32 fileName, s32 sizeOut) {
    void *fileData;
    fileData = func_02109b14(fileName, sizeOut);
    if (fileData != NULL) {
        if (func_02109f84(fileData) == 0) {
            if (func_02117674(fileData, cellBankOut) == 0) {
                if (fileData != NULL) {
                    func_0210c5dc(fileData);
                    fileData = NULL;
                }
            }
        } else {
            *(void **)cellBankOut = (u8 *)func_02117904(fileData, NITRO_CELL_BANK_BLOCK_SIGNATURE) + NITRO_RESOURCE_BLOCK_HEADER_BYTES;
        }
    }
    return fileData;
}

/* Load a NANR animation bank, fixing its offsets only when the resource is unshared. */
void *func_0210ac2c(void *animationBankOut, s32 fileName, s32 sizeOut) {
    void *fileData;
    fileData = func_02109b14(fileName, sizeOut);
    if (fileData != NULL) {
        if (func_02109f84(fileData) == 0) {
            if (func_021174e4(fileData, animationBankOut) == 0) {
                if (fileData != NULL) {
                    func_0210c5dc(fileData);
                    fileData = NULL;
                }
            }
        } else {
            *(void **)animationBankOut = (u8 *)func_02117904(fileData, NITRO_ANIMATION_BANK_BLOCK_SIGNATURE) + NITRO_RESOURCE_BLOCK_HEADER_BYTES;
        }
    }
    return fileData;
}

void *func_0210aca0(void *characterDataOut, s32 fileName, s32 sizeOut) {
    void *resource;
    /* Load character graphics, unpacking the block only for an unshared resource. */
    resource = func_02109b14(fileName, sizeOut);
    if (resource != NULL) {
        if (func_02109f84(resource) == 0) {
            if (func_02117774(resource, characterDataOut) == 0) {
                if (resource != NULL) {
                    func_0210c5dc(resource);
                    resource = NULL;
                }
            }
        } else {
            *(void **)characterDataOut = (u8 *)func_02117904(resource, NITRO_CHARACTER_BLOCK_SIGNATURE) + NITRO_RESOURCE_BLOCK_HEADER_BYTES;
        }
    }
    return resource;
}

extern s32 func_021177c0(void *, void *);
void *func_0210ad14(void *characterDataOut, s32 fileName, s32 sizeOut) {
    void *resource;
    /* Load the alternate character block, unpacking it only when unshared. */
    resource = func_02109b14(fileName, sizeOut);
    if (resource != NULL) {
        if (func_02109f84(resource) == 0) {
            if (func_021177c0(resource, characterDataOut) == 0) {
                if (resource != NULL) {
                    func_0210c5dc(resource);
                    resource = NULL;
                }
            }
        } else {
            *(void **)characterDataOut = (u8 *)func_02117904(resource, NITRO_CHARACTER_BLOCK_SIGNATURE) + NITRO_RESOURCE_BLOCK_HEADER_BYTES;
        }
    }
    return resource;
}

/* Upload character graphics to the selected OBJ engine and advance its VRAM allocation cursor. */
s32 func_0210ad88(u32 imageProxy, u32 *characterResource, s32 target) {
    u32 *vramCursor;
    if ((u32)(target == CHARACTER_UPLOAD_TEXTURE) == 0) {
        func_02006dc4(characterResource[CHARACTER_RESOURCE_DATA], characterResource[CHARACTER_RESOURCE_BYTES]);
        if (target == CHARACTER_UPLOAD_MAIN_OBJ) {
            vramCursor = func_0210a4b4();
        } else {
            vramCursor = func_0210a4c0();
        }
        if (characterResource[CHARACTER_RESOURCE_MAPPING] == 0) {
            func_0211883c(characterResource, *vramCursor, target, imageProxy);
        } else {
            func_02118624(characterResource, *vramCursor, target, imageProxy);
        }
        *vramCursor += characterResource[CHARACTER_RESOURCE_BYTES];
    }
    return 1;
}

extern u32 func_0210f170(void *, u32, s32, s32);
extern void func_0210e3dc(void);
extern s32 func_021185c0(void *, s32);
extern u32 func_021185b8(void *, s32);
/* Allocate texture VRAM, upload character graphics, and cache the texture parameters. */
s32 func_0210ae0c(u32 *proxy, u32 *resource, void *allocationName) {
    u32 textureKey;
    func_02006dc4(resource[CHARACTER_RESOURCE_DATA], resource[CHARACTER_RESOURCE_BYTES]);
    textureKey = func_0210f170(allocationName, resource[CHARACTER_RESOURCE_BYTES], 0, 0);
    proxy[CHARACTER_PROXY_TEXTURE_KEY] = textureKey;
    if (textureKey == 0) {
        return 0;
    }
    proxy[CHARACTER_PROXY_TEXTURE_ADDRESS] = (u16)textureKey << 3;
    func_0210e3dc();
    if (resource[CHARACTER_RESOURCE_MAPPING] == 0) {
        u32 vramAddress = 0;
        func_0211883c(resource, proxy[CHARACTER_PROXY_TEXTURE_ADDRESS], 0, (u32)proxy);
        if (func_021185c0(proxy, 0) != 0) {
            vramAddress = func_021185b8(proxy, 0);
        }
        proxy[CHARACTER_PROXY_TEXTURE_PARAMS] = (vramAddress >> 3) | (proxy[CHARACTER_PROXY_FORMAT] << 26) | 0x40000000 | (proxy[CHARACTER_PROXY_WIDTH] << 20) | (proxy[CHARACTER_PROXY_HEIGHT] << 23) | (proxy[CHARACTER_PROXY_MAPPING] << 29);
    } else {
        func_02118624(resource, proxy[CHARACTER_PROXY_TEXTURE_ADDRESS], 0, (u32)proxy);
    }
    return 1;
}

s32 func_0210aee0(u32 paletteProxy, u32 *paletteData, s32 vramTarget, void *fileAllocation) {
    /* Upload palette colors using the optional index map, then release the source file. */
    if ((u32)(vramTarget == 0) == 0) {
        u32 indexMap = 0;
        if (func_02117878(fileAllocation, &indexMap) == 0) {
            indexMap = 0;
        }
        func_02006dc4(paletteData[PALETTE_DATA_PIXELS], paletteData[PALETTE_DATA_SIZE]);
        if (indexMap != 0) {
            func_02118d0c(paletteData, indexMap, 0, vramTarget, paletteProxy);
        } else {
            func_02118c14(paletteData, 0, vramTarget, paletteProxy);
        }
    }
    if (fileAllocation != NULL) {
        func_0210c5dc(fileAllocation);
    }
    return 1;
}

void func_0210af80(void) {
    func_0210b300();
}

/* Allocate and zero an instance, then initialize its default rendering state. */
void *func_0210af8c(void) {
    void *instance = func_0210c518(0x1bc, data_02155c3c);
    func_02008e68(0, instance, 0x1bc);
    func_0210afcc(instance);
    return instance;
}

extern void func_0210af80(void);
#pragma push
#pragma peephole off
