/* 11 functions from 0x02095E50 to 0x02096C4C (main), found by ds-decomp. */
#include "common.h"
typedef struct {
    u8 x;
} Unk961Byte;
extern s32 g_move_order_default_param, g_effect_alloc_desc;

#pragma thumb on

#pragma cplusplus on
extern "C" void *get_other_team_state(void *);
extern "C" void *get_current_ref();
extern "C" s32 same_unit_ref(void *, void *);
extern "C" s32 get_selected_unit(void *);
extern "C" s32 get_unit_board_pos(s32, s32);
extern "C" void *find_squad_at_query_pos(s32, Vec2b);
extern "C" void vector2u8_init(void *);
extern "C" s32 squad_prune_missing_unit_refs(s32, Unk961Byte);
extern "C" s32 entity_ref_list_copy_ctor(s32 *, s32);
extern "C" s32 func_0209c39c(void *, void *, s32);
extern "C" s32 make_move_order(u8, s32 *, s32 *, s32 *);
extern "C" s32 submit_command(s32, s32, s32, s32);
extern "C" s32 func_020ec728(s32 *);
extern "C" void gfx_list_init(void *, void *, s32, s32);
extern "C" void team_collect_units_of_category(void *, s32, void *);
extern "C" void func_020eed0c(void *);
extern "C" s32 find_entity_id_at_board_pos(void *, Vec2b);
extern "C" void ai_group_set_target_and_refresh_score(void *, s32, s32, void *);
extern "C" void func_020969a8(void *, s32, void *, void *);
extern "C" s32 ai_check_order_position(s32, void *);
extern "C" s32 init_byte_board_pos(s32 *, s32, s32);
extern "C" s32 copy_byte_board_pos(s32 *, s32);
extern "C" s32 ai_group_get_state(void *);
extern "C" s32 func_020961c0(void *arg0, Vec2b arg1, ...) {
    s32 sp54[6], sp30[9], sp28[2], sp20[2], sp18[2], sp10[2], sp8[2];
    void *unit;
    void *context;
    s32 flag = 0;
    s32 v, index;
    void *chosen, *p;
    volatile s32 result;
    /* Same execution as the target: scan the neighbour group, try to submit a
       command for the selected unit, otherwise pick a gfx/attack target. */
    result = 0;
    v = result;
    init_byte_board_pos(sp28, v, v);
    if (M2C_FIELD(arg0, u8 *, 61) == 0)
        return 0;
    context = get_other_team_state((u8 *)arg0 + 33);
    if (M2C_FIELD(context, u32 *, 144) < M2C_FIELD(ai_group_get_state(arg0), u16 *, 88) + 340U)
        return 0;
    if (same_unit_ref(&arg1, get_current_ref()) == 0)
        v = 1;
    else
        v = 0;
    if (v != flag && (p = (void *)get_selected_unit(&arg1)) != 0) {
        p = (void *)get_unit_board_pos((s32)p, 0);
        M2C_FIELD(sp28, u8 *, 4) = M2C_FIELD(p, u8 *, 4);
        M2C_FIELD(sp28, u8 *, 5) = M2C_FIELD(p, u8 *, 5);
        flag = 1;
        unit = find_squad_at_query_pos(M2C_FIELD(arg0, s32 *, 0), arg1);
        if (unit) {
            vector2u8_init(sp20);
            entity_ref_list_copy_ctor(sp54, squad_prune_missing_unit_refs((s32)unit, *(Unk961Byte *)((u8 *)arg0 + 33)));
            if (func_0209c39c(unit, sp20, 15)) {
                submit_command((s32)unit, make_move_order(M2C_FIELD(context, u8 *, 20), sp54, sp20, &g_move_order_default_param), flag, 20);
                func_020ec728(sp54);
                return 0;
            }
            func_020ec728(sp54);
        }
    }
    if (M2C_FIELD(sp28, u8 *, 4)) {
        gfx_list_init(sp30, &g_effect_alloc_desc, 2054, 1);
        team_collect_units_of_category(context, 13, sp30);
        if (sp30[2] > 0) {
            chosen = *(void **)sp30[1];
            v = 0;
            if (M2C_FIELD(M2C_FIELD(chosen, void **, 8), u16 *, 94) < M2C_FIELD(context, u32 *, 144) + 420U) {
                copy_byte_board_pos(sp18, (s32)sp28);
                if (ai_check_order_position(ai_group_get_state(arg0), sp18))
                    v = 1;
            }
            if (v) {
                if (!flag) {
                    copy_byte_board_pos(sp10, (s32)sp28);
                    ai_group_set_target_and_refresh_score(arg0, *(s32 *)sp30[1], 75, sp10);
                    result = 1;
                } else {
                    index = find_entity_id_at_board_pos((void *)M2C_FIELD(arg0, s32 *, 0), arg1);
                    if (index > -1) {
                        copy_byte_board_pos(sp8, (s32)sp28);
                        func_020969a8(arg0, index, chosen, sp8);
                        result = 1;
                    }
                }
            }
        }
        func_020eed0c(sp30);
    }
    return result;
}
#pragma cplusplus off
/* Writes the AI group's order value, request-count byte and target entity id, then
 * clears the order state and value when the count is zero so no order stays pending.
 * NOTE (same execution): no byte-identical twin of this setter is known; the
 * zero-count clear is the order reset used when a squad's AI unit request is
 * cancelled through this same function. */
void ai_group_order_set(void *group, s32 orderValue, u8 requestCount, s32 entityId) {
    M2C_FIELD(group, s32 *, AI_GROUP_ORDER_VALUE) = orderValue;
    M2C_FIELD(group, u8 *, AI_GROUP_REQUEST_COUNT) = requestCount;
    M2C_FIELD(group, s32 *, AI_GROUP_ENTITY_ID) = entityId;
    if (M2C_FIELD(group, u8 *, AI_GROUP_REQUEST_COUNT) == 0) {
        M2C_FIELD(group, s32 *, AI_GROUP_ORDER_VALUE) = 0;
        M2C_FIELD(group, s32 *, AI_GROUP_ORDER_STATE) = 0;
    }
}

s32 ai_group_can_issue_order(s32 group, void *orderItem) {
    M2C_UNK copy_byte_board_pos(M2C_UNK *, M2C_UNK);
    u32 occ_grid_find_nearest_tile_target(void *, void *, s16 *, s32, s32);
    u32 ai_count_category_one_units();
    s32 isUsable;
    s32 allowed;
    u32 spendable;
    M2C_UNK targetPos[2];
    s16 outCost;
    void *state;
    void *info;

    /* Allow the group's order only when it can pay for the item, the item is a
     * usable category with friendly units available, and any tile placement
     * finds a reachable tile. The 7..19 switch is the same execution as in
     * ai_count_category_units, ai_filter_incomplete_build_units and user_map_event_45_handler. */
    allowed = 1;
    state = (void *)ai_group_get_state(group);
    spendable = M2C_FIELD(state, u32 *, AI_STATE_RESOURCES);
    if ((u32)M2C_FIELD(state, u16 *, AI_STATE_RESOURCE_MIN) > spendable) {
        spendable = 0;
    }
    info = M2C_FIELD(orderItem, void **, 8);
    if (spendable < (u32)WORLD_VIEW_ITEM_PRICE(info)) {
        allowed = 0;
    } else {
        switch (WORLD_VIEW_ITEM_CATEGORY(info)) {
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
            isUsable = 1;
            break;
        default:
            isUsable = 0;
            break;
        }
        if (isUsable != 0) {
            /* The state load leaves the pointer in r0 for the no-arg call. */
            ai_group_get_state(group);
            if (ai_count_category_one_units() < 1) {
                allowed = 0;
            } else if ((WORLD_VIEW_ITEM_CATEGORY(M2C_FIELD(orderItem, void **, 8)) == AI_CAT_PLACE_TILE) &&
                       ((s32)M2C_FIELD((void *)ai_group_get_state(group), s32 *, AI_STATE_FLOOR_TILE_COUNT) > 0)) {
                copy_byte_board_pos(targetPos, group + AI_GROUP_ORDER_BOARD_POS);
                outCost = 0;
                if (occ_grid_find_nearest_tile_target((void *)ai_group_get_state(group), &targetPos, &outCost, 1, 0) < 1) {
                    allowed = 0;
                }
            }
        }
    }
    return allowed;
}

/* Handles a click on one of the group's own type-1 units: find the group entity
 * standing on the clicked tile, optionally snap the rally destination to the
 * nearest free tile from two identical occupancy-grid probes, and submit a move
 * order for that entity. The two matcher calls share the same execution and are
 * kept as separate statements; the generic sibling in main_0209A6D8.c is a much
 * larger dispatcher, so this handler has no byte-for-byte twin. */
void ai_group_click_own_unit_move_order(void *group, u8 *tile) {
    typedef Vec2b Pair;
    M2C_UNK get_unit_board_pos(s32, M2C_UNK);
    s32 occ_grid_nearest_entity_matcher(s32, s32, s32, s32, s32, s32);
    M2C_UNK get_selected_unit(void *);
    M2C_UNK get_query_param_pair();
    M2C_UNK field_query_resource_sum(void *, M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 find_entity_id_at_board_pos(void *, Pair);
    void ai_group_submit_move_order(void *, M2C_UNK, M2C_UNK);
    M2C_UNK pair_vec_init(M2C_UNK *, M2C_UNK);
    M2C_UNK array_entity_ref_slot_00(M2C_UNK *);
    M2C_UNK init_byte_board_pos(M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, M2C_UNK);
    extern volatile M2C_UNK g_field_manager;
    M2C_UNK queryRefs[6];
    M2C_UNK groupPos[2];
    M2C_UNK zeroPos[2];
    u32 nearbyCount;
    M2C_UNK emptyPos[2];
    M2C_UNK moveTarget[2];
    M2C_UNK queryScratch;
    s32 entityId;
    s32 hasSelectedUnit;
    register M2C_UNK fieldManager;
    M2C_UNK selectedUnit;
    M2C_UNK selectedUnitPos;

    copy_byte_board_pos(groupPos, (u8 *)group + AI_GROUP_BOARD_POS);
    init_byte_board_pos(zeroPos, 0, 0);
    hasSelectedUnit = 0;
    selectedUnit = get_selected_unit(tile);
    if (selectedUnit != 0) {
        selectedUnitPos = get_unit_board_pos((s32)selectedUnit, hasSelectedUnit);
        hasSelectedUnit = 1;
        M2C_FIELD(&queryScratch, u8 *, AI_QUERY_SCRATCH_SEL_X) = (u8)M2C_FIELD(selectedUnitPos, u8 *, 4);
        M2C_FIELD(&queryScratch, u8 *, AI_QUERY_SCRATCH_SEL_Y) = (u8)M2C_FIELD(selectedUnitPos, u8 *, 5);
    }
    entityId = find_entity_id_at_board_pos(M2C_FIELD(group, void **, 0), *(Pair *)tile);
    if (entityId > -1) {
        pair_vec_init(queryRefs, 1);
        nearbyCount = 0;
        field_query_resource_sum(groupPos, AI_GROUP_NEAR_RADIUS, &nearbyCount, get_query_param_pair());
        if ((hasSelectedUnit != 0) && (nearbyCount < AI_GROUP_NEAR_LIMIT)) {
            copy_byte_board_pos(emptyPos, (M2C_UNK)(void *)zeroPos);
            fieldManager = g_field_manager;
            if ((occ_grid_nearest_entity_matcher(g_field_manager, (s32)&queryScratch, (s32)(void *)emptyPos, 20, (s32)((u8 *)group + AI_GROUP_INFO_CATEGORY), AI_GROUP_MATCH_MODE_A) != 0) ||
                (occ_grid_nearest_entity_matcher(fieldManager, (s32)&queryScratch, (s32)(void *)emptyPos, 20, (s32)((u8 *)group) + AI_GROUP_INFO_CATEGORY, AI_GROUP_MATCH_MODE_B) != 0)) {
                M2C_FIELD(groupPos, u8 *, 4) = (u8)M2C_FIELD(&queryScratch, u8 *, AI_QUERY_SCRATCH_NEAREST_X);
                M2C_FIELD(groupPos, u8 *, 5) = (u8)M2C_FIELD(&queryScratch, u8 *, AI_QUERY_SCRATCH_NEAREST_Y);
            }
        }
        if ((hasSelectedUnit != 0) || (nearbyCount >= AI_GROUP_NEAR_LIMIT)) {
            copy_byte_board_pos(moveTarget, (M2C_UNK)(void *)groupPos);
            ai_group_submit_move_order(group, entityId, (M2C_UNK)moveTarget);
        }
        array_entity_ref_slot_00(queryRefs);
    }
}

/* Return an AI group's shared AI state: the group's +4 points at the squad,
 * whose +68 (SQUAD_AI_STATE) holds the AI state/team controller.
 * NOTE (same execution): byte-identical twin ai_controller_get_state in
 * main_0208BF90.c (the same squad -> AI-state fetch for a controller handle). */
s32 ai_group_get_state(void *group) {
    return M2C_FIELD(M2C_FIELD(group, void **, AI_CTRL_SQUAD_REF), s32 *, SQUAD_AI_STATE);
}

/* Return an AI group's squad query effect (a target manager): the group's +4
 * points at the squad, whose SQUAD_QUERY_STATE field holds the query/direction
 * effect used to track and pick target markers.
 * NOTE (same execution): byte-identical twin func_0208c1c8 in main_0208BF90.c
 * (the same squad -> query-effect fetch for a controller handle). */
s32 ai_group_get_query_state(void *group) {
    return M2C_FIELD(M2C_FIELD(group, void **, AI_CTRL_SQUAD_REF), s32 *, SQUAD_QUERY_STATE);
}

/* Command the AI group entity with the given id to move to the chosen board tile:
 * copy the destination pair, look the entity up by id, prune its squad of missing
 * units into a ref vector, build the move-order effect and submit it as command
 * kind 1 / subtype 20, then release the ref vector.  The make_move_order +
 * submit_command pair has the same execution as the wide move-order handler
 * func_020961c0 in this file and main_02094E78.c. */
void ai_group_submit_move_order(void *group, M2C_UNK targetEntityId, M2C_UNK moveTarget) {
    typedef Unk961Byte One;
    M2C_UNK make_move_order(u8, M2C_UNK *, M2C_UNK *, M2C_UNK *);
    void *get_other_team_state(void *);
    M2C_UNK submit_command(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK squad_prune_missing_unit_refs(M2C_UNK, One);
    M2C_UNK find_entity_by_id(M2C_UNK, M2C_UNK);
    M2C_UNK entity_ref_list_copy_ctor(M2C_UNK *, M2C_UNK);
    M2C_UNK array_entity_ref_slot_00(M2C_UNK *);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_move_order_default_param;
    M2C_UNK squadRefs[6];
    M2C_UNK targetPos[2];
    M2C_UNK targetEntity;

    copy_byte_board_pos(targetPos, moveTarget);
    targetEntity = find_entity_by_id(M2C_FIELD(group, M2C_UNK *, 0), targetEntityId);
    if (targetEntity != 0) {
        entity_ref_list_copy_ctor(squadRefs, squad_prune_missing_unit_refs(targetEntity, *(One *)((u8 *)group + AI_GROUP_INFO_CATEGORY)));
        submit_command(targetEntity, make_move_order(M2C_FIELD(get_other_team_state((u8 *)group + AI_GROUP_INFO_CATEGORY), u8 *, TEAM_CATEGORY), squadRefs, targetPos, &g_move_order_default_param), 1, 20);
        array_entity_ref_slot_00(squadRefs);
    }
}

#pragma thumb on
/* Picks a walkable destination tile next to the target entity (id `target_id`) and
 * commands `entity` to move there; when the target is missing or the tile is blocked,
 * the failure/retry counters are bumped instead. get_other_team_state is a tail-call alias of
 * sim_dir_effect_get (identical execution), so the `ctx` lookup is just the floor context. */
void sim_approach_target_entity(void *entity, s32 target_id, void *hinted_pos) {
    s32 find_entity_by_id(s32, s32);
    void action_pick_target_pos_from_queried_unit(void *, void *);
    s32 copy_byte_board_pos(s32 *, s32);
    void *get_other_team_state(void *);
    s32 occ_grid_nearest_ground_type_matcher(void *, s32, s32, void *);
    void func_02093998(void *, s32, s32, void *, s32 *, s32);
    u32 floor_get_width(void *);
    u32 floor_get_height(void *);
    s32 world_tile_types_at_pos_match(void *, void *, void *);
    s32 abs_i32(s32);
    s32 ai_group_find_matching_squad(s32, s32, s32);
    void gfx_list_init(void *, void *, s32, s32);
    void team_collect_units_of_category(void *, s32, void *);
    void ptr_array_slot_00(void *);
    void make_tile_pos_signature(void *, void *, void *);
    s32 occ_grid_find_bare_part_location(void *, void *, u8, void *, s32);
    void *get_current_ref();
    void select_nearest_unit_capped(void *, s32, void *, s32, s32);
    s32 same_unit_ref(void *, void *);
    s32 func_02097374(void *, s32, void *, s32, s32);
    void *effect_alloc(s32, void *, s32);
    void array_s32_push(s32, void *);
    s32 get_floor_tile_count(void *);
    void ai_team_count_units_in_category(void *, s32, s32);
    s32 sim_team_get_id(s32);
    s32 squad_prune_missing_unit_refs(s32, Unk961Byte);
    s32 make_harvest_resource_order(s32, s32, void *);
    s32 submit_command(s32, s32, s32, s32);
    extern s32 g_default_pos_pair[], data_0214b6e0;
    extern void *g_current_floor, *data_02154fac;
    s32 candidate_list[9], target_pos[2], found_index, dest_pos[2], fallback_pos[2], ground_check_pos[2], aux_pos[2], search_pos[2], nearest_pos[2], dest_tagged[2], target_tagged[2], dest_for_query[2], dest_for_event[2], event_args[1];
    s32 error_flag, ground_found, turn_index, work;
    u8 max_retries;
    u32 amount;
    void *target_entity, *ctx, *floor, *node;
    ground_found = 0;
    error_flag = 0;
    target_entity = (void *)find_entity_by_id(M2C_FIELD(entity, s32 *, 0), target_id);
    if (!target_entity) {
        M2C_FIELD(entity, s32 *, 136)++;
        return;
    }
    action_pick_target_pos_from_queried_unit(target_pos, target_entity);
    found_index = -1;
    copy_byte_board_pos(dest_pos, (s32)hinted_pos);
    copy_byte_board_pos(fallback_pos, (s32)hinted_pos);
    copy_byte_board_pos(ground_check_pos, (s32)target_pos);
    ctx = get_other_team_state((u8 *)entity + 33);
    if (occ_grid_nearest_ground_type_matcher(ground_check_pos, 1, 4, g_default_pos_pair)) {
        M2C_FIELD(dest_pos, u8 *, 4) = M2C_FIELD(ground_check_pos, u8 *, 4);
        ground_found = 1;
        M2C_FIELD(dest_pos, u8 *, 5) = M2C_FIELD(ground_check_pos, u8 *, 5);
    }
    if (!ground_found && M2C_FIELD(dest_pos, u8 *, 4) < 1) {
        if (M2C_FIELD(entity, s32 *, 132) % 2 == 0) {
            M2C_FIELD(fallback_pos, u8 *, 4) = M2C_FIELD(entity, u8 *, 76);
            M2C_FIELD(fallback_pos, u8 *, 5) = M2C_FIELD(entity, u8 *, 77);
        } else {
            M2C_FIELD(fallback_pos, u8 *, 4) = M2C_FIELD(target_pos, u8 *, 4);
            M2C_FIELD(fallback_pos, u8 *, 5) = M2C_FIELD(target_pos, u8 *, 5);
        }
        copy_byte_board_pos(search_pos, (s32)fallback_pos);
        func_02093998(nearest_pos, ai_group_get_state(entity), 0, search_pos, &found_index, 1);
        M2C_FIELD(dest_pos, u8 *, 4) = M2C_FIELD(nearest_pos, u8 *, 4);
        M2C_FIELD(dest_pos, u8 *, 5) = M2C_FIELD(nearest_pos, u8 *, 5);
        if (found_index < 0) {
            M2C_FIELD(dest_pos, u8 *, 4) = M2C_FIELD(target_pos, u8 *, 4);
            M2C_FIELD(dest_pos, u8 *, 5) = M2C_FIELD(target_pos, u8 *, 5);
        }
        turn_index = M2C_FIELD(entity, s32 *, 132);
        if ((turn_index + 1) % 4 == 0)
            M2C_FIELD(dest_pos, u8 *, 4) = M2C_FIELD(dest_pos, u8 *, 4) + 3;
        else if ((turn_index + 2) % 4 == 0) {
            if (M2C_FIELD(dest_pos, u8 *, 4) > 4)
                M2C_FIELD(dest_pos, u8 *, 4) = M2C_FIELD(dest_pos, u8 *, 4) - 3;
        } else if ((turn_index + 3) % 4 == 0)
            M2C_FIELD(dest_pos, u8 *, 5) = M2C_FIELD(dest_pos, u8 *, 5) + 3;
        else if (M2C_FIELD(dest_pos, u8 *, 5) > 4)
            M2C_FIELD(dest_pos, u8 *, 5) = M2C_FIELD(dest_pos, u8 *, 5) - 3;
        if (M2C_FIELD(dest_pos, u8 *, 4) < 1)
            M2C_FIELD(dest_pos, u8 *, 4) = 1;
        if (M2C_FIELD(dest_pos, u8 *, 5) < 1)
            M2C_FIELD(dest_pos, u8 *, 5) = 1;
        if (M2C_FIELD(dest_pos, u8 *, 4) >= floor_get_width(g_current_floor))
            M2C_FIELD(dest_pos, u8 *, 4) = floor_get_width(g_current_floor) - 1;
        if (M2C_FIELD(dest_pos, u8 *, 5) > floor_get_height(g_current_floor))
            M2C_FIELD(dest_pos, u8 *, 5) = floor_get_height(g_current_floor) - 1;
        if (occ_grid_nearest_ground_type_matcher(dest_pos, 1, 7, &g_default_pos_pair)) {
            copy_byte_board_pos(dest_tagged, (s32)dest_pos);
            copy_byte_board_pos(target_tagged, (s32)target_pos);
            if (!world_tile_types_at_pos_match(g_current_floor, dest_tagged, target_tagged))
                goto failed;
            if (!M2C_FIELD(entity, u8 *, 57)) {
                if (M2C_FIELD(ctx, u32 *, 144) <= 1500 && (u16)(abs_i32(M2C_FIELD(dest_pos, u8 *, 4) - M2C_FIELD(entity, u8 *, 84)) +
                                                                abs_i32(M2C_FIELD(dest_pos, u8 *, 5) - M2C_FIELD(entity, u8 *, 85))) <= 15)
                    goto done;
                floor = (void *)ai_group_get_state(entity);
                amount = M2C_FIELD(floor, u32 *, 60);
                if (M2C_FIELD(floor, u16 *, 88) > amount)
                    amount = 0;
                if (amount > 355 && !ai_group_find_matching_squad(M2C_FIELD(entity, s32 *, 0), 20, 8)) {
                    gfx_list_init(candidate_list, &g_effect_alloc_desc, 2354, 1);
                    team_collect_units_of_category(ctx, 8, candidate_list);
                    if (candidate_list[2] > 0) {
                        make_tile_pos_signature(aux_pos, data_02154fac, target_pos);
                        if (occ_grid_find_bare_part_location(*(void **)candidate_list[1], dest_pos, 16, aux_pos, 0)) {
                            copy_byte_board_pos(dest_for_query, (s32)dest_pos);
                            node = get_current_ref();
                            select_nearest_unit_capped(event_args, ai_group_get_state(entity), dest_for_query, 11, 8);
                            if (same_unit_ref(node, event_args)) {
                                copy_byte_board_pos(dest_for_event, (s32)dest_pos);
                                func_02097374(entity, 8, dest_for_event, 81, 0);
                            }
                        }
                    }
                    ptr_array_slot_00(candidate_list);
                }
            }
            goto done;
        failed:
            error_flag = 1;
            goto done;
        } else {
            work = found_index;
            if (work > -1) {
                floor = (void *)ai_group_get_state(entity);
                node = effect_alloc(8, &data_0214b6e0, 130);
                if (node) {
                    M2C_FIELD(node, s32 *, 0) = 0;
                    M2C_FIELD(node, s32 *, 4) = work;
                }
                array_s32_push(M2C_FIELD(floor, s32 *, 116), node);
                M2C_FIELD(entity, s32 *, 140)++;
            } else {
                error_flag = 1;
                max_retries = (u8)get_floor_tile_count(g_current_floor);
                ai_team_count_units_in_category(ctx, 9, 0);
                if (M2C_FIELD(entity, u8 *, 52) < max_retries)
                    M2C_FIELD(entity, u8 *, 52)++;
            }
        }
    }
done:
    if (!error_flag) {
        M2C_FIELD(entity, s32 *, 132)++;
        work = sim_team_get_id((s32)ctx);
        turn_index = squad_prune_missing_unit_refs((s32)target_entity, *(Unk961Byte *)((u8 *)entity + 33));
        submit_command((s32)target_entity, make_harvest_resource_order(work, turn_index, dest_pos), 1, 20);
    } else
        M2C_FIELD(entity, s32 *, 136)++;
}
void func_020969a8(void *a, s32 b, void *c, void *d) {
s32 func_020f2bd4(s32 *,s32); void func_020f2ba0(void *);
s32 func_0209e3c8(s32,s32); s32 func_0209b778(void *,void *);
void func_02096c4c(void *,void *,void *,void *);
s32 squad_prune_missing_unit_refs(s32,Unk961Byte); s32 entity_ref_list_copy_ctor(s32 *,s32);
s32 func_02087308(void *); u32 func_0208af10(s32);
void entity_build_sprite_ref_from_parent(void *,s32); void func_02057b10(void *,void *,void *);
s32 occ_grid_find_bare_part_location(void *,void *,u8,void *,s32);
void *func_020875c8(void *); s32 sim_team_get_id();
s32 make_construct_structure_order(s32,void *,void *,void *); s32 func_0209b598(s32,s32,s32,s32);
s32 ai_count_category_units(s32,s32,s32); u32 ai_state_count_floor_slots(s32,s32);
s32 action_query_pos_has_no_unit(void *,void *); void func_0209c348(void *,s32,s32);
s32 func_0209e744(s32,void *,s32,s32 *,s32,s32);
s32 func_0209e588(s32,void *,s32,s32,s32,s32,s32);
s32 func_020ec728(s32 *);
extern s32 g_default_pos_pair[];
s32 sp68[6],sp60[2],sp58[2],sp50[2],sp4c,sp44[2],sp3c[2],sp34[2],sp2c[2],sp24[2],sp1c[2],sp14[2];
register s32 n; register void *unit; s32 flag, v, kind; u8 radius; u32 amount;
func_020f2bd4(sp60,(s32)d);
unit=(void *)func_0209e3c8(M2C_FIELD(a,s32 *,0),b);
flag=0; n=0;
if (unit == 0) goto end;
if (!(u8)M2C_FIELD(M2C_FIELD(unit,void **,32),s32 *,8)) goto end;
func_020f2ba0(sp58);
if (!func_0209b778(unit,sp58)) return;
if (!M2C_FIELD(sp60,u8 *,4)) {M2C_FIELD(sp60,u8 *,4)=M2C_FIELD(sp58,u8 *,4); M2C_FIELD(sp60,u8 *,5)=M2C_FIELD(sp58,u8 *,5);}
func_020f2bd4(sp44,(s32)sp58); func_02096c4c(a,c,sp60,sp44);
entity_ref_list_copy_ctor(sp68,squad_prune_missing_unit_refs((s32)unit,*(Unk961Byte *)((u8 *)a+33)));
v=func_02087308((u8 *)unit+52);
kind=M2C_FIELD(M2C_FIELD(c,void **,8),u8 *,92);
if(kind==17) flag=1;
if(kind!=11 && kind!=12 && kind!=10) goto skip_random;
{
amount=func_0208af10(10); if(amount>8) {n=2; if(M2C_FIELD(M2C_FIELD(c,void **,8),u8 *,92)==10)n=1;} else if(amount>2)n=1;
}
skip_random: entity_build_sprite_ref_from_parent(sp50,v);
if(M2C_FIELD(M2C_FIELD(c,void **,8),u8 *,92)==16)func_02057b10(sp3c,sp50,g_default_pos_pair);
radius=16;
if(M2C_FIELD(a,s32 *,140)<2 && M2C_FIELD(a,s32 *,128)>10)radius+=12;
if(M2C_FIELD(M2C_FIELD(c,void **,8),u8 *,92)==10) { radius+=8;
M2C_FIELD(a,u8 *,63)=0; }
if(flag || occ_grid_find_bare_part_location(c,sp60,radius,sp50,n)) {
func_020875c8((u8 *)a+33);
func_0209b598((s32)unit,make_construct_structure_order(sim_team_get_id(),sp68,c,sp60),1,M2C_FIELD(M2C_FIELD(c,void **,8),u8 *,92));
M2C_FIELD(a,s32 *,124)++;
v=M2C_FIELD(func_02096578(a),s32 *,84); if(v!=M2C_FIELD(M2C_FIELD(c,void **,8),u8 *,92))M2C_FIELD(func_02096578(a),s32 *,84)=20;
M2C_FIELD(M2C_FIELD(a,void **,68),s32 *,8)=0; M2C_FIELD(M2C_FIELD(a,void **,68),u8 *,12)=0; M2C_FIELD(a,s32 *,108)=0;
} else {
M2C_FIELD(a,s32 *,128)++;
if((u32)ai_count_category_units(func_02096578(a),10,0)>=4)M2C_FIELD(a,u8 *,63)=1;
M2C_FIELD(M2C_FIELD(a,void **,68),s32 *,8)=0; M2C_FIELD(M2C_FIELD(a,void **,68),u8 *,12)=0;
func_02057b10(sp34,sp50,g_default_pos_pair);
if(occ_grid_find_bare_part_location(c,sp60,16,sp50,0)) {
n=0; if(M2C_FIELD(a,u8 *,62)) {func_020f2bd4(sp2c,(s32)sp60); if(!action_query_pos_has_no_unit(unit,sp2c))n=1;}
if(n) {amount=ai_state_count_floor_slots(func_02096578(a),-1); if(!M2C_FIELD(unit,u8 *,93) && amount>=4) {
s32 ok;
sp4c=0; func_020f2bd4(sp24,(s32)sp60);
ok=func_0209e744(ai_group_get_query_state(a),sp24,3,&sp4c,0,-1);
if(n) {func_020f2bd4(sp1c,(s32)sp60); sp4c=func_0209e588(ai_group_get_query_state(a),sp1c,3,1,1,4,0);}
(void)ok;
n=0; if(sp4c) {func_020f2bd4(sp14,(s32)sp60); if(!action_query_pos_has_no_unit(unit,sp14))n=1;}
if(n)func_0209c348(unit,sp4c,0);
}}
}
}
func_020ec728(sp68);
end: return;
}
#pragma thumb off
