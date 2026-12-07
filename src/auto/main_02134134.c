/* 31 functions from 0x02134134 to 0x02134F44 (main), found by ds-decomp. */
#include "common.h"
#include "fs_path.h"
extern u8 data_0215be68[];
extern void *func_02135d9c(s32,s32,u8);
extern u8 data_0215bd44[], data_0215bd5c[], data_0215bd80[], data_0215bda4[];
void func_02134cb4(u8 *, s32, s32);
void func_02134c00(u8 *, s32);
BOOL func_02134edc(u8 *);

extern void func_02135c78(void);
extern s32 func_02136930(void *);
extern void func_0200baa4(void *);
extern void func_02013878(void *, u32, u32);
extern s32 func_020138b8(void *, u32, u32);
extern s32 func_02016d50(u32, void *, u32 *, u32 *, u32 *);
extern u8 data_0215bc4c[];
extern u8 data_0215bc54[];
extern void func_0213807c(void);
extern void func_0213808c(void);
extern void func_0200bb10(void *, s32, s32);
extern void func_0200b8b4(void *);
extern s32 func_02133dd0(s32, void *);
extern u32 data_021756d8[181];
extern u32 data_021756d4;
extern u8 data_02175998[];
extern u8 data_021759a0[];
typedef struct {
    u8 pad[0x2bc];
    s32 count;
    u8 pad2[8];
    u8 flags[8];
    void (*cb)(u8 *);
} Mgr_02134884;
extern void func_0200b888(u32 *);
extern s32 func_0200bc08(u32 *, u32);
extern s32 func_0200bc18(u32 *);
extern void func_0200baa4(void *);
extern void func_02134b34(u8 *);
extern void func_02135d20(void);
extern void func_02135c48(void);
extern void func_02135c18(void);
extern void func_02135ccc(void);
extern u8 data_02145aa4[];
extern void *data_0215be64;
extern u8 data_0215bd14[];
extern u8 data_0215bd2c[];
extern u8 data_0215bdd0[];
extern u8 data_0215be00[];
extern u8 data_0215be18[];
extern u8 data_0215be30[];
extern u8 data_0215be4c[];
BOOL func_02134c94(u8 *arg0);
s32 func_021343a0(u8 *, s32, s32);
s32 func_0213443c(u8 *);
void func_02134544(u8 *);
s32 func_02134134(u8 *arg0) {
    return *(s32 *)(arg0 + 0x5c);
}

s32 func_0213413c(u32 filenameAddress, u32 *fileHandle, u32 *baseOffset, u32 *fileSize) {
    /* Parse a NitroFs handle/offset/size filename; zero size means the maximum signed size. */
    if (func_020138b8(data_0215bc4c, filenameAddress, 7) != 0) goto fail;
    if (func_02016d50(filenameAddress, data_0215bc54, fileHandle, baseOffset, fileSize) != 3) goto fail;
    if (*fileSize == 0) *fileSize = 7 - (s32)0x80000008;
    return 1;
fail:
    *fileHandle = 0;
    *baseOffset = 0;
    *fileSize = 0;
    return 0;
}

extern u8 data_0215bc6c[];
extern u8 data_0215bc94[];
extern u8 data_02174f9c[];
extern u8 data_0215bcbc[];
extern u8 data_0215bcf0[];
extern void func_02133e54(void *, const void *);
/* Open a read-only CRI Nitro file using a free handle and calculate its sector count. */
void *func_021341cc(const void *filename, s32 unused, s32 writeMode) {
    u8 path[NITRO_CI_PATH_CAPACITY];
    u32 externalHandle;
    u32 baseOffset;
    u32 externalSize;
    s32 handleIndex;
    u8 *handle;
    s32 fileSize;
    s32 partialSector;
    s32 wholeSectors;

    if (filename == NULL) {
        func_02133dd0(0, data_0215bc6c);
        return NULL;
    }
    if (writeMode != 0) {
        func_02133dd0(0, data_0215bc94);
        return NULL;
    }

    for (handleIndex = 0; handleIndex < NITRO_CI_HANDLE_COUNT; handleIndex++) {
        handle = &data_02174f9c[handleIndex * NITRO_CI_HANDLE_SIZE];
        if ((s8)handle[0] == 0) {
            break;
        }
    }
    if (handleIndex == NITRO_CI_HANDLE_COUNT) {
        func_02133dd0(0, data_0215bcbc);
        return NULL;
    }

    *(s32 *)(handle + NITRO_CI_HANDLE_INDEX) = handleIndex;
    func_02133e54(path, filename);

    if (func_0213413c((u32)filename, &externalHandle, &baseOffset, &externalSize) == 1) {
        *(u32 *)(handle + NITRO_CI_FILE_HANDLE) = externalHandle;
        *(u32 *)(handle + NITRO_CI_BASE_OFFSET) = baseOffset;
        fileSize = externalSize;
    } else {
        func_0200b888((u32 *)(handle + NITRO_CI_FILE));
        *(void **)(handle + NITRO_CI_FILE_HANDLE) = handle + NITRO_CI_FILE;
        if (func_0200bc08((u32 *)(handle + NITRO_CI_FILE), (u32)path) == 0) {
            func_02133dd0(0, data_0215bcf0);
            return NULL;
        }
        *(u32 *)(handle + NITRO_CI_BASE_OFFSET) = 0;
        fileSize = func_0200bc18(*(u32 **)(handle + NITRO_CI_FILE_HANDLE));
    }

    *(s32 *)(handle + NITRO_CI_FILE_SIZE) = fileSize;
    *(s32 *)(handle + NITRO_CI_SECTOR_SIZE) = NITRO_CI_SECTOR_BYTES;
    partialSector = (*(s32 *)(handle + NITRO_CI_FILE_SIZE) % *(s32 *)(handle + NITRO_CI_SECTOR_SIZE) > 0) ? 1 : 0;
    wholeSectors = *(s32 *)(handle + NITRO_CI_FILE_SIZE) / *(s32 *)(handle + NITRO_CI_SECTOR_SIZE);
    *(s32 *)(handle + NITRO_CI_SECTOR_COUNT) = wholeSectors + partialSector;
    *(s32 *)(handle + NITRO_CI_UNK_64) = 0;
    *(s32 *)(handle + NITRO_CI_POSITION) = 0;
    *(s32 *)(handle + NITRO_CI_UNK_6C) = 0;
    *(s32 *)(handle + NITRO_CI_UNK_68) = 0;
    handle[1] = 0;
    handle[0] = 1;
    *(s32 *)(handle + NITRO_CI_ERROR) = 0;
    return handle;
}

void func_02134368(u8 *handle) {
    /* Close an owned Nitro file, then clear and release the CRI handle slot. */
    if (handle == NULL) return;
    if (*(void **)(handle + 0x4c) == handle + 4) {
        func_0200baa4(*(void **)(handle + 0x4c));
    }
    *(u8 *)handle = 0;
    func_02013878(handle, 0, 0x84);
}

/* Clamp a CRI file's sector cursor and seek its underlying Nitro file. */
s32 func_021343a0(u8 *handle, s32 sectorOffset, s32 origin) {
    s32 sectorPosition = 0;
    s32 sectorCount;
    if (handle == NULL) {
        func_02133dd0(0, data_0215bd14);
        return 0;
    }
    func_0213807c();
    if (origin == NITRO_CI_SEEK_START) {
        sectorPosition = sectorOffset;
    } else if (origin == NITRO_CI_SEEK_END) {
        sectorPosition = *(s32 *)(handle + NITRO_CI_SECTOR_COUNT) + sectorOffset;
    } else if (origin == NITRO_CI_SEEK_CURRENT) {
        sectorPosition = *(s32 *)(handle + NITRO_CI_SECTOR_POSITION) + sectorOffset;
    }
    sectorCount = *(s32 *)(handle + NITRO_CI_SECTOR_COUNT);
    if (sectorPosition >= sectorCount) {
        sectorPosition = sectorCount;
    }
    if (sectorPosition <= 0) {
        sectorPosition = 0;
    }
    *(s32 *)(handle + NITRO_CI_SECTOR_POSITION) = sectorPosition;
    func_0213808c();
    func_0200bb10(*(void **)(handle + NITRO_CI_FILE_HANDLE), *(s32 *)(handle + NITRO_CI_BASE_OFFSET) + *(s32 *)(handle + NITRO_CI_SECTOR_POSITION) * *(s32 *)(handle + NITRO_CI_SECTOR_SIZE), 0);
    return *(s32 *)(handle + NITRO_CI_SECTOR_POSITION);
}

s32 func_0213443c(u8 *handle) {
    /* Return the CRI file's sector cursor, reporting a null handle through the error callback. */
    if (handle != NULL) {
        return *(s32 *)(handle + NITRO_CI_SECTOR_POSITION);
    }
    func_02133dd0(0, data_0215bd2c);
    return 0;
}

/* Queue a sector read into the supplied buffer after validating the request. */
s32 func_02134468(u8 *handle, s32 sectorCount, void *buffer) {
    register s32 zero = 0;
    if (!handle) {func_02133dd0(zero,data_0215bd44);return zero;}
    if (sectorCount < 0) {func_02133dd0((s32)handle,data_0215bd5c);return zero;}
    if (!buffer) {func_02133dd0((s32)handle,data_0215bd80);return zero;}
    if (sectorCount >= NITRO_CI_MAX_REQUEST_SECTORS) {func_02133dd0((s32)handle,data_0215bda4);return zero;}
    if (*(s32 *)(handle + NITRO_CI_REQUEST_STATE) == NITRO_CI_REQUEST_ACTIVE) return zero;
    if (sectorCount == 0) {handle[NITRO_CI_READ_STATE]=NITRO_CI_READ_COMPLETE;return zero;}
    func_0213807c();
    *(s32 *)(handle + NITRO_CI_REQUEST_SECTORS) = sectorCount;
    *(s32 *)(handle + NITRO_CI_REQUEST_BYTES) = sectorCount * *(s32 *)(handle + NITRO_CI_SECTOR_SIZE);
    *(s32 *)(handle + NITRO_CI_REQUEST_STATE) = NITRO_CI_REQUEST_QUEUED;
    *(void **)(handle + NITRO_CI_READ_BUFFER) = buffer;
    handle[NITRO_CI_READ_STATE] = NITRO_CI_READ_PENDING;
    func_0213808c();
    return *(s32 *)(handle + NITRO_CI_REQUEST_SECTORS);
}

void func_02134544(u8 *handle) {
    /* Clear the pending CRI read and cancel an active underlying Nitro read. */
    s8 previousReadState;
    if (handle == NULL) {
        func_02133dd0(0, data_0215bdd0);
        return;
    }
    previousReadState = *(s8 *)(handle + NITRO_CI_READ_STATE);
    func_0213807c();
    handle[NITRO_CI_READ_STATE] = 0;
    *(u32 *)(handle + NITRO_CI_REQUEST_STATE) = 0;
    func_0213808c();
    if (previousReadState != 2) {
        return;
    }
    func_0200b8b4(*(void **)(handle + NITRO_CI_FILE_HANDLE));
}

extern u8 data_0215bde8[24];
/* Return the CRI file's read state, reporting a null handle through the error callback. */
s32 func_02134590(void *handle) {
    if (handle != NULL) {
        return *(s8 *)((u8 *)handle + NITRO_CI_READ_STATE);
    }
    func_02133dd0(0, data_0215bde8);
    return 0;
}

/* Return the CRI file's sector size, reporting a null handle through the error callback. */
s32 func_021345bc(u8 *handle) {
    if (handle != NULL) {
        return *(s32 *)(handle + NITRO_CI_SECTOR_SIZE);
    }
    func_02133dd0(0, data_0215be00);
    return 0;
}

s32 func_021345e8(u8 *handle, s32 sectorSize) {
    /* Change the CRI file sector size while preserving the byte offset of its sector cursor. */
    if (handle == NULL) {
        return func_02133dd0(0, data_0215be18);
    }
    if (sectorSize % NITRO_CI_SECTOR_ALIGNMENT != 0) {
        return func_02133dd0(0, data_0215be30);
    }
    s32 byteOffset = *(s32 *)(handle + NITRO_CI_UNK_64) * *(s32 *)(handle + NITRO_CI_SECTOR_SIZE);
    s32 fileSize = *(s32 *)(handle + NITRO_CI_FILE_SIZE);
    *(s32 *)(handle + NITRO_CI_SECTOR_SIZE) = sectorSize;
    *(s32 *)(handle + NITRO_CI_SECTOR_COUNT) = fileSize / sectorSize + (fileSize % sectorSize > 0);
    *(s32 *)(handle + NITRO_CI_UNK_64) = byteOffset / *(s32 *)(handle + NITRO_CI_SECTOR_SIZE);
    s32 requestBytes = *(s32 *)(handle + NITRO_CI_REQUEST_SECTORS) * *(s32 *)(handle + NITRO_CI_SECTOR_SIZE);
    *(s32 *)(handle + NITRO_CI_UNK_68) = requestBytes;
    return requestBytes;
}

/* Return the CRI handle's byte-count field, reporting a null handle through the error callback. */
s32 func_02134690(u8 *handle) {
    if (handle != NULL) {
        return *(s32 *)(handle + NITRO_CI_UNK_68);
    }
    func_02133dd0(0, data_0215be4c);
    return 0;
}

s32 func_021346bc(void) {
    return 0;
}

s32 func_021346c4(u8 *arg0) {
    return *(s32 *)(arg0 + 0x68);
}

s32 func_021346cc(u32 filenameAddress) {
    /* Return the encoded NitroFs size or open the named file to query its size. */
    u32 externalHandle, baseOffset, encodedSize;
    u32 file[FS_FIND_PATH_FILE_BYTES / sizeof(u32)];
    s32 fileSize;
    if (func_0213413c(filenameAddress, &externalHandle, &baseOffset, &encodedSize) == 1) {
        filenameAddress = encodedSize;
    } else {
        func_0200b888(file);
        if (func_0200bc08(file, filenameAddress) == 0) {
            return 0;
        }
        fileSize = func_0200bc18(file);
        func_0200baa4(file);
        filenameAddress = (u32)fileSize;
    }
    return (s32)filenameAddress;
}

void func_0213473c(void) {
    func_02135c78();
}

void *memset(void *, int, unsigned long);
#pragma intrinsic on
/* Acquire TWLRNA and initialize its manager and default channel IDs on first use. */
void func_02134748(void) {
    data_0215be64 = data_02145aa4;
    if (data_021756d4 == 0) {
        func_02135c18();
        __clear(data_021756d8, TWLRNA_MANAGER_BYTES);
        func_02135ccc();
        *(u32 *)((u8 *)data_021756d8 + TWLRNA_CHANNEL_COUNT) = 2;
        ((u8 *)data_021756d8)[TWLRNA_CHANNEL_IDS] = 4;
        ((u8 *)data_021756d8)[TWLRNA_CHANNEL_IDS + 1] = 5;
        *(u32 *)((u8 *)data_021756d8 + TWLRNA_MANAGER_FIELD_2B4) = 0;
    }
    data_021756d4++;
}
/* Release active RNA streams and shared state when the final reference is dropped. */
void func_021347e8(void) {
    s32 handleIndex;
    u8 *stream;
    if (--data_021756d4 != 0) {
        return;
    }
    for (handleIndex = 0; handleIndex < RNA_HANDLE_COUNT; handleIndex++) {
        stream = (u8 *)data_021756d8 + handleIndex * RNA_HANDLE_SIZE;
        if (*(s8 *)stream == 1) {
            func_02134b34(stream);
        }
    }
    func_02135d20();
    func_02135c48();
}

/* Set the stream channel pool size and optionally replace its channel IDs. */
void func_02134844(u8 *channelIds, s32 channelCount) {
    if (channelCount > RNA_POOL_CHANNEL_CAPACITY) {
        return;
    }
    *(s32 *)((u8 *)data_021756d8 + RNA_POOL_CHANNEL_COUNT) = channelCount;
    if (channelCount <= 0) {
        return;
    }
    if (channelIds == NULL) {
        return;
    }
    func_02013858(data_02175998, channelIds, channelCount);
}

#pragma opt_propagation off
/* Reserve a playback channel through the callback or the first unused pool slot. */
u8 func_02134884(void) {
    volatile u8 channelId = RNA_INVALID_CHANNEL;
    void (*reserveChannel)(u8 *) = *(void * volatile *)((u8 *)data_021756d8 + 0x2d0);
    if (reserveChannel != NULL) reserveChannel((u8 *)&channelId);
    else {
        s32 channelCount = *(s32 *)((u8 *)data_021756d8 + RNA_POOL_CHANNEL_COUNT);
        s32 poolSlot;
        for (poolSlot = 0; poolSlot < channelCount; poolSlot++) {
            if (((u8 *)data_021756d8)[poolSlot + RNA_POOL_CHANNEL_USED] == 0) {
                ((volatile u8 *)data_021759a0)[poolSlot] = 1;
                channelId = ((volatile u8 *)data_02175998)[poolSlot];
                break;
            }
        }
    }
    return channelId;
}
#pragma opt_propagation on
/* Create an RNA audio stream and reserve its playback channels. */
u8 *func_02134908(void **sources, s32 channelCount, s32 bufferAddress) {
    s32 zero = 0;
    u8 *stream;
    s32 slot, channel;
    u8 channelIds[RNA_MAX_CHANNELS];
    if (channelCount <= 0) return (u8 *)zero;
    if (!sources) return (u8 *)zero;
    for (channel = zero; channel < channelCount; channel++)
        if (!sources[channel]) return 0;
    for (slot = 0; slot < RNA_HANDLE_COUNT; slot++)
        if (!*(s8 *)((u8 *)data_021756d8 + slot * RNA_HANDLE_SIZE)) break;
    if (slot == RNA_HANDLE_COUNT) { func_02135c8c(data_0215be68); return 0; }
    stream = (u8 *)data_021756d8 + slot * RNA_HANDLE_SIZE;
    stream[RNA_SOURCE_COUNT] = channelCount;
    stream[RNA_CHANNEL_COUNT] = *(s8 *)(stream + RNA_SOURCE_COUNT);
    for (channel = 0; channel < *(s8 *)(stream + RNA_CHANNEL_COUNT); channel++)
        *(void **)(stream + RNA_SOURCES + channel * 4) = sources[channel];
    *(u16 *)(stream + RNA_VOLUME) = 0;
    for (channel = 0; channel < channelCount; channel++) {
        s32 channelId = func_02134884();
        if (channelId == RNA_INVALID_CHANNEL) { func_02134b34(stream); return 0; }
        channelIds[channel] = channelId;
    }
    func_02114420(stream + RNA_SOUND_STREAM);
    if (!func_02114494(stream + RNA_SOUND_STREAM, channelCount, channelIds)) {
        func_02134b34(stream); return 0;
    }
    for (channel = 0; channel < channelCount; channel++) {
        void *playbackChannel = func_02135d9c(channel, bufferAddress, channelIds[channel]);
        if (!playbackChannel) { func_02134b34(stream); return 0; }
        *(void **)(stream + RNA_CHANNELS + channel * 4) = playbackChannel;
    }
    func_02135558(stream, *(s8 *)(stream + RNA_SOURCE_COUNT));
    func_02135564(stream, RNA_DEFAULT_SAMPLE_RATE);
    func_02135724(stream, 16);
    func_02135650(stream, zero);
    if (*(s8 *)(stream + RNA_CHANNEL_COUNT) == 2) {
        func_02135698(stream, zero, zero - 15);
        func_02135698(stream, 1, 15);
    } else func_02135698(stream, zero, zero);
    stream[1] = zero; stream[0] = 1;
    stream[4] = zero; stream[5] = zero; stream[6] = zero; stream[7] = zero;
    *(s32 *)(stream + RNA_FILTER_BUFFER) = zero;
    *(u16 *)(stream + RNA_FILTER_LENGTH) = zero;
    return stream;
}

/* Stop an RNA stream, release its playback channels, and destroy its sound stream. */
void func_02134b34(u8 *stream) {
    s32 channel = 0, poolSlot;
    s32 zero = 0;
    if (!stream) return;
    func_02134cb4(stream, 0, 1);
    func_02134c00(stream, 0);
    for (channel = 0; channel < *(s8 *)(stream + RNA_CHANNEL_COUNT); channel++) {
        for (poolSlot = 0; poolSlot < *(s32 *)((u8 *)data_021756d8 + RNA_POOL_CHANNEL_COUNT); poolSlot++) {
            if (((u8 *)data_021756d8)[RNA_POOL_CHANNEL_IDS + poolSlot] == *(s16 *)(*(u8 **)(stream + 4 * channel + RNA_CHANNELS) + RNA_CHANNEL_ID)) {
                ((u8 *)data_021756d8)[RNA_POOL_CHANNEL_USED + poolSlot] = zero;
                break;
            }
        }
        if (**(u16 **)(stream + 4 * channel + RNA_CHANNELS) != 0) {
            *(u32 *)(*(u8 **)(stream + 4 * channel + RNA_CHANNELS) + RNA_CHANNEL_OWNER) = zero;
            **(u16 **)(stream + 4 * channel + RNA_CHANNELS) = zero;
        }
    }
    func_021144f0(stream + RNA_SOUND_STREAM);
    stream[0] = 0;
}

extern void func_021146b8(void *);
void func_02134bf0(u8 *arg0) {
    func_021146b8(arg0 + 0x34);
}

void func_02134cb4(u8 *,s32,s32);
/* Toggle RNA playback, resetting channel output and buffered samples when enabled. */
void func_02134c00(u8 *playback, s32 enabled) {
    if (!playback) return;
    if (enabled == func_02134c94(playback)) return;
    if (enabled == 1) {
        func_02135c00();
        func_021359e4(playback);
        func_02134d50(playback);
        playback[RNA_PLAYBACK_STATE] = RNA_PLAYBACK_STARTED_STATE;
        playback[RNA_PLAYBACK_FLAGS] |= RNA_PLAYBACK_ENABLED;
        func_02135c0c();
        *(u16 *)(playback + RNA_PLAYBACK_BUFFER_READ_SAMPLE) = 0;
        *(u16 *)(playback + RNA_PLAYBACK_BUFFER_WRITE_SAMPLE) = 0;
        *(u16 *)(playback + RNA_PLAYBACK_BUFFER_BYTES) = 0;
        *(u16 *)(playback + RNA_PLAYBACK_UNK_A8) = 0;
        if (*(void **)(playback + RNA_FILTER_BUFFER))
            func_02013878(*(void **)(playback + RNA_FILTER_BUFFER), 0, *(u16 *)(playback + RNA_FILTER_LENGTH) * 2);
    } else if (enabled == 0) playback[RNA_PLAYBACK_FLAGS] ^= RNA_PLAYBACK_ENABLED;
}

/* Return whether RNA playback is enabled, or -1 for a null playback handle. */
BOOL func_02134c94(u8 *playback) {
    if (playback == NULL) {
        return -1;
    }
    return (playback[RNA_PLAYBACK_FLAGS] & RNA_PLAYBACK_ENABLED) != 0;
}

/* Pause or resume RNA playback, optionally resetting channel timing counters. */
void func_02134cb4(u8 *playback, s32 paused, s32 resetTiming) {
    if (!playback) return;
    if (resetTiming) func_02135a80(playback);
    if (paused == func_02134edc(playback)) return;
    if (paused == 1) {
        if ((playback[1] & RNA_PLAYBACK_PAUSE_BLOCKED) == RNA_PLAYBACK_PAUSE_BLOCKED) return;
        func_02134bf0(playback);
        playback[1] = (playback[1] | RNA_PLAYBACK_PAUSED) & 0xfb;
    } else if (paused == 0) {
        func_021359e4(playback);
        func_02134d50(playback);
        if (resetTiming) func_02135a80(playback);
        playback[1] ^= RNA_PLAYBACK_PAUSED;
    }
}

extern void func_02008e68(s32, void *, u32);
extern void func_021357e8(void);
extern s32 func_02114518(void *, s32, void *, u32, u32, s32, void *, void *);
extern void func_021147e8(void *, s32, u32);
extern void func_02114728(void *, s32);
extern void func_02114794(void *, s32, s32);
/* Clear RNA channel buffers and prepare PCM16 streaming with initial pan and volume. */
s32 func_02134d50(u8 *playback) {
    RnaPlaybackState *state = (void *)playback;
    s32 channelIndex;
    s32 outputChannels;
    s32 setupResult;

    if (state->unk_04 >= 1 && state->sourceCount == 1 && state->channelCount == 2) {
        outputChannels = 2;
    } else {
        outputChannels = state->sourceCount;
    }

    for (channelIndex = 0; channelIndex < outputChannels; channelIndex++) {
        u16 savedInterruptEnable;
        if (*(u16 *)state->channels[channelIndex] & RNA_CHANNEL_ACTIVE) {
            return 0;
        }
        func_02008e68(0, *(void **)(state->channels[channelIndex] + 4), *(u16 *)(state->channels[channelIndex] + 0x18));
        savedInterruptEnable = *(volatile u16 *)0x04000208;
        *(volatile u16 *)0x04000208 = 0;
        *(u16 *)(state->channels[channelIndex] + 0x1a) = 0;
        *(u16 *)(state->channels[channelIndex] + 0x1e) = RNA_RING_BUFFER_BYTES;
        *(u16 *)(state->channels[channelIndex] + 0x1c) = 0;
        *(u32 *)(state->channels[channelIndex] + 0xc) = 0;
        *(u32 *)(state->channels[channelIndex] + 0x10) = 0;
        *(u16 *)(state->channels[channelIndex]) &= RNA_CHANNEL_RESET_MASK;
        (void)*(volatile u16 *)0x04000208;
        *(volatile u16 *)0x04000208 = savedInterruptEnable;
    }

    {
        u8 *firstChannel = state->channels[0];
        setupResult = func_02114518(
            state->soundStream,
            1,
            *(void **)(firstChannel + 4),
            *(u16 *)(firstChannel + 0x18) * state->channelCount,
            *(u32 *)(firstChannel + 8),
            *(s16 *)(firstChannel + 0x2c),
            (void *)func_021357e8,
            state
        );
    }

    for (channelIndex = 0; channelIndex < outputChannels; channelIndex++) {
        func_021147e8(state->soundStream, channelIndex, *(u16 *)(state->channels[channelIndex] + 0x20));
        func_02114728(state->soundStream, state->volume);
        func_02114794(state->soundStream, channelIndex, 0);
        *(u16 *)(state->channels[channelIndex] + 0x2a) = 0;
        *(u16 *)(state->channels[channelIndex]) |= RNA_CHANNEL_ACTIVE;
    }

    return setupResult;
}

