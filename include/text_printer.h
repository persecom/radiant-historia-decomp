#ifndef TEXT_PRINTER_H
#define TEXT_PRINTER_H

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
#endif
