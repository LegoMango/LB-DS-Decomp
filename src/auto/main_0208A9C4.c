/* 26 functions from 0x0208A9C4 to 0x0208B950 (main), found by ds-decomp. */
#include "common.h"

typedef struct Work0208b460 {
    u8 pad[16];
    u8 at10;
} Work0208b460;

#pragma thumb on
/*
 * Initialise a newly created user-army squad manager: cache the resolved team ref at
 * SQUAD_TEAM_REF, mirror it into the AI state, the AI group (which refreshes the unit's
 * destination tile), the AI controller, the order state and the query state, then mark
 * the squad active. NOTE (same execution): no byte-identical twin; user_army_squad_manager_deactivate is the
 * teardown counterpart that clears the active flag and the two marker lists.
 */
void user_army_squad_manager_init_team_refs(void *squad) {
    u8 *user_army_squad_resolve_team_ref();
    M2C_UNK ai_unit_set_query_team_ref(s32, void *);
    M2C_UNK ai_effect_bind_team_ref(s32, void *);
    void *aiController;

    M2C_FIELD(squad, u8 *, SQUAD_TEAM_REF) = (u8)*user_army_squad_resolve_team_ref();
    *M2C_FIELD(squad, u8 **, SQUAD_AI_STATE) = M2C_FIELD(squad, u8 *, SQUAD_TEAM_REF);
    ai_unit_set_query_team_ref(M2C_FIELD(squad, s32 *, SQUAD_TEAM_STATE), squad + SQUAD_TEAM_REF);
    aiController = M2C_FIELD(squad, void **, SQUAD_AI_CONTROLLER);
    M2C_FIELD(aiController, u8 *, AI_CTRL_TEAM_REF) = (u8)M2C_FIELD(squad, u8 *, SQUAD_TEAM_REF);
    ai_effect_bind_team_ref(M2C_FIELD(aiController, s32 *, 76), aiController + AI_CTRL_TEAM_REF);
    M2C_FIELD(M2C_FIELD(squad, void **, SQUAD_ORDER_STATE), u8 *, SQUAD_ORDER_TEAM_REF) = (u8)M2C_FIELD(squad, u8 *, SQUAD_TEAM_REF);
    *M2C_FIELD(squad, u8 **, SQUAD_QUERY_STATE) = M2C_FIELD(squad, u8 *, SQUAD_TEAM_REF);
    M2C_FIELD(squad, s8 *, SQUAD_ACTIVE_FLAG) = 1;
}

/* Deactivate a user-army squad: clear its active flag and drain both AI marker lists
 * (the team state's marker container and the controller's marker list) so the manager
 * can be released. NOTE (same execution): no byte-identical whole-function twin;
 * this is the teardown counterpart of user_army_squad_manager_init_team_refs. */
void user_army_squad_manager_deactivate(void *squad) {
    M2C_UNK ai_marker_list_clear(s32);
    M2C_FIELD(squad, s8 *, SQUAD_ACTIVE_FLAG) = 0;
    ai_marker_list_clear(M2C_FIELD(M2C_FIELD(squad, void **, SQUAD_TEAM_STATE), s32 *, SQUAD_TEAM_MARKERS));
    ai_marker_list_clear(M2C_FIELD(M2C_FIELD(squad, void **, SQUAD_AI_CONTROLLER), s32 *, AI_CTRL_MARKERS));
}

/* Set how many units of `unit`'s category the squad asks its AI for: a nonzero `count`
 * raises the squad action gate, category 1 (attack units) updates the group's request
 * count/high-water mark and mirrors it into the AI state (a zero count clears the group
 * order), buildable categories ITEM_CAT_USABLE_MIN..ITEM_CAT_USABLE_MAX are left to the
 * item path, and every other category gets an AI request marker.
 * NOTE (same execution): the category-1 count update is identical to scripting_macros_set_ai_request_count
 * (main_02047FF0.c), and the 7..19 range test also appears in ai_group_can_issue_order. */
void user_army_squad_set_ai_unit_request(void *squad, void *unit, u32 count) {
    void ai_marker_set_request_count(s32, void *, u32);
    M2C_UNK ai_group_order_set(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    void *ai_group_get_state(void *);
    u32 unitCategory;
    u8 nextCount, savedPeak;
    void *groupState;
    int isBuildable;
    if (count != 0)
        M2C_FIELD(squad, s8 *, SQUAD_ACTION_GATE) = 1;
    unitCategory = WORLD_VIEW_ITEM_CATEGORY(M2C_FIELD(unit, void **, 8));
    if (unitCategory == UNIT_CAT_ATTACK_UNIT) {
        if (!count) {
            ai_group_order_set(M2C_FIELD(squad, void **, SQUAD_TEAM_STATE), 0, 0, 0);
            return;
        }
        groupState = M2C_FIELD(squad, void **, SQUAD_TEAM_STATE);
        if ((u32)M2C_FIELD(groupState, u8 *, AI_GROUP_REQUEST_PEAK) < count) {
            nextCount = count + 1;
            M2C_FIELD(groupState, u8 *, AI_GROUP_REQUEST_PEAK) = nextCount;
            if (M2C_FIELD(groupState, u8 *, AI_GROUP_REQUEST_COUNT) > nextCount)
                M2C_FIELD(groupState, u8 *, AI_GROUP_REQUEST_COUNT) = nextCount;
            savedPeak = M2C_FIELD(groupState, u8 *, AI_GROUP_REQUEST_PEAK);
            M2C_FIELD(ai_group_get_state(groupState), u8 *, AI_STATE_PARAM) = savedPeak;
        }
        M2C_FIELD(groupState, u8 *, AI_GROUP_REQUEST_COUNT) = (u8)count;
        return;
    }
    /* ITEM_CAT_USABLE_MIN(7)..ITEM_CAT_USABLE_MAX(19): handled by the item-order path. */
    switch (unitCategory) {
    case ITEM_CAT_USABLE_MIN:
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
    case ITEM_CAT_USABLE_MAX:
        isBuildable = 1;
        break;
    default:
        isBuildable = 0;
        break;
    }
    if (isBuildable == 0)
        ai_marker_set_request_count(M2C_FIELD(squad, s32 *, SQUAD_AI_CONTROLLER), unit, count);
}

/* Place a target marker at `center`: build a tile box of radius `radius` around it
 * (clamped to the floor), sum the per-unit info value bytes of the units found there,
 * and add the marker through the AI controller's target manager. `targetType` picks
 * the marker kind and `persistent` keeps it across ticks. Returns 0 on success, 1
 * when the manager refuses the target. */
s32 ai_add_area_target(void *controller, void *center, void *targetType, s32 radius, u8 persistent) {
    extern u32 g_current_floor;
    extern u8 g_entity_query_filter;
    s32 vector2u8_init(void *vec);
    s32 floor_get_width(s32 floor);
    s32 floor_get_height(s32 floor);
    void pos_list_init(void *list, s32 capacity);
    u8 *get_query_param_pair(void);
    void func_02088220(void *list, u32 minX, u32 minY, u32 maxX, u32 maxY, void *filter, void *queryPair);
    s32 pos_list_count(void *list);
    void *pos_list_get_ref(void *list, s32 index);
    void *get_selected_unit(void);
    s32 target_manager_add_target(void *mgr, void *pos, void *type, s32 data, s32 value, s32 spacing, s32 persistent);
    u8 foundRefs[64];
    AreaQueryParams query;
    s32 totalValue = 1, i, added;
    void *queryPair, *unit;

    vector2u8_init(query.minCorner);
    vector2u8_init(query.maxCorner);
    if (M2C_FIELD(center, u8 *, BOARD_POS_TILE_X) - radius < 1)
        query.minCorner[4] = totalValue;
    else
        query.minCorner[4] = M2C_FIELD(center, u8 *, BOARD_POS_TILE_X) - radius;
    if (M2C_FIELD(center, u8 *, BOARD_POS_TILE_Y) - radius < 1)
        query.minCorner[5] = 1;
    else
        query.minCorner[5] = M2C_FIELD(center, u8 *, BOARD_POS_TILE_Y) - radius;
    query.maxCorner[4] = radius + M2C_FIELD(center, u8 *, BOARD_POS_TILE_X);
    query.maxCorner[5] = radius + M2C_FIELD(center, u8 *, BOARD_POS_TILE_Y);
    if (query.maxCorner[4] >= floor_get_width(g_current_floor) - 1)
        query.maxCorner[4] = floor_get_width(g_current_floor) - 1;
    if (query.maxCorner[5] >= floor_get_height(g_current_floor) - 1)
        query.maxCorner[5] = floor_get_height(g_current_floor) - 1;
    pos_list_init(foundRefs, 1);
    queryPair = get_query_param_pair();
    query.filter = g_entity_query_filter;
    func_02088220(foundRefs, query.minCorner[4], query.minCorner[5], query.maxCorner[4], query.maxCorner[5], &query, queryPair);
    for (i = 0; i < pos_list_count(foundRefs); i++) {
        pos_list_get_ref(foundRefs, i);
        unit = get_selected_unit();
        if (unit != 0)
            totalValue += M2C_FIELD(UNIT_INFO_BLOCK(unit), u8 *, UNIT_INFO_VALUE_BYTE);
    }
    copy_byte_board_pos(query.center, center);
    added = target_manager_add_target(*(void **)((u8 *)controller + AI_TARGET_MANAGER), query.center, targetType, totalValue, 80, radius, persistent) == 0;
    if (added) {
        stack_array_entity_ref_slot_00(foundRefs);
        return 0;
    }
    stack_array_entity_ref_slot_00(foundRefs);
    return 1;
}

/* Per-frame AI refresh for one user-army squad: bail out when the squad's team
 * effect is gone or the squad is inactive, optionally mirror the AI state's cached
 * value, then refresh the subsystem set selected by the rotating +53 phase (all of
 * them when ai_squad_refresh_flags[0] is set) and advance that phase.
 * NOTE (same execution): no byte-identical twin of this tick is known. */
void user_army_squad_ai_refresh_tick(s32 squadHandle) {
    u8 *func_0208a318(void);
    u8 *get_query_param_pair(void);
    s32 rng_get_frame_counter(void);
    void user_army_squad_refresh_subsystems(void *, s32);
    u64 u32_divmod(s32, s32);
    u64 s32_divmod(s32, u8);
    extern u8 ai_squad_refresh_flags[];
    u8 *squad = (u8 *)squadHandle;
    u8 phase;
    if (get_other_team_state((s32)func_0208a318()) == 0)
        return;
    get_query_param_pair();
    if (!squad[SQUAD_ACTIVE_FLAG])
        return;
    if (ai_squad_refresh_flags[1] && (s32)(u32_divmod(rng_get_frame_counter(), SQUAD_REFRESH_INTERVAL) >> 32) == 0)
        *(u16 *)(squad + SQUAD_CACHED_VALUE) = *(u16 *)(*(u8 **)(squad + SQUAD_AI_STATE) + AI_STATE_CACHED_VALUE);
    if (ai_squad_refresh_flags[0])
        user_army_squad_refresh_subsystems(squad, SQUAD_REFRESH_ALL);
    else {
        phase = squad[SQUAD_REFRESH_PHASE];
        if ((s32)(s32_divmod(phase, 6) >> 32) == 0)
            user_army_squad_refresh_subsystems(squad, SQUAD_REFRESH_UNIT_ACTION);
        else if ((s32)(s32_divmod(phase + 2, 6) >> 32) == 0)
            user_army_squad_refresh_subsystems(squad, SQUAD_REFRESH_CONTROLLER);
        else if ((s32)(s32_divmod(phase, 3) >> 32) == 0)
            user_army_squad_refresh_subsystems(squad, SQUAD_REFRESH_INVENTORY);
        else if ((((s32)phase + 3) % 8) == 0)
            user_army_squad_refresh_subsystems(squad, SQUAD_REFRESH_TARGET_TRACKING);
    }
    squad[SQUAD_REFRESH_PHASE]++;
    if (squad[SQUAD_REFRESH_PHASE] > SQUAD_REFRESH_PHASE_MAX)
        squad[SQUAD_REFRESH_PHASE] = 1;
}

/* Refresh the subsystem set selected by `refreshMask` for one user-army squad.
 * Bail out when the squad's team state is missing.  The inventory bit mirrors the
 * team id into the group/inventory, primes the free-slot counts and then refreshes
 * orders, body effects and the unit census (the 1-in-3/1-in-5 rolls spread that
 * work across frames); the other bits advance unit actions, tick the AI controller's
 * order counters, and refresh target tracking plus the query effects.
 * NOTE (same execution): no byte-identical twin of this refresh is known. */
void user_army_squad_refresh_subsystems(void *squad, s32 refreshMask) {
    s32 get_other_team_state(void *);
    s32 rng_get_frame_counter(void);
    u32 inventory_count_free_in_category(void *, s32);
    void ai_controller_tick(void *, s8);
    s32 inventory_free_slots(s32);
    u64 u32_divmod(s32, s32);
    void ai_group_set_team_id_and_refresh(void *, u8);
    void func_0208c204(s32);
    void refresh_body_effect_free_slots(s32);
    void ai_state_refresh_unit_census(s32);
    void ai_group_unit_action_tick(s32, s32);
    void target_tracking_manager_refresh(s32);
    void user_army_squad_query_effect_expire_markers(s32);
    u8 *squadBytes = (u8 *)squad;
    s32 teamState = get_other_team_state(squadBytes + SQUAD_TEAM_REF);
    if (teamState != 0) {
        if (refreshMask & SQUAD_REFRESH_INVENTORY) {
            if (squadBytes[SQUAD_TEAM_ID])
                ai_group_set_team_id_and_refresh(*(void **)(squadBytes + SQUAD_TEAM_STATE), squadBytes[SQUAD_TEAM_ID]);
            inventory_count_free_in_category((void *)teamState, 1);
            inventory_count_free_in_category((void *)teamState, 2);
            if (squadBytes[SQUAD_ACTION_GATE] != 0 && ((s32)(u32_divmod(rng_get_frame_counter(), SQUAD_ACTION_ROLL_INTERVAL) >> 32) == 0 || inventory_free_slots(teamState) > 0))
                func_0208c204(*(s32 *)(squadBytes + SQUAD_ORDER_STATE));
            else if ((s32)(u32_divmod(rng_get_frame_counter(), SQUAD_EFFECT_ROLL_INTERVAL) >> 32) == 0)
                refresh_body_effect_free_slots(*(s32 *)(squadBytes + SQUAD_AI_STATE));
            if ((s32)(u32_divmod(rng_get_frame_counter(), SQUAD_EFFECT_ROLL_INTERVAL) >> 32) == 0)
                ai_state_refresh_unit_census(*(s32 *)(squadBytes + SQUAD_AI_STATE));
        }
        if (refreshMask & SQUAD_REFRESH_UNIT_ACTION)
            ai_group_unit_action_tick(*(s32 *)(squadBytes + SQUAD_TEAM_STATE), rng_get_frame_counter());
        if (refreshMask & SQUAD_REFRESH_CONTROLLER)
            ((void (*)(void *, u8))ai_controller_tick)(*(void **)(squadBytes + SQUAD_AI_CONTROLLER), squadBytes[SQUAD_TEAM_ID]);
        if (refreshMask & SQUAD_REFRESH_TARGET_TRACKING) {
            target_tracking_manager_refresh(*(s32 *)(squadBytes + SQUAD_TARGET_MANAGER));
            user_army_squad_query_effect_expire_markers(*(s32 *)(squadBytes + SQUAD_QUERY_STATE));
        }
    }
}

#pragma thumb on
/* Boot-time setup for the user-army squad manager: allocate and wrap its two
 * gfx lists (active squad managers and squads indexed by team ref), register the
 * two squad menus with their shared callback, kick the two job-subsystem init
 * helpers, and seed the manager's embedded RNG from the clock.
 * SAME EXECUTION: no byte-identical twin of this whole initializer is known;
 * the two effect-allocator helpers it calls (board_pos_registry_create and action_select_effect_create)
 * are byte-identical to each other apart from their descriptors. */
void user_army_squad_manager_system_init(void) {
    s32 GetTextBuffer(void);
    s32 create_menu_entry(s32, s32, void *, s32, void *, s32);
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void board_pos_registry_create(void);
    void action_select_effect_create(void);
    void *gfx_list_init(void *, M2C_UNK *, M2C_UNK, M2C_UNK);
    s32 get_clock_seed(void);
    extern M2C_UNK g_user_army_squad_alloc_desc;
    extern u8 g_user_army_squad_manager[];
    extern M2C_UNK user_army_squad_manager_menu_callback;
    void *list;
    s32 zero;

    list = effect_alloc(36, &g_user_army_squad_alloc_desc, 35);
    if (list != NULL)
        list = gfx_list_init(list, &g_user_army_squad_alloc_desc, 35, 1);
    *(void **)(g_user_army_squad_manager + UASM_SQUAD_LIST) = list;
    list = effect_alloc(36, &g_user_army_squad_alloc_desc, 38);
    if (list != NULL)
        list = gfx_list_init(list, &g_user_army_squad_alloc_desc, 38, 1);
    *(void **)(g_user_army_squad_manager + UASM_TEAM_LIST) = list;
    board_pos_registry_create();
    *(s32 *)(g_user_army_squad_manager + UASM_MAIN_MENU) = create_menu_entry(GetTextBuffer(), 13, &user_army_squad_manager_menu_callback, 0, &g_user_army_squad_alloc_desc, 48);
    *(s32 *)(g_user_army_squad_manager + UASM_SUB_MENU) = create_menu_entry(GetTextBuffer(), 15, &user_army_squad_manager_menu_callback, 0, &g_user_army_squad_alloc_desc, 57);
    *(s32 *)(g_user_army_squad_manager + UASM_RNG_SEED) = get_clock_seed();
    zero = 0;
    *(s32 *)(g_user_army_squad_manager + UASM_RNG_SEED_HIGH) = zero;
    *(u64 *)(g_user_army_squad_manager + UASM_RNG_PARAMS) = UASM_RNG_PARAMS_VAL;
    *(s32 *)(g_user_army_squad_manager + UASM_RNG_DRAW) = UASM_RNG_DRAW_VAL;
    *(s32 *)(g_user_army_squad_manager + UASM_RNG_DRAW_HIGH) = zero;
    action_select_effect_create();
}
/* Releases every active user-army squad manager and its effect, then clears both
 * squad lists (active managers and the by-team index) in the system holder. */
void user_army_squad_manager_release_all(void) {
    extern u8 g_user_army_squad_manager[];
    s32 i, offset, manager;
    i = 0;
    if (*(s32 *)(*(u8 *volatile *)(g_user_army_squad_manager + UASM_SQUAD_LIST) + GFX_LIST_COUNT) > 0) {
        offset = 0;
        do {
            manager = *(s32 *)(*(u8 **)(*(u8 *volatile *)(g_user_army_squad_manager + UASM_SQUAD_LIST) + GFX_LIST_ENTRIES) + offset);
            if (manager != 0) {
                user_army_squad_manager_release(manager);
                effect_free(manager);
            }
            i++;
            offset += 4;
        } while (i < *(s32 *)(*(u8 *volatile *)(g_user_army_squad_manager + UASM_SQUAD_LIST) + GFX_LIST_COUNT));
    }
    gfx_list_clear(*(void *volatile *)(g_user_army_squad_manager + UASM_SQUAD_LIST));
    gfx_list_clear(*(void **)(g_user_army_squad_manager + UASM_TEAM_LIST));
}

#pragma optimization_level 2
/* Return the squad manager registered under the team ref pointed to by `teamRef`:
 * read the ref byte, bounds-check it against the count of the team-ref-indexed gfx
 * list at UASM_TEAM_LIST in the system holder, then read entry `ref` (0 when the
 * ref is out of range).
 * NOTE (same execution): get_user_army_squad_manager reads the sibling +8 manager
 * list by index with no bounds check, and gfx_list_holder_get_at has this same bounds-checked
 * count-and-index lookup on a caller-supplied list. */
s32 get_user_army_squad_manager_for_team_ref(void *teamRef) {
    extern u8 g_user_army_squad_manager[];
    s32 manager = 0;
    u8 ref = M2C_FIELD(teamRef, u8 *, 0);
    u8 *system = g_user_army_squad_manager;
    void *teamList = M2C_FIELD(system, void **, UASM_TEAM_LIST);
    if ((s32)ref < (s32)M2C_FIELD(teamList, s32 *, GFX_LIST_COUNT)) {
        manager = *(s32 *)(M2C_FIELD(teamList, s32 *, GFX_LIST_ENTRIES) + (ref * 4));
    }
    return manager;
}
#pragma optimization_level reset
s32 user_army_squad_manager_create(s32 dirIndex) {
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 user_army_squad_manager_init(void *, u8, s32);
    void array_s32_push(void *, s32);
    extern M2C_UNK g_user_army_squad_alloc_desc;
    extern u8 g_user_army_squad_manager[];
    void *manager;
    s32 result;

    /* Allocate a squad manager effect, initialise it with the next squad slot (the
     * active-manager list's count) and this direction index, then append its handle
     * to the system holder's active-manager list. NOTE (same execution):
     * ai_initial_unit_order_create runs the same effect_alloc -> guarded init -> array_s32_push
     * skeleton for unit orders, and user_army_squad_manager_register appends to the
     * sibling team-ref list with the same array_s32_push; no byte-identical twin. */
    manager = effect_alloc(108, &g_user_army_squad_alloc_desc, 106);
    result = (s32)manager;
    if (manager != NULL) {
        result = user_army_squad_manager_init(manager, (u8) * (u32 *)(*(u8 **)(g_user_army_squad_manager + UASM_SQUAD_LIST) + 8), dirIndex);
    }
    array_s32_push(*(void **)(g_user_army_squad_manager + UASM_SQUAD_LIST), result);
    return result;
}
/* Fetch the query state, then draw a random value in [0, bound) from the global
 * simulation RNG state via rng_next_below; the query-state fetch is unused here.
 * NOTE (same execution): no byte-identical twin; rng_next_scaled and
 * rng_next_scaled_with_busy_flag are sibling thin rng_next_below wrappers. */
void rng_below(s32 bound) {
    void get_query_state(void);
    u32 rng_next_below(u32 *, u32);
    extern u32 g_sim_rng_state[];

    get_query_state();
    rng_next_below(g_sim_rng_state, bound);
}

s32 get_user_army_squad_manager(s32 index) {
    extern u8 g_user_army_squad_manager[];
    /* Return the active squad manager at `index` from the system holder's squad list
     * (the gfx_list at UASM_SQUAD_LIST, entry array at GFX_LIST_ENTRIES) with no bounds
     * check. NOTE (same execution): get_user_army_squad_manager_for_team_ref looks up
     * the sibling +12 team list by ref with a bounds check; neither is a byte-identical
     * whole-function twin. */
    return *(s32 *)(M2C_FIELD(M2C_FIELD(g_user_army_squad_manager, s32 *, UASM_SQUAD_LIST), s32 *, GFX_LIST_ENTRIES) + (index * 4));
}

void user_army_squad_window_event_handler(void *owner, void *event) {
    void user_army_squad_window_handle_command(void *);
    void user_army_squad_window_destroy_on_phase(void *);
    s32 eventKind;

    /* Routes a user-army squad window event by its kind at MENU_EVT_KIND_OFFSET (+12):
     * kind 13 dispatches a window command, kind 15 tears the window down and any
     * other kind is ignored.
     * NOTE (same execution): func_0204b190, script_info_menu_event_handler and
     * campaign_mission_menu_handler are byte-identical dispatch skeletons with
     * different kinds and callees. */
    eventKind = M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET);
    switch (eventKind) {
    case UASM_EVT_COMMAND:
        user_army_squad_window_handle_command(event);
        return;
    case UASM_EVT_DESTROY:
        user_army_squad_window_destroy_on_phase(event);
        return;
    }
}

/* Handle a user-army squad window command: command 4 rebuilds the squad managers
 * from the event's four direction refs (unless mode 1 with a zero kind byte), then
 * shows the info text; command 23 starts the per-frame squad AI effect task; 18 is
 * a no-op. NOTE (same execution): the info-text call text_line_effect_create is the same
 * create-text-effect execution as resource_collected_sim_event_create/simulation_paused_sim_event_create/command_executed_sim_event_create. The
 * effect-task callback (intended name user_army_squad_ai_refresh_effect_tick) and
 * the system holder (intended name g_user_army_squad_manager_system) could not be
 * renamed because stale duplicate symbols currently block rename_symbol. */
void user_army_squad_window_handle_command(void *event) {
    void user_army_squad_manager_register(s32);
    extern u8 data_02156974[];
    extern M2C_UNK g_effect_task_mgr, data_0214b484, func_0208b01c;
    s32 command, mode, manager, shouldSetup, dir;

    command = M2C_FIELD(event, s32 *, UI_WINDOW_CMD_OFFSET);
    switch (command) {
    case USER_ARMY_SQUAD_CMD_SETUP:
        mode = M2C_FIELD(event, s32 *, USER_ARMY_SQUAD_MODE_FIELD);
        shouldSetup = 0;
        if (mode == 0)
            shouldSetup = 1;
        if ((mode == 1) && (M2C_FIELD(event, u8 *, USER_ARMY_SQUAD_KIND_FIELD) == 0))
            shouldSetup = 1;
        if (shouldSetup != 0) {
            dir = 0;
            do {
                if (event_dir_index(event, dir) >= 1) {
                    manager = user_army_squad_manager_create(event_dir_index(event, dir));
                    user_army_squad_manager_init_team_refs((void *)manager);
                    user_army_squad_manager_register(manager);
                }
                dir++;
            } while (dir < USER_ARMY_SQUAD_DIR_COUNT);
        }
        AddText(GetTextBuffer(), text_line_effect_create(0));
        return;
    case USER_ARMY_SQUAD_CMD_START_AI:
        *(s32 *)(data_02156974 + USER_ARMY_SQUAD_AI_EFFECT_TASK) = effect_task_create((M2C_UNK *)&g_effect_task_mgr, (M2C_UNK *)&data_0214b484, 18, &func_0208b01c, 0, 0);
    case USER_ARMY_SQUAD_CMD_NOOP:
        return;
    }
}

/* Release all user-army squads when the squad window's close event carries destroy
 * subcode 2, then stop the AI refresh effect task if one was created.
 * NOTE (same execution): grid_overlay_destroy_on_phase and ui_window_on_destroy_event
 * gate a destroy/free on MENU_EVT_SELECT_SUBCODE the same way (different subcodes and
 * state globals); grid_overlay_stop_draw_on_phase shares this phase-2 gate with a
 * different action. No byte-identical twin exists. */
void user_army_squad_window_destroy_on_phase(void *event) {
    M2C_UNK effect_task_release();
    extern u8 g_user_army_squad_manager[];

    if (M2C_FIELD(event, s32 *, MENU_EVT_SELECT_SUBCODE) == UASM_DESTROY_SUBCODE_RELEASE_SQUADS) {
        user_army_squad_manager_release_all();
        if (M2C_FIELD(g_user_army_squad_manager, s32 *, UASM_TASK_HANDLE) != 0) {
            effect_task_release();
        }
    }
}

/* Per-frame user-army squad AI effect task: once every simulation direction has
 * settled, walk the system holder's active-squad gfx list and refresh each squad's
 * AI state unless an input flag suppresses the tick.
 * NOTE (same execution): user_army_squad_manager_release_all walks the same
 * UASM_SQUAD_LIST gfx list with the same count/entry-array loop, and the gate is
 * sim_all_active_dirs_clear reached through its sim_active_dirs_all_clear wrapper. */
void user_army_squad_ai_frame_task(void) {
    void *getInputFlags(void);
    s32 sim_active_dirs_all_clear(void);
    void user_army_squad_ai_refresh_tick(s32);
    extern u8 g_user_army_squad_manager[];
    s32 index, byteOffset, manager;

    if (sim_active_dirs_all_clear() != 0) {
        index = 0;
        if (*(s32 *)(*(u8 *volatile *)(g_user_army_squad_manager + UASM_SQUAD_LIST) + GFX_LIST_COUNT) > 0) {
            byteOffset = 0;
            do {
                manager = *(s32 *)(*(u8 **)(*(u8 *volatile *)(g_user_army_squad_manager + UASM_SQUAD_LIST) + GFX_LIST_ENTRIES) + byteOffset);
                if (*((u8 *)getInputFlags() + 27) == 0)
                    user_army_squad_ai_refresh_tick(manager);
                index++;
                byteOffset += 4;
            } while (index < *(s32 *)(*(u8 *volatile *)(g_user_army_squad_manager + UASM_SQUAD_LIST) + GFX_LIST_COUNT));
        }
    }
}

#pragma thumb on
/* Register a squad manager under its resolved team ref: pad the team-ref-indexed
 * gfx list (+12 of the system holder) with zero entries until its count passes
 * that ref, then store the manager handle at the ref's index. NOTE (same execution):
 * user_army_squad_manager_create appends to the sibling +8 list with the same
 * array_s32_push, and get_user_army_squad_manager/get_user_army_squad_manager_for_team_ref read these lists
 * with the same count-and-index pattern; no byte-identical whole-function twin. */
void user_army_squad_manager_register(s32 manager) {
    u8 *user_army_squad_resolve_team_ref();
    void array_s32_push(void *, s32);
    extern u8 g_user_army_squad_manager[];
    u8 *index = user_army_squad_resolve_team_ref(manager);
    if (*(s32 *)(*(u8 *volatile *)(g_user_army_squad_manager + UASM_TEAM_LIST) + 8) <= *index) {
        do {
            array_s32_push(*(void *volatile *)(g_user_army_squad_manager + UASM_TEAM_LIST), 0);
            index = user_army_squad_resolve_team_ref(manager);
        } while (*(s32 *)(*(u8 *volatile *)(g_user_army_squad_manager + UASM_TEAM_LIST) + 8) <= *index);
    }
    index = user_army_squad_resolve_team_ref(manager);
    (*(s32 **)(*(u8 **)(g_user_army_squad_manager + UASM_TEAM_LIST) + 4))[*index] = manager;
}
void *ai_controller_init(void *controller, s32 squad) {
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    u8 *get_query_param_pair();
    void *func_0208c8c4();
    void *ai_unit_order_tracker_init(void *, s32);
    M2C_UNK ai_initial_unit_order_create(void *);
    void *gfx_list_init(void *, M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK text_init(void *);
    M2C_UNK vector2u8_init(void *);
    extern M2C_UNK g_ai_effect_alloc_tag;
    void *orders;
    void *markers;
    void *gfx;
    /* Initialise a squad's AI controller: seed the squad/team bytes, the three enable
       flags and the counters, set up the text buffer, then allocate and attach the
       unit-order tracker (+76), marker list (+80) and gfx list (+84) child effects.
       NOTE (same execution): no byte-identical twin is known for this init. */
    M2C_FIELD(controller, s32 *, AI_CTRL_SQUAD_REF) = squad;
    M2C_FIELD(controller, u8 *, AI_CTRL_TEAM_REF) = (u8)*get_query_param_pair();
    vector2u8_init(controller + 12);
    M2C_FIELD(controller, s8 *, AI_CTRL_ENABLE_DECIDE) = 0;
    M2C_FIELD(controller, s8 *, AI_CTRL_ENABLE_MARKERS) = 0;
    M2C_FIELD(controller, s8 *, AI_CTRL_ENABLE_ORDERS) = 1;
    M2C_FIELD(controller, s8 *, 23) = 0;
    M2C_FIELD(controller, s32 *, AI_CTRL_TICK_COUNTER) = 0;
    M2C_FIELD(controller, s32 *, 28) = 300;
    M2C_FIELD(controller, s32 *, 32) = 0;
    M2C_FIELD(controller, s32 *, 36) = 900;
    M2C_FIELD(controller, s32 *, 40) = 900;
    M2C_FIELD(controller, s32 *, 44) = 0;
    M2C_FIELD(controller, s32 *, 48) = 0;
    M2C_FIELD(controller, s32 *, 52) = 75;
    text_init(controller + 64);
    M2C_FIELD(controller, s32 *, 88) = 0;
    orders = effect_alloc(32, &g_ai_effect_alloc_tag, 44);
    if (orders != NULL) {
        orders = ai_unit_order_tracker_init(orders, squad);
    }
    M2C_FIELD(controller, void **, AI_CTRL_UNIT_ORDERS) = orders;
    markers = effect_alloc(40, &g_ai_effect_alloc_tag, 45);
    if (markers != NULL) {
        markers = func_0208c8c4();
    }
    M2C_FIELD(controller, void **, AI_CTRL_MARKERS) = markers;
    gfx = effect_alloc(36, &g_ai_effect_alloc_tag, 46);
    if (gfx != NULL) {
        gfx = gfx_list_init(gfx, &g_ai_effect_alloc_tag, 46, 1);
    }
    M2C_FIELD(controller, void **, AI_CTRL_GFX_LIST) = gfx;
    ai_initial_unit_order_create(M2C_FIELD(controller, void **, AI_CTRL_UNIT_ORDERS));
    M2C_FIELD(M2C_FIELD(controller, void **, AI_CTRL_MARKERS), s8 *, 38) = 4;
    return controller;
}

#pragma thumb on
void *user_army_squad_order_effect_release(void *orderEffect) {
    M2C_UNK effect_free(void *);
    M2C_UNK ai_unit_sprites_release(void *);
    M2C_UNK ai_unit_order_tracker_slot_01(void *);
    M2C_UNK text_free(void *);
    void *childEffect;
    void **vtableChild;

    /* Release the child effects of one user-army squad order effect (order tracker,
     * sprite effect and a vtable-owned child) and free its embedded text buffer.
     * NOTE (same execution): ai_unit_release destroys a different set of nested
     * effects with the same release-children / free-text / return-self shape. */
    childEffect = *(void **)((u8 *)orderEffect + UAM_ORDER_TARGET_LIST);
    if (childEffect != NULL) {
        ai_unit_order_tracker_slot_01(childEffect);
        effect_free(childEffect);
    }
    childEffect = *(void **)((u8 *)orderEffect + UAM_ORDER_UNIT_LIST);
    if (childEffect != NULL) {
        ai_unit_sprites_release(childEffect);
        effect_free(childEffect);
    }
    vtableChild = *(void ***)((u8 *)orderEffect + UAM_ORDER_CHILD_EFFECT);
    if (vtableChild != NULL) {
        (*(void (**)(void *))((u8 *)*vtableChild + 4))(vtableChild);
    }
    text_free((u8 *)orderEffect + UAM_ORDER_TEXT);
    return orderEffect;
}

#pragma thumb on
/* Advance one squad AI controller's periodic work: mirror the team id in, bump
 * both tick counters, and on a 4-tick cadence decide a fresh order and refresh the
 * request markers (or two ticks later refresh pending command targets); on an
 * alternating tick, run the order builder when its enable flag is set.
 * NOTE (same execution): no byte-identical twin of this controller tick is known;
 * user_army_squad_refresh_subsystems selects the same refresh helpers by mask
 * rather than by this tick counter. */
void ai_controller_tick(void *controller, s8 teamId) {
    void ai_controller_decide_order(void *);
    void ai_controller_refresh_request_markers(void *);
    void func_0208b460(void *);
    s32 ai_controller_get_state(void *);
    void func_020937ac(s32, s32);
    void func_020987ac(s32);
    s32 tick;
    u8 *ctrl = (u8 *)controller;

    *(s8 *)(ctrl + AI_CTRL_TEAM_ID) = teamId;
    *(s32 *)(ctrl + AI_CTRL_TICK_COUNTER) += 1;
    *(s32 *)(ctrl + AI_CTRL_SECOND_COUNTER) += 1;
    tick = *(s32 *)(ctrl + AI_CTRL_TICK_COUNTER);
    if ((tick & 3) == 0) {
        if (*(u8 *)(ctrl + AI_CTRL_ENABLE_DECIDE) != 0) {
            ai_controller_decide_order(controller);
            func_020937ac(ai_controller_get_state(ctrl), *(s32 *)(ctrl + AI_CTRL_UNIT_ORDERS));
        }
        if (*(u8 *)(ctrl + AI_CTRL_ENABLE_MARKERS) != 0) {
            ai_controller_refresh_request_markers(ctrl);
        }
    } else if (((tick + 2) & 3) == 0) {
        func_020987ac(*(s32 *)(ctrl + AI_CTRL_UNIT_ORDERS));
    }
    if (((*(s32 *)(ctrl + AI_CTRL_TICK_COUNTER) + 1) & 1) == 0 && *(u8 *)(ctrl + AI_CTRL_ENABLE_ORDERS) != 0) {
        func_0208b460(ctrl);
    }
}

void ai_controller_decide_order(void *controller) {
    s32 ai_controller_get_state(void *);
    s32 get_other_team_state(void *);
    u32 inventory_count_free_in_category(void *, s32);
    u32 ai_count_category_one_units(s32);
    void func_0208bac8(void *, u32, u32);
    s32 ai_group_count_matching_actions(s32, s32, s32);
    void func_0208bd4c(void *, s32, u32, u32);
    s32 rng_get_frame_counter(void);
    void ai_issue_random_item_order(void *);
    /* Decide the AI controller's next purchase action. Compares the AI state's
     * tier (ai_controller_get_state->+80) with the requested tier (+60), the free inventory
     * slots in categories 1/2 and a resource band at +144, then either places a
     * target marker (func_0208bac8) and raises the hysteresis counter at +61, or
     * on the expired path issues a unit order (func_0208bd4c) or a random item
     * order (ai_issue_random_item_order) and lowers that counter. NOTE (same execution): no
     * identical twin is known; the sibling ticks ai_controller_refresh_request_markers/func_0208b460
     * handle the controller's other enable flags. */
    u32 stateTier;
    unsigned long inventory;
    u32 freeSlotsA;
    u32 freeSlotsB;
    u8 savedCategoryCount;

    if (M2C_FIELD(controller, u8 *, 20) == 0)
        return;
    stateTier = M2C_FIELD(ai_controller_get_state(controller), u8 *, 80);
    inventory = get_other_team_state((u8 *)controller + 8);
    freeSlotsA = inventory_count_free_in_category((void *)inventory, 1);
    freeSlotsB = inventory_count_free_in_category((void *)inventory, 2);
    if (stateTier > M2C_FIELD(controller, u8 *, 60))
        goto increment;
    if (M2C_FIELD(inventory, u32 *, 144) > 1500) {
        if (2 < freeSlotsA)
            goto increment;
        if (1 <= freeSlotsB)
            goto increment;
    }
    if (M2C_FIELD(inventory, u32 *, 144) <= 355)
        goto expired;
    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(controller, void **, 80), void **, 0), s32 *, 8) != 0)
        goto expired;
    if (freeSlotsB != 0)
        goto increment;
    if (freeSlotsA >= 2)
        goto increment;
    savedCategoryCount = M2C_FIELD(ai_controller_get_state(controller), u8 *, 110);
    if (savedCategoryCount != ai_count_category_one_units(ai_controller_get_state(controller)))
        goto expired;
increment:
    if ((s32)(stateTier - M2C_FIELD(controller, u8 *, 60)) > 10) {
        if (M2C_FIELD(controller, u8 *, 61) < 20)
            M2C_FIELD(controller, u8 *, 61)++;
    }
    func_0208bac8(controller, freeSlotsA, freeSlotsB);
    return;
expired:
    if (2 <= freeSlotsA)
        goto tail;
    if (freeSlotsA != 0)
        goto check300;
    if (ai_group_count_matching_actions(M2C_FIELD(controller, s32 *, 76), (short)30, 20) != 0)
        goto check300;
    if (M2C_FIELD(controller, u32 *, 44) + 400 > rng_get_frame_counter())
        func_0208bd4c(controller, 1, freeSlotsA, freeSlotsB);
    goto tail;
check300:
    if (M2C_FIELD(controller, u32 *, 48) + 300 > rng_get_frame_counter())
        ai_issue_random_item_order(controller);
tail:
    if (M2C_FIELD(controller, u8 *, 61) > 15)
        M2C_FIELD(controller, u8 *, 61)--;
}

#pragma thumb on
/* Set the requested-unit count `count` for `item` in the squad AI's pending-request gfx
 * list: when a request marker for the item already exists, overwrite its value byte in
 * place; otherwise allocate a 24-byte request marker, install its vtables, store the item
 * and count, and push it onto the controller's gfx list.
 * NOTE (same execution): the 24-byte request-marker allocation block is byte-identical to
 * the one in ai_controller_refresh_request_markers. */
void ai_marker_set_request_count(s32 controllerHandle, void *item, u32 count) {
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 ai_gfx_list_find_item_request(void *, void *, s32 *, s32 *);
    void array_s32_push(void *, s32);
    s32 vector2u8_init(void *);
    extern M2C_UNK g_ai_effect_alloc_tag, g_list_item_vtable, g_ai_request_marker_vtable;
    s32 existingCount = count;
    s32 requestIndex = 0;
    u8 *marker;
    if (ai_gfx_list_find_item_request((void *)controllerHandle, item, &existingCount, &requestIndex) == 0) {
        marker = effect_alloc(24, &g_ai_effect_alloc_tag, 163);
        if (marker != 0) {
            *(void **)marker = &g_list_item_vtable;
            *(u32 *)(marker + 4) = 0;
            *(void **)marker = &g_ai_request_marker_vtable;
            vector2u8_init(marker + 16);
        }
        *(void **)(marker + AI_REQUEST_MARKER_ITEM) = item;
        marker[AI_REQUEST_MARKER_VALUE] = count;
        array_s32_push(*(void **)(controllerHandle + AI_CTRL_GFX_LIST), (s32)marker);
    } else {
        (*(u8 ***)(*(u8 **)(controllerHandle + AI_CTRL_GFX_LIST) + GROW_ARRAY_ITEMS))[requestIndex][AI_REQUEST_MARKER_VALUE] = count;
    }
}
/* Find a pending AI request marker for `item` in the controller's request gfx list.
 * On a match, copies the marker's request-count byte to *outCount, writes its
 * list position to *outIndex and returns 1; otherwise writes -1 and returns 0.
 * NOTE (same execution): no byte-identical twin is known. */
s32 ai_gfx_list_find_item_request(void *controllerHandle, void *item, s32 *outCount, s32 *outIndex) {
    void *requestList = *(void **)((u8 *)controllerHandle + AI_CTRL_GFX_LIST);
    void *catalogPtr = item;
    s32 requestCount = *(s32 *)((u8 *)requestList + GFX_LIST_COUNT);
    s32 *pOutIndex = outIndex;
    s32 index = 0;

    if (requestCount > 0) {
        u16 targetCatalogId;
        void **cursor;
        void **entries;
        catalogPtr = *(void **)((u8 *)catalogPtr + CATALOG_INFO);
        entries = *(void ***)((u8 *)requestList + GFX_LIST_ENTRIES);
        targetCatalogId = *(u16 *)((u8 *)catalogPtr + CATALOG_ID);
        cursor = entries;
        do {
            void *marker = *cursor;
            void *markerItem = *(void **)((u8 *)marker + AI_REQUEST_MARKER_ITEM);
            void *markerCatalog = *(void **)((u8 *)markerItem + CATALOG_INFO);
            if (*(u16 *)((u8 *)markerCatalog + CATALOG_ID) == targetCatalogId) {
                *outCount = *(u8 *)((u8 *)entries[index] + AI_REQUEST_MARKER_VALUE);
                *pOutIndex = index;
                return 1;
            }
            index++;
            cursor++;
        } while (index < requestCount);
    }
    *pOutIndex = -1;
    return 0;
}

#pragma thumb on
/* Refresh a squad AI controller's unit-request markers: for each pending request in the
 * controller's request array, count the units of that category the team already owns and
 * the matching markers already queued; if the request is still short, allocate a 24-byte
 * request-marker effect and add it to the marker list.
 * NOTE (same execution): the marker-allocation block is byte-identical to the one in
 * ai_marker_set_request_count; no byte-identical twin of the whole tick is known. */
void ai_controller_refresh_request_markers(void *controller) {
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 get_other_team_state(void *);
    s32 ai_team_count_units_in_category(s32, u8, s32);
    s32 ai_marker_list_count_matching_item(void *, void *);
    void ai_marker_list_add(void *, void *, s32);
    s32 vector2u8_init(void *);
    extern M2C_UNK g_ai_effect_alloc_tag, g_list_item_vtable, g_ai_request_marker_vtable;
    u8 *teamStateRef;
    s32 index;
    u8 *request, *item, *marker;
    s32 requested, owned;
    index = 0;
    if (*(s32 *)(*(u8 **)(controller + AI_CTRL_GFX_LIST) + GROW_ARRAY_COUNT) > 0) {
        teamStateRef = (u8 *)controller + AI_CTRL_TEAM_REF;
        do {
            request = (*(u8 ***)(*(u8 **)(controller + AI_CTRL_GFX_LIST) + GROW_ARRAY_ITEMS))[index];
            item = *(u8 **)(request + AI_REQUEST_MARKER_ITEM);
            requested = request[AI_REQUEST_MARKER_VALUE];
            owned = ai_team_count_units_in_category(get_other_team_state(teamStateRef), (*(u8 **)(item + 8))[92], 0);
            if (owned < requested && requested - owned > ai_marker_list_count_matching_item(*(void **)(controller + AI_CTRL_MARKERS), item)) {
                marker = effect_alloc(24, &g_ai_effect_alloc_tag, 211);
                if (marker != 0) {
                    *(void **)marker = &g_list_item_vtable;
                    *(u32 *)(marker + 4) = 0;
                    *(void **)marker = &g_ai_request_marker_vtable;
                    vector2u8_init(marker + 16);
                }
                *(void **)(marker + AI_REQUEST_MARKER_ITEM) = item;
                marker[AI_REQUEST_MARKER_VALUE] = 40;
                ai_marker_list_add(*(void **)(controller + AI_CTRL_MARKERS), marker, 1);
            }
            index++;
        } while (index < *(s32 *)(*(u8 **)(controller + AI_CTRL_GFX_LIST) + GROW_ARRAY_COUNT));
    }
}

#pragma thumb on
/* Same execution as the original. The remaining objdiff rows are CodeWarrior
   scheduling/register-allocation choices (no C form found to reproduce them). */
void func_0208b460(void *arg0) {
 void ai_state_copy_board_pos(M2C_UNK,s32); s32 rng_get_frame_counter(void); s32 ai_group_count_army_units(void *); void *func_020eec98(void *, M2C_UNK *, M2C_UNK, M2C_UNK); void func_020eed0c(void *);
 void *ai_controller_get_target_manager(void *); u32 ai_group_count_squads_of_category(void *,int); u32 ai_count_category_units(void *,int,int); u32 ai_state_count_floor_slots(void *,int);
 void ai_group_collect_resolved_targets(void *,void *); void target_manager_collect_items_of_type(void *,int,void *,void *,int); void array_u8_init_growth(void *,int,int); void func_020ec5a8(void *,int); void func_020ec728(void *); void ai_group_collect_squad_ids_for_category(void *,int,void *); s32 func_0209e15c(void *,int,void *,int,int);
 void *find_unit_order_by_id(void *,int); void func_020ec964(void *,void *,int); void command_add_selected_pos(void *,Vec2b); void unit_refresh_target_value(void *); void array_s32_copy_assign(void *,void *); void ai_group_collect_squads_of_kind(void *,int,void *); void *resolve_unit_target(void *); s32 array_s32_index_of(void *,void *); void array_s32_erase_at(void *); s32 ai_pick_unit_for_order(void *,void *); s32 func_0209e744(void *,void *,int,void *,int,int); void func_020ede7c(void *,int); void unit_cancel_targets(void *); void create_unit_order_from_route(void *); void board_pos_registry_get(void); void func_02099cc8(void *,int,int,int); void *user_job_scout_action_spawn(void *); void *user_job_attack_task_force_action_spawn(void *);
 extern M2C_UNK g_ai_effect_alloc_tag;
 u8 *a=arg0; u8 f[356]; s32 done,flag,build,n,cnt,limit,count,c0,c6,c5,c4,d2,d1,i,best,score,t,res; u8 *q,*p; u8 **pp;
 rng_get_frame_counter(); done=0; flag=0; build=done; n=ai_group_count_army_units(*(void **)(a+76));
 if(n>=3){
 func_020eec98(f+320,&g_ai_effect_alloc_tag,234,1);func_020eec98(f+284,&g_ai_effect_alloc_tag,235,1);func_020eec98(f+248,&g_ai_effect_alloc_tag,236,1);func_020eec98(f+212,&g_ai_effect_alloc_tag,237,1);
 func_020f2bd4((M2C_UNK)(f+24),(M2C_UNK)(a+12)); p=ai_controller_get_target_manager(a); count=(u16)*(s32 *)(*(u8 **)(p+4)+8); cnt=0; limit=3;
 if(n<10) limit=1; else if((u32)((s32 (*)(s32))rng_below)(10)>2) limit=2;
 t=*((u8 *)ai_controller_get_state(a)+81);
 ai_group_collect_resolved_targets(*(void **)(a+76),f+320);
 target_manager_collect_items_of_type(ai_controller_get_target_manager(a),4,f+284,f+320,1);target_manager_collect_items_of_type(ai_controller_get_target_manager(a),0,f+248,0,1);target_manager_collect_items_of_type(ai_controller_get_target_manager(a),1,f+212,0,1);
 if(count>0){
 if(*(u32 *)(a+32)>*(u32 *)(a+28)*2) *(u32 *)(a+32)=0;
 count=ai_count_category_units((void *)ai_controller_get_state(a),6,0);
 if(((u32)count>=1 && ai_group_count_squads_of_category(*(void **)(a+76),4)==0) || (count==4 && ai_group_count_squads_of_category(*(void **)(a+76),4)<2)){
 if(*((u8 *)ai_controller_get_state(a)+66)>10 || ai_state_count_floor_slots((void *)ai_controller_get_state(a),-1)>4) flag=1;
 if((u32)count>=3) build=flag;
 }}
 c0=ai_group_count_squads_of_category(*(void **)(a+76),0);c6=ai_group_count_squads_of_category(*(void **)(a+76),6);c5=ai_group_count_squads_of_category(*(void **)(a+76),5);c4=ai_group_count_squads_of_category(*(void **)(a+76),4);
 i=0; while(i<*(s32 *)(f+328)){ pp=*(u8 ***)(f+324)+i; if(*(s32 *)(*pp+12)==0) cnt++; i++; }
 d2=0; d1=1;
 if(t>*(u32 *)(a+56)) goto blk;
 if(c6!=0) goto skip;
 if(*(s32 *)(f+220)<=0) goto skip;
 d1=0;
 blk:
 array_u8_init_growth(f+188,9,1);func_020ec5a8(f+164,1);
 if(c6>0){ai_group_collect_squad_ids_for_category(*(void **)(a+76),6,f+188);
 if(func_0209e15c(*(void **)(a+76),1,f+164,20,1)){
 while(*(s32 *)(f+172)){
 best=-1;score=0;for(i=0;i<*(s32 *)(f+196);i++){p=find_unit_order_by_id(*(void **)(a+76),(*(u8 **)(f+192))[i]);t=*(s32 *)(p+24)-*(s32 *)(p+88);if(p && t>score){score=t;best=(*(u8 **)(f+192))[i];}}
 p=find_unit_order_by_id(*(void **)(a+76),best);if(!p) break;func_020ec964(f,f+164,0);command_add_selected_pos(p,*(Vec2b *)f);unit_refresh_target_value(p);
 }}}
 func_020eec98(f+128,&g_ai_effect_alloc_tag,338,1);target_manager_collect_items_of_type(ai_controller_get_target_manager(a),1,f+128,f+320,1);
 if(c6<*(s32 *)(f+136) && ai_pick_unit_for_defend_order(a,f+128)) d2=1;
 func_020eed0c(f+128);func_020ec728(f+164);func_020edff8(f+188);
 if(d1) goto skip;
 if(d2) goto finish;
 if(cnt==0) goto skip;
 goto finish;
 skip: ;
 if(*(u32 *)(a+32)>*(u32 *)(a+28)){
 if(c5==0 || cnt<limit){
 if(cnt==0){
 func_020eec98(f+92,&g_ai_effect_alloc_tag,358,1);array_s32_copy_assign(f+92,f+248);func_020eec98(f+56,&g_ai_effect_alloc_tag,360,1);ai_group_collect_squads_of_kind(*(void **)(a+76),5,f+56);
 for(i=0;i<*(s32 *)(f+64);i++){p=resolve_unit_target((*(void ***)(f+60))[i]);if(-1 < array_s32_index_of(f+92,p))array_s32_erase_at(f+92);}
 if(ai_pick_unit_for_order(a,f+92))done=1;func_020eed0c(f+56);func_020eed0c(f+92);
 }else if((n>15 && *(s32 *)(f+256)>=c5+c4) || (c5<limit-c4 || c5==0)){if(ai_pick_unit_for_order(a,f+248))done=1;}
 } if(flag)build=1;
 }
 if(build){
 ai_state_copy_board_pos((M2C_UNK)(f+12)+4,ai_controller_get_state(a));*(s32 *)(f+12)=0;func_020f2bd4((M2C_UNK)(f+4),(M2C_UNK)(f+16));
 if(func_0209e744(ai_controller_get_target_manager(a),f+4,0,f+12,0,-1)){board_pos_registry_get();q=(u8 *)user_job_attack_task_force_action_spawn(a+8);*(void **)(q+12)=*(void **)(a+4);func_02099cc8(*(void **)(a+76),*(s32 *)(f+12),(s32)q,-1);*(s32 *)(a+32)=0;done=1;}
 }
 finish:
 if(a[23] != 0 && done == 0){
 t=*(s32 *)(a+40); *(s32 *)(a+40)=t+1;
 if((u32)t >= *(u32 *)(a+36)){ func_020eed0c(f+212);func_020eed0c(f+248);func_020eed0c(f+284);func_020eed0c(f+320); return; }
 best=((s32 (*)(s32))rng_below)(3)+1; if((u32)rng_get_frame_counter()>32000) best++;
 if(c0<best || (u32)rng_get_frame_counter()>16000){
 func_020ede7c(f+32,1);
 if(c0>best && ((u32)rng_get_frame_counter()>16000 || c0>2)){
 ai_group_collect_squad_ids_for_category(*(void **)(a+76),0,f+32); if(*(s32 *)(f+40)>0)unit_cancel_targets(find_unit_order_by_id(*(void **)(a+76),**(u8 **)(f+36)));
 }else{board_pos_registry_get();q=(u8 *)user_job_scout_action_spawn(a+8);*(void **)(q+12)=*(void **)(a+4);create_unit_order_from_route(*(void **)(a+76));}
 *(s32 *)(a+40)=0;func_020edff8(f+32);
 }
 }
 if(*(u32 *)(a+40)>*(u32 *)(a+36)+4) *(s32 *)(a+40)=0;
 func_020eed0c(f+212);func_020eed0c(f+248);func_020eed0c(f+284);func_020eed0c(f+320);
 }
}
/* Copies the AI state's cached board position into dst, a tagged ByteBoardPos that
 * the caller uses as the origin for attack-target selection.
 * NOTE (same execution): no byte-identical twin; the sibling
 * resource_detail_widget_clear_slot forwards an adjusted offset to its own clear. */
void ai_state_copy_board_pos(s32 dst, s32 aiStateBase) {
    s32 copy_byte_board_pos(s32, s32);
    copy_byte_board_pos(dst, aiStateBase + AI_STATE_BOARD_POS);
}
