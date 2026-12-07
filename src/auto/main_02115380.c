/* 35 functions from 0x02115380 to 0x02116350 (main), found by ds-decomp. */
#include "common.h"
typedef struct { void *base; u16 ids[4]; } Entry021157d0;
typedef struct { u8 header[0x38]; u32 count; } Header_0216cad4;
extern Header_0216cad4 data_0216cad4;
extern u32 data_0216cad0[1];
extern void func_02115df0(void *,s32,s32,s32);
extern void func_02009008(void *,void *,u32);
extern void func_02008f74(void *,s32,u32);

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

/* Run all scoped allocation cleanup callbacks, reset the heap, and create a fresh group. */
void func_02115380(void *heap) {
    void *group;
    BOOL ranCleanup = FALSE;
    group = func_02116970((u8 *)heap + SCOPED_HEAP_GROUPS, NULL);
    while (group != NULL) {
        void *allocation = func_02116970(group, NULL);
        while (allocation != NULL) {
            void (*cleanup)(void *, u32, u32, u32) = *(void (**)(void *, u32, u32, u32))((u8 *)allocation + SCOPED_ALLOCATION_CLEANUP);
            if (cleanup != NULL) {
                cleanup((u8 *)allocation + SCOPED_ALLOCATION_PAYLOAD, *(u32 *)((u8 *)allocation + SCOPED_ALLOCATION_SIZE), *(u32 *)((u8 *)allocation + SCOPED_ALLOCATION_CLEANUP_ARG1), *(u32 *)((u8 *)allocation + SCOPED_ALLOCATION_CLEANUP_ARG2));
                ranCleanup = TRUE;
            }
            allocation = func_02116970(group, allocation);
        }
        linked_list_remove((u8 *)heap + SCOPED_HEAP_GROUPS, group);
        group = func_02116970((u8 *)heap + SCOPED_HEAP_GROUPS, NULL);
    }
    func_02117250(*(void **)heap, 3);
    if (ranCleanup) {
        func_0211566c();
    }
    func_02115630(heap);
}

void *func_0211543c(void *heap, u32 size, void *cleanup, u32 cleanupArg1, u32 cleanupArg2) {
    /* Allocate a 32-byte-aligned payload and register its cleanup in the current heap group. */
    void *allocation = func_0211721c(*(void **)heap, ((size + 0x1f) & ~0x1f) + SCOPED_ALLOCATION_PAYLOAD, 0x20);
    void *group;
    if (allocation == NULL) {
        return NULL;
    }
    group = func_02116970((u8 *)heap + SCOPED_HEAP_GROUPS, NULL);
    *(u32 *)((u8 *)allocation + SCOPED_ALLOCATION_SIZE) = size;
    *(void **)((u8 *)allocation + SCOPED_ALLOCATION_CLEANUP) = cleanup;
    *(u32 *)((u8 *)allocation + SCOPED_ALLOCATION_CLEANUP_ARG1) = cleanupArg1;
    *(u32 *)((u8 *)allocation + SCOPED_ALLOCATION_CLEANUP_ARG2) = cleanupArg2;
    func_021167f0(group, allocation);
    return (u8 *)allocation + SCOPED_ALLOCATION_PAYLOAD;
}

/* Save the current heap group and begin a new one, rolling back if allocation fails. */
s32 func_021154a4(void *heap) {
    s32 zero;
    if (!func_021172b4(*(void **)heap, *(u16 *)((u8 *)heap + SCOPED_HEAP_GROUP_COUNT))) return -1;
    if (func_02115630(heap) != 0) return *(u16 *)((u8 *)heap + SCOPED_HEAP_GROUP_COUNT) - 1;
    zero = 0;
    func_02117304(*(void **)heap, zero);
    return zero - 1;
}

/* Run cleanup callbacks for newer allocation groups and restore the saved heap state. */
void func_021154f4(void *heap, s32 groupId) {
    void *group;
    BOOL ranCleanup;
    void *allocation = NULL;
    ranCleanup = FALSE;
    if (groupId == 0) { func_02115380(heap); return; }
    while (groupId < *(u16 *)((u8 *)heap + SCOPED_HEAP_GROUP_COUNT)) {
        group = func_02116970((u8 *)heap + SCOPED_HEAP_GROUPS, NULL);
        allocation = func_02116970(group, allocation);
        while (allocation != NULL) {
            void (*cleanup)(void *, u32, u32, u32) = *(void (**)(void *, u32, u32, u32))((u8 *)allocation + SCOPED_ALLOCATION_CLEANUP);
            if (cleanup != NULL) {
                cleanup((u8 *)allocation + SCOPED_ALLOCATION_PAYLOAD, *(u32 *)((u8 *)allocation + SCOPED_ALLOCATION_SIZE), *(u32 *)((u8 *)allocation + SCOPED_ALLOCATION_CLEANUP_ARG1), *(u32 *)((u8 *)allocation + SCOPED_ALLOCATION_CLEANUP_ARG2));
                ranCleanup = TRUE;
            }
            allocation = func_02116970(group, allocation);
        }
        linked_list_remove((u8 *)heap + SCOPED_HEAP_GROUPS, group);
    }
    func_02117304(*(void **)heap, groupId);
    if (ranCleanup) func_0211566c();
    func_021172b4(*(void **)heap, *(u16 *)((u8 *)heap + SCOPED_HEAP_GROUP_COUNT));
    func_02115630(heap);
}

/* Return the largest aligned payload that fits after its scoped allocation header. */
u32 func_021155c8(void *heap) {
    u32 freeBytes = func_0211727c(*(void **)heap, 0x20);
    if (freeBytes < 0x20) {
        return 0;
    }
    return (freeBytes - SCOPED_ALLOCATION_PAYLOAD) & ~0x1f;
}

void func_021155ec(void *arg0) {
    func_021167ac(arg0, NULL);
}

/* Initialize a scoped heap's group list and allocate its first group. */
s32 func_021155fc(void *heap, void *backingHeap) {
    func_021167ac((u8 *)heap + SCOPED_HEAP_GROUPS, (void *)0xc);
    *(void **)heap = backingHeap;
    return func_02115630(heap) != 0;
}

s32 func_02115630(void *heap) {
    /* Allocate an empty allocation group and append it to the scoped heap. */
    void *group = func_0211721c(*(void **)heap, 0x14, 4);
    if (group == NULL) {
        return 0;
    }
    func_021155ec(group);
    func_021167f0((u8 *)heap + SCOPED_HEAP_GROUPS, group);
    return 1;
}

void func_0211566c(void) {
    /* Flush pending sound commands and wait for that batch to finish on ARM7. */
    u32 commandTag = func_02009d2c();
    func_02009b24(SOUND_COMMAND_BLOCK);
    func_02009cc0(commandTag);
}

extern u32 func_02009d2c(void);
extern void func_02009b24(s32);
extern void func_02009cc0(u32);
extern u8 *func_02114f80(void *);
extern u8 *func_02114fe4(void *);
extern s32 func_021157d0(u16, u32, void *, s32, void *);
extern void *func_02115a38(void *, void *, s32);
extern void *func_02115aa4(void *, void *, s32);
extern s32 func_02115770(void *, u32, void *, s32, void **);
/* Load and cache a sequence archive in the supplied sound heap, reporting success. */
BOOL func_0211568c(void *sequenceArchiveId, void *soundHeap) {
    return func_02115770(sequenceArchiveId, SOUND_LOAD_ALL_FLAGS, soundHeap, SOUND_LOAD_CACHE_ARCHIVE, NULL) == RESOURCE_LOAD_OK;
}

/* Load and cache a resource group with all load flags, returning whether it succeeded. */
BOOL func_021156bc(u16 groupId, void *loadContext) {
    return func_021157d0(groupId, 0xff, loadContext, 1, NULL) == 0;
}

/* Resolve a resource's group dependencies, then load or retrieve the resource itself. */
s32 func_021156ec(void *resourceId, u32 loadFlags, void *loadContext, s32 cacheResource, void **outResource) {
    u8 *entry = func_02114f80(resourceId);
    s32 result;
    void *resource;
    if (entry == NULL) {
        return RESOURCE_LOAD_ENTRY_MISSING;
    }
    result = func_021157d0(*(u16 *)(entry + RESOURCE_ENTRY_GROUP_ID), loadFlags, loadContext, cacheResource, NULL);
    if (result != 0) {
        return result;
    }
    if ((loadFlags & RESOURCE_LOAD_SELF) != 0) {
        resource = func_02115a38(*(void **)entry, loadContext, cacheResource);
        if (resource == NULL) {
            return RESOURCE_LOAD_SELF_FAILED;
        }
    } else {
        resource = func_02115264(*(void **)entry);
    }
    if (outResource != NULL) {
        *outResource = resource;
    }
    return RESOURCE_LOAD_OK;
}

/* Resolve a sequence archive, loading its file into the sound heap when requested. */
s32 func_02115770(void *sequenceArchiveId, u32 loadFlags, void *soundHeap, s32 cacheArchive, void **outSequenceArchive) {
    u8 *entry = func_02114fe4(sequenceArchiveId);
    void *sequenceArchive;
    if (entry == NULL) {
        return SOUND_LOAD_SEQUENCE_ARCHIVE_MISSING;
    }
    if ((loadFlags & SOUND_LOAD_SEQUENCE_ARCHIVE) != 0) {
        sequenceArchive = func_02115aa4(*(void **)entry, soundHeap, cacheArchive);
        if (sequenceArchive == NULL) {
            return SOUND_LOAD_SEQUENCE_ARCHIVE_FAILED;
        }
    } else {
        sequenceArchive = func_02115264(*(void **)entry);
    }
    if (outSequenceArchive != NULL) {
        *outSequenceArchive = sequenceArchive;
    }
    return RESOURCE_LOAD_OK;
}

u8 *func_02115048(u16);
void *func_02115b10(void *, void *, s32);
s32 func_02115910(void *,u32,void *,s32,void **);
s32 func_02115f20(s32,void *,u16,s32,s32);
void func_0200a178(void *,s32,void *);
/* Resolve a resource group, load its four optional children, and attach them to the base resource. */
s32 func_021157d0(u16 groupId, u32 loadFlags, void *loadContext, s32 cacheResource, void *outResource) {
    u8 *childEntry;
    Entry021157d0 *group;
    void *resource;
    s32 childSlot;
    group=(Entry021157d0 *)func_02115048(groupId);
    if(!group) return 4;
    if(loadFlags&RESOURCE_GROUP_LOAD_BASE) {
        resource=func_02115b10(group->base,loadContext,cacheResource);
        if(!resource) return 8;
    } else resource=func_02115264(group->base);
    for(childSlot=0;childSlot<RESOURCE_GROUP_CHILD_COUNT;childSlot++) {
        void *childResource;
        s32 result;
        if(group->ids[childSlot]==RESOURCE_GROUP_NO_CHILD) continue;
        childEntry=func_021150ac((void *)(u32)group->ids[childSlot]);
        if(!childEntry) return 5;
        result=func_02115910((void *)(u32)group->ids[childSlot],loadFlags,loadContext,cacheResource,&childResource);
        if(result) return result;
        if(((*(u32 *)childEntry>>24)&1) && (loadFlags&RESOURCE_GROUP_LOAD_CHILDREN)) {
            if(!((s32 (*)(s32,void *,s32,s32,s32))func_02115f20)((s32)childResource,resource,childSlot,(*(volatile u32 *)childEntry<<8)>>8,(s32)loadContext)) return 9;
        }
        if(resource && childResource) func_0200a178(resource,childSlot,childResource);
    }
    if(outResource) *(void **)outResource=resource;
    return 0;
}

#pragma opt_peephole off
/* Resolve a wave archive, loading it into the sound heap when requested. */
s32 func_02115910(void *waveArchiveId, u32 loadFlags, void *soundHeap, s32 cacheArchive, void **outWaveArchive)
{
  typedef struct {
    u32 fileId : 24;
    u32 flags : 8;
  } WaveArchiveInfo;
  WaveArchiveInfo *info = (WaveArchiveInfo *)func_021150ac(waveArchiveId);
  void *waveArchive;
  if (!info)
  {
    return 5;
  }
  if (loadFlags & 4)
  {
    if (info->flags & 1)
    {
      waveArchive = func_02115be8((void *)info->fileId, soundHeap, cacheArchive);
    }
    else
    {
      waveArchive = func_02115b7c((void *)info->fileId, soundHeap, cacheArchive);
    }
    if (!waveArchive)
    {
      return 9;
    }
  }
  else
  {
    waveArchive = func_02115264((void *)info->fileId);
  }
  if (outWaveArchive)
  {
    *outWaveArchive = waveArchive;
  }
  return 0;
}
/* Load a complete sound-archive file into a scoped heap and flush its data cache lines. */
void *func_02115994(void *fileId, void *cleanup, void *cleanupArg1, void *cleanupArg2, void *heap) {
    void *fileSize = func_02115174(fileId);
    void *buffer;
    if (!fileSize) return NULL;
    if (!heap) return NULL;
    buffer = func_0211543c(heap, (u32)fileSize + SCOPED_ALLOCATION_PAYLOAD, cleanup, (u32)cleanupArg1, (u32)cleanupArg2);
    if (!buffer) return NULL;
    if (fileSize != func_0211519c(fileId, buffer, fileSize, NULL)) return NULL;
    func_02006da8(buffer, fileSize);
    return buffer;
}

extern void *func_02115264(void *);
extern void *func_02114f70(void);
extern void *func_02115994(void *, void *, void *, void *, void *);
extern void func_0211528c(void *, void *);
extern void func_02115d68(void *, s32, s32, s32);
extern u32 func_0211727c(void *, u32);
/* Reuse a loaded archive file or load it into the heap, optionally caching it in the archive. */
void *func_02115a38(void *fileID, void *heap, s32 cacheFile) {
    void *fileData = func_02115264(fileID);
    if (fileData == NULL) {
        fileData = func_02115994(fileID, func_02115d68, cacheFile != 0 ? func_02114f70() : NULL, fileID, heap);
        if (cacheFile != 0 && fileData != NULL) {
            func_0211528c(fileID, fileData);
        }
    }
    return fileData;
}

/* Reuse cached archive file data or load it into the heap and optionally register it for reuse. */
void *func_02115aa4(void *fileID, void *heap, s32 cacheFile) {
    void *fileData = func_02115264(fileID);
    if (fileData == NULL) {
        fileData = func_02115994(fileID, func_02115d68, cacheFile != 0 ? func_02114f70() : NULL, fileID, heap);
        if (cacheFile != 0 && fileData != NULL) {
            func_0211528c(fileID, fileData);
        }
    }
    return fileData;
}

extern void func_02115d90(void *, s32, s32, s32);
extern void func_02115d10(void *, s32, s32);
extern void func_02009740(void *, void *);
extern void func_0200a248(void *);
extern u8 *func_021150ac(void *);
extern void *func_02115be8(void *, void *, s32);
extern u8 *func_02115174(void *);
extern void *func_0211519c(void *, void *, void *, void *);
extern void func_02006da8(void *, void *);
/* Reuse or load a sound bank file, installing bank cleanup and optionally caching the data. */
void *func_02115b10(void *fileID, void *heap, s32 cacheFile) {
    void *fileData = func_02115264(fileID);
    if (fileData == NULL) {
        fileData = func_02115994(fileID, func_02115d90, cacheFile != 0 ? func_02114f70() : NULL, fileID, heap);
        if (cacheFile != 0 && fileData != NULL) {
            func_0211528c(fileID, fileData);
        }
    }
    return fileData;
}

extern void func_02115dc0(void *, s32, s32, s32);
/* Reuse or load a wave archive into the sound heap, optionally caching it in the sound archive. */
void *func_02115b7c(void *fileId, void *soundHeap, s32 cacheArchive) {
    void *waveArchive = func_02115264(fileId);
    if (waveArchive == NULL) {
        waveArchive = func_02115994(fileId, func_02115dc0, cacheArchive != 0 ? func_02114f70() : NULL, fileId, soundHeap);
        if (cacheArchive != 0 && waveArchive != NULL) {
            func_0211528c(fileId, waveArchive);
        }
    }
    return waveArchive;
}

#pragma optimization_level 2
#pragma opt_common_subs off
/* Load a wave archive's header and offset table, preserving file offsets for deferred wave loads. */
void *func_02115be8(void *fileId, void *soundHeap, s32 cacheArchive) {
    u32 totalTableBytes; u8 *waveArchive = func_02115264(fileId); u32 tableBytes; void *archiveContext;
    if (!waveArchive) {
        archiveContext = 0;
        if ((s32)func_0211519c(fileId, (void *)(data_0216cad0 + 1), (void *)SOUND_WAVE_ARCHIVE_HEADER_SIZE, 0) != SOUND_WAVE_ARCHIVE_HEADER_SIZE) return 0;
        { u32 *header = (u32 *)&data_0216cad4; tableBytes = header[SOUND_WAVE_ARCHIVE_COUNT_WORD] * SOUND_WAVE_ARCHIVE_OFFSET_SIZE; } totalTableBytes = tableBytes * 2;
        if (!soundHeap) return 0;
        if (cacheArchive) archiveContext = func_02114f70();
        waveArchive = func_0211543c(soundHeap, totalTableBytes + SOUND_WAVE_ARCHIVE_ALLOCATION_OVERHEAD, func_02115df0, (u32)archiveContext, (u32)fileId);
        if (!waveArchive) return 0;
        { s32 bytesRead = (s32)func_0211519c(fileId, waveArchive, (void *)(tableBytes + SOUND_WAVE_ARCHIVE_HEADER_SIZE), 0); if (bytesRead != (s32)tableBytes + SOUND_WAVE_ARCHIVE_HEADER_SIZE) return 0; }
        func_02009008(waveArchive + SOUND_WAVE_ARCHIVE_HEADER_SIZE, waveArchive + SOUND_WAVE_ARCHIVE_HEADER_SIZE + *(u32 *)(waveArchive + SOUND_WAVE_ARCHIVE_COUNT) * SOUND_WAVE_ARCHIVE_OFFSET_SIZE, tableBytes);
        func_02008f74(waveArchive + SOUND_WAVE_ARCHIVE_HEADER_SIZE, 0, tableBytes);
        func_02006da8(waveArchive, (void *)(totalTableBytes + SOUND_WAVE_ARCHIVE_HEADER_SIZE));
        if (cacheArchive) func_0211528c(fileId, waveArchive);
    }
    return waveArchive;
}
#pragma opt_common_subs on
#pragma optimization_level reset
/* Clear a matching cached sound file under its archive context with interrupts disabled. */
void func_02115d10(void *fileData, s32 archiveContext, s32 fileId)
{
    void *previousArchiveContext;
    void *interruptState;
    if (archiveContext == 0)
    {
        return;
    }
    interruptState = func_02008128();
    previousArchiveContext = func_02114f58((void *) archiveContext);
    if (fileData == func_02115264((void *) fileId))
    {
        func_0211528c((void *) fileId, NULL);
    }
    func_02114f58(previousArchiveContext);
    func_0200813c(interruptState);
}
#pragma peephole on
/* Clear the cached archive file and invalidate sequences using its memory. */
void func_02115d68(void *fileData, s32 byteCount, s32 archiveContext, s32 fileId) {
    func_02115d10(fileData, archiveContext, fileId);
    func_02009720(fileData, (u8 *)fileData + byteCount);
}

void func_02115d90(void *bankData, s32 byteCount, s32 archiveContext, s32 fileId) {
    /* Detach the bank file from its archive, invalidate its sound data, and unlink wave archives. */
    func_02115d10(bankData, archiveContext, fileId);
    func_02009740(bankData, (u8 *)bankData + byteCount);
    func_0200a248(bankData);
}

/* Detach a wave archive from its file cache, invalidate its sound range and clear bank links. */
void func_02115dc0(void *waveArchive, s32 byteCount, s32 archiveContext, s32 fileId) {
    func_02115d10(waveArchive, archiveContext, fileId);
    func_02009760(waveArchive, (u8 *)waveArchive + byteCount);
    func_0200a2e0(waveArchive);
}

/* Clear the cached wave archive and detach its links from sound banks. */
void func_02115df0(void *waveArchive, s32 unusedByteCount, s32 archiveContext, s32 fileId) {
    func_02115d10(waveArchive, archiveContext, fileId);
    func_0200a2e0(waveArchive);
}

#pragma opt_propagation off
