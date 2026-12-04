/* 6 functions from 0x020F6458 to 0x020F6990 (main), found by ds-decomp. */
#include "common.h"
extern u8 *data_021626e8[2];

extern void *data_02160c74[2];
extern u8 *data_02160200;
extern u8 *data_021600ac;
extern u8 *data_021600a4;
extern char *func_0210cd50(void *);
extern s32 func_02018830(char *);
extern s32 func_02109754(u32);
extern void func_020f4174(void);
extern void func_0203fcc0(u32);
extern void func_020a994c(void *);
extern void func_0210d6f4(void *);
extern void func_0210d828(void);
extern void func_0210d648(s32, s32);
extern u8 data_0215204c[4];
extern s32 func_021093f0(void *);
extern void func_02012590(const char *, const char *, ...);

extern char data_02152048[];
extern void *func_0210cce4(s32);
extern void func_02005e80(char *, char *, void *);
/* Decode the current script token as an expression operator. */
s32 func_020f6458(void) {
    char operatorText[0x40] = { 0 };
    func_02005e80(operatorText, data_02152048, func_0210cce4(0));
    switch (operatorText[0]) {
        case '!':
            if (operatorText[1] == '=') {
                return SCRIPT_OPERATOR_NOT_EQUAL;
            }
            break;
        case '%':
            return SCRIPT_OPERATOR_REMAINDER;
        case '&':
            return SCRIPT_OPERATOR_AND;
        case '*':
            return SCRIPT_OPERATOR_MULTIPLY;
        case '+':
            return SCRIPT_OPERATOR_ADD;
        case '-':
            return SCRIPT_OPERATOR_SUBTRACT;
        case '/':
            return SCRIPT_OPERATOR_DIVIDE;
        case '<':
            return (operatorText[1] == '=') ? SCRIPT_OPERATOR_LESS_EQUAL : SCRIPT_OPERATOR_LESS;
        case '=':
            return (operatorText[1] == '=') ? SCRIPT_OPERATOR_EQUAL : SCRIPT_OPERATOR_ASSIGN;
        case '>':
            return (operatorText[1] == '=') ? SCRIPT_OPERATOR_GREATER_EQUAL : SCRIPT_OPERATOR_GREATER;
        case '^':
            return SCRIPT_OPERATOR_XOR;
        case '|':
            return SCRIPT_OPERATOR_OR;
        case '~':
            return SCRIPT_OPERATOR_COMPLEMENT;
    }
    return SCRIPT_OPERATOR_NONE;
}

void func_020f6614(s32 *p, u32 op, s32 v) {
s32 *ctx = *(s32 **)(data_021626e8[0] + 0x10);
switch(op) {
case 1: *p += v; break;
case 2: *p -= v; break;
case 3: *p *= v; break;
case 4: *p /= v; break;
case 5: *p %= v; break;
case 6: *p = v; break;
case 7: *p &= v; break;
case 8: *p |= v; break;
case 9: *p ^= v; break;
case 10: *p = ~v; break;
case 11: ctx[0x49] = *p == v; break;
case 12: ctx[0x49] = *p != v; break;
case 13: ctx[0x49] = *p > v; break;
case 14: ctx[0x49] = *p >= v; break;
case 15: ctx[0x49] = *p < v; break;
case 16: ctx[0x49] = *p <= v; break;
}
}

