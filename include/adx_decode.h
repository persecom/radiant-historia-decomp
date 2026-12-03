#ifndef ADX_DECODE_H
#define ADX_DECODE_H

/* ADX blocks contain a big-endian scale followed by 32 four-bit samples. */
#define ADX_BLOCK_BYTES 18
#define ADX_SAMPLES_PER_BLOCK 32
#define ADX_SCALE_MASK 0x1fff
#define ADX_END_MARKER 0x8000
#define ADX_PCM_MAX 0x7fff
#define ADX_PCM_MIN (-0x8000)

/* Decoder format codes used by the ADXSJD streaming layer. */
#define ADX_FORMAT_ADPCM 0
#define ADX_FORMAT_WAVE 1
#define ADX_FORMAT_EXTERNAL 10
#define ADX_STREAM_STOPPED 3
#define ADX_HEADER_SIGNATURE 0x8001
#define ADX_WAVE_BITS_16 16

#endif
