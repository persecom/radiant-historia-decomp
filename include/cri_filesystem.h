#ifndef CRI_FILESYSTEM_H
#define CRI_FILESYSTEM_H
/* CVFS separates a device prefix from a path in 298-byte buffers. */
enum CvFsConstants { CVFS_PATH_BUFFER_BYTES = 0x12a, CVFS_PATH_COPY_LIMIT = 0x129 };
typedef s32 (*CvFsOpenCallback)(s8 *path, s32 openMode, s32 openOptions);
/* Fixed pool of MF CI file records; nonzero active marks an occupied record. */
enum { MF_CI_FILE_CAPACITY = 10 };
typedef struct MfCiFileRecord {
    s8 active;
    u8 unk_01[0x37];
} MfCiFileRecord;
/* mfCiOpen uses a fixed pool and accepts read-only mode. */
enum MfCiFileLayout {
    MF_CI_READ_ONLY = 0, MF_CI_FILENAME = 0x1c,
    MF_CI_FILENAME_COPY_LIMIT = 0x12,
    MF_CI_BLOCK_COUNT = 0x0c, MF_CI_POSITION = 0x10,
    MF_CI_ACTIVE = 0, MF_CI_STATE = 1,
    MF_CI_BLOCK_SIZE = 4, MF_CI_FILE_SIZE = 8,
    MF_CI_FIELD_14 = 0x14, MF_CI_FIELD_18 = 0x18,
    MF_CI_SECTOR_BYTES = 0x800
};
/* Device names are uppercased before insertion into the fixed CVFS registry. */
enum CvFsDeviceRegistryLimits {
    CVFS_DEVICE_CAPACITY = 32, CVFS_DEVICE_NAME_BYTES = 12
};
typedef struct CvFsDeviceEntry {
    void *ptr; /* Device interface returned by its factory. */
    char name[CVFS_DEVICE_NAME_BYTES];
} CvFsDeviceEntry;
/* A rooted path keeps the two-character device prefix from the current path. */
enum CvFsCurrentPathLayout {
    CVFS_CURRENT_DEVICE_FIRST = 0x528,
    CVFS_CURRENT_DEVICE_SECOND = 0x529
};
/* The default device name begins 12 bytes after the CVFS callback-state base. */
enum CvFsCallbackStateLayout {
    CVFS_ERROR_CALLBACK_WORD = 1, CVFS_ERROR_USER_DATA_WORD = 2,
    CVFS_DEFAULT_DEVICE_NAME_OFFSET = 0x0c
};
/* A zero native handle marks an available entry in the fixed CVFS handle pool. */
enum { CVFS_HANDLE_CAPACITY = 10 };
typedef struct CvFsFileHandle {
    u32 deviceInterface;
    u32 nativeHandle;
} CvFsFileHandle;
/* CVFS handles pair a device interface with its native file handle. */
typedef s32 (*CvFsCommandCallback)(void *, s32, s32, s32);
enum CvFsHandleCommandLayout {
    CVFS_NATIVE_HANDLE_OFFSET = 4, CVFS_COMMAND_CALLBACK_OFFSET = 0x60,
    CVFS_COMMAND_GET_FILE_SIZE = 0x12c, CVFS_UNKNOWN_FILE_SIZE = 0x7fffffff
};
/* Device interface slot used to install the shared CVFS error callback. */
enum CvFsDeviceInterfaceLayout {
    CVFS_DEVICE_SET_ERROR_CALLBACK_WORD = 1,
    CVFS_DEVICE_CLOSE_OFFSET = 0x14,
    CVFS_DEVICE_TELL_OFFSET = 0x1c,
    CVFS_DEVICE_SEEK_OFFSET = 0x18,
    CVFS_DEVICE_REQUEST_READ_OFFSET = 0x20,
    CVFS_DEVICE_GET_STATUS_OFFSET = 0x2c,
    CVFS_STATUS_ERROR = 3
};
/* Fixed-width names map to 32-bit values in the middleware lookup table. */
enum CriNameLookupLayout {
    CRI_NAME_LOOKUP_NAME_BYTES = 12,
    CRI_NAME_LOOKUP_ENTRY_BYTES = 16,
    CRI_NAME_LOOKUP_VALUE_OFFSET = 12
};
/* Initialization clears the complete NitroCI working state, including the current path. */
enum { NITRO_CI_WORK_STATE_BYTES = 0x738 };
/* Optional error callback receives user data, diagnostic text, and the failing handle. */
enum NitroCiErrorCallbackLayout {
    NITRO_CI_ERROR_CALLBACK_WORD = 0x1ca,
    NITRO_CI_ERROR_USER_DATA_WORD = 0x1cb
};
/* Optional device control request used by cvFsIsAvailableRetry. */
enum CvfsRetryControl {
    CVFS_CONTROL_IS_AVAILABLE_RETRY = 0x190
};
#endif
