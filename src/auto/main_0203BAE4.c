/* 23 functions from 0x0203BAE4 to 0x0203C998 (main), found by ds-decomp. */
#include "common.h"
#include "text_printer.h"
extern void func_020a2c20(void),func_0210f7b0(void),func_020f40a4(void),func_020dcad8(void),func_020d6d88(void);
extern void func_020eb180(s32,s32),func_020eaaa0(s32),func_020a31c8(s32);
extern void func_0210d9e4(void *),func_021167ac(void *,s32),func_021167f0(void *,void *);
extern s32 func_020bd490(s32,s32);
extern s32 data_02162830,data_02162834[3],data_0216281c,data_02162820[4];
extern u32 data_02162868[2], data_0216bf84;
extern u8 *data_02160204;
extern u16 data_021628f8, data_021626a8;
/* Quad halfwords: flags, texture x/y/width/height, position x/y/z, scale x/y. */
typedef struct { s16 unk[10]; } Unk20_0203c824;
extern const Unk20_0203c824 data_0213eedc;
extern void func_020a3bbc(s32);
extern void func_021098ac(void *);
extern u8 *data_02160a74;
extern u8 *data_02160a6c;
extern u8 *func_020e84c0(s32);
extern void func_020df3f4(void *,s32);
extern s32 func_020e8410(s32,s32,s32);
extern void func_020e25fc(s32,s32,s32);
extern void func_020e26f0(s32,s32,s32);
extern void func_020e86c0(s32);
extern void func_020e2be4(void *,s32,s32);
typedef struct { u32 kind : 8; u32 size : 24; } Unk_0203bfdc;
extern char data_021462b0[12];
extern char data_021462bc[8];
extern u8 *data_02160094;
typedef NitroCompressionHeader ResourceHeader;
extern char data_0214629c[12];
extern char data_021462a8[8];
extern void *func_02109b14(void *, void *);

extern void *data_02155c3c;
extern u8 *data_02162880;
typedef struct {
    u8 pad0[0x2c];
    u8 f2c;
    u8 f2d;
    u8 pad2[6];
    void **f34;
    void *f38;
    u16 f3c;
} Struct_0203c20c;
extern void *func_0210c594(u32, void *);
extern void func_0210c5dc(void *);
extern void func_0210db70(void *);
extern void func_020a9830(void *, void *, s32, s32, s32, s32);
extern void func_020a98ac(void *);
extern void func_020a98f4(void *);
extern void func_020a98a0(void *);
extern void *func_0210c518(u32, void *);
extern void func_02008e68(s32, void *, u32);
extern void func_02005e80(char *, const char *, ...);
extern void func_02108ffc(void);
extern void *func_0210e7f0(s32, s32);
extern s32 func_0210e848(void *, void *);
extern void func_021091b4(void);
extern char data_0214628c[8];
extern char data_02146294[8];
typedef struct {
    u32 f0;
    u8 pad[0x14];
    u32 f18;
    u32 f1c;
    u32 f20;
} Unk_0203c1f0;
void func_0203c1f0(u8 *, s32);
void func_0203bd68(u8 *, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_0203be60(u8 *, s32, s32);
void func_0203bc74(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, u8 arg6);
void func_0203c0f4(u8 *arg0);
void func_0203c20c(void);
extern s32 func_02064cb8(void *,s32);
extern void func_02094c74(void *,s32);
extern void func_0203305c(void *);
extern void func_0210d27c(s32);
/* Save the selected battle command and action, then advance past command selection. */
void func_0203bae4(void) {
    u8 *ui = data_02160a74;
    s32 selectedAction = 0;
    u8 *turnEntry = **(u8 ***)(ui + BATTLE_UI_CURRENT_TURN);
    u8 *actor = *(u8 **)turnEntry;
    if (*(s16 *)(ui + BATTLE_UI_SELECTED_COMMAND) == 4) {
        selectedAction = func_02064cb8(*(void **)(actor + 0x11c), 3);
        if (selectedAction) func_02094c74(turnEntry, 3);
    } else if (*(s16 *)(ui + BATTLE_UI_SELECTED_COMMAND) == 5) {
        selectedAction = func_02064cb8(*(void **)(actor + 0x11c), 4);
        if (selectedAction) func_02094c74(turnEntry, 4);
    }
    *(u16 *)(*(u8 **)(ui + BATTLE_UI_AUX_RECORDS + *(s16 *)(ui + BATTLE_UI_SELECTED_RECORD) * 4)) |= BATTLE_UI_RECORD_CONFIRMED;
    *(u16 *)(*(u8 **)(ui + BATTLE_UI_AUX_RECORDS + *(s16 *)(ui + BATTLE_UI_SELECTED_RECORD) * 4) + 2) = *(s16 *)(ui + BATTLE_UI_SELECTED_COMMAND);
    *(u16 *)(*(u8 **)(ui + BATTLE_UI_AUX_RECORDS + *(s16 *)(ui + BATTLE_UI_SELECTED_RECORD) * 4) + 4) = *(s16 *)(ui + BATTLE_UI_SELECTION_ROW);
    *(u16 *)(*(u8 **)(ui + BATTLE_UI_AUX_RECORDS + *(s16 *)(ui + BATTLE_UI_SELECTED_RECORD) * 4) + 6) = *(s16 *)(ui + BATTLE_UI_SELECTION_COLUMN);
    *(s32 *)(*(u8 **)(ui + BATTLE_UI_AUX_RECORDS + *(s16 *)(ui + BATTLE_UI_SELECTED_RECORD) * 4) + 8) = selectedAction;
    *(s32 *)(ui + BATTLE_UI_SELECTED_ACTION) = selectedAction;
    data_02160a74[0x1c2] &= 0xf7;
    *(u32 *)(data_02160a74 + BATTLE_UI_FLAGS) |= 0x800;
    func_020e25fc(8, 0, 0);
    *(u32 *)(ui + BATTLE_UI_FLAGS) &= ~0x2000;
    *(u32 *)(ui + BATTLE_UI_FLAGS) &= ~0x4000;
    func_0203305c(**(void ***)(ui + BATTLE_UI_CURRENT_TURN));
    if (*(s16 *)(ui + BATTLE_UI_SELECTED_COMMAND) != 4 && *(s16 *)(ui + BATTLE_UI_SELECTED_COMMAND) != 5) func_0210d27c(11);
    func_020e86c0(7);
}

/* Render an aligned message to completion using a temporary text printer. */
void func_0203bc34(s32 textTable, s32 renderer, s32 textId, s32 x, s32 y, u8 alignment) {
    u8 printer[TEXT_STATE_BYTES];
    func_0203bc74(printer, textTable, renderer, textId, x, y, alignment);
}

extern void func_020a9610(void *, s32, s32, s32, s32, s32);
/* Initialize an aligned text printer and render the complete encoded string. */
void func_0203bc74(u8 *printer, s32 textTable, s32 renderer, s32 textId, s32 x, s32 y, u8 alignment) {
    func_020a9610(printer, textTable, textId, renderer, x, y);
    if (alignment == TEXT_ALIGN_CENTER) {
        *(s32 *)(printer + 8) = (*(s32 *)(printer + 8) - (func_020a96f0(*(void **)(printer + 0x10)) >> 1)) & ~3;
    } else if (alignment == TEXT_ALIGN_RIGHT) {
        *(s32 *)(printer + 8) = (*(s32 *)(printer + 8) - func_020a96f0(*(void **)(printer + 0x10))) & ~3;
    }
    while (func_020a9648(printer) != 0) {
    }
}

/* Render a complete message using a temporary, zero-initialized text state. */
void func_0203bcf8(s32 messageArchive, s32 renderer, s32 messageId, s32 x, s32 y, s32 printerOption0, s32 printerOption1, s32 lineHeight) {
    u32 textState[6] = { 0, 0, 0, 0, 0, 0 };
    func_0203bd68(textState, messageArchive, renderer, messageId, x, y, printerOption0, printerOption1, lineHeight);
}

/* Print a message to completion using a temporary registered text printer. */
void func_0203bd68(u8 *textState, s32 messageArchive, s32 renderer, s32 messageId, s32 x, s32 y, s32 option0, s32 option1, s32 lineHeight) {
    u32 printer[13] = { 0 };
    func_020a9610(textState, messageArchive, messageId, renderer, 0, 0);
    func_020a9830(printer, textState, option0, option1, x, y);
    printer[7] = lineHeight;
    func_020a98ac(printer);
    func_020a98f4(printer);
    func_020a98a0(printer);
}

/* Allocate and clear an array of texture/palette resource records. */
void *func_0203be10(s32 resourceCount) {
    s32 size = resourceCount * TEXTURE_RESOURCE_BYTES;
    void *resources = func_0210c518(size, data_02155c3c);
    func_02008e68(0, resources, size);
    return resources;
}

void func_0203be4c(void *arg0) {
    if (arg0 != NULL) {
        func_0210c5dc(arg0);
    }
}

/* Load an uncompressed texture and palette from their resource base names. */
s32 func_0203be60(u8 *resourceHandles, s32 textureName, s32 paletteName) {
    char resourcePath[0x64];
    char *path;
    func_02108ffc();
    path = resourcePath;
    func_02005e80(path, data_0214628c, textureName);
    if (func_0210e7f0((s32)path, (s32)resourceHandles) == 0) {
        return 0;
    }
    func_021091b4();
    func_02005e80(path, data_02146294, paletteName);
    if (func_0210e848(path, resourceHandles + 8) == 0) {
        return 0;
    }
    func_021091b4();
    return 1;
}

s32 func_0203bef0(u8 *resourceHandles, s32 imageName, s32 paletteName) {
    /* Decompress and upload an LZ image, then load its texture palette. */
    char resourcePath[0x64]; ResourceHeader imageHeader; u32 compressedSize; void *compressedImage; void *imagePixels; char *path;
    func_02108ffc(); path = resourcePath;
    func_02005e80(path, data_0214629c, imageName);
    compressedImage = func_02109b14(path, &compressedSize);
    imageHeader.size = ((ResourceHeader *)compressedImage)->size;
    imagePixels = func_0210c594(imageHeader.size, data_02155c3c);
    func_021091b4(); func_02009230(compressedImage, imagePixels);
    if (compressedImage != NULL) func_0210c5dc(compressedImage);
    func_0210e8b4(imagePixels, imageHeader.size, resourcePath, resourceHandles);
    if (imagePixels != NULL) func_0210c5dc(imagePixels);
    func_021091b4(); path = resourcePath;
    func_02005e80(path, data_021462a8, paletteName);
    if (func_0210e848(path, resourceHandles + 8) == 0) return 0;
    return 1;
}

s32 func_0203bfdc(u8 *resourceHandles, s32 imageName, s32 paletteName) {
    /* Decompress and upload a Huffman image, then load its matching palette. */
    char resourcePath[0x64];
    ResourceHeader imageHeader;
    u32 compressedSize;
    void *compressedImage;
    void *imagePixels;
    char *path;
    func_02108ffc();
    path = resourcePath;
    func_02005e80(path, data_021462b0, imageName);
    compressedImage = func_02109b14(path, &compressedSize);
    imageHeader.size = ((ResourceHeader *)compressedImage)->size;
    imagePixels = func_0210c594(imageHeader.size, data_02155c3c);
    func_02009354(compressedImage, imagePixels);
    func_021091b4();
    if (compressedImage != NULL) {
        func_0210c5dc(compressedImage);
    }
    func_0210e8b4(imagePixels, imageHeader.size, resourcePath, resourceHandles);
    func_0210e3dc();
    if (imagePixels != NULL) {
        func_0210c5dc(imagePixels);
    }
    func_021091b4();
    path = resourcePath;
    func_02005e80(path, data_021462bc, paletteName);
    if (func_0210e848(path, resourceHandles + 8) == 0) {
        return 0;
    }
    func_021091b4();
    return 1;
}

void *func_0203c0d8(void) {
    return ((void *(*)(u32, void *))func_0210c594)(0x40, data_02155c3c);
}

/* Destroy each selection entry, release the entry array, and reset its count. */
void func_0203c0f4(u8 *selection) {
    s32 entryIndex;
    if (*(void **)(selection + CALLBACK_SELECTION_ENTRIES) == NULL) {
        return;
    }
    for (entryIndex = 0; entryIndex < *(u16 *)(selection + CALLBACK_SELECTION_COUNT); entryIndex++) {
        u8 *entry = ((u8 **)(*(void **)(selection + CALLBACK_SELECTION_ENTRIES)))[entryIndex];
        if (entry != NULL && *(void **)(entry + CALLBACK_ENTRY_DESTROY) != NULL) {
            ((void (*)(u8 *))(*(void **)(entry + CALLBACK_ENTRY_DESTROY)))(entry);
        }
    }
    if (*(void **)(selection + CALLBACK_SELECTION_ENTRIES) != NULL) {
        func_0210c5dc(*(void **)(selection + CALLBACK_SELECTION_ENTRIES));
        *(void **)(selection + CALLBACK_SELECTION_ENTRIES) = NULL;
    }
    *(u16 *)(selection + CALLBACK_SELECTION_COUNT) = 0;
}

/* Free selection storage and entries, unregister its callbacks, and release the selection. */
void func_0203c168(u8 *selection) {
    if (selection == NULL) {
        return;
    }
    func_0203be4c(*(void **)(selection + CALLBACK_SELECTION_STORAGE));
    func_0203c0f4(selection);
    if (*(void **)(selection + CALLBACK_SELECTION_UPDATE) != NULL) {
        func_0210da14(selection + CALLBACK_SELECTION_UPDATE);
    }
    if (*(void **)(selection + CALLBACK_SELECTION_DRAW) != NULL) {
        func_0210dba0(selection + CALLBACK_SELECTION_DRAW);
    }
    if (selection != NULL) {
        func_0210c5dc(selection);
    }
}

/* Register the selection's polling and draw tasks with their respective priorities. */
void func_0203c1c0(u8 *selection, void *pollPriority, s32 drawPriority) {
    func_0203c1f0(selection, drawPriority);
    *(void **)(selection + CALLBACK_SELECTION_UPDATE) = (void *)func_0203c20c;
    *(void **)(selection + CALLBACK_SELECTION_UPDATE_PRIORITY) = pollPriority;
    *(void **)(selection + CALLBACK_SELECTION_UPDATE_CONTEXT) = selection;
    func_0210d9e4(selection + CALLBACK_SELECTION_UPDATE);
}

void func_0203c1f0(u8 *arg0, s32 arg1) {
    u32 v = *(u32 *)arg0;
    *(u32 *)(arg0 + 0x1c) = arg1;
    *(u32 *)(arg0 + 0x20) = (u32)arg0;
    *(u32 *)(arg0 + 0x18) = v;
    func_0210db70(arg0 + 0x18);
}

#pragma opt_propagation off
/* Poll enabled entries and select the responding entry with the highest priority. */
void func_0203c20c(void) {
    u8 *selection = data_02162880;
    register s32 responseCount = 0;
    u8 *bestEntry;
    s32 entryIndex;
    u8 *entry;
    s32 entryCount;
    selection[CALLBACK_SELECTION_FOUND] = 0;
    *(void **)(selection + CALLBACK_SELECTION_BEST) = NULL;
    if (selection[CALLBACK_SELECTION_DISABLED] != 0) return;
    entryCount = *(u16 *)(selection + CALLBACK_SELECTION_COUNT);
    bestEntry = NULL;
    entryIndex = 0;
    if (entryCount > 0) do {
        entry = ((u8 **)(*(void **)(selection + CALLBACK_SELECTION_ENTRIES)))[entryIndex];
        if (entry[CALLBACK_ENTRY_DISABLED] == 0 && *(void **)(entry + CALLBACK_ENTRY_POLL) != NULL) {
            if (((s32 (*)(u8 *))(*(void **)(entry + CALLBACK_ENTRY_POLL)))(entry) != 0) {
                ++responseCount;
                if (bestEntry == NULL || *(s16 *)(bestEntry + CALLBACK_ENTRY_PRIORITY) < *(s16 *)(entry + CALLBACK_ENTRY_PRIORITY)) bestEntry = entry;
            }
        }
    } while (++entryIndex < entryCount);
    if (responseCount) { selection[CALLBACK_SELECTION_FOUND] = 1; *(void **)(selection + CALLBACK_SELECTION_BEST) = bestEntry; }
}
#pragma opt_propagation on
/* Enter battle command selection and configure the active actor's command display. */
void func_0203c2b8(void) {
    u8 *battleMenu = data_02160a74;
    *(u32 *)(battleMenu + 0x58) |= 0x2000;
    func_020df3f4(func_020e84c0(0), 1);
    *(u32 *)(battleMenu + 0x58) |= 6;
    if (func_020e8410(0, 2, 0)) {
        *(u32 *)(battleMenu + 0x58) |= 0x4000;
        *(u16 *)(battleMenu + 0x170) = 0;
        *(u16 *)(battleMenu + 0x172) = 9999;
        func_020e26f0(7, 1, 999);
    } else {
        *(u32 *)(battleMenu + 0x58) &= ~0x4000;
        func_020e25fc(8, 0, 0);
        func_020e26f0(7, 0, 999);
        func_020e26f0(1 << *(u16 *)(func_020e84c0(0) + 0x90), 3, 999);
    }
    func_020e86c0(5);
    func_020e2be4(*(void **)(battleMenu + 0xa0), *(u16 *)(battleMenu + 0xbc), 2);
    *(u32 *)(data_02160a6c + 0x100) = 0;
}

extern void func_0210968c(s32,s32,s32);
extern void func_02108e54(s32);
extern void func_020414b0(void);
extern s32 func_02047820(u16);
extern void func_02047490(void);
extern void linked_list_remove(void *,void *);
extern void func_0203c570(void);
extern void func_02109264(s32);
extern void func_021089e8(s32,s32,s32);
extern void func_02109790(s32);
extern void func_02108eec(s32,s32);
extern void func_0203c780(void);
extern void func_0210dc88(void);
extern void func_02008250(s32);
static void func_0203c780(void);
extern void func_0203c780();
#pragma dont_inline on
/* Clear field objects, show the party display until confirmation, then restart the game. */
s32 func_0203c3bc(void) {
s32 enabled=1,clearedState=0;
u8 *node,*nextNode;
data_02162868[0]=enabled;data_0216bf84=clearedState;
func_0210968c(3,-16,enabled);
func_02108e54(clearedState);func_02108e54(enabled);
data_02160204[0x7a]=clearedState;
func_020414b0();
if(*(void **)(data_02160204+0x6c)) {
node=**(u8 ***)(data_02160204+0x6c);
while(node) {
nextNode=*(u8 **)(node+0xc);
if(node[0]!=20 && func_02047820(*(u16 *)(node+4))) func_02047490();
linked_list_remove(*(void **)(data_02160204+0x6c),node);
if(node)func_0210c5dc(node);
node=nextNode;
}
if(*(void **)(data_02160204+0x6c))func_0210c5dc(*(void **)(data_02160204+0x6c));
*(void **)(data_02160204+0x6c)=0;
}
func_0203c570();
{ s32 channelZero=0,bothScreens=3;
func_02109264(channelZero);func_021089e8(channelZero,19,bothScreens);func_0210968c(bothScreens,channelZero,30);
}
for(;;) {if(data_021626a8&8)break; if((data_021626a8&1)||data_021628f8)break; func_0210dc88();}
{ s32 bothScreens=3,channelZero=0;
func_0210968c(bothScreens,-16,30);func_02109790(bothScreens);
func_02108eec(channelZero,1000);data_0216bf84=channelZero;
func_0203c780();func_0210dc88();
func_02008250(*(u32 *)0x02fffc20+1);
data_02162868[0]=channelZero;
return channelZero-1;
}
}

void func_0203c820(void);
void func_0203c824(void);
/* Initialize the party display scene and evenly space markers for active members. */
void func_0203c570(void) {
    s32 activeQuery = 0;
    u8 markerIndex, activeCount, partySlot;
    u8 *marker;
    func_020a2c20();
    *(volatile u16 *)0x4000304 &= ~0x8000;
    func_0210f7b0();
    func_020f40a4();
    activeCount = 0;
    func_020eb180(0, 0);
    func_020eaaa0(0x3ea);
    func_020dcad8();
    *(s32 *)(data_02160a6c + 0x100) = 0;
    func_020a31c8(6);
    func_020d6d88();
    data_02160094 = func_0210c594(PARTY_DISPLAY_STATE_SIZE, data_02155c3c);
    *(void (**)(void))data_02160094 = func_0203c820;
    *(s32 *)(data_02160094 + 4) = 0x3f3;
    func_0210d9e4(data_02160094);
    *(void (**)(void))(data_02160094 + 0x14) = func_0203c824;
    *(s32 *)(data_02160094 + 0x18) = 0x3ea;
    func_0210db70(data_02160094 + 0x14);
    func_021167ac(data_02160094 + PARTY_DISPLAY_MARKERS, PARTY_DISPLAY_LINK_OFFSET);
    for (partySlot = 0; partySlot < PARTY_DISPLAY_SLOT_COUNT; partySlot++)
        if (func_020bd490(activeQuery, partySlot)) activeCount++;
    markerIndex = 0;
    for (partySlot = 0; partySlot < PARTY_DISPLAY_SLOT_COUNT; partySlot++) {
        if (func_020bd490(activeQuery, partySlot)) {
            marker = func_0210c594(12, data_02155c3c);
            *(s16 *)marker = (PARTY_DISPLAY_LAYOUT_WIDTH / (activeCount + 1)) * (markerIndex + 1) - PARTY_DISPLAY_X_MARGIN;
            *(s16 *)(marker + 2) = PARTY_DISPLAY_MARKER_Y;
            func_021167f0(data_02160094 + PARTY_DISPLAY_MARKERS, marker);
            markerIndex++;
        }
    }
    *(u16 *)(data_02160204 + 0x72) = 0;
    *(u16 *)(data_02160204 + 0xd4) = 0;
    *(u16 *)(data_02160204 + 0x70) = 0;
    data_02160204[0xd7] = 0;
    *(u16 *)(data_02160204 + 0xda) = 0;
    data_02160204[0xde] = 0;
    data_0216bf84 = 1;
    data_02162830 = 30;
    data_02162834[0] = 1;
    data_0216281c = 2;
    data_02162820[0] = 2;
}

void func_0203c780(void) {
    /* Release scene subsystems, owned list nodes and callbacks, then reset VRAM resources. */
    void *ownedNode;
    func_020eaacc();
    func_020f4144();
    func_020a3b84();
    func_020dcca4();
    func_020eb344(0, 0);
    while ((ownedNode = *(void **)(data_02160094 + 0x2c)) != NULL) {
        linked_list_remove(data_02160094 + 0x2c, ownedNode);
        if (ownedNode != NULL) func_0210c5dc(ownedNode);
    }
    if (data_02160094 != NULL) {
        func_0210da14(data_02160094);
        func_0210dba0(data_02160094 + 0x14);
        if (data_02160094 != NULL) {
            func_0210c5dc(data_02160094);
            data_02160094 = NULL;
        }
    }
    func_0210f138();
}

void func_0203c820(void) {
}

void func_0203c824(void) {
    /* Draw the header strip and four mirrored textured quadrants around each marker. */
 u8 *displayState=data_02160094;
 Unk20_0203c824 quad=data_0213eedc;
 u8 *marker;
 *(volatile u32 *)0x40004a4=0x1f00c0;
 func_020a3bbc(0);
 quad.unk[1]=0;quad.unk[2]=0;quad.unk[3]=256;quad.unk[4]=32;
 quad.unk[5]=0;quad.unk[6]=48;quad.unk[7]+=2;quad.unk[8]=256;quad.unk[9]=32;
 func_021098ac(&quad);
 *(volatile u32 *)0x40004a4=0x1f00c0;
 func_020a3bbc(1);
 marker=*(u8 **)(displayState+0x2c);
 while(marker) {
 u8 quadrant;
 quad.unk[1]=0;quad.unk[2]=0;quad.unk[3]=64;quad.unk[4]=32;
 for(quadrant=0;quadrant<4;quadrant++) {
 if(quadrant%2==0) {quad.unk[8]=64;quad.unk[5]=*(s16 *)marker-64;}
 else if(quadrant%2==1) {quad.unk[8]=-64;quad.unk[5]=*(s16 *)marker+64;}
 if((u32)quadrant>>1==0) {quad.unk[9]=32;quad.unk[6]=*(s16 *)(marker+2);}
 else if(((u32)quadrant>>1)==1) {quad.unk[9]=-32;quad.unk[6]=*(s16 *)(marker+2)+64;}
 func_021098ac(&quad);
 }
 marker=*(u8 **)(marker+8);
 }
}

void func_0203c994(void) {
}

