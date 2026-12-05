/* 51 functions from 0x021133F8 to 0x021143C0 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    s32 a[5];
} UnkStruct20;

typedef struct {
    u8 pad[0x1c];
    s32 field_1c;
} Unk_02114068;

typedef struct {
    u16 a[5][2];
} UnkStruct20_u16;

extern UnkStruct20_u16 data_02144d20;

extern u8 data_02155dac[];
extern u8 data_02155d98[];
extern void func_021093f0(void *);
extern u8 *data_0216bf88;
extern s32 data_02155c3c;
extern UnkStruct20 data_02155d30;
extern UnkStruct20 data_02155d44;
extern void func_021140b8(void *, s32);
extern void *func_021092d8(void *);
extern u8 *func_0210c594(s32, s32);
extern s32 func_020f685c(void *, s32);
extern void func_021167f0(void *, void *);
extern s32 func_02109444(void *);
extern void func_021093b0(void *);
extern s32 func_020a94b8(s32);
extern u32 data_0216bfc0[];
extern u8 data_0216c440[];
extern u8 data_0216c43c[];
extern u8 data_0216c424[];
extern u8 data_0216bfe4[];
extern void *func_0211543c(u32, s32, void *, s32, s32);
extern u32 func_021152f4(void *, s32);
extern void func_02114370(u8 *);
extern void func_02114c28(void);
extern s32 func_02009d2c(void);
extern void func_02009b24(s32);
extern void func_02009cc0(s32);
extern void func_0200964c(u32, s32);
extern void func_0200966c(u32, s32);
extern void func_02009540(u32);
extern void func_02116720(s32 *, s32, s32);

typedef struct {
    s8 unk_00;
    u8 pad_01[3];
    u32 unk_04;
    u32 unk_08;
    u32 unk_0c;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1c;
    u32 unk_20;
    u32 unk_24;
} Unk_0216bf90;
extern Unk_0216bf90 data_0216bf90;
extern u8 data_0216bfa0[16];
extern u8 data_0216bfb0[16];
extern void func_02009834(void);
extern void func_0200f0a4(u32);
extern void func_0200f0c4(u32);
extern void func_02113a80(void);
extern void func_02114aa4(void);
extern void func_02113da8(void);
extern s32 func_02009964(s32);
extern void func_02113e5c(void);
extern void func_02114ac4(void);
extern void func_02116350(void);
extern void func_02009b24(s32);
extern void func_02113bcc(s32);
extern void func_0211630c(s32);
extern void func_02114b44(void);
extern void func_020097d0(s32);
extern void func_020095a8(u32, u32, u32, s32);
extern s32 func_02009d2c(void);
extern void func_02009cc0(s32);
extern void func_02113948(void);
extern void func_02113980(void);

typedef struct {
    u8 unk_00[0x2c];
    u8 flag_2c;
    u8 unk_2d[0x17];
} UnkEntry_0216bfe4;
extern u8 data_0216bfd8[12];
extern const s16 data_0213e51c[];
extern u32 func_0200a040(void);
extern s32 func_02009d58(s32);
extern void func_0211677c(void *);
extern s32 func_02116748(void *);
extern s32 func_02116794(void *);
extern void func_02009528(u8,s32);
extern void func_02009508(s32);
extern void func_021142f0();
extern void *func_02116958(void *, void *);
extern void func_02116708(u8 *);
extern void func_0211424c();
extern void *func_02114284(s32);
extern void func_021141a8(void *, u8 *);
extern void func_021143c0(u8 *, s32);
extern void linked_list_remove(void *, void *);
extern void func_02115380(u32);
extern void func_02116894(void *, void *, void *);

extern void func_02114c80(void);
extern void func_02112f88(void);

extern s32 func_02110b38(u16);
extern s32 func_021136e4(s32);
#pragma optimization_level 0

extern void func_0211379c(s32, u16 *, u16 *);
extern s32 func_02022068(u16);
#pragma optimization_level 0

#pragma optimization_level 0

#pragma optimization_level 4

#pragma optimization_level 4

#pragma optimization_level 4

extern u32 data_0216bf8c[4];

extern void func_021167ac(void *, s32);
extern u8 data_0216bfcc[];
extern void func_020094e0(u8);
extern void func_02009558(u32, u32, u32);

extern void func_021142f0();

extern void func_02114160(u8 *);
#pragma push
#pragma opt_propagation off

#pragma push
#pragma opt_common_subexpressions off
/* Queue sound preparation and the owner's optional channel setting, then track completion. */
void func_02114068(u8 *instance) {
    u8 *owner = *(u8 **)(instance + ACTIVE_SOUND_OWNER_LIST);
    s32 channelSetting;
    func_020094e0(instance[ACTIVE_SOUND_CHANNEL]);
    channelSetting = *(s32 *)(owner + 0x1c);
    if (channelSetting != 0) {
        func_02009558(instance[ACTIVE_SOUND_CHANNEL], 0xffff, channelSetting);
    }
    func_02114160(instance);
    *(s32 *)(instance + ACTIVE_SOUND_COMMAND_TAG) = func_02009d2c();
    instance[ACTIVE_SOUND_PENDING_COMMAND] = 1;
    instance[ACTIVE_SOUND_STATE] = 1;
}
#pragma pop
/* Stop immediately or fade the sound to silence over the requested number of ticks. */
void func_021140b8(void *instancePtr, s32 fadeTicks) {
    u8 *instance = (u8 *)instancePtr;
    if (instance == NULL || instance[ACTIVE_SOUND_STATE] == 0) {
        return;
    }
    if (fadeTicks == 0) {
        ((void (*)(void *))func_0211424c)(instance);
        return;
    }
    func_02116720((s32 *)(instance + ACTIVE_SOUND_VOLUME_RAMP), 0, fadeTicks);
    func_021143c0(instance, 0);
    instance[ACTIVE_SOUND_STATE] = ACTIVE_SOUND_FADING_OUT;
}

/* Attach a free category resource to a sound instance and reset its heap before use. */
void *func_02114108(u32 category, u8 *instance) {
    u8 *resourcePool = (u8 *)data_0216c424 + category * SCOPED_HEAP_CATEGORY_BYTES;
    void *resource = func_02116958(resourcePool + SCOPED_HEAP_CHILD_LIST, NULL);
    if (resource == NULL) {
        return NULL;
    }
    linked_list_remove(resourcePool + SCOPED_HEAP_CHILD_LIST, resource);
    *(u32 *)((u8 *)resource + ACTIVE_SOUND_RESOURCE_OWNER) = (u32)instance;
    *(u32 *)(instance + ACTIVE_SOUND_RESOURCE) = (u32)resource;
    func_02115380(*(u32 *)((u8 *)resource + 8));
    return *(void **)((u8 *)resource + 8);
}

/* Reset sound command state and initialize the volume ramp to full volume. */
void func_02114160(u8 *instance) {
    *(u8 *)(instance + ACTIVE_SOUND_UNK_2E) = 0;
    *(u8 *)(instance + ACTIVE_SOUND_COMMAND_DONE) = 0;
    *(u8 *)(instance + ACTIVE_SOUND_PENDING_COMMAND) = 0;
    *(u16 *)(instance + ACTIVE_SOUND_TAG_MODE) = 0;
    *(u16 *)(instance + ACTIVE_SOUND_LAST_VOLUME) = 0;
    *(u8 *)(instance + ACTIVE_SOUND_VOLUME_40) = ACTIVE_SOUND_VOLUME_MAX;
    *(u8 *)(instance + ACTIVE_SOUND_VOLUME_41) = ACTIVE_SOUND_VOLUME_MAX;
    func_02116708(instance + ACTIVE_SOUND_VOLUME_RAMP);
    func_02116720((s32 *)(instance + ACTIVE_SOUND_VOLUME_RAMP), ACTIVE_SOUND_VOLUME_MAX_FIXED, 1);
}

/* Insert a sound into its owner's list in ascending priority order. */
void func_021141a8(void *ownerList, u8 *sound) {
    void *existingSound = func_02116958(ownerList, NULL);
    while (existingSound != NULL) {
        if (sound[ACTIVE_SOUND_PRIORITY] < ((u8 *)existingSound)[ACTIVE_SOUND_PRIORITY]) {
            break;
        }
        existingSound = func_02116958(ownerList, existingSound);
    }
    func_02116894(ownerList, existingSound, sound);
    *(u32 *)(sound + ACTIVE_SOUND_OWNER_LIST) = (u32)ownerList;
}

extern void func_02115368(void *);
void func_021141f8(u8 *sound) {
    /* Insert a sound into the active list in ascending priority order. */
    void *existingSound = func_02116958(data_0216bfd8, NULL);
    while (existingSound != NULL) {
        if (sound[ACTIVE_SOUND_PRIORITY] < ((u8 *)existingSound)[ACTIVE_SOUND_PRIORITY]) {
            break;
        }
        existingSound = func_02116958(data_0216bfd8, existingSound);
    }
    func_02116894(data_0216bfd8, existingSound, sound);
}

extern void func_02009528(u8, s32);
extern void func_020094c0(u8);
extern void *func_02114284(s32);
extern void func_021141a8(void *, u8 *);
/* Stop the sound channel, silencing a fading sound first, then recycle its instance. */
void func_0211424c(u8 *instance) {
    if (instance[ACTIVE_SOUND_STATE] == ACTIVE_SOUND_FADING_OUT) {
        func_02009528(instance[ACTIVE_SOUND_CHANNEL], -0x2d3);
    }
    func_020094c0(instance[ACTIVE_SOUND_CHANNEL]);
    func_021142f0(instance);
}

/* Acquire a free player, or reclaim the lowest-priority player when priority permits. */
void *func_02114284(s32 priority) {
    void *player = func_02116958(data_0216bfcc, NULL);
    if (player == NULL) {
        player = func_02116958(data_0216bfd8, NULL);
        if (priority < *(u8 *)((u8 *)player + 0x3d)) {
            return NULL;
        }
        func_0211424c(player);
    }
    linked_list_remove(data_0216bfcc, player);
    *(u8 *)((u8 *)player + 0x3d) = (u8)priority;
    func_021141f8(player);
    return player;
}

/* Detach a sound instance, return its resource, and recycle it into the free pool. */
void func_021142f0(u8 *instance) {
    u8 *ownerList;
    if (*(void **)instance != NULL) {
        **(void ***)instance = NULL;
        *(u32 *)instance = 0;
    }
    ownerList = *(u8 **)(instance + ACTIVE_SOUND_OWNER_LIST);
    linked_list_remove(ownerList, instance);
    *(u32 *)(instance + ACTIVE_SOUND_OWNER_LIST) = 0;
    if (*(void **)(instance + ACTIVE_SOUND_RESOURCE) != NULL) {
        func_021167f0(ownerList + ACTIVE_SOUND_RESOURCE_FREE_LIST, *(void **)(instance + ACTIVE_SOUND_RESOURCE));
        *(u32 *)((u8 *)*(void **)(instance + ACTIVE_SOUND_RESOURCE) + ACTIVE_SOUND_RESOURCE_OWNER) = 0;
        *(u32 *)(instance + ACTIVE_SOUND_RESOURCE) = 0;
    }
    linked_list_remove(data_0216bfd8, instance);
    func_021167f0(data_0216bfcc, instance);
    instance[ACTIVE_SOUND_STATE] = 0;
}

/* Destroy a category child heap and detach it from its sound owner or free list. */
void func_02114370(u8 *node) {
    void *childHeap = *(void **)(node + SCOPED_CHILD_HEAP_HANDLE);
    if (childHeap == NULL) {
        return;
    }
    func_02115368(childHeap);
    {
        u8 *owner = *(u8 **)(node + SCOPED_CHILD_HEAP_OWNER);
        if (owner != NULL) {
            *(u32 *)(owner + ACTIVE_SOUND_RESOURCE) = 0;
            return;
        }
    }
    linked_list_remove(data_0216c424 + *(u32 *)(node + SCOPED_CHILD_HEAP_CATEGORY) * SCOPED_HEAP_CATEGORY_BYTES + SCOPED_HEAP_CHILD_LIST, node);
}

