/* 46 functions from 0x0210C6E0 to 0x0210D6D8 (main), found by ds-decomp. */
#include "common.h"
extern const u8 data_02144b9c[];
extern u32 func_0210c8e8(u32);
#include "section_file.h"
#include "audio_sequence_update.h"
#include "animation_bank.h"
extern char data_02155c40[4], data_02155c44[8];
extern s32 func_02012348(const char *);
extern s32 func_0210c060(const char *, s32);
extern s32 func_020123f0(const char *, const char *);
extern u8 data_0216276c[];
extern void func_02113844(void);
extern void *func_0210c518(s32,u32);
extern void *func_021152f4(void *,s32);
extern void func_02114d00(void *,s32,void *,s32);
extern void func_02115fe0(void *);
extern void func_02113c0c(void *);
extern void func_0210d828(void);
extern s32 func_021093f0(void *);
extern void func_02012590(const char *, const char *, ...);
extern char data_02155c58[];
extern char data_02155c60[];
extern u32 data_021626f0[];
extern u8 data_021626f4[];
extern u8 data_021626fc[];
extern u8 data_0216270c[];
extern u8 data_0216271c[];
extern s32 func_02113c34(s32);
extern void func_02005e80(char *, const char *, const char *);
extern void func_0210d03c(void);
extern void func_0210cfc4(void);
extern void func_0210cfc8(void);
extern void func_0210d014(void);
extern void func_02117a58(void *);
extern void func_0200ea34(s32, s32, s32);
extern u8 data_02155c64[];
extern void func_021156bc(u16, void *);
extern void func_021160c0(u32, u32, u32);
extern void func_0200f084(void *);
extern void func_0200f0c4(void *);
extern void func_0210d9e4(void *);
extern s32 func_0200ef20(s32);
extern u8 data_02155c7c[];
extern s16 data_0216274c[];
extern u8 *data_02162730;
extern void func_021138f0(void *);
extern void func_02115368(void *);
extern void func_021166a0(void *);
extern void func_02114a64(void);
extern void func_02113ce8(void *, u8);
extern s32 func_02113c88(s32, s32);
extern u8 data_02162744[];
extern s32 data_02162834;
extern void func_02113b68(s32, s32, s32);
extern void func_02113b58(void *, s32);
extern void func_02113c18(void *);
extern void func_02116078(void *, s32);
extern void func_02113d10(void *, u8, s32);
extern void func_0210d5a0(void);
extern void func_0210d5dc(s32);
extern u8 data_02162740[];


extern const char *func_0210cce4(const char *);
extern void *func_0210c924();
extern void func_0210c970(void *);
extern void func_0210c9cc();
typedef struct {
    void *f0;
    void *f4;
} Data021626e8;
extern Data021626e8 data_021626e8;
extern u8 data_0216273c[];
extern char data_02155c4c[];
extern char data_02155c50[];
extern char data_02155c54[];
extern u8 *data_02160204;
extern s32 func_0210cc54(const char *);
extern void func_0210cef8(void);
typedef struct { u8 a,b,c,d; u16 repeat,trigger,pressed,held,released,down,raw,pad,up; } InputState;
extern u8 data_021626a0[];
extern u8 data_021626b6[];
extern u16 data_021626ce[];
extern u32 data_02155c3c;
extern void func_02008f74(void *, s32, u32);
extern void *func_0210c594(s32, u32);
extern void *func_021092d8(void *);
extern void func_0210c5dc(void *);
extern s32 func_021095d0(void *);
extern void func_021093b0(void *);
extern s32 func_02109444(void *);
extern void *func_0210ca88(void *, s32);

void func_0210c898(void) {
    /* Clear the button input state and all twelve per-button repeat counters. */
    *(u16 *)(data_021626a0 + 0xc) = 0;
    *(u16 *)(data_021626a0 + 0xe) = 0;
    *(u16 *)(data_021626a0 + 0x10) = 0;
    *(u16 *)(data_021626a0 + 0x14) = 0;
    *(u16 *)(data_021626a0 + 0x8) = 0;
    *(u16 *)(data_021626a0 + 0xa) = 0;
    data_021626a0[0] = 0;
    data_021626a0[2] = 0;
    *(u16 *)(data_021626a0 + 0x6) = 0;
    *(u16 *)(data_021626a0 + 0x12) = 0;
    *(u16 *)(data_021626a0 + 0x4) = 0;
    func_02008f74(data_021626b6, 0, 0x18);
}

u32 func_0210c8e8(u32 buttonMask) {
    /* Combine the configured mappings for each selected input button. */
    u32 mappedButtons = 0;
    s32 buttonIndex;
    for (buttonIndex = 0; buttonIndex < 12; buttonIndex++) {
        if (buttonMask & (1 << buttonIndex)) {
            mappedButtons |= data_021626ce[buttonIndex];
        }
    }
    return mappedButtons;
}

/* Open a section-file text reader and install its content-line callback. */
void *func_0210c924(filePath, lineCallback)
void *filePath;
u32 lineCallback;
{
    void *sectionFile = func_0210c594(0x60, data_02155c3c);
    *(void **)sectionFile = func_021092d8(filePath);
    if (*(void **)sectionFile == NULL) {
        func_0210c970(sectionFile);
        return NULL;
    }
    *(u32 *)((u8 *)sectionFile + SECTION_FILE_LINE_CALLBACK) = lineCallback;
    return sectionFile;
}

void func_0210c970(void *sectionFile) {
    /* Free the section index and owned text reader, then the section-file parser. */
    u8 *file = (u8 *)sectionFile;
    if (*(void **)(file + SECTION_FILE_INDEX) != NULL) {
        func_0210c5dc(*(void **)(file + SECTION_FILE_INDEX));
        *(void **)(file + SECTION_FILE_INDEX) = NULL;
    }
    if (func_021095d0(*(void **)file) == 0) {
        if (*(void **)file != NULL) {
            func_021093b0(*(void **)file);
            *(void **)file = NULL;
        }
    }
    if (file != NULL) {
        func_0210c5dc(file);
    }
}

void func_0210c9cc(sectionFile)
u8 *sectionFile;
{
    /* Dispatch content lines until stopped or EOF, preserving the enclosing parser context. */
    u64 savedContext = *(u64 *)&data_021626e8;
    data_021626e8.f0 = sectionFile;
    data_021626e8.f4 = *(void **)sectionFile;
    *(u32 *)(sectionFile + SECTION_FILE_STOP_REQUESTED) = 0;
    while (*(u32 *)((u8 *)data_021626e8.f0 + SECTION_FILE_STOP_REQUESTED) == 0) {
        s8 firstChar = **(s8 **)((u8 *)data_021626e8.f4 + SECTION_TEXT_CURSOR);
        if (firstChar != 0 && firstChar != '#' && firstChar != '[') {
            (*(void (**)(void))((u8 *)data_021626e8.f0 + SECTION_FILE_LINE_CALLBACK))();
        }
        if (func_02109444(data_021626e8.f4) == 0) {
            if (*(u32 *)((u8 *)data_021626e8.f0 + SECTION_FILE_STOP_REQUESTED) == 0) {
                *(u32 *)((u8 *)data_021626e8.f0 + SECTION_FILE_REACHED_END) = 1;
            }
            break;
        }
    }
    *(u64 *)&data_021626e8 = savedContext;
}

void func_0210ca6c(void) {
    u32 r4 = func_0210c924();
    func_0210c9cc();
    func_0210c970(r4);
}

/* Find a bracketed section name via its index or scan without changing the text cursor. */
void *func_0210ca88(void *sectionFile, s32 sectionName) {
    char name[SECTION_FILE_NAME_CAPACITY];
    u8 *file = sectionFile;
    s32 nameHash, entryIndex, entryCount;
    void *section, *savedCursor;
    func_02005e80(name, data_02155c40, (const char *)sectionName);
    if (name[0] != '[') func_02005e80(name, data_02155c44, (const char *)sectionName);
    nameHash = func_0210c060(name, func_02012348(name));
    if (*(void **)(file + SECTION_FILE_INDEX)) {
        entryCount = *(s32 *)(file + SECTION_FILE_INDEX_COUNT);
        for (entryIndex = 0; entryIndex < entryCount; entryIndex++) {
            SectionEntry *entries = *(SectionEntry **)(file + SECTION_FILE_INDEX);
            if (nameHash == entries[entryIndex].hash && func_020123f0(entries[entryIndex].name, name) == 0)
                return *(void **)(*(u8 **)(file + SECTION_FILE_INDEX) + entryIndex * SECTION_INDEX_ENTRY_SIZE);
        }
    }
    section = 0;
    savedCursor = *(void **)(*(u8 **)file + SECTION_TEXT_CURSOR);
    *(void **)(*(u8 **)file + SECTION_TEXT_CURSOR) = **(void ***)file;
    do {
        if (func_020123f0(*(char **)(*(u8 **)file + SECTION_TEXT_CURSOR), name) == 0) {
            section = *(void **)(*(u8 **)file + SECTION_TEXT_CURSOR);
            break;
        }
    } while (func_02109444(*(void **)file));
    *(void **)(*(u8 **)file + SECTION_TEXT_CURSOR) = savedCursor;
    return section;
}

/* Seek the section-file text cursor to a named section, returning whether it exists. */
s32 func_0210cba0(u8 *sectionFile, s32 sectionName) {
    void *section;
    if (sectionName == 0) {
        return 0;
    }
    section = func_0210ca88(sectionFile, sectionName);
    if (section != NULL) {
        *(void **)((u8 *)*(void **)sectionFile + SECTION_TEXT_CURSOR) = section;
        return 1;
    }
    return 0;
}

/* Consume end, nop, or out; end also marks the section finished and stops parsing. */
s32 func_0210cbd0(void) {
    if (func_0210cc54(data_02155c4c)) {
        u8 *state = data_02160204;
        if (state[0x12a] & 0x10) {
            state[0x12a] &= 0x10;
        }
        *(s32 *)((u8 *)data_021626e8.f0 + SECTION_FILE_REACHED_END) = 1;
        func_0210cef8();
        return 1;
    }
    if (func_0210cc54(data_02155c50)) {
        return 1;
    }
    if (func_0210cc54(data_02155c54)) {
        return 1;
    }
    return 0;
}

extern s32 func_020123f0(const char *, const char *);
extern void func_0210c5dc(void *);
extern s32 func_021095d0(void *);
extern void func_021093b0(void *);
extern s32 func_02109444(void *);
extern void *func_0210ca88(void *, s32);
s32 func_0210cc54(const char *fieldName) {
    /* Consume the current section-file field only when its text matches. */
    if (func_020123f0(fieldName, *(const char **)((u8 *)data_021626e8.f4 + SECTION_TEXT_CURSOR)) != 0) {
        return 0;
    }
    func_021093f0(data_021626e8.f4);
    return 1;
}

s32 func_0210cc88(const char *fieldName) {
    /* Skip the rest of the section-file line when its current field matches. */
    if (func_020123f0(fieldName, *(const char **)((u8 *)data_021626e8.f4 + SECTION_TEXT_CURSOR)) != 0) {
        return 0;
    }
    func_02109444(data_021626e8.f4);
    return 1;
}

s32 func_0210ccbc(const char *fieldName) {
    /* Test whether the current section-file field equals the supplied name. */
    return func_020123f0(fieldName, *(const char **)((u8 *)data_021626e8.f4 + SECTION_TEXT_CURSOR)) == 0;
}

/* Consume a string field, using the default when no next field exists or this one is empty. */
const char *func_0210cce4(const char *defaultValue) {
    void *reader = data_021626e8.f4;
    const char *field = *(const char **)((u8 *)reader + SECTION_TEXT_CURSOR);
    if (!func_021093f0(reader)) {
        return defaultValue;
    }
    if (*field == '\0') {
        field = defaultValue;
    }
    return field;
}

/* Read and advance a CSV string field, using the default for a missing or empty field. */
const char *func_0210cd20(u8 *reader, const char *defaultValue) {
    const char *field = (const char *)((CsvReader *)reader)->cur;
    if (!func_021093f0(reader)) {
        return defaultValue;
    }
    if (*field == '\0') {
        field = defaultValue;
    }
    return field;
}

void func_0210cd50(void) {
    func_0210cce4(0);
}

/* Consume the current text line, returning the fallback when it is empty. */
const char *func_0210cd60(const char *fallback) {
    void *textReader = data_021626e8.f4;
    const char *line = *(const char **)((u8 *)textReader + SECTION_TEXT_CURSOR);
    func_02109444(textReader);
    if (*line == '\0') {
        line = fallback;
    }
    return line;
}

/* Parse the current section token as a decimal integer, retaining the default if absent. */
s32 func_0210cd90(s32 defaultValue) {
    void *tokenReader = data_021626e8.f4;
    const char *token = *(const char **)((u8 *)tokenReader + 8);
    if (!func_021093f0(tokenReader)) {
        return defaultValue;
    }
    if (*token == '\0') {
        return defaultValue;
    }
    func_02012590(token, (const char *)data_02155c58, &defaultValue);
    return defaultValue;
}

extern u8 data_02155c5c[4];
extern s32 func_021093f0(void *);
extern void func_02012590(const char *, const char *, ...);
s32 func_0210cdfc(u8 *reader, s32 defaultValue) {
    /* Read and advance a CSV integer field, retaining the default if it is missing or invalid. */
    const char *field = (const char *)((CsvReader *)reader)->cur;
    if (!func_021093f0(reader)) {
        return defaultValue;
    }
    if (*field == '\0') {
        return defaultValue;
    }
    func_02012590(field, (const char *)data_02155c5c, &defaultValue);
    return defaultValue;
}

extern s32 func_0210cd90(s32);
s32 func_0210ce5c(void) {
    return func_0210cd90(0);
}

/* Read an integer with a zero default, then advance the active CSV reader to the next line. */
s32 func_0210ce6c(void) {
    s32 value = func_0210ce5c();
    func_02109444(data_021626e8.f4);
    return value;
}

s32 func_0210ce90(void) {
    /* Test whether the current token starts a bracketed section name. */
    char token[SECTION_FILE_NAME_CAPACITY] = {0};
    func_02005e80(token, data_02155c60, *(const char **)((u8 *)data_021626e8.f4 + SECTION_TEXT_CURSOR));
    return token[0] == '[';
}

extern char data_02155c58[];
extern s32 func_0210ce5c(void);
void func_0210cef8(void) {
    *(u32 *)((u8 *)data_021626e8.f0 + 4) = 1;
}

void func_0210cf10(void) {
    /* Initialize and register the callbacks that monitor the console lid. */
    if (data_021626f0[LID_MONITOR_STATE] != 0) {
        return;
    }
    data_021626f0[LID_MONITOR_STATE] = (u32)func_0210c594(8, data_02155c3c);
    *(void **)(data_021626f0[LID_MONITOR_STATE] + 4) = (void *)func_0210d03c;
    data_021626f0[LID_MONITOR_CALLBACK_1] = (u32)func_0210cfc4;
    data_021626f0[LID_MONITOR_CALLBACK_1_ARGUMENT] = (u32)data_021626f4;
    data_021626f0[LID_MONITOR_CALLBACK_0] = (u32)func_0210cfc8;
    data_021626f0[LID_MONITOR_CALLBACK_0_ARGUMENT] = 0;
    func_0200f084(data_0216270c);
    func_0200f0c4(data_021626fc);
    data_021626f0[LID_MONITOR_UPDATE] = (u32)func_0210d014;
    data_021626f0[LID_MONITOR_PRIORITY] = LID_MONITOR_UPDATE_PRIORITY;
    *(u32 *)data_021626f0[LID_MONITOR_STATE] = 1;
    func_0210d9e4(data_0216271c);
}

void func_0210cfc4(void) {
}

void func_0210cfc8(void) {
}

/* Change LCD disable state, retrying power-on until its settling delay has elapsed. */
void func_0210cfcc(s32 lcdDisabled) {
    if (data_021626f0[LID_MONITOR_LCD_DISABLED] == lcdDisabled) {
        return;
    }
    data_021626f0[LID_MONITOR_LCD_DISABLED] = lcdDisabled;
    if (lcdDisabled != 0) {
        func_0200ef20(LCD_POWER_OFF);
    } else {
        while (func_0200ef20(LCD_POWER_ON) == 0) {
        }
    }
}

void func_0210d014(void) {
    /* Dispatch the lid callback while monitoring is enabled. */
    u32 *monitorState = (u32 *)data_021626f0[LID_MONITOR_STATE];
    if (*monitorState != 0) {
        ((void (*)(void))*(void **)(monitorState + 1))();
    }
}

/* Sleep while the lid is closed, then restore LCD power after waking. */
void func_0210d03c(void) {
    if (((*(volatile u16 *)LID_SHARED_KEY_STATE & LID_CLOSED_MASK) >> LID_CLOSED_SHIFT) == 1) {
        func_0200ea34(LID_SLEEP_WAKE_TRIGGERS, 0, 0);
        func_0210cfcc(0);
    }
}

void func_0210d07c(void) {
    /* Install the default cell rendering parameters with zeroed optional settings. */
    CellRenderConfig config;
    config.unk_0x1c = 0;
    config.unk_0x24 = 0;
    config.unk_0x20 = 0;
    config.unk_0x28 = 0;
    config.unk_0x2c = 0;
    config.unk_0x30 = 0;
    config.unk_0x34 = 0;
    config.unk_0x36 = 0;
    config.unk_0x38 = 0;
    config.unk_0x3a = 0;
    config.parameters = &data_02155c64;
    config.unk_0x10 = 0;
    config.unk_0x14 = 0;
    config.unk_0x18 = 0;
    config.unk_0x1a = 0;
    func_02117a58(&config);
}

/* Load a sequence's resources and start it from the default sound archive. */
void func_0210d0dc(u32 handleAddress, u16 sequenceId) {
    func_021156bc(sequenceId, *(void **)(data_02162730 + AUDIO_SEQUENCE_LOAD_CONTEXT));
    func_021160c0(handleAddress, AUDIO_DEFAULT_ARCHIVE_ID, sequenceId);
}

/* Initialize the sound archive with a private heap and clear playback slots. */
void func_0210d114(s32 heapBytes, s32 archivePath) {
    s32 slot;
    func_02113844();
    if (!data_02162730) {
        data_02162730 = func_0210c594(0x18, data_02155c3c);
        *(void **)(data_02162730 + 4) = func_0210c518(heapBytes, data_02155c3c);
    }
    if (!*(void **)data_02162730) {
        *(void **)data_02162730 = func_021152f4(*(void **)(data_02162730 + 4), heapBytes);
    }
    func_02114d00(data_0216276c, archivePath, *(void **)data_02162730, 0);
    func_02115fe0(*(void **)data_02162730);
    for (slot = 0; slot < 4; slot++) func_02113c0c(data_0216273c + slot * 4);
    *(s32 *)(data_02162730 + 8) = -1;
    *(s32 *)(data_02162730 + 12) = -1;
    *(s32 *)(data_02162730 + 16) = 0;
    for (slot = 0; slot < 8; slot++) data_0216274c[slot * 2] = -1;
    func_0210d828();
}

/* Stop playback, destroy the archive heap, and shut down optional streaming. */
void func_0210d220(void) {
    if (data_02162730 == NULL) {
        return;
    }
    func_021138f0(data_02162730);
    if (*(void **)(data_02162730 + SOUND_MANAGER_ARCHIVE_HEAP) != NULL) {
        func_02115368(*(void **)(data_02162730 + SOUND_MANAGER_ARCHIVE_HEAP));
        *(void **)(data_02162730 + SOUND_MANAGER_ARCHIVE_HEAP) = NULL;
    }
    if (*(void **)(data_02162730 + SOUND_MANAGER_STREAM_STATE) != NULL) {
        func_021166a0(*(void **)(data_02162730 + SOUND_MANAGER_STREAM_STATE));
        func_02114a64();
    }
}

extern s16 data_0216274c[];
extern u8 data_02155c7c[];
extern char data_02155c4c[];
extern char data_02155c50[];
extern char data_02155c54[];
extern u8 *data_02160204;
void func_02113ce8(void *, u8);
s32 func_0210cc54(const char *);
void func_0210cef8(void);
s32 func_020123f0(const char *, const char *);
s32 func_021093f0(void *);
/* Start a sequence at the default volume and suppress retriggers for six frames. */
void func_0210d27c(s32 sequenceId) {
    s16 *freeSlot;
    s32 slotIndex;
    if (sequenceId < 0) {
        return;
    }
    freeSlot = NULL;
    for (slotIndex = 0; slotIndex < AUDIO_SEQUENCE_TIMER_COUNT; slotIndex++) {
        if (sequenceId == data_0216274c[slotIndex * 2]) {
            freeSlot = NULL;
            break;
        }
        if (freeSlot == NULL && data_0216274c[slotIndex * 2] == AUDIO_SEQUENCE_NONE) {
            freeSlot = &data_0216274c[slotIndex * 2];
        }
    }
    if (freeSlot == NULL) {
        return;
    }
    if (!(*(s32 (**)(void *, s32))(data_02155c7c + AUDIO_SEQUENCE_START_CALLBACK))(data_0216273c, sequenceId)) {
        return;
    }
    func_02113ce8(data_0216273c, data_02155c7c[0]);
    freeSlot[AUDIO_SEQUENCE_TIMER_ID] = (s16)sequenceId;
    freeSlot[AUDIO_SEQUENCE_TIMER_REMAINING] = AUDIO_SEQUENCE_RETRIGGER_DELAY;
}

void func_0210d314(s32 sequenceId, u8 volume) {
    /* Start a sequence at the requested volume, suppressing retriggers for six frames. */
    s16 *freeSlot;
    s32 slotIndex;
    if (sequenceId < 0) {
        return;
    }
    freeSlot = NULL;
    for (slotIndex = 0; slotIndex < AUDIO_SEQUENCE_TIMER_COUNT; slotIndex++) {
        if (sequenceId == data_0216274c[slotIndex * 2]) {
            freeSlot = NULL;
            break;
        }
        if (freeSlot == NULL && data_0216274c[slotIndex * 2] == AUDIO_SEQUENCE_NONE) {
            freeSlot = &data_0216274c[slotIndex * 2];
        }
    }
    if (freeSlot == NULL) {
        return;
    }
    if (!(*(s32 (**)(void *, s32))(data_02155c7c + AUDIO_SEQUENCE_START_CALLBACK))(data_0216273c, sequenceId)) {
        return;
    }
    func_02113ce8(data_0216273c, volume);
    freeSlot[AUDIO_SEQUENCE_TIMER_ID] = (s16)sequenceId;
    freeSlot[AUDIO_SEQUENCE_TIMER_REMAINING] = AUDIO_SEQUENCE_RETRIGGER_DELAY;
}

void func_0210d3b0(s32 sequenceId) {
    /* Start a sequence on the second handle and suppress retriggers for six frames. */
    s16 *freeSlot;
    s32 slotIndex;
    if (sequenceId < 0) {
        return;
    }
    freeSlot = NULL;
    for (slotIndex = 0; slotIndex < AUDIO_SEQUENCE_TIMER_COUNT; slotIndex++) {
        if (sequenceId == data_0216274c[slotIndex * 2]) {
            freeSlot = NULL;
            break;
        }
        if (freeSlot == NULL && data_0216274c[slotIndex * 2] == AUDIO_SEQUENCE_NONE) {
            freeSlot = &data_0216274c[slotIndex * 2];
        }
    }
    if (freeSlot == NULL) {
        return;
    }
    if (!(*(s32 (**)(void *, s32))(data_02155c7c + AUDIO_SEQUENCE_START_CALLBACK))(data_02162740, sequenceId)) {
        return;
    }
    func_02113ce8(data_02162740, data_02155c7c[0]);
    freeSlot[AUDIO_SEQUENCE_TIMER_ID] = (s16)sequenceId;
    freeSlot[AUDIO_SEQUENCE_TIMER_REMAINING] = AUDIO_SEQUENCE_RETRIGGER_DELAY;
}

extern void func_02113b58(void *, s32);
extern void func_02113c18(void *);
extern void func_02008f74(void *, s32, u32);
extern void *func_0210c594(s32, u32);
extern void *func_021092d8(void *);
void func_0210d448(void) {
    /* Stop the primary sequence immediately and detach its playback handle. */
    func_02113b58(data_0216273c, AUDIO_SEQUENCE_STOP_IMMEDIATELY);
    func_02113c18(data_0216273c);
}

extern u8 data_02162740[];
void func_0210d46c(void) {
    /* Stop the secondary sequence immediately and detach its playback handle. */
    func_02113b58(data_02162740, AUDIO_SEQUENCE_STOP_IMMEDIATELY);
    func_02113c18(data_02162740);
}

s32 func_0210d490(s32 sequenceId) {
    /* Start an inactive sequence when a cooldown slot is available; report active playback as busy. */
    s16 *freeSlot;
    s32 slotIndex;
    if (sequenceId >= 0) {
        freeSlot = NULL;
        for (slotIndex = 0; slotIndex < AUDIO_SEQUENCE_TIMER_COUNT; slotIndex++) {
            if (sequenceId == data_0216274c[slotIndex * 2]) {
                freeSlot = NULL;
                break;
            }
            if (freeSlot == NULL && data_0216274c[slotIndex * 2] == AUDIO_SEQUENCE_NONE) {
                freeSlot = &data_0216274c[slotIndex * 2];
            }
        }
        if (freeSlot != NULL) {
            if (func_02113c88(0, sequenceId) > 0) {
                return 0;
            }
            if ((*(s32 (**)(void *, s32))(data_02155c7c + AUDIO_SEQUENCE_START_CALLBACK))(data_0216273c, sequenceId)) {
                func_02113ce8(data_0216273c, data_02155c7c[0]);
                freeSlot[AUDIO_SEQUENCE_TIMER_ID] = (s16)sequenceId;
                freeSlot[AUDIO_SEQUENCE_TIMER_REMAINING] = AUDIO_SEQUENCE_RETRIGGER_DELAY;
            }
        }
    }
    return 1;
}

/* Check whether owner zero has reached six active paired-tag sounds. */
s32 func_0210d548(void) {
    s32 atSoundLimit = 0;
    if (func_02113c34(AUDIO_SEQUENCE_OWNER_TAG) >= AUDIO_SEQUENCE_ACTIVE_SOUND_LIMIT) {
        atSoundLimit = 1;
    }
    return atSoundLimit;
}

/* Immediately stop active sounds tagged with the requested sequence ID. */
void func_0210d568(s32 sequenceId) {
    if (sequenceId < 0) {
        return;
    }
    if (func_02113c88(AUDIO_SEQUENCE_OWNER_TAG, sequenceId) <= 0) {
        return;
    }
    func_02113b68(AUDIO_SEQUENCE_OWNER_TAG, sequenceId, AUDIO_SEQUENCE_STOP_IMMEDIATELY);
}

/* Stop and detach the secondary sound sequence, then clear its tracked ID. */
void func_0210d5a0(void) {
    func_02113b58(data_02162744, 0);
    func_02113c18(data_02162744);
    *(s32 *)(data_02162730 + AUDIO_SECONDARY_SEQUENCE_ID) = AUDIO_SEQUENCE_NONE;
}

/* Replace the secondary sequence, restoring full player volume and its configured gain. */
void func_0210d5dc(s32 sequenceId) {
    void *handle = data_02162744;
    func_0210d5a0();
    if (sequenceId > AUDIO_SEQUENCE_NONE) {
        func_02116078(handle, sequenceId);
        func_02113ce8(handle, AUDIO_SEQUENCE_FULL_VOLUME);
        func_02113d10(handle, data_02155c7c[AUDIO_SECONDARY_SEQUENCE_VOLUME_INDEX], 0);
    }
    *(s32 *)(data_02162730 + AUDIO_SECONDARY_SEQUENCE_ID) = sequenceId;
    *(s32 *)(data_02162730 + AUDIO_SECONDARY_SEQUENCE_PENDING_ID) = AUDIO_SEQUENCE_NONE;
}

/* Fade out the secondary sequence before starting a pending ID, or switch immediately. */
void func_0210d648(s32 sequenceId, s32 fadeFrames) {
    void *sequenceHandle = data_02162744;
    if (fadeFrames == 0) {
        func_0210d5dc(sequenceId);
        return;
    }
    func_02113b58(sequenceHandle, fadeFrames >> data_02162834);
    *(s32 *)(data_02162730 + AUDIO_SECONDARY_SEQUENCE_PENDING_ID) = sequenceId;
    if (sequenceId < 0) {
        *(s32 *)(data_02162730 + AUDIO_SECONDARY_SEQUENCE_ID) = AUDIO_SEQUENCE_NONE;
    }
}

void func_0210d6a4(void) {
}

/* Start a sequence through the configured callback and apply its primary volume. */
void func_0210d6a8(void *handle, s32 sequenceId) {
    if (!(*(s32 (**)(void *, s32))(data_02155c7c + AUDIO_SEQUENCE_START_CALLBACK))(handle, sequenceId)) {
        return;
    }
    func_02113ce8(handle, data_02155c7c[AUDIO_PRIMARY_SEQUENCE_VOLUME_INDEX]);
}

