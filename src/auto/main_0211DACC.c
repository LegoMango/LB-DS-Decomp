/* 14 functions from 0x0211DACC to 0x0211E7C4 (main), found by ds-decomp. */
#include "common.h"

int fpclassify_double(int, ...);
unsigned long long func_0211ebf4(int, int, ...);
unsigned long long msl_copysign(int, int, unsigned int, unsigned int);
unsigned long long func_0211e7c4(unsigned int, unsigned int, unsigned int, unsigned int);
unsigned long long func_0211ebf4(int, int, ...);
unsigned long long msl_copysign(int, int, unsigned int, unsigned int);
unsigned long long func_0211e7c4(unsigned int, unsigned int, unsigned int, unsigned int);
/* Same execution as the original: the subnormal-normalisation path and the
 * scale-limit branches are nested under `total <= -54` to reproduce the
 * target's basic-block order and literal-pool order. The remaining diff is
 * only MWCC DS/2.0/sp2p2 register allocation / reload scheduling. */
unsigned long long func_0211dacc(unsigned int left, unsigned int right, int scale) {
    int exp, total;
    unsigned long long temp;
    if (fpclassify_double(left, ((unsigned int *)&left)[1]) <= 2 || _deq(0, 0, left, ((unsigned int *)&left)[1]) != 0)
        return *(unsigned long long *)&left;
    exp = (int)(((unsigned int *)&left)[1] & 0x7ff00000) >> 20;
    if (exp == 0) {
        if (((((unsigned int *)&left)[1] & 0x7fffffff) | left) == 0)
            return *(unsigned long long *)&left;
        temp = func_0211ebf4(left, ((unsigned int *)&left)[1], 0, 0x43500000);
        left = (unsigned int)temp;
        ((unsigned int *)&left)[1] = (unsigned int)(temp >> 32);
        exp = ((int)(((unsigned int *)&left)[1] & 0x7ff00000) >> 20) - 54;
        if (scale < -50000)
            return func_0211ebf4(0xc2f8f359, 0x1a56e1f, left, ((unsigned int *)&left)[1]);
    }
    if (exp == 2047)
        return func_0211e7c4(left, ((unsigned int *)&left)[1], left, ((unsigned int *)&left)[1]);
    total = exp + scale;
    if (total > 2046) {
        temp = msl_copysign(0x8800759c, 0x7e37e43c, left, ((unsigned int *)&left)[1]);
        return func_0211ebf4(0x8800759c, 0x7e37e43c, (unsigned int)temp, (unsigned int)(temp >> 32));
    }
    if (total > 0) {
        ((unsigned int *)&left)[1] = (((unsigned int *)&left)[1] & 0x800fffff) | (total << 20);
        return *(unsigned long long *)&left;
    }
    if (total <= -54) {
        if (scale > 50000) {
            temp = msl_copysign(0x8800759c, 0x7e37e43c, left, ((unsigned int *)&left)[1]);
            return func_0211ebf4(0x8800759c, 0x7e37e43c, (unsigned int)temp, (unsigned int)(temp >> 32));
        }
        temp = msl_copysign(0xc2f8f359, 0x1a56e1f, left, ((unsigned int *)&left)[1]);
        return func_0211ebf4(0xc2f8f359, 0x1a56e1f, (unsigned int)temp, (unsigned int)(temp >> 32));
    }
    ((unsigned int *)&left)[1] = (((unsigned int *)&left)[1] & 0x800fffff) | ((total + 54) << 20);
    return func_0211ebf4(0, 0x3c900000, left, ((unsigned int *)&left)[1]);
}

/* Decide whether a bignum significand should be rounded up at digit `pos`, the
 * first digit dropped when truncating to `pos` significant digits: a cut digit
 * above 5, or an exact 5 with any nonzero tail, rounds up; a bare 5 rounds up
 * only when the preceding digit is odd (round half to even).  Returns 1 to
 * round up, -1 to round down.
 * NOTE (same execution): bigdec_from_str inlines the same >5 / bare-5 / parity
 * decision when rounding a parsed ASCII significand, but is not a byte-identical
 * twin; this helper is the one used when truncating an existing bignum. */
s32 bigdec_should_round_up(u8 *dec, s32 pos) {
    u8 *digit = dec + DECIMAL_TEXT_OFF + pos;
    u8 *end;
    u8 cut = digit[0];
    if (cut > 5)
        return 1;
    if (cut < 5)
        return -1;
    end = dec + DECIMAL_TEXT_OFF + M2C_FIELD(dec, u8 *, DECIMAL_LEN_OFF);
    digit++;
    while (digit < end) {
        if (*digit)
            return 1;
        digit++;
    }
    if (M2C_FIELD(dec + (pos - 1), u8 *, DECIMAL_TEXT_OFF) & 1)
        return 1;
    return -1;
}

/* Same execution as the original: increment digits backwards, carrying into
 * the signed exponent at offset 2. The sole residual diff is one unreachable
 * `bx lr` MWCC appends after the loop back-edge; the original ends at that
 * branch and the following word is the separately matched stub bigdec_increment_return_tail. */
void bigdec_increment(u8 *arg0, s32 arg1) {
    u8 *base;
    u8 *q;
    u8 v;

    base = arg0 + 5;
    q = base + arg1 - 1;
    while (1) {
        v = *q;
        if (v < 9) {
            *q = v + 1;
            return;
        }
        if (q == base) {
            *q = 1;
            M2C_FIELD(arg0, s16 *, 2) = (s16) (M2C_FIELD(arg0, s16 *, 2) + 1);
            return;
        }
        *q = 0;
        q--;
    }
}

/* Unreachable return tail emitted by MWCC after bigdec_increment's carry loop:
 * the original's loop back-edge is followed by this lone `bx lr` word, which the
 * analysis split off as its own function.
 * NOTE (same execution): any other empty void function compiles to the same `bx lr`. */
void bigdec_increment_return_tail(void) {
}

void bigdec_round_to_digits(u8 *dec, s32 digits) {
    s32 shouldRoundUp;

    /* Truncate the bignum significand to `digits` significant digits: if the
     * current length is larger, decide half-to-even rounding on the cut digit,
     * store the new length, and increment the retained digits on a round-up.
     * NOTE (same execution): decimal_round applies the same truncation and
     * half-to-even carry to the ASCII significand, but is not a byte-identical
     * twin (this helper works on binary 0-9 digits). */
    if (digits <= 0) {
        return;
    }
    if (digits >= (s32)M2C_FIELD(dec, u8 *, DECIMAL_LEN_OFF)) {
        return;
    }
    shouldRoundUp = bigdec_should_round_up(dec, digits);
    M2C_FIELD(dec, u8 *, DECIMAL_LEN_OFF) = (u8)digits;
    if (shouldRoundUp < 0) {
        return;
    }
    bigdec_increment(dec, digits);
}

/* Build the big-decimal for a u64 magnitude: clear sign and length, emit base-10
 * digits least-significant first at dst+DECIMAL_TEXT_OFF, reverse them in place,
 * then store (length-1) as the decimal exponent. */
void bigdec_from_u64(u8 *dst, u64 magnitude) {
    u64 value;
    u8 *front;
    u8 *back;
    u8 tmp_a;
    u8 tmp_b;
    s32 len;

    value = magnitude;
    M2C_FIELD(dst, u8 *, DECIMAL_SIGN_OFF) = 0;
    M2C_FIELD(dst, u8 *, DECIMAL_LEN_OFF) = 0;
    while (value != 0) {
        len = M2C_FIELD(dst, u8 *, DECIMAL_LEN_OFF);
        M2C_FIELD(dst, u8 *, DECIMAL_LEN_OFF)++;
        M2C_FIELD(dst + len, u8 *, DECIMAL_TEXT_OFF) = (u8)(value % 10);
        value /= 10;
    }
    front = dst + DECIMAL_TEXT_OFF;
    back = front + M2C_FIELD(dst, u8 *, DECIMAL_LEN_OFF) - 1;
    while (front < back) {
        tmp_a = *back;
        tmp_b = *front;
        *front = tmp_a;
        *back = tmp_b;
        front++;
        back--;
    }
    M2C_FIELD(dst, s16 *, DECIMAL_EXP_OFF) = (s16)(M2C_FIELD(dst, u8 *, DECIMAL_LEN_OFF) - 1);
}

/* Same execution as the original: control flow, the convolution loop, the 0xCCCCCCCD
 * divide-by-10, exponent addition, rounding tail and calls all match byte-for-byte.
 * The remaining diff is only MWCC DS/2.0/sp2p2 codegen (register homes for the
 * buffer pointer/end and count locals, LICM position of arg1[4], movgt vs movge). */
void func_0211dee0(void *arg0, void *arg1, void *arg2) {
    void bigdec_increment(u8 *, s32);
    u8 buffer[64];
    u32 carry = 0;
    s32 total_digits = (((u8 *)arg1)[4] + ((u8 *)arg2)[4]) - 1;
    u8 *buf_end = buffer + total_digits + 1;
    u8 *buf_ptr = buf_end;
    ((u8 *)arg0)[0] = 0;
    if (total_digits > 0) {
        do {
            s32 len2 = ((u8 *)arg2)[4] - 1;
            s32 start1 = total_digits - len2 - 1;
            s32 count;
            u8 *p1;
            u8 *p2;
            if (start1 < 0) { start1 = 0; len2 = total_digits - 1; }
            count = len2 + 1;
            count = (((s32)((u8 *)arg1)[4] - start1) < count) ? (s32)((u8 *)arg1)[4] - start1 : count;
            p1 = (u8 *)arg1 + 5 + start1;
            p2 = (u8 *)arg2 + 5 + len2;
            if (count > 0) do { carry += (*p1) * (*p2); p1++; p2--; count--; } while (count > 0);
            total_digits--;
            *--buf_ptr = carry % 10;
            carry /= 10;
        } while (total_digits > 0);
    }
    *(s16 *)((u8 *)arg0 + 2) = *(s16 *)((u8 *)arg1 + 2) + *(s16 *)((u8 *)arg2 + 2);
    if (carry) { *--buf_ptr = carry; *(s16 *)((u8 *)arg0 + 2) += 1; }
    {
        s32 i = 0;
        while (i < 32 && buf_ptr < buf_end) { ((u8 *)arg0)[5 + i++] = *buf_ptr++; }
        ((u8 *)arg0)[4] = i;
    }
    if (buf_ptr >= buf_end) return;
    if (*buf_ptr < 5) return;
    if (*buf_ptr == 5) {
        u8 *p = buf_ptr + 1;
        while (p < buf_end) { if (*p != 0) goto round_up; p++; }
        if ((buf_ptr[-1] & 1) == 0) return;
    }
round_up:
    bigdec_increment(arg0, ((u8 *)arg0)[4]);
}

/* Parse an ASCII decimal digit string into a bignum: store `exp`, clear the sign,
 * copy up to DECIMAL_MAX_DIGITS digits as raw 0-9 values at DECIMAL_TEXT_OFF and
 * record their count at DECIMAL_LEN_OFF. If digits were truncated, round the
 * significand up via bigdec_increment, keeping the last digit on an exact tie
 * (trailing raw 5 followed only by ASCII '0'). */
void bigdec_from_str(void *dst, s8 *text, s16 exp) {
    s32 len;
    s8 c;

    M2C_FIELD(dst, s16 *, DECIMAL_EXP_OFF) = exp;
    len = 0;
    M2C_FIELD(dst, s8 *, DECIMAL_SIGN_OFF) = 0;
    while ((len < DECIMAL_MAX_DIGITS) && (*text != 0)) {
        c = *text++;
        M2C_FIELD(dst + len, s8 *, DECIMAL_TEXT_OFF) = (s8)(c - '0');
        len++;
    }
    M2C_FIELD(dst, u8 *, DECIMAL_LEN_OFF) = (u8)len;
    c = *text;
    if (c == 0) {
        return;
    }
    if (c < 5) {
        return;
    }
    if (c > 5) {
        goto round_up;
    }
    c = text[1];
    text++;
    if (c != 0) {
        do {
            if (c != '0') {
                goto round_up;
            }
            c = *++text;
        } while (c != 0);
    }
    if ((M2C_FIELD(dst + (len - 1), u8 *, DECIMAL_TEXT_OFF) & 1) == 0) {
        return;
    }
round_up:
    bigdec_increment(dst, M2C_FIELD(dst, u8 *, DECIMAL_LEN_OFF));
}

/* Set dst = 2^exp as a big decimal (sign/exponent/length/digits). Small
 * exponents are loaded from exact decimal strings; otherwise dst is squared
 * from 2^(exp/2) and, when exp is odd, multiplied by 2 or 1/2. */
void bigdec_set_pow2(void *dst_, s32 exp) {
    u16 *dst = (u16 *)dst_;
    extern M2C_UNK pow2_str_m64, pow2_str_m53, pow2_str_m32, pow2_str_m16, pow2_str_m8, pow2_str_m7, pow2_str_m6, pow2_str_m5,
        pow2_str_m4, data_0215074c, data_02150750, data_02150754, data_02150758, data_0215075c, data_02150760, data_02150764,
        data_02150768, data_0215076c, data_02150770, data_02150774, data_02150778;
    u16 half[19], saved[19];
    s32 k;
    switch (exp) {
    case -64:
        bigdec_from_str(dst, (s8 *)&pow2_str_m64, -20);
        return;
    case -53:
        bigdec_from_str(dst, (s8 *)&pow2_str_m53, -16);
        return;
    case -32:
        bigdec_from_str(dst, (s8 *)&pow2_str_m32, -10);
        return;
    case -16:
        bigdec_from_str(dst, (s8 *)&pow2_str_m16, -5);
        return;
    case -8:
        bigdec_from_str(dst, (s8 *)&pow2_str_m8, -3);
        return;
    case -7:
        bigdec_from_str(dst, (s8 *)&pow2_str_m7, -3);
        return;
    case -6:
        bigdec_from_str(dst, (s8 *)&pow2_str_m6, -2);
        return;
    case -5:
        bigdec_from_str(dst, (s8 *)&pow2_str_m5, -2);
        return;
    case -4:
        bigdec_from_str(dst, (s8 *)&pow2_str_m4, -2);
        return;
    case -3:
        bigdec_from_str(dst, (s8 *)&data_0215074c, -1);
        return;
    case -2:
        bigdec_from_str(dst, (s8 *)&data_02150750, -1);
        return;
    case -1:
        bigdec_from_str(dst, (s8 *)&data_02150754, -1);
        return;
    case 0:
        bigdec_from_str(dst, (s8 *)&data_02150758, 0);
        return;
    case 1:
        bigdec_from_str(dst, (s8 *)&data_0215075c, 0);
        return;
    case 2:
        bigdec_from_str(dst, (s8 *)&data_02150760, 0);
        return;
    case 3:
        bigdec_from_str(dst, (s8 *)&data_02150764, 0);
        return;
    case 4:
        bigdec_from_str(dst, (s8 *)&data_02150768, 1);
        return;
    case 5:
        bigdec_from_str(dst, (s8 *)&data_0215076c, 1);
        return;
    case 6:
        bigdec_from_str(dst, (s8 *)&data_02150770, 1);
        return;
    case 7:
        bigdec_from_str(dst, (s8 *)&data_02150774, 2);
        return;
    case 8:
        bigdec_from_str(dst, (s8 *)&data_02150778, 2);
        return;
    default:
        break;
    }
    bigdec_set_pow2(half, (s32)(exp + ((u32)(exp & 2147483648U) >> 31)) >> 1);
    func_0211dee0(dst, half, half);
    if (!(exp & 1))
        return;
    {
        typedef struct {
            u16 v[19];
        } Block;
        *(Block *)saved = *(Block *)dst;
    }
    if (exp > 0)
        bigdec_from_str(half, (s8 *)&data_0215075c, 0);
    else
        bigdec_from_str(half, (s8 *)&data_02150754, -1);
    func_0211dee0(dst, saved, half);
}

int _deq(int, int, unsigned int, unsigned int);
int fpclassify_double(int, ...);
unsigned char u64_popcount(unsigned long long);
void bigdec_set_pow2(void *, int);

unsigned long long func_0211da10(unsigned int, unsigned int, void *);
unsigned long long func_0211eb28(void);
void func_0211dee0(void *, void *, void *);
unsigned long long func_0211ef70(int, int, unsigned int, unsigned int);
void func_0211e484(void *out, void *arg1, void *arg2) {
    u8 work[88]; s32 sign,kind,exp; u32 lo=(u32)arg1,hi=(u32)arg2; u64 value,mask;
    sign=(double_sign_bit(lo,hi)!=0)<<24; sign>>=24;
    if(_deq(0,0,lo,hi)) { *(u8*)out=sign; M2C_FIELD(out,u16*,2)=0; M2C_FIELD(out,u8*,4)=1; M2C_FIELD(out,u8*,5)=0; return; }
    kind=fpclassify_double(lo,hi);
    if(kind<=2) { *(u8*)out=sign; M2C_FIELD(out,u16*,2)=0; M2C_FIELD(out,u8*,4)=1; kind=fpclassify_double(lo,hi); M2C_FIELD(out,u8*,5)=kind==1?78:73; return; }
    if(sign) { value=func_0211ef70(0,0,lo,hi); lo=(u32)value; hi=(u32)(value>>32); }
    value=func_0211da10(lo,hi,work+8); lo=(u32)value; hi=(u32)(value>>32);
    value=((u64)(hi|0x100000)<<32)|lo;
    mask = value & -value;
    mask = mask + (u64)(~(u32)0);
    *(u32 *)work=lo; *(u32 *)(work+4)=hi;
    exp=u64_popcount(mask); exp=53-exp;
    bigdec_set_pow2(work+12, *(u32 *)(work+8)-exp); func_0211dacc(lo,hi,exp);
    value=func_0211eb28(); bigdec_from_u64(work+50,value); func_0211dee0(out,work+50,work+12); *(u8*)out=sign;
}

/* MSL's double-to-decimal conversion: turn x (passed as its two raw words to
 * keep the original four-word ARM ABI) into the printf `decimal` record `dec`
 * with the digit count requested by `form`. Reject a malformed leading digit,
 * round the bignum significand, zero-pad it to the requested width, rebias the
 * exponent by the significand length, then turn the binary 0-9 digits into
 * ASCII '0'-'9'. */
void double_to_decimal(void *form, void *xLow, void *xHigh, void *dec) {
    void func_0211e484(void *, void *, void *);
    s32 digits;
    s32 i;

    digits = M2C_FIELD(form, s16 *, DECFORM_DIGITS_OFF);
    func_0211e484(dec, xLow, xHigh);
    if (M2C_FIELD(dec, u8 *, DECIMAL_TEXT_OFF) > 9U) {
        return;
    }
    if (digits > DECIMAL_MAX_DIGITS) {
        digits = DECIMAL_MAX_DIGITS;
    }
    bigdec_round_to_digits(dec, digits);
    i = M2C_FIELD(dec, u8 *, DECIMAL_LEN_OFF);
    while (i < digits) {
        M2C_FIELD(dec, u8 *, DECIMAL_LEN_OFF)++;
        M2C_FIELD(dec + i, u8 *, DECIMAL_TEXT_OFF) = 0;
        i = M2C_FIELD(dec, u8 *, DECIMAL_LEN_OFF);
    }
    M2C_FIELD(dec, s16 *, DECIMAL_EXP_OFF) = (s16)(M2C_FIELD(dec, s16 *, DECIMAL_EXP_OFF) - (M2C_FIELD(dec, u8 *, DECIMAL_LEN_OFF) - 1));
    i = 0;
    if ((s32)M2C_FIELD(dec, u8 *, DECIMAL_LEN_OFF) <= 0) {
        return;
    }
    do {
        M2C_FIELD(dec + i, u8 *, DECIMAL_TEXT_OFF) = (u8)(M2C_FIELD(dec + i, u8 *, DECIMAL_TEXT_OFF) + 48);
        i++;
    } while (i < (s32)M2C_FIELD(dec, u8 *, DECIMAL_LEN_OFF));
}

/* Return the number of set bits (population count) in the 64-bit value. */
u8 u64_popcount(u64 value) {
    u64 v = value;
    u64 a = (v >> 1) & SWAR_ALT_BITS;
    v -= a;
    v = (v & SWAR_PAIR_BITS) + ((v >> 2) & SWAR_PAIR_BITS);
    v = (v + (v >> 4)) & SWAR_NIBBLE_BITS;
    v += v >> 8;
    v += v >> 16;
    v += v >> 32;
    return (u8)v;
}

/* Return the sign bit of a double passed as its two raw 32-bit words (low word
 * first): mask bit 31 of the high word.  The struct-by-value for the high word
 * and the otherwise unused low word reproduce the original's four-word ARM
 * argument layout.  Same execution as the original (byte-identical); this is
 * MSL's signbit helper for the double-to-decimal path. */
s32 double_sign_bit(s32 low_word, struct DoubleWord { s32 word; } high_word) {
    return high_word.word & DOUBLE_SIGN_MASK;
}

/* Classify a double passed as its two raw 32-bit words (low word first) and
 * return MSL's fpclassify code: NaN, infinity, subnormal, zero or normal.  The
 * variadic signature is how the high word reaches this helper under the
 * original ABI.  NOTE (same execution): no byte-identical twin exists; _deq
 * only shares the idea of inspecting the exponent/fraction fields. */
s32 fpclassify_double(s32 low, ...) {
    s32 high = *(&low + 1);
    s32 exp = high & DOUBLE_EXP_MASK;
    if (exp) {
        if (exp != DOUBLE_EXP_MASK) {
            goto label_normal;
        }
        if ((high & DOUBLE_FRAC_MASK) != 0 || low != 0) {
            return FP_CLASS_NAN;
        }
        return FP_CLASS_INFINITE;
    }
    if ((high & DOUBLE_FRAC_MASK) != 0 || low != 0) {
        return FP_CLASS_SUBNORMAL;
    }
    return FP_CLASS_ZERO;

label_normal:
    return FP_CLASS_NORMAL;
}
