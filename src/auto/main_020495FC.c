/* 1 function from 0x020495FC to 0x020508FC (main), found by ds-decomp. */
#include "common.h"

#pragma push
#pragma optimization_level 0
#pragma opt_dead_code off
#pragma opt_peephole on
#pragma opt_conditional_execution on
void func_020495fc(register u8*aI,u8 aB){
typedef struct {u8 pad[0xBC8];u8 type,sub;} tile;typedef struct o{u32 D;s32 aa;s32 x,y,z;s32 a[2];s32 b[2];struct o*prev;
struct o*next;}o;typedef struct ac{s32 x,y,z;u8 pad0C[0x24];s32 al,deltaY,am;
u8 pad3C[0x52];u16 at;u16 id;u16 ag;u8 pad94[0x10];u8 az;u8 padA5[7];u32 D;
u8 padB0[4];u8 count;u8 padB5[3];o*aw;u8 padBC[0x14];void*aF;s32 s,oldY,v;
s32 X,aG,M;}ac;extern u8*gFieldMgr;extern u8*data_02160aec;extern s32 data_02155c3c;
extern u16 data_02162908[];extern s16 gSinCosTable[];extern void*func_0210c594(u32,s32);
extern void func_020477c0(void*,void*);extern void func_02047778(void*);
extern void func_02050b0c(u8*,s32);extern BOOL func_020508fc(s32*,s32*,s32*,s32*,s32*);
extern BOOL func_02050e2c(s32*,s32*,s32*);extern s32 _s32_div_f(s32,s32);
extern s32 func_02002404(s32,s32);
register o *f;
s32 aj,ad;BOOL d;register s32 zz;BOOL q;s32 dz,R,M;unsigned long aH,au,ap;
{register u32 l;register s32 F;register long i;register s32 x;
s32 N,S,O,T,z;u32 K;s32 C,G,w,n;u8 Y,ao;u32 H;s32 m[2],c[2],k[2],h[2],B[2];
s32 J[2],Z[2],ae[2];o*I=NULL;BOOL r=FALSE;u32 A[20]={0};u8*aC;
f=NULL;l=0;aC=gFieldMgr;if(!data_02160aec){return;}if(aB==2){return;}if((((ac*)aI)->D&0x1000000)!=0){
((ac*)aI)->x+=((ac*)aI)->al;((ac*)aI)->z+=((ac*)aI)->am;return;}N=((ac*)aI)->s/0x10000-1;S=N+2;O=((ac*)aI)->v/0x10000-1;
T=O+2;if(N<*(s32*)(data_02160aec+0x58BC8)){N=*(s32*)(data_02160aec+0x58BC8);}if(S>=*(s32*)(data_02160aec+0x58BCC)){
S=*(s32*)(data_02160aec+0x58BCC);}if(O<*(s32*)(data_02160aec+0x58BD0)){O=*(s32*)(data_02160aec+0x58BD0);
}if(T>=*(s32*)(data_02160aec+0x58BD4)){T=*(s32*)(data_02160aec+0x58BD4);}for(z=T;z>=O;z--){for(x=S;
x>=N;x--){K=x+z**(s16*)(data_02160aec+0x58D36);Y=((tile*)(data_02160aec+(K)*0xC))->type;C=x<<16;w=(x<<16)+0x10000;G=z<<16;n=(z<<16)+0x10000; if(Y>=2&&Y<=5&&C<=((ac*)aI)->s&&((ac*)aI)->s<=w&&G<=((ac*)aI)->v&&((ac*)aI)->v<=n){
A[l]=K;l++;}}}N=((ac*)aI)->X/0x10000-1;S=N+2;O=((ac*)aI)->M/0x10000-1;T=O+2;if(N<*(s32*)(data_02160aec+0x58BC8)){
N=*(s32*)(data_02160aec+0x58BC8);}if(S>=*(s32*)(data_02160aec+0x58BCC)){S=*(s32*)(data_02160aec+0x58BCC);
}if(O<*(s32*)(data_02160aec+0x58BD0)){O=*(s32*)(data_02160aec+0x58BD0);}if(T>=*(s32*)(data_02160aec+0x58BD4)){
T=*(s32*)(data_02160aec+0x58BD4);}for(z=T;z>=O;z--){for(x=S;x>=N;x--){K=x+z**(s16*)(data_02160aec+0x58D36);Y=((tile*)(data_02160aec+(K)*0xC))->type;
C=x<<16;w=(x<<16)+0x10000;G=z<<16;n=(z<<16)+0x10000; if(Y!=0xFF&&C<=((ac*)aI)->X&&((ac*)aI)->X<=w&&G<=((ac*)aI)->M&&((ac*)aI)->M<=n){A[l]=K;l++;ao=((tile*)(data_02160aec+K*0xC))->sub;
if(ao==0xFF){continue;}switch(ao){case 1:A[l]=(x+1)+(z)**(s16*)(data_02160aec+0x58D36);l++;A[l]=(x)+(z+1)**(s16*)(data_02160aec+0x58D36);l++;break;case 2:A[l]=(x-1)+(z)**(s16*)(data_02160aec+0x58D36);
l++;A[l]=(x)+(z+1)**(s16*)(data_02160aec+0x58D36);l++;break;case 3:A[l]=(x+1)+(z)**(s16*)(data_02160aec+0x58D36);l++;A[l]=(x)+(z-1)**(s16*)(data_02160aec+0x58D36);
l++;break;case 4:A[l]=(x-1)+(z)**(s16*)(data_02160aec+0x58D36);l++;A[l]=(x)+(z-1)**(s16*)(data_02160aec+0x58D36);l++;break;case 5:A[l]=(x)+(z-1)**(s16*)(data_02160aec+0x58D36);
l++;break;case 6:A[l]=(x)+(z+1)**(s16*)(data_02160aec+0x58D36);l++;break;case 7:A[l]=(x+1)+(z)**(s16*)(data_02160aec+0x58D36);l++;
break;case 8:A[l]=(x-1)+(z)**(s16*)(data_02160aec+0x58D36);l++;break;}}}}for(i=0;i<l;i++){aH=A[i];
for(K=1;K<l;K++){if(aH==A[K]&&i!=K&&A[K]!=0){A[K]=0;}}}if(l!=0){K=1;i=1;
for(;;){if(A[K]==0){A[K]=A[K+i];A[K+i]=0;i++;if((s32)(K+i)>=16){break;}}
else{i=1;K++;}}l=K;}F=8;F=8;for(i=0;i<l;i++){x=A[i]%*(s16*)(data_02160aec+0x58D36);z=A[i]/ *(s16*)(data_02160aec+0x58D36);
C=x<<16;w=(x<<16)+0x10000;G=z<<16;n=(z<<16)+0x10000; c[0]=0;c[1]=0;m[0]=(((ac*)aI)->X-((ac*)aI)->s)>>12;m[1]=(((ac*)aI)->M-((ac*)aI)->v)>>12;Y=((tile*)(data_02160aec+(A[i])*0xC))->type;
H=0;switch(Y){case 1:case 6:case 7:case 8:case 9:case 10:{switch(Y){case 6:H|=0xA;break;case 7:H|=5;break;}if((H&1)==0){h[0]=(w-((ac*)aI)->s)>>12;k[0]=(w-((ac*)aI)->s)>>12;h[1]=F+((n-((ac*)aI)->v)>>12);k[1]=((G-((ac*)aI)->v)>>12)-F;{s32 R;s32 P;s32 U;s32 Q;s32 V;register s32 W;f32 E;R=c[0]-h[0];U=c[1]-h[1];P=m[0]-c[0]; Q=m[1]-c[1];W=k[0]-h[0];V=k[1]-h[1];E=(f32)(P*V-Q*W);if(0.0f!=E){register f32 t=(f32)((U*W-R*V)*100)/E; f32 u=(f32)((U*P-R*Q)*100)/E;if(t<0.0||100.0<t||u<0.0||100.0<u){d=FALSE; }else{volatile f32 bx,by;bx=(f32)c[0];B[0]=(s32)(bx+((f32)P*t)/100.0f); by=(f32)c[1];B[1]=(s32)(by+((f32)Q*t)/100.0f);d=TRUE;}}else{d=FALSE;}} if(d){
f=(o*)func_0210c594(0x2C,data_02155c3c);f->D|=1;f->aa=A[i]; f->a[0]=w>>12;f->b[0]=w>>12;f->a[1]=(n>>12)+F;f->b[1]=(G>>12)-F;{zz=((ac*)aI)->v+((B[1])<<12);f->x=((ac*)aI)->s+((B[0])<<12);f->y=0;f->z=zz;} func_020477c0(((ac*)aI),f);r=TRUE; H|=4;}
}if((H&2)==0){h[0]=F+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-F;h[1]=(n-((ac*)aI)->v)>>12;k[1]=(n-((ac*)aI)->v)>>12;{s32 R;s32 P;s32 U;s32 Q;s32 V;register s32 W;f32 E;R=c[0]-h[0];U=c[1]-h[1];P=m[0]-c[0]; Q=m[1]-c[1];W=k[0]-h[0];V=k[1]-h[1];E=(f32)(P*V-Q*W);if(0.0f!=E){register f32 t=(f32)((U*W-R*V)*100)/E; f32 u=(f32)((U*P-R*Q)*100)/E;if(t<0.0||100.0<t||u<0.0||100.0<u){d=FALSE; }else{volatile f32 bx,by;bx=(f32)c[0];B[0]=(s32)(bx+((f32)P*t)/100.0f); by=(f32)c[1];B[1]=(s32)(by+((f32)Q*t)/100.0f);d=TRUE;}}else{d=FALSE;}} if(d){f=(o*)func_0210c594(0x2C,data_02155c3c);f->D|=2;f->aa=A[i]; f->a[0]=(w>>12)+F;
f->b[0]=(C>>12)-F;f->a[1]=n>>12;f->b[1]=n>>12;{zz=((ac*)aI)->v+((B[1])<<12);f->x=((ac*)aI)->s+((B[0])<<12);f->y=0;f->z=zz;} func_020477c0(((ac*)aI),f);r=TRUE; H|=8;}}if((H&4)==0){h[0]=(C-((ac*)aI)->s)>>12;k[0]=(C-((ac*)aI)->s)>>12;
h[1]=F+((n-((ac*)aI)->v)>>12);k[1]=((G-((ac*)aI)->v)>>12)-F;{s32 R;s32 P;s32 U;s32 Q;s32 V;register s32 W;f32 E;R=c[0]-h[0];U=c[1]-h[1];P=m[0]-c[0]; Q=m[1]-c[1];W=k[0]-h[0];V=k[1]-h[1];E=(f32)(P*V-Q*W);if(0.0f!=E){register f32 t=(f32)((U*W-R*V)*100)/E; f32 u=(f32)((U*P-R*Q)*100)/E;if(t<0.0||100.0<t||u<0.0||100.0<u){d=FALSE; }else{volatile f32 bx,by;bx=(f32)c[0];B[0]=(s32)(bx+((f32)P*t)/100.0f); by=(f32)c[1];B[1]=(s32)(by+((f32)Q*t)/100.0f);d=TRUE;}}else{d=FALSE;}} if(d){f=(o*)func_0210c594(0x2C,data_02155c3c);f->D|=4;f->aa=A[i]; f->a[0]=C>>12;f->b[0]=C>>12;f->a[1]=(n>>12)+F;
f->b[1]=(G>>12)-F;{zz=((ac*)aI)->v+((B[1])<<12);f->x=((ac*)aI)->s+((B[0])<<12);f->y=0;f->z=zz;} func_020477c0(((ac*)aI),f);r=TRUE;}}if((H&8)==0){h[0]=F+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-F;h[1]=(G-((ac*)aI)->v)>>12;k[1]=(G-((ac*)aI)->v)>>12;{s32 R;s32 P;s32 U;s32 Q;s32 V;register s32 W;f32 E;R=c[0]-h[0];U=c[1]-h[1];P=m[0]-c[0]; Q=m[1]-c[1];W=k[0]-h[0];V=k[1]-h[1];E=(f32)(P*V-Q*W);if(0.0f!=E){register f32 t=(f32)((U*W-R*V)*100)/E; f32 u=(f32)((U*P-R*Q)*100)/E;if(t<0.0||100.0<t||u<0.0||100.0<u){d=FALSE; }else{volatile f32 bx,by;bx=(f32)c[0];B[0]=(s32)(bx+((f32)P*t)/100.0f); by=(f32)c[1];B[1]=(s32)(by+((f32)Q*t)/100.0f);d=TRUE;}}else{d=FALSE;}} if(d){
f=(o*)func_0210c594(0x2C,data_02155c3c);f->D|=8;f->aa=A[i]; f->a[0]=(w>>12)+F;f->b[0]=(C>>12)-F;f->a[1]=G>>12;f->b[1]=G>>12;{zz=((ac*)aI)->v+((B[1])<<12);f->x=((ac*)aI)->s+((B[0])<<12);f->y=0;f->z=zz;} func_020477c0(((ac*)aI),f);r=TRUE;}}if(((((ac*)aI)->D&0x40)!=0||(((ac*)aI)->D&0x80)!=0)&&((ac*)aI)->id==0&&data_02162908[2]==0){
((ac*)aI)->D&=~0x40;((ac*)aI)->D&=~0x80;}break;}case 2:{if(((ac*)aI)->id==0&&(((ac*)aI)->D&0x20000)!=0){
break;}if(((ac*)aI)->at==0x1483){break;}h[0]=F+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-F; h[1]=((G-((ac*)aI)->v)>>12)-F;k[1]=F+((n-((ac*)aI)->v)>>12);{s32 R;s32 P;s32 U;s32 Q;s32 V;register s32 W;f32 E;R=c[0]-h[0];U=c[1]-h[1];P=m[0]-c[0]; Q=m[1]-c[1];W=k[0]-h[0];V=k[1]-h[1];E=(f32)(P*V-Q*W);if(0.0f!=E){register f32 t=(f32)((U*W-R*V)*100)/E; f32 u=(f32)((U*P-R*Q)*100)/E;if(t<0.0||100.0<t||u<0.0||100.0<u){d=FALSE; }else{volatile f32 bx,by;bx=(f32)c[0];B[0]=(s32)(bx+((f32)P*t)/100.0f); by=(f32)c[1];B[1]=(s32)(by+((f32)Q*t)/100.0f);d=TRUE;}}else{d=FALSE;}} if(d){f=(o*)func_0210c594(0x2C,data_02155c3c);
f->D|=16;f->aa=A[i]; f->a[0]=(w>>12)+F;f->b[0]=(C>>12)-F; f->a[1]=(G>>12)-F;f->b[1]=(n>>12)+F;{zz=((ac*)aI)->v+((B[1]+1)<<12);f->x=((ac*)aI)->s+((B[0]+1)<<12);f->y=0;f->z=zz;} func_020477c0(((ac*)aI),f);r=TRUE; break;}q=FALSE;h[0]=(C-((ac*)aI)->s)>>12;
k[0]=(C-((ac*)aI)->s)>>12;h[1]=F+((n-((ac*)aI)->v)>>12);k[1]=((G-((ac*)aI)->v)>>12)-F;{s32 R;s32 P;s32 U;s32 Q;s32 V;register s32 W;f32 E;R=c[0]-h[0];U=c[1]-h[1];P=m[0]-c[0]; Q=m[1]-c[1];W=k[0]-h[0];V=k[1]-h[1];E=(f32)(P*V-Q*W);if(0.0f!=E){register f32 t=(f32)((U*W-R*V)*100)/E; f32 u=(f32)((U*P-R*Q)*100)/E;if(t<0.0||100.0<t||u<0.0||100.0<u){d=FALSE; }else{volatile f32 bx,by;bx=(f32)c[0];B[0]=(s32)(bx+((f32)P*t)/100.0f); by=(f32)c[1];B[1]=(s32)(by+((f32)Q*t)/100.0f);d=TRUE;}}else{d=FALSE;}} if(d){q=TRUE;}if(!q){h[0]=F+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-F;
h[1]=(G-((ac*)aI)->v)>>12;k[1]=(G-((ac*)aI)->v)>>12;{s32 R;s32 P;s32 U;s32 Q;s32 V;register s32 W;f32 E;R=c[0]-h[0];U=c[1]-h[1];P=m[0]-c[0]; Q=m[1]-c[1];W=k[0]-h[0];V=k[1]-h[1];E=(f32)(P*V-Q*W);if(0.0f!=E){register f32 t=(f32)((U*W-R*V)*100)/E; f32 u=(f32)((U*P-R*Q)*100)/E;if(t<0.0||100.0<t||u<0.0||100.0<u){d=FALSE; }else{volatile f32 bx,by;bx=(f32)c[0];B[0]=(s32)(bx+((f32)P*t)/100.0f); by=(f32)c[1];B[1]=(s32)(by+((f32)Q*t)/100.0f);d=TRUE;}}else{d=FALSE;}} if(d){q=TRUE;}}if(q){c[0]=0;c[1]=0;m[0]=B[0]+32;m[1]=B[1]+32;
h[0]=F+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-F; h[1]=((G-((ac*)aI)->v)>>12)-F;k[1]=F+((n-((ac*)aI)->v)>>12);{s32 R;s32 P;s32 U;s32 Q;s32 V;register s32 W;f32 E;R=c[0]-h[0];U=c[1]-h[1];P=m[0]-c[0]; Q=m[1]-c[1];W=k[0]-h[0];V=k[1]-h[1];E=(f32)(P*V-Q*W);if(0.0f!=E){register f32 t=(f32)((U*W-R*V)*100)/E; f32 u=(f32)((U*P-R*Q)*100)/E;if(t<0.0||100.0<t||u<0.0||100.0<u){d=FALSE; }else{volatile f32 bx,by;bx=(f32)c[0];B[0]=(s32)(bx+((f32)P*t)/100.0f); by=(f32)c[1];B[1]=(s32)(by+((f32)Q*t)/100.0f);d=TRUE;}}else{d=FALSE;}} if(d){f=(o*)func_0210c594(0x2C,data_02155c3c);f->D|=16;f->aa=A[i]; f->a[0]=(w>>12)+F;f->b[0]=(C>>12)-F; f->a[1]=(G>>12)-F;f->b[1]=(n>>12)+F;
{zz=((ac*)aI)->v+((B[1]+1)<<12);f->x=((ac*)aI)->s+((B[0]+1)<<12);f->y=0;f->z=zz;} func_020477c0(((ac*)aI),f);r=TRUE;}}break;}case 3:{if(((ac*)aI)->id==0&&(((ac*)aI)->D&0x20000)!=0){break;
}if(((ac*)aI)->at==0x1483){break;}h[0]=F+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-F; h[1]=F+((n-((ac*)aI)->v)>>12);k[1]=((G-((ac*)aI)->v)>>12)-F;{s32 R;s32 P;s32 U;s32 Q;s32 V;register s32 W;f32 E;R=c[0]-h[0];U=c[1]-h[1];P=m[0]-c[0]; Q=m[1]-c[1];W=k[0]-h[0];V=k[1]-h[1];E=(f32)(P*V-Q*W);if(0.0f!=E){register f32 t=(f32)((U*W-R*V)*100)/E; f32 u=(f32)((U*P-R*Q)*100)/E;if(t<0.0||100.0<t||u<0.0||100.0<u){d=FALSE; }else{volatile f32 bx,by;bx=(f32)c[0];B[0]=(s32)(bx+((f32)P*t)/100.0f); by=(f32)c[1];B[1]=(s32)(by+((f32)Q*t)/100.0f);d=TRUE;}}else{d=FALSE;}} if(d){f=(o*)func_0210c594(0x2C,data_02155c3c);f->D|=32;
f->aa=A[i]; f->a[0]=(w>>12)+F;f->b[0]=(C>>12)-F; f->a[1]=(n>>12)+F;f->b[1]=(G>>12)-F;{zz=((ac*)aI)->v+((B[1]+1)<<12);f->x=((ac*)aI)->s+((B[0]-1)<<12);f->y=0;f->z=zz;} func_020477c0(((ac*)aI),f);r=TRUE; break;}q=FALSE;h[0]=(w-((ac*)aI)->s)>>12;k[0]=(w-((ac*)aI)->s)>>12;
h[1]=F+((n-((ac*)aI)->v)>>12);k[1]=((G-((ac*)aI)->v)>>12)-F;{s32 R;s32 P;s32 U;s32 Q;s32 V;register s32 W;f32 E;R=c[0]-h[0];U=c[1]-h[1];P=m[0]-c[0]; Q=m[1]-c[1];W=k[0]-h[0];V=k[1]-h[1];E=(f32)(P*V-Q*W);if(0.0f!=E){register f32 t=(f32)((U*W-R*V)*100)/E; f32 u=(f32)((U*P-R*Q)*100)/E;if(t<0.0||100.0<t||u<0.0||100.0<u){d=FALSE; }else{volatile f32 bx,by;bx=(f32)c[0];B[0]=(s32)(bx+((f32)P*t)/100.0f); by=(f32)c[1];B[1]=(s32)(by+((f32)Q*t)/100.0f);d=TRUE;}}else{d=FALSE;}} if(d){q=TRUE;}if(!q){h[0]=F+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-F;h[1]=(G-((ac*)aI)->v)>>12;
k[1]=(G-((ac*)aI)->v)>>12;{s32 R;s32 P;s32 U;s32 Q;s32 V;register s32 W;f32 E;R=c[0]-h[0];U=c[1]-h[1];P=m[0]-c[0]; Q=m[1]-c[1];W=k[0]-h[0];V=k[1]-h[1];E=(f32)(P*V-Q*W);if(0.0f!=E){register f32 t=(f32)((U*W-R*V)*100)/E; f32 u=(f32)((U*P-R*Q)*100)/E;if(t<0.0||100.0<t||u<0.0||100.0<u){d=FALSE; }else{volatile f32 bx,by;bx=(f32)c[0];B[0]=(s32)(bx+((f32)P*t)/100.0f); by=(f32)c[1];B[1]=(s32)(by+((f32)Q*t)/100.0f);d=TRUE;}}else{d=FALSE;}} if(d){q=TRUE;}}if(q){c[0]=0;c[1]=0;m[0]=B[0]-32;m[1]=B[1]+32;
h[0]=F+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-F; h[1]=F+((n-((ac*)aI)->v)>>12);k[1]=((G-((ac*)aI)->v)>>12)-F;{s32 R;s32 P;s32 U;s32 Q;s32 V;register s32 W;f32 E;R=c[0]-h[0];U=c[1]-h[1];P=m[0]-c[0]; Q=m[1]-c[1];W=k[0]-h[0];V=k[1]-h[1];E=(f32)(P*V-Q*W);if(0.0f!=E){register f32 t=(f32)((U*W-R*V)*100)/E; f32 u=(f32)((U*P-R*Q)*100)/E;if(t<0.0||100.0<t||u<0.0||100.0<u){d=FALSE; }else{volatile f32 bx,by;bx=(f32)c[0];B[0]=(s32)(bx+((f32)P*t)/100.0f); by=(f32)c[1];B[1]=(s32)(by+((f32)Q*t)/100.0f);d=TRUE;}}else{d=FALSE;}} if(d){f=(o*)func_0210c594(0x2C,data_02155c3c);f->D|=32;f->aa=A[i]; f->a[0]=(w>>12)+F;f->b[0]=(C>>12)-F; f->a[1]=(n>>12)+F;f->b[1]=(G>>12)-F;
{zz=((ac*)aI)->v+((B[1]+1)<<12);f->x=((ac*)aI)->s+((B[0]-1)<<12);f->y=0;f->z=zz;} func_020477c0(((ac*)aI),f);r=TRUE;}}break;}case 4:{if(((ac*)aI)->id==0&&(((ac*)aI)->D&0x20000)!=0){break;
}if(((ac*)aI)->at==0x1483){break;}h[0]=F+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-F; h[1]=((G-((ac*)aI)->v)>>12)-F;k[1]=F+((n-((ac*)aI)->v)>>12);{s32 R;s32 P;s32 U;s32 Q;s32 V;register s32 W;f32 E;R=c[0]-h[0];U=c[1]-h[1];P=m[0]-c[0]; Q=m[1]-c[1];W=k[0]-h[0];V=k[1]-h[1];E=(f32)(P*V-Q*W);if(0.0f!=E){register f32 t=(f32)((U*W-R*V)*100)/E; f32 u=(f32)((U*P-R*Q)*100)/E;if(t<0.0||100.0<t||u<0.0||100.0<u){d=FALSE; }else{volatile f32 bx,by;bx=(f32)c[0];B[0]=(s32)(bx+((f32)P*t)/100.0f); by=(f32)c[1];B[1]=(s32)(by+((f32)Q*t)/100.0f);d=TRUE;}}else{d=FALSE;}} if(d){f=(o*)func_0210c594(0x2C,data_02155c3c);f->D|=64;
f->aa=A[i]; f->a[0]=(w>>12)+F;f->b[0]=(C>>12)-F; f->a[1]=(G>>12)-F;f->b[1]=(n>>12)+F;{zz=((ac*)aI)->v+((B[1]-1)<<12);f->x=((ac*)aI)->s+((B[0]-1)<<12);f->y=0;f->z=zz;} func_020477c0(((ac*)aI),f);r=TRUE; break;}q=FALSE;h[0]=(w-((ac*)aI)->s)>>12;k[0]=(w-((ac*)aI)->s)>>12;
h[1]=F+((n-((ac*)aI)->v)>>12);k[1]=((G-((ac*)aI)->v)>>12)-F;{s32 R;s32 P;s32 U;s32 Q;s32 V;register s32 W;f32 E;R=c[0]-h[0];U=c[1]-h[1];P=m[0]-c[0]; Q=m[1]-c[1];W=k[0]-h[0];V=k[1]-h[1];E=(f32)(P*V-Q*W);if(0.0f!=E){register f32 t=(f32)((U*W-R*V)*100)/E; f32 u=(f32)((U*P-R*Q)*100)/E;if(t<0.0||100.0<t||u<0.0||100.0<u){d=FALSE; }else{volatile f32 bx,by;bx=(f32)c[0];B[0]=(s32)(bx+((f32)P*t)/100.0f); by=(f32)c[1];B[1]=(s32)(by+((f32)Q*t)/100.0f);d=TRUE;}}else{d=FALSE;}} if(d){q=TRUE;}if(!q){h[0]=F+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-F;h[1]=(n-((ac*)aI)->v)>>12;
k[1]=(n-((ac*)aI)->v)>>12;{s32 R;s32 P;s32 U;s32 Q;s32 V;register s32 W;f32 E;R=c[0]-h[0];U=c[1]-h[1];P=m[0]-c[0]; Q=m[1]-c[1];W=k[0]-h[0];V=k[1]-h[1];E=(f32)(P*V-Q*W);if(0.0f!=E){register f32 t=(f32)((U*W-R*V)*100)/E; f32 u=(f32)((U*P-R*Q)*100)/E;if(t<0.0||100.0<t||u<0.0||100.0<u){d=FALSE; }else{volatile f32 bx,by;bx=(f32)c[0];B[0]=(s32)(bx+((f32)P*t)/100.0f); by=(f32)c[1];B[1]=(s32)(by+((f32)Q*t)/100.0f);d=TRUE;}}else{d=FALSE;}} if(d){q=TRUE;}}if(q){c[0]=0;c[1]=0;m[0]=B[0]-32;m[1]=B[1]-32;
h[0]=F+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-F; h[1]=((G-((ac*)aI)->v)>>12)-F;k[1]=F+((n-((ac*)aI)->v)>>12);{s32 R;s32 P;s32 U;s32 Q;s32 V;register s32 W;f32 E;R=c[0]-h[0];U=c[1]-h[1];P=m[0]-c[0]; Q=m[1]-c[1];W=k[0]-h[0];V=k[1]-h[1];E=(f32)(P*V-Q*W);if(0.0f!=E){register f32 t=(f32)((U*W-R*V)*100)/E; f32 u=(f32)((U*P-R*Q)*100)/E;if(t<0.0||100.0<t||u<0.0||100.0<u){d=FALSE; }else{volatile f32 bx,by;bx=(f32)c[0];B[0]=(s32)(bx+((f32)P*t)/100.0f); by=(f32)c[1];B[1]=(s32)(by+((f32)Q*t)/100.0f);d=TRUE;}}else{d=FALSE;}} if(d){f=(o*)func_0210c594(0x2C,data_02155c3c);f->D|=64;f->aa=A[i]; f->a[0]=(w>>12)+F;f->b[0]=(C>>12)-F; f->a[1]=(G>>12)-F;f->b[1]=(n>>12)+F;
{zz=((ac*)aI)->v+((B[1]-1)<<12);f->x=((ac*)aI)->s+((B[0]-1)<<12);f->y=0;f->z=zz;} func_020477c0(((ac*)aI),f);r=TRUE;}}break;}case 5:{if(((ac*)aI)->id==0&&(((ac*)aI)->D&0x20000)!=0){break;
}if(((ac*)aI)->at==0x1483){break;}h[0]=F+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-F; h[1]=F+((n-((ac*)aI)->v)>>12);k[1]=((G-((ac*)aI)->v)>>12)-F;{s32 R;s32 P;s32 U;s32 Q;s32 V;register s32 W;f32 E;R=c[0]-h[0];U=c[1]-h[1];P=m[0]-c[0]; Q=m[1]-c[1];W=k[0]-h[0];V=k[1]-h[1];E=(f32)(P*V-Q*W);if(0.0f!=E){register f32 t=(f32)((U*W-R*V)*100)/E; f32 u=(f32)((U*P-R*Q)*100)/E;if(t<0.0||100.0<t||u<0.0||100.0<u){d=FALSE; }else{volatile f32 bx,by;bx=(f32)c[0];B[0]=(s32)(bx+((f32)P*t)/100.0f); by=(f32)c[1];B[1]=(s32)(by+((f32)Q*t)/100.0f);d=TRUE;}}else{d=FALSE;}} if(d){f=(o*)func_0210c594(0x2C,data_02155c3c);f->D|=128;
f->aa=A[i]; f->a[0]=(w>>12)+F;f->b[0]=(C>>12)-F; f->a[1]=(n>>12)+F;f->b[1]=(G>>12)-F;{zz=((ac*)aI)->v+((B[1]-1)<<12);f->x=((ac*)aI)->s+((B[0]+1)<<12);f->y=0;f->z=zz;} func_020477c0(((ac*)aI),f);r=TRUE; break;}q=FALSE;h[0]=(C-((ac*)aI)->s)>>12;k[0]=(C-((ac*)aI)->s)>>12;
h[1]=F+((n-((ac*)aI)->v)>>12);k[1]=((G-((ac*)aI)->v)>>12)-F;{s32 R;s32 P;s32 U;s32 Q;s32 V;register s32 W;f32 E;R=c[0]-h[0];U=c[1]-h[1];P=m[0]-c[0]; Q=m[1]-c[1];W=k[0]-h[0];V=k[1]-h[1];E=(f32)(P*V-Q*W);if(0.0f!=E){register f32 t=(f32)((U*W-R*V)*100)/E; f32 u=(f32)((U*P-R*Q)*100)/E;if(t<0.0||100.0<t||u<0.0||100.0<u){d=FALSE; }else{volatile f32 bx,by;bx=(f32)c[0];B[0]=(s32)(bx+((f32)P*t)/100.0f); by=(f32)c[1];B[1]=(s32)(by+((f32)Q*t)/100.0f);d=TRUE;}}else{d=FALSE;}} if(d){q=TRUE;}if(!q){h[0]=F+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-F;h[1]=(n-((ac*)aI)->v)>>12;
k[1]=(n-((ac*)aI)->v)>>12;{s32 R;s32 P;s32 U;s32 Q;s32 V;register s32 W;f32 E;R=c[0]-h[0];U=c[1]-h[1];P=m[0]-c[0]; Q=m[1]-c[1];W=k[0]-h[0];V=k[1]-h[1];E=(f32)(P*V-Q*W);if(0.0f!=E){register f32 t=(f32)((U*W-R*V)*100)/E; f32 u=(f32)((U*P-R*Q)*100)/E;if(t<0.0||100.0<t||u<0.0||100.0<u){d=FALSE; }else{volatile f32 bx,by;bx=(f32)c[0];B[0]=(s32)(bx+((f32)P*t)/100.0f); by=(f32)c[1];B[1]=(s32)(by+((f32)Q*t)/100.0f);d=TRUE;}}else{d=FALSE;}} if(d){q=TRUE;}}if(q){c[0]=0;c[1]=0;m[0]=B[0]+32;m[1]=B[1]-32;
h[0]=F+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-F; h[1]=F+((n-((ac*)aI)->v)>>12);k[1]=((G-((ac*)aI)->v)>>12)-F;{s32 R;s32 P;s32 U;s32 Q;s32 V;register s32 W;f32 E;R=c[0]-h[0];U=c[1]-h[1];P=m[0]-c[0]; Q=m[1]-c[1];W=k[0]-h[0];V=k[1]-h[1];E=(f32)(P*V-Q*W);if(0.0f!=E){register f32 t=(f32)((U*W-R*V)*100)/E; f32 u=(f32)((U*P-R*Q)*100)/E;if(t<0.0||100.0<t||u<0.0||100.0<u){d=FALSE; }else{volatile f32 bx,by;bx=(f32)c[0];B[0]=(s32)(bx+((f32)P*t)/100.0f); by=(f32)c[1];B[1]=(s32)(by+((f32)Q*t)/100.0f);d=TRUE;}}else{d=FALSE;}} if(d){f=(o*)func_0210c594(0x2C,data_02155c3c);f->D|=128;f->aa=A[i]; f->a[0]=(w>>12)+F;f->b[0]=(C>>12)-F; f->a[1]=(n>>12)+F;f->b[1]=(G>>12)-F;
{zz=((ac*)aI)->v+((B[1]-1)<<12);f->x=((ac*)aI)->s+((B[0]+1)<<12);f->y=0;f->z=zz;} func_020477c0(((ac*)aI),f);r=TRUE;}}break;}}}if(!r){goto as;}I=NULL;ad=0x20000;aj=ad;for(f=((ac*)aI)->aw;
f;f=f->next){R=((ac*)aI)->x-f->x;dz=((ac*)aI)->z-f->z;if((aj>=0?aj:-aj)+(ad>=0?ad:-ad)>(R>=0?R:-R)+(dz>=0?dz:-dz)){
aj=R;ad=dz;I=f;}}if(!I){goto ab;}((ac*)aI)->x=I->x;((ac*)aI)->z=I->z;J[0]=((ac*)aI)->X>>12;
J[1]=((ac*)aI)->M>>12;Z[0]=I->a[0];Z[1]=I->a[1];ae[0]=I->b[0];ae[1]=I->b[1];func_02047778(((ac*)aI));
if(aB==0){{s32 ak[3];s32 C,G,w,n;s32 N,S,O,T,x,z;u8 Y;u8*aC=gFieldMgr;
if(!data_02160aec||(((ac*)aI)->D&0x1000000)!=0){goto an;}ak[0]=((ac*)aI)->x;ak[1]=((ac*)aI)->y;ak[2]=((ac*)aI)->z;
ak[0]+=-(gSinCosTable[(((((ac*)aI)->ag+0)%0x10000)>>4)*2+1]*2);ak[2]+=gSinCosTable[(((((ac*)aI)->ag+0)%0x10000)>>4)*2]*2;
N=ak[0]/0x10000-1;S=N+2;O=ak[2]/0x10000-1;T=O+2;if(N<*(s32*)(data_02160aec+0x58BC8)){
N=*(s32*)(data_02160aec+0x58BC8);}if(S>=*(s32*)(data_02160aec+0x58BCC)){S=*(s32*)(data_02160aec+0x58BCC);
}if(O<*(s32*)(data_02160aec+0x58BD0)){O=*(s32*)(data_02160aec+0x58BD0);}if(T>=*(s32*)(data_02160aec+0x58BD4)){
T=*(s32*)(data_02160aec+0x58BD4);}for(z=T;z>=O;z--){for(x=S;x>=N;x--){Y=((tile*)(data_02160aec+((x+z**(s16*)(data_02160aec+0x58D36)))*0xC))->type;
C=x<<16;w=(x<<16)+0x10000;G=z<<16;n=(z<<16)+0x10000; if(C<=ak[0]&&ak[0]<=w&&G<=ak[2]&&ak[2]<=n){switch(Y){case 1:case 6:case 7:((ac*)aI)->x-=-(gSinCosTable[(((((ac*)aI)->ag+0)%0x10000)>>4)*2+1]*2);
((ac*)aI)->z-=gSinCosTable[(((((ac*)aI)->ag+0)%0x10000)>>4)*2]*2;goto an;}}}}}an:;{s32 ak[3];s32 C,G,w,n;
s32 N,S,O,T,x,z;u8 Y;u8*aC=gFieldMgr;if(!data_02160aec||(((ac*)aI)->D&0x1000000)!=0){
goto af;}ak[0]=((ac*)aI)->x;ak[1]=((ac*)aI)->y;ak[2]=((ac*)aI)->z;ak[0]+=-(gSinCosTable[(((((ac*)aI)->ag+32768)%0x10000)>>4)*2+1]*2);
ak[2]+=gSinCosTable[(((((ac*)aI)->ag+32768)%0x10000)>>4)*2]*2;N=ak[0]/0x10000-1;S=N+2;O=ak[2]/0x10000-1;
T=O+2;if(N<*(s32*)(data_02160aec+0x58BC8)){N=*(s32*)(data_02160aec+0x58BC8);}if(S>=*(s32*)(data_02160aec+0x58BCC)){
S=*(s32*)(data_02160aec+0x58BCC);}if(O<*(s32*)(data_02160aec+0x58BD0)){O=*(s32*)(data_02160aec+0x58BD0);
}if(T>=*(s32*)(data_02160aec+0x58BD4)){T=*(s32*)(data_02160aec+0x58BD4);}for(z=T;z>=O;z--){for(x=S;
x>=N;x--){Y=((tile*)(data_02160aec+((x+z**(s16*)(data_02160aec+0x58D36)))*0xC))->type;C=x<<16;w=(x<<16)+0x10000;G=z<<16;n=(z<<16)+0x10000; if(C<=ak[0]&&ak[0]<=w&&G<=ak[2]&&ak[2]<=n){
switch(Y){case 1:case 6:case 7:((ac*)aI)->x-=-(gSinCosTable[(((((ac*)aI)->ag+32768)%0x10000)>>4)*2+1]*2);
((ac*)aI)->z-=gSinCosTable[(((((ac*)aI)->ag+32768)%0x10000)>>4)*2]*2;goto af;}}}}}af:;}if(aB!=0){
return;}{struct{s32 L[2];s32 ai[2];s32 aA[2];s32 av[2];}p;s32 aq;s32 ag;
s32 aD,aE;p.L[0]=ae[0]-Z[0];p.L[1]=ae[1]-Z[1];p.ai[0]=J[0]-Z[0];p.ai[1]=J[1]-Z[1];
aq=_s32_div_f((p.L[0]*p.ai[0]+p.L[1]*p.ai[1])*100,p.L[0]*p.L[0]+p.L[1]*p.L[1]);
if((f64)aq<0.0||(f64)aq>100.0){d=FALSE;}else{p.aA[0]=(p.L[0]*aq)/100;p.aA[1]=(p.L[1]*aq)/100;
p.av[0]=Z[0]+p.aA[0];p.av[1]=Z[1]+p.aA[1];ag=func_02002404(p.L[0],p.L[1]);
aD=gSinCosTable[(((ag+0x8000)%0x10000)>>4)*2+1]>>12;aE=gSinCosTable[(((ag+0x8000)%0x10000)>>4)*2]>>12;
if(p.L[0]*p.ai[1]-p.L[1]*p.ai[0]<0){J[0]=p.av[0]+aD;J[1]=p.av[1]-aE;}else{
J[0]=p.av[0]-aD;J[1]=p.av[1]+aE;}d=TRUE;}}if(!d){goto ab;}if(((ac*)aI)->id==0&&(((ac*)aI)->D&0x20000)!=0){
goto ab;}if(((ac*)aI)->at==0x1483){goto ab;}((ac*)aI)->s=((ac*)aI)->x;((ac*)aI)->oldY=((ac*)aI)->y;((ac*)aI)->v=((ac*)aI)->z;((ac*)aI)->al=(J[0]<<12)-((ac*)aI)->x;
((ac*)aI)->am=(J[1]<<12)-((ac*)aI)->z;{M=((ac*)aI)->z+((ac*)aI)->am;((ac*)aI)->X=((ac*)aI)->x+((ac*)aI)->al;((ac*)aI)->aG=0;((ac*)aI)->M=M;
}}{s32 N,S,O,T;s32 x,z;u32 K;u32 i,j;s32 C,G,w,n;u8 Y,ao;u32 H;s32 m[2],c[2];
s32 k[2],h[2],B[2];s32 J[2],Z[2],ae[2];o*I=NULL;BOOL r=FALSE;
u32 l=0;u32 A[20]={0};u8*aC=gFieldMgr;if(!data_02160aec||(u8)(aB+1)==2){goto ab;
}if((((ac*)aI)->D&0x1000000)!=0){((ac*)aI)->x+=((ac*)aI)->al;((ac*)aI)->z+=((ac*)aI)->am;goto ab;}N=((ac*)aI)->s/0x10000-1;
S=N+2;O=((ac*)aI)->v/0x10000-1;T=O+2;if(N<*(s32*)(data_02160aec+0x58BC8)){N=*(s32*)(data_02160aec+0x58BC8);
}if(S>=*(s32*)(data_02160aec+0x58BCC)){S=*(s32*)(data_02160aec+0x58BCC);}if(O<*(s32*)(data_02160aec+0x58BD0)){
O=*(s32*)(data_02160aec+0x58BD0);}if(T>=*(s32*)(data_02160aec+0x58BD4)){T=*(s32*)(data_02160aec+0x58BD4);
}for(z=T;z>=O;z--){for(x=S;x>=N;x--){K=x+z**(s16*)(data_02160aec+0x58D36);Y=((tile*)(data_02160aec+(K)*0xC))->type;C=x<<16;w=(x<<16)+0x10000;G=z<<16;n=(z<<16)+0x10000; if(Y>=2&&Y<=5&&C<=((ac*)aI)->s&&((ac*)aI)->s<=w&&G<=((ac*)aI)->v&&((ac*)aI)->v<=n){
A[l]=K;l++;}}}N=((ac*)aI)->X/0x10000-1;S=N+2;O=((ac*)aI)->M/0x10000-1;T=O+2;if(N<*(s32*)(data_02160aec+0x58BC8)){
N=*(s32*)(data_02160aec+0x58BC8);}if(S>=*(s32*)(data_02160aec+0x58BCC)){S=*(s32*)(data_02160aec+0x58BCC);
}if(O<*(s32*)(data_02160aec+0x58BD0)){O=*(s32*)(data_02160aec+0x58BD0);}if(T>=*(s32*)(data_02160aec+0x58BD4)){
T=*(s32*)(data_02160aec+0x58BD4);}for(z=T;z>=O;z--){for(x=S;x>=N;x--){K=x+z**(s16*)(data_02160aec+0x58D36);Y=((tile*)(data_02160aec+(K)*0xC))->type;
C=x<<16;w=(x<<16)+0x10000;G=z<<16;n=(z<<16)+0x10000; if(Y!=0xFF&&C<=((ac*)aI)->X&&((ac*)aI)->X<=w&&G<=((ac*)aI)->M&&((ac*)aI)->M<=n){A[l]=K;l++;ao=((tile*)(data_02160aec+K*0xC))->sub;
if(ao==0xFF){continue;}switch(ao){case 1:A[l]=(x+1)+(z)**(s16*)(data_02160aec+0x58D36);l++;A[l]=(x)+(z+1)**(s16*)(data_02160aec+0x58D36);l++;break;case 2:A[l]=(x-1)+(z)**(s16*)(data_02160aec+0x58D36);
l++;A[l]=(x)+(z+1)**(s16*)(data_02160aec+0x58D36);l++;break;case 3:A[l]=(x+1)+(z)**(s16*)(data_02160aec+0x58D36);l++;A[l]=(x)+(z-1)**(s16*)(data_02160aec+0x58D36);
l++;break;case 4:A[l]=(x-1)+(z)**(s16*)(data_02160aec+0x58D36);l++;A[l]=(x)+(z-1)**(s16*)(data_02160aec+0x58D36);l++;break;case 5:A[l]=(x)+(z-1)**(s16*)(data_02160aec+0x58D36);
l++;break;case 6:A[l]=(x)+(z+1)**(s16*)(data_02160aec+0x58D36);l++;break;case 7:A[l]=(x+1)+(z)**(s16*)(data_02160aec+0x58D36);l++;
break;case 8:A[l]=(x-1)+(z)**(s16*)(data_02160aec+0x58D36);l++;break;}}}}for(i=0;i<l;i++){aH=A[i];
for(j=1;j<l;j++){if(aH==A[j]&&i!=j&&A[j]!=0){A[j]=0;}}}if(l!=0){au=1;
ap=1;for(;;){if(A[au]==0){A[au]=A[au+ap];A[au+ap]=0;ap++;if((s32)(au+ap)>=16){
break;}}else{ap=1;au++;}}l=au;}for(i=0;i<l;i++){x=A[i]%*(s16*)(data_02160aec+0x58D36);z=A[i]/ *(s16*)(data_02160aec+0x58D36);C=x<<16;w=(x<<16)+0x10000;G=z<<16;n=(z<<16)+0x10000; c[0]=0;
c[1]=0;m[0]=(((ac*)aI)->X-((ac*)aI)->s)>>12;m[1]=(((ac*)aI)->M-((ac*)aI)->v)>>12;Y=((tile*)(data_02160aec+(A[i])*0xC))->type;H=0;
switch(Y){case 1:case 6:case 7:case 8:case 9:case 10:{switch(Y){case 6:H|=0xA;break;case 7:H|=5;break;}if((H&1)==0){h[0]=(w-((ac*)aI)->s)>>12;k[0]=(w-((ac*)aI)->s)>>12;h[1]=8+((n-((ac*)aI)->v)>>12);k[1]=((G-((ac*)aI)->v)>>12)-8;d=func_020508fc(c,m,h,k,B); if(d){f=(o*)func_0210c594(0x2C,data_02155c3c);f->D|=1;f->aa=A[i]; f->a[0]=w>>12;
f->b[0]=w>>12;f->a[1]=(n>>12)+8;f->b[1]=(G>>12)-8; {zz=((ac*)aI)->v+((B[1])<<12);f->x=((ac*)aI)->s+((B[0])<<12);f->y=0;f->z=zz;} func_020477c0(((ac*)aI),f);r=TRUE; H|=4;}}if((H&2)==0){h[0]=8+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-8; h[1]=(n-((ac*)aI)->v)>>12;k[1]=(n-((ac*)aI)->v)>>12;d=func_020508fc(c,m,h,k,B);if(d){f=(o*)func_0210c594(0x2C,data_02155c3c);
f->D|=2;f->aa=A[i]; f->a[0]=(w>>12)+8;f->b[0]=(C>>12)-8; f->a[1]=n>>12;f->b[1]=n>>12;{zz=((ac*)aI)->v+((B[1])<<12);f->x=((ac*)aI)->s+((B[0])<<12);f->y=0;f->z=zz;} func_020477c0(((ac*)aI),f);r=TRUE; H|=8;}}if((H&4)==0){h[0]=(C-((ac*)aI)->s)>>12;k[0]=(C-((ac*)aI)->s)>>12;h[1]=8+((n-((ac*)aI)->v)>>12);k[1]=((G-((ac*)aI)->v)>>12)-8;d=func_020508fc(c,m,h,k,B); if(d){
f=(o*)func_0210c594(0x2C,data_02155c3c);f->D|=4;f->aa=A[i]; f->a[0]=C>>12;f->b[0]=C>>12;f->a[1]=(n>>12)+8;f->b[1]=(G>>12)-8; {zz=((ac*)aI)->v+((B[1])<<12);f->x=((ac*)aI)->s+((B[0])<<12);f->y=0;f->z=zz;} func_020477c0(((ac*)aI),f);r=TRUE;}}if((H&8)==0){h[0]=8+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-8; h[1]=(G-((ac*)aI)->v)>>12;k[1]=(G-((ac*)aI)->v)>>12;
d=func_020508fc(c,m,h,k,B);if(d){f=(o*)func_0210c594(0x2C,data_02155c3c);f->D|=8;f->aa=A[i]; f->a[0]=(w>>12)+8;f->b[0]=(C>>12)-8; f->a[1]=G>>12;f->b[1]=G>>12;{zz=((ac*)aI)->v+((B[1])<<12);f->x=((ac*)aI)->s+((B[0])<<12);f->y=0;f->z=zz;} func_020477c0(((ac*)aI),f);r=TRUE;}}if(((((ac*)aI)->D&0x40)!=0||(((ac*)aI)->D&0x80)!=0)&&((ac*)aI)->id==0&&data_02162908[2]==0){
((ac*)aI)->D&=~0x40;((ac*)aI)->D&=~0x80;}break;}case 2:{if(((ac*)aI)->id==0&&(((ac*)aI)->D&0x20000)!=0){
break;}if(((ac*)aI)->at==0x1483){break;}h[0]=8+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-8; h[1]=((G-((ac*)aI)->v)>>12)-8;k[1]=8+((n-((ac*)aI)->v)>>12);d=func_020508fc(c,m,h,k,B);if(d){f=(o*)func_0210c594(0x2C,data_02155c3c);
f->D|=16;f->aa=A[i]; f->a[0]=(w>>12)+8;f->b[0]=(C>>12)-8; f->a[1]=(G>>12)-8;f->b[1]=(n>>12)+8;{zz=((ac*)aI)->v+((B[1]+1)<<12);f->x=((ac*)aI)->s+((B[0]+1)<<12);f->y=0;f->z=zz;} func_020477c0(((ac*)aI),f);r=TRUE; break;}q=FALSE;h[0]=(C-((ac*)aI)->s)>>12;
k[0]=(C-((ac*)aI)->s)>>12;h[1]=8+((n-((ac*)aI)->v)>>12);k[1]=((G-((ac*)aI)->v)>>12)-8;d=func_020508fc(c,m,h,k,B); if(d){q=TRUE;}if(!q){h[0]=8+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-8; h[1]=(G-((ac*)aI)->v)>>12;k[1]=(G-((ac*)aI)->v)>>12;d=func_020508fc(c,m,h,k,B);if(d){q=TRUE;}}if(q){
c[0]=0;c[1]=0;m[0]=B[0]+32;m[1]=B[1]+32;h[0]=8+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-8; h[1]=((G-((ac*)aI)->v)>>12)-8;k[1]=8+((n-((ac*)aI)->v)>>12);d=func_020508fc(c,m,h,k,B);
if(d){f=(o*)func_0210c594(0x2C,data_02155c3c);f->D|=16;f->aa=A[i]; f->a[0]=(w>>12)+8;f->b[0]=(C>>12)-8; f->a[1]=(G>>12)-8;f->b[1]=(n>>12)+8;{zz=((ac*)aI)->v+((B[1]+1)<<12);f->x=((ac*)aI)->s+((B[0]+1)<<12);f->y=0;f->z=zz;} func_020477c0(((ac*)aI),f);r=TRUE;}}break;}case 3:{
BOOL q;if(((ac*)aI)->id==0&&(((ac*)aI)->D&0x20000)!=0){break;}if(((ac*)aI)->at==0x1483){break;}
h[0]=8+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-8; h[1]=8+((n-((ac*)aI)->v)>>12);k[1]=((G-((ac*)aI)->v)>>12)-8;d=func_020508fc(c,m,h,k,B); if(d){f=(o*)func_0210c594(0x2C,data_02155c3c);f->D|=32;f->aa=A[i]; f->a[0]=(w>>12)+8;f->b[0]=(C>>12)-8; f->a[1]=(n>>12)+8;f->b[1]=(G>>12)-8; {zz=((ac*)aI)->v+((B[1]+1)<<12);f->x=((ac*)aI)->s+((B[0]-1)<<12);f->y=0;f->z=zz;} func_020477c0(((ac*)aI),f);r=TRUE; break;}q=FALSE;h[0]=(w-((ac*)aI)->s)>>12;k[0]=(w-((ac*)aI)->s)>>12;
h[1]=8+((n-((ac*)aI)->v)>>12);k[1]=((G-((ac*)aI)->v)>>12)-8;d=func_020508fc(c,m,h,k,B); if(d){q=TRUE;}if(!q){h[0]=8+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-8; h[1]=(G-((ac*)aI)->v)>>12;k[1]=(G-((ac*)aI)->v)>>12;d=func_020508fc(c,m,h,k,B);if(d){q=TRUE;}}if(q){c[0]=0;
c[1]=0;m[0]=B[0]-32;m[1]=B[1]+32;h[0]=8+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-8; h[1]=8+((n-((ac*)aI)->v)>>12);k[1]=((G-((ac*)aI)->v)>>12)-8;d=func_020508fc(c,m,h,k,B); if(d){f=(o*)func_0210c594(0x2C,data_02155c3c);f->D|=32;f->aa=A[i]; f->a[0]=(w>>12)+8;f->b[0]=(C>>12)-8; f->a[1]=(n>>12)+8;f->b[1]=(G>>12)-8; {zz=((ac*)aI)->v+((B[1]+1)<<12);f->x=((ac*)aI)->s+((B[0]-1)<<12);f->y=0;f->z=zz;} func_020477c0(((ac*)aI),f);r=TRUE;}
}break;}case 4:{if(((ac*)aI)->id==0&&(((ac*)aI)->D&0x20000)!=0){break;}if(((ac*)aI)->at==0x1483){
break;}h[0]=8+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-8; h[1]=((G-((ac*)aI)->v)>>12)-8;k[1]=8+((n-((ac*)aI)->v)>>12);d=func_020508fc(c,m,h,k,B);if(d){f=(o*)func_0210c594(0x2C,data_02155c3c);f->D|=64;f->aa=A[i]; f->a[0]=(w>>12)+8;f->b[0]=(C>>12)-8; f->a[1]=(G>>12)-8;
f->b[1]=(n>>12)+8;{zz=((ac*)aI)->v+((B[1]-1)<<12);f->x=((ac*)aI)->s+((B[0]-1)<<12);f->y=0;f->z=zz;} func_020477c0(((ac*)aI),f);r=TRUE; break;}q=FALSE;h[0]=(w-((ac*)aI)->s)>>12;k[0]=(w-((ac*)aI)->s)>>12;h[1]=8+((n-((ac*)aI)->v)>>12);k[1]=((G-((ac*)aI)->v)>>12)-8;d=func_020508fc(c,m,h,k,B); if(d){q=TRUE;
}if(!q){h[0]=8+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-8; h[1]=(n-((ac*)aI)->v)>>12;k[1]=(n-((ac*)aI)->v)>>12;d=func_020508fc(c,m,h,k,B);if(d){q=TRUE;}}if(q){c[0]=0;c[1]=0;m[0]=B[0]-32;
m[1]=B[1]-32;h[0]=8+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-8; h[1]=((G-((ac*)aI)->v)>>12)-8;k[1]=8+((n-((ac*)aI)->v)>>12);d=func_020508fc(c,m,h,k,B);if(d){f=(o*)func_0210c594(0x2C,data_02155c3c);f->D|=64;f->aa=A[i]; f->a[0]=(w>>12)+8;f->b[0]=(C>>12)-8; f->a[1]=(G>>12)-8;
f->b[1]=(n>>12)+8;{zz=((ac*)aI)->v+((B[1]-1)<<12);f->x=((ac*)aI)->s+((B[0]-1)<<12);f->y=0;f->z=zz;} func_020477c0(((ac*)aI),f);r=TRUE;}}break;}case 5:{if(((ac*)aI)->id==0&&(((ac*)aI)->D&0x20000)!=0){
break;}if(((ac*)aI)->at==0x1483){break;}h[0]=8+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-8; h[1]=8+((n-((ac*)aI)->v)>>12);k[1]=((G-((ac*)aI)->v)>>12)-8;d=func_020508fc(c,m,h,k,B); if(d){f=(o*)func_0210c594(0x2C,data_02155c3c);f->D|=128;f->aa=A[i]; f->a[0]=(w>>12)+8;f->b[0]=(C>>12)-8; f->a[1]=(n>>12)+8;f->b[1]=(G>>12)-8; {zz=((ac*)aI)->v+((B[1]-1)<<12);f->x=((ac*)aI)->s+((B[0]+1)<<12);f->y=0;f->z=zz;} func_020477c0(((ac*)aI),f);r=TRUE; break;
}q=FALSE;h[0]=(C-((ac*)aI)->s)>>12;k[0]=(C-((ac*)aI)->s)>>12;h[1]=8+((n-((ac*)aI)->v)>>12);k[1]=((G-((ac*)aI)->v)>>12)-8;d=func_020508fc(c,m,h,k,B); if(d){q=TRUE;}if(!q){h[0]=8+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-8; h[1]=(n-((ac*)aI)->v)>>12;k[1]=(n-((ac*)aI)->v)>>12;d=func_020508fc(c,m,h,k,B);
if(d){q=TRUE;}}if(q){c[0]=0;c[1]=0;m[0]=B[0]+32;m[1]=B[1]-32;h[0]=8+((w-((ac*)aI)->s)>>12);k[0]=((C-((ac*)aI)->s)>>12)-8; h[1]=8+((n-((ac*)aI)->v)>>12);k[1]=((G-((ac*)aI)->v)>>12)-8;d=func_020508fc(c,m,h,k,B); if(d){
f=(o*)func_0210c594(0x2C,data_02155c3c);f->D|=128;f->aa=A[i]; f->a[0]=(w>>12)+8;f->b[0]=(C>>12)-8; f->a[1]=(n>>12)+8;f->b[1]=(G>>12)-8; {zz=((ac*)aI)->v+((B[1]-1)<<12);f->x=((ac*)aI)->s+((B[0]+1)<<12);f->y=0;f->z=zz;} func_020477c0(((ac*)aI),f);r=TRUE;}}break;}}}if(!r){goto ar;}I=NULL;ad=0x20000;
aj=ad;for(f=((ac*)aI)->aw;f;f=f->next){R=((ac*)aI)->x-f->x;dz=((ac*)aI)->z-f->z;
if((aj>=0?aj:-aj)+(ad>=0?ad:-ad)>(R>=0?R:-R)+(dz>=0?dz:-dz)){aj=R;ad=dz;
I=f;}}if(I){((ac*)aI)->x=I->x;((ac*)aI)->z=I->z;J[0]=((ac*)aI)->X>>12;J[1]=((ac*)aI)->M>>12;Z[0]=I->a[0];
Z[1]=I->a[1];ae[0]=I->b[0];ae[1]=I->b[1];func_02047778(((ac*)aI));if((u8)(aB+1)==0){
func_02050b0c(aI,0);func_02050b0c(aI,0x8000);}if((u8)(aB+1)!=0){goto ab;
}if(func_02050e2c(J,Z,ae)){if(((ac*)aI)->id==0&&(((ac*)aI)->D&0x20000)!=0){goto ah;}if(((ac*)aI)->at==0x1483){
goto ah;}((ac*)aI)->s=((ac*)aI)->x;((ac*)aI)->oldY=((ac*)aI)->y;((ac*)aI)->v=((ac*)aI)->z;((ac*)aI)->al=(J[0]<<12)-((ac*)aI)->x;((ac*)aI)->am=(J[1]<<12)-((ac*)aI)->z;
{M=((ac*)aI)->z+((ac*)aI)->am;((ac*)aI)->X=((ac*)aI)->x+((ac*)aI)->al;((ac*)aI)->aG=0;((ac*)aI)->M=M;}func_020495fc(aI,(u8)((u8)(aB+1)+1));
}}}ah:if(((ac*)aI)->aF){((ac*)aI)->az|=8;}if(((((ac*)aI)->D&0x40)!=0||(((ac*)aI)->D&0x80)!=0)&&((ac*)aI)->id==0&&data_02162908[2]==0){
((ac*)aI)->D&=~0x40;((ac*)aI)->D&=~0x80;}goto ab;ar:((ac*)aI)->x+=((ac*)aI)->al;((ac*)aI)->z+=((ac*)aI)->am;if(((ac*)aI)->aF){
((ac*)aI)->az&=0xF7;}ab:if(((ac*)aI)->aF){((ac*)aI)->az|=8;}if(((((ac*)aI)->D&0x40)!=0||(((ac*)aI)->D&0x80)!=0)&&((ac*)aI)->id==0&&data_02162908[2]==0){
((ac*)aI)->D&=~0x40;((ac*)aI)->D&=~0x80;}return;as:((ac*)aI)->x+=((ac*)aI)->al;((ac*)aI)->z+=((ac*)aI)->am;if(((ac*)aI)->aF){
((ac*)aI)->az&=0xF7;}
}
#pragma pop

