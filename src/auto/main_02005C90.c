/* 59 functions from 0x02005C90 to 0x02006C38 (main), found by ds-decomp. */
#include "common.h"
#include "thread_scheduler.h"
extern u8 data_0215ce04[], data_0215d058[], data_027e0000[];
extern u32 data_0215ced0[];
extern u8 SDK_SYS_STACKSIZE[], SDK_IRQ_STACKSIZE[];
static inline u32 thread_stack_top(void) { return (u32)data_027e0000+0x3f80-(u32)SDK_IRQ_STACKSIZE; }
static inline u32 thread_stack_bottom(void) {
 s32 size=(s32)SDK_SYS_STACKSIZE;
 return (size<=0?0x027e0080:thread_stack_top())-size;
}
extern void func_020067c8(void);
extern s32 func_020067a0(s32);
void func_020062d8(u8 *, void (*)(void *), void *, u8 *, u32, u32);

extern u32 func_02008154(void);
extern s32 func_02005c80(u16, void *, void *);
extern void func_02005dd8(void);
extern u32 func_02008128(void);
extern s32 func_02009148(u16, void *);
extern void func_02008168(u32);
extern void func_0200813c(u32);
extern void func_02012e3c(void);
extern void func_02005d70(void);
extern s32 func_02005c0c(u16, void *, void (*)(void), BOOL);
extern s32 func_02005d0c(u16);
extern void func_02005ea8(s32, const char *, char *);
extern u32 data_0215cde4[];
extern u32 data_0215ce00[];
extern u8 *func_020065f0(void);
extern void func_02007a78(u32 *);
extern void func_02007bb0(void *, u64, void (*)(void *), void **);
extern u16 func_020081e0(void);
extern u32 data_0213e508[];
extern u8 data_0215ce10[];
void func_02006780(void *);
/* Try to acquire a lock word with IRQs (and optionally FIQs) masked, then record its owner. */
s32 func_02005c90(u16 lockID, void *lockWord, void (*onAcquire)(void), BOOL maskFiq) {
    u32 savedInterruptMask;
    s32 previousLock;
    if (maskFiq) {
        savedInterruptMask = func_02008154();
    } else {
        savedInterruptMask = func_02008128();
    }
    previousLock = func_02009148(lockID, lockWord);
    if (previousLock == 0) {
        if (onAcquire != NULL) {
            onAcquire();
        }
        *(u16 *)((u8 *)lockWord + OS_LOCK_WORD_OWNER_OFFSET) = lockID;
    }
    if (maskFiq) {
        func_02008168(savedInterruptMask);
    } else {
        func_0200813c(savedInterruptMask);
    }
    return previousLock;
}

s32 func_02005cfc(u16 arg0, void *arg1, void *arg2) {
    return func_02005c90(arg0, arg1, (void (*)(void))arg2, 0);
}

s32 func_02005d0c(u16 lockId) {
    /* Release the cartridge lock and return cartridge-bus ownership to ARM7. */
    return func_02005c0c(lockId, (void *)OS_CARTRIDGE_LOCK_ADDRESS, func_02005d70, OS_LOCK_MASK_IRQ_AND_FIQ);
}

extern void func_020063e8(void *, s32);
extern u32 data_02145bb8[2];
extern u32 func_02006974(void);
extern void func_02006844();

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC_0 : 24;
    u32 unkC_24 : 8;
} Unk6AD8;

typedef struct {
    u32 unk0[2];
    u32 unk8[2];
    void **msgArray;
    s32 msgCount;
    s32 firstIndex;
    s32 usedCount;
} Unk69A4;
extern void func_020068fc(void *);
extern s32 func_020067d8(void);
extern void func_02006b5c(void *);
extern void func_02006560(void *, u32);
extern s32 func_02006808(void);
extern void func_02008414(void);
extern void func_02006478();
extern void func_02006510(void *);
extern void func_020060b8(void);
s32 func_02005d2c(u16 arg0) {
    s32 (*fp)(u16) = func_02005d0c;
    return fp(arg0);
}

extern void func_02005d58(void);
extern s32 func_02005d38(u16);
/* Try to lock the cartridge bus and switch ownership to ARM9 on success. */
s32 func_02005d38(u16 lockID) {
    return func_02005c90(lockID, (void *)OS_CARTRIDGE_LOCK_ADDRESS, func_02005d58, 1);
}

void func_02005d58(void) {
    *(volatile u16 *)0x04000204 &= ~0x80;
}

void func_02005d70(void) {
    *(volatile u16 *)0x04000204 |= 0x80;
}

s32 func_02005d88(u16 arg0) {
    return func_02005c80(arg0, (void *)0x02ffffe0, func_02005dd8);
}

extern s32 func_02005cfc(u16, void *, void *);
extern void func_02005dc0(void);
s32 func_02005da4(u16 arg0) {
    return func_02005cfc(arg0, (void *)0x02ffffe0, func_02005dc0);
}

void func_02005dc0(void) {
    *(volatile u16 *)0x04000204 &= ~0x800;
}

void func_02005dd8(void) {
    *(volatile u16 *)0x04000204 |= 0x800;
}

u16 func_02005df0(u8 *arg0) {
    return *(u16 *)(arg0 + 4);
}

s32 func_02005df8(void) {
volatile u32 *p=(volatile u32 *)0x02ffffb0;
u32 lz=__clz(*p);
s32 id;
if(lz!=32) id=0x40;
else {++p;lz=__clz(*p);if(lz==32)return -3;id=0x60;}
id+=lz;
{u32 mask=0x80000000U>>lz;u32 bits=*p;*p=bits&~mask;}
return id;
}

void func_02005e50(s32 id) {
    volatile u32 *p = (volatile u32 *)0x02ffffb0;
    if (id >= 0x60) {
        p++;
        id -= 0x60;
    } else {
        id -= 0x40;
    }
    *p |= (0x80000000U >> id);
}

/* Format a string into the destination using the caller's variadic arguments. */
void func_02005e80(s32 destination, const char *format, ...) {
    char *arguments = (char *)((u32)&format & ~3) + 4;
    func_02005ea8(destination, format, arguments);
}

extern void func_02005ec0(void);
void func_02005ea8(s32 arg0, const char *arg1, char *arg2) {
    ((void (*)(s32, s32, const char *, char *))func_02005ec0)(arg0, 0x7fffffff, arg1, arg2);
}

void func_02005ec0(void) {
    func_02012e3c();
}

u32 func_02005ecc(void) {
    return ++data_0215cde4[6];
}

/* Insert a thread into a wait queue in ascending priority order, preserving equal-priority order. */
void func_02005ee4(void **queue, u8 *thread) {
    u8 *node = (u8 *)queue[THREAD_QUEUE_HEAD];
    while (node != NULL && *(u32 *)(node + THREAD_WAIT_PRIORITY) <= *(u32 *)(thread + THREAD_WAIT_PRIORITY)) {
        if (node == thread) {
            return;
        }
        node = *(u8 **)(node + THREAD_WAIT_NEXT);
    }
    if (node == NULL) {
        u8 *tail = (u8 *)queue[THREAD_QUEUE_TAIL];
        if (tail == NULL) {
            queue[THREAD_QUEUE_HEAD] = thread;
        } else {
            *(u8 **)(tail + THREAD_WAIT_NEXT) = thread;
        }
        *(u8 **)(thread + THREAD_WAIT_PREVIOUS) = tail;
        *(u8 **)(thread + THREAD_WAIT_NEXT) = NULL;
        queue[THREAD_QUEUE_TAIL] = thread;
    } else {
        u8 *previous = *(u8 **)(node + THREAD_WAIT_PREVIOUS);
        if (previous == NULL) {
            queue[THREAD_QUEUE_HEAD] = thread;
        } else {
            *(u8 **)(previous + THREAD_WAIT_NEXT) = thread;
        }
        *(u8 **)(thread + THREAD_WAIT_PREVIOUS) = previous;
        *(u8 **)(thread + THREAD_WAIT_NEXT) = node;
        *(u8 **)(node + THREAD_WAIT_PREVIOUS) = thread;
    }
}

/* Remove and return the head thread from a wait queue. */
void *func_02005f5c(void **queue) {
    void *thread = queue[0];
    if (thread != NULL) {
        void *nextThread = *(void **)((u8 *)thread + OS_THREAD_QUEUE_NEXT);
        queue[0] = nextThread;
        if (nextThread != NULL) {
            *(void **)((u8 *)nextThread + OS_THREAD_QUEUE_PREV) = NULL;
        } else {
            queue[1] = NULL;
            *(void **)((u8 *)thread + OS_THREAD_QUEUE) = NULL;
        }
    }
    return thread;
}

/* Unlink a thread from a wait queue, returning NULL when it is absent. */
void *func_02005f90(void **queue, void *thread) {
    void *current = queue[THREAD_QUEUE_HEAD];
    while (current != NULL) {
        void *next = *(void **)((u8 *)current + THREAD_WAIT_NEXT);
        if (current == thread) {
            void *previous = *(void **)((u8 *)current + THREAD_WAIT_PREVIOUS);
            if (queue[THREAD_QUEUE_HEAD] == current) {
                queue[THREAD_QUEUE_HEAD] = next;
            } else {
                *(void **)((u8 *)previous + THREAD_WAIT_NEXT) = next;
            }
            if (queue[THREAD_QUEUE_TAIL] == current) {
                queue[THREAD_QUEUE_TAIL] = previous;
            } else {
                *(void **)((u8 *)next + THREAD_WAIT_PREVIOUS) = previous;
            }
            break;
        }
        current = next;
    }
    return current;
}

void *func_02005fe4(void **ownedMutexes) {
    /* Remove and return the first mutex owned by a thread. */
    void *mutex = ownedMutexes[0];
    if (mutex != NULL) {
        void *nextMutex = *(void **)((u8 *)mutex + MUTEX_OWNED_NEXT);
        ownedMutexes[0] = nextMutex;
        if (nextMutex != NULL) {
            *(void **)((u8 *)nextMutex + MUTEX_OWNED_PREVIOUS) = NULL;
        } else {
            ownedMutexes[1] = NULL;
        }
    }
    return mutex;
}

/* Insert a thread into the scheduler list before threads of equal or lower priority. */
void func_02006014(void *thread) {
    void *current;
    void *previous = NULL;
    void *head = (void *)data_0215cde4[THREAD_SCHEDULER_ALL_LIST_HEAD];

    current = head;
    while (current != NULL && *(u32 *)((u8 *)current + THREAD_WAIT_PRIORITY) < *(u32 *)((u8 *)thread + THREAD_WAIT_PRIORITY)) {
        previous = current;
        current = *(void **)((u8 *)current + THREAD_ALL_LIST_NEXT);
    }

    if (previous == NULL) {
        *(void **)((u8 *)thread + THREAD_ALL_LIST_NEXT) = head;
        data_0215cde4[THREAD_SCHEDULER_ALL_LIST_HEAD] = (u32)thread;
    } else {
        *(void **)((u8 *)thread + THREAD_ALL_LIST_NEXT) = *(void **)((u8 *)previous + THREAD_ALL_LIST_NEXT);
        *(void **)((u8 *)previous + THREAD_ALL_LIST_NEXT) = thread;
    }
}

void func_02006070(u8 *thread) {
    /* Unlink a thread from the scheduler's list of all threads. */
    u8 *previousThread = NULL;
    u8 *currentThread = (u8 *)data_0215cde4[THREAD_SCHEDULER_ALL_LIST_HEAD];

    while (currentThread != NULL && currentThread != thread) {
        previousThread = currentThread;
        currentThread = *(u8 **)(currentThread + OS_THREAD_NEXT);
    }

    if (previousThread == NULL) {
        data_0215cde4[THREAD_SCHEDULER_ALL_LIST_HEAD] = (u32)*(u8 **)(thread + OS_THREAD_NEXT);
    } else {
        *(u8 **)(previousThread + OS_THREAD_NEXT) = *(u8 **)(thread + OS_THREAD_NEXT);
    }
}

extern u32 func_0200818c(void);
extern s32 func_020068b0(void *);
/* Switch to the first runnable thread unless scheduling is disabled or deferred. */
void func_020060b8(void) {
    u32 *schedulerFlags;
    u8 *currentThread;
    u8 *nextThread;
    void (*switchCallback)(void *, void *);
    if (data_0215cde4[1] != 0) {
        return;
    }
    schedulerFlags = data_0215ce00;
    if (*(u16 *)((u8 *)data_0215cde4 + 0x1e) != 0 || func_0200818c() == ARM_PROCESSOR_MODE_IRQ) {
        *(u16 *)schedulerFlags = 1;
        return;
    }
    currentThread = *(u8 **)data_0215cde4[2];
    nextThread = func_020065f0();
    if (currentThread == nextThread || nextThread == NULL) {
        return;
    }
    if (*(u32 *)(currentThread + THREAD_CONTEXT_STATE_OFFSET) != THREAD_STATE_TERMINATED) {
        if (func_020068b0(currentThread) != 0) {
            return;
        }
    }
    switchCallback = (void (*)(void *, void *))data_0215cde4[0];
    if (switchCallback != NULL) {
        switchCallback(currentThread, nextThread);
    }
    switchCallback = (void (*)(void *, void *))schedulerFlags[3];
    if (switchCallback != NULL) {
        switchCallback(currentThread, nextThread);
    }
    data_0215cde4[8] = (u32)nextThread;
    func_020068fc(nextThread);
}

#pragma push
#pragma optimization_level 3
void func_0200617c(void) {
 u32 end,start; s32 size;
 if(((volatile u32 *)data_0215cde4)[3]) return;
 ((volatile u32 *)data_0215cde4)[3]=1;
 ((volatile u32 *)data_0215cde4)[2]=(u32)data_0215ce04;
 
 *(volatile u32 *)((u8 *)data_0215ced0+0x70)=16; *(volatile u32 *)((u8 *)data_0215ced0+0x6c)=0;
 *(volatile u32 *)((u8 *)data_0215ced0+0x64)=1; *(volatile u32 *)((u8 *)data_0215ced0+0x68)=0; *(volatile u32 *)((u8 *)data_0215ced0+0x74)=0;
 ((volatile u32 *)data_0215cde4)[9]=(u32)data_0215ced0; ((volatile u32 *)data_0215cde4)[8]=(u32)data_0215ced0;
 size=(s32)SDK_SYS_STACKSIZE;
 if(size<=0) start=(u32)((u8 *)0x027e0080-size);
 else start=((u32)data_027e0000+0x3f80)-(u32)SDK_IRQ_STACKSIZE-size;
 end=((u32)data_027e0000+0x3f80)-(u32)SDK_IRQ_STACKSIZE;
 *(volatile u32 *)((u8 *)data_0215ced0+0x94)=end; *(volatile u32 *)((u8 *)data_0215ced0+0x90)=start; *(volatile u32 *)((u8 *)data_0215ced0+0x98)=0;
 *(u32 *)(end-8)=0xfddb597d;
 **(u32 **)((u8 *)data_0215ced0+0x90)=0x7bf9dd5b;
 *(volatile u32 *)((u8 *)data_0215ced0+0xa0)=0; *(volatile u32 *)((u8 *)data_0215ced0+0x9c)=0;
 *(volatile u16 *)((u8 *)data_0215cde4+0x1c)=0; *(volatile u16 *)((u8 *)data_0215cde4+0x1e)=0;
 *(u32 *)0x02ffffa0=(u32)data_0215ce00;
 func_020067a0(0);
 func_020062d8(data_0215ce10,(void (*)(void *))func_020067c8,0,data_0215d058,200,31);
 *(u32 *)(data_0215ce10+0x70)=32;
 *(u32 *)(data_0215ce10+0x64)=1;
}
#pragma pop
extern u32 data_0215cdf0[4];
extern s32 func_02005c80(u16, void *, void *);
extern void func_02005dd8(void);
u32 func_020062c8(void) {
    return data_0215cdf0[0];
}

extern u32 func_02005ecc(void);
extern void func_02006014(void *);
extern void func_020063c8(void);
extern void func_02008e24(u8, void *, u32);
extern void func_0200683c(u8 *, u32);
/* Initialize a suspended thread, its entry context, and guarded stack. */
void func_020062d8(u8 *thread, void (*entry)(void *), void *argument, u8 *stackBottom, u32 stackSize, u32 priority) {
    u32 interruptState = func_02008128();
    u8 *stackTop;
    *(u32 *)(thread + OS_THREAD_ID) = func_02005ecc();
    *(u32 *)(thread + OS_THREAD_PRIORITY) = priority;
    *(u32 *)(thread + OS_THREAD_STATE) = 0;
    *(u32 *)(thread + OS_THREAD_SUSPEND_COUNT) = 0;
    func_02006014(thread);
    *(u8 **)(thread + OS_THREAD_STACK_BOTTOM) = stackBottom;
    *(u32 *)(thread + OS_THREAD_STACK_WARNING) = 0;
    stackTop = stackBottom - stackSize;
    *(u8 **)(thread + OS_THREAD_STACK_TOP) = stackTop;
    *(u32 *)(stackBottom - 8) = OS_THREAD_STACK_BOTTOM_MAGIC;
    **(u32 **)(thread + OS_THREAD_STACK_TOP) = OS_THREAD_STACK_TOP_MAGIC;
    *(u32 *)(thread + OS_THREAD_JOIN_TAIL) = 0;
    *(u32 *)(thread + OS_THREAD_JOIN_HEAD) = 0;
    func_02006844(thread, entry, stackBottom - 8);
    *(void **)(thread + OS_THREAD_ARGUMENT) = argument;
    *(void (**)(void))(thread + OS_THREAD_RETURN) = func_020063c8;
    func_02008e24(0, stackTop + 4, stackSize - 0xc);
    *(u32 *)(thread + OS_THREAD_MUTEX_HEAD) = 0;
    *(u32 *)(thread + OS_THREAD_MUTEX_TAIL) = 0;
    *(u32 *)(thread + OS_THREAD_MUTEX) = 0;
    func_0200683c(thread, 0);
    *(u32 *)(thread + OS_THREAD_QUEUE) = 0;
    *(u32 *)(thread + OS_THREAD_QUEUE_NEXT) = 0;
    *(u32 *)(thread + OS_THREAD_QUEUE_PREV) = 0;
    func_02008e24(0, thread + OS_THREAD_SPECIFIC, 0xc);
    *(u32 *)(thread + OS_THREAD_SLEEP_ALARM) = 0;
    func_0200813c(interruptState);
}

/* Disable IRQs and exit the current thread with a zero exit value. */
void func_020063c8(void) {
    func_02008128();
    func_020063e8((void *)data_0215cde4[THREAD_SCHEDULER_CURRENT_THREAD], 0);
}

extern void func_02006440(void *);
extern void func_0200661c(void);
void func_020063e8(void *threadContext, s32 exitValue) {
    /* Run thread exit cleanup directly or through a restored context with IRQs disabled. */
    u8 *context = (u8 *)threadContext;
    if (data_0215cde4[5] != 0) {
        func_02006844(context, func_02006440);
        *(u32 *)context = *(u32 *)context | ARM_CONTEXT_IRQ_DISABLED;
        *(u32 *)(context + OS_THREAD_ARGUMENT) = (u32)exitValue;
        *(u32 *)(context + OS_THREAD_STATE) = THREAD_STATE_READY;
        func_020068fc(context);
    } else {
        func_02006440((void *)(u32)exitValue);
    }
}

/* Run the current thread's one-shot exit destructor, then terminate the thread. */
void func_02006440(void *exitArgument) {
    u8 **currentThreadSlot = (u8 **)data_0215cde4[THREAD_SCHEDULER_CURRENT_THREAD_POINTER];
    u8 *thread = *currentThreadSlot;
    void (*destructor)(void *) = *(void (**)(void *))(thread + THREAD_EXIT_DESTRUCTOR);
    if (destructor != NULL) {
        *(void (**)(void *))(thread + THREAD_EXIT_DESTRUCTOR) = NULL;
        destructor(exitArgument);
        func_02008128();
    }
    func_02006478();
}

/* Terminate the current thread, release its mutexes, and wake threads waiting to join it. */
void func_02006478(void) {
    u8 *thread = *(u8 **)data_0215cde4[THREAD_SCHEDULER_CURRENT_THREAD_POINTER];
    func_020067d8();
    func_02006b5c(thread);
    {
        void *waitQueue = *(void **)(thread + THREAD_WAIT_QUEUE);
        if (waitQueue != NULL) {
            func_02005f90(waitQueue, thread);
        }
    }
    func_02006070(thread);
    *(u32 *)(thread + THREAD_CONTEXT_STATE_OFFSET) = THREAD_STATE_TERMINATED;
    func_02006560(thread + OS_THREAD_JOIN_HEAD, THREAD_STATE_TERMINATED);
    func_02006808();
    func_0200661c();
    func_02008414();
}

/* Wait until the target thread terminates, sleeping on its join queue. */
void func_020064d4(u8 *thread) {
    u32 savedInterrupts = func_02008128();
    while (*(u32 *)(thread + THREAD_CONTEXT_STATE_OFFSET) != THREAD_STATE_TERMINATED) {
        func_02006510(thread + OS_THREAD_JOIN_HEAD);
    }
    func_0200813c(savedInterrupts);
}

void func_02006510(void *waitQueue) {
    /* Suspend the current thread, optionally inserting it into a priority-ordered wait queue. */
    u32 interruptState = func_02008128();
    u8 *currentThread = *(u8 **)data_0215cde4[THREAD_SCHEDULER_CURRENT_THREAD_POINTER];
    if (waitQueue != NULL) {
        *(void **)(currentThread + THREAD_WAIT_QUEUE) = waitQueue;
        func_02005ee4(waitQueue, currentThread);
    }
    *(u32 *)(currentThread + THREAD_CONTEXT_STATE_OFFSET) = THREAD_STATE_WAITING;
    func_020060b8();
    func_0200813c(interruptState);
}

/* Wake every thread on the wait queue, clear its queue links, and reschedule. */
void func_02006560(void *waitQueue, u32 unused) {
    u32 interruptState = func_02008128();
    u8 **head = (u8 **)waitQueue;
    if (*head != NULL) {
        while (*head != NULL) {
            u8 *thread = (u8 *)func_02005f5c(waitQueue);
            *(u32 *)(thread + THREAD_CONTEXT_STATE_OFFSET) = THREAD_STATE_READY;
            *(u32 *)(thread + THREAD_WAIT_QUEUE) = 0;
            *(u32 *)(thread + THREAD_WAIT_NEXT) = 0;
            *(u32 *)(thread + THREAD_WAIT_PREVIOUS) = 0;
        }
        *(u32 *)((u8 *)waitQueue + THREAD_QUEUE_TAIL_OFFSET) = 0;
        *head = NULL;
        func_020060b8();
    }
    func_0200813c(interruptState);
}

/* Mark a thread ready and reschedule while interrupts are masked. */
void func_020065c8(void *thread) {
    u32 savedInterruptMask = func_02008128();
    *(u32 *)((u8 *)thread + THREAD_CONTEXT_STATE_OFFSET) = THREAD_STATE_READY;
    func_020060b8();
    func_0200813c(savedInterruptMask);
}

u8 *func_020065f0(void) {
    /* Select the first ready thread from the scheduler's priority-ordered list. */
    u8 *thread = (u8 *)data_0215cde4[THREAD_SCHEDULER_ALL_LIST_HEAD];
    while (thread != NULL && *(u32 *)(thread + THREAD_CONTEXT_STATE_OFFSET) != THREAD_STATE_READY) {
        thread = *(u8 **)(thread + THREAD_ALL_LIST_NEXT);
    }
    return thread;
}

extern void func_020060b8(void);
void func_0200661c(void) {
    u32 r4 = func_02008128();
    func_020060b8();
    func_0200813c(r4);
}

/* Change a non-idle thread's priority, reinsert it in priority order, and reschedule. */
s32 func_02006638(void *thread, s32 priority) {
    u8 *current = (u8 *)data_0215cde4[9];
    u8 *previous = NULL;
    u32 interruptState = func_02008128();
    while (current != NULL && current != thread) {
        previous = current;
        current = *(u8 **)(current + OS_THREAD_NEXT);
    }
    if (current == NULL || current == (u8 *)data_0215ce10) {
        func_0200813c(interruptState);
        return 0;
    }
    if (*(u32 *)(current + OS_THREAD_PRIORITY) != priority) {
        if (previous == NULL) {
            data_0215cde4[9] = *(u32 *)(thread + OS_THREAD_NEXT);
        } else {
            *(u32 *)(previous + OS_THREAD_NEXT) = *(u32 *)(thread + OS_THREAD_NEXT);
        }
        *(u32 *)(thread + OS_THREAD_PRIORITY) = priority;
        func_02006014(thread);
        func_020060b8();
    }
    func_0200813c(interruptState);
    return 1;
}

/* Sleep the current thread until a one-shot alarm expires after the requested milliseconds. */
void func_020066e0(u32 milliseconds) {
    u32 alarm[THREAD_SLEEP_ALARM_WORDS];
    void *sleepingThread;
    func_02007a78(alarm);
    sleepingThread = *(void **)data_0215cde4[THREAD_SCHEDULER_CURRENT_THREAD_POINTER];
    u32 savedInterrupts = func_02008128();
    *(u32 *)((u8 *)sleepingThread + THREAD_SLEEP_ALARM_OFFSET) = (u32)alarm;
    func_02007bb0(alarm, (u64)milliseconds * THREAD_SLEEP_TICK_MULTIPLIER >> THREAD_SLEEP_TICK_SHIFT, func_02006780, &sleepingThread);
    void *waitQueue = NULL;
    while (sleepingThread != NULL) {
        func_02006510(waitQueue);
    }
    func_0200813c(savedInterrupts);
}

/* Clear the completed sleep alarm and wake its sleeping thread. */
void func_02006780(void *threadSlot) {
    void *thread = *(void **)threadSlot;
    *(void **)threadSlot = NULL;
    *(u32 *)((u8 *)thread + THREAD_SLEEP_ALARM_OFFSET) = 0;
    func_020065c8(thread);
}

s32 func_020067a0(s32 schedulerValue) {
    /* Exchange scheduler word 10 with interrupts disabled and return its previous value. */
    u32 savedInterruptMask = func_02008128();
    s32 previousValue = data_0215cde4[10];
    data_0215cde4[10] = schedulerValue;
    func_0200813c(savedInterruptMask);
    return previousValue;
}

extern void func_02008114(void);
extern void func_02008454(void);
extern u32 data_0215cde4[];
void func_020067c8(void) {
    func_02008114();
    while (1) {
        func_02008454();
    }
}

/* Disable thread scheduling and return the previous nesting count unless saturated. */
s32 func_020067d8(void) {
    u32 savedInterruptMask = func_02008128();
    u32 disableCount = data_0215cde4[THREAD_SCHEDULER_DISABLE_COUNT];
    s32 previousCount;
    if (disableCount < 0xFFFFFFFFu) {
        previousCount = disableCount;
        data_0215cde4[THREAD_SCHEDULER_DISABLE_COUNT] = disableCount + 1;
    }
    func_0200813c(savedInterruptMask);
    return previousCount;
}

/* Re-enable one level of scheduler nesting and return the previous disable count. */
s32 func_02006808(void) {
    u32 savedInterruptState = func_02008128();
    u32 disableCount = data_0215cde4[THREAD_SCHEDULER_DISABLE_COUNT];
    s32 previousDisableCount = 0;
    if (disableCount != 0) {
        previousDisableCount = disableCount;
        data_0215cde4[THREAD_SCHEDULER_DISABLE_COUNT] = disableCount - 1;
    }
    func_0200813c(savedInterruptState);
    return previousDisableCount;
}

extern void func_02005ea8(s32, const char *, char *);
void func_0200683c(u8 *arg0, u32 arg1) {
    *(u32 *)(arg0 + 0xb4) = arg1;
}

#pragma optimization_level 3
void func_02006844(volatile u32 *arg0, u32 arg1, u32 arg2) {
    u32 pc = arg1 + 4;
    arg0[16] = pc;
    arg0[17] = arg2;
    arg2 -= 0x40;
    if (arg2 & 4) {
        arg2 -= 4;
    }
    arg0[14] = arg2;
    pc &= 1;
    u32 val = 0x1f;
    if (pc) {
        val = 0x3f;
    }
    arg0[0] = val;
    arg0[1] = 0;
    arg0[2] = 0;
    arg0[3] = 0;
    arg0[4] = 0;
    arg0[5] = 0;
    arg0[6] = 0;
    arg0[7] = 0;
    arg0[8] = 0;
    arg0[9] = 0;
    arg0[10] = 0;
    arg0[11] = 0;
    arg0[12] = 0;
    arg0[13] = 0;
    arg0[15] = 0;
}
/* Detect and cache the Nitro console type, including installed memory-size flags. */
u32 func_02006940(void) {
    if (data_02145bb8[1] != -1) {
        return data_02145bb8[1];
    }
    data_02145bb8[1] = 0x80000001;
    data_02145bb8[1] |= func_02006974();
    return data_02145bb8[1];
}

u32 func_02006974(void) {
    return data_0213e508[func_020081e0()];
}

extern u32 func_02006940(void);
BOOL func_0200698c(void) {
    return (func_02006940() & 0x10000000) != 0;
}

/* Append a message, optionally sleeping for queue space, then wake waiting receivers. */
BOOL func_020069a4(OsMessageQueue *queue, void *message, s32 flags) {
    u32 interruptState = func_02008128();
    s32 writeIndex;

    while (queue->msgCount <= queue->usedCount) {
        if (!(flags & OS_MESSAGE_BLOCK)) {
            func_0200813c(interruptState);
            return 0;
        }
        func_02006510(queue);
    }

    writeIndex = (queue->firstIndex + queue->usedCount) % queue->msgCount;
    queue->msgArray[writeIndex] = message;
    queue->usedCount++;
    ((void (*)(void *))func_02006560)(&queue->receiveWaiters);
    func_0200813c(interruptState);
    return 1;
}

extern u32 data_0215ce00[];
extern void func_02006d10(u8 *, u8 *);
extern u64 _s32_div_f(u32, u32);
#pragma opt_propagation off
/* Receive and remove the oldest message, optionally sleeping until one arrives. */
BOOL func_02006a38(OsMessageQueue *queue, void **messageOut, s32 flags) {
    u32 interruptState = func_02008128();

    while (queue->usedCount == 0) {
        if (!(flags & OS_MESSAGE_BLOCK)) {
            func_0200813c(interruptState);
            return 0;
        }
        func_02006510(&queue->receiveWaiters);
    }

    if (messageOut != NULL) {
        *messageOut = queue->msgArray[queue->firstIndex];
    }
    queue->firstIndex = (queue->firstIndex + 1) % queue->msgCount;
    queue->usedCount--;
    ((void (*)(void *))func_02006560)(queue);
    func_0200813c(interruptState);
    return 1;
}
#pragma opt_propagation on
extern u32 data_02145bb8[2];
extern u32 func_02006974(void);
/* Initialize an unlocked recursive mutex with an empty waiting-thread queue. */
void func_02006ad8(OsRecursiveMutex *mutex) {
    mutex->waitTail = 0;
    mutex->waitHead = 0;
    mutex->owner = 0;
    mutex->lockCount = 0;
    mutex->kind = 0;
}

/* Acquire a recursive mutex, sleeping until its owner releases it. */
void func_02006afc(u8 *mutex) {
    u32 interruptState = func_02008128();
    u8 *currentThread = (u8 *)data_0215ce00[THREAD_CURRENT_POINTER_WORD];
    void *noMutex = NULL;
    while (1) {
        if (func_02006ba4(mutex) != 0) break;
        *(void **)(currentThread + THREAD_WAITING_MUTEX) = mutex;
        func_02006510(mutex);
        *(void **)(currentThread + THREAD_WAITING_MUTEX) = noMutex;
    }
    func_0200813c(interruptState);
}

extern void func_02006c38(void *, u32);
void func_02006b4c(void *arg0) {
    func_02006c38(arg0, 0x10000000);
}

/* Release every mutex owned by a thread and wake each mutex's waiting threads. */
void func_02006b5c(void *thread) {
    while (*(void **)((u8 *)thread + THREAD_OWNED_MUTEX_LIST) != NULL) {
        OsRecursiveMutex *mutex = func_02005fe4((void **)((u8 *)thread + THREAD_OWNED_MUTEX_LIST));
        mutex->lockCount = 0;
        mutex->owner = 0;
        mutex->kind = 0;
        ((void (*)(void *))func_02006560)(mutex);
    }
}

/* Try to acquire the mutex for the current thread, incrementing its recursive lock count. */
BOOL func_02006ba4(u8 *mutex) {
    u32 interruptState = func_02008128();
    u32 owner = *(u32 *)(mutex + OS_COUNTED_LOCK_OWNER);
    u32 currentThread = data_0215ce00[1];
    BOOL acquired;
    if (owner == 0) {
        u32 lockState = *(u32 *)(mutex + OS_COUNTED_LOCK_STATE) & ~OS_COUNTED_LOCK_KIND_MASK;
        lockState |= OS_COUNTED_LOCK_KIND_1;
        *(u32 *)(mutex + OS_COUNTED_LOCK_OWNER) = currentThread;
        *(u32 *)(mutex + OS_COUNTED_LOCK_STATE) = (lockState & OS_COUNTED_LOCK_KIND_MASK) | ((lockState + 1) & ~OS_COUNTED_LOCK_KIND_MASK);
        func_02006d10((u8 *)currentThread, mutex);
        acquired = TRUE;
    } else if (owner == currentThread) {
        u32 lockState = *(u32 *)(mutex + OS_COUNTED_LOCK_STATE);
        *(u32 *)(mutex + OS_COUNTED_LOCK_STATE) = (lockState & OS_COUNTED_LOCK_KIND_MASK) | ((lockState + 1) & ~OS_COUNTED_LOCK_KIND_MASK);
        acquired = TRUE;
    } else {
        acquired = FALSE;
    }
    func_0200813c(interruptState);
    return acquired;
}

