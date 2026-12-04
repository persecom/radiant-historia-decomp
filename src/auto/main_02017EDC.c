/* 3 functions from 0x02016FC4 to 0x02017F74 (main), found by ds-decomp. */
#include "common.h"

extern f64 func_02016fc4(s32, void *, void *, s32 *, s32 *);
extern void func_02016c84(void);
extern void func_0201e014(f64);
extern s32 data_02160034;
#pragma push
#pragma opt_propagation off
#pragma opt_strength_reduction off

#pragma pop

/* Convert a string to double, returning the consumed end pointer and reporting range errors. */
f64 func_02017edc(const char *string, char **endPointer) {
    f64 value;
    s32 charactersScanned;
    s32 rangeError;
    RuntimeStringInput input;

    input.cursor = string;
    input.endOfInput = 0;
    value = func_02016fc4(RUNTIME_SCAN_MAX_CHARS, (void *)func_02016c84, &input, &charactersScanned, &rangeError);
    if (endPointer != NULL) {
        *endPointer = (char *)string + charactersScanned;
    }
    func_0201e014(value);
    if (rangeError) {
        data_02160034 = RUNTIME_RANGE_ERROR;
    }
    return value;
}

extern f64 func_02017edc(const char *, char **);
f64 func_02017f64(const char *str) {
    return func_02017edc(str, NULL);
}
