/* 35 functions from 0x02115380 to 0x02116350 (main), found by ds-decomp. */
#include "common.h"
typedef struct { void *base; u16 ids[4]; } Entry021157d0;
typedef struct { u8 header[0x38]; u32 count; } Header_0216cad4;
extern Header_0216cad4 data_0216cad4;
extern void func_02115df0(void *,s32,s32,s32);
extern void func_02009008(void *,void *,u32);
extern void func_02008f74(void *,s32,u32);
extern void func_02115e10(s32,s32,void *,s32);

extern s32 func_02116140(u32, u8, u16, u8, void *, u32);
extern void *func_021166c8(void *, u32);
extern s32 func_02116244(u32, u8, u16, u8, void *, void *, u32, u32);

typedef union UnkBits24 {
    u32 all;
    u32 bits : 24;
} UnkBits24;

extern void func_02115d90(void *, s32, s32, s32);
extern void func_02115d10(void *, s32, s32);
extern void func_02009740(void *, void *);
extern void func_0200a248(void *);
extern u8 *func_021150ac(void *);
extern void *func_02115be8(void *, void *, s32);
extern void *func_02115b7c(void *, void *, s32);
extern u8 *func_02115174(void *);
extern void *func_0211519c(void *, void *, void *, void *);
extern void func_02006da8(void *, void *);
extern u32 func_02008128(void);
extern void func_0200813c(u32);
extern void *func_02114f58(void *);

extern void func_021167ac(void *, void *);
extern void *func_02116970(void *, void *);
extern void linked_list_remove(void *, void *);
extern void func_02117250(void *, s32);
extern void func_0211566c(void);
extern void func_02115d10(void *, s32, s32);
extern void func_02009720(void *, void *);
extern void func_02009760(void *, void *);
extern void func_0200a2e0(void *);
extern u32 func_02009d2c(void);
extern void func_02009b24(s32);
extern void func_02009cc0(u32);
extern u8 *func_02114f80(void *);
extern u8 *func_02114fe4(void *);
extern s32 func_021157d0(u16, u32, void *, s32, void *);
extern void *func_02115a38(void *, void *, s32);
extern void *func_02115aa4(void *, void *, s32);
extern void *func_02115264(void *);
extern s32 func_02115770(void *, u32, void *, s32, void **);
extern s32 func_02115630(void *);
extern void *func_0211721c(void *, u32, u32);
extern void func_021167f0(void *, void *);
extern s32 func_021172b4(void *, u16);
extern void func_02117304(void *, u32);
extern u32 func_0211727c(void *, u32);

typedef struct {
    u8 pad[0x118];
    s32 flag : 1;
    u8 pad2[0x60];
} Unk_0216cb40;

extern Unk_0216cb40 data_0216cb40[4];
extern void func_02116488(Unk_0216cb40 *, s32);
extern s32 func_0200a530(void *, s32);
extern void func_0200a4fc(void *, s32, s32);
extern void func_0200a328(void *);
extern s32 func_0200a348(void *, void *, void *);
extern s32 func_02115e58(s32, u16, s32, s32);
extern void *func_02114f70(void);
extern void *func_02115110(s32);
extern void func_02113a9c(s32, u8);
extern void func_02113abc(s32, u16);
extern s32 func_02113ad4(s32, void *, void *);

extern u32 func_02009d2c(void);
extern void func_02009b24(s32);
extern void func_02009cc0(u32);
extern u8 *func_02114f80(void *);
extern u8 *func_02114fe4(void *);
extern s32 func_021157d0(u16, u32, void *, s32, void *);
extern void *func_02115a38(void *, void *, s32);
extern void *func_02115aa4(void *, void *, s32);
extern s32 func_02115770(void *, u32, void *, s32, void **);

u8 *func_02115048(u16);
void *func_02115b10(void *, void *, s32);
s32 func_02115910(void *,u32,void *,s32,void **);
s32 func_02115f20(s32,void *,u16,s32,s32);
void func_0200a178(void *,s32,void *);

#pragma opt_peephole off

extern void *func_02115264(void *);
extern void *func_02114f70(void);
extern void *func_02115994(void *, void *, void *, void *, void *);
extern void func_0211528c(void *, void *);
extern void func_02115d68(void *, s32, s32, s32);
extern u32 func_0211727c(void *, u32);

extern void func_02115d90(void *, s32, s32, s32);
extern void func_02115d10(void *, s32, s32);
extern void func_02009740(void *, void *);
extern void func_0200a248(void *);
extern u8 *func_021150ac(void *);
extern void *func_02115be8(void *, void *, s32);
extern u8 *func_02115174(void *);
extern void *func_0211519c(void *, void *, void *, void *);
extern void func_02006da8(void *, void *);

extern void func_02115dc0(void *, s32, s32, s32);

#pragma optimization_level 2
#pragma opt_common_subs off

#pragma opt_common_subs on
#pragma optimization_level reset

#pragma peephole on

#pragma opt_propagation off

#pragma opt_propagation reset
extern s32 func_0200a4f4(void *);

/* Load one uncached wave archive entry into a managed buffer and publish its pointer. */
s32 func_02115e58(s32 waveArchive, u16 waveIndex, s32 fileId, s32 loadContext) {
    u8 *archive = (u8 *)waveArchive;
    u32 waveCount;
    u8 *offsetEntry;
    u32 fileOffset;
    s32 byteCount;
    void *buffer;

    if (func_0200a530((void *)waveArchive, waveIndex) != 0) {
        return 1;
    }
    waveCount = func_0200a4f4((void *)waveArchive);
    offsetEntry = (u8 *)waveArchive + (*(u32 *)((u8 *)waveArchive + WAVE_ARCHIVE_WAVE_COUNT) + waveIndex) * 4;
    fileOffset = *(u32 *)(offsetEntry + WAVE_ARCHIVE_TABLE);
    if (waveIndex < waveCount - 1) {
        byteCount = *(u32 *)(offsetEntry + WAVE_ARCHIVE_NEXT_TABLE_WORD) - fileOffset;
    } else {
        byteCount = *(u32 *)((u8 *)waveArchive + WAVE_ARCHIVE_FILE_SIZE) - fileOffset;
    }
    if (loadContext == 0) {
        return 0;
    }
    buffer = func_0211543c((void *)loadContext, byteCount + WAVE_ARCHIVE_LOAD_PADDING, (void *)func_02115e10, waveArchive, waveIndex);
    if (buffer == NULL) {
        return 0;
    }
    if ((s32)func_0211519c((void *)fileId, buffer, (void *)byteCount, (void *)fileOffset) != byteCount) {
        return 0;
    }
    func_02006da8(buffer, (void *)byteCount);
    func_0200a4fc((void *)waveArchive, waveIndex, buffer);
    return 1;
}

s32 func_02115f20(s32 waveArchive, void *instrumentBank, u16 archiveSlot, s32 fileId, s32 loadContext) {
    /* Load the PCM waves referenced by instruments using the requested archive slot. */
    u8 instrument[SOUND_INSTRUMENT_RECORD_BYTES];
    u32 iterator[2];
    u32 initialIterator[2];
    u32 *iteratorState;
    func_0200a328(initialIterator);
    iterator[0] = initialIterator[0]; iterator[1] = initialIterator[1];
    iteratorState = iterator;
    if (!instrumentBank) return 0;
    while (func_0200a348(instrumentBank, instrument, iteratorState)) {
        if (instrument[0] == SOUND_INSTRUMENT_PCM && archiveSlot == *(u16 *)(instrument + SOUND_INSTRUMENT_ARCHIVE_SLOT)) {
            if (!func_02115e58(waveArchive, *(u16 *)(instrument + SOUND_INSTRUMENT_WAVE_INDEX), fileId, loadContext)) return 0;
        }
    }
    return 1;
}

s32 func_02115fe0(void *heap) {
    /* Configure the 32 sound players and allocate their requested instance pools. */
    s32 playerIndex;
    u8 *playerInfo;
    s32 instanceIndex;
    func_02114f70();
    for (playerIndex = 0; playerIndex < 32; playerIndex++) {
        playerInfo = (u8 *)func_02115110(playerIndex);
        if (!playerInfo) continue;
        func_02113a9c(playerIndex, playerInfo[0]);
        func_02113abc(playerIndex, *(u16 *)(playerInfo + 2));
        if (*(u32 *)(playerInfo + 4) && heap) {
            for (instanceIndex = 0; instanceIndex < playerInfo[0]; instanceIndex++) {
                if (!func_02113ad4(playerIndex, heap, *(void **)(playerInfo + 4))) return 0;
            }
        }
    }
    return 1;
}

s32 func_02116078(u32 handleAddress, u32 sequenceId) {
    /* Start an archive sequence using its player, bank, and priority metadata. */
    u8 *sequenceInfo = func_02114f80((void *)sequenceId);
    if (sequenceInfo == NULL) return 0;
    return func_02116140(handleAddress, sequenceInfo[9], *(u16 *)(sequenceInfo + 4), sequenceInfo[8], sequenceInfo, sequenceId);
}

s32 func_021160c0(u32 handleAddress, u32 archiveId, u32 entryId) {
    /* Resolve an archived sound sequence and start playback using its entry metadata. */
    u8 *archiveMetadata = func_02114fe4((void *)archiveId);
    if (archiveMetadata == NULL) return 0;
    void *archive = func_02115264(*(void **)archiveMetadata);
    if (archive == NULL) return 0;
    u8 *entry = func_021166c8(archive, entryId);
    if (entry == NULL) return 0;
    return func_02116244(handleAddress, entry[9], *(u16 *)(entry + 4), entry[8], entry, archive, archiveId, entryId);
}

extern void *func_02113fc0(u32,u8,u8);
extern void *func_02114108(u8,void *);
extern void func_0211405c(void *);
extern void func_02114068(void *,void *,u32,u32);
extern void func_02113cfc(u32,u8);
extern void func_02113d3c(u32,u8);
extern void func_02113d5c(u32,u32);
/* Allocate playback state, load its resource group and sequence, and apply metadata. */
s32 func_02116140(u32 handleAddress, u8 playerIndex, u16 groupId, u8 priority, void *metadataPointer, u32 sequenceId) {
    u8 *sequenceData;
    u32 groupResource;
    u8 *metadata = metadataPointer;
    void *playback = func_02113fc0(handleAddress, playerIndex, priority);
    void *loadContext;
    if (!playback) return 0;
    loadContext = func_02114108(playerIndex, playback);
    if (func_021157d0(groupId, RESOURCE_GROUP_LOAD_BASE | RESOURCE_GROUP_LOAD_CHILDREN, loadContext, 0, &groupResource)) { func_0211405c(playback); return 0; }
    if (func_021156ec(sequenceId, 1, loadContext, 0, (void **)&sequenceData)) { func_0211405c(playback); return 0; }
    func_02114068(playback, sequenceData + *(u32 *)(sequenceData + 0x18), 0, groupResource);
    func_02113cfc(handleAddress, metadata[6]); func_02113d3c(handleAddress, metadata[7]); func_02113d5c(handleAddress, sequenceId);
    return 1;
}

