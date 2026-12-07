/* 43 functions from 0x021143C0 to 0x02115380 (main), found by ds-decomp. */
#include "common.h"
#include "thread_scheduler.h"
extern s32 func_0200bb10(u8 *, u32, u32);
extern s32 func_0200bb3c(u8 *, void *, s32);
extern void func_021152d0(u32,u32,u8 *);
extern void func_021152dc(s32,s32,u8 *);
extern void func_021152e8(s32,s32,u8 *);
extern void *func_0211543c(s32,u32,void *,void *,u32);

extern u32 data_0216cad0[4];
extern u8 data_0216c8f4[];
extern u8 data_0216c8f8[];
extern s32 func_0200a108(s32);
extern void func_0200968c(u32, u32, s32);
extern void func_020096b4(u32, s32);
extern void func_02115380(void *);
extern void func_02117210(void *);
extern void func_020095a8(void *, s32, u32, s32);
extern void func_0200f0e4(void *);
extern void func_0200f0fc(void *);
extern s32 func_02009d2c(void);
extern void func_02009b24(s32);
extern void func_02009cc0(s32);
extern void func_0211488c(void *);
extern void func_02113a60(s32);
extern u8 data_0216c8a8[];
extern u32 data_0216c8b4[];
extern u32 func_0201fd28(u32, u32);
extern u8 data_0216c9bc[];
typedef struct {
    s32 unk_00;
    u32 unk_04;
    u32 unk_08;
    void *unk_0c;
    void *unk_10;
    u32 unk_14;
    u32 unk_18;
    s32 unk_1c;
    u32 unk_20;
    void *unk_24;
    s32 unk_28;
    s32 unk_2c;
} UnkStruct_0216c9bc;
extern void func_02008e24(s32, void *, u32);
extern void func_02006dc4(void *, u32);
typedef SoundArchiveFileId UnkPair8;
extern s32 func_0200b8fc(void *, void *);
extern void func_0200b888(void *);
extern s32 func_0200b9c8(void *, UnkPair8);
extern s32 func_0200ba20(void *, void *, s32, s32);
extern s32 func_02114db8(void *, s32, s32);
static inline void *GetOffset_02114f80(void *base, u32 off) {
    return off == 0 ? NULL : (u8 *)base + off;
}
typedef struct {
    u8 unk_00[0x28];
    u32 unk_28;
    u32 unk_2c;
    u32 unk_30;
    s32 unk_34;
    void (*unk_38)(s32, s32, u32 *, u32, u32, u32);
    u32 unk_3c;
    s32 unk_40;
    s32 unk_44;
    u8 unk_48[0x8];
    s32 unk_50;
    u8 unk_54[16];
} UnkStruct_02114728;
extern void func_021139d0(void *);
extern void func_02009580(void *, s32, u32, s32);
extern void func_0200f0a4(void *);
extern void func_0200f0c4(void *);
extern void func_02114818(void *);
extern void func_021148cc(u8 *, s32);
extern u8 data_0216bfd8[12];
extern u32 data_0216c8a4;
extern u8 data_0216c8a8[12];
extern void func_021167ac(u32, s32);
extern void linked_list_remove(u32, u8 *);
extern void func_021141a8(void *, u8 *);
extern void func_021141f8(u8 *);
extern void func_0211497c(u8 *);
extern void func_021149c8(u8 *);
extern s32 func_0211398c(u32);
extern u8 data_0216c9bc[84];
extern u32 func_02008128(void);
extern void func_0200813c(u32);
extern void func_02114b44(void);
extern void *data_0216c974;
extern u8 data_0216c97c[];
extern u8 data_0216ca10[];
extern void func_020069a4(void *, void *, s32);
extern void func_020064d4(void *);
extern s32 func_02116748(s32 *);
extern void func_0211677c(s32 *);
extern s32 func_02116794(s32 *);

typedef struct {
    u8 unk_00[8];
    u32 unk_08;
    u32 unk_0c;
    u8 unk_10[8];
    u32 unk_18;
    u32 unk_1c;
    u8 unk_20[0xc];
    u32 unk_2c;
    u8 unk_30[0x1c];
    u32 unk_4c;
    u32 unk_50;
} Unk_02114420;
void func_021143c0(u8 *soundInstance, u8 priority) {
    /* Change priority and reinsert the sound into its sorted owner and active lists. */
    u32 ownerList = *(u32 *)(soundInstance + ACTIVE_SOUND_OWNER_LIST);
    if (ownerList != 0) {
        linked_list_remove(ownerList, soundInstance);
        *(u32 *)(soundInstance + ACTIVE_SOUND_OWNER_LIST) = 0;
    }
    linked_list_remove((u32)data_0216bfd8, soundInstance);
    soundInstance[ACTIVE_SOUND_PRIORITY] = priority;
    if (ownerList != 0) {
        func_021141a8((void *)ownerList, soundInstance);
    }
    func_021141f8(soundInstance);
}

/* Initialize PCM stream callbacks and clear its channel allocation and playback state. */
void func_02114420(u8 *stream) {
    if (data_0216c8a4 == 0) {
        func_021167ac((u32)data_0216c8a8, 0);
        data_0216c8a4 = 1;
    }
    *(u32 *)(stream + SOUND_PCM_STREAM_STOP_CALLBACK) = (u32)func_0211497c;
    *(u32 *)(stream + SOUND_PCM_STREAM_STOP_CONTEXT) = (u32)stream;
    *(u32 *)(stream + SOUND_PCM_STREAM_RESTART_CALLBACK) = (u32)func_021149c8;
    *(u32 *)(stream + SOUND_PCM_STREAM_RESTART_CONTEXT) = (u32)stream;
    *(u32 *)(stream + SOUND_STREAM_CHANNEL_MASK) = 0;
    *(u32 *)(stream + SOUND_STREAM_CHANNEL_COUNT) = 0;
    *(u32 *)(stream + SOUND_STREAM_FLAGS) &= ~SOUND_PCM_STREAM_SETUP;
    *(u32 *)(stream + SOUND_STREAM_FLAGS) &= ~SOUND_PCM_STREAM_PLAYING;
}

/* Reserve the requested hardware channels and record their order for PCM streaming. */
s32 func_02114494(u8 *stream, s32 channelCount, u8 *channelIds) {
    u32 channelMask = 0;
    s32 channelIndex;
    for (channelIndex = 0; channelIndex < channelCount; channelIndex++) {
        u8 channelId = channelIds[channelIndex];
        stream[SOUND_STREAM_CHANNELS + channelIndex] = channelId;
        channelMask |= 1 << channelId;
    }
    if (func_0211398c(channelMask) == 0) {
        return 0;
    }
    *(u32 *)(stream + SOUND_STREAM_CHANNEL_COUNT) = channelCount;
    *(u32 *)(stream + SOUND_STREAM_CHANNEL_MASK) = channelMask;
    return 1;
}

/* Release reserved PCM stream channels and clear the channel mask and count. */
void func_021144f0(u8 *stream) {
    if (*(void **)(stream + SOUND_STREAM_CHANNEL_MASK) != NULL) {
        func_021139d0(*(void **)(stream + SOUND_STREAM_CHANNEL_MASK));
        *(void **)(stream + SOUND_STREAM_CHANNEL_MASK) = NULL;
        *(void **)(stream + SOUND_STREAM_CHANNEL_COUNT) = NULL;
    }
}

extern void func_0211470c(u8 *);
extern void func_021148bc(u8 *);
extern s32 func_02113a1c(void);
extern void func_020096d4(u32,u32,u32,u32,u32,u32,u32,u32,u32,u32);
extern void func_0200960c(s32,u32,u32,void *,void *);
extern void func_021167f0(void *,void *);
/* Configure planar PCM channels and prime the stream callback buffers. */
s32 func_02114518(u8 *stream, u32 format, u32 bufferAddress, u32 bufferSize, u32 timer, u32 blockCount, u32 callback, u32 callbackArg) {
    u32 channelBytes, alarmPeriod, interrupts;
    s32 channelIndex;
    if ((*(s32 *)(stream + SOUND_STREAM_FLAGS) << 31) >> 31) sound_stream_stop_if_setup(stream);
    channelBytes = func_0201fd28(bufferSize, *(u32 *)(stream + SOUND_STREAM_CHANNEL_COUNT) * (blockCount << SOUND_STREAM_BUFFER_ALIGNMENT_SHIFT));
    channelBytes *= blockCount;
    channelBytes <<= SOUND_STREAM_BUFFER_ALIGNMENT_SHIFT;
    *(u32 *)(stream + SOUND_STREAM_CHANNEL_BYTES) = channelBytes;
    if (format == SOUND_STREAM_PCM16) channelBytes >>= 1;
    alarmPeriod = func_0201fd28(timer * channelBytes, blockCount);
    *(s32 *)(stream + SOUND_STREAM_ALARM) = func_02113a1c();
    if (*(s32 *)(stream + SOUND_STREAM_ALARM) < 0) return 0;
    for (channelIndex = 0; channelIndex < *(s32 *)(stream + SOUND_STREAM_CHANNEL_COUNT); channelIndex++) {
        u32 channel = stream[SOUND_STREAM_CHANNELS + channelIndex];
        *(u32 *)(data_0216c8f4 + channel * 8) = bufferAddress + *(u32 *)(stream + SOUND_STREAM_CHANNEL_BYTES) * channelIndex;
        *(u32 *)(data_0216c8f4 + channel * 8 + 4) = 0;
        func_020096d4(channel, format, *(u32 *)(data_0216c8f4 + channel * 8), 1, 0, *(u32 *)(stream + SOUND_STREAM_CHANNEL_BYTES) >> 2, 127, 0, timer << 5, 64);
    }
    func_0200960c(*(s32 *)(stream + SOUND_STREAM_ALARM), alarmPeriod, alarmPeriod, (void *)func_021148bc, stream);
    func_021167f0(data_0216c8a8, stream);
    *(u32 *)(stream + SOUND_STREAM_FORMAT) = format; *(u32 *)(stream + SOUND_STREAM_BLOCK_COUNT) = blockCount;
    *(u32 *)(stream + SOUND_STREAM_CALLBACK) = callback; *(u32 *)(stream + SOUND_STREAM_CALLBACK_ARG) = callbackArg;
    *(u32 *)(stream + SOUND_STREAM_BLOCK_INDEX) = 0; *(u32 *)(stream + SOUND_STREAM_VOLUME) = 0;
    *(u32 *)(stream + SOUND_STREAM_FLAGS) = (*(u32 *)(stream + SOUND_STREAM_FLAGS) & ~1) | 1;
    interrupts = func_02008128();
    *(u32 *)(stream + SOUND_STREAM_BLOCK_COUNT) = 1;
    func_021148cc(stream, 0);
    *(u32 *)(stream + SOUND_STREAM_BLOCK_COUNT) = blockCount;
    func_0200813c(interrupts);
    return 1;
}

/* Start stream channels and their alarm, then register sleep callbacks once. */
void func_021146b8(u8 *stream) {
    func_02009580(*(void **)(stream + SOUND_STREAM_CHANNEL_MASK), 0, 1u << *(s32 *)(stream + SOUND_STREAM_ALARM), 0);
    if (((*(s32 *)(stream + SOUND_STREAM_FLAGS) << 30) >> 31) != 0) {
        return;
    }
    func_0200f0a4(stream + 8);
    func_0200f0c4(stream + 0x18);
    *(u32 *)(stream + SOUND_STREAM_FLAGS) |= 2;
}

void func_0211470c(u8 *arg0) {
    if (((*(s32 *)(arg0 + 0x2c) << 31) >> 31) != 0) {
        func_02114818(arg0);
    }
}

/* Apply the stream volume plus each channel's attenuation to its hardware gain. */
void func_02114728(UnkStruct_02114728 *stream, s32 volume) {
    s32 channel;
    s32 channelIndex = 0;
    stream->unk_44 = volume;
    for (; channelIndex < stream->unk_50; channelIndex++) {
        channel = stream->unk_54[channelIndex];
        s32 hardwareVolume = func_0200a108(stream->unk_44 + *(s32 *)(data_0216c8f4 + channel * 8 + 4));
        func_0200968c(1u << channel, hardwareVolume & 0xff, hardwareVolume >> 8);
    }
}

void func_02114794(SoundStreamBufferState *stream, s32 channelIndex, s32 attenuation) {
    /* Apply a channel's attenuation together with the stream volume to its hardware gain. */
    s32 hardwareVolume;
    if (channelIndex > stream->channelCount - 1) {
        return;
    }
    channelIndex = stream->channels[channelIndex];
    *(s32 *)(data_0216c8f8 + channelIndex * 8) = attenuation;
    hardwareVolume = func_0200a108(stream->volume + attenuation);
    func_0200968c(1u << channelIndex, hardwareVolume & 0xff, hardwareVolume >> SOUND_VOLUME_DIVIDER_SHIFT);
}

/* Set the hardware pan for one logical stream channel. */
void func_021147e8(u8 *stream, s32 channelIndex, s32 pan) {
    if (channelIndex > *(s32 *)(stream + SOUND_STREAM_CHANNEL_COUNT) - 1) {
        return;
    }
    func_020096b4(1u << (stream + channelIndex)[SOUND_STREAM_CHANNELS], pan);
}

/* Stop active stream playback, wait for the sound command, and release its setup. */
void func_02114818(void *streamState) {
    u8 *stream = (u8 *)streamState;
    if (((*(s32 *)(stream + SOUND_STREAM_FLAGS) << 30) >> 31) != 0) {
        s32 commandTag;
        func_020095a8(*(void **)(stream + SOUND_STREAM_CHANNEL_MASK), 0, 1u << *(s32 *)(stream + SOUND_STREAM_ALARM), 0);
        func_0200f0e4(stream + 8);
        func_0200f0fc(stream + 0x18);
        *(u32 *)(stream + SOUND_STREAM_FLAGS) &= ~2u;
        commandTag = func_02009d2c();
        func_02009b24(SOUND_COMMAND_BLOCK);
        func_02009cc0(commandTag);
    }
    func_0211488c(stream);
}

/* Release the stream alarm, unlink the stream, and clear its setup flag. */
void func_0211488c(void *streamState) {
    u8 *stream = (u8 *)streamState;
    func_02113a60(*(s32 *)(stream + SOUND_STREAM_ALARM));
    linked_list_remove((u32)data_0216c8a8, stream);
    *(u32 *)(stream + SOUND_STREAM_FLAGS) &= ~1u;
}

void func_021148bc(u8 *arg0) {
    func_021148cc(arg0, 1);
}

/* Fill the next block of every stream channel, then wrap the block index. */
void func_021148cc(u8 *streamBytes, s32 callbackReason)
{
    SoundStreamBufferState *stream = (SoundStreamBufferState *)streamBytes;
    u8 *channelBuffer;
    u32 blockBytes = func_0201fd28(stream->channelBytes, stream->blockCount);
    u32 blockOffset = blockBytes * stream->blockIndex;
    s32 channelIndex;
    for (channelIndex = 0; channelIndex < stream->channelCount; channelIndex++) {
        channelBuffer = data_0216c8f4 + (stream->channels[channelIndex] * 8);
        data_0216c8b4[channelIndex] = (*((u32 *)channelBuffer)) + blockOffset;
    }
    stream->fillBuffer(callbackReason, stream->channelCount, data_0216c8b4, blockBytes, stream->format, stream->callbackArgument);
    stream->blockIndex++;
    if (stream->blockIndex >= stream->blockCount) {
        stream->blockIndex = 0;
    }
}

void func_0211497c(u8 *stream) {
    /* Stop the playing PCM stream's channel and alarm timers and wait for completion. */
    s32 one = 1;
    s32 flags = *(s32 *)(stream + SOUND_STREAM_FLAGS);
    if (((flags << 30) >> 31) == 0) {
        return;
    }
    func_020095a8((void *)(*(u32 *)(stream + SOUND_STREAM_CHANNEL_MASK)), 0, one << *(u32 *)(stream + SOUND_STREAM_ALARM), 0);
    {
        s32 commandTag = func_02009d2c();
        func_02009b24(one);
        func_02009cc0(commandTag);
    }
}

void func_021149c8(u8 *stream) {
    /* Refill remaining stream blocks, then stop the stream channels and alarm. */
    s32 flags = *(s32 *)(stream + SOUND_STREAM_FLAGS);
    if (((flags << 30) >> 31) == 0) {
        return;
    }
    while (*(u32 *)(stream + SOUND_STREAM_BLOCK_INDEX) != 0) {
        u32 interruptState = func_02008128();
        func_021148cc(stream, 1);
        func_0200813c(interruptState);
    }
    func_02009580(*(void **)(stream + SOUND_STREAM_CHANNEL_MASK), 0, 1u << *(u32 *)(stream + SOUND_STREAM_ALARM), 0);
}

/* Stop active sound capture when its reset-on-stop mode is enabled. */
void func_02114a38(void) {
    if ((u32)((SoundCaptureState *)data_0216c9bc)->active != 0 && (u32)((SoundCaptureState *)data_0216c9bc)->resetOnStop == 1) {
        func_02114b44();
    }
}

/* Signal the sound capture worker to exit, then wait for its thread to terminate. */
void func_02114a64(void) {
    if (data_0216c974 != NULL) {
        data_0216c974 = NULL;
        func_020069a4(&data_0216c97c, NULL, OS_MESSAGE_BLOCK);
        OS_JoinThread(&data_0216ca10);
    }
}

/* Clear the capture worker pointer and mark sound capture inactive. */
void func_02114aa4(void) {
    data_0216c974 = NULL;
    *(u32 *)data_0216c9bc = 0;
}

/* Advance capture volume fading and stop capture when a requested fade completes. */
void func_02114ac4(void) {
    u8 *capture = data_0216c9bc;
    s32 volume;
    if (*(u32 *)(capture + SOUND_CAPTURE_ACTIVE) == 0) {
        return;
    }
    if (*(u32 *)(capture + SOUND_CAPTURE_RESET_ON_STOP) != 0) {
        return;
    }
    func_0211677c((s32 *)(capture + SOUND_CAPTURE_VOLUME_FADER));
    if (*(u32 *)(capture + SOUND_CAPTURE_STOP_AFTER_FADE) != 0 && func_02116794((s32 *)(capture + SOUND_CAPTURE_VOLUME_FADER)) != 0) {
        func_02114b44();
        return;
    }
    volume = func_02116748((s32 *)(capture + SOUND_CAPTURE_VOLUME_FADER)) >> SOUND_CAPTURE_VOLUME_FRACTION_BITS;
    if (volume == *(s32 *)(capture + SOUND_CAPTURE_LAST_VOLUME)) {
        return;
    }
    func_0200968c(*(u32 *)(capture + SOUND_CAPTURE_TIMER_CHANNEL_MASK), volume, 0);
    *(s32 *)(capture + SOUND_CAPTURE_LAST_VOLUME) = volume;
}

/* Stop sound capture, drain alarm messages, and release its hardware reservations. */
void func_02114b44(void) {
    SoundCaptureState *capture = (SoundCaptureState *)data_0216c9bc;
    s32 zero = 0;
    s32 hasAlarm;
    s32 commandTag;
    if (capture->active == 0) return;
    hasAlarm = 1;
    if (capture->alarmIndex < 0) hasAlarm = zero;
    func_020095a8(capture->timerChannelMask, capture->captureUnitMask, hasAlarm ? (1u << capture->alarmIndex) : 0, 0);
    if (hasAlarm) {
        commandTag = func_02009d2c();
        func_02009b24(1);
        func_02009cc0(commandTag);
        while (func_02006a38(data_0216c97c, zero, zero) != 0) {}
    }
    if (capture->captureUnitMask != 0) func_02113a00(capture->captureUnitMask);
    if (capture->lockedChannelMask != 0) func_021139d0((void *)capture->lockedChannelMask);
    if (hasAlarm) func_02113a60(capture->alarmIndex);
    if (capture->resetOnStop == 1) func_02009780(0, 0, 0, 0);
    capture->active = zero;
}

void func_02114c28(void) {
    /* Stop the capture timers and wait until the sound processor completes the command. */
    SoundCaptureState *capture = (SoundCaptureState *)data_0216c9bc;
    s32 commandTag;
    if (capture->active == 0) {
        return;
    }
    func_020095a8(capture->timerChannelMask, capture->captureUnitMask, capture->alarmIndex >= 0 ? (1u << capture->alarmIndex) : 0, 0);
    commandTag = func_02009d2c();
    func_02009b24(SOUND_COMMAND_BLOCK);
    func_02009cc0(commandTag);
}

/* Clear and flush both capture buffers, then restart the reserved sound timers. */
void func_02114c80(void) {
    SoundCaptureState *capture = (SoundCaptureState *)data_0216c9bc;
    if (capture->active == 0) {
        return;
    }
    capture->unk_1c = 0;
    func_02008e24(0, capture->leftBuffer, capture->bufferBytes);
    func_02008e24(0, capture->rightBuffer, capture->bufferBytes);
    func_02006dc4(capture->leftBuffer, capture->bufferBytes);
    func_02006dc4(capture->rightBuffer, capture->bufferBytes);
    func_02009580(capture->timerChannelMask, capture->captureUnitMask, capture->alarmIndex >= 0 ? (1u << capture->alarmIndex) : 0, 0);
}

/* Open a sound archive and select it after loading metadata. */
void func_02114d00(u8 *archive, void *path, s32 soundHeap, s32 loadSymbols) {
    *(s32 *)(archive + SOUND_ARCHIVE_INFO) = 0;
    *(s32 *)(archive + SOUND_ARCHIVE_FAT) = 0;
    *(s32 *)(archive + SOUND_ARCHIVE_SYMBOLS) = 0;
    *(s32 *)(archive + SOUND_ARCHIVE_READ_CHUNK_SIZE) = 0;
    *(s32 *)(archive + SOUND_ARCHIVE_UNK_84) = 0;
    *(s32 *)(archive + SOUND_ARCHIVE_UNK_88) = 0;
    *(s32 *)(archive + SOUND_ARCHIVE_UNK_8C) = 0;
    if (func_0200b8fc(archive + SOUND_ARCHIVE_FILE_ID, path) != 0) {
        func_0200b888(archive + SOUND_ARCHIVE_FILE);
        if (func_0200b9c8(archive + SOUND_ARCHIVE_FILE, *(SoundArchiveFileId *)(archive + SOUND_ARCHIVE_FILE_ID)) == 0) {
            return;
        }
    } else {
        *(s32 *)(archive + SOUND_ARCHIVE_FILE_ID) = 0;
        *(s32 *)(archive + SOUND_ARCHIVE_FILE_ID_INDEX) = -1;
        if (func_0200ba20(archive + SOUND_ARCHIVE_FILE, path, 1, -1) == 0) {
            return;
        }
    }
    *(s32 *)(archive + SOUND_ARCHIVE_FILE_OPEN) = 1;
    if (func_02114db8(archive, soundHeap, loadSymbols) != 0) {
        data_0216cad0[0] = (u32)archive;
    }
}

/* Read the SDAT header and load its INFO, FAT, and optional symbol blocks into the sound heap. */
s32 func_02114db8(void *archive,s32 soundHeap,s32 loadSymbols) {
    u8 *archiveBytes=archive;
    s32 zero=0, bytesRead;
    if(!func_0200bb10(archiveBytes+SOUND_ARCHIVE_FILE,zero,zero))return zero;
    if(func_0200bb3c(archiveBytes+SOUND_ARCHIVE_FILE,archiveBytes,SOUND_ARCHIVE_HEADER_SIZE)!=SOUND_ARCHIVE_HEADER_SIZE)return zero;
    if(soundHeap) {
        *(void **)(archiveBytes+SOUND_ARCHIVE_INFO)=func_0211543c(soundHeap,*(u32 *)(archiveBytes+SOUND_ARCHIVE_INFO_SIZE),func_021152d0,archiveBytes,zero);
        if(!*(void **)(archiveBytes+SOUND_ARCHIVE_INFO))return zero;
        if(!func_0200bb10(archiveBytes+SOUND_ARCHIVE_FILE,*(u32 *)(archiveBytes+SOUND_ARCHIVE_INFO_OFFSET),zero))return zero;
        bytesRead=func_0200bb3c(archiveBytes+SOUND_ARCHIVE_FILE,*(void **)(archiveBytes+SOUND_ARCHIVE_INFO),*(s32 *)(archiveBytes+SOUND_ARCHIVE_INFO_SIZE));
        if(bytesRead!=*(s32 *)(archiveBytes+SOUND_ARCHIVE_INFO_SIZE))return zero;
        *(void **)(archiveBytes+SOUND_ARCHIVE_FAT)=func_0211543c(soundHeap,*(u32 *)(archiveBytes+SOUND_ARCHIVE_FAT_SIZE),func_021152dc,archiveBytes,zero);
        if(!*(void **)(archiveBytes+SOUND_ARCHIVE_FAT))return zero;
        if(!func_0200bb10(archiveBytes+SOUND_ARCHIVE_FILE,*(u32 *)(archiveBytes+SOUND_ARCHIVE_FAT_OFFSET),zero))return zero;
        bytesRead=func_0200bb3c(archiveBytes+SOUND_ARCHIVE_FILE,*(void **)(archiveBytes+SOUND_ARCHIVE_FAT),*(s32 *)(archiveBytes+SOUND_ARCHIVE_FAT_SIZE));
        if(bytesRead!=*(s32 *)(archiveBytes+SOUND_ARCHIVE_FAT_SIZE))return zero;
        if(loadSymbols && *(u32 *)(archiveBytes+SOUND_ARCHIVE_SYMBOL_SIZE)) {
            *(void **)(archiveBytes+SOUND_ARCHIVE_SYMBOLS)=func_0211543c(soundHeap,*(u32 *)(archiveBytes+SOUND_ARCHIVE_SYMBOL_SIZE),func_021152e8,archiveBytes,zero);
            if(!*(void **)(archiveBytes+SOUND_ARCHIVE_SYMBOLS))return zero;
            if(!func_0200bb10(archiveBytes+SOUND_ARCHIVE_FILE,*(u32 *)(archiveBytes+SOUND_ARCHIVE_SYMBOL_OFFSET),zero))return zero;
            bytesRead=func_0200bb3c(archiveBytes+SOUND_ARCHIVE_FILE,*(void **)(archiveBytes+SOUND_ARCHIVE_SYMBOLS),*(s32 *)(archiveBytes+SOUND_ARCHIVE_SYMBOL_SIZE));
            if(bytesRead!=*(s32 *)(archiveBytes+SOUND_ARCHIVE_SYMBOL_SIZE))return zero;
        }
    }
    return 1;
}

u32 func_02114f58(u32 arg0) {
    u32 old = data_0216cad0[0];
    data_0216cad0[0] = arg0;
    return old;
}

u32 func_02114f70(void) {
    return data_0216cad0[0];
}

#pragma optimization_level 2
/* Resolve sequence metadata from the current SDAT archive's INFO offset table. */
void *func_02114f80(s32 sequenceIndex) {
    u8 *archive = (u8 *)data_0216cad0[0];
    u8 *info = *(u8 **)(archive + SOUND_ARCHIVE_INFO);
    u32 tableOffset = *(u32 *)(info + SOUND_ARCHIVE_INFO_SEQUENCE_TABLE);
    u8 *sequenceTable = tableOffset == 0 ? NULL : info + tableOffset;
    u32 entryOffset;
    if (sequenceTable == NULL) return NULL;
    if (sequenceIndex < 0) return NULL;
    if ((u32)sequenceIndex >= *(u32 *)sequenceTable) return NULL;
    entryOffset = *(u32 *)(sequenceTable + sequenceIndex * 4 + 4);
    info = *(u8 **)((volatile u8 *)archive + SOUND_ARCHIVE_INFO);
    return entryOffset == 0 ? NULL : info + entryOffset;
}
#pragma optimization_level 4
/* Resolve sequence archive metadata from the current SDAT archive's INFO offset table. */
void *func_02114fe4(s32 sequenceArchiveIndex) {
    u8 *archive = (u8 *)data_0216cad0[0];
    u8 *info = *(u8 **)(archive + SOUND_ARCHIVE_INFO);
    u32 tableOffset = *(u32 *)(info + SOUND_ARCHIVE_INFO_SEQUENCE_ARCHIVE_TABLE);
    u8 *sequenceArchiveTable = tableOffset == 0 ? NULL : info + tableOffset;
    u32 entryOffset;
    if (sequenceArchiveTable == NULL) return NULL;
    if (sequenceArchiveIndex < 0) return NULL;
    if ((u32)sequenceArchiveIndex >= *(u32 *)sequenceArchiveTable) return NULL;
    entryOffset = *(u32 *)(sequenceArchiveTable + sequenceArchiveIndex * 4 + 4);
    info = *(u8 **)((volatile u8 *)archive + SOUND_ARCHIVE_INFO);
    return entryOffset == 0 ? NULL : info + entryOffset;
}

#pragma optimization_level 2
/* Resolve bank metadata from the current SDAT archive's INFO offset table. */
void *func_02115048(s32 bankIndex) {
    u8 *archive = (u8 *)data_0216cad0[0];
    u8 *info = *(u8 **)(archive + SOUND_ARCHIVE_INFO);
    u32 tableOffset = *(u32 *)(info + SOUND_ARCHIVE_INFO_BANK_TABLE);
    u8 *bankTable = tableOffset == 0 ? NULL : info + tableOffset;
    u32 entryOffset;
    if (bankTable == NULL) return NULL;
    if (bankIndex < 0) return NULL;
    if ((u32)bankIndex >= *(u32 *)bankTable) return NULL;
    entryOffset = *(u32 *)(bankTable + bankIndex * 4 + 4);
    info = *(u8 **)((volatile u8 *)archive + SOUND_ARCHIVE_INFO);
    return entryOffset == 0 ? NULL : info + entryOffset;
}
#pragma optimization_level 4
extern void *func_021171d8(void *, u32, u16);
extern s32 func_021155fc(void *, void *);
#pragma optimization_level 2
void *func_021150ac(s32 waveArchiveIndex) {
    /* Resolve wave archive metadata from the current SDAT archive's relative-offset table. */
    u8 *archive = (u8 *)data_0216cad0[0];
    u8 *info = *(u8 **)(archive + SOUND_ARCHIVE_INFO);
    u32 tableOffset = *(u32 *)(info + SOUND_ARCHIVE_INFO_WAVE_ARCHIVE_TABLE);
    u8 *waveArchiveTable = tableOffset == 0 ? NULL : info + tableOffset;
    u32 entryOffset;
    if (waveArchiveTable == NULL) return NULL;
    if (waveArchiveIndex < 0) return NULL;
    if ((u32)waveArchiveIndex >= *(u32 *)waveArchiveTable) return NULL;
    entryOffset = *(u32 *)(waveArchiveTable + waveArchiveIndex * 4 + 4);
    info = *(u8 **)((volatile u8 *)archive + SOUND_ARCHIVE_INFO);
    return entryOffset == 0 ? NULL : info + entryOffset;
}
#pragma optimization_level 4
void *func_02115110(s32 playerIndex) {
    /* Resolve a player's metadata from the current SDAT archive's relative-offset table. */
    u8 *archive = (u8 *)data_0216cad0[0];
    u8 *info = *(u8 **)(archive + SOUND_ARCHIVE_INFO);
    u32 tableOffset = *(u32 *)(info + SOUND_ARCHIVE_INFO_PLAYER_TABLE);
    u8 *playerTable = tableOffset == 0 ? NULL : info + tableOffset;
    u32 entryOffset;
    if (playerTable == NULL) return NULL;
    if (playerIndex < 0) return NULL;
    if ((u32)playerIndex >= *(u32 *)playerTable) return NULL;
    entryOffset = *(u32 *)(playerTable + playerIndex * 4 + 4);
    info = *(u8 **)((volatile u8 *)archive + SOUND_ARCHIVE_INFO);
    return entryOffset == 0 ? NULL : info + entryOffset;
}

/* Return an archived sound file's byte size, or zero for an invalid file ID. */
u32 func_02115174(u32 fileId) {
    u8 *fileTable = *(u8 **)(data_0216cad0[0] + SOUND_ARCHIVE_FAT);
    if (fileId >= *(u32 *)(fileTable + SOUND_ARCHIVE_FAT_COUNT)) {
        return 0;
    }
    return *(u32 *)(fileTable + fileId * SOUND_ARCHIVE_FAT_ENTRY_SIZE + SOUND_ARCHIVE_FAT_ENTRIES + SOUND_ARCHIVE_FAT_FILE_SIZE);
}

extern s32 func_0200bb10(u8 *, u32, u32);
extern s32 func_0200bb3c(u8 *, void *, s32);
/* Read a sound archive file range in bounded chunks, stopping at its end. */
s32 func_0211519c(u32 fileId, u8 *destination, s32 length, s32 offset) {
    s32 total, maxChunk, chunk, bytesRead;
    u32 available;
    void *archive;
    u8 *fat, *entry, *entries;
    archive = (void *)data_0216cad0[0];
    fat = *(u8 **)((u8 *)archive + SOUND_ARCHIVE_FAT);
    if (fileId >= *(u32 *)(fat + SOUND_ARCHIVE_FAT_COUNT)) {
        return -1;
    }
    maxChunk = *(s32 *)((u8 *)archive + SOUND_ARCHIVE_READ_CHUNK_SIZE);
    entries = fat + SOUND_ARCHIVE_FAT_ENTRIES;
    entry = entries + fileId * SOUND_ARCHIVE_FAT_ENTRY_SIZE;
    if (maxChunk == 0) {
        maxChunk = length;
    }
    total = 0;
    if (length > 0) {
        do {
            chunk = length - total;
            if (chunk > maxChunk) {
                chunk = maxChunk;
            }
            available = *(u32 *)(entry + SOUND_ARCHIVE_FAT_FILE_SIZE) - offset;
            if (chunk > available) {
                chunk = available;
            }
            if (chunk == 0) {
                break;
            }
            if (func_0200bb10((u8 *)archive + SOUND_ARCHIVE_FILE, *(u32 *)entry + offset, 0) == 0) {
                return -1;
            }
            bytesRead = func_0200bb3c((u8 *)archive + SOUND_ARCHIVE_FILE, destination, chunk);
            if (bytesRead < 0) {
                return bytesRead;
            }
            total += bytesRead;
            offset += bytesRead;
            destination += bytesRead;
        } while (total < length);
    }
    return total;
}

/* Return a sound file's cached address, or zero for an invalid file ID. */
u32 func_02115264(u32 fileId) {
    u8 *fileTable = *(u8 **)(data_0216cad0[0] + SOUND_ARCHIVE_FAT);
    if (fileId >= *(u32 *)(fileTable + SOUND_ARCHIVE_FAT_COUNT)) {
        return 0;
    }
    return *(u32 *)(fileTable + fileId * SOUND_ARCHIVE_FAT_ENTRY_SIZE + SOUND_ARCHIVE_FAT_ENTRIES + SOUND_ARCHIVE_FAT_FILE_ADDRESS);
}

void func_0211528c(u32 arg0, u32 arg1) {
    u8 *base = *(u8 **)(data_0216cad0[0] + 0x90);
    *(u32 *)(base + arg0 * 0x10 + 0x14) = arg1;
}

void *func_021152a8(void) {
    return *(void **)(data_0216cad0[0] + 0x9c);
}

extern void func_021139d0(void *);
extern void func_02009580(void *, s32, u32, s32);
extern void func_0200f0a4(void *);
extern void func_0200f0c4(void *);
extern void func_02114818(void *);
void func_021152bc(u32 arg0) {
    *(u32 *)(data_0216cad0[0] + 0x9c) = arg0;
}

void func_021152d0(u32 arg0, u32 arg1, u8 *arg2) {
    *(u32 *)(arg2 + 0x98) = 0;
}

void func_021152dc(s32 a0, s32 a1, u8 *a2) {
    *(s32 *)(a2 + 0x90) = 0;
}

void func_021152e8(s32 a0, s32 a1, u8 *a2) {
    *(s32 *)(a2 + 0x94) = 0;
}

/* Build a manager and its frame heap in the supplied buffer, cleaning up on initialization failure. */
void *func_021152f4(u8 *buffer, u32 bufferSize) {
    u8 *bufferEnd = buffer + bufferSize;
    u8 *manager = (u8 *)((u32)(buffer + 3) & ~3);
    u32 availableSize;
    void *frameHeap;
    if (manager > bufferEnd) {
        return NULL;
    }
    availableSize = bufferEnd - manager;
    if (availableSize < 0x10) {
        return NULL;
    }
    frameHeap = func_021171d8(manager + 0x10, availableSize - 0x10, 0);
    if (frameHeap == NULL) {
        return NULL;
    }
    if (func_021155fc(manager, frameHeap) != 0) {
        return manager;
    }
    func_02117210(frameHeap);
    return NULL;
}

void func_02115368(void **arg0) {
    func_02115380(arg0);
    func_02117210(*arg0);
}

