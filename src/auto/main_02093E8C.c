/* 18 functions from 0x02093E8C to 0x02094E78 (main), found by ds-decomp. */
#include "common.h"
/* Readable aliases for shared helpers whose symbols cannot be renamed yet (stale matched-list
 * entries still call them by address). The emitted code and relocations are unchanged. */
#define ai_team_count_units_by_category ai_team_count_units_in_category
 #define ai_group_issue_order func_02097374
 #define ai_group_find_matching_order ai_group_find_matching_squad
 #define ai_group_try_issue_order func_02094344


#pragma thumb on

/* Picks the candidate unit of an AI category whose tagged board-position tile is
 * nearest (Manhattan distance) to a query tile, writes its 2-byte TeamRef to
 * outRef, and, when that is a different unit from the query's current ref, snaps
 * the query tile onto the newly selected unit.
 * NOTE (same execution): no byte-identical twin is known. select_nearest_unit_capped runs a
 * similar candidate scan but caps the distance and never moves the query tile. */
void select_nearest_unit_and_snap_query_pos(u8 *outRef, void *aiState, s32 unitCategory, u8 *queryPos) {
    void *get_current_ref();
    void entity_ref_list_init(void *, s32, s32);
    s32 collect_units_by_category(void *, void *, s32);
    s32 get_selected_unit(void *);
    void *get_unit_board_pos(s32, s32);
    s32 abs_i32(s32);
    s32 same_unit_ref(void *, void *);
    void array_entity_ref_slot_00(void *);
    u32 candidates[6];
    u8 selectedRef[2];
    u8 *work;
    s32 i, changed;
    u16 bestDist, dist;

    work = get_current_ref();
    selectedRef[0] = work[0];
    selectedRef[1] = work[1];
    entity_ref_list_init(candidates, AI_CANDIDATE_LIST_GROWTH, AI_CANDIDATE_LIST_AUTOSHRINK);
    bestDist = NO_UNIT_FOUND_DISTANCE;
    if (collect_units_by_category(aiState, candidates, unitCategory)) {
        for (i = 0; i < (s32)candidates[2]; i++) {
            work = (u8 *)get_selected_unit((u8 *)candidates[1] + i * 2);
            if (work) {
                work = get_unit_board_pos((s32)work, 0);
                dist = (u16)(abs_i32(work[BOARD_POS_TILE_X] - queryPos[BOARD_POS_TILE_X]) + abs_i32(work[BOARD_POS_TILE_Y] - queryPos[BOARD_POS_TILE_Y]));
                if (dist < bestDist) {
                    bestDist = dist;
                    selectedRef[0] = ((u8 *)candidates[1])[i * 2];
                    selectedRef[1] = ((u8 *)candidates[1])[i * 2 + 1];
                }
            }
        }
    }
    changed = same_unit_ref(selectedRef, get_current_ref()) == 0;
    if (changed) {
        work = get_unit_board_pos((s32)get_selected_unit(selectedRef), 0);
        queryPos[BOARD_POS_TILE_X] = work[BOARD_POS_TILE_X];
        queryPos[BOARD_POS_TILE_Y] = work[BOARD_POS_TILE_Y];
    }
    outRef[0] = selectedRef[0];
    outRef[1] = selectedRef[1];
    array_entity_ref_slot_00(candidates);
}

/* Finds a queued AI order marker by its (kind, payload) pair: scans the AI state's
 * issued-order marker queue and returns the index of the first marker whose kind word
 * and payload word match, or -1 when none is found.
 * NOTE (same execution): no byte-identical twin is known. ai_order_marker_remove_by_kind
 * scans the same queue but deletes every marker of a given kind instead of looking one up. */
s32 ai_order_marker_find_index(void *aiState, s32 markerKind, s32 markerPayload) {
    s32 i = 0;
    s32 count;
    void **markers;
    aiState = *(void **)((u8 *)aiState + AI_STATE_EFFECT_QUEUE);
    count = *(s32 *)((u8 *)aiState + GFX_LIST_COUNT);
    if (count > 0) {
        markers = *(void ***)((u8 *)aiState + GFX_LIST_ENTRIES);
        do {
            s32 *marker = *markers;
            if (marker[AI_ORDER_MARKER_KIND_WORD] == markerKind && marker[AI_ORDER_MARKER_PAYLOAD_WORD] == markerPayload) {
                return i;
            }
            markers++;
            i++;
        } while (i < count);
    }
    return -1;
}

/*
 * Recomputes a unit's AI body-effect score at UAM_BODY_SCORE_TOTAL. It starts at
 * zero, adds a large bonus for AI_CAT_THREAT_BONUS_HIGH late in the match while
 * the phase and unit-count gates hold, a smaller bonus for AI_CAT_THREAT_BONUS_LOW,
 * and the same smaller bonus when an early near-threat census finds no units in
 * range.
 * NOTE (same execution): no byte-identical twin is known; only the initializer
 * touches the same score field.
 */
void refresh_body_effect_score(void *effect) {
    u32 rng_get_frame_counter();
    u32 ai_count_category_units_in_range(void *, M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK init_byte_board_pos(M2C_UNK *, M2C_UNK, M2C_UNK);
    u32 origin[2];
    s32 noNearThreat;

    *(u16 *)((u8 *)effect + UAM_BODY_SCORE_TOTAL) = 0;
    if (*(s32 *)((u8 *)effect + AI_EVAL_CATEGORY) != AI_EVAL_CATEGORY_NONE) {
        if (rng_get_frame_counter() > AI_SCAN_START_TICK) {
            if (*(s16 *)((u8 *)effect + UAM_BODY_EVAL_PHASE) < 1) {
                if (*(s32 *)((u8 *)effect + UAM_BODY_UNIT_COUNT) > 0) {
                    if (*(s32 *)((u8 *)effect + AI_EVAL_CATEGORY) == AI_CAT_THREAT_BONUS_HIGH) {
                        *(u16 *)((u8 *)effect + UAM_BODY_SCORE_TOTAL) += AI_SCORE_HIGH_THREAT_BONUS;
                    }
                }
            }
        }
    }
    if (*(s32 *)((u8 *)effect + AI_EVAL_CATEGORY) == AI_CAT_THREAT_BONUS_LOW) {
        *(u16 *)((u8 *)effect + UAM_BODY_SCORE_TOTAL) += AI_SCORE_LOW_THREAT_BONUS;
    }
    noNearThreat = 0;
    if (rng_get_frame_counter() < AI_SCORE_NEAR_CENSUS_END) {
        if (*(u8 *)((u8 *)effect + UAM_BODY_EVAL_GATE) > AI_EVAL_GATE_MIN) {
            init_byte_board_pos(origin, noNearThreat, noNearThreat);
            if (ai_count_category_units_in_range(effect, AI_CAT_NEAR_THREAT, origin, noNearThreat) < 1) {
                noNearThreat = 1;
            }
        }
    }
    if (noNearThreat != 0) {
        *(u16 *)((u8 *)effect + UAM_BODY_SCORE_TOTAL) += AI_SCORE_LOW_THREAT_BONUS;
    }
}

/* Initializes one unit's AI controller effect: fills its tuning fields, board
 * positions and text buffer, allocates its five child effects and mirrors the
 * parameter byte into the shared AI state.  No other routine runs this same
 * initialization sequence; the per-unit AI routines only read the result. */
void *ai_unit_init(void *ai, s32 squad) {
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    u8 *get_query_param_pair();
    s32 rng_below(M2C_UNK);
    void *func_0208c8c4();
    s32 ai_group_get_state(void *);
    void *ai_unit_node_init(void *, s32);
    M2C_UNK ai_effect_create_other_team_squad(void *);
    M2C_UNK gfx_list_init(void *, M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK text_init(void *);
    M2C_UNK vector2u8_init(void *);
    M2C_UNK init_byte_board_pos(M2C_UNK *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_list_item_vtable;
    extern M2C_UNK g_ai_request_marker_vtable;
    extern M2C_UNK g_effect_alloc_desc;
    u8 param;
    void *marker;
    void *listMain;
    void *node;
    void *sprites;
    void *listSide;

    M2C_FIELD(ai, s32 *, AI_UNIT_SQUAD) = squad;
    M2C_FIELD(ai, s32 *, 20) = 40;
    M2C_FIELD(ai, s32 *, 24) = 0;
    M2C_FIELD(ai, s32 *, 28) = 0;
    M2C_FIELD(ai, u8 *, 33) = (u8)*get_query_param_pair();
    M2C_FIELD(ai, s32 *, 36) = 0;
    M2C_FIELD(ai, s32 *, 40) = 4;
    M2C_FIELD(ai, s8 *, AI_UNIT_KIND) = 3;
    M2C_FIELD(ai, u8 *, AI_UNIT_PARAM) = 9U;
    M2C_FIELD(ai, s8 *, 46) = 100;
    M2C_FIELD(ai, s8 *, 47) = 0;
    M2C_FIELD(ai, s32 *, 48) = 1000;
    M2C_FIELD(ai, s8 *, 52) = 1;
    M2C_FIELD(ai, s8 *, 54) = 0;
    M2C_FIELD(ai, s8 *, 55) = 0;
    M2C_FIELD(ai, s8 *, 56) = 0;
    M2C_FIELD(ai, s8 *, 57) = 0;
    M2C_FIELD(ai, s8 *, 58) = 0;
    M2C_FIELD(ai, s8 *, 59) = 0;
    M2C_FIELD(ai, s8 *, 60) = 1;
    M2C_FIELD(ai, s8 *, 61) = 0;
    M2C_FIELD(ai, s8 *, 62) = 0;
    M2C_FIELD(ai, s8 *, 63) = 0;
    init_byte_board_pos((M2C_UNK *)((u8 *)ai + AI_UNIT_POS), 0, 0);
    init_byte_board_pos((M2C_UNK *)((u8 *)ai + AI_UNIT_POS_SAVED), 0, 0);
    M2C_FIELD(ai, s16 *, AI_UNIT_TARGET) = 15;
    text_init(ai + AI_UNIT_TEXT);
    M2C_FIELD(ai, s8 *, AI_UNIT_FLAG) = 1;
    M2C_FIELD(ai, s32 *, AI_UNIT_TIMER) = 0;
    M2C_FIELD(ai, s8 *, 112) = 0;
    M2C_FIELD(ai, s32 *, 116) = 0;
    M2C_FIELD(ai, s32 *, 120) = 0;
    listMain = effect_alloc(36, &g_effect_alloc_desc, 74);
    if (listMain != NULL) {
        listMain = gfx_list_init(listMain, &g_effect_alloc_desc, 74, 1);
    }
    M2C_FIELD(ai, void **, AI_UNIT_LIST_MAIN) = listMain;
    node = effect_alloc(36, &g_effect_alloc_desc, 75);
    if (node != NULL) {
        node = ai_unit_node_init(node, squad);
    }
    M2C_FIELD(ai, void **, AI_UNIT_NODE) = node;
    marker = effect_alloc(24, &g_effect_alloc_desc, 76);
    if (marker != NULL) {
        M2C_FIELD(marker, M2C_UNK **, 0) = &g_list_item_vtable;
        M2C_FIELD(marker, s32 *, 4) = 0;
        M2C_FIELD(marker, M2C_UNK **, 0) = &g_ai_request_marker_vtable;
        vector2u8_init((u8 *)marker + 16);
    }
    M2C_FIELD(ai, void **, AI_UNIT_MARKER) = marker;
    sprites = effect_alloc(40, &g_effect_alloc_desc, 77);
    if (sprites != NULL) {
        sprites = func_0208c8c4();
    }
    M2C_FIELD(ai, void **, AI_UNIT_SPRITES) = sprites;
    listSide = effect_alloc(36, &g_effect_alloc_desc, 79);
    if (listSide != NULL) {
        listSide = gfx_list_init(listSide, &g_effect_alloc_desc, 79, 1);
    }
    M2C_FIELD(ai, void **, AI_UNIT_LIST_SIDE) = listSide;
    ai_effect_create_other_team_squad(M2C_FIELD(ai, void **, AI_UNIT_NODE));
    M2C_FIELD(M2C_FIELD(ai, void **, AI_UNIT_MARKER), s32 *, 8) = 0;
    M2C_FIELD(M2C_FIELD(ai, void **, AI_UNIT_MARKER), s8 *, 12) = 0;
    if (rng_below(4) == 1) {
        M2C_FIELD(ai, s8 *, AI_UNIT_FLAG) = 2;
    }
    param = M2C_FIELD(ai, u8 *, AI_UNIT_PARAM);
    M2C_FIELD((void *)ai_group_get_state(ai), u8 *, AI_STATE_PARAM) = param;
    M2C_FIELD(ai, s32 *, 124) = 0;
    M2C_FIELD(ai, s32 *, 128) = 0;
    M2C_FIELD(ai, s32 *, 132) = 0;
    M2C_FIELD(ai, s32 *, 136) = 0;
    M2C_FIELD(ai, s32 *, 140) = 0;
    M2C_FIELD(ai, s32 *, 144) = 0;
    M2C_FIELD(ai, s32 *, 148) = 0;
    M2C_FIELD(ai, s32 *, 152) = 0;
    return ai;
}

void *ai_unit_release(void *aiEffect) {
    M2C_UNK effect_free(s32);
    M2C_UNK ai_unit_sprites_release(s32);
    M2C_UNK ai_unit_node_release(s32);
    M2C_UNK text_free(void *);
    s32 spritesEffect;
    s32 nodeEffect;
    void **markerEffect;
    void **mainListEffect;
    void **sideListEffect;

    /* Destroys the five child effects of one per-unit AI controller (marker,
       sprite list, primary list, node and secondary list) and frees its text
       buffer; the caller frees the controller effect itself.
       NOTE (same execution): no byte-identical twin. user_army_squad_order_effect_release tears down an
       order effect with the same destroy/free pattern but a different layout. */
    markerEffect = *(void ***)((u8 *)aiEffect + AI_UNIT_MARKER);
    if (markerEffect != NULL) {
        (*(void (**)(void *))((u8 *)*markerEffect + 4))(markerEffect);
    }
    spritesEffect = *(s32 *)((u8 *)aiEffect + AI_UNIT_SPRITES);
    if (spritesEffect != 0) {
        ai_unit_sprites_release(spritesEffect);
        effect_free(spritesEffect);
    }
    mainListEffect = *(void ***)((u8 *)aiEffect + AI_UNIT_LIST_MAIN);
    if (mainListEffect != NULL) {
        (*(void (**)(void *))((u8 *)*mainListEffect + 4))(mainListEffect);
    }
    nodeEffect = *(s32 *)((u8 *)aiEffect + AI_UNIT_NODE);
    if (nodeEffect != 0) {
        ai_unit_node_release(nodeEffect);
        effect_free(nodeEffect);
    }
    sideListEffect = *(void ***)((u8 *)aiEffect + AI_UNIT_LIST_SIDE);
    if (sideListEffect != NULL) {
        (*(void (**)(void *))((u8 *)*sideListEffect + 4))(sideListEffect);
    }
    text_free((u8 *)aiEffect + AI_UNIT_TEXT);
    return aiEffect;
}

/* Copy the squad's resolved team ref into the AI unit's query team ref (+33), bind
 * that byte into the unit's node effect/team state, then recompute the destination
 * tile from the new ref.
 * NOTE (same execution): no byte-identical twin is known; ai_group_set_team_id_and_refresh shares the
 * set-a-byte-field, forward the +0 node pointer to a team helper, then refresh
 * skeleton but writes +35 and calls different helpers. */
void ai_unit_set_query_team_ref(void *unit, u8 *teamRef) {
    void ai_unit_refresh_destination_tile(void *);
    M2C_UNK ai_effect_bind_team_ref(s32, void *);
    M2C_FIELD(unit, u8 *, AI_UNIT_QUERY_TEAM_REF) = (u8)*teamRef;
    ai_effect_bind_team_ref(M2C_FIELD(unit, s32 *, AI_UNIT_NODE), unit + AI_UNIT_QUERY_TEAM_REF);
    ai_unit_refresh_destination_tile(unit);
}

/* Recomputes an AI unit's destination tile from its query direction effect: it resolves the
 * current floor's byte board position through the unit's +33 query team ref and copies x/y into
 * the destination tile. The (12,9) "no position" sentinel clears the destination to (0,0); any
 * real tile is also mirrored into the saved target tile.
 * NOTE (same execution): no byte-identical twin is known; ai_unit_set_query_team_ref sets the query ref and
 * calls this, and ai_group_unit_action_tick calls it again while the destination is unset. */
void ai_unit_refresh_destination_tile(void *unit) {
    M2C_UNK dir_effect_board_pos(M2C_UNK *, s32, void *);
    extern s32 g_current_floor;
    u32 boardPos[2];

    dir_effect_board_pos(boardPos, g_current_floor, (u8 *)unit + AI_UNIT_QUERY_TEAM_REF);
    *(u8 *)((u8 *)unit + AI_UNIT_DEST_TILE_X) = ((u8 *)boardPos)[BOARD_POS_TILE_X];
    *(u8 *)((u8 *)unit + AI_UNIT_DEST_TILE_Y) = ((u8 *)boardPos)[BOARD_POS_TILE_Y];
    if (*(volatile u8 *)((u8 *)unit + AI_UNIT_DEST_TILE_X) == UAM_NO_POS_X && *(volatile u8 *)((u8 *)unit + AI_UNIT_DEST_TILE_Y) == UAM_NO_POS_Y) {
        *(u8 *)((u8 *)unit + AI_UNIT_DEST_TILE_X) = 0;
        *(u8 *)((u8 *)unit + AI_UNIT_DEST_TILE_Y) = 0;
        return;
    }
    *(u8 *)((u8 *)unit + AI_UNIT_SAVED_TARGET_X) = *(u8 *)((u8 *)unit + AI_UNIT_DEST_TILE_X);
    *(u8 *)((u8 *)unit + AI_UNIT_SAVED_TARGET_Y) = *(u8 *)((u8 *)unit + AI_UNIT_DEST_TILE_Y);
}

/* Runs a squad's unit-action tick: clears the fallback-search flag, refreshes the
 * destination tile when it is unset, then dispatches by frame-counter parity —
 * even frames run the primary unit action when the unit kind is set, odd frames
 * try a targeted order / resource management before the fallback action.
 * NOTE (same execution): no byte-identical twin is known; the ai_group_get_state
 * prefix and the primary/fallback handlers are shared with the other per-unit AI
 * routines in this unit. */
void ai_group_unit_action_tick(void *group, s32 frameCounter) {
    s32 ai_group_try_target_order(void *);
    M2C_UNK ai_unit_primary_action(void *, s32);
    void ai_unit_fallback_action(void *);
    M2C_UNK ai_group_manage_resources(void *);
    M2C_UNK ai_group_get_state();
    s32 orderIssued;

    ai_group_get_state();
    orderIssued = 0;
    *(u8 *)((u8 *)group + AI_GROUP_SEARCHED_FLAG) = orderIssued;
    if (*(u8 *)((u8 *)group + AI_UNIT_DEST_TILE_X) == 0) {
        ai_unit_refresh_destination_tile(group);
    }
    if (!(frameCounter & 1)) {
        if (*(u8 *)((u8 *)group + AI_UNIT_KIND) != 0) {
            ai_unit_primary_action(group, frameCounter);
        }
    } else {
        if (*(u8 *)((u8 *)group + AI_GROUP_ENABLED) != 0) {
            orderIssued = ai_group_try_target_order(group);
            if (orderIssued == 0) {
                ai_group_manage_resources(group);
            }
        }
        if (orderIssued == 0) {
            ai_unit_fallback_action(group);
        }
    }
}

/* Execution is the same as the target: the entry pointer chain only differs in
 * which scratch register MWCC gives the intermediate (r0 here, r1 in the ROM). */
s32 ai_group_try_target_order(void *arg0) {
    s32 ai_group_can_issue_order(void *);
    s32 ai_group_get_state(void *);
    M2C_UNK func_020969a8(void *, s32, void *, void *);
    s32 func_0209ae70();
    s32 ai_group_find_matching_squad(s32, s32, s32);
    s32 ai_group_count_matching_actions(s32, s32, s32);
    s32 ai_group_count_actionable_units(s32, s32);
    M2C_UNK vector2u8_init(void *);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, void *);
    u8 sp20[8], sp18[8], sp10[8], sp8[8];
    s32 sp4 = 0, r4, r6, r7;
    u32 n;
    s32 type;
    void *p, *q;
    void *a;
    if (M2C_FIELD(arg0, u8 *, 61) == 0)
        goto done;
    a = M2C_FIELD(arg0, void **, 68);
    if (M2C_FIELD(a, void **, 8) == 0)
        goto done;
    r7 = 1;
    type = M2C_FIELD(M2C_FIELD(M2C_FIELD(a, void **, 8), void **, 8), u8 *, 92);
    switch (type) {
    case 16:
    case 17:
        r7 = 0;
        break;
    }
    r4 = ai_group_can_issue_order(arg0);
    if (r4 == 0)
        goto fail;
    if (ai_group_find_matching_squad(M2C_FIELD(arg0, s32 *, 0), 20,
                      M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 68), void **, 8), void **, 8), u8 *, 92)) != 0)
        goto fail;
    {
        ai_group_count_actionable_units(M2C_FIELD(arg0, s32 *, 0), 20);
        r6 = ai_group_count_matching_actions(M2C_FIELD(arg0, s32 *, 0), 22, 20);
        M2C_FIELD(arg0, s32 *, 108)++;
        r4 = -1;
        if (M2C_FIELD(arg0, u8 *, 32) == 0) {
            copy_byte_board_pos((M2C_UNK *)sp18, (u8 *)M2C_FIELD(arg0, void **, 68) + 16);
            r4 = func_0209ae70(M2C_FIELD(arg0, s32 *, 0), 1, sp18, 34, r7);
        }
        if (r4 < 0) {
            M2C_FIELD(arg0, u8 *, 32) = 1;
            if (r6 >= M2C_FIELD(arg0, u8 *, 45) - 1)
                goto use_second;
            if ((u32)r6 > 1) {
                if (M2C_FIELD(arg0, s32 *, 108) > 55)
                    goto use_second;
                q = (void *)ai_group_get_state(arg0);
                n = M2C_FIELD(q, u32 *, 60);
                if (M2C_FIELD(q, u16 *, 88) > n)
                    n = 0;
                if (n > 1500 || M2C_FIELD(M2C_FIELD(arg0, void **, 68), u8 *, 12) > 75)
                    goto use_second;
                if ((u32)r6 > 2) {
                    q = (void *)ai_group_get_state(arg0);
                    n = M2C_FIELD(q, u32 *, 60);
                    if (M2C_FIELD(q, u16 *, 88) > n)
                        n = 0;
                    if (n > 750) {
                    use_second:
                        copy_byte_board_pos((M2C_UNK *)sp10, (u8 *)M2C_FIELD(arg0, void **, 68) + 16);
                        r4 = func_0209ae70(M2C_FIELD(arg0, s32 *, 0), 1, sp10, 22, r7);
                    }
                }
            }
        }
        if (r4 > -1 && M2C_FIELD(M2C_FIELD(arg0, void **, 68), void **, 8) != 0) {
            vector2u8_init(sp20);
            copy_byte_board_pos((M2C_UNK *)sp8, (u8 *)M2C_FIELD(arg0, void **, 68) + 16);
            func_020969a8(arg0, r4, M2C_FIELD(M2C_FIELD(arg0, void **, 68), void **, 8), sp8);
            sp4 = 1;
        }
        goto done;
    }
fail:
    if (r4 == 0) {
        p = M2C_FIELD(arg0, void **, 68);
        if (M2C_FIELD(p, u8 *, 12) > 10)
            M2C_FIELD(p, u8 *, 12)--;
    }
done:
    return sp4;
}

/* Run a unit's primary AI tick: refresh category-one request markers, choose a
 * target every 12 frames, otherwise decide/order and top up item resupply, and
 * spawn a request marker every 4 frames.  Returns 1 if the unit could not act.
 * NOTE (same execution): the ai_group_get_state / category-count query prefix is
 * shared with ai_unit_decide_action, ai_unit_fallback_action and ai_unit_mark_threats. */
s32 ai_unit_primary_action(void *unit, s32 frameCounter) {
    s32 ai_count_category_one_units();
    M2C_UNK ai_group_pick_target_and_order(void *);
    void ai_unit_spawn_request_marker(void *);
    M2C_UNK ai_unit_maybe_issue_primary_order(void *);
    void ai_unit_request_item_resupply(void *);
    s32 ai_unit_decide_action(void *, s32);
    M2C_UNK func_02094e78(void *, s32, u8);
    M2C_UNK ai_group_get_state();
    M2C_UNK ai_unit_choose_target(void *, u16);
    s32 ai_group_count_actionable_units(s32, M2C_UNK);
    s32 categoryOneCount;
    s32 result;

    result = 0;
    ai_group_get_state();
    categoryOneCount = ai_count_category_one_units();
    func_02094e78(unit, categoryOneCount, *(u8 *)((u8 *)unit + AI_UNIT_KIND));
    if (categoryOneCount != 0) {
        if ((frameCounter % 12) == 0) {
            ai_unit_choose_target(unit, *(u16 *)((u8 *)unit + AI_UNIT_TARGET));
            return 0;
        }
        if (ai_unit_decide_action(unit, categoryOneCount) != 0) {
            result = 1;
        } else {
            ai_group_pick_target_and_order(unit);
            if (ai_group_count_actionable_units(*(s32 *)unit, 20) != 0) {
                ai_unit_maybe_issue_primary_order(unit);
            }
        }
        ai_unit_request_item_resupply(unit);
    } else {
        result = 1;
    }
    if (!(3 & frameCounter)) {
        ai_unit_spawn_request_marker(unit);
    }
    return result;
}

/* Fallback per-unit AI action, run from ai_group_unit_action_tick when the primary reactions
 * (ai_group_try_target_order / ai_group_manage_resources) decline. It first tries a strike on a nearby
 * target, then falls back to repositioning toward one with ally/range checks.
 * Same execution as this module's other per-unit AI routines ai_unit_decide_action
 * and ai_unit_mark_threats, which share the ai_group_get_state/ai_group_count_matching_actions/func_0209ae70
 * query chain. */
void ai_unit_fallback_action(void *unit) {
    void *get_other_team_state(void *);
    void *get_query_state(void);
    void ai_unit_mark_threats(void *);
    M2C_UNK init_byte_board_pos(M2C_UNK *, M2C_UNK, M2C_UNK);
    s32 ai_group_get_state(void *);
    s32 ai_count_category_one_units();
    s32 ai_group_count_matching_actions(s32, M2C_UNK, M2C_UNK);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, void *);
    s32 func_0209ae70();
    u32 ai_count_category_units(void *, s32, s32);
    s32 ai_choose_action_17(void *, s32);
    s32 ai_group_count_squads_of_category(s32, s32);
    void array_u8_init(void *, s32);
    void ai_group_collect_squad_ids_for_category(s32, s32, void *);
    void *find_entity_by_id(s32, s32);
    void unit_cancel_targets(void);
    void byte_vector_dtor(void *);
    void pair_vec_init(void *, s32);
    void func_02092644(s32, void *, s32, void *, s32, s32);
    void pair_vec_copy_assign(void *, void *);
    void ai_filter_full_health_units(s32, void *);
    void ai_filter_incomplete_build_units(s32, void *);
    s32 func_02094938(void *, s32, void *);
    void array_entity_ref_slot_00(void *);
    u32 turnCount, nearbyCount, matchCount, minDistance;
    s32 outcome, maxAllies, countOrTarget;
    u32 originPos[2], attackPos[2], movePos[2], searchPos[2], retryPos[2], approachPos[2], allyList[6], candidateList[6], filteredList[6];
    turnCount = *(u32 *)((u8 *)get_other_team_state((u8 *)unit + 33) + 144);
    if (*(s32 *)((u8 *)get_query_state() + 116))
        ai_unit_mark_threats(unit);
    init_byte_board_pos(originPos, 0, 0);
    nearbyCount = ai_count_category_one_units(ai_group_get_state(unit));
    matchCount = ai_group_count_matching_actions(*(s32 *)unit, 22, 20);
    outcome = 0;
    if ((*(u8 *)((u8 *)unit + 32) == 0 || matchCount > 6) && nearbyCount > 2 &&
        (*(s32 *)(*(s32 *)((u8 *)unit + 68) + 8) == 0 || *(u8 *)(*(s32 *)(*(s32 *)(*(s32 *)((u8 *)unit + 68) + 8) + 8) + 92) != 17)) {
        copy_byte_board_pos(attackPos, (u8 *)unit + 72);
        countOrTarget = func_0209ae70(*(s32 *)unit, 1, attackPos, 22, 1);
        if (ai_count_category_units((void *)ai_group_get_state(unit), 17, 0) < *(u8 *)((u8 *)unit + 104) && countOrTarget > -1)
            outcome = ai_choose_action_17(unit, countOrTarget);
    }
    if (!outcome)
        goto next;
    return;
next:
    maxAllies = 1;
    if ((s32)nearbyCount <= 3)
        goto end;
    if (nearbyCount > 5) {
        void *state = (void *)ai_group_get_state(unit);
        u32 moveRange = *(u32 *)((u8 *)state + 60);
        if (*(u16 *)((u8 *)state + 88) > moveRange)
            moveRange = 0;
        if (moveRange > 1500)
            maxAllies = 2;
    }
    countOrTarget = ai_group_count_squads_of_category(*(s32 *)unit, 1);
    if (maxAllies < countOrTarget) {
        array_u8_init(allyList, 1);
        ai_group_collect_squad_ids_for_category(*(s32 *)unit, 1, allyList);
        if ((s32)allyList[2] > 0 && find_entity_by_id(*(s32 *)unit, *(u8 *)allyList[1])) {
            unit_cancel_targets();
            byte_vector_dtor(allyList);
            return;
        }
        byte_vector_dtor(allyList);
    }
    if (ai_group_count_matching_actions(*(s32 *)unit, 20, 20) > 0 && countOrTarget < maxAllies && *(u8 *)((u8 *)unit + 32) == 0) {
        copy_byte_board_pos(movePos, (u8 *)unit + 72);
        outcome = func_0209ae70(*(s32 *)unit, 1, movePos, 34, 1);
        ai_group_get_state(unit);
        matchCount = ai_group_count_matching_actions(*(s32 *)unit, 22, 20);
        minDistance = (u8)(*(u8 *)((u8 *)unit + 45) >> 1);
        if (minDistance < 4)
            minDistance = 4;
        if (outcome > 0 || matchCount > minDistance) {
            pair_vec_init(candidateList, 1);
            pair_vec_init(filteredList, 1);
            copy_byte_board_pos(searchPos, (u8 *)unit + 72);
            func_02092644(ai_group_get_state(unit), candidateList, 20, searchPos, 15, 1);
            pair_vec_copy_assign(filteredList, candidateList);
            ai_filter_full_health_units(ai_group_get_state(unit), filteredList);
            if ((s32)filteredList[2] < 0)
                ai_filter_incomplete_build_units(ai_group_get_state(unit), filteredList);
            if ((s32)filteredList[2] > 0) {
                if (outcome < 0 && turnCount > 355) {
                    copy_byte_board_pos(retryPos, (u8 *)unit + 72);
                    outcome = func_0209ae70(*(s32 *)unit, 1, retryPos, 22, 1);
                }
                if (outcome > 0) {
                    copy_byte_board_pos(approachPos, (u8 *)unit + 72);
                    func_02094938(unit, outcome, approachPos);
                }
            }
            array_entity_ref_slot_00(filteredList);
            array_entity_ref_slot_00(candidateList);
        }
    }
end:
    return;
}

/* Periodically scan a unit's surroundings and spawn marker effects pointing at
 * interesting positions: a distant and a nearby unit of different categories,
 * then a selected unit inside a region when the per-unit rescan delay expires.
 * Same execution as ai_unit_decide_action and ai_unit_fallback_action, which
 * share the ai_group_get_state/ai_group_count_matching_actions/func_0209ae70 query chain. */
void ai_unit_mark_threats(void *unit) {
    struct Pair {
        u8 x;
        u8 y;
    };
    u32 rng_get_frame_counter();
    void *get_current_ref();
    void *get_other_team_state(void *);
    s32 ai_group_get_state(void *);
    u32 ai_count_category_units(void *, s32, s32);
    void ai_select_stalest_unit_ref(void *, s32, s32, s32);
    s32 same_unit_ref(void *, void *);
    void entity_ref_list_init(void *, s32, s32);
    void pair_vec_push(void *, struct Pair);
    s32 sim_team_get_id(void *);
    void make_retire_order(s32, void *);
    void query_enqueue_pending_effect();
    void array_entity_ref_slot_00(void *);
    s32 get_selected_unit(void *);
    void pos_list_init(void *, s32);
    s32 sim_unit_collect_footprint_query_positions(s32, void *);
    void stack_array_entity_ref_slot_00(void *);
    u8 sp78[24];
    u8 sp60[24];
    u8 sp20[64];
    u8 sp8[24];
    u8 sp4[4];
    u8 sp0[4];
    struct Pair pair;
    void *unitData = unit;
    u8 *currentPos;
    s32 different;
    void *query;

    if (rng_get_frame_counter() % AI_SCAN_INTERVAL != 0)
        return;
    currentPos = (u8 *)get_current_ref();
    sp0[6] = currentPos[0];
    sp0[7] = currentPos[1];
    query = get_other_team_state((u8 *)unitData + 33);
    if (rng_get_frame_counter() > AI_SCAN_START_TICK) {
        if (ai_count_category_units((void *)ai_group_get_state(unitData), AI_CAT_NEAR_THREAT, 0) > 1) {
            ai_select_stalest_unit_ref(sp4, ai_group_get_state(unitData), AI_CAT_NEAR_THREAT, AI_NEAR_THREAT_MAX_AGE);
            sp0[6] = sp4[0];
            sp0[7] = sp4[1];
            if (same_unit_ref(sp4 + 2, get_current_ref()) == 0)
                different = 1;
            else
                different = 0;
            if (different) {
                entity_ref_list_init(sp78, 1, 1);
                pair = *(struct Pair *)((u8 *)sp0 + 6);
                pair_vec_push(sp78, pair);
                make_retire_order(sim_team_get_id(query), sp78);
                query_enqueue_pending_effect();
                array_entity_ref_slot_00(sp78);
                return;
            }
        }
        if (ai_count_category_units((void *)ai_group_get_state(unitData), AI_CAT_FAR_THREAT, 0) > 1) {
            ai_select_stalest_unit_ref(sp0 + 2, ai_group_get_state(unitData), AI_CAT_FAR_THREAT, AI_FAR_THREAT_MAX_AGE);
            sp0[6] = sp0[2];
            sp0[7] = sp0[3];
            if (same_unit_ref(sp4 + 2, get_current_ref()) == 0)
                different = 1;
            else
                different = 0;
            if (different) {
                entity_ref_list_init(sp60, 1, 1);
                pair = *(struct Pair *)((u8 *)sp0 + 6);
                pair_vec_push(sp60, pair);
                make_retire_order(sim_team_get_id(query), sp60);
                query_enqueue_pending_effect();
                array_entity_ref_slot_00(sp60);
            }
        }
    }
    if (rng_get_frame_counter() > *(u32 *)((u8 *)unitData + 28) + AI_RESCAN_TICKS) {
        s32 obj;
        *(u32 *)((u8 *)unitData + 28) = rng_get_frame_counter();
        ai_select_stalest_unit_ref(sp0, ai_group_get_state(unitData), AI_CAT_SELECTED_UNIT, AI_RESCAN_TICKS);
        sp0[6] = sp0[0];
        sp0[7] = sp0[1];
        obj = get_selected_unit(sp4 + 2);
        pos_list_init(sp20, 1);
        if (obj && sim_unit_collect_footprint_query_positions(obj, sp20) == 0) {
            entity_ref_list_init(sp8, 1, 1);
            pair = *(struct Pair *)((u8 *)sp0 + 6);
            pair_vec_push(sp8, pair);
            make_retire_order(sim_team_get_id(query), sp8);
            query_enqueue_pending_effect();
            array_entity_ref_slot_00(sp8);
        }
        stack_array_entity_ref_slot_00(sp20);
    }
}

// NOTE: execution-equivalent to the original. The original's null test after
// find_entity_by_id emits a flag-setting `mov r1, r0; beq; ldr r0, [r1, #32]`;
// MWCC emits `cmp r0, #0; beq; ldr r0, [r0, #32]`. Same pointer test and field
// load, 99.1% match; no C form or compiler version reproduces the target peephole.
s32 func_02094938(void *arg0, s32 arg1, void *arg2) {
    M2C_UNK board_pos_registry_get();
    s32 user_job_repair_action_spawn(void *);
    s32 ai_group_get_query_state(void *);
    M2C_UNK action_pick_target_pos_from_queried_unit(void *);
    s32 ai_order_attach_with_rebound_target(s32, s32, s32, s32);
    void *find_entity_by_id(s32, s32);
    M2C_UNK func_0209e744(s32, void *, s32, s32 *, s32, s32);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, void *);
    s32 temp_r7;
    void *sub;
    s32 sp18;
    u8 sp10[8];
    u8 sp8[8];
    void *temp_r1;

    sp18 = 0;
    if (arg1 < 0) {
        return 0;
    }
    if (*(u8 *)((u8 *)arg2 + 4) == 0) {
        *(u8 *)((u8 *)arg2 + 4) = *(u8 *)((u8 *)arg0 + 76);
        *(u8 *)((u8 *)arg2 + 5) = *(u8 *)((u8 *)arg0 + 77);
    }
    if (*(u8 *)((u8 *)arg2 + 4) == 0) {
        temp_r1 = find_entity_by_id(*(s32 *)arg0, arg1);
        if (temp_r1 != NULL && (sub = *(void **)((u8 *)temp_r1 + 32), (u8)*(u32 *)((u8 *)sub + 8) != 0)) {
            action_pick_target_pos_from_queried_unit(sp10);
            *(u8 *)((u8 *)arg2 + 4) = sp10[4];
            *(u8 *)((u8 *)arg2 + 5) = sp10[5];
        } else {
            return 0;
        }
    }
    board_pos_registry_get();
    temp_r7 = user_job_repair_action_spawn((u8 *)arg0 + 33);
    copy_byte_board_pos((M2C_UNK *)sp8, arg2);
    func_0209e744(ai_group_get_query_state(arg0), sp8, 1, &sp18, 0, -1);
    if (sp18 == 0) {
        return 0;
    }
    return ai_order_attach_with_rebound_target(*(s32 *)arg0, arg1, sp18, temp_r7);
}

/* Once per AI unit, resolves the nearest build-category unit to the group's board position as the
 * unit's saved target tile, then issues a category-7 order toward that position when the request
 * gate is open and the opposing team has no such units left.
 * NOTE (same execution): no byte-identical twin is known. The capped nearest-unit scan mirrors
 * select_nearest_unit_and_snap_query_pos without snapping the query tile, and the order-issue tail
 * is the same ai_group_issue_order call made by the other AI group order handlers. */
s32 ai_group_pick_target_and_order(void *aiUnit) {
    void *get_unit_board_pos(s32, s32);
    u32 ai_team_count_units_by_category(s32, s32, s32);
    s32 get_selected_unit(void *);
    void *get_other_team_state(void *);
    M2C_UNK select_nearest_unit_capped(M2C_UNK *, s32, M2C_UNK *, s32, s32);
    s32 ai_group_get_state(void *);
    M2C_UNK ai_group_issue_order(void *, M2C_UNK, M2C_UNK *, M2C_UNK, s32);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, void *);
    struct RefPair {
        u8 a;
        u8 b;
    };
    u32 originPos[2];
    u32 orderPos[2];
    u8 selectedRef[4];
    void *otherTeam;
    u8 targetY;
    void *unit;

    if (*(u8 *)((u8 *)aiUnit + AI_UNIT_TARGET_SET_FLAG) == 0) {
        copy_byte_board_pos((M2C_UNK *)originPos, (u8 *)aiUnit + AI_UNIT_POS);
        select_nearest_unit_capped((M2C_UNK *)selectedRef, ai_group_get_state(aiUnit), (M2C_UNK *)originPos, NO_UNIT_FOUND_DISTANCE, 7);
        *(struct RefPair *)(selectedRef + 2) = *(struct RefPair *)selectedRef;
        if (get_selected_unit(selectedRef + 2) != 0) {
            unit = get_unit_board_pos(get_selected_unit(selectedRef + 2), 0);
            *(u8 *)((u8 *)aiUnit + AI_UNIT_SAVED_TARGET_X) = *(u8 *)((u8 *)unit + BOARD_POS_TILE_X);
            targetY = *(u8 *)((u8 *)unit + BOARD_POS_TILE_Y);
        } else {
            *(u8 *)((u8 *)aiUnit + AI_UNIT_SAVED_TARGET_X) = *(u8 *)((u8 *)aiUnit + AI_UNIT_DEST_TILE_X);
            targetY = *(u8 *)((u8 *)aiUnit + AI_UNIT_DEST_TILE_Y);
        }
        *(u8 *)((u8 *)aiUnit + AI_UNIT_SAVED_TARGET_Y) = targetY;
        *(u8 *)((u8 *)aiUnit + AI_UNIT_TARGET_SET_FLAG) = 1;
    }
    otherTeam = get_other_team_state((u8 *)aiUnit + AI_GROUP_CATEGORY);
    if (*(u8 *)((u8 *)aiUnit + AI_STATE_FLAG59) != 0 && ai_team_count_units_by_category((s32)otherTeam, 7, 0) < 1) {
        copy_byte_board_pos((M2C_UNK *)orderPos, (u8 *)aiUnit + AI_UNIT_POS);
        ai_group_issue_order(aiUnit, 7, orderPos, 75, 0);
    }
}

/*
 * When the per-unit request gate is open, spawn a request marker for the other
 * team's category-0 units: bail if that category already has a marker, gather
 * the units, then build a marker holding the first unit's ref and this unit's
 * destination tile and add it to the marker-list container (clearing it first);
 * close the gate when no units were found.  The gather/build/add tail is the
 * same execution as func_02094e78's marker spawn, with different gfx/effect
 * kinds and category; no byte-for-byte whole-function twin is known.
 */
void ai_unit_spawn_request_marker(void *unit) {
    void *get_other_team_state(void *);
    u32 ai_marker_list_count_category(s32, M2C_UNK, M2C_UNK *);
    void ai_marker_list_add(s32, M2C_UNK, s32);
    void ai_marker_list_clear(s32);
    void team_collect_units_of_category(s32, M2C_UNK, M2C_UNK *);
    void *effect_alloc(s32, M2C_UNK *, s32);
    M2C_UNK vector2u8_init(void *);
    void ptr_array_slot_00(void *);
    u32 ai_count_category_units(void *, s32, s32);
    s32 ai_group_get_state(void *);
    M2C_UNK gfx_list_init(void *, M2C_UNK *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_effect_alloc_desc;
    extern M2C_UNK g_list_item_vtable;
    extern M2C_UNK g_ai_request_marker_vtable;
    void *otherTeam;
    s32 scratchIndex;
    u8 units[36];
    void *marker;

    if (M2C_FIELD(unit, u8 *, AI_UNIT_REQUEST_FLAG) == 0) {
        return;
    }
    otherTeam = get_other_team_state((u8 *)unit + 33);
    if (ai_count_category_units((void *)ai_group_get_state(unit), 0, 0) >= 1) {
        return;
    }
    if ((u8)ai_marker_list_count_category(M2C_FIELD(unit, s32 *, AI_UNIT_MARKER_LIST), 0, (M2C_UNK *)&scratchIndex) != 0) {
        return;
    }
    gfx_list_init(units, &g_effect_alloc_desc, 583, 1);
    team_collect_units_of_category((s32)otherTeam, 0, units);
    if (*(s32 *)((u8 *)units + 8) > 0) {
        ai_marker_list_clear(M2C_FIELD(unit, s32 *, AI_UNIT_MARKER_LIST));
        marker = effect_alloc(24, &g_effect_alloc_desc, 590);
        if (marker != NULL) {
            *(void **)marker = &g_list_item_vtable;
            *(s32 *)((u8 *)marker + 4) = 0;
            *(void **)marker = &g_ai_request_marker_vtable;
            vector2u8_init((u8 *)marker + 16);
        }
        *(s32 *)((u8 *)marker + AI_REQUEST_MARKER_ACTION) = *(s32 *)*(void **)((u8 *)units + 4);
        *(u8 *)((u8 *)marker + AI_REQUEST_MARKER_VALUE_BYTE) = 100;
        *(u8 *)((u8 *)marker + AI_REQUEST_MARKER_POS) = M2C_FIELD(unit, u8 *, AI_UNIT_DEST_POS);
        *(u8 *)((u8 *)marker + AI_REQUEST_MARKER_POS + 1) = M2C_FIELD(unit, u8 *, AI_UNIT_DEST_POS + 1);
        ai_marker_list_add(M2C_FIELD(unit, s32 *, AI_UNIT_MARKER_LIST), marker, 1);
    } else {
        M2C_FIELD(unit, u8 *, AI_UNIT_REQUEST_FLAG) = 0;
    }
    ptr_array_slot_00(units);
}

/* Issues this unit's primary special order when it has not been given one already: if no
 * category-13 order is pending, and there are no nearby category-13 units but more than four
 * category-20 allies, it orders category 13 toward its saved board position. Returns the
 * already-set order flag when one is pending.
 * NOTE (same execution): no byte-identical twin is known; the nearby-unit censuses are the
 * same ai_count_category_units_in_range calls used by the other per-unit AI routines. */
s32 ai_unit_maybe_issue_primary_order(void *unit) {
    u32 ai_count_category_units_in_range(void *, M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 ai_group_get_state(void *);
    M2C_UNK ai_group_issue_order(void *, M2C_UNK, M2C_UNK *, M2C_UNK, s32);
    s32 ai_group_find_matching_order(s32, s32, s32);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, void *);
    u32 primaryPos[2], allyPos[2], orderPos[2];
    u32 allyCount, primaryCount;
    if (*(u8 *)((u8 *)unit + AI_UNIT_PRIMARY_ORDER_FLAG) != 0)
        return *(u8 *)((u8 *)unit + AI_UNIT_PRIMARY_ORDER_FLAG);
    if (ai_group_find_matching_order(*(s32 *)unit, AI_CAT_ALL_UNITS, AI_CAT_PRIMARY_ORDER) == 0) {
        copy_byte_board_pos((M2C_UNK *)primaryPos, (u8 *)unit + AI_UNIT_POS);
        primaryCount = ai_count_category_units_in_range((void *)ai_group_get_state(unit), AI_CAT_PRIMARY_ORDER, (M2C_UNK *)primaryPos, AI_ORDER_SCAN_RADIUS);
        copy_byte_board_pos((M2C_UNK *)allyPos, (u8 *)unit + AI_UNIT_POS);
        allyCount = ai_count_category_units_in_range((void *)ai_group_get_state(unit), AI_CAT_ALL_UNITS, (M2C_UNK *)allyPos, AI_ORDER_SCAN_RADIUS);
        if (primaryCount == 0 && allyCount > 4) {
            copy_byte_board_pos((M2C_UNK *)orderPos, (u8 *)unit + AI_UNIT_POS_SAVED);
            ai_group_issue_order(unit, AI_CAT_PRIMARY_ORDER, orderPos, AI_PRIMARY_ORDER_VALUE, 0);
        }
    }
}

void ai_unit_request_item_resupply(void *unit) {
    s32 inventory_free_slots(void *);
    void *get_other_team_state(void *);
    M2C_UNK ai_group_issue_order(void *, M2C_UNK, M2C_UNK *, M2C_UNK, s32);
    s32 ai_group_count_matching_actions(s32, M2C_UNK, M2C_UNK);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, void *);
    s32 ordersNeeded = 1;
    u32 savedPos[2];
    void *team;

    /* Budget up to two support-A resupply orders for this unit's team: start from one
     * (two when its resources exceed AI_RESOURCE_RICH_THRESHOLD), subtract the free
     * inventory slots, and when orders are still needed and outnumber the group's
     * pending matching actions, issue one toward the unit's saved board position.
     * NOTE (same execution): no byte-identical twin is known; the similar area-target
     * helpers share only the copy_byte_board_pos / ai_group_issue_order tail. */
    team = get_other_team_state((u8 *)unit + AI_UNIT_QUERY_TEAM_REF);
    if (*(u32 *)((u8 *)team + TEAM_RESOURCES) > AI_RESOURCE_RICH_THRESHOLD) {
        ordersNeeded = 2;
    }
    ordersNeeded -= inventory_free_slots(team);
    if (ordersNeeded > 0) {
        if (ordersNeeded > 2) {
            ordersNeeded = 2;
        }
        if (ordersNeeded > ai_group_count_matching_actions(*(s32 *)unit, AI_CAT_ALL_UNITS, ITEM_CAT_SUPPORT_A)) {
            copy_byte_board_pos(savedPos, (u8 *)unit + AI_UNIT_POS_SAVED);
            ai_group_issue_order(unit, ITEM_CAT_SUPPORT_A, savedPos, AI_RESUPPLY_ORDER_PRIORITY, 0);
        }
    }
}

#pragma opt_common_subs off
/* Unit AI decision routine: picks one action for a unit's turn. It first tries an
 * item/ability on a nearby target (item choice, validity and range checks through
 * occ_grid_find_nearest_tile_target/func_02097374); otherwise it picks the nearest reachable target and
 * hands off to sim_approach_target_entity. Returns 1 if it acted, 0 otherwise.
 * Same execution as this module's other per-unit AI routines ai_unit_fallback_action and
 * ai_unit_mark_threats, which share the ai_group_get_state/ai_group_count_matching_actions/func_0209ae70 query
 * chain; driven from ai_unit_primary_action once per unit turn. */
s32 ai_unit_decide_action(void *unit, s32 searchBudget) {
    s32 ai_group_get_state(void *);
    s32 ai_group_count_actionable_units(s32, s32);
    s32 ai_group_find_matching_squad(s32, s32, s32);
    void *get_floor_tile_count(s32);
    void *get_other_team_state(void *);
    u32 ai_team_count_units_in_category(s32, s32, s32);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, void *);
    s32 occ_grid_find_nearest_tile_target(void *, void *, void *, s32, s32);
    s32 abs_i32(s32);
    M2C_UNK func_02097374(void *, M2C_UNK, M2C_UNK *, M2C_UNK, s32);
    M2C_UNK init_byte_board_pos(M2C_UNK *, M2C_UNK, M2C_UNK);
    s32 ai_group_count_matching_actions(s32, s32, s32);
    s32 func_0209ae70(s32, s32, void *, s32, s32);
    s32 sim_approach_target_entity(void *, s32, void *);
    extern s32 g_current_floor;

    u8 *unitData = (u8 *)unit;
    u32 targetPos[2];
    u32 hintedPos[2];
    u32 actionPos[2];
    u32 candidatePos[2];
    u32 fallbackPos[2];
    u32 approachPos[2];
    u16 rangeHint;
    s32 acted = 0;
    s32 allyCount;
    s32 inRange;
    s32 usedItem;
    s32 targetId;

    if (*(s32 *)((u8 *)ai_group_get_state(unit) + 72) < *(s32 *)(unitData + 40)) {
        inRange = 1;
    } else {
        inRange = 0;
    }

    usedItem = 0;
    allyCount = ai_group_count_actionable_units(*(s32 *)unitData, 20);

    if (!inRange) {
        if (*(s32 *)(unitData + 40) != 0) {
            void *state = (void *)ai_group_get_state(unit);
            u32 moveRange = *(u32 *)((u8 *)state + 60);
            if (*(u16 *)((u8 *)state + 88) > moveRange)
                moveRange = 0;
            if (moveRange < *(u32 *)(unitData + 48))
                goto check;
        }
        if ((u32)allyCount <= 2)
            goto done;
        {
            void *state = (void *)ai_group_get_state(unit);
            u32 moveRange = *(u32 *)((u8 *)state + 60);
            if (*(u16 *)((u8 *)state + 88) > moveRange)
                moveRange = 0;
            if (moveRange < 2575)
                goto check;
        }
        goto done;
    }

check:
    if (unitData[61] &&
        (*(s32 *)(unitData + 116) == 0 || *(s32 *)(*(s32 *)(unitData + 68) + 8) == 0 ||
         (*(u8 *)(*(s32 *)(unitData + 68) + 12) < 75 && *(s32 *)(*(s32 *)(unitData + 68) + 8) != *(s32 *)(unitData + 116))) &&
        unitData[52]) {
        void *state = (void *)ai_group_get_state(unit);
        u32 moveRange = *(u32 *)((u8 *)state + 60);
        if (*(u16 *)((u8 *)state + 88) > moveRange)
            moveRange = 0;
        if (moveRange > 1920 || *(u8 *)((u8 *)ai_group_get_state(unit) + 66) > 10) {
            u8 itemIndex = (u8)(s32)get_floor_tile_count(g_current_floor);
            u32 itemPower = ai_team_count_units_in_category((s32)get_other_team_state(unitData + 33), 9, 0);
            if (unitData[52] > itemIndex)
                unitData[52] = itemIndex;
            if (itemPower < unitData[52] && ai_group_find_matching_squad(*(s32 *)unitData, 20, 9) == 0) {
                copy_byte_board_pos((M2C_UNK *)targetPos, unitData + 72);
                rangeHint = 10;
                if (occ_grid_find_nearest_tile_target((void *)ai_group_get_state(unit), targetPos, &rangeHint, 1, 0)) {
                    s32 actionType = 76;
                    state = (void *)ai_group_get_state(unit);
                    moveRange = *(u32 *)((u8 *)state + 60);
                    if (*(u16 *)((u8 *)state + 88) > moveRange)
                        moveRange = 0;
                    if (moveRange > 1920) {
                        if ((u16)(abs_i32(((u8 *)targetPos)[4] - unitData[76]) + abs_i32(((u8 *)targetPos)[5] - unitData[77])) < 15) {
                            actionType = 99;
                        }
                    }
                    copy_byte_board_pos((M2C_UNK *)actionPos, (void *)targetPos);
                    if (func_02097374(unit, 9, (M2C_UNK *)actionPos, actionType, 0)) {
                        usedItem = 1;
                    }
                } else {
                    unitData[52] = 0;
                }
            }
        }
    }

    if (usedItem) {
        if ((u32)searchBudget <= 1)
            goto done;
    }

    targetId = -1;
    init_byte_board_pos((M2C_UNK *)hintedPos, 0, 0);
    {
        s32 matchCount = ai_group_count_matching_actions(*(s32 *)unitData, 22, 20);
        if (matchCount == 0) {
            copy_byte_board_pos((M2C_UNK *)candidatePos, unitData + 72);
            targetId = func_0209ae70(*(s32 *)unitData, 1, candidatePos, 34, 1);
        } else if ((u32)matchCount < (u32)searchBudget && (u32)searchBudget > 1 && allyCount != 0) {
            copy_byte_board_pos((M2C_UNK *)fallbackPos, unitData + 72);
            targetId = func_0209ae70(*(s32 *)unitData, 1, fallbackPos, 34, 1);
        }
    }

    if (targetId > -1) {
        copy_byte_board_pos((M2C_UNK *)approachPos, (void *)hintedPos);
        sim_approach_target_entity(unit, targetId, (void *)approachPos);
        acted = 1;
    } else {
        unitData[32] = 1;
    }

done:
    return acted;
}
#pragma opt_common_subs reset
