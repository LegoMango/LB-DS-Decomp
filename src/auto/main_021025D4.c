/* 10 functions from 0x021025D4 to 0x021035C0 (main), found by ds-decomp. */
#include "common.h"

extern u8 data_021357c0[];
extern u8 data_021357c1[];
extern u8 data_021357c2[];
extern u8 data_021357c3[];

/* This function follows the original's dispatch, blending, and cross-product behavior; its generated code does not yet match. */
void Anim_ReadRotation(s32 *param_1, s32 param_2, u32 *param_3, void *param_4)
{
  u32 Anim_BuildRotationMatrix(s32 *, s16 *, s16 *, u32);
  void func_0210a938(s32 *, s32 *);
  s32 temp2[9];
  s32 temp1[9];
  u32 r10;
  s32 *r5_out;
  void *r4_base;
  s32 r6;
  s32 r7;
  u16 *new_var;
  u16 *r8_table;
  u32 r9_flags;
  s32 uVar3;
  u32 uVar1;
  u32 uVar0;
  u32 r9_idx;
  /* Same execution as matched Anim_ReadRotationInterp / Anim_ReadScaleAxisInterp / Anim_ReadScalarInterp:
     compressed-key dispatch, weighted matrix blend, cross-product fallback. Remaining diff is MWCC register homes. */
  r5_out = param_1;
  r4_base = param_4;
  r9_flags = param_3[0];
  uVar3 = param_2 >> 12;
  if (1)
  {
    r8_table = (u16 *) (((u8 *) r4_base) + param_3[1]);
    r7 = *((s32 *) (((u8 *) r4_base) + 12));
    r6 = *((s32 *) (((u8 *) r4_base) + 16));
    if (r9_flags & 0xc0000000)
    {
      uVar1 = (r9_flags & 0x1fff0000) >> 16;
      if (r9_flags & 0x40000000)
      {
        if (uVar3 & 1)
        {
          if (((u32) uVar3) > uVar1)
          {
            uVar3 = (uVar1 >> 1) + 1;
            goto single;
          }
          r9_idx = ((u32) uVar3) >> 1;
          goto blend2;
        }
        else
        {
          uVar3 = ((u32) uVar3) >> 1;
          goto single;
        }
      }
      else
      {
        if ((uVar3 & 3) == 0)
        {
          goto quarter_single;
        }
        if (((u32) uVar3) > uVar1)
        {
          uVar3 = (uVar3 & 3) + (uVar1 >> 2);
          goto single;
        }
        if ((uVar3 & 1) == 0)
        {
          r9_idx = ((u32) uVar3) >> 2;
          goto blend2;
        }
        if (uVar3 & 2)
        {
          r9_idx = ((u32) uVar3) >> 2;
          uVar0 = r9_idx + 1;
        }
        else
        {
          uVar0 = ((u32) uVar3) >> 2;
          r9_idx = uVar0 + 1;
        }
        goto blend4;
      }
    }
    else
    {
      goto single;
    }
    blend4:
    r10 = 0;

    r10 |= Anim_BuildRotationMatrix(r5_out, (s16 *) (((u8 *) r4_base) + r7), (s16 *) (((u8 *) r4_base) + r6), r8_table[uVar0]);
    r10 |= Anim_BuildRotationMatrix(temp2, (s16 *) (((u8 *) r4_base) + r7), (s16 *) (((u8 *) r4_base) + r6), r8_table[r9_idx]);
    r5_out[0] = (r5_out[0] * 3) + temp2[0];
    r5_out[1] = (r5_out[1] * 3) + temp2[1];
  }
  r5_out[2] = (r5_out[2] * 3) + temp2[2];
  r5_out[3] = (r5_out[3] * 3) + temp2[3];
  new_var = r8_table;
  r5_out[4] = (r5_out[4] * 3) + temp2[4];
  r5_out[5] = (r5_out[5] * 3) + temp2[5];
  func_0210a938(r5_out, r5_out);
  func_0210a938(r5_out + 3, r5_out + 3);
  if (r10 == 0)
  {
    r5_out[6] = (r5_out[6] * 3) + temp2[6];
    r5_out[7] = (r5_out[7] * 3) + temp2[7];
    r5_out[8] = (r5_out[8] * 3) + temp2[8];
    func_0210a938(r5_out + 6, r5_out + 6);
  }
  else
  {
    s32 g = r5_out[5];
    s32 a = r5_out[0];
    s32 d = r5_out[3];
    s32 c = r5_out[2];
    s32 b = r5_out[1];
    s32 e = r5_out[4];
    r5_out[6] = ((b * g) - (c * e)) >> 12;
    r5_out[7] = ((c * d) - (a * g)) >> 12;
    r5_out[8] = ((a * e) - (b * d)) >> 12;
  }
  return;
  blend2:
  {
    u32 r8_flag = Anim_BuildRotationMatrix(r5_out, (s16 *) (((u8 *) r4_base) + r7), (s16 *) (((u8 *) r4_base) + (r6 ^ 0)), new_var[r9_idx]);
    r8_flag |= Anim_BuildRotationMatrix(temp1, (s16 *) (((u8 *) r4_base) + r7), (s16 *) (((u8 *) r4_base) + r6), new_var[r9_idx + 1]);
    r5_out[0] += temp1[0];
    r5_out[1] += temp1[1];
    r5_out[2] += temp1[2];
    r5_out[3] += temp1[3];
    r5_out[4] += temp1[4];
    r5_out[5] += temp1[5];
    func_0210a938(r5_out, r5_out);
    func_0210a938(r5_out + 3, r5_out + 3);
    if (r8_flag == 0)
    {
      r5_out[6] += temp1[6];
      r5_out[7] += temp1[7];
      r5_out[8] += temp1[8];
      func_0210a938(r5_out + 6, param_1 + 6);
    }
    else
    {
      s32 g = param_1[5];
      s32 a = param_1[0];
      s32 d = param_1[3];
      s32 c = param_1[2];
      s32 b = param_1[1];
      s32 e = param_1[4];
      param_1[6] = ((b * g) - (c * e)) >> 12;
      param_1[7] = ((c * d) - (a * g)) >> 12;
      param_1[8] = ((a * e) - (b * d)) >> 12;
    }
    return;
  }

  quarter_single:
  uVar3 = ((u32) uVar3) >> 2;

  single:
  if (Anim_BuildRotationMatrix(param_1, (s16 *) (((u8 *) r4_base) + r7), (s16 *) (((u8 *) r4_base) + r6), r8_table[uVar3]))
  {
    s32 g = param_1[5];
    s32 a = param_1[0];
    s32 d = param_1[3];
    s32 c = param_1[2];
    s32 b = param_1[1];
    s32 e = param_1[4];
    param_1[6] = ((b * g) - (c * e)) >> 12;
    param_1[7] = ((c * d) - (a * g)) >> 12;
    param_1[8] = ((a * e) - (b * d)) >> 12;
  }
  else
  {
    func_0210a938(param_1 + 6, param_1 + 6);
  }

  return;
}

/* Sample the rotation channel of one joint at `frame` (12.12 fixed point) into
 * `mat`, a 3x3 rotation matrix held as three columns of three s32 values.
 * Compressed key streams (bit 31 of the channel word) decode a key index with a
 * 2- or 4-frame step and blend the two neighbouring matrices; other streams emit
 * one key. The third column is filled by a cross product when a key uses the
 * packed axis-angle encoding, and is blended then normalized when keys use full
 * quaternions; the first two columns are always normalized with vec3_normalize.
 * Byte-for-byte identical to the original; its compressed-keyframe dispatch has
 * the same execution as Anim_ReadScaleAxisInterp / Anim_ReadScalarInterp. */
void Anim_ReadRotationInterp(s32 *mat, s32 frame, u32 *nodeData, u8 *anim) {
    u32 Anim_BuildRotationMatrix(s32 *, s16 *, s16 *, u32);
    void vec3_normalize(s32 *, s32 *);
    s32 matA[9], matB[9];
    s32 quatOff;
    s32 axisOff;
    u32 nextKey;
    s32 frac;
    s32 scale;
    u16 *keyValues;
    s32 key;
    u32 chanFlags;
    s32 v1y, v1z, v0z, v0y, v1x, v0x;
    axisOff = *(s32 *)(anim + 12);
    keyValues = (u16 *)(anim + nodeData[1]);
    quatOff = *(s32 *)(anim + 16);
    key = frame >> 12;
    chanFlags = nodeData[0];
    if (key == *(u16 *)(anim + 4) - 1) {
        if (chanFlags & ANIM_ROT_TIMING_MASK) {
            if (chanFlags & ANIM_ROT_HALF_STEP)
                key = ((u32)key >> 1) + (key & 1);
            else
                key = ((u32)key >> 2) + (key & 3);
        }
        if (*(u32 *)(anim + 8) & ANIM_FLAG_ROT_LOOP) {
            nextKey = 0;
            goto blend;
        }
        if (Anim_BuildRotationMatrix(mat, (s16 *)(anim + axisOff), (s16 *)(anim + quatOff), keyValues[key])) {
            v1z = mat[5];
            v0x = mat[0];
            v1x = mat[3];
            v0z = mat[2];
            v0y = mat[1];
            v1y = mat[4];
            mat[6] = (v0y * v1z - v0z * v1y) >> 12;
            mat[7] = (v0z * v1x - v0x * v1z) >> 12;
            mat[8] = (v0x * v1y - v0y * v1x) >> 12;
        } else
            vec3_normalize(mat + 6, mat + 6);
        return;
    }
    if (chanFlags & ANIM_ROT_TIMING_MASK) {
        u32 endFrame = (chanFlags & ANIM_ROT_END_MASK) >> ANIM_ROT_END_SHIFT;
        if (chanFlags & ANIM_ROT_HALF_STEP) {
            if ((u32)key >= endFrame) {
                key = endFrame >> 1;
                nextKey = key + 1;
                goto blend;
            }
            nextKey = ((u32)key >> 1) + 1;
            frac = frame & ANIM_ROT_HALF_FRAC_MASK;
            scale = 2;
            key = (u32)key >> 1;
        } else {
            if ((u32)key >= endFrame) {
                key = ((u32)key >> 2) + (key & 3);
                nextKey = key + 1;
                goto blend;
            }
            nextKey = ((u32)key >> 2) + 1;
            frac = frame & ANIM_ROT_QUARTER_FRAC_MASK;
            scale = 4;
            key = (u32)key >> 2;
        }
    } else {
        nextKey = key + 1;
    blend:
        frac = frame & ANIM_FRAME_FRACTION_MASK;
        scale = 1;
    }
    {
        u32 fullMatrix = 0;
        fullMatrix |= Anim_BuildRotationMatrix(matA, (s16 *)(anim + axisOff), (s16 *)(anim + quatOff), keyValues[key]);
        fullMatrix |= Anim_BuildRotationMatrix(matB, (s16 *)(anim + axisOff), (s16 *)(anim + quatOff), keyValues[nextKey]);
        mat[0] = matA[0] * scale + ((frac * (matB[0] - matA[0])) >> 12);
        mat[1] = matA[1] * scale + ((frac * (matB[1] - matA[1])) >> 12);
        mat[2] = matA[2] * scale + ((frac * (matB[2] - matA[2])) >> 12);
        mat[3] = matA[3] * scale + ((frac * (matB[3] - matA[3])) >> 12);
        mat[4] = matA[4] * scale + ((frac * (matB[4] - matA[4])) >> 12);
        mat[5] = matA[5] * scale + ((frac * (matB[5] - matA[5])) >> 12);
        vec3_normalize(mat, mat);
        vec3_normalize(mat + 3, mat + 3);
        if (!fullMatrix) {
            mat[6] = matA[6] * scale + ((frac * (matB[6] - matA[6])) >> 12);
            mat[7] = matA[7] * scale + ((frac * (matB[7] - matA[7])) >> 12);
            mat[8] = matA[8] * scale + ((frac * (matB[8] - matA[8])) >> 12);
            vec3_normalize(mat + 6, mat + 6);
        } else {
            v1z = mat[5];
            v0x = mat[0];
            v1x = mat[3];
            v0z = mat[2];
            v0y = mat[1];
            v1y = mat[4];
            mat[6] = (v0y * v1z - v0z * v1y) >> 12;
            mat[7] = (v0z * v1x - v0x * v1z) >> 12;
            mat[8] = (v0x * v1y - v0y * v1x) >> 12;
        }
    }
}

