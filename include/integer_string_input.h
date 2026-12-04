#ifndef INTEGER_STRING_INPUT_H
#define INTEGER_STRING_INPUT_H
/* String reader state passed to the integer scanner callback. */
typedef struct IntegerStringInput {
    const char *cursor;
    s32 endOfInput;
} IntegerStringInput;
enum IntegerConversionConstants {
    INTEGER_RANGE_ERROR = 0x22
};
#endif
