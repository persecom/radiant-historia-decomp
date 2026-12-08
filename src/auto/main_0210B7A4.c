/* 29 functions from 0x0210B7A4 to 0x0210C6E0 (main), found by ds-decomp. */
#include "common.h"
#include "model_instance.h"
#include "gx_registers.h"
extern const s16 gSinCosTable[];
extern const u32 data_02144b70[];
extern void func_020010d8(void *);
extern void func_02000da0(void *, s32, s32);
extern void func_02000dbc(void *, s32, s32);
extern void func_02000dd8(void *, s32, s32);
extern void func_02000df0(void *, void *, s32, s32);
extern void func_02000f44(const void *, const void *, void *);

typedef ModelInstanceFlags ObjectFlags;
extern u8 data_02162618[];
extern u8 data_02162624[];
extern void func_02116844(void *, s32);
extern void linked_list_remove(void *, void *);
extern void func_0210b4cc(void *);
extern void func_0210c5dc(void *);
extern void func_0210b860(void **);
extern void func_0210db10(void *, void *, u32);
extern void *data_02162638;
extern u32 data_02155c2c;
extern u32 data_02162648[];
extern u8 data_02144b94[];
extern u32 func_02007008(u32);
extern u32 func_02006ff4(u32);
extern u32 func_020071c8(u32, u32, u32);
extern u32 func_02116fd0(u32, u32, u32);
extern void func_0211748c(u32 *, u32, u32);
extern void *func_0210c518(u32, s32);
extern void func_02002c2c(void);
extern void func_02002dc0(void);
extern void func_02120800(void);

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec;

extern void func_0210be4c(void);
extern void func_02109af8(void);
extern void func_0210ebd4(void);
extern void func_0210d86c(void);
extern void func_021097f4(void);
extern void func_0210f550(void);
extern void func_0210fcd4(u32);
extern void func_0210e694(void);
extern void func_02107d20(void);
extern void func_0210b750(u32);
extern void func_0210e67c(void);
extern void func_0210cf10(void);
extern void func_0210e7ac(void);
extern void func_02011e20(u16 *, void *, u32, u32);
extern void func_02002128(void *, void *, void *);
extern void func_02002194(void *, void *, void *);
extern u32 data_02162834[];
extern u32 data_0216281c;

static inline void *GetResDataByIdx(u8 *dict, u32 idx) {
    if (dict && idx < dict[1]) {
        u8 *p = dict + *(u16 *)(dict + 6);
        return (p + 4) + *(u16 *)p * idx;
    }
    return NULL;
}

static inline void *GetMdlByIdx(u8 *res, u32 idx) {
    if (res) {
        u32 *entry = (u32 *)GetResDataByIdx(res + 8, idx);
        if (entry) {
            return res + *entry;
        }
    }
    return NULL;
}

/* Destroy removed model instances, then invoke each active instance's update callback. */
void func_0210b7a4(void) {
    u8 *entry = *(u8 **)data_02162618;
    u8 *currentEntry = NULL;
    u8 *nextEntry;
    while (entry != NULL) {
        u8 *instance = *(u8 **)entry;
        nextEntry = entry ? *(u8 **)(entry + *(u16 *)(data_02162618 + MODEL_INSTANCE_LIST_LINK_OFFSET) + MODEL_INSTANCE_LIST_NEXT) : *(u8 **)data_02162618;
        if (((ModelInstanceFlags *)(instance + MODEL_INSTANCE_FLAGS))->removed)
            func_0210b860((void **)entry);
        entry = nextEntry;
    }
    goto advance;
    while (currentEntry) {
        entry = *(u8 **)currentEntry;
        if (((ModelInstanceFlags *)(entry + MODEL_INSTANCE_FLAGS))->active) {
            void (*updateCallback)(void *) = *(void (**)(void *))(entry + MODEL_INSTANCE_UPDATE_CALLBACK);
            if (updateCallback) updateCallback(entry);
        }
    advance:
        currentEntry = currentEntry ? *(u8 **)(currentEntry + *(u16 *)(data_02162618 + MODEL_INSTANCE_LIST_LINK_OFFSET) + MODEL_INSTANCE_LIST_NEXT) : *(u8 **)data_02162618;
    }
}

void func_0210b848(s32 arg0) {
    func_02116844(data_02162618, arg0);
}

/* Unlink a model entry, destroy its instance, and free the entry itself. */
void func_0210b860(void **modelEntry) {
    linked_list_remove(data_02162618, modelEntry);
    func_0210b4cc(*modelEntry);
    if (modelEntry != NULL) {
        func_0210c5dc(modelEntry);
    }
}

/* Destroy all registered model instances and remove their update task. */
void func_0210b894(void) {
    void *entry = *(void **)data_02162618;
    while (entry != NULL) {
        void *nextEntry;
        if (entry != NULL) nextEntry = *(void **)((u8 *)entry + *(u16 *)(data_02162618 + INTRUSIVE_LIST_LINK_OFFSET) + INTRUSIVE_LINK_NEXT);
        else nextEntry = *(void **)data_02162618;
        func_0210b860(entry);
        entry = nextEntry;
    }
    if (*(void **)(data_02162618 + 0xc) != NULL) {
        *(void **)(data_02162618 + 0xc) = NULL;
        func_0210db10(data_02162624, data_02162618, 0);
    }
}

extern u32 data_02155bac;
extern void *func_02109b14(u32, u32 *);
extern void func_02120828(void *);
extern void func_0210e3dc(void);
extern void func_02108ffc(void);
extern u8 *func_02120f94(void *);
extern void *func_02120fa4(void *);
extern void func_0211d520(void *, void *);
#pragma optimization_level 0
/* Load separate model and texture files, prepare VRAM, and bind the texture to the model set. */
void func_0210b8f8(u8 *instance, u32 modelPath, u32 texturePath, u32 modelIndex)
{
  u32 modelFileSize;
  u32 textureFileSize;
  void *modelResource = NULL;
  void *textureResource = NULL;
  data_02155bac = 0;
  textureResource = func_02109b14(texturePath, &textureFileSize);
  data_02155bac = 1;
  func_02120828(textureResource);
  func_0210e3dc();
  func_02108ffc();
  data_02155bac = 0;
  modelResource = func_02109b14(modelPath, &modelFileSize);
  data_02155bac = 1;
  func_02120828(modelResource);
  func_0210e3dc();
  func_02108ffc();
  *((void **) (instance + MODEL_INSTANCE_MODEL)) = GetMdlByIdx(func_02120f94(modelResource), modelIndex);
  *((void **) (instance + MODEL_INSTANCE_TEXTURE)) = func_02120fa4(textureResource);
  if (*((void **) (instance + MODEL_INSTANCE_TEXTURE)))
  {
    func_0211d520(func_02120f94(modelResource), *((void **) (instance + MODEL_INSTANCE_TEXTURE)));
    if ((!instance) && (!instance)) {}
    if ((!instance) && (!instance)) {}
    if ((!instance) && (!instance)) {}
  }
  *((void **) (instance + MODEL_INSTANCE_MODEL_RESOURCE)) = modelResource;
  *((u32 *) (instance + MODEL_INSTANCE_RESOURCE_11C)) = 0;
  if (textureResource)
  {
    func_0210c5dc(textureResource);
    textureResource = NULL;
  }
}
extern s32 data_02155c3c;
extern void *func_0210c594(u32, s32);
extern void func_02009354(void *, void *);
#pragma optimization_level 4
/* Load a model and Huffman-compressed texture resource, then bind their textures. */
void func_0210ba48(u8 *instance, u32 modelPath, u32 texturePath, u32 modelIndex) {
    u32 modelFileSize;
    u32 textureFileSize;
    NitroCompressionHeader compression;
    void *modelFile;
    void *scratch;
    void *compressedTextureFile;
    void *textureFile;
    void *texture;
    u8 *modelSet;
    u8 *dictionary;
    u8 *entry;
    u8 *model;

    scratch = func_0210c594(0x14, data_02155c3c);
    data_02155bac = 0;
    modelFile = func_02109b14(modelPath, &modelFileSize);
    compressedTextureFile = func_02109b14(texturePath, &textureFileSize);
    data_02155bac = 1;

    compression.size = *(u32 *)compressedTextureFile >> 8;
    textureFile = func_0210c594(compression.size, data_02155c3c);
    func_02009354(compressedTextureFile, textureFile);
    func_02108ffc();
    if (compressedTextureFile) {
        func_0210c5dc(compressedTextureFile);
    }

    func_02120828(modelFile);
    func_0210e3dc();
    func_02108ffc();
    func_02120828(textureFile);
    func_0210e3dc();
    func_02108ffc();

    modelSet = func_02120f94(modelFile);
    if (modelSet) {
        dictionary = modelSet + 8;
        if (dictionary && modelIndex < modelSet[9]) {
            entry = dictionary + *(u16 *)(modelSet + 14);
            entry = entry + 4 + *(u16 *)entry * modelIndex;
        } else {
            entry = 0;
        }
        if (entry) {
            model = modelSet + *(u32 *)entry;
            goto found;
        }
    }
    model = 0;
found:
    *(void **)(instance + 0x54) = model;
    texture = func_02120fa4(textureFile);
    *(void **)(instance + 0x58) = texture;
    if (texture) {
        func_0211d520(func_02120f94(modelFile), texture);
    }
    *(void **)(instance + MODEL_INSTANCE_MODEL_RESOURCE) = modelFile;
    *(u32 *)(instance + MODEL_INSTANCE_RESOURCE_11C) = 0;
    if (textureFile) {
        func_0210c5dc(textureFile);
    }
    if (scratch) {
        func_0210c5dc(scratch);
    }
}
void *func_02109b14(u32, u32 *);
u8 *func_02120f94(void *);
void *func_02120fa4(void *);
void func_0210bbc8(u8 *instance, u32 modelPath, u32 texturePath, u32 modelIndex) {
    /* Load a model and texture resource, bind textures, and retain the model resource. */
    u32 modelSize, textureSize;
    void *modelResource, *textureResource, *texture;
    u8 *modelSet, *dictionary, *entry, *model;
    modelResource = func_02109b14(modelPath, &modelSize);
    textureResource = func_02109b14(texturePath, &textureSize);
    func_02120828(modelResource);
    func_0210e3dc();
    if (!func_02109f84(textureResource)) func_0210f2a8(texturePath, textureResource);
    modelSet = func_02120f94(modelResource);
    if (modelSet) {
        dictionary = modelSet + MODEL_SET_DICTIONARY;
        if (dictionary && modelIndex < modelSet[MODEL_SET_COUNT]) {
            entry = dictionary + *(u16 *)(modelSet + MODEL_SET_ENTRY_TABLE_OFFSET);
            entry = entry + RESOURCE_DICTIONARY_ENTRY_HEADER_SIZE + *(u16 *)entry * modelIndex;
        } else entry = 0;
        if (entry) { model = modelSet + *(u32 *)entry; goto found; }
    }
    model = 0;
found:
    *(void **)(instance + MODEL_INSTANCE_MODEL) = model;
    texture = func_02120fa4(textureResource);
    *(void **)(instance + MODEL_INSTANCE_TEXTURE) = texture;
    if (texture) func_0211d520(func_02120f94(modelResource), texture);
    *(void **)(instance + MODEL_INSTANCE_MODEL_RESOURCE) = modelResource;
    *(u32 *)(instance + MODEL_INSTANCE_RESOURCE_11C) = 0;
    if (textureResource) func_0210c5dc(textureResource);
}

void func_0210bcc8(u8 *object) {
    /* Rebuild the scaled local transform, refreshing the cached rotation when dirty. */
    u32 axisRotation[9], rotationX[9], rotationY[9], rotationZ[9];
    func_020010d8(object+SCENE_LOCAL_MATRIX);
    *(u32 *)(object+SCENE_LOCAL_MATRIX)=*(u32 *)(object+SCENE_SCALE_X);
    *(u32 *)(object+0xb0)=*(u32 *)(object+SCENE_SCALE_Y);
    *(u32 *)(object+0xc0)=*(u32 *)(object+SCENE_SCALE_Z);

    if(*(u32 *)(object+SCENE_ROTATION_DIRTY)) {
    func_02000da0(rotationX,gSinCosTable[(*(u16 *)(object+SCENE_ROTATION_X)>>4)*2],gSinCosTable[(*(u16 *)(object+SCENE_ROTATION_X)>>4)*2+1]);
    func_02000dbc(rotationY,gSinCosTable[(*(u16 *)(object+SCENE_ROTATION_Y)>>4)*2],gSinCosTable[(*(u16 *)(object+SCENE_ROTATION_Y)>>4)*2+1]);
    func_02000dd8(rotationZ,gSinCosTable[(*(u16 *)(object+SCENE_ROTATION_Z)>>4)*2],gSinCosTable[(*(u16 *)(object+SCENE_ROTATION_Z)>>4)*2+1]);
    func_02000df0(axisRotation,object+SCENE_ROTATION_AXIS,gSinCosTable[(*(u16 *)(object+SCENE_AXIS_ANGLE)>>4)*2],gSinCosTable[(*(u16 *)(object+SCENE_AXIS_ANGLE)>>4)*2+1]);
    func_02000f44(rotationX,rotationY,rotationX);
    func_02000f44(rotationX,rotationZ,rotationX);
    func_02000f44(rotationX,axisRotation,rotationX);
    func_02000f44(data_02144b70,rotationX,object+SCENE_ROTATION_MATRIX);
    func_02000f44(object+SCENE_LOCAL_MATRIX,object+SCENE_ROTATION_MATRIX,object+SCENE_LOCAL_MATRIX);
    } else func_02000f44(object+SCENE_LOCAL_MATRIX,object+SCENE_ROTATION_MATRIX,object+SCENE_LOCAL_MATRIX);
    *(u32 *)(object+0xc4)=*(u32 *)(object+SCENE_TRANSLATION_X);
    *(u32 *)(object+0xc8)=*(u32 *)(object+SCENE_TRANSLATION_Y);
    *(u32 *)(object+0xcc)=*(u32 *)(object+SCENE_TRANSLATION_Z);
    *(u32 *)(object+SCENE_TRANSFORM_DIRTY)=0;
}

void func_02008e68(u32, void *, u32);
/* Initialize hardware, clear video memory, and seed the 32-bit and 64-bit random generators. */
void func_0210be4c(void) {
    func_02006e3c();
    func_02002594();
    func_02002598();
    func_0210e7d0();
    func_0200d7c0(-1);
    func_0210c6e0();
    func_02005168(STARTUP_VRAM_BANKS);
    func_02008e68(0, (void *)STARTUP_LCDC_VRAM, STARTUP_VRAM_BYTES);
    func_0200558c();
    func_02008e68(STARTUP_HIDDEN_OBJ, (void *)STARTUP_MAIN_OAM, STARTUP_OAM_PALETTE_BYTES);
    func_02008e68(STARTUP_HIDDEN_OBJ, (void *)STARTUP_SUB_OAM, STARTUP_OAM_PALETTE_BYTES);
    func_02008e68(0, (void *)STARTUP_MAIN_PALETTE, STARTUP_OAM_PALETTE_BYTES);
    func_02008e68(0, (void *)STARTUP_SUB_PALETTE, STARTUP_OAM_PALETTE_BYTES);
    func_0200781c();
    func_02007a2c();
    func_0200617c();
    func_0200f1d8();
    ((u32 *)&data_02162638)[STARTUP_RNG32_SEED_WORD] = 1;
    ((u32 *)&data_02162638)[STARTUP_RNG32_MULTIPLIER_WORD] = RNG32_MULTIPLIER;
    ((u32 *)&data_02162638)[STARTUP_RNG32_INCREMENT_WORD] = RNG_INCREMENT;
    *(u64 *)((u8 *)&data_02162638 + STARTUP_RNG64_SEED) = 1;
    *(u64 *)((u8 *)&data_02162638 + STARTUP_RNG64_MULTIPLIER) = RNG64_MULTIPLIER;
    *(u64 *)((u8 *)&data_02162638 + STARTUP_RNG64_INCREMENT) = RNG_INCREMENT;
}

void func_0210bf38(void *arg0, u32 arg1) {
    func_0210c518(arg1, *(s32 *)((u8 *)arg0 + 8));
}

void func_0210bf50(void *arg0, void *arg1) {
    if (arg1 == NULL) {
        return;
    }
    func_0210c5dc(arg1);
}

/* Turn the remaining main arena into an expandable heap and install its resource allocator. */
void func_0210bf68(void) {
    u32 defaultOptions = 0;
    u32 arenaLow = func_02007008(defaultOptions);
    u32 heapSize = (func_02006ff4(defaultOptions) & ~MODEL_RESOURCE_HEAP_ALIGNMENT_MASK) - ((arenaLow + MODEL_RESOURCE_HEAP_ALIGNMENT_MASK) & ~MODEL_RESOURCE_HEAP_ALIGNMENT_MASK);
    u32 heap = func_02116fd0(func_020071c8(defaultOptions, heapSize, MODEL_RESOURCE_HEAP_ALIGNMENT), heapSize, defaultOptions);
    data_02162638 = (void *)heap;
    data_02155c2c = heapSize;
    func_0211748c(data_02162648, heap, MODEL_RESOURCE_ALLOCATOR_ALIGNMENT);
    *(u32 *)((u8 *)&data_02162638 + MODEL_RESOURCE_ALLOCATOR_OFFSET) = (u32)data_02144b94;
}

/* Reset geometry hardware, matrix stacks and Nitro3D state, then swap buffers. */
void func_0210bfec(void) {
    func_02002c2c();
    func_02002dc0();
    func_02120800();
    *(u32 *)GX_FRAME_SWAP_BUFFERS = 0;
}

/* Initialize hardware, heap, graphics, frame tasks, input, and lid monitoring in startup order. */
void func_0210c010(void) {
    func_0210be4c();
    func_0210bf68();
    func_0210bfec();
    func_02109af8();
    func_0210ebd4();
    func_0210d86c();
    func_021097f4();
    func_0210f550();
    func_0210fcd4(ENGINE_STARTUP_ALLOCATION_RECORD_COUNT);
    func_0210e694();
    func_02107d20();
    func_0210b750(ENGINE_STARTUP_MODEL_DRAW_PRIORITY);
    func_0210e67c();
    func_0210cf10();
    func_0210e7ac();
}

/* Compute the one's-complement 16-bit checksum of a byte buffer. */
u16 func_0210c060(void *buffer, u32 byteCount) {
    u16 checksum = 0;
    func_02011e20(&checksum, buffer, byteCount, 0);
    return ~checksum;
}

/* Compute the unnormalized triangle normal from the two edges at origin. */
void func_0210c094(void *origin, void *firstVertex, void *secondVertex, void *normal) {
    Vec firstEdge;
    Vec secondEdge;
    func_02002128(firstVertex, origin, &firstEdge);
    func_02002128(secondVertex, origin, &secondEdge);
    func_02002194(&firstEdge, &secondEdge, normal);
}

extern s32 func_02001fb0(s32, s32);
#pragma push
#pragma opt_peephole off
s32 func_0210c0e8(Vec *arg0, Vec *arg1, Vec *arg2, Vec *arg3, Vec *arg4) {
    Vec v;
    s32 d1;
    s32 d2;
    s32 t;
    s64 x, y, z;
    s32 sx, sy, sz;
    s32 ax, ay, az;

    func_02002128(arg2, arg0, &v);
    d1 = func_02002158(&v, arg3);
    d2 = func_02002158(arg1, arg3);
    if (0.0 == (double)d2) {
        return 0;
    }
    t = func_02001fb0(d1, d2);
    x = (s64)arg1->x * t;
    y = (s64)arg1->y * t;
    z = (s64)arg1->z * t;
    sx = (s32)((x + 0x800) >> 12);
    sy = (s32)((y + 0x800) >> 12);
    sz = (s32)((z + 0x800) >> 12);
    ax = arg0->x;
    ay = arg0->y;
    ax += sx;
    az = arg0->z;
    ay += sy;
    az += sz;
    arg4->x = ax;
    arg4->y = ay;
    arg4->z = az;
    return 1;
}
#pragma pop
extern void func_0210c094(void *, void *, void *, void *);
/* Test whether the point lies inside all three oriented triangle edges using the supplied normal. */
s32 func_0210c1dc(void *vertexA, void *vertexB, void *vertexC, void *point, void *normal) {
    s32 edgeCross[3];
    func_0210c094(point, vertexA, vertexB, edgeCross);
    if (func_02002158(edgeCross, normal) < 0) {
        return 0;
    }
    func_0210c094(point, vertexB, vertexC, edgeCross);
    if (func_02002158(edgeCross, normal) < 0) {
        return 0;
    }
    func_0210c094(point, vertexC, vertexA, edgeCross);
    if (func_02002158(edgeCross, normal) >= 0) {
        return 1;
    }
    return 0;
}

/* Return the rounded distance between two 2D points using the DS square-root unit. */
s32 func_0210c28c(s32 *pointA, s32 *pointB) {
    s32 deltaX = pointA[0] - pointB[0];
    s32 deltaY = pointA[1] - pointB[1];
    s64 squaredDistance = (s64)deltaX * deltaX;
    squaredDistance += (s64)deltaY * deltaY;
    *(volatile u16 *)HW_SQRT_CONTROL = HW_SQRT_MODE_64;
    *(volatile u64 *)HW_SQRT_OPERAND = (u64)squaredDistance << 2;
    while (*(volatile u16 *)HW_SQRT_CONTROL & HW_SQRT_BUSY) {
    }
    return (*(volatile s32 *)HW_SQRT_RESULT + 1) >> 1;
}

/* Return the rounded horizontal distance between two 3D points using the DS square-root unit. */
s32 func_0210c2f4(s32 *pointA, s32 *pointB) {
    s32 deltaX = pointA[0] - pointB[0];
    s32 deltaZ = pointA[2] - pointB[2];
    s64 squaredDistance = (s64)deltaX * deltaX;
    squaredDistance += (s64)deltaZ * deltaZ;
    *(volatile u16 *)HW_SQRT_CONTROL = HW_SQRT_MODE_64;
    *(volatile u64 *)HW_SQRT_OPERAND = (u64)squaredDistance << 2;
    while (*(volatile u16 *)HW_SQRT_CONTROL & HW_SQRT_BUSY) {
    }
    return (*(volatile s32 *)HW_SQRT_RESULT + 1) >> 1;
}

extern s32 func_02002080(s32, s32);
extern s32 func_02002158(void *, void *);
/* Initialize a linear tween, snapping to the target when its duration is zero. */
void func_0210c35c(LinearTween *tween, s32 startValue, s32 targetValue, s32 durationTicks) {
    tween->target = targetValue;
    tween->remainingTicks = durationTicks;
    if (durationTicks == 0) {
        tween->value = targetValue;
        tween->step = 0;
        return;
    }
    tween->value = startValue;
    tween->step = func_02002080(targetValue - startValue, durationTicks);
}

/* Advance an active linear tween and snap to its target when the duration expires. */
s32 func_0210c398(LinearTween *tween) {
    s32 remainingTicks = tween->remainingTicks;
    if (remainingTicks == 0) {
        return 0;
    }
    tween->value += tween->step << data_02162834[0];
    remainingTicks -= data_0216281c;
    tween->remainingTicks = remainingTicks;
    if (remainingTicks <= 0) {
        tween->value = tween->target;
        tween->remainingTicks = 0;
    }
    return 1;
}

void func_0210c3f8(s32 *bounds) {
    /* Order both coordinate pairs so each minimum precedes its maximum. */
    s32 firstCoordinate;
    s32 secondCoordinate;
    secondCoordinate = bounds[3];
    firstCoordinate = bounds[1];
    if (firstCoordinate > secondCoordinate) {
        bounds[1] = secondCoordinate;
        bounds[3] = firstCoordinate;
    }
    secondCoordinate = bounds[2];
    firstCoordinate = bounds[0];
    if (firstCoordinate > secondCoordinate) {
        bounds[0] = secondCoordinate;
        bounds[2] = firstCoordinate;
    }
}

extern u32 func_0200698c(void);
extern u32 func_0200e280(void);
extern u32 *data_0216267c;
extern u32 data_02162834[];
extern u32 data_0216281c;
extern u8 func_02117090(void);
extern void func_02109f24(void *);
/* Return the microphone write offset, or zero when capture is unavailable or outside its buffer. */
u32 func_0210c424(void) {
    u32 writeAddress;
    u32 bufferAddress;
    if (func_0200698c() != 0) {
        return 0;
    }
    writeAddress = func_0200e280();
    bufferAddress = data_0216267c[0];
    if (writeAddress < bufferAddress || writeAddress >= bufferAddress + MICROPHONE_SAMPLE_BUFFER_BYTES) {
        return 0;
    }
    return writeAddress - bufferAddress;
}

extern u32 func_0210c424(void);
void func_0210c470(void) {
    u32 *microphone;
    u8 *samples;
    u32 writeOffset;
    u32 sampleIndex;
    s32 clippedCount;

    /* Flag loud microphone input when over 24 of the latest 64 samples approach full scale. */
    if (func_0200698c() != 0) {
        return;
    }
    microphone = data_0216267c;
    if (microphone == NULL || microphone[8] == 0 || microphone[9] == 0) {
        *(u32 *)((u8 *)&data_0216267c + 4) = 0;
        return;
    }
    samples = (u8 *)microphone[0];
    writeOffset = func_0210c424();
    sampleIndex = (writeOffset - 0x40) & 0x3ff;
    clippedCount = 0;
    if (sampleIndex == writeOffset) {
        goto done;
    }
    do {
        s8 sample = (s8)samples[sampleIndex];
        if (sample >= 123) {
            goto inc;
        }
        if (sample >= -123) {
            goto advance;
        }
    inc:
        clippedCount++;
    advance:
        sampleIndex = (sampleIndex + 1) & 0x3ff;
    } while (sampleIndex != writeOffset);
done:
    *(u32 *)((u8 *)&data_0216267c + 4) = (clippedCount > 0x18);
}

/* Allocate aligned memory from the game heap, taking its lock when enabled. */
void* func_0210c518(u32 size, s32 alignment)
{
    extern u8 data_02162684;
    extern u16 data_02162688;
    extern void* data_02162638;

    extern u32 func_02008128(void);
    extern void func_0200813c(u32);
    extern s32 func_02006afc(u16*);
    extern void func_02006b4c(void*);
    extern void* func_02117008(void*, u32, s32);
    extern void func_021091b4(void);

    void* memory;
    u32 interruptState;

    if (data_02162684 != 0) {
        interruptState = func_02008128();
        func_02006afc(&data_02162688);
    }

    memory = func_02117008(data_02162638, size, alignment);

    if (data_02162684 != 0) {
        func_02006b4c(&data_02162688);
        func_0200813c(interruptState);
    }

    func_021091b4();

    return memory;
}

/* Allocate an aligned block from the game heap, clear it, and service audio. */
void *func_0210c594(u32 size, s32 alignment)
{
    extern void *func_0210c518(u32, s32);
    extern void func_02008f74(void *, u32, u32);
    extern void func_02008e68(u32, void *, u32);
    extern void func_021091b4(void);

    void *memory = func_0210c518(size, alignment);

    if (memory != NULL) {
        if (size & 3) {
            func_02008f74(memory, 0, size);
        } else {
            func_02008e68(0, memory, size);
        }
    }

    func_021091b4();

    return memory;
}

/* Release a managed resource reference or return an ordinary allocation to the game heap. */
void func_0210c5dc(void *memory) {
    extern u8 data_02162684;
    extern u16 data_02162688;
    extern void *data_02162638;
    extern u32 func_02008128(void);
    extern void func_0200813c(u32);
    extern s32 func_02006afc(u16 *);
    extern void func_02006b4c(void *);
    extern void func_02117038(void *, void *);
    extern void func_021091b4(void);
    extern void func_02109f24(void *);

    HeapResourceTag tag;
    u32 interruptState;
    u32 userTag = func_02117090();

    if (data_02162684 != 0) {
        interruptState = func_02008128();
        func_02006afc(&data_02162688);
    }
    *(u8 *)&tag = (u8)userTag;
    if (tag.managedResource) {
        func_02109f24(memory);
    } else {
        func_02117038(data_02162638, memory);
    }
    if (data_02162684 != 0) {
        func_02006b4c(&data_02162688);
        func_0200813c(interruptState);
    }
    func_021091b4();
}

/* Free a block from the default heap under the optional heap lock, then service audio. */
void func_0210c674(void *memory) {
    extern u8 data_02162684;
    extern u16 data_02162688;
    extern void *data_02162638;

    extern u32 func_02008128(void);
    extern void func_0200813c(u32);
    extern s32 func_02006afc(u16 *);
    extern void func_02006b4c(void *);
    extern void func_02117038(void *, void *);
    extern void func_021091b4(void);

    u32 interruptState;

    if (data_02162684 != 0) {
        interruptState = func_02008128();
        func_02006afc(&data_02162688);
    }

    func_02117038(data_02162638, memory);

    if (data_02162684 != 0) {
        func_02006b4c(&data_02162688);
        func_0200813c(interruptState);
    }

    func_021091b4();
}

