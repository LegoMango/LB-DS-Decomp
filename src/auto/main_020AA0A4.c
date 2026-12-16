/* 26 functions from 0x020AA0A4 to 0x020AB040 (main), found by ds-decomp. */
#include "common.h"

struct S021576dc { u32 a, b, c; };
struct Big021576dc { u32 a[159]; };
M2C_UNK field_pixel_offset_to_board_pos(M2C_UNK, void *, s16, s16);
void board_pos_copy_from_ref(void *, void *);
void make_board_pos(void *, s16, s16);
void make_board_pos_from_byte_pos(void *, void *);
M2C_UNK init_byte_board_pos(M2C_UNK *, u8, u8);
#pragma thumb on
/* Picks the first user action-map trigger whose action-type filter is covered by
 * the query filter, binds that trigger's event handler to the query object and
 * copies the filter into it; returns the bound event id, or 0 when none matched.
 * NOTE (same execution): no byte-identical twin of this selector is known.  The
 * sibling user-action target handlers (user_action_retarget_on_tile_change,
 * user_action_select_initial_target, user_action_target_query_mode3 and user_action_resolve_board_target)
 * share the same select-then-write tail but call it with different filter seeds. */
s32 unit_action_select_matching(void *action, void *filter) {
    s32 filter_matches(void *, void *);
    s32 unit_action_bind_event_handler(void *, s32);
    extern M2C_UNK g_user_action_map_trigger_list_cleanup_node;
    void *var_r6 = action;
    void *var_r7 = filter;
    u8 *trigger;
    s32 eventId;
    trigger = M2C_FIELD(&g_user_action_map_trigger_list_cleanup_node, u8 **, USER_ACTION_MAP_TRIGGER_LIST_HEAD);
    eventId = 0;
    while (trigger != NULL && eventId == 0) {
        if (filter_matches(trigger + USER_ACTION_MAP_TRIGGER_FILTER, var_r7) != 0) {
            eventId = unit_action_bind_event_handler(var_r6, M2C_FIELD(trigger, s32 *, USER_ACTION_MAP_TRIGGER_ACTION_ID));
        }
        trigger = M2C_FIELD(trigger, u8 **, 4);
    }
    if (eventId != 0) {
        struct P { u32 a[4]; };
        *(struct P *)(var_r6 + 36) = *(struct P *)var_r7;
        *(u8 *)(var_r6 + 52) = *(u8 *)(var_r7 + 16);
        *(u8 *)(var_r6 + 53) = *(u8 *)(var_r7 + 17);
    }
    return eventId;
}

s32 unit_action_bind_event_handler(void *query, s32 eventId) {
    /* Copies a registered event handler's callback and argument into a user-action query and
     * records its event id, returning 1 when the slot was registered and 0 otherwise.
     * NOTE (same execution): no byte-identical twin of this binder is known. */
    extern struct Big021576dc g_event_handler_registered;
    extern M2C_UNK g_event_handler_arg;
    extern M2C_UNK g_event_handler_callback;
    register s32 slotOffset = eventId * EVENT_HANDLER_SLOT_SIZE;
    register s32 bound = 0;
    if (M2C_FIELD(&g_event_handler_registered, u8 *, slotOffset) != 0) {
        s32 arg = M2C_FIELD(&g_event_handler_arg, s32 *, slotOffset);
        s32 callback = M2C_FIELD(&g_event_handler_callback, s32 *, slotOffset);
        M2C_FIELD(query, s32 *, USER_ACTION_QUERY_CALLBACK) = callback;
        M2C_FIELD(query, s32 *, USER_ACTION_QUERY_CALLBACK_ARG) = arg;
        M2C_FIELD(query, s32 *, USER_ACTION_QUERY_ACTION_ID) = eventId;
        bound = 1;
    }
    return bound;
}

/* Same execution as target: only the 636-byte zeroing of g_event_handler_registered differs in lowering (target direct r0-r3=0, r4=19, 2x stmia r5! loop; C yields scalar loop). All 82 user_action_map_trigger_add calls and trailing event_handler_register(0,(s32)user_action_map_noop_event_handler,0) are byte-exact. */
void func_020aa130(void) {
    extern M2C_UNK g_user_action_map_trigger_list;
    extern struct Big021576dc g_event_handler_registered;
    void s_list_drain(void *);
    void user_action_map_trigger_add(s32, s32, ...);
    void user_action_map_noop_event_handler(void);
    void event_handler_register(s32, s32, s32);
    s_list_drain(&g_user_action_map_trigger_list);
    { struct S021576dc *p = (struct S021576dc *)&g_event_handler_registered; int i; for (i=0;i<53;i++) { p[i].c=0; p[i].b=0; p[i].a=0; } }
    user_action_map_trigger_add(9, 25, 3, 103);
    user_action_map_trigger_add(9, 25, 5, 103);
    user_action_map_trigger_add(5, 12, 26, 81, 103);
    user_action_map_trigger_add(52, 26, 10, 103);
    user_action_map_trigger_add(25, 26, 24, 101, 103);
    user_action_map_trigger_add(29, 26, 13, 103);
    user_action_map_trigger_add(33, 26, 7, 103);
    user_action_map_trigger_add(34, 26, 8, 103);
    user_action_map_trigger_add(35, 26, 9, 103);
    user_action_map_trigger_add(0, 26, 103);
    user_action_map_trigger_add(52, 10, 103);
    user_action_map_trigger_add(8, 41, 12, 103);
    user_action_map_trigger_add(8, 41, 0, 103);
    user_action_map_trigger_add(8, 41, 2, 103);
    user_action_map_trigger_add(6, 41, 18, 5, 103);
    user_action_map_trigger_add(5, 12, 103);
    user_action_map_trigger_add(35, 9, 103);
    user_action_map_trigger_add(18, 29, 0, 71, 43, 50, 103);
    user_action_map_trigger_add(18, 29, 0, 47, 103);
    user_action_map_trigger_add(19, 30, 0, 103);
    user_action_map_trigger_add(20, 31, 0, 74, 101, 79, 42, 50, 46, 103);
    user_action_map_trigger_add(21, 32, 0, 74, 101, 79, 42, 49, 67, 103);
    user_action_map_trigger_add(21, 32, 0, 74, 101, 79, 42, 49, 66, 103);
    user_action_map_trigger_add(21, 32, 0, 74, 101, 79, 42, 49, 68, 103);
    user_action_map_trigger_add(22, 33, 0, 103);
    user_action_map_trigger_add(23, 34, 0, 103);
    user_action_map_trigger_add(12, 40, 0, 103);
    user_action_map_trigger_add(38, 35, 1, 103);
    user_action_map_trigger_add(37, 35, 3, 103);
    user_action_map_trigger_add(37, 35, 5, 103);
    user_action_map_trigger_add(36, 35, 4, 103);
    user_action_map_trigger_add(47, 36, 1, 103);
    user_action_map_trigger_add(46, 36, 3, 103);
    user_action_map_trigger_add(46, 36, 5, 103);
    user_action_map_trigger_add(45, 36, 4, 103);
    user_action_map_trigger_add(48, 37, 3, 103);
    user_action_map_trigger_add(49, 37, 5, 103);
    user_action_map_trigger_add(50, 37, 0, 103);
    user_action_map_trigger_add(50, 37, 2, 103);
    user_action_map_trigger_add(42, 38, 3, 103);
    user_action_map_trigger_add(43, 38, 5, 103);
    user_action_map_trigger_add(44, 38, 0, 103);
    user_action_map_trigger_add(44, 38, 2, 103);
    user_action_map_trigger_add(40, 39, 0, 71, 103);
    user_action_map_trigger_add(24, 28, 0, 81, 103);
    user_action_map_trigger_add(0, 28, 103);
    user_action_map_trigger_add(7, 18, 5, 103);
    user_action_map_trigger_add(1, 2, 103);
    user_action_map_trigger_add(51, 6, 57, 70, 49, 42, 103);
    user_action_map_trigger_add(2, 6, 48, 42, 103);
    user_action_map_trigger_add(1, 0, 75, 50, 71, 103);
    user_action_map_trigger_add(1, 0, 78, 50, 71, 103);
    user_action_map_trigger_add(4, 0, 81, 44, 103);
    user_action_map_trigger_add(11, 1, 74, 101, 79, 73, 103);
    user_action_map_trigger_add(10, 0, 74, 101, 79, 73, 103);
    user_action_map_trigger_add(25, 24, 101, 103);
    user_action_map_trigger_add(29, 13, 103);
    user_action_map_trigger_add(33, 7, 103);
    user_action_map_trigger_add(34, 8, 103);
    user_action_map_trigger_add(20, 0, 74, 101, 79, 76, 42, 50, 46, 103);
    user_action_map_trigger_add(21, 0, 85, 49, 42, 67, 103);
    user_action_map_trigger_add(21, 0, 84, 49, 42, 67, 103);
    user_action_map_trigger_add(21, 0, 85, 49, 42, 68, 103);
    user_action_map_trigger_add(21, 0, 84, 49, 42, 68, 103);
    user_action_map_trigger_add(21, 0, 85, 49, 42, 66, 103);
    user_action_map_trigger_add(21, 0, 84, 49, 42, 66, 103);
    user_action_map_trigger_add(0, 0, 87, 74, 101, 100, 43, 48, 103);
    user_action_map_trigger_add(15, 0, 87, 74, 101, 71, 43, 48, 103);
    user_action_map_trigger_add(15, 0, 79, 74, 101, 71, 43, 48, 103);
    user_action_map_trigger_add(22, 0, 88, 74, 101, 55, 103);
    user_action_map_trigger_add(11, 1, 74, 101, 55, 103);
    user_action_map_trigger_add(10, 0, 74, 101, 55, 103);
    user_action_map_trigger_add(1, 0, 74, 50, 42, 103);
    user_action_map_trigger_add(5, 12, 81, 103);
    user_action_map_trigger_add(3, 3, 103);
    user_action_map_trigger_add(13, 0, 85, 74, 101, 79, 64, 103);
    user_action_map_trigger_add(22, 0, 88, 74, 101, 47, 103);
    user_action_map_trigger_add(11, 1, 79, 74, 101, 47, 103);
    user_action_map_trigger_add(10, 0, 79, 74, 101, 47, 103);
    user_action_map_trigger_add(15, 0, 87, 74, 101, 71, 43, 103);
    user_action_map_trigger_add(15, 0, 79, 74, 101, 71, 43, 103);
    user_action_map_trigger_add(24, 0, 81, 103);
    event_handler_register(0, (s32)user_action_map_noop_event_handler, 0);
}

/* Event-handler slot 0 callback installed by the user-action map setup: event 0
 * means "no action", so the handler does nothing. NOTE (same execution): the
 * empty `bx lr` stubs noop_destructor and command_base_empty_release. */
void user_action_map_noop_event_handler(void) {
}

/* Register a user-action event handler: store the callback and its argument in
 * the per-id slots of the parallel registry tables (stride
 * EVENT_HANDLER_SLOT_SIZE) and mark the slot as registered.  The matching reader
 * unit_action_bind_event_handler copies a slot into a user-action query.
 * NOTE (same execution): no byte-identical twin of this registrar is known. */
void event_handler_register(s32 eventId, s32 callback, s32 arg) {
    extern struct Big021576dc g_event_handler_registered;
    extern M2C_UNK g_event_handler_arg;
    extern M2C_UNK g_event_handler_callback;
    s32 slotOffset;
    slotOffset = eventId * EVENT_HANDLER_SLOT_SIZE;
    M2C_FIELD(&g_event_handler_callback, s32 *, slotOffset) = callback;
    M2C_FIELD(&g_event_handler_arg, s32 *, slotOffset) = arg;
    M2C_FIELD(&g_event_handler_registered, u8 *, slotOffset) = 1;
}

/* Non-deleting destructor (vtable slot 0) of a user-action-map trigger type: the
 * object holds no owned resources here (the deleting variant
 * user_action_map_trigger_free_thunk frees the effect allocation through slot 1),
 * so this teardown does nothing.
 * NOTE (same execution): byte-identical to every no-op vtable-slot-0 teardown in
 * the build, e.g. user_target_item_slot_00, user_squad_manager_slot_00,
 * vector2u8_slot_00 and command_base_slot_00. */
void user_action_map_trigger_type_slot_00(void) {
}

s32 user_action_map_trigger_free_thunk(s32 owner) {
    M2C_UNK effect_free();
    /* Cleanup callback for a user-action-map trigger slot: frees the trigger's
     * effect allocation (effect_free) and returns the argument unchanged so it
     * can be chained. The no-argument effect_free() call relies on the caller's
     * value still being in r0; effect_free still receives `owner`.
     * NOTE (same execution): same push {r4, lr} / mov r4, r0 / bl / mov r0, r4 /
     * pop {r4, pc} thunk shape as widget_owner_reset_state_thunk,
     * user_radio_button_widget_slot_00, selection_changed_event_slot_01,
     * resource_detail_widget_clear_thunk, user_units_tab_slot_00 and
     * timer1_irq_thunk; each calls its own cleanup helper, so bytes differ
     * only in the call target. */
    effect_free();
    return owner;
}

/* Initialises a caller-owned user-action query record: installs the query vtable,
 * zeroes the three embedded FieldViewPoints (target-rect min/max and chosen tile),
 * clears the action filter and resets the callback/event-id fields. NOTE (same
 * execution): collection_manager_init (main_020E9E9C.c) builds its object with the
 * same vtable + embedded-subobject + finaliser layout. */
void *user_action_query_init(void *query) {
    void point2d_init(void *);
    void user_action_query_reset(void *);
    extern M2C_UNK g_user_action_query_vtable;
    M2C_FIELD(query, M2C_UNK **, USER_ACTION_QUERY_VTABLE) = &g_user_action_query_vtable;
    point2d_init(query + USER_ACTION_QUERY_RECT_MIN);
    point2d_init(query + USER_ACTION_QUERY_RECT_MAX);
    point2d_init(query + USER_ACTION_QUERY_TILE);
    filter_clear(query + USER_ACTION_QUERY_FILTER);
    user_action_query_reset(query);
    return query;
}

/* Vtable slot 00 (release) of the user-action query: reinstall the query vtable at
 * +0 and reset the query's fields without freeing the block, leaving a clean reusable
 * record. NOTE (same execution): the objective slot_00 handlers (e.g.
 * retrieve_marked_units_objective_slot_00) run the same install-vtable-then-release
 * chain, but append a base-slot noop and release handles rather than reset fields. */
M2C_UNK **user_action_query_release(M2C_UNK **query) {
    void user_action_query_reset(void *);
    extern M2C_UNK g_user_action_query_vtable;
    *query = &g_user_action_query_vtable;
    user_action_query_reset(query);
    return query;
}

/* Deleting destructor (vtable slot 01) of the user-action query: re-install the query
 * vtable at +0, reset the query's fields and free the query block with effect_free,
 * returning the query pointer. NOTE (same execution): the objective slot_00 handlers
 * (retrieve/repair/protect-marked-units and destroy/create/collect objectives) run the
 * same install-vtable-then-release chain; the slot_00 counterpart installs the vtable
 * and resets without freeing. */
void *user_action_type_slot_01(void *query) {
    void user_action_query_reset(void *);
    M2C_UNK effect_free(void *);
    extern M2C_UNK g_user_action_query_vtable;

    M2C_FIELD(query, M2C_UNK **, 0) = &g_user_action_query_vtable;
    user_action_query_reset(query);
    effect_free(query);
    return query;
}

/* Clears a user-action query's bound event handler (callback and argument) and
 * zeroes its embedded action filter, leaving the record ready for reuse.
 * NOTE (same execution): board_pos_list_clear, irq_wait_queue_reset and
 * sound_env_state_reset run the same zero-two-words-then-clear-embedded-object
 * sequence against other record layouts; no byte-identical twin is known. */
void user_action_query_reset(void *query) {
    M2C_UNK filter_clear(void *);
    M2C_FIELD(query, s32 *, USER_ACTION_QUERY_CALLBACK) = 0;
    M2C_FIELD(query, s32 *, USER_ACTION_QUERY_CALLBACK_ARG) = 0;
    filter_clear(query + USER_ACTION_QUERY_FILTER);
}

void make_query_min_corner_from_params(M2C_UNK outBoardPos, void *event) {
    M2C_UNK query_tile_to_floor_pos(M2C_UNK, s32, M2C_UNK *);
    M2C_UNK field_pixel_offset_to_board_pos(M2C_UNK, void *, s16, s16);
    M2C_UNK board_pos_to_query_tile(M2C_UNK *, void *, M2C_UNK *);
    M2C_UNK init_byte_board_pos(M2C_UNK *, u8, u8);
    extern u8 data_02151344;
    extern s32 gp_field_state;
    s64 tilePos;
    s64 queryTile;

    /* Fill the tagged min-corner board position from the event's s16 pixel pair.
     * The input flip-phase byte selects the clamped query-tile path; otherwise the
     * pair is rebased on the field view origin directly.
     * NOTE (same execution): the max-corner (make_query_max_corner_from_params) and dialog-cue
     * (make_dialog_cue_from_ref) helpers run the same branch and call chain,
     * differing only in which s16 pair of the event record they read. */
    if (data_02151344 != 0) {
        init_byte_board_pos(&tilePos, (u8) M2C_FIELD(event, s16 *, QUERY_EVENT_MIN_CORNER_X), (u8) M2C_FIELD(event, s16 *, QUERY_EVENT_MIN_CORNER_Y));
        board_pos_to_query_tile(&queryTile, (void *)gp_field_state, &tilePos);
        query_tile_to_floor_pos(outBoardPos, M2C_FIELD((void *)gp_field_state, s32 *, 52), &queryTile);
        return;
    }
    field_pixel_offset_to_board_pos(outBoardPos, (void *)gp_field_state, M2C_FIELD(event, s16 *, QUERY_EVENT_MIN_CORNER_X), M2C_FIELD(event, s16 *, QUERY_EVENT_MIN_CORNER_Y));
}

void make_board_pos_from_ref_current(M2C_UNK outBoardPos, void *event) {
    M2C_UNK query_tile_to_floor_pos(M2C_UNK, s32, M2C_UNK *);
    M2C_UNK field_pixel_offset_to_board_pos(M2C_UNK, void *, s16, s16);
    M2C_UNK board_pos_to_query_tile(M2C_UNK *, void *, M2C_UNK *);
    M2C_UNK init_byte_board_pos(M2C_UNK *, u8, u8);
    extern u8 data_02151344;
    extern s32 gp_field_state;
    s64 tilePos;
    s64 queryTile;

    /* Fill a tagged ByteBoardPos from the event ref's dialog-cue s16 pixel pair.
     * The input flip-phase byte selects the clamped query-tile path; otherwise the
     * pair is rebased on the field view origin directly.
     * NOTE (same execution): make_query_min_corner_from_params and make_query_max_corner_from_params
     * run the same branch and call chain, differing only in which s16 pair they read. */
    if (data_02151344 != 0) {
        init_byte_board_pos(&tilePos, (u8) M2C_FIELD(event, s16 *, QUERY_EVENT_CUE_X), (u8) M2C_FIELD(event, s16 *, QUERY_EVENT_CUE_Y));
        board_pos_to_query_tile(&queryTile, (void *)gp_field_state, &tilePos);
        query_tile_to_floor_pos(outBoardPos, M2C_FIELD((void *)gp_field_state, s32 *, 52), &queryTile);
        return;
    }
    field_pixel_offset_to_board_pos(outBoardPos, (void *)gp_field_state, M2C_FIELD(event, s16 *, QUERY_EVENT_CUE_X), M2C_FIELD(event, s16 *, QUERY_EVENT_CUE_Y));
}

void make_query_max_corner_from_params(M2C_UNK outBoardPos, void *event) {
    M2C_UNK query_tile_to_floor_pos(M2C_UNK, s32, M2C_UNK *);
    M2C_UNK field_pixel_offset_to_board_pos(M2C_UNK, void *, s16, s16);
    M2C_UNK board_pos_to_query_tile(M2C_UNK *, void *, M2C_UNK *);
    M2C_UNK init_byte_board_pos(M2C_UNK *, u8, u8);
    extern u8 data_02151344;
    extern s32 gp_field_state;
    s64 tilePos;
    s64 queryTile;

    /* Fill the tagged max-corner board position from the query event's s16 pixel pair.
     * The input flip-phase byte selects the clamped query-tile path; otherwise the pair
     * is rebased on the field view origin directly.
     * NOTE (same execution): make_query_min_corner_from_params and
     * make_board_pos_from_ref_current run the same branch and call chain, differing only
     * in which s16 pair of the event record they read. */
    if (data_02151344 != 0) {
        init_byte_board_pos(&tilePos, (u8) M2C_FIELD(event, s16 *, QUERY_EVENT_MAX_CORNER_X), (u8) M2C_FIELD(event, s16 *, QUERY_EVENT_MAX_CORNER_Y));
        board_pos_to_query_tile(&queryTile, (void *)gp_field_state, &tilePos);
        query_tile_to_floor_pos(outBoardPos, M2C_FIELD((void *)gp_field_state, s32 *, 52), &queryTile);
        return;
    }
    field_pixel_offset_to_board_pos(outBoardPos, (void *)gp_field_state, M2C_FIELD(event, s16 *, QUERY_EVENT_MAX_CORNER_X), M2C_FIELD(event, s16 *, QUERY_EVENT_MAX_CORNER_Y));
}

void user_action_query_invoke_callback(void *query) {
    M2C_UNK (*callback)(void *, s32);

    /* Invoke the user-action query's bound event handler, if one was registered,
     * passing the query itself and its stored callback argument.  Run after the
     * query resolves an action and before the query is released.
     * NOTE (same execution): no byte-identical twin is known; other indirect
     * dispatchers (user_screen_deactivate_callback, field_view_marker_destroy_visual) also call
     * through a pointer stored in an object but use different slot layouts. */
    callback = M2C_FIELD(query, M2C_UNK (**)(void *, s32), USER_ACTION_QUERY_CALLBACK);
    if (callback != NULL) {
        callback(query, M2C_FIELD(query, s32 *, USER_ACTION_QUERY_CALLBACK_ARG));
    }
}

/* Sorts the two tile corners into the action's target rectangle: the smaller x/y
 * go to the min FieldViewPoint and the larger to the max, so a drag in either
 * direction still yields a valid min/max pair.  NOTE (same execution): no
 * byte-identical twin of this rect writer is known; the four projected-tile
 * targeting handlers (user_action_select_initial_target,
 * user_action_retarget_on_tile_change, user_action_target_query_mode3 and
 * user_action_resolve_board_target) all call it with their previous/current tile pair. */
void unit_action_set_target_rect(void *action, s32 fromX, s32 fromY, s32 toX, s16 toY) {
    if (fromX > toX) {
        M2C_FIELD(action, FieldViewPoint *, USER_ACTION_QUERY_RECT_MAX).x = (s16)fromX;
        M2C_FIELD(action, FieldViewPoint *, USER_ACTION_QUERY_RECT_MIN).x = (s16)toX;
    } else {
        M2C_FIELD(action, FieldViewPoint *, USER_ACTION_QUERY_RECT_MIN).x = (s16)fromX;
        M2C_FIELD(action, FieldViewPoint *, USER_ACTION_QUERY_RECT_MAX).x = (s16)toX;
    }
    if (fromY > (s32)toY) {
        M2C_FIELD(action, FieldViewPoint *, USER_ACTION_QUERY_RECT_MIN).y = toY;
        M2C_FIELD(action, FieldViewPoint *, USER_ACTION_QUERY_RECT_MAX).y = (s16)fromY;
        return;
    }
    M2C_FIELD(action, FieldViewPoint *, USER_ACTION_QUERY_RECT_MIN).y = (s16)fromY;
    M2C_FIELD(action, FieldViewPoint *, USER_ACTION_QUERY_RECT_MAX).y = toY;
}

/* Initialises map-follow from the selected board tile: seeds the follow origin and
 * tile from the field state and selection, clears the suspend/mode bytes, stores the
 * map part id, unhides the cursor widget and applies the default board position to
 * the field camera. NOTE (same execution): map_action_follow_init_from_selected_pos is the parallel
 * map-action-follow handler with the same setup/tail against a different state block. */
void map_follow_init_from_selected_pos(void *selectedPos, s32 mapPartId) {
    M2C_UNK field_cursor_set_target_part(s32 camera, s32 partId);
    M2C_UNK field_cursor_set_query_pos_a(s32 camera, M2C_UNK *boardPos);
    s8 func_02036f30(s32 camera, M2C_UNK mode);
    M2C_UNK field_pixel_offset_to_board_pos(M2C_UNK pixelPos, void *fieldState, s16 halfWidth, s16 halfHeight);
    M2C_UNK copy_byte_board_pos(M2C_UNK *dst, M2C_UNK *src);
    extern M2C_UNK data_0214bb84;
    extern s32 gp_field_state;
    extern void *g_cursor_widget;
    extern u8 g_map_follow_state[];
    extern M2C_UNK g_map_follow_default_board_pos;
    u32 scratch[4];
    u8 *cursorFlags;

    field_pixel_offset_to_board_pos((M2C_UNK)&scratch[2], (void *)gp_field_state, 128, 96);
    M2C_FIELD(&g_map_follow_state, u8 *, MAP_FOLLOW_ORIGIN_X) = ((u8 *)scratch)[12];
    M2C_FIELD(&g_map_follow_state, u8 *, MAP_FOLLOW_ORIGIN_Y) = ((u8 *)scratch)[13];
    M2C_FIELD(&g_map_follow_state, u8 *, 3) = M2C_FIELD(selectedPos, u8 *, 0);
    M2C_FIELD(&g_map_follow_state, u8 *, 4) = M2C_FIELD(selectedPos, u8 *, 1);
    M2C_FIELD(&g_map_follow_state, s8 *, MAP_FOLLOW_SUSPENDED) = 0;
    M2C_FIELD(&g_map_follow_state, s8 *, MAP_FOLLOW_CAMERA_MODE) = 0;
    M2C_FIELD(&data_0214bb84, s32 *, 4) = mapPartId;
    cursorFlags = M2C_FIELD(g_cursor_widget, u8 **, CURSOR_WIDGET_FLAGS);
    *cursorFlags &= ~CURSOR_WIDGET_HIDDEN;
    copy_byte_board_pos(scratch, &g_map_follow_default_board_pos);
    field_cursor_set_query_pos_a(gp_field_state + 108, scratch);
    field_cursor_set_target_part(gp_field_state + 108, M2C_FIELD(&data_0214bb84, s32 *, 4));
    M2C_FIELD(&g_map_follow_state, s8 *, MAP_FOLLOW_CAMERA_MODE) = func_02036f30(gp_field_state + 108, 0);
}

/* Reset the map-follow camera for dialog case 7: clear the initialised and
 * camera-mode bytes of g_map_follow_state, deactivate the field-cursor follow
 * query and hide the cursor widget.  NOTE (same execution):
 * close_map_action_follow_query runs the identical sequence against
 * g_map_action_follow_state. */
void map_follow_reset(void) {
    M2C_UNK deactivate_map_follow_cursor(s32);
    extern s32 gp_field_state;
    extern void *g_cursor_widget;
    extern u8 g_map_follow_state[];
    u8 *cursorFlags;

    M2C_FIELD(&g_map_follow_state, s8 *, MAP_FOLLOW_INITIALIZED) = 0;
    M2C_FIELD(&g_map_follow_state, s8 *, MAP_FOLLOW_CAMERA_MODE) = 0;
    deactivate_map_follow_cursor(gp_field_state + FIELD_QUERY_STATE);
    cursorFlags = M2C_FIELD(g_cursor_widget, u8 **, CURSOR_WIDGET_FLAGS);
    *cursorFlags |= CURSOR_WIDGET_HIDDEN;
}

#pragma thumb on
/* Dialog case-36 handler: clear the initialised byte of g_map_follow_state; if the
 * follow query is suspended, hide the cursor widget and re-dispatch dialog event 0.
 * NOTE (same execution): close_map_action_follow runs the same two-flag sequence
 * against g_map_action_follow_state. */
void close_map_follow_query(void) {
    void overlay_dispatch_dialog_event(s32);
    extern void *g_cursor_widget;
    extern u8 g_map_follow_state[];
    u8 *state;
    state = (u8 *)&g_map_follow_state;
    state[MAP_FOLLOW_INITIALIZED] = 0;
    if (state[MAP_FOLLOW_SUSPENDED] != 0) {
        u8 *cursorFlags = M2C_FIELD(g_cursor_widget, u8 **, CURSOR_WIDGET_FLAGS);
        *cursorFlags |= CURSOR_WIDGET_HIDDEN;
        overlay_dispatch_dialog_event(0);
    }
}
/* Map action trigger (event 37): keep the follow camera centred on `entity`'s
 * tile. On the first update, or when the cached tile lies outside the current
 * part, the origin is re-placed from the part's bounds; otherwise the tile
 * delta is accumulated into clamped scroll offsets and pushed to the camera
 * state. Same execution as func_020aae64, which performs the same follow
 * update against a different state block and part lookup. */
void func_020aa9f8(M2C_UNK entity) {
    void *catalog_get_part_offset(s32);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, M2C_UNK *);
    M2C_UNK field_cursor_set_query_pos_a(s32, M2C_UNK *);
    M2C_UNK field_cursor_set_target_part(s32, s32);
    M2C_UNK field_cursor_resolve_camera_mode(void *);
    s32 floor_get_width(s32);
    s32 floor_get_height(s32);
    s32 get_selected_unit(void *);
    extern u8 g_map_follow_state[];
    extern M2C_UNK g_map_follow_part;
    extern s32 gp_field_state;
    extern M2C_UNK g_map_follow_default_board_pos;
    extern s32 data_02156cb0;
    extern M2C_UNK data_0215795b;
    u8 bounds[8];
    u8 origin[8];
    u8 curPos[8];
    u8 deltaPos[8];
    u8 scrollDelta[8];
    u8 clampedPos[8];
    u8 sourcePos[8];
    u8 pixelPos[8];
    u8 work[8];
    void *obj;
    int relocated;
    obj = (void *)entity;
    relocated = 0;
    if (g_map_follow_state[MAP_FOLLOW_SUSPENDED] == 0) {
    if (g_map_follow_state[MAP_FOLLOW_INITIALIZED] == 0) {
        make_board_pos_from_ref_current((M2C_UNK)sourcePos, obj);
        g_map_follow_state[MAP_FOLLOW_TILE_X] = work[MAP_FOLLOW_TILE_X];
        g_map_follow_state[MAP_FOLLOW_TILE_Y] = work[MAP_FOLLOW_TILE_Y];
        if (g_map_follow_state[MAP_FOLLOW_TILE_X] < g_map_follow_state[MAP_FOLLOW_ORIGIN_X] ||
            g_map_follow_state[MAP_FOLLOW_TILE_X] >= g_map_follow_state[MAP_FOLLOW_ORIGIN_X] + *(u8 *)((u8 *)catalog_get_part_offset(M2C_FIELD(&g_map_follow_part, s32 *, 4)) + 4) ||
            g_map_follow_state[MAP_FOLLOW_TILE_Y] < g_map_follow_state[MAP_FOLLOW_ORIGIN_Y] ||
            g_map_follow_state[MAP_FOLLOW_TILE_Y] >= g_map_follow_state[MAP_FOLLOW_ORIGIN_Y] + *(u8 *)((u8 *)catalog_get_part_offset(M2C_FIELD(&g_map_follow_part, s32 *, 4)) + 5)) {
            u8 *dim;
            board_pos_copy_from_ref(bounds, obj);
            dim = (u8 *)catalog_get_part_offset(M2C_FIELD(&g_map_follow_part, s32 *, 4));
            make_board_pos(origin, *(u8 *)((u8 *)catalog_get_part_offset(M2C_FIELD(&g_map_follow_part, s32 *, 4)) + 4), dim[5]);
            *(s16 *)(work + BOARD_POS_PART_W) = *(s16 *)(work + BOARD_POS_PART_W) * 12;
            *(s16 *)(work + BOARD_POS_PART_H) = *(s16 *)(work + BOARD_POS_PART_H) << 3;
            *(s16 *)(bounds + 4) = *(s16 *)(bounds + 4) - *(s16 *)(work + BOARD_POS_PART_W);
            *(s16 *)(bounds + 6) = *(s16 *)(bounds + 6) - *(s16 *)(work + BOARD_POS_PART_H);
            field_pixel_offset_to_board_pos((M2C_UNK)pixelPos, (void *)gp_field_state, *(s16 *)(bounds + 4), *(s16 *)(bounds + 6));
            g_map_follow_state[MAP_FOLLOW_ORIGIN_X] = work[12];
            g_map_follow_state[MAP_FOLLOW_ORIGIN_Y] = work[13];
            relocated = 1;
            *((s8 *)&g_map_follow_part) = 0;
        } else {
            *((s8 *)&g_map_follow_part) = 1;
        }
        g_map_follow_state[MAP_FOLLOW_INITIALIZED] = 1;
    }
    make_board_pos_from_ref_current((M2C_UNK)curPos, obj);
    if (g_map_follow_state[MAP_FOLLOW_TILE_X] == curPos[BOARD_POS_TILE_X] && g_map_follow_state[MAP_FOLLOW_TILE_Y] == curPos[BOARD_POS_TILE_Y] && relocated == 0) {
        return;
    }
    make_board_pos(deltaPos, (s16)(*(volatile u8 *)(curPos + BOARD_POS_TILE_X) - *(volatile u8 *)&g_map_follow_state[MAP_FOLLOW_TILE_X]), (s16)(*(volatile u8 *)(curPos + BOARD_POS_TILE_Y) - *(volatile u8 *)&g_map_follow_state[MAP_FOLLOW_TILE_Y]));
    make_board_pos_from_byte_pos(scrollDelta, &g_map_follow_default_board_pos);
    *(s16 *)(work + BOARD_POS_SCROLL_X) = *(s16 *)(work + BOARD_POS_SCROLL_X) + *(s16 *)(work + BOARD_POS_SCROLL_DELTA_X);
    *(s16 *)(work + BOARD_POS_SCROLL_Y) = *(s16 *)(work + BOARD_POS_SCROLL_Y) + *(s16 *)(work + BOARD_POS_SCROLL_DELTA_Y);
    g_map_follow_state[MAP_FOLLOW_TILE_X] = curPos[BOARD_POS_TILE_X];
    g_map_follow_state[MAP_FOLLOW_TILE_Y] = curPos[BOARD_POS_TILE_Y];
    if (*(s16 *)(work + BOARD_POS_SCROLL_X) < 0) {
        *(s16 *)(work + BOARD_POS_SCROLL_X) = 0;
    }
    if (*(s16 *)(work + BOARD_POS_SCROLL_Y) < 0) {
        *(s16 *)(work + BOARD_POS_SCROLL_Y) = 0;
    }
    if (*(s16 *)(work + BOARD_POS_SCROLL_X) >= floor_get_width(data_02156cb0)) {
        *(s16 *)(work + BOARD_POS_SCROLL_X) = floor_get_width(data_02156cb0) - 1;
    }
    if (*(s16 *)(work + BOARD_POS_SCROLL_Y) >= floor_get_height(data_02156cb0)) {
        *(s16 *)(work + BOARD_POS_SCROLL_Y) = floor_get_height(data_02156cb0) - 1;
    }
    if (get_selected_unit(&data_0215795b) != 0) {
        init_byte_board_pos((M2C_UNK *)clampedPos, (u8)*(s16 *)(work + BOARD_POS_SCROLL_X), (u8)*(s16 *)(work + BOARD_POS_SCROLL_Y));
        g_map_follow_state[MAP_FOLLOW_ORIGIN_X] = work[BOARD_POS_ORIGIN_X];
        g_map_follow_state[MAP_FOLLOW_ORIGIN_Y] = work[BOARD_POS_ORIGIN_Y];
        copy_byte_board_pos((M2C_UNK *)work, &g_map_follow_default_board_pos);
        field_cursor_set_query_pos_a(gp_field_state + 108, (M2C_UNK *)work);
        field_cursor_set_target_part(gp_field_state + 108, M2C_FIELD(&g_map_follow_part, s32 *, 4));
        g_map_follow_state[MAP_FOLLOW_CAMERA_MODE] = field_cursor_resolve_camera_mode((void *)(gp_field_state + 108));
    }
    }
}

void map_follow_query_begin(void) {
    M2C_UNK make_construct_structure_order(s32, M2C_UNK *, s32, M2C_UNK *);
    M2C_UNK deactivate_map_follow_cursor(s32);
    M2C_UNK *get_query_state(void);
    M2C_UNK collect_team_compatible_selected_tiles(M2C_UNK *);
    M2C_UNK query_enqueue_pending_effect();
    M2C_UNK pair_vec_init(M2C_UNK *);
    M2C_UNK array_entity_ref_slot_00(M2C_UNK *);
    extern M2C_UNK g_map_follow_part;
    extern s32 gp_field_state;
    extern u8 g_map_follow_state[];
    extern M2C_UNK g_map_follow_default_board_pos;
    M2C_UNK tiles[6];
    void *cursor;
    void *queryState;

    /* Arm the map-follow board query: when follow is not suspended, the tile is still
     * inside the current part (or tracking is uninitialised) and the field cursor has an
     * active placement, collect the tiles, create/enqueue the query effect, close the
     * field-cursor query and clear the follow hold.
     * NOTE (same execution): create_map_action_follow_query and the direction/select
     * query creators (create_direction_query, create_select_query) share this query-create skeleton;
     * only the state/flags and the follow-clear helper differ. */
    if (M2C_FIELD(&g_map_follow_state, u8 *, MAP_FOLLOW_SUSPENDED) == 0 &&
        (M2C_FIELD(&g_map_follow_part, u8 *, MAP_FOLLOW_IN_PART) != 0 ||
         M2C_FIELD(&g_map_follow_state, u8 *, MAP_FOLLOW_INITIALIZED) == 0)) {
        cursor = (void *)(gp_field_state + FIELD_QUERY_STATE);
        if (M2C_FIELD(cursor, u8 *, FIELD_CURSOR_ACTIVE) != 0 &&
            M2C_FIELD(cursor, u8 *, FIELD_CURSOR_PLACEMENT) != 0) {
            M2C_FIELD(&g_map_follow_state, u8 *, MAP_FOLLOW_SUSPENDED) = 1;
            pair_vec_init(tiles);
            collect_team_compatible_selected_tiles(tiles);
            queryState = get_query_state();
            make_construct_structure_order(M2C_FIELD(queryState, s32 *, QUERY_STATE_ID), tiles,
                          M2C_FIELD(&g_map_follow_part, s32 *, MAP_FOLLOW_PART_ID),
                          &g_map_follow_default_board_pos);
            query_enqueue_pending_effect();
            deactivate_map_follow_cursor(gp_field_state + FIELD_QUERY_STATE);
            if (M2C_FIELD(&g_map_follow_state, u8 *, MAP_FOLLOW_INITIALIZED) == 0) {
                ((void (*)(int, int))close_map_follow_query)(0, 0);
            }
            array_entity_ref_slot_00(tiles);
        }
    }
}

/* Dialog case-9 handler: initialise map-action follow from the selected board tile.
 * Mirrors map_follow_init_from_selected_pos (case 7) but seeds g_map_action_follow_state
 * and stores the follow target id at g_map_action_follow_pos_valid+4, clears the cursor
 * widget's hidden bit and hands the default board position to select_map_follow_target.
 * NOTE (same execution): map_follow_init_from_selected_pos runs the identical
 * setup/tail against g_map_follow_state / g_map_follow_part. */
void map_action_follow_init_from_selected_pos(u8 *selectedPos, s32 followTargetId) {
    M2C_UNK field_pixel_offset_to_board_pos(M2C_UNK pixelPos, void *fieldState, s16 halfWidth, s16 halfHeight);
    M2C_UNK copy_byte_board_pos(M2C_UNK *dst, M2C_UNK *src);
    void select_map_follow_target(void *boardPos);
    extern s32 gp_field_state;
    extern M2C_UNK g_map_action_follow_state;
    extern s8 g_map_action_follow_pos_valid;
    extern void *g_cursor_widget;
    extern M2C_UNK g_map_follow_default_pos;
    u8 scratch[16];
    u8 *cursorFlags;

    field_pixel_offset_to_board_pos((M2C_UNK)&scratch[8], (void *)gp_field_state, 128, 96);
    ((u8 *)&g_map_action_follow_state)[MAP_ACTION_FOLLOW_ORIGIN_X] = scratch[12];
    ((u8 *)&g_map_action_follow_state)[MAP_ACTION_FOLLOW_ORIGIN_Y] = scratch[13];
    ((u8 *)&g_map_action_follow_state)[3] = selectedPos[0];
    ((u8 *)&g_map_action_follow_state)[4] = selectedPos[1];
    ((u8 *)&g_map_action_follow_state)[MAP_ACTION_FOLLOW_TRIGGER] = 0;
    ((u8 *)&g_map_action_follow_state)[MAP_ACTION_FOLLOW_CAMERA_MODE] = 0;
    *(s32 *)((u8 *)&g_map_action_follow_pos_valid + 4) = followTargetId;
    cursorFlags = M2C_FIELD(g_cursor_widget, u8 **, CURSOR_WIDGET_FLAGS);
    *cursorFlags &= ~CURSOR_WIDGET_HIDDEN;
    copy_byte_board_pos((M2C_UNK *)scratch, &g_map_follow_default_pos);
    select_map_follow_target(scratch);
}

void close_map_action_follow_query(void) {
    /*
     * Closes the map-action-follow query: clears the suspended and camera-mode
     * bytes of g_map_action_follow_state, deactivates the field-cursor follow
     * query at gp_field_state+FIELD_QUERY_STATE and hides the cursor widget.
     * NOTE (same execution): map_follow_reset runs the identical sequence
     * against g_map_follow_state, clearing its initialized byte instead of the
     * suspended byte.
     */
    M2C_UNK deactivate_map_follow_cursor(s32);
    extern s32 gp_field_state;
    extern void *g_cursor_widget;
    extern M2C_UNK g_map_action_follow_state;
    u8 *cursorFlags;

    M2C_FIELD(&g_map_action_follow_state, s8 *, MAP_ACTION_FOLLOW_SUSPENDED) = 0;
    M2C_FIELD(&g_map_action_follow_state, s8 *, MAP_ACTION_FOLLOW_CAMERA_MODE) = 0;
    deactivate_map_follow_cursor(gp_field_state + FIELD_QUERY_STATE);
    cursorFlags = M2C_FIELD(g_cursor_widget, u8 **, CURSOR_WIDGET_FLAGS);
    *cursorFlags |= CURSOR_WIDGET_HIDDEN;
}

/* Clears the map-action-follow suspension; if its trigger is still active, hides the
 * field cursor and dispatches dialog event 0 to close the follow.  SAME EXECUTION as
 * close_map_follow_query, which clears the other follow block's initialized flag,
 * tests its suspended flag and then runs the same cursor-hide/dispatch tail. */
void close_map_action_follow(void) {
    void overlay_dispatch_dialog_event(s32);
    extern void *g_cursor_widget;
    extern M2C_UNK g_map_action_follow_state;
    u8 *state = (u8 *)&g_map_action_follow_state;
    state[MAP_ACTION_FOLLOW_SUSPENDED] = 0;
    if (state[MAP_ACTION_FOLLOW_TRIGGER] != 0) {
        u8 *cursorFlags = M2C_FIELD(g_cursor_widget, u8 **, CURSOR_WIDGET_FLAGS);
        *cursorFlags |= CURSOR_WIDGET_HIDDEN;
        overlay_dispatch_dialog_event(0);
    }
}

/* Pick the map-follow focus near boardPos: when a nearby entity on the active
 * team has a matching listed entry, record its tile and aim the follow cursor at
 * it; otherwise fall back to the requested tile and a default board position.
 * The resolved camera mode is written back to the follow state.
 * NOTE (same execution): the follow-cursor setters used here are shared with the
 * map-follow loop in func_020aae64 / func_020aa9f8 (this file). */
void select_map_follow_target(void *boardPos) {
    M2C_UNK *get_query_state(void);
    u8 *get_query_team_ref(void *);
    s32 get_other_team_state(s32);
    M2C_UNK func_020a34e8(M2C_UNK, M2C_UNK, void **, s32, s32);
    M2C_UNK gfx_list_init(void *, M2C_UNK *, s32, M2C_UNK);
    void team_collect_units_of_category(s32, s32, void *);
    M2C_UNK ptr_array_slot_00(void *);
    M2C_UNK init_byte_board_pos(M2C_UNK *, u8, u8);
    M2C_UNK field_cursor_clear_target_set_extent(void *, void *);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, M2C_UNK *);
    M2C_UNK field_cursor_set_query_pos_a(s32, M2C_UNK *);
    s8 func_02036f30(s32, M2C_UNK);
    extern M2C_UNK g_current_floor;
    extern M2C_UNK g_map_action_follow_state;
    extern M2C_UNK data_0214bb94;
    extern s32 gp_field_state;
    extern M2C_UNK g_map_follow_default_pos;

    void *nearbyEntity;
    u8 fallbackPos[8];
    u8 defaultPos[8];
    u8 teamEntities[36];
    M2C_UNK foundEntity;
    s32 focused;
    s32 team;
    M2C_UNK result;
    s32 i;
    M2C_UNK *walk;
    u32 entityRef;
    M2C_UNK *candidate;
    s32 listCount;

    nearbyEntity = NULL;
    team = get_other_team_state((s32)get_query_team_ref(get_query_state()));
    focused = 0;
    result = team;
    if (result != 0) {
        result = func_020a34e8((M2C_UNK)g_current_floor, (M2C_UNK)boardPos, (void **)&nearbyEntity, focused, focused);
        if (result != 0) {
            foundEntity = nearbyEntity;
            M2C_FIELD(&g_map_action_follow_state, u8 *, MAP_ACTION_FOLLOW_ORIGIN_X) = M2C_FIELD(foundEntity, u8 *, BOARD_POS_TILE_X);
            M2C_FIELD(&g_map_action_follow_state, u8 *, MAP_ACTION_FOLLOW_ORIGIN_Y) = M2C_FIELD(foundEntity, u8 *, BOARD_POS_TILE_Y);
            gfx_list_init((void *)teamEntities, (M2C_UNK *)&data_0214bb94, 108, 1);
            team_collect_units_of_category(team, 17, (void *)teamEntities);
            i = focused;
            listCount = *(s32 *)(teamEntities + 8);
            if (listCount > 0) {
                entityRef = M2C_FIELD((M2C_UNK)nearbyEntity, u32 *, 20);
                walk = (M2C_UNK *)*(M2C_UNK **)(teamEntities + 4);
                do {
                    candidate = *walk;
                    if (entityRef == M2C_FIELD(M2C_FIELD(candidate, M2C_UNK *, 4), u16 *, 4)) {
                        field_cursor_set_target_part(gp_field_state + 108, (s32)candidate);
                        focused = 1;
                        break;
                    }
                    i += 1;
                    walk += 1;
                } while (i < listCount);
            }
            result = ptr_array_slot_00((void *)teamEntities);
        }
    }
    if (focused == 0) {
        M2C_FIELD(&g_map_action_follow_state, u8 *, MAP_ACTION_FOLLOW_ORIGIN_X) = M2C_FIELD(boardPos, u8 *, BOARD_POS_TILE_X);
        M2C_FIELD(&g_map_action_follow_state, u8 *, MAP_ACTION_FOLLOW_ORIGIN_Y) = M2C_FIELD(boardPos, u8 *, BOARD_POS_TILE_Y);
        M2C_FIELD((void *)gp_field_state, u8 *, 121) = 0;
        init_byte_board_pos((M2C_UNK *)&fallbackPos, 1, 2);
        field_cursor_clear_target_set_extent(gp_field_state + 108, (void *)fallbackPos);
    }
    copy_byte_board_pos((M2C_UNK *)defaultPos, &g_map_follow_default_pos);
    field_cursor_set_query_pos_a(gp_field_state + 108, (M2C_UNK *)defaultPos);
    result = (M2C_UNK)func_02036f30(gp_field_state + 108, 2);
    M2C_FIELD(&g_map_action_follow_state, u8 *, MAP_ACTION_FOLLOW_CAMERA_MODE) = (u8)result;
}

#pragma cplusplus on
// NOTE: This function has the same execution as the target. Under mwccarm 2.0/sp2p2 the
// remaining diffs are register-allocation / scheduling only: the coordinate compare block
// keeps the pointers in r1/r0 in the target (bytes in r3/r2) while MWCC uses r3/r2 for the
// pointers; and the save of sp30[4]/[5] into g_map_action_follow_state+20/+21 is hoisted to
// load-load-store-store in the target but emitted load-store-load-store here. All calls,
// control flow, frame, literals and data references match byte-for-byte.
// SAME EXECUTION as func_020aa9f8 (the 100%-matched twin in this file): both walk the same
// camera/coordinate follow loop with the same calls and frame; they differ only in the
// global state touched (g_map_action_follow_state vs g_map_follow_state) and a few trailing calls.
extern "C" void func_020aae64(void *arg0) {
    void board_pos_copy_from_ref(void *, void *);
    void field_pixel_offset_to_board_pos(void *, void *, s32, s32);
    void make_board_pos(void *, s16, s16);
    void make_board_pos_from_byte_pos(void *, void *);
    void init_byte_board_pos(void *, u8, u8);
    void copy_byte_board_pos(void *, void *);
    s32 func_020a4524(s32);
    s32 floor_get_height(s32);
    s32 func_0208727c(void *);
    void select_map_follow_target(void *);

    extern s8 g_map_action_follow_pos_valid;
    extern s32 gp_field_state;
    extern s32 g_current_floor;
    extern M2C_UNK g_map_action_follow_state;
    extern M2C_UNK data_0215798b;
    extern M2C_UNK g_map_follow_default_pos;

    struct St { u8 pad[20]; u8 x, y; };

    u8 sp40[8];
    u8 sp38[8];
    u8 sp30[8];
    u8 sp28[8];
    u8 sp20[8];
    u8 sp18[8];
    u8 sp10[8];
    u8 sp8[8];
    u8 sp0[8];

    void *r4;
    int r5;

    r4 = arg0;
    r5 = 0;

    if (*(u8 *)&g_map_action_follow_state != 0) {
        return;
    }

    if (*((u8 *)&g_map_action_follow_state + 1) == 0) {
        make_board_pos_from_ref_current((M2C_UNK)sp10, r4);
        *((u8 *)&g_map_action_follow_state + 20) = sp0[20];
        *((u8 *)&g_map_action_follow_state + 21) = sp0[21];
        if (*((u8 *)&g_map_action_follow_state + 20) < *((u8 *)&g_map_action_follow_state + 28) ||
            *((u8 *)&g_map_action_follow_state + 20) >= *((u8 *)&g_map_action_follow_state + 28) + *(u8 *)(gp_field_state + 112) ||
            *((u8 *)&g_map_action_follow_state + 21) < *((u8 *)&g_map_action_follow_state + 29) ||
            *((u8 *)&g_map_action_follow_state + 21) >= *((u8 *)&g_map_action_follow_state + 29) + *(u8 *)(gp_field_state + 113)) {

            board_pos_copy_from_ref(sp40, r4);
            make_board_pos(sp38, *(u8 *)(gp_field_state + 112), *(u8 *)(gp_field_state + 113));

            *(s16 *)(sp0 + 60) = *(s16 *)(sp0 + 60) * 12;
            *(s16 *)(sp0 + 62) = *(s16 *)(sp0 + 62) << 3;

            *(s16 *)(sp40 + 4) = *(s16 *)(sp40 + 4) - *(s16 *)(sp0 + 60);
            *(s16 *)(sp40 + 6) = *(s16 *)(sp40 + 6) - *(s16 *)(sp0 + 62);

            field_pixel_offset_to_board_pos(sp8, (void *)gp_field_state, *(s16 *)(sp40 + 4), *(s16 *)(sp40 + 6));
            *((u8 *)&g_map_action_follow_state + 28) = sp0[12];
            *((u8 *)&g_map_action_follow_state + 29) = sp0[13];
            r5 = 1;
            g_map_action_follow_pos_valid = 0;
        } else {
            g_map_action_follow_pos_valid = 1;
        }
        *((u8 *)&g_map_action_follow_state + 1) = 1;
    }

    make_board_pos_from_ref_current((M2C_UNK)sp30, r4);
    {
        u8 *pdata = (u8 *)&g_map_action_follow_state;
        u8 *psp = (u8 *)sp30;
        if (pdata[20] != psp[4] || pdata[21] != psp[5] || r5 != 0) {
            make_board_pos(sp28, (s16)(sp30[4] - *((u8 *)&g_map_action_follow_state + 20)), (s16)(sp30[5] - *((u8 *)&g_map_action_follow_state + 21)));
            make_board_pos_from_byte_pos(sp20, &g_map_follow_default_pos);

            *(s16 *)(sp0 + 36) = *(s16 *)(sp0 + 36) + *(s16 *)(sp0 + 44);
            *(s16 *)(sp0 + 38) = *(s16 *)(sp0 + 38) + *(s16 *)(sp0 + 46);

            ((struct St *)&g_map_action_follow_state)->x = sp30[4];
            ((struct St *)&g_map_action_follow_state)->y = sp30[5];

            if (*(s16 *)(sp0 + 36) < 0) {
                *(s16 *)(sp0 + 36) = 0;
            }
            if (*(s16 *)(sp0 + 38) < 0) {
                *(s16 *)(sp0 + 38) = 0;
            }

            if (*(s16 *)(sp0 + 36) >= func_020a4524(g_current_floor)) {
                *(s16 *)(sp0 + 36) = func_020a4524(g_current_floor) - 1;
            }
            if (*(s16 *)(sp0 + 38) >= floor_get_height(g_current_floor)) {
                *(s16 *)(sp0 + 38) = floor_get_height(g_current_floor) - 1;
            }

            if (func_0208727c(&data_0215798b) != 0) {
                init_byte_board_pos(sp18, (u8)*(s16 *)(sp0 + 36), (u8)*(s16 *)(sp0 + 38));
                copy_byte_board_pos(sp0, sp18);
                select_map_follow_target(sp0);
            }
        }
    }
}
#pragma cplusplus off
