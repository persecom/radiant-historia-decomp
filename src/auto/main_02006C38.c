/* 73 functions from 0x02006C38 to 0x02007C2C (main), found by ds-decomp. */
#include "common.h"
#include "thread_scheduler.h"

extern void func_02006e48(void);
extern void func_0200a56c(void);
extern void func_02006e90(void);
extern void func_02005ae0(void);
extern void func_02006fac(void);
extern void func_020057d0(void);
extern void func_02005a40(void);
extern void func_020075fc(void);
extern void func_020094a8(void);
extern void func_02007d18(void);
extern void func_0200835c(void);
extern void func_0200617c(void);
extern void func_020081fc(void);
extern void func_02011334(void);
extern void func_0200f858(void);
extern void func_0200e384(void);
extern void func_02006e1c(void);
extern u32 func_02006940(void);
extern u32 data_0215d058[2];
extern void (*data_02145bc0[])(u32);
extern u8 *data_0215d060[];
extern u32 data_0215d084[3];
extern u32 func_02008128(void);
extern void func_0200813c(u32);
extern void *func_02007250(void *, void *);
extern void *func_02007278(void *, void *);
extern void func_02007538(s32, u32);
extern void func_02006560(void *, u32);
extern u32 data_0215ce00[];
typedef struct UnkStruct_0215d128 {
    u16 unk00;
    u16 unk02;
    u32 unk04;
    u64 unk08;
} UnkStruct_0215d128;

extern u16 data_0215d124;
extern u16 data_0215d128;
extern u16 data_0215d138;
extern void func_020077f8(s32);
extern void func_0200789c(void);
extern void func_020057e8(u32, void (*)(void));
extern void func_020059b4(u32);
extern void func_02005944(u32, void (*)(void), u32);
extern void func_02007674(void);
extern u32 func_0200701c(s32);
extern void func_020071a0(s32, u32);
extern u32 func_020070fc(s32);
extern void func_020071b4(s32, u32);
extern void func_020075d4(s32, u32, s32);
void func_02006d34(u8 *, u8 *);
/* Release one lock count and wake waiters when the object becomes unlocked. */
void func_02006c38(u8 *lock, u32 requiredKind) {
    u32 interruptState = func_02008128();
    u32 released = 0;
    u32 currentThread = data_0215ce00[1];
    if (requiredKind != 0 && requiredKind != (*(volatile u32 *)(lock + OS_COUNTED_LOCK_STATE) & OS_COUNTED_LOCK_KIND_MASK)) {
        func_0200813c(interruptState);
        return;
    }
    switch (*(u32 *)(lock + OS_COUNTED_LOCK_STATE) & OS_COUNTED_LOCK_KIND_MASK) {
    case OS_COUNTED_LOCK_KIND_1:
    case OS_COUNTED_LOCK_KIND_3:
        if (*(u32 *)(lock + OS_COUNTED_LOCK_OWNER) == currentThread) {
            *(u32 *)(lock + OS_COUNTED_LOCK_STATE) = (*(u32 *)(lock + OS_COUNTED_LOCK_STATE) & OS_COUNTED_LOCK_KIND_MASK) | ((*(volatile u32 *)(lock + OS_COUNTED_LOCK_STATE) - 1) & ~OS_COUNTED_LOCK_KIND_MASK);
            if ((*(u32 *)(lock + OS_COUNTED_LOCK_STATE) & ~OS_COUNTED_LOCK_KIND_MASK) == 0) {
                released = 1;
            }
        }
        break;
    case OS_COUNTED_LOCK_KIND_2:
        *(u32 *)(lock + OS_COUNTED_LOCK_STATE) = (*(u32 *)(lock + OS_COUNTED_LOCK_STATE) & OS_COUNTED_LOCK_KIND_MASK) | ((*(u32 *)(lock + OS_COUNTED_LOCK_STATE) - 1) & ~OS_COUNTED_LOCK_KIND_MASK);
        if ((*(u32 *)(lock + OS_COUNTED_LOCK_STATE) & ~OS_COUNTED_LOCK_KIND_MASK) == 0) {
            released = 1;
        }
        break;
    default:
        func_0200813c(interruptState);
        return;
    }
    if (released != 0) {
        func_02006d34((u8 *)currentThread, lock);
        *(u32 *)(lock + OS_COUNTED_LOCK_OWNER) = 0;
        *(u32 *)(lock + OS_COUNTED_LOCK_STATE) &= ~OS_COUNTED_LOCK_KIND_MASK;
        func_02006560(lock, *(u32 *)(lock + OS_COUNTED_LOCK_STATE));
    }
    func_0200813c(interruptState);
}

/* Append a mutex to its owning thread's doubly linked mutex list. */
void func_02006d10(u8 *thread, u8 *mutex) {
    u8 *tail = *(u8 **)(thread + THREAD_OWNED_MUTEX_LIST + THREAD_QUEUE_TAIL_OFFSET);
    if (tail == NULL) {
        *(u8 **)(thread + THREAD_OWNED_MUTEX_LIST) = mutex;
    } else {
        *(u8 **)(tail + MUTEX_OWNED_NEXT) = mutex;
    }
    *(u8 **)(mutex + MUTEX_OWNED_PREVIOUS) = tail;
    *(u8 **)(mutex + MUTEX_OWNED_NEXT) = NULL;
    *(u8 **)(thread + THREAD_OWNED_MUTEX_LIST + THREAD_QUEUE_TAIL_OFFSET) = mutex;
}

void func_02006d34(u8 *thread, u8 *mutex) {
    /* Unlink a released mutex from its owning thread's mutex list. */
    u8 *next = *(u8 **)(mutex + MUTEX_OWNED_NEXT);
    u8 *prev = *(u8 **)(mutex + MUTEX_OWNED_PREVIOUS);
    if (next == NULL) {
        *(u8 **)(thread + THREAD_OWNED_MUTEX_LIST + THREAD_QUEUE_TAIL_OFFSET) = prev;
    } else {
        *(u8 **)(next + MUTEX_OWNED_PREVIOUS) = prev;
    }
    if (prev == NULL) {
        *(u8 **)(thread + THREAD_OWNED_MUTEX_LIST) = next;
    } else {
        *(u8 **)(prev + MUTEX_OWNED_NEXT) = next;
    }
}

void func_02006e1c(void) {
 volatile u32 *io=(volatile u32 *)0x04000000;
 u32 ime=io[0x82];
 u16 line;
 io[0x82]=(u32)io;
 do { line=*(volatile u16 *)((u8 *)io+6); } while(line);
 io[0x82]=ime;
}

void func_02006e3c(void) {
    func_02006e48();
}

/* Initialize ARM9 SDK services in dependency order, then synchronize to scanline zero. */
void func_02006e48(void) {
    func_0200a56c();
    func_02006e90();
    func_02005ae0();
    func_02006fac();
    func_020057d0();
    func_02005a40();
    func_020075fc();
    func_020094a8();
    func_02007d18();
    func_0200835c();
    func_0200617c();
    func_020081fc();
    func_02011334();
    func_0200f858();
    func_0200e384();
    func_02006e1c();
}

void func_02006e90(void) {
    /* Initialize the OS arena bounds once, leaving expansion memory disabled. */
    if (data_0215d058[0] != 0) {
        return;
    }
    data_0215d058[0] = 1;
    func_020071a0(0, func_0200701c(0));
    func_020071b4(0, func_020070fc(0));
    func_020071b4(2, 0);
    func_020071a0(2, 0);
    func_020071a0(3, func_0200701c(3));
    func_020071b4(3, func_020070fc(3));
    func_020071a0(4, func_0200701c(4));
    func_020071b4(4, func_020070fc(4));
    func_020071a0(5, func_0200701c(5));
    func_020071b4(5, func_020070fc(5));
    func_020071a0(6, func_0200701c(6));
    func_020071b4(6, func_020070fc(6));
}

/* Initialize the extended arena bounds and the main-memory protection region. */
void func_02006fac(void) {
    func_02006940();
    func_020071a0(OS_ARENA_MAINEX, func_0200701c(OS_ARENA_MAINEX));
    func_020071b4(OS_ARENA_MAINEX, func_020070fc(OS_ARENA_MAINEX));
    func_020075d4(1, 0x2000000, 0x2a);
}

u32 func_02006ff4(s32 arg0) {
    return ((u32 *)0x02fffdc4)[arg0];
}

u32 func_02007008(s32 arg0) {
    return ((u32 *)0x02fffda0)[arg0];
}

extern u8 data_027e0000[];
extern u8 SDK_SYS_STACKSIZE[];
extern u8 SDK_IRQ_STACKSIZE[];
u32 func_0200701c(s32 arenaId) {
    /* Return the initial low address for an ARM9 memory arena. */
    switch (arenaId) {
    case OS_ARENA_MAIN:
        return 0x023e0000;
    case OS_ARENA_MAINEX:
        if (data_0215d058[1] == 0) {
            return 0;
        }
        if ((func_02006940() & 0xf) == 1) {
            return 0;
        }
        return 0x02700000;
    case OS_ARENA_ITCM:
        return 0x02000000;
    case OS_ARENA_DTCM: {
        u32 arenaBase = (u32)data_027e0000;
        u32 irqStackBottom = arenaBase + 0x3f80 - (u32)SDK_IRQ_STACKSIZE;
        if ((s32)SDK_SYS_STACKSIZE == 0) {
            return (arenaBase < 0x027e0080) ? 0x027e0080 : arenaBase;
        } else if ((s32)SDK_SYS_STACKSIZE < 0) {
            return 0x027e0080 - (s32)SDK_SYS_STACKSIZE;
        } else {
            return irqStackBottom - (s32)SDK_SYS_STACKSIZE;
        }
    }
    case OS_ARENA_SHARED:
        return 0x02fff680;
    case OS_ARENA_WRAM_MAIN:
        return 0x037f8000;
    default:
        return 0;
    }
}

u32 func_020070fc(s32 arenaId) {
    /* Return the initial upper bound for an ARM9 memory arena. */
    switch (arenaId) {
    case OS_ARENA_MAIN:
        return 0x02178600;
    case OS_ARENA_MAINEX:
        if (data_0215d058[1] == 0) {
            return 0;
        }
        if ((func_02006940() & 0xf) == 1) {
            return 0;
        }
        return 0x023e0000;
    case OS_ARENA_ITCM:
        return 0x01ff8540;
    case OS_ARENA_DTCM:
        return 0x027e0080;
    case OS_ARENA_SHARED:
        return 0x02fff000;
    case OS_ARENA_WRAM_MAIN:
        return 0x037f8000;
    default:
        return 0;
    }
}

void func_020071a0(s32 arg0, u32 arg1) {
    ((u32 *)0x02fffdc4)[arg0] = arg1;
}

void func_020071b4(s32 arg0, u32 arg1) {
    ((u32 *)0x02fffda0)[arg0] = arg1;
}

u32 func_020071c8(s32 arenaId, u32 byteCount, u32 alignment) {
    /* Allocate aligned storage from the low end of an arena, leaving it unchanged on failure. */
    u32 lowAddress = func_02007008(arenaId);
    u32 alignedAddress;
    u32 nextLowAddress;
    if (lowAddress == 0) {
        return 0;
    }
    alignedAddress = (lowAddress + alignment - 1) & ~(alignment - 1);
    nextLowAddress = alignedAddress + byteCount;
    nextLowAddress = (nextLowAddress + alignment - 1) & ~(alignment - 1);
    if (nextLowAddress > func_02006ff4(arenaId)) {
        return 0;
    }
    func_020071b4(arenaId, nextLowAddress);
    return alignedAddress;
}

void *func_02007234(void *arg0, void *arg1) {
    *(void **)((u8 *)arg1 + 4) = arg0;
    *(void **)arg1 = NULL;
    if (arg0 != NULL) {
        *(void **)arg0 = arg1;
    }
    return arg1;
}

void *func_02007250(void *listHead, void *cell) {
    /* Unlink a heap cell and return the possibly updated list head. */
    if (*(void **)((u8 *)cell + ARENA_HEAP_CELL_NEXT) != NULL) {
        *(void **)(*(void **)((u8 *)cell + ARENA_HEAP_CELL_NEXT)) = *(void **)cell;
    }
    if (*(void **)cell == NULL) {
        return *(void **)((u8 *)cell + ARENA_HEAP_CELL_NEXT);
    }
    *(void **)((u8 *)*(void **)cell + ARENA_HEAP_CELL_NEXT) = *(void **)((u8 *)cell + ARENA_HEAP_CELL_NEXT);
    return listHead;
}

void *func_02007278(void *head, void *releasedCell) {
    u8 *previous = NULL;
    u8 *next = (u8 *)head;
    u32 cellSize;
    u32 *previousSize;

    /* Insert a released heap cell by address and coalesce adjacent free cells. */
    if (head != NULL) {
        while (1) {
            if ((u32)releasedCell <= (u32)next) break;
            previous = next;
            next = *(u8 **)(next + ARENA_HEAP_CELL_NEXT);
            if (next == NULL) break;
        }
    }
    *(u8 **)releasedCell = previous;
    *(u8 **)((u8 *)releasedCell + ARENA_HEAP_CELL_NEXT) = next;
    if (next != NULL) {
        *(u8 **)next = releasedCell;
        cellSize = *(u32 *)((u8 *)releasedCell + ARENA_HEAP_CELL_SIZE);
        if ((u8 *)releasedCell + cellSize == next) {
            cellSize += *(u32 *)(next + ARENA_HEAP_CELL_SIZE);
            *(u32 *)((u8 *)releasedCell + ARENA_HEAP_CELL_SIZE) = cellSize;
            next = *(u8 **)(next + ARENA_HEAP_CELL_NEXT);
            *(u8 **)((u8 *)releasedCell + ARENA_HEAP_CELL_NEXT) = next;
            if (next != NULL) *(u8 **)next = releasedCell;
        }
    }
    if (previous == NULL) goto ret_new;
    *(u8 **)(previous + ARENA_HEAP_CELL_NEXT) = releasedCell;
    previousSize = (u32 *)(previous + ARENA_HEAP_CELL_SIZE);
    if ((u8 *)previous + *previousSize != releasedCell) return head;
    *previousSize = *previousSize + *(u32 *)((u8 *)releasedCell + ARENA_HEAP_CELL_SIZE);
    *(u8 **)(previous + ARENA_HEAP_CELL_NEXT) = next;
    if (next != NULL) *(u8 **)next = previous;
    return head;
ret_new:
    return releasedCell;
}

/* Allocate the first fitting heap cell, splitting usable free space while interrupts are disabled. */
void *func_02007320(s32 arena, s32 heap, u32 size) {
    u8 *descriptor;
    u8 *cell;
    u8 *splitCell;
    s32 remainingSize;
    u32 interruptState = func_02008128();
    u8 *arenaInfo = data_0215d060[arena];

    if (arenaInfo == NULL) {
        func_0200813c(interruptState);
        return NULL;
    }

    if (heap < 0) {
        heap = *(s32 *)arenaInfo;
    }

    descriptor = *(u8 **)(arenaInfo + ARENA_HEAP_DESCRIPTORS) + heap * ARENA_HEAP_DESCRIPTOR_SIZE;
    size = (size + ARENA_HEAP_ALLOCATION_ROUNDUP) & ~ARENA_HEAP_ALIGNMENT_MASK;

    for (cell = *(u8 **)(descriptor + ARENA_HEAP_FREE_LIST); cell != NULL; cell = *(u8 **)(cell + ARENA_HEAP_CELL_NEXT)) {
        if ((s32)size <= *(s32 *)(cell + ARENA_HEAP_CELL_SIZE)) {
            break;
        }
    }

    if (cell == NULL) {
        func_0200813c(interruptState);
        return NULL;
    }

    remainingSize = *(s32 *)(cell + ARENA_HEAP_CELL_SIZE) - size;
    if ((u32)remainingSize < ARENA_HEAP_MIN_SPLIT) {
        *(void **)(descriptor + ARENA_HEAP_FREE_LIST) = func_02007250(*(void **)(descriptor + ARENA_HEAP_FREE_LIST), cell);
    } else {
        *(u32 *)(cell + ARENA_HEAP_CELL_SIZE) = size;
        splitCell = cell + size;
        *(s32 *)(splitCell + ARENA_HEAP_CELL_SIZE) = remainingSize;
        *(void **)splitCell = *(void **)cell;
        *(void **)(splitCell + ARENA_HEAP_CELL_NEXT) = *(void **)(cell + ARENA_HEAP_CELL_NEXT);
        if (*(void **)(splitCell + ARENA_HEAP_CELL_NEXT) != NULL) {
            *(void **)*(void **)(splitCell + ARENA_HEAP_CELL_NEXT) = splitCell;
        }
        if (*(void **)splitCell != NULL) {
            *(void **)((u8 *)*(void **)splitCell + ARENA_HEAP_CELL_NEXT) = splitCell;
        } else {
            *(void **)(descriptor + ARENA_HEAP_FREE_LIST) = splitCell;
        }
    }

    *(void **)(descriptor + ARENA_HEAP_ALLOCATED_LIST) = func_02007234(*(void **)(descriptor + ARENA_HEAP_ALLOCATED_LIST), cell);
    func_0200813c(interruptState);
    return cell + ARENA_HEAP_CELL_HEADER;
}

/* Return an allocation to its arena heap and coalesce it with adjacent free cells. */
void func_02007428(s32 arenaId, s32 heapId, void *allocation) {
    u8 *arena;
    u8 *heap;
    u8 *cell;
    u32 interruptState = func_02008128();
    arena = data_0215d060[arenaId];
    if (heapId < 0) {
        heapId = *(s32 *)(arena + ARENA_HEAP_CURRENT);
    }
    heap = *(u8 **)(arena + ARENA_HEAP_DESCRIPTORS) + heapId * 0xc;
    cell = (u8 *)allocation - ARENA_HEAP_CELL_HEADER;
    *(void **)(heap + ARENA_HEAP_ALLOCATED_LIST) = func_02007250(*(void **)(heap + ARENA_HEAP_ALLOCATED_LIST), cell);
    *(void **)(heap + ARENA_HEAP_FREE_LIST) = func_02007278(*(void **)(heap + ARENA_HEAP_FREE_LIST), cell);
    func_0200813c(interruptState);
}

void func_02007538(s32 arg0, u32 arg1) {
    data_02145bc0[arg0](arg1);
}

/* Align the region base to its encoded size and enable the MPU protection region. */
void func_020075d4(s32 region, u32 baseAddress, s32 sizeEncoding) {
    u32 baseMask = (u32)(OS_PROTECTION_REGION_BASE_MASK) << ((u32)(sizeEncoding - OS_PROTECTION_REGION_4KB) >> 1);
    func_02007538(region, sizeEncoding | (baseAddress & baseMask) | OS_PROTECTION_REGION_ENABLE);
}

void func_020075fc(void)
{
    /* Preserve a debugger exception handler, or install the SDK exception handler in both mirrors. */
    s32 isDebuggerHandler = 0;
    u32 handler = *(u32 *)0x02fffd9c;
    data_0215d084[2] = handler;
    if ((handler >= 0x02600000) && (handler < 0x02800000)) {
        isDebuggerHandler = 1;
    }
    if (!isDebuggerHandler) {
        handler = 0;
    }
    data_0215d084[0] = handler;
    if (handler == 0) {
        u32 *exceptionVector = (u32 *)0x02fffd9c;
        *exceptionVector = (u32)func_02007674;
        *(u32 *)((u32)exceptionVector & ~0x800000) = (u32)func_02007674;
    }
    data_0215d084[3] = 0;
}

extern u32 data_0215d084[3];
u32 func_02007664(void) {
    return data_0215d084[2];
}

extern void func_020076fc(s32);
extern void func_0200777c(void);
