/* 25 functions from 0x0200D63C to 0x0200E5E8 (main), found by ds-decomp. */
#include "common.h"
typedef struct { u8 pad0[4]; void (*callback)(s32,s32,s32); u8 pad8[8]; u16 f10, f12; u8 *entries; u16 count; u8 pad1a[0x1a]; u16 f34, f36; volatile u16 f38, f3a; } State0200dcd4;

extern u8 data_0215f000[];
extern s32 data_0215f01c[];
typedef struct { u16 x,y,z,w; } Coord0200e138;
extern s32 func_0200a6e4(s32,u32,s32);
static inline s32 Send0200dcd4(u32 a, u32 b) {
 if(func_0200a6e4(6,(b&255)|0x02000100,0)<0) return 0;
 if(func_0200a6e4(6,a|0x01010000,0)<0) return 0;
 return 1;
}
extern u8 data_0215efa0[];
extern u32 data_0215effc;
extern void func_0200b988(void *, void *, u32, u32, u32);
extern void func_0200d63c();
extern void func_0200bc24(void);
extern void func_0200a56c(void);
extern s32 func_0200a6c0(s32, s32);
extern void func_0200a674(s32, void *);
extern void func_0200d868(void);
extern s32 func_0200df4c(void *, u16, u16, u8, u8, u16, u16, u8, u8);
typedef struct {
    u16 x;
    u16 y;
    u16 touch;
    u16 validity;
} TPData0200dddc;
extern void func_0200dddc();
extern void func_0200e138(u32, u32);
extern u32 data_0215f068;
extern u32 data_02145c18;
extern s32 func_0200818c(void);
extern s32 func_02008180(void);
extern void func_0200a75c(void);
extern u8 data_0215f03c[];
extern void func_0200e320(u32);
extern void func_0200e418(u32, u32, u32);
extern s32 func_02008128(void);
extern void func_0200813c(s32);
extern void func_0200e974(u32);

extern u32 data_0215ef98[];
extern u8 data_02145c0c[];
extern u8 data_02145c10[];
extern void func_0200f858(void);
extern u32 func_02005df8(void);
extern void func_0200b594(void *);
extern void func_0200b5b8(void *, void *, s32);
extern s32 func_020081e0(void);
extern u8 *func_0200f9a4(void);
extern void func_0200d4e0(void *, void *, s32);
extern void func_0200d3f4(void *, u32, u32, u32, u32, u32, void *, void *);
extern void func_0200d634(void *);
extern void func_0200b178(void *);
extern void func_0200d5a0(void);
extern void func_0200d558(void);
extern void func_0200d610(void);
extern void func_0200d624(void);
extern void func_0200d62c(void);

s32 func_0200a6e4(s32,u32,s32);
#pragma opt_propagation off

#pragma opt_propagation on

#pragma optimization_level 3

#pragma optimization_level 4

void func_0200e254(u16 arg0) {
    while (*(volatile u16 *)(data_0215f000 + 0x3a) & arg0) {
    }
}

u32 func_0200e26c(u32 arg0) {
    return *(u16 *)(data_0215f000 + 0x38) & arg0;
}

u32 func_0200e280(void) {
    return *(u32 *)0x02ffff90;
}

extern s32 func_0200df4c(void *, u16, u16, u8, u8, u16, u16, u8, u8);
extern void func_0200e138(u32, u32);
extern u32 data_0215f068;
extern u32 data_02145c18;
extern s32 func_0200818c(void);
extern s32 func_02008180(void);
extern void func_0200a75c(void);
/* Wait for the touch-panel request to finish, polling PXI when interrupts cannot deliver it. */
void func_0200e290(void) {
    register u32 *requestPending = &data_0215f068;
    register volatile u16 *interruptMasterEnable = (volatile u16 *)TP_WAIT_IME_ADDRESS;
    while (*requestPending != 0) {
        if ((data_02145c18 & TP_WAIT_POLL_IN_IRQ) != 0 && func_0200818c() == TP_WAIT_CPU_IRQ_MODE) {
            goto pollFifo;
        }
        if ((data_02145c18 & TP_WAIT_POLL_IRQ_DISABLED) != 0 && func_02008180() == TP_WAIT_CPU_IRQ_DISABLED) {
            goto pollFifo;
        }
        if ((data_02145c18 & TP_WAIT_POLL_IME_DISABLED) != 0 && *interruptMasterEnable == 0) {
            goto pollFifo;
        }
        continue;
    pollFifo:
        func_0200a75c();
    }
}

void func_0200e314(u32 val, u32 *ptr) {
    if (ptr != NULL) {
        *ptr = val;
    }
}

/* Clear the pending power-management command and invoke its completion callback once. */
void func_0200e320(u32 result) {
    void (*completionCallback)(u32, u32) = (void (*)(u32, u32))*(u32 *)(data_0215f03c + PM_COMPLETION_CALLBACK);
    u32 callbackArgument = *(u32 *)(data_0215f03c + PM_COMPLETION_ARGUMENT);
    *(u32 *)(data_0215f03c + PM_COMMAND_BUSY) = 0;
    if (completionCallback != NULL) {
        *(u32 *)(data_0215f03c + PM_COMPLETION_CALLBACK) = 0;
        completionCallback(result, callbackArgument);
    }
}

/* Wait until the shared VBlank counter advances. */
void func_0200e350(void) {
    volatile u32 initialFrame = *(volatile u32 *)SYSTEM_VBLANK_COUNTER;
    u32 currentFrame;
    for (;;) {
        currentFrame = *(volatile u32 *)SYSTEM_VBLANK_COUNTER;
        if (initialFrame != currentFrame) {
            break;
        }
    }
}

/* Initialize power management once, waiting for the ARM7 FIFO service before installing its callback. */
void func_0200e384(void) {
    u32 frameCounter;
    if (*(u16 *)(data_0215f03c + PM_INITIALIZED) != 0) {
        return;
    }
    *(u16 *)(data_0215f03c + PM_INITIALIZED) = 1;
    *(u32 *)(data_0215f03c + PM_COMMAND_BUSY) = 0;
    *(u32 *)(data_0215f03c + PM_COMPLETION_CALLBACK) = 0;
    func_0200a56c();
    if (func_0200a6c0(PM_PXI_TAG, PM_ARM7_PROCESSOR) == 0) {
        do {
            WaitByLoop(PM_READY_POLL_DELAY);
        } while (func_0200a6c0(PM_PXI_TAG, PM_ARM7_PROCESSOR) == 0);
    }
    func_0200a674(PM_PXI_TAG, (void *)func_0200e418);
    frameCounter = *(u32 *)PM_SHARED_FRAME_COUNTER;
    *(u32 *)(data_0215f03c + PM_FRAME_SNAPSHOT_2) = frameCounter;
    *(u32 *)(data_0215f03c + PM_FRAME_SNAPSHOT_1) = frameCounter;
}
