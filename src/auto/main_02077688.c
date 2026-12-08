/* 2 functions from 0x02077688 to 0x020783E8 (main), found by ds-decomp. */
#include "common.h"
typedef struct { s32 x,y,z; } Vec_02077688;
typedef struct { u8 *head; u8 *tail; u16 count,offset; } List_02077688;
extern u8 *data_021600ac;
extern u32 data_02155c3c,gLcgState[3];
extern void *func_0210c594(u32,u32);
extern u16 func_02043964(u16);
extern u8 *func_02047820(u16);
extern s32 func_020ddc8c(void*,void*),func_0210c2f4(void*,void*);
extern u16 func_020d7ab8(s32,s32,s32);
extern s32 func_020d7c8c(s32,s32,s32,u32,u16,s16*,s32*);

extern u8 *data_02160204;
extern u16 data_021626aa;
extern s16 gSinCosTable[];
extern u16 gCameraYaw;
extern u16 data_02151fca;
#pragma push
#pragma optimization_level 4
void func_02077688(void) {
List_02077688 a,b,c;
Vec_02077688 pos,other;
u16 ids[3]={0,0,0};
s16 cell;
u32 value;
u8 order=0,count=order,groups=count;
u8 *node,*scan; u8 *player=*(u8**)(data_021600ac+0x68);
List_02077688 *result=func_0210c594(12,data_02155c3c);
s32 angle; u8 *actor;
func_021167ac(&a,20);func_021167ac(&b,20);func_021167ac(&c,20);func_021167ac(result,8);
for(actor=*(u8**)(data_02160204+0xe8);actor;actor=*(u8**)(actor+0x134)){
if(*(u16*)(actor+0x90) && *(u8**)(actor+0xd0) && func_02043964(*(u16*)(actor+0x90))){
pos=*(Vec_02077688*)player;other=*(Vec_02077688*)actor;
angle=(func_020ddc8c(player,actor)%65536)>>4;
pos.x+=player[0x9d]*gSinCosTable[angle*2];pos.z+=player[0x9d]*gSinCosTable[angle*2+1];
angle=(func_020ddc8c(actor,player)%65536)>>4;
other.x+=actor[0x9d]*gSinCosTable[angle*2];other.z+=actor[0x9d]*gSinCosTable[angle*2+1];
if(func_0210c2f4(&pos,&other)<0x50000){
node=func_0210c594(28,data_02155c3c);
*(u16*)(node+2)=*(u16*)(actor+0x90);*(u16*)node=*(u16*)(actor+0x8e);
*(u16*)(node+4)=(*(u8**)(actor+0xd0))[0x18];
*(u16*)(node+10)=func_02043964(*(u16*)(actor+0x90));
*(s32*)(node+12)=func_0210c2f4(&pos,&other);
func_021167f0(&a,node);count++;
}}}
while(count){
u32 id=0;s32 nearest=0;
u8 *s;for(s=a.head;s;s=*(u8**)(s+24)){
if(nearest){if(*(s32*)(s+12)<nearest){nearest=*(s32*)(s+12);id=*(u16*)(s+2);}}
else {id=*(u16*)(s+2);nearest=*(s32*)(s+12);}
}
u8 *nxt;for(node=a.head;node;node=nxt){
nxt=*(u8**)(node+24);
if(*(u16*)(node+2)==id){node[16]=order;linked_list_remove(&a,node);func_021167f0(&b,node);break;}
}
order++;count--;
}
order=0;
if(data_02160204[0x8d]!=1){
actor=func_02047820(*(u16*)(b.head+2));
if(actor){
s32 x=*(u16*)(player+0x92)/182,y=*(u16*)(actor+0x92)/182;
s32 d=x-y,ad=d<0?-d:d;
if(ad<90 || ((d=x+360-y)<0?-d:d)<90 || ((d=x-y-360)<0?-d:d)<90){
angle=func_020ddc8c(player,actor);
x=*(u16*)(player+0x92)/182;
if(x>=120 && x<240){
if(angle>((*(u16*)(player+0x92)+0x5550)%65536) || angle<((*(u16*)(player+0x92)+0xaaa0)%65536))data_02160204[0x8d]=2;
}else if(angle>((*(u16*)(player+0x92)+0x5550)%65536) && angle<((*(u16*)(player+0x92)+0xaaa0)%65536))data_02160204[0x8d]=2;
}}}
for(node=b.head;node;node=*(u8**)(node+24)){
if(groups==0){ids[groups]=*(u16*)node;groups++;}
else {
u8 i,matches=0;
for(i=0;i<groups;i++)if(ids[i]==*(u16*)node)matches++;
if(!matches){ids[groups]=*(u16*)node;groups++;}
}
if(groups>=3)break;
}
{u8 *next;for(node=b.head;node;node=next){next=*(u8**)(node+24);
if(ids[0]!=*(u16*)node && ids[1]!=*(u16*)node && ids[2]!=*(u16*)node){
linked_list_remove(&b,node);if(node)func_0210c5dc(node);
}}}
{u8 *nxt;for(node=b.head;node;node=nxt){nxt=*(u8**)(node+24);linked_list_remove(&b,node);func_021167f0(&c,node);}}
{
u8 *next;
u32 choice;
register unsigned long entry;
u8 i;
u8 occupied[9]={0,(u8)0,0,0,0,0,0,0,0};
u16 total=0;
for(node=c.head;node;node=next){
next=*(u8**)(node+24);*(u16*)(node+6)=0;
if(total==0){
total=1;
choice=func_020d7ab8((u16)((*(u16*)(data_02160204+0x72)-1)/20+1),0,*(u16*)(node+10));
if(choice==0)choice=1;else if(choice>=10)choice=1;
for(entry=1;entry<9;entry=(u16)(entry+1)){
u16 shape;u32 placed;
cell=0;value=0;
shape=func_020d7c8c((u16)((*(u16*)(data_02160204+0x72)-1)/20+1),0,*(u16*)(node+10),choice,entry,&cell,&value);
placed=0;
if(value){
if(cell==9){
gLcgState[0]=gLcgState[1]*gLcgState[0]+gLcgState[2];
cell=(u8)(u16)(((gLcgState[0]>>16)*9)>>16);
}
if(shape==99)cell=-1;
if(cell!=-1){
switch(shape){
case 0:i=0;do{if(!occupied[cell]){occupied[cell]++;placed=1;}else cell=(s16)(cell+1)%9;i++;}while(i<=9 && !placed);break;
case 1:i=0;do{if(!occupied[cell] && !occupied[cell+1] && cell%3!=2){occupied[cell]++;occupied[cell+1]++;placed=1;}else cell=(s16)(cell+1)%9;i++;}while(i<=9 && !placed);break;
case 2:i=0;do{if(!occupied[cell] && !occupied[cell-3] && cell>=3){occupied[cell]++;occupied[cell-3]++;placed=1;}else cell=(s16)(cell+1)%9;i++;}while(i<=9 && !placed);break;
case 3:i=0;do{if(cell>=3 && cell%3<2 && !occupied[cell] && !occupied[cell+1] && !occupied[cell-3] && !occupied[cell-2]){occupied[cell]++;occupied[cell-3]++;occupied[cell+1]++;occupied[cell-2]++;placed=1;}else cell=(s16)(cell+1)%9;i++;}while(i<=9 && !placed);break;
}
if(placed){scan=func_0210c594(20,data_02155c3c);scan[0]=cell;*(u16*)(scan+2)=value-1;scan[16]=1;*(u16*)(scan+4)=*(u16*)(node+2);func_021167f0(result,scan);}
}else if(shape==99){scan=func_0210c594(20,data_02155c3c);scan[0]=99;*(u16*)(scan+2)=value-1;scan[16]=1;*(u16*)(scan+4)=99;func_021167f0(result,scan);}
}
}
linked_list_remove(&c,node);if(node)func_0210c5dc(node);
}else{
if(total<9){scan=func_0210c594(20,data_02155c3c);scan[0]=0;*(u16*)(scan+2)=0;scan[16]=0;*(u16*)(scan+4)=*(u16*)(node+2);func_021167f0(result,scan);}
total++;
}
}
}
{u8 *next;for(node=a.head;node;node=next){next=*(u8**)(node+24);if(node)func_0210c5dc(node);}
for(node=b.head;node;node=next){next=*(u8**)(node+24);if(node)func_0210c5dc(node);}
for(node=c.head;node;node=next){next=*(u8**)(node+24);if(node)func_0210c5dc(node);}}
*(List_02077688**)(data_02160204+0x6c)=result;
}
#pragma pop
