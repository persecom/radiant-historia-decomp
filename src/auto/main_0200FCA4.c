/* 36 functions from 0x0200F244 to 0x020101F8 (main), found by ds-decomp. */
#include "common.h"
#include "async_operation.h"

extern u32 data_0215f0a0[4];
extern void func_0200fa74(void *, s32);
extern u8 data_0215f120[1312];
extern void func_02006df4(void);
extern void func_02006e00(u32, u32);
extern s32 func_02006638(void *, s32);
extern void func_020065c8(void *);
extern u32 data_0213ea64[];
extern void func_02006d58(void);
extern void func_02006da8(u32, u32);
extern void func_02006d8c(u32, u32);
extern void func_02006de8(void);
extern void func_0200fddc(u8 *);
extern s32 func_0200fca4(void (*)(void *), s32);
extern u16 func_020081e0(void);
extern u32 func_02008128(void);
extern void func_0200813c(u32);
extern void func_02006510(void *);
extern void func_02006560(void *);
extern s32 func_0200fd64(u8 *, s32, u32, u32);
extern s32 func_02005da4(u16);
extern void func_0200851c(void *, s32);
extern void func_02007e58(void *, s32, s32, void *, void *);
extern u32 data_0215f078[10];
u32 func_0200f684(u32);
s32 func_0200f6ec(void);
s32 func_0200f728(s32 *);

extern u32 data_0215f760[];
void func_02009008(void *, void *, u32);
s32 func_0200fbc0(void);
void func_0200fd18(void);
void func_020062d8(void *, void (*)(void), u32, void *, u32, u32);
void func_0200fbe8(void);
void func_02010dc8(void);
void func_02010e4c(void);
void func_0200f974(u32);

extern void func_02008414(void);
extern void func_02008460(void *);
extern void func_02007e44(void *);
extern s32 func_0200f83c(u16 *);
extern void func_0200f7e4(u8 *);
extern void func_02008474(void *, s32, s32, s32);
extern void func_02005d88(void);
extern void func_0200faec(u32, s32);
extern s32 func_020106ac(void);
extern void func_020106a0(void);

extern s32 func_0200a6e4(s32, s32, s32);
s32 func_0200f6fc(s32 arg0);

extern void func_0200fa74(void *, s32);

#pragma optimization_level 2

#pragma optimization_level 4

extern u8 data_0215f0c0[];
typedef struct Link { void *unused; void *arg; void (*cb)(void *, u32, u32); } Link;
extern Link *data_0215f640;
extern void func_02008e68(s32, void *, s32);
extern void func_02006dc4(void *, s32);
extern void func_0200a674(s32, void *);
extern void func_0200fedc(u32, u32, u32);

s32 func_0200fca4(void (*workCallback)(void *), s32 asynchronous) {
    /* Queue work on the operation thread, or run it now and report its result. */
    u8 *operation = data_0215f120;
    if (asynchronous != 0) {
        func_02006638(operation + ASYNC_OPERATION_THREAD, *(u32 *)(operation + ASYNC_OPERATION_THREAD_PRIORITY));
        *(void (**)(void *))(operation + ASYNC_OPERATION_WORK_CALLBACK) = workCallback;
        *(u32 *)(operation + ASYNC_OPERATION_FLAGS) |= ASYNC_OPERATION_WORK_READY;
        func_020065c8(operation + ASYNC_OPERATION_THREAD);
    } else {
        workCallback(operation);
        func_0200fddc(operation);
    }
    if (asynchronous != 0) {
        return 1;
    }
    return **(u32 **)operation == 0;
}

/* Sleep until work is queued, then execute it and deliver its completion notification. */
void func_0200fd18(void) {
    u8 *operation = data_0215f120;
    for (;;) {
        u32 interruptState = func_02008128();
        for (;;) {
            if ((*(u32 *)(operation + ASYNC_OPERATION_FLAGS) & ASYNC_OPERATION_WORK_READY) != 0) {
                break;
            }
            func_02006510(NULL);
        }
        func_0200813c(interruptState);
        func_0200fca4(*(void (**)(void *))(operation + ASYNC_OPERATION_WORK_CALLBACK), 0);
    }
}

/* Wait for the pending operation, optionally reserve its completion callback, and report success. */
s32 func_0200fd64(u8 *operation, s32 reserveCallback, u32 callback, u32 callbackArg) {
    u32 interruptState = func_02008128();
    while (*(u32 *)(operation + ASYNC_OPERATION_FLAGS) & ASYNC_OPERATION_PENDING) {
        func_02006510(operation + ASYNC_OPERATION_WAIT_QUEUE);
    }
    if (reserveCallback) {
        *(u32 *)(operation + ASYNC_OPERATION_CALLBACK) = callback;
        *(u32 *)(operation + ASYNC_OPERATION_FLAGS) |= ASYNC_OPERATION_PENDING;
        *(u32 *)(operation + ASYNC_OPERATION_CALLBACK_ARG) = callbackArg;
    }
    func_0200813c(interruptState);
    return **(u32 **)operation == 0;
}

/* Clear completion flags, wake waiting threads, and invoke the completion callback. */
void func_0200fddc(u8 *operation) {
    void (*completionCallback)(u32) = *(void (**)(u32))(operation + ASYNC_OPERATION_CALLBACK);
    u32 callbackArg = *(u32 *)(operation + ASYNC_OPERATION_CALLBACK_ARG);
    u32 interruptState = func_02008128();
    *(u32 *)(operation + ASYNC_OPERATION_FLAGS) &= ~ASYNC_OPERATION_COMPLETION_CLEAR_MASK;
    func_02006560(operation + ASYNC_OPERATION_WAIT_QUEUE);
    func_0200813c(interruptState);
    if (completionCallback != NULL) {
        completionCallback(callbackArg);
    }
}

/* Select card DMA operations, rejecting invalid channels and terminating on special mode. */
u32 func_0200fe28(u32 dmaSelection) {
    u32 operationsAddress = 0;
    u32 specialMode = (dmaSelection & CARD_DMA_SPECIAL_FLAG) != 0;
    dmaSelection &= ~CARD_DMA_SPECIAL_FLAG;
    if (dmaSelection > CARD_DMA_LAST_CHANNEL) {
        goto end;
    }
    if (specialMode == 0) {
        operationsAddress = (u32)data_0213ea64;
        goto end;
    }
    func_02008414();
end:
    return operationsAddress;
}

void func_0200fe64(u32 arg0, u32 arg1, u32 arg2) {
    if (arg1 >= arg2) {
        func_02006df4();
    } else {
        func_02006e00(arg0, arg1);
    }
}

/* Invalidate a transfer buffer, preserving partial cache lines or flushing the whole cache for large transfers. */
void func_0200fe80(u32 address, u32 length, u32 wholeCacheThreshold) {
    u32 lineOffset;
    if (length >= wholeCacheThreshold) { func_02006d58(); return; }
    lineOffset = address & ASYNC_CACHE_LINE_MASK;
    if (lineOffset) {
        address -= lineOffset;
        func_02006da8(address, ASYNC_CACHE_LINE_BYTES);
        func_02006da8(address + length, ASYNC_CACHE_LINE_BYTES);
        length += ASYNC_CACHE_LINE_BYTES;
    }
    func_02006d8c(address, length);
    func_02006de8();
}

#pragma peephole off
