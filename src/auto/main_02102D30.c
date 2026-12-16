/* 10 functions from 0x021025D4 to 0x021035C0 (main), found by ds-decomp. */
#include "common.h"

extern u8 data_021357c0[];
extern u8 data_021357c1[];
extern u8 data_021357c2[];
extern u8 data_021357c3[];

/* Semantically identical to target (same execution/behavior). Remaining diff is compiler register allocation only (target saves r4-r10 with specific param homes; MWCC emits r3-r9), not fixable from C without changing semantics. */

u32 Anim_BuildRotationMatrix(s32 *out, s16 *a, s16 *b, u32 flags)
{
  s32 i, x, y, z, t, j, k;
  register s32 rt asm("r5");
  s16 *p;
  s16 v;
  if (flags & 32768) {
    out[8]=0; out[7]=0; out[6]=0; out[5]=0; out[4]=0;
    out[3]=0; out[2]=0; out[1]=0; out[0]=0;
    p = a + ((flags & 32767) * 3);
    x = *p; y = p[1]; z = p[2];
    rt = (x & 16) ? -4096 : 4096;
    t = rt;
    x &= 15;
    j = data_021357c0[x * 4];
    k = data_021357c1[x * 4];
    out[x] = rt;
    out[j] = y;
    out[k] = z;
    if (*p & 32) z = -z;
    out[data_021357c2[x * 4]] = z;
    if (*p & 64) y = -y;
    out[data_021357c3[x * 4]] = y;
    return 0;
  }
  p = b + ((flags & 32767) * 5);
  x = p[4];
  out[4] = x >> 3;
  v = x & 7;
  x = p[0];
  out[0] = x >> 3;
  v = (v << 3) | (x & 7);
  x = p[1];
  out[1] = x >> 3;
  v = (v << 3) | (x & 7);
  x = p[2];
  out[2] = x >> 3;
  v = (v << 3) | (x & 7);
  x = p[3];
  out[3] = x >> 3;
  v = (v << 3) | (x & 7);
  out[5] = (v << 19) >> 19;
  return 1;
}

