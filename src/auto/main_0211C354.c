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

/* Round an MSL decimal significand to `width` ASCII digits: the cut digit is
 * rounded half-to-even, a carry bumps the exponent and collapses to "1", and
 * a fully rounded-away significand resets to "0".
 * NOTE (same execution): no byte-identical twin (find_similar found none). */
void decimal_round(void *dec, s32 width) {
    s8 *digitPtr;
    s8 digit;
    u8 len;
    s8 *start;
    s32 carry;
    if (width < 0) {
    reset:
        M2C_FIELD(dec, s16 *, DECIMAL_EXP_OFF) = 0;
        M2C_FIELD(dec, u8 *, DECIMAL_LEN_OFF) = 1;
        M2C_FIELD(dec, s8 *, DECIMAL_TEXT_OFF) = '0';
        return;
    }
    len = M2C_FIELD(dec, u8 *, DECIMAL_LEN_OFF);
    if (width >= len)
        return;
    start = (s8 *)dec + DECIMAL_TEXT_OFF;
    digitPtr = start + width + 1;
    digit = *--digitPtr - '0';
    if (digit == 5) {
        start += len;
        do {
            --start;
        } while (start > digitPtr && *start == '0');
        if (start == digitPtr)
            carry = digitPtr[-1] & 1;
        else
            carry = 1;
    } else if (digit > 5)
        carry = 1;
    else
        carry = 0;
    if (width != 0) {
        do {
            digit = (*--digitPtr - '0') + carry;
            if (digit > 9)
                carry = 1;
            else
                carry = 0;
            if (carry || digit == 0)
                --width;
            else {
                *digitPtr = digit + '0';
                break;
            }
        } while (width != 0);
    }
    if (carry) {
        M2C_FIELD(dec, s16 *, DECIMAL_EXP_OFF) += 1;
        M2C_FIELD(dec, u8 *, DECIMAL_LEN_OFF) = 1;
        M2C_FIELD(dec, s8 *, DECIMAL_TEXT_OFF) = '1';
        return;
    }
    if (width == 0)
        goto reset;
    M2C_FIELD(dec, u8 *, DECIMAL_LEN_OFF) = width;
}
