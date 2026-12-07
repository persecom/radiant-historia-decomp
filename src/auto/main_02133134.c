/* 50 functions from 0x02133134 to 0x02134134 (main), found by ds-decomp. */
#include "common.h"
#include "cri_filesystem.h"

extern void func_021336c0(s32, void *);
extern char data_02145a20[];
extern char *data_0215b9c0;
extern char data_0215b9c4[104];
extern char data_0215b994[44];
extern u64 data_02174d64;
typedef struct {
    u32 fn;
    u32 arg;
} Unk_02174d64;
extern s32 func_02016da4(void *);
extern void func_02013858(u8 *, void *, s32);
extern void func_02132ca0(void *);
extern void func_02133124(void *);
extern u8 data_0215bb54[24];
extern u8 data_021749dc[];
extern s8 data_021749d0[];
extern u8 data_0215b794[28];
extern u8 data_0215b7b0[24];
extern u8 data_0215b7c8[28];
extern u8 data_0215b7e4[24];
extern u8 data_0215b7fc[28];
extern u8 data_0215b818[24];
extern u8 data_0215b830[28];
extern u8 data_0215b84c[24];
extern u8 data_0215b864[28];
extern u8 data_0215b880[28];
extern u8 data_0215b89c[40];
extern u8 data_0215b8c4[40];
extern u8 data_0215b8ec[36];
extern u8 data_0215b910[32];
extern u8 data_0215b930[48];
extern u8 data_0215b960[44];
extern void func_02133134(s8 *, s8 *, void *);
extern void *func_02132f20(s8 *, s8 *, void *);
extern u32 data_02174f9c[];
extern u8 data_02174a38[300];
extern u8 data_0215b98c[8];
extern void *func_02132dbc(void *);
extern void *func_02132f14(void);
extern void func_02132bf8(void *, s32, void *);
extern void func_02132c40(void *, s32, void *, void *, void *);
extern MfCiFileRecord data_02174d6c[MF_CI_FILE_CAPACITY];
extern u32 func_021336f4(void *, s8 **, s32);
extern void func_021337c4();
extern u8 data_0215bac0[28];
extern u8 data_0215ba2c[36];
extern u8 data_0215ba50[36];
extern u8 data_0215ba74[48];
extern void func_02133bbc(void *);
extern u8 data_0215bb6c[24];
extern u8 data_0215baa4[28];
extern u8 data_0215bb3c[24];
extern u8 data_0215bb84[24];
extern u8 data_0215bb9c[24];
extern u8 data_02145a60[68];
extern void *data_0215bbb4;
extern s8 data_021754c4[528];
extern void func_02016dc0(s8 *, s8 *);
extern void func_02016ed8(s8 *, s8 *);
extern s32 func_0200bb3c(void *, void *, s32);
extern s32 func_0200bb90(void *, void *, s32);
extern void func_02008f74(void *, s32, s32);
extern CvFsDeviceEntry data_02174b64[CVFS_DEVICE_CAPACITY];

extern void func_0213807c(void);
extern void func_02132e0c(s8 *);
void func_02133134(s8 *deviceName, s8 *path, void *sourcePath) {
    /* Split a device prefix from a path and uppercase the device name. */
    s8 *source = (s8 *)sourcePath;
    s32 prefixEnd;
    s32 pathEnd;

    if (source == NULL) {
        return;
    }

    for (prefixEnd = 0; prefixEnd < DEVICE_PATH_SCAN_LIMIT; prefixEnd++) {
        if (source[prefixEnd] == ':' || source[prefixEnd] == '\0') {
            break;
        }
        deviceName[prefixEnd] = source[prefixEnd];
    }

    if (source[prefixEnd] == '\0') {
        deviceName[prefixEnd] = '\0';
        func_02013858((u8 *)path, deviceName, func_02016da4(deviceName) + 1);
        deviceName[0] = '\0';
        return;
    }

    deviceName[prefixEnd] = '\0';
    prefixEnd++;
    if (prefixEnd == 2) {
        prefixEnd = 0;
        deviceName[0] = '\0';
    }

    for (pathEnd = prefixEnd; pathEnd < DEVICE_PATH_SCAN_LIMIT; pathEnd++) {
        if (source[pathEnd] == '\0') {
            break;
        }
        path[pathEnd - prefixEnd] = source[pathEnd];
    }
    path[pathEnd - prefixEnd] = '\0';
    func_02132e0c(deviceName);
}

/* Copy the default CVFS device name, including its terminating null byte. */
void func_0213320c(u8 *deviceName) {
    void *defaultDeviceName = data_021749dc;
    s32 nameLength = func_02016da4(defaultDeviceName);
    if (data_021749d0[CVFS_DEFAULT_DEVICE_NAME_OFFSET] == 0) {
        *deviceName = 0;
        return;
    }
    func_02013858(deviceName, defaultDeviceName, nameLength + 1);
}

void func_02133258(void *fileHandle) {
    /* Close the device's native file handle, then invalidate the CVFS handle. */
    void *deviceInterface;
    void (*closeFile)(void *);
    if (fileHandle == NULL) {
        func_02132ca0(data_0215b794);
        return;
    }
    deviceInterface = *(void **)fileHandle;
    closeFile = *(void (**)(void *))((u8 *)deviceInterface + CVFS_DEVICE_CLOSE_OFFSET);
    if (closeFile != NULL) {
        closeFile(*(void **)((u8 *)fileHandle + CVFS_NATIVE_HANDLE_OFFSET));
        func_02133124(fileHandle);
        return;
    }
    func_02132ca0(data_0215b7b0);
}

/* Return the native file position through the device's tell callback. */
void *func_021332a8(void *fileHandle) {
    void *deviceInterface;
    void *(*tell)(void *);
    void *position;
    if (fileHandle == NULL) {
        func_02132ca0(data_0215b7c8);
        return NULL;
    }
    deviceInterface = *(void **)fileHandle;
    tell = *(void *(**)(void *))((u8 *)deviceInterface + CVFS_DEVICE_TELL_OFFSET);
    if (tell != NULL) {
        position = tell(*(void **)((u8 *)fileHandle + CVFS_NATIVE_HANDLE_OFFSET));
    } else {
        position = NULL;
        func_02132ca0(data_0215b7e4);
    }
    return position;
}

/* Seek the native file handle using its device's seek callback. */
void *func_02133300(void *fileHandle, s32 offset, s32 origin) {
    void *deviceInterface;
    void *(*seek)(void *, s32, s32);
    void *position;
    if (fileHandle == NULL) {
        func_02132ca0(data_0215b7fc);
        return NULL;
    }
    deviceInterface = *(void **)fileHandle;
    seek = *(void *(**)(void *, s32, s32))((u8 *)deviceInterface + CVFS_DEVICE_SEEK_OFFSET);
    if (seek != NULL) {
        position = seek(*(void **)((u8 *)fileHandle + CVFS_NATIVE_HANDLE_OFFSET), offset, origin);
    } else {
        position = NULL;
        func_02132ca0(data_0215b818);
    }
    return position;
}

/* Request a sector read into the supplied buffer through the file's device. */
void *func_02133358(void *fileHandle, s32 sectorCount, s32 destinationAddress) {
    void *deviceInterface;
    void *(*requestRead)(void *, s32, s32);
    void *result;
    if (fileHandle == NULL) {
        func_02132ca0(data_0215b830);
        return NULL;
    }
    deviceInterface = *(void **)fileHandle;
    requestRead = *(void *(**)(void *, s32, s32))((u8 *)deviceInterface + CVFS_DEVICE_REQUEST_READ_OFFSET);
    if (requestRead != NULL) {
        result = requestRead(*(void **)((u8 *)fileHandle + CVFS_NATIVE_HANDLE_OFFSET), sectorCount, destinationAddress);
    } else {
        result = NULL;
        func_02132ca0(data_0215b84c);
    }
    return result;
}

void func_021333b0(void) {
    /* Invoke each registered CVFS device's optional service callback. */
    s32 deviceIndex;
    for (deviceIndex = 0; deviceIndex < CVFS_DEVICE_CAPACITY; deviceIndex++) {
        void (**service)(void) = ((CvFsDeviceEntry *)data_02174b64)[deviceIndex].ptr;
        if (service != NULL && *service != NULL) {
            (*service)();
        }
    }
}

s32 func_021333e8(void *fileHandle) {
    /* Query the native file status through its device, returning an error if unavailable. */
    s32 status = CVFS_STATUS_ERROR;
    void *deviceInterface;
    s32 (*getStatus)(void *);
    if (fileHandle == NULL) {
        func_02132ca0(data_0215b864);
        return status;
    }
    deviceInterface = *(void **)fileHandle;
    getStatus = *(s32 (**)(void *))((u8 *)deviceInterface + CVFS_DEVICE_GET_STATUS_OFFSET);
    if (getStatus != NULL) {
        status = getStatus(*(void **)((u8 *)fileHandle + CVFS_NATIVE_HANDLE_OFFSET));
    } else {
        func_02132ca0(data_0215b880);
    }
    return status;
}

s32 func_02133440(void *fileName) {
    /* Resolve a device-qualified path and ask its driver for the file size. */
    s8 deviceName[DEVICE_PATH_SCAN_LIMIT];
    s8 path[DEVICE_PATH_SCAN_LIMIT];
    void *device;
    s32 (*getFileSize)(s8 *);

    if (fileName == NULL) {
        func_02132ca0(data_0215b89c);
        return 0;
    }

    func_02133134(deviceName, path, fileName);
    if (path[0] == 0) {
        func_02132ca0(data_0215b8c4);
        return 0;
    }

    device = func_02132f20(deviceName, path, fileName);
    if (device == NULL) {
        func_02132ca0(data_0215b8ec);
    }

    getFileSize = ((CvFsDeviceOps *)device)->getFileSize;
    if (getFileSize != NULL) {
        return getFileSize(path);
    }

    func_02132ca0(data_0215b910);
    return 0;
}

/* Query a native file's byte size through its CVFS device command callback. */
s32 func_02133500(void *fileHandle) {
    s32 fileSize;
    void *deviceInterface;
    CvFsCommandCallback command;

    if (fileHandle == NULL) {
        func_02132ca0(data_0215b930);
        return -1;
    }

    fileSize = CVFS_UNKNOWN_FILE_SIZE;
    deviceInterface = *(void **)fileHandle;
    command = *(CvFsCommandCallback *)((u8 *)deviceInterface + CVFS_COMMAND_CALLBACK_OFFSET);
    if (command != NULL) {
        fileSize = command(*(void **)((u8 *)fileHandle + CVFS_NATIVE_HANDLE_OFFSET), CVFS_COMMAND_GET_FILE_SIZE, 0, 0);
        if (fileSize == -1) {
            func_02132ca0(data_0215b960);
            return -1;
        }
    }
    return fileSize;
}

/* Install the CVFS error callback and user data, clearing both when disabled. */
void func_02133578(void *errorCallback, void *userData) {
    if (errorCallback == NULL) {
        ((void **)data_021749d0)[CVFS_ERROR_CALLBACK_WORD] = NULL;
        ((void **)data_021749d0)[CVFS_ERROR_USER_DATA_WORD] = NULL;
    } else {
        ((void **)data_021749d0)[CVFS_ERROR_CALLBACK_WORD] = errorCallback;
        ((void **)data_021749d0)[CVFS_ERROR_USER_DATA_WORD] = userData;
    }
}

/* Issue device command 100 when the named device provides a command callback. */
s32 func_0213359c(void *deviceName) {
    void *device = func_02132dbc(deviceName);
    s32 (*command)(void *, s32, s32, s32);
    if (device == NULL) {
        return 0;
    }
    command = *(s32 (**)(void *, s32, s32, s32))((u8 *)device + CVFS_COMMAND_CALLBACK_OFFSET);
    if (command == NULL) {
        return 0;
    }
    return command(NULL, 0x64, 0, 0);
}

void func_021335d4(void *deviceName, void *path) {
    /* Prefix the path with its device name when the device requests qualification. */
    if (deviceName == NULL) {
        deviceName = func_02132f14();
    }
    if (func_0213359c(deviceName) == 1) {
        func_02132bf8(data_02174a38, CVFS_PATH_COPY_LIMIT, path);
        func_02132c40(path, CVFS_PATH_COPY_LIMIT, data_0215b98c, deviceName, data_02174a38);
    }
}

/* Query retry availability through device control, defaulting to available if unsupported. */
s32 func_0213363c(void *fileHandle) {
    void *deviceInterface;
    CvFsCommandCallback deviceControl;
    if (fileHandle == NULL) {
        func_02132ca0(data_0215b994);
        return 0;
    }
    deviceInterface = *(void **)fileHandle;
    deviceControl = *(CvFsCommandCallback *)((u8 *)deviceInterface + CVFS_COMMAND_CALLBACK_OFFSET);
    if (deviceControl == NULL) {
        return 1;
    }
    return deviceControl(*(void **)((u8 *)fileHandle + CVFS_NATIVE_HANDLE_OFFSET), CVFS_CONTROL_IS_AVAILABLE_RETRY, 0, 0);
}

void func_02133688(void) {
    func_0213807c();
}

extern void func_0213808c(void);
void func_02133694(void) {
    func_0213808c();
}

char *func_021336a0(void) {
    /* Set the MFCI version string pointer and return its CVFS device operations table. */
    data_0215b9c0 = data_02145a20;
    return data_0215b9c4;
}

/* Report a filesystem error through the registered callback and user argument. */
void func_021336c0(s32 stream, void *message)
{
    u32 *errorCallback = (u32 *)(&data_02174d64);
    if (errorCallback[0] != 0)
    {
        ((void (*)(u32, void *, s32))errorCallback[0])(((u32 *)(&data_02174d64))[1], message, stream);
    }
}

extern void func_020182e4(void);
void func_021336e8(void) {
    func_020182e4();
}

/* Accumulate hexadecimal digits using the requested radix and return the first unconsumed character. */
u32 func_021336f4(void *text, s8 **endPointer, s32 radix) {
    s8 *cursor = text;
    u32 value = 0;
    while (1) {
        s32 digit = *cursor;
        if (digit >= '0' && digit <= '9') {
            digit -= '0';
        } else if (digit >= 'a' && digit <= 'f') {
            digit -= 'a' - 10;
        } else if (digit >= 'A' && digit <= 'F') {
            digit -= 'A' - 10;
        } else {
            break;
        }
        value = radix * value + digit;
        cursor++;
    }
    *endPointer = cursor;
    return value;
}

/* Parse two hexadecimal values separated by one character, reporting oversized input. */
u32 func_02133750(void *text, void *secondValueOut) {
    s8 *cursor;
    u32 firstValue;

    if ((u32)func_02016da4(text) >= 0x12) {
        func_021336c0(0, NULL);
    }

    cursor = (s8 *)text;
    firstValue = func_021336f4(text, &cursor, 0x10);
    if (*cursor != 0) {
        cursor++;
    }
    if (secondValueOut != NULL) {
        *(u32 *)secondValueOut = ((u32 (*)(s8 *, s8 **, s32))func_021336e8)(cursor, &cursor, 0x10);
    }
    return firstValue;
}

void func_021337c4(void) {
}

/* Invoke the currently empty service hook for each active MF CI file record. */
void func_021337c8(void) {
    s32 fileIndex;
    for (fileIndex = 0; fileIndex < MF_CI_FILE_CAPACITY; fileIndex++) {
        if (data_02174d6c[fileIndex].active != 0) {
            ((void (*)(void *))func_021337c4)(&data_02174d6c[fileIndex]);
        }
    }
}

extern u64 data_02174d64;
void func_02133804(u64 arg0) {
    data_02174d64 = arg0;
}

extern u32 func_02133750(void *, void *);
extern void func_02133134(s8 *, s8 *, void *);
extern void *func_02132f20(s8 *, s8 *, void *);
extern u8 data_0215b864[28];
extern u8 data_0215b880[28];
extern u8 data_0215b89c[40];
extern u8 data_0215b8c4[40];
extern u8 data_0215b8ec[36];
extern u8 data_0215b910[32];
extern u8 data_0215b930[48];
extern u8 data_0215b960[44];
s32 func_02133814(void *arg0) {
    s32 ret;
    func_02133750(arg0, &ret);
    return ret;
}

/* Find the first unused MF-CI file record without reserving it. */
void *func_02133828(void) {
    void *freeFile = NULL;
    s32 fileIndex;
    for (fileIndex = 0; fileIndex < MF_CI_FILE_CAPACITY; fileIndex++) {
        if (data_02174d6c[fileIndex].active == 0) {
            freeFile = &data_02174d6c[fileIndex];
            break;
        }
    }
    return freeFile;
}

extern void func_02013878(void *, s32, s32);
void func_02133864(void *arg0) {
    func_02013878(arg0, 0, 0x38);
}

/* Initialize a CRI file's sector count from its encoded size and reset its read state. */
void func_02133878(u8 *file) {
    u32 fileSize;
    *(u32 *)(file + MF_CI_BLOCK_SIZE) = MF_CI_SECTOR_BYTES;
    fileSize = func_02133814(file + MF_CI_FILENAME);
    *(u32 *)(file + MF_CI_FILE_SIZE) = fileSize;
    *(u32 *)(file + MF_CI_BLOCK_COUNT) = (fileSize + (*(u32 *)(file + MF_CI_BLOCK_SIZE) - 1)) / *(u32 *)(file + MF_CI_BLOCK_SIZE);
    *(u32 *)(file + MF_CI_POSITION) = 0;
    *(u32 *)(file + MF_CI_FIELD_18) = 0;
    *(u32 *)(file + MF_CI_FIELD_14) = 0;
    *(s8 *)(file + MF_CI_STATE) = 0;
    *(s8 *)(file + MF_CI_ACTIVE) = 1;
}

/* Open a read-only CRI file handle from the fixed pool and initialize its sector state. */
void *func_021338c8(void *filename, s32 unused, s32 readWriteMode) {
    u8 *file;
    if (filename == NULL) {
        func_021336c0(0, data_0215ba2c);
        return NULL;
    }
    if (readWriteMode != MF_CI_READ_ONLY) {
        func_021336c0(0, data_0215ba50);
        return NULL;
    }
    file = func_02133828();
    if (file == NULL) {
        func_021336c0(0, data_0215ba74);
        return NULL;
    }
    func_02132bf8(file + MF_CI_FILENAME, MF_CI_FILENAME_COPY_LIMIT, filename);
    func_02133878(file);
    return file;
}

/* Cancel pending reads and release an active memory-file record. */
void func_0213395c(u8 *file) {
    if (file == NULL) {
        return;
    }
    func_02133bbc(file);
    if (*(s8 *)file == 1) {
        *(s8 *)file = 0;
        func_02133864(file);
    }
}

s32 func_0213398c(u8 *file, s32 blockOffset, s32 origin) {
    /* Seek in logical blocks, clamping the position to the file's bounds. */
    s32 blockCount;
    s32 position;
    if (file == NULL) {
        func_021336c0(0, data_0215baa4);
        return 0;
    }
    func_02133688();
    if (origin == 0) {
        *(s32 *)(file + MF_CI_POSITION) = blockOffset;
    } else if (origin == 2) {
        *(s32 *)(file + MF_CI_POSITION) = *(s32 *)(file + MF_CI_BLOCK_COUNT) + blockOffset;
    } else if (origin == 1) {
        *(s32 *)(file + MF_CI_POSITION) += blockOffset;
    }
    blockCount = *(s32 *)(file + MF_CI_BLOCK_COUNT);
    position = *(s32 *)(file + MF_CI_POSITION);
    if (position >= blockCount) {
        position = blockCount;
    }
    *(s32 *)(file + MF_CI_POSITION) = position;
    if (position <= 0) {
        position = 0;
    }
    *(s32 *)(file + MF_CI_POSITION) = position;
    func_02133694();
    return *(s32 *)(file + MF_CI_POSITION);
}

/* Return the current logical-block position, reporting an error for a null file handle. */
s32 func_02133a1c(u8 *file) {
    if (file != NULL) {
        return *(s32 *)(file + MF_CI_POSITION);
    }
    func_021336c0(0, data_0215bac0);
    return 0;
}

extern u8 data_0215badc[28];
extern u8 data_0215baf8[32];
extern u8 data_0215bb18[36];
extern void func_02133688(void);
extern void func_02133694(void);
s32 func_02133a48(u8 *stream, s32 requestedBlocks, u8 *destination) {
    /* Read logical blocks from the memory descriptor, zero-fill missing bytes, and advance the position. */
    s32 byteOffset;
    s32 byteCount;
    s32 bufferSize;
    u8 *buffer;
    s32 copyLength;
    s32 paddingBytes;

    if (stream == NULL) {
        func_021336c0(0, data_0215badc);
        return 0;
    }
    if (requestedBlocks < 0) {
        func_021336c0((s32)stream, data_0215baf8);
        return 0;
    }
    if (destination == NULL) {
        func_021336c0((s32)stream, data_0215bb18);
        return 0;
    }
    if (requestedBlocks == 0) {
        *(s8 *)(stream + MEMORY_STREAM_STATUS) = MEMORY_STREAM_READY;
        return 0;
    }
    if (*(s8 *)(stream + MEMORY_STREAM_STATUS) == MEMORY_STREAM_BUSY) {
        return 0;
    }

    func_02133688();
    *(s32 *)(stream + MEMORY_STREAM_BYTES_READ) = 0;
    if (requestedBlocks >= *(s32 *)(stream + MEMORY_STREAM_BLOCK_COUNT) - *(s32 *)(stream + MEMORY_STREAM_POSITION)) {
        requestedBlocks = *(s32 *)(stream + MEMORY_STREAM_BLOCK_COUNT) - *(s32 *)(stream + MEMORY_STREAM_POSITION);
    }
    *(s32 *)(stream + MEMORY_STREAM_REQUEST_BLOCKS) = requestedBlocks;
    byteOffset = *(s32 *)(stream + MEMORY_STREAM_POSITION) * *(s32 *)(stream + MEMORY_STREAM_BLOCK_SIZE);
    byteCount = requestedBlocks * *(s32 *)(stream + MEMORY_STREAM_BLOCK_SIZE);
    if (byteCount == 0) {
        *(s8 *)(stream + MEMORY_STREAM_STATUS) = MEMORY_STREAM_READY;
        func_02133694();
        return 0;
    }

    *(s8 *)(stream + MEMORY_STREAM_STATUS) = MEMORY_STREAM_BUSY;
    *(s32 *)(stream + MEMORY_STREAM_BYTE_OFFSET) = byteOffset;
    *(s32 *)(stream + MEMORY_STREAM_BYTE_COUNT) = byteCount;
    buffer = (u8 *)func_02133750(stream + MEMORY_STREAM_DESCRIPTOR, &bufferSize);
    copyLength = bufferSize - *(s32 *)(stream + MEMORY_STREAM_BYTE_OFFSET);
    if (*(s32 *)(stream + MEMORY_STREAM_BYTE_COUNT) <= copyLength) {
        copyLength = *(s32 *)(stream + MEMORY_STREAM_BYTE_COUNT);
    }
    func_02133694();

    func_02013858(destination, buffer + *(s32 *)(stream + MEMORY_STREAM_BYTE_OFFSET), copyLength);
    paddingBytes = *(s32 *)(stream + MEMORY_STREAM_BYTE_COUNT) - copyLength;
    if (paddingBytes > 0) {
        func_02013878(destination + copyLength, 0, paddingBytes);
    }

    func_02133688();
    *(s32 *)(stream + MEMORY_STREAM_BYTES_READ) = *(s32 *)(stream + MEMORY_STREAM_REQUEST_BLOCKS) * *(s32 *)(stream + MEMORY_STREAM_BLOCK_SIZE);
    *(s32 *)(stream + MEMORY_STREAM_POSITION) += *(s32 *)(stream + MEMORY_STREAM_REQUEST_BLOCKS);
    *(s8 *)(stream + MEMORY_STREAM_STATUS) = MEMORY_STREAM_READY;
    func_02133694();
    return *(s32 *)(stream + MEMORY_STREAM_REQUEST_BLOCKS);
}

/* Clear the memory stream's read status while holding the filesystem lock. */
void func_02133bbc(void *stream) {
    if (stream == NULL) {
        func_021336c0(0, data_0215bb3c);
        return;
    }
    func_02133688();
    *((u8 *)stream + MEMORY_STREAM_STATUS) = 0;
    func_02133694();
}

s32 func_02133bf0(void *stream) {
    /* Return the memory stream's read status, reporting a null-handle error. */
    if (stream != NULL) {
        return *(s8 *)((u8 *)stream + MEMORY_STREAM_STATUS);
    }
    func_021336c0(0, data_0215bb54);
    return 0;
}

/* Return the file's logical block size, reporting an error for a null handle. */
s32 func_02133c1c(u8 *file) {
    if (file != NULL) {
        return *(s32 *)(file + MF_CI_BLOCK_SIZE);
    }
    func_021336c0(0, data_0215bb6c);
    return 0;
}

/* Change the memory-file block size and recalculate its position and read counts. */
void func_02133c48(u8 *stream, u32 blockSize) {
    u32 bytePosition;
    if (stream == NULL) {
        func_021336c0(0, data_0215bb84);
        return;
    }
    bytePosition = *(u32 *)(stream + MEMORY_STREAM_POSITION) * *(u32 *)(stream + MEMORY_STREAM_BLOCK_SIZE);
    *(u32 *)(stream + MEMORY_STREAM_BLOCK_SIZE) = blockSize;
    *(u32 *)(stream + MEMORY_STREAM_BLOCK_COUNT) = (*(u32 *)(stream + HEX_FILE_BYTE_SIZE) + (blockSize - 1)) / blockSize;
    *(u32 *)(stream + MEMORY_STREAM_POSITION) = bytePosition / *(u32 *)(stream + MEMORY_STREAM_BLOCK_SIZE);
    *(u32 *)(stream + MEMORY_STREAM_BYTES_READ) = *(u32 *)(stream + MEMORY_STREAM_REQUEST_BLOCKS) * blockSize;
}

/* Return the last read's byte count, reporting an error for a null handle. */
s32 func_02133cac(u8 *stream) {
    if (stream != NULL) {
        return *(s32 *)(stream + MEMORY_STREAM_BYTES_READ);
    }
    func_021336c0(0, data_0215bb9c);
    return 0;
}

/* Dispatch memory-file queries, returning -1 for unsupported query codes. */
s32 func_02133cd8(u8 *fileHandle, s32 query) {
    if (fileHandle == NULL) {
        return 0;
    }
    switch (query) {
        case HEX_FILE_QUERY_300:
            return *(s32 *)(fileHandle + HEX_FILE_BYTE_SIZE);
        case HEX_FILE_QUERY_301:
            return 0;
        case HEX_FILE_QUERY_302:
            return *(s32 *)(fileHandle + HEX_FILE_BYTE_SIZE);
        case HEX_FILE_QUERY_200:
            return 0;
        case HEX_FILE_QUERY_201:
            return func_02133cac(fileHandle);
        case HEX_FILE_QUERY_202:
            return 0;
        case HEX_FILE_QUERY_203:
            return func_02133814(fileHandle);
        case HEX_FILE_QUERY_204:
            return 0;
        case HEX_FILE_QUERY_205:
            return func_02133814(fileHandle);
        case HEX_FILE_QUERY_299:
            return 0;
        case HEX_FILE_QUERY_600:
            return 1;
        case HEX_FILE_QUERY_400:
            return 0;
        default:
            return -1;
    }
}

/* Report a native filesystem error through the registered callback, if present. */
void func_02133dd0(u32 fileHandle, u32 errorMessage) {
    if (data_02174f9c[NITRO_CI_ERROR_CALLBACK_WORD] != 0) {
        ((void (*)(u32, u32, u32))data_02174f9c[NITRO_CI_ERROR_CALLBACK_WORD])(data_02174f9c[NITRO_CI_ERROR_USER_DATA_WORD], errorMessage, fileHandle);
    }
}

extern u8 data_0215bbb8[64];
void *func_02133df8(void) {
    return data_0215bbb8;
}

extern void *memset(void *, int, unsigned long);
/* Publish the NitroCI version string and reset its file and path working state. */
void func_02133e04(void)
{
    data_0215bbb4 = data_02145a60;
    __clear(data_02174f9c, NITRO_CI_WORK_STATE_BYTES);
}

/* Resolve a relative or rooted CVFS path against the current directory and device. */
void func_02133e54(s8 *resolvedPath, s8 *path) {
    if (path == NULL) {
        func_02016dc0(resolvedPath, data_021754c4);
    } else if (path[0] == 0) {
        func_02016dc0(resolvedPath, data_021754c4);
    } else if (path[0] == '\\') {
        resolvedPath[0] = ((s8 *)data_02174f9c)[CVFS_CURRENT_DEVICE_FIRST];
        resolvedPath[1] = ((s8 *)data_02174f9c)[CVFS_CURRENT_DEVICE_SECOND];
        resolvedPath[2] = 0;
    } else if (path[1] == ':') {
        resolvedPath[0] = 0;
    } else {
        func_02016dc0(resolvedPath, data_021754c4);
    }
    if (path != NULL) {
        func_02016ed8(resolvedPath, path);
    }
}

/* Submit a native file read, zero-pad a short read, and return its rounded-up block count. */
u32 func_02133ee0(u8 *request) {
    s32 bytesRead = 0;
    if (data_02174f9c[NATIVE_FILE_READ_DISABLED_WORD] == 0) {
        if (data_02174f9c[NATIVE_FILE_SYNC_READ_WORD] != 0) {
            bytesRead = func_0200bb3c(*(void **)(request + NATIVE_FILE_HANDLE), *(void **)(request + NATIVE_FILE_READ_BUFFER), *(s32 *)(request + NATIVE_FILE_READ_BYTES));
        } else {
            bytesRead = func_0200bb90(*(void **)(request + NATIVE_FILE_HANDLE), *(void **)(request + NATIVE_FILE_READ_BUFFER), *(s32 *)(request + NATIVE_FILE_READ_BYTES));
        }
        if (*(s32 *)(request + NATIVE_FILE_READ_BYTES) < 0 || bytesRead < 0) {
            bytesRead = 0;
        } else {
            if (bytesRead < *(s32 *)(request + NATIVE_FILE_READ_BYTES)) {
                func_02008f74((u8 *)*(void **)(request + NATIVE_FILE_READ_BUFFER) + bytesRead, 0, *(s32 *)(request + NATIVE_FILE_READ_BYTES) - bytesRead);
            }
            *(s32 *)(request + NATIVE_FILE_READ_BYTES) = bytesRead;
            *(s32 *)(request + NATIVE_FILE_READ_STATE) = NATIVE_FILE_READ_STARTED;
        }
    }
    return ((u32)bytesRead + *(u32 *)(request + NATIVE_FILE_BLOCK_BYTES) - 1) / *(u32 *)(request + NATIVE_FILE_BLOCK_BYTES);
}

/* Complete a finished native read and advance the file's logical block position. */
void func_02133f78(u8 *request) {
    s32 readBusy = data_02174f9c[NATIVE_FILE_SYNC_READ_WORD] == 0 ? (*(u32 *)(*(void **)(request + NATIVE_FILE_HANDLE) + NATIVE_FILE_HANDLE_FLAGS) & NATIVE_FILE_HANDLE_BUSY) != 0 : 0;
    if (readBusy != 0) {
        return;
    }
    func_0213807c();
    *(u32 *)(request + NATIVE_FILE_READ_STATE) = NATIVE_FILE_READ_IDLE;
    *(u8 *)(request + NATIVE_FILE_COMPLETION_FLAG) = NATIVE_FILE_COMPLETED;
    *(u32 *)(request + NATIVE_FILE_BLOCK_POSITION) += _s32_div_f(*(s32 *)(request + NATIVE_FILE_READ_BYTES), *(s32 *)(request + NATIVE_FILE_BLOCK_BYTES));
    *(u32 *)(request + NATIVE_FILE_COMPLETED_BYTES) = *(u32 *)(request + NATIVE_FILE_READ_BYTES);
    *(u32 *)(request + NATIVE_FILE_PENDING_BYTES) = 0;
    func_0213808c();
}

extern s32 _s32_div_f(s32, s32);
extern void func_02133f78(u8 *);
extern s32 func_021346cc(u32);
extern u8 data_0215bc20[44];
/* Start a queued native-file read, then poll it for completion. */
void func_02133ff8(u8 *request) {
    if (*(u32 *)(request + NATIVE_FILE_READ_STATE) == NITRO_CI_REQUEST_QUEUED) {
        func_02133ee0(request);
    }
    if (*(u32 *)(request + NATIVE_FILE_READ_STATE) == NATIVE_FILE_READ_STARTED) {
        func_02133f78(request);
    }
}

/* Poll pending reads for every active native file handle. */
void func_02134028(void) {
    s32 handleIndex;
    for (handleIndex = 0; handleIndex < NITRO_CI_HANDLE_COUNT; handleIndex++) {
        if (*(s8 *)((u8 *)data_02174f9c + handleIndex * NITRO_CI_HANDLE_SIZE) == NITRO_CI_HANDLE_ACTIVE) {
            func_02133ff8((u8 *)((u8 *)data_02174f9c + handleIndex * NITRO_CI_HANDLE_SIZE));
        }
    }
}

void func_02134064(u32 arg0, u32 arg1) {
    data_02174f9c[0x1ca] = arg0;
    data_02174f9c[0x1cb] = arg1;
}

s32 func_02134078(s8 *filename) {
    /* Resolve a NitroCi filename and query its size, mapping negative results to unknown size. */
    s8 resolvedPath[NITRO_CI_PATH_CAPACITY];
    if (filename == NULL) {
        func_02133dd0(0, (u32)data_0215bc20);
        return 0;
    }
    func_02133e54(resolvedPath, filename);
    {
        s32 fileSize = func_021346cc((u32)resolvedPath);
        if (fileSize < 0) {
            return BUFFERED_READ_UNKNOWN_SIZE;
        }
        return fileSize;
    }
}

extern s32 func_02134134(void *);
extern s32 func_021346bc(void *);
extern s32 func_021346c4(void *);
/* Dispatch Nitro file queries, returning -1 for unsupported query codes. */
s32 func_021340d0(void *fileHandle, s32 query) {
    switch (query) {
        case CVFS_COMMAND_GET_FILE_SIZE:
            return func_02134134(fileHandle);
        case HEX_FILE_QUERY_200:
            return func_021346bc(fileHandle);
        case HEX_FILE_QUERY_201:
            return func_021346c4(fileHandle);
        case HEX_FILE_QUERY_400:
            return 1;
        default:
            return -1;
    }
}

