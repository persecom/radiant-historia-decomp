#ifndef CSV_READER_H
#define CSV_READER_H

#include "common.h"

/* CSV data is tokenized in place; fields are NUL-terminated and rows retain newlines. */
typedef struct CsvReader {
    u8 *buffer;
    u32 size;
    const char *cursor;
} CsvReader;

#endif
