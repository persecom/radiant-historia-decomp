/* 57 functions from 0x02132204 to 0x02133134 (main), found by ds-decomp. */
#include "common.h"
#include "audio_synthesis.h"
#include "cri_filesystem.h"
extern char data_0215b6d8[],data_0215b6f8[],data_0215b718[],data_0215b73c[],data_0215b75c[],data_0215b774[];
extern void func_02133134(void *,void *,const char *);
extern void *func_021330e8(void);
extern void func_02133124(u32 *);
extern void func_0212f0d4(void *);

extern s32 data_021749c4;
extern u8 data_02145998[64];
extern void *data_0215b1cc;
extern void func_0212f79c(void);
extern void func_0212efe8(void **, void **);
extern void func_0212f010(void **, void **);
extern void func_02130858(void **, void **);
extern void func_02132b10(void **, void **);
extern void func_0212f76c(void);
extern u32 data_0215b1d0[2];
extern void func_0212f0f0(u32, u32);
extern void func_0212f97c(u32, u32);
extern void func_0212f8b8(u32);
extern void func_0212f994(void *);
extern s32 func_0212fb8c(void *);
extern u32 data_021749c8[2];
extern void func_021327cc(u8 *);
extern s32 func_02016f58(const char *, const char *, u32);
extern CvFsFileHandle data_021749e8[CVFS_HANDLE_CAPACITY];
extern CvFsDeviceEntry data_02174b64[CVFS_DEVICE_CAPACITY];
extern char data_0215b61c[];
extern char data_0215b640[];
extern char data_0215b664[];
extern void func_02132ca0(const char *);
extern void func_02132c7c();
extern void func_02132e0c();
extern void func_0213320c(void);
extern void func_021335d4(void *, s32);
extern char data_0215b688[];
extern char data_0215b6b0[];
extern u32 func_02016da4(const char *);
extern void func_02013858(void *, const void *, u32);
void *func_02132d2c(const char *arg0, void *(*arg1)(void));
void *func_02132dbc(const char *arg0);
extern u8 data_021459d8[];
extern u32 data_0215b618;
extern u32 data_021749d0[3];
extern u32 data_021749d8;
extern void func_020159f8(s32, s32, s32);

extern void func_0212f738(void);
extern u32 data_021749ac[6];
/* Window the final wrapped synthesis phase into 32 saturated PCM16 samples. */
void func_02132204(s16 *samples, s16 *windowCoefficients, s16 *pcmOutput) {
    s32 maximumSample = AUDIO_PCM16_MAX;
    s32 minimumSample = AUDIO_PCM16_MIN;
    s32 samplesRemaining = AUDIO_SYNTHESIS_SAMPLES;
    do {
        s16 *sampleBase = samples;
        s32 windowSum = 0;
        windowSum += *windowCoefficients++ * *samples++;
        windowSum += *windowCoefficients++ * sampleBase[-0x3a0];
        windowSum += *windowCoefficients++ * sampleBase[-0x380];
        windowSum += *windowCoefficients++ * sampleBase[-0x320];
        windowSum += *windowCoefficients++ * sampleBase[-0x300];
        windowSum += *windowCoefficients++ * sampleBase[-0x2a0];
        windowSum += *windowCoefficients++ * sampleBase[-0x280];
        windowSum += *windowCoefficients++ * sampleBase[-0x220];
        windowSum += *windowCoefficients++ * sampleBase[-0x200];
        windowSum += *windowCoefficients++ * sampleBase[-0x1a0];
        windowSum += *windowCoefficients++ * sampleBase[-0x180];
        windowSum += *windowCoefficients++ * sampleBase[-0x120];
        windowSum += *windowCoefficients++ * sampleBase[-0x100];
        windowSum += *windowCoefficients++ * sampleBase[-0xa0];
        windowSum += *windowCoefficients++ * sampleBase[-0x80];
        windowSum += *windowCoefficients++ * sampleBase[-0x20];
        if (windowSum > AUDIO_SYNTHESIS_MAX_SUM) {
            *pcmOutput++ = maximumSample;
        } else if (windowSum < (s32)AUDIO_SYNTHESIS_MIN_SUM) {
            *pcmOutput++ = minimumSample;
        } else {
            *pcmOutput++ = windowSum >> AUDIO_SYNTHESIS_SHIFT;
        }
    } while (--samplesRemaining > 0);
}

void func_0213234c(u32 arg0) {
    data_021749ac[5] = arg0;
}

void func_0213235c(u32 arg0) {
    data_021749ac[0] = arg0;
}

extern void func_02016e88(s32, s32, s32);
void func_0213239c(void);
/* Align the shared synthesis tables on first use and acquire a reference. */
void func_0213236c(void) {
    if (data_021749ac[AUDIO_TABLE_REFERENCE_COUNT] == 0) {
        func_0213239c();
    }
    data_021749ac[AUDIO_TABLE_REFERENCE_COUNT]++;
}

void func_0213239c(void) {
    /* Align shared synthesis tables in place, copying backward to preserve overlapping bytes. */
    s32 byteIndex;
    s8 *source;
    s8 *alignedTable;

    if (data_021749ac[AUDIO_TABLES_ALIGNED] != 0) {
        return;
    }

    source = (s8 *)data_021749ac[AUDIO_TABLE_WINDOW_SOURCE];
    alignedTable = (s8 *)(((u32)source + AUDIO_SYNTHESIS_ALIGNMENT_MASK) & ~AUDIO_SYNTHESIS_ALIGNMENT_MASK);
    data_021749ac[AUDIO_TABLE_WINDOW_ALIGNED] = (u32)alignedTable;
    for (byteIndex = AUDIO_TABLE_WINDOW_LAST_BYTE; byteIndex >= 0; byteIndex--) {
        alignedTable[byteIndex] = source[byteIndex];
    }

    source = (s8 *)data_021749ac[AUDIO_TABLE_TRANSFORM_SOURCE];
    alignedTable = (s8 *)(((u32)source + AUDIO_SYNTHESIS_ALIGNMENT_MASK) & ~AUDIO_SYNTHESIS_ALIGNMENT_MASK);
    data_021749ac[AUDIO_TABLE_TRANSFORM_ALIGNED] = (u32)alignedTable;
    for (byteIndex = AUDIO_TABLE_TRANSFORM_LAST_BYTE; byteIndex >= 0; byteIndex--) {
        alignedTable[byteIndex] = source[byteIndex];
    }

    data_021749ac[AUDIO_TABLES_ALIGNED] = 1;
}

extern void func_02013878(void *, s32, u32);
void func_0213240c(void) {
    data_021749ac[2]--;
}

/* Clear synthesis work memory, reset both channel cursors and attach the aligned tables. */
void *func_02132424(void *workspace, u32 workBytes) {
    func_02013878(workspace, 0, workBytes);
    *(u32 *)((u8 *)workspace + AUDIO_SYNTHESIS_CURSOR + 4) = AUDIO_SYNTHESIS_BLOCK_SAMPLES;
    *(u32 *)((u8 *)workspace + AUDIO_SYNTHESIS_CURSOR) = AUDIO_SYNTHESIS_BLOCK_SAMPLES;
    *(u32 *)((u8 *)workspace + AUDIO_SYNTHESIS_WINDOW_TABLE) = data_021749ac[AUDIO_TABLE_WINDOW_ALIGNED];
    *(u32 *)((u8 *)workspace + AUDIO_SYNTHESIS_TRANSFORM_TABLE) = data_021749ac[AUDIO_TABLE_TRANSFORM_ALIGNED];
    *(u8 *)workspace = 1;
    return workspace;
}

void func_0213246c(void *arg0) {
    func_02013878(arg0, 0, 0x814);
}

void func_02132484(void) {
    func_0212f738();
}

extern void func_0212f744(void);
void func_02132490(void) {
    func_0212f744();
}

extern void func_0212f754(void);
void func_0213249c(void) {
    func_0212f754();
}

extern void func_0212f760(void);
void func_021324a8(void) {
    func_0212f760();
}

/* Initialize AHX from saved configuration on the first acquire and increment its reference count. */
void func_021324b4(void) {
    void *configValue;
    void *configContext;
    data_0215b1cc = data_02145998;
    if (data_021749c4 == 0) {
        func_0212efe8(&configValue, &configContext);
        ((AudioInitConfigSetter)func_02132484)(configValue, configContext);
        func_0212f010(&configValue, &configContext);
        ((AudioInitConfigSetter)func_02132490)(configValue, configContext);
        func_02130858(&configValue, &configContext);
        ((AudioInitConfigSetter)func_0213249c)(configValue, configContext);
        func_02132b10(&configValue, &configContext);
        ((AudioInitConfigSetter)func_021324a8)(configValue, configContext);
        func_0212f76c();
    }
    data_021749c4++;
}

/* Release an AHX reference, releasing the shared decoder on the final reference. */
void func_02132568(void) {
    if (data_021749c4 == 1) {
        func_0212f79c();
    }
    data_021749c4--;
}

void func_02132598(void *pump) {
    /* Reset decode progress and disable the pending sample notification. */
    *(u32 *)((u8 *)pump + 0xc) = 0;
    *(u32 *)((u8 *)pump + 0x1c) = 0;
    *(u32 *)((u8 *)pump + AUDIO_PUMP_DECODED) = 0;
    *(u32 *)((u8 *)pump + AUDIO_PUMP_SOURCE_BYTES) = 0;
    *(u32 *)((u8 *)pump + AUDIO_PUMP_OUTPUT_SAMPLES) = 0;
    *(u32 *)((u8 *)pump + AUDIO_PUMP_PRIOR_OUTPUT) = 0;
    *(u32 *)((u8 *)pump + AUDIO_PUMP_TOTAL_DECODED) = 0;
    *(s32 *)((u8 *)pump + 0x34) = 0x7fffffff;
    *(s32 *)((u8 *)pump + AUDIO_PUMP_NOTIFY_SAMPLE) = -1;
    *(u32 *)((u8 *)pump + AUDIO_PUMP_NOTIFY_PROGRESS) = 0;
    *(u32 *)((u8 *)pump + 0x44) = 0;
}

extern void *func_0212f038(void *,void *,u32);
extern void *func_0212f7c0(void *,u32);
/* Construct an audio decoding pump and its source and decoder in caller-supplied work memory. */
void *func_021325d4(void *inputStream, s32 streamCount, u32 *streams, void *workBuffer, u32 workSize) {
    s32 streamIndex = 0;
    u8 *workEnd = (u8 *)workBuffer + workSize;
    u8 *pump = (u8 *)(((u32)workBuffer + 7) & ~7);
    u8 *nextWork;
    u8 *sourceEnd;
    func_02013878(pump, 0, AUDIO_PUMP_SIZE);
    nextWork = (u8 *)(((u32)pump + 0x63) & ~7);
    sourceEnd = nextWork + AUDIO_PUMP_SOURCE_WORK_SIZE;
    if (sourceEnd > workEnd) return NULL;
    *(void **)(pump + AUDIO_PUMP_SOURCE) = func_0212f038(inputStream, nextWork, AUDIO_PUMP_SOURCE_WORK_SIZE);
    if (!*(void **)(pump + AUDIO_PUMP_SOURCE)) return NULL;
    nextWork = (u8 *)(((u32)sourceEnd + 7) & ~7);
    if (nextWork + AUDIO_PUMP_DECODER_WORK_SIZE > workEnd) { func_0212f0d4(*(void **)(pump + AUDIO_PUMP_SOURCE)); return NULL; }
    *(void **)pump = func_0212f7c0(nextWork, AUDIO_PUMP_DECODER_WORK_SIZE);
    if (!*(void **)pump) { func_0212f0d4(*(void **)(pump + AUDIO_PUMP_SOURCE)); return NULL; }
    pump[AUDIO_PUMP_STREAM_COUNT] = streamCount;
    *(void **)(pump + AUDIO_PUMP_INPUT_STREAM) = inputStream;
    for (; streamIndex < streamCount; streamIndex++) *(u32 *)(pump + AUDIO_PUMP_STREAM + streamIndex * 4) = streams[streamIndex];
    pump[AUDIO_PUMP_STATE] = 0;
    func_02132598(pump);
    *(u32 *)(pump + AUDIO_PUMP_NOTIFY_CALLBACK) = 0;
    *(u32 *)(pump + AUDIO_PUMP_NOTIFY_ARGUMENT) = 0;
    *(u32 *)(pump + AUDIO_PUMP_OUTPUT_CALLBACK) = 0;
    *(u32 *)(pump + AUDIO_PUMP_OUTPUT_ARGUMENT) = 0;
    pump[AUDIO_PUMP_VALID] = 1;
    return pump;
}

extern void func_0212f0d4(void *);
extern void func_0212f880(void *);
/* Clear the pump's source and decoder work areas, then reset the pump itself. */
void func_021326e4(void **pump) {
    if (pump == NULL) {
        return;
    }
    if (pump[AUDIO_PUMP_SOURCE / sizeof(void *)] != NULL) {
        void *source = pump[AUDIO_PUMP_SOURCE / sizeof(void *)];
        pump[AUDIO_PUMP_SOURCE / sizeof(void *)] = NULL;
        func_0212f0d4(source);
    }
    if (pump[AUDIO_PUMP_DECODER / sizeof(void *)] != NULL) {
        void *decoder = pump[AUDIO_PUMP_DECODER / sizeof(void *)];
        pump[AUDIO_PUMP_DECODER / sizeof(void *)] = NULL;
        func_0212f880(decoder);
    }
    func_02013878(pump, 0, AUDIO_PUMP_SIZE);
}

s8 func_02132734(void *arg0) {
    return *((s8 *)arg0 + 9);
}

void func_0213273c(void *arg0, u32 arg1) {
    *(u32 *)((u8 *)arg0 + 0x10) = arg1;
}

/* Reset decode progress, reconnect the input reader and decoder, and begin header processing. */
void func_02132744(u8 *pump) {
    func_02132598(pump);
    func_0212f0f0(*(u32 *)(pump + AUDIO_PUMP_SOURCE), *(u32 *)(pump + AUDIO_PUMP_INPUT_STREAM));
    func_0212f97c(*(u32 *)(pump + AUDIO_PUMP_DECODER), *(u32 *)(pump + AUDIO_PUMP_SOURCE));
    *(u8 *)(pump + AUDIO_PUMP_STATE) = AUDIO_PUMP_READING_HEADER;
}

void func_02132770(u8 *arg0) {
    func_0212f8b8(*(u32 *)(arg0 + 0));
    *(u8 *)(arg0 + 9) = 0;
}

/* Read the ADX and MPEG headers once the input stream has enough buffered bytes. */
void func_0213278c(u8 *pump) {
    void *inputStream = *(void **)(pump + AUDIO_PUMP_INPUT_STREAM);
    s32 availableBytes;
    availableBytes = (*(s32 (**)(void *, s32))((u8 *)*(void **)inputStream + 0x24))(inputStream, 1);
    if (availableBytes < AUDIO_PUMP_MIN_HEADER_BYTES) {
        return;
    }
    func_0212f994(*(void **)(pump + AUDIO_PUMP_DECODER));
    func_0212fb8c(*(void **)(pump + AUDIO_PUMP_DECODER));
    *(u8 *)(pump + AUDIO_PUMP_STATE) = AUDIO_PUMP_DECODING;
}

extern s32 func_02132ac8(void **);
extern s32 func_02132ab8(void **);
extern s32 func_0212fc44(void *);
extern s32 func_0212fc58(void *, void *, s32, s32);
extern s32 func_0212fd08(void *);
extern void func_02132a24(s32 *, s32, s32 *, s32 *);
extern s32 func_0212f468(void *);
void func_021327cc(u8 *pump) {
    /* Decode one available audio block, discard priming samples, and publish output with progress callbacks. */
    s32 outputBuffer[2];
    s32 unusedBuffer[2];
    void *decoder = *(void **)(pump + AUDIO_PUMP_DECODER);
    s32 bytesPerSample;
    s32 blockSamples;
    void *stream;
    s32 availableBytes;
    s32 decoded;
    s32 outSamples;
    s32 totalSamples;

    blockSamples = func_02132ac8((void **)pump);
    bytesPerSample = func_02132ab8((void **)pump) / 8;

    stream = *(void **)(pump + AUDIO_PUMP_STREAM);
    availableBytes = ((s32 (*)(void *, s32))(*(void ***)stream)[9])(stream, 0);
    if (availableBytes / bytesPerSample < blockSamples) {
        return;
    }

    if (func_0212fc44(decoder) != 0) {
        s32 decoderStatus = func_0212fb8c(decoder);
        if (decoderStatus == 1) {
            if (*(s32 *)(pump + AUDIO_PUMP_LOOPING) == 0) {
                pump[AUDIO_PUMP_STATE] = AUDIO_PUMP_FINISHED;
                return;
            }
            *(s32 *)(pump + AUDIO_PUMP_DECODED) = 0;
            *(s32 *)(pump + AUDIO_PUMP_PRIOR_OUTPUT) += *(s32 *)(pump + AUDIO_PUMP_OUTPUT_SAMPLES);
            *(s32 *)(pump + AUDIO_PUMP_OUTPUT_SAMPLES) = 0;
            return;
        }
        if (decoderStatus == -1) {
            return;
        }
    }

    stream = *(void **)(pump + AUDIO_PUMP_STREAM);
    ((void (*)(void *, s32, s32, void *))(*(void ***)stream)[6])(stream, 0, blockSamples * bytesPerSample, outputBuffer);
    if (blockSamples != outputBuffer[1] / bytesPerSample) {
        stream = *(void **)(pump + AUDIO_PUMP_STREAM);
        ((void (*)(void *, s32, void *))(*(void ***)stream)[7])(stream, 0, outputBuffer);
        return;
    }

    decoded = func_0212fc58(decoder, (void *)outputBuffer[0], 0, blockSamples);
    outSamples = 0;
    if (*(s32 *)(pump + AUDIO_PUMP_DECODED) >= AUDIO_PUMP_PRIMING_SAMPLES) {
        outSamples = decoded;
    }
    totalSamples = func_0212fd08(*(void **)(pump + AUDIO_PUMP_DECODER));
    if (outSamples + *(s32 *)(pump + AUDIO_PUMP_OUTPUT_SAMPLES) > totalSamples) {
        outSamples = totalSamples - *(s32 *)(pump + AUDIO_PUMP_OUTPUT_SAMPLES);
    }

    func_02132a24(outputBuffer, outSamples * bytesPerSample, outputBuffer, unusedBuffer);

    if (*(void **)(pump + AUDIO_PUMP_OUTPUT_CALLBACK) != NULL && outSamples > 0) {
        ((void (*)(void *, s32, s32, s32))(*(void **)(pump + AUDIO_PUMP_OUTPUT_CALLBACK)))(*(void **)(pump + AUDIO_PUMP_OUTPUT_ARGUMENT), 0, outputBuffer[0], outputBuffer[1]);
    }

    stream = *(void **)(pump + AUDIO_PUMP_STREAM);
    ((void (*)(void *, s32, void *))(*(void ***)stream)[8])(stream, 1, outputBuffer);
    stream = *(void **)(pump + AUDIO_PUMP_STREAM);
    ((void (*)(void *, s32, void *))(*(void ***)stream)[7])(stream, 0, unusedBuffer);

    *(s32 *)(pump + AUDIO_PUMP_DECODED) += decoded;
    *(s32 *)(pump + AUDIO_PUMP_SOURCE_BYTES) = (func_0212f468(*(void **)(pump + AUDIO_PUMP_SOURCE)) + 7) / 8;
    *(s32 *)(pump + AUDIO_PUMP_OUTPUT_SAMPLES) += outSamples;
    *(s32 *)(pump + AUDIO_PUMP_TOTAL_DECODED) += decoded;
    *(s32 *)(pump + AUDIO_PUMP_NOTIFY_PROGRESS) += decoded;

    if (*(s32 *)(pump + AUDIO_PUMP_NOTIFY_SAMPLE) >= 0 && *(s32 *)(pump + AUDIO_PUMP_NOTIFY_PROGRESS) >= *(s32 *)(pump + AUDIO_PUMP_NOTIFY_SAMPLE)) {
        if (*(void **)(pump + AUDIO_PUMP_NOTIFY_CALLBACK) != NULL) {
            ((void (*)(void *))(*(void **)(pump + AUDIO_PUMP_NOTIFY_CALLBACK)))(*(void **)(pump + AUDIO_PUMP_NOTIFY_ARGUMENT));
        }
    }

    if (*(s32 *)(pump + AUDIO_PUMP_LOOPING) == 0 && *(s32 *)(pump + AUDIO_PUMP_OUTPUT_SAMPLES) >= totalSamples) {
        pump[AUDIO_PUMP_STATE] = AUDIO_PUMP_FINISHED;
    }
}

void func_02132a24(s32 *chunk, s32 maxBytes, s32 *prefix, s32 *remainder) {
    /* Split a PCM output chunk into the produced prefix and unused remainder. */
    s32 address = *(volatile s32 *)chunk;
    s32 length = *(volatile s32 *)(chunk + 1);
    s32 remainingBytes;
    *(volatile s32 *)prefix = address;
    *(volatile s32 *)(prefix + 1) = length;
    remainder[PCM_CHUNK_BYTES] = length;
    if (prefix[PCM_CHUNK_BYTES] > maxBytes) {
        prefix[PCM_CHUNK_BYTES] = maxBytes;
    }
    remainingBytes = remainder[PCM_CHUNK_BYTES] - prefix[PCM_CHUNK_BYTES];
    remainder[PCM_CHUNK_BYTES] = remainingBytes;
    remainder[PCM_CHUNK_ADDRESS] = (remainingBytes == 0) ? 0 : (prefix[PCM_CHUNK_ADDRESS] + prefix[PCM_CHUNK_BYTES]);
}

/* Advance the audio pump's header reader or active decoder. */
void func_02132a6c(u8 *pump) {
    s8 state = *(s8 *)(pump + AUDIO_PUMP_STATE);
    if (state == AUDIO_PUMP_DECODING) {
        func_021327cc(pump);
    } else if (state == AUDIO_PUMP_READING_HEADER) {
        func_0213278c(pump);
    }
}

u32 func_02132a94(u8 *arg0) {
    return *(u32 *)(arg0 + 0x24);
}

s32 func_02132a9c(s32 *arg0) {
    return arg0[0xb] + arg0[0xa];
}

void func_02132aac(u8 *a0, s32 a1, s32 a2) {
    *(s32 *)(a0 + 0x54) = a1;
    *(s32 *)(a0 + 0x58) = a2;
}

extern s32 func_0212fcf0(void *);
s32 func_02132ab8(void **arg0) {
    return func_0212fcf0(*arg0);
}

extern s32 func_0212fcfc(void *);
extern void func_0212f79c(void);
extern s32 data_021749c4;
s32 func_02132ac8(void **arg0) {
    return func_0212fcfc(*arg0);
}

extern void func_0212fd28(void *, s32);
void func_02132ad8(void **arg0, s32 arg1) {
    func_0212fd28(*arg0, arg1);
}

void func_02132ae8(u8 *arg0, s32 arg1) {
    *(s32 *)(arg0 + 0x34) = arg1;
}

void func_02132af0(u32 *arg0) {
    arg0[3] = 1;
}

void func_02132afc(u8 *arg0, s32 arg1) {
    if (arg1 == 0) {
        *(u32 *)(arg0 + 0x38) = 0;
    } else {
        *(u32 *)(arg0 + 0x38) = 1;
    }
}

void func_02132b10(void **windowAddress, void **windowBytes) {
    /* Return the saved synthesis window address and byte size to optional outputs. */
    if (windowAddress != NULL) {
        *windowAddress = (void *)data_0215b1d0[AUDIO_WINDOW_CONFIG_ADDRESS];
    }
    if (windowBytes != NULL) {
        *windowBytes = (void *)data_0215b1d0[AUDIO_WINDOW_CONFIG_BYTES];
    }
}

/* Find a middleware lookup entry by its fixed-width name; empty names never match. */
u8 *func_02132b38(u8 *name) {
    s32 entryIndex;
    u8 *entry;
    s32 entryCount;
    if (*(s8 *)name == 0) {
        return NULL;
    }
    entryIndex = 0;
    entryCount = data_021749c8[0];
    entry = (u8 *)data_021749c8[1];
    for (; entryIndex < entryCount; entryIndex++, entry += CRI_NAME_LOOKUP_ENTRY_BYTES) {
        if (func_02016f58(entry, name, CRI_NAME_LOOKUP_NAME_BYTES) == 0) {
            return entry;
        }
    }
    return NULL;
}

/* Look up a named middleware value, reporting a missing table or missing entry. */
s32 func_02132ba4(u8 *name, s32 *valueOut) {
    u8 *entry;
    if (data_021749c8[1] == 0) {
        return -1;
    }
    entry = func_02132b38(name);
    if (entry == NULL) {
        return -3;
    }
    *valueOut = *(s32 *)(entry + CRI_NAME_LOOKUP_VALUE_OFFSET);
    return 0;
}

u32 func_02132be0(void) {
    return data_0215b618 = (u32)data_021459d8;
}

extern void func_02016dc0(s32, s32);
void func_02132bf8(s32 arg0, s32 arg1, s32 arg2) {
    func_02016dc0(arg0, arg2);
}

void func_02132c08(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_02016e88(arg0, arg2, arg3);
}

extern void func_02016ed8(s32, s32);
void func_02132c1c(s32 arg0, s32 arg1, s32 arg2) {
    func_02016ed8(arg0, arg2);
}

extern void func_02016f08(s32, s32, s32);
void func_02132c2c(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_02016f08(arg0, arg2, arg3);
}

/* Format a variadic string into the destination buffer; the capacity argument is ignored. */
void func_02132c40(s32 buffer, s32 unusedCapacity, const char *format, ...) {
    char *arguments = (char *)((u32)&format & ~3) + 4;
    func_020159f8(buffer, format, arguments);
}

extern void func_020159f8(s32, s32, s32);
void func_02132c68(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_020159f8(arg0, arg2, arg3);
}

/* Forward a device error to the registered CVFS callback and its user data. */
void func_02132c7c(void *unused, const char *message, s32 errorDetail) {
    if (data_021749d0[CVFS_ERROR_CALLBACK_WORD] != 0) {
        ((void (*)(u32, const char *, s32))data_021749d0[CVFS_ERROR_CALLBACK_WORD])(data_021749d0[CVFS_ERROR_USER_DATA_WORD], message, errorDetail);
    }
}

void func_02132ca0(const char *arg0) {
    ((void (*)(void *, const char *, s32))func_02132c7c)(&data_021749d8, arg0, 0);
}

/* Register a CVFS device and install the shared error callback on its interface. */
void func_02132cbc(const char *deviceName, void *(*createInterface)(void)) {
    u32 *deviceInterface;
    void (*setErrorCallback)(void *, s32);
    if (deviceName == NULL) {
        func_02132ca0(data_0215b61c);
        return;
    }
    if (createInterface == NULL) {
        func_02132ca0(data_0215b640);
        return;
    }
    deviceInterface = func_02132d2c(deviceName, createInterface);
    if (deviceInterface == NULL) {
        func_02132ca0(data_0215b664);
        return;
    }
    setErrorCallback = (void (*)(void *, s32))deviceInterface[CVFS_DEVICE_SET_ERROR_CALLBACK_WORD];
    if (setErrorCallback != NULL) {
        setErrorCallback((void *)func_02132c7c, 0);
    }
}

void *func_02132d2c(const char *deviceName, void *(*createInterface)(void)) {
    /* Create a device interface and register its uppercase name in the first unused slot. */
    s32 slot;
    void *deviceInterface;
    func_02132e0c();
    deviceInterface = createInterface();
    if (func_02132dbc(deviceName) != NULL) {
        return deviceInterface;
    }
    for (slot = 0; slot < CVFS_DEVICE_CAPACITY; slot++) {
        if (data_02174b64[slot].name[0] == '\0') {
            break;
        }
    }
    if (slot == CVFS_DEVICE_CAPACITY) {
        return NULL;
    }
    data_02174b64[slot].ptr = deviceInterface;
    func_02013858(data_02174b64[slot].name, deviceName, func_02016da4(deviceName) + 1);
    return deviceInterface;
}

/* Find the first registered filesystem device whose name starts with the requested name. */
void *func_02132dbc(const char *deviceName) {
    u32 slot;
    u32 nameLength = func_02016da4(deviceName);
    for (slot = 0; slot < CVFS_DEVICE_CAPACITY; slot++) {
        if (func_02016f58(deviceName, data_02174b64[slot].name, nameLength) == 0) {
            return data_02174b64[slot].ptr;
        }
    }
    return NULL;
}

/* Convert ASCII lowercase letters in a filesystem name to uppercase in place. */
void func_02132e0c(char *name) {
    u32 length = func_02016da4(name);
    u32 byteIndex;
    for (byteIndex = 0; byteIndex < length + 1; byteIndex++) {
        s8 character = name[byteIndex];
        if (character >= 'a' && character <= 'z') {
            name[byteIndex] = character - ('a' - 'A');
        }
    }
}

extern u8 data_021749dc[];
/* Uppercase and select a registered default device, or clear it for an empty name. */
void func_02132e4c(char *deviceName) {
    u32 nameLength;
    if (deviceName == NULL) {
        func_02132ca0(data_0215b688);
        return;
    }
    nameLength = func_02016da4(deviceName);
    if (nameLength == 0) {
        *(u8 *)((u8 *)data_021749d0 + CVFS_DEFAULT_DEVICE_NAME_OFFSET) = 0;
        return;
    }
    func_02132e0c(deviceName);
    if (func_02132ec8(deviceName, nameLength) == 1) {
        func_02013858(data_021749dc, deviceName, nameLength + 1);
        return;
    }
    func_02132ca0(data_0215b6b0);
}

s32 func_02132ec8(char *deviceName, u32 nameLength) {
    /* Test whether a registered filesystem device matches the requested name prefix. */
    s32 slot;
    for (slot = 0; slot < CVFS_DEVICE_CAPACITY; slot++) {
        if (func_02016f58(deviceName, data_02174b64[slot].name, nameLength) == 0) {
            return 1;
        }
    }
    return 0;
}

extern u8 data_021749dc[64];
void *func_02132f14(void) {
    return data_021749dc;
}

/* Resolve a path's device, retrying with the default device when necessary. */
s32 func_02132f20(s8 *deviceName, s32 path, s32 fallbackPath) {
    void *device;
    if (*deviceName == 0) {
        ((void (*)(char *))func_0213320c)((char *)deviceName);
        if (*deviceName == 0) {
            return 0;
        }
    }
    func_021335d4(deviceName, path);
    device = func_02132dbc((const char *)deviceName);
    if (device != NULL) {
        goto done;
    }
    ((void (*)(char *))func_0213320c)((char *)deviceName);
    device = func_02132dbc((const char *)deviceName);
    if (device == NULL) {
        return 0;
    }
    func_02132bf8(path, CVFS_PATH_COPY_LIMIT, fallbackPath);
done:
    return (s32)device;
}

/* Open a device-qualified file through its CVFS device operations, releasing the handle on failure. */
void *func_02132fa4(const char *fileName,s32 openMode,s32 openOptions) {
s8 devicePrefix[CVFS_PATH_BUFFER_BYTES];
s8 devicePath[CVFS_PATH_BUFFER_BYTES];
u32 *handle;
u8 *deviceOperations;
CvFsOpenCallback openFile;
if(!fileName) {func_02132ca0(data_0215b6d8);return NULL;}
func_02133134(devicePrefix,devicePath,fileName);
if(!devicePath[0]) {func_02132ca0(data_0215b6f8);return NULL;}
handle=func_021330e8();
if(!handle) {func_02132ca0(data_0215b718);return NULL;}
handle[0]=func_02132f20(devicePrefix,(s32)devicePath,(s32)fileName);
if(!handle[0]) {func_02133124(handle);func_02132ca0(data_0215b73c);return NULL;}
deviceOperations=(u8 *)handle[0];
openFile=*(CvFsOpenCallback *)(deviceOperations+0x10);
if(openFile) {
handle[1]=openFile(devicePath,openMode,openOptions);
} else {
func_02133124(handle);func_02132ca0(data_0215b75c);return NULL;
}
if(!handle[1]) {
func_02133124(handle);func_02132ca0(data_0215b774);return NULL;
}
return handle;
}

void *func_021330e8(void) {
    /* Return the first unused CVFS file handle, or NULL when the pool is full. */
    s32 slot;
    for (slot = 0; slot < CVFS_HANDLE_CAPACITY; slot++) {
        if (data_021749e8[slot].nativeHandle == 0) {
            break;
        }
    }
    if (slot == CVFS_HANDLE_CAPACITY) {
        return NULL;
    }
    return &data_021749e8[slot];
}

void func_02133124(u32 *arg0) {
    arg0[1] = 0;
    arg0[0] = 0;
}

