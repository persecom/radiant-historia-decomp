#ifndef SVM_CALLBACKS_H
#define SVM_CALLBACKS_H
/* SVM stores a callback, its argument, and its diagnostic name in each slot. */
enum SvmCallbackConstants {
    SVM_SERVER_TYPES = 8,
    SVM_CALLBACKS_PER_TYPE = 6,
    SVM_CALLBACK_ENTRY_BYTES = 0xc,
    SVM_CALLBACK_TABLE_STRIDE = 0x48,
    SVM_CALLBACK_FUNCTION = 0,
    SVM_CALLBACK_ARGUMENT = 1,
    SVM_CALLBACK_NAME = 2
};
#endif
