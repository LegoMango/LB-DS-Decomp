/* 36 functions from 0x020E3390 to 0x020E4370 (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on

typedef struct {
    u8 a;
    u8 b;
} Pair_020e3390;

extern M2C_UNK gSelectionPanel, g_selection_panel_message, g_selection_cursor_lerp;
void selection_panel_clear(void);
void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
/* "Select all matching": starting from the tile under the anchor (first)
 * selected unit, enumerate every board tile in the current query rectangle and
 * add it to the global selection when the unit there shares the anchor item
 * category, belongs to the active team kind and passes the resource check.
 * The scan stops once SELECTION_MAX_TILES selections are held.
 * NOTE (same execution): no whole-function twin; the clear ->
 * world_view_collect_query_units(build from query rectangle) -> finalize_selection tail is the
 * same execution as the sibling handlers world_view_gather_query_selection and world_view_select_units_in_query_box in
 * this file, but the category/team filter loop is unique here. */
void select_matching_category_units_in_query(s32 minTile, s32 maxTile, s32 arg2, s32 arg3) {
    M2C_UNK entity_ref_list_clear(M2C_UNK *);
    M2C_UNK world_view_collect_query_units(M2C_UNK *, s32, s32);
    s32 get_selected_unit(void *);
    void get_query_state(void);
    s32 get_queried_team_ref(void);
    s32 sim_dir_effect_get(void);
    void vector2u8_init(void *);
    void field_scene_query_box_corners(s32, void *, void *);
    void pos_list_init(void *, s32);
    void func_020882bc(void *, void *, void *);
    s32 pos_list_count(void *);
    void *pos_list_get_ref(void *, s32);
    s32 get_selected_unit_resource(void *);
    s32 team_state_contains_kind(s32, s32);
    s32 sim_dir_effect_ref_is_selectable(void *);
    void pair_vec_push(M2C_UNK *, Pair_020e3390);
    void stack_array_entity_ref_slot_00(void *);
    extern M2C_UNK g_world_view_selection_scratch;
    extern M2C_UNK selected_positions;
    extern M2C_UNK g_selection_tile_state;
    extern M2C_UNK gp_field_state;
    u32 positions[16];
    u32 lower[2];
    u32 upper[2];
    u32 anchorKey;
    s32 teamKind;
    s32 index;
    s32 count;
    s32 anchor;
    s32 posRef;
    s32 unit;
    u8 *selected;
    int anchorCategory;

    entity_ref_list_clear(&g_world_view_selection_scratch);
    world_view_collect_query_units(&selected_positions, minTile, maxTile);
    if (*(s32 *)((u8 *)&g_selection_tile_state + SELECTION_STATE_TILE_COUNT) <= 0) {
        goto skip;
    }
    selected = *(u8 **)((u8 *)&g_selection_tile_state + SELECTION_STATE_TILE_ARRAY);
    *(Pair_020e3390 *)&anchorKey = *(Pair_020e3390 *)selected;
    anchor = get_selected_unit(&anchorKey);
    if (!anchor) {
        goto skip;
    }
    get_query_state();
    get_queried_team_ref();
    teamKind = sim_dir_effect_get();
    entity_ref_list_clear(&selected_positions);
    vector2u8_init(lower);
    vector2u8_init(upper);
    field_scene_query_box_corners(*(s32 *)&gp_field_state, lower, upper);
    pos_list_init(positions, 1);
    func_020882bc(positions, lower, upper);
    index = 0;
    count = pos_list_count(positions);
    while (index < count) {
        posRef = (s32)pos_list_get_ref(positions, index);
        unit = get_selected_unit(posRef);
        if (unit && ((anchorCategory = *(volatile u8 *)(*(s32 *)(*(s32 *)(anchor + 352) + 8) + 92)),
                     *(u8 *)(*(s32 *)(*(s32 *)(unit + 352) + 8) + 92) == anchorCategory)) {
            posRef = (s32)pos_list_get_ref(positions, index);
            if (team_state_contains_kind(teamKind, get_selected_unit_resource(posRef))) {
                posRef = (s32)pos_list_get_ref(positions, index);
                if (sim_dir_effect_ref_is_selectable(get_selected_unit_resource(posRef))) {
                    posRef = (s32)pos_list_get_ref(positions, index);
                    pair_vec_push(&selected_positions, *(Pair_020e3390 *)posRef);
                }
            }
        }
        if (*(s32 *)((u8 *)&g_selection_tile_state + SELECTION_STATE_TILE_COUNT) == SELECTION_MAX_TILES) {
            break;
        }
        index++;
        count = pos_list_count(positions);
    }
cleanup:
    stack_array_entity_ref_slot_00(positions);
skip:
    finalize_selection(1);
}

/* World-view selection command 3: lazily allocate the query/drag cursor effect,
 * redraw the field query highlight when a target query is active and the cursor
 * has been dragged, then gather the units inside the query rectangle into the
 * scratch entity-ref list.
 * NOTE (same execution): the world_view_collect_query_units tail is shared
 * with select_matching_category_units_in_query and world_view_select_units_in_query_box; only this
 * handler draws the field highlight first. The lazy cursor setup prefix also
 * matches unit_query_is_active and world_view_begin_query_selection. */
void world_view_gather_query_selection(s32 queryParams, s32 eventArg) {
    s32 field_draw_query_selection_highlight(s32, s32, s32);
    void *effect_alloc(s32, s32 *, s32);
    void *drag_manager_init(void);
    s32 world_view_collect_query_units(s32 *, s32, s32);
    extern s32 data_02144c2c;
    extern s32 gp_field_state;
    extern void *g_drag_manager;
    extern M2C_UNK g_world_view_selection_scratch;
    void *cursor;

    if (g_drag_manager == NULL) {
        void *newManager = effect_alloc(QUERY_CURSOR_EFFECT_SIZE, &data_02144c2c, QUERY_CURSOR_EFFECT_ID);
        if (newManager != NULL) {
            newManager = drag_manager_init();
        }
        g_drag_manager = newManager;
    }
    cursor = g_drag_manager;
    if ((M2C_FIELD(cursor, u8 *, QUERY_CURSOR_FLAG_ACTIVE) != 0) && (M2C_FIELD(cursor, u8 *, QUERY_CURSOR_FLAG_DRAGGED) != 0)) {
        field_draw_query_selection_highlight(gp_field_state, queryParams, eventArg);
    }
    world_view_collect_query_units(&g_world_view_selection_scratch, queryParams, eventArg);
}

/* World-view command 1: (re)select the units inside the query box. Refresh the
 * field map, clear the scratch entity-ref list, gather the query-box units into
 * selected_positions and finalise the selection as changed.
 * NOTE (same execution): the map-refresh / scratch-clear / fill-selected-
 * positions / finalize_selection(1) tail is the same execution as the sibling
 * handlers world_view_select_unit, world_view_gather_query_selection and
 * select_matching_category_units_in_query; only how the tiles are picked
 * differs. */
void world_view_select_units_in_query_box(s32 queryParams, s32 eventArg) {
    M2C_UNK field_map_refresh(s32);
    M2C_UNK world_view_collect_query_units(M2C_UNK *, s32, s32);
    M2C_UNK finalize_selection(M2C_UNK);
    M2C_UNK entity_ref_list_clear(M2C_UNK *);
    extern s32 gp_field_state;
    extern M2C_UNK g_world_view_selection_scratch;
    extern M2C_UNK selected_positions;
    field_map_refresh(gp_field_state);
    entity_ref_list_clear(&g_world_view_selection_scratch);
    world_view_collect_query_units(&selected_positions, queryParams, eventArg);
    finalize_selection(1);
}

s32 selection_changed_event_slot_01(s32 arg0) {
    M2C_UNK effect_free();
    effect_free();
    return arg0;
}

/* Non-deleting destructor (vtable slot 0) for the selection-changed game event
 * queued by finalize_selection: the event owns no resources that slot 0 must
 * release (the deleting destructor, selection_changed_event_slot_01, frees the
 * effect allocation), so teardown does nothing.
 * NOTE (same execution): every empty `bx lr` non-deleting destructor in this
 * build is byte-identical, e.g. create_game_result_event_slot_00,
 * destroy_game_event_slot_00, destroy_game_result_event_slot_00,
 * button_event_slot_00, event_base_slot_00 and noop_destructor. */
void selection_changed_event_slot_00(void) {
}

/* Constructor callback handed to cxx_construct_array for the
 * WORLD_VIEW_SEL_BUCKET_COUNT entries of g_world_view_selection_buckets:
 * initialise one WORLD_VIEW_SEL_BUCKET_STRIDE-byte bucket as a pair vector with
 * auto-shrink enabled. NOTE (same execution): byte-identical to the other
 * one-argument forwarding thunks user_store_mini_figs_rows_refresh_callback,
 * user_store_maps_refresh_tab_callback and user_store_hints_rows_refresh_tab_callback;
 * only the forwarded function differs. */
void world_view_selection_bucket_init(void *bucket) {
    void pair_vec_init(void *, s8);
    pair_vec_init(bucket, WORLD_VIEW_SEL_BUCKET_CAN_FREE);
}

/* Tear down the four saved world-view selection buckets: run the entity-ref-array
 * destructor on each bucket to free the stored selection pair vectors.
 * NOTE (same execution): destroy_query_result_buffers, destroy_query_pending_lists
 * and skirmish_overlay_items_destroy make the same cxx_destroy_array walk with the
 * same 4/24 count and stride; only the array and destructor differ. */
void world_view_selection_buckets_destroy(void) {
    M2C_UNK cxx_destroy_array(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK *);
    extern M2C_UNK g_world_view_selection_buckets;
    extern M2C_UNK array_entity_ref_slot_00;
    cxx_destroy_array(&g_world_view_selection_buckets, WORLD_VIEW_SEL_BUCKET_COUNT, WORLD_VIEW_SEL_BUCKET_STRIDE, &array_entity_ref_slot_00);
}

/* Cancel the target-selection cursor UI: reset the shared UI-animation selection
 * mode, then finish the cursor lerp, reset the panel cursor and hide its widget,
 * unless the panel is in fixed-layout mode and the call is not forced.
 * NOTE (same execution): the lerp_finish -> selection_panel_reset_cursor -> cursor-widget
 * hide tail is shared with show_message and selection_panel_clear; this one also resets
 * the UI-animation selection mode and honours the fixed-layout guard. */
void selection_panel_cancel(s32 force) {
    M2C_UNK lerp_finish(M2C_UNK *);
    M2C_UNK ui_anim_reset_selection_mode(s32, M2C_UNK);
    void selection_panel_reset_cursor(void);
    extern M2C_UNK g_ui_state;
    extern M2C_UNK gSelectionPanel;
    extern M2C_UNK g_selection_cursor_lerp;
    u8 *cursorWidgetInfo;

    ui_anim_reset_selection_mode(M2C_FIELD(&g_ui_state, s32 *, UI_STATE_ANIM_OBJ), 0);
    if ((M2C_FIELD(&gSelectionPanel, u8 *, SEL_PANEL_FIXED_LAYOUT) != 0) && (force == 0)) {
        return;
    }
    lerp_finish(&g_selection_cursor_lerp);
    selection_panel_reset_cursor();
    if (M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_CURSOR_WIDGET) != NULL) {
        cursorWidgetInfo = M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_CURSOR_WIDGET), u8 **, SEL_WIDGET_INFO);
        *cursorWidgetInfo |= WIDGET_FLAG_HIDDEN;
    }
}

/* Reset the selection panel's cursor: clear the pending-confirm byte, set the
 * large cursor widget's selector to its default index and raise its dirty flag
 * so it gets repainted.
 * NOTE (same execution): func_020e35e8 is the same widget update with the confirm
 * byte set to 1 and the selector at index 31 (the skirmish-result position); the
 * info-block / dirty-flag tail is also shared by the result handler in
 * main_020DAAE4.c. */
void selection_panel_reset_cursor(void) {
    extern M2C_UNK gSelectionPanel;
    void *widgetInfo;

    M2C_FIELD(&gSelectionPanel, u8 *, SEL_PANEL_CONFIRM) = 0;
    widgetInfo = M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_CURSOR_WIDGET);
    M2C_FIELD(M2C_FIELD(widgetInfo, void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_CURSOR_INDEX) = SEL_CURSOR_INDEX_RESET;
    widgetInfo = M2C_FIELD(widgetInfo, void **, SEL_WIDGET_INFO);
    if (widgetInfo != NULL) {
        *(u8 *)widgetInfo |= WIDGET_FLAG_DIRTY;
    }
}

/* Set the selection panel's confirm byte and move its cursor widget to the result
 * cursor type, raising the widget's dirty flag so it redraws. Used after showing a
 * skirmish-result message. NOTE (same execution): selection_panel_reset_cursor is
 * the same widget-info / dirty-flag tail with the confirm byte cleared and the
 * type id set to SEL_CURSOR_TYPE_NORMAL instead. */
void selection_panel_set_result_cursor(void) {
    extern M2C_UNK gSelectionPanel;
    void *cursorWidget;

    M2C_FIELD(&gSelectionPanel, u8 *, SEL_PANEL_CONFIRM) = 1;
    cursorWidget = M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_CURSOR_WIDGET);
    M2C_FIELD(M2C_FIELD(cursorWidget, void **, SEL_WIDGET_INFO), s16 *, WIDGET_TYPE_ID) = SEL_CURSOR_TYPE_RESULT;
    cursorWidget = M2C_FIELD(cursorWidget, void **, SEL_WIDGET_INFO);
    if (cursorWidget != NULL) {
        *(u8 *)cursorWidget |= WIDGET_FLAG_DIRTY;
    }
}

/* Builds the target/item selection panel shown over the world view: tears down
 * any previous widgets, creates a text effect (primary cursor label) and a sprite
 * effect (secondary cursor) with their rects, colours and item counts, then clears
 * the panel's board position / size / lerp state.
 * NOTE (same execution): the (0,0,256,48) sprite-widget rect setup and
 * WIDGET_FLAG_DIRTY raise are repeated verbatim in update_target_cursor; the
 * text/sprite effect construction mirrors user_list_add_text_item and
 * user_list_add_sprite_item (sprite variant). */
void selection_panel_init(void) {
    M2C_UNK lerp_finish(M2C_UNK *);
    void *sprite_effect_init(void);
    void *text_effect_init(void);
    M2C_UNK effect_set_color(void *, M2C_UNK);
    extern M2C_UNK g_selection_effect_manager, g_ui_state, gSelectionPanel, g_selection_cursor_lerp;
    void *textWidget;
    void *spriteWidget;
    void *widgetInfo;
    u8 *flags;

    selection_panel_clear();
    textWidget = effect_alloc(USER_LIST_TEXT_EFFECT_SIZE, &g_selection_effect_manager, 101);
    if (textWidget != NULL)
        textWidget = text_effect_init();
    M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET) = textWidget;
    M2C_FIELD(M2C_FIELD(textWidget, void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_ALIGN) = SEL_TEXT_WIDGET_ALIGN;
    M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET), void **, SEL_WIDGET_INFO), s8 *, 29) = 13;
    M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET), void **, SEL_WIDGET_INFO), s8 *, 30) = 1;
    M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET), void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_LEFT) = 0;
    M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET), void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_TOP) = 0;
    M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET), void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_RIGHT) = 256;
    M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET), void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_BOTTOM) = 48;
    effect_set_color(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET), 2);
    M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET), s8 *, 19) = 3;
    spriteWidget = effect_alloc(USER_LIST_SPRITE_EFFECT_SIZE, &g_selection_effect_manager, 112);
    if (spriteWidget != NULL)
        spriteWidget = sprite_effect_init();
    M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_SPRITE_WIDGET) = spriteWidget;
    M2C_FIELD(M2C_FIELD(spriteWidget, void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_LEFT) = 0;
    M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_SPRITE_WIDGET), void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_TOP) = 0;
    M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_SPRITE_WIDGET), void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_RIGHT) = 256;
    M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_SPRITE_WIDGET), void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_BOTTOM) = 48;
    M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_SPRITE_WIDGET), void **, SEL_WIDGET_INFO), s8 *, 13) = 1;
    widgetInfo = M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_SPRITE_WIDGET);
    M2C_FIELD(M2C_FIELD(widgetInfo, void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_ITEM_COUNT) = 29;
    widgetInfo = M2C_FIELD(widgetInfo, void **, SEL_WIDGET_INFO);
    if (widgetInfo != NULL)
        *(u8 *)widgetInfo |= WIDGET_FLAG_DIRTY;
    M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_SPRITE_WIDGET), s8 *, 29) = 1;
    M2C_FIELD(&gSelectionPanel, s32 *, SEL_PANEL_CALLBACK_ARG) = M2C_FIELD(&g_ui_state, s32 *, 112);
    M2C_FIELD(&gSelectionPanel, s8 *, SEL_PANEL_INITIALIZED) = 1;
    M2C_FIELD(&gSelectionPanel, s16 *, SEL_PANEL_WIDTH) = 0;
    M2C_FIELD(&gSelectionPanel, s16 *, SEL_PANEL_HEIGHT) = 0;
    M2C_FIELD(&gSelectionPanel, s8 *, SEL_PANEL_FIXED_LAYOUT) = 0;
    M2C_FIELD(&gSelectionPanel, s8 *, SEL_PANEL_ACTIVE) = 0;
    lerp_finish(&g_selection_cursor_lerp);
    if (M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_CURSOR_WIDGET) != NULL) {
        flags = M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_CURSOR_WIDGET), u8 **, SEL_WIDGET_INFO);
        *flags |= WIDGET_FLAG_HIDDEN;
    }
}

typedef void (*FuncPtr)(void);
/* Tears down the selection panel's text and sprite effects, clears its state and
 * finishes the cursor lerp, then hides the detached cursor widget. */
void selection_panel_clear(void) {
    M2C_UNK lerp_finish(M2C_UNK *);
    extern M2C_UNK gSelectionPanel;
    extern M2C_UNK g_selection_cursor_lerp;
    void *cursorWidgetInfo;

    if (M2C_FIELD(&gSelectionPanel, u8 *, SEL_PANEL_INITIALIZED) != 0) {
        if (M2C_FIELD(&gSelectionPanel, void ***, SEL_PANEL_TEXT_WIDGET) != NULL) {
            if (M2C_FIELD(&gSelectionPanel, void ***, SEL_PANEL_TEXT_WIDGET) != NULL) {
                void **effect = M2C_FIELD(&gSelectionPanel, void ***, SEL_PANEL_TEXT_WIDGET);
                void (**vtable)(void *) = *effect;
                vtable[1](effect);
            }
            M2C_FIELD(&gSelectionPanel, void ***, SEL_PANEL_TEXT_WIDGET) = NULL;
        }
        if (M2C_FIELD(&gSelectionPanel, void ***, SEL_PANEL_SPRITE_WIDGET) != NULL) {
            if (M2C_FIELD(&gSelectionPanel, void ***, SEL_PANEL_SPRITE_WIDGET) != NULL) {
                void **effect = M2C_FIELD(&gSelectionPanel, void ***, SEL_PANEL_SPRITE_WIDGET);
                void (**vtable)(void *) = *effect;
                vtable[1](effect);
            }
            M2C_FIELD(&gSelectionPanel, void ***, SEL_PANEL_SPRITE_WIDGET) = NULL;
        }
        if (M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_CURSOR_WIDGET) != NULL) {
            M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_CURSOR_WIDGET) = NULL;
        }
    }
    M2C_FIELD(&gSelectionPanel, u8 *, SEL_PANEL_INITIALIZED) = 0U;
    M2C_FIELD(&gSelectionPanel, s8 *, SEL_PANEL_ACTIVE) = 0;
    lerp_finish(&g_selection_cursor_lerp);
    if (M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_CURSOR_WIDGET) != NULL) {
        cursorWidgetInfo = M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_CURSOR_WIDGET), u8 **, SEL_WIDGET_INFO);
        *(u8 *)cursorWidgetInfo |= WIDGET_FLAG_HIDDEN;
    }
}

void selection_panel_acknowledge_confirm(void) {
    s32 GetTextBuffer(void);
    void AddText(s32, s32);
    s32 user_acknowledged_event_create(s32);
    void selection_panel_cancel(s32);
    extern M2C_UNK gSelectionPanel;
    s32 textBuffer;

    /* If the target-selection panel has a confirmation pending, force-cancel it
     * and enqueue a user-acknowledged event on the shared text buffer.
     * NOTE (same execution): the guarded AddText(GetTextBuffer(), <event creator>)
     * tail is shared with field_map_ui_add_map_reload_text, field_map_ui_add_texture_reload_text and
     * the other status-text helpers; the SEL_PANEL_CONFIRM guard and the forced
     * selection_panel_cancel call are unique here. */
    if (M2C_FIELD(&gSelectionPanel, u8 *, SEL_PANEL_CONFIRM) != 0) {
        selection_panel_cancel(1);
        textBuffer = GetTextBuffer();
        AddText(textBuffer, user_acknowledged_event_create(0));
    }
}

/* Advances the target-selection panel one frame: advances the cursor's blink timer,
 * handles a pending confirm, and repositions the primary/secondary cursor widgets
 * around the currently selected unit (grid-aligned or a fixed side layout). */
void update_target_cursor(void) {
    M2C_UNK lerp_update(M2C_UNK *);
    M2C_UNK message_widget_load_text(void *, M2C_UNK *);
    M2C_UNK message_widget_measure_text_extent(void *, M2C_UNK *, s32);
    M2C_UNK text_clear(M2C_UNK *);
    M2C_UNK board_pos_copy(void *, M2C_UNK *);
    extern u8 data_0214f448;
    extern u8 data_02150ac7;
    extern M2C_UNK gSelectionPanel;
    extern M2C_UNK g_selection_cursor_board_pos;
    extern M2C_UNK g_selection_cursor_screen_pos;
    extern M2C_UNK g_selection_panel_message;
    extern M2C_UNK g_selection_cursor_lerp;
    extern M2C_UNK data_0215813c;

    s16 pos[4];
    s16 snappedX;
    s32 gridW;
    s32 gridH;
    s32 flipFlags;
    s16 barY;
    u8 *primaryFlags;
    u8 *cursorFlags;
    void *offsetWidget;
    void *offsetWidget2;
    u32 pending;

    if (M2C_FIELD(&gSelectionPanel, void **, 28) != NULL) {
        primaryFlags = M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, 28), u8 **, 4);
        *primaryFlags |= 2;
    }

    if (M2C_FIELD(&gSelectionPanel, void **, 8) != NULL && M2C_FIELD(&data_0215813c, u8 *, 20) != 0 &&
        (data_0214f448 != 0 || M2C_FIELD(&gSelectionPanel, u8 *, 1) != 0)) {

        lerp_update(&g_selection_cursor_lerp);
        pending = M2C_FIELD(&gSelectionPanel, u8 *, 4);
        if (pending != 0 && data_02150ac7 == 0) {
            if (M2C_FIELD(&gSelectionPanel, u8 *, 2) != 0) {
                offsetWidget2 = M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, 8), void **, 4);
                M2C_FIELD(offsetWidget2, s16 *, 10) = (s16)(M2C_FIELD(offsetWidget2, s16 *, 10) - 16);
            }
            M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, 8), void **, 0), M2C_UNK(**)(void *, u32, s32),
                      12)(M2C_FIELD(&gSelectionPanel, void **, 8), pending, M2C_FIELD(&gSelectionPanel, s32 *, 16));
            if (M2C_FIELD(&gSelectionPanel, u8 *, 2) != 0) {
                offsetWidget = M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, 8), void **, 4);
                M2C_FIELD(offsetWidget, s16 *, 10) = (s16)(M2C_FIELD(offsetWidget, s16 *, 10) + 16);
            }
            message_widget_measure_text_extent(M2C_FIELD(&gSelectionPanel, void **, 8), &g_selection_cursor_screen_pos, M2C_FIELD(&gSelectionPanel, s32 *, 16));
            message_widget_load_text(M2C_FIELD(&gSelectionPanel, void **, 8), &g_selection_panel_message);
            M2C_FIELD(&gSelectionPanel, u8 *, 4) = 0U;
        }

        if (data_02150ac7 == 0) {
            M2C_FIELD(&gSelectionPanel, u8 *, 0) = 1U;
            M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, 24), void **, 4), s16 *, 6) = 0;
            M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, 24), void **, 4), s16 *, 4) = 0;
            M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, 24), void **, 4), s16 *, 10) = 256;
            M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, 24), void **, 4), s16 *, 8) = 48;
            board_pos_copy(pos, &g_selection_cursor_board_pos);
            if (M2C_FIELD(&gSelectionPanel, u8 *, 1) == 0) {
                gridW = (M2C_FIELD(&gSelectionPanel, s16 *, 60) + 15) & 65528;
                gridH = (M2C_FIELD(&gSelectionPanel, s16 *, 62) + 8) & 65528;
                flipFlags = M2C_FIELD(&gSelectionPanel, s32 *, 20);
                if (flipFlags & 1) {
                    pos[2] -= gridW;
                }
                if (flipFlags & 2) {
                    pos[3] -= gridH;
                }
                if ((s32)(gridW + pos[2]) > 252) {
                    pos[2] = (s16)(252 - gridW);
                }
                if ((s32)(gridH + pos[3]) > 185) {
                    pos[3] = (s16)(185 - gridH);
                }
                snappedX = pos[2];
                if ((snappedX & 7) == 0) {
                    pos[2] = snappedX + 4;
                }
                M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, 28), void **, 0), M2C_UNK(**)(void *, void *),
                          16)(M2C_FIELD(&gSelectionPanel, void **, 28), pos);
                M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, 28), u8 **, 4), s16 *, 10) = (s16)(gridW + pos[2]);
                gridW >>= 1;
                M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, 28), u8 **, 4), s16 *, 8) = (s16)(gridH + pos[3]);
                pos[2] = (s16)((gridW + pos[2]) - ((s16)M2C_FIELD(&gSelectionPanel, s16 *, 60) >> 1));
                gridH >>= 1;
                pos[3] = (s16)((gridH + pos[3]) - ((s16)M2C_FIELD(&gSelectionPanel, s16 *, 62) >> 1));
                M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, 24), void **, 0), M2C_UNK(**)(void *, void *),
                          16)(M2C_FIELD(&gSelectionPanel, void **, 24), pos);
            } else {
                barY = 32;
                if ((s32)M2C_FIELD(&gSelectionPanel, s16 *, 62) > 32) {
                    barY += 16;
                }
                pos[2] = 28;
                pos[3] = (s16)(192 - barY);
                M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, 28), void **, 0), M2C_UNK(**)(void *, void *),
                          16)(M2C_FIELD(&gSelectionPanel, void **, 28), pos);
                M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, 28), u8 **, 4), s16 *, 10) = (s16)(pos[2] + 200);
                M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, 28), u8 **, 4), s16 *, 8) = (s16)(barY + pos[3]);
                pos[2] = (s16)(128 - ((s16)M2C_FIELD(&gSelectionPanel, s16 *, 60) >> 1));
                if (M2C_FIELD(&gSelectionPanel, u8 *, 2) != 0) {
                    pos[2] = (s16)(pos[2] - 8);
                }
                pos[3] = (s16)(((barY >> 1) + pos[3]) - ((s16)M2C_FIELD(&gSelectionPanel, s16 *, 62) >> 1));
                M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, 24), void **, 0), M2C_UNK(**)(void *, void *),
                          16)(M2C_FIELD(&gSelectionPanel, void **, 24), pos);
            }
        }

        if (M2C_FIELD(&gSelectionPanel, u8 *, 0) != 0) {
            if (M2C_FIELD(&gSelectionPanel, void **, 28) != NULL) {
                cursorFlags = M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, 28), u8 **, 4);
                *cursorFlags &= ~2;
            }
            M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, 24), void **, 0), M2C_UNK(**)(void *, M2C_UNK, s32),
                      12)(M2C_FIELD(&gSelectionPanel, void **, 24), 1, M2C_FIELD(&gSelectionPanel, s32 *, 16));
            M2C_FIELD(&gSelectionPanel, u8 *, 4) = 0U;
        }
    } else {
        M2C_FIELD(&gSelectionPanel, u8 *, 1) = 0U;
        text_clear(&g_selection_panel_message);
    }
}

/* Bind a world-view UI element as the selection panel's primary cursor widget:
 * store it in the panel's cursor-widget slot, raise WIDGET_FLAG_HIDDEN on its
 * widget info so it stays off until update_target_cursor reveals it, and clear
 * the info's sub-state byte.
 * NOTE (same execution): the "store widget in a slot, then raise flag 2 on its
 * widget info" prefix is the same execution as overlay_set_panel, world_view_blink_attach_element and
 * msg_set_icon_index, and matches cases 609-613 of user_world_view_screen_slot_08. */
void selection_panel_attach_cursor_widget(void *widget) {
    extern M2C_UNK gSelectionPanel;
    u8 *widgetFlags;

    M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_CURSOR_WIDGET) = widget;
    widgetFlags = M2C_FIELD(widget, u8 **, SEL_WIDGET_INFO);
    *widgetFlags |= WIDGET_FLAG_HIDDEN;
    M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_CURSOR_WIDGET), void **, SEL_WIDGET_INFO), s8 *, SEL_WIDGET_SUBSTATE) = 0;
}

/* Show a target message on the selection panel: skip when the layout is fixed or
 * the text is already displayed, otherwise reset the panel, place the cursor at
 * the given board position, update both cursor widgets and start the cursor lerp.
 * NOTE (same execution): selection_panel_show_target_text_object is the same panel setup with a raw text
 * object; show_message and selection_panel_cancel share the reset/lerp tail. */
void selection_panel_show_target_message(M2C_UNK messageId, void *boardPos, s32 flipFlags, M2C_UNK boardX, s16 boardY, s32 duration) {
    M2C_UNK text_init(M2C_UNK *);
    s32 message_text_load_id(M2C_UNK *, M2C_UNK);
    s32 text_equals(void *, void *);
    M2C_UNK text_free(M2C_UNK *);
    void selection_panel_reset_cursor(void);
    M2C_UNK make_board_pos(M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK set_widget_text_id(void *, M2C_UNK);
    M2C_UNK lerp_start(M2C_UNK *, s32 *, s32 *, s32, s32);
    u32 posPair[2];
    s32 lerpFrom;
    s32 lerpTo;
    u8 messageText[12];
    void *widget;

    if (M2C_FIELD(&gSelectionPanel, u8 *, SEL_PANEL_FIXED_LAYOUT) != 0)
        return;
    text_init((M2C_UNK *)messageText);
    message_text_load_id((M2C_UNK *)messageText, messageId);
    if (text_equals(&g_selection_panel_message, messageText) != 0) {
        text_free((M2C_UNK *)messageText);
        return;
    }
    selection_panel_reset_cursor();
    M2C_FIELD(&gSelectionPanel, s32 *, SEL_PANEL_FLIP_FLAGS) = flipFlags;
    make_board_pos(posPair, boardX, boardY);
    M2C_FIELD(&gSelectionPanel, s16 *, SEL_PANEL_POS_X) = *(s16 *)((u8 *)posPair + 4);
    M2C_FIELD(&gSelectionPanel, s16 *, SEL_PANEL_POS_Y) = *(s16 *)((u8 *)posPair + 6);
    M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET), void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_LEFT) = 0;
    M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET), void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_TOP) = 0;
    M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET), void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_RIGHT) = 232;
    M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET), void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_BOTTOM) = 48;
    set_widget_text_id(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET), messageId);
    M2C_FIELD(&gSelectionPanel, s16 *, SEL_PANEL_BOARD_X) = *(s16 *)((u8 *)boardPos + 4);
    M2C_FIELD(&gSelectionPanel, s16 *, SEL_PANEL_BOARD_Y) = *(s16 *)((u8 *)boardPos + 6);
    widget = M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_SPRITE_WIDGET);
    ((void (*)(void *, void *))(*(void ***)widget)[4])(widget, boardPos);
    widget = M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_CURSOR_WIDGET);
    ((void (*)(void *, void *))(*(void ***)widget)[4])(widget, boardPos);
    M2C_FIELD(&gSelectionPanel, s32 *, SEL_PANEL_LERP_DURATION) = duration;
    lerpFrom = 4096;
    lerpTo = 0;
    lerp_start(&g_selection_cursor_lerp, &lerpFrom, &lerpTo, duration, 1);
    M2C_FIELD(&gSelectionPanel, u8 *, SEL_PANEL_PENDING) = 1;
    M2C_FIELD(&gSelectionPanel, u8 *, SEL_PANEL_ACTIVE) = 0;
    text_free((M2C_UNK *)messageText);
}

/* Show a target message on the selection panel from an already-built text object:
 * skip when the layout is fixed or the text is already displayed, otherwise reset
 * the panel, place the cursor at the given board position, update both cursor
 * widgets and start the cursor lerp.
 * NOTE (same execution): selection_panel_show_target_message is this same panel
 * setup with a message id (it loads and frees the text itself); show_message and
 * show_message_from_text_object share the reset / cursor-widget / lerp tail. */
void selection_panel_show_target_text_object(M2C_UNK textObject, void *boardPos, s32 flipFlags, M2C_UNK boardX, s16 boardY, s32 duration) {
    M2C_UNK lerp_start(M2C_UNK *, s32 *, s32 *, s32, s32);
    void selection_panel_reset_cursor(void);
    M2C_UNK set_widget_text_object(void *, M2C_UNK);
    s32 text_equals(void *, void *);
    M2C_UNK make_board_pos(M2C_UNK *, M2C_UNK, M2C_UNK);
    u32 posPair[2];
    s32 lerpFrom;
    s32 lerpTo;
    void *widget;

    if (M2C_FIELD(&gSelectionPanel, u8 *, SEL_PANEL_FIXED_LAYOUT) != 0)
        return;
    if (text_equals(&g_selection_panel_message, (void *)textObject) != 0)
        return;
    selection_panel_reset_cursor();
    M2C_FIELD(&gSelectionPanel, s32 *, SEL_PANEL_FLIP_FLAGS) = flipFlags;
    make_board_pos(posPair, boardX, boardY);
    M2C_FIELD(&gSelectionPanel, s16 *, SEL_PANEL_POS_X) = *(s16 *)((u8 *)posPair + 4);
    M2C_FIELD(&gSelectionPanel, s16 *, SEL_PANEL_POS_Y) = *(s16 *)((u8 *)posPair + 6);
    M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET), void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_LEFT) = 0;
    M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET), void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_TOP) = 0;
    M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET), void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_RIGHT) = 232;
    M2C_FIELD(M2C_FIELD(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET), void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_BOTTOM) = 48;
    set_widget_text_object(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET), textObject);
    M2C_FIELD(&gSelectionPanel, s16 *, SEL_PANEL_BOARD_X) = *(s16 *)((u8 *)boardPos + 4);
    M2C_FIELD(&gSelectionPanel, s16 *, SEL_PANEL_BOARD_Y) = *(s16 *)((u8 *)boardPos + 6);
    widget = M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_SPRITE_WIDGET);
    ((void (*)(void *, void *))(*(void ***)widget)[4])(widget, boardPos);
    widget = M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_CURSOR_WIDGET);
    ((void (*)(void *, void *))(*(void ***)widget)[4])(widget, boardPos);
    M2C_FIELD(&gSelectionPanel, s32 *, SEL_PANEL_LERP_DURATION) = duration;
    lerpFrom = 4096;
    lerpTo = 0;
    lerp_start(&g_selection_cursor_lerp, &lerpFrom, &lerpTo, duration, 1);
    M2C_FIELD(&gSelectionPanel, u8 *, SEL_PANEL_PENDING) = 1;
    M2C_FIELD(&gSelectionPanel, u8 *, SEL_PANEL_ACTIVE) = 0;
}

/* Show a message with the given text id at a board position: reset the selection
 * panel, lay out its text widget, place both cursor widgets at the board position
 * and start the cursor lerp for the given duration.
 * NOTE (same execution): show_message_from_text_object is a byte-for-byte twin that takes a ready
 * text object (set_widget_text_object) instead of an id; selection_panel_show_target_message
 * and selection_panel_show_target_text_object share the reset / cursor-widget / lerp tail. */
void show_message(M2C_UNK messageId, void *boardPos, s32 duration) {
    M2C_UNK lerp_start(M2C_UNK *, s32 *, s32 *, s32, s32);
    void selection_panel_reset_cursor(void);
    M2C_UNK set_widget_text_id(void *, M2C_UNK);
    extern M2C_UNK gSelectionPanel;
    extern M2C_UNK g_selection_cursor_lerp;
    s32 lerpFrom;
    s32 lerpTo;
    void *widget;

    selection_panel_reset_cursor();
    widget = M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET);
    M2C_FIELD(M2C_FIELD(widget, void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_LEFT) = 0;
    widget = M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET);
    M2C_FIELD(M2C_FIELD(widget, void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_TOP) = 0;
    widget = M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET);
    M2C_FIELD(M2C_FIELD(widget, void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_RIGHT) = 198;
    widget = M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET);
    M2C_FIELD(M2C_FIELD(widget, void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_BOTTOM) = 48;
    set_widget_text_id(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET), messageId);

    M2C_FIELD(&gSelectionPanel, s16 *, SEL_PANEL_BOARD_X) = *(s16 *)((s8 *)boardPos + 4);
    M2C_FIELD(&gSelectionPanel, s16 *, SEL_PANEL_BOARD_Y) = *(s16 *)((s8 *)boardPos + 6);

    widget = M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_SPRITE_WIDGET);
    ((void (*)(void *, void *))(*(void ***)widget)[4])(widget, boardPos);

    widget = M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_CURSOR_WIDGET);
    ((void (*)(void *, void *))(*(void ***)widget)[4])(widget, boardPos);

    M2C_FIELD(&gSelectionPanel, s32 *, SEL_PANEL_LERP_DURATION) = duration;
    lerpFrom = 4096;
    lerpTo = 0;
    lerp_start(&g_selection_cursor_lerp, &lerpFrom, &lerpTo, duration, 1);
    M2C_FIELD(&gSelectionPanel, u8 *, SEL_PANEL_PENDING) = 1;
    M2C_FIELD(&gSelectionPanel, u8 *, SEL_PANEL_FIXED_LAYOUT) = 1;
    M2C_FIELD(&gSelectionPanel, u8 *, SEL_PANEL_ACTIVE) = 0;
}

/* Show a prebuilt text object at a board position: reset the selection panel, lay
 * out its text widget, place both cursor widgets at the board position and start
 * the cursor lerp for the given duration.
 * NOTE (same execution): this is a byte-for-byte twin of show_message that takes a
 * ready text object (set_widget_text_object) instead of a message id; selection_panel_show_target_message
 * and selection_panel_show_target_text_object share the reset / cursor-widget / lerp tail. */
void show_message_from_text_object(M2C_UNK textObject, void *boardPos, s32 duration) {
    M2C_UNK lerp_start(M2C_UNK *, s32 *, s32 *, s32, s32);
    void selection_panel_reset_cursor(void);
    M2C_UNK set_widget_text_object(void *, M2C_UNK);
    extern M2C_UNK gSelectionPanel;
    extern M2C_UNK g_selection_cursor_lerp;
    s32 lerpFrom;
    s32 lerpTo;
    void *widget;

    selection_panel_reset_cursor();
    widget = M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET);
    M2C_FIELD(M2C_FIELD(widget, void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_LEFT) = 0;
    widget = M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET);
    M2C_FIELD(M2C_FIELD(widget, void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_TOP) = 0;
    widget = M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET);
    M2C_FIELD(M2C_FIELD(widget, void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_RIGHT) = 198;
    widget = M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET);
    M2C_FIELD(M2C_FIELD(widget, void **, SEL_WIDGET_INFO), s16 *, SEL_WIDGET_BOTTOM) = 48;
    set_widget_text_object(M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET), textObject);

    M2C_FIELD(&gSelectionPanel, s16 *, SEL_PANEL_BOARD_X) = *(s16 *)((s8 *)boardPos + 4);
    M2C_FIELD(&gSelectionPanel, s16 *, SEL_PANEL_BOARD_Y) = *(s16 *)((s8 *)boardPos + 6);

    widget = M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_SPRITE_WIDGET);
    ((void (*)(void *, void *))(*(void ***)widget)[4])(widget, boardPos);

    widget = M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_CURSOR_WIDGET);
    ((void (*)(void *, void *))(*(void ***)widget)[4])(widget, boardPos);

    M2C_FIELD(&gSelectionPanel, s32 *, SEL_PANEL_LERP_DURATION) = duration;
    lerpFrom = 4096;
    lerpTo = 0;
    lerp_start(&g_selection_cursor_lerp, &lerpFrom, &lerpTo, duration, 1);
    M2C_FIELD(&gSelectionPanel, u8 *, SEL_PANEL_PENDING) = 1;
    M2C_FIELD(&gSelectionPanel, u8 *, SEL_PANEL_FIXED_LAYOUT) = 1;
    M2C_FIELD(&gSelectionPanel, u8 *, SEL_PANEL_ACTIVE) = 0;
}

void selection_panel_set_overlay_id(s32 overlayId) {
    void message_widget_set_overlay_id(void *, s32);
    extern M2C_UNK gSelectionPanel;
    void *textWidget;

    /* Menu selection callback: if the panel's primary text widget exists, store
     * the chosen selection value as that widget's text overlay id.
     * NOTE (same execution): no whole-function twin; menu_row_callback is its
     * only caller. */
    textWidget = M2C_FIELD(&gSelectionPanel, void **, SEL_PANEL_TEXT_WIDGET);
    if (textWidget != NULL) {
        message_widget_set_overlay_id(textWidget, overlayId);
    }
}

void game_flags_alloc_and_clear(void) {
    void game_flags_clear(void);
    M2C_UNK bit_array_alloc_storage(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_flag_bits;
    extern M2C_UNK g_secondary_flag_bits;

    /* Allocate storage for both global scripting flag bitsets and zero every bit,
     * readying a clean flag state for a new game session (from game_system_init).
     * NOTE (same execution): game_flags_clear is the clear-only tail of this same
     * two-array skeleton; no whole-function twin exists. */
    bit_array_alloc_storage(&g_flag_bits, GAME_FLAG_BIT_COUNT);
    bit_array_alloc_storage(&g_secondary_flag_bits, GAME_FLAG_BIT_COUNT);
    game_flags_clear();
}

void is_flag_set(M2C_UNK flagIndex) {
    M2C_UNK flag_array_get_bit(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_flag_bits;

    /* Tail-call the bit lookup on the primary scripting flag array (the result is
       returned to the caller through the tail call). NOTE (same execution):
       byte-identical to is_secondary_flag_set, which reads g_secondary_flag_bits
       instead; only the bitset address differs. */
    flag_array_get_bit(&g_flag_bits, flagIndex);
}

void is_secondary_flag_set(M2C_UNK flagIndex) {
    M2C_UNK flag_array_get_bit(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_secondary_flag_bits;

    /* Tail-call the bit lookup on the secondary scripting flag array (the result is
       returned to the caller through the tail call).
       NOTE (same execution): byte-identical to is_flag_set, which reads the primary
       g_flag_bits array instead; only the bitset address differs. */
    flag_array_get_bit(&g_secondary_flag_bits, flagIndex);
}

void set_flag_and_refresh_selection(M2C_UNK flagIndex) {
    M2C_UNK world_view_refresh_selected_units(void);
    M2C_UNK flag_array_set_bit(M2C_UNK *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_ui_state;
    extern M2C_UNK g_flag_bits;

    /* Set one bit in the primary scripting flag array and, while the UI has an
       active object, refresh the world-view selected-unit display so the change
       takes effect immediately. NOTE (same execution): the sibling helpers that
       clear this array or read/write the secondary flag array run this same body
       with a different target or bit value. */
    flag_array_set_bit(&g_flag_bits, flagIndex, 1);
    if (M2C_FIELD(&g_ui_state, s32 *, UI_STATE_ACTIVE_OBJ) != 0) {
        world_view_refresh_selected_units();
    }
}

void clear_game_flag(M2C_UNK flagIndex) {
    M2C_UNK world_view_refresh_selected_units(void);
    M2C_UNK flag_array_set_bit(M2C_UNK *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_ui_state;
    extern M2C_UNK g_flag_bits;

    /* Clears one bit in the global game-flag bitset and, while a world-view screen
     * is active, refreshes its selected-unit strip. NOTE (same execution):
     * func_020e3d5c, set_secondary_flag and clear_secondary_flag use the same
     * set-bit-and-refresh wrapper; only the bitset and the bit value differ. */
    flag_array_set_bit(&g_flag_bits, flagIndex, 0);
    if (M2C_FIELD(&g_ui_state, s32 *, UI_STATE_ACTIVE_OBJ) != 0) {
        world_view_refresh_selected_units();
    }
}

void set_secondary_flag(M2C_UNK flagIndex) {
    M2C_UNK world_view_refresh_selected_units(void);
    M2C_UNK flag_array_set_bit(M2C_UNK *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_ui_state;
    extern M2C_UNK g_secondary_flag_bits;

    /* Sets one bit in the secondary scripting flag array and, while the UI has an
     * active object, refreshes the world-view selected-unit strip.
     * NOTE (same execution): set_flag_and_refresh_selection, clear_game_flag and
     * clear_secondary_flag run this same set/clear-bit-and-refresh wrapper with a
     * different target bitset and bit value. */
    flag_array_set_bit(&g_secondary_flag_bits, flagIndex, 1);
    if (M2C_FIELD(&g_ui_state, s32 *, UI_STATE_ACTIVE_OBJ) != 0) {
        world_view_refresh_selected_units();
    }
}

void clear_secondary_flag(M2C_UNK flagIndex) {
    M2C_UNK world_view_refresh_selected_units(void);
    M2C_UNK flag_array_set_bit(M2C_UNK *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_ui_state;
    extern M2C_UNK g_secondary_flag_bits;

    /* Clears one bit in the secondary scripting flag array and, while the UI has
     * an active object, refreshes the world-view selected-unit strip.
     * NOTE (same execution): set_flag_and_refresh_selection, clear_game_flag and
     * set_secondary_flag run this same set/clear-bit-and-refresh wrapper with a
     * different target bitset and bit value. */
    flag_array_set_bit(&g_secondary_flag_bits, flagIndex, 0);
    if (M2C_FIELD(&g_ui_state, s32 *, UI_STATE_ACTIVE_OBJ) != 0) {
        world_view_refresh_selected_units();
    }
}

/* Fill both global scripting flag bitsets (g_flag_bits and
 * g_secondary_flag_bits, the 37-bit game-script flag arrays) through
 * bit_array_fill with a zero fill argument, which packs 255 into their
 * storage. Called when a new game session starts and on menu transfer.
 * NOTE (same execution): the clear-only tail of game_flags_alloc_and_clear;
 * no whole-function byte-identical twin exists. */
void game_flags_clear(void) {
    void bit_array_fill(void *, s32);
    extern M2C_UNK g_flag_bits;
    extern M2C_UNK g_secondary_flag_bits;
    bit_array_fill(&g_flag_bits, 0);
    bit_array_fill(&g_secondary_flag_bits, 0);
}

/* Look up an animation handle for a widget: record animVariant of the widget's
 * animation record in the manager's table, or 0 for a null table or out-of-range
 * widget id. NOTE (same execution): get_widget_gfx_id shares the table check, id
 * bound and record stride, but reads the gfx id at +32 and returns 65535 instead
 * of 0 when the id is out of range. */
s32 get_widget_anim(s32 widgetId, s32 animVariant) {
    extern M2C_UNK g_widget_manager;
    u8 *record = M2C_FIELD(&g_widget_manager, u8 **, WIDGET_ANIM_TABLE_PTR);
    if (record != NULL && widgetId < WIDGET_ANIM_TABLE_COUNT) {
        record += WIDGET_ANIM_RECORD_SIZE * widgetId;
        return *(s32 *)(record + (animVariant << 2) + WIDGET_ANIM_HANDLE_BASE);
    }
    return 0;
}

s32 get_widget_gfx_id(s32 widgetId) {
    extern M2C_UNK g_widget_manager;
    /* Returns the graphics id from the widget-data record for widgetId, or
     * WIDGET_GFX_ID_NONE when the manager has no loaded table or the index is
     * out of range. NOTE (same execution): get_widget_anim walks the same table
     * with the same bounds check but reads an animation pointer and returns 0,
     * so it is not a byte-for-byte twin. */
    if ((M2C_FIELD(&g_widget_manager, s32 *, WIDGET_MANAGER_WIDGET_DATA) != 0) && (widgetId < WIDGET_DATA_RECORD_COUNT)) {
        return M2C_FIELD((M2C_FIELD(&g_widget_manager, s32 *, WIDGET_MANAGER_WIDGET_DATA) + (WIDGET_DATA_RECORD_STRIDE * widgetId)), s32 *, WIDGET_DATA_GFX_ID);
    }
    return WIDGET_GFX_ID_NONE;
}

s32 get_active_widget(void) {
    s32 menu_tree_get_selected_child();
    extern M2C_UNK g_widget_manager;
    /* Return the selected child of the manager's active widget, or 0 when no widget
     * is active. The active-widget pointer tested here stays in r0 and is passed to
     * menu_tree_get_selected_child as its implicit argument. NOTE (same execution):
     * no byte-identical twin; widget_find_input_consumer reads WIDGET_MGR_ACTIVE too
     * but goes on to walk the widget list. */
    if (M2C_FIELD(&g_widget_manager, s32 *, WIDGET_MGR_ACTIVE) != 0) {
        return menu_tree_get_selected_child();
    }
    return 0;
}

/* Return the first widget in the manager's list that has input state and is on
 * toggle phase 0, or NULL when no such widget exists.
 * NOTE (same execution): the +80/+4 widget-list walk is the same as the one in
 * widget_find_input_consumer; only this function's flag test differs. */
void *get_focused_widget(void) {
    extern M2C_UNK g_widget_manager;
    register void *curr;
    register s32 flag;
    register WidgetInputFlags *flags;

    curr = M2C_FIELD(&g_widget_manager, void **, WIDGET_MGR_LIST_HEAD);
    if (curr != NULL) {
        do {
            flag = 0;
            flags = M2C_FIELD(curr, WidgetInputFlags **, WIDGET_INPUT_FLAGS_OFFSET);
            if (flags != NULL && flags->hasInput) {
                flag = 1;
            }
            if (flag != 0) {
                if (flags->togglePhase == 0) {
                    return curr;
                }
            }
            curr = M2C_FIELD(curr, void **, WIDGET_NODE_NEXT);
        } while (curr != NULL);
    }
    return NULL;
}

/* Search the active widget first, then every node in g_widget_manager's widget
 * list, for one whose input callback accepts (key, subKey); return 1 and hand
 * back the accepting object/widget/value, or 0 when no widget accepts it.
 * NOTE (same execution): the widget-list walk at +80/+4 is the same as
 * get_focused_widget, and this flag filter (inputEnabled && hasInput &&
 * togglePhase ^ data_02151344[0]) is also inlined in func_020e489c. */
s32 widget_find_input_consumer(u8 key, u8 subKey, u16 *outValue, void **outWidget, s32 *outObject) {
    s32 widget_accepts_input(void *, u8, u8, u16 *, void **, s32 *);
    extern M2C_UNK g_widget_manager;
    extern u8 data_02151344;
    void **savedOutWidget;
    void *node;
    s32 accepts, activeToggleOk, toggleMatches, hasInput, inputEnabled;
    WidgetInputFlags *flags0, *flagsVol, *flags;

    savedOutWidget = outWidget;
    outWidget = (void **)M2C_FIELD(&g_widget_manager, void **, WIDGET_MGR_ACTIVE);
    if (outWidget != 0) {
        flags0 = M2C_FIELD(outWidget, WidgetInputFlags **, WIDGET_INPUT_FLAGS_OFFSET);
        accepts = 0;
        if (flags0 == 0)
            goto active_done;
        flagsVol = *(WidgetInputFlags *volatile *)((s8 *)outWidget + WIDGET_INPUT_FLAGS_OFFSET);
        if (!flagsVol->inputEnabled)
            goto active_done;
        if (!flagsVol->hasInput)
            goto active_done;
        activeToggleOk = accepts;
        if (flags0 == 0)
            goto active_toggle_done;
        if (flags0->togglePhase ^ data_02151344)
            activeToggleOk = 1;
    active_toggle_done:
        if (!activeToggleOk)
            goto active_done;
        accepts = 1;
    active_done:
        if (accepts) {
            if (widget_accepts_input((void *)outWidget, key, subKey, outValue, savedOutWidget, outObject)) {
                return 1;
            }
        }
    }
    for (node = M2C_FIELD(&g_widget_manager, void **, WIDGET_MGR_LIST_HEAD); node != 0; node = M2C_FIELD(node, void **, WIDGET_NODE_NEXT)) {
        if (node != M2C_FIELD(&g_widget_manager, void **, WIDGET_MGR_ACTIVE)) {
            flags = M2C_FIELD(node, WidgetInputFlags **, WIDGET_INPUT_FLAGS_OFFSET);
            toggleMatches = 0;
            hasInput = 0;
            inputEnabled = 0;
            if (flags == 0)
                goto test_has_input;
            if (!flags->inputEnabled)
                goto test_has_input;
            inputEnabled = 1;
        test_has_input:
            if (!inputEnabled)
                goto test_toggle;
            if (!flags->hasInput)
                goto test_toggle;
            hasInput = 1;
        test_toggle:
            if (!hasInput)
                goto test_accept;
            if (flags == 0)
                goto test_accept;
            if (!(flags->togglePhase ^ data_02151344))
                goto test_accept;
            toggleMatches = 1;
        test_accept:
            if (toggleMatches) {
                if (widget_accepts_input(node, key, subKey, outValue, savedOutWidget, outObject)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

void func_020e3f94(void) {
    /* Pointer relocation/fixup for g_widget_manager structure; same execution as target. */
    extern M2C_UNK g_widget_manager;
    u32 *base;
    u32 *node;
    u32 *row_ptr;
    u32 val;
    u32 i;
    u32 j;
    u32 off;
    u32 addr;
    u32 addr2;
    u32 tmp;
    register u32 row;
    register u32 first;
    u8 *p;

    base = *((u32 *volatile *)(((u8 *)(&g_widget_manager)) + 28));
    if (base == NULL) {
        return;
    }
    val = base[1];
    if (val != 0) {
        base[1] = ((u32)base) + val;
    }
    i = 0;
    if (i < (*((u32 *)(*((u32 *volatile *)(((u8 *)(&g_widget_manager)) + 28)))))) {
        row = 0;
        do {
            j = 0;
            first = 6;
            off = 0;
            do {
                base = *((u32 *volatile *)(((u8 *)(&g_widget_manager)) + 28));
                addr = row + (u32)base;
                p = (u8 *)addr + off;
                val = *(u32 *)(p + 8);
                if (val != 0) {
                    if (first == 6) {
                        first = j;
                    }
                    *(u32 *)(p + 8) = (u32)(*((u32 *volatile *)(((u8 *)(&g_widget_manager)) + 28))) + val;
                    base = *((u32 *volatile *)(((u8 *)(&g_widget_manager)) + 28));
                    addr2 = row + (u32)base;
                    node = *(u32 **)((u8 *)addr2 + off + 8);
                    if (node[0] != 0) {
                        tmp = (u32)base + node[0];
                        node[0] = tmp;
                    }
                    base = *((u32 *volatile *)(((u8 *)(&g_widget_manager)) + 28));
                    addr2 = row + (u32)base;
                    node = *(u32 **)((u8 *)addr2 + off + 8);
                    if (node[1] != 0) {
                        tmp = (u32)base + node[1];
                        node[1] = tmp;
                    }
                    base = *((u32 *volatile *)(((u8 *)(&g_widget_manager)) + 28));
                    addr2 = row + (u32)base;
                    node = *(u32 **)((u8 *)addr2 + off + 8);
                    if ((*(u32 **)((u8 *)addr2 + off + 8))[2] != 0) {
                        tmp = (u32)base + node[2];
                        node[2] = tmp;
                    }
                }
                j++;
                off += 4;
            } while (j < 6);
            if (first != 6) {
                row_ptr = (u32 *)((u8 *)(*((u32 *volatile *)(((u8 *)(&g_widget_manager)) + 28))) + row);
                if (row_ptr[3] == 0) {
                    if (row_ptr[6] != 0) {
                        row_ptr[3] = row_ptr[6];
                    } else {
                        row_ptr[3] = *(u32 *)((u8 *)row_ptr + (first << 2) + 8);
                    }
                }
                row_ptr = (u32 *)((u8 *)(*((u32 *volatile *)(((u8 *)(&g_widget_manager)) + 28))) + row);
                if (row_ptr[6] == 0) {
                    if (row_ptr[3] != 0) {
                        row_ptr[6] = row_ptr[3];
                    } else {
                        row_ptr[3] = *(u32 *)((u8 *)row_ptr + (first << 2) + 8);
                    }
                }
                row_ptr = (u32 *)((u8 *)(*((u32 *volatile *)(((u8 *)(&g_widget_manager)) + 28))) + row);
                if (row_ptr[4] == 0) {
                    if (row_ptr[2] != 0) {
                        row_ptr[4] = row_ptr[2];
                    } else {
                        row_ptr[4] = *(u32 *)((u8 *)row_ptr + (first << 2) + 8);
                    }
                }
                row_ptr = (u32 *)((u8 *)(*((u32 *volatile *)(((u8 *)(&g_widget_manager)) + 28))) + row);
                if (row_ptr[5] == 0) {
                    if (row_ptr[6] != 0) {
                        row_ptr[5] = row_ptr[6];
                    } else if (row_ptr[4] != 0) {
                        row_ptr[5] = row_ptr[4];
                    } else {
                        row_ptr[5] = *(u32 *)((u8 *)row_ptr + (first << 2) + 8);
                    }
                }
                row_ptr = (u32 *)((u8 *)(*((u32 *volatile*)(((u8 *)(&g_widget_manager)) + 28))) + row);
                if (row_ptr[7] == 0) {
                    if (row_ptr[6] != 0) {
                        row_ptr[7] = row_ptr[6];
                    } else {
                        row_ptr[7] = *(u32 *)((u8 *)row_ptr + (first << 2) + 8);
                    }
                }
            }
            i++;
            row += 28;
        } while (i < (*((u32 *)(*((u32 *volatile *)(((u8 *)(&g_widget_manager)) + 28))))));
    }
}

/* One-time global game-system initialization called from the boot sequence.
 * Guarded by the initialized flag at the state word +20; on first call it
 * allocates and clears the game-state root, resets the flag bits, graphics
 * list, field-visibility grid and message data, then registers the input and
 * game-event handlers and builds the UI's data table before marking itself
 * done. No other function shares this execution (it is the sole guarded
 * initializer); the registered handler palette_cycle_apply_task is itself a tail-call
 * alias with the same execution as palette_cycle_apply_pending. */
void game_system_init(void) {
    s32 GetTextBuffer();
    M2C_UNK create_menu_entry(s32, s32, void *, s32, void *, s32);
    M2C_UNK func_02028a70();
    s32 game_state_root_init();
    M2C_UNK field_visibility_grid_alloc_storage();
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK effect_task_create(void *, void *, s32, void *, s32, s32);
    M2C_UNK func_020aa130();
    void game_flags_alloc_and_clear(void);
    M2C_UNK func_020e9504();
    M2C_UNK gfx_list_clear(M2C_UNK *);
    M2C_UNK s_list_drain(M2C_UNK *);
    extern M2C_UNK data_0214f450, data_0214f454, g_widget_manager, data_021581f0, g_ui_gfx_list, g_effect_task_mgr;
    extern s32 g_game_state_root;
    extern M2C_UNK handle_game_event, func_020e489c, message_system_task, ui_manager_frame_task, palette_cycle_apply_task;
    s32 root;

    if (M2C_FIELD(&g_widget_manager, s32 *, 20) != 0)
        return;
    M2C_FIELD(&g_widget_manager, s32 *, 28) = 0;
    M2C_FIELD(&g_widget_manager, s32 *, 12) = 0;
    M2C_FIELD(&g_widget_manager, s32 *, 16) = 0;
    M2C_FIELD(&g_widget_manager, s32 *, 20) = 0;
    s_list_drain(&data_021581f0);
    M2C_FIELD(&g_widget_manager, s8 *, 6) = 0;
    M2C_FIELD(&g_widget_manager, s32 *, 8) = 0;
    if (g_game_state_root == 0) {
        root = (s32)effect_alloc(2540, &data_0214f450, 343);
        if (root)
            root = game_state_root_init();
        g_game_state_root = root;
    }
    game_flags_alloc_and_clear();
    gfx_list_clear(&g_ui_gfx_list);
    field_visibility_grid_alloc_storage();
    func_020e9504();
    effect_task_create(&g_effect_task_mgr, &data_0214f454, 17, &ui_manager_frame_task, 0, 0);
    effect_task_create(&g_effect_task_mgr, &data_0214f454, 36, &palette_cycle_apply_task, 0, 0);
    effect_task_create(&g_effect_task_mgr, &data_0214f454, 28, &message_system_task, 0, 0);
    create_menu_entry(GetTextBuffer(), 0, &func_020e489c, 0, &data_0214f454, 280);
    create_menu_entry(GetTextBuffer(), 1, &func_020e489c, 0, &data_0214f454, 288);
    create_menu_entry(GetTextBuffer(), 31, &handle_game_event, 0, &data_0214f454, 296);
    create_menu_entry(GetTextBuffer(), 13, &handle_game_event, 0, &data_0214f454, 303);
    create_menu_entry(GetTextBuffer(), 14, &handle_game_event, 0, &data_0214f454, 310);
    create_menu_entry(GetTextBuffer(), 19, &handle_game_event, 0, &data_0214f454, 317);
    create_menu_entry(GetTextBuffer(), 21, &handle_game_event, 0, &data_0214f454, 324);
    create_menu_entry(GetTextBuffer(), 15, &handle_game_event, 0, &data_0214f454, 331);
    func_02028a70();
    func_020aa130();
    M2C_FIELD(&g_widget_manager, s8 *, 5) = 1;
    M2C_FIELD(&g_widget_manager, s32 *, 20) = 1;
}

/* Build a text overlay (MS Mincho font) and place a pair of icon effects in the
 * overlay slots. Variant 1 uses icons 359/360 and also raises the overlay's
 * post-setup dirty flags; variant 0 uses icons 376/377 without those flags.
 * callback_data is forwarded to the overlay's text callback.
 * No other function shares this exact execution. */
void text_overlay_set_icons(s32 variant, M2C_UNK callback_data) {
    M2C_UNK text_overlay_request_file_load(M2C_UNK *, M2C_UNK);
    s32 text_overlay_item_create(s32, M2C_UNK);
    M2C_UNK text_overlay_refresh_for_scene_mode();
    M2C_UNK text_overlay_request_tile_gfx_clear();
    M2C_UNK text_overlay_set_icon_tail(s32);
    M2C_UNK text_overlay_set_icon_slot_28(s32);
    M2C_UNK text_overlay_set_icon_first(s32);
    M2C_UNK text_init_from_utf8(M2C_UNK *, M2C_UNK *, M2C_UNK *, s32);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK data_0214f454;
    extern M2C_UNK data_0214f458;
    extern s32 data_02153790;
    u32 text_obj[3];
    u32 alt_text_obj[3];
    M2C_UNK *font_name;
    s32 icon_a;
    s32 icon_b;

    if (data_02153790 == 0) {
        return;
    }
    font_name = &data_0214f458;
    if (variant != 0) {
        icon_a = effect_alloc(60, &data_0214f454, 359);
        if (icon_a != 0) {
            icon_a = text_overlay_item_create(icon_a, 0);
        }
        icon_b = effect_alloc(60, &data_0214f454, 360);
        if (icon_b != 0) {
            icon_b = text_overlay_item_create(icon_b, 1);
        }
        text_init_from_utf8(text_obj, font_name, &data_0214f454, 362);
        text_overlay_request_file_load(text_obj, callback_data);
        text_free(text_obj);
        text_overlay_set_icon_tail(icon_a);
        text_overlay_set_icon_first(icon_b);
        text_overlay_set_icon_slot_28(0);
        text_overlay_request_tile_gfx_clear();
        text_overlay_refresh_for_scene_mode();
        return;
    }
    icon_a = effect_alloc(60, &data_0214f454, 376);
    if (icon_a != 0) {
        icon_a = text_overlay_item_create(icon_a, 1);
    }
    icon_b = effect_alloc(60, &data_0214f454, 377);
    if (icon_b != 0) {
        icon_b = text_overlay_item_create(icon_b, 2);
    }
    text_init_from_utf8(alt_text_obj, font_name, &data_0214f454, 379);
    text_overlay_request_file_load(alt_text_obj, callback_data);
    text_free(alt_text_obj);
    text_overlay_set_icon_tail(0);
    text_overlay_set_icon_first(icon_a);
    text_overlay_set_icon_slot_28(icon_b);
}

#pragma thumb off
void selection_panel_clear(void);
