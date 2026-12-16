/* 45 functions from 0x020A11A8 to 0x020A2194 (main), found by ds-decomp. */
#include "common.h"

/* Text/dialogue message-window event callbacks for this screen. */

#pragma thumb on
/* Issues a move order for the unit selected by `action`: builds a one-element
 * entity-ref list holding the unit's board position, then passes it together with the
 * copied tagged `targetPos` and an order-data block to make_move_order. An empty
 * target position (tagged x/y matching empty_action_desc) just releases the list and
 * returns; `useAltData` picks the alternate (value 2) data block over the normal
 * (value 1) one. `ctx` is supplied by callers but unused here.
 * NOTE (same execution): the two order-data branches differ only in which block is
 * passed to make_move_order, and the entity-ref list init/release tail is the same
 * step used by the other move-order issuers (e.g. unit_action_approach_target). */
void issue_unit_move_order(void *ctx, void *action, void *targetPos, s32 useAltData) {
    M2C_UNK make_move_order(s32, void *, void *, void *);
    s32 sim_team_get_id(void *);
    M2C_UNK get_selected_unit_resource(void *);
    void *get_other_team_state(void *);
    M2C_UNK query_enqueue_pending_effect(void);
    M2C_UNK entity_ref_list_init(void *, s32, s32);
    M2C_UNK array_entity_ref_slot_00(void *);
    M2C_UNK entity_ref_list_clear(void *);
    void pair_vec_push(void *, Vec2b);
    extern u8 empty_action_desc[];
    extern void *g_move_order_data_alt;
    extern void *g_move_order_data_normal;
    u8 unitRefs[24];
    Vec2b unitPos;
    void *otherTeam;

    entity_ref_list_init(unitRefs, 1, 1);
    entity_ref_list_clear(unitRefs);
    unitPos = *(Vec2b *)action;
    pair_vec_push(unitRefs, unitPos);
    otherTeam = get_other_team_state(get_selected_unit_resource(action));
    if (((u8 *)targetPos)[4] == empty_action_desc[4] && ((u8 *)targetPos)[5] == empty_action_desc[5]) {
        array_entity_ref_slot_00(unitRefs);
        return;
    }
    if (useAltData != 0) {
        make_move_order(sim_team_get_id(otherTeam), unitRefs, targetPos, &g_move_order_data_alt);
        query_enqueue_pending_effect();
    } else {
        make_move_order(sim_team_get_id(otherTeam), unitRefs, targetPos, &g_move_order_data_normal);
        query_enqueue_pending_effect();
    }
    array_entity_ref_slot_00(unitRefs);
}
/* Seed a target-tracking effect's tile vector from a board position whose x/y
 * bytes live at +4/+5: ignore the empty sentinel, write the tile into the
 * effect's vector, and rewrite it after the nearby block-A tile check (which
 * can disturb the vector).  Returns 1 when a tile was written, 0 otherwise.
 * NOTE (same execution): the empty-sentinel test and tile copy mirror
 * user_job_action_write_target_pos / action_resolve_target_tile, and the second
 * write-back is the same store as the first, repeated after the helper call. */
s32 target_tracking_effect_set_tile(void *effect, void *boardPos) {
    /* Copies a non-empty directed board tile into the tracking effect's Vec2u8
     * (TRACK_EFFECT_TILE_VECTOR + BOARD_POS_TILE_X/+Y), then refreshes it after a
     * nearby MAP_TILE_BLOCK_A scan finds such a tile; returns whether a tile was set.
     * NOTE (same execution): the second pair of stores repeats the first -- the scan
     * helper receives the effect pointer, so the original re-stores the same bytes. */
    s32 has_block_a_tile_near_pos(void *, void *, s32);
    extern u8 empty_action_desc[];
    u8 *effectBytes = effect;
    volatile u8 *posBytes = boardPos;
    if (posBytes[BOARD_POS_TILE_X] != empty_action_desc[BOARD_POS_TILE_X] ||
        posBytes[BOARD_POS_TILE_Y] != empty_action_desc[BOARD_POS_TILE_Y]) {
        effectBytes[TRACK_EFFECT_TILE_VECTOR + BOARD_POS_TILE_X] = posBytes[BOARD_POS_TILE_X];
        effectBytes[TRACK_EFFECT_TILE_VECTOR + BOARD_POS_TILE_Y] = posBytes[BOARD_POS_TILE_Y];
        if (has_block_a_tile_near_pos(effectBytes, (void *)posBytes, TRACK_EFFECT_TILE_SCAN_RADIUS) != 0) {
            effectBytes[TRACK_EFFECT_TILE_VECTOR + BOARD_POS_TILE_X] = posBytes[BOARD_POS_TILE_X];
            effectBytes[TRACK_EFFECT_TILE_VECTOR + BOARD_POS_TILE_Y] = posBytes[BOARD_POS_TILE_Y];
        }
        return 1;
    }
    return 0;
}

/* Registers the kind-13 grid-overlay command menu in g_grid_overlay_holder;
 * grid_overlay_menu_handler dispatches it later. NOTE (same execution):
 * func_020a2b34 installs the UI-window kind-13 entry with the same
 * create_menu_entry call shape but different constants. */
void grid_overlay_register_menu(void) {
    s32 GetTextBuffer(void);
    s32 create_menu_entry(s32, s32, void *, s32, void *, s32);
    extern M2C_UNK g_grid_overlay_alloc_tag;
    extern s32 g_grid_overlay_holder;
    extern M2C_UNK grid_overlay_menu_handler;
    g_grid_overlay_holder = create_menu_entry(GetTextBuffer(), GRID_OVERLAY_EVT_COMMAND, &grid_overlay_menu_handler, 0, &g_grid_overlay_alloc_tag, GRID_OVERLAY_MENU_REGISTER_LINE);
}

/* Initializer for the floor-grid overlay effect: set up the marker list at +0,
 * clear the two flag-array layers, the draw-task handle and the four owned menu
 * handles, then size the overlay to the given floor width/height.  Returns the
 * overlay pointer.
 * NOTE (same execution): clearing the owned handle fields here is the same
 * execution as grid_overlay_release's field-clearing tail, and the
 * init-list-then-size skeleton is shared with the other effect initializers. */
void *grid_overlay_init(void *overlay, s32 width, s32 height) {
    void grid_overlay_set_size(void *, s32, s32);
    void s_list_init(void *);
    s_list_init(overlay);
    M2C_FIELD(overlay, s32 *, GRID_OVERLAY_LAYER_SEL) = 0;
    M2C_FIELD(overlay, s32 *, GRID_OVERLAY_LAYER_RANGE) = 0;
    M2C_FIELD(overlay, s32 *, GRID_OVERLAY_TASK) = 0;
    M2C_FIELD(overlay, s32 *, GRID_OVERLAY_MENU_A) = 0;
    M2C_FIELD(overlay, s32 *, GRID_OVERLAY_MENU_B) = 0;
    M2C_FIELD(overlay, s32 *, GRID_OVERLAY_MENU_C) = 0;
    M2C_FIELD(overlay, s32 *, GRID_OVERLAY_MENU_D) = 0;
    grid_overlay_set_size(overlay, width, height);
    return overlay;
}

s32 grid_overlay_destroy_and_free(s32 overlay) {
    void grid_overlay_release();
    M2C_UNK s_list_dtor(s32);
    /* Tear down a floor-grid overlay: release its owned flag layers, draw task
     * and menu handles, then destroy the marker s_list at its head, returning
     * the pointer for the caller to effect_free.
     * NOTE (same execution): user_units_tab_slot_01, user_score_tab_slot_01,
     * user_pause_menu_top_screen_slot_01 and user_store_movies_slot_01 share
     * this release -> destroy-list -> return-self skeleton (different callees). */
    grid_overlay_release();
    s_list_dtor(overlay);
    return overlay;
}

/* Rebuild the floor-grid overlay when its cached size changes: release the old
 * flag-array layers, draw task and menu buttons, allocate two flag arrays the
 * size of the new floor, and recreate the three menu buttons.  Then drain any
 * pending markers, clear both layers and flag them for redraw.
 * NOTE (same execution): clearing the two flag arrays is the same execution as
 * (bit_array2_d_clear) in the other flag-array owners; no
 * byte-for-byte twin of the whole rebuild is known. */
void grid_overlay_set_size(void *overlay, s32 width, s32 height) {
    s32 GetTextBuffer();
    s32 create_menu_entry(s32, s32, void *, s32, void *, s32);
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void grid_overlay_release(void *);
    void *bit_array2_d_init(void *, s32, s32);
    M2C_UNK bit_array2_d_clear(s32);
    M2C_UNK s_list_drain(void *);
    extern M2C_UNK g_grid_overlay_effect_owner;
    extern M2C_UNK grid_overlay_menu_handler;
    void *selectionLayer;
    void *rangeLayer;
    if ((M2C_FIELD(overlay, s32 *, GRID_OVERLAY_LAYER_SEL) == 0) || (width != M2C_FIELD(overlay, s32 *, GRID_OVERLAY_WIDTH)) || (height != M2C_FIELD(overlay, s32 *, GRID_OVERLAY_HEIGHT))) {
        grid_overlay_release(overlay);
        M2C_FIELD(overlay, s32 *, GRID_OVERLAY_WIDTH) = width;
        M2C_FIELD(overlay, s32 *, GRID_OVERLAY_HEIGHT) = height;
        selectionLayer = effect_alloc(24, &g_grid_overlay_effect_owner, 62);
        if (selectionLayer != 0) {
            selectionLayer = bit_array2_d_init(selectionLayer, M2C_FIELD(overlay, s32 *, GRID_OVERLAY_WIDTH), M2C_FIELD(overlay, s32 *, GRID_OVERLAY_HEIGHT));
        }
        M2C_FIELD(overlay, s32 *, GRID_OVERLAY_LAYER_SEL) = (s32)selectionLayer;
        rangeLayer = effect_alloc(24, &g_grid_overlay_effect_owner, 63);
        if (rangeLayer != 0) {
            rangeLayer = bit_array2_d_init(rangeLayer, M2C_FIELD(overlay, s32 *, GRID_OVERLAY_WIDTH), M2C_FIELD(overlay, s32 *, GRID_OVERLAY_HEIGHT));
        }
        M2C_FIELD(overlay, s32 *, GRID_OVERLAY_LAYER_RANGE) = (s32)rangeLayer;
        bit_array2_d_clear(M2C_FIELD(overlay, s32 *, GRID_OVERLAY_LAYER_SEL));
        bit_array2_d_clear(M2C_FIELD(overlay, s32 *, GRID_OVERLAY_LAYER_RANGE));
        M2C_FIELD(overlay, s32 *, GRID_OVERLAY_MENU_A) = create_menu_entry(GetTextBuffer(), 19, &grid_overlay_menu_handler, (s32)overlay, &g_grid_overlay_effect_owner, 83);
        M2C_FIELD(overlay, s32 *, GRID_OVERLAY_MENU_B) = create_menu_entry(GetTextBuffer(), 21, &grid_overlay_menu_handler, overlay, &g_grid_overlay_effect_owner, 91);
        M2C_FIELD(overlay, s32 *, GRID_OVERLAY_MENU_C) = create_menu_entry(GetTextBuffer(), 15, &grid_overlay_menu_handler, overlay, &g_grid_overlay_effect_owner, 99);
    }
    if ((s32)M2C_FIELD(overlay, s32 *, GRID_OVERLAY_MARKER_COUNT) > 0) {
        s_list_drain(overlay);
    }
    bit_array2_d_clear(M2C_FIELD(overlay, s32 *, GRID_OVERLAY_LAYER_SEL));
    bit_array2_d_clear(M2C_FIELD(overlay, s32 *, GRID_OVERLAY_LAYER_RANGE));
    M2C_FIELD(overlay, s8 *, GRID_OVERLAY_REDRAW_SEL) = 1;
    M2C_FIELD(overlay, s8 *, GRID_OVERLAY_REDRAW_RANGE) = 1;
}

void grid_overlay_start_draw_task(void *overlay) {
    void grid_overlay_draw_task_callback(M2C_UNK);
    s32 effect_task_create(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_grid_overlay_effect_owner;
    extern M2C_UNK g_effect_task_mgr;
    s32 taskHandle;
    /* Lazily creates the grid overlay's draw task, caching its handle at
     * GRID_OVERLAY_TASK; the task callback redraws the overlay's markers.
     * NOTE (same execution): field_map_effect_start_palette_task uses the same
     * null-check-then-create skeleton with a different owner, priority and callback. */
    taskHandle = M2C_FIELD(overlay, s32 *, GRID_OVERLAY_TASK);
    if (taskHandle == 0) {
        M2C_FIELD(overlay, s32 *, GRID_OVERLAY_TASK) = effect_task_create(&g_effect_task_mgr, &g_grid_overlay_effect_owner, GRID_OVERLAY_DRAW_TASK_PRIORITY, &grid_overlay_draw_task_callback, overlay, 0);
    }
}

/* Effect-task callback for the floor-grid overlay: forwards the task's `overlay`
 * argument to grid_overlay_draw_markers with 0 for its unused second parameter, so
 * the marker circles are repainted on both flag layers on each task tick.
 * NOTE (same execution): this is a one-forwarded-call tail wrapper with no stack
 * frame -- skirmish_selection_window_copy_init in this file has the identical
 * shape, and the exact (arg, 0) forwarding form is shared by
 * user_store_mini_figs_rows_refresh_callback, user_store_maps_refresh_tab_callback and
 * user_store_hints_rows_refresh_callback (they forward other callees). */
void grid_overlay_draw_task_callback(M2C_UNK overlay) {
    void grid_overlay_draw_markers(M2C_UNK, M2C_UNK);
    grid_overlay_draw_markers(overlay, 0);
}

/* Releases a grid overlay's cached draw task: when the handle at GRID_OVERLAY_TASK
 * is set, effect_task_release() marks it for release (the guard's load leaves it in
 * r0) and the slot is cleared. NOTE (same execution): the mark-release-and-clear
 * skeleton is shared with scripting_macros_effect_unlisten and
 * retrieve_marked_units_objective_release_listener_handle; the callee differs, so
 * there is no byte-identical twin. */
void grid_overlay_release_draw_task(void *overlay) {
    M2C_UNK effect_task_release();
    if (M2C_FIELD(overlay, s32 *, GRID_OVERLAY_TASK) != 0) {
        effect_task_release();
        M2C_FIELD(overlay, s32 *, GRID_OVERLAY_TASK) = 0;
    }
}

/* Routes a registered grid-overlay menu entry by the event kind at +12: kind 13
 * forwards a window command, 19/21 gate the overlay's draw task on the event's
 * +24 phase word, and 15 destroys the overlay. `overlay` is the overlay effect.
 * NOTE (same execution): skirmish_overlay_menu_callback shares this kind-at-+12
 * dispatch shape but calls different handlers; no byte-identical whole-function
 * twin, and the three phase-gated actions differ in phase and effect. */
M2C_UNK grid_overlay_menu_handler(s32 overlay, void *event) {
    void grid_overlay_menu_handle_command(void *);
    void grid_overlay_stop_draw_on_phase(void *, void *);
    void grid_overlay_start_draw_on_phase(void *, void *);
    void grid_overlay_destroy_on_phase(void *);
    switch (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET)) {
    case GRID_OVERLAY_EVT_COMMAND:
        grid_overlay_menu_handle_command(event);
        break;
    case GRID_OVERLAY_EVT_STOP_DRAW:
        grid_overlay_stop_draw_on_phase((void *)overlay, event);
        break;
    case GRID_OVERLAY_EVT_START_DRAW:
        grid_overlay_start_draw_on_phase((void *)overlay, event);
        break;
    case GRID_OVERLAY_EVT_DESTROY:
        grid_overlay_destroy_on_phase(event);
        break;
    }
}

#pragma thumb on
/* Kind-13 grid-overlay menu callback: CREATE allocates and sizes the overlay to
 * the current floor, TEXT shows a text line and DRAW starts its draw task; each
 * handled command also flags the selection layer for redraw. The
 * AddText(GetTextBuffer(), text_line_effect_create(0)) pair is the same text-effect
 * execution used by the other UI window handlers; no byte-identical twin. */
void grid_overlay_menu_handle_command(void *event) {
    s32 GetTextBuffer();
    M2C_UNK AddText(s32, s32);
    s32 text_line_effect_create(M2C_UNK);
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *grid_overlay_init(void *, s32, s32);
    void grid_overlay_start_draw_task(void *);
    s32 floor_get_width(s32);
    s32 floor_get_height(s32);
    extern M2C_UNK g_grid_overlay_effect_owner;
    extern s32 g_current_floor;
    extern M2C_UNK g_grid_overlay_holder;
    s32 textBuf;
    s32 floor;
    s32 width;
    s32 handled;
    void *overlay;

    handled = 0;
    switch (M2C_FIELD(event, s32 *, UI_WINDOW_CMD_OFFSET)) {
    case GRID_OVERLAY_CMD_CREATE:
        overlay = effect_alloc(56, &g_grid_overlay_effect_owner, 178);
        if (overlay != 0) {
            floor = g_current_floor;
            width = floor_get_width(floor);
            overlay = grid_overlay_init(overlay, width, floor_get_height(floor));
        }
        M2C_FIELD(&g_grid_overlay_holder, void **, 4) = overlay;
        textBuf = GetTextBuffer();
        AddText(textBuf, text_line_effect_create(0));
        handled = 1;
        break;
    case GRID_OVERLAY_CMD_TEXT:
        textBuf = GetTextBuffer();
        AddText(textBuf, text_line_effect_create(0));
        handled = 1;
        break;
    case GRID_OVERLAY_CMD_DRAW:
        grid_overlay_start_draw_task(M2C_FIELD(&g_grid_overlay_holder, void **, 4));
        handled = 1;
        break;
    }
    if (handled != 0) {
        M2C_FIELD(M2C_FIELD(&g_grid_overlay_holder, void **, 4), s8 *, GRID_OVERLAY_REDRAW_SEL) = 1;
    }
}
void grid_overlay_stop_draw_on_phase(void *overlay, void *event) {
    void grid_overlay_release_draw_task(void *overlay);
    /* Releases a floor-grid overlay's cached draw task when a stop-draw menu
     * event's +24 phase word is 2. NOTE (same execution): grid_overlay_destroy_on_phase
     * gates on this same phase-2 word but destroys the overlay instead, and
     * grid_overlay_start_draw_on_phase reads the word with phase 7 to start the task. */
    M2C_UNK phase = M2C_FIELD(event, s32 *, MENU_EVT_SELECT_SUBCODE);
    if (phase == GRID_OVERLAY_PHASE_STOP_DRAW) {
        grid_overlay_release_draw_task(overlay);
    }
}

void grid_overlay_start_draw_on_phase(void *overlay, void *event) {
    void grid_overlay_start_draw_task(void *);
    /* Starts the floor-grid overlay's draw task when a menu event's +24 phase is 7:
     * flag its selection layer for redraw, then lazily (re)create the task.
     * NOTE (same execution): grid_overlay_stop_draw_on_phase gates on phase 2 of
     * this same +24 word to release the task instead, and
     * grid_overlay_destroy_on_phase reads the same word to destroy the overlay. */
    if (M2C_FIELD(event, s32 *, MENU_EVT_SELECT_SUBCODE) == GRID_OVERLAY_PHASE_START_DRAW) {
        M2C_FIELD(overlay, s8 *, GRID_OVERLAY_REDRAW_SEL) = 1;
        grid_overlay_start_draw_task(overlay);
    }
}

void grid_overlay_release(void *overlay) {
    void **selectionLayer;
    void **rangeLayer;

    /* Tear down a floor-grid overlay: destroy its two flag-array layers through
     * their effect vtables, drop the draw task, then mark the four owned menu
     * event handles for release and clear every field.
     * NOTE (same execution): the vtable[1] + menu-event release pattern is shared
     * with user_button_widget_slot_01 and user_join_wifi_game_release_menu_entries over different fields. */
    selectionLayer = M2C_FIELD(overlay, void ***, GRID_OVERLAY_LAYER_SEL);
    if (selectionLayer != NULL) {
        if (selectionLayer != NULL) {
            M2C_FIELD(*selectionLayer, M2C_UNK(**)(void *), 4)(selectionLayer);
        }
        M2C_FIELD(overlay, void ***, GRID_OVERLAY_LAYER_SEL) = NULL;
    }
    rangeLayer = M2C_FIELD(overlay, void ***, GRID_OVERLAY_LAYER_RANGE);
    if (rangeLayer != NULL) {
        if (rangeLayer != NULL) {
            M2C_FIELD(*rangeLayer, M2C_UNK(**)(void *), 4)(rangeLayer);
        }
        M2C_FIELD(overlay, void ***, GRID_OVERLAY_LAYER_RANGE) = NULL;
    }
    grid_overlay_release_draw_task(overlay);
    if (M2C_FIELD(overlay, s32 *, GRID_OVERLAY_MENU_A) != 0) {
        ref_handle_mark_release(overlay + GRID_OVERLAY_MENU_A);
        M2C_FIELD(overlay, s32 *, GRID_OVERLAY_MENU_A) = 0;
    }
    if (M2C_FIELD(overlay, s32 *, GRID_OVERLAY_MENU_B) != 0) {
        ref_handle_mark_release(overlay + GRID_OVERLAY_MENU_B);
        M2C_FIELD(overlay, s32 *, GRID_OVERLAY_MENU_B) = 0;
    }
    if (M2C_FIELD(overlay, s32 *, GRID_OVERLAY_MENU_C) != 0) {
        ref_handle_mark_release(overlay + GRID_OVERLAY_MENU_C);
        M2C_FIELD(overlay, s32 *, GRID_OVERLAY_MENU_C) = 0;
    }
    if (M2C_FIELD(overlay, s32 *, GRID_OVERLAY_MENU_D) != 0) {
        ref_handle_mark_release(overlay + GRID_OVERLAY_MENU_D);
        M2C_FIELD(overlay, s32 *, GRID_OVERLAY_MENU_D) = 0;
    }
}

/* Destroys the grid overlay when the destroy event's +24 phase is 2: releases the overlay effect held in g_grid_overlay_holder+4, frees it and clears the slot. NOTE (same execution): grid_overlay_stop_draw_on_phase shares this phase-2 gate but stops the draw task instead; ui_window_on_destroy_event uses the same subcode-gated destroy-and-free shape with a different subcode and state global. */
void grid_overlay_destroy_on_phase(void *event) {
    M2C_UNK effect_free(s32);
    M2C_UNK grid_overlay_destroy_and_free(s32);
    extern M2C_UNK g_grid_overlay_holder;
    s32 overlay;

    if (M2C_FIELD(event, s32 *, MENU_EVT_SELECT_SUBCODE) == GRID_OVERLAY_PHASE_DESTROY) {
        overlay = M2C_FIELD(&g_grid_overlay_holder, s32 *, 4);
        if (overlay != 0) {
            if (overlay != 0) {
                grid_overlay_destroy_and_free(overlay);
                effect_free(overlay);
            }
            M2C_FIELD(&g_grid_overlay_holder, s32 *, 4) = 0;
        }
    }
}

void grid_overlay_draw_markers(M2C_UNK overlay, M2C_UNK arg1) {
    void grid_draw_circle_outline();
    M2C_UNK bit_array2_d_clear(s32);
    s32 offset_a;
    s32 offset_b;
    u8 radius;
    void *marker;

    /* Redraw the floor-grid overlay: copy the range redraw flag to the selection
     * flag, clear the range layer, then walk the marker list drawing every marker's
     * circle on the range layer, plus selected markers on the selection layer
     * (clearing their selected flag).  Finally clear the range redraw flag.
     * NOTE (same execution): bit_array2_d_clear here is shared with the other
     * flag-layer owners; no byte-for-byte twin of this whole redraw is known. */
    M2C_FIELD(overlay, u8 *, GRID_OVERLAY_REDRAW_SEL) = (u8)M2C_FIELD(overlay, u8 *, GRID_OVERLAY_REDRAW_RANGE);
    marker = M2C_FIELD(overlay, void **, 4);
    bit_array2_d_clear(M2C_FIELD(overlay, s32 *, GRID_OVERLAY_LAYER_RANGE));
    if (marker != NULL) {
        do {
            radius = M2C_FIELD(marker, u8 *, GRID_MARKER_RADIUS);
            if (radius != 0) {
                offset_a = 0;
                offset_b = 0;
                if (M2C_FIELD(marker, u8 *, GRID_MARKER_OFFSET_A) != 0) {
                    offset_a = 1;
                }
                if (M2C_FIELD(marker, u8 *, GRID_MARKER_OFFSET_B) != 0) {
                    offset_b = 1;
                }
                grid_draw_circle_outline(overlay, M2C_FIELD(overlay, s32 *, GRID_OVERLAY_LAYER_RANGE), M2C_FIELD(overlay, s32 *, GRID_OVERLAY_WIDTH), M2C_FIELD(overlay, s32 *, GRID_OVERLAY_HEIGHT),
                              (s32)M2C_FIELD(marker, u8 *, GRID_MARKER_X), (s32)M2C_FIELD(marker, u8 *, GRID_MARKER_Y), (s32)radius, 1, offset_a, offset_b);
                if (M2C_FIELD(marker, u8 *, GRID_MARKER_SELECTED) != 0) {
                    grid_draw_circle_outline(overlay, M2C_FIELD(overlay, s32 *, GRID_OVERLAY_LAYER_SEL), M2C_FIELD(overlay, s32 *, GRID_OVERLAY_WIDTH), M2C_FIELD(overlay, s32 *, GRID_OVERLAY_HEIGHT),
                                  (s32)M2C_FIELD(marker, u8 *, GRID_MARKER_X), (s32)M2C_FIELD(marker, u8 *, GRID_MARKER_Y), (s32)M2C_FIELD(marker, u8 *, GRID_MARKER_RADIUS), 1,
                                  offset_a, offset_b);
                    M2C_FIELD(overlay, u8 *, GRID_OVERLAY_REDRAW_SEL) = 1U;
                    M2C_FIELD(marker, u8 *, GRID_MARKER_SELECTED) = 0U;
                }
            }
            marker = M2C_FIELD(marker, void **, GRID_MARKER_NEXT);
        } while (marker != NULL);
    }
    M2C_FIELD(overlay, u8 *, GRID_OVERLAY_REDRAW_RANGE) = 0U;
}

/* Fill a horizontal run of cells in the layer's bit-array-2d, clipping x into
 * [0, width-1] and y into [0, height-1]; setBit writes 1 (set) or 0 (clear) into
 * every cell of the clipped row.  y is read through a volatile so its stack load
 * stays after the two x clamps.
 * NOTE (same execution): no byte-for-byte twin of this span filler is known. */
void grid_draw_cell_span(s32 grid, s32 layer, s32 width, s32 height, u32 xStart, u32 xEnd, s32 y, s32 setBit) {
    M2C_UNK bit_array2_d_set_bit(s32, u32, s32, M2C_UNK);
    s32 baseLayer, row;
    M2C_UNK bitValue;
    s32 lastX;
    u32 startX, endX;
    startX = xStart;
    baseLayer = layer;
    if ((s32)startX < 0)
        startX = 0;
    endX = xEnd;
    lastX = width - 1;
    if ((s32)endX > lastX)
        endX = lastX;
    row = *(volatile s32 *)&y;
    if (row < height && row >= 0 && startX <= endX) {
        do {
            if (setBit != 0)
                bitValue = 1;
            else
                bitValue = 0;
            bit_array2_d_set_bit(baseLayer, startX, row, bitValue);
            startX++;
        } while (startX <= endX);
    }
}

/* Rasterises a circle outline on the tile grid with the midpoint circle algorithm,
 * emitting four symmetric horizontal cell spans per step through grid_draw_cell_span.
 * NOTE (same execution): no byte-for-byte twin of this outline routine is known.
 */
void grid_draw_circle_outline(s32 grid, s32 layer, s32 width, s32 height, s32 cx, s32 cy, s32 radius, s32 color, s32 x_offset_a, s32 x_offset_b) {
    volatile s32 right_x, top_y, bottom_y, right_x2, dy_step, dx_step = 1, offset_a, offset_b, center_y, center_x;
    s32 col = 0, row = radius, err = 2 * (1 - radius);

    if (row >= 0) {
        center_x = cx;
        right_x = cx;
        center_y = cy;
        top_y = cy + row;
        bottom_y = center_y;
        right_x2 = center_x + row;
        dy_step = 2 * row - 1;
        offset_a = *(u8 *)&x_offset_a;
        offset_b = *(u8 *)&x_offset_b;
        do {
            s32 t = offset_a + right_x;
            s32 u = center_x - col;
            grid_draw_cell_span(grid, layer, width, height, u, t, center_y - row, color);
            grid_draw_cell_span(grid, layer, width, height, u, t, top_y, color);
            t = offset_b + right_x2;
            u = center_x - row;
            grid_draw_cell_span(grid, layer, width, height, u, t, bottom_y, color);
            grid_draw_cell_span(grid, layer, width, height, u, t, center_y - col, color);
            if (err + row > 0) {
                s32 new_dy;
                --row;
                --top_y;
                --right_x2;
                new_dy = dy_step - 2;
                dy_step = new_dy;
                err -= new_dy;
            }
            if (col > err) {
                s32 new_dx;
                ++col;
                ++right_x;
                ++bottom_y;
                new_dx = dx_step + 2;
                dx_step = new_dx;
                err += new_dx;
            }
        } while (row >= col);
    }
}

s32 effect_tiles_visible(void *fieldView, void *tiles) {
    u8 *getInputFlags();
    M2C_UNK *get_query_state();
    s32 query_state_is_active();
    s32 field_tile_is_visible(s32, u8, u8);

    /* Return nonzero when a debug/input override is active, or when any of the four
     * footprint tile pairs (STRIDE apart, x/y at BOARD_POS_TILE_X/+Y) is visible on
     * the field view's primary fog layer.
     * NOTE (same execution): the getInputFlags / get_query_state /
     * query_state_is_active override prefix is shared with field_marker_update_gated,
     * field_get_fow_tile_mask and the visibility test in main_020A90C4.c; the
     * four-tile field_tile_is_visible tail is shared with particle_effect_is_visible,
     * generic_effect_is_visible and sim_bridge_slot_03. */
    if (*getInputFlags() != 0) {
        goto ret_1;
    }
    if (M2C_FIELD(getInputFlags(), u8 *, 31) != 0) {
        goto ret_1;
    }
    get_query_state();
    if (query_state_is_active() != 0) {
    ret_1:
        return 1;
    }
    if ((field_tile_is_visible(M2C_FIELD(fieldView, s32 *, FIELD_VIEW_FOW_PRIMARY), M2C_FIELD(tiles, u8 *, BOARD_POS_TILE_X), M2C_FIELD(tiles, u8 *, BOARD_POS_TILE_Y)) != 0) ||
        (field_tile_is_visible(M2C_FIELD(fieldView, s32 *, FIELD_VIEW_FOW_PRIMARY), M2C_FIELD(tiles, u8 *, BOARD_POS_TILE_X + 3 * EFFECT_FOOTPRINT_STRIDE), M2C_FIELD(tiles, u8 *, BOARD_POS_TILE_Y + 3 * EFFECT_FOOTPRINT_STRIDE)) != 0) ||
        (field_tile_is_visible(M2C_FIELD(fieldView, s32 *, FIELD_VIEW_FOW_PRIMARY), M2C_FIELD(tiles, u8 *, BOARD_POS_TILE_X + EFFECT_FOOTPRINT_STRIDE), M2C_FIELD(tiles, u8 *, BOARD_POS_TILE_Y + EFFECT_FOOTPRINT_STRIDE)) != 0) ||
        (field_tile_is_visible(M2C_FIELD(fieldView, s32 *, FIELD_VIEW_FOW_PRIMARY), M2C_FIELD(tiles, u8 *, BOARD_POS_TILE_X + 2 * EFFECT_FOOTPRINT_STRIDE), M2C_FIELD(tiles, u8 *, BOARD_POS_TILE_Y + 2 * EFFECT_FOOTPRINT_STRIDE)) != 0)) {
        return 1;
    }
    return 0;
}

/* Add `renderNode` to the field view's +0 render-node s_list unless it is already
 * there, then flag the view's render list as changed. The membership check uses
 * the original unprototyped call, which passes `view` and `renderNode` in the
 * argument registers left live by the prologue.
 * NOTE (same execution): field_view_unregister_render_node is the exact inverse --
 * the same ui_deferred_functor_list_contains gate with s_list_erase instead of
 * s_list_push_front_at4, followed by the same FIELD_VIEW_RENDER_LIST_DIRTY store. */
void field_view_register_render_node(void *view, M2C_UNK renderNode) {
    s32 ui_deferred_functor_list_contains();
    M2C_UNK s_list_push_front_at4(void *, M2C_UNK);
    if (ui_deferred_functor_list_contains() == 0) {
        s_list_push_front_at4(view, renderNode);
        M2C_FIELD(view, s8 *, FIELD_VIEW_RENDER_LIST_DIRTY) = 1;
    }
}

void field_view_unregister_render_node(void *fieldView, M2C_UNK renderNode) {
    M2C_UNK s_list_erase(void *, M2C_UNK);
    /* Removes a visual render node from the field view's list while a deferred
     * functor pass is active, then flags the view to refresh its rendering.
     * NOTE (same execution): field_view_register_render_node is the paired insert,
     * using the opposite contains() guard and the same FIELD_VIEW_RENDER_NODE_DIRTY store. */
    if (ui_deferred_functor_list_contains() != 0) {
        s_list_erase(fieldView, renderNode);
        M2C_FIELD(fieldView, s8 *, FIELD_VIEW_RENDER_NODE_DIRTY) = 1;
    }
}

/* Returns the global 624-byte query/debug state object built by
 * query_state_init() and torn down by query_state_destroy(). */
M2C_UNK *get_query_state(void) {
    extern M2C_UNK g_query_state;
    return &g_query_state;
}

void *query_state_init(void *state) {
    M2C_UNK text_window_init(void *);
    M2C_UNK real_time_timer_init(void *);
    extern M2C_UNK g_game_event_window_vtable;
    extern M2C_UNK g_save_event_window_vtable;
    void *eventWindow;

    /* Constructs the global query/debug state: clears its sub-object slots, menu
     * handles and flags, builds a real-time timer and two event TextWindows with
     * their vtables, and seeds the paged-text step.  NOTE (same execution): the
     * clear-then-embed-subobjects outline is shared with other UI constructors,
     * but no byte-identical twin of this whole initializer is known. */
    M2C_FIELD(state, s32 *, QUERY_STATE_SUBOBJ_0) = 0;
    M2C_FIELD(state, s32 *, QUERY_STATE_SUBOBJ_1) = 0;
    M2C_FIELD(state, s32 *, QUERY_STATE_SUBOBJ_2) = 0;
    M2C_FIELD(state, s32 *, QUERY_STATE_SUBOBJ_3) = 0;
    M2C_FIELD(state, s32 *, QUERY_STATE_MENU_A) = 0;
    M2C_FIELD(state, s32 *, QUERY_STATE_MENU_B) = 0;
    M2C_FIELD(state, s32 *, QUERY_STATE_FLAG_0) = 0;
    M2C_FIELD(state, s32 *, QUERY_STATE_FLAG_1) = 0;
    M2C_FIELD(state, s32 *, QUERY_STATE_FLAG_2) = 0;
    M2C_FIELD(state, s32 *, QUERY_STATE_FLAG_3) = 0;
    M2C_FIELD(state, s32 *, QUERY_STATE_FLAG_4) = 0;
    M2C_FIELD(state, s32 *, QUERY_STATE_FLAG_5) = 0;
    real_time_timer_init(state + QUERY_STATE_TIMER);
    eventWindow = state + QUERY_STATE_GAME_EVENT_WINDOW;
    text_window_init(eventWindow);
    M2C_FIELD(state, M2C_UNK **, QUERY_STATE_GAME_EVENT_WINDOW) = &g_game_event_window_vtable;
    M2C_FIELD(eventWindow, s8 *, GAME_EVENT_WIN_FLAG_A) = 0;
    M2C_FIELD(eventWindow, s32 *, GAME_EVENT_WIN_COUNTER) = 0;
    M2C_FIELD(eventWindow, s8 *, GAME_EVENT_WIN_FLAG_B) = 0;
    M2C_FIELD(eventWindow, s8 *, GAME_EVENT_WIN_FLAG_C) = 0;
    M2C_FIELD(eventWindow, s32 *, GAME_EVENT_WIN_MODE) = 0;
    text_window_init(state + QUERY_STATE_SAVE_EVENT_WINDOW);
    M2C_FIELD(state, M2C_UNK **, QUERY_STATE_SAVE_EVENT_WINDOW) = &g_save_event_window_vtable;
    M2C_FIELD(state, s32 *, QUERY_STATE_PAGED_TEXT_STEP) = QUERY_STATE_PAGED_TEXT_STEP_INIT;
    return state;
}

/* Destructor of the global query/debug state (the object built by query_state_init):
 * destroys each TextWindow's four 12-byte text buffers and its main text, highest
 * window first, then tears down the real-time timer at QUERY_STATE_TIMER.
 * NOTE (same execution): skirmish_session_destroy, mission_base_slot_00/01 and the
 * text-window slot_00 helpers use the same destroy-array / free-text / release-timer
 * teardown skeleton on other owners. */
s32 query_state_destroy(s32 self) {
    M2C_UNK text_free(s32);
    M2C_UNK real_time_timer_slot_00(s32);
    M2C_UNK cxx_destroy_array(s32, M2C_UNK, M2C_UNK, M2C_UNK (*)(s32));
    cxx_destroy_array(self + QUERY_STATE_SAVE_EVENT_WINDOW + TW_TEXT_LIST, TW_TEXT_LIST_COUNT, TW_TEXT_LIST_STRIDE, text_free);
    text_free(self + QUERY_STATE_SAVE_EVENT_WINDOW + TW_MAIN_TEXT);
    cxx_destroy_array(self + QUERY_STATE_GAME_EVENT_WINDOW + TW_TEXT_LIST, TW_TEXT_LIST_COUNT, TW_TEXT_LIST_STRIDE, text_free);
    text_free(self + QUERY_STATE_GAME_EVENT_WINDOW + TW_MAIN_TEXT);
    real_time_timer_slot_00(self + QUERY_STATE_TIMER);
    return self;
}

/* Registers the three random-event result menu entries on the query state at boot:
 * kinds 0/15/16 (no dispatch case, close, paged-text C) with registration ids
 * 110/118/144, all dispatched by random_event_result_menu_handler, caching the
 * handles at QUERY_STATE_MENU_A/+B/+C.
 * NOTE (same execution): the create_menu_entry setup shape is shared with
 * random_event_result_window_init, random_event_result_query_confirm_menu_init and
 * the other boot menu registrars; no byte-identical twin of this three-entry
 * registration is known. */
void query_state_register_result_menus(void *queryState) {
    extern M2C_UNK g_ui_effect_alloc_desc;
    extern M2C_UNK random_event_result_menu_handler;

    /* Register the query state's three result-window menu entries: a no-op entry at
     * +36, the close-message entry at +40 and the paged-text entry at +44, all using
     * the shared UI alloc descriptor and dispatched by random_event_result_menu_handler.
     * NOTE (same execution): the create_menu_entry setup shape is shared with
     * grid_overlay_set_size and the result-screen menu init helpers; this particular
     * three-entry combination has no byte-identical twin. */
    M2C_FIELD(queryState, s32 *, QUERY_STATE_MENU_A) = create_menu_entry(GetTextBuffer(), RESULT_MENU_EVT_NONE, &random_event_result_menu_handler, queryState, &g_ui_effect_alloc_desc, QUERY_STATE_MENU_LINE_NONE);
    M2C_FIELD(queryState, s32 *, QUERY_STATE_MENU_B) = create_menu_entry(GetTextBuffer(), RESULT_MENU_EVT_CLOSE, &random_event_result_menu_handler, queryState, &g_ui_effect_alloc_desc, QUERY_STATE_MENU_LINE_CLOSE);
    M2C_FIELD(queryState, s32 *, QUERY_STATE_MENU_C) = create_menu_entry(GetTextBuffer(), RESULT_MENU_EVT_PAGED_TEXT_C, &random_event_result_menu_handler, queryState, &g_ui_effect_alloc_desc, QUERY_STATE_MENU_LINE_TEXT);
}

void mission_get_active_param_blueprint_list(void) {
    M2C_UNK script_info_menu_get_active();
    M2C_UNK mission_get_param_blueprint_list();
    /* Return the catalog blueprint list of the active script-info mission: the active
     * handle fetched by the first call stays in r0 and is passed on as the mission
     * argument of the second. NOTE (same execution): hud_refresh_unit_icons is the
     * same two-call forwarder shape with different callees. */
    script_info_menu_get_active();
    mission_get_param_blueprint_list();
}

/* Marks each of the four cached menu-entry handles of a random-event result window
 * for release and clears its four handle slots.
 * NOTE (same execution): this is the same mark-release-then-clear sequence over a
 * contiguous run of handles as user_army_squad_manager_release_listeners; here each
 * clear targets its matching slot, unlike that function's repeated slot. */
void release_result_window_menu_entries(void *resultWindow) {
    ref_handle_mark_release((u8 *)resultWindow + RESULT_WINDOW_MENU_A);
    *(s32 *)((u8 *)resultWindow + RESULT_WINDOW_MENU_A) = 0;
    ref_handle_mark_release((u8 *)resultWindow + RESULT_WINDOW_MENU_B);
    *(s32 *)((u8 *)resultWindow + RESULT_WINDOW_MENU_B) = 0;
    ref_handle_mark_release((u8 *)resultWindow + RESULT_WINDOW_MENU_C);
    *(s32 *)((u8 *)resultWindow + RESULT_WINDOW_MENU_C) = 0;
    ref_handle_mark_release((u8 *)resultWindow + RESULT_WINDOW_MENU_D);
    *(s32 *)((u8 *)resultWindow + RESULT_WINDOW_MENU_D) = 0;
}

/* Initialise the random-event result window: copy the event's text object into the
 * window at +108, clear its two gate bytes and retry counter, create the four menu
 * entries dispatched by random_event_result_menu_handler, and append the opening line.
 * NOTE (same execution): no byte-identical twin of this four-entry setup is known;
 * the create_menu_entry shape is shared with the other menu initializers in this file. */
void random_event_result_window_init(void *window) {
    s32 GetTextBuffer();
    M2C_UNK AddText(s32, s32);
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    M2C_UNK game_event_window_copy_state(s32);
    s32 game_event_with_game_parameters_create(void *);
    extern M2C_UNK g_ui_effect_alloc_desc;
    extern M2C_UNK random_event_result_menu_handler;
    s32 textBuf;

    game_event_window_copy_state(window + RESULT_WINDOW_TEXT_OBJ);
    M2C_FIELD(window, s8 *, RESULT_WINDOW_FLAG_A) = 0;
    M2C_FIELD(window, s8 *, RESULT_WINDOW_FLAG_B) = 0;
    M2C_FIELD(window, s32 *, RESULT_WINDOW_COUNTER) = 0;
    M2C_FIELD(window, s32 *, RESULT_WINDOW_MENU_A) = create_menu_entry(GetTextBuffer(), 13, &random_event_result_menu_handler, window, &g_ui_effect_alloc_desc, 220);
    M2C_FIELD(window, s32 *, RESULT_WINDOW_MENU_B) = create_menu_entry(GetTextBuffer(), 14, &random_event_result_menu_handler, window, &g_ui_effect_alloc_desc, 229);
    M2C_FIELD(window, s32 *, RESULT_WINDOW_MENU_C) = create_menu_entry(GetTextBuffer(), 11, &random_event_result_menu_handler, window, &g_ui_effect_alloc_desc, 239);
    M2C_FIELD(window, s32 *, RESULT_WINDOW_MENU_D) = create_menu_entry(GetTextBuffer(), 7, &random_event_result_menu_handler, window, &g_ui_effect_alloc_desc, 248);
    textBuf = GetTextBuffer();
    AddText(textBuf, game_event_with_game_parameters_create(window + RESULT_WINDOW_TEXT_OBJ));
}

/* UI window callback for the catalog-event window (dispatched for menu kind 13).
 * Clears the state flag at +348, then on CATALOG_EVT_CMD_ASSIGN copies the
 * event's special-blueprint list/count into the state and, for each of the four
 * teams, scans the event's four reference slots: a slot whose actor equals the
 * team index has its blueprint id written into that team's 164-byte item-view
 * record at +100.  CATALOG_EVT_CMD_START issues a command, registers the query
 * listener and arms two timing callbacks; INFO/INFO_ALT only show a text line.
 * NOTE (same execution): the AddText(GetTextBuffer(), text_line_effect_create(0)) pairs
 * are the same text-effect execution as grid_overlay_menu_handle_command's cases 6/16 and the
 * other UI window handlers; the four-slot scan shares catalog_event_slot_blueprint_ref and
 * event_slot_actor with catalog_prune_unused (main_02001F3C.c). */
void catalog_event_window_handler(void *state, void *event) {
    M2C_UNK team_inventory_flag_step_create(s32);
    M2C_UNK GetTextBuffer();
    M2C_UNK AddText(s32, s32);
    void *catalog_event_slot_blueprint_ref(void *, s32);
    s32 event_slot_actor(void *, s32);
    M2C_UNK brightness_fade_restore_init(M2C_UNK *, M2C_UNK);
    s32 text_line_effect_create(M2C_UNK);
    M2C_UNK query_enqueue_pending_effect();
    extern M2C_UNK data_021510d0;
    extern M2C_UNK data_021510e8;
    extern M2C_UNK g_skirmish_session_state;
    void *blueprint;
    s32 slotIdx;
    u8 *teamSlot;
    s32 textBuf;
    s32 actorIdx;

    teamSlot = (u8 *)state;
    actorIdx = 0;
    M2C_FIELD(teamSlot, s8 *, CATALOG_WINDOW_FLAG) = 0;
    switch (M2C_FIELD(event, s32 *, UI_WINDOW_CMD_OFFSET)) {
    case CATALOG_EVT_CMD_ASSIGN:
        M2C_FIELD(teamSlot, s32 *, CATALOG_SPECIAL_LIST) = M2C_FIELD(event, s32 *, CATALOG_SPECIAL_LIST);
        M2C_FIELD(teamSlot, s32 *, CATALOG_SPECIAL_COUNT) = M2C_FIELD(event, s32 *, CATALOG_SPECIAL_COUNT);
        do {
            slotIdx = 0;
            do {
                if (actorIdx == event_slot_actor(event, slotIdx)) {
                    blueprint = catalog_event_slot_blueprint_ref(event, slotIdx);
                    if (blueprint != NULL) {
                        M2C_FIELD((u8 *)&g_skirmish_session_state + ITEM_VIEW_RECORD_STRIDE * (u8)M2C_FIELD(teamSlot, s32 *, CATALOG_WINDOW_TEAM_INDEX), s32 *, ITEM_VIEW_RECORD_PICK) =
                            M2C_FIELD(M2C_FIELD(blueprint, void **, 40), u8 *, 4);
                    }
                }
                slotIdx += 1;
            } while (slotIdx < CATALOG_EVENT_REF_SLOTS);
            teamSlot += 4;
            actorIdx += 1;
        } while (actorIdx < 4);
        return;
    case CATALOG_EVT_CMD_START:
        team_inventory_flag_step_create(M2C_FIELD(teamSlot, s32 *, CATALOG_SPECIAL_LIST));
        query_enqueue_pending_effect();
        textBuf = GetTextBuffer();
        AddText(textBuf, text_line_effect_create(0));
        brightness_fade_restore_init(&g_main_brightness_fade, 8);
        brightness_fade_restore_init(&g_sub_brightness_fade, 8);
        return;
    case CATALOG_EVT_CMD_INFO:
    case CATALOG_EVT_CMD_INFO_ALT:
        textBuf = GetTextBuffer();
        AddText(textBuf, text_line_effect_create(0));
        return;
    }
}

/* Handles the retry entry (RESULT_MENU_EVT_RETRY) of the random-event result window.
 * With a zero event subcode and both gate bytes clear it advances the retry counter and
 * shows the next result-text page, releasing the cached menu entries once the text is
 * exhausted; otherwise it saves the subcode as the result code and opens the query-result
 * menu. NOTE (same execution): the counter-advance + GetTextBuffer/AddText page display is
 * the same text-paging execution used by random_event_result_paged_text_a and
 * random_event_result_paged_text_b, and the query_result_menu_init tail is the shared query-result
 * window setup used by those handlers and random_event_result_query_confirm. */
void random_event_result_retry(void *window, void *event) {
    s32 textBuf;
    M2C_FIELD(window, s8 *, RESULT_WINDOW_FLAG_A) = 1;
    if (M2C_FIELD(event, s32 *, MENU_EVT_SELECT_SUBCODE) == 0 && M2C_FIELD(window, u8 *, RESULT_WINDOW_FLAG_B) == 0 && M2C_FIELD(window, u8 *, RESULT_WINDOW_RETRY_GATE) == 0) {
        M2C_FIELD(window, s32 *, RESULT_WINDOW_COUNTER) += 1;
        if (M2C_FIELD(window, s32 *, RESULT_WINDOW_COUNTER) == RESULT_WINDOW_RETRY_MAX) {
            release_result_window_menu_entries(window);
            return;
        }
        textBuf = GetTextBuffer();
        AddText(textBuf, game_event_with_game_parameters_create((u8 *)window + RESULT_WINDOW_TEXT_OBJ));
        return;
    }
    M2C_FIELD(window, u8 *, RESULT_WINDOW_RETRY_GATE) = 0;
    M2C_FIELD(window, s32 *, RESULT_WINDOW_RESULT_CODE) = M2C_FIELD(event, s32 *, MENU_EVT_SELECT_SUBCODE);
    query_result_menu_init(window);
}

/* Set up the random-event result window's query-confirm submenu: clear its gate byte and
 * page counter, create the confirmation and paged-text menu entries dispatched by
 * random_event_result_menu_handler, and append the first text line.
 * NOTE (same execution): no byte-identical twin; func_020a23a4 builds the sibling kinds
 * 19/20 menu pair with the same shape but different offsets and registration ids. */
void random_event_result_query_confirm_menu_init(void *window) {
    s32 textBuf;
    extern M2C_UNK g_ui_effect_alloc_desc;
    extern M2C_UNK random_event_result_menu_handler;
    M2C_FIELD(window, s8 *, RESULT_QUERY_GATE) = 0;
    M2C_FIELD(window, s32 *, RESULT_QUERY_PAGE_COUNTER) = 0;
    M2C_FIELD(window, s32 *, RESULT_QUERY_MENU_CONFIRM) = create_menu_entry(GetTextBuffer(), RESULT_MENU_EVT_QUERY_CONFIRM, &random_event_result_menu_handler, window, &g_ui_effect_alloc_desc, 372);
    M2C_FIELD(window, s32 *, RESULT_QUERY_MENU_PAGED_TEXT) = create_menu_entry(GetTextBuffer(), RESULT_MENU_EVT_PAGED_TEXT_B, &random_event_result_menu_handler, window, &g_ui_effect_alloc_desc, 381);
    textBuf = GetTextBuffer();
    AddText(textBuf, unpause_game_event_create(M2C_FIELD(window, s32 *, RESULT_QUERY_PAGE_COUNTER)));
}

/* Clear the query-confirm submenu gate. On the unpause subcode, when no query
 * override is active, queue the team-inventory flag step for the current query id
 * and append the unpause message line.
 * NOTE (same execution): random_event_result_open_query_menu follows the same
 * gate-clear / spawn-flag-step / enqueue / AddText(GetTextBuffer(), ...create(1))
 * path (with subcode 0, a different flag category and an extra listener), and
 * random_event_result_release_query_listener shares the AddText tail. No
 * byte-identical whole-function twin is known. */
void random_event_result_query_confirm(void *queryState, void *event) {
    M2C_UNK flag_step_command_effect_create_13(s32);
    s32 unpause_game_result_event_create(M2C_UNK);
    M2C_UNK query_enqueue_pending_effect();
    s32 textBuf;

    M2C_FIELD(queryState, s8 *, RESULT_QUERY_GATE) = 0;
    if (M2C_FIELD(event, s32 *, MENU_EVT_SELECT_SUBCODE) == RESULT_QUERY_CONFIRM_SUBCODE_UNPAUSE) {
        if (M2C_FIELD(queryState, u8 *, QUERY_STATE_ACTIVE) == 0) {
            flag_step_command_effect_create_13(M2C_FIELD(queryState, s32 *, QUERY_STATE_ID));
            query_enqueue_pending_effect();
        }
        textBuf = GetTextBuffer();
        AddText(textBuf, unpause_game_result_event_create(1));
    }
}

/* Handles the paged-text entry (kind RESULT_MENU_EVT_PAGED_TEXT_B) of the random-event
 * result window's query-confirm submenu: sets the gate byte, and on a selection event
 * advances the page counter and appends the next text line, releasing the cached
 * confirm/paged-text menu handles once the last page is reached; with no subcode it
 * falls back to query_result_menu_init.
 * NOTE (same execution): the counter-advance + GetTextBuffer/AddText page display and
 * the query_result_menu_init tail are the same text-paging execution used by
 * random_event_result_paged_text_a/_c and random_event_result_retry; only the
 * counter/handle offsets and page limit differ. */
void random_event_result_paged_text_b(void *window, void *event) {
    s32 unpause_game_event_create(s32);
    M2C_UNK query_result_menu_init();
    s32 textBuf;
    M2C_FIELD(window, s8 *, RESULT_QUERY_GATE) = 1;
    if (M2C_FIELD(event, u8 *, MENU_EVT_SELECT_SUBCODE) != 0) {
        M2C_FIELD(window, s32 *, RESULT_QUERY_PAGE_COUNTER) = (s32)(M2C_FIELD(window, s32 *, RESULT_QUERY_PAGE_COUNTER) + 1);
        if (M2C_FIELD(window, s32 *, RESULT_QUERY_PAGE_COUNTER) == 9) {
            ref_handle_mark_release(window + RESULT_QUERY_MENU_CONFIRM);
            M2C_FIELD(window, s32 *, RESULT_QUERY_MENU_CONFIRM) = 0;
            ref_handle_mark_release(window + RESULT_QUERY_MENU_PAGED_TEXT);
            M2C_FIELD(window, s32 *, RESULT_QUERY_MENU_PAGED_TEXT) = 0;
            return;
        }
        textBuf = GetTextBuffer();
        AddText(textBuf, unpause_game_event_create(M2C_FIELD(window, s32 *, RESULT_QUERY_PAGE_COUNTER)));
        return;
    }
    query_result_menu_init(window);
}

/* Returns whether a commit-worthy skirmish result is present: the query state's
 * result-count word must be zero, the active team's stage flag must be
 * SKIRMISH_STAGE_FLAG_CLEARED, and SKIRMISH_RESULT_FLAG must be set.
 * NOTE (same execution): the stage-flag/result-flag test is the same condition used
 * by skirmish_overlay_finalize_collection and the campaign-result selector, with
 * only the leading QUERY_STATE_COUNT check added here. */
s32 skirmish_result_is_valid(void *queryState) {
    extern M2C_UNK g_skirmish_session_state;
    extern u8 g_stage_flags[];
    extern M2C_UNK g_skirmish_flags;
    if (M2C_FIELD(queryState, s32 *, QUERY_STATE_COUNT) == 0 &&
        g_stage_flags[M2C_FIELD(&g_skirmish_session_state, u8 *, SKIRMISH_SESSION_FLAG) * SKIRMISH_UNIT_STAT_STRIDE] == SKIRMISH_STAGE_FLAG_CLEARED &&
        M2C_FIELD(&g_skirmish_flags, u8 *, SKIRMISH_RESULT_FLAG) != 0)
        return 1;
    return 0;
}

/* Flags the cached query-result listener handle on the result window for release, then
 * clears the cache slot. Used by the close-message listener-release path.
 * NOTE (same execution): the other result-menu close handlers use the same
 * release-handle-then-zero idiom on their cached menu handles. */
void release_cached_query_listener(void *queryState) {
    M2C_UNK ref_handle_mark_release_value(s32);
    ref_handle_mark_release_value(M2C_FIELD(queryState, s32 *, RESULT_QUERY_MENU_LISTENER));
    M2C_FIELD(queryState, s32 *, RESULT_QUERY_MENU_LISTENER) = 0;
}

/* Forces the random-event result window onto the query-result path: setting the
 * retry gate makes random_event_result_retry save the subcode and open the query
 * menu instead of advancing the retry page. `window` is the query-state object
 * that carries the result window.
 * NOTE (same execution): random_event_result_decline is the identical one-store
 * byte-flag setter (it writes the gate at +349 instead), so the two share the
 * same execution; neither is a byte-identical whole-function twin. */
void result_window_set_retry_gate(void *window) {
    M2C_FIELD(window, s8 *, RESULT_WINDOW_RETRY_GATE) = 1;
}

void random_event_result_close_message(void *queryState, void *event) {
    s32 subcode;

    /* Clears the result's paged-text gate when the message line is closed. Subcode 0 first
     * releases the cached query-result listener; subcodes 4 and 5 are plain closes. Every
     * path then appends the idle message line. NOTE (same execution): the plain-close
     * AddText(GetTextBuffer(), idle_line_text_effect_create()) tail is shared with
     * score_screen_event_handler, query_result_event_handler and retry_result_event_handler;
     * no byte-identical whole-function twin of the close handler is known. */
    M2C_FIELD(queryState, s8 *, QUERY_STATE_PAGED_TEXT_GATE) = 0;
    subcode = M2C_FIELD(event, s32 *, MENU_EVT_SELECT_SUBCODE);
    switch (subcode) {
    case RESULT_CLOSE_SUBCODE_RELEASE_LISTENER:
        release_cached_query_listener(queryState);
        AddText(GetTextBuffer(), idle_line_text_effect_create());
        break;
    case RESULT_CLOSE_SUBCODE_PLAIN_A:
    case RESULT_CLOSE_SUBCODE_PLAIN_B:
        AddText(GetTextBuffer(), idle_line_text_effect_create());
        break;
    }
}

void random_event_result_paged_text_c(void *queryState) {
    M2C_UNK AddText(s32, s32);
    M2C_UNK ref_handle_mark_release(void *);
    s32 make_paged_text_c_page(s32);
    s32 textBuf;

    /* Advance the random-event result's paged text (event kind 16): raise the gate,
     * bump QUERY_STATE_PAGED_TEXT_STEP and, on the last page, mark both cached menu
     * handles for release and clear them; otherwise append the current page's text.
     * NOTE (same execution): random_event_result_paged_text_a and _b run the same
     * bump/check/release-or-append sequence with different counters, page limits,
     * text factories and menu-handle offsets; no byte-identical whole-function twin. */
    M2C_FIELD(queryState, s8 *, QUERY_STATE_PAGED_TEXT_GATE) = 1;
    M2C_FIELD(queryState, s32 *, QUERY_STATE_PAGED_TEXT_STEP) = (s32)(M2C_FIELD(queryState, s32 *, QUERY_STATE_PAGED_TEXT_STEP) + 1);
    if (M2C_FIELD(queryState, s32 *, QUERY_STATE_PAGED_TEXT_STEP) == QUERY_STATE_PAGED_TEXT_STEP_MAX) {
        ref_handle_mark_release(queryState + QUERY_STATE_MENU_B);
        M2C_FIELD(queryState, s32 *, QUERY_STATE_MENU_B) = 0;
        ref_handle_mark_release(queryState + QUERY_STATE_MENU_C);
        M2C_FIELD(queryState, s32 *, QUERY_STATE_MENU_C) = 0;
        return;
    }
    textBuf = GetTextBuffer();
    AddText(textBuf, make_paged_text_c_page(M2C_FIELD(queryState, s32 *, QUERY_STATE_PAGED_TEXT_STEP)));
}

#pragma thumb on
/* Message-window event callback (registered for text buffer 15): on event 8 shows
 * the idle line, on 10 sets up a 240-byte game-event effect and its text window,
 * on 11 seeds an RNG and either shows a random-event result window or an outcome
 * animation.  Same event-dispatch shape (switch on event->type, cases 8/10/11) as
 * score_screen_event_handler, query_result_event_handler and result_menu_back_handler. */
void retry_result_event_handler(void *manager, void *event) {
    M2C_UNK msg_ui_refresh();
    M2C_UNK gfx_switch_display_mode(s32);
    M2C_UNK ui_manager_set_mode(s32);
    s32 GetTextBuffer();
    s32 idle_line_text_effect_create(void);
    M2C_UNK AddText(s32, s32);
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK text_window_init(void *);
    void text_window_copy(void *, void *);
    void skirmish_selection_window_copy_init(s32);
    M2C_UNK text_free(s32);
    M2C_UNK cxx_destroy_array(s32, s32, s32, M2C_UNK (*)(s32));
    void *mission_get_by_item_message_id(s32);
    u32 compute_clock_seed(void);
    s32 rng_next_below(void *, s32);
    void script_info_menu_set_active(void *);
    M2C_UNK *get_query_state();
    void random_event_result_window_init();
    void get_hud_context();
    void hud_icon_load_session_run();
    void *menu_clone_node_chain(s32);
    void menu_tree_transfer_clear_secondary(void);
    void menu_tree_transfer_clear_primary(void);
    void show_message_dialog(void *, s32);
    void show_default_bg_dialog(void *);
    extern u8 skirmish_selection_state[];
    extern s32 g_selected_item_message_id;
    extern u8 g_game_event_effect_holder[];
    extern M2C_UNK g_ui_effect_alloc_desc;
    extern M2C_UNK data_0213b728;
    extern u8 g_sim_rng_vtable[];
    u8 resultWindow[240];
    u8 textWindow[236];
    u32 rngState[7];
    void *effect, *oldEffect;
    s32 textBuf, outcome;
    switch (M2C_FIELD(event, s32 *, MSG_WIN_EVT_OFFSET)) {
    case 8:
        if (M2C_FIELD(manager, u8 *, MSG_WIN_MGR_ACTIVE))
            msg_ui_refresh();
        gfx_switch_display_mode(1);
        ui_manager_set_mode(1);
        textBuf = GetTextBuffer();
        AddText(textBuf, idle_line_text_effect_create());
        break;
    case 10:
        if (M2C_FIELD(manager, u8 *, MSG_WIN_MGR_ACTIVE))
            msg_ui_refresh();
        textBuf = GetTextBuffer();
        AddText(textBuf, idle_line_text_effect_create());
        g_selected_item_message_id = M2C_FIELD(skirmish_selection_state, s32 *, 108);
        effect = M2C_FIELD(g_game_event_effect_holder, void **, 4);
        if (!effect) {
            if (effect)
                M2C_FIELD(*(void **)effect, void (**)(void *), 4)(effect);
            M2C_FIELD(g_game_event_effect_holder, void **, 4) = 0;
        }
        effect = effect_alloc(240, &g_ui_effect_alloc_desc, 711);
        if (effect) {
            text_window_init(effect);
            *(void **)effect = &g_game_event_window_vtable;
            M2C_FIELD(effect, u8 *, GAME_EVENT_WIN_FLAG_A) = 1;
            M2C_FIELD(effect, s32 *, GAME_EVENT_WIN_COUNTER) = 0;
        }
        M2C_FIELD(g_game_event_effect_holder, void **, 4) = effect;
        skirmish_selection_window_copy_init((s32)textWindow);
        text_window_copy(effect, textWindow);
        cxx_destroy_array((s32)(textWindow + TW_TEXT_LIST), 4, 12, text_free);
        text_free((s32)(textWindow + TW_MAIN_TEXT));
        break;
    case 11:
        ref_handle_mark_release(manager + MSG_WIN_MGR_CACHED_MENU);
        M2C_FIELD(manager, s32 *, MSG_WIN_MGR_CACHED_MENU) = 0;
        effect = mission_get_by_item_message_id(g_selected_item_message_id);
        textBuf = compute_clock_seed();
        rngState[0] = (u32)g_sim_rng_vtable;
        *(u64 *)&rngState[1] = (u32)textBuf;
        *(u64 *)&rngState[3] = 6726279311198226789ULL;
        *(u64 *)&rngState[5] = 2531011ULL;
        text_window_copy(effect + 4, M2C_FIELD(g_game_event_effect_holder, void **, 4));
        M2C_FIELD(effect, s32 *, 40) = rng_next_below(rngState, 0);
        oldEffect = M2C_FIELD(g_game_event_effect_holder, void **, 4);
        if (oldEffect)
            M2C_FIELD(*(void **)oldEffect, void (**)(void *), 4)(oldEffect);
        outcome = (s32)(M2C_FIELD(g_game_event_effect_holder, void **, 4) = 0);
        switch (outcome) {
        case 0:
            text_window_init(resultWindow);
            *(void **)resultWindow = &g_game_event_window_vtable;
            M2C_FIELD(resultWindow, u8 *, GAME_EVENT_WIN_FLAG_A) = 1;
            M2C_FIELD(resultWindow, s32 *, GAME_EVENT_WIN_COUNTER) = 0;
            text_window_copy(resultWindow, effect + 4);
            script_info_menu_set_active(effect);
            random_event_result_window_init(get_query_state(), resultWindow);
            cxx_destroy_array((s32)(resultWindow + TW_TEXT_LIST), 4, 12, text_free);
            text_free((s32)(resultWindow + TW_MAIN_TEXT));
            break;
        default:
        case 1:
        case 2:
        case 3:
            gfx_switch_display_mode(1);
            ui_manager_set_mode(1);
            get_hud_context();
            hud_icon_load_session_run();
            oldEffect = menu_clone_node_chain(0);
            menu_tree_transfer_clear_secondary();
            menu_tree_transfer_clear_primary();
            if (outcome == 3)
                show_message_dialog(oldEffect, 0);
            else
                show_default_bg_dialog(oldEffect);
            break;
        }
        break;
    }
}
/* Construct a copy of the cached skirmish-selection text window in `dstWindow`.
 * NOTE (same execution): the tail-call wrapper shape matches
 * grid_overlay_draw_task_callback in this file -- one forwarded call, no stack
 * frame; only the callee and the source global differ. */
void skirmish_selection_window_copy_init(M2C_UNK dstWindow) {
    M2C_UNK skirmish_selection_window_copy_construct(M2C_UNK, TextWindow *);
    extern TextWindow skirmish_selection_text_window;
    skirmish_selection_window_copy_construct(dstWindow, &skirmish_selection_text_window);
}

void result_menu_back_handler(void *manager, void *event) {
    s32 textBuf;

    /* On a plain back activation of a result screen, release and clear the cached
     * back menu entry, rewind the result's paged-text step to page 0 and append that
     * page's text. NOTE (same execution): the release/clear/append tail matches
     * random_event_result_paged_text_c's page branch and the event-check/close
     * prefix of user_campaign_credits_select_callback and
     * user_campaign_group_result_select_callback, but the kind-31 gate and the
     * page-0 rewind are unique here; no byte-identical whole-function twin. */
    if ((M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) == RESULT_MENU_KIND_BACK) && (M2C_FIELD(event, s32 *, MENU_EVT_SELECT_SUBCODE) == RESULT_BACK_SUBCODE_NONE)) {
        ref_handle_mark_release(manager + MSG_WIN_MGR_BACK_MENU);
        M2C_FIELD(manager, s32 *, MSG_WIN_MGR_BACK_MENU) = 0;
        M2C_FIELD(manager, s32 *, QUERY_STATE_PAGED_TEXT_STEP) = 0;
        textBuf = GetTextBuffer();
        AddText(textBuf, make_paged_text_c_page(M2C_FIELD(manager, s32 *, QUERY_STATE_PAGED_TEXT_STEP)));
    }
}

 /* Handle message-window events for the score screen (text buffer 15): event 8
  * resets the text overlay and shows the idle line, event 10 opens the campaign or
  * skirmish score menu according to the current screen kind, and event 11 releases
  * the cached menu at manager+48.
  * NOTE (same execution): case 10's two case groups (0-3 and 5-7) both build the
  * skirmish score menu; the dispatch on event+24 (cases 8/10/11) and the per-case
  * call order are shared with query_result_event_handler and the other
  * message-window callbacks in this unit. */
 void score_screen_event_handler(void *manager, void *event) {
     s32 GetTextBuffer();
     M2C_UNK AddText(s32, s32);
     M2C_UNK ref_handle_mark_release(void *);
     s32 idle_line_text_effect_create();
     M2C_UNK gfx_switch_display_mode(M2C_UNK);
     u32 get_score_screen_kind();
     s32 skirmish_get_selected_mission();
     s32 build_campaign_score_screen(M2C_UNK);
     s32 ui_effect_create_for_item(M2C_UNK, s32, M2C_UNK, M2C_UNK);
     M2C_UNK build_skirmish_score_menu(M2C_UNK);
     M2C_UNK menu_tree_node_activate(M2C_UNK, M2C_UNK);
     M2C_UNK ui_manager_set_mode(M2C_UNK);
     M2C_UNK msg_ui_refresh();
     s32 text_buf;

     switch (M2C_FIELD(event, s32 *, MSG_WIN_EVT_OFFSET)) {
     case MSG_WIN_EVT_RESET:
         if (M2C_FIELD(manager, u8 *, MSG_WIN_MGR_ACTIVE) != 0) {
             msg_ui_refresh();
         }
         gfx_switch_display_mode(1);
         ui_manager_set_mode(1);
         if (ui_effect_create_for_item(0, skirmish_get_selected_mission(), 1, 0) != 0) {
             return;
         }
         text_buf = GetTextBuffer();
         AddText(text_buf, idle_line_text_effect_create());
         return;
     case MSG_WIN_EVT_SHOW_MENU:
         if (M2C_FIELD(manager, u8 *, MSG_WIN_MGR_ACTIVE) != 0) {
             msg_ui_refresh();
         }
         switch (get_score_screen_kind()) {
         case SCORE_SCREEN_KIND_CAMPAIGN:
             menu_tree_node_activate(build_campaign_score_screen(0), 1);
             return;
         case 5:
         case 6:
         case 7:
             menu_tree_node_activate(build_skirmish_score_menu(0), 1);
             return;
         case 0:
         case 1:
         case 2:
         case 3:
             menu_tree_node_activate(build_skirmish_score_menu(0), 1);
             return;
         }
         return;
     case MSG_WIN_EVT_RELEASE_MENU:
         ref_handle_mark_release((u8 *)manager + MSG_WIN_MGR_CACHED_MENU);
         M2C_FIELD(manager, s32 *, MSG_WIN_MGR_CACHED_MENU) = 0;
         return;
     }
 }

/* Message-window event callback for the query-result screen (registered for text
 * buffer 15 by query_result_menu_init).  Event 8 shows the idle line and restores the
 * main engine's display state; event 10 just shows the idle line; event 11 frees
 * the cached menu, builds a fresh one and pushes it with a flag chosen from the
 * manager's result fields.  NOTE (same execution): the switch on event->type
 * (cases 8/10/11) and the per-case call order are shared with retry_result_event_handler,
 * score_screen_event_handler and result_menu_back_handler; this variant differs by the video-mode reset
 * in case 8 and the menu building in case 11.
 */
void query_result_event_handler(void *manager, void *event) {
    void reset_video_mode();
    s32 GetTextBuffer();
    M2C_UNK AddText(s32, s32);
    M2C_UNK ref_handle_mark_release(void *);
    s32 idle_line_text_effect_create();
    M2C_UNK gfx_switch_display_mode(M2C_UNK);
    void get_hud_context();
    void hud_icon_load_session_run();
    void release_result_window_menu_entries(void *);
    s32 get_or_create_main_menu_screen(M2C_UNK);
    void main_menu_mark_result_declined(s32);
    void main_menu_mark_result_query(s32);
    M2C_UNK menu_tree_node_activate(M2C_UNK, M2C_UNK);
    M2C_UNK ui_manager_set_mode(M2C_UNK);
    void ui_manager_disable_input();
    M2C_UNK msg_ui_refresh();
    extern s32 g_video_mode;
    s32 menu;

    switch (M2C_FIELD(event, s32 *, MSG_WIN_EVT_OFFSET)) {
    case 8:
        if (M2C_FIELD(manager, u8 *, MSG_WIN_MGR_ACTIVE) != 0) {
            msg_ui_refresh();
        }
        if (g_video_mode == 3) {
            reset_video_mode();
        }
        gfx_switch_display_mode(1);
        *(s32 *)REG_DISPCNT_MAIN &= DISPCNT_BG_MODE_CLEAR_MASK;
        ui_manager_set_mode(1);
        AddText(GetTextBuffer(), idle_line_text_effect_create());
        return;
    case 10:
        if (M2C_FIELD(manager, u8 *, MSG_WIN_MGR_ACTIVE) != 0) {
            msg_ui_refresh();
        }
        AddText(GetTextBuffer(), idle_line_text_effect_create());
        return;
    case 11:
        ref_handle_mark_release((u8 *)manager + MSG_WIN_MGR_CACHED_MENU);
        M2C_FIELD(manager, s32 *, MSG_WIN_MGR_CACHED_MENU) = 0;
        release_result_window_menu_entries(manager);
        get_hud_context();
        hud_icon_load_session_run();
        menu = get_or_create_main_menu_screen(0);
        if (M2C_FIELD(manager, u8 *, RESULT_WINDOW_FLAG_B) != 0) {
            main_menu_mark_result_declined(menu);
        } else if (M2C_FIELD(manager, s32 *, RESULT_WINDOW_RESULT_CODE) != 0) {
            main_menu_mark_result_query(menu);
        }
        menu_tree_node_activate(menu, 1);
        *(s32 *)REG_DISPCNT_MAIN = DISPCNT_BG_MODE_QUERY_RESULT | (*(s32 *)REG_DISPCNT_MAIN & DISPCNT_BG_MODE_CLEAR_MASK);
        ui_manager_disable_input();
        return;
    }
}

/* Decline entry (RESULT_MENU_EVT_DECLINE) of the random-event result window:
 * unconditionally set the window's flag-B gate byte (RESULT_WINDOW_FLAG_B), which
 * the close handler in this file reads to skip the retry page advance.
 * NOTE (same execution): random_event_result_query_gate writes this same
 * RESULT_WINDOW_FLAG_B byte to 1 too, but behind query-active / message-idle
 * guards; msg_mark_flag_seen and text_overlay_request_tile_gfx_clear share the
 * single "store 1 to a byte flag" shape on different globals and fields. */
void random_event_result_decline(void *window) {
    M2C_FIELD(window, s8 *, RESULT_WINDOW_FLAG_B) = 1;
}

/* Menu event 7: set the result window's RESULT_WINDOW_FLAG_B gate when a query is
 * active and no trigger-11/12 message sequence is running.
 * NOTE (same execution): random_event_result_decline writes this same flag byte
 * unconditionally; this handler adds the query-active / message-idle guards. */
void random_event_result_query_gate(void *window) {
    s32 msg_mode_11_or_12_active();
    if ((M2C_FIELD(get_query_state(), u8 *, QUERY_STATE_ACTIVE) != 0) && (msg_mode_11_or_12_active() == 0)) {
        M2C_FIELD(window, s8 *, RESULT_WINDOW_FLAG_B) = 1;
    }
}
