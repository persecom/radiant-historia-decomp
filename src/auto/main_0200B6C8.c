/* 20 functions from 0x0200A980 to 0x0200B8FC (main), found by ds-decomp. */
#include "common.h"
typedef struct CmdPair_0200a980 { u32 a,b; } CmdPair_0200a980;
typedef struct CmdTriple_0200a980 { u32 a,b,c; } CmdTriple_0200a980;
extern s32 func_0200a85c(s32);
extern s32 func_0200a928(void *, s32);

void func_0200b888(u32 *arg0);
u8 *func_0200b6b8(u8 *arg0);
extern s32 func_0200a980(void *, s32);
extern u32 func_02008128(void);
extern void func_02006560(void *);
extern void func_0200813c(u32);
extern void func_0200a884();
extern s32 func_0200ad00(void *, s32);
extern void func_0200aeac();
extern void func_02008f74(void *, s32, s32);
extern s32 func_020124a8(s32, u8 *, s8 *);
extern u8 *data_0215ed68;
extern char data_02145c00[];
s32 func_0200b810(const char *str, s32 pos);
s32 func_0200b844(char *str);
extern s8 data_0215ed78[0x100];
extern s32 func_02012348(const char *);
s32 func_0200b77c(const char *str, s32 pos);

#pragma opt_propagation off

#pragma opt_propagation reset

extern s8 data_0215ee78[0x104];
extern u8 *func_0200b2ac(const char *, u32 *, u8 *);
extern void func_02012244(void *, void *, s32);
extern s32 func_0200afb4(void *, s32, s32);

s32 func_0200b24c(char *dst, s32 dst_len, const char *src, s32 src_len, s32 *truncated);
u8 *func_0200b0ec(u8 *arg0, s8 *arg1);

#pragma optimization_level 4

/* Set an archive's user procedure and command mask, then notify it of activation. */
s32 func_0200b6c8(u32 *archive, u32 userProcedure, u32 commandMask) {
    u32 activationRequest[18];
    archive[8] = userProcedure;
    archive[9] = commandMask;
    func_0200b888(activationRequest);
    activationRequest[2] = (u32)archive;
    func_0200a980(activationRequest, 0x11);
    archive[5] |= 2;
    return 1;
}

/* Finish the archive's active request, waking a synchronous waiter or starting the next request. */
void func_0200b710(u32 *archive, u32 result) {
    u32 *request = (u32 *)archive[FS_ARCHIVE_QUEUE_OFFSET / sizeof(u32)];
    if (request[FS_FILE_FLAGS_OFFSET / sizeof(u32)] & FS_FILE_SYNC) {
        u32 savedInterrupts = func_02008128();
        request[FS_FILE_FLAGS_OFFSET / sizeof(u32)] |= 8;
        request[FS_FILE_RESULT_OFFSET / sizeof(u32)] = result;
        func_02006560(&request[FS_FILE_WAIT_QUEUE_OFFSET / sizeof(u32)]);
        func_0200813c(savedInterrupts);
    } else {
        func_0200a884(request);
        void *nextRequest = (void *)func_0200ad00(archive, 1);
        if (nextRequest != 0) {
            func_0200aeac(nextRequest);
        }
    }
}

/* Return the previous Shift-JIS character's byte offset in a path. */
s32 func_0200b77c(const char *path, s32 position) {
    s32 leadRunStart = position - 1;
    while (leadRunStart > 0 && ((u32)(((u8)path[leadRunStart - 1] ^ SJIS_LEAD_RANGE_XOR) - SJIS_FOLDED_LEAD_FIRST) < SJIS_FOLDED_LEAD_COUNT)) {
        leadRunStart--;
    }
    return (position - 1) - (((position - 1) - leadRunStart) & 1);
}

s32 func_0200b7bc(const char *path, s32 position) {
    /* Find the next path separator or terminator, skipping Shift-JIS trail bytes. */
    s32 character;
    while ((character = path[position]) != '\0' && (u8)character != '/' && (u8)character != '\\') {
        s32 trailByteCount = ((u32)(((u8)character ^ 0x20) - 0xa1) < 0x3c) ? 1 : 0;
        position += 1;
        position += trailByteCount;
    }
    return position;
}

/* Find the preceding path separator, respecting Shift-JIS character boundaries, or return -1. */
s32 func_0200b810(const char *path, s32 position) {
    for (;;) {
        position = func_0200b77c(path, position);
        if (position < 0 || (u8)path[position] == '/' || (u8)path[position] == '\\') {
            break;
        }
    }
    return position;
}

/* Remove one trailing path separator without mistaking a Shift-JIS trail byte for one. */
s32 func_0200b844(char *path) {
    s32 length = func_02012348(path);
    s32 lastCharacter = func_0200b77c(path, length);
    if (lastCharacter >= 0 && ((u8)path[lastCharacter] == '/' || (u8)path[lastCharacter] == '\\')) {
        path[lastCharacter] = '\0';
        length = lastCharacter;
    }
    return length;
}

void func_0200b888(u32 *file) {
    /* Initialize file links, archive, command state, result, and waiter queue. */
    file[FS_FILE_ARCHIVE_OFFSET / sizeof(u32)] = 0;
    file[1] = 0;
    file[0] = 0;
    file[7] = 0;
    file[FS_FILE_WAIT_QUEUE_OFFSET / sizeof(u32)] = 0;
    file[FS_FILE_FLAGS_OFFSET / sizeof(u32)] = 0;
    file[FS_FILE_FLAGS_OFFSET / sizeof(u32)] |= FS_FILE_INITIAL_COMMAND;
    file[FS_FILE_ARGUMENTS_OFFSET / sizeof(u32)] = 0;
    file[FS_FILE_RESULT_OFFSET / sizeof(u32)] = 0;
}

/* Request cancellation of a busy file command with interrupts disabled. */
void func_0200b8b4(u32 *file) {
    u32 savedInterrupts = func_02008128();
    u32 isBusy = (file[FS_FILE_FLAGS_OFFSET / sizeof(u32)] & FS_FILE_BUSY) != 0;
    if (isBusy) {
        u32 *archive = (u32 *)file[FS_FILE_ARCHIVE_OFFSET / sizeof(u32)];
        file[FS_FILE_FLAGS_OFFSET / sizeof(u32)] |= FS_FILE_CANCEL_REQUESTED;
        archive[FS_ARCHIVE_FLAGS_OFFSET / sizeof(u32)] |= FS_ARCHIVE_CANCEL_PENDING;
    }
    func_0200813c(savedInterrupts);
}

