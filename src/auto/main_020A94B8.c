/* 43 functions from 0x020A94B8 to 0x020AA464 (main), found by ds-decomp. */
#include "common.h"
#include "map_cell_pattern.h"
#include "text_printer.h"
typedef MapCellPattern6 Table6_020a9b40;
typedef MapCellPattern7 Table7_020a9b40;
extern const Table6_020a9b40 data_02143804,data_021437d4;
extern const Table7_020a9b40 data_02143834;
extern u32 gLcgState[3];
extern void *func_020a9a80(void);
extern void func_021167f0(void *,void *);

extern void *data_02155c3c;
extern char data_02150098[];
extern void *func_0210c594(s32, void *);
extern void func_0210c5dc(void *);
extern void func_02005e80(char *, char *, s32);
extern void *func_02109b14(char *, s32);
extern void func_021091b4(void);
extern void func_020a9d60(void *);
extern void func_020a9b40(void *);
extern u8 *data_02162880;
extern u32 data_021601d4;
extern void func_020a9988(void);
extern void func_0210d9e4(void *);
void func_020a9a58(void);
void func_020a9abc(u8 *);
void func_020a9b28(void *);
extern void func_021167ac(void *, s32);
extern u8 *data_021600e4;
extern void func_020aa348(void *);
extern void linked_list_remove(void *, void *);
extern u16 func_02002404(s32, s32);
extern void func_020a655c(void *, void *, u16, s32, s32);
extern s32 func_020a932c(void *);
extern u32 data_021601d4;

extern void func_0210da44(void);
extern void func_020aa65c(void);
extern void func_02066b7c(s32, s32, void *);
extern void func_02066bdc(void);
/* Load a Japanese message archive into an owned handle, freeing the handle if loading fails. */
void *func_020a94b8(s32 archiveName) {
    char path[0x40];
    void **archiveHandle = func_0210c594(4, data_02155c3c);
    if (archiveHandle == NULL) {
        return NULL;
    }
    func_02005e80(path, data_02150098, archiveName);
    *archiveHandle = func_02109b14(path, 0);
    if (*archiveHandle == NULL) {
        if (archiveHandle != NULL) {
            func_0210c5dc(archiveHandle);
        }
        return NULL;
    }
    func_021091b4();
    return archiveHandle;
}

/* Free the message archive data and its owned handle. */
void func_020a9544(void **archiveHandle) {
    if (archiveHandle != NULL) {
        if (*archiveHandle != NULL) {
            func_0210c5dc(*archiveHandle);
            *archiveHandle = NULL;
        }
        if (archiveHandle != NULL) {
            func_0210c5dc(archiveHandle);
        }
    }
}

/* Free a message archive and its owned handle, then clear the caller's handle. */
void func_020a957c(void ***archiveHandle) {
    if (*archiveHandle != NULL) {
        if (**archiveHandle != NULL) {
            func_0210c5dc(**archiveHandle);
            **archiveHandle = NULL;
        }
        if (*archiveHandle != NULL) {
            func_0210c5dc(*archiveHandle);
            *archiveHandle = NULL;
        }
        *archiveHandle = NULL;
    }
}

/* Find encoded message data by ID in a zero-terminated archive directory. */
void *func_020a95d0(void **archiveHandle, u32 messageId) {
    u32 *entry;
    u32 dataOffset;
    u8 *archive = *archiveHandle;
    u32 entryId;
    u32 messageOffset;
    dataOffset = *(u32 *)archive;
    entry = (u32 *)(archive + MESSAGE_ARCHIVE_HEADER_BYTES);
    do {
        entryId = entry[MESSAGE_ARCHIVE_ENTRY_ID];
        if (entryId == MESSAGE_ARCHIVE_END_ID) {
            return NULL;
        }
        messageOffset = entry[MESSAGE_ARCHIVE_ENTRY_OFFSET];
        entry += MESSAGE_ARCHIVE_ENTRY_WORDS;
    } while (entryId != messageId);
    return archive + MESSAGE_ARCHIVE_HEADER_BYTES + dataOffset + messageOffset;
}

/* Initialize a message printer's renderer, position and encoded text cursor. */
void func_020a9610(u32 *printer, void **archiveHandle, u32 messageId, u32 rendererAddress, u32 x, u32 y) {
    printer[TEXT_PRINTER_ARCHIVE_WORD] = (u32)archiveHandle;
    printer[TEXT_PRINTER_RENDERER_WORD] = rendererAddress;
    printer[TEXT_PRINTER_X_WORD] = x;
    printer[TEXT_PRINTER_Y_WORD] = y;
    printer[TEXT_PRINTER_TEXT_WORD] = (u32)func_020a95d0(archiveHandle, messageId);
    printer[TEXT_PRINTER_INSERT_CURSOR_WORD] = 0;
}

/* Draw the next decoded glyph, advance its horizontal position, and classify text controls. */
s32 func_020a9648(u32 *printer) {
    s32 code = func_020a9194(printer + 4);
    if (code < TEXT_MEASURE_GLYPH_LIMIT) {
        if (code != 0) {
            void *renderer = (void *)printer[1];
            (*(void (**)(void *, u32, u32, s32))renderer)(renderer, printer[2], printer[3], code);
        }
        printer[2] += func_020a916c(code);
        return (code == 0) ? TEXT_PRINTER_EMPTY : TEXT_PRINTER_GLYPH;
    }
    if (code == 0xff00) {
        return TEXT_PRINTER_END;
    }
    if (code == TEXT_MEASURE_MARKER) {
        return TEXT_PRINTER_MARKER;
    }
    if (code == TEXT_MEASURE_NEWLINE) {
        return TEXT_PRINTER_NEWLINE;
    }
    return TEXT_PRINTER_CONTROL;
}

s32 func_020a96d4(u32 *arg0) {
    s32 res;
    while ((res = func_020a9648(arg0)) >= 4) {
    }
    return res;
}

u32 func_020a96f0(u32 textAddress) {
    /* Sum glyph advances in encoded text, expanding inserted names and ignoring control codes. */
    u32 width = 0;
    u32 textCursor[2];
    s32 code;
    textCursor[0] = textAddress;
    textCursor[1] = 0;
    while (1) {
        code = func_020a9194(textCursor);
        if (code < 0x500) {
            width += func_020a916c(code);
        } else if (code == TEXT_CODE_END) {
            return width;
        }
    }
}

/* Measure the requested line after skipping the encoded text header, recording marker controls. */
u32 func_020a9738(u32 encodedText, u16 lineNumber) {
    u32 lineWidth = 0;
    u16 linesRemaining = lineNumber;
    u32 headerSkipped = 0;
    u32 cursor[2];
    s32 code;
    cursor[0] = encodedText;
    cursor[1] = 0;
    while (1) {
        code = func_020a932c(cursor);
        if (headerSkipped == 0) {
            cursor[0] += code + 3;
            headerSkipped++;
            continue;
        }
        if (code < TEXT_MEASURE_GLYPH_LIMIT) {
            lineWidth += func_020a916c(code);
            continue;
        }
        if (code == TEXT_MEASURE_NEWLINE) {
            linesRemaining--;
            if (linesRemaining == 0) {
                break;
            }
            lineWidth = 0;
            continue;
        }
        if (code == TEXT_MEASURE_MARKER) {
            data_021601d4 = 1;
        }
    }
    return lineWidth;
}

u32 func_020a97e4(void **archiveHandle, u32 messageId) {
    /* Sum glyph advances in a message, skipping control codes through the terminator. */
    u32 width = 0;
    u32 textCursor[2];
    s32 code;
    void *message = func_020a95d0(archiveHandle, messageId);
    textCursor[0] = (u32)message;
    textCursor[1] = 0;
    while (1) {
        code = func_020a9194(textCursor);
        if (code < TEXT_MEASURE_GLYPH_LIMIT) {
            width += func_020a916c(code);
        } else if (code == TEXT_CODE_END) {
            return width;
        }
    }
}

void func_020a9830(u8 *printer, u8 *textState, u32 unk20, u32 unk24, u32 startX, u32 startY) {
    /* Register a text printer callback and initialize its origin and line spacing. */
    *(u8 **)(printer + TEXT_TASK_TEXT_STATE) = textState;
    *(void (**)(void))(printer + TEXT_TASK_CALLBACK) = func_020a9a58;
    *(u32 *)(printer + TEXT_TASK_PRIORITY) = TEXT_TASK_DEFAULT_PRIORITY;
    *(u8 **)(printer + TEXT_TASK_CONTEXT) = printer;
    func_0210d9e4(printer);
    *(u32 *)(printer + TEXT_TASK_UNK20) = unk20;
    *(u32 *)(printer + TEXT_TASK_UNK24) = unk24;
    *(u32 *)(printer + TEXT_TASK_START_X) = startX;
    *(u32 *)(printer + TEXT_TASK_START_Y) = startY;
    *(u32 *)(*(u8 **)(printer + TEXT_TASK_TEXT_STATE) + TEXT_STATE_CURSOR_X) = startX;
    *(u32 *)(*(u8 **)(printer + TEXT_TASK_TEXT_STATE) + TEXT_STATE_CURSOR_Y) = startY;
    *(u32 *)(printer + TEXT_TASK_LINE_HEIGHT) = TEXT_TASK_DEFAULT_LINE_HEIGHT;
    *(u32 *)(printer + TEXT_TASK_DELAY) = 0;
    *(u32 *)(printer + TEXT_TASK_ACTIVE) = 0;
}

void func_020a98a0(void) {
    func_0210da44();
}

/* Restart printing at the configured origin when an encoded text cursor is present. */
void func_020a98ac(u8 *printer) {
    *(u32 *)(*(u8 **)(printer + TEXT_TASK_TEXT_STATE) + TEXT_STATE_CURSOR_X) = *(u32 *)(printer + TEXT_TASK_START_X);
    *(u32 *)(*(u8 **)(printer + TEXT_TASK_TEXT_STATE) + TEXT_STATE_CURSOR_Y) = *(u32 *)(printer + TEXT_TASK_START_Y);
    *(u32 *)(printer + TEXT_TASK_DELAY) = 0;
    *(u32 *)(printer + TEXT_TASK_ACTIVE) = (*(u32 *)(*(u8 **)(printer + TEXT_TASK_TEXT_STATE) + TEXT_STATE_ENCODED_CURSOR) != 0) ? 1 : 0;
    data_021601d4 = 0;
}

/* Finish the active text immediately, then invoke the drawable's completion hook. */
void func_020a98f4(u8 *printer) {
    u8 *drawable;
    data_02162880 = printer;
    data_021601d4 = 0;
    if (*(u32 *)(printer + TEXT_TASK_ACTIVE) == 0) {
        return;
    }
    while (*(u32 *)(printer + TEXT_TASK_ACTIVE) != 0) {
        func_020a9988();
    }
    drawable = *(u8 **)(*(u8 **)(printer + TEXT_TASK_TEXT_STATE) + TEXT_STATE_DRAWABLE);
    (*(void (**)(void *))(drawable + 8))(drawable);
}

void func_020a994c(u8 *printer) {
    /* Clear and refresh the drawable when present, then stop the text printer. */
    u8 *textState = *(u8 **)(printer + TEXT_TASK_TEXT_STATE);
    if (textState != NULL) {
        u8 *drawable = *(u8 **)(textState + TEXT_STATE_DRAWABLE);
        (*(void (**)(void *))(drawable + 4))(drawable);
        drawable = *(u8 **)(*(u8 **)(printer + TEXT_TASK_TEXT_STATE) + TEXT_STATE_DRAWABLE);
        (*(void (**)(void *))(drawable + 8))(drawable);
    }
    *(u32 *)(printer + TEXT_TASK_ACTIVE) = 0;
}

/* Advance the active text printer, updating its cursor and completion state. */
void func_020a9988(void) {
    u8 *printer = data_02162880;
    u8 *textState;
    u8 *cursor;
    s32 done;

    if (*(s32 *)(printer + 0x14) == 0 || *(void **)(*(u8 **)(printer + 0x18) + 0x10) == NULL) {
        return;
    }

    switch (func_020a96d4(*(u32 **)(printer + 0x18))) {
        case TEXT_PRINTER_END:
            break;
        case TEXT_PRINTER_EMPTY:
            break;
        case TEXT_PRINTER_GLYPH:
            *(s32 *)(printer + 0x30) -= 1;
            break;
        case TEXT_PRINTER_NEWLINE:
            *(u32 *)(*(u8 **)(printer + 0x18) + 8) = *(u32 *)(printer + 0x28);
            *(s32 *)(*(u8 **)(printer + 0x18) + 0xc) += *(s32 *)(printer + 0x1c);
            break;
        case TEXT_PRINTER_CONTROL:
            break;
        case TEXT_PRINTER_MARKER:
            data_021601d4 = 1;
            break;
    }

    textState = *(u8 **)(printer + 0x18);
    cursor = *(u8 **)(textState + 0x10);
    if (cursor == NULL) {
        done = 1;
    } else if (*(s32 *)(textState + 0x14) == 0 && *cursor == 0xff) {
        done = 1;
    } else {
        done = 0;
    }
    if (done != 0) {
        *(s32 *)(printer + 0x14) = 0;
    }
}

/* Advance the scheduled text printer and flush its drawable. */
void func_020a9a58(void) {
    u8 *printer = data_02162880;
    u8 *drawable;
    func_020a9988();
    drawable = *(u8 **)(*(u8 **)(printer + TEXT_TASK_TEXT_STATE) + TEXT_STATE_DRAWABLE);
    (*(void (**)(void *))(drawable + TEXT_DRAWABLE_FLUSH_METHOD))(drawable);
}

/* Allocate a zeroed map decoration and initialize its default state. */
void *func_020a9a80(void) {
    void *decoration = func_0210c594(MAP_DECORATION_BYTES, data_02155c3c);
    func_020a9abc(decoration);
    return decoration;
}

extern void func_0210c5dc(void *);
void func_020a9aa8(void *arg0) {
    if (arg0 != NULL) {
        func_0210c5dc(arg0);
    }
}

void func_020a9abc(u8 *arg0) {
    arg0[8] = 0x1f;
}

/* Reset the state of every decoration in a map cell's list. */
void func_020a9ac8(u8 **decorationList) {
    u8 *decoration = *decorationList;
    while (decoration != NULL) {
        func_020a9abc(decoration);
        decoration = *(u8 **)(decoration + MAP_DECORATION_NEXT);
    }
}

/* Initialize cell coordinates and lists, then populate its decoration pattern. */
void func_020a9af0(u8 *cell, u16 row, u16 column) {
    *(u16 *)(cell + MAP_CELL_GRID_ROW) = row;
    *(u16 *)(cell + MAP_CELL_GRID_COLUMN) = column;
    *(u16 *)(cell + MAP_CELL_FLAGS) = 0;
    func_021167ac(cell, MAP_DECORATION_LINK_OFFSET);
    func_021167ac(cell + MAP_CELL_SELECTIONS, MAP_SELECTION_LINK_OFFSET);
    func_020a9b28(cell);
}

void func_020a9b28(void *arg0) {
    func_020a9d60(arg0);
    func_020a9b40(arg0);
}

/* Fill a map cell with one randomly selected decoration pattern. */
void func_020a9b40(void *cell) {
    u8 *cellBytes = cell;
    u32 seed;
    seed = gLcgState[1] * gLcgState[0] + gLcgState[2];
    gLcgState[0] = seed;
    switch ((s16)(u16)(((seed >> 16) * 3) >> 16)) {
    case 0: {
        MapCellPattern6 pattern = data_02143804;
        u16 entryIndex;
        for (entryIndex = 0; entryIndex < 6; entryIndex++) {
            u8 *decoration = func_020a9a80();
            *(s16 *)(decoration) = pattern.v[entryIndex][MAP_PATTERN_X];
            *(s16 *)(decoration + 2) = pattern.v[entryIndex][MAP_PATTERN_Y];
            decoration[4] = pattern.v[entryIndex][MAP_PATTERN_VARIANT];
            *(s16 *)(decoration + MAP_DECORATION_GRAPHIC_ID) =
                *(s16 *)(cellBytes + MAP_CELL_ROW) * 10 + 80 +
                pattern.v[entryIndex][MAP_PATTERN_GRAPHIC_OFFSET];
            func_021167f0(cellBytes, decoration);
        }
        break;
    }
    case 1: {
        MapCellPattern7 pattern = data_02143834;
        u16 entryIndex;
        for (entryIndex = 0; entryIndex < 7; entryIndex++) {
            u8 *decoration = func_020a9a80();
            *(s16 *)(decoration) = pattern.v[entryIndex][MAP_PATTERN_X];
            *(s16 *)(decoration + 2) = pattern.v[entryIndex][MAP_PATTERN_Y];
            decoration[4] = pattern.v[entryIndex][MAP_PATTERN_VARIANT];
            *(s16 *)(decoration + MAP_DECORATION_GRAPHIC_ID) =
                *(s16 *)(cellBytes + MAP_CELL_ROW) * 10 + 80 +
                pattern.v[entryIndex][MAP_PATTERN_GRAPHIC_OFFSET];
            func_021167f0(cellBytes, decoration);
        }
        break;
    }
    case 2: {
        MapCellPattern6 pattern = data_021437d4;
        u16 entryIndex;
        for (entryIndex = 0; entryIndex < 6; entryIndex++) {
            u8 *decoration = func_020a9a80();
            *(s16 *)(decoration) = pattern.v[entryIndex][MAP_PATTERN_X];
            *(s16 *)(decoration + 2) = pattern.v[entryIndex][MAP_PATTERN_Y];
            decoration[4] = pattern.v[entryIndex][MAP_PATTERN_VARIANT];
            *(s16 *)(decoration + MAP_DECORATION_GRAPHIC_ID) =
                *(s16 *)(cellBytes + MAP_CELL_ROW) * 10 + 80 +
                pattern.v[entryIndex][MAP_PATTERN_GRAPHIC_OFFSET];
            func_021167f0(cellBytes, decoration);
        }
        break;
    }
    }
}

