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

extern u32 data_0215d084[3];

extern void func_020076fc(s32);
extern void func_0200777c(void);

extern u16 data_0215d128;

/* Read the 64-bit tick count atomically, accounting for a pending timer overflow IRQ. */
u64 func_02007904(void) {
    volatile u16 timerCount;
    volatile u64 overflowCount;
    u32 savedInterrupts = func_02008128();
    timerCount = *(volatile u16 *)SYSTEM_TICK_TIMER_COUNT;
    overflowCount = *(volatile u64 *)((u8 *)&data_0215d128 + SYSTEM_TICK_OVERFLOW_OFFSET) & SYSTEM_TICK_OVERFLOW_MASK;
    if ((*(volatile u32 *)SYSTEM_TICK_IRQ_FLAGS & SYSTEM_TICK_TIMER_IRQ) != 0 && !(timerCount & SYSTEM_TICK_HALF_PERIOD)) {
        overflowCount++;
    }
    func_0200813c(savedInterrupts);
    return (overflowCount << SYSTEM_TICK_LOW_BITS) | timerCount;
}

extern void func_020059e4(u32);
extern void func_02007c1c(void);
extern void func_02008414(void);
extern void func_02007a88(void *, u64);
/* Arm timer 1 for the alarm deadline, using the shortest delay for overdue alarms. */
void func_020079a4(u8 *alarm) {
    s64 remainingTicks;
    u16 reloadCount;
    volatile u16 *timerRegisters;
    u64 now = func_02007904();

    *(volatile u16 *)TICK_ALARM_TIMER_CONTROL = 0;
    remainingTicks = *(s64 *)(alarm + TICK_ALARM_DEADLINE) - (s64)now;
    func_02005944(1, func_02007c1c, 0);

    if (remainingTicks < 0) {
        reloadCount = 0xfffe;
    } else if (remainingTicks < 0x10000) {
        reloadCount = (u16)(~remainingTicks);
    } else {
        reloadCount = 0;
    }

    timerRegisters = (volatile u16 *)0x04000104;
    timerRegisters[0] = reloadCount;
    timerRegisters[1] = 0xc1;
    func_020059b4(TICK_ALARM_IRQ_MASK);
}

/* Initialize the alarm queue once, reserve timer 1, and disable its interrupt. */
void func_02007a2c(void) {
    u8 *alarmState = (u8 *)&data_0215d138;
    if (*(u16 *)alarmState == 0) {
        *(u16 *)alarmState = 1;
        func_020077f8(1);
        *(u32 *)(alarmState + TICK_ALARM_QUEUE_HEAD) = 0;
        *(u32 *)(alarmState + TICK_ALARM_QUEUE_TAIL) = 0;
        func_020059e4(TICK_ALARM_IRQ_MASK);
    }
}

extern u16 data_0215d138;
u16 func_02007a68(void) {
    return data_0215d138;
}

void func_02007a78(u32 *arg0) {
    arg0[0] = 0;
    arg0[2] = 0;
}

/* Insert an alarm by deadline, advancing periodic alarms to their next future tick. */
void func_02007a88(void *alarmArg, u64 deadline) {
 u8 *alarm=alarmArg;
 u8 *queuedAlarm;
 if(*(u64 *)(alarm+TICK_ALARM_PERIOD)!=0) {
 u64 currentTick=func_02007904();
 u64 startTick=*(u64 *)(alarm+TICK_ALARM_START);
 deadline=startTick;
 if(startTick<currentTick) deadline=startTick+*(u64 *)(alarm+TICK_ALARM_PERIOD)*((currentTick-startTick)/ *(u64 *)(alarm+TICK_ALARM_PERIOD)+1);
 }
 *(u64 *)(alarm+TICK_ALARM_DEADLINE)=deadline;
 for(queuedAlarm=*(u8 **)((u8 *)&data_0215d138+TICK_ALARM_QUEUE_HEAD);queuedAlarm;queuedAlarm=*(u8 **)(queuedAlarm+TICK_ALARM_NEXT)) {
 if((s64)(deadline-*(u64 *)(queuedAlarm+TICK_ALARM_DEADLINE))<0) {
 *(u8 **)(alarm+TICK_ALARM_PREVIOUS)=*(u8 **)(queuedAlarm+TICK_ALARM_PREVIOUS);
 *(u8 **)(queuedAlarm+TICK_ALARM_PREVIOUS)=alarm;
 *(u8 **)(alarm+TICK_ALARM_NEXT)=queuedAlarm;
 if(*(u8 **)(alarm+TICK_ALARM_PREVIOUS)) {*(u8 **)(*(u8 **)(alarm+TICK_ALARM_PREVIOUS)+TICK_ALARM_NEXT)=alarm;return;}
 *(u8 **)((u8 *)&data_0215d138+TICK_ALARM_QUEUE_HEAD)=alarm;
 func_020079a4(alarm);return;
 }
 }
 *(u8 **)(alarm+TICK_ALARM_NEXT)=0;
 queuedAlarm=*(u8 **)((u8 *)&data_0215d138+TICK_ALARM_QUEUE_TAIL);
 *(u8 **)((u8 *)&data_0215d138+TICK_ALARM_QUEUE_TAIL)=alarm;
 *(u8 **)(alarm+TICK_ALARM_PREVIOUS)=queuedAlarm;
 if(queuedAlarm) {*(u8 **)(queuedAlarm+TICK_ALARM_NEXT)=alarm;return;}
 *(u8 **)((u8 *)&data_0215d138+TICK_ALARM_QUEUE_TAIL)=alarm;
 *(u8 **)((u8 *)&data_0215d138+TICK_ALARM_QUEUE_HEAD)=alarm;
 func_020079a4(alarm);
}

/* Schedule a one-shot alarm after the requested delay while interrupts are disabled. */
void func_02007bb0(u8 *alarm, u64 delay, void *callback, void *callbackArgument) {
    u32 interruptState;
    if (alarm == NULL || *(void **)alarm != NULL) {
        func_02008414();
    }
    interruptState = func_02008128();
    *(u64 *)(alarm + TICK_ALARM_PERIOD) = 0;
    *(void **)alarm = callback;
    *(void **)(alarm + TICK_ALARM_ARGUMENT) = callbackArgument;
    func_02007a88(alarm, delay + func_02007904());
    func_0200813c(interruptState);
}

void func_02007c2c(void);
void func_02007c1c(void) { func_02007c2c(); }

