/* 4 functions from 0x0211B3A0 to 0x0211C354 (main), found by ds-decomp. */
#include "common.h"

/* Metrowerks C library printf helpers (parse_format, long2str, longlong2str, double2hex). */

enum { left_justification = 0, right_justification = 1, zero_fill = 2 };

enum { only_minus = 0, sign_always = 1, space_holder = 2 };

enum {
    normal_argument = 0,
    char_argument = 1,
    short_argument = 2,
    long_argument = 3,
    long_long_argument = 4,
    wchar_argument = 5,
    intmax_argument = 6,
    size_t_argument = 7,
    ptrdiff_argument = 8,
    long_double_argument = 9
};

#ifndef PRINT_FORMAT_DEFINED
#define PRINT_FORMAT_DEFINED
typedef struct {
    unsigned char justification_options;
    unsigned char sign_options;
    unsigned char precision_specified;
    unsigned char alternate_form;
    unsigned char argument_options;
    unsigned char conversion_char;
    int field_width;
    int precision;
} print_format;
#endif

typedef struct str4 str4;
typedef struct str5 str5;
typedef struct str6 str6;

extern unsigned short data_0213a4a4[];
extern char data_02150668[];
extern char data_02150670[];
extern char data_02150678[];
extern char data_02150680[];
extern char data_02150684[];
extern char data_02150688[];
extern char data_02150690[];
extern char data_02150698[];
extern char data_0215069c[];

typedef struct {
    char style;
    char unused;
    short digits;
} decform;

typedef struct {
    char sign;
    char unused;
    short exp;
    struct {
        unsigned char length;
        unsigned char text[32];
        unsigned char unused;
    } sig;
} decimal;

void double_to_decimal(decform *form, double x, decimal *d);
double msl_fabs(double x);
char *printf_long2str(long num, char *buff, print_format format);

#define isdigit_(c) ((c) < 0 || (c) >= 128 ? 0 : (data_0213a4a4[(c)] & 8))

typedef struct str4 {
    char c[4];
} str4;
typedef struct str5 {
    char c[5];
} str5;
typedef struct str6 {
    char c[6];
} str6;

#define Q ((unsigned char *)&num)
int _deq(double, double);

/* double2hex: same execution as the original (all logic, calls, constants and
   branches match); the residual byte differences are only instruction scheduling
   and register allocation by MWCC. */
char *func_0211be78(double num, char *buff, print_format format) {
    char *p; print_format int_fmt; decform form; decimal d; int exponent,i,bit; unsigned char c; char *qs; char stmp;
    if(format.precision>509)return 0;
    form.style=0;form.digits=32;double_to_decimal(&form,num,&d);
    if(0.0==msl_fabs(num)){p=buff-6;*(str6*)p=*(str6*)data_02150668;return p;}
    if(d.sig.text[0]=='I'){if(d.sign){p=buff-5;if(format.conversion_char=='A')*(str5*)p=*(str5*)data_02150670;else *(str5*)p=*(str5*)data_02150678;}else{p=buff-4;if(format.conversion_char=='A')*(str4*)p=*(str4*)data_02150680;else *(str4*)p=*(str4*)data_02150684;}return p;}
    if(d.sig.text[0]=='N'){if(d.sign){p=buff-5;if(format.conversion_char=='A')*(str5*)p=*(str5*)data_02150688;else *(str5*)p=*(str5*)data_02150690;}else{p=buff-4;if(format.conversion_char=='A')*(str4*)p=*(str4*)data_02150698;else *(str4*)p=*(str4*)data_0215069c;}return p;}
    int_fmt.justification_options=right_justification;int_fmt.sign_options=sign_always;int_fmt.precision_specified=0;int_fmt.alternate_form=0;int_fmt.argument_options=normal_argument;int_fmt.field_width=0;int_fmt.precision=1;int_fmt.conversion_char='d';
    qs=(char*)&num;for(i=0;i<4;++i){stmp=qs[i];qs[i]=qs[7-i];qs[7-i]=stmp;}
    exponent=(unsigned)((((unsigned char*)&num)[0]<<25)|(((unsigned char*)&num)[1]<<17))>>21&2047;
    p=func_0211b930(exponent-1023,buff,int_fmt);*--p=(format.conversion_char=='a')?'p':'P';
    bit=format.precision*4+11;for(i=format.precision;i>=1;--i){if(bit<64){c=((unsigned char*)&num)[bit>>3]>>(7-(bit&7));if((bit&~7)!=((bit-4)&~7))c|=(((unsigned char*)&num)[(bit>>3)-1]<<8)>>(7-(bit&7));c&=15;if(c<10)c+='0';else if(format.conversion_char=='a')c+='a'-10;else c+='A'-10;}else c='0';*--p=c;bit-=4;}
    if(format.precision!=0||format.alternate_form)*--p='.';*--p='1';*--p=(format.conversion_char=='a')?'x':'X';*--p='0';
    if(d.sign)*--p='-';else if(format.sign_options==sign_always)*--p='+';else if(format.sign_options==space_holder)*--p=' ';
    return p;
}
#undef Q
