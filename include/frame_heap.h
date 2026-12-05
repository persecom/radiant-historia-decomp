#ifndef FRAME_HEAP_H
#define FRAME_HEAP_H
#include "heap_header.h"

/* A snapshot is allocated at the head and restores the bounds preceding its allocation. */
typedef struct FrameHeapState {
    u32 tag;
    u8 *head;
    u8 *tail;
    struct FrameHeapState *next;
} FrameHeapState;

/* Allocation helpers receive the cursor block at heap + 0x24. */
enum FrameHeapCursorLayout {
    FRAME_HEAP_CURSOR_HEAD = 0, FRAME_HEAP_CURSOR_TAIL = 4,
    FRAME_HEAP_CURSOR_FLAGS = -4, FRAME_HEAP_CLEAR_ALLOCATIONS = 1
};
#endif
