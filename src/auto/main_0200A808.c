/* 67 functions from 0x0200A808 to 0x0200B7B4 (main), found by ds-decomp. */
#include "common.h"

#include "event_listener.h"

/*
 * Allocate a 44-byte game-menu effect from the shared event tag; on success,
 * game_menu_event_construct installs the vtable and stores the five values the
 * world-view dialog handler supplies at +24..+40.
 * NOTE (same execution): no other effect constructor has this exact allocate/init
 * sequence (size, tag and line are call-site ids); the vtable slots
 * game_menu_event_slot_00/_01 free the effect.
 */
void game_menu_event_create(s32 viewGroup, s32 dialogEvent, s32 value0, s32 value1, s32 value2) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *game_menu_event_construct(void *, s32, s32, s32, s32, s32);
    extern M2C_UNK g_game_menu_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(GAME_MENU_EVENT_SIZE, &g_game_menu_event_alloc_tag, GAME_MENU_EVENT_ALLOC_LINE);
    if (effect == 0) {
        return;
    }
    game_menu_event_construct((void *)effect, viewGroup, dialogEvent, value0, value1, value2);
}

/* Allocate a 28-byte team-won text event and construct it with the winning team
 * ref byte; a failed allocation returns without creating an event.
 * NOTE (same execution): the allocate/check/construct skeleton is shared with
 * game_menu_event_create, user_acknowledged_event_create and sim_create_item_use_action; only the
 * size, call-site id and constructor differ. */
void team_won_event_create(volatile One teamRef, ...) {
    s32 effect_alloc(s32, M2C_UNK *, s32);
    void *team_won_event_construct(void *, volatile One, ...);
    extern M2C_UNK g_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(TEAM_WON_EVENT_ALLOC_SIZE, &g_event_alloc_tag, TEAM_WON_EVENT_ALLOC_LINE);
    if (effect == 0) {
        return;
    }
    team_won_event_construct((void *)effect, teamRef);
}

/* Allocate a 28-byte user-acknowledged effect from the shared event tag, then
 * initialise it as event kind 38 carrying the caller's value byte; a failed
 * allocation returns early.
 * NOTE (same execution): game_menu_event_create, team_won_event_create and
 * sim_create_item_use_action share this allocate / null-check / construct
 * skeleton; only the size, call-site id and constructor differ, so no whole
 * function is byte-identical. */
void user_acknowledged_event_create(M2C_UNK value) {
    M2C_UNK user_acknowledged_event_construct(s32, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(USER_ACKNOWLEDGED_EVENT_SIZE, &g_event_alloc_tag, USER_ACKNOWLEDGED_EVENT_ALLOC_LINE);
    if (effect == 0) {
        return;
    }
    user_acknowledged_event_construct(effect, value);
}

/*
 * Initialise a game-menu text event: run the shared list-item base init with
 * kind 36, install the game-menu event vtable at +0, and store the world-view
 * group id, overlay dialog event id and three pass-through parameters at
 * +24..+40.
 * NOTE (same execution): no byte-identical twin. The base-init / vtable /
 * payload-store skeleton is shared with kill_marked_timer_event_construct, pause_game_event_construct,
 * pause_game_result_event_construct and touch_cursor_effect_construct, but they use different
 * kinds, vtables and payloads, so their execution differs.
 */
void *game_menu_event_construct(void *effect, s32 viewGroup, s32 dialogEvent, s32 value0, s32 value1, s32 value2) {
    extern M2C_UNK game_menu_event_vtable;
    func_0200a200(effect, GAME_MENU_EVENT_KIND, 0, 0);
    M2C_FIELD(effect, M2C_UNK **, 0) = &game_menu_event_vtable;
    M2C_FIELD(effect, s32 *, GAME_MENU_EVENT_VIEW_GROUP) = viewGroup;
    M2C_FIELD(effect, s32 *, GAME_MENU_EVENT_DIALOG_EVENT) = dialogEvent;
    M2C_FIELD(effect, s32 *, GAME_MENU_EVENT_VALUE0) = value0;
    M2C_FIELD(effect, s32 *, GAME_MENU_EVENT_VALUE1) = value1;
    M2C_FIELD(effect, s32 *, GAME_MENU_EVENT_VALUE2) = value2;
    return effect;
}

/* Deleting destructor (vtable slot 01) for a kind-36 game-menu text event: free
 * the effect block through effect_free and return the caller's handle (the C++
 * deleting-dtor return convention). The free call is argument-less so r0 still
 * holds the handle. NOTE (same execution): byte-identical to the other small
 * event slot_01 destructors in this unit (kill_marked_timer_event_slot_01,
 * pause_game_event_slot_01, pause_game_result_event_slot_01, pen_event_slot_01,
 * team_won_event_slot_01, unpause_game_event_slot_01,
 * unpause_game_result_event_slot_01, user_acknowledged_event_slot_01,
 * user_command_event_slot_01, wi_fi_client_dropped_event_slot_01 and
 * wi_fi_error_event_slot_01), and to unit_container_effect_delete /
 * movie_vram_transfer_slot_01 elsewhere -- all are just effect_free then return. */
s32 game_menu_event_slot_01(s32 effect) {
    M2C_UNK effect_free();
    effect_free();
    return effect;
}

/*
 * Non-deleting destructor (vtable slot 00) for a game-menu text event: the
 * event stores only plain data, so there is nothing to tear down and the body
 * is empty.
 * NOTE (same execution): byte-identical to every other empty event slot_00
 * destructor in this unit and elsewhere (kill_marked_timer_event_slot_00,
 * pause_game_event_slot_00, team_won_event_slot_00, ...) -- all are just `bx lr`.
 */
void game_menu_event_slot_00(void) {

}

/*
 * Initialise a kill-marked-timer event: base-init with kind 33, install the
 * kill-marked-timer vtable at +0 and store the marked-timer id byte at +24.
 * NOTE (same execution): the pause-game and pause-game-result constructors
 * share this base-init / vtable-install / byte-store shape with different
 * kinds, vtables and payloads.
 */
void *kill_marked_timer_event_construct(void *effect, s8 markId) {
    M2C_UNK func_0200a200(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK kill_marked_timer_event_vtable;
    func_0200a200(effect, KILL_MARKED_TIMER_EVENT_KIND, 0, 0);
    M2C_FIELD(effect, M2C_UNK **, 0) = &kill_marked_timer_event_vtable;
    M2C_FIELD(effect, s8 *, KILL_MARKED_TIMER_EVENT_MARK) = markId;
    return effect;
}

/* Deleting destructor (vtable slot 1) for a kill-marked-timer event: release the
 * event's effect allocation with effect_free and return the same event pointer.
 * NOTE (same execution): byte-identical to the sibling slot_01 destructors in this
 * file (game_menu_event_slot_01, pause_game_event_slot_01,
 * pause_game_result_event_delete) and to button_event_slot_01 elsewhere — all
 * just call effect_free and return. */
s32 kill_marked_timer_event_slot_01(s32 event) {
    effect_free();
    return event;
}

/* Non-deleting destructor (vtable slot 0) of a kill-marked-timer event: the event
 * owns no resources that slot 0 must release, so teardown does nothing; slot 1
 * (kill_marked_timer_event_slot_01) frees the effect.
 * NOTE (same execution): every empty `bx lr` non-deleting destructor in this
 * build is byte-identical, e.g. game_menu_event_slot_00,
 * pause_game_event_slot_00 and pause_game_result_event_slot_00 in this file. */
void kill_marked_timer_event_slot_00(void) {

}

/*
 * Initialise a pause-game event: base-init with kind 19, install the
 * pause-game vtable at +0 and store the pause parameter at +24.
 * NOTE (same execution): the kill-marked-timer, pause-game-result and other
 * small event constructors use the same base-init / vtable-install / word-store
 * shape with different kinds, vtables and payloads.
 */
void *pause_game_event_construct(void *effect, s32 pauseParam) {
    extern M2C_UNK pause_game_event_vtable;
    func_0200a200(effect, PAUSE_GAME_EVENT_KIND, 0, 0);
    M2C_FIELD(effect, M2C_UNK **, PAUSE_GAME_EVENT_VTABLE) = &pause_game_event_vtable;
    M2C_FIELD(effect, s32 *, PAUSE_GAME_EVENT_PARAM) = pauseParam;
    return effect;
}

s32 pause_game_event_slot_01(s32 event) {
    M2C_UNK effect_free();

    /* Deleting destructor (vtable slot 1) of a pause-game event: return the event
     * itself to the effect arena with effect_free (no explicit argument because r0
     * still holds the incoming event), then return the same event pointer.
     * NOTE (same execution): all other event slot_01 destructors in this file —
     * game_menu_event_slot_01, pause_game_result_event_slot_01, pen_event_slot_01,
     * team_won_event_slot_01, unpause_game_event_slot_01,
     * unpause_game_result_event_slot_01, user_acknowledged_event_slot_01,
     * user_command_event_slot_01, wi_fi_client_dropped_event_slot_01 and
     * wi_fi_error_event_slot_01 — are byte-identical, as are unit_container_effect_delete
     * and movie_vram_transfer_slot_01; each slot_00 sibling omits effect_free. */
    effect_free();
    return event;
}

/*
 * Non-deleting destructor (vtable slot 00) for a pause-game event: the event
 * holds only plain data, so there is nothing to tear down and the body is
 * empty.
 * NOTE (same execution): byte-identical to every other empty event slot_00
 * destructor in this unit and elsewhere (game_menu_event_slot_00,
 * kill_marked_timer_event_slot_00, team_won_event_slot_00, ...) -- all are just
 * `bx lr`.
 */
void pause_game_event_slot_00(void) {

}

/* Initialise a pause-result event: base-init with kind 20, install the
 * pause-result event vtable at +0 and store the result/state byte at +24.
 * NOTE (same execution): pause_game_event_construct and
 * kill_marked_timer_event_construct share this base-init / vtable-install /
 * payload-store skeleton, but differ in kind, vtable and payload type. */
void *pause_game_result_event_construct(void *effect, s8 state) {
    extern M2C_UNK pause_game_result_event_vtable;
    game_event_base_init(effect, PAUSE_GAME_RESULT_EVENT_KIND, 0, 0);
    M2C_FIELD(effect, M2C_UNK **, 0) = &pause_game_result_event_vtable;
    M2C_FIELD(effect, s8 *, PAUSE_GAME_RESULT_EVENT_STATE) = state;
    return effect;
}

/* Deleting destructor (vtable slot 01) for a pause-game-result event: release the
 * event's effect allocation with effect_free and return the same event handle (the
 * C++ deleting-dtor convention; effect_free takes no explicit argument because r0
 * still holds the incoming event).
 * NOTE (same execution): byte-identical to game_menu_event_slot_01,
 * kill_marked_timer_event_slot_01, pause_game_event_slot_01 and button_event_slot_01
 * — all just call effect_free and return. */
s32 pause_game_result_event_delete(s32 event) {
    M2C_UNK effect_free();
    effect_free();
    return event;
}

/* Non-deleting destructor (vtable slot 00) for a pause-game-result event: the
 * event holds only plain data, so there is nothing to tear down and the body is
 * empty.
 * NOTE (same execution): byte-identical to every other empty event slot_00
 * destructor in this unit and elsewhere (game_menu_event_slot_00,
 * pause_game_event_slot_00, kill_marked_timer_event_slot_00,
 * team_won_event_slot_00, ...) -- all are just `bx lr`. */
void pause_game_result_event_slot_00(void) {

}

/* Initialise a touch-cursor effect: base-event init with kind 1, pen-event vtable
 * at +0, input mode word at +24 and screen x/y halfwords at +28/+30.
 * NOTE (same execution): button_event_construct and the other small event
 * constructors share this base-init / vtable-install / field-store skeleton, but
 * use different kinds, vtables and payloads, so none matches this whole body. */
void *touch_cursor_effect_construct(void *effect, s32 mode, s16 xPos, s16 yPos) {
    extern M2C_UNK pen_event_vtable;
    game_event_base_init(effect, TOUCH_CURSOR_EFFECT_KIND, 0, 0);
    M2C_FIELD(effect, M2C_UNK **, 0) = &pen_event_vtable;
    M2C_FIELD(effect, s32 *, TOUCH_CURSOR_EFFECT_MODE) = mode;
    M2C_FIELD(effect, s16 *, TOUCH_CURSOR_EFFECT_X) = xPos;
    M2C_FIELD(effect, s16 *, TOUCH_CURSOR_EFFECT_Y) = yPos;
    return effect;
}

/* Return 1 when a UI input event's pad-bit action code is an accept action (0, 2 or
 * 3), else 0; the counterpart menu_input_is_cancel tests codes 1 and 4.
 * NOTE (same execution): no byte-identical twin — sim_move_action_base_slot_04 has
 * the same switch shape but reads a different field and tests different codes. */
s32 menu_input_is_accept(void *event) {
    switch (*(s32 *)((u8 *)event + UI_INPUT_EVENT_PADBIT)) {
    case UI_INPUT_ACT_ACCEPT_0:
    case UI_INPUT_ACT_ACCEPT_2:
    case UI_INPUT_ACT_ACCEPT_3:
        return 1;
    default:
        return 0;
    }
}

/* Return 1 when a UI input event's pad-bit action code is exactly accept code 0
 * (UI_INPUT_ACT_ACCEPT_0), else 0; the broader menu_input_is_accept also admits 2 and 3.
 * NOTE (same execution): func_0200aaa8 (code 4), menu_input_is_accept (0/2/3) and
 * menu_input_is_cancel (1/4) use this same load-and-compare shape with different codes,
 * and c_list_is_empty differs only in the field offset; no byte-identical whole-function twin. */
s32 menu_input_is_accept_0(void *event) {
    if (M2C_FIELD(event, s32 *, UI_INPUT_EVENT_PADBIT) == UI_INPUT_ACT_ACCEPT_0) {
        return 1;
    }
    return 0;
}

s32 menu_input_is_cancel_code_4(void *event) {
    /* Return 1 when a UI input event's pad-bit action code is cancel code 4,
     * else 0; used as the kind-4 targeting flag by board-target resolution.
     * NOTE (same execution): this one-field load-and-compare body is shared with
     * func_0200aa94 and c_list_is_empty, which test different fields/constants. */
    if (M2C_FIELD(event, s32 *, UI_INPUT_EVENT_PADBIT) == UI_INPUT_ACT_CANCEL_4) {
        return 1;
    }
    return 0;
}

void menu_input_is_cancel_thunk(void *event) {
    M2C_UNK menu_input_is_cancel();
    /* Tail-call wrapper for callers using a void-returning cancel predicate: forward
       the UI input event to menu_input_is_cancel, whose 1/0 cancel flag they still
       read. NOTE (same execution): no byte-identical twin; the accept/cancel
       predicates themselves are direct load-and-compare functions. */
    menu_input_is_cancel(event);
}

/* Return 1 when a UI input event's pad-bit action code is a cancel action (1 or 4),
 * else 0; the counterpart menu_input_is_accept tests the accept codes 0, 2 and 3.
 * NOTE (same execution): no byte-identical twin — the accept/cancel predicates share
 * the field-load-and-compare shape, but use different action codes. */
s32 menu_input_is_cancel(void *event) {
    s32 action = *(s32 *)((u8 *)event + UI_INPUT_EVENT_PADBIT);
    if (action == UI_INPUT_ACT_CANCEL_1 || action == UI_INPUT_ACT_CANCEL_4) {
        return 1;
    }
    return 0;
}

/* Deleting destructor (vtable slot 1) for a pen event (touch-cursor effect):
 * release the event's effect allocation with effect_free and return the same
 * event pointer.
 * NOTE (same execution): byte-identical to the other slot_01 destructors in this
 * file (game_menu_event_slot_01, kill_marked_timer_event_slot_01,
 * pause_game_event_slot_01, pause_game_result_event_slot_01) and to
 * button_event_slot_01 elsewhere — all just call effect_free and return. */
s32 pen_event_slot_01(s32 event) {
    effect_free();
    return event;
}

/* Non-deleting destructor (vtable slot 00) for a pen event (touch-cursor effect):
 * the base event has no per-instance resources to release, so it does nothing;
 * the slot_01 variant calls effect_free and returns the event.
 * NOTE (same execution): byte-identical to every other empty vtable-slot_00
 * destructor in the game, since none of them touches its argument or memory. */
void pen_event_slot_00(void) {

}

/* Non-deleting destructor (vtable slot 00) for a save-game event carrying game
 * parameters: destroy the four 12-byte text buffers of its embedded text window
 * at TW_TEXT_LIST and release the main text at TW_MAIN_TEXT, leaving the effect
 * allocation alive (the slot_01 variant frees it too).
 * NOTE (same execution): byte-identical to
 * save_game_event_saveable_game_parameters_type_slot_00 and
 * create_game_event_game_parameters_type_slot_00. */
s32 save_game_event_game_parameters_type_slot_00(s32 event) {
    M2C_UNK text_free(s32);
    M2C_UNK cxx_destroy_array(s32, M2C_UNK, M2C_UNK, M2C_UNK (*)(s32));
    cxx_destroy_array(event + TW_TEXT_LIST, TW_TEXT_LIST_COUNT, TW_TEXT_LIST_STRIDE, text_free);
    text_free(event + TW_MAIN_TEXT);
    return event;
}

/* Initialise a message text window: install text_window_vtable, set the style
 * scalars and field defaults, initialise the main text and its four 12-byte text
 * buffers, then fill the parameter arrays and the 4x20 cell grid with defaults.
 * NOTE (same execution): func_0200ac48 is byte-identical to this function.
 * func_0200af18 walks the same fields but zeroes them and uses a different
 * text initialiser, so its execution differs. */
void *text_window_init(void *arg0) {
    s32 text_init(s32);
    s32 func_021217a8(s32, s32, s32, s32 (*)(s32), s32 (*)(s32));
    extern M2C_UNK text_window_vtable;
    extern s32 text_free(s32);
    TextWindow *win = (TextWindow *)arg0;
    u32 slot;
    s32 col;
    s32 row;
    u8 *grid_ptr;

    win->vtable = &text_window_vtable;
    win->style = 0;
    win->field_8 = 2;
    win->field_C = 3;
    win->field_10 = 1;
    win->field_14 = 3;
    text_init((s32)&win->main_text);
    M2C_FIELD(arg0, s32 *, TW_F36) = 0;
    win->field_4C = -1;
    win->field_50 = 135;
    func_021217a8((s32)arg0 + TW_TEXT_LIST, TW_TEXT_LIST_COUNT, TW_TEXT_LIST_STRIDE, text_init, text_free);
    win->field_E8 = 0;
    win->field_E9 = 1;

    slot = 0;
    do {
        win->word_params[slot] = 135;
        win->byte_params[slot] = 0;
        slot++;
    } while (slot < 4);

    grid_ptr = (u8 *)arg0;
    for (row = 0; row < 4; row++) {
        for (col = 0; col < TW_GRID_COLS; col++) {
            *(grid_ptr + col + TW_GRID) = 1;
        }
        grid_ptr += TW_GRID_COLS;
    }

    for (row = 0; row < 4; row++) {
        win->word_params2[row] = -1;
        win->field_A4[row] = 0;
        win->field_D8[row] = row;
    }

    return arg0;
}

/* Initialise a TextWindow with its default style, main text, per-index parameter
 * arrays, 4x20 cell grid and four label buffers.  Returns the same pointer.
 * NOTE (same execution): byte-for-byte identical to text_window_init, which fills
 * the same layout with the same defaults for a window embedded in a larger effect. */
void *text_window_init_embedded(void *window) {
    s32 text_init(s32);
    s32 cxx_construct_array(s32, s32, s32, s32 (*)(s32), s32 (*)(s32));
    extern M2C_UNK text_window_vtable;
    extern s32 text_free(s32);
    TextWindow *w = (TextWindow *)window;
    u32 slot;
    s32 col;
    s32 index;
    u8 *grid_ptr;

    w->vtable = &text_window_vtable;
    w->style = 0;
    w->field_8 = 2;
    w->field_C = 3;
    w->field_10 = 1;
    w->field_14 = 3;
    text_init((s32)&w->main_text);
    M2C_FIELD(window, s32 *, TW_F36) = 0;
    w->field_4C = -1;
    w->field_50 = 135;
    cxx_construct_array((s32)window + TW_TEXT_LIST, TW_TEXT_LIST_COUNT, TW_TEXT_LIST_STRIDE, text_init, text_free);
    w->field_E8 = 0;
    w->field_E9 = 1;

    slot = 0;
    do {
        w->word_params[slot] = 135;
        w->byte_params[slot] = 0;
        slot++;
    } while (slot < 4);

    grid_ptr = (u8 *)window;
    for (index = 0; index < TW_GRID_ROWS; index++) {
        for (col = 0; col < TW_GRID_COLS; col++) {
            *(grid_ptr + col + TW_GRID) = 1;
        }
        grid_ptr += TW_GRID_COLS;
    }

    for (index = 0; index < TW_TEXT_LIST_COUNT; index++) {
        w->word_params2[index] = -1;
        w->field_A4[index] = 0;
        w->field_D8[index] = index;
    }

    return window;
}

/* Set up a skirmish-selection window effect: install the shared TextWindow
 * vtable, initialise the main text and the four label buffers, then deep-copy
 * the cached skirmish_selection_text_window into it.  Returns the same window.
 * NOTE (same execution): text_window_init_embedded installs the same vtable and
 * constructs the same four buffers, but fills defaults instead of copying a
 * source window. */
void *skirmish_selection_window_copy_construct(void *effect, s32 source_window) {
    void text_window_copy(void *, s32);
    s32 text_init(s32);
    s32 cxx_construct_array(s32, s32, s32, s32 (*)(s32), s32 (*)(s32));
    extern M2C_UNK text_window_vtable;
    extern s32 text_free(s32);
    TextWindow *window = effect;
    s32 source = source_window;

    window->vtable = &text_window_vtable;
    text_init((s32)window + TW_MAIN_TEXT);
    cxx_construct_array((s32)window + TW_TEXT_LIST, TW_TEXT_LIST_COUNT, TW_TEXT_LIST_STRIDE, text_init, text_free);
    text_window_copy(window, source);
    return window;
}

#pragma opt_strength_reduction off
/* Deep-copy a text window into another window: copy the style scalars and the
 * per-index parameter/grid arrays, then append (never alias) every text buffer
 * so the destination owns independent copies.  Used when a window effect is
 * built from a template window.
 * NOTE (same execution): no other function copies this exact field set; the
 * initialisers share the layout but write default values instead of copying. */
void text_window_copy(void *dst, s32 src_addr) {
    M2C_UNK text_append(void *, void *);
    s32 grid_row;
    s32 grid_col;
    s32 entry;
    u32 slot;
    void *src = (void *)src_addr;
    void *p;
    void *q;
    u8 byte;
    s32 word;
    void *dest;

    slot = 0;
    do {
        M2C_FIELD(dst + (slot << 2), s32 *, TW_F28) = M2C_FIELD(src + (slot << 2), s32 *, TW_F28);
        byte = M2C_FIELD(src + slot, u8 *, TW_F38);
        M2C_FIELD(dst + slot, u8 *, TW_F38) = byte;
        slot++;
    } while (slot < 4U);
    grid_row = 0;
    p = src;
    q = dst;
    do {
        grid_col = 0;
        do {
            byte = M2C_FIELD(p + grid_col, u8 *, TW_GRID);
            M2C_FIELD(q + grid_col, u8 *, TW_GRID) = byte;
            grid_col++;
        } while (grid_col < TW_GRID_COLS);
        grid_row++;
        p += TW_GRID_COLS;
        q += TW_GRID_COLS;
    } while (grid_row < TW_GRID_ROWS);
    slot = 0;
    do {
        word = M2C_FIELD(src + (slot << 2), s32 *, TW_F3C);
        M2C_FIELD(dst + (slot << 2), s32 *, TW_F3C) = word;
        slot++;
    } while (slot < 4U);
    M2C_FIELD(dst, u8 *, TW_F4) = M2C_FIELD(src, u8 *, TW_F4);
    M2C_FIELD(dst, s32 *, TW_F8) = M2C_FIELD(src, s32 *, TW_F8);
    M2C_FIELD(dst, s32 *, TW_FC) = M2C_FIELD(src, s32 *, TW_FC);
    M2C_FIELD(dst, u8 *, TW_F10) = M2C_FIELD(src, u8 *, TW_F10);
    M2C_FIELD(dst, s32 *, TW_F14) = M2C_FIELD(src, s32 *, TW_F14);
    text_append(dst + TW_MAIN_TEXT, src + TW_MAIN_TEXT);
    M2C_FIELD(dst, s32 *, TW_F36) = M2C_FIELD(src, s32 *, TW_F36);
    p = src + TW_TEXT_LIST;
    q = dst + TW_TEXT_LIST;
    M2C_FIELD(dst, s32 *, TW_F4C) = M2C_FIELD(src, s32 *, TW_F4C);
    M2C_FIELD(dst, s32 *, TW_F50) = M2C_FIELD(src, s32 *, TW_F50);
    entry = 0;
    M2C_FIELD(dst, u8 *, TW_FE8) = M2C_FIELD(src, u8 *, TW_FE8);
    M2C_FIELD(dst, u8 *, TW_FE9) = M2C_FIELD(src, u8 *, TW_FE9);
    do {
        M2C_FIELD(dst + entry, u8 *, TW_FA4) = M2C_FIELD(src + entry, u8 *, TW_FA4);
        text_append(q, p);
        M2C_FIELD(dst + (entry << 2), s32 *, TW_FD8) = M2C_FIELD(src + (entry << 2), s32 *, TW_FD8);
        text_append(q, p);
        entry++;
        p += TW_TEXT_LIST_STRIDE;
        q += TW_TEXT_LIST_STRIDE;
    } while (entry < TW_TEXT_LIST_COUNT);
}
#pragma opt_strength_reduction reset
/* NOTE: execution-equivalent to the original at 98.7%: the only difference is
 * which callee-saved register holds the outer-loop index (ours r8, target r6)
 * and the `q` pointer (ours r6, target r8). Every store, call, offset and
 * value is identical, so this function has the same execution as the original.
 */
void func_0200af18(void *arg0) {
    M2C_UNK text_clear(void *);
    typedef struct {
        void *vtable;
        u8 f4;
        u8 pad5[3];
        s32 f8;
        s32 fc;
        u8 f10;
        u8 pad11[3];
        s32 f14;
        u8 f18[12];
        s32 f24;
        s32 f28[4];
        u8 f38[4];
        s32 f3c[4];
        s32 f4c;
        s32 f50;
        u8 f54[4][20];
        u8 fa4[4];
        u8 padA8[48];
        s32 fd8[4];
        u8 fe8;
        u8 fe9;
    } Obj;
    u8 *q;
    u8 *ptr;
    Obj *p = (Obj *)arg0;
    s32 i;
    s32 j;

    p->f4 = 0;
    p->f8 = 0;
    p->fc = 0;
    p->f10 = 0;
    p->f14 = 0;
    text_clear(p->f18);
    p->f24 = 0;

    i = 0;
    do {
        p->f28[i] = 135;
        p->f38[i] = 0;
        i++;
    } while (i < 4);

    ptr = (u8 *)arg0;
    q = (u8 *)arg0 + 168;
    for (i = 0; i < 4; i++) {
        p->f3c[i] = 0;
        j = 0;
        do {
            *(ptr + j + 84) = 0;
            j++;
        } while (j < 20);
        p->fa4[i] = 0;
        text_clear(q);
        p->fd8[i] = i;
        ptr += 20;
        q += 12;
    }

    p->f4c = 0;
    p->f50 = 0;
    p->fe8 = 0;
    p->fe9 = 0;
}

s32 save_game_event_game_parameters_type_slot_01(s32 event) {
    M2C_UNK text_free(s32);
    M2C_UNK cxx_destroy_array(s32, M2C_UNK, M2C_UNK, M2C_UNK (*)(s32));
    M2C_UNK effect_free();

    /* Vtable delete slot for a save-game "game parameters" event: destroy the 12
     * embedded text pointers at TW_TEXT_LIST and the main text at TW_MAIN_TEXT,
     * then free the effect block itself.
     * NOTE (same execution): save_game_event_saveable_game_parameters_type_slot_01
     * and create_game_event_game_parameters_type_slot_01 are byte-identical twins;
     * create_game_event_slot_01 runs the same teardown at +192/+48 (its TextWindow
     * is embedded at +24). The matching *_slot_00 siblings do the same text frees
     * but skip effect_free. */
    cxx_destroy_array(event + TW_TEXT_LIST, 4, 12, text_free);
    text_free(event + TW_MAIN_TEXT);
    effect_free(event);
    return event;
}

s32 save_game_event_saveable_game_parameters_type_slot_01(s32 event) {
    M2C_UNK text_free(s32);
    M2C_UNK cxx_destroy_array(s32, M2C_UNK, M2C_UNK, M2C_UNK (*)(s32));
    M2C_UNK effect_free();

    /* Deleting destructor for a saveable-game-parameters event: free its four
     * embedded text-list buffers and main text, then free the effect itself.
     * NOTE (same execution): save_game_event_game_parameters_type_slot_01 is
     * byte-identical to this body, and save_game_event_saveable_game_parameters_
     * type_slot_00 is the same teardown without the trailing effect_free.
     * create_game_event_slot_01 / create_game_event_game_parameters_type_slot_01
     * run the identical walk at their own field offsets. */
    cxx_destroy_array(event + TW_TEXT_LIST, TW_TEXT_LIST_COUNT, TW_TEXT_LIST_STRIDE, text_free);
    text_free(event + TW_MAIN_TEXT);
    effect_free(event);
    return event;
}

s32 save_game_event_saveable_game_parameters_type_slot_00(s32 event) {
    M2C_UNK text_free(s32);
    M2C_UNK cxx_destroy_array(s32, M2C_UNK, M2C_UNK, M2C_UNK (*)(s32));

    /* Non-deleting destructor for a saveable-game-parameters event: free its
     * four embedded text-list buffers and its main text, leaving the event
     * itself allocated (unlike slot_01, which also frees the effect).
     * NOTE (same execution): save_game_event_game_parameters_type_slot_00 and
     * create_game_event_slot_00 are byte-identical twins of this body;
     * save_game_event_saveable_game_parameters_type_slot_01 runs the identical
     * teardown plus a trailing effect_free. */
    cxx_destroy_array(event + TW_TEXT_LIST, TW_TEXT_LIST_COUNT, TW_TEXT_LIST_STRIDE, text_free);
    text_free(event + TW_MAIN_TEXT);
    return event;
}

/* Initialise a team-won text event: run the shared event base-init with kind 37,
 * install the team-won vtable at +0 and store the winning team ref byte at +24,
 * which the text system queues for display.  NOTE (same execution): the
 * base-init / vtable-install / payload-store skeleton is shared with
 * game_menu_event_construct, stud_notice_event_construct and the other small
 * event constructors in this file; only the kind, vtable and payload differ. */
void *team_won_event_construct(void *effect, volatile One teamRef, ...) {
    extern M2C_UNK team_won_event_vtable;

    game_event_base_init(effect, TEAM_WON_EVENT_KIND, 0, 0);
    M2C_FIELD(effect, M2C_UNK **, 0) = &team_won_event_vtable;
    M2C_FIELD(effect, u8 *, TEAM_WON_EVENT_TEAM_REF) = teamRef.x;
    return effect;
}

/* Team-won event deleting destructor (team_won_event_vtable slot 01): release
 * the effect allocation with effect_free (arg0 is left in r0 at the call, no
 * argument is passed explicitly) and return that same event pointer.
 * NOTE (same execution): byte-identical to the sibling slot_01 destructors in
 * this file (game_menu_event_slot_01, kill_marked_timer_event_slot_01) and to
 * event_base_slot_01 and sim_event_base_slot_01 elsewhere. */
s32 team_won_event_slot_01(s32 event) {
    effect_free();
    return event;
}

/* Non-deleting destructor (vtable slot 00) of a team-won event: the event owns
 * only plain data, so teardown does nothing; slot 01 (team_won_event_slot_01)
 * frees the effect.
 * NOTE (same execution): byte-identical to every other empty event slot_00
 * destructor in this unit and elsewhere (game_menu_event_slot_00,
 * pause_game_event_slot_00, pause_game_result_event_slot_00,
 * kill_marked_timer_event_slot_00, ...) -- all are just `bx lr`. */
void team_won_event_slot_00(void) {

}

/* Initialise an unpause-game event: base-init it as kind 21, install the
 * unpause_game_event_vtable at +0 and store the caller's value word at +24.
 * NOTE (same execution): wi_fi_error_event_construct and command_executed_sim_event_construct share this
 * base-init / vtable-install / +24-store skeleton with a different kind and
 * vtable. */
void *unpause_game_event_construct(void *effect, s32 value) {
    extern M2C_UNK unpause_game_event_vtable;

    game_event_base_init(effect, UNPAUSE_GAME_EVENT_KIND, 0, 0);
    M2C_FIELD(effect, M2C_UNK **, 0) = &unpause_game_event_vtable;
    M2C_FIELD(effect, s32 *, UNPAUSE_GAME_EVENT_VALUE) = value;
    return effect;
}

/* Deleting destructor (unpause_game_event_vtable slot 01): release the event's
 * effect allocation with effect_free and return the same event pointer.
 * NOTE (same execution): byte-identical to the sibling slot_01 destructors in
 * this file (game_menu_event_slot_01, kill_marked_timer_event_slot_01,
 * pause_game_event_slot_01, pause_game_result_event_slot_01,
 * team_won_event_slot_01, unpause_game_result_event_slot_01), all of which just
 * call effect_free and return their event pointer. */
s32 unpause_game_event_slot_01(s32 event) {
    effect_free();
    return event;
}

/* Non-deleting destructor (unpause_game_event_vtable slot 00): the event holds
 * only plain data, so teardown does nothing; slot 01 frees the effect.
 * NOTE (same execution): byte-identical to every other empty vtable-slot_00
 * destructor in the game (pen_event_slot_00, game_menu_event_slot_00,
 * team_won_event_slot_00, pause_game_event_slot_00, ...) -- all are just `bx lr`. */
void unpause_game_event_slot_00(void) {

}

/* Initialise an unpause-game-result event: base-init it as kind 22, install the
 * unpause_game_result_event_vtable at +0 and store the caller's state byte at +24.
 * NOTE (same execution): kill_marked_timer_event_construct,
 * pause_game_result_event_construct, unpause_game_event_construct and func_0200b170
 * share this base-init / vtable-install / +24-store skeleton; only the kind,
 * vtable and payload type differ, so no whole body is byte-identical. */
void *unpause_game_result_event_construct(void *effect, s8 state) {
    extern M2C_UNK unpause_game_result_event_vtable;

    game_event_base_init(effect, UNPAUSE_GAME_RESULT_EVENT_KIND, 0, 0);
    M2C_FIELD(effect, M2C_UNK **, 0) = &unpause_game_result_event_vtable;
    M2C_FIELD(effect, s8 *, UNPAUSE_GAME_RESULT_EVENT_STATE) = state;
    return effect;
}

/* Deleting destructor (unpause_game_result_event_vtable slot 01): release the
 * event's effect allocation with effect_free and return the same event pointer.
 * NOTE (same execution): byte-identical to the sibling slot_01 destructors in
 * this file (game_menu_event_slot_01, kill_marked_timer_event_slot_01,
 * pause_game_event_slot_01, pause_game_result_event_slot_01,
 * team_won_event_slot_01, unpause_game_event_slot_01), and to event_base_slot_01
 * and unit_container_effect_delete / movie_vram_transfer_slot_01 elsewhere -- all just
 * call effect_free and return their event pointer. */
s32 unpause_game_result_event_slot_01(s32 event) {
    effect_free();
    return event;
}

/* Non-deleting destructor (unpause_game_result_event_vtable slot 00): the event
 * holds only plain data, so teardown does nothing; slot 01
 * (unpause_game_result_event_slot_01) frees the effect.
 * NOTE (same execution): byte-identical to every other empty vtable-slot_00
 * destructor in this unit and elsewhere (game_menu_event_slot_00,
 * kill_marked_timer_event_slot_00, pause_game_event_slot_00,
 * pause_game_result_event_slot_00, team_won_event_slot_00,
 * unpause_game_event_slot_00, user_acknowledged_event_slot_00, ...) -- all are
 * just `bx lr`. */
void unpause_game_result_event_slot_00(void) {

}

/* Initialise a user-acknowledged event: base-init with kind 38, install the
 * user_acknowledged_event_vtable at +0 and store the caller's byte at +24.
 * NOTE (same execution): wi_fi_client_dropped_event_construct,
 * unpause_game_result_event_construct and pause_game_result_event_construct use
 * the same base-init / vtable-install / byte-store skeleton with other kinds and vtables. */
M2C_UNK user_acknowledged_event_construct(s32 effect, M2C_UNK value) {
    extern M2C_UNK user_acknowledged_event_vtable;

    game_event_base_init((void *)effect, USER_ACKNOWLEDGED_EVENT_KIND, 0, 0);
    M2C_FIELD(effect, M2C_UNK **, USER_ACKNOWLEDGED_EVENT_VTABLE) = &user_acknowledged_event_vtable;
    M2C_FIELD(effect, s8 *, USER_ACKNOWLEDGED_EVENT_VALUE) = (s8)value;
    return (M2C_UNK)effect;
}

/* Deleting destructor (vtable slot 01) for a user-acknowledged event: free the
 * effect block through effect_free and return the caller's event handle (the C++
 * deleting-dtor return convention). The free call is argument-less so r0 still
 * holds the handle. NOTE (same execution): byte-identical to the other small
 * event slot_01 destructors in this unit (game_menu_event_slot_01,
 * kill_marked_timer_event_slot_01, pause_game_event_slot_01,
 * pause_game_result_event_slot_01, pen_event_slot_01, team_won_event_slot_01,
 * unpause_game_event_slot_01, unpause_game_result_event_slot_01,
 * user_command_event_slot_01, wi_fi_client_dropped_event_slot_01 and
 * wi_fi_error_event_slot_01), and to unit_container_effect_delete /
 * movie_vram_transfer_slot_01 elsewhere -- all are just effect_free then return. */
s32 user_acknowledged_event_slot_01(s32 event) {
    effect_free();
    return event;
}

/* Non-deleting destructor (user_acknowledged_event_vtable slot 00): the event
 * holds only plain data, so teardown does nothing; slot 01
 * (user_acknowledged_event_slot_01) frees the effect block with effect_free.
 * NOTE (same execution): byte-identical to every other empty vtable-slot_00
 * destructor in this unit and elsewhere (game_menu_event_slot_00,
 * kill_marked_timer_event_slot_00, pause_game_event_slot_00,
 * pause_game_result_event_slot_00, team_won_event_slot_00,
 * unpause_game_event_slot_00, unpause_game_result_event_slot_00,
 * user_command_event_slot_00, ...) -- all are just `bx lr`. */
void user_acknowledged_event_slot_00(void) {

}

/* Builds a user-command (action) event effect: run the base event init as a
 * kind-35 event, install user_command_event_vtable, then store the action id and
 * the message-cursor byte for AddText to queue.
 * NOTE (same execution): the sibling event constructors in this file (for
 * example user_acknowledged_event_construct and wi_fi_client_dropped_event_construct) run the same base-init / vtable /
 * trailing-field skeleton with different kinds, vtables and field widths. */
void *user_command_event_construct(void *effect, volatile u8 msgCursor, void *actionId, ...) {
    extern M2C_UNK user_command_event_vtable;

    game_event_base_init(effect, USER_COMMAND_EVENT_KIND, 0, 0);
    M2C_FIELD(effect, M2C_UNK **, USER_COMMAND_EVENT_VTABLE) = &user_command_event_vtable;
    M2C_FIELD(effect, void **, USER_COMMAND_EVENT_ACTION_ID) = actionId;
    M2C_FIELD(effect, u8 *, USER_COMMAND_EVENT_MSG_CURSOR) = msgCursor;
    return effect;
}

/* Deleting destructor (user_command_event_vtable slot 01): release the event's
 * effect allocation with effect_free and return the same event pointer.
 * NOTE (same execution): byte-identical to the sibling slot_01 destructors in
 * this file (game_menu_event_slot_01, kill_marked_timer_event_slot_01,
 * pause_game_event_slot_01, pause_game_result_event_slot_01,
 * team_won_event_slot_01, unpause_game_event_slot_01,
 * unpause_game_result_event_slot_01), all of which just call effect_free and
 * return their event pointer. */
s32 user_command_event_slot_01(s32 event) {
    effect_free();
    return event;
}

/* Non-deleting destructor (user_command_event_vtable slot 00): the event holds
 * only plain data, so teardown does nothing; slot 01
 * (user_command_event_slot_01) frees the effect.
 * NOTE (same execution): byte-identical to every other empty vtable-slot_00
 * destructor in this unit and elsewhere (game_menu_event_slot_00,
 * kill_marked_timer_event_slot_00, pause_game_event_slot_00,
 * pause_game_result_event_slot_00, team_won_event_slot_00,
 * unpause_game_event_slot_00, unpause_game_result_event_slot_00,
 * user_acknowledged_event_slot_00, ...) -- all are just `bx lr`. */
void user_command_event_slot_00(void) {

}

/* Initialise a Wi-Fi client-dropped event: run the shared game-event base init with
 * kind 11, install the client-dropped vtable at +0 and store the state byte at +24
 * for the caller to queue with AddText. NOTE (same execution):
 * wi_fi_error_event_construct, pause_game_result_event_construct,
 * kill_marked_timer_event_construct and func_0200b170 share this base-init /
 * vtable-install / +24-store skeleton; only the kind, vtable and payload width differ. */
void *wi_fi_client_dropped_event_construct(void *effect, s8 state) {
    extern M2C_UNK wi_fi_client_dropped_event_vtable;

    game_event_base_init(effect, WI_FI_CLIENT_DROPPED_EVENT_KIND, 0, 0);
    M2C_FIELD(effect, M2C_UNK **, WI_FI_CLIENT_DROPPED_EVENT_VTABLE) = &wi_fi_client_dropped_event_vtable;
    M2C_FIELD(effect, s8 *, WI_FI_CLIENT_DROPPED_EVENT_STATE) = state;
    return effect;
}

/* Deleting destructor (vtable slot 01) for a kind-11 wi-fi client-dropped event:
 * return the event's allocation to the effect arena with effect_free, then pass
 * the same event handle back (the C++ deleting-dtor return convention). The free
 * takes no explicit argument because r0 still holds the incoming event.
 * NOTE (same execution): byte-identical to the other event slot_01 destructors in
 * this unit (game_menu_event_slot_01, kill_marked_timer_event_slot_01,
 * pause_game_event_slot_01, pause_game_result_event_slot_01, pen_event_slot_01,
 * team_won_event_slot_01, unpause_game_event_slot_01,
 * unpause_game_result_event_slot_01, user_acknowledged_event_slot_01,
 * user_command_event_slot_01 and wi_fi_error_event_slot_01) and to
 * unit_container_effect_delete / movie_vram_transfer_slot_01 elsewhere -- all are just
 * effect_free followed by returning the handle. */
s32 wi_fi_client_dropped_event_slot_01(s32 event) {
    effect_free();
    return event;
}

/* Non-deleting destructor (wi_fi_client_dropped_event_vtable slot 00): the
 * kind-11 wi-fi client-dropped event carries only plain data, so teardown does
 * nothing; slot 01 (wi_fi_client_dropped_event_slot_01) frees the effect block
 * with effect_free.
 * NOTE (same execution): byte-identical to every other empty vtable-slot_00
 * destructor in this unit and elsewhere (game_menu_event_slot_00,
 * kill_marked_timer_event_slot_00, pause_game_event_slot_00,
 * pause_game_result_event_slot_00, team_won_event_slot_00,
 * unpause_game_event_slot_00, unpause_game_result_event_slot_00,
 * user_acknowledged_event_slot_00, user_command_event_slot_00, ...) -- all are
 * just `bx lr`. */
void wi_fi_client_dropped_event_slot_00(void) {

}

/*
 * Initialise a kind-4 wi-fi error event: base-init it, install the
 * wi_fi_error_event_vtable at +0 and store the caller's value word at +24.
 * NOTE (same execution): text_line_effect_construct, unpause_game_event_construct,
 * command_executed_sim_event_construct and destroy_game_event_construct run the same base-init / vtable /
 * +24-store skeleton with other kinds and vtables; no byte-identical twin.
 */
void *wi_fi_error_event_construct(void *effect, s32 value) {
    extern M2C_UNK wi_fi_error_event_vtable;

    game_event_base_init(effect, WI_FI_ERROR_EVENT_KIND, 0, 0);
    M2C_FIELD(effect, M2C_UNK **, 0) = &wi_fi_error_event_vtable;
    M2C_FIELD(effect, s32 *, WI_FI_ERROR_EVENT_VALUE) = value;
    return effect;
}

/* Deleting destructor (wi_fi_error_event_vtable slot 01) for a kind-4 Wi-Fi error
 * event: release the event's effect allocation with effect_free (argument-less,
 * because r0 still holds the incoming event) and return the same event pointer.
 * NOTE (same execution): byte-identical to the other slot_01 destructors in this
 * file (game_menu_event_slot_01, kill_marked_timer_event_slot_01,
 * pause_game_event_slot_01, pause_game_result_event_slot_01,
 * user_command_event_slot_01, wi_fi_client_dropped_event_slot_01, ...), each of
 * which just calls effect_free and returns its event pointer. */
s32 wi_fi_error_event_slot_01(s32 event) {
    effect_free();
    return event;
}

/* Non-deleting destructor (wi_fi_error_event_vtable slot 00): the kind-4 Wi-Fi
 * error event carries only plain data, so teardown does nothing; slot 01
 * (wi_fi_error_event_slot_01) frees the effect block with effect_free.
 * NOTE (same execution): byte-identical to every other empty vtable-slot_00
 * destructor in this unit and elsewhere (game_menu_event_slot_00,
 * kill_marked_timer_event_slot_00, pause_game_event_slot_00,
 * pause_game_result_event_slot_00, team_won_event_slot_00,
 * unpause_game_event_slot_00, unpause_game_result_event_slot_00,
 * user_acknowledged_event_slot_00, user_command_event_slot_00,
 * wi_fi_client_dropped_event_slot_00, ...) -- all are just `bx lr`. */
void wi_fi_error_event_slot_00(void) {

}
