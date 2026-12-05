/* 6 functions from 0x020F6458 to 0x020F6990 (main), found by ds-decomp. */
#include "common.h"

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

s32 func_020f685c(u8 *reader, s32 defaultValue) {
    /* Read and advance a CSV integer field, retaining the default if it is missing or invalid. */
    const char *field = (const char *)((CsvReader *)reader)->cur;
    if (!func_021093f0(reader)) {
        return defaultValue;
    }
    if (*field == '\0') {
        return defaultValue;
    }
    func_02012590(field, (const char *)data_0215204c, &defaultValue);
    return defaultValue;
}

/* Read and advance a CSV string field, using the default for a missing or empty field. */
const char *func_020f68bc(u8 *reader, const char *defaultValue) {
    const char *field = (const char *)((CsvReader *)reader)->cur;
    if (!func_021093f0(reader)) {
        return defaultValue;
    }
    if (*field == '\0') {
        field = defaultValue;
    }
    return field;
}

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
s32 func_020f68ec(void) {
    /* Resolve a decimal operand, an indexed 'a' argument, or the current 'p'/'t' value. */
    void **scriptContext = data_02160c74;
    u8 *arguments = (u8 *)scriptContext[0];
    char *operand;
    s32 value = 0;
    s8 prefix;
    operand = func_0210cd50(scriptContext);
    prefix = *operand;
    if (prefix >= '0' && prefix <= '9') {
        return func_02018830(operand);
    }
    switch (prefix) {
    case 'a':
        value = *(s32 *)(arguments + func_02018830(operand + 1) * 4 + 4);
        break;
    case 'p':
        value = *(u8 *)(data_02160200 + 0x16c);
        break;
    case 't':
        if (data_021600ac != NULL) {
            value = *(u16 *)(data_021600ac + 0x396);
        }
        break;
    default:
        return 0;
    }
    return value;
}

