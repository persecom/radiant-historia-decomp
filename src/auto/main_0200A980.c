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

/* Dispatch an archive operation with its packed arguments, then finish or wait for the request. */
s32 func_0200a980(void *request,s32 command){
    u8 *file=request,*archive=*(u8 **)(file+FS_FILE_ARCHIVE_OFFSET);
    void **procedures=*(void ***)(archive+FS_ARCHIVE_PROCEDURES_OFFSET);
    s32 result;
    if((u32)command>=FS_COMMAND_COUNT){
        result=FS_RESULT_UNSUPPORTED;
        goto finish;
    }
    if(procedures[command]==0){
        result=FS_RESULT_UNSUPPORTED;
        goto finish;
    }
    {
        switch(command){
            case 0: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,void *,u32,void *))procedures[0])(archive,file,*(u32 *)args,args+4);
                break;
            }
            case 1: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,void *,u32,void *))procedures[1])(archive,file,*(u32 *)args,args+4);
                break;
            }
            case 2: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,void *,u32,u32))procedures[2])(archive,file,*(u32 *)args,*(u32 *)(args+4));
                break;
            }
            case 3: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,void *,u32))procedures[3])(archive,file,*(u32 *)args);
                break;
            }
            case 4: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,u32,u32,void *,u32))procedures[4])(archive,*(u32 *)args,*(u32 *)(args+4),args+8,*(u32 *)(args+12));
                break;
            }
            case 5: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,void *,u32,u32,void *))procedures[5])(archive,file,*(u32 *)args,*(u32 *)(args+4),args+8);
                break;
            }
            case 6: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,void *,u32,u32))procedures[6])(archive,file,*(u32 *)args,*(u32 *)(args+4));
                break;
            }
            case 7: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,void *,u32,u32,void *))procedures[7])(archive,file,*(u32 *)(args+4),*(u32 *)(args+8),args);
                break;
            }
            case 8: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,void *))procedures[8])(archive,file);
                break;
            }
            case 9: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                ((void (*)(void *))procedures[9])(archive);
                return 0;
            }
            case 10: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                ((void (*)(void *))procedures[10])(archive);
                return 0;
            }
            case 11: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                ((void (*)(void *))procedures[11])(archive);
                return 0;
            }
            case 12: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                ((void (*)(void *))procedures[12])(archive);
                return 0;
            }
            case 13: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,void *,u32,u32,u32))procedures[13])(archive,file,*(u32 *)args,*(u32 *)(args+4),*(u32 *)(args+8));
                break;
            }
            case 14: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,void *,void *,u32))procedures[14])(archive,file,args,*(u32 *)(args+4));
                break;
            }
            case 15: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,void *,void *))procedures[15])(archive,file,args);
                break;
            }
            case 16: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,void *,void *))procedures[16])(archive,file,args);
                break;
            }
            case 17: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                ((void (*)(void *))procedures[17])(archive);
                return 0;
            }
            case 18: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                ((void (*)(void *))procedures[18])(archive);
                return 0;
            }
            case 19: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,void *))procedures[19])(archive,args);
                break;
            }
            case 20: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,u32,u32,u32))procedures[20])(archive,*(u32 *)args,*(u32 *)(args+4),*(u32 *)(args+8));
                break;
            }
            case 21: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,u32,u32))procedures[21])(archive,*(u32 *)args,*(u32 *)(args+4));
                break;
            }
            case 22: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,u32,u32,u32,u32))procedures[22])(archive,*(u32 *)args,*(u32 *)(args+4),*(u32 *)(args+8),*(u32 *)(args+12));
                break;
            }
            case 23: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,u32,u32,u32))procedures[23])(archive,*(u32 *)args,*(u32 *)(args+4),*(u32 *)(args+8));
                break;
            }
            case 24: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,u32,u32,u32))procedures[24])(archive,*(u32 *)args,*(u32 *)(args+4),*(u32 *)(args+8));
                break;
            }
            case 25: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,u32,u32,u32))procedures[25])(archive,*(u32 *)args,*(u32 *)(args+4),*(u32 *)(args+8));
                break;
            }
            case 26: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,u32,u32))procedures[26])(archive,*(u32 *)args,*(u32 *)(args+4));
                break;
            }
            case 27: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,u32,u32,u32,u32))procedures[27])(archive,*(u32 *)args,*(u32 *)(args+4),*(u32 *)(args+8),*(u32 *)(args+12));
                break;
            }
            case 28: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,u32))procedures[28])(archive,*(u32 *)args);
                break;
            }
            case 30: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,void *))procedures[30])(archive,file);
                break;
            }
            case 31: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,void *,u32))procedures[31])(archive,file,*(u32 *)args);
                break;
            }
            case 32: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,void *,u32,u32,u32))procedures[32])(archive,file,*(u32 *)args,*(u32 *)(args+4),*(u32 *)(args+8));
                break;
            }
            case 33: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,void *))procedures[33])(archive,file);
                break;
            }
            case 34: {
                u8 *args=*(u8 **)(file+FS_FILE_ARGUMENTS_OFFSET);
                result=((s32 (*)(void *,void *,u32,u32))procedures[34])(archive,file,*(u32 *)args,*(u32 *)(args+4));
                break;
            }
            default:result=FS_RESULT_UNSUPPORTED;
            break;
        }
    }
    finish:
    if(func_0200a85c(command)==0){
        if(*(u32 *)(file+FS_FILE_FLAGS_OFFSET)&FS_FILE_SYNC)result=func_0200a928(file,result);
        else if(result!=FS_RESULT_ASYNC)func_0200a884(file,result);
    }
    return result;
}
