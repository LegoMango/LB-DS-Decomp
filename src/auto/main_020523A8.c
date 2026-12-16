/* 18 functions from 0x020523A8 to 0x0205325C (main), found by ds-decomp. */
#include "common.h"
#pragma cplusplus on
class Action523A8 {
public:
    virtual void method0();
    virtual void method1();
    virtual void method2();
    virtual void method3();
    virtual s32 method4(void *);
};
#pragma cplusplus off
void fx_vec_init(void *);
void vector2u8_init(void *);
void sim_get_unit_sprite_anchor(void *, void *, void *, void *);
void fx_mul12(void *, void *, void *);
void fx_accumulate(void *, void *, void *);
void fx_copy(void *, void *);
void *rng_get_context(void);
s32 rng_next_scaled(void *, void *, s32, s32);
void fx_add(void *, void *, void *);
void fx_add_f32(void *, void *, float);
s32 particle_effect_spawn_from_fx_pos(void *, void *, void *);
void *particle_effect_find_by_id();
s32 sim_spawn_construct_progress_effect(void *, void *, s32 *, void *);
void sim_update_construct_progress_effect(void *, void *, void *, void *);
void particle_effect_set_param(void *, s32, s32);
extern s32 data_02148c00;


#pragma cplusplus on
extern "C" void sim_construct_progress_action_slot_02(void *action, void *actor) {
    void sim_set_construct_progress(void *, s32);
    s32 sim_action_advance(void *, s32);
    void sim_prepare_construct_helpers(void *);
    void *get_selected_unit(void *);
    void *get_unit_with_distinct_parent_at_queried_pos(void *);
    void *getInputFlags(void);
    s32 get_query_state();
    u8 *get_queried_team_ref();
    s32 upgrade_blueprint_ref_get_info_field_08(s32);
    void pair_vec_init(void *, s32);
    void array_entity_ref_slot_00(void *);
    void pair_vec_copy_assign(void *, void *);
    s32 pos_list_contains(void *, void *);
    void *effect_find_by_id(void *);
    void fx_q12_get_whole(void *, void *);
    void fx_q12_get_fraction(void *, void *, s32);
    void fx_div(void *, void *, void *);
    void fx_mul12_scale_whole_to_result_thunk(void *, void *, s32);
    void sim_unit_value_update(void *, s32);
    s32 fx_greater(void *, void *);
    s32 fx_less(void *, void *);
    void fx_mul_f32_to_result_thunk(void *, void *, float);
    void fx_mul12(void *, void *, void *);
    void fx_add(void *, void *, void *);
    void fx_accumulate(void *, void *, void *);
    void fx_copy(void *, void *);
    /* Advances a construct-progress action one tick: derives the build percentage
       from the owner/target entities and the participant count, writes it to the
       entity under construction, and completes the action when the work or its cap
       is reached. */
    u8 scratch[144];
    u8 *ownerEntity;
    u32 participants;
    u8 *targetEntity;
    u32 totalCount;
    u8 *sharedData;
    s32 ownerProgress, step, hasTarget;
    u32 progressPct;
    void *targetRef;
    s32 *selected;
    if (((Action523A8 *)action)->method4(actor))
        return;
    if (((u8 *)action)[17]) {
        if (M2C_FIELD(action, s32 *, 60) != 1)
            sim_set_construct_progress(action, 0);
        M2C_FIELD(action, s32 *, 20) = 4;
        sim_action_advance(action, 2);
        return;
    }
    sim_prepare_construct_helpers(action);
    ownerEntity = 0;
    if (M2C_FIELD(action, s32 *, 60) == 1) {
        ownerEntity = (u8 *)get_selected_unit((u8 *)action + 24);
        if (!ownerEntity) {
            M2C_FIELD(action, s32 *, 20) = 4;
            sim_action_advance(action, 2);
            return;
        }
    }
    if (M2C_FIELD(getInputFlags(), u8 *, 19))
        participants = 1;
    else if (M2C_FIELD(getInputFlags(), u8 *, 2) && (get_query_state(), M2C_FIELD(actor, u8 *, 228) == M2C_FIELD(get_queried_team_ref(), u8 *, 0)))
        participants = 1;
    else {
        sharedData = (u8 *)M2C_FIELD(M2C_FIELD(action, void **, 28), u8 **, 8);
        participants = M2C_FIELD(sharedData, u16 *, 96);
    }
    if (participants < 1)
        participants = 1;
    if (participants > 1 && M2C_FIELD(getInputFlags(), u8 *, 20))
        participants = (u32)M2C_FIELD(M2C_FIELD(M2C_FIELD(action, void **, 28), void **, 8), u16 *, 96) >> 1;
    sharedData = (u8 *)M2C_FIELD(M2C_FIELD(action, void **, 28), u8 **, 8);
    totalCount = M2C_FIELD(sharedData, u16 *, 98);
    if (M2C_FIELD(action, s32 *, 60) == 2)
        participants = upgrade_blueprint_ref_get_info_field_08(M2C_FIELD(action, s32 *, 56));
    pair_vec_init(scratch + 120, 1);
    targetEntity = (u8 *)get_selected_unit((u8 *)action + 32);
    switch (M2C_FIELD(action, s32 *, 60)) {
    case 1:
        if (!targetEntity && pos_list_contains((u8 *)ownerEntity + 252, (u8 *)action + 32))
            targetEntity = (u8 *)get_unit_with_distinct_parent_at_queried_pos((u8 *)action + 32);
        pair_vec_copy_assign(scratch + 120, (u8 *)ownerEntity + 436);
        break;
    case 0:
        if (targetEntity && (targetRef = M2C_FIELD(action, void **, 68), targetRef != (void *)-1) && targetEntity[559] >= 94) {
            void *obj = effect_find_by_id(targetRef);
            if (obj)
                (M2C_FIELD(M2C_FIELD(obj, void **, 0), void (**)(void *), 36))(obj);
            M2C_FIELD(action, s32 *, 68) = -1;
        }
    case 2:
    case 3:
        if (targetEntity == 0) {
            M2C_FIELD(action, s32 *, 20) = 4;
            array_entity_ref_slot_00(scratch + 120);
            return;
        }
        pair_vec_copy_assign(scratch + 120, targetEntity + 436);
        break;
    }
    *(s32 *)(scratch + 116) = 4096;
    *(s32 *)(scratch + 112) = 2048;
    hasTarget = targetEntity != 0;
    ownerProgress = *(s32 *)(scratch + 128);
    *(s32 *)(scratch + 92) = hasTarget << 12;
    fx_mul12(scratch + 88, scratch + 92, scratch + 116);
    *(s32 *)(scratch + 84) = ownerProgress << 12;
    fx_mul12(scratch + 80, scratch + 84, scratch + 112);
    fx_add(scratch + 108, scratch + 88, scratch + 80);
    *(s32 *)(scratch + 76) = M2C_FIELD(action, s32 *, 44);
    fx_accumulate(scratch + 72, scratch + 108, scratch + 76);
    fx_q12_get_whole(scratch + 68, scratch + 108);
    step = *(s32 *)(scratch + 68) >> 12;
    fx_q12_get_fraction(scratch + 64, scratch + 108, 1);
    fx_copy((u8 *)action + 44, scratch + 64);
    if (!(hasTarget + ownerProgress)) {
        M2C_FIELD(action, s32 *, 20) = 4;
        sim_action_advance(action, 2);
        array_entity_ref_slot_00(scratch + 120);
        return;
    }
    M2C_FIELD(action, s32 *, 36)++;
    M2C_FIELD(action, s32 *, 40) += step;
    if (M2C_FIELD(action, s32 *, 60) == 1) {
        *(s32 *)(scratch + 60) = totalCount << 12;
        *(s32 *)(scratch + 56) = participants << 12;
        fx_div(scratch + 104, scratch + 60, scratch + 56);
        fx_mul12_scale_whole_to_result_thunk(scratch + 52, scratch + 104, step);
        fx_add(scratch + 100, scratch + 52, (u8 *)action + 48);
        fx_q12_get_whole(scratch + 48, scratch + 100);
        step = (u32)(*(s32 *)(scratch + 48) << 4) >> 16;
        fx_q12_get_fraction(scratch + 44, scratch + 100, 1);
        fx_copy((u8 *)action + 48, scratch + 44);
        ownerProgress = (u16)(M2C_FIELD(ownerEntity, u16 *, 416) + step);
        if ((u32)ownerProgress > M2C_FIELD(M2C_FIELD(M2C_FIELD(ownerEntity, void **, 352), void **, 8), u16 *, 98))
            ownerProgress = M2C_FIELD(M2C_FIELD(M2C_FIELD(ownerEntity, void **, 352), void **, 8), u16 *, 98);
        sim_unit_value_update(ownerEntity, ownerProgress);
    }
    *(s32 *)(scratch + 40) = M2C_FIELD(action, s32 *, 40) << 12;
    *(s32 *)(scratch + 36) = participants << 12;
    fx_div(scratch + 96, scratch + 40, scratch + 36);
    *(s32 *)(scratch + 32) = 0;
    *(s32 *)(scratch + 28) = *(s32 *)(scratch + 96);
    if (fx_greater(scratch + 32, scratch + 28)) {
        *(s32 *)(scratch + 24) = 0;
        selected = (s32 *)(scratch + 24);
    } else
        selected = (s32 *)(scratch + 96);
    *(s32 *)(scratch + 20) = *selected;
    fx_copy(scratch + 96, scratch + 20);
    *(s32 *)(scratch + 16) = 4096;
    *(s32 *)(scratch + 12) = *(s32 *)(scratch + 96);
    if (fx_less(scratch + 16, scratch + 12)) {
        *(s32 *)(scratch + 8) = 4096;
        selected = (s32 *)(scratch + 8);
    } else
        selected = (s32 *)(scratch + 96);
    *(s32 *)(scratch + 4) = *selected;
    fx_copy(scratch + 96, scratch + 4);
    fx_mul_f32_to_result_thunk(scratch, scratch + 96, 100.0f);
    progressPct = (*(s32 *)scratch >> 12) & 255;
    sim_set_construct_progress(action, progressPct);
    if (progressPct > 98 && !((u8 *)action)[53]) {
        sim_action_advance(action, 3);
        ((u8 *)action)[53] = 1;
    }
    if (M2C_FIELD(action, u32 *, 36) >= (u32)participants || M2C_FIELD(action, u32 *, 40) >= (u32)participants) {
        M2C_FIELD(action, s32 *, 20) = 2;
        if (M2C_FIELD(action, s32 *, 60) != 1)
            sim_set_construct_progress(action, 0);
        sim_action_advance(action, 2);
        ownerEntity = (u8 *)get_selected_unit((u8 *)action + 24);
        if (ownerEntity && M2C_FIELD(M2C_FIELD(M2C_FIELD(ownerEntity, void **, 352), void **, 8), u8 *, 92) == 17)
            (M2C_FIELD(M2C_FIELD(ownerEntity, void **, 0), void (**)(void *), 24))(ownerEntity);
    } else
        M2C_FIELD(action, s32 *, 20) = 1;
    array_entity_ref_slot_00(scratch + 120);
}
#pragma cplusplus off
/* Shared sim-entity vtable slot 06 (reached through both sim_unit_vtable and
 * g_sim_gate_vtable): the post-placement footprint hook, invoked by
 * sim_construct_progress_action_slot_02 when a construction finishes on a
 * category-17 entity. Units and gates have no footprint to refresh, so this slot
 * is an intentional no-op; the sim bridge overrides slot 06 with
 * sim_bridge_unmark_footprint.
 * NOTE (same execution): sim_gate_slot_07, sim_bridge_slot_07,
 * sim_bridge_slot_04 and sim_assist_structure_entity_command_slot_05 are empty
 * parameterless no-ops with the identical bare `bx lr` body. */
void sim_gate_slot_06(void) {
}

void sim_construct_progress_action_slot_03(void *action, M2C_UNK actor) {
    /* Mark a construct-progress action triggered and delegate to the shared
     * action-base vtable method4 hook with the actor.
     * NOTE (same execution): sim_unload_action_slot_03, sim_load_action_slot_03,
     * sim_repair_structure_action_slot_03 and sim_harvest_action_slot_03 are
     * byte-identical; sim_delay_action_slot_03 makes the same vtable+16 call but
     * skips the triggered flag. */
    M2C_FIELD(action, s8 *, SIM_ACTION_TRIGGERED) = 1;
    (M2C_FIELD(M2C_FIELD(action, void **, SIM_ACTION_BASE_VTABLE_OFF), M2C_UNK(**)(void *, M2C_UNK), SIM_ACTION_VT_METHOD4))(action, actor);
}

/* Reports whether this construct-progress action has reached either terminal state
 * (+20 == 3 or 4); when it has, clear the selected unit's teleport tint bytes so the
 * unit returns to its normal palette.
 * NOTE (same execution): no byte-identical twin is known; teleport_effect_slot_04
 * writes the same two SIM_ENT_TELEPORT_TINT bytes but with a live fade count. */
s32 sim_construct_progress_action_slot_04(void *action) {
    void *get_selected_unit(void *);
    s32 state;
    s32 isFinished;
    void *unit;

    state = M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_STATE);
    isFinished = 1;
    if ((state != CONSTRUCT_ACTION_STATE_FINISHED) && (state != CONSTRUCT_ACTION_STATE_ABORTED)) {
        isFinished = 0;
    }
    if (isFinished != 0) {
        unit = get_selected_unit((u8 *)action + CONSTRUCT_ACTION_REF_OWNER);
        if (unit != NULL) {
            M2C_FIELD(unit, s8 *, SIM_ENT_TELEPORT_TINT_A) = TELEPORT_FADE_CLEAR;
            M2C_FIELD(unit, s8 *, SIM_ENT_TELEPORT_TINT_B) = TELEPORT_FADE_CLEAR;
        }
    }
    return isFinished;
}

/* Same execution as the original: identical control flow, calls, switch cases and
   field accesses. The residual 92.8% is MWCC -O4,p register allocation/scheduling
   only (the -1 compare, the three &work[N] homes and the CSE'd spawn-kind 1). */
void sim_prepare_construct_helpers(void *arg0) {
    void *get_selected_unit(void *);
    void *entity_get_effect_list(void);
    void *effect_find_by_id(void *);
    s32 effect_create_from_factory(s32, void *, s32 *);
    void entity_track_effect(void *);
    s32 get_current_ref(void);
    s32 same_unit_ref(void *, s32);
    s32 particle_handler_text_resource_value(s32);
    s32 particle_effect_get_frame(void);

    s32 work[5];
    void *r4;
    s32 r5;
    void *r6;
    s32 r7;
    s32 ok;
    void *obj;
    s32 bVar;
    s32 i;
    s32 thresh;
    void *cur;
    volatile s32 *p1;
    volatile s32 *p2;
    s32 *p0;

    if (*(void **)((u8 *)arg0 + 28) != NULL &&
        *(u8 *)(*(u8 **)(*(u8 **)((u8 *)arg0 + 28) + 8) + 92) == 17) {
        r4 = get_selected_unit((u8 *)arg0 + 24);
        if (r4 == NULL) {
            return;
        }
        r5 = 0;
        r6 = entity_get_effect_list();
        if (r6 != NULL) {
            r7 = r5;
            if (*(s32 *)((u8 *)r6 + 8) > 0) {
                do {
                    void *item = effect_find_by_id((*(void ***)((u8 *)r6 + 4))[r7]);
                    if (item != NULL && *(s32 *)((u8 *)item + 12) == 54) {
                        r5 = 1;
                        break;
                    }
                    r7++;
                } while (r7 < *(s32 *)((u8 *)r6 + 8));
            }
        }
        if (r5 != 0) {
            return;
        }
        work[1] = 0;
        if (effect_create_from_factory(54, (u8 *)r4 + 220, &work[1]) == -1) {
            return;
        }
        entity_track_effect(r4);
        return;
    }

    ok = (same_unit_ref((u8 *)arg0 + 24, get_current_ref()) == 0);
    if (ok == 0) {
        return;
    }
    obj = get_selected_unit((u8 *)arg0 + 24);
    if (obj == NULL) {
        return;
    }
    switch (*(u8 *)(*(u8 **)(*(u8 **)((u8 *)obj + 352) + 8) + 92)) {
    case 7: case 8: case 9: case 10: case 11: case 12: case 13:
    case 14: case 15: case 16: case 17: case 18: case 19:
        bVar = 1;
        break;
    default:
        bVar = 0;
        break;
    }
    if (bVar == 0) {
        return;
    }
    if (*(u8 *)((u8 *)obj + 558) >= 95) {
        return;
    }
    *(u8 *)((u8 *)obj + 101) = 16;
    *(u8 *)((u8 *)obj + 35) = 16;

    thresh = particle_handler_text_resource_value(1) - 5;
    p0 = &work[2];
    p1 = &work[3];
    p2 = &work[4];
    work[2] = 819;
    *p1 = 2048;
    *p2 = 3686;
    i = 0;
    while (i < 3) {
        cur = particle_effect_find_by_id((*(void ***)((u8 *)arg0 + 64))[i]);
        if (cur != NULL) {
            if (particle_effect_get_frame() > thresh) {
                (*(void ***)((u8 *)arg0 + 64))[i] = (void *)sim_spawn_construct_progress_effect(arg0, obj, p0, (void *)1);
            } else {
                sim_update_construct_progress_effect(arg0, obj, p0, cur);
            }
        } else {
            (*(void ***)((u8 *)arg0 + 64))[i] = (void *)sim_spawn_construct_progress_effect(arg0, obj, p0, (void *)1);
        }
        i++;
        p0++;
    }
    if ((*(u32 *)((u8 *)arg0 + 36) & 16) == 0) {
        return;
    }
    if (particle_effect_find_by_id((*(void ***)((u8 *)arg0 + 64))[3]) != NULL) {
        return;
    }
    work[0] = -4096;
    (*(void ***)((u8 *)arg0 + 64))[3] = (void *)sim_spawn_construct_progress_effect(arg0, obj, &work[0], (void *)20);
}

/* Spawns the construction-progress visual over `unit`: derives its sprite anchor and
   size, offsets the effect by the unit's build percentage and fixed-point `scale`,
   then configures the spawned effect's kind/value when the look-up succeeds.
   NOTE (same execution): the spawn/look-up/configure tail mirrors
   sim_update_selection_marker, and sim_get_unit_sprite_anchor is shared with
   sim_update_construct_progress_effect, which lays out the lower-detail gauge the same way. */
s32 sim_spawn_construct_progress_effect(void *action, void *unit, s32 *scale, void *spawnKind) {
    u8 effectPos[12];
    u8 spriteSize[8];
    volatile s32 ignoredRoll;
    s32 effectParam, paramBase, paramFactor, paramScaled, paramSum, widthFx, widthScaled, yShift, yResult, halfWidthFx, yResultAlt, zeroParam, heightOffsetFx, zResult, effectArg;
    s16 spriteWidth;
    s32 effectValue;
    s16 spriteHeight;
    u16 progressInset;
    s32 effectId;
    void *effect;
    fx_vec_init(effectPos);
    vector2u8_init(spriteSize);
    sim_get_unit_sprite_anchor(action, unit, effectPos, spriteSize);
    ignoredRoll = rng_next_scaled(rng_get_context(), &data_02148c00, 740, 4096);
    spriteWidth = (s16)(spriteSize[4] * 24);
    spriteHeight = (s16)(spriteSize[5] << 4);
    progressInset = ((s16)(spriteSize[5] << 4) * (s16) * (u8 *)((u8 *)unit + 558)) / 100;
    effectValue = 0;
    if (*scale >= 0) {
        paramBase = -81920;
        paramFactor = 163840;
        fx_mul12(&paramScaled, scale, &paramFactor);
        fx_add(&paramSum, &paramBase, &paramScaled);
        fx_copy(&effectParam, &paramSum);
        widthFx = spriteWidth << 12;
        fx_mul12(&widthScaled, &widthFx, scale);
        fx_add_f32(&yShift, &widthScaled, 5.0f);
        fx_accumulate(&yResult, &effectPos[4], &yShift);
        effectValue = rng_next_scaled(rng_get_context(), &data_02148c00, 755, 5) + 10;
    } else {
        halfWidthFx = (spriteWidth >> 1) << 12;
        fx_accumulate(&yResultAlt, &effectPos[4], &halfWidthFx);
        zeroParam = effectValue;
        fx_copy(&effectParam, &zeroParam);
    }
    heightOffsetFx = (spriteHeight - progressInset) << 12;
    fx_accumulate(&zResult, &effectPos[8], &heightOffsetFx);
    effectArg = effectParam;
    effectId = particle_effect_spawn_from_fx_pos(spawnKind, effectPos, &effectArg);
    effect = particle_effect_find_by_id();
    if (effect) {
        if (*scale < 0)
            *(s16 *)((u8 *)effect + 80) = 100;
        particle_effect_set_param(effect, 33, effectValue);
    }
    return effectId;
}

void fx_vec_init(void *);
void vector2u8_init(void *);
void sim_get_unit_sprite_anchor(void *, void *, void *, void *);
void fx_mul12(void *, void *, void *);
void fx_accumulate(void *, void *, void *);
void particle_system_set_position_fx(void *, void *);
/* Repositions an existing construction-progress particle effect (`effect`) over `unit`:
 * derives its sprite anchor/size, shifts x by the fixed-point `scale` and y down by the
 * build-progress inset, then writes the result into the effect.
 * NOTE (same execution): no byte-for-byte twin, but the anchor/offset math and the
 * build-progress inset are the same as sim_spawn_construct_progress_effect, which lays
 * out the identical gauge for a freshly spawned effect. */
void sim_update_construct_progress_effect(void *action, void *unit, void *scale, void *effect) {
    u8 effectPos[12];
    u8 spriteSize[8];
    s32 spriteWidthFx;
    s32 widthScaled;
    s32 posX;
    s32 heightOffsetFx;
    s32 posY;
    s32 temp;
    s16 heightPx;
    s16 spriteHeightPx;
    s32 buildProgress;

    fx_vec_init(effectPos);
    vector2u8_init(spriteSize);
    sim_get_unit_sprite_anchor(action, unit, effectPos, spriteSize);

    temp = spriteSize[BOARD_POS_TILE_X];
    buildProgress = *(u8 *)((u8 *)unit + SIM_ENT_BUILD_PROGRESS);
    spriteHeightPx = (s16)spriteSize[BOARD_POS_TILE_Y] << 4;
    spriteWidthFx = (s16)(temp * 24) << 12;
    heightPx = spriteHeightPx;
    fx_mul12(&widthScaled, &spriteWidthFx, scale);
    fx_accumulate(&posX, &effectPos[4], &widthScaled);

    temp = (s16)spriteHeightPx * (s16)buildProgress;
    heightOffsetFx = (heightPx - (u16)(temp / SIM_ENT_BUILD_PROGRESS_FULL)) << 12;
    fx_accumulate(&posY, &effectPos[8], &heightOffsetFx);
    particle_system_set_position_fx(effect, effectPos);
}

void *catalog_get_part_offset(void *);
void fx_copy(void *, void *);
void fx_sub_q12_ptr(void *, void *, void *);
void *get_unit_world_pos(void *, s32);
void sim_get_unit_sprite_anchor(void *action, void *unit, void *fxPos, void *spriteSize) {
    s32 heightDiffFp;
    s32 adjustedY;
    s32 worldY;
    s32 worldX;
    void *unitArg;
    void *partInfo;
    void *fxPosArg;
    void *spriteSizeArg;
    void *worldPos;
    void *partShape;
    s32 footprintHeight;
    s32 spriteHeightPx;

    unitArg = unit;
    partInfo = *(void **)((u8 *)*(void **)((u8 *)unitArg + SIM_ENT_INFO_PTR) + 4);
    fxPosArg = fxPos;
    spriteSizeArg = spriteSize;
    worldPos = get_unit_world_pos(unitArg, 0);

    worldX = *(s32 *)((u8 *)worldPos + 4);
    fx_copy((u8 *)fxPosArg + 4, &worldX);
    worldY = *(s32 *)((u8 *)worldPos + 8);
    fx_copy((u8 *)fxPosArg + 8, &worldY);

    partShape = catalog_get_part_offset(*(void **)((u8 *)unitArg + SIM_ENT_INFO_PTR));
    *(u8 *)((u8 *)spriteSizeArg + CATALOG_PART_SHAPE_WIDTH) = *(u8 *)((u8 *)partShape + CATALOG_PART_SHAPE_WIDTH);
    footprintHeight = *(u8 *)((u8 *)partShape + CATALOG_PART_SHAPE_HEIGHT);
    *(u8 *)((u8 *)spriteSizeArg + CATALOG_PART_SHAPE_HEIGHT) = footprintHeight;

    spriteHeightPx = *(u8 *)((u8 *)partInfo + PART_INFO_CURSOR_Y) << 3;
    if (spriteHeightPx >= (footprintHeight << 4)) {
        heightDiffFp = (spriteHeightPx - (footprintHeight << 4)) << 12;
        fx_sub_q12_ptr(&adjustedY, (u8 *)fxPosArg + 8, &heightDiffFp);
    }

    /* Compute a unit's construction/sprite anchor: copy its world position into the caller's
     * fx vector, seed the output sprite size from the catalog part shape, nudge y up by the
     * height difference when the part info's height exceeds the footprint, then replace the
     * size with the part-info cursor bytes converted to 24x16-pixel tiles.
     * NOTE (same execution): no byte-identical twin. The world-position/part-shape lookup
     * prefix is shared with the effect update_from_unit family and sim_collectable_item_slot_03. */
    *(u8 *)((u8 *)spriteSizeArg + CATALOG_PART_SHAPE_WIDTH) = (s32)(*(u8 *)((u8 *)partInfo + PART_INFO_CURSOR_X) << 3) / 24;
    *(u8 *)((u8 *)spriteSizeArg + CATALOG_PART_SHAPE_HEIGHT) = (s32)(*(u8 *)((u8 *)partInfo + PART_INFO_CURSOR_Y) << 3) / 16;
}

void sim_set_entity_build_progress(void *, s32);
void sim_unit_start_status_timer_a(void *);
void sim_entity_seed_status_timer_b(void *);
/* Write the construction-progress percentage onto the entity being built.
   Mode 1 updates the owner's build progress (only when its unit category is
   build-capable, 7..19); modes 0/2/3 write the target's repair-progress byte.
   NOTE (same execution): the category lookup and 7..19 switch below are the
   same code as sim_prepare_construct_helpers, sim_bounce_action_slot_02,
   teleport_effect_apply_fade_to_selected_unit and jiggle_effect_slot_05. */
void sim_set_construct_progress(void *action, s32 progress) {
    void *owner;
    s32 isBuildCapable;
    void *target;
    u8 unitCategory;

    switch (M2C_FIELD(action, s32 *, CONSTRUCT_ACTION_MODE)) {
    case 1:
        owner = get_selected_unit((u8 *)action + CONSTRUCT_ACTION_REF_OWNER);
        if (owner == NULL) {
            return;
        }
        unitCategory = M2C_FIELD(M2C_FIELD(M2C_FIELD(owner, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
        switch (unitCategory) {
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
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        default:
            isBuildCapable = 0;
            break;
        }
        if (isBuildCapable == 0) {
            return;
        }
        sim_set_entity_build_progress(owner, progress);
        sim_unit_start_status_timer_a(owner);
        sim_entity_seed_status_timer_b(owner);
        return;
    case 0:
    case 2:
    case 3:
        target = get_selected_unit((u8 *)action + CONSTRUCT_ACTION_REF_TARGET);
        if (target == NULL) {
            return;
        }
        M2C_FIELD(target, u8 *, SIM_ENT_REPAIR_FLAG) = (u8)progress;
        sim_unit_start_status_timer_a(target);
        return;
    }
}

void *sim_delay_action_init(void *action, M2C_UNK baseParam, M2C_UNK byteParam, s32 initialFrames, u8 repeat) {
    M2C_UNK sim_action_base_init(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_delay_action_vtable;

    /* Initialises a simulation delay action (class 152): installs the shared action
     * base and delay-action vtable, then writes the repeat flag and seeds both the
     * reload value and the tick timer from initialFrames. NOTE (same execution): the
     * base-init / vtable-install opening is shared with sim_load_action_init and
     * widget_class_74_init; only the vtable and trailing fields differ. */
    sim_action_base_init(action, baseParam, 4, byteParam);
    M2C_FIELD(action, M2C_UNK **, 0) = &g_delay_action_vtable;
    M2C_FIELD(action, u8 *, SIM_DELAY_ACTION_REPEAT) = repeat;
    M2C_FIELD(action, s32 *, SIM_DELAY_ACTION_INITIAL) = initialFrames;
    M2C_FIELD(action, s32 *, SIM_DELAY_ACTION_TIMER) = initialFrames;
    return action;
}

void sim_delay_action_slot_02(void *action) {
    M2C_UNK sim_action_advance(void *, M2C_UNK);
    s32 timer;

    /* Ticks a delay action: a triggered record finishes immediately, otherwise the
     * +24 timer counts down and, on reaching zero, advances once and either reloads
     * from +20 (while the +18 repeat flag is set) or finishes with -1.
     * NOTE (same execution): sim_delay_action_slot_04 reads the same +17/+18/+24
     * fields for its done test; no byte-identical twin of this countdown is known. */
    if (M2C_FIELD(action, u8 *, SIM_ACTION_TRIGGERED) != 0) {
        M2C_FIELD(action, s32 *, SIM_DELAY_ACTION_TIMER) = -1;
        sim_action_advance(action, SIM_DELAY_ADVANCE_CODE);
    }
    timer = M2C_FIELD(action, s32 *, SIM_DELAY_ACTION_TIMER);
    if (timer == 0) {
        sim_action_advance(action, SIM_DELAY_ADVANCE_CODE);
        if (M2C_FIELD(action, u8 *, SIM_DELAY_ACTION_REPEAT) != 0) {
            M2C_FIELD(action, s32 *, SIM_DELAY_ACTION_TIMER) = (s32)M2C_FIELD(action, s32 *, SIM_DELAY_ACTION_INITIAL);
            return;
        }
        M2C_FIELD(action, s32 *, SIM_DELAY_ACTION_TIMER) = -1;
        return;
    }
    if (timer > 0) {
        M2C_FIELD(action, s32 *, SIM_DELAY_ACTION_TIMER) = (s32)(timer - 1);
    }
}

void sim_delay_action_slot_03(void **action, M2C_UNK actor) {
    /* Forward activation to the action-base vtable slot-4 hook with the action and
     * the actor; unlike the other sim_*_action_slot_03 handlers this delay variant
     * does not set the +17 triggered byte first. NOTE (same execution):
     * sim_bounce_action_slot_03 is byte-identical to this thunk (same vtable+16 call
     * with no triggered write); the *_slot_03 handlers that set +17=1 first share
     * the same target hook. */
    (M2C_FIELD(*action, void (**)(void *, M2C_UNK), SIM_ACTION_VT_METHOD4))(action, actor);
}

s32 sim_delay_action_slot_04(void *action) {
    /* Done test for a delay action (vtable slot 4): a repeating, still-untriggered
     * action is never done; otherwise it is done once the +24 timer reaches -1.
     * NOTE (same execution): sim_delay_action_slot_02 reads the same +17/+18/+24
     * fields for its countdown/done decision; no byte-identical twin is known. */
    if ((M2C_FIELD(action, u8 *, SIM_DELAY_ACTION_REPEAT) != 0) && (M2C_FIELD(action, u8 *, SIM_ACTION_TRIGGERED) == 0)) {
        return 0;
    }
    if (M2C_FIELD(action, s32 *, SIM_DELAY_ACTION_TIMER) == -1) {
        return 1;
    }
    return 0;
}

s32 sim_delay_action_delete(s32 effect) {
    M2C_UNK effect_free();
    /* Deleting destructor (delay-action vtable slot 1): release the action's
       effect block, then return the freed pointer. NOTE (same execution):
       unit_container_effect_delete and movie_vram_transfer_slot_01 have the
       identical free-then-return body; only the owning class differs. */
    effect_free();
    return effect;
}

/* Non-deleting destructor (vtable slot 00) of a sim delay action: the action owns
 * no resources of its own, so this slot is an intentional no-op.
 * NOTE (same execution): every empty void function reduces to this same bare
 * `bx lr`, e.g. sim_bounce_action_slot_00, sim_attack_action_slot_00,
 * sim_action_base_slot_00 and vram_transfer_functor_impl_slot_00. */
void sim_delay_action_slot_00(void) {
}

/* Initialise a 48-byte simulation harvest action (widget class 170): install the
 * shared action base in mode 6, the harvest vtable, clear the sub-state and
 * tile-found flag, copy the source board position, and seed the tick counters.
 * NOTE (same execution): sim_construct_progress_action_init_selected and the other
 * action initializers share the base-init / vtable-install / zero-fill opening;
 * only the vtable, mode and the derived field values differ. */
void *sim_harvest_action_init(void *action, M2C_UNK baseParam, M2C_UNK byteParam, M2C_UNK sourceTile) {
    M2C_UNK copy_byte_board_pos(void *, M2C_UNK);
    extern M2C_UNK g_sim_harvest_action_vtable;
    sim_action_base_init(action, baseParam, 6, byteParam);
    M2C_FIELD(action, M2C_UNK **, 0) = &g_sim_harvest_action_vtable;
    M2C_FIELD(action, s32 *, SIM_HARVEST_SUBSTATE) = 0;
    M2C_FIELD(action, s8 *, SIM_HARVEST_TILE_FOUND) = 0;
    M2C_FIELD(action, s8 *, 25) = 3;
    copy_byte_board_pos(action + SIM_HARVEST_SOURCE_TILE, sourceTile);
    M2C_FIELD(action, s32 *, SIM_HARVEST_TICKS_LEFT) = 2147483647;
    M2C_FIELD(action, s32 *, SIM_HARVEST_TICKS_ELAPSED) = 0;
    M2C_FIELD(action, s32 *, SIM_HARVEST_LAST_PROMPT) = 0;
    return action;
}

s32 sim_harvest_action_tick_interval(void *unit) {
    void *getInputFlags();
    M2C_UNK get_query_state();
    u8 *get_queried_team_ref();
    /* Return the number of ticks between harvest steps: one while the instant
       flag is set, or while the query-team flag is set and this unit belongs to
       the queried team, otherwise 150.  Same execution on each of the three
       calls made by the harvest tick handler. */
    if (M2C_FIELD(getInputFlags(), u8 *, INPUT_FLAG_HARVEST_INSTANT) != 0) {
        return SIM_HARVEST_TICK_INTERVAL_FAST;
    }
    if (M2C_FIELD(getInputFlags(), u8 *, INPUT_FLAG_HARVEST_QUERY_TEAM) != 0) {
        get_query_state();
        if (M2C_FIELD(unit, u8 *, SIM_ENT_TEAM_REF) == *get_queried_team_ref()) {
            return SIM_HARVEST_TICK_INTERVAL_FAST;
        }
    }
    return SIM_HARVEST_TICK_INTERVAL;
}

void sim_harvest_action_decrement_ticks_left(void *action) {
    s32 ticksLeft;

    /* Age a harvest action's step countdown by one tick, saturating at zero; called
     * from harvest_cmd_decrement_queued_action_ticks through an unprototyped call.
     * No byte-identical twin: other guarded field helpers share only the guard shape. */
    ticksLeft = M2C_FIELD(action, s32 *, SIM_HARVEST_TICKS_LEFT);
    if (ticksLeft != 0) {
        M2C_FIELD(action, s32 *, SIM_HARVEST_TICKS_LEFT) = (s32)(ticksLeft - 1);
    }
}
