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

extern s32 func_0210723c(void);
extern void func_0210d9e4(u8 *);
#pragma optimization_level 3

#pragma optimization_level reset

void func_0202147c(s32 result) {
    /* Finish the save operation, unregister its task and restore the saved context word. */
    func_0210da14(data_02160064);
    data_02160054[SAVE_LOAD_TASK_CALLBACK_INDEX] = 0;
    data_02160054[SAVE_LOAD_RESULT_INDEX] = result;
    switch (result) {
    case SAVE_RESULT_WRITE_ERROR:
        func_02021340(0);
        break;
    case SAVE_RESULT_IO_ERROR:
        func_02021340(1);
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 6:
    default:
        break;
    }
    if (data_02160054[SAVE_LOAD_REPAIR_INDEX] != 0) {
        data_02160054[SAVE_LOAD_REPAIR_INDEX] = 0;
    }
    if (data_021626f0 != NULL) {
        *data_021626f0 = data_02160054[SAVE_LOAD_SAVED_CONTEXT_INDEX];
        data_02160054[SAVE_LOAD_SAVED_CONTEXT_INDEX] = 0;
    }
}

/* Toggle save payload encoding using the checksum as the XOR key. */
void func_02021514(void) {
    u32 *saveRecord = data_02160078;
    func_020213c4(saveRecord + SAVE_RECORD_PAYLOAD_WORD, SAVE_RECORD_PAYLOAD_SIZE, saveRecord[SAVE_RECORD_CHECKSUM_WORD]);
}

/* Decode an encoded save payload before completing the save operation. */
void func_0202153c(s32 result) {
    if (data_02160054[SAVE_LOAD_REPAIR_INDEX] != 0) {
        data_02160054[SAVE_LOAD_REPAIR_INDEX] = 0;
        func_02021514();
    }
    func_0202147c(result);
}

s32 func_02021570(u32 *saveHeader, u32 expectedKind, u32 expectedRecordBytes) {
    /* Validate the save signature, reserved word, record kind, and record size. */
    if (saveHeader[0] != SAVE_HEADER_MAGIC) {
        return 0;
    }
    if (saveHeader[1] != 0) {
        return 0;
    }
    if (((u16 *)saveHeader)[6] != expectedKind) {
        return 0;
    }
    if (((u16 *)saveHeader)[7] != expectedRecordBytes) {
        return 0;
    }
    return 1;
}

/* Validate the loaded save header, decode its payload, and verify its checksum. */
s32 func_020215bc(void) {
    void *saveRecord = data_02160078;
    u32 recordSize = SAVE_SLOT_RECORD_SIZE;
    s32 valid = 0;
    if (func_02021570(saveRecord, valid, recordSize) == 0) {
        return valid;
    }
    func_02021514();
    if (*(u32 *)((u8 *)saveRecord + SAVE_RECORD_CHECKSUM_WORD * sizeof(u32)) == func_02021368((u8 *)saveRecord + SAVE_HEADER_BYTES, recordSize - SAVE_HEADER_BYTES)) {
        valid = 1;
    }
    return valid;
}

/* Write the selected save slot's primary record, then its backup copy. */
void func_02021618(void) {
    u32 *saveRecord = data_02160078;
    switch (data_02160054[SAVE_LOAD_PHASE_INDEX]) {
    case 0:
        if (func_02021344(0) == 0) {
            func_0202153c(SAVE_RESULT_UNAVAILABLE);
            data_02160204[SAVE_LOAD_FLAGS_OFFSET] |= SAVE_WRITE_FAILED;
            data_02160204[SAVE_LOAD_FLAGS_OFFSET] |= SAVE_LOAD_WARNING;
            return;
        }
        saveRecord[SAVE_RECORD_TIMESTAMP_WORD] = func_0210e600();
        saveRecord[SAVE_RECORD_CHECKSUM_WORD] = func_02021368((u8 *)(saveRecord + SAVE_RECORD_PAYLOAD_WORD), SAVE_RECORD_PAYLOAD_SIZE);
        data_02160054[SAVE_LOAD_REPAIR_INDEX] = 1;
        func_02021514();
        func_021072d0(data_02160204[SAVE_SELECTED_SLOT_OFFSET] * SAVE_SLOT_STRIDE, (u32)saveRecord, SAVE_SLOT_RECORD_SIZE);
        data_02160054[SAVE_LOAD_PHASE_INDEX]++;
        return;
    case 1:
        if (func_02107294() != 0) return;
        if (func_0200f984() == 0) {
            func_021072d0(data_02160204[SAVE_SELECTED_SLOT_OFFSET] * SAVE_SLOT_STRIDE + SAVE_SLOT_BACKUP_OFFSET, (u32)saveRecord, SAVE_SLOT_RECORD_SIZE);
            data_02160054[SAVE_LOAD_PHASE_INDEX]++;
            return;
        }
        data_02160204[SAVE_LOAD_FLAGS_OFFSET] |= SAVE_WRITE_FAILED;
        data_02160204[SAVE_LOAD_FLAGS_OFFSET] |= SAVE_LOAD_WARNING;
        func_0202153c(SAVE_RESULT_WRITE_ERROR);
        return;
    case 2:
        if (func_02107294() != 0) return;
        if (func_0200f984() == 0) { func_0202153c(SAVE_RESULT_OK); return; }
        data_02160204[SAVE_LOAD_FLAGS_OFFSET] |= SAVE_WRITE_FAILED;
        data_02160204[SAVE_LOAD_FLAGS_OFFSET] |= SAVE_LOAD_WARNING;
        func_0202153c(SAVE_RESULT_WRITE_ERROR);
        return;
    }
}

extern void func_0200f998(void);
extern s32 func_020215bc(void);
extern void func_0210e620(u32);
void func_020217b4(void) {
    /* Load and validate both save copies, repairing the primary from a valid backup when needed. */
    u32 *saveRecord = data_02160078;
    switch ((s32)data_02160054[SAVE_LOAD_PHASE_INDEX]) {
    case SAVE_LOAD_BEGIN:
        func_0200f998();
        if (!func_02021344(1)) {
            func_0202147c(SAVE_RESULT_UNAVAILABLE);
            data_02160204[SAVE_LOAD_FLAGS_OFFSET] |= SAVE_LOAD_UNAVAILABLE;
            data_02160204[SAVE_LOAD_FLAGS_OFFSET] |= SAVE_LOAD_WARNING;
            return;
        }
        func_02107334(data_02160204[SAVE_SELECTED_SLOT_OFFSET] * SAVE_SLOT_STRIDE, (u32)saveRecord, SAVE_SLOT_RECORD_SIZE);
        data_02160054[SAVE_LOAD_PHASE_INDEX]++;
        break;
    case SAVE_LOAD_CHECK_PRIMARY:
        if (func_02107294()) return;
        if (func_0200f984() == 0) {
            if (func_020215bc()) {
                data_02160054[SAVE_LOAD_PHASE_INDEX] = SAVE_LOAD_FINISH;
                return;
            }
            func_02107334(data_02160204[SAVE_SELECTED_SLOT_OFFSET] * SAVE_SLOT_STRIDE + SAVE_SLOT_BACKUP_OFFSET, (u32)saveRecord, SAVE_SLOT_RECORD_SIZE);
            data_02160054[SAVE_LOAD_PHASE_INDEX]++;
            return;
        }
        func_0202147c(SAVE_RESULT_IO_ERROR);
        break;
    case SAVE_LOAD_CHECK_BACKUP:
        if (func_02107294()) return;
        if (func_0200f984() == 0) {
            if (func_020215bc()) {
                data_02160054[SAVE_LOAD_PHASE_INDEX]++;
                data_02160204[SAVE_LOAD_FLAGS_OFFSET] |= SAVE_LOAD_BACKUP_USED;
                data_02160204[SAVE_LOAD_FLAGS_OFFSET] |= SAVE_LOAD_WARNING;
                func_02021bd0(data_02160204[SAVE_SELECTED_SLOT_OFFSET] * SAVE_SLOT_STRIDE);
                return;
            }
            if (*data_02160078 == SAVE_SLOT_RECORD_MAGIC) {
                data_02160204[SAVE_LOAD_FLAGS_OFFSET] |= SAVE_LOAD_CORRUPT;
                data_02160204[SAVE_LOAD_FLAGS_OFFSET] |= SAVE_LOAD_WARNING;
                func_02021bd0(data_02160204[SAVE_SELECTED_SLOT_OFFSET] * SAVE_SLOT_STRIDE);
                func_02021bd0(data_02160204[SAVE_SELECTED_SLOT_OFFSET] * SAVE_SLOT_STRIDE + SAVE_SLOT_BACKUP_OFFSET);
            }
            func_0202147c(SAVE_RESULT_INVALID);
            return;
        }
        func_0202147c(SAVE_RESULT_IO_ERROR);
        break;
    case SAVE_LOAD_REPAIR_PRIMARY:
        data_02160054[SAVE_LOAD_REPAIR_INDEX] = 1;
        func_02021514();
        func_021072d0(data_02160204[SAVE_SELECTED_SLOT_OFFSET] * SAVE_SLOT_STRIDE, (u32)saveRecord, SAVE_SLOT_RECORD_SIZE);
        data_02160054[SAVE_LOAD_PHASE_INDEX]++;
        break;
    case SAVE_LOAD_WAIT_REPAIR:
        if (func_02107294()) return;
        if (func_0200f984() == 0) {
            data_02160054[SAVE_LOAD_PHASE_INDEX] = 0;
        }
        break;
    case SAVE_LOAD_FINISH:
        func_0210e620(saveRecord[9]);
        func_0202147c(SAVE_RESULT_OK);
        break;
    }
}

s32 func_02021a28(void) {
    return func_02021428((u16 *)&func_02021618);
}

void func_020217b4(void);
s32 func_02021a3c(void) {
    return func_02021428((u16 *)&func_020217b4);
}

extern u32 data_02160054[];
u32 func_02021a50(void) {
    return data_02160054[3];
}

s32 func_02021a60(u32 saveOffset) {
    /* Read a save header and accept its signature and version only after successful I/O. */
    u32 header[4];
    func_02107334(saveOffset, (u32)header, SAVE_HEADER_BYTES);
    func_020106a0();
    func_02107294();
    if (func_0200f984() != 0) {
        return 0;
    }
    if (header[0] != SAVE_HEADER_MAGIC) {
        return 0;
    }
    return header[1] == 0;
}

void func_02021ac4(void) {
    /* Scan both record headers per slot and select the first available save. */
    s32 slotOffset;
    s32 backupReady = func_02021344(1);
    s32 availableSlots[SAVE_SLOT_COUNT] = {0,0,0};
    register s32 *slotFlags = availableSlots;
    s32 anyAvailable = 0;
    s32 slot, selectFirst;

    if (backupReady) {
        for (slot = 0; slot < SAVE_SLOT_COUNT; slot++) {
            slotOffset = slot * SAVE_SLOT_STRIDE;
            slotFlags[slot] = (func_02021a60(slotOffset) || func_02021a60(slotOffset + SAVE_SLOT_BACKUP_OFFSET)) ? 1 : 0;
            if (slotFlags[slot]) anyAvailable = 1;
        }
    }
    if (!backupReady || !anyAvailable) ((SaveSlotAvailabilityFlag *)(data_02160204 + SAVE_ANY_SLOT_AVAILABLE_OFFSET))->value = 0;
    else ((SaveSlotAvailabilityFlag *)(data_02160204 + SAVE_ANY_SLOT_AVAILABLE_OFFSET))->value = 1;
    selectFirst = 1;
    for (slot = 0; slot < SAVE_SLOT_COUNT; slot++) {
        if (selectFirst && availableSlots[slot]) { data_02160204[SAVE_SELECTED_SLOT_OFFSET] = slot; selectFirst = 0; }
    }
}

extern void func_021072d0(u32, u32, u32);
extern u32 func_02107294(void);
extern void func_02107334(u32, u32, u32);
extern void func_020106a0(void);
extern u32 func_0200f984(void);
/* Clear sixteen bytes at the backup offset and wait for the verified write to finish. */
void func_02021bd0(s32 backupOffset) {
    if (func_02021344(1) == 0) {
        return;
    }
    {
        u32 zeroData[4] = {0};
        func_021072d0(backupOffset, (u32)zeroData, 0x10);
    }
    while (func_02107294() != 0) {
    }
}

extern void func_02021bd0(s32);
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
/* Invalidate both save-slot copies by clearing their record headers. */
void func_02021c28(s32 slotIndex) {
    s32 slotOffset = slotIndex * SAVE_SLOT_STRIDE;
    func_02021bd0(slotOffset);
    func_02021bd0(slotOffset + SAVE_SLOT_BACKUP_OFFSET);
}

