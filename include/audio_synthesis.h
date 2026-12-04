#ifndef AUDIO_SYNTHESIS_H
#define AUDIO_SYNTHESIS_H

/* Fixed-point window sums are shifted by 11 and saturated to signed PCM16. */
enum AudioSynthesisConstants {
    /* Minimum caller-owned work area for the AHXSJD decoder wrapper. */
    AUDIO_DECODER_MIN_WORK_SIZE = 0x1800,
    AUDIO_SYNTHESIS_SAMPLES = 32,
    AUDIO_SYNTHESIS_SHIFT = 11,
    AUDIO_PCM16_MAX = 32767,
    AUDIO_PCM16_MIN = -32768,
    AUDIO_SYNTHESIS_MAX_SUM = 0x3fff800,
    AUDIO_SYNTHESIS_MIN_SUM = -0x4000000
};

#endif
