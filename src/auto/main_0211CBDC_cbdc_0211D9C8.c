/* 17 functions from 0x0211CBDC to 0x0211DACC (main), found by ds-decomp. */
#include "common.h"

extern M2C_UNK g_stdout_file;
extern M2C_UNK g_printf_mutex;
extern M2C_UNK g_msl_thread_state;
extern M2C_UNK g_mutex_owners;
extern M2C_UNK g_mutex_recursion_counts;

/* Return the magnitude of value with the sign bit taken from signSource.
 * A double's high 32-bit word carries the sign, so clear it on value and OR in
 * signSource's sign bit, leaving the magnitude words untouched.
 * NOTE (same execution): msl_fabs (fabs) only clears the sign bit and takes
 * no second argument, so no function has byte-identical execution to this one. */
double msl_copysign(double value, double signSource) {
    ((u32 *)&value)[1] = (((u32 *)&value)[1] & DOUBLE_ABS_MASK) | (((u32 *)&signSource)[1] & DOUBLE_SIGN_MASK);
    return value;
}

/* Absolute value of a double: clear the sign bit in its high 32-bit word in place
 * and return the magnitude. NOTE (same execution): no byte-identical twin;
 * msl_copysign clears the same bit but also ORs in a second value's sign bit. */
double msl_fabs(double value) {
    *(u32 *)((u32)&value + 4) &= ~DOUBLE_SIGN_MASK;
    return value;
}

double func_0211da10(double x, int *exp) {
    int new_var;
    double func_0211ebf4(double, s32, s32);
    s32 high = ((s32 *)(&x))[1];
    s32 exp_part = high & 2147483647;
    new_var = exp_part >= 2146435072;
    *exp = 0;
    high = ((s32 *)(&x))[0];
    if (new_var || ((exp_part | high) == 0)) {
        return x;
    }
    if (exp_part < 1048576) {
        x = func_0211ebf4(x, 0, 1129316352);
        *exp = -54;
        high = ((s32 *)(&x))[1];
        exp_part = high & 2147483647;
    }
    *exp += (s32)(4294966274U + (exp_part >> 20));
    high = (high & ((s32)2148532223U)) | 1071644672;
    ((s32 *)(&x))[1] = high;
    return x;
}
