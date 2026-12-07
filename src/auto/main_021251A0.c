/* 54 functions from 0x021251A0 to 0x02126134 (main), found by ds-decomp. */
#include "common.h"
extern char data_02156390[], data_021563a0[];
s32 func_0212646c(void *);
void func_02126434(void *);
void func_02126480(void);
void func_021382fc(s32, s32, void (*)(void), void *, void *);
void *func_021264a8(void *, u32);
s32 func_02126504(void *);
void func_021265d4(void *, void *);
void func_02125f64(u8 *);
void func_02126c20(void *);
void func_021260ec(void *, void *);
extern char data_0215640c[48];
extern char data_0215643c[60];
extern char data_02156478[56];

extern void (*const data_02144f70[])(u32, u32, u32);
extern void func_02006dc4(u32, u32);
extern s32 func_02125074(void *);
extern u16 func_02125054(void *, u16);
extern u32 data_02173180[5];
typedef struct {
    u32 f0, f4, f8, fc, f10;
} Header_02173180;
extern void func_02125524(s32, s32, s32, s32, s32);
extern void func_0212e610(void);
extern s32 func_02125708(u32 *);
extern s32 func_0212508c(u8 *);
extern u8 data_02173198[];
extern u8 data_02173194;
extern u32 data_021561f4[];
extern void func_02125e68(u32, u32);
extern void **func_02125dc4(void *);
extern s32 func_021269c8(void *);
extern void func_02125e20(void *);
extern void func_02126940(void *, void *);
extern void func_02126970(void *);
extern u8 data_0217319c[];
extern u8 data_02173354[];
extern char data_02156388[];
extern void func_0200baa4(void *);
extern void func_02126998(void *, s32);
extern void func_02015a10(void *, const char *, u32, u32);
extern void func_02008f74(void *, s32, u32);
extern void func_0212e7f0(u32, void *);
extern void func_0212ebd8(void);
extern void func_0212c0b8(void);
extern void func_02126844(void);
extern void func_02126bd0(void);
extern void func_0212e7e4(void *, s32);
extern void func_02134844(s32, s32);
extern u8 data_02156328[];
extern void func_02125e48(void *, void *);
extern void func_02125e64(void);
static inline s32 func_02125e20_check(u8 *p) {
    if (*(u32 *)(p + 0x28) & 0x10) {
        return 1;
    }
    return 0;
}

extern void func_02003ab8(void);
void func_021251a0(void) {
    func_02003ab8();
}

extern void func_02003b98(void);
void func_021251ac(void) {
    func_02003b98();
}

extern void func_020036b8(void);
void func_021251b8(void) {
    func_020036b8();
}

extern void func_020035f8(void);
void func_021251c4(void) {
    func_020035f8();
}

extern void func_02004138(void);
extern void func_02004180(u32, u32, u32);
extern void func_020041f0(void);
/* Upload main OBJ extended palette bytes and restore the original VRAM bank mapping. */
void func_021251d0(u32 sourceAddress, u32 paletteOffset, u32 byteCount) {
    func_02004138();
    func_02004180(sourceAddress, paletteOffset, byteCount);
    func_020041f0();
}

extern void func_02003ff8(void);
extern void func_02004084(u32, u32, u32);
extern void func_020040f8(void);
/* Upload main BG extended palette bytes and restore the original VRAM bank mapping. */
void func_021251fc(u32 sourceAddress, u32 paletteOffset, u32 byteCount) {
    func_02003ff8();
    func_02004084(sourceAddress, paletteOffset, byteCount);
    func_020040f8();
}

extern void func_02003770(void);
void func_02125228(void) {
    func_02003770();
}

extern void func_02003830(void);
void func_02125234(void) {
    func_02003830();
}

extern void func_02003ce8(void);
void func_02125240(void) {
    func_02003ce8();
}

extern void func_02003dc8(void);
void func_0212524c(void) {
    func_02003dc8();
}

extern void func_02003ea8(void);
void func_02125258(void) {
    func_02003ea8();
}

extern void func_02003f88(void);
void func_02125264(void) {
    func_02003f88();
}

extern void func_02003968(void);
void func_02125270(void) {
    func_02003968();
}

extern void func_02003a48(void);
void func_0212527c(void) {
    func_02003a48();
}

extern void func_02003b28(void);
void func_02125288(void) {
    func_02003b28();
}

extern void func_02003c08(void);
void func_02125294(void) {
    func_02003c08();
}

void func_021252a0(void) {
    func_02003b28();
}

void func_021252ac(void) {
    func_02003c08();
}

extern void func_02003714(void);
void func_021252b8(void) {
    func_02003714();
}

extern void func_0200365c(void);
void func_021252c4(void) {
    func_0200365c();
}

extern void func_020042e4(void);
extern void func_020042fc(u32, u32, u32);
extern void func_02004364(void);
/* Upload sub OBJ extended palette bytes and restore the original VRAM bank mapping. */
void func_021252d0(u32 sourceAddress, u32 paletteOffset, u32 byteCount) {
    func_020042e4();
    func_020042fc(sourceAddress, paletteOffset, byteCount);
    func_02004364();
}

extern void func_0200422c(void);
extern void func_02004244(u32, u32, u32);
extern void func_020042ac(void);
/* Upload sub BG extended palette bytes and restore the original VRAM bank mapping. */
void func_021252fc(u32 sourceAddress, u32 paletteOffset, u32 byteCount) {
    func_0200422c();
    func_02004244(sourceAddress, paletteOffset, byteCount);
    func_020042ac();
}

extern void func_020037d4(void);
void func_02125328(void) {
    func_020037d4();
}

extern void func_02003894(void);
void func_02125334(void) {
    func_02003894();
}

/* Flush the source cache range, then dispatch a queued VRAM upload by transfer type. */
void func_02125340(u32 *transfer) {
    void (*upload)(u32, u32, u32) = data_02144f70[transfer[0]];
    func_02006dc4(transfer[1], transfer[3]);
    upload(transfer[1], transfer[2], transfer[3]);
}

void func_02125374(u8 *arg0) {
    *(u16 *)(arg0 + 0xa) = 0;
    *(u16 *)(arg0 + 8) = 0;
    *(u16 *)(arg0 + 0xc) = 0;
    *(u32 *)(arg0 + 0x10) = 0;
}

/* Commit one transfer-queue entry unless the queue is full. */
s32 func_0212538c(u8 *queue) {
    if (func_02125074(queue) != 0) {
        return 0;
    }
    *(u16 *)(queue + TRANSFER_QUEUE_WRITE_INDEX) = func_02125054(queue, *(u16 *)(queue + TRANSFER_QUEUE_WRITE_INDEX));
    *(u16 *)(queue + TRANSFER_QUEUE_COUNT) += 1;
    return 1;
}

u8 *func_021253c8(u8 *arg0) {
    return *(u8 **)(arg0 + 0) + (*(u16 *)(arg0 + 8) << 4);
}

u8 *func_021253d8(u8 *arg0) {
    return *(u8 **)(arg0 + 0) + (*(u16 *)(arg0 + 0xa) << 4);
}

s32 func_021253e8(u8 *queue) {
    /* Remove the oldest transfer, returning zero when the ring is empty. */
    if (func_0212508c(queue) != 0) {
        return 0;
    }
    *(u16 *)(queue + TRANSFER_QUEUE_READ_INDEX) = func_02125054(queue, *(u16 *)(queue + TRANSFER_QUEUE_READ_INDEX));
    *(u16 *)(queue + TRANSFER_QUEUE_COUNT) -= 1;
    return 1;
}

#pragma opt_schedule off
/* Configure deferred transfer storage and capacity, then reset the trailing queue state. */
void func_02125424(u32 storageAddress, u32 capacity) {
    data_02173180[TRANSFER_QUEUE_STORAGE / 4] = storageAddress;
    data_02173180[TRANSFER_QUEUE_CAPACITY / 4] = capacity;
    func_02125374((u8 *)&data_02173180[2]);
}
#pragma opt_schedule reset
void func_02125448(void) {
    /* Drain deferred transfers and subtract each completed request from the pending byte total. */
    u8 *request = func_021253c8((u8 *)data_02173180);
    if (!func_021253e8((u8 *)data_02173180)) return;
    do {
        func_02125340((u32 *)request);
        *(u32 *)((u8 *)data_02173180 + 0x10) -= *(u32 *)(request + 0xc);
        request = func_021253c8((u8 *)data_02173180);
    } while (func_021253e8((u8 *)data_02173180));
}

s32 func_021254a8(s32 operation, s32 destination, s32 source, s32 byteCount) {
    /* Queue a deferred transfer and add its byte count to the pending total. */
    u8 *request;
    if (func_02125074((u8 *)data_02173180) != 0) {
        return 0;
    }
    request = func_021253d8((u8 *)data_02173180);
    *(s32 *)(request + 0) = operation;
    *(s32 *)(request + 4) = source;
    *(s32 *)(request + 8) = destination;
    *(s32 *)(request + 0xc) = byteCount;
    func_0212538c((u8 *)data_02173180);
    *(s32 *)((u8 *)data_02173180 + 0x10) += *(s32 *)(request + 0xc);
    return 1;
}

void func_02125510(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_02125524(arg0, arg1, arg2, arg3, 0);
}

#pragma push
#pragma opt_lifetimes off
