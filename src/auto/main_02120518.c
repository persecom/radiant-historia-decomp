/* 27 functions from 0x02120518 to 0x02121494 (main), found by ds-decomp. */
#include "common.h"
#include "sbc_render.h"
#include "gx_registers.h"
extern u32 (*data_02156150)(u32, u32, u32);
extern u32 (*data_02156158)(u32, u32, u32);
u32 func_0211cd8c(void *);
u32 func_0211cda0(void *);
u32 func_0211ced0(void *);
void func_0211cdb4(void *, u32, u32);
void func_0211cee4(void *, u32);
void func_0211cdc8(void *, int);
void func_0211ceec(void *, int);
void func_0211d520(void *, void *);
extern const u8 data_02144f4c[], data_02144f4d[], data_02144f4e[], data_02144f4f[];
void func_02009138(void *);

extern void (*data_0215615c)(u32);
extern void (*data_02156154)(u32);
extern void func_0211d5d0(void *);
extern u32 func_0211cf3c(void *);
extern void func_0211ce80(void *, u32 *, u32 *);
extern u8 *func_02120f94(u8 *);
extern u8 *func_02120fa4(u8 *);

extern void func_02117478(void);
extern u8 data_02173164[12];
extern u32 data_02145ba4;
extern u32 data_02173168;
extern void func_021205ec(u32, void *, u32);
extern void func_021204a8(void);
extern void func_02008d08(u32, void *, u32, void (*)(u32 *), void *);
extern void func_02008b08(u32, void *, u32, void (*)(u32 *), void *);
extern s32 func_02002f3c(void *);
extern void func_02001860(void *, void *);
extern s32 func_02002f6c(void *);
extern void func_021206c8(void *, void *);
extern void *func_0211c9c8(void *, void *);
extern void func_02117464(void *, void *);
extern void func_02002c2c(void);
extern void func_0211d664(void);
extern void func_02120bbc(u8 *, u32, u32);
extern u32 data_02155edc;
extern void func_02008df0(u32, void *, u32);
extern void func_02121494(void *, u32, s32, void *);
extern u8 *func_02121104(u8 *, u32);

typedef struct {
    u8 *unk00;
    u8 pad04[0xd0];
    u8 *unkd4;
    u8 padD8[0x10];
    void (*unke8)(u8 *);
} Unk_02170460;

extern Unk_02170460 *data_02170460;

static u8 *get_node_021211f0(u8 *dict, u32 *entry) {
    if (entry == NULL) {
        return NULL;
    }
    return dict + *entry;
}
void func_02120518(u32 *arg0) {
    *arg0 = 0;
}

void func_02120524(s32 arg0) {
    *(s32 *)(data_02173164 + 8) = arg0;
}

/* Send a geometry command block directly or start an asynchronous FIFO transfer for large blocks. */
void func_02120534(u32 *commands, u32 byteCount) {
    if (byteCount < GX_COMMAND_DMA_MIN_BYTES || data_02145ba4 == (u32)-1) {
        func_021205ec(*commands, commands + 1, (byteCount >> 2) - 1);
    } else {
        func_021204a8();
        *(u32 *)(data_02173164 + GX_COMMAND_DMA_BUSY) = 1;
        if (*(s32 *)(data_02173164 + GX_COMMAND_USE_FIFO_DMA) != 0) {
            func_02008d08(data_02145ba4 <= GX_COMMAND_LAST_DMA_CHANNEL ? data_02145ba4 : (u32)-1, commands, byteCount, func_02120518, &data_02173168);
        } else {
            func_02008b08(data_02145ba4 <= GX_COMMAND_LAST_DMA_CHANNEL ? data_02145ba4 : (u32)-1, commands, byteCount, func_02120518, &data_02173168);
        }
    }
}

extern void func_02008eb4(void *, void *, u32);
extern void func_02120500(void);
extern void func_02008e50(void *, volatile void *, u32);
/* Queue a geometry command during DMA, or send it directly after pending work completes. */
void func_021205ec(u32 command, void *parameters, u32 parameterWords) {
    u32 *buffer = *(u32 **)(data_02173164 + GX_COMMAND_BUFFER);

    if (buffer != NULL) {
        if (*(volatile u32 *)(data_02173164 + GX_COMMAND_DMA_BUSY) != 0 && buffer[0] + 1 + parameterWords <= GX_COMMAND_BUFFER_WORDS) {
            u32 writeIndex = buffer[0];
            buffer[0] = writeIndex + 1;
            ((u32 *)((u8 *)(*(u32 **)(data_02173164 + GX_COMMAND_BUFFER)) + 4))[writeIndex] = command;
            if (parameterWords == 0) {
                return;
            }
            buffer = *(u32 **)(data_02173164 + GX_COMMAND_BUFFER);
            func_02008eb4(parameters, &buffer[1] + buffer[0], parameterWords * 4);
            (*(u32 **)(data_02173164 + GX_COMMAND_BUFFER))[0] += parameterWords;
            return;
        }
        if (buffer[0] != 0) {
            func_021204a8();
        } else if (*(volatile u32 *)(data_02173164 + GX_COMMAND_DMA_BUSY) != 0) {
            func_02120500();
        }
    } else if (*(volatile u32 *)(data_02173164 + GX_COMMAND_DMA_BUSY) != 0) {
        func_02120500();
    }
    *(volatile u32 *)GX_COMMAND_FIFO = command;
    func_02008e50(parameters, (volatile void *)GX_COMMAND_FIFO, parameterWords * 4);
}

/* Read the current position and normal matrices with projection temporarily set to identity. */
void func_021206c8(void *positionMatrix, void *normalMatrix) {
    u8 clipMatrix[0x40];
    func_021204a8();
    *(volatile u32 *)G3_MATRIX_MODE_REGISTER = G3_MATRIX_PROJECTION;
    *(volatile u32 *)0x4000444 = 0;
    *(volatile u32 *)G3_MATRIX_IDENTITY_REGISTER = 0;
    if (positionMatrix != NULL) {
        u8 *matrixBuffer = clipMatrix;
        while (func_02002f3c(matrixBuffer) != 0) {}
        func_02001860(matrixBuffer, positionMatrix);
    }
    if (normalMatrix != NULL) {
        while (func_02002f6c(normalMatrix) != 0) {}
    }
    *(volatile u32 *)G3_MATRIX_POP_REGISTER = 1;
    *(volatile u32 *)G3_MATRIX_MODE_REGISTER = G3_MATRIX_POSITION_VECTOR;
}

/* Restore a model node's cached matrix and optionally read its position and normal matrices. */
s32 func_02120754(u8 *renderObject, void *positionMatrix, void *normalMatrix, u32 nodeIndex) {
    u8 *dictionary = *(u8 **)(renderObject + MODEL_RENDER_MODEL_POINTER) + MODEL_NODE_DICT_OFFSET;
    u8 *node;
    u32 matrixIndex;
    if (dictionary != NULL) {
        u32 *entry;
        if (dictionary != NULL && nodeIndex < *(u8 *)(dictionary + RESOURCE_DICT_COUNT)) {
            u16 entryOffset = *(u16 *)(dictionary + RESOURCE_DICT_ENTRY_OFFSET);
            u16 entrySize = *(u16 *)(dictionary + entryOffset);
            entry = (u32 *)(dictionary + entryOffset + RESOURCE_DICT_ENTRY_HEADER_BYTES + entrySize * nodeIndex);
        } else {
            entry = NULL;
        }
        if (entry != NULL) {
            node = dictionary + *entry;
            goto got_node;
        }
    }
    node = NULL;
got_node:
    matrixIndex = ((u32)(*(u16 *)node & MODEL_NODE_MATRIX_INDEX_MASK)) >> MODEL_NODE_MATRIX_INDEX_SHIFT;
    if (matrixIndex != MODEL_NODE_NO_MATRIX) {
        u32 commandParameter = matrixIndex;
        func_021205ec(SBC_MATRIX_RESTORE_COMMAND, &commandParameter, 1);
        if (positionMatrix != NULL || normalMatrix != NULL) {
            func_021206c8(positionMatrix, normalMatrix);
        }
        return 1;
    }
    return 0;
}

void func_02120800(void) {
    /* Initialize geometry hardware and Nitro3D state, then interrupt when the FIFO is empty. */
    func_02002c2c();
    func_0211d664();
    *(volatile u32 *)GX_GEOMETRY_STATUS_REGISTER = (*(volatile u32 *)GX_GEOMETRY_STATUS_REGISTER & ~GX_FIFO_IRQ_MODE_MASK) | GX_FIFO_IRQ_WHEN_EMPTY;
}

/* Allocate and upload texture and palette VRAM, then bind model resources to their textures. */
s32 func_02120828(u8 *resource) {
u8 *texture;
s32 textureAllocated,compressedAllocated,paletteAllocated;
u32 textureSize,compressedSize,paletteSize,textureKey,compressedKey,paletteKey;
switch (*(u32 *)resource) {
case NITRO3D_BMD0: case NITRO3D_BTX0:
textureAllocated=1; compressedAllocated=textureAllocated; paletteAllocated=textureAllocated;
texture=func_02120fa4(resource);
if(texture) {
textureSize=func_0211cd8c(texture); compressedSize=func_0211cda0(texture); paletteSize=func_0211ced0(texture);
if(textureSize) {textureKey=data_02156150(textureSize,0,0); if(!textureKey) textureAllocated=0;} else textureKey=0;
if(compressedSize) {compressedKey=data_02156150(compressedSize,1,0); if(!compressedKey) compressedAllocated=0;} else compressedKey=0;
if(paletteSize) {paletteKey=data_02156158(paletteSize,*(u16 *)(texture+0x20)&0x8000,0); if(!paletteKey) paletteAllocated=0;} else paletteKey=0;
if(!textureAllocated || !compressedAllocated || !paletteAllocated) {
if(paletteAllocated) data_0215615c(paletteKey);
if(compressedAllocated) data_02156154(compressedKey);
if(textureAllocated) data_02156154(textureKey);
return 0;
}
func_0211cdb4(texture,textureKey,compressedKey); func_0211cee4(texture,paletteKey);
func_0211cdc8(texture,1); func_0211ceec(texture,1);
}
if(*(u32 *)resource==NITRO3D_BMD0) {u8 *modelSet=func_02120f94(resource); if(texture) func_0211d520(modelSet,texture);}
return 1;
case NITRO3D_BCA0: case NITRO3D_BMA0: case NITRO3D_BTA0: case NITRO3D_BVA0: case NITRO3D_BTP0: return 1;
default:return 0;
}
}

void func_02120a68(u8 *resourceFile) {
    /* Unbind model textures and release the resource's palette and texture VRAM keys. */
    u8 *modelSet;
    u8 *texture;
    u32 paletteKey;
    u32 textureKey, compressedTextureKey;
    switch (*(u32 *)resourceFile) {
    case NITRO3D_BTA0: break;
    case NITRO3D_BMA0: break;
    case NITRO3D_BVA0: break;
    case NITRO3D_BTP0: break;
    case NITRO3D_BMD0:
        modelSet = func_02120f94(resourceFile);
        if (func_02120fa4(resourceFile) != NULL) func_0211d5d0(modelSet);
    case NITRO3D_BTX0:
        texture = func_02120fa4(resourceFile);
        if (texture != NULL) {
            paletteKey = func_0211cf3c(texture);
            func_0211ce80(texture, &textureKey, &compressedTextureKey);
            if (paletteKey != 0) data_0215615c(paletteKey);
            if (compressedTextureKey != 0) data_02156154(compressedTextureKey);
            if (textureKey != 0) data_02156154(textureKey);
        }
        break;
    }
}

/* Allocate an animation mapping of the size required by the resource and model. */
void func_02120b8c(void *allocator, void *animationResource, void *model) {
    func_02117464(allocator, func_0211c9c8(animationResource, model));
}

void func_02120bb0(void) {
    func_02117478();
}

/* Set the polygon ID in one model material's geometry attributes. */
void func_02120bbc(u8 *model, u32 materialIndex, u32 polygonId) {
    u8 *materialInfo;
    u8 *material;
    if (model != NULL && *(u32 *)(model + MODEL_MATERIAL_OFFSET) != 0) {
        materialInfo = model + *(u32 *)(model + MODEL_MATERIAL_OFFSET);
    } else {
        materialInfo = NULL;
    }
    if (materialInfo != NULL) {
        u8 *dictionary = materialInfo + MATERIAL_DICTIONARY_OFFSET;
        u32 *entry;
        if (dictionary != NULL && materialIndex < *(u8 *)(materialInfo + MATERIAL_DICTIONARY_OFFSET + RESOURCE_DICT_COUNT)) {
            u16 entryOffset = *(u16 *)(materialInfo + MATERIAL_DICTIONARY_OFFSET + RESOURCE_DICT_ENTRY_OFFSET);
            u16 entrySize = *(u16 *)(dictionary + entryOffset);
            entry = (u32 *)(dictionary + entryOffset + RESOURCE_DICT_ENTRY_HEADER_BYTES + entrySize * materialIndex);
        } else {
            entry = NULL;
        }
        if (entry != NULL) {
            material = materialInfo + *entry;
            goto got_material;
        }
    }
    material = NULL;
got_material:
    *(u32 *)(material + MATERIAL_POLYGON_ATTRIBUTES) = (*(u32 *)(material + MATERIAL_POLYGON_ATTRIBUTES) & ~MATERIAL_POLYGON_ID_MASK) | (polygonId << MATERIAL_POLYGON_ID_SHIFT);
}

/* Assign the same polygon ID to every material in the model. */
void func_02120c34(u8 *model, u32 polygonId) {
    u32 materialIndex;
    for (materialIndex = 0; materialIndex < *(u8 *)(model + MODEL_MATERIAL_COUNT); materialIndex++) {
        func_02120bbc(model, materialIndex, polygonId);
    }
}

/* Find a named resource, scanning small dictionaries or traversing their Patricia tree. */
void *func_02120c74(u8 *dict, u32 *name) {
    u32 entryIndex;
    u32 *entryName;
    if (name == NULL) return NULL;
    if (dict[RESOURCE_DICT_COUNT] < RESOURCE_DICT_LINEAR_LIMIT) {
        u32 nameWord0 = name[0], nameWord1 = name[1], nameWord2 = name[2], nameWord3 = name[3];
        entryIndex = 0;
        if (entryIndex < (u32)dict[RESOURCE_DICT_COUNT]) do {
            if (dict != NULL && entryIndex < *(volatile u8 *)(dict + RESOURCE_DICT_COUNT)) {
                u8 *entryBlock = dict + *(u16 *)(dict + RESOURCE_DICT_ENTRY_OFFSET);
                entryName = (u32 *)(entryBlock + *(u16 *)(entryBlock + 2) + entryIndex * RESOURCE_DICT_NAME_BYTES);
            } else {
                entryName = NULL;
            }
            if (entryName[0] == nameWord0 && entryName[1] == nameWord1 && entryName[2] == nameWord2 && entryName[3] == nameWord3) {
                if (dict != NULL && entryIndex < dict[RESOURCE_DICT_COUNT]) {
                    u8 *entryBlock = dict + *(u16 *)(dict + RESOURCE_DICT_ENTRY_OFFSET);
                    return entryBlock + 4 + *(u16 *)entryBlock * entryIndex;
                }
                return NULL;
            }
            entryIndex++;
        } while (entryIndex < *(volatile u8 *)(dict + RESOURCE_DICT_COUNT));
    } else {
        u8 *nodes = dict + RESOURCE_DICT_NODES;
        u8 *previousNode;
        u32 nodeIndex = nodes[1];
        u8 *node;
        s32 bitIndex;
        if (nodeIndex != 0) {
            node = nodes + nodeIndex * RESOURCE_DICT_NODE_BYTES;
            bitIndex = node[0];
            previousNode = nodes;
            while (previousNode[0] > (u32)bitIndex) {
                nodeIndex = node[1 + ((name[bitIndex >> 5] >> (bitIndex & 31)) & 1)];
                previousNode = node;
                node = nodes + nodeIndex * RESOURCE_DICT_NODE_BYTES;
                bitIndex = node[0];
            }
            entryIndex = node[3];
            if (dict != NULL && entryIndex < dict[RESOURCE_DICT_COUNT]) {
                u8 *entryBlock = dict + *(u16 *)(dict + RESOURCE_DICT_ENTRY_OFFSET);
                entryName = (u32 *)(entryBlock + *(u16 *)(entryBlock + 2) + entryIndex * RESOURCE_DICT_NAME_BYTES);
            } else {
                entryName = NULL;
            }
            if (entryName[0] == name[0] && entryName[1] == name[1] && entryName[2] == name[2] && entryName[3] == name[3]) {
                if (dict != NULL && entryIndex < dict[RESOURCE_DICT_COUNT]) {
                    u8 *entryBlock = dict + *(u16 *)(dict + RESOURCE_DICT_ENTRY_OFFSET);
                    return entryBlock + 4 + *(u16 *)entryBlock * entryIndex;
                }
                return NULL;
            }
        }
    }
    return NULL;
}

s32 func_02120e30(u8 *dict, u32 *name) {
/* Find a fixed-length resource name by linear scan or Patricia-tree traversal. */
u32 entryIndex;
u32 *entryName;
if(name==NULL) return -1;
if(dict[RESOURCE_DICT_COUNT]<16) {
u32 nameWord0=name[0], nameWord1=name[1], nameWord2=name[2], nameWord3=name[3];
entryIndex=0;
if(entryIndex < (u32)dict[RESOURCE_DICT_COUNT]) do {
if(dict!=NULL && entryIndex<*(volatile u8 *)(dict+RESOURCE_DICT_COUNT)) {
u8 *entryData=dict+*(u16 *)(dict+RESOURCE_DICT_ENTRY_OFFSET);
entryName=(u32 *)(entryData+*(u16 *)(entryData+2)+entryIndex*RESOURCE_DICT_NAME_BYTES);
} else entryName=NULL;
if(entryName[0]==nameWord0 && entryName[1]==nameWord1 && entryName[2]==nameWord2 && entryName[3]==nameWord3) return entryIndex;
entryIndex++;
} while(entryIndex<*(volatile u8 *)(dict+RESOURCE_DICT_COUNT));
} else {
u8 *nodes=dict+RESOURCE_DICT_NODES;
u8 *previousNode;
u32 nodeIndex=nodes[1];
u8 *node;
s32 referenceBit;
if(nodeIndex!=0) {
node=nodes+nodeIndex*RESOURCE_DICT_NODE_BYTES;
referenceBit=node[0];
previousNode=nodes;
while(previousNode[0]>(u32)referenceBit) {
nodeIndex=node[1+((name[referenceBit>>5]>>(referenceBit&31))&1)];
previousNode=node;
node=nodes+nodeIndex*RESOURCE_DICT_NODE_BYTES;
referenceBit=node[0];
}
entryIndex=node[3];
if(dict!=NULL && entryIndex<dict[RESOURCE_DICT_COUNT]) {
u8 *entryData=dict+*(u16 *)(dict+RESOURCE_DICT_ENTRY_OFFSET);
entryName=(u32 *)(entryData+*(u16 *)(entryData+2)+entryIndex*RESOURCE_DICT_NAME_BYTES);
} else entryName=NULL;
if(entryName[0]==name[0] && entryName[1]==name[1] && entryName[2]==name[2] && entryName[3]==name[3]) return entryIndex;
}
}
return -1;
}

extern u32 data_02145ba4;
extern u32 data_02173168;
extern void func_021205ec(u32, void *, u32);
extern void func_021204a8(void);
extern void func_02008d08(u32, void *, u32, void (*)(u32 *), void *);
extern void func_02008b08(u32, void *, u32, void (*)(u32 *), void *);
extern s32 func_02002f3c(void *);
extern void func_02001860(void *, void *);
extern s32 func_02002f6c(void *);
u8 *func_02120f94(u8 *arg0) {
    u16 off = *(u16 *)(arg0 + 0xc);
    return arg0 + *(u32 *)(arg0 + off);
}

/* Locate the texture block in a Nitro 3D texture or combined model file. */
u8 *func_02120fa4(u8 *resourceFile) {
    u32 *blockOffsets = (u32 *)(resourceFile + *(u16 *)(resourceFile + NITRO3D_FILE_HEADER_SIZE));
    if (*(u16 *)(resourceFile + NITRO3D_FILE_BLOCK_COUNT) == 1) {
        if (*(u32 *)resourceFile == NITRO3D_BTX0) {
            return resourceFile + blockOffsets[0];
        }
        return NULL;
    }
    return resourceFile + blockOffsets[1];
}

/* Return the indexed model from a Nitro 3D model file, or NULL when absent. */
u8 *func_02120fe4(u8 *modelFile, u32 modelIndex) {
    if (modelFile != NULL) {
        u8 *modelSet = modelFile + *(u32 *)(modelFile + *(u16 *)(modelFile + NITRO3D_FILE_HEADER_SIZE));
        u8 *dictionary = modelSet + NITRO3D_MODEL_SET_DICTIONARY;
        u32 *modelOffset;
        if (dictionary != NULL && modelIndex < *(u8 *)(modelSet + NITRO3D_MODEL_SET_COUNT)) {
            u16 entryOffset = *(u16 *)(modelSet + NITRO3D_MODEL_SET_ENTRY_OFFSET);
            u16 entrySize = *(u16 *)(dictionary + entryOffset);
            modelOffset = (u32 *)(dictionary + entryOffset + RESOURCE_DICT_ENTRY_HEADER_BYTES + entrySize * modelIndex);
        } else {
            modelOffset = NULL;
        }
        if (modelOffset != NULL) {
            return modelSet + *modelOffset;
        }
    }
    return NULL;
}

u8 *func_02121040(u8 *resource, u32 textureIndex) {
    /* Return the indexed texture name from a texture-pattern animation, or NULL. */
    if (resource != NULL && textureIndex < *(u8 *)(resource + TEXTURE_PATTERN_TEXTURE_COUNT)) {
        return resource + *(u16 *)(resource + TEXTURE_PATTERN_TEXTURE_NAMES_OFFSET) + (textureIndex << TEXTURE_PATTERN_NAME_SIZE_SHIFT);
    }
    return NULL;
}

u8 *func_02121068(u8 *resource, u32 paletteIndex) {
    /* Return the indexed palette name from a texture-pattern animation, or NULL. */
    if (resource != NULL && paletteIndex < *(u8 *)(resource + TEXTURE_PATTERN_PALETTE_COUNT)) {
        return resource + *(u16 *)(resource + TEXTURE_PATTERN_PALETTE_NAMES_OFFSET) + (paletteIndex << TEXTURE_PATTERN_NAME_SIZE_SHIFT);
    }
    return NULL;
}

/* Find the texture-pattern key at or before the requested frame using a scaled starting index. */
void *func_02121090(u8 *resource, u16 trackIndex, u16 frame) {
    u8 *track = func_02121104(resource, trackIndex);
    s16 indexScale = *(s16 *)(track + 4);
    u16 keysOffset = *(u16 *)(track + 6);
    u8 *keys = resource + keysOffset;
    u32 keyIndex = (u32)(indexScale * (s32)frame) >> 12;
    u16 keyCount;

    while (keyIndex != 0 && *(u16 *)(keys + keyIndex * 4) >= frame) {
        keyIndex--;
    }
    keyCount = *(u16 *)(track + 0);
    while (keyIndex + 1 < keyCount && *(u16 *)(keys + keyIndex * 4 + 4) <= frame) {
        keyIndex++;
    }
    return keys + keyIndex * 4;
}

/* Return the indexed texture-pattern track from the resource's embedded dictionary. */
u8 *func_02121104(u8 *resource, u32 trackIndex) {
    u8 *dictionary = resource + TEXTURE_PATTERN_TRACK_DICTIONARY;
    if (dictionary == NULL) {
        goto fail;
    }
    if (trackIndex >= *(u8 *)(resource + TEXTURE_PATTERN_TRACK_COUNT)) {
        goto fail;
    }
    {
        u32 entriesOffset = *(u16 *)(resource + TEXTURE_PATTERN_TRACK_ENTRY_OFFSET);
        u32 entrySize = *(u16 *)(dictionary + entriesOffset);
        return (u8 *)(dictionary + entriesOffset + RESOURCE_DICT_ENTRY_HEADER_BYTES) + entrySize * trackIndex;
    }
fail:
    return NULL;
}

void func_02121138(u8 *animation, u8 *resource, u8 * __restrict model) {
    /* Initialize the joint animation's node map from its track headers. */
    u32 trackIndex;
    u8 nodeCount;
    u8 *trackOffsets;
    *(u32 *)(animation + JOINT_ANIMATION_RESOURCE) = (u32)resource;
    *(u32 *)(animation + JOINT_ANIMATION_EVALUATOR) = data_02155edc;
    nodeCount = *(u8 *)(model + MODEL_NODE_COUNT);
    animation[JOINT_ANIMATION_NODE_COUNT] = nodeCount;
    func_02008df0(0, animation + JOINT_ANIMATION_NODE_MAP, (u32)nodeCount * 2);
    trackOffsets = resource + JOINT_ANIMATION_TRACK_OFFSETS;
    for (trackIndex = 0; trackIndex < *(u16 *)(resource + JOINT_ANIMATION_TRACK_COUNT); trackIndex++) {
        u16 trackOffset = *(u16 *)(trackOffsets + trackIndex * 2);
        *(u16 *)(animation + JOINT_ANIMATION_NODE_MAP + trackIndex * 2) = (*(u32 *)(resource + trackOffset) >> 24) | JOINT_ANIMATION_MAP_VALID;
    }
}

/* Clamp the animation frame and evaluate the selected joint track. */
void func_021211b4(u32 *jointResult, u8 *animation, u32 nodeIndex) {
    u8 *resource = *(u8 **)(animation + JOINT_ANIMATION_RESOURCE);
    s32 frameFx12 = *(s32 *)(animation + JOINT_ANIMATION_FRAME);
    s32 frameLimitFx12 = *(u16 *)(resource + JOINT_ANIMATION_FRAME_COUNT) << JOINT_ANIMATION_FRAME_SHIFT;

    if (frameFx12 >= frameLimitFx12) {
        frameFx12 = frameLimitFx12 - 1;
    } else if (frameFx12 < 0) {
        frameFx12 = 0;
    }
    func_02121494(resource, nodeIndex, frameFx12, jointResult);
}

/* Copy the current model node's translation into a joint result, or mark it as zero. */
void func_021211f0(u8 *jointResult) {
    Unk_02170460 *renderState = data_02170460;
    u8 nodeIndex = *(u8 *)(renderState->unk00 + 1);
    u8 *nodeDictionary = renderState->unkd4;
    u8 *node;
    u16 flags;
    if (nodeDictionary != NULL) {
        u32 *entry;
        if (nodeDictionary != NULL && nodeIndex < *(u8 *)(nodeDictionary + RESOURCE_DICT_COUNT)) {
            u16 entryOffset = *(u16 *)(nodeDictionary + RESOURCE_DICT_ENTRY_OFFSET);
            u16 entrySize = *(u16 *)(nodeDictionary + entryOffset);
            entry = (u32 *)(nodeDictionary + entryOffset + RESOURCE_DICT_ENTRY_HEADER_BYTES + entrySize * nodeIndex);
        } else {
            entry = NULL;
        }
        if (entry != NULL) {
            node = nodeDictionary + *entry;
            goto got_node;
        }
    }
    node = NULL;
got_node:
    flags = *(u16 *)node;
    if (flags & MODEL_NODE_TRANSLATION_ZERO) {
        *(u32 *)jointResult |= SBC_JOINT_TRANSLATION_ZERO;
        return;
    }
    *(u32 *)(jointResult + SBC_JOINT_TRANSLATION_X) = *(u32 *)(node + SBC_NODE_TRANSLATION_X);
    *(u32 *)(jointResult + SBC_JOINT_TRANSLATION_Y) = *(u32 *)(node + SBC_NODE_TRANSLATION_Y);
    *(u32 *)(jointResult + SBC_JOINT_TRANSLATION_Z) = *(u32 *)(node + SBC_NODE_TRANSLATION_Z);
}

/* Locate the node's scale data and pass it to the active joint-scale callback. */
void func_02121284(void *jointResult) {
    Unk_02170460 *renderState = data_02170460;
    u8 *command = renderState->unk00;
    u8 nodeIndex = command[1];
    u8 *nodeDictionary = renderState->unkd4;
    u8 *node;
    u16 flags;
    u8 *scaleData;
    if (nodeDictionary != NULL) {
        u32 *entry;
        if (nodeDictionary != NULL && nodeIndex < *(u8 *)(nodeDictionary + RESOURCE_DICT_COUNT)) {
            u16 entryOffset = *(u16 *)(nodeDictionary + RESOURCE_DICT_ENTRY_OFFSET);
            u16 entrySize = *(u16 *)(nodeDictionary + entryOffset);
            entry = (u32 *)(nodeDictionary + entryOffset + RESOURCE_DICT_ENTRY_HEADER_BYTES + entrySize * nodeIndex);
        } else { entry = NULL; }
        if (entry != NULL) { node = nodeDictionary + *entry; goto got_node; }
    }
    node = NULL;
got_node:
    flags = *(u16 *)node;
    node += 4;
    scaleData = node;
    if (!(flags & MODEL_NODE_TRANSLATION_ZERO)) scaleData += 0xc;
    if (!(flags & MODEL_NODE_ROTATION_IDENTITY)) {
        if (flags & MODEL_NODE_ROTATION_PIVOT) scaleData += 4;
        else scaleData += 0x10;
    }
    ((void (*)(void *, u8 *, u8 *, u32))renderState->unke8)(jointResult, scaleData, command, flags);
}

void func_02121314(u8 *jointResult) {
    /* Decode the current model node's full or pivot-compressed joint rotation. */
    u8 nodeIndex=data_02170460->unk00[1];
    u8 *nodeDictionary=data_02170460->unkd4;
    s32 pivotIndex;
    u8 *node;
    u16 flags;
    s16 *rotationValues;
    if(nodeDictionary!=NULL) {
        u32 *entry;
        if(nodeDictionary!=NULL && nodeIndex<nodeDictionary[1]) {
            u16 entryOffset=*(u16 *)(nodeDictionary+6);
            u16 entrySize=*(u16 *)(nodeDictionary+entryOffset);
            entry=(u32 *)(nodeDictionary+entryOffset+4+entrySize*nodeIndex);
        } else entry=NULL;
        if(entry!=NULL) { node=nodeDictionary+*entry; goto got_node; }
    }
    node=NULL;
    got_node:
    flags=*(u16 *)node;
    rotationValues=(s16 *)(node+4);
    if(!(flags&MODEL_NODE_TRANSLATION_ZERO)) rotationValues+=6;
    if(!(flags&MODEL_NODE_ROTATION_IDENTITY)) {
        if(flags&MODEL_NODE_ROTATION_PIVOT) {
            pivotIndex=(flags&MODEL_NODE_PIVOT_INDEX_MASK)>>4;
            s32 pivotB;
            s32 pivotA=rotationValues[0];
            pivotB=rotationValues[1];
            s32 pivotUnit;
            func_02009138(jointResult+MODEL_JOINT_ROTATION_MATRIX);
            pivotUnit=(*(u16 *)node&MODEL_NODE_PIVOT_NEGATIVE) ? -0x1000 : 0x1000;
            *(s32 *)(jointResult+pivotIndex*4+MODEL_JOINT_ROTATION_MATRIX)=pivotUnit;
            *(s32 *)(jointResult+data_02144f4c[pivotIndex*4]*4+MODEL_JOINT_ROTATION_MATRIX)=pivotA;
            *(s32 *)(jointResult+data_02144f4d[pivotIndex*4]*4+MODEL_JOINT_ROTATION_MATRIX)=pivotB;
            if(*(u16 *)node&MODEL_NODE_PIVOT_B_NEGATIVE) pivotB=-pivotB;
            *(s32 *)(jointResult+data_02144f4e[pivotIndex*4]*4+MODEL_JOINT_ROTATION_MATRIX)=pivotB;
            if(*(u16 *)node&MODEL_NODE_PIVOT_A_NEGATIVE) pivotA=-pivotA;
            *(s32 *)(jointResult+data_02144f4f[pivotIndex*4]*4+MODEL_JOINT_ROTATION_MATRIX)=pivotA;
        } else {
            *(s32 *)(jointResult+MODEL_JOINT_ROTATION_MATRIX)=*(s16 *)(node+2);
            *(s32 *)(jointResult+0x2c)=rotationValues[0];
            *(s32 *)(jointResult+0x30)=rotationValues[1];
            *(s32 *)(jointResult+0x34)=rotationValues[2];
            *(s32 *)(jointResult+0x38)=rotationValues[3];
            *(s32 *)(jointResult+0x3c)=rotationValues[4];
            *(s32 *)(jointResult+0x40)=rotationValues[5];
            *(s32 *)(jointResult+0x44)=rotationValues[6];
            *(s32 *)(jointResult+0x48)=rotationValues[7];
        }
    } else *(u32 *)jointResult|=2;
}

