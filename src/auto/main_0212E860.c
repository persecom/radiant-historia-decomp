/* 58 functions from 0x0212E764 to 0x0212F760 (main), found by ds-decomp. */
#include "common.h"
#include "adx_header.h"
#include "svm_callbacks.h"
typedef struct { u32 words[9]; } Config_0212e860;
typedef struct { s32 ptr, len; } Buffer_0212f178;
static inline u32 stack_top_0212e860(u32 size,u32 base) { return ((size+3)&~3)+base; }
extern const u32 data_0214590c;
extern u8 data_02156e0c[], data_02156e4c[];
extern u32 data_0215ce00[], data_02156dd8;
extern Config_0212e860 data_02174500;
extern u8 data_02174548[],data_02174608[],data_021746c8[];
extern void func_021380bc(void *);
extern void func_021385d4(void);
extern void func_021383f4(void (*)(void),s32);
extern void func_02138408(void (*)(void),s32);
extern s32 func_02132ba4(void *,u32 *);
extern void func_0212e634(void),func_0212e670(void),func_0212e69c(void),func_0212e70c(void);
extern void func_020062d8(void *,void (*)(void),s32,u32,u32,u32);
extern const s16 data_02145088[], data_02145288[], data_02145488[], data_02145688[];
extern u32 data_02145910;
extern s32 data_02174798;
extern u8 data_02156e68[], data_02156eb8[], data_02156f08[], data_02156f38[], data_02156f3c[], data_02156f44[];
extern void func_021336a0(void);
extern void func_02133df8(void);

extern u32 data_02156f4c[4];
extern u8 data_0215a0d0[8];
extern u32 data_02174524[0x100];
extern u32 data_021744ec[5];
extern u32 data_021744d8[4];
extern s32 func_02138500(void);
extern void func_0213807c(void);
extern void func_0212eaa4(void);
extern void func_0213808c(void);
extern void func_02006510(s32);
extern void func_0212c4b8(s32);

extern u32 func_0212ea54(void);
extern void func_02013878(void *, s32, u32);
extern void func_0212f178();
extern u32 data_02145914[];

typedef struct {
    u8 pad[0x24];
    s32 (*method)(void *, s32);
} Unk_0212f038;

typedef struct {
    u8 pad[0x24];
    s32 (*method)(void *, s32);
} Vtable_0212f038;

extern void func_021383cc(void);

void func_0212ea64(void);
void func_0212ea90(void);
void func_0212e764(void);
#pragma push
#pragma optimization_level 4

#pragma push
#pragma opt_reorder off
void func_0212e860(void *arg)
{
  u32 value;
  u32 stack;
  u32 base;
  u32 *new_var;
  Config_0212e860 *p;
  p = (Config_0212e860 *)arg;
  u32 zero;
  u32 one;
  (void) (*((volatile const u32 *) (&data_0214590c)));
  if (!p)
  {
    func_021380bc(data_02156e0c);
    return;
  }
  func_0212ea64();
  if (func_0212ea54() != 1)
  {
    return;
  }
  data_02174524[0x264 / 4] = data_0215ce00[1];
  if (data_02174524[8] != 2)
  {
    data_02174524[8] = 2;
  }
  func_021385d4();
  func_021383f4(func_0212e634, 0);
  func_02138408(func_0212e670, 0);
  if (func_02132ba4(data_02156e4c, &value) == 0)
  {
    data_02156dd8 = value;
  }
  else
  {
    data_02156dd8 = 15;
  }
  data_02174500 = *p;
  zero = 0;
  one = 1;
  data_02174524[6] = zero;
  data_02174524[7] = zero;
  data_02174524[2] = one;
  func_0212ea90();
  new_var = data_021744d8;
  stack = p->words[3];
  base = ((volatile Config_0212e860 *) p)->words[6];
  stack = ((stack + 3) & (~3)) + base;
  func_020062d8(data_02174548, func_0212e69c, zero, stack, base, new_var[10]);
  data_02174524[4] = one;
  data_02174524[5] = zero;
  func_020062d8(data_02174608, func_0212e70c, zero, ((p->words[4] + 3) & (~3)) + p->words[7], p->words[7], new_var[11]);
  if (data_02174524[8] != 2)
  {
    data_02174524[0] = zero;
    data_02174524[1] = one;
    return;
  }
  data_02174524[0] = one;
  data_02174524[1] = zero;
  func_020062d8(data_021746c8, func_0212e764, zero, ((p->words[5] + 3) & (~3)) + p->words[8], p->words[8], new_var[12]);
}
#pragma pop
BOOL func_0212ea3c(void) {
    return func_0212ea54() != 0;
}

extern u32 data_021744d8[4];
u32 func_0212ea54(void) {
    return data_021744d8[0];
}

void func_0212ea64(void) {
    data_021744d8[0]++;
}

void func_0212ea7c(void) {
    data_02174524[3] = 1;
}

void func_0212ea90(void) {
    data_02174524[3] = 0;
}

void func_0212eaa4(void) {
    /* Invoke the optional SVM server startup callback with its registered argument. */
    if (data_021744d8[SVM_STARTUP_CALLBACK] != 0) {
        ((void (*)(u32))data_021744d8[SVM_STARTUP_CALLBACK])(data_021744d8[SVM_STARTUP_ARGUMENT]);
    }
}

extern void func_02134748(void);
void func_0212eac8(void) {
    func_02134748();
}

extern void func_021347e8(void);
void func_0212ead4(void) {
    func_021347e8();
}

extern void func_0213473c(void);
void func_0212eae0(void) {
    func_0213473c();
}

extern void func_02134908(void);
void func_0212eaec(void) {
    func_02134908();
}

extern void func_021359e4(void *);
extern void func_02134b34(void *);
void func_0212eaf8(void *arg0) {
    func_021359e4(arg0);
    func_02134b34(arg0);
}

extern void func_02134c00(void);
void func_0212eb10(void) {
    func_02134c00();
}

extern s32 func_02134cb4(void *, void *, s32);
s32 func_0212eb1c(void *arg0, void *arg1) {
    return func_02134cb4(arg0, arg1, 1);
}

extern void func_02134efc(void);
void func_0212eb2c(void) {
    func_02134efc();
}

extern void func_02134f18(void);
void func_0212eb38(void) {
    func_02134f18();
}

extern void func_02134f34(void);
void func_0212eb44(void) {
    func_02134f34();
}

extern void func_0213551c(void);
void func_0212eb50(void) {
    func_0213551c();
}

extern void func_02135558(void);
void func_0212eb5c(void) {
    func_02135558();
}

extern void func_02135564(void);
void func_0212eb68(void) {
    func_02135564();
}

extern void func_02135650(void);
void func_0212eb74(void) {
    func_02135650();
}

extern void func_02135698(void);
void func_0212eb80(void) {
    func_02135698();
}

extern void func_02135724(void);
void func_0212eb8c(void) {
    func_02135724();
}

extern void func_02135730(void);
void func_0212eb98(void) {
    func_02135730();
}

extern void func_02135744(void);
void func_0212eba4(void) {
    func_02135744();
}

extern void func_0213575c(void);
void func_0212ebb0(void) {
    func_0213575c();
}

void func_0212ebbc(void) {
}

s32 func_0212ebc0(void) {
    return 0;
}

void func_0212ebc8(void *arg0, void *arg1) {
    func_0212bda8(arg1);
}

void func_0212ebd8(void) {
    /* Validate OS services and register MFS/NITRO devices for ADXTWL file access. */
    if (func_0200788c(data_02145910) != 0 && func_02007a68() != 1) {
        func_0212bda8(data_02156e68);
        return;
    }
    if (func_020062c8() != 1) {
        func_0212bda8(data_02156eb8);
        return;
    }
    if (data_02174798 == 1) {
        func_0212bda8(data_02156f08);
        return;
    }
    func_02133e04();
    func_02133578(func_0212ebc8, 0);
    func_02132cbc(data_02156f38, func_021336a0, 0);
    func_02132cbc(data_02156f3c, func_02133df8, 0);
    func_02132e4c(data_02156f44);
    data_02174798 = 1;
}

void func_0212ecb0(u8 *encodedHeader, u8 *decodedHeader) {
    /* Decode the ADX format bytes, sample information, cutoff, version and flags. */
    s8 *signedHeader = (s8 *)encodedHeader;
    decodedHeader[0] = signedHeader[0];
    decodedHeader[1] = signedHeader[1];
    decodedHeader[2] = signedHeader[2];
    decodedHeader[3] = signedHeader[3];
    *(u32 *)(decodedHeader + ADX_DECODED_SAMPLE_RATE) = (encodedHeader[4] << 24) | (encodedHeader[5] << 16) | (encodedHeader[6] << 8) | encodedHeader[7];
    *(u32 *)(decodedHeader + ADX_DECODED_SAMPLE_COUNT) = (encodedHeader[8] << 24) | (encodedHeader[9] << 16) | (encodedHeader[10] << 8) | encodedHeader[11];
    *(u16 *)(decodedHeader + ADX_DECODED_HIGH_PASS_CUTOFF) = (encodedHeader[0xc] << 8) | encodedHeader[0xd];
    decodedHeader[ADX_DECODED_VERSION] = signedHeader[0xe];
    decodedHeader[ADX_DECODED_FLAGS] = signedHeader[0xf];
}

void func_0212ed3c(u8 *arg0, u8 *arg1) {
    *(u16 *)(arg1 + 0xe) = (arg0[2] << 8) | arg0[3];
}

void func_0212ed50(u8 *encodedLoop, u8 *decodedLoop) {
    /* Convert one ADX loop record's two halfwords and four words from big endian. */
    *(u16 *)(decodedLoop + 0) = (encodedLoop[0] << 8) | encodedLoop[1];
    *(u16 *)(decodedLoop + 2) = (encodedLoop[2] << 8) | encodedLoop[3];
    *(u32 *)(decodedLoop + 4) = (encodedLoop[4] << 24) | (encodedLoop[5] << 16) | (encodedLoop[6] << 8) | encodedLoop[7];
    *(u32 *)(decodedLoop + 8) = (encodedLoop[8] << 24) | (encodedLoop[9] << 16) | (encodedLoop[10] << 8) | encodedLoop[11];
    *(u32 *)(decodedLoop + 0xc) = (encodedLoop[0xc] << 24) | (encodedLoop[0xd] << 16) | (encodedLoop[0xe] << 8) | encodedLoop[0xf];
    *(u32 *)(decodedLoop + 0x10) = (encodedLoop[0x10] << 24) | (encodedLoop[0x11] << 16) | (encodedLoop[0x12] << 8) | encodedLoop[0x13];
}

void func_0212ee04(u8 *encodedRecord, u8 *decodedRecord) {
    /* Decode channel fields, preserving values whose signed presence field is absent. */
    s8 *signedRecord = (s8 *)encodedRecord;
    s8 present;
    *(u16 *)(decodedRecord + ADX_CHANNEL_HALFWORD_PRESENT) = (encodedRecord[0] << 8) | encodedRecord[1];
    if (*(s16 *)(decodedRecord + ADX_CHANNEL_HALFWORD_PRESENT) > 0) {
        *(u16 *)(decodedRecord + ADX_CHANNEL_HALFWORD_VALUE) = (encodedRecord[2] << 8) | encodedRecord[3];
    }
    present = signedRecord[ADX_CHANNEL_BYTE_PAIR_0];
    decodedRecord[ADX_CHANNEL_BYTE_PAIR_0] = present;
    if (present > 0) {
        decodedRecord[5] = signedRecord[5];
    }
    present = signedRecord[ADX_CHANNEL_BYTE_PAIR_1];
    decodedRecord[ADX_CHANNEL_BYTE_PAIR_1] = present;
    if (present > 0) {
        decodedRecord[7] = signedRecord[7];
    }
    present = signedRecord[ADX_CHANNEL_BYTE_PAIR_2];
    decodedRecord[ADX_CHANNEL_BYTE_PAIR_2] = present;
    if (present > 0) {
        decodedRecord[9] = signedRecord[9];
    }
    present = signedRecord[ADX_CHANNEL_BYTE_PAIR_3];
    decodedRecord[ADX_CHANNEL_BYTE_PAIR_3] = present;
    if (present > 0) {
        decodedRecord[11] = signedRecord[11];
    }
}

#pragma opt_common_subs off
s32 func_0212ee80(u8 *source, s32 sourceSize, s32 *headerLength, u8 *decodedHeader) {
    /* Decode a big-endian ADX header, its loop metadata, and channel records. */
    s32 recordIndex;
    u8 *cursor = source;
    u8 *header = decodedHeader;
    s32 remaining;
    s16 loopCount;
    if (headerLength) *headerLength = 0;
    if (sourceSize < 4) return ADX_ERROR_TRUNCATED;
    if ((u16)((cursor[0] << 8) | cursor[1]) != ADX_HEADER_MAGIC) return ADX_ERROR_BAD_MAGIC;
    remaining = (cursor[2] << 8) | cursor[3];
    if (headerLength) *headerLength = remaining;
    if (!header) return 0;
    if (sourceSize < remaining + 4) return ADX_ERROR_FORMAT;
    if (remaining - 6 < 16) return ADX_ERROR_FORMAT;
    func_0212ecb0(cursor + 4, header);
    cursor += ADX_LOOP_METADATA_OFFSET;
    remaining -= 0x16;
    if (*(s8 *)(header + ADX_DECODED_VERSION) == 4) {
        cursor += 12;
        remaining -= 12;
    }
    if (remaining < 4) return 0;
    func_0212ed3c(cursor, header);
    cursor += 4;
    loopCount = *(s16 *)(header + ADX_DECODED_LOOP_COUNT);
    if (remaining < loopCount * ADX_LOOP_RECORD_BYTES) return 0;
    for (recordIndex = 0; recordIndex < loopCount; recordIndex++) {
        func_0212ed50(cursor, header + ADX_DECODED_LOOPS + recordIndex * ADX_LOOP_RECORD_BYTES);
        loopCount = *(s16 *)(header + ADX_DECODED_LOOP_COUNT);
    }
    remaining -= loopCount * ADX_LOOP_RECORD_BYTES;
    for (recordIndex = 0; recordIndex < *(s8 *)(header + ADX_DECODED_CHANNEL_COUNT); recordIndex++) {
        if (remaining < 12) return 0;
        func_0212ee04(cursor, header + ADX_DECODED_CHANNEL_RECORDS + recordIndex * ADX_CHANNEL_RECORD_BYTES);
        cursor += 12;
        remaining -= 12;
    }
    return 0;
}
#pragma opt_common_subs on
/* Return the default decoder work buffer and its capacity to optional outputs. */
void func_0212efe8(u32 *workBuffer, u32 *workBytes) {
    if (workBuffer != NULL) {
        *workBuffer = data_02156f4c[ADX_DEFAULT_WORK_BUFFER];
    }
    if (workBytes != NULL) {
        *workBytes = data_02156f4c[ADX_DEFAULT_WORK_BYTES];
    }
}

/* Return the default secondary work buffer and its capacity to optional outputs. */
void func_0212f010(u32 *workBuffer, u32 *workBytes) {
    if (workBuffer != NULL) {
        *workBuffer = data_02156f4c[ADX_DEFAULT_SECONDARY_WORK_BUFFER];
    }
    if (workBytes != NULL) {
        *workBytes = data_02156f4c[ADX_DEFAULT_SECONDARY_WORK_BYTES];
    }
}

/* Create an aligned bit reader over both buffers of an audio stream. */
u32 *func_0212f038(void *stream, u8 *work, s32 workBytes) {
    u32 *reader;
    s32 zero;
    s32 bufferedBytes;
    s32 freeBytes;
    s32 capacity;
    if (workBytes < AUDIO_BIT_READER_WORK_BYTES) {
        return NULL;
    }
    reader = (u32 *)(((u32)work + 7) & ~7);
    zero = 0;
    func_02013878(reader, zero, AUDIO_BIT_READER_BYTES);
    reader[AUDIO_BIT_READER_STREAM] = (u32)stream;
    reader[AUDIO_BIT_READER_POSITION] = zero;
    bufferedBytes = ((Vtable_0212f038 *)*(void **)stream)->method(stream, 1);
    freeBytes = ((Vtable_0212f038 *)*(void **)stream)->method(stream, 0);
    capacity = bufferedBytes + freeBytes;
    reader[AUDIO_BIT_READER_CAPACITY] = capacity;
    reader[AUDIO_BIT_READER_REFILL_BYTES] = capacity / 4;
    reader[AUDIO_BIT_READER_BYTES_LEFT] = zero;
    reader[AUDIO_BIT_READER_SPAN] = zero;
    reader[AUDIO_BIT_READER_SPAN_LENGTH] = zero;
    reader[AUDIO_BIT_READER_CURSOR] = zero;
    reader[AUDIO_BIT_READER_ACTIVE] = 1;
    return reader;
}

void func_0212f0d4(void *arg0) {
    if (arg0 == NULL) {
        return;
    }
    func_02013878(arg0, 0, 0x2c);
}

/* Reset an audio bit reader for a stream and derive its refill size from total capacity. */
void func_0212f0f0(u32 *reader, void *stream) {
    s32 zero;
    s32 one;
    s32 bufferedBytes;
    s32 freeBytes;
    s32 capacity;
    if (reader == NULL) {
        return;
    }
    zero = 0;
    one = 1;
    func_02013878(reader, zero, AUDIO_BIT_READER_BYTES);
    reader[AUDIO_BIT_READER_STREAM] = (u32)stream;
    reader[AUDIO_BIT_READER_POSITION] = zero;
    bufferedBytes = ((Vtable_0212f038 *)*(void **)stream)->method(stream, one);
    freeBytes = ((Vtable_0212f038 *)*(void **)stream)->method(stream, zero);
    capacity = bufferedBytes + freeBytes;
    reader[AUDIO_BIT_READER_CAPACITY] = capacity;
    reader[AUDIO_BIT_READER_REFILL_BYTES] = capacity / 4;
    reader[AUDIO_BIT_READER_BYTES_LEFT] = zero;
    reader[AUDIO_BIT_READER_SPAN] = zero;
    reader[AUDIO_BIT_READER_SPAN_LENGTH] = zero;
    reader[AUDIO_BIT_READER_CURSOR] = zero;
    reader[AUDIO_BIT_READER_ACTIVE] = one;
}

void func_0212f384(s32 *, s32, s32 *, s32 *);
/* Refill the big-endian bit accumulator from the stream's buffered bytes. */
void func_0212f178(u8 *reader) {
    s32 bytesToRead = (32 - *(s32 *)(reader+0xc)) / 8;
    StreamByteSpan consumedSpan, remainingSpan;
    void *stream;
    if (*(s32 *)(reader+0x24) < 4) {
        consumedSpan = *(StreamByteSpan *)(reader+0x1c);
        if (consumedSpan.len) {
            func_0212f384((s32 *)&consumedSpan, consumedSpan.len-*(s32 *)(reader+0x24), (s32 *)&consumedSpan, (s32 *)&remainingSpan);
            stream = *(void **)(reader+4);
            ((void (*)(void *,s32,s32 *))(*(u32 **)stream)[8])(stream,0,(s32 *)&consumedSpan);
            stream = *(void **)(reader+4);
            ((void (*)(void *,s32,s32 *))(*(u32 **)stream)[7])(stream,1,(s32 *)&remainingSpan);
        }
        stream = *(void **)(reader+4);
        ((void (*)(void *,s32,s32,s32 *))(*(u32 **)stream)[6])(stream,1,*(s32 *)(reader+0x18),(s32 *)(reader+0x1c));
        *(s32 *)(reader+0x28) = *(s32 *)(reader+0x1c);
        *(s32 *)(reader+0x24) = *(s32 *)(reader+0x20);
    }
    if (bytesToRead >= *(s32 *)(reader+0x24)) bytesToRead = *(s32 *)(reader+0x24);
    if (bytesToRead == 3) {
        u8 *source = *(u8 **)(reader+0x28);
        u32 bits = *(u32 *)(reader+8);
        bits = source[0] | (bits << 8);
        bits = source[1] | (bits << 8);
        bits = source[2] | (bits << 8);
        *(u8 **)(reader+0x28) = source + 3;
        *(u32 *)(reader+8) = bits;
        *(s32 *)(reader+0xc) += 24;
        *(s32 *)(reader+0x24) -= 3;
    }
    else if (bytesToRead == 2) {
        u8 *source = *(u8 **)(reader+0x28);
        u32 bits = *(u32 *)(reader+8);
        bits = source[0] | (bits << 8);
        bits = source[1] | (bits << 8);
        *(u8 **)(reader+0x28) = source + 2;
        *(u32 *)(reader+8) = bits;
        *(s32 *)(reader+0xc) += 16;
        *(s32 *)(reader+0x24) -= 2;
    }
    else if (bytesToRead == 1) {
        u8 *source = *(u8 **)(reader+0x28);
        u32 bits = *(u32 *)(reader+8);
        bits = source[0] | (bits << 8);
        *(u8 **)(reader+0x28) = source + 1;
        *(u32 *)(reader+8) = bits;
        *(s32 *)(reader+0xc) += 8;
        *(s32 *)(reader+0x24) -= 1;
    }
    else if (bytesToRead == 4) {
        u8 *source = *(u8 **)(reader+0x28);
        u32 bits = *(u32 *)(reader+8);
        bits = source[0] | (bits << 8);
        bits = source[1] | (bits << 8);
        bits = source[2] | (bits << 8);
        bits = source[3] | (bits << 8);
        *(u8 **)(reader+0x28) = source + 4;
        *(u32 *)(reader+8) = bits;
        *(s32 *)(reader+0xc) += 32;
        *(s32 *)(reader+0x24) -= 4;
    }
}

/* Split a byte span into a prefix of at most maxBytes and its remaining suffix. */
void func_0212f384(s32 *sourceSpan, s32 maxBytes, s32 *prefixSpan, s32 *suffixSpan) {
    s32 address = *(volatile s32 *)sourceSpan;
    s32 length = *(volatile s32 *)(sourceSpan + STREAM_SPAN_LENGTH);
    s32 remainingBytes;
    *(volatile s32 *)prefixSpan = address;
    *(volatile s32 *)(prefixSpan + STREAM_SPAN_LENGTH) = length;
    suffixSpan[STREAM_SPAN_LENGTH] = length;
    if (prefixSpan[STREAM_SPAN_LENGTH] > maxBytes) {
        prefixSpan[STREAM_SPAN_LENGTH] = maxBytes;
    }
    remainingBytes = suffixSpan[STREAM_SPAN_LENGTH] - prefixSpan[STREAM_SPAN_LENGTH];
    suffixSpan[STREAM_SPAN_LENGTH] = remainingBytes;
    suffixSpan[STREAM_SPAN_ADDRESS] = (remainingBytes == 0) ? 0 : (prefixSpan[STREAM_SPAN_ADDRESS] + prefixSpan[STREAM_SPAN_LENGTH]);
}

/* Refill the audio bit accumulator if needed and report whether enough bits are available. */
BOOL func_0212f3cc(u8 *reader, s32 requiredBits) {
    if (*(s32 *)(reader + AUDIO_BIT_READER_BIT_COUNT * sizeof(u32)) < requiredBits) {
        ((void (*)(void *, s32))func_0212f178)(reader, requiredBits);
    }
    if (requiredBits > *(s32 *)(reader + AUDIO_BIT_READER_BIT_COUNT * sizeof(u32))) {
        return FALSE;
    }
    return TRUE;
}

extern void func_0212f178();
extern u32 data_02145914[];
#pragma push
#pragma opt_lifetimes on
