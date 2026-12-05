/* 16 functions from 0x021221E4 to 0x021231B0 (main), found by ds-decomp. */
#include "common.h"
#include "sbc_render.h"
static inline void cross_021221e4(const s32 *a, const s32 *b, s32 *out) {
 s32 x=(a[1]*b[2]-a[2]*b[1])>>12;
 s32 y=(a[2]*b[0]-a[0]*b[2])>>12;
 s32 z=(a[0]*b[1]-a[1]*b[0])>>12;
 out[0]=x; out[1]=y; out[2]=z;
}
extern const u8 data_02144f4c[], data_02144f4d[], data_02144f4e[], data_02144f4f[];
typedef struct { s16 x, y; } Pair_02122b9c;

extern void *data_02155ee8;
extern void *data_02155ed8;
extern u16 *func_02120c74(u8 *);
extern void *func_02121090(void *, u16, u16);
extern u8 func_02121040(void *, u8);
extern void func_02122fa0(void *, u8, u8 *);
extern u8 func_02121068();
void func_02008df0(u8, void *, u32);
s32 func_02120e30(void *, void *);
#pragma opt_propagation off
s32 func_0212251c(s32 *, const s16 *, const s16 *, u32);
void func_02002274(s32 *, s32 *);
#pragma opt_propagation off

#pragma opt_propagation on

#pragma opt_propagation on

#pragma opt_propagation on

extern u16 func_02122684(u8 *, u32, u32);

#pragma optimization_level 3

u32 func_02122b9c(u8 *animation, u32 trackFlags, u32 valueOrOffset, s32 frame) {
    /* Sample packed sine/cosine keys, interpolating half- or quarter-rate rotation tracks. */
    u32 sampleFrame = (u32)frame, lastSampleFrame, firstIndex;
    s32 sine, cosine;
    if (trackFlags & TEXTURE_TRACK_CONSTANT) return valueOrOffset;
    animation += valueOrOffset;
    if (trackFlags & TEXTURE_TRACK_RATE_MASK) {
        lastSampleFrame = (u16)trackFlags;
        if (trackFlags & TEXTURE_TRACK_HALF_RATE) {
            if (sampleFrame & 1) {
                if (sampleFrame > lastSampleFrame) { sampleFrame = (lastSampleFrame >> 1) + 1; goto sample; }
                firstIndex = sampleFrame >> 1; goto average;
            }
            sampleFrame >>= 1;
        } else {
            u32 remainder = sampleFrame & 3;
            if (remainder) {
                if (sampleFrame > lastSampleFrame) { sampleFrame = (lastSampleFrame >> 2) + remainder; goto sample; }
                if (sampleFrame & 1) {
                    if (sampleFrame & 2) { sampleFrame >>= 2; firstIndex = sampleFrame + 1; } else { firstIndex = sampleFrame >> 2; sampleFrame = firstIndex + 1; }
                    sine = 3 * ((TextureRotationKey *)animation)[firstIndex].sine; sine += ((TextureRotationKey *)animation)[sampleFrame].sine; sine >>= 2;
                    cosine = 3 * ((TextureRotationKey *)animation)[firstIndex].cosine; cosine += ((TextureRotationKey *)animation)[sampleFrame].cosine; cosine >>= 2;
                    return (u16)sine | ((u32)cosine << 16);
                }
                firstIndex = sampleFrame >> 2; goto average;
            }
            sampleFrame >>= 2;
        }
    }
sample: return ((u32 *)animation)[sampleFrame];
average:
    sine = (((TextureRotationKey *)animation)[firstIndex].sine + (((TextureRotationKey *)animation) + firstIndex)[1].sine) >> 1;
    cosine = (((TextureRotationKey *)animation)[firstIndex].cosine + (((TextureRotationKey *)animation) + firstIndex)[1].cosine) >> 1;
    return (u16)sine | ((u32)cosine << 16);
}

extern u32 func_02122b9c(u8 *, u32, u32, s32);
void func_02122ca8(u8 *animation, u16 materialIndex, s32 frame, u32 *result) {
    /* Sample texture scale, rotation and translation, marking identity components. */
    u32 flags;
    s32 valueS;
    s32 valueT;
    u32 rotation;
    u32 *tracks;

    if ((animation + TEXTURE_SRT_DICT) != NULL && (u32)materialIndex < animation[9]) {
        u8 *entryBlock = (animation + TEXTURE_SRT_DICT) + *(u16 *)((animation + TEXTURE_SRT_DICT) + RESOURCE_DICT_ENTRY_OFFSET);
        tracks = (u32 *)(entryBlock + 4 + *(u16 *)entryBlock * (u32)materialIndex);
    } else {
        tracks = NULL;
    }

    flags = result[0];
    valueS = func_02122aa8(animation, tracks[TEXTURE_SRT_TRANSLATE_S_TRACK], tracks[TEXTURE_SRT_TRANSLATE_S_TRACK + 1], frame);
    valueT = func_02122aa8(animation, tracks[TEXTURE_SRT_TRANSLATE_T_TRACK], tracks[TEXTURE_SRT_TRANSLATE_T_TRACK + 1], frame);
    if (valueS == 0 && valueT == 0) {
        flags |= TEXTURE_SRT_TRANSLATION_IDENTITY;
    } else {
        result[TEX_SRT_TRANSLATE_T / 4] = valueT;
        result[TEX_SRT_TRANSLATE_S / 4] = valueS;
        flags &= ~TEXTURE_SRT_TRANSLATION_IDENTITY;
    }

    rotation = func_02122b9c(animation, tracks[TEXTURE_SRT_ROTATION_TRACK], tracks[TEXTURE_SRT_ROTATION_TRACK + 1], frame);
    if (rotation == TEXTURE_SRT_PACKED_IDENTITY_ROTATION) {
        flags |= TEXTURE_SRT_ROTATION_IDENTITY;
    } else {
        *(u16 *)((u8 *)result + TEX_SRT_SIN) = (u16)rotation;
        *(u16 *)((u8 *)result + TEX_SRT_COS) = (u16)(rotation >> 16);
        flags &= ~TEXTURE_SRT_ROTATION_IDENTITY;
    }

    valueS = func_02122aa8(animation, tracks[TEXTURE_SRT_SCALE_S_TRACK], tracks[TEXTURE_SRT_SCALE_S_TRACK + 1], frame);
    valueT = func_02122aa8(animation, tracks[TEXTURE_SRT_SCALE_T_TRACK], tracks[TEXTURE_SRT_SCALE_T_TRACK + 1], frame);
    if (valueS == TEXTURE_SRT_UNIT_SCALE && valueT == TEXTURE_SRT_UNIT_SCALE) {
        flags |= TEXTURE_SRT_SCALE_IDENTITY;
    } else {
        flags &= ~TEXTURE_SRT_SCALE_IDENTITY;
        result[TEX_SRT_SCALE_S / 4] = valueS;
        result[TEX_SRT_SCALE_T / 4] = valueT;
    }

    result[0] = flags;
}

extern void *data_02155ee0;
void func_02122da4(u8 *animationObject, u8 *animation, u8 *model) {
    /* Bind texture SRT animation tracks to model materials with matching names. */
    u32 trackIndex;
    u8 *materials;

    if (model != NULL && *(u32 *)(model + MODEL_MATERIAL_OFFSET) != 0) {
        materials = model + *(u32 *)(model + MODEL_MATERIAL_OFFSET);
    } else {
        materials = NULL;
    }

    *(void **)(animationObject + MATERIAL_ANIM_EVALUATOR) = data_02155ee0;
    animationObject[MATERIAL_ANIM_MATERIAL_COUNT] = model[MODEL_MATERIAL_COUNT];
    func_02008df0(0, animationObject + MATERIAL_ANIM_MAP, (u32)animationObject[MATERIAL_ANIM_MATERIAL_COUNT] * 2);

    for (trackIndex = 0; trackIndex < animation[TEXTURE_SRT_DICT + RESOURCE_DICT_COUNT]; trackIndex++) {
        void *materialName;
        s32 materialIndex;
        if ((animation + TEXTURE_SRT_DICT) != NULL && trackIndex < *(u8 *)(animation + TEXTURE_SRT_DICT + RESOURCE_DICT_COUNT)) {
            u8 *entryBlock = (animation + TEXTURE_SRT_DICT) + *(u16 *)((animation + TEXTURE_SRT_DICT) + RESOURCE_DICT_ENTRY_OFFSET);
            materialName = entryBlock + *(u16 *)(entryBlock + 2) + trackIndex * RESOURCE_DICT_NAME_BYTES;
        } else {
            materialName = NULL;
        }
        if (materials == NULL) {
            materialIndex = -1;
        } else {
            materialIndex = func_02120e30(materials + MODEL_MATERIAL_DICT, materialName);
        }
        if (materialIndex >= 0) {
            *(u16 *)(animationObject + MATERIAL_ANIM_MAP + materialIndex * 2) = (u16)(trackIndex | MATERIAL_ANIM_MAP_VALID);
        }
    }
}

extern void func_02122ca8(u8 *arg0, u16 arg1, s32 arg2, u32 *arg3);
void func_02122e70(u32 *result, u8 *animationObject, u32 trackIndex) {
    /* Sample a clamped texture SRT frame and enable texture-coordinate generation. */
    u8 *animation = *(u8 **)(animationObject + TEXTURE_SRT_ANIMATION_RESOURCE);
    s32 frame = *(s32 *)(animationObject + TEXTURE_SRT_ANIMATION_FRAME);
    s32 limit = *(u16 *)(animation + TEXTURE_SRT_FRAME_COUNT) << 12;

    if (frame >= limit) {
        frame = limit - 1;
    } else if (frame < 0) {
        frame = 0;
    }
    func_02122ca8(animation, (u16)trackIndex, frame >> 12, result);

    result[TEXTURE_PATTERN_RESULT_PARAM / 4] = (result[TEXTURE_PATTERN_RESULT_PARAM / 4] & ~TEXTURE_SRT_TEXGEN_MASK) | TEXTURE_SRT_TEXGEN_TEXCOORD;
    result[0] |= TEXTURE_SRT_RESULT_PRESENT;
}

extern void *data_02155ee4;
void func_02122ed0(u8 *animationObject, u8 *animation, u8 *model) {
    /* Bind texture-pattern tracks to model materials with matching resource names. */
    u32 trackIndex;
    u8 *materials;

    if (model != NULL && *(u32 *)(model + MODEL_MATERIAL_OFFSET) != 0) {
        materials = model + *(u32 *)(model + MODEL_MATERIAL_OFFSET);
    } else {
        materials = NULL;
    }

    *(void **)(animationObject + MATERIAL_ANIM_EVALUATOR) = data_02155ee4;
    animationObject[MATERIAL_ANIM_MATERIAL_COUNT] = model[MODEL_MATERIAL_COUNT];
    *(void **)(animationObject + MATERIAL_ANIM_RESOURCE) = animation;
    func_02008df0(0, animationObject + MATERIAL_ANIM_MAP, (u32)animationObject[MATERIAL_ANIM_MATERIAL_COUNT] * 2);

    for (trackIndex = 0; trackIndex < animation[TEXTURE_PATTERN_ANIM_DICT + RESOURCE_DICT_COUNT]; trackIndex++) {
        void *materialName;
        s32 materialIndex;
        if ((animation + TEXTURE_PATTERN_ANIM_DICT) != NULL && trackIndex < *(u8 *)(animation + TEXTURE_PATTERN_ANIM_DICT + RESOURCE_DICT_COUNT)) {
            u8 *entryBlock = (animation + TEXTURE_PATTERN_ANIM_DICT) + *(u16 *)((animation + TEXTURE_PATTERN_ANIM_DICT) + RESOURCE_DICT_ENTRY_OFFSET);
            materialName = entryBlock + *(u16 *)(entryBlock + 2) + trackIndex * RESOURCE_DICT_NAME_BYTES;
        } else {
            materialName = NULL;
        }
        if (materials == NULL) {
            materialIndex = -1;
        } else {
            materialIndex = func_02120e30(materials + MODEL_MATERIAL_DICT, materialName);
        }
        if (materialIndex >= 0) {
            *(u16 *)(animationObject + MATERIAL_ANIM_MAP + materialIndex * 2) = (u16)(trackIndex | MATERIAL_ANIM_MAP_VALID);
        }
    }
}

extern s32 func_02001fb0(s32, s32);
/* Bind texture parameters and dimensions into a texture animation result. */
void func_02122fa0(void *textureResource_, u8 textureIndex, u8 *result) {
    u8 *textureResource = (u8 *)textureResource_;
    u32 *textureInfo;
    u32 vramAddress;
    u32 width;
    u32 height;

    if (textureResource != NULL) {
        textureInfo = (u32 *)func_02120c74(textureResource + TEXTURE_PATTERN_DICTIONARY);
    } else {
        textureInfo = NULL;
    }

    if ((textureInfo[0] & TEXTURE_FORMAT_MASK) != TEXTURE_FORMAT_COMPRESSED_4X4) {
        vramAddress = ((u16)*(u32 *)(textureResource + TEXTURE_PATTERN_NORMAL_KEY)) & ~0xe0000000;
    } else {
        vramAddress = ((u16)*(u32 *)(textureResource + TEXTURE_PATTERN_COMPRESSED_KEY)) & ~0xe0000000;
    }

    *(u32 *)(result + TEXTURE_PATTERN_RESULT_PARAM) &= 0xc00f0000;
    *(u32 *)(result + TEXTURE_PATTERN_RESULT_PARAM) |= textureInfo[0] + vramAddress;

    *(u16 *)(result + TEX_SRT_WIDTH) = (u16)(textureInfo[1] & TEXTURE_PATTERN_SIZE_MASK);
    *(u16 *)(result + TEX_SRT_HEIGHT) = (u16)((textureInfo[1] & (TEXTURE_PATTERN_SIZE_MASK << TEXTURE_PATTERN_HEIGHT_SHIFT)) >> TEXTURE_PATTERN_HEIGHT_SHIFT);

    width = textureInfo[1] & TEXTURE_PATTERN_SIZE_MASK;
    height = (textureInfo[1] & (TEXTURE_PATTERN_SIZE_MASK << TEXTURE_PATTERN_HEIGHT_SHIFT)) >> TEXTURE_PATTERN_HEIGHT_SHIFT;

    *(s32 *)(result + TEXTURE_PATTERN_RESULT_RATIO_S) = (width == *(u16 *)(result + TEX_SRT_WIDTH))
        ? TEXTURE_FIXED_ONE
        : func_02001fb0(width << 12, *(u16 *)(result + TEX_SRT_WIDTH) << 12);

    *(s32 *)(result + TEXTURE_PATTERN_RESULT_RATIO_T) = (height == *(u16 *)(result + TEX_SRT_HEIGHT))
        ? TEXTURE_FIXED_ONE
        : func_02001fb0(height << 12, *(u16 *)(result + TEX_SRT_HEIGHT) << 12);
}

void func_02123074(u8 *textureResource, void *paletteName, u32 *result) {
    u32 dictionaryOffset;
    u16 *paletteInfo;
    u32 paletteBase, flags, paletteOffset;
    /* Resolve a named palette and store its VRAM base in the texture-pattern result. */
    if (textureResource == NULL || (dictionaryOffset = *(u16 *)(textureResource + TEXTURE_PALETTE_DICT_OFFSET)) == 0) {
        paletteInfo = NULL;
    } else {
        paletteInfo = func_02120c74(textureResource + dictionaryOffset);
    }
    paletteBase = (u16)(((u16)*(u32 *)(textureResource + TEXTURE_RESOURCE_PALETTE_KEY)) & ~0xe0000000u);
    flags = paletteInfo[PALETTE_INFO_FLAGS_HALFWORD];
    paletteOffset = paletteInfo[PALETTE_INFO_OFFSET_HALFWORD];
    if ((flags & PALETTE_INFO_FOUR_COLOR) == 0) {
        paletteOffset = (u16)(paletteOffset >> 1);
        paletteBase = (u16)(paletteBase >> 1);
    }
    result[5] = paletteOffset + paletteBase;
}

/* Sample a clamped texture-pattern frame and apply its texture and optional palette. */
void func_021230d8(u8 *result, u8 *animation, s32 trackIndex) {
    u8 *resource = *(u8 **)(animation + TEXTURE_PATTERN_ANIMATION_RESOURCE);
    s32 frame = *(s32 *)(animation + TEXTURE_PATTERN_ANIMATION_FRAME);
    s32 limit = *(u16 *)(resource + TEXTURE_PATTERN_FRAME_COUNT) << 12;
    u8 *key;
    u8 paletteIndex;
    if (frame >= limit) {
        frame = limit - 1;
    } else if (frame < 0) {
        frame = 0;
    }
    key = func_02121090(resource, (u16)trackIndex, (u16)(frame >> 12));
    func_02122fa0(*(void **)(animation + TEXTURE_PATTERN_ANIMATION_TEXTURE_RESOURCE), func_02121040(resource, *(u8 *)(key + TEXTURE_PATTERN_KEY_TEXTURE)), result);
    paletteIndex = *(u8 *)(key + TEXTURE_PATTERN_KEY_PALETTE);
    if (paletteIndex != TEXTURE_PATTERN_NO_PALETTE) {
        func_02123074(*(void **)(animation + TEXTURE_PATTERN_ANIMATION_TEXTURE_RESOURCE), func_02121068(resource, paletteIndex), result);
    }
}

/* Initialize visibility animation with an enabled identity mapping for every model node. */
void func_02123168(u8 *animation, u8 *resource, u8 * __restrict model) {
    u32 nodeIndex;
    *(void **)(animation + NITRO_ANIM_EVALUATE) = data_02155ed8;
    animation[NITRO_ANIM_MAP_COUNT] = model[MODEL_NODE_COUNT];
    *(void **)(animation + NITRO_ANIM_RESOURCE) = resource;
    for (nodeIndex = 0; nodeIndex < animation[NITRO_ANIM_MAP_COUNT]; nodeIndex++) {
        *(u16 *)(animation + NITRO_ANIM_MAP + nodeIndex * 2) = (u16)(nodeIndex | NITRO_ANIM_MAP_ENABLED);
    }
}

