/* 27 functions from 0x02084C60 to 0x02085C1C (main), found by ds-decomp. */
#include "common.h"
void sim_team_release_event_listeners(void *);
struct Pair02085460 {
    u8 a;
    u8 b;
};
/* Descriptive aliases for shared helpers whose symbols are still placeholders. */
#define sim_entity_from_ref get_other_team_state
#define inventory_reset_category_counts inventory_reset_cached_category_counts
/* Resolves the team ref to its direction effect (or falls back to the entity
 * manager) and appends the refs of units of one category to a pair vector. */
#define sim_collect_unit_refs_of_category func_0205c45c
extern M2C_UNK sim_team_vtable;
extern M2C_UNK data_0214b0b0;
extern M2C_UNK g_inventory_count_state;

/* Scripting-macro case 29: build a kind-23 positioned entity command for the single
 * selected unit and install it as its queued action; +8 records success (0) or failure (1).
 * NOTE (same execution): no byte-identical twin; unlike the loop-based macro handlers it
 * targets one unit, but it shares the selected-unit lookup and the +8 ok/fail store with
 * the other command-queueing macro cases. */
void scripting_macro_case29_queue_positioned_command_on_selected_unit(s32 unused, void *ctrl) {
    s32 s32_equal(s32, M2C_UNK);
    M2C_UNK sim_entity_set_queued_action(void *, s32, M2C_UNK *, s32);
    s32 create_positioned_entity_command_with_target(void *, s32, u8);
    s32 create_positioned_entity_command_no_target(void *);
    void *get_selected_unit(s32);
    extern M2C_UNK g_script_macro_action_owner;
    s32 command;
    s32 issued;
    void *unit;

    issued = 0;
    unit = get_selected_unit(ctrl + MACRO_CASE29_BOARD_POS);
    if (unit != NULL) {
        if ((s32_equal(M2C_FIELD(ctrl, s32 *, MACRO_CASE29_TARGET_REF), 0) != 0) && (M2C_FIELD(ctrl, u8 *, MACRO_CASE29_TARGET_CATEGORY) == 0)) {
            command = create_positioned_entity_command_no_target(ctrl + MACRO_CASE29_BOARD_POS);
        } else {
            command = create_positioned_entity_command_with_target(ctrl + MACRO_CASE29_BOARD_POS, M2C_FIELD(ctrl, s32 *, MACRO_CASE29_TARGET_REF), M2C_FIELD(ctrl, u8 *, MACRO_CASE29_TARGET_CATEGORY));
        }
        if (command != 0) {
            sim_entity_set_queued_action(unit, command, &g_script_macro_action_owner, SCRIPT_MACRO_CASE29_ACTION_CODE);
            issued = 1;
        }
    }
    if (issued != 0) {
        M2C_FIELD(ctrl, s32 *, MACRO_CTRL_RESULT) = 0;
    } else {
        M2C_FIELD(ctrl, s32 *, MACRO_CTRL_RESULT) = 1;
    }
}

/* Queue an item-use command on each selected unit referenced by ctrl. The
 * controller's 2-byte query refs live at MACRO_CMD_QUERY_POS (count at
 * MACRO_CMD_QUERY_COUNT); for every unit found, a fresh item-use command is built
 * and installed as its queued action. MACRO_CTRL_RESULT is 0 if any command was
 * queued, 1 otherwise.
 * NOTE (same execution): the selected-unit walk and ok/fail store are shared with
 * scripting_macro_case31_queue_stop_on_queried_units, func_02084e18 and
 * scripting_macro_case33_queue_wait_to_die_on_selected_units (and the other command-queueing macro cases); the unit lookup,
 * command factory and action code are what differ. */
void scripting_macro_case30_queue_item_use_on_selected_units(s32 unused, void *ctrl) {
    M2C_UNK sim_entity_set_queued_action(void *, s32, M2C_UNK *, s32);
    s32 create_item_use_entity_command();
    void *get_selected_unit(s32);
    extern M2C_UNK g_script_macro_action_owner;
    s32 command;
    s32 queued;
    s32 index;
    s32 refOffset;
    void *unit;

    queued = 0;
    index = 0;
    if ((s32)M2C_FIELD(ctrl, s32 *, MACRO_CMD_QUERY_COUNT) > 0) {
        refOffset = 0;
        do {
            unit = get_selected_unit(M2C_FIELD(ctrl, s32 *, MACRO_CMD_QUERY_POS) + refOffset);
            if (unit != NULL) {
                command = create_item_use_entity_command();
                if (command != 0) {
                    sim_entity_set_queued_action(unit, command, &g_script_macro_action_owner, SCRIPT_MACRO_CASE30_ACTION_CODE);
                    queued = 1;
                }
            }
            index += 1;
            refOffset += 2;
        } while (index < (s32)M2C_FIELD(ctrl, s32 *, MACRO_CMD_QUERY_COUNT));
    }
    if (queued != 0) {
        M2C_FIELD(ctrl, s32 *, MACRO_CTRL_RESULT) = 0;
    } else {
        M2C_FIELD(ctrl, s32 *, MACRO_CTRL_RESULT) = 1;
    }
}

/* Scripting-macro case 31: walk the 2-byte query positions (MACRO_CMD_QUERY_POS +24,
 * count MACRO_CMD_QUERY_COUNT +28), build a stop entity command for each selectable
 * unit there and queue it as the unit's action with SCRIPT_MACRO_CASE31_ACTION_CODE;
 * MACRO_CTRL_RESULT (+8) becomes 0 if any command was queued, else 1.
 * NOTE (same execution): scripting_macro_case30_queue_item_use_on_selected_units /
 * scripting_macro_case32_queue_ungarrison_on_queried_units /
 * scripting_macro_case33_queue_wait_to_die_on_selected_units and
 * scripting_macro_case18_queue_stand_ground_on_selected_units have the identical
 * instruction skeleton - only the unit lookup helper, command factory and action
 * code differ. */
void scripting_macro_case31_queue_stop_on_queried_units(s32 unused, void *controller) {
    M2C_UNK sim_entity_set_queued_action(void *unit, s32 command, M2C_UNK *owner, s32 actionCode);
    s32 sim_stop_entity_command_create();
    s32 get_selectable_unit_at_queried_pos(s32 refOffset);
    extern M2C_UNK g_script_macro_action_owner;
    s32 command;
    s32 queued;
    s32 index;
    void *unit;
    s32 posOffset;

    queued = 0;
    index = 0;
    if ((s32)M2C_FIELD(controller, s32 *, MACRO_CMD_QUERY_COUNT) > 0) {
        posOffset = 0;
        do {
            unit = get_selectable_unit_at_queried_pos(M2C_FIELD(controller, s32 *, MACRO_CMD_QUERY_POS) + posOffset);
            if (unit != NULL) {
                command = sim_stop_entity_command_create();
                if (command != 0) {
                    sim_entity_set_queued_action(unit, command, &g_script_macro_action_owner, SCRIPT_MACRO_CASE31_ACTION_CODE);
                    queued = 1;
                }
            }
            index += 1;
            posOffset += 2;
        } while (index < (s32)M2C_FIELD(controller, s32 *, MACRO_CMD_QUERY_COUNT));
    }
    if (queued != 0) {
        M2C_FIELD(controller, s32 *, MACRO_CTRL_RESULT) = 0;
    } else {
        M2C_FIELD(controller, s32 *, MACRO_CTRL_RESULT) = 1;
    }
}

/* Scripting-macro case 32: for each unit at a 2-byte query position
 * (MACRO_CMD_QUERY_POS, count MACRO_CMD_QUERY_COUNT) whose parent ref differs from
 * the current ref, build an ungarrison command with create_ungarrison_entity_command,
 * queue it with SCRIPT_MACRO_CASE32_ACTION_CODE, and write MACRO_CTRL_RESULT = 0 if
 * any command was queued, else 1. NOTE (same execution): the query walk and ok/fail
 * store are shared with the sibling macro handlers in this file (cases 17/18/22/
 * 24/28-31/33); only the unit filter, action factory and effect code differ. */
void scripting_macro_case32_queue_ungarrison_on_queried_units(s32 unused, void *ctrl) {
    M2C_UNK sim_entity_set_queued_action(void *unit, s32 command, M2C_UNK *owner, s32 actionCode);
    s32 create_ungarrison_entity_command();
    s32 get_unit_with_distinct_parent_at_queried_pos(s32 refOffset);
    extern M2C_UNK g_script_macro_action_owner;
    s32 command;
    s32 queued;
    s32 index;
    void *unit;
    s32 posOffset;

    queued = 0;
    index = 0;
    if ((s32)M2C_FIELD(ctrl, s32 *, MACRO_CMD_QUERY_COUNT) > 0) {
        posOffset = 0;
        do {
            unit = get_unit_with_distinct_parent_at_queried_pos(M2C_FIELD(ctrl, s32 *, MACRO_CMD_QUERY_POS) + posOffset);
            if (unit != NULL) {
                command = create_ungarrison_entity_command();
                if (command != 0) {
                    sim_entity_set_queued_action(unit, command, &g_script_macro_action_owner, SCRIPT_MACRO_CASE32_ACTION_CODE);
                    queued = 1;
                }
            }
            index += 1;
            posOffset += 2;
        } while (index < (s32)M2C_FIELD(ctrl, s32 *, MACRO_CMD_QUERY_COUNT));
    }
    if (queued != 0) {
        M2C_FIELD(ctrl, s32 *, MACRO_CTRL_RESULT) = 0;
    } else {
        M2C_FIELD(ctrl, s32 *, MACRO_CTRL_RESULT) = 1;
    }
}

/* Scripting-macro case 33: for every selected unit at the 2-byte query positions
 * (MACRO_CMD_QUERY_POS, count MACRO_CMD_QUERY_COUNT), build a waiting-to-die entity
 * command with sim_waiting_to_die_entity_command_create, queue it with action code
 * SCRIPT_MACRO_CASE33_ACTION_CODE and write MACRO_CTRL_RESULT = 0 if any command was
 * queued, else 1. NOTE (same execution): no byte-identical twin; the selected-unit walk
 * and +8 ok/fail store are shared with scripting_macro_case18_queue_stand_ground_on_selected_units
 * and the other cases 30-32 handlers, which differ only in factory and action code. */
void scripting_macro_case33_queue_wait_to_die_on_selected_units(s32 unused, void *controller) {
    M2C_UNK sim_entity_set_queued_action(void *unit, s32 command, M2C_UNK *owner, s32 actionCode);
    s32 sim_waiting_to_die_entity_command_create();
    void *get_selected_unit(s32 refOffset);
    extern M2C_UNK g_script_macro_action_owner;
    s32 command;
    s32 queued;
    s32 index;
    void *unit;
    s32 posOffset;

    queued = 0;
    index = 0;
    if ((s32)M2C_FIELD(controller, s32 *, MACRO_CMD_QUERY_COUNT) > 0) {
        posOffset = 0;
        do {
            unit = get_selected_unit(M2C_FIELD(controller, s32 *, MACRO_CMD_QUERY_POS) + posOffset);
            if (unit != NULL) {
                command = sim_waiting_to_die_entity_command_create();
                if (command != 0) {
                    sim_entity_set_queued_action(unit, command, &g_script_macro_action_owner, SCRIPT_MACRO_CASE33_ACTION_CODE);
                    queued = 1;
                }
            }
            index += 1;
            posOffset += 2;
        } while (index < (s32)M2C_FIELD(controller, s32 *, MACRO_CMD_QUERY_COUNT));
    }
    if (queued != 0) {
        M2C_FIELD(controller, s32 *, MACRO_CTRL_RESULT) = 0;
    } else {
        M2C_FIELD(controller, s32 *, MACRO_CTRL_RESULT) = 1;
    }
}

/* Vtable slot 01 (deleting destructor) of the random sim effect: free the effect
 * through the shared effect allocator and return the freed handle. SAME EXECUTION:
 * byte-identical to unit_container_effect_delete, movie_vram_transfer_slot_01 and
 * the other effect slot-01 deleters, which run the same effect_free / return-handle
 * sequence; sim_rng_slot_00_noop is the matching no-op slot. */
s32 random_slot_01(s32 effect) {
    M2C_UNK effect_free();
    effect_free();
    return effect;
}

/*
 * sim_team_init - construct the sim-team effect object in `self`.
 * Installs the sim-team vtable, initialises the two entity-ref vectors, the
 * team-ref vector, both gfx lists and the pair vector, wires the three query
 * handlers at +4/+8/+12 and clears the per-category count and extra-byte
 * arrays. `queryType` is stored at +20, `id` at +16 and `value` at +100.
 * Paired destructors: sim_team_slot_00 / sim_team_slot_01 (no other ROM
 * function has this same execution).
 */
void *sim_team_init(void *self, u8 queryType, s32 id, s32 value) {
    u8 *get_query_param_pair(void);
    void entity_ref_list_init(void *vec, s32 elemSize, s8 autoShrink);
    void team_ref_vector_init(void *vec, s32 elemSize, s8 autoShrink);
    void gfx_list_init(void *list, void *data, s32 count, s8 autoShrink);
    void pair_vec_init(void *vec, s8 autoShrink);
    void team_state_add_kind(void *team, void *typePtr);
    M2C_UNK inventory_reset_cached_category_counts(void *team);
    void recompute_derived_capacity_threshold(void);
    void sim_team_event_dispatch(s32, void *);
    s32 register_event_listener(s32, void *, void *, void *, s32);
    s32 GetTextBuffer(void);
    s32 create_menu_entry(s32, s32, void *, void *, void *, s32);
    int i;
    u32 j;

    *(void **)self = &sim_team_vtable;
    *(s32 *)((u8 *)self + 16) = id;
    *(u8 *)((u8 *)self + 20) = *get_query_param_pair();
    entity_ref_list_init((u8 *)self + 24, 1, 1);
    entity_ref_list_init((u8 *)self + 48, 1, 1);
    *(u8 *)((u8 *)self + 72) = 0;
    team_ref_vector_init((u8 *)self + 76, 1, 1);
    *(s32 *)((u8 *)self + 100) = value;
    *(u8 *)((u8 *)self + 104) = 0;
    *(u8 *)((u8 *)self + 105) = 1;
    gfx_list_init((u8 *)self + 108, &data_0214b0b0, 63, 1);
    *(s32 *)((u8 *)self + 144) = 250;
    *(s32 *)((u8 *)self + 148) = 0;
    *(s32 *)((u8 *)self + 152) = 0;
    *(s32 *)((u8 *)self + 156) = 0;
    gfx_list_init((u8 *)self + 160, &data_0214b0b0, 64, 1);
    *(u8 *)((u8 *)self + 196) = 0;
    *(u8 *)((u8 *)self + 217) = 0;
    *(u8 *)((u8 *)self + 238) = 0;
    *(u8 *)((u8 *)self + 239) = 0;
    *(u8 *)((u8 *)self + 240) = 0;
    *(u8 *)((u8 *)self + 241) = 0;
    pair_vec_init((u8 *)self + 244, 1);
    *(u8 *)((u8 *)self + 20) = queryType;
    team_state_add_kind(self, (u8 *)self + 20);

    for (i = 0; i < 10; i++) {
        M2C_FIELD(self + i, u8 *, 197) = 0;
    }

    inventory_reset_cached_category_counts(self);
    recompute_derived_capacity_threshold();

    for (j = 0; j < 20; j++) {
        M2C_FIELD(self + j, u8 *, 218) = 0;
    }

    ((u8 *)&g_inventory_count_state)[1] = 0;
    *(s32 *)((u8 *)self + 4) = register_event_listener(51, sim_team_event_dispatch, self, &data_0214b0b0, 93);
    *(s32 *)((u8 *)self + 8) = create_menu_entry(GetTextBuffer(), 15, sim_team_event_dispatch, self, &data_0214b0b0, 101);
    *(s32 *)((u8 *)self + 12) = register_event_listener(45, sim_team_event_dispatch, self, &data_0214b0b0, 109);

    return self;
}

void *sim_team_slot_00(void *team) {
    M2C_UNK ref_handle_mark_release(void *);
    M2C_UNK inventory_clear_applied_upgrades();
    M2C_UNK array_entity_ref_slot_00(void *);
    M2C_UNK array_team_ref_slot_00(void *);
    M2C_UNK ptr_array_slot_00(void *);

    /* Release vtable slot: reinstall the sim-team vtable, drain the pending gfx
     * erase list, cancel the menu entry, then destroy the owned vectors and lists.
     * NOTE (same execution): sim_team_slot_01 runs this identical teardown walk in
     * the identical order; it only adds the final effect_free call. */
    *(void **)team = &sim_team_vtable;
    inventory_clear_applied_upgrades();
    if (M2C_FIELD(team, s32 *, SIM_TEAM_MENU_ENTRY) != 0) {
        ref_handle_mark_release((u8 *)team + SIM_TEAM_MENU_ENTRY);
        M2C_FIELD(team, s32 *, SIM_TEAM_MENU_ENTRY) = 0;
    }
    sim_team_release_event_listeners(team);
    array_entity_ref_slot_00((u8 *)team + SIM_TEAM_PAIR_VECTOR);
    ptr_array_slot_00((u8 *)team + SIM_TEAM_GFX_LIST_B);
    ptr_array_slot_00((u8 *)team + SIM_TEAM_GFX_LIST_A);
    array_team_ref_slot_00((u8 *)team + TEAM_STATE_KIND_LIST);
    array_entity_ref_slot_00((u8 *)team + SIM_TEAM_BUILD_VECTOR);
    array_entity_ref_slot_00((u8 *)team + SIM_TEAM_ENTITY_VECTOR);
    return team;
}

/* Tear down a sim-team effect: release its menu-entry handle when present, then
 * destroy its pair vector, two gfx lists, team-ref list and build/entity ref
 * vectors, and finally free the effect block itself.
 * NOTE (same execution): sim_team_slot_00 runs this same teardown sequence but
 * omits the final effect_free, so it is not byte-identical to slot_01. */
void *sim_team_slot_01(void *team) {
    M2C_UNK ref_handle_mark_release(void *);
    M2C_UNK inventory_clear_applied_upgrades();
    M2C_UNK array_entity_ref_slot_00(void *);
    M2C_UNK array_team_ref_slot_00(void *);
    M2C_UNK ptr_array_slot_00(void *);
    M2C_UNK effect_free(void *);
    *(void **)team = &sim_team_vtable;
    inventory_clear_applied_upgrades();
    if (M2C_FIELD(team, s32 *, SIM_TEAM_MENU_ENTRY) != 0) {
        ref_handle_mark_release((u8 *)team + SIM_TEAM_MENU_ENTRY);
        M2C_FIELD(team, s32 *, SIM_TEAM_MENU_ENTRY) = 0;
    }
    sim_team_release_event_listeners(team);
    array_entity_ref_slot_00((u8 *)team + SIM_TEAM_PAIR_VECTOR);
    ptr_array_slot_00((u8 *)team + SIM_TEAM_GFX_LIST_B);
    ptr_array_slot_00((u8 *)team + SIM_TEAM_GFX_LIST_A);
    array_team_ref_slot_00((u8 *)team + TEAM_STATE_KIND_LIST);
    array_entity_ref_slot_00((u8 *)team + SIM_TEAM_BUILD_VECTOR);
    array_entity_ref_slot_00((u8 *)team + SIM_TEAM_ENTITY_VECTOR);
    effect_free(team);
    return team;
}

/* Return the id of a sim-team state (the s32 stored at +16 by sim_team_init).
 * Every caller uses it to key the team in the field/AI tables. NOTE (same
 * execution): no byte-identical twin in this file; the other sim-team accessors
 * read different fields (+20 query type, +100 value). */
s32 sim_team_get_id(void *team) {
    return M2C_FIELD(team, s32 *, SIM_TEAM_ID);
}

/* Route a sim-team menu/event by its kind at MENU_EVT_KIND_OFFSET: kind 15 drops
 * the team's listener handles when no query is present, kind 51 removes the
 * queried unit and kind 45 refreshes the cached category counts. NOTE (same
 * execution): sim_patrol_entity_command_event_dispatch, field_scene_menu_dispatch
 * and game_rule_manager_event_dispatch switch on the same event-kind field with
 * the same shape, but their case sets and handlers differ. */
void sim_team_event_dispatch(s32 team, void *event) {
    void sim_team_release_listeners_if_no_query(void *, void *);
    void sim_team_query_remove_entity(void *, void *);
    void sim_team_query_refresh_counts(void *, void *);

    switch (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET)) {
    case SIM_TEAM_EVT_RELEASE_LISTENERS:
        sim_team_release_listeners_if_no_query(team, event);
        return;
    case SIM_TEAM_EVT_REMOVE_ENTITY:
        sim_team_query_remove_entity(team, event);
        return;
    case SIM_TEAM_EVT_REFRESH_COUNTS:
        sim_team_query_refresh_counts(team, event);
        return;
    }
}

/* Release and clear the two registered event-listener handles of a sim team:
 * the event-51 remove listener at +4 and the event-45 count-refresh listener at
 * +12, both installed by sim_team_init. NOTE (same execution):
 * release_two_ref_handles marks/clears a FieldMapEffect's +80/+92 pair and
 * sim_patrol_entity_command_release_ref_handles marks/clears +24/+28 the same way; no byte-identical twin. */
void sim_team_release_event_listeners(void *team) {
    M2C_UNK ref_handle_mark_release(void *);

    if (M2C_FIELD(team, s32 *, SIM_TEAM_REMOVE_EVENT_LISTENER) != 0) {
        ref_handle_mark_release(team + SIM_TEAM_REMOVE_EVENT_LISTENER);
        M2C_FIELD(team, s32 *, SIM_TEAM_REMOVE_EVENT_LISTENER) = 0;
    }
    if (M2C_FIELD(team, s32 *, SIM_TEAM_REFRESH_EVENT_LISTENER) == 0) {
        return;
    }
    ref_handle_mark_release(team + SIM_TEAM_REFRESH_EVENT_LISTENER);
    M2C_FIELD(team, s32 *, SIM_TEAM_REFRESH_EVENT_LISTENER) = 0;
}

/* Kind-15 menu-close handler for a sim team: release the team's cached event-listener
 * handles only when the event carries no queried board tile (SIM_TEAM_QUERY_POS).
 * NOTE (same execution): byte-identical to collectable_item_menu_on_destroy apart
 * from the listener-release helper called. */
void sim_team_release_listeners_if_no_query(void *team, void *event) {
    if (M2C_FIELD(event, s32 *, SIM_TEAM_QUERY_POS) != 0) {
        return;
    }
    sim_team_release_event_listeners(team);
}

/*
 * Query-type-51 handler on a sim team: drop the entity under the queried board
 * tile from the team's entity-reference vectors and refresh the cached counts.
 * Selectable categories 7..19 are ignored; category 10 uses the +48 build-ref
 * vector, other non-trivial categories (except 0 and 6) the +24 entity-ref
 * vector.  The category switch and vector-removal tail share their execution
 * with sim_team_query_add_or_remove_pos's removing path; the sim-ref gate and owner check are
 * unique to this handler (no other ROM function has this exact execution).
 */
void sim_team_query_remove_entity(void *team, void *query) {
    M2C_UNK inventory_reset_category_counts(void *team);
    void *get_entity_at_queried_pos(u8 *pos);
    s32 sim_entity_from_ref(s32 ref);
    s32 pair_vec_index_of(void *vec, void *pos);
    void pair_vec_take(void *out, void *vec, s32 index);
    GridPos queried, removedBuild, removedUnit;
    s32 index, selectable;
    u8 category;
    void *entity;

    if (sim_entity_from_ref(team + SIM_TEAM_QUERY_TYPE) == 0)
        return;
    queried = *(GridPos *)(query + SIM_TEAM_QUERY_POS);
    entity = get_entity_at_queried_pos((u8 *)&queried);
    if (entity == 0)
        return;
    if (M2C_FIELD(entity, u8 *, SIM_ENT_TEAM_REF) != M2C_FIELD(team, u8 *, SIM_TEAM_QUERY_TYPE))
        return;
    inventory_reset_category_counts(team);
    category = M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
    if (category == 10) {
        index = pair_vec_index_of(team + SIM_TEAM_BUILD_VECTOR, &queried);
        if (index == -1)
            return;
        pair_vec_take(&removedBuild, team + SIM_TEAM_BUILD_VECTOR, index);
        M2C_FIELD(team, u8 *, SIM_TEAM_CACHED_BUILD_COUNT) = M2C_FIELD(team, s32 *, SIM_TEAM_BUILD_COUNT);
        return;
    }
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
        selectable = TRUE;
        break;
    default:
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        selectable = FALSE;
        break;
    }
    if (selectable)
        return;
    if (category != 6 && category != 0) {
        index = pair_vec_index_of(team + SIM_TEAM_ENTITY_VECTOR, &queried);
        if (index <= -1)
            return;
        pair_vec_take(&removedUnit, team + SIM_TEAM_ENTITY_VECTOR, index);
        M2C_FIELD(team, u8 *, SIM_TEAM_CACHED_ENTITY_COUNT) = M2C_FIELD(team, s32 *, SIM_TEAM_ENTITY_COUNT);
    }
}

/* Event-45 handler on a sim team: read the selected-unit query ref (a 2-byte Vec2b
 * at UAM_EVENT_QUERY_REF of the event), resolve the unit at that board tile, and,
 * when it belongs to this team (SIM_ENT_TEAM_REF == SIM_TEAM_QUERY_TYPE), invalidate
 * the cached inventory category counts.
 * NOTE (same execution): no byte-identical twin; the query-ref lookup and team-ownership
 * gate are shared with sim_team_query_remove_entity, but this handler only refreshes
 * the counts instead of removing the unit from the team's entity-reference vectors. */
void sim_team_query_refresh_counts(void *team, void *event) {
    M2C_UNK inventory_reset_category_counts(void *team);
    void *get_entity_at_queried_pos(u8 *pos);
    GridPos queried;
    void *entity;

    *(GridPos *)&queried = *(GridPos *)((u8 *)event + UAM_EVENT_QUERY_REF);
    entity = get_entity_at_queried_pos((u8 *)&queried);
    if (entity == NULL) {
        return;
    }
    if (M2C_FIELD(entity, u8 *, SIM_ENT_TEAM_REF) != M2C_FIELD(team, u8 *, SIM_TEAM_QUERY_TYPE)) {
        return;
    }
    inventory_reset_category_counts(team);
}


/*
 * Add another team's queried board tile to a team direction effect: record the
 * tile in its +244 position vector, bump the owning entity's per-category count
 * (once per entity, gated by SIM_ENT_COUNTABLE_FLAG) or the type-1 tile count,
 * then refresh the query's entity-reference lists.
 * Same execution as dir_effect_remove_other_pos with the polarity inverted
 * (count ++/--, push vs splice); no other byte-for-byte twin is known.
 */
void dir_effect_add_other_pos(void *effect, struct Pair02085460 pos) {
    void pair_vec_push(void *, struct Pair02085460);
    void *get_entity_at_queried_pos(u8 *);
    u8 sim_entity_get_countable_flag(void *);
    u8 *inventory_get_extra_ptr(M2C_UNK, u8);
    M2C_UNK get_entity_at_query_pos_flag1(u8 *);
    void refresh_query_entity_lists(void *, struct Pair02085460, M2C_UNK);
    u8 *countPtr;
    void *entity;

    pair_vec_push((u8 *)effect + DIR_EFFECT_TEAM_POS_VEC, pos);
    entity = get_entity_at_queried_pos((u8 *)&pos);
    if (entity != NULL) {
        if ((M2C_FIELD(entity, u8 *, SIM_ENT_COUNTED_FLAG) == 0) && (sim_entity_get_countable_flag(entity) != 0)) {
            countPtr = inventory_get_extra_ptr(effect, M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY));
            *countPtr += 1;
            M2C_FIELD(entity, u8 *, SIM_ENT_COUNTED_FLAG) = 1;
        }
    } else if (get_entity_at_query_pos_flag1((u8 *)&pos) != 0) {
        M2C_FIELD(effect, u8 *, DIR_EFFECT_TYPE1_POS_COUNT) += 1;
    }
    refresh_query_entity_lists(effect, pos, 1);
}

void dir_effect_remove_other_pos(void *effect, struct Pair02085460 pos) {
    s32 pair_vec_index_of(void *, void *);
    void pair_vec_take(void *, void *, s32);
    void *get_entity_at_queried_pos(u8 *);
    s32 get_entity_at_query_pos_flag1(u8 *);
    void dir_effect_decrement_entity_count(s32, void *);
    void refresh_query_entity_lists(void *, struct Pair02085460, M2C_UNK);
    volatile struct Pair02085460 posCopy;
    struct Pair02085460 lastPair;
    struct Pair02085460 discardedPair;
    s32 index;
    void *self;
    void *entity;
    s32 count;
    s32 lastIndex;
    u32 x, y;
    u8 *pairs;
    /* Remove the queried tile from another team's direction-effect position vector:
       find it, splice in the last entry unless it was already last, then decrement the
       entity's category count (or the type-1 tile count) and refresh the query's
       entity-reference lists. The vector splice is the same execution as
       dir_effect_remove_own_pos on a different vector; the count tail mirrors
       dir_effect_add_other_pos with the polarity inverted. */
    self = effect;
    index = pair_vec_index_of((u8 *)self + DIR_EFFECT_TEAM_POS_VEC, &pos);
    if (index >= 0) {
        lastIndex = M2C_FIELD(self, volatile s32 *, DIR_EFFECT_TEAM_POS_COUNT) - 1;
        count = M2C_FIELD(self, volatile s32 *, DIR_EFFECT_TEAM_POS_COUNT);
        if (index < lastIndex) {
            pair_vec_take(&lastPair, (u8 *)self + DIR_EFFECT_TEAM_POS_VEC, count - 1);
            x = *(volatile u8 *)&lastPair.a;
            y = *(volatile u8 *)&lastPair.b;
            pairs = (u8 *)M2C_FIELD(self, void *volatile *, DIR_EFFECT_TEAM_POS_DATA);
            posCopy.a = x;
            pairs[index * 2] = x;
            pairs += index * 2;
            posCopy.b = y;
            pairs[1] = y;
        } else {
            pair_vec_take(&discardedPair, (u8 *)self + DIR_EFFECT_TEAM_POS_VEC, count - 1);
        }
    }
    entity = get_entity_at_queried_pos((u8 *)&pos);
    if (entity != 0)
        dir_effect_decrement_entity_count((s32)self, entity);
    else if (get_entity_at_query_pos_flag1((u8 *)&pos) != 0)
        M2C_FIELD(self, u8 *, DIR_EFFECT_TYPE1_POS_COUNT)--;
    refresh_query_entity_lists(self, pos, 0);
}

/* Add or remove the entity under the queried grid position to/from the query's
 * two entity-reference lists (+24 and +48), driven by the entity type and the
 * `adding` flag. Types 7..19 are selectable; other non-trivial types use list
 * +24, while type 10 uses list +48. Shares the type-switch and list-remove
 * logic with sim_team_query_remove_entity (its remove-only counterpart) and is wrapped by
 * refresh_query_entity_lists. */
void sim_team_query_add_or_remove_pos(void *query, struct Pair02085460 pos, s32 adding) {
    void *get_entity_at_queried_pos(u8 *);
    s32 pair_vec_index_of(void *, void *);
    void pair_vec_take(void *, void *, s32);
    void pair_vec_push(void *, struct Pair02085460);
    struct Removed {
        struct Pair02085460 list2Pair;
        struct Pair02085460 list1Pair;
    } removed;
    void *entity;
    s32 index;
    BOOL selectable;
    u8 entityType;
    entity = get_entity_at_queried_pos((u8 *)&pos);
    if (entity == 0)
        return;
    index = pair_vec_index_of((u8 *)query + 24, &pos);
    entityType = M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, 352), void **, 8), u8 *, 92);
    switch (entityType) {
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
        selectable = TRUE;
        break;
    default:
        selectable = FALSE;
        break;
    }
    if (!selectable && entityType != 6 && entityType != 5 && entityType != 0) {
        if (adding != 0) {
            if (-1 != index)
                return;
            pair_vec_push((u8 *)query + 24, pos);
            M2C_FIELD(query, u8 *, 241) = M2C_FIELD(query, u32 *, 32);
            return;
        }
        if (-1 >= index)
            return;
        pair_vec_take(&removed.list1Pair, (u8 *)query + 24, index);
        M2C_FIELD(query, u8 *, 241) = M2C_FIELD(query, u32 *, 32);
        return;
    }
    if (entityType != 10)
        return;
    index = pair_vec_index_of((u8 *)query + 48, &pos);
    if (adding != 0 && M2C_FIELD(entity, u8 *, 558) >= 100) {
        if (index != -1)
            return;
        pair_vec_push((u8 *)query + 48, pos);
        M2C_FIELD(query, u8 *, 240) = M2C_FIELD(query, u32 *, 56);
        return;
    }
    if (index <= -1)
        return;
    pair_vec_take(&removed.list2Pair, (u8 *)query + 48, index);
    M2C_FIELD(query, u8 *, 240) = M2C_FIELD(query, u32 *, 56);
}

/* Refresh a team query's entity-reference lists after a board tile is added or
 * removed: update the +24/+48 lists for the entity at `pos`, reset the ten cached
 * inventory category counts, then recompute the derived capacity threshold.
 * NOTE (same execution): no byte-identical twin; its two callers
 * dir_effect_add_other_pos and dir_effect_remove_other_pos share this tail but
 * pass opposite `adding` polarities. */
void refresh_query_entity_lists(void *query, struct Pair02085460 pos, s32 adding) {
    void sim_team_query_add_or_remove_pos(void *, struct Pair02085460, s32);
    M2C_UNK inventory_reset_category_counts(void *team);
    void recompute_derived_capacity_threshold(void);

    sim_team_query_add_or_remove_pos(query, pos, adding);
    inventory_reset_category_counts(query);
    recompute_derived_capacity_threshold();
}

/* Refresh the derived inventory capacity threshold after a direction effect's own
 * queried-position count changes. NOTE (same execution): no byte-identical twin;
 * refresh_query_entity_lists performs the same recompute step after its query-list
 * update, and both delegate to recompute_derived_capacity_threshold. */
void sim_dir_effect_refresh_capacity(void) {
    void recompute_derived_capacity_threshold();
    recompute_derived_capacity_threshold();
}

/* Recompute the derived per-category inventory capacity threshold: start with the
 * fixed term in inventory_category_capacities[+9], subtract the own queried-position
 * count and the spell-slot reserve from the reference capacity at [+5], clamp to
 * zero, split the remainder among the item-ref widgets (clamping again) and store
 * the sum in g_inventory_count_state's derived-capacity byte.
 * NOTE (same execution): no byte-identical twin; the two callers
 * refresh_query_entity_lists and sim_dir_effect_refresh_capacity share this recompute step. */
void recompute_derived_capacity_threshold(void) {
    s32 s32_divmod(s32, s32);
    extern void *volatile g_item_ref_list;
    extern M2C_UNK inventory_category_capacities;
    extern M2C_UNK g_inventory_count_state;
    s32 capacityGap;
    s32 perRefShare;
    u8 fixedBonus;

    fixedBonus = M2C_FIELD(&inventory_category_capacities, u8 *, CATEGORY_CAP_FIXED_BONUS);
    capacityGap = (M2C_FIELD(&inventory_category_capacities, u8 *, CATEGORY_CAP_REFERENCE) - M2C_FIELD(g_item_ref_list, u8 *, DIR_EFFECT_OWN_COUNT)) - SPELL_CAPACITY_RESERVE;
    if (capacityGap < 0) {
        capacityGap = 0;
    }
    perRefShare = s32_divmod(capacityGap, M2C_FIELD(g_item_ref_list, s32 *, ITEM_REF_LIST_COUNT));
    if (perRefShare < 0) {
        perRefShare = 0;
    }
    M2C_FIELD(&g_inventory_count_state, u8 *, COUNT_STATE_DERIVED_CAPACITY) = (u8)(fixedBonus + perRefShare);
}

/* Return 1 when a direction effect's type-1 queried-tile count has reached the
 * derived inventory capacity threshold, else 0; resolve_spell_source_ref uses
 * this to decide whether a temporary source unit can still be spawned.
 * NOTE (same execution): no byte-identical twin; the unsigned byte >= / 1-or-0
 * return skeleton is shared with other small capacity-bound predicates, which
 * differ only in the two byte fields being compared. */
s32 dir_effect_type1_pos_at_capacity(void *effect) {
    extern M2C_UNK g_inventory_count_state;

    if ((u32)M2C_FIELD(effect, u8 *, DIR_EFFECT_TYPE1_POS_COUNT) >= (u32)M2C_FIELD(&g_inventory_count_state, u8 *, COUNT_STATE_DERIVED_CAPACITY)) {
        return 1;
    }
    return 0;
}

/* Reset a caller-owned s32 array and fill it with a team's units of one category.
 * Walks the team's unit-group vector, then each group's members, appending every
 * unit whose category byte (member+8 -> +92) equals category; SEL_KEY_ALL takes
 * all units. The category filter/push step has the same execution as
 * list_collect_by_category's inner loop, but this nested group walk has no
 * byte-identical twin. */
void team_collect_units_of_category(void *team, s32 category, void *out) {
    s32 groupIndex;
    s32 group;
    s32 unitCount;
    s32 unitIndex;

    array_reset_count(out);
    groupIndex = 0;
    if (*(s32 *)((u8 *)team + SIM_TEAM_GROUP_COUNT) <= 0) {
        return;
    }
    do {
        group = ((void **)*(s32 *)((u8 *)team + SIM_TEAM_GROUP_VECTOR))[groupIndex];
        if (group != 0) {
            unitCount = unit_group_count_members(group);
            unitIndex = 0;
            if (unitCount > 0) {
                do {
                    void *unit = unit_group_get_member_at_index(group, unitIndex);
                    if (category == SEL_KEY_ALL || category == *(u8 *)(*(s32 *)((u8 *)unit + SIM_ENT_UNIT_INFO_DETAIL) + SIM_ENT_UNIT_CATEGORY)) {
                        array_s32_push(out, unit);
                    }
                    unitIndex++;
                } while (unitIndex < unitCount);
            }
        }
        groupIndex++;
    } while (groupIndex < *(s32 *)((u8 *)team + SIM_TEAM_GROUP_COUNT));
}

void collect_units_of_kind(s32 teamState, M2C_UNK category, M2C_UNK outRefs) {
    M2C_UNK sim_collect_unit_refs_of_category(s32, s32, M2C_UNK, M2C_UNK);
    extern s32 g_entity_manager;
    /* Resolve the team's direction-effect query list (or, if none, the whole entity
     * manager) and append the refs of units of the requested category to outRefs.
     * INVENTORY_PLAYER_REF selects the team-ref byte whose address keys that lookup.
     * NOTE (same execution): no byte-identical twin; the other category collectors
     * share the collect-and-store skeleton but call different helpers. */
    sim_collect_unit_refs_of_category(g_entity_manager, teamState + INVENTORY_PLAYER_REF, category, outRefs);
}

/* Undo the one-time per-category count for an entity removed from a queried tile:
 * if the entity's counted flag is set, clear it and decrement the direction
 * effect's category byte for that entity's unit category.
 * NOTE (same execution): no byte-identical twin; the flag-clear / category-decrement
 * tail mirrors dir_effect_add_other_pos with inverted polarity, and other count-decrement
 * handlers in this file share the flag-plus-slot pattern. */
void dir_effect_decrement_entity_count(M2C_UNK effect, void *entity) {
    u8 *inventory_get_extra_ptr(M2C_UNK, u8);
    u8 *categoryCount;

    if (M2C_FIELD(entity, u8 *, SIM_ENT_COUNTED_FLAG) == 0) {
        return;
    }
    M2C_FIELD(entity, u8 *, SIM_ENT_COUNTED_FLAG) = 0;
    categoryCount = inventory_get_extra_ptr(effect, M2C_FIELD(M2C_FIELD((M2C_FIELD(entity, u8 *, SIM_ENT_COUNTED_FLAG), M2C_FIELD(entity, void **, SIM_ENT_UNIT_INFO)), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY));
    *categoryCount -= 1;
}

u32 ai_team_count_units_in_category(void *arg0, s32 arg1, s32 arg2) {
    s32 get_selectable_unit_at_queried_pos(s32);
    u8 sim_entity_get_countable_flag(void *);
    u8 *ai_team_category_count_ptr(void *, s32);
    s32 pair_addr;
    struct Pair02085460 pair;
    u8 count;
    s32 i;
    void *obj;
    s32 flag;
    u8 type;
    s32 flag2;

    if (arg2 != 0) {
        count = 0;
        i = 0;
        if (M2C_FIELD(arg0, s32 *, 252) > 0) {
            flag = 0;
            flag2 = 1;
            pair_addr = (s32)&pair;
            do {
                pair = ((struct Pair02085460 *)M2C_FIELD(arg0, void **, 248))[i];
                obj = (void *)get_selectable_unit_at_queried_pos(pair_addr);
                if (obj != NULL && sim_entity_get_countable_flag(obj) != 0) {
                    if (arg1 == 20 || arg1 == M2C_FIELD(M2C_FIELD(M2C_FIELD(obj, void **, 352), void **, 8), u8 *, 92)) {
                        type = M2C_FIELD(M2C_FIELD(M2C_FIELD(obj, void **, 352), void **, 8), u8 *, 92);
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
                            flag = 1;
                            break;
                        default:
                        case 0:
                        case 1:
                        case 2:
                        case 3:
                        case 4:
                        case 5:
                        case 6:
                            flag = 0;
                            break;
                        }
                        if (flag == 0) {
                            goto inc_count;
                        }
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
                            flag2 = 1;
                            break;
                        default:
                        case 0:
                        case 1:
                        case 2:
                        case 3:
                        case 4:
                        case 5:
                        case 6:
                            flag2 = 0;
                            break;
                        }
                        if (flag2 && M2C_FIELD(obj, u8 *, 558) == 100) {
                        inc_count:
                            count++;
                        }
                    }
                }
                i++;
            } while (i < M2C_FIELD(arg0, s32 *, 252));
        }
        return count;
    }
    if (arg1 == 20) {
        return (u8)M2C_FIELD(arg0, s32 *, 252);
    }
    return *ai_team_category_count_ptr(arg0, arg1);
}

/* Scan the global entity manager for an entity owned by the given team
 * (SIM_ENT_TEAM_REF == teamState + INVENTORY_PLAYER_REF) whose unit reference
 * resolves to a selectable unit; return 1 on the first match, else 0.
 * NOTE (same execution): no byte-identical twin. inventory_team_has_ordinary_item
 * runs the same manager scan, team-ref match and selectable-unit resolution but
 * additionally tests the resolved unit's item category. */
s32 inventory_team_has_selectable_unit(void *teamState) {
    s32 get_selectable_unit_at_queried_pos(s32);
    extern s32 g_entity_manager;
    void *manager;
    s32 index;
    void **entities;
    void *entity;
    manager = (void *)g_entity_manager;
    index = 0;
    if (*(s32 *)((u8 *)manager + ENTITY_LIST_COUNT) > 0) {
        do {
            entities = *(void ***)((u8 *)manager + ENTITY_LIST_ARRAY);
            entity = entities[index];
            if (entity != NULL && *(u8 *)((u8 *)entity + SIM_ENT_TEAM_REF) == *(u8 *)((u8 *)teamState + INVENTORY_PLAYER_REF) && get_selectable_unit_at_queried_pos((s32)((u8 *)entity + SIM_ENT_UNIT_REF)) != 0) {
                return 1;
            }
            index++;
        } while (index < *(s32 *)((u8 *)manager + ENTITY_LIST_COUNT));
    }
    return 0;
}
