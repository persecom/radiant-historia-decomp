/* 13 functions from 0x0211DDAC to 0x0211EA84 (main), found by ds-decomp. */
#include "common.h"
#include "sbc_render.h"
typedef struct {u32 x,y;} Pair_0211e3ec;
extern u8 data_02170464[];
extern const u32 data_02144f08[];
extern u8 data_021701fc[];
extern void *data_02170460;

extern void func_02008e24(u32, void *, u32);
extern void func_02008e68(void *, u32, u32);
extern u32 data_02155f54[];
extern u32 data_02155f48[];
extern u32 data_02155f60[];
extern void func_0211de7c(void *, void *);

extern void (*data_02156070[])(void *, u32);
extern void (*data_02155f80[])(void *);
extern void (*data_02155f90[])(void *);

extern void func_021205ec(u32, void *, u32);

#pragma push
#pragma opt_lifetimes off

#pragma push
#pragma optimization_level 2

#pragma pop

void func_0211e860(u8 *arg0, u32 arg1) {
u32 flags=*(u32 *)(arg0+8);u8 *p;u8 idx;u8 *tbl;u8 *node;
if(flags&0x200)goto advance;
p=*(u8 **)arg0;idx=p[1];
if(flags&1)goto parse;
if(!(flags&8))goto parse;
if(idx==arg0[0xad])goto advance;
parse:
tbl=*(u8 **)(arg0+0xd8);
if(tbl!=NULL){
u8 *dict=tbl+4;u32 *entry;
if(dict!=NULL && idx<tbl[5]){
u16 off=*(u16 *)(tbl+10);
u16 size=*(u16 *)(dict+off);
entry=(u32 *)(dict+off+4+size*idx);
}else entry=NULL;
if(entry!=NULL){node=tbl+*entry;goto got_node;}
}
node=NULL;
got_node:
((void (*)(void *,u32,void *,u32))data_02155f80[*(u16 *)node])(arg0,arg1,node,idx);
advance:
*(u8 **)arg0+=2;
}

extern void func_02120534(void *, u32);
/* Submit a shape's display list with the configured SBC callback stages. */
void func_0211e910(u8 *state, u32 unused, u8 *shape) {
    u32 timing = *(void **)(state + SBC_SHAPE_CALLBACK) != NULL ? state[SBC_SHAPE_CALLBACK_TIMING] : 0;
    u32 handled;
    (void)unused;
    if (timing == SBC_CALLBACK_BEFORE) {
        *(u32 *)(state + 8) &= ~SBC_STATE_CALLBACK_HANDLED;
        (*(void (**)(void *))(state + SBC_SHAPE_CALLBACK))(state);
        timing = *(void **)(state + SBC_SHAPE_CALLBACK) != NULL ? state[SBC_SHAPE_CALLBACK_TIMING] : 0;
        handled = *(u32 *)(state + 8) & SBC_STATE_CALLBACK_HANDLED;
    } else {
        handled = 0;
    }
    if (!handled) {
        if (!(*(u32 *)(state + 8) & SBC_SUPPRESS_GEOMETRY)) {
            func_02120534(shape + *(u32 *)(shape + SBC_SHAPE_DISPLAY_LIST_OFFSET), *(u32 *)(shape + SBC_SHAPE_DISPLAY_LIST_SIZE));
        }
    }
    if (timing == SBC_CALLBACK_MIDDLE) {
        *(u32 *)(state + 8) &= ~SBC_STATE_CALLBACK_HANDLED;
        (*(void (**)(void *))(state + SBC_SHAPE_CALLBACK))(state);
        timing = *(void **)(state + SBC_SHAPE_CALLBACK) != NULL ? state[SBC_SHAPE_CALLBACK_TIMING] : 0;
    }
    if (timing == SBC_CALLBACK_AFTER) {
        *(u32 *)(state + 8) &= ~SBC_STATE_CALLBACK_HANDLED;
        (*(void (**)(void *))(state + SBC_SHAPE_CALLBACK))(state);
    }
}

void func_0211e9e4(u8 *arg0, u32 arg1) {
    u32 flags = *(u32 *)(arg0 + 8);
    if (!(flags & 0x200) && (flags & 1) && !(flags & 2)) {
        u8 *base = *(u8 **)arg0;
        u8 index = base[1];
        u8 *dict = *(u8 **)(arg0 + 0xdc);
        u8 *node;
        if (dict != NULL) {
            u32 *entry;
            if (dict != NULL && index < *(u8 *)(dict + 1)) {
                u16 off = *(u16 *)(dict + 6);
                u16 size = *(u16 *)(dict + off);
                entry = (u32 *)(dict + off + 4 + size * index);
            } else {
                entry = NULL;
            }
            if (entry != NULL) {
                node = dict + *entry;
                goto got_node;
            }
        }
        node = NULL;
got_node:
        ((void (*)(u8 *, u32, u8 *, u8))data_02155f90[*(u16 *)node])(arg0, arg1, node, index);
    }
    *(u8 **)arg0 += 2;
}

