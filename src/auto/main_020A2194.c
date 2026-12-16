/* 40 functions from 0x020A2194 to 0x020A3194 (main), found by ds-decomp. */
#include "common.h"
extern M2C_UNK data_0214ba30;
extern M2C_UNK g_ui_window_state;
extern M2C_UNK g_item_ref_list;
#pragma cplusplus on
class CleanupNode {
public:
    virtual void first();
    virtual void destroy();
};
#pragma cplusplus off

/* The single index byte held by an item-ref entry (TEAM_REF_LIST_INDEX_BYTE). */
typedef struct ItemRefIndexValue {
    u8 value;
} ItemRefIndex, Value020a2c68;
typedef struct {
    u16 value;
} PositionValue;

#pragma thumb on
/* Dispatches a random-event result-window menu event by the kind at MENU_EVT_KIND_OFFSET
 * (+12) of the event object. `window` is the 240-byte result effect that owns the menus;
 * `event` is the menu event carrying the kind. NOTE (same execution): this is the same
 * kind-switched menu-event dispatch shape as field_scene_menu_dispatch and
 * field_map_ui_menu_dispatch, with a different case set and no byte-identical twin. */
void random_event_result_menu_handler(void *window, void *event) {
    void catalog_event_window_handler(void *, void *);
    void random_event_result_retry(void *, void *);
    void random_event_result_query_confirm(void *, void *);
    void random_event_result_paged_text_b(void *, void *);
    void random_event_result_open_query_menu(void *, void *);
    void random_event_result_paged_text_a(void *, void *);
    void random_event_result_close_message(void *, void *);
    void random_event_result_paged_text_c(void *);
    void random_event_result_decline(void *);
    void random_event_result_query_gate(void *);
    void random_event_result_release_query_listener(void *);
    switch (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET)) {
    case RESULT_MENU_EVT_CATALOG:
        catalog_event_window_handler(window, event);
        break;
    case RESULT_MENU_EVT_RETRY:
        random_event_result_retry(window, event);
        break;
    case RESULT_MENU_EVT_QUERY_CONFIRM:
        random_event_result_query_confirm(window, event);
        break;
    case RESULT_MENU_EVT_PAGED_TEXT_B:
        random_event_result_paged_text_b(window, event);
        break;
    case RESULT_MENU_EVT_QUERY_MENU:
        random_event_result_open_query_menu(window, event);
        break;
    case RESULT_MENU_EVT_PAGED_TEXT_A:
        random_event_result_paged_text_a(window, event);
        break;
    case RESULT_MENU_EVT_CLOSE:
        random_event_result_close_message(window, event);
        break;
    case RESULT_MENU_EVT_PAGED_TEXT_C:
        random_event_result_paged_text_c(window);
        break;
    case RESULT_MENU_EVT_DECLINE:
        random_event_result_decline(window);
        break;
    case RESULT_MENU_EVT_QUERY_GATE:
        random_event_result_query_gate(window);
        break;
    case RESULT_MENU_EVT_LISTENER_RELEASE:
        random_event_result_release_query_listener(window);
        break;
    }
}

/* Resolve the query state's current query id (QUERY_STATE_ID, +100) through the
 * process-wide item-ref list into the matching team's ref byte, which callers such
 * as query_state_is_active compare with the active query parameter pair.
 * NOTE (same execution): get_queried_team_ref directly below is the same
 * one-field-load + tail-call wrapper with this id and a different (unfiltered)
 * finder; ui_anim_reset_selection_mode, ui_get_active_context and
 * item_value_script_copy_item_board_pos use the identical wrapper shape. */
u8 *get_query_team_ref(void *queryState) {
    M2C_UNK get_item_team_ref_color(s32);
    return (u8 *)get_item_team_ref_color(M2C_FIELD(queryState, s32 *, QUERY_STATE_ID));
}

void get_queried_team_ref(void *queryState) {
    M2C_UNK get_item_team_ref_color_unfiltered(s32 queryId);
    /* Resolves the active query's team ref: reads the query id at QUERY_STATE_ID of
     * queryState and forwards it through the unfiltered item-ref lookup, leaving the
     * owning team's ref byte in r0 for callers. NOTE (same execution): get_query_team_ref
     * is the filtered twin of this field-load-plus-tail-call wrapper, and get_item_team_ref_color_unfiltered
     * forwards with the same shape to its finder. */
    get_item_team_ref_color_unfiltered(M2C_FIELD(queryState, s32 *, QUERY_STATE_ID));
}

/*
 * query_state_is_active - returns 1 when the query parameter resolved from the
 * query state's id (QUERY_STATE_ID) matches the active query pair and the
 * QUERY_STATE_ACTIVE flag is set.  Callers use it to force fog-of-war tiles
 * visible while a query/debug selection is active.
 * NOTE (same execution): no byte-for-byte twin is known; the same
 * get_query_state / query_state_is_active override prefix appears in
 * effect_tiles_visible and field_get_fow_tile_mask.
 */
s32 query_state_is_active(void *queryState) {
    u8 *get_query_team_ref(void *);
    u8 *get_query_param_pair();
    s32 active;
    u8 *queriedParam;

    queriedParam = get_query_team_ref(queryState);
    active = 0;
    if (*queriedParam != *get_query_param_pair()) {
    } else if (M2C_FIELD(queryState, u8 *, QUERY_STATE_ACTIVE) != 0) {
        active = 1;
    }
    return active;
}

/* Set up the retry-result message window: create the main (kind 15) entry with
 * the retry-result event handler and the back (kind 31) entry with the shared
 * back handler, cache both menu handles on the manager, then start the two
 * 8-frame brightness fades to black.
 * NOTE (same execution): shares the two-entry/two-fade setup with
 * query_result_menu_init and score_screen_menu_init; only the main callback,
 * the source-line tags and the score screen's extra HUD request differ. */
void retry_result_menu_init(void *manager) {
    M2C_UNK brightness_fade_to_black_init(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_ui_effect_alloc_desc;
    extern M2C_UNK g_main_brightness_fade;
    extern M2C_UNK g_sub_brightness_fade;
    extern M2C_UNK retry_result_event_handler;
    extern M2C_UNK result_menu_back_handler;
    M2C_FIELD(manager, s32 *, MSG_WIN_MGR_CACHED_MENU) = create_menu_entry(GetTextBuffer(), RESULT_MENU_KIND_MAIN, &retry_result_event_handler, manager, &g_ui_effect_alloc_desc, RETRY_RESULT_MENU_LINE_MAIN);
    M2C_FIELD(manager, s32 *, MSG_WIN_MGR_BACK_MENU) = create_menu_entry(GetTextBuffer(), RESULT_MENU_KIND_BACK, &result_menu_back_handler, manager, &g_ui_effect_alloc_desc, RETRY_RESULT_MENU_LINE_BACK);
    brightness_fade_to_black_init(&g_main_brightness_fade, 8);
    brightness_fade_to_black_init(&g_sub_brightness_fade, 8);
}

/* Sets up the query-result message window: creates the main (kind 15) entry with the
 * query-result event handler and the back (kind 31) entry with the shared back handler,
 * caches both handles on the manager and starts the two 8-frame brightness fades.
 * NOTE (same execution): byte-identical in shape to retry_result_menu_init (same 26-insn
 * create_menu_entry x2 + brightness_fade_to_black_init x2 sequence; only the main callback and
 * the source-line tags differ). score_screen_menu_init runs the same sequence plus a HUD request. */
void query_result_menu_init(void *manager) {
    M2C_UNK brightness_fade_to_black_init(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_ui_effect_alloc_desc;
    extern M2C_UNK data_021510d0;
    extern M2C_UNK data_021510e8;
    extern M2C_UNK result_menu_back_handler;
    extern M2C_UNK query_result_event_handler;
    M2C_FIELD(manager, s32 *, MSG_WIN_MGR_CACHED_MENU) = create_menu_entry(GetTextBuffer(), RESULT_MENU_KIND_MAIN, &query_result_event_handler, manager, &g_ui_effect_alloc_desc, QUERY_RESULT_MENU_LINE_MAIN);
    M2C_FIELD(manager, s32 *, MSG_WIN_MGR_BACK_MENU) = create_menu_entry(GetTextBuffer(), RESULT_MENU_KIND_BACK, &result_menu_back_handler, manager, &g_ui_effect_alloc_desc, QUERY_RESULT_MENU_LINE_BACK);
    brightness_fade_to_black_init(&data_021510d0, 8);
    brightness_fade_to_black_init(&data_021510e8, 8);
}

void score_screen_menu_init(void *manager) {
    s32 GetTextBuffer();
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, M2C_UNK, M2C_UNK *, s32);
    M2C_UNK brightness_fade_to_black_init(M2C_UNK *, M2C_UNK);
    s32 get_hud_context();
    M2C_UNK hud_request_graphic(s32, M2C_UNK);
    extern M2C_UNK g_ui_effect_alloc_desc;
    extern M2C_UNK data_021510d0;
    extern M2C_UNK data_021510e8;
    extern M2C_UNK result_menu_back_handler;
    extern M2C_UNK score_screen_event_handler;

    /* Sets up the score-screen message window: creates the main (kind 15) entry with
     * the score-screen handler and the back (kind 31) entry with the shared back
     * handler, starts the two brightness fades and requests the HUD graphic.
     * NOTE (same execution): shares the create_menu_entry x2 + fade x2 shape with
     * retry_result_menu_init and query_result_menu_init; only the callbacks, source-line tags and the
     * extra HUD graphic request differ. */
    M2C_FIELD(manager, s32 *, MSG_WIN_MGR_CACHED_MENU) = create_menu_entry(GetTextBuffer(), RESULT_MENU_KIND_MAIN, &score_screen_event_handler, (M2C_UNK)manager, &g_ui_effect_alloc_desc, SCORE_SCREEN_MENU_LINE_MAIN);
    M2C_FIELD(manager, s32 *, MSG_WIN_MGR_BACK_MENU) = create_menu_entry(GetTextBuffer(), RESULT_MENU_KIND_BACK, &result_menu_back_handler, (M2C_UNK)manager, &g_ui_effect_alloc_desc, SCORE_SCREEN_MENU_LINE_BACK);
    brightness_fade_to_black_init(&data_021510d0, 8);
    brightness_fade_to_black_init(&data_021510e8, 8);
    hud_request_graphic(get_hud_context(), 0);
}

/* Set up the query submenu of the random-event result window: clear the paged-text
 * page counter and gate byte, cache the query and paged-text-A menu entries on the
 * window, then append the first page of text for the (now zeroed) counter.
 * NOTE (same execution): the cached-entry setup mirrors the query-confirm submenu
 * initializer and the score-screen menu init helpers in this unit. */
void random_event_result_query_submenu_init(void *window) {
    s32 GetTextBuffer();
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, M2C_UNK, M2C_UNK *, s32);
    M2C_UNK AddText(s32, s32);
    s32 pause_game_event_create(s32);
    extern M2C_UNK g_ui_effect_alloc_desc;
    s32 textBuf;

    M2C_FIELD(window, s8 *, RESULT_QUERY_SUBMENU_GATE) = 0;
    M2C_FIELD(window, s32 *, RESULT_QUERY_SUBMENU_PAGE_COUNTER) = 0;
    M2C_FIELD(window, s32 *, RESULT_QUERY_SUBMENU_QUERY_MENU) = create_menu_entry(GetTextBuffer(), RESULT_MENU_EVT_QUERY_MENU, (M2C_UNK *)&random_event_result_menu_handler, (M2C_UNK)window, &g_ui_effect_alloc_desc, 1591);
    M2C_FIELD(window, s32 *, RESULT_QUERY_SUBMENU_PAGED_TEXT) = create_menu_entry(GetTextBuffer(), RESULT_MENU_EVT_PAGED_TEXT_A, (M2C_UNK *)&random_event_result_menu_handler, (M2C_UNK)window, &g_ui_effect_alloc_desc, 1600);
    textBuf = GetTextBuffer();
    AddText(textBuf, pause_game_event_create(M2C_FIELD(window, s32 *, RESULT_QUERY_SUBMENU_PAGE_COUNTER)));
}

void random_event_result_open_query_menu(void *window, void *event) {
    M2C_UNK flag_step_11_effect_create(s32);
    s32 GetTextBuffer();
    M2C_UNK AddText(s32, s32);
    s32 pause_game_result_event_create(M2C_UNK);
    s32 register_event_listener(M2C_UNK, M2C_UNK *, M2C_UNK, M2C_UNK *, s32);
    void *get_query_state();
    M2C_UNK query_enqueue_pending_effect();
    extern M2C_UNK g_ui_effect_alloc_desc;
    s32 textBuf;

    /* Open the query-result submenu of a random-event result window: clear the submenu gate,
     * and when the event carries no command and the menu layer is inactive, spawn the query
     * effect for the current query id, enqueue it, and register a listener whose handle is
     * cached on the window.  Otherwise just append the plain text line.
     * NOTE (same execution): the cached-listener registration follows the same setup as the
     * other result-screen listener helpers, and the GetTextBuffer / AddText(..., pause_game_result_event_create(1))
     * tail is identical to random_event_result_release_query_listener; no byte-identical twin. */
    M2C_FIELD(window, s8 *, RESULT_QUERY_SUBMENU_GATE) = 0;
    if (M2C_FIELD(event, s32 *, MSG_WIN_EVT_OFFSET) == 0) {
        if (M2C_FIELD(window, u8 *, MSG_WIN_MGR_ACTIVE) == 0) {
            flag_step_11_effect_create(M2C_FIELD(get_query_state(), s32 *, QUERY_STATE_ID));
            query_enqueue_pending_effect();
            M2C_FIELD(window, s32 *, RESULT_QUERY_MENU_LISTENER) = register_event_listener(RESULT_MENU_EVT_LISTENER_RELEASE, (M2C_UNK *)&random_event_result_menu_handler, (M2C_UNK)window, &g_ui_effect_alloc_desc, 1637);
            return;
        }
        textBuf = GetTextBuffer();
        AddText(textBuf, pause_game_result_event_create(1));
    }
}

/* Releases the query-result listener cached on the result window, clears its slot,
 * then appends the pause-game-result text line to the text buffer.
 * NOTE (same execution): the release-and-clear prefix is the one in
 * release_cached_query_listener; the GetTextBuffer /
 * AddText(..., pause_game_result_event_create(1)) tail is identical to the
 * plain-close branch of random_event_result_open_query_menu and the other
 * pause-result text appenders. */
void random_event_result_release_query_listener(void *window) {
    s32 GetTextBuffer();
    M2C_UNK AddText(s32, s32);
    s32 pause_game_result_event_create(M2C_UNK);
    M2C_UNK ref_handle_mark_release_value(s32);
    s32 textBuf;

    ref_handle_mark_release_value(M2C_FIELD(window, s32 *, RESULT_QUERY_MENU_LISTENER));
    M2C_FIELD(window, s32 *, RESULT_QUERY_MENU_LISTENER) = 0;
    textBuf = GetTextBuffer();
    AddText(textBuf, pause_game_result_event_create(1));
}

/* Advances the query submenu's paged text on a selection: sets the gate byte, then
 * on a non-zero event subcode increments the page counter.  On the last page it marks
 * both cached menu handles for release and clears them; otherwise it appends that
 * page's text.  A zero subcode instead restores the query-result menu.
 * NOTE (same execution): random_event_result_paged_text_b runs the identical
 * instruction sequence with the query-confirm submenu's counter, page limit, text
 * factory and menu handles, and random_event_result_paged_text_c is a close variant;
 * there is no byte-identical whole-function twin. */
void random_event_result_paged_text_a(void *window, void *event) {
    s32 make_query_paged_text_page(s32);
    M2C_UNK ref_handle_mark_release(void *);
    void query_result_menu_init(void *);
    s32 textBuf;

    M2C_FIELD(window, s8 *, RESULT_QUERY_SUBMENU_GATE) = 1;
    if (M2C_FIELD(event, u8 *, MSG_WIN_EVT_OFFSET) != 0) {
        M2C_FIELD(window, s32 *, RESULT_QUERY_SUBMENU_PAGE_COUNTER) = (s32)(M2C_FIELD(window, s32 *, RESULT_QUERY_SUBMENU_PAGE_COUNTER) + 1);
        if (M2C_FIELD(window, s32 *, RESULT_QUERY_SUBMENU_PAGE_COUNTER) == RESULT_QUERY_SUBMENU_PAGE_COUNT) {
            ref_handle_mark_release(window + RESULT_QUERY_SUBMENU_QUERY_MENU);
            M2C_FIELD(window, s32 *, RESULT_QUERY_SUBMENU_QUERY_MENU) = 0;
            ref_handle_mark_release(window + RESULT_QUERY_SUBMENU_PAGED_TEXT);
            M2C_FIELD(window, s32 *, RESULT_QUERY_SUBMENU_PAGED_TEXT) = 0;
            return;
        }
        textBuf = GetTextBuffer();
        AddText(textBuf, make_query_paged_text_page(M2C_FIELD(window, s32 *, RESULT_QUERY_SUBMENU_PAGE_COUNTER)));
        return;
    }
    query_result_menu_init(window);
}

/* Copy an action item's tagged ByteBoardPos (held at ACTION_ITEM_BOARD_POS, +8
 * of the item) into dstPos via copy_byte_board_pos.
 * NOTE (same execution): item_script_copy_action_item_board_pos is a byte-identical
 * twin: the same one-line forwarding call with the same +8 offset and callee. */
void copy_action_item_board_pos(M2C_UNK dstPos, s32 item) {
    M2C_UNK copy_byte_board_pos(M2C_UNK, s32);
    copy_byte_board_pos(dstPos, item + ACTION_ITEM_BOARD_POS);
}

/* Initializes a deferred item-value script record: caches the action item and its
 * owning event data, copies the item's event count and tick interval (scaled to
 * milliseconds), stamps the fixed event kind, then schedules the per-tick callback
 * on the global script event queue. NOTE (same execution): the callback chain it
 * schedules is the deferred form of the item-event branch of user_map_event_apply, and the
 * value resolvers share the query-override gate used by the other action-value
 * resolvers. */
void *func_020a2504(void *record, s32 eventData, void **item) {
    s32 callback_entry_create(void *, void *, s32);
    void schedule_script_event_with_board_pos(s32, u8, s64, s32, void *, s32);
    void item_value_script_tick_callback(void);
    extern s32 g_script_event_queue;
    u8 boardPos[8];
    s64 intervalMs;
    s32 queue;

    *(void **)record = *item;
    *(s32 *)((u8 *)record + ITEM_VALUE_SCRIPT_EVENT_DATA) = eventData;
    *(s16 *)((u8 *)record + ITEM_VALUE_SCRIPT_STEP) = 0;
    *(u16 *)((u8 *)record + 10) = *(u16 *)((u8 *)*(void **)record + 18);
    *(u16 *)((u8 *)record + ITEM_VALUE_SCRIPT_EVENT_COUNT) = *(u16 *)((u8 *)*(void **)record + 20);
    *(u8 *)((u8 *)record + ITEM_VALUE_SCRIPT_KIND) = 99;
    intervalMs = (s64)((s32) * (u16 *)((u8 *)record + 10) * 1000);
    copy_action_item_board_pos((M2C_UNK)boardPos, *(s32 *)record);
    queue = g_script_event_queue;
    schedule_script_event_with_board_pos(queue, *(u8 *)((u8 *)record + ITEM_VALUE_SCRIPT_KIND), intervalMs, callback_entry_create(item_value_script_tick_callback, record, 0), boardPos,
                  (s32) * (u16 *)((u8 *)record + ITEM_VALUE_SCRIPT_EVENT_COUNT));
    return record;
}

/* Release hook run for each item removed from a user-map event's extra gfx list,
 * just before the item is freed with effect_free. The original has no body: the
 * hook is an empty Thumb stub.
 * NOTE (same execution): an empty `bx lr` stub, the same execution as
 * user_request_item_slot_00 and user_job_base_can_apply in main_0208BF90.c. */
void user_map_event_extra_gfx_item_release(void) {
}

/* Return 1 when a deferred item-value script's item board position equals `queryPos`
 * (a ByteBoardPos whose x/y live at BOARD_POS_TILE_X/+Y). `script` points at the
 * record whose first word is the item; copy_action_item_board_pos copies that item's board
 * position into `scriptPos`. NOTE (same execution): the ByteBoardPos x/y comparison
 * is the one in scripting_macros_timer_mark_finished_by_event_and_pos, and
 * copy_action_item_board_pos performs the same copy as item_value_script_copy_item_board_pos. */
s32 item_script_board_pos_matches_pos(s32 *script, void *queryPos) {
    u8 scriptPos[8];

    copy_action_item_board_pos((M2C_UNK)scriptPos, *script);
    if (scriptPos[BOARD_POS_TILE_X] == *(u8 *)((u8 *)queryPos + BOARD_POS_TILE_X) &&
        scriptPos[BOARD_POS_TILE_Y] == *(u8 *)((u8 *)queryPos + BOARD_POS_TILE_Y)) {
        return 1;
    }
    return 0;
}

/* Copies the action item's ByteBoardPos into `boardPos`. `script` points at a deferred
 * item-value script record whose first word holds the item pointer; the helper reads that
 * item's board position at +8. NOTE (same execution): the callee copy_action_item_board_pos
 * is a byte-identical twin of item_script_copy_action_item_board_pos (both copy the item's
 * ByteBoardPos at +8). */
void item_value_script_copy_item_board_pos(M2C_UNK boardPos, s32 *script) {
    void copy_action_item_board_pos(M2C_UNK, s32);
    copy_action_item_board_pos(boardPos, *script);
}

#pragma thumb on
/* Callback entry for the deferred item-value script registered by
 * func_020a2504: tail-forwards the record handle in r0 to
 * item_value_script_step().
 * NOTE (same execution): a plain tail-call forwarder, so running this has the
 * same execution as calling item_value_script_step() directly. */
void item_value_script_tick_callback(void) {
    void item_value_script_step();
    item_value_script_step();
}

/* Finishes the deferred item-value script's scheduled timer: copy the action
 * item's board position into `itemPos`, then mark every timer on the global script
 * event queue finished whose event kind (ITEM_VALUE_SCRIPT_KIND) and board tile
 * match. NOTE (same execution): the board-position copy is copy_action_item_board_pos,
 * a byte-identical twin of item_script_copy_action_item_board_pos (both take the
 * ByteBoardPos at item+8), and the finish walk is
 * scripting_macros_timer_mark_finished_by_event_and_pos. */
void item_value_script_mark_finished(void *script) {
    void scripting_macros_timer_mark_finished_by_event_and_pos(s32, u8, void *);
    extern s32 g_script_event_queue;
    u8 itemPos[8];

    copy_action_item_board_pos((M2C_UNK)itemPos, *(s32 *)script);
    scripting_macros_timer_mark_finished_by_event_and_pos(g_script_event_queue, *(u8 *)((u8 *)script + ITEM_VALUE_SCRIPT_KIND), itemPos);
}

#pragma opt_common_subs off
/* Resolves one deferred item action value per script tick: increments the step
 * counter, appends the value to the event data's byte-board lists (list A only when
 * the second position vector holds at least two entries), and on the final tick
 * also appends the item's board position.
 * NOTE (same execution): the resolve/duplicate/append chain mirrors the item-event
 * branch of user_map_event_apply; the resolvers share the query-override gate. */
void item_value_script_step(void *script) {
    void item_value_script_append_board_pos(M2C_UNK arg0, M2C_UNK arg1);
    void func_020a5d50(void *, s32);
    void array_u16_push_back(void *, PositionValue);
    u32 boardPos[2];
    PositionValue value[2];

    func_020a5d50(value, *(s32 *)script);
    value[1] = value[0];
    *(u16 *)((u8 *)script + ITEM_VALUE_SCRIPT_STEP) += 1;
    *(u8 *)(*(u8 **)((u8 *)script + ITEM_VALUE_SCRIPT_EVENT_DATA) + BYTE_BOARD_CLEAR_FLAG) = 1;
    array_u16_push_back(*(u8 **)((u8 *)script + ITEM_VALUE_SCRIPT_EVENT_DATA) + BYTE_BOARD_LIST_B, value[1]);
    if (*(s32 *)(*(u8 **)((u8 *)script + ITEM_VALUE_SCRIPT_EVENT_DATA) + USER_MAP_POS_COUNT_B) >= 2) {
        array_u16_push_back(*(u8 **)((u8 *)script + ITEM_VALUE_SCRIPT_EVENT_DATA) + BYTE_BOARD_LIST_A, value[1]);
    }
    if (*(u16 *)((u8 *)script + ITEM_VALUE_SCRIPT_STEP) >= *(u16 *)((u8 *)script + ITEM_VALUE_SCRIPT_EVENT_COUNT)) {
        item_value_script_copy_item_board_pos((M2C_UNK)boardPos, (s32 *)script);
        item_value_script_append_board_pos((M2C_UNK)(*(u8 **)((u8 *)script + ITEM_VALUE_SCRIPT_EVENT_DATA)), (M2C_UNK)boardPos);
    }
}
#pragma opt_common_subs reset
/*
 * Copy an 8-byte board position into a temporary, then append it to the first
 * position vector (USER_MAP_POS_ARRAY_A at +124) of a UserMapEventData. Called
 * on the final tick of an item-value script to record the item's tile.
 * SAME EXECUTION: array_vector2u8_push_board_pos runs the same
 * copy_byte_board_pos + array_vector2u8_push pair with implicit arguments.
 */
void item_value_script_append_board_pos(M2C_UNK eventData, M2C_UNK boardPos) {
    M2C_UNK copy_byte_board_pos(M2C_UNK, s32);
    M2C_UNK array_vector2u8_push(s32, M2C_UNK *);
    ByteBoardPos pos;

    copy_byte_board_pos((M2C_UNK)&pos, boardPos);
    array_vector2u8_push(eventData + USER_MAP_POS_ARRAY_A, (M2C_UNK *)&pos);
}

/* Returns 1 when the action item's tile (copied into itemBoardPos) equals the
   tagged tile of any element in the current floor's slot list, else 0.
   NOTE (same execution): no byte-identical twin. The slot-list/element walk is
   shared with count_slot_elements_on_tile_type, count_skirmish_units_by_category
   and world_build_slot_effects; only the per-element tile test differs. */
s32 item_script_board_pos_matches_floor_slot(s32 *item) {
    void *get_slot_element_list(s32);
    void item_script_copy_action_item_board_pos(M2C_UNK, s32);
    void *slot_element_get_board_pos(s32);
    extern s32 g_current_floor;
    u8 itemBoardPos[8];
    register s32 element;
    s32 *itemRef;
    s32 posMatches;
    s32 index;
    void *slotList;
    s32 matched;
    void *elementPos;
    s32 offset;

    itemRef = item;
    matched = 0;
    slotList = get_slot_element_list(g_current_floor);
    index = 0;
    if (M2C_FIELD(slotList, s32 *, SLOT_ELEMENT_COUNT) > 0) {
        offset = 0;
        do {
            element = *(s32 *)(M2C_FIELD(slotList, s32 *, SLOT_ELEMENT_ARRAY) + offset);
            item_script_copy_action_item_board_pos((M2C_UNK)itemBoardPos, *itemRef);
            elementPos = slot_element_get_board_pos(element);
            if (itemBoardPos[BOARD_POS_TILE_X] == M2C_FIELD(elementPos, u8 *, BOARD_POS_TILE_X) && itemBoardPos[BOARD_POS_TILE_Y] == M2C_FIELD(elementPos, u8 *, BOARD_POS_TILE_Y)) {
                posMatches = 1;
            } else {
                posMatches = 0;
            }
            if (posMatches) {
                matched = 1;
            }
            offset += 4;
            index++;
        } while (index < M2C_FIELD(slotList, s32 *, SLOT_ELEMENT_COUNT));
    }
    return matched;
}

/* Copies the tagged board position embedded at item+8 into boardPos.
 * NOTE (same execution): byte-identical to copy_action_item_board_pos in this file;
 * both are thin wrappers that add the +8 board-position offset before delegating
 * to copy_byte_board_pos. */
void item_script_copy_action_item_board_pos(M2C_UNK boardPos, s32 item) {
    M2C_UNK copy_byte_board_pos(M2C_UNK, s32);
    copy_byte_board_pos(boardPos, item + 8);
}

/* Binary search over the tileset catalog's sorted base masks (one u32 per row):
 * returns the greatest row whose base mask is <= terrainCode, which is the row
 * world_set_tile_graphic_from_terrain uses to pick a graphic. Returns -1 below
 * the first row, rowCount-1 at or above the last, and the exact row on a hit;
 * otherwise the search narrows to the bracketing pair and returns the lower row.
 * NOTE (same execution): no byte-identical twin; world_refresh_all_tile_graphics
 * shares only the caller's per-tile graphic-write body, not this search. */
s32 tileset_catalog_find_row(u32 *baseMasks, s32 rowCount, u32 terrainCode) {
    s32 lowRow = 0;
    s32 highRow = rowCount - 1;

    if (terrainCode < baseMasks[0]) {
        return -1;
    }
    if (terrainCode >= baseMasks[highRow]) {
        return highRow;
    }
    while (highRow - lowRow > 1) {
        s32 midRow = (lowRow + highRow) / 2;
        if (terrainCode > baseMasks[midRow]) {
            lowRow = midRow;
        } else if (terrainCode < baseMasks[midRow]) {
            highRow = midRow;
        } else {
            return midRow;
        }
    }
    return lowRow;
}

/* Fills a freshly allocated 904-byte UI window effect: clears the scalar header,
 * builds the two text blocks, board-position and gfx/team-ref containers, and
 * registers the event listener.  No other matched initializer shares this
 * execution (find_similar found no look-alikes). */
void *ui_window_init(void *window) {
    s32 GetTextBuffer();
    s32 create_menu_entry(s32 buffer, s32 kind, M2C_UNK *callback, M2C_UNK owner, M2C_UNK *allocator, s32 param);
    void array_item_ref_init(void *vector, s32 autoShrink);
    void byte_vector_clear_if_owned(void *vector);
    M2C_UNK array_vector2u8_init(void *self, M2C_UNK autoShrink);
    M2C_UNK gfx_list_init(void *self, M2C_UNK *allocator, M2C_UNK count, M2C_UNK autoShrink);
    M2C_UNK text_init(void *text);
    M2C_UNK init_byte_board_pos(void *pos, M2C_UNK x, M2C_UNK y);
    M2C_UNK cxx_construct_array(void *first, M2C_UNK count, M2C_UNK size, M2C_UNK *ctor, M2C_UNK *dtor);
    extern M2C_UNK data_0214ba30, vector2u8_slot_00, ui_window_event_callback, vector2u8_init;
    u8 boardPos[8];
    s32 i;
    u32 j;
    u32 zero;
    M2C_FIELD(window, s32 *, UI_WINDOW_EVT_LISTENER) = 0;
    M2C_FIELD(window, s32 *, UI_WINDOW_LISTENER_B) = 0;
    M2C_FIELD(window, s32 *, UI_WINDOW_LISTENER_C) = 0;
    M2C_FIELD(window, s32 *, UI_WINDOW_EVT_HANDLE) = 0;
    M2C_FIELD(window, s32 *, UI_WINDOW_FIELD_16) = 0;
    M2C_FIELD(window, s8 *, UI_WINDOW_HEADER_FLAGS) = 0;
    M2C_FIELD(window, s8 *, UI_WINDOW_HEADER_FLAGS + 1) = 0;
    M2C_FIELD(window, s8 *, UI_WINDOW_HEADER_FLAGS + 2) = 0;
    text_init((u8 *)window + UI_WINDOW_TEXT_FIRST);
    text_init((u8 *)window + UI_WINDOW_TEXT_SECOND);
    M2C_FIELD(window, s32 *, UI_WINDOW_EFFECT_HANDLE) = 0;
    cxx_construct_array((u8 *)window + UI_WINDOW_BOARD_POS_A, 4, 8, &vector2u8_init, &vector2u8_slot_00);
    cxx_construct_array((u8 *)window + UI_WINDOW_BOARD_POS_B, 10, 8, &vector2u8_init, &vector2u8_slot_00);
    array_vector2u8_init((u8 *)window + UI_WINDOW_BOARD_POS_C, 1);
    M2C_FIELD(window, s8 *, UI_WINDOW_FIELD_704) = 0;
    gfx_list_init((u8 *)window + UI_WINDOW_GFX_A, &data_0214ba30, 95, 1);
    M2C_FIELD(window, s32 *, UI_WINDOW_HANDLES_A) = 0;
    M2C_FIELD(window, s32 *, UI_WINDOW_HANDLES_A + 4) = 0;
    M2C_FIELD(window, s32 *, UI_WINDOW_HANDLES_A + 8) = 0;
    M2C_FIELD(window, s32 *, UI_WINDOW_HANDLES_A + 12) = 0;
    gfx_list_init((u8 *)window + UI_WINDOW_GFX_B, &data_0214ba30, 97, 1);
    array_item_ref_init((u8 *)window + UI_WINDOW_TEAM_REFS, 1);
    M2C_FIELD(window, s8 *, UI_WINDOW_TAIL_FLAGS) = 0;
    M2C_FIELD(window, s8 *, UI_WINDOW_TAIL_FLAGS + 1) = 0;
    M2C_FIELD(window, s8 *, UI_WINDOW_TAIL_FLAGS + 2) = 0;
    M2C_FIELD(window, s32 *, UI_WINDOW_HANDLE_A) = 0;
    M2C_FIELD(window, s32 *, UI_WINDOW_HANDLE_B) = 0;
    gfx_list_init((u8 *)window + UI_WINDOW_GFX_C, &data_0214ba30, 96, 1);
    gfx_list_init((u8 *)window + UI_WINDOW_GFX_D, &data_0214ba30, 94, 1);
    M2C_FIELD(window, s32 *, UI_WINDOW_EVT_LISTENER) = create_menu_entry(GetTextBuffer(), 15, &ui_window_event_callback, window, &data_0214ba30, 107);
    zero = 0;
    i = 0;
    do {
        ((u8 *)window)[UI_WINDOW_BOARD_FLAGS + (u32)i] = (u8)zero;
        i++;
    } while ((u32)i < 4);
    j = 0;
    do {
        init_byte_board_pos(boardPos, 0, 0);
        ((u8 *)window)[UI_WINDOW_BOARD_X0 + j * 8] = boardPos[4];
        ((u8 *)window)[UI_WINDOW_BOARD_Y0 + j * 8] = boardPos[5];
        j++;
    } while (j < 4);
    byte_vector_clear_if_owned((u8 *)window + UI_WINDOW_TEAM_REFS);
    return window;
}

#pragma thumb on
#pragma cplusplus on
/* Destroys a 904-byte UI window effect and every container it owns: releases
 * the refcounted text/window pointers, walks the entity-reference and
 * cleanup-node vectors calling each element's destroy callback, frees the
 * residual pointer arrays and text buffers, then returns the object pointer.
 * Note: gfx_list_clear and array_vector2u8_clear execute the same vector-destructor
 * logic, as do the paired effect_free ref releases below. */
extern "C" M2C_UNK ui_window_destroy(M2C_UNK obj) {
    int *self = (int *)obj;
    M2C_UNK effect_free(M2C_UNK);
    void world_mark_effect_slot_00(void *);
    void gfx_list_clear(void *);
    void array_vector2u8_clear(void *);
    M2C_UNK ref_handle_mark_release(void *);
    void ui_window_release_event_listeners(void *);
    void ptr_array_slot_00(void *);
    void array_team_ref_slot_00(void *);
    void array_vector2u8_slot_00(void *);
    void cxx_destroy_array(void *, int, int, void *);
    void vector2u8_slot_00(void);
    void text_free(void *);
    int entIdx, subIdx, ptrIdx, nodeIdx, childIdx, flagIdx;
    int *ent, *node;
    void *item;
    if (self[12])
        effect_free((M2C_UNK)self[12]);
    self[12] = 0;
    if (self[186])
        effect_free((M2C_UNK)self[186]);
    self[186] = 0;
    if (self[188])
        effect_free((M2C_UNK)self[188]);
    self[188] = 0;
    if (self[187])
        effect_free((M2C_UNK)self[187]);
    self[187] = 0;
    if (self[189])
        effect_free((M2C_UNK)self[189]);
    self[189] = 0;
    for (entIdx = 0; entIdx < self[219]; entIdx++) {
        ent = ((int **)self[218])[entIdx];
        for (subIdx = 0; subIdx < ent[2]; subIdx++) {
            item = ((void **)ent[1])[subIdx];
            if (item) {
                world_mark_effect_slot_00(item);
                effect_free((M2C_UNK)item);
            }
        }
        if (ent)
            ((CleanupNode *)ent)->destroy();
    }
    gfx_list_clear(self + 217);
    for (ptrIdx = 0; ptrIdx < self[179]; ptrIdx++) {
        item = ((void **)self[178])[ptrIdx];
        if (item)
            effect_free((M2C_UNK)item);
    }
    gfx_list_clear(self + 177);
    for (nodeIdx = 0; nodeIdx < self[210]; nodeIdx++) {
        node = ((int **)self[209])[nodeIdx];
        for (childIdx = 0; childIdx < node[2]; childIdx++) {
            item = ((void **)node[1])[childIdx];
            if (item)
                ((CleanupNode *)item)->destroy();
        }
        if (node)
            ((CleanupNode *)node)->destroy();
    }
    gfx_list_clear(self + 208);
    for (flagIdx = 0; flagIdx < self[192]; flagIdx++) {
        item = ((void **)self[191])[flagIdx];
        if (item)
            ((CleanupNode *)item)->destroy();
    }
    gfx_list_clear(self + 190);
    array_vector2u8_clear(self + 170);
    if (self[0]) {
        ref_handle_mark_release(self);
        self[0] = 0;
    }
    if (self[3]) {
        ref_handle_mark_release(self + 3);
        self[3] = 0;
    }
    ui_window_release_event_listeners(self);
    if (self[206])
        effect_free((M2C_UNK)self[206]);
    self[206] = 0;
    if (self[207])
        effect_free((M2C_UNK)self[207]);
    self[207] = 0;
    ptr_array_slot_00(self + 217);
    ptr_array_slot_00(self + 208);
    array_team_ref_slot_00(self + 199);
    ptr_array_slot_00(self + 190);
    ptr_array_slot_00(self + 177);
    array_vector2u8_slot_00(self + 170);
    cxx_destroy_array(self + 150, 10, 8, (void *)vector2u8_slot_00);
    cxx_destroy_array(self + 142, 4, 8, (void *)vector2u8_slot_00);
    text_free(self + 9);
    text_free(self + 6);
    return (M2C_UNK)self;
}
#pragma cplusplus off
/* Registers the UI window's kind-13 command menu entry and caches the returned
 * listener id in g_ui_window_state's listener slot.
 * NOTE (same execution): this is the same create_menu_entry(GetTextBuffer(), 13,
 * callback, 0, tag, line) plus store-to-holder shape as grid_overlay_register_menu;
 * only the callback, tag, line and holder field differ, so no byte-identical twin. */
void ui_window_register_command_listener(void) {
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, M2C_UNK, M2C_UNK *, s32);
    extern M2C_UNK g_effect_file_tag;
    extern M2C_UNK g_ui_window_state;
    extern M2C_UNK ui_window_event_callback;
    M2C_FIELD(&g_ui_window_state, s32 *, UI_WINDOW_STATE_LISTENER) = create_menu_entry(GetTextBuffer(), UI_WINDOW_EVT_COMMAND, &ui_window_event_callback, 0, &g_effect_file_tag, UI_WINDOW_COMMAND_MENU_LINE);
}

void ui_window_event_callback(void *window, void *event) {
    s32 file_loaded_callback_take_resource(void *, M2C_UNK *, s32);
    void ui_window_replace_ref_effect_a(void *, s32);
    void ui_window_replace_ref_effect_b(void *, s32);
    void ui_window_handle_event(void *);
    void ui_window_on_destroy_event(void *, void *);
    void ui_window_erase_query_board_pos(void);
    void ui_window_refresh_query_tile(M2C_UNK, void *, s32);
    extern M2C_UNK g_ui_window_state;
    extern M2C_UNK data_0214ba30;
    s32 eventKind;
    u16 selectedRef;

    /* Menu-event callback registered by the UI window: dispatches on the event
     * kind at MENU_EVT_KIND_OFFSET to run a window command, destroy the window,
     * refresh or erase the queried board pos, or swap one of the two team-ref
     * effect handles when a ref is selected.
     * NOTE (same execution): kinds 47/48 both run ui_window_refresh_query_tile
     * with only its tile flag differing (1 vs 0); ui_window_replace_ref_effect_a
     * and ui_window_replace_ref_effect_b are byte-identical apart from the
     * window handle slot they replace (UI_WINDOW_HANDLE_A / UI_WINDOW_HANDLE_B). */
    eventKind = *(s32 *)((u8 *)event + MENU_EVT_KIND_OFFSET);
    switch (eventKind) {
    case UI_WINDOW_EVT_COMMAND:
        ui_window_handle_event(event);
        break;
    case UI_WINDOW_EVT_DESTROY:
        ((void (*)(void))ui_window_on_destroy_event)();
        break;
    case UI_WINDOW_EVT_ERASE_POS:
        ui_window_erase_query_board_pos();
        break;
    case UI_WINDOW_EVT_REFRESH_TILE_OFF:
        ui_window_refresh_query_tile((M2C_UNK)window, (u8 *)event + 24, 0);
        break;
    case UI_WINDOW_EVT_REFRESH_TILE_ON:
        ui_window_refresh_query_tile((M2C_UNK)window, (u8 *)event + 24, 1);
        break;
    case UI_WINDOW_EVT_SELECT_REF:
        selectedRef = *(u16 *)((u8 *)event + UI_WINDOW_EVT_SELECTED_REF);
        if (*(u16 *)((u8 *)&g_ui_window_state + UI_WINDOW_STATE_REF_A) == selectedRef) {
            *(u16 *)((u8 *)&g_ui_window_state + UI_WINDOW_STATE_REF_A) = 0;
            ui_window_replace_ref_effect_a(window, file_loaded_callback_take_resource(event, &data_0214ba30, 272));
        } else if (*(u16 *)((u8 *)&g_ui_window_state + UI_WINDOW_STATE_REF_B) == selectedRef) {
            *(u16 *)((u8 *)&g_ui_window_state + UI_WINDOW_STATE_REF_B) = 0;
            ui_window_replace_ref_effect_b(window, file_loaded_callback_take_resource(event, &data_0214ba30, 278));
        }
        break;
    }
}

/* Rebuilds the UI window's team-ref byte vector from the player's current item
 * refs: collect every ref from the global roster into a temporary vector, clear
 * the window's ref vector, copy each collected ref into it, then free the
 * temporary vector.
 * NOTE (same execution): the array_item_ref_init / inventory_collect_player_refs /
 * array_team_ref_slot_00 prefix is shared with ui_window_handle_event case 3 and
 * floor_mark_item_category_used, and the registry-to-vector copy is the same
 * priming step used by ui_window_set_item_refs_random. */
void ui_window_set_item_refs(void *window) {
    void array_item_ref_init(void *, s32);
    void inventory_collect_player_refs(s32, void *);
    void byte_vector_clear_if_owned(void *);
    void func_020ed8a8(void *, ItemRefIndex);
    void array_team_ref_slot_00(void *);
    extern s32 g_item_ref_list;
    u8 playerRefs[24];
    u8 refIndex;

    /* Collects the player's item refs from the global registry and replaces the
     * UI window's team-ref vector with their index bytes in order.
     * NOTE (same execution): ui_window_set_item_refs_random uses the identical
     * collect / clear / append prefix, and ui_window_handle_event case 3 repeats
     * the array_item_ref_init / collect / slot_00 sequence. */
    array_item_ref_init(playerRefs, 1);
    inventory_collect_player_refs(g_item_ref_list, playerRefs);
    byte_vector_clear_if_owned((u8 *)window + UI_WINDOW_TEAM_REFS);
    for (refIndex = 0; refIndex < *(s32 *)(playerRefs + 8); refIndex++) {
        func_020ed8a8((u8 *)window + UI_WINDOW_TEAM_REFS, *(ItemRefIndex *)(*(u8 **)(playerRefs + 4) + refIndex));
    }
    array_team_ref_slot_00(playerRefs);
}

#pragma thumb on
/* Fill a SET_REFS event's four direction slots with refs picked without
 * replacement from the current roster, then install them in the UI window.
 * An invalid direction stores the 255 sentinel and leaves that slot alone.
 * NOTE (same execution): with no roster this is the ui_window_set_item_refs
 * path; priming the window vector and copying the global ref list is shared
 * with ui_window_set_item_refs and ui_window_handle_event case 3. */
void ui_window_set_item_refs_random(void *window, s32 event) {
    void script_info_menu_get_active(void);
    void get_item_message_id(void);
    void *mission_base_registry_find_by_item_message_id(void);
    void ui_window_set_item_refs(void *);
    void array_u8_init(void *, s32);
    void array_u8_push(void *, u8);
    s32 event_dir_index(s32, u8);
    s32 rng_get_context(void);
    s32 rng_next_scaled_with_busy_flag(s32, void *, s32, s32);
    void array_u8_erase_at(void *, s32);
    void array_item_ref_init(void *, s32);
    void inventory_collect_player_refs(s32, void *);
    void byte_vector_clear_if_owned(void *);
    u8 *get_query_param_pair(void);
    void byte_vector_push_back(void *, Value020a2c68);
    void array_team_ref_slot_00(void *);
    void byte_vector_dtor(void *);
    extern s32 g_item_ref_list;
    extern s32 data_0214ba30;
    u8 availableRefs[24], chosenRefs[24], itemRefs[24];
    void *roster;
    u8 index, slot, itemIndex;
    s32 pick;

    script_info_menu_get_active();
    get_item_message_id();
    roster = mission_base_registry_find_by_item_message_id();
    if (!roster) {
        ui_window_set_item_refs(window);
        return;
    }
    array_u8_init(availableRefs, 1);
    array_u8_init(chosenRefs, 1);
    for (index = 0; index < M2C_FIELD(roster, u8 *, 344); index++)
        array_u8_push(availableRefs, index);
    for (index = 0; index < UI_WINDOW_DIRECTION_COUNT; index++) {
        if (event_dir_index(event, index) != -1) {
            pick = rng_next_scaled_with_busy_flag(rng_get_context(), &data_0214ba30, 323, M2C_FIELD(availableRefs, s32 *, 8));
            array_u8_push(chosenRefs, M2C_FIELD(availableRefs, u8 **, 4)[pick]);
            array_u8_erase_at(availableRefs, pick);
        } else
            array_u8_push(chosenRefs, UI_WINDOW_REF_NONE);
    }
    array_item_ref_init(itemRefs, 1);
    inventory_collect_player_refs(g_item_ref_list, itemRefs);
    byte_vector_clear_if_owned((u8 *)window + UI_WINDOW_TEAM_REFS);
    for (index = 0; index < M2C_FIELD(roster, u8 *, 344); index++) {
        byte_vector_push_back((u8 *)window + UI_WINDOW_TEAM_REFS, *(Value020a2c68 *)get_query_param_pair());
    }
    for (slot = 0; slot < M2C_FIELD(chosenRefs, s32 *, 8); slot++) {
        itemIndex = M2C_FIELD(chosenRefs, u8 **, 4)[slot];
        if (itemIndex != UI_WINDOW_REF_NONE)
            M2C_FIELD(window, u8 **, UI_WINDOW_REF_ARRAY)[itemIndex] = M2C_FIELD(itemRefs, u8 **, 4)[slot];
    }
    array_team_ref_slot_00(itemRefs);
    byte_vector_dtor(chosenRefs);
    byte_vector_dtor(availableRefs);
}
/* Resolves one query-param byte for `index` from the current floor's embedded
 * byte table (FLOOR_QUERY_PARAM_BYTES / FLOOR_QUERY_PARAM_COUNT), falling back to
 * the global query-param pair when the index is out of range.
 * NOTE (same execution): no byte-identical twin is known; the in-range read is a
 * plain indexed byte-vector lookup and the fallback is shared with the other
 * query-param readers, but the floor-table lookup itself is unique here. */
void get_query_param_byte(u8 *outByte, void *floor, s32 index) {
    u8 *get_query_param_pair(void);
    if (index < *(s32 *)((u8 *)floor + FLOOR_QUERY_PARAM_COUNT)) {
        *outByte = *(*(u8 **)((u8 *)floor + FLOOR_QUERY_PARAM_BYTES) + index);
        return;
    }
    *outByte = *get_query_param_pair();
}

/* Replace the window's team-ref effect handle A: free the old effect, then store
 * the new handle from the file-loaded callback.
 * NOTE (same execution): ui_window_replace_ref_effect_b is byte-identical apart
 * from using UI_WINDOW_HANDLE_B instead of UI_WINDOW_HANDLE_A. */
void ui_window_replace_ref_effect_a(void *window, s32 newEffect) {
    M2C_UNK effect_free(s32);
    effect_free(M2C_FIELD(window, s32 *, UI_WINDOW_HANDLE_A));
    M2C_FIELD(window, s32 *, UI_WINDOW_HANDLE_A) = newEffect;
}

/* Frees the team-ref effect handle currently cached in the window's B slot and
 * replaces it with the handle just loaded for the selected ref.
 * NOTE (same execution): byte-identical in shape to ui_window_replace_ref_effect_a,
 * which frees and replaces handle slot A (UI_WINDOW_HANDLE_A) instead of UI_WINDOW_HANDLE_B. */
void ui_window_replace_ref_effect_b(void *window, s32 effectHandle) {
    effect_free(M2C_FIELD(window, s32 *, UI_WINDOW_HANDLE_B));
    M2C_FIELD(window, s32 *, UI_WINDOW_HANDLE_B) = effectHandle;
}

#pragma thumb on
void ui_window_handle_event(void *event) {
    void *effect_alloc(s32, void *, s32);
    void *ui_window_init(void *);
    void array_item_ref_init(void *, s32);
    void array_team_ref_slot_00(void *);
    void inventory_collect_player_refs(s32, void *);
    s32 register_event_listener(s32, M2C_UNK *, s32, M2C_UNK *, s32);
    void ui_window_add_unit_board_pos(s32);
    s32 ui_window_load_message_effect(s32);
    void func_020a30e8(void *);
    s32 init_byte_board_pos(void *, s32, s32);
    s32 rng_get_context(void);
    s32 map_changed_text_effect_create(void *, void *, s32);
    s32 text_line_effect_create(s32);
    /* Dispatches an event-code-13 command for the UI window: create and register it,
     * refresh its item refs, register callbacks, add unit board positions or show a
     * text message.  g_ui_window_state+8 holds the 904-byte window.
     * Same execution: the case-3 list build is the array_item_ref_init / inventory_collect_player_refs /
     * array_team_ref_slot_00 sequence used by ui_window_set_item_refs; the three
     * case-5 register_event_listener calls differ only in their event id; and text_line_effect_create
     * is the same create-text-effect routine as resource_collected_sim_event_create / simulation_paused_sim_event_create /
     * command_executed_sim_event_create / sim_die_entity_command_create. */
    u8 refBuf[24];
    u8 boardPos[8];
    void *window;
    s32 result, textBase;
    switch (M2C_FIELD(event, s32 *, UI_WINDOW_CMD_OFFSET)) {
    case UI_WINDOW_CMD_CREATE:
        window = effect_alloc(904, &data_0214ba30, 386);
        if (window)
            window = ui_window_init(window);
        M2C_FIELD(&g_ui_window_state, void **, UI_WINDOW_STATE_WINDOW) = window;
        M2C_FIELD(window, u8 *, 820) = M2C_FIELD(event, u8 *, UI_WINDOW_PARAM_REF);
        return;
    case UI_WINDOW_CMD_SET_REFS:
        if (M2C_FIELD(event, u8 *, UI_WINDOW_PARAM_FLAG))
            ui_window_set_item_refs_random(M2C_FIELD(&g_ui_window_state, void **, UI_WINDOW_STATE_WINDOW), (s32)event);
        else
            ui_window_set_item_refs(M2C_FIELD(&g_ui_window_state, void **, UI_WINDOW_STATE_WINDOW));
        array_item_ref_init(refBuf, 1);
        inventory_collect_player_refs(g_item_ref_list, refBuf);
        array_team_ref_slot_00(refBuf);
        break;
    case UI_WINDOW_CMD_REGISTER:
        M2C_FIELD(M2C_FIELD(&g_ui_window_state, void **, UI_WINDOW_STATE_WINDOW), s32 *, 8) =
            register_event_listener(47, (M2C_UNK *)ui_window_event_callback, M2C_FIELD(&g_ui_window_state, s32 *, UI_WINDOW_STATE_WINDOW), &data_0214ba30, 426);
        M2C_FIELD(M2C_FIELD(&g_ui_window_state, void **, UI_WINDOW_STATE_WINDOW), s32 *, 4) =
            register_event_listener(48, (M2C_UNK *)ui_window_event_callback, M2C_FIELD(&g_ui_window_state, s32 *, UI_WINDOW_STATE_WINDOW), &data_0214ba30, 434);
        M2C_FIELD(M2C_FIELD(&g_ui_window_state, void **, UI_WINDOW_STATE_WINDOW), s32 *, 16) =
            register_event_listener(60, (M2C_UNK *)ui_window_event_callback, M2C_FIELD(&g_ui_window_state, s32 *, UI_WINDOW_STATE_WINDOW), &data_0214ba30, 443);
        break;
    case UI_WINDOW_CMD_UNITS:
        ui_window_add_unit_board_pos(M2C_FIELD(&g_ui_window_state, s32 *, UI_WINDOW_STATE_WINDOW));
        break;
    case UI_WINDOW_CMD_TEXT:
        textBase = GetTextBuffer();
        AddText(textBase, text_line_effect_create(0));
        break;
    case UI_WINDOW_CMD_MESSAGE:
        result = 0;
        if (M2C_FIELD(event, u8 *, UI_WINDOW_PARAM_SKIP_CHECK) == 0) {
            result = ui_window_load_message_effect(M2C_FIELD(&g_ui_window_state, s32 *, UI_WINDOW_STATE_WINDOW));
        }
        if (result == 0)
            func_020a30e8(M2C_FIELD(&g_ui_window_state, void **, UI_WINDOW_STATE_WINDOW));
        init_byte_board_pos(boardPos, 0, 0);
        textBase = rng_get_context();
        AddText(textBase + 48, map_changed_text_effect_create(boardPos, &data_0214ba30, 486));
        textBase = GetTextBuffer();
        AddText(textBase, text_line_effect_create(result));
        break;
    default:
        return;
    }
}
/* Mark the three listener handles registered by UI_WINDOW_CMD_REGISTER for release
 * and clear their slots: +4 (event 48), +8 (event 47) and +16 (event 60).
 * NOTE (same execution): this is the same release-a-handle-then-zero shape as
 * user_pause_menu_entries_release and user_join_wifi_game_release_menu_entries,
 * which mark different cached listener/menu handles for release. */
void ui_window_release_event_listeners(void *window) {
    M2C_UNK ref_handle_mark_release(void *);
    if (M2C_FIELD(window, s32 *, UI_WINDOW_LISTENER_B) != 0) {
        ref_handle_mark_release(window + UI_WINDOW_LISTENER_B);
        M2C_FIELD(window, s32 *, UI_WINDOW_LISTENER_B) = 0;
    }
    if (M2C_FIELD(window, s32 *, UI_WINDOW_LISTENER_C) != 0) {
        ref_handle_mark_release(window + UI_WINDOW_LISTENER_C);
        M2C_FIELD(window, s32 *, UI_WINDOW_LISTENER_C) = 0;
    }
    if (M2C_FIELD(window, s32 *, UI_WINDOW_FIELD_16) != 0) {
        ref_handle_mark_release(window + UI_WINDOW_FIELD_16);
        M2C_FIELD(window, s32 *, UI_WINDOW_FIELD_16) = 0;
    }
}

/* Handles a kind-15 close event of the UI window: the +24 subcode selects how far
 * to tear down. Subcode 0 only marks the window's cached event listeners for release;
 * subcode 4 also destroys and frees the 904-byte window effect cached in
 * g_ui_window_state and clears that slot. NOTE (same execution): the listener-release
 * block is also run by ui_window_destroy, and grid_overlay_destroy_on_phase /
 * key_config_ui_close_handler use the same subcode-gated destroy-and-free shape. */
void ui_window_on_destroy_event(void *window, void *event) {
    M2C_UNK effect_free(s32);
    M2C_UNK ui_window_destroy(s32);
    extern M2C_UNK g_ui_window_state;
    s32 windowEffect;

    switch (M2C_FIELD(event, s32 *, MENU_EVT_SELECT_SUBCODE)) {
    case UI_WINDOW_DESTROY_SUBCODE_RELEASE_LISTENERS:
        ui_window_release_event_listeners(window);
        break;
    case UI_WINDOW_DESTROY_SUBCODE_DESTROY_WINDOW:
        ui_window_release_event_listeners(window);
        windowEffect = M2C_FIELD(&g_ui_window_state, s32 *, UI_WINDOW_STATE_WINDOW);
        if (windowEffect != 0) {
            ui_window_destroy(windowEffect);
            effect_free(windowEffect);
        }
        M2C_FIELD(&g_ui_window_state, s32 *, UI_WINDOW_STATE_WINDOW) = 0;
        break;
    }
}

/* Reserve an item category for the current ref on the floor object.  The ref is
 * resolved to its index in the collected player-ref list; while the floor's
 * reserve gate byte is nonzero nothing happens.  Otherwise the selected item's
 * unit category (SIM_ENT_UNIT_CATEGORY) picks one of the three used-flag bitfields
 * beside the gate and that ref's bit is set there.  A newly reserved item clamps
 * the count byte to 1, clears the two result bytes and keeps the item pointer; an
 * already-reserved or unknown-category item clears the item pointer instead.
 * NOTE (same execution): the array_item_ref_init /
 * inventory_collect_player_refs(g_item_ref_list, ...) / array_team_ref_slot_00
 * prefix is shared with ui_window_set_item_refs and ui_window_handle_event case 3.
 */
void floor_mark_item_category_used(void *floor, u8 *itemRef, void **selectedItem, u8 *countOut, s8 *resultOut, u8 *flagOut) {
    void array_item_ref_init(void *, s32);
    void inventory_collect_player_refs(s32, void *);
    u32 byte_vector_index_of(void *, Value020a2c68);
    void array_team_ref_slot_00(void *);
    extern s32 g_item_ref_list;
    u8 itemRefs[24];
    u32 refIndex;
    u8 *usedFlags;
    s32 reserved;

    array_item_ref_init(itemRefs, 1);
    inventory_collect_player_refs(g_item_ref_list, itemRefs);
    refIndex = (u8)byte_vector_index_of(itemRefs, *(Value020a2c68 *)itemRef);
    if (*(u8 *)((u8 *)floor + CATEGORY_RESERVE_GATE) == 0) {
        usedFlags = 0;
        switch (*(u8 *)(*(u8 **)((u8 *)*selectedItem + 8) + SIM_ENT_UNIT_CATEGORY)) {
        case 0:
            usedFlags = (u8 *)floor + CATEGORY0_USED_FLAGS;
            break;
        case 1:
            usedFlags = (u8 *)floor + CATEGORY1_USED_FLAGS;
            break;
        case 7:
            usedFlags = (u8 *)floor + CATEGORY7_USED_FLAGS;
            break;
        }
        if (usedFlags != 0) {
            reserved = 1;
            if (*usedFlags & (1 << refIndex)) {
                reserved = 0;
            } else {
                *usedFlags |= (1 << refIndex);
            }
        } else {
            reserved = 0;
        }
        if (reserved) {
            if (*countOut > 1) {
                *countOut = 1;
            }
            if (*flagOut != 0) {
                *flagOut = 0;
            }
            *resultOut = 0;
        } else {
            *selectedItem = 0;
        }
    }
    array_team_ref_slot_00(itemRefs);
}

/* Returns the tile type byte from the world's first terrain layer (WORLD_TERRAIN_LAYER_A)
 * at the tile index computed for the current board position.
 * NOTE (same execution): world_set_tile_type writes this same layer/index;
 * world_get_tile_type_at_pos reads layer B instead, so neither is a byte-identical twin. */
u8 world_get_tile_type(void *world) {
    s32 world_pos_to_terrain_index();
    return *(u8 *)(M2C_FIELD(world, s32 *, WORLD_TERRAIN_LAYER_A) + world_pos_to_terrain_index());
}

/* Writes `tileType` into the world's first terrain layer (WORLD_TERRAIN_LAYER_A)
 * at the tile addressed by `pos` (x + width*y).
 * NOTE (same execution): world_get_tile_type reads this same layer/index;
 * world_set_tile_type_at_pos writes layer B instead, so neither is a twin. */
void world_set_tile_type(void *world, M2C_UNK pos, s8 tileType) {
    s32 world_pos_to_terrain_index();
    *(u8 *)(M2C_FIELD(world, s32 *, WORLD_TERRAIN_LAYER_A) + world_pos_to_terrain_index()) = tileType;
}

/* Row-major terrain tile index (pos.x + floor_width * pos.y) of a board position;
 * `floor` is passed through to floor_get_width for the row stride.
 * NOTE (same execution): world_get_tile_type_at_pos / world_set_tile_type_at_pos build the
 * same x + width*y index, and world_get_tile_type / world_set_tile_type consume it. */
s32 world_pos_to_terrain_index(s32 floor, void *pos) {
    M2C_UNK floor_get_width();
    return M2C_FIELD(pos, u8 *, BOARD_POS_TILE_X) + (floor_get_width() * M2C_FIELD(pos, u8 *, BOARD_POS_TILE_Y));
}

#pragma opt_schedule off
void func_020a30e8(void *arg0) {
    M2C_UNK func_020f2bbc(void *, M2C_UNK, M2C_UNK);
    M2C_UNK func_0207d258(void *, void *);
    s32 func_0207d2bc(void *);
    M2C_UNK floor_set_tile_flag_at_query_pos(void *, M2C_UNK);
    M2C_UNK world_refresh_all_tile_graphics(void *);
    s32 var_r5;
    u8 var_r6;
    void *sp0;
    s32 sp8;
    volatile s32 sp4;
    u8 spC[8];
    u8 sp14[12];

    sp0 = arg0;
    func_020f2bbc(spC, 0, 0);
    var_r5 = 0;
    sp4 = 0;
    sp8 = sp4;
    if ((s32) (M2C_FIELD(sp0, u8 *, 20) * M2C_FIELD(sp0, u8 *, 21)) > 0) {
        do {
            var_r6 = *((u8 *) M2C_FIELD(sp0, s32 *, 756) + sp8++);
            if (var_r6 != 0) {
                do {
                    if (sp4 != 0) {
                        func_0207d258(sp14, spC);
                        if (func_0207d2bc(sp14) == 0) {
                            floor_set_tile_flag_at_query_pos(sp14, 1);
                        }
                    }
                    spC[4] += 1;
                    if (M2C_FIELD(sp0, u8 *, 20) == spC[4]) {
                        spC[4] = 0;
                        spC[5] += 1;
                    }
                    var_r6 -= 1;
                    var_r5 += 1;
                } while (var_r6 != 0);
            }
            if (sp4 == 0) {
                sp4 = 1;
            } else {
                sp4 = 0;
            }
        } while ((s32) var_r5 < (s32) (M2C_FIELD(sp0, u8 *, 20) * M2C_FIELD(sp0, u8 *, 21)));
    }
    world_refresh_all_tile_graphics(sp0);
}
#pragma opt_schedule reset
