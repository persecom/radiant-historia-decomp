/* 5 functions from 0x020139A4 to 0x02014994 (main), found by ds-decomp. */
#include "common.h"
extern u8 data_02145e54[],data_02145e5c[],data_02145e64[],data_02145e68[],data_02145e6c[],data_02145e74[],data_02145e7c[],data_02145e80[];
extern void func_02019580(void *,double,void *);
extern double func_0201e014(double);
extern char *strcpy(char *,const char *);
typedef struct { u8 a, b, c, d, e; } FormatText5;
typedef struct { u8 a, b, c, d; } FormatText4;


#include "runtime_format.h"

extern const u16 data_0213eb14[];
u8 *func_020139a4(u8 *fmt, s32 **argp, FormatSpec *out) {
    /* Parse one printf conversion specifier starting at '%' into *out. */
    FormatSpec spec;
    u8 *p = fmt + 1;
    u8 c = *p;
    int more;
    spec.padding = 1;
    spec.sign = 0;
    spec.unk2 = 0;
    spec.alternate = 0;
    spec.unk4 = 0;
    spec.width = 0;
    spec.precision = 0;
    if (c == '%') {
        spec.conversion = c;
        *out = spec;
        return p + 1;
    }
    do {
        more = 1;
        switch (c) {
        case '-':
            spec.padding = 0;
            break;
        case '+':
            spec.sign = 1;
            break;
        case ' ':
            if (spec.sign != 1)
                spec.sign = 2;
            break;
        case '#':
            spec.alternate = 1;
            break;
        case '0':
            if (spec.padding)
                spec.padding = 2;
            break;
        default:
            more = 0;
            break;
        }
        if (more)
            c = *++p;
        else
            break;
    } while (1);
    if (c == '*') {
        c = *++p;
        ++*argp;
        spec.width = (*argp)[-1];
        if (spec.width < 0) {
            spec.padding = 0;
            spec.width = -spec.width;
        }
    } else {
        while (c < 128 ? data_0213eb14[c] & 8 : 0) {
            spec.width = spec.width * 10 + (c - '0');
            c = *++p;
        }
    }
    if (spec.width > 509) {
        spec.conversion = 255;
        *out = spec;
        return p + 1;
    }
    if (c == '.') {
        c = *++p;
        spec.unk2 = 1;
        if (c == '*') {
            c = *++p;
            ++*argp;
            spec.precision = (*argp)[-1];
            if (spec.precision < 0)
                spec.unk2 = 0;
        } else {
            while (c < 128 ? data_0213eb14[c] & 8 : 0) {
                spec.precision = spec.precision * 10 + (c - '0');
                c = *++p;
            }
        }
    }
    more = 1;
    switch (c) {
    case 'h':
        spec.unk4 = 2;
        if (p[1] == 'h') {
            spec.unk4 = 1;
            c = *++p;
        }
        break;
    case 'l':
        spec.unk4 = 3;
        if (p[1] == 'l') {
            spec.unk4 = 4;
            c = *++p;
        }
        break;
    case 'L':
        spec.unk4 = 9;
        break;
    case 'j':
        spec.unk4 = 6;
        break;
    case 't':
        spec.unk4 = 8;
        break;
    case 'z':
        spec.unk4 = 7;
        break;
    default:
        more = 0;
        break;
    }
    if (more)
        c = *++p;
    spec.conversion = c;
    switch (c) {
    case 'd':
    case 'i':
    case 'u':
    case 'o':
    case 'x':
    case 'X':
        if (spec.unk4 == 9)
            spec.conversion = 255;
        else if (!spec.unk2)
            spec.precision = 1;
        else if (spec.padding == 2)
            spec.padding = 1;
        break;
    case 'f':
    case 'F':
        if (spec.unk4 == 2 || spec.unk4 == 6 || spec.unk4 == 7 || spec.unk4 == 8 || spec.unk4 == 4) {
            spec.conversion = 255;
            break;
        }
        if (!spec.unk2)
            spec.precision = 6;
        break;
    case 'a':
    case 'A':
        if (!spec.unk2)
            spec.precision = 13;
        if (spec.unk4 == 2 || spec.unk4 == 6 || spec.unk4 == 7 || spec.unk4 == 8 || spec.unk4 == 4 || spec.unk4 == 1)
            spec.conversion = 255;
        break;
    case 'g':
    case 'G':
        if (spec.precision == 0)
            spec.precision = 1;
    case 'e':
    case 'E':
        if (spec.unk4 == 2 || spec.unk4 == 1 || spec.unk4 == 6 || spec.unk4 == 7 || spec.unk4 == 8 || spec.unk4 == 4) {
            spec.conversion = 255;
            break;
        }
        if (!spec.unk2)
            spec.precision = 6;
        break;
    case 'p':
        spec.conversion = 'x';
        spec.alternate = 1;
        spec.unk4 = 3;
        spec.precision = 8;
        break;
    case 'c':
        if (spec.unk4 == 3)
            spec.unk4 = 5;
        else if (spec.unk2 || spec.unk4 != 0)
            spec.conversion = 255;
        break;
    case 's':
        if (spec.unk4 == 3)
            spec.unk4 = 5;
        else if (spec.unk4 != 0)
            spec.conversion = 255;
        break;
    case 'n':
        if (spec.unk4 == 9)
            spec.conversion = 255;
        break;
    default:
        spec.conversion = 255;
        break;
    }
    *out = spec;
    return p + 1;
}

/* Format a 32-bit integer backward from end, including precision, sign, and alternate radix prefixes. */
u8 *func_02013eb0(s32 value, u8 *end, FormatSpec spec) {
    u32 radix;
    u8 *cursor = end;
    s32 isNegative = 0;
    s32 digitCount = 0;
    s32 minimumDigits = spec.precision;
    u32 fieldWidth;
    s32 alternateForm = spec.alternate;
    s32 conversionChar = spec.conversion;
    s32 signMode = spec.sign;
    fieldWidth = spec.width;
    *--cursor = 0;
    if (value == 0 && minimumDigits == 0) {
        if (!alternateForm || conversionChar != 'o') return cursor;
    }
    switch (conversionChar) {
    case 'd': case 'i':
        radix = 10;
        if (value < 0) {
            if ((s64)value != (-9223372036854775807LL - 1)) value = -value;
            isNegative = 1;
        }
        break;
    case 'o': radix = 8; signMode = 0; break;
    case 'u': radix = 10; signMode = 0; break;
    case 'x': case 'X': radix = 16; signMode = 0; break;
    }
    do {
        s32 digit = (u32)value % radix;
        value = (u32)value / radix;
        if (digit < 10) digit += '0';
        else if (conversionChar == 'x') digit += 'a' - 10;
        else digit += 'A' - 10;
        *--cursor = digit;
        digitCount++;
    } while (value != 0);
    if (radix == 8 && alternateForm && *cursor != '0') {
        *--cursor = '0'; digitCount++;
    }
    if (spec.padding == FORMAT_PAD_ZEROES) {
        minimumDigits = fieldWidth;
        if (isNegative || signMode) minimumDigits--;
        if (radix == 16 && alternateForm) minimumDigits -= 2;
    }
    if (minimumDigits + (end - cursor) > FORMAT_INTEGER_BUFFER_LIMIT) return 0;
    while (digitCount < minimumDigits) { *--cursor = '0'; digitCount++; }
    if (radix == 16 && alternateForm) { *--cursor = conversionChar; *--cursor = '0'; }
    if (isNegative) *--cursor = '-';
    else if (signMode == FORMAT_SIGN_ALWAYS) *--cursor = '+';
    else if (signMode == FORMAT_SIGN_SPACE) *--cursor = ' ';
    return cursor;
}

/* Format a 64-bit integer backward into the buffer with precision, sign, and radix prefix. */
u8 *func_02014100(s64 value, u8 *end, FormatSpec spec) {
    u64 base;
    u8 *digits = end;
    s32 isNegative = 0;
    s32 digitCount = 0;
    s32 precision = spec.precision;
    s32 sign;
    u32 width;
    s32 alternate;
    s32 conversion;
    alternate=spec.alternate;
    width = spec.width;
    sign=spec.sign;
    conversion=spec.conversion;
    *--digits = 0;
    if (value == 0 && precision == 0) {
        if (!alternate || conversion != 'o') return digits;
    }
    switch (conversion) {
    case 'd': case 'i':
        base = 10;
        if (value < 0) {
            if ((s64)value != (-9223372036854775807LL - 1)) value = -value;
            isNegative = 1;
        }
        break;
    case 'o': base = 8; sign = 0; break;
    case 'u': base = 10; sign = 0; break;
    case 'x': case 'X': base = 16; sign = 0; break;
    }
    do {
        s32 digit = (u64)value % base;
        value = (u64)value / base;
        if (digit < 10) digit += '0';
        else if (conversion == 'x') digit += 'a' - 10;
        else digit += 'A' - 10;
        *--digits = digit;
        digitCount++;
    } while (value != 0);
    if (base == 8 && alternate && *digits != '0') {
        *--digits = '0'; digitCount++;
    }
    if (spec.padding == FORMAT_PAD_ZEROES) {
        precision = width;
        if (isNegative || sign) precision--;
        if (base == 16 && alternate) precision -= 2;
    }
    if (precision + (end - digits) > FORMAT_INTEGER_BUFFER_LIMIT) return 0;
    while (digitCount < precision) { *--digits = '0'; digitCount++; }
    if (base == 16 && alternate) { *--digits = conversion; *--digits = '0'; }
    if (isNegative) *--digits = '-';
    else if (sign == FORMAT_SIGN_ALWAYS) *--digits = '+';
    else if (sign == FORMAT_SIGN_SPACE) *--digits = ' ';
    return digits;
}
