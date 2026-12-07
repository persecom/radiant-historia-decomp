/* 56 functions from 0x02117304 to 0x02118234 (main), found by ds-decomp. */
#include "common.h"
typedef struct { u16 attr[3]; } OamEntry6;
#include "animation_bank.h"
#include "heap_header.h"
typedef AnimationBankFrame RelocPair174;
typedef AnimationBankSequence RelocEntry174;
 extern u8 data_0216e274[];
 extern u16 data_0216e270;
extern void func_02008df0(s32, void *, s32);
extern s32 func_02117be0();
extern s32 func_02013630(s32);

extern void func_02117ddc(u32 *);
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3_02117994;
typedef CellRenderConfig Struct60_02117a58;
extern const Vec3_02117994 data_02144d54;
extern const Vec3_02117994 data_02144d60;
extern Struct60_02117a58 data_0216e234;
extern void func_0200293c(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_020029a0(Vec3_02117994 *, Vec3_02117994 *, Vec3_02117994 *, s32, s32);
extern void func_02008e08(void *, u32, u32);
extern void func_021178b4(u8 *);

extern s32 func_021174a8();
extern void *func_02117904(void *, u32);
extern void func_021177b0(u8 *);
extern void func_021174f0(void *);
extern void func_0211782c(u8 *);
extern void func_0211794c(void *);
extern void func_021176d8(u8 *);
extern void func_02117df4(void *);
extern void func_021178c4(u8 *);
extern const u32 data_02144d44[];
extern void func_02117038(void *);
extern void func_02008e24(s32, void *, u32);
BOOL func_02117304(void *heap, u32 stateTag) {
    /* Restore allocation bounds from the newest saved state matching the tag, or any state for zero. */
    u32 *state = *(u32 **)((u8 *)heap + FRAME_HEAP_SAVED_STATE);
    if (stateTag != 0) {
        while (state != NULL) {
            if (state[FRAME_HEAP_STATE_TAG_WORD] == stateTag) {
                break;
            }
            state = (u32 *)state[FRAME_HEAP_STATE_NEXT_WORD];
        }
    }
    if (state == NULL) {
        return FALSE;
    }
    *(u32 *)((u8 *)heap + FRAME_HEAP_HEAD) = state[FRAME_HEAP_STATE_HEAD_WORD];
    *(u32 *)((u8 *)heap + FRAME_HEAP_TAIL) = state[FRAME_HEAP_STATE_TAIL_WORD];
    *(u32 *)((u8 *)heap + FRAME_HEAP_SAVED_STATE) = state[FRAME_HEAP_STATE_NEXT_WORD];
    return TRUE;
}

void *func_02117358(void **arg0) {
    void *r2 = *arg0;
    if (r2 != NULL) {
        *arg0 = *(void **)r2;
    }
    return r2;
}

/* Pop a unit heap block and clear it when the heap requests zeroed allocations. */
void *func_02117370(void *heap) {
    void *block = func_02117358((void **)((u8 *)heap + UNIT_HEAP_FREE_LIST));
    if (block != NULL) {
        u8 options = *(u32 *)((u8 *)heap + UNIT_HEAP_OPTIONS);
        u32 blockBytes = *(u32 *)((u8 *)heap + UNIT_HEAP_BLOCK_BYTES);
        if (options & UNIT_HEAP_CLEAR_ALLOCATIONS) {
            func_02008e24(0, block, blockBytes);
        }
    }
    return block;
}

void func_021173b0(void *arg0, void **arg1) {
    arg1[0] = *(void **)((u8 *)arg0 + 0x24);
    *(void **)((u8 *)arg0 + 0x24) = arg1;
}

extern void func_02117008(u32, u32, u32);
void func_021173c0(u32 *arg0, u32 arg1) {
    func_02117008(arg0[1], arg1, arg0[2]);
}

void func_021173d4(void *arg0) {
    func_02117038(*(void **)((u8 *)arg0 + 4));
}

extern void func_0211721c(u32, u32, u32);
void func_021173e4(u32 *arg0, u32 arg1) {
    func_0211721c(arg0[1], arg1, arg0[2]);
}

void func_021173f8(void) {
}

extern void func_02007320(u32, u32, u32);
extern void *func_02117370(void *);
/* Allocate one unit-heap block only when it can hold the requested byte count. */
void *func_021173fc(void *allocator, u32 requestedBytes) {
    void *heap = *(void **)((u8 *)allocator + 4);
    if (requestedBytes > *(u32 *)((u8 *)heap + UNIT_HEAP_BLOCK_BYTES)) {
        return NULL;
    }
    return func_02117370(heap);
}

extern void func_021173b0(void *, void **);
void func_0211741c(void *arg0, void **arg1) {
    func_021173b0(*(void **)((u8 *)arg0 + 4), arg1);
}

void func_0211742c(u32 *arg0, u32 arg1) {
    func_02007320(arg0[2], arg0[1], arg1);
}

extern void func_02007428(u32, u32, u32);
void func_02117448(u32 *arg0, u32 arg1) {
    func_02007428(arg0[2], arg0[1], arg1);
}

void func_02117464(void *arg0, void *arg1) {
    void *p = *(void **)arg0;
    (*(void (**)(void *, void *))p)(arg0, arg1);
}

void func_02117478(void *arg0, void *arg1) {
    void *p = *(void **)arg0;
    (*(void (**)(void *, void *))((u8 *)p + 4))(arg0, arg1);
}

void func_0211748c(u32 *arg0, u32 arg1, u32 arg2) {
    arg0[0] = (u32)data_02144d44;
    arg0[1] = arg1;
    arg0[2] = arg2;
    arg0[3] = 0;
}

s32 func_021174a8(resourceFile, animationBank)
void *resourceFile;
void **animationBank;
{
    /* Find the animation bank block and unpack its internal offsets. */
    u8 *block = func_02117904(resourceFile, NITRO_ANIMATION_BANK_BLOCK_SIGNATURE);
    if (block != NULL) {
        func_021174f0(block + NITRO_RESOURCE_BLOCK_HEADER_BYTES);
        *animationBank = block + NITRO_RESOURCE_BLOCK_HEADER_BYTES;
        return 1;
    }
    *animationBank = NULL;
    return 0;
}

void func_021174e4(void) {
    func_021174a8();
}

/* Convert animation-bank sequence, frame, content, and extension offsets into pointers. */
void func_021174f0(void *bankData) {
    u16 sequenceIndex,frameIndex;
    u8 *bank=bankData;
    RelocEntry174 *sequences=(RelocEntry174 *)(*(u32 *)(bank+ANIM_BANK_SEQUENCES)+(u32)bank);
    u8 *frames=(u8 *)(*(u32 *)(bank+ANIM_BANK_FRAMES)+(u32)bank);
    u8 *content=(u8 *)(*(u32 *)(bank+ANIM_BANK_CONTENT)+(u32)bank);
    *(RelocEntry174 **)(bank+ANIM_BANK_SEQUENCES)=sequences;*(u8 **)(bank+ANIM_BANK_FRAMES)=frames;*(u8 **)(bank+ANIM_BANK_CONTENT)=content;
    for(sequenceIndex=0;sequenceIndex<*(u16 *)bank;sequenceIndex++){
        sequences[sequenceIndex].pairs=(RelocPair174 *)(frames+(u32)sequences[sequenceIndex].pairs);
        for(frameIndex=0;frameIndex<sequences[sequenceIndex].count;frameIndex++){
            sequences[sequenceIndex].pairs[frameIndex].offset=(u32)(content+sequences[sequenceIndex].pairs[frameIndex].offset);
        }
    }
    if(*(u32 *)(bank+ANIM_BANK_EXTENSION)) {
        u8 *extension=(u8 *)(*(u32 *)(bank+ANIM_BANK_EXTENSION)+(u32)bank);
        u8 *extensionRoot;
        u32 entryIndex,valueIndex;
        *(u8 **)(bank+ANIM_BANK_EXTENSION)=extension;
        extensionRoot=extension+8;
        *(u32 *)(extensionRoot+4)+=(u32)extensionRoot;
        for(entryIndex=0;entryIndex<*(u16 *)extensionRoot;entryIndex++){
            u8 *entry=*(u8 **)(extensionRoot+4)+entryIndex*12;
            *(u32 *)(entry+4)+=(u32)extensionRoot;
            *(u32 *)(entry+8)+=(u32)extensionRoot;
            for(valueIndex=0;valueIndex<*(u16 *)entry;valueIndex++){
                u32 *values=*(u32 **)(entry+8);
                values[valueIndex]+=(u32)extensionRoot;
            }
        }
    }
}

void *func_02117630(u8 *arg0, u32 arg1) {
    if (*(u16 *)arg0 > arg1) {
        return *(u8 **)(arg0 + 4) + arg1 * 0x10;
    }
    return NULL;
}

void *func_02117648(u8 *arg0) {
    if (*(u16 *)(arg0 + 2) & 1) {
        return *(u8 **)(arg0 + 4) + (*(u16 *)arg0 << 4);
    }
    return *(u8 **)(arg0 + 4) + (*(u16 *)arg0 << 3);
}

void func_02117664(u8 *arg0) {
    func_0211794c(arg0 + 8);
}

/* Locate the cell-bank block and resolve its relative pointers in place. */
s32 func_02117674(void *resourceFile, void **cellBankOut) {
    u8 *block = func_02117904(resourceFile, NITRO_CELL_BANK_BLOCK_SIGNATURE);
    if (block != NULL) {
        func_021176d8(block + NITRO_RESOURCE_BLOCK_HEADER_BYTES);
        *cellBankOut = block + NITRO_RESOURCE_BLOCK_HEADER_BYTES;
        return 1;
    }
    *cellBankOut = NULL;
    return 0;
}

void *func_021176b0(u8 *cellBank, u32 cellIndex) {
    /* Locate a cell using the bank's record size, which includes optional bounds. */
    if (cellIndex >= *(u16 *)cellBank) {
        return NULL;
    }
    if (*(u16 *)(cellBank + CELL_BANK_ATTRIBUTES) & CELL_BANK_HAS_BOUNDS) {
        return *(u8 **)(cellBank + CELL_BANK_CELLS) + (cellIndex << CELL_WITH_BOUNDS_SIZE_SHIFT);
    }
    return *(u8 **)(cellBank + CELL_BANK_CELLS) + (cellIndex << CELL_WITHOUT_BOUNDS_SIZE_SHIFT);
}

/* Unpack cell OAM pointers and optional transfer and extension tables in place. */
void func_021176d8(u8 *bank) {
    u8 *oamData;
    u16 cellIndex;
    *(u32 *)(bank + CELL_BANK_CELLS) += (u32)bank;
    oamData = func_02117648(bank);
    for (cellIndex = 0; cellIndex < *(u16 *)bank; cellIndex++) {
        u8 *cell = func_021176b0(bank, cellIndex);
        *(u32 *)(cell + CELL_OAM_DATA) += (u32)oamData;
    }
    if (*(u32 *)(bank + CELL_BANK_TRANSFER) != 0) {
        u8 *transfer = *(u8 **)(bank + CELL_BANK_TRANSFER);
        transfer = (u8 *)transfer + (u32)bank;
        *(u32 *)(bank + CELL_BANK_TRANSFER) = (u32)transfer;
        *(u32 *)(transfer + CELL_TRANSFER_ENTRIES) += (u32)transfer;
        *(u32 *)(bank + CELL_BANK_TRANSFER) = (u32)transfer;
    }
    if (*(u32 *)(bank + CELL_BANK_EXTENSION) == 0) {
        return;
    }
    *(u32 *)(bank + CELL_BANK_EXTENSION) += (u32)bank;
    func_02117664((void *)*(u32 *)(bank + CELL_BANK_EXTENSION));
}

s32 func_02117774(void *resourceFile, void **characterData) {
    /* Find the character graphics block and unpack its pixel-data pointer. */
    u8 *block = func_02117904(resourceFile, NITRO_CHARACTER_BLOCK_SIGNATURE);
    if (block != NULL) {
        func_021177b0(block + NITRO_RESOURCE_BLOCK_HEADER_BYTES);
        *characterData = block + NITRO_RESOURCE_BLOCK_HEADER_BYTES;
        return 1;
    }
    *characterData = NULL;
    return 0;
}

void func_021177b0(u8 *arg0) {
    *(u32 *)(arg0 + 0x14) += (u32)arg0;
}

extern void func_0211782c(u8 *);
extern void func_0211794c(void *);
/* Locate character graphics and resolve the block's relative data pointer. */
s32 func_021177c0(void *resourceFile, void **characterDataOut) {
    u8 *block = func_02117904(resourceFile, NITRO_CHARACTER_BLOCK_SIGNATURE);
    if (block != NULL) {
        func_0211782c(block + NITRO_RESOURCE_BLOCK_HEADER_BYTES);
        *characterDataOut = block + NITRO_RESOURCE_BLOCK_HEADER_BYTES;
        return 1;
    }
    *characterDataOut = NULL;
    return 0;
}

s32 func_021177fc(void *characterFile, void **positionData) {
    /* Return the optional CPOS payload, clearing the output when the block is absent. */
    u8 *positionBlock = func_02117904(characterFile, NITRO_CHARACTER_POSITION_SIGNATURE);
    if (positionBlock != NULL) {
        *positionData = positionBlock + NITRO_RESOURCE_BLOCK_HEADER_BYTES;
        return 1;
    }
    *positionData = NULL;
    return 0;
}

void func_0211782c(u8 *arg0) {
    *(u32 *)(arg0 + 0x14) += (u32)arg0;
}

/* Find the palette resource block, relocate its data pointer, and return its payload. */
s32 func_0211783c(void *resourceFile, void **paletteData) {
    u8 *paletteBlock = func_02117904(resourceFile, NITRO_PALETTE_BLOCK_SIGNATURE);
    if (paletteBlock == NULL) {
        *paletteData = NULL;
        return 0;
    }
    func_021178c4(paletteBlock + NITRO_RESOURCE_BLOCK_HEADER_BYTES);
    *paletteData = paletteBlock + NITRO_RESOURCE_BLOCK_HEADER_BYTES;
    return 1;
}

/* Find and unpack the resource file's palette compression block. */
s32 func_02117878(void *resourceFile, void **compressionInfo) {
    u8 *block = func_02117904(resourceFile, NITRO_PALETTE_COMPRESSION_BLOCK_SIGNATURE);
    if (block != NULL) {
        func_021178b4(block + NITRO_RESOURCE_BLOCK_HEADER_BYTES);
        *compressionInfo = block + NITRO_RESOURCE_BLOCK_HEADER_BYTES;
        return 1;
    }
    *compressionInfo = NULL;
    return 0;
}

void func_021178b4(u8 *arg0) {
    *(u32 *)(arg0 + 0x4) += (u32)arg0;
}

void func_021178c4(u8 *arg0) {
    *(u32 *)(arg0 + 0xc) += (u32)arg0;
}

/* Find the SCRN screen-data block and return its payload when present. */
s32 func_021178d4(void *resourceFile, void **screenData) {
    u8 *block = func_02117904(resourceFile, 0x5343524e);
    if (block != NULL) {
        *screenData = block + NITRO_RESOURCE_BLOCK_HEADER_BYTES;
        return 1;
    }
    *screenData = NULL;
    return 0;
}

/* Find the first Nitro resource block with the requested signature. */
void *func_02117904(void *resourceFile, u32 blockSignature) {
    u8 *block = (u8 *)resourceFile + *(u16 *)((u8 *)resourceFile + 0xc);
    u16 blockCount = *(u16 *)((u8 *)resourceFile + 0xe);
    u16 blockIndex;
    for (blockIndex = 0; blockIndex < blockCount; blockIndex++) {
        if (*(u32 *)block == blockSignature) {
            return block;
        }
        block += *(u32 *)(block + 4);
    }
    return NULL;
}

/* Relocate a resource pointer table and each of its entries relative to its base. */
void func_0211794c(void *pointerTable) {
    u16 entryIndex;
    *(u32 *)((u8 *)pointerTable + NITRO_EXTENSION_POINTER_ARRAY) += (u32)pointerTable;
    for (entryIndex = 0; entryIndex < *(u16 *)pointerTable; entryIndex++) {
        u32 *entries = *(u32 **)((u8 *)pointerTable + NITRO_EXTENSION_POINTER_ARRAY);
        entries[entryIndex] = (u32)((u8 *)pointerTable + entries[entryIndex]);
    }
}

void func_02117994(void) {
    /* Set a full-screen orthographic projection and a camera facing negative Z. */
    *(volatile u32 *)0x04000580 = 0xbfff0000;
    func_0200293c(0, 0xc0000, 0, 0x100000, -0x400000, 0x400000, 0x400000, 1, 0);
    *(volatile u32 *)0x0400044c = 0;
    {
        Vec3_02117994 eye = {0, 0, 0};
        Vec3_02117994 up = data_02144d54;
        Vec3_02117994 target = data_02144d60;
        func_020029a0(&eye, &up, &target, 1, 0);
    }
    *(volatile u32 *)0x04000440 = 1;
}

extern u32 data_0216e22c[];
void func_02117a48(u32 arg0) {
    data_0216e22c[1] = arg0;
}

/* Copy the caller's configuration into the shared cell-render settings. */
void func_02117a58(CellRenderConfig *config) {
    data_0216e234 = *config;
}

/* Handle an animation boundary, restarting loops or stopping, then clamp the frame. */
void func_02117a8c(u32 *controller) {
    u32 playMode = controller[CELL_ANIM_PLAY_MODE / 4];
    u32 *sequence;
    u32 lastFrame, currentFrame, firstFrame;
    if (playMode == 0) playMode = ((u32 *)controller[CELL_ANIM_SEQUENCE / 4])[2];
    switch (playMode) {
    case 3: case CELL_SEQUENCE_LOOP_REVERSE:
        controller[CELL_ANIM_REVERSE / 4] ^= 1;
        sequence = (u32 *)controller[CELL_ANIM_SEQUENCE / 4];
        if (controller[0] > sequence[3] + ((u16 *)sequence)[1] * CELL_SEQUENCE_FRAME_BYTES - CELL_SEQUENCE_FRAME_BYTES) break;
        if (controller[CELL_ANIM_CALLBACK_TYPE / 4] == 1)
            ((void (*)(u32, u32))controller[CELL_ANIM_CALLBACK_FUNCTION / 4])(controller[CELL_ANIM_CALLBACK_ARGUMENT / 4], controller[CELL_ANIM_ELAPSED / 4]);
        playMode = controller[CELL_ANIM_PLAY_MODE / 4];
        if (playMode == 0) playMode = ((u32 *)controller[CELL_ANIM_SEQUENCE / 4])[2];
        if (playMode != CELL_SEQUENCE_LOOP && playMode != CELL_SEQUENCE_LOOP_REVERSE) controller[CELL_ANIM_PLAYING / 4] = 0;
        else func_02117df4(controller);
        break;
    default:
        if (controller[CELL_ANIM_CALLBACK_TYPE / 4] == 1)
            ((void (*)(u32, u32))controller[CELL_ANIM_CALLBACK_FUNCTION / 4])(controller[CELL_ANIM_CALLBACK_ARGUMENT / 4], controller[CELL_ANIM_ELAPSED / 4]);
        playMode = controller[CELL_ANIM_PLAY_MODE / 4];
        if (playMode == 0) playMode = ((u32 *)controller[CELL_ANIM_SEQUENCE / 4])[2];
        if (playMode != CELL_SEQUENCE_LOOP && playMode != CELL_SEQUENCE_LOOP_REVERSE) controller[CELL_ANIM_PLAYING / 4] = 0;
        else func_02117df4(controller);
        break;
    }
    sequence = (u32 *)controller[CELL_ANIM_SEQUENCE / 4];
    currentFrame = controller[0];
    firstFrame = sequence[3];
    lastFrame = firstFrame + ((u16 *)sequence)[0] * CELL_SEQUENCE_FRAME_BYTES - CELL_SEQUENCE_FRAME_BYTES;
    if (currentFrame > lastFrame) { controller[0] = lastFrame; return; }
    if (currentFrame < firstFrame) controller[0] = firstFrame;
}

/* Select a sequence frame and update the displayed frame when its duration is nonzero. */
BOOL func_02117b9c(controller, frameIndex)
void *controller;
u32 frameIndex;
{
    u32 *sequence = *(u32 **)((u8 *)controller + CELL_ANIM_SEQUENCE);
    if (frameIndex < *(u16 *)sequence) {
        u8 *frame = *(u8 **)(sequence + CELL_SEQUENCE_FRAMES / 4) + frameIndex * CELL_SEQUENCE_FRAME_BYTES;
        *(u8 **)controller = frame;
        if (*(u16 *)(frame + CELL_FRAME_DURATION) != 0) {
            *(u8 **)((u8 *)controller + 4) = frame;
        }
        return TRUE;
    }
    return FALSE;
}

u32 func_02117bd4(u32 **a0) {
    return *a0[1];
}

/* Advance cell animation frames by elapsed time, handling sequence boundaries and frame callbacks. */
s32 func_02117be0(controller,delta)
void *controller;
s32 delta;
{
 u8 *animation=controller;
 s32 zero=0,one=1,frame_changed=0;
 if(*(s32 *)(animation+CELL_ANIM_PLAYING)!=1)return frame_changed;
 *(s32 *)(animation+CELL_ANIM_ELAPSED)+=func_02013630((s32)(((long long)*(s32 *)(animation+CELL_ANIM_RATE)*delta+0x800)>>12));
 goto test;
 for(;;){
 {
 u8 *frame,*sequence;
 s32 at_end;
 *(s32 *)(animation+CELL_ANIM_ELAPSED)-=*(u16 *)(*(u8 **)animation+4)<<12;
 if((*(s32 *)(animation+CELL_ANIM_RATE)>0)^*(u32 *)(animation+CELL_ANIM_REVERSE))frame=*(u8 **)animation+CELL_ANIM_REVERSE;else frame=*(u8 **)animation-CELL_SEQUENCE_FRAME_BYTES;
 *(u8 **)animation=frame;

 frame_changed=one;
 if((*(s32 *)(animation+CELL_ANIM_RATE)>0)^*(u32 *)(animation+CELL_ANIM_REVERSE)){
 sequence=*(u8 **)(animation+CELL_ANIM_SEQUENCE);
 if(frame>=*(u8 **)(sequence+CELL_SEQUENCE_FRAMES)+(*(u16 *)sequence<<3))at_end=one;else at_end=zero;
 }else{
 sequence=*(u8 **)(animation+CELL_ANIM_SEQUENCE);
 if(frame<=*(u8 **)(sequence+CELL_SEQUENCE_FRAMES)+(*(u16 *)(sequence+CELL_SEQUENCE_LOOP_START)<<3)-8)at_end=one;else at_end=zero;
 }
 if(at_end)func_02117a8c(animation);
 frame=*(u8 **)animation;
 if(*(u16 *)(frame+CELL_FRAME_DURATION))*(u8 **)(animation+4)=frame;
 if(*(volatile u32 *)(animation+CELL_ANIM_CALLBACK_TYPE)){
 u16 frame_index=(u16)(((u32)*(u8 **)animation-*(u32 *)(*(u8 **)(animation+CELL_ANIM_SEQUENCE)+12))>>3);
 switch(*(u32 *)(animation+CELL_ANIM_CALLBACK_TYPE)){
 case CELL_ANIM_CALLBACK_SPECIFIC_FRAME: if(frame_index==*(u16 *)(animation+CELL_ANIM_CALLBACK_FRAME)) (*(void (**)(u32,u32))(animation+CELL_ANIM_CALLBACK_FUNCTION))(*(u32 *)(animation+CELL_ANIM_CALLBACK_ARGUMENT),frame_index); break;
 case CELL_ANIM_CALLBACK_EVERY_FRAME: (*(void (**)(u32,u32))(animation+CELL_ANIM_CALLBACK_FUNCTION))(*(u32 *)(animation+CELL_ANIM_CALLBACK_ARGUMENT),frame_index);break;
 }
 }
 }
 test:
 {s32 frame_elapsed;
 if(*(s32 *)(animation+CELL_ANIM_PLAYING)!=0 && *(s32 *)(animation+CELL_ANIM_ELAPSED)>=(*(u16 *)(*(u8 **)animation+4)<<12))frame_elapsed=one;else frame_elapsed=zero;
 if(!frame_elapsed)break;}
 }
 return frame_changed;
}

extern BOOL func_02117b9c();
void func_02117d74(void) {
    func_02117b9c();
}

s32 func_02117d80(void *arg0) {
    u32 *t = *(u32 **)((u8 *)arg0 + 0x1c);
    u32 diff = *(u32 *)arg0 - t[3];
    return (diff << 13) >> 16;
}

void func_02117d9c(void *controller) {
    /* Clear frame and callback state, enable playback, and set the rate to one frame per tick. */
    u32 *animation = controller;
    func_02117ddc(animation + CELL_ANIM_CALLBACK_TYPE / 4);
    animation[0] = 0;
    animation[CELL_ANIM_CURRENT_FRAME / 4] = 0;
    animation[CELL_ANIM_REVERSE / 4] = 0;
    animation[CELL_ANIM_PLAYING / 4] = 1;
    animation[CELL_ANIM_ELAPSED / 4] = 0;
    animation[CELL_ANIM_RATE / 4] = 0x1000;
    animation[CELL_ANIM_PLAY_MODE / 4] = 0;
    animation[CELL_ANIM_SEQUENCE / 4] = 0;
}

void func_02117ddc(u32 *arg0) {
    arg0[0] = 0;
    arg0[1] = 0;
    arg0[2] = 0;
    *(u16 *)(arg0 + 3) = 0;
}

/* Reset the animation to its directional loop boundary and refresh its frame state. */
void func_02117df4(void *controller) {
    u8 *animation = controller;
    if ((*(s32 *)(animation + CELL_ANIM_RATE) > 0) ^ *(u32 *)(animation + CELL_ANIM_REVERSE)) {
        u8 *sequence = *(u8 **)(animation + CELL_ANIM_SEQUENCE);
        *(u32 *)(animation + 0) = *(u32 *)(sequence + CELL_SEQUENCE_FRAMES) + (*(u16 *)(sequence + CELL_SEQUENCE_LOOP_START) << 3);
    } else {
        u8 *sequence = *(u8 **)(animation + CELL_ANIM_SEQUENCE);
        *(u32 *)(animation + 0) = *(u32 *)(sequence + CELL_SEQUENCE_FRAMES) + (*(u16 *)(sequence + 0) << 3) - 8;
    }
    *(u32 *)(animation + 4) = *(u32 *)(animation + 0);
    *(u32 *)(animation + CELL_ANIM_ELAPSED) = 0;
    func_02117be0(controller);
}

void func_02117e4c(void *arg0, void *arg1) {
    *(void **)((u8 *)arg0 + 0x1c) = arg1;
    func_02117df4(arg0);
}

void func_02117e5c(void *arg0, u32 arg1, u32 arg2) {
    func_02008e08(arg0, arg1 + 0x07000400, arg2);
}

extern void func_02008e08(void *, u32, u32);
extern void func_021178b4(u8 *);
void func_02117e70(void *arg0, u32 arg1, u32 arg2) {
    func_02008e08(arg0, arg1 + 0x07000000, arg2);
}

extern u8 data_0216e374[];
extern u8 data_0216e8b4[];
extern u8 data_0216edf4[];
extern u8 data_0216e7b4[];
extern u8 data_0216ecf4[];
extern u8 data_0216e774[];
extern u8 data_0216ecb4[];
extern u8 data_0216f1f4[];
/* Hide all sprites and release sprite and affine ownership in all three OAM banks. */
void func_02117e80(void) {
    func_02008df0(OAM_MANAGER_HIDDEN_FILL, data_0216e374, OAM_MANAGER_ATTRIBUTE_BYTES);
    func_02008df0(OAM_MANAGER_HIDDEN_FILL, data_0216e8b4, OAM_MANAGER_ATTRIBUTE_BYTES);
    func_02008df0(OAM_MANAGER_HIDDEN_FILL, data_0216edf4, OAM_MANAGER_ATTRIBUTE_BYTES);
    func_02008df0(OAM_MANAGER_UNALLOCATED, data_0216e274, OAM_MANAGER_OWNER_BYTES);
    func_02008df0(OAM_MANAGER_UNALLOCATED, data_0216e7b4, OAM_MANAGER_OWNER_BYTES);
    func_02008df0(OAM_MANAGER_UNALLOCATED, data_0216ecf4, OAM_MANAGER_OWNER_BYTES);
    func_02008df0(OAM_MANAGER_UNALLOCATED, data_0216e774, OAM_MANAGER_AFFINE_OWNER_BYTES);
    func_02008df0(OAM_MANAGER_UNALLOCATED, data_0216ecb4, OAM_MANAGER_AFFINE_OWNER_BYTES);
    func_02008df0(OAM_MANAGER_UNALLOCATED, data_0216f1f4, OAM_MANAGER_AFFINE_OWNER_BYTES);
}

#pragma opt_propagation off
/* Reserve an inclusive free OAM range and initialize its allocation manager. */
s32 func_02117f54(u8 *manager, u16 firstEntry, u16 lastEntry, s32 bank) {
    u16 *owners = (u16 *)(data_0216e274 + bank * OAM_MANAGER_BANK_BYTES);
    u16 *end;
    u16 *owner;
    owner = &owners[firstEntry];
    end = &owners[lastEntry];
    s32 rangeFree;
    while (owner <= end) {
        if (*owner != OAM_MANAGER_UNALLOCATED) {
            rangeFree = 0;
            goto check;
        }
        owner++;
    }
    rangeFree = 1;
check:
    if (rangeFree == 0) {
        return 0;
    }
    {
        u16 ownerId = data_0216e270;
        data_0216e270 = ownerId + 1;
        *(u16 *)(manager + OAM_MANAGER_LAST) = lastEntry;
        *(u16 *)(manager + OAM_MANAGER_OWNER_ID) = ownerId;
        *(u16 *)(manager + OAM_MANAGER_FIRST) = firstEntry;
        *(u16 *)(manager + OAM_MANAGER_CURRENT) = firstEntry;
        *(u16 *)(manager + OAM_AFFINE_FIRST) = OAM_AFFINE_CAPACITY;
        *(u16 *)(manager + OAM_AFFINE_LAST) = 0;
        *(u32 *)(manager + OAM_MANAGER_BANK) = bank;
        *(u32 *)(manager + OAM_MANAGER_FLAGS) = 0;
        func_02008df0(ownerId, (u8 *)owners + ((u32)firstEntry << 1), (lastEntry - firstEntry + 1) * 2);
    }
    return 1;
}
/* Reserve an inclusive range of free affine matrices for this OAM manager. */
s32 func_02118008(u8 *manager, u16 firstIndex, u16 lastIndex) {
    u32 bank = *(u32 *)manager;
    u8 *owners = data_0216e274 + bank * OAM_MANAGER_BANK_BYTES + OAM_MANAGER_AFFINE_OWNERS;
    u16 *end;
    u16 *owner;
    s32 rangeFree;
    owner = (u16 *)owners + firstIndex;
    end = (u16 *)owners + lastIndex;
    for (; owner <= end; owner++) {
        if (*owner != OAM_MANAGER_UNALLOCATED) {
            rangeFree = 0;
            goto check;
        }
    }
    rangeFree = 1;
check:
    if (!rangeFree) return 0;
    *(u16 *)(manager + OAM_AFFINE_LAST) = lastIndex;
    *(u16 *)(manager + OAM_AFFINE_FIRST) = firstIndex;
    *(u16 *)(manager + OAM_AFFINE_CURRENT) = firstIndex;
    *(u32 *)(manager + OAM_MANAGER_FLAGS) = 0;
    func_02008df0(*(u16 *)(manager + OAM_MANAGER_OWNER_ID), owners + ((u32)firstIndex << 1), (lastIndex - firstIndex + 1) * 2);
    return 1;
}
#pragma push
#pragma optimization_level 4
s32 func_0211809c(u8 *manager, const u16 * __restrict attributes, u16 affineIndex) {
    /* Append one OAM entry, optionally replacing its affine matrix index. */
    u16 lastEntry = *(u16 *)(manager + OAM_MANAGER_LAST);
    u16 currentEntry = *(u16 *)(manager + OAM_MANAGER_CURRENT);
    s32 validRange = 0;
    u32 availableEntries;
    if (currentEntry <= lastEntry + 1 && *(u16 *)(manager + OAM_MANAGER_FIRST) <= lastEntry) validRange = 1;
    availableEntries = validRange ? (u16)(lastEntry - currentEntry + 1) : 0;
    if ((s32)(availableEntries >= 1) != 0) {
        u32 bank = *(volatile u32 *)manager;
        u8 *bankBase = data_0216e274 + bank * OAM_MANAGER_BANK_BYTES;
        u16 *oam = (u16 *)(bankBase + OAM_MANAGER_ATTRIBUTES + *(volatile u16 *)(manager + OAM_MANAGER_CURRENT) * OAM_MANAGER_ENTRY_BYTES);
        oam[0] = attributes[0];
        oam[1] = attributes[1];
        oam[2] = attributes[2];
        if (affineIndex != OAM_AFFINE_INDEX_UNCHANGED) {
            OamAttributeBits *attributeBits = (OamAttributeBits *)oam;
            if (attributeBits->rsMode & 1) {
                attributeBits->rsParam = affineIndex;
            }
        }
        *(u16 *)(manager + OAM_MANAGER_CURRENT) = *(u16 *)(manager + OAM_MANAGER_CURRENT) + 1;
        return 1;
    }
    return 0;
}
#pragma push
#pragma optimization_level 2
#pragma opt_propagation off
#pragma opt_scheduling off
#pragma opt_lifetimes off
/* Allocate an OAM affine matrix and convert its four coefficients from 20.12 to 8.8. */
u16 func_02118178(u8 *manager, const s32 *matrix) {
    u16 lastIndex = *(u16 *)(manager + OAM_AFFINE_LAST);
    u16 nextIndex = *(u16 *)(manager + OAM_AFFINE_CURRENT);
    s32 rangeValid = 0;
    u32 remaining;
    if (nextIndex <= lastIndex + 1 && *(u16 *)(manager + OAM_AFFINE_FIRST) <= lastIndex) {
        rangeValid = 1;
    }
    remaining = rangeValid ? (u16)(lastIndex - nextIndex + 1) : 0;
    if ((s32)(remaining >= 1) != 0) {
        u32 bank = *(u32 *)manager;
        u16 allocatedIndex;
        u16 *attributes = (u16 *)(data_0216e274 + bank * OAM_MANAGER_BANK_BYTES + OAM_MANAGER_ATTRIBUTES + (allocatedIndex = *(volatile u16 *)(manager + OAM_AFFINE_CURRENT)) * OAM_AFFINE_MATRIX_BYTES);
        attributes[3] = matrix[0] >> OAM_AFFINE_FX32_TO_FX16_SHIFT;
        attributes[7] = matrix[1] >> OAM_AFFINE_FX32_TO_FX16_SHIFT;
        attributes[11] = matrix[2] >> OAM_AFFINE_FX32_TO_FX16_SHIFT;
        attributes[15] = matrix[3] >> OAM_AFFINE_FX32_TO_FX16_SHIFT;
        *(u16 *)(manager + OAM_AFFINE_CURRENT) = allocatedIndex + 1;
        return allocatedIndex;
    }
    return OAM_AFFINE_INDEX_UNCHANGED;
}
#pragma pop
