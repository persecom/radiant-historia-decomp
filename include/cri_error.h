#ifndef CRI_ERROR_H
#define CRI_ERROR_H

/* CRI error dispatcher uses a 256-byte shared message and two callback words. */
enum CriErrorMessageLayout {
    CRI_ERROR_MESSAGE_BYTES = 0x100,
    CRI_ERROR_STRING_LIMIT = 0xff,
    CRI_ERROR_CALLBACK_FUNCTION = 0,
    CRI_ERROR_CALLBACK_CONTEXT = 1
};

#endif
