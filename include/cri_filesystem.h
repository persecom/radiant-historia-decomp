#ifndef CRI_FILESYSTEM_H
#define CRI_FILESYSTEM_H
/* CVFS separates a device prefix from a path in 298-byte buffers. */
enum CvFsConstants { CVFS_PATH_BUFFER_BYTES = 0x12a };
typedef s32 (*CvFsOpenCallback)(s8 *path, s32 openMode, s32 openOptions);
#endif
