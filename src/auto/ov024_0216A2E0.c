/* 3 functions from 0x0216A2E0 to 0x0216A4BC (ov024), found by ds-decomp. */
/* Overlay 024 scene setup and event dispatcher: configures a multi-panel UI and a single animated scene sprite. */
#include "common.h"

extern void ov024_event_dispatch();

#pragma thumb on
/* Overlay 024 entry point: trampoline that forwards to ov024_event_dispatch.
 * NOTE (same execution): like every overlay's entry trampoline, this just
 * branches into that overlay's event dispatcher; only the target differs
 * between overlays. */
void func_ov024_0216a2e0(void) {
    void ov024_event_dispatch();
    ov024_event_dispatch();
}

/* Overlay 024 event dispatcher: case 0 sets up the HUD and panels, case 1
 * configures the UI, spawns the scene sprites, shows the message and schedules
 * follow-up events; the remaining cases hide/remove sprites or finish the scene.
 * Same execution as the sibling overlay dispatchers (ov059_event_dispatch,
 * ov026_event_dispatch, ov086_event_dispatch): only the case bodies differ. */
void ov024_event_dispatch(void *owner, s32 eventId) {
    void user_map_apply_floor_events(void *, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 protect_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 retrieve_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    void scripting_macros_set_squad_team_color(s32, s32);
    void scripting_macros_set_ai_area_target_for_slot(s32, s32);
    void scripting_macros_set_squad_group_order_flags(s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    void scripting_macros_set_ai_request_count(s32, s32);
    void scripting_macros_set_ai_request_count_direct(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags_alt(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags(s32, s32);
    void spawn_puzzle_targets(s32);
    void script_show_team_won_message(void);
    void script_queue_effect_for_unrelated_team(void);
    void script_set_team_state_flag_a(s32, s32);
    void script_set_team_state_flag_b(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_sprite_add(s32, s32, s32);
    void remove_sprites_by_id(void *, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    u8 boardPos[16];
    void *spriteManager;
    switch (eventId) {
    default:
        if ((u32)(eventId - 133) <= 3U) {
        }
        break;
    case 0:
        script_set_team_state_flag_a(1, 1);
        script_enemy_teams(0, 2);
        script_enemy_teams(2, 0);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        script_set_team_state_flag_b(2, 0);
        scripting_macros_set_team_dir_effect_value(1, 10000);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        break;
    case 1:
        scripting_macros_set_squad_team_color(1, 0);
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_squad_ai_setup_flags_alt(1, 1);
        scripting_macros_set_squad_ai_setup_flags(1, 0);
        scripting_macros_set_ai_request_count(1, 1);
        scripting_macros_set_ai_request_count_direct(1, 2);
        scripting_macros_set_ai_area_target_for_slot(1, 10);
        spriteManager = g_script_sprite_manager;
        script_sprite_add((s32)spriteManager, destroy_marked_units_objective_descriptor(134, 2522, 9, 20), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add((s32)spriteManager, retrieve_marked_units_objective_descriptor(135, 2525, 12, 2), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add((s32)spriteManager, protect_marked_units_objective_descriptor(136, 2525, 12, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add((s32)spriteManager, trigger_area_objective_descriptor(137, 2525, 2), 1);
        spawn_puzzle_targets(12);
        make_board_pos(boardPos + 8, 0, 0);
        show_message(2522, boardPos + 8, 6000);
        schedule_script_event(g_script_event_queue, 133, 6500, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 132:
        break;
    case 133:
        make_board_pos(boardPos, 0, 0);
        show_message(2525, boardPos, 4000);
        break;
    case 134:
        script_queue_effect_for_unrelated_team();
        break;
    case 135:
        spriteManager = g_script_sprite_manager;
        remove_sprites_by_id(spriteManager, 136);
        script_show_team_won_message();
        break;
    case 136:
        script_queue_effect_for_unrelated_team();
        break;
    }
    user_map_apply_floor_events(owner, eventId);
}

#pragma thumb on
/* Registers overlay 024's entry-point thunk with overlay_entry_point_set so
 * overlay event dispatch routes this overlay's events to it.
 * NOTE (same execution): the ovNNN entry-point registration veneers (ov090,
 * ov089, ov088, ov001, ...) all run the same one-call sequence, each passing
 * its own overlay's entry thunk. */
void func_ov024_0216a4ac(void) {
    overlay_entry_point_set(&func_ov024_0216a2e0);
}
