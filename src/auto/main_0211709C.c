/* 54 functions from 0x02116350 to 0x02117304 (main), found by ds-decomp. */
#include "common.h"
#include "frame_heap.h"

extern void func_02116ad8();
extern u32 data_0216e21c;
extern u8 data_0216e220[12];
extern void *func_021169cc(void *, const void *);
extern void func_021167ac(void *, u16);
extern u8 data_0216cb1c[12];
extern u8 data_0216e1f8[24];
extern u8 data_0216e210[12];
extern u8 *data_0216cb10[3];
extern s32 data_02155dc4[54];
extern void *func_02116958(void *, void *);
void func_0211645c(u8 *arg0);
void func_021164e0(u8 *arg0);
void func_02116578(u8 *arg0);
void func_021165e0(u8 *arg0);
void func_02116604(void *arg0, void *arg1);
void func_02116674(void *arg0);
void func_02116720(s32 *arg0, s32 arg1, s32 arg2);
s32 func_02116748(s32 *arg0);
extern void func_021167f0(void *, void *);
extern void linked_list_remove(void *, void *);
extern s32 func_02008128(void);
extern void func_0200813c(s32);

extern void func_02116a5c(void *, u32, void *, void *, u16);

/* Register a frame heap and initialize its allocation cursors and saved-state list. */
void *func_0211709c(void *heap, void *end, u16 options) {
    u32 *headerWords = (u32 *)heap;
    func_02116a5c(heap, FRAME_HEAP_SIGNATURE, (u8 *)heap + FRAME_HEAP_HEADER_SIZE, end, options);
    headerWords[9] = headerWords[6];
    headerWords[10] = headerWords[7];
    headerWords[11] = 0;
    return heap;
}

/* Allocate an aligned block from the frame heap head, optionally clearing padding too. */
void* func_021170e4(void* cursorBlock, u32 size, s32 alignment)
{
    u8* cursors = (u8*)cursorBlock;
    u32 head = *(u32*)(cursors + FRAME_HEAP_CURSOR_HEAD);
    u32 aligned;
    u32 newHead;
    u32 flags;
    u32 clearSize;

    alignment -= 1;

    aligned = ~alignment & (alignment + head);
    newHead = size + aligned;

    if (newHead > *(u32*)(cursors + FRAME_HEAP_CURSOR_TAIL)) {
        return NULL;
    }

    flags = *(u32*)(cursors + FRAME_HEAP_CURSOR_FLAGS);
    clearSize = newHead - head;

    if ((u8)flags & FRAME_HEAP_CLEAR_ALLOCATIONS) {
        func_02008e24(0, (void*)head, clearSize);
    }

    *(u32*)(cursors + FRAME_HEAP_CURSOR_HEAD) = newHead;

    return (void*)aligned;
}

/* Allocate an aligned block from the frame heap tail, optionally clearing its padding. */
void* func_02117140(void* cursorBlock, u32 size, s32 alignment)
{
    u8* cursors = (u8*)cursorBlock;
    u32 tail = *(u32*)(cursors + FRAME_HEAP_CURSOR_TAIL);
    u32 aligned;
    u32 flags;
    u32 clearSize;
    alignment -= 1;
    aligned = ~alignment & (tail - size);
    if (aligned < *(u32*)(cursors + FRAME_HEAP_CURSOR_HEAD)) {
        return NULL;
    }
    flags = *(u32*)(cursors + FRAME_HEAP_CURSOR_FLAGS);
    clearSize = tail - aligned;
    if ((u8)flags & FRAME_HEAP_CLEAR_ALLOCATIONS) {
        func_02008e24(0, (void*)aligned, clearSize);
    }
    *(u32*)(cursors + FRAME_HEAP_CURSOR_TAIL) = aligned;
    return (void*)aligned;
}

void func_02117198(void* heap)
{
    u8* start = *(u8**)((u8*)heap + 0x18);

    *(u8**)((u8*)heap + 0x24) = start;
    *(void**)((u8*)heap + 0x2C) = NULL;
}

/* Free all tail allocations and reset the tail cursor in every saved heap state. */
void func_021171ac(void* heap)
{
    FrameHeapState* state = *(FrameHeapState**)((u8*)heap + FRAME_HEAP_SAVED_STATE);

    while (state != NULL) {
        state->tail = (u8*)((HeapHeader*)heap)->end;
        state = state->next;
    }

    *(u8**)((u8*)heap + FRAME_HEAP_TAIL) = (u8*)((HeapHeader*)heap)->end;
}

/* Align the supplied memory bounds and create a frame heap if its header fits. */
void* func_021171d8(void* start, u32 size, u16 options)
{
    u32 end = (size + (u32)start) & ~3;
    start = (void*)(((u32)start + 3) & ~3);

    if ((u32)start > end || end - (u32)start < FRAME_HEAP_HEADER_SIZE) {
        return NULL;
    }

    return func_0211709c(start, (void*)end, options);
}

void func_02117210(void) {
    func_02116ad8();
}

/* Allocate a word-rounded block from the head or tail according to the alignment sign. */
void* func_0211721c(void* heap, u32 size, s32 alignment)
{
    if (size == 0) {
        size = 1;
    }

    size = (size + 3) & ~3;

    if (alignment >= 0) {
        return func_021170e4((u8*)heap + FRAME_HEAP_HEAD, size, alignment);
    } else {
        return func_02117140((u8*)heap + FRAME_HEAP_HEAD, size, -alignment);
    }
}

/* Discard allocations from the selected ends of the frame heap. */
void func_02117250(void* heap, u32 freeMode)
{
    if (freeMode & FRAME_HEAP_FREE_HEAD) {
        func_02117198(heap);
    }

    if (freeMode & FRAME_HEAP_FREE_TAIL) {
        func_021171ac(heap);
    }
}

/* Return the frame heap's free bytes after aligning its head cursor. */
u32 func_0211727c(void *heap, s32 alignment)
{
  u32 head;
  u32 tail;
  u32 alignedHead;
  alignment = func_02013630(alignment);
  alignment -= 1;
  if (alignment)
  {
  }
  head = *((u32 *) (((u8 *) heap) + FRAME_HEAP_HEAD));
  alignedHead = (~alignment) & (alignment + head);
  tail = *((u32 *) (((u8 *) heap) + FRAME_HEAP_TAIL));
  if (alignedHead > tail)
  {
    return 0;
  }
  return tail - ((~alignment) & (alignment + head));
}

/* Push a tagged snapshot of the frame heap's allocation bounds. */
BOOL func_021172b4(void* heap, u32 tag)
{
    u8* savedHead = *(u8**)((u8*)heap + FRAME_HEAP_HEAD);
    FrameHeapState* state;

    state = (FrameHeapState*)func_021170e4((u8*)heap + FRAME_HEAP_HEAD, 0x10, 4);

    if (state == NULL) {
        return 0;
    }

    state->tag = tag;
    state->head = savedHead;
    state->tail = *(u8**)((u8*)heap + FRAME_HEAP_TAIL);
    state->next = *(FrameHeapState**)((u8*)heap + FRAME_HEAP_SAVED_STATE);

    *(FrameHeapState**)((u8*)heap + FRAME_HEAP_SAVED_STATE) = state;

    return 1;
}

