#ifndef SVM_CALLBACKS_H
#define SVM_CALLBACKS_H
/* SVM stores a callback, its argument, and its diagnostic name in each slot. */
enum SvmCallbackConstants {
    SVM_CALLBACK_FUNCTION = 0,
    SVM_CALLBACK_ARGUMENT = 1,
    SVM_CALLBACK_NAME = 2
};
/* Shared diagnostic output buffer and callback slots. */
enum SvmDiagnosticConstants {
    SVM_DIAGNOSTIC_BUFFER_SIZE = 0x100,
    SVM_DIAGNOSTIC_CALLBACK = 10,
    SVM_DIAGNOSTIC_ARGUMENT = 11
};
#endif
