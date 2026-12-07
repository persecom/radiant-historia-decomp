#ifndef AUDIO_SYNTHESIS_H
#define AUDIO_SYNTHESIS_H

/* AHX initialization forwards each saved configuration pair through a setter wrapper. */
typedef void (*AudioInitConfigSetter)(void *value, void *context);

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

/* AHXSJD playback wrapper fields used while servicing its decode pump. */
enum AhxPlaybackLayout {
    AHX_PLAYBACK_STATE = 4, AHX_PLAYBACK_OUTPUT_SAMPLES = 0x88,
    AHX_PLAYBACK_NEW_SAMPLES = 0x90, AHX_PLAYBACK_SOURCE_BYTES = 0x94,
    AHX_PLAYBACK_LOOPING = 0xac, AHX_PLAYBACK_PUMP = 0xb8,
    AHX_PLAYBACK_PUMP_STEPS = 0xc0,
    AHX_PLAYBACK_IDLE = 0, AHX_PLAYBACK_START = 1, AHX_PLAYBACK_RUNNING = 2
};

/* Callback slot used to signal the playback wrapper's pump. */
enum { AHX_PUMP_SIGNAL_CALLBACK = 0 };

/* Synthesis workspace: two channel cursors followed by 1024-sample rings. */
enum AudioSynthesisWorkspaceLayout {
    AUDIO_SYNTHESIS_CURSOR = 4,
    AUDIO_SYNTHESIS_TRANSFORM_TABLE = 0xc,
    AUDIO_SYNTHESIS_WINDOW_TABLE = 0x10,
    AUDIO_SYNTHESIS_RING = 0x14,
    AUDIO_SYNTHESIS_RING_BYTE_SHIFT = 11,
    AUDIO_SYNTHESIS_BLOCK_SAMPLES = 64,
    AUDIO_SYNTHESIS_RING_MASK = 0x3ff,
    AUDIO_SYNTHESIS_PHASE_SHIFT = 6,
    AUDIO_SYNTHESIS_ALIGNMENT_MASK = 0x1f
};


/* Shared synthesis tables are moved upward in place to a 32-byte boundary once. */
enum AudioSynthesisTableState {
    AUDIO_TABLE_WINDOW_SOURCE = 0, AUDIO_TABLES_ALIGNED = 1,
    AUDIO_TABLE_REFERENCE_COUNT = 2, AUDIO_TABLE_WINDOW_ALIGNED = 3,
    AUDIO_TABLE_TRANSFORM_ALIGNED = 4, AUDIO_TABLE_TRANSFORM_SOURCE = 5,
    AUDIO_TABLE_WINDOW_LAST_BYTE = 0x400, AUDIO_TABLE_TRANSFORM_LAST_BYTE = 0x1000
};
/* Saved synthesis window configuration: coefficient address and byte size. */
enum AudioWindowConfigWord {
    AUDIO_WINDOW_CONFIG_ADDRESS = 0, AUDIO_WINDOW_CONFIG_BYTES = 1
};
#endif
/* PCM output chunk descriptor words: byte address and signed byte count. */
enum PcmChunkWord { PCM_CHUNK_ADDRESS = 0, PCM_CHUNK_BYTES = 1 };
