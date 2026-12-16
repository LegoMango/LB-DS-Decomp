/* 22 functions from 0x021035C0 to 0x021043CC (main), found by ds-decomp. */
#include "common.h"
extern u8 *gModelContext;
extern s32 gNodeTransform3[];
extern s32 gNodeTransform4[];
extern s32 gNodeTransform5[];

#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset

void func_02103e94(void *arg0, void *arg1) {
    s32 a, b, c, d, q, t;
    u16 x, y;
    s64 product;
    M2C_FIELD(arg0, s32 *, 0) = M2C_FIELD(arg1, s32 *, 24);
    M2C_FIELD(arg0, s32 *, 20) = M2C_FIELD(arg1, s32 *, 28);
    M2C_FIELD(arg0, s32 *, 4) = 0;
    a = M2C_FIELD(arg1, s32 *, 24);
    b = M2C_FIELD(arg1, s32 *, 36);
    x = M2C_FIELD(arg1, u16 *, 44);
    product = (s64)a * b;
    M2C_FIELD(arg0, s32 *, 48) = x * (0 - (s32)((u64)product >> 8));
    c = M2C_FIELD(arg1, s32 *, 28);
    d = M2C_FIELD(arg1, s32 *, 40);
    t = -(c << 1);
    product = (s64)d * c;
    y = M2C_FIELD(arg1, u16 *, 46);
    t += 8192;
    t = y * t;
    q = (s32)(product >> 8);
    M2C_FIELD(arg0, s32 *, 52) = y * q + (t << 3);
    M2C_FIELD(arg0, s32 *, 16) = 0;
}

/* Raw-table matrix-cmd builder for the identity-scale shear mode: writes an
 * identity Q12 2x2 (m00=m11=1.0, m01=m10=0) and an x/y translation of
 * -shearX*coefX*16 / shearY*coefY*16 into an 18-word GX transform packet.
 * NOTE (same execution): func_02104a24 and gx_matrix_cmd_builder_identity_shear
 * compute the identical packet from the same transform fields. */
void gx_raw_matrix_cmd_builder_identity_shear(void *cmd, void *xform) {
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M00) = MTX_FIXED_SCALE;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M11) = MTX_FIXED_SCALE;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M01) = 0;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TX) = (s32)((0 - (M2C_FIELD(xform, s32 *, XFORM_SHEAR_X) * M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X))) * 16);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TY) = (s32)(M2C_FIELD(xform, s32 *, XFORM_SHEAR_Y) * M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y) * 16);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M10) = 0;
}

/* One of the eight GX matrix-cmd builders: fills the Q12 2x2 matrix and the
 * x/y translation words of an 18-word transform packet from a transform object.
 * NOTE (same execution): gx_raw_matrix_cmd_builder_mode0 does the same matrix
 * divide and packet layout but adds shear-correction terms to the translation;
 * this builder omits them, leaving a plain shear-derived translation. */
void gx_raw_matrix_cmd_builder_no_shear_correction(void *cmd, void *xform) {
    s32 mtx_div_get_scale(void);
    s32 mtx_div_set_ratio(s32, s32);
    s32 coef_x_q12, coef_y_q12, shear_y16, scale_x, shear_x16, scale_y, m00, sx_shx16, sy_shx16, m11, diff, sum;

    coef_x_q12 = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X) << 12;
    coef_y_q12 = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y) << 12;
    mtx_div_set_ratio(coef_y_q12, coef_x_q12);
    shear_y16 = M2C_FIELD(xform, s16 *, XFORM_SHEAR_Y_16);
    scale_x = M2C_FIELD(xform, s32 *, XFORM_SCALE_X);
    shear_x16 = M2C_FIELD(xform, s16 *, XFORM_SHEAR_X_16);
    scale_y = M2C_FIELD(xform, s32 *, XFORM_SCALE_Y);
    sx_shx16 = (s64)scale_x * shear_x16 >> 12;
    m00 = (s64)scale_x * shear_y16 >> 12;
    sy_shx16 = (s64)scale_y * shear_x16 >> 12;
    m11 = (s64)scale_y * shear_y16 >> 12;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M00) = m00;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M11) = m11;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M01) = (-sy_shx16 * mtx_div_get_scale()) >> 12;
    mtx_div_set_ratio(coef_x_q12, coef_y_q12);
    diff = sy_shx16 - m11;
    sum = sx_shx16 + m00;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TX) = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X) * (M2C_FIELD(xform, s32 *, XFORM_SCALE_X) - sum) * 8;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TY) = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y) * (diff - M2C_FIELD(xform, s32 *, XFORM_SCALE_Y) + 8192) * 8;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M10) = (sx_shx16 * mtx_div_get_scale()) >> 12;
}

/* Execution-identical to the original: MWCC allocates +32 and +44 to
   different registers in the 48 store block than the target does, but the
   arithmetic and result are the same. */
#pragma cplusplus on
extern "C" s32 mtx_div_get_scale(void);
extern "C" M2C_UNK mtx_div_set_ratio(s32,s32);
#pragma cplusplus off
void func_02104038(void *arg0, void *arg1) {
    s32 func_0210a75c();
    M2C_UNK func_0210a7f0(s32, s32);
    s32 temp_r4, temp_r7, temp2;
    s32 w2;
    s32 sum2;
    temp_r4 = M2C_FIELD(arg1, u16 *, 44) << 12;
    temp_r7 = M2C_FIELD(arg1, u16 *, 46) << 12;
    func_0210a7f0(temp_r7, temp_r4);
    M2C_FIELD(arg0, s32 *, 0) = M2C_FIELD(arg1, s16 *, 34);
    M2C_FIELD(arg0, s32 *, 20) = M2C_FIELD(arg1, s16 *, 34);
    M2C_FIELD(arg0, s32 *, 4) = (0 - M2C_FIELD(arg1, s16 *, 32)) * func_0210a75c() >> 12;
    func_0210a7f0(temp_r4, temp_r7);
    w2 = M2C_FIELD(arg1, u16 *, 44);
    sum2 = M2C_FIELD(arg1, s16 *, 32) + M2C_FIELD(arg1, s16 *, 34);
    sum2 = -sum2;
    M2C_FIELD(arg0, s32 *, 48) = w2 * (sum2 + 4096) * 8;
    temp2 = (M2C_FIELD(arg1, s16 *, 32) - M2C_FIELD(arg1, s16 *, 34)) + 4096;
    w2 = M2C_FIELD(arg1, u16 *, 46);
    M2C_FIELD(arg0, s32 *, 52) = w2 * temp2 * 8;
    M2C_FIELD(arg0, s32 *, 16) = M2C_FIELD(arg1, s16 *, 32) * func_0210a75c() >> 12;
}
/* Builds a diagonal GX matrix packet: m00/m11 are the transform's x/y Q12 scales,
 * the cross terms and x translation are zero, and the y translation is
 * coefY * (2*MTX_FIXED_SCALE - 2*scaleY) * 8.
 * NOTE (same execution): gx_matrix_cmd_builder_diagonal_y_translation writes the same diagonal packet from the
 * same fields with a different translation formula, and func_02104c3c fills the
 * same layout; none is byte-identical to this one. */
void gx_raw_matrix_cmd_builder_diagonal_y_translation(void *cmd, void *xform) {
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M00) = M2C_FIELD(xform, s32 *, XFORM_SCALE_X);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M11) = M2C_FIELD(xform, s32 *, XFORM_SCALE_Y);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M01) = 0;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TX) = 0;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TY) = (s32)(M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y) * ((0 - (M2C_FIELD(xform, s32 *, XFORM_SCALE_Y) * 2)) + (u32)(MTX_FIXED_SCALE * 2)) * 8);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M10) = 0;
}

/* Raw-table matrix-cmd builder: writes the identity Q12 2x2 (1.0 on m00/m11,
 * zero cross terms m01/m10) and zero x/y translation into a GX transform packet.
 * NOTE (same execution): gx_alt_matrix_cmd_builder_identity and
 * gx_matrix_set_identity write this same identity packet with byte-identical
 * code. */
void gx_raw_matrix_cmd_builder_identity(void *packet) {
    M2C_FIELD(packet, s32 *, MATRIX_PKT_M00) = MTX_FIXED_SCALE;
    M2C_FIELD(packet, s32 *, MATRIX_PKT_M01) = 0;
    M2C_FIELD(packet, s32 *, MATRIX_PKT_M10) = 0;
    M2C_FIELD(packet, s32 *, MATRIX_PKT_M11) = MTX_FIXED_SCALE;
    M2C_FIELD(packet, s32 *, MATRIX_PKT_TX) = 0;
    M2C_FIELD(packet, s32 *, MATRIX_PKT_TY) = 0;
}

/* Builds an 18-word GX "load composed transform" packet from a transform object
 * and enqueues it. Unlike gx_build_matrix_cmd_18 this does not preprocess the
 * identity/no-scale/no-shear flags: the eight builders in g_raw_matrix_cmd_builders
 * fill cmd[2..17] directly, then non-unit extra x/y scales (Q12, 4096 = 1.0)
 * rescale three columns each.
 * NOTE (same execution): gx_build_matrix_cmd_18_alt has the identical body; it differs only in
 * the builder table it dispatches through (g_alt_matrix_cmd_builders). */
void gx_build_matrix_cmd_18_raw(void *xform) {
    M2C_UNK gx_cmd_enqueue(M2C_UNK, void *, M2C_UNK);
    extern void (*g_raw_matrix_cmd_builders[])(void *, void *);
    s32 cmd[19];
    void *ptr;

    if (*(s32 *)xform & XFORM_FLAG_ALT_CMD) {
        cmd[0] = GX_CMD_MATRIX_A;
    } else {
        cmd[0] = GX_CMD_MATRIX_B;
    }
    cmd[1] = 3;
    cmd[18] = 2;
    cmd[16] = 0;
    cmd[13] = 0;
    cmd[12] = 0;
    cmd[11] = 0;
    cmd[10] = 0;
    cmd[9] = 0;
    cmd[8] = 0;
    cmd[5] = 0;
    cmd[4] = 0;
    cmd[17] = MTX_FIXED_SCALE;
    g_raw_matrix_cmd_builders[*(s32 *)xform & 7](&cmd[2], xform);
    if (*(s32 *)((u8 *)xform + XFORM_EXTRA_SCALE_X) != MTX_FIXED_SCALE) {
        cmd[2] = (s32)(((s64) * (s32 *)((u8 *)xform + XFORM_EXTRA_SCALE_X) * cmd[2]) >> 12);
        cmd[3] = (s32)(((s64) * (s32 *)((u8 *)xform + XFORM_EXTRA_SCALE_X) * cmd[3]) >> 12);
        cmd[14] = (s32)(((s64) * (s32 *)((u8 *)xform + XFORM_EXTRA_SCALE_X) * cmd[14]) >> 12);
    }
    if (*(s32 *)((u8 *)xform + XFORM_EXTRA_SCALE_Y) != MTX_FIXED_SCALE) {
        cmd[6] = (s32)(((s64) * (s32 *)((u8 *)xform + XFORM_EXTRA_SCALE_Y) * cmd[6]) >> 12);
        cmd[7] = (s32)(((s64) * (s32 *)((u8 *)xform + XFORM_EXTRA_SCALE_Y) * cmd[7]) >> 12);
        cmd[15] = (s32)(((s64) * (s32 *)((u8 *)xform + XFORM_EXTRA_SCALE_Y) * cmd[15]) >> 12);
    }
    ptr = cmd;
    gx_cmd_enqueue(cmd[0], (s8 *)ptr + 4, 18);
}

/* Emit the GX transform command sequence held in a transform packet: optional
 * scale/translation setup, a 12-word (or compact 9-word) shear matrix, then the
 * identity-scale vector unless XFORM_FLAG_IDENTITY is set.  The final
 * `if (flags & XFORM_FLAG_IDENTITY) return; gx_cmd_enqueue(27, ... + 4, 3);`
 * tail has the same execution as in gx_emit_matrix_and_final_vector_cmds and gx_emit_cached_transform_cmds; the rest
 * handles more flag cases than either. */
void gx_emit_transform_cmds(void *xform) {
    M2C_UNK gx_cmd_enqueue(M2C_UNK, void *, M2C_UNK);
    s32 scaledTranslation[3];
    s32 useAltCmd = 0;
    s32 cmdMode = M2C_FIELD(xform, s32 *, XFORM_FLAGS) & (XFORM_FLAG_ALT_CMD | XFORM_FLAG_TRANSFORM_SET);
    void *matrix;
    if (cmdMode == 0)
        gx_cmd_enqueue(27, (s8 *)xform + 28, 3);
    if (!(M2C_FIELD(xform, s32 *, XFORM_FLAGS) & XFORM_FLAG_NO_SHEAR)) {
        if (cmdMode)
            useAltCmd = 1;
        else {
            scaledTranslation[0] = (s64)M2C_FIELD(xform, s32 *, 76) * M2C_FIELD(xform, s32 *, 16) >> 12;
            scaledTranslation[1] = (s64)M2C_FIELD(xform, s32 *, 80) * M2C_FIELD(xform, s32 *, 20) >> 12;
            scaledTranslation[2] = (s64)M2C_FIELD(xform, s32 *, 84) * M2C_FIELD(xform, s32 *, 24) >> 12;
            gx_cmd_enqueue(28, scaledTranslation, 3);
        }
    }
    if (!(M2C_FIELD(xform, s32 *, XFORM_FLAGS) & XFORM_FLAG_NO_SCALE)) {
        matrix = (s8 *)xform + 40;
        if (useAltCmd)
            gx_cmd_enqueue(25, matrix, 12);
        else
            gx_cmd_enqueue(26, matrix, 9);
    } else if (useAltCmd)
        gx_cmd_enqueue(28, (s8 *)xform + 76, 3);
    if (cmdMode == 0)
        gx_cmd_enqueue(27, (s8 *)xform + 16, 3);
    if (M2C_FIELD(xform, s32 *, XFORM_FLAGS) & XFORM_FLAG_IDENTITY)
        return;
    gx_cmd_enqueue(27, (s8 *)xform + 4, 3);
}
