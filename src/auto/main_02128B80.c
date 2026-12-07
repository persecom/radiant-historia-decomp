/* 32 functions from 0x02128B80 to 0x02129A6C (main), found by ds-decomp. */
#include "common.h"
#include "adx_decode.h"
#include "audio_synthesis.h"
extern u32 data_02173478[4];
extern u32 data_02173488;
extern u32 data_0217357c[3];
extern u32 data_0217358c[4];

extern void func_0212a9f4(void);
extern void func_021295a4(void *);
extern void func_0212a9f8(void);
extern void func_0212bda8(void *);
extern void func_021293c0();
extern void func_02128eb4();
extern void func_0212926c();
extern u32 data_02173ac0;
extern s32 func_0212eb2c(u32);
extern s32 func_0212eb38(u32);
extern s32 func_0212d5d0(u32);
extern s32 func_0212c7b0(u32);
extern void func_0212eb1c(u32, s32);
extern s32 func_02128314(void *);
extern void func_02129490();
extern void func_0212951c(void *);
extern void func_021294c8(void *);
extern void func_02013878(void *, s32, u32);
extern void func_0212b3f8(s32, s32, void *, void *);
extern void *memset(void *, int, unsigned long);
extern u32 data_0217348c[60];
extern u8 data_02156a54[];
extern void func_0212a9dc(void);
extern void func_0212a9e8(void);
extern s32 func_0212d590(u32);
extern s32 func_0212bcd0(void *, u32, s16 *);
extern void func_02128880(u8 *, s32);
extern s32 func_02139ab8(void *, u32, s16 *);
extern s32 func_0212b550(void *, u32, s16 *);
extern void func_02137f80(void *, s32, void *, void *);
extern s32 func_0212d548(u32);
extern void func_0212c808(u32);
extern void func_0212c7f0(u32);
extern void func_0212d21c(u32);
extern void func_0212c7cc(u32, s32);
extern s32 func_0212d5e0(u32);
extern void func_0212d578(u32, s32);
extern void func_0212d588(u32, s32);
extern void func_0212d580(u32, s32);
void func_02128b80(u8 *stream) {
    /* Find the next stream marker across two buffers, return unused bytes, and restart the decoder. */
    u32 firstBuffer[2];
    u32 firstRemainder[2];
    u32 secondBuffer[2];
    u32 secondRemainder[2];
    s16 firstMarkerOffset;
    s16 secondMarkerOffset;
    s32 secondSkipLength;
    s32 firstSkipLength;
    u32 decoder;
    u8 *source;
    s32 firstSearchResult;
    s32 firstConsumed;
    s32 secondConsumed;
    s32 secondSearchResult;

    decoder = *(u32 *)(stream + STREAM_RESYNC_DECODER);
    source = *(u8 **)(stream + STREAM_RESYNC_SOURCE);
    secondConsumed = 0;
    if (*(s8 *)(stream + STREAM_RESYNC_ENABLED) == 0) {
        return;
    }

    secondMarkerOffset = 0;
    firstMarkerOffset = 0;
    func_0212a9dc();
    (*(void (**)(void *, s32, s32, void *))(*(u8 **)source + 0x18))(source, 1, 0x7fffffff, firstBuffer);
    (*(void (**)(void *, s32, s32, void *))(*(u8 **)source + 0x18))(source, 1, 0x7fffffff, secondBuffer);

    firstConsumed = 0;
    if (func_0212d590(decoder) == 0) {
        if (func_0212bcd0((void *)firstBuffer[0], firstBuffer[1], &firstMarkerOffset) != 0) {
            func_02128880(stream, 0);
            (*(void (**)(void *, s32, void *))(*(u8 **)source + 0x1c))(source, 1, secondBuffer);
            (*(void (**)(void *, s32, void *))(*(u8 **)source + 0x1c))(source, 1, firstBuffer);
            func_0212a9e8();
            return;
        }
    }

    firstConsumed += firstMarkerOffset;
    if (func_0212d590(decoder) == 1) {
        firstSearchResult = func_02139ab8((u8 *)firstBuffer[0] + firstConsumed, firstBuffer[1] - firstConsumed, &firstMarkerOffset);
        if (firstSearchResult != 0) {
            secondSearchResult = func_02139ab8((void *)secondBuffer[0], secondBuffer[1], &secondMarkerOffset);
        } else {
            secondSearchResult = -1;
        }
    } else {
        firstSearchResult = func_0212b550((u8 *)firstBuffer[0] + firstConsumed, firstBuffer[1] - firstConsumed, &firstMarkerOffset);
        if (firstSearchResult != 0) {
            secondSearchResult = func_0212b550((void *)secondBuffer[0], secondBuffer[1], &secondMarkerOffset);
        } else {
            secondSearchResult = -1;
        }
    }

    firstSkipLength = firstMarkerOffset;
    secondSkipLength = secondMarkerOffset;
    if (firstSearchResult != 0 && secondSearchResult != 0) {
        (*(void (**)(void *, s32, void *))(*(u8 **)source + 0x1c))(source, 1, secondBuffer);
        (*(void (**)(void *, s32, void *))(*(u8 **)source + 0x1c))(source, 1, firstBuffer);
        func_02128880(stream, 0);
        func_0212a9e8();
        return;
    }

    if (firstSearchResult == 0) {
        (*(void (**)(void *, s32, void *))(*(u8 **)source + 0x1c))(source, 1, secondBuffer);
        firstConsumed += firstSkipLength;
        func_02137f80(firstBuffer, firstConsumed, firstBuffer, firstRemainder);
        (*(void (**)(void *, s32, void *))(*(u8 **)source + 0x20))(source, 0, firstBuffer);
        (*(void (**)(void *, s32, void *))(*(u8 **)source + 0x1c))(source, 1, firstRemainder);
    } else {
        (*(void (**)(void *, s32, void *))(*(u8 **)source + 0x20))(source, 0, firstBuffer);
        secondConsumed += secondSkipLength;
        func_02137f80(secondBuffer, secondConsumed, secondBuffer, secondRemainder);
        (*(void (**)(void *, s32, void *))(*(u8 **)source + 0x20))(source, 0, secondBuffer);
        (*(void (**)(void *, s32, void *))(*(u8 **)source + 0x1c))(source, 1, secondRemainder);
    }

    func_0212a9e8();
    *(s32 *)(stream + STREAM_RESYNC_CONSUMED) += func_0212d548(decoder);
    func_0212c808(decoder);
    func_0212c7f0(decoder);
    func_0212d21c(decoder);
    if (func_0212c7b0(decoder) != 2) {
        func_02128880(stream, 0);
        return;
    }
    func_0212c7cc(decoder, *(s32 *)(stream + STREAM_RESYNC_PLAYBACK_VALUE));
    func_0212d578(decoder, func_0212d5e0(decoder));
    func_0212d588(decoder, 0);
    func_0212d580(decoder, 0);
}

extern u8 data_02156a14[];
extern s32 func_0212dbe8(void *);
extern void func_021280f0(void *, u32, u32, u32, u32);
extern s32 func_0212d5b0(u32);
extern void func_0212bf38(s32, s32, void *, s32);
extern void func_0212be08(void *, void *);
extern void func_0212824c(void *);
extern s32 func_0212d5a0(u32);
extern s32 func_0212d5f0(u32);
extern s32 func_0212d63c(u32);
extern void func_0212ddf0(void *, s32);
extern void func_0212ddb8(void *, void *, void *);
extern void func_02128ab0();
extern void func_0212d62c(u32);
extern s32 func_0212d600(u32);
extern void func_021288c0();
extern void func_0212d56c(u32, void *, void *);
extern s32 func_0212d5c0(u32);
extern void func_0212eb8c(void *, s32);
extern void func_0212eb68(void *, s32);
extern void func_0212eb5c(void *, s32);
extern void func_0212ebbc(void *, s32);
extern void func_021284bc(void *, s32);
extern void func_0212884c(void *, s32 *, s32 *);
extern void func_02128820(void *, s32, s32);
extern void func_02128b3c(void *);
extern void func_0212e5c0(void *, s32);
extern s32 func_0212d6e4(u32);
extern void func_0212ebc0(void *, s32);
extern void func_0212eb10(void *, s32);
/* Configure stream buffers and playback output once the audio decoder is ready. */
void func_02128eb4(u8 *player) {
    u8 channelError[0x20];
    s32 leftSetting;
    s32 rightSetting;
    u32 decoder;
    s32 status;

    decoder = *(u32 *)(player + AUDIO_PLAYER_DECODER);
    leftSetting = 0;
    rightSetting = 0;

    if (*(u8 *)(player + AUDIO_PLAYER_MODE) <= 1 && *(s8 *)(player + 0xa8) == 1) {
        if (func_0212dbe8(*(void **)(player + AUDIO_PLAYER_READER)) == 2) {
            return;
        }
        if (*(void **)(player + 0x10) != NULL) {
            (*(void (**)(void *))(**(u8 ***)(player + 0x10) + 0x14))(*(void **)(player + 0x10));
        }
        func_021280f0(player, *(u32 *)(player + 0xb0), *(u32 *)(player + 0xb4), *(u32 *)(player + 0xb8), *(u32 *)(player + 0xbc));
        *(u8 *)(player + 0xa8) = 0;
    }

    status = func_0212c7b0(decoder);
    if (status == 2) {
        s32 loopEnabled;
        s32 sizeOrAlignment;
        s32 sampleCount;
        s32 channelCount;
        s32 sampleRate;
        void (*onPrepared)(void *, s32, s32, s32);

        sizeOrAlignment = func_0212d5b0(decoder);
        if (sizeOrAlignment > *(s8 *)(player + AUDIO_PLAYER_MAX_CHANNELS)) {
            func_0212bf38(sizeOrAlignment, *(s8 *)(player + AUDIO_PLAYER_MAX_CHANNELS), channelError, 0x10);
            func_0212be08(data_02156a14, channelError);
            func_0212824c(player);
            return;
        }

        sizeOrAlignment = func_0212d5a0(decoder);
        loopEnabled = func_0212d5f0(decoder);
        if (func_0212d590(decoder) == 10) {
            *(s32 *)(player + AUDIO_PLAYER_CHUNK_SAMPLES) = sizeOrAlignment / *(s32 *)(player + 0x38);
            sizeOrAlignment = func_0212d5d0(decoder);
        } else {
            if (loopEnabled > 0) {
                *(s32 *)(player + AUDIO_PLAYER_CHUNK_SAMPLES) = (sizeOrAlignment / *(s32 *)(player + 0x38)) * 3;
            } else {
                *(s32 *)(player + AUDIO_PLAYER_CHUNK_SAMPLES) = ((sizeOrAlignment / *(s32 *)(player + 0x38)) * 3) / 2;
            }
            sizeOrAlignment = func_0212d5d0(decoder) * 2;
        }
        *(s32 *)(player + AUDIO_PLAYER_CHUNK_SAMPLES) = ((*(s32 *)(player + AUDIO_PLAYER_CHUNK_SAMPLES) + sizeOrAlignment) / sizeOrAlignment) * sizeOrAlignment;
        func_0212c7cc(decoder, *(s32 *)(player + AUDIO_PLAYER_CHUNK_SAMPLES));

        if (loopEnabled > 0) {
            if (*(s8 *)(player + AUDIO_PLAYER_MODE) == 2) {
                *(s32 *)(player + 0x50) = 0;
            } else {
                s32 dataOffset = func_0212d63c(decoder);
                *(s32 *)(player + 0x50) = (0x800 - (dataOffset % 0x800)) % 0x800;
                *(s32 *)(player + 0x8c) = (dataOffset + 0x7ff) / 0x800;
                func_0212ddf0(*(void **)(player + AUDIO_PLAYER_READER), *(s32 *)(player + 0x8c));
                func_0212ddb8(*(void **)(player + AUDIO_PLAYER_READER), (void *)func_02128ab0, player);
            }
            func_0212d62c(decoder);
            *(s32 *)(player + 0x90) = func_0212d600(decoder);
            func_0212d578(decoder, *(s32 *)(player + 0x90));
            func_0212d588(decoder, 0);
            func_0212d580(decoder, 0);
            func_0212d56c(decoder, (void *)func_021288c0, player);
        } else {
            if (*(void **)(player + AUDIO_PLAYER_READER) != NULL) {
                func_0212ddf0(*(void **)(player + AUDIO_PLAYER_READER), 0x7fffffff);
            }
            func_0212d578(decoder, func_0212d5e0(decoder));
            func_0212d588(decoder, 0);
            func_0212d580(decoder, 0);
            func_0212d56c(decoder, (void *)func_02128b80, player);
        }

        sampleRate = func_0212d5a0(decoder);
        channelCount = func_0212d5b0(decoder);
        sampleCount = func_0212d5e0(decoder);
        func_0212eb8c(*(void **)(player + AUDIO_PLAYER_OUTPUT), func_0212d5c0(decoder));
        func_0212eb68(*(void **)(player + AUDIO_PLAYER_OUTPUT), sampleRate);
        func_0212eb5c(*(void **)(player + AUDIO_PLAYER_OUTPUT), channelCount);
        func_0212ebbc(*(void **)(player + AUDIO_PLAYER_OUTPUT), sampleCount);
        func_021284bc(player, *(s16 *)(player + 0x40));
        func_0212884c(player, &leftSetting, &rightSetting);
        if (leftSetting != 0 || rightSetting != 0) {
            func_02128820(player, leftSetting, rightSetting);
        }
        func_02128b3c(player);
        if (*(void **)(player + 0x74) != NULL) {
            func_0212e5c0(*(void **)(player + 0x74), sampleRate);
        }
        if (func_0212d590(decoder) == 2) {
            func_0212ebc0(*(void **)(player + AUDIO_PLAYER_OUTPUT), func_0212d6e4(decoder));
        }
        func_0212eb10(*(void **)(player + AUDIO_PLAYER_OUTPUT), 1);
        onPrepared = (void (*)(void *, s32, s32, s32))data_02173478[2];
        if (onPrepared != NULL) {
            onPrepared(player, sampleRate, channelCount, sampleCount);
        }
        *(u8 *)(player + AUDIO_PLAYER_STATE) = 2;
    } else if (status == 4) {
        *(u8 *)(player + AUDIO_PLAYER_STATE) = 6;
    }
}

/* Start buffered audio playback and queue silence once the decoder finishes. */
void func_0212926c(player)
    u8 *player;
{
    u32 output;
    s32 bufferedSamples;
    s32 remainingSamples;
    u32 decoder;
    s32 startupSamples;
    output = *(u32 *)(player + AUDIO_PLAYER_OUTPUT);
    decoder = *(u32 *)(player + AUDIO_PLAYER_DECODER);
    bufferedSamples = func_0212eb2c(output);
    remainingSamples = func_0212eb38(output);
    startupSamples = *(s32 *)(player + AUDIO_PLAYER_CHUNK_SAMPLES);
    if (startupSamples >= AUDIO_PLAYER_STARTUP_SAMPLE_LIMIT) {
        startupSamples = AUDIO_PLAYER_STARTUP_SAMPLE_LIMIT;
    }
    if (bufferedSamples >= startupSamples || remainingSamples <= func_0212d5d0(decoder) || func_0212c7b0(*(u32 *)(player + AUDIO_PLAYER_DECODER)) == AUDIO_DECODER_FINISHED) {
        if (*(s8 *)(player + 0x70) == 0) {
            if (*(s8 *)(player + 0x72) == 0) {
                func_0212eb1c(output, 1);
                *(u32 *)(player + 0x9c) = 0;
                *(u32 *)(player + 0xa0) = data_02173ac0;
            }
            player[AUDIO_PLAYER_STATE] = AUDIO_PLAYER_PLAYING;
        }
        player[0x71] = 1;
    }
    if (func_0212c7b0(*(u32 *)(player + AUDIO_PLAYER_DECODER)) != AUDIO_DECODER_FINISHED) {
        return;
    }
    {
        s32 channelCount = func_02128314(player);
        s32 channel;
        s32 silenceBytes = (*(s32 *)(player + AUDIO_PLAYER_CHUNK_SAMPLES) * channelCount) << 1;
        u32 chunk[2];
        for (channel = 0; channel < channelCount; channel++) {
            void *buffer = *(void **)(player + AUDIO_PLAYER_CHANNEL_BUFFERS + channel * 4);
            (*(void (**)(void *, s32, s32, u32 *))(*(u8 **)buffer + 0x18))(buffer, 0, silenceBytes, chunk);
            func_02013878((void *)chunk[0], 0, chunk[1]);
            (*(void (**)(void *, s32, u32 *))(*(u8 **)buffer + 0x20))(buffer, 1, chunk);
        }
    }
}

void func_021293c0(player)
u8 *player;
{
    /* Finish decoding at the byte limit and advance once every channel buffer has drained. */
    s32 channel, channelCount;
    if (*(s8 *)(player + 0x6c) == 0 && *(s32 *)(player + AUDIO_PLAYER_DECODE_BYTE_LIMIT) != 0 && func_0212d540(*(u32 *)(player + AUDIO_PLAYER_DECODER)) >= *(s32 *)(player + AUDIO_PLAYER_DECODE_BYTE_LIMIT))
        func_0212d578(*(u32 *)(player + AUDIO_PLAYER_DECODER), -1);
    if (func_0212c7b0(*(u32 *)(player + AUDIO_PLAYER_DECODER)) != AUDIO_DECODER_FINISHED) return;
    channelCount = func_0212d5b0(*(u32 *)(player + AUDIO_PLAYER_DECODER));
    data_02173478[3] = channelCount;
    func_0212eb98(*(u32 *)(player + AUDIO_PLAYER_OUTPUT));
    for (channel = 0; channel < channelCount; channel++) {
        void *buffer = *(void **)(player + AUDIO_PLAYER_CHANNEL_BUFFERS + channel * 4);
        data_02173478[0] = (*(s32 (**)(void *, s32))(*(u8 **)buffer + 0x24))(buffer, 1);
        if ((s32)data_02173478[0] >= AUDIO_PLAYER_DRAIN_THRESHOLD) break;
    }
    if (channel == channelCount) {
        func_0212eb10(*(u32 *)(player + AUDIO_PLAYER_OUTPUT), 0);
        player[AUDIO_PLAYER_STATE] = AUDIO_PLAYER_DRAINING;
    }
}

/* Record output progress and finish the player when its output leaves the active state. */
void func_02129490(player)
    u8 *player;
{
    data_02173478[1] = func_0212eb2c(*(u32 *)(player + AUDIO_PLAYER_OUTPUT));
    if (func_0212eb44(*(u32 *)(player + AUDIO_PLAYER_OUTPUT)) != 2) {
        player[AUDIO_PLAYER_STATE] = AUDIO_PLAYER_FINISHED;
    }
}

void func_021294c4(void) {
}

void func_021294c8(void *playerHandle) {
    /* Put the stream player into its error state when either input reports failure. */
    u8 *player = playerHandle;
    u32 reader = *(u32 *)(player + AUDIO_PLAYER_READER);
    if (reader != 0) {
        if (func_0212dbe8(reader) == AUDIO_READER_ERROR) {
            *(s16 *)(player + AUDIO_PLAYER_ERROR_CODE) = -1;
            player[AUDIO_PLAYER_STATE] = AUDIO_PLAYER_ERROR;
        }
    }
    {
        u32 secondaryInput = *(u32 *)(player + 0x94);
        if (secondaryInput != 0) {
            if (func_0212e5f0(secondaryInput) == 3) {
                *(s16 *)(player + AUDIO_PLAYER_ERROR_CODE) = -1;
                player[AUDIO_PLAYER_STATE] = AUDIO_PLAYER_ERROR;
            }
        }
    }
}

/* Service the decoder's input callback when the active player's mode and reader state allow it. */
void func_0212951c(void *playerHandle) {
    u8 *player = playerHandle;
    if (*(u32 *)(player + AUDIO_PLAYER_READER) == 0) return;
    if (func_021282cc(player) == 0) return;
    switch (*(s8 *)(player + AUDIO_PLAYER_MODE)) {
    case 0:
    case 1:
        if (func_0212dbe8(*(u32 *)(player + AUDIO_PLAYER_READER)) == 3) {
            func_0212c7e0(*(u32 *)(player + AUDIO_PLAYER_DECODER));
        }
        break;
    case 2:
        func_0212c7e0(*(u32 *)(player + AUDIO_PLAYER_DECODER));
        break;
    case 3:
    case 4:
        break;
    }
}

void func_02129588(void *arg0) {
    func_0212a9f4();
    func_021295a4(arg0);
    func_0212a9f8();
}

/* Execute the ADXT player's current state, then service input and detect stream errors. */
void func_021295a4(void *playerHandle) {
    u8 *player = playerHandle;
    if (player == NULL) {
        func_0212bda8(data_02156a54);
        return;
    } else {
        s8 state = *(s8 *)(player + AUDIO_PLAYER_STATE);
        if (state == AUDIO_PLAYER_PLAYING) {
            func_021293c0();
        } else if (state == AUDIO_PLAYER_PREPARING) {
            func_02128eb4(player);
        } else if (state == AUDIO_PLAYER_BUFFERING) {
            func_0212926c();
        } else if (state == AUDIO_PLAYER_DRAINING) {
            func_02129490();
        } else if (state == AUDIO_PLAYER_FINISHED) {
            func_021294c4();
        }
        func_0212951c(player);
        func_021294c8(player);
    }
}

void func_02129624(void) {
    /* Reset all four encrypted ADX decode jobs, releasing every pool slot. */
    __clear(data_0217348c, ADX_JOB_POOL_BYTES);
}

/* Reserve an ADX decode job and initialize its predictor coefficients and sample history. */
u8 *func_0212965c(void) {
    s32 slot;
    for (slot = 0; slot < 4; slot++) {
        if (*(u32 *)((u8 *)data_0217348c + slot * 0x3c) == 0) {
            break;
        }
    }
    if (slot == 4) {
        return 0;
    }
    {
        u8 *job = (u8 *)data_0217348c + slot * 0x3c;
        func_02013878(job, 0, 0x3c);
        *(u32 *)((u8 *)data_0217348c + slot * 0x3c) = 1;
        *(u32 *)(job + 4) = slot;
        *(u32 *)(job + 8) = 0;
        *(u32 *)(job + ADX_JOB_STATE) = 0;
        func_0212b3f8(0x1f4, 0xac44, job + ADX_JOB_COEF1, job + ADX_JOB_COEF2);
        *(u8 *)(job + ADX_JOB_HISTORY_LEFT) = 0;
        *(u8 *)(job + ADX_JOB_HISTORY_LEFT + 1) = 0;
        *(u8 *)(job + ADX_JOB_HISTORY_LEFT + 2) = 0;
        *(u8 *)(job + ADX_JOB_HISTORY_LEFT + 3) = 0;
        *(u8 *)(job + ADX_JOB_HISTORY_RIGHT) = 0;
        *(u8 *)(job + ADX_JOB_HISTORY_RIGHT + 1) = 0;
        *(u8 *)(job + ADX_JOB_HISTORY_RIGHT + 2) = 0;
        *(u8 *)(job + ADX_JOB_HISTORY_RIGHT + 3) = 0;
        return job;
    }
}

void func_02129708(u8 *arg0, s32 arg1, s32 arg2) {
    func_0212b3f8(arg2, arg1, arg0 + 0x30, arg0 + 0x32);
}

/* Restore the two predictor-history samples for each channel of an ADX job. */
void func_02129724(u8 *job, s16 *recentSamples, s16 *olderSamples) {
    *(s16 *)(job + ADX_JOB_HISTORY_LEFT) = recentSamples[0];
    *(s16 *)(job + ADX_JOB_HISTORY_LEFT + ADX_HISTORY_OLDER_SAMPLE_OFFSET) = olderSamples[0];
    *(s16 *)(job + ADX_JOB_HISTORY_RIGHT) = recentSamples[1];
    *(s16 *)(job + ADX_JOB_HISTORY_RIGHT + ADX_HISTORY_OLDER_SAMPLE_OFFSET) = olderSamples[1];
}

/* Save the two predictor-history samples for each channel of an ADX job. */
void func_02129748(u8 *job, s16 *recentSamples, s16 *olderSamples) {
    recentSamples[0] = *(s16 *)(job + ADX_JOB_HISTORY_LEFT);
    olderSamples[0] = *(s16 *)(job + ADX_JOB_HISTORY_LEFT + ADX_HISTORY_OLDER_SAMPLE_OFFSET);
    recentSamples[1] = *(s16 *)(job + ADX_JOB_HISTORY_RIGHT);
    olderSamples[1] = *(s16 *)(job + ADX_JOB_HISTORY_RIGHT + ADX_HISTORY_OLDER_SAMPLE_OFFSET);
}

void func_0212976c(u8 *arg0, u16 arg1, u16 arg2, u16 arg3) {
    *(u16 *)(arg0 + 0x34) = arg1;
    *(u16 *)(arg0 + 0x36) = arg2;
    *(u16 *)(arg0 + 0x38) = arg3;
}

void func_0212977c(u8 *arg0, s16 *arg1, s16 *arg2, s16 *arg3) {
    *arg1 = *(s16 *)(arg0 + 0x34);
    *arg2 = *(s16 *)(arg0 + 0x36);
    *arg3 = *(s16 *)(arg0 + 0x38);
}

/* Clear an ADX decode job when a record was supplied. */
void func_02129798(u8 *job) {
    if (job == NULL) {
        return;
    }
    *(u32 *)job = 0;
    func_02013878(job, 0, ADX_JOB_BYTES);
}

u32 func_021297b8(void *arg0) {
    return *(u32 *)((u8 *)arg0 + 0xc);
}

/* Set mono input and output buffers only while the decode job is idle. */
s32 func_021297c0(u8 *job, s32 inputAddress, s32 blockCount, s32 outputAddress, s32 unusedRightOutput) {
    if (*(s32 *)(job + ADX_JOB_STATE) != 0) {
        return 0;
    }
    *(s32 *)(job + ADX_JOB_CHANNELS) = 1;
    *(s32 *)(job + ADX_JOB_INPUT) = inputAddress;
    *(s32 *)(job + ADX_JOB_BLOCK_COUNT) = blockCount;
    *(s32 *)(job + ADX_JOB_OUTPUT_LEFT) = outputAddress;
    *(s32 *)(job + ADX_JOB_OUTPUT_RIGHT) = unusedRightOutput;
    return 1;
}

/* Set stereo input and output buffers only while the decode job is idle. */
s32 func_021297f8(u8 *job, s32 inputAddress, s32 blockCount, s32 leftOutputAddress, s32 rightOutputAddress) {
    if (*(s32 *)(job + ADX_JOB_STATE) != 0) {
        return 0;
    }
    *(s32 *)(job + ADX_JOB_CHANNELS) = 2;
    *(s32 *)(job + ADX_JOB_INPUT) = inputAddress;
    *(s32 *)(job + ADX_JOB_BLOCK_COUNT) = blockCount;
    *(s32 *)(job + ADX_JOB_OUTPUT_LEFT) = leftOutputAddress;
    *(s32 *)(job + ADX_JOB_OUTPUT_RIGHT) = rightOutputAddress;
    return 1;
}

void func_02129830(u8 *arg0) {
    if (*(s32 *)(arg0 + 0xc) == 0) {
        *(s32 *)(arg0 + 0x10) = 0;
        *(s32 *)(arg0 + 0xc) = 1;
    }
}

void func_0212984c(u8 *job) {
    /* Return the decode job to idle and clear both channels' predictor history. */
    *(s32 *)(job + ADX_JOB_STATE) = ADX_JOB_IDLE;
    *(u8 *)(job + ADX_JOB_HISTORY_LEFT) = 0;
    *(u8 *)(job + ADX_JOB_HISTORY_LEFT + 1) = 0;
    *(u8 *)(job + ADX_JOB_HISTORY_LEFT + 2) = 0;
    *(u8 *)(job + ADX_JOB_HISTORY_LEFT + 3) = 0;
    *(u8 *)(job + ADX_JOB_HISTORY_RIGHT) = 0;
    *(u8 *)(job + ADX_JOB_HISTORY_RIGHT + 1) = 0;
    *(u8 *)(job + ADX_JOB_HISTORY_RIGHT + 2) = 0;
    *(u8 *)(job + ADX_JOB_HISTORY_RIGHT + 3) = 0;
}

void func_02129878(u8 *arg0) {
    if (*(s32 *)(arg0 + 0xc) == 3) {
        *(s32 *)(arg0 + 0xc) = 0;
    }
}

void *func_0212988c(void *arg0) {
    return *(void **)((u8 *)arg0 + 0x10);
}

void func_02129894(void) {
    data_02173488 = 1;
}

/* Run a queued encrypted ADX decode job and retain its decoded block count. */
void func_021298a8(u8 *job) {
    s32 decodedBlocks;
    if (*(s32 *)(job + ADX_JOB_STATE) == ADX_JOB_QUEUED)
        *(s32 *)(job + ADX_JOB_STATE) = ADX_JOB_RUNNING;
    if (*(s32 *)(job + ADX_JOB_STATE) != ADX_JOB_RUNNING) return;
    if (*(s32 *)(job + ADX_JOB_CHANNELS) == 1) {
        *(s32 *)(job + ADX_JOB_BLOCKS_DECODED) = func_0212a9fc(*(u32 *)(job + ADX_JOB_INPUT), *(u32 *)(job + ADX_JOB_BLOCK_COUNT), *(u32 *)(job + ADX_JOB_OUTPUT_LEFT), job + ADX_JOB_HISTORY_LEFT, *(s16 *)(job + ADX_JOB_COEF1), *(s16 *)(job + ADX_JOB_COEF2), job + ADX_JOB_KEY, *(s16 *)(job + ADX_JOB_KEY_MULTIPLIER), *(s16 *)(job + ADX_JOB_KEY_INCREMENT));
    } else {
        decodedBlocks = func_0212b354(*(u32 *)(job + ADX_JOB_INPUT), *(u32 *)(job + ADX_JOB_BLOCK_COUNT), *(u32 *)(job + ADX_JOB_OUTPUT_LEFT), job + ADX_JOB_HISTORY_LEFT, *(u32 *)(job + ADX_JOB_OUTPUT_RIGHT), job + ADX_JOB_HISTORY_RIGHT, *(s16 *)(job + ADX_JOB_COEF1), *(s16 *)(job + ADX_JOB_COEF2), job + ADX_JOB_KEY, *(s16 *)(job + ADX_JOB_KEY_MULTIPLIER), *(s16 *)(job + ADX_JOB_KEY_INCREMENT));
        *(s32 *)(job + ADX_JOB_BLOCKS_DECODED) = decodedBlocks;
        if (decodedBlocks % 2 == 1) func_02129894();
    }
    *(s32 *)(job + ADX_JOB_STATE) = ADX_JOB_COMPLETE;
}

/* Forward the decoder setting only while this playback state owns an AHX decoder. */
void func_0212999c(u8 *playbackState, s32 decoderSetting) {
    if (*(u32 *)(playbackState + ADXB_AHX_DECODER) != 0) {
        ((void (*)(u32, s32))data_0217357c[AHX_DECODER_SETTING_CALLBACK]) (*(u32 *)(playbackState + ADXB_AHX_DECODER), decoderSetting);
    }
}

void func_021299c0(u8 *playbackState, s32 decoderSetting) {
    /* Forward the decoder setting and cache its positive 1/96 service quantum. */
    s32 serviceQuantum;
    if (*(s32 *)(playbackState + 0xb8) != 0) {
        ((void (*)(s32, s32))data_0217357c[1])(*(s32 *)(playbackState + 0xb8), decoderSetting);
    }
    serviceQuantum = decoderSetting / 0x60;
    *(s32 *)(playbackState + 0xc0) = serviceQuantum;
    *(s32 *)(playbackState + 0xbc) = decoderSetting;
    if (serviceQuantum <= 0) *(s32 *)(playbackState + 0xc0) = 1;
}

void func_02129a14(u8 *arg0) {
    ((void (*)(u8 *))data_0217357c[3])(arg0);
}

/* Signal the playback pump through its registered callback when it exists. */
void func_02129a2c(u8 *playbackState) {
    s32 pump = *(s32 *)(playbackState + AHX_PLAYBACK_PUMP);
    if (pump != 0) {
        ((void (*)(s32))data_0217357c[AHX_PUMP_SIGNAL_CALLBACK])(pump);
    }
}

s32 func_02129a50(void) {
    data_0217358c[3]++;
    return 0;
}

