#ifndef SOUND_COMMAND_POOL_H
#define SOUND_COMMAND_POOL_H

/* ARM9-to-ARM7 sound commands use a linked pool of 256 six-word records. */
enum SoundCommandPoolLayout {
    SOUND_COMMAND_RECORD_BYTES = 24,
    SOUND_COMMAND_POOL_LAST = 255,
    SOUND_COMMAND_LAST_LINK_OFFSET = 0x7e8,
    SOUND_COMMAND_SET_SHARED_WORK = 0x1d,
    SOUND_COMMAND_SETUP_CHANNEL_PCM = 0x0e,
    SOUND_COMMAND_SETUP_ALARM = 0x12
};

#endif
