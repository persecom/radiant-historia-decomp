/* 13 functions from 0x02176A00 to 0x02177AA0 (ov000), found by ds-decomp. */
#include "common.h"

extern u8 func_ov000_02177f8c[];
extern u8 func_ov000_02177438[];
extern u8 func_ov000_02177fc8[];
extern u8 func_ov000_02177474[];
extern u8 func_ov000_0217801c[];
extern u8 func_ov000_02178058[];
extern void func_020082b8(void *buf);
extern void func_020082d4(void *buf);
extern u8 data_ov000_021785b0[];
/* Run the callback unless the combined DSProt check result is divisible by 241. */
u32 func_ov000_02176a00(u32 (*callback)(void *), void *callbackArg) {
    u32 encodedChecks[DSPROT_CHECK_CAPACITY];
    u32 *check;
    u32 checksum;

    encodedChecks[2] = 0;
    encodedChecks[0] = (u32)(func_ov000_02177f8c + DSPROT_CHECK_ADDRESS_PAGE) + DSPROT_CHECK_ADDRESS_TAIL;
    encodedChecks[1] = (u32)(func_ov000_02177438 + DSPROT_CHECK_ADDRESS_PAGE) + DSPROT_CHECK_ADDRESS_TAIL;

    checksum = DSPROT_CHECKSUM_SEED;
    check = encodedChecks;
    do {
        checksum += ((u32 (*)(void))(*check - DSPROT_CHECK_ADDRESS_BIAS))();
        check++;
    } while (*check != 0);

    if (checksum % DSPROT_CHECK_DIVISOR_A != 0) {
        checksum = callback(callbackArg);
    }
    return checksum;
}

u32 func_ov000_02176aa0(u32 (*callback)(void *), void *callbackArg) {
    /* Run the callback if the combined DSProt check sum is divisible by 251. */
    u32 encodedChecks[DSPROT_CHECK_CAPACITY];
    u32 *check;
    u32 checksum;

    encodedChecks[2] = 0;
    encodedChecks[0] = (u32)(func_ov000_02177fc8 + DSPROT_CHECK_ADDRESS_PAGE) + DSPROT_CHECK_ADDRESS_TAIL;
    encodedChecks[1] = (u32)(func_ov000_02177474 + DSPROT_CHECK_ADDRESS_PAGE) + DSPROT_CHECK_ADDRESS_TAIL;

    checksum = DSPROT_CHECKSUM_SEED;
    check = encodedChecks;
    do {
        checksum += ((u32 (*)(void))(*check - DSPROT_CHECK_ADDRESS_BIAS))();
        check++;
    } while (*check != 0);

    if (checksum % DSPROT_CHECK_DIVISOR_B == 0) {
        checksum = callback(callbackArg);
    }
    return checksum;
}

extern u8 func_ov000_021779c4[];
extern u8 func_ov000_021773c0[];
u32 func_ov000_02176b40(u32 (*callback)(void *), void *callbackArg) {
    /* Run the callback unless the encoded DSProt check sum is divisible by 241. */
    u32 encodedChecks[DSPROT_CHECK_CAPACITY];
    u32 *check;
    u32 checksum;
    encodedChecks[2] = 0;
    encodedChecks[0] = (u32)(func_ov000_021779c4 + DSPROT_CHECK_ADDRESS_PAGE) + DSPROT_CHECK_ADDRESS_TAIL;
    encodedChecks[1] = (u32)(func_ov000_021773c0 + DSPROT_CHECK_ADDRESS_PAGE) + DSPROT_CHECK_ADDRESS_TAIL;
    checksum = DSPROT_CHECKSUM_SEED;
    check = encodedChecks;
    do {
        checksum += ((u32 (*)(void))(*check - DSPROT_CHECK_ADDRESS_BIAS))();
        check++;
    } while (*check != 0);
    if (checksum % DSPROT_CHECK_DIVISOR_A != 0) {
        checksum = callback(callbackArg);
    }
    return checksum;
}

extern u8 func_ov000_02177a00[];
extern u8 func_ov000_021773fc[];
u32 func_ov000_02176be0(u32 (*callback)(void *), void *callbackArg) {
    /* Run the callback if the encoded DSProt check sum is divisible by 251. */
    u32 encodedChecks[DSPROT_CHECK_CAPACITY];
    u32 *check;
    u32 checksum;
    encodedChecks[2] = 0;
    encodedChecks[0] = (u32)(func_ov000_02177a00 + DSPROT_CHECK_ADDRESS_PAGE) + DSPROT_CHECK_ADDRESS_TAIL;
    encodedChecks[1] = (u32)(func_ov000_021773fc + DSPROT_CHECK_ADDRESS_PAGE) + DSPROT_CHECK_ADDRESS_TAIL;
    checksum = DSPROT_CHECKSUM_SEED;
    check = encodedChecks;
    do {
        checksum += ((u32 (*)(void))(*check - DSPROT_CHECK_ADDRESS_BIAS))();
        check++;
    } while (*check != 0);
    if (checksum % DSPROT_CHECK_DIVISOR_B == 0) {
        checksum = callback(callbackArg);
    }
    return checksum;
}

u32 func_ov000_02176c80(u32 (*callback)(void *), void *callbackArg) {
    /* Run the callback unless the encoded DSProt check sum is divisible by 241. */
    u32 encodedChecks[DSPROT_CHECK_CAPACITY];
    u32 *check;
    u32 checksum;

    encodedChecks[0] = (u32)(func_ov000_0217801c + DSPROT_CHECK_ADDRESS_PAGE) + DSPROT_CHECK_ADDRESS_TAIL;
    encodedChecks[1] = 0;

    checksum = DSPROT_CHECKSUM_SEED;
    check = encodedChecks;
    do {
        checksum += ((u32 (*)(void))(*check - DSPROT_CHECK_ADDRESS_BIAS))();
        check++;
    } while (*check != 0);

    if (checksum % DSPROT_CHECK_DIVISOR_A != 0) {
        checksum = callback(callbackArg);
    }
    return checksum;
}

u32 func_ov000_02176d10(u32 (*callback)(void *), void *callbackArg) {
    /* Run the callback if the encoded DSProt check sum is divisible by 251. */
    u32 encodedChecks[DSPROT_CHECK_CAPACITY];
    u32 *check;
    u32 checksum;

    encodedChecks[0] = (u32)(func_ov000_02178058 + DSPROT_CHECK_ADDRESS_PAGE) + DSPROT_CHECK_ADDRESS_TAIL;
    encodedChecks[1] = 0;

    checksum = DSPROT_CHECKSUM_SEED;
    check = encodedChecks;
    do {
        checksum += ((u32 (*)(void))(*check - DSPROT_CHECK_ADDRESS_BIAS))();
        check++;
    } while (*check != 0);

    if (checksum % DSPROT_CHECK_DIVISOR_B == 0) {
        checksum = callback(callbackArg);
    }
    return checksum;
}

void func_ov000_02176da0(void) {
}

u32 func_ov000_02176f50(void) {
    /* Verify the first four ARM instructions of the DSProt dispatch stub. */
    u8 *stubCode = (u8 *)((u32)(func_ov000_021779c4 + 0x1000) - 0x2000) + 0x1000;
    if (stubCode[0] != 0x0f) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[1] != 0xc0) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[2] != 0x8f) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[3] != 0xe1) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[4] != 0x0c) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[5] != 0xc0) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[6] != 0x1c) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[7] != 0xe0) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[8] != 0x00) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[9] != 0xc0) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[10] != 0xa0) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[11] != 0x03) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[12] != 0x1c) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[13] != 0xc0) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[14] != 0x8c) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[15] != 0x12) return DSPROT_SIGNATURE_MISMATCH;
    return DSPROT_SIGNATURE_MATCH;
}

u32 func_ov000_0217706c(void) {
    /* Check the DSProt dispatch signature, returning the inverted result tokens. */
    u8 *stubCode = (u8 *)((u32)(func_ov000_02177a00 + 0x1000) - 0x2000) + 0x1000;
    if (stubCode[0] != 0x0f) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[1] != 0xc0) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[2] != 0x8f) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[3] != 0xe1) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[4] != 0x0c) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[5] != 0xc0) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[6] != 0x1c) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[7] != 0xe0) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[8] != 0x00) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[9] != 0xc0) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[10] != 0xa0) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[11] != 0x03) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[12] != 0x1c) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[13] != 0xc0) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[14] != 0x8c) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[15] != 0x12) return DSPROT_SIGNATURE_MATCH;
    return DSPROT_SIGNATURE_MISMATCH;
}

u32 func_ov000_02177188(void) {
    /* Check the first four ARM instructions of the DSProt dispatch stub. */
    u8 *stubCode = (u8 *)((u32)(func_ov000_02177f8c + 0x1000) - 0x2000) + 0x1000;
    if (stubCode[0] != 0x0f) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[1] != 0xc0) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[2] != 0x8f) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[3] != 0xe1) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[4] != 0x0c) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[5] != 0xc0) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[6] != 0x1c) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[7] != 0xe0) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[8] != 0x00) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[9] != 0xc0) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[10] != 0xa0) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[11] != 0x03) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[12] != 0x1c) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[13] != 0xc0) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[14] != 0x8c) return DSPROT_SIGNATURE_MISMATCH;
    if (stubCode[15] != 0x12) return DSPROT_SIGNATURE_MISMATCH;
    return DSPROT_SIGNATURE_MATCH;
}

u32 func_ov000_021772a4(void) {
    /* Check the DSProt dispatch signature, returning the inverted result tokens. */
    u8 *stubCode = (u8 *)((u32)(func_ov000_02177fc8 + 0x1000) - 0x2000) + 0x1000;
    if (stubCode[0] != 0x0f) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[1] != 0xc0) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[2] != 0x8f) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[3] != 0xe1) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[4] != 0x0c) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[5] != 0xc0) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[6] != 0x1c) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[7] != 0xe0) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[8] != 0x00) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[9] != 0xc0) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[10] != 0xa0) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[11] != 0x03) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[12] != 0x1c) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[13] != 0xc0) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[14] != 0x8c) return DSPROT_SIGNATURE_MATCH;
    if (stubCode[15] != 0x12) return DSPROT_SIGNATURE_MATCH;
    return DSPROT_SIGNATURE_MISMATCH;
}

/* Classify an ARM immediate branch as BLX, BL, B, or a non-branch instruction. */
u32 func_ov000_021774e4(u32 instruction) {
    u32 opcode = (instruction >> CIPHER_ARM_OPCODE_SHIFT) & CIPHER_ARM_OPCODE_MASK;
    if ((opcode & CIPHER_ARM_BRANCH_MASK) == CIPHER_ARM_BRANCH_OPCODE) {
        if ((opcode & CIPHER_ARM_CONDITION_MASK) == CIPHER_ARM_UNCONDITIONAL) {
            return CIPHER_BRANCH_BLX;
        }
        if (opcode & CIPHER_ARM_LINK_OPCODE_BIT) {
            return CIPHER_BRANCH_BL;
        }
        return CIPHER_BRANCH_B;
    }
    return CIPHER_BRANCH_NONE;
}

extern u8 func_ov000_02178058[];
extern void func_020082b8(void *buf);
extern void func_020082d4(void *buf);
extern u8 data_ov000_021785b0[];
u32 func_ov000_02177864(void) {
    /* Encode the MAC/owner-profile check, accepting an all-zero MAC as well. */
    u8 profile[DSPROT_PROFILE_BUFFER_BYTES];
    u32 result;
    u8 *macByte;
    u8 *zeroCheckByte;
    const u8 *signatureByte;
    int byteIndex;
    int matchedBytes;

    func_020082b8(profile);
    signatureByte = data_ov000_021785b0;
    macByte = profile;
    matchedBytes = 0;
    do {
        if (*signatureByte != (*macByte ^ 0xff)) break;
        matchedBytes++;
        macByte++;
        signatureByte++;
    } while (matchedBytes < DSPROT_MAC_BYTES);

    func_020082d4(&profile[DSPROT_MAC_BYTES]);

    if (matchedBytes == DSPROT_MAC_BYTES && profile[DSPROT_PROFILE_BIRTH_MONTH] == 1 && profile[DSPROT_PROFILE_BIRTH_DAY] == 1 && *(u16 *)&profile[DSPROT_PROFILE_NICKNAME_LENGTH] == 0) {
        result = DSPROT_PROFILE_TOKEN_A;
    } else {
        byteIndex = 0;
        zeroCheckByte = profile;
        do {
            if (*zeroCheckByte != 0) {
                result = DSPROT_PROFILE_TOKEN_B;
                goto done;
            }
            byteIndex++;
            zeroCheckByte++;
        } while (byteIndex < DSPROT_MAC_BYTES);
        result = DSPROT_PROFILE_TOKEN_A;
    }
done:
    return DSPROT_PROFILE_TOKEN_SCALE * result;
}

u32 func_ov000_02177914(void) {
    /* Return an encoded check result for the MAC address and firmware user profile. */
    u8 deviceInfo[0x5c];
    u32 result;
    u8 *macByte;
    u8 *nonzeroByte;
    const u8 *invertedExpectedMac;
    int byteIndex;
    int matchedBytes;
    func_020082b8(deviceInfo);
    invertedExpectedMac = data_ov000_021785b0;
    macByte = deviceInfo;
    matchedBytes = 0;
    do {
        if (*invertedExpectedMac != (*macByte ^ 0xff)) break;
        matchedBytes++;
        macByte++;
        invertedExpectedMac++;
    } while (matchedBytes < 6);
    func_020082d4(&deviceInfo[6]);
    if (matchedBytes == 6 && deviceInfo[8] == 1 && deviceInfo[9] == 1 && *(u16 *)&deviceInfo[0x20] == 0) result = 0xf1;
    else {
        byteIndex = 0;
        nonzeroByte = deviceInfo;
        do {
            if (*nonzeroByte != 0) {
                result = 0xfb;
                goto done;
            }
            byteIndex++;
            nonzeroByte++;
        } while (byteIndex < 6);
        result = 0xf1;
    }
done:
    return 0xc1 * result;
}

u32 func_ov000_02177a3c(const u8 *data, u32 byteCount) {
    /* Compute the DSProt checksum, XORing the CRC-32 polynomial when each low bit is zero. */
    u32 checksum = ~0U;
    while (byteCount--) {
        checksum ^= *data++;
        if (checksum & 1) checksum >>= 1; else checksum = DSPROT_CHECKSUM_POLYNOMIAL ^ (checksum >> 1);
        if (checksum & 1) checksum >>= 1; else checksum = DSPROT_CHECKSUM_POLYNOMIAL ^ (checksum >> 1);
        if (checksum & 1) checksum >>= 1; else checksum = DSPROT_CHECKSUM_POLYNOMIAL ^ (checksum >> 1);
        if (checksum & 1) checksum >>= 1; else checksum = DSPROT_CHECKSUM_POLYNOMIAL ^ (checksum >> 1);
        if (checksum & 1) checksum >>= 1; else checksum = DSPROT_CHECKSUM_POLYNOMIAL ^ (checksum >> 1);
        if (checksum & 1) checksum >>= 1; else checksum = DSPROT_CHECKSUM_POLYNOMIAL ^ (checksum >> 1);
        if (checksum & 1) checksum >>= 1; else checksum = DSPROT_CHECKSUM_POLYNOMIAL ^ (checksum >> 1);
        if (checksum & 1) checksum >>= 1; else checksum = DSPROT_CHECKSUM_POLYNOMIAL ^ (checksum >> 1);
    }
    return ~checksum;
}

