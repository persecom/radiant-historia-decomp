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

/* Copy a null-terminated string and return the destination start. */
char *func_02012210(char *destination, const char *source) {
    char *destinationStart = destination;
    while (*source != 0) {
        *destination++ = *source++;
    }
    *destination = 0;
    return destinationStart;
}

int func_02012348(const char *);
/* Copy a terminated string within capacity and return the full source length. */
int func_02012244(char *destination, const char *source, int capacity) {
    u32 destinationAlignment = (u32)destination & 3;
    u32 sourceAlignment = (u32)source & 3;
    const char *sourceCursor = source;
    int length = 0;
    if ((destinationAlignment ^ sourceAlignment) == 0) {
        if (destinationAlignment != 0) {
            while (length + destinationAlignment < 4 && length < capacity - 1) {
                destination[length] = *sourceCursor;
                if (*sourceCursor == 0) goto done;
                sourceCursor++; length++;
            }
        }
        while (length < capacity - 4) {
            u32 word = *(const u32 *)(source + length);
            u32 byteLowBits = 0x7f7f7f7f;
            u32 zeroByteTest = (word & byteLowBits) + byteLowBits;
            zeroByteTest |= word;
            zeroByteTest |= byteLowBits;
            if (~zeroByteTest) break;
            *(u32 *)(destination + length) = word;
            length += 4;
        }
        sourceCursor = source + length;
    }
    while (length < capacity - 1) {
        destination[length] = *sourceCursor;
        if (*sourceCursor == 0) goto done;
        length++; sourceCursor++;
    }
done:
    if (length >= capacity - 1 && capacity > 0) destination[length] = 0;
    if (*sourceCursor) length += func_02012348(sourceCursor);
    return length;
}

/* Return the string length, scanning aligned words for zero bytes. */
int func_02012348(const char *string) {
    register u32 length = 0;
    const u32 *wordCursor;
    u32 byteLowBits = 0x7f7f7f7f;
    if (((u32)string & 3) != 0) {
        do {
            if (string[length] == 0) return length;
            length++;
        } while (((u32)(string + length) & 3) != 0);
    }
    wordCursor = (const u32 *)(string + length);
    for (;;) {
        u32 word = *wordCursor;
        u32 zeroByteTest = (word & byteLowBits) + byteLowBits;
        zeroByteTest |= word;
        zeroByteTest |= byteLowBits;
        u32 zeroByteBits = ~zeroByteTest;
        if (zeroByteBits == 0) { wordCursor++; length += 4; } else break;
    }
    if (string[length] == 0) goto done;
    do { length++; } while (string[length] != 0);
done:
    return length;
}

char *func_020123cc(char *destination, const char *source) {
    /* Append the source string and return the original destination pointer. */
    func_02012210(destination + func_02012348(destination), source);
    return destination;
}

#pragma optimization_level 3
