/* 36 functions from 0x0200F244 to 0x020101F8 (main), found by ds-decomp. */
#include "common.h"
#include "card_rom_read.h"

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
void func_0200f244(s32 tag, u32 data, BOOL err) {
    /* RTC PXI response handler: decode shared RTC raw data or finish a status write, then invoke the pending callback. */
    struct RtcRawDate {
        u32 year : 8;
        u32 month : 5;
        u32 dummy0 : 3;
        u32 day : 6;
        u32 dummy1 : 2;
        u32 week : 3;
        u32 dummy2 : 5;
    };
    struct RtcRawTime {
        u32 hour : 6;
        u32 dummy0 : 2;
        u32 minute : 7;
        u32 dummy1 : 1;
        u32 second : 7;
        u32 dummy2 : 9;
    };
    struct RtcRawAlarm {
        u32 week : 3;
        u32 dummy0 : 4;
        u32 we : 1;
        u32 hour : 6;
        u32 dummy1 : 1;
        u32 he : 1;
        u32 minute : 7;
        u32 me : 1;
        u32 dummy2 : 8;
    };
    struct RtcRawStatus2 {
        u16 int1_mode : 4;
        u16 dummy0 : 2;
        u16 int2_mode : 1;
        u16 dummy1 : 9;
    };
    s32 result;
    u8 command;
    u8 pxiResult;
    void (*cb)(s32, void *);

    if (err) {
        if (data_0215f078[7] != 0) {
            data_0215f078[7] = 0;
        }
        if (data_0215f078[1] != 0) {
            data_0215f078[1] = 0;
        }
        if (data_0215f078[2] != 0) {
            cb = (void (*)(s32, void *))data_0215f078[2];
            data_0215f078[2] = 0;
            cb(6, (void *)data_0215f078[5]);
        }
        return;
    }

    command = (u8)((data & 0x7f00) >> 8);
    pxiResult = (u8)(data & 0xff);

    if (command == 0x30) {
        if (data_0215f078[8] != 0) {
            ((void (*)(void))data_0215f078[8])();
        }
        return;
    }

    if (pxiResult == 0) {
        result = 0;
        switch (data_0215f078[6]) {
            case 0: {
                struct RtcRawDate *raw = (struct RtcRawDate *)0x02fffde8;
                s32 *dst = (s32 *)data_0215f078[3];
                dst[0] = func_0200f684(raw->year);
                dst[1] = func_0200f684(raw->month);
                dst[2] = func_0200f684(raw->day);
                dst[3] = func_0200f728(dst);
                break;
            }
            case 1: {
                struct RtcRawTime *raw = (struct RtcRawTime *)0x02fffdec;
                s32 *dst = (s32 *)data_0215f078[3];
                dst[0] = func_0200f684(raw->hour);
                dst[1] = func_0200f684(raw->minute);
                dst[2] = func_0200f684(raw->second);
                break;
            }
            case 2: {
                struct RtcRawDate *rawDate = (struct RtcRawDate *)0x02fffde8;
                struct RtcRawTime *rawTime = (struct RtcRawTime *)0x02fffdec;
                s32 *dst = (s32 *)data_0215f078[3];
                dst[0] = func_0200f684(*(u32 *)rawDate & 0xff);
                dst[1] = func_0200f684(rawDate->month);
                dst[2] = func_0200f684(rawDate->day);
                dst[3] = func_0200f728(dst);
                dst = (s32 *)data_0215f078[4];
                dst[0] = func_0200f684(rawTime->hour);
                dst[1] = func_0200f684(rawTime->minute);
                dst[2] = func_0200f684(rawTime->second);
                break;
            }
            case 3:
            case 4:
            case 5:
                break;
            case 6: {
                struct RtcRawStatus2 *st = (struct RtcRawStatus2 *)0x02fffdea;
                s32 *dst = (s32 *)data_0215f078[3];
                if (st->int1_mode == 4) {
                    *dst = 1;
                } else {
                    *dst = 0;
                }
                break;
            }
            case 7: {
                struct RtcRawStatus2 *st = (struct RtcRawStatus2 *)0x02fffdea;
                s32 *dst = (s32 *)data_0215f078[3];
                if (st->int2_mode != 0) {
                    *dst = 1;
                } else {
                    *dst = 0;
                }
                break;
            }
            case 8: {
                struct RtcRawAlarm *raw = (struct RtcRawAlarm *)0x02fffdec;
                s32 *dst = (s32 *)data_0215f078[3];
                dst[0] = raw->week;
                dst[1] = func_0200f684(raw->hour);
                dst[2] = func_0200f684(raw->minute);
                dst[3] = 0;
                if (raw->we) {
                    dst[3] += 1;
                }
                if (((struct RtcRawAlarm *)0x02fffdec)->he) {
                    dst[3] += 2;
                }
                if (((struct RtcRawAlarm *)0x02fffdec)->me) {
                    dst[3] += 4;
                }
                break;
            }
            case 9: {
                struct RtcRawStatus2 *st = (struct RtcRawStatus2 *)0x02fffdea;
                if (data_0215f078[7] == 0) {
                    if (*(s32 *)data_0215f078[3] == 1) {
                        if (st->int1_mode != 4) {
                            data_0215f078[7]++;
                            st->int1_mode = 4;
                            if (!func_0200f6ec()) {
                                data_0215f078[7] = 0;
                                result = 3;
                            }
                        }
                    } else {
                        if (st->int1_mode != 0) {
                            data_0215f078[7]++;
                            st->int1_mode = 0;
                            if (!func_0200f6ec()) {
                                data_0215f078[7] = 0;
                                result = 3;
                            }
                        }
                    }
                } else {
                    data_0215f078[7] = 0;
                }
                break;
            }
            case 10: {
                struct RtcRawStatus2 *st = (struct RtcRawStatus2 *)0x02fffdea;
                if (data_0215f078[7] == 0) {
                    if (*(s32 *)data_0215f078[3] == 1) {
                        if (st->int2_mode == 0) {
                            data_0215f078[7]++;
                            st->int2_mode = 1;
                            if (!func_0200f6ec()) {
                                data_0215f078[7] = 0;
                                result = 3;
                            }
                        }
                    } else {
                        if (st->int2_mode != 0) {
                            data_0215f078[7]++;
                            st->int2_mode = 0;
                            if (!func_0200f6ec()) {
                                data_0215f078[7] = 0;
                                result = 3;
                            }
                        }
                    }
                } else {
                    data_0215f078[7] = 0;
                }
                break;
            }
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
                break;
            default:
                data_0215f078[7] = 0;
                result = 4;
                break;
        }
    } else {
        data_0215f078[7] = 0;
        switch (pxiResult) {
            case 1:
                result = 4;
                break;
            case 2:
                result = 5;
                break;
            case 3:
                result = 1;
                break;
            case 4:
            default:
                result = 6;
                break;
        }
    }

    if (data_0215f078[7] == 0) {
        if (data_0215f078[1] != 0) {
            data_0215f078[1] = 0;
        }
        if (data_0215f078[2] != 0) {
            cb = (void (*)(s32, void *))data_0215f078[2];
            data_0215f078[2] = 0;
            cb(result, (void *)data_0215f078[5]);
        }
    }
}

u32 func_0200f684(u32 packedBcd) {
    /* Convert eight packed BCD digits to an integer, returning zero for invalid digits. */
    u32 value = 0;
    s32 digitIndex;
    u32 placeValue;
    for (digitIndex = 0; digitIndex < 8; digitIndex++) {
        if (((packedBcd >> (digitIndex << 2)) & 0xf) >= 10) {
            return 0;
        }
    }
    digitIndex = 0;
    placeValue = 1;
    for (; digitIndex < 8; digitIndex++) {
        value += ((packedBcd >> (digitIndex << 2)) & 0xf) * placeValue;
        placeValue *= 10;
    }
    return value;
}

s32 func_0200f6ec(void) {
    return func_0200f6fc(0x27);
}

/* Send a seven-bit RTC command through PXI and report whether it was queued. */
s32 func_0200f6fc(s32 command) {
    s32 queued = 0;
    if (func_0200a6e4(5, (command << 8) & 0x7f00, 0) >= 0) {
        queued = 1;
    }
    return queued;
}

/* Compute the Gregorian weekday from an RTC year, month and day. */
s32 func_0200f728(s32 *date) {
    s32 year = date[RTC_YEAR_WORD] + RTC_YEAR_EPOCH;
    s32 marchMonth = date[RTC_MONTH_WORD] - 2;
    s32 day = date[RTC_DAY_WORD];
    s32 century, yearInCentury;
    if (marchMonth < 1) {
        year--;
        marchMonth += RTC_MONTHS_PER_YEAR;
    }
    century = year / 100;
    yearInCentury = year % 100;
    return (day + (marchMonth * 26 - 2) / 10 + yearInCentury + yearInCentury / 4 + century / 4 + century * 5) % RTC_DAYS_PER_WEEK;
}

void func_0200f7e4(u8 *waitState) {
    /* Signal card-lock completion or retry its predicate at the next polling scanline. */
    if (((s32 (*)(void *))*(u32 *)(waitState + CARD_LOCK_WAIT_PREDICATE))(*(void **)(waitState + CARD_LOCK_WAIT_ARGUMENT)) != 0) {
        func_0200851c(waitState, CARD_LOCK_ACQUIRED_EVENT);
    } else {
        func_02007e58(waitState + CARD_LOCK_WAIT_ALARM, CARD_LOCK_POLL_SCANLINE, CARD_LOCK_POLL_SCANLINE + CARD_LOCK_POLL_DELAY, (void *)func_0200f7e4, waitState);
    }
}

BOOL func_0200f83c(u16 *arg0) {
    return func_02005da4(*arg0) == 0;
}

extern u32 data_0215f760[];
void func_02009008(void *, void *, u32);
s32 func_0200fbc0(void);
void func_0200fd18(void);
void func_020062d8(void *, void (*)(void), u32, void *, u32, u32);
void func_0200fbe8(void);
void func_02010dc8(void);
void func_02010e4c(void);
void func_0200f974(u32);
/* Initialize card transfer state, start its worker, and register the card IPC handlers once. */
void func_0200f858(void) {
    u8 *card = data_0215f120;
    if (*(u32 *)(card + CARD_COMMON_FLAGS)) return;
    *(u32 *)(card + CARD_COMMON_FLAGS) = 1;
    if (func_020081e0() == CARD_BOOT_FROM_CARD)
        func_02009008((void *)CARD_BOOT_HEADER, (void *)CARD_HEADER_COPY, CARD_HEADER_BYTES);
    *(u32 *)(card + CARD_READ_SOURCE) = 0;
    *(u32 *)(card + CARD_READ_DESTINATION) = 0;
    *(u32 *)(card + CARD_READ_SIZE) = 0;
    *(u32 *)(card + CARD_READ_DMA_CHANNEL) = -1;
    *(u32 *)(card + CARD_READ_DMA_OPERATIONS) = 0;
    *(u32 *)(card + CARD_COMMON_UNK_0C) = CARD_INITIAL_UNK_0C;
    *(u32 *)(card + CARD_COMMON_UNK_10) = CARD_INITIAL_UNK_10;
    data_0215f760[0] = 0;
    *(u32 *)(card + CARD_COMMON_PRIORITY) = CARD_WORKER_PRIORITY;
    func_0200fbc0();
    *(u32 *)(card + CARD_COMMON_CALLBACK_ARGUMENT) = 0;
    *(u32 *)(card + CARD_COMMON_WAIT_QUEUE) = 0;
    *(u32 *)(card + CARD_COMMON_CALLBACK) = 0;
    *(u32 *)(card + CARD_COMMON_WAIT_QUEUE_TAIL) = 0;
    func_020062d8(card + CARD_COMMON_THREAD, func_0200fd18, 0, card + CARD_COMMON_STACK_TOP, CARD_WORKER_STACK_SIZE, *(u32 *)(card + CARD_COMMON_PRIORITY));
    func_020065c8(card + CARD_COMMON_THREAD);
    func_0200fbe8();
    func_02010dc8();
    if (func_020081e0() == CARD_BOOT_FROM_CARD) func_0200f974(1);
    func_02010e4c();
}

u32 func_0200f94c(void) {
    return data_0215f0a0[0];
}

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
void func_0200f95c(void) {
    if (func_0200f94c() == 0) {
        func_02008414();
    }
}

extern s32 func_0200a6e4(s32, s32, s32);
s32 func_0200f6fc(s32 arg0);
void func_0200f974(u32 arg0) {
    data_0215f0a0[0] = arg0;
}

u32 func_0200f984(void) {
    return **(u32 **)data_0215f120;
}

void *func_0200f998(void) {
    return (void *)0x02fffa80;
}

void *func_0200f9a4(void) {
    return (void *)0x02fffe00;
}

void func_0200f9b0(CardRomLockRequest request) {
    /* Acquire card ownership and wait until the hardware ROM lock succeeds. */
    u8 waitState[CARD_LOCK_WAIT_BYTES];
    func_0200fa74((void *)(u32)request.lockId, 1);
    func_02008460(waitState);
    func_02007e44(waitState + CARD_LOCK_WAIT_ALARM);
    *(void **)(waitState + CARD_LOCK_WAIT_PREDICATE) = (void *)func_0200f83c;
    *(void **)(waitState + CARD_LOCK_WAIT_ARGUMENT) = &request;
    func_0200f7e4(waitState);
    func_02008474(waitState, 1, 0, 1);
}

void func_0200fa20(u32 arg0) {
    func_02005d88();
    func_0200faec(arg0, 1);
}

extern void func_0200fa74(void *, s32);
void func_0200fa3c(void *arg0) {
    func_0200fa74(arg0, 2);
}

/* Wait for the pending backup transfer to finish before releasing card ownership. */
void func_0200fa4c(u32 lockOwner) {
    if (func_020106ac() == 0) {
        func_020106a0();
    }
    func_0200faec(lockOwner, CARD_LOCK_TARGET_BACKUP);
}

#pragma optimization_level 2
void func_0200fa74(void *lockOwner, s32 lockTarget) {
    void *card = data_0215f120;
    u32 interruptState = func_02008128();
    /* Acquire recursive card ownership, sleeping until another owner releases it. */
    if (*(u32 *)((u8 *)card + CARD_LOCK_OWNER) == (u32)lockOwner) {
        if (*(u32 *)((u8 *)card + CARD_LOCK_TARGET) != (u32)lockTarget) func_02008414();
    } else {
        goto checkOwner;
waitForOwner:
        func_02006510((u8 *)card + CARD_LOCK_WAIT_QUEUE);
checkOwner:
        if (*(u32 *)((u8 *)card + CARD_LOCK_OWNER) != (u32)CARD_LOCK_NO_OWNER) goto waitForOwner;
        *(u32 *)((u8 *)card + CARD_LOCK_OWNER) = (u32)lockOwner;
        *(u32 *)((u8 *)card + CARD_LOCK_TARGET) = (u32)lockTarget;
    }
    *(u32 *)((u8 *)card + CARD_LOCK_DEPTH) += 1;
    func_0200813c(interruptState);
}
#pragma optimization_level 4
void func_0200faec(u32 lockOwner, s32 lockTarget) {
    u8 *card = data_0215f120;
    u32 interruptState = func_02008128();
    /* Release a recursive card lock and wake waiters when its nesting depth reaches zero. */
    if (*(u32 *)(card + CARD_LOCK_OWNER) != lockOwner || *(u32 *)(card + CARD_LOCK_DEPTH) == 0) {
        func_02008414();
    } else {
        if (*(u32 *)(card + CARD_LOCK_TARGET) != (u32)lockTarget) {
            func_02008414();
        }
        if (--*(u32 *)(card + CARD_LOCK_DEPTH) == 0) {
            *(u32 *)(card + CARD_LOCK_OWNER) = (u32)CARD_LOCK_NO_OWNER;
            *(u32 *)(card + CARD_LOCK_TARGET) = 0;
            func_02006560(card + CARD_LOCK_WAIT_QUEUE);
        }
    }
    func_0200813c(interruptState);
}

u32 func_0200fb6c(void) {
    return (func_020081e0() == 1) ? 7 : 3;
}

/* Wait for the shared card operation to finish without reserving a callback. */
void func_0200fb84(void) {
    func_0200fd64(data_0215f120, 0, 0, 0);
}

extern u8 data_0215f0c0[];
typedef struct Link { void *unused; void *arg; void (*cb)(void *, u32, u32); } Link;
extern Link *data_0215f640;
extern void func_02008e68(s32, void *, s32);
extern void func_02006dc4(void *, s32);
extern void func_0200a674(s32, void *);
extern void func_0200fedc(u32, u32, u32);
BOOL func_0200fba4(void) {
    return (*(u32 *)(data_0215f120 + 4) & 4) == 0;
}

/* Initialize card ownership with no owner, no nesting, and an empty wait queue. */
s32 func_0200fbc0(void) {
    u32 *card = (u32 *)data_0215f120;
    s32 zero = 0;
    card[CARD_LOCK_OWNER / sizeof(u32)] = CARD_LOCK_NO_OWNER;
    card[CARD_LOCK_DEPTH / sizeof(u32)] = zero;
    card[CARD_LOCK_TARGET / sizeof(u32)] = zero;
    card[(CARD_LOCK_WAIT_QUEUE + sizeof(u32)) / sizeof(u32)] = zero;
    card[CARD_LOCK_WAIT_QUEUE / sizeof(u32)] = zero;
    return zero;
}

void func_0200fbe8(void) {
    /* Clear and flush the shared card command buffer, then install its PXI handler. */
    *(void **)data_0215f120 = data_0215f0c0;
    func_02008e68(0, data_0215f0c0, CARD_IPC_COMMAND_BYTES);
    func_02006dc4(data_0215f0c0, CARD_IPC_COMMAND_BYTES);
    func_0200a674(CARD_IPC_FIFO_TAG, (void *)func_0200fedc);
}

#pragma opt_common_subs off
