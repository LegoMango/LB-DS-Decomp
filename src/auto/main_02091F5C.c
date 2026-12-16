/* 20 functions from 0x02091F5C to 0x02092E9C (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on
/* Picks the scout job's next target: gather nearby candidate unit refs, prefer
 * the highest-priority resource category (10 ends the search at once), spawn a
 * marker at the chosen unit's tile and report whether one was placed.  With no
 * usable unit it falls back to the nearest walkable tile stored on the job.
 * NOTE (same execution): the success and failure tails of the picker both free
 * the candidate list and return through the same cleanup sequence. */
int user_job_scout_select_target(void *job) {
    M2C_UNK pos_list_init(M2C_UNK *, M2C_UNK);
    M2C_UNK vector2u8_init(void *);
    void user_job_scout_collect_candidate_refs(s32, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK action_pick_target_pos_from_queried_unit(void *, void *);
    void copy_byte_board_pos(void *, void *);
    s32 pos_list_count(M2C_UNK *);
    void *pos_list_get_ref(M2C_UNK *, s32);
    M2C_UNK stack_array_entity_ref_slot_00(M2C_UNK *);
    u8 *get_current_ref(void);
    void *get_selected_unit(void *);
    void *get_unit_board_pos(void *, s32);
    M2C_UNK field_query_resource_sum(void *, s32, u32 *, s32);
    s32 target_manager_add_target(void *, void *, s32, s32, s32, s32, s32);
    s32 func_0209c39c(void *, void *, s32);
    void user_job_plan_move_order(void *, void *, s32, s32);

    u8 candidates[64];
    u8 queryPos[8];
    u8 targetPos[8];
    s32 distance;
    u8 fallbackPos[8];
    u8 originPos[8];
    u8 boardPos[8];
    u8 movePos[8];
    u8 bestRef[4];
    s32 i;
    s32 bestType;
    u8 type;
    void *unit;

    if (*(void **)((u8 *)job + JOB_SCOUT_STATE) == 0 ||
        *(u32 *)(*(u8 **)((u8 *)job + JOB_SCOUT_STATE) + SCOUT_STATE_ENABLED) == 0) {
        return 0;
    }

    pos_list_init((M2C_UNK *)candidates, 1);
    action_pick_target_pos_from_queried_unit(queryPos, *(void **)((u8 *)job + JOB_UNIT_OFF));
    copy_byte_board_pos(originPos, queryPos);
    user_job_scout_collect_candidate_refs((s32)job, (M2C_UNK)originPos, 8, (M2C_UNK)candidates);

    if (pos_list_count((M2C_UNK *)candidates) > 0) {
        unit = get_current_ref();
        bestType = 20;
        bestRef[2] = *(u8 *)unit;
        bestRef[3] = *((u8 *)unit + 1);
        vector2u8_init(targetPos);
        i = 0;
        distance = 0;
        while (i < pos_list_count((M2C_UNK *)candidates)) {
            unit = pos_list_get_ref((M2C_UNK *)candidates, i);
            bestRef[0] = *(u8 *)unit;
            bestRef[1] = *((u8 *)unit + 1);
            unit = get_selected_unit(bestRef);
            if (unit != NULL) {
                type = *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)unit + 352) + 8) + UNIT_RES_TYPE);
                if (bestType != UNIT_TYPE_PICK_NOW && type == UNIT_TYPE_PICK_NOW) {
                    bestRef[2] = bestRef[0];
                    bestRef[3] = bestRef[1];
                    break;
                }
                if (bestType != UNIT_TYPE_GROUP_A && type == UNIT_TYPE_GROUP_A) {
                    bestType = type;
                    bestRef[2] = bestRef[0];
                    bestRef[3] = bestRef[1];
                } else if (bestType == 20 && bestType != UNIT_TYPE_GROUP_B && type == UNIT_TYPE_GROUP_B) {
                    bestType = type;
                    bestRef[2] = bestRef[0];
                    bestRef[3] = bestRef[1];
                } else if (bestType == 20 && bestType != UNIT_TYPE_GROUP_B && type == UNIT_TYPE_GROUP_C) {
                    bestType = type;
                    bestRef[2] = bestRef[0];
                    bestRef[3] = bestRef[1];
                } else if (bestType == 20 && bestType != UNIT_TYPE_GROUP_D && type == UNIT_TYPE_GROUP_D) {
                    bestType = type;
                    bestRef[2] = bestRef[0];
                    bestRef[3] = bestRef[1];
                } else if (bestType == 1) {
                    bestType = type;
                    bestRef[2] = bestRef[0];
                    bestRef[3] = bestRef[1];
                }
            }
            i++;
        }
        unit = get_selected_unit(bestRef + 2);
        if (unit != NULL) {
            unit = get_unit_board_pos(unit, 0);
            targetPos[4] = *((u8 *)unit + 4);
            targetPos[5] = *((u8 *)unit + 5);
            field_query_resource_sum(targetPos, 10, &distance, (s32)((u8 *)job + JOB_SCOUT_QUERY));
            copy_byte_board_pos(boardPos, targetPos);
            if (target_manager_add_target(*(void **)(*(u8 **)((u8 *)job + JOB_SCOUT_STATE) + SCOUT_STATE_EFFECT_LIST),
                              boardPos, 0, distance, 50, 4, 0) != 0) {
                stack_array_entity_ref_slot_00((M2C_UNK *)candidates);
                return 1;
            }
            stack_array_entity_ref_slot_00((M2C_UNK *)candidates);
            return 0;
        }
        stack_array_entity_ref_slot_00((M2C_UNK *)candidates);
        return 0;
    } else {
        vector2u8_init(fallbackPos);
        if (func_0209c39c(*(void **)((u8 *)job + JOB_UNIT_OFF), fallbackPos, 10) != 0) {
            *((u8 *)job + JOB_SCOUT_TILE_X) = fallbackPos[4];
            *((u8 *)job + JOB_SCOUT_TILE_Y) = fallbackPos[5];
            copy_byte_board_pos(movePos, fallbackPos);
            user_job_plan_move_order(job, movePos, 1, 0);
        }
        stack_array_entity_ref_slot_00((M2C_UNK *)candidates);
        return 0;
    }
}

/* Gather candidate unit refs for the scout target picker: run a field query in a
 * box around queryPos, then keep only refs whose resource kind is absent from the
 * opposing team and whose category is 0 or a build-capable 7..18 (19 is skipped
 * explicitly), pushing the survivors into outRefs.
 * NOTE (same execution): the category classification switch is shared with
 * ai_count_category_units_in_range, ai_count_category_units, ai_state_refresh_unit_census and
 * func_02098324, which perform the same 7..19 test with different follow-up work. */
void user_job_scout_collect_candidate_refs(s32 job, M2C_UNK queryPos, M2C_UNK radius, M2C_UNK outRefs) {
    s32 team_state_contains_kind(s32, s32);
    void *get_selected_unit(void *);
    s32 get_selected_unit_resource(void *);
    void *get_other_team_state(void *);
    u8 *get_query_param_pair(void);
    M2C_UNK field_query_collect_refs(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK *, s32);
    M2C_UNK pos_list_init(M2C_UNK *, M2C_UNK);
    M2C_UNK stack_array_entity_ref_slot_00(M2C_UNK *);
    s32 pos_list_count(M2C_UNK *);
    void *pos_list_get_ref(M2C_UNK *, s32);
    M2C_UNK pos_list_push(M2C_UNK, void *);
    void copy_byte_board_pos(void *, void *);
    u8 foundRefs[64];
    u32 centerPos[2];
    u8 query[4];
    void *enemyTeam, *queriedRef, *unit, *ref;
    s32 i;
    s32 category, isWanted;
    query[0] = SCOUT_QUERY_KIND;
    pos_list_init((M2C_UNK *)foundRefs, 1);
    copy_byte_board_pos(centerPos, queryPos);
    field_query_collect_refs((M2C_UNK *)foundRefs, (M2C_UNK *)centerPos, radius, (M2C_UNK *)query, (s32)get_query_param_pair());
    enemyTeam = get_other_team_state((void *)(job + 8));
    i = 0;
    if (pos_list_count((M2C_UNK *)foundRefs) > 0) {
        ref = query + 1;
        do {
            queriedRef = pos_list_get_ref((M2C_UNK *)foundRefs, i);
            query[1] = *(u8 *)queriedRef;
            query[2] = *((u8 *)queriedRef + 1);
            if (team_state_contains_kind((s32)enemyTeam, get_selected_unit_resource(ref)) == 0) {
                unit = get_selected_unit(ref);
                if (unit != NULL) {
                    category = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, 352), void **, 8), u8 *, UNIT_RES_TYPE);
                    if (category != BUILD_UNIT_CAT_LAST) {
                        if (category == 0)
                            goto add;
                        switch (category) {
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
                        case BUILD_UNIT_CAT_LAST:
                            isWanted = 1;
                            break;
                        case 0:
                        case 1:
                        case 2:
                        case 3:
                        case 4:
                        case 5:
                        case 6:
                        default:
                            isWanted = 0;
                            break;
                        }
                        if (isWanted) {
                        add:
                            pos_list_push(outRefs, ref);
                        }
                    }
                }
            }
            i++;
        } while (i < pos_list_count((M2C_UNK *)foundRefs));
    }
    stack_array_entity_ref_slot_00((M2C_UNK *)foundRefs);
}

void user_job_scout_slot_02(void *action) {
    s32 bitstream_write_u8(s8 *);
    s32 bitstream_write_u16(void *);
    s32 bitstream_write_two_u8(void *);
    s8 stateByte;

    /* Serialize a scout user-job action into the save bitstream: start board
     * position, action state byte, the two state timers, substate byte and the
     * board-position pair, in fail-fast order. NOTE (same execution): this is the
     * write-side mirror of user_job_scout_slot_03; user_job_attack_slot_02 and
     * user_job_repair_action_save write the same base field sequence before their
     * job-specific tails. */
    if (bitstream_write_two_u8(action + UJ_ACTION_START_POS) == 0) {
        stateByte = (s8)M2C_FIELD(action, s32 *, UJ_ACTION_STATE);
        if ((bitstream_write_u8(&stateByte) == 0) && (bitstream_write_u16(action + UJ_ACTION_TIMER) == 0) && (bitstream_write_u16(action + UJ_ACTION_TIMER_SECOND) == 0) &&
            (bitstream_write_u8(action + UJ_ACTION_SUBSTATE) == 0)) {
            bitstream_write_two_u8(action + USER_JOB_ACTION_BOARD_POS);
        }
    }
}

void user_job_scout_slot_03(void *action) {
    s32 bitstream_read_u8(u8 *);
    s32 bitstream_read_u16(void *);
    s32 bitstream_read_two_u8(void *);
    u8 stateByte;

    /* Deserialize a scout user-job action from the save bitstream: board-position
     * pair, action state, the two state timers, substate byte and board-pos pair,
     * in fail-fast order. NOTE (same execution): this is the read-side mirror of
     * user_job_scout_slot_02 and reads the shared user_job_*_slot_03 field order
     * used by the attack/scout/repair twins. */
    if (bitstream_read_two_u8(action + UJ_ACTION_START_POS) == 0) {
        stateByte = 0;
        if (bitstream_read_u8(&stateByte) == 0) {
            M2C_FIELD(action, s32 *, UJ_ACTION_STATE) = (s32)stateByte;
            if ((bitstream_read_u16(action + UJ_ACTION_TIMER) == 0) && (bitstream_read_u16(action + UJ_ACTION_TIMER_SECOND) == 0) && (bitstream_read_u8(action + UJ_ACTION_SUBSTATE) == 0)) {
                bitstream_read_two_u8(action + USER_JOB_ACTION_BOARD_POS);
            }
        }
    }
}

/* Scout user-job state-machine slot 4: no-op (reserved/unused hook).
 * NOTE (same execution): user_job_attack_slot_04 (main_0208C938.c),
 * user_job_base_slot_04, user_job_contract_build_slot_04, user_job_defend_slot_04,
 * user_job_repair_slot_04 and user_units_required_slot_00 are identical empty bodies. */
void user_job_scout_slot_04(void) {
}

/* Initialize a squad's body/AI-score effect in place: seed both team bytes from the
 * query params, clear the score history and scratch fields, mark the evaluation
 * category as "none", create the issued-order marker gfx_list at
 * AI_STATE_EFFECT_QUEUE, and zero the three trailing work slots.  Returns the
 * same effect pointer.
 * NOTE (same execution): no byte-identical twin of this initializer is known; the
 * paired user_army_squad_body_effect_release drains the queue created here. */
void *user_army_squad_body_effect_init(void *effect) {
    s32 effect_alloc(s32, void *, s32);
    u8 *get_query_param_pair(void);
    s32 gfx_list_init(s32, void *, s32, s32);
    M2C_UNK vector2u8_init(void *);
    extern M2C_UNK user_army_squad_gfx_list_kind_tag;
    s32 queue;
    u8 i;

    M2C_FIELD(effect, u8 *, UAM_BODY_TEAM_REF) = *get_query_param_pair();
    M2C_FIELD(effect, u8 *, UAM_BODY_UNK_56) = 0;
    M2C_FIELD(effect, s32 *, UAM_BODY_UNK_60) = 0;
    M2C_FIELD(effect, u8 *, UAM_BODY_EVAL_GATE) = 0;
    M2C_FIELD(effect, u8 *, UAM_BODY_UNK_67) = 0;
    M2C_FIELD(effect, u8 *, UAM_BODY_FREE_SLOTS) = 0;
    M2C_FIELD(effect, s32 *, UAM_BODY_UNK_72) = 0;
    M2C_FIELD(effect, s32 *, UAM_BODY_UNK_76) = 0;
    M2C_FIELD(effect, u8 *, UAM_BODY_UNK_80) = 0;
    M2C_FIELD(effect, u8 *, UAM_BODY_UNK_82) = 0;
    M2C_FIELD(effect, s32 *, AI_EVAL_CATEGORY) = AI_EVAL_CATEGORY_NONE;
    M2C_FIELD(effect, s16 *, UAM_BODY_SCORE_TOTAL) = 0;
    vector2u8_init(effect + UAM_BODY_POS);
    M2C_FIELD(effect, s32 *, UAM_BODY_UNIT_COUNT) = -1;
    M2C_FIELD(effect, s16 *, UAM_BODY_EVAL_PHASE) = -1;
    M2C_FIELD(effect, u8 *, UAM_BODY_UNK_111) = 2;
    M2C_FIELD(effect, u8 *, UAM_BODY_UNK_112) = 8;
    i = 0;
    do {
        M2C_FIELD(effect + (i * 4), s32 *, UAM_BODY_SCORES) = 0;
        i++;
    } while (i < UAM_BODY_SCORE_COUNT);
    queue = effect_alloc(36, &user_army_squad_gfx_list_kind_tag, 51);
    if (queue != 0) {
        queue = gfx_list_init(queue, &user_army_squad_gfx_list_kind_tag, 51, 1);
    }
    M2C_FIELD(effect, s32 *, AI_STATE_EFFECT_QUEUE) = queue;
    M2C_FIELD(effect, u8 *, UAM_BODY_TEAM_BYTE) = *get_query_param_pair();
    M2C_FIELD(effect, s32 *, UAM_BODY_UNK_04) = 0;
    M2C_FIELD(effect, s32 *, UAM_BODY_UNK_08) = 0;
    M2C_FIELD(effect, s32 *, UAM_BODY_UNK_12) = 0;
    return effect;
}

void *user_army_squad_body_effect_release(void *effect) {
    M2C_UNK effect_free();
    s32 pair_vec_is_empty(void *);
    M2C_UNK array_s32_erase_at(void *, s32);
    void *queue;
    void *vtable;

    /* Drain the body effect's issued-order marker queue by erasing its front element
     * and freeing it until empty, then destroy the queue itself through its vtable
     * slot 1 and return the effect for the caller to free.
     * NOTE (same execution): user_army_squad_query_effect_release and
     * effect_clear_gfx_list run this same erase-front / release / destroy-list
     * skeleton on their own lists. */
    if (pair_vec_is_empty(M2C_FIELD(effect, void **, AI_STATE_EFFECT_QUEUE)) == 0) {
        do {
            array_s32_erase_at(M2C_FIELD(effect, void **, AI_STATE_EFFECT_QUEUE), 0);
            effect_free();
        } while (pair_vec_is_empty(M2C_FIELD(effect, void **, AI_STATE_EFFECT_QUEUE)) == 0);
    }
    queue = M2C_FIELD(effect, void **, AI_STATE_EFFECT_QUEUE);
    if (queue != 0) {
        vtable = *(void **)queue;
        M2C_FIELD(vtable, M2C_UNK(**)(void *), 4)(queue);
    }
    return effect;
}

/* Refresh the AI's estimate of the opposing team's resource growth: cache the
 * latest total, fold large changes into a smoothed growth value and a ten-entry
 * delta history, and lazily cache the floor's tile count.  Changes within +/-2
 * are noise; the smaller decays gently reduce the estimate.
 * NOTE (same execution): no other function is known to share this update; the
 * abs helper it calls (abs_s32) is byte-identical to abs_i32. */
void ai_state_update_resource_growth(void *aiState) {
    void *get_other_team_state();
    s32 get_floor_tile_count(s32);
    u32 abs_s32(s32);
    extern s32 g_current_floor;
    u32 absDelta;
    s32 enemyResources, growth, delta, adjustment;
    s32 historySum;
    u8 i;

    enemyResources = M2C_FIELD(get_other_team_state(), s32 *, TEAM_RESOURCES);
    delta = enemyResources - M2C_FIELD(aiState, s32 *, AI_STATE_RESOURCES);
    absDelta = abs_s32(delta);
    if (absDelta > 2U) {
        growth = M2C_FIELD(aiState, s32 *, AI_STATE_RESOURCE_GROWTH);
        if ((s32)absDelta > (s32)abs_s32(growth)) {
            adjustment = delta - growth;
            M2C_FIELD(aiState, s32 *, AI_STATE_RESOURCE_GROWTH) += (s32)(adjustment + ((u32)(adjustment >> 1) >> 30)) >> 2;
            M2C_FIELD(aiState + M2C_FIELD(aiState, u8 *, AI_STATE_RESOURCE_HISTORY_INDEX) * 4, s32 *, AI_STATE_RESOURCE_DELTA_HISTORY) = delta;
            historySum = 0;
            i = 0;
            do {
                historySum += M2C_FIELD(aiState + i * 4, s32 *, AI_STATE_RESOURCE_DELTA_HISTORY);
                i++;
            } while (i < AI_STATE_RESOURCE_HISTORY_LEN);
            M2C_FIELD(aiState, s32 *, AI_STATE_RESOURCE_DELTA_AVG) = historySum / AI_STATE_RESOURCE_HISTORY_LEN;
            M2C_FIELD(aiState, u8 *, AI_STATE_RESOURCE_HISTORY_INDEX)++;
            if (M2C_FIELD(aiState, u8 *, AI_STATE_RESOURCE_HISTORY_INDEX) == AI_STATE_RESOURCE_HISTORY_LEN)
                M2C_FIELD(aiState, u8 *, AI_STATE_RESOURCE_HISTORY_INDEX) = 0;
        } else {
            M2C_FIELD(aiState, s32 *, AI_STATE_RESOURCE_GROWTH) = 0.8 * (double)growth;
        }
    } else {
        M2C_FIELD(aiState, s32 *, AI_STATE_RESOURCE_GROWTH) = 0.9 * (double)M2C_FIELD(aiState, s32 *, AI_STATE_RESOURCE_GROWTH);
    }
    M2C_FIELD(aiState, s32 *, AI_STATE_RESOURCES) = enemyResources;
    if (M2C_FIELD(aiState, s32 *, AI_STATE_FLOOR_TILE_COUNT) < 0)
        M2C_FIELD(aiState, s32 *, AI_STATE_FLOOR_TILE_COUNT) = get_floor_tile_count(g_current_floor);
}

/* Recompute the AI state's unit census from the team's packed query-position list:
 * cache the build-capable (category 7..19) count at AI_STATE_BUILDABLE_COUNT, the
 * remaining non-bridge count at AI_STATE_UNIT_COUNT, and the category-1 share of
 * those units as a 0..100 percentage at AI_STATE_BRIDGE_PERCENT (50 if empty).
 * Returns that percentage.
 * NOTE (same execution): the 7..19 build-capable classification switch is shared
 * with ai_count_category_units_in_range, ai_count_category_units, func_02098324 and
 * user_job_scout_collect_candidate_refs; they test the same range but do different
 * work per unit. */
s32 ai_state_refresh_unit_census(void *aiState) {
    void *get_selectable_unit_at_queried_pos(s32);
    void *get_other_team_state(void *);
    s32 s32_divmod(u8, M2C_UNK);
    struct {
        s32 i;
    } loop;
    u8 percent;
    u16 buildableCount;
    s32 offset;
    QueryPosList *queryList;
    u8 bridgeCount, unitCount, category;

    percent = 50;
    queryList = (QueryPosList *)((u8 *)get_other_team_state(aiState) + TEAM_STATE_QUERY_POS_LIST);
    bridgeCount = 0;
    buildableCount = 0;
    unitCount = 0;
    loop.i = 0;
    if (queryList->count > 0) {
        offset = 0;
        do {
            void *unit = get_selectable_unit_at_queried_pos((s32)queryList->items + offset);
            if (unit) {
                category = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, 352), void **, 8), u8 *, UNIT_RES_TYPE);
                if (category == QUERY_CAT_BRIDGE)
                    bridgeCount++;
                else {
                    s32 isBuildable;
                    switch (category) {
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
                        isBuildable = 1;
                        break;
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    default:
                        isBuildable = 0;
                        break;
                    }
                    if (!isBuildable)
                        unitCount++;
                    else
                        buildableCount++;
                }
            }
            offset += 2;
        } while (++loop.i < queryList->count);
    }
    M2C_FIELD(aiState, u8 *, AI_STATE_UNIT_COUNT) = unitCount;
    M2C_FIELD(aiState, s16 *, AI_STATE_BUILDABLE_COUNT) = buildableCount;
    if (unitCount != 0 || bridgeCount != 0) {
        percent = (u8)((s32 (*)(s32, s32))s32_divmod)(100 * bridgeCount, bridgeCount + unitCount);
    }
    M2C_FIELD(aiState, u8 *, AI_STATE_BRIDGE_PERCENT) = percent;
    return percent;
}

/* Count selectable units of `categoryArg` in the opposing team's query-position list.
 * When `filterArg` is nonzero only units whose resource category is outside the
 * build-capable 7..19 range are counted; for AI_CAT_PLACE_TILE the s16 census at
 * AI_STATE_PLACE_TILE_COUNT is reset and incremented in step with the result.
 * NOTE (same execution): the gather/kind-filter core is shared with
 * ai_count_category_units_in_range and func_02092644 (the latter also applies a
 * distance check and pushes accepted refs), and the 7..19 build-capable switch is
 * shared with ai_state_refresh_unit_census, func_02098324 and
 * user_job_scout_collect_candidate_refs, which do different work per unit. */
u8 ai_count_category_units(void *stateArg, s32 categoryArg, s32 filterArg) {
    void pair_vec_init(void *, s32);
    void *get_other_team_state(void *);
    void *get_selectable_unit_at_queried_pos(s32);
    M2C_UNK collect_units_of_kind(void *, s32, void *);
    M2C_UNK array_entity_ref_slot_00(void *);
    register s32 offset;
    s32 candidates[6], filter, category;
    register void *base = stateArg;
    register u8 count;
    register int i;
    void *unit;
    s32 isBuildable;
    u32 type;
    s16 *placeTileCount;
    count = 0;
    category = categoryArg;
    filter = filterArg;
    if (categoryArg == AI_CAT_PLACE_TILE) {
        M2C_FIELD(base, u16 *, AI_STATE_PLACE_TILE_COUNT) = 0;
    }
    pair_vec_init(candidates, 1);
    collect_units_of_kind(get_other_team_state(base), categoryArg, candidates);
    i = 0;
    if (candidates[2] > 0) {
        offset = 0;
        placeTileCount = (s16 *)((u8 *)base + AI_STATE_PLACE_TILE_COUNT);
        do {
            unit = get_selectable_unit_at_queried_pos(candidates[1] + offset);
            if (unit) {
                if (filter == 0)
                    goto increment;
                type = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, 352), void **, 8), u8 *, UNIT_RES_TYPE);
                switch (type) {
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
                    isBuildable = 1;
                    break;
                default:
                    isBuildable = 0;
                    break;
                }
                if (isBuildable == 0) {
                increment:
                    count = (u8)(count + 1);
                    if (categoryArg == AI_CAT_PLACE_TILE)
                        (*placeTileCount)++;
                }
            }
            offset += 2;
            ++i;
        } while (i < candidates[2]);
    }
    array_entity_ref_slot_00(candidates);
    return count;
}

/* Same execution as the ROM's func_02092644 and as ai_count_category_units_in_range: the only
   remaining difference is a neutral instruction-scheduling tiebreak at loop
   entry (mov r4,sp ordered before vs. after ldr r5,[sp,#16]). */
u8 func_02092644(void *arg0, void *arg1, s32 arg2, u8 *arg3, u32 arg4) {
void func_020ec5a8(void *, s32);
void *get_other_team_state(void *);
s32 collect_units_of_kind(void *, s32, void *);
void *func_0208727c(void *);
void *func_0205be04(void *, s32);
s32 func_0211acdc(s32);
void func_020ec8dc(void *, Vec2b);
s32 func_020ec728(void *);
void *base; void *out; s32 kind; u8 *origin;
volatile s32 dx; volatile s32 count; volatile s32 i;
s32 list[6]; u8 result; s32 offset; s32 next; u8 valid; void *obj; register u8 *pos;
Vec2b pair; Vec2b *pp;
base=arg0; out=arg1; kind=arg2; origin=arg3; arg4=arg4;
result=0; count=0;
func_020ec5a8(list,1);
collect_units_of_kind(get_other_team_state(base),kind,list);
i=0;
if(list[2]>0) {
pp=&pair;
offset=i;
do {
obj=func_0208727c((void *)(list[1]+offset));
if(obj!=NULL) {
switch(M2C_FIELD(M2C_FIELD(M2C_FIELD(obj,void **,352),void **,8),u8 *,92)) {
case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: valid=1; break;
default: valid=0; break;
}
if(valid) {
if(kind==20) count=(u16)(count+1);
if(arg4!=0) {
pos=func_0205be04(obj,0);
dx=func_0211acdc(pos[4]-origin[4]);
if(arg4>=(u16)(dx+func_0211acdc(pos[5]-origin[5]))) {
result += 1; pair=*(Vec2b *)(list[1]+(u32)offset); func_020ec8dc(out,pair);
}
} else {result += 1; pair=*(Vec2b *)(list[1]+(u32)offset); func_020ec8dc(out,pair);}
}
}
{ s32 n; next=i; n=*(volatile s32 *)&list[2]; next++; offset+=2; i=next; if (next>=n) break; }
}while(1);
}
if(count!=0) {base=(u8 *)base+64; M2C_FIELD(base,u16 *,0)=count;}
func_020ec728(list); return result;
}

void ai_filter_full_health_units(void *aiState, void *units) {
    void *get_selectable_unit_at_queried_pos(s32);
    M2C_UNK pair_vec_take(void *, void *, s32);
    u8 discarded[4];
    s32 removed;
    s32 i;
    s32 offset;
    void *unit;

    /* Prune an AI attack candidate pair_vec in place: drop refs whose unit no longer
     * resolves at the queried position and refs whose unit is already at full value
     * (SIM_ENT_CUR_VALUE >= SIM_ENT_MAX_VALUE), keeping only damaged units as targets.
     * pair_vec_take shifts the tail down on removal, so neither the index nor the byte
     * offset advances after a drop and the swapped-in entry is re-checked. aiState is
     * passed by the caller but unused here.
     * NOTE (same execution): the in-place pair_vec_take prune walk is shared with
     * ai_filter_incomplete_build_units, which uses the same loop with a build-progress
     * test in place of the full-value test. */
    i = 0;
    if ((s32)M2C_FIELD(units, s32 *, GROW_ARRAY_COUNT) > 0) {
        offset = 0;
        do {
            unit = get_selectable_unit_at_queried_pos(M2C_FIELD(units, s32 *, GROW_ARRAY_ITEMS) + offset);
            removed = 0;
            if (unit != 0) {
                if ((u32)M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u16 *, SIM_ENT_MAX_VALUE) <=
                    (u32)M2C_FIELD(unit, u16 *, SIM_ENT_CUR_VALUE)) {
                    pair_vec_take(discarded + 2, units, i);
                    removed = 1;
                }
            } else {
                pair_vec_take(discarded, units, i);
                removed = 1;
            }
            if (removed == 0) {
                offset += 2;
                i++;
            }
        } while (i < (s32)M2C_FIELD(units, s32 *, GROW_ARRAY_COUNT));
    }
}

void ai_filter_incomplete_build_units(void *aiState, void *units) {
    void *get_selectable_unit_at_queried_pos(s32);
    M2C_UNK pair_vec_take(void *, void *, s32);
    u8 discarded[4];
    void *unit;
    s32 removed;
    s32 buildable;
    s32 i;

    /* Filter a pair_vec of candidate unit refs in place for the AI build-order chooser:
     * drop each entry whose unit no longer resolves, whose category is outside the
     * build-capable 7..19 range (SIM_ENT_UNIT_CATEGORY), or whose build progress is
     * already full (SIM_ENT_BUILD_PROGRESS == SIM_ENT_BUILD_PROGRESS_FULL). pair_vec_take
     * shifts the last element down on removal, so the index is not advanced after a drop
     * and the swapped-in entry is re-checked. aiState is passed by the caller but unused
     * here. NOTE (same execution): the 7..19 category switch is shared with
     * user_job_scout_collect_candidate_refs, ai_count_category_units,
     * ai_state_refresh_unit_census and user_map_event_45_handler, which do different
     * follow-up work; the in-place pair_vec_take removal is shared with ai_filter_full_health_units in
     * the same caller. No byte-identical twin. */
    i = 0;
    if ((s32)M2C_FIELD(units, s32 *, 8) > 0) {
        do {
            unit = get_selectable_unit_at_queried_pos(M2C_FIELD(units, s32 *, 4) + ((i - 1) * 2));
            removed = 0;
            if (unit != 0) {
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
                    buildable = 1;
                    break;
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                default:
                    buildable = 0;
                    break;
                }
                if (buildable == 0 || M2C_FIELD(unit, u8 *, SIM_ENT_BUILD_PROGRESS) == SIM_ENT_BUILD_PROGRESS_FULL) {
                    pair_vec_take(discarded + 2, units, i);
                    removed = 1;
                }
            } else {
                pair_vec_take(discarded, units, i);
                removed = 1;
            }
            if (removed == 0) {
                i++;
            }
        } while (i < (s32)M2C_FIELD(units, s32 *, 8));
    }
}

void ai_pick_order_unit(u8 *outRef, s32 aiState, void *candidates, u32 minAge, u32 maxAge, u8 *targetPos) {
    u8 *get_current_ref(void);
    s32 rng_get_frame_counter(void);
    void *get_selectable_unit_at_queried_pos(s32);
    M2C_UNK pair_vec_take(void *, void *, s32);
    void *get_unit_board_pos(void *, s32);
    s32 abs_i32(s32);
    s32 same_unit_ref(void *, void *);
    s32 rng_below(s32);
    extern u8 empty_action_desc[];
    u8 *out;
    u32 limit;
    s32 now;
    s32 best;
    s32 dx;
    u8 scratch[8];
    s32 i;
    s32 offset;
    u32 age;
    void *unit;
    u8 *pos;
    u8 *ref;
    s32 dist;

    /* Filters a candidate pair vector by unit activity age, then writes the ref of the
     * candidate nearest targetPos (or a random remaining one when targetPos is empty)
     * to outRef.  The Manhattan-distance nearest-candidate loop is the same execution
     * as the one in occ_grid_find_nearest_tile_target. */
    out = outRef;
    limit = minAge;
    maxAge = maxAge;
    targetPos = targetPos;
    ref = get_current_ref();
    scratch[6] = ref[0];
    scratch[7] = ref[1];
    now = rng_get_frame_counter();
    best = AI_PICK_MAX_DIST;
    i = M2C_FIELD(candidates, s32 *, 8) - 1;
    if (i >= 0) {
        offset = i * 2;
        do {
            unit = get_selectable_unit_at_queried_pos(M2C_FIELD(candidates, s32 *, 4) + offset);
            if (unit != NULL) {
                age = now - M2C_FIELD(unit, s32 *, UNIT_LAST_SEEN_TICK);
                if ((s32)maxAge > 0 && age > maxAge) {
                    pair_vec_take(scratch + 4, candidates, i);
                }
                if ((s32)limit > 0 && age < limit) {
                    pair_vec_take(scratch + 2, candidates, i);
                }
            } else {
                pair_vec_take(scratch, candidates, i);
            }
            offset -= 2;
            i--;
        } while (i >= 0);
    }
    if (targetPos[BOARD_POS_TILE_X] != empty_action_desc[BOARD_POS_TILE_X] || targetPos[BOARD_POS_TILE_Y] != empty_action_desc[BOARD_POS_TILE_Y]) {
        i = M2C_FIELD(candidates, s32 *, 8) - 1;
        if (i >= 0) {
            offset = i * 2;
            do {
                pos = get_unit_board_pos(get_selectable_unit_at_queried_pos(M2C_FIELD(candidates, s32 *, 4) + offset), 0);
                dx = abs_i32(pos[BOARD_POS_TILE_X] - targetPos[BOARD_POS_TILE_X]);
                dist = (u16)(dx + abs_i32(pos[BOARD_POS_TILE_Y] - targetPos[BOARD_POS_TILE_Y]));
                if (dist < best) {
                    best = dist;
                    ref = M2C_FIELD(candidates, u8 **, 4) + offset;
                    scratch[6] = ref[0];
                    scratch[7] = ref[1];
                }
                offset -= 2;
                i--;
            } while (i >= 0);
        }
    } else if (M2C_FIELD(candidates, s32 *, 8) > 0) {
        if (same_unit_ref(scratch + 6, get_current_ref()) != 0) {
            ref = M2C_FIELD(candidates, u8 **, 4) + rng_below(M2C_FIELD(candidates, s32 *, 8)) * 2;
            scratch[6] = ref[0];
            scratch[7] = ref[1];
        }
    }
    out[0] = scratch[6];
    out[1] = scratch[7];
}

/* Count enemy units of `category` whose board position is within `radius`
 * (Manhattan distance) of `origin`; with radius 0 every eligible unit counts.
 * The team-category census at +64 is cached on the AI state.
 * NOTE (same execution): func_02092644 runs this same gather/kind-filter/distance
 * loop and census write, but also pushes each accepted ref to an output list;
 * ai_count_category_units shares the gather/kind-filter core without the distance check. */
u8 ai_count_category_units_in_range(void *stateArg, s32 categoryArg, void *origin, u32 radius) {
    void *get_unit_board_pos(void *, s32);
    s32 abs_i32(s32);
    s32 distance;
    u8 count;
    long offset;
    void *state;
    s32 census;
    s32 i;
    s32 category;
    u8 valid;
    void *unitPos;
    s32 candidates[6];
    void *unit;
    void *unitPosTemp;

    state = stateArg;
    category = categoryArg;
    census = 0;
    count = 0;
    pair_vec_init(candidates, 1);
    collect_units_of_kind(get_other_team_state(state), category, candidates);
    i = 0;
    if (candidates[2] > 0) {
        offset = i;
        do {
            unit = get_selected_unit((void *)(candidates[1] + offset));
            if (unit) {
                switch (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, 352), void **, 8), u8 *, UNIT_RES_TYPE)) {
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
                    valid = 1;
                    break;
                default:
                    valid = 0;
                    break;
                }
                if (valid) {
                    if (category == TEAM_CATEGORY)
                        census = (s32)(u16)(census + 1);
                    if (radius) {
                        unitPosTemp = get_unit_board_pos(unit, 0);
                        unitPos = unitPosTemp;
                        distance = abs_i32(M2C_FIELD(unitPos, u8 *, 4) - M2C_FIELD(origin, u8 *, 4));
                        distance += abs_i32(M2C_FIELD(unitPos, u8 *, 5) - M2C_FIELD(origin, u8 *, 5));
                        if (radius >= (u32)(u16)distance)
                            count = (u8)(count + 1);
                    } else
                        count = (u8)(count + 1);
                }
            }
            offset += 2;
            i++;
        } while (i < candidates[2]);
    }
    if (census) {
        state = (u8 *)state + AI_STATE_BUILDABLE_COUNT;
        M2C_FIELD(state, s16 *, 0) = (s16)census;
    }
    array_entity_ref_slot_00(candidates);
    return count;
}

/* Snap a board position onto a same-floor-type tile inside the AI footprint around it.
 * The input position is copied first; the nearest footprint rectangle around it is
 * found, every tile of that rectangle is enumerated, and the first tile whose floor
 * type matches the original tile is written back into the input position. The
 * rectangle itself is returned for the caller's tile order (NULL if none matched).
 * NOTE (same execution): copy_byte_board_pos/init_byte_board_pos write the same
 * tagged ByteBoardPos layout, and the board-position list walk mirrors
 * collect_footprint_border_positions; both return paths share the same cleanup. */
void *find_matching_tile_in_footprint(void *unused, void *pos, s32 requireAdjacentUnit) {
    void copy_byte_board_pos(void *, void *);
    s32 func_020a34e8(s32, void *, void **, s32, s32);
    void stack_pos_list_init(void *, s32);
    void init_byte_board_pos(void *, u8, u8);
    void collect_footprint_border_positions(void *, void *, void *);
    s32 world_get_tile_type_at_pos(s32, void *);
    s32 board_pos_list_count(void *);
    void *func_020ef4b4(void *, s32);
    void stack_pos_list_destructor(void *);
    extern s32 g_current_floor;
    u8 originPos[8];
    void *footprint;
    u8 areaSize[8];
    u8 borderPositions[160];
    void *candidatePos;
    void *result;
    s32 originTileType;
    s32 i;
    s32 field;
    s32 tileType;

    copy_byte_board_pos(originPos, pos);
    footprint = NULL;
    if (func_020a34e8(g_current_floor, pos, &footprint, 1, requireAdjacentUnit) != 0) {
        stack_pos_list_init(borderPositions, 1);
        init_byte_board_pos(areaSize, (u8)((u8)(M2C_FIELD(footprint, u8 *, FOOTPRINT_CORNER_B_X) - M2C_FIELD(footprint, u8 *, FOOTPRINT_CORNER_A_X)) + 1),
                      (u8)((u8)(M2C_FIELD(footprint, u8 *, FOOTPRINT_CORNER_B_Y) - M2C_FIELD(footprint, u8 *, FOOTPRINT_CORNER_A_Y)) + 1));
        collect_footprint_border_positions(borderPositions, areaSize, footprint);
        originTileType = world_get_tile_type_at_pos(g_current_floor, originPos);
        for (i = 0; i < board_pos_list_count(borderPositions); i++) {
            field = g_current_floor;
            tileType = world_get_tile_type_at_pos(field, func_020ef4b4(borderPositions, i));
            if (tileType == originTileType) {
                candidatePos = func_020ef4b4(borderPositions, i);
                M2C_FIELD(pos, u8 *, 4) = M2C_FIELD(candidatePos, u8 *, 4);
                M2C_FIELD(pos, u8 *, 5) = M2C_FIELD(candidatePos, u8 *, 5);
                result = footprint;
                stack_pos_list_destructor(borderPositions);
                return result;
            }
        }
        stack_pos_list_destructor(borderPositions);
    }
    return NULL;
}

/* Scans the current floor's occupancy grid for the entry nearest targetPos that also matches the
 * tile-position signature and passes the field resource/cost query.  The winning position is copied
 * back into targetPos, its cost into *outCost, and the number of improving candidates is returned.
 * NOTE (same execution): the full-grid nearest-entry scan mirrors occ_grid_location_matcher_20718
 * (main_0207EAE0.c), whose category-9 branch walks the same grid the same way. */
s32 occ_grid_find_nearest_tile_target(s32 resourceKind, u8 *targetPos, u16 *outCost, s32 scanEnabled, s32 ignoreCostLimit) {
    M2C_UNK make_tile_pos_signature(void *, s32, void *);
    s32 pos_signatures_same_continent_group(s32, void *, void *);
    M2C_UNK field_query_resource_sum(void *, s32, u32 *, s32);
    s32 get_floor_tile_count(s32);
    void *floor_get_tile_pos(s32, s32);
    void init_byte_board_pos(void *, u8, u8);
    s32 abs_i32(s32);
    extern s32 data_02154fac;
    extern s32 g_current_floor;
    s32 dx;
    s32 foundCount;
    s32 bestDist;
    s32 manhattanDist;
    s32 tileY;
    s32 floor;
    s32 tileCount;
    s32 tileIndex8;
    u16 *outCostPtr;
    s32 resourceKindCopy;
    u8 candidatePos[8];
    u32 fieldCost;
    u8 candidateSig[8];
    u8 targetSig[8];
    u16 costLimit;
    s32 i;
    s32 bestIndex;
    u8 *bestTile;
    resourceKindCopy = resourceKind;
    ignoreCostLimit = ignoreCostLimit;
    foundCount = 0;
    outCostPtr = outCost;
    floor = g_current_floor;
    bestIndex = foundCount - 1;
    bestDist = 2147483647;
    ((void (*)(void *, s32, s32))init_byte_board_pos)(candidatePos, foundCount, foundCount);
    costLimit = *outCostPtr;
    tileCount = get_floor_tile_count(floor);
    if (tileCount < 1)
        return 0;
    if (scanEnabled != 0) {
        i = 0;
        if (tileCount > 0) {
            do {
                tileIndex8 = (u8)i;
                tileY = M2C_FIELD(floor_get_tile_pos(floor, tileIndex8), u8 *, 5);
                candidatePos[4] = M2C_FIELD(floor_get_tile_pos(floor, tileIndex8), u8 *, 4);
                candidatePos[5] = tileY;
                fieldCost = 0;
                field_query_resource_sum(candidatePos, 12, &fieldCost, resourceKindCopy);
                if (((ignoreCostLimit != 0) || (costLimit == 0) || (fieldCost <= costLimit)) && ((bestIndex == -1) || (fieldCost <= costLimit))) {
                    dx = abs_i32(candidatePos[4] - targetPos[4]);
                    manhattanDist = (u16)(dx + abs_i32(candidatePos[5] - targetPos[5]));
                    make_tile_pos_signature(candidateSig, data_02154fac, candidatePos);
                    make_tile_pos_signature(targetSig, data_02154fac, targetPos);
                    if (pos_signatures_same_continent_group(data_02154fac, candidateSig, targetSig) != 0 && (bestIndex == -1 || manhattanDist <= bestDist)) {
                        bestDist = manhattanDist;
                        bestIndex = i;
                        *outCostPtr = fieldCost;
                        foundCount = (u8)(foundCount + 1);
                    }
                }
                i++;
            } while (i < tileCount);
        }
    }
    if (bestIndex > -1) {
        bestTile = floor_get_tile_pos(floor, (u8)bestIndex);
        targetPos[4] = bestTile[4];
        targetPos[5] = bestTile[5];
    }
    return foundCount;
}

// Same execution as the original: only MWCC's Thumb register allocation of the
// initial x-delta (2-operand vs 3-operand sub) differs (99.0% byte match).
void func_02092cd0(void *arg0, void *arg1, void *arg2, s32 arg3) {
M2C_UNK func_0200d978(void *,void *,void *);
M2C_UNK func_0200e910(void *,void *,void *);
M2C_UNK func_0203c9d8(void *,void *,void *);
M2C_UNK func_0204f338(void *,void *);
M2C_UNK fx_sqrt_ptr_thunk(void *,void *);
M2C_UNK func_020f2a50(void *,s32,s32);
void fx_div_q12_by_q12(s32 *,s32 *,s32 *);
u32 spA0[2];
s32 sp9C[1];
s32 sp98[1];
s32 sp94[1];
s32 sp90[1];
s32 sp8C[2];
s32 sp88[1];
s32 sp84[1];
s32 sp80[1];
s32 sp7C[1];
s32 sp78[1];
s32 sp74[1];
s32 sp70[1];
s32 sp6C[1];
s32 sp68[1];
s32 sp64[1];
s32 sp60[1];
s32 sp5C[1];
s32 sp58[1];
s32 sp54[1];
s32 sp50[1];
s32 sp4C[1];
s32 sp48[1];
s32 sp44[1];
s32 sp40[1];
s32 sp3C[1];
s32 sp38[1];
s32 sp34[1];
s32 sp30[1];
s32 sp2C[1];
s32 sp28[1];
s32 sp24[1];
s32 sp20[1];
s32 sp1C[1];
s32 sp18[1];
s32 sp14[1];
s32 sp10[1];
s32 spC[1];
s32 sp8[1];
s32 sp4[1];
s32 sp0[1];
s32 var_r6, temp_r6;
s32 dy, dx;
func_020f2a50(spA0,0,0);
dy=M2C_FIELD(arg2,u8 *,5)-M2C_FIELD(arg1,u8 *,5);
dx=M2C_FIELD(arg1,u8 *,4);
dx=M2C_FIELD(arg2,u8 *,4)-dx;
M2C_FIELD(spA0,s16 *,4)=dx;
M2C_FIELD(spA0,s16 *,6)=dy;
dx=M2C_FIELD(spA0,s16 *,4);
*sp30=2048;
*sp9C=dx<<12;
*sp98=M2C_FIELD(spA0,s16 *,6)<<12;
func_0200e910(sp34,sp9C,sp30);
if ((*sp34>>12)>=1) { *sp28=2048;func_0200e910(sp2C,sp98,sp28);}
*sp88=*sp9C;func_0204f338(sp84,sp88);
*sp80=*sp9C;func_0204f338(sp7C,sp80);
func_0200d978(sp78,sp84,sp7C);
*sp74=*sp98;func_0204f338(sp70,sp74);
*sp6C=*sp98;func_0204f338(sp68,sp6C);
func_0200d978(sp64,sp70,sp68);
func_0200e910(sp60,sp78,sp64);
fx_sqrt_ptr_thunk(sp94,sp60);
*sp20=2048;func_0200e910(sp24,sp94,sp20);
var_r6=*sp24>>12;
*sp5C=*sp94;fx_div_q12_by_q12(sp58,sp9C,sp5C);
*sp54=*sp94;fx_div_q12_by_q12(sp50,sp98,sp54);
if(var_r6>=1){*sp18=2048;func_0200e910(sp1C,sp9C,sp18);var_r6=*sp1C>>12;}
if(var_r6>=1){*sp10=2048;func_0200e910(sp14,sp98,sp10);}
temp_r6=arg3<<12;
*sp4C=temp_r6;func_0200d978(sp48,sp98,sp4C);
*sp44=*sp48;*sp8=2048;func_0200e910(spC,sp44,sp8);
M2C_FIELD(spA0,s16 *,6)=*spC>>12;
*sp40=temp_r6;func_0200d978(sp3C,sp9C,sp40);
*sp38=*sp3C;*sp0=2048;func_0200e910(sp4,sp38,sp0);
M2C_FIELD(spA0,s16 *,4)=*sp4>>12;
M2C_FIELD(arg2,u8 *,4)=M2C_FIELD(arg1,u8 *,4)+M2C_FIELD(spA0,s16 *,4);
M2C_FIELD(arg2,u8 *,5)=M2C_FIELD(arg1,u8 *,5)+M2C_FIELD(spA0,s16 *,6);
func_0203c9d8(sp8C,arg2,arg1);
}

/* Divides the Q12 fixed-point *value by an already-Q12 divisor and writes the quotient
 * back into both *value and *out. NOTE (same execution): fx_div_q12_by_int performs the
 * same divide-and-write-both body, but scales an integer count to Q12 first. */
void fx_div_q12_by_q12(s32 *out, s32 *value, s32 *divisor) {
    s32 fixed_div_q12(s32, s32);
    s32 quotient;

    quotient = fixed_div_q12(*value, *divisor);
    *value = quotient;
    *out = quotient;
}

void ai_order_marker_remove_by_kind(void *bodyEffect, s32 markerKind) {
    s32 i;
    void *queue;
    s32 count;
    s32 entryKind;

    /* Erase and free every order marker of the requested kind from the body
     * effect's issued-order queue; erasing shifts later entries down, so rewind i
     * after a match. NOTE (same execution): user_army_squad_body_effect_release
     * drains this same queue from the front without filtering on marker kind. */
    i = 0;
    queue = *(void **)((u8 *)bodyEffect + AI_STATE_EFFECT_QUEUE);
    count = *(s32 *)((u8 *)queue + GFX_LIST_COUNT);
    if (count > 0) {
        do {
            entryKind = *(s32 *)*(*(u32 **)((u8 *)queue + GFX_LIST_ENTRIES) + i);
            if (entryKind != markerKind) {
                goto next;
            }
            array_s32_erase_at(queue, i);
            effect_free();
            i -= 1;
        next:
            i += 1;
            queue = *(void **)((u8 *)bodyEffect + AI_STATE_EFFECT_QUEUE);
            count = *(s32 *)((u8 *)queue + GFX_LIST_COUNT);
        } while (i < count);
    }
}
