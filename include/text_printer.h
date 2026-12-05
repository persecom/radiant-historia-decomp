#ifndef TEXT_PRINTER_H
#define TEXT_PRINTER_H

/* The shared font buffer follows the 33 palette keys in the font resource table. */
enum { FONT_RESOURCE_BUFFER_WORD = 33 };

/* Results returned while consuming encoded text. */
enum TextPrinterStepResult {
    TEXT_PRINTER_END = 0,
    TEXT_PRINTER_EMPTY = 1,
    TEXT_PRINTER_GLYPH = 2,
    TEXT_PRINTER_NEWLINE = 3,
    TEXT_PRINTER_CONTROL = 4,
    TEXT_PRINTER_MARKER = 5
};

/* Control codes used while measuring an encoded text line. */
enum TextMeasureCode {
    TEXT_MEASURE_GLYPH_LIMIT = 0x500,
    TEXT_MEASURE_NEWLINE = 0xfd00,
    TEXT_MEASURE_MARKER = 0xfd14
};
/* Scheduled printer embeds a callback-list node before its text state and cursor settings. */
enum ScheduledTextPrinterLayout {
    TEXT_TASK_CALLBACK = 0, TEXT_TASK_PRIORITY = 4, TEXT_TASK_CONTEXT = 8,
    TEXT_TASK_ACTIVE = 0x14, TEXT_TASK_TEXT_STATE = 0x18,
    TEXT_TASK_LINE_HEIGHT = 0x1c, TEXT_TASK_UNK20 = 0x20, TEXT_TASK_UNK24 = 0x24,
    TEXT_TASK_START_X = 0x28, TEXT_TASK_START_Y = 0x2c, TEXT_TASK_DELAY = 0x30,
    TEXT_STATE_BYTES = 0x18,
    TEXT_STATE_DRAWABLE = 4, TEXT_STATE_ENCODED_CURSOR = 0x10,
    TEXT_DRAWABLE_FLUSH_METHOD = 8,
    TEXT_STATE_CURSOR_X = 8, TEXT_STATE_CURSOR_Y = 0xc,
    TEXT_TASK_SIZE = 0x34,
    TEXT_TASK_DEFAULT_PRIORITY = 1000, TEXT_TASK_DEFAULT_LINE_HEIGHT = 14
};
/* Clearing a text widget releases the owned allocation stored beside its drawable. */
enum { TEXT_WIDGET_OWNED_ALLOCATION = 0x34 };
/* Child-list storage used by composite widgets. */
enum CompositeWidgetLayout {
    COMPOSITE_WIDGET_CHILDREN = 0x54,
    UI_CHILD_LIST_SIZE = 8,
    COMPOSITE_WIDGET_INITIAL_CHILD_SLOTS = 12
};
/* Message archives begin with a data-section offset, then ID/offset pairs ending at ID zero. */
enum MessageArchiveLayout {
    MESSAGE_ARCHIVE_HEADER_BYTES = 4,
    MESSAGE_ARCHIVE_ENTRY_ID = 0,
    MESSAGE_ARCHIVE_ENTRY_OFFSET = 1,
    MESSAGE_ARCHIVE_ENTRY_WORDS = 2,
    MESSAGE_ARCHIVE_END_ID = 0
};
/* Six-word printer state: archive, renderer, coordinates and two-word encoded cursor. */
enum TextPrinterStateWord {
    TEXT_PRINTER_ARCHIVE_WORD = 0, TEXT_PRINTER_RENDERER_WORD = 1,
    TEXT_PRINTER_X_WORD = 2, TEXT_PRINTER_Y_WORD = 3,
    TEXT_PRINTER_TEXT_WORD = 4, TEXT_PRINTER_INSERT_CURSOR_WORD = 5
};
#endif
