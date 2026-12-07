/* 7 functions from 0x02018C20 to 0x02019C20 (main), found by ds-decomp. */
#include "common.h"
typedef struct {u8 sign,pad;s16 exponent;u8 length;u8 digits[32];} Decimal19160;

extern void func_02019400();
extern void func_02018900(u8 *, s32);
extern u8 data_02145ecc[];
extern u8 data_02145efc[];
extern u8 data_02145f24[];
extern u8 data_02145f3c[];
extern u8 data_02145f4c[];
extern u8 data_02145f54[];
extern u8 data_02145f5c[];
extern u8 data_02145f64[];
extern u8 data_02145f6c[];
extern u8 data_02145f70[];
extern u8 data_02145f74[];
extern u8 data_02145f78[];
extern u8 data_02145f7c[];
extern u8 data_02145f80[];
extern u8 data_02145f84[];
extern u8 data_02145f88[];
extern u8 data_02145f8c[];
extern u8 data_02145f90[];
extern u8 data_02145f94[];
extern u8 data_02145f98[];
extern u8 data_02145f9c[];
void func_02018b84(void *, void *, s32);
void func_02018a04(void *, void *, void *);
extern f32 gFloatInf;
extern u8 gDecMaxDoubleDigits[];
extern double gPow10Table[];
extern double dbl_copysign(double, double);
extern double func_0201e6c0(double, double);

s32 func_02018fa0(u8 *left, u8 *right)
{
    /* Test decimal magnitudes for equality, ignoring trailing zero digits and sign. */
    RuntimeDecimal *leftDecimal = (RuntimeDecimal *)left;
    RuntimeDecimal *rightDecimal = (RuntimeDecimal *)right;
    s32 digitIndex;
    s32 commonLength;
    RuntimeDecimal *longerDecimal;

    if (leftDecimal->digits[0] == 0) {
        return rightDecimal->digits[0] == 0;
    }
    if (rightDecimal->digits[0] == 0) {
        s32 equal = 1;
        if (leftDecimal->digits[0] != 0) {
            equal = 0;
        }
        return equal;
    }
    if (leftDecimal->exponent == rightDecimal->exponent) {
        commonLength = leftDecimal->length;
        if (commonLength > rightDecimal->length) {
            commonLength = rightDecimal->length;
        }
        for (digitIndex = 0; digitIndex < commonLength; digitIndex++) {
            if (leftDecimal->digits[digitIndex] != rightDecimal->digits[digitIndex]) {
                return 0;
            }
        }
        longerDecimal = leftDecimal;
        if (commonLength == leftDecimal->length) {
            longerDecimal = rightDecimal;
        }
        for (; digitIndex < ((volatile RuntimeDecimal *)longerDecimal)->length; digitIndex++) {
            if (longerDecimal->digits[digitIndex] != 0) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}

s32 func_02019080(const u8 *left, const u8 *right) {
    /* Compare unsigned decimal magnitudes, treating missing trailing digits as zero. */
    s32 digitIndex;
    s32 commonLength;
    if (((const RuntimeDecimal *)left)->digits[0] == 0) {
        return ((const RuntimeDecimal *)right)->digits[0] != 0;
    }
    if (((const RuntimeDecimal *)right)->digits[0] == 0) {
        return 0;
    }
    if (((const RuntimeDecimal *)left)->exponent == ((const RuntimeDecimal *)right)->exponent) {
        commonLength = ((const RuntimeDecimal *)left)->length;
        if (commonLength > ((const RuntimeDecimal *)right)->length) {
            commonLength = ((const RuntimeDecimal *)right)->length;
        }
        for (digitIndex = 0; digitIndex < commonLength; digitIndex++) {
            if (((const RuntimeDecimal *)left)->digits[digitIndex] < ((const RuntimeDecimal *)right)->digits[digitIndex]) {
                return 1;
            }
            if (((const RuntimeDecimal *)right)->digits[digitIndex] < ((const RuntimeDecimal *)left)->digits[digitIndex]) {
                return 0;
            }
        }
        if (commonLength == ((const RuntimeDecimal *)left)->length) {
            for (; digitIndex < ((const RuntimeDecimal *)right)->length; digitIndex++) {
                if (((const RuntimeDecimal *)right)->digits[digitIndex] != 0) {
                    return 1;
                }
            }
        }
        return 0;
    }
    return ((const RuntimeDecimal *)left)->exponent < ((const RuntimeDecimal *)right)->exponent;
}

#pragma push
#pragma optimization_level 4
void func_02019160(Decimal19160 *z, const Decimal19160 *x, const Decimal19160 *y) {
    int zlen, dexp;
    unsigned char *ib, *i, *ie;
    unsigned char const *jb, *j, *jn;

    *z = *x;

    if (y->digits[0] == 0) {
        return;
    }

    zlen = z->length;
    if (zlen < y->length) {
        zlen = y->length;
    }

    dexp = z->exponent - y->exponent;
    zlen += dexp;

    if (zlen > 32) {
        zlen = 32;
    }

    while (z->length < zlen) {
        z->digits[z->length++] = 0;
    }

    ib = z->digits;
    i = ib + zlen;

    if (y->length + dexp < zlen) {
        i = ib + (y->length + dexp);
    }

    jb = y->digits;
    j = jb + (i - ib - dexp);
    jn = j;

    while (i > ib && j > jb) {
        i--;
        j--;
        if (*i < *j) {
            unsigned char *k = i - 1;
            while (*k == 0) {
                k--;
            }
            while (k != i) {
                --*k;
                *++k += 10;
            }
        }
        *i -= *j;
    }

    if (jn - jb < y->length) {
        int round_down = 0;

        if (*jn < 5) {
            round_down = 1;
        } else if (*jn == 5) {
            unsigned char const *je = y->digits + y->length;

            for (j = jn + 1; j < je; j++) {
                if (*j != 0) {
                    goto done;
                }
            }
            i = ib + (jn - jb) + dexp - 1;
            if (*i & 1) {
                round_down = 1;
            }
        }
        if (round_down) {
            if (*i < 1) {
                unsigned char *k = i - 1;
                while (*k == 0) {
                    k--;
                }
                while (k != i) {
                    --*k;
                    *++k += 10;
                }
            }
            *i -= 1;
        }
    }

done:
    for (i = ib; *i == 0; ++i) {
    }

    if (i > ib) {
        unsigned char dl = (unsigned char)(i - ib);
        z->exponent -= dl;
        ie = ib + z->length;
        for (; i < ie; ++i, ++ib) {
            *ib = *i;
        }
        z->length -= dl;
    }

    ib = z->digits;
    for (i = ib + z->length; i > ib;) {
        i--;
        if (*i != 0) {
            break;
        }
    }
    z->length = (unsigned char)(i - ib + 1);
}
#pragma pop
extern s32 func_020136d0(double);
extern s32 func_020136ec(double);
extern double func_0201e1f8(double, s32 *);
extern s32 func_0201363c(u64);
extern void func_02018c20(void *, s32);
extern double func_0201e2b8(double, s32);
extern void func_02018940(void *, u64);
extern void func_02018a04(void *, void *, void *);
/* Convert a double to unpacked decimal digits, preserving signed zero and special values. */
void func_02019400(void *result, double value) {
    u8 *decimal = (u8 *)result;
    u8 negative;
    s32 binaryExponent;
    s32 significantBits;
    u64 significand;
    double fractionBits;
    u8 integerDecimal[sizeof(RuntimeDecimal)];
    u8 powerDecimal[sizeof(RuntimeDecimal)];

    negative = func_020136d0(value) ? 1 : 0;
    if (0.0 == value) {
        decimal[0] = negative;
        *(s16 *)(decimal + 2) = 0;
        decimal[4] = 1;
        decimal[5] = 0;
        return;
    }
    if (func_020136ec(value) <= DBL_CLASS_INFINITY) {
        decimal[0] = negative;
        *(s16 *)(decimal + 2) = 0;
        decimal[4] = 1;
        decimal[5] = (func_020136ec(value) == 1) ? 'N' : 'I';
        return;
    }
    if (negative != 0) {
        value = 0.0 - value;
    }
    value = func_0201e1f8(value, &binaryExponent);
    fractionBits = value;
    significand = (*(u64 *)&fractionBits) | 0x0010000000000000ULL;
    significantBits = 53 - func_0201363c((significand & -significand) - 1);
    func_02018c20(powerDecimal, binaryExponent - significantBits);
    func_02018940(integerDecimal, (u64)func_0201e2b8(value, significantBits));
    func_02018a04(decimal, integerDecimal, powerDecimal);
    decimal[0] = negative;
}

/* Convert a double to rounded, zero-padded ASCII decimal digits at the requested precision. */
void func_02019580(u8 *format, double value, u8 *result)
{
    RuntimeDecimal *decimal = (RuntimeDecimal *)result;
    s32 precision = *(s16 *)(format + 2);
    s32 digitIndex;
    s32 asciiIndex;
    s32 digitCount;
    s16 exponent;

    func_02019400(result, value);
    if (decimal->digits[0] > 9) {
        return;
    }
    if (precision > 0x20) {
        precision = 0x20;
    }
    func_02018900(result, precision);
    for (digitIndex = decimal->length; digitIndex < precision; digitIndex = decimal->length) {
        decimal->length++;
        decimal->digits[digitIndex] = 0;
    }
    exponent = decimal->exponent;
    digitCount = result[4];
    exponent -= (s16)(digitIndex - 1);
    decimal->exponent = exponent;
    asciiIndex = 0;
    if (digitCount <= 0) {
        return;
    }
    do {
        decimal->digits[asciiIndex++] += 0x30;
    } while (asciiIndex < decimal->length);
}

/* Convert a Decimal19160 (sign/exponent/digits) to the nearest IEEE double. */
double decimal_to_double(const Decimal19160 *dec) {
    Decimal19160 d;
    Decimal19160 max_dec;
    Decimal19160 d_val;
    Decimal19160 d_val2;
    Decimal19160 diff1;
    Decimal19160 diff2;
    double nan_val;
    double val;
    double val2;
    u8 *p;
    u8 *end;
    s32 exp;
    u64 *pval2;
    s32 up;

    if (dec->length == 0) {
        return dbl_copysign(0.0, dec->sign == 0 ? 1.0 : -1.0);
    }

    switch (dec->digits[0]) {
    case '0':
        return dbl_copysign(0.0, dec->sign == 0 ? 1.0 : -1.0);
    case 'I':
        return dbl_copysign((double)gFloatInf, dec->sign == 0 ? 1.0 : -1.0);
    case 'N': {
        u64 *pnan = (u64 *)&nan_val;
        *pnan = 0x7ff0000000000000ULL;
        if (dec->sign) {
            *pnan |= 0x8000000000000000ULL;
        }
        *pnan |= 0x0008000000000000ULL;
        return nan_val;
    }
    }

    d = *dec;
    p = d.digits;
    end = p + d.length;
    while (p < end) {
        *p -= '0';
        p++;
    }

    d.exponent += (s16)(d.length - 1);
    exp = d.exponent;

    func_02018b84(&max_dec, gDecMaxDoubleDigits, 0x134);
    if (func_02019080((const u8 *)&max_dec, (const u8 *)&d)) {
        return dbl_copysign((double)gFloatInf, dec->sign == 0 ? 1.0 : -1.0);
    }

    p = d.digits;
    val = (double)*p++;
    while (p < end) {
        s32 i;
        double tmp;
        double next;
        s32 n = (end - p) % 8;
        u32 chunk = 0;
        if (n == 0) {
            n = 8;
        }
        for (i = 0; i < n; i++) {
            chunk = chunk * 10 + *p++;
        }
        tmp = val * gPow10Table[n - 1];
        next = tmp + (double)chunk;
        if (chunk != 0 && tmp == next) {
            break;
        }
        val = next;
        exp -= n;
    }

    if (exp < 0) {
        val /= func_0201e6c0(5.0, (double)(-exp));
    } else {
        val *= func_0201e6c0(5.0, (double)exp);
    }
    val = func_0201e2b8(val, exp);
    if (func_020136ec(val) == 2) {
        *(u64 *)&val = 0x7fefffffffffffffULL;
    }

    pval2 = (u64 *)&val2;
    up = 0;
    func_02019400(&d_val, val);
    if (!func_02018fa0((u8 *)&d_val, (u8 *)&d)) {
        if (func_02019080((const u8 *)&d_val, (const u8 *)&d)) {
            up = 1;
        }
        val2 = val;
        while (1) {
            if (up) {
                (*pval2)++;
                if (func_020136ec(val2) == 2) {
                    goto done;
                }
            } else {
                (*pval2)--;
            }
            func_02019400(&d_val2, val2);
            if (up && !func_02019080((const u8 *)&d_val2, (const u8 *)&d)) {
                break;
            }
            if (!up && !func_02019080((const u8 *)&d, (const u8 *)&d_val2)) {
                double t;
                diff1 = d_val;
                d_val = d_val2;
                d_val2 = diff1;
                t = val;
                val = val2;
                val2 = t;
                break;
            }
            d_val = d_val2;
            val = val2;
        }
        func_02019160(&diff1, &d, &d_val);
        func_02019160(&diff2, &d_val2, &d);
        if (func_02018fa0((u8 *)&diff1, (u8 *)&diff2)) {
            if ((*(u64 *)&val) & 1) {
                val = val2;
            }
        } else if (!func_02019080((const u8 *)&diff1, (const u8 *)&diff2)) {
            val = val2;
        }
    }

done:
    if (d.sign) {
        val = 0.0 - val;
    }
    return val;
}

