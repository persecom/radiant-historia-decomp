/* 25 functions from 0x020A28E0 to 0x020A3814 (main), found by ds-decomp. */
#include "common.h"
#include "time_move_event.h"
#include "item_icon.h"
typedef struct {u32 words[156];} Table_020a3244;
extern const Table_020a3244 data_021430e0;
extern u8 data_0214e304[],data_0214f1f0[],data_0214fd14[],data_0214fcf8[],data_0214fcdc[],data_0214fcc0[],data_0214fca4[],data_0214fd30[],data_0214fd4c[],data_0214fd68[],data_0214fd84[],data_02149d64[],data_02149e18[],data_0214d508[],data_02149da0[],data_02149dc8[],data_0214eb24[],data_0214d738[],data_0214dff8[],data_0214da1c[],data_0214e624[],data_0214dd00[],data_0214d3e0[],data_0214d430[],data_0214d490[],data_02149df0[],data_02149d78[],data_0214fda0[],data_0214fdb8[],data_0214fdd0[],data_0214fde8[],data_0214fe00[];
extern u8 data_02148b08[], data_02148b1c[], data_02148b28[], data_02148b34[];
extern void *func_02092a40(void *, int);
extern u32 *func_02107390(void);
extern int func_02107594(void *, void *, void *, void *);
extern void func_021073d0(void *);
extern void func_0211b96c(u32, u32, u32, u32, u32, u32, u32, u32);
extern u8 data_02148ac8[];
extern u8 data_02148ae4[];
extern u8 data_02148aec[];
extern s32 func_02092ab0(void *, u16);
extern s32 func_02092994(void *, s32);
extern s32 func_020bdba0(u16);
extern void func_02005e80(void *, void *, ...);

typedef struct {
    u32 data[0x294 / 4];
} UnkStruct_02142e34;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u32 unk10;
    u32 unk14;
    u32 unk18;
} UnkStruct_020a3128;

extern u32 data_02155c3c;
extern u32 data_02160128;
extern u32 data_021600b0[2];
extern u8 data_02148ee0[];
extern u8 data_02149174[];
extern u8 data_02149188[];
extern void *func_021092d8(void *);
extern s32 func_020f685c(void *, s32);
extern s32 func_02109444(void *);
extern void func_021093b0(void *);
extern const UnkStruct_02142e34 data_02142e34;
extern s32 func_020a2f34(void);
extern s32 func_020a2fe4(void);
extern void *func_020a36ac(void *, s32);
extern void *func_020a3814(void *, s32, void *);
extern void func_021167ac(void *, u32);
extern void *func_0210c594(u32, u32);
extern void func_021167f0(void *, void *);
extern void linked_list_remove(void *, void *);
extern void func_0210c5dc(void *);
extern u16 func_020a30d4(u16);
extern void func_020a2eb4(void);
extern void func_020a2ee4(void);
extern void func_0203be4c(void *);
extern void func_020a3128(u16);
/* Load field-event metadata from _feelist.csv and mark completed events. */
void func_020a28e0(void) {
u8 csvPath[32],eventName[32];
u8 *timeMoveState=(u8 *)data_021600b0[0];
u8 *fieldEvent;
void *csv;
s32 completionFlag=0;
func_02005e80(csvPath,data_02148ac8);
fieldEvent=*(u8 **)(timeMoveState+TIME_MOVE_FIELD_EVENT_LIST);
while(fieldEvent){
csv=func_021092d8(csvPath);
if(func_02092ab0(csv,*(u16 *)fieldEvent)!=-1){
*(u16 *)(fieldEvent+2)=func_02092994(csv,0);
*(u16 *)(fieldEvent+6)=func_02092994(csv,0);
*(u16 *)(fieldEvent+8)=func_02092994(csv,0);
func_02005e80(eventName,data_02148ae4,*(u16 *)fieldEvent);
if(*(u16 *)fieldEvent!=32) completionFlag=*(u16 *)fieldEvent+TIME_MOVE_FIELD_EVENT_FLAG_BASE;
if(func_020bdba0((u16)completionFlag)==1) fieldEvent[TIME_MOVE_FIELD_EVENT_FLAGS]|=1;
}
if(csv) func_021093b0(csv);
fieldEvent=*(u8 **)(fieldEvent+TIME_MOVE_FIELD_EVENT_NEXT);
}
}

/* Allocate a zeroed time-move event entry and initialize its ID and completion flags. */
void func_020a29dc(u16 eventId) {
    void *event = func_0210c594(TIME_MOVE_EVENT_BYTES, data_02155c3c);
    *(u16 *)event = eventId;
    *(u8 *)((u8 *)event + TIME_MOVE_EVENT_FLAGS) = 0;
}

/* Allocate time-move event entries with IDs 1 through 61 and append them to the event list. */
void func_020a2a08(void) {
    u16 eventIndex;
    u8 *timeMoveState = (u8 *)data_021600b0[0];
    for (eventIndex = 0; eventIndex < TIME_MOVE_EVENT_COUNT; eventIndex++) {
        func_021167f0(timeMoveState + TIME_MOVE_EVENT_LIST, ((void *(*)(u16))func_020a29dc)((u16)(eventIndex + 1)));
    }
}

/* Unlink and free every time-move event entry. */
void func_020a2a50(void) {
    u8 *timeMoveState = (u8 *)data_021600b0[0];
    void *event;
    while ((event = *(void **)(timeMoveState + TIME_MOVE_EVENT_LIST)) != NULL) {
        linked_list_remove(timeMoveState + TIME_MOVE_EVENT_LIST, event);
        if (event != NULL) func_0210c5dc(event);
    }
}

void func_020a2a98(void) {
/* Load time-move event parameters and merge their two saved completion flags. */
u8 path[32];
u8 *timeMove=(u8 *)data_021600b0[0];
u8 *event;
void *file;
u32 eventId;
func_02005e80(path,data_02148aec);
event=*(u8 **)(timeMove+TIME_MOVE_EVENT_LIST);
while(event){
file=func_021092d8(path);
if(func_02092ab0(file,*(u16 *)event)!=-1){
*(u16 *)(event+2)=func_02092994(file,0);
*(u16 *)(event+4)=func_02092994(file,0);
*(u16 *)(event+6)=func_02092994(file,0);
*(u16 *)(event+8)=func_02092994(file,0);
*(u16 *)(event+10)=func_02092994(file,0);
*(u16 *)(event+14)=func_02092994(file,0);
*(u16 *)(event+16)=func_02092994(file,0);
*(u16 *)(event+18)=func_02092994(file,0);
*(u16 *)(event+20)=func_02092994(file,0);
eventId=*(u16 *)event;
if(func_020bdba0((u16)((eventId>=65 && eventId<=75)?eventId+0x480:eventId+0x11f))==1) event[TIME_MOVE_EVENT_FLAGS]|=1;
eventId=*(u16 *)event;
if(func_020bdba0((u16)((eventId>=65 && eventId<=75)?eventId+0x4e0:eventId+0x15f))==1) event[TIME_MOVE_EVENT_FLAGS]|=2;
}
if(file) func_021093b0(file);
event=*(u8 **)(event+TIME_MOVE_EVENT_NEXT);
}
}

void func_020a2c20(void) {
    u16 *p = (u16 *)0x05000000;
    *p = 0;
    *(p + 0x200) = 0;
}

void func_020a2c38(u16 color, u32 engine) {
    /* Set the selected 2D engine's backdrop palette color. */
    if (engine == BACKDROP_ENGINE_MAIN) {
        *(u16 *)BACKDROP_PALETTE_MAIN = color;
        return;
    }
    if (engine == BACKDROP_ENGINE_SUB) {
        *(u16 *)BACKDROP_PALETTE_SUB = color;
    }
}

int func_020a2c5c(u32 backgroundId, u32 characterBase, u32 screenBase, int resourceId, u16 loadFlags) {
    /* Load a background's CSV-selected screen, character, and palette resources into VRAM. */
    u8 csvPath[32], screenPath[64], characterPath[64], palettePath[64];
    void *csv;
    u32 *resources;
    func_02005e80(csvPath, data_02148b08);
    csv = func_021092d8(csvPath);
    if (func_02092ab0(csv, (u16)resourceId) == -1) {
        if (csv) {
            func_021093b0(csv);
            csv = NULL;
        }
    } else {
        if (loadFlags & BACKGROUND_LOAD_SCREEN) func_02005e80(screenPath, data_02148b1c, func_02092a40(csv, 0));
        if (loadFlags & BACKGROUND_LOAD_CHARACTER) func_02005e80(characterPath, data_02148b28, func_02092a40(csv, 0));
        if (loadFlags & BACKGROUND_LOAD_PALETTE) func_02005e80(palettePath, data_02148b34, func_02092a40(csv, 0));
    }
    resources = func_02107390();
    if (func_02107594(resources, screenPath, characterPath, palettePath) == 0) {
        func_021073d0(resources);
        if (csv) func_021093b0(csv);
        return 0;
    }
    func_0211b96c(backgroundId, resources[BACKGROUND_RESOURCE_SCREEN], resources[BACKGROUND_RESOURCE_CHARACTER],
        resources[BACKGROUND_RESOURCE_PALETTE], resources[BACKGROUND_RESOURCE_CHARACTER_INFO],
        resources[BACKGROUND_RESOURCE_PALETTE_INFO], characterBase, screenBase);
    func_021073d0(resources);
    if (csv) func_021093b0(csv);
    return 1;
}

/* Allocate the item icon state and initialize its item-range list. */
s32 func_020a2dd0(void) {
    u32 *stateSlot = &data_02160128;
    void *iconState;
    if (*stateSlot != 0) {
        return 1;
    }
    iconState = func_0210c594(ITEM_ICON_STATE_BYTES, data_02155c3c);
    *stateSlot = (u32)iconState;
    if (iconState == NULL) {
        return 2;
    }
    func_021167ac((u8 *)iconState + ITEM_ICON_RANGE_LIST, ITEM_ICON_RANGE_LINK_OFFSET);
    return 0;
}

/* Release the item icon textures, item ranges, and state allocation. */
void func_020a2e24(void) {
    u32 *stateSlot = &data_02160128;
    if (*stateSlot == 0) {
        return;
    }
    func_020a2eb4();
    func_020a2ee4();
    if (*stateSlot != 0) {
        func_0210c5dc((void *)*stateSlot);
    }
    data_02160128 = 0;
}

s32 func_020a2e64(void) {
    /* Load item icon textures and ID ranges, returning nonzero on failure. */
    if (func_020a2f34() == 0) {
        if (func_020a2fe4() == 0) {
            return 0;
        }
    }
    return 1;
}

extern s32 func_020a2fa0(void);
s32 func_020a2e8c(void) {
    /* Reload packed item icon textures and icon ranges; return 1 on failure. */
    if (func_020a2fa0() == 0) {
        if (func_020a2fe4() == 0) {
            return 0;
        }
    }
    return 1;
}

/* Free the item icon texture bundle and clear its pointer in the icon state. */
void func_020a2eb4(void) {
    void **iconTextures = (void **)data_02160128;
    if (iconTextures != NULL && *iconTextures != NULL) {
        func_0203be4c(*iconTextures);
        *iconTextures = NULL;
    }
}

/* Unlink and free every item-to-icon range in the current icon state. */
void func_020a2ee4(void) {
    u8 *iconState = (u8 *)data_02160128;
    if (iconState != NULL) {
        ItemIconRange *range = *(ItemIconRange **)(iconState + ITEM_ICON_RANGE_LIST);
        while (range != NULL) {
            ItemIconRange *next = range->next;
            linked_list_remove(iconState + ITEM_ICON_RANGE_LIST, range);
            if (range != NULL) {
                func_0210c5dc(range);
            }
            range = next;
        }
    }
}

/* Replace the item icon textures with the built-in set of 33 texture descriptors. */
s32 func_020a2f34(void) {
    UnkStruct_02142e34 textureDescriptors;
    void **iconTextures = (void **)data_02160128;
    if (iconTextures == NULL) {
        return 1;
    }
    func_020a2eb4();
    textureDescriptors = data_02142e34;
    *iconTextures = func_020a36ac(&textureDescriptors, 0x21);
    return 0;
}

/* Replace the icon texture set with the 33 textures from the packed icon archive. */
s32 func_020a2fa0(void) {
    void **iconTextures = (void **)data_02160128;
    if (iconTextures == NULL) {
        return 1;
    }
    func_020a2eb4();
    *iconTextures = func_020a3814(data_02148ee0, ITEM_ICON_PACK_TEXTURE_COUNT, data_02149174);
    return 0;
}

s32 func_020a2fe4(void) {
    /* Load inclusive item-ID ranges and their shared icons from _ItemIcon.csv. */
    void *csv;
    func_020a2ee4();
    csv = func_021092d8(data_02149188);
    if (csv) {
        do {
            u16 firstItemId = func_020f685c(csv, 0);
            u16 lastItemId = func_020f685c(csv, 0);
            u16 iconId = func_020f685c(csv, 0);
            if (firstItemId != 0 && lastItemId != 0) {
                ItemIconRange *range = func_0210c594(sizeof(ItemIconRange), data_02155c3c);
                range->firstItemId = firstItemId;
                range->lastItemId = lastItemId;
                range->iconId = iconId;
                func_021167f0((u8 *)data_02160128 + ITEM_ICON_RANGE_LIST, range);
            }
        } while (func_02109444(csv));
        if (csv) func_021093b0(csv);
        return 0;
    }
    if (csv) func_021093b0(csv);
    return 1;
}

void func_020a30c4(u16 arg0) {
    func_020a3128(func_020a30d4(arg0));
}

/* Find the icon for an inclusive item-ID range, using icon 1 before initialization. */
u16 func_020a30d4(u16 itemId) {
    u8 *iconState = (u8 *)data_02160128;
    ItemIconRange *range;
    if (iconState == NULL) {
        return 1;
    }
    range = *(ItemIconRange **)(iconState + ITEM_ICON_RANGE_LIST);
    while (range != NULL) {
        if (itemId >= range->firstItemId && itemId <= range->lastItemId) {
            return range->iconId;
        }
        range = range->next;
    }
    return 0;
}

#pragma push
#pragma optimization_level 2
