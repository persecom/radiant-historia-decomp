typedef struct {u8 pad[0xBC8];u8 type,sub;} tile;
typedef struct o{u32 D;s32 aa;s32 x,y,z;s32 a[2];s32 b[2];struct o*prev;struct o*next;}o;
typedef struct ac{s32 x,y,z;u8 pad0C[0x24];s32 al,deltaY,am;u8 pad3C[0x52];u16 at;u16 id;u16 ag;u8 pad94[0x10];u8 az;u8 padA5[7];u32 D;u8 padB0[4];u8 count;u8 padB5[3];o*aw;u8 padBC[0x14];void*aF;s32 s,oldY,v;s32 X,aG,M;}ac;
extern u8*data_021600bc;extern u8*data_02160aec;extern s32 data_02155c3c;
extern u16 data_02162908[];extern s16 data_0213a394[];
extern void*func_0210c594(u32,s32);extern void func_020477c0(void*,void*);extern void func_02047778(void*);
extern void func_02050b0c(u8*,s32);extern BOOL func_020508fc(s32*,s32*,s32*,s32*,s32*);
extern BOOL func_02050e2c(s32*,s32*,s32*);extern s32 _s32_div_f(s32,s32);extern s32 func_02002404(s32,s32);
{register o*f=NULL;register s32 e;register u32 l;register s32 F;register u32 i;register s32 x;
s32 N,S,O,T,z;u32 K;s32 C,G,w,n;u8 Y,ao;u32 H;BOOL d;s32 m[2],c[2],k[2],h[2],B[2];
s32 J[2],Z[2],ae[2];s32 aj,ad;o*I=NULL;BOOL r=FALSE;u32 A[20]={0};u8*aC;
l=0;aC=data_021600bc;if(!data_02160aec){return;}if(aB==2){return;}
if((((ac*)aI)->D&0x1000000)!=0){((ac*)aI)->x+=((ac*)aI)->al;((ac*)aI)->z+=((ac*)aI)->am;return;}
((ac*)aI)->x+=((ac*)aI)->al;((ac*)aI)->z+=((ac*)aI)->am;
}
