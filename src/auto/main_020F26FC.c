/* 2 functions from 0x020F26FC to 0x020F36B0 (main), found by ds-decomp. */
#include "common.h"
typedef struct {void *model,*modelData,*animation,*animationData,*pack,*texture;} Resource_020f2a5c;
typedef struct {u8 flags,pad;u16 index;} Frame_020f2a5c;

extern char data_02151df8[];
extern char data_02151e18[];
extern u32 data_02160c14[3];
extern char data_02151e38[];
extern char data_02151e54[];
extern char data_02151e74[];
extern char data_02151e98[];
extern char data_02151eb4[];
extern char data_02151ed4[];
extern void *data_02155c3c;

extern char data_02151ef8[],data_02151f18[],data_02151f38[],data_02151f48[],data_02151f58[];
extern char data_02151f68[],data_02151f6c[],data_02151f74[],data_02151f7c[],data_02151fa4[];
extern u8 *data_02160a6c;
extern void func_021167f0(void *,void *);
extern void *func_0210a7b4(void);
extern s32 func_0210a7e4(void *,char *,s32);
extern void func_0210c5dc(void *);
extern u8 *func_0210835c(void);
extern void *func_0210abb8(void *,char *,void *);
extern void *func_0210ac2c(void *,char *,void *);
extern s32 func_02109f84(void *);
extern void func_020f36b0(u8 *,s32,s32);
extern void *func_02117630(void *,s32);
extern void func_02119000(void *,void *,void *);
extern void func_02108680(void *,s32,s32);
extern void *func_020eaa24(void *,void *);
#pragma optimization_level 0
extern void func_02005e80(char *, const char *, ...);
extern void *func_021092d8(char *);
extern s32 func_02092ab0(void *, u16);
extern u32 func_0210cd20(void *, s32);
extern s32 func_02108620(void *, char *, char *, char *, s32);
extern void func_021093b0(void *);
extern u8 *func_02109f3c(void *);
extern s32 func_020020bc(u16, s32);
extern s32 func_02002080(u16, s32);
extern u8 *func_0210c594(u32, void *);
extern s32 func_021086d4(void *, u16);
#pragma opt_propagation off
/* Load battle sprite assets from the ID CSV and cache flags for animation pairs. */
s32 func_020f26fc(Resource_020f2a5c *resource, u16 spriteId, u8 resourceKind) {
    char csvPath[64];
    char cellPath[60];
    char characterPath[50];
    char palettePath[50];
    s32 rowId;
    BattleSpriteFramePair *framePairs;
    struct { u16 pairCount; u16 animationCount; } sizes;
    void *csv = 0;
    BattleSpriteFramePair *framePair;
    Resource_020f2a5c *cachedResource;
    s32 animationIndex;
    s32 pairIndex;
    s32 entryInPair;

    switch (resourceKind) {
    case BATTLE_SPRITE_NORMAL:
        func_02005e80(csvPath, data_02151df8);
        break;
    case BATTLE_SPRITE_BOSS:
        func_02005e80(csvPath, data_02151e18);
        break;
    }

    data_02160c14[0] = 0;
    data_02160c14[1] = 0;
    data_02160c14[2] = 0;

    csv = func_021092d8(csvPath);
    if (csv == 0) {
        (void)csv;
    }

    rowId = func_02092ab0(csv, spriteId);
    if (rowId != -1) {
        data_02160c14[0] = func_0210cd20(csv, 0);
        data_02160c14[1] = func_0210cd20(csv, 0);
        data_02160c14[2] = func_0210cd20(csv, 0);
    }

    if (data_02160c14[0] != 0 && data_02160c14[1] != 0 && data_02160c14[2] != 0) {
        switch (resourceKind) {
        case BATTLE_SPRITE_NORMAL:
            func_02005e80(cellPath, data_02151e38, data_02160c14[0]);
            func_02005e80(characterPath, data_02151e54, data_02160c14[1]);
            func_02005e80(palettePath, data_02151e74, data_02160c14[2]);
            break;
        case BATTLE_SPRITE_BOSS:
            func_02005e80(cellPath, data_02151e98, data_02160c14[0]);
            func_02005e80(characterPath, data_02151eb4, data_02160c14[1]);
            func_02005e80(palettePath, data_02151ed4, data_02160c14[2]);
            break;
        }
        if (func_02108620(resource->model, cellPath, characterPath, palettePath, 0) == 0) {
            return 0;
        }
    }

    if (csv != 0) {
        func_021093b0(csv);
        csv = 0;
    }

    cachedResource = (Resource_020f2a5c *)func_02109f3c(*(void **)(*(u8 **)((u8 *)resource->model + 0x58) + 8));
    if (cachedResource->pack == 0) {
        sizes.animationCount = *(u16 *)(*(u8 **)(*(u8 **)((u8 *)resource->model + 0x58) + 0xc));
        sizes.pairCount = (func_020020bc(sizes.animationCount, 2) ? 1 : 0) + func_02002080(sizes.animationCount, 2);
        framePairs = (BattleSpriteFramePair *)func_0210c594(sizes.pairCount * 4, data_02155c3c);
        framePair = framePairs;
        for (pairIndex = 0; pairIndex < sizes.pairCount; pairIndex++, framePair++) {
            animationIndex = pairIndex * 2;
            framePair->index = animationIndex;
            framePair->flags = 0;
            for (entryInPair = 0; entryInPair < 2; animationIndex++, entryInPair++) {
                if (sizes.animationCount <= animationIndex) {
                    break;
                }
                if ((func_021086d4(resource->model, animationIndex) == 0) == 0) {
                    framePair->flags |= (u8)(1 << entryInPair);
                }
            }
        }
        cachedResource->pack = framePairs;
    }

    resource->pack = cachedResource->pack;
    return 1;
}
#pragma opt_propagation on
