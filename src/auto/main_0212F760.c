/* 21 functions from 0x0212F760 to 0x02130300 (main), found by ds-decomp. */
#include "common.h"
#include "adx_header.h"
typedef struct { u16 a,b; } PairF994;
typedef struct { u8 bytes[8]; } BytesF994;
extern u8 data_021747ac[], data_021747b0[];
extern s32 func_0212ee80(void *,s32,void *,void *);
extern void func_0212f6e4(void *,void *,void *);

extern s32 func_02130300(void *, void *, void *, void *, s32, s32, s32);
extern s32 func_02139b34(s32, s32, s32, void *);
extern s32 func_0212f558(s32, s32);
extern void func_0213246c(void *);
extern void func_02013878(void *, s32, u32);
extern void func_0212f8b8(void *);
extern s32 func_0212f4b0(void *);
extern s32 func_0212f3cc(void *, s32);
extern s32 func_0212fd54(void *, void *);
extern void func_0212fe64(void *, void *);
extern void func_0212ff10(void *, void *, void *);
extern void func_02130018(void *, void *, void *, void *, void *);
extern u32 data_0215a0a0[3][4];
extern u32 data_0215a05c[2][4];

extern void func_0213235c(void);
extern u32 data_021747a0[3];
extern void func_0213236c(void);
extern void func_0213240c(void);
extern void *func_02132424(void *, u32);
extern void func_02013878(void *, s32, u32);
void func_0212f760(void) {
    func_0213235c();
}

/* Acquire a decoder reference, initializing the shared audio tables for the first user. */
void func_0212f76c(void) {
    if (data_021747a0[AUDIO_DECODER_REFERENCE_COUNT] == 0) {
        func_0213236c();
    }
    data_021747a0[AUDIO_DECODER_REFERENCE_COUNT]++;
}

/* Release the shared synthesis-table reference when the last decoder user exits. */
void func_0212f79c(void) {
    if (--data_021747a0[AUDIO_DECODER_REFERENCE_COUNT] == 0) {
        func_0213240c();
    }
}

u8 *func_0212f7c0(u8 *decoder, u32 bufferLimit) {
    /* Initialize a decoder and its aligned workspace within the supplied memory. */
    u8 *alignedDecoder = (u8 *)(((u32)decoder + 7) & ~7);
    u8 *decoderEnd;
    u8 *workspaceStart;
    void *workspace;
    u32 outputAddress;

    func_02013878(alignedDecoder, 0, AUDIO_DECODER_BYTES);
    decoderEnd = alignedDecoder + 0x22c + 0x800;
    workspaceStart = (u8 *)(((u32)decoderEnd + 7) & ~7);
    if ((u32)workspaceStart + AUDIO_DECODER_WORKSPACE_BYTES < bufferLimit) {
        return NULL;
    }
    workspace = func_02132424(workspaceStart, AUDIO_DECODER_WORKSPACE_BYTES);
    *(void **)(decoder + AUDIO_DECODER_WORKSPACE) = workspace;
    if (workspace == NULL) {
        return NULL;
    }
    outputAddress = (u32)(decoder + 0x23) & ~0x1f;
    *(u32 *)decoder = outputAddress;
    *(u8 *)(decoder + ADX_STREAM_INFO_OFFSET) = 0;
    *(u8 *)(decoder + ADX_STREAM_INFO_OFFSET + 1) = 0;
    *(u8 *)(decoder + ADX_STREAM_INFO_OFFSET + 2) = 0;
    *(u8 *)(decoder + ADX_STREAM_INFO_OFFSET + 3) = 0;
    *(u8 *)(decoder + ADX_STREAM_INFO_OFFSET + 4) = 0;
    *(u8 *)(decoder + ADX_STREAM_INFO_OFFSET + 5) = 0;
    *(u8 *)(decoder + ADX_STREAM_INFO_OFFSET + 6) = 0;
    *(u8 *)(decoder + ADX_STREAM_INFO_OFFSET + 7) = 0;
    *(u32 *)(decoder + AUDIO_DECODER_CONFIG_1A4) = data_021747a0[2];
    *(u8 *)(decoder + AUDIO_DECODER_SAMPLE_BITS) = AUDIO_DECODER_DEFAULT_SAMPLE_BITS;
    *(u8 *)(decoder + AUDIO_DECODER_ACTIVE) = 1;
    return decoder;
}

/* Clear the decode workspace and reset the entire audio decoder. */
void func_0212f880(u8 *decoder) {
    void *workspace = *(void **)(decoder + AUDIO_DECODER_WORKSPACE);
    if (workspace != NULL) {
        *(void **)(decoder + AUDIO_DECODER_WORKSPACE) = NULL;
        func_0213246c(workspace);
    }
    func_02013878(decoder, 0, AUDIO_DECODER_BYTES);
}

/* Clear stream decoding state and reinitialize the existing decode workspace. */
void func_0212f8b8(void *decoderState) {
    u8 *decoder = (u8 *)decoderState;
    void *savedWorkspace = *(void **)(decoder + AUDIO_DECODER_WORKSPACE);
    func_02013878(decoder + AUDIO_DECODER_HEADER, 0, AUDIO_DECODER_HEADER_BYTES);
    func_02013878(decoder + ADX_STREAM_INFO_OFFSET, 0, AUDIO_DECODER_INFO_BYTES);
    func_02013878(decoder + AUDIO_DECODER_TABLE_0, 0, AUDIO_DECODER_TABLE_BYTES);
    func_02013878(decoder + AUDIO_DECODER_TABLE_1, 0, AUDIO_DECODER_TABLE_BYTES);
    func_02013878(decoder + AUDIO_DECODER_HISTORY_0, 0, AUDIO_DECODER_HISTORY_BYTES);
    func_02013878(*(void **)(decoder + 0x0), 0, AUDIO_DECODER_OUTPUT_BYTES);
    func_02013878(decoder + AUDIO_DECODER_HISTORY_1, 0, AUDIO_DECODER_HISTORY_BYTES);
    {
        void *workspace = *(void **)(decoder + AUDIO_DECODER_WORKSPACE);
        *(u8 *)(decoder + AUDIO_DECODER_HEADER_READY) = 0;
        *(u32 *)(decoder + AUDIO_DECODER_BUFFERED_COUNT) = 0;
        if (workspace == NULL) {
            return;
        }
        *(void **)(decoder + AUDIO_DECODER_WORKSPACE) = NULL;
        func_0213246c(workspace);
        *(void **)(decoder + AUDIO_DECODER_WORKSPACE) = func_02132424(savedWorkspace, AUDIO_DECODER_WORKSPACE_BYTES);
    }
}

void func_0212f97c(u8 *a0, u32 a1) {
    func_0212f8b8(a0);
    *(u32 *)(a0 + 0x1b0) = a1;
}

/* Read the ADX header and restore loop metadata and encryption key state. */
void func_0212f994(u8 *decoder) {
u8 *headerEnd; u8 *info; u8 *headerWrite; register u8 *bitReader;
bitReader=*(u8 **)(decoder+0x1b0); info=decoder+0x1e8;
if(!bitReader) return;
{
u32 header[16]={0};
s32 payloadSize=0;
headerWrite=data_021747ac;
headerEnd=data_021747b0;
while(headerWrite!=headerEnd) { u32 value=func_0212f3fc(bitReader,8); *headerWrite=value; headerWrite++; }
AdxHeader_Parse(data_021747ac,4,&payloadSize,0);
headerEnd+=payloadSize;
while(headerWrite!=headerEnd) { u32 value=func_0212f3fc(bitReader,8); *headerWrite=value; headerWrite++; }
if(AdxHeader_Parse(data_021747ac,512,&payloadSize,header)<0) return;
*(s32 *)(info+4)=*((s8 *)header+3);
*(u32 *)(info+8)=header[1];
*(u32 *)(info+12)=header[2];
*(AdxLoopFieldPair *)(info+28)=*(AdxLoopFieldPair *)((u8 *)header+36);
*(AdxLoopFieldPair *)(info+32)=*(AdxLoopFieldPair *)((u8 *)header+40);
*(AdxLoopFieldPair *)(info+36)=*(AdxLoopFieldPair *)((u8 *)header+44);
*(AdxLoopFieldPair *)(info+40)=*(AdxLoopFieldPair *)((u8 *)header+48);
*(AdxLoopFieldPair *)(info+44)=*(AdxLoopFieldPair *)((u8 *)header+52);
*(AdxLoopFieldPair *)(info+48)=*(AdxLoopFieldPair *)((u8 *)header+56);
*(u32 *)info=1;
if(*((s8 *)header+61)>=16) {
*(u16 *)(info+52)=0;
func_0212f6e4(info+54,info+56,info+58);
} else if(*((s8 *)header+61)>=8) {
{ u32 count; u8 *keySource; u8 *keyDest; keyDest=info+52; keySource=decoder+0xa24; count=4; do { u8 first=keySource[0],second=keySource[1]; keySource+=2; keyDest[1]=second; *keyDest=first; keyDest+=2; } while(--count); }
} else {
info[52]=0;
info[53]=0;
info[54]=0;
info[55]=0;
info[56]=0;
info[57]=0;
info[58]=0;
info[59]=0;
}}}

extern void func_0213246c(void *);
extern void func_0212f8b8(void *);
extern s32 func_0212f4b0(void *);
extern s32 func_0212f3cc(void *, s32);
extern s32 func_0212fd54(void *, void *);
extern void func_0212fe64(void *, void *);
extern void func_0212ff10(void *, void *, void *);
extern void func_02130018(void *, void *, void *, void *, void *);
s32 func_0212fb8c(u8 *decoder) {
    /* Find an MPEG frame and read its header, bit allocations and scale factors. */
    void *reader = *(void **)(decoder + AUDIO_DECODER_READER);
    s32 syncResult;
    if (reader == NULL) {
        return -1;
    }
    syncResult = func_0212f4b0(reader);
    if (syncResult == -1) {
        return -1;
    }
    if (syncResult != 1) {
        return 1;
    }
    if (func_0212f3cc(*(void **)(decoder + AUDIO_DECODER_READER), AUDIO_MPEG_HEADER_BITS) == 0) {
        return -1;
    }
    if (func_0212fd54(*(void **)(decoder + AUDIO_DECODER_READER), decoder + AUDIO_DECODER_HEADER) < 0) {
        return -1;
    }
    func_0212fe64(decoder + AUDIO_DECODER_HEADER, decoder + AUDIO_DECODER_FRAME_INFO);
    func_0212ff10(*(void **)(decoder + AUDIO_DECODER_READER), decoder + AUDIO_DECODER_FRAME_INFO, decoder + AUDIO_DECODER_TABLE_0);
    func_02130018(*(void **)(decoder + AUDIO_DECODER_READER), decoder + AUDIO_DECODER_FRAME_INFO, decoder + AUDIO_DECODER_TABLE_0, decoder + AUDIO_DECODER_TABLE_1, decoder + AUDIO_DECODER_HISTORY_0);
    *(u8 *)(decoder + AUDIO_DECODER_HEADER_READY) = 1;
    *(u32 *)(decoder + AUDIO_DECODER_BUFFERED_COUNT) = 0;
    return 0;
}

s32 func_0212fc44(u8 *arg0) {
    return *(u32 *)(arg0 + 0x1ac) == 0xc;
}

s32 func_0212fc58(u8 *decoder, u8 *output) {
    /* Decode one MPEG sample triplet and synthesize its three 32-sample blocks. */
    s32 blockIndex = *(s32 *)(decoder + AUDIO_DECODER_BUFFERED_COUNT);
    s32 sampleBlock;

    if (blockIndex == 0xc) {
        return 0;
    }
    func_02130300(*(void **)(decoder + AUDIO_DECODER_READER), decoder + AUDIO_DECODER_FRAME_INFO, decoder + AUDIO_DECODER_TABLE_0, decoder + AUDIO_DECODER_HISTORY_0, blockIndex >> 2, *(s32 *)(decoder + 0x0), *(s32 *)(decoder + AUDIO_DECODER_CONFIG_1A4));
    for (sampleBlock = 0; sampleBlock < 3; sampleBlock++) {
        func_02139b34(*(s32 *)(decoder + AUDIO_DECODER_WORKSPACE), *(s32 *)(decoder + 0x0) + sampleBlock * 0x40, 0, output + sampleBlock * 0x40);
    }
    *(s32 *)(decoder + AUDIO_DECODER_BUFFERED_COUNT) = *(s32 *)(decoder + AUDIO_DECODER_BUFFERED_COUNT) + 1;
    return 0x60;
}

s8 func_0212fcf0(u8 *a0) {
    return *(s8 *)(a0 + 0x1ab);
}

extern s32 func_0212fd20(void);
void func_0212fcfc(void) {
    func_0212fd20();
}

u32 func_0212fd08(u8 *a0) {
    if (*(s8 *)(a0 + 0x1a9) == 0) {
        return 0;
    }
    return *(u32 *)(a0 + 0x1f4);
}

s32 func_0212fd20(void) {
    return 0x60;
}

/* Save the eight-byte key used when decoding the stream header. */
void func_0212fd28(u8 *decoder, u8 *key) {
    *(AdxSavedKey *)(decoder + ADX_STREAM_SAVED_KEY_OFFSET) = *(AdxSavedKey *)key;
}

extern s32 func_0212f3fc(u8 *, s32);
s32 func_0212fd54(void *bitReader, void *parsedHeader) {
    /* Read the MPEG audio header and accept only mono frames with no mode extension. */
    u8 *reader = bitReader;
    u8 *header = parsedHeader;
    *(s32 *)(header + MPEG_HEADER_VERSION_ID) = func_0212f3fc(reader, 1);
    *(s32 *)(header + MPEG_HEADER_LAYER) = 4 - func_0212f3fc(reader, 2);
    *(s32 *)(header + MPEG_HEADER_CRC_PRESENT) = func_0212f3fc(reader, 1) == 0;
    *(s32 *)(header + MPEG_HEADER_BITRATE_INDEX) = func_0212f3fc(reader, 4);
    *(s32 *)(header + MPEG_HEADER_SAMPLE_RATE_INDEX) = func_0212f3fc(reader, 2);
    *(s32 *)(header + MPEG_HEADER_PADDING) = func_0212f3fc(reader, 1);
    *(s32 *)(header + MPEG_HEADER_PRIVATE) = func_0212f3fc(reader, 1);
    *(s32 *)(header + MPEG_HEADER_CHANNEL_MODE) = func_0212f3fc(reader, 2);
    *(s32 *)(header + MPEG_HEADER_MODE_EXTENSION) = func_0212f3fc(reader, 2);
    *(s32 *)(header + MPEG_HEADER_COPYRIGHT) = func_0212f3fc(reader, 1);
    *(s32 *)(header + MPEG_HEADER_ORIGINAL) = func_0212f3fc(reader, 1);
    *(s32 *)(header + MPEG_HEADER_EMPHASIS) = func_0212f3fc(reader, 2);
    if (*(s32 *)(header + MPEG_HEADER_CHANNEL_MODE) != MPEG_CHANNEL_MONO || *(s32 *)(header + MPEG_HEADER_MODE_EXTENSION) != 0) {
        return -1;
    }
    return 0;
}

s32 func_0212fe50(s32 a0, s32 a1, s32 a2) {
    return func_0212f558(0, a2);
}

/* Derive channel count, sample rate and subband bounds from the parsed MPEG header. */
void func_0212fe64(void *parsedHeader, void *frameInfo) {
    u8 *header = (u8 *)parsedHeader;
    u8 *info = (u8 *)frameInfo;
    if (*(s32 *)(info + AUDIO_FRAME_PRECONFIGURED) == 0) {
        if (*(s32 *)(header + MPEG_HEADER_CHANNEL_MODE) == MPEG_CHANNEL_MONO) {
            *(s32 *)(info + AUDIO_FRAME_CHANNELS) = 1;
        } else {
            *(s32 *)(info + AUDIO_FRAME_CHANNELS) = 2;
        }
    }
    if (*(s32 *)(header + MPEG_HEADER_LAYER) == 2) {
        *(s32 *)(info + AUDIO_ALLOCATION_SUBBAND_LIMIT) = func_0212fe50((s32)header, *(s32 *)(info + AUDIO_FRAME_CHANNELS), (s32)(info + AUDIO_ALLOCATION_TABLE));
    } else {
        *(s32 *)(info + AUDIO_ALLOCATION_SUBBAND_LIMIT) = 0x20;
    }
    if (*(s32 *)(header + MPEG_HEADER_CHANNEL_MODE) == 1) {
        *(s32 *)(info + AUDIO_ALLOCATION_JOINT_STEREO_BOUND) = data_0215a0a0[*(s32 *)(header + MPEG_HEADER_LAYER)][*(s32 *)(header + MPEG_HEADER_MODE_EXTENSION)];
    } else {
        *(s32 *)(info + AUDIO_ALLOCATION_JOINT_STEREO_BOUND) = *(s32 *)(info + AUDIO_ALLOCATION_SUBBAND_LIMIT);
    }
    if (*(s32 *)(info + AUDIO_FRAME_PRECONFIGURED) != 0) {
        return;
    }
    *(s32 *)(info + AUDIO_FRAME_SAMPLE_RATE) = data_0215a05c[*(s32 *)(header + MPEG_HEADER_VERSION_ID)][*(s32 *)(header + MPEG_HEADER_SAMPLE_RATE_INDEX)];
}

/* Read per-subband bit allocations, sharing joint-stereo bands and clearing unused bands. */
void func_0212ff10(void *bitstream, void *allocationInfo, void *allocationOutput) {
    s32 subband, channel;
    s32 channels;
    u8 *entry;
    u8 *info = allocationInfo;
    u8 *table = *(u8 **)(info + AUDIO_ALLOCATION_TABLE);
    s32 jointStereoBound = *(s32 *)(info + AUDIO_ALLOCATION_JOINT_STEREO_BOUND);
    s32 subbandLimit = *(s32 *)(info + AUDIO_ALLOCATION_SUBBAND_LIMIT);
    channels = *(s32 *)(info + AUDIO_ALLOCATION_CHANNELS);
    s32 (*bitAllocation)[AUDIO_SUBBAND_COUNT] = allocationOutput;
    for (subband = 0; subband < jointStereoBound; subband++) {
        channel = 0;
        if (channels > 0) {
            entry = table + subband * AUDIO_ALLOCATION_RECORD_BYTES;
            do {
                bitAllocation[channel][subband] = func_0212f3fc(bitstream, *(s32 *)(entry + AUDIO_ALLOCATION_BIT_COUNT));
                ++channel;
            } while (channel < channels);
        }
    }
    for (; jointStereoBound < subbandLimit; jointStereoBound++) {
        s32 value = func_0212f3fc(bitstream, *(s32 *)(table + jointStereoBound * AUDIO_ALLOCATION_RECORD_BYTES + AUDIO_ALLOCATION_BIT_COUNT));
        bitAllocation[1][jointStereoBound] = value; bitAllocation[0][jointStereoBound] = value;
    }
    for (; subbandLimit < AUDIO_SUBBAND_COUNT; subbandLimit++) {
        for (channel = 0; channel < channels; channel++) bitAllocation[channel][subbandLimit] = 0;
    }
}

/* Decode scale-factor selection and three scale-factor groups for each allocated audio subband. */
void func_02130018(void *bitstream, void *frameInfo, void *allocationTable, void *selectionTable, void *scaleFactors) {
    s32 (*bitAllocation)[AUDIO_SUBBAND_COUNT] = (s32 (*)[AUDIO_SUBBAND_COUNT])allocationTable;
    s32 (*scaleFactorSelection)[AUDIO_SUBBAND_COUNT] = (s32 (*)[AUDIO_SUBBAND_COUNT])selectionTable;
    s32 subbandLimit = *(s32 *)((u8 *)frameInfo + 0x10);
    s32 channelCount = *(s32 *)((u8 *)frameInfo + 0x4);
    s32 subband, channel;
    s16 selectionXorMask;

    if (bitAllocation[0][0] != 0) {
        scaleFactorSelection[0][0] = func_0212f3fc((u8 *)bitstream, 2);
    } else {
        scaleFactorSelection[0][0] = 0;
    }

    selectionXorMask = ((s16 *)((u8 *)frameInfo + 0x34))[scaleFactorSelection[0][0]];
    for (subband = 1; subband < subbandLimit; subband++) {
        if (bitAllocation[0][subband] != 0) {
            s32 encodedSelection = func_0212f3fc((u8 *)bitstream, 2);
            scaleFactorSelection[0][subband] = encodedSelection ^ (selectionXorMask & 3);
        }
        selectionXorMask >>= 2;
    }

    for (subband = subbandLimit; subband < AUDIO_SUBBAND_COUNT; subband++) {
        for (channel = 0; channel < channelCount; channel++) {
            scaleFactorSelection[channel][subband] = 0;
        }
    }

    for (subband = 0; subband < subbandLimit; subband++) {
        for (channel = 0; channel < channelCount; channel++) {
            if (bitAllocation[channel][subband] != 0) {
                switch (scaleFactorSelection[channel][subband]) {
                    case 0:
                        ((s32 (*)[AUDIO_SCALE_FACTOR_GROUPS][AUDIO_SUBBAND_COUNT])scaleFactors)[channel][0][subband] = func_0212f3fc((u8 *)bitstream, 6);
                        ((s32 (*)[AUDIO_SCALE_FACTOR_GROUPS][AUDIO_SUBBAND_COUNT])scaleFactors)[channel][1][subband] = func_0212f3fc((u8 *)bitstream, 6);
                        ((s32 (*)[AUDIO_SCALE_FACTOR_GROUPS][AUDIO_SUBBAND_COUNT])scaleFactors)[channel][2][subband] = func_0212f3fc((u8 *)bitstream, 6);
                        break;
                    case 1:
                        ((s32 (*)[AUDIO_SCALE_FACTOR_GROUPS][AUDIO_SUBBAND_COUNT])scaleFactors)[channel][0][subband] = ((s32 (*)[AUDIO_SCALE_FACTOR_GROUPS][AUDIO_SUBBAND_COUNT])scaleFactors)[channel][1][subband] = func_0212f3fc((u8 *)bitstream, 6);
                        ((s32 (*)[AUDIO_SCALE_FACTOR_GROUPS][AUDIO_SUBBAND_COUNT])scaleFactors)[channel][2][subband] = func_0212f3fc((u8 *)bitstream, 6);
                        break;
                    case 3:
                        ((s32 (*)[AUDIO_SCALE_FACTOR_GROUPS][AUDIO_SUBBAND_COUNT])scaleFactors)[channel][0][subband] = func_0212f3fc((u8 *)bitstream, 6);
                        ((s32 (*)[AUDIO_SCALE_FACTOR_GROUPS][AUDIO_SUBBAND_COUNT])scaleFactors)[channel][1][subband] = ((s32 (*)[AUDIO_SCALE_FACTOR_GROUPS][AUDIO_SUBBAND_COUNT])scaleFactors)[channel][2][subband] = func_0212f3fc((u8 *)bitstream, 6);
                        break;
                    case 2:
                        ((s32 (*)[AUDIO_SCALE_FACTOR_GROUPS][AUDIO_SUBBAND_COUNT])scaleFactors)[channel][0][subband] = ((s32 (*)[AUDIO_SCALE_FACTOR_GROUPS][AUDIO_SUBBAND_COUNT])scaleFactors)[channel][1][subband] = ((s32 (*)[AUDIO_SCALE_FACTOR_GROUPS][AUDIO_SUBBAND_COUNT])scaleFactors)[channel][2][subband] = func_0212f3fc((u8 *)bitstream, 6);
                        break;
                }
            } else {
                ((s32 (*)[AUDIO_SCALE_FACTOR_GROUPS][AUDIO_SUBBAND_COUNT])scaleFactors)[channel][0][subband] = ((s32 (*)[AUDIO_SCALE_FACTOR_GROUPS][AUDIO_SUBBAND_COUNT])scaleFactors)[channel][1][subband] = ((s32 (*)[AUDIO_SCALE_FACTOR_GROUPS][AUDIO_SUBBAND_COUNT])scaleFactors)[channel][2][subband] = AUDIO_SCALE_FACTOR_SILENCE;
            }
        }
    }

    for (subband = subbandLimit; subband < AUDIO_SUBBAND_COUNT; subband++) {
        for (channel = 0; channel < channelCount; channel++) {
            ((s32 (*)[AUDIO_SCALE_FACTOR_GROUPS][AUDIO_SUBBAND_COUNT])scaleFactors)[channel][0][subband] = ((s32 (*)[AUDIO_SCALE_FACTOR_GROUPS][AUDIO_SUBBAND_COUNT])scaleFactors)[channel][1][subband] = ((s32 (*)[AUDIO_SCALE_FACTOR_GROUPS][AUDIO_SUBBAND_COUNT])scaleFactors)[channel][2][subband] = AUDIO_SCALE_FACTOR_SILENCE;
        }
    }
}

