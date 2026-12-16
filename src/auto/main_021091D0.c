/* 20 functions from 0x021091D0 to 0x02109E88 (main), found by ds-decomp. */
#include "common.h"

/* NitroSDK fixed-point types used by the MTX helpers here: fx32 is a Q12 value,
 * VecFx32 holds (x, y, z), and MtxFx33 is column-major with m[column][row] in
 * nine consecutive words (m[0][0]/m[1][0]/m[2][0] form the first output column). */
typedef s32 fx32;
typedef struct VecFx32 { fx32 x, y, z; } VecFx32;
typedef struct MtxFx33 { fx32 m[3][3]; } MtxFx33;

typedef struct Mtx33 {
    s32 m[9];
} Mtx33;

typedef struct Mtx44 {
    s32 m[12];
} Mtx44;

typedef struct Row3 {
    s32 a, b, c;
} Row3;

typedef struct {
    s32 a, b;
} P2;
typedef struct {
    s32 a, b, c, d;
} P4;

s32 sound_env_interpolate(void *arg0) {
    s32 s32_divmod(s32);
    s32 temp_r2;
    s32 temp_r4;

    temp_r2 = M2C_FIELD(arg0, s32 *, 8);
    if (temp_r2 >= (s32)M2C_FIELD(arg0, s32 *, 12)) {
        return M2C_FIELD(arg0, s32 *, 4);
    }
    temp_r4 = M2C_FIELD(arg0, s32 *, 0);
    return temp_r4 + s32_divmod(temp_r2 * (M2C_FIELD(arg0, s32 *, 4) - temp_r4));
}

/* Advance a sound envelope one step, saturating at its total step count; called
 * once per frame for each active voice and for the environment envelope.
 * NOTE (same execution): this saturating step counter is shared by the other
 * envelope users, and sound_env_finished is the matching completion check. */
void sound_env_advance(void *env) {
    s32 step;

    step = M2C_FIELD(env, s32 *, SOUND_ENV_STEP);
    if (step < (s32)M2C_FIELD(env, s32 *, SOUND_ENV_STEPS)) {
        M2C_FIELD(env, s32 *, SOUND_ENV_STEP) = (s32)(step + 1);
    }
}

/* Report whether a sound envelope has reached its final step: 1 when the current
 * step (SOUND_ENV_STEP) is at or past the total step count (SOUND_ENV_STEPS),
 * else 0.
 * NOTE (same execution): fx_greater_equal compares two s32 fields the same way;
 * sound_env_advance advances the step this check reads. */
s32 sound_env_finished(void *env) {
    if ((s32)M2C_FIELD(env, s32 *, SOUND_ENV_STEP) >= (s32)M2C_FIELD(env, s32 *, SOUND_ENV_STEPS)) {
        return 1;
    }
    return 0;
}

#pragma thumb off
void func_02109234(s32 *p) {
    s32 one = 4096;
    s32 zero = 0;
    p[0] = one;
    p[1] = zero;
    p[2] = zero;
    p[3] = one;
}
void func_0210924c(void *arg0) {
    s32 *p = (s32 *)arg0;
    p[8] = 4096; /* 32 */
    *p++ = 4096;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0;
    *p++ = 4096;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0;
}
#pragma thumb on
void func_02109270(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    arg0[8] = arg3;
    *(arg0++) = 0;
    *(arg0++) = arg1;
    *(arg0++) = 0;
    *(arg0++) = 0;
    *(arg0++) = arg2;
    *(arg0++) = 0;
    *(arg0++) = 0;
    *(arg0++) = 0;
}
#pragma thumb on

#pragma thumb on

#pragma thumb off
void mtx_scale33(s32 *src, s32 *dst, s32 scaleX, s32 scaleY, s32 scaleZ) {
    /* NitroSDK MTX_Scale33: scale each column of the Q12 3x3 matrix src by its
     * axis factor (columns 0-2 by scaleX, 3-5 by scaleY, 6-8 by scaleZ), using a
     * 64-bit product before shifting the Q12 fraction out, and store into dst.
     * MTX_Scale43 (mtx_scale43) calls this for the linear part and then copies
     * the three translation words. No other function here has the same execution. */
    dst[0] = (s32)(((s64)scaleX * src[0]) >> MTX_FIXED_SHIFT);
    dst[1] = (s32)(((s64)scaleX * src[1]) >> MTX_FIXED_SHIFT);
    dst[2] = (s32)(((s64)scaleX * src[2]) >> MTX_FIXED_SHIFT);
    dst[3] = (s32)(((s64)scaleY * src[3]) >> MTX_FIXED_SHIFT);
    dst[4] = (s32)(((s64)scaleY * src[4]) >> MTX_FIXED_SHIFT);
    dst[5] = (s32)(((s64)scaleY * src[5]) >> MTX_FIXED_SHIFT);
    dst[6] = (s32)(((s64)scaleZ * src[6]) >> MTX_FIXED_SHIFT);
    dst[7] = (s32)(((s64)scaleZ * src[7]) >> MTX_FIXED_SHIFT);
    dst[8] = (s32)(((s64)scaleZ * src[8]) >> MTX_FIXED_SHIFT);
}
#pragma thumb on
void mtx_rot_x33(void *m, s32 sinVal, s32 cosVal) {
    /* Build a Q12 3x3 X-axis rotation matrix in column-major order: (1,0,0) for the
     * first column and the (cos, sin; -sin, cos) block for the other two axes. The
     * caller in main_0203C78C.c uses it for the entity's fixed X tilt.
     * NOTE (same execution): gx_load_rot_x_matrix produces this same rotation but
     * streams it into the GX matrix FIFO instead of storing it in memory; the
     * sibling Y/Z rotation builders func_02109360 and func_0210937c here use the
     * same sin/cos argument convention. */
    M2C_FIELD(m, s32 *, 0) = MTX_FIXED_SCALE;
    M2C_FIELD(m, s32 *, 4) = 0;
    M2C_FIELD(m, s32 *, 8) = 0;
    M2C_FIELD(m, s32 *, 12) = 0;
    M2C_FIELD(m, s32 *, 16) = cosVal;
    M2C_FIELD(m, s32 *, 20) = sinVal;
    M2C_FIELD(m, s32 *, 24) = 0;
    M2C_FIELD(m, s32 *, 28) = (s32)(0 - sinVal);
    M2C_FIELD(m, s32 *, 32) = cosVal;
}

void func_02109360(void *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(arg0, s32 *, 0) = arg2;
    M2C_FIELD(arg0, s32 *, 32) = arg2;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 12) = 0;
    M2C_FIELD(arg0, s32 *, 20) = 0;
    M2C_FIELD(arg0, s32 *, 28) = 0;
    M2C_FIELD(arg0, s32 *, 24) = -arg1;
    M2C_FIELD(arg0, s32 *, 24) = 4096;
    M2C_FIELD(arg0, s32 *, 8) = arg2;
    M2C_FIELD(arg0, s32 *, 16) = arg1;
}

#pragma thumb on
void func_0210937c(void *arg0, s32 arg1, s32 arg2) {
    void *temp_r0;
    void *temp_r0_2;
    void *temp_r0_3;

    M2C_FIELD(arg0, s32 *, 0) = arg2;
    temp_r0 = arg0 + 4;
    M2C_FIELD(arg0, s32 *, 4) = arg1;
    M2C_FIELD(temp_r0, s32 *, 4) = 0;
    temp_r0_2 = temp_r0 + 8;
    M2C_FIELD(temp_r0, s32 *, 8) = (s32)(0 - arg1);
    M2C_FIELD(temp_r0_2, s32 *, 4) = arg2;
    temp_r0_3 = temp_r0_2 + 8;
    M2C_FIELD(temp_r0_2, s32 *, 8) = 0;
    M2C_FIELD(temp_r0_3, s32 *, 4) = 0;
    M2C_FIELD(temp_r0_3, s32 *, 8) = 0;
    M2C_FIELD(temp_r0_3, s32 *, 12) = 4096;
}

#pragma thumb off
/* Same execution as original: multiply the 3x3 Q12 matrix arg0 by the 3x3 Q12
   matrix arg1, shift each product down 12 bits, and store into arg2.  When arg2
   aliases arg1 the product is built in a temporary and copied back afterwards.
   This is the hand-scheduled NitroSDK MTX_MultMatrix33; the original's prologue,
   register homes and umull/mla sign-correction spills cannot be reproduced from
   C on this compiler, so this alias-safe equivalent is kept instead. */
void func_02109394(s32 *arg0, s32 *arg1, s32 *arg2) {
    Mtx33 tmp;
    s32 *dest = (arg2 == arg1) ? tmp.m : arg2;
    s64 v0, v1, v2;
    s32 x, y, z;

    x = arg0[0]; y = arg0[1]; z = arg0[2];
    v0 = ((((s64)y) * arg1[3]) + (((s64)x) * arg1[0])) + (((s64)z) * arg1[6]); dest[0] = (s32)(v0 >> 12);
    v1 = ((((s64)y) * arg1[4]) + (((s64)x) * arg1[1])) + (((s64)z) * arg1[7]); dest[1] = (s32)(v1 >> 12);
    v2 = ((((s64)y) * arg1[5]) + (((s64)x) * arg1[2])) + (((s64)z) * arg1[8]); dest[2] = (s32)(v2 >> 12);
    x = arg0[3]; y = arg0[4]; z = arg0[5];
    v2 = ((((s64)y) * arg1[5]) + (((s64)x) * arg1[2])) + (((s64)z) * arg1[8]); dest[5] = (s32)(v2 >> 12);
    v1 = ((((s64)y) * arg1[4]) + (((s64)x) * arg1[1])) + (((s64)z) * arg1[7]); dest[4] = (s32)(v1 >> 12);
    v0 = ((((s64)z) * (s64)arg1[6]) + (((s64)x) * (s64)arg1[0])) + (((s64)y) * (s64)arg1[3]); dest[3] = (s32)(v0 >> 12);
    x = arg0[6]; y = arg0[7]; z = arg0[8];
    v0 = ((((s64)y) * (s64)arg1[3]) + (((s64)x) * arg1[0])) + (((s64)z) * arg1[6]); dest[6] = (s32)(v0 >> 12);
    v1 = ((((s64)y) * arg1[4]) + (((s64)x) * arg1[1])) + (((s64)z) * arg1[7]); dest[7] = (s32)(v1 >> 12);
    v2 = ((((s64)y) * arg1[5]) + (((s64)x) * arg1[2])) + (((s64)z) * arg1[8]); dest[8] = (s32)(v2 >> 12);
    if (dest != arg2) *(Mtx33 *)arg2 = tmp;
}
/* Multiplies the Q12 vector vec by the column-major Q12 3x3 matrix m and stores
 * the three shifted dot products into dest (NitroSDK MTX_MultVec33).
 * NOTE (same execution): each component is the same x*m[0][i] + y*m[1][i] +
 * z*m[2][i] pattern used by the first row of func_02109394 (MTX_MultMatrix33)
 * and mtx_mult_matrix43 (MTX_MultMatrix43); the caller in main_0203C78C.c applies it
 * to eight vectors in succession.  There is no whole-function twin. */
void mtx_mult_vec33(const VecFx32 *vec, const MtxFx33 *m, VecFx32 *dest) {
    fx32 vx = vec->x;
    fx32 vy = vec->y;
    fx32 vz = vec->z;
    s64 dot0;
    s64 dot1;
    s64 dot2;
    dot0 = ((((s64)vx) * m->m[0][0]) + (((s64)vy) * m->m[1][0])) + (((s64)vz) * m->m[2][0]);
    dest->x = (s32)(dot0 >> MTX_FIXED_SHIFT);
    dot1 = ((((s64)vx) * m->m[0][1]) + (((s64)vy) * m->m[1][1])) + (((s64)vz) * m->m[2][1]);
    dest->y = (s32)(dot1 >> MTX_FIXED_SHIFT);
    dot2 = ((((s64)vx) * m->m[0][2]) + (((s64)vy) * m->m[1][2])) + (((s64)vz) * m->m[2][2]);
    dest->z = (s32)(dot2 >> MTX_FIXED_SHIFT);
}
void func_02109630(u32 *p) {
    u32 *end = p + 12;
    do {
        p[0] = 4096;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p += 4;
    } while (p != end);
}
#pragma thumb off
void mtx_copy43_to44(Row3 *src, Row3 *dst) {
}
void mtx_scale43(s32 *src, s32 *dst, s32 scaleX, s32 scaleY, s32 scaleZ) {
    /* NitroSDK MTX_Scale43: scale the nine linear words of a 12-word Q12 4x3
     * matrix via mtx_scale33, then copy its three translation words (9..11)
     * unchanged, so src may alias dst. NOTE (same execution): mtx_scale33 is
     * the 3x3 core of this wrapper; no whole-function twin exists here. */
    mtx_scale33(src, dst, scaleX, scaleY, scaleZ);
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
}

/* Same execution as original: invert a 12-word Q12 affine matrix (3x3 linear part
   plus translation) into dst via the G3 hardware reciprocal. Returns -1 for a
   singular matrix, else 0; src==dst is handled through a temporary buffer.
   No other function in this project has the same execution. */
s32 mtx_invert_matrix(s32 *src, s32 *dst) {
    s32 tmp[12], *inv = src == dst ? tmp : dst;
    s32 minor01, minor00, minor02, det, minor10, minor20, minor11, minor21, invDet;
    minor00 = (s32)(((s64)src[4] * src[8] - (s64)src[5] * src[7] + 2048) >> 12);
    minor01 = (s32)(((s64)src[3] * src[8] - (s64)src[5] * src[6] + 2048) >> 12);
    minor02 = (s32)(((s64)src[3] * src[7] - (s64)src[4] * src[6] + 2048) >> 12);
    det = (s32)(((s64)src[0] * minor00 - (s64)src[1] * minor01 + (s64)src[2] * minor02 + 2048) >> 12);
    if (!det)
        return -1;
    mtx_div_set_denominator(det);
    minor10 = (s32)(((s64)src[1] * src[8] - (s64)src[7] * src[2]) >> 12);
    minor20 = (s32)(((s64)src[1] * src[5] - (s64)src[4] * src[2]) >> 12);
    minor11 = (s32)(((s64)src[0] * src[8] - (s64)src[6] * src[2]) >> 12);
    minor21 = (s32)(((s64)src[0] * src[5] - (s64)src[3] * src[2]) >> 12);
    invDet = mtx_div_get_scale();
    inv[0] = (s32)(((s64)invDet * minor00) >> 12);
    inv[1] = -(s32)(((s64)invDet * minor10) >> 12);
    inv[2] = (s32)(((s64)invDet * minor20) >> 12);
    inv[3] = -(s32)(((s64)invDet * minor01) >> 12);
    inv[4] = (s32)(((s64)invDet * minor11) >> 12);
    inv[5] = -(s32)(((s64)invDet * minor21) >> 12);
    inv[6] = (s32)(((s64)invDet * minor02) >> 12);
    inv[7] = -(s32)(((s64)invDet * (s32)(((s64)src[0] * src[7] - (s64)src[6] * src[1]) >> 12)) >> 12);
    inv[8] = (s32)(((s64)invDet * (s32)(((s64)src[0] * src[4] - (s64)src[3] * src[1]) >> 12)) >> 12);
    inv[9] = -(s32)(((s64)inv[0] * src[9] + (s64)inv[3] * src[10] + (s64)inv[6] * src[11]) >> 12);
    inv[10] = -(s32)(((s64)inv[1] * src[9] + (s64)inv[4] * src[10] + (s64)inv[7] * src[11]) >> 12);
    inv[11] = -(s32)(((s64)inv[2] * src[9] + (s64)inv[5] * src[10] + (s64)inv[8] * src[11]) >> 12);
    if (inv == tmp)
        mtx_copy(tmp, dst);
    return 0;
}

/* Same execution as original: multiply the 3x4 Q12 matrix arg0 by the 3x4 Q12
   matrix arg1, shift each product down 12 bits (adding the translation row's
   arg1[9..11] for the last row), and store into arg2. When arg2 aliases arg1 the
   product is built in a temporary and copied back with 12-word ldmia/stmia.
   This is the hand-scheduled NitroSDK MTX_MultMatrix43; its fixed register homes
   and umull/mla sign-correction spills cannot be reproduced from C on this
   compiler, so this alias-safe equivalent is kept instead. */
void mtx_mult_matrix43(s32 *arg0, s32 *arg1, s32 *arg2) {
 Mtx44 tmp; s32 *dest; s64 v0,v1,v2; s32 x,y,z; dest=(arg2==arg1)?tmp.m:arg2;
 x=arg0[0];y=arg0[1];z=arg0[2];
 v0= ((s64)y*arg1[3]+(s64)z*arg1[6]) + ((s64)x*arg1[0]); dest[0]=v0>>12;
 v1= ((s64)y*arg1[4]+(s64)z*arg1[7]) + ((s64)x*arg1[1]); dest[1]=v1>>12;
 v2= ((s64)y*arg1[5]+(s64)z*arg1[8]) + ((s64)x*arg1[2]); dest[2]=v2>>12;
 x=arg0[3];y=arg0[4];z=arg0[5];
 v0= ((s64)y*arg1[5]+(s64)z*arg1[8]) + ((s64)x*arg1[2]);dest[5]=v0>>12;
 v1=(s64)x*arg1[1]+(s64)y*arg1[4]+(s64)z*arg1[7];dest[4]=v1>>12;
 v2=(s64)x*arg1[0]+(s64)y*arg1[3]+(s64)z*arg1[6];dest[3]=v2>>12;
 x=arg0[6];y=arg0[7];z=arg0[8];
 v0=(s64)x*arg1[0]+(s64)y*arg1[3]+(s64)z*arg1[6];dest[6]=v0>>12;
 v1=(s64)x*arg1[1]+(s64)y*arg1[4]+(s64)z*arg1[7];dest[7]=v1>>12;
 v2=(s64)x*arg1[2]+(s64)y*arg1[5]+(s64)z*arg1[8];dest[8]=v2>>12;
 x=arg0[9];y=arg0[10];z=arg0[11];
 v0=(s64)x*arg1[2]+(s64)y*arg1[5]+(s64)z*arg1[8];dest[11]=(s32)(arg1[11]+(v0>>12));
 v1=(s64)x*arg1[1]+(s64)y*arg1[4]+(s64)z*arg1[7];dest[10]=(s32)(arg1[10]+(v1>>12));
 v2=(s64)x*arg1[0]+(s64)y*arg1[3]+(s64)z*arg1[6];dest[9]=(s32)(arg1[9]+(v2>>12));
 if(dest==tmp.m)*(Mtx44*)arg2=tmp;
}

void vec3_normalize(s32 *, s32 *);
void vec3_cross_product(s32 *, s32 *, s32 *);
s32 vec3_dot_product(s32 *, s32 *);
#pragma thumb off
/* Same execution as original: build a Q12 look-at view matrix. zAxis is the
   normalized eye - target vector, xAxis is normalize(up x zAxis), and yAxis is
   zAxis x xAxis; the 3x4 matrix stores their components row-major followed by
   the negated eye dot products. vec3_normalize uses the G3 hardware reciprocal
   and vec3_cross_product / vec3_dot_product are the fixed-point cross/dot helpers.
   No other function in this project has the same execution. */
void mtx_build_look_at(s32 *eye, s32 *up, s32 *target, s32 *mtx) {
    s32 zAxis[3];
    s32 xAxis[3];
    s32 yAxis[3];
    zAxis[0] = eye[0] - target[0];
    zAxis[1] = eye[1] - target[1];
    zAxis[2] = eye[2] - target[2];
    vec3_normalize(zAxis, zAxis);
    vec3_cross_product(up, zAxis, xAxis);
    vec3_normalize(xAxis, xAxis);
    vec3_cross_product(zAxis, xAxis, yAxis);
    mtx[0] = xAxis[0];
    mtx[1] = yAxis[0];
    mtx[2] = zAxis[0];
    mtx[3] = xAxis[1];
    mtx[4] = yAxis[1];
    mtx[5] = zAxis[1];
    mtx[6] = xAxis[2];
    mtx[7] = yAxis[2];
    mtx[8] = zAxis[2];
    mtx[9] = -vec3_dot_product(eye, xAxis);
    mtx[10] = -vec3_dot_product(eye, yAxis);
    mtx[11] = -vec3_dot_product(eye, zAxis);
}

#pragma thumb off
void func_02109e28(s32 *p) {
    s32 i;
    s32 *new_var;
    for (i = (unsigned char)0; i < 4; ++i) {
        *(p++) = 4096;
        i = 0;
        if (1) {
            *(p++) = (*new_var = i);
            if (1) {
                *(p++) = 0;
                new_var = p++;
            }
        }
    }
}
void func_02109e54(void *arg0, void *arg1) {
    typedef struct {
        u32 x, y, z, pad;
    } Src;
    typedef struct {
        u32 x, y, z;
    } Dst;
    Src *src = (Src *)arg0;
    Dst *dst = (Dst *)arg1;
    s32 i;
    for (i = 0; i < 4; i++) {
        dst[i].x = src[i].x;
        dst[i].y = src[i].y;
        dst[i].z = src[i].z;
    }
}
