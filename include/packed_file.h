#ifndef PACKED_FILE_H
#define PACKED_FILE_H
/* Packed entries contain a 252-byte path, a 32-bit size, and 64-byte-aligned data. */
enum PackedFileConstants {
    PACKED_FILE_PATH_BYTES = 252,
    PACKED_FILE_HEADER_BYTES = 256,
    PACKED_FILE_DATA_ALIGNMENT = 64
};
/* Fixed request queue: each entry owns a 128-byte path copy. */
enum FileRequestLimits {
    FILE_REQUEST_CAPACITY = 256,
    FILE_REQUEST_PATH_BYTES = 128
};
#endif
