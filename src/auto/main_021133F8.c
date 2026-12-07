/* 51 functions from 0x021133F8 to 0x021143C0 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    s32 a[5];
} UnkStruct20;

typedef struct {
    u8 pad[0x1c];
    s32 field_1c;
} Unk_02114068;

typedef ItemCategoryIdRanges UnkStruct20_u16;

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
    u32 unk_0c; /* Initialization latch. */
    u32 unk_10; /* Pre-sleep sound callback. */
    u32 unk_14; /* Pre-sleep callback argument. */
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
void func_021133f8(void) {
 /* Load accessory CSV rows into the accessory record list. */
 void *csv=func_021092d8(data_02155d98);
 if(csv!=NULL) {
 do {
 u8 *record=func_0210c594(0x2c,data_02155c3c);
 *(u16 *)record=func_020f685c(csv,0);
 *(s32 *)(record+4)=func_020f685c(csv,0);
 *(u16 *)(record+8)|=(u16)(func_020f685c(csv,0)!=0?1:0);
 *(s32 *)(record+12)=func_020f685c(csv,0);
 func_021093f0(csv); func_021093f0(csv);
*(u16 *)(record+18)=func_020f685c(csv,0);
*(u16 *)(record+20)=func_020f685c(csv,0);
*(u16 *)(record+22)=func_020f685c(csv,0);
*(u16 *)(record+24)=func_020f685c(csv,0);
*(u16 *)(record+26)=func_020f685c(csv,0);
*(u16 *)(record+28)=func_020f685c(csv,0);
*(u16 *)(record+30)=func_020f685c(csv,0);
*(u16 *)(record+32)=func_020f685c(csv,0);
func_021167f0(data_0216bf88+36,record);
 }while(func_02109444(csv)!=0);
 }
 if(csv!=NULL) func_021093b0(csv);
}

/* Load the valuables CSV into the valuables record list. */
void func_0211355c(void) {
    void *csv = func_021092d8(data_02155dac);
    if (csv != NULL) {
        do {
            u8 *record = func_0210c594(LIST_ITEM_RECORD_SIZE, data_02155c3c);
            *(u16 *)(record + LIST_ITEM_ID) = func_020f685c(csv, 0);
            *(s32 *)(record + LIST_ITEM_FIELD_04) = func_020f685c(csv, 0);
            *(u16 *)(record + LIST_ITEM_FLAGS) |= (u16)(func_020f685c(csv, 0) != 0 ? LIST_ITEM_FLAG_COLUMN_BOOLEAN : 0);
            func_021167f0(data_0216bf88 + LIST_ITEM_VALUABLES_LIST, record);
        } while (func_02109444(csv) != 0);
    }
    if (csv != NULL) {
        func_021093b0(csv);
    }
}

s32 func_0211361c(s32 *arg0) {
    return arg0[1];
}

u32 func_02113624(u32 *arg0) {
    return arg0[1] >> 1;
}

void func_02113630(s32 *messageArchives, s32 *detailMessageArchives) {
    /* Load both sets of five inventory message archives. */
    UnkStruct20 archiveNames = data_02155d30;
    UnkStruct20 detailArchiveNames = data_02155d44;
    s32 category;
    for (category = 0; category < 5; category++) {
        messageArchives[category] = func_020a94b8(archiveNames.a[category]);
        detailMessageArchives[category] = func_020a94b8(detailArchiveNames.a[category]);
    }
}

extern s32 func_02110b38(u16);
extern s32 func_021136e4(s32);
#pragma optimization_level 0
/* Count the item's inventory category, discard the count, and return zero. */
s32 func_021136b0(u16 itemId, ...) {
    s32 category;
    s32 result = 0;
    s32 ownedCount;
    category = func_02110b38(itemId);
    ownedCount = func_021136e4(category);
    return result;
}

extern void func_0211379c(s32, u16 *, u16 *);
extern s32 func_02022068(u16);
#pragma optimization_level 0
s32 func_021136e4(s32 category) {
    /* Count owned quantities in equipment groups, or distinct owned IDs in other groups. */
    u16 total = 0;
    u16 itemId;
    s32 quantity = 0;
    u16 firstItemId;
    u16 endItemId;

    func_0211379c(category, &firstItemId, &endItemId);
    for (itemId = firstItemId; itemId < endItemId; itemId++) {
        quantity = func_02022068(itemId);
        if (quantity != 0) {
            if ((category == INVENTORY_MENU_IDS_301_424 ? 1 : (category == INVENTORY_MENU_IDS_520_619 ? 1 : (category == INVENTORY_MENU_IDS_701_797 ? 1 : 0))) != 0) {
                total += quantity;
            } else {
                total++;
            }
        }
    }
    return total;
}

#pragma optimization_level 0
/* Return the inclusive first and exclusive end item IDs for an inventory category. */
void func_0211379c(s32 category, u16 *firstItemId, u16 *endItemId) {
    ItemCategoryIdRanges categoryRanges = data_02144d20;
    if ((u32)category < INVENTORY_CATEGORY_COUNT) {
        *firstItemId = categoryRanges.a[category][ITEM_RANGE_FIRST];
        *endItemId = categoryRanges.a[category][ITEM_RANGE_END];
    }
}
#pragma optimization_level 4

#pragma optimization_level 4

#pragma optimization_level 4

s32 func_02113824(void) {
    func_02112f88();
    return 0;
}

extern u32 data_0216bf8c[4];
u32 func_02113834(void) {
    return data_0216bf8c[0];
}

/* Initialize sound once, register sleep/wake callbacks, and reset playback pools. */
void func_02113844(void) {
    if (data_0216bf90.unk_0c != 0) {
        return;
    }
    data_0216bf90.unk_0c = 1;
    func_02009834();
    data_0216bf90.unk_10 = (u32)func_02113948;
    data_0216bf90.unk_14 = 0;
    data_0216bf90.unk_20 = (u32)func_02113980;
    data_0216bf90.unk_24 = 0;
    func_0200f0a4((u32)data_0216bfa0);
    func_0200f0c4((u32)data_0216bfb0);
    func_02113a80();
    func_02114aa4();
    func_02113da8();
    data_0216bf90.unk_00 = -1;
    data_0216bf90.unk_04 = 1;
}

/* Reclaim completed sound commands, update sound fades and streams, then flush pending commands. */
void func_021138c0(void) {
    while (func_02009964(0) != 0) {
    }
    func_02113e5c();
    func_02114ac4();
    func_02116350();
    func_02009b24(0);
}

/* Stop sequence players, streams and capture, then wait for the sound shutdown commands. */
void func_021138f0(void) {
    s32 commandTag;
    func_02113bcc(0);
    func_0211630c(0);
    func_02114b44();
    func_020097d0(0);
    func_020095a8(0xffff, 0xffff, 0xffff, 0);
    commandTag = func_02009d2c();
    func_02009b24(SOUND_COMMAND_BLOCK);
    func_02009cc0(commandTag);
}

/* Stop sound capture, flush the timer command, and wait for its completion. */
void func_02113948(void) {
    s32 commandTag;
    func_02114c28();
    func_020095a8(0, 0, 0, 0);
    commandTag = func_02009d2c();
    func_02009b24(1);
    func_02009cc0(commandTag);
}

void func_02113980(void) {
    func_02114c80();
}

s32 func_0211398c(u32 channelMask) {
    /* Lock sound channels unless any requested channel is already locked. */
    if (channelMask == 0) {
        return 1;
    }
    if (channelMask & data_0216bfc0[2]) {
        return 0;
    }
    func_0200964c(channelMask, 0);
    data_0216bfc0[2] |= channelMask;
    return 1;
}

/* Unlock the requested sound channels and clear their local reservation bits. */
void func_021139d0(u32 channelMask) {
    if (channelMask == 0) {
        return;
    }
    func_0200966c(channelMask, 0);
    data_0216bfc0[2] &= ~channelMask;
}

void func_02113a00(u32 arg0) {
    data_0216bfc0[0] &= ~arg0;
}

s32 func_02113a1c(void) {
    /* Reserve the first free sound alarm, or return -1 when all eight are in use. */
    u32 alarmMask = 1;
    s32 alarmIndex;
    for (alarmIndex = 0; alarmIndex < 8; alarmIndex++) {
        if ((data_0216bfc0[1] & alarmMask) == 0) {
            data_0216bfc0[1] |= alarmMask;
            return alarmIndex;
        }
        alarmMask <<= 1;
    }
    return -1;
}

void func_02113a60(s32 alarmIndex) {
    /* Release a reserved sound alarm by clearing its allocation bit. */
    data_0216bfc0[SOUND_RESOURCE_ALARM_MASK_WORD] &= ~(1 << alarmIndex);
}

void func_02113a80(void) {
    data_0216bfc0[2] = 0;
    data_0216bfc0[0] = 0;
    data_0216bfc0[1] = 0;
}

/* Set the maximum simultaneous sequences for the selected sound player. */
void func_02113a9c(s32 playerIndex, u32 playbackLimit) {
    *(u32 *)(data_0216c43c + playerIndex * SOUND_PLAYER_STATE_BYTES) = (u16)playbackLimit;
}

void func_02113abc(s32 arg0, u32 arg1) {
    *(u32 *)(data_0216c440 + arg0 * 0x24) = arg1;
}

/* Allocate a child heap and append its tracking node to the category's heap list. */
s32 func_02113ad4(s32 category, u32 parentHeap, s32 heapSize) {
    u8 *node = func_0211543c(parentHeap, heapSize + SCOPED_CHILD_HEAP_STORAGE, func_02114370, 0, 0);
    u32 childHeap;
    if (node == NULL) {
        return 0;
    }
    *(u32 *)(node + SCOPED_CHILD_HEAP_OWNER) = 0;
    *(s32 *)(node + SCOPED_CHILD_HEAP_CATEGORY) = category;
    *(u32 *)(node + SCOPED_CHILD_HEAP_HANDLE) = 0;
    childHeap = func_021152f4(node + SCOPED_CHILD_HEAP_STORAGE, heapSize);
    if (childHeap == 0) {
        return 0;
    }
    *(u32 *)(node + SCOPED_CHILD_HEAP_HANDLE) = childHeap;
    func_021167f0(data_0216c424 + category * SCOPED_HEAP_CATEGORY_BYTES + SCOPED_HEAP_CHILD_LIST, node);
    return 1;
}

void func_02113b58(void **arg0, s32 arg1) {
    func_021140b8(*arg0, arg1);
}

/* Stop active sounds carrying the requested pair of owner tags, optionally fading out. */
void func_02113b68(u32 ownerTag, u32 instanceTag, s32 fadeFrames) {
    s32 slotIndex;
    for (slotIndex = 0; slotIndex < 16; slotIndex++) {
        u8 *soundInstance = data_0216bfe4 + slotIndex * 0x44;
        if (soundInstance[ACTIVE_SOUND_STATE] != 0) {
            if (*(u16 *)(soundInstance + 0x34) == 2 && *(u16 *)(soundInstance + 0x38) == ownerTag && *(u16 *)(soundInstance + 0x3a) == instanceTag) {
                func_021140b8(soundInstance, fadeFrames);
            }
        }
    }
}

void func_02113bcc(s32 fadeTicks) {
    /* Stop every occupied sound slot, fading its volume when a duration is supplied. */
    s32 slotIndex;
    for (slotIndex = 0; slotIndex < ACTIVE_SOUND_SLOT_COUNT; slotIndex++) {
        UnkEntry_0216bfe4 *sound = (UnkEntry_0216bfe4 *)&data_0216bfe4[slotIndex * ACTIVE_SOUND_SLOT_BYTES];
        if (sound->flag_2c != 0) {
            func_021140b8(sound, fadeTicks);
        }
    }
}

void func_02113c0c(u32 *arg0) {
    *arg0 = 0;
}

void func_02113c18(void **arg0) {
    if (*(void *volatile *)arg0 != NULL) {
        **(void ***)arg0 = NULL;
        *arg0 = NULL;
    }
}

s32 func_02113c34(u32 ownerTag) {
    /* Count active sounds using paired tags that belong to the requested owner. */
    s32 count = 0;
    void *soundInstance = NULL;
    while ((soundInstance = func_02116958(data_0216bfd8, soundInstance)) != NULL) {
        if (*(u16 *)((u8 *)soundInstance + ACTIVE_SOUND_TAG_MODE) == ACTIVE_SOUND_TAG_PAIR && *(u16 *)((u8 *)soundInstance + ACTIVE_SOUND_OWNER_TAG) == ownerTag) {
            count++;
        }
    }
    return count;
}

s32 func_02113c88(u32 ownerTag, u32 instanceTag) {
    /* Count active sounds carrying both requested owner tags. */
    s32 count = 0;
    void *soundInstance = NULL;
    while ((soundInstance = func_02116958(data_0216bfd8, soundInstance)) != NULL) {
        if (*(u16 *)((u8 *)soundInstance + ACTIVE_SOUND_TAG_MODE) == ACTIVE_SOUND_TAG_PAIR && *(u16 *)((u8 *)soundInstance + ACTIVE_SOUND_OWNER_TAG) == ownerTag && *(u16 *)((u8 *)soundInstance + ACTIVE_SOUND_INSTANCE_TAG) == instanceTag) {
            count++;
        }
    }
    return count;
}

void func_02113ce8(u8 * volatile *arg0, u8 arg1) {
    if (*arg0 != NULL) {
        (*arg0)[0x41] = arg1;
    }
}

void func_02113cfc(u8 * volatile *arg0, u8 arg1) {
    if (*arg0 != NULL) {
        (*arg0)[0x40] = arg1;
    }
}

/* Ramp an occupied sound handle's volume unless it is already fading out. */
void func_02113d10(void *handle, u32 targetVolume, s32 fadeFrames) {
    u8 *soundInstance;
    if (*(void * volatile *)handle == NULL) {
        return;
    }
    soundInstance = *(u8 **)handle;
    if (soundInstance[ACTIVE_SOUND_STATE] == ACTIVE_SOUND_FADING_OUT) {
        return;
    }
    func_02116720((s32 *)(soundInstance + ACTIVE_SOUND_VOLUME_RAMP), targetVolume << 8, fadeFrames);
}

/* Forward the channel-priority command for an occupied sound handle. */
unsigned long long func_02113d3c(void *handle)
{
    if ((*(void * volatile *)handle) == NULL)
    {
        return;
    }
    func_02009540(*(u8 *)((u8 *)(*(void * volatile *)handle) + ACTIVE_SOUND_CHANNEL));
}

void func_02113d5c(void *handle, u16 ownerTag) {
    /* Assign a single owner tag to an occupied sound handle. */
    if (*(void * volatile *)handle != NULL) {
        *(u16 *)((u8 *)*(void * volatile *)handle + ACTIVE_SOUND_TAG_MODE) = ACTIVE_SOUND_TAG_SINGLE;
        *(u16 *)((u8 *)*(void * volatile *)handle + ACTIVE_SOUND_OWNER_TAG) = ownerTag;
    }
}

/* Assign an owner/instance tag pair to an occupied sound handle. */
void func_02113d7c(void *handle, u16 ownerTag, u16 instanceTag) {
    if (*(void * volatile *)handle == NULL) {
        return;
    }
    *(u16 *)((u8 *)*(void * volatile *)handle + ACTIVE_SOUND_TAG_MODE) = ACTIVE_SOUND_TAG_PAIR;
    *(u16 *)((u8 *)*(void * volatile *)handle + ACTIVE_SOUND_OWNER_TAG) = ownerTag;
    *(u16 *)((u8 *)*(void * volatile *)handle + ACTIVE_SOUND_INSTANCE_TAG) = instanceTag;
}

extern void func_021167ac(void *, s32);
extern u8 data_0216bfcc[];
extern void func_020094e0(u8);
extern void func_02009558(u8, s32);
/* Initialize the active/free entry lists and all per-channel list state. */
void func_02113da8(void) {
    s32 slotIndex;
    func_021167ac(data_0216bfd8, 0x14);
    func_021167ac(data_0216bfcc, 0x14);
    for (slotIndex = 0; slotIndex < 0x10; slotIndex++) {
        u8 *poolEntry = data_0216bfe4 + slotIndex * 0x44;
        poolEntry[0x2c] = 0;
        poolEntry[0x3c] = slotIndex;
        func_021167f0(data_0216bfcc, poolEntry);
    }
    for (slotIndex = 0; slotIndex < 0x20; slotIndex++) {
        u8 *channelState = data_0216c424 + slotIndex * 0x24;
        func_021167ac(channelState, 0xc);
        func_021167ac(channelState + 0xc, 0);
        channelState[0x20] = 0x7f;
        *(s32 *)(channelState + 0x18) = 1;
        *(s32 *)(channelState + 0x1c) = 0;
    }
}

void func_02113e5c(void) {
/* Advance sound volume ramps, submit volume changes, and retire finished instances. */
 u32 activeChannels=func_0200a040();
 u8 *instance=func_02116958(data_0216bfd8,0);
 while(instance) {
 u8 *nextInstance=func_02116958(data_0216bfd8,instance);
 if(!instance[ACTIVE_SOUND_COMMAND_DONE]) {if(func_02009d58(*(s32 *)(instance+ACTIVE_SOUND_COMMAND_TAG))) instance[ACTIVE_SOUND_COMMAND_DONE]=1;}
 if(instance[ACTIVE_SOUND_COMMAND_DONE] && !(activeChannels & (1<<instance[ACTIVE_SOUND_CHANNEL]))) func_021142f0(instance);
 else {
 s32 volume41,volume40,groupVolume,volumeDb,fadeVolume;
 func_0211677c(instance+ACTIVE_SOUND_VOLUME_RAMP);
 volume41=data_0213e51c[instance[ACTIVE_SOUND_VOLUME_41]];
 volume40=data_0213e51c[instance[ACTIVE_SOUND_VOLUME_40]];
 groupVolume=data_0213e51c[(*(u8 **)(instance+4))[0x20]];
 fadeVolume=func_02116748(instance+ACTIVE_SOUND_VOLUME_RAMP);
 volumeDb=data_0213e51c[fadeVolume>>8];
 volumeDb += groupVolume+(volume40+volume41);
 if(volumeDb < -32768) volumeDb=-32768; else if(volumeDb>32767) volumeDb=32767;
 if(volumeDb!=*(s16 *)(instance+ACTIVE_SOUND_LAST_VOLUME)) {func_02009528(instance[ACTIVE_SOUND_CHANNEL],volumeDb); *(s16 *)(instance+ACTIVE_SOUND_LAST_VOLUME)=volumeDb;}
 if(instance[ACTIVE_SOUND_STATE]==2 && func_02116794(instance+ACTIVE_SOUND_VOLUME_RAMP)) func_0211424c(instance);
 if(instance[ACTIVE_SOUND_PENDING_COMMAND]) {func_02009508(instance[ACTIVE_SOUND_CHANNEL]);instance[ACTIVE_SOUND_PENDING_COMMAND]=0;}
 }
 instance=nextInstance;
 }
}

/* Allocate playback for a player, evicting its lowest-priority entry when full. */
void *func_02113fc0(void **handle, s32 playerIndex, s32 priority) {
    u8 *player = data_0216c424 + playerIndex * SOUND_PLAYER_STATE_BYTES;
    void *playback;
    if (*handle != NULL) {
        func_02113c18(handle);
    }
    if (*(u16 *)(player + SOUND_PLAYER_PLAYBACK_COUNT) >= *(u32 *)(player + SOUND_PLAYER_PLAYBACK_LIMIT)) {
        u8 *lowestPriority = func_02116958(player, NULL);
        if (lowestPriority == NULL) {
            return NULL;
        }
        if (priority < lowestPriority[SOUND_PLAYBACK_PRIORITY]) {
            return NULL;
        }
        func_0211424c(lowestPriority);
    }
    playback = func_02114284(priority);
    if (playback == NULL) {
        return NULL;
    }
    func_021141a8(player, playback);
    *(void ***)playback = handle;
    *handle = playback;
    return playback;
}

extern void func_021142f0();
void func_0211405c(void) {
    func_021142f0();
}

extern void func_02114160(u8 *);
#pragma push
#pragma opt_propagation off
