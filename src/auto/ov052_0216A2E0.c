/* 3 functions from 0x0216A2E0 to 0x0216A464 (ov052), found by ds-decomp. */
/* Overlay 052 event dispatcher: spawns sprites in g_script_sprite_manager and plays sound cues
   through g_script_event_queue in a short scripted sequence. */
#include "common.h"
void ov052_event_dispatch(void *, s32);

/* Overlay 052 entry point: the trampoline that forwards to ov052_event_dispatch. */
#define ov052_entry_point func_ov052_0216a2e0

#pragma thumb on
/* Overlay 052's entry trampoline: forwards every event (context, eventId) straight
 * to ov052_event_dispatch. Same execution as every other ovNNN overlay's entry
 * trampoline (ov000_overlay_entry, ov010_entry_point, ...): just a tail-forward. */
void ov052_entry_point(void *context, s32 eventId) {
    void ov052_event_dispatch(void *, s32);
    ov052_event_dispatch(context, eventId);
}
/* Overlay 052 event dispatcher: event 0 shows HUD element 11 and starts timers,
 * 1 spawns the two introduction sprites and schedules text cue 132, 132/133 show
 * texts 1359/999, 135 spawns sprite 137 with text 1368 and the puzzle targets,
 * and 136/137 play the cleanup cues. The trailing call forwards the event to the
 * board overlay. Same event-dispatch execution as the sibling dispatchers at
 * 0x0216a2e8 (ov021_event_dispatch, ov033_event_dispatch, ov034_event_dispatch),
 * which share the switch-then-forward shape; only the ids and case bodies differ. */
void ov052_event_dispatch(void *context, s32 eventId) {
    void user_map_apply_floor_events(void *, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 collect_marked_items_objective_descriptor(s32, s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    void script_set_team_state_flag_a(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_sprite_add(void *, s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void clear_game_flag_thunk(s32);
    void field_view_marker_effects_create_for_slot(s32, s32);
    void spawn_puzzle_targets(s32);
    void clear_puzzle_targets(s32);
    void script_show_team_won_message(void);
    void script_queue_effect_for_unrelated_team(void);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    u8 introMsgPos[8];
    u8 followupMsgPos[8];
    u8 targetMsgPos[8];
    void *spriteManager;
    switch (eventId) {
    case 0:
        clear_game_flag_thunk(11);
        script_set_team_state_flag_a(1, 1);
        script_set_team_state_flag_a(2, 1);
        script_enemy_teams(1, 2);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_items_objective_descriptor(135, 1359, 10), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(136, 0, 9, 20), 1);
        schedule_script_event(g_script_event_queue, 132, 4500, 0, 0, 0);
        break;
    case 132:
        make_board_pos(introMsgPos, 0, 0);
        show_message(1359, introMsgPos, 4000);
        schedule_script_event(g_script_event_queue, 133, 4500, 0, 0, 0);
        break;
    case 133:
        make_board_pos(followupMsgPos, 0, 0);
        show_message(999, followupMsgPos, 8000);
        break;
    case 134:
        break;
    case 135:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(137, 1368, 2), 0);
        field_view_marker_effects_create_for_slot(11, 8);
        spawn_puzzle_targets(11);
        make_board_pos(targetMsgPos, 0, 0);
        show_message(1368, targetMsgPos, 4000);
        break;
    case 136:
        script_queue_effect_for_unrelated_team();
        break;
    case 137:
        script_set_team_state_flag_a(2, 0);
        clear_puzzle_targets(11);
        script_show_team_won_message();
        break;
    }
    user_map_apply_floor_events(context, eventId);
}

#pragma thumb on
/* Installs overlay 052's entry-point trampoline as the active overlay entry point
 * via overlay_entry_point_set, routing this overlay's events to ov052_event_dispatch.
 * NOTE (same execution): every ovNNN overlay register stub runs the same one-call
 * overlay_entry_point_set sequence; only the entry trampoline passed differs. */
void func_ov052_0216a454(void) {
    overlay_entry_point_set(&ov052_entry_point);
}
