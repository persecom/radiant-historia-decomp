/* 40 functions from 0x0212B8E0 to 0x0212C824 (main), found by ds-decomp. */
#include "common.h"
#include "adx_header.h"
#include "adx_decode.h"
#include "cri_error.h"
extern void *memset(void *, int, unsigned long);
extern u32 data_02173df4[5];
typedef struct { s8 active; u8 rest[0xb3]; } UnkSlot_0212c660;
extern u32 data_02173e08[180];
extern s32 func_02137d44(void *);
extern s32 func_02137dbc(void *);
extern s32 func_02137e34(void *);
extern u8 *func_02129cac(u32,u32,u32,u32);
extern void func_0212caec(void);
extern void func_0212a1c8(void *,void (*)(void),void *);
extern void func_0212c624(void *);

extern u8 data_021739ac[256];
extern u32 data_02173984[2];
extern u8 data_02156b60[8];
extern u8 data_02156b68[8];
extern s8 data_0217398c[32];
extern u8 data_02156b70[4];
extern u32 data_02173aac[5];
extern u8 data_02156c28[48];
extern u8 data_02156c58[28];
extern u8 data_02156c74[48];
extern void func_02013878(void *, s32, u32);
extern void func_021380bc(void *);
extern void func_02132c08(void *, s32, void *, s32);
extern void func_02132c2c(void *, s32, void *, s32);
extern s32 func_02016da4(void *);

extern void func_0212a9f4(void);
extern void func_0212a9f8(void);
extern void func_0212c3d4(void *, void *);
extern void func_0212c3ec(u8 *, void *, s32, s32);
extern u8 data_02156ca4[52];
extern u32 data_02173de4[4];
extern u32 data_02156cd8[4];
extern void func_02132bf8(void *, s32, void *);
extern void func_0212e5fc(u32);
extern void func_0212e60c(u32, s32);
extern void func_0212e600(void);
extern s32 func_0212c54c(u32);
extern s32 func_0212c520(void);
extern void func_021384f0(void);
extern void func_02138500(void);
extern void func_02138510(void);
extern void func_0212c464(void);
extern void func_0212bfb8(void);
extern void func_0212a9dc(void);
extern void func_0212a9e8(void);
extern void func_02129d80(u8 *);
extern void func_021299c0(void *, u32);
extern void func_0212e514(void);
extern void func_0212e4a0(void);
extern void func_0212e5d0(void);
extern void func_0212e534(void);
extern void func_021281b0(void);
extern void func_02128030(void *, u32);
extern void func_0212e608(u32, s32);
extern void func_0212e5f8(u32);
extern void func_02128880(void *, s32);
extern u8 data_021458c8[68];
extern void *data_02156b74;
extern u8 data_02156b7c[16];
extern u8 data_02156b8c[16];
extern u8 data_02156b9c[20];
extern void func_02132be0(void);
extern void func_0212a98c(void);
extern void func_02137eac(void);
extern void func_02137294(void);
extern void func_02136a24(void);
extern void func_0212bd48(void);
extern void func_0212d714(void);
extern void func_0212c56c(void);
extern void func_0212e5c8(void);
extern void func_0212eac8(void);
extern void func_0212e5dc(void);
extern void func_021385d4(void);
extern void func_0212eae0(void *, s32);
extern void func_0212e5ec(void *, s32);
extern void func_021382fc(s32, s32, void *, s32, void *);
extern s32 func_02138190(s32, void *, s32, void *);
extern void func_02128580(s32);
extern s32 data_02173ac0[];
extern u32 data_02173ad4[196];
extern s32 func_0212b72c(u8 *, s32, u8 *, u8 *);
/* Validate and decode the big-endian ADX loop metadata. */
s32 func_0212b8e0(u8 *header, s32 headerBytes, s32 *outField00, s16 *outField02, s16 *outLoopFlag, s32 *outLoopStartSample, s32 *outLoopStartByte, s32 *outLoopEndSample, s32 *outLoopEndByte) {
    u8 version;
    u8 revision;
    s32 error;
    s32 minimumBytes;
    s32 metadataOffset;
    u16 rawMagic;
    s16 rawHalfword;
    s16 swappedHalfword;
    s32 rawWord;
    u8 *loopMetadata;

    *outField02 = 0;
    error = func_0212b72c(header, headerBytes, &version, &revision);
    if (error != 0) {
        return error;
    }

    minimumBytes = 0x18;
    minimumBytes += 0x18;
    if (version == ADX_HEADER_VERSION_4) {
        minimumBytes += ADX_VERSION_4_EXTENSION_BYTES;
    }
    if (headerBytes < minimumBytes) {
        return ADX_ERROR_TRUNCATED;
    }

    rawMagic = *(u16 *)header;
    swappedHalfword = ((rawMagic >> 8) & 0xff) | ((rawMagic << 8) & 0xff00);
    if ((u16)swappedHalfword != ADX_HEADER_MAGIC) {
        return ADX_ERROR_FORMAT;
    }

    rawHalfword = *(s16 *)(header + 2);
    swappedHalfword = ((rawHalfword >> 8) & 0xff) | ((rawHalfword << 8) & 0xff00);
    if (swappedHalfword < minimumBytes - 4) {
        return ADX_ERROR_TRUNCATED;
    }

    metadataOffset = ADX_LOOP_METADATA_OFFSET;
    if (version == ADX_HEADER_VERSION_4) {
        metadataOffset += ADX_VERSION_4_EXTENSION_BYTES;
    }
    loopMetadata = header + metadataOffset;

    rawHalfword = *(s16 *)loopMetadata;
    *outField00 = (s16)(((rawHalfword >> 8) & 0xff) | ((rawHalfword << 8) & 0xff00));

    rawHalfword = *(s16 *)(loopMetadata + 2);
    *outField02 = ((rawHalfword >> 8) & 0xff) | ((rawHalfword << 8) & 0xff00);
    if (*outField02 != 1) {
        return ADX_ERROR_FORMAT;
    }

    rawHalfword = *(s16 *)(loopMetadata + 6);
    *outLoopFlag = ((rawHalfword >> 8) & 0xff) | ((rawHalfword << 8) & 0xff00);

    rawWord = *(s32 *)(loopMetadata + ADX_LOOP_START_SAMPLE);
    *outLoopStartSample = ((rawWord >> 24) & 0xff) | ((rawWord >> 8) & 0xff00) | ((rawWord << 8) & 0xff0000) | (rawWord << 24);

    rawWord = *(s32 *)(loopMetadata + ADX_LOOP_START_BYTE);
    *outLoopStartByte = ((rawWord >> 24) & 0xff) | ((rawWord >> 8) & 0xff00) | ((rawWord << 8) & 0xff0000) | (rawWord << 24);

    rawWord = *(s32 *)(loopMetadata + ADX_LOOP_END_SAMPLE);
    *outLoopEndSample = ((rawWord >> 24) & 0xff) | ((rawWord >> 8) & 0xff00) | ((rawWord << 8) & 0xff0000) | (rawWord << 24);

    rawWord = *(s32 *)(loopMetadata + ADX_LOOP_END_BYTE);
    *outLoopEndByte = ((rawWord >> 24) & 0xff) | ((rawWord >> 8) & 0xff00) | ((rawWord << 8) & 0xff0000) | (rawWord << 24);

    return 0;
}

/* Validate the ADX AINF extension and copy its metadata and trailing fields. */
s32 func_0212bad8(u8 *header, s32 headerBytes, s32 *outInfoValue,
                 u8 *infoBytes, s16 *outField18, s16 *outFields1c1e) {
    u8 version, revision;
    s32 minimumBytes, infoOffset, rawValue, result;
    u32 pairsRemaining;
    u16 rawMagic;
    s16 swappedHalfword;
    u8 *source;

    *outInfoValue = 0;
    result = func_0212b72c(header, headerBytes, &version, &revision);
    if (result) return result;
    minimumBytes = 0x18;
    minimumBytes += 0x24;
    if (version == ADX_HEADER_VERSION_4) minimumBytes += ADX_VERSION_4_EXTENSION_BYTES;
    if (headerBytes < minimumBytes) return ADX_ERROR_TRUNCATED;
    rawMagic = *(u16 *)header;
    swappedHalfword = ((rawMagic >> 8) & 255) | ((rawMagic << 8) & 0xff00);
    if ((u16)swappedHalfword != ADX_HEADER_MAGIC) return ADX_ERROR_FORMAT;
    minimumBytes -= 4;
    rawValue = *(s16 *)(header + 2);
    swappedHalfword = ((rawValue >> 8) & 255) | ((rawValue << 8) & 0xff00);
    if (swappedHalfword < minimumBytes) return ADX_ERROR_TRUNCATED;
    infoOffset = ADX_LOOP_METADATA_OFFSET;
    if (version == ADX_HEADER_VERSION_4) infoOffset += ADX_VERSION_4_EXTENSION_BYTES;
    rawValue = *(s16 *)(header + infoOffset + 2);
    infoOffset += 4;
    if ((s16)(((rawValue >> 8) & 255) | ((rawValue << 8) & 0xff00))) infoOffset += 20;
    source = header + infoOffset;
    if (((source[0] << 24) | (source[1] << 16) | (source[2] << 8) | source[3]) != ADX_AINF_MAGIC) return ADX_ERROR_FORMAT;
    rawValue = *(s32 *)(source + 4);
    *outInfoValue = ((rawValue >> 24) & 255) | ((rawValue >> 8) & 0xff00) | ((rawValue << 8) & 0xff0000) | (rawValue << 24);
    source = header + (infoOffset + 8);
    pairsRemaining = 8;
    do {
        u8 firstByte = source[0], secondByte = source[1];
        source += 2;
        infoBytes[1] = secondByte;
        infoBytes[0] = firstByte;
        infoBytes += 2;
    } while (--pairsRemaining);
    header += infoOffset;
    rawValue = *(s16 *)(header + ADX_AINF_FIELD_18);
    *outField18 = ((rawValue >> 8) & 255) | ((rawValue << 8) & 0xff00);
    rawValue = *(s16 *)(header + ADX_AINF_FIELD_1C);
    outFields1c1e[0] = ((rawValue >> 8) & 255) | ((rawValue << 8) & 0xff00);
    rawValue = *(s16 *)(header + ADX_AINF_FIELD_1E);
    outFields1c1e[1] = ((rawValue >> 8) & 255) | ((rawValue << 8) & 0xff00);
    return 0;
}

s32 func_0212bcd0(s16 *header, s32 availableBytes, s16 *dataOffset) {
    /* Validate the 0x8001 stream signature and decode its big-endian data offset. */
    u16 rawSignature;
    s16 signature;
    s16 rawOffset;

    if (availableBytes < ADX_BASE_HEADER_BYTES) {
        return -1;
    }
    rawSignature = (u16)header[0];
    signature = ((rawSignature >> 8) & 0xff) | ((rawSignature << 8) & 0xff00);
    if ((u16)signature != ADX_HEADER_SIGNATURE) {
        return -2;
    }
    rawOffset = header[1];
    *dataOffset = ((rawOffset >> 8) & 0xff) | ((rawOffset << 8) & 0xff00);
    *dataOffset += ADX_HEADER_PREFIX_BYTES;
    return 0;
}

/* Initialize the shared CRI error buffer and clear its callback registration. */
void func_0212bd48(void) {
    func_02013878(data_021739ac, 0, CRI_ERROR_MESSAGE_BYTES);
    data_02173984[CRI_ERROR_CALLBACK_FUNCTION] = 0;
    data_02173984[CRI_ERROR_CALLBACK_CONTEXT] = 0;
}

/* Clear the shared CRI error message and unregister its callback. */
void func_0212bd78(void) {
    func_02013878(data_021739ac, 0, CRI_ERROR_MESSAGE_BYTES);
    data_02173984[CRI_ERROR_CALLBACK_FUNCTION] = 0;
    data_02173984[CRI_ERROR_CALLBACK_CONTEXT] = 0;
}

void func_0212bda8(void *message) {
    /* Dispatch an error message to the CRI callback and diagnostic logger. */
    if (message == NULL) {
        func_021380bc(data_02156b60);
        return;
    }
    func_02132c08(data_021739ac, CRI_ERROR_MESSAGE_BYTES, message, CRI_ERROR_STRING_LIMIT);
    if (data_02173984[CRI_ERROR_CALLBACK_FUNCTION] != 0) {
        ((void (*)(u32, void *))data_02173984[CRI_ERROR_CALLBACK_FUNCTION])(data_02173984[CRI_ERROR_CALLBACK_CONTEXT], data_021739ac);
    }
    func_021380bc(data_021739ac);
}

/* Concatenate two error strings and notify the registered and diagnostic callbacks. */
void func_0212be08(void *messagePrefix, void *messageSuffix) {
    if (messagePrefix == NULL || messageSuffix == NULL) {
        func_021380bc(data_02156b68);
        return;
    }
    func_02132c08(data_021739ac, CRI_ERROR_MESSAGE_BYTES, messagePrefix, CRI_ERROR_STRING_LIMIT);
    func_02132c2c(data_021739ac, CRI_ERROR_MESSAGE_BYTES, messageSuffix, CRI_ERROR_STRING_LIMIT);
    if (data_02173984[CRI_ERROR_CALLBACK_FUNCTION] != 0) {
        ((void (*)(u32, void *))data_02173984[CRI_ERROR_CALLBACK_FUNCTION])(data_02173984[CRI_ERROR_CALLBACK_CONTEXT], data_021739ac);
    }
    func_021380bc(data_021739ac);
}

/* Extract decimal remainders, then overwrite the output with reversed shared scratch bytes. */
void func_0212be8c(s32 value, s8 *output, s32 outputCapacity) {
    s32 digitIndex;
    s32 copyLength;

    for (digitIndex = 0; digitIndex < 0x20; digitIndex++) {
        output[digitIndex] = value % 10;
        value /= 10;
        if (value == 0) {
            output[digitIndex] = 0;
            break;
        }
    }
    copyLength = func_02016da4(data_0217398c);
    if (copyLength >= outputCapacity - 1) {
        copyLength = outputCapacity - 1;
    }
    for (digitIndex = 0; digitIndex < copyLength; digitIndex++) {
        output[digitIndex] = data_0217398c[copyLength - 1 - digitIndex];
    }
    output[digitIndex] = 0;
}

/* Format two diagnostic values separated by a space, retaining the original second-field capacity. */
void func_0212bf38(s32 firstValue, s32 secondValue, s8 *output, s32 outputCapacity) {
    func_0212be8c(firstValue, output, outputCapacity);
    func_02132c2c(output, outputCapacity, data_02156b70, outputCapacity - func_02016da4(output) - 1);
    func_0212be8c(secondValue, output + func_02016da4(output), 4 - func_02016da4(output));
}

void func_0212bfa4(void) {
    func_0212a9f4();
    func_0212bfb8();
    func_0212a9f8();
}

void func_0212bfb8(void) {
    /* Run the guarded ADX service phases between the before and after callbacks. */
    func_0212a9dc();
    if (data_02173aac[ADX_SERVICE_PHASE] != 0) {
        func_0212a9e8();
        return;
    }
    data_02173aac[ADX_SERVICE_PHASE] = 1;
    func_0212a9e8();
    if (data_02173aac[ADX_SERVICE_BEFORE_CALLBACK] != 0) {
        ((void (*)(u32))data_02173aac[ADX_SERVICE_BEFORE_CALLBACK])(data_02173aac[ADX_SERVICE_BEFORE_ARGUMENT]);
    }
    data_02173aac[ADX_SERVICE_PHASE] = 3;
    func_0212e514();
    data_02173aac[ADX_SERVICE_PHASE] = 4;
    func_0212e4a0();
    data_02173aac[ADX_SERVICE_PHASE] = 5;
    func_0212e5d0();
    data_02173aac[ADX_SERVICE_PHASE] = 6;
    func_0212e4a0();
    data_02173aac[ADX_SERVICE_PHASE] = 7;
    func_0212e514();
    data_02173aac[ADX_SERVICE_PHASE] = 9;
    func_0212e534();
    data_02173aac[ADX_SERVICE_PHASE] = 0;
    if (data_02173aac[ADX_SERVICE_AFTER_CALLBACK] != 0) {
        ((void (*)(u32))data_02173aac[ADX_SERVICE_AFTER_CALLBACK])(data_02173aac[ADX_SERVICE_AFTER_ARGUMENT]);
    }
}

void func_0212c068(void *arg0, void *arg1) {
    func_0212bda8(arg1);
}

void func_0212c078(void *arg0, void *arg1) {
    func_0212bda8(arg1);
}

s32 func_0212c088(void) {
    func_0212c464();
    return 0;
}

extern void func_021285b0(void);
s32 func_0212c098(void) {
    func_021285b0();
    return 0;
}

extern void func_0212bfa4(void);
s32 func_0212c0a8(void) {
    func_0212bfa4();
    return 0;
}

/* Initialize ADXT subsystems and callbacks on the first library reference. */
void func_0212c0b8(void) {
    data_02156b74 = data_021458c8;
    func_02132be0();
    if (data_02173ac0[ADXT_INITIALIZATION_REFERENCES] == 0) {
        func_0212a98c();
        func_0212a9dc();
        func_02137eac();
        func_02137294();
        func_02136a24();
        func_0212bd48();
        func_0212d714();
        func_0212c56c();
        func_0212e5c8();
        func_0212eac8();
        func_0212e5dc();
        func_021385d4();
        func_0212eae0(func_0212c068, 0);
        func_0212e5ec(func_0212c078, 0);
        __clear(data_02173ad4, ADXT_PLAYER_POOL_BYTES);
        func_021382fc(2, 1, func_0212c098, 0, data_02156b7c);
        data_02173ac0[1] = func_02138190(4, func_0212c0a8, 0, data_02156b8c);
        data_02173ac0[3] = func_02138190(5, func_0212c088, 0, data_02156b9c);
        data_02173ac0[0] = 0;
        data_02173ac0[2] = 0;
        func_02128580(0x3c);
        func_0212a9e8();
    }
    data_02173ac0[ADXT_INITIALIZATION_REFERENCES]++;
}

extern s32 data_02173ac0[];
extern char data_02156bb0[];
extern char data_02156bfc[];

extern void func_02138130(const char *);
extern void func_02127fe0(void);
extern void func_0212ead4(void);
extern void func_0212e5cc(void);
extern void func_0212d76c(void);
extern void func_0212e5e0(void);
extern void func_0213825c(s32, s32);
extern void func_02138618(void);
extern void func_0212c5cc(void);
extern void func_0212bd78(void);
extern void func_02136a9c(void);
extern void func_02137318(void);
extern void func_02137f1c(void);
extern void func_0212a9b4(void);
extern void func_02127e58(void *);
void func_0212c200(void) {
    /* Release an ADXT initialization reference and tear down services after the last one. */
    s32 playerIndex;
    if (data_02173ac0[ADXT_INITIALIZATION_REFERENCES] <= 0) {
        func_02138130(data_02156bb0);
        return;
    }
    data_02173ac0[ADXT_INITIALIZATION_REFERENCES]--;
    if (data_02173ac0[ADXT_INITIALIZATION_REFERENCES] != 0) {
        return;
    }
    func_02127fe0();
    func_0212ead4();
    func_0212e5cc();
    func_0212d76c();
    func_0212e5e0();
    func_0212a9dc();
    func_0213825c(ADXT_TIME_SERVER_GROUP, 1);
    func_0213825c(ADXT_FILESYSTEM_SERVER_GROUP, data_02173ac0[ADXT_FILESYSTEM_SERVER_ID]);
    func_0213825c(ADXT_MAIN_THREAD_SERVER_GROUP, data_02173ac0[ADXT_MAIN_THREAD_SERVER_ID]);
    func_02138618();
    func_0212c5cc();
    func_0212bd78();
    func_02136a9c();
    func_02137318();
    func_02137f1c();
    func_0212a9e8();
    func_0212a9b4();
    for (playerIndex = 0; playerIndex < ADXT_MAIN_PLAYER_COUNT; playerIndex++) {
        if (((s8 (*)[196])data_02173ad4)[playerIndex][0] != 0) {
            func_02138130(data_02156bfc);
            func_02127e58(((s8 (*)[196])data_02173ad4)[playerIndex]);
        }
    }
}

void func_0212c2d8(u8 *player, void *filename, u32 rangeStart, u32 rangeLength) {
    /* Queue a filename range for ADXT playback and report parameter or entry errors. */
    u32 filenameReader = *(u32 *)(player + ADXT_FILENAME_READER);
    if (player == NULL) {
        func_0212bda8(data_02156c28);
        return;
    }
    if (func_0212e604(filenameReader, filename, 0, rangeStart, rangeLength) < 0) {
        func_0212be08(data_02156c58, filename);
    }
}

void func_0212c338(u8 *playback) {
    /* Restart the owned input stream for seamless ADXT playback. */
    u32 reader = *(u32 *)(playback + ADXT_FILENAME_READER);
    void *inputStream;
    if (playback == NULL) {
        func_0212bda8(data_02156c74);
        return;
    }
    func_021281b0();
    func_0212a9dc();
    *(u8 *)(playback + ADXT_SOURCE_MODE) = ADXT_SOURCE_SEAMLESS;
    func_02128030(playback, *(u32 *)(playback + ADXT_OWNED_STREAM));
    inputStream = *(void **)(playback + ADXT_STREAM);
    ((void (*)(void *))(*(u32 **)inputStream)[ADXT_STREAM_RESET_SLOT])(inputStream);
    func_0212e608(reader, *(s16 *)(playback + ADXT_READER_SECTORS) << ADXT_SECTOR_BYTE_SHIFT);
    func_0212a9e8();
    func_0212e5f8(reader);
    func_02128880(playback, 1);
}

void func_0212c3b0(void *player, void *filename) {
    /* Start file playback between the platform's entry and exit hooks. */
    func_0212a9f4();
    ((void (*)(void *, void *))func_0212c3d4)(player, filename);
    func_0212a9f8();
}

void func_0212c3d4(void *arg0, void *arg1) {
    func_0212c3ec((u8 *)arg0, arg1, 0, 0xfffff);
}

/* Copy the filename, configure its playback range, and start the ADXT player. */
void func_0212c3ec(u8 *player, void *filename, s32 rangeStart, s32 rangeLength) {
    u32 reader;
    if (player == NULL || filename == NULL) {
        func_0212bda8(data_02156ca4);
        return;
    }
    func_02132bf8(*(void **)(player + ADXT_FILENAME_BUFFER), ADXT_FILENAME_BUFFER_BYTES, filename);
    *(void **)(player + ADXT_ACTIVE_FILENAME) = *(void **)(player + ADXT_FILENAME_BUFFER);
    reader = *(u32 *)(player + ADXT_FILENAME_READER);
    func_0212e5fc(reader);
    func_0212c2d8(player, *(void **)(player + ADXT_ACTIVE_FILENAME), rangeStart, rangeLength);
    func_0212e60c(reader, 1);
    func_0212c338(player);
}

extern void func_0212c478(void);
void func_0212c464(void) {
    func_0212a9f4();
    func_0212c478();
    func_0212a9f8();
}

void func_0212c478(void) {
    /* Invoke the callbacks before and after the ADXT backend service hook. */
    if (data_02173de4[ADXT_SERVICE_BEFORE_CALLBACK] != 0) {
        ((void (*)(u32))data_02173de4[ADXT_SERVICE_BEFORE_CALLBACK])(data_02173de4[ADXT_SERVICE_BEFORE_CONTEXT]);
    }
    func_0212e600();
    if (data_02173de4[ADXT_SERVICE_AFTER_CALLBACK] != 0) {
        ((void (*)(u32))data_02173de4[ADXT_SERVICE_AFTER_CALLBACK])(data_02173de4[ADXT_SERVICE_AFTER_CONTEXT]);
    }
}

extern u32 data_02156cd8[4];
void func_0212c4b8(u32 arg0) {
    data_02156cd8[0] = arg0;
}

/* Run all ADXT service groups, group 5, or groups 6 and 7 according to the resolved mode. */
s32 func_0212c4c8(void) {
    s32 serviceMode = func_0212c54c(data_02156cd8[0]);
    switch (serviceMode) {
    case ADXT_SERVICE_AUTO:
    case ADXT_SERVICE_NONE:
        break;
    case ADXT_SERVICE_ALL:
        func_0212c520();
        break;
    case ADXT_SERVICE_GROUP_5:
        func_021384f0();
        break;
    case ADXT_SERVICE_GROUPS_6_7:
        func_02138500();
        func_02138510();
        break;
    }
    return 0;
}

extern void func_021384a0(void);
extern void func_021384b0(void);
extern void func_021384c0(void);
extern void func_021384d0(void);
extern void func_021384e0(void);
/* Dispatch all eight middleware server callback groups in their required service order. */
s32 func_0212c520(void) {
    func_021384a0();
    func_021384b0();
    func_021384c0();
    func_021384d0();
    func_021384f0();
    func_02138500();
    func_02138510();
    func_021384e0();
    return 0;
}

extern s32 func_0212ea3c(void);
/* Resolve automatic ADXT servicing to group 5 when the threaded service is initialized. */
s32 func_0212c54c(u32 serviceMode) {
    if (serviceMode != (u32)ADXT_SERVICE_AUTO) {
        return serviceMode;
    }
    return func_0212ea3c() == 1 ? ADXT_SERVICE_GROUP_5 : ADXT_SERVICE_ALL;
}

void func_0212c56c(void) {
    /* Initialize the ADX stream service and clear its stream slots on the first reference. */
    if (data_02173df4[4] == 0) {
        func_02129bd8();
        __clear(data_02173e08, 720);
    }
    data_02173df4[4]++;
}

s32 func_0212c7b0(s8 *arg0) {
    return arg0[1];
}

extern void func_0212999c(void *, u32);
void func_0212c7b8(void *arg0, u32 arg1) {
    *(u32 *)((u8 *)arg0 + 8) = arg1;
    func_0212999c(*(void **)((u8 *)arg0 + 4), arg1);
}

void func_0212c7cc(u8 *arg0, u32 arg1) {
    *(u32 *)(arg0 + 0x38) = arg1;
    func_021299c0(*(void **)(arg0 + 4), arg1);
}

extern void func_02129a2c(void *);
void func_0212c7e0(void *arg0) {
    func_02129a2c(*(void **)((u8 *)arg0 + 4));
}

void func_0212c624(void *);
void func_0212a53c(void *);
void func_0212c7f0(u8 *arg0) {
    func_0212c624(arg0);
    arg0[1] = 1;
}

void func_0212c808(u8 *arg0) {
    func_0212a53c(*(void **)(arg0 + 4));
    arg0[1] = 0;
}

#pragma optimize_for_size off
extern void *memset(void *, int, unsigned long);
#pragma intrinsics on
/* Clear the ADX stream pool when its last initialization reference is released. */
void func_0212c5cc(void) {
    volatile u32 *streamService = data_02173df4;
    streamService[4]--;
    if (streamService[4] != 0) return;
    __clear(data_02173e08, 720);
}
void func_0212c624(void *streamPointer) {
    /* Reset stream counters, sample limits, and pending output state for playback. */
    u8 *stream = (u8 *)streamPointer;
    *(u32 *)(stream + 0xa0) = 0;
    *(u32 *)(stream + ADX_STREAM_BUFFERED_SAMPLES) = 0;
    *(u32 *)(stream + ADX_STREAM_INPUT_BYTES) = 0;
    *(u32 *)(stream + ADX_STREAM_DECODED_SAMPLES) = 0;
    *(s32 *)(stream + ADX_STREAM_MAX_OUTPUT_SAMPLES) = 0x7fffffff;
    *(s32 *)(stream + ADX_STREAM_SAMPLE_LIMIT) = -1;
    *(u32 *)(stream + ADX_STREAM_TOTAL_SAMPLES) = 0;
    *(u32 *)(stream + ADX_STREAM_TOTAL_INPUT_BYTES) = 0;
    *(u8 *)(stream + 0x3) = 0;
    *(u32 *)(stream + 0xa8) = 0;
    *(u32 *)(stream + 0xac) = 0;
}

/* Allocate a streaming decoder and bind its input and output buffers. */
u8 *func_0212c660(u32 work, s32 bufferCount, void **buffers) {
    u8 *stream;
    s32 bufferSize;
    s32 halfSize;
    s32 halfExtra;
    s32 zero = 0;
    void *inputBuffer = buffers[0];
    s32 i;
    for (i = 0; i < ADX_STREAM_SLOT_COUNT; i++) {
        if (*(volatile s8 *)((u8 *)data_02173e08 + i * ADX_STREAM_SLOT_BYTES) == 0) {
            break;
        }
    }
    if (i == ADX_STREAM_SLOT_COUNT) {
        return NULL;
    }
    stream = (u8 *)data_02173e08 + i * ADX_STREAM_SLOT_BYTES;
    bufferSize = func_02137d44(inputBuffer);
    halfSize = func_02137dbc(inputBuffer) / 2;
    halfExtra = func_02137e34(inputBuffer) / 2;
    *(u8 **)(stream + ADX_STREAM_DECODER) = func_02129cac(bufferCount, bufferSize, halfSize, halfSize + halfExtra);
    if (!*(u8 **)(stream + ADX_STREAM_DECODER)) {
        return NULL;
    }
    func_0212a1c8(*(void **)(stream + ADX_STREAM_DECODER), func_0212caec, stream);
    *(u32 *)(stream + ADX_STREAM_WORK) = work;
    stream[ADX_STREAM_BUFFER_COUNT] = bufferCount;
    for (i = 0; i < bufferCount; i++) {
        *(void **)(stream + ADX_STREAM_BUFFERS + i * 4) = buffers[i];
    }
    stream[1] = zero;
    func_0212c624(stream);
    *(s32 *)(stream + ADX_STREAM_END_CALLBACK) = zero;
    *(s32 *)(stream + ADX_STREAM_END_CONTEXT) = zero;
    *(s32 *)(stream + ADX_STREAM_EVENT_CALLBACK) = zero;
    *(s32 *)(stream + ADX_STREAM_EVENT_CONTEXT) = zero;
    stream[0] = 1;
    return stream;
}

/* Release a streaming decoder and clear its stream-pool slot under the library lock. */
void func_0212c770(u8 *stream) {
    u8 *decoder;
    if (stream == NULL) {
        return;
    }
    decoder = *(u8 **)(stream + ADX_STREAM_DECODER);
    if (decoder != NULL) {
        *(u32 *)(stream + ADX_STREAM_DECODER) = 0;
        func_02129d80(decoder);
    }
    func_0212a9dc();
    func_02013878(stream, 0, ADX_STREAM_SLOT_BYTES);
    func_0212a9e8();
}

