#ifndef SBC_BILLBOARD_H
#define SBC_BILLBOARD_H

/* SBC matrix-stack options and render-state flags used by billboard commands. */
enum SbcBillboardOptions {
    SBC_BILLBOARD_STORE = 0x20,
    SBC_BILLBOARD_RESTORE = 0x40,
    SBC_BILLBOARD_STORE_RESTORE = 0x60
};
enum SbcBillboardFlags {
    SBC_CALLBACK_SKIP = 0x40,
    SBC_SUPPRESS_GEOMETRY = 0x100,
    SBC_SKIP_BILLBOARD = 0x200
};
/* Callback timing values stored beside each SBC callback. */
enum SbcCallbackTiming {
    SBC_CALLBACK_BEFORE = 1,
    SBC_CALLBACK_AFTER = 3
};

enum SbcMatrixCommand {
    SBC_MTX_STORE = 0x13,
    SBC_MTX_RESTORE = 0x14
};

#endif
