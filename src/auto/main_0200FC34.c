/* 36 functions from 0x0200F244 to 0x020101F8 (main), found by ds-decomp. */
#include "common.h"
#include "card_rom_read.h"

extern u32 data_0215f0a0[4];
extern void func_0200fa74(void *, s32);
extern u8 data_0215f120[1312];
extern void func_02006df4(void);
extern void func_02006e00(u32, u32);
extern s32 func_02006638(void *, s32);
extern void func_020065c8(void *);
extern u32 data_0213ea64[];
extern void func_02006d58(void);
extern void func_02006da8(u32, u32);
extern void func_02006d8c(u32, u32);
extern void func_02006de8(void);
extern void func_0200fddc(u8 *);
extern s32 func_0200fca4(void (*)(void *), s32);
extern u16 func_020081e0(void);
extern u32 func_02008128(void);
extern void func_0200813c(u32);
extern void func_02006510(void *);
extern void func_02006560(void *);
extern s32 func_0200fd64(u8 *, s32, u32, u32);
extern s32 func_02005da4(u16);
extern void func_0200851c(void *, s32);
extern void func_02007e58(void *, s32, s32, void *, void *);
extern u32 data_0215f078[10];
u32 func_0200f684(u32);
s32 func_0200f6ec(void);
s32 func_0200f728(s32 *);

extern u32 data_0215f760[];
void func_02009008(void *, void *, u32);
s32 func_0200fbc0(void);
void func_0200fd18(void);
void func_020062d8(void *, void (*)(void), u32, void *, u32, u32);
void func_0200fbe8(void);
void func_02010dc8(void);
void func_02010e4c(void);
void func_0200f974(u32);

extern void func_02008414(void);
extern void func_02008460(void *);
extern void func_02007e44(void *);
extern s32 func_0200f83c(u16 *);
extern void func_0200f7e4(u8 *);
extern void func_02008474(void *, s32, s32, s32);
extern void func_02005d88(void);
extern void func_0200faec(u32, s32);
extern s32 func_020106ac(void);
extern void func_020106a0(void);

extern s32 func_0200a6e4(s32, s32, s32);
s32 func_0200f6fc(s32 arg0);

extern void func_0200fa74(void *, s32);

#pragma optimization_level 2

#pragma optimization_level 4

extern u8 data_0215f0c0[];
typedef struct Link { void *unused; void *arg; void (*cb)(void *, u32, u32); } Link;
extern Link *data_0215f640;
extern u32 data_0215f660[];
extern u32 data_0215d058[];
extern void func_02008e68(s32, void *, s32);
extern void func_02006dc4(void *, s32);
extern void func_0200a674(s32, void *);
extern void func_0200fedc(u32, u32, u32);

#pragma opt_lifetimes off
void func_0200fc34(s32 event, s32 detail) {
    /* Dispatch card events with interrupts disabled, allowing listeners to unlink themselves. */
    u32 interruptState = func_02008128();
    CardEventListener **previousLink = (CardEventListener **)&data_0215f660[-CARD_EVENT_HEAD_WORDS_BEFORE_TRANSFER_BUFFER];
    CardEventListener *listener = *(CardEventListener **)&data_0215f640;
    while (listener != NULL) {
        CardEventCallback callback = listener->callback;
        if (callback != NULL) {
            callback(listener->argument, event, detail);
        }
        {
            CardEventListener *current = *previousLink;
            if (current == listener) {
                previousLink = (CardEventListener **)current;
            }
        }
        listener = *previousLink;
    }
    func_0200813c(interruptState);
}
