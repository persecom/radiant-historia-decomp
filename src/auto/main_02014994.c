/* 3 functions from 0x02014994 to 0x02015994 (main), found by ds-decomp. */
#include "common.h"
extern u8 data_02145e84[],data_02145e88[];
extern u8 *func_02016f8c(const u8 *,int);
extern int func_02016da4(const u8 *);
extern u8 *func_020139a4(u8 *,u8 **,void *);
extern void func_02016d78(int,int,int);
extern int func_020137e0(u8 *,void *,int);
extern u8 *func_0201388c(u8 *,int,int);
typedef struct { u8 padding,sign,unk2,alternate,unk4,conversion; u16 unk6; s32 width,precision; } FormatSpec;
typedef struct { u8 sign,pad; s16 exponent; u8 length; u8 digits[35]; } Decimal_02014994;
static inline int format_secure(int v) { return v; }
static inline int format_arg_ptrdiff(u8 **p) { *p+=4;return *(int *)(*p-4); }
static inline unsigned int format_arg_size(u8 **p) { *p+=4;return *(unsigned int *)(*p-4); }
static inline long format_arg_long(u8 **p) { *p+=4;return *(long *)(*p-4); }
static inline int format_arg_int(u8 **p) { *p+=4;return *(int *)(*p-4); }
static inline unsigned long format_arg_ulong(u8 **p) { *p+=4;return *(unsigned long *)(*p-4); }
static inline unsigned int format_arg_uint(u8 **p) { *p+=4;return *(unsigned int *)(*p-4); }
static inline long long format_arg_ll(u8 **p) { *p+=8;return *(long long *)(*p-8); }
static inline unsigned long long format_arg_ull(u8 **p) { *p+=8;return *(unsigned long long *)(*p-8); }
static inline double format_arg_double(u8 **p) { *p+=8;return *(double *)(*p-8); }
static inline long double format_arg_ldouble(u8 **p) { *p+=8;return *(long double *)(*p-8); }
typedef struct { u8 c[2]; } FormatText2;
typedef struct { FormatText2 lo, hi; u8 last; } FormatText5;
typedef struct { FormatText2 lo, hi; } FormatText4;
extern FormatText5 data_02145e54,data_02145e5c,data_02145e6c,data_02145e74;
extern FormatText4 data_02145e64,data_02145e68,data_02145e7c,data_02145e80;
extern const u16 data_0213eb14[];
static inline s32 format_upper(s32 c) { if ((u32)c>=128) return 0; return data_0213eb14[c]&0x200; }
extern void func_02019580(void *,double,void *);
extern void func_02014880(u8 *,s32);
extern int func_0201f468(double,double);
extern int _dls(double,double) __attribute__((alias("func_0201f468")));

typedef struct {
    u8 *field_0;
    u32 field_4;
    u32 field_8;
} Unk_02015950;
extern void func_02013858(u8 *, void *, s32);

#pragma push
#pragma optimization_level 4
#pragma push
u8 *func_02014994(double value,u8 *end,FormatSpec spec) {
u8 fmt[4]; Decimal_02014994 num;
s32 sign,alternate,conversion,precision;
precision=spec.precision;conversion=spec.conversion;alternate=spec.alternate;sign=spec.sign;
u8 *p=0,*q;
s32 zero=0,pad=32,i,j,whole,frac,exp;
register u8 *copySrc asm("r3");
if(precision>509)return p;
fmt[0]=0;*(s16*)(fmt+2)=pad;
func_02019580(fmt,value,&num);
q=num.digits+num.length;
while(num.length>1 && *--q=='0'){num.length--;(num.exponent)++;}
pad='0';
switch(num.digits[0]){
case '0':num.exponent=0;break;
case 'I':
if(value<fmt[0]){p=(u8*)((u32)end-5);if((u32)conversion>=128?0:data_0213eb14[conversion]&0x200){copySrc=(u8*)&data_02145e54;*(FormatText5*)p=*(FormatText5*)copySrc;return p;}else{copySrc=(u8*)&data_02145e5c;*(FormatText5*)p=*(FormatText5*)copySrc;return p;}}
p=(u8*)((u32)end-4);if((u32)conversion>=128?0:data_0213eb14[conversion]&0x200){copySrc=(u8*)&data_02145e64;*(FormatText4*)p=*(FormatText4*)copySrc;return p;}else{copySrc=(u8*)&data_02145e68;*(FormatText4*)p=*(FormatText4*)copySrc;return p;}
case 'N':
if(num.sign){p=(u8*)((u32)end-5);if((u32)conversion>=128?0:data_0213eb14[conversion]&0x200){copySrc=(u8*)&data_02145e6c;*(FormatText5*)p=*(FormatText5*)copySrc;return p;}else{copySrc=(u8*)&data_02145e74;*(FormatText5*)p=*(FormatText5*)copySrc;return p;}}
p=(u8*)((u32)end-4);if((u32)conversion>=128?0:data_0213eb14[conversion]&0x200){copySrc=(u8*)&data_02145e7c;*(FormatText4*)p=*(FormatText4*)copySrc;return p;}else{copySrc=(u8*)&data_02145e80;*(FormatText4*)p=*(FormatText4*)copySrc;return p;}

}
num.exponent+=(s16)(num.length-1);
p=end;*--p=0;
switch(conversion){
case 'g':case 'G':
if(num.length>precision)func_02014880((u8*)&num,precision);
exp=num.exponent;
if(exp<-4 || exp>=precision){
if(alternate)precision--;else precision=num.length-1;
if(conversion=='g')conversion='e';else conversion='E';
goto scientific;
}
if(alternate)precision-=exp+1;
else {precision=num.length-(exp+1);if(precision<0)precision=0;}
goto fixed;
case 'e':case 'E':
scientific:
if(num.length>precision+1)func_02014880((u8*)&num,precision+1);
exp=num.exponent;j='+';i=0;
if(exp<0){exp=-exp;j='-';}
while(exp!=0 || i<2){*--p='0'+exp%10;exp/=10;i++;}
*--p=j;*--p=conversion;
if(precision+(end-p)>509)return 0;
pad='0';
if(num.length<precision+1){i=precision+2-num.length;while(--i)*--p=pad;}
i=num.length;q=num.digits+i;
while(--i)*--p=*--q;
if(precision||alternate)*--p='.';
*--p=num.digits[0];
if(num.sign)*--p='-';else if(sign==1)*--p='+';else if(sign==2)*--p=' ';
break;
case 'f':case 'F':
fixed:
exp=num.exponent;j=num.length;
frac=j-exp-1;if(frac<0)frac=0;
if(frac>precision){
func_02014880((u8*)&num,j-(frac-precision));
exp=num.exponent;j=num.length;frac=j-exp-1;if(frac<0)frac=0;
}
whole=exp+1;if(whole<0)whole=0;
if(whole+frac>509)return 0;
q=num.digits+j;
for(i=0;i<precision-frac;i++)*--p=pad;
pad='0';
for(i=0;i<frac && i<num.length;i++)*--p=*--q;
for(;i<frac;i++)*--p=pad;
if(precision||alternate)*--p='.';
if(whole){
for(i=0;i<whole-num.length;i++)*--p=pad;
for(;i<whole;i++)*--p=*--q;
}else *--p=pad;
if(num.sign)*--p='-';else if(sign==1)*--p='+';else if(sign==2)*--p=' ';
break;
}
return p;
}
u8 *func_02014100(s64, u8 *, FormatSpec);
u8 *func_02013eb0(s32, u8 *, FormatSpec);
u8 *func_020143d4(double, u8 *, FormatSpec);
#pragma opt_lifetimes off
