#ifndef BACKUP_MESSAGE_H
#define BACKUP_MESSAGE_H
#include "common.h"
/* Backup access message scene: completion flag and message visibility state. */
typedef struct BackupMessageState {
    u8 unk_00[0x3c];
    u32 complete;
    u8 unk_40[0x144];
    u8 showMessage;
} BackupMessageState;
#endif
