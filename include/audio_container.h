#ifndef AUDIO_CONTAINER_H
#define AUDIO_CONTAINER_H
/* RIFF signature searches return a 16-bit byte offset, or -1 with offset zero. */
enum AudioContainerSearchConstants {
    AUDIO_RIFF_SIGNATURE_BYTES = 4,
    AUDIO_RIFF_SEARCH_NOT_FOUND = 0x7fffffff
};
#endif
