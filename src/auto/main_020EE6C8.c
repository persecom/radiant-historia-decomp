/* 8 functions from 0x020EE098 to 0x020EEEA4 (main), found by ds-decomp. */
#include "common.h"

extern u8 *data_02160aec;
extern u32 data_02155c3c;
extern char data_02151cd0[];
extern u8 *data_02160204;
extern void func_020eec70(void);
extern void *func_0210c594(u32, u32);
extern void func_021091b4(void);
extern void func_0210ca6c(u32, u32);
extern void *func_021092d8(char *);
extern s32 func_02092ab0(void *, s32);
extern s32 func_02092994(void *, s32);
extern void func_021093b0(void *);
extern void func_020e95ec(void *);
extern void func_020e965c(u8 *, u8 *);
extern char *func_0210eb98(const char *, ...);
extern void *func_02109b14(const char *, s32);
extern char data_02151ce0[], data_02151cf4[];
extern void func_021167ac(void *, s32);
extern void func_020eedc8(void);
extern void func_020eedcc(void);
extern void func_02009150(void *, void *);
extern u8 data_02151c8c[20];
extern void func_0210eb80(u8 *);
extern void linked_list_remove(u8 *, u8 *);
extern void func_0210c5dc(u8 *);
extern void func_020e9620(u8 *);
extern void func_020eed30(s32);
extern void func_020f1e2c(void);
extern void func_0210dae0(u8 *);
extern void func_0210db10(u8 *);
extern void func_020eeea4(void);
extern char data_02151ca0[];
extern char data_02151ca4[];
extern char data_02151cb8[];
extern char data_02151ccc[];
extern s32 func_0210cc54(const char *);
extern s32 func_0210cd90(s32);
extern void *func_0210c518(u32, void *);
extern void func_02008e68(s32, void *, s32);
extern void func_02005e80(char *, const char *, ...);
extern s32 func_0210e7f0(char *, void *);
extern s32 func_0210e848(char *, void *);
extern void func_021167f0(void *, void *);

u8 *func_020ee52c(s32 arg0);
#pragma push
#pragma optimization_level 3
#pragma opt_loop_invariants off

#pragma pop

extern void func_0210c094(void *, void *, void *, void *);

extern s32 func_020ee098(void);
#pragma push
#pragma opt_lifetimes off

#pragma push
#pragma opt_lifetimes off
void func_020ee6c8(u32 arg0) {
    char name[0x30];
    struct {u32 low:8;u32 size:24;} header;
    u8 *decoded, *packed;
    u8 *src, *dst;
    s32 zero = 0;
    void *file = 0;
    s32 width;
    s32 y, x, j, k;
    s32 height = zero;
    func_020eec70();
    data_02160aec=func_0210c594(0x58d3c,data_02155c3c);
    func_021091b4();
    func_020ee574();
    *(s16 *)(data_02160aec+0x58d36)=zero;
    *(s16 *)(data_02160aec+0x58d38)=zero;
    *(u16 *)(data_02160aec+12)=arg0;
    if(arg0) {
        func_021167ac(data_02160aec,zero);
        func_0210ca6c((u32)data_02151cd0,(u32)func_020ee098);
        func_02005e80(name,data_02151ce0);
        file=func_021092d8(name);
        if(func_02092ab0(file,(u16)arg0)!=0x400) {
            *(s16 *)(data_02160aec+0x58d36)=func_02092994(file,zero);
            width=*(s16 *)(data_02160aec+0x58d36);
            *(s16 *)(data_02160aec+0x58d38)=func_02092994(file,zero);
            height=*(s16 *)(data_02160aec+0x58d38);
        }
        if(data_02160204[0x139]==1) {
            width=*(s16 *)(data_02160aec+0x58d36);
            height=*(s16 *)(data_02160aec+0x58d38);
            *(s16 *)(data_02160aec+0x58d36)=128;
            *(s16 *)(data_02160aec+0x58d38)=128;
            if(width>128 || height>128) {
                *(s16 *)(data_02160aec+0x58d36)=width;
                *(s16 *)(data_02160aec+0x58d38)=height;
            }
        }
        if(file) func_021093b0(file);
        func_020e95ec(data_02160aec+0x58bf4);
        func_020e965c(data_02160aec+0x58bf4,data_02160aec+0x58c20);
        *(u32 *)(data_02160aec+0x58c2c)=0x1f00c0;
        packed=func_02109b14(func_0210eb98(data_02151cf4,arg0),zero);
        func_021091b4();
        header.size=*(u32 *)packed>>8;
        decoded=func_0210c594(header.size,data_02155c3c);
        func_021091b4();
        func_02009150(packed,decoded);
        func_021091b4();
        if(decoded) {
            src=decoded;
            dst=data_02160aec+0xbc8;
            for(y=zero;y<height;y++) {
                for(x=zero;x<width;x++) {
                    if(y<*(s16 *)(data_02160aec+0x58d38) && x<*(s16 *)(data_02160aec+0x58d36)) {
                        if(src[0]!=32) dst[0]=src[0]-64; else dst[0]=255;
                        if(src[1]!=32) dst[2]=src[1]-65; else dst[2]=0;
                        dst[3]=0; dst[4]=0;
                        if(src[2]!=32) {dst[3]=src[2]-32;dst[4]=src[2]-32;}
                        if(src[3]!=32) dst[1]=src[3]-64; else dst[1]=255;
                        if(src[4]!=32) dst[5]=src[4]-32; else dst[5]=255;
                        if(src[5]>=97 && src[5]<=122) {dst[6]=src[5]-96;dst[7]=99;}
                        else if(src[5]>=65 && src[5]<=90) {dst[6]=0;dst[7]=src[5]-64;}
                        else {dst[6]=0;dst[7]=99;}
                        src+=6;
                    } else {dst[0]=255;dst[1]=255;dst[3]=0;}
                    dst+=12;
                }
                if(data_02160204[0x139]==1 && width<*(s16 *)(data_02160aec+0x58d36)) {
                    for(j=zero;j<*(s16 *)(data_02160aec+0x58d36)-width;j++) {
                        dst[0]=255;dst[1]=255;dst[3]=0;dst+=12;
                    }
                }
                src+=2;
            }
            if(data_02160204[0x139]==1 && height<*(s16 *)(data_02160aec+0x58d38)) {
                for(j=zero;j<*(s16 *)(data_02160aec+0x58d38)-height;j++) {
                    for(k=zero;k<*(s16 *)(data_02160aec+0x58d36);k++) {
                        dst[0]=255;dst[1]=255;dst[3]=0;dst+=12;
                    }
                }
            }
            if(decoded) func_0210c5dc(decoded);
            func_021091b4();
        }
        if(packed) func_0210c5dc(packed);
        func_021091b4();
        ((void (*)(s32,s32,s32,s32))func_020eedc8)(0,0,*(s16 *)(data_02160aec+0x58d36)-1,*(s16 *)(data_02160aec+0x58d38)-1);
        func_021091b4();
        func_020eedcc();
        func_021091b4();
        *(s16 *)(data_02160aec+0x58bd8)=0x7fff;
    } else {
        dst=data_02160aec+0xbc8;
        for(x=zero;x<0x4000;x++) {*(s8 *)(dst+0)=-1;*(s8 *)(dst+1)=-1;dst[3]=0;dst+=12;}
    }
}
#pragma pop
