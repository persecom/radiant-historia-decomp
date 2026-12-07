/* 40 functions from 0x02127E74 to 0x02128B80 (main), found by ds-decomp. */
#include "common.h"
#include "adx_header.h"
extern u8 data_02156804[40];

typedef struct {
    s8 field_0;
    u8 field_1[0xc3];
} Unk_02173ad4;

extern Unk_02173ad4 data_02173ad4[4];
extern void func_02127e74(u8 *);

typedef struct {
    u8 f0;
    u8 f1;
    s8 f2;
    s8 f3;
    void *f4;
    void *f8;
    u8 padc[4];
    void *f10;
    u32 f14;
    void *arr[4];
    u8 pad28[0x14];
    s16 f3c;
    s16 f3e;
    u8 pad40[0xc];
    u32 f4c;
    u8 pad50[0x21];
    u8 f71;
    u8 pad72[2];
    void *f74;
    void *arr78[2];
    void *arr80[2];
    u8 pad88[4];
    u32 f8c;
    u32 f90;
    u8 pad94[8];
    u32 f9c;
    u32 fa0;
    u32 fa4;
    u8 padA8[0x18];
    u32 fc0;
} Unk_02128030;

extern void *data_02173ac0;
extern void *data_0215677c;
extern void func_0212c7b8(void *, void *);
extern void func_0212c7f0(void *);
extern void func_0212e5b8(void *);
extern void func_0212e538(void *, s32, s32);
extern void func_0212ddf0(void *, void *);
extern void func_0212ddb8(void *, u32, u32);
extern void func_0212dc14(void *, void *);
extern void func_0212dce4(void *);
extern void func_0212db28(void *);
extern void func_0212da70(void *, u32, u32, u32, u64);
extern s32 func_0212dc94(void *);
extern void func_0212ebb0(void *);
extern void func_0212a9dc(void);
extern void func_0212eb10(void *, s32);
extern void func_0212eb1c(void *, s32);
extern void func_0212c808(void *);
extern void func_0212a9e8(void);
extern void func_0212bda8(void *);
extern void func_0212d4d0(void);
extern void func_0212eb50(void);
extern void func_02129588(void *);
extern u8 data_02173428[];
extern u8 data_0215687c[];
extern u8 data_02156934[];
extern u8 data_02156960[];
extern s32 func_0212d5b0(void *);
extern s32 func_0212d64c(void *);
extern void func_0212eb74(void *, s32);
extern void func_0212e5fc(void *);
extern u8 data_0215682c[40];
extern u8 data_02156854[40];
extern void func_0212d558(void *);
extern u8 data_021569b8[];
extern s32 func_0212eba4(void *);
extern s32 func_0212d5b0(void *);

extern void func_0212869c(void *, void *);
extern void func_0212a9f4(void);
extern void func_021281cc(void *);
extern void func_0212a9f8(void);
extern void func_02127ff4(void);
void func_02128268(void *);
void func_02127e74(u8 *playback) {
    s32 zero = 0;
    void *resource;
    s32 channel;
    /* Stop ADXT playback, release owned decoder and stream resources, and clear its work area. */
    if (playback == NULL) { func_0212bda8(data_02156804); return; }
    func_02127e38();
    if (*(s8 *)playback == 1) func_02128268(playback);
    resource = *(void **)(playback + ADXT_FILE);
    if (resource) { *(void **)(playback + ADXT_FILE) = NULL; func_0212eaf8(resource); }
    resource = *(void **)(playback + ADXT_DECODER);
    if (resource) { *(void **)(playback + ADXT_DECODER) = NULL; func_0212c770(resource); }
    resource = *(void **)(playback + ADXT_OUTPUT);
    if (resource) { *(void **)(playback + ADXT_OUTPUT) = NULL; func_0212ddb8(resource, 0, 0); func_0212da24(resource); }
    resource = *(void **)(playback + ADXT_EXTRA_WORK);
    if (resource) { *(void **)(playback + ADXT_EXTRA_WORK) = NULL; func_0212e5e8(resource); }
    func_0212a9dc();
    resource = *(void **)(playback + ADXT_OWNED_STREAM);
    if (resource) { *(void **)(playback + ADXT_OWNED_STREAM) = NULL; (*(void (**)(void *))(*(u8 **)resource + ADXT_STREAM_DESTROY_METHOD))(resource); }
    for (channel = 0; channel < *(s8 *)(playback + ADXT_CHANNEL_COUNT); channel++) {
        resource = ((Unk_02128030 *)playback)->arr[channel];
        if (resource) { ((Unk_02128030 *)playback)->arr[channel] = NULL; (*(void (**)(void *))(*(u8 **)resource + ADXT_STREAM_DESTROY_METHOD))(resource); }
        resource = ((Unk_02128030 *)playback)->arr78[channel];
        if (resource) { ((Unk_02128030 *)playback)->arr78[channel] = NULL; (*(void (**)(void *))(*(u8 **)resource + ADXT_STREAM_DESTROY_METHOD))(resource); }
        resource = ((Unk_02128030 *)playback)->arr80[channel];
        if (resource) { ((Unk_02128030 *)playback)->arr80[channel] = NULL; (*(void (**)(void *))(*(u8 **)resource + ADXT_STREAM_DESTROY_METHOD))(resource); }
    }
    resource = *(void **)(playback + ADXT_WORK_BUFFER);
    if (resource) { *(void **)(playback + ADXT_WORK_BUFFER) = NULL; func_0212e5c4(resource); }
    func_02013878(playback, zero, ADXT_WORK_SIZE);
    *playback = zero;
    func_0212a9e8();
}

void func_02127fe0(void) {
    func_0212a9f4();
    func_02127ff4();
    func_0212a9f8();
}

void func_02127ff4(void) {
    /* Destroy every allocated player in the fixed ADXT playback pool. */
    s32 playerIndex;
    for (playerIndex = 0; playerIndex < ADXT_MAIN_PLAYER_COUNT; playerIndex++) {
        if (((AdxtPlayerSlot *)&data_02173ad4[playerIndex])->inUse == 1) {
            func_02127e74((u8 *)&data_02173ad4[playerIndex]);
        }
    }
}

void func_02128030(Unk_02128030 *playback, void *inputStream) {
    s32 channel;
    /* Reset channel streams, attach decoder input, and initialize ADXT playback state. */
    for (channel = 0; channel < (s8)playback->f3; channel++) {
        void *channelStream = playback->arr[channel];
        ((void (**)(void *))*(void **)channelStream)[5](channelStream);
    }
    func_0212c7b8(playback->f4, inputStream);
    playback->f14 = (u32)inputStream;
    func_0212c7f0(playback->f4);
    playback->f1 = 1;
    playback->f4c = 0;
    playback->f71 = 0;
    playback->f8c = 0x7fffffff;
    playback->f90 = -1;
    playback->f9c = 0;
    playback->fa4 = 0;
    playback->fa0 = (u32)data_02173ac0;
    playback->fc0 = 0;
    if (playback->f2 == 4) {
        func_0212869c(playback, 0);
    }
    if (playback->f74 != NULL) {
        func_0212e5b8(playback->f74);
    }
}

void func_021280f0(Unk_02128030 *playback, u32 filename, u32 openMode, u32 startSector, s32 sectorCount) {
    /* Configure the buffered file reader, start its sector range, and attach the decoder stream. */
    func_0212e538(playback->f8, (s16)playback->f3e << ADXT_SECTOR_BYTE_SHIFT, (s16)playback->f3c << ADXT_SECTOR_BYTE_SHIFT);
    func_0212ddf0(playback->f8, data_0215677c);
    func_0212ddb8(playback->f8, 0, 0);
    func_0212dc14(playback->f8, 0);
    func_0212dce4(playback->f8);
    func_0212db28(playback->f8);
    func_0212da70(playback->f8, filename, openMode, startSector, (u64)((s64)sectorCount << ADXT_SECTOR_BYTE_SHIFT));
    func_0212dc94(playback->f8);
    func_02128030(playback, playback->f10);
}

void func_021281b0(void *arg0) {
    func_0212a9f4();
    func_021281cc(arg0);
    func_0212a9f8();
}

void func_021281cc(void *handle) {
    Unk_02128030 *playback = (Unk_02128030 *)handle;
    void *inputStream;
    /* Stop output and decoding, release owned input, and clear playback state. */
    func_0212a9dc();
    func_0212eb10(*(void **)((u8 *)playback + ADXT_FILE), 0);
    func_0212eb1c(*(void **)((u8 *)playback + ADXT_FILE), 0);
    func_0212c808(playback->f4);
    if (playback->f2 == ADXT_SOURCE_OWNED_STREAM && playback->f14 != 0) {
        inputStream = (void *)playback->f14;
        playback->f14 = 0;
        ((void (**)(void *))*(void **)inputStream)[ADXT_STREAM_DESTROY_SLOT](inputStream);
    }
    if (playback->f74 != NULL) func_0212e5bc(playback->f74);
    playback->f14 = 0;
    playback->f1 = ADXT_STOPPED;
    *(u8 *)((u8 *)playback + ADXT_UNK_A8) = 0;
    func_0212a9e8();
}

extern void func_02128268(void *);
void func_0212824c(void *arg0) {
    func_0212a9f4();
    func_02128268(arg0);
    func_0212a9f8();
}

void func_02128268(void *handle) {
    Unk_02128030 *playback = (Unk_02128030 *)handle;
    void *inputStream;
    /* Stop buffered input, reset seamless playback resources, then stop decoding and output. */
    if (handle == NULL) {
        func_0212bda8(data_0215682c);
        return;
    }
    if (playback->f8 != NULL) {
        func_0212db28(playback->f8);
    }
    if (playback->f2 == ADXT_SOURCE_SEAMLESS) {
        func_0212e5fc(*(void **)((u8 *)playback + ADXT_FILENAME_READER));
        if (playback->f14 != 0) {
            inputStream = (void *)playback->f14;
            ((void (**)(void *))*(void **)inputStream)[ADXT_STREAM_RESET_SLOT](inputStream);
        }
    }
    func_021281cc(handle);
}

extern void *func_021282f0(void *);
void *func_021282cc(void *player) {
    /* Query the player's status between the platform's entry and exit hooks. */
    void *status;
    func_0212a9f4();
    status = func_021282f0(player);
    func_0212a9f8();
    return status;
}

void *func_021282f0(void *playback) {
    /* Return the signed playback status, reporting an error for a null player. */
    if (playback != NULL) {
        return (void *)(s32)*(s8 *)((u8 *)playback + ADXT_PLAYBACK_STATE);
    }
    func_0212bda8(data_02156854);
    return (void *)-1;
}

extern void *func_02128338(void *);
/* Return the ADXT player channel count through the library entry/exit hooks. */
void *func_02128314(void *player) {
    void *channelCount;
    func_0212a9f4();
    channelCount = func_02128338(player);
    func_0212a9f8();
    return channelCount;
}

/* Return the ADXT player's channel count once its header is ready, or -1 for a null player. */
void *func_02128338(void *player) {
    if (player == NULL) {
        func_0212bda8(data_0215687c);
        return (void *)-1;
    }
    if (*(s8 *)((u8 *)player + ADXT_PLAYBACK_STATE) < 2) {
        return NULL;
    }
    return (void *)func_0212d5b0(*(void **)((u8 *)player + ADXT_DECODER));
}

extern void func_021283a0(u32, u32, u32);
/* Set one ADXT playback channel's output pan through the API hooks. */
void func_02128374(u32 playback, u32 channel, u32 pan) {
    func_0212a9f4();
    func_021283a0(playback, channel, pan);
    func_0212a9f8();
}

extern u8 data_021568a8[];
extern u8 data_021568dc[];
extern u8 data_02156908[];
extern s32 data_02173ac8;
extern s32 func_0212d694(void *, s32);
extern void func_0212eb80(void *, s32, s32);
void func_021283a0(u32 handleValue, u32 channelValue, u32 panValue) {
    /* Set ADXT output pan, combining the requested pan with the stream's channel offset. */
    u8 *handle = (u8 *)handleValue;
    s32 channel = (s32)channelValue;
    s32 requestedPan = (s32)panValue;
    s32 streamPan;
    s32 outputPan;

    if (handle == NULL) {
        func_0212bda8(data_021568a8);
        return;
    }
    if (channel != 0 && channel != 1) {
        func_0212bda8(data_021568dc);
        return;
    }
    if (requestedPan != -0x80) {
        if (requestedPan < -0xf) {
            requestedPan = -0xf;
        } else if (requestedPan > 0xf) {
            requestedPan = 0xf;
        }
    }
    if (*(s8 *)(handle + 0xa9) == 1) {
        streamPan = func_0212d694(*(void **)(handle + 4), channel);
        if (streamPan == -0x80) {
            streamPan = 0;
        }
    } else {
        streamPan = 0;
    }
    if (data_02173ac8 == 0) {
        if (requestedPan == -0x80) {
            if (func_0212d5b0(*(void **)(handle + 4)) == 2) {
                outputPan = (channel == 0) ? -0xf : 0xf;
            } else {
                outputPan = 0;
            }
            outputPan += streamPan;
        } else {
            outputPan = requestedPan + streamPan;
        }
    } else {
        outputPan = 0;
    }
    *(s16 *)(handle + channel * 2 + 0x42) = requestedPan;
    if (channel < *(s8 *)(handle + 3)) {
        func_0212eb80(*(void **)(handle + 0xc), channel, outputPan);
    } else {
        func_0212bda8(data_02156908);
    }
}

extern void func_021284e0(u8 *, s16);
/* Set ADX playback volume between the platform's entry and exit hooks. */
void func_021284bc(void *player, void *volume) {
    func_0212a9f4();
    ((void (*)(void *, void *))func_021284e0)(player, volume);
    func_0212a9f8();
}

/* Set ADXT output volume, adding the decoder offset when enabled. */
void func_021284e0(u8 *player, s16 volume) {
    s32 volumeOffset;
    if (player == NULL) {
        func_0212bda8(data_02156934);
        return;
    }
    *(s16 *)(player + ADXT_REQUESTED_VOLUME) = volume;
    if (*(s8 *)(player + ADXT_USE_DECODER_VOLUME) == 1) {
        volumeOffset = func_0212d64c(*(void **)(player + ADXT_VOLUME_DECODER));
    } else {
        volumeOffset = 0;
    }
    func_0212eb74(*(void **)(player + ADXT_VOLUME_OUTPUT_HANDLE), *(s16 *)(player + ADXT_REQUESTED_VOLUME) + volumeOffset);
}

extern void *func_02128554(void *);
void *func_02128530(void *player) {
    /* Query ADXT output volume between the platform's entry and exit hooks. */
    void *outputVolume;
    func_0212a9f4();
    outputVolume = func_02128554(player);
    func_0212a9f8();
    return outputVolume;
}

/* Return the requested ADXT output volume, reporting a null player as a parameter error. */
void *func_02128554(void *player) {
    if (player != NULL) {
        return (void *)(s32)*(s16 *)((u8 *)player + ADXT_REQUESTED_VOLUME);
    }
    func_0212bda8(data_02156960);
    return NULL;
}

void func_02128578(u8 *arg0, u8 arg1) {
    arg0[0xa9] = arg1;
}

extern void func_0212859c(void *);
void func_02128580(void *arg0) {
    func_0212a9f4();
    func_0212859c(arg0);
    func_0212a9f8();
}

void func_0212859c(void *arg0) {
    *(void **)(data_02173428 + 0x14) = arg0;
    *(void **)(data_02173428 + 0x10) = arg0;
}

extern void func_021285c4(void);
void func_021285b0(void) {
    func_0212a9f4();
    func_021285c4();
    func_0212a9f8();
}

void func_021285c4(void) {
    /* Service active ADXT players once, guarding reentry and invoking phase callbacks. */
    func_0212a9dc();
    if (*(u32 *)(data_02173428 + ADXT_MAIN_PHASE) != ADXT_MAIN_IDLE) {
        func_0212a9e8();
        return;
    }
    *(u32 *)(data_02173428 + ADXT_MAIN_PHASE) = ADXT_MAIN_PREPARE;
    func_0212a9e8();
    if (*(void **)(data_02173428 + ADXT_MAIN_BEGIN_CALLBACK) != NULL) {
        ((void (*)(u32))*(void **)(data_02173428 + ADXT_MAIN_BEGIN_CALLBACK))(*(u32 *)(data_02173428 + ADXT_MAIN_BEGIN_ARGUMENT));
    }
    func_0212d4d0();
    *(u32 *)(data_02173428 + ADXT_MAIN_PHASE) = ADXT_MAIN_PLAYERS;
    {
        s32 playerIndex;
        for (playerIndex = 0; playerIndex < ADXT_MAIN_PLAYER_COUNT; playerIndex++) {
            if (data_02173ad4[playerIndex].field_0 == 1) {
                func_02129588(&data_02173ad4[playerIndex]);
            }
        }
    }
    *(u32 *)(data_02173428 + ADXT_MAIN_PHASE) = ADXT_MAIN_FINISH;
    if (*(void **)(data_02173428 + ADXT_MAIN_POST_PLAYERS_CALLBACK) != NULL) {
        ((void (*)(u32))*(void **)(data_02173428 + ADXT_MAIN_POST_PLAYERS_CALLBACK))(*(u32 *)(data_02173428 + ADXT_MAIN_POST_PLAYERS_ARGUMENT));
    }
    func_0212eb50();
    if (*(void **)(data_02173428 + ADXT_MAIN_OUTPUT_CALLBACK) != NULL) {
        ((void (*)(u32))*(void **)(data_02173428 + ADXT_MAIN_OUTPUT_CALLBACK))(*(u32 *)(data_02173428 + ADXT_MAIN_OUTPUT_ARGUMENT));
    }
    *(u32 *)(data_02173428 + ADXT_MAIN_PHASE) = ADXT_MAIN_IDLE;
    if (*(void **)(data_02173428 + ADXT_MAIN_COMPLETE_CALLBACK) != NULL) {
        ((void (*)(u32))*(void **)(data_02173428 + ADXT_MAIN_COMPLETE_CALLBACK))(*(u32 *)(data_02173428 + ADXT_MAIN_COMPLETE_ARGUMENT));
    }
}

extern void func_021286c0(Unk_02128030 *, s32);
extern s32 func_0212d63c(void *);
extern s32 _s32_div_f(s32, s32);
extern u8 data_0215698c[44];
/* Change ADX looping between the platform's entry and exit hooks. */
void func_0212869c(void *player, void *loopEnabled) {
    func_0212a9f4();
    ((void (*)(void *, void *))func_021286c0)(player, loopEnabled);
    func_0212a9f8();
}

/* Set ADXT looping and retain the completed loop-byte offset when looping is disabled. */
void func_021286c0(Unk_02128030 *playback, s32 loopEnabled) {
    s32 startBlock, streamPosition, endByte, loopBytes;
    if (playback == NULL) {
        func_0212bda8(data_0215698c);
        return;
    }
    s32 bufferedBytes;
    void *stream = playback->f14;
    if (stream == NULL) {
        bufferedBytes = 0;
    } else {
        void **vtable = *(void ***)stream;
        bufferedBytes = ((s32 (*)(void *, s32))vtable[9])(stream, 1);
    }
    if (playback->f2 != 4 && *(s8 *)((u8 *)playback + ADXT_LOOP_ENABLED) == 1 && loopEnabled == 0) {
        s32 decoderPosition = func_0212d540(playback->f4);
        s32 loopStart, loopEnd;
        streamPosition = bufferedBytes + decoderPosition;
        loopStart = func_0212d610(playback->f4);
        startBlock = (loopStart + 2047) / ADXT_STREAM_BLOCK_BYTES;
        loopEnd = func_0212d63c(playback->f4);
        endByte = ((loopEnd + 2047) / ADXT_STREAM_BLOCK_BYTES) * ADXT_STREAM_BLOCK_BYTES;
        loopBytes = endByte - startBlock * ADXT_STREAM_BLOCK_BYTES;
        if (loopBytes <= 0) {
            *(s32 *)((u8 *)playback + ADXT_LOOP_BYTE_OFFSET) = 0;
        } else {
            s32 completedLoops = _s32_div_f(streamPosition - startBlock * ADXT_STREAM_BLOCK_BYTES, loopBytes);
            *(s32 *)((u8 *)playback + ADXT_LOOP_BYTE_OFFSET) = loopBytes * completedLoops + startBlock * ADXT_STREAM_BLOCK_BYTES;
        }
    }
    *(s8 *)((u8 *)playback + ADXT_LOOP_ENABLED) = loopEnabled;
}

extern void func_021287c0(void *);
/* Change the ADX output's pause-block flag between platform entry and exit hooks. */
void func_0212879c(void *player, void *pauseBlocked) {
    func_0212a9f4();
    ((void (*)(void *, void *))func_021287c0)(player, pauseBlocked);
    func_0212a9f8();
}

void func_021287c0(void *arg0) {
    func_0212ebb0(*(void **)((u8 *)arg0 + 0xc));
}

extern void *func_021287f4(void *);
void *func_021287d0(void *player) {
    /* Query ADXT output pause state between the platform's entry and exit hooks. */
    void *pauseState;
    func_0212a9f4();
    pauseState = func_021287f4(player);
    func_0212a9f8();
    return pauseState;
}

void *func_021287f4(void *player) {
    /* Return the ADXT output's pause state, reporting a null player as an error. */
    if (player == NULL) {
        func_0212bda8(data_021569b8);
        return NULL;
    }
    return (void *)func_0212eba4(*(void **)((u8 *)player + ADXT_VOLUME_OUTPUT_HANDLE));
}

extern void func_02128878(u32, u32, u32);
/* Forward the player's left and right settings to this build's empty backend hook. */
void func_02128820(u32 player, u32 leftSetting, u32 rightSetting) {
    func_0212a9f4();
    func_02128878(player, leftSetting, rightSetting);
    func_0212a9f8();
}

extern void func_0212887c(u32, u32, u32);
/* Forward the player's setting output pointers to this build's empty backend hook. */
void func_0212884c(u32 player, u32 leftSettingOut, u32 rightSettingOut) {
    func_0212a9f4();
    func_0212887c(player, leftSettingOut, rightSettingOut);
    func_0212a9f8();
}

void func_02128878(u32 arg0, u32 arg1, u32 arg2) {
}

void func_0212887c(u32 arg0, u32 arg1, u32 arg2) {
}

extern void func_021288a4(u8 *, u8);
void func_02128880(void *playback, void *flag98) {
    /* Forward the playback flag at offset 0x98 through the paired library hooks. */
    func_0212a9f4();
    ((void (*)(void *, void *))func_021288a4)(playback, flag98);
    func_0212a9f8();
}

void func_021288a4(u8 *arg0, u8 arg1) {
    arg0[0x98] = arg1;
    if (*(void **)(arg0 + 4) != NULL) {
        func_0212d558(*(void **)(arg0 + 4));
    }
}

extern void func_0212d558(void *);
extern u8 data_021569b8[];
extern s32 func_0212eba4(void *);
extern s32 func_0212d600(void *);
extern s32 func_0212d610(void *);
extern s32 func_0212d62c(void *);
extern void func_0212d6ec(void *);
extern void func_0212d580(void *, s32);
extern void func_0212d578(void *, s32);
extern void func_0212d588(void *, s32);
extern void func_0212d550(void *, s32);
extern void func_0212d56c(void *, void *, void *);
void func_02128944(u8 *);
extern s32 func_0212d540(void *);
/* Configure decoding of the current region and install the loop-region completion callback. */
void func_021288c0(u8 *playback) {
    void *decoder = *(void **)(playback + ADXT_DECODER);
    s32 regionStart = func_0212d600(decoder);
    s32 loopStart = func_0212d610(decoder);
    s32 regionEnd = func_0212d62c(decoder);
    s32 regionRemaining;
    func_0212d6ec(decoder);
    func_0212d580(decoder, 0);
    regionRemaining = regionEnd - regionStart;
    *(s32 *)(playback + ADXT_REGION_REMAINING) = regionRemaining;
    func_0212d578(decoder, regionRemaining);
    func_0212d588(decoder, loopStart);
    func_0212d550(decoder, regionStart);
    func_0212d56c(decoder, (void *)func_02128944, playback);
}

extern u8 data_021569e8[];
extern void func_0212d6fc(void *);
void func_02128944(u8 *playback) {
    /* Consume the pending stream chunk and restart decoding at the configured loop region. */
    s32 chunk[2];
    void *decoder = *(void **)(playback + ADXT_DECODER);
    void **stream = *(void ***)(playback + ADXT_STREAM);
    s32 region_start = func_0212d600(decoder);
    s32 loop_start = func_0212d610(decoder);
    s32 region_end = func_0212d62c(decoder);

    if ((*(s8 *)(playback + ADXT_SOURCE_MODE) == 2 || *(s8 *)(playback + ADXT_SOURCE_MODE) == 3) && *(s8 *)(playback + ADXT_LOOP_ENABLED) == 0) {
        func_0212d578(*(void **)(playback + ADXT_DECODER), -1);
        return;
    }

    ((void (*)(void *, s32, s32, s32 *))(*(void **)((u8 *)*stream + ADXT_STREAM_GET_CHUNK_METHOD)))(stream, 1, *(s32 *)(playback + ADXT_TRAP_CHUNK_SIZE), chunk);
    if (chunk[1] < *(s32 *)(playback + ADXT_TRAP_CHUNK_SIZE)) {
        func_0212bda8(data_021569e8);
    }
    ((void (*)(void *, s32, s32 *))(*(void **)((u8 *)*stream + ADXT_STREAM_RETURN_CHUNK_METHOD)))(stream, 0, chunk);
    func_0212d580(decoder, 0);
    *(s32 *)(playback + ADXT_REGION_REMAINING) = region_end - region_start;
    func_0212d578(decoder, region_end - region_start);
    func_0212d588(decoder, loop_start);
    func_0212d550(decoder, region_start);
    if (*(s8 *)(playback + ADXT_SOURCE_MODE) == 2) {
        ((void (*)(void *))(*(void **)((u8 *)*stream + ADXT_STREAM_RESET_METHOD)))(stream);
        ((void (*)(void *, s32, s32, s32 *))(*(void **)((u8 *)*stream + ADXT_STREAM_GET_CHUNK_METHOD)))(stream, 1, loop_start, chunk);
        ((void (*)(void *, s32, s32 *))(*(void **)((u8 *)*stream + ADXT_STREAM_RETURN_CHUNK_METHOD)))(stream, 0, chunk);
    }
    func_0212d6fc(decoder);
    *(s32 *)(playback + ADXT_TRAP_COUNT) += 1;
}

/* Update the ADXT stream's loop boundary, disabling decoder looping when playback reaches its limit. */
void func_02128ab0(Unk_02128030 *playback) {
    void *decoder = playback->f4;
    void *stream = playback->f8;
    s32 loopStart;
    if (stream == NULL || decoder == NULL) {
        return;
    }
    loopStart = func_0212d610(decoder);
    if (playback->f2 == 4) {
        func_0212ddf0(playback->f8, (void *)0x7fffffff);
        return;
    }
    if (*(s8 *)((u8 *)playback + ADXT_LOOP_ENABLED) == 0) {
        if (func_0212d540(playback->f4) >= (s32)playback->fc0) {
            func_0212d578(playback->f4, -1);
        }
        func_0212ddf0(playback->f8, (void *)0x7fffffff);
        return;
    }
    func_0212dc14(stream, (void *)(loopStart / 2048));
}

/* Reapply saved output pan for the decoder's mono or stereo channels. */
void func_02128b3c(void *playback) {
    if (func_0212d5b0(*(void **)((u8 *)playback + ADXT_PAN_DECODER)) == ADX_OUTPUT_MONO_CHANNELS) {
        func_02128374((u32)playback, 0, *(s16 *)((u8 *)playback + ADXT_REQUESTED_PAN_0));
    } else {
        func_02128374((u32)playback, 0, *(s16 *)((u8 *)playback + ADXT_REQUESTED_PAN_0));
        func_02128374((u32)playback, 1, *(s16 *)((u8 *)playback + ADXT_REQUESTED_PAN_1));
    }
}

