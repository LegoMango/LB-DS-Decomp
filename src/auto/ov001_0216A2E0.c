/* 3 functions from 0x0216A2E0 to 0x0216A494 (ov001), found by ds-decomp. */
/* Overlay 001 scene setup and event dispatcher: creates the battle sprites and plays the scripted sound/animation cues. */
#include "common.h"

extern void func_ov001_0216a2e8(void *, s32);

#pragma thumb on
/* Overlay 001's entry-point trampoline: forwards each event to the overlay's
 * event dispatcher, func_ov001_0216a2e8, keeping the owner and event id.
 * Same execution in every overlay: the ovNNN entry trampoline just tail-calls
 * its own ovNNN_event_dispatch. */
void ov001_entry_point(void *owner, s32 eventId) {
    func_ov001_0216a2e8(owner, eventId);
}

void user_map_apply_floor_events(void *, s32);
s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
s32 retrieve_marked_units_objective_descriptor(s32, s32, s32, s32);
s32 trigger_area_objective_descriptor(s32, s32, s32);
void scripting_macros_set_squad_ai_state_flag61(s32, s32);
void field_view_marker_effects_create_for_slot(s32, s32);
void field_view_marker_effects_remove_for_slot(s32, s32);
void spawn_puzzle_targets(s32);
void clear_puzzle_targets(s32);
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

#pragma cplusplus on
struct Ov001Class {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(s32);
};
#pragma cplusplus reset

#pragma cplusplus on
/* Likely name: ov001_event_dispatch
 * Overlay 001 puzzle dispatcher: sets up the HUD/panels (INIT), spawns the
 * primary/target sprites and schedules the idle cue, shows board-positioned
 * messages, advances the owner through its virtual method, hides the cleared
 * sprites and tears the scene down. Always forwards the event to the base
 * handler. NOTE (same execution): the dispatch skeleton at 0x0216A2E8 is shared
 * with the other ovNNN_event_dispatch siblings; only the case bodies differ. */
extern "C" void func_ov001_0216a2e8(void *owner, s32 eventId) {
    u8 primaryPos[8];
    u8 puzzlePos[8];
    void *spriteManager;
    switch(eventId) {
    case OV001_EVT_INIT:
        scripting_macros_set_team_dir_effect_value(0, 1000);
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        script_enemy_teams(0, 2);
        script_enemy_teams(2, 0);
        break;
    case OV001_EVT_SPAWN_PRIMARY:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(133, 2679, 9, 20), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(137, 0, 12, 20), 1);
        field_view_marker_effects_create_for_slot(10, 2);
        spawn_puzzle_targets(9);
        schedule_script_event(g_script_event_queue, 132, 2000, 0, 0, 0);
        break;
    case OV001_EVT_IDLE:
        make_board_pos(primaryPos, 0, 0);
        show_message(2679, primaryPos, 4000);
        break;
    case OV001_EVT_ADVANCE_OWNER:
        ((Ov001Class *)owner)->v7(2);
        break;
    case OV001_EVT_START_PUZZLE:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, retrieve_marked_units_objective_descriptor(134, 2682, 11, 4), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(135, 2682, 4), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(136, 0, 11, 20), 1);
        spawn_puzzle_targets(12);
        spawn_puzzle_targets(11);
        field_view_marker_effects_remove_for_slot(10, 2);
        make_board_pos(puzzlePos, 0, 0);
        show_message(2682, puzzlePos, 4000);
        break;
    case OV001_EVT_HIDE_SPRITES_A:
        script_queue_effect_for_unrelated_team();
        break;
    case OV001_EVT_HIDE_SPRITES_B:
        script_queue_effect_for_unrelated_team();
        break;
    case OV001_EVT_TEARDOWN:
        clear_puzzle_targets(12);
        clear_puzzle_targets(11);
        script_show_team_won_message();
        break;
    }
    user_map_apply_floor_events(owner, eventId);
}
#pragma cplusplus reset
/* Register overlay 001's entry-point trampoline (ov001_entry_point) with
 * overlay_entry_point_set so overlay_entry_dispatch routes events to it.
 * NOTE (same execution): every other overlay installs its entry point the same
 * way (e.g. func_ov090_0216a4ec, func_ov089_0216a484, func_ov088_0216a494). */
void ov001_register_entry_point(void) {
    overlay_entry_point_set(&ov001_entry_point);
}
