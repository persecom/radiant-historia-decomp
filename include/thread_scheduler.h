#ifndef THREAD_SCHEDULER_H
#define THREAD_SCHEDULER_H
/* Message queue wait lists contain head/tail thread pointers. */
typedef struct OsMessageQueue {
    u32 sendWaiters[2];
    u32 receiveWaiters[2];
    void **msgArray;
    s32 msgCount;
    s32 firstIndex;
    s32 usedCount;
} OsMessageQueue;
enum OsMessageFlags { OS_MESSAGE_BLOCK = 1 };
/* Priority-sorted sleep/wait queues use the thread's embedded doubly linked node. */
enum ThreadWaitQueueLayout {
    THREAD_WAIT_PRIORITY = 0x70, THREAD_WAIT_QUEUE = 0x78,
    THREAD_QUEUE_TAIL_OFFSET = 4, THREAD_WAIT_PREVIOUS = 0x7c,
    THREAD_WAIT_NEXT = 0x80, THREAD_QUEUE_HEAD = 0, THREAD_QUEUE_TAIL = 1
};
/* ARM9 scheduler context and runnable-thread state. */
enum ThreadSchedulerConstants {
    THREAD_CONTEXT_STATE_OFFSET = 0x64,
    THREAD_ALL_LIST_NEXT = 0x68,
    THREAD_SCHEDULER_ALL_LIST_HEAD = 9,
    THREAD_SCHEDULER_CURRENT_THREAD = 8,
    THREAD_SCHEDULER_DISABLE_COUNT = 1,
    THREAD_STATE_WAITING = 0,
    THREAD_STATE_READY = 1,
    THREAD_STATE_TERMINATED = 2,
    ARM_PROCESSOR_MODE_IRQ = 0x12,
    ARM_CONTEXT_IRQ_DISABLED = 0x80
};
/* Thread sleep uses a stack alarm and converts milliseconds to hardware ticks. */
enum ThreadSleepConstant {
    THREAD_SLEEP_ALARM_WORDS = 11, THREAD_SLEEP_ALARM_OFFSET = 0xb0,
    THREAD_SCHEDULER_CURRENT_THREAD_POINTER = 2,
    THREAD_SLEEP_TICK_MULTIPLIER = 0x82ea, THREAD_SLEEP_TICK_SHIFT = 6
};
/* Timer 0 supplies the low 16 bits; software counts its overflows. */
#define SYSTEM_TICK_TIMER_COUNT 0x04000100
#define SYSTEM_TICK_IRQ_FLAGS 0x04000214
#define SYSTEM_TICK_OVERFLOW_MASK 0xffffffffffffULL
enum SystemTickConstant {
    SYSTEM_TICK_OVERFLOW_OFFSET = 8, SYSTEM_TICK_TIMER_IRQ = 8,
    SYSTEM_TICK_HALF_PERIOD = 0x8000, SYSTEM_TICK_LOW_BITS = 16
};
/* Recursive mutex state packs a 24-bit lock count and an 8-bit kind. */
typedef struct OsRecursiveMutex {
    void *waitHead;
    void *waitTail;
    void *owner;
    u32 lockCount : 24;
    u32 kind : 8;
} OsRecursiveMutex;
/* Mutex acquisition records which mutex the current thread is waiting to own. */
enum ThreadMutexLayout {
    /* Links in a thread's list of owned mutexes, following the mutex core. */
    MUTEX_OWNED_NEXT = 0x10,
    MUTEX_OWNED_PREVIOUS = 0x14,
    /* One-shot destructor called with the thread exit argument. */
    THREAD_EXIT_DESTRUCTOR = 0xb4,
    THREAD_WAITING_MUTEX = 0x84,
    THREAD_OWNED_MUTEX_LIST = 0x88,
    THREAD_CURRENT_POINTER_WORD = 1
};
#endif
