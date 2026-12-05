/* 54 functions from 0x02116350 to 0x02117304 (main), found by ds-decomp. */
#include "common.h"
#include "heap_header.h"
#include "linear_interpolation.h"

extern void func_02116ad8();
typedef struct {
    u8 *start;
    u8 *end;
} Region;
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

/* Start a new ramp from the current interpolated value to the requested endpoint. */
void func_02116720(s32 *interpolation, s32 endValue, s32 duration) {
    interpolation[LINEAR_INTERPOLATION_START] = func_02116748(interpolation);
    interpolation[LINEAR_INTERPOLATION_END] = endValue;
    interpolation[LINEAR_INTERPOLATION_DURATION] = duration;
    interpolation[LINEAR_INTERPOLATION_ELAPSED] = 0;
}

/* Return the interpolated value, clamping to the endpoint once time expires. */
s32 func_02116748(s32 *interpolation) {
    if (interpolation[LINEAR_INTERPOLATION_ELAPSED] >= interpolation[LINEAR_INTERPOLATION_DURATION]) {
        return interpolation[LINEAR_INTERPOLATION_END];
    }
    return interpolation[LINEAR_INTERPOLATION_START] + (interpolation[LINEAR_INTERPOLATION_ELAPSED] * (interpolation[LINEAR_INTERPOLATION_END] - interpolation[LINEAR_INTERPOLATION_START])) / interpolation[LINEAR_INTERPOLATION_DURATION];
}

void func_0211677c(s32 *arg0) {
    if (arg0[2] < arg0[3]) {
        arg0[2]++;
    }
}

s32 func_02116794(s32 *arg0) {
    return arg0[2] >= arg0[3];
}

void func_021167ac(void *arg0, u16 arg1) {
    u8 *p = (u8 *)arg0;
    *(u32 *)(p + 0x0) = 0;
    *(u32 *)(p + 0x4) = 0;
    *(u16 *)(p + 0x8) = 0;
    *(u16 *)(p + 0xa) = arg1;
}

void func_021167c4(void *list, void *object) {
    /* Insert the first object into an empty intrusive list and clear its links. */
    u8 *listHeader = (u8 *)list;
    u8 *objectLink = (u8 *)object + *(u16 *)(listHeader + INTRUSIVE_LIST_LINK_OFFSET);
    u16 count;
    *(void **)(objectLink + INTRUSIVE_LINK_NEXT) = NULL;
    *(void **)(objectLink + INTRUSIVE_LINK_PREVIOUS) = NULL;
    count = *(u16 *)(listHeader + INTRUSIVE_LIST_COUNT);
    *(void **)(listHeader + INTRUSIVE_LIST_HEAD) = object;
    *(void **)(listHeader + INTRUSIVE_LIST_TAIL) = object;
    *(u16 *)(listHeader + INTRUSIVE_LIST_COUNT) = count + 1;
}

/* Append an object using the list's embedded-link offset and update its count. */
void func_021167f0(void *list, void *object) {
    u8 *listHeader = (u8 *)list;
    if (*(void **)(listHeader + INTRUSIVE_LIST_HEAD) == NULL) {
        func_021167c4(list, object);
    } else {
        u8 *objectLink = (u8 *)object + *(u16 *)(listHeader + INTRUSIVE_LIST_LINK_OFFSET);
        u16 count;
        *(void **)(objectLink + INTRUSIVE_LINK_PREVIOUS) = *(void **)(listHeader + INTRUSIVE_LIST_TAIL);
        *(void **)(objectLink + INTRUSIVE_LINK_NEXT) = NULL;
        *(void **)((u8 *)*(void **)(listHeader + INTRUSIVE_LIST_TAIL) + *(u16 *)(listHeader + INTRUSIVE_LIST_LINK_OFFSET) + INTRUSIVE_LINK_NEXT) = object;
        count = *(u16 *)(listHeader + INTRUSIVE_LIST_COUNT);
        *(void **)(listHeader + INTRUSIVE_LIST_TAIL) = object;
        *(u16 *)(listHeader + INTRUSIVE_LIST_COUNT) = count + 1;
    }
}

/* Prepend an object using the list's embedded-link offset and update its count. */
void func_02116844(void *list, void *object) {
    u8 *listHeader = (u8 *)list;
    if (*(void **)(listHeader + INTRUSIVE_LIST_HEAD) == NULL) {
        func_021167c4(list, object);
    } else {
        u8 *objectLink = (u8 *)object + *(u16 *)(listHeader + INTRUSIVE_LIST_LINK_OFFSET);
        u16 count;
        *(void **)(objectLink + INTRUSIVE_LINK_PREVIOUS) = NULL;
        *(void **)(objectLink + INTRUSIVE_LINK_NEXT) = *(void **)(listHeader + INTRUSIVE_LIST_HEAD);
        *(void **)((u8 *)*(void **)(listHeader + INTRUSIVE_LIST_HEAD) + *(u16 *)(listHeader + INTRUSIVE_LIST_LINK_OFFSET) + INTRUSIVE_LINK_PREVIOUS) = object;
        count = *(u16 *)(listHeader + INTRUSIVE_LIST_COUNT);
        *(void **)(listHeader + INTRUSIVE_LIST_HEAD) = object;
        *(u16 *)(listHeader + INTRUSIVE_LIST_COUNT) = count + 1;
    }
}

/* Insert an object before target, or append it when target is NULL. */
void func_02116894(void *list, void *target, void *object) {
    u8 *listHeader = (u8 *)list;
    if (target == NULL) {
        func_021167f0(list, object);
    } else if (target == *(void **)(listHeader + INTRUSIVE_LIST_HEAD)) {
        func_02116844(list, object);
    } else {
        u16 linkOffset = *(u16 *)(listHeader + INTRUSIVE_LIST_LINK_OFFSET);
        u8 *objectLink = (u8 *)object + linkOffset;
        void *previousObject = *(void **)((u8 *)target + linkOffset);
        *(void **)(objectLink + INTRUSIVE_LINK_PREVIOUS) = previousObject;
        *(void **)(objectLink + INTRUSIVE_LINK_NEXT) = target;
        *(void **)((u8 *)previousObject + linkOffset + INTRUSIVE_LINK_NEXT) = object;
        *(void **)((u8 *)target + *(u16 *)(listHeader + INTRUSIVE_LIST_LINK_OFFSET) + INTRUSIVE_LINK_PREVIOUS) = object;
        *(u16 *)(listHeader + INTRUSIVE_LIST_COUNT) += 1;
    }
}

void linked_list_remove(void *list, void *object) {
    /* Unlink an object, repair the neighboring links, and decrement the list count. */
    u8 *header = (u8 *)list;
    u8 *link = (u8 *)object + *(u16 *)(header + INTRUSIVE_LIST_LINK_OFFSET);
    if (*(void **)(link + INTRUSIVE_LINK_PREVIOUS) == NULL) {
        *(void **)(header + INTRUSIVE_LIST_HEAD) = *(void **)(link + INTRUSIVE_LINK_NEXT);
    } else {
        *(void **)((u8 *)*(void **)(link + INTRUSIVE_LINK_PREVIOUS) + *(u16 *)(header + INTRUSIVE_LIST_LINK_OFFSET) + INTRUSIVE_LINK_NEXT) = *(void **)(link + INTRUSIVE_LINK_NEXT);
    }
    if (*(void **)(link + INTRUSIVE_LINK_NEXT) == NULL) {
        *(void **)(header + INTRUSIVE_LIST_TAIL) = *(void **)(link + INTRUSIVE_LINK_PREVIOUS);
    } else {
        *(void **)((u8 *)*(void **)(link + INTRUSIVE_LINK_NEXT) + *(u16 *)(header + INTRUSIVE_LIST_LINK_OFFSET) + INTRUSIVE_LINK_PREVIOUS) = *(void **)(link + INTRUSIVE_LINK_PREVIOUS);
    }
    *(void **)(link + INTRUSIVE_LINK_PREVIOUS) = NULL;
    *(void **)(link + INTRUSIVE_LINK_NEXT) = NULL;
    *(u16 *)(header + INTRUSIVE_LIST_COUNT) -= 1;
}

void *func_02116958(void *list, void *object) {
    u8 *l = (u8 *)list;
    if (object == NULL) {
        return *(void **)(l + 0);
    }
    return *(void **)((u8 *)object + *(u16 *)(l + 0xa) + 4);
}

void *func_02116970(void *list, void *object) {
    u8 *l = (u8 *)list;
    if (object == NULL) {
        return *(void **)(l + 4);
    }
    return *(void **)((u8 *)object + *(u16 *)(l + 0xa));
}

/* Return the object at a zero-based list index, or NULL when out of range. */
void *func_02116984(void *list, u16 index) {
    s32 currentIndex = 0;
    void *object = NULL;
    while ((object = func_02116958(list, object)) != NULL) {
        if (currentIndex == index) {
            return object;
        }
        currentIndex++;
    }
    return NULL;
}

void *func_021169cc(void *heapList, const void *memoryBlock) {
    /* Find the deepest child heap whose usable range contains the memory block. */
    void *heap = NULL;
    while ((heap = func_02116958(heapList, heap)) != NULL) {
        HeapHeader *header = (HeapHeader *)heap;
        if (header->start <= memoryBlock && memoryBlock < header->end) {
            void *childHeap = func_021169cc(header->childHeaps, memoryBlock);
            if (childHeap != NULL) {
                return childHeap;
            }
            return heap;
        }
    }
    return NULL;
}

/* Return the containing heap's child list, or the root heap list when none contains the block. */
void *func_02116a34(void *memoryBlock) {
    void *heapList = data_0216e220;
    void *containingHeap = func_021169cc(heapList, memoryBlock);
    if (containingHeap != NULL) {
        heapList = (u8 *)containingHeap + 0xc;
    }
    return heapList;
}

void func_02116a5c(void *heap, u32 signature, void *start, void *end, u16 options) {
    /* Initialize a heap header and register it under its containing heap or the root list. */
    HeapHeader *header = (HeapHeader *)heap;
    header->signature = signature;
    header->start = start;
    header->end = end;
    header->attributes.value = 0;
    header->attributes.fields.options = options;
    func_021167ac(&header->childHeaps, HEAP_HIERARCHY_LINK_OFFSET);
    if (data_0216e21c == 0) {
        func_021167ac(data_0216e220, HEAP_HIERARCHY_LINK_OFFSET);
        data_0216e21c = 1;
    }
    func_021167f0(func_02116a34(header), header);
}

void func_02116ad8(void *heap) {
    linked_list_remove(func_02116a34(heap), heap);
}

void func_02116af0(void *region, void *block) {
    /* Recover the full block region, including its leading alignment gap. */
    ExpHeapFreeBlock *blockHeader = (ExpHeapFreeBlock *)block;
    u16 alignmentGap = (blockHeader->attribute >> 8) & (EXP_HEAP_ALIGNMENT_GAP_MASK >> 8);
    u32 endAddress;
    ((ExpHeapRegion *)region)->start = (u8 *)blockHeader - alignmentGap;
    endAddress = blockHeader->blockSize;
    endAddress += (u32)((u8 *)blockHeader + EXP_HEAP_BLOCK_HEADER_SIZE);
    ((ExpHeapRegion *)region)->end = (u8 *)endAddress;
}

void *func_02116b1c(void *list, void *block) {
    /* Unlink a heap block from its free or used list and return its predecessor. */
    ExpHeapBlockList *blockList = (ExpHeapBlockList *)list;
    ExpHeapFreeBlock *blockHeader = (ExpHeapFreeBlock *)block;
    ExpHeapFreeBlock *previousBlock = blockHeader->prev;
    ExpHeapFreeBlock *nextBlock = blockHeader->next;
    if (previousBlock != NULL) {
        previousBlock->next = nextBlock;
    } else {
        blockList->head = nextBlock;
    }
    if (nextBlock != NULL) {
        nextBlock->prev = previousBlock;
    } else {
        blockList->tail = previousBlock;
    }
    return previousBlock;
}

void *func_02116b44(void *list, void *block, void *previous) {
    /* Insert a block after previous, or at the head when previous is NULL. */
    ExpHeapBlockList *blockList = (ExpHeapBlockList *)list;
    ExpHeapFreeBlock *insertedBlock = (ExpHeapFreeBlock *)block;
    ExpHeapFreeBlock *previousBlock = (ExpHeapFreeBlock *)previous;
    ExpHeapFreeBlock *nextBlock;
    insertedBlock->prev = previousBlock;
    if (previousBlock != NULL) {
        nextBlock = previousBlock->next;
        previousBlock->next = insertedBlock;
    } else {
        nextBlock = blockList->head;
        blockList->head = insertedBlock;
    }
    insertedBlock->next = nextBlock;
    if (nextBlock != NULL) {
        nextBlock->prev = insertedBlock;
    } else {
        blockList->tail = insertedBlock;
    }
    return insertedBlock;
}

/* Initialize a heap block header spanning the supplied memory region. */
void *func_02116b74(void *region, u16 signature) {
    ExpHeapRegion *bounds = (ExpHeapRegion *)region;
    ExpHeapFreeBlock *block = (ExpHeapFreeBlock *)bounds->start;
    u8 *end = bounds->end;
    block->signature = signature;
    block->attribute = 0;
    block->blockSize = (u32)(end - ((u8 *)block + EXP_HEAP_BLOCK_HEADER_SIZE));
    block->prev = NULL;
    block->next = NULL;
    return block;
}

extern void func_02116a5c(void *, u32, void *, void *, u16);
void *func_02116ba0(void *start, void *end, u16 options) {
    /* Initialize an expandable heap containing one free block and no allocations. */
    ExpHeapHeader *heap = (ExpHeapHeader *)start;
    ExpHeapRegion region;
    void *freeBlock;
    void *result;
    func_02116a5c(heap, EXP_HEAP_SIGNATURE, (u8 *)heap + EXP_HEAP_HEADER_SIZE, end, options);
    heap->groupId = 0;
    heap->allocationMode = heap->groupId & ~EXP_HEAP_BEST_FIT;
    region.start = heap->common.start;
    region.end = heap->common.end;
    freeBlock = func_02116b74(&region, EXP_HEAP_FREE_SIGNATURE);
    heap->freeHead = freeBlock;
    heap->freeTail = freeBlock;
    result = heap;
    heap->usedHead = 0;
    heap->usedTail = 0;
    return result;
}

extern void func_02116af0(void *, void *);
extern void *func_02116b1c(void *, void *);
extern void *func_02116b44(void *, void *, void *);
extern void *func_02116b74(void *, u16);
extern void func_02008e24(u32, void *, u32);
#pragma push
#pragma opt_propagation off
void *func_02116c10(void *expHeap, void *freeBlock, void *allocation, s32 size, u16 direction)
{
    /* Split a free region around the allocation and link its used-block header. */
    u8 *previousFree;
    u8 *header;
    Region leading;
    Region trailing;
    Region used;
    u8 *usedBlock;
    u8 *clearStart;
    u32 clearSize;
    u32 alignmentGap;
    u32 attributes;
    u32 groupId;
    func_02116af0(&leading, freeBlock);
    trailing.end = leading.end;
    header = ((u8 *) allocation) - EXP_HEAP_BLOCK_HEADER_SIZE;
    leading.end = header;
    trailing.start = (u8 *) (size + ((u32) allocation));
    previousFree = func_02116b1c(expHeap, freeBlock);
    if (((u32) (leading.end - leading.start)) >= EXP_HEAP_MIN_FREE_REGION)
    {
        previousFree = func_02116b44(expHeap, func_02116b74(&leading, EXP_HEAP_FREE_SIGNATURE), previousFree);
    }
    else
    {
        leading.end = leading.start;
    }
    if (((u32) (trailing.end - trailing.start)) >= EXP_HEAP_MIN_FREE_REGION)
    {
        previousFree = func_02116b44(expHeap, func_02116b74(&trailing, EXP_HEAP_FREE_SIGNATURE), previousFree);
    }
    else
    {
        trailing.start = trailing.end;
    }
    clearStart = leading.end;
    clearSize = trailing.start - leading.end;
    if (((u8) (*((u32 *) (((u8 *) expHeap) - 4)))) & 1)
    {
        func_02008e24(0, (void *) clearStart, (u32) clearSize);
    }
    used.start = header;
    used.end = trailing.start;
    usedBlock = func_02116b74(&used, EXP_HEAP_USED_SIGNATURE);
    attributes = *((u16 *) (usedBlock + 2));
    attributes = (attributes & (~EXP_HEAP_ALLOC_FROM_TAIL)) | ((direction & 1) << 15);
    *((u16 *) (usedBlock + 2)) = attributes;
    alignmentGap = (u16) (usedBlock - leading.end);
    *((u16 *) (usedBlock + 2)) = attributes & (~EXP_HEAP_ALIGNMENT_GAP_MASK);
    attributes = (*((u16 *) (usedBlock + 2))) | ((alignmentGap << 0x19) >> 0x11);
    *((u16 *) (usedBlock + 2)) = attributes;
    groupId = *((u16 *) (expHeap + 0x10)) & EXP_HEAP_GROUP_ID_MASK;
    attributes = (attributes & (~EXP_HEAP_GROUP_ID_MASK)) | groupId;
    *((u16 *) (usedBlock + 2)) = attributes;
    func_02116b44(((u8 *) expHeap) + 8, usedBlock, *((u32 *) (((u8 *) expHeap) + 0xc)));
    return allocation;
}
#pragma pop
/* Allocate from the heap head using first-fit or best-fit free-block selection. */
void *func_02116d7c(void *heap, u32 size, s32 alignment) {
    u8 *expHeap = (u8 *)heap + 0x24;
    const BOOL allocateFirstFit = (u16)(*(u16 *)(expHeap + 0x12) & 1) == 0;
    ExpHeapFreeBlock *freeBlock = NULL;
    ExpHeapFreeBlock *selectedBlock = NULL;
    u32 selectedSize = 0xFFFFFFFF;
    void *selectedMemory = NULL;
    alignment -= 1;
    for (freeBlock = *(ExpHeapFreeBlock **)expHeap; freeBlock != NULL; freeBlock = freeBlock->next) {
        void *const memory = (void *)(freeBlock + 1);
        void *const alignedMemory = (void *)((alignment + (u32)memory) & ~alignment);
        const u32 alignmentGap = (u32)alignedMemory - (u32)memory;
        if (freeBlock->blockSize >= size + alignmentGap && selectedSize > freeBlock->blockSize) {
            selectedBlock = freeBlock;
            selectedSize = freeBlock->blockSize;
            selectedMemory = alignedMemory;
            if (allocateFirstFit || selectedSize == size) {
                break;
            }
        }
    }
    if (selectedBlock == NULL) {
        return NULL;
    }
    return func_02116c10(expHeap, selectedBlock, selectedMemory, size, 0);
}

void *func_02116e30(void *heap, u32 size, s32 alignment)
{
  /* Find a fitting free block from the tail, then split it around the allocation. */
  u8 *expHeap = ((u8 *) heap) + EXP_HEAP_COMMON_HEADER_SIZE;
  const BOOL allocFirst = ((u16) ((*((u16 *) (expHeap + EXP_HEAP_ALLOCATION_MODE))) & EXP_HEAP_BEST_FIT)) == 0;
  ExpHeapFreeBlock *block = *((ExpHeapFreeBlock **) (expHeap + EXP_HEAP_FREE_LIST_TAIL));
  ExpHeapFreeBlock *found = NULL;
  u32 foundSize = 0xFFFFFFFF;
  void *foundMem = NULL;
  if (block != NULL)
  {
    alignment -= 1;
    alignment = ~alignment;
    do
    {
      int blockSize = block->blockSize;
      void * const blockMem = (void *) (block + 1);
      void * const alignedMem = (void *) (((blockSize + ((u32) blockMem)) - size) & alignment);
      const s32 alignmentOffset = (s32) (((u32) alignedMem) - ((u32) blockMem));
      if ((alignmentOffset >= 0) && (foundSize > blockSize))
      {
        found = block;
        foundSize = blockSize;
        foundMem = alignedMem;
        if (allocFirst || (foundSize == size))
        {
          break;
        }
      }
      block = block->prev;
    }
    while (block != NULL);
  }
  if (found == NULL)
  {
    return NULL;
  }
  return func_02116c10(expHeap, found, foundMem, size, 1);
}
