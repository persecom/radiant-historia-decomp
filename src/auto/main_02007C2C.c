/* 48 functions from 0x02007C2C to 0x02008BF4 (main), found by ds-decomp. */
#include "common.h"
extern volatile u32 data_0215d17c[8];
extern u32 func_02005870(u32);
extern void func_02008bf4(void);
extern u8 data_027e0000[];
extern u16 data_0215d138;
extern u64 func_02007904(void);
extern void func_020079a4(u8 *);
extern void func_02007a88(void *, u64);

extern u8 data_04000247;
extern u8 data_0215d144[20];
typedef struct { s32 f0; s32 f1; s32 f2; s32 f3; s32 f4; } D;
extern u32 data_0215d15c;
extern u16 data_0215d160[10];
extern u32 func_02008354(u32);
extern void *data_0215d174[2];
extern void func_02008444(void);
extern void func_02006510(void *);
extern u16 data_0215d158;
extern void func_02009008(u32, u32, u32);
extern void func_0200a56c(void);
extern s32 func_0200a6c0(s32, s32);
extern void func_0200a674(s32, void *);
extern void func_02005a84(void);
extern u32 func_02005df8(void);
extern void func_0200f9b0(u32);
extern void func_02005988(u32);
extern void func_02005a14(s32);
extern void func_02008a00(void);
extern void func_02005ab4(s32);
extern u32 func_02007664(void);
extern void func_01ff81b8(void);
extern void func_02008e08(void *, void *, u32);
extern u32 func_02008128(void);
extern void func_02008454(void);
extern void func_020081a4(u32);
extern u32 func_020081f0(void);
extern void func_020059e4(u32);
extern void func_02007ee4();
extern void func_02008414(void);
extern u32 func_020080d8(u32 arg0);
extern void func_0200813c(u32 arg0);
extern void func_020057e8(u32 irq, void (*handler)(void));
extern void func_020026e0(s32 count);
extern void func_020059b4(u32 irq);
extern void func_02007f24(void);
extern void func_02007dd4(u8 *);
/* Dispatch the due tick alarm, requeue periodic alarms, and arm the next deadline. */
void func_02007c2c(void) {
    u8 *alarm;
    u8 *next;
    u64 currentTick;
    void (*callback)(void *);
    *(volatile u16 *)TICK_ALARM_TIMER_CONTROL = 0;
    func_020059e4(TICK_ALARM_IRQ_MASK);
    *(volatile u32 *)((u32)data_027e0000 + TICK_ALARM_IRQ_CHECK_OFFSET) |= TICK_ALARM_IRQ_MASK;
    currentTick = func_02007904();
    alarm = *(u8 **)((u8 *)&data_0215d138 + TICK_ALARM_QUEUE_HEAD);
    if (!alarm) return;
    if (currentTick < *(u64 *)(alarm + TICK_ALARM_DEADLINE)) { func_020079a4(alarm); return; }
    next = *(u8 **)(alarm + TICK_ALARM_NEXT);
    *(u8 **)((u8 *)&data_0215d138 + TICK_ALARM_QUEUE_HEAD) = next;
    if (!next) *(u8 **)((u8 *)&data_0215d138 + TICK_ALARM_QUEUE_TAIL) = NULL;
    else *(u32 *)(next + TICK_ALARM_PREVIOUS) = 0;
    callback = *(void (**)(void *))(alarm + TICK_ALARM_CALLBACK);
    if (*(u64 *)(alarm + TICK_ALARM_PERIOD) == 0) *(u32 *)(alarm + TICK_ALARM_CALLBACK) = 0;
    if (callback) callback(*(void **)(alarm + TICK_ALARM_ARGUMENT));
    if (*(u64 *)(alarm + TICK_ALARM_PERIOD) != 0) {
        *(void (**)(void *))(alarm + TICK_ALARM_CALLBACK) = callback;
        func_02007a88(alarm, 0);
    }
    alarm = *(u8 **)((u8 *)&data_0215d138 + TICK_ALARM_QUEUE_HEAD);
    if (alarm) func_020079a4(alarm);
}

/* Initialize the scanline alarm queue once and disable its VCount interrupt. */
void func_02007d18(void) {
    if (*(u16 *)data_0215d144 != 0) {
        return;
    }
    *(u16 *)data_0215d144 = 1;
    *(u32 *)(data_0215d144 + VALARM_QUEUE_HEAD) = 0;
    *(u32 *)(data_0215d144 + VALARM_QUEUE_TAIL) = 0;
    func_020059e4(VALARM_IRQ_MASK);
    *(u32 *)(data_0215d144 + VALARM_QUEUE_FRAME) = 0;
    *(u32 *)(data_0215d144 + 4) = 0;
}

void func_02007d58(u8 *alarm) {
    /* Insert stably by frame then scanline, rearming the interrupt for a new head. */
    u8 *current = *(u8 **)(data_0215d144 + VALARM_QUEUE_HEAD);
    u8 *previous;
    u32 frame;
    u32 currentFrame;
    if (current != NULL) {
        frame = *(u32 *)(alarm + VALARM_FRAME);
        while (1) {
            currentFrame = *(u32 *)(current + VALARM_FRAME);
            if (currentFrame < frame) goto next;
            if (currentFrame != frame) goto insert;
            if (*(s16 *)(current + VALARM_SCANLINE) <= *(s16 *)(alarm + VALARM_SCANLINE)) goto next;
insert:
            previous = *(u8 **)(current + VALARM_PREVIOUS);
            *(u8 **)(alarm + VALARM_PREVIOUS) = previous;
            *(u8 **)(alarm + VALARM_NEXT) = current;
            *(u8 **)(current + VALARM_PREVIOUS) = alarm;
            if (previous != NULL) {
                *(u8 **)(previous + VALARM_NEXT) = alarm;
                return;
            }
            *(u8 **)(data_0215d144 + VALARM_QUEUE_HEAD) = alarm;
            func_02007ee4();
            return;
next:
            current = *(u8 **)(current + VALARM_NEXT);
            if (current == NULL) goto append;
        }
    } else {
append:
        func_02007dd4(alarm);
    }
}

/* Append a scanline alarm, arming the interrupt when the queue was empty. */
void func_02007dd4(u8 *alarm)
{
  u8 *queueAfterAppend;
  u8 *queue = data_0215d144;
  u8 *tail = *((u8 **) (queue + VALARM_QUEUE_TAIL));
  u8 *emptyQueue;
  *((u8 **) (alarm + VALARM_PREVIOUS)) = tail;
  *((u8 **) (alarm + VALARM_NEXT)) = NULL;
  *((u8 **) (queue + VALARM_QUEUE_TAIL)) = alarm;
  queueAfterAppend = queue;
  if (tail != NULL)
  {
    *((u8 **) (tail + VALARM_NEXT)) = alarm;
    return;
  }
  emptyQueue = queueAfterAppend;
  *((u8 **) (emptyQueue + VALARM_QUEUE_HEAD)) = alarm;
  func_02007ee4();
}

/* Unlink a scanline alarm, updating the queue endpoints when necessary. */
void func_02007e0c(u8 *alarm) {
    u8 *previousAlarm;
    u8 *nextAlarm;
    if (alarm == NULL) {
        return;
    }
    previousAlarm = *(u8 **)(alarm + VALARM_PREVIOUS);
    nextAlarm = *(u8 **)(alarm + VALARM_NEXT);
    if (nextAlarm != NULL) {
        *(u8 **)(nextAlarm + VALARM_PREVIOUS) = previousAlarm;
    } else {
        *(u8 **)(data_0215d144 + VALARM_QUEUE_TAIL) = previousAlarm;
    }
    if (previousAlarm != NULL) {
        *(u8 **)(previousAlarm + VALARM_NEXT) = nextAlarm;
    } else {
        *(u8 **)(data_0215d144 + VALARM_QUEUE_HEAD) = nextAlarm;
    }
}

void func_02007e44(u32 *arg0) {
    arg0[0] = 0;
    arg0[2] = 0;
    arg0[8] = 0;
}

extern void func_02008ab4(int, u32, u32, u32);
extern void func_01ff845c(u32, const void *, void *, u32, u32);
/* Schedule a one-shot scanline alarm, deferring to the next frame if its scanline has passed. */
void func_02007e58(u8 *alarm, s16 scanline, s16 allowedDelay, void *handler, void *argument) {
    u32 interruptState = func_02008128();
    u32 currentScanline;
    u32 frame;

    if (alarm == NULL || *(void **)alarm != NULL) {
        func_02008414();
    }

    currentScanline = *(volatile u16 *)VALARM_VCOUNT_REGISTER;
    frame = func_020080d8(currentScanline);
    *(u32 *)(alarm + VALARM_PERIODIC) = 0;
    if (scanline <= (s32)currentScanline) {
        frame++;
    }

    *(u32 *)(alarm + VALARM_FRAME) = frame;
    *(s16 *)(alarm + VALARM_SCANLINE) = scanline;
    *(s16 *)(alarm + VALARM_DELAY) = allowedDelay;
    *(void **)(alarm + VALARM_HANDLER) = handler;
    *(void **)(alarm + VALARM_ARGUMENT) = argument;
    *(u32 *)(alarm + VALARM_CANCELLED) = 0;

    func_02007d58(alarm);
    func_0200813c(interruptState);
}

/* Arm the scanline alarm by installing its handler and enabling VCount interrupts. */
void func_02007ee4(u8 *alarm) {
    func_020057e8(VALARM_IRQ_MASK, func_02007f24);
    func_020026e0(*(s16 *)(alarm + VALARM_SCANLINE));
    *(volatile u16 *)VALARM_DISPLAY_STATUS_REGISTER |= VALARM_VCOUNT_IRQ_ENABLE;
    func_020059b4(VALARM_IRQ_MASK);
}

extern s32 func_0200808c(u8 *, s32, s32);
extern void func_02007e0c(u8 *);
void func_02007f24(void) {
    /* Dispatch due scanline alarms and reschedule periodic or late alarms. */
    u8 *alarm;
    u16 displayStatus;
    u16 scanline;
    u32 frame;
    s32 alarmStatus;
    void (*callback)(void *);

    func_020059e4(4);
    *(volatile u16 *)0x04000004 &= 0xffdf;
    *(volatile u32 *)((u32)data_027e0000 + 0x3ff8) |= 4;
    displayStatus = *(volatile u16 *)0x04000004;
    func_020080d8(((((s32)displayStatus >> 8) & 0xff) | (((s32)displayStatus << 1) & 0x100)) - 1);

    alarm = *(u8 **)(data_0215d144 + VALARM_QUEUE_HEAD);
    while (alarm != NULL) {
        scanline = *(volatile u16 *)0x04000006;
        frame = func_020080d8(scanline);
        alarmStatus = func_0200808c(alarm, frame, scanline);

        switch (alarmStatus) {
        case VALARM_PENDING:
            func_02007ee4(alarm);
            scanline = *(volatile u16 *)0x04000006;
            if (*(s16 *)(alarm + VALARM_SCANLINE) != scanline || *(u32 *)(alarm + VALARM_FRAME) != frame) {
                return;
            }
            func_020059e4(4);
            *(volatile u16 *)0x04000004 &= 0xffdf;
            func_02005a14(4);
            /* fallthrough */
        case VALARM_READY:
            callback = *(void (**)(void *))alarm;
            func_02007e0c(alarm);
            *(u32 *)alarm = 0;
            if (callback != NULL) {
                callback(*(void **)(alarm + VALARM_ARGUMENT));
            }
            if (*(u32 *)(alarm + VALARM_PERIODIC) != 0 && *(u32 *)(alarm + VALARM_CANCELLED) == 0) {
                *(void (**)(void *))alarm = callback;
                goto reinsert;
            }
            break;
        case VALARM_LATE:
            func_02007e0c(alarm);
        reinsert:
            *(u32 *)(alarm + VALARM_FRAME) = *(u32 *)(data_0215d144 + VALARM_QUEUE_FRAME) + 1;
            func_02007d58(alarm);
            break;
        }
        alarm = *(u8 **)(data_0215d144 + VALARM_QUEUE_HEAD);
    }
}

/* Classify a scanline alarm as pending, within its allowed delay, or late. */
s32 func_0200808c(u8 *alarm, s32 currentFrame, s32 currentScanline) {
    s32 frameDelta = currentFrame - *(s32 *)(alarm + VALARM_FRAME);
    s32 scanlineDelta = currentScanline - *(s16 *)(alarm + VALARM_SCANLINE);
    if (frameDelta < 0 || (frameDelta == 0 && scanlineDelta < 0)) return VALARM_PENDING;
    if (scanlineDelta < 0) scanlineDelta += VALARM_SCANLINES_PER_FRAME;
    if (scanlineDelta <= *(s16 *)(alarm + VALARM_DELAY)) return VALARM_READY;
    return VALARM_LATE;
}

#pragma opt_propagation off
extern u8 data_0215d144[];
#pragma optimization_level 3
extern void func_0200813c(u32);
#pragma push
#pragma opt_scheduling off
