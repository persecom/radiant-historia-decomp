/* 16 functions from 0x02012E3C to 0x020139A4 (main), found by ds-decomp. */
#include "common.h"

extern u32 data_02145c2c;
extern u32 data_02145c8c[];
extern s32 func_0201f800(u32);
extern void func_02012d64(u32 *, s32);
extern void func_02012d90(u32 *, s32, s32);
extern void func_02012de4(u32 *, const s8 *, s32);

#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes on
#pragma opt_common_subs off
#pragma opt_dead_assignments off
s32 func_02012e3c(s8 *dst, u32 size, const s8 *fmt, u8 *ap) {
    s8 digits[24];
    u32 out[3];
    s8 prefix[4];
    out[0] = size;
    out[2] = (u32)dst;
    out[1] = (u32)dst;
    if (*fmt != 0) do {
        s32 c = *fmt;
        if ((((u32)(u8)c ^ 0x20) - 0xa1) < 0x3c) {
            func_02012d64(out, c);
            c = *++fmt;
            if (c == 0) continue;
            func_02012d64(out, *fmt++);
            continue;
        }
        if (c != '%') {
            fmt++;
            func_02012d64(out, c);
            continue;
        }
        {
            long prefixes;
            s32 flags, width, precision;
            flags = 0; width = 0; precision = -1;
            const s8 *start = fmt;
            s32 base = 10;
            s32 hex = 0x57;
            long count;
            u64 value;
            for (;;) {
                c = *++fmt;
                switch (c) {
                case '+':
                    if (fmt[-1] != ' ') goto flags_done;
                    flags |= 2;
                    break;
                case ' ': flags |= 1; break;
                case '-': flags |= 8; break;
                case '0': flags |= 16; break;
                default: goto flags_done;
                }
            }
flags_done:
            if (c == '*') {
                width = (s32)*(u32 *)((ap += 4) - 4);
                fmt++;
                if (width < 0) {
                    width = -width;
                    flags |= 8;
                }
            } else {
                while (*fmt >= '0' && *fmt <= '9') {
                    width = width * 10 + *fmt++ - '0';
                }
            }
            if (*fmt == '.') {
                ++fmt;
                precision = 0;
                if (*fmt == '*') {
                    precision = (s32)*(u32 *)((ap += 4) - 4);
                    fmt++;
                    if (precision < 0) precision = -1;
                } else {
                    while (*fmt >= '0' && *fmt <= '9')
                        precision = precision * 10 + *fmt++ - '0';
                }
            }
            switch (*fmt) {
            case 'h':
                if (*++fmt != 'h') flags |= 0x40;
                else { fmt++; flags |= 0x100; }
                break;
            case 'l':
                if (*++fmt != 'l') flags |= 0x20;
                else { fmt++; flags |= 0x80; }
                break;
            }
            switch (*fmt) {
            case 'o': flags |= 0x1000; base = 8; break;
            case 'u': flags |= 0x1000; break;
            case 'X': hex = 0x37; goto hexadecimal;
            case 'p': flags |= 4; precision = 8; goto hexadecimal;
            case 'd': case 'i': break;
            case 'c':
                if (precision >= 0) goto invalid;
                {
                    s32 c = (s32)*(u32 *)((ap += 4) - 4);
                    if (flags & 8) {
                        func_02012d64(out, (s8)c);
                        func_02012d90(out, ' ', width - 1);
                    } else {
                        func_02012d90(out, (s8)((flags & 16) ? '0' : ' '), width - 1);
                        func_02012d64(out, (s8)c);
                    }
                }
                fmt++;
                continue;
            case 's':
                {
                    s32 len;
                    const s8 *str = (const s8 *)*(u32 *)((ap += 4) - 4);
                    len = 0;
                    if (precision < 0) {
                        while (str[len]) len++;
                    } else {
                        while (len < precision && str[len]) len++;
                    }
                    width -= len;
                    if (flags & 8) {
                        func_02012de4(out, str, len);
                        func_02012d90(out, ' ', width);
                    } else {
                        func_02012d90(out, (s8)((flags & 16) ? '0' : ' '), width);
                        func_02012de4(out, str, len);
                    }
                }
                fmt++;
                continue;
            case '%':
                if (start + 1 == fmt) {
                    func_02012d64(out, *fmt++);
                    continue;
                }
            default:
invalid:
                func_02012de4(out, start, fmt-start);
                continue;
            case 'x':
hexadecimal:
                flags |= 0x1000; base = 16; break;
            }
            prefixes = 0;
            if (flags & 8) flags &= ~16;
            if (precision >= 0) flags &= ~16;
            else precision = 1;
            if (flags & 0x1000) {
                if (flags & 0x100) value = (u8)*(u32 *)((ap += 4) - 4);
                else if (flags & 0x40) value = (u16)*(u32 *)((ap += 4) - 4);
                else if (flags & 0x80) { value = *(u64 *)((ap += 8) - 8); }
                else value = *(u32 *)((ap += 4) - 4);
                flags &= ~3;
                if (flags & 4) {
                    if (base == 16) {
                        if (value) {
                            prefix[0] = hex + 0x21;
                            prefix[1] = '0';
                            prefixes = 2;
                        }
                    } else if (base == 8) {
                        prefix[0] = '0';
                        prefixes = 1;
                    }
                }
            } else {
                if (flags & 0x100) value = (s64)(s8)*(u32 *)((ap += 4) - 4);
                else if (flags & 0x40) value = (s64)(s16)*(u32 *)((ap += 4) - 4);
                else if (flags & 0x80) { value = *(u64 *)((ap += 8) - 8); }
                else value = (s64)(s32)*(u32 *)((ap += 4) - 4);
                if (((value >> 32) & 0x80000000) != 0) {
                    value = ~value;
                    prefix[0] = '-';
                    value += 1;
                    prefixes = 1;
                } else if (value != 0 || precision != 0) {
                    if (flags & 2) {
                        prefix[0] = '+';
                        prefixes = 1;
                    } else if (flags & 1) {
                        prefix[0] = ' ';
                        prefixes = 1;
                    }
                }
            }
            count = 0;
            switch (base) {
            case 8:
                while (value != 0) {
                    s32 digit = value & 7;
                    value >>= 3;
                    digits[count++] = digit + '0';
                }
                break;
            case 10:
                if ((value >> 32) == 0) {
                    u32 v = (u32)value;
                    while (v != 0) {
                        u32 q = v / 10;
                        u32 rem = v - q*10;
                        v = q;
                        digits[count++] = '0' + rem;
                    }
                } else {
                    while (value != 0) {
                        u64 q = value / 10;
                        digits[count++] = '0' + (u32)(value - q*10);
                        value = q;
                    }
                }
                break;
            case 16:
                while (value != 0) {
                    s32 digit = value & 15;
                    value >>= 4;
                    digits[count++] = digit < 10 ? digit + '0' : digit + hex;
                }
                break;
            }
            {
            s8 *buffer = digits;
            u32 *output = out;
            s32 left;
            if (prefixes > 0 && prefix[0] == '0') {
                buffer[count++] = '0';
                prefixes = 0;
            }
            precision -= count;
            if ((flags & 16) && precision < width-count-prefixes)
                precision = width-count-prefixes;
            if (precision > 0) width -= precision;
            width -= prefixes + count;
            left = flags & 8;
            if (!left) func_02012d90(out, ' ', width);
            while (prefixes > 0) func_02012d64(output, prefix[--prefixes]);
            func_02012d90(out, '0', precision);
            while (count > 0) func_02012d64(out, digits[--count]);
            if (left) func_02012d90(out, ' ', width);
            }
        }
next:
        fmt++;
    }
    while (*fmt != 0);
    if (out[0] != 0) *(s8 *)out[1] = 0;
    else if (size != 0) *((s8 *)out[2] + size - 1) = 0;
    return (s8 *)out[1] - (s8 *)out[2];
}
#pragma pop
s32 func_02013618(void) {
    return func_0201f800(data_02145c2c);
}

s32 func_02013630(s32 x) {
    return x < 0 ? -x : x;
}

/* Count set bits by summing pairs, nibbles, bytes, and larger groups in parallel. */
unsigned int func_0201363c(u64 bits)
{
    bits = bits - ((bits >> 1) & BIT_COUNT_PAIRS_U64);
    bits = (bits & BIT_COUNT_QUADS_U64) + ((bits >> 2) & BIT_COUNT_QUADS_U64);
    bits = (bits + (bits >> 4)) & BIT_COUNT_NIBBLES_U64;
    bits += bits >> 8;
    bits += bits >> 16;
    bits += bits >> 32;
    if (bits)
    {
    }
    return bits & 0xff;
}

s32 func_020136d0(s32 arg0, ...) {
    s32 *args = &arg0;
    return (args[1] & 0x80000000) != 0;
}

/* Classify the binary64 argument from its two ABI words, ignoring the sign bit. */
s32 func_020136ec(s32 valueLowWord, ...) {
    u32 highWord = ((u32 *)&valueLowWord)[1];
    switch (highWord & DBL_HIGH_EXPONENT_MASK) {
        case DOUBLE_HIGH_INFINITY:
            if ((highWord & DOUBLE_HIGH_FRACTION_MASK) || ((u32 *)&valueLowWord)[0]) {
                return RUNTIME_FP_NAN;
            }
            return RUNTIME_FP_INFINITY;
        case 0:
            if ((highWord & DOUBLE_HIGH_FRACTION_MASK) || ((u32 *)&valueLowWord)[0]) {
                return RUNTIME_FP_SUBNORMAL;
            }
            return RUNTIME_FP_ZERO;
        default:
            return RUNTIME_FP_NORMAL;
    }
}

s32 func_0201375c(s32 a, s32 b, s32 c) {
    return ((s32 (*)(s32, s32, s32))(*(u32 *)data_02145c8c[2]))(a, b, c);
}

/* Decode one single-byte character, reporting an empty input buffer as an error. */
s32 func_02013778(u16 *wideCharacter, const u8 *source, u32 availableBytes) {
    if (!source) {
        return 0;
    }
    if (!availableBytes) {
        return -1;
    }
    if (wideCharacter) {
        *wideCharacter = *source;
    }
    if (*source == 0) {
        return 0;
    }
    return 1;
}

extern u32 data_02145c8c[];
s32 func_020137b0(u8 *arg0, u8 arg1) {
    if (arg0 == 0) {
        return 0;
    }
    *arg0 = arg1;
    return 1;
}

u32 func_020137c4(u32 *out, u16 code) {
    u32 **fn = (u32 **)(data_02145c8c[2] + 4);
    return ((u32 (*)(u32 *, u16))*fn)(out, code);
}

/* Encode a wide string with the current character converter up to the byte limit. */
u32 func_020137e0(u8 *destination, u16 *wideString, u32 maxBytes) {
    u32 bytesWritten;
    u32 encodedCharacter;
    u16 character;
    u32 encodedLength;

    bytesWritten = 0;
    if (destination == 0 || wideString == 0) {
        return 0;
    }
    for (;;) {
        if (*wideString == 0) {
            destination[bytesWritten] = 0;
            break;
        }
        character = *wideString++;
        encodedLength = func_020137c4(&encodedCharacter, character);
        if (bytesWritten + encodedLength > maxBytes) {
            break;
        }
        func_02016e88((char *)destination + bytesWritten, (const char *)&encodedCharacter, encodedLength);
        bytesWritten += encodedLength;
        if (bytesWritten > maxBytes) {
            break;
        }
    }
    return bytesWritten;
}

u8 *func_02013858(u8 *dst, const u8 *src, u32 n) {
    u8 *p = dst;
    if (n == 0) {
        return dst;
    }
    do {
        *p++ = *src++;
    } while (--n != 0);
    return dst;
}

extern void func_020138f8(void *, s32, u32);
void *func_02013878(void *arg0, s32 arg1, u32 arg2) {
    func_020138f8(arg0, arg1, arg2);
    return arg0;
}

/* Find the first matching byte within a bounded memory region. */
void *func_0201388c(const void *src, s32 value, u32 count) {
    const u8 *cursor = (const u8 *)src;
    u8 byte = value;
    while (count) {
        if (*cursor++ == byte) {
            return (void *)(cursor - 1);
        }
        count--;
    }
    return 0;
}

/* Compare unsigned byte buffers, returning -1, 0, or 1 in lexicographic order. */
s32 func_020138b8(const void *leftBuffer, const void *rightBuffer, u32 byteCount) {
    const u8 *left = (const u8 *)leftBuffer;
    const u8 *right = (const u8 *)rightBuffer;
    while (byteCount) {
        if (*left++ != *right++) {
            return *--left < *--right ? -1 : 1;
        }
        byteCount--;
    }
    return 0;
}

/* Fill bytes, aligning the destination before writing repeated words in 32-byte blocks. */
void func_020138f8(void *destination, s32 byteValue, u32 byteCount) {
    u32 fillWord = (u8)byteValue;
    u32 count;
    u8 *output = (u8 *)destination;

    if (byteCount >= 32) {
        count = (-(u32)output) & 3;
        if (count) {
            byteCount -= count;
            do {
                *output++ = fillWord;
            } while (--count);
        }
        if (fillWord) {
            fillWord |= (fillWord << 24) | (fillWord << 16) | (fillWord << 8);
        }
        count = byteCount >> 5;
        if (count) {
            do {
                ((u32 *)output)[0] = fillWord;
                ((u32 *)output)[1] = fillWord;
                ((u32 *)output)[2] = fillWord;
                ((u32 *)output)[3] = fillWord;
                ((u32 *)output)[4] = fillWord;
                ((u32 *)output)[5] = fillWord;
                ((u32 *)output)[6] = fillWord;
                ((u32 *)output)[7] = fillWord;
                output += 32;
            } while (--count);
        }
        count = (byteCount & 31) >> 2;
        if (count) {
            do {
                *(u32 *)output = fillWord;
                output += 4;
            } while (--count);
        }
        byteCount &= 3;
    }
    if (byteCount) {
        do {
            *output++ = fillWord;
        } while (--byteCount);
    }
}

