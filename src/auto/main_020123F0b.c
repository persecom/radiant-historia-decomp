/* 14 functions from 0x02011EF4 to 0x02012E3C (main), found by ds-decomp. */
#include "common.h"

extern s32 func_02012634(s32, const char *, char *);
extern int strlen(const char *);
extern int strcmp(const char *, const char *);

int func_02012348(const char *);

#pragma optimization_level 3

#pragma push
#pragma optimization_level 3
#pragma scheduling off

#pragma pop

/* Compare at most count string bytes, skipping equal aligned words without NUL bytes. */
int func_020124a8(const u8 *left, const u8 *right, s32 count)
{
    u32 leftAlignment;
    u32 rightAlignment;
    s32 index;
    u32 lowBitsMask;
    if (count == 0) { goto done; }
    leftAlignment = ((u32)left) & 3;
    rightAlignment = ((u32)right) & 3;
    index = 0;
    lowBitsMask = 0x7f7f7f7f;
    if ((leftAlignment ^ rightAlignment) != 0) { goto bytes; }
    if (leftAlignment == 0) { goto words; }
    while ((((u32)index + leftAlignment) < 4) && (index < count)) {
        u8 leftByte = left[index];
        u8 rightByte = right[index];
        if ((leftByte != rightByte) || (leftByte == 0)) { return leftByte - rightByte; }
        index++;
    }
words:
    if (index > count - 4) { goto bytes; }
    do {
        u32 leftWord = *((const u32 *)(left + index));
        u32 rightWord = *((const u32 *)(right + index));
        u32 byteHighBits;
        u32 zeroByteBits;
        if (leftWord != rightWord) { break; }
        byteHighBits = (leftWord & lowBitsMask) + lowBitsMask;
        byteHighBits |= leftWord;
        byteHighBits |= lowBitsMask;
        zeroByteBits = ~byteHighBits;
        if (zeroByteBits != 0) { break; }
        index += 4;
    } while (index <= count - 4);
bytes:
    if (index >= count) { goto done; }
    do {
        u8 leftByte = left[index];
        u8 rightByte = right[index];
        if ((leftByte != rightByte) || (leftByte == 0)) { return leftByte - rightByte; }
        index++;
    } while (index < count);
done:
    return 0;
}

void func_02012590(s32 stringAddress, const char *format, ...) {
    /* Scan formatted values from a string using the stack-based variadic arguments. */
    char *arguments = (char *)((u32)&format & ~3) + 4;
    func_02012634(stringAddress, format, arguments);
}

/* Test for ASCII whitespace: tab through carriage return, or space. */
s32 func_020125b8(s32 character) {
    u32 whitespaceIndex = character - 9;
    s32 isWhitespace = 0;
    if (whitespaceIndex > 0x17) {
        return isWhitespace;
    }
    if (0x80001f & (1 << whitespaceIndex)) {
        isWhitespace = 1;
    }
    return isWhitespace;
}

#pragma scheduling off
void func_020125e0(u32 *bits, u32 firstBit, u32 endBit)
{
    /* Set the half-open bit range [firstBit, endBit), preserving surrounding bits. */
    if (firstBit >= endBit) {
        return;
    }
    do {
        u32 wordIndex = firstBit >> 5;
        u32 rangeMask = (~0U) << (firstBit & 0x1f);
        u32 endMask = (1U << (endBit & 0x1f)) - 1;
        u32 nextWordBit = (wordIndex + 1) << 5;
        if (endBit < nextWordBit) {
            rangeMask &= endMask;
        }
        bits[wordIndex] |= rangeMask;
        firstBit = nextWordBit;
    } while (firstBit < endBit);
}
#pragma scheduling on
extern void func_02008e24(u32, void *, u32);
struct ScanState {
    char **ap;
    s32 count;
    s32 inv;
    s32 got;
    const char *start;
    u32 bits[8];
};
s32 func_02012634(s32 arg0, const char *fmt, char *args)
{
    const char *s = (const char *)arg0;
    const char *start = s;
    const char *f = fmt;
    char **ap = (char **)args;
    s32 got = 0;
    u32 inv;
    u32 bits[8];
    s32 c = *f;
    s32 base;
    s32 flags;
    s32 width;
    s32 ch;
    s64 val;
    s32 n;
    char *dst;
    char *dst0;
    u32 digit;
    u32 k;
    s32 count = 0;

    while (c != 0) {
        if (func_020125b8(c) != 0) {
            if (func_020125b8(*f) != 0) {
                while (func_020125b8(*++f) != 0) { }
            }
            if (func_020125b8(*s) != 0) {
                while (func_020125b8(*++s) != 0) { }
            }
            goto next;
        }
        if (c != '%') {
            if (c != *s) break;
            if ((u32)(((u8)c ^ 0x20) - 0xa1) < 0x3c) {
                ch = *++s;
                if (c != ch) break;
            }
            s++;
            f++;
            goto next;
        }
        if (f[1] == '%') {
            if (c != *s) break;
            f += 2;
            goto next;
        }
        ch = *++f;
        val = 0;
        flags = 0;
        width = 0;
        if (ch == '*') { flags |= 0x2000; ch = *++f; }
        while (ch >= '0' && ch <= '9') {
            width = width * 10 + ch - '0';
            ch = *++f;
        }
        switch (ch) {
        case 'h':
            ch = *++f;
            if (ch != 'h') flags |= 0x40;
            else { flags |= 0x100; ch = *++f; }
            break;
        case 'l':
            ch = *++f;
            if (ch != 'l') flags |= 0x20;
            else { ch = *++f; flags |= 0x80; }
            break;
        }
        switch (ch) {
        case 'd': base = 10; goto parse_num;
        case 'i': base = -1; goto parse_num;
        case 'o': base = 8; goto parse_num;
        case 'u': flags |= 0x1000; base = 10; goto parse_num;
        case 'X': case 'p': case 'x': flags |= 0x1000; base = 16; goto parse_num;
        case 'n': goto parse_count;
        case 'c': case 's': goto parse_str;
        case '[': goto parse_set;
        default: goto finish;
        }

parse_count:
        if (!(flags & 0x2000)) count--;
        f++;
        val = s - start;
        goto store_val;

parse_num:
        f++;
        ch = *s;
        if (func_020125b8(ch) != 0) {
            do { ch = *++s; } while (func_020125b8(ch) != 0);
        }
again_sign:
        if (ch == '+') { flags |= 0x2; goto next_sign; }
        if (ch == '-') { flags |= 0x8; goto next_sign; }
        goto after_sign;
next_sign:
        ch = *++s;
        goto again_sign;
after_sign:
        if (base == -1) {
            if (ch != '0') base = 10;
            else {
                if (s[1] == 'x' || s[1] == 'X') base = 16;
                else base = 8;
            }
        }
        if (base == 16 && ch == '0') {
            if (s[1] == 'x' || s[1] == 'X') { s += 2; ch = *s; }
        }
        if (width == 0) width = 0x7fffffff;
        n = 0;
        if (width > 0) {
            do {
                digit = ch - '0';
                if (digit >= 10) {
                    k = digit - 0x31;
                    if (k < 6) digit -= 0x27;
                    else {
                        digit -= 0x11;
                        if (digit < 6) digit += 0xa;
                    }
                }
                if (digit >= (u32)base) break;
                ch = *++s;
                n++;
                val = val * base + digit;
            } while (n < width);
        }
        if (n == 0) break;
        if (flags & 0x8) val = -val;
        got = 1;
store_val:
        if (flags & 0x2000) goto next;
        count++;
        if (flags & 0x100) {
            ap++;
            *(u8 *)ap[-1] = (u8)val;
        } else if (flags & 0x40) {
            ap++;
            *(u16 *)ap[-1] = (u16)val;
        } else if (flags & 0x80) {
            ap++;
            *(s64 *)ap[-1] = val;
        } else {
            ap++;
            *(s32 *)ap[-1] = (s32)val;
        }
        goto next;

parse_str:
        f++;
        dst = 0;
        dst0 = dst;
        if (!(flags & 0x2000)) {
            ap++;
            dst = ap[-1];
            dst0 = dst;
        }
        if (ch == 's') {
            ch = *s;
            if (width == 0) width = 0x7fffffff;
            if (func_020125b8(ch) != 0) {
                do { ch = *++s; } while (func_020125b8(ch) != 0);
            }
            while (ch != 0 && func_020125b8(ch) == 0 && width > 0) {
                if (dst != 0) *dst++ = ch;
                ch = *++s;
                width--;
            }
            if (dst == dst0) goto next;
            *dst = 0;
            count++;
            got = 1;
            goto next;
        }
        if (width == 0) width = 1;
        ch = *s;
        while (ch != 0 && width > 0) {
            if (dst != 0) *dst++ = ch;
            ch = *++s;
            width--;
        }
        if (dst == dst0) goto next;
        count++;
        got = 1;
        if (width > 0) *dst = 0;
        goto next;

parse_set:
        {
            u32 previous;
            s32 range;
            dst = NULL;
            inv = 1;
            previous = 0;
            range = 0;
            func_02008e24(0, bits, 0x20);
            ch = *++f;
            if (ch == '^') { f++; inv = 0; }
            ch = *f;
            if (ch == ']') { bits[(u32)(u8)ch >> 5] |= 1U << ((u8)ch & 31); f++; }
            for (;;) {
                ch = *f;
                if (ch == 0 || ch == ']') {
                    if (range) {
                        bits[previous >> 5] |= 1U << (previous & 31);
                        bits[1] |= 0x2000;
                    }
                    if (*f == ']') f++;
                    break;
                }
                if (!range) {
                    if (previous != 0 && ch == '-') { range = 1; }
                    else {
                        bits[(u32)(u8)ch >> 5] |= 1U << ((u8)ch & 31);
                        previous = (u8)*f;
                    }
                } else {
                    u32 end = (u8)ch;
                    if (previous > end) {
                        bits[previous >> 5] |= 1U << (previous & 31);
                        bits[1] |= 0x2000;
                        bits[end >> 5] |= 1U << (end & 31);
                    } else {
                        func_020125e0(bits, previous, end + 1);
                    }
                    range = 0;
                    previous = 0;
                }
                f++;
            }
            got = 1;
            if (!(flags & 0x2000)) {
                ap++;
                dst = ap[-1];
                count++;
            }
            if (width == 0) width = 0x7fffffff;
            ch = *s;
            while (ch != 0 && width > 0) {
                u32 uc = (u8)ch;
                if (((bits[uc >> 5] >> (uc & 31)) & 1) != inv) break;
                if (dst) *dst++ = ch;
                ch = *++s;
                width--;
            }
            if (dst) *dst = 0;
        }
next:
        c = *f;
    }
finish:
    if (*s == 0) {
        if (got == 0) count = -1;
    }
    return count;
}

/* Emit a byte while capacity remains, always advancing the logical output position. */
void func_02012d64(u32 *output, u8 character) {
    if (output[0] != 0) {
        *(u8 *)output[1] = character;
        output[0]--;
    }
    output[1]++;
}

/* Fill padding within capacity and advance the logical cursor by the requested count. */
void func_02012d90(u32 *output, u8 paddingByte, s32 count) {
    u32 index, writeCount;
    if (count <= 0) {
        return;
    }
    writeCount = output[0];
    if (writeCount > (u32)count) {
        writeCount = (u32)count;
    }
    for (index = 0; index < writeCount; index++) {
        ((u8 *)output[1])[index] = paddingByte;
    }
    output[0] -= writeCount;
    output[1] += count;
}

/* Copy within capacity while advancing the formatter cursor by the full requested length. */
void func_02012de4(u32 *output, char *text, s32 length) {
    u32 index, copyLength;
    if (length <= 0) {
        return;
    }
    copyLength = output[0];
    if (copyLength > (u32)length) {
        copyLength = (u32)length;
    }
    for (index = 0; index < copyLength; index++) {
        ((u8 *)output[1])[index] = text[index];
    }
    output[0] -= copyLength;
    output[1] += length;
}

