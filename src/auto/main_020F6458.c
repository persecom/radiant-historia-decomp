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

/* Apply an expression operator; comparisons store their result in the script accumulator. */
void func_020f6614(s32 *destination, u32 operator, s32 operand) {
s32 *script_variables = *(s32 **)(data_021626e8[0] + 0x10);
switch(operator) {
case SCRIPT_OPERATOR_ADD: *destination += operand; break;
case SCRIPT_OPERATOR_SUBTRACT: *destination -= operand; break;
case SCRIPT_OPERATOR_MULTIPLY: *destination *= operand; break;
case SCRIPT_OPERATOR_DIVIDE: *destination /= operand; break;
case SCRIPT_OPERATOR_REMAINDER: *destination %= operand; break;
case SCRIPT_OPERATOR_ASSIGN: *destination = operand; break;
case SCRIPT_OPERATOR_AND: *destination &= operand; break;
case SCRIPT_OPERATOR_OR: *destination |= operand; break;
case SCRIPT_OPERATOR_XOR: *destination ^= operand; break;
case SCRIPT_OPERATOR_COMPLEMENT: *destination = ~operand; break;
case SCRIPT_OPERATOR_EQUAL: script_variables[SCRIPT_OPERAND_ACCUMULATOR / sizeof(s32)] = *destination == operand; break;
case SCRIPT_OPERATOR_NOT_EQUAL: script_variables[SCRIPT_OPERAND_ACCUMULATOR / sizeof(s32)] = *destination != operand; break;
case SCRIPT_OPERATOR_GREATER: script_variables[SCRIPT_OPERAND_ACCUMULATOR / sizeof(s32)] = *destination > operand; break;
case SCRIPT_OPERATOR_GREATER_EQUAL: script_variables[SCRIPT_OPERAND_ACCUMULATOR / sizeof(s32)] = *destination >= operand; break;
case SCRIPT_OPERATOR_LESS: script_variables[SCRIPT_OPERAND_ACCUMULATOR / sizeof(s32)] = *destination < operand; break;
case SCRIPT_OPERATOR_LESS_EQUAL: script_variables[SCRIPT_OPERAND_ACCUMULATOR / sizeof(s32)] = *destination <= operand; break;
}
}

