/* 3 functions from 0x0216A2E0 to 0x0216A418 (ov014), found by ds-decomp. */
/* Overlay 014 event dispatcher: a two-stage scene that creates sprites in the OAM
   manager g_script_sprite_manager and plays effects through g_script_event_queue. */
#include "common.h"

#pragma thumb on
/* Overlay 014 entry trampoline: forwards to ov014_event_dispatch.
 * NOTE (same execution): every ovNNN overlay entry trampoline is the same tail-forward
 * to its own overlay's event dispatcher; only the dispatch target differs. */
void func_ov014_0216a2e0(void) {
    void ov014_event_dispatch(void *, s32);
    ((void (*)(void))ov014_event_dispatch)();
}

/* Overlay 014's scripted puzzle event dispatcher. Switches on eventId to set up the
 * HUD/timers, spawn script sprites and a board-positioned message, spawn or clear the
 * puzzle targets and append the finish text; afterwards it always calls the base
 * handler user_map_apply_floor_events. NOTE (same execution): the dispatch skeleton at 0x0216A2E8
 * is shared with the other ovNNN_event_dispatch siblings (ov019_event_dispatch,
 * ov083_event_dispatch); only the case bodies differ. */
void ov014_event_dispatch(void *context, s32 eventId) {
    void user_map_apply_floor_events(void *, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    s32 manual_completion_objective_descriptor(s32, s32);
    void field_view_marker_effects_create_for_slot(s32, s32);
    void spawn_puzzle_targets(s32);
    void script_show_team_won_message(void);
    void script_queue_effect_for_unrelated_team(void);
    void script_set_team_state_flag_a(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_sprite_add(void *, s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    u8 boardPosA[8];
    u8 boardPosB[8];
    void *spriteManager;
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    void clear_game_flag_thunk(s32);
    void clear_puzzle_targets(s32);
    s32 collect_marked_items_objective_descriptor(s32, s32, s32);
    switch (eventId) {
    case OV014_EVT_INIT:
        scripting_macros_set_team_dir_effect_value(0, 2500);
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        clear_game_flag_thunk(11);
        break;
    case OV014_EVT_SPAWN_SPRITES:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_items_objective_descriptor(133, OV014_MSG_PROMPT, 9), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(134, 0, 11, 20), 1);
        schedule_script_event(g_script_event_queue, OV014_EVT_SHOW_PROMPT, OV014_PROMPT_DELAY_MS, 0, 0, 0);
        break;
    case OV014_EVT_SHOW_PROMPT:
        make_board_pos(boardPosA, 0, 0);
        show_message(OV014_MSG_PROMPT, boardPosA, OV014_SHOW_DURATION_MS);
        break;
    case OV014_EVT_START_PUZZLE:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(135, OV014_MSG_FINISH, 2), 0);
        field_view_marker_effects_create_for_slot(10, 6);
        spawn_puzzle_targets(10);
        make_board_pos(boardPosB, 0, 0);
        show_message(OV014_MSG_FINISH, boardPosB, OV014_SHOW_DURATION_MS);
        break;
    case OV014_EVT_CLEAR_SELECTION:
        script_queue_effect_for_unrelated_team();
        break;
    case OV014_EVT_APPEND_FINISH_TEXT:
        clear_puzzle_targets(10);
        script_show_team_won_message();
        break;
    }
    user_map_apply_floor_events(context, eventId);
}

#pragma thumb on
/* Installs overlay 014's entry-point thunk (func_ov014_0216a2e0) as the active overlay
 * entry point via overlay_entry_point_set, so overlay_entry_dispatch routes this
 * overlay's events to ov014_event_dispatch.
 * NOTE (same execution): every other ovNNN register veneer (ov010_register_entry_point,
 * func_ov090_0216a4ec, ...) runs the same one-call sequence with its own thunk. */
void func_ov014_0216a408(void) {
    overlay_entry_point_set(&func_ov014_0216a2e0);
}
