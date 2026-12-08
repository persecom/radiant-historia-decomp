/* 32 functions from 0x02135F40 to 0x02136E94 (main), found by ds-decomp. */
#include "common.h"
static inline u32 pack_pcm_02136210(u16 low, u16 high) {
    return low | ((u32)high << 16);
}
static inline s16 average_pcm_02136210(s16 a, s16 b) {
    return (a + b) / 2;
}
typedef struct {
    u16 flags;
    s16 channel;
    u8 *buffer;
    u8 unk_08[8];
    u32 written;
    u8 unk_14[6];
    u16 position;
    u8 unk_1c[12];
    u16 mode;
    s16 previous;
    u32 unk_2c;
    void (*callback)(s16, void *, u32);
} PcmState_02136210;
extern void func_02008f74(void *, s32, u32);
extern void func_02013878(void *, s32, s32);
extern u8 data_0215beec[];
extern u8 data_0215bef8[];
extern u8 data_0215bf14[];
extern u8 data_0215bf20[];
extern u8 data_0215bf40[];
extern u8 data_0215bf4c[];
extern u8 data_0215bf68[];
extern u8 data_0215bf74[];
extern u8 data_0215bf94[];
extern u8 data_0215bfa0[];
extern u8 data_0215bfbc[];
extern u8 data_0215bfc8[];
extern u8 data_0215bfe8[];
extern u8 data_0215bff4[];
extern u8 data_0215c010[];
extern u8 data_0215c01c[];

extern void func_02136958(void);
extern void func_02136a3c(void);
extern void func_02136ab4(void);
extern void func_02136d54(void *);
extern void func_021369cc(void);
extern void *memset(void *, int, unsigned long);
extern s32 data_02175c60;
extern u32 data_02175c64[6][9];
extern u32 data_0215beb0[];
extern const u32 data_02145ae8[];
extern s16 *func_02136210(void *, void *, u32);
extern void func_02135f0c(void *, u16 *, u16 *);

extern void func_0213807c(void);
/* Transfer written bytes from free space to queued PCM with interrupts disabled. */
void func_02135f40(u8 *stream, u32 byteCount) {
    u16 interruptMasterEnable = *(volatile u16 *)PCM_REG_IME;
    *(volatile u16 *)PCM_REG_IME = 0;
    *(u16 *)(stream + PCM_RING_FREE_BYTES) -= byteCount;
    *(u16 *)(stream + PCM_RING_QUEUED_BYTES) += byteCount;
    (void)*(volatile u16 *)PCM_REG_IME;
    *(volatile u16 *)PCM_REG_IME = interruptMasterEnable;
}

extern u32 func_021361bc(u8 *, u16 *, u16 *);
/* Fit a block of resampled PCM into the contiguous free portion of the stream buffer. */
u16 func_02135f7c(u8 *stream, u32 requestedInputBytes, u16 *outputBytes) {
    u16 contiguousFreeBytes;
    u16 wrappedFreeBytes;
    u16 inputBytes;
    u16 expansionFactor;
    u16 expandedBytes;

    if (requestedInputBytes == 0) {
        *outputBytes = 0;
        return 0;
    }

    func_021361bc(stream, &contiguousFreeBytes, &wrappedFreeBytes);
    if (contiguousFreeBytes == 0) {
        *outputBytes = 0;
        return 0;
    }

    inputBytes = requestedInputBytes;
    if (inputBytes > PCM_RESAMPLE_CHUNK_BYTES) {
        inputBytes = PCM_RESAMPLE_CHUNK_BYTES;
    }
    if (inputBytes > contiguousFreeBytes) {
        inputBytes = contiguousFreeBytes;
    }

    if (*(u16 *)(stream + PCM_RESAMPLE_RATE) != 8) {
        if (*(u16 *)(stream + PCM_RESAMPLE_RATE) == 5) {
            if (inputBytes < 10) {
                *outputBytes = 0;
                return inputBytes;
            }
            inputBytes = (inputBytes / 10) * 10;
            expansionFactor = 0;
            expandedBytes = (inputBytes / *(u16 *)(stream + PCM_RESAMPLE_RATE)) * 8;
        } else if (*(u16 *)(stream + PCM_RESAMPLE_RATE) == 3 || *(u16 *)(stream + PCM_RESAMPLE_RATE) == 6) {
            if (inputBytes < 6) {
                *outputBytes = 0;
                return inputBytes;
            }
            inputBytes = (inputBytes / 6) * 6;
            expansionFactor = 0;
            expandedBytes = (inputBytes / *(u16 *)(stream + PCM_RESAMPLE_RATE)) * 8;
        } else {
            expansionFactor = 8 / *(u16 *)(stream + PCM_RESAMPLE_RATE);
            expandedBytes = inputBytes * expansionFactor;
        }
    } else {
        expandedBytes = inputBytes;
        expansionFactor = 1;
    }

    if (expandedBytes > contiguousFreeBytes) {
        if (*(u16 *)(stream + PCM_RESAMPLE_RATE) == 3 || *(u16 *)(stream + PCM_RESAMPLE_RATE) == 5 || *(u16 *)(stream + PCM_RESAMPLE_RATE) == 6) {
            inputBytes = (*(u16 *)(stream + PCM_RESAMPLE_RATE) * contiguousFreeBytes) / 8;
            *outputBytes = (inputBytes / *(u16 *)(stream + PCM_RESAMPLE_RATE)) * 8;
        } else {
            inputBytes -= (u16)((expandedBytes - contiguousFreeBytes) / expansionFactor);
            *outputBytes = inputBytes * expansionFactor;
        }
    } else {
        *outputBytes = expandedBytes;
    }

    return inputBytes;
}

extern u32 func_0201fd28(u32, u32);
/* Write PCM data and optionally update the mean absolute sample level. */
u32 func_02136138(u8 *pcmState, s16 *samples, u32 byteCount) {
    func_02135f40(pcmState, byteCount);
    samples = func_02136210(pcmState, samples, byteCount);
    if ((*(u16 *)pcmState & PCM_STATE_MEASURE_LEVEL) && byteCount >= 2) {
        u32 magnitudeSum = 0;
        u32 sampleIndex;
        for (sampleIndex = 0; sampleIndex < byteCount; sampleIndex++) {
            s32 magnitude = samples[sampleIndex];
            if (magnitude < 0) {
                magnitude = -magnitude;
            }
            magnitudeSum += magnitude;
        }
        *(u16 *)(pcmState + PCM_STATE_MEAN_ABSOLUTE_LEVEL) = func_0201fd28(magnitudeSum, byteCount >> 1);
    }
    return byteCount;
}

u32 func_021361bc(u8 *stream, u16 *contiguousFreeBytes, u16 *wrappedFreeBytes) {
    /* Split available PCM ring-buffer space at the end of the buffer. */
    u16 freeBytes;
    u16 queuedBytes;
    s32 endPosition;
    func_02135f0c(stream, &freeBytes, &queuedBytes);
    endPosition = *(u16 *)(stream + PCM_RING_WRITE_POSITION) + freeBytes;
    if (endPosition > RNA_RING_BUFFER_BYTES) {
        *contiguousFreeBytes = RNA_RING_BUFFER_BYTES - *(u16 *)(stream + PCM_RING_WRITE_POSITION);
        *wrappedFreeBytes = endPosition - RNA_RING_BUFFER_BYTES;
    } else {
        *contiguousFreeBytes = freeBytes;
        *wrappedFreeBytes = 0;
    }
    return freeBytes;
}

extern void func_02009008(void *, void *, u32);
#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma peephole off
s16 *func_02136210(void *arg0, void *arg1, u32 arg2)
{
  s32 *new_var6;
  s16 new_var10;
  u8 *p = (u8 *) arg0;
  u8 **new_var8;
  volatile unsigned long new_var3;
  s16 *src = (s16 *) arg1;
  s32 new_var9;
  u32 pos = *((u16 *) (p + 0x1a));
  u8 *dst = (*((u8 **) (p + 0x4))) + pos;
  int new_var7;
  s16 **new_var5;
  u16 nextPos = pos + arg2;
  unsigned int new_var2;
  u16 mode;
  s16 **new_var4;
  int new_var;
  s16 last;
  s16 prev;
  if (nextPos >= 0x1800) { nextPos -= 0x1800; }
  *((u32 *) (p + 0x10)) += arg2;
  new_var8 = &dst;
  *((u16 *) (p + 0x1a)) = nextPos;
  *((u16 *) (p + 0x0)) |= 2;
  *((u16 *) (p + 0x0)) &= 0xfffd;
  mode = *((u16 *) (p + 0x28));
  if (mode != 8) {
    if (mode == 5) {
      s32 count; s32 i; u32 *dst32 = (u32 *) dst;
      for (i = 0; i < (((s32) (arg2 >> 1)) / 8); i++) {
        s16 s0 = src[0]; prev = *((s16 *) (p + 0x2a)); s16 s1 = src[1]; new_var2 = src[4]; s16 s2 = src[2];
        s16 a0 = (s16) ((prev + s0) / 2); s16 a1 = (s16) ((s1 + s2) / 2); s16 s3; s16 s4;
        dst32[0] = pack_pcm_02136210((u16) a0, (u16) s0); dst32[1] = pack_pcm_02136210((u16) s1, (u16) a1);
        s4 = new_var2; s3 = src[3]; new_var3 = (dst32[2] = pack_pcm_02136210((u16) s2, (u16) s3));
        dst32[3] = pack_pcm_02136210((u16) ((s16) ((s3 + new_var2) / 2)), (u16) s4);
        *((s16 *) (p + 0x2a)) = new_var2; src += 5; dst32 += 4;
      }
    } else if (mode == 6) {
      s32 count = ((s32) (arg2 >> 1)) / 4; s32 i; s16 *dst16 = (s16 *) dst;
      for (i = 0; i < count; i++) {
        s16 s0 = src[0]; s16 s1 = src[1]; new_var10 = src[2]; last = new_var10; new_var = s0 + (s1 * 2);
        dst16[0] = s0; dst16[1] = new_var / 3; dst16[2] = (last + (s1 * 2)) / 3; dst16[3] = last; src += 3; dst16 += 4;
      }
      *((s16 *) (p + 0x2a)) = last;
    } else if (mode == 3) {
      s32 count = ((s32) (arg2 >> 1)) / 8; s32 i; s16 *dst16;
      for (i = 0; i < count; i++) {
        s16 s0 = src[0]; prev = *((s16 *) (p + 0x2a)); s16 s1 = src[1]; new_var7 = s0 + (s1 * 2); s16 s2 = src[2];
        s16 m1 = new_var7 / 3; s16 m2 = (s2 + (s1 * 2)) / 3;
        ((s16 *) dst)[0] = prev; ((s16 *) dst)[0] = ((s16 *) dst)[0] + s0; ((s16 *) dst)[0] = ((s16 *) dst)[0] / 2;
        ((s16 *) dst)[2] = (((s16 *) dst)[1] = s0); ((s16 *) dst)[2] = (((s16 *) dst)[2] + ((s0 + (s1 * 2)) / 3)) / 2;
        ((s16 *) dst)[3] = m1; ((s16 *) dst)[4] = ((new_var7 / 3) + m2) / 2; ((s16 *) dst)[5] = m2;
        ((s16 *) dst)[6] = (s2 + m2) / 2; ((s16 *) dst)[7] = s2; *((s16 *) (p + 0x2a)) = s2; src += 3; dst16 += 8;
      }
    } else if (mode == 4) {
      s32 count = arg2 >> 2; prev = *((s16 *) (p + 0x2a)); u32 *src32 = (u32 *) src; u32 *dst32 = (u32 *) dst;
      new_var9 = count; new_var6 = (s32 *) (src32++);
      while ((new_var9 - 1) >= 0) {
        s32 pair = *new_var6; s16 s0 = (s16) pair; s16 s1 = (s16) (pair >> 16);
        s16 a0 = (s16) ((prev + s0) / 2); s16 a1 = (s16) ((s1 + s0) / 2); count -= 2;
        dst32[0] = pack_pcm_02136210((u16) a0, (u16) s0); dst32[1] = pack_pcm_02136210((u16) a1, (u16) s1); prev = s1; dst32 += 2;
      }
      *((s16 *) (p + 0x2a)) = prev; src = (s16 *) src32;
    } else if (mode == 2) {
      s32 count = arg2 >> 3; prev = *((s16 *) (p + 0x2a)); u32 *src32 = (u32 *) src; u32 *dst32 = (u32 *) (*new_var8);
      while (count > 0) {
        s32 pair = *((s32 *) (src32++)); s16 s0 = (s16) pair; s16 s1 = (s16) (pair >> 16);
        s16 m0 = (s16) ((prev + s0) / 2); s16 q0 = (s16) ((prev + m0) / 2); s16 m1; s16 q1 = (s16) ((m0 + s0) / 2);
        s16 q2 = (s16) ((s0 + ((s16) ((s0 + s1) / 2))) / 2); s16 q3 = (s16) ((((s16) ((s0 + s1) / 2)) + s1) / 2); count -= 2;
        dst32[0] = pack_pcm_02136210((u16) q0, (u16) m0); dst32[1] = pack_pcm_02136210((u16) q1, (u16) s0);
        dst32[2] = pack_pcm_02136210((u16) q2, (u16) ((s0 + s1) / 2)); dst32[3] = pack_pcm_02136210((u16) q3, (unsigned long long) ((u16) s1));
        prev = s1; dst32 += 4;
      }
      *((s16 *) (p + 0x2a)) = prev; src = (s16 *) src32;
    } else {
      new_var4 = &src;
      if (mode == 1) {
        s32 count = ((s32) (arg2 >> 1)) / 8; last = *((s16 *) (p + 0x2a)); s32 i;
        u32 *src32 = (u32 *) (*new_var4); u32 *dst32 = (u32 *) dst;
        for (i = 0; i < count; i++) {
          s32 pair = *((s32 *) (src32++)); s16 s0 = (s16) pair; s16 s1 = (s16) (pair >> 16);
          s16 m0 = (s16) ((last + s0) / 2); s16 q0 = (s16) ((last + m0) / 2); s16 e0 = (s16) ((last + q0) / 2); s16 e1 = (s16) ((q0 + m0) / 2);
          s16 q1; s16 m1; s16 q2; s16 q3;
          dst32[0] = pack_pcm_02136210((u16) e0, (u16) q0); dst32[1] = pack_pcm_02136210((u16) e1, (u16) m0);
          count = s0; m1 = (s16) ((count + s1) / 2); q1 = (s16) ((m0 + count) / 2);
          dst32[2] = pack_pcm_02136210((u16) ((s16) ((m0 + q1) / 2)), (u16) q1); dst32[3] = pack_pcm_02136210((u16) ((s16) ((q1 + count) / 2)), (u16) count);
          q2 = (s16) ((count + m1) / 2); dst32[4] = pack_pcm_02136210((u16) ((s16) ((count + q2) / 2)), (u16) q2);
          dst32[5] = pack_pcm_02136210((u16) ((s16) ((q2 + m1) / 2)), (u16) m1); q3 = (s16) ((m1 + s1) / 2);
          new_var3 = (dst32[7] = pack_pcm_02136210((u16) ((s16) ((q3 + s1) / 2)), (u16) s1));
          dst32[6] = pack_pcm_02136210((u16) ((s16) ((m1 + q3) / 2)), (u16) q3); last = s1; dst32 += 8;
        }
        *((s16 *) (p + 0x2a)) = last; src = (s16 *) src32;
      }
    }
  } else { func_02009008(src, dst, arg2); src += (s32) (arg2 >> 1); }
  if ((*((void **) (p + 0x30))) != NULL)
    ((void (*)(s16, void *, u32)) (*((void **) (p + 0x30))))(*((s16 *) (p + 0x2)), pos + (*((u8 **) (p + 0x4))), arg2);
  new_var5 = new_var4; return *new_var5;
}
#pragma pop
/* Silence the pending PCM bytes, including the portion that wraps around the ring buffer. */
u16 func_0213689c(u8 *stream) {
    u16 pendingBytes;
    u16 freeBytes;
    u16 clearBytes;
    u16 writeOffset;
    u16 contiguousBytes;
    u16 wrappedBytes;

    if (stream == NULL) {
        return 0;
    }
    func_02135f0c(stream, &pendingBytes, &freeBytes);
    clearBytes = pendingBytes;
    if (clearBytes == 0) {
        return 0;
    }
    writeOffset = *(u16 *)(stream + 0x1a);
    if (writeOffset + clearBytes <= RNA_RING_BUFFER_BYTES) {
        contiguousBytes = clearBytes;
        wrappedBytes = 0;
    } else {
        contiguousBytes = RNA_RING_BUFFER_BYTES - writeOffset;
        wrappedBytes = (writeOffset + clearBytes) - RNA_RING_BUFFER_BYTES;
    }
    func_02008f74(*(u8 **)(stream + 4) + writeOffset, 0, contiguousBytes);
    if (wrappedBytes != 0) {
        func_02008f74(*(u8 **)(stream + 4), 0, wrappedBytes);
    }
    *(u16 *)(stream + 0x2a) = 0;
    return clearBytes;
}

u32 func_02136930(u8 *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    return (u32)*(u16 *)(arg0 + 0x1c) >> 1;
}

u32 func_02136944(u8 *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    return (u32)*(u16 *)(arg0 + 0x1e) >> 1;
}

extern volatile u32 data_02175c58[2];
void func_02136958(void) {
    /* Retain the stream library and reset its shared state word for the first user. */
    data_02175c58[STREAM_LIBRARY_REFERENCE_COUNT_WORD]++;
    if (data_02175c58[STREAM_LIBRARY_REFERENCE_COUNT_WORD] == 1) {
        data_02175c58[STREAM_LIBRARY_FIELD_00_WORD] = 0;
    }
}

void func_02136980(void) {
    /* Release the stream library and reset its state word when the last user exits. */
    data_02175c58[STREAM_LIBRARY_REFERENCE_COUNT_WORD]--;
    if (data_02175c58[STREAM_LIBRARY_REFERENCE_COUNT_WORD] == 0) {
        data_02175c58[STREAM_LIBRARY_FIELD_00_WORD] = 0;
    }
}

void func_021369a8(void) {
    func_0213807c();
}

extern void func_0213808c(void);
void func_021369b4(void) {
    func_0213808c();
}

extern void func_02138130(void *);
void func_021369c0(void *arg0) {
    func_02138130(arg0);
}

extern u8 data_0215bee0[12];
extern void func_02008f74(void *, s32, u32);
void func_021369cc(void) {
    func_021369c0(&data_0215bee0);
}

extern void func_02132bf8(void *, s32, void *);
extern void func_02132c1c(void *, s32, void *);
extern void func_021369c0(void *);
extern void func_021369cc(void);
extern s32 data_02175c60;
extern u32 data_02175c64[6][9];
extern u32 data_0215beb0[];
extern const u32 data_02145ae8[];
/* Join two message fragments and send the result to the diagnostic callback. */
void func_021369e0(void *prefix, void *suffix) {
    u8 message[SVM_JOINED_DIAGNOSTIC_BYTES];
    func_02132bf8(message, SVM_JOINED_DIAGNOSTIC_BYTES, prefix);
    func_02132c1c(message, SVM_JOINED_DIAGNOSTIC_BYTES, suffix);
    func_021369c0(message);
}

void func_02136a24(void) {
    func_02136958();
    func_021369a8();
    func_02136a3c();
    func_021369b4();
}

void func_02136a3c(void) {
    /* Clear the memory stream pool on its first initialization, then retain a reference. */
    if (data_02175c60 == 0) __clear(data_02175c64, 216);
    data_02175c60++;
}

void func_02136a9c(void) {
    func_021369a8();
    func_02136ab4();
    func_021369b4();
    func_02136980();
}

#pragma inline_intrinsics on
void func_02136ab4(void) {
    /* Release a pool reference and clear all memory streams when the last user exits. */
    data_02175c60--;
    if (data_02175c60 == 0) {
        __clear(data_02175c64, MEMORY_STREAM_POOL_BYTES);
    }
}
extern s32 func_02136b34(void *, void *);
/* Allocate a memory-backed stream while holding the stream synchronization hooks. */
s32 func_02136b08(void *data, void *byteCount) {
    s32 stream;
    func_021369a8();
    stream = func_02136b34(data, byteCount);
    func_021369b4();
    return stream;
}

int func_02136b34(void *data, void *byteCount) {
    /* Allocate a memory-backed stream and reset its available bytes and read offset. */
    s32 slotIndex;
    u32 *stream;
    for (slotIndex = 0; slotIndex < MEMORY_STREAM_SLOT_COUNT; slotIndex++) {
        if (data_02175c64[slotIndex][MEMORY_STREAM_ALLOCATED] == 0) {
            break;
        }
    }
    if (slotIndex == MEMORY_STREAM_SLOT_COUNT) {
        return 0;
    }
    stream = data_02175c64[slotIndex];
    stream[MEMORY_STREAM_ALLOCATED] = 1;
    stream[MEMORY_STREAM_VTABLE] = (u32)data_0215beb0;
    stream[MEMORY_STREAM_BASE] = (u32)data;
    stream[MEMORY_STREAM_SIZE] = (u32)byteCount;
    stream[MEMORY_STREAM_INTERFACE_ID] = (u32)data_02145ae8;
    stream[MEMORY_STREAM_ERROR_CALLBACK] = (u32)func_021369cc;
    stream[MEMORY_STREAM_ERROR_CONTEXT] = (u32)stream;
    func_02136d54(stream);
    return (int)stream;
}

extern void func_02136be4(void *);
void func_02136bc8(void *arg0) {
    func_021369a8();
    func_02136be4(arg0);
    func_021369b4();
}

void func_02136be4(void *stream) {
    /* Validate and release a memory-backed stream slot. */
    if (stream == NULL) {
        func_021369e0(data_0215beec, data_0215bef8);
        return;
    }
    if (*(void **)((u8 *)stream + 4) == NULL) {
        func_021369e0(data_0215bf14, data_0215bf20);
        return;
    }
    func_02013878(stream, 0, 0x24);
    *(void **)((u8 *)stream + 4) = NULL;
}

extern void *func_02136c68(void *);
/* Return the memory stream interface identifier between library entry/exit hooks. */
void *func_02136c44(void *stream) {
    void *interfaceId;
    func_021369a8();
    interfaceId = func_02136c68(stream);
    func_021369b4();
    return interfaceId;
}

void *func_02136c68(void *stream) {
    /* Return a memory stream's interface identifier after validating its handle. */
    if (stream == NULL) {
        func_021369e0(data_0215bf40, data_0215bf4c);
        return NULL;
    }
    if (*(void **)((u8 *)stream + MEMORY_STREAM_ALLOCATED * 4) == NULL) {
        func_021369e0(data_0215bf68, data_0215bf74);
        return NULL;
    }
    return *(void **)((u8 *)stream + MEMORY_STREAM_INTERFACE_ID * 4);
}

extern void func_02136ce8(u32, u32, u32);
/* Register the memory stream's error callback and caller context through its locking hooks. */
void func_02136cbc(u32 stream, u32 errorCallback, u32 errorContext) {
    func_021369a8();
    func_02136ce8(stream, errorCallback, errorContext);
    func_021369b4();
}

/* Validate a memory stream and install its error callback and context. */
void func_02136ce8(u32 stream, u32 errorCallback, u32 errorContext) {
    if (stream == 0) {
        func_021369e0(data_0215bf94, data_0215bfa0);
        return;
    }
    if (*(void **)(stream + MEMORY_STREAM_ALLOCATED * 4) == NULL) {
        func_021369e0(data_0215bfbc, data_0215bfc8);
        return;
    }
    *(u32 *)(stream + MEMORY_STREAM_ERROR_CALLBACK * 4) = errorCallback;
    *(u32 *)(stream + MEMORY_STREAM_ERROR_CONTEXT * 4) = errorContext;
}

extern void func_02136d54(void *);
void func_02136d38(void *arg0) {
    func_021369a8();
    func_02136d54(arg0);
    func_021369b4();
}

void func_02136d54(void *stream) {
    /* Validate a memory-backed stream and rewind its available bytes and read offset. */
    if (stream == NULL) {
        func_021369e0(data_0215bfe8, data_0215bff4);
        return;
    }
    if (*(void **)((u8 *)stream + MEMORY_STREAM_ALLOCATED * 4) == NULL) {
        func_021369e0(data_0215c010, data_0215c01c);
        return;
    }
    *(void **)((u8 *)stream + MEMORY_STREAM_AVAILABLE_BYTES * 4) = *(void **)((u8 *)stream + MEMORY_STREAM_SIZE * 4);
    *(void **)((u8 *)stream + MEMORY_STREAM_READ_OFFSET_WORD * 4) = NULL;
}

extern s32 func_02136dd8(void *, void *);
/* Query the memory stream's available bytes between the synchronization hooks. */
s32 func_02136dac(void *stream, void *queryMode) {
    s32 availableBytes;
    func_021369a8();
    availableBytes = func_02136dd8(stream, queryMode);
    func_021369b4();
    return availableBytes;
}

extern void func_021369e0(void *, void *);
extern u8 data_0215c03c[];
extern u8 data_0215c048[];
extern u8 data_0215c064[];
extern u8 data_0215c070[];
/* Query available memory-stream bytes, reporting unsupported query modes to its callback. */
s32 func_02136dd8(void *stream, void *queryMode) {
    s32 mode = (s32)queryMode;
    if (stream == NULL) {
        func_021369e0(data_0215c03c, data_0215c048);
        return 0;
    }
    if (*(u32 *)((u8 *)stream + MEMORY_STREAM_ALLOCATED * 4) == 0) {
        func_021369e0(data_0215c064, data_0215c070);
        return 0;
    }
    if (mode == 1) return *(s32 *)((u8 *)stream + MEMORY_STREAM_AVAILABLE_BYTES * 4);
    if (mode == 0) return 0;
    if (*(void **)((u8 *)stream + MEMORY_STREAM_ERROR_CALLBACK * 4) != NULL) {
        ((void (*)(s32, s32))(*(u32 *)((u8 *)stream + MEMORY_STREAM_ERROR_CALLBACK * 4)))(*(u32 *)((u8 *)stream + MEMORY_STREAM_ERROR_CONTEXT * 4), -3);
    }
    return 0;
}

extern void func_02136e60();
extern void func_02136e94(void *, void *, s32, s32);
/* Reserve a stream read chunk while holding the stream library lock. */
void func_02136e60(void *stream, void *mode, s32 requestedBytes, s32 chunkAddress) {
    func_021369a8();
    func_02136e94(stream, mode, requestedBytes, chunkAddress);
    func_021369b4();
}

