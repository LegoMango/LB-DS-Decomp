/* 2 functions from 0x0211C354 to 0x0211CBDC (main), found by ds-decomp. */
#include "common.h"

typedef struct Format_0211c478 {
    u8 unk0, sign, unk2, alternate, unk4, format, unk6, unk7;
    s32 unk8, precision;
} Format_0211c478;
typedef struct String4_0211c478 {
    u8 c[4];
} String4_0211c478;
typedef struct String5_0211c478 {
    u8 c[5];
} String5_0211c478;
typedef struct Decimal_0211c478 {
    char sign, unused;
    short exp;
    struct {
        u8 length;
        u8 text[32];
        u8 unused;
    } sig;
} Decimal_0211c478;
typedef struct Decform_0211c478 {
    char style, unused;
    short digits;
} Decform_0211c478;

void decimal_round(void *dec, s32 width);
s32 func_0211f548(u32, u32, u32, u32);

u8 *func_0211c478(double num, u8 *end, Format_0211c478 fmt);

u8 *func_0211c478(double num, u8 *end, Format_0211c478 fmt) {
 void double_to_decimal(Decform_0211c478 *,double,Decimal_0211c478 *);
 extern u16 data_0213a4a4[];
 extern u8 data_02150670[],data_02150678[],data_02150680[],data_02150684[],data_02150688[],data_02150690[],data_02150698[],data_0215069c[];
 Decform_0211c478 flags; Decimal_0211c478 local;
 u8 *out; s8 *p;
 s32 width=fmt.precision; u8 form=fmt.format, alt=fmt.alternate, sign=fmt.sign;
 s32 exp, value, i, n, dec, zeros, count, c, negative;
 if(width>509)return 0;
 flags.style=0; flags.digits=32;
 double_to_decimal(&flags,num,&local);
 p=(s8 *)(local.sig.text+local.sig.length);
 while(local.sig.length>1 && *--p=='0'){local.sig.length--; (local.exp)++;}
 switch(local.sig.text[0]) {
 case '0': local.exp=0; break;
 case 'I': {
 if(num<0.0){
  out=end-5;
  if((s32)form<0)goto zI1;
  if((s32)form<128)goto tI1;
 zI1:
  negative=0;
  goto mI1;
 tI1:
  negative=data_0213a4a4[form]&512;
 mI1:
  if(negative)*(String5_0211c478*)out=*(String5_0211c478*)data_02150670; else *(String5_0211c478*)out=*(String5_0211c478*)data_02150678;
 }else{
  out=end-4;
  if((s32)form<0)goto zI2;
  if((s32)form<128)goto tI2;
 zI2:
  negative=0;
  goto mI2;
 tI2:
  negative=data_0213a4a4[form]&512;
 mI2:
  if(negative)*(String4_0211c478*)out=*(String4_0211c478*)data_02150680; else *(String4_0211c478*)out=*(String4_0211c478*)data_02150684;
 }
 return out;
 }
 case 'N': {
 if(local.sign){
  out=end-5;
  if((s32)form<0)goto zN1;
  if((s32)form<128)goto tN1;
 zN1:
  negative=0;
  goto mN1;
 tN1:
  negative=data_0213a4a4[form]&512;
 mN1:
  if(negative)*(String5_0211c478*)out=*(String5_0211c478*)data_02150688; else *(String5_0211c478*)out=*(String5_0211c478*)data_02150690;
 }else{
  out=end-4;
  if((s32)form<0)goto zN2;
  if((s32)form<128)goto tN2;
 zN2:
  negative=0;
  goto mN2;
 tN2:
  negative=data_0213a4a4[form]&512;
 mN2:
  if(negative)*(String4_0211c478*)out=*(String4_0211c478*)data_02150698; else *(String4_0211c478*)out=*(String4_0211c478*)data_0215069c;
 }
 return out;
 }
 }
 local.exp+=local.sig.length-1;
 out=end;*--out=0;
 switch(form){
 case 'G': case 'g':
 if(local.sig.length>width)decimal_round(&local,width);
 exp=local.exp;
 if(exp < -4 || exp>=width){
 if(alt)width--;else width=local.sig.length-1;
 if(form=='g')form='e';else form='E';
 }else{
 if(alt)width-=exp+1;else {width=local.sig.length-(exp+1);if(width<0)width=0;}
 goto fixed;
 }
 case 'E': case 'e':
 if(local.sig.length>width+1)decimal_round(&local,width+1);
 value=local.exp;c='+';if(value<0){value=-value;c='-';}
 count=0;while(value || count<2){*--out=value%10+'0';value/=10;count++;}
 *--out=c;*--out=form;
 if(width+(end-out)>509)return 0;
 n=local.sig.length; if(n<width+1){i=width+2-n;while(--i)*--out='0';}
 i=local.sig.length; p=(s8 *)local.sig.text+i; if(--i)do{*--out=*--p;}while(--i);
 if(width || alt)*--out='.'; *--out=local.sig.text[0];
 if(local.sign)*--out='-';else if(sign==1)*--out='+';else if(sign==2)*--out=' ';
 break;
 case 'F':case 'f':
 fixed:
 exp=local.exp;n=local.sig.length;zeros=n-exp-1;if(zeros<0)zeros=0;
 if(zeros>width){decimal_round(&local,n-(zeros-width));exp=local.exp;n=local.sig.length;zeros=n-exp-1;if(zeros<0)zeros=0;}
 dec=exp+1;if(dec<0)dec=0;
 if(dec+zeros>509)return 0;
 p=(s8 *)(local.sig.text+n);
 for(i=0;i<width-zeros;i++)*--out='0';
 for(i=0;i<zeros && i<local.sig.length;i++)*--out=*--p;
 while(i<zeros){*--out='0';i++;}
 if(width || alt)*--out='.';
 if(dec){for(i=0;i<dec-local.sig.length;i++)*--out='0';while(i<dec){*--out=*--p;i++;}}
 else *--out='0';
 if(local.sign)*--out='-';else if(sign==1)*--out='+';else if(sign==2)*--out=' ';
 break;
 }
 return out;
}
