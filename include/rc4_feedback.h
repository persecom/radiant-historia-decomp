#ifndef RC4_FEEDBACK_H
#define RC4_FEEDBACK_H

/* RC4-like permutation with plaintext and ARM opcode feedback in both indices. */
typedef struct {
    u32 feedback;
    u32 indexI;
    u32 indexJ;
    u8 permutation[0x100];
} Rc4FeedbackState;

#endif
