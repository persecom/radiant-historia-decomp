/* 71 functions from 0x0212D7BC to 0x0212E764 (main), found by ds-decomp. */
#include "common.h"
#include "svm_callbacks.h"
#include "buffered_read_state.h"

extern u32 data_021744d8[];
extern u32 data_02174524[0x100];
extern u8 data_02174608[];
extern void func_021384b0(void);
extern void func_021384c0(void);
extern void func_0212ea7c(void);
extern void func_020065c8(u32);
extern void func_02006510(s32);

extern void func_021333b0(void);
extern void func_0212e5a0(void);
extern void func_0212e5ac(void);
extern void func_0212e4b4(void);
extern void func_0212e528(void);
extern void func_0212e204(void *);
extern void func_0212da40(void *);
extern void func_0212dd4c(void *);
extern void func_0212db74(void *);
extern void func_0212dabc(void *, u32, u32, u32, u64);
extern void func_0212db44(s8 *);
extern void func_02013878(void *, s32, u32);
extern s32 func_0212d9f8(void *, void *);
extern void func_0212d7bc(void *, s32, s32, s32, s32);
extern void func_0212dce4(void *);
extern void func_0212dd00(void *);
extern s32 func_0212dc40(void *, s32);

typedef struct UnkStruct_0212dc58 {
    u8 unk00;
    u8 unk01;
    u8 unk02;
    u8 unk03;
    u8 unk04[0x14];
    s32 unk18;
    u8 unk1c[0xc];
    s32 unk28;
    s32 unk2c;
    u8 unk30[8];
    s32 unk38;
    u8 unk3c[0xf];
    u8 unk4b;
    u8 unk4c[4];
    s32 unk50;
} UnkStruct_0212dc58;
extern void func_0212e57c(void);
extern void func_0212e588(void);
extern void func_0212db90(void *);
extern void func_0212db28(void *);
extern void func_0212bfa4(void);
extern void func_020066e0(s32);
extern s32 func_0212dc0c(s8 *);
extern void func_0212dd68(void *);
extern s32 func_0212dcb8(void *);
extern void func_0212dc58(void *);
extern void func_0212de14(void *, s32);
extern void func_0212dde4(void *, u32, u32);
extern s32 data_02173ab8[];
extern s32 data_02156d74[];
extern s32 data_021740d8[];
extern s32 data_021740e4[];
extern u8 data_021740f0[10][0x64];
typedef s32 (*UnkFn_0212d7bc)(void *, s32);
void func_0212d7bc(void *readerPtr, s32 file, s32 startSector, s32 byteCount, s32 destinationPtr) {
    /* Initialize a buffered reader and derive its sector count and destination capacity. */
    void *destination = (void *)destinationPtr;
    u8 *reader = readerPtr;
    s32 capacity;
    func_0212e57c();
    reader[BUFFERED_READ_STATE] = 1;
    reader[BUFFERED_READ_IO_PENDING] = 0;
    *(void **)(reader + BUFFERED_READ_DESTINATION) = destination;
    *(u32 *)(reader + BUFFERED_READ_FILE) = file;
    *(u32 *)(reader + BUFFERED_READ_START_SECTOR) = startSector;
    *(s64 *)(reader + BUFFERED_READ_TOTAL_BYTES) = byteCount;
    *(u32 *)(reader + BUFFERED_READ_TOTAL_SECTORS) = (byteCount / BUFFERED_READ_SECTOR_SIZE) + ((byteCount % BUFFERED_READ_SECTOR_SIZE) > 0);
    *(u32 *)(reader + BUFFERED_READ_MAX_BATCH) = 0x40;
    *(u32 *)(reader + BUFFERED_READ_COMPLETED_SECTORS) = 0;
    *(u32 *)(reader + BUFFERED_READ_LIMIT) = BUFFERED_READ_NO_LIMIT;
    *(u32 *)(reader + BUFFERED_READ_NOTIFY_SECTOR) = (byteCount / BUFFERED_READ_SECTOR_SIZE) + ((byteCount % BUFFERED_READ_SECTOR_SIZE) > 0);
    if (*(void **)(reader + BUFFERED_READ_DESTINATION) != NULL) {
        capacity = ((UnkFn_0212d7bc)((u32 **)destination)[0][9])(destination, 0) + ((UnkFn_0212d7bc)((u32 **)destination)[0][9])(destination, 1);
        *(u32 *)(reader + BUFFERED_READ_CAPACITY) = capacity;
        *(u32 *)(reader + BUFFERED_READ_BUFFER_REQUEST) = capacity;
        *(u32 *)(reader + BUFFERED_READ_MIN_FREE) = capacity;
    }
    reader[BUFFERED_READ_PAUSED] = 0;
    reader[BUFFERED_READ_ALLOCATED] = 1;
    func_0212e588();
}

void *func_0212d89c(s32 file, s32 startSector, s32 byteCount, s32 destinationPtr) {
    /* Initialize the first free reader in pool kind 1, or return NULL when that pool is full. */
    u8 *reader = NULL;
    s32 readerIndex;
    for (readerIndex = 0; readerIndex < data_02156d74[2]; readerIndex++) {
        reader = data_021740f0[data_021740d8[4] + readerIndex];
        if ((s8)reader[BUFFERED_READ_ALLOCATED] == 0) {
            break;
        }
    }
    if (readerIndex == data_02156d74[2]) {
        return NULL;
    }
    func_0212d7bc(reader, file, startSector, byteCount, destinationPtr);
    reader[BUFFERED_READ_POOL_KIND] = 1;
    return reader;
}

void *func_0212d938(s32 file, s32 startSector, s32 byteCount, s32 destinationPtr) {
    /* Initialize the first free buffered reader in pool kind 0, or return NULL if full. */
    u8 *reader = NULL;
    s32 readerIndex;
    for (readerIndex = 0; readerIndex < data_02156d74[0]; readerIndex++) {
        reader = data_021740f0[data_02156d74[1] + readerIndex];
        if ((s8)reader[BUFFERED_READ_ALLOCATED] == 0) {
            break;
        }
    }
    if (readerIndex == data_02156d74[0]) {
        return NULL;
    }
    func_0212d7bc(reader, file, startSector, byteCount, destinationPtr);
    reader[BUFFERED_READ_POOL_KIND] = 0;
    return reader;
}

/* Allocate a buffered reader for the destination from the selected pool, between entry and exit hooks. */
s32 func_0212d9cc(void *destination, void *poolSelector) {
    s32 reader;
    func_0212e5a0();
    reader = func_0212d9f8(destination, poolSelector);
    func_0212e5ac();
    return reader;
}

/* Allocate an empty reader for the destination from the selected reader pool. */
s32 func_0212d9f8(void *destination, void *poolSelector) {
    if ((s32)poolSelector < BUFFERED_READ_POOL_SELECTOR_BOUNDARY) {
        return (s32)func_0212d89c(0, 0, 0, (s32)destination);
    }
    return (s32)func_0212d938(0, 0, 0, (s32)destination);
}

void func_0212da24(void *arg0) {
    func_0212e5a0();
    func_0212da40(arg0);
    func_0212e5ac();
}

void func_0212da40(void *reader) {
    /* Stop and close the reader, then clear its pooled storage for reuse. */
    if (reader == NULL) {
        return;
    }
    func_0212dd4c(reader);
    func_0212db74(reader);
    *(u8 *)reader = 0;
    func_02013878(reader, 0, BUFFERED_READ_STORAGE_SIZE);
}

/* Queue a buffered file open between middleware hooks (both are stubs in this build). */
void func_0212da70(void *reader, u32 filename, u32 openMode, u32 startSector, u64 byteCount) {
    func_0212e5a0();
    func_0212dabc(reader, filename, openMode, startSector, byteCount);
    func_0212e5ac();
}

void func_0212dabc(void *reader, u32 filename, u32 openMode, u32 startSector, u64 byteCount) {
    /* Queue a buffered file open with its starting sector and rounded-up sector count. */
    func_0212e57c();
    *(u32 *)((u8 *)reader + BUFFERED_READ_START_SECTOR) = startSector;
    *(u64 *)((u8 *)reader + BUFFERED_READ_TOTAL_BYTES) = byteCount;
    *(u32 *)((u8 *)reader + BUFFERED_READ_TOTAL_SECTORS) = (u32)(((s64)byteCount + (BUFFERED_READ_SECTOR_SIZE - 1)) / BUFFERED_READ_SECTOR_SIZE);
    *(u32 *)((u8 *)reader + BUFFERED_READ_FILENAME) = filename;
    *(u32 *)((u8 *)reader + BUFFERED_READ_OPEN_MODE) = openMode;
    *(u8 *)((u8 *)reader + BUFFERED_READ_OPEN_REQUESTED) = 1;
    func_0212e588();
}

void func_0212db28(void *arg0) {
    func_0212e5a0();
    func_0212db44(arg0);
    func_0212e5ac();
}

void func_0212db44(s8 *reader) {
    /* Stop transfers, request closure of an open file, and cancel a queued open. */
    func_0212dce4(reader);
    func_0212e57c();
    if (reader[BUFFERED_READ_OPENED] == 1) {
        reader[BUFFERED_READ_CLOSE_REQUESTED] = 1;
    }
    reader[BUFFERED_READ_OPEN_REQUESTED] = 0;
    func_0212e588();
}

void func_0212db74(void *arg0) {
    func_0212e5a0();
    func_0212db90(arg0);
    func_0212e5ac();
}

/* Stop outstanding reader work and service ADX until the file has closed. */
void func_0212db90(void *readerPtr) {
    s8 *reader = (s8 *)readerPtr;
    func_0212dd4c(reader);
    func_0212db28(reader);
    for (;;) {
        if (reader[BUFFERED_READ_OPENED] == 0 && reader[BUFFERED_READ_CLOSE_REQUESTED] == 0) {
            break;
        }
        func_0212bfa4();
        if (data_02173ab8[0] != 0) {
            func_020066e0(1);
        }
    }
}

/* Query the buffered reader's transfer state between library entry and exit hooks. */
s32 func_0212dbe8(s8 *reader) {
    s32 transferState;
    func_0212e5a0();
    transferState = func_0212dc0c(reader);
    func_0212e5ac();
    return transferState;
}

s32 func_0212dc0c(s8 *arg0) {
    return arg0[1];
}

/* Set the reader's notification sector, clamped to its total sectors, between entry and exit hooks. */
s32 func_0212dc14(void *reader, void *notificationSector) {
    s32 clampedSector;
    func_0212e5a0();
    clampedSector = func_0212dc40(reader, (s32)notificationSector);
    func_0212e5ac();
    return clampedSector;
}

s32 func_0212dc40(void *arg0, s32 arg1) {
    s32 max = *(s32 *)((u8 *)arg0 + 0x18);
    *(s32 *)((u8 *)arg0 + 0x5c) = arg1;
    if (arg1 > max) {
        *(s32 *)((u8 *)arg0 + 0x5c) = max;
    }
    return *(s32 *)((u8 *)arg0 + 0x5c);
}

/* Restart transfer accounting, completing immediately when there are no sectors to read. */
void func_0212dc58(void *readerStorage) {
    BufferedReadRestartState *reader = readerStorage;
    if (reader->totalSectors == 0) {
        reader->completedBytes = 0;
        reader->retryCount = 0;
        reader->state = BUFFERED_TRANSFER_COMPLETE;
    } else {
        reader->completedBytes = 0;
        reader->retryCount = 0;
        reader->state = BUFFERED_TRANSFER_READING;
    }
    reader->ioPending = 0;
    reader->pendingBuffer = 0;
    reader->pendingBytes = 0;
    reader->resetPending = 1;
}

/* Restart buffered reading without a read limit between library entry and exit hooks. */
s32 func_0212dc94(void *reader) {
    s32 result;
    func_0212e5a0();
    result = func_0212dcb8(reader);
    func_0212e5ac();
    return result;
}

/* Restart the buffered reader and remove its sector transfer limit. */
s32 func_0212dcb8(void *reader) {
    func_0212e57c();
    func_0212dc58(reader);
    *(u32 *)((u8 *)reader + BUFFERED_READ_LIMIT) = BUFFERED_READ_NO_LIMIT;
    func_0212e588();
    return 1;
}

void func_0212dce4(void *arg0) {
    func_0212e5a0();
    func_0212dd00(arg0);
    func_0212e5ac();
}

/* Request a stop after pending I/O, or immediately return an inactive reader to idle. */
void func_0212dd00(void *readerPtr) {
    s8 *reader = (s8 *)readerPtr;
    func_0212e57c();
    if (reader[BUFFERED_READ_STATE] == 2 && reader[BUFFERED_READ_IO_PENDING] == 1) {
        reader[BUFFERED_READ_STOPPED] = 1;
        if (reader[BUFFERED_READ_RESET_PENDING] == 1) {
            reader[BUFFERED_READ_RESET_PENDING] = 0;
        }
    } else {
        reader[BUFFERED_READ_STATE] = 1;
    }
    func_0212e588();
}

void func_0212dd4c(void *arg0) {
    func_0212e5a0();
    func_0212dd68(arg0);
    func_0212e5ac();
}

/* Stop the buffered reader and service ADX until it is idle with no pending buffer. */
void func_0212dd68(void *readerPtr) {
    s8 *reader = (s8 *)readerPtr;
    func_0212dce4(reader);
    for (;;) {
        if (reader[BUFFERED_READ_STATE] == 1 && *(u32 *)(reader + BUFFERED_READ_PENDING_BUFFER) == 0) {
            break;
        }
        func_0212bfa4();
        if (data_02173ab8[0] != 0) {
            func_020066e0(1);
        }
    }
}

/* Set the sector-boundary callback and its context between API hooks. */
void func_0212ddb8(void *reader, u32 callback, u32 callbackContext) {
    func_0212e5a0();
    func_0212dde4(reader, callback, callbackContext);
    func_0212e5ac();
}

void func_0212dde4(void *arg0, u32 arg1, u32 arg2) {
    *(u32 *)((u8 *)arg0 + 0x3c) = arg1;
    *(u32 *)((u8 *)arg0 + 0x40) = arg2;
}

void func_0212ddf0(void *reader, void *notifySector) {
    /* Select the callback sector between API hooks; a negative value selects the final sector. */
    func_0212e5a0();
    func_0212de14(reader, notifySector);
    func_0212e5ac();
}

void func_0212de14(void *arg0, s32 arg1) {
    s32 v = arg1;
    if (v < 0) {
        v = *(s32 *)((u8 *)arg0 + 0x18);
    }
    *(s32 *)((u8 *)arg0 + 0x34) = v;
}

void func_0212de24(void) {
    data_021740d8[0]++;
}

extern void func_02133300(void *,s32,s32);
extern void func_02137f80(void *,s32,void *,void *);
extern s32 func_0213363c(void *);
extern s32 func_02133358(void *,s32,void *);
/* Complete buffered sector reads, publish filled buffers, and issue the next bounded request or retry. */
void func_0212de3c(void *readerState) {
    s8 *reader=readerState;
    void *destination=*(void **)(reader+BUFFERED_READ_DESTINATION);
    s32 zero=0;
    s32 fileStatus=func_021333e8(*(void **)(reader+BUFFERED_READ_FILE));
    s32 completedBuffer[2],unusedBuffer[2],availableBuffer[2];
    s32 sectorCount,totalSectors;
    func_0212e57c();
    if(reader[2]==1) {
        if(fileStatus==1) {
            reader[2]=zero;
            func_0212e588();
            sectorCount=*(s32 *)(reader+BUFFERED_READ_PENDING_SECTORS);
            func_02137f80(reader+BUFFERED_READ_PENDING_BUFFER,sectorCount<<11,completedBuffer,unusedBuffer);
            ((void (*)(void *,s32,void *))(*(u32 **)destination)[8])(destination,1,completedBuffer);
            ((void (*)(void *,s32,void *))(*(u32 **)destination)[7])(destination,zero,unusedBuffer);
            *(s32 *)(reader+BUFFERED_READ_COMPLETED_BYTES)+=sectorCount<<11;
            *(s32 *)(reader+BUFFERED_READ_PENDING_BUFFER)=zero;
            *(s32 *)(reader+BUFFERED_READ_PENDING_BYTES)=zero;
            *(s32 *)(reader+BUFFERED_READ_COMPLETED_SECTORS)+=*(s32 *)(reader+BUFFERED_READ_PENDING_SECTORS);
            totalSectors=*(s32 *)(reader+BUFFERED_READ_TOTAL_SECTORS);
            if(*(s32 *)(reader+BUFFERED_READ_COMPLETED_SECTORS)==*(s32 *)(reader+BUFFERED_READ_NOTIFY_SECTOR)) {
                void (*onBoundary)(void *)=*(void (**)(void *))(reader+BUFFERED_READ_CALLBACK);
                if(onBoundary) onBoundary(*(void **)(reader+BUFFERED_READ_CALLBACK_CONTEXT));
            }
            if(*(s32 *)(reader+BUFFERED_READ_COMPLETED_SECTORS)>=totalSectors) reader[1]=3;
            else if(*(u32 *)(reader+BUFFERED_READ_LIMIT)<=(*(u32 *)(reader+BUFFERED_READ_COMPLETED_BYTES)>>11) && *(u32 *)(reader+BUFFERED_READ_LIMIT)<BUFFERED_READ_NO_LIMIT) reader[1]=3;
            *(s32 *)(reader+BUFFERED_READ_RETRY_COUNT)=0;
        }
        else if(fileStatus==3) {
            reader[2]=zero;
            func_0212e588();
            ((void (*)(void *,s32,void *))(*(u32 **)destination)[7])(destination,zero,reader+BUFFERED_READ_PENDING_BUFFER);
            *(s32 *)(reader+BUFFERED_READ_PENDING_BUFFER)=zero;
            *(s32 *)(reader+BUFFERED_READ_PENDING_BYTES)=zero;
            if(func_0213363c(*(void **)(reader+BUFFERED_READ_FILE))==0) reader[1]=4;
            else if(data_021740d8[1]>=0 && *(s32 *)(reader+BUFFERED_READ_RETRY_COUNT)>=data_021740d8[1]) reader[1]=4;
            else if(*(s32 *)(reader+BUFFERED_READ_RETRY_COUNT)<0x7fffffff) ++*(s32 *)(reader+BUFFERED_READ_RETRY_COUNT);
        }
        else func_0212e588();
    }
    else func_0212e588();
    zero=0;
    if(reader[1]==4)return;
    func_0212e57c();
    if(reader[2]==0) {
        reader[2]=1;
        *(s32 *)(reader+BUFFERED_READ_PENDING_BUFFER)=zero;
        *(s32 *)(reader+BUFFERED_READ_PENDING_BYTES)=zero;
        func_0212e588();
        if(reader[BUFFERED_READ_PAUSED]==1 || reader[BUFFERED_READ_STOPPED]==1) {
            reader[2]=zero;
            return;
        }
        if(*(s32 *)(reader+BUFFERED_READ_TOTAL_SECTORS)==0) {
            reader[2]=zero;
            *(s32 *)(reader+BUFFERED_READ_PENDING_SECTORS)=zero;
            reader[1]=3;
            return;
        }
        if(!destination || !*(void **)destination) {
            reader[2]=zero;
            func_0212de24();
            return;
        }
        sectorCount=((s32 (*)(void *,s32))(*(u32 **)destination)[9])(destination,zero);
        if(*(s32 *)(reader+BUFFERED_READ_CAPACITY)-sectorCount>=*(s32 *)(reader+BUFFERED_READ_MIN_FREE)) {
            reader[2]=zero;
            return;
        }
        ((void (*)(void *,s32,s32,void *))(*(u32 **)destination)[6])(destination,zero,*(s32 *)(reader+BUFFERED_READ_BUFFER_REQUEST),availableBuffer);
        sectorCount=availableBuffer[1]/BUFFERED_READ_SECTOR_SIZE;
        if(*(s32 *)(reader+BUFFERED_READ_NOTIFY_SECTOR)-*(s32 *)(reader+BUFFERED_READ_COMPLETED_SECTORS)<=sectorCount) sectorCount=*(s32 *)(reader+BUFFERED_READ_NOTIFY_SECTOR)-*(s32 *)(reader+BUFFERED_READ_COMPLETED_SECTORS);
        if(sectorCount>=*(s32 *)(reader+BUFFERED_READ_TOTAL_SECTORS)-*(s32 *)(reader+BUFFERED_READ_COMPLETED_SECTORS)) sectorCount=*(s32 *)(reader+BUFFERED_READ_TOTAL_SECTORS)-*(s32 *)(reader+BUFFERED_READ_COMPLETED_SECTORS);
        if(sectorCount>=*(s32 *)(reader+BUFFERED_READ_MAX_BATCH)) sectorCount=*(s32 *)(reader+BUFFERED_READ_MAX_BATCH);
        func_02133300(*(void **)(reader+BUFFERED_READ_FILE),*(s32 *)(reader+BUFFERED_READ_START_SECTOR)+*(s32 *)(reader+BUFFERED_READ_COMPLETED_SECTORS),0);
        if(*(s32 *)(reader+BUFFERED_READ_LIMIT)!=BUFFERED_READ_NO_LIMIT) {
            s32 remainingSectors=*(s32 *)(reader+BUFFERED_READ_LIMIT)-*(s32 *)(reader+BUFFERED_READ_COMPLETED_BYTES)/BUFFERED_READ_SECTOR_SIZE;
            if(sectorCount>=remainingSectors)sectorCount=remainingSectors;
        }
        *(s32 *)(reader+BUFFERED_READ_PENDING_SECTORS)=func_02133358(*(void **)(reader+BUFFERED_READ_FILE),sectorCount,(void *)availableBuffer[0]);
        *(s32 *)(reader+BUFFERED_READ_PENDING_BUFFER)=availableBuffer[0];
        *(s32 *)(reader+BUFFERED_READ_PENDING_BYTES)=availableBuffer[1];
        if(*(s32 *)(reader+BUFFERED_READ_PENDING_SECTORS)>0)return;
        ((void (*)(void *,s32,void *))(*(u32 **)destination)[7])(destination,zero,reader+BUFFERED_READ_PENDING_BUFFER);
        *(s32 *)(reader+BUFFERED_READ_PENDING_BUFFER)=zero;
        *(s32 *)(reader+BUFFERED_READ_PENDING_BYTES)=zero;
        reader[2]=zero;
        if(func_021333e8(*(void **)(reader+BUFFERED_READ_FILE))!=3)return;
        if(func_0213363c(*(void **)(reader+BUFFERED_READ_FILE))==0) {
            reader[1]=4;
            return;
        }
        if(data_021740d8[1]>=0 && *(s32 *)(reader+BUFFERED_READ_RETRY_COUNT)>=data_021740d8[1]) {
            reader[1]=4;
            return;
        }
        if(*(s32 *)(reader+BUFFERED_READ_RETRY_COUNT)<0x7fffffff) ++*(s32 *)(reader+BUFFERED_READ_RETRY_COUNT);
    }
    else func_0212e588();
}

extern char data_02156d80[];
extern char data_02156dac[];
extern void func_02133258(void *);
extern void *func_02132fa4(void *, s32, s32);
extern void func_0212be08(const char *, ...);
extern s32 func_02133500(void *);
extern s32 func_02133440(void *);
extern void func_02133300(void *, s32, s32);
extern s32 func_021332a8(void *);
extern s32 func_021333e8(void *);
extern void func_0212de3c(void *);
/* Process stream-file open/close requests, clamp the read range, and advance buffered reads. */
void func_0212e204(void *readerState) {
    s8 *reader = (s8 *)readerState;
    s32 openedThisTick;

    if (reader[BUFFERED_READ_IO_PENDING] != 0) {
        goto end;
    }

    if (reader[BUFFERED_READ_STOPPED] == 1) {
        reader[BUFFERED_READ_STOPPED] = 0;
        if (reader[BUFFERED_READ_RESET_PENDING] == 0) {
            reader[BUFFERED_READ_STATE] = 1;
        }
    }

    if (reader[BUFFERED_READ_CLOSE_REQUESTED] == 1) {
        void *file = *(void **)(reader + BUFFERED_READ_FILE);
        if (file != NULL) {
            *(void **)(reader + BUFFERED_READ_FILE) = NULL;
            func_02133258(file);
        }
        func_0212e57c();
        reader[BUFFERED_READ_CLOSE_REQUESTED] = 0;
        reader[BUFFERED_READ_OPENED] = 0;
        func_0212e588();
    }

    func_0212e57c();
    openedThisTick = 0;
    if (reader[BUFFERED_READ_OPEN_REQUESTED] == 1) {
        if (reader[BUFFERED_READ_OPEN_REQUESTED] == 1 && reader[BUFFERED_READ_CLOSE_REQUESTED] == 1) {
            return;
        }
        if (reader[BUFFERED_READ_OPENED] == 0) {
            openedThisTick = 1;
            reader[BUFFERED_READ_OPENED] = 1;
            func_0212e588();
            if (*(void **)(reader + BUFFERED_READ_FILE) == NULL) {
                void *file = func_02132fa4(*(void **)(reader + BUFFERED_READ_FILENAME), *(s32 *)(reader + BUFFERED_READ_OPEN_MODE), 0);
                *(void **)(reader + BUFFERED_READ_FILE) = file;
                if (file == NULL) {
                    func_0212be08(data_02156d80, *(void **)(reader + BUFFERED_READ_FILENAME));
                    reader[BUFFERED_READ_STATE] = 4;
                    reader[BUFFERED_READ_OPENED] = 0;
                    reader[BUFFERED_READ_OPEN_REQUESTED] = 0;
                    return;
                }
            }
        }
        if (reader[BUFFERED_READ_OPENED] == 1) {
            s64 fileSize;
            s32 fileSectors;
            if (openedThisTick == 0) {
                func_0212e588();
            }
            if (reader[BUFFERED_READ_OPEN_REQUESTED] == 1 && reader[BUFFERED_READ_CLOSE_REQUESTED] == 1) {
                return;
            }
            if (*(s32 *)(reader + BUFFERED_READ_OPEN_MODE) == 0) {
                fileSize = func_02133500(*(void **)(reader + BUFFERED_READ_FILE));
                if (fileSize < 0) {
                    fileSize = func_02133440(*(void **)(reader + BUFFERED_READ_FILENAME));
                }
                fileSectors = (fileSize + 0x7ff) / BUFFERED_READ_SECTOR_SIZE;
            } else {
                func_02133300(*(void **)(reader + BUFFERED_READ_FILE), 0, 2);
                fileSectors = func_021332a8(*(void **)(reader + BUFFERED_READ_FILE));
                fileSize = (s32)(fileSectors << 11);
                func_02133300(*(void **)(reader + BUFFERED_READ_FILE), 0, 0);
            }
            if (*(s64 *)(reader + BUFFERED_READ_TOTAL_BYTES) == BUFFERED_READ_UNKNOWN_SIZE) {
                *(s64 *)(reader + BUFFERED_READ_TOTAL_BYTES) = fileSize;
                *(s32 *)(reader + BUFFERED_READ_TOTAL_SECTORS) = fileSectors;
            }
            if (*(s32 *)(reader + BUFFERED_READ_START_SECTOR) > fileSectors) {
                *(s32 *)(reader + BUFFERED_READ_START_SECTOR) = fileSectors;
            }
            if (*(s32 *)(reader + BUFFERED_READ_TOTAL_SECTORS) + *(s32 *)(reader + BUFFERED_READ_START_SECTOR) > fileSectors) {
                s32 remainingSectors = fileSectors - *(s32 *)(reader + BUFFERED_READ_START_SECTOR);
                *(s32 *)(reader + BUFFERED_READ_TOTAL_SECTORS) = remainingSectors;
                *(s64 *)(reader + BUFFERED_READ_TOTAL_BYTES) = (s64)remainingSectors << 11;
            }
            func_0212dc14(reader, NULL);
            reader[BUFFERED_READ_OPEN_REQUESTED] = 0;
            if (func_021333e8(*(void **)(reader + BUFFERED_READ_FILE)) == 3) {
                void *file;
                func_0212be08(data_02156dac, *(void **)(reader + BUFFERED_READ_FILENAME));
                file = *(void **)(reader + BUFFERED_READ_FILE);
                if (file != NULL) {
                    *(void **)(reader + BUFFERED_READ_FILE) = NULL;
                    func_02133258(file);
                }
                reader[BUFFERED_READ_STATE] = 4;
                reader[BUFFERED_READ_OPENED] = 0;
                reader[BUFFERED_READ_OPEN_REQUESTED] = 0;
                return;
            }
        }
    } else {
        func_0212e588();
    }

    if (reader[BUFFERED_READ_RESET_PENDING] == 1) {
        reader[BUFFERED_READ_RESET_PENDING] = 0;
    }

end:
    if (reader[BUFFERED_READ_STATE] == 2 && reader[BUFFERED_READ_OPENED] == 1 && reader[BUFFERED_READ_OPEN_REQUESTED] == 0) {
        func_0212de3c(reader);
    }
}

void func_0212e4a0(void) {
    func_0212e5a0();
    func_0212e4b4();
    func_0212e5ac();
}

void func_0212e4b4(void) {
    /* Service allocated buffered readers while holding the pool's nonblocking lock. */
    s32 readerIndex;
    if (func_0212e594(data_021740e4) == 0) {
        return;
    }
    for (readerIndex = 0; readerIndex < BUFFERED_READ_POOL_COUNT; readerIndex++) {
        if ((s8)data_021740f0[readerIndex][BUFFERED_READ_ALLOCATED] == 1) {
            func_0212e204(&data_021740f0[readerIndex][BUFFERED_READ_ALLOCATED]);
        }
    }
    data_021740d8[BUFFERED_READ_POOL_LOCK_WORD] = 0;
}

void func_0212e514(void) {
    func_0212e5a0();
    func_0212e528();
    func_0212e5ac();
}

void func_0212e528(void) {
    func_021333b0();
}

void func_0212e534(void) {
}

extern s32 func_0212e56c(s32, s32, s32);
s32 func_0212e538(s32 readerAddress, s32 minFreeBytes, s32 bufferRequestBytes) {
    /* Set the reader's free-space threshold and buffer request size between synchronization hooks. */
    s32 result;
    func_0212e5a0();
    result = func_0212e56c(readerAddress, minFreeBytes, bufferRequestBytes);
    func_0212e5ac();
    return result;
}

s32 func_0212e56c(s32 arg0, s32 arg1, s32 arg2) {
    *(s32 *)((u8 *)arg0 + 0x20) = arg1;
    *(s32 *)((u8 *)arg0 + 0x1c) = arg2;
    return 1;
}

extern void func_0212a9dc(void);
void func_0212e57c(void) {
    func_0212a9dc();
}

extern void func_0212a9e8(void);
void func_0212e588(void) {
    func_0212a9e8();
}

extern void func_02138658(void);
s32 func_0212e594() {
    func_02138658();
}

extern void func_0212a9f4(void);
void func_0212e5a0(void) {
    func_0212a9f4();
}

extern void func_0212a9f8(void);
void func_0212e5ac(void) {
    func_0212a9f8();
}

void func_0212e5b8(void) {
}

void func_0212e5bc(void) {
}

void func_0212e5c0(void) {
}

void func_0212e5c4(void) {
}

void func_0212e5c8(void) {
}

void func_0212e5cc(void) {
}

void func_0212e5d0(void) {
}

s32 func_0212e5d4(void) {
    return 0;
}

void func_0212e5dc(void) {
}

void func_0212e5e0(void) {
}

void func_0212e5e4(void) {
}

void func_0212e5e8(void) {
}

void func_0212e5ec(void) {
}

void func_0212e5f0(void) {
}

void func_0212e5f4(void) {
}

void func_0212e5f8(void) {
}

void func_0212e5fc(void) {
}

void func_0212e600(void) {
}

void func_0212e604(void) {
}

void func_0212e608(void) {
}

void func_0212e60c(void) {
}

extern void func_0212c4c8(void);
void func_0212e610(void) {
    func_0212c4c8();
}

extern void func_0213807c(void);
void func_0212e61c(void) {
    func_0213807c();
}

extern void func_0213808c(void);
void func_0212e628(void) {
    func_0213808c();
}

void func_0212e634(void) {
    /* Disable interrupts on the outermost entry and increment the nesting depth. */
    if (data_021744d8[SVM_INTERRUPT_LOCK_DEPTH_WORD] == 0) {
        u16 savedInterruptEnable = *(volatile u16 *)SVM_INTERRUPT_IME_REGISTER;
        *(volatile u16 *)SVM_INTERRUPT_IME_REGISTER = 0;
        data_021744d8[SVM_INTERRUPT_SAVED_IME_WORD] = savedInterruptEnable;
    }
    data_021744d8[SVM_INTERRUPT_LOCK_DEPTH_WORD]++;
}

void func_0212e670(void) {
    /* Restore the saved interrupt enable state when the outermost SVM lock exits. */
    if (--data_021744d8[SVM_INTERRUPT_LOCK_DEPTH_WORD] == 0) {
        u32 savedInterruptEnable = ((volatile u32 *)data_021744d8)[SVM_INTERRUPT_SAVED_IME_WORD];
        (void)*(volatile u16 *)SVM_INTERRUPT_IME_REGISTER;
        *(volatile u16 *)SVM_INTERRUPT_IME_REGISTER = savedInterruptEnable;
    }
}

void func_0212e69c(void) {
    /* Service SVM callback groups 1 and 2 until shutdown, then signal completion. */
    while (data_02174524[SVM_SERVICE_RUNNING] == 1) {
        if (data_02174524[SVM_SECONDARY_STOPPED] == 1)
            func_020065c8(data_02174524[SVM_SERVICE_WAKE_THREAD]);
        else
            func_020065c8((u32)data_02174608);
        func_021384b0();
        func_021384c0();
        data_02174524[SVM_SERVICE_LOOP_COUNT]++;
        func_02006510(0);
    }
    func_0212ea7c();
}

extern u32 data_02174524[0x100];
extern u32 data_021744d8[];
extern u8 data_02174608[];
extern void func_021384b0(void);
extern void func_021384c0(void);
extern void func_0212ea7c(void);
extern void func_020065c8(u32);
extern void func_021384e0(void);
extern void func_02006510(s32);
/* Dispatch secondary SVM callbacks, wake the service thread, and sleep until resumed. */
void func_0212e70c(void) {
    while (data_02174524[SVM_SECONDARY_RUNNING] == 1) {
        func_020065c8(data_02174524[SVM_SERVICE_WAKE_THREAD]);
        func_021384e0();
        data_02174524[SVM_SECONDARY_LOOP_COUNT]++;
        func_02006510(0);
    }
    data_02174524[SVM_SECONDARY_STOPPED] = 1;
}

