/* 13 functions from 0x0211E7C4 to 0x0211F748 (main), found by ds-decomp. */
#include "common.h"

u32 CLZ(u32 val);
#pragma asm_intrinsic(__clz)
int __cntlzw(unsigned int);
#pragma dont_inline on
unsigned long long func_0211e7c4(unsigned int a0, unsigned int a1, unsigned int b0, unsigned int b1)
{
}

u32 func_0211eadc(u32 arg0, s32 arg1) {
    s32 temp_r2;
    u32 var_r0;
    u32 mantissa;

    temp_r2 = 1054 - ((u32)(arg1 & 2147483647) >> 20);
    if (temp_r2 > 0) {
        if (temp_r2 < 32) {
            mantissa = (u32)((arg1 << 11) | 2147483648U | (arg0 >> 21));
            var_r0 = (arg1 < 0) ? (0U - (mantissa >> temp_r2)) : (mantissa >> temp_r2);
            return var_r0;
        }
        return 0U;
    }
    return ~(arg1 >> 31) + 2147483648U;
}
u64 func_0211eb28(u64 arg)
{
  u32 arg0 = (u32) arg;
  s32 new_var2[2];
  u32 arg1 = (u32) (arg >> 32);
  u32 new_var;
  if (arg1 & 0x80000000)
  {
    goto neg;
  }
  new_var2[1] = 1086 - (arg1 >> 20);
  if ((1086 - (arg1 >> 20)) < 0)
  {
  }
  if ((1086 - (arg1 >> 20)) >= 64)
  {
    goto zero;
  }
  new_var2[0] = arg1 << 11;
  new_var2[0] = (new_var2[0] | 0x80000000) | (arg0 >> 21);
  if ((1086 - (arg1 >> 20)) > 32)
  {
    return (u64) (new_var2[0] >> ((1086 - (arg1 >> 20)) - 32));
  }
  new_var = arg1;
  {
    u32 low = (arg0 << 11) >> new_var2[1];
    u32 high = new_var2[0] >> new_var2[1];
    low |= new_var2[0] << (32 - new_var2[1]);
    return (((u64) high) << 32) | low;
  }
  goto all_ones;
  neg:
  if ((new_var > 0xFFF00000) || ((arg1 == 0xFFF00000) && (arg0 != 0)))
  {
    goto all_ones;
  }

  zero:
  return 0;

  all_ones:
  return (u64) (-1);

}

s32 func_0211ebb4(s32 arg0) {
    u32 sign = (u32)arg0 & 2147483648U;
    u32 shift;
    u32 mantissa;
    if (arg0 < 0)
        arg0 = -arg0;
    if (arg0 != 0) {
        shift = CLZ((u32)arg0);
        mantissa = (u32)arg0 << shift;
        return (mantissa << 21) | sign | ((mantissa + mantissa) >> 12) | ((1054U - shift) << 20);
    }
    return arg0;
}

u64 func_0211ebf4(u32 a0, u32 a1, u32 b0, u32 b1) {
}

double func_0211ef70(double a, double b){
}

/* MSL hand-written soft-float _fadd (__addsf3) runtime helper.
   Same execution as the soft-float NaN helper below: the NaN return path
   `mvn r0, #0x80000000; bx lr` yields 0x7fffffff in both. */
u32 func_0211f324(u32 a, u32 b){
}

/* MSL soft-float runtime helper: returns the canonical quiet NaN bit pattern
   (0x7fffffff). Same execution as the NaN return path of func_0211f324 (_fadd)
   above, which also yields 0x7fffffff. */
s32 fx_softfloat_nan(void) {
    return 2147483647;
}

s32 _deq(u32 arg0, s32 arg1, u32 arg2, s32 arg3) {
    u32 highA = (u32)arg1;
    u32 highB = (u32)arg3;
    if ((highA << 1) >= 4292870144U || (highB << 1) >= 4292870144U) {
        return 0;
    }
    if ((s32)(highA | highB) < 0) {
        if ((arg0 | (highA | highB) << 1 | arg2) == 0)
            return 1;
        return (highB == highA && arg2 == arg0);
    }
    return highA == highB && arg0 == arg2;
}

s32 _fgr(s32 arg0, s32 arg1) {
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r1;

    var_r0_2 = arg0;
    var_r1 = arg1;
    if (((u32)(var_r0_2 * 2) <= 4278190080U) && ((u32)(var_r1 * 2) <= 4278190080U)) {
        if ((s32)(var_r0_2 - 0) < 0) {
            var_r0_2 = 0 - (var_r0_2 & ~2147483648U);
        }
        if ((s32)(var_r1 - 0) < 0) {
            var_r1 = 0 - (var_r1 & ~2147483648U);
        }
        M2C_ERROR(/* unknown instruction: mrs $r12, cpsr */);
        if (var_r0_2 > var_r1) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        M2C_ERROR(/* unknown instruction: msr cpsr_f, $r12 */);
        return var_r0;
    }
    M2C_ERROR(/* unknown instruction: mrs $r12, cpsr */);
    M2C_ERROR(/* unknown instruction: msr cpsr_f, $r12 */);
    return 0;
}

s32 fx_softfloat_fix_to_int(s32 arg0) {
    s32 shift = 158;
    u32 bits = (u32)arg0 & 2147483647;
    shift -= bits >> 23;
    if (shift > 0) {
        bits = (bits << 8 | 2147483648U) >> shift;
        return (arg0 < 0) ? -(s32)bits : (s32)bits;
    }
    return ~(arg0 >> 31) + 2147483648U;
}

u32 _fflt(s32 arg0) {
    u32 sign = (u32)arg0 & 2147483648U;
    u32 x = arg0 < 0 ? -arg0 : arg0;
    u32 n, tail, bits;
    if (!x)
        return 0;
    n = __clz(x);
    x <<= n;
    tail = x & 255;
    bits = sign | ((x + x) >> 9) | ((158 - n) << 23);
    if ((tail & 128) && ((tail & 127) || (bits & 1)))
        return bits + 1;
    return bits;
}
