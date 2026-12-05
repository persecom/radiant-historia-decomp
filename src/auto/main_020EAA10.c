/* 10 functions from 0x020EA188 to 0x020EB180 (main), found by ds-decomp. */
#include "common.h"
#include "vblank_dispatch.h"
typedef struct {s32 x,y,z;} Vec_EAAE0;
static inline u32 GetRenderId(const u8 *node) {return node[0x104];}
extern u8 *data_02160a80;

extern u32 data_02160a90[5];
extern u8 data_021518c0[8];
extern s32 func_0210dba0(void *);
extern s32 func_021086d4();
extern char data_02151784[],data_0215179c[],data_021517b4[],data_021517c8[],data_021517e4[],data_02151800[],data_0215181c[],data_0215183c[],data_02151860[],data_0215187c[],data_0215189c[];
extern u32 data_02155c3c;
extern void *func_0210957c(s32);
extern void func_0210950c(void *);
extern void func_02005e80(char *,const char *,...);
extern void *func_021092d8(char *);
extern s32 func_02092ab0(void *,s32);
extern s32 func_0210cd20(void *,s32);
extern void func_021091b4(void);
extern s32 func_02108620(void *,char *,char *,char *,s32);
extern void func_021093b0(void *);
extern u8 *func_02109f3c(void *);
extern s32 func_020020bc(u32,u32);
extern s32 func_02002080(u32,u32);
extern u8 *func_0210c594(u32,u32);
extern void func_02108680(void *, u32, s32);
extern void *func_0210a4cc(void);
extern s32 func_020f1ffc(void *, s32, s32, s32);
extern void func_0210c5dc(void *);
extern void *func_0210eb98(void *, s32);
extern void func_0210f3ac(void *, void *, s32);
extern s32 func_0210db70(void *);
extern void func_020eaae0(void);
extern s32 data_02170248[],data_02170204[];
extern void func_02001134(void *,void *);
extern void func_02002028(s32);
extern s64 func_02001fd0(void);
static inline void ProjectRenderPosition(const Vec_EAAE0 *pos,s32 *outX,s32 *outY){
const s32 *m=data_02170248,*p=data_02170204;
register s32 z,y;
s32 x,py,px,sy,sx;
s64 inv;
x=m[9]+(s32)(((s64)pos->x*m[0]+(s64)pos->y*m[3]+(s64)pos->z*m[6])>>12);
y=m[10]+(s32)(((s64)pos->x*m[1]+(s64)pos->y*m[4]+(s64)pos->z*m[7])>>12);
z=m[11]+(s32)(((s64)pos->x*m[2]+(s64)pos->y*m[5]+(s64)pos->z*m[8])>>12);
func_02002028(p[15]+(s32)(((s64)x*p[3]+(s64)y*p[7]+(s64)z*p[11])>>12));
px=p[12]+(s32)(((s64)x*p[0]+(s64)y*p[4]+(s64)z*p[8])>>12);
py=p[13]+(s32)(((s64)x*p[1]+(s64)y*p[5]+(s64)z*p[9])>>12);
inv=func_02001fd0();
sy=(s32)((inv*py+0x80000000LL)>>32);
sy=(sy+4096)>>1;
sy=((sy<<7)+(sy<<6)+2048)>>12;
sx=(s32)((inv*px+0x80000000LL)>>32);
sx=((((sx+4096)>>1)<<8)+2048)>>12;
sy=192-sy;
*outX=sx;*outY=sy;
}
extern s32 func_020ebddc(void *, s32);
extern void actor_set_anim_state(void *, s32, s32);
extern u8 *data_02160a6c;

extern void func_0211a4c0(void *, s32, s32);
extern void func_0211ad90(void (*)(void));
extern void func_0211a4d4(void *, void *, void *);
extern void func_02119da4(void *);
extern void func_02119f1c(void);
extern void func_0211a178(s32, s32, s32);
extern void func_0211a3ac(s32, s32);
extern void func_0211a26c(s32, s32, s32);
extern void func_02119eb8(void *);
extern void func_0211a128(void);
extern void func_02119e4c(void);
extern void func_0211ada0(void);
extern void func_02117be0(void *, s32);
extern void *func_021176b0(void *, u32);
extern void func_02118eec(void *, s32);
extern void func_02118ed0(void *, s32, s32);
extern void func_02118eb4(void *, s32);
extern void func_02118e94(void *, s16, s16);
extern void func_02107aec(void);
extern u8 data_021612c8[];
extern u32 data_02162860;
extern s16 gSinCosTable[];
extern s32 data_02162834[];
#pragma push
#pragma opt_propagation off

#pragma push
#pragma opt_propagation off

#pragma pop
extern u8 *data_02160a80;

void func_020eaa10(u32 arg0) {
    *(u32 *)(data_02160a80 + 0x54) = arg0;
}

/* Load patched character graphics and register them under their NCBR resource name. */
void *func_020eaa24(s32 resourceName, s32 patchList) {
    void *graphics = func_0210a4cc();
    if (graphics == NULL) {
        return NULL;
    }
    if (!func_020f1ffc(graphics, resourceName, 0, patchList)) {
        if (graphics != NULL) {
            func_0210c5dc(graphics);
        }
        return NULL;
    }
    func_0210f3ac(func_0210eb98(&data_021518c0, resourceName), graphics, 0);
    *(s32 *)((u8 *)graphics + CHARACTER_GRAPHICS_UNK_30) = 1;
    return graphics;
}

#pragma opt_propagation off
void func_020eaaa0(u32 priority) {
    /* Register the character drawing callback in the active frame task queue. */
    data_02160a90[CHARACTER_DRAW_TASK_CALLBACK] = (u32)func_020eaae0;
    data_02160a90[CHARACTER_DRAW_TASK_PRIORITY] = priority;
    func_0210db70(&data_02160a90[CHARACTER_DRAW_TASK_QUEUE_NODE]);
}
#pragma opt_propagation on
s32 func_020eaacc(void) {
    return func_0210dba0(&data_02160a90);
}

void func_020ebc94(void *,u16,s32);
#pragma opt_propagation off
