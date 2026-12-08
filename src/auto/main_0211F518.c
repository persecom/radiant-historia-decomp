/* 7 functions from 0x0211F518 to 0x02120518 (main), found by ds-decomp. */
#include "common.h"
#include "texture_matrix_commands.h"
#include "sbc_render.h"
#include "sbc_billboard.h"
extern u32 data_02155f70[], data_02155f7c[];
extern u32 data_02155f74[], data_02155fa0[];
extern u8 data_021702dc[];
extern void *func_0211d7d4(void);
extern void func_021204a8(void);
extern s32 func_02002f3c(void *);
extern u8 data_021701fc[],data_02170248[],data_021702b8[];
extern void func_021206c8(s32, void *);

extern u8 data_02173164[12];
extern void func_02120500(void);
extern u8 data_02171864[];
extern u8 data_021718a4[];
extern void func_02008e68(u32, u32 *, u32, u32);
extern void func_02002bf4(void *);
extern void func_02002c10(void *);
extern void func_02002bd8(u32 *);
extern s32 func_02002f6c(void *);

typedef struct {
    s32 m0;
    s32 m4;
    s32 m8;
} DataStruct;
extern void func_021205ec(s32, void *, s32);
static inline u32 texcoord_0211fda4(s16 s,s16 t) {
return (u16)s|((u32)(u16)t<<16);
}
                                             static inline s32 texfixed_021200f4(s32 v) {
      s32 t = (v << 4) << 4;
      return t >> 16;
  }
static inline u32 texcoord_021200f4(s32 s, s32 t) {
    s32 y, x;
    y = texfixed_021200f4(t);
    x = texfixed_021200f4(s);
    return (u16)x | ((u32)(u16)y << 16);
}
static inline u8 *dict_entry_0211fda4(u8 *dict,u32 index) {
if(dict && index<dict[1]){
u16 offset=*(u16 *)(dict+6);
u16 unit=*(u16 *)(dict+offset);
return dict+offset+4+unit*index;
}
return 0;
}
static inline u8 *material_0211fda4(u8 *base,u32 index) {
if(base){u32 *entry=(u32 *)dict_entry_0211fda4(base+4,index);if(entry)return base+*entry;}
return 0;
}
extern void func_02008e50(void *, u32, u32);

extern void func_02120534(u32 *, u32);
static inline u32 TestMatrixCache(u8 *ctx,u32 idx) {
return *(u32 *)(ctx+(idx>>5)*4+0xcc)&(1u<<(idx&31));
}
static inline void SetMatrixCache(u8 *ctx,u32 idx) {
*(u32 *)(ctx+(idx>>5)*4+0xcc)|=1u<<(idx&31);
}
#pragma push
#pragma opt_propagation off
#pragma opt_loop_invariants off
void func_0211f518(u8 *arg0) {
    struct Ctx {
        u8 *src;
        u8 *obj;
        u8 pad[0xc4];
        volatile u32 flags[8];
    };
    struct Ctx *ctx = (struct Ctx *)arg0;
    long long weight;
    u8 *obj = ctx->obj;
    u8 *base = *(u8 **)(obj + 4);
    u8 *src = ctx->src;
    u32 count = src[2];
    s32 buf[21];
    u32 i;
    u8 *p;
    s32 *matrix;
    s32 *normal;

    weight = 0;
    base += *(s32 *)(base + 0x10);
    p = src + 3;
    ((void (*)(u32, void *, u32))func_02008e68)(0, buf, 0x54);
    func_021204a8();
    *(volatile u32 *)0x04000440 = 0;
    *(volatile u32 *)0x0400044c = 1;
    *(volatile u32 *)0x04000454 = 0;
    *(volatile u32 *)0x04000440 = 2;

    for (i = 0; i < count; i++) {
        u32 idx = p[1];
        u32 offset = (u16)idx * 100;
        u32 shift = idx >> 5;
        u32 bit = 1u << (idx & 31);
        u32 flag = ctx->flags[shift];
        u32 cached;
        s32 w;
        matrix = (s32 *)(data_02171864 + offset);
        cached = flag & bit;
        if (!cached) {
            ctx->flags[shift] |= bit;
            *(volatile u32 *)0x04000450 = p[0];
            *(volatile u32 *)0x04000440 = 1;
            func_02002bf4(base + idx * 84);
        }
        if (i) {
            buf[12] += (weight * normal[0]) >> 12;
            buf[13] += (weight * normal[1]) >> 12;
            buf[14] += (weight * normal[2]) >> 12;
            buf[15] += (weight * normal[3]) >> 12;
            buf[16] += (weight * normal[4]) >> 12;
            buf[17] += (weight * normal[5]) >> 12;
            buf[18] += (weight * normal[6]) >> 12;
            buf[19] += (weight * normal[7]) >> 12;
            buf[20] += (weight * normal[8]) >> 12;
        }
        if (!cached) {
            while (func_02002f3c(matrix));
            *(volatile u32 *)0x04000440 = 2;
            func_02002c10(base + idx * 84 + 48);
        }
        w = p[2] << 4;
        {
            long long t0 = ((long long)w * matrix[0]) >> 12;
            s32 m1 = matrix[1];
            s32 m2 = matrix[2];
            normal = (s32 *)(data_021718a4 + offset);
            buf[0] += t0;
            buf[1] += ((long long)w * m1) >> 12;
            buf[2] += ((long long)w * m2) >> 12;
        }
        buf[3] += ((long long)w * matrix[4]) >> 12;
        buf[4] += ((long long)w * matrix[5]) >> 12;
        buf[5] += ((long long)w * matrix[6]) >> 12;
        buf[6] += ((long long)w * matrix[8]) >> 12;
        buf[7] += ((long long)w * matrix[9]) >> 12;
        buf[8] += ((long long)w * matrix[10]) >> 12;
        buf[9] += ((long long)w * matrix[12]) >> 12;
        buf[10] += ((long long)w * matrix[13]) >> 12;
        buf[11] += ((long long)w * matrix[14]) >> 12;
        weight = w;
        p += 3;
        if (!cached) {
            while (func_02002f6c(normal));
        }
    }

    buf[12] += (weight * normal[0]) >> 12;
    buf[13] += (weight * normal[1]) >> 12;
    buf[14] += (weight * normal[2]) >> 12;
    buf[15] += (weight * normal[3]) >> 12;
    buf[16] += (weight * normal[4]) >> 12;
    buf[17] += (weight * normal[5]) >> 12;
    buf[18] += (weight * normal[6]) >> 12;
    buf[19] += (weight * normal[7]) >> 12;
    buf[20] += (weight * normal[8]) >> 12;
    func_02002bd8((u32 *)(buf + 12));
    *(volatile u32 *)0x04000440 = 1;
    func_02002bd8((u32 *)buf);
    *(volatile u32 *)0x04000440 = 0;
    *(volatile u32 *)0x04000450 = 1;
    *(volatile u32 *)0x04000440 = 2;
    *(volatile u32 *)0x0400044c = ctx->src[1];
    ctx->src += (ctx->src[2] + 1) * 3;
}
#pragma pop
/* Run display-list callbacks and submit the command's referenced geometry data unless skipped. */
void func_0211fc60(u8 *renderState) {
    s32 callbackTiming, callbackHandled;
    u8 *command;
    u32 dataOffset, dataSize;
    callbackTiming = *(void **)(renderState + SBC_DISPLAY_LIST_CALLBACK) != NULL ? renderState[SBC_DISPLAY_LIST_CALLBACK_TIMING] : 0;
    if (callbackTiming == SBC_CALLBACK_BEFORE) {
        *(u32 *)(renderState + 8) &= ~SBC_STATE_CALLBACK_HANDLED;
        (*(void (**)(u8 *))(renderState + SBC_DISPLAY_LIST_CALLBACK))(renderState);
        callbackTiming = *(void **)(renderState + SBC_DISPLAY_LIST_CALLBACK) != NULL ? renderState[SBC_DISPLAY_LIST_CALLBACK_TIMING] : 0;
        callbackHandled = *(u32 *)(renderState + 8) & SBC_STATE_CALLBACK_HANDLED;
    } else callbackHandled = 0;
    if (!(*(u32 *)(renderState + 8) & SBC_SUPPRESS_GEOMETRY) && callbackHandled == 0) {
        command = *(u8 **)renderState;
        dataOffset = (u32)command[1] | ((u32)command[2] << 8) | ((u32)command[3] << 16) | ((u32)command[4] << 24);
        dataSize = (u32)command[5] | ((u32)command[6] << 8) | ((u32)command[7] << 16) | ((u32)command[8] << 24);
        func_02120534((u32 *)(command + dataOffset), dataSize);
    }
    if (callbackTiming == SBC_CALLBACK_AFTER) {
        *(u32 *)(renderState + 8) &= ~SBC_STATE_CALLBACK_HANDLED;
        (*(void (**)(u8 *))(renderState + SBC_DISPLAY_LIST_CALLBACK))(renderState);
    }
    *(u8 **)renderState += SBC_DISPLAY_LIST_COMMAND_BYTES;
}

void func_0211fd3c(u8 *renderState, s32 inverse) {
    /* Apply the model position scale or its inverse, then advance the SBC command. */
    s32 flags = *(s32 *)(renderState + 8);
    s32 scale[3];
    if (!(flags & SBC_SUPPRESS_GEOMETRY)) {
        if (!(flags & SBC_SKIP_NODE)) {
            if (inverse == 0) scale[0] = scale[1] = scale[2] = *(s32 *)(renderState + 0xe0);
            else scale[0] = scale[1] = scale[2] = *(s32 *)(renderState + 0xe4);
            func_021205ec(TEXMTX_CMD_SCALE, scale, 3);
        }
    }
    *(s32 *)renderState += 1;
}

/* Build the environment-mapping texture matrix, honoring material callbacks. */
void func_0211fda4(u8 *renderState){
    s32 positionVectorMatrix[9];
    s32 callbackTiming,skipDefault;
    if(!(*(u32 *)(renderState+8)&0x200) && (*(u32 *)(renderState+8)&1)){
        u8 *material=*(u8 **)(renderState+0xb0);
        if((*(u32 *)(material+0x10)&0xc0000000)!=0x80000000){
            *(u32 *)(material+0x10)&=~0xc0000000;
            *(u32 *)(*(u8 **)(renderState+0xb0)+0x10)|=0x80000000;
            data_02155f70[3]=*(u32 *)(*(u8 **)(renderState+0xb0)+0x10);
            func_021205ec(data_02155f70[2],data_02155f7c,1);
        }
        {
            u32 command=TEXMTX_MODE_TEXTURE;
            func_021205ec(TEXMTX_CMD_MODE,&command,1);
        }
        callbackTiming=*(void **)(renderState+0x3c)?renderState[0x98]:0;
        if(callbackTiming==1){
            *(u32 *)(renderState+8)&=~0x40;
            (*(void (**)(u8 *))(renderState+0x3c))(renderState);
            callbackTiming=*(void **)(renderState+0x3c)?renderState[0x98]:0;
            skipDefault=*(u32 *)(renderState+8)&0x40;
        }
        else skipDefault=0;
        if(skipDefault==0){
            s32 scale[3];
            s32 width,height;
            height=*(u16 *)(*(u8 **)(renderState+0xb0)+0x2e);
            width=*(u16 *)(*(u8 **)(renderState+0xb0)+0x2c);
            scale[0]=width<<15;
            scale[1]=-height<<15;
            scale[2]=0x10000;
            func_021205ec(TEXMTX_CMD_SCALE,scale,3);
            {
                u32 textureCoordinates=texcoord_0211fda4((s16)(width<<3),(s16)(height<<3));
                func_021205ec(TEXMTX_CMD_TEXCOORD,&textureCoordinates,1);
            }
        }
        if(callbackTiming==2){
            *(u32 *)(renderState+8)&=~0x40;
            (*(void (**)(u8 *))(renderState+0x3c))(renderState);
            callbackTiming=*(void **)(renderState+0x3c)?renderState[0x98]:0;
            skipDefault=*(u32 *)(renderState+8)&0x40;
        }
        else skipDefault=0;
        if(skipDefault==0){
            u8 *materialData=material_0211fda4(*(u8 **)(renderState+0xd8),(*(u8 **)renderState)[1]);
            {
                u16 flags=*(u16 *)(materialData+0x1e);
                if(flags&0x2000){
                    u8 *effectMatrix=materialData+0x2c;
                    if(!(flags&2))effectMatrix+=8;
                    if(!(flags&4))effectMatrix+=4;
                    if(!(flags&8))effectMatrix+=8;
                    func_021205ec(TEXMTX_CMD_MULT_4X4,effectMatrix,16);
                }
            }
        }
        if(callbackTiming==3){
            *(u32 *)(renderState+8)&=~0x40;
            (*(void (**)(u8 *))(renderState+0x3c))(renderState);
            skipDefault=*(u32 *)(renderState+8)&0x40;
        }
        else skipDefault=0;
        if(skipDefault==0){
            {
                u32 command=TEXMTX_MODE_POSITION_VECTOR;
                func_021205ec(TEXMTX_CMD_MODE,&command,1);
            }
            func_021206c8(0,positionVectorMatrix);
            {
                u32 command=TEXMTX_MODE_TEXTURE;
                func_021205ec(TEXMTX_CMD_MODE,&command,1);
            }
            if(*(u32 *)(data_021701fc+0xfc)&1){
                func_021205ec(TEXMTX_CMD_MULT_3X3,data_02170248,9);
                func_021205ec(TEXMTX_CMD_MULT_3X3,data_021702b8,9);
                func_021205ec(TEXMTX_CMD_MULT_3X3,positionVectorMatrix,9);
            }
            else if(*(u32 *)(data_021701fc+0xfc)&2){
                func_021205ec(TEXMTX_CMD_MULT_3X3,data_02170248,9);
                func_021205ec(TEXMTX_CMD_MULT_3X3,positionVectorMatrix,9);
            }
            else func_021205ec(TEXMTX_CMD_MULT_3X3,positionVectorMatrix,9);
        }
        {
            u32 command=TEXMTX_MODE_POSITION_VECTOR;
            func_021205ec(TEXMTX_CMD_MODE,&command,1);
        }
    }
    *(u8 **)renderState+=3;
}

#pragma push
#pragma opt_coalesce off
#pragma opt_strength_reduction off
#pragma opt_peephole off
void func_021200f4(u8 *p){
s32 matrix[12];
s32 clip[16];
s32 zero=0;
s32 mode,skip;
if(!(*(u32 *)(p+8)&0x200) && (*(u32 *)(p+8)&1)){
u8 *material;
func_021206c8((s32)matrix,0);
{u32 command=30;func_021205ec(0x13,&command,1);}
material=*(u8 **)(p+0xb0);
if((*(u32 *)(material+0x10)&0xc0000000)!=0xc0000000){
*(u32 *)(material+0x10)&=~0xc0000000;
*(u32 *)(*(u8 **)(p+0xb0)+0x10)|=0xc0000000;
data_02155f70[1]=*(u32 *)(*(u8 **)(p+0xb0)+0x10);
func_021205ec(data_02155f70[0],data_02155f74,1);
}
mode=*(void **)(p+0x40)?p[0x99]:0;
if(mode==1){
*(u32 *)(p+8)&=~0x40;
(*(void (**)(u8 *))(p+0x40))(p);
mode=*(void **)(p+0x40)?p[0x99]:0;
skip=*(u32 *)(p+8)&0x40;
}else skip=0;
if(skip==0){
s32 width,height;
height=*(u16 *)(*(u8 **)(p+0xb0)+0x2e);
width=*(u16 *)(*(u8 **)(p+0xb0)+0x2c);
data_02155fa0[0]=width<<15;
data_02155fa0[5]=-height<<15;
data_02155fa0[12]=width<<15;
data_02155fa0[13]=height<<15;
func_021205ec(0x16,data_02155fa0,16);
}
if(mode==2){
*(u32 *)(p+8)&=~0x40;
(*(void (**)(u8 *))(p+0x40))(p);
mode=*(void **)(p+0x40)?p[0x99]:0;
skip=*(u32 *)(p+8)&0x40;
}else skip=0;
if(skip==0){
u8 *data=material_0211fda4(*(u8 **)(p+0xd8),(*(u8 **)p)[1]);
{
u16 flags=*(u16 *)(data+0x1e);
if(flags&0x2000){
u8 *mtx=data+0x2c;
if(!(flags&2))mtx+=8;
if(!(flags&4))mtx+=4;
if(!(flags&8))mtx+=8;
func_021205ec(0x18,mtx,16);
}}
}
if(mode==3){
*(u32 *)(p+8)&=~0x40;
(*(void (**)(u8 *))(p+0x40))(p);

skip=*(u32 *)(p+8)&0x40;
}else skip=0;
if(skip==0){
if(*(u32 *)(data_021701fc+0xfc)&1){
func_021205ec(0x1c,data_021702dc,3);
func_021205ec(0x1a,data_021702b8,9);
func_021205ec(0x19,matrix,12);
}else if(*(u32 *)(data_021701fc+0xfc)&2){
func_021205ec(0x19,matrix,12);
}else {
func_021205ec(0x19,func_0211d7d4(),12);
func_021205ec(0x19,matrix,12);
}
func_021204a8();
*(volatile u32 *)0x4000440=zero;
*(volatile u32 *)0x4000444=zero;
*(volatile u32 *)0x4000454=zero;
while(func_02002f3c(clip)!=0){}
*(volatile u32 *)0x4000448=1;
*(volatile u32 *)0x4000440=3;
func_021205ec(0x16,clip,16);
{u32 packed=texcoord_021200f4((s16)(clip[12]>>4),clip[13]>>4);func_021205ec(0x22,&packed,1);}
}
{u32 command=2;func_021205ec(0x10,&command,1);}
{u32 command=30;func_021205ec(0x14,&command,1);}
}
*(u8 **)p+=3;
}
#pragma pop
/* Wait for an active transfer, submit buffered geometry words, then clear their count. */
void func_021204a8(void) {
    u8 *commandBuffer;
    if (*(s32 *)(data_02173164 + 4) != 0) func_02120500();
    commandBuffer = *(u8 **)data_02173164;
    if (commandBuffer == 0 || *(s32 *)commandBuffer == 0) return;
    func_02008e50(commandBuffer + 4, (void *)GEOMETRY_FIFO_REGISTER, *(s32 *)commandBuffer * 4);
    **(s32 **)data_02173164 = 0;
}

void func_02120500(void) {
    while (((volatile DataStruct *)data_02173164)->m4 != 0) {
    }
}
