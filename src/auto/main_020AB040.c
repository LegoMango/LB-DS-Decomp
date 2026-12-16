/* 25 functions from 0x020AB040 to 0x020ABEA4 (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on
void resolve_select_query_target(void *arg0);

typedef FieldViewPoint Vec020aba30;
#pragma cplusplus on
static inline bool camera_offset_is_zero(const s8 *p) {
    if (p[CAMERA_OFFSET_X] != 0)
        return false;
    if (p[CAMERA_OFFSET_Y] != 0)
        return false;
    return true;
}
#pragma cplusplus off

#pragma thumb on
/* Arm the board query driven by map-action-follow: when a trigger is pending,
 * the follow origin is still valid (or uninitialised), a camera mode and a
 * target are set, collect the selected tiles, create and enqueue the query
 * effect, close the field cursor and clear the follow hold.
 * NOTE (same execution): map_follow_query_begin runs this same query-create
 * skeleton for g_map_follow_state; create_direction_query and create_select_query use it for
 * the direction and select queries. */
void create_map_action_follow_query(void) {
    M2C_UNK make_construct_structure_order(s32, M2C_UNK *, s32, M2C_UNK *);
    M2C_UNK deactivate_map_follow_cursor(s32);
    void *get_query_state();
    M2C_UNK close_map_action_follow(M2C_UNK, M2C_UNK);
    M2C_UNK collect_team_compatible_selected_tiles(M2C_UNK *);
    M2C_UNK query_enqueue_pending_effect();
    M2C_UNK pair_vec_init(M2C_UNK *);
    M2C_UNK array_entity_ref_slot_00(M2C_UNK *);
    extern u8 g_map_action_follow_pos_valid;
    extern s32 gp_field_state;
    extern M2C_UNK g_map_action_follow_state;
    extern M2C_UNK g_map_follow_default_pos;
    M2C_UNK tiles[6];
    s32 targetId;
    void *queryState;
    if (M2C_FIELD(&g_map_action_follow_state, u8 *, MAP_ACTION_FOLLOW_TRIGGER) == 0 &&
        (g_map_action_follow_pos_valid != 0 || M2C_FIELD(&g_map_action_follow_state, u8 *, MAP_ACTION_FOLLOW_SUSPENDED) == 0) &&
        M2C_FIELD(&g_map_action_follow_state, u8 *, MAP_ACTION_FOLLOW_CAMERA_MODE) &&
        M2C_FIELD(gp_field_state, s32 *, FIELD_FOLLOW_TARGET)) {
        M2C_FIELD(&g_map_action_follow_state, u8 *, MAP_ACTION_FOLLOW_TRIGGER) = 1;
        ((void (*)(void *, int))pair_vec_init)(tiles, 1);
        collect_team_compatible_selected_tiles(tiles);
        targetId = M2C_FIELD(gp_field_state, s32 *, FIELD_FOLLOW_TARGET);
        queryState = get_query_state();
        make_construct_structure_order(M2C_FIELD(queryState, s32 *, 100), tiles, targetId, &g_map_follow_default_pos);
        query_enqueue_pending_effect();
        deactivate_map_follow_cursor(gp_field_state + FIELD_QUERY_STATE);
        if (M2C_FIELD(&g_map_action_follow_state, u8 *, MAP_ACTION_FOLLOW_SUSPENDED) == 0)
            close_map_action_follow(0, 0);
        array_entity_ref_slot_00(tiles);
    }
}
/* Dialog case-10 handler: initialise the drag-direction query from the selected board
 * tile. Copies the selected tile's two coordinate bytes into the query state's
 * selected-ref slots, clears the armed and active flags, and stores the move-order
 * target id. NOTE (same execution): select_query_init_from_selected_pos runs this same init sequence on
 * g_select_query_state (case 8) for the mode-1 select query. */
void direction_query_init_from_selected_pos(void *selectedPos, s32 targetId) {
    extern s32 g_direction_query_target;
    extern M2C_UNK g_direction_query_state;
    M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_SELECTED_REF) = (u8)M2C_FIELD(selectedPos, u8 *, 0);
    M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_SELECTED_REF + 1) = (u8)M2C_FIELD(selectedPos, u8 *, 1);
    M2C_FIELD(&g_direction_query_state, s8 *, DIR_QUERY_ACTIVE) = 0;
    M2C_FIELD(&g_direction_query_state, s8 *, DIR_QUERY_ARMED) = 0;
    g_direction_query_target = targetId;
}

#pragma thumb on
void dialog_close_direction_query(void) {
    M2C_UNK deactivate_map_follow_cursor(s32);
    M2C_UNK overlay_dispatch_dialog_event(M2C_UNK);
    extern s32 gp_field_state;
    extern M2C_UNK g_direction_query_state;

    /* Close the drag-direction query sub-screen (overlay state 10): disarm the
     * query, close the field follow cursor, and if a query was armed again in the
     * meantime dispatch event 0 and disarm once more. NOTE (same execution):
     * func_020ab354 runs this same close sequence on g_select_query_state for
     * overlay state 8. */
    M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_ARMED) = 0;
    deactivate_map_follow_cursor(gp_field_state + FIELD_QUERY_STATE);
    if (M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_ARMED) != 0) {
        overlay_dispatch_dialog_event(0);
        M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_ARMED) = 0;
    }
}

#pragma thumb on
void compute_direction_offset_pos(void *arg0) {
    M2C_UNK copy_byte_board_pos(void *, void *);
    s32 abs_i32(s32);
    extern M2C_UNK g_direction_query_state;
    extern M2C_UNK g_direction_query_default_pos;
    ByteBoardPos scratch_pos;
    s32 abs_x_delta;
    s32 vertical_axis;

    /* Seed the output and a scratch board position from the query default, then
     * move one of them three tiles from the drag start along the dominant axis:
     * -3 into the output when dragging toward smaller tile coordinates, +3 into
     * the scratch otherwise. NOTE (same execution): the dominant-axis choice
     * repeats the abs(current-start) comparison that
     * resolve_direction_query_target makes on these same FIRST/CURRENT_POS bytes
     * just before calling this. */
    vertical_axis = 0;
    abs_x_delta = abs_i32(M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_CURRENT_POS) -
                          M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_FIRST_POS));
    if (abs_x_delta < abs_i32(M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_CURRENT_POS + 1) -
                              M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_FIRST_POS + 1))) {
        vertical_axis = 1;
    }
    copy_byte_board_pos(arg0, &g_direction_query_default_pos);
    copy_byte_board_pos(&scratch_pos, &g_direction_query_default_pos);
    if (vertical_axis != 0) {
        if ((u8)M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_CURRENT_POS + 1) <
            (u8)M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_FIRST_POS + 1)) {
            M2C_FIELD(arg0, u8 *, BOARD_POS_TILE_Y) = M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_FIRST_POS + 1) - 3;
            return;
        }
        M2C_FIELD(&scratch_pos, u8 *, BOARD_POS_TILE_Y) = M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_FIRST_POS + 1) + 3;
        return;
    }
    if ((u8)M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_CURRENT_POS) <
        (u8)M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_FIRST_POS)) {
        M2C_FIELD(arg0, u8 *, BOARD_POS_TILE_X) = M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_FIRST_POS) - 3;
        return;
    }
    M2C_FIELD(&scratch_pos, u8 *, BOARD_POS_TILE_X) = M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_FIRST_POS) + 3;
}

#pragma thumb on
/* Dialog-overlay drag handler (event 48): record the gesture's start/current tiles,
 * then, once a unit is selected and the tiles have moved, pick the other-team entity
 * whose axis matches the dominant drag direction and arm a mode-3 board query at a
 * tile offset three steps from the start.  NOTE (same execution): the wrapper
 * direction_query_drag_handler tail-calls this handler; resolve_select_query_target tracks the same two tiles for
 * a mode-1 query instead. */
void resolve_direction_query_target(void *event) {
    M2C_UNK make_board_pos_from_ref_current(void *, void *);
    s32 get_selected_unit(void *);
    s32 abs_i32(s32);
    void *get_query_state();
    s32 get_query_team_ref(void);
    void *get_other_team_state(void);
    void gfx_list_init(void *, void *, s32, s32);
    void team_collect_units_of_category(void *, s32, void *);
    void ptr_array_slot_00(void *);
    M2C_UNK copy_byte_board_pos(void *, void *);
    M2C_UNK field_cursor_set_query_pos_a(s32, void *);
    M2C_UNK field_cursor_set_target_part(s32, s32);
    M2C_UNK func_02036f30(s32, s32);
    extern M2C_UNK g_direction_query_state;
    extern u16 data_021579ce;
    extern s32 g_direction_query_target, gp_field_state;
    extern M2C_UNK data_0214bb9c;
    u8 targets[36], offset_pos[8], first_pos[8], current_pos[8], query_pos[8];
    s32 captured_first, axis, delta, i;
    void *entity, **entries;
    captured_first = 0;
    if (M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_ACTIVE) == 0) {
        if (M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_ARMED) == 0) {
            make_board_pos_from_ref_current(first_pos, event);
            M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_FIRST_POS) = first_pos[4];
            M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_FIRST_POS + 1) = first_pos[5];
            captured_first = 1;
            M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_ARMED) = 1;
        }
        make_board_pos_from_ref_current(current_pos, event);
        M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_CURRENT_POS) = current_pos[4];
        M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_CURRENT_POS + 1) = current_pos[5];
        if ((M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_FIRST_POS) != M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_CURRENT_POS) ||
             M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_FIRST_POS + 1) != M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_CURRENT_POS + 1) || captured_first) &&
            get_selected_unit(&data_021579ce)) {
            axis = 0;
            delta = abs_i32(M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_CURRENT_POS) - M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_FIRST_POS));
            if (delta < abs_i32(M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_CURRENT_POS + 1) - M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_FIRST_POS + 1)))
                axis = 1;
            if (axis)
                axis = DIR_QUERY_AXIS_VERTICAL;
            else
                axis = DIR_QUERY_AXIS_HORIZONTAL;
            compute_direction_offset_pos(offset_pos);
            get_query_state();
            get_query_team_ref();
            entity = get_other_team_state();
            if (entity) {
                gfx_list_init(targets, &data_0214bb9c, 147, 1);
                team_collect_units_of_category(entity, 18, targets);
                i = 0;
                if (*(s32 *)(targets + 8) > 0) {
                    entries = *(void ***)(targets + 4);
                    do {
                        entity = entries[i];
                        if (axis == *(u16 *)(*(u8 **)((u8 *)entity + 4) + 4)) {
                            g_direction_query_target = (s32)entity;
                            break;
                        }
                        i++;
                    } while (i < *(s32 *)(targets + 8));
                }
                ptr_array_slot_00(targets);
            }
            copy_byte_board_pos(query_pos, offset_pos);
            field_cursor_set_query_pos_a(gp_field_state + 108, query_pos);
            field_cursor_set_target_part(gp_field_state + 108, g_direction_query_target);
            func_02036f30(gp_field_state + 108, 3);
        }
    }
}
void direction_query_drag_handler(void) {
    void resolve_direction_query_target();
    /* Dialog-overlay drag event 49: the second direction-query drag callback;
     * tail-calls the event-48 resolver so both events share one handler.
     * NOTE (same execution): a bare tail call, so this is exactly
     * resolve_direction_query_target's entry. */
    resolve_direction_query_target();
}
/* Arm the drag-direction query: when no direction query is active, collect the
 * team-compatible selected tiles, create and enqueue the mode-3 query effect from
 * the query id, target and default position, close the field-cursor query, dismiss
 * the panel if one was open, and free the tiles. NOTE (same execution): the
 * direction, select and map-follow query creators (create_direction_query,
 * create_select_query, create_map_action_follow_query, map_follow_query_begin) run
 * this same query-create skeleton; only the state/flags and setup call differ. */
void create_direction_query(void) {
    M2C_UNK make_construct_structure_order(s32, M2C_UNK *, s32, M2C_UNK *);
    M2C_UNK deactivate_map_follow_cursor(s32);
    void *get_query_state();
    M2C_UNK overlay_dispatch_dialog_event(M2C_UNK);
    M2C_UNK collect_team_compatible_selected_tiles(M2C_UNK *);
    M2C_UNK query_enqueue_pending_effect();
    M2C_UNK pair_vec_init(M2C_UNK *);
    M2C_UNK array_entity_ref_slot_00(M2C_UNK *);
    extern s32 g_direction_query_target;
    extern s32 gp_field_state;
    extern M2C_UNK g_direction_query_state;
    extern M2C_UNK g_direction_query_default_pos;
    M2C_UNK tiles[6];
    void *queryState;

    if (M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_ACTIVE) == 0) {
        M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_ACTIVE) = 1U;
        pair_vec_init(tiles);
        collect_team_compatible_selected_tiles(tiles);
        queryState = get_query_state();
        make_construct_structure_order(M2C_FIELD(queryState, s32 *, QUERY_STATE_ID), tiles, g_direction_query_target, &g_direction_query_default_pos);
        query_enqueue_pending_effect();
        deactivate_map_follow_cursor(gp_field_state + FIELD_QUERY_STATE);
        if (M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_ARMED) != 0) {
            overlay_dispatch_dialog_event(0);
            M2C_FIELD(&g_direction_query_state, u8 *, DIR_QUERY_ARMED) = 0U;
        }
        array_entity_ref_slot_00(tiles);
    }
}

void select_query_init_from_selected_pos(void *selectedPos, s32 targetId) {
    extern s32 g_select_query_target;
    extern M2C_UNK g_select_query_state;

    /* Case-8 dialog handler: initialise the mode-1 select query from the selected
     * tile. Copies the tile's two coordinate bytes into the query state's selected-ref
     * slots, clears the armed and active flags, and stores the move-order target id.
     * NOTE (same execution): direction_query_init_from_selected_pos runs this same
     * init sequence on g_direction_query_state (case 10) for the mode-3 query. */
    M2C_FIELD(&g_select_query_state, u8 *, SELECT_QUERY_SELECTED_REF) = (u8)M2C_FIELD(selectedPos, u8 *, 0);
    M2C_FIELD(&g_select_query_state, u8 *, SELECT_QUERY_SELECTED_REF + 1) = (u8)M2C_FIELD(selectedPos, u8 *, 1);
    M2C_FIELD(&g_select_query_state, s8 *, SELECT_QUERY_ACTIVE) = 0;
    M2C_FIELD(&g_select_query_state, s8 *, SELECT_QUERY_ARMED) = 0;
    g_select_query_target = targetId;
}

void close_select_query(void) {
    M2C_UNK deactivate_map_follow_cursor(s32);
    M2C_UNK overlay_dispatch_dialog_event(M2C_UNK);
    extern s32 gp_field_state;
    extern M2C_UNK g_select_query_state;
    /* Dialog state-8 close hook: clear the select query's armed flag, deactivate
     * the field cursor and, if that cursor re-armed the query, dismiss the open
     * panel (dialog event 0) and clear the flag again. NOTE (same execution):
     * func_020ab0ec runs the identical skeleton for g_direction_query_state. */
    M2C_FIELD(&g_select_query_state, u8 *, SELECT_QUERY_ARMED) = 0;
    deactivate_map_follow_cursor(gp_field_state + FIELD_QUERY_STATE);
    if (M2C_FIELD(&g_select_query_state, u8 *, SELECT_QUERY_ARMED) != 0) {
        overlay_dispatch_dialog_event(0);
        M2C_FIELD(&g_select_query_state, u8 *, SELECT_QUERY_ARMED) = 0;
    }
}

void resolve_select_query_target(void *event) {
    M2C_UNK field_cursor_set_target_part(s32, s32);
    M2C_UNK field_cursor_set_query_pos_a(s32, void *);
    M2C_UNK field_cursor_set_query_a_tile(s32, void *);
    M2C_UNK func_02036f30(s32, M2C_UNK);
    s32 get_selected_unit(void *);
    M2C_UNK make_board_pos_from_ref_current(void *, void *);
    M2C_UNK copy_byte_board_pos(void *, void *);
    extern s32 g_select_query_target;
    extern s32 gp_field_state;
    extern M2C_UNK g_select_query_state;
    extern M2C_UNK g_select_query_pos;
    extern M2C_UNK g_select_query_pos_a;
    extern M2C_UNK g_select_query_pos_b;
    u32 scratch[8];

    /* Arm a mode-1 select query from a board gesture: capture the start tile once,
     * refresh the current tile on every event, and when a unit sits on the captured
     * tile pass both resolved positions and the target id to the query state.
     * NOTE (same execution): the start/current tile tracking is shared with
     * resolve_direction_query_target (mode 3); that handler additionally picks a
     * target entity and offsets the query tile before arming it. */
    if (M2C_FIELD(&g_select_query_state, u8 *, SELECT_QUERY_ACTIVE) == 0) {
        if (M2C_FIELD(&g_select_query_state, u8 *, SELECT_QUERY_ARMED) == 0) {
            make_board_pos_from_ref_current(&scratch[6], event);
            M2C_FIELD(&g_select_query_state, u8 *, SELECT_QUERY_FIRST_POS) = ((u8 *)scratch)[28];
            M2C_FIELD(&g_select_query_state, u8 *, SELECT_QUERY_FIRST_POS + 1) = ((u8 *)scratch)[29];
            M2C_FIELD(&g_select_query_state, u8 *, SELECT_QUERY_ARMED) = 1U;
        }
        make_board_pos_from_ref_current(&scratch[4], event);
        M2C_FIELD(&g_select_query_state, u8 *, SELECT_QUERY_CURRENT_POS) = ((u8 *)scratch)[20];
        M2C_FIELD(&g_select_query_state, u8 *, SELECT_QUERY_CURRENT_POS + 1) = ((u8 *)scratch)[21];
        if (get_selected_unit(&g_select_query_pos) != 0) {
            copy_byte_board_pos(&scratch[2], &g_select_query_pos_a);
            field_cursor_set_query_pos_a(gp_field_state + 108, &scratch[2]);
            copy_byte_board_pos(&scratch[0], &g_select_query_pos_b);
            field_cursor_set_query_a_tile(gp_field_state + 108, &scratch[0]);
            field_cursor_set_target_part(gp_field_state + 108, g_select_query_target);
            func_02036f30(gp_field_state + 108, 1);
        }
    }
}

#pragma thumb on
/* Dialog event-43 alias: forward the event to resolve_select_query_target so the
 * mode-1 select query is refreshed from either query event.
 * NOTE (same execution): direction_query_drag_handler is the identical wrapper for the mode-3
 * resolver resolve_direction_query_target. */
void resolve_select_query_target_thunk(void) {
    void resolve_select_query_target();
    resolve_select_query_target();
}

void create_select_query(void) {
    M2C_UNK func_02005754(s32, M2C_UNK *, s32, M2C_UNK *, M2C_UNK *);
    M2C_UNK deactivate_map_follow_cursor(s32);
    void *get_query_state();
    M2C_UNK overlay_dispatch_dialog_event(M2C_UNK);
    M2C_UNK collect_team_compatible_selected_tiles(M2C_UNK *);
    M2C_UNK query_enqueue_pending_effect();
    M2C_UNK pair_vec_init(M2C_UNK *);
    M2C_UNK array_entity_ref_slot_00(M2C_UNK *);
    extern s32 g_select_query_target;
    extern s32 gp_field_state;
    extern M2C_UNK g_select_query_state;
    extern M2C_UNK g_select_query_pos_a;
    extern M2C_UNK g_select_query_pos_b;
    M2C_UNK tiles[6];
    void *queryState;

    /* Arm the mode-1 select query: when no query is active, collect the selected
     * tiles, create and enqueue the query effect from the query id/positions, close
     * the field-cursor query, dismiss the panel if one was open, and free the tiles.
     * NOTE (same execution): the direction/select/map-follow query creators
     * (create_direction_query, create_map_action_follow_query, map_follow_query_begin) run
     * this same query-create skeleton; only the state and setup call differ. */
    if (M2C_FIELD(&g_select_query_state, u8 *, SELECT_QUERY_ACTIVE) == 0) {
        M2C_FIELD(&g_select_query_state, u8 *, SELECT_QUERY_ACTIVE) = 1U;
        pair_vec_init(tiles);
        collect_team_compatible_selected_tiles(tiles);
        queryState = get_query_state();
        func_02005754(M2C_FIELD(queryState, s32 *, QUERY_STATE_ID), tiles, g_select_query_target, &g_select_query_pos_a, &g_select_query_pos_b);
        query_enqueue_pending_effect();
        deactivate_map_follow_cursor(gp_field_state + FIELD_QUERY_STATE);
        if (M2C_FIELD(&g_select_query_state, u8 *, SELECT_QUERY_ARMED) != 0) {
            overlay_dispatch_dialog_event(0);
            M2C_FIELD(&g_select_query_state, u8 *, SELECT_QUERY_ARMED) = 0U;
        }
        array_entity_ref_slot_00(tiles);
    }
}

#pragma thumb off

void camera_task_init(void) {
    s32 effect_task_create(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK *, s32, s32);
    extern M2C_UNK g_camera_task_owner;
    extern M2C_UNK g_camera_state;
    extern M2C_UNK g_effect_task_mgr;
    extern M2C_UNK camera_update_task;

    /* Register the per-frame camera effect task at startup, store its handle in
     * g_camera_state, and clear the d-pad rotation / cursor view-offset bytes.
     * NOTE (same execution): timer_message_task_init registers its timer-message task with
     * the same effect_task_create/state-store skeleton but stores only the handle. */
    M2C_FIELD(&g_camera_state, s32 *, CAMERA_STATE_TASK_HANDLE) = effect_task_create(&g_effect_task_mgr, &g_camera_task_owner, CAMERA_TASK_PRIORITY, &camera_update_task, 0, 0);
    M2C_FIELD(&g_camera_state, s8 *, CAMERA_OFFSET_X) = 0;
    M2C_FIELD(&g_camera_state, s8 *, CAMERA_OFFSET_Y) = 0;
}

/* Event-7 world-view unit action: when the camera is not in mode 1, reset it —
 * clear the queried entity refs, refresh the field tilemap, copy the event's
 * board position into the camera's scroll/board slots and the field's view
 * origin into the camera origin, switch to normal mode, dispatch dialog event
 * 17 and resolve the field cursor's camera mode.
 * No other function shares this exact execution. */
void camera_action_reset_view(void *event) {
    void clear_query_entity_refs(void);
    void field_map_refresh(s32);
    void board_pos_copy_from_ref(void *, void *);
    void camera_set_mode(s32);
    s32 overlay_dispatch_dialog_event(s32);
    void field_cursor_resolve_camera_mode(void *);
    extern s8 g_camera_ctrl;
    extern u8 g_selection_tile_state;
    extern s32 gp_field_state;
    extern s32 g_camera_state;
    s16 scroll_pos[4];
    s16 board_pos[4];
    s32 field;

    switch (*(s32 *)((&g_camera_ctrl) + CAMERA_CTRL_MODE)) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
        g_selection_tile_state = 1;
        clear_query_entity_refs();
        field_map_refresh(gp_field_state);
        board_pos_copy_from_ref(scroll_pos, event);
        *(s16 *)((u8 *)(&g_camera_state) + CAMERA_STATE_SCROLL_X) = scroll_pos[2];
        *(s16 *)((u8 *)(&g_camera_state) + CAMERA_STATE_SCROLL_Y) = scroll_pos[3];
        board_pos_copy_from_ref(board_pos, event);
        *(s16 *)((u8 *)(&g_camera_state) + CAMERA_STATE_BOARD_X) = board_pos[2];
        *(s16 *)((u8 *)(&g_camera_state) + CAMERA_STATE_BOARD_Y) = board_pos[3];
        field = gp_field_state;
        *(s16 *)((u8 *)(&g_camera_state) + CAMERA_STATE_ORIGIN_X) = *(s16 *)(field + FIELD_VIEW_ORIGIN_X);
        *(s16 *)((u8 *)(&g_camera_state) + CAMERA_STATE_ORIGIN_Y) = *(s16 *)(field + FIELD_VIEW_ORIGIN_Y);
        camera_set_mode(CAMERA_MODE_NORMAL);
        overlay_dispatch_dialog_event(17);
        field = gp_field_state;
        if (*(u8 *)(field + 120) != 0) {
            field_cursor_resolve_camera_mode((void *)(field + 108));
        }
        break;
    case 1:
    default:
        break;
    }
}

/* Same execution as the original: adjusts camera_state's scroll offset by the
 * field object's +94/+96 delta, clamps the resulting view rectangle to the
 * part's tile bounds, then writes the (view - origin) byte pair back to
 * camera_state+16/+17.  Byte-for-byte match not reached: MWCC 2.0/sp2p2
 * swaps r1/r2 (value vs data_02157a4c base) in the post-board_pos_copy_from_ref block. */
void func_020ab5f0(void *arg0, void *arg1, void *arg2, void *arg3) {
 void board_pos_copy_from_ref(void *,void *); void func_020f2ba0(void *); M2C_UNK func_020f2a34(void *); void func_02039038(s32, void *); void snap_point2d_to_power_of_two(s32);
 extern s8 g_camera_ctrl; extern s32 data_02157a4c; extern s32 data_02152034; extern s32 data_02157a68;
 s16 sp[20]; s32 dx,dy; s32 obj; s16 y; s16 *camera;
 if(M2C_FIELD(&g_camera_ctrl,s32*,4)!=0)return;
 camera=(s16*)&data_02157a4c; obj=*(s32*)&data_02152034; y=*(s16*)(obj+96); dx=camera[16]-*(s16*)(obj+94);
 camera[12]+=dx; dy=camera[17]-y; camera[13]+=dy; camera[4]+=dx; camera[5]+=dy;
 camera[16]=*(s16*)(obj+94); camera[17]=*(s16*)(obj+96);
 camera[16]+=(s16)(camera[4]-camera[12]); camera[17]+=(s16)(camera[5]-camera[13]);
 board_pos_copy_from_ref(sp,arg0); *(s16*)((u8*)&data_02157a4c+8)=sp[2]; *(s16*)((u8*)&data_02157a4c+10)=sp[3];
 *(s16*)((u8*)&data_02157a4c+32)-=(s16)(*(s16*)((u8*)&data_02157a4c+8)-*(s16*)((u8*)&data_02157a4c+24)); *(s16*)((u8*)&data_02157a4c+34)-=(s16)(*(s16*)((u8*)&data_02157a4c+10)-*(s16*)((u8*)&data_02157a4c+26));
 func_020f2ba0(sp+16); func_020f2ba0(sp+12); obj=*(s32*)&data_02152034;
 ((u8*)sp)[36]=*(u8*)(obj+340); ((u8*)sp)[37]=*(u8*)(obj+341); ((u8*)sp)[28]=*(u8*)(obj+348); ((u8*)sp)[29]=*(u8*)(obj+349);
 {s32 v; v=((u8*)sp)[36]*24; if(*(s16*)((u8*)&data_02157a4c+32)<v){*(s16*)((u8*)&data_02157a4c+24)=*(s16*)((u8*)&data_02157a4c+8);*(s16*)((u8*)&data_02157a4c+32)=v;} v=((u8*)sp)[37]*16; if(*(s16*)((u8*)&data_02157a4c+34)<v){*(s16*)((u8*)&data_02157a4c+26)=*(s16*)((u8*)&data_02157a4c+10);*(s16*)((u8*)&data_02157a4c+34)=v;} v=((u8*)sp)[28]*24; if(*(s16*)((u8*)&data_02157a4c+32)+256>v){*(s16*)((u8*)&data_02157a4c+24)=*(s16*)((u8*)&data_02157a4c+8);*(s16*)((u8*)&data_02157a4c+32)=v-256;} v=((u8*)sp)[29]*16; if(*(s16*)((u8*)&data_02157a4c+34)+192>v){*(s16*)((u8*)&data_02157a4c+26)=*(s16*)((u8*)&data_02157a4c+10);*(s16*)((u8*)&data_02157a4c+34)=v-192;}}
 func_020f2a34(sp+8); obj=*(s32*)&data_02152034; sp[10]=*(s16*)(obj+94); sp[11]=*(s16*)(obj+96); func_02039038(obj, &data_02157a68); func_020f2a34(sp+4);
 sp[6]=*(s16*)((u8*)&data_02157a4c+32)-sp[10]; sp[7]=*(s16*)((u8*)&data_02157a4c+34)-sp[11]; snap_point2d_to_power_of_two((s32)(sp+4)); ((u8*)&data_02157a4c)[16]=(u8)sp[6]; ((u8*)&data_02157a4c)[17]=(u8)sp[7];
}

void snap_point2d_to_power_of_two(s32 point2d) {
    M2C_UNK snap_s16_to_power_of_two(s32);

    /* Quantize both s16 components of a point2d (x at FIELD_VIEW_POINT_X, y at
     * FIELD_VIEW_POINT_Y) to a power-of-two step; the camera pan handler uses
     * this on the view-offset delta before storing it as bytes. NOTE (same
     * execution): no byte-identical twin is known. */
    snap_s16_to_power_of_two(point2d + FIELD_VIEW_POINT_X);
    snap_s16_to_power_of_two(point2d + FIELD_VIEW_POINT_Y);
}

/* Snaps the s16 at `value_ptr` down to the largest power-of-two magnitude not
 * exceeding it (1, 2, 4, 8, 16), preserving sign; zero stays zero and values
 * beyond +/-16 saturate.  The camera pan handler uses this to quantize scroll
 * deltas to a fixed step.  No other function performs this exact snapping. */
s32 snap_s16_to_power_of_two(s32 value_ptr) {
    s16 value;

    value = *(s16 *)value_ptr;
    if (value <= -16) {
        *(s16 *)value_ptr = -16;
        return;
    }
    if (value <= -8) {
        *(s16 *)value_ptr = -8;
        return;
    }
    if (value <= -4) {
        *(s16 *)value_ptr = -4;
        return;
    }
    if (value <= -2) {
        *(s16 *)value_ptr = -2;
        return;
    }
    if (value <= -1) {
        *(s16 *)value_ptr = -1;
        return;
    }
    if (value >= 16) {
        *(s16 *)value_ptr = 16;
        return;
    }
    if (value >= 8) {
        *(s16 *)value_ptr = 8;
        return;
    }
    if (value >= 4) {
        *(s16 *)value_ptr = 4;
        return;
    }
    if (value >= 2) {
        *(s16 *)value_ptr = 2;
        return;
    }
    if (value >= 1) {
        *(s16 *)value_ptr = 1;
        return;
    }
    *(s16 *)value_ptr = 0;
}

/* Enters the alternate (d-pad snap) camera view: only while the camera is in
 * normal mode, switch it to the alternate mode and dismiss the dialog overlay
 * window. NOTE (same execution): no other function shares this exact
 * guard-and-dispatch sequence. */
void camera_enter_alternate_view(void) {
    M2C_UNK overlay_dispatch_dialog_event(s32);
    void camera_set_mode(s32);
    extern s8 g_camera_ctrl;

    if (*(s32 *)((&g_camera_ctrl) + CAMERA_CTRL_MODE) != 0) {
        return;
    }
    camera_set_mode(CAMERA_MODE_ALTERNATE);
    overlay_dispatch_dialog_event(0);
}

void camera_ctrl_enable(void) {
    extern s8 g_camera_ctrl;

    /* Enable camera control by setting the enable-flag byte of the camera control
     * block. NOTE (same execution): camera_ctrl_disable is the same one-store
     * accessor with a zero value rather than one. */
    M2C_FIELD(&g_camera_ctrl, u8 *, CAMERA_CTRL_ENABLED) = 1;
}

/* Clears the camera-control enable flag in g_camera_ctrl, disabling directional
 * camera pan input (the inverse of camera_ctrl_enable).
 * NOTE (same execution): camera_ctrl_enable is the same one-store accessor with a
 * one value instead of zero; this single flag-byte store is also the shape used by
 * msg_mark_flag_seen and text_split_at. */
void camera_ctrl_disable(void) {
    extern s8 g_camera_ctrl;

    M2C_FIELD(&g_camera_ctrl, u8 *, CAMERA_CTRL_ENABLED) = 0;
}

/* Returns 1 when directional camera pan input may scroll the field view: camera
 * control must be enabled, a field state must exist and the active input-state
 * object must have no busy countdown running. NOTE (same execution): no
 * byte-identical twin is known; the busy-timer gate is shared with the other
 * input predicates, but the camera-enable and field-state guards are unique. */
s32 camera_pan_input_allowed(void) {
    extern s8 g_camera_ctrl;
    extern s32 gp_field_state;
    extern void *g_item_objects;
    void *activeObj;

    if (*(u8 *)&g_camera_ctrl == 0) {
        return 0;
    }
    if (gp_field_state == 0) {
        return 0;
    }
    activeObj = *(void **)((u8 *)&g_item_objects + ACTIVE_ITEM_OBJ_SLOT);
    if (activeObj == NULL || *(u8 *)((u8 *)activeObj + UI_STATE_BUSY_TIMER) != 0) {
        return 0;
    }
    return 1;
}

/* Switches the active camera mode: entering modes 1 and 3 first rebuilds the
 * field map graphics, then the mode is stored in g_camera_ctrl. In mode 5 the
 * map-follow camera mode is re-resolved from the field cursor when the field's
 * cursor-tracking byte is set. NOTE (same execution): no other function shares
 * this exact sequence; modes 1 and 3 do share the map-rebuild step, and the
 * mode-5 tail repeats the field-cursor resolve used by the camera entry points. */
void camera_set_mode(s32 mode) {
    void field_cursor_resolve_camera_mode(void *);
    void field_map_refresh(s32);
    extern s8 g_camera_ctrl;
    extern s32 gp_field_state;
    s32 field;

    if (mode == CAMERA_MODE_REBUILD_MAP || mode == CAMERA_MODE_REBUILD_MAP_ALT) {
        field_map_refresh(gp_field_state);
    }
    *(s32 *)((&g_camera_ctrl) + CAMERA_CTRL_MODE) = mode;
    if (mode != CAMERA_MODE_CURSOR_TRACK) {
        return;
    }
    field = gp_field_state;
    if (*(u8 *)(field + FIELD_CURSOR_TRACKING) == 0) {
        return;
    }
    field_cursor_resolve_camera_mode((void *)(field + FIELD_QUERY_STATE));
}

/* Returns 1 when a held d-pad direction would actually scroll the field view —
 * i.e. the origin shifted by an 8-pixel step survives board clamping — and 0
 * when no direction is held or the view is already at the board edge.
 * NOTE (same execution): camera_apply_view_offset shares the offset-then-clamp
 * skeleton but writes the clamped point back as the new view origin, whereas
 * this function only compares the clamped point and writes nothing back. */
s32 camera_direction_input_pending(void) {
    s32 point2d_init(void *);
    void field_clamp_point_to_board(void *, void *, void *);
    s32 camera_pan_input_allowed(void);
    extern u16 g_pad_buttons;
    extern s32 gp_field_state;
    FieldViewPoint requested, origin, clamped;
    u16 padButtons;
    s32 *field;
    s16 originX, originY;

    if (camera_pan_input_allowed() == 0)
        goto fail;
    padButtons = g_pad_buttons;
    if ((padButtons & PAD_DIR_MASK) == 0)
        goto fail;
    point2d_init(&requested);
    point2d_init(&origin);
    field = (s32 *)gp_field_state;
    originX = *(s16 *)((u8 *)field + FIELD_VIEW_ORIGIN_X);
    origin.x = originX;
    originY = *(s16 *)((u8 *)field + FIELD_VIEW_ORIGIN_Y);
    requested.x = originX;
    origin.y = originY;
    requested.y = originY;
    if (padButtons & PAD_BUTTON_LEFT)
        requested.x -= CAMERA_DIR_PAN_STEP;
    if (padButtons & PAD_BUTTON_RIGHT)
        requested.x += CAMERA_DIR_PAN_STEP;
    if (padButtons & PAD_BUTTON_UP)
        requested.y -= CAMERA_DIR_PAN_STEP;
    if (padButtons & PAD_BUTTON_DOWN)
        requested.y += CAMERA_DIR_PAN_STEP;
    field_clamp_point_to_board(&clamped, field, &requested);
    if (origin.x == clamped.x) {
        if (origin.y == clamped.y)
            return 0;
    }
    return 1;
fail:
    return 0;
}

#pragma peephole off
void camera_update_task(void) {
    /*
     * User-action callback: try to use the currently selected item at the cursor
     * effect's position. Falls back to a mode change when the item/effect is not
     * usable; otherwise clamps the effect's dx/dy into the camera offset, builds
     * a user action and runs its vtable callback.
     * No other function in the game shares this exact execution.
     */
    void *effect_alloc(s32, void *, s32);
    void *drag_manager_init(void *);
    s32 camera_mode_is_settled(void);
    void camera_apply_view_offset(void);
    void user_action_query_init(void *);
    s32 user_action_retarget_on_tile_change(void *, void *);
    void user_action_query_invoke_callback(void *);
    void user_action_query_release(void *);
    s32 camera_direction_input_pending(void);
    void camera_set_mode(s32);
    void camera_update_dpad_rotation(void);
    void camera_snap_axes(void);
    extern void *g_item_objects;
    extern void *g_drag_manager;
    extern s32 data_02144c2c;
    extern u8 data_02151344[];
    extern s32 g_camera_state;
    extern s8 g_camera_ctrl;
    u8 action[60];
    void *obj;
    void *selected_item;
    u8 *item_flags;
    u32 tmp, dx;
    s32 bit, clamp, action_mode;

    obj = *(void **)((u8 *)&g_item_objects + 368);
    if (obj == 0 || *(void **)((u8 *)obj + 28) == 0)
        return;
    selected_item = *(void * volatile *)((u8 *)obj + 28);
    item_flags = selected_item;
    bit = *(u8 *)item_flags;
    bit <<= 31;
    bit = (u32)bit >> 31;
    if (bit == 0)
        return;
    if (!g_drag_manager) {
        obj = effect_alloc(16, &data_02144c2c, 33);
        g_drag_manager = obj ? drag_manager_init(obj) : obj;
    }
    obj = *(void **)(&g_drag_manager);
    if (*((u8 *)obj + 4) == 0 || *((u8 *)obj + 5) == 0)
        goto status;
    obj = *(void **)((u8 *)&g_item_objects + 368);
    item_flags = *(u8 **)((u8 *)obj + 28);
    tmp = 0;
    if (item_flags != 0) {
        bit = *item_flags;
        bit <<= 30;
        bit = (u32)bit >> 31;
        if ((data_02151344[0] ^ bit) != 0)
            tmp = 1;
    }
    if (tmp == 0 || camera_mode_is_settled() == 0)
        goto status;
    if (!g_drag_manager) {
        obj = effect_alloc(16, &data_02144c2c, 33);
        g_drag_manager = obj ? drag_manager_init(obj) : obj;
    }
    obj = *(void **)(&g_drag_manager);
    dx = *(u8 *)((u8 *)obj + 8);
    tmp = *(u8 *)((u8 *)obj + 9);
    clamp = 0;
    *(s8 *)((u8 *)&g_camera_state + 16) = clamp;
    *(s8 *)((u8 *)&g_camera_state + 17) = clamp;
    if (dx <= 8) {
        clamp -= 8;
        *(s8 *)((u8 *)&g_camera_state + 16) = clamp;
    } else if (dx >= 248) {
        clamp = 8;
        *(s8 *)((u8 *)&g_camera_state + 16) = clamp;
    }
    if (tmp <= 8) {
        clamp = -8;
        *(s8 *)((u8 *)&g_camera_state + 17) = clamp;
    } else if (tmp >= 184) {
        clamp = 8;
        *(s8 *)((u8 *)&g_camera_state + 17) = clamp;
    }
    if (*(s8 *)((u8 *)&g_camera_state + 16) != 0)
        bit = 0;
    else {
        if (*(s8 *)((u8 *)&g_camera_state + 17) != 0)
            bit = 0;
        else
            bit = 1;
    }
    if (bit == 0)
        camera_apply_view_offset();
    user_action_query_init(action);
    if (!g_drag_manager) {
        obj = effect_alloc(16, &data_02144c2c, 33);
        g_drag_manager = obj ? drag_manager_init(obj) : obj;
    }
    if (user_action_retarget_on_tile_change(*(void **)(&g_drag_manager), action) == 0)
        goto slot_return;
    user_action_query_invoke_callback(action);
slot_return:
    user_action_query_release(action);
    return;
status:
    if (*(s32 *)((u8 *)&g_camera_ctrl + 4) != 2 &&
        *(s32 *)((u8 *)&g_camera_ctrl + 4) != 4 &&
        *(s32 *)((u8 *)&g_camera_ctrl + 4) != 5)
        goto end;
    if (!camera_direction_input_pending())
        goto end;
    camera_set_mode(3);
end:
    action_mode = *(s32 *)((u8 *)&g_camera_ctrl + 4);
    switch (action_mode) {
    case 0:
    case 1:
        break;
    case 3:
        camera_update_dpad_rotation();
        camera_apply_view_offset();
        break;
    case 2:
    case 4:
        camera_snap_axes();
        camera_apply_view_offset();
        break;
    case 5:
        break;
    default:
        break;
    }
}
#pragma peephole on
/*
 * Applies the camera's signed x/y view offset to the field view origin: build a
 * zeroed point at the current origin plus the offset, clamp it to the board with
 * field_clamp_point_to_board, and write the clamped point back as the new view
 * origin.  If clamping moved the point the offset is cleared, and once the offset
 * is zero the camera is settled into mode 5.
 * NOTE (same execution): no other function performs this exact sequence;
 * camera_direction_input_pending shares the offset-then-clamp skeleton but only
 * compares the clamped point and writes nothing back.
 */
void camera_apply_view_offset(void) {
    extern s32 g_camera_state;
    extern s32 gp_field_state;
    Vec020aba30 requested;
    Vec020aba30 clamped;
    s32 offsetIsZero;
    void *field;
    offsetIsZero = camera_offset_is_zero((s8 *)&g_camera_state);
    if (!offsetIsZero) {
        point2d_init(&requested);
        field = (void *)gp_field_state;
        requested.x = M2C_FIELD(field, s16 *, FIELD_VIEW_ORIGIN_X);
        requested.y = M2C_FIELD(field, s16 *, FIELD_VIEW_ORIGIN_Y);
        requested.x += M2C_FIELD(&g_camera_state, s8 *, CAMERA_OFFSET_X);
        requested.y += M2C_FIELD(&g_camera_state, s8 *, CAMERA_OFFSET_Y);
        field_clamp_point_to_board(&clamped, field, &requested);
        field_set_origin(gp_field_state, &clamped);
        if (requested.x != clamped.x)
            M2C_FIELD(&g_camera_state, s8 *, CAMERA_OFFSET_X) = 0;
        if (requested.y != clamped.y)
            M2C_FIELD(&g_camera_state, s8 *, CAMERA_OFFSET_Y) = 0;
    }
    offsetIsZero = camera_offset_is_zero((s8 *)&g_camera_state);
    if (offsetIsZero)
        camera_set_mode(5);
}
