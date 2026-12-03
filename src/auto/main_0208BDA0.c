/* 3 functions from 0x0208B398 to 0x0208C250 (main), found by ds-decomp. */
#include "common.h"
typedef struct { s16 v[10]; } Draw_0208bda0;
typedef struct { s16 x,y,z; } Pos_0208bda0;
extern const Draw_0208bda0 data_02140e3c, data_02140d88;
extern const Draw_0208bda0 data_02140e28, data_02140e14, data_02140e00, data_02140dec, data_02140dd8, data_02140dc4, data_02140d38;
extern void func_0208c250(s32, s32);
extern void func_0208bff0(s32, s32, s32, s32);
extern void func_0208bda0(s32, s16, s16, Pos_0208bda0, s16);
extern void func_020a3bbc(s32);
extern void func_021098ac(void *);
extern const Draw_0208bda0 data_02140d74;
extern u8 *data_021600b0;
typedef struct { s32 mode; s16 counter; s8 flags; u8 pad[5]; } Entry_0208bff0;
typedef struct { u8 pad[0x200]; Entry_0208bff0 entries[2]; } State_0208bff0;
extern void func_020922bc(s32,s32,s32,s32,s32,s32,s32,s32);

void func_0208bda0(s32 mode, s16 x, s16 y, Pos_0208bda0 pos, s16 arg5) {
s16 py=pos.y;
Draw_0208bda0 a=data_02140e3c;
Draw_0208bda0 b=data_02140d88;
func_020a3bbc(16);
switch(mode) {
case 0:
b.v[1]+=(s16)((1-arg5)*4);
b.v[5]=pos.x+(x*40+20);
b.v[6]=py+((y-1)*28+98);
if(b.v[5]+b.v[8]<=0) return;
if(b.v[5]>=256) return;
func_021098ac(&b); break;
case 1:
a.v[2]-=(s16)((1-arg5)*4);
a.v[5]=pos.x+(x*40+27);
a.v[6]=py+(y*28+98);
if(a.v[5]+a.v[8]<=0) return;
if(a.v[5]>=256) return;
func_021098ac(&a); break;
case 2:
b.v[1]+=(s16)((1-arg5)*4);
b.v[5]=pos.x+(x*40+20);
b.v[6]=py+(y*28+98);
if(b.v[5]+b.v[8]<=0) return;
if(b.v[5]>=256) return;
func_021098ac(&b); break;
}
}

void func_0208bff0(s32 index,s32 startX,s32 endX,s32 y) {
    /* Slide an action button, draw its highlighted icon and label, then consume the highlight pulse. */
Draw_0208bda0 quad=data_02140d74;
u8 *menu=data_021600b0;
s16 x;
*(s8*)(menu+UI_BUTTON_FLAGS+index*UI_BUTTON_STRIDE)&=~UI_BUTTON_SLIDE_COMPLETE;
x=startX+(endX-startX)* *(s16*)(menu+UI_BUTTON_FRAME+index*UI_BUTTON_STRIDE)/UI_BUTTON_SLIDE_FRAMES;
if(*(s32*)(menu+UI_BUTTON_DIRECTION+index*UI_BUTTON_STRIDE)==1) {
if(*(s16*)(menu+UI_BUTTON_FRAME+index*UI_BUTTON_STRIDE)<UI_BUTTON_SLIDE_FRAMES) ++*(s16*)(menu+UI_BUTTON_FRAME+index*UI_BUTTON_STRIDE);
else *(s8*)(menu+UI_BUTTON_FLAGS+index*UI_BUTTON_STRIDE)|=UI_BUTTON_SLIDE_COMPLETE;
} else if(*(s32*)(menu+UI_BUTTON_DIRECTION+index*UI_BUTTON_STRIDE)==0) {
if(*(s16*)(menu+UI_BUTTON_FRAME+index*UI_BUTTON_STRIDE)>0) --*(s16*)(menu+UI_BUTTON_FRAME+index*UI_BUTTON_STRIDE);
}
s8 *flags=(s8*)(menu+UI_BUTTON_FLAGS);
if((flags[index*UI_BUTTON_STRIDE]&UI_BUTTON_HIGHLIGHTED)||(flags[index*UI_BUTTON_STRIDE]&UI_BUTTON_HIGHLIGHT_PULSE)) func_020922bc(34,x,y,86,16,32,16,55);
else func_020922bc(33,x,y,86,16,32,16,55);
if((flags[index*UI_BUTTON_STRIDE]&UI_BUTTON_HIGHLIGHTED)||(flags[index*UI_BUTTON_STRIDE]&UI_BUTTON_HIGHLIGHT_PULSE)) func_020a3bbc(36); else func_020a3bbc(35);
if(index==0) {quad.v[2]=0;quad.v[1]=0;}
else if(index==1) {quad.v[1]=12;quad.v[2]=11;}
quad.v[3]=12;quad.v[4]=11;
quad.v[5]=x+2; s32 contentY=y+2; quad.v[6]=contentY;
quad.v[7]=56; quad.v[8]=12; quad.v[9]=11;
func_021098ac(&quad);
if((flags[index*UI_BUTTON_STRIDE]&UI_BUTTON_HIGHLIGHTED)||(flags[index*UI_BUTTON_STRIDE]&UI_BUTTON_HIGHLIGHT_PULSE)) func_020a3bbc(20); else func_020a3bbc(19);
if(index==0) {quad.v[1]=58;quad.v[3]=57;quad.v[5]=x+20;quad.v[8]=57;}
else if(index==1) {quad.v[1]=8;quad.v[3]=45;quad.v[5]=x+18;quad.v[8]=45;}
quad.v[2]=12;quad.v[4]=12;quad.v[6]=contentY;quad.v[7]=56;quad.v[9]=12;
func_021098ac(&quad);
if(flags[index*UI_BUTTON_STRIDE]&UI_BUTTON_HIGHLIGHT_PULSE) flags[index*UI_BUTTON_STRIDE]&=~UI_BUTTON_HIGHLIGHT_PULSE;
}

