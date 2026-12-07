/* 40 functions from 0x02126F50 to 0x02127E74 (main), found by ds-decomp. */
#include "common.h"
static inline void init_playback_02127ad0(u8 *obj) {
    *(s16 *)(obj + 0x46) = 0;
    obj[0x6c] = 1;
    *(s32 *)(obj + 0x54) = 0;
    *(s32 *)(obj + 0x58) = 0;
    *(s32 *)(obj + 0x5c) = 0;
    *(s16 *)(obj + 0x60) = 0;
    *(s32 *)(obj + 0x64) = 0;
    *(s16 *)(obj + 0x68) = 0;
    *(s16 *)(obj + 0x6a) = 0;
    obj[0x6d] = 1;
    obj[0x72] = 0;
    *(s32 *)(obj + 0x88) = 0;

}

extern void func_0212a9f4(void);
extern void func_0212a9f8(void);

extern u8 data_0215665c[60];
extern void *func_02127dec(void *, s32);
extern void *func_02127a9c(void *, void *, s32);
extern void *func_02127ad0(void *, void *, s32);
extern void func_02127e58(void *);
extern void func_0212c3b0(void *);
extern void func_021277f4();
extern void func_02126c20(void *);
extern void func_02127600(void *);
extern u8 data_021565f0[52];
extern u8 data_02156624[56];
extern void (*data_02173428[])(void *);
extern void func_02127e74(void *);

extern void func_02127600(void *);
extern double func_0201e690(double);
extern double func_0201e518(double);
extern double func_0201dea0(double);
extern double func_0201e69c(double);
extern double func_0201e6b4(double);
extern double func_0201e6c0(double, double);

#pragma push
#pragma optimization_level 4

#pragma pop

extern void func_0212789c();
extern void func_02126c20(void *);
extern u8 data_021565f0[52];
extern u8 data_02156624[56];

extern void func_02139bbc(void *);
extern void func_021278d8();
extern void func_02127988();
extern void func_02127904(void *, u32, s32);
extern void func_021279b4(void *, u32, s32);
extern void func_0212824c(void *);

extern void func_0212879c(void *);
extern void func_021287d0(void *);

extern s32 func_021282cc(void *);
extern void func_021284bc(void *, s32);

extern s32 func_02128530(void *);

extern void func_0212869c(void *);

extern u8 data_02145040[];
extern u8 data_02156698[48];
extern void func_0212bda8(void *);
extern void func_02132bf8(void *, s32, void *);
extern void func_02128880();

extern void *func_02013858(void *, const void *, s32);

extern void func_02127828(void *, void *, s32, s32);
extern void func_021278c0(void *, void *);

#pragma push
#pragma optimization_level 4

#pragma optimization_level 2

/* Start ADXT filename playback between the platform's entry and exit hooks. */
void func_0212789c(void *player, void *filename) {
    func_0212a9f4();
    func_021278c0(player, filename);
    func_0212a9f8();
}

extern void func_02127904(void *, u32, s32);
extern void func_021279b4(void *, u32, s32);
extern s32 func_02136b08(u32, s32);
extern void func_0212a9e8(void);
extern void func_02128030();
extern u8 data_021566c8[44];
extern u8 data_021566f4[44];
void func_021278c0(void *arg0, void *arg1) {
    func_02127828(arg0, arg1, 0, 0xfffff);
}

/* Start ADX playback from memory between the library entry and exit hooks. */
void func_021278d8(player, bufferAddress, bufferSize)
void *player;
u32 bufferAddress, bufferSize;
{
    func_0212a9f4();
    func_02127904(player, bufferAddress, bufferSize);
    func_0212a9f8();
}

/* Start ADX playback from a memory buffer by attaching a new stream junction. */
void func_02127904(void *player, u32 bufferAddress, s32 bufferSize) {
    s32 stream;
    if (player == NULL || bufferAddress == 0 || bufferSize < 0) {
        func_0212bda8(data_021566c8);
        return;
    }
    func_0212824c(player);
    func_0212a9dc();
    stream = func_02136b08(bufferAddress, bufferSize);
    if (stream == 0) {
        func_0212a9e8();
        func_0212bda8(data_021566f4);
        return;
    }
    *(u8 *)((u8 *)player + ADX_PLAYER_SOURCE_KIND) = ADX_SOURCE_MEMORY;
    func_02128030(player, stream);
    func_02128880(player, 0);
    func_0212a9e8();
}

/* Start an AFS archive entry from memory between the ADX entry and exit hooks. */
void func_02127988(player, archiveAddress, fileIndex)
void *player;
u32 archiveAddress, fileIndex;
{
    func_0212a9f4();
    func_021279b4(player, archiveAddress, fileIndex);
    func_0212a9f8();
}

extern u8 data_02156720[], data_0215674c[];
/* Start ADX playback from an indexed file in a memory-resident AFS archive. */
void func_021279b4(void *player, u32 archiveAddress, s32 fileIndex) {
    s32 bigEndianWord, fileCount, fileOffset, stream;
    if (player == 0 || archiveAddress == 0 || fileIndex < 0) {
        func_0212bda8(data_02156720);
        return;
    }
    func_0212824c(player);
    bigEndianWord = *(s32 *)(archiveAddress + ADX_AFS_FILE_COUNT);
    fileCount = ((bigEndianWord >> 24) & 255) | ((bigEndianWord >> 8) & 0xff00) | ((bigEndianWord << 8) & 0xff0000) | (bigEndianWord << 24);
    if (fileIndex >= fileCount) return;
    if (fileIndex < 0) return;
    func_0212a9dc();
    bigEndianWord = *(s32 *)(archiveAddress + fileIndex * ADX_AFS_ENTRY_SIZE + ADX_AFS_DIRECTORY);
    fileOffset = ((bigEndianWord >> 24) & 255) | ((bigEndianWord >> 8) & 0xff00) | ((bigEndianWord << 8) & 0xff0000) | (bigEndianWord << 24);
    stream = func_02136b08(archiveAddress + fileOffset, ADX_MEMORY_SJ_CAPACITY);
    if (stream == 0) {
        func_0212a9e8();
        func_0212bda8(data_0215674c);
        return;
    }
    *((u8 *)player + ADX_PLAYER_SOURCE_KIND) = ADX_SOURCE_MEMORY;
    func_02128030(player, stream);
    func_02128880(player, 0);
    func_0212a9e8();
}

/* Create an ADX player in the supplied work buffer between the library's entry and exit hooks. */
void *func_02127a9c(void *channelCount, void *workBuffer, s32 workBufferSize) {
    void *player;
    func_0212a9f4();
    player = func_02127ad0(channelCount, workBuffer, workBufferSize);
    func_0212a9f8();
    return player;
}

extern u8 data_02156780[40];
extern u8 data_02173ad4[784];
extern u8 data_021567a8[44];
extern u8 data_021567d4[48];
extern void func_02013878(void *, s32, s32);
extern void *func_0213737c(void *, s32, s32);
extern void *func_0212d9cc(void *, s32);
extern void *func_0212c660(void *, s32, void *);
extern void *func_0212eaec(void *, s32, void *);
extern void *func_0212e5e4(void *);
extern void func_0212e5f4(void *, void *);
extern void func_021288a4(void *);
extern void func_02128578(void *, s32);
#pragma push
#pragma optimization_level 3
#pragma opt_schedule off
extern f32 func_0201f884(s32);
extern f32 func_020201f4(f32, f32);
extern s32 func_0201ff0c(f32);
#pragma optimization_level 4
