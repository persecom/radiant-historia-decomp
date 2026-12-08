/* 29 functions from 0x0200E5E8 to 0x0200F244 (main), found by ds-decomp. */
#include "common.h"
#include "dma_setup.h"
extern u32 data_0215f03c[4];
extern u8 data_0215f054[8];


extern u8 data_0215f04c[8];
extern void func_0200f004(void *, s32);
extern void func_0200e524(u32 *, s32);
extern s32 func_0200ed20(s32, s32, s32, s32);
extern s32 func_0200e4a0(u32 *, s32, void *, void *, void *);
extern void func_0200e314(void);
extern void func_0200e290(void);
extern void func_0200ef78(void *, u32, u32, u32);
extern s32 func_0200e780(u32, u32, void *, void *);
extern void func_0200f114(void);
extern u32 data_02145c18;
extern s32 func_0200ef5c(void);
extern void func_02008128(void);
extern void func_0200813c(void);
extern void func_020081a4(u32);
static inline void restore_disp_and_wait(u32 a, u32 b) {
    *(volatile u32 *)0x4000000 = a;
    *(volatile u32 *)0x4001000 = b;
    func_020081a4(0x360000);
}
extern s32 func_0200e808(u32, u32);
extern void func_0200e350(void);
s32 func_0200ef5c(void) {
    return (*(volatile u16 *)0x4000304 & 1) ? 1 : 0;
}

/* Insert a power-management callback in priority order, before or after equal priorities. */
void func_0200ef78(void *callbackList, u32 callback, u32 priority, u32 insertBeforeEqual) {
    s32 interruptState;
    PMCallbackRecord *current;
    PMCallbackRecord *previous;
    if (callbackList == NULL) return;
    ((PMCallbackRecord *)callback)->priority = (s32)priority;
    interruptState = ((s32 (*)(void))func_02008128)();
    current = *(PMCallbackRecord **)callbackList;
    previous = NULL;
    if (current != NULL) {
        do {
            if (insertBeforeEqual == PM_CALLBACK_AFTER_EQUAL && current->priority > (s32)priority) break;
            if (insertBeforeEqual == PM_CALLBACK_BEFORE_EQUAL && current->priority >= (s32)priority) break;
            previous = current;
            current = current->next;
        } while (current != NULL);
    }
    if (current != NULL) {
        ((PMCallbackRecord *)callback)->next = current;
    } else {
        ((PMCallbackRecord *)callback)->next = NULL;
    }
    if (previous != NULL) {
        previous->next = (PMCallbackRecord *)callback;
    } else {
        *(PMCallbackRecord **)callbackList = (PMCallbackRecord *)callback;
    }
    ((void (*)(s32))func_0200813c)(interruptState);
}

/* Unlink a power-management callback while interrupts are disabled. */
void func_0200f004(void *callbackList, s32 callback) {
    s32 interruptState;
    PMCallbackRecord *current;
    PMCallbackRecord *previous;
    if (callbackList == NULL) {
        return;
    }
    interruptState = ((s32 (*)(void))func_02008128)();
    current = *(PMCallbackRecord **)callbackList;
    previous = current;
    while (current != NULL) {
        if (current == (PMCallbackRecord *)callback) {
            if (current == previous) {
                *(PMCallbackRecord **)callbackList = current->next;
            } else {
                previous->next = current->next;
            }
            break;
        }
        previous = current;
        current = current->next;
    }
    ((void (*)(s32))func_0200813c)(interruptState);
}

/* Invoke each power-management callback in list order. */
void func_0200f05c(u32 *callbackRecord) {
    if (callbackRecord == NULL) return;
    do {
        ((PMCallbackRecord *)callbackRecord)->callback(((PMCallbackRecord *)callbackRecord)->argument);
        callbackRecord = (u32 *)((PMCallbackRecord *)callbackRecord)->next;
    } while (callbackRecord != NULL);
}

extern u32 data_0215f058[4];
extern void func_0200893c(u32);
extern void func_02008998(u32);
extern s32 func_02002740(void);
extern void func_02002750(void);
/* Synchronize power management, turn off the LCD, and send the sleep request parameters. */
s32 func_0200e5e8(u32 sleepTrigger, u32 keyInterruptData) {
    u32 commandWords[2];
    commandWords[0] = 0x03006000;
    func_0200e524(commandWords, 1);
    while ((func_0200ed20)(0, 2, 0, 1) != 1) {
    }
    commandWords[0] = 0x02006200 | (sleepTrigger & 0xff);
    commandWords[1] = 0x01010000 | (u16)keyInterruptData;
    func_0200e524(commandWords, 2);
    return 0;
}

/* Send a two-word power-management utility request with an optional result and completion callback. */
s32 func_0200e674(u32 utilityCommand, u32 commandArgument, void *registerResult, void *callback, void *callbackArgument) {
    u32 commandWords[2];
    commandWords[0] = PM_UTILITY_COMMAND_WORD | (utilityCommand & 0xff);
    commandWords[1] = PM_UTILITY_ARGUMENT_WORD | (u16)commandArgument;
    return func_0200e4a0(commandWords, PM_UTILITY_WORD_COUNT, registerResult, callback, callbackArgument);
}

/* Send a power-management utility request and wait for its completion result. */
s32 func_0200e6bc(u32 utilityCommand, u32 commandArgument, void *registerResult) {
    s32 completionResult;
    s32 sendResult = func_0200e674(utilityCommand, commandArgument, registerResult, func_0200e314, &completionResult);
    if (sendResult != 0) {
        return sendResult;
    }
    func_0200e290();
    return completionResult;
}

extern void func_0200ef78(void *, u32, u32, u32);
/* Translate a power-management mode into an asynchronous utility command. */
s32 func_0200e6f4(u32 powerMode, void *callback, void *callbackArg) {
    u32 utilityCommand;
    switch (powerMode) {
    case 1:
        utilityCommand = 1;
        break;
    case 3:
        utilityCommand = 2;
        break;
    case 2:
        utilityCommand = 3;
        break;
    default:
        utilityCommand = 0;
        break;
    }
    if (utilityCommand == 0) {
        return 0xffff;
    }
    return func_0200e674(utilityCommand, 0, NULL, callback, callbackArg);
}

s32 func_0200e758(u32 powerMode) {
    /* Submit a power-mode utility request and wait for its completion result. */
    s32 result;
    s32 requestStatus = func_0200e6f4(powerMode, func_0200e314, &result);
    if (requestStatus != 0) {
        return requestStatus;
    }
    func_0200e290();
    return result;
}

/* Queue the backlight switch command for the selected LCD target. */
s32 func_0200e780(u32 target, u32 power, void *callback, void *callbackArgument) {
    u32 command = PM_COMMAND_NONE;
    if (target == PM_BACKLIGHT_TARGET_0) {
        if (power == PM_BACKLIGHT_ON) {
            command = PM_COMMAND_BACKLIGHT_0_ON;
        }
        if (power == PM_BACKLIGHT_OFF) {
            command = PM_COMMAND_BACKLIGHT_0_OFF;
        }
    } else if (target == PM_BACKLIGHT_TARGET_1) {
        if (power == PM_BACKLIGHT_ON) {
            command = PM_COMMAND_BACKLIGHT_1_ON;
        }
        if (power == PM_BACKLIGHT_OFF) {
            command = PM_COMMAND_BACKLIGHT_1_OFF;
        }
    } else if (target == PM_BACKLIGHT_BOTH) {
        if (power == PM_BACKLIGHT_ON) {
            command = PM_COMMAND_BACKLIGHT_BOTH_ON;
        }
        if (power == PM_BACKLIGHT_OFF) {
            command = PM_COMMAND_BACKLIGHT_BOTH_OFF;
        }
    }
    if (command == PM_COMMAND_NONE) {
        return PM_INVALID_ARGUMENT;
    }
    return func_0200e674(command, 0, NULL, callback, callbackArgument);
}

/* Set the selected LCD backlights and wait for the power-management result. */
s32 func_0200e808(u32 target, u32 power) {
    s32 completionResult;
    s32 sendResult = func_0200e780(target, power, func_0200e314, &completionResult);
    if (sendResult != 0) {
        return sendResult;
    }
    func_0200e290();
    return completionResult;
}

/* Prepare the LCD power state and queue power-off with an optional completion callback. */
s32 func_0200e830(u32 callbackAddress, u32 callbackArgument) {
    func_0200f114();
    return func_0200e674(PM_COMMAND_POWER_OFF, 0, NULL, (void *)callbackAddress, (void *)callbackArgument);
}

s32 func_0200e85c(void) {
    /* Request power-off and poll for completion even when interrupts are disabled. */
    s32 commandResult;
    s32 requestResult = func_0200e830((u32)func_0200e314, (u32)&commandResult);
    if (requestResult != 0) {
        return requestResult;
    }
    *(volatile s32 *)&data_02145c18 = TP_WAIT_POLL_IRQ_DISABLED | TP_WAIT_POLL_IME_DISABLED;
    func_0200e290();
    *(volatile s32 *)&data_02145c18 = TP_WAIT_POLL_IN_IRQ;
    return *(volatile s32 *)&commandResult;
}

extern s32 func_0200e85c(void);
extern void func_020081a4(u32);
extern void func_02008128(void);
extern void func_02008a00(void);
extern void func_02008454(void);
void func_0200e8a8(void) {
    /* Retry power-off, then disable interrupts and DMA and halt forever. */
    while (func_0200e85c() != 0) {
        func_020081a4(PM_POWER_OFF_RETRY_CYCLES);
    }
    func_02008128();
    func_02008a00();
    for (;;) {
        func_02008454();
    }
}

/* Send the LCD power utility value synchronously while LCD power is enabled. */
s32 func_0200e8e4(u32 lcdPowerValue) {
    if (func_0200ef5c() == 0) {
        return 0;
    }
    return func_0200e6bc(0x10, (u16)lcdPowerValue, NULL);
}

/* Read the top and bottom LCD backlight switches from the power-control register. */
s32 func_0200e914(s32 *topBacklight, s32 *bottomBacklight) {
    u16 control;
    s32 result = func_0200e6bc(PM_COMMAND_READ_REGISTER, PM_REGISTER_CONTROL, &control);
    if (result != 0) {
        return result;
    }
    if (topBacklight != NULL) {
        *topBacklight = (control & PM_CONTROL_BACKLIGHT_TOP) ? 1 : 0;
    }
    if (bottomBacklight != NULL) {
        *bottomBacklight = (control & PM_CONTROL_BACKLIGHT_BOTTOM) ? 1 : 0;
    }
    return result;
}

void func_0200e974(u32 commandWord) {
    /* Retry until the power-management command word enters the PXI FIFO. */
    while (func_0200a6e4(PM_PXI_TAG, commandWord, 0) != 0) {}
}

/* Save DMA controls and quiesce each channel before entering sleep. */
void func_0200e9a0(void) {
    u32 channel;
    for (channel = 0; channel <= DMA_LAST_CHANNEL; channel++) {
        volatile u32 *control = (volatile u32 *)(DMA_CONTROL_REGISTER_BASE + channel * DMA_CHANNEL_REGISTER_BYTES);
        data_0215f058[channel] = *control;
        switch (*control & DMA_START_TIMING_MASK) {
        case DMA_START_CARD:
            while (*(volatile u32 *)0x040001a4 & CARD_ROMCTRL_BUSY) {}
            break;
        case DMA_START_MAIN_MEMORY_DISPLAY:
        case DMA_START_DISPLAY_FIFO:
            func_0200893c(channel);
            break;
        default:
            if ((*control & DMA_REPEAT) == 0) {
                func_0200893c(channel);
            } else {
                func_02008998(channel);
            }
            break;
        }
    }
}

extern u32 func_020059e4(u32);
extern s32 func_0200788c(void);
extern void func_02005988(u32);
extern u16 func_020081e0(void);
extern s32 func_02011054(void);
#pragma push
#pragma opt_reorder off
void func_0200ea34(u32 trigger, u32 logic, u32 keyPattern) {
    s32 flag = 0;
    u32 intr;
    u32 mask;
    u32 dispCnt;
    u32 subDispCnt;
    s32 lcdPower;
    s32 backLight2;
    s32 backLight1;
    u16 ime;
    u32 *display;

    func_0200f05c((u32 *)data_0215f03c[4]);
    ime = *(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = 0;
    intr = ((u32 (*)(void))func_02008128)();
    mask = func_020059e4(0x3fffff);
    func_02005988((func_0200788c() ? 8 : 0) | 0x40000);
    ((void (*)(u32))func_0200813c)(intr);
    (void)*(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = 1;

    if (trigger & 8) {
        u16 val = func_020081e0();
        if (val == 2 || val == 3) {
            trigger &= ~8;
        }
    }
    if (trigger & 0x10) {
        if (func_02011054() == 0) {
            trigger &= ~0x10;
        }
    }
    dispCnt = *(volatile u32 *)0x4000000;
    subDispCnt = *(volatile u32 *)0x4001000;
    lcdPower = func_0200ef5c();
    while (func_0200e914(&backLight2, &backLight1) != 0) {
        func_020081a4(0x51d23);
    }
    while (func_0200e808(2, 0) != 0) {
        func_020081a4(0x51d23);
    }
    func_0200e350();
    *(volatile u32 *)0x4000000 &= ~0x30000;
    *(volatile u32 *)0x4001000 &= ~0x10000;
    func_0200e350();
    func_0200e350();
    func_0200e9a0();
    {
        s32 light1 = backLight1;
        u32 r8 = 0;
        u32 r9;
        u32 param;
        *(volatile u32 *)&data_0215f03c[3] = 0;
        if (light1 != 0) {
            r8 = 0x80;
        }
        r9 = (backLight2 != 0) ? 0x40 : 0;
        func_02005988(0x40000);
        param = trigger | r9;
        param |= r8;
        func_0200e5e8((u16)param, (u16)(logic | keyPattern));
    }
    while (*(volatile u32 *)&data_0215f03c[3] == 0) {
        func_02008454();
    }
    func_02005988((func_0200788c() ? 8 : 0) | 0x40000);
    if (trigger & 8) {
        if (*(volatile u32 *)0x4000214 & 0x100000) {
            flag = 1;
        }
    }
    if (!flag) {
        if (lcdPower == 1) {
            while (func_0200ed20(1, 1, 1, 1) != 1) {
            }
        } else {
            while (func_0200e758(1) != 0) {
                func_020081a4(0x51d23);
            }
        }
        display=(u32 *)0x4000000;
        *(volatile u32 *)display=dispCnt;
        display=(u32 *)((u8 *)display+0x1000);
        *(volatile u32 *)display=subDispCnt;
        func_020081a4(0x360000);
    }
    (void)*(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = 0;
    func_02005988(mask);
    ((void (*)(u32))func_0200813c)(intr);
    (void)*(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = ime;
    if (flag) {
        func_0200e8a8();
    }
    func_0200f05c((u32 *)data_0215f03c[6]);
}
#pragma pop
extern void func_0200e350(void);
s32 func_0200ed20(s32 power,s32 backlight,s32 forcePowerOn,s32 waitForBacklight) {
    /* Switch LCD power with settling delays and optional backlight commands. */
    switch(power) {
        case LCD_POWER_ON:  if(!forcePowerOn && *(volatile u32 *)SYSTEM_VBLANK_COUNTER-data_0215f03c[LCD_POWER_LAST_OFF_FRAME]<=7)return 0;
        if(backlight) {
            if(waitForBacklight) {
                while(func_0200e758(backlight)!=0)func_020081a4(LCD_POWER_RETRY_DELAY);
            }
            else {
                while(func_0200e6f4(backlight,0,0)!=0)func_020081a4(LCD_POWER_RETRY_DELAY);
            }
        }
        *(volatile u16 *)LCD_POWER_REGISTER |=1;
        while(func_0200e8e4(data_0215f03c[LCD_POWER_ON_COMMAND_VALUE])!=0)func_020081a4(LCD_POWER_RETRY_DELAY);
        break;
        case LCD_POWER_OFF:  while(func_0200e8e4(0)!=0)func_020081a4(LCD_POWER_RETRY_DELAY);
        if(*(volatile u32 *)SYSTEM_VBLANK_COUNTER-data_0215f03c[LCD_POWER_TRANSITION_FRAME]<=2){
            func_0200e350();
            func_0200e350();
        }
        *(volatile u16 *)LCD_POWER_REGISTER &=0xfffe;
        data_0215f03c[LCD_POWER_LAST_OFF_FRAME]=*(volatile u32 *)SYSTEM_VBLANK_COUNTER;
        if(backlight) {
            if(waitForBacklight) {
                while(func_0200e758(backlight)!=0)func_020081a4(LCD_POWER_RETRY_DELAY);
            }
            else {
                while(func_0200e6f4(backlight,0,0)!=0)func_020081a4(LCD_POWER_RETRY_DELAY);
            }
        }
        break;
    }
    return 1;
}

void func_0200ef20(s32 power) {
    /* Switch LCD power, stopping display output before powering the LCD off. */
    if (power != LCD_POWER_ON) {
        power = LCD_POWER_OFF;
        if (func_02002740() != 0) {
            func_02002750();
        }
    }
    func_0200ed20(power, 0, 0, 1);
}

/* Register a pre-sleep callback after existing callbacks at the default priority. */
void func_0200f084(u32 callbackRecord) {
    func_0200ef78(data_0215f04c, callbackRecord, PM_CALLBACK_DEFAULT_PRIORITY, PM_CALLBACK_AFTER_EQUAL);
}

extern s32 func_0200a6e4(s32, u32, s32);
extern u32 data_0215f058[4];
extern void func_0200893c(u32);
extern void func_02008998(u32);
extern s32 func_02002740(void);
extern void func_02002750(void);
void func_0200f0a4(u32 callbackRecord) {
    /* Insert a power-management callback before the default-priority callbacks. */
    func_0200ef78(data_0215f04c, callbackRecord, -PM_CALLBACK_DEFAULT_PRIORITY, PM_CALLBACK_BEFORE_EQUAL);
}

void func_0200f0c4(u32 callbackRecord) {
    /* Register a power-management callback after existing callbacks at the default priority. */
    func_0200ef78(data_0215f054, callbackRecord, PM_CALLBACK_DEFAULT_PRIORITY, PM_CALLBACK_AFTER_EQUAL);
}

void func_0200f0e4(s32 arg0) {
    func_0200f004(data_0215f04c, arg0);
}

extern u8 data_0215f054[8];
void func_0200f0fc(s32 arg0) {
    func_0200f004(data_0215f054, arg0);
}

/* Wait for LCD power-on, temporarily enabling all power-command wait checks. */
void func_0200f114(void) {
    u32 savedWaitChecks;
    func_020081a4(0x360000);
    savedWaitChecks = data_02145c18;
    data_02145c18 = 0xe;
    if (func_0200ef5c() != 1) {
        while (func_0200e808(2, 0) != 0) {
            func_020081a4(LCD_POWER_RETRY_DELAY);
        }
        while (((s32 (*)(s32))func_0200ef20)(1) == 0) {
            func_020081a4(5);
        }
    }
    data_02145c18 = savedWaitChecks;
}

extern u32 data_0215f03c[4];
void func_0200f1bc(void) {
    data_0215f03c[2] = *(volatile u32 *)0x02fffc3c;
}

extern u8 data_0215f078[40];
extern void func_0200a56c(void);
extern s32 func_0200a6c0(s32, s32);
extern void func_0200a674(s32, void *);
extern void func_0200f244(void);
/* Initialize RTC request state once and install its FIFO handler after ARM7 is ready. */
void func_0200f1d8(void) {
    if (*(u16 *)(data_0215f078 + RTC_INITIALIZED) != 0) {
        return;
    }
    *(u16 *)(data_0215f078 + RTC_INITIALIZED) = 1;
    *(u32 *)(data_0215f078 + RTC_REQUEST_BUSY) = 0;
    *(u32 *)(data_0215f078 + RTC_REQUEST_CALLBACK) = 0;
    *(u32 *)(data_0215f078 + RTC_ALARM_CALLBACK) = 0;
    *(u32 *)(data_0215f078 + RTC_DATE_OUTPUT) = 0;
    *(u32 *)(data_0215f078 + RTC_TIME_OUTPUT) = 0;
    func_0200a56c();
    while (func_0200a6c0(RTC_PXI_TAG, RTC_ARM7_PROCESSOR) == 0) {}
    func_0200a674(RTC_PXI_TAG, func_0200f244);
}

