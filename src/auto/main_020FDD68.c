/* 19 functions from 0x020FDD68 to 0x020FEB98 (main), found by ds-decomp. */
/* 3D/render-state and UI-node support: counted-table traversal, global render
   state initialization, lazily-built matrix objects, node/transform blending,
   and the small UI element state-machine helpers. */
#include "common.h"
#include "font_direction.h"

void blob_group_reset_pending_transforms(void *);
void blob_group_clear_pending_change_flags(void *);
void mtx_scale43(void *, void *, s32, s32, s32);
void mtx_invert_matrix(void *, void *);
void mtx_mult_matrix43(void *, void *, void *);
extern M2C_UNK g_gfx_mat43;
extern M2C_UNK g_gfx_mat33;
extern M2C_UNK data_0215f0ac;
extern M2C_UNK g_gfx_view_transform;
extern M2C_UNK g_gfx_inverse_transform;
/* Clear the keyed sprite transforms queued on a blob list's children: for each
 * child named by the key table at +8, reset the transforms of its flagged objects
 * and then clear their pending-change flag bits. */
void blob_list_clear_keyed_changes(void *list) {
    void blob_group_clear_pending_change_flags(void *);
    void blob_group_reset_pending_transforms(void *);
    u8 *keyTable;
    unsigned index;
    void *nullPtr;
    void *entry;
    void *item;

    index = 0;
    if (index >= *(u8 *)((u8 *)list + BLOB_WRAPPER_OFFSET + KEY_TABLE_COUNT))
        return;
    keyTable = (u8 *)list + BLOB_WRAPPER_OFFSET;
    nullPtr = (void *)index;
    item = nullPtr;
    do {
        if (list != NULL) {
            if (keyTable != NULL && index < *(volatile u8 *)((u8 *)list + BLOB_WRAPPER_OFFSET + KEY_TABLE_COUNT)) {
                u16 entryOffset = *(u16 *)((u8 *)list + BLOB_WRAPPER_OFFSET + KEY_TABLE_BLOCK_OFF);
                u16 entryStride = *(u16 *)((u8 *)keyTable + entryOffset);
                entry = (u8 *)keyTable + entryOffset + KEY_BLOCK_RECORDS_OFF + entryStride * index;
            } else {
                entry = nullPtr;
            }
            if (entry != NULL) {
                item = (u8 *)list + *(u32 *)entry;
                goto have_ptr;
            }
        }
        item = nullPtr;
    have_ptr:
        blob_group_reset_pending_transforms(item);
        blob_group_clear_pending_change_flags(item);
        index += 1;
    } while (index < *(u8 *)((u8 *)list + BLOB_WRAPPER_OFFSET + KEY_TABLE_COUNT));
}

/* Fill the global 3D render/transform state with its startup defaults - packed
 * GX words, a scroll/scale vector and flags - then initialize the three
 * embedded NitroSDK matrices (4x4, 4x3 and 3x3). */
void gfx_state_init(void) {
    extern M2C_UNK g_gfx_state, g_gfx_mat43, data_0215efb4, g_gfx_mat33;
    void func_02109630(u32);
    void func_02109e28(u32);
    void func_0210924c(u32);
    M2C_UNK *gfx = &g_gfx_state;
    M2C_FIELD(gfx, u32 *, 0) = 386930192;
    M2C_FIELD(gfx, u32 *, 4) = 0;
    M2C_FIELD(gfx, u32 *, 72) = 2;
    M2C_FIELD(gfx, u32 *, 124) = 842150450;
    M2C_FIELD(gfx, u32 *, 144) = 1613312304;
    M2C_FIELD(gfx, u32 *, 164) = 858993459;
    M2C_FIELD(gfx, u32 *, 184) = 2759449;
    func_02109630((u32)&g_gfx_mat43);
    func_02109e28((u32)&data_0215efb4);
    M2C_FIELD(gfx, u32 *, 128) = 764109528;
    M2C_FIELD(gfx, u32 *, 132) = 1073742336;
    M2C_FIELD(gfx, u32 *, 136) = 1073742336 - 3221225473;
    M2C_FIELD(gfx, u32 *, 140) = 3221749760;
    M2C_FIELD(gfx, u32 *, 148) = 1108394512;
    M2C_FIELD(gfx, u32 *, 152) = 1108394512;
    M2C_FIELD(gfx, u32 *, 156) = 2031759;
    M2C_FIELD(gfx, u32 *, 160) = 3221749760 - 589824;
    M2C_FIELD(gfx, u32 *, 168) = 32767;
    M2C_FIELD(gfx, u32 *, 172) = 1073741855;
    M2C_FIELD(gfx, u32 *, 176) = 2147484640;
    M2C_FIELD(gfx, u32 *, 180) = 32256 - 1073742336;
    M2C_FIELD(gfx, u32 *, 224) = 0;
    M2C_FIELD(gfx, u32 *, 228) = 0;
    M2C_FIELD(gfx, u32 *, 232) = 0;
    func_0210924c((u32)&g_gfx_mat33);
    M2C_FIELD(gfx, u32 *, 236) = 4096;
    M2C_FIELD(gfx, u32 *, 240) = 4096;
    M2C_FIELD(gfx, u32 *, 244) = 4096;
    M2C_FIELD(gfx, u32 *, 248) = 0;
    M2C_FIELD(gfx, u32 *, 252) = 0;
    M2C_FIELD(gfx, u32 *, 584) = 0;
    M2C_FIELD(gfx, u32 *, 580) = 0;
    M2C_FIELD(gfx, u32 *, 576) = 0;
    M2C_FIELD(gfx, u32 *, 596) = 0;
    M2C_FIELD(gfx, u32 *, 588) = 0;
    M2C_FIELD(gfx, u32 *, 592) = 4096;
    M2C_FIELD(gfx, u32 *, 604) = 0;
    M2C_FIELD(gfx, u32 *, 600) = 0;
    M2C_FIELD(gfx, u32 *, 608) = -4096;
}

/* Pack the render mode into GfxState.modeWord (156): the low bits carry the
 * flags and extra bits, a nibble holds index, bits 6+ hold mode, and byte fields
 * at +16/+24 hold palette and bank. NOTE (same execution): this is the shared
 * mode-word packer used by gfx_state_set_field_map_mode and
 * draw_unit_direction_overlay with different presets; no byte-identical twin. */
void GfxState_SetMode(s32 flags, s32 index, s32 mode, s32 bank, s32 palette, s32 extra) {
    extern M2C_UNK g_gfx_state;
    ((GfxState *)&g_gfx_state)->modeWord =
        (s32)(extra | (flags | (index * 16) | (mode << 6)) | (bank << 24) | (palette << 16));
}

/* Lazily invert the model matrix (g_gfx_mat43) into the 48-byte Q12 matrix at
 * data_0215f0ac, which the GX uploads as the inverse transform, and mark the
 * result ready with the model-inverse-built flag in g_gfx_state.flags.
 * NOTE (same execution): the check-flag/build-once pattern is shared with
 * gfx_state_get_transform / gfx_state_get_inverse_transform, which build the view transform pair and set
 * bit 7 of this same flags word. */
void *func_020fdf7c(void) {
    void mtx_invert_matrix(void *, void *);
    extern M2C_UNK g_gfx_state;
    extern M2C_UNK g_gfx_mat43;
    extern M2C_UNK data_0215f0ac;

    if (!(((GfxState *)&g_gfx_state)->flags & GFX_STATE_FLAG_MODEL_INVERSE_BUILT)) {
        mtx_invert_matrix(&g_gfx_mat43, &data_0215f0ac);
        ((GfxState *)&g_gfx_state)->flags =
            (u32)(((GfxState *)&g_gfx_state)->flags | GFX_STATE_FLAG_MODEL_INVERSE_BUILT);
    }
    return &data_0215f0ac;
}

/* Rebuild the lazily-built view transform: multiply the render state's Q12 3x3
 * matrix by its 4x3 model matrix into g_gfx_view_transform, scale that matrix's
 * linear columns by the state's Q12 scale words (keeping its translation), then
 * store its inverse in g_gfx_inverse_transform.
 * NOTE (same execution): mtx_mult_matrix43 shares its fixed-point multiply
 * skeleton with mtx_mult_matrix33 (func_02109394), and mtx_scale43 is the 4x3
 * wrapper around the mtx_scale33 column loop. */
void gfx_state_build_transform(void) {
    void mtx_scale43(void *, void *, s32, s32, s32);
    void mtx_invert_matrix(void *, void *);
    void mtx_mult_matrix43(void *, void *, void *);
    extern M2C_UNK g_gfx_state;
    extern M2C_UNK g_gfx_mat43;
    extern M2C_UNK g_gfx_mat33;
    extern M2C_UNK g_gfx_view_transform;
    extern M2C_UNK g_gfx_inverse_transform;

    mtx_mult_matrix43(&g_gfx_mat33, &g_gfx_mat43, &g_gfx_view_transform);
    mtx_scale43(&g_gfx_view_transform, &g_gfx_view_transform, M2C_FIELD(&g_gfx_state, s32 *, GFX_STATE_SCALE_X), M2C_FIELD(&g_gfx_state, s32 *, GFX_STATE_SCALE_Y),
                M2C_FIELD(&g_gfx_state, s32 *, GFX_STATE_SCALE_Z));
    mtx_invert_matrix(&g_gfx_view_transform, &g_gfx_inverse_transform);
}

/* Likely name: GfxState_GetTransform
   Returns the lazily-built transform g_gfx_view_transform, setting bit 7 of the state
   flags at +252 on first use. */
void *gfx_state_get_transform(void) {
    void gfx_state_build_transform(void);
    extern M2C_UNK g_gfx_state;
    extern M2C_UNK g_gfx_view_transform;

    /* Return the lazily built view transform, building the view/inverse-view pair on
     * first use and marking it ready with GFX_STATE_FLAG_VIEW_XFORM_BUILT.
     * SAME EXECUTION: func_020fe050 (GetInverseTransform) is byte-identical apart from
     * returning g_gfx_inverse_transform; both share this one built flag. */
    if (!(((GfxState *)&g_gfx_state)->flags & GFX_STATE_FLAG_VIEW_XFORM_BUILT)) {
        gfx_state_build_transform();
        ((GfxState *)&g_gfx_state)->flags =
            (u32)(((GfxState *)&g_gfx_state)->flags | GFX_STATE_FLAG_VIEW_XFORM_BUILT);
    }
    return &g_gfx_view_transform;
}

/* Return the lazily built inverse view transform g_gfx_inverse_transform: on
 * first use, build the view/inverse-transform pair and set the view-xform-built
 * bit in GfxState.flags. NOTE (same execution): func_020fe018 shares this exact
 * check/build/set pattern and returns the forward transform, and func_020fdf7c
 * uses the same lazy pattern with the model-inverse-built flag. */
void *gfx_state_get_inverse_transform(void) {
    void gfx_state_build_transform(void);
    extern M2C_UNK g_gfx_state;
    extern M2C_UNK g_gfx_inverse_transform;

    if (!(((GfxState *)&g_gfx_state)->flags & GFX_STATE_FLAG_VIEW_XFORM_BUILT)) {
        gfx_state_build_transform();
        ((GfxState *)&g_gfx_state)->flags =
            (u32)(((GfxState *)&g_gfx_state)->flags | GFX_STATE_FLAG_VIEW_XFORM_BUILT);
    }
    return &g_gfx_inverse_transform;
}

/* Walks the UI node chain linked through +UI_NODE_NEXT and, for the record whose
 * indexed entry is present, calls its +UI_NODE_APPLY_FN callback with the caller's
 * context and the entry's low byte; returns 1 if any callback fired.  The chain
 * walk is shared with Node_CollectFlags and node_build_flag_mask, but neither is
 * execution-equivalent: this dispatcher passes context straight through and
 * collects no flags. */
s32 func_020fe088(M2C_UNK context, void *node, u32 entryIndex) {
    M2C_UNK (*applyFn)(M2C_UNK, void *, u8);
    s32 handled;
    u16 entry;
    void *cursor;

    cursor = node;
    handled = 0;
    if (cursor == NULL) {
        return 0;
    }
    do {
        if (entryIndex < (u32)M2C_FIELD(cursor, u8 *, UI_NODE_COUNT)) {
            entry = M2C_FIELD((cursor + (entryIndex * 2)), u16 *, UI_NODE_ENTRIES);
            if ((entry & UI_NODE_ENTRY_FLAG_MASK) == UI_NODE_ENTRY_PRESENT) {
                applyFn = M2C_FIELD(cursor, M2C_UNK(**)(M2C_UNK, void *, u8), UI_NODE_APPLY_FN);
                if (applyFn != NULL) {
                    applyFn(context, cursor, (u8)entry);
                    handled = 1;
                }
            }
        }
        cursor = M2C_FIELD(cursor, void **, UI_NODE_NEXT);
    } while (cursor != NULL);
    return handled;
}

/* Adds a fixed-point (Q12) source vector into the accumulator's x/y/z components.
 * When absolute is nonzero the weight is added directly to each component;
 * otherwise each source component is scaled by weight (>> MTX_FIXED_SHIFT) first.
 * No execution-equivalent sibling of this accumulator was found. */
void Transform_Accumulate(void *dst, void *matrix, s32 weight, s32 absolute) {
    Vec3 *acc = (Vec3 *)dst;
    Vec3 *src = (Vec3 *)matrix;
    if (absolute != 0) {
        acc->x = (s32)(acc->x + weight);
        acc->y = (s32)(acc->y + weight);
        acc->z = (s32)(acc->z + weight);
        return;
    }
    acc->x = (s32)(acc->x + ((s32)(weight * src->x) >> MTX_FIXED_SHIFT));
    acc->y = (s32)(acc->y + ((s32)(weight * src->y) >> MTX_FIXED_SHIFT));
    acc->z = (s32)(acc->z + ((s32)(weight * src->z) >> MTX_FIXED_SHIFT));
}

u32 Node_BlendTransforms(u32 *result, void *node, u32 index, u32 unused) {
    void func_0211057c(s32, void *, s32);
    void CopyWords(void *, void *, s32);
    s32 fixed_div_q12(s32, s32);
    void vec3_cross_product(void *, void *, void *);
    void vec3_normalize(void *, void *);
    void (*callback)(void *, void *, u8);
    void *cursor, *lastNode;
    s32 totalWeight, matchCount, nodeCount, blendWeight, nodeWeight;
    u16 entry;
    s32 pose[22], savedFirst[3], savedSecond[3];
    /* Accumulates the weighted transform of every node in a chain that exposes
       the requested entry index. A single match is dispatched straight through
       the callback at +12; multiple matches are blended together, combining
       position, rotation, scale and color with each node's weight. */
    if (!node)
        return 0;
    if (!M2C_FIELD(node, void **, 16)) {
        if (index < M2C_FIELD(node, u8 *, 25)) {
            entry = M2C_FIELD((u8 *)node + index * 2, u16 *, 26);
            if ((entry & 768) == 256) {
                callback = M2C_FIELD(node, void (**)(void *, void *, u8), 12);
                if (!callback)
                    return 0;
                callback(result, node, (u8)entry);
                return 1;
            }
            return 0;
        }
        return 0;
    }
    totalWeight = 0;
    matchCount = 0;
    nodeCount = 0;
    cursor = node;
    do {
        if (index < M2C_FIELD(cursor, u8 *, 25) && (M2C_FIELD((u8 *)cursor + index * 2, u16 *, 26) & 768) == 256) {
            nodeWeight = M2C_FIELD(cursor, s32 *, 4);
            if (nodeWeight > 4096)
                totalWeight += 4096;
            else if (nodeWeight > 0)
                totalWeight += nodeWeight;
            lastNode = cursor;
            matchCount++;
        }
        cursor = M2C_FIELD(cursor, void **, 16);
    } while (cursor);
    if (!totalWeight)
        return 0;
    if (matchCount == 1) {
        callback = M2C_FIELD(lastNode, void (**)(void *, void *, u8), 12);
        entry = M2C_FIELD((u8 *)lastNode + index * 2, u16 *, 26);
        if (!callback)
            return 0;
        callback(result, lastNode, (u8)entry);
        return 1;
    }
    func_0211057c(0, result, 88);
    result[0] = -1;
    do {
        if (index < M2C_FIELD(node, u8 *, 25)) {
            entry = M2C_FIELD((u8 *)node + index * 2, u16 *, 26);
            if ((entry & 768) == 256 && M2C_FIELD(node, s32 *, 4) > 0) {
                callback = M2C_FIELD(node, void (**)(void *, void *, u8), 12);
                if (callback) {
                    callback(pose, node, (u8)entry);
                    if (!nodeCount) {
                        CopyWords(&pose[10], savedFirst, 12);
                        CopyWords(&pose[16], savedSecond, 12);
                    }
                    if (totalWeight == 4096)
                        blendWeight = M2C_FIELD(node, s32 *, 4);
                    else
                        blendWeight = fixed_div_q12(M2C_FIELD(node, s32 *, 4), totalWeight);
                    Transform_Accumulate(result + 1, pose + 1, blendWeight, pose[0] & 1);
                    Transform_Accumulate(result + 4, pose + 4, blendWeight, pose[0] & 8);
                    Transform_Accumulate(result + 7, pose + 7, blendWeight, pose[0] & 16);
                    if (!(pose[0] & 4)) {
                        result[19] += (s32)(((s64)blendWeight * pose[19]) >> 12);
                        result[20] += (s32)(((s64)blendWeight * pose[20]) >> 12);
                        result[21] += (s32)(((s64)blendWeight * pose[21]) >> 12);
                    }
                    if (!(pose[0] & 2)) {
                        result[10] += (blendWeight * pose[10]) >> 12;
                        result[11] += (blendWeight * pose[11]) >> 12;
                        result[12] += (blendWeight * pose[12]) >> 12;
                        result[13] += (blendWeight * pose[13]) >> 12;
                        result[14] += (blendWeight * pose[14]) >> 12;
                        result[15] += (blendWeight * pose[15]) >> 12;
                    } else {
                        result[10] += blendWeight;
                        result[14] += blendWeight;
                    }
                    result[0] &= pose[0];
                }
            }
        }
        node = M2C_FIELD(node, void **, 16);
        nodeCount++;
    } while (node);
    vec3_cross_product(result + 10, result + 13, result + 16);
    if (!result[10] && !result[11] && !result[12])
        CopyWords(savedFirst, result + 10, 12);
    else
        vec3_normalize(result + 10, result + 10);
    if (!result[16] && !result[17] && !result[18])
        CopyWords(savedSecond, result + 16, 12);
    else
        vec3_normalize(result + 16, result + 16);
    vec3_cross_product(result + 16, result + 10, result + 13);
    return 1;
}

/* Walks a UI node chain and ORs the apply-callback result of every record whose
 * indexed entry is present into *outFlags, returning 1 if any callback fired.
 * The chain walk is the same one used by func_020fe088 and node_build_flag_mask;
 * unlike those, this collector also merges the flags each callback writes. */
s32 Node_CollectFlags(s32 *outFlags, void *node, u32 entryIndex) {
    s32 callbackFlags;
    M2C_UNK (*applyFn)(s32 *, void *, u8);
    s32 handled = 0;
    u16 entry;
    void *cursor = node;

    *outFlags = 0;
    for (;;) {
        if (entryIndex < (u32)M2C_FIELD(cursor, u8 *, UI_NODE_COUNT)) {
            entry = M2C_FIELD((cursor + (entryIndex * 2)), u16 *, UI_NODE_ENTRIES);
            if ((entry & UI_NODE_ENTRY_FLAG_MASK) == UI_NODE_ENTRY_PRESENT) {
                applyFn = M2C_FIELD(cursor, M2C_UNK(**)(s32 *, void *, u8), UI_NODE_APPLY_FN);
                if (applyFn != NULL) {
                    applyFn(&callbackFlags, cursor, (u8)entry);
                    *outFlags = *outFlags | callbackFlags;
                    handled = 1;
                }
            }
        }
        cursor = M2C_FIELD(cursor, void **, UI_NODE_NEXT);
        if (cursor == NULL)
            break;
    }
    return handled;
}

extern void *g_ui_event_handlers[];
/* Run the UI element's byte-coded event script: for each command byte at
 * UI_ELEMENT_EVENT_PTR, clear UI_STATE_CALLBACK_BIT, call the handler selected
 * by the low UI_EVENT_CMD_MASK bits of g_ui_event_handlers with the high bits
 * as its argument, and stop once the handler sets UI_STATE_EVENT_DONE. */
void ui_run_event_stream(void *element) {
    u8 command;
    void (*handler)(void *, s32);

    do {
        M2C_FIELD(element, s32 *, UI_ELEMENT_STATE) &= ~UI_STATE_CALLBACK_BIT;
        command = *(u8 *)M2C_FIELD(element, void **, UI_ELEMENT_EVENT_PTR);
        handler = (void (*)(void *, s32))g_ui_event_handlers[command & UI_EVENT_CMD_MASK];
        handler(element, command & UI_EVENT_ARG_MASK);
    } while (!(M2C_FIELD(element, s32 *, UI_ELEMENT_STATE) & UI_STATE_EVENT_DONE));
}

/* Likely name: UI_InitFromDescriptor
   Initializes a 392-byte UI element from a descriptor: copies base/owner
   pointers, resolves the three data pointers at +212/+216/+220, installs the
   table entries at +232/+236/+240, copies the user data/byte at +224/+228,
   translates the descriptor flags into state bits at +8 and dispatches it. */
s32 ui_init_from_descriptor(void *element, void *desc) {
    void ui_run_event_stream(void *);
    void func_0211057c(s32, void *, s32);
    extern void *g_ui_render_handlers[];
    extern void *g_ui_update_handlers[];
    extern void *g_ui_transform_handlers[];
    void (*callback)(void *);
    s32 blockOffsetB;
    s32 blockOffsetC;
    s32 userData;
    u8 slotIndex;
    void *subObject;
    void *subObjectForBase;
    void *subObjectForB;
    void *subObjectForC;
    void *basePtr;
    void *widgetA;
    void *widgetB;
    void *widgetC;

    /* Zero the 392-byte element, resolve its event pointer and three widgets
     * from the descriptor's sub-object, install the kind-indexed handlers,
     * translate the descriptor flags into state bits, then dispatch events.
     * No execution-equivalent sibling of this initializer was found. */
    func_0211057c(0, element, 392);
    M2C_FIELD(element, s32 *, UI_ELEMENT_INITIALIZED) = 1;
    M2C_FIELD(element, s32 *, UI_ELEMENT_STATE) = 1;
    basePtr = M2C_FIELD(desc, void **, UI_DESC_BASE_OVERRIDE);
    if (basePtr == NULL) {
        subObjectForBase = M2C_FIELD(desc, void **, UI_DESC_SUBOBJ);
        basePtr = (u8 *)subObjectForBase + M2C_FIELD(subObjectForBase, s32 *, UI_SUBOBJ_BASE_OFFSET);
    }
    M2C_FIELD(element, void *volatile *, UI_ELEMENT_EVENT_PTR) = basePtr;
    M2C_FIELD(element, void *volatile *, UI_ELEMENT_DESC) = desc;
    subObject = M2C_FIELD(desc, void **, UI_DESC_SUBOBJ);
    if (subObject != NULL) {
        widgetA = (u8 *)subObject + 64;
    } else {
        widgetA = NULL;
    }
    M2C_FIELD(element, void **, UI_ELEMENT_TEXT_A) = widgetA;
    subObjectForB = M2C_FIELD(desc, void **, UI_DESC_SUBOBJ);
    if ((subObjectForB != NULL) && (blockOffsetB = M2C_FIELD(subObjectForB, s32 *, UI_SUBOBJ_BLOCK_OFFSET_B), (blockOffsetB != 0))) {
        widgetB = (u8 *)subObjectForB + blockOffsetB;
    } else {
        widgetB = NULL;
    }
    M2C_FIELD(element, void **, UI_ELEMENT_TEXT_B) = widgetB;
    subObjectForC = M2C_FIELD(desc, void **, UI_DESC_SUBOBJ);
    if ((subObjectForC != NULL) && (blockOffsetC = M2C_FIELD(subObjectForC, s32 *, UI_SUBOBJ_BLOCK_OFFSET_C), (blockOffsetC != 0))) {
        widgetC = (u8 *)subObjectForC + blockOffsetC;
    } else {
        widgetC = NULL;
    }
    M2C_FIELD(element, void **, UI_ELEMENT_TEXT_C) = widgetC;
    M2C_FIELD(element, void **, UI_ELEMENT_UPDATE_HANDLER) = g_ui_update_handlers[M2C_FIELD(M2C_FIELD(desc, void **, UI_DESC_SUBOBJ), u8 *, UI_SUBOBJ_KIND_A)];
    M2C_FIELD(element, void **, UI_ELEMENT_RENDER_HANDLER) = g_ui_render_handlers[M2C_FIELD(M2C_FIELD(desc, void **, UI_DESC_SUBOBJ), u8 *, UI_SUBOBJ_KIND_A)];
    M2C_FIELD(element, void **, UI_ELEMENT_TRANSFORM_HANDLER) = g_ui_transform_handlers[M2C_FIELD(M2C_FIELD(desc, void **, UI_DESC_SUBOBJ), u8 *, UI_SUBOBJ_KIND_B)];
    M2C_FIELD(element, s32 *, UI_ELEMENT_USER_DATA) = M2C_FIELD(M2C_FIELD(desc, void **, UI_DESC_SUBOBJ), s32 *, UI_SUBOBJ_USER_DATA_A);
    M2C_FIELD(element, s32 *, UI_ELEMENT_USER_BYTE) = M2C_FIELD(M2C_FIELD(desc, void **, UI_DESC_SUBOBJ), s32 *, UI_SUBOBJ_USER_DATA_B);
    userData = M2C_FIELD(desc, s32 *, UI_DESC_USER_DATA);
    if (userData != 0) {
        slotIndex = M2C_FIELD(desc, u8 *, UI_DESC_SLOT_INDEX);
        if ((u32)slotIndex < 32U) {
            M2C_FIELD(((u8 *)element + (slotIndex * 4)), s32 *, 12) = userData;
            M2C_FIELD(((u8 *)element + M2C_FIELD(desc, u8 *, UI_DESC_SLOT_INDEX)), u8 *, 140) = (u8)M2C_FIELD(desc, u8 *, UI_DESC_SLOT_BYTE);
        }
    }
    if (M2C_FIELD(desc, s32 *, UI_DESC_FLAGS) & 1) {
        M2C_FIELD(element, s32 *, UI_ELEMENT_STATE) |= 128;
    }
    if (M2C_FIELD(desc, s32 *, UI_DESC_FLAGS) & 2) {
        M2C_FIELD(element, s32 *, UI_ELEMENT_STATE) |= 256;
    }
    if (M2C_FIELD(desc, s32 *, UI_DESC_FLAGS) & 4) {
        M2C_FIELD(element, s32 *, UI_ELEMENT_STATE) |= 512;
    }
    if (M2C_FIELD(desc, s32 *, UI_DESC_FLAGS) & 8) {
        M2C_FIELD(element, s32 *, UI_ELEMENT_STATE) |= 1024;
    }
    callback = M2C_FIELD(desc, void (**)(void *), UI_DESC_CALLBACK);
    if (callback != NULL) {
        callback(element);
    }
    ui_run_event_stream(element);
    return M2C_FIELD(desc, s32 *, UI_DESC_FLAGS) &= ~1;
}

/* Walk the UI node chain linked at +UI_NODE_NEXT and set a bit in the caller's u32
 * mask for every indexed entry whose word carries UI_NODE_ENTRY_PRESENT.
 * NOTE (same execution): resource_sprite_rebuild_mask builds the same mask with the
 * identical chain walk; both refresh a descriptor's cached node-flag masks. */
void node_build_flag_mask(u32 *mask, void *node) {
    s32 entryIndex;
    void *cursor;

    cursor = node;
    if (cursor == NULL) {
        return;
    }
    do {
        entryIndex = 0;
        if ((s32)M2C_FIELD(cursor, u8 *, UI_NODE_COUNT) > 0) {
            do {
                if (((u16 *)((u8 *)cursor + UI_NODE_ENTRIES))[entryIndex] & UI_NODE_ENTRY_PRESENT) {
                    mask[entryIndex >> 5] |= 1 << (entryIndex & 31);
                }
                entryIndex++;
            } while (entryIndex < (s32)M2C_FIELD(cursor, u8 *, UI_NODE_COUNT));
        }
        cursor = M2C_FIELD(cursor, void **, UI_NODE_NEXT);
    } while (cursor != NULL);
}

/* Likely name: UI_CreateFromDescriptor
   Creates/refreshes a UI element from a descriptor. It first rebuilds the
   cached flag masks at +60/+68/+76 from the descendant node lists when bit 4 of
   the descriptor is set, then either reuses the global gModelContext object or
   constructs a temporary 392-byte object on the stack via ui_init_from_descriptor. */
void ui_create_from_descriptor(void *desc) {
    /* Rebuild the three cached node masks when the descriptor's rebuild flag is
     * set, then initialize a UI element from desc, reusing gModelContext when it
     * is available or a temporary element buffer otherwise. */
    s32 ui_init_from_descriptor(void *, void *);
    M2C_UNK mem_fill_words(M2C_UNK, void *, M2C_UNK);
    extern M2C_UNK *gModelContext;
    u8 tempElement[UI_ELEMENT_SIZE];

    if ((M2C_FIELD(desc, s32 *, UI_DESC_FLAGS) & UI_DESC_REBUILD_NODE_MASKS) == UI_DESC_REBUILD_NODE_MASKS) {
        mem_fill_words(0, desc + UI_DESC_MASK_A, 8);
        mem_fill_words(0, desc + UI_DESC_MASK_B, 8);
        mem_fill_words(0, desc + UI_DESC_MASK_WORDS, 8);
        if (M2C_FIELD(desc, void **, UI_DESC_NODE_LIST_A) != NULL) {
            node_build_flag_mask((u32 *)(desc + UI_DESC_MASK_A), M2C_FIELD(desc, void **, UI_DESC_NODE_LIST_A));
        }
        if (M2C_FIELD(desc, void **, UI_DESC_NODE_LIST_B) != NULL) {
            node_build_flag_mask((u32 *)(desc + UI_DESC_MASK_B), M2C_FIELD(desc, void **, UI_DESC_NODE_LIST_B));
        }
        if (M2C_FIELD(desc, void **, UI_DESC_NODE_LIST_C) != NULL) {
            node_build_flag_mask((u32 *)(desc + UI_DESC_MASK_WORDS), M2C_FIELD(desc, void **, UI_DESC_NODE_LIST_C));
        }
        M2C_FIELD(desc, s32 *, UI_DESC_FLAGS) = (s32)(M2C_FIELD(desc, s32 *, UI_DESC_FLAGS) & ~UI_DESC_REBUILD_NODE_MASKS);
    }
    if (gModelContext != NULL) {
        ui_init_from_descriptor(gModelContext, desc);
        return;
    }
    gModelContext = (M2C_UNK *)tempElement;
    ui_init_from_descriptor(tempElement, desc);
    gModelContext = NULL;
}

/* UI event command 0 handler (g_ui_event_handlers[0]): run the element's step
 * callback at UI_ELEMENT_STEP_CB if set, then advance the event stream pointer at
 * UI_ELEMENT_EVENT_PTR by one byte. NOTE (same execution shape): the command-1
 * sibling runs its +16 callback and sets UI_STATE_EVENT_DONE rather than stepping;
 * both share the load-test-call pattern but are not byte-identical. */
void ui_event_step(void *element) {
    void (*callback)(void *);

    callback = M2C_FIELD(element, void (**)(void *), UI_ELEMENT_STEP_CB);
    if (callback != 0) {
        callback(element);
    }
    M2C_FIELD(element, s32 *, UI_ELEMENT_EVENT_PTR)++;
}

/* Event-command handler (g_ui_event_handlers command 1): invoke the UI element's
 * UI_ELEMENT_EVENT_CB callback if present, then set UI_STATE_EVENT_DONE in
 * UI_ELEMENT_STATE to end the event stream. NOTE (same execution): no
 * byte-identical twin; func_020fe900 shares the callback-run shape but calls its
 * own +12 slot and advances the script pointer instead. */
void ui_event_run_callback_and_stop(void *self) {
    typedef void (*Callback)(void *);
    Callback callback;
    callback = (Callback) * (void **)((u8 *)self + UI_ELEMENT_EVENT_CB);
    if (callback != NULL)
        callback(self);
    *(s32 *)((u8 *)self + UI_ELEMENT_STATE) |= UI_STATE_EVENT_DONE;
}

/* Primary UI script handler: cache the script byte, evaluate the element's
 * condition into its result slot and set the active flag from it. The +20
 * callback is run for ids 1/2/3, guarded by state bit 64.
 * NOTE (same execution): the callback id 1/2 dispatch (clear bit 64, call the
 * callback, retest bit 64) is shared with ui_update_secondary. */
void ui_update_primary(void *self) {
    s32 unused;
    s32 lookupTable;
    s32 flagAfterCb1;
    s32 flagAfterCb2;
    u8 scriptByte;
    u8 callbackId;
    void *desc;

    if (!(M2C_FIELD(self, s32 *, UI_ELEMENT_STATE) & UI_STATE_PRIMARY_SKIP)) {
        scriptByte = M2C_FIELD(M2C_FIELD(self, void **, UI_ELEMENT_EVENT_PTR), u8 *, 1);
        M2C_FIELD(self, u8 *, UI_ELEMENT_SCRIPT_BYTE) = scriptByte;
        M2C_FIELD(self, s32 *, UI_ELEMENT_STATE) = (s32)(M2C_FIELD(self, s32 *, UI_ELEMENT_STATE) | UI_STATE_PRIMARY_TOUCHED);
        M2C_FIELD(self, s32 **, UI_ELEMENT_RESULT_PTR) = (s32 *)(self + UI_ELEMENT_RESULT_SLOT);
        if (M2C_FIELD(self, M2C_UNK(**)(void *), UI_ELEMENT_SCRIPT_CB) != NULL) {
            callbackId = M2C_FIELD(self, u8 *, UI_ELEMENT_CB_ID);
        } else {
            callbackId = 0;
        }
        if (callbackId == 1) {
            M2C_FIELD(self, s32 *, UI_ELEMENT_STATE) = (s32)(M2C_FIELD(self, s32 *, UI_ELEMENT_STATE) & ~UI_STATE_CALLBACK_BIT);
            M2C_FIELD(self, M2C_UNK(**)(void *), UI_ELEMENT_SCRIPT_CB)(self);
            if (M2C_FIELD(self, M2C_UNK(**)(void *), UI_ELEMENT_SCRIPT_CB) != NULL) {
                callbackId = M2C_FIELD(self, u8 *, UI_ELEMENT_CB_ID);
            } else {
                callbackId = 0;
            }
            flagAfterCb1 = M2C_FIELD(self, s32 *, UI_ELEMENT_STATE) & UI_STATE_CALLBACK_BIT;
        } else {
            flagAfterCb1 = 0;
        }
        if ((flagAfterCb1 == 0) && ((desc = M2C_FIELD(self, void **, UI_ELEMENT_DESC), lookupTable = M2C_FIELD(desc, s32 *, UI_DESC_LOOKUP_TABLE), (lookupTable == 0)) ||
                                     !(M2C_FIELD((desc + (((u32)scriptByte >> 5) * 4)), s32 *, UI_DESC_MASK_WORDS) & (1 << (scriptByte & 31))) ||
                                     (M2C_FIELD(desc, s32(**)(s32 *, s32, u8), UI_DESC_LOOKUP_FN)(M2C_FIELD(self, s32 **, UI_ELEMENT_RESULT_PTR), lookupTable, scriptByte) == 0))) {
            *M2C_FIELD(self, s32 **, UI_ELEMENT_RESULT_PTR) = M2C_FIELD(M2C_FIELD(self, void **, UI_ELEMENT_EVENT_PTR), u8 *, 2) & 1;
        }
        if (callbackId == 2) {
            M2C_FIELD(self, s32 *, UI_ELEMENT_STATE) = (s32)(M2C_FIELD(self, s32 *, UI_ELEMENT_STATE) & ~UI_STATE_CALLBACK_BIT);
            M2C_FIELD(self, M2C_UNK(**)(void *), UI_ELEMENT_SCRIPT_CB)(self);
            if (M2C_FIELD(self, M2C_UNK(**)(void *), UI_ELEMENT_SCRIPT_CB) != NULL) {
                callbackId = M2C_FIELD(self, u8 *, UI_ELEMENT_CB_ID);
            } else {
                callbackId = 0;
            }
            flagAfterCb2 = M2C_FIELD(self, s32 *, UI_ELEMENT_STATE) & UI_STATE_CALLBACK_BIT;
        } else {
            flagAfterCb2 = 0;
        }
        if (flagAfterCb2 == 0) {
            if (*M2C_FIELD(self, s32 **, UI_ELEMENT_RESULT_PTR) != 0) {
                M2C_FIELD(self, s32 *, UI_ELEMENT_STATE) = (s32)(M2C_FIELD(self, s32 *, UI_ELEMENT_STATE) | UI_STATE_ACTIVE);
            } else {
                M2C_FIELD(self, s32 *, UI_ELEMENT_STATE) = (s32)(M2C_FIELD(self, s32 *, UI_ELEMENT_STATE) & ~UI_STATE_ACTIVE);
            }
        }
        if (callbackId == 3) {
            M2C_FIELD(self, s32 *, UI_ELEMENT_STATE) = (s32)(M2C_FIELD(self, s32 *, UI_ELEMENT_STATE) & ~UI_STATE_CALLBACK_BIT);
            M2C_FIELD(self, M2C_UNK(**)(void *), UI_ELEMENT_SCRIPT_CB)(self);
        }
    }
    M2C_FIELD(self, void **, UI_ELEMENT_EVENT_PTR) = (void *)(M2C_FIELD(self, void **, UI_ELEMENT_EVENT_PTR) + 3);
}

/* Likely name: UI_UpdateSecondary
   Runs the secondary state machine: when the element is active and not
   suspended, reads the callback id at +143, executes the +24 callback for id
   1, and (unless state bit 256 is set) sends command 20 with the script byte
   at +1 through gx_cmd_enqueue. Callback id 3 is executed at the end; the
   script pointer at +0 advances by 2. */
void ui_update_secondary(void *element) {
    M2C_UNK gx_cmd_enqueue(M2C_UNK, s32 *, M2C_UNK);
    u8 callbackId;
    s32 value;
    u32 status;
    s32 flag;

    /* Secondary UI script step: for an active, non-suppressed element run the
     * secondary callback for ids 1 and 3 (guarded by UI_STATE_CALLBACK_BIT),
     * forward the event's +1 byte through gx command 20 unless UI_STATE_SUPPRESS_CMD
     * is set, then advance the script pointer by two. The id-1 clear/call/retest
     * block has the same execution as the matching block in ui_update_primary. */
    status = M2C_FIELD(element, u32 *, UI_ELEMENT_STATE);
    if (!(status & UI_STATE_PRIMARY_SKIP) && (status & UI_STATE_ACTIVE)) {
        if (M2C_FIELD(element, M2C_UNK(**)(void *), UI_ELEMENT_SECONDARY_CB) != NULL) {
            callbackId = M2C_FIELD(element, u8 *, UI_ELEMENT_SECONDARY_CB_ID);
        } else {
            callbackId = 0;
        }
        if (callbackId == 1) {
            M2C_FIELD(element, s32 *, UI_ELEMENT_STATE) = (s32)(M2C_FIELD(element, s32 *, UI_ELEMENT_STATE) & ~UI_STATE_CALLBACK_BIT);
            M2C_FIELD(element, M2C_UNK(**)(void *), UI_ELEMENT_SECONDARY_CB)(element);
            if (M2C_FIELD(element, M2C_UNK(**)(void *), UI_ELEMENT_SECONDARY_CB) != NULL) {
                callbackId = M2C_FIELD(element, u8 *, UI_ELEMENT_SECONDARY_CB_ID);
            } else {
                callbackId = 0;
            }
            flag = M2C_FIELD(element, s32 *, UI_ELEMENT_STATE) & UI_STATE_CALLBACK_BIT;
        } else {
            flag = 0;
        }
        if (flag == 0) {
            value = (s32)M2C_FIELD(M2C_FIELD(element, void **, UI_ELEMENT_EVENT_PTR), u8 *, 1);
            if (!(M2C_FIELD(element, s32 *, UI_ELEMENT_STATE) & UI_STATE_SUPPRESS_CMD)) {
                gx_cmd_enqueue(UI_SCRIPT_BYTE_CMD, &value, 1);
            }
        }
        if (callbackId == 3) {
            M2C_FIELD(element, s32 *, UI_ELEMENT_STATE) = (s32)(M2C_FIELD(element, s32 *, UI_ELEMENT_STATE) & ~UI_STATE_CALLBACK_BIT);
            M2C_FIELD(element, M2C_UNK(**)(void *), UI_ELEMENT_SECONDARY_CB)(element);
        }
    }
    M2C_FIELD(element, void **, UI_ELEMENT_EVENT_PTR) = (void *)(M2C_FIELD(element, void **, UI_ELEMENT_EVENT_PTR) + 2);
}
