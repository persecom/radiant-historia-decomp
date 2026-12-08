/* 30 functions from 0x020F46A0 to 0x020F5574 (main), found by ds-decomp. */
#include "common.h"
#include "sprite_manager.h"
static inline int check_f53_expected(s32 (*fn)(void *, int, int), void *cb, u32 expected) { int result; s32 value; result = 0; value = fn(cb,0,0); if ((s32)expected == value) result = 1; return result; }
static inline int check_f53_result(s32 expected, void *cb, s32 (*fn)(void *, int, int)) { int result = 0; if (expected == fn(cb,0,0)) result = 1; return result; }
extern u8 *data_021626e8[];
extern void func_0200c1a8(int, const char *);
extern void func_0200c1fc(int, const char *);
static inline int check_f53(s32 (*fn)(void *, int, int), void *cb) { int result = 0; if (-1 == fn(cb,0,0)) result = 1; return result; }
extern u32 func_0210cd50(void);
extern void func_0210cba0(u32, u32);
extern s32 func_ov000_02176da0(void *, int, int);
extern s32 func_ov000_02176e18(void *, int, int);
extern s32 func_ov000_02176e90(void *, int, int);
extern s32 func_ov000_02176ddc(void *, int, int);
extern s32 func_ov000_02176e54(void *, int, int);
extern s32 func_ov000_02176ecc(void *, int, int);
extern const s16 gSinCosTable[];
extern u8 data_021610a4[];
extern s32 func_02001fc0(s32);
extern void func_02000c04(void *,void *,void *);
extern u16 func_02118178(void *,void *);
extern void *func_0210c518(u32, void *);
extern void *func_020f4d40(u32);
extern void func_02008e68(u32, void *, u32);

extern void func_020a994c(void *);
extern void func_020a98a0(void *);
extern void func_020f58c0(void *);
extern void func_0210eb98(void *, s16, s16);
extern u16 func_020f57e8(void);
extern u8 *data_02160204;
extern u8 data_02151fd0[44];

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

extern void func_0210c5dc(void *);
extern void func_0210a76c(void *);
extern void func_0210aa14(void *);
extern u32 data_02155c3c;
extern u32 data_02162840[];
extern void *func_0210c594(u32, u32);
extern void func_020f5150(void);
extern void func_0210d9e4(void *);
extern void func_0210da14(void *);
extern void linked_list_remove(void *, void *);
extern void func_021167f0(void *, void *);
extern void func_020f4f38(void *, void *);
extern u32 data_02160c3c[];
extern u8 gCameraYaw[];
extern s32 func_02107d58(u32, u16, u16);
extern u8 *data_02160c34[];
extern u8 *data_02155984;
extern u32 data_02162834[];
extern void func_02002128(Vec3 *, void *, void *);
extern s32 func_02002080(s32, u32);
extern void func_021167ac(void *, s32);
extern void *data_02160c60[];
extern void *data_02160c54[];
/* Add a yaw increment and update the camera position using its current pitch and distance. */
s32 func_020f46a0(u16 yawIncrement) {
    *(u16 *)gCameraYaw += yawIncrement;
    return func_02107d58(*(u32 *)(gCameraYaw + 4), *(u16 *)(gCameraYaw + 2), *(u16 *)gCameraYaw);
}

void func_020f46cc(Vec3 *target, u32 frames) {
    /* Set a camera target and divide its displacement into per-frame tracking steps. */
    *(u32 *)((u8 *)((u32 *)data_02160c34)[1] + CAMERA_MOTION_FIELD_14) = 0;
    frames >>= data_02162834[0];
    func_02002128(target, data_02155984 + CAMERA_VIEW_TARGET, (u8 *)((u32 *)data_02160c34)[1] + CAMERA_MOTION_STEP_X);
    *(s32 *)((u8 *)((u32 *)data_02160c34)[1] + CAMERA_MOTION_STEP_X) = func_02002080(*(s32 *)((u8 *)((u32 *)data_02160c34)[1] + CAMERA_MOTION_STEP_X), frames);
    *(s32 *)((u8 *)((u32 *)data_02160c34)[1] + CAMERA_MOTION_STEP_Y) = func_02002080(*(s32 *)((u8 *)((u32 *)data_02160c34)[1] + CAMERA_MOTION_STEP_Y), frames);
    *(s32 *)((u8 *)((u32 *)data_02160c34)[1] + CAMERA_MOTION_STEP_Z) = func_02002080(*(s32 *)((u8 *)((u32 *)data_02160c34)[1] + CAMERA_MOTION_STEP_Z), frames);
    *(Vec3 *)((u8 *)((u32 *)data_02160c34)[1] + CAMERA_MOTION_TARGET) = *target;
}

void func_020f4774(Vec3 *target, s32 stepPercent) {
    /* Set each camera tracking step to a percentage of the remaining target displacement. */
    *(u32 *)((u8 *)((u32 *)data_02160c34)[1] + CAMERA_MOTION_FIELD_14) = 0;
    *(s32 *)((u8 *)((u32 *)data_02160c34)[1] + CAMERA_MOTION_STEP_X) = (target->x - *(s32 *)(data_02155984 + CAMERA_VIEW_TARGET)) * stepPercent / CAMERA_PERCENT_SCALE;
    *(s32 *)((u8 *)((u32 *)data_02160c34)[1] + CAMERA_MOTION_STEP_Y) = (target->y - *(s32 *)(data_02155984 + CAMERA_VIEW_TARGET + 4)) * stepPercent / CAMERA_PERCENT_SCALE;
    *(s32 *)((u8 *)((u32 *)data_02160c34)[1] + CAMERA_MOTION_STEP_Z) = (target->z - *(s32 *)(data_02155984 + CAMERA_VIEW_TARGET + 8)) * stepPercent / CAMERA_PERCENT_SCALE;
    *(Vec3 *)((u8 *)((u32 *)data_02160c34)[1] + CAMERA_MOTION_TARGET) = *target;
}

void func_020f4828(u16 arg0, u16 arg1) {
    *(u16 *)((u8 *)((u32 *)data_02160c34)[1] + 0x18) = arg0;
    *(u16 *)((u8 *)((u32 *)data_02160c34)[1] + 0x1a) = arg1;
}

void func_020f4844(u16 arg0, u16 arg1) {
    *(u16 *)((u8 *)((u32 *)data_02160c34)[1] + 0x1c) = arg0;
    *(u16 *)((u8 *)((u32 *)data_02160c34)[1] + 0x1e) = arg1;
}

void func_020f4860(u32 arg0) {
    data_02160c3c[1] = arg0;
}

void func_020f4870(void) {
    /* Release the active character and palette resource pair, then clear its manager slot. */
    if (data_02160c3c[1] == 0) {
        return;
    }
    func_0210a76c(*(void **)data_02160c3c[1]);
    func_0210aa14(*(void **)((u8 *)data_02160c3c[1] + 4));
    if (data_02160c3c[1] != 0) {
        func_0210c5dc((void *)data_02160c3c[1]);
        data_02160c3c[1] = 0;
    }
}

/* Queue the sprite update task at the requested priority and increment the task count. */
void func_020f48b8(u32 priority) {
    *(u32 *)((u8 **)data_02160c3c)[SPRITE_MANAGER_FRAME_TASK_WORD] = (u32)func_020f5150;
    *(u32 *)(((u8 **)data_02160c3c)[SPRITE_MANAGER_FRAME_TASK_WORD] + SPRITE_FRAME_TASK_PRIORITY) = priority;
    func_0210d9e4(((u8 **)data_02160c3c)[SPRITE_MANAGER_FRAME_TASK_WORD]);
    data_02162840[0]++;
}

void func_020f48fc(void) {
    /* Remove the sprite manager's frame task and decrement the registered task count. */
    func_0210da14((void *)data_02160c3c[SPRITE_MANAGER_FRAME_TASK_WORD]);
    data_02162840[0]--;
}

#pragma push
#pragma opt_common_subs off
void func_020f4928(void) {
    u8 *p;
    s32 i;

    ((u8 **)data_02160c3c)[4] = func_0210c594(0x14, data_02155c3c);
    p = func_0210c594(0xc, data_02155c3c);
    func_021167ac((*(u8 *volatile *)data_02160c3c = p), 0x4c);
    p = func_0210c594(0xc, data_02155c3c);
    ((u8 **)data_02160c3c)[2] = p;
    func_021167ac(p, 0x38);

    for (i = 0; i < 5; i++) {
        p = func_0210c594(0x10, data_02155c3c);
        data_02160c60[i] = p;
        func_021167ac(p, 0x38);
    }

    for (i = 0; i < 3; i++) {
        p = func_0210c594(0xc, data_02155c3c);
        data_02160c54[i] = p;
        func_021167ac(p, 0x38);
    }

    p = func_0210c594(0xc, data_02155c3c);
    ((u8 **)data_02160c3c)[3] = p;
    func_021167ac(p, 0x38);

    func_020f48b8(0x3fb);
}
#pragma pop
extern void func_020f4d0c(void *);
extern void func_020f4f04(u8 *);
/* Stop the manager callback, destroy all registered entries, and release its lists. */
void func_020f4a24(void) {
 s32 zero=0;
 void **managerSlots;
 void **entryList;
 s32 listIndex;
 func_020f48fc();
 managerSlots=(void **)data_02160c3c;
 if(managerSlots[4]) {
 func_0210c5dc((void *)managerSlots[4]);
 managerSlots[4]=(void *)zero;
 }
 while(*(void **)managerSlots[0])func_020f4d0c(*(void **)managerSlots[0]);
 entryList=(void **)managerSlots[2];
 while(*entryList)func_020f4f04(*entryList);
 {
 void **entryList;
 s32 listIndex;
 for(listIndex=0;listIndex<5;listIndex++) {
 entryList=data_02160c60[listIndex];
 while(*entryList)func_020f4f04(*entryList);
 }
 }
 {
 void **entryList;
 s32 listIndex;
 for(listIndex=0;listIndex<3;listIndex++) {
 entryList=data_02160c54[listIndex];
 while(*entryList)func_020f4f04(*entryList);
 }
 }
 if(managerSlots[0]){func_0210c5dc((void *)managerSlots[0]);managerSlots[0]=(void *)zero;}
 if(managerSlots[2]){func_0210c5dc((void *)managerSlots[2]);managerSlots[2]=(void *)zero;}
 for(listIndex=0;listIndex<5;listIndex++) {
 if(data_02160c60[listIndex]){func_0210c5dc(data_02160c60[listIndex]);data_02160c60[listIndex]=(void *)zero;}
 }
 for(listIndex=0;listIndex<3;listIndex++) {
 if(data_02160c54[listIndex]){func_0210c5dc(data_02160c54[listIndex]);data_02160c54[listIndex]=(void *)zero;}
 }
 entryList=(void **)managerSlots[3];
 while(*entryList)func_020f4f04(*entryList);
 if(managerSlots[3]){func_0210c5dc((void *)managerSlots[3]);managerSlots[3]=(void *)zero;}
 func_020f4870();
}

void *func_020f4bb4(void) {
    return func_0210c594(0x1c, data_02155c3c);
}

void func_020f4bd0(void *arg0) {
    if (arg0 != NULL) {
        func_0210c5dc(arg0);
    }
}

/* Cache the sprite resource fields and pack their initial OAM attributes. */
s32 func_020f4be4(u32 *oamData, u32 *parameters) {
    u32 objectMode = parameters[0];
    u32 colorBits = parameters[4];
    u32 shapeAndSize = parameters[1];
    u32 tileIndex = parameters[2];
    u32 palette = parameters[3];
    oamData[2] = objectMode;
    oamData[6] = colorBits;
    oamData[3] = shapeAndSize;
    oamData[4] = tileIndex;
    oamData[5] = palette;
    oamData[0] = colorBits | (shapeAndSize | (objectMode << SPRITE_OAM_MODE_SHIFT));
    *(u16 *)(oamData + 1) = (tileIndex | SPRITE_OAM_DEFAULT_PRIORITY) | (palette << SPRITE_OAM_PALETTE_SHIFT);
    return 1;
}

u8 *func_020f4c2c(u32 affineId) {
    /* Allocate a unique sprite affine entry with identity transforms. */
    s32 size = SPRITE_AFFINE_ENTRY_SIZE;
    u8 *entry = func_0210c518(size, (void *)data_02155c3c);
    s32 zero = 0;
    func_02008e68(zero, entry, size);
    if (func_020f4d40(affineId) != 0) {
        if (entry != NULL) func_0210c5dc(entry);
        return NULL;
    }
    if (affineId >= SPRITE_AFFINE_ID_COUNT) {
        if (entry != NULL) func_0210c5dc(entry);
        return NULL;
    }
    *(s32 *)(entry + SPRITE_AFFINE_SCALE_X) = SPRITE_AFFINE_UNIT_SCALE;
    *(s32 *)(entry + SPRITE_AFFINE_SCALE_Y) = SPRITE_AFFINE_UNIT_SCALE;
    *(s32 *)(entry + SPRITE_AFFINE_SCALE_DIRTY) = 1;
    *(u16 *)(entry + SPRITE_AFFINE_ANGLE) = zero;
    *(s32 *)(entry + SPRITE_AFFINE_ROTATION_DIRTY) = 1;
    *(u32 *)(entry + SPRITE_AFFINE_ID) = affineId;
    func_02000bec(entry);
    func_02000bec(entry + SPRITE_AFFINE_SCALE_MATRIX);
    func_02000bec(entry + SPRITE_AFFINE_ROTATION_MATRIX);
    if (*(u32 *)(entry + SPRITE_AFFINE_LINK_PREVIOUS) == 0) func_021167f0((void *)data_02160c3c[0], entry);
    return entry;
}

/* Unlink an affine entry from the sprite manager and free its storage. */
void func_020f4d0c(void *affineEntry) {
    if (affineEntry == NULL) {
        return;
    }
    linked_list_remove((void *)data_02160c3c[0], affineEntry);
    if (affineEntry != NULL) {
        func_0210c5dc(affineEntry);
    }
}

/* Find a registered sprite affine entry by its ID. */
void *func_020f4d40(u32 affineId) {
    u8 *entry = NULL;
    for (; (entry = (entry != NULL) ? *(u8 **)(entry + *(u16 *)((u8 *)data_02160c3c[0] + INTRUSIVE_LIST_LINK_OFFSET) + INTRUSIVE_LINK_NEXT) : *(u8 **)data_02160c3c[0]) != NULL;) {
        if (*(u32 *)(entry + SPRITE_AFFINE_ID) == affineId) {
            return entry;
        }
    }
    return NULL;
}

/* Rebuild dirty sprite scale/rotation matrices and register them in the OAM buffer. */
void func_020f4d88(void) {
    u8 *entry = *(u8 **)data_02160c3c[0];
    s32 zero = 0;
    s32 clear = 0;
    while (entry) {
        s32 scaleDirty = *(s32 *)(entry + SPRITE_AFFINE_SCALE_DIRTY);
        s32 rotationDirty;
        u8 *next = *(u8 **)(entry + SPRITE_AFFINE_NEXT);
        rotationDirty = *(s32 *)(entry + SPRITE_AFFINE_ROTATION_DIRTY);
        if (scaleDirty) {
            s32 scaleX = *(s32 *)(entry + SPRITE_AFFINE_SCALE_X);
            s32 scaleY;
            s32 inverseX, inverseY;
            if (scaleX > SPRITE_AFFINE_MAX_SCALE) scaleX = SPRITE_AFFINE_MAX_SCALE; else if (scaleX < SPRITE_AFFINE_MIN_SCALE) scaleX = SPRITE_AFFINE_MIN_SCALE;
            *(s32 *)(entry + SPRITE_AFFINE_SCALE_X) = scaleX;
            scaleY = *(s32 *)(entry + SPRITE_AFFINE_SCALE_Y);
            if (scaleY > SPRITE_AFFINE_MAX_SCALE) scaleY = SPRITE_AFFINE_MAX_SCALE; else if (scaleY < SPRITE_AFFINE_MIN_SCALE) scaleY = SPRITE_AFFINE_MIN_SCALE;
            *(s32 *)(entry + SPRITE_AFFINE_SCALE_Y) = scaleY;
            inverseX = func_02001fc0(*(s32 *)(entry + SPRITE_AFFINE_SCALE_X));
            inverseY = func_02001fc0(*(s32 *)(entry + SPRITE_AFFINE_SCALE_Y));
            *(s32 *)(entry + SPRITE_AFFINE_SCALE_MATRIX) = inverseX; *(s32 *)(entry + 0x14) = zero; *(s32 *)(entry + 0x18) = zero; *(s32 *)(entry + 0x1c) = inverseY;
        }
        if (rotationDirty) {
            s32 tableIndex = (*(u16 *)(entry + SPRITE_AFFINE_ANGLE) >> 4) * 2;
            s32 cosine = *(const s16 *)((const u8 *)gSinCosTable + tableIndex * 2 + 2);
            s32 sine = gSinCosTable[tableIndex];
            *(s32 *)(entry + SPRITE_AFFINE_ROTATION_MATRIX) = cosine; *(s32 *)(entry + 0x30) = sine; *(s32 *)(entry + 0x34) = -sine; *(s32 *)(entry + 0x38) = cosine;
        }
        if (scaleDirty || rotationDirty) func_02000c04(entry + SPRITE_AFFINE_SCALE_MATRIX, entry + SPRITE_AFFINE_ROTATION_MATRIX, entry);
        *(s32 *)(entry + SPRITE_AFFINE_SCALE_DIRTY) = clear; *(s32 *)(entry + SPRITE_AFFINE_ROTATION_DIRTY) = clear;
        *(u16 *)(entry + SPRITE_AFFINE_INDEX) = func_02118178(data_021610a4, entry);
        entry = next;
    }
}

extern void linked_list_remove(void *, void *);
extern void *func_0210c518(u32, void *);
extern void func_02008e68(u32, void *, u32);
/* Cache the sprite tile index and update its packed OAM attribute. */
void func_020f4ea4(u8 *oamData, u32 tileIndex) {
    *(u32 *)(oamData + SPRITE_OAM_CACHED_TILE_INDEX) = tileIndex;
    *(u16 *)(oamData + SPRITE_OAM_ATTRIBUTE_2) = (*(u16 *)(oamData + SPRITE_OAM_ATTRIBUTE_2) & ~SPRITE_OAM_TILE_INDEX_MASK) | tileIndex;
}

void *func_020f4ec4(void) {
    /* Allocate a cleared sprite entry with visibility enabled. */
    void *sprite = func_0210c518(SPRITE_ENTRY_SIZE, (void *)data_02155c3c);
    func_02008e68(0, sprite, SPRITE_ENTRY_SIZE);
    *(u32 *)((u8 *)sprite + SPRITE_VISIBLE) = 1;
    return sprite;
}

/* Free a sprite's OAM data, unlink it from its owner list, and release the sprite. */
void func_020f4f04(u8 *sprite) {
    if (sprite == NULL) {
        return;
    }
    func_020f4bd0(*(void **)sprite);
    linked_list_remove(*(void **)(sprite + SPRITE_OWNER_LIST), sprite);
    if (sprite != NULL) {
        func_0210c5dc(sprite);
    }
}

/* Set pixel dimensions from the resource's packed OAM shape and size. */
void func_020f4f38(void *sprite, void *resource) {
 s32 *spriteWords=sprite;
 switch(*(s32 *)((u8 *)resource+4)) {
 case SPRITE_SIZE_8X8:spriteWords[5]=8;spriteWords[6]=8;break;
 case SPRITE_SIZE_16X8:spriteWords[5]=16;spriteWords[6]=8;break;
 case SPRITE_SIZE_16X16:spriteWords[5]=16;spriteWords[6]=16;break;
 case SPRITE_SIZE_32X8:spriteWords[5]=32;spriteWords[6]=8;break;
 case SPRITE_SIZE_8X16:spriteWords[5]=8;spriteWords[6]=16;break;
 case SPRITE_SIZE_8X32:spriteWords[5]=8;spriteWords[6]=32;break;
 case SPRITE_SIZE_32X32:spriteWords[5]=32;spriteWords[6]=32;break;
 case SPRITE_SIZE_32X16:spriteWords[5]=32;spriteWords[6]=16;break;
 case SPRITE_SIZE_16X32:spriteWords[5]=16;spriteWords[6]=32;break;
 case SPRITE_SIZE_64X64:spriteWords[5]=64;spriteWords[6]=64;break;
 case SPRITE_SIZE_64X32:spriteWords[5]=64;spriteWords[6]=32;break;
 case SPRITE_SIZE_32X64:spriteWords[5]=32;spriteWords[6]=64;break;
 }
}

/* Bind OAM and affine data, register the sprite, and copy its priority into OAM. */
s32 func_020f5068(u8 *sprite, void *oamData, u32 affineEntry) {
    *(void **)sprite = oamData;
    *(u32 *)(sprite + SPRITE_AFFINE) = affineEntry;
    if (*(void **)(sprite + SPRITE_OWNER_LIST) == NULL) {
        func_021167f0((void *)data_02160c3c[SPRITE_MANAGER_ACTIVE_LIST_WORD], sprite);
        *(u32 *)(sprite + SPRITE_OWNER_LIST) = data_02160c3c[SPRITE_MANAGER_ACTIVE_LIST_WORD];
    }
    *(u16 *)(*(u8 **)sprite + SPRITE_OAM_ATTRIBUTE_2) = (*(u16 *)(*(u8 **)sprite + SPRITE_OAM_ATTRIBUTE_2) & ~SPRITE_OAM_PRIORITY_MASK) | (sprite[SPRITE_PRIORITY] << SPRITE_OAM_PRIORITY_SHIFT);
    return 1;
}

/* Build the sprite's OAM data, set its dimensions, and register it with its affine entry. */
s32 func_020f50bc(u8 *sprite, u32 *oamParameters, u32 affineEntry) {
    u32 *oamData = (u32 *)func_020f4bb4();
    if (!func_020f4be4(oamData, oamParameters)) {
        func_020f4bd0(oamData);
        return 0;
    }
    func_020f4f38(sprite, oamParameters);
    return func_020f5068(sprite, oamData, affineEntry);
}

/* Change sprite visibility and adjust the owner's counter when field 0x1c enables tracking. */
void func_020f5114(u8 *sprite, s32 visible) {
    if (*(s32 *)(sprite + SPRITE_VISIBLE) == visible) {
        return;
    }
    if (*(s32 *)(sprite + 0x1c) != 0) {
        if (visible != 0) {
            (*(u16 *)(*(u8 **)(sprite + SPRITE_OWNER_LIST) + 0xc))--;
        } else {
            (*(u16 *)(*(u8 **)(sprite + SPRITE_OWNER_LIST) + 0xc))++;
        }
    }
    *(s32 *)(sprite + SPRITE_VISIBLE) = visible;
}

/* Update affine transforms, submit sprites by layer, and queue retired entries. */
void func_020f5150(void) {
s32 retireFrame=((s32)data_02160c3c[5]+1)%SPRITE_RETAINED_FRAMES;
u8 *sprite,*nextSprite,*oam; int layer;
func_020f4d88();
for(layer=0;layer<SPRITE_DRAW_LAYERS;layer++) {
sprite=*(u8 **)data_02160c3c[3];
while(sprite) {
nextSprite=*(u8 **)(sprite+SPRITE_NEXT);
if(*(u16 *)(sprite+SPRITE_DRAW_LAYER)==layer) {
oam=*(u8 **)sprite;
if(oam) *(u32 *)(oam+4)=(*(u32 *)(oam+4)&~0xc00)|((sprite[0x10]&3)<<10);
if(*(void (**)(void *))(sprite+SPRITE_UPDATE_CALLBACK)) (*(void (**)(void *))(sprite+SPRITE_UPDATE_CALLBACK))(sprite);
if(*(u32 *)(sprite+SPRITE_DELETE_PENDING)) func_020f4f04(sprite);
else if(*(u32 *)(sprite+SPRITE_VISIBLE) && oam) {
*(u32 *)oam=(*(u32 *)oam&0xfe00ff00)|(*(u32 *)(sprite+SPRITE_Y)&255)|((*(u32 *)(sprite+8)&511)<<16);
if(*(u8 **)(sprite+4)) func_0211809c(data_021610a4,oam,*(u16 *)(*(u8 **)(sprite+4)+0x48));
else func_0211809c(data_021610a4,oam,0);
}
}
sprite=nextSprite;
}
}
sprite=*(u8 **)data_02160c3c[2];
while(sprite) {
nextSprite=*(u8 **)(sprite+SPRITE_NEXT);
linked_list_remove((void *)data_02160c3c[2],sprite);
func_02116894(data_02160c54[retireFrame],*(void **)data_02160c54[retireFrame],sprite);
*(void **)(sprite+SPRITE_OWNER_LIST)=data_02160c54[retireFrame];
sprite=nextSprite;
}
}

/* Start the selected map's area-parameter script and append its handle to the list. */
u16 func_020f52dc(void *runnerList, s16 areaOverride, s16 mapOverride) {
    u16 mapId = *(u16 *)(data_02160204 + FIELD_SUBSCREEN_MAP_ID);
    s16 areaId = (mapId - 1) / FIELD_SUBSCREEN_MAPS_PER_AREA + 1;
    s16 scriptMapId = mapId;
    if (areaOverride != 0) {
        areaId = areaOverride;
        scriptMapId = mapOverride;
    }
    format_shared_string(data_02151fd0, areaId, scriptMapId);
    {
        u16 runnerHandle = func_020f57e8();
        if (runnerHandle == 0) {
            return 0;
        }
        func_021167f0(runnerList, (void *)runnerHandle);
        return runnerHandle;
    }
}

/* Remove a script runner from its owning list, stop its callback, and release it. */
BOOL func_020f5364(void *runnerList, void *runner) {
    u8 *node;
    if (runnerList == NULL || runner == NULL) {
        goto fail;
    }
    node = *(u8 **)runnerList;
    while (node != NULL) {
        if (node == runner) {
            break;
        }
        node = *(u8 **)(node + SCRIPT_RUNNER_NEXT);
    }
    if (node == NULL) {
        goto fail;
    }
    linked_list_remove(runnerList, node);
    if (*(void **)(node + SCRIPT_RUNNER_RESOURCE) != NULL) {
        *(u32 *)(node + SCRIPT_RUNNER_STOP_COUNT) += 1;
        func_020a994c(node + SCRIPT_RUNNER_CALLBACK);
        func_020a98a0(node + SCRIPT_RUNNER_CALLBACK);
    }
    func_020f58c0(node);
    return TRUE;
fail:
    return FALSE;
}

u32 func_020f53e4(void (*arg0)(void)) {
    if (arg0 != NULL) {
        arg0();
    }
    return ~(u32)arg0;
}

#pragma opt_propagation off
s32 func_020f53fc(void) {
    /* Select script sections according to the six protection-check results. */
    const char *scopeName = "";
    u8 *scriptState = *(u8 **)(data_021626e8[0] + PROTECTION_SCRIPT_CONTEXT);
    u8 sectionIndex = 0;
    func_0200c1a8(0, scopeName);
    do {
        *(u32 *)(scriptState + PROTECTION_SCRIPT_SECTIONS + 4 * sectionIndex) = func_0210cd50();
        sectionIndex++;
    } while (sectionIndex < PROTECTION_SCRIPT_SECTION_COUNT);
    {
        s32 expectedResult = -1;
        if (check_f53_result(expectedResult, (void *)func_020f53e4, func_ov000_02176da0))
            func_0210cba0(*(u32 *)(scriptState + PROTECTION_SCRIPT_FILE), *(u32 *)(scriptState + PROTECTION_SCRIPT_SECTIONS));
        if (check_f53_result(expectedResult, (void *)func_020f53e4, func_ov000_02176e18))
            func_0210cba0(*(u32 *)(scriptState + PROTECTION_SCRIPT_FILE), *(u32 *)(scriptState + PROTECTION_SCRIPT_SECTIONS));
        if (check_f53_result(expectedResult, (void *)func_020f53e4, func_ov000_02176e90))
            func_0210cba0(*(u32 *)(scriptState + PROTECTION_SCRIPT_FILE), *(u32 *)(scriptState + PROTECTION_SCRIPT_SECTIONS));
        if (check_f53_result(expectedResult, (void *)func_020f53e4, func_ov000_02176ddc) &&
            check_f53_result(expectedResult, (void *)func_020f53e4, func_ov000_02176e54) &&
            check_f53_result(expectedResult, (void *)func_020f53e4, func_ov000_02176ecc))
            func_0210cba0(*(u32 *)(scriptState + PROTECTION_SCRIPT_FILE), *(u32 *)(scriptState + PROTECTION_SCRIPT_ALTERNATE_SECTION));
        else
            func_0210cba0(*(u32 *)(scriptState + PROTECTION_SCRIPT_FILE), *(u32 *)(scriptState + PROTECTION_SCRIPT_SECTIONS));
        func_0200c1fc(0, scopeName);
        return 1;
    }
}
#pragma opt_propagation on
