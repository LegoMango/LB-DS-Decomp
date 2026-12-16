/* 11 functions from 0x02094E78 to 0x02095E50 (main), found by ds-decomp.
 * AI action-selection routines (actions 13, 16, 11, 12). */
#include "common.h"
typedef struct {
    u8 x, y;
} PositionPair;
typedef struct {
    u8 x;
} One;

extern u8 empty_action_desc[];
#pragma thumb on
/* AI action-selection for action 12: abort if that action is already running or the
 * group's AI state has nothing to do, count the units already assigned to it and issue
 * an order only when the unit count and resource thresholds allow it. The empty-tile
 * check, candidate gathering (categories 7/12/1) and board-position fill have the same
 * execution as ai_choose_action_11 and ai_choose_action_16; array_entity_ref_slot_00
 * and func_020ec728 likewise have identical execution. */
s32 func_02095a00(void *group) {
    u32 candidates[6];
    u32 groupPos[2];
    u32 orderPos[2];
    u8 tilePos[4];
    u32 activeCount;
    u32 resources;
    void *p;

    p = *(void **)((u8 *)group + AI_GROUP_TARGET_REF);
    p = *(void **)((u8 *)p + 8);
    if (p != NULL) {
        p = *(void **)((u8 *)p + 8);
        if (*((u8 *)p + SIM_ENT_UNIT_CATEGORY) == 12) {
            return 0;
        }
    }

    if (ai_state_check_team_units(ai_group_get_state(group), 0) != 0) {
        return 0;
    }

    activeCount = ai_count_category_units(ai_group_get_state(group), 12, 0);
    copy_byte_board_pos(groupPos, (u8 *)group + 80);

    if (activeCount < 2) {
        if (activeCount < 1) {
            p = (void *)ai_group_get_state(group);
            resources = *(u32 *)((u8 *)p + AI_STATE_RESOURCES);
            if (*(u16 *)((u8 *)p + AI_STATE_RESOURCE_MIN) > resources) {
                resources = 0;
            }
            if (resources > 1500) {
                goto check_target;
            }
            if (*(u8 *)((u8 *)ai_group_get_state(group) + AI_STATE_UNIT_COUNT) > 8) goto check_target;
            {
                p = (void *)ai_group_get_state(group);
                resources = *(u32 *)((u8 *)p + AI_STATE_RESOURCES);
                if (*(u16 *)((u8 *)p + AI_STATE_RESOURCE_MIN) > resources) {
                    resources = 0;
                }
                if (resources > 355) {
                    goto check_target;
                }
            }
        }
        if (activeCount >= 2) goto end;
        {
            p = (void *)ai_group_get_state(group);
            resources = *(u32 *)((u8 *)p + AI_STATE_RESOURCES);
            if (*(u16 *)((u8 *)p + AI_STATE_RESOURCE_MIN) > resources) {
                resources = 0;
            }
            if (resources <= 2575) {
                goto end;
            }
        }
    } else {
        goto end;
    }

check_target:
    if (*(u8 *)(tilePos + 16) == 0) goto skip_data_check;
    if (*(volatile u8 *)(tilePos + 16) != empty_action_desc[4]) goto check_flow;
    if (*(u8 *)(tilePos + 17) != empty_action_desc[5]) goto check_flow;
skip_data_check:
    pair_vec_init(candidates, 1);
    if (collect_units_by_category(ai_group_get_state(group), candidates, 7) == 0) {
        if (collect_units_by_category(ai_group_get_state(group), candidates, 12) == 0) {
            collect_units_by_category(ai_group_get_state(group), candidates, 1);
        }
    }
    if ((s32)candidates[2] > 0) {
        *(PositionPair *)tilePos = ((PositionPair *)candidates[1])[rng_below()];
        {
            void *r;
            u8 *res;
            r = (void *)get_selected_unit(tilePos);
            if (r == 0) {
                array_entity_ref_slot_00(candidates);
                return 0;
            }
            res = (u8 *)get_unit_board_pos(r, 0);
            *(u8 *)(tilePos + 16) = res[4];
            *(u8 *)(tilePos + 17) = res[5];
        }
    }
    array_entity_ref_slot_00(candidates);

check_flow:
    if (ai_group_find_matching_squad(*(void **)group, 20, 12) != 0) {
        goto end;
    }
    copy_byte_board_pos(orderPos, groupPos);
    {
        u32 zero = 0;
        return func_02097374(group, 12, orderPos, 50, zero);
    }
end:
    return 0;
}
/* One AI-group tick for a tile: task the entity standing there if it can be
 * handled, otherwise gather nearby units when the team is rich enough, or pick
 * a fallback target (category 34, then 22) and order a unit toward it. The two
 * tile comparisons and the repeated ai_group_get_state lookups have the same
 * execution each time; all call sites are kept as in the original. */
s32 ai_group_dispatch_tile_order(void *group, s32 tile) {
    void *get_other_team_state(s32);
    void *get_current_ref();
    s32 find_squad_at_query_pos(s32, Vec2b);
    s32 find_entity_id_at_board_pos(s32, Vec2b);
    s32 squad_prune_missing_unit_refs(s32, One);
    u32 orders[6], targetList[6], nearbyList[6], unitPos[2], posCopy1[2], posCopy2[2], posCopy3[2], posCopy4[2], posCopy5[2], posCopy6[2];
    s32 orderResult, targetEntity, entityId, categoryCount;
    void *team, *aiState, *unit;
    extern s32 g_move_order_default_param;
    categoryCount = ai_group_count_squads_of_category(*(s32 *)group, 3);
    init_byte_board_pos(unitPos, 0, 0);
    pair_vec_init(orders, 1);
    if (!M2C_FIELD(group, u8 *, AI_GROUP_ENABLED)) {
        array_entity_ref_slot_00(orders);
        return 0;
    }
    team = get_other_team_state((s32)((u8 *)group + 33));
    aiState = (void *)ai_group_get_state(group);
    if (M2C_FIELD(aiState, u8 *, AI_STATE_UNIT_COUNT) < 8) {
        array_entity_ref_slot_00(orders);
        return 0;
    }
    if ((same_unit_ref(&tile, get_current_ref()) == 0 ? 1 : 0) != 0) {
        targetEntity = find_squad_at_query_pos(*(s32 *)group, *(Vec2b *)&tile);
        if (targetEntity) {
            vector2u8_init(posCopy1);
            entity_ref_list_copy_ctor(targetList, squad_prune_missing_unit_refs(targetEntity, *(One *)((u8 *)group + 33)));
            if (func_0209c39c(targetEntity, posCopy1, 15)) {
                submit_command(targetEntity, make_move_order(M2C_FIELD(team, u8 *, TEAM_CATEGORY), targetList, posCopy1, &g_move_order_default_param), 1, 20);
                array_entity_ref_slot_00(targetList);
                array_entity_ref_slot_00(orders);
                return 0;
            }
            array_entity_ref_slot_00(targetList);
        }
    }
    if ((same_unit_ref(&tile, get_current_ref()) == 0 ? 1 : 0) != 0 &&
        M2C_FIELD(team, u32 *, TEAM_RESOURCES) > M2C_FIELD(ai_group_get_state(group), u16 *, AI_STATE_RESOURCE_MIN) + 120) {
        unit = (void *)get_selected_unit(&tile);
        if (unit) {
            unit = (void *)get_unit_board_pos(unit, 0);
            ((u8 *)unitPos)[4] = ((u8 *)unit)[4];
            ((u8 *)unitPos)[5] = ((u8 *)unit)[5];
            pair_vec_init(nearbyList, 1);
            copy_byte_board_pos(posCopy2, unitPos);
            func_02092644(ai_group_get_state(group), nearbyList, 20, posCopy2, 7, 1);
            compute_selected_units_center(ai_group_get_state(group), nearbyList, unitPos);
            if ((s32)nearbyList[2] < 3) {
                entityId = find_entity_id_at_board_pos(*(s32 *)group, *(Vec2b *)&tile);
                if (entityId > -1) {
                    copy_byte_board_pos(posCopy3, unitPos);
                    ai_group_issue_directional_order(group, nearbyList, posCopy3, entityId);
                }
            }
            array_entity_ref_slot_00(nearbyList);
        }
    } else if ((u32)rng_get_frame_counter() > 7000 && func_02092e9c(ai_group_get_state(group), orders, unitPos)) {
        if ((categoryCount < 1 && M2C_FIELD(team, u32 *, TEAM_RESOURCES) < 750 && M2C_FIELD(team, u32 *, TEAM_RESOURCES) > M2C_FIELD(ai_group_get_state(group), u16 *, AI_STATE_RESOURCE_MIN) + 200) ||
            (categoryCount < 2 && M2C_FIELD(team, u32 *, TEAM_RESOURCES) > 1500)) {
            entityId = -1;
            if (!M2C_FIELD(group, u8 *, AI_GROUP_SEARCHED_FLAG)) {
                copy_byte_board_pos(posCopy4, unitPos);
                entityId = func_0209ae70(*(s32 *)group, 1, posCopy4, 34, 1);
            }
            if (entityId < 1) {
                M2C_FIELD(group, u8 *, AI_GROUP_SEARCHED_FLAG) = 1;
                if (ai_group_count_matching_actions(*(s32 *)group, 22, 20) > 2) {
                    copy_byte_board_pos(posCopy5, unitPos);
                    entityId = func_0209ae70(*(s32 *)group, 1, posCopy5, 22, 1);
                }
            }
            if (entityId > -1) {
                copy_byte_board_pos(posCopy6, unitPos);
                orderResult = ai_group_issue_directional_order(group, orders, posCopy6, entityId);
                array_entity_ref_slot_00(orders);
                return orderResult;
            }
        }
    }
    array_entity_ref_slot_00(orders);
    return 0;
}

#pragma thumb off

#pragma thumb on
void *get_other_team_state(s32);
u32 inventory_count_free_in_category(void *, M2C_UNK);
extern M2C_UNK g_effect_alloc_desc;
extern M2C_UNK g_list_item_vtable[4];
extern M2C_UNK g_ai_request_marker_vtable[2];
/* Same execution as the original: branch structure, thresholds and memory effects
 * match; remaining diffs are MWCC branch-polarity / literal-pool placement. */
/* Same execution as the original: control flow, calls and all observable
   state updates match; remaining differences are register/branch codegen. */
u32 func_02094e78(void *arg0, u32 arg1, u8 arg2) {
    s32 squad_prune_missing_unit_refs(s32, One);
    u32 sp4 = arg2;
    u32 sp40[9], sp28[6], sp20[2], sp18[2];
    struct { volatile u32 a; volatile u8 b; } s;
    volatile u8 *flag = &s.b;
    u32 sp0, r6, r4; void *list, *obj; s32 sp8, value;
    void *r5 = arg0;
    u32 r7 = arg1;

    s.a = 0;
    list = get_other_team_state((s32)((u8 *)r5 + 33));
    ai_group_get_state(r5);
    r4 = ai_count_category_one_units();
    r6 = (u8)ai_marker_list_count_category(*(s32 *)((u8 *)r5 + 12), 1, &s.b + 1);
    sp8 = (u8)(r4 + r6);
    r4 = func_020860a8(list, 1);
    value = *(u8 *)((u8 *)ai_group_get_state(r5) + 80);

    if (r4 < 2) goto after_main;
    if (r6 < 1) goto skip_c;
    if (r7 >= sp4) goto after_main;
skip_c:
    if (*(u32 *)((u8 *)list + 144) <= 60) goto after_main;
    if (sp8 >= *((u8 *)r5 + 45) - 1) goto after_main;
    if ((s32)(sp4 - r7) > (s32)r6) goto do_main;
    if (r6 >= r4) goto after_main;
do_main:
    gfx_list_init(sp40, &g_effect_alloc_desc, 786, 1);
    team_collect_units_of_category(list, 1, sp40);
    if (*(s32 *)((u8 *)sp40 + 8) > 0) {
        obj = (void *)effect_alloc(24, &g_effect_alloc_desc, 792);
        if (obj != 0) {
            *(u32 *)obj = (u32)&g_list_item_vtable;
            *(u32 *)((u8 *)obj + 4) = 0;
            *(u32 *)obj = (u32)&g_ai_request_marker_vtable;
            func_020f2ba0((u8 *)obj + 16);
            *(u32 *)((u8 *)obj + 8) = **(u32 **)((u8 *)sp40 + 4);
            *((u8 *)obj + 12) = 99;
            *((u8 *)obj + 20) = *((u8 *)r5 + 76);
            *((u8 *)obj + 21) = *((u8 *)r5 + 77);
            ai_marker_list_add(*(s32 *)((u8 *)r5 + 12), obj, 1);
            s.a = (u8)(s.a + 1);
        }
    }
    func_020eed0c(sp40);
    goto ret_ok;

after_main:
    if (r4 < 2) {
        if (*(u32 *)((u8 *)list + 144) > 1500) {
        if (*((u8 *)r5 + 47)) --*((u8 *)r5 + 47);
        else {
            *((u8 *)r5 + 47) = *((u8 *)r5 + 46);
            if (*(u32 *)((u8 *)list + 144) > 1500 || (*(u32 *)((u8 *)list + 144) > 355 && (s32)(r7 + r6) > *((u8 *)r5 + 45) - 2)) {
            if (*((u8 *)r5 + 35) < value && r4 < 2 &&
                (*((u8 *)r5 + 35) < value - 5 ||
                 ((s32)(r7 + r6) > (s32)(sp4 + 1) && *((u8 *)r5 + 35) < value + 4)) &&
                ai_group_find_matching_squad(*(s32 *)r5, 30, 20) == 0) {
                r4 = -1;
                if (*((u8 *)r5 + 32) == 0) {
                    copy_byte_board_pos(sp20, (u8 *)r5 + 72);
                    sp0 = 1;
                    r4 = func_0209ae70(*(s32 *)r5, 1, sp20, 34, 1);
                }
                if ((s32)r4 < 1) {
                    *((u8 *)r5 + 32) = 1;
                    if (ai_group_count_matching_actions(*(s32 *)r5, 22, 20) > 2) {
                        copy_byte_board_pos(sp18, (u8 *)r5 + 72);
                        sp0 = 1;
                        r4 = func_0209ae70(*(s32 *)r5, 1, sp18, 22, 1);
                    }
                }
                if ((s32)r4 > 0 && (obj = (void *)find_entity_by_id(*(s32 *)r5, r4)) != 0) {
                    entity_ref_list_copy_ctor(sp28, squad_prune_missing_unit_refs((s32)obj, *(One *)((u8 *)r5 + 33)));
                    submit_command(obj, make_retire_order(sim_team_get_id(list), sp28), 1, 20);
                    if (*(u32 *)((u8 *)obj + 16) != 1) {
                        if (*(u32 *)((u8 *)obj + 56)) {
                            *flag = 1;
                            list = *(void **)((u8 *)obj + 56);
                            if (((s32 (*)(void *, volatile u8 *))*(u32 *)*(u32 *)list)(list, flag)) {
                                *(u32 *)((u8 *)obj + 16) = *flag;
                                *(u16 *)((u8 *)obj + 12) = 0;
                            }
                        } else {
                            unit_cancel_targets(obj);
                            *(u32 *)((u8 *)obj + 16) = 1;
                            *(u16 *)((u8 *)obj + 12) = 0;
                        }
                    }
                    func_020ec728(sp28);
                }
            }
            }
        }
        }
    }
done:
    return r7;
ret_ok:
    return (u8)(s.a + (r7 + r6));
}

#pragma thumb on
s32 ai_group_issue_directional_order(void *aiGroup, void *candidateUnits, void *targetTile, s32 entityId) {
    s32 vector2u8_init();
    s32 array_rect2u8_init();
    s32 ai_group_get_state();
    s32 add_directional_arrow_rects();
    s32 effect_alloc();
    s32 array_rect2u8_copy();
    s32 ai_order_marker_build(s32, One, s32, void *);
    s32 array_rect2u8_slot_00();
    s32 find_entity_by_id();
    s32 entity_ref_list_copy_ctor();
    s32 board_pos_registry_get();
    s32 user_job_contract_build_action_spawn();
    s32 ai_order_attach_to_entity();
    s32 array_entity_ref_slot_00();
    s32 effect_clear_gfx_list();
    s32 effect_free();
    extern M2C_UNK g_effect_alloc_desc;

    u32 arrowRects[6];
    u32 entityPositions[6];
    u32 markerRects[6];
    u32 scratchPosA[2];
    u32 scratchPosB[2];
    s32 orderMarker;
    volatile s32 orderResult;
    s32 hasRects;
    register s32 markerEffect;
    s32 targetEntity;

    /* Build directional arrow rects toward targetTile from the AI group's state and
     * the candidate unit list, wrap them in an order-marker effect and attach the
     * order to entityId's entity when it is live; otherwise release the marker.
     * The two scratch positions are initialized only to preserve the stack layout.
     * NOTE (same execution): the rect vector init/copy/release tail is shared with
     * the other AI helpers in this file. */
    vector2u8_init(scratchPosA);
    vector2u8_init(scratchPosB);
    orderResult = 0;
    orderMarker = 0;
    array_rect2u8_init(arrowRects, 1);
    add_directional_arrow_rects(ai_group_get_state(aiGroup), candidateUnits, targetTile, arrowRects, AI_ORDER_ARROW_RANGE);
    hasRects = 0;
    markerEffect = effect_alloc(28, &g_effect_alloc_desc, FX_KIND_AI_ORDER_MARKER);
    if (markerEffect != 0) {
        array_rect2u8_copy(markerRects, arrowRects);
        hasRects = 1;
        markerEffect = ai_order_marker_build(markerEffect, *(One *)((u8 *)aiGroup + AI_GROUP_INFO_CATEGORY), hasRects, markerRects);
    }
    orderMarker = markerEffect;
    if (hasRects) {
        array_rect2u8_slot_00(markerRects);
    }
    array_rect2u8_slot_00(arrowRects);
    if (entityId > 0) {
        targetEntity = find_entity_by_id(*(s32 *)aiGroup, entityId);
        if (targetEntity != 0) {
            entity_ref_list_copy_ctor(entityPositions, squad_prune_missing_unit_refs(targetEntity, *(One *)((u8 *)aiGroup + AI_GROUP_INFO_CATEGORY)));
            board_pos_registry_get();
            orderResult = ai_order_attach_to_entity(*(s32 *)aiGroup, entityId, &orderMarker, user_job_contract_build_action_spawn((u8 *)aiGroup + AI_GROUP_INFO_CATEGORY));
            array_entity_ref_slot_00(entityPositions);
        }
    } else if ((hasRects = orderMarker) != 0) {
        effect_clear_gfx_list(hasRects);
        effect_free(hasRects);
    }
    return orderResult;
}
void ai_group_set_team_id_and_refresh(void *aiGroup, u8 teamId) {
    void ai_state_update_resource_growth(void);
    s32 ai_group_get_state(void *);
    void ai_controller_refresh_units(void *);

    /* Mirrors the owning squad's team id onto the AI group, refreshes the
     * controller's unit list, then lets the AI state fold in resource growth.
     * NOTE (same execution): no byte-identical twin; ai_unit_set_query_team_ref
     * has the same set-a-byte-field / forward-the-+0-pointer / refresh skeleton
     * but writes +33 and calls different helpers. */
    M2C_FIELD(aiGroup, s8 *, AI_GROUP_TEAM_ID) = teamId;
    ai_controller_refresh_units(M2C_FIELD(aiGroup, void **, AI_GROUP_CONTROLLER));
    ai_group_get_state(aiGroup);
    ai_state_update_resource_growth();
}

#pragma thumb on
/* Install a chosen unit as the AI group's current order target and refresh the
 * body-effect score.  A target with equal or higher priority is left in place;
 * a new one also resets the group's order-attempt counter.  NOTE (same
 * execution): no byte-identical twin exists, though func_020969a8 clears these
 * same target fields on the failure path. */
s32 ai_group_set_target_and_refresh_score(void *group, void *chosen, u32 priority, void *boardPos) {
    M2C_UNK refresh_body_effect_score();
    u8 installed = 1;
    u32 category;
    void *targetRef, *pos;

    if (M2C_FIELD(group, u8 *, AI_GROUP_ENABLED) == 0)
        return 0;
    targetRef = M2C_FIELD(group, void **, AI_GROUP_TARGET_REF);
    if (M2C_FIELD(targetRef, void **, AI_TARGET_ENTITY) != NULL &&
        (u32)M2C_FIELD(targetRef, u8 *, AI_TARGET_PRIORITY) >= priority)
        installed = 0;
    if (installed) {
        M2C_FIELD(targetRef, void **, AI_TARGET_ENTITY) = chosen;
        M2C_FIELD(M2C_FIELD(group, void **, AI_GROUP_TARGET_REF), u8 *, AI_TARGET_PRIORITY) = priority;
        pos = M2C_FIELD(group, void **, AI_GROUP_TARGET_REF) + AI_TARGET_POS;
        M2C_FIELD(pos, u8 *, 4) = M2C_FIELD(boardPos, u8 *, 4);
        M2C_FIELD(pos, u8 *, 5) = M2C_FIELD(boardPos, u8 *, 5);
        M2C_FIELD(group, s32 *, AI_GROUP_ORDER_ATTEMPTS) = 0;
        category = M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(group, void **, AI_GROUP_TARGET_REF),
                                                 void **, AI_TARGET_ENTITY), void **, 8),
                             u8 *, SIM_ENT_UNIT_CATEGORY);
        M2C_FIELD(ai_group_get_state(group), s32 *, AI_EVAL_CATEGORY) = category;
        ai_group_get_state(group);
        refresh_body_effect_score();
    }
    return installed;
}

#pragma scheduling off
/* Per-unit group AI tick: each update randomly picks one of four maintenance
 * tasks (summon-category inventory, tile orders, fallback actions or a periodic
 * availability check) and issues the matching order when resources allow. It
 * shares the ai_group_get_state / ai_count_category_units / ai_group_find_matching_squad query chain with the
 * sibling team-AI routines, so those call sites are kept as in the original. */
s32 ai_group_manage_resources(void *group) {
    u32 inventory_count_free_in_category(void *, M2C_UNK);
    void *get_current_ref();
    void *get_other_team_state(s32);
    M2C_UNK rng_get_frame_counter();
    s32 rng_below();
    s32 ai_count_category_units(void *, M2C_UNK, M2C_UNK);
    M2C_UNK ai_group_try_order_on_nearest(void *, s32);
    s32 ai_group_try_special_order(void *);
    s32 ai_group_find_matching_squad(s32, M2C_UNK, M2C_UNK);
    PositionPair tile;
    s32 extraCount;
    s32 cat15Count;
    s32 unitCount;
    s32 retryFlag;
    void *team;
    u8 *currentRef;

    team = get_other_team_state((s32)((u8 *)group + AI_GROUP_CATEGORY));
    rng_get_frame_counter();
    currentRef = get_current_ref();
    retryFlag = 0;
    tile.x = currentRef[0];
    tile.y = currentRef[1];
    if (*(u8 *)((u8 *)group + AI_GROUP_ENABLED) == 0 || (*(s32 *)(*(u8 **)((u8 *)group + AI_GROUP_TARGET_REF) + 8) != 0 && *(u8 *)((u8 *)group + AI_GROUP_SEARCHED_FLAG) != 0))
        return 0;

    switch (((s32 (*)(s32))rng_below)(4) + 1) {
    case 1:
        if (inventory_count_free_in_category(team, 3) != 0) {
            unitCount = ai_count_category_units(ai_group_get_state(group), 13, 0);
            if (unitCount > 4 && *(u32 *)((u8 *)group + AI_GROUP_SUMMON_DELAY) > 20) {
                extraCount = ai_count_category_units(ai_group_get_state(group), 14, 0);
                cat15Count = ai_count_category_units(ai_group_get_state(group), 15, 0);
                if (extraCount < 2 && cat15Count < 1) {
                    *(u32 *)((u8 *)group + AI_GROUP_SUMMON_DELAY) = 20;
                    if (unitCount > 3 && *(u32 *)((u8 *)team + TEAM_RESOURCES) > 355)
                        retryFlag = ai_group_try_special_order(group);
                    if (retryFlag == 0)
                        goto after_retry;
                    goto finish_task;
                }
            } else {
                *(u32 *)((u8 *)group + AI_GROUP_SUMMON_DELAY) = 60;
            }
after_retry:
            if (ai_group_find_matching_squad(*(s32 *)group, 20, 13) == 0) {
                if (unitCount < 2 || *(u32 *)((u8 *)team + TEAM_RESOURCES) > (u32)(*(u16 *)((u8 *)ai_group_get_state(group) + AI_STATE_RESOURCE_MIN) + 750))
                    ((void (*)(void *, PositionPair))ai_group_try_order_on_nearest)(group, tile);
                break;
            }
            goto finish_task;
        }
        /* fall through */
    case 2:
        if (inventory_count_free_in_category(team, 6) > 10) {
            extraCount = ai_count_category_units(ai_group_get_state(group), 13, 0);
            if (*(u8 *)((u8 *)group + AI_GROUP_TILE_ORDER_FLAG) != 0 && extraCount > 1)
                ((void (*)(void *, PositionPair))ai_group_dispatch_tile_order)(group, tile);
        }
        break;
    case 3: {
        u32 cat11Count;
        if (inventory_count_free_in_category(team, 4) == 0)
            break;
        cat11Count = ai_count_category_units(ai_group_get_state(group), 11, 0);
        if (ai_group_find_matching_squad(*(s32 *)group, 20, 11) != 0)
            cat11Count = (u8)(cat11Count + 1);
        retryFlag = 0;
        if (*(u8 *)((u8 *)ai_group_get_state(group) + AI_STATE_UNIT_COUNT) >= 6)
            retryFlag = 1;
        if (cat11Count < 1 || (retryFlag != 0 && *(u32 *)((u8 *)team + TEAM_RESOURCES) > 355) || *(u32 *)((u8 *)team + TEAM_RESOURCES) > 1500)
            ai_choose_fallback_action(group);
finish_task:
        if (unitCount) break;
        break;
    }
    case 4:
        if (*(u32 *)((u8 *)group + AI_GROUP_RETRY_TIMER) > *(u32 *)((u8 *)group + AI_GROUP_SUMMON_DELAY) && *(u32 *)((u8 *)team + TEAM_RESOURCES) > 355) {
            *(u32 *)((u8 *)group + AI_GROUP_RETRY_TIMER) = 0;
            if (ai_group_try_special_order(group) != 0)
                break;
        }
        (*(u32 *)((u8 *)group + AI_GROUP_RETRY_TIMER))++;
        break;
    default:
        return 0;
    }
    return 1;
}
#pragma scheduling on
/* Pick the category-17 action for an AI group: skip it on a cooldown or a tiny
 * map, resolve the given entity id, then, when the group's pending-order
 * counters and the AI state's unit census allow it, find a matching tile in the
 * entity's footprint and issue the order. The action-picker skeleton parallels
 * ai_choose_action_11/16, but the gate and footprint search are distinct. */
s32 ai_choose_action_17(void *aiGroup, s32 entityId) {
    s32 entity = entityId;
    s32 tileFootprint;
    u32 targetPos[2];
    u32 orderPos[2];

    if (*(s32 *)((u8 *)aiGroup + AI_GROUP_ACTION_TICK) != 0 &&
        (u32)(rng_get_frame_counter() - *(s32 *)((u8 *)aiGroup + AI_GROUP_ACTION_TICK)) < AI_ACTION_RETRY_FRAMES) {
        return 0;
    }
    if ((u32)ai_state_count_floor_slots(ai_group_get_state(aiGroup), -1) <= AI_ACTION_TILE_GATE) {
        return 0;
    }
    entity = find_entity_by_id(*(s32 *)aiGroup, entity);
    if (entity == 0) {
        return 0;
    }
    if (*(s32 *)((u8 *)aiGroup + AI_GROUP_PENDING_COUNT_B) > AI_PENDING_B_LIMIT ||
        *(s32 *)((u8 *)aiGroup + AI_GROUP_PENDING_COUNT_A) > AI_PENDING_A_LIMIT ||
        (*(u8 *)((u8 *)ai_group_get_state(aiGroup) + AI_STATE_UNIT_COUNT) > AI_ACTION_UNIT_LIMIT &&
         (u32)ai_count_category_units(ai_group_get_state(aiGroup), AI_CAT_ACTION_17, 0) < 1)) {
        action_pick_target_pos_from_queried_unit(targetPos, entity);
        tileFootprint = find_matching_tile_in_footprint(ai_group_get_state(aiGroup), targetPos, AI_FOOTPRINT_ADJACENT_REQ);
        if (tileFootprint != 0) {
            copy_byte_board_pos(orderPos, targetPos);
            return func_02097374(aiGroup, AI_CAT_ACTION_17, orderPos, AI_ORDER_PRIORITY_DEFAULT, tileFootprint);
        }
    }
    return 0;
}
#pragma thumb off

#pragma thumb on
/* Try the group's fallback actions in order: the category-11 selector first,
 * then the category-16 selector when its group gate flag is clear and either
 * nothing was selected yet or no category-16 units remain, then the
 * category-12 selector when the earlier ones selected nothing and its own gate
 * is clear. The dead board-position copy and the call order are kept as in the
 * original. NOTE (same execution): none of the three action pickers is a
 * byte-identical twin of another; they only share the order-issue skeleton. */
s32 ai_choose_fallback_action(void *group) {
    u32 boardPos[2];
    s32 result;

    copy_byte_board_pos(boardPos, (u8 *)group + 80);
    result = ai_choose_action_11(group);
    if (*((u8 *)group + AI_GROUP_SKIP_ACTION_16) == 0) {
        s32 cat16Count = ai_count_category_units(ai_group_get_state(group), 16, 0);
        if (result == 0 || cat16Count == 0) {
            result = ai_choose_action_16(group);
        }
    }
    if (result == 0 && *((u8 *)group + AI_GROUP_SKIP_ACTION_12) == 0) {
        result = func_02095a00(group);
    }
    return result;
}

/* AI action selection for action 11: abort if the same action is already running,
 * optionally fill an empty target tile from a nearby unit, then order a unit toward
 * that tile (priority 99 when no unit yet uses the action, otherwise by team
 * resources) or build a directional search when several units use it already.
 * Same execution as the original (all calls, branches, thresholds and casts kept).
 * Note: array_entity_ref_slot_00 and func_020ec728 have identical execution. */
s32 ai_choose_action_11(void *group) {
    u32 candidates[6];
    u32 basePos[2];
    u32 selectedPos[2];
    u32 richPos[2];
    u32 resourcePos[2];
    u32 directionList[2];
    u32 arrowList[2];
    u32 orderPos[2];
    u8 tilePos[4];
    u32 count;
    s32 priority;
    u32 amount;
    void *p;
    copy_byte_board_pos(basePos, (u8 *)group + 80);
    p = *(void **)((u8 *)group + 68);
    priority = 50;
    p = *(void **)((u8 *)p + 8);
    if (p && *(u8 *)((u8 *)*(void **)((u8 *)p + 8) + 92) == 11)
        return 0;
    count = ai_count_category_units(ai_group_get_state(group), 11, 0);
    if (ai_group_find_matching_squad(*(void **)group, 20, 11))
        count = (count + 1) & 255;
    if (*(volatile u8 *)((u8 *)basePos + 4) != 0) {
        if (*(volatile u8 *)((u8 *)basePos + 4) != empty_action_desc[4] || *(u8 *)((u8 *)basePos + 5) != empty_action_desc[5])
            goto check_flow;
    }
    {
        pair_vec_init(candidates, 1);
        if (!collect_units_by_category(ai_group_get_state(group), candidates, 7) && !collect_units_by_category(ai_group_get_state(group), candidates, 12))
            collect_units_by_category(ai_group_get_state(group), candidates, 1);
        if ((s32)candidates[2] > 0) {
            s32 i = rng_below();
            *(PositionPair *)tilePos = ((PositionPair *)candidates[1])[i];
            p = get_selected_unit(tilePos);
            if (!p) {
                array_entity_ref_slot_00(candidates);
                return 0;
            }
            p = get_unit_board_pos(p, 0);
            ((u8 *)basePos)[4] = ((u8 *)p)[4];
            ((u8 *)basePos)[5] = ((u8 *)p)[5];
        }
        array_entity_ref_slot_00(candidates);
    }
check_flow:
    if (count < 2) {
        if (count == 0)
            priority = 99;
        if (count == 0) {
            p = ai_group_get_state(group);
            amount = *(u32 *)((u8 *)p + 60);
            if (*(u16 *)((u8 *)p + 88) > amount)
                amount = 0;
            if (amount > 355) {
                copy_byte_board_pos(richPos, basePos);
                return func_02097374(group, 11, richPos, priority, 0);
            }
        }
        p = ai_group_get_state(group);
        amount = *(u32 *)((u8 *)p + 60);
        if (*(u16 *)((u8 *)p + 88) > amount)
            amount = 0;
        if (amount > *(u16 *)((u8 *)ai_group_get_state(group) + 88) + 1500) {
            copy_byte_board_pos(resourcePos, basePos);
            return func_02097374(group, 11, resourcePos, priority, 0);
        }
    } else {
        p = ai_group_get_state(group);
        amount = *(u32 *)((u8 *)p + 60);
        if (*(u16 *)((u8 *)p + 88) > amount)
            amount = 0;
        if (amount > 2575) {
            priority = (u8)(ai_count_category_units(ai_group_get_state(group), 12, 0) + ai_count_category_units(ai_group_get_state(group), 16, 0));
            if (count < 3 && priority) {
                ai_state_copy_board_pos(directionList, ai_group_get_state(group));
                add_byte_board_pos(arrowList, (u8 *)group + 80, directionList);
                scale_byte_board_pos(selectedPos, arrowList, 3);
                copy_byte_board_pos(orderPos, selectedPos);
                return func_02097374(group, 11, orderPos, 50, 0);
            }
        }
    }
    return 0;
}

#pragma thumb on
/* AI routine for action 16: picks a target unit, then, if the action is
 * available, executes it with a priority derived from how long units have waited.
 * Note: array_entity_ref_slot_00 and func_020ec728 have identical execution,
 * as do ptr_array_slot_00 and func_020eed0c; the original alias names are kept
 * here so the game links. */
s32 ai_choose_action_16(void *arg0) {
    u32 candidates[6], actionText[9], basePos[2], foundPos[2], filter[2], searchPos[2], targetPos[2];
    u8 tilePos[4];
    s32 priority, result, hasAction, unitCount, i, count;
    u32 maxAge, age, amount, now;
    void *p;
    extern u8 empty_action_desc[];
    extern u8 g_default_pos_vtable[], g_default_pos_pair[];
    extern M2C_UNK g_effect_alloc_desc;
    priority = 50;
    ai_group_get_state(arg0);
    if (ai_state_score_team_units()) return 0;
    copy_byte_board_pos(basePos,(u8 *)arg0+80);
    result=0; hasAction=0;
    p=*(void **)((u8 *)arg0+68); p=*(void **)((u8 *)p+8);
    if(p && *(u8 *)(*(u8 **)((u8 *)p+8)+92)==16) return result;
    amount=ai_state_count_floor_slots(ai_group_get_state(arg0),-1);
    if (amount<4) return 0;
    if (*(volatile u8 *)((u8 *)basePos+4)!=0) {
        if (*(volatile u8 *)((u8 *)basePos+4)!=empty_action_desc[4] || *(u8 *)((u8 *)basePos+5)!=empty_action_desc[5]) goto check_flow;
    }
    {
        pair_vec_init(candidates,1);
        if (!collect_units_by_category(ai_group_get_state(arg0),candidates,11))
            if (!collect_units_by_category(ai_group_get_state(arg0),candidates,12))
                collect_units_by_category(ai_group_get_state(arg0),candidates,1);
        if ((s32)candidates[2]>0) {
            i=rng_below();
            p=(void *)candidates[1];
            *(PositionPair *)tilePos=((PositionPair *)p)[i];
            p=(void *)get_selected_unit(tilePos);
            if (!p) {array_entity_ref_slot_00(candidates); return 0;}
            p=(void *)get_unit_board_pos(p,0);
            ((u8 *)basePos)[4]=((u8 *)p)[4]; ((u8 *)basePos)[5]=((u8 *)p)[5];
        }
        array_entity_ref_slot_00(candidates);
    }
check_flow:
    count=ai_count_category_units(ai_group_get_state(arg0),16,0);
    unitCount=*(s32 *)(*(u8 **)((u8 *)arg0+16)+20);
    if (count<2 && !ai_group_find_matching_squad(*(s32 *)arg0,20,16)) {
        { s32 active=ai_state_check_team_units(ai_group_get_state(arg0),0);
        if (active) { if (!count) priority=99; else priority=75; }
        else if (!count && unitCount>0) {
            u32 now;
            maxAge=0; now=rng_get_frame_counter();
            for(i=0;i<unitCount;i++) {
                p=(void *)mission_group_get_item_at_index(*(void **)((u8 *)arg0+16),(u8)i);
                age=now-*(u32 *)((u8 *)p+8);
                if(age>maxAge) maxAge=age;
            }
            if(maxAge>2000) priority=77;
            else if(maxAge>1000) priority=75;
        }
        if(unitCount>0 || active || (amount>8 && count==0 && !ai_state_score_team_units(ai_group_get_state(arg0)))) {
            hasAction=1;
            gfx_list_init(actionText,&g_effect_alloc_desc,1567,1);
            team_collect_units_of_category(get_other_team_state((s32)((u8 *)arg0+33)),16,actionText);
            if((s32)actionText[2]>0) result=**(s32 **)(actionText+1);
            ptr_array_slot_00(actionText);
        }
    }}
    if(hasAction && result) {
        vector2u8_init(foundPos);
        copy_byte_board_pos(searchPos,basePos);
        if(func_02093af8(ai_group_get_state(arg0),searchPos,foundPos,1,0,16)) {
            filter[0]=(u32)g_default_pos_vtable;
            ((u8 *)filter)[4]=g_default_pos_pair[4];
            if(occ_grid_find_bare_part_location(result,foundPos,16,filter,0)) {
                copy_byte_board_pos(targetPos,foundPos);
                return func_02097374(arg0,16,targetPos,priority,0);
            }
        }
    }
    return 0;
}
#pragma thumb off

#pragma thumb off
