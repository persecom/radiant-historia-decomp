#ifndef ASYNC_OPERATION_H
#define ASYNC_OPERATION_H
/* Completion callback and wait queue layout shared by asynchronous operations. */
enum AsyncOperationLayout {
    ASYNC_OPERATION_FLAGS = 4,
    ASYNC_OPERATION_THREAD_PRIORITY = 8,
    ASYNC_OPERATION_THREAD = 0x28,
    ASYNC_OPERATION_WORK_CALLBACK = 0x4e8,
    ASYNC_OPERATION_WORK_READY = 8,
    ASYNC_OPERATION_PENDING = 4,
    /* Pending, work-ready, and active-transfer bits cleared on completion. */
    ASYNC_OPERATION_COMPLETION_CLEAR_MASK = 0x4c,
    ASYNC_OPERATION_CALLBACK = 0x4ec,
    ASYNC_OPERATION_CALLBACK_ARG = 0x4f0,
    ASYNC_OPERATION_WAIT_QUEUE = 0x4f4
};
/* ARM9 data-cache maintenance preserves partial boundary lines before invalidation. */
enum AsyncCacheConstants { ASYNC_CACHE_LINE_BYTES = 32, ASYNC_CACHE_LINE_MASK = 31 };
#endif
