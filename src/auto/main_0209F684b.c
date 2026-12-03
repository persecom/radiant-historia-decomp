/* 2 functions from 0x0209F684 to 0x020A033C (main), found by ds-decomp. */
#include "common.h"
#include "quad_renderer.h"
typedef struct { s16 v[10]; } Draw_020a00ec;
typedef struct { s16 f0,f1,f2,f3,f4,f5,f6,f7,f8,f9; } Fields_020a00ec;
typedef struct { s16 x,y,z; } Pos_020a00ec;
extern const Draw_020a00ec data_02142ccc, data_02142c18;
extern const Draw_020a00ec data_02142c68, data_02142c7c, data_02142c90, data_02142ca4, data_02142cb8, data_02142ce0, data_02142d1c;
typedef struct { s16 x, y; } Coord_9f684;
void func_020a3bbc(s32);
void func_021098ac(void *);

extern u8 *data_021600b0;
extern void func_020a3bbc(s32);
extern void func_020a1234(s32, s32, s32, s32);
#pragma push
#pragma optimization_level 3

#pragma pop

/* Draw a highlighted or normal grid connector with texture 20, clipping it horizontally to the screen. */
void func_020a00ec(s32 mode, s16 column, s16 row, Pos_020a00ec origin, s16 highlighted) {
s16 originY=origin.y;
Draw_020a00ec verticalQuad=data_02142ccc;
Draw_020a00ec horizontalQuad=data_02142c18;
func_020a3bbc(20);
switch(mode) {
case 0:
horizontalQuad.v[QUAD_DESC_TEXTURE_X]+=(s16)((1-highlighted)*4);
horizontalQuad.v[QUAD_DESC_POSITION_X]=origin.x+(column*40+20);
horizontalQuad.v[QUAD_DESC_POSITION_Y]=originY+((row-1)*28+98);
if(horizontalQuad.v[QUAD_DESC_POSITION_X]+horizontalQuad.v[QUAD_DESC_DISPLAY_WIDTH]<=0) return;
if(horizontalQuad.v[QUAD_DESC_POSITION_X]>=256) return;
func_021098ac(&horizontalQuad); break;
case 1:
verticalQuad.v[QUAD_DESC_TEXTURE_Y]-=(s16)((1-highlighted)*4);
verticalQuad.v[QUAD_DESC_POSITION_X]=origin.x+(column*40+27);
verticalQuad.v[QUAD_DESC_POSITION_Y]=originY+(row*28+98);
if(verticalQuad.v[QUAD_DESC_POSITION_X]+verticalQuad.v[QUAD_DESC_DISPLAY_WIDTH]<=0) return;
if(verticalQuad.v[QUAD_DESC_POSITION_X]>=256) return;
func_021098ac(&verticalQuad); break;
case 2:
horizontalQuad.v[QUAD_DESC_TEXTURE_X]+=(s16)((1-highlighted)*4);
horizontalQuad.v[QUAD_DESC_POSITION_X]=origin.x+(column*40+20);
horizontalQuad.v[QUAD_DESC_POSITION_Y]=originY+(row*28+98);
if(horizontalQuad.v[QUAD_DESC_POSITION_X]+horizontalQuad.v[QUAD_DESC_DISPLAY_WIDTH]<=0) return;
if(horizontalQuad.v[QUAD_DESC_POSITION_X]>=256) return;
func_021098ac(&horizontalQuad); break;
}
}
