#ifndef SVM_CALLBACKS_H
#define SVM_CALLBACKS_H
#include "common.h"

typedef struct SvmCallbackEntry {
    s32 function;
    s32 argument;
    s32 name;
} SvmCallbackEntry;

/* SVM stores a callback, its argument, and its diagnostic name in each slot. */
enum SvmCallbackConstants {
    SVM_CALLBACK_FUNCTION = 0,
    SVM_CALLBACK_ARGUMENT = 1,
    SVM_CALLBACK_NAME = 2
};
#endif
