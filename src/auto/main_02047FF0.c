/* 39 functions from 0x02047FF0 to 0x02048F3C (main), found by ds-decomp. */
#include "common.h"

void *get_slot_element_list(s32, s32);
void *slot_element_get_board_pos(s32);
void *effect_find_by_id(s32);
void board_pos_to_fx(void *, void *);

#pragma thumb on
#pragma thumb on
/* Mark a scripting-macros timer finished: set its finished flag, pass the remaining
 * countdown ticks on via timer_add_time (which forwards the delta to the next node now
 * that the flag is set), then clear the countdown and state fields.
 * NOTE (same execution): timer_tick_repeat also raises SMT_FINISHED_FLAG and zeroes
 * SMT_COUNTDOWN_TICKS when the repeat limit is hit, but it neither forwards the remaining
 * time nor clears SMT_STATE; no byte-identical whole-function twin is known. */
void timer_mark_finished(void *timer) {
    void timer_add_time(void *, s64);
    if (M2C_FIELD(timer, u8 *, SMT_FINISHED_FLAG) == 0) {
        M2C_FIELD(timer, u8 *, SMT_FINISHED_FLAG) = 1U;
        timer_add_time(timer, (u32)M2C_FIELD(timer, s32 *, SMT_COUNTDOWN_TICKS));
        M2C_FIELD(timer, s32 *, SMT_COUNTDOWN_TICKS) = 0;
        M2C_FIELD(timer, s32 *, SMT_STATE) = 0;
    }
}

/* Deduct `deltaMs` (milliseconds) from a scripting-macros timer's remaining time and return
 * the amount actually consumed (clamped to what was left), recomputing the frame countdown.
 * NOTE (same execution): no byte-identical twin; timer_add_time shares the ms_to_frames of
 * SMT_TIME_LO countdown recompute but adds the delta and forwards along the d_list instead. */
u64 timer_apply_delta(void *timer, u64 deltaMs) {
    s32 ms_to_frames(s32);
    u64 delta = 0;
    u64 consumed;
    s32 countdown;

    if (deltaMs != 0) {
        delta = deltaMs;
    }

    consumed = *(u64 *)((u8 *)timer + SMT_TIME_LO);
    if (consumed < delta) {
        *(u64 *)((u8 *)timer + SMT_TIME_LO) = 0;
        countdown = 0;
    } else {
        *(u64 *)((u8 *)timer + SMT_TIME_LO) -= delta;
        consumed = delta;
        countdown = ms_to_frames(*(s32 *)((u8 *)timer + SMT_TIME_LO));
    }

    *(s32 *)((u8 *)timer + SMT_COUNTDOWN_TICKS) = countdown;
    return consumed;
}

/* Add deltaMs (milliseconds) to a scripting-macros timer's remaining time: while the
 * timer is active, refresh the clock, default a zero delta to the time elapsed since
 * its last update, add it to the remaining time and recompute the frame countdown.
 * A finished timer without the clock of its own forwards the delta to its next list node.
 * NOTE (same execution): no byte-identical twin; timer_apply_delta recomputes the same
 * countdown from SMT_TIME_LO after subtracting an elapsed delta. */
void timer_add_time(void *timer, s64 deltaMs) {
    s64 get_time_ms(void);
    s32 ms_to_frames(s32);
    s64 now;

    if (M2C_FIELD(timer, u8 *, SMT_FINISHED_FLAG) == 0) {
        now = get_time_ms();
        if (deltaMs == 0) {
            deltaMs = now - *(s64 *)((u8 *)timer + SMT_LAST_UPDATE);
        }
        *(s64 *)((u8 *)timer + SMT_TIME_LO) += deltaMs;
        M2C_FIELD(timer, s32 *, SMT_COUNTDOWN_TICKS) = ms_to_frames(*(s32 *)((u8 *)timer + SMT_TIME_LO));
        *(s64 *)((u8 *)timer + SMT_LAST_UPDATE) = now;
    } else if (M2C_FIELD(timer, void **, D_LIST_NODE_NEXT) != NULL) {
        timer_add_time(M2C_FIELD(timer, void **, D_LIST_NODE_NEXT), deltaMs);
    }
}

u8 timer_increment_repeat_count(void *timer) {
    s32 repeatLimit;

    /* Bump a scripting-macros timer's repeat count after its message fires and,
     * once a positive repeat limit is reached, mark it finished and clear its
     * frame countdown; returns the resulting finished flag.
     * NOTE (same execution): no byte-identical twin is known; timer_add_time and
     * timer_apply_delta recompute the same countdown from the remaining time,
     * while this helper only advances the repeat count and consumes the limit. */
    M2C_FIELD(timer, s32 *, SMT_OBJ_REPEAT_COUNT) = (s32)(M2C_FIELD(timer, s32 *, SMT_OBJ_REPEAT_COUNT) + 1);
    repeatLimit = M2C_FIELD(timer, s32 *, SMT_OBJ_REPEAT_LIMIT);
    if ((repeatLimit > 0) && ((s32)M2C_FIELD(timer, s32 *, SMT_OBJ_REPEAT_COUNT) >= repeatLimit)) {
        M2C_FIELD(timer, u8 *, SMT_OBJ_FINISHED) = 1U;
        M2C_FIELD(timer, s32 *, SMT_COUNTDOWN_TICKS) = 0;
    }
    return M2C_FIELD(timer, u8 *, SMT_OBJ_FINISHED);
}

void scripting_macros_set_squad_team_color(u32 squadIndex, s32 teamRefIndex) {
    void *get_scripting_squad(u8);
    void array_item_ref_init(void *, s32);
    void collect_player_item_refs(void *);
    void array_team_ref_slot_00(void *);
    void dir_effect_board_pos(void *, s32, void *);
    extern s32 g_current_floor;

    u32 sp[9];
    void *squad;
    u8 teamColor;

    /* Copy the team colour of the player's team ref at teamRefIndex onto the
     * scripting squad and its AI state, then re-derive the squad's position
     * node's board tile from the direction effect. NOTE (same execution): no
     * byte-identical twin exists; mission_base_setup_ai_group runs the same
     * colour-copy and dir_effect_board_pos tail from the query state instead. */
    squad = get_scripting_squad((u8)squadIndex);
    if (squad == NULL) {
        return;
    }

    array_item_ref_init(&sp[3], 1);
    collect_player_item_refs(&sp[3]);

    teamColor = *(u8 *)(sp[4] + teamRefIndex);
    ((u8 *)sp)[2] = teamColor;
    *(u8 *)((u8 *)squad + MISSION_GROUP_COLOR) = teamColor;
    teamColor = ((u8 *)sp)[2];
    ((u8 *)sp)[0] = teamColor;
    *(u8 *)(*(u8 **)((u8 *)squad + MISSION_GROUP_STATE) + AI_STATE_COLOR) = teamColor;
    ((u8 *)sp)[1] = teamColor;

    squad = *(void **)((u8 *)squad + MISSION_GROUP_NODE);
    *(u8 *)((u8 *)squad + MISSION_NODE_COLOR) = teamColor;
    dir_effect_board_pos(&sp[1], g_current_floor, (u8 *)squad + MISSION_NODE_COLOR);
    *(u8 *)((u8 *)squad + MISSION_NODE_POS_X) = ((u8 *)sp)[8];
    *(u8 *)((u8 *)squad + MISSION_NODE_POS_Y) = ((u8 *)sp)[9];

    array_team_ref_slot_00(&sp[3]);
}

#pragma thumb on
#pragma thumb on
/* Mark a 10-tile area around every slot element of `slot` on the current floor
 * for the scripting squad's AI, using the primary script-macro marker type.
 * NOTE (same execution): byte-identical to scripting_macros_set_ai_area_target_for_slot_alt
 * except for the marker type (SCRIPT_AI_AREA_TARGET_TYPE vs
 * SCRIPT_AI_AREA_TARGET_TYPE_ALT); the slot list / board-pos loop is also shared
 * with the field-view marker spawners. */
void scripting_macros_set_ai_area_target_for_slot(u32 squadIndex, s32 slot) {
    void *get_scripting_squad(u8);
    void *get_slot_element_list(s32, s32);
    void *slot_element_get_board_pos(s32);
    void copy_byte_board_pos(void *, void *);
    void ai_add_area_target(void *, void *, s32, s32, s32);
    extern s32 g_current_floor;

    u32 boardPos[4];
    void *squad;
    void *slotElements;
    s32 i;

    squad = get_scripting_squad((u8)squadIndex);
    if (squad == NULL) {
        return;
    }

    slotElements = get_slot_element_list(g_current_floor, slot);
    for (i = 0; i < *(s32 *)((u8 *)slotElements + SLOT_ELEMENT_COUNT); i++) {
        copy_byte_board_pos(&boardPos[2], slot_element_get_board_pos(*(s32 *)(*(s32 *)((u8 *)slotElements + SLOT_ELEMENT_ARRAY) + i * 4)));
        copy_byte_board_pos(boardPos, &boardPos[2]);
        ai_add_area_target(squad, boardPos, SCRIPT_AI_AREA_TARGET_TYPE, SCRIPT_AI_AREA_TARGET_RADIUS, SCRIPT_AI_AREA_TARGET_PERSIST);
    }
}

#pragma thumb on
#pragma thumb on
void scripting_macros_set_ai_area_target_for_slot_alt(u32 squadIndex, s32 slot) {
    void *get_scripting_squad(u8);
    void *get_slot_element_list(s32, s32);
    void *slot_element_get_board_pos(s32);
    void copy_byte_board_pos(void *, void *);
    void ai_add_area_target(void *, void *, s32, s32, s32);
    extern s32 g_current_floor;

    u32 boardPos[4];
    void *squad;
    void *slotElements;
    s32 elementIndex;

    /* Resolve the scripting squad, then add a persistent radius-10 AI area target
     * at the board position of every element of `slot` on the current floor.
     * NOTE (same execution): byte-identical in shape to
     * scripting_macros_set_ai_area_target_for_slot except for the marker type:
     * this alt macro passes SCRIPT_AI_AREA_TARGET_TYPE_ALT (1) instead of 0. */
    squad = get_scripting_squad((u8)squadIndex);
    if (squad == NULL) {
        return;
    }

    slotElements = get_slot_element_list(g_current_floor, slot);
    for (elementIndex = 0; elementIndex < *(s32 *)((u8 *)slotElements + SLOT_ELEMENT_COUNT); elementIndex++) {
        copy_byte_board_pos(&boardPos[2], slot_element_get_board_pos(*(s32 *)(*(s32 *)((u8 *)slotElements + SLOT_ELEMENT_ARRAY) + elementIndex * 4)));
        copy_byte_board_pos(boardPos, &boardPos[2]);
        ai_add_area_target(squad, boardPos, SCRIPT_AI_AREA_TARGET_TYPE_ALT, SCRIPT_AI_AREA_TARGET_RADIUS, SCRIPT_AI_AREA_TARGET_PERSIST);
    }
}
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
void scripting_macros_set_squad_group_order_flags(u32 squadIndex, s8 flagValue) {
    void *get_scripting_squad(u8);
    void *squad;
    s8 *flag;

    /* Scripting macro: stamp flagValue onto the squad group's MISSION_GROUP_FLAG0
     * and its target/order node's MISSION_ORDER_FLAG21.
     * NOTE (same execution): the same flag pair is written by
     * scripting_macros_set_squad_ai_setup_flags when flagValue is nonzero and by
     * mission_base_setup_ai_group with 1; no byte-identical whole-function twin exists. */
    squad = get_scripting_squad((u8)squadIndex);
    if (squad != NULL) {
        flag = (s8 *)squad + MISSION_GROUP_FLAG0;
        *flag = flagValue;
        M2C_FIELD(M2C_FIELD(squad, void **, MISSION_GROUP_ORDERS), s8 *, MISSION_ORDER_FLAG21) = flagValue;
    }
}

void scripting_macros_set_squad_ai_state_flag61(u32 squadIndex, s8 flagValue) {
    void *get_scripting_squad(u8);
    void *squad;

    /* Scripting macro: stamp flagValue onto the flag61 byte of the scripting squad's AI state.
     * NOTE (same execution): multiplayer_mission_base_slot_06 writes this same AI_STATE_FLAG61
     * byte with 1 among its mission-base setup flags, and the squad_ai_setup_flags macros write
     * the sibling AI_STATE_FLAG58/62 bytes on the same state; no whole-function byte twin. */
    squad = get_scripting_squad((u8)squadIndex);
    if (squad != NULL) {
        M2C_FIELD(M2C_FIELD(squad, void **, MISSION_GROUP_STATE), s8 *, AI_STATE_FLAG61) = flagValue;
    }
}

void scripting_macros_set_ai_unit_request(u32 squadIndex, s32 category, s32 requestCount, s32 candidateIndex) {
    void *get_scripting_squad(u8);
    void gfx_list_init(void *, void *, s32, s32);
    s32 user_army_squad_resolve_team_ref(void *);
    s32 get_other_team_state(s32);
    void team_collect_units_of_category(s32, s32, void *);
    void user_army_squad_set_ai_unit_request(void *, void *, s32);
    void ptr_array_slot_00(void *);
    extern M2C_UNK data_021485d4;
    u8 candidates[36];
    void *squad, *unit;
    s32 otherTeam;

    /* Open the squad's AI gates, gather units of one category from the opposing
     * team into a temporary candidate list, pick the candidateIndex-th one and ask
     * the squad's AI for requestCount copies of it.
     * NOTE (same execution): the SQUAD_ACTION_GATE / AI_CTRL_ENABLE_MARKERS re-enable
     * pair also appears in scripting_macros_set_squad_group_order_flags and scripting_macros_set_squad_ai_setup_flags, and the
     * gfx_list_init / team_collect_units_of_category / ptr_array_slot_00 collection
     * tail matches func_020a5e2c; no byte-identical twin of the whole macro. */
    squad = get_scripting_squad((u8)squadIndex);
    if (squad == NULL)
        return;
    M2C_FIELD(squad, u8 *, SQUAD_ACTION_GATE) = 1;
    M2C_FIELD(*(void **)((u8 *)squad + SQUAD_AI_CONTROLLER), u8 *, AI_CTRL_ENABLE_MARKERS) = 1;
    unit = NULL;
    gfx_list_init(candidates, &data_021485d4, SCRIPT_AI_REQUEST_CANDIDATE_CAPACITY, 1);
    otherTeam = get_other_team_state(user_army_squad_resolve_team_ref(squad));
    team_collect_units_of_category(otherTeam, category, candidates);
    if ((u32)M2C_FIELD(candidates, s32 *, GROW_ARRAY_COUNT) >= (u32)candidateIndex)
        unit = *(void **)(M2C_FIELD(candidates, s32 *, GROW_ARRAY_ITEMS) + candidateIndex * 4);
    if (unit != NULL) {
        user_army_squad_set_ai_unit_request(squad, unit, requestCount);
        if (requestCount != 0) {
            M2C_FIELD(squad, u8 *, SQUAD_ACTION_GATE) = 1;
            M2C_FIELD(*(void **)((u8 *)squad + SQUAD_AI_CONTROLLER), u8 *, AI_CTRL_ENABLE_MARKERS) = 1;
        }
    }
    ptr_array_slot_00(candidates);
}

void scripting_macros_set_ai_request_count(u32 squadIndex, u8 count) {
    void *get_scripting_squad(u8);
    void *ai_group_get_state(void *);
    void *squad;
    u8 *groupState;
    u8 nextCount;
    u8 savedPeak;

    /* For the scripting squad, raise the AI group's request-count high-water mark
     * when `count` exceeds it (clamping the live count and mirroring the peak into
     * the shared AI state), then always store the requested count.
     * NOTE (same execution): this body is identical to the category-1 branch of
     * user_army_squad_set_ai_unit_request (main_0208A9C4.c); scripting_macros_set_ai_request_count_direct sets the
     * pair directly without the high-water raise. */
    squad = get_scripting_squad((u8)squadIndex);
    if (squad != NULL) {
        groupState = M2C_FIELD(squad, void **, MISSION_GROUP_STATE);
        if (M2C_FIELD(groupState, u8 *, AI_GROUP_REQUEST_PEAK) < count) {
            nextCount = (u8)(count + 1);
            M2C_FIELD(groupState, u8 *, AI_GROUP_REQUEST_PEAK) = nextCount;
            if (M2C_FIELD(groupState, u8 *, AI_GROUP_REQUEST_COUNT) > nextCount) {
                M2C_FIELD(groupState, u8 *, AI_GROUP_REQUEST_COUNT) = nextCount;
            }
            savedPeak = M2C_FIELD(groupState, u8 *, AI_GROUP_REQUEST_PEAK);
            M2C_FIELD(ai_group_get_state(groupState), u8 *, AI_STATE_PARAM) = savedPeak;
        }
        M2C_FIELD(groupState, u8 *, AI_GROUP_REQUEST_COUNT) = count;
    }
}

void scripting_macros_set_ai_request_count_direct(u32 squadIndex, u8 count) {
    void *get_scripting_squad(u8);
    void *ai_group_get_state(void *);
    void *squad;
    u8 *groupState;
    u8 savedParam;

    /* For the scripting squad, set the AI group's request-count high-water mark directly to
     * `count`, clamp the live request count to it and mirror the mark into the shared AI
     * state. NOTE (same execution): the first aiState[AI_UNIT_PARAM]/clamp/mirror block of
     * mission_base_setup_ai_group is the same sequence with a fixed count of 7;
     * scripting_macros_set_ai_request_count and the category-1 branch of
     * user_army_squad_set_ai_unit_request add a high-water raise before it. */
    squad = get_scripting_squad((u8)squadIndex);
    if (squad != NULL) {
        groupState = M2C_FIELD(squad, void **, MISSION_GROUP_STATE);
        M2C_FIELD(groupState, u8 *, AI_UNIT_PARAM) = count;
        if (M2C_FIELD(groupState, u8 *, AI_UNIT_KIND) > count) {
            M2C_FIELD(groupState, u8 *, AI_UNIT_KIND) = count;
        }
        savedParam = M2C_FIELD(groupState, u8 *, AI_UNIT_PARAM);
        M2C_FIELD(ai_group_get_state(groupState), u8 *, AI_STATE_PARAM) = savedParam;
    }
}

void scripting_macros_set_squad_ai_setup_flags_alt(u32 squadIndex, s8 flagValue) {
    void *get_scripting_squad(u8);
    void *squad;
    s8 *flag;

    /* Scripting macro: stamp flagValue onto the squad group's MISSION_GROUP_FLAG1, the
     * target/order node's MISSION_ORDER_FLAG20 and the AI state's AI_STATE_FLAG62.
     * NOTE (same execution): mission_base_setup_ai_group writes these same three bytes
     * with 1; the sibling scripting macro writes a different flag triple. */
    squad = get_scripting_squad((u8)squadIndex);
    if (squad != NULL) {
        flag = (s8 *)squad + MISSION_GROUP_FLAG1;
        *flag = flagValue;
        M2C_FIELD(M2C_FIELD(squad, void **, MISSION_GROUP_ORDERS), s8 *, MISSION_ORDER_FLAG20) = flagValue;
        flag = (s8 *)M2C_FIELD(squad, void **, MISSION_GROUP_STATE) + AI_STATE_FLAG62;
        *flag = flagValue;
    }
}

void scripting_macros_set_squad_ai_setup_flags(u32 squadIndex, s8 flagValue) {
    void *get_scripting_squad(u8);
    void *squad = get_scripting_squad((u8)squadIndex);
    s8 *flag;

    /* Scripting macro: stamp flagValue onto the squad's AI-state setup flag 58 and, when
     * it is nonzero, onto the mission group's flag 0 and its order node's flag 21.
     * NOTE (same execution): the group-flag-0 / order-flag-21 pair is also written by
     * scripting_macros_set_squad_group_order_flags, and all three bytes are set to 1 by mission_base_setup_ai_group;
     * no byte-identical whole-function twin exists. */
    if (squad != NULL) {
        flag = (s8 *)M2C_FIELD(squad, void **, MISSION_GROUP_STATE) + AI_STATE_FLAG58;
        *flag = flagValue;
        if (flagValue != 0) {
            flag = (s8 *)squad + MISSION_GROUP_FLAG0;
            *flag = flagValue;
            flag = (s8 *)M2C_FIELD(squad, void **, MISSION_GROUP_ORDERS) + MISSION_ORDER_FLAG21;
            *flag = flagValue;
        }
    }
}

void mission_base_setup_ai_group(s32 team, u8 groupValue) {
    void *get_scripting_squad(u8);
    void *get_query_state(void);
    u8 *get_item_team_ref_color(s32);
    void dir_effect_board_pos(void *, s32, void *);
    void *ai_group_get_state(void *);
    void copy_byte_board_pos(void *, void *);
    void ai_add_area_target(void *, void *, s32, s32, s32);
    extern s32 g_current_floor;
    void *group;
    void *posNode;
    u8 stateParam;
    u8 *aiState;
    u8 teamColor;
    u8 scratch[28];

    /* Look up the team's mission-base AI group, copy the query team's colour into
     * the group and its position node, then raise the group's kind/priority to the
     * initial value (mirrored into the shared AI state) and add a 12-tile area
     * target centred on the node's board position.
     * NOTE (same execution): multiplayer_mission_base_slot_06 installs the same
     * colour, flags and state fields with different constants; no exact twin. */
    group = get_scripting_squad((u8)team);
    if (group == 0)
        return;
    scratch[2] = scratch[3] = *(u8 *)get_item_team_ref_color(*(s32 *)((u8 *)get_query_state() + 100));
    *(u8 *)((u8 *)group + MISSION_GROUP_COLOR) = scratch[2];
    teamColor = scratch[2];
    scratch[0] = teamColor;
    *((u8 *)*(void **)((u8 *)group + MISSION_GROUP_STATE) + 34) = teamColor;
    scratch[1] = teamColor;
    posNode = *(void **)((u8 *)group + MISSION_GROUP_NODE);
    *(u8 *)((u8 *)posNode + 100) = teamColor;
    dir_effect_board_pos(scratch + 4, g_current_floor, (u8 *)posNode + 100);
    *(u8 *)((u8 *)posNode + 96) = scratch[8];
    *(u8 *)((u8 *)posNode + 97) = scratch[9];
    *((u8 *)*(void **)((u8 *)group + MISSION_GROUP_STATE) + 59) = 1;
    *(u8 *)((u8 *)group + 50) = 1;
    *(u8 *)(*(u8 **)((u8 *)group + MISSION_GROUP_ORDERS) + 21) = 1;
    *(u8 *)((u8 *)group + 51) = 1;
    *(u8 *)(*(u8 **)((u8 *)group + MISSION_GROUP_ORDERS) + 20) = 1;
    *((u8 *)*(void **)((u8 *)group + MISSION_GROUP_STATE) + 62) = 1;
    *((u8 *)*(void **)((u8 *)group + MISSION_GROUP_STATE) + 58) = 1;
    aiState = (u8 *)*(void **)((u8 *)group + MISSION_GROUP_STATE);
    aiState[AI_UNIT_PARAM] = 7;
    if (aiState[AI_UNIT_KIND] > 7) {
        aiState[AI_UNIT_KIND] = 7;
    }
    stateParam = aiState[AI_UNIT_PARAM];
    *(u8 *)((u8 *)ai_group_get_state(aiState) + AI_STATE_PARAM) = stateParam;
    aiState = (u8 *)*(void **)((u8 *)group + MISSION_GROUP_STATE);
    if (aiState[AI_UNIT_PARAM] < 2) {
        aiState[AI_UNIT_PARAM] = 3;
        if (aiState[AI_UNIT_KIND] > 3) {
            aiState[AI_UNIT_KIND] = 3;
        }
        stateParam = aiState[AI_UNIT_PARAM];
        *(u8 *)((u8 *)ai_group_get_state(aiState) + AI_STATE_PARAM) = stateParam;
    }
    aiState[AI_UNIT_KIND] = 2;
    *(u8 *)(*(u8 **)((u8 *)group + MISSION_GROUP_ORDERS) + 23) = 1;
    *(u8 *)((u8 *)group + MISSION_GROUP_PARAM0) = groupValue;
    *(u8 *)((u8 *)group + MISSION_GROUP_PARAM1) = 80;
    *(s32 *)(*(u8 **)((u8 *)group + MISSION_GROUP_ORDERS) + 56) = *(u8 *)((u8 *)group + MISSION_GROUP_PARAM1);
    *(s32 *)((u8 *)*(void **)((u8 *)group + MISSION_GROUP_STATE) + MISSION_GROUP_ORDER) = 5;
    dir_effect_board_pos(scratch + 20, g_current_floor, scratch + 3);
    copy_byte_board_pos(scratch + 12, scratch + 20);
    ai_add_area_target(group, scratch + 12, 0, 12, 1);
}

/* Snapshot the player's team refs into a temporary vector, look up the user-army squad
 * manager registered under the squadIndex-th team-ref byte, release the vector and
 * return that manager (0 when no manager is registered for the ref).
 * NOTE (same execution): the array_item_ref_init / collect_player_item_refs /
 * array_team_ref_slot_00 query setup is shared with
 * count_selected_units_on_team_by_category, selection_watcher_add and the
 * script_set_team_state_flag_* macros; this one resolves the ref to a squad manager
 * rather than a team state, so no whole-function byte twin exists. */
void *get_scripting_squad(u8 squadIndex) {
    void array_item_ref_init(void *, s32);
    void collect_player_item_refs(void *);
    void *get_user_army_squad_manager_for_team_ref(s32);
    void array_team_ref_slot_00(void *);
    u8 teamRefQuery[24];
    void *squad;

    array_item_ref_init(teamRefQuery, 1);
    collect_player_item_refs(teamRefQuery);
    squad = get_user_army_squad_manager_for_team_ref(*(s32 *)(teamRefQuery + GROW_ARRAY_ITEMS) + squadIndex);
    array_team_ref_slot_00(teamRefQuery);
    return squad;
}

#pragma thumb on
#pragma thumb on
void *field_view_marker_effect_init(void *marker, u32 slot) {
    void *effect_alloc(s32, void *, s32);
    void vector2u8_init(void *);
    extern M2C_UNK g_scripting_macros_gfx_kind;
    extern M2C_UNK g_list_item_vtable;
    extern M2C_UNK g_user_fog_circle_vtable;
    void *visual;

    /* Record the slot on the marker wrapper, allocate its 20-byte visual child and
     * seed the child's list-item/user-fog-circle vtable pair, zero word and Vec2u8
     * footprint, then attach the child to the wrapper. NOTE (same execution):
     * sim_ent_render_state_construct seeds the same base-vtable / user-fog-circle-vtable
     * / Vec2u8 sequence; no byte-identical twin of this whole function is known. */
    *(u8 *)((u8 *)marker + FIELD_MARKER_WRAPPER_SLOT) = slot;
    visual = effect_alloc(FIELD_MARKER_VISUAL_SIZE, &g_scripting_macros_gfx_kind, FIELD_MARKER_VISUAL_KIND);
    if (visual != NULL) {
        *(void **)((u8 *)visual + FIELD_MARKER_VISUAL_VTABLE) = &g_list_item_vtable;
        *(s32 *)((u8 *)visual + FIELD_MARKER_VISUAL_UNUSED) = 0;
        *(void **)((u8 *)visual + FIELD_MARKER_VISUAL_VTABLE) = &g_user_fog_circle_vtable;
        vector2u8_init((u8 *)visual + FIELD_MARKER_VISUAL_FOOTPRINT);
    }
    *(void **)((u8 *)marker + FIELD_MARKER_WRAPPER_VISUAL) = visual;
    return marker;
}
/* Destroy the visual child effect of a field-view marker wrapper: if the visual
 * at FIELD_MARKER_WRAPPER_VISUAL exists, call its vtable destructor at index 1
 * (vtable[1]) on the visual, then return the marker unchanged.
 * NOTE (same execution): no byte-identical twin; menu_item_refresh dispatches
 * vtable[7] behind an arg1 gate and user_legal_slot_07 uses a different index. */
void ***field_view_marker_destroy_visual(void ***marker) {
    void **visual = *marker;
    if (visual != NULL) {
        void (**vtable)(void *) = (void (**)(void *))M2C_FIELD(visual, void **, FIELD_MARKER_VISUAL_VTABLE);
        vtable[1](visual);
    }
    return marker;
}

/* Vtable slot 01 of the user fog-circle effect: the deleting destructor. The
 * incoming object pointer is still in r0 when effect_free is called, so the
 * fog-circle effect is released; the pointer is then returned unchanged so the
 * destructor chain can continue. user_fog_circle_destructor_noop is the non-deleting
 * do-nothing companion.
 * NOTE (same execution): every effect slot_01 deleting destructor has this
 * "free the object, return the argument" body, e.g.
 * multiplayer_mission_base_slot_01 and campaign_mission_base_slot_01. */
s32 user_fog_circle_slot_01(s32 fogCircle) {
    M2C_UNK effect_free();
    effect_free();
    return fogCircle;
}

void scripting_macros_menu_init(void) {
    s32 GetTextBuffer(void);
    s32 create_menu_entry(s32, s32, void *, s32, void *, s32);
    void scripting_macros_menu_event_handler(void *, void *);
    extern M2C_UNK g_script_macros_state;
    extern M2C_UNK g_scripting_macros_gfx_kind;

    /* Lazily register the three scripting-macros menu entries (unit selection,
     * macro-step filter and clear-all), caching each handle in the state.
     * NOTE (same execution): the lazy menu-creation shape is shared with
     * sprite_category_menu_init and selection_watcher_ensure_menus; the entries differ. */
    if (M2C_FIELD(&g_script_macros_state, s32 *, SCRIPT_MENU_SELECT_HANDLE) == 0) {
        M2C_FIELD(&g_script_macros_state, s32 *, SCRIPT_MENU_SELECT_HANDLE) = create_menu_entry(GetTextBuffer(), 34, scripting_macros_menu_event_handler, 0, &g_scripting_macros_gfx_kind, 86);
    }
    if (M2C_FIELD(&g_script_macros_state, s32 *, SCRIPT_MENU_FILTER_HANDLE) == 0) {
        M2C_FIELD(&g_script_macros_state, s32 *, SCRIPT_MENU_FILTER_HANDLE) = create_menu_entry(GetTextBuffer(), 36, scripting_macros_menu_event_handler, 0, &g_scripting_macros_gfx_kind, 97);
    }
    if (M2C_FIELD(&g_script_macros_state, s32 *, SCRIPT_CLEAR_MENU_HANDLE) == 0) {
        M2C_FIELD(&g_script_macros_state, s32 *, SCRIPT_CLEAR_MENU_HANDLE) = create_menu_entry(GetTextBuffer(), 15, scripting_macros_menu_event_handler, 0, &g_scripting_macros_gfx_kind, 108);
    }
}

/*
 * Releases the unit-selection menu handle and its ref when the handle is live and no
 * sprite-category select-notify is pending. When keepFilterAndNotify is 0 it also drops
 * any still-live selection handle and releases the macro-filter and notify menu handles.
 * NOTE (same execution): the mark-release-then-zero pattern is shared with
 * scripting_macros_release_filter_handle and scripting_macros_release_notify_handle;
 * only the select-notify gate and the full-release branch differ here.
 */
void scripting_macros_release_menu_handles(s32 keepFilterAndNotify) {
    M2C_UNK ref_handle_mark_release(void *);
    void scripting_macros_release_filter_handle(void);
    void scripting_macros_release_notify_handle(void);
    extern M2C_UNK g_script_macros_state;
    extern M2C_UNK g_script_selection_menu_ref;

    if (M2C_FIELD(&g_script_macros_state, s32 *, SCRIPT_MENU_SELECT_HANDLE) != 0 && M2C_FIELD(&g_script_macros_state, u8 *, SCRIPT_SELECT_NOTIFY) == 0) {
        ref_handle_mark_release(&g_script_selection_menu_ref);
        M2C_FIELD(&g_script_macros_state, s32 *, SCRIPT_MENU_SELECT_HANDLE) = 0;
    }

    if (keepFilterAndNotify == 0) {
        if (M2C_FIELD(&g_script_macros_state, s32 *, SCRIPT_MENU_SELECT_HANDLE) != 0) {
            ref_handle_mark_release(&g_script_selection_menu_ref);
            M2C_FIELD(&g_script_macros_state, s32 *, SCRIPT_MENU_SELECT_HANDLE) = 0;
        }
        scripting_macros_release_filter_handle();
        scripting_macros_release_notify_handle();
    }
}

void scripting_macros_release_filter_handle(void) {
    M2C_UNK ref_handle_mark_release(void *);
    extern M2C_UNK g_script_macros_state;
    extern M2C_UNK g_script_filter_menu_ref;

    /* Release the macro-step filter menu entry's ref handle when its cached handle is
     * live, then clear the cached handle in the scripting-macros state.
     * NOTE (same execution): the mark-release-then-zero pattern is shared with
     * scripting_macros_release_notify_handle (notify handle at +16) and selection_watcher_release_menu38_handle /
     * selection_watcher_release_kind61_listener (watcher-state handles); only the state, ref object and handle offset
     * differ, so no byte-identical whole-function twin is known. */
    if (M2C_FIELD(&g_script_macros_state, s32 *, SCRIPT_MENU_FILTER_HANDLE) != 0) {
        ref_handle_mark_release(&g_script_filter_menu_ref);
        M2C_FIELD(&g_script_macros_state, s32 *, SCRIPT_MENU_FILTER_HANDLE) = 0;
    }
}

void scripting_macros_release_notify_handle(void) {
    M2C_UNK ref_handle_mark_release(void *);
    extern M2C_UNK g_script_macros_state;
    extern M2C_UNK g_script_notify_menu_ref;

    /* Release the scripting-macros kind-0 notify menu handle if it is still held, then
     * clear the cached handle. NOTE (same execution): the release-if-set / zero skeleton
     * is identical to scripting_macros_release_notify_source (which also clears
     * SCRIPT_NOTIFY_SOURCE_ID) and scripting_macros_release_filter_handle; only the
     * state field and ref object differ, so no whole-function byte twin exists. */
    if (M2C_FIELD(&g_script_macros_state, s32 *, SCRIPT_NOTIFY_MENU_HANDLE) != 0) {
        ref_handle_mark_release(&g_script_notify_menu_ref);
        M2C_FIELD(&g_script_macros_state, s32 *, SCRIPT_NOTIFY_MENU_HANDLE) = 0;
    }
}

/* Dispatches scripting-macros menu events by their kind at MENU_EVT_KIND_OFFSET:
 * clear all owned effects, refresh unit-selection entries, filter macro-step
 * records, or forward a kind-0 scripted-sprite category notify. NOTE (same
 * execution): the switch-on-event-kind skeleton is shared with
 * world_view_top_screen_event_handler and the other menu handlers; only the
 * event kinds and callees differ here. */
void scripting_macros_menu_event_handler(void *unusedArg, void *event) {
    void scripting_macros_clear_all(void *);
    void selection_refresh_entries_for_selected_units(void);
    void scripting_macros_filter_menu_event_handler(void *);
    void scripting_macros_notify_event_handler(void *);
    s32 kind;

    kind = *(s32 *)((u8 *)event + MENU_EVT_KIND_OFFSET);
    switch (kind) {
    case SCRIPT_MENU_EVT_CLEAR:
        scripting_macros_clear_all(event);
        break;
    case SCRIPT_MENU_EVT_SELECT:
        selection_refresh_entries_for_selected_units();
        break;
    case SCRIPT_MENU_EVT_FILTER:
        scripting_macros_filter_menu_event_handler(event);
        break;
    case SCRIPT_MENU_EVT_NOTIFY:
        scripting_macros_notify_event_handler(event);
        break;
    }
}

#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
void scripting_macros_clear_all(void *menuRecord) {
    void scripting_macros_release_menu_handles(s32);
    void scripting_macros_release_notify_source(void);
    s32 pair_vec_is_empty(void *);
    void *array_s32_erase_at(void *, s32);
    void field_view_unregister_render_node(void *, void *);
    M2C_UNK effect_free();
    void array_entity_ref_slot_00(void *);
    void effect_task_release(void);
    M2C_UNK ref_handle_mark_release(void *);
    extern s32 g_field_view;
    extern M2C_UNK g_field_view_marker_effects;
    extern M2C_UNK g_script_macro_step_records;
    extern M2C_UNK g_unit_selection_entries;
    extern M2C_UNK g_script_macros_state;
    extern M2C_UNK data_02154230;
    void *workPtr;
    void *markerEffect;

    /* Tear down every effect the scripting-macros menu owns: drain the field-view
     * marker, macro-step and unit-selection effect arrays, then release the pan
     * effect task and the clearable menu handle. NOTE (same execution): the
     * selection-entry erase/ref-slot/free tail is the same one selection_entry_prune
     * uses, and the empty-array drain shape is shared with scripting_macros_clear_step_records; no
     * byte-identical twin of this whole clear-all is known. */
    if (M2C_FIELD(menuRecord, s32 *, SCRIPT_MENU_CLEAR_GATE) != 0) {
        return;
    }
    workPtr = g_field_view;
    scripting_macros_release_menu_handles(0);
    scripting_macros_release_notify_source();
    while (pair_vec_is_empty(&g_field_view_marker_effects) == 0) {
        markerEffect = array_s32_erase_at(&g_field_view_marker_effects, 0);
        if (workPtr != NULL) {
            field_view_unregister_render_node(workPtr, *(void **)((u8 *)markerEffect + 0));
        }
        if (markerEffect != NULL) {
            field_view_marker_destroy_visual(markerEffect);
            effect_free(markerEffect);
        }
    }
    while (pair_vec_is_empty(&g_script_macro_step_records) == 0) {
        effect_free(array_s32_erase_at(&g_script_macro_step_records, 0));
    }
    while (pair_vec_is_empty(&g_unit_selection_entries) == 0) {
        workPtr = array_s32_erase_at(&g_unit_selection_entries, 0);
        if (workPtr != NULL) {
            array_entity_ref_slot_00((u8 *)workPtr + 8);
            effect_free(workPtr);
        }
    }
    if (M2C_FIELD(&g_script_macros_state, s32 *, SCRIPT_TASK_HANDLE) != 0) {
        effect_task_release();
        M2C_FIELD(&g_script_macros_state, s32 *, SCRIPT_TASK_HANDLE) = 0;
    }
    if (M2C_FIELD(&g_script_macros_state, s32 *, SCRIPT_CLEAR_MENU_HANDLE) != 0) {
        ref_handle_mark_release(&data_02154230);
        M2C_FIELD(&g_script_macros_state, s32 *, SCRIPT_CLEAR_MENU_HANDLE) = 0;
    }
}
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
void selection_refresh_entries_for_selected_units() {
    void pair_vec_init(void *, s32);
    void pair_vec_copy(void *, void *);
    void script_sprite_notify_category_changed_thunk(void);
    void *get_entity_at_queried_pos(s32);
    s32 count_selected_units_in_category(void *, s32);
    void selection_entry_prune(u8, s32, s32);
    void array_entity_ref_slot_00(void *);
    extern M2C_UNK selected_positions;
    extern M2C_UNK g_script_macros_state;

    u8 selectedTiles[24];
    s32 count;
    s32 loop_i;
    s32 offset;
    void *unit;

    /* Unit-selection menu action: for each selected board tile, count the selected
     * units sharing that unit's category and prune the matching selection entries.
     * NOTE (same execution): the pair_vec copy and selected-tile scan are shared with
     * count_selected_units_on_team_by_category and count_nearby_units_on_tile_type;
     * the entity-ref walk also resembles action_query_pos_has_no_unit, which compares
     * position signatures instead of pruning entries. */
    pair_vec_init(selectedTiles, 1);
    pair_vec_copy(selectedTiles, &selected_positions);

    count = *(s32 *)(selectedTiles + PAIR_VEC_COUNT);
    if (M2C_FIELD(&g_script_macros_state, u8 *, SCRIPT_SELECT_NOTIFY) != 0) {
        script_sprite_notify_category_changed_thunk();
    }

    loop_i = 0;
    if (count > 0) {
        offset = loop_i;
        do {
            unit = get_entity_at_queried_pos(*(s32 *)(selectedTiles + PAIR_VEC_LIST) + offset);
            if (unit != NULL) {
                s32 matchCount = count_selected_units_in_category(selectedTiles, M2C_FIELD(UNIT_INFO_BLOCK(unit), u8 *, SIM_ENT_UNIT_CATEGORY));
                selection_entry_prune(M2C_FIELD(UNIT_INFO_BLOCK(unit), u8 *, SIM_ENT_UNIT_CATEGORY), matchCount, count);
            }
            offset += 2;
            loop_i++;
        } while (loop_i < count);
    }

    array_entity_ref_slot_00(selectedTiles);
}

/* Handles kind-0 scripting-macros menu events: when flags A/B/C on the event are
 * clear and its command word is 64, 128, 32 or 16, it notifies a scripted-sprite
 * category change, provided the scripting-macros state's source byte is nonzero.
 * NOTE (same execution): no byte-identical twin.  The flag/command test skeleton
 * matches objectives_item_event_handler, but its commands and action differ. */
void scripting_macros_notify_event_handler(void *event) {
    void script_sprite_notify_category_changed_thunk(void); /* calls script_sprite_notify_category_changed */
    extern M2C_UNK g_script_macros_state;
    s32 shouldNotify;
    s32 flagsClear;
    s32 flagsABClear;
    s32 flagAClear;
    u8 flagBRead;
    u8 flagBRead2;
    u8 flagBRead3;

    shouldNotify = 0;
    flagsClear = 0;
    flagsABClear = 0;
    if (M2C_FIELD(event, u8 *, SCRIPT_NOTIFY_EVT_FLAG_A) == 0) {
        flagAClear = 1;
    } else {
        flagAClear = 0;
    }
    if ((flagAClear != 0) && (M2C_FIELD(event, u8 *, SCRIPT_NOTIFY_EVT_FLAG_B) == 0)) {
        flagsABClear = 1;
    }
    if ((flagsABClear != 0) && ((M2C_FIELD(event, u8 *, SCRIPT_NOTIFY_EVT_FLAG_B) != 0) || (M2C_FIELD(event, u16 *, SCRIPT_NOTIFY_EVT_FLAG_C) == 0))) {
        flagsClear = 1;
    }
    if ((flagsClear != 0) && (M2C_FIELD(event, s32 *, SCRIPT_NOTIFY_EVT_CMD) == SCRIPT_NOTIFY_EVT_CMD_64)) {
        shouldNotify = 1;
    }
    if (((shouldNotify != 0) ||
         ((flagAClear != 0) && (flagBRead = M2C_FIELD(event, u8 *, SCRIPT_NOTIFY_EVT_FLAG_B), (flagBRead == 0)) && ((flagBRead != 0) || (M2C_FIELD(event, u16 *, SCRIPT_NOTIFY_EVT_FLAG_C) == 0)) &&
          (M2C_FIELD(event, s32 *, SCRIPT_NOTIFY_EVT_CMD) == SCRIPT_NOTIFY_EVT_CMD_128)) ||
         ((flagAClear != 0) && (flagBRead2 = M2C_FIELD(event, u8 *, SCRIPT_NOTIFY_EVT_FLAG_B), (flagBRead2 == 0)) &&
          ((flagBRead2 != 0) || (M2C_FIELD(event, u16 *, SCRIPT_NOTIFY_EVT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, SCRIPT_NOTIFY_EVT_CMD) == SCRIPT_NOTIFY_EVT_CMD_32)) ||
         ((flagAClear != 0) && (flagBRead3 = M2C_FIELD(event, u8 *, SCRIPT_NOTIFY_EVT_FLAG_B), (flagBRead3 == 0)) &&
          ((flagBRead3 != 0) || (M2C_FIELD(event, u16 *, SCRIPT_NOTIFY_EVT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, SCRIPT_NOTIFY_EVT_CMD) == SCRIPT_NOTIFY_EVT_CMD_16))) &&
        (*(u8 *)&g_script_macros_state != 0)) {
        script_sprite_notify_category_changed_thunk();
    }
}

/* Count the units on a queried-tile list whose category byte matches `category`: each
 * tile pair is resolved with get_entity_at_queried_pos and the unit's
 * SIM_ENT_UNIT_CATEGORY (+352 -> +8 -> +92) is compared with the requested value.
 * NOTE (same execution): shares the pair_vec / category-byte match loop with
 * count_query_units_in_category and func_0209cf68; this variant takes the tile list
 * directly and resolves every entity on it, not only selectable units. */
s32 count_selected_units_in_category(void *queryTiles, s32 category) {
    void *get_entity_at_queried_pos(s32);
    unsigned int wantedCategory;
    unsigned int tileOffset;
    s32 matches;
    register s32 index;
    void *entity;

    matches = 0;
    index = 0;
    wantedCategory = category;
    if (M2C_FIELD(queryTiles, s32 *, QUERY_LIST_COUNT) > 0) {
        tileOffset = 0;
        do {
            entity = get_entity_at_queried_pos(M2C_FIELD(queryTiles, s32 *, QUERY_LIST_POS_ARRAY) + tileOffset);
            if ((entity != NULL) && (wantedCategory == M2C_FIELD(UNIT_INFO_BLOCK(entity), u8 *, SIM_ENT_UNIT_CATEGORY))) {
                ++matches;
            }
            tileOffset += 2;
            index += 1;
        } while (index < (s32)M2C_FIELD(queryTiles, s32 *, QUERY_LIST_COUNT));
    }
    return matches;
}

void func_020489fc(s32 slot) {
    void vector2u8_init(void *pos);
    void fx_vec_init(void *vec);
    void *get_slot_element_list(s32 floor, s32 slot);
    void *slot_element_get_board_pos(s32 element);
    void board_pos_to_fx(void *fx, void *pos);
    void fx_copy(void *dst, void *src);
    void make_board_pos(void *pos, s32 x, s32 y);
    void func_020daae4(void *activeObj, s16 x, s16 y);
    extern s32 g_current_floor;
    extern M2C_UNK g_ui_state;

    u32 sp[12];
    void *slotElements;
    void *element;
    s32 boardX;
    s32 boardY;

    /* Place the field-marker effect on g_ui_state's active object at the first board
     * position of `slot`: read the element's byte tile, convert it through fixed point
     * back to board coords, then shift by (-128, -96) to centre it.  NOTE (same
     * execution): no byte-identical twin is known — field_set_origin_to_slot walks the same
     * first-element/board-pos conversion skeleton but ends with
     * field_set_origin(gp_field_state, &pos), so it is not execution-equivalent. */
    vector2u8_init(&sp[4]);
    fx_vec_init(&sp[9]);

    slotElements = get_slot_element_list(g_current_floor, slot);
    while (*(s32 *)((u8 *)slotElements + SLOT_ELEMENT_COUNT) > 0) {
        element = slot_element_get_board_pos(*(s32 *)(*(s32 *)((u8 *)slotElements + SLOT_ELEMENT_ARRAY)));
        ((u8 *)sp)[20] = *(u8 *)((u8 *)element + BOARD_POS_TILE_X);
        ((u8 *)sp)[21] = *(u8 *)((u8 *)element + BOARD_POS_TILE_Y);
        board_pos_to_fx(&sp[6], &sp[4]);
        sp[0] = sp[7];
        fx_copy(&sp[10], &sp[0]);
        sp[1] = sp[8];
        fx_copy(&sp[11], &sp[1]);
        boardX = (s32)(sp[10] << 4) >> 16;
        boardY = (s32)(sp[11] << 4) >> 16;
        make_board_pos(&sp[2], boardX, boardY);
        ((s16 *)sp)[6] = ((s16 *)sp)[6] - 128;
        ((s16 *)sp)[7] = ((s16 *)sp)[7] - 96;
        func_020daae4(*(void **)((u8 *)&g_ui_state + UI_STATE_ACTIVE_OBJ), ((s16 *)sp)[6], ((s16 *)sp)[7]);
        return;
    }
}

#pragma thumb on
#pragma thumb on
void field_view_marker_effects_create_for_slot(u32 slot, u8 color) {
    void *get_slot_element_list(s32, s32);
    void *slot_element_get_board_pos(s32);
    void copy_byte_board_pos(void *, void *);
    void *effect_alloc(s32, void *, s32);
    void array_s32_push(void *, void *);
    void field_view_register_render_node(s32, void *);
    extern s32 g_current_floor;
    extern s32 g_field_view;
    extern M2C_UNK g_scripting_macros_gfx_kind;
    extern M2C_UNK g_field_view_marker_effects;

    s32 i;
    s32 saved_field_view;
    u8 pos[8];
    void *slot_elements;
    void *marker;
    s32 offset;
    void *visual;
    s32 tile_changed;

    /* Create one field-view marker effect for every element of a slot on the
     * current floor: build its visual child, cache the element's board tile and
     * colour, flag a moved marker, queue it in g_field_view_marker_effects and
     * hand the visual to the field view, then (re)create the scripting-macros
     * menu entries. NOTE (same execution): no byte-identical twin is known;
     * field_view_marker_effects_remove_for_slot walks the same slot-element list but removes the markers
     * instead of creating them. */
    slot_elements = get_slot_element_list(g_current_floor, slot);
    i = 0;
    if (*(s32 *)((u8 *)slot_elements + 8) > 0) {
        for (; i < *(s32 *)((u8 *)slot_elements + 8); i++) {
            offset = i * 4;
            copy_byte_board_pos(pos, slot_element_get_board_pos(*(s32 *)(*(s32 *)((u8 *)slot_elements + 4) + offset)));
            saved_field_view = g_field_view;
            marker = effect_alloc(8, &g_scripting_macros_gfx_kind, FIELD_MARKER_EFFECT_ID);
            if (marker != NULL) {
                marker = field_view_marker_effect_init(marker, slot);
            }
            M2C_FIELD(M2C_FIELD(marker, void **, FIELD_MARKER_WRAPPER_VISUAL), u8 *, FIELD_MARKER_VISUAL_COLOR) = color;
            visual = M2C_FIELD(marker, void **, FIELD_MARKER_WRAPPER_VISUAL);
            if ((M2C_FIELD(visual, u8 *, FIELD_MARKER_VISUAL_TILE_X) != M2C_FIELD(pos, u8 *, BOARD_POS_TILE_X)) || (M2C_FIELD(visual, u8 *, FIELD_MARKER_VISUAL_TILE_Y) != M2C_FIELD(pos, u8 *, BOARD_POS_TILE_Y))) {
                tile_changed = 1;
            } else {
                tile_changed = 0;
            }
            M2C_FIELD(visual, u8 *, FIELD_MARKER_VISUAL_MOVED) = tile_changed;
            M2C_FIELD(visual, u8 *, FIELD_MARKER_VISUAL_TILE_X) = M2C_FIELD(pos, u8 *, BOARD_POS_TILE_X);
            M2C_FIELD(visual, u8 *, FIELD_MARKER_VISUAL_TILE_Y) = M2C_FIELD(pos, u8 *, BOARD_POS_TILE_Y);
            array_s32_push(&g_field_view_marker_effects, marker);
            field_view_register_render_node(saved_field_view, M2C_FIELD(marker, void **, FIELD_MARKER_WRAPPER_VISUAL));
        }
    }
    scripting_macros_menu_init();
}
#pragma thumb on
#pragma thumb on
/* Removes the field-view marker effects belonging to a slot: for every element
 * of that slot on the current floor, scan the marker list backwards and erase
 * and free each marker whose stored slot byte matches, detaching its visual
 * from the field view first.  The element's board position is copied into a
 * scratch buffer only to keep the original statement shape.
 * NOTE (same execution): the erase/destroy/free tail is the same one
 * scripting_macros_clear_all uses for every marker; create_for_slot walks this
 * same slot-element list but creates markers instead of removing them. */
void field_view_marker_effects_remove_for_slot(u32 slot) {
    void *get_slot_element_list(s32, s32);
    void *slot_element_get_board_pos(s32);
    void copy_byte_board_pos(void *, void *);
    void *array_s32_erase_at(void *, s32);
    void field_view_unregister_render_node(void *, void *);
    M2C_UNK effect_free();
    extern s32 g_current_floor;
    extern s32 g_field_view;
    extern M2C_UNK field_pan_timing;
    extern M2C_UNK g_field_view_marker_effects;

    void *list;
    s32 i;
    s32 offset;
    u8 boardPos[8];
    void *marker;
    s32 markerIndex;
    s32 markerOffset;
    s32 view;

    list = get_slot_element_list(g_current_floor, slot);
    i = 0;
    if (*(s32 *)((u8 *)list + SLOT_ELEMENT_COUNT) > 0) {
        offset = i;
        do {
            copy_byte_board_pos(boardPos, slot_element_get_board_pos(*(s32 *)(*(s32 *)((u8 *)list + SLOT_ELEMENT_ARRAY) + offset)));
            view = g_field_view;
            markerIndex = M2C_FIELD(&field_pan_timing, s32 *, FIELD_PAN_MARKER_COUNT) - 1;
            if (markerIndex >= 0) {
                markerOffset = markerIndex << 2;
                do {
                    marker = *(void **)(M2C_FIELD(&field_pan_timing, s32 *, FIELD_PAN_MARKER_ARRAY) + markerOffset);
                    if (*(u8 *)((u8 *)marker + FIELD_MARKER_WRAPPER_SLOT) == slot) {
                        marker = array_s32_erase_at(&g_field_view_marker_effects, markerIndex);
                        field_view_unregister_render_node(view, M2C_FIELD(marker, void **, FIELD_MARKER_WRAPPER_VISUAL));
                        if (marker != NULL) {
                            field_view_marker_destroy_visual(marker);
                            effect_free(marker);
                        }
                    }
                    markerOffset -= 4;
                    markerIndex -= 1;
                } while (markerIndex >= 0);
            }
            offset += 4;
            i += 1;
        } while (i < *(s32 *)((u8 *)list + SLOT_ELEMENT_COUNT));
    }
}

void slot_element_copy_pos_list(s32, void *);
void *effect_create_from_factory(s32, u8 *, s32 *);
void get_current_ref(void);
s32 same_unit_ref(void *, void *);
s32 get_selected_unit(void *);
void entity_track_effect(void *, void *);
void *get_entity_at_query_pos(void *);
void puzzle_target_register_marker(s32, void *);
void fx_add_q12(void *, void *, s32);
void *effect_create_from_factory_at_pos(s32, void *, s32 *);
/*
 * Spawns the visual target markers for every element of a slot on the current
 * floor. Each slot element is expanded into board-position pairs; a marker
 * effect is created at each position and attached to the selected unit, or to
 * the unit standing there. No other function has identical execution (no
 * look-alikes found).
 */
void spawn_puzzle_targets(u32 slot) {
    extern s32 g_current_floor;
    extern u8 data_021485d8;
    s32 entryOffset;
    s32 elementList;
    s32 entryIndex;
    u8 pairVec[24];
    u8 fxPos[12];
    s32 createResult;
    u8 copyBuf[4];
    s32 createResult2;
    u8 unitRef[4];
    register s32 posIndex;
    register s32 entry;
    u8 *posBytes;
    void *entity;
    void *effectId;
    elementList = get_slot_element_list(g_current_floor, slot);
    entryIndex = 0;
    if ((*((s32 *)(((u8 *)elementList) + 8))) > 0) {
        do {
            entryOffset = entryIndex * 4;
            entry = *((s32 *)((*((s32 *)(((u8 *)elementList) + 4))) + entryOffset));
            pair_vec_init(pairVec, 1);
            slot_element_copy_pos_list(entry, pairVec);
            {

                if ((*((s32 *)(pairVec + 8))) > 0) {
                    posIndex = 0;
                    if (posIndex < (*((s32 *)(pairVec + 8)))) {
                        do {
                            posBytes = *((u8 **)(pairVec + 4));
                            {
                                createResult = 0;
                                effectId = effect_create_from_factory(43, posBytes + (posIndex * 2), &createResult);
                            }
                            entity = (void *)effect_find_by_id((s32)effectId);
                            if (entity != NULL) {
                                *((u16 *)(((u8 *)entity) + 52)) = *((u8 *)(((u8 *)(&data_021485d8)) + 3));
                            }
                            posBytes = *((u8 **)(pairVec + 4));
                            posBytes += posIndex * 2;
                            unitRef[0] = posBytes[0];
                            unitRef[1] = posBytes[1];
                            {
                                s32 notCurrentUnit;
                                notCurrentUnit = same_unit_ref(unitRef, ((void *(*)(void))get_current_ref)()) == 0;
                                if (notCurrentUnit != 0) {
                                    entity = (void *)get_selected_unit(unitRef);
                                    if (entity != 0) {
                                        entity_track_effect(entity, effectId);
                                    } else {
                                        entity = get_entity_at_query_pos(unitRef);
                                        if (entity != NULL) {
                                            *((void **)(((u8 *)entity) + 324)) = effectId;
                                        }
                                    }
                                }
                            }
                            puzzle_target_register_marker(slot, effectId);
                            posIndex++;
                        } while (posIndex < (*((s32 *)(pairVec + 8))));
                    }
                } else {
                    effectId = (void *)slot_element_get_board_pos(entry);
                    board_pos_to_fx(fxPos, effectId);
                    fx_add_q12(copyBuf, fxPos + 4, 12);
                    {
                        createResult2 = 0;
                        effectId = effect_create_from_factory_at_pos(43, fxPos, &createResult2);
                    }
                    entity = (void *)effect_find_by_id((s32)effectId);
                    if (entity != NULL) {
                        *((u16 *)(((u8 *)entity) + 52)) = *((u8 *)(((u8 *)(&data_021485d8)) + 3));
                    }
                    puzzle_target_register_marker(slot, effectId);
                }
            }
            array_entity_ref_slot_00(pairVec);
            entryIndex += 1;
        } while (entryIndex < (*((s32 *)(((u8 *)elementList) + 8))));
    }
}

/* Removes the puzzle-target markers registered for `slot`: collect the marker
 * effect ids of that slot into a temporary array, set EFFECT_FLAG_DONE on each
 * effect still alive, and destroy the array. NOTE (same execution): no
 * byte-identical twin; free_all_campaign_mission_groups, mission_set_flag_on_all_bases and
 * catalog_collect_owned_missions share the init-collect-iterate-destroy skeleton but collect and
 * act on different element types. */
void clear_puzzle_targets(s32 slot) {
    void array_u32_init_sized(void *, s32, s32);
    s32 collect_puzzle_target_effect_ids(void *, void *);
    void *effect_find_by_id(s32);
    void array_u32_slot_00(void *);

    u8 effectIds[24];
    void *effect;
    s32 index;
    s32 byteOffset;
    s32 doneMask;
    s32 doneValue;

    array_u32_init_sized(effectIds, 1, 1);
    if (collect_puzzle_target_effect_ids((void *)slot, effectIds) != 0) {
        index = 0;
        if (*(s32 *)(effectIds + EFFECT_ID_LIST_COUNT) > 0) {
            byteOffset = index;
            doneMask = EFFECT_FLAG_DONE;
            doneValue = EFFECT_FLAG_DONE;
            do {
                effect = effect_find_by_id(*(s32 *)(*(s32 *)(effectIds + EFFECT_ID_LIST_ITEMS) + byteOffset));
                if (effect != NULL) {
                    *(u8 *)((u8 *)effect + EFFECT_FLAGS) = (*(u8 *)((u8 *)effect + EFFECT_FLAGS) & ~doneMask) | doneValue;
                }
                index++;
                byteOffset += 4;
            } while (index < *(s32 *)(effectIds + EFFECT_ID_LIST_COUNT));
        }
    }
    array_u32_slot_00(effectIds);
}

/* Cache the current field origin's byte tile (x/y at BOARD_POS_X/Y) for later restore
 * by field_set_origin_from_stored_pos. NOTE (same execution): no byte-identical twin;
 * board_pos_at_field_origin_plus_offset shares the field_origin_to_byte_board_pos
 * conversion but applies an offset, and field_set_origin_from_stored_pos is the
 * restore side of this save/restore pair. */
void field_origin_tile_cache_save(void) {
    void field_origin_to_byte_board_pos(void *, void *);
    extern void *gp_field_state;
    extern u8 g_field_origin_tile_cache[];
    u8 originTile[8];

    field_origin_to_byte_board_pos(originTile, gp_field_state);
    g_field_origin_tile_cache[0] = originTile[BOARD_POS_X];
    g_field_origin_tile_cache[1] = originTile[BOARD_POS_Y];
}

void board_pos_at_field_origin_plus_offset(void *pos) {
    void field_origin_to_byte_board_pos(void *, void *);
    void make_board_pos_from_byte_pos(void *, void *);
    extern void *gp_field_state;
    u8 originTile[8];
    s32 tile;

    /* Write into `pos` a board position at the field origin shifted by a fixed
     * tile offset, clamping both tiles to zero; script events use it to test a
     * target tile region. NOTE (same execution): no byte-identical twin —
     * field_origin_tile_cache_save caches the same origin tile but applies no offset. */
    field_origin_to_byte_board_pos(originTile, gp_field_state);
    make_board_pos_from_byte_pos(pos, originTile);

    tile = *(s16 *)((u8 *)pos + 4) + ORIGIN_OFFSET_BOARD_TILE_X;
    if (tile <= 0) {
        tile = 0;
    }
    *(s16 *)((u8 *)pos + 4) = tile;

    tile = *(s16 *)((u8 *)pos + 6) + ORIGIN_OFFSET_BOARD_TILE_Y;
    if (tile <= 0) {
        tile = 0;
    }
    *(s16 *)((u8 *)pos + 6) = tile;
}

#pragma thumb on
#pragma thumb on
void spawn_particle_effects_for_slot(u32 slot) {
    void *get_slot_element_list(s32, s32);
    void *slot_element_get_board_pos(s32);
    void copy_byte_board_pos(void *, void *);
    void particle_effect_spawn_at_board_pos(s32, void *, void *);
    void *particle_effect_find_by_id(void);
    void particle_effect_set_param(void *, s32, s32);
    extern s32 g_current_floor;
    extern u8 g_spawn_effect_params;

    u32 sp[3];
    void *effect;
    void *slot_elements;
    s32 i;
    s32 offset;

    /* Spawn one marker particle effect at the board position of every element of
     * `slot` on the current floor, then stamp its visual kind and playback flags.
     * NOTE (same execution): no byte-identical twin; the other slot-element loops
     * (field_view_marker_effects_create_for_slot, spawn_puzzle_targets,
     * scripting_macros_set_ai_area_target_for_slot/scripting_macros_set_ai_area_target_for_slot_alt) share the list/board-pos skeleton but attach
     * different effects. */
    slot_elements = get_slot_element_list(g_current_floor, slot);
    for (i = 0; i < *(s32 *)((u8 *)slot_elements + SLOT_ELEMENT_COUNT); i++) {
        offset = i * 4;
        copy_byte_board_pos(&sp[1], slot_element_get_board_pos(*(s32 *)(*(s32 *)((u8 *)slot_elements + SLOT_ELEMENT_ARRAY) + offset)));
        sp[0] = 0;
        particle_effect_spawn_at_board_pos(SLOT_MARKER_PARTICLE_KIND, &sp[1], sp);
        effect = particle_effect_find_by_id();
        if (effect != NULL) {
            *(u16 *)((u8 *)effect + EFFECT_MARKER_KIND) = g_spawn_effect_params;
            particle_effect_set_param(effect, PEP_FORWARD | PEP_STATUS_32, -1);
        }
    }
}
#pragma thumb on
#pragma thumb on
void field_set_origin_from_stored_pos(void) {
    void board_pos_to_fx(void *, void *);
    void make_board_pos(void *, s32, s32);
    void field_set_origin(void *, void *);
    extern u8 g_field_origin_tile_cache[];
    extern M2C_UNK g_field_stored_board_pos;
    extern M2C_UNK empty_action_desc;
    extern void *gp_field_state;
    s32 origin_pos[5];

    /* Restore gp_field_state's origin from the stored board position unless the
       cached tile is still the empty action's zero tile (nothing was saved).
       SAME EXECUTION: save side is field_origin_tile_cache_save; the conversion and
       field_set_origin tail are shared with field_set_origin_to_slot, but neither
       function is a byte-identical twin of this one. */
    if (g_field_origin_tile_cache[0] == M2C_FIELD(&empty_action_desc, u8 *, 4) && g_field_origin_tile_cache[1] == M2C_FIELD(&empty_action_desc, u8 *, 5)) {
        return;
    }
    board_pos_to_fx(&origin_pos[2], &g_field_stored_board_pos);
    make_board_pos(origin_pos, (origin_pos[3] << 4) >> 16, (origin_pos[4] << 4) >> 16);
    M2C_FIELD(origin_pos, s16 *, 4) = (s16)((s16 *)origin_pos)[2];
    M2C_FIELD(origin_pos, s16 *, 6) = (s16)((s16 *)origin_pos)[3];
    field_set_origin(gp_field_state, origin_pos);
}
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
#pragma thumb on
void field_set_origin_to_slot(s32 slot) {
    void vector2u8_init(void *);
    void fx_vec_init(void *);
    void *get_slot_element_list(s32, s32);
    void *slot_element_get_board_pos(s32);
    void board_pos_to_fx(void *, void *);
    void fx_copy(void *, void *);
    void make_board_pos(void *, s32, s32);
    void field_set_origin(void *, void *);
    extern s32 g_current_floor;
    extern void *gp_field_state;
    u32 sp[12];
    void *slotElements;
    void *element;
    s32 boardX;
    s32 boardY;

    /* Centre the field on the first board position of `slot`: read the element's
     * byte tile, convert it through fixed point back to board coords, shift by
     * (-128, -96), and store it as gp_field_state's origin.
     * NOTE (same execution): func_020489fc walks the same first-element/board-pos
     * conversion skeleton but ends with func_020daae4 on g_ui_state's active object,
     * so it is not execution-equivalent; field_set_origin_from_stored_pos also ends
     * in field_set_origin but converts one stored byte pair rather than a slot element. */
    vector2u8_init(&sp[4]);
    fx_vec_init(&sp[9]);
    slotElements = get_slot_element_list(g_current_floor, slot);
    while (*(s32 *)((u8 *)slotElements + SLOT_ELEMENT_COUNT) > 0) {
        element = slot_element_get_board_pos(*(s32 *)(*(s32 *)((u8 *)slotElements + SLOT_ELEMENT_ARRAY)));
        ((u8 *)sp)[20] = *(u8 *)((u8 *)element + BOARD_POS_TILE_X);
        ((u8 *)sp)[21] = *(u8 *)((u8 *)element + BOARD_POS_TILE_Y);
        board_pos_to_fx(&sp[6], &sp[4]);
        sp[0] = sp[7];
        fx_copy(&sp[10], &sp[0]);
        sp[1] = sp[8];
        fx_copy(&sp[11], &sp[1]);
        boardX = (s32)(sp[10] << 4) >> 16;
        boardY = (s32)(sp[11] << 4) >> 16;
        make_board_pos(&sp[2], boardX, boardY);
        *(s16 *)((u8 *)sp + 12) -= 128;
        *(s16 *)((u8 *)sp + 14) -= 96;
        field_set_origin(gp_field_state, &sp[2]);
        return;
    }
}
