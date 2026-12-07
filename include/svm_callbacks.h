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
/* Recursive SVM locking records the outer lock type for balanced unlock checks. */
enum SvmLockWord {
    SVM_INITIALIZATION_REFERENCES = 0,
    SVM_LOCK_TYPE = 1, SVM_TEST_AND_SET_CALLBACK = 2, SVM_LOCK_DEPTH = 3,
    SVM_UNLOCK_CALLBACK = 6, SVM_UNLOCK_ARGUMENT = 7,
    SVM_LOCK_CALLBACK = 12, SVM_LOCK_ARGUMENT = 13
};
/* Nested hardware interrupt masking saves IME on the outermost entry. */
/* Optional callback invoked when the SVM server worker first runs. */
enum SvmStartupCallbackWord {
    SVM_STARTUP_CALLBACK = 7,
    SVM_STARTUP_ARGUMENT = 8
};
enum SvmInterruptLockLayout {
    SVM_INTERRUPT_LOCK_DEPTH_WORD = 1,
    SVM_INTERRUPT_SAVED_IME_WORD = 2,
    SVM_INTERRUPT_IME_REGISTER = 0x04000208
};
#endif
/* Stream chunks are a byte address followed by a signed byte count. */
enum SvmChunkWord { SVM_CHUNK_ADDRESS = 0, SVM_CHUNK_BYTES = 1 };
