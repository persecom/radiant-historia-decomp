/* 19 functions from 0x020F1A1C to 0x020F26FC (main), found by ds-decomp. */
#include "common.h"
#include "graphics_patch.h"
typedef NitroCompressionHeader Header_020f1b70;
typedef struct { u32 unknown; Header_020f1b70 header; } Info_020f1b70;
static inline u32 Size_020f1b70(Header_020f1b70 header, u32 size) { header.size = size; return header.size; }
static inline void Extension_020f1b70(char *path, char *ext, u16 n) {
    u16 i;
    for(i=0;i<32;i++) {
        if(path[i]==0) { u16 len=i; i=len-n; while(i<len) { ext[n-(len-i)]=path[i]; i++; } ext[n-(len-i)]=0; break; }
    }
}
extern void func_02005e80(char *, const char *, ...);
extern char data_02151dc8[], data_02151dd0[];
extern void *func_0210aad0(void **,char *,s32 *);
extern void *func_0210aca0(void **,char *,s32 *);
extern s32 func_020f2198(void *,void *);
extern char data_02151de0[],data_02151de8[];
extern void *func_02109c60(char *,u32 *);
extern void func_021177c0(void *,u8 **),func_02117774(void *,u8 **);
extern s32 func_0210ae0c(void *,void *,char *);
extern s32 func_0210ad88(void *,void *,s32);

extern s32 func_020f1ffc();
extern void func_0210b198(s32, u16, s32, s32, s32);
extern u32 *func_020f0a5c(s32);
extern u8 *data_02160c10;
extern s32 data_02160aec;
extern void linked_list_remove(void *, void *);
extern void func_020e97ec(void *);
extern u32 *func_020efb74(u8, u8);
extern void func_0210c5dc(void *);
extern void func_020f1f28(u8 *);
extern void func_020f1fa4(u8 *);
extern void func_0210da14(void *);
extern void func_0210db10(void *);
extern void func_020e972c(void *);
extern u32 data_02160af0[];
extern const char data_02151db4[], data_02151db8[], data_02151dbc[], data_02151dc0[];
extern s32 data_02155bac, data_02155c3c;
extern void **func_0210c594(s32, s32);
extern void func_02009230(void *, void *);
extern const char data_02151d9c[];
extern const char data_02151da0[];
extern const char data_02151da4[];
extern const char data_02151dac[];
extern s32 func_02109cf0(const char *);
extern s32 func_020123f0(const char *, const char *);
extern void *func_02109b14(const char *, s32);
extern void func_0210b0c8(void *, void *);
extern void func_0210b130(void *, void *);
/* Load an NSBTA or NSBCA resource into the selected model animation slot. */
s32 func_020f1a1c(void *model, s32 animationSlot) {
    char path[RESOURCE_PATH_CAPACITY];
    char extension[8];
    s32 loaded = 0;
    if (animationSlot == 0)
        func_02005e80(path, data_02151d9c, data_02160af0[3]);
    else
        func_02005e80(path, data_02151da0, data_02160af0[4]);
    if (func_02109cf0(path) != 0) {
        u16 pathIndex;
        for (pathIndex = 0; pathIndex < RESOURCE_PATH_CAPACITY; pathIndex++) {
            if (path[pathIndex] == 0) {
                const u16 pathLength = pathIndex;
                pathIndex -= 5;
                for (; pathIndex < pathLength; ++pathIndex)
                    extension[5 - (pathLength - pathIndex)] = path[pathIndex];
                extension[5 - (pathLength - pathIndex)] = 0;
                break;
            }
        }
        if (func_020123f0(data_02151da4, extension) == 0 || func_020123f0(data_02151dac, extension) == 0) {
            if (animationSlot == 0)
                func_0210b0c8(model, func_02109b14(path, 0));
            else
                func_0210b130(model, func_02109b14(path, 0));
            loaded = 1;
        }
    }
    return loaded;
}

s32 func_020f1b70(void *model, s32 animationSlot) {
    /* Load an NSBTA texture animation, decompressing BIN resources, into the selected model slot. */
    char path[RESOURCE_PATH_CAPACITY];
    char compressedExtension[8];
    char animationExtension[8];
    NitroCompressionHeader header;
    s32 fileSize;
    s32 loaded = 0;
    void *compressedData = NULL, *animationData = NULL;
    u16 pathIndex;
    if (!animationSlot) func_02005e80(path, data_02151db4, data_02160af0[3]);
    else func_02005e80(path, data_02151db8, data_02160af0[4]);
    if (path[0] == '-') return 0;
    for (pathIndex=0; pathIndex<RESOURCE_PATH_CAPACITY; pathIndex++) {
        if (path[pathIndex] == 0) {
            u16 pathLength=pathIndex;
            pathIndex-=3;
            while (pathIndex<pathLength) { compressedExtension[3-(pathLength-pathIndex)]=path[pathIndex]; pathIndex++; }
            compressedExtension[3-(pathLength-pathIndex)]=0;
            break;
        }
    }
    if (func_020123f0(data_02151dbc, compressedExtension)==0) {
        data_02155bac=0;
        compressedData=func_02109b14(path,(s32)&fileSize);
        data_02155bac=1;
        header.size=*(u32 *)compressedData >> 8;
        animationData=func_0210c594(header.size,data_02155c3c);
        func_02009230(compressedData,animationData);
        if(compressedData)func_0210c5dc(compressedData);
        if(!animationSlot)func_0210b0c8(model,animationData);
        else func_0210b130(model,animationData);
        loaded=1;
    } else {
        for (pathIndex=0; pathIndex<RESOURCE_PATH_CAPACITY; pathIndex++) {
            if (path[pathIndex] == 0) {
                u16 pathLength=pathIndex;
                pathIndex-=5;
                while(pathIndex<pathLength) { animationExtension[5-(pathLength-pathIndex)]=path[pathIndex]; pathIndex++; }
                animationExtension[5-(pathLength-pathIndex)]=0;
                break;
            }
        }
        if(func_020123f0(data_02151dc0,animationExtension)==0) {
            if(!animationSlot)func_0210b0c8(model,func_02109b14(path,0));
            else func_0210b130(model,func_02109b14(path,0));
            loaded=1;
        }
    }
    return loaded;
}

void func_020f1dd4(s32 *modelHandle, s32 animationIndex) {
    /* Start the model's one-based animation at frame zero, looping forward. */
    func_0210b198(*modelHandle, (u16)(animationIndex + 1), 0, 1, 0);
}

/* Set or clear flag bit zero on the loaded model with the requested ID. */
void func_020f1dfc(s32 modelId, s32 enabled) {
    u32 *modelEntry = func_020f0a5c(modelId);
    if (modelEntry == NULL) {
        return;
    }
    if (enabled != 0) {
        modelEntry[5] |= 1;
    } else {
        modelEntry[5] &= ~1;
    }
}

#pragma optimization_level 2
void func_020f1e2c(void) {
    /* Drain the six owned and borrowed resource lists, then release callbacks and graphics. */
    s32 ownedListIndex;
    s32 ownedListOffset;
    s32 borrowedListOffset;
    s32 borrowedListIndex;
    if (data_02160c10 == NULL) return;
    ownedListIndex = 0;
    goto testOwnedLists;
drainOwnedList:
    ownedListOffset = ownedListIndex * 12;
    if (*(u16 *)(data_02160c10 + ownedListOffset + 8) != 0) {
        do { func_020f1f28(*(u8 **)((ownedListOffset + (u32)data_02160c10))); }
        while (*(u16 *)((ownedListOffset + (u32)data_02160c10) + 8) != 0);
    }
    ownedListIndex++;
testOwnedLists:
    if (ownedListIndex < 6) goto drainOwnedList;
    borrowedListIndex = 0;
    goto testBorrowedLists;
drainBorrowedList:
    borrowedListOffset = borrowedListIndex * 12;
    if (*(u16 *)(data_02160c10 + borrowedListOffset + 0x50) != 0) {
        do { func_020f1fa4(*(u8 **)((borrowedListOffset + (u32)data_02160c10) + 0x48)); }
        while (*(u16 *)((borrowedListOffset + (u32)data_02160c10) + 0x50) != 0);
    }
    borrowedListIndex++;
testBorrowedLists:
    if (borrowedListIndex < 6) goto drainBorrowedList;
    func_0210da14(data_02160c10 + 0x9c);
    func_0210dba0(data_02160c10 + 0xb0);
    func_0210db10(data_02160c10 + 0xc4);
    func_020e972c(*(void **)(data_02160c10 + 0xd8));
    if (data_02160c10 == NULL) return;
    func_0210c5dc(data_02160c10);
    data_02160c10 = NULL;
}
#pragma optimization_level 4
void func_020f1f28(u8 *resourceEntry) {
    /* Unlink an owned resource, destroy its payload, clear its cache slot, and free the entry. */
    linked_list_remove(data_02160c10 + resourceEntry[OWNED_RESOURCE_LIST_INDEX] * OWNED_RESOURCE_LIST_BYTES, resourceEntry);
    if (*(void **)(resourceEntry + OWNED_RESOURCE_PAYLOAD) != NULL) {
        func_020e97ec(*(void **)(resourceEntry + OWNED_RESOURCE_PAYLOAD));
        *(void **)(resourceEntry + OWNED_RESOURCE_PAYLOAD) = NULL;
    }
    if (data_02160aec != 0) {
        func_020efb74(resourceEntry[OWNED_RESOURCE_CACHE_X], resourceEntry[OWNED_RESOURCE_CACHE_Y])[OWNED_RESOURCE_CACHE_VALUE_WORD] = 0;
    }
    if (resourceEntry != NULL) {
        func_0210c5dc(resourceEntry);
    }
}

void func_020f1fa4(u8 *resourceEntry) {
    /* Unlink a borrowed resource entry and clear its terrain cache slot when terrain is loaded. */
    linked_list_remove(data_02160c10 + BORROWED_RESOURCE_LISTS + resourceEntry[BORROWED_RESOURCE_LIST_INDEX] * BORROWED_RESOURCE_LIST_BYTES, resourceEntry);
    if (data_02160aec != 0) {
        func_020efb74(resourceEntry[BORROWED_RESOURCE_CACHE_X], resourceEntry[BORROWED_RESOURCE_CACHE_Y])[BORROWED_RESOURCE_CACHE_VALUE_WORD] = 0;
    }
}

/* Load character graphics, apply optional pixel patches, and upload them to VRAM. */
s32 func_020f1ffc(void *graphics, s32 resourceName, s32 uploadMode, void *patchList) {
    char path[256]; void *characterData; s32 resourceSize; void *resource;
    if (uploadMode == 0) {
        func_02005e80(path, data_02151dc8, resourceName);
        resource = func_0210aad0(&characterData, path, &resourceSize);
        if (!resource) return 0;
        if (patchList) func_020f2198(characterData, patchList);
        if (!func_0210ae0c(graphics, characterData, path)) return 0;
    } else {
        func_02005e80(path, data_02151dd0, resourceName);
        resource = func_0210aca0(&characterData, path, &resourceSize);
        if (!resource) return 0;
        if (patchList) func_020f2198(characterData, patchList);
        if (!func_0210ad88(graphics, characterData, uploadMode)) return 0;
    }
    if (resource) func_0210c5dc(resource);
    return 1;
}

extern u8 data_02151dd8[8];
extern s32 data_02155c3c;
extern void func_02005e80(char *, const char *, ...);
extern s32 func_0210ab44(void **, char *, s32 *);
extern BOOL func_020f242c(void *, void *);
extern s32 func_0210aee0(void *, void *, s32, s32);
extern void **func_0210c594(s32, s32);
extern void func_0210a4a0(void);
extern void func_020f4870(void);
extern void *func_0210a4cc(void);
extern void *func_0210a7b4(void);
extern void func_020f4860(void *);
/* Load an NCLR palette, apply optional bank patches, then upload it to palette VRAM. */
BOOL func_020f2104(void *paletteProxy, s32 resourceName, s32 vramTarget, void *patchList) {
    char path[PALETTE_PATCH_PATH_BYTES];
    void *paletteData = NULL;
    s32 fileSize;
    s32 fileAllocation;

    func_02005e80(path, (const char *)data_02151dd8, resourceName);
    fileAllocation = func_0210ab44(&paletteData, path, &fileSize);
    if (fileAllocation == 0) {
        return 0;
    }
    if (patchList != NULL) {
        func_020f242c(paletteData, patchList);
    }
    if (func_0210aee0(paletteProxy, paletteData, vramTarget, fileAllocation) == 0) {
        return 0;
    }
    return 1;
}

/* Copy each NCGR/NCBR source region into the destination character graphics. */
s32 func_020f2198(void *destinationData, void *patchList) {
    char path[256];
    u8 *sourceData;
    u32 resourceSize;
    s32 unusedTotal;
    u16 copyWidth;
    u8 *destinationPixels;
    u16 rowByteOffset;
    u32 destinationX;
    u16 destinationY;
    u16 copyHeight;
    u16 sourceX, sourceY;
    u8 *destination = destinationData;
    u16 destinationWidth = *(u16 *)(destination + GRAPHICS_DATA_WIDTH);
    u16 destinationHeight = *(u16 *)destination;
    u8 *patch = *(u8 **)patchList;
    while (patch) {
        destinationX = *(u16 *)(patch + GRAPHICS_PATCH_DEST_X);
        destinationY = *(u16 *)(patch + GRAPHICS_PATCH_DEST_Y);
        sourceX = *(u16 *)(patch + GRAPHICS_PATCH_SOURCE_X);
        sourceY = *(u16 *)(patch + GRAPHICS_PATCH_SOURCE_Y);
        copyWidth = *(u16 *)(patch + GRAPHICS_PATCH_WIDTH);
        copyHeight = *(u16 *)(patch + GRAPHICS_PATCH_HEIGHT);
        rowByteOffset = 0;
        destinationPixels = *(u8 **)(destination + GRAPHICS_DATA_PIXELS);
        if (*(s8 *)patch) {
            void *resource;
            s32 tileBytes;
            s32 sourceWidth, sourceHeight;
            u16 byteIndex;
            u8 *sourcePixels;
            if (*(u16 *)(patch + GRAPHICS_PATCH_BITMAP) == 0) {
                func_02005e80(path, data_02151de0, patch);
            } else {
                func_02005e80(path, data_02151de8, patch);
            }
            resource = func_02109c60(path, &resourceSize);
            if (!resource) return 0;
            if (*(u16 *)(patch + GRAPHICS_PATCH_BITMAP) == 0) {
                func_021177c0(resource, &sourceData);
            } else {
                func_02117774(resource, &sourceData);
            }
            sourcePixels = *(u8 **)(sourceData + GRAPHICS_DATA_PIXELS);
            sourceWidth = *(u16 *)(sourceData + GRAPHICS_DATA_WIDTH);
            sourceHeight = *(u16 *)sourceData;
            if (*(u32 *)(destination + GRAPHICS_DATA_FORMAT) == GRAPHICS_PATCH_FORMAT_4BPP && *(u32 *)(sourceData + GRAPHICS_DATA_FORMAT) == GRAPHICS_PATCH_FORMAT_4BPP) tileBytes = 32;
            else if (*(u32 *)(destination + GRAPHICS_DATA_FORMAT) == GRAPHICS_PATCH_FORMAT_8BPP && *(u32 *)(sourceData + GRAPHICS_DATA_FORMAT) == GRAPHICS_PATCH_FORMAT_8BPP) tileBytes = 64;
            else if (*(u32 *)(destination + GRAPHICS_DATA_FORMAT) == GRAPHICS_PATCH_FORMAT_8BPP && *(u32 *)(sourceData + GRAPHICS_DATA_FORMAT) == GRAPHICS_PATCH_FORMAT_4BPP) tileBytes = 32;
            else return 0;
            if (destinationX > destinationWidth || destinationY > destinationHeight || (s32)(destinationX + copyWidth) > (s32)destinationWidth || destinationY + copyHeight > (s32)destinationHeight) return 0;
            if (copyWidth == 0) copyWidth = sourceWidth - sourceX;
            if (copyHeight == 0) copyHeight = sourceHeight - sourceY;
            if (*(u16 *)(patch + GRAPHICS_PATCH_BITMAP) == 0) {
                destinationPixels += tileBytes * (destinationX + destinationY * destinationWidth);
                sourcePixels += tileBytes * (sourceX + sourceY * sourceWidth);
            } else {
                destinationPixels += destinationY * (tileBytes * destinationWidth) + (destinationX << 2);
                sourcePixels += sourceY * (tileBytes * sourceWidth) + (sourceX << 2);
            }
            for (byteIndex = 0; byteIndex < (copyWidth * copyHeight) * tileBytes; byteIndex++) {
                if (*(u16 *)(patch + GRAPHICS_PATCH_BITMAP) == 0) {
                    if (rowByteOffset >= copyWidth * tileBytes) {
                        rowByteOffset = 0;
                        destinationPixels += tileBytes * (destinationWidth - copyWidth);
                        sourcePixels += tileBytes * (sourceWidth - copyWidth);
                    }
                } else {
                    if (rowByteOffset >= copyWidth * 4) {
                        rowByteOffset = 0;
                        destinationPixels += (destinationWidth - copyWidth) * 4;
                        sourcePixels += (sourceWidth - copyWidth) * 4;
                    }
                }
                *destinationPixels = *sourcePixels;
                rowByteOffset++;
                destinationPixels++;
                sourcePixels++;
            }
            if (resource) func_0210c5dc(resource);
        }
        patch = *(u8 **)(patch + GRAPHICS_PATCH_NEXT);
    }
    return 1;
}

extern char data_02151df0[];
/* Copy each listed NCLR palette bank into the destination palette, failing on invalid banks or missing files. */
s32 func_020f242c(void *destinationPalette, void *patchList)
{
    u8 *patch = *((u8 **)patchList);
    while (patch != NULL) {
        u8 *destinationData = *((u8 **)(((u8 *)destinationPalette) + PALETTE_PATCH_DATA));
        u16 destinationBank = *((u16 *)(patch + PALETTE_PATCH_DEST_BANK));
        u16 sourceBank = *((u16 *)(patch + PALETTE_PATCH_SOURCE_BANK));
        char path[PALETTE_PATCH_PATH_BYTES];
        void *sourcePalette;
        s32 fileSize;
        s32 fileBuffer;
        u8 *destination;
        u8 *source;
        u32 byteIndex;
        byteIndex = sourceBank;
        if ((destinationBank > PALETTE_PATCH_MAX_BANK) || (sourceBank > PALETTE_PATCH_MAX_BANK)) {
            return 0;
        }
        func_02005e80(path, data_02151df0, patch);
        fileBuffer = func_0210ab44(&sourcePalette, path, &fileSize);
        if (fileBuffer == 0) {
            return 0;
        }
        destination = destinationData + (destinationBank * PALETTE_PATCH_BANK_BYTES);
        source = (*((u8 **)(((u8 *)sourcePalette) + PALETTE_PATCH_DATA))) + (byteIndex * PALETTE_PATCH_BANK_BYTES);
        for (byteIndex = 0; byteIndex < PALETTE_PATCH_BANK_BYTES; byteIndex++) {
            *(destination++) = *(source++);
        }
        if (fileBuffer != 0) {
            func_0210c5dc((void *)fileBuffer);
        }
        patch = *((u8 **)(patch + PALETTE_PATCH_NEXT));
    }
    return 1;
}

BOOL func_020f24f4(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    return func_020f1ffc(arg0, arg1, arg2, arg3) != 0;
}

extern BOOL func_020f2104(void *, s32, s32, void *);
BOOL func_020f250c(void *arg0, s32 arg1, s32 arg2, void *arg3) {
    return func_020f2104(arg0, arg1, arg2, arg3) != 0;
}

/* Replace the active graphics pair, load its character and palette resources, and register it. */
BOOL func_020f2524(s32 characterName, s32 paletteName, s32 uploadMode, s32 characterPatchList, void *palettePatchList) {
    void **resources = func_0210c594(GRAPHICS_RESOURCE_PAIR_BYTES, data_02155c3c);
    func_0210a4a0();
    func_020f4870();
    resources[GRAPHICS_RESOURCE_PAIR_CHARACTER] = func_0210a4cc();
    if (!func_020f24f4(resources[GRAPHICS_RESOURCE_PAIR_CHARACTER], characterName, uploadMode, characterPatchList)) {
        return 0;
    }
    resources[GRAPHICS_RESOURCE_PAIR_PALETTE] = func_0210a7b4();
    if (!func_020f250c(resources[GRAPHICS_RESOURCE_PAIR_PALETTE], paletteName, uploadMode, palettePatchList)) {
        return 0;
    }
    func_020f4860(resources);
    return 1;
}

extern u32 data_02160c14[];
extern u8 data_02160c20[];
extern void func_020f37d0(void);
extern void func_0210db70(void *);
extern void *func_0210853c(void);
extern void func_0210aa14(void *);
/* Register the actor sprite draw-and-animation callback with its task argument. */
void func_020f25b0(u32 taskArgument) {
    data_02160c14[3] = (u32)func_020f37d0;
    data_02160c14[4] = taskArgument;
    func_0210db70(data_02160c20);
}

extern u8 data_02160c20[20];
extern s32 func_0210dba0(void *);
s32 func_020f25dc(void) {
    return func_0210dba0(&data_02160c20);
}

/* Allocate a sprite instance with a new draw object and default control fields. */
void *func_020f25f0(void) {
    SpriteInstance *instance = (SpriteInstance *)func_0210c594(sizeof(SpriteInstance), data_02155c3c);
    instance->unk_08 = 1;
    instance->unk_0c = 0xffff;
    instance->unk_10 = 0;
    instance->unk_18 = 0;
    instance->drawObject = func_0210853c();
    return instance;
}

extern void func_02108594(void *);
void func_020f2638(void **instance) {
    /* Destroy the sprite instance's draw object, then free the instance. */
    func_02108594(*instance);
    if (instance != NULL) {
        func_0210c5dc(instance);
    }
}

void func_020f265c(void **ownerHandle) {
    /* Release the owner's graphics attachment, its resource and buffers, then the owner handle. */
    if (ownerHandle != NULL) {
        u8 *owner = (u8 *)*ownerHandle;
        if (*(u8 **)(owner + GRAPHICS_OWNER_ATTACHMENT) != NULL) {
            func_0210aa14(*(void **)(*(u8 **)(owner + GRAPHICS_OWNER_ATTACHMENT) + GRAPHICS_ATTACHMENT_RESOURCE));
            if (*(void **)(*(u8 **)(owner + GRAPHICS_OWNER_ATTACHMENT) + GRAPHICS_ATTACHMENT_BUFFER_0) != NULL) {
                func_0210c5dc(*(void **)(*(u8 **)(owner + GRAPHICS_OWNER_ATTACHMENT) + GRAPHICS_ATTACHMENT_BUFFER_0));
                *(void **)(*(u8 **)(owner + GRAPHICS_OWNER_ATTACHMENT) + GRAPHICS_ATTACHMENT_BUFFER_0) = NULL;
            }
            if (*(void **)(*(u8 **)(owner + GRAPHICS_OWNER_ATTACHMENT) + GRAPHICS_ATTACHMENT_BUFFER_8) != NULL) {
                func_0210c5dc(*(void **)(*(u8 **)(owner + GRAPHICS_OWNER_ATTACHMENT) + GRAPHICS_ATTACHMENT_BUFFER_8));
                *(void **)(*(u8 **)(owner + GRAPHICS_OWNER_ATTACHMENT) + GRAPHICS_ATTACHMENT_BUFFER_8) = NULL;
            }
            if (*(void **)(owner + GRAPHICS_OWNER_ATTACHMENT) != NULL) {
                func_0210c5dc(*(void **)(owner + GRAPHICS_OWNER_ATTACHMENT));
                *(void **)(owner + GRAPHICS_OWNER_ATTACHMENT) = NULL;
            }
        }
        if (owner != NULL) {
            func_0210c5dc(owner);
        }
    }
    if (ownerHandle != NULL) {
        func_0210c5dc(ownerHandle);
    }
}

