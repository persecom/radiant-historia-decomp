/* 38 functions from 0x021088CC to 0x021098AC (main), found by ds-decomp. */
#include "common.h"
extern AdxTrackPathTable data_02155ae0;
extern char data_02155b40[];
void func_02005e80(char *, const char *, ...);
s32 func_02109cf0(char *);
void func_02125af0(u32,u32);
extern u32 data_02155c3c;
void *func_0210c518(u32, u32);
u8 *func_02109b14(u32, s32 *);


typedef struct {
    u32 unk00;
    u32 unk04;
    u32 unk08;
    u32 unk0c;
} Unk02162544;

extern AdxMusicPlayers *data_021624f8;
extern u32 data_02162504[];
extern u32 data_02162870;
typedef CsvReader Unk02109444;

extern u8 data_02162544[];
typedef struct { s32 unk_00; u8 rest[0x48]; } Unk02162510;
extern Unk02162510 data_02162510;
extern s32 data_02162884;
extern s32 data_02162814;
extern s32 data_02162878;

void func_02008f74(void *, s32, s32);
extern void func_0210c35c(s32 *, s32, s32, s32);
extern void func_0210d9e4(u8 *);
s32 func_02109f84(void *);
s32 func_0210c398(void *);
void func_0210da14(void *);
void func_0210dc88(void);

void func_02125b78(u32);
void func_02125d00();
void func_02125bd4(u32, s32);
void func_0210950c(u32);
extern s32 func_021090f4(u32, s32);
void func_02108ffc(void);
s32 func_02109264(u32);
extern u32 data_02155b50[3];
extern u32 func_021092d8(u32);
s32 func_02125a5c(u32);
u64 func_02007904(void);
void func_021256b4(void);
void func_02125c38();
void func_02113844(void);
void *func_0210c594(u32, u32);
void func_0210889c(void);
void func_021088b4(void);
void func_021088c8(void);
void func_02125510(void *, u32, void *, void (*)(void));
u32 func_021256d4(void *, u32, u32);
void func_021089e8(u32, s32, u32);
extern void func_0210c5dc(u32);
extern s32 func_0201f884(s32);
extern s32 func_020201f4(s32, s32);
extern s32 func_02020604(s32, s32);

/* Initialize ADX streaming with four hardware channels and two music players. */
void func_021088cc(void) {
    func_02113844();
    data_021624f8 = func_0210c594(sizeof(AdxMusicPlayers), data_02155c3c);
    *(void (**)(void))data_021624f8 = func_0210889c;
    *(void (**)(void))((u8 *)data_021624f8 + 4) = func_021088b4;
    ((u8 *)data_021624f8)[0x14] = 4;
    ((u8 *)data_021624f8)[0x15] = 5;
    ((u8 *)data_021624f8)[0x16] = 6;
    ((u8 *)data_021624f8)[0x17] = 7;
    func_02125510(data_021624f8, 4, (u8 *)data_021624f8 + 0x14, func_021088c8);
    data_021624f8->primary_player = func_021256d4(data_021624f8, 2, 0);
    func_02125c38(data_021624f8->primary_player, ADX_MUSIC_VOLUME_ONE_BITS);
    data_021624f8->flags[0] = 0;
    data_021624f8->secondary_player = func_021256d4(data_021624f8, 2, 0);
    func_02125c38(data_021624f8->secondary_player, ADX_MUSIC_VOLUME_ONE_BITS);
    data_021624f8->flags[1] = 0;
    data_021624f8->track_ids[0] = -1;
    data_021624f8->track_ids[1] = -1;
    data_021624f8->volume_bits[0] = 0;
    data_021624f8->volume_bits[1] = 0;
}

void func_02108d34(u32,u32);
void func_021089e8(u32 channel, s32 track_id, u32 flags) {
    u32 *player_handle = NULL;
    AdxTrackPathTable track_paths = data_02155ae0;
    char path[64];
    /* Start an ADX track on one of two channels, recreating a released player as needed. */
    if (channel == 0) player_handle = &data_021624f8->primary_player;
    else if (channel == 1) player_handle = &data_021624f8->secondary_player;
    if (channel >= ADX_MUSIC_PLAYER_COUNT) return;
    func_02005e80(path, data_02155b40, track_id + 1);
    if (!func_02109cf0(path)) return;
    func_02108d34(channel, ADX_MUSIC_VOLUME_ONE_BITS);
    if (data_021624f8->flags[channel] & ADX_MUSIC_PLAYER_RELEASED) {
        if (channel == 0) {
            data_021624f8->primary_player = func_021256d4(data_021624f8, 2, 0);
            player_handle = &data_021624f8->primary_player;
        } else {
            data_021624f8->secondary_player = func_021256d4(data_021624f8, 2, 0);
            player_handle = &data_021624f8->secondary_player;
        }
        data_021624f8->flags[channel] &= ADX_MUSIC_KEEP_PLAYER_MASK;
    }
    func_02125af0(*player_handle, track_paths.paths[track_id]);
    data_021624f8->track_ids[channel] = track_id;
    data_021624f8->flags[channel] = 0;
    data_021624f8->flags[channel] |= flags;
    data_021624f8->volume_bits[channel] = ADX_MUSIC_VOLUME_ONE_BITS;
    func_02125bd4(*player_handle, 0);
}

/* Stop an allocated ADX music channel unless its player has been released. */
void func_02108b54(u32 channel) {
    u32 *playerHandle = NULL;
    if (channel == 0) {
        playerHandle = &data_021624f8->primary_player;
    } else if (channel == 1) {
        playerHandle = &data_021624f8->secondary_player;
    }
    if (channel >= ADX_MUSIC_PLAYER_COUNT) {
        return;
    }
    if (playerHandle == NULL) {
        return;
    }
    if (data_021624f8->flags[channel] & ADX_MUSIC_PLAYER_RELEASED) {
        return;
    }
    func_02125b78(*playerHandle);
}

/* Set fade times and stop an allocated ADX music channel. */
void func_02108bb8(u32 channel, u32 fadeTime1, u32 fadeTime2) {
    u32 *playerHandle = NULL;
    if (channel == 0) {
        playerHandle = &data_021624f8->primary_player;
    } else if (channel == 1) {
        playerHandle = &data_021624f8->secondary_player;
    }
    if (channel >= ADX_MUSIC_PLAYER_COUNT) {
        return;
    }
    if (playerHandle == NULL) {
        return;
    }
    if (data_021624f8->flags[channel] & ADX_MUSIC_PLAYER_RELEASED) {
        return;
    }
    func_02125d00(*playerHandle, fadeTime1, fadeTime2);
    func_02125b78(*playerHandle);
}

/* Pause or resume an allocated ADX music channel and record its pause state. */
void func_02108c24(u32 channel, s32 playing) {
    u32 *playerHandle = NULL;
    if (channel == 0) {
        playerHandle = &data_021624f8->primary_player;
    } else if (channel == 1) {
        playerHandle = &data_021624f8->secondary_player;
    }
    if (channel >= ADX_MUSIC_PLAYER_COUNT) {
        return;
    }
    if (playerHandle == NULL) {
        return;
    }
    if (data_021624f8->flags[channel] & ADX_MUSIC_PLAYER_RELEASED) {
        return;
    }
    if (playing == 0) {
        func_02125bd4(*playerHandle, 1);
        data_021624f8->flags[channel] |= ADX_MUSIC_PLAYER_PAUSED;
    } else {
        func_02125bd4(*playerHandle, 0);
        data_021624f8->flags[channel] &= ADX_MUSIC_CLEAR_PAUSED_MASK;
    }
}

/* Resume a paused music player unless its handle has been released. */
void func_02108cc8(u32 channel) {
    u32 *playerHandle = NULL;
    if (channel == 0) {
        playerHandle = &data_021624f8->primary_player;
    } else if (channel == 1) {
        playerHandle = &data_021624f8->secondary_player;
    }
    if (channel >= ADX_MUSIC_PLAYER_COUNT) {
        return;
    }
    if (playerHandle == NULL) {
        return;
    }
    if (data_021624f8->flags[channel] & ADX_MUSIC_PLAYER_RELEASED) {
        return;
    }
    if (!(data_021624f8->flags[channel] & ADX_MUSIC_PLAYER_PAUSED)) {
        return;
    }
    func_02108c24(channel, 1);
}

void func_02108d34(u32 playerIndex, u32 volumeBits) {
    /* Store the volume's float bits and apply them to an active music player. */
    u32 *playerHandle = NULL;
    if (playerIndex == 0) {
        playerHandle = &data_021624f8->primary_player;
    } else if (playerIndex == 1) {
        playerHandle = &data_021624f8->secondary_player;
    }
    if (playerIndex >= ADX_MUSIC_PLAYER_COUNT) {
        return;
    }
    if (playerHandle == NULL) {
        return;
    }
    if (data_021624f8->flags[playerIndex] & ADX_MUSIC_PLAYER_RELEASED) {
        return;
    }
    data_021624f8->volume_bits[playerIndex] = volumeBits;
    func_02125c38(*playerHandle);
}

/* Resume the current ADX track, or stop and release its player before starting another. */
void func_02108da0(u32 playerIndex, u32 trackId) {
    s32 currentTrackId;
    if (playerIndex >= ADX_MUSIC_PLAYER_COUNT) {
        return;
    }
    if (data_021624f8 == NULL) {
        return;
    }
    currentTrackId = data_021624f8->track_ids[playerIndex];
    if (trackId == (u32)currentTrackId || trackId == 0xff) {
        func_02108c24(playerIndex, 1);
        return;
    }
    if (trackId == (u32)currentTrackId) {
        return;
    }
    while (1) {
        if (func_021090f4(playerIndex, 0) == 2) {
            func_02108b54(playerIndex);
        } else if (func_021090f4(playerIndex, 0) == 0) {
            func_02109264(playerIndex);
            break;
        }
        func_02108ffc();
    }
    func_021089e8(playerIndex, (s8)trackId, 3);
}

/* Pump ADX streaming until this music player stops, requesting a stop in status 2. */
void func_02108e54(u32 playerIndex) {
    if (playerIndex >= ADX_MUSIC_PLAYER_COUNT) {
        return;
    }
    while (1) {
        if (func_021090f4(playerIndex, 0) == 2) {
            func_02108b54(playerIndex);
        } else if (func_021090f4(playerIndex, 0) == 0) {
            return;
        }
        func_02108ffc();
    }
}

/* Stop a music channel and clear its cached track and volume. */
void func_02108ea4(u32 channel, u32 fadeTime) {
    if (channel >= ADX_MUSIC_PLAYER_COUNT) {
        return;
    }
    func_02108bb8(channel, 0, fadeTime);
    data_021624f8->track_ids[channel] = -1;
    data_021624f8->volume_bits[channel] = 0;
}

void func_02108eec(u32 playerIndex, u32 fadeDuration) {
    /* Fade a music player to silence, wait for it to stop, and release it. */
    if (playerIndex >= ADX_MUSIC_PLAYER_COUNT) {
        return;
    }
    func_02108bb8(playerIndex, 0, fadeDuration);
    while (1) {
        if (func_021090f4(playerIndex, 0) == 0) {
            break;
        }
        func_02108ffc();
    }
    data_021624f8->track_ids[playerIndex] = -1;
    data_021624f8->volume_bits[playerIndex] = 0;
    func_02109264(playerIndex);
}

void func_02108f58(u32 channel) {
    /* Fade music down in ten steps, servicing streaming, then pause the player. */
    u16 fadeTick, pauseTick;
    if (channel >= ADX_MUSIC_PLAYER_COUNT) return;
    for (fadeTick = 0; fadeTick < 100; fadeTick++) {
        func_02108d34(channel, func_02020604(ADX_MUSIC_VOLUME_ONE_BITS, func_020201f4(0x3dcccccd, func_0201f884(fadeTick / 10))));
        func_02108ffc();
    }
    for (pauseTick = 0; pauseTick < 5; pauseTick++) {
        func_02108c24(channel, 0);
        func_02108ffc();
    }
}

/* Timestamp and service ADX streaming when either music player requests it. */
static void func_02108ffc(void) {
    AdxMusicPlayers *players = data_021624f8;
    if (players == NULL) {
        return;
    }
    if (!(players->flags[0] & ADX_MUSIC_SERVICE_REQUESTED) && !(players->flags[1] & ADX_MUSIC_SERVICE_REQUESTED)) {
        return;
    }
    *(u64 *)((u8 *)&data_021624f8 + ADX_MUSIC_SERVICE_TICK_OFFSET) = func_02007904();
    func_021256b4();
}

/* Restart looping ADX tracks that have ended, then service active playback. */
void func_02109040(void) {
    u32 playerIndex = 0;
    AdxMusicPlayers *players;
    if (func_021090f4(playerIndex, 1) == 3) {
        players = data_021624f8;
        if (players->flags[playerIndex] & 2) {
            func_021089e8(playerIndex, players->track_ids[playerIndex], 3);
        }
    }
    playerIndex = 1;
    if (func_021090f4(playerIndex, 1) == 3) {
        players = data_021624f8;
        if (players->flags[playerIndex] & 2) {
            func_021089e8(playerIndex, players->track_ids[playerIndex], 3);
        }
    }
    players = data_021624f8;
    if (!(players->flags[0] & 1) && !(players->flags[1] & 1)) {
        return;
    }
    *(u64 *)((u8 *)&data_021624f8 + 4) = func_02007904();
    func_021256b4();
}

void func_021091b0(void) {
}

/* Timestamp and service ADX streaming when a music player requests it and the service state is 1. */
void func_021091b4(void) {
    if (data_021624f8 == NULL) {
        return;
    }
    if ((data_021624f8->flags[0] & 1) == 0 && (data_021624f8->flags[1] & 1) == 0) {
        return;
    }
    if (data_02162870 != 1) {
        return;
    }
    *(u64 *)((u8 *)&data_021624f8 + 4) = func_02007904();
    func_021256b4();
}

extern void func_02125c38(u32);
extern void func_021089e8(u32, s32, u32);
s32 func_0210920c(u32 playerIndex) {
    /* Return the music player's track ID, or -1 for an invalid player index. */
    return playerIndex >= ADX_MUSIC_PLAYER_COUNT ? -1 : data_021624f8->track_ids[playerIndex];
}

/* Test whether a music player's volume is below full, treating invalid slots as true. */
s32 func_0210922c(u32 playerIndex) {
    if (playerIndex >= 2) {
        return 1;
    }
    return *(f32 *)&data_021624f8->volume_bits[playerIndex] < 1.0f;
}

/* Release an allocated music player and mark its channel as released. */
s32 func_02109264(u32 channel) {
    u32 *playerHandle = NULL;
    if (channel >= ADX_MUSIC_PLAYER_COUNT || (data_021624f8->flags[channel] & ADX_MUSIC_PLAYER_RELEASED)) {
        return 0;
    }
    if (channel == 0) {
        playerHandle = &data_021624f8->primary_player;
    } else if (channel == 1) {
        playerHandle = &data_021624f8->secondary_player;
    }
    func_02125994(*playerHandle);
    data_021624f8->flags[channel] |= ADX_MUSIC_PLAYER_RELEASED;
    return 1;
}

/* Load a CSV file and split its fields in place while preserving Shift-JIS characters. */
u32 func_021092d8(u32 filePath) {
    CsvReader *csv = func_0210c518(12, data_02155c3c);
    u8 *character;
    csv->buf = func_02109b14(filePath, &csv->size);
    if (csv->buf == NULL) {
        if (csv->buf) {
            func_0210c5dc((u32)csv->buf);
            csv->buf = NULL;
        }
        if (csv) func_0210c5dc((u32)csv);
        return 0;
    }
    csv->cur = csv->buf;
    character = csv->buf;
    func_02007904();
    if (!func_02109f84(character)) {
        while (*character) {
            if (*character == ',' || *character == '\r') *character = 0;
            else if ((*character >= 0x81 && *character <= 0x9f) || (*character >= 0xe0 && *character <= 0xfc)) character++;
            character++;
        }
    }
    func_02108ffc();
    return (u32)csv;
}

/* Free a CSV reader and its buffer unless it is one of the cached readers. */
void func_021093b0(u32 reader) {
    if (func_021095d0(reader) != 0) {
        return;
    }
    if (*(u32 *)reader != 0) {
        func_0210c5dc(*(u32 *)reader);
        *(u32 *)reader = 0;
    }
    if (reader != 0) {
        func_0210c5dc(reader);
    }
}

s32 func_021093f0(CsvReader *csv) {
    /* Advance to the next null-separated CSV field without crossing the line ending. */
    u8 *start = csv->buf;
    u8 *end = start + (u32)csv->size;
    u8 *field = csv->cur;
    if (field == end) {
        return 0;
    }
    if (field[1] == '\n') {
        return 0;
    }
    while (*field++ != 0) {
    }
    if (field >= end) {
        field = end;
    }
    if (*field == '\n') {
        field--;
    }
    csv->cur = field;
    return 1;
}

/* Skip the current CSV line, treating Shift-JIS lead and trail bytes as one character. */
s32 func_02109444(CsvReader *reader) {
    u8 *cursor = reader->cur;
    if (cursor == reader->buf + reader->size) {
        return 0;
    }
    while (cursor < reader->buf + reader->size) {
        u32 leadByte = *cursor++;
        if (leadByte == '\n') {
            break;
        }
        if ((leadByte >= 0x81 && leadByte <= 0x9f) || (leadByte >= 0xe0 && leadByte <= 0xfc)) {
            cursor++;
        }
    }
    reader->cur = cursor;
    return 1;
}

s32 func_021094a4(CsvReader *reader, char *position) {
    /* Find the one-based line containing a character boundary, skipping Shift-JIS trail bytes. */
    char *cursor = (char *)reader->buf;
    char *end = cursor + reader->size;
    s32 line = 1;
    while (cursor < end) {
        if (cursor == position) {
            break;
        }
        if (*cursor == '\n') {
            line++;
        }
        if ((*cursor >= 0x81 && *cursor <= 0x9f) || (*cursor >= 0xe0 && *cursor <= 0xfc)) {
            cursor++;
        }
        cursor++;
    }
    if (cursor == end) {
        line = -1;
    }
    return line;
}

/* Reset and split the cached CSV table into NUL-terminated fields. */
u32 func_0210957c(s32 tableIndex) {
    func_0210950c(data_02162504[tableIndex]);
    return data_02162504[tableIndex];
}

extern void func_0210c5dc(u32);
/* Load a CSV reader for the selected table only when it is not already cached. */
void func_0210959c(u32 tableIndex) {
    if (data_02162504[tableIndex] == 0) {
        data_02162504[tableIndex] = func_021092d8(data_02155b50[tableIndex]);
    }
}

/* Test whether the CSV reader belongs to the three-entry reader cache. */
s32 func_021095d0(u32 reader) {
    s32 cacheIndex;
    for (cacheIndex = 0; cacheIndex < 3; cacheIndex++) {
        if (reader == data_02162504[cacheIndex]) {
            return 1;
        }
    }
    return 0;
}

#pragma push
#pragma opt_common_subs off
/* Advance both music fades and unregister the update task once neither fade is active. */
void func_02109600(void) {
    s32 anyFadeActive = 0;
    s32 playerIndex;
    for (playerIndex = 0; playerIndex < 2; playerIndex++) {
        u8 *fade = data_02162544 + playerIndex * 0x10;
        if (func_0210c398(fade) != 0) {
            s32 value = *(s32 *)fade >> 12;
            if (playerIndex == 0) data_02162814 = value; else data_02162884 = value;
            func_02108ffc();
            anyFadeActive = 1;
        }
    }
    if (anyFadeActive == 0) {
        func_0210da14(&data_02162504[3]);
        data_02162510.unk_00 = 0;
    }
}
#pragma push
#pragma scheduling off
void func_0210968c(u32 arg0, s32 arg1, u32 arg2) {
 s32 sz=arg1;
 s32 i;
 if(sz>16) sz=16; else if(sz< -16) sz=-16;
 for(i=0;i<2;i++) {
  if(arg0 & (1<<i)) {
   s32 value = *(volatile s32 *)((u8 *)data_02162544 + i*16);
   func_0210c35c((s32 *)((u8 *)data_02162544 + i*16), value, sz<<12, arg2);
   if(arg2!=0) {
    Unk02162510 *p = (Unk02162510 *)&data_02162504[3];
    if(p->unk_00==0) {
     *(void (**)(void))p=func_02109600;
     *(u32 *)((u8 *)p+4)=0x15f90;
     func_0210d9e4((u8 *)&data_02162510);
    }
   } else {
    if(i==0) data_02162814=sz; else data_02162884=sz;
   }
  }
 }
}
#pragma pop
/* Return whether any selected music player still has fade ticks remaining. */
s32 func_02109754(u32 playerMask) {
    s32 playerIndex;
    for (playerIndex = 0; playerIndex < ADX_MUSIC_PLAYER_COUNT; playerIndex++) {
        if ((playerMask & (1 << playerIndex)) && *(s32 *)(data_02162544 + playerIndex * ADX_MUSIC_FADE_STRIDE + ADX_MUSIC_FADE_REMAINING_TICKS) > 0) {
            return 1;
        }
    }
    return 0;
}

void func_02109790(u32 playerMask) {
    /* Wait for the selected music players' fades, advancing frames or fades directly. */
    if (data_02162878 == 0) {
        while (func_02109754(playerMask) != 0) {
            func_0210dc88();
        }
    } else {
        while (func_02109754(playerMask) != 0) {
            func_02109600();
        }
    }
}

/* Clear both music fade records and the initial fade-task state. */
void func_021097f4(void) {
    func_02008f74(data_02162544, 0, ADX_MUSIC_PLAYER_COUNT * ADX_MUSIC_FADE_STRIDE);
    func_02008f74(&data_02162510, 0, 0x14);
}

void func_02109828(void) {
    *(u32 *)((u8 *)&data_02162510 + 0x34) = 0x8000;
    *(u32 *)((u8 *)&data_02162510 + 0x44) = 0x8000;
}

#pragma opt_common_subs off
/* Cancel both music fades and remove their scheduled update task. */
void func_02109840(void) {
    s32 playerIndex;
    for (playerIndex = 0; playerIndex < ADX_MUSIC_PLAYER_COUNT; playerIndex++)
        *(s32 *)(data_02162544 + playerIndex * ADX_MUSIC_FADE_STRIDE + ADX_MUSIC_FADE_REMAINING_TICKS) = 0;
    func_0210da14(data_02162504 + 3);
    data_02162510.unk_00 = 0;
}
#pragma opt_common_subs on
/* Set the selected music fade values in Q12 fixed point. */
void func_02109884(u32 playerMask, u32 fadeValue) {
    if (playerMask & ADX_MUSIC_PRIMARY_MASK) {
        *(u32 *)((u8 *)&data_02162510 + ADX_MUSIC_PRIMARY_FADE_VALUE) = fadeValue << ADX_MUSIC_FADE_FRACTION_BITS;
    }
    if (playerMask & ADX_MUSIC_SECONDARY_MASK) {
        *(u32 *)((u8 *)&data_02162510 + ADX_MUSIC_SECONDARY_FADE_VALUE) = fadeValue << ADX_MUSIC_FADE_FRACTION_BITS;
    }
}
/* Query one of the two ADX players, optionally exposing status 3 to the caller. */
s32 func_021090f4(u32 playerIndex, s32 includeStatus3) {
    u32 *playerHandle = NULL;
    if (playerIndex == 0) {
        playerHandle = &data_021624f8->primary_player;
    } else if (playerIndex == 1) {
        playerHandle = &data_021624f8->secondary_player;
    }
    if (playerIndex >= ADX_MUSIC_PLAYER_COUNT || playerHandle == NULL) {
        return -1;
    }
    if (data_021624f8->flags[playerIndex] & ADX_MUSIC_PLAYER_RELEASED) {
        return 0;
    }
    switch (func_02125a5c(*playerHandle)) {
        case 0:
            return 0;
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            if (includeStatus3 == 0) {
                return 0;
            }
            return 3;
        default:
            return -1;
    }
}
void func_0210950c(u32 readerAddress) {
    /* Split CSV fields in place, skipping Shift-JIS trail bytes when scanning delimiters. */
    CsvReader *reader = (CsvReader *)readerAddress;
    u8 *cursor = reader->buf;
    reader->cur = cursor;
    if (func_02109f84(cursor) != 0) {
        return;
    }
    while (*cursor != 0) {
        if (*cursor == ',' || *cursor == '\r') {
            *cursor = 0;
        } else if ((*cursor >= 0x81 && *cursor <= 0x9f) || (*cursor >= 0xe0 && *cursor <= 0xfc)) {
            cursor++;
        }
        cursor++;
    }
}
