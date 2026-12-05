#ifndef ACS_SOUND_H
#define ACS_SOUND_H
/* Caller-owned work buffer required by ACSSND_Create. */
enum AcsSoundWorkSize { ACSSND_WORK_BYTES = 0xe4 };
/* Decoder vtable slot used to query pause state; 4 reports an invalid sound. */
enum AcsSoundPauseConstants {
    ACSSND_DECODER_GET_PAUSE_METHOD = 10,
    ACSSND_INVALID_PAUSE_STATUS = 4
};
#endif
