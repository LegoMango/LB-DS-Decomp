/* 5 functions from 0x020FF9AC to 0x021008FC (main), found by ds-decomp. */
#include "common.h"
extern u32 data_02150000[];
extern u32 data_0215000c;
extern u8 g_gfx_state[];
extern u8 g_gfx_mat43[];
extern u8 g_gfx_mat33[];
extern s32 gTransformSingleParam[];
extern s32 gTransformPairParam[];
extern s32 gTransformDirs[];
extern s32 gTransformTranslate[];
extern s32 gTransformLengths[];
extern u32 data_02160614[16];
extern u32 data_02160654[1584];

/* adds rec's 9 strided words into acc, scaled by mult (4:12 fixed point) */
static inline void acc_add9(s64 m, s32 *acc, s32 *rec) {
    s32 r0 = rec[0], r1 = rec[1], r2 = rec[2], r4 = rec[4], r5 = rec[5];
    s32 r6 = rec[6], r8 = rec[8], r9 = rec[9], r10 = rec[10];
    s32 a0 = acc[0], a1 = acc[1], a2 = acc[2], a3 = acc[3], a4 = acc[4];
    s32 a5 = acc[5], a6 = acc[6], a7 = acc[7], a8 = acc[8];
    a0 = a0 + (s32)((m * r0) >> 12);
    a1 = a1 + (s32)((m * r1) >> 12);
    a2 = a2 + (s32)((m * r2) >> 12);
    a3 = a3 + (s32)((m * r4) >> 12);
    a4 = a4 + (s32)((m * r5) >> 12);
    a5 = a5 + (s32)((m * r6) >> 12);
    a6 = a6 + (s32)((m * r8) >> 12);
    a7 = a7 + (s32)((m * r9) >> 12);
    a8 = a8 + (s32)((m * r10) >> 12);
    acc[0] = a0; acc[1] = a1; acc[2] = a2; acc[3] = a3; acc[4] = a4;
    acc[5] = a5; acc[6] = a6; acc[7] = a7; acc[8] = a8;
}
static inline void acc_add12(s32 m, s32 *acc, s32 *rec) {
    acc[0] = acc[0] + (s32)(((s64)m * rec[0]) >> 12);
    acc[1] = acc[1] + (s32)(((s64)m * rec[1]) >> 12);
    acc[2] = acc[2] + (s32)(((s64)m * rec[2]) >> 12);
    acc[3] = acc[3] + (s32)(((s64)m * rec[4]) >> 12);
    acc[4] = acc[4] + (s32)(((s64)m * rec[5]) >> 12);
    acc[5] = acc[5] + (s32)(((s64)m * rec[6]) >> 12);
    acc[6] = acc[6] + (s32)(((s64)m * rec[8]) >> 12);
    acc[7] = acc[7] + (s32)(((s64)m * rec[9]) >> 12);
    acc[8] = acc[8] + (s32)(((s64)m * rec[10]) >> 12);
    acc[9] = acc[9] + (s32)(((s64)m * rec[12]) >> 12);
    acc[10] = acc[10] + (s32)(((s64)m * rec[13]) >> 12);
    acc[11] = acc[11] + (s32)(((s64)m * rec[14]) >> 12);
}

/* Interprets one model-transform command: optionally emits parameter commands,
 * composes and loads a matrix with its translation/length/direction outputs,
 * then advances the object's command stream. The callback watcher here
 * (state 1 and 3, offsets 44/148) has the same execution as the watchers in
 * model_cmd_gfx_upload and GfxNode_BuildStep, and the two matrixFlags branches differ
 * only in which cached matrix is streamed to the GX FIFO. */
void model_cmd_build_transform(void *arg0, s32 arg1) {
    M2C_UNK gx_cmd_enqueue(s32, s32 *, s32);
    void gx_cmd_flush(void);
    s32 gx_matrix_read_44(void *);
    void *gfx_state_get_transform(void);
    void mtx_copy43_to44(void *, void *);
    void mtx_multiply_44(void *, void *, void *);
    s32 vec3_magnitude(void *);
    void vec3_normalize(void *, void *);
    void *gfx_state_get_inverse_transform(void);
    void *func_020fdf7c(void);
    void mi_cpu_send32(void *, u32, s32);

    s32 paramPre;
    s32 paramPost;
    s32 mtx[16];
    s32 viewMtx[16];
    s32 altMtx[16];

    register s32 advance = 2;
    register s32 *translateOut = gTransformTranslate;
    register s32 *lengthOut = gTransformLengths;
    register s32 *dirOut = gTransformDirs;
    register u8 watchState;
    register s32 stageFlags = arg1;
    register void *obj = arg0;
    s32 changedEarly;
    s32 changedLate;
    u32 matrixFlags;

    if (M2C_FIELD(obj, s32 *, MODEL_FLAGS_OFF) & MODEL_FLAG_SKIP_SETUP) {
        if (stageFlags == MODEL_STAGE_PRE || stageFlags == MODEL_STAGE_BOTH) {
            advance++;
        }
        if (stageFlags == MODEL_STAGE_POST || stageFlags == MODEL_STAGE_BOTH) {
            advance++;
        }
        M2C_FIELD(obj, s32 *, MODEL_STREAM_OFF) += advance;
        return;
    }

    if (stageFlags == MODEL_STAGE_PRE || stageFlags == MODEL_STAGE_BOTH) {
        advance++;
        if (!(M2C_FIELD(obj, s32 *, MODEL_FLAGS_OFF) & MODEL_FLAG_NO_SETUP)) {
            if (stageFlags == MODEL_STAGE_PRE) {
                paramPre = *(u8 *)(M2C_FIELD(obj, s32 *, MODEL_STREAM_OFF) + 2);
            } else {
                paramPre = *(u8 *)(M2C_FIELD(obj, s32 *, MODEL_STREAM_OFF) + 3);
            }
            gx_cmd_enqueue(20, &paramPre, 1);
        }
    }

    if (M2C_FIELD(obj, M2C_UNK(**)(void *), MODEL_CALLBACK_OFF) != NULL) {
        watchState = M2C_FIELD(obj, u8 *, MODEL_STATE_OFF);
    } else {
        watchState = 0;
    }
    if (watchState == 1) {
        M2C_FIELD(obj, s32 *, MODEL_FLAGS_OFF) &= ~MODEL_FLAG_CHANGED;
        M2C_FIELD(obj, M2C_UNK(**)(void *), MODEL_CALLBACK_OFF)(obj);
        if (M2C_FIELD(obj, M2C_UNK(**)(void *), MODEL_CALLBACK_OFF) != NULL) {
            watchState = M2C_FIELD(obj, u8 *, MODEL_STATE_OFF);
        } else {
            watchState = 0;
        }
        changedEarly = M2C_FIELD(obj, s32 *, MODEL_FLAGS_OFF) & MODEL_FLAG_CHANGED;
    } else {
        changedEarly = 0;
    }

    if (!(M2C_FIELD(obj, s32 *, MODEL_FLAGS_OFF) & MODEL_FLAG_NO_SETUP) && (changedEarly == 0)) {
        gx_cmd_flush();
        *(volatile s32 *)GX_FIFO_ADDR = 1380624;
        *(volatile s32 *)GX_FIFO_ADDR = 0;
        *(volatile s32 *)GX_FIFO_ADDR = 0;

        do {
        } while (gx_matrix_read_44(mtx) != 0);

        matrixFlags = *(u32 *)(g_gfx_state + TRANSFORM_FLAGS_OFF);
        if (matrixFlags & 1) {
            mtx_copy43_to44(gfx_state_get_transform(), viewMtx);
            mtx_multiply_44(mtx, viewMtx, mtx);
        } else if (matrixFlags & 2) {
            mtx_copy43_to44(g_gfx_mat43, altMtx);
            mtx_multiply_44(mtx, altMtx, mtx);
        }

        translateOut[0] = mtx[12];
        translateOut[1] = mtx[13];
        translateOut[2] = mtx[14];
        lengthOut[0] = vec3_magnitude(&mtx[0]);
        lengthOut[1] = vec3_magnitude(&mtx[4]);
        lengthOut[2] = vec3_magnitude(&mtx[8]);

        if (mtx[5] != 0 || mtx[6] != 0) {
            vec3_normalize(&mtx[4], &dirOut[3]);
            dirOut[7] = -dirOut[5];
            dirOut[8] = dirOut[4];
        } else {
            vec3_normalize(&mtx[8], &dirOut[6]);
            dirOut[5] = -dirOut[7];
            dirOut[4] = dirOut[8];
        }

        matrixFlags = *(u32 *)(g_gfx_state + TRANSFORM_FLAGS_OFF);
        if (matrixFlags & 1) {
            *(volatile s32 *)GX_FIFO_ADDR = 1511442;
            mi_cpu_send32(gTransformPairParam, GX_FIFO_ADDR, 8);
            mi_cpu_send32(gfx_state_get_inverse_transform(), GX_FIFO_ADDR, 48);
            *(volatile s32 *)GX_FIFO_ADDR = 6937;
            mi_cpu_send32(gTransformDirs, GX_FIFO_ADDR, 60);
        } else if (matrixFlags & 2) {
            *(volatile s32 *)GX_FIFO_ADDR = 1511442;
            mi_cpu_send32(gTransformPairParam, GX_FIFO_ADDR, 8);
            mi_cpu_send32(func_020fdf7c(), GX_FIFO_ADDR, 48);
            *(volatile s32 *)GX_FIFO_ADDR = 6937;
            mi_cpu_send32(gTransformDirs, GX_FIFO_ADDR, 60);
        } else {
            mi_cpu_send32(gTransformSingleParam, GX_FIFO_ADDR, 72);
        }
    }

    if (watchState == 3) {
        M2C_FIELD(obj, s32 *, MODEL_FLAGS_OFF) &= ~MODEL_FLAG_CHANGED;
        M2C_FIELD(obj, M2C_UNK(**)(void *), MODEL_CALLBACK_OFF)(obj);
        changedLate = M2C_FIELD(obj, s32 *, MODEL_FLAGS_OFF) & MODEL_FLAG_CHANGED;
    } else {
        changedLate = 0;
    }

    if (stageFlags == MODEL_STAGE_POST || stageFlags == MODEL_STAGE_BOTH) {
        advance++;
        if (changedLate == 0 && !(M2C_FIELD(obj, s32 *, MODEL_FLAGS_OFF) & MODEL_FLAG_NO_SETUP)) {
            paramPost = *(u8 *)(M2C_FIELD(obj, s32 *, MODEL_STREAM_OFF) + 2);
            gx_cmd_enqueue(19, &paramPost, 1);
        }
    }

    M2C_FIELD(obj, s32 *, MODEL_STREAM_OFF) += advance;
}

