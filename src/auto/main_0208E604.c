/* 12 functions from 0x0208E604 to 0x0208F47C (main), found by ds-decomp. */
#include "common.h"

extern u8 empty_action_desc[8];
extern u32 data_0214b5b8;

typedef struct {
    u8 a;
    u8 b;
} Pair2;

/* Choose which target-tile variant this job should use: bail out if one is
 * already chosen, then count the selectable resource-type-6 units under the
 * cursor by the flags on their info blocks. Each variant has a >1 branch and a
 * >0 repeat with the same execution — only the flag, result code and threshold
 * differ — so two matches outrank one. Finally refresh the job's scatter flag. */
void user_job_pick_variant_by_unit_counts(void *arg0) {
    void *get_selectable_unit_at_queried_pos(void *);
    void user_job_prune_target_tiles(void *);
    void unit_update_target_tracking(void *, s32);
    void squad_refresh_special_tile_flag(void *);
    void *job;
    void *curPosPtr;
    s32 countVariant55;
    s32 countVariant54;
    s32 countVariant56;
    s32 index;
    void *grid;
    void *unit;
    void *unitInfo;
    Vec2b curPos;
    job = arg0;
    if (*(u8 *)((u8 *)job + JOB_VARIANT_55) != 0 || *(u8 *)((u8 *)job + JOB_VARIANT_56) != 0 || *(u8 *)((u8 *)job + JOB_VARIANT_54) != 0)
        return;
    countVariant55 = 0;
    grid = *(void **)(*(u8 **)((u8 *)job + JOB_UNIT_OFF) + UNIT_GRID_OFF);
    countVariant54 = countVariant55;
    countVariant56 = countVariant55;
    index = countVariant55;
    if (*(s32 *)((u8 *)grid + POS_LIST_COUNT) > 0) {
        curPosPtr = &curPos;
        do {
            curPos = ((Vec2b *)(*(void **)((u8 *)grid + POS_LIST_ENTRIES)))[index];
            unit = get_selectable_unit_at_queried_pos(curPosPtr);
            if (unit) {
                if (*(u8 *)(*(u8 **)(*(u8 **)((u8 *)unit + 352) + 8) + UNIT_RES_TYPE) == 6) {
                    unitInfo = *(void **)(*(u8 **)((u8 *)unit + 224) + 4);
                    if (*(u8 *)((u8 *)unitInfo + UNIT_INFO_FLAG_27) != 0)
                        countVariant54++;
                    if (*(u8 *)((u8 *)unitInfo + UNIT_INFO_FLAG_26) != 0 && *(u8 *)((u8 *)unitInfo + UNIT_INFO_FLAG_24) != 0)
                        countVariant55++;
                    if (*(u8 *)((u8 *)unitInfo + UNIT_INFO_FLAG_26) != 0 && *(u8 *)((u8 *)unitInfo + UNIT_INFO_FLAG_24) == 0)
                        countVariant56++;
                }
            }
            index++;
        } while (index < *(s32 *)((u8 *)grid + POS_LIST_COUNT));
    }
    if (countVariant56 > 1) {
        *(u8 *)((u8 *)job + JOB_VARIANT_56) = 1;
        user_job_prune_target_tiles(job);
        *(s32 *)((u8 *)job + JOB_VARIANT_RESULT) = 3;
    } else if (countVariant55 > 1) {
        *(u8 *)((u8 *)job + JOB_VARIANT_55) = 1;
        user_job_prune_target_tiles(job);
        unit_update_target_tracking(*(void **)((u8 *)job + JOB_UNIT_OFF), 0);
        *(s32 *)((u8 *)job + JOB_VARIANT_RESULT) = 2;
    } else if (countVariant54 > 1) {
        *(u8 *)((u8 *)job + JOB_VARIANT_54) = 1;
        user_job_prune_target_tiles(job);
        unit_update_target_tracking(*(void **)((u8 *)job + JOB_UNIT_OFF), 0);
        *(s32 *)((u8 *)job + JOB_VARIANT_RESULT) = 1;
    } else if (countVariant56 > 0) {
        *(u8 *)((u8 *)job + JOB_VARIANT_56) = 1;
        user_job_prune_target_tiles(job);
        *(s32 *)((u8 *)job + JOB_VARIANT_RESULT) = 3;
    } else if (countVariant55 > 0) {
        *(u8 *)((u8 *)job + JOB_VARIANT_55) = 1;
        user_job_prune_target_tiles(job);
        unit_update_target_tracking(*(void **)((u8 *)job + JOB_UNIT_OFF), 0);
        *(s32 *)((u8 *)job + JOB_VARIANT_RESULT) = 2;
    } else if (countVariant54 > 0) {
        *(u8 *)((u8 *)job + JOB_VARIANT_54) = 1;
        user_job_prune_target_tiles(job);
        unit_update_target_tracking(*(void **)((u8 *)job + JOB_UNIT_OFF), 0);
        *(s32 *)((u8 *)job + JOB_VARIANT_RESULT) = 1;
    }
    squad_refresh_special_tile_flag(*(void **)((u8 *)job + JOB_UNIT_OFF));
}

void user_job_prune_target_tiles(void *job) {
    void user_job_prune_variant54_target_tiles(void *);
    void user_job_prune_variant55_target_tiles(void *);
    void user_job_prune_variant56_target_tiles(void *);

    /* Prune the job's target tiles with whichever variant it has already chosen,
     * checking 55 first, then 54, then 56; do nothing when none is chosen.
     * NOTE (same execution): the three callees share one prune walk and differ
     * only in their selectable-unit test. */
    if (*(u8 *)((u8 *)job + JOB_VARIANT_55) != 0) {
        user_job_prune_variant55_target_tiles(job);
    } else if (*(u8 *)((u8 *)job + JOB_VARIANT_54) != 0) {
        user_job_prune_variant54_target_tiles(job);
    } else if (*(u8 *)((u8 *)job + JOB_VARIANT_56) != 0) {
        user_job_prune_variant56_target_tiles(job);
    }
}

void user_job_prune_res6_target_tiles(void *job) {
    void *get_selectable_unit_at_queried_pos(void *);
    s32 pair_vec_index_of(void *, void *);
    void pair_vec_take(void *, void *, s32);
    s32 posIndex;
    void *unit;
    s32 index;
    void *posList;
    Pair2 queryPos;
    Pair2 removedPos;

    /* Drop grid positions from the job unit's pair_vec whose selectable unit has a
     * resource category other than 6, retaining only resource-type-6 target tiles.
     * NOTE (same execution): user_job_prune_variant54_target_tiles,
     * user_job_prune_variant55_target_tiles and user_job_prune_variant56_target_tiles
     * run the same prune walk with different selectable-unit tests. */
    index = 0;
    posList = *(void **)(*(u8 **)((u8 *)job + JOB_UNIT_OFF) + UNIT_GRID_OFF);
    if (*(s32 *)((u8 *)posList + POS_LIST_COUNT) <= 0) {
        return;
    }
    do {
        queryPos = ((Pair2 *)(*(void **)((u8 *)posList + POS_LIST_ENTRIES)))[index];
        unit = get_selectable_unit_at_queried_pos(&queryPos);
        if (unit != NULL && *(u8 *)(*(u8 **)(*(u8 **)((u8 *)unit + SIM_ENT_UNIT_INFO) + SIM_ENT_UNIT_INFO_DETAIL) + UNIT_RES_TYPE) != 6) {
            void *jobUnit = *(void **)((u8 *)job + JOB_UNIT_OFF);
            posIndex = pair_vec_index_of(*(void **)((u8 *)jobUnit + UNIT_GRID_OFF), &queryPos);
            if (posIndex > -1) {
                pair_vec_take(&removedPos, *(void **)((u8 *)jobUnit + UNIT_GRID_OFF), posIndex);
            }
        } else {
            index += 1;
            continue;
        }
    } while (index < *(s32 *)((u8 *)posList + POS_LIST_COUNT));
}

void user_job_prune_variant54_target_tiles(void *job) {
    void *get_selectable_unit_at_queried_pos(void *);
    s32 pair_vec_index_of(void *, void *);
    void pair_vec_take(void *, void *, s32);
    s32 posIndex;
    void *unit;
    s32 index;
    void *posList;
    Pair2 queryPos;
    Pair2 removedPos;

    /* Variant-54 target-tile prune: drop grid positions from the job unit's pair_vec
     * whose selectable unit has info flag 27 clear, retaining only units with that
     * flag set. NOTE (same execution): user_job_prune_res6_target_tiles,
     * user_job_prune_variant55_target_tiles and user_job_prune_variant56_target_tiles
     * run the same prune walk with different selectable-unit tests. */
    index = 0;
    posList = *(void **)(*(u8 **)((u8 *)job + JOB_UNIT_OFF) + UNIT_GRID_OFF);
    if (*(s32 *)((u8 *)posList + POS_LIST_COUNT) <= 0) {
        return;
    }
    do {
        queryPos = ((Pair2 *)(*(void **)((u8 *)posList + POS_LIST_ENTRIES)))[index];
        unit = get_selectable_unit_at_queried_pos(&queryPos);
        if (unit != NULL && *(u8 *)(*(u8 **)(*(u8 **)((u8 *)unit + SIM_ENT_INFO_PTR) + SIM_ENT_INFO_GATE_PTR) + UNIT_INFO_FLAG_27) == 0) {
            void *jobUnit = *(void **)((u8 *)job + JOB_UNIT_OFF);
            posIndex = pair_vec_index_of(*(void **)((u8 *)jobUnit + UNIT_GRID_OFF), &queryPos);
            if (posIndex > -1) {
                pair_vec_take(&removedPos, *(void **)((u8 *)jobUnit + UNIT_GRID_OFF), posIndex);
            }
        } else {
            index += 1;
            continue;
        }
    } while (index < *(s32 *)((u8 *)posList + POS_LIST_COUNT));
}

void user_job_prune_variant55_target_tiles(void *job) {
    void *get_selectable_unit_at_queried_pos(void *);
    s32 pair_vec_index_of(void *, void *);
    void pair_vec_take(void *, void *, s32);
    s32 posIndex;
    void *unit;
    void *unitInfo;
    s32 index;
    void *posList;
    Pair2 queryPos;
    Pair2 removedPos;

    /* Variant-55 target-tile prune: drop query positions whose selectable unit does not
     * match the variant (info flag 26 set but flag 24 clear), leaving only matching ones.
     * NOTE (same execution): user_job_prune_res6_target_tiles, user_job_prune_variant54_target_tiles and user_job_prune_variant56_target_tiles run the same
     * prune walk with different info-flag tests; no byte-identical twin is known. */
    index = 0;
    posList = *(void **)(*(u8 **)((u8 *)job + JOB_UNIT_OFF) + UNIT_GRID_OFF);
    if (*(s32 *)((u8 *)posList + POS_LIST_COUNT) <= 0) {
        return;
    }
    do {
        queryPos = ((Pair2 *)(*(void **)((u8 *)posList + POS_LIST_ENTRIES)))[index];
        unit = get_selectable_unit_at_queried_pos(&queryPos);
        if (unit != NULL && (unitInfo = *(void **)(*(u8 **)((u8 *)unit + SIM_ENT_INFO_PTR) + SIM_ENT_INFO_GATE_PTR), *(u8 *)((u8 *)unitInfo + UNIT_INFO_FLAG_26) != 0) && *(u8 *)((u8 *)unitInfo + UNIT_INFO_FLAG_24) == 0) {
            void *jobUnit = *(void **)((u8 *)job + JOB_UNIT_OFF);
            posIndex = pair_vec_index_of(*(void **)((u8 *)jobUnit + UNIT_GRID_OFF), &queryPos);
            if (posIndex > -1) {
                pair_vec_take(&removedPos, *(void **)((u8 *)jobUnit + UNIT_GRID_OFF), posIndex);
            }
        } else {
            index += 1;
            continue;
        }
    } while (index < *(s32 *)((u8 *)posList + POS_LIST_COUNT));
}

void user_job_prune_variant56_target_tiles(void *job) {
    void *get_selectable_unit_at_queried_pos(void *);
    s32 pair_vec_index_of(void *, void *);
    void pair_vec_take(void *, void *, s32);
    s32 posIndex;
    void *unit;
    void *unitInfo;
    s32 index;
    void *posList;
    Pair2 queryPos;
    Pair2 removedPos;

    /* Variant-56 target-tile prune: drop query positions whose selectable unit has
     * both info flags 26 and 24 set (the variant-55 shape), leaving the others.
     * NOTE (same execution): user_job_prune_res6_target_tiles, user_job_prune_variant54_target_tiles and
     * user_job_prune_variant55_target_tiles share this prune walk; only the
     * selectable-unit test differs, so no byte-identical twin is known. */
    index = 0;
    posList = *(void **)(*(u8 **)((u8 *)job + JOB_UNIT_OFF) + UNIT_GRID_OFF);
    if (*(s32 *)((u8 *)posList + POS_LIST_COUNT) <= 0) {
        return;
    }
    do {
        queryPos = ((Pair2 *)(*(void **)((u8 *)posList + POS_LIST_ENTRIES)))[index];
        unit = get_selectable_unit_at_queried_pos(&queryPos);
        if (unit != NULL && (unitInfo = *(void **)(*(u8 **)((u8 *)unit + SIM_ENT_INFO_PTR) + SIM_ENT_INFO_GATE_PTR), *(u8 *)((u8 *)unitInfo + UNIT_INFO_FLAG_26) != 0) && *(u8 *)((u8 *)unitInfo + UNIT_INFO_FLAG_24) != 0) {
            void *jobUnit = *(void **)((u8 *)job + JOB_UNIT_OFF);
            posIndex = pair_vec_index_of(*(void **)((u8 *)jobUnit + UNIT_GRID_OFF), &queryPos);
            if (posIndex > -1) {
                pair_vec_take(&removedPos, *(void **)((u8 *)jobUnit + UNIT_GRID_OFF), posIndex);
            }
        } else {
            index += 1;
            continue;
        }
    } while (index < *(s32 *)((u8 *)posList + POS_LIST_COUNT));
}

/* Enemy-AI fallback selector: when the normal attack decision is blocked, try a
 * target-based action, then a radius/grid search, and finally a pathfinder move
 * command. On success the unit's state is switched to UNIT_STATE_FALLBACK via
 * its state-change vtable, saving the previous state. */
void user_job_pick_fallback_action(void *job) {
    s32 func_0209cf68(void *);
    s32 user_job_try_fallback_attack_moves(void *);
    s32 func_0209b6f4(void *);
    void copy_byte_board_pos(void *, void *);
    s32 user_job_pick_fallback_target(void *, u8 *, s32, s32);
    void user_job_plan_move_order(void *, void *, s32, s32);
    s32 sim_scatter_move_entity_command(void *, s32, void *);
    void func_0209c774(void *, s32);
    s32 squad_refs_within_action_range(void);
    void *get_other_team_state(void *);
    void action_pick_target_pos_from_queried_unit(void *, void *);
    void *sim_team_get_id(void *);
    void *make_move_order(void *, void *, void *, void *);
    void submit_command(void *, void *, s32, s32);
    s32 state;
    u8 cmd[52];
    void *p = job, *unit;
    if (func_0209cf68(*(void **)((u8 *)p + JOB_UNIT_OFF)))
        return;
    unit = *(void **)((u8 *)p + JOB_UNIT_OFF);
    state = *(s32 *)((u8 *)unit + UNIT_STATE_OFF);
    if (state == 5 || state == 10)
        return;
    if (user_job_try_fallback_attack_moves(p))
        return;
    unit = *(void **)((u8 *)p + JOB_UNIT_OFF);
    state = *(s32 *)((u8 *)unit + UNIT_STATE_OFF);
    if (state == UNIT_STATE_TARGET) {
        if (!(*(u32 *)(*(u8 **)((u8 *)unit + UNIT_GRID_OFF) + 8) & 255))
            return;
        if (func_0209b6f4(unit) == 0 && *(u16 *)((u8 *)*(void **)((u8 *)p + JOB_UNIT_OFF) + UNIT_STATE_TIMER_OFF) <= 20)
            return;
        init_action_desc(cmd + 44, empty_action_desc);
        if (!((s32 (*)(void *, u8 *))user_job_pick_fallback_target)(p, cmd + 44))
            return;
        init_action_desc(cmd + 20, cmd + 44);
        user_job_plan_move_order(p, cmd + 20, 1, 1);
        unit = *(void **)((u8 *)p + JOB_UNIT_OFF);
        state = *(s32 *)((u8 *)unit + UNIT_STATE_OFF);
        if (state == UNIT_STATE_FALLBACK || state == 1)
            return;
        if (*(void **)((u8 *)unit + UNIT_STATE_VTABLE_OFF)) {
            cmd[1] = UNIT_STATE_FALLBACK;
            if (!((s32 (*)(void *, u8 *))(*(u32 *)**(u32 **)((u8 *)unit + UNIT_STATE_VTABLE_OFF)))(*(void **)((u8 *)unit + UNIT_STATE_VTABLE_OFF), cmd + 1))
                return;
            *(s32 *)((u8 *)unit + UNIT_PREV_STATE_OFF) = *(s32 *)((u8 *)unit + UNIT_STATE_OFF);
            *(s32 *)((u8 *)unit + UNIT_STATE_OFF) = cmd[1];
            *(u16 *)((u8 *)unit + UNIT_STATE_TIMER_OFF) = 0;
            return;
        } else
            *(s32 *)((u8 *)unit + UNIT_STATE_OFF) = UNIT_STATE_FALLBACK;
        *(u16 *)((u8 *)unit + UNIT_STATE_TIMER_OFF) = 0;
        return;
    }
    if (*(u16 *)((u8 *)unit + UNIT_STATE_TIMER_OFF) > 20) {
        if (*(u16 *)((u8 *)p + JOB_TICK_OFF) > 40) {
            init_action_desc(cmd + 36, empty_action_desc);
            if (((s32 (*)(void *, u8 *))user_job_pick_fallback_target)(p, cmd + 36)) {
                init_action_desc(cmd + 12, cmd + 36);
                user_job_plan_move_order(p, cmd + 12, 1, 1);
                unit = *(void **)((u8 *)p + JOB_UNIT_OFF);
                state = *(s32 *)((u8 *)unit + UNIT_STATE_OFF);
                if (state == UNIT_STATE_FALLBACK || state == 1)
                    return;
                {
                    if (*(void **)((u8 *)unit + UNIT_STATE_VTABLE_OFF)) {
                        cmd[0] = UNIT_STATE_FALLBACK;
                        if (!((s32 (*)(void *, u8 *))(*(u32 *)**(u32 **)((u8 *)unit + UNIT_STATE_VTABLE_OFF)))(*(void **)((u8 *)unit + UNIT_STATE_VTABLE_OFF), cmd))
                            return;
                        *(s32 *)((u8 *)unit + UNIT_PREV_STATE_OFF) = *(s32 *)((u8 *)unit + UNIT_STATE_OFF);
                        *(s32 *)((u8 *)unit + UNIT_STATE_OFF) = cmd[0];
                        *(u16 *)((u8 *)unit + UNIT_STATE_TIMER_OFF) = 0;
                        return;
                    } else
                        *(s32 *)((u8 *)unit + UNIT_STATE_OFF) = UNIT_STATE_FALLBACK;
                    *(u16 *)((u8 *)unit + UNIT_STATE_TIMER_OFF) = 0;
                    return;
                }
            }
            init_action_desc(cmd + 4, empty_action_desc);
            sim_scatter_move_entity_command(*(void **)((u8 *)p + JOB_UNIT_OFF), 1, cmd + 4);
            return;
        }
        func_0209c774(unit, 0);
        return;
    }
    if (squad_refs_within_action_range() == 0) {
        state = (s32)get_other_team_state((u8 *)p + 8);
        action_pick_target_pos_from_queried_unit(cmd + 28, *(void **)((u8 *)p + JOB_UNIT_OFF));
        state = (s32)sim_team_get_id((void *)state);
        state = (s32)make_move_order((void *)state, *(void **)(*(u8 **)((u8 *)p + JOB_UNIT_OFF) + UNIT_GRID_OFF), cmd + 28, &data_0214b5b8);
        submit_command(*(void **)((u8 *)p + JOB_UNIT_OFF), (void *)state, 1, 20);
    } else
        func_0209c774(*(void **)((u8 *)p + JOB_UNIT_OFF), 0);
}

/* Pick a fallback target tile for the job: prefer the selected target's own tile,
 * then a pathfinding move, then up to three random tiles near the floor centre.
 * Writes the chosen tagged coordinate into outDesc+4/+5 and returns nonzero when
 * a usable target was found. */
s32 user_job_pick_fallback_target(void *job, u8 *outDesc, s32 unused0, s32 unused1) {
    void action_pick_target_pos_from_queried_unit(void *, void *);
    void *resolve_unit_target(void *);
    void array_vector2u8_init(void *, s32);
    void array_vector2u8_slot_00(void *);
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    void init_byte_board_pos(void *, s32, s32);
    s32 rng_below(s32);
    void copy_byte_board_pos(void *, void *);
    s32 func_02093af8(void *, void *, void *, s32, s32, s32);
    s32 selected_unit_target_tile_match(void *, void *, void *, s32);
    void user_job_pick_random_floor_tile();
    u8 searchGrid[24], targetTile[8], pathPos[8], searchPos[8], targetDesc[8], randPos1[8], randPos2[8], randPos3[8], unitPos[4];
    u8 *jobData = job;
    s32 found = 0;
    u8 *target;
    u8 *unit;
    s32 wide, cond;
    (void)unused0;
    (void)unused1;
    action_pick_target_pos_from_queried_unit(targetTile, *(void **)(jobData + JOB_UNIT_OFF));
    target = resolve_unit_target(*(void **)(jobData + JOB_UNIT_OFF));
    if (jobData[54]) {
        outDesc[4] = target[32];
        outDesc[5] = target[33];
        found = 1;
        goto RET;
    }
    if (!jobData[55])
        goto Q;
    array_vector2u8_init(searchGrid, 1);
    unit = *(u8 **)(jobData + 4);
    *(Pair2 *)unitPos = *(Pair2 *)(unit + 52);
    cond = (*(void **)(*(u8 **)(jobData + 12) + 68) != NULL) || (found != 0);
    if (cond) {
        cond = !same_unit_ref(unitPos, get_current_ref());
        if (cond) {
            init_byte_board_pos(pathPos, 0, 0);
            wide = 0;
            if (rng_below(2) == 1)
                wide = 1;
            copy_byte_board_pos(targetDesc, target + 28);
            if (func_02093af8(*(void **)(*(u8 **)(jobData + 12) + 68), targetDesc, pathPos, 1, wide, 20) && selected_unit_target_tile_match(jobData, unitPos, pathPos, 8)) {
                outDesc[4] = pathPos[4];
                outDesc[5] = pathPos[5];
                found = 1;
            }
            goto CLEAN;
        }
    }
    cond = !same_unit_ref(unitPos, get_current_ref());
    if (!cond) {
        goto CLEAN;
    }
    user_job_pick_random_floor_tile(randPos1, jobData);
    outDesc[4] = randPos1[4];
    outDesc[5] = randPos1[5];
    vector2u8_init(searchPos);
    target = (u8 *)1;
    if (!selected_unit_target_tile_match(jobData, unitPos, searchPos, 15)) {
        user_job_pick_random_floor_tile(randPos2, jobData);
        outDesc[4] = randPos2[4];
        outDesc[5] = randPos2[5];
        if (!selected_unit_target_tile_match(jobData, unitPos, searchPos, 15)) {
            user_job_pick_random_floor_tile(randPos3, jobData);
            outDesc[4] = randPos3[4];
            outDesc[5] = randPos3[5];
            if (selected_unit_target_tile_match(jobData, unitPos, searchPos, 15) == 0)
                target = (u8 *)0;
        }
    }
    if (target == (u8 *)0) {
        goto CLEAN;
    }
    outDesc[4] = searchPos[4];
    outDesc[5] = searchPos[5];
CLEAN:
    array_vector2u8_slot_00(searchGrid);
    goto RET;
Q:
    outDesc[4] = target[32];
    outDesc[5] = target[33];
    if (outDesc[4] != empty_action_desc[4] || outDesc[5] != empty_action_desc[5])
        found = 1;
RET:
    return found;
}

#pragma thumb off
/* Runs the occupancy-grid placement matcher for the unit selected at a query
 * position, snapping candidatePos to a matching tile within maxDist and
 * returning whether one was found (the job argument itself is unused).
 * NOTE (same execution): the matcher call and result-to-boolean tail are shared
 * with occ_grid_find_bare_part_location and the other occ_grid_location_matcher_20718 callers. */
s32 selected_unit_target_tile_match(void *job, void *queryPos, void *candidatePos, s32 maxDist) {
    void *get_selected_unit(void *);
    void entity_build_sprite_ref(void *, void *);
    s32 occ_grid_location_matcher_20718(s32, void *, void *, void *, s32, void *, s32, s32, s32);
    extern s32 g_field_manager;
    u8 spriteRef[8];
    void *targetPosCopy;
    void *unit;
    s32 matched;
    s32 fieldManager;
    s32 maxDistCopy;

    targetPosCopy = candidatePos;
    maxDistCopy = maxDist;
    matched = 0;
    unit = get_selected_unit(queryPos);
    if (unit != NULL) {
        fieldManager = g_field_manager;
        entity_build_sprite_ref(spriteRef, unit);
        if (occ_grid_location_matcher_20718(fieldManager, unit, M2C_FIELD(unit, void **, SIM_ENT_INFO_PTR), targetPosCopy, maxDistCopy, spriteRef, 1, 1, matched) != 0) {
            matched = 1;
        }
    }
    return matched;
}
void user_job_pick_random_floor_tile(void *outPos) {
    s32 rng_below(s32);
    s32 floor_get_width(void *);
    s32 floor_get_height(void *);
    M2C_UNK vector2u8_init();
    extern void *g_current_floor;
    s32 floorHeight;
    s32 floorWidth;

    /* Seed outPos with a random board tile inset from the floor edges: x is drawn from
     * the height span and y from the width span, as the original does.
     * NOTE (same execution): user_job_pick_fallback_target retries this up to three
     * times with fresh buffers until the occupancy matcher accepts a tile. */
    vector2u8_init(outPos);
    floorHeight = floor_get_height(g_current_floor);
    floorWidth = floor_get_width(g_current_floor);
    M2C_FIELD(outPos, u8 *, BOARD_POS_X) = (u8)(rng_below(floorHeight - FLOOR_TILE_RANDOM_SPAN) + FLOOR_TILE_RANDOM_MARGIN);
    M2C_FIELD(outPos, u8 *, BOARD_POS_Y) = (u8)(rng_below(floorWidth - FLOOR_TILE_RANDOM_SPAN) + FLOOR_TILE_RANDOM_MARGIN);
}

/* Returns whether the field query found any tiles whose selected unit matches the
 * action's resource kind, collecting those tiles into outTiles for the caller.
 * NOTE (same execution): collect_tiles_for_resource_type shares its tile-collecting
 * skeleton with collect_path_tiles_for_team (path collector instead of radius); this
 * g_field_manager wrapper shape is also used by field_query_resource_sum. */
s32 user_job_has_resource_tiles(s32 action, void *queryPos, u8 *radiusPtr, void *outTiles) {
    s32 collect_tiles_for_resource_type(s32, void *, void *, u8, s32);
    extern s32 g_field_manager;
    if (collect_tiles_for_resource_type(g_field_manager, outTiles, queryPos, *radiusPtr, action + 8) > 0) {
        return 1;
    }
    return 0;
}

/* Same execution as user_job_pick_target_tile and user_job_pick_target_tile_attack,
 * the other two variants chosen by the attack action state machine in
 * main_0208D7A4: scan a list of grid positions for the nearest entity of the
 * category this variant cares about and write its tile to outPos. This variant
 * (selected by action flag +54) tracks categories 1 and 10, remembers category 0
 * as a fallback, and accepts a category-0 tile immediately while its HP is high. */
BOOL user_job_pick_target_tile_variant54(void *job, void *coords, u8 *outPos, u32 unused) {
    Vec2b bestAltPos, bestMainPos, fallbackPos, curPos;
    u32 targetTile[2];
    s32 pos_list_count(void *);
    Vec2b *pos_list_get_ref_at(void *, s32);
    void *get_current_ref(void);
    void *get_selectable_unit_at_queried_pos(void *);
    void *get_unit_board_pos(void *, s32);
    s32 same_unit_ref(void *, void *);
    s32 abs_i32(s32);
    void action_pick_target_pos_from_queried_unit(void *, void *);
    s32 bestAlt, bestMain, index, dist;
    void *entity;
    Vec2b *entry;
    action_pick_target_pos_from_queried_unit(targetTile, *(void **)((u8 *)job + 4));
    bestAltPos = *(Vec2b *)get_current_ref();
    bestMainPos = *(Vec2b *)get_current_ref();
    fallbackPos = *(Vec2b *)get_current_ref();
    bestAlt = 2147483647;
    bestMain = bestAlt;
    for (index = 0; index < pos_list_count(coords); index++) {
        entry = pos_list_get_ref_at(coords, index);
        curPos = *entry;
        entity = get_selectable_unit_at_queried_pos(&curPos);
        if (entity) {
            void *unitInfo = get_unit_board_pos(entity, 1);
            dist = (u16)(abs_i32(*(u8 *)((u8 *)unitInfo + 4) - ((u8 *)targetTile)[4]) + abs_i32(*(u8 *)((u8 *)unitInfo + 5) - ((u8 *)targetTile)[5]));
            if (*(u8 *)(*(u8 **)(*(u8 **)((u8 *)entity + 352) + 8) + 92) == 1 && dist < bestMain) {
                bestMain = dist;
                bestMainPos = curPos;
            }
            if (*(u8 *)(*(u8 **)(*(u8 **)((u8 *)entity + 352) + 8) + 92) == 10 && dist < bestAlt) {
                bestAlt = dist;
                bestAltPos = curPos;
            }
            if (*(u8 *)(*(u8 **)(*(u8 **)((u8 *)entity + 352) + 8) + 92) == 0) {
                fallbackPos = curPos;
                if (*(u16 *)((u8 *)entity + 416) >= 400)
                    continue;
                outPos[0] = fallbackPos.x;
                outPos[1] = fallbackPos.y;
            }
        }
    }
    if (same_unit_ref(outPos, get_current_ref()) && (same_unit_ref(&bestMainPos, get_current_ref()) == 0 ? 1 : 0) &&
        (same_unit_ref(&bestAltPos, get_current_ref()) == 0 ? 1 : 0)) {
        if (bestAlt < bestMain) {
            outPos[0] = bestAltPos.x;
            outPos[1] = bestAltPos.y;
        } else {
            outPos[0] = bestMainPos.x;
            outPos[1] = bestMainPos.y;
        }
        goto end;
    }
    if ((same_unit_ref(&bestAltPos, get_current_ref()) == 0 ? 1 : 0)) {
        outPos[0] = bestAltPos.x;
        outPos[1] = bestAltPos.y;
    } else if ((same_unit_ref(&bestMainPos, get_current_ref()) == 0 ? 1 : 0)) {
        outPos[0] = bestMainPos.x;
        outPos[1] = bestMainPos.y;
    } else if ((same_unit_ref(&fallbackPos, get_current_ref()) == 0 ? 1 : 0)) {
        outPos[0] = fallbackPos.x;
        outPos[1] = fallbackPos.y;
    }
end:
    return !same_unit_ref(outPos, get_current_ref());
}
