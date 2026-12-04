/* 5 functions from 0x020139A4 to 0x02014994 (main), found by ds-decomp. */
#include "common.h"

void func_02014880(RuntimeDecimal *decimal, s32 retainedDigits) {
    /* Round ASCII decimal digits to the requested precision, breaking exact ties toward even. */
    s32 carry, one = 1;
    u8 *digits;
    u8 *roundPosition;
    u8 *lastDigit;
    u8 discardedDigit, roundedDigit;
    s16 exponent;

    if (retainedDigits < 0) {
    resetToZero:
        decimal->length = one;
        decimal->exponent = 0;
        decimal->digits[0] = '0';
        return;
    }
    if (retainedDigits >= decimal->length) {
        return;
    }
    digits = decimal->digits;
    roundPosition = digits + retainedDigits + 1;
    discardedDigit = *--roundPosition - '0';
    if (discardedDigit == 5) {
        lastDigit = digits + decimal->length;
        do {
            lastDigit--;
        } while (lastDigit > roundPosition && *lastDigit == '0');
        if (lastDigit == roundPosition) {
            carry = roundPosition[-1] & 1;
        } else {
            carry = one;
        }
    } else {
        carry = discardedDigit > 5 ? one : 0;
    }
    if (retainedDigits != 0) {
        do {
            roundedDigit = (*--roundPosition - '0') + carry;
            carry = roundedDigit > 9 ? one : 0;
            if (carry != 0 || roundedDigit == 0) {
                retainedDigits--;
            } else {
                *roundPosition = roundedDigit + '0';
                break;
            }
        } while (retainedDigits != 0);
    }
    if (carry != 0) {
        exponent = decimal->exponent + 1;
        decimal->length = one;
        decimal->digits[0] = '1';
        decimal->exponent = exponent;
        return;
    }
    if (retainedDigits == 0) {
        goto resetToZero;
    }
    decimal->length = retainedDigits;
}
