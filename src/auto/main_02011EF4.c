/* 14 functions from 0x02011EF4 to 0x02012E3C (main), found by ds-decomp. */
#include "common.h"

extern s32 func_02012634(s32, const char *, char *);
extern int strlen(const char *);
extern int strcmp(const char *, const char *);
void func_02011ef4(u32 *ctx) {
u32 w[16]; u32 a,b,c,d,e,t,i,v;
for(i=0;i<16;i++){v=ctx[i+5]; w[i]=(v>>24)|((v>>8)&0xff00)|((v<<8)&0xff0000)|(v<<24);}
a=ctx[0];b=ctx[1];c=ctx[2];d=ctx[3];e=ctx[4];
for(i=0;i<16;i++) {t=((b&c)|(~b&d))+0x5a827999+e+w[i&15]+((a<<5)|(a>>27)); e=d;d=c;c=(b>>2)|(b<<30);b=a;a=t;}
for(i=16;i<20;i++) {v=w[(i-16)&15]^w[(i-14)&15]^w[(i-8)&15]^w[(i-3)&15]; w[i&15]=(v<<1)|(v>>31);t=((b&c)|(~b&d))+0x5a827999+e+w[i&15]+((a<<5)|(a>>27)); e=d;d=c;c=(b>>2)|(b<<30);b=a;a=t;}
for(i=20;i<40;i++) {v=w[(i-16)&15]^w[(i-14)&15]^w[(i-8)&15]^w[(i-3)&15]; w[i&15]=(v<<1)|(v>>31);t=(b^c^d)+0x6ed9eba1+e+w[i&15]+((a<<5)|(a>>27)); e=d;d=c;c=(b>>2)|(b<<30);b=a;a=t;}
for(i=40;i<60;i++) {v=w[(i-16)&15]^w[(i-14)&15]^w[(i-8)&15]^w[(i-3)&15]; w[i&15]=(v<<1)|(v>>31);t=((b&c)|(b&d)|(c&d))+0x8f1bbcdc+e+w[i&15]+((a<<5)|(a>>27)); e=d;d=c;c=(b>>2)|(b<<30);b=a;a=t;}
for(i=60;i<80;i++) {v=w[(i-16)&15]^w[(i-14)&15]^w[(i-8)&15]^w[(i-3)&15]; w[i&15]=(v<<1)|(v>>31);t=(b^c^d)+0xca62c1d6+e+w[i&15]+((a<<5)|(a>>27)); e=d;d=c;c=(b>>2)|(b<<30);b=a;a=t;}
ctx[0]+=a;ctx[1]+=b;ctx[2]+=c;ctx[3]+=d;ctx[4]+=e;
}

char *func_02012210(char *dst, const char *src) {
    char *p = dst;
    while (*src != 0) {
        *dst++ = *src++;
    }
    *dst = 0;
    return p;
}

int func_02012348(const char *);
int func_02012244(char *dst,const char *src,int n) {
 u32 align=(u32)dst&3;
 u32 other=(u32)src&3;
 const char *p=src;
 int i=0;
 if((align^other)==0) {
 if(align!=0) {
 while(i+align<4 && i<n-1) {
 dst[i]=*p;
 if(*p==0) goto done;
 p++; i++;
 }
 }
 while(i<n-4) {
 u32 word=*(const u32 *)(src+i);
 u32 mask=0x7f7f7f7f;
 u32 test=(word&mask)+mask;
 test|=word;
 test|=mask;
 if(~test) break;
 *(u32 *)(dst+i)=word;
 i+=4;
 }
 p=src+i;
 }
 while(i<n-1) {
 dst[i]=*p;
 if(*p==0) goto done;
 i++; p++;
 }
done:
 if(i>=n-1 && n>0) dst[i]=0;
 if(*p) i+=func_02012348(p);
 return i;
}

int func_02012348(const char *s) {
    register u32 i = 0;
    const u32 *p;
    u32 mask = 0x7f7f7f7f;
    if (((u32)s & 3) != 0) {
        do {
            if (s[i] == 0) return i;
            i++;
        } while (((u32)(s + i) & 3) != 0);
    }
    p = (const u32 *)(s + i);
    for (;;) {
        u32 w = *p;
        u32 t = (w & mask) + mask;
        t |= w;
        t |= mask;
        u32 z = ~t;
        if (z == 0) { p++; i += 4; } else break;
    }
    if (s[i] == 0) goto done;
    do { i++; } while (s[i] != 0);
done:
    return i;
}

char *func_020123cc(char *dst, const char *src) {
    func_02012210(dst + func_02012348(dst), src);
    return dst;
}

#pragma optimization_level 3
