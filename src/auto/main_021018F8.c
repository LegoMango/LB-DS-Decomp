/* 9 functions from 0x021018F8 to 0x021025D4 (main), found by ds-decomp. */
#include "common.h"

/* Evaluates one joint of a keyed-animation binding into the result block: read the
 * binding's Q12 frame and source animation, clamp the frame into [0, keyframeCount-1]
 * in Q12 units, then sample that joint with Anim_EvalJoint.
 * NOTE (same execution): no byte-identical twin; the other binding apply callbacks
 * share the binding/frame layout but sample visibility, colour or transform data. */
void anim_binding_apply_joint(M2C_UNK result, void *binding, M2C_UNK jointIndex) {
    void Anim_EvalJoint(void *, M2C_UNK, s32, M2C_UNK);
    s32 frame;
    u16 frameCount;
    void *animation;

    animation = M2C_FIELD(binding, void **, ANIM_BIND_SOURCE_OFF);
    frame = M2C_FIELD(binding, s32 *, ANIM_BIND_FRAME_OFF);
    frameCount = M2C_FIELD(animation, u16 *, ANIM_FRAME_COUNT_OFF);
    if (frame >= (s32)(frameCount << ANIM_FRAME_SHIFT)) {
        frame = (frameCount << ANIM_FRAME_SHIFT) - 1;
    } else if (frame < 0) {
        frame = 0;
    }
    Anim_EvalJoint(animation, jointIndex, frame, result);
}

static inline u8 *func_021018f8_lookup(u8 *table, u8 idx) {
    u8 *entry;
    if (table != NULL && idx < table[1]) {
        u16 off = M2C_FIELD(table, u16 *, 6);
        u16 stride = M2C_FIELD(table + off, u16 *, 0);
        entry = table + off + 4 + stride * idx;
    } else {
        entry = NULL;
    }
    return entry;
}

/* Resolve the shared translation group chosen by an animation node's
 * ANIM_JOINT_T_GROUP2 flag. The group is found through the model context's
 * group table using the active group index; a raw group flags the translation
 * as ungrouped, otherwise its x/y/z words are copied into the joint result.
 * NOTE (same execution): func_021019cc and func_02101a5c walk this same group
 * table with the same index/stride calculation for the other channels. */
void Anim_ReadGroupTranslation(void *result) {
    extern u8 *gModelContext;
    u8 *ctx;
    u8 *cursor;
    u8 *groupTable;
    u8 groupIndex;
    u8 *group;
    u16 blockOffset;
    u16 recordStride;

    ctx = gModelContext;
    cursor = M2C_FIELD(ctx, u8 **, MODEL_CONTEXT_CURSOR);
    groupIndex = M2C_FIELD(cursor, u8 *, MODEL_CURSOR_GROUP_INDEX);
    groupTable = M2C_FIELD(ctx, u8 **, MODEL_ANIM_GROUP_TABLE);
    if (groupTable == NULL) {
        goto no_group;
    }
    if (groupTable == NULL) {
        goto zero_group;
    }
    if (groupIndex >= groupTable[ANIM_GROUP_COUNT]) {
        goto zero_group;
    }
    blockOffset = M2C_FIELD(groupTable, u16 *, ANIM_GROUP_BLOCK_OFF);
    recordStride = M2C_FIELD(groupTable + blockOffset, u16 *, ANIM_GROUP_RECORD_STRIDE);
    group = groupTable + blockOffset + ANIM_GROUP_RECORDS + recordStride * groupIndex;
    goto check_group;
zero_group:
    group = NULL;
check_group:
    if (group != NULL) {
        group = groupTable + M2C_FIELD(group, u32 *, 0);
        goto use_group;
    }
no_group:
    group = NULL;
use_group:
    if (M2C_FIELD(group, u16 *, ANIM_GROUP_FLAGS) & ANIM_GROUP_FLAG_T_RAW) {
        M2C_FIELD(result, u32 *, 0) |= ANIM_RESULT_TRANSLATION_RAW;
    } else {
        M2C_FIELD(result, u32 *, ANIM_RESULT_TRANSLATION_X) = M2C_FIELD(group, u32 *, ANIM_GROUP_TRANSLATION_X);
        M2C_FIELD(result, u32 *, ANIM_RESULT_TRANSLATION_Y) = M2C_FIELD(group, u32 *, ANIM_GROUP_TRANSLATION_Y);
        M2C_FIELD(result, u32 *, ANIM_RESULT_TRANSLATION_Z) = M2C_FIELD(group, u32 *, ANIM_GROUP_TRANSLATION_Z);
    }
}

/* Same execution as the original: instructions, control flow and data flow are
 * identical; only the register homes differ (target base=r12, child=r2, table=r4,
 * idx=lr; this build base=r2, child=r1, table=lr, idx=r12), an MWCC -O4,p
 * allocator choice that no source form on this compiler changes. */
void func_021019cc(void *arg0) {
    extern u8 *data_0215f210;
    u8 *base;
    u8 *child;
    u8 *table;
    u8 idx;
    u8 *entry;
    u16 off;
    u16 stride;
    u16 flags;

    base = data_0215f210;
    child = M2C_FIELD(base, u8 **, 0);
    idx = M2C_FIELD(child, u8 *, 1);
    table = M2C_FIELD(base, u8 **, 212);
    if (table == NULL) {
        goto null_entry;
    }
    if (table == NULL) {
        goto zero_entry;
    }
    if (idx >= table[1]) {
        goto zero_entry;
    }
    off = M2C_FIELD(table, u16 *, 6);
    stride = M2C_FIELD(table + off, u16 *, 0);
    entry = table + off + 4 + stride * idx;
    goto check_entry;
zero_entry:
    entry = NULL;
check_entry:
    if (entry != NULL) {
        entry = table + M2C_FIELD(entry, u32 *, 0);
        goto use_entry;
    }
null_entry:
    entry = NULL;
use_entry:
    flags = M2C_FIELD(entry, u16 *, 0);
    entry += 4;
    if ((flags & 1) == 0) {
        entry += 12;
    }
    if ((flags & 2) == 0) {
        if (flags & 8) {
            entry += 4;
        } else {
            entry += 16;
        }
    }
    ((void (*)(void *, void *)) M2C_FIELD(base, void **, 232))(arg0, entry);
}

// NOTE: execution-equivalent to the original. The remaining object diff is only
// MWCC's -O4,p scheduling of the flag reload / table-literal loads around the
// sign computation (target interleaves mov r3,#4096 / tst / rsbne between the
// two data_021357c0/c1 literal loads; this build groups them differently).
void func_02101a5c(u32 *p) {
    extern u8 *gModelContext;
    extern u8 data_021357c0[];
    extern u8 data_021357c1[];
    extern u8 data_021357c2[];
    extern u8 data_021357c3[];
    void func_021108d8(void *);
    u8 *base;
    u8 *child;
    u8 *table;
    u8 idx;
    u8 *entry;
    u16 off;
    u16 stride;
    u16 flags;
    s16 *values;
    s32 axis;
    u8 *entry2;
    s32 y;
    s32 x;
    s32 sign;
    u8 j;
    u8 k;

    base = gModelContext;
    child = M2C_FIELD(base, u8 **, 0);
    idx = M2C_FIELD(child, u8 *, 1);
    table = M2C_FIELD(base, u8 **, 212);
    if (table == NULL) {
        goto null_entry;
    }
    if (table == NULL) {
        goto zero_entry;
    }
    if (idx >= table[1]) {
        goto zero_entry;
    }
    off = M2C_FIELD(table, u16 *, 6);
    stride = M2C_FIELD(table + off, u16 *, 0);
    entry = table + off + 4 + stride * idx;
    goto check_entry;
zero_entry:
    entry = NULL;
check_entry:
    if (entry != NULL) {
        entry2 = table + M2C_FIELD(entry, u32 *, 0);
        goto use_entry;
    }
null_entry:
    entry2 = NULL;
use_entry:
    flags = M2C_FIELD(entry2, u16 *, 0);
    values = (s16 *)(entry2 + 4);
    if ((flags & 1) == 0) {
        values += 6;
    }
    if ((flags & 2) == 0) {
        if (flags & 8) {
            axis = (flags & 240) >> 4;
            x = values[0];
            y = values[1];
            func_021108d8(p + 10);
            flags = *(volatile u16 *)entry2;
            k = data_021357c1[axis * 4];
            j = data_021357c0[axis * 4];
            sign = (flags & 256) ? -4096 : 4096;
            *(u32 *)((u8 *)(p + axis) + 40) = sign;
            *(u32 *)((u8 *)(p + j) + 40) = x;
            *(u32 *)((u8 *)(p + k) + 40) = y;
            if (*(volatile u16 *)entry2 & 512) {
                y = -y;
            }
            *(u32 *)((u8 *)(p + data_021357c2[axis * 4]) + 40) = y;
            if (*(volatile u16 *)entry2 & 1024) {
                x = -x;
            }
            *(u32 *)((u8 *)(p + data_021357c3[axis * 4]) + 40) = x;
            return;
        }
        p[10] = ((s16 *)entry2)[1];
        p[11] = values[0];
        p[12] = values[1];
        p[13] = values[2];
        p[14] = values[3];
        p[15] = values[4];
        p[16] = values[5];
        p[17] = values[6];
        p[18] = values[7];
        return;
    }
    *p |= 2;
}

/* Evaluate one animation node for a joint at a 12.12 fixed-point frame and fill
 * `result` with the sampled translation/rotation; `scaleMat` receives the three
 * scale columns. The node header's AnimJointFlags say which channels are stored
 * and whether each is copied raw or sampled with fractional interpolation. An
 * ANIM_JOINT_END node just sets result code 7 and fires the global callback. */
void Anim_EvalJoint(void *animData, M2C_UNK nodeIndex, s32 frame, M2C_UNK resultArg) {
    void Anim_ReadScalar(s32 *, s32, void *, u8 *);
    void Anim_ReadScalarInterp(s32 *, s32, void *, void *);
    void Anim_ReadScaleAxis(u32 *, s32, volatile u32 *, u8 *);
    void Anim_ReadScaleAxisInterp(s32 *, s32, void *, void *);
    void Anim_ReadRotation(void *, s32, void *, void *);
    void Anim_ReadRotationInterp(void *, s32, void *, void *);
    int Anim_BuildRotationMatrix(void *, void *, void *, u32);
    extern u8 *gModelContext;
    u32 nodeFlags;
    s32 *nodeData;
    u32 interpolate;
    u32 *result;
    s32 curFrame;
    u8 *anim;
    s32 scaleX[2], scaleY[2], scaleZ[2], scaleMat[6];
    anim = animData;
    result = (u32 *)resultArg;
    curFrame = frame;
    nodeData = (s32 *)(anim + *(u16 *)((anim + (int)nodeIndex * 2) + 20));
    nodeFlags = *nodeData;
    if (nodeFlags & ANIM_JOINT_END) {
        result[0] = 7;
        goto call_cb;
    }
    nodeData++;
    interpolate = ((curFrame & ANIM_FRAME_FRACTION_MASK) && (*(u32 *)(anim + 8) & 1));
    result[0] = 0;
    if (!(nodeFlags & (ANIM_JOINT_T_GROUP | ANIM_JOINT_T_GROUP2))) {
        if (!(nodeFlags & ANIM_JOINT_T_X_RAW)) {
            if (interpolate)
                Anim_ReadScalarInterp((s32 *)(result + 19), curFrame, nodeData, anim);
            else
                Anim_ReadScalar((s32 *)(result + 19), curFrame, nodeData, anim);
            nodeData += 2;
        } else
            result[19] = *nodeData++;
        if (!(nodeFlags & ANIM_JOINT_T_Y_RAW)) {
            if (interpolate)
                Anim_ReadScalarInterp((s32 *)(result + 20), curFrame, nodeData, anim);
            else
                Anim_ReadScalar((s32 *)(result + 20), curFrame, nodeData, anim);
            nodeData += 2;
        } else
            result[20] = *nodeData++;
        if (!(nodeFlags & ANIM_JOINT_T_Z_RAW)) {
            if (interpolate)
                Anim_ReadScalarInterp((s32 *)(result + 21), curFrame, nodeData, anim);
            else
                Anim_ReadScalar((s32 *)(result + 21), curFrame, nodeData, anim);
            nodeData += 2;
        } else
            result[21] = *nodeData++;
    } else if (nodeFlags & ANIM_JOINT_T_GROUP)
        result[0] |= ANIM_RESULT_TRANSLATION_RAW;
    else
        Anim_ReadGroupTranslation(result);
    if (!(nodeFlags & (ANIM_JOINT_R_GROUP | ANIM_JOINT_R_GROUP2))) {
        if (!(nodeFlags & ANIM_JOINT_R_MATRIX)) {
            if (interpolate)
                Anim_ReadRotationInterp(result + 10, curFrame, nodeData, anim);
            else
                Anim_ReadRotation(result + 10, curFrame, nodeData, anim);
            nodeData += 2;
        } else {
            if (Anim_BuildRotationMatrix(result + 10, anim + *(u32 *)(anim + 12), anim + *(u32 *)(anim + 16), *nodeData)) {
                s32 *v = (s32 *)(result + 10);
                s32 x, y, z;
                x = (v[1] * v[5] - v[2] * v[4]) >> 12;
                y = (v[2] * v[3] - v[0] * v[5]) >> 12;
                z = (v[0] * v[4] - v[1] * v[3]) >> 12;
                v[6] = x;
                v[7] = y;
                v[8] = z;
            }
            nodeData++;
        }
    } else if (nodeFlags & ANIM_JOINT_R_GROUP)
        result[0] |= ANIM_RESULT_ROTATION_RAW;
    else
        func_02101a5c(result);
    if (!(nodeFlags & (ANIM_JOINT_S_GROUP | ANIM_JOINT_S_GROUP2))) {
        if (!(nodeFlags & ANIM_JOINT_S_X_RAW)) {
            if (interpolate)
                Anim_ReadScaleAxisInterp(scaleX, curFrame, nodeData, anim);
            else
                Anim_ReadScaleAxis((u32 *)scaleX, curFrame, (volatile u32 *)nodeData, anim);
            scaleMat[0] = scaleX[0];
            scaleMat[3] = scaleX[1];
        } else {
            scaleMat[0] = nodeData[0];
            scaleMat[3] = nodeData[1];
        }
        if (!(nodeFlags & ANIM_JOINT_S_Y_RAW)) {
            if (interpolate)
                Anim_ReadScaleAxisInterp(scaleY, curFrame, nodeData + 2, anim);
            else
                Anim_ReadScaleAxis((u32 *)scaleY, curFrame, (volatile u32 *)(nodeData + 2), anim);
            scaleMat[1] = scaleY[0];
            scaleMat[4] = scaleY[1];
        } else {
            scaleMat[1] = nodeData[2];
            scaleMat[4] = nodeData[3];
        }
        if (!(nodeFlags & ANIM_JOINT_S_Z_RAW)) {
            if (interpolate)
                Anim_ReadScaleAxisInterp(scaleZ, curFrame, nodeData + 4, anim);
            else
                Anim_ReadScaleAxis((u32 *)scaleZ, curFrame, (volatile u32 *)(nodeData + 4), anim);
            scaleMat[2] = scaleZ[0];
            scaleMat[5] = scaleZ[1];
        } else {
            scaleMat[2] = nodeData[4];
            scaleMat[5] = nodeData[5];
        }
    } else if (nodeFlags & ANIM_JOINT_S_GROUP)
        result[0] |= ANIM_RESULT_SCALE_RAW;
    else {
        func_021019cc(result);
        return;
    }
call_cb:
    (*(void (**)(void *, void *, void *, int))(gModelContext + 232))(result, scaleMat, *(void **)gModelContext, (result[0] & 1) ? 4 : 0);
    return;
}
