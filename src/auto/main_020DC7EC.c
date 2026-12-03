/* 9 functions from 0x020DC7EC to 0x020DD770 (main), found by ds-decomp. */
#include "common.h"
extern s32 data_02155c3c;
void func_020dd804(void),func_020dd808(void),func_020dd80c(void),func_020eb0f8(void);
u8 *func_0210c594(s32,s32);
void func_021167ac(void *,s32);
void func_0210d9e4(void *),func_0210dae0(void *),func_0210db70(void *),func_0210dc58(void *);
u8 *func_02001fb0(s32,s32);
extern u8 *data_0216025c[2];
extern u8 *data_02160204;
void func_020dcca4(void);
extern u8 *data_02160a68[];
extern void func_020d30a0(void);
extern void func_020dd770(void *);
extern void func_0210da14(void *), func_0210db10(void *), func_0210dba0(void *), func_0210dc70(void *);
extern void func_0210a76c(void *), func_0210c5dc(void *);
extern void linked_list_remove(void *, void *);

void func_020dc7ec(void){
s32 zero;
func_02063f20();func_0202f3c4();func_020bc844();func_020b48bc();func_02092bac();func_020f4a24();func_020c0d68();func_020a3b84();func_020df824();func_020bf700();
func_020d8e5c(1);func_020eaacc();func_020f25dc();func_020d8f50();func_020dcca4();func_020ec218();
zero=0;
func_020f0090(zero);func_02065b80();func_02065c08();func_020d3dd8();func_020d069c();func_020eb344(zero,zero);func_02107104();func_02026d20();func_020de488();func_020a2e24();func_020e9d44();func_020972cc();func_020d8558();func_0203160c();func_0202f594();
func_020bb234(*(void**)(data_0216025c[1]+0x4c));
data_02160204[0x89]=zero;
if(data_0216025c[1]){
func_0210da14(data_0216025c[1]);func_0210dba0(data_0216025c[1]+0x14);func_0210db10(data_0216025c[1]+0x28);
if(data_0216025c[1]){func_0210c5dc(data_0216025c[1]);data_0216025c[1]=NULL;}
}
func_0210f138();
func_02008e68(0,func_02003454(),0xc000);
func_02008e68(0,func_020034a8(),0xc000);
func_02008e68(0,func_02003518(),0xc000);
func_02008e68(0,func_020035b0(),0xc000);
func_02008e68(0,func_020031bc(),0x4000);
func_02008e68(0,func_02003210(),0x4000);
func_02008e68(0,func_020032b4(),0x4000);
func_02008e68(0,func_020033ac(),0x4000);
}

void func_020dc994(void) {
}

void func_020dc998(void) {
}

void func_020dc99c(void) {
}

extern u8 *data_02160204;
extern u8 *data_0216025c[2];
extern u8 *data_02160a74;
extern s32 func_020f0154(s32);
extern s32 data_02155bac;
extern u8 *data_02160aa4;
typedef struct {s32 x,y,z;} Vec_DCE1C;
extern u8 *func_020eb400(void),*func_020f25f0(void),*func_020f0aa4(s32);
extern s32 func_020eb44c(void *,u32,u32,s32,s32);
extern s32 func_020f26fc(),func_020f2a5c();
extern void func_020f0898(Vec_DCE1C,u32,u16);
extern void func_021167f0(void *,void *);
extern void func_020dc4b8(void);
extern void func_020d914c(s32);
extern void func_020d0a40(s32);
extern void func_020d0cd4(s32, u32);
extern void func_020e26f0(s32, s32, s32);
void func_020dc9a0(s32 arg0, s32 arg1) {
    switch (arg0) {
    case 0:
        *(u16 *)(data_02160204 + 0x7c) = (u16)arg1;
        func_020f0154((u16)arg1);
        if (*(u16 *)(data_02160204 + 0x7c) == 0x18) {
            *(u16 *)(data_0216025c[1] + 0x8e) = 1;
        }
        return;
    case 1:
        *(u16 *)(data_0216025c[1] + 0x48) = arg1;
        return;
    case 2:
        func_020dc4b8();
        return;
    case 3:
        if (arg1 == 1) {
            func_020d914c(1);
            func_020d0a40(3);
            func_020e26f0(7, 0, 999);
        } else if (arg1 == 99) {
            func_020d0a40(1);
        }
        return;
    case 4:
        func_020d0cd4((u16)arg1, 1);
        return;
    case 5:
        func_020d0cd4((u16)arg1, 2);
        return;
    case 6:
        func_020d0cd4((u16)arg1, 8);
        func_020d0cd4(0, 4);
        data_02160a74[0x1c0] &= 0xfb;
        return;
    case 7:
        func_020d0a40((u16)arg1);
        return;
    }
}

void func_020dcad8(void) {
 u8 **g=data_02160a68;
 if(g[1]) return;
 g[1]=func_0210c594(0x12c,data_02155c3c);
func_021167ac(g[1]+100,304);
func_021167ac(g[1]+124,344);
func_021167ac(g[1]+136,352);
func_021167ac(g[1]+148,404);
func_021167ac(g[1]+112,312);
func_021167ac(g[1]+160,336);
func_021167ac(g[1]+172,360);
func_021167ac(g[1]+184,368);
func_021167ac(g[1]+196,320);
func_021167ac(g[1]+208,276);
func_021167ac(g[1]+220,276);
func_021167ac(g[1]+232,276);
func_021167ac(g[1]+244,24);
*(void (**)(void))(g[1]+0)=func_020dd804;
*(s32 *)(g[1]+4)=1005;
func_0210d9e4(g[1]+0);
*(void (**)(void))(g[1]+40)=func_020dd808;
*(s32 *)(g[1]+44)=1003;
func_0210dae0(g[1]+40);
*(void (**)(void))(g[1]+60)=func_020dd80c;
*(s32 *)(g[1]+64)=1002;
func_0210db70(g[1]+60);
*(void (**)(void))(g[1]+80)=func_020eb0f8;
*(s32 *)(g[1]+84)=1000;
func_0210dc58(g[1]+80);
*(s32 *)(g[1]+0x100)=1;
*(s32 *)(g[1]+0x10c)=4096;
g[0]=func_02001fb0(0x800,0x64000);
}

void func_020dcca4(void) {
u8 **g=data_02160a68;
u8 *list; void *node;
if(!g[1])return;
func_020d30a0();
while(*(void **)(g[1]+0xf4))func_020dd770(*(void **)(g[1]+0xf4));
func_0210da14(g[1]);
func_0210db10(g[1]+0x28);
func_0210dba0(g[1]+0x3c);
func_0210dc70(g[1]+0x50);
if(*(void **)(g[1]+0x110))func_0210a76c(*(void **)(g[1]+0x110));
if(*(void **)(g[1]+0x114))func_0210a76c(*(void **)(g[1]+0x114));
if(*(void **)(g[1]+0x118))func_0210a76c(*(void **)(g[1]+0x118));
list=g[1]+0xd0;
if(list) {while((node=*(void **)list)!=NULL){linked_list_remove(list,node);if(node)func_0210c5dc(node);}}
list=g[1]+0xdc;
if(list) {while((node=*(void **)list)!=NULL){linked_list_remove(list,node);if(node)func_0210c5dc(node);}}
list=g[1]+0xe8;
if(list) {while((node=*(void **)list)!=NULL){linked_list_remove(list,node);if(node)func_0210c5dc(node);}}
if(g[1]){func_0210c5dc(g[1]);g[1]=NULL;}
}

#pragma optimization_level 0
u8 *func_020dce1c(register u16 original,s32 count,u32 offset){
register u16 kind=original;
register u32 flags=2;
register u8 *resource=0;
register u8 *node=0;
if(count==0 && original<50){(void)0;}
if(kind>0 && kind<99){
u8 *obj=func_020eb400();
data_02155bac=0;if(func_020eb44c(obj,kind,*(u32 *)(data_02160aa4+4),0,0 )==0){(void)0;}
data_02155bac=1;
resource=obj;flags|=9;
}
else if(kind>100 && kind<799){
u8 *obj=func_020f25f0();
if(func_020f26fc(obj,kind,0 )==0){(void)0;}
resource=obj;flags|=1;
}
else if(kind>1900 && kind<1999){
u8 *obj=func_020f25f0();
if(func_020f26fc(obj,kind,0 )==0){(void)0;}
resource=obj;flags|=16;
}
else if(kind>1100 && kind<1899){
u8 *obj=func_020f25f0();
if(func_020f2a5c(obj,kind,0 )==0){(void)0;}
resource=obj;flags|=16;
}
else if(kind>1000 && kind<1099){
u8 *obj=func_020f25f0();
if(func_020f2a5c(obj,kind,1 )==0){(void)0;}
resource=obj;flags|=16;
}
else if(kind>3000 && kind<3999){
u8 *obj=func_020f25f0();
if(func_020f2a5c(obj,kind,1 )==0){(void)0;}
resource=obj;flags|=16;
}
else if(kind>4000 && kind<4099){
u8 *obj=func_020f25f0();
if(func_020f2a5c(obj,kind,2 )==0){(void)0;}
resource=obj;flags|=16;
}
else if(kind>5000 && kind<5099){
u8 *obj=func_020eb400();
data_02155bac=0;if(func_020eb44c(obj,kind,offset,0,0 )==0){(void)0;}
data_02155bac=1;
resource=obj;flags|=8;flags&=~2;
}
else if(kind>800 && kind<899){
u8 *obj=func_020f25f0();
if(func_020f26fc(obj,kind,1 )==0){(void)0;}
resource=obj;flags|=1;
}
else if(kind>900 && kind<999){
if(func_020f0154(0x2774)==0){(void)0;}else{
Vec_DCE1C pos; s32 unused=0;pos.x=0x64000;pos.y=0;pos.z=0;
func_020f0898(pos,0x2774,1);
resource=func_020f0aa4(1);
}
flags|=1;
}
else return 0;
node=func_0210c594(0x1c8,data_02155c3c);
if(kind>0 && kind<99){
func_021167f0(data_02160a68[1]+112,node);
func_021167f0(data_02160a68[1]+124,node);
goto initialize;
}
else if(kind>100 && kind<799){
func_021167f0(data_02160a68[1]+112,node);
func_021167f0(data_02160a68[1]+136,node);
goto initialize;
}
else if(kind>1900 && kind<1999){
func_021167f0(data_02160a68[1]+160,node);
func_021167f0(data_02160a68[1]+136,node);
goto initialize;
}
else if(kind>1100 && kind<1899){
*(s32 *)(node+0xa8)=1;
func_021167f0(data_02160a68[1]+160,node);
func_021167f0(data_02160a68[1]+136,node);
goto initialize;
}
else if(kind>1000 && kind<1099){
func_021167f0(data_02160a68[1]+160,node);
func_021167f0(data_02160a68[1]+136,node);
goto initialize;
}
else if(kind>3000 && kind<3999){
func_021167f0(data_02160a68[1]+160,node);
func_021167f0(data_02160a68[1]+136,node);
goto initialize;
}
else if(kind>4000 && kind<4099){
*(s32 *)(node+0xa8)=1;
func_021167f0(data_02160a68[1]+160,node);
func_021167f0(data_02160a68[1]+136,node);
goto initialize;
}
else if(kind>5000 && kind<5099){
func_021167f0(data_02160a68[1]+196,node);
func_021167f0(data_02160a68[1]+124,node);
goto initialize;
}
else if(kind>800 && kind<899){
func_021167f0(data_02160a68[1]+112,node);
func_021167f0(data_02160a68[1]+136,node);
goto initialize;
}
else if(kind>900 && kind<999){
func_021167f0(data_02160a68[1]+148,node);
}
initialize:
func_021167f0(data_02160a68[1]+100,node);
*(u16 *)(node+0x8e)=kind;
*(u32 *)(node+0x80)=flags;
*(u8 **)(node+0x108)=resource;
node[0x104]=999;
*(u16 *)(node+0x88)=0x7fff;
*(u16 *)(node+0x9a)=31;
*(s32 *)(node+0x118)=0;
*(s32 *)(node+0xb0)=0;
if(original>0 && original<99){
*(u32 *)(node+0x10c)=*(u32 *)(data_02160aa4+4);
*(s32 *)(node+0x110)=count;
*(u32 *)(data_02160aa4+4)+=count;
}else if(original>5000 && original<5099){
*(u32 *)(node+0x10c)=offset;*(s32 *)(node+0x110)=count;
}
return node;
}
#pragma optimization_level 4

void func_020dd51c(u8 *obj) {
u16 id=*(u16 *)(obj+0x8e);
if(id>0 && id<99) {
func_020ebc24(*(void **)(obj+0x108)); *(void **)(obj+0x108)=0;
linked_list_remove(data_02160a68[1]+0x70,obj);
linked_list_remove(data_02160a68[1]+0x7c,obj);
} else if(id>100 && id<799) {
func_020f2638(*(void **)(obj+0x108)); *(void **)(obj+0x108)=0;
linked_list_remove(data_02160a68[1]+0x70,obj);
linked_list_remove(data_02160a68[1]+0x88,obj);
} else if(id>1900 && id<1999) {
func_020f2638(*(void **)(obj+0x108)); *(void **)(obj+0x108)=0;
linked_list_remove(data_02160a68[1]+0xa0,obj);
linked_list_remove(data_02160a68[1]+0x88,obj);
} else if(id>1100 && id<1899) {
func_020f265c(*(void **)(obj+0x108)); *(void **)(obj+0x108)=0;
linked_list_remove(data_02160a68[1]+0xa0,obj);
linked_list_remove(data_02160a68[1]+0x88,obj);
} else if(id>1000 && id<1099) {
func_020f265c(*(void **)(obj+0x108)); *(void **)(obj+0x108)=0;
linked_list_remove(data_02160a68[1]+0xa0,obj);
linked_list_remove(data_02160a68[1]+0x88,obj);
} else if(id>3000 && id<3999) {
func_020f265c(*(void **)(obj+0x108)); *(void **)(obj+0x108)=0;
linked_list_remove(data_02160a68[1]+0xa0,obj);
linked_list_remove(data_02160a68[1]+0x88,obj);
} else if(id>4000 && id<4099) {
func_020f265c(*(void **)(obj+0x108)); *(void **)(obj+0x108)=0;
linked_list_remove(data_02160a68[1]+0xa0,obj);
linked_list_remove(data_02160a68[1]+0x88,obj);
} else if(id>5000 && id<5099) {
func_020ebc24(*(void **)(obj+0x108)); *(void **)(obj+0x108)=0;
linked_list_remove(data_02160a68[1]+0xc4,obj);
linked_list_remove(data_02160a68[1]+0x7c,obj);
} else if(id>800 && id<899) {
func_020f2638(*(void **)(obj+0x108)); *(void **)(obj+0x108)=0;
linked_list_remove(data_02160a68[1]+0x88,obj);
if(*(u32 *)(obj+0x80)&0x200) linked_list_remove(data_02160a68[1]+0xc4,obj);
else linked_list_remove(data_02160a68[1]+0x70,obj);
} else if(id>900 && id<999) {
func_020f09d4(*(void **)(obj+0x108)); *(void **)(obj+0x108)=0;
linked_list_remove(data_02160a68[1]+0x94,obj);
}
linked_list_remove(data_02160a68[1]+0x64,obj);
if(obj) func_0210c5dc(obj);
}

