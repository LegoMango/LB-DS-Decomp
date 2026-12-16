/* 65 functions from 0x02046014 to 0x02047014 (main), found by ds-decomp. */
#include "common.h"

/* func_02046f44 is the destroy-marked-units objective's menu-event release handler.
 * rename_symbol is blocked by a stale DB entry, so expose the readable name as an alias. */
#define destroy_marked_units_objective_release_on_menu_event func_02046f44

typedef struct {
    u8 b0;
    u8 b1;
} Pair;

#pragma thumb on
#pragma thumb on
/* Walks the mission-base registry directly and sets the class flag on every
 * non-NULL base and its linked missions. NOTE (same execution):
 * mission_set_flag_on_all_bases gives the same bases and linked missions the
 * same flag but snapshots the registry into a temporary list first. */
void mission_set_flag_on_all_bases_direct(void) {
    void mission_set_flag_on_linked_missions();
    extern M2C_UNK g_mission_base_array;
    s32 index;
    s32 offset;
    void *mission;

    index = 0;
    if (M2C_FIELD(&g_mission_base_array, s32 *, MISSION_BASE_ARRAY_COUNT) > 0) {
        offset = 0;
        do {
            mission = *(void **)((u8 *)M2C_FIELD(&g_mission_base_array, void **, MISSION_BASE_ARRAY_ITEMS) + offset);
            if (mission != NULL) {
                mission_set_flag_on_linked_missions(mission);
            }
            index += 1;
            offset += 4;
        } while (index < M2C_FIELD(&g_mission_base_array, s32 *, MISSION_BASE_ARRAY_COUNT));
    }
}

/* Finds the registered mission base whose item message id matches messageId,
 * returning its pointer or NULL when no base in the global array matches.
 * NOTE (same execution): func_02045e1c is a byte-identical twin that walks the
 * same g_mission_base_array and compares with the same get_item_message_id. */
s32 mission_base_registry_find_by_item_message_id(s32 messageId) {
    s32 get_item_message_id(void *);
    extern M2C_UNK g_mission_base_array;
    void *mission;
    s32 index;
    s32 offset;

    index = 0;
    if (M2C_FIELD(&g_mission_base_array, s32 *, MISSION_BASE_ARRAY_COUNT) > 0) {
        offset = 0;
        do {
            mission = *(void **)((u8 *)M2C_FIELD(&g_mission_base_array, void **, MISSION_BASE_ARRAY_ITEMS) + offset);
            if (messageId == get_item_message_id(mission)) {
                return (s32)mission;
            }
            index += 1;
            offset += 4;
        } while (index < M2C_FIELD(&g_mission_base_array, s32 *, MISSION_BASE_ARRAY_COUNT));
    }
    return 0;
}

void *collect_marked_items_objective_construct(void *objective, M2C_UNK scriptId, M2C_UNK baseParam, s8 slotId) {
    void collect_marked_items_objective_register_listeners(void *);
    M2C_UNK objective_base_init(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK collect_marked_items_objective_vtable;

    /* Construct a collect-marked-items objective: init the common base with kind 8,
     * install the collect-marked-items vtable, clear the cached listener/menu handles,
     * store the marked-tile floor slot id, then register the listeners. No unit-count
     * target is stored: completion fires once no item remains on the marked positions.
     * SAME EXECUTION as collect_marked_units_objective_construct: same skeleton,
     * different kind/vtable and no extra count. */
    objective_base_init(objective, COLLECT_MARKED_ITEMS_OBJECTIVE_KIND, baseParam, scriptId);
    M2C_FIELD(objective, M2C_UNK **, COLLECT_MARKED_ITEMS_OBJ_VTABLE_FIELD) = &collect_marked_items_objective_vtable;
    M2C_FIELD(objective, s32 *, COLLECT_MARKED_ITEMS_OBJ_CHECK_LISTENER) = 0;
    M2C_FIELD(objective, s32 *, COLLECT_MARKED_ITEMS_OBJ_MENU_ENTRY) = 0;
    M2C_FIELD(objective, s8 *, OBJECTIVE_SLOT_ID) = slotId;
    collect_marked_items_objective_register_listeners(objective);
    return objective;
}

#pragma thumb on
void *collect_marked_items_objective_slot_00(void *objective) {
    void collect_marked_items_objective_release_handles(void *);
    M2C_UNK objective_base_post_destroy_noop(void *);
    extern M2C_UNK collect_marked_items_objective_vtable;

    /* Complete-object destructor (collect-marked-items objective vtable slot 00):
     * reinstall the class vtable at +0, release the cached menu-entry/listener
     * handles, run the no-op objective-base slot, then return self.
     * NOTE (same execution): collect_marked_units_objective_slot_00 (and the
     * repair/protect/retrieve marked-units slot_00 variants) share this exact
     * skeleton; the slot_01 deleting destructor is this teardown plus effect_free. */
    M2C_FIELD(objective, M2C_UNK **, COLLECT_MARKED_ITEMS_OBJ_VTABLE_FIELD) = &collect_marked_items_objective_vtable;
    collect_marked_items_objective_release_handles(objective);
    objective_base_post_destroy_noop(objective);
    return objective;
}
/* Deleting destructor (vtable slot 01) for the kind-8 collect-marked-items objective:
 * reinstall the class vtable at +0, release the cached menu-entry and check-listener
 * handles, run the empty objective-base slot, free the object with effect_free and
 * return it (the C++ deleting-dtor return convention).
 * NOTE (same execution): byte-identical to repair_marked_units_objective_slot_01 and
 * retrieve_marked_units_objective_slot_01; the slot_00 variants omit effect_free. */
void *collect_marked_items_objective_slot_01(void *objective) {
    void collect_marked_items_objective_release_handles(void *);
    M2C_UNK objective_base_post_destroy_noop(void *);
    M2C_UNK effect_free(void *);
    extern M2C_UNK collect_marked_items_objective_vtable;

    M2C_FIELD(objective, M2C_UNK **, COLLECT_MARKED_ITEMS_OBJ_VTABLE_FIELD) = &collect_marked_items_objective_vtable;
    collect_marked_items_objective_release_handles(objective);
    objective_base_post_destroy_noop(objective);
    effect_free(objective);
    return objective;
}

void collect_marked_items_objective_register_listeners(void *objective) {
    s32 GetTextBuffer();
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    s32 register_event_listener(M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    extern M2C_UNK collect_marked_items_obj_list_template;
    extern M2C_UNK collect_marked_items_objective_event_callback;

    /* Lazily install the collect-marked-items objective's completion-check listener
     * and kind-15 menu entry, caching both handles on the objective for teardown;
     * both dispatch through collect_marked_items_objective_event_callback.
     * NOTE (same execution): this listener/menu skeleton matches
     * create_units_objective_register_listeners and
     * destroy_units_objective_register_listeners; only the event kinds, line tags
     * and callback differ, so none of the three is byte-identical. */
    if (M2C_FIELD(objective, s32 *, COLLECT_MARKED_ITEMS_OBJ_CHECK_LISTENER) == 0) {
        M2C_FIELD(objective, s32 *, COLLECT_MARKED_ITEMS_OBJ_CHECK_LISTENER) = register_event_listener(COLLECT_MARKED_ITEMS_EVT_CHECK, &collect_marked_items_objective_event_callback, objective, &collect_marked_items_obj_list_template, COLLECT_MARKED_ITEMS_REG_CHECK_LINE);
    }
    if (M2C_FIELD(objective, s32 *, COLLECT_MARKED_ITEMS_OBJ_MENU_ENTRY) == 0) {
        M2C_FIELD(objective, s32 *, COLLECT_MARKED_ITEMS_OBJ_MENU_ENTRY) = create_menu_entry(GetTextBuffer(), COLLECT_MARKED_ITEMS_MENU_EVT, &collect_marked_items_objective_event_callback, objective, &collect_marked_items_obj_list_template, COLLECT_MARKED_ITEMS_REG_MENU_LINE);
    }
}

/* Releases the collect-marked-items objective's cached event handles (symbol
 * aliased as collect_marked_items_objective_release_handles): marks the kind-15
 * menu-entry slot (+28) for release and clears it, then releases the kind-60
 * check-listener slot (+24) via the check-listener helper.
 * NOTE (same execution): create_units_objective_release_handles and
 * destroy_units_objective_release_handles run this same mark-release-and-clear
 * skeleton at their own handle offsets with their own delegate helpers. */
void func_02046128(void *objective) {
    void ref_handle_mark_release(void *);
    void collect_marked_items_objective_release_check_listener(M2C_UNK);

    if (M2C_FIELD(objective, s32 *, COLLECT_MARKED_ITEMS_OBJ_MENU_ENTRY) != 0) {
        ref_handle_mark_release(objective + COLLECT_MARKED_ITEMS_OBJ_MENU_ENTRY);
        M2C_FIELD(objective, s32 *, COLLECT_MARKED_ITEMS_OBJ_MENU_ENTRY) = 0;
    }
    collect_marked_items_objective_release_check_listener(objective);
}

/* Signals the collect-marked-items objective complete once no selectable unit is
 * left on any of the floor slot's marked positions. NOTE (same execution): no
 * byte-identical twin; this slot/element/position-list walk is shared with
 * destroy_marked_units_objective_check_complete, destroy_marked_units_objective_mark_unit
 * and destroy_marked_units_objective_check_all_destroyed - only the terminal per-unit test differs. */
void collect_marked_items_objective_check_complete(void *objective) {
    void *get_slot_element_list(s32, u8);
    void *slot_element_get_pos_list(s32);
    s32 get_selectable_unit_at_query_pos(u16 *);
    void objective_signal_finished(void *);
    extern s32 g_current_floor;
    void *slotElements;
    void *markedPositions;
    s32 elementIndex;
    s32 positionIndex;

    slotElements = get_slot_element_list(g_current_floor, M2C_FIELD(objective, u8 *, OBJECTIVE_SLOT_ID));
    for (elementIndex = 0; elementIndex < M2C_FIELD(slotElements, s32 *, SLOT_ELEMENT_COUNT); elementIndex++) {
        markedPositions = slot_element_get_pos_list(M2C_FIELD(slotElements, s32 **, SLOT_ELEMENT_ARRAY)[elementIndex]);
        for (positionIndex = 0; positionIndex < M2C_FIELD(markedPositions, s32 *, POS_LIST_COUNT); positionIndex++) {
            if (get_selectable_unit_at_query_pos(M2C_FIELD(markedPositions, u16 **, POS_LIST_ENTRIES) + positionIndex) != 0) {
                return;
            }
        }
    }
    objective_signal_finished(objective);
}

void collect_marked_items_objective_event_callback(void *objective, void *event) {
    extern void collect_marked_items_objective_release_on_menu_event(M2C_UNK, void *);
    void collect_marked_items_objective_check_complete(void *);
    s32 eventKind;

    /* Routes collect-marked-items objective events read from the kind word at
     * MENU_EVT_KIND_OFFSET: the kind-15 menu event releases the cached listener/menu
     * handles, and the kind-60 listener checks completion only while the objective has
     * not already signalled. NOTE (same execution): this kind-at-+12 dispatch skeleton
     * is shared with collect_some_items_objective_event_callback and
     * create_units_objective_event_callback; only the per-kind handlers differ. */
    eventKind = M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET);
    switch (eventKind) {
    case COLLECT_MARKED_ITEMS_MENU_EVT:
        collect_marked_items_objective_release_on_menu_event(objective, event);
        break;
    case COLLECT_MARKED_ITEMS_EVT_CHECK:
        if (M2C_FIELD(objective, u8 *, OBJECTIVE_COMPLETE_FLAG) == 0) {
            collect_marked_items_objective_check_complete(objective);
        }
        break;
    }
}

#pragma thumb on
void collect_marked_items_objective_release_check_listener(M2C_UNK objective) {
    M2C_UNK ref_handle_mark_release_value();

    /* Releases the cached event-60 check-listener handle when one is installed, then clears
     * its slot on the objective so it cannot be released twice. The handle value stays in r0
     * from the field test when ref_handle_mark_release_value() is called with no explicit arg.
     * NOTE (same execution): this load-compare-release-clear shape is shared by the other
     * objective release-check listeners (e.g. collect_some_items_objective's), differing only
     * in the field offset and release helper. */
    if (M2C_FIELD(objective, s32 *, COLLECT_MARKED_ITEMS_OBJ_CHECK_LISTENER) != 0) {
        ref_handle_mark_release_value();
        M2C_FIELD(objective, s32 *, COLLECT_MARKED_ITEMS_OBJ_CHECK_LISTENER) = 0;
    }
}
/* On a kind-15 menu-event close with no command word (MENU_EVT_COMMAND == 0), release the
 * collect-marked-items objective's cached check-listener handle by delegating to
 * collect_marked_items_objective_release_check_listener.
 * NOTE (same execution): byte-identical to collect_some_items_objective_release_on_menu_event,
 * collect_marked_units_objective_release_listener, create_units_objective_release_on_menu_event
 * and func_02046f44 in this file (and to world_view_top_screen_cleanup_handler /
 * world_view_selection_cleanup_handler elsewhere); only the callee differs. */
void collect_marked_items_objective_release_on_menu_event(M2C_UNK objective, void *event) {
    if (M2C_FIELD(event, s32 *, MENU_EVT_COMMAND) == 0) {
        collect_marked_items_objective_release_check_listener(objective);
    }
}

void collect_marked_items_objective_slot_03(s8 *objective) {
    s32 bitstream_write_u8(s8 *);

    /* SaveState vtable slot 03: serialise the marked-items objective's floor slot id
     * (OBJECTIVE_SLOT_ID) with a one-byte bitstream write. NOTE (same execution):
     * byte-identical to collect_marked_units_objective_slot_03 and
     * collect_some_items_objective_slot_03; their slot_04 counterparts are the inverse
     * one-byte reads of the same field. */
    bitstream_write_u8(objective + OBJECTIVE_SLOT_ID);
}

/* SaveState vtable slot 04: deserialise the marked-items objective's floor slot id
 * (OBJECTIVE_SLOT_ID) with a one-byte bitstream read, the inverse of slot_03's write.
 * NOTE (same execution): byte-identical to collect_marked_units_objective_slot_04 and
 * collect_some_items_objective_slot_04; their slot_03 counterparts are the inverse
 * one-byte writes of the same field. */
void collect_marked_items_objective_slot_04(s32 objective) {
    bitstream_read_u8(objective + OBJECTIVE_SLOT_ID);
}

void *collect_marked_units_objective_construct(void *objective, M2C_UNK scriptId, M2C_UNK baseParam, s8 slotId, u8 countTarget) {
    void collect_marked_units_objective_register_listeners(void *);
    M2C_UNK objective_base_init(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK collect_marked_units_objective_vtable;

    /* Construct a collect-marked-units objective: init the common base with kind 9,
     * install the collect vtable, clear the cached listener/menu handles, store the
     * marked-tile slot id and required unit count, then register the listeners.
     * SAME EXECUTION as retrieve_marked_units_objective_construct (retrieve), repair_marked_units_objective_construct
     * and protect_marked_units_objective_construct: same skeleton, different kind/vtable. */
    objective_base_init(objective, COLLECT_MARKED_UNITS_OBJECTIVE_KIND, baseParam, scriptId);
    M2C_FIELD(objective, M2C_UNK **, COLLECT_MARKED_UNITS_OBJ_VTABLE_FIELD) = &collect_marked_units_objective_vtable;
    M2C_FIELD(objective, s32 *, COLLECT_MARKED_UNITS_OBJ_LISTENER) = 0;
    M2C_FIELD(objective, s32 *, COLLECT_MARKED_UNITS_OBJ_MENU_ENTRY) = 0;
    M2C_FIELD(objective, s8 *, OBJECTIVE_SLOT_ID) = slotId;
    M2C_FIELD(objective, u8 *, OBJECTIVE_COUNT_TARGET) = countTarget;
    collect_marked_units_objective_register_listeners(objective);
    return objective;
}

/* Vtable slot 00 (non-deleting destructor) of the collect-marked-units objective:
 * reinstall the class vtable at +0, release the cached menu/listener handles and run
 * the empty objective-base slot, then return the object (no effect_free here).
 * NOTE (same execution): collect_marked_items_objective_slot_00,
 * collect_some_items_objective_slot_00, destroy_marked_units_objective_slot_00 and
 * destroy_units_objective_slot_00 run this same skeleton with their own vtable and
 * cleanup helper. */
void *collect_marked_units_objective_slot_00(void *objective) {
    M2C_UNK collect_marked_units_objective_release_handles(void *);
    M2C_UNK objective_base_post_destroy_noop(void *);
    extern M2C_UNK collect_marked_units_objective_vtable;

    M2C_FIELD(objective, M2C_UNK **, COLLECT_MARKED_UNITS_OBJ_VTABLE_FIELD) = &collect_marked_units_objective_vtable;
    collect_marked_units_objective_release_handles(objective);
    objective_base_post_destroy_noop(objective);
    return objective;
}

/* Vtable slot 1 (destructor that also frees the effect) of the collect-marked-units
 * objective: reinstalls its vtable at +0, releases its cached handles through the
 * collect-marked-units cleanup helper, runs the no-op base slot, then frees the effect.
 * NOTE (same execution): collect_marked_items_objective_slot_01,
 * retrieve_marked_units_objective_slot_01, repair_marked_units_objective_slot_01 and
 * protect_marked_units_objective_slot_01 share this skeleton with a different vtable
 * and cleanup helper; user_join_wifi_game_slot_00 is the same shape minus effect_free. */
void *collect_marked_units_objective_slot_01(void *objective) {
    M2C_UNK collect_marked_units_objective_release_handles(void *);
    M2C_UNK objective_base_post_destroy_noop(void *);
    M2C_UNK effect_free(void *);
    extern M2C_UNK collect_marked_units_objective_vtable;

    M2C_FIELD(objective, M2C_UNK **, 0) = &collect_marked_units_objective_vtable;
    collect_marked_units_objective_release_handles(objective);
    objective_base_post_destroy_noop(objective);
    effect_free(objective);
    return objective;
}

/* Lazily installs the collect-marked-units objective's event-55 listener and kind-15 menu
 * entry, caching both handles for teardown; both dispatch through the objective's event
 * callback with the same list template. NOTE (same execution): this create-if-null
 * listener/menu skeleton is shared with the retrieve-marked-units helper (retrieve_marked_units_objective_register_listeners)
 * and create_units_objective_register_listeners; the event/menu kinds, line tags and
 * callback differ, so there is no byte-identical twin. */
void collect_marked_units_objective_register_listeners(void *objective) {
    s32 GetTextBuffer();
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    s32 register_event_listener(M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    extern M2C_UNK collect_marked_units_obj_list_template;
    extern M2C_UNK collect_marked_units_objective_event_callback;

    if (M2C_FIELD(objective, s32 *, COLLECT_MARKED_UNITS_OBJ_LISTENER) == 0) {
        M2C_FIELD(objective, s32 *, COLLECT_MARKED_UNITS_OBJ_LISTENER) = register_event_listener(COLLECT_MARKED_UNITS_EVT_KIND, &collect_marked_units_objective_event_callback, objective, &collect_marked_units_obj_list_template, COLLECT_MARKED_UNITS_REG_LISTENER_LINE);
    }
    if (M2C_FIELD(objective, s32 *, COLLECT_MARKED_UNITS_OBJ_MENU_ENTRY) == 0) {
        M2C_FIELD(objective, s32 *, COLLECT_MARKED_UNITS_OBJ_MENU_ENTRY) = create_menu_entry(GetTextBuffer(), COLLECT_MARKED_UNITS_MENU_KIND, &collect_marked_units_objective_event_callback, objective, &collect_marked_units_obj_list_template, COLLECT_MARKED_UNITS_REG_MENU_LINE);
    }
}

#pragma thumb on
/* Tears down a collect-marked-units objective's cached handles: marks the menu-entry
 * ref for release and clears its slot, then releases the event-listener handle
 * through the collect-specific listener helper.
 * SAME EXECUTION as retrieve_marked_units_objective_release_handles,
 * repair_marked_units_objective_release_handles,
 * protect_marked_units_objective_release_handles and
 * destroy_units_objective_release_handles: identical release-and-clear sequence,
 * differing only in the listener-release helper called. */
M2C_UNK collect_marked_units_objective_release_handles(void *objective) {
    void ref_handle_mark_release(void *);
    void collect_marked_units_objective_release_listener_value(M2C_UNK);
    if (M2C_FIELD(objective, s32 *, COLLECT_MARKED_UNITS_OBJ_MENU_ENTRY) != 0) {
        ref_handle_mark_release((u8 *)objective + COLLECT_MARKED_UNITS_OBJ_MENU_ENTRY);
        M2C_FIELD(objective, s32 *, COLLECT_MARKED_UNITS_OBJ_MENU_ENTRY) = 0;
    }
    collect_marked_units_objective_release_listener_value(objective);
}

/* Objective tile action: resolve the unit at the clicked Pair, walk the border of its
 * footprint, and offer every entity found on those tiles to the destroy-marked-units
 * objective's compare-and-mark routine (which marks the opposing unit).
 * NOTE (same execution): no byte-identical twin for the callback itself; it shares only
 * the tile-query helper sequence with destroy_marked_units_objective_check and the
 * other footprint/board-position queries in the game. */
void destroy_marked_units_objective_mark_around_unit(void *objective, Pair queriedPos) {
    s32 catalog_get_part_offset(s32);
    void destroy_marked_units_objective_compare_and_mark(void *, s32, u16 *);
    s32 get_unit_board_pos(void *, M2C_UNK);
    void set_pos_query_filter(void *, M2C_UNK, u8 *);
    void find_matching_board_positions(void *, void *);
    s32 collect_footprint_border_positions(void *, s32, s32);
    s32 get_selected_unit(u16 *);
    void pos_list_init(void *, s32);
    void stack_array_entity_ref_slot_00(void *);
    s32 pos_list_count(void *);
    void *pos_list_get_ref(void *, s32);
    void stack_pos_list_init(void *, s32);
    void stack_pos_list_destructor(void *);
    void *stack_pos_list_get_ref(void *, s32);
    extern u8 g_entity_query_filter;
    u32 borderPosList[40];
    u32 queryFilter[3];
    u32 matchingRefs[16];
    u8 queryFilterByte;
    s32 borderCount;
    s32 i;
    s32 j;
    void *selectedUnit;
    s32 partOffset;

    selectedUnit = (void *)get_selected_unit((u16 *)&queriedPos);
    if (selectedUnit != 0) {
        stack_pos_list_init(borderPosList, 1);
        partOffset = catalog_get_part_offset(M2C_FIELD(selectedUnit, s32 *, SIM_ENT_INFO_PTR));
        borderCount = collect_footprint_border_positions(borderPosList, partOffset, get_unit_board_pos(selectedUnit, 0));
        for (i = 0; i < borderCount; i++) {
            queryFilterByte = g_entity_query_filter;
            set_pos_query_filter(queryFilter, stack_pos_list_get_ref(borderPosList, i), &queryFilterByte);
            pos_list_init(matchingRefs, 1);
            find_matching_board_positions(queryFilter, matchingRefs);
            j = 0;
            if (pos_list_count(matchingRefs) > 0) {
                do {
                    destroy_marked_units_objective_compare_and_mark(objective, pos_list_get_ref(matchingRefs, j), (u16 *)&queriedPos);
                    j += 1;
                } while (j < pos_list_count(matchingRefs));
            }
            stack_array_entity_ref_slot_00(matchingRefs);
        }
        stack_pos_list_destructor(borderPosList);
    }
}

void destroy_marked_units_objective_compare_and_mark(void *objective, s32 candidateRef, u16 *selectedRef) {
    void destroy_marked_units_objective_mark_unit(void *, s32);
    s32 get_selected_unit(u16 *);
    void *get_query_state(void);
    s32 get_query_team_ref(void);
    void *candidateUnit;
    void *selectedUnit;
    u8 currentTeamRef;
    u8 candidateTeamRef;
    s32 candidateIsBuildable;
    s32 selectedIsBuildable;

    /* Resolve the unit at a candidate board ref and the unit under the cursor;
     * if exactly one is friendly and that friendly unit's category is outside the
     * buildable 7..19 range, mark the opposing unit on this objective.  The two
     * team/category branches are mirror images (same execution): one handles a
     * friendly candidate, the other a friendly clicked unit. */
    candidateUnit = (void *)get_selected_unit((u16 *)candidateRef);
    if (candidateUnit != NULL) {
        selectedUnit = (void *)get_selected_unit(selectedRef);
        if (selectedUnit != NULL) {
            get_query_state();
            currentTeamRef = *(u8 *)get_query_team_ref();
            candidateTeamRef = M2C_FIELD(candidateUnit, u8 *, SIM_ENT_TEAM_REF);
            if ((candidateTeamRef == currentTeamRef) && (M2C_FIELD(selectedUnit, u8 *, SIM_ENT_TEAM_REF) != currentTeamRef)) {
                switch (M2C_FIELD(M2C_FIELD(M2C_FIELD(candidateUnit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY)) {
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
                    candidateIsBuildable = 1;
                    break;
                default:
                    candidateIsBuildable = 0;
                    break;
                }
                if (candidateIsBuildable == 0) {
                    destroy_marked_units_objective_mark_unit(objective, (s32)selectedUnit);
                    return;
                }
            }
            if ((candidateTeamRef != currentTeamRef) && (M2C_FIELD(selectedUnit, u8 *, SIM_ENT_TEAM_REF) == currentTeamRef)) {
                switch (M2C_FIELD(M2C_FIELD(M2C_FIELD(selectedUnit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY)) {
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
                    selectedIsBuildable = 1;
                    break;
                default:
                    selectedIsBuildable = 0;
                    break;
                }
                if (selectedIsBuildable == 0) {
                    destroy_marked_units_objective_mark_unit(objective, (s32)candidateUnit);
                }
            }
        }
    }
}

/*
 * Marks a unit on the destroy-marked-units objective: walk the floor slot's
 * element list and each element's marked-position list until the selected unit
 * at a position matches markedUnit, then flip its faction with
 * destroy_marked_units_objective_apply_mark and stop.
 *
 * NOTE (same execution): this slot/element/position-list walk shares its loop
 * skeleton with destroy_marked_units_objective_check_complete, destroy_marked_units_objective_check_all_destroyed and
 * collect_marked_items_objective_check_complete; only the terminal per-unit test differs, so it has no
 * byte-identical twin.
 */
void destroy_marked_units_objective_mark_unit(void *objective, s32 markedUnit) {
    void *get_slot_element_list(s32, u8);
    void *slot_element_get_pos_list(s32);
    s32 get_selected_unit(u16 *);
    void destroy_marked_units_objective_apply_mark(void *, s32);
    extern s32 g_current_floor;
    void *slotElements;
    void *markedPositions;
    s32 elementIndex;
    s32 positionIndex;

    slotElements = get_slot_element_list(g_current_floor, M2C_FIELD(objective, u8 *, OBJECTIVE_SLOT_ID));
    for (elementIndex = 0; elementIndex < M2C_FIELD(slotElements, s32 *, SLOT_ELEMENT_COUNT); elementIndex++) {
        markedPositions = slot_element_get_pos_list(M2C_FIELD(slotElements, s32 **, SLOT_ELEMENT_ARRAY)[elementIndex]);
        for (positionIndex = 0; positionIndex < M2C_FIELD(markedPositions, s32 *, POS_LIST_COUNT); positionIndex++) {
            s32 unit = get_selected_unit(M2C_FIELD(markedPositions, u16 **, POS_LIST_ENTRIES) + positionIndex);
            if (unit != 0 && unit == markedUnit) {
                destroy_marked_units_objective_apply_mark(objective, markedUnit);
                return;
            }
        }
    }
}

/* Flip a marked unit to the active query team, and -- when the objective tracks a
 * unit count -- drop a script marker on its board position before rechecking completion.
 * NOTE (same execution): the protect objective's mark routine runs the identical
 * countable/effect sequence with a different completion check. */
void destroy_marked_units_objective_apply_mark(void *objective, s32 markedUnit) {
    M2C_UNK marked_unit_marker_effect_create(s32, void *);
    void destroy_marked_units_objective_check_complete(void *);
    M2C_UNK unit_set_faction(s32, s32);
    M2C_UNK unit_set_countable(s32, M2C_UNK);
    void *get_query_state(void);
    s32 get_query_team_ref(void);
    M2C_UNK query_enqueue_pending_effect(void);
    M2C_UNK pair_vec_init(void *, s32);
    M2C_UNK array_entity_ref_slot_00(void *);
    void pair_vec_push(void *, Pair);
    u32 markedPos[6];
    s32 teamRef;

    get_query_state();
    teamRef = get_query_team_ref();
    unit_set_countable(markedUnit, 1);
    unit_set_faction(markedUnit, teamRef);
    if (M2C_FIELD(objective, u8 *, OBJECTIVE_COUNT_TARGET) != 0) {
        pair_vec_init(markedPos, 1);
        pair_vec_push(markedPos, *(Pair *)((u8 *)markedUnit + SIM_ENT_SELECTION_QUERY_REF));
        marked_unit_marker_effect_create(M2C_FIELD(get_query_state(), s32 *, QUERY_STATE_ID), markedPos);
        query_enqueue_pending_effect();
        array_entity_ref_slot_00(markedPos);
    }
    destroy_marked_units_objective_check_complete(objective);
}

/* Checks whether the destroy-marked-units objective is complete: walks the floor slot's
 * marked board positions and, for every selected unit found there, requires its
 * SIM_ENT_TEAM_REF (+228) to equal the active query team's ref; a unit of another team
 * aborts the check.  Only when every marked unit is friendly is the objective signalled
 * finished.  NOTE (same execution): the slot/position-list walk is shared with
 * protect_marked_units_objective_check and destroy_marked_units_objective_check_all_destroyed, but this variant compares the
 * units' team refs instead of merely testing for a selectable unit. */
void destroy_marked_units_objective_check_complete(void *objective) {
    void *get_slot_element_list(s32, u8);
    void *slot_element_get_pos_list(s32);
    s32 get_selected_unit(u16 *);
    void *get_query_state(void);
    s32 get_query_team_ref(void);
    void objective_signal_finished(void *);
    extern s32 g_current_floor;
    void *slotElements, *markedPositions;
    s32 elementIndex, positionIndex, unit;

    /* Re-walk the objective's marked tiles after a unit is flipped: every unit still
     * there must carry the current query team ref, or the objective is not done.
     * NOTE (same execution): the slot/element/position-list walk is shared with
     * destroy_marked_units_objective_check_all_destroyed, collect_marked_items_objective_check_complete and destroy_marked_units_objective_mark_unit; only
     * the terminal per-unit test differs, so this check has no byte-identical twin. */
    slotElements = get_slot_element_list(g_current_floor, M2C_FIELD(objective, u8 *, OBJECTIVE_SLOT_ID));
    for (elementIndex = 0; elementIndex < M2C_FIELD(slotElements, s32 *, SLOT_ELEMENT_COUNT); elementIndex++) {
        markedPositions = slot_element_get_pos_list(M2C_FIELD(slotElements, s32 **, SLOT_ELEMENT_ARRAY)[elementIndex]);
        for (positionIndex = 0; positionIndex < M2C_FIELD(markedPositions, s32 *, POS_LIST_COUNT); positionIndex++) {
            unit = get_selected_unit(M2C_FIELD(markedPositions, u16 **, POS_LIST_ENTRIES) + positionIndex);
            if (unit) {
                get_query_state();
                if (*(u8 *)(unit + SIM_ENT_TEAM_REF) != *(u8 *)get_query_team_ref())
                    return;
            }
        }
    }
    objective_signal_finished(objective);
}

/* Dispatches the collect-marked-units objective's listener and menu events: a kind-15
 * menu event releases the cached listener handle, while an event-55 tile action - only
 * while the objective has not already signalled completion - marks every opposing unit
 * around the clicked board tile. NOTE (same execution): the kind-15 release branch
 * shares the cleanup skeleton of collect_marked_items_objective_event_callback,
 * retrieve_marked_units_objective_event_callback and
 * protect_marked_units_objective_event_callback; only the action event kind and the
 * helper called differ, so no whole-function byte twin exists. */
void collect_marked_units_objective_event_callback(void *objective, void *event) {
    void destroy_marked_units_objective_mark_around_unit(void *, Pair);
    extern void collect_marked_units_objective_release_listener(M2C_UNK, void *);
    s32 eventKind;

    eventKind = M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET);
    switch (eventKind) {
    case COLLECT_MARKED_UNITS_MENU_KIND:
        collect_marked_units_objective_release_listener((M2C_UNK)objective, event);
        return;
    case COLLECT_MARKED_UNITS_EVT_KIND:
        if (M2C_FIELD(objective, u8 *, OBJECTIVE_COMPLETE_FLAG) == 0) {
            destroy_marked_units_objective_mark_around_unit(objective, *(Pair *)((u8 *)event + COLLECT_MARKED_UNITS_QUERY_POS));
        }
        return;
    }
}

#pragma thumb on
/* Releases the cached event-listener handle value when one is installed, then clears its slot
 * so it cannot be released twice. The field test leaves the handle value in r0 for the by-value
 * ref_handle_mark_release_value thunk.
 * NOTE (same execution): collect_marked_items_objective_release_check_listener and the other
 * objective release-check listeners run this load-compare-release-clear shape with a different
 * field offset and release helper; no byte-identical whole-function twin. */
void collect_marked_units_objective_release_listener_value(M2C_UNK objective) {
    M2C_UNK ref_handle_mark_release_value();
    if (M2C_FIELD(objective, s32 *, COLLECT_MARKED_UNITS_OBJ_LISTENER) != 0) {
        ref_handle_mark_release_value();
        M2C_FIELD(objective, s32 *, COLLECT_MARKED_UNITS_OBJ_LISTENER) = 0;
    }
}
/* Releases the collect-marked-units objective's cached event-listener handle when a
 * menu close event arrives with no queried tile (its +24 query word is zero); the
 * handle itself is released by collect_marked_units_objective_release_listener_value.
 * NOTE (same execution): world_view_top_screen_cleanup_handler,
 * world_view_selection_cleanup_handler and world_view_screen_cleanup_handler run this same load-test-call
 * skeleton with their own release helper. */
void collect_marked_units_objective_release_listener(M2C_UNK objective, void *event) {
    void collect_marked_units_objective_release_listener_value(M2C_UNK);

    if (M2C_FIELD(event, s32 *, COLLECT_MARKED_UNITS_QUERY_POS) == 0) {
        collect_marked_units_objective_release_listener_value(objective);
    }
}

void collect_marked_units_objective_slot_03(s8 *objective) {
    s32 bitstream_write_u8(s8 *);

    /* Save the collect-marked-units objective's floor slot id to the bitstream (the
     * write counterpart of its slot_04 reader). NOTE (same execution): byte-identical
     * to collect_marked_items_objective_slot_03 and collect_some_items_objective_slot_03
     * in this file, which all write OBJECTIVE_SLOT_ID with bitstream_write_u8. */
    bitstream_write_u8(objective + OBJECTIVE_SLOT_ID);
}

void collect_marked_units_objective_slot_04(s32 objective) {
    /* Vtable slot 04 (load) of the collect-marked-units objective: read one byte
     * from the save bitstream into OBJECTIVE_SLOT_ID (+32), restoring the marked-tile
     * floor slot id. NOTE (same execution): byte-identical to
     * collect_marked_items_objective_slot_04 and collect_some_items_objective_slot_04,
     * which read the same field the same way; slot_03 is the write counterpart. */
    bitstream_read_u8(objective + OBJECTIVE_SLOT_ID);
}

void *collect_some_items_objective_construct(void *objective, M2C_UNK scriptId, M2C_UNK baseParam, s8 itemCount) {
    void collect_some_items_objective_register_listeners(void *);
    M2C_UNK objective_base_init(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK collect_some_items_objective_vtable;

    /* Construct a collect-some-items objective: init the shared base with kind 7, install
     * its vtable, clear the cached listener/menu handles, seed the remaining-item count
     * and register the listeners. NOTE (same execution): collect_marked_items_objective_construct
     * and the other objective constructors share this base/vtable/handle skeleton, with
     * a different kind, vtable and derived fields. */
    objective_base_init(objective, COLLECT_SOME_ITEMS_OBJECTIVE_KIND, baseParam, scriptId);
    M2C_FIELD(objective, M2C_UNK **, COLLECT_SOME_ITEMS_OBJ_VTABLE_FIELD) = &collect_some_items_objective_vtable;
    M2C_FIELD(objective, s32 *, COLLECT_SOME_ITEMS_OBJ_CHECK_LISTENER) = 0;
    M2C_FIELD(objective, s32 *, COLLECT_SOME_ITEMS_OBJ_MENU_ENTRY) = 0;
    M2C_FIELD(objective, s8 *, COLLECT_SOME_ITEMS_OBJ_PROGRESS) = itemCount;
    collect_some_items_objective_register_listeners(objective);
    return objective;
}

void *collect_some_items_objective_slot_00(void *objective) {
    void collect_some_items_objective_release_handles(void *);
    M2C_UNK objective_base_post_destroy_noop(void *);
    extern M2C_UNK collect_some_items_objective_vtable;

    /* Complete-object destructor (collect-some-items objective vtable slot 00):
     * reinstall the objective's vtable, run the shared mark-handle/base cleanup
     * without freeing the object, and return it.
     * NOTE (same execution): retrieve_marked_units_objective_slot_00,
     * repair_marked_units_objective_slot_00 and protect_marked_units_objective_slot_00
     * are byte-identical (same skeleton, each with its own vtable and release helper). */
    M2C_FIELD(objective, M2C_UNK **, COLLECT_SOME_ITEMS_OBJ_VTABLE_FIELD) = &collect_some_items_objective_vtable;
    collect_some_items_objective_release_handles(objective);
    objective_base_post_destroy_noop(objective);
    return objective;
}

void *collect_some_items_objective_slot_01(void *objective) {
    void collect_some_items_objective_release_handles(void *);
    M2C_UNK objective_base_post_destroy_noop(void *);
    M2C_UNK effect_free(void *);
    extern M2C_UNK collect_some_items_objective_vtable;

    /* Deleting destructor (collect-some-items objective vtable slot 01): reinstall
     * the objective's vtable, run the shared mark-handle/base cleanup, then free the
     * objective effect itself. NOTE (same execution):
     * collect_some_items_objective_slot_00 is the identical teardown without
     * effect_free (the complete-object destructor). */
    M2C_FIELD(objective, M2C_UNK **, COLLECT_SOME_ITEMS_OBJ_VTABLE_FIELD) = &collect_some_items_objective_vtable;
    collect_some_items_objective_release_handles(objective);
    objective_base_post_destroy_noop(objective);
    effect_free(objective);
    return objective;
}

/* Lazily installs the collect-some-items objective's kind-60 completion-check listener
 * and kind-15 menu entry, caching both handles on the objective for teardown; both
 * dispatch through collect_some_items_objective_event_callback.
 * NOTE (same execution): collect_marked_items_objective_register_listeners and
 * create_units_objective_register_listeners share this listener/menu skeleton; only
 * the event kinds, line tags and callback differ, so none is byte-identical. */
void collect_some_items_objective_register_listeners(void *objective) {
    extern M2C_UNK collect_some_items_obj_list_template;
    extern M2C_UNK collect_some_items_objective_event_callback;
    if (M2C_FIELD(objective, s32 *, COLLECT_SOME_ITEMS_OBJ_CHECK_LISTENER) == 0) {
        M2C_FIELD(objective, s32 *, COLLECT_SOME_ITEMS_OBJ_CHECK_LISTENER) = register_event_listener(COLLECT_SOME_ITEMS_EVT_CHECK, &collect_some_items_objective_event_callback, objective, &collect_some_items_obj_list_template, COLLECT_SOME_ITEMS_REG_CHECK_LINE);
    }
    if (M2C_FIELD(objective, s32 *, COLLECT_SOME_ITEMS_OBJ_MENU_ENTRY) == 0) {
        M2C_FIELD(objective, s32 *, COLLECT_SOME_ITEMS_OBJ_MENU_ENTRY) = create_menu_entry(GetTextBuffer(), COLLECT_SOME_ITEMS_MENU_EVT, &collect_some_items_objective_event_callback, objective, &collect_some_items_obj_list_template, COLLECT_SOME_ITEMS_REG_MENU_LINE);
    }
}

#pragma thumb on
void collect_some_items_objective_release_handles(void *objective) {
    void ref_handle_mark_release(void *);
    void collect_some_items_objective_release_check_listener(void *);

    /* Releases the collect-some-items objective's cached kind-15 menu-entry and
     * kind-60 check-listener handles: mark the menu-entry slot (+28) for release
     * and clear it, then delegate the listener slot (+24) to its helper.
     * NOTE (same execution): func_02046128 (collect-marked-items),
     * create_units_objective_release_handles and
     * destroy_units_objective_release_handles run this same mark-release-and-clear
     * skeleton at their own handle offsets with their own delegate helpers. */
    if (M2C_FIELD(objective, s32 *, COLLECT_SOME_ITEMS_OBJ_MENU_ENTRY) != 0) {
        ref_handle_mark_release(objective + COLLECT_SOME_ITEMS_OBJ_MENU_ENTRY);
        M2C_FIELD(objective, s32 *, COLLECT_SOME_ITEMS_OBJ_MENU_ENTRY) = 0;
    }
    collect_some_items_objective_release_check_listener(objective);
}

#pragma thumb on
/* Handles collect-some-items objective menu events: kind 15 releases the cached
 * listener/menu handles; kind 60 decrements the remaining-item count and signals
 * completion when it reaches zero, unless already signalled.
 * NOTE (same execution): the countdown shares the decrement/signal skeleton of
 * create_units_objective_count_down and destroy_units_objective_count_down (different
 * progress offsets and signal callees), and the dispatch skeleton of the other
 * objectives' event callbacks (different kinds/callees). No byte-identical twin. */
void collect_some_items_objective_event_callback(void *objective, void *event) {
    void collect_some_items_objective_release_on_menu_event(void *, void *);
    void objective_signal_finished(void *);
    s32 eventKind;

    eventKind = M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET);
    switch (eventKind) {
    case COLLECT_SOME_ITEMS_MENU_EVT:
        collect_some_items_objective_release_on_menu_event(objective, event);
        return;
    case COLLECT_SOME_ITEMS_EVT_CHECK:
        if (M2C_FIELD(objective, u8 *, OBJECTIVE_COMPLETE_FLAG) == 0) {
            M2C_FIELD(objective, u8 *, COLLECT_SOME_ITEMS_OBJ_PROGRESS) = (u8)(M2C_FIELD(objective, u8 *, COLLECT_SOME_ITEMS_OBJ_PROGRESS) - 1);
            if (M2C_FIELD(objective, u8 *, COLLECT_SOME_ITEMS_OBJ_PROGRESS) == 0) {
                objective_signal_finished(objective);
            }
        }
        return;
    }
}

#pragma thumb on
void collect_some_items_objective_release_check_listener(void *objective) {
    M2C_UNK ref_handle_mark_release_value();

    /* Releases the cached event-60 check-listener handle when one is installed, then clears
     * its slot on the objective so it cannot be released twice. The handle value stays in r0
     * from the field test when ref_handle_mark_release_value() is called with no explicit arg.
     * NOTE (same execution): this is the byte-identical twin of
     * collect_marked_items_objective_release_check_listener (and shares the shape with the
     * other objective release-check listeners), differing only in the field constant. */
    if (M2C_FIELD(objective, s32 *, COLLECT_SOME_ITEMS_OBJ_CHECK_LISTENER) != 0) {
        ref_handle_mark_release_value();
        M2C_FIELD(objective, s32 *, COLLECT_SOME_ITEMS_OBJ_CHECK_LISTENER) = 0;
    }
}
/* On a kind-15 menu-event close with no command word, release the collect-some-items
 * objective's cached check-listener handle by delegating to its listener helper.
 * NOTE (same execution): byte-identical to collect_marked_items_objective_release_on_menu_event,
 * collect_marked_units_objective_release_listener, create_units_objective_release_on_menu_event
 * and func_02046f44 in this file, and to the world-view cleanup handlers elsewhere;
 * only the callee differs. */
void collect_some_items_objective_release_on_menu_event(void *objective, void *event) {
    void collect_some_items_objective_release_check_listener(void *);

    if (M2C_FIELD(event, s32 *, MENU_EVT_COMMAND) == 0) {
        collect_some_items_objective_release_check_listener(objective);
    }
}

void collect_some_items_objective_slot_03(s8 *objective) {
    s32 bitstream_write_u8(s8 *);

    /* SaveState vtable slot 03: serialise the collect-some-items objective's
     * remaining-item count (COLLECT_SOME_ITEMS_OBJ_PROGRESS) to the save bitstream
     * with a one-byte write. NOTE (same execution): byte-identical to
     * collect_marked_items_objective_slot_03 and collect_marked_units_objective_slot_03;
     * their slot_04 counterparts are the inverse one-byte reads of the same field. */
    bitstream_write_u8(objective + COLLECT_SOME_ITEMS_OBJ_PROGRESS);
}

void collect_some_items_objective_slot_04(s32 objective) {
    /* SaveState vtable slot 04: restore the collect-some-items objective's floor slot
     * id (OBJECTIVE_SLOT_ID) from the bitstream with a one-byte read, the inverse of
     * slot_03's bitstream_write_u8. NOTE (same execution): byte-identical to
     * collect_marked_items_objective_slot_04 and collect_marked_units_objective_slot_04. */
    bitstream_read_u8(objective + OBJECTIVE_SLOT_ID);
}

/* func_020467e0: best attempt has the SAME EXECUTION as the original (99.9%,
   6 operand diffs). The target addresses the Pair-byte copies as
   `add r0, sp, #8` + offsets {2,3}/{0,1}; this build uses `add r0, sp, #4`
   + offsets {6,7}/{4,5}. The effective addresses (sp+10/11, sp+8/9) and the
   j slot (sp+4) are identical; only the base-immediate choice differs. */
void *func_020467e0(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u8 arg5, u8 arg6) {
 M2C_UNK objective_base_init(void *, M2C_UNK, M2C_UNK, M2C_UNK);
 u8 *func_02087634(void);
 s32 array_item_ref_init(void *,s32);
 s32 inventory_collect_player_refs(s32,void *);
 void *get_other_team_state(s32);
 s32 func_020ec5a8(void *,s32);
 void collect_units_of_kind(void *,s32,void *);
 M2C_UNK func_020eec98(void *, M2C_UNK *, M2C_UNK, M2C_UNK);
 void team_collect_units_of_category(s32,s32,void *);
 void func_020eed0c(void *);
 s32 func_0208727c(u16 *);
 void create_units_objective_signal_finished();
 void create_units_objective_register_listeners(void *);
 s32 func_020ec728(void *);
 s32 func_020ed71c(void *);
 extern M2C_UNK data_02148260;
 extern s32 g_item_ref_list;
 extern M2C_UNK create_units_obj_list_template;
 u8 list[24]; u8 units[24]; u8 table[36]; volatile Pair pairs[2];
 s32 i; s32 offset; s32 kind; s32 found; volatile s32 j; s32 offset2; void *owner; void *obj; s32 test; void *type; u32 count; u8 full; s32 next; s32 limit;
 objective_base_init(arg0,1,arg2,arg1);
 M2C_FIELD(arg0,void **,0)=&data_02148260;
 M2C_FIELD(arg0,s32 *,24)=0; M2C_FIELD(arg0,s32 *,28)=0; M2C_FIELD(arg0,s32 *,32)=0;
 M2C_FIELD(arg0,s32 *,36)=arg4; M2C_FIELD(arg0,u8 *,40)=arg5;
 M2C_FIELD(arg0,u8 *,41)=*func_02087634();
 array_item_ref_init(list,1); inventory_collect_player_refs(g_item_ref_list,list);
 if(arg3<M2C_FIELD(list,s32 *,8)) M2C_FIELD(arg0,u8 *,41)=M2C_FIELD(list,u8 **,4)[arg3];
 owner=get_other_team_state((s32)((u8 *)arg0+41));
 if(owner && arg6) {
 func_020ec5a8(units,1);
 kind=M2C_FIELD(arg0,s32 *,36);
 if((u32)(kind-20)<=2) kind=6;
 collect_units_of_kind(owner,kind,units);
 count=(u8)M2C_FIELD(units,s32 *,8);
 if(kind==6) {
 func_020eec98(table,&create_units_obj_list_template,72,1);
 team_collect_units_of_category((s32)owner,kind,table);
 type=M2C_FIELD(table,void ***,4)[M2C_FIELD(arg0,s32 *,36)-20];
 count=0;
 i=0;
 if(M2C_FIELD(units,s32 *,8)>0) {
 offset=0;
 do {
 pairs[1]=*(Pair *)(M2C_FIELD(units,u8 **,4)+offset);
 obj=(void *)func_0208727c((u16 *)&pairs[1]);
 if(obj && type==M2C_FIELD(obj,void **,352)) count=(u8)(count+1);
 i++; offset+=2;
 }while(i<M2C_FIELD(units,s32 *,8)); }
 func_020eed0c(table);
 }else{
 found=0; full=0; j=0;
 if(M2C_FIELD(units,s32 *,8)>0) {
 offset2=0; do {
 pairs[0]=*(Pair *)(M2C_FIELD(units,u8 **,4)+offset2);
 obj=(void *)func_0208727c((u16 *)&pairs[0]);
 if(obj) {
 switch(M2C_FIELD(M2C_FIELD(M2C_FIELD(obj,void **,352),void **,8),u8 *,92)) {
 case 7:case 8:case 9:case 10:case 11:case 12:case 13:case 14:case 15:case 16:case 17:case 18:case 19: test=1;break;
 case 0:case 1:case 2:case 3:case 4:case 5:case 6: default:test=0;break;
 }
 if(test) { if(!found)found=1; if(M2C_FIELD(obj,u8 *,558)==100)full++; }
 }
 next=j; limit=*(volatile s32 *)(units+8); next++;offset2+=2; j=next;
 }while(next<limit); }
 if(found) count=full;
 }
 if(count>=M2C_FIELD(arg0,u8 *,40)) {M2C_FIELD(arg0,u8 *,40)=0;create_units_objective_signal_finished(arg0);}
 else M2C_FIELD(arg0,u8 *,40)-=count;
 func_020ec728(units);
 }
 create_units_objective_register_listeners(arg0);func_020ed71c(list);return arg0;
}

void *create_units_objective_slot_00(void *objective) {
    void create_units_objective_release_handles(void *);
    M2C_UNK objective_base_post_destroy_noop(void *);
    extern M2C_UNK create_units_objective_vtable;

    /* Plain destructor (vtable slot 00) for a create-units objective: reinstall the
     * class vtable at +0, release the cached listener/menu handles, run the empty
     * objective-base slot and return the object without freeing it. NOTE (same
     * execution): create_units_objective_delete is the deleting-destructor twin that
     * adds effect_free; collect_marked_items_objective_slot_00 and the other
     * objectives' slot_00 functions share this vtable/release/noop skeleton. */
    M2C_FIELD(objective, M2C_UNK **, OBJECTIVE_VTABLE_FIELD) = &create_units_objective_vtable;
    create_units_objective_release_handles(objective);
    objective_base_post_destroy_noop(objective);
    return objective;
}

/* Deleting destructor for a create-units objective: reinstall its vtable, release
 * the cached listener/menu handles, call the objective base slot and free the
 * effect, returning the same pointer. NOTE (same execution):
 * create_units_objective_slot_00 is this walk without the effect_free, and every
 * other objective's slot_01 destructor shares the vtable/release/free skeleton
 * with different helpers. */
void *create_units_objective_delete(void *objective) {
    void create_units_objective_release_handles(void *);
    M2C_UNK objective_base_post_destroy_noop(void *);
    M2C_UNK effect_free(void *);
    extern M2C_UNK create_units_objective_vtable;

    M2C_FIELD(objective, M2C_UNK **, OBJECTIVE_VTABLE_FIELD) = &create_units_objective_vtable;
    create_units_objective_release_handles(objective);
    objective_base_post_destroy_noop(objective);
    effect_free(objective);
    return objective;
}

void create_units_objective_register_listeners(void *objective) {
    extern M2C_UNK create_units_obj_list_template;
    extern M2C_UNK create_units_objective_event_callback;

    /* Lazily install the create-units objective's event listeners and menu entry:
     * the tile-order and unit-click listeners check the selected unit through
     * create_units_objective_event_callback, and the kind-15 menu entry shares
     * that callback. NOTE (same execution): the listener/menu skeleton matches
     * destroy_units_objective_register_listeners and collect_marked_items_objective_register_listeners's setup; only
     * the event kinds, line tags and callback differ, so none is byte-identical. */
    if (M2C_FIELD(objective, s32 *, CREATE_UNITS_OBJ_TILE_ORDER_LISTENER) == 0) {
        M2C_FIELD(objective, s32 *, CREATE_UNITS_OBJ_TILE_ORDER_LISTENER) = register_event_listener(CREATE_UNITS_EVT_TILE_ORDER, &create_units_objective_event_callback, objective, &create_units_obj_list_template, CREATE_UNITS_REG_TILE_ORDER_LINE);
    }
    if (M2C_FIELD(objective, s32 *, CREATE_UNITS_OBJ_UNIT_CLICK_LISTENER) == 0) {
        M2C_FIELD(objective, s32 *, CREATE_UNITS_OBJ_UNIT_CLICK_LISTENER) = register_event_listener(CREATE_UNITS_EVT_UNIT_CLICK, &create_units_objective_event_callback, objective, &create_units_obj_list_template, CREATE_UNITS_REG_UNIT_CLICK_LINE);
    }
    if (M2C_FIELD(objective, s32 *, CREATE_UNITS_OBJ_MENU_ENTRY) == 0) {
        M2C_FIELD(objective, s32 *, CREATE_UNITS_OBJ_MENU_ENTRY) = create_menu_entry(GetTextBuffer(), CREATE_UNITS_MENU_EVT, &create_units_objective_event_callback, objective, &create_units_obj_list_template, CREATE_UNITS_REG_MENU_LINE);
    }
}

#pragma thumb on
/* Releases a create-units objective's cached handles: if its kind-15 menu-entry
 * handle is set, mark it for release and clear the slot, then release the two
 * cached event listeners. SAME EXECUTION: retrieve_marked_units_objective_release_handles
 * and destroy_units_objective_release_handles run the same cached-handle teardown
 * with their own field offsets and listener-list callee. */
void create_units_objective_release_handles(void *objective) {
    void ref_handle_mark_release(void *);
    void create_units_objective_release_listeners(void *);

    if (M2C_FIELD(objective, s32 *, CREATE_UNITS_OBJ_MENU_ENTRY) != 0) {
        ref_handle_mark_release(objective + CREATE_UNITS_OBJ_MENU_ENTRY);
        M2C_FIELD(objective, s32 *, CREATE_UNITS_OBJ_MENU_ENTRY) = 0;
    }
    create_units_objective_release_listeners(objective);
}

#pragma thumb on
/* Handles the create-units objective's menu and board events. A kind-15 menu
 * event releases the cached listeners when none were installed; the tile-order
 * (45) and unit-click (43) events resolve the selected unit at the event's
 * queried position and offer it to the objective's unit check.
 * NOTE (same execution): the 45 and 43 branches run the same code (two copies
 * in the original), and this listener/menu callback skeleton is shared with the
 * collect/destroy objectives' callbacks - only the event kinds and per-event
 * action differ, so there is no byte-identical twin. */
void create_units_objective_event_callback(void *objective, void *event) {
    void create_units_objective_release_on_menu_event(M2C_UNK, void *);
    void create_units_objective_check_unit(void *, void *);
    s32 get_selected_unit(u16 *);
    s32 eventKind;

    eventKind = M2C_FIELD(event, s32 *, 12);
    switch (eventKind) {
    case CREATE_UNITS_MENU_EVT:
        create_units_objective_release_on_menu_event(objective, event);
        return;
    case CREATE_UNITS_EVT_TILE_ORDER:
        if (M2C_FIELD(objective, u8 *, 16) == 0 && (event = (void *)get_selected_unit((u16 *)((u8 *)event + 26))) != 0) {
            create_units_objective_check_unit(objective, event);
        }
        return;
    case CREATE_UNITS_EVT_UNIT_CLICK:
        if (M2C_FIELD(objective, u8 *, 16) == 0 && (event = (void *)get_selected_unit((u16 *)((u8 *)event + 26))) != 0) {
            create_units_objective_check_unit(objective, event);
        }
        return;
    }
}

#pragma thumb on
/* Releases the two cached event-listener handles on a create-units objective:
 * the tile-order and unit-click listeners are marked for release and cleared.
 * The separate kind-15 menu-entry handle is released by create_units_objective_release_handles.
 * NOTE (same execution): this two-handle release skeleton is shared with
 * world_view_top_screen_release_menu_handles (same code, different field
 * offsets), release_cached_event_listeners and item_detail_view_clear_widgets. */
void create_units_objective_release_listeners(void *objective) {
    M2C_UNK ref_handle_mark_release_value();
    if (M2C_FIELD(objective, s32 *, CREATE_UNITS_OBJ_TILE_ORDER_LISTENER) != 0) {
        ref_handle_mark_release_value();
        M2C_FIELD(objective, s32 *, CREATE_UNITS_OBJ_TILE_ORDER_LISTENER) = 0;
    }
    if (M2C_FIELD(objective, s32 *, CREATE_UNITS_OBJ_UNIT_CLICK_LISTENER) != 0) {
        ref_handle_mark_release_value();
        M2C_FIELD(objective, s32 *, CREATE_UNITS_OBJ_UNIT_CLICK_LISTENER) = 0;
    }
}
/* On a kind-15 menu-event close with no command word (MENU_EVT_COMMAND == 0), release the
 * create-units objective's cached tile-order and unit-click listener handles by delegating
 * to create_units_objective_release_listeners.
 * NOTE (same execution): byte-identical in shape to
 * collect_marked_items_objective_release_on_menu_event, collect_some_items_objective_release_on_menu_event,
 * destroy_units_objective_release_on_menu_event, protect_marked_units_objective_release_on_menu_event,
 * repair_marked_units_objective_release_on_menu_event and retrieve_marked_units_objective_release_on_menu_event
 * (only the release callee differs), and to the generic kind-15 cleanup handlers
 * world_view_selection_cleanup_handler / world_view_top_screen_cleanup_handler / world_view_screen_cleanup_handler. */
void create_units_objective_release_on_menu_event(M2C_UNK objective, void *event) {
    if (M2C_FIELD(event, s32 *, MENU_EVT_COMMAND) == 0) {
        create_units_objective_release_listeners(objective);
    }
}

/* Checks a clicked unit against a create-units objective: its team ref must be
 * the objective's required team, and its unit category must match the requested
 * kind (or, for the buildable selectors 20..22, be the nth buildable unit type on
 * the opposing team). A match counts the objective's remaining-units down.
 * SAME EXECUTION: no byte-identical twin; the buildable-selector branch mirrors
 * func_020467e0's kind-20 handling. */
void create_units_objective_check_unit(void *objective, void *unit) {
    void create_units_objective_count_down(void *);
    void team_collect_units_of_category(s32, s32, void *);
    void *get_other_team_state(s32);
    M2C_UNK gfx_list_init(void *, M2C_UNK *, M2C_UNK, M2C_UNK);
    void ptr_array_slot_00(void *);
    extern M2C_UNK create_units_obj_list_template;
    u8 unitList[36];
    void *otherTeam;
    s32 listedUnit;

    if (M2C_FIELD(unit, u8 *, SIM_ENT_TEAM_REF) == M2C_FIELD(objective, u8 *, CREATE_UNITS_OBJ_TEAM_REF)) {
        switch (M2C_FIELD(objective, u32 *, CREATE_UNITS_OBJ_KIND)) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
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
            if (M2C_FIELD(objective, u32 *, CREATE_UNITS_OBJ_KIND) == M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY)) {
                create_units_objective_count_down(objective);
            }
            break;
        case 20:
        case 21:
        case 22:
            if (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY) == CREATE_UNITS_CAT_BUILDABLE) {
                otherTeam = get_other_team_state((s32)objective + CREATE_UNITS_OBJ_TEAM_REF);
                if (otherTeam != NULL) {
                    gfx_list_init(unitList, &create_units_obj_list_template, 283, 1);
                    team_collect_units_of_category((s32)otherTeam, M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY), unitList);
                    listedUnit = ((s32 *)M2C_FIELD(unitList, s32 *, 4))[M2C_FIELD(objective, u32 *, CREATE_UNITS_OBJ_KIND) - CREATE_UNITS_KIND_BUILDABLE_BASE];
                    if (listedUnit == M2C_FIELD(unit, s32 *, SIM_ENT_UNIT_INFO)) {
                        create_units_objective_count_down(objective);
                    }
                    ptr_array_slot_00(unitList);
                }
            }
            break;
        }
    }
}

#pragma thumb on
/* Count one created unit toward a create-units objective: decrement the remaining-unit
 * byte (CREATE_UNITS_OBJ_PROGRESS) and, when it reaches zero, signal completion through
 * the objective's completion wrapper. NOTE (same execution): this decrement/signal
 * skeleton is shared with destroy_units_objective_count_down (progress byte at +36) and
 * the countdown in collect_some_items_objective_event_callback; none is byte-identical. */
void create_units_objective_count_down(void *objective) {
    void create_units_objective_signal_finished();
    u8 *progress;
    progress = (u8 *)objective + CREATE_UNITS_OBJ_PROGRESS;
    if (*(volatile u8 *)progress != 0) {
        progress = (u8 *)objective + CREATE_UNITS_OBJ_PROGRESS;
        *(volatile u8 *)progress = *(volatile u8 *)progress - 1;
        progress = (u8 *)objective + CREATE_UNITS_OBJ_PROGRESS;
        if (*(volatile u8 *)progress == 0) {
            ((void (*)(void *))create_units_objective_signal_finished)(objective);
        }
    }
}
#pragma thumb on
/* Completion thunk for a create-units objective: forward the objective to the
 * shared objective_signal_finished handler.
 * NOTE (same execution): destroy_units_objective_signal_finished is the identical
 * pass-through thunk for destroy-units objectives; both are one tail call. */
void create_units_objective_signal_finished(void *objective) {
    void objective_signal_finished(void *);
    objective_signal_finished(objective);
}
/* Saves the create-units objective's state to the bitstream: writes the requested
 * unit kind (+36), the remaining unit count (+40) and the required team ref (+41),
 * bailing out if either of the first two writes fails. NOTE (same execution):
 * destroy_units_objective_slot_03 uses this same write-then-guard shape with the
 * destroy-units field offsets (32/36/37) in place of 36/40/41. */
void create_units_objective_slot_03(void *objective) {
    M2C_UNK bitstream_write_u8_into_byte(void *);
    s32 bitstream_write_u8(s8 *);
    s8 kind;

    kind = (s8)M2C_FIELD(objective, s32 *, CREATE_UNITS_OBJ_KIND);
    if ((bitstream_write_u8(&kind) == 0) && (bitstream_write_u8(objective + CREATE_UNITS_OBJ_PROGRESS) == 0)) {
        bitstream_write_u8_into_byte(objective + CREATE_UNITS_OBJ_TEAM_REF);
    }
}

/* Deserialize a create-units objective save slot: read the requested unit kind into
   a stack byte first, store it in the u32 at +36, then read the remaining-unit count
   and required team ref bytes, stopping at the first read failure.
   NOTE (same execution): create_units_objective_slot_03 (the write twin) and
   destroy_units_objective_slot_04 run this same fail-fast three-read sequence over
   different objective fields, as do the other slot_NN record loaders. */
void create_units_objective_slot_04(void *objective) {
    M2C_UNK bitstream_read_u8_into_byte(void *);
    s32 bitstream_read_u8(u8 *);
    u8 kindByte;

    if (bitstream_read_u8(&kindByte) == 0) {
        M2C_FIELD(objective, s32 *, CREATE_UNITS_OBJ_KIND) = (s32)kindByte;
        if (bitstream_read_u8(objective + CREATE_UNITS_OBJ_PROGRESS) == 0) {
            bitstream_read_u8_into_byte(objective + CREATE_UNITS_OBJ_TEAM_REF);
        }
    }
}

#pragma thumb on
void *destroy_marked_units_objective_construct(void *objective, M2C_UNK scriptId, M2C_UNK baseParam, s8 slotId, s32 targetType) {
    void destroy_marked_units_objective_register_listeners(void *);
    M2C_UNK objective_base_init(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK destroy_marked_units_objective_vtable;

    /* Construct a destroy-marked-units objective: init the common base with kind 0,
     * install this vtable, clear the cached listener/menu handles, store the floor
     * slot id and target unit category, then register the listeners.
     * NOTE (same execution): collect_marked_units_objective_construct,
     * retrieve_marked_units_objective_construct, repair_marked_units_objective_construct
     * and protect_marked_units_objective_construct run the same skeleton with a
     * different kind/vtable. */
    objective_base_init(objective, DESTROY_MARKED_UNITS_OBJECTIVE_KIND, baseParam, scriptId);
    M2C_FIELD(objective, M2C_UNK **, DESTROY_MARKED_UNITS_OBJ_VTABLE_FIELD) = &destroy_marked_units_objective_vtable;
    M2C_FIELD(objective, s32 *, DESTROY_MARKED_UNITS_OBJ_LISTENER) = 0;
    M2C_FIELD(objective, s32 *, DESTROY_MARKED_UNITS_OBJ_MENU_ENTRY) = 0;
    M2C_FIELD(objective, s8 *, OBJECTIVE_SLOT_ID) = slotId;
    M2C_FIELD(objective, s32 *, DESTROY_MARKED_UNITS_OBJ_TYPE) = targetType;
    destroy_marked_units_objective_register_listeners(objective);
    return objective;
}

void *destroy_marked_units_objective_slot_00(void *objective) {
    M2C_UNK destroy_marked_units_objective_cleanup(void *);
    M2C_UNK objective_base_post_destroy_noop(void *);
    extern M2C_UNK destroy_marked_units_objective_vtable;

    /* Non-deleting destructor (vtable slot 00) for the destroy-marked-units objective:
     * reinstall the class vtable at +0, release the cached menu/listener handles and run
     * the empty objective-base slot, then return the object (no effect_free here).
     * NOTE (same execution): collect_marked_items_objective_slot_00,
     * collect_marked_units_objective_slot_00, collect_some_items_objective_slot_00 and
     * destroy_units_objective_slot_00 run this same skeleton with their own vtable and
     * cleanup helper. */
    M2C_FIELD(objective, M2C_UNK **, DESTROY_MARKED_UNITS_OBJ_VTABLE_FIELD) = &destroy_marked_units_objective_vtable;
    destroy_marked_units_objective_cleanup(objective);
    objective_base_post_destroy_noop(objective);
    return objective;
}

/* Vtable destructor (slot 1) for the destroy-marked-units objective: reinstalls
 * its vtable, releases the marked-unit handle and event listener, runs the base
 * no-op slot and frees the objective. Same execution as
 * retrieve_marked_units_objective_slot_01 and repair_marked_units_objective_slot_01,
 * which share this cleanup-and-free skeleton. */
void *destroy_marked_units_objective_slot_01(void *objective) {
    M2C_UNK destroy_marked_units_objective_cleanup(void *);
    M2C_UNK objective_base_post_destroy_noop(void *);
    M2C_UNK effect_free(void *);
    extern M2C_UNK destroy_marked_units_objective_vtable;

    M2C_FIELD(objective, M2C_UNK **, DESTROY_MARKED_UNITS_OBJ_VTABLE_FIELD) = &destroy_marked_units_objective_vtable;
    destroy_marked_units_objective_cleanup(objective);
    objective_base_post_destroy_noop(objective);
    effect_free(objective);
    return objective;
}

void destroy_marked_units_objective_register_listeners(void *objective) {
    extern M2C_UNK destroy_marked_units_obj_list_template;
    extern M2C_UNK destroy_marked_units_objective_event_callback;

    /* Lazily installs the event-51 listener and kind-15 menu entry for the
     * destroy-marked-units objective, caching both handles on the objective for
     * teardown. NOTE (same execution): none is byte-identical - the two-if skeleton
     * is shared with destroy_units_objective_register_listeners and the other
     * objective helpers, but their callbacks, event kinds and line tags differ. */
    if (M2C_FIELD(objective, s32 *, DESTROY_MARKED_UNITS_OBJ_LISTENER) == 0) {
        M2C_FIELD(objective, s32 *, DESTROY_MARKED_UNITS_OBJ_LISTENER) = register_event_listener(DESTROY_MARKED_UNITS_EVT, &destroy_marked_units_objective_event_callback, objective, &destroy_marked_units_obj_list_template, DESTROY_MARKED_UNITS_REG_LISTENER_LINE);
    }
    if (M2C_FIELD(objective, s32 *, DESTROY_MARKED_UNITS_OBJ_MENU_ENTRY) == 0) {
        M2C_FIELD(objective, s32 *, DESTROY_MARKED_UNITS_OBJ_MENU_ENTRY) = create_menu_entry(GetTextBuffer(), DESTROY_MARKED_UNITS_MENU_EVT, &destroy_marked_units_objective_event_callback, objective, &destroy_marked_units_obj_list_template, DESTROY_MARKED_UNITS_REG_MENU_LINE);
    }
}

#pragma thumb on
/* Objective destructor helper: release the cached menu-entry ref handle at +28,
 * clear its slot, then release the cached event-listener handle at +24.
 * NOTE (same execution): retrieve_marked_units_objective_release_handles,
 * func_020477e0, protect_marked_units_objective_release_handles and destroy_units_objective_release_handles
 * release and clear the same +28 handle, then release the same +24 handle; only
 * the listener-release callee differs. */
M2C_UNK destroy_marked_units_objective_cleanup(void *objective) {
    void ref_handle_mark_release(void *);
    void destroy_marked_units_objective_release_listener(M2C_UNK);

    if (M2C_FIELD(objective, s32 *, DESTROY_MARKED_UNITS_OBJ_MENU_ENTRY) != 0) {
        ref_handle_mark_release(objective + DESTROY_MARKED_UNITS_OBJ_MENU_ENTRY);
        M2C_FIELD(objective, s32 *, DESTROY_MARKED_UNITS_OBJ_MENU_ENTRY) = 0;
    }
    destroy_marked_units_objective_release_listener(objective);
}

void destroy_marked_units_objective_check_all_destroyed(void *objective) {
    void *get_slot_element_list(s32, u8);
    void *slot_element_get_pos_list(s32);
    s32 get_selectable_unit_at_queried_pos(u16 *);
    void objective_signal_finished(void *);
    extern s32 g_current_floor;
    void *slotElements;
    void *markedPositions;
    s32 elementIndex;
    s32 positionIndex;

    /* Type-20 destroy-marked-units objective check: walks the floor slot's marked board
     * tiles and returns without finishing as soon as any selectable unit still stands on
     * one of them; only when every marked tile is empty does it signal completion.
     * NOTE (same execution): no byte-identical twin - the slot/element/position-list walk
     * is shared with destroy_marked_units_objective_check_complete,
     * collect_marked_items_objective_check_complete, destroy_marked_units_objective_mark_unit
     * and protect_marked_units_objective_check,
     * but the terminal per-unit test differs in each. */
    slotElements = get_slot_element_list(g_current_floor, M2C_FIELD(objective, u8 *, OBJECTIVE_SLOT_ID));
    for (elementIndex = 0; elementIndex < M2C_FIELD(slotElements, s32 *, SLOT_ELEMENT_COUNT); elementIndex++) {
        markedPositions = slot_element_get_pos_list(M2C_FIELD(slotElements, s32 **, SLOT_ELEMENT_ARRAY)[elementIndex]);
        for (positionIndex = 0; positionIndex < M2C_FIELD(markedPositions, s32 *, POS_LIST_COUNT); positionIndex++) {
            if (get_selectable_unit_at_queried_pos(M2C_FIELD(markedPositions, u16 **, POS_LIST_ENTRIES) + positionIndex) != 0) {
                return;
            }
        }
    }
    objective_signal_finished(objective);
}

/* Routes the destroy-marked-units objective's events: the kind-15 menu event
 * releases the objective's cached listener, while the kind-51 query event
 * re-checks the marked units (every marked tile for type 20, otherwise the
 * queried position) and signals completion once none remain. An objective that
 * has already signalled ignores both events.
 * NOTE (same execution): no byte-identical twin - the menu/query dispatch shape
 * is shared with create_units_objective_event_callback and the other objective
 * callbacks in this file, which differ only in their per-event helpers. */
void destroy_marked_units_objective_event_callback(void *objective, void *event) {
    void destroy_marked_units_objective_check_all_destroyed(void *);
    s32 destroy_marked_units_objective_check(void *, Pair);
    void destroy_marked_units_objective_release_on_menu_event(int, void *);
    void objective_signal_finished(void *);
    s32 eventKind;

    eventKind = M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET);
    switch (eventKind) {
    case DESTROY_MARKED_UNITS_MENU_EVT:
        destroy_marked_units_objective_release_on_menu_event((int)objective, event);
        return;
    case DESTROY_MARKED_UNITS_EVT:
        if (M2C_FIELD(objective, u8 *, OBJECTIVE_COMPLETE_FLAG) == 0) {
            if (M2C_FIELD(objective, s32 *, DESTROY_MARKED_UNITS_OBJ_TYPE) == DESTROY_MARKED_UNITS_TYPE_ALL) {
                destroy_marked_units_objective_check_all_destroyed(objective);
                return;
            }
            if (destroy_marked_units_objective_check(objective, *(Pair *)((u8 *)event + 24)) != 0) {
                objective_signal_finished(objective);
            }
        }
        return;
    }
}

s32 destroy_marked_units_objective_check(void *objective, Pair queriedPos) {
    void *get_entity_at_queried_pos(void *);
    s32 get_selectable_unit_at_queried_pos(u16 *);
    void *get_slot_element_list(s32, u8);
    s32 slot_element_get_board_pos(s32);
    void copy_byte_board_pos(void *, s32);
    void pos_list_init(void *, s32);
    void make_global_pos_query(void *, void *);
    u8 *get_query_param_pair(void);
    void find_matching_positions(s32, void *, void *, u8 *);
    s32 pos_list_count(void *);
    void *pos_list_get_ref(void *, s32);
    void stack_array_entity_ref_slot_00(void *);
    extern s32 g_current_floor;
    extern s32 g_field_manager;
    u8 matchList[64], queryBox[12], boardPos[8];
    void *elementList, *entity;
    s32 i, j, offset, fieldManager, targetType, entityType;

    /* Objective callback: returns 1 only when no selectable unit of the target
     * type remains at the floor's marked positions, 0 otherwise. Type 20 is a
     * special case handled by destroy_marked_units_objective_check_all_destroyed instead. No other function has
     * identical execution to this one. */
    entity = get_entity_at_queried_pos(&queriedPos);
    if (!entity)
        return 0;
    entityType = M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, 352), void **, 8), volatile u8 *, 92);
    targetType = M2C_FIELD(objective, volatile s32 *, 36);
    if (entityType != targetType)
        return 0;
    if (targetType != 20) {
        elementList = get_slot_element_list(g_current_floor, M2C_FIELD(objective, u8 *, 32));
        i = 0;
        if (M2C_FIELD(elementList, s32 *, 8) > 0) {
            offset = 0;
            do {
                copy_byte_board_pos(boardPos, slot_element_get_board_pos(*(s32 *)((u8 *)M2C_FIELD(elementList, void **, 4) + offset)));
                pos_list_init(matchList, 1);
                fieldManager = g_field_manager;
                make_global_pos_query(queryBox, boardPos);
                find_matching_positions(fieldManager, matchList, queryBox, get_query_param_pair());
                j = 0;
                if (pos_list_count(matchList) > 0) {
                    do {
                        entity = (void *)get_selectable_unit_at_queried_pos(pos_list_get_ref(matchList, j));
                        if (entity) {
                            entityType = M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, 352), void **, 8), volatile u8 *, 92);
                            if (M2C_FIELD(objective, volatile s32 *, 36) == entityType) {
                                stack_array_entity_ref_slot_00(matchList);
                                return 0;
                            }
                        }
                        j++;
                    } while (j < pos_list_count(matchList));
                }
                stack_array_entity_ref_slot_00(matchList);
                offset += 4;
                i++;
            } while (i < M2C_FIELD(elementList, s32 *, 8));
        }
        return 1;
    }
    return 0;
}

#pragma thumb on
void destroy_marked_units_objective_release_listener(M2C_UNK objective) {
    M2C_UNK ref_handle_mark_release_value();

    /* Releases the cached event-51 listener handle when one is installed, then clears
     * its slot on the objective so it cannot be released twice. The handle value stays in r0
     * from the field test when ref_handle_mark_release_value() is called with no explicit arg.
     * NOTE (same execution): this load-compare-release-clear shape is shared by the other
     * objective release-check listeners (e.g. collect_marked_items_objective_release_check_listener
     * and collect_some_items_objective's), differing only in the field offset and release helper. */
    if (M2C_FIELD(objective, s32 *, DESTROY_MARKED_UNITS_OBJ_LISTENER) != 0) {
        ref_handle_mark_release_value();
        M2C_FIELD(objective, s32 *, DESTROY_MARKED_UNITS_OBJ_LISTENER) = 0;
    }
}
void destroy_marked_units_objective_release_on_menu_event(M2C_UNK objective, void *menuEvent) {
    void destroy_marked_units_objective_release_listener(M2C_UNK);

    /* Releases the destroy-marked-units objective's cached event-51 listener when a
     * kind-15 menu close event arrives with no command selection (its +24 command
     * word is zero); the handle itself is released by
     * destroy_marked_units_objective_release_listener.
     * NOTE (same execution): collect_marked_items_objective_release_on_menu_event,
     * collect_some_items_objective_release_on_menu_event,
     * create_units_objective_release_on_menu_event, destroy_units_objective_release_on_menu_event,
     * protect_marked_units_objective_release_on_menu_event,
     * repair_marked_units_objective_release_on_menu_event and
     * retrieve_marked_units_objective_release_on_menu_event run this same
     * load-test-call skeleton with their own release helper. */
    if (M2C_FIELD(menuEvent, s32 *, MENU_EVT_COMMAND) == 0) {
        destroy_marked_units_objective_release_listener(objective);
    }
}

void destroy_marked_units_objective_slot_03(s32 objective) {
    /* SaveState vtable slot 03: serialise the marked-unit objective's floor slot
     * id first, then - only if that byte wrote cleanly - its 4-byte target unit
     * type. NOTE (same execution): bitstream_write_u32_obj_type is a byte-identical
     * 4-byte writer twin of bitstream_write_u32 / bitstream_write_u32_alt /
     * bitstream_write_u32_multi_construct; this slot writer has no whole-function twin. */
    M2C_UNK bitstream_write_u32_obj_type(s32);
    if (bitstream_write_u8(objective + OBJECTIVE_SLOT_ID) == 0) {
        bitstream_write_u32_obj_type(objective + DESTROY_MARKED_UNITS_OBJ_TYPE);
    }
}

void destroy_marked_units_objective_slot_04(s32 objective) {
    M2C_UNK bitstream_read_destroy_obj_type(s32);
    /* Save-bitstream load slot for the destroy-marked-units objective: read the
     * OBJECTIVE_SLOT_ID byte and, if that transfer succeeds, read the 4-byte
     * DESTROY_MARKED_UNITS_OBJ_TYPE target-type field.
     * NOTE (same execution): the inverse writer destroy_marked_units_objective_slot_03
     * uses the identical gate-then-field shape; retrieve/repair_marked_units_objective_slot_04
     * use the same gate-then-field read pattern with a 1-byte field instead of 4. */
    if (bitstream_read_u8(objective + OBJECTIVE_SLOT_ID) == 0) {
        bitstream_read_destroy_obj_type(objective + DESTROY_MARKED_UNITS_OBJ_TYPE);
    }
}

/* Constructs a destroy-units objective effect: initialises its base and vtable,
 * registers its listeners, then resolves the player-ref index into the target
 * team/state byte at +37. No other function has identical execution to this one. */
void *destroy_units_objective_construct(void *objective, M2C_UNK arg1, M2C_UNK arg2, s32 playerRefIndex, s32 slot, u8 targetType) {
    void destroy_units_objective_register_listeners(void *);
    M2C_UNK objective_base_init(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK inventory_collect_player_refs(s32, void *);
    u8 *get_query_param_pair(void);
    M2C_UNK array_item_ref_init(void *, M2C_UNK);
    M2C_UNK array_team_ref_slot_00(void *);
    extern M2C_UNK destroy_units_objective_vtable;
    extern s32 g_item_ref_list;
    M2C_UNK sp0[6];

    objective_base_init(objective, 2, arg2, arg1);
    M2C_FIELD(objective, M2C_UNK **, 0) = &destroy_units_objective_vtable;
    M2C_FIELD(objective, s32 *, 24) = 0;
    M2C_FIELD(objective, s32 *, 28) = 0;
    M2C_FIELD(objective, s32 *, 32) = slot;
    M2C_FIELD(objective, u8 *, 36) = targetType;
    M2C_FIELD(objective, u8 *, 37) = *get_query_param_pair();
    array_item_ref_init(sp0, 1);
    inventory_collect_player_refs(g_item_ref_list, sp0);
    if (playerRefIndex < M2C_FIELD(sp0, s32 *, 8)) {
        M2C_FIELD(objective, u8 *, 37) = *(u8 *)(M2C_FIELD(sp0, u8 **, 4) + playerRefIndex);
    }
    destroy_units_objective_register_listeners(objective);
    array_team_ref_slot_00(sp0);
    return objective;
}

/* Vtable slot 00 (non-deleting destructor) of the destroy-units objective: reinstall
 * the class vtable at +0, release the cached menu/listener handles and run the empty
 * objective-base slot, then return the object (no effect_free here).
 * NOTE (same execution): collect_marked_units_objective_slot_00,
 * collect_marked_items_objective_slot_00, collect_some_items_objective_slot_00 and
 * destroy_marked_units_objective_slot_00 run this same skeleton with their own vtable
 * and cleanup helper. */
void *destroy_units_objective_slot_00(void *objective) {
    M2C_UNK destroy_units_objective_release_handles(void *);
    M2C_UNK objective_base_post_destroy_noop(void *);
    extern M2C_UNK destroy_units_objective_vtable;

    M2C_FIELD(objective, M2C_UNK **, DESTROY_UNITS_OBJ_VTABLE_FIELD) = &destroy_units_objective_vtable;
    destroy_units_objective_release_handles(objective);
    objective_base_post_destroy_noop(objective);
    return objective;
}
