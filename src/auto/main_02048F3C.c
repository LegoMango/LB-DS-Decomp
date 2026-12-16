/* 44 functions from 0x02048F3C to 0x02049F14 (main), found by ds-decomp. */
typedef struct {
    signed char tag;  /* scripted sprite id */
    int type, value, a, b, c;
} ScriptMacroStepRecord;
#include "common.h"

struct Pair_49618 {
    u8 a;
    u8 b;
};
typedef struct {
    u8 x;
} One;
#pragma cplusplus on
struct Cls049d74 {
    virtual void unused();
    virtual void destroy();
};
#pragma cplusplus off

#pragma thumb on

void field_origin_pan_start(s8 spriteId, M2C_UNK slotIndex, M2C_UNK panSpeed) {
    M2C_UNK fx_sub_q12_ptr(M2C_UNK *, s32 *, s32 *);
    M2C_UNK board_pos_to_fx(M2C_UNK *, M2C_UNK *);
    M2C_UNK field_map_refresh(void *);
    void field_pan_timing_init(M2C_UNK *, M2C_UNK);
    s32 effect_task_create(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK *, s32, s32);
    void *get_slot_element_list(s32, M2C_UNK);
    s32 slot_element_get_board_pos(s32);
    M2C_UNK point2d_init(M2C_UNK *);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, s32);
    extern M2C_UNK g_scripting_macros_gfx_kind;
    extern M2C_UNK gp_field_state;
    extern M2C_UNK g_script_macros_state;
    extern M2C_UNK data_02154284;
    extern s32 g_current_floor;
    extern M2C_UNK g_effect_task_mgr;
    extern M2C_UNK field_origin_pan_task;
    s32 targetYFx, targetXFx;
    u8 boardPosFx[4], panTarget[8], byteBoardPos[8];
    s32 xBiasFx;
    u8 fxScratch[4];
    s32 yBiasFx;
    u8 targetBuf[4];
    void *slotElem;
    void *fieldState;

    /* Starts the scripted timed field-origin pan: record the scripted sprite id, derive a
     * pan target from the selected slot element's board position, seed the pan timing with
     * the given speed, and spawn the pan task into the scripting-macros state. No
     * byte-identical twin of this setup is known. */
    M2C_FIELD(&data_02154284, s8 *, PAN_SPRITE_REF) = spriteId;
    point2d_init(panTarget);
    fieldState = *(void **)&gp_field_state;
    /* targetBuf+28/+30 alias panTarget's x/y halfwords. */
    *(s16 *)(targetBuf + 28) = *(s16 *)((u8 *)fieldState + FIELD_ORIGIN_X);
    *(s16 *)(targetBuf + 30) = *(s16 *)((u8 *)fieldState + FIELD_ORIGIN_Y);
    slotElem = get_slot_element_list(g_current_floor, slotIndex);
    if ((s32)M2C_FIELD(slotElem, s32 *, 8) > 0) {
        copy_byte_board_pos(byteBoardPos, slot_element_get_board_pos(*(s32 *)M2C_FIELD(slotElem, s32 *, 4)));
        board_pos_to_fx(boardPosFx, byteBoardPos);
        xBiasFx = PAN_TARGET_X_BIAS_FX;
        fx_sub_q12_ptr(fxScratch, &targetXFx, &xBiasFx);
        yBiasFx = PAN_TARGET_Y_BIAS_FX;
        fx_sub_q12_ptr(targetBuf, &targetYFx, &yBiasFx);
        *(s16 *)(targetBuf + 28) = (s16)(targetXFx >> 12);
        *(s16 *)(targetBuf + 30) = (s16)(targetYFx >> 12);
        field_pan_timing_init(panTarget, panSpeed);
        *(s32 *)((u8 *)&g_script_macros_state + SCRIPT_TASK_HANDLE) = effect_task_create(&g_effect_task_mgr, &g_scripting_macros_gfx_kind, 13, &field_origin_pan_task, 0, 0);
        field_map_refresh(*(void **)&gp_field_state);
    }
}

/* Records the pan's start origin and 8-tile-aligned target, then derives the
 * start/end frames from the pan speed and the target distance.
 * NOTE (same execution): no byte-identical twin of this function is known. */
void field_pan_timing_init(M2C_UNK *targetPoint, M2C_UNK panSpeed) {
    M2C_UNK fx_copy(M2C_UNK *, M2C_UNK *);
    M2C_UNK fx_div(s32 *, s32 *, s32 *);
    M2C_UNK fx_sub(M2C_UNK *, s32 *, s32 *);
    void field_clamp_point_to_board(M2C_UNK *, void *, M2C_UNK);
    void *rng_get_context(void);
    M2C_UNK fx_vec_init(M2C_UNK *);
    M2C_UNK fx_vec_max_abs(s32 *, M2C_UNK *);
    extern M2C_UNK gp_field_state, data_02154264, field_pan_timing;
    M2C_UNK deltaY, deltaX, delta;
    s32 frameScale, maxDelta, speedFx, threeFx;
    M2C_UNK clampedPoint[2];
    s32 targetXFx, startXFx;
    M2C_UNK deltaXFx;
    s32 targetYFx, startYFx;
    M2C_UNK deltaYFx;
    s32 scratch[2];
    void *fieldState;
    s16 *scratchHalf;
    s16 clampedX, clampedY;

    speedFx = (s32)panSpeed << 12;
    threeFx = FX_THREE;
    fx_div(&frameScale, &speedFx, &threeFx);
    fieldState = *(void **)&gp_field_state;
    *(s16 *)((u8 *)&data_02154264 + PAN_START_X) = *(s16 *)((u8 *)fieldState + FIELD_ORIGIN_X);
    *(s16 *)((u8 *)&data_02154264 + PAN_START_Y) = *(s16 *)((u8 *)fieldState + FIELD_ORIGIN_Y);
    field_clamp_point_to_board(clampedPoint, fieldState, targetPoint);

    /* scratchHalf[18]/[19] alias clampedPoint + FX_BOARD_POS_X/Y. */
    scratchHalf = (s16 *)scratch;
    clampedX = scratchHalf[18];
    *(s16 *)&field_pan_timing = clampedX;
    clampedY = scratchHalf[19];
    *(s16 *)((u8 *)&field_pan_timing + PAN_STATE_TARGET_Y) = clampedY;
    *(s16 *)&field_pan_timing = *(s16 *)&field_pan_timing & PAN_TARGET_ALIGN_MASK;
    *(s16 *)((u8 *)&field_pan_timing + PAN_STATE_TARGET_Y) = *(s16 *)((u8 *)&field_pan_timing + PAN_STATE_TARGET_Y) & PAN_TARGET_ALIGN_MASK;

    fx_vec_init(&delta);
    targetXFx = *(s16 *)&field_pan_timing << 12;
    startXFx = *(s16 *)((u8 *)&data_02154264 + PAN_START_X) << 12;
    fx_sub(&deltaXFx, &targetXFx, &startXFx);
    fx_copy(&deltaX, &deltaXFx);
    targetYFx = *(s16 *)((u8 *)&field_pan_timing + PAN_STATE_TARGET_Y) << 12;
    startYFx = *(s16 *)((u8 *)&data_02154264 + PAN_START_Y) << 12;
    fx_sub(&deltaYFx, &targetYFx, &startYFx);
    fx_copy(&deltaY, &deltaYFx);
    fx_vec_max_abs(&maxDelta, &delta);
    *(s32 *)((u8 *)&field_pan_timing + PAN_STATE_START_FRAME) = *(s32 *)((u8 *)rng_get_context() + RNG_FRAME_COUNTER);
    fx_div(&scratch[1], &maxDelta, &frameScale);
    *(s32 *)((u8 *)&field_pan_timing + PAN_STATE_END_FRAME) = *(s32 *)((u8 *)&field_pan_timing + PAN_STATE_START_FRAME) + (scratch[1] >> 12);
}

/* Per-frame task for the timed field-origin pan. While the frame clock is inside
 * the recorded interval it eases the field origin from the start board position
 * to the target with a cosine curve; once the interval ends it snaps to the
 * target and clears the task handle and the scripted sprite reference.
 * NOTE (same execution): no byte-identical twin of this task is known. Its sine
 * lookup helper shares the sin/cos table with fx_cos_from_angle, which reads the
 * table's high (cosine) word instead of the low (sine) word. */
void field_origin_pan_task(void) {
    M2C_UNK fx_mul12(s32 *, M2C_UNK *, s32 *);
    M2C_UNK fx_div(M2C_UNK *, s32 *, s32 *);
    M2C_UNK fx_sub(M2C_UNK *, s32 *, M2C_UNK *);
    M2C_UNK fx_add(s32 *, s32 *, s32 *);
    M2C_UNK field_set_origin(s32, M2C_UNK *);
    void fx_sin_from_angle(s32 *, s32 *);
    void script_sprite_notify_category_changed_thunk();
    void *rng_get_context(void);
    M2C_UNK effect_task_release(s32);
    M2C_UNK make_board_pos(M2C_UNK *, s32, s32);
    extern s32 gp_field_state;
    extern M2C_UNK g_script_macros_state;
    extern M2C_UNK data_02154284;
    extern M2C_UNK field_pan_start_pos;
    extern M2C_UNK field_pan_target_pos;
    extern M2C_UNK field_pan_timing;
    s32 stack[24];
    u32 now;
    u32 endFrame;
    u32 startFrame;
    s16 *startPos;
    s16 *targetPos;
    u32 *timing;
    now = M2C_FIELD(rng_get_context(), u32 *, RNG_FRAME_COUNTER);
    timing = (u32 *)&field_pan_timing;
    endFrame = timing[2];
    if (now < endFrame) {
        startFrame = timing[1];
        stack[18] = now - startFrame;
        stack[17] = endFrame - startFrame;
        fx_div((M2C_UNK *)&stack[23], &stack[18], &stack[17]);
        stack[16] = FX_EASE_HALF_PI;
        stack[15] = FX_EASE_PI;
        fx_mul12(&stack[14], (M2C_UNK *)&stack[23], &stack[15]);
        fx_add(&stack[22], &stack[16], &stack[14]);
        stack[13] = FX_ONE;
        fx_sin_from_angle(&stack[12], &stack[22]);
        stack[11] = FX_ONE;
        fx_add(&stack[10], &stack[12], &stack[11]);
        stack[9] = FX_TWO;
        fx_div((M2C_UNK *)&stack[8], &stack[10], &stack[9]);
        fx_sub((M2C_UNK *)&stack[21], &stack[13], (M2C_UNK *)&stack[8]);
        startPos = (s16 *)&field_pan_start_pos;
        targetPos = (s16 *)&field_pan_target_pos;
        stack[7] = (M2C_FIELD(targetPos, s16 *, FX_BOARD_POS_X) - M2C_FIELD(startPos, s16 *, FX_BOARD_POS_X)) << 12;
        fx_mul12(&stack[6], (M2C_UNK *)&stack[21], &stack[7]);
        stack[5] = M2C_FIELD(startPos, s16 *, FX_BOARD_POS_X) << 12;
        fx_add(&stack[4], &stack[6], &stack[5]);
        stack[3] = (M2C_FIELD(targetPos, s16 *, FX_BOARD_POS_Y) - M2C_FIELD(startPos, s16 *, FX_BOARD_POS_Y)) << 12;
        fx_mul12(&stack[2], (M2C_UNK *)&stack[21], &stack[3]);
        stack[1] = M2C_FIELD(startPos, s16 *, FX_BOARD_POS_Y) << 12;
        fx_add(&stack[0], &stack[2], &stack[1]);
        make_board_pos((M2C_UNK *)&stack[19], (s32)(stack[4] * 16) >> 16, (s32)(stack[0] * 16) >> 16);
        field_set_origin(gp_field_state, (M2C_UNK *)&stack[19]);
        return;
    }
    field_set_origin(gp_field_state, &field_pan_target_pos);
    effect_task_release(M2C_FIELD(&g_script_macros_state, s32 *, SCRIPT_TASK_HANDLE));
    M2C_FIELD(&g_script_macros_state, s32 *, SCRIPT_TASK_HANDLE) = 0;
    script_sprite_notify_category_changed_thunk(M2C_FIELD(&data_02154284, u8 *, PAN_SPRITE_REF));
    M2C_FIELD(&data_02154284, u8 *, PAN_SPRITE_REF) = 0U;
}

/* Computes sin of a Q12 radian angle in place: scale the angle into a sin/cos
 * table index, read the table's sine (low) s16 word and sign-extend it into *out.
 * SAME EXECUTION: fx_cos_from_angle runs this exact lookup but reads the cosine
 * (high) word of each table entry. */
void fx_sin_from_angle(s32 *out, s32 *angle) {
    M2C_UNK fx_mul_f32(M2C_UNK *, s32 *, s32);
    extern s32 g_sin_cos_table[];
    s32 scaledProduct;
    s32 indexBits;
    s16 sine;

    *out = *angle;
    fx_mul_f32(&scaledProduct, out, FX_RAD_TO_TRIG_SCALE_BITS);
    indexBits = *out << 4;
    indexBits = (u32)indexBits >> 16;
    indexBits = (s32)indexBits >> 4;
    sine = *(s16 *)((u8 *)g_sin_cos_table + indexBits * TRIG_ENTRY_STRIDE);
    indexBits = -(sine & (2 << 14));
    *out = (4294934528U & (indexBits >> 15)) | sine;
}

/* Begin a world-view unit query on the UI's active object: pass that object to
 * world_view_begin_query_selection. SAME EXECUTION: the paired leave wrapper
 * world_view_end_query_selection_on_active_obj is the same load-and-tailcall with
 * world_view_end_query_selection, and skirmish_get_selected_mission repeats the shape with a
 * different state block and callee; no whole function is byte-identical. */
void world_view_query_selection_begin(void) {
    void world_view_begin_query_selection(s32 screen);
    extern M2C_UNK g_ui_state;
    world_view_begin_query_selection(M2C_FIELD(&g_ui_state, s32 *, UI_STATE_ACTIVE_OBJ));
}

void world_view_end_query_selection_on_active_obj(void) {
    void world_view_end_query_selection(void *screen);
    extern M2C_UNK g_ui_state;
    void *activeObj;

    /* Leave world-view query selection on the UI's current active object: read that screen
     * pointer from g_ui_state and hand it to the shared teardown.
     * SAME EXECUTION: world_view_query_selection_begin is the identical load-and-tail-call
     * wrapper, differing only in its begin-query callee; no whole function is byte-identical. */
    activeObj = M2C_FIELD(&g_ui_state, void **, UI_STATE_ACTIVE_OBJ);
    world_view_end_query_selection(activeObj);
}

/* Prunes a unit-selection entry whose category key is 20 (all) or matches `category`
 * and whose count limit is within the selected/matching counts. It walks the entry's
 * selected positions, destroys the kind-45 highlight effect on each matching unit,
 * signals the entry's source byte through script_sprite_notify_category_changed_thunk, then erases and frees the
 * last such entry. NOTE (same execution): the kind-45 highlight-clearing loop is
 * identical to selection_clear_for_category's, but no other function runs this whole category- and
 * count-gated prune. */
void selection_entry_prune(u32 category, s32 matchCount, s32 selectedCount) {
    void pair_vec_take(void *, void *, s32);
    void *get_selected_unit(void *);
    void *entity_get_effect_list(void *);
    void *effect_find_by_id(s32);
    void effect_destroy_by_id(void *, s32);
    M2C_UNK array_s32_erase_at(M2C_UNK *, M2C_UNK);
    void array_entity_ref_slot_00(void *);
    M2C_UNK effect_free();
    void script_sprite_notify_category_changed_thunk(void);
    extern M2C_UNK field_pan_timing;
    extern M2C_UNK g_unit_selection_entries;
    s32 lastIndex;
    s32 i;
    void *entry;
    s32 offset;
    void *obj;
    void *effectList;
    void *posVec;
    u8 unitPos[4];
    s32 j, itemoff;
    void *tmp;
    lastIndex = -1;
    i = 0;
    if (M2C_FIELD(&field_pan_timing, s32 *, 92) > 0) {
        offset = 0;
        do {
            entry = *(void **)(M2C_FIELD(&field_pan_timing, void **, 88) + offset);
            if ((*(s32 *)entry == SEL_KEY_ALL || *(s32 *)entry == (s32)category) &&
                ((category == SEL_KEY_ALL && *(s32 *)((u8 *)entry + SEL_ENTRY_COUNT_LIMIT) <= selectedCount) || (*(s32 *)((u8 *)entry + SEL_ENTRY_COUNT_LIMIT) <= matchCount && category != SEL_KEY_ALL))) {
                if (*(s32 *)((u8 *)entry + SEL_ENTRY_POS_COUNT) != 0) {
                    do {
                        posVec = (u8 *)entry;
                        posVec = (u8 *)posVec + SEL_ENTRY_POSITIONS;
                        pair_vec_take(unitPos, posVec, 0);
                        unitPos[2] = unitPos[0];
                        unitPos[3] = unitPos[1];
                        obj = get_selected_unit(unitPos + 2);
                        if (obj != 0 && (category == SEL_KEY_ALL || category == *(u8 *)(*(u8 **)(*(u8 **)((u8 *)obj + 352) + 8) + 92))) {
                            lastIndex = i;
                            effectList = entity_get_effect_list(obj);
                            if (effectList != 0) {
                                j = 0;
                                if (*(s32 *)((u8 *)effectList + 8) > 0) {
                                    itemoff = 0;
                                    do {
                                        tmp = effect_find_by_id(*(s32 *)(*(u8 **)((u8 *)effectList + 4) + itemoff));
                                        if (tmp != 0 && *(s32 *)((u8 *)tmp + FX_OBJ_KIND) == FX_KIND_HIGHLIGHT)
                                            effect_destroy_by_id(obj, *(s32 *)(*(u8 **)((u8 *)effectList + 4) + itemoff));
                                        j++;
                                        itemoff += 4;
                                    } while (j < *(s32 *)((u8 *)effectList + 8));
                                }
                            }
                        }
                    } while (*(s32 *)((u8 *)entry + SEL_ENTRY_POS_COUNT) != 0);
                }
                ((void (*)(u32))script_sprite_notify_category_changed_thunk)(*(u8 *)((u8 *)entry + SEL_ENTRY_SOURCE));
            }
            offset += 4;
            i++;
        } while (i < M2C_FIELD(&field_pan_timing, s32 *, 92));
    }
    if (lastIndex >= 0) {
        tmp = (void *)array_s32_erase_at(&g_unit_selection_entries, lastIndex);
        if (tmp != 0) {
            array_entity_ref_slot_00((u8 *)tmp + SEL_ENTRY_POSITIONS);
            effect_free(tmp);
        }
    }
}

void scripting_macros_step_create_value4(s8 spriteId, s32 value) {
    M2C_UNK scripting_macros_menu_init(void);
    void *effect_alloc(s32, M2C_UNK *, s32);
    M2C_UNK array_s32_push(M2C_UNK *);
    extern M2C_UNK g_scripting_macros_gfx_kind;
    extern M2C_UNK g_script_macro_step_records;
    u8 *step = (u8 *)effect_alloc(SCRIPT_MACRO_STEP_SIZE, &g_scripting_macros_gfx_kind, SCRIPT_MACRO_STEP_KIND_751);
    /* Queue a kind-751 scripting-macro step: record the spawning sprite id, put the
     * caller's value in the +4 parameter, default the remaining fields, push the
     * record and make sure the scripting-macros menus exist.
     * NOTE (same execution): the +8 and +12 variants (func_020493f4 and
     * func_02049434) share this whole allocate/fill/push/menu-init shape. */
    if (step) {
        step[SCRIPT_MACRO_STEP_SOURCE] = spriteId;
        *(s32 *)(step + SCRIPT_MACRO_STEP_PARAM_A) = value;
        *(s32 *)(step + SCRIPT_MACRO_STEP_PARAM_B) = SCRIPT_MACRO_STEP_PARAM_B_DEF;
        *(s32 *)(step + SCRIPT_STEP_CATEGORY) = SCRIPT_MACRO_STEP_CAT_DEF;
        *(s32 *)(step + SCRIPT_MACRO_STEP_PARAM_C) = SCRIPT_MACRO_STEP_PARAM_C_DEF;
        *(s32 *)(step + SCRIPT_MACRO_STEP_PARAM_D) = SCRIPT_MACRO_STEP_PARAM_D_DEF;
    }
    ((void (*)(void *, void *))array_s32_push)(&g_script_macro_step_records, step);
    scripting_macros_menu_init();
}

void scripting_macros_step_create_value8(s8 spriteId, s32 value) {
    M2C_UNK scripting_macros_menu_init(void);
    void *effect_alloc(s32, M2C_UNK *, s32);
    M2C_UNK array_s32_push(M2C_UNK *);
    extern M2C_UNK g_scripting_macros_gfx_kind;
    extern M2C_UNK g_script_macro_step_records;
    u8 *step = (u8 *)effect_alloc(SCRIPT_MACRO_STEP_SIZE, &g_scripting_macros_gfx_kind, SCRIPT_MACRO_STEP_KIND_757);
    /* Queues a kind-757 scripting-macro step: records the spawning sprite id, puts the
     * caller's value in the +8 parameter, defaults the remaining fields, pushes the
     * record and makes sure the scripting-macros menus exist.
     * NOTE (same execution): scripting_macros_step_create_value4 and
     * scripting_macros_step_create_value12 share this whole allocate/fill/push/menu-init
     * shape; only the word that receives the argument and the effect kind differ. */
    if (step) {
        step[SCRIPT_MACRO_STEP_SOURCE] = spriteId;
        *(s32 *)(step + SCRIPT_MACRO_STEP_PARAM_A) = SCRIPT_MACRO_STEP_PARAM_A_DEF;
        *(s32 *)(step + SCRIPT_MACRO_STEP_PARAM_B) = value;
        *(s32 *)(step + SCRIPT_STEP_CATEGORY) = SCRIPT_MACRO_STEP_CAT_DEF;
        *(s32 *)(step + SCRIPT_MACRO_STEP_PARAM_C) = SCRIPT_MACRO_STEP_PARAM_C_DEF;
        *(s32 *)(step + SCRIPT_MACRO_STEP_PARAM_D) = SCRIPT_MACRO_STEP_PARAM_D_DEF;
    }
    ((void (*)(void *, void *))array_s32_push)(&g_script_macro_step_records, step);
    scripting_macros_menu_init();
}

void scripting_macros_step_create_value12(s8 spriteId, s32 value) {
    M2C_UNK scripting_macros_menu_init(void);
    void *effect_alloc(s32, M2C_UNK *, s32);
    M2C_UNK array_s32_push(M2C_UNK *);
    extern M2C_UNK g_scripting_macros_gfx_kind;
    extern M2C_UNK g_script_macro_step_records;
    u8 *step = (u8 *)effect_alloc(SCRIPT_MACRO_STEP_SIZE, &g_scripting_macros_gfx_kind, SCRIPT_STEP_RECORD_KIND_763);
    /* Queues a kind-763 scripting-macro step with the caller's value in the +12
     * category word, defaults in the other words and the spawning sprite id at +0,
     * then pushes the record and makes sure the scripting-macros menus exist.
     * NOTE (same execution): the kind-751 and kind-757 constructors have the same
     * allocate/fill/push/menu-init body; only the argument's word and kind differ. */
    if (step) {
        step[SCRIPT_MACRO_STEP_SOURCE] = spriteId;
        *(s32 *)(step + SCRIPT_MACRO_STEP_PARAM_A) = SCRIPT_MACRO_STEP_PARAM_A_DEF;
        *(s32 *)(step + SCRIPT_MACRO_STEP_PARAM_B) = SCRIPT_MACRO_STEP_PARAM_B_DEF;
        *(s32 *)(step + SCRIPT_STEP_CATEGORY) = value;
        *(s32 *)(step + SCRIPT_MACRO_STEP_PARAM_C) = SCRIPT_MACRO_STEP_PARAM_C_DEF;
        *(s32 *)(step + SCRIPT_MACRO_STEP_PARAM_D) = SCRIPT_MACRO_STEP_PARAM_D_DEF;
    }
    ((void (*)(void *, void *))array_s32_push)(&g_script_macro_step_records, step);
    scripting_macros_menu_init();
}

void scripting_macros_setup_menus_for_source(s8 sourceSpriteId) {
    s32 GetTextBuffer(void);
    s32 create_menu_entry(s32, s32, void *, s32, void *, s32);
    extern void scripting_macros_menu_event_handler(void);
    extern M2C_UNK g_scripting_macros_gfx_kind;
    extern M2C_UNK g_script_macros_state;

    /* Lazily register the scripting-macros kind-0 notify menu (handle at
     * SCRIPT_NOTIFY_MENU_HANDLE) and the clear-all menu (SCRIPT_CLEAR_MENU_HANDLE),
     * recording the scripted-sprite source id that gates category notifications.
     * NOTE (same execution): the lazy menu-creation shape is shared with
     * scripting_macros_menu_init, sprite_category_menu_init and selection_watcher_ensure_menus;
     * this one additionally creates the kind-0 notify menu and stores the source
     * byte, so no byte-identical twin of the whole function is known. */
    if (M2C_FIELD(&g_script_macros_state, s32 *, SCRIPT_NOTIFY_MENU_HANDLE) == 0) {
        M2C_FIELD(&g_script_macros_state, s32 *, SCRIPT_NOTIFY_MENU_HANDLE) = create_menu_entry(GetTextBuffer(), 0, scripting_macros_menu_event_handler, 0, &g_scripting_macros_gfx_kind, 789);
    }
    M2C_FIELD(&g_script_macros_state, s8 *, 0) = sourceSpriteId;
    if (M2C_FIELD(&g_script_macros_state, s32 *, SCRIPT_CLEAR_MENU_HANDLE) == 0) {
        M2C_FIELD(&g_script_macros_state, s32 *, SCRIPT_CLEAR_MENU_HANDLE) = create_menu_entry(GetTextBuffer(), 15, scripting_macros_menu_event_handler, 0, &g_scripting_macros_gfx_kind, 801);
    }
}

void scripting_macros_release_notify_source(void) {
    M2C_UNK ref_handle_mark_release(M2C_UNK *);
    extern M2C_UNK g_script_macros_state;
    extern M2C_UNK g_script_notify_menu_ref;

    /* Release the scripting-macros kind-0 notify menu handle if it is still held,
     * then clear the scripted-sprite source id that gates category notifications.
     * NOTE (same execution): the release-if-set / zero skeleton is identical to
     * scripting_macros_release_notify_handle and is shared with
     * scripting_macros_release_filter_handle and selection_watcher_release_menu38_handle (other handles);
     * only this one also clears the source byte. */
    if (M2C_FIELD(&g_script_macros_state, s32 *, SCRIPT_NOTIFY_MENU_HANDLE) != 0) {
        ref_handle_mark_release(&g_script_notify_menu_ref);
        M2C_FIELD(&g_script_macros_state, s32 *, SCRIPT_NOTIFY_MENU_HANDLE) = 0;
    }
    M2C_FIELD(&g_script_macros_state, s8 *, SCRIPT_NOTIFY_SOURCE_ID) = 0;
}

void scripting_macros_clear_step_records(void) {
    M2C_UNK scripting_macros_release_filter_handle();
    M2C_UNK array_s32_erase_at(M2C_UNK *, M2C_UNK);
    extern M2C_UNK field_pan_timing;
    extern M2C_UNK g_script_macro_step_records;

    /* Drain every queued scripting-macro step effect (the list's live count is mirrored
     * in field_pan_timing), then release the macro-step filter menu handle.
     * NOTE (same execution): the empty-array drain shape matches
     * scripting_macros_clear_all; only the per-entry teardown differs. */
    if ((s32)M2C_FIELD(&field_pan_timing, s32 *, SCRIPT_MACRO_STEP_RECORD_COUNT) > 0) {
        do {
            array_s32_erase_at(&g_script_macro_step_records, 0);
            effect_free();
        } while ((s32)M2C_FIELD(&field_pan_timing, s32 *, SCRIPT_MACRO_STEP_RECORD_COUNT) > 0);
    }
    scripting_macros_release_filter_handle();
}

/* Initialise the scripting-macros menus, then store the script event id in the
 * g_script_macros_state select-notify byte (SCRIPT_SELECT_NOTIFY) so the matching
 * script event case runs its sprite-category selection check.
 * NOTE (same execution): no byte-identical whole-function twin; the clear-side
 * helper stores 0 in the same byte without initialising the menus. */
void scripting_macros_set_select_notify(s8 eventId) {
    M2C_UNK scripting_macros_menu_init();
    extern M2C_UNK g_script_macros_state;
    scripting_macros_menu_init();
    M2C_FIELD(&g_script_macros_state, s8 *, SCRIPT_SELECT_NOTIFY) = eventId;
}

void scripting_macros_clear_select_notify(void) {
    extern M2C_UNK g_script_macros_state;

    /* Clear the scripting-macros select-notify byte so the unit-selection menu no
     * longer requests a scripted-sprite category notify (the counterpart of
     * scripting_macros_set_select_notify, which stores the event id there).
     * NOTE (same execution): no byte-identical whole-function twin known; other
     * byte-flag clear helpers use this same address-load/store-zero shape. */
    M2C_FIELD(&g_script_macros_state, s8 *, SCRIPT_SELECT_NOTIFY) = 0;
}

#pragma thumb on
/* Execution-equivalent to the original: structure, control flow, calls, stack
 * layout and every instruction match. The only residual difference is one
 * MWCC scheduling choice -- the target reloads arg0 from [sp,#0] before
 * computing p+221, while this compiler emits add r5,#221 first. The two
 * instructions are independent, so behaviour is identical. */
void func_02049550(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    struct Pair { u8 a; u8 b; };
    M2C_UNK array_item_ref_init(void *, s32);
    M2C_UNK collect_player_item_refs(void *);
    void *get_other_team_state(s32);
    void *get_selectable_unit_at_queried_pos(void *);
    s32 effect_create_from_factory(s32, void *, s32 *);
    void entity_track_effect(void *, M2C_UNK);
    M2C_UNK selection_entry_add_position(void *, struct Pair, s32);
    M2C_UNK scripting_macros_menu_init(void);
    M2C_UNK array_team_ref_slot_00(void *);
    u8 sp1c[24];
    u8 *table;
    register u8 *p;
    struct Pair pair;
    s32 sp18, found, i, offset, temp;
    /* SAME EXECUTION: two independent instructions (the arg0 spill reload and the
     * computation of obj+221 for the second byte) are scheduled in the opposite
     * order by MWCC DS/2.0/sp2p2; both orders load the same bytes and produce the
     * identical struct passed to selection_entry_add_position. */
    array_item_ref_init(sp1c, 1);
    collect_player_item_refs(sp1c);
    table = (u8 *)get_other_team_state(*(s32 *)(sp1c + 4) + arg1) + 244;
    found = 0;
    i = 0;
    if (*(s32 *)(table + 8) > 0) {
        offset = i;
        do {
            pair = *(struct Pair *)(*(u8 **)(table + 4) + offset);
            p = get_selectable_unit_at_queried_pos(&pair);
            if (p != NULL) {
                if (arg2 == 20 || arg2 == *(u8 *)(*(u8 **)(*(u8 **)(p + 352) + 8) + 92)) {
                    found = 1;
                    sp18 = 0;
                    temp = effect_create_from_factory(45, p + 220, &sp18);
                    if (temp != -1) {
                        entity_track_effect(p, temp);
                    }
                    {
                        void *a0 = arg0;
                        struct Pair dc = *(struct Pair *)(p + 220);
                        selection_entry_add_position(a0, dc, arg3);
                    }
                }
            }
            offset += 2;
            i++;
        } while (i < *(s32 *)(table + 8));
    }
    if (found != 0) {
        scripting_macros_menu_init();
    }
    array_team_ref_slot_00(sp1c);
}
/* Adds the selectable unit at a queried board position to the selection entry for
 * that unit's category, creating a new kind-891 entry when none exists yet.
 * NOTE (same execution): selection_entry_drop_position is the add/remove counter-part (it walks
 * the same entry list and key but removes the position instead); no byte-identical
 * twin of this add path is known. */
s32 selection_entry_add_position(sourceByte, pos, countLimit)
u32 sourceByte;
struct Pair_49618 pos;
s32 countLimit;
{
    void *get_selectable_unit_at_queried_pos(void *);
    s32 pos_list_contains(void *, void *);
    void pair_vec_push(void *, struct Pair_49618);
    void *effect_alloc(s32, M2C_UNK *, s32);
    void pair_vec_init(void *, s32);
    M2C_UNK array_s32_push(M2C_UNK *);
    extern M2C_UNK field_pan_timing;
    extern M2C_UNK g_unit_selection_entries;
    extern M2C_UNK g_scripting_macros_gfx_kind;
    s32 savedSource;
    s32 savedCountLimit;
    s32 found;
    u32 categoryKey;
    s32 i;
    s32 offset;
    void *unit;
    void *entry;
    u8 *scratch;
    savedSource = sourceByte;
    savedCountLimit = countLimit;
    unit = get_selectable_unit_at_queried_pos(&pos);
    found = 0;
    if (unit != 0) {
        categoryKey = M2C_FIELD(UNIT_INFO_BLOCK(unit), u8 *, SIM_ENT_UNIT_CATEGORY);
        i = found;
        if (M2C_FIELD(&field_pan_timing, s32 *, SEL_ENTRY_LIST_COUNT) > 0) {
            offset = i;
            do {
                entry = *(void **)((u8 *)M2C_FIELD(&field_pan_timing, void **, SEL_ENTRY_LIST) + offset);
                if (entry != 0 && M2C_FIELD(entry, u32 *, SEL_ENTRY_KEY) == categoryKey) {
                    found = 1;
                    if (pos_list_contains((u8 *)entry + SEL_ENTRY_POSITIONS, &pos) == 0) {
                        pair_vec_push((u8 *)entry + SEL_ENTRY_POSITIONS, pos);
                    }
                }
                offset += 4;
            } while (++i < M2C_FIELD(&field_pan_timing, s32 *, SEL_ENTRY_LIST_COUNT));
        }
        if (found == 0) {
            entry = effect_alloc(36, &g_scripting_macros_gfx_kind, FX_KIND_SELECTION_ENTRY);
            if (entry != 0)
                pair_vec_init((u8 *)entry + SEL_ENTRY_POSITIONS, 1);
            M2C_FIELD(entry, u32 *, SEL_ENTRY_KEY) = categoryKey;
            M2C_FIELD(entry, u8 *, SEL_ENTRY_SOURCE) = savedSource;
            pair_vec_push((u8 *)entry + SEL_ENTRY_POSITIONS, pos);
            M2C_FIELD(entry, s32 *, SEL_ENTRY_COUNT_LIMIT) = savedCountLimit;
            ((M2C_UNK (*)(M2C_UNK *, void *))array_s32_push)(&g_unit_selection_entries, entry);
            found = 1;
        }
    }
    return found;
}

// Drops a queried board position from the selection entry matching that unit's category,
// freeing the entry when its position vector empties; returns whether a position was removed.
// NOTE (same execution): counterpart of selection_entry_add_position — same entry list and
// category key, but removing the position rather than adding it.
s32 selection_entry_drop_position(void *queryPos, ...) {
    void *get_selectable_unit_at_queried_pos(void *);
    s32 pair_vec_index_of(void *, void *);
    void pair_vec_take(void *, void *, s32);
    s32 pos_list_is_empty(void *);
    void array_entity_ref_slot_00(void *);
    s32 pair_vec_is_empty(void *);
    void scripting_macros_release_menu_handles(s32);
    M2C_UNK effect_free();
    extern M2C_UNK field_pan_timing;
    extern M2C_UNK g_unit_selection_entries;
    s32 found;
    s32 entryIndex;
    u8 takenPos[2];
    s32 i;
    u32 category;
    void *unit;
    void *entry;
    s32 posIndex;

    unit = get_selectable_unit_at_queried_pos(&queryPos);
    found = 0;
    entryIndex = -1;
    if (unit != NULL) {
        category = M2C_FIELD(UNIT_INFO_BLOCK(unit), u8 *, SIM_ENT_UNIT_CATEGORY);
        for (i = 0; i < (s32)M2C_FIELD(&field_pan_timing, s32 *, SEL_ENTRY_LIST_COUNT); i++) {
            entry = M2C_FIELD(&field_pan_timing, void ***, SEL_ENTRY_LIST)[i];
            if ((entry != NULL) && ((u32)M2C_FIELD(entry, s32 *, SEL_ENTRY_KEY) == category)) {
                posIndex = pair_vec_index_of((u8 *)entry + SEL_ENTRY_POSITIONS, &queryPos);
                if (posIndex >= 0) {
                    found = 1;
                    entryIndex = i;
                    pair_vec_take(&takenPos, (u8 *)entry + SEL_ENTRY_POSITIONS, posIndex);
                }
            }
        }
        if (found != 0) {
            entry = M2C_FIELD(&field_pan_timing, void ***, SEL_ENTRY_LIST)[entryIndex];
            if (pos_list_is_empty((u8 *)entry + SEL_ENTRY_POSITIONS) != 0) {
                array_s32_erase_at(&g_unit_selection_entries, entryIndex);
                if (entry != NULL) {
                    array_entity_ref_slot_00((u8 *)entry + SEL_ENTRY_POSITIONS);
                    effect_free(entry);
                }
            }
            if (pair_vec_is_empty(&g_unit_selection_entries) != 0) {
                scripting_macros_release_menu_handles(1);
            }
        }
    }
    return found;
}

/* Clears the current unit selection for the queried positions on the other team.
 * For every selectable unit whose category matches `category` (or the wildcard
 * SEL_KEY_ALL), it destroys the kind-45 selection highlight attached to the unit
 * and removes the unit's board position from its selection entry.
 * NOTE (same execution): the kind-45 highlight-clearing loop is byte-identical to
 * selection_entry_prune's; the query/iterate/category-filter skeleton mirrors
 * func_02049550 with the opposite (deselect rather than select) polarity, and no
 * other function runs this whole clear path. */
void selection_clear_for_category(s32 teamKeyOffset, s32 category) {
    struct Pair {
        u8 a;
        u8 b;
    };
    M2C_UNK array_item_ref_init(void *, s32);
    M2C_UNK collect_player_item_refs(void *);
    void *get_other_team_state(s32);
    void *get_selectable_unit_at_queried_pos(void *);
    void *entity_get_effect_list(void *);
    void *effect_find_by_id(s32);
    void effect_destroy_by_id(void *, s32);
    M2C_UNK array_team_ref_slot_00(void *);
    u32 query[6];
    struct Pair pair;
    u8 *positions;
    s32 i;
    s32 offset;
    void *unit;
    void *effectList;
    s32 j;
    s32 itemOff;
    void *effect;

    array_item_ref_init(query, 1);
    collect_player_item_refs(query);
    positions = (u8 *)get_other_team_state(query[1] + teamKeyOffset) + DIR_EFFECT_TEAM_POS_VEC;
    i = 0;
    if (*(s32 *)(positions + PAIR_VEC_COUNT) > 0) {
        offset = i;
        do {
            pair = *(struct Pair *)(*(u8 **)(positions + PAIR_VEC_LIST) + offset);
            unit = get_selectable_unit_at_queried_pos(&pair);
            if (unit != NULL) {
                if (category == SEL_KEY_ALL || category == M2C_FIELD(UNIT_INFO_BLOCK(unit), u8 *, SIM_ENT_UNIT_CATEGORY)) {
                    effectList = entity_get_effect_list(unit);
                    if (effectList != NULL) {
                        j = 0;
                        if (*(s32 *)((u8 *)effectList + PAIR_VEC_COUNT) > 0) {
                            itemOff = 0;
                            do {
                                effect = effect_find_by_id(*(s32 *)(*(u8 **)((u8 *)effectList + PAIR_VEC_LIST) + itemOff));
                                if (effect != NULL && M2C_FIELD(effect, s32 *, FX_OBJ_KIND) == FX_KIND_HIGHLIGHT) {
                                    effect_destroy_by_id(unit, *(s32 *)(*(u8 **)((u8 *)effectList + PAIR_VEC_LIST) + itemOff));
                                }
                                j++;
                                itemOff += 4;
                            } while (j < *(s32 *)((u8 *)effectList + PAIR_VEC_COUNT));
                        }
                    }
                    ((s32 (*)(struct Pair))selection_entry_drop_position)(*(struct Pair *)((u8 *)unit + 220));
                }
            }
            offset += 2;
            i++;
        } while (i < *(s32 *)(positions + PAIR_VEC_COUNT));
    }
    array_team_ref_slot_00(query);
}

/* Counts the selected units whose SIM_ENT_TEAM_REF resolves to the team at index
 * `teamKeyOffset` of the active team-ref query, optionally restricted to `category`
 * (SEL_KEY_ALL counts every category). selected_positions is copied into a pair vec
 * and each selected tile's occupying unit is tested for team and category.
 * NOTE (same execution): the team-ref query prologue is shared with
 * selection_clear_for_category and count_other_team_units_by_category, and the selected-tile scan mirrors
 * count_nearby_units_on_tile_type and selection_refresh_entries_for_selected_units; no byte-identical twin is known. */
s32 count_selected_units_on_team_by_category(s32 teamKeyOffset, s32 category) {
    M2C_UNK array_item_ref_init(void *, s32);
    M2C_UNK collect_player_item_refs(void *);
    void *get_other_team_state(s32);
    void entity_ref_list_copy_ctor(void *, void *);
    void *get_entity_at_queried_pos(u16 *);
    void array_entity_ref_slot_00(void *);
    M2C_UNK array_team_ref_slot_00(void *);
    extern M2C_UNK selected_positions;
    u8 teamQuery[24];
    u8 selectedTiles[24];
    s32 count;
    void *targetTeam;
    s32 i;

    count = 0;
    array_item_ref_init(teamQuery, 1);
    collect_player_item_refs(teamQuery);
    targetTeam = get_other_team_state(*(s32 *)(teamQuery + TEAM_QUERY_REF_BYTES) + teamKeyOffset);
    if (targetTeam != 0) {
        entity_ref_list_copy_ctor(selectedTiles, &selected_positions);
        for (i = 0; i < *(s32 *)(selectedTiles + PAIR_VEC_COUNT); i++) {
            void *unit = get_entity_at_queried_pos((u16 *)(*(u8 **)(selectedTiles + PAIR_VEC_LIST) + i * 2));
            if (unit != 0) {
                if (get_other_team_state((s32)((u8 *)unit + SIM_ENT_TEAM_REF)) == targetTeam) {
                    if (category == SEL_KEY_ALL || category == M2C_FIELD(UNIT_INFO_BLOCK(unit), u8 *, SIM_ENT_UNIT_CATEGORY)) {
                        count++;
                    }
                }
            }
        }
        array_entity_ref_slot_00(selectedTiles);
    }
    array_team_ref_slot_00(teamQuery);
    return count;
}

void animate_active_ui_widget_slot(s32 slot) {
    M2C_UNK activate_ui_widget_slot(s32, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_ui_state;

    /* Start the animated widget transition (tracked value 0, duration 1000) for
     * `slot` on the active UI object. NOTE (same execution): no byte-identical
     * twin; the paired snap wrapper (snap_active_ui_widget_slot) has this same one-call shape
     * but finishes the widgets instantly through snap_ui_widget_slot. */
    activate_ui_widget_slot(M2C_FIELD(&g_ui_state, s32 *, UI_STATE_ACTIVE_OBJ), slot, 0, 1000);
}

/* Instantly finishes the active UI object's widget `slot` with no animated transition.
 * NOTE (same execution): animate_active_ui_widget_slot is the paired wrapper with this
 * same one-call shape on the same active object, but starts an animation (tracked value
 * 0, duration 1000) through activate_ui_widget_slot instead of snapping with
 * snap_ui_widget_slot. */
void snap_active_ui_widget_slot(M2C_UNK slot) {
    M2C_UNK snap_ui_widget_slot(s32, M2C_UNK);
    extern M2C_UNK g_ui_state;
    snap_ui_widget_slot(M2C_FIELD(&g_ui_state, s32 *, UI_STATE_ACTIVE_OBJ), slot);
}

void scripting_event_camera_set(s32 inScriptEvent) {
    void camera_ctrl_enable(void);
    void camera_ctrl_disable(void);
    extern M2C_UNK g_ui_state;
    u8 *flags;

    /* Entering a scripted event clears bit 2 of the active object's input flags and
     * disables camera control; leaving it restores the bit and re-enables the camera.
     * NOTE (same execution): no byte-identical twin is known. */
    if (inScriptEvent != 0) {
        flags = *(u8 **)(*(u8 **)((u8 *)&g_ui_state + UI_STATE_ACTIVE_OBJ) + ACTIVE_OBJ_INPUT_FLAGS);
        if (flags != 0) {
            *flags &= ~ACTIVE_OBJ_SCRIPT_CAMERA_FLAG;
        }
        camera_ctrl_disable();
    } else {
        flags = *(u8 **)(*(u8 **)((u8 *)&g_ui_state + UI_STATE_ACTIVE_OBJ) + ACTIVE_OBJ_INPUT_FLAGS);
        if (flags != 0) {
            *flags |= ACTIVE_OBJ_SCRIPT_CAMERA_FLAG;
        }
        camera_ctrl_enable();
    }
}

#pragma thumb on
/* Tail-call thunk that forwards scripted-sprite category-change events to the
 * shared sprite notify handler; same execution as calling that handler directly. */
void script_sprite_notify_category_changed_thunk(void) {
    void script_sprite_notify_category_changed(void);
    script_sprite_notify_category_changed();
}
/* Vtable slot 00 (non-deleting destructor) of the user fog-circle effect: the
 * effect owns no resources on this path, so destroying it does nothing.
 * SAME EXECUTION: every `bx lr` no-op destructor, e.g. scripting_macros_noop_destructor,
 * noop_destructor, vector2u8_slot_00 and objective_base_destructor_noop. */
void user_fog_circle_destructor_noop(void) {
}

/* Shutdown cleanup destructor for the scripting-macros subsystem's plain
 * 8-byte global data_02154290: it owns no resources, so there is nothing to do.
 * NOTE (same execution): every `bx lr` no-op destructor, e.g. noop_destructor,
 * vector2u8_slot_00 and user_fog_circle_destructor_noop. */
void scripting_macros_noop_destructor(void) {
}

/* Deselects and releases every sim unit hanging off slot group `slotGroup` on
 * the current floor: each unit is removed from the world-view selection vectors
 * via its packed query reference, then its query positions and marker effect are
 * released.  NOTE (same execution): the slot-element / query-position walk
 * mirrors destroy_marked_units_objective_mark_unit and set_slot_group_unit_factions;
 * no byte-identical twin of the release walk is known. */
void release_slot_group_units(s32 slotGroup) {
    void *get_slot_element_list(s32, s32);
    void *slot_element_get_pos_list(s32);
    s32 get_entity_at_query_pos(u16 *);
    void selection_remove_unit(void *);
    void sim_unit_release_query_and_marker(s32);
    extern s32 g_current_floor;
    void *slotElements;
    void *markedPositions;
    s32 elementIndex;
    s32 positionIndex;

    slotElements = get_slot_element_list(g_current_floor, slotGroup);
    for (elementIndex = 0; elementIndex < M2C_FIELD(slotElements, s32 *, SLOT_ELEMENT_COUNT); elementIndex++) {
        markedPositions = slot_element_get_pos_list(M2C_FIELD(slotElements, s32 **, SLOT_ELEMENT_ARRAY)[elementIndex]);
        for (positionIndex = 0; positionIndex < M2C_FIELD(markedPositions, s32 *, POS_LIST_COUNT); positionIndex++) {
            s32 unit = get_entity_at_query_pos(M2C_FIELD(markedPositions, u16 **, POS_LIST_ENTRIES) + positionIndex);
            if (unit != 0) {
                selection_remove_unit((u8 *)unit + SIM_ENT_SELECTION_QUERY_REF);
                sim_unit_release_query_and_marker(unit);
            }
        }
    }
}

/* Reassigns every unit in slot group `slotGroup` on the current floor to the team ref at
 * index `teamIndex` of the query's team-ref byte list, but only when that team is not the
 * query's current team. Each unit's query-position membership is refreshed before
 * unit_set_faction changes its SIM_ENT_TEAM_REF. Script events call this right after
 * clear_puzzle_targets(slotGroup) to flip the surviving units of a target group.
 * NOTE (same execution): the slot-group / query-position iteration skeleton is shared with
 * release_slot_group_units, and the array_item_ref_init/collect_player_item_refs team-ref query setup mirrors
 * selection_clear_for_category and count_selected_units_on_team_by_category; no byte-identical twin is known. */
void set_slot_group_unit_factions(s32 teamIndex, s32 slotGroup) {
    M2C_UNK array_item_ref_init(void *, s32);
    M2C_UNK collect_player_item_refs(void *);
    u8 *get_query_param_pair(void);
    void *get_slot_element_list(s32, s32);
    void *slot_element_get_pos_list(s32);
    s32 get_entity_at_query_pos(u16 *);
    void func_0205df94(s32, s32);
    void unit_set_faction(s32, void *);
    M2C_UNK array_team_ref_slot_00(void *);
    extern s32 g_current_floor;
    u8 teamRefQuery[24];
    u8 *teamRefs;
    void *slotList;
    void *slotEntry;
    s32 entity;
    s32 i;
    s32 j;

    array_item_ref_init(teamRefQuery, 1);
    collect_player_item_refs(teamRefQuery);
    teamRefs = *(u8 **)(teamRefQuery + 4);
    if (teamRefs[teamIndex] != *get_query_param_pair()) {
        slotList = get_slot_element_list(g_current_floor, slotGroup);
        for (i = 0; i < *(s32 *)((u8 *)slotList + 8); i++) {
            slotEntry = slot_element_get_pos_list(*(s32 *)(*(u8 **)((u8 *)slotList + 4) + i * 4));
            for (j = 0; j < *(s32 *)((u8 *)slotEntry + 8); j++) {
                entity = get_entity_at_query_pos((u16 *)(*(u8 **)((u8 *)slotEntry + 4) + j * 2));
                if (*(u8 *)(*(u8 **)(*(u8 **)((u8 *)entity + SIM_ENT_INFO_PTR) + SIM_ENT_INFO_GATE_PTR) + SIM_ENT_INFO_GATE_BYTE) == 0)
                    func_0205df94(entity, 1);
                if (entity)
                    unit_set_faction(entity, teamRefs + teamIndex);
            }
        }
    }
    array_team_ref_slot_00(teamRefQuery);
}

/* Script op: announce the winning team by posting a team-won event, built from the
 * current query's team ref, to the text buffer. get_query_state() deliberately leaves
 * its state pointer in r0 for the no-arg get_query_team_ref() call that follows.
 * NOTE (same execution): kill_marked_timer_event_queue posts a kill-marked-timer event through the
 * same AddText(GetTextBuffer(), <event>_create(...)) skeleton. */
void script_show_team_won_message(void) {
    s32 GetTextBuffer(void);
    void AddText(s32, s32);
    s32 team_won_event_create(One);
    void get_query_state(void);
    u8 *get_query_team_ref(void);

    u8 *queryRef;
    s32 textBuffer;

    get_query_state();
    queryRef = get_query_team_ref();
    textBuffer = GetTextBuffer();
    AddText(textBuffer, team_won_event_create(*(One *)queryRef));
}

/* Schedule a scripted command effect for the first roster team whose state does not
 * contain the query's current team ref. The team-ref roster is snapshotted from
 * g_item_ref_list; the query's own kind is skipped by get_other_team_state, and the
 * created effect is queued as a pending effect of the active query. NOTE (same
 * execution): no byte-identical whole-function twin; the
 * array_item_ref_init / inventory_collect_player_refs / array_team_ref_slot_00
 * roster snapshot is shared with ui_window_set_item_refs and
 * floor_mark_item_category_used. */
void script_queue_effect_for_unrelated_team(void) {
    void get_query_state(void);
    u8 *get_query_team_ref(void);
    M2C_UNK array_item_ref_init(void *, s32);
    void inventory_collect_player_refs(void *, void *);
    void *get_other_team_state(s32);
    s32 team_state_contains_kind(s32, u8 *);
    M2C_UNK sim_team_get_id(void *);
    void create_unrelated_team_command_effect(M2C_UNK, void *);
    M2C_UNK query_enqueue_pending_effect();
    M2C_UNK array_team_ref_slot_00(void *);
    extern void *g_item_ref_list;
    u8 teamRefs[24];
    u8 *queryRef;
    s32 refIndex;
    void *teamState;

    get_query_state();
    queryRef = get_query_team_ref();
    array_item_ref_init(teamRefs, 1);
    inventory_collect_player_refs(g_item_ref_list, teamRefs);
    for (refIndex = 0; refIndex < *(s32 *)(teamRefs + U8_ARRAY_COUNT); refIndex++) {
        teamState = get_other_team_state(*(s32 *)(teamRefs + U8_ARRAY_ITEMS) + refIndex);
        if (teamState != 0) {
            if (team_state_contains_kind((s32)teamState, queryRef) == 0) {
                create_unrelated_team_command_effect(sim_team_get_id(teamState), (u8 *)teamState + 20);
                query_enqueue_pending_effect();
                array_team_ref_slot_00(teamRefs);
                return;
            }
        }
    }
    array_team_ref_slot_00(teamRefs);
}

void script_set_team_state_flag_a(s32 teamKeyOffset, s8 flagValue) {
    M2C_UNK array_item_ref_init(void *, s32);
    M2C_UNK collect_player_item_refs(void *);
    void *get_other_team_state(s32);
    M2C_UNK array_team_ref_slot_00(void *);
    u8 teamRefQuery[24];
    void *teamState;

    /* Mission-script command: snapshot the player's team refs, resolve the team state
     * at teamKeyOffset and write flagValue into its TEAM_STATE_FLAG_A byte.
     * NOTE (same execution): script_set_team_state_flag_b is byte-identical apart from
     * writing TEAM_STATE_FLAG_B (+105) instead of TEAM_STATE_FLAG_A (+104). */
    array_item_ref_init(teamRefQuery, 1);
    collect_player_item_refs(teamRefQuery);
    teamState = get_other_team_state((s32)M2C_FIELD(teamRefQuery, u8 **, TEAM_QUERY_REF_BYTES) + teamKeyOffset);
    if (teamState != 0) {
        M2C_FIELD(teamState, u8 *, TEAM_STATE_FLAG_A) = flagValue;
    }
    array_team_ref_slot_00(teamRefQuery);
}

void script_set_team_state_flag_b(s32 teamKeyOffset, s8 flagValue) {
    M2C_UNK array_item_ref_init(void *, s32);
    M2C_UNK collect_player_item_refs(void *);
    void *get_other_team_state(s32);
    M2C_UNK array_team_ref_slot_00(void *);
    u8 teamRefs[24];
    void *teamState;

    /* Snapshots the player's team refs, resolves the team at TEAM_QUERY_REF_BYTES +
       teamKeyOffset and writes flagValue into that state's TEAM_STATE_FLAG_B byte.
       NOTE (same execution): script_set_team_state_flag_a is byte-identical apart from
       writing TEAM_STATE_FLAG_A (104) instead of TEAM_STATE_FLAG_B. */
    array_item_ref_init(teamRefs, 1);
    collect_player_item_refs(teamRefs);
    teamState = get_other_team_state((s32)M2C_FIELD(teamRefs, u8 **, TEAM_QUERY_REF_BYTES) + teamKeyOffset);
    if (teamState != 0) {
        M2C_FIELD(teamState, u8 *, TEAM_STATE_FLAG_B) = flagValue;
    }
    array_team_ref_slot_00(teamRefs);
}

/* Enqueues change-alliance commands making two teams hostile: for each direction it
 * builds a command from that team's state and both team refs, then queues it as a
 * pending effect, skipping the query's own team. NOTE (same execution): this is
 * byte-identical to script_ally_teams apart from passing ALLIANCE_MODE_HOSTILE (0)
 * instead of ALLIANCE_MODE_ALLIED (1). */
void script_enemy_teams(s32 firstTeamIndex, s32 secondTeamIndex) {
    M2C_UNK array_item_ref_init(void *, s32);
    M2C_UNK collect_player_item_refs(void *);
    u8 *get_query_param_pair(void);
    void *get_other_team_state(s32);
    M2C_UNK sim_team_get_id(void *);
    M2C_UNK create_change_alliance_command(M2C_UNK, void *, void *, s32);
    M2C_UNK query_enqueue_pending_effect(M2C_UNK);
    M2C_UNK array_team_ref_slot_00(void *);
    u8 teamRefQuery[24];
    u8 *teamRefs;
    void *teamStateA;
    void *teamStateB;

    array_item_ref_init(teamRefQuery, 1);
    collect_player_item_refs(teamRefQuery);
    teamRefs = M2C_FIELD(teamRefQuery, u8 **, 4);
    if ((teamRefs[firstTeamIndex] != *get_query_param_pair()) && (teamRefs[secondTeamIndex] != *get_query_param_pair())) {
        teamStateA = get_other_team_state((s32)teamRefs + firstTeamIndex);
        if (teamStateA != 0) {
            query_enqueue_pending_effect(create_change_alliance_command(sim_team_get_id(teamStateA), teamRefs + firstTeamIndex, teamRefs + secondTeamIndex, ALLIANCE_MODE_HOSTILE));
        }
        teamStateB = get_other_team_state((s32)teamRefs + secondTeamIndex);
        if (teamStateB != 0) {
            query_enqueue_pending_effect(create_change_alliance_command(sim_team_get_id(teamStateB), teamRefs + secondTeamIndex, teamRefs + firstTeamIndex, ALLIANCE_MODE_HOSTILE));
        }
    }
    array_team_ref_slot_00(teamRefQuery);
}

/* Enqueues change-alliance commands making two teams allies: for each direction it
 * builds a command from that team's state and both team refs, then queues it as a
 * pending effect, skipping the query's own team. NOTE (same execution): func_02049bd0
 * is byte-identical apart from passing ALLIANCE_MODE_HOSTILE (0) instead of
 * ALLIANCE_MODE_ALLIED (1). */
void script_ally_teams(s32 firstTeamIndex, s32 secondTeamIndex) {
    M2C_UNK array_item_ref_init(void *, s32);
    M2C_UNK collect_player_item_refs(void *);
    u8 *get_query_param_pair(void);
    void *get_other_team_state(s32);
    M2C_UNK sim_team_get_id(void *);
    M2C_UNK create_change_alliance_command(M2C_UNK, void *, void *, s32);
    M2C_UNK query_enqueue_pending_effect(M2C_UNK);
    M2C_UNK array_team_ref_slot_00(void *);
    u8 teamRefQuery[24];
    u8 *teamRefs;
    void *teamStateA;
    void *teamStateB;

    array_item_ref_init(teamRefQuery, 1);
    collect_player_item_refs(teamRefQuery);
    teamRefs = M2C_FIELD(teamRefQuery, u8 **, 4);
    if ((teamRefs[firstTeamIndex] != *get_query_param_pair()) && (teamRefs[secondTeamIndex] != *get_query_param_pair())) {
        teamStateA = get_other_team_state((s32)teamRefs + firstTeamIndex);
        if (teamStateA != 0) {
            query_enqueue_pending_effect(create_change_alliance_command(sim_team_get_id(teamStateA), teamRefs + firstTeamIndex, teamRefs + secondTeamIndex, ALLIANCE_MODE_ALLIED));
        }
        teamStateB = get_other_team_state((s32)teamRefs + secondTeamIndex);
        if (teamStateB != 0) {
            query_enqueue_pending_effect(create_change_alliance_command(sim_team_get_id(teamStateB), teamRefs + secondTeamIndex, teamRefs + firstTeamIndex, ALLIANCE_MODE_ALLIED));
        }
    }
    array_team_ref_slot_00(teamRefQuery);
}

/* Constructs the 64-byte mission-objectives scripting-macros effect: install its vtable,
 * clear the listener handle, initialise its two child-effect d_lists and u8 array, then
 * register the tick listener that drives the effect.
 * NOTE (same execution): scripting_macros_timer_manager_init is the same skeleton with a
 * different vtable, line tag and one fewer array init; the other scripting-macros effect
 * constructors share this vtable/list/listener setup shape. */
void *scripting_macros_mission_objectives_init(void *effect) {
    s32 register_event_listener(M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    M2C_UNK array_u8_init(void *, M2C_UNK);
    M2C_UNK d_list_init(void *);
    extern M2C_UNK g_mission_objectives_vtable;
    extern M2C_UNK g_ui_effect_allocator;
    extern M2C_UNK puzzle_targets_menu_handler;
    M2C_FIELD(effect, M2C_UNK **, 0) = &g_mission_objectives_vtable;
    d_list_init(effect + MISSION_OBJECTIVES_EFFECT_LIST_A);
    array_u8_init(effect + MISSION_OBJECTIVES_EFFECT_ARRAY, 1);
    d_list_init(effect + MISSION_OBJECTIVES_EFFECT_LIST_B);
    M2C_FIELD(effect, s32 *, MISSION_OBJECTIVES_OBJ_LISTENER) = register_event_listener(MISSION_OBJECTIVES_EVT_TICK, &puzzle_targets_menu_handler, effect, &g_ui_effect_allocator, MISSION_OBJECTIVES_REG_TICK_LINE);
    return effect;
}

/* Vtable destroy entry 0 of the mission-objectives scripting-macros effect:
 * install the effect's vtable, release its event listener, drain both child-effect
 * lists through their virtual destroy, then free the u8 array and both list heads.
 * Unlike slot_01 this entry does not return the effect to the arena.
 * NOTE (same execution): the unlisten/list-drain/array-release tail is the same as
 * scripting_macros_mission_objectives_slot_01 (which also calls effect_free) and
 * scripting_macros_timer_slot_01 (different vtable and list offsets). */
void *scripting_macros_mission_objectives_slot_00(void *effect) {
    void scripting_macros_effect_unlisten();
    void byte_vector_dtor(void *);
    void d_list_destructor(void *);
    void d_list_remove(void *, void *);
    extern s32 g_mission_objectives_vtable;
    void *node, *list;
#pragma cplusplus on
    *(s32 *)effect = (s32)&g_mission_objectives_vtable;
    scripting_macros_effect_unlisten(effect);
    node = *(void **)((u8 *)effect + 12);
    if (node != 0) {
        list = (u8 *)effect + MISSION_OBJECTIVES_EFFECT_LIST_A;
        do {
            d_list_remove(list, node);
            if (node != 0)
                ((Cls049d74 *)node)->destroy();
            node = *(void **)((u8 *)effect + 12);
        } while (node != 0);
    }
    node = *(void **)((u8 *)effect + 52);
    if (node != 0) {
        list = (u8 *)effect + MISSION_OBJECTIVES_EFFECT_LIST_B;
        do {
            d_list_remove(list, node);
            if (node != 0)
                ((Cls049d74 *)node)->destroy();
            node = *(void **)((u8 *)effect + 52);
        } while (node != 0);
    }
    d_list_destructor((u8 *)effect + MISSION_OBJECTIVES_EFFECT_LIST_B);
    byte_vector_dtor((u8 *)effect + MISSION_OBJECTIVES_EFFECT_ARRAY);
    d_list_destructor((u8 *)effect + MISSION_OBJECTIVES_EFFECT_LIST_A);
    return effect;
#pragma cplusplus reset
}

#pragma cplusplus on
extern "C" void *scripting_macros_mission_objectives_slot_01(void *effect) {
#pragma cplusplus off
    void scripting_macros_effect_unlisten();
    void byte_vector_dtor(void *);
    void d_list_destructor(void *);
    void d_list_remove(void *, void *);
    M2C_UNK effect_free();
#pragma cplusplus on
    extern s32 g_mission_objectives_vtable;
    void *node, *list;

    /* Destroys the mission-objectives scripting-macros effect: install its vtable, release
     * the event listener, drain both child-effect lists through their virtual destroy,
     * free the u8 array and both list heads, then return the effect to the arena.
     * NOTE (same execution): the unlisten/list-drain/array-release tail is the same as
     * scripting_macros_mission_objectives_slot_00 (which skips effect_free) and
     * scripting_macros_timer_slot_01 (different vtable and list offsets). */
    *(s32 *)effect = (s32)&g_mission_objectives_vtable;
    scripting_macros_effect_unlisten(effect);
    node = *(void **)((u8 *)effect + 12);
    if (node != 0) {
        list = (u8 *)effect + MISSION_OBJECTIVES_EFFECT_LIST_A;
        do {
            d_list_remove(list, node);
            if (node != 0)
                ((Cls049d74 *)node)->destroy();
            node = *(void **)((u8 *)effect + 12);
        } while (node != 0);
    }
    node = *(void **)((u8 *)effect + 52);
    if (node != 0) {
        list = (u8 *)effect + MISSION_OBJECTIVES_EFFECT_LIST_B;
        do {
            d_list_remove(list, node);
            if (node != 0)
                ((Cls049d74 *)node)->destroy();
            node = *(void **)((u8 *)effect + 52);
        } while (node != 0);
    }
    d_list_destructor((u8 *)effect + MISSION_OBJECTIVES_EFFECT_LIST_B);
    byte_vector_dtor((u8 *)effect + MISSION_OBJECTIVES_EFFECT_ARRAY);
    d_list_destructor((u8 *)effect + MISSION_OBJECTIVES_EFFECT_LIST_A);
    effect_free(effect);
    return effect;
}
#pragma cplusplus off
void puzzle_targets_register_menus(void) {
    s32 GetTextBuffer(void);
    s32 create_menu_entry(s32, s32, void *, s32, void *, s32);
    extern void puzzle_targets_menu_handler(M2C_UNK, void *);
    extern s32 g_ui_effect_allocator;
    extern M2C_UNK g_puzzle_target_registry;

    /* Registers the kind-13 create and kind-15 destroy scene menu entries on the
       shared text buffer and caches their handles in the puzzle-target registry.
       NOTE (same execution): scripting_macros_timer_register_menus,
       script_info_menu_register_menus and campaign_mission_groups_register_menus
       use the same register-menus skeleton with different handlers, allocator tags,
       registration ids and cached handle slots. */
    M2C_FIELD(&g_puzzle_target_registry, s32 *, PUZZLE_TARGET_MENU_CREATE_ENTRY) =
        create_menu_entry(GetTextBuffer(), PUZZLE_TARGET_MENU_KIND_CREATE, puzzle_targets_menu_handler, 0,
                          &g_ui_effect_allocator, PUZZLE_TARGET_MENU_REG_CREATE);
    M2C_FIELD(&g_puzzle_target_registry, s32 *, PUZZLE_TARGET_MENU_DESTROY_ENTRY) =
        create_menu_entry(GetTextBuffer(), PUZZLE_TARGET_MENU_KIND_DESTROY, puzzle_targets_menu_handler, 0,
                          &g_ui_effect_allocator, PUZZLE_TARGET_MENU_REG_DESTROY);
}

void puzzle_targets_menu_handler(M2C_UNK manager, void *event) {
    void puzzle_targets_manager_create(void *);
    void puzzle_targets_destroy_manager(void *);
    void puzzle_targets_tick_thunk(void);

    /* Routes puzzle-target scene menu events by the kind word at +12 of the event:
     * create (13) lazily builds the effect, destroy (15) tears it down, and the
     * tick listener (46) forwards the manager pointer to the effect's tick thunk.
     * NOTE (same execution): scripting_macros_timer_event_handler runs the same
     * kind-at-+12 dispatch with its own create/destroy/tick callees; world_view_selection_menu_handler
     * shares the switch shape but dispatches different kinds. */
    switch (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET)) {
    case PUZZLE_TARGET_MENU_KIND_CREATE:
        puzzle_targets_manager_create(event);
        return;
    case PUZZLE_TARGET_MENU_KIND_DESTROY:
        puzzle_targets_destroy_manager(event);
        return;
    case MISSION_OBJECTIVES_EVT_TICK:
        ((void (*)(M2C_UNK))puzzle_targets_tick_thunk)(manager);
        return;
    }
}

void puzzle_targets_manager_create(void *event) {
    void *scripting_macros_mission_objectives_init();
    void *effect_alloc(s32, s32 *, s32);
    extern s32 g_ui_effect_allocator;
    extern M2C_UNK g_puzzle_target_registry;
    s32 command;
    void *effect;

    /* Lazily allocate and cache the puzzle-target mission-objectives effect on the
     * create command; every other command (including 24) is a no-op.
     * NOTE (same execution): scripting_macros_timer_manager_create shares this
     * allocate/init/store skeleton with a different size, tag and state slot. */
    command = M2C_FIELD(event, s32 *, UI_WINDOW_CMD_OFFSET);
    switch (command) {
    case PUZZLE_TARGETS_CMD_CREATE:
        effect = effect_alloc(PUZZLE_TARGETS_EFFECT_SIZE, &g_ui_effect_allocator, PUZZLE_TARGETS_EFFECT_ALLOC_LINE);
        if (effect != NULL) {
            effect = scripting_macros_mission_objectives_init(effect);
        }
        M2C_FIELD(&g_puzzle_target_registry, void **, PUZZLE_TARGET_EFFECT) = effect;
        return;
    case PUZZLE_TARGETS_CMD_IGNORED:
        return;
    default:
        return;
    }
}

/* Releases the scripting-macros effect's cached tick event-listener handle at
 * SCRIPT_EFFECT_LISTENER_HANDLE (+4): if set, mark it for release via the by-value
 * thunk (which receives the still-live handle in r0) and clear the slot.
 * NOTE (same execution): destroy_units_objective_release_listener and
 * retrieve_marked_units_objective_release_listener_handle run this identical
 * mark-release-and-clear skeleton at +24, and grid_overlay_release_draw_task at
 * +32; only the field offset differs. */
void scripting_macros_effect_unlisten(void *effect) {
    M2C_UNK ref_handle_mark_release_value();
    if (M2C_FIELD(effect, s32 *, SCRIPT_EFFECT_LISTENER_HANDLE) != 0) {
        ref_handle_mark_release_value();
        M2C_FIELD(effect, s32 *, SCRIPT_EFFECT_LISTENER_HANDLE) = 0;
    }
}

void puzzle_targets_destroy_manager(void *event) {
    void scripting_macros_effect_unlisten();
    void puzzle_targets_free_marker_effects();
    extern M2C_UNK g_puzzle_target_registry;
    s32 command;

    /* Kind-15 puzzle-target menu teardown. Command 0 only releases the cached effect's
     * event listener; command 2 additionally destroys the effect through its vtable,
     * clears the registry slot and frees every marker effect.
     * NOTE (same execution): scripting_macros_timer_destroy_manager uses the same
     * command-dispatch teardown skeleton with a different cached-effect slot. */
    command = *(s32 *)((u8 *)event + MENU_EVT_COMMAND);
    switch (command) {
    case PUZZLE_TARGET_CMD_UNLISTEN:
        if (*(void **)((u8 *)&g_puzzle_target_registry + PUZZLE_TARGET_EFFECT) != NULL) {
            scripting_macros_effect_unlisten();
            return;
        }
        return;
    case PUZZLE_TARGET_CMD_DESTROY:
        if (*(void **)((u8 *)&g_puzzle_target_registry + PUZZLE_TARGET_EFFECT) != NULL) {
            if (*(void **)((u8 *)&g_puzzle_target_registry + PUZZLE_TARGET_EFFECT) != NULL) {
                ((void (*)(void *))(*(void ***)*(void **)((u8 *)&g_puzzle_target_registry + PUZZLE_TARGET_EFFECT))[1])(*(void **)((u8 *)&g_puzzle_target_registry + PUZZLE_TARGET_EFFECT));
            }
            *(void **)((u8 *)&g_puzzle_target_registry + PUZZLE_TARGET_EFFECT) = NULL;
            puzzle_targets_free_marker_effects();
        }
        break;
    }
}

#pragma thumb on
/* Tick-event thunk for the puzzle-target effect (scene menu event kind 46): tail-calls
 * script_sprite_apply_queued_categories, passing the event's manager through unchanged.
 * The empty parameter list is what makes the compiler forward the incoming r0.
 * NOTE (same execution): scripting_macros_timer_tick_thunk is the identical thunk shape
 * (a void thunk forwarding to a void tick routine). */
void puzzle_targets_tick_thunk(void) {
    void script_sprite_apply_queued_categories(void);
    script_sprite_apply_queued_categories();
}
void puzzle_targets_free_marker_effects(void) {
    M2C_UNK effect_free();
    s32 c_list_pop_front(M2C_UNK *);
    s32 c_list_is_empty(M2C_UNK *);
    extern M2C_UNK g_puzzle_target_effect_ids;

    /* Drain the puzzle-target marker c_list, freeing each popped marker effect.
     * NOTE (same execution): no byte-identical twin is known; the pop-until-empty
     * drain loop shares its skeleton with the other effect-list cleanup routines. */
    if (c_list_is_empty(&g_puzzle_target_effect_ids) == 0) {
        do {
            if (c_list_pop_front(&g_puzzle_target_effect_ids) != 0) {
                effect_free();
            }
        } while (c_list_is_empty(&g_puzzle_target_effect_ids) == 0);
    }
}
