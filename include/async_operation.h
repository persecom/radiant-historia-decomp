#ifndef ASYNC_OPERATION_H
#define ASYNC_OPERATION_H
/* Completion callback and wait queue layout shared by asynchronous operations. */
enum AsyncOperationLayout {
    ASYNC_OPERATION_FLAGS = 4,
    ASYNC_OPERATION_PENDING = 4,
    ASYNC_OPERATION_CALLBACK = 0x4ec,
    ASYNC_OPERATION_CALLBACK_ARG = 0x4f0,
    ASYNC_OPERATION_WAIT_QUEUE = 0x4f4
};
#endif
