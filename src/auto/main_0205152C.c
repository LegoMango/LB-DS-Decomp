/* 26 functions from 0x0205152C to 0x020523A8 (main), found by ds-decomp. */
#include "common.h"
struct Pair51E { u8 a, b; };

/* For units of type 28/8, keep the selection-marker effect cached in unit+324 in sync
 * with the selected unit.  With allowCreate set and no cached effect, spawn the primary
 * and secondary markers (kinds 40/35) at the selected-unit reference and cache the new id;
 * otherwise just reposition the existing effect.  NOTE: both unit types run this same
 * execution, as do the two action-buffer branches and the create/update paths' common
 * position-write sequence. */
void sim_update_selection_marker(void *action, void *unit, s32 allowCreate) {
    void *particle_effect_find_by_id(s32);
    void *get_selected_unit(void *);
    void *entity_get_facing_vec(void *);
    void angle_cos_to_q12_degrees_thunk(void *, void *);
    void fx_negate(void *, void *);
    M2C_UNK fx_copy(s32, s32 *);
    s32 func_02029214(s32, void *, void *);
    M2C_UNK fx_vec_init();
    void sim_selection_marker_offset(void *, void *, s32);
    void fx_pos_init_from_entity(void *, void *);
    void effect_set_position_fx(s32, void *);
    void particle_effect_set_param(void *, s32, s32);
    void fx_pair_scale_f32(s32, s32, M2C_UNK);
    void vec2_add(void *, void *, void *);
    void particle_system_set_param_fx(void *, void *);

    struct Pair51E selectedRef;
    s32 derivedMain;
    s32 derivedSub;
    s32 bufValA;
    s32 scaledA;
    s32 rotatedA;
    s32 bufValB;
    s32 scaledB;
    s32 idArg;
    s32 idArg2;
    s32 bufValC;
    s32 scaledC;
    s32 rotatedC;
    s32 bufValD;
    s32 scaledD;
    s32 delayArg;
    u8 mainPos[12];
    u8 updatePos[12];
    u8 mainDstPos[12];
    u8 rotOffset[12];
    u8 subDstPos[12];
    u8 updateDstPos[12];

    s32 unitType;
    void *effect;
    void *newEffect;
    s32 newEffectId;
    void *actionBuf;
    void *selectedUnit;

    unitType = *(u16 *)(*(s32 *)(*(s32 *)((u8 *)unit + SIM_ENT_INFO_PTR) + 4) + 4);
    if (unitType != UNIT_TYPE_MARKER_A && unitType != UNIT_TYPE_MARKER_B) {
        return;
    }

    effect = particle_effect_find_by_id(*(s32 *)((u8 *)unit + SIM_ENT_MARKER_EFFECT_ID));
    selectedRef = *(struct Pair51E *)((u8 *)unit + 220);
    selectedUnit = get_selected_unit(&selectedRef);

    if (effect == NULL) {
        if (allowCreate != 0) {
            if (selectedUnit == NULL) {
                return;
            }

            effect = entity_get_facing_vec(unit); /* entity facing vector, x at +4, y at +8 */
            if (*(s32 *)((u8 *)effect + 4) >= 0) {
                bufValA = *(s32 *)((u8 *)effect + 8);
                angle_cos_to_q12_degrees_thunk(&scaledA, &bufValA);
                fx_negate(&rotatedA, &scaledA);
                fx_copy((s32)&derivedMain, &rotatedA);
            } else {
                bufValB = *(s32 *)((u8 *)effect + 8);
                angle_cos_to_q12_degrees_thunk(&scaledB, &bufValB);
                fx_copy((s32)&derivedMain, &scaledB);
            }

            idArg = derivedMain;
            newEffectId = func_02029214(MARKER_SPAWN_MAIN, &selectedRef, &idArg);
            newEffect = particle_effect_find_by_id(newEffectId);
            if (newEffect == NULL) {
                return;
            }

            fx_vec_init(mainPos);
            sim_selection_marker_offset(action, unit, (s32)mainPos);
            fx_pos_init_from_entity(mainDstPos, mainPos);
            effect_set_position_fx((s32)newEffect, mainDstPos);
            *(u16 *)((u8 *)newEffect + 80) = MARKER_KIND_MAIN;
            particle_effect_set_param(newEffect, 33, 10);
            *(s32 *)((u8 *)unit + SIM_ENT_MARKER_EFFECT_ID) = newEffectId;

            idArg2 = derivedMain;
            newEffect = particle_effect_find_by_id(func_02029214(MARKER_SPAWN_SUB, &selectedRef, &idArg2));
            if (newEffect == NULL) {
                return;
            }

            fx_pair_scale_f32((s32)rotOffset, (s32)effect, (M2C_UNK)MARKER_ROTATE_BITS);
            vec2_add(subDstPos, mainPos, rotOffset);
            effect_set_position_fx((s32)newEffect, subDstPos);
            *(u16 *)((u8 *)newEffect + 80) = MARKER_KIND_SUB;
            particle_effect_set_param(newEffect, 33, 0);
            return;
        }
    }

    if (effect != NULL) {
        fx_vec_init(updatePos);
        sim_selection_marker_offset(action, unit, (s32)updatePos);
        actionBuf = entity_get_facing_vec(unit);
        if (*(s32 *)((u8 *)actionBuf + 4) >= 0) {
            bufValC = *(s32 *)((u8 *)actionBuf + 8);
            angle_cos_to_q12_degrees_thunk(&scaledC, &bufValC);
            fx_negate(&rotatedC, &scaledC);
            fx_copy((s32)&derivedSub, &rotatedC);
        } else {
            bufValD = *(s32 *)((u8 *)actionBuf + 8);
            angle_cos_to_q12_degrees_thunk(&scaledD, &bufValD);
            fx_copy((s32)&derivedSub, &scaledD);
        }
        fx_pos_init_from_entity(updateDstPos, updatePos);
        effect_set_position_fx((s32)effect, updateDstPos);
        delayArg = derivedSub;
        particle_system_set_param_fx(effect, &delayArg);
    }
}

void effect_set_position_fx(s32 effect, void *pos) {
    M2C_UNK fx_copy(s32, s32 *);
    s32 posY;
    s32 posX;

    /* Copy the fixed-point x/y of an FxVec2 into a particle effect's auxiliary
     * position vector (PSYS_VEC2). NOTE (same execution):
     * particle_system_set_position_fx and spell_icons_effect_set_position run the
     * identical two-fx_copy sequence into their own object's position fields, and
     * effect_set_step_direct shares the shape with an extra step-count store. */
    posX = M2C_FIELD(pos, s32 *, FX_VEC_X);
    fx_copy(effect + PSYS_VEC2_X, &posX);
    posY = M2C_FIELD(pos, s32 *, FX_VEC_Y);
    fx_copy(effect + PSYS_VEC2_Y, &posY);
}

/* Scale the two Q12 components of the fx vector at src by a float scalar and
 * store the result at dst. scaleBits is the raw bit pattern of the float factor
 * (the thunk rounds it to Q12); each scaled component is written through fx_copy.
 * fx_vec_init runs with dst still in r0 and clears its first three words first.
 * NOTE (same execution): fx_pair_step_init, vec2_div and vec2_scale run the same
 * two-component loop with a divide or a pre-converted Q12 scalar. */
void fx_pair_scale_f32(s32 dst, s32 src, M2C_UNK scaleBits) {
    M2C_UNK fx_mul_f32_to_result_thunk(M2C_UNK *, s32, M2C_UNK);
    M2C_UNK fx_vec_init();
    M2C_UNK stepX;
    M2C_UNK stepY;

    fx_vec_init();
    fx_mul_f32_to_result_thunk(&stepX, src + FX_VEC2_X, scaleBits);
    fx_copy(dst + FX_VEC2_X, &stepX);
    fx_mul_f32_to_result_thunk(&stepY, src + FX_VEC2_Y, scaleBits);
    fx_copy(dst + FX_VEC2_Y, &stepY);
}

/* Group an action's SIM_ACTION_KIND into a coarse type family: kinds 0/1 are
 * family 0, kinds 2/3/4/5/7/8 are family 1, and every other kind (including the
 * unreachable kind 6) is family 2. The sibling classifiers
 * get_action_kind_family/classify_action_kind/classify_queued_action_kind read
 * the same field but use different case groupings, so they are NOT the same
 * execution as this one. */
s32 get_action_type(void *action) {
    switch (M2C_FIELD(action, u32 *, SIM_ACTION_KIND)) {
    case 0:
    case 1:
        return 0;
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
    case 8:
        return 1;
    default:
        return 2;
    }
}

void widget_action_set_kind(void *action, s32 kind) {
    M2C_UNK sim_action_advance(void *, M2C_UNK);
    s32 entity_info_has_target();
    M2C_UNK spell_source_ref_remove(s32, s32);
    s32 get_entity_at_queried_pos(s32);
    extern s32 g_spell_source_tracker;
    /* Set a pair-list widget's action kind and advance the simulation, first
     * unregistering the cached cursor ref from the spell-source tracker when an
     * entity with a target occupies it. The entity returned by the lookup stays
     * in r0 for the no-arg target test; the extra cursor-ref argument to the
     * removal call is ignored. SAME EXECUTION: widget_update's terminal branches
     * and the main_0205079C.c action dispatcher all funnel through this
     * set-kind-and-advance step. */
    if ((get_entity_at_queried_pos(action + PAIR_WIDGET_CURSOR_REF) != 0) && (entity_info_has_target() != 0)) {
        spell_source_ref_remove(g_spell_source_tracker, action + PAIR_WIDGET_CURSOR_REF);
    }
    M2C_FIELD(action, s32 *, SIM_ACTION_KIND) = kind;
    sim_action_advance(action, 0);
}

/* True when the action's query ref belongs to a unit other than the current one
 * and its embedded board descriptor still holds the empty (zero) tile. Callers
 * then resolve range through the action's own unit ref rather than a fixed tile.
 * NOTE (same execution): action_is_positioned_current_unit is the mirror-image test (current unit,
 * non-empty tile); neither predicate has a byte-identical twin. */
s32 action_is_unpositioned_other_unit(void *action) {
    s32 get_current_ref();
    s32 same_unit_ref(s32, s32);
    extern M2C_UNK empty_action_desc;
    s32 isOtherUnit;

    if (same_unit_ref(action + PAIR_WIDGET_QUERY_POS, get_current_ref()) == 0) {
        isOtherUnit = 1;
    } else {
        isOtherUnit = 0;
    }
    if ((isOtherUnit != 0) && (M2C_FIELD(action, u8 *, ACTION_OWN_POS_BASE + BOARD_POS_X) == M2C_FIELD(&empty_action_desc, u8 *, BOARD_POS_X)) && (M2C_FIELD(action, u8 *, ACTION_OWN_POS_BASE + BOARD_POS_Y) == M2C_FIELD(&empty_action_desc, u8 *, BOARD_POS_Y))) {
        return 1;
    }
    return 0;
}

/* True when the action's query ref (pair widget +24) matches the current unit
 * while its embedded board descriptor tile (+28/+4, +28/+5) is not the empty
 * (zero) tile.  NOTE (same execution): this is the mirror-image test of
 * action_is_unpositioned_other_unit (other unit, empty tile); the two predicates
 * run the same ref/empty-tile test with inverted results and share no byte-identical twin. */
s32 action_is_positioned_current_unit(void *action) {
    s32 get_current_ref();
    s32 same_unit_ref(s32, s32);
    extern M2C_UNK empty_action_desc;

    if (same_unit_ref(action + PAIR_WIDGET_QUERY_POS, get_current_ref()) != 0) {
        if (!(M2C_FIELD(action, u8 *, PAIR_WIDGET_DESC + BOARD_POS_X) == M2C_FIELD(&empty_action_desc, u8 *, BOARD_POS_X) &&
              M2C_FIELD(action, u8 *, PAIR_WIDGET_DESC + BOARD_POS_Y) == M2C_FIELD(&empty_action_desc, u8 *, BOARD_POS_Y))) {
            return 1;
        }
    }
    return 0;
}

/* Check whether `target` is a valid attack target for `action`: an unpositioned
 * other unit uses the follow-mode can_actor_attack_ref check, everything else
 * uses the fixed-position min/max range test. The selected callee's result is
 * left in r0 for callers, which treat this as a boolean predicate.
 * NOTE (same execution): no byte-identical twin; this is the fixed-action
 * counterpart of sim_attack_is_target_in_range's mode dispatch, and its two
 * branches are sim_attack_follow_target_check and
 * sim_attack_is_target_in_range_fixed. */
void sim_attack_target_check(void *action, void *target) {
    void sim_attack_follow_target_check(s32, M2C_UNK);
    s32 sim_attack_is_target_in_range_fixed(s32, void *);
    if (action_is_unpositioned_other_unit(action) != 0) {
        sim_attack_follow_target_check((s32)action, target);
    } else {
        sim_attack_is_target_in_range_fixed((s32)action, target);
    }
}

/* Follow-mode (unpositioned other unit) attack-target check: ask can_actor_attack_ref
 * whether `target` can be attacked, using the action's query-position ref
 * (PAIR_WIDGET_QUERY_POS) as the selected ref; 255 is the no-override sentinel so the
 * actor's own min/max range is used. NOTE (same execution): identical call to the
 * COMBAT_MODE_FOLLOW branch of sim_attack_is_target_in_range; the caller
 * sim_attack_target_check dispatches between this check and sim_attack_is_target_in_range_fixed. */
void sim_attack_follow_target_check(s32 action, M2C_UNK target) {
    M2C_UNK can_actor_attack_ref(M2C_UNK, s32, M2C_UNK);
    can_actor_attack_ref(target, action + PAIR_WIDGET_QUERY_POS, 255);
}

/* Is `target` within its min/max attack range of this action's fixed own-position tile (+28)?
 * A target whose info marks it as adjacent (entity_info_has_no_target) is answered by a simple adjacency
 * test; otherwise path from its tile to the action's tile (entity_info_has_target branch) and compare the
 * squared distance against the target's min/max range squares.
 * Same execution as sim_attack_is_target_in_range in its fixed-mode distance body. */
s32 sim_attack_is_target_in_range_fixed(s32 action, void *target) {
    s32 catalog_get_part_offset(s32);
    s32 fx_less_equal(s32 *, s32 *);
    s32 get_unit_board_pos(void *, M2C_UNK);
    s32 entity_info_has_no_target(void *);
    s32 entity_info_has_target(void *);
    M2C_UNK collect_footprint_area_positions(u8 *, s32, s32);
    s32 board_pos_list_nearest_index(u8 *, s32);
    M2C_UNK stack_pos_list_init(u8 *, M2C_UNK);
    M2C_UNK stack_pos_list_destructor(u8 *);
    s32 func_020ef4b4(u8 *, s32);
    M2C_UNK copy_byte_board_pos(u8 *, s32);
    s32 board_pos_adjacent(s32, s32);
    M2C_UNK board_pos_distance_sq(s32 *, s32, u8 *);
    u8 pathTiles[160];
    u8 nearestPos[8];
    s32 distanceSq[3];
    s32 minRadiusSq;
    s32 upperRadiusSq;
    s32 partOffset, maxRadiusSq, inRange;
    u8 minRadius, maxRadius;
    void *targetInfo;

    if (entity_info_has_no_target(target) != 0) {
        return board_pos_adjacent(action + ACTION_OWN_POS_BASE, get_unit_board_pos(target, 0));
    }
    if (entity_info_has_target(target) != 0) {
        stack_pos_list_init(pathTiles, 1);
        partOffset = catalog_get_part_offset(M2C_FIELD(target, s32 *, SIM_ENT_INFO_PTR));
        collect_footprint_area_positions(pathTiles, partOffset, get_unit_board_pos(target, 0));
        copy_byte_board_pos((u8 *)&distanceSq[1], func_020ef4b4(pathTiles, board_pos_list_nearest_index(pathTiles, action + ACTION_OWN_POS_BASE)));
        board_pos_distance_sq((s32 *)(nearestPos + 8), action + ACTION_OWN_POS_BASE, (u8 *)&distanceSq[1]);
        inRange = 0;
        targetInfo = UNIT_INFO_BLOCK(target);
        minRadius = M2C_FIELD(targetInfo, u8 *, ENTITY_INFO_MIN_RANGE);
        maxRadius = M2C_FIELD(targetInfo, u8 *, ENTITY_INFO_MAX_RANGE);
        maxRadiusSq = (maxRadius * maxRadius) << 12;
        minRadiusSq = (minRadius * minRadius) << 12;
        if (fx_greater_equal((s32 *)(nearestPos + 8), &minRadiusSq) != 0) {
            upperRadiusSq = maxRadiusSq;
            if (fx_less_equal((s32 *)(nearestPos + 8), &upperRadiusSq) != 0) inRange = 1;
        }
        if (inRange != 0) {
            stack_pos_list_destructor(pathTiles);
            return 1;
        }
        stack_pos_list_destructor(pathTiles);
        return 0;
    }
    return 0;
}

s32 fx_greater_equal(s32 *left, s32 *right) {
    /* Return 1 when the Q12 value at left is >= the one at right, else 0.
       SAME EXECUTION: sound_env_finished compares its two envelope fields with
       this same condition; fx_less and fx_less_equal share the compare-and-
       return-0-or-1 shape with different condition codes. */
    if ((s32)*left >= (s32)*right) {
        return 1;
    }
    return 0;
}

/* Pick the selection marker's fixed-point (x,y) offset from the owning
 * controller's heading category and copy it into a position vector at +4/+8.
 * An entity with no owner keeps the zero offset.  No other function has this
 * execution; no byte-identical twin is known. */
void sim_selection_marker_offset(void *action, void *unit, s32 position) {
    s32 fx_copy();
    s32 offset[4];
    s32 category;
    s32 offsetX;
    s32 offsetY;
    void *owner;

    owner = M2C_FIELD(unit, void **, SIM_ENT_OWNER);
    category = MARKER_OFFSET_NO_OWNER;
    if (owner != NULL) {
        category = M2C_FIELD(owner, s32 *, SIM_OWNER_DIR_CATEGORY);
    }
    offsetX = 0;
    offsetY = 0;
    switch (category) {
    case 0:
        offsetX = MARKER_OFFSET_X_0;
        offsetY = MARKER_OFFSET_Y_0;
        break;
    case 1:
        offsetX = MARKER_OFFSET_X_1;
        offsetY = MARKER_OFFSET_Y_1;
        break;
    case 2:
        offsetX = MARKER_OFFSET_X_2;
        offsetY = MARKER_OFFSET_Y_2;
        break;
    case 3:
        offsetX = MARKER_OFFSET_X_3;
        offsetY = MARKER_OFFSET_Y_3;
        break;
    case 4:
        offsetX = MARKER_OFFSET_X_4;
        offsetY = MARKER_OFFSET_Y_4;
        break;
    case 5:
        offsetX = MARKER_OFFSET_X_5;
        offsetY = MARKER_OFFSET_Y_5;
        break;
    case 6:
        offsetX = MARKER_OFFSET_X_6;
        offsetY = MARKER_OFFSET_Y_6;
        break;
    case 7:
        offsetX = MARKER_OFFSET_X_7;
        offsetY = MARKER_OFFSET_Y_7;
        break;
    }
    offset[0] = offsetX;
    fx_copy(position + 4, &offset[0]);
    offset[1] = offsetY;
    fx_copy(position + 8, &offset[1]);
}

/* Deleting destructor (vtable slot 01) of a sim attack action: free the action
 * through effect_free and return the same handle. The argument-less call relies on
 * the action still being in r0. NOTE (same execution): sim_bounce_action_slot_01
 * (this file), unit_container_effect_delete and movie_vram_transfer_slot_01 run
 * this exact free-then-return-self body. */
s32 sim_attack_action_slot_01(s32 action) {
    M2C_UNK effect_free();
    effect_free();
    return action;
}

/* Non-deleting destructor (vtable slot 00) of the sim attack action: the action owns
 * no resources of its own, so this slot is an intentional no-op. The deleting twin,
 * slot 01, is sim_attack_action_slot_01.
 * NOTE (same execution): every empty void function reduces to this same bare
 * `bx lr`, e.g. sim_action_base_slot_00, sim_bounce_action_slot_00,
 * vram_transfer_functor_impl_slot_00 and s_list_object_item_slot_00. */
void sim_attack_action_slot_00(void) {
}

/* Construct the 28-byte class-74 widget action created by sim_create_widget_class_74_action: seed the
 * shared sim-action header with kind 1, install g_widget_class_74_vtable, copy the
 * caller's target board tile, then clear the optional entity ref and flag byte.
 * NOTE (same execution): research_upgrade_command_construct runs the same
 * vtable-install / Vec2b-copy / clear-ref / clear-flag body with command_base_init
 * and its own vtable; sim_load_action_init and sim_delay_action_init share the base-init /
 * vtable-install opening. */
void *widget_class_74_init(void *action, M2C_UNK parent, M2C_UNK byteParam, u8 *targetPos) {
    M2C_UNK sim_action_base_init(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_widget_class_74_vtable;

    sim_action_base_init(action, parent, WIDGET_CLASS_74_INIT_KIND, byteParam);
    M2C_FIELD(action, M2C_UNK **, 0) = &g_widget_class_74_vtable;
    *(Vec2b *)((u8 *)action + WIDGET_CLASS_74_TARGET_POS) = *(Vec2b *)targetPos;
    M2C_FIELD(action, s32 *, WIDGET_CLASS_74_OPTIONAL_REF) = 0;
    M2C_FIELD(action, s8 *, WIDGET_CLASS_74_FLAG) = 0;
    return action;
}

/* Per-frame step of a sim bounce action: once the action is done it advances with
 * code 6; otherwise it applies the amplitude for the current step to the selected
 * unit's two s16 display offsets (x cleared, y = -amplitude) and advances the step,
 * finishing after step 19 or immediately for a non-build-capable unit.
 * NOTE (same execution): sim_bounce_action_slot_04 and jiggle_effect_slot_05 run the
 * same category test and unit +138/+140 writes with their own tables and flags. */
void sim_bounce_action_slot_02(void *action) {
    void *get_selected_unit(void *);
    extern s16 g_sim_bounce_amplitudes[20];
    s32 isBuildCapable;
    s32 amplitude;
    u32 step;
    u8 unitCategory;
    void *unit;

    if (M2C_FIELD(action, u8 *, SIM_BOUNCE_DONE) != 0) {
        sim_action_advance(action, SIM_BOUNCE_ADVANCE_CODE);
        return;
    }
    unit = get_selected_unit(action + SIM_BOUNCE_QUERY_REF);
    if (unit != NULL) {
        unitCategory = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
        switch (unitCategory) {
        case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19:
            isBuildCapable = 1; break;
        default: case 0: case 1: case 2: case 3: case 4: case 5: case 6:
            isBuildCapable = 0; break;
        }
        if (isBuildCapable != 0) {
            amplitude = g_sim_bounce_amplitudes[M2C_FIELD(action, u32 *, SIM_BOUNCE_STEP)];
            M2C_FIELD(unit, s16 *, SIM_ENT_BOUNCE_X) = 0;
            M2C_FIELD(unit, s16 *, SIM_ENT_BOUNCE_Y) = (s16)-amplitude;
            step = M2C_FIELD(action, u32 *, SIM_BOUNCE_STEP);
            M2C_FIELD(action, u32 *, SIM_BOUNCE_STEP) = (u32)(step + 1);
            if (step >= SIM_BOUNCE_LAST_STEP) {
                M2C_FIELD(action, u8 *, SIM_BOUNCE_DONE) = 1U;
            }
            return;
        }
    }
    M2C_FIELD(action, u8 *, SIM_BOUNCE_DONE) = 1U;
}

void sim_bounce_action_slot_03(void **action, M2C_UNK arg) {
    /* Forward the sim bounce action's virtual slot-3 call: fetch the vtable from
     * *action and dispatch through its offset-16 entry, passing the action and arg.
     * NOTE (same execution): byte-identical to sim_delay_action_slot_03, and the
     * same single-indirect-call shape as allocator_vtable_alloc, allocator_vtable_free
     * and mods_archive_stream_wait_pending_vtable (which use other vtable slots). */
    (M2C_FIELD(*action, void (**)(void *, M2C_UNK), 16))(action, arg);
}

/* Per-frame tail of a sim bounce action: once the action's done flag (+24) is set,
 * clear the selected unit's two s16 display offsets (+138/+140) for build-capable
 * units (category 7..19), then return the done flag.
 * NOTE (same execution): jiggle_effect_slot_05 runs the same category test and unit
 * +138/+140 writes with its own per-frame table and flag. */
u8 sim_bounce_action_slot_04(void *action) {
    void *get_selected_unit(void *);
    s32 isBuildCapable;
    void *unit;

    if (M2C_FIELD(action, u8 *, SIM_BOUNCE_DONE) != 0) {
        unit = get_selected_unit(action + SIM_BOUNCE_QUERY_REF);
        if (unit != NULL) {
            switch (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY)) {
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
                isBuildCapable = 1;
                break;
            default:
                isBuildCapable = 0;
                break;
            }
            if (isBuildCapable != 0) {
                M2C_FIELD(unit, s16 *, SIM_ENT_BOUNCE_X) = 0;
                M2C_FIELD(unit, s16 *, SIM_ENT_BOUNCE_Y) = 0;
            }
        }
    }
    return M2C_FIELD(action, u8 *, SIM_BOUNCE_DONE);
}

/* Deleting destructor (vtable slot 01) for a sim bounce action: the action block is
 * still in r0 when effect_free is called, then the same block is returned.
 * NOTE (same execution): unit_container_effect_delete and
 * movie_vram_transfer_slot_01 run this identical free-and-return-self skeleton. */
s32 sim_bounce_action_slot_01(s32 action) {
    effect_free();
    return action;
}

/* Non-deleting destructor (vtable slot 00) of a sim bounce action: the action owns
 * no resources of its own, so this slot is an intentional no-op.
 * NOTE (same execution): every empty void function reduces to this same bare
 * `bx lr`, e.g. sim_attack_action_slot_00, sim_action_base_slot_00,
 * vram_transfer_functor_impl_slot_00 and s_list_object_item_slot_00. */
void sim_bounce_action_slot_00(void) {
}

/* Widget class 84 factory: initialise a 76-byte construct-progress action in
 * selected-unit mode.  After the shared widget base init and the vtable install,
 * the caller's ref, the current ref and the selected unit's info pointer and board
 * tile are cached, then the work effect is allocated and cleared.
 * NOTE (same execution): the vtable install, zero-fill and effect-alloc/fill tail
 * are shared verbatim with sim_construct_progress_action_init_kind, sim_produce_unit_action_init
 * and sim_construct_progress_action_init_spawn_fx; only the cached field values and the mode differ. */
void *sim_construct_progress_action_init_selected(void *action, M2C_UNK baseParam, M2C_UNK byteParam, void *unitRef) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK sim_action_base_construct(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    void *get_selected_unit(void *);
    M2C_UNK func_0211057c(M2C_UNK, s32, M2C_UNK);
    extern void *g_sim_construct_progress_action_vtable;
    extern M2C_UNK data_02148c00;
    s32 workEffectId;
    void *currentRef;
    void *selectedUnit;

    sim_action_base_construct(action, baseParam, 2, byteParam);
    *(void **)action = &g_sim_construct_progress_action_vtable;
    M2C_FIELD(action, s32 *, SIM_ACTION_KIND) = 0;
    *(struct Pair51E *)((u8 *)action + CONSTRUCT_ACTION_REF_OWNER) = *(struct Pair51E *)unitRef;
    M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_SOURCE_REF) = 0;
    currentRef = get_current_ref();
    *(struct Pair51E *)((u8 *)action + CONSTRUCT_ACTION_REF_TARGET) = *(struct Pair51E *)currentRef;
    M2C_FIELD(action, s32 *, 36) = 0;
    M2C_FIELD(action, s32 *, 40) = 0;
    M2C_FIELD(action, s32 *, 44) = 0;
    M2C_FIELD(action, s32 *, 48) = 0;
    M2C_FIELD(action, s8 *, CONSTRUCT_ACTION_KIND) = 0;
    M2C_FIELD(action, s8 *, 53) = 0;
    M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_RESULT_FX) = 0;
    M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_MODE) = 1;
    M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_MAIN_FX) = -1;
    M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_SUB_FX) = -1;
    selectedUnit = get_selected_unit(action + CONSTRUCT_ACTION_REF_OWNER);
    if (selectedUnit != NULL) {
        M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_SOURCE_REF) = (s32)M2C_FIELD(selectedUnit, s32 *, SIM_ENT_UNIT_INFO);
        M2C_FIELD(action, u8 *, CONSTRUCT_ACTION_REF_TARGET) = (u8)M2C_FIELD(selectedUnit, u8 *, SIM_ENT_TILE_POS);
        M2C_FIELD(action, u8 *, CONSTRUCT_ACTION_REF_TARGET + 1) = (u8)M2C_FIELD(selectedUnit, u8 *, SIM_ENT_TILE_POS + 1);
    }
    workEffectId = effect_alloc(CONSTRUCT_ACTION_WORK_FX_SIZE, &data_02148c00, CONSTRUCT_ACTION_WORK_FX_ID_SELECTED);
    M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_WORK_FX) = workEffectId;
    func_0211057c(-1, M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_WORK_FX), CONSTRUCT_ACTION_WORK_FX_SIZE);
    return action;
}

/* Same execution as sim_construct_progress_action_init_selected: both initialise a simulation action slot with
 * the shared g_sim_construct_progress_action_vtable vtable, a cached selection reference, an allocated
 * effect id and the same position-write sequence. The current build differs from
 * the target only in MWCC register scheduling (the two byte copies and the
 * deferred mov r2,#118), so behaviour is identical. */
void *sim_produce_unit_action_init(void *arg0, M2C_UNK arg1, M2C_UNK arg2, void *arg3, void *arg4) {
    M2C_UNK func_020118c0(s32, M2C_UNK, u8);

    s32 func_02016ae4(M2C_UNK, void *, s32 *);
    s32 func_0204c6e4(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK sim_action_base_construct(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK func_02087390(void *);
    void *func_020875d4(void);
    s32 get_profile_game_group_id(u16);
    M2C_UNK func_0211057c(M2C_UNK, s32, M2C_UNK);
    extern void *g_sim_construct_progress_action_vtable;
    extern M2C_UNK data_02148c00;
    void *func_02016a00(s32);
    s32 sp0;
    s32 temp_r0_2, temp_r0_3, temp_r0_5;
    u8 var_r4;
    void *temp_r0, *temp_r0_4, *temp_r1;

    sim_action_base_construct(arg0, arg1, 2, arg2);
    M2C_FIELD(arg0, void **, 0) = &g_sim_construct_progress_action_vtable;
    M2C_FIELD(arg0, s32 *, 20) = 0;
    temp_r0 = func_020873c4();
    *(struct Pair51E *)((u8 *)arg0 + 24) = *(struct Pair51E *)temp_r0;
    M2C_FIELD(arg0, void **, 28) = arg3;
    M2C_FIELD(arg0, u8 *, 32) = M2C_FIELD(arg4, u8 *, 0);
    M2C_FIELD(arg0, u8 *, 33) = M2C_FIELD(arg4, u8 *, 1);
    M2C_FIELD(arg0, s32 *, 36) = 0;
    M2C_FIELD(arg0, s32 *, 40) = 0;
    M2C_FIELD(arg0, s32 *, 44) = 0;
    M2C_FIELD(arg0, s32 *, 48) = 0;
    M2C_FIELD(arg0, s8 *, 52) = 0;
    M2C_FIELD(arg0, s8 *, 53) = 0;
    M2C_FIELD(arg0, s32 *, 56) = 0;
    M2C_FIELD(arg0, s32 *, 60) = 0;
    M2C_FIELD(arg0, s32 *, 72) = -1;
    temp_r0_2 = func_0204c6e4(16, &data_02148c00, 118);
    M2C_FIELD(arg0, s32 *, 64) = temp_r0_2;
    func_0211057c(-1, M2C_FIELD(arg0, s32 *, 64), 16);
    sp0 = 0;
    M2C_FIELD(arg0, s32 *, 68) = func_02016ae4(52, arg4, &sp0);
    temp_r0_3 = (s32)func_02016a00(M2C_FIELD(arg0, s32 *, 68));
    if (temp_r0_3 != 0) {
        var_r4 = 0;
        func_02087390(arg4);
        temp_r0_4 = func_020875d4();
        temp_r1 = M2C_FIELD(arg0, void **, 28);
        if (temp_r0_4 != NULL) var_r4 = M2C_FIELD(temp_r0_4, u8 *, 20);
        if ((s32) M2C_FIELD(M2C_FIELD(temp_r1, void **, 8), u8 *, 92) >= 5) {
            func_020118c0(temp_r0_3, 3, var_r4);
        } else {
            temp_r0_5 = get_profile_game_group_id(M2C_FIELD(M2C_FIELD(temp_r1, void **, 4), u16 *, 4));
            switch (temp_r0_5) {
            case 125: func_020118c0(temp_r0_3, 1, var_r4); break;
            case 129: func_020118c0(temp_r0_3, 2, var_r4); break;
            default: func_020118c0(temp_r0_3, 0, var_r4); break;
            }
        }
    }
    return arg0;
}

/* Initialize a 76-byte construct-progress simulation action (class 118 factory):
 * call the shared base initializer, install the construct-progress vtable, cache
 * the current/selection unit refs and the kind selector, derive a result effect
 * from that selector (1 -> catalog_object_get_main_upgrade_ref, 2 -> catalog_object_get_sub_upgrade_ref), then allocate and
 * fill the work effect.
 * NOTE (same execution): the vtable install, zero-fill and effect-alloc/fill tail
 * are shared verbatim with sim_construct_progress_action_init_selected, sim_produce_unit_action_init and sim_construct_progress_action_init_spawn_fx; only
 * the field values and this selector switch differ. */
void *sim_construct_progress_action_init_kind(void *action, M2C_UNK baseParam, M2C_UNK byteParam, s32 sourceRef, void *targetPair, u8 kind) {
    s32 catalog_object_get_main_upgrade_ref(s32);
    s32 catalog_object_get_sub_upgrade_ref(s32);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK sim_action_base_construct(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK func_0211057c(M2C_UNK, s32, M2C_UNK);
    extern void *g_sim_construct_progress_action_vtable;
    extern M2C_UNK data_02148c00;
    s32 effectId;
    u8 actionKind;
    void *currentRef;

    sim_action_base_construct(action, baseParam, 2, byteParam);
    *(void **)action = &g_sim_construct_progress_action_vtable;
    M2C_FIELD(action, s32 *, SIM_ACTION_KIND) = 0;
    currentRef = get_current_ref();
    *(struct Pair51E *)((u8 *)action + CONSTRUCT_ACTION_REF_OWNER) = *(struct Pair51E *)currentRef;
    M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_SOURCE_REF) = sourceRef;
    *(struct Pair51E *)((u8 *)action + CONSTRUCT_ACTION_REF_TARGET) = *(struct Pair51E *)targetPair;
    M2C_FIELD(action, s32 *, 36) = 0;
    M2C_FIELD(action, s32 *, 40) = 0;
    M2C_FIELD(action, s32 *, 44) = 0;
    M2C_FIELD(action, s32 *, 48) = 0;
    M2C_FIELD(action, u8 *, CONSTRUCT_ACTION_KIND) = kind;
    M2C_FIELD(action, s8 *, 53) = 0;
    M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_RESULT_FX) = 0;
    M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_MODE) = 2;
    M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_MAIN_FX) = -1;
    M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_SUB_FX) = -1;
    actionKind = M2C_FIELD(action, u8 *, CONSTRUCT_ACTION_KIND);
    switch (actionKind) {                            /* irregular */
    case CONSTRUCT_ACTION_KIND_MAIN:
        M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_RESULT_FX) = catalog_object_get_main_upgrade_ref(M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_SOURCE_REF));
        break;
    case CONSTRUCT_ACTION_KIND_SUB:
        M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_RESULT_FX) = catalog_object_get_sub_upgrade_ref(M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_SOURCE_REF));
        break;
    }
    effectId = effect_alloc(CONSTRUCT_ACTION_WORK_FX_SIZE, &data_02148c00, CONSTRUCT_ACTION_WORK_FX_ID);
    M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_WORK_FX) = effectId;
    func_0211057c(-1, M2C_FIELD(action,s32 *,CONSTRUCT_ACTION_WORK_FX), CONSTRUCT_ACTION_WORK_FX_SIZE);
    return action;
}

/* Initialize the widget-class-136 construct-progress action: run the shared widget base
 * init, install the construct-progress vtable, cache the unit refs and source ref, set
 * mode 3, allocate and clear the work effect, then spawn the follow-up effect kept in
 * SUB_FX.
 * NOTE (same execution): the vtable install, zero-fill and effect-alloc/fill tail are
 * shared verbatim with sim_construct_progress_action_init_selected, sim_produce_unit_action_init and
 * sim_construct_progress_action_init_kind; only the field values and the spawned effect differ. */
void *sim_construct_progress_action_init_spawn_fx(void *action, M2C_UNK baseParam, M2C_UNK byteParam, void *unitRef, s32 sourceRef) {
    extern void *g_sim_construct_progress_action_vtable;
    extern M2C_UNK data_02148c00;
    s32 effect_create_from_factory(M2C_UNK, void *, s32 *);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK sim_action_base_construct(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK func_0211057c(M2C_UNK, s32, M2C_UNK);
    s32 factoryParam;
    sim_action_base_construct(action, baseParam, 2, byteParam);
    *(void **)action = &g_sim_construct_progress_action_vtable;
    M2C_FIELD(action, s32 *, SIM_ACTION_KIND) = 0;
    *(struct Pair51E *)((u8 *)action + CONSTRUCT_ACTION_REF_OWNER) = *(struct Pair51E *)unitRef;
    M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_SOURCE_REF) = sourceRef;
    *(struct Pair51E *)((u8 *)action + CONSTRUCT_ACTION_REF_TARGET) = *(struct Pair51E *)unitRef;
    M2C_FIELD(action, s32 *, 36) = 0;
    M2C_FIELD(action, s32 *, 40) = 0;
    M2C_FIELD(action, s32 *, 44) = 0;
    M2C_FIELD(action, s32 *, 48) = 0;
    M2C_FIELD(action, s8 *, CONSTRUCT_ACTION_KIND) = 0;
    M2C_FIELD(action, s8 *, 53) = 0;
    M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_RESULT_FX) = 0;
    M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_MODE) = 3;
    M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_MAIN_FX) = -1;
    M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_WORK_FX) = effect_alloc(CONSTRUCT_ACTION_WORK_FX_SIZE, &data_02148c00, CONSTRUCT_ACTION_WORK_FX_ID_SPAWN);
    func_0211057c(-1, M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_WORK_FX), CONSTRUCT_ACTION_WORK_FX_SIZE);
    factoryParam = 0;
    M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_SUB_FX) = effect_create_from_factory(CONSTRUCT_ACTION_SUB_FX_KIND, unitRef, &factoryParam);
    return action;
}

#pragma cplusplus on
struct Obj24 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
};
#pragma cplusplus off

void *effect_find_by_id(s32);
void *get_selected_unit(void *);


s32 unit_has_action_type(void *, s32);
extern void *g_sim_construct_progress_action_vtable;
#pragma cplusplus on
extern "C" void *sim_construct_progress_action_slot_00(void *actionArg) {
    void *action = actionArg;
    struct Obj24 *mainEffect;
    void *found;

    /* Release this construct action: keep the main effect while the selected unit
     * is still constructing, drop the sub effect, then free the work effect. Unlike
     * slot_01, this slot leaves the action itself allocated. NOTE (same execution):
     * sim_construct_progress_action_slot_01 runs this same release sequence. */
    *(void **)action = &g_sim_construct_progress_action_vtable;
    mainEffect = (struct Obj24 *)effect_find_by_id(*(s32 *)((u8 *)action + CONSTRUCT_ACTION_MAIN_FX));
    if (mainEffect != NULL) {
        found = get_selected_unit((u8 *)action + CONSTRUCT_ACTION_REF_TARGET);
        if (found != NULL) {
            if (unit_has_action_type(found, CONSTRUCT_UNIT_ACTION_TYPE) != 0) {
                *(u8 *)((u8 *)mainEffect + EFFECT_FLAGS) = (*(u8 *)((u8 *)mainEffect + EFFECT_FLAGS) & ~EFFECT_FLAG_DONE) | EFFECT_FLAG_DONE;
            } else {
                mainEffect->m9();
            }
        } else {
            *(u8 *)((u8 *)mainEffect + EFFECT_FLAGS) = (*(u8 *)((u8 *)mainEffect + EFFECT_FLAGS) & ~EFFECT_FLAG_DONE) | EFFECT_FLAG_DONE;
        }
    }
    found = effect_find_by_id(*(s32 *)((u8 *)action + CONSTRUCT_ACTION_SUB_FX));
    if (found != NULL) {
        ((struct Obj24 *)found)->m9();
    }
    effect_free(*(void **)((u8 *)action + CONSTRUCT_ACTION_WORK_FX));
    return action;
}
#pragma cplusplus on
extern "C" void *sim_construct_progress_action_slot_01(void *actionArg) {
    void *action = actionArg;
    struct Obj24 *mainEffect;
    void *found;

    /* Release this construct action: keep the main effect while the selected unit
     * is still constructing, drop the sub effect, then free the work effect and
     * the action. NOTE (same execution): slot_00 shares this release sequence. */
    *(void **)action = &g_sim_construct_progress_action_vtable;
    mainEffect = (struct Obj24 *)effect_find_by_id(*(s32 *)((u8 *)action + CONSTRUCT_ACTION_MAIN_FX));
    if (mainEffect != NULL) {
        found = get_selected_unit((u8 *)action + CONSTRUCT_ACTION_REF_TARGET);
        if (found != NULL) {
            if (unit_has_action_type(found, CONSTRUCT_UNIT_ACTION_TYPE) != 0) {
                *(u8 *)((u8 *)mainEffect + EFFECT_FLAGS) = (*(u8 *)((u8 *)mainEffect + EFFECT_FLAGS) & ~EFFECT_FLAG_DONE) | EFFECT_FLAG_DONE;
            } else {
                mainEffect->m9();
            }
        } else {
            *(u8 *)((u8 *)mainEffect + EFFECT_FLAGS) = (*(u8 *)((u8 *)mainEffect + EFFECT_FLAGS) & ~EFFECT_FLAG_DONE) | EFFECT_FLAG_DONE;
        }
    }
    found = effect_find_by_id(*(s32 *)((u8 *)action + CONSTRUCT_ACTION_SUB_FX));
    if (found != NULL) {
        ((struct Obj24 *)found)->m9();
    }
    effect_free(*(void **)((u8 *)action + CONSTRUCT_ACTION_WORK_FX));
    effect_free(action);
    return action;
}
#pragma cplusplus off
