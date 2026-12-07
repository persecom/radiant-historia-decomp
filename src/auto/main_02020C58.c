/* 27 functions from 0x02020C58 to 0x02021C48 (main), found by ds-decomp. */
#include "common.h"
extern u8 *data_02160204;
typedef struct { u8 value:1; u8 rest:7; } SaveFlag_02021ac4;

extern void func_021072d0(u32, u32, u32);
extern u32 func_02107294(void);
extern void func_02107334(u32, u32, u32);
extern void func_020106a0(void);
extern u32 func_0200f984(void);
extern void func_0210d220(void);
s32 func_02021284(void);
void func_02021618(void);

extern void (*ARM9_CTOR_START[])(void);
extern u32 *data_02162730;
extern u32 func_021155c8(u32);
extern void func_0210d85c(s32);
extern u32 func_021154a4(u32);
extern void func_021154f4(u32, u32);
extern void func_021156bc(s32, u32);
extern void func_021160c0(void *, s32, s32);
extern void func_0210d114(u32, void *);
extern void func_0211568c(s32, u32);
extern u8 data_02145fc8[];
extern void *data_02155c80;
extern s32 data_02160050;
extern u32 data_02160054[];
extern u8 data_02160064[];
extern u32 *data_02160078;
extern u32 *data_021626f0;
extern void func_020213c4(void *, s32, u32);
extern void func_0210d9e4(u8 *);
extern void func_0210da14(void *);
void func_020211f0(void *arg0, s32 arg1);
void func_0202147c(s32 arg0);
void func_02021514(void);
void func_02021bd0(s32);
double _ddiv(double a, double b) { return a / b; }

void func_0202119c(void) {
}

/* Invoke the null-terminated ARM9 static constructor table in order. */
void func_020211a0(void) {
    void (**constructor)(void) = ARM9_CTOR_START;
    while (constructor != 0 && *constructor != 0) {
        (*constructor)();
        constructor++;
    }
}

u32 func_020211d0(void) {
    /* Return the sound resource heap's allocatable space in kibibytes. */
    return func_021155c8(*data_02162730) >> 10;
}

void func_020211f0(void *destination, s32 resourceId) {
    /* Reclaim checkpointed heap groups under pressure, then load the requested resource. */
    if (data_02162730[RESOURCE_HEAP_CHECKPOINT_WORD] == 0) {
        if (func_020211d0() <= RESOURCE_HEAP_CHECKPOINT_KIB) {
            data_02162730[RESOURCE_HEAP_CHECKPOINT_WORD] = func_021154a4(data_02162730[RESOURCE_HEAP_HANDLE_WORD]);
        }
    } else {
        if (func_020211d0() < RESOURCE_HEAP_ROLLBACK_KIB) {
            func_0210d85c(0);
            func_021154f4(data_02162730[RESOURCE_HEAP_HANDLE_WORD], data_02162730[RESOURCE_HEAP_CHECKPOINT_WORD]);
        }
    }
    func_021156bc(resourceId, data_02162730[RESOURCE_HEAP_HANDLE_WORD]);
    func_021160c0(destination, 0, resourceId);
}

/* Initialize the sound archive heap and save its initial allocation checkpoint. */
s32 func_02021284(void) {
    s32 checkpoint;
    func_0210d114(SOUND_ARCHIVE_HEAP_BYTES, data_02145fc8);
    data_02155c80 = (void *)func_020211f0;
    func_0211568c(0, data_02162730[RESOURCE_HEAP_HANDLE_WORD]);
    checkpoint = func_021154a4(data_02162730[RESOURCE_HEAP_HANDLE_WORD]);
    data_02160050 = checkpoint;
    data_02162730[RESOURCE_HEAP_CHECKPOINT_WORD] = 0;
    return checkpoint;
}

s32 func_020212ec(void) {
    func_0210d220();
    return func_02021284();
}

/* Roll the sound archive heap back to its initial checkpoint and clear the pressure checkpoint. */
s32 func_020212fc(void) {
    if (data_02160050 <= 0) {
        return 0;
    }
    func_021154f4(data_02162730[RESOURCE_HEAP_HANDLE_WORD], data_02160050);
    data_02162730[RESOURCE_HEAP_CHECKPOINT_WORD] = 0;
    return 1;
}

void func_02021340(s32 arg0) {
    (void)arg0;
}

s32 func_02021344(u32 failureArgument) {
    /* Probe backup access and invoke the failure hook when the probe fails. */
    s32 backupAccessible = func_0210723c();
    if (backupAccessible == 0) {
        func_02021340((s32)failureArgument);
    }
    return backupAccessible;
}

u32 func_02021368(u8 *payload, u32 length) {
    /* Compute the save payload checksum with byte-dependent rotations and a nonzero fallback. */
    u32 checksum = SAVE_CHECKSUM_SEED;
    u32 byteIndex = 0;
    if (byteIndex < length) {
        for (; byteIndex < length; byteIndex++) {
            u32 byteSum = *payload++ + checksum;
            u32 rotation = (byteIndex + byteSum) & 0x1f;
            checksum += (byteSum << rotation) | (byteSum >> (0x20 - rotation));
        }
    }
    if (checksum == 0) {
        checksum = SAVE_CHECKSUM_NONZERO_FALLBACK;
    }
    return checksum;
}

void func_020213c4(void *buffer, s32 length, u32 key) {
    /* XOR each byte with the sum of the key's bytes, using a nonzero fallback. */
    u8 *cursor = (u8 *)buffer;
    u8 *end = cursor + length;
    u8 *keyBytes = (u8 *)&key;
    u8 mask = keyBytes[0] + keyBytes[1] + keyBytes[2] + keyBytes[3];
    if (mask == 0) {
        mask = BUFFER_XOR_FALLBACK_MASK;
    }
    if (cursor >= end) {
        return;
    }
    do {
        *cursor = *cursor ^ mask;
        cursor++;
    } while (cursor < end);
}

extern s32 func_0210723c(void);
extern void func_0210d9e4(u8 *);
#pragma optimization_level 3
