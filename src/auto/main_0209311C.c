/* 18 functions from 0x02092E9C to 0x02093E8C (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on

/* Computes the average board position (center) of the selected units in the
 * pair_vec at group (+4 entries, +8 count) and writes its x/y to result +4/+5.
 * Returns 1 if at least one unit was found, 0 otherwise. NOTE (same execution):
 * the selected-unit walk is shared with compute_selected_units_bounds and the
 * other pair_vec walks in this file; the accumulator/scale tail is unique. */
s32 compute_selected_units_center(void *unused, void *group, void *result) {
    void init_byte_board_pos(void *, s8, s8);
    void *get_selected_unit(void *);
    void *get_unit_board_pos(void *, s32);
    void scale_byte_board_pos(void *, void *, M2C_UNK);
    u8 work[16];
    void *unit;
    s32 i;
    u8 count;

    init_byte_board_pos(work + 8, 0, 0);
    count = 0;
    for (i = 0; i < (s32)M2C_FIELD(group, s32 *, POS_LIST_COUNT); i++) {
        unit = get_selected_unit((void *)(M2C_FIELD(group, s32 *, POS_LIST_ENTRIES) + i * 2));
        if (unit != NULL) {
            work[12] += M2C_FIELD(get_unit_board_pos(unit, 0), u8 *, 4);
            work[13] += M2C_FIELD(get_unit_board_pos(unit, 0), u8 *, 5);
            count++;
        }
    }
    if (count != 0) {
        scale_byte_board_pos(work, work + 8, count);
        work[12] = work[4];
        work[13] = work[5];
    }
    M2C_FIELD(result, u8 *, 4) = work[12];
    M2C_FIELD(result, u8 *, 5) = work[13];
    if (count != 0) {
        return 1;
    }
    return 0;
}

void scale_byte_board_pos(void *outPos, void *srcPos, M2C_UNK divisor) {
    M2C_UNK vector2u8_init();
    s8 s32_divmod(u8, M2C_UNK);

    /* Construct a byte board position at outPos and store srcPos's tile coordinates
     * divided by divisor (turning a coordinate sum into an average). */
    vector2u8_init();
    M2C_FIELD(outPos, s8 *, BOARD_POS_X) = s32_divmod(M2C_FIELD(srcPos, u8 *, BOARD_POS_X), divisor);
    M2C_FIELD(outPos, s8 *, BOARD_POS_Y) = s32_divmod(M2C_FIELD(srcPos, u8 *, BOARD_POS_Y), divisor);
}

/* Computes the bounding box of the selected units and stores it in bounds:
 * +8/+9 = minimum tile x/y, +16/+17 = maximum tile x/y, each grown by 2 and
 * clamped to the current floor. The four passes have the same execution
 * pattern (min Y, min X, max Y, max X); no other function in the game has
 * this same execution. */
s32 compute_selected_units_bounds(void *entity, void *cellList, void *bounds) {
    void *get_selected_unit(void *);
    void *get_unit_board_pos(void *, s32);
    void *catalog_get_part_offset(s32);
    s32 floor_get_height(s32);
    s32 floor_get_width(s32);
    extern s32 g_current_floor;
    struct BoardCell {
        u8 x, y;
    };
    u8 queryPt[8], minCoord;
    u8 *boardPos;
    void *unit, *partInfo;
    s32 maxYIndex, maxXIndex, index, maxExtent, extent;
    s32 unused_local;
    minCoord = 255;
    for (index = 0; index < M2C_FIELD(cellList, s32 *, 8); index++) {
        boardPos = M2C_FIELD(cellList, u8 **, 4);
        *(struct BoardCell *)(queryPt + 6) = *(struct BoardCell *)(boardPos + index * 2);
        unit = get_selected_unit(queryPt + 6);
        if (unit) {
            boardPos = get_unit_board_pos(unit, 0);
            if (boardPos[5] < minCoord) {
                boardPos = get_unit_board_pos(unit, 0);
                minCoord = boardPos[5];
            }
        }
    }
    M2C_FIELD(bounds, u8 *, 9) = minCoord - 2;
    if ((u32)M2C_FIELD(bounds, u8 *, 9) < (u32)floor_get_height(g_current_floor)) {
    } else
        M2C_FIELD(bounds, u8 *, 9) = floor_get_height(g_current_floor) - 2;
    minCoord = 255;
    for (index = 0; index < M2C_FIELD(cellList, s32 *, 8); index++) {
        boardPos = M2C_FIELD(cellList, u8 **, 4);
        *(struct BoardCell *)(queryPt + 4) = *(struct BoardCell *)(boardPos + index * 2);
        unit = get_selected_unit(queryPt + 4);
        if (unit) {
            boardPos = get_unit_board_pos(unit, 0);
            if (boardPos[4] < minCoord) {
                boardPos = get_unit_board_pos(unit, 0);
                minCoord = boardPos[4];
            }
        }
    }
    M2C_FIELD(bounds, u8 *, 8) = minCoord - 2;
    if ((u32)M2C_FIELD(bounds, u8 *, 8) < (u32)floor_get_width(g_current_floor)) {
    } else
        M2C_FIELD(bounds, u8 *, 8) = floor_get_width(g_current_floor) - 2;
    maxExtent = 0;
    for (maxYIndex = 0; maxYIndex < M2C_FIELD(cellList, s32 *, 8); maxYIndex++) {
        boardPos = M2C_FIELD(cellList, u8 **, 4);
        queryPt[2] = boardPos[maxYIndex * 2];
        queryPt[3] = boardPos[maxYIndex * 2 + 1];
        unit = get_selected_unit(queryPt + 2);
        if (unit) {
            partInfo = catalog_get_part_offset(M2C_FIELD(unit, s32 *, 224));
            boardPos = get_unit_board_pos(unit, 0);
            extent = boardPos[5] + M2C_FIELD(partInfo, u8 *, 5);
            if (extent > maxExtent) {
                partInfo = catalog_get_part_offset(M2C_FIELD(unit, s32 *, 224));
                boardPos = get_unit_board_pos(unit, 0);
                maxExtent = (boardPos[5] + M2C_FIELD(partInfo, u8 *, 5)) & 255;
            }
        }
    }
    M2C_FIELD(bounds, u8 *, 17) = maxExtent + 2;
    if ((u32)M2C_FIELD(bounds, u8 *, 17) < (u32)floor_get_height(g_current_floor)) {
    } else
        M2C_FIELD(bounds, u8 *, 17) = floor_get_height(g_current_floor) - 2;
    maxExtent = 0;
    for (maxXIndex = 0; maxXIndex < M2C_FIELD(cellList, s32 *, 8); maxXIndex++) {
        boardPos = M2C_FIELD(cellList, u8 **, 4);
        queryPt[0] = boardPos[maxXIndex * 2];
        queryPt[1] = boardPos[maxXIndex * 2 + 1];
        unit = get_selected_unit(queryPt);
        if (unit) {
            partInfo = catalog_get_part_offset(M2C_FIELD(unit, s32 *, 224));
            boardPos = get_unit_board_pos(unit, 0);
            extent = boardPos[4] + M2C_FIELD(partInfo, u8 *, 4);
            if (extent > maxExtent) {
                partInfo = catalog_get_part_offset(M2C_FIELD(unit, s32 *, 224));
                boardPos = get_unit_board_pos(unit, 0);
                maxExtent = (boardPos[4] + M2C_FIELD(partInfo, u8 *, 4)) & 255;
            }
        }
    }
    M2C_FIELD(bounds, u8 *, 16) = maxExtent + 2;
    if ((u32)M2C_FIELD(bounds, u8 *, 16) < (u32)floor_get_width(g_current_floor)) {
    } else
        M2C_FIELD(bounds, u8 *, 16) = floor_get_width(g_current_floor) - 2;
    return 1;
}

/* Builds the directional arrow rectangles that point from the selected group's
 * bounding box toward the target cell, appending each candidate to outRects.
 * No other function in the game has this same execution. */
int add_directional_arrow_rects(void *entity, void *entities, void *targetPoint, void *outRects) {
    s32 copy_byte_board_pos(void *, void *);
    M2C_UNK *get_query_param_pair(void);
    void field_tile_rect_init(void *);
    M2C_UNK dir_effect_board_pos(M2C_UNK *, s32, void *);
    s32 compute_selected_units_bounds(void *, void *, void *);
    void func_02092cd0(void *, void *, void *, s32);
    s32 abs_i32(s32);
    void init_byte_board_pos(void *, s8, s8);
    void field_tile_rect_init_from_rect(void *, void *);
    void array_rect2u8_push(void *, void *);
    extern s32 g_current_floor;
    register void *self = entity;
    register void *list = entities;
    register void *target = targetPoint;
    volatile u8 bounds[20];
    u8 candidate[20], rect0[20], rect1[20], rect2[20], rect3[20], targetPt[8], selfPt[8];
    volatile u8 tempPoint[8];
    u8 cellPt[8], copyPt[8], fallbackPt[8];
    u16 distMinY, distMinX, distMaxY, distMaxX;
    u8 ty, tx, tmpX;
    s32 direction;
    copy_byte_board_pos((targetPt + 0), target);
    dir_effect_board_pos((M2C_UNK *)((selfPt + 0)), g_current_floor, self);
    field_tile_rect_init((bounds + 0));
    compute_selected_units_bounds(self, list, (bounds + 0));
    if (*(u8 *)(self + 100) != *(u8 *)get_query_param_pair()) {
        dir_effect_board_pos((M2C_UNK *)((cellPt + 0)), g_current_floor, self + 100);
        targetPt[4] = cellPt[4];
        targetPt[5] = cellPt[5];
        copy_byte_board_pos((copyPt + 0), target);
        func_02092cd0(self, (copyPt + 0), (targetPt + 0), *(u8 *)(self + 112));
    } else if (selfPt[4] != 12) {
        copy_byte_board_pos((fallbackPt + 0), selfPt);
        func_02092cd0(self, (fallbackPt + 0), (targetPt + 0), -*(u8 *)(self + 112));
    }
    ty = targetPt[5];
    distMinY = abs_i32(bounds[9] - ty);
    tx = targetPt[4];
    distMinX = abs_i32(bounds[8] - tx);
    distMaxY = abs_i32(bounds[17] - ty);
    distMaxX = abs_i32(bounds[16] - tx);
    if (distMinY < distMaxY) {
        if (distMinY < distMaxX && distMinY < distMinX)
            direction = 0;
        else if (distMinX < distMaxX)
            direction = 2;
        else
            direction = 3;
    } else if (distMaxY < distMaxX && distMaxY < distMinX)
        direction = 1;
    else if (distMinX < distMaxX)
        direction = 2;
    else
        direction = 3;
    switch (direction) {
    case 0:
        direction = 1;
        break;
    case 2:
        direction = 3;
        break;
    case 3:
        direction = 2;
        break;
    case 1:
        direction = 0;
        break;
    }
    init_byte_board_pos((tempPoint + 0), 0, 0);
    field_tile_rect_init((candidate + 0));
    if (direction != 2) {
        candidate[8] = bounds[8];
        tmpX = bounds[8];
        candidate[9] = bounds[9];
        tempPoint[4] = tmpX;
        tempPoint[5] = bounds[17];
        candidate[16] = tempPoint[4];
        candidate[17] = tempPoint[5];
        switch (direction) {
        case 1:
            candidate[17] -= 3;
            break;
        case 0:
            candidate[9] += 3;
            break;
        case 2:
        case 3:
            break;
        }
        field_tile_rect_init_from_rect((rect0 + 0), (candidate + 0));
        array_rect2u8_push(outRects, (rect0 + 0));
    }
    if (direction != 0) {
        candidate[8] = bounds[8];
        tmpX = bounds[16];
        candidate[9] = bounds[9];
        tempPoint[4] = tmpX;
        tempPoint[5] = bounds[9];
        candidate[16] = tempPoint[4];
        candidate[17] = tempPoint[5];
        switch (direction) {
        case 3:
            candidate[16] -= 3;
            break;
        case 2:
            candidate[8] += 3;
            break;
        case 0:
        case 1:
            break;
        }
        field_tile_rect_init_from_rect((rect1 + 0), (candidate + 0));
        array_rect2u8_push(outRects, (rect1 + 0));
    }
    if (direction != 3) {
        tempPoint[4] = bounds[16];
        tempPoint[5] = bounds[9];
        candidate[8] = tempPoint[4];
        candidate[9] = tempPoint[5];
        candidate[16] = bounds[16];
        candidate[17] = bounds[17];
        switch (direction) {
        case 1:
            candidate[17] -= 3;
            break;
        case 0:
            candidate[9] += 3;
            break;
        case 2:
        case 3:
            break;
        }
        field_tile_rect_init_from_rect((rect2 + 0), (candidate + 0));
        array_rect2u8_push(outRects, (rect2 + 0));
    }
    if (direction != 1) {
        tempPoint[4] = bounds[8];
        tempPoint[5] = bounds[17];
        candidate[8] = tempPoint[4];
        candidate[9] = tempPoint[5];
        candidate[16] = bounds[16];
        candidate[17] = bounds[17];
        switch (direction) {
        case 3:
            candidate[16] -= 3;
            break;
        case 2:
            candidate[8] += 3;
            break;
        case 0:
        case 1:
            break;
        }
        field_tile_rect_init_from_rect((rect3 + 0), (candidate + 0));
        array_rect2u8_push(outRects, (rect3 + 0));
    }
    return 1;
}

/* Gate for issuing a special order at a queried board tile: returns 1 when at
 * least one buildable opposing unit is within the near radius and the query-kind
 * resource sum in that radius, plus a random 0..59 roll, stays below the resource
 * limit. NOTE (same execution): both resource queries go through the same field
 * manager wrapper that occ_grid_find_nearest_tile_target uses for radius-12 costs;
 * the wider query's result is unused and there is no byte-identical whole-function twin. */
s32 ai_check_order_position(void *aiState, void *queryPos) {
    M2C_UNK *get_query_param_pair(void);
    M2C_UNK sum_field_query_resources(void *, s32, s32 *, M2C_UNK);
    s32 rng_below(s32);
    s32 ai_count_category_units_in_range(void *, s32, void *, s32);
    M2C_UNK copy_byte_board_pos(void *, void *);
    s32 nearResourceSum;
    s32 wideResourceSum;
    M2C_UNK queryTile[2];
    s32 roll;
    s32 nearbyUnits;

    nearResourceSum = 0;
    wideResourceSum = 0;
    sum_field_query_resources(queryPos, AI_ORDER_QUERY_NEAR_RADIUS, &nearResourceSum, get_query_param_pair());
    sum_field_query_resources(queryPos, AI_ORDER_QUERY_WIDE_RADIUS, &wideResourceSum, aiState);
    copy_byte_board_pos(queryTile, queryPos);
    nearbyUnits = ai_count_category_units_in_range(aiState, TEAM_CATEGORY, queryTile, AI_ORDER_QUERY_NEAR_RADIUS);
    roll = rng_below(AI_ORDER_GATE_ROLL_MAX);
    if ((nearbyUnits != 0) && ((u32)(nearResourceSum + roll) < AI_ORDER_GATE_RESOURCE_LIMIT)) {
        return 1;
    }
    return 0;
}

void ai_select_stalest_unit_ref(void *outRef, void *groupState, s32 categoryArg, u32 minAge) {
    void *get_current_ref();
    s32 rng_get_frame_counter();
    void *get_selected_unit(void *);
    s32 collect_units_by_category(void *, void *, s32);
    M2C_UNK pair_vec_init(void *, s8);
    M2C_UNK array_entity_ref_slot_00(void *);
    u8 candidates[24];
    u8 refs[4];
    u32 bestAge;
    s32 nowTick;
    u32 minAgeCopy;
    void *resultPtr;
    void *unit;
    u32 age;
    s32 index;
    s32 byteOffset;
    s32 category;

    /* Pick the stalest unit of an AI category from a group's candidate refs and write
       its ref to outRef, falling back to the current ref when none is old enough.
       Age is the AI clock now minus the unit's last-seen tick.
       NOTE (same execution): select_nearest_unit_capped scans the same candidate list but by
       Manhattan distance instead of age; no byte-identical twin exists. */
    resultPtr = outRef;
    minAgeCopy = minAge;
    category = categoryArg;
    unit = get_current_ref();
    refs[2] = M2C_FIELD(unit, u8 *, 0);
    refs[3] = M2C_FIELD(unit, u8 *, 1);
    pair_vec_init(candidates, 1);
    bestAge = 0;
    nowTick = rng_get_frame_counter();
    if (collect_units_by_category(groupState, candidates, category) != 0) {
        index = 0;
        if (M2C_FIELD(candidates, s32 *, 8) > 0) {
            do {
                byteOffset = index * 2;
                {
                    u8 *candidate = M2C_FIELD(candidates, void **, 4);
                    refs[0] = candidate[byteOffset];
                    refs[1] = candidate[byteOffset + 1];
                }
                unit = get_selected_unit(refs);
                if (unit != NULL) {
                    if ((category == AI_CAT_ALL_UNITS) ||
                        (category == M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY))) {
                        age = (u32)nowTick - (u32)M2C_FIELD(unit, s32 *, UNIT_LAST_SEEN_TICK);
                        if ((age > minAgeCopy) && (age > bestAge)) {
                            bestAge = age;
                            refs[2] = refs[0];
                            refs[3] = refs[1];
                        }
                    }
                }
                index += 1;
            } while (index < M2C_FIELD(candidates, s32 *, 8));
        }
    }
    M2C_FIELD(outRef, u8 *, 0) = refs[2];
    M2C_FIELD(outRef, u8 *, 1) = refs[3];
    array_entity_ref_slot_00(candidates);
}

void refresh_body_effect_free_slots(void *bodyEffect) {
    M2C_UNK get_other_team_state();
    M2C_UNK inventory_free_slots();

    /* Refresh the AI body effect's cached free-slot count from the other team's
     * inventory: resolve that team's state (the two unprototyped calls first pass
     * the effect pointer in r0, then forward the resolved state), count its free
     * slots and store the low byte of the s16 result into UAM_BODY_FREE_SLOTS.
     * NOTE (same execution): campaign_setup_fill_layers, user_units_tab_slot_01,
     * user_score_tab_slot_01 and user_pause_menu_top_screen_slot_01 share this
     * r0-forwarding call chain, and user_splash_screen_slot_05 its two-call form. */
    get_other_team_state();
    get_other_team_state(bodyEffect);
    M2C_FIELD(bodyEffect, u8 *, UAM_BODY_FREE_SLOTS) = inventory_free_slots();
}

/* Score the units around the queried tile and store the far/category-0 share
 * as a 0..100 percentage on the query state.  Every listed unit contributes
 * its info block's value byte: a category-1 target or a unit within 15 tiles
 * adds to the near weight, a category-0 target or a distant unit to the far
 * weight.  No other game function shares this execution. */
u8 func_020937ac(void *query, void *unitList) {
    M2C_UNK *get_query_param_pair(void);
    void *gfx_list_holder_get_at(void *, s32);
    M2C_UNK action_pick_target_pos_from_queried_unit(M2C_UNK *, void *);
    s32 unit_refresh_target_value(void *);
    void *resolve_unit_target(void *);
    M2C_UNK dir_effect_board_pos(M2C_UNK *, s32, void *);
    void init_byte_board_pos(void *, s8, s8);
    s32 abs_i32(s32);
    s32 u32_divmod(s32, s32);
    extern s32 g_current_floor;
    u8 posScratch[40];
    void *unit;
    s32 index, nearWeight, farWeight;
    u8 percent;
    void *target;

    farWeight = 0;
    nearWeight = 0;
    init_byte_board_pos(posScratch + 32, 0, 0);
    init_byte_board_pos(posScratch + 24, 0, 0);
    if (M2C_FIELD(query, u8 *, QUERY_KIND_BYTE) != *(u8 *)get_query_param_pair()) {
        dir_effect_board_pos(posScratch + 8, g_current_floor, query + QUERY_KIND_BYTE);
        posScratch[36] = posScratch[12];
        posScratch[37] = posScratch[13];
    }
    dir_effect_board_pos(posScratch, g_current_floor, query);
    index = 0;
    posScratch[28] = posScratch[4];
    posScratch[29] = posScratch[5];
    if (M2C_FIELD(M2C_FIELD(unitList, void **, 4), s32 *, 8) > 0)
        do {
            unit = gfx_list_holder_get_at(unitList, index);
            if ((u8)M2C_FIELD(M2C_FIELD(unit, void **, 32), s32 *, 8)) {
                action_pick_target_pos_from_queried_unit(posScratch + 16, unit);
                target = resolve_unit_target(unit);
                if (target && M2C_FIELD(target, s32 *, TARGET_ITEM_TYPE) == 1)
                    nearWeight += unit_refresh_target_value(unit);
                else if (target && M2C_FIELD(target, s32 *, TARGET_ITEM_TYPE) == 0)
                    farWeight += unit_refresh_target_value(unit);
                else {
                    s32 dx = abs_i32(posScratch[28] - posScratch[20]);
                    s32 dy = abs_i32(posScratch[29] - posScratch[21]);
                    if ((u16)(dx + dy) <= NEAR_UNIT_MAX_DIST && posScratch[20])
                        nearWeight += unit_refresh_target_value(unit);
                    else if (posScratch[20])
                        farWeight += unit_refresh_target_value(unit);
                }
            }
            index++;
        } while (index < M2C_FIELD(M2C_FIELD(unitList, void **, 4), s32 *, 8));
    if (nearWeight)
        percent = (u8)u32_divmod(100 * farWeight, farWeight + nearWeight);
    else
        percent = 100;
    query += QUERY_SCORE_PERCENT;
    M2C_FIELD(query, u8 *, 0) = percent;
    return percent;
}

#pragma thumb on
void select_nearest_unit_capped(u8 *outRef, void *aiState, u8 *queryPos, u16 maxDist, s32 unitCategory) {
    void *get_current_ref();
    void *get_selectable_unit_at_queried_pos(void *);
    void *get_unit_board_pos(void *, s32);
    s32 abs_i32(s32);
    s32 collect_units_by_category(void *, void *, s32);
    s32 pair_vec_init(void *, s8);
    s32 array_entity_ref_slot_00(void *);
    u32 candidates[6];
    Vec2b selected;
    s32 dx;
    u8 *work;
    s32 i;
    u32 bestDist, dist;

    /* Gather the candidate units of an AI category into a pair vector and write the
       ref of the one whose board tile is nearest (Manhattan distance) to the query
       tile, but only if it is within maxDist; the query itself is not moved.
       NOTE (same execution): select_nearest_unit_and_snap_query_pos runs the same
       candidate scan but has no distance cap and snaps the query onto the winner. */
    selected = *(Vec2b *)get_current_ref();
    pair_vec_init(candidates, AI_CANDIDATE_LIST_AUTOSHRINK);
    bestDist = NO_UNIT_FOUND_DISTANCE;
    if (collect_units_by_category(aiState, candidates, unitCategory)) {
        for (i = 0; i < (s32)candidates[2]; i++) {
            work = get_selectable_unit_at_queried_pos((void *)(candidates[1] + (i * 2)));
            if (work) {
                work = get_unit_board_pos(work, 1);
                dx = abs_i32(work[BOARD_POS_TILE_X] - queryPos[BOARD_POS_TILE_X]);
                dist = (u16)(dx + abs_i32(work[BOARD_POS_TILE_Y] - queryPos[BOARD_POS_TILE_Y]));
                if (maxDist > dist && dist < bestDist) {
                    bestDist = dist;
                    selected.x = ((u8 *)candidates[1])[(i * 2)];
                    selected.y = ((u8 *)candidates[1])[(i * 2) + 1];
                }
            }
        }
    }
    *(Vec2b *)outRef = selected;
    array_entity_ref_slot_00(candidates);
}
/* Tally category-1 (bridge) units on the AI state: a thin tail-call wrapper that
 * delegates to ai_count_category_units with the bridge category and no buildability
 * filter. NOTE (same execution): the underlying census core is shared with the ROM's
 * func_02092644 and ai_count_category_units_in_range; this wrapper's tail-call shape
 * is the same as mem_zero_nine_words. */
void ai_count_category_one_units(void *aiState) {
    u8 ai_count_category_units(void *, s32, s32);
    ai_count_category_units(aiState, AI_CAT_BRIDGE, 0);
}

void func_02093998(void *arg0, void *arg1, s32 arg2, void *arg3, s32 *arg4, s32 arg5) {
    s32 copy_byte_board_pos(void *, void *);
    void init_byte_board_pos(void *, s8, s8);
    s32 world_get_tile_type_at_pos(s32, void *);
    void *get_slot_element_list();
    s32 ai_order_marker_find_index(void *, s32, s32);
    void *slot_element_get_board_pos(s32);
    s32 abs_i32(s32);
    extern s32 g_current_floor;
    u8 sp14[16];
    void *sp0;
    s32 sp4;
    s32 spC;
    u32 sp8;
    s32 sp10;
    s32 i;
    s32 off;
    void *list;
    u32 d;
    sp0 = arg1;
    sp4 = arg2;
    copy_byte_board_pos(sp14 + 8, arg3);
    init_byte_board_pos(arg0, 0, 0);
    spC = world_get_tile_type_at_pos(g_current_floor, arg3);
    list = get_slot_element_list(g_current_floor, sp4);
    if (M2C_FIELD(list, s32 *, 8) > 0) {
        i = 0;
        sp8 = 999;
        if (i < M2C_FIELD(list, s32 *, 8)) {
            off = 0;
            do {
                if (ai_order_marker_find_index(sp0, sp4, i) <= -1) {
                    copy_byte_board_pos(sp14, slot_element_get_board_pos(*(s32 *)(M2C_FIELD(list, s32 *, 4) + off)));
                    if (arg5 == 0 || spC == world_get_tile_type_at_pos(g_current_floor, sp14)) {
                        sp10 = abs_i32(sp14[4] - sp14[12]);
                        d = (u16)(sp10 + abs_i32(sp14[5] - sp14[13]));
                        if (d < sp8) {
                            sp8 = d;
                            M2C_FIELD(arg0, u8 *, 4) = sp14[4];
                            M2C_FIELD(arg0, u8 *, 5) = sp14[5];
                            *arg4 = i;
                        }
                    }
                }
                off += 4;
                i++;
            } while (i < M2C_FIELD(list, s32 *, 8));
        }
    }
}

#pragma thumb on
u32 ai_state_count_floor_slots(void *aiState, s32 tileTypeFilter) {
    u32 count_slot_elements_on_tile_type(void *, s32, s32);

    /* Counts the current floor's slot elements (all tile types when tileTypeFilter
     * is -1) and returns the count; on a floor with more than AI_FLOOR_SLOT_MIN
     * elements it also sets the AI state's floor-size flag so tile-gated special
     * orders can proceed. NOTE (same execution): no byte-identical whole-function
     * twin; the slot-list walk belongs to count_slot_elements_on_tile_type, and
     * the guard-then-byte-flag store shares its shape with the field-view
     * dirty-flag helpers, which use a different guard and field offset. */
    if (count_slot_elements_on_tile_type(aiState, 6, tileTypeFilter) > AI_FLOOR_SLOT_MIN) {
        M2C_FIELD(aiState, s8 *, AI_STATE_FLOOR_SLOT_FLAG) = 1;
    }
}

#pragma thumb on
/* Counts the slot elements on the current floor whose board position is on
 * tileType (all of them when tileType is -1), returning the count truncated to
 * 16 bits. A scratch vector2u8 list is set up and released around the walk.
 * NOTE (same execution): the slot-list walk mirrors count_nearby_units_on_tile_type
 * and the other count-in-a-list scans, but no byte-identical whole twin exists. */
u32 count_slot_elements_on_tile_type(void *unusedEntity, s32 unusedParam, s32 tileType) {
    void *get_slot_element_list(s32);
    s32 world_get_tile_type_at_pos(s32, void *);
    void array_vector2u8_init(void *, s32);
    void *slot_element_get_board_pos(s32);
    void array_vector2u8_slot_00(void *);
    s32 copy_byte_board_pos(void *, void *);
    extern s32 g_current_floor;

    u8 scratchPositions[24];
    u32 count;
    u8 boardPos[8];
    s32 index;
    s32 byteOffset;
    void *slotList;
    s32 requestedType;

    requestedType = tileType;
    count = 0;
    slotList = get_slot_element_list(g_current_floor);
    array_vector2u8_init(scratchPositions, 1);
    index = 0;
    if ((s32)M2C_FIELD(slotList, s32 *, 8) > 0) {
        register byteOffset = 0;
        do {
            copy_byte_board_pos(boardPos, slot_element_get_board_pos(*(s32 *)(M2C_FIELD(slotList, s32 *, 4) + byteOffset)));
            if ((requestedType == -1) || (requestedType == world_get_tile_type_at_pos(g_current_floor, boardPos))) {
                count = (u16)(count + 1);
            }
            byteOffset += 4;
            ++index;
        } while (index < M2C_FIELD(slotList, s32 *, 8));
    }
    array_vector2u8_slot_00(scratchPositions);
    return count;
}

/* Same execution as func_0208727c: get_selected_unit (0x0208727c) is called below. */
s32 func_02093af8(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5) {
    void *func_020a3e58(s32); void *slot_element_get_board_pos(s32);
    s32 func_020f2bd4(void *,void *); void func_020ee438(void *,s32);
    void array_vector2u8_push(void *,void *); void func_020ee4c4(void *);
    void *func_0208727c(void *); void *func_0205be04(void *,s32);
    s32 func_0211acdc(s32); s32 func_0208af10(s32);
    s32 world_tile_types_at_pos_match(void *,void *,void *); extern s32 data_02156cb0;
    u8 vector[24], point[8], point2[8], point3[8], point4[8], tile[4]; void *list; s32 best,i,accepted,dx,dy,score,valid; void *p;
    list=((void *(*)(s32,s32))func_020a3e58)(data_02156cb0,6); best=65535;
    func_020ee438(vector,1); i=0;
    if(M2C_FIELD(list,s32*,8)>0) do {
        p=slot_element_get_board_pos(*(s32*)(M2C_FIELD(list,s32*,4)+i*4));
        func_020f2bd4(point,p);
        valid=0;
        if(arg5!=20) {
            select_nearest_unit_and_snap_query_pos(tile,arg0,arg5,point);
            tile[2]=tile[0]; tile[3]=tile[1];
            p=func_0208727c(tile+2);
            if(p) {
                p=func_0205be04(p,0);
                dx=func_0211acdc(M2C_FIELD(p,u8*,4)-((u8*)arg1)[4]);
                dy=func_0211acdc(M2C_FIELD(p,u8*,5)-((u8*)arg1)[5]);
                if((u16)(dx+dy)<7) valid=1;
            }
        }
        accepted=0;
        if(!valid) {
            valid=1;
            if(!arg4) {
                func_020f2bd4(point2,point);
                func_020f2bd4(point3,arg1);
                if(!world_tile_types_at_pos_match(*(void **)&data_02156cb0,point3,point2)) valid=0;
            }
            if(valid) accepted=1;
        }
        if(accepted) {
            dx=func_0211acdc(point[4]-((u8*)arg1)[4]);
            dy=func_0211acdc(point[5]-((u8*)arg1)[5]);
            score=(u16)(dx+dy);
            func_020f2bd4(point4,point);
            array_vector2u8_push(vector,point4);
            if(score<best) {best=score;((u8*)arg2)[4]=point[4];((u8*)arg2)[5]=point[5];}
        }
        i++;
    } while(i<M2C_FIELD(list,s32*,8));
    if(arg3) {
        u32 n=M2C_FIELD(vector,u32*,8);
        s32 index;
        if(!n) {func_020ee4c4(vector);return 0;}
        index=0;
        if(n>1) index=func_0208af10(n-1);
        p=(u8*)M2C_FIELD(vector,void**,4)+index*8;
        ((u8*)arg2)[4]=M2C_FIELD(p,u8*,4); ((u8*)arg2)[5]=M2C_FIELD(p,u8*,5);
        func_020ee4c4(vector); return 1;
    }
    if(best<65535) {func_020ee4c4(vector);return 1;}
    func_020ee4c4(vector); return 0;
}
/* Resolve the other team's state from the AI/group controller, then gather the requested
 * category of its units into the caller's pair vector (the all-units sentinel copies the
 * state's packed position list wholesale) and report whether anything was collected.
 * NOTE (same execution): ui_window_copy_board_positions (main_020A4150.c) copies a state-held unit vector
 * into an output vector and tests its count the same way; no byte-identical twin exists. */
s32 collect_units_by_category(void *aiState, void *outUnits, s32 category) {
    M2C_UNK collect_units_of_kind(s32, s32, void *);
    M2C_UNK pair_vec_copy_assign(void *, s32);
    s32 get_other_team_state();
    s32 otherTeamState;

    otherTeamState = get_other_team_state(aiState);
    if (category == AI_CAT_ALL_UNITS) {
        pair_vec_copy_assign(outUnits, otherTeamState + TEAM_STATE_QUERY_POS_LIST);
    } else {
        collect_units_of_kind(otherTeamState, category, outUnits);
    }
    if ((s32)M2C_FIELD(outUnits, s32 *, GROW_ARRAY_COUNT) > 0) {
        return 1;
    }
    return 0;
}

s32 ai_state_check_team_units(void *state, s32 forceCheck) {
    void gfx_list_init(void *, void *, s32, s32);
    M2C_UNK get_other_team_state();
    void team_collect_units_of_category(void *, s32, void *);
    void ptr_array_slot_00(void *);
    extern s32 user_army_squad_gfx_list_kind_tag;
    u32 units[9];
    s32 invalid = 0;
    s32 index;
    void *unit, *info;
    s32 byteOff;

    /* Classify the opposing team's category-6 units into the AI state's
       composition flags and cache the outcome at AI_STATE_COMP_VALID.
       forceCheck re-runs a cached check; a unit with flag 27 or without flag 24
       stops the scan and leaves the cache invalid. ai_state_score_team_units
       reuses the same flag offsets in its two scoring loops, but its lack of a
       stop check, two categories and uncached result make it a different
       execution, not a byte-identical twin. */
    if (M2C_FIELD(state, s32 *, AI_STATE_COMP_PLAIN) == AI_ACCEPT_PLAIN && M2C_FIELD(state, s32 *, AI_STATE_COMP_FLAG27) == AI_ACCEPT_FLAG27 && M2C_FIELD(state, s32 *, AI_STATE_COMP_OTHER) == AI_ACCEPT_OTHER) {
        M2C_FIELD(state, u8 *, AI_STATE_COMP_VALID) = 1;
        return 1;
    }
    if (forceCheck || !M2C_FIELD(state, u8 *, AI_STATE_COMP_VALID)) {
        gfx_list_init(units, &user_army_squad_gfx_list_kind_tag, 1313, 1);
        team_collect_units_of_category((void *)get_other_team_state(state), AI_SCORE_CATEGORY_A, units);
        if ((s32)units[2] >= 1) {
            index = 0;
            for (byteOff = 0; !invalid && index < (s32)units[2]; index++) {
                unit = *(void **)(units[1] + byteOff);
                info = M2C_FIELD(unit, void **, 4);
                if (M2C_FIELD(info, u8 *, UNIT_INFO_FLAG_27))
                    M2C_FIELD(state, s32 *, AI_STATE_COMP_FLAG27) = 1;
                else if (!M2C_FIELD(info, u8 *, UNIT_INFO_FLAG_22) && !M2C_FIELD(info, u8 *, UNIT_INFO_FLAG_23) && M2C_FIELD(info, u8 *, UNIT_INFO_FLAG_24) && M2C_FIELD(info, u8 *, UNIT_INFO_FLAG_26))
                    M2C_FIELD(state, s32 *, AI_STATE_COMP_PLAIN) = 1;
                else
                    M2C_FIELD(state, s32 *, AI_STATE_COMP_OTHER) = 1;
                info = M2C_FIELD(unit, void **, 4);
                if (M2C_FIELD(info, u8 *, UNIT_INFO_FLAG_27) || !M2C_FIELD(info, u8 *, UNIT_INFO_FLAG_24))
                    invalid = 1;
                byteOff += 4;
            }
        }
        M2C_FIELD(state, u8 *, AI_STATE_COMP_VALID) = !invalid;
        ptr_array_slot_00(units);
    }
    if (M2C_FIELD(state, u8 *, AI_STATE_COMP_VALID))
        return 1;
    return 0;
}

#pragma thumb on
/* Classify the opposing team's category-6 and category-5 units into the AI
 * state's composition flags (+12 for a UNIT_INFO_FLAG_27 unit, +4 for a "plain"
 * 24/26-only unit, +8 for anything else), only while the +4 field is zero;
 * returns whether that field equals 2.
 * NOTE (same execution): the two collect-and-classify loops are identical apart
 * from the collected category (6 then 5); the sibling ai_state_check_team_units has the
 * same loop shape with extra stop/early-out logic. */
s32 ai_state_score_team_units(void *state) {
    void gfx_list_init(void *, void *, s32, s32);
    void ptr_array_slot_00(void *);
    M2C_UNK get_other_team_state();
    void team_collect_units_of_category(void *, s32, void *);
    extern s32 user_army_squad_gfx_list_kind_tag;
    u8 units[36];
    void *team;
    s32 i, j;
    u8 *info;
    if (M2C_FIELD(state, s32 *, AI_STATE_COMP_PLAIN) == 0) {
        gfx_list_init(units, &user_army_squad_gfx_list_kind_tag, 1355, 1);
        team = (void *)get_other_team_state(state);
        team_collect_units_of_category(team, AI_SCORE_CATEGORY_A, units);
        if (M2C_FIELD(units, s32 *, 8) >= 1) {
            for (i = 0; i < M2C_FIELD(units, s32 *, 8); i++) {
                info = M2C_FIELD(M2C_FIELD(units, void ***, 4)[i], u8 **, 4);
                if (info[UNIT_INFO_FLAG_27])
                    M2C_FIELD(state, s32 *, AI_STATE_COMP_FLAG27) = 1;
                else if (!info[UNIT_INFO_FLAG_22] && !info[UNIT_INFO_FLAG_23] && info[UNIT_INFO_FLAG_24] && info[UNIT_INFO_FLAG_26])
                    M2C_FIELD(state, s32 *, AI_STATE_COMP_PLAIN) = 1;
                else
                    M2C_FIELD(state, s32 *, AI_STATE_COMP_OTHER) = 1;
            }
        }
        team_collect_units_of_category(team, AI_SCORE_CATEGORY_B, units);
        if (M2C_FIELD(units, s32 *, 8) >= 1) {
            for (j = 0; j < M2C_FIELD(units, s32 *, 8); j++) {
                info = M2C_FIELD(M2C_FIELD(units, void ***, 4)[j], u8 **, 4);
                if (info[UNIT_INFO_FLAG_27])
                    M2C_FIELD(state, s32 *, AI_STATE_COMP_FLAG27) = 1;
                else if (!info[UNIT_INFO_FLAG_22] && !info[UNIT_INFO_FLAG_23] && info[UNIT_INFO_FLAG_24] && info[UNIT_INFO_FLAG_26])
                    M2C_FIELD(state, s32 *, AI_STATE_COMP_PLAIN) = 1;
                else
                    M2C_FIELD(state, s32 *, AI_STATE_COMP_OTHER) = 1;
            }
        }
        ptr_array_slot_00(units);
    }
    if (M2C_FIELD(state, s32 *, AI_STATE_COMP_PLAIN) == 2)
        return 1;
    return 0;
}
