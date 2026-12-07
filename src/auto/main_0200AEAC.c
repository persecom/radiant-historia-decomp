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

/* Dispatch queued archive requests until an asynchronous or synchronous request takes over. */
void func_0200aeac(u8 *request) {
    u8 *archive;
    u8 *currentRequest;
    s32 activateArchive;
    u8 *noRequest;
    currentRequest = request;
    archive = *(u8 **)(currentRequest + FS_FILE_ARCHIVE_OFFSET);
    if (currentRequest == NULL) {
        return;
    }
    noRequest = NULL;
    activateArchive = 1;
    for (;;) {
        u32 interruptState = func_02008128();
        u32 flags = *(u32 *)(currentRequest + FS_FILE_FLAGS_OFFSET);
        flags |= FS_FILE_OPERATING;
        *(u32 *)(currentRequest + FS_FILE_FLAGS_OFFSET) = flags;
        if (flags & FS_FILE_SYNC) {
            func_02006560(currentRequest + FS_FILE_WAIT_QUEUE_OFFSET);
            currentRequest = noRequest;
        }
        func_0200813c(interruptState);
        if (currentRequest == NULL) {
            return;
        }
        if (func_0200a980(currentRequest, (*(u32 *)(currentRequest + FS_FILE_FLAGS_OFFSET) >> FS_FILE_COMMAND_SHIFT) & FS_FILE_COMMAND_MASK) == FS_RESULT_ASYNC) {
            return;
        }
        currentRequest = (u8 *)func_0200ad00(archive, activateArchive);
        if (currentRequest == NULL) {
            return;
        }
    }
}

/* Wait for a synchronous archive request, execute it when selected, then dispatch the next request. */
void func_0200af30(u8 *file) {
    u32 interruptState = func_02008128();
    while (!(*(u32 *)(file + FS_FILE_FLAGS_OFFSET) & FS_FILE_OPERATING) && (*(u32 *)(file + FS_FILE_FLAGS_OFFSET) & 1)) {
        func_02006510(file + FS_FILE_WAIT_QUEUE_OFFSET);
    }
    func_0200813c(interruptState);
    if (!(*(u32 *)(file + FS_FILE_FLAGS_OFFSET) & FS_FILE_OPERATING)) {
        return;
    }
    u8 *archive = *(u8 **)(file + FS_FILE_ARCHIVE_OFFSET);
    func_0200a884(file, func_0200a980(file, (*(volatile u32 *)(file + FS_FILE_FLAGS_OFFSET) >> FS_FILE_COMMAND_SHIFT) & FS_FILE_COMMAND_MASK));
    s32 nextRequest = func_0200ad00(archive, 1);
    if (nextRequest == 0) {
        return;
    }
    func_0200aeac((void *)nextRequest);
}

/* Queue an archive command and optionally wait for its synchronous completion. */
s32 func_0200afb4(void *fileHandle,s32 command,s32 synchronous) {
u8 *file=fileHandle;
u8 *archive;
u32 interruptState;
u32 zero=0;
s32 success=zero;
archive=*(u8 **)(file+FS_FILE_ARCHIVE_OFFSET);
u32 busy=(*(u32 *)(file+FS_FILE_FLAGS_OFFSET)&1)?1:success;
u8 *nextFile;
if(busy) func_02008414();
if(!archive){*(s32 *)(file+FS_FILE_RESULT_OFFSET)=6; return 0;}
*(s32 *)(file+FS_FILE_RESULT_OFFSET)=2;
*(u32 *)(file+FS_FILE_FLAGS_OFFSET)=(*(u32 *)(file+FS_FILE_FLAGS_OFFSET)&~0xff00)|(command<<8);
*(u32 *)(file+FS_FILE_FLAGS_OFFSET)|=1;
*(u32 *)file=zero;
if(synchronous) *(u32 *)(file+FS_FILE_FLAGS_OFFSET)|=FS_FILE_SYNC;
interruptState=func_02008128();
if(*(u32 *)(archive+FS_ARCHIVE_FLAGS_OFFSET)&FS_ARCHIVE_UNLOADING) func_0200a884(file,3);
else {
u8 **tail=(u8 **)(archive+FS_ARCHIVE_QUEUE_OFFSET);
while(*tail) tail=(u8 **)*tail;
*tail=file;
}
zero=0;
if(*(u8 **)(archive+FS_ARCHIVE_QUEUE_OFFSET)==file && !(*(u32 *)(archive+FS_ARCHIVE_FLAGS_OFFSET)&FS_ARCHIVE_RUNNING)) zero=1;
func_0200813c(interruptState);
if(*(s32 *)(file+FS_FILE_RESULT_OFFSET)!=3) {
nextFile=(u8 *)func_0200ad00(archive,zero);
if(synchronous) {
func_0200af30(file);
success=1;
if(*(s32 *)(file+FS_FILE_RESULT_OFFSET)!=0) success=0;
} else {
if(nextFile) func_0200aeac(nextFile);
success=1;
}
}
return success;
}

u8 *func_0200b0ec(u8 *name, s8 *nameLength) {
    /* Find a registered archive by name; nameLength carries the byte count in the existing ABI. */
    u32 interruptState = func_02008128();
    u8 *archive = data_0215ed68;
    u32 notRegistered = 0;
    u32 registered = 1;
    while (archive != NULL) {
        u32 isRegistered = (*(u32 *)(archive + FS_ARCHIVE_FLAGS_OFFSET) & ARCHIVE_NAME_LOOKUP_REGISTERED) ? registered : notRegistered;
        if (isRegistered != 0) {
            s32 archiveName = (s32)func_0200b6b8(archive);
            if (func_020124a8(archiveName, name, nameLength) == 0 && nameLength[archiveName] == 0) {
                break;
            }
        }
        archive = *(u8 **)(archive + ARCHIVE_NAME_LOOKUP_NEXT);
    }
    func_0200813c(interruptState);
    return archive;
}

extern s8 data_0215ee78[0x104];
extern u8 *func_0200b2ac(const char *, u32 *, u8 *);
extern void func_02012244(void *, void *, s32);
extern s32 func_0200afb4(void *, s32, s32);
/* Change the current archive directory, resolving its directory ID when supported. */
s32 func_0200b178(const char *directoryPath) {
    s32 success = 0;
    u8 normalizedPath[0x104];
    u8 file[0x48];
    u32 findDirectoryArgs[4];
    u32 directoryId = 0;
    u8 *archive;

    archive = func_0200b2ac(directoryPath, &directoryId, normalizedPath);
    if (archive != NULL) {
        *(u8 **)((u8 *)&data_0215ed68 + 4) = archive;
        *(u16 *)((u8 *)&data_0215ed68 + 8) = 0;
        *(u16 *)((u8 *)&data_0215ed68 + 0xa) = 0;
        *(u32 *)((u8 *)&data_0215ed68 + 0xc) = 0;
        func_02012244(data_0215ee78, normalizedPath, 0x104);
        if (*(u32 *)(*(u8 **)(archive + 0x24) + 0x10) != 0) {
            func_0200b888((u32 *)file);
            *(u8 **)(file + 8) = archive;
            *(u32 **)(file + 0x10) = findDirectoryArgs;
            findDirectoryArgs[0] = directoryId;
            findDirectoryArgs[1] = (u32)normalizedPath;
            findDirectoryArgs[3] = 1;
            if (func_0200afb4(file, 4, 1) != 0) {
                *(u16 *)((u8 *)&data_0215ed68 + 8) = findDirectoryArgs[2];
                func_02012244(data_0215ee78, normalizedPath, 0x104);
            }
        }
        success = 1;
    }
    return success;
}

/* Copy a bounded string, terminate it, and flag any source characters that did not fit. */
s32 func_0200b24c(char *destination, s32 destinationCapacity, const char *source, s32 sourceLength, s32 *truncated) {
    s32 copiedLength;
    s32 copyLimit = (destinationCapacity - 1 < sourceLength) ? (destinationCapacity - 1) : sourceLength;
    for (copiedLength = 0; copiedLength < copyLimit && source[copiedLength] != '\0'; copiedLength++) {
        destination[copiedLength] = source[copiedLength];
    }
    if (copiedLength < sourceLength && source[copiedLength] != '\0') {
        *truncated = 1;
    }
    destination[copiedLength] = '\0';
    return copiedLength;
}

s32 func_0200b24c(char *dst, s32 dst_len, const char *src, s32 src_len, s32 *truncated);
u8 *func_0200b0ec(u8 *arg0, s8 *arg1);
/* Resolve an archive and directory ID while normalizing relative, dot, and Shift-JIS path components. */
u8 *func_0200b2ac(const char *path, u32 *directoryIdOut, u8 *normalizedPath)
{
  u32 currentArchive = *((u32 *) (((u8 *) (&data_0215ed68)) + 4));
  s32 outputLength = 0;
  u32 *directoryOut = directoryIdOut;
  const char *cursor = path;
  u8 *output = normalizedPath;
  s32 truncated = 0;
  s32 one = 1;
  s32 zero = 0;
  u8 *archive;
  u8 prefixByte;
  short componentByte;
  s32 prefixLength;
  s32 prefixTrailByte;
  if (currentArchive == 0)
  {
    *((u8 **) (((u8 *) (&data_0215ed68)) + 4)) = data_0215ed68;
    *((u16 *) (((u8 *) (&data_0215ed68)) + 8)) = 0;
    *((u32 *) (((u8 *) (&data_0215ed68)) + 0xc)) = 0;
    *((u16 *) (((u8 *) (&data_0215ed68)) + 0xa)) = 0;
    data_0215ee78[0] = 0;
  }
  prefixByte = *cursor;
  if ((prefixByte == '/') || (prefixByte == '\\'))
  {
    archive = *((u8 **) (((u8 *) (&data_0215ed68)) + 4));
    cursor += 1;
    if (directoryIdOut != 0)
    {
      *directoryIdOut = zero;
    }
  }
  else
  {
    prefixLength = 0;
    for (;;)
    {
      prefixByte = cursor[prefixLength];
      if (((prefixByte == 0) || (prefixByte == '/')) || (prefixByte == '\\'))
      {
        archive = *((u8 **) (((u8 *) (&data_0215ed68)) + 4));
        if (directoryOut != 0)
        {
          *directoryOut = *((u16 *) (((u8 *) (&data_0215ed68)) + 8));
        }
        if (((output != 0) && ((*((u16 *) (((u8 *) (&data_0215ed68)) + 8))) == 0)) && (data_0215ee78[0] != 0))
        {
          outputLength += func_0200b24c(output, FILE_PATH_CAPACITY, data_0215ee78, FILE_PATH_CAPACITY, &truncated);
          outputLength += func_0200b24c(output + outputLength, FILE_PATH_CAPACITY - outputLength, data_02145c00, 1, &truncated);
        }
        break;
      }
      if (prefixByte == ':')
      {
        archive = (u8 *) func_0200b0ec((u8 *) cursor, (s8 *) prefixLength);
        prefixByte = *(cursor += prefixLength + 1);
        if ((prefixByte == '/') || (prefixByte == '\\'))
        {
          cursor += 1;
        }
        if (directoryOut != 0)
        {
          *directoryOut = zero;
        }
        break;
      }
      prefixTrailByte = (((u32) ((prefixByte ^ 0x20) - 0xa1)) < 0x3c) ? (one) : (zero);
      prefixLength = (prefixLength + 1) + prefixTrailByte;
    }

  }
  if (output != 0)
  {
    s32 componentStep = 1;
    s32 componentLength = 0;
    s32 isSeparator;
    s32 hasTrailByte;
    s8 character;
    if (truncated == 0)
    {
      for (;;)
      {
        character = cursor[componentLength];
        componentByte = character;
        if (componentByte != 0)
        {
          isSeparator = componentStep;
          if ((((u8) character) != '/') && (((u8) character) != '\\'))
          {
            isSeparator = zero;
          }
          if (isSeparator != 0)
          {
            goto component_end;
          }
          hasTrailByte = zero;
          if (((u32) ((((u8) componentByte) ^ 0x20) - 0xa1)) < 0x3c)
          {
            s8 trailByte = cursor[componentLength + 1];
            if ((trailByte != 0x7f) && (((u8) (trailByte - 0x40)) <= 0xbc))
            {
              hasTrailByte = componentStep;
            }
          }
          componentLength += (hasTrailByte != 0) ? (2) : (componentStep);
          goto check_truncation;
        }
        component_end:
        if (componentLength != 0)
        {
          if ((componentLength == 1) && (cursor[0] == '.'))
          {
            goto advance_component;
          }
          if (((componentLength == 2) && (cursor[0] == '.')) && (cursor[1] == '.'))
          {
            if (outputLength > 0)
            {
              outputLength--;
            }
            outputLength = func_0200b810(output, outputLength) + 1;
            goto advance_component;
          }
          outputLength += func_0200b24c(output + outputLength, FILE_PATH_CAPACITY - outputLength, cursor, componentLength, &truncated);
          if (character != 0)
          {
            outputLength += func_0200b24c(output + outputLength, FILE_PATH_CAPACITY - outputLength, data_02145c00, 1, &truncated);
          }
        }

        advance_component:
        if (componentByte == 0)
        {
          break;
        }

        cursor += componentLength + 1;
        componentLength = zero;
        check_truncation:
        if (truncated != 0)
        {
          break;
        }

      }

    }
    output[outputLength] = 0;
    func_0200b844(output);
  }
  if (truncated != 0)
  {
    archive = 0;
  }
  return archive;
}

void func_0200b594(u8 *file) {
    /* Clear an FSFile work area and reset its request flags and command word. */
    u32 zero = 0;
    u8 *fileWork = file;
    func_02008f74(file, zero, FS_FILE_WORK_BYTES);
    *(u32 *)(fileWork + FS_FILE_ARGUMENTS_OFFSET) = zero;
    *(u32 *)(fileWork + FS_FILE_FLAGS_OFFSET) = zero;
}

#pragma optimization_level 4
