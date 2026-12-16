/* 19 functions from 0x021043CC to 0x021052D8 (main), found by ds-decomp. */
#include "common.h"

/* Animation callback that refreshes one node's cached transform. The six
   gNodeTransformN arrays form a 24-byte 12.12 fixed-point cache per node, and a
   dirty bit at gModelContext+196 marks nodes whose transform is still raw.
   With flags & 4 the source transform is copied through; otherwise the joint's
   6-word scale matrix is composed with the source node's cached transform.
   The result is written to dstNode and copied into the joint result block.
   Note: Model_UpdateTranslationNodeTransform performs the same cache-update job for the sibling
   (translation-oriented) node-transform class. */
void Model_UpdateNodeTransform(u32 *result, u32 *scaleMat, u8 *node, u32 flags) {
    void CopyWords(void *, void *, ...);
    extern u32 *gModelContext;
    extern u8 gNodeTransform0[], gNodeTransform1[], gNodeTransform2[], gNodeTransform3[], gNodeTransform4[], gNodeTransform5[];
    u32 dstNode = node[1], srcNode = node[2];
    u32 *dirtyBits;
    if (flags & 4) {
        result[0] |= 1;
        dirtyBits = gModelContext;
        if (*(u32 *)((u8 *)(dirtyBits + (srcNode >> 5)) + 196) & (1u << (srcNode & 31))) {
            dirtyBits = (u32 *)((u8 *)dirtyBits + 196);
            dirtyBits[dstNode >> 5] |= 1u << (dstNode & 31);
            result[0] |= 24;
            return;
        }
        CopyWords(gNodeTransform0 + srcNode * 24, gNodeTransform0 + dstNode * 24, 24);
        CopyWords(gNodeTransform0 + srcNode * 24, result + 4, 24);
        return;
    }
    result[1] = scaleMat[0];
    result[2] = scaleMat[1];
    result[3] = scaleMat[2];
    dirtyBits = gModelContext;
    if (*(u32 *)((u8 *)(dirtyBits + (srcNode >> 5)) + 196) & (1u << (srcNode & 31))) {
        CopyWords(scaleMat, gNodeTransform0 + dstNode * 24);
        dirtyBits = (u32 *)((u8 *)gModelContext + 196);
        dirtyBits[dstNode >> 5] &= ~(1u << (dstNode & 31));
        result[0] |= 24;
        return;
    }
    {
        u32 srcOffset = srcNode * 24, dstOffset = dstNode * 24;
        s64 product;
        dirtyBits = (u32 *)((u8 *)dirtyBits + 196);
        dirtyBits[dstNode >> 5] &= ~(1u << (dstNode & 31));
        *(u32 *)(gNodeTransform0 + dstOffset) = (u32)(((s64)(s32)scaleMat[0] * *(volatile s32 *)(gNodeTransform0 + srcOffset)) >> 12);
        *(u32 *)(gNodeTransform1 + dstOffset) = (u32)(((s64)(s32)scaleMat[1] * *(volatile s32 *)(gNodeTransform1 + srcOffset)) >> 12);
        *(u32 *)(gNodeTransform2 + dstOffset) = (u32)(((s64)(s32)scaleMat[2] * *(volatile s32 *)(gNodeTransform2 + srcOffset)) >> 12);
        *(u32 *)(gNodeTransform3 + dstOffset) = (u32)(((s64)(s32)scaleMat[3] * *(volatile s32 *)(gNodeTransform3 + srcOffset)) >> 12);
        *(u32 *)(gNodeTransform4 + dstOffset) = (u32)(((s64)(s32)scaleMat[4] * *(volatile s32 *)(gNodeTransform4 + srcOffset)) >> 12);
        *(u32 *)(gNodeTransform5 + dstOffset) = (u32)(((s64)(s32)scaleMat[5] * *(volatile s32 *)(gNodeTransform5 + srcOffset)) >> 12);
        CopyWords(gNodeTransform0 + srcOffset, result + 4, 24);
    }
}

/* Builds a 15-word GX "load composed transform" packet from a transform object
 * and enqueues it. The flags pick the packed command word (bit 3), whether the
 * shear is suppressed (bit 2) and whether the scale is identity (bit 0). The
 * packet carries the Q12 x/y scale on the diagonal and the computed x/y shear
 * terms; non-unit extra x/y scales rescale those columns by 12.4 fixed point.
 * NOTE (same execution): the x and y shear computations and the two extra-scale
 * rescale blocks are the same code repeated with different field offsets. */
void gx_build_shear_matrix_cmd(void *xform) {
    M2C_UNK gx_cmd_enqueue(M2C_UNK, void *, M2C_UNK);
    s32 cmd[15];
    void *ptr;

    if (*(s32 *)xform & XFORM_FLAG_ALT_CMD) {
        cmd[0] = GX_CMD_SHEAR_MATRIX_A;
    } else {
        cmd[0] = GX_CMD_SHEAR_MATRIX_B;
    }
    cmd[1] = 3;
    cmd[14] = 2;
    cmd[13] = 0;
    cmd[10] = 0;
    cmd[9] = 0;
    cmd[8] = 0;
    cmd[7] = 0;
    cmd[5] = 0;
    cmd[4] = 0;
    cmd[3] = 0;

    if (*(s32 *)xform & XFORM_FLAG_NO_SHEAR) {
        cmd[11] = 0;
        cmd[12] = 0;
        if (*(s32 *)xform & XFORM_FLAG_IDENTITY) {
            cmd[2] = MTX_FIXED_SCALE;
            cmd[6] = MTX_FIXED_SCALE;
        } else {
            cmd[2] = *(s32 *)((u8 *)xform + XFORM_SCALE_X);
            cmd[6] = *(s32 *)((u8 *)xform + XFORM_SCALE_Y);
        }
    } else {
        if (*(s32 *)xform & XFORM_FLAG_IDENTITY) {
            s32 shear;
            shear = -(*(s32 *)((u8 *)xform + XFORM_SHEAR_X) << 4);
            cmd[11] = shear * *(u16 *)((u8 *)xform + XFORM_SHEAR_COEF_X);
            shear = -(*(s32 *)((u8 *)xform + XFORM_SHEAR_Y) << 4);
            cmd[12] = shear * *(u16 *)((u8 *)xform + XFORM_SHEAR_COEF_Y);
            cmd[2] = MTX_FIXED_SCALE;
            cmd[6] = MTX_FIXED_SCALE;
        } else {
            s64 product;
            s32 shear;
            product = (s64) * (s32 *)((u8 *)xform + XFORM_SCALE_X) * *(s32 *)((u8 *)xform + XFORM_SHEAR_X);
            shear = -(s32)(product >> 8);
            cmd[11] = *(u16 *)((u8 *)xform + XFORM_SHEAR_COEF_X) * shear;
            product = (s64) * (s32 *)((u8 *)xform + XFORM_SCALE_Y) * *(s32 *)((u8 *)xform + XFORM_SHEAR_Y);
            shear = -(s32)(product >> 8);
            cmd[12] = *(u16 *)((u8 *)xform + XFORM_SHEAR_COEF_Y) * shear;
            cmd[2] = *(s32 *)((u8 *)xform + XFORM_SCALE_X);
            cmd[6] = *(s32 *)((u8 *)xform + XFORM_SCALE_Y);
        }
    }

    if (*(s32 *)((u8 *)xform + XFORM_EXTRA_SCALE_X) != MTX_FIXED_SCALE) {
        cmd[2] = (s32)(((s64) * (s32 *)((u8 *)xform + XFORM_EXTRA_SCALE_X) * cmd[2]) >> 12);
        cmd[11] = (s32)(((s64) * (s32 *)((u8 *)xform + XFORM_EXTRA_SCALE_X) * cmd[11]) >> 12);
    }
    if (*(s32 *)((u8 *)xform + XFORM_EXTRA_SCALE_Y) != MTX_FIXED_SCALE) {
        cmd[6] = (s32)(((s64) * (s32 *)((u8 *)xform + XFORM_EXTRA_SCALE_Y) * cmd[6]) >> 12);
        cmd[12] = (s32)(((s64) * (s32 *)((u8 *)xform + XFORM_EXTRA_SCALE_Y) * cmd[12]) >> 12);
    }

    ptr = cmd;
    gx_cmd_enqueue(cmd[0], (u8 *)ptr + 4, 14);
}

/* Builder of the GX 18-word transform packet family: fills the Q12 2x2 matrix
 * (m01/m10 cross terms divided by the hardware divider) and derives the x/y
 * translation by rotating an offset through the matrix columns plus a half-size
 * term. NOTE (same execution): no other builder has this exact body;
 * gx_matrix_cmd_builder_mode0 builds the same 2x2 matrix with a different
 * translation, and gx_matrix_cmd_builder_no_shear_translation is the no-shear variant of this rotation. */
void gx_matrix_cmd_builder_rotated_translation(void *cmd, void *xform) {
    s32 mtx_div_get_scale(void);
    s32 mtx_div_set_ratio(s32, s32);
    s32 coef_x_q12, coef_y_q12, shear_y16, scale_x, shear_x16, scale_y;
    s32 m00, sx_shx16, m11, sy_shx16, offset_x, offset_y;
    s64 sum, diff;

    coef_x_q12 = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X) << 12;
    coef_y_q12 = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y) << 12;
    mtx_div_set_ratio(coef_y_q12, coef_x_q12);
    shear_y16 = M2C_FIELD(xform, s16 *, XFORM_SHEAR_Y_16);
    scale_x = M2C_FIELD(xform, s32 *, XFORM_SCALE_X);
    shear_x16 = M2C_FIELD(xform, s16 *, XFORM_SHEAR_X_16);
    scale_y = M2C_FIELD(xform, s32 *, XFORM_SCALE_Y);
    m00 = (s64)scale_x * shear_y16 >> 12;
    sx_shx16 = (s64)scale_x * shear_x16 >> 12;
    m11 = (s64)scale_y * shear_y16 >> 12;
    sy_shx16 = (s64)scale_y * shear_x16 >> 12;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M00) = m00;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M11) = m11;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M01) = (sy_shx16 * mtx_div_get_scale()) >> 12;
    mtx_div_set_ratio(coef_x_q12, coef_y_q12);
    coef_x_q12 = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X);
    coef_y_q12 = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y);
    offset_y = (M2C_FIELD(xform, s32 *, XFORM_SHEAR_Y) * coef_y_q12) + (-coef_y_q12 << 11);
    offset_x = (-coef_x_q12 << 11) - (M2C_FIELD(xform, s32 *, XFORM_SHEAR_X) * coef_x_q12);
    diff = (s64)m00 * offset_x - (s64)sx_shx16 * offset_y;
    sum = (s64)sy_shx16 * offset_x + (s64)m11 * offset_y;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TX) = (s32)(diff >> 8) + (coef_x_q12 << 15);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TY) = (M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y) << 15) + (s32)(sum >> 8);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M10) = (-sx_shx16 * mtx_div_get_scale()) >> 12;
}

/* Matrix-cmd builder for the unit-scale shear mode: fills the Q12 2x2 and x/y
 * translation of a matrix packet from the shear coefficients, with the hardware
 * divider producing the cross terms and the shear offset folded into both
 * translations. NOTE (same execution): the divider/2x2 skeleton is shared with
 * gx_matrix_cmd_builder_rotated_translation and
 * gx_matrix_cmd_builder_no_shear_translation; gx_matrix_cmd_builder_unit_scale_half_translation is the closest twin,
 * differing only by dropping the shear offset.  No byte-identical twin exists. */
void gx_matrix_cmd_builder_shear_offset_translation(void *cmd, void *xform) {
    s32 coefXQ12, coefYQ12, coefX, coefY, offsetY, shearX16, offsetX, shearY16;
    s64 sum, diff;

    coefXQ12 = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X) << 12;
    coefYQ12 = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y) << 12;
    mtx_div_set_ratio(coefYQ12, coefXQ12);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M00) = (s32)M2C_FIELD(xform, s16 *, XFORM_SHEAR_Y_16);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M11) = (s32)M2C_FIELD(xform, s16 *, XFORM_SHEAR_Y_16);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M01) = (s32)((s32)(M2C_FIELD(xform, s16 *, XFORM_SHEAR_X_16) * mtx_div_get_scale()) >> 12);
    mtx_div_set_ratio(coefXQ12, coefYQ12);
    coefX = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X);
    coefY = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y);
    offsetY = (M2C_FIELD(xform, s32 *, XFORM_SHEAR_Y) * coefY) + ((0 - coefY) << 11);
    shearX16 = M2C_FIELD(xform, s16 *, XFORM_SHEAR_X_16);
    offsetX = ((0 - coefX) << 11) - (M2C_FIELD(xform, s32 *, XFORM_SHEAR_X) * coefX);
    shearY16 = M2C_FIELD(xform, s16 *, XFORM_SHEAR_Y_16);
    diff = (s64)shearY16 * offsetX - (s64)shearX16 * offsetY;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TX) = (s32)((s32)(diff >> 8) + (coefX << 15));
    coefX = M2C_FIELD(xform, s16 *, XFORM_SHEAR_Y_16);
    sum = (s64)M2C_FIELD(xform, s16 *, XFORM_SHEAR_X_16) * offsetX + (s64)coefX * offsetY;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TY) = (s32)((M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y) << 15) + (s32)(sum >> 8));
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M10) = (s32)((s32)((0 - M2C_FIELD(xform, s16 *, XFORM_SHEAR_X_16)) * mtx_div_get_scale()) >> 12);
}

/* Fills the Q12 2x2 and x/y translation of a matrix packet from a transform
 * whose scale is diagonal (cross terms zero): the shear-offset columns
 * (-coef<<11 - shear*coef) are rotated through the x/y scales and biased by
 * coef<<15. NOTE (same execution): no byte-identical twin;
 * gx_matrix_cmd_builder_mode2 uses the same scale-diagonal layout but folds the
 * shear offset differently, and gx_matrix_cmd_builder_shear_offset_translation
 * builds the same offset columns with a full divider-based 2x2. */
void gx_matrix_cmd_builder_scaled_shear_offset(void *cmd, void *xform) {
    s32 offset_x;
    s32 scale_x;
    s32 offset_y;
    s32 shear_y;
    u16 coef_x;
    u16 coef_y;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M00) = M2C_FIELD(xform, s32 *, XFORM_SCALE_X);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M11) = M2C_FIELD(xform, s32 *, XFORM_SCALE_Y);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M01) = 0;
    coef_x = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X);
    coef_y = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y);
    offset_x = ((0 - (s32)coef_x) << MATRIX_HALF_OFFSET_SHIFT) - M2C_FIELD(xform, s32 *, XFORM_SHEAR_X) * coef_x;
    scale_x = M2C_FIELD(xform, s32 *, XFORM_SCALE_X);
    shear_y = M2C_FIELD(xform, s32 *, XFORM_SHEAR_Y);
    offset_y = shear_y * coef_y + ((0 - (s32)coef_y) << MATRIX_HALF_OFFSET_SHIFT);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TX) = (s32)(((s64)scale_x * offset_x) >> 8) + ((s32)coef_x << MATRIX_HALF_SIZE_SHIFT);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TY) = (s32)(((s64)M2C_FIELD(xform, s32 *, XFORM_SCALE_Y) * offset_y) >> 8) + (M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y) << MATRIX_HALF_SIZE_SHIFT);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M10) = 0;
}

/* g_alt_matrix_cmd_builders[3]: writes an identity Q12 2x2 (1.0 on the
 * diagonal, zero cross terms) into a matrix packet, with an x/y translation of
 * -shearX*coefX*16 / shearY*coefY*16.
 * NOTE (same execution): gx_matrix_cmd_builder_identity_shear and
 * gx_raw_matrix_cmd_builder_identity_shear fill the same packet from the same
 * transform fields. */
void gx_alt_matrix_cmd_builder_identity_shear(void *cmd, void *xform) {
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M00) = MTX_FIXED_SCALE;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M11) = MTX_FIXED_SCALE;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M01) = 0;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TX) = (s32)((0 - M2C_FIELD(xform, s32 *, XFORM_SHEAR_X)) * M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X) * 16);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TY) = (s32)(M2C_FIELD(xform, s32 *, XFORM_SHEAR_Y) * M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y) * 16);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M10) = 0;
}

/* Matrix-cmd builder table member: fills the Q12 2x2 matrix and x/y translation
 * of an 18-word GX matrix packet from a transform object, with the cross terms
 * divided by the hardware divider. Unlike gx_matrix_cmd_builder_rotated_translation
 * the translation uses only the half-size term (no shear offset).
 * NOTE (same execution): the 2x2 matrix, divider setup and cross terms are
 * byte-for-byte the same as gx_matrix_cmd_builder_rotated_translation; only the
 * translation math differs. */
void gx_matrix_cmd_builder_no_shear_translation(void *cmd, void *xform) {
    s32 mtx_div_get_scale(void);
    s32 mtx_div_set_ratio(s32, s32);
    s32 coef_x_q12, coef_y_q12, shear_y16, scale_x, shear_x16, scale_y;
    s32 m00, sx_shx16, m11, sy_shx16, nx, ny;
    s64 sum, diff;

    coef_x_q12 = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X) << 12;
    coef_y_q12 = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y) << 12;
    mtx_div_set_ratio(coef_y_q12, coef_x_q12);
    shear_y16 = M2C_FIELD(xform, s16 *, XFORM_SHEAR_Y_16);
    scale_x = M2C_FIELD(xform, s32 *, XFORM_SCALE_X);
    shear_x16 = M2C_FIELD(xform, s16 *, XFORM_SHEAR_X_16);
    scale_y = M2C_FIELD(xform, s32 *, XFORM_SCALE_Y);
    m00 = (s64)scale_x * shear_y16 >> 12;
    sx_shx16 = (s64)scale_x * shear_x16 >> 12;
    m11 = (s64)scale_y * shear_y16 >> 12;
    sy_shx16 = (s64)scale_y * shear_x16 >> 12;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M00) = m00;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M11) = m11;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M01) = (sy_shx16 * mtx_div_get_scale()) >> 12;
    mtx_div_set_ratio(coef_x_q12, coef_y_q12);
    coef_x_q12 = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X);
    nx = -coef_x_q12 << 11;
    ny = -M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y) << 11;
    sum = (s64)sy_shx16 * nx + (s64)m11 * ny;
    diff = (s64)m00 * nx - (s64)sx_shx16 * ny;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TX) = (s32)(diff >> 8) + (coef_x_q12 << 15);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TY) = (s32)(sum >> 8) + (M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y) << 15);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M10) = (-sx_shx16 * mtx_div_get_scale()) >> 12;
}

/* g_alt_matrix_cmd_builders[5]: unit-scale shear builder with a half-size-only
 * translation. The shear u16s form the Q12 diagonal, the divider supplies the
 * cross terms, and the -coef<<11 offset columns are rotated for x/y without the
 * s32 shear offsets. NOTE (same execution): the divider/2x2 skeleton matches
 * gx_matrix_cmd_builder_shear_offset_translation and
 * gx_matrix_cmd_builder_no_shear_translation; dropping the shear offset from the
 * former gives this body, and using scaled fields instead gives the latter. */
void gx_matrix_cmd_builder_unit_scale_half_translation(void *cmd, void *xform) {
    s32 mtx_div_get_scale();
    s32 mtx_div_set_ratio(s32, s32);
    s32 coef_x_q12;
    s32 coef_y_q12;
    s32 offset_x;
    s32 offset_y;
    u32 coef_x;
    int shear_x16_off;
    s64 diff;
    s16 shear_x16;

    coef_x_q12 = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X) << 12;
    coef_y_q12 = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y) << 12;
    mtx_div_set_ratio(coef_y_q12, coef_x_q12);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M00) = M2C_FIELD(xform, s16 *, XFORM_SHEAR_Y_16);
    shear_x16_off = XFORM_SHEAR_X_16;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M11) = M2C_FIELD(xform, s16 *, XFORM_SHEAR_Y_16);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M01) = (M2C_FIELD(xform, s16 *, XFORM_SHEAR_X_16) * mtx_div_get_scale()) >> 12;
    mtx_div_set_ratio(coef_x_q12, coef_y_q12);
    coef_x = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X);
    offset_x = (-((s32)coef_x)) << MATRIX_HALF_OFFSET_SHIFT;
    offset_y = (-((s32)M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y))) << MATRIX_HALF_OFFSET_SHIFT;
    diff = (((s64)M2C_FIELD(xform, s16 *, XFORM_SHEAR_Y_16)) * offset_x) - (((s64)M2C_FIELD(xform, s16 *, XFORM_SHEAR_X_16)) * offset_y);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TX) = ((s32)(diff >> 8)) + (coef_x << MATRIX_HALF_SIZE_SHIFT);
    shear_x16 = M2C_FIELD(xform, s16 *, shear_x16_off);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TY) =
        ((s32)(((((s64)shear_x16) * offset_x) + (((s64)M2C_FIELD(xform, s16 *, XFORM_SHEAR_Y_16)) * offset_y)) >> 8)) + (M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y) << MATRIX_HALF_SIZE_SHIFT);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M10) = ((-M2C_FIELD(xform, s16 *, XFORM_SHEAR_X_16)) * mtx_div_get_scale()) >> 12;
}

/* Fills a GX matrix packet with a diagonal Q12 2x2 of the transform's x/y scales
   (cross terms zeroed) and x/y translations of (1.0 - scale) * shearCoef * 8.
   NOTE (same execution): gx_raw_matrix_cmd_builder_diagonal_y_translation and gx_matrix_cmd_builder_diagonal_y_translation fill the same diagonal
   packet from the same transform fields with different translation formulas; the
   gx_matrix_cmd_builder_mode* helpers share this packet layout. */
void func_02104c3c(void *cmd, void *xform) {
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M00) = (s32)M2C_FIELD(xform, s32 *, XFORM_SCALE_X);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M11) = (s32)M2C_FIELD(xform, s32 *, XFORM_SCALE_Y);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M01) = 0;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TX) = (s32)((MTX_FIXED_SCALE - M2C_FIELD(xform, s32 *, XFORM_SCALE_X)) * M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X) * 8);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TY) = (s32)((MTX_FIXED_SCALE - M2C_FIELD(xform, s32 *, XFORM_SCALE_Y)) * M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y) * 8);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M10) = 0;
}

/* Alt-table matrix-cmd builder: writes the identity Q12 2x2 (1.0 on m00/m11,
 * zero cross terms m01/m10) and zero x/y translation into a GX transform packet.
 * NOTE (same execution): gx_matrix_set_identity and
 * gx_raw_matrix_cmd_builder_identity write this same identity packet with
 * byte-identical code. */
void gx_alt_matrix_cmd_builder_identity(void *packet) {
    M2C_FIELD(packet, s32 *, MATRIX_PKT_M00) = MTX_FIXED_SCALE;
    M2C_FIELD(packet, s32 *, MATRIX_PKT_M01) = 0;
    M2C_FIELD(packet, s32 *, MATRIX_PKT_M10) = 0;
    M2C_FIELD(packet, s32 *, MATRIX_PKT_M11) = MTX_FIXED_SCALE;
    M2C_FIELD(packet, s32 *, MATRIX_PKT_TX) = 0;
    M2C_FIELD(packet, s32 *, MATRIX_PKT_TY) = 0;
}

/* Builds an 18-word GX "load composed transform" packet through the alternate
 * builder table and enqueues it. The eight g_alt_matrix_cmd_builders fill
 * cmd[2..17]; non-unit extra x/y scales (Q12, 4096 = 1.0) then rescale three
 * columns each. Unlike gx_build_matrix_cmd_18, the flags are not preprocessed.
 * NOTE (same execution): gx_build_matrix_cmd_18_raw has the identical body; only
 * the builder table differs, and gx_build_matrix_cmd_18 uses the same layout. */
void gx_build_matrix_cmd_18_alt(void *xform) {
    M2C_UNK gx_cmd_enqueue(M2C_UNK, void *, M2C_UNK);
    extern void (*g_alt_matrix_cmd_builders[])(void *, void *);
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
    g_alt_matrix_cmd_builders[*(s32 *)xform & 7](&cmd[2], xform);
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

/* Mode 0 of g_matrix_cmd_builders: fills the Q12 2x2 matrix and the x/y
 * translation of an 18-word GX matrix command from a transform object.
 * NOTE (same execution): no other builder has this exact body; gx_matrix_cmd_builder_mode4
 * is the closest sibling, sharing the divide setup and packet layout but with
 * simpler translation math. */
void gx_matrix_cmd_builder_mode0(void *cmd, void *xform) {
    s32 mtx_div_get_scale(void);
    M2C_UNK mtx_div_set_ratio(s32, s32);
    s32 scale_x, shear_y16, m10, m01, scale_y, shear_x16, coef_x_q12, coef_y_q12, scale_cross, scale_y_2;
    s64 sum, diff;

    coef_x_q12 = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X) << 12;
    coef_y_q12 = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y) << 12;
    mtx_div_set_ratio(coef_y_q12, coef_x_q12);
    shear_y16 = M2C_FIELD(xform, s16 *, XFORM_SHEAR_Y_16);
    scale_x = M2C_FIELD(xform, s32 *, XFORM_SCALE_X);
    shear_x16 = M2C_FIELD(xform, s16 *, XFORM_SHEAR_X_16);
    scale_y = M2C_FIELD(xform, s32 *, XFORM_SCALE_Y);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M00) = (s32)((s64)scale_x * shear_y16 >> 12);
    m01 = (s32)((s64)scale_x * shear_x16 >> 12);
    m10 = (s32)((s64)scale_y * shear_y16 >> 12);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M11) = m10;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M01) = (s32)((s32)((s64)scale_y * shear_x16 >> 12) * mtx_div_get_scale() >> 12);
    mtx_div_set_ratio(coef_x_q12, coef_y_q12);
    scale_y_2 = M2C_FIELD(xform, s32 *, XFORM_SCALE_Y);
    shear_x16 = M2C_FIELD(xform, s16 *, XFORM_SHEAR_X_16);
    scale_y = M2C_FIELD(xform, s32 *, XFORM_SHEAR_X);
    scale_x = M2C_FIELD(xform, s32 *, XFORM_SHEAR_Y);
    shear_y16 = M2C_FIELD(xform, s16 *, XFORM_SHEAR_Y_16);
    sum = (s64)scale_y * shear_y16 + (s64)scale_x * shear_x16;
    diff = (s64)scale_y * shear_x16 - (s64)scale_x * shear_y16;
    shear_x16 = (s32)(((diff >> 12) * scale_y_2) >> 12);
    scale_cross = (s32)(((sum >> 12) * M2C_FIELD(xform, s32 *, XFORM_SCALE_X)) >> 12);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TX) = (m01 - scale_cross) * M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X) * 16;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TY) = (-M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y)) * (m10 + shear_x16 - 4096) * 16;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M10) = (-m01 * mtx_div_get_scale()) >> 12;
}

/* g_matrix_cmd_builders[1]: fills the Q12 2x2 and x/y translation of a matrix
 * packet, using the hardware divider for the cross terms and rotating the shear
 * offset by the 2x2 columns. NOTE (same execution): no other builder has this
 * exact body; gx_matrix_cmd_builder_unit_scale_coef_translation shares the divider/2x2 skeleton without the rotated
 * offset, and gx_matrix_cmd_builder_mode0 shares the divider setup and layout. */
void gx_matrix_cmd_builder_mode1(void *cmd, void *xform) {
    s32 mtx_div_get_scale();
    M2C_UNK mtx_div_set_ratio(s32, s32);
    s16 shearX16;
    s16 shearY16;
    s32 shearX;
    s32 coefXQ12;
    s32 shearY;
    s32 coefYQ12;
    s64 sum;
    s64 diff;

    coefXQ12 = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X) << 12;
    coefYQ12 = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y) << 12;
    mtx_div_set_ratio(coefYQ12, coefXQ12);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M00) = (s32)M2C_FIELD(xform, s16 *, XFORM_SHEAR_Y_16);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M11) = (s32)M2C_FIELD(xform, s16 *, XFORM_SHEAR_Y_16);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M01) = (s32)((s32)(M2C_FIELD(xform, s16 *, XFORM_SHEAR_X_16) * mtx_div_get_scale()) >> 12);
    mtx_div_set_ratio(coefXQ12, coefYQ12);
    shearX16 = M2C_FIELD(xform, s16 *, XFORM_SHEAR_X_16);
    shearY = M2C_FIELD(xform, s32 *, XFORM_SHEAR_Y);
    shearY16 = M2C_FIELD(xform, s16 *, XFORM_SHEAR_Y_16);
    shearX = M2C_FIELD(xform, s32 *, XFORM_SHEAR_X);
    sum = (s64)shearX * shearY16 + (s64)shearY * shearX16;
    diff = (s64)shearX * shearX16 - (s64)shearY * shearY16;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TX) = (s32)(M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X) * (shearX16 - (s32)(sum >> 12)) * 16);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TY) =
        (s32)((0 - M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y)) * ((M2C_FIELD(xform, s16 *, XFORM_SHEAR_Y_16) + (s32)(diff >> 12)) - MTX_FIXED_SCALE) * 16);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M10) = (s32)((s32)((0 - M2C_FIELD(xform, s16 *, XFORM_SHEAR_X_16)) * mtx_div_get_scale()) >> 12);
}

/* g_matrix_cmd_builders[2]: fills a diagonal Q12 2x2 (the x/y scales, no cross
 * terms) and derives the x/y translation by rotating the s32 shear offset through
 * those scales plus a half-size bias. NOTE (same execution): no byte-identical
 * twin; gx_matrix_cmd_builder_mode0/1/4 share the packet layout but build
 * different 2x2 and translation values. */
void gx_matrix_cmd_builder_mode2(void *cmd, void *xform) {
    s32 shear_x;
    s32 scale_x;
    s32 shear_y;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M00) = M2C_FIELD(xform, s32 *, XFORM_SCALE_X);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M11) = M2C_FIELD(xform, s32 *, XFORM_SCALE_Y);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M01) = 0;
    shear_x = M2C_FIELD(xform, s32 *, XFORM_SHEAR_X);
    scale_x = M2C_FIELD(xform, s32 *, XFORM_SCALE_X);
    shear_y = M2C_FIELD(xform, s32 *, XFORM_SHEAR_Y);
    {
        s32 rot_x = (s32)(((s64)shear_x * scale_x) >> 12);
        s32 neg_rot_x = -rot_x;
        s32 neg_shear_y = -shear_y;
        s32 rot_y = (s32)(((s64)neg_shear_y * M2C_FIELD(xform, s32 *, XFORM_SCALE_Y)) >> 12);
        M2C_FIELD(cmd, s32 *, MATRIX_PKT_TX) = (s32)M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X) * neg_rot_x * 16;
        M2C_FIELD(cmd, s32 *, MATRIX_PKT_TY) = -(s32)M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y) * (M2C_FIELD(xform, s32 *, XFORM_SCALE_Y) + rot_y - MTX_FIXED_SCALE) * 16;
    }
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M10) = 0;
}

/* Matrix-cmd builder for the identity-scale shear mode: writes an identity Q12
 * 2x2 (m00=m11=1.0, m01=m10=0) and an x/y translation of -shearX*coefX*16 /
 * shearY*coefY*16 into the packet. NOTE (same execution): gx_alt_matrix_cmd_builder_identity_shear and
 * gx_raw_matrix_cmd_builder_identity_shear compute the identical packet from the same transform fields. */
void gx_matrix_cmd_builder_identity_shear(void *cmd, void *xform) {
    s32 shearX;
    s32 coefX;
    s32 shearY;
    s32 coefY;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M00) = MTX_FIXED_SCALE;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M11) = MTX_FIXED_SCALE;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M01) = 0;
    shearX = M2C_FIELD(xform, s32 *, XFORM_SHEAR_X);
    coefX = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X);
    shearY = M2C_FIELD(xform, s32 *, XFORM_SHEAR_Y);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TX) = (s32)(coefX * (0 - shearX) * 16);
    coefY = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y);
    shearY = 0 - shearY;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TY) = (s32)((0 - coefY) * shearY * 16);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M10) = 0;
}

/* g_matrix_cmd_builders[4]: fills the Q12 2x2 matrix and x/y translation of an
 * 18-word GX matrix packet. The 2x2/divider skeleton is the same as mode0, but
 * the translation uses only the coefficient/half-size terms (no s32 shear
 * offsets). NOTE (same execution): gx_matrix_cmd_builder_mode0 shares this exact
 * 2x2 and cross-term code; this variant drops mode0's scale_cross and rotated
 * shear-offset contributions to TX/TY. */
void gx_matrix_cmd_builder_mode4(void *cmd, void *xform) {
    s32 mtx_div_get_scale();
    M2C_UNK mtx_div_set_ratio(s32, s32);
    s32 coef_x_q12, coef_y_q12;
    s32 shear_y16, scale_x, shear_x16, scale_y;
    s32 m01, m11;

    coef_x_q12 = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X) << 12;
    coef_y_q12 = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y) << 12;
    mtx_div_set_ratio(coef_y_q12, coef_x_q12);
    shear_y16 = M2C_FIELD(xform, s16 *, XFORM_SHEAR_Y_16);
    scale_x = M2C_FIELD(xform, s32 *, XFORM_SCALE_X);
    shear_x16 = M2C_FIELD(xform, s16 *, XFORM_SHEAR_X_16);
    m01 = (s32)(((s64)scale_x * shear_x16) >> 12);
    scale_y = M2C_FIELD(xform, s32 *, XFORM_SCALE_Y);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M00) = (s32)(((s64)scale_x * shear_y16) >> 12);
    m11 = (s32)(((s64)scale_y * shear_y16) >> 12);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M11) = m11;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M01) = (s32)(((s32)(((s64)scale_y * shear_x16) >> 12) * mtx_div_get_scale()) >> 12);
    mtx_div_set_ratio(coef_x_q12, coef_y_q12);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TX) = (s32)(M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X) * m01 * 16);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TY) = (s32)((0 - M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y)) * (m11 - MTX_FIXED_SCALE) * 16);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M10) = ((0 - m01) * mtx_div_get_scale()) >> 12;
}

/* A g_matrix_cmd_builders entry: unit-scale matrix builder. The Q12 2x2 comes
 * straight from the shear u16s (scale is 1.0, so the diagonal is just the shear
 * Y value) with the hardware divider supplying the cross terms, and the x/y
 * translation is formed directly from the shear coefficients without rotating
 * in any s32 shear offset. NOTE (same execution): no byte-identical twin;
 * gx_matrix_cmd_builder_mode1 shares this divider/2x2 skeleton but rotates the
 * shear offset into the translation, and gx_matrix_cmd_builder_mode4 uses the
 * scaled fields in place of the unit-scale shear u16s. */
void gx_matrix_cmd_builder_unit_scale_coef_translation(void *cmd, void *xform) {
    s32 mtx_div_get_scale();
    M2C_UNK mtx_div_set_ratio(s32, s32);
    s32 coef_x_q12;
    s32 coef_y_q12;

    coef_x_q12 = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X) << 12;
    coef_y_q12 = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y) << 12;
    mtx_div_set_ratio(coef_y_q12, coef_x_q12);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M00) = (s32)M2C_FIELD(xform, s16 *, XFORM_SHEAR_Y_16);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M11) = (s32)M2C_FIELD(xform, s16 *, XFORM_SHEAR_Y_16);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M01) = (s32)((s32)(M2C_FIELD(xform, s16 *, XFORM_SHEAR_X_16) * mtx_div_get_scale()) >> 12);
    mtx_div_set_ratio(coef_x_q12, coef_y_q12);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TX) = (s32)(M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X) * M2C_FIELD(xform, s16 *, XFORM_SHEAR_X_16) * 16);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TY) = (s32)((0 - M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y)) * (M2C_FIELD(xform, s16 *, XFORM_SHEAR_Y_16) - MTX_FIXED_SCALE) * 16);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M10) = (s32)((s32)((0 - M2C_FIELD(xform, s16 *, XFORM_SHEAR_X_16)) * mtx_div_get_scale()) >> 12);
}

/* g_matrix_cmd_builders[6]: writes a diagonal Q12 2x2 from the transform's
 * x/y scales (cross terms zero) plus a y-only translation of
 * -coefY * (scaleY - 1.0) * 16 and a zero x translation.
 * NOTE (same execution): gx_raw_matrix_cmd_builder_diagonal_y_translation
 * writes the same diagonal packet from the same fields in the equivalent
 * (1.0 - scaleY) * 2 * 8 form, and func_02104c3c fills the same layout with
 * a different translation formula. */
void gx_matrix_cmd_builder_diagonal_y_translation(void *cmd, void *xform) {
    s32 coefY;

    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M00) = (s32)M2C_FIELD(xform, s32 *, XFORM_SCALE_X);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M11) = (s32)M2C_FIELD(xform, s32 *, XFORM_SCALE_Y);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M01) = 0;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TX) = 0;
    coefY = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TY) = (s32)((0 - coefY) * (M2C_FIELD(xform, s32 *, XFORM_SCALE_Y) - MTX_FIXED_SCALE) * 16);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M10) = 0;
}

/* Resets a GX transform packet to the identity: Q12 1.0 on the 2x2 diagonal
 * (m00/m11), zero cross terms m01/m10 and zero x/y translation tx/ty.
 * NOTE (same execution): gx_alt_matrix_cmd_builder_identity and
 * gx_raw_matrix_cmd_builder_identity write this same identity packet with
 * byte-identical code. */
void gx_matrix_set_identity(void *packet) {
    M2C_FIELD(packet, s32 *, MATRIX_PKT_M00) = MTX_FIXED_SCALE;
    M2C_FIELD(packet, s32 *, MATRIX_PKT_M01) = 0;
    M2C_FIELD(packet, s32 *, MATRIX_PKT_M10) = 0;
    M2C_FIELD(packet, s32 *, MATRIX_PKT_M11) = MTX_FIXED_SCALE;
    M2C_FIELD(packet, s32 *, MATRIX_PKT_TX) = 0;
    M2C_FIELD(packet, s32 *, MATRIX_PKT_TY) = 0;
}
