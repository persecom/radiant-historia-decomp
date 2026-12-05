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
/* Frame heaps append two allocation cursors and the saved-state list to the common header. */
enum FrameHeapHeaderConstants {
    FRAME_HEAP_SIGNATURE = 0x46524d48,
    FRAME_HEAP_HEADER_SIZE = 0x30
};
/* Select which end's allocations to discard. */
enum FrameHeapFreeMode {
    FRAME_HEAP_FREE_HEAD = 1,
    FRAME_HEAP_FREE_TAIL = 2
};
#endif
