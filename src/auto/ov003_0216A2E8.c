/* 3 functions from 0x0216A2E0 to 0x0216A454 (ov003), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
struct Cls003Event {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7(s32);
};
#pragma cplusplus off

void ov003_overlay_entry(void *, s32);

void user_map_apply_floor_events(void *, s32);
s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
void scripting_macros_set_squad_ai_state_flag61(s32, s32);
void field_view_marker_effects_create_for_slot(s32, s32);
void spawn_puzzle_targets(s32);
void script_show_team_won_message(void);
void script_queue_effect_for_unrelated_team(void);
void script_set_team_state_flag_a(s32, s32);
void script_enemy_teams(s32, s32);
void script_sprite_add(void *, s32, s32);
void scripting_macros_set_team_dir_effect_value(s32, s32);
void schedule_script_event(void *, s32, s32, s32, s32, s32);
void clear_game_flag_thunk(s32);
void show_message(s32, void *, s32);
void make_board_pos(void *, s32, s32);
extern void *g_script_sprite_manager;
extern void *g_script_event_queue;

#pragma thumb on

/* Overlay event dispatcher; byte-identical to the target. The C++ virtual call
   for case 135 is required to give arg0 the target's r6 register home. */
#pragma cplusplus on
/* Handle one event of overlay 003's puzzle scene: set up the HUD/timers, spawn the
 * introduction sprites, show the prompt and result messages, then tear the scene
 * down. The trailing call forwards the event to the board overlay. The C++ virtual
 * call in the target-cleared case is required for arg0's register home. Same dispatch
 * skeleton execution as the other ovNNN_event_dispatch siblings at 0x0216a2e8; only
 * the case bodies differ. */
extern "C" void ov003_event_dispatch(void *context, s32 eventId) {
    u8 promptPos[8]; u8 resultPos[8]; void *spriteManager;
    switch (eventId) {
    case OV003_EVT_INIT:
        scripting_macros_set_team_dir_effect_value(0, 1000); script_set_team_state_flag_a(1, 1); scripting_macros_set_squad_ai_state_flag61(1, 0); script_enemy_teams(0, 2);
        clear_game_flag_thunk(14); clear_game_flag_thunk(15); clear_game_flag_thunk(16); clear_game_flag_thunk(17); clear_game_flag_thunk(18);
        break;
    case OV003_EVT_SPAWN_SPRITES:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(135, OV003_MSG_PROMPT, 11, 20), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(134, OV003_MSG_PROMPT, 12, 20), 1);
        spawn_puzzle_targets(11);
        schedule_script_event(g_script_event_queue, OV003_EVT_SHOW_PROMPT, 2000, 0, 0, 0);
        break;
    case OV003_EVT_TEARDOWN:
        script_queue_effect_for_unrelated_team();
        break;
    case OV003_EVT_SHOW_PROMPT:
        make_board_pos(promptPos, 0, 0);
        show_message(OV003_MSG_PROMPT, promptPos, 4000);
        break;
    case OV003_EVT_IDLE_B:
    case OV003_EVT_IDLE_A:
        break;
    case OV003_EVT_TARGET_CLEARED:
        ((Cls003Event *)context)->f7(2);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(133, OV003_MSG_RESULT, 9, 20), 0);
        spawn_puzzle_targets(9);
        field_view_marker_effects_create_for_slot(9, 4);
        make_board_pos(resultPos, 0, 0);
        show_message(OV003_MSG_RESULT, resultPos, 4000);
        break;
    case OV003_EVT_SHOW_TEXT:
        script_show_team_won_message();
        break;
    case OV003_EVT_TEARDOWN_LATE:
        script_queue_effect_for_unrelated_team();
        break;
    }
    user_map_apply_floor_events(context, eventId);
}
#pragma cplusplus off
/* Same execution as the other ovNNN overlay entry-point registration stubs
 * (func_ov088_0216a494, func_ov089_0216a484, func_ov090_0216a4ec, ...): each
 * publishes its overlay's entry trampoline via overlay_entry_point_set. */
void ov003_register_entry_point(void) {
    overlay_entry_point_set(&ov003_overlay_entry);
}
