/* 12 functions from 0x02017F74 to 0x02018C20 (main), found by ds-decomp. */
#include "common.h"
#include "integer_string_input.h"
extern const u16 data_0213eb14[];
extern const u8 data_0213ea94[];

extern s32 func_02018378(const char *, char **, s32);
typedef struct { const char *p; s32 n; } Input_02018378;
extern s32 func_02017f74(s32, s32, void *, void *, s32 *, s32 *, s32 *);
extern void func_02016c84(void);
extern s32 data_02160034;

#include "decimal_digits.h"
typedef DecimalDigits UnkNum_02018844;

#pragma opt_propagation off
extern u32 func_0201fd28(u32, u32);
#pragma opt_lifetimes off
/* Scan an unsigned magnitude with optional sign and radix prefix, reporting consumed input and overflow. */
s32 func_02017f74(s32 base,s32 width,void *reader,void *readerContext,s32 *charactersScanned,s32 *negative,s32 *overflow) {
    s32 state = INT_SCAN_SPACE;
    s32 leadingSpaces;
    s32 charactersRead;
    u32 magnitude;
    u32 multiplyLimit;
    s32 character;
    *overflow=0;
    leadingSpaces=0;
    *negative=0;
    charactersRead=0;
    magnitude=0;
    multiplyLimit=0;
    if(base<0 || base==1 || base>36 || width<1) state=INT_SCAN_FAILED;
    else {
        charactersRead++;
        character=((IntegerScanReader)reader)(readerContext,0,0);
    }
    if(base) multiplyLimit=0xffffffffU/(u32)base;
    while(charactersRead<=width && character!=-1 && !(state&INT_SCAN_STOP_MASK)) {
        switch(state) {
            case INT_SCAN_SPACE:
            if((u32)character>=128 ? 0 : data_0213eb14[character]&ASCII_CLASS_SPACE) {
                character=((IntegerScanReader)reader)(readerContext,0,0);
                leadingSpaces++;
                break;
            }
            if(character=='+') {
                charactersRead++;
                character=((IntegerScanReader)reader)(readerContext,0,0);
            }
            else if(character=='-') {
                charactersRead++;
                character=((IntegerScanReader)reader)(readerContext,0,0);
                *negative=1;
            }
            state=INT_SCAN_PREFIX;
            break;
            case INT_SCAN_PREFIX:
            if(base==0 || base==16) {
                if(character=='0') {
                    state=INT_SCAN_LEADING_ZERO;
                    charactersRead++;
                    character=((IntegerScanReader)reader)(readerContext,0,0);
                    break;
                }
            }
            state=INT_SCAN_FIRST_DIGIT;
            break;
            case INT_SCAN_LEADING_ZERO:
            if(character=='X' || character=='x') {
                base=16;
                state=INT_SCAN_FIRST_DIGIT;
                charactersRead++;
                character=((IntegerScanReader)reader)(readerContext,0,0);
                break;
            }
            if(base==0) base=8;
            state=INT_SCAN_DIGITS;
            break;
            case INT_SCAN_FIRST_DIGIT: case INT_SCAN_DIGITS:
            if(base==0) base=10;
            if(multiplyLimit==0) multiplyLimit=0xffffffffU/(u32)base;
            if((u32)character>=128 ? 0 : data_0213eb14[character]&ASCII_CLASS_DIGIT) {
                character-='0';
                if(character>=base) {
                    if(state==INT_SCAN_DIGITS) state=INT_SCAN_DONE;
                    else state=INT_SCAN_FAILED;
                    character+='0';
                    break;
                }
            }
            else {
                if(!((u32)character>=128 ? 0 : data_0213eb14[character]&ASCII_CLASS_ALPHA) || ((u32)character>=128?character:data_0213ea94[character])-55>=base) {
                    if(state==INT_SCAN_DIGITS) state=INT_SCAN_DONE;
                    else state=INT_SCAN_FAILED;
                    break;
                }
                if(character>=0 && character<128) character=data_0213ea94[character];
                character-=55;
            }
            state=INT_SCAN_DIGITS;
            if(magnitude>multiplyLimit) *overflow=1;
            magnitude*=base;
            if((u32)character>0xffffffffU-magnitude) *overflow=1;
            magnitude+=character;
            charactersRead++;
            character=((IntegerScanReader)reader)(readerContext,0,0);
            break;
        }
    }
    if(!(state&INT_SCAN_VALID_MASK)) {
        *charactersScanned=0;
        magnitude=0;
    }
    else *charactersScanned=charactersRead-1+leadingSpaces;
    ((IntegerScanReader)reader)(readerContext,character,1);
    return magnitude;
}
#pragma opt_lifetimes on
/* Parse a 32-bit unsigned magnitude with optional sign, setting the range error on overflow. */
s32 func_020182e4(const char *text, char **endPointer, s32 base) {
 s32 magnitude, charactersScanned, negative, overflow;
 IntegerStringInput input;
 input.cursor=text; input.endOfInput=0;
 magnitude=func_02017f74(base,0x7fffffff,(void *)func_02016c84,&input,&charactersScanned,&negative,&overflow);
 if(endPointer) *endPointer=(char *)text+charactersScanned;
 if(overflow) {
  s32 overflowResult = -1;
  data_02160034=INTEGER_RANGE_ERROR;
  return overflowResult;
 }
 return negative ? -magnitude : magnitude;
}
#pragma opt_propagation on
/* Parse a signed 32-bit integer and clamp overflow while setting the range error. */
s32 func_02018378(const char *text, char **endPointer, s32 base) {
    u32 magnitude;
    s32 charactersScanned, negative, overflow;
    IntegerStringInput input;
    input.cursor = text;
    input.endOfInput = 0;
    magnitude = func_02017f74(base, 0x7fffffff, (void *)func_02016c84, &input, &charactersScanned, &negative, &overflow);
    if (endPointer) *endPointer = (char *)text + charactersScanned;
    if (overflow || (!negative && magnitude > 0x7fffffff) || (negative && magnitude > 0x80000000)) {
        magnitude = negative ? (s32)0x80000000 : 0x7fffffff;
        data_02160034 = INTEGER_RANGE_ERROR;
        return magnitude;
    }
    return negative ? -magnitude : magnitude;
}

#pragma push
#pragma opt_propagation on
/* Scan an unsigned 64-bit magnitude with base detection, sign reporting and overflow checks. */
u64 func_0201843c(s32 base,s32 fieldWidth,void *readCharacter,void *readerContext,s32 *charactersScanned,s32 *isNegative,s32 *didOverflow) {
    s32 state = INT_SCAN_SPACE;
    s32 leadingSpaces;
    s32 charactersRead;
    u64 magnitude;
    u64 multiplyLimit;
    s32 character;
    *didOverflow=0;
    leadingSpaces=0;
    *isNegative=0;
    magnitude=0;
    charactersRead=0;
    multiplyLimit=0;
    if(base<0 || base==1 || base>36 || fieldWidth<1) state = INT_SCAN_FAILED;
    else {
        charactersRead++;
        character=((IntegerScanReader)readCharacter)(readerContext,0,0);
    }
    if(base) multiplyLimit=0xffffffffffffffffULL/base;
    while(charactersRead<=fieldWidth && character!=-1 && !(state&INT_SCAN_STOP_MASK)) {
        switch(state) {
            case INT_SCAN_SPACE:
            if((u32)character>=128 ? 0 : data_0213eb14[character]&ASCII_CLASS_SPACE) {
                character=((IntegerScanReader)readCharacter)(readerContext,0,0);
                leadingSpaces++;
                break;
            }
            if(character=='+') {
                charactersRead++;
                character=((IntegerScanReader)readCharacter)(readerContext,0,0);
            }
            else if(character=='-') {
                charactersRead++;
                character=((IntegerScanReader)readCharacter)(readerContext,0,0);
                *isNegative=1;
            }
            state = INT_SCAN_PREFIX;
            break;
            case INT_SCAN_PREFIX:
            if(base==0 || base==16) {
                if(character=='0') {
                    state = INT_SCAN_LEADING_ZERO;
                    charactersRead++;
                    character=((IntegerScanReader)readCharacter)(readerContext,0,0);
                    break;
                }
            }
            state = INT_SCAN_FIRST_DIGIT;
            break;
            case INT_SCAN_LEADING_ZERO:
            if(character=='X' || character=='x') {
                base=16;
                state = INT_SCAN_FIRST_DIGIT;
                charactersRead++;
                character=((IntegerScanReader)readCharacter)(readerContext,0,0);
                break;
            }
            if(base==0) base=8;
            state = INT_SCAN_DIGITS;
            break;
            case INT_SCAN_FIRST_DIGIT: case INT_SCAN_DIGITS:
            if(base==0) base=10;
            if(multiplyLimit==0) multiplyLimit=0xffffffffffffffffULL/base;
            if((u32)character>=128 ? 0 : data_0213eb14[character]&ASCII_CLASS_DIGIT) {
                character-='0';
                if(character>=base) {
                    if(state==INT_SCAN_DIGITS) state = INT_SCAN_DONE;
                    else state = INT_SCAN_FAILED;
                    character+='0';
                    break;
                }
            }
            else {
                if(!((u32)character>=128 ? 0 : data_0213eb14[character]&ASCII_CLASS_ALPHA) || ((u32)character>=128?character:data_0213ea94[character])-55>=base) {
                    if(state==INT_SCAN_DIGITS) state = INT_SCAN_DONE;
                    else state = INT_SCAN_FAILED;
                    break;
                }
                if(character>=0 && character<128) character=data_0213ea94[character];
                character-=55;
            }
            if(magnitude>multiplyLimit) *didOverflow=1;
            magnitude*=base;
            if((u64)character>0xffffffffffffffffULL-magnitude) *didOverflow=1;
            magnitude+=character;
            state = INT_SCAN_DIGITS;
            charactersRead++;
            character=((IntegerScanReader)readCharacter)(readerContext,0,0);
            break;
        }
    }
    if(!(state&INT_SCAN_VALID_MASK)) {
        *charactersScanned=0;
        magnitude=0;
    }
    else *charactersScanned=charactersRead-1+leadingSpaces;
    ((IntegerScanReader)readCharacter)(readerContext,character,1);
    return magnitude;
}
#pragma pop
void func_02018830(void *arg0) {
    func_02018378(arg0, 0, 0xa);
}

/* Choose round up or down, resolving exact halves toward an even retained digit. */
s32 func_02018844(u8 *decimal, s32 discardedIndex)
{
    u8 *trailingDigit;
    u8 *digits = decimal + DECIMAL_DIGITS_OFFSET;
    u8 firstDiscarded = digits[discardedIndex];
    if (firstDiscarded > DECIMAL_ROUND_HALF) {
        return DECIMAL_ROUND_UP;
    }
    if (firstDiscarded < DECIMAL_ROUND_HALF) {
        return DECIMAL_ROUND_DOWN;
    }
    trailingDigit = (digits + discardedIndex) + 1;
    while (trailingDigit < ((decimal + DECIMAL_DIGITS_OFFSET) + decimal[DECIMAL_DIGIT_COUNT_OFFSET])) {
        if ((*trailingDigit) != 0) {
            return DECIMAL_ROUND_UP;
        }
        trailingDigit++;
    }
    {
        s32 retainedIndex = discardedIndex - 1;
        u8 *retainedBase = decimal + retainedIndex;
        return (retainedBase[DECIMAL_DIGITS_OFFSET] & 1) ? (DECIMAL_ROUND_UP) : (DECIMAL_ROUND_DOWN);
    }
}

#pragma push
#pragma opt_dead_assignments off
void func_020188b0(UnkNum_02018844 *arg0, s32 arg1) {
    u8 *data = arg0->digits;
    u8 *p = data + arg1 - 1;
    do {
        if (*p < 9) {
            (*p)++;
            return;
        }
        if (p == data) {
            *p = 1;
            arg0->unk02++;
            return;
        }
        *p-- = 0;
    } while (1);
}
#pragma pop
void func_020188fc(void) {
}

/* Reduce decimal precision with round-to-nearest, resolving exact halves to even. */
void func_02018900(u8 *decimal, s32 retainedDigits) {
    s32 roundingDirection;
    if (retainedDigits <= 0 || retainedDigits >= decimal[DECIMAL_DIGIT_COUNT_OFFSET]) {
        return;
    }
    roundingDirection = func_02018844(decimal, retainedDigits);
    decimal[DECIMAL_DIGIT_COUNT_OFFSET] = retainedDigits;
    if (roundingDirection < 0) {
        return;
    }
    func_020188b0((void *)decimal, retainedDigits);
}

/* Convert an unsigned 64-bit integer to most-significant-first decimal digits. */
void func_02018940(DecimalDigits *decimal, unsigned long long value)
{
    u8 *firstDigit;
    u8 *lastDigit;
    decimal->unk00[0] = 0;
    decimal->unk04 = 0;
    while (value)
    {
        decimal->digits[decimal->unk04++] = value % 10;
        value /= 10;
    }
    firstDigit = decimal->digits;
    lastDigit = (firstDigit + decimal->unk04) - 1;
    while (firstDigit < lastDigit)
    {
        u8 firstValue = *firstDigit;
        u8 lastValue = *lastDigit;
        *firstDigit = lastValue;
        *lastDigit = firstValue;
        firstDigit++;
        lastDigit--;
    }
    decimal->unk02 = decimal->unk04 - 1;
}

#pragma push
#pragma optimization_level 4
void func_02018a04(UnkNum_02018844 *out, const UnkNum_02018844 *a, const UnkNum_02018844 *b) {
    u8 buf[64];
    u32 carry = 0;
    s32 k = a->unk04 + b->unk04 - 1;
    s32 n, i, j;
    const u8 *y, *x;
    u8 *p = buf + k + 1;
    const u8 *end = p;
    out->unk00[0] = 0;
    while (k > 0) {
        j = b->unk04 - 1;
        i = k - j - 1;
        if (i < 0) {
            i = 0;
            j = k - 1;
        }
        x = a->digits + i;
        y = b->digits + j;
        n = j + 1;
        if (n > a->unk04 - i) n = a->unk04 - i;
        while (n > 0) {
            carry += (u32)*x++ * *y--;
            n--;
        }
        *--p = carry % 10;
        carry /= 10;
        k--;
    }
    out->unk02 = a->unk02 + b->unk02;
    if (carry) {
        *--p = carry;
        out->unk02++;
    }
    i = 0;
    while (i < 32 && p < end) {
        out->digits[i++] = *p++;
    }
    out->unk04 = i;
    if (p >= end) return;
    if (*p < 5) return;
    if (*p == 5) {
        u8 *q = p + 1;
        while (q < end) {
            if (*q) goto round_up;
            q++;
        }
        if (!(p[-1] & 1)) return;
    }
round_up:
    func_020188b0(out, out->unk04);
}
#pragma pop
/* Copy up to 32 ASCII digits into an unpacked decimal and round using the remaining input. */
void func_02018b84(u8 *decimal, u8 *source, u16 exponent) {
    s32 digitCount = 0;
    u8 nextDigit;
    *(u16 *)(decimal + 2) = exponent;
    decimal[0] = 0;
    while (digitCount < 0x20 && *source != 0) {
        (decimal + 5)[digitCount] = *source++ - '0';
        digitCount++;
    }
    nextDigit = *source;
    decimal[4] = digitCount;
    if (nextDigit == 0) return;
    if (nextDigit < 5) return;
    if (nextDigit <= 5) {
        nextDigit = source[1];
        source++;
        while (nextDigit != 0) {
            if (nextDigit != '0') goto round_up;
            nextDigit = *++source;
        }
        if (((decimal + 5)[digitCount - 1] & 1) == 0) return;
    }
round_up:
    func_020188b0((void *)decimal, decimal[4]);
}

