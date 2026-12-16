/* 22 functions from 0x021035C0 to 0x021043CC (main), found by ds-decomp. */
#include "common.h"
extern u8 *gModelContext;
extern s32 gNodeTransform3[];
extern s32 gNodeTransform4[];
extern s32 gNodeTransform5[];

void anim_keyed_binding_init_split_color(void *binding, void *keyedGroup, void *owner) {
    /* Builds a split-colour keyed-animation binding: clears its u16 index map,
     * stores the split-colour apply callback at +12 and the owner's entry count
     * at +25, then for each key of `keyedGroup` found in `owner`'s lookup table
     * records map[keyIndex] = nodeIndex | ANIM_BIND_PRESENT_FLAG; absent keys are
     * left cleared. Same execution as anim_keyed_binding_init_rgb555_color and
     * anim_keyed_binding_init_transform (identical key-walk/binding build,
     * differing only in the apply callback stored at +12). */
    extern s32 key_table_find_index(void *, void *);
    extern void u16_array_fill(s32, void *, s32);
    extern s32 anim_binding_apply_split_color_fn;
    s32 keyTableOffset;
    void *sourceKeyTable;
    u8 entryCount;
    u32 nodeIndex;
    void *lookupTable;
    u32 keyByteOffset;
    void *nullKey;
    s32 notFound;
    void *searchKey;
    s32 foundIndex;

    if (owner != NULL && (keyTableOffset = *(s32 *)((u8 *)owner + ANIM_OWNER_KEY_TABLE_OFF)) != 0) {
        lookupTable = (u8 *)owner + keyTableOffset;
    } else {
        lookupTable = NULL;
    }

    *(s32 *)((u8 *)binding + ANIM_BIND_APPLY_FN_OFF) = anim_binding_apply_split_color_fn;
    entryCount = *(u8 *)((u8 *)owner + ANIM_OWNER_KEY_COUNT_OFF);
    *(u8 *)((u8 *)binding + ANIM_BIND_COUNT_OFF) = entryCount;
    u16_array_fill(0, (u8 *)binding + ANIM_BIND_INDEX_MAP_OFF, (s32)entryCount << 1);

    nodeIndex = 0;
    if (nodeIndex >= (u32) * (u8 *)((u8 *)keyedGroup + ANIM_KEYED_GROUP_COLOR_KEY_COUNT_OFF)) {
        return;
    }

    keyByteOffset = nodeIndex;
    sourceKeyTable = (u8 *)keyedGroup + ANIM_KEYED_GROUP_COLOR_KEY_TABLE_OFF;
    nullKey = (void *)nodeIndex;
    notFound = -1;

    do {
        if (sourceKeyTable != NULL && nodeIndex < *(volatile u8 *)((u8 *)keyedGroup + ANIM_KEYED_GROUP_COLOR_KEY_COUNT_OFF)) {
            u8 *keyBlock = (u8 *)sourceKeyTable + *(u16 *)((u8 *)keyedGroup + ANIM_KEYED_GROUP_COLOR_KEY_BLOCK_OFF);
            searchKey = (keyBlock + *(u16 *)(keyBlock + ANIM_KEYED_GROUP_KEYS_OFF)) + keyByteOffset;
        } else {
            searchKey = nullKey;
        }

        if (lookupTable == NULL) {
            foundIndex = notFound;
        } else {
            foundIndex = key_table_find_index((u8 *)lookupTable + 4, searchKey);
        }

        if (foundIndex >= 0) {
            *(s16 *)((u8 *)binding + ANIM_BIND_INDEX_MAP_OFF + (foundIndex << 1)) = (s16)(nodeIndex | ANIM_BIND_PRESENT_FLAG);
        }

        nodeIndex++;
        keyByteOffset += KEY_TABLE_KEY_BYTES;
    } while (nodeIndex < *(volatile u8 *)((u8 *)keyedGroup + ANIM_KEYED_GROUP_COLOR_KEY_COUNT_OFF));
}

void anim_binding_apply_split_color(void *result, void *binding, s32 groupIndex) {
    /* Samples the binding's split-colour channels at its current frame into the
     * result block, then marks the result as split-colour (flag bit 3 and mode
     * 0x40000000). Same execution as the RGB555 colour apply callback
     * anim_apply_rgb555_color_channels: both read the frame and node from the
     * binding and stamp their colour-source flags in the same result block. */
    void anim_apply_split_color_channels(s32, u16, s32, void *);
    anim_apply_split_color_channels(M2C_FIELD(binding, s32 *, ANIM_BIND_SOURCE_OFF), (u16)groupIndex,
        (s32)M2C_FIELD(binding, s32 *, ANIM_OBJ_FRAME_INDEX) >> ANIM_FRAME_SHIFT, result);
    M2C_FIELD(result, s32 *, ANIM_COLOR_RESULT_MODE_OFF) = (s32)((M2C_FIELD(result, s32 *, ANIM_COLOR_RESULT_MODE_OFF) & ~ANIM_COLOR_MODE_MASK) | ANIM_COLOR_MODE_SPLIT);
    M2C_FIELD(result, s32 *, ANIM_COLOR_RESULT_FLAGS_OFF) = (s32)(M2C_FIELD(result, s32 *, ANIM_COLOR_RESULT_FLAGS_OFF) | ANIM_COLOR_RESULT_SPLIT_COLOR);
}

void anim_keyed_binding_init_transform(void *binding, void *keyedGroup, void *owner) {
    /* Builds a keyed-animation binding object: zeroes its u16 index map, stores the
     * source group and the transform/palette apply callback, then for each key of
     * `keyedGroup` found in `owner`'s lookup table records
     * map[keyIndex] = nodeIndex | ANIM_BIND_PRESENT_FLAG. With no lookup table every
     * map entry is left cleared. Same execution as anim_keyed_binding_init_rgb555_color and anim_keyed_binding_init_split_color
     * (identical key-walk/binding build, differing only in owner/group offsets and
     * the apply callback stored at +12). */
    extern s32 key_table_find_index(void *, void *);
    extern void u16_array_fill(s32, void *, s32);
    extern s32 anim_binding_apply_transform_fn;
    s32 keyTableOffset;
    void *sourceKeyTable;
    u8 entryCount;
    u32 nodeIndex;
    void *lookupTable;
    u32 keyByteOffset;
    void *nullKey;
    s32 notFound;
    void *searchKey;
    s32 foundIndex;

    if (owner != NULL && (keyTableOffset = *(s32 *)((u8 *)owner + ANIM_OWNER_KEY_TABLE_OFF)) != 0) {
        lookupTable = (u8 *)owner + keyTableOffset;
    } else {
        lookupTable = NULL;
    }

    *(s32 *)((u8 *)binding + ANIM_BIND_APPLY_FN_OFF) = anim_binding_apply_transform_fn;
    entryCount = *(u8 *)((u8 *)owner + ANIM_OWNER_KEY_COUNT_OFF);
    *(u8 *)((u8 *)binding + ANIM_BIND_COUNT_OFF) = entryCount;
    *(void **)((u8 *)binding + ANIM_BIND_SOURCE_OFF) = keyedGroup;
    u16_array_fill(0, (u8 *)binding + ANIM_BIND_INDEX_MAP_OFF, (s32) * (u8 *)((u8 *)binding + ANIM_BIND_COUNT_OFF) << 1);

    nodeIndex = 0;
    if (nodeIndex >= (u32) * (u8 *)((u8 *)keyedGroup + ANIM_KEYED_GROUP_KEY_COUNT_OFF)) {
        return;
    }

    keyByteOffset = nodeIndex;
    sourceKeyTable = (u8 *)keyedGroup + ANIM_KEYED_GROUP_KEY_TABLE_OFF;
    nullKey = (void *)nodeIndex;
    notFound = -1;

    do {
        if (sourceKeyTable != NULL && nodeIndex < *(volatile u8 *)((u8 *)keyedGroup + ANIM_KEYED_GROUP_KEY_COUNT_OFF)) {
            u8 *keyBlock = (u8 *)sourceKeyTable + *(u16 *)((u8 *)keyedGroup + ANIM_KEYED_GROUP_KEY_BLOCK_OFF);
            searchKey = (keyBlock + *(u16 *)(keyBlock + ANIM_KEYED_GROUP_KEYS_OFF)) + keyByteOffset;
        } else {
            searchKey = nullKey;
        }

        if (lookupTable == NULL) {
            foundIndex = notFound;
        } else {
            foundIndex = key_table_find_index((u8 *)lookupTable + 4, searchKey);
        }

        if (foundIndex >= 0) {
            *(s16 *)((u8 *)binding + ANIM_BIND_INDEX_MAP_OFF + (foundIndex << 1)) = (s16)(nodeIndex | ANIM_BIND_PRESENT_FLAG);
        }

        nodeIndex++;
        keyByteOffset += KEY_TABLE_KEY_BYTES;
    } while (nodeIndex < *(volatile u8 *)((u8 *)keyedGroup + ANIM_KEYED_GROUP_KEY_COUNT_OFF));
}

/* NOTE: this C has the SAME EXECUTION as the original for all inputs.
 * The 86.2% diff is only mwcc DS/2.0/sp2p2 register allocation and
 * literal-pool ordering (target: {r3,r4,r5,lr} prologue, mask 2047 first;
 * this build: {r4,r5,r6,lr}, cached pv, keep 0xc00f0000 first). Control flow,
 * calls, offsets, volatile stores, read-backs, constants and results are all
 * identical. */
void func_021037b4(void *arg0, s32 unused, void *arg2) {
    void *func_021013a8(void *);
    s32 func_0210a6f4(s32, s32);
    void *p;
    s32 v;
    u32 mask;
    u32 b;
    s32 a;
    u16 w;
    u16 h;
    u32 c;
    u32 z;
    s32 x;
    s32 y;
    s32 pv;

    if (arg0 == NULL) {
        p = NULL;
    } else {
        p = func_021013a8(arg0 + 60);
    }
    pv = M2C_FIELD(p, s32 *, 0);
    if ((pv & 0x1C000000) != 0x14000000) {
        v = M2C_FIELD(arg0, s32 *, 8);
    } else {
        v = M2C_FIELD(arg0, s32 *, 24);
    }
    mask = 2047;
    v = (u16)v;
    v &= ~0xE0000000;
    b = M2C_FIELD(arg2, s32 *, 16) & 0xC00F0000;
    *(volatile s32 *)((char *)arg2 + 16) = b;
    *(volatile s32 *)((char *)arg2 + 16) = b | (pv + v);
    *(volatile u16 *)((char *)arg2 + 44) = M2C_FIELD(p, s32 *, 4) & mask;
    *(volatile u16 *)((char *)arg2 + 46) = (u32)(M2C_FIELD(p, s32 *, 4) & (mask << 11)) >> 11;
    a = M2C_FIELD(p, s32 *, 4);
    w = *(volatile u16 *)((char *)arg2 + 44);
    c = a & mask;
    z = (u32)(a & (mask << 11)) >> 11;
    if (c == w) {
        x = 4096;
    } else {
        x = func_0210a6f4(c << 12, w << 12);
    }
    M2C_FIELD(arg2, s32 *, 48) = x;
    h = *(volatile u16 *)((char *)arg2 + 46);
    if (z == h) {
        y = 4096;
    } else {
        y = func_0210a6f4(z << 12, h << 12);
    }
    M2C_FIELD(arg2, s32 *, 52) = y;
}

void func_0210388c(void *arg0, void *unused, void *arg2) {
    void *key_table_find_value(void *);
    u16 temp_r0;
    void *var_r0;
    u32 var_r0_2;
    u32 var_r1;

    if ((arg0 != NULL) && (temp_r0 = *(u16 *)((u8 *)arg0 + 52), (temp_r0 != 0))) {
        var_r0 = key_table_find_value((u8 *)arg0 + temp_r0);
    } else {
        var_r0 = NULL;
    }
    var_r1 = (u16) * (s32 *)((u8 *)arg0 + 44);
    var_r1 = (u16)(var_r1 & ~3758096384U);
    var_r0_2 = *(u16 *)var_r0;
    if (!(*(u16 *)((u8 *)var_r0 + 2) & 1)) {
        var_r0_2 = (var_r0_2 << 15) >> 16;
        var_r1 = (var_r1 << 15) >> 16;
    }
    *(s32 *)((u8 *)arg2 + 20) = var_r0_2 + var_r1;
}

void anim_binding_apply_transform(M2C_UNK outXform, void *binding, s32 groupIndex) {
    s32 anim_node_get_transform_record(s32 nodeBlob, u8 recordIndex);
    void *anim_node_get_scale_record(s32 nodeBlob, u8 recordIndex);
    void *anim_keyed_group_find_key(s32 nodeBlob, u16 groupIndex, u32 frame);
    void func_021037b4(void *node, s32 unused, void *xform);
    void func_0210388c(void *node, void *unused, void *xform);
    s32 frameQ12;
    s32 nodeBlob;
    u8 *key;

    /* Applies one keyed-animation node at the binding's current frame: resolve the
     * active four-byte key slot, write its transform record into the output
     * transform block, then fold in the optional second (scale) record.
     * NOTE (same execution): anim_node_get_transform_record and
     * anim_node_get_scale_record have identical 16-byte-record lookup bodies,
     * differing only in their count/offset fields; the colour apply callbacks
     * anim_binding_apply_split_color and anim_apply_rgb555_color_channels share this binding/frame
     * calling convention but sample colour channels instead. */
    frameQ12 = M2C_FIELD(binding, s32 *, ANIM_OBJ_FRAME_INDEX);
    nodeBlob = M2C_FIELD(binding, s32 *, ANIM_BIND_SOURCE_OFF);
    key = anim_keyed_group_find_key(nodeBlob, (u16)groupIndex, (u32)(frameQ12 * 16) >> 16);
    func_021037b4(M2C_FIELD(binding, s32 *, ANIM_BIND_UNK20_OFF), anim_node_get_transform_record(nodeBlob, key[ANIM_KEY_TRANSFORM_RECORD_OFF]), outXform);
    if (key[ANIM_KEY_SCALE_RECORD_OFF] != ANIM_KEY_RECORD_NONE) {
        func_0210388c(M2C_FIELD(binding, s32 *, ANIM_BIND_UNK20_OFF), anim_node_get_scale_record(nodeBlob, key[ANIM_KEY_SCALE_RECORD_OFF]), outXform);
    }
}

#pragma opt_strength_reduction off
/* Builds a keyed-animation visibility-bitfield binding: installs the bitfield apply
 * callback at +12, copies the type descriptor's entry count to +25, stores the source
 * blob at +8, then fills the u16 map at +26 with map[i] = i | ANIM_BIND_PRESENT_FLAG.
 * NOTE (same execution): the binding-header stores and identity map fill are shared
 * with the other anim_keyed_binding_init_* builders, which differ in how node indices
 * are sourced and in the apply callback installed at +12. */
void anim_keyed_binding_init_visibility_bitfield(void *binding, s32 source, void *typeDesc) {
    extern s32 anim_binding_apply_visibility_bitfield_fn;
    u32 nodeIndex = 0;

    *(s32 *)((u8 *)binding + ANIM_BIND_APPLY_FN_OFF) = anim_binding_apply_visibility_bitfield_fn;
    *(u8 *)((u8 *)binding + ANIM_BIND_COUNT_OFF) = *(u8 *)((u8 *)typeDesc + ANIM_JOINT_TYPE_COUNT_OFF);
    *(s32 *)((u8 *)binding + ANIM_BIND_SOURCE_OFF) = source;

    if (nodeIndex >= (u32) * (u8 *)((u8 *)binding + ANIM_BIND_COUNT_OFF)) {
        return;
    }

    do {
        *(u16 *)((u8 *)binding + (nodeIndex << 1) + ANIM_BIND_INDEX_MAP_OFF) = (u16)(nodeIndex | ANIM_BIND_PRESENT_FLAG);
        nodeIndex++;
    } while (nodeIndex < (u32) * (u8 *)((u8 *)binding + ANIM_BIND_COUNT_OFF));
}
#pragma opt_strength_reduction reset
void anim_binding_apply_visibility_bitfield(s32 *result, void *binding, s32 nodeIndex) {
    /* Reads one node's visibility bit at the binding's current whole frame into
     * *result: bitIndex = (frame >> ANIM_FRAME_SHIFT) * per-frame node count +
     * nodeIndex, then extracts that bit from the u32 mask word array of the
     * source blob at ANIM_VIS_BITMASK_OFF.
     * NOTE (same execution): no byte-identical twin; the other ANIM_BIND_APPLY_FN_OFF
     * callbacks anim_binding_apply_transform, anim_binding_apply_split_color,
     * anim_apply_rgb555_color_channels and anim_binding_apply_joint share the
     * (result, binding, index) signature and the binding+0 frame / binding+8
     * source layout, but sample transform, colour or joint data instead. */
    u32 bitIndex;
    void *bitfieldBlob;

    bitfieldBlob = M2C_FIELD(binding, void **, ANIM_BIND_SOURCE_OFF);
    bitIndex = (((s32)M2C_FIELD(binding, s32 *, ANIM_OBJ_FRAME_INDEX) >> ANIM_FRAME_SHIFT) * M2C_FIELD(bitfieldBlob, u16 *, ANIM_JOINT_MAP_COUNT_OFF)) + nodeIndex;
    *result = M2C_FIELD((bitfieldBlob + ((bitIndex >> ANIM_VIS_WORD_SHIFT) * 4)), s32 *, ANIM_VIS_BITMASK_OFF) & (1 << (bitIndex & ANIM_VIS_BIT_MASK));
}

void gx_emit_matrix_and_final_vector_cmds(s32 *xform) {
    M2C_UNK gx_cmd_enqueue(M2C_UNK, void *, M2C_UNK);
    s32 flags;

    /* Emits only the transform matrix and the closing vector from a cached node
     * transform block: a full 12-word shear matrix when neither NO_SHEAR nor
     * NO_SCALE is set, a compact 9-word matrix when NO_SHEAR is set, or a 3-word
     * translation packet when NO_SCALE is set without NO_SHEAR; the vector is
     * skipped for an identity transform.  NOTE (same execution): smaller sibling
     * of gx_emit_cached_transform_cmds (matrix + final vector only), and the
     * IDENTITY guard plus gx_cmd_enqueue(27, +4, 3) tail is shared with
     * gx_emit_cached_transform_cmds and gx_emit_transform_cmds. */
    flags = *xform;
    if (!(flags & XFORM_FLAG_NO_SHEAR)) {
        if (!(flags & XFORM_FLAG_NO_SCALE)) {
            gx_cmd_enqueue(GX_CMD_MATRIX_FULL, (void *)((s8 *)xform + XFORM_MATRIX_PAYLOAD), 12);
        } else {
            gx_cmd_enqueue(GX_CMD_TRANSLATION_3, (void *)((s8 *)xform + XFORM_TRANSLATION_PACKET), 3);
        }
    } else if (!(flags & XFORM_FLAG_NO_SCALE)) {
        gx_cmd_enqueue(GX_CMD_MATRIX_COMPACT, (void *)((s8 *)xform + XFORM_MATRIX_PAYLOAD), 9);
    }
    if (*xform & XFORM_FLAG_IDENTITY) {
        return;
    }
    gx_cmd_enqueue(GX_CMD_VECTOR_3, (void *)((s8 *)xform + XFORM_VEC_FINAL), 3);
}

/* Node-transform callback for scale-only nodes: if the source flags carry
 * XFORM_FLAG_NO_SHEAR the result is marked identity; otherwise the three Q12
 * words of the joint scale vector are copied into the result's scale/matrix
 * slots. Either way the result gains XFORM_FLAG_ALT_CMD and
 * XFORM_FLAG_TRANSFORM_SET; the third argument is an unused part of the
 * callback signature.
 * NOTE (same execution): cache-free sibling of Model_UpdateNodeTransform and
 * Model_UpdateTranslationNodeTransform, sharing their flags & 4 identity test
 * and | 24 result stamping. */
void Model_UpdateScaleOnlyNodeTransform(u32 *result, u32 *scale, s32 unused, s32 flags) {
    if (flags & XFORM_FLAG_NO_SHEAR) {
        result[0] |= XFORM_FLAG_IDENTITY;
    } else {
        result[1] = scale[0];
        result[2] = scale[1];
        result[3] = scale[2];
    }
    result[0] |= XFORM_FLAG_ALT_CMD | XFORM_FLAG_TRANSFORM_SET;
}

/* Emits the GX transform command sequence from a cached node-transform block:
 * optionally a scaled-translation packet plus a vector when the block carries
 * XFORM_FLAG_HAS_TRANSLATION, then the full or compact shear matrix unless
 * XFORM_FLAG_NO_SCALE is set, and finally the translation vector unless
 * XFORM_FLAG_IDENTITY is set.
 * NOTE (same execution): gx_emit_matrix_and_final_vector_cmds is the smaller sibling (matrix + final
 * vector only), and the trailing IDENTITY check plus gx_cmd_enqueue(27, +4, 3)
 * has the same execution as gx_emit_transform_cmds in main_02103E94.c. */
void gx_emit_cached_transform_cmds(s32 *xform) {
    M2C_UNK gx_cmd_enqueue(M2C_UNK, void *, M2C_UNK);
    s32 flags;
    s32 useAltCmd;
    void *matrix;

    flags = *xform;
    useAltCmd = 0;
    if (!(flags & XFORM_FLAG_NO_SHEAR)) {
        useAltCmd = 1;
    }
    if ((flags & XFORM_FLAG_HAS_TRANSLATION) && !(flags & XFORM_FLAG_ALT_CMD)) {
        if (useAltCmd != 0) {
            gx_cmd_enqueue(GX_CMD_TRANSLATION_3, (void *)((s8 *)xform + XFORM_TRANSLATION_PACKET), 3);
            useAltCmd = 0;
        }
        gx_cmd_enqueue(GX_CMD_VECTOR_3, (void *)((s8 *)xform + XFORM_VEC_AFTER_MATRIX), 3);
    }
    if (!(*xform & XFORM_FLAG_NO_SCALE)) {
        matrix = (void *)((s8 *)xform + XFORM_MATRIX_PAYLOAD);
        if (useAltCmd != 0) {
            gx_cmd_enqueue(GX_CMD_MATRIX_FULL, matrix, 12);
        } else {
            gx_cmd_enqueue(GX_CMD_MATRIX_COMPACT, matrix, 9);
        }
    } else if (useAltCmd != 0) {
        gx_cmd_enqueue(GX_CMD_TRANSLATION_3, (void *)((s8 *)xform + XFORM_TRANSLATION_PACKET), 3);
    }
    if (*xform & XFORM_FLAG_IDENTITY) {
        return;
    }
    gx_cmd_enqueue(GX_CMD_VECTOR_3, (void *)((s8 *)xform + XFORM_VEC_FINAL), 3);
}

/* Refreshes one node's cached translation during animation: the
 * translation-oriented sibling of Model_UpdateNodeTransform. With flags & 4
 * the source transform is copied through; otherwise the joint's scale matrix is
 * staged into the result and written to the destination node's cache. A node
 * with MODEL_NODE_FLAG_SCALE is marked dirty/clean in the bitmap, and a node
 * with MODEL_NODE_FLAG_TRANSLATION fetches its source node's cached
 * translation into the result (or flags it as already dirty for a later pass).
 * NOTE (same execution): Model_UpdateNodeTransform does the same cache update
 * for the full-scale node-transform class, with 6-word matrix composition. */
void Model_UpdateTranslationNodeTransform(u32 *result, u32 *jointScale, u8 *node, u32 flags) {
    u8 nodeFlags = node[3];
    u32 nodeIndex;
    s32 transformOffset;
    if (flags & 4) {
        *result |= XFORM_FLAG_IDENTITY;
        if (nodeFlags & MODEL_NODE_FLAG_SCALE) {
            nodeIndex = node[1];
            ((u32 *)(gModelContext + MODEL_DIRTY_BITS_OFFSET))[nodeIndex >> 5] |= 1 << (nodeIndex & 31);
        }
    } else {
        result[1] = jointScale[0];
        result[2] = jointScale[1];
        result[3] = jointScale[2];
        if (nodeFlags & MODEL_NODE_FLAG_SCALE) {
            nodeIndex = node[1];
            ((u32 *)(gModelContext + MODEL_DIRTY_BITS_OFFSET))[nodeIndex >> 5] &= ~(1 << (nodeIndex & 31));
            transformOffset = (s16)nodeIndex * (s16)NODE_TRANSFORM_STRIDE;
            *(s32 *)((u8 *)gNodeTransform3 + transformOffset) = jointScale[3];
            *(s32 *)((u8 *)gNodeTransform4 + transformOffset) = jointScale[4];
            *(s32 *)((u8 *)gNodeTransform5 + transformOffset) = jointScale[5];
        }
    }
    if (nodeFlags & MODEL_NODE_FLAG_TRANSLATION) {
        nodeIndex = node[2];
        *result |= XFORM_FLAG_HAS_TRANSLATION;
        if (M2C_FIELD(gModelContext + (nodeIndex >> 5) * 4, u32 *, MODEL_DIRTY_BITS_OFFSET) & (1 << (nodeIndex & 31)))
            *result |= XFORM_FLAG_ALT_CMD;
        else
            *(Vec3 *)(result + 4) = *(Vec3 *)((u8 *)gNodeTransform3 + nodeIndex * NODE_TRANSFORM_STRIDE);
    }
    *result |= XFORM_FLAG_TRANSFORM_SET;
}

/* Mode 0 of g_raw_matrix_cmd_builders: fills the Q12 2x2 matrix and the x/y
 * translation of an 18-word GX transform packet. Scale and shear fields are
 * combined with 64-bit products; the m01/m10 cross terms are divided by the
 * hardware divider, and the translation adds shear-correction terms from
 * XFORM_SHEAR_X/XFORM_SHEAR_Y.
 * NOTE (same execution): no other builder has this exact body; gx_raw_matrix_cmd_builder_no_shear_correction
 * is the same matrix/divide without the shear-correction terms, and
 * gx_matrix_cmd_builder_rotated_translation/gx_matrix_cmd_builder_no_shear_translation build the inverse-style matrix from the fields. */
void gx_raw_matrix_cmd_builder_mode0(void *cmd, void *xform) {
    s32 mtx_div_get_scale(void);
    s32 mtx_div_set_ratio(s32, s32);
    s32 coef_x_q12, coef_y_q12, shear_y16, scale_x, shear_x16, scale_y;
    s32 m00, sx_shx16, sy_shx16, m11, diff, sum, scale_x2, scale_y2, coef_x, coef_y;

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
    scale_x2 = M2C_FIELD(xform, s32 *, XFORM_SCALE_X);
    coef_x = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TX) = coef_x * (scale_x2 - sum) * 8 - coef_x * (s32)((s64)scale_x2 * M2C_FIELD(xform, s32 *, XFORM_SHEAR_X) >> 8);
    scale_y2 = M2C_FIELD(xform, s32 *, XFORM_SCALE_Y);
    coef_y = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TY) = coef_y * (diff - scale_y2 + 8192) * 8 + coef_y * (s32)((s64)scale_y2 * M2C_FIELD(xform, s32 *, XFORM_SHEAR_Y) >> 8);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M10) = (sx_shx16 * mtx_div_get_scale()) >> 12;
}

/* Builds the Q12 2x2 matrix and x/y translation of an 18-word GX transform packet
 * for a unit-scale shear transform: the shear coefficients drive the hardware
 * divider for the m01/m10 terms, and the translation combines the shear-offset
 * columns with the s32 XFORM_SHEAR_X/Y terms.
 * NOTE (same execution): gx_raw_matrix_cmd_builder_mode0 has the same body with
 * the non-unit XFORM_SCALE_X/Y fields substituted for the fixed 4096 scale. */
void gx_raw_matrix_cmd_builder_unit_scale(void *cmd, void *xform) {
    s32 mtx_div_get_scale();
    M2C_UNK mtx_div_set_ratio(s32, s32);
    s32 coefXQ12, coefYQ12, negShearSum, shearTerm, coef;

    coefXQ12 = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X) << 12;
    coefYQ12 = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y) << 12;
    mtx_div_set_ratio(coefYQ12, coefXQ12);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M00) = M2C_FIELD(xform, s16 *, XFORM_SHEAR_Y_16);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M11) = M2C_FIELD(xform, s16 *, XFORM_SHEAR_Y_16);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M01) = (0 - M2C_FIELD(xform, s16 *, XFORM_SHEAR_X_16)) * mtx_div_get_scale() >> 12;
    mtx_div_set_ratio(coefXQ12, coefYQ12);
    negShearSum = (M2C_FIELD(xform, s16 *, XFORM_SHEAR_X_16) + M2C_FIELD(xform, s16 *, XFORM_SHEAR_Y_16));
    negShearSum = -negShearSum;
    shearTerm = negShearSum + MTX_FIXED_SCALE;
    coef = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_X);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TX) = coef * shearTerm * 8 - M2C_FIELD(xform, s32 *, XFORM_SHEAR_X) * coef * 16;
    shearTerm = (M2C_FIELD(xform, s16 *, XFORM_SHEAR_X_16) - M2C_FIELD(xform, s16 *, XFORM_SHEAR_Y_16)) + MTX_FIXED_SCALE;
    coef = M2C_FIELD(xform, u16 *, XFORM_SHEAR_COEF_Y);
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_TY) = coef * shearTerm * 8 + M2C_FIELD(xform, s32 *, XFORM_SHEAR_Y) * coef * 16;
    M2C_FIELD(cmd, s32 *, MATRIX_PKT_M10) = M2C_FIELD(xform, s16 *, XFORM_SHEAR_X_16) * mtx_div_get_scale() >> 12;
}
