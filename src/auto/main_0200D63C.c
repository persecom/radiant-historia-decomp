/* 25 functions from 0x0200D63C to 0x0200E5E8 (main), found by ds-decomp. */
#include "common.h"
#include "touch_panel.h"
#include "rom_archive.h"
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
extern void func_0200d868(s32, u32, s32);
extern s32 func_0200df4c(s16 *, u16, u16, u16, u16, u16, u16, u16, u16);
typedef TPTouchSample TPData0200dddc;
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
extern void func_0200813c();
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
/* Register the ROM archive from cartridge FAT/FNT tables, with a rejecting fallback when unavailable. */
void func_0200d63c(u32 defaultDmaChannel) {
    func_0200f858();
    data_0215ef98[0] = defaultDmaChannel;
    data_0215ef98[1] = func_02005df8();
    func_0200b594(data_0215efa0);
    func_0200b5b8(data_0215efa0, data_02145c0c, 3);
    if (func_020081e0() == 1) {
        u8 *nameTableHeader = func_0200f9a4();
        u8 *allocationTableHeader = func_0200f9a4();
        func_0200d4e0(data_0215efa0, func_0200d5a0, ROM_ARCHIVE_PROCEDURE_MASK);
        {
            u32 nameTableOffset = *(u32 *)(nameTableHeader + ROM_HEADER_FNT_OFFSET);
            u32 allocationTableOffset;
            if (nameTableOffset != (u32)-1 && nameTableOffset != 0 && (allocationTableOffset = *(u32 *)(allocationTableHeader + ROM_HEADER_FAT_OFFSET)) != (u32)-1 && allocationTableOffset != 0) {
                func_0200d3f4(data_0215efa0, 0, allocationTableOffset, *(u32 *)(allocationTableHeader + ROM_HEADER_FAT_SIZE), nameTableOffset, *(u32 *)(nameTableHeader + ROM_HEADER_FNT_SIZE), func_0200d558, NULL);
            }
        }
    } else {
        func_0200d634(data_0215efa0);
    }
    switch ((*(u32 *)(data_0215efa0 + ROM_ARCHIVE_FLAGS) & ROM_ARCHIVE_LOADED) != 0) {
    case 0:
        func_0200d4e0(data_0215efa0, func_0200d610, -1);
        func_0200d3f4(data_0215efa0, 0, 0, 0, 0, 0, func_0200d624, func_0200d62c);
        break;
    }
    func_0200b178(data_02145c10);
}

/* Open a byte range of the cartridge ROM as a file in the ROM archive. */
void func_0200d790(void *file, u32 romOffset, u32 size) {
    func_0200b988(file, data_0215efa0, romOffset, romOffset + size, ROM_ARCHIVE_DIRECT_FILE_INDEX);
}

void func_0200d7c0(s32 defaultDmaChannel) {
    /* Initialize the ROM archive and overlay loader once, using the requested DMA channel. */
    if (data_0215effc != 0) {
        return;
    }
    data_0215effc = 1;
    func_0200d63c(defaultDmaChannel);
    func_0200bc24();
}

extern void func_02008414(void);
/* Receive ARM7 touch samples and command completions, then notify the client. */
void func_0200d868(s32 fifoTag, u32 fifoData, s32 fifoError) {
    u16 response = (u16)fifoData;
    u16 command = (u16)((response & 0x7f00) >> 8);
    s32 result;

    if (fifoError != 0) {
        ((TPTouchState *)data_0215f000)->errorFlags |= (u16)(1 << command);
        if (((TPTouchState *)data_0215f000)->callback) {
            ((TPTouchState *)data_0215f000)->callback(command, TP_RESULT_FIFO_ERROR, 0);
        }
        return;
    }

    if (command == TP_COMMAND_AUTO_NOTIFY) {
        TPPackedSample raw;
        TPTouchSample *sample;

        ((TPTouchState *)data_0215f000)->sampleIndex++;
        if (((TPTouchState *)data_0215f000)->sampleIndex >= ((TPTouchState *)data_0215f000)->sampleCount) {
            ((TPTouchState *)data_0215f000)->sampleIndex = 0;
        }
        raw.half[0] = *(u16 *)0x02ffffaa;
        raw.half[1] = *(u16 *)0x02ffffac;
        sample = &((TPTouchState *)data_0215f000)->samples[((TPTouchState *)data_0215f000)->sampleIndex];
        sample->x = raw.e.x;
        sample->y = raw.e.y;
        sample->touch = (u8)raw.e.touch;
        sample->validity = (u8)raw.e.validity;
        if (((TPTouchState *)data_0215f000)->callback) {
            ((TPTouchState *)data_0215f000)->callback(command, 0, (u8)((TPTouchState *)data_0215f000)->sampleIndex);
        }
        return;
    }

    if (!(fifoData & TP_RESPONSE_COMPLETE)) {
        return;
    }

    switch (response & 0xff) {
    case 0:
        switch (command) {
        case 0:
            {
                TPPackedSample raw;
                raw.half[0] = *(u16 *)0x02ffffaa;
                raw.half[1] = *(u16 *)0x02ffffac;
                ((TPTouchState *)data_0215f000)->latest.x = raw.e.x;
                ((TPTouchState *)data_0215f000)->latest.y = raw.e.y;
                ((TPTouchState *)data_0215f000)->latest.touch = (u8)raw.e.touch;
                ((TPTouchState *)data_0215f000)->latest.validity = (u8)raw.e.validity;
                ((TPTouchState *)data_0215f000)->samplingState = 0;
            }
            break;
        case 1:
            ((TPTouchState *)data_0215f000)->samplingState = 2;
            break;
        case 2:
            ((TPTouchState *)data_0215f000)->samplingState = 0;
            break;
        }
        ((TPTouchState *)data_0215f000)->busyFlags &= (u16)~(1 << command);
        if (((TPTouchState *)data_0215f000)->callback) {
            ((TPTouchState *)data_0215f000)->callback(command, 0, 0);
        }
        break;
    case 4:
        result = 3;
        goto report_error;
    case 2:
        result = 1;
        goto report_error;
    case 3:
        result = 2;
    report_error:
        ((TPTouchState *)data_0215f000)->errorFlags |= (u16)(1 << command);
        ((TPTouchState *)data_0215f000)->busyFlags &= (u16)~(1 << command);
        if (((TPTouchState *)data_0215f000)->callback) {
            ((TPTouchState *)data_0215f000)->callback(command, (u8)result, 0);
        }
        break;
    default:
        func_02008414();
        break;
    }
}

/* Initialize touch sampling state once and register the ARM7 FIFO response callback. */
void func_0200dadc(void) {
    if (((TPTouchState *)data_0215f000)->initialized != 0) {
        return;
    }
    ((TPTouchState *)data_0215f000)->initialized = 1;
    func_0200a56c();
    ((TPTouchState *)data_0215f000)->sampleIndex = 0;
    ((TPTouchState *)data_0215f000)->callback = 0;
    ((TPTouchState *)data_0215f000)->samples = 0;
    ((TPTouchState *)data_0215f000)->samplingState = 0;
    ((TPTouchState *)data_0215f000)->calibrationEnabled = 0;
    ((TPTouchState *)data_0215f000)->busyFlags = 0;
    ((TPTouchState *)data_0215f000)->errorFlags = 0;
    while (func_0200a6c0(TP_PXI_FIFO_TAG, TP_PXI_ARM7) == 0) {}
    func_0200a674(TP_PXI_FIFO_TAG, (void *)func_0200d868);
}

/* Derive touch calibration from firmware settings, clearing it if absent or invalid. */
s32 func_0200db50(u16 *calibration) {
    u16 *settingsHalfwords = (u16 *)TP_USER_SETTINGS_ADDRESS;
    u8 *settingsBytes = (u8 *)TP_USER_SETTINGS_ADDRESS;
    u16 rawX1 = settingsHalfwords[TP_USER_RAW_X1_HALF];
    u16 rawY1 = settingsHalfwords[TP_USER_RAW_Y1_HALF];
    u16 rawX2 = settingsHalfwords[TP_USER_RAW_X2_HALF];
    u16 rawY2 = settingsHalfwords[TP_USER_RAW_Y2_HALF];
    u8 screenX1 = settingsBytes[TP_USER_SCREEN_X1];
    u8 screenY1 = settingsBytes[TP_USER_SCREEN_Y1];
    u8 screenX2 = settingsBytes[TP_USER_SCREEN_X2];
    u8 screenY2 = settingsBytes[TP_USER_SCREEN_Y2];
    if (!rawX1 && !rawX2 && !rawY1 && !rawY2) {
        goto clear;
    }
    if (func_0200df4c(calibration, rawX1, rawY1, screenX1, screenY1, rawX2, rawY2, screenX2, screenY2) == 0) {
        goto done;
    }
clear:
    calibration[TP_CALIBRATE_X_ORIGIN] = 0;
    calibration[TP_CALIBRATE_Y_ORIGIN] = 0;
    calibration[TP_CALIBRATE_X_DOT_SIZE] = 0;
    calibration[TP_CALIBRATE_Y_DOT_SIZE] = 0;
    return 1;
done:
    return 1;
}

#pragma push
#pragma optimization_level 3
/* Set touch calibration and cache hardware-divider reciprocals with interrupts disabled. */
void func_0200dbe4(const s16 *calibration)
{
  s32 interruptState;
  s16 dotSize;
  if (calibration == NULL)
  {
    *((u16 *) (data_0215f000 + TP_STATE_CALIBRATION_ENABLED)) = 0;
    return;
  }
  interruptState = func_02008128();
  dotSize = calibration[TP_CALIBRATE_X_DOT_SIZE];
  if (dotSize != 0)
  {
    *((volatile u16 *) TP_DIV_CONTROL) = 0;
    *((volatile u32 *) TP_DIV_NUMERATOR) = TP_CALIBRATION_RECIPROCAL_NUMERATOR;
    *((volatile u64 *) TP_DIV_DENOMINATOR) = (u32) (s32) dotSize;
    *((s32 *) (data_0215f000 + TP_STATE_X_ORIGIN)) = calibration[TP_CALIBRATE_X_ORIGIN];
    *((s32 *) (data_0215f000 + TP_STATE_X_DOT_SIZE)) = dotSize;
    while ((*((volatile u16 *) TP_DIV_CONTROL)) & TP_DIV_BUSY)
    {
    }
    *((s32 *) (data_0215f000 + TP_STATE_X_RECIPROCAL)) = *((volatile s32 *) TP_DIV_QUOTIENT);
  }
  else
  {
    *((s32 *) (data_0215f000 + TP_STATE_X_ORIGIN)) = 0;
    *((s32 *) (data_0215f000 + TP_STATE_X_DOT_SIZE)) = 0;
    *((s32 *) (data_0215f000 + TP_STATE_X_RECIPROCAL)) = 0;
  }
  dotSize = calibration[TP_CALIBRATE_Y_DOT_SIZE];
  if (dotSize != 0)
  {
    *((volatile u16 *) TP_DIV_CONTROL) = 0;
    *((volatile u32 *) TP_DIV_NUMERATOR) = TP_CALIBRATION_RECIPROCAL_NUMERATOR;
    *((volatile u64 *) TP_DIV_DENOMINATOR) = (u32) (s32) dotSize;
    *((s32 *) (data_0215f000 + TP_STATE_Y_ORIGIN)) = calibration[TP_CALIBRATE_Y_ORIGIN];
    *((s32 *) (data_0215f000 + TP_STATE_Y_DOT_SIZE)) = dotSize;
    while ((*((volatile u16 *) TP_DIV_CONTROL)) & TP_DIV_BUSY)
    {
    }
    *((s32 *) (data_0215f000 + TP_STATE_Y_RECIPROCAL)) = *((volatile s32 *) TP_DIV_QUOTIENT);
  }
  else
  {
    *((s32 *) (data_0215f000 + TP_STATE_Y_ORIGIN)) = 0;
    *((s32 *) (data_0215f000 + TP_STATE_Y_DOT_SIZE)) = 0;
    *((s32 *) (data_0215f000 + TP_STATE_Y_RECIPROCAL)) = 0;
  }
  func_0200813c(interruptState);
  *((u16 *) (data_0215f000 + TP_STATE_CALIBRATION_ENABLED)) = 1;
}
#pragma pop
s32 func_0200a6e4(s32,u32,s32);
#pragma opt_propagation off
/* Clear the touch sample ring and request automatic ARM7 sampling through the FIFO. */
void func_0200dcd4(u32 samplingInterval, u32 samplingFrequency, void *sampleBuffer, u32 sampleCount) {
    u32 sample;
    s32 interruptState;
    u8 sent;
    ((TPTouchState *)data_0215f000)->samples = sampleBuffer;
    ((TPTouchState *)data_0215f000)->sampleIndex = 0;
    ((TPTouchState *)data_0215f000)->samplingFrequency = samplingFrequency;
    ((TPTouchState *)data_0215f000)->sampleCount = sampleCount;
    for (sample = 0; sample < sampleCount; sample++) {
        *(u16 *)((u8 *)((TPTouchState *)data_0215f000)->samples + sample * 8 + 4) = 0;
    }
    interruptState = func_02008128();
    sent = Send0200dcd4(samplingInterval, samplingFrequency);
    if (!sent) {
        func_0200813c(interruptState);
        ((TPTouchState *)data_0215f000)->errorFlags = 2 | ((TPTouchState *)data_0215f000)->errorFlags;
        if (((TPTouchState *)data_0215f000)->callback)
            (((TPTouchState *)data_0215f000)->callback)(TP_COMMAND_AUTO_START, TP_RESULT_FIFO_ERROR, 0);
    } else {
        ((TPTouchState *)data_0215f000)->busyFlags = 2 | ((TPTouchState *)data_0215f000)->busyFlags;
        ((TPTouchState *)data_0215f000)->errorFlags = 0xfffd & ((TPTouchState *)data_0215f000)->errorFlags;
        func_0200813c(interruptState);
    }
}

/* Combine recent automatic touch samples until both coordinates are valid or touch is released. */
void func_0200dddc(TPTouchSample *result) {
    s32 samplesBack;
    s32 latestIndex;
    TPTouchSample *sample;

    result->validity = TP_INVALID_XY;
    latestIndex = ((TPTouchState *)data_0215f000)->sampleIndex;
    if (((TPTouchState *)data_0215f000)->samplingFrequency == 1 || ((TPTouchState *)data_0215f000)->sampleCount == 1) {
        *result = ((TPTouchSample *)((TPTouchState *)data_0215f000)->samples)[latestIndex];
        return;
    }

    for (samplesBack = 0; samplesBack < ((TPTouchState *)data_0215f000)->samplingFrequency && samplesBack < ((TPTouchState *)data_0215f000)->sampleCount - 1; samplesBack++) {
        s32 sampleIndex = latestIndex - samplesBack;
        if (sampleIndex < 0) {
            sampleIndex += ((TPTouchState *)data_0215f000)->sampleCount;
        }
        sample = &((TPTouchSample *)((TPTouchState *)data_0215f000)->samples)[sampleIndex];
        if (sample->touch == 0) {
            *result = *sample;
            return;
        }
        if ((result->validity & TP_INVALID_X) && !(sample->validity & TP_INVALID_X)) {
            result->x = sample->x;
            if (samplesBack != 0) {
                result->validity &= 0xfffe;
            }
        }
        if ((result->validity & TP_INVALID_Y) && !(sample->validity & TP_INVALID_Y)) {
            result->y = sample->y;
            if (samplesBack != 0) {
                result->validity &= 0xfffd;
            }
        }
        if (result->validity == 0) {
            result->touch = TP_TOUCH_ON;
            return;
        }
    }
    result->touch = TP_TOUCH_ON;
}

#pragma opt_propagation on
void func_0200df30(u32 arg0) {
    func_0200dddc((TPData0200dddc *)arg0);
    func_0200e138(arg0, arg0);
}

#pragma push
#pragma opt_strength_reduction off
