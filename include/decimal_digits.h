#ifndef DECIMAL_DIGITS_H
#define DECIMAL_DIGITS_H
/* Unpacked decimal digits, most significant first; storage extends past digits[1]. */
typedef struct DecimalDigits {
    u8 unk00[2]; /* Sign/format bytes; unsigned conversion clears byte zero. */
    s16 unk02;   /* Decimal exponent of the first digit. */
    u8 unk04;    /* Number of significant digits. */
    u8 digits[1];
} DecimalDigits;
#endif
