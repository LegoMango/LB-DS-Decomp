/* 3 functions from 0x0216A2E0 to 0x0216A404 (ov015), found by ds-decomp. */
/* Overlay 015 scene setup and event dispatcher for a short scripted encounter. */
#include "common.h"

#pragma thumb on
/* Overlay 015 entry point: tail-calls the overlay's event dispatcher.
 * NOTE (same execution): every overlay entry veneer is the same two
 * instructions, loading its dispatcher's address and branching to it. */
/* Source alias: the build keeps the original symbol name. */
#define ov015_entry_point func_ov015_0216a2e0
void ov015_entry_point(void) {
    void ov015_event_dispatch(void *, s32);
    ((void (*)(void))ov015_event_dispatch)();
}

/* Dispatches overlay 015's scripted-scene events: sets up the HUD (0), spawns the
 * three prompt sprites and puzzle targets (1), shows the prompt (132), clears the
 * item selection (136) or appends the finish text (133); 134 is an idle no-op.
 * Always forwards the event to user_map_apply_floor_events afterwards. NOTE (same execution):
 * this dispatch skeleton is shared with the other ovNNN_event_dispatch siblings
 * (ov014_event_dispatch, ov045_event_dispatch); only the case bodies differ. */
void ov015_event_dispatch(void *context, s32 eventId) {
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
    u8 promptPos[8];
    void *spriteManager;
    switch (eventId) {
    case OV015_EVT_INIT:
        scripting_macros_set_team_dir_effect_value(0, 1500);
        script_set_team_state_flag_a(1, 1);
        script_set_team_state_flag_a(2, 1);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        break;
    case OV015_EVT_SPAWN_SPRITES:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(134, OV015_MSG_PROMPT), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(133, OV015_MSG_PROMPT, 2), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(136, OV015_MSG_PROMPT, 9, 20), 1);
        schedule_script_event(g_script_event_queue, OV015_EVT_SHOW_PROMPT, 2000, 0, 0, 0);
        spawn_puzzle_targets(9);
        field_view_marker_effects_create_for_slot(10, 2);
        spawn_puzzle_targets(10);
        break;
    case OV015_EVT_SHOW_PROMPT:
        make_board_pos(promptPos, 0, 0);
        show_message(OV015_MSG_PROMPT, promptPos, 4000);
        break;
    case OV015_EVT_CLEAR_SELECTION:
        script_queue_effect_for_unrelated_team();
        break;
    case OV015_EVT_APPEND_FINISH_TEXT:
        script_show_team_won_message();
        break;
    case OV015_EVT_IDLE:
        break;
    }
    user_map_apply_floor_events(context, eventId);
}

#pragma thumb on
/* Registers overlay 015's entry-point thunk (the forwarding stub to ov015_event_dispatch)
 * as the active overlay entry point through overlay_entry_point_set. NOTE (same execution):
 * the other ovNNN register veneers (ov001/ov002/ov006/ov007/..._register_entry_point,
 * ov090_0216a4ec, ov089_0216a484, ov088_0216a494, ...) run the same one-call sequence,
 * each passing its own overlay's dispatch thunk. */
void func_ov015_0216a3f4(void) {
    overlay_entry_point_set(&func_ov015_0216a2e0);
}
