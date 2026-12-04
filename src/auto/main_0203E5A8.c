/* 6 functions from 0x0203D970 to 0x0203E8C0 (main), found by ds-decomp. */
#include "common.h"
typedef struct { s32 x,y,z; } Vec_0203d970;
static inline void adjust_vec_d970(Vec_0203d970 *v,Vec_0203d970 *p,s16 sine,s16 cosine) {
 s32 dx=v->x-p->x,dz=v->z-p->z;
 dx-=sine*10;dz-=cosine*10;
 v->x-=dx;v->z-=dz;
}
static inline void set_vec_d970(Vec_0203d970 *v,s32 x,s32 y,s32 z) { v->x=x;v->y=y;v->z=z; }
extern u8 *data_02160aec, *data_02160204, *data_02155984;
extern u8 *data_02160098[2];
extern const s16 gSinCosTable[];
typedef struct { u16 v[32]; } Table_0203d970_32;
typedef struct { u16 v[48]; } Table_0203d970_48;
extern const Table_0203d970_32 data_0213eef0;
extern const Table_0203d970_48 data_0213ef30;
extern s32 data_02151fcc;
extern u16 data_02151fca, gCameraYaw;
extern s32 func_020dddf0(void *,void *);
extern s32 func_020ddc8c(void *,void *);
extern void func_0203d864(void *);
void func_020ec548(void *);
u8 *func_020ec294(u32,u32,int,int);
void func_020ec88c(void *,int,int);
void func_020ec8cc(void *,int,int);
void func_021167f0(void *,void *);

typedef struct {
    s32 field_0;
    s32 field_4;
} Vec_0203e5a8;

#include "dialogue_portraits.h"

typedef struct {
    u8 pad[0x30];
    u16 *field_30;
    u8 pad2[0xc];
    s32 field_40;
    s32 field_44;
    u16 field_48;
    u16 field_4a;
    u16 field_4c;
    u16 field_4e;
    s32 field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5c;
} State_0203df40;

extern DialoguePortraitGlobals data_021600a0;
extern u32 data_02155c3c;
extern void *func_0210c594(u32, u32);
extern void func_021167ac(void *, u32);
extern void func_0210d9e4(void *);
extern void linked_list_remove(void **, void *);
extern void func_0210da14(void);
extern void func_0210c5dc(void *);
extern void func_0203e8c0(void);
extern s32 _s32_div_f(s32, s32);
extern u32 _dflt(s32);
extern void func_02020058(void);
extern void func_0201ff80(void);

#pragma push
#pragma scheduling off

#pragma optimization_level 3

/* Reject projections outside the segment, then evaluate the projected-coordinate distance. */
s32 func_0203e5a8(Vec_0203e5a8 *point, Vec_0203e5a8 *segmentStart, Vec_0203e5a8 *segmentEnd) {
    s32 segmentY = segmentEnd->field_4 - segmentStart->field_4;
    s32 pointY = point->field_4 - segmentStart->field_4;
    s32 segmentX = segmentEnd->field_0 - segmentStart->field_0;
    s32 pointX = point->field_0 - segmentStart->field_0;
    s32 projection = (segmentX * pointX + segmentY * pointY) / (segmentX * segmentX + segmentY * segmentY);
    if (projection < 0) goto outsideSegment;
    if (projection <= 1) goto evaluateDistance;
outsideSegment:
    return -1;
evaluateDistance: {
        s32 distanceComponent = segmentY * projection - pointX;
        _dflt(distanceComponent * distanceComponent);
        func_02020058();
        func_0201ff80();
    }
}

/* Allocate and schedule the dialogue portrait manager with both sides initially unselected. */
void func_0203e61c(void) {
    DialoguePortraitGlobals *portraits = &data_021600a0;
    if (portraits->manager != NULL) return;
    portraits->manager = (DialoguePortraitManager *)func_0210c594(DIALOGUE_PORTRAIT_MANAGER_BYTES, data_02155c3c);
    func_021167ac(&portraits->manager->portraits, DIALOGUE_PORTRAIT_LINK_OFFSET);
    portraits->manager->updateCallback = func_0203e8c0;
    portraits->manager->updatePriority = DIALOGUE_PORTRAIT_UPDATE_PRIORITY;
    func_0210d9e4(portraits->manager);
    portraits->manager->leftSlot = DIALOGUE_PORTRAIT_NO_SLOT;
    portraits->manager->rightSlot = DIALOGUE_PORTRAIT_NO_SLOT;
    portraits->manager->previousLeftSlot = DIALOGUE_PORTRAIT_NO_SLOT;
    portraits->manager->previousRightSlot = DIALOGUE_PORTRAIT_NO_SLOT;
    portraits->manager->removeLeftSlot = 0;
    portraits->manager->removeRightSlot = 0;
}

/* Free all dialogue portraits, unregister their update task, and destroy the manager. */
void func_0203e6bc(void) {
    DialoguePortraitGlobals *portraits;
    DialoguePortraitManager *manager;
    if (data_021600a0.manager != NULL) {
        void *portrait = data_021600a0.manager->portraits;
        if (portrait != NULL) {
            do {
                linked_list_remove(&data_021600a0.manager->portraits, portrait);
                if (portrait != NULL) func_0210c5dc(portrait);
                portrait = data_021600a0.manager->portraits;
            } while (portrait != NULL);
        }
        func_0210da14();
    }
    portraits = &data_021600a0;
    manager = portraits->manager;
    if (manager == NULL) return;
    func_0210c5dc(manager);
    portraits->manager = NULL;
}

/* Create a dialogue portrait, replacing the portrait with the same slot ID. */
void *func_0203e730(u32 resourceId, u32 slotId, int side, u32 skipSlide) {
    int resourceValue, resourceOffset;
    u8 *character;
    u8 *portrait;
    u8 *existing;
    int zero = 0;
    portrait = func_0210c594(0x28, data_02155c3c);
    if (side == 0) { resourceValue = 0x4000; resourceOffset = zero; }
    else if (side == 1) { resourceValue = 0x4000; resourceOffset = resourceValue; }
    portrait[0x18] = 0x28;
    *(u32 *)(portrait + 0x1c) = skipSlide;
    existing = data_021600a0.manager->portraits;
    while (existing) {
        if (*(u16 *)(existing + 6) == slotId) {
            linked_list_remove(&data_021600a0.manager->portraits, existing);
            character2d_destroy(*(void **)existing);
            if (existing) func_0210c5dc(existing);
            if (side == 0) data_021600a0.manager->previousLeftSlot = zero;
            else if (side == 1) data_021600a0.manager->previousRightSlot = zero;
            break;
        }
        existing = *(u8 **)(existing + 0x24);
    }
    character = func_020ec294(resourceId, slotId, resourceValue, resourceOffset);
    *(u16 *)(character + 0x10) = zero;
    if (side == 0) {
        *(u32 *)(portrait + 0xc) = 128; *(u32 *)(portrait + 0x10) = 64;
        (*(u8 **)(*(u8 **)character + 8))[0x70] |= 2;
    } else if (side == 1) { *(u32 *)(portrait + 0xc) = 152; *(u32 *)(portrait + 0x10) = 64; }
    *(u32 *)(character + 0x18) = 0x40000; *(u32 *)(character + 0x1c) = 0x244000;
    func_020ec88c(character, zero, zero); func_020ec8cc(character, zero, 1);
    *(u32 *)(portrait + 8) = zero; *(u16 *)(portrait + 4) = resourceId; *(u16 *)(portrait + 6) = slotId; *(void **)portrait = character;
    func_021167f0(&data_021600a0.manager->portraits, portrait);
    return portrait;
}

