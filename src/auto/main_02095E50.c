/* 11 functions from 0x02095E50 to 0x02096C4C (main), found by ds-decomp. */
#include "common.h"
typedef struct {
    u8 x;
} Unk961Byte;
extern s32 g_move_order_default_param, g_effect_alloc_desc;

#pragma thumb on
/*
 * Try to issue the primary special order on the nearest eligible unit around
 * an AI group's board tile: after resource and threat checks it searches for a
 * close target, then either dispatches the order through func_02097374 or
 * queues a marker effect. Returns nonzero only when an order is dispatched.
 * NOTE (same execution): ai_group_try_special_order runs the same AI
 * group/state query chain and board-position gather/dispatch sequence; the two
 * differ only in target selection (nearest unit here, category counts there)
 * and in the category/reserve/cost constants they use.
 */
s32 ai_group_try_order_on_nearest(void *group) {
    void *get_other_team_state(void *);
    u32 rng_below(s32);
    s32 ai_count_category_units(s32, s32, s32);
    u32 ai_count_category_units_in_range(s32, s32, void *, s32);
    s32 ai_check_order_position(s32, void *);
    void func_02093998(void *, s32, s32, void *, s32 *, s32);
    s32 func_02097374(void *, s32, void *, s32, s32);
    s32 ai_group_find_matching_squad(s32, s32, s32);
    void *effect_alloc(s32, void *, s32);
    void array_s32_push(s32, void *);
    M2C_UNK init_byte_board_pos(M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, M2C_UNK);
    extern s32 data_0214b6e0;
    s32 targetIndex;
    s32 groupPos[2], targetPos[2], queryPos[2], foundPos[2], farThreatPos[2], nearThreatPos[2], checkPos[2], orderPos[2];
    s32 v, reserve, team;
    u32 n;
    void *effect, *state;
    team = (s32)get_other_team_state((u8 *)group + AI_GROUP_CATEGORY);
    reserve = 355;
    if (rng_below(100) < 4)
        reserve = 60;
    if (ai_count_category_units(ai_group_get_state(group), AI_CAT_PRIMARY_ORDER, 0) && M2C_FIELD(ai_group_get_state(group), u8 *, AI_STATE_UNIT_COUNT) < 4)
        return 0;
    if (M2C_FIELD(M2C_FIELD(group, void **, AI_GROUP_TARGET_REF), s32 *, 8) != 0 ||
        M2C_FIELD(team, u32 *, TEAM_RESOURCES) <= (u32)(reserve + M2C_FIELD(ai_group_get_state(group), u16 *, AI_STATE_RESOURCE_MIN)))
        goto end;
    targetIndex = -1;
    copy_byte_board_pos(groupPos, (s32)(u8 *)group + AI_UNIT_POS);
    init_byte_board_pos(targetPos, 0, 0);
    copy_byte_board_pos(queryPos, (s32)groupPos);
    func_02093998(foundPos, ai_group_get_state(group), 3, queryPos, &targetIndex, 1);
    M2C_FIELD(targetPos, u8 *, 4) = M2C_FIELD(foundPos, u8 *, 4);
    M2C_FIELD(targetPos, u8 *, 5) = M2C_FIELD(foundPos, u8 *, 5);
    if (ai_group_find_matching_squad(M2C_FIELD(group, s32 *, 0), 20, AI_CAT_PRIMARY_ORDER))
        return 0;
    copy_byte_board_pos(farThreatPos, (s32)targetPos);
    if (ai_count_category_units_in_range(ai_group_get_state(group), AI_CAT_FAR_THREAT, farThreatPos, 0) < 1)
        v = 1;
    else
        v = 0;
    if (v)
        return 0;
    if (targetIndex > -1) {
        copy_byte_board_pos(nearThreatPos, (s32)targetPos);
        n = ai_count_category_units_in_range(ai_group_get_state(group), AI_CAT_PRIMARY_ORDER, nearThreatPos, 8);
        reserve = 0;
        team = 1;
        if (n != 0) {
            if (n < 3) {
                copy_byte_board_pos(checkPos, (s32)targetPos);
                if (ai_check_order_position(ai_group_get_state(group), checkPos))
                    reserve = team;
            }
            if (reserve == 0)
                team = 0;
        }
        if (team) {
            copy_byte_board_pos(orderPos, (s32)targetPos);
            return func_02097374(group, AI_CAT_PRIMARY_ORDER, orderPos, 50, 0);
        }
        if (n) {
            v = targetIndex;
            state = (void *)ai_group_get_state(group);
            effect = effect_alloc(8, &data_0214b6e0, 130);
            if (effect) {
                M2C_FIELD(effect, s32 *, 0) = 3;
                M2C_FIELD(effect, s32 *, 4) = v;
            }
            array_s32_push(M2C_FIELD(state, s32 *, AI_STATE_EFFECT_QUEUE), effect);
        }
    }
end:
    return 0;
}

/*
 * AI group special-order decision: count the primary/secondary/tertiary unit
 * categories, then, when the mix is right and the AI state can afford it, gather
 * that category's units, pick a target near the group's board position and
 * submit an order effect on it. Returns 1 when a new order was issued.
 * NOTE (same execution): the primary and secondary branches run the same
 * gather/pick/dispatch sequence with different category, reserve and cost
 * constants; the board-position copy is only placed on the other side of the
 * gather. The sibling ai_group_try_order_on_nearest shares the same query chain.
 */
s32 ai_group_try_special_order(void *group) {
    M2C_UNK make_research_upgrade_order(s32, M2C_UNK *);
    s32 sim_team_get_id(s32);
    void *get_current_ref();
    s32 same_unit_ref(void *, void *);
    void *get_other_team_state(void *);
    u32 rng_below(s32);
    void ai_pick_order_unit(void *, s32, void *, s32, s32, void *);
    u32 ai_count_category_units_in_range(s32, s32, void *, s32);
    void collect_units_by_category(s32, void *, s32);
    M2C_UNK query_enqueue_pending_effect();
    M2C_UNK pair_vec_init(M2C_UNK *, M2C_UNK);
    M2C_UNK array_entity_ref_slot_00(M2C_UNK *);
    M2C_UNK init_byte_board_pos(M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, M2C_UNK);
    s32 primaryUnits[6], secondaryUnits[6], groupPosA[2], groupPosB[2], queryPos[2], filteredPosA[2], filteredPosB[2];
    u8 chosenRef[6];
    s32 team;
    s32 primaryCount, secondaryCount, otherCount, orderIssued, cost;
    u32 resources;
    void *ref;
    init_byte_board_pos(queryPos, 0, 0);
    primaryCount = ai_count_category_units_in_range(ai_group_get_state(group), AI_CAT_PRIMARY_ORDER, queryPos, 0);
    init_byte_board_pos(queryPos, 0, 0);
    secondaryCount = ai_count_category_units_in_range(ai_group_get_state(group), AI_CAT_SECONDARY_ORDER, queryPos, 0);
    init_byte_board_pos(queryPos, 0, 0);
    otherCount = ai_count_category_units_in_range(ai_group_get_state(group), AI_CAT_TERTIARY_ORDER, queryPos, 0);
    ref = get_current_ref();
    chosenRef[4] = M2C_FIELD(ref, u8 *, 0);
    chosenRef[5] = M2C_FIELD(ref, u8 *, 1);
    team = (s32)get_other_team_state((u8 *)group + AI_GROUP_CATEGORY);
    if (otherCount + (primaryCount + secondaryCount) < 2)
        return 0;
    if (primaryCount == 0 && secondaryCount == 0)
        return 0;
    if (primaryCount > 1 && secondaryCount < primaryCount - 1 && (secondaryCount < 3 || secondaryCount < otherCount + 2)) {
        ref = (void *)ai_group_get_state(group);
        resources = M2C_FIELD(ref, u32 *, AI_STATE_RESOURCES);
        if (M2C_FIELD(ref, u16 *, AI_STATE_RESOURCE_MIN) > resources)
            resources = 0;
        if (resources > 355) {
            pair_vec_init(primaryUnits, 1);
            collect_units_by_category(ai_group_get_state(group), primaryUnits, AI_CAT_PRIMARY_ORDER);
            cost = 50000;
            if (rng_below(10) > 7)
                cost = 0;
            copy_byte_board_pos(groupPosA, (s32)((u8 *)group + 72));
            copy_byte_board_pos(filteredPosA, (s32)groupPosA);
            ai_pick_order_unit(chosenRef + 2, ai_group_get_state(group), primaryUnits, 100, cost, filteredPosA);
            chosenRef[4] = chosenRef[2];
            chosenRef[5] = chosenRef[3];
            array_entity_ref_slot_00(primaryUnits);
        }
    } else if (secondaryCount > 1) {
        ref = (void *)ai_group_get_state(group);
        resources = M2C_FIELD(ref, u32 *, AI_STATE_RESOURCES);
        if (M2C_FIELD(ref, u16 *, AI_STATE_RESOURCE_MIN) > resources)
            resources = 0;
        if (resources > 950) {
            pair_vec_init(secondaryUnits, 1);
            cost = 100000;
            if (rng_below(10) > 7)
                cost = 0;
            copy_byte_board_pos(groupPosB, (s32)((u8 *)group + 72));
            collect_units_by_category(ai_group_get_state(group), secondaryUnits, AI_CAT_SECONDARY_ORDER);
            copy_byte_board_pos(filteredPosB, (s32)groupPosB);
            ai_pick_order_unit(chosenRef, ai_group_get_state(group), secondaryUnits, 100, cost, filteredPosB);
            chosenRef[4] = chosenRef[0];
            chosenRef[5] = chosenRef[1];
            array_entity_ref_slot_00(secondaryUnits);
        }
    }
    if (same_unit_ref(chosenRef + 4, get_current_ref()) == 0)
        orderIssued = 1;
    else
        orderIssued = 0;
    if (orderIssued) {
        make_research_upgrade_order(sim_team_get_id(team), (s32 *)(chosenRef + 4));
        query_enqueue_pending_effect();
        return 1;
    }
    return 0;
}
