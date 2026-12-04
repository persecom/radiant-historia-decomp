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

#endif
