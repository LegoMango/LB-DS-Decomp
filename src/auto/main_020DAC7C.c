/* 21 functions from 0x020D9E64 to 0x020DAD5C (main), found by ds-decomp. */
#include "common.h"
#include "obj020a6fe8.h"

/* The deferred skirmish-result callback (skirmish_result_timer_callback) and its
 * helper dismiss_result_marker both operate on the world-view screen: +100 caches
 * the result menu-entry handle, +616 the pending result-marker effect id. */
#define WORLD_VIEW_RESULT_MENU_ENTRY 100
#define WORLD_VIEW_RESULT_MARKER_ID  616

typedef struct {
    u8 bytes[2];
} Func020da890Pair;

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

/* Clears the pending skirmish-result marker on a world-view screen: if its effect
 * id at WORLD_VIEW_RESULT_MARKER_ID is valid, look that effect up, raise
 * EFFECT_FLAG_DONE in its FX_OBJ_FLAGS byte and reset the id to -1.
 * NOTE (same execution): no byte-identical twin is known;
 * draw_box_effect_update_from_unit raises the same EFFECT_FLAG_DONE bit with the
 * same flags expression, but does not clear a screen-side effect id. */
void dismiss_result_marker(screen) void *screen;
{
    void *effect_find_by_id(s32);
    void *effect;
    s32 effectId = M2C_FIELD(screen, s32 *, WORLD_VIEW_RESULT_MARKER_ID);
    if (effectId != -1) {
        effect = effect_find_by_id(effectId);
        if (effect != NULL) {
            u32 flags = M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS);
            M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) = (flags & ~EFFECT_FLAG_DONE) | EFFECT_FLAG_DONE;
        }
        M2C_FIELD(screen, s32 *, WORLD_VIEW_RESULT_MARKER_ID) = -1;
    }
}

/* World-view result timer callback: drop the pending result marker, refresh the
 * message UI when query/debug state is active, then reopen the score-screen menu.
 * NOTE (same execution): the tail is identical to user_pause_menu_query_refresh_callback; this callback
 * adds only the initial dismiss_result_marker call. */
void func_020dacb4(void) {
    void *get_query_state();
    M2C_UNK score_screen_menu_init();
    void dismiss_result_marker();
    M2C_UNK msg_ui_refresh();
    dismiss_result_marker();
    if (M2C_FIELD(get_query_state(), u8 *, QUERY_STATE_ACTIVE) != 0) {
        msg_ui_refresh();
    }
    get_query_state();
    score_screen_menu_init();
}

#pragma cplusplus on
extern "C" void skirmish_result_timer_callback(void *screen) {
    s32 GetTextBuffer(void);
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    void *get_session_faction(void *);
    void *script_info_menu_get_active(void);
    void selection_panel_set_result_cursor(void);
    M2C_UNK show_message(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK make_board_pos(M2C_UNK *, M2C_UNK, M2C_UNK);
    extern M2C_UNK data_0214f19c;
    extern M2C_UNK func_020d99a4;
    M2C_UNK boardPos[2];
    void *faction;
    Object_020a6fe8 *session;

    /* Deferred skirmish-result callback armed by world_view_skirmish_result_event:
     * drop the pending result marker, then - while the skirmish session is still
     * active and its faction entry matches the detail view - lazily create the
     * result menu entry at screen+100, show message 25 at board (0,0) and move the
     * selection panel's cursor to its result position.
     * NOTE (same execution): no byte-identical twin is known; other world-view
     * result handlers share the menu-entry/message tail but not this gating. The
     * cursor call selection_panel_set_result_cursor is the same panel setup as
     * selection_panel_reset_cursor with its byte at +2 and cursor index changed. */
    dismiss_result_marker();
    session = (Object_020a6fe8 *)script_info_menu_get_active();
    if (session != NULL && M2C_FIELD(session, s32 *, 12) == 0) {
        faction = get_session_faction(session);
        if (faction != NULL && M2C_FIELD(faction, s8 *, 8) == 75 && session->method8() == 1 && session->method9() == 1) {
            if (M2C_FIELD(screen, s32 *, WORLD_VIEW_RESULT_MENU_ENTRY) == 0)
                M2C_FIELD(screen, s32 *, WORLD_VIEW_RESULT_MENU_ENTRY) = create_menu_entry(GetTextBuffer(), 38, &func_020d99a4, screen, &data_0214f19c, 2336);
            make_board_pos(boardPos, 0, 0);
            show_message(25, boardPos, -1);
            selection_panel_set_result_cursor();
        }
    }
}
#pragma cplusplus off
