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
    acc[0] = acc[0] + (s32)((m * rec[0]) >> 12);
    acc[1] = acc[1] + (s32)((m * rec[1]) >> 12);
    acc[2] = acc[2] + (s32)((m * rec[2]) >> 12);
    acc[3] = acc[3] + (s32)((m * rec[4]) >> 12);
    acc[4] = acc[4] + (s32)((m * rec[5]) >> 12);
    acc[5] = acc[5] + (s32)((m * rec[6]) >> 12);
    acc[6] = acc[6] + (s32)((m * rec[8]) >> 12);
    acc[7] = acc[7] + (s32)((m * rec[9]) >> 12);
    acc[8] = acc[8] + (s32)((m * rec[10]) >> 12);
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

/* Build one step of a render node's GX display list: finish a pending matrix
 * update, then run the callback-selected modes, appending scale, material,
 * matrix and resource commands to the queue. The callback gating and the mode-2
 * resource lookup follow the same execution as GfxNode_BuildStepAlt (the sibling step);
 * these two differ only in the GX command ids and payloads they enqueue. In the
 * packed halfword block MWCC's register order differs from the target, but the
 * computed value is identical, so this C has the same execution as the target. */
void GfxNode_BuildStep(void *self) {
    M2C_UNK gx_cmd_enqueue(s32, s32 *, s32);
    M2C_UNK gx_projection_matrix_readout(s32, void *);
    register s32 x asm("r4");
    register s32 y asm("r5");
    u32 *block;
    u32 item;
    s32 work;
    u8 mode;
    u8 buffer[36];
    s32 values[3];
    s32 startValue, packedXY, preMatrixValue, postMatrixValue, endValue;

    if ((M2C_FIELD(self, u32 *, GFX_NODE_FLAGS_OFF) & GFX_NODE_SUPPRESS_DRAW) || !(M2C_FIELD(self, u32 *, GFX_NODE_FLAGS_OFF) & GFX_NODE_ENABLED))
        goto done;

    block = M2C_FIELD(self, u32 **, GFX_NODE_GEOM_OFF);
    if ((block[GFX_GEOM_CTRL_WORD] & GFX_MATRIX_CTRL_MASK) != GFX_MATRIX_CTRL_VALUE) {
        block[GFX_GEOM_CTRL_WORD] &= 0x3fffffff;
        block = M2C_FIELD(self, u32 **, GFX_NODE_GEOM_OFF);
        block[GFX_GEOM_CTRL_WORD] |= GFX_MATRIX_CTRL_VALUE;
        data_02150000[3] = M2C_FIELD(self, volatile u32 **, GFX_NODE_GEOM_OFF)[GFX_GEOM_CTRL_WORD];
        gx_cmd_enqueue(data_02150000[2], (s32 *)&data_0215000c, 1);
    }

    startValue = 3;
    gx_cmd_enqueue(16, &startValue, 1);

    if (M2C_FIELD(self, M2C_UNK(**)(void *), GFX_NODE_CALLBACK_OFF) != NULL)
        mode = M2C_FIELD(self, u8 *, GFX_NODE_MODE_OFF);
    else
        mode = 0;

    if (mode == 1) {
        M2C_FIELD(self, u32 *, GFX_NODE_FLAGS_OFF) &= ~GFX_NODE_CALLBACK_DONE;
        M2C_FIELD(self, M2C_UNK(**)(void *), GFX_NODE_CALLBACK_OFF)(self);
        if (M2C_FIELD(self, M2C_UNK(**)(void *), GFX_NODE_CALLBACK_OFF) != NULL)
            mode = M2C_FIELD(self, u8 *, GFX_NODE_MODE_OFF);
        else
            mode = 0;
        work = M2C_FIELD(self, u32 *, GFX_NODE_FLAGS_OFF) & GFX_NODE_CALLBACK_DONE;
    } else
        work = 0;

    if (!work) {
        s32 yScaled;
        s32 xScaled;
        block = M2C_FIELD(self, u32 **, GFX_NODE_GEOM_OFF);
        x = (s32)M2C_FIELD(block, u16 *, GFX_GEOM_X_OFF);
        y = (s32)M2C_FIELD(block, u16 *, GFX_GEOM_Y_OFF);
        values[0] = (s32)x << 15;
        values[1] = -(s32)y << 15;
        values[2] = 0x10000;
        gx_cmd_enqueue(27, values, 3);
        yScaled = (s32)(u16)(s16)(y << 3);
        xScaled = (s32)(u16)(s16)(x << 3);
        packedXY = xScaled | ((u32)yScaled << 16);
        gx_cmd_enqueue(34, &packedXY, 1);
    }

    if (mode == 2) {
        M2C_FIELD(self, u32 *, GFX_NODE_FLAGS_OFF) &= ~GFX_NODE_CALLBACK_DONE;
        M2C_FIELD(self, M2C_UNK(**)(void *), GFX_NODE_CALLBACK_OFF)(self);
        if (M2C_FIELD(self, M2C_UNK(**)(void *), GFX_NODE_CALLBACK_OFF) != NULL)
            mode = M2C_FIELD(self, u8 *, GFX_NODE_MODE_OFF);
        else
            mode = 0;
        work = M2C_FIELD(self, u32 *, GFX_NODE_FLAGS_OFF) & GFX_NODE_CALLBACK_DONE;
    } else
        work = 0;

    if (!work) {
        u8 index = (*(u8 **)self)[1];
        block = M2C_FIELD(self, u32 **, GFX_NODE_RES_OFF);
        if (block != NULL) {
            u8 *base = (u8 *)block + 4;
            if (base != NULL && index < M2C_FIELD(block, u8 *, GFX_RES_COUNT_OFF)) {
                u16 off = M2C_FIELD(block, u16 *, GFX_RES_INDEX_OFF);
                u16 count = *(u16 *)(base + off);
                work = (s32)(base + off + 4 + count * index);
            } else
                work = 0;
            if (work) {
                item = (u32)((u8 *)block + *(s32 *)work);
                goto found;
            }
        }
        item = 0;
    found:;
        {
            u16 itemFlags = M2C_FIELD(item, u16 *, GFX_ITEM_FLAGS_OFF);
            if (itemFlags & 8192) {
                work = (s32)item + GFX_ITEM_MATRIX_OFF;
                if (!(itemFlags & 2))
                    work += 8;
                if (!(itemFlags & 4))
                    work += 4;
                if (!(itemFlags & 8))
                    work += 8;
                gx_cmd_enqueue(24, (s32 *)work, 16);
            }
        }
    }

    if (mode == 3) {
        M2C_FIELD(self, u32 *, GFX_NODE_FLAGS_OFF) &= ~GFX_NODE_CALLBACK_DONE;
        M2C_FIELD(self, M2C_UNK(**)(void *), GFX_NODE_CALLBACK_OFF)(self);
        work = M2C_FIELD(self, u32 *, GFX_NODE_FLAGS_OFF) & GFX_NODE_CALLBACK_DONE;
    } else
        work = 0;

    if (!work) {
        preMatrixValue = 2;
        gx_cmd_enqueue(16, &preMatrixValue, 1);
        gx_projection_matrix_readout(0, buffer);
        postMatrixValue = 3;
        gx_cmd_enqueue(16, &postMatrixValue, 1);
        item = *(u32 *)(g_gfx_state + 252);
        if (item & 1) {
            gx_cmd_enqueue(26, (s32 *)g_gfx_mat43, 9);
            gx_cmd_enqueue(26, (s32 *)g_gfx_mat33, 9);
            gx_cmd_enqueue(26, (s32 *)buffer, 9);
        } else if (item & 2) {
            gx_cmd_enqueue(26, (s32 *)g_gfx_mat43, 9);
            gx_cmd_enqueue(26, (s32 *)buffer, 9);
        } else
            gx_cmd_enqueue(26, (s32 *)buffer, 9);
    }

    endValue = 2;
    gx_cmd_enqueue(16, &endValue, 1);

done:
    M2C_FIELD(self, u32 *, GFX_NODE_STEP_OFF) += 3;
}
