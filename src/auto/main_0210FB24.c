/* 36 functions from 0x0210F550 to 0x02110518 (main), found by ds-decomp. */
#include "common.h"
#include "packed_file.h"
#include "ui_screen_layout.h"
#include "ui_widget_slices.h"
typedef struct { s16 v[10]; } Config_021100e4;
extern const Config_021100e4 data_02144bb8;
extern u8 *func_020c9b24(void *, u16, u8);
extern void func_020c7894(u8 *, u8);
static inline void ApplyConfig_021100e4(void *list, Config_021100e4 *p) {
 u8 *obj; s32 type;
 type=p->v[1];
 obj=func_020c9b24(list,(u16)p->v[0],(u8)type);
 *(s16 *)(obj+0x32)=p->v[2];
 *(s16 *)(obj+0x34)=p->v[3];
 *(s16 *)(obj+0x36)=p->v[4];
 *(s16 *)(obj+0x38)=p->v[5];
 *(s16 *)(obj+0x3e)=p->v[6];
 *(s16 *)(obj+0x40)=p->v[7];
 obj[0x43]+=(u8)p->v[9];
 if(type==5) func_020c7894(obj,(u8)p->v[8]);
}
extern u8 *data_02160204;
typedef struct { u8 bit0:1; u8 rest:7; } Flags_02110000;
extern void (*data_02162a70)(void);
extern s32 (*data_02162a6c)(void);

extern void *data_02162b80;
extern void *data_02155c3c;
extern void func_020c9b64(void *);
extern void func_0210c5dc(void *);
extern void *func_0210c518(u32, void *);
extern void func_02125424(void *, u32);
extern void func_021254a8(u32, u32, u32, u32);
extern void func_020c6d78(void *);
extern void func_020c992c(void);
extern void *func_0210c594(u32, void *);
extern BOOL func_020c7408(void);
extern void func_02110518(void *);
extern void func_02110a28(void *);
extern void func_02110abc(void *);

extern void func_020bdf38(void);
extern void func_020a8440(void);
s32 func_020a47c8(void);

#pragma scheduling off

#pragma scheduling on
void func_02002fb0(u32,u32,u16,u32,s32);
#pragma scheduling off

#pragma scheduling on

#pragma push
#pragma opt_common_subs off
#pragma opt_strength_reduction off
void func_0210fb24(void)
{
  s32 one = 1;
  s32 zero = 0;
  u32 maskDisp;
  u32 maskCap;
  func_0210f448();
  func_02004d70(7);
  func_02004ee8(16);
  func_020048a8(0x60);
  func_0200518c(0x180);
  func_02005228(8);
  func_020027d4(one, 4, one);
  func_020030e4(zero);
  maskDisp = 0xffcfffef;
  maskCap = 0xffffcffd;
  *((volatile u32 *) 0x4000000) &= maskDisp;
  *((volatile u32 *) 0x4000000) &= ~0x1f00;
  *((volatile u32 *) 0x4000000) = ((*((volatile u32 *) 0x4000000)) & (~0x1f00)) | 0x100;
  *((volatile u16 *) 0x400000a) = ((*((volatile u16 *) 0x400000a)) & (~3)) | 1;
  *((volatile u16 *) 0x400000e) = ((*((volatile u16 *) 0x400000e)) & (~3)) | 2;
  *((volatile u16 *) 0x400000c) = ((*((volatile u16 *) 0x400000c)) & (~3)) | 3;
  *((volatile u16 *) 0x4000008) = ((*((volatile u16 *) 0x4000008)) & (~3)) | 3;
  *((volatile u16 *) 0x4000060) &= maskCap;
  *((volatile u16 *) 0x4000060) = ((*((volatile u16 *) 0x4000060)) & (~0x3000)) | 0x10;
  *((volatile u16 *) 0x4000060) = ((*((volatile u16 *) 0x4000060)) & (~0x3000)) | 8;
  func_02002920((void *) 0x4000050, one, 32, zero, zero);
  func_02002fb0(zero, zero, 0x7fff, 0x3f, zero);
  func_0210f410(3, 0x10000);
  *((volatile u32 *) 0x4001000) &= maskDisp;
  func_0200283c(2);
  *((volatile u32 *) 0x4001000) &= ~0x1f00;
  *((volatile u32 *) 0x4001000) = ((*((volatile u32 *) 0x4001000)) & (~0x1f00)) | 0x1100;
  *((volatile u16 *) 0x4001008) &= ~3;
  *((volatile u16 *) 0x400100a) = ((*((volatile u16 *) 0x400100a)) & (~3)) | 1;
  *((volatile u16 *) 0x400100c) = ((*((volatile u16 *) 0x400100c)) & (~3)) | (2 & 0xFFFFFFFFFFFFFFFF);
  *((volatile u16 *) 0x400100e) = ((*((volatile u16 *) 0x400100e)) & (~3)) | 3;
}
#pragma pop
void func_0210fcd4(u32 transferCapacity) {
    /* Replace the graphics transfer queue storage and initialize its capacity. */
    if (data_02162b80 != NULL) {
        func_0210c5dc(data_02162b80);
        data_02162b80 = NULL;
    }
    data_02162b80 = func_0210c518(transferCapacity << 4, data_02155c3c);
    func_02125424(data_02162b80, transferCapacity);
}

void func_0210fd24(u32 *arg0, u32 arg1) {
    arg0[0] = arg1;
    arg0[1] = 0;
    arg0[2] = 0;
    arg0[3] = 0;
}

void func_0210fd38(u32 *batch, u32 destination, u32 source, u32 byteCount) {
    /* Merge contiguous transfers, queueing the previous span when either address changes. */
    u32 pendingBytes = batch[TRANSFER_BATCH_BYTES];
    if (pendingBytes != 0) {
        u32 pendingSource = batch[TRANSFER_BATCH_SOURCE];
        u32 sourceEnd = pendingSource + pendingBytes;
        if (sourceEnd == source && destination == batch[TRANSFER_BATCH_DESTINATION] + pendingBytes) {
            batch[TRANSFER_BATCH_BYTES] = pendingBytes + byteCount;
            return;
        }
        func_021254a8(batch[TRANSFER_BATCH_OPERATION], batch[TRANSFER_BATCH_DESTINATION], pendingSource, pendingBytes);
    }
    batch[TRANSFER_BATCH_SOURCE] = source;
    batch[TRANSFER_BATCH_DESTINATION] = destination;
    batch[TRANSFER_BATCH_BYTES] = byteCount;
}

extern void *ui_child_list_get(void *, u32);
extern void func_020c7090(void *);
extern u32 func_020c73b8(void *);
extern void func_020c738c(void *, u32, u32);
extern u8 *func_0210fdc4(u8 *, u32, s32);
typedef struct {
    u32 field_0;
    u32 field_4;
    u8 field_8[0x80];
    u32 field_88;
    u32 field_8c;
    u32 field_90;
} Entry_94;

typedef struct {
    u16 a;
    u16 b;
} Pair_021103c0;

extern void func_020c9940(void *);
extern Entry_94 data_02162b84[];
extern u8 data_02162b88[];
extern u8 data_02162c0c[];
extern u8 data_02162c10[];
extern s32 func_0210feb8(u32, u32, u32, u32, u32);
/* Queue the pending graphics transfer span and clear the batch's addresses and size. */
void func_0210fd94(u32 *batch) {
    if (batch[TRANSFER_BATCH_BYTES] != 0) {
        func_021254a8(batch[TRANSFER_BATCH_OPERATION], batch[TRANSFER_BATCH_DESTINATION], batch[TRANSFER_BATCH_SOURCE], batch[TRANSFER_BATCH_BYTES]);
        batch[TRANSFER_BATCH_DESTINATION] = 0;
        batch[TRANSFER_BATCH_SOURCE] = 0;
        batch[TRANSFER_BATCH_BYTES] = 0;
    }
}

/* Copy a positive byte count forward and return the original destination. */
u8 *func_0210fdc4(u8 *destination, u32 sourceAddress, s32 bytesRemaining) {
    u8 *writeCursor = destination;
    const s8 *readCursor = (const s8 *)sourceAddress;
    while (bytesRemaining > 0) {
        *writeCursor++ = *readCursor++;
        bytesRemaining--;
    }
    return destination;
}

/* Mark every queued file request unused and clear its request kind. */
void func_0210fde8(void) {
    s32 requestIndex;
    for (requestIndex = 0; requestIndex < FILE_REQUEST_CAPACITY; requestIndex++) {
        ((Entry_94 *)data_02162b84)[requestIndex].field_0 = 0;
        ((Entry_94 *)data_02162b84)[requestIndex].field_4 = 0;
    }
}

s32 func_0210fe1c(u32 sourceAddress, u32 fileBytes, u32 pathAddress, u32 isPacked) {
    /* Queue a file or packed archive, retaining its source address as the request identifier. */
    return func_0210feb8(sourceAddress, sourceAddress, fileBytes, pathAddress, isPacked);
}

void func_0210fe40(u32 requestKind, u32 sourceAddress, u32 fileBytes, u32 pathAddress) {
    /* Queue a file request in the first free slot, copying its path. */
    s32 requestIndex;
    for (requestIndex = 0; requestIndex < FILE_REQUEST_CAPACITY; requestIndex++) {
        if (data_02162b84[requestIndex].field_0 == 0) {
            data_02162b84[requestIndex].field_0 = 1;
            data_02162b84[requestIndex].field_4 = requestKind;
            data_02162b84[requestIndex].field_88 = sourceAddress;
            data_02162b84[requestIndex].field_8c = fileBytes;
            func_0210fdc4(data_02162b84[requestIndex].field_8, pathAddress, FILE_REQUEST_PATH_BYTES);
            return;
        }
    }
}

#pragma optimization_level 3
#pragma opt_loop_invariants off
/* Queue a file request, expanding packed entries beneath the supplied path directory. */
s32 func_0210feb8(u32 requestKind, u32 sourceAddress, u32 fileBytes, u32 pathAddress, u32 isPacked) {
s8 directory[PACKED_FILE_HEADER_BYTES], entryName[PACKED_FILE_HEADER_BYTES], fullPath[PACKED_FILE_HEADER_BYTES];
s32 pathIndex, sourceOffset;
s8 *destinationPath;
if (!isPacked) { func_0210fe40(requestKind,sourceAddress,fileBytes,pathAddress); return; }
func_02108ffc();
for(pathIndex=0;pathIndex<PACKED_FILE_HEADER_BYTES;pathIndex++) {
 if (((s8 *)pathAddress)[pathIndex]) directory[pathIndex]=((s8 *)pathAddress)[pathIndex];
 else { sourceOffset=pathIndex-1; for(;;) { if(directory[sourceOffset-1]=='/') { directory[sourceOffset]=0; break; } sourceOffset--; } }
}
sourceOffset=0;
for(;;) {
func_02108ffc();
func_0210fdc4((u8 *)(destinationPath=fullPath),(u32)directory,PACKED_FILE_PATH_BYTES);
func_0210fdc4((u8 *)entryName,sourceAddress+sourceOffset,PACKED_FILE_PATH_BYTES);
if(entryName[0]==0) return entryName[0];
func_0210fdc4((u8 *)&fileBytes,sourceAddress+(sourceOffset+PACKED_FILE_PATH_BYTES),4);
sourceOffset+=PACKED_FILE_HEADER_BYTES;
func_020123cc(destinationPath,entryName);
func_0210fe40(requestKind,sourceAddress+sourceOffset,fileBytes,(u32)destinationPath);
fileBytes=((s32)fileBytes+63)/64*64;
sourceOffset+=fileBytes;
}
}
void func_021100c4(void);
s32 func_021100c8(void);
/* Initialize game services, restore field state, and install resource callbacks. */
void func_02110000(void) {
    func_0210c010();
    func_02107b38();
    func_020a8404();
    func_020a473c();
    func_02021284();
    func_021088cc();
    func_020e9c90();
    func_021071cc(0xd01);
    func_021152a8();
    func_021152bc(0x1000);
    func_020bddc4();
    func_02021c48();
    func_020bd690();
    *(u32 *)(data_02160204 + 0x90) = func_020bd38c();
    func_02021ac4();
    if (((Flags_02110000 *)(data_02160204 + 0x68))->bit0 == 0)
        func_02021c7c();
    func_020bd574();
    func_0207afc8();
    func_0210fde8();
    data_02162a70 = func_021100c4;
    data_02162a6c = func_021100c8;
    func_0210959c(0);
    func_0210959c(1);
    func_0210959c(2);
}

void func_021100c4(void) {
}

s32 func_021100c8(void) {
    func_020a8440();
    return func_020a47c8();
}

void func_021100d8(void) {
    func_020bdf38();
}

#pragma opt_propagation off
/* Reset the widget and configure its single child from the default layout. */
s32 func_021100e4(u8 *widget) {
    Config_021100e4 layout;
    Config_021100e4 *config;
    u8 *child;
    s32 childType;
    func_020c6d78(widget);
    if (*(void **)(widget + 0x30) == 0) {
        *(void **)(widget + 0x30) = func_0210c594(8, data_02155c3c);
        func_020c992c();
    }
    func_020c9a04(*(void **)(widget + 0x30), 1);
    layout = data_02144bb8;
    config = &layout;
    childType = config->v[1];
    child = func_020c9b24(*(void **)(widget + 0x30), (u16)config->v[0], (u8)childType);
    *(s16 *)(child + 0x32) = config->v[2];
    *(s16 *)(child + 0x34) = config->v[3];
    *(s16 *)(child + 0x36) = config->v[4];
    *(s16 *)(child + 0x38) = config->v[5];
    *(s16 *)(child + 0x3e) = config->v[6];
    *(s16 *)(child + 0x40) = config->v[7];
    child[0x43] += (u8)config->v[9];
    if (childType == 5) func_020c7894(child, (u8)config->v[8]);
    return 0;
}
#pragma opt_propagation on
extern void func_0210c5dc(void *);
extern void func_021101ec(void *);
/* Destroy the screen's child widgets, then release the screen allocation. */
void func_021101cc(void *screen) {
    func_021101ec(screen);
    if (screen != NULL) {
        func_0210c5dc(screen);
    }
}

/* Destroy the screen's child widgets and free its child-list owner. */
void func_021101ec(void *screen) {
    if (*(void **)((u8 *)screen + UI_SCREEN_CHILDREN) != NULL) {
        func_020c9940(*(void **)((u8 *)screen + UI_SCREEN_CHILDREN));
        if (*(void **)((u8 *)screen + UI_SCREEN_CHILDREN) != NULL) {
            func_0210c5dc(*(void **)((u8 *)screen + UI_SCREEN_CHILDREN));
            *(void **)((u8 *)screen + UI_SCREEN_CHILDREN) = NULL;
        }
        *(void **)((u8 *)screen + UI_SCREEN_CHILDREN) = NULL;
    }
}

s32 func_02110228(void *arg0) {
    func_020c9b64(*(void **)((u8 *)arg0 + 0x30));
    return 0;
}

/* Invoke the first child's callback and copy its flag bit 1 to the wrapper. */
s32 func_0211023c(u8 *widget)
{
    u8 *child;
    s32 callbackResult;
    void *resultStorage = &callbackResult;
    child = (u8 *)ui_child_list_get(*(u8 **)(widget + UI_SINGLE_CHILD_LIST), 0);
    *(s32 *)resultStorage = (*(s32 (**)(u8 *))(child + 0x18))(child);
    func_020c738c(widget, func_020c73b8(child), 2);
    return *(s32 *)resultStorage;
}

void func_02110288(void *widget, u32 offsetX, u32 offsetY) {
    /* Forward the draw offset to the wrapper's first child. */
    volatile u16 childIndex = 0;
    u8 *child = ui_child_list_get(*(void **)((u8 *)widget + UI_SINGLE_CHILD_LIST), childIndex);
    ((void (*)(u8 *, u32, u32))(*(void **)(child + UI_WIDGET_SET_DRAW_OFFSET)))(child, offsetX, offsetY);
}

/* Move the wrapper and its first child, preserving the child's relative position. */
void func_021102bc(u8 *widget, u32 x, u32 y) {
    volatile u16 childIndex = 0;
    s16 childX;
    s16 childY;
    u8 *child = ui_child_list_get(*(void **)(widget + UI_SINGLE_CHILD_LIST), childIndex);
    childX = x + (*(s16 *)(child + UI_PANEL_CHILD_X) - *(s16 *)(widget + UI_SINGLE_CHILD_X));
    childY = y + (*(s16 *)(child + UI_PANEL_CHILD_Y) - *(s16 *)(widget + UI_SINGLE_CHILD_Y));
    ((void (*)(u8 *, s32))(*(void **)(child + UI_CHILD_SET_X)))(child, childX);
    ((void (*)(u8 *, s32))(*(void **)(child + UI_CHILD_SET_Y)))(child, childY);
    *(s16 *)(widget + UI_SINGLE_CHILD_X) = x;
    *(s16 *)(widget + UI_SINGLE_CHILD_Y) = y;
}

void func_02110340(u8 *arg0, u32 arg1) {
    func_021102bc(arg0, arg1, *(s16 *)(arg0 + 0x3a));
}

void func_02110350(u8 *arg0, u32 arg1) {
    func_021102bc(arg0, *(s16 *)(arg0 + 0x38), arg1);
}

void func_02110364(u8 *widget, u32 depth) {
    /* Set the wrapper's depth while preserving its first child's relative depth. */
    volatile u16 childIndex = 0;
    u8 *child = ui_child_list_get(*(void **)(widget + UI_SINGLE_CHILD_LIST), childIndex);
    ((void (*)(u8 *, u32))(*(void **)(child + 0x1c)))(child, (u8)(depth + (child[UI_PANEL_CHILD_DEPTH] - widget[0x3c])));
    widget[0x3c] = depth;
}

void func_021103a8(void *arg0) {
    func_020c7090(ui_child_list_get(*(void **)((u8 *)arg0 + 0x30), 0));
}

void func_021103c0(u8 *widget, s32 selected) {
    /* Apply the selected or normal image and geometry to the widget's first child. */
    u8 *style = *(u8 **)(widget + 0x34) + 0x30;
    u8 *child;
    u8 *geometry;
    widget[0x3d] = selected;
    u16 *imageTable = (selected & 0xff) ? (u16 *)(style + 0x14) : (u16 *)(style + 0xa);
    child = ui_child_list_get(*(void **)(widget + UI_SINGLE_CHILD_LIST), 0);
    *(u16 *)(child + 0x30) = imageTable[*(u16 *)(widget + 0x3e)];
    geometry = style + *(u16 *)(widget + 0x3e) * 8;
    *(Pair_021103c0 *)(child + 0x32) = *(Pair_021103c0 *)(geometry + 0x1e);
    *(Pair_021103c0 *)(child + 0x36) = *(Pair_021103c0 *)(geometry + 0x22);
}

/* Initialize the screen and allocate its child-widget list if absent. */
u32 func_02110428(u8 *screen) {
    func_020c6d78(screen);
    if (*(u32 *)(screen + UI_SCREEN_CHILDREN) == 0) {
        *(u32 *)(screen + UI_SCREEN_CHILDREN) = (u32)func_0210c594(8, data_02155c3c);
        func_020c992c();
    }
    return 0;
}

extern void func_02110484(void *);
/* Destroy the screen's child widgets and release the screen allocation. */
void func_02110464(void *screen) {
    func_02110484(screen);
    if (screen != NULL) {
        func_0210c5dc(screen);
    }
}

void func_02110484(void *screen) {
    /* Destroy the screen's child widgets and free their owning list. */
    if (*(void **)((u8 *)screen + UI_SCREEN_CHILDREN) != NULL) {
        func_020c9940(*(void **)((u8 *)screen + UI_SCREEN_CHILDREN));
        if (*(void **)((u8 *)screen + UI_SCREEN_CHILDREN) != NULL) {
            func_0210c5dc(*(void **)((u8 *)screen + UI_SCREEN_CHILDREN));
            *(void **)((u8 *)screen + UI_SCREEN_CHILDREN) = NULL;
        }
        *(void **)((u8 *)screen + UI_SCREEN_CHILDREN) = NULL;
    }
}

s32 func_021104c0(void *arg0) {
    func_020c9b64(*(void **)((u8 *)arg0 + 0x30));
    return 0;
}

/* Update screen tabs and refresh their selection when it changes. */
s32 func_021104d4(u8 *screen) {
    if (func_020c7408() != 0) {
        return 1;
    }
    func_02110518(screen);
    func_02110a28(screen);
    if (screen[0x76] != 0) {
        func_02110abc(screen);
    }
    return 0;
}

