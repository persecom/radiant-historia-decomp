/* 15 functions from 0x02177AA0 to 0x02178598 (ov000), found by ds-decomp. */
#include "common.h"

extern s32 func_ov000_021781fc(void *, void *, u32, u32);

#include "rc4_feedback.h"


extern s32 func_02005df8(void);
extern void func_0200f9b0(u32);
extern u32 func_ov000_02177ad0(void *, u32);
extern void func_02010c40(s32, u32, void *, u32, s32, s32, s32);
extern void func_0200fa20(u32);
extern void func_02005e50(u32);
#pragma push
#pragma opt_propagation off
#pragma opt_loop_invariants off

#pragma push
#pragma opt_propagation off
#pragma opt_loop_invariants off

#pragma pop

#pragma opt_propagation on

#pragma push
#pragma peephole off
void func_ov000_021780e0(Rc4FeedbackState *state, u8 *key, u32 keylen)
{
  u32 j;
  u32 new_var;
  s32 i;
  u32 k;
  u32 zero;
  u32 marker;
  u32 word;
  u32 cursor;
  u32 step;
  marker = 0xaa;
  k = 0;
  *((volatile u32 *) (&state->feedback)) = marker;
  state->indexI = k;
  word = 0x03020100;
  step = 0x04040404;
  j = k;
  state->indexJ = k;
  cursor = ((u32) state) + 0xc;
  i = ((u32) state) + 0x10c;
  do
  {
    *((u32 *) ((u32) cursor)) = (u32) word;
    cursor = ((u32) cursor) + 4;
    word = ((u32) step) + ((u32) word);
  }
  while (((u32) cursor) < ((u32) i));
  new_var = 255;
  i = new_var;
  zero = 0;
  do
  {
    u32 si;
    u32 ip;
    u32 x;
    u32 tmp;
    x = key[k];
    tmp = ((u32) state) + i;
    ip = tmp;
    si = *((u8 *) (ip + 0xc));
    x = (new_var = j + x);
    ++k;
    j = si + new_var;
    j = j & new_var;
    x = ((u32) state) + j;
    tmp = *((u8 *) (x + 0xc));
    k = (k >= keylen) ? (zero) : (k);
    *((u8 *) (x + 0xc)) = (u8) si;
    *((u8 *) (ip + 0xc)) = (u8) tmp;
  }
  while ((--i) >= 0);
}
#pragma pop
/* Advance the feedback-modified RC4 permutation and return the next key byte. */
u32 func_ov000_0217816c(Rc4FeedbackState *state) {
    u32 indexI = (state->indexI + 1 + state->feedback) & 0xff;
    u32 valueI = state->permutation[indexI];
    u32 indexJ = (valueI + state->indexJ + state->feedback) & 0xff;
    u32 valueJ = state->permutation[indexJ];
    state->indexI = indexI;
    state->indexJ = indexJ;
    state->permutation[indexJ] = valueI;
    state->permutation[indexI] = valueJ;
    return state->permutation[(valueI + valueJ) & 0xff];
}

/* Build a lookup table mapping each byte to its bitwise complement. */
s32 func_ov000_021781c4(u32 *tableWords) {
    u32 consecutiveBytes = 0x03020100;
    u32 *end = (u32 *)((u8 *)tableWords + CIPHER_BYTE_TABLE_SIZE);
    u32 complementMask = 0xffffffff;
    do {
        *tableWords++ = consecutiveBytes ^ complementMask;
        consecutiveBytes += 0x04040404;
    } while (tableWords < end);
    return 0;
}

s32 func_ov000_021774e4(u32);
s32 func_ov000_021781fc(void *cipherState, void *input, u32 outputAddress, u32 byteCount) {
    /* Decode ARM words while restoring transformed branches and updating cipher feedback. */
    u8 complementTable[CIPHER_BYTE_TABLE_SIZE];
    Rc4FeedbackState *state = cipherState;
    u8 *inputBytes = input, *outputBytes = (u8 *)outputAddress;
    unsigned long offset;
    u8 *outputWord;
    if (byteCount & 3) return -1;
    func_ov000_021781c4((u32 *)complementTable);
    for (offset = 0; offset < byteCount; offset += 4) {
        s32 branchKind;
        u8 *inputWord = inputBytes + offset;
        branchKind = func_ov000_021774e4(*(u32 *)inputWord);
        switch (branchKind) {
        case CIPHER_BRANCH_BLX:
        case CIPHER_BRANCH_BL: {
            u32 word;
            u32 displacement;
            u32 opcode;
            *(u32 *)(outputBytes + offset) = *(u32 *)inputWord;
            word = *(u32 *)(outputBytes + offset);
            displacement = word & 0xffffff;
            opcode = word & 0xff000000;
            displacement += CIPHER_BRANCH_DISPLACEMENT_BIAS;
            opcode ^= CIPHER_BRANCH_LINK_BIT;
            state->feedback += opcode >> 24;
            *(u32 *)(outputBytes + offset) = opcode | (displacement & 0xffffff);
            break;
        }
        case CIPHER_BRANCH_B:
            *(u32 *)inputWord ^= CIPHER_BRANCH_LINK_BIT;
        default:
            state->feedback = inputWord[0] ^ func_ov000_0217816c(state);
            outputWord = outputBytes + offset;
            outputWord[0] = state->feedback;
            state->feedback = inputWord[1] ^ func_ov000_0217816c(state);
            outputWord[1] = state->feedback;
            outputWord[2] = complementTable[inputWord[2]];
            outputWord[3] = inputWord[3];
            state->feedback = state->feedback * outputWord[2] - outputWord[3];
        }
    }
    return 0;
}

extern s32 func_ov000_021774e4(u32);

#pragma scheduling on
// Encode ARM words, preserving branch structure and feeding decoded bytes into the cipher.
s32 func_ov000_02178314(void *cipherState, void *input, u32 outputAddress, u32 byteCount) {
    u8 complementTable[CIPHER_BYTE_TABLE_SIZE];
    register u8 * inputWord;
    unsigned long offset;
    Rc4FeedbackState * state = (Rc4FeedbackState *)cipherState;
    register u8 * outputBytes = (u8 *)outputAddress;
    register u8 * inputBytes = (u8 *)input;
    if (byteCount & 3) return -1;
    func_ov000_021781c4((u32 *)complementTable);
    offset = 0;
    while (byteCount > offset) {
        u32 word = *(u32 *)(inputBytes + offset);
        s32 kind;
        inputWord = inputBytes + offset;
        kind = func_ov000_021774e4(word);
        switch (kind) {
        case CIPHER_BRANCH_BLX:
        case CIPHER_BRANCH_B:
            state->feedback += word >> 24;
            *(u32 *)(outputBytes + offset) = ((word & 0xff000000) ^ CIPHER_BRANCH_LINK_BIT) | (((word & 0xffffff) - CIPHER_BRANCH_DISPLACEMENT_BIAS) & 0xffffff);
            break;
        case CIPHER_BRANCH_BL: {
            u8 firstByte = inputWord[0];
            u8 secondByte;
            u32 secondKeyByte;
            u32 firstKeyByte;
            u8 *outputWord;
            firstKeyByte = func_ov000_0217816c(state);
            outputWord = outputBytes + offset;
            state->feedback = firstByte;
            outputWord[0] = firstByte ^ firstKeyByte;
            secondByte = inputWord[1];
            secondKeyByte = func_ov000_0217816c(state);
            state->feedback = secondByte;
            outputWord[1] = secondByte ^ secondKeyByte;
            state->feedback = state->feedback * inputWord[2] - inputWord[3];
            outputWord[2] = complementTable[inputWord[2]];
            outputWord[3] = inputWord[3];
            *(u32 *)inputWord ^= CIPHER_BRANCH_LINK_BIT;
            break;
        }
        default: {
            u8 firstByte = inputWord[0];
            u8 secondByte;
            u32 secondKeyByte;
            u32 firstKeyByte;
            u8 *outputWord;
            firstKeyByte = func_ov000_0217816c(state);
            outputWord = outputBytes + offset;
            state->feedback = firstByte;
            outputWord[0] = firstByte ^ firstKeyByte;
            secondByte = inputWord[1];
            secondKeyByte = func_ov000_0217816c(state);
            state->feedback = secondByte;
            outputWord[1] = secondByte ^ secondKeyByte;
            state->feedback = state->feedback * inputWord[2] - inputWord[3];
            outputWord[2] = complementTable[inputWord[2]];
            outputWord[3] = inputWord[3];
            break;
        }
        }
        offset += 4;
    }
    return 0;
}
s32 func_ov000_0217849c(u8 *key, u8 *input, u32 outputAddress, u32 byteCount) {
    /* Initialize the feedback cipher with a 128-bit key and decode a word-aligned ARM code buffer. */
    Rc4FeedbackState state;
    func_ov000_021780e0(&state, key, ARM_CODE_CIPHER_KEY_BYTES);
    return (func_ov000_021781fc(&state, input, outputAddress, byteCount) == -1) ? -1 : 0;
}

extern s32 func_ov000_02178314(void *, void *, u32, u32);
s32 func_ov000_021784f4(u8 *key, u8 *input, u32 outputAddress, u32 byteCount) {
    /* Initialize the feedback cipher with a 128-bit key and encode a word-aligned ARM code buffer. */
    Rc4FeedbackState state;
    func_ov000_021780e0(&state, key, ARM_CODE_CIPHER_KEY_BYTES);
    return (func_ov000_02178314(&state, input, outputAddress, byteCount) == -1) ? -1 : 0;
}

