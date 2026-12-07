/* 24 functions from 0x0211CDC8 to 0x0211DDAC (main), found by ds-decomp. */
#include "common.h"
#include "model_instance.h"

extern u8 data_021701fc[];
extern u8 data_0217032c[];
extern u8 data_02170248[];
extern u8 data_021702fc[];
extern u8 data_021702b8[];
extern u8 data_0217035c[];
extern void func_02001194(u8 *, u8 *);
extern void func_02001508(u8 *, u8 *, u8 *);
extern void func_02001160(u8 *, u8 *, u32, u32, u32);
extern void func_0211d814(void);
extern void func_0200439c(void);
extern void func_020043f8(void *, u32, u32);
extern void func_02004544(void);
extern void func_02004588(void);
extern void func_020045bc(void *, u32, u32);
extern void func_0200462c(void);
extern void func_021205ec(u32, void *, s32);
extern s32 func_0211d144(void *, void *);
extern s32 func_0211d3a0(void *, void *);
void func_0211d238(u8 *);
void func_0211d49c(u8 *arg0);

static inline u8 *get_material_0211cf5c(u8 *base, u32 idx);
static inline void *get_res_data_by_idx(const u8 *dict, u32 idx) {
    if (dict != NULL && idx < *(const u8 *)(dict + 1)) {
        u16 ofs = *(const u16 *)(dict + 6);
        u16 unit = *(const u16 *)(dict + ofs);
        return (void *)((dict + ofs + 4) + unit * idx);
    }
    return NULL;
}
static inline u8 *get_material_0211cf5c(u8 *base, u32 idx) {
 if (base) { u32 *entry=get_res_data_by_idx(base+4,idx); if(entry) return base+*entry; }
 return NULL;
}
/* Upload normal and compressed texture data, optionally managing the VRAM transfer session. */
void func_0211cdc8(u8 *textureResource, BOOL manageTransfer) {
    u32 textureSize;

    if (manageTransfer) {
        func_0200439c();
    }
    textureSize = (u32)*(u16 *)(textureResource + TEXTURE_RESOURCE_NORMAL_SIZE) << 3;
    if (textureSize != 0) {
        func_020043f8(textureResource + *(u32 *)(textureResource + TEXTURE_RESOURCE_NORMAL_DATA), (*(u32 *)(textureResource + TEXTURE_RESOURCE_NORMAL_KEY) & 0xffff) << 3, textureSize);
        *(u16 *)(textureResource + TEXTURE_RESOURCE_NORMAL_FLAGS) |= TEXTURE_RESOURCE_LOADED;
    }
    {
        u32 indexDataOffset;
        u32 compressedSize = (u32)*(u16 *)(textureResource + TEXTURE_RESOURCE_COMPRESSED_SIZE) << 3;
        u32 textureAddress;
        if (compressedSize != 0) {
            textureAddress = (*(u32 *)(textureResource + TEXTURE_RESOURCE_COMPRESSED_KEY) & 0xffff) << 3;
            indexDataOffset = *(u32 *)(textureResource + TEXTURE_RESOURCE_COMPRESSED_INDEX_DATA);
            func_020043f8(textureResource + *(u32 *)(textureResource + TEXTURE_RESOURCE_COMPRESSED_DATA), textureAddress, compressedSize);
            func_020043f8(textureResource + indexDataOffset, 0x20000 + ((textureAddress & 0x1ffff) >> 1) + ((textureAddress & 0x40000) >> 2), compressedSize >> 1);
            *(u16 *)(textureResource + TEXTURE_RESOURCE_COMPRESSED_FLAGS) |= TEXTURE_RESOURCE_LOADED;
        }
    }
    if (manageTransfer) {
        func_02004544();
    }
}

/* Detach requested normal and compressed VRAM keys and clear their loaded flags. */
void func_0211ce80(u8 *textureResource, u32 *normalKeyOut, u32 *compressedKeyOut) {
    if (normalKeyOut != NULL) {
        *(u16 *)(textureResource + TEXTURE_RESOURCE_NORMAL_FLAGS) &= ~TEXTURE_RESOURCE_LOADED;
        void *key = *(void **)(textureResource + TEXTURE_RESOURCE_NORMAL_KEY);
        *normalKeyOut = (u32)key;
        *(u32 *)(textureResource + TEXTURE_RESOURCE_NORMAL_KEY) = 0;
    }
    if (compressedKeyOut != NULL) {
        *(u16 *)(textureResource + TEXTURE_RESOURCE_COMPRESSED_FLAGS) &= ~TEXTURE_RESOURCE_LOADED;
        void *key = *(void **)(textureResource + TEXTURE_RESOURCE_COMPRESSED_KEY);
        *compressedKeyOut = (u32)key;
        *(u32 *)(textureResource + TEXTURE_RESOURCE_COMPRESSED_KEY) = 0;
    }
}

u32 func_0211ced0(u8 *arg0) {
    if (arg0 != NULL) {
        return (u32)*(u16 *)(arg0 + 0x30) << 3;
    }
    return 0;
}

void func_0211cee4(u8 *arg0, u32 arg1) {
    *(u32 *)(arg0 + 0x2c) = arg1;
}

/* Upload the resource's texture palette, optionally opening and closing the VRAM transfer session. */
void func_0211ceec(u8 *textureResource, BOOL manageTransfer) {
    if (manageTransfer) func_02004588();
    func_020045bc(textureResource + *(u32 *)(textureResource + TEXTURE_RESOURCE_PALETTE_DATA), (*(u32 *)(textureResource + TEXTURE_RESOURCE_PALETTE_KEY) & 0xffff) << 3, *(u16 *)(textureResource + TEXTURE_RESOURCE_PALETTE_SIZE) << 3);
    *(u16 *)(textureResource + TEXTURE_RESOURCE_PALETTE_FLAGS) |= TEXTURE_RESOURCE_LOADED;
    if (manageTransfer) func_0200462c();
}

#pragma schedule off
/* Detach the texture palette's VRAM key and clear its loaded flag. */
u32 func_0211cf3c(u8 *textureResource) {
    u32 paletteKey;
    *(u16 *)(textureResource + TEXTURE_RESOURCE_PALETTE_FLAGS) &= ~TEXTURE_RESOURCE_LOADED;
    paletteKey = *(u32 *)(textureResource + TEXTURE_RESOURCE_PALETTE_KEY);
    *(u32 *)(textureResource + TEXTURE_RESOURCE_PALETTE_KEY) = 0;
    return paletteKey;
}

s32 func_02001fb0(s32,s32);
#pragma peephole off
/* Bind a texture address and dimension scales to every material named by the descriptor. */
void func_0211cf5c(void *materials,void *binding,void *textureResource,void *textureInfo){
 u8 *materialBase=materials,*descriptor=binding,*texture=textureResource;
 u32 *info=textureInfo;
 u32 materialIndex=0;
 u32 textureAddress;
 u8 *indices=materialBase+*(u16 *)descriptor;
 u32 textureKey;
 if((info[0]&TEXTURE_FORMAT_MASK)!=TEXTURE_FORMAT_COMPRESSED_4X4)textureKey=((u16)*(u32 *)(texture+8)) & ~0xe0000000;
 else textureKey=((u16)*(u32 *)(texture+0x18)) & ~0xe0000000;
 textureAddress=textureKey;
 for(;materialIndex<descriptor[2];materialIndex++){
 u32 height;
 u8 *material;
 u32 index=indices[materialIndex];
 material=get_material_0211cf5c(materialBase,index);
 *(u32 *)(material+MATERIAL_TEXTURE_PARAM)|=info[0]+textureAddress;
 {u32 dimensions=info[1];u32 width=dimensions&0x7ff;height=(dimensions&0x3ff800)>>11;
 *(u32 *)(material+MATERIAL_TEXTURE_SCALE_S)=width==*(u16 *)(material+MATERIAL_ORIGINAL_WIDTH)?TEXTURE_FIXED_ONE:func_02001fb0(width<<12,*(u16 *)(material+MATERIAL_ORIGINAL_WIDTH)<<12);
 }
 *(u32 *)(material+MATERIAL_TEXTURE_SCALE_T)=height==*(u16 *)(material+MATERIAL_ORIGINAL_HEIGHT)?TEXTURE_FIXED_ONE:func_02001fb0(height<<12,*(u16 *)(material+MATERIAL_ORIGINAL_HEIGHT)<<12);
 }
 descriptor[3]|=1;
}
#pragma peephole on
/* Clear bound texture parameters and restore unit scales for the listed materials. */
void func_0211d08c(u8 *materials, u8 *binding) {
    u8 *materialIndices = materials + *(u16 *)binding;
    u32 materialIndex;
    for (materialIndex = 0; materialIndex < *(u8 *)(binding + MATERIAL_BINDING_INDEX_COUNT); materialIndex++) {
        u8 index = materialIndices[materialIndex];
        u8 *material;
        if (materials != NULL) {
            u32 *entry = (u32 *)get_res_data_by_idx(materials + MATERIAL_DICTIONARY_OFFSET, index);
            if (entry != NULL) {
                material = materials + *entry;
                goto got_material;
            }
        }
        material = NULL;
    got_material:
        *(u32 *)(material + MATERIAL_TEXTURE_PARAM) &= MATERIAL_UNBOUND_TEXTURE_PARAM_MASK;
        *(u32 *)(material + MATERIAL_TEXTURE_SCALE_S) = TEXTURE_FIXED_ONE;
        *(u32 *)(material + MATERIAL_TEXTURE_SCALE_T) = TEXTURE_FIXED_ONE;
    }
    *(u8 *)(binding + MATERIAL_TEXTURE_BINDING_FLAGS) &= ~MATERIAL_TEXTURE_BOUND;
}

void *func_02120c74(void *, void *);
void func_0211cf5c(void *, void *, void *, void *);
#pragma opt_propagation off
#pragma opt_common_subs off
#pragma opt_strength_reduction off
/* Bind each model texture name to its resource and report whether all names were found. */
s32 func_0211d144(void *model, void *textureResource) {
    s32 zero = 0;
    u8 *dictionary;
    u32 textureIndex;
    s32 allFound;
    u8 *materials;
    if (model && *(u32 *)((u8 *)model + 8)) materials = (u8 *)model + *(u32 *)((u8 *)model + 8);
    else materials = NULL;
    dictionary = materials + *(u16 *)materials;
    allFound = 1;
    for (textureIndex = 0; textureIndex < dictionary[RESOURCE_DICT_COUNT]; textureIndex++) {
        u8 *textureName;
        void *textureInfo;
        if (dictionary && textureIndex < dictionary[RESOURCE_DICT_COUNT]) {
            u8 *entryBlock = dictionary + *(u16 *)(dictionary + RESOURCE_DICT_ENTRY_OFFSET);
            textureName = entryBlock + *(u16 *)(entryBlock + 2) + textureIndex * RESOURCE_DICT_NAME_BYTES;
        } else textureName = (u8 *)zero;
        if (textureResource) textureInfo = func_02120c74((u8 *)textureResource + 0x3c, textureName);
        else textureInfo = (void *)zero;
        if (textureInfo) {
            u8 *binding;
            if (dictionary && textureIndex < dictionary[RESOURCE_DICT_COUNT]) {
                binding = dictionary + *(u16 *)(dictionary + RESOURCE_DICT_ENTRY_OFFSET);
                binding = *(u16 *)binding * textureIndex + (binding + 4);
            } else binding = (u8 *)zero;
            if (!(binding[3] & 1)) func_0211cf5c(materials, binding, textureResource, textureInfo);
        } else allFound = zero;
    }
    return allFound;
}
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_propagation on
/* Release every active texture binding in the model's material block. */
void func_0211d238(u8 *model) {
    u8 *materials = (model != NULL && *(u32 *)(model + MODEL_MATERIAL_BLOCK_OFFSET) != 0) ? (model + *(u32 *)(model + MODEL_MATERIAL_BLOCK_OFFSET)) : NULL;
    u8 *textureBindings = materials + *(u16 *)(materials + MATERIAL_TEXTURE_DICT_OFFSET);
    u32 bindingIndex;
    for (bindingIndex = 0; bindingIndex < *(u8 *)(textureBindings + RESOURCE_DICT_COUNT); bindingIndex++) {
        u8 *binding = (u8 *)get_res_data_by_idx(textureBindings, bindingIndex);
        if (binding[MATERIAL_TEXTURE_BINDING_FLAGS] & MATERIAL_TEXTURE_BOUND) {
            func_0211d08c(materials, binding);
        }
    }
}

#pragma scheduling off
/* Bind a palette VRAM address to every material listed by the palette descriptor. */
void func_0211d2c4(u8 *materials, u8 *binding, u8 *textureResource, u16 *paletteInfo) {
    u16 paletteOffset, paletteKey;
    BOOL fourColor;
    u8 *materialIndices;
    u32 materialIndex;
    paletteKey = (u16)*(u32 *)(textureResource + TEXTURE_RESOURCE_PALETTE_KEY);
    fourColor = paletteInfo[PALETTE_INFO_FLAGS_HALFWORD] & PALETTE_INFO_FOUR_COLOR;
    materialIndices = materials + *(u16 *)binding;
    paletteKey &= ~0xe0000000;
    paletteOffset = paletteInfo[PALETTE_INFO_OFFSET_HALFWORD];
    if (!fourColor) {
        paletteOffset >>= 1;
        paletteKey >>= 1;
    }
    for (materialIndex = 0; materialIndex < binding[MATERIAL_BINDING_INDEX_COUNT]; materialIndex++) {
        u8 *material;
        u32 index = materialIndices[materialIndex];
        if (materials != NULL) {
            u32 *entry = (u32 *)get_res_data_by_idx(materials + 4, index);
            if (entry != NULL) {
                material = materials + *entry;
                goto got_material;
            }
        }
        material = NULL;
    got_material:
        *(u16 *)(material + MATERIAL_PALETTE_BASE) = paletteOffset + paletteKey;
    }
    binding[MATERIAL_PALETTE_BINDING_FLAGS] |= MATERIAL_PALETTE_BOUND;
}

s32 func_0211d3a0(void *modelResource, void *textureResource) {
    /* Bind each model palette name to the texture resource, reporting any missing palettes. */
    u8 *model = (u8 *)modelResource;
    u8 *texture = (u8 *)textureResource;
    u8 *materials = (model != NULL && *(u32 *)(model + MODEL_MATERIAL_BLOCK_OFFSET) != 0) ? (model + *(u32 *)(model + MODEL_MATERIAL_BLOCK_OFFSET)) : NULL;
    u8 *paletteBindings = materials + *(u16 *)(materials + MATERIAL_PALETTE_DICT_OFFSET);
    u32 bindingIndex;
    s32 allFound = 1;

    for (bindingIndex = 0; bindingIndex < paletteBindings[RESOURCE_DICT_COUNT]; bindingIndex++) {
        u8 *paletteName;
        u16 *palette;
        if (paletteBindings != NULL && bindingIndex < *(volatile u8 *)(paletteBindings + RESOURCE_DICT_COUNT)) {
            u8 *entryBlock = paletteBindings + *(u16 *)(paletteBindings + RESOURCE_DICT_ENTRY_OFFSET);
            paletteName = (entryBlock + *(u16 *)(entryBlock + 2)) + (bindingIndex << 4);
        } else {
            paletteName = NULL;
        }
        palette = (texture != NULL && *(u16 *)(texture + TEXTURE_PALETTE_DICT_OFFSET) != 0) ? (u16 *)func_02120c74(texture + *(u16 *)(texture + TEXTURE_PALETTE_DICT_OFFSET), paletteName) : NULL;
        if (palette != NULL) {
            u8 *binding;
            if (paletteBindings != NULL && bindingIndex < paletteBindings[RESOURCE_DICT_COUNT]) {
                u16 entryStride = *(u16 *)(paletteBindings + *(u16 *)(paletteBindings + RESOURCE_DICT_ENTRY_OFFSET));
                binding = (paletteBindings + *(u16 *)(paletteBindings + RESOURCE_DICT_ENTRY_OFFSET) + 4) + entryStride * bindingIndex;
            } else {
                binding = NULL;
            }
            if (!(binding[MATERIAL_PALETTE_BINDING_FLAGS] & MATERIAL_PALETTE_BOUND)) {
                func_0211d2c4(materials, binding, texture, palette);
            }
        } else {
            allFound = 0;
        }
    }
    return allFound;
}

#pragma scheduling reset
/* Clear the bound flag on every palette binding in the model. */
void func_0211d49c(u8 *model) {
    u8 *materials = (model != NULL && *(u32 *)(model + MODEL_MATERIAL_BLOCK_OFFSET) != 0) ? (model + *(u32 *)(model + MODEL_MATERIAL_BLOCK_OFFSET)) : NULL;
    u8 *paletteBindings = materials + *(u16 *)(materials + MATERIAL_PALETTE_DICT_OFFSET);
    u32 bindingIndex;
    for (bindingIndex = 0; bindingIndex < *(u8 *)(paletteBindings + RESOURCE_DICT_COUNT); bindingIndex++) {
        u8 *binding = (u8 *)get_res_data_by_idx(paletteBindings, bindingIndex);
        if (binding[MATERIAL_PALETTE_BINDING_FLAGS] & MATERIAL_PALETTE_BOUND) {
            binding[MATERIAL_PALETTE_BINDING_FLAGS] &= ~MATERIAL_PALETTE_BOUND;
        }
    }
}

/* Bind textures and palettes for every model in the resource, reporting missing names. */
s32 func_0211d520(u8 *modelSet, void *textureResource) {
    u32 modelIndex;
    s32 allFound = 1;
    for (modelIndex = 0; modelIndex < *(u8 *)(modelSet + MODEL_SET_COUNT); modelIndex++) {
        u8 *model = NULL;
        if (modelSet != NULL) {
            u32 *entry = (u32 *)get_res_data_by_idx(modelSet + MODEL_SET_DICTIONARY, modelIndex);
            if (entry != NULL) {
                model = modelSet + *entry;
                goto got_model;
            }
        }
        model = NULL;
    got_model:
        allFound &= func_0211d144(model, textureResource);
        allFound &= func_0211d3a0(model, textureResource);
    }
    return allFound;
}

/* Remove texture and palette bindings from every model in a model-set resource. */
void func_0211d5d0(u8 *modelSet) {
    u32 modelIndex;
    for (modelIndex = 0; modelIndex < *(u8 *)(modelSet + MODEL_SET_COUNT); modelIndex++) {
        u8 *model;
        if (modelSet != NULL) {
            u32 *entry = (u32 *)get_res_data_by_idx(modelSet + MODEL_SET_DICTIONARY, modelIndex);
            if (entry != NULL) {
                model = modelSet + *entry;
                goto got_model;
            }
        }
        model = NULL;
    got_model:
        func_0211d238(model);
        func_0211d49c(model);
    }
}

extern u8 data_02170204[];
extern void func_020010d8(void *);
extern void func_02001834(void *);
extern void func_02000cb4(void *);
void func_020010d8(void *);
/* Initialize global 3D commands, identity matrices, lighting, and base transforms. */
void func_0211d664(void) {
    u8 *globalState = data_021701fc;
    *(u32 *)(globalState + 0x00) = 0x17101610;
    *(u32 *)(globalState + 0x04) = 0;
    *(u32 *)(globalState + 0x48) = 2;
    *(u32 *)(globalState + 0x7c) = 0x32323232;
    *(u32 *)(globalState + 0x90) = 0x60293130;
    *(u32 *)(globalState + 0xa4) = 0x33333333;
    *(u32 *)(globalState + 0xb8) = 0x002a1b19;
    func_020010d8(data_02170248);
    func_02001834(data_02170204);
    *(u32 *)(globalState + 0x80) = 0x2d8b62d8;
    *(u32 *)(globalState + 0x84) = 0x40000200;
    *(u32 *)(globalState + 0x88) = 0x800001ff;
    *(u32 *)(globalState + 0x8c) = 0xc0080000;
    *(u32 *)(globalState + 0x94) = 0x4210c210;
    *(u32 *)(globalState + 0x98) = 0x4210c210;
    *(u32 *)(globalState + 0x9c) = 0x001f008f;
    *(u32 *)(globalState + 0xa0) = 0xbfff0000;
    *(u32 *)(globalState + 0xa8) = 0x00007fff;
    *(u32 *)(globalState + 0xac) = 0x4000001f;
    *(u32 *)(globalState + 0xb0) = 0x800003e0;
    *(u32 *)(globalState + 0xb4) = 0xc0007c00;
    *(u32 *)(globalState + G3D_GLB_BASE_TRANSLATION_X) = 0;
    *(u32 *)(globalState + G3D_GLB_BASE_TRANSLATION_Y) = 0;
    *(u32 *)(globalState + G3D_GLB_BASE_TRANSLATION_Z) = 0;
    func_02000cb4(data_021702b8);
    *(u32 *)(globalState + G3D_GLB_BASE_SCALE_X) = G3D_FX_ONE;
    *(u32 *)(globalState + G3D_GLB_BASE_SCALE_Y) = G3D_FX_ONE;
    *(u32 *)(globalState + G3D_GLB_BASE_SCALE_Z) = G3D_FX_ONE;
    *(u32 *)(globalState + 0xf8) = 0;
    *(u32 *)(globalState + G3D_GLB_FLAGS) = 0;
    *(u32 *)(globalState + 0x248) = 0;
    *(u32 *)(globalState + 0x244) = 0;
    *(u32 *)(globalState + 0x240) = 0;
    *(u32 *)(globalState + 0x254) = 0;
    *(u32 *)(globalState + 0x24c) = 0;
    *(u32 *)(globalState + 0x250) = G3D_FX_ONE;
    *(u32 *)(globalState + 0x25c) = 0;
    *(u32 *)(globalState + 0x258) = 0;
    *(u32 *)(globalState + 0x260) = -G3D_FX_ONE;
}

/* Submit the global geometry command block and clear its two matrix-state flags. */
void func_0211d7a4(void) {
    u32 *globalState = (u32 *)data_021701fc;
    func_021205ec(globalState[G3D_GLB_COMMAND_WORD], globalState + G3D_GLB_PARAMETER_WORD, G3D_GLB_PARAMETER_WORDS);
    globalState[G3D_GLB_FLAGS_WORD] &= ~1;
    globalState[G3D_GLB_FLAGS_WORD] &= ~2;
}

/* Compute the inverse view matrix on demand and return its cached storage. */
void *func_0211d7d4(void) {
    u8 *globalState = data_021701fc;
    if ((*(u32 *)(globalState + G3D_GLB_FLAGS) & G3D_GLB_INVERSE_VIEW_VALID) == 0) {
        func_02001194(data_02170248, data_021702fc);
        *(u32 *)(globalState + G3D_GLB_FLAGS) |= G3D_GLB_INVERSE_VIEW_VALID;
    }
    return data_021702fc;
}

/* Rebuild the scaled base-camera matrix and its inverse. */
void func_0211d814(void) {
    u8 *const baseCameraMatrix = data_0217032c;
    func_02001508(data_021702b8, data_02170248, baseCameraMatrix);
    func_02001160(baseCameraMatrix, baseCameraMatrix, *(u32 *)(data_021701fc + G3D_GLB_BASE_SCALE_X), *(u32 *)(data_021701fc + G3D_GLB_BASE_SCALE_Y), *(u32 *)(data_021701fc + G3D_GLB_BASE_SCALE_Z));
    func_02001194(baseCameraMatrix, data_0217035c);
}

/* Lazily compute and return the cached inverse base-camera matrix. */
void *func_0211d878(void) {
    u8 *globalState = data_021701fc;
    if ((*(u32 *)(globalState + G3D_GLB_FLAGS) & G3D_GLB_INVERSE_BASE_CAMERA_VALID) == 0) {
        func_0211d814();
        *(u32 *)(globalState + G3D_GLB_FLAGS) |= G3D_GLB_INVERSE_BASE_CAMERA_VALID;
    }
    return data_0217032c;
}

extern u8 data_0217035c[];
/* Return the cached inverse base-camera matrix, calculating it on first use. */
void *func_0211d8ac(void) {
    u8 *globalState = data_021701fc;
    if ((*(u32 *)(globalState + G3D_GLB_FLAGS) & G3D_GLB_INVERSE_BASE_CAMERA_VALID) == 0) {
        func_0211d814();
        *(u32 *)(globalState + G3D_GLB_FLAGS) |= G3D_GLB_INVERSE_BASE_CAMERA_VALID;
    }
    return data_0217035c;
}

extern u8 data_02170248[];
extern u8 data_021702fc[];
extern void func_02001194(u8 *, u8 *);
extern u8 data_021702b8[];
extern void func_02001508(u8 *, u8 *, u8 *);
extern void func_02001160(u8 *, u8 *, u32, u32, u32);
/* Evaluate each enabled mapping in the animation list into the shared result. */
s32 func_0211d8e0(u32 *result, u8 *animation, u32 targetIndex) {
    s32 evaluated = 0;
    while (animation != NULL) {
        if (targetIndex < *(u8 *)(animation + NITRO_ANIM_MAP_COUNT)) {
            u16 mapping = *(u16 *)(animation + NITRO_ANIM_MAP + targetIndex * 2);
            if ((mapping & NITRO_ANIM_MAP_FLAGS) == NITRO_ANIM_MAP_ENABLED) {
                void (*evaluate)(u32 *, u8 *, u32) = *(void (**)(u32 *, u8 *, u32))(animation + NITRO_ANIM_EVALUATE);
                if (evaluate != NULL) {
                    evaluate(result, animation, mapping & NITRO_ANIM_MAP_INDEX);
                    evaluated = 1;
                }
            }
        }
        animation = *(u8 **)(animation + NITRO_ANIM_NEXT);
    }
    return evaluated;
}

#pragma push
#pragma opt_propagation off
