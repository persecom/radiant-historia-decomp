/* 38 functions from 0x02136E94 to 0x02137E58 (main), found by ds-decomp. */
#include "common.h"
extern u8 data_0215c490[],data_0215c49c[],data_0215c4b8[],data_0215c4c4[],data_0215c4e4[],data_0215c4f0[];
extern u8 data_0215c3c4[],data_0215c3d0[],data_0215c3ec[],data_0215c3f8[],data_0215c418[],data_0215c424[];
extern u8 data_0215c138[], data_0215c144[], data_0215c160[], data_0215c16c[];
extern u8 data_0215c508[], data_0215c514[], data_0215c530[], data_0215c53c[];
extern u8 data_0215c090[12], data_0215c09c[28], data_0215c0b8[12], data_0215c0c4[32];

extern u8 data_0215c214[12];
extern u8 data_0215c0e4[12];
extern u8 data_0215c0f0[28];
extern u8 data_0215c10c[12];
extern u8 data_0215c118[32];
extern u8 data_0215c18c[12];
extern u8 data_0215c198[28];
extern u8 data_0215c1b4[12];
extern u8 data_0215c1c0[32];
extern s32 func_021369c0(void *);
extern void func_021369e0(void *, void *);
extern s32 func_02137190(u8 *, s32, s32, s32 *);
extern void func_02136958(void);
extern u8 data_02145b08[64];
extern void *data_0215c1e0;
extern s32 data_02175d3c;
extern u32 data_02175d40[0x18][0x12];
extern u8 data_0215c1e4[48];
extern u8 data_02145af8[16];
extern void func_021372c0(void);
extern void func_02137330(void);
extern void func_021375e0(void *);

typedef struct {
    u32 data[432];
} Block_02175d40;

extern u8 data_0215c55c[12];
extern u8 data_0215c568[28];
extern u8 data_0215c584[12];
extern u8 data_0215c590[32];
extern u8 data_0215c5b0[12];
extern u8 data_0215c5bc[28];
extern u8 data_0215c5d8[12];
extern u8 data_0215c5e4[32];

extern void func_021378d8();
extern void func_02137250(void *, void *);
extern void *func_02013858(void *, void *, s32);
extern u8 data_0215c43c[], data_0215c448[], data_0215c464[], data_0215c470[];
extern void func_021369a8(void);
extern void func_02137470(void *);
extern void func_02013878(void *, s32, u32);
extern u8 data_0215c2c8[12];
extern u8 data_0215c2d4[28];
extern u8 data_0215c2f0[12];
extern u8 data_0215c2fc[32];
extern u8 data_0215c220[12];
extern u8 data_0215c22c[28];
extern u8 data_0215c248[12];
extern u8 data_0215c254[32];
extern u8 data_0215c31c[12];
extern u8 data_0215c328[28];
extern u8 data_0215c344[12];
extern u8 data_0215c350[32];
extern u8 data_0215c370[12];
extern u8 data_0215c37c[28];
extern u8 data_0215c398[12];
extern u8 data_0215c3a4[32];
extern void func_021369b4(void);
extern void func_02136f8c(u32, u32, u32);
void func_02136e94(u8 *buffer, s32 mode, s32 requestedBytes, u32 *chunk) {
    /* Reserve a contiguous read chunk and advance the stream buffer's read offset. */
    if (buffer == NULL) { func_021369e0(data_0215c090, data_0215c09c); return; }
    if (*(u32 *)(buffer + STREAM_CHUNK_VALID) == 0) { func_021369e0(data_0215c0b8, data_0215c0c4); return; }
    if (mode == 0) { chunk[1] = 0; chunk[0] = 0; }
    else if (mode == 1) {
        s32 availableBytes = *(s32 *)(buffer + STREAM_CHUNK_AVAILABLE);
        if (availableBytes >= requestedBytes) availableBytes = requestedBytes;
        chunk[1] = availableBytes;
        chunk[0] = *(u32 *)(buffer + STREAM_CHUNK_BASE) + *(u32 *)(buffer + STREAM_CHUNK_OFFSET);
        *(u32 *)(buffer + STREAM_CHUNK_OFFSET) += availableBytes;
        *(u32 *)(buffer + STREAM_CHUNK_AVAILABLE) -= chunk[1];
    } else {
        chunk[1] = 0; chunk[0] = 0;
        if (*(u32 *)(buffer + STREAM_CHUNK_ERROR_CALLBACK) != 0)
            ((void (*)(u32, s32))(*(u32 *)(buffer + STREAM_CHUNK_ERROR_CALLBACK)))(*(u32 *)(buffer + STREAM_CHUNK_ERROR_CONTEXT), STREAM_CHUNK_INVALID_MODE);
    }
}

/* Validate a completed memory-stream chunk through the stream's locking hooks. */
void func_02136f60(u32 bufferAddress, u32 mode, u32 chunkAddress) {
    func_021369a8();
    func_02136f8c(bufferAddress, mode, chunkAddress);
    func_021369b4();
}

/* Validate a completed stream chunk and clear it with an error callback for unsupported modes. */
void func_02136f8c(u32 bufferAddress, u32 mode, u32 chunkAddress) {
    u8 *buffer = (u8 *)bufferAddress;
    s32 *chunk = (s32 *)chunkAddress;
    if (buffer == NULL) {
        func_021369e0(data_0215c0e4, data_0215c0f0);
        return;
    }
    if (*(u32 *)(buffer + STREAM_CHUNK_VALID) == 0) {
        func_021369e0(data_0215c10c, data_0215c118);
        return;
    }
    if (chunk[1] <= 0) {
        return;
    }
    if (chunk[0] != 0 && mode != 0 && mode != 1) {
        chunk[1] = 0;
        chunk[0] = 0;
        if (*(u32 *)(buffer + STREAM_CHUNK_ERROR_CALLBACK) != 0) {
            ((void (*)(u32, s32))(*(u32 *)(buffer + STREAM_CHUNK_ERROR_CALLBACK)))(*(u32 *)(buffer + STREAM_CHUNK_ERROR_CONTEXT), STREAM_CHUNK_INVALID_MODE);
        }
    }
}

extern void func_02137044(u32, u32, u32);
/* Return a reserved chunk to the memory stream through its locking hooks. */
void func_02137018(u32 bufferAddress, u32 mode, u32 chunkAddress) {
    func_021369a8();
    func_02137044(bufferAddress, mode, chunkAddress);
    func_021369b4();
}

/* Return a reserved read chunk, restoring available bytes and validating its address. */
void func_02137044(u32 bufferAddress, u32 mode, u32 chunkAddress) {
    u8 *buffer = (u8 *)bufferAddress; s32 *chunk = (s32 *)chunkAddress;
    if (!buffer) { func_021369e0(data_0215c138, data_0215c144); return; }
    if (!*(u32 *)(buffer + STREAM_CHUNK_VALID)) { func_021369e0(data_0215c160, data_0215c16c); return; }
    if (chunk[1] <= 0 || !chunk[0]) return;
    if (mode == 0) {
        if (*(u32 *)(buffer + STREAM_CHUNK_ERROR_CALLBACK)) ((void (*)(u32, s32))*(u32 *)(buffer + STREAM_CHUNK_ERROR_CALLBACK))(*(u32 *)(buffer + STREAM_CHUNK_ERROR_CONTEXT), STREAM_CHUNK_INVALID_MODE);
    } else if (mode == 1) {
        s32 available = *(s32 *)(buffer + STREAM_CHUNK_AVAILABLE);
        s32 offset = *(s32 *)(buffer + STREAM_CHUNK_OFFSET) - chunk[1];
        s32 restoredAvailable;
        if (offset <= 0) offset = 0;
        *(s32 *)(buffer + STREAM_CHUNK_OFFSET) = offset;
        available += chunk[1];
        restoredAvailable = *(s32 *)(buffer + STREAM_CHUNK_CAPACITY);
        if (restoredAvailable >= available) restoredAvailable = available;
        *(s32 *)(buffer + STREAM_CHUNK_AVAILABLE) = restoredAvailable;
        if (offset != chunk[0] - *(s32 *)(buffer + STREAM_CHUNK_BASE)) {
            if (*(u32 *)(buffer + STREAM_CHUNK_ERROR_CALLBACK)) ((void (*)(u32, s32))*(u32 *)(buffer + STREAM_CHUNK_ERROR_CALLBACK))(*(u32 *)(buffer + STREAM_CHUNK_ERROR_CONTEXT), STREAM_CHUNK_INVALID_MODE);
        }
    } else {
        chunk[1] = 0; chunk[0] = 0;
        if (*(u32 *)(buffer + STREAM_CHUNK_ERROR_CALLBACK)) ((void (*)(u32, s32))*(u32 *)(buffer + STREAM_CHUNK_ERROR_CALLBACK))(*(u32 *)(buffer + STREAM_CHUNK_ERROR_CONTEXT), STREAM_CHUNK_INVALID_MODE);
    }
}

s32 func_02137154(u8 *buffer, s32 mode, s32 requestedBytes, s32 *availableBytes) {
    /* Query available stream bytes while holding the stream lock. */
    s32 allBytesAvailable;
    func_021369a8();
    allBytesAvailable = func_02137190(buffer, mode, requestedBytes, availableBytes);
    func_021369b4();
    return allBytesAvailable;
}

/* Report how many requested bytes are available without consuming the stream buffer. */
s32 func_02137190(u8 *buffer, s32 mode, s32 requestedBytes, s32 *availableBytes) {
    s32 count;
    if (buffer == NULL) {
        func_021369e0(data_0215c18c, data_0215c198);
        return 0;
    }
    if (*(u32 *)(buffer + STREAM_CHUNK_VALID) == 0) {
        func_021369e0(data_0215c1b4, data_0215c1c0);
        return 0;
    }
    if (mode == 0) {
        count = 0;
    } else if (mode == 1) {
        count = *(s32 *)(buffer + STREAM_CHUNK_AVAILABLE);
        if (count >= requestedBytes) {
            count = requestedBytes;
        }
    } else {
        count = 0;
        if (*(u32 *)(buffer + STREAM_CHUNK_ERROR_CALLBACK) != 0) {
            ((void (*)(u32, s32))(*(u32 *)(buffer + STREAM_CHUNK_ERROR_CALLBACK)))(*(u32 *)(buffer + STREAM_CHUNK_ERROR_CONTEXT), STREAM_CHUNK_INVALID_MODE);
        }
    }
    *availableBytes = count;
    return count == requestedBytes;
}

s32 func_0213723c(void) {
    return func_021369c0(data_0215c214);
}

extern void func_02132bf8(void *, s32, void *);
extern void func_02132c1c(void *, s32, void *);
/* Join two message fragments and send the result to the diagnostic callback. */
void func_02137250(void *prefix, void *suffix) {
    u8 message[SVM_JOINED_DIAGNOSTIC_BYTES];
    func_02132bf8(message, SVM_JOINED_DIAGNOSTIC_BYTES, prefix);
    func_02132c1c(message, SVM_JOINED_DIAGNOSTIC_BYTES, suffix);
    func_021369c0(message);
}

/* Publish the SJ/TWL version and initialize its stream pool under lock. */
void func_02137294(void) {
    data_0215c1e0 = data_02145b08;
    func_02136958();
    func_021369a8();
    func_021372c0();
    func_021369b4();
}

void *memset(void *, int, unsigned long);
#pragma push
#pragma ANSI_strict off
#pragma iso_inline on
#pragma inline_intrinsics on
/* Initialize the SJRBF handle pool on its first reference. */
void func_021372c0(void) {
    if (data_02175d3c == 0) {
        __clear(data_02175d40, sizeof(data_02175d40));
    }
    data_02175d3c++;
}
#pragma pop
void func_02137318(void) {
    func_021369a8();
    func_02137330();
    func_021369b4();
    func_02136980();
}

#pragma push
#pragma intrinsic memset
/* Release an SJRBF initialization reference and clear the ring pool after the last release. */
void func_02137330(void) {
    data_02175d3c--;
    if (data_02175d3c == 0) {
        __clear(data_02175d40, sizeof(data_02175d40));
    }
}
#pragma pop
extern s32 func_021373b0(s32, s32, s32);
/* Create a ring-buffer stream while holding the stream library lock. */
s32 func_0213737c(s32 bufferAddress, s32 capacity, s32 extraBytes) {
    s32 ringBuffer;
    func_021369a8();
    ringBuffer = func_021373b0(bufferAddress, capacity, extraBytes);
    func_021369b4();
    return ringBuffer;
}

/* Allocate and initialize an SJRBF ring-buffer handle from the fixed pool. */
s32 func_021373b0(s32 bufferAddress, s32 capacity, s32 extraBytes) {
    s32 slot;
    u32 *ring;
    for (slot = 0; slot < SJRBF_POOL_COUNT; slot++) {
        if (data_02175d40[slot][SJRBF_VALID_WORD] == 0) {
            break;
        }
    }
    if (slot == SJRBF_POOL_COUNT) {
        ring = NULL;
        goto done;
    }
    ring = (u32 *)data_02175d40[slot];
    ring[SJRBF_VALID_WORD] = 1;
    ring[SJRBF_VTABLE_WORD] = (u32)data_0215c1e4;
    ring[SJRBF_BUFFER_WORD] = (u32)bufferAddress;
    ring[SJRBF_CAPACITY_WORD] = (u32)capacity;
    ring[SJRBF_EXTRA_BYTES_WORD] = (u32)extraBytes;
    ring[SJRBF_INTERFACE_ID_WORD] = (u32)data_02145af8;
    ring[SJRBF_ERROR_CALLBACK_WORD] = (u32)func_0213723c;
    ring[SJRBF_ERROR_CONTEXT_WORD] = (u32)ring;
    ring[SJRBF_UNK_40_WORD] = 0;
    ring[SJRBF_UNK_44_WORD] = 0;
    func_021375e0(ring);
done:
    return (s32)ring;
}

void func_02137454(void *arg0) {
    func_021369a8();
    func_02137470(arg0);
    func_021369b4();
}

void func_02137470(void *ring) {
    /* Validate and clear an SJRBF handle, returning its slot to the pool. */
    if (ring == NULL) {
        func_02137250(data_0215c220, data_0215c22c);
        return;
    }
    if (*(void **)((u8 *)ring + SJRBF_VALID) == NULL) {
        func_02137250(data_0215c248, data_0215c254);
        return;
    }
    func_02013878(ring, 0, SJRBF_HANDLE_BYTES);
    *(void **)((u8 *)ring + SJRBF_VALID) = NULL;
}

extern void *func_021374f4(void *);
void *func_021374d0(void *ring) {
    /* Return the ring-buffer interface identifier while holding the SVM lock. */
    void *interfaceId;
    func_021369a8();
    interfaceId = func_021374f4(ring);
    func_021369b4();
    return interfaceId;
}

extern u8 data_0215c274[];
extern u8 data_0215c280[];
extern u8 data_0215c29c[];
extern u8 data_0215c2a8[];
void *func_021374f4(void *ring) {
    /* Return the interface identifier of a valid SJRBF ring-buffer handle. */
    if (ring == NULL) {
        func_02137250(data_0215c274, data_0215c280);
        return NULL;
    }
    if (*(void **)((u8 *)ring + SJRBF_VALID) == NULL) {
        func_02137250(data_0215c29c, data_0215c2a8);
        return NULL;
    }
    return *(void **)((u8 *)ring + SJRBF_INTERFACE_ID_WORD * 4);
}

extern void func_02137574(u32, u32, u32);
/* Register the ring buffer's error callback and context through the stream locking hooks. */
void func_02137548(u32 ringAddress, u32 errorCallback, u32 errorContext) {
    func_021369a8();
    func_02137574(ringAddress, errorCallback, errorContext);
    func_021369b4();
}

/* Install the error callback and its context on a valid SJRBF ring buffer. */
void func_02137574(u32 ringAddress, u32 errorCallback, u32 errorContext) {
    if (ringAddress == 0) {
        func_02137250(data_0215c2c8, data_0215c2d4);
        return;
    }
    if (*(void **)(ringAddress + SJRBF_VALID) == NULL) {
        func_02137250(data_0215c2f0, data_0215c2fc);
        return;
    }
    *(u32 *)(ringAddress + SJRBF_ERROR_CALLBACK) = errorCallback;
    *(u32 *)(ringAddress + SJRBF_ERROR_CONTEXT) = errorContext;
}

extern void func_021375e0(void *);
void func_021375c4(void *arg0) {
    func_021369a8();
    func_021375e0(arg0);
    func_021369b4();
}

/* Reset a valid SJRBF ring buffer to empty with its full capacity available for writing. */
void func_021375e0(void *ring)
{
    u32 unused;
    if (ring == NULL) {
        func_02137250(data_0215c31c, data_0215c328);
        return;
    }
    if (*((void **)((u8 *)ring + SJRBF_VALID)) == NULL) {
        func_02137250(data_0215c344, data_0215c350);
        return;
    }
    ;
    *((u32 *)((u8 *)ring + SJRBF_READ_AVAILABLE)) = 0;
    *((u32 *)((u8 *)ring + SJRBF_WRITE_AVAILABLE)) = *((u32 *)((u8 *)ring + SJRBF_CAPACITY));
    *((u32 *)((u8 *)ring + SJRBF_WRITE_OFFSET)) = 0;
    *((u32 *)((u8 *)ring + SJRBF_READ_OFFSET)) = 0;
    *((u32 *)((u8 *)ring + SJRBF_WRITE_RESERVED)) = 0;
    *((u32 *)((u8 *)ring + SJRBF_WRITE_RETURNED)) = 0;
    *((u32 *)((u8 *)ring + SJRBF_READ_RESERVED)) = 0;
    *((u32 *)((u8 *)ring + SJRBF_READ_RETURNED)) = 0;
}

extern s32 func_02137680(void *, void *);
/* Query queued or free ring-buffer bytes between the synchronization hooks. */
s32 func_02137654(void *streamBuffer, void *queryMode) {
    s32 byteCount;
    func_021369a8();
    byteCount = func_02137680(streamBuffer, queryMode);
    func_021369b4();
    return byteCount;
}

/* Return the selected stream-buffer count, reporting invalid handles or unsupported modes. */
s32 func_02137680(void *streamBuffer, void *modeArgument) {
    s32 mode = (s32)modeArgument;
    if (streamBuffer == NULL) {
        func_02137250(data_0215c370, data_0215c37c);
        return 0;
    }
    if (*(u32 *)((u8 *)streamBuffer + STREAM_CHUNK_VALID) == 0) {
        func_02137250(data_0215c398, data_0215c3a4);
        return 0;
    }
    if (mode == 1) return *(s32 *)((u8 *)streamBuffer + 0xc);
    if (mode == 0) return *(s32 *)((u8 *)streamBuffer + 0x10);
    if (*(void **)((u8 *)streamBuffer + 0x38) != NULL) {
        ((void (*)(s32, s32))(*(u32 *)((u8 *)streamBuffer + 0x38)))(*(u32 *)((u8 *)streamBuffer + 0x3c), STREAM_CHUNK_INVALID_MODE);
    }
    return 0;
}

extern void func_02137708();
extern void func_0213773c(void *, void *, s32, s32);
/* Reserve a read or write ring-buffer chunk under the stream library lock. */
void func_02137708(void *ring, void *mode, s32 maxBytes, s32 chunkAddress) {
    func_021369a8();
    func_0213773c(ring, mode, maxBytes, chunkAddress);
    func_021369b4();
}

/* Reserve a contiguous read or write chunk from the SJRBF ring buffer. */
void func_0213773c(void *handle, void *requestedMode, s32 maxBytes, s32 chunkAddress) {
    u8 *ring = handle; s32 mode = (s32)requestedMode; s32 *chunk = (s32 *)chunkAddress;
    if (!ring) { func_02137250(data_0215c3c4, data_0215c3d0); return; }
    if (!*(s32 *)(ring + SJRBF_VALID)) { func_02137250(data_0215c3ec, data_0215c3f8); return; }
    if (!*(s32 *)(ring + SJRBF_CAPACITY)) { func_02137250(data_0215c418, data_0215c424); return; }
    if (mode == SJRBF_WRITE) {
        s32 count = *(s32 *)(ring + SJRBF_WRITE_AVAILABLE);
        s32 contiguous = *(s32 *)(ring + SJRBF_EXTRA_BYTES) + (*(s32 *)(ring + SJRBF_CAPACITY) - *(s32 *)(ring + SJRBF_WRITE_OFFSET));
        if (count >= contiguous) count = contiguous;
        chunk[1] = count;
        if (count >= maxBytes) count = maxBytes;
        chunk[1] = count;
        chunk[0] = *(s32 *)(ring + SJRBF_BUFFER) + *(s32 *)(ring + SJRBF_WRITE_OFFSET);
        *(s32 *)(ring + SJRBF_WRITE_OFFSET) = (*(s32 *)(ring + SJRBF_WRITE_OFFSET) + count) % *(s32 *)(ring + SJRBF_CAPACITY);
        *(s32 *)(ring + SJRBF_WRITE_AVAILABLE) -= chunk[1];
        *(s32 *)(ring + SJRBF_WRITE_RESERVED) += chunk[1];
    } else if (mode == SJRBF_READ) {
        s32 count = *(s32 *)(ring + SJRBF_READ_AVAILABLE);
        s32 contiguous = *(s32 *)(ring + SJRBF_EXTRA_BYTES) + (*(s32 *)(ring + SJRBF_CAPACITY) - *(s32 *)(ring + SJRBF_READ_OFFSET));
        if (count >= contiguous) count = contiguous;
        chunk[1] = count;
        if (count >= maxBytes) count = maxBytes;
        chunk[1] = count;
        chunk[0] = *(s32 *)(ring + SJRBF_BUFFER) + *(s32 *)(ring + SJRBF_READ_OFFSET);
        *(s32 *)(ring + SJRBF_READ_OFFSET) = (*(s32 *)(ring + SJRBF_READ_OFFSET) + count) % *(s32 *)(ring + SJRBF_CAPACITY);
        *(s32 *)(ring + SJRBF_READ_AVAILABLE) -= chunk[1];
        *(s32 *)(ring + SJRBF_READ_RESERVED) += chunk[1];
    } else {
        chunk[1] = 0; chunk[0] = 0;
        if (*(u32 *)(ring + SJRBF_ERROR_CALLBACK)) ((void (*)(u32,s32))*(u32 *)(ring + SJRBF_ERROR_CALLBACK))(*(u32 *)(ring + SJRBF_ERROR_CONTEXT), SJRBF_INVALID_MODE);
    }
}

void func_021378cc(void) {
    func_021378d8();
}

/* Publish a completed ring-buffer chunk and synchronize its wraparound copies. */
void func_021378d8(u8 *ring, s32 mode, s32 *chunk) {
    if (!ring) { func_02137250(data_0215c43c, data_0215c448); return; }
    if (!*(s32 *)(ring + SJRBF_VALID)) { func_02137250(data_0215c464, data_0215c470); return; }
    if (chunk[1] <= 0 || !chunk[0]) return;
    if (mode == SJRBF_READ) {
        s32 offset, bufferBase, length, copyBytes;
        if (*(u32 *)(ring + 0x40)) ((void (*)(u32, s32 *))*(u32 *)(ring + 0x40))(*(u32 *)(ring + 0x44), chunk);
        bufferBase = *(s32 *)(ring + SJRBF_BUFFER);
        offset = chunk[0] - bufferBase;
        length = *(s32 *)(ring + SJRBF_EXTRA_BYTES);
        if (offset < length) {
            copyBytes = chunk[1];
            if (copyBytes >= length - offset) copyBytes = length - offset;
            func_02013858((void *)(bufferBase + (*(s32 *)(ring + SJRBF_CAPACITY) + offset)), (void *)chunk[0], copyBytes);
        }
        bufferBase = *(s32 *)(ring + SJRBF_BUFFER);
        offset = chunk[0] - bufferBase + chunk[1];
        length = *(s32 *)(ring + SJRBF_CAPACITY);
        if (offset > length) {
            copyBytes = chunk[1];
            if (copyBytes >= offset - length) copyBytes = offset - length;
            func_02013858((void *)bufferBase, (void *)(bufferBase + (offset - copyBytes)), copyBytes);
        }
        func_021369a8();
        *(s32 *)(ring + SJRBF_READ_AVAILABLE) += chunk[1]; *(s32 *)(ring + 0x34) += chunk[1];
        func_021369b4();
    } else if (mode == SJRBF_WRITE) {
        func_021369a8();
        *(s32 *)(ring + SJRBF_WRITE_AVAILABLE) += chunk[1]; *(s32 *)(ring + 0x2c) += chunk[1];
        func_021369b4();
    } else {
        func_021369a8();
        chunk[1] = 0; chunk[0] = 0;
        func_021369b4();
        if (*(u32 *)(ring + SJRBF_ERROR_CALLBACK)) ((void (*)(u32, s32))*(u32 *)(ring + SJRBF_ERROR_CALLBACK))(*(u32 *)(ring + SJRBF_ERROR_CONTEXT), SJRBF_INVALID_MODE);
    }
}

extern void func_02137a84(u32, u32, u32);
/* Return the latest reserved ring-buffer chunk to its queue through the locking hooks. */
void func_02137a58(u32 ringAddress, u32 mode, u32 chunkAddress) {
    func_021369a8();
    func_02137a84(ringAddress, mode, chunkAddress);
    func_021369b4();
}

void func_02137a84(u32 handle, u32 mode, u32 chunkAddress) {
    /* Return the most recently acquired ring-buffer chunk to its selected queue. */
    s32 chunkStart;
    s32 capacity;
    s32 *chunk = (s32 *)chunkAddress;
    u8 *ring = (u8 *)handle;
    s32 previousOffset;
    if (!ring) { func_02137250(data_0215c490, data_0215c49c); return; }
    if (!*(s32 *)(ring + 4)) { func_02137250(data_0215c4b8, data_0215c4c4); return; }
    capacity = *(s32 *)(ring + 0x20);
    if (!capacity) { func_02137250(data_0215c4e4, data_0215c4f0); return; }
    if (chunk[1] <= 0) return;
    chunkStart = chunk[0];
    if (!chunkStart) return;
    if (mode == 0) {
        previousOffset = (*(s32 *)(ring + 0x14) + capacity - chunk[1]) % capacity;
        if (previousOffset == (chunkStart - *(s32 *)(ring + 0x1c)) % capacity) {
            *(s32 *)(ring + 0x14) = previousOffset;
            *(s32 *)(ring + 0x10) += chunk[1];
        } else {
            if (*(u32 *)(ring + 0x38)) ((void (*)(u32, s32))*(u32 *)(ring + 0x38))(*(u32 *)(ring + 0x3c), -3);
        }
        *(s32 *)(ring + 0x28) -= chunk[1];
    } else if (mode == 1) {
        previousOffset = (*(s32 *)(ring + 0x18) + capacity - chunk[1]) % capacity;
        if (previousOffset == (chunkStart - *(s32 *)(ring + 0x1c)) % capacity) {
            *(s32 *)(ring + 0x18) = previousOffset;
            *(s32 *)(ring + 0xc) += chunk[1];
        } else {
            if (*(u32 *)(ring + 0x38)) ((void (*)(u32, s32))*(u32 *)(ring + 0x38))(*(u32 *)(ring + 0x3c), -3);
        }
        *(s32 *)(ring + 0x30) -= chunk[1];
    } else {
        chunk[1] = 0; chunk[0] = 0;
        if (*(u32 *)(ring + 0x38)) ((void (*)(u32, s32))*(u32 *)(ring + 0x38))(*(u32 *)(ring + 0x3c), -3);
    }
}

extern s32 func_02137c68(u8 *, s32, s32, s32 *);
s32 func_02137c2c(u8 *ring, s32 mode, s32 requestedBytes, s32 *availableBytes) {
    /* Query contiguous ring-buffer bytes while holding the stream lock. */
    s32 allBytesAvailable;
    func_021369a8();
    allBytesAvailable = func_02137c68(ring, mode, requestedBytes, availableBytes);
    func_021369b4();
    return allBytesAvailable;
}

/* Report the contiguous bytes available without reserving a ring-buffer chunk. */
s32 func_02137c68(u8 *ring, s32 mode, s32 requestedBytes, s32 *availableBytes) {
 s32 count, contiguousBytes;
 if (!ring) {func_02137250(data_0215c508,data_0215c514);return 0;}
 if (!*(u32 *)(ring+SJRBF_VALID)) {func_02137250(data_0215c530,data_0215c53c);return 0;}
 if (mode==SJRBF_WRITE) {
 contiguousBytes=*(s32 *)(ring+SJRBF_EXTRA_BYTES)+(*(s32 *)(ring+SJRBF_CAPACITY)-*(s32 *)(ring+SJRBF_WRITE_OFFSET));
 count=*(s32 *)(ring+SJRBF_WRITE_AVAILABLE);
 if(count>=contiguousBytes) count=contiguousBytes;
 if(count>=requestedBytes) count=requestedBytes;
 } else if(mode==SJRBF_READ) {
 contiguousBytes=*(s32 *)(ring+SJRBF_EXTRA_BYTES)+(*(s32 *)(ring+SJRBF_CAPACITY)-*(s32 *)(ring+SJRBF_READ_OFFSET));
 count=*(s32 *)(ring+SJRBF_READ_AVAILABLE);
 if(count>=contiguousBytes) count=contiguousBytes;
 if(count>=requestedBytes) count=requestedBytes;
 } else {count=0; if(*(u32 *)(ring+SJRBF_ERROR_CALLBACK)) ((void (*)(u32,s32))*(u32 *)(ring+SJRBF_ERROR_CALLBACK))(*(u32 *)(ring+SJRBF_ERROR_CONTEXT),SJRBF_INVALID_MODE);}
 *availableBytes=count;return count==requestedBytes;
}

extern void *func_02137d68(void *);
/* Return the ring stream backing buffer between library entry/exit hooks. */
void *func_02137d44(void *ring) {
    void *buffer;
    func_021369a8();
    buffer = func_02137d68(ring);
    func_021369b4();
    return buffer;
}

/* Return the ring buffer's backing storage after validating its handle. */
void *func_02137d68(void *ring) {
    if (ring == NULL) {
        func_02137250(data_0215c55c, data_0215c568);
        return NULL;
    }
    if (*(void **)((u8 *)ring + SJRBF_VALID) == NULL) {
        func_02137250(data_0215c584, data_0215c590);
        return NULL;
    }
    return *(void **)((u8 *)ring + SJRBF_BUFFER);
}

extern void *func_02137de0(void *);
/* Return the ring stream byte capacity between library entry/exit hooks. */
void *func_02137dbc(void *ring) {
    void *capacityBytes;
    func_021369a8();
    capacityBytes = func_02137de0(ring);
    func_021369b4();
    return capacityBytes;
}

/* Return the ring buffer capacity after validating its handle; the original API returns a pointer-sized value. */
void *func_02137de0(void *ring) {
    if (ring == NULL) {
        func_02137250(data_0215c5b0, data_0215c5bc);
        return NULL;
    }
    if (*(void **)((u8 *)ring + SJRBF_VALID) == NULL) {
        func_02137250(data_0215c5d8, data_0215c5e4);
        return NULL;
    }
    return *(void **)((u8 *)ring + SJRBF_CAPACITY);
}

extern void *func_02137e58(void *);
/* Return the ring stream extra-byte count between library entry/exit hooks. */
void *func_02137e34(void *ring) {
    void *extraBytes;
    func_021369a8();
    extraBytes = func_02137e58(ring);
    func_021369b4();
    return extraBytes;
}

