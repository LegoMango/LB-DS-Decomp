/* 3 functions from 0x0216A2E0 to 0x0216A494 (ov089), found by ds-decomp. */
/* Overlay 089 event dispatcher: configures the HUD and plays a timed sprite/text
   sequence around sprite 135 and text 1835. */
#include "common.h"

/* Readability aliases (rename_symbol is blocked by a stale DB entry): the
 * intended names are ov089_overlay_register / ov089_overlay_entry. */
#define ov089_overlay_register func_ov089_0216a484
#define ov089_overlay_entry    func_ov089_0216a2e0

#pragma thumb on
/* Overlay 089 entry trampoline: forwards every call straight to
 * ov089_event_dispatch, the overlay's scripted event handler.
 * NOTE (same execution): the entry trampolines of the other overlays are the
 * same single forward to their own dispatch routine. */
void func_ov089_0216a2e0(void) {
    void ov089_event_dispatch();
    ov089_event_dispatch();
}
/* Overlay 089 board/puzzle event dispatcher.
 * case 0   - initialise team pairings (0<->2) and set each team's sim-direction timer.
 * case 1   - configure the round's gauge/AI settings, spawn sprites 134 and 135
 *            (text 1835) on the board, spawn puzzle targets and schedule event 132.
 * case 132 - enter the cutscene: clear the UI flag, save the field board position,
 *            transition the UI and schedule event 133 ten seconds later.
 * case 133 - leave the cutscene: remove the board effects, restore the saved board
 *            position, transition the UI back and show text 1835 for four seconds.
 * case 134 - tear the round down.
 * Every event finishes by refreshing all items on the current floor.
 * NOTE (same-execution helpers): scripting_macros_set_ai_request_count/scripting_macros_set_ai_request_count_direct differ only by a
 * min clamp, field_origin_tile_cache_save/func_02048e48 are a save/restore pair, and
 * world_view_query_selection_begin/world_view_end_query_selection_on_active_obj are inverse one-line UI tail calls. */
void ov089_event_dispatch(void *context, s32 eventId) {
    void user_map_apply_floor_events(void *, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 manual_completion_objective_descriptor(s32, s32);
    void scripting_macros_set_ai_area_target_for_slot(s32, s32);
    void scripting_macros_set_squad_group_order_flags(s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    void scripting_macros_set_ai_unit_request(s32, s32, s32, s32);
    void scripting_macros_set_ai_request_count(s32, s32);
    void scripting_macros_set_ai_request_count_direct(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags_alt(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags(s32, s32);
    void field_view_marker_effects_create_for_slot(s32, s32);
    void field_view_marker_effects_remove_for_slot(s32, s32);
    void spawn_puzzle_targets(s32);
    void field_origin_tile_cache_save(void);
    void func_02048e48(void);
    void field_set_origin_to_slot(s32);
    void world_view_query_selection_begin(void);
    void world_view_end_query_selection_on_active_obj(void);
    void scripting_event_camera_set(s32);
    void script_queue_effect_for_unrelated_team(void);
    void script_enemy_teams(s32, s32);
    void script_sprite_add(void *, s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    u8 boardPos[8];
    void *spriteManager;

    switch (eventId) {
    case 0:
        script_enemy_teams(0, 2);
        script_enemy_teams(2, 0);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        scripting_macros_set_team_dir_effect_value(1, 30000);
        break;
    case 1:
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_setup_flags_alt(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_squad_ai_setup_flags(1, 0);
        scripting_macros_set_ai_unit_request(1, 2, 4, 0);
        scripting_macros_set_ai_unit_request(1, 3, 4, 0);
        scripting_macros_set_ai_unit_request(1, 4, 2, 0);
        scripting_macros_set_ai_unit_request(1, 6, 1, 0);
        scripting_macros_set_ai_unit_request(1, 6, 1, 1);
        scripting_macros_set_ai_area_target_for_slot(1, 9);
        scripting_macros_set_ai_request_count(1, 0);
        scripting_macros_set_ai_request_count_direct(1, 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(134, 0, 9, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(135, 1835), 0);
        spawn_puzzle_targets(9);
        field_view_marker_effects_create_for_slot(10, 8);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 132:
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_set_origin_to_slot(10);
        schedule_script_event(g_script_event_queue, 133, 10000, 0, 0, 0);
        break;
    case 133:
        field_view_marker_effects_remove_for_slot(10, 8);
        func_02048e48();
        world_view_end_query_selection_on_active_obj();
        scripting_event_camera_set(0);
        make_board_pos(boardPos, 0, 0);
        show_message(1835, boardPos, 4000);
        break;
    case 134:
        script_queue_effect_for_unrelated_team();
        break;
    }
    user_map_apply_floor_events(context, eventId);
}

#pragma thumb on
/* Intended name: ov089_overlay_register (a stale DB entry blocks rename_symbol;
 * the in-file #define supplies the readable alias). Registers ov089_overlay_entry
 * as the active overlay entry point via overlay_entry_point_set, so events reach
 * ov089_event_dispatch. NOTE (same execution): every ovNNN register veneer —
 * ov006_overlay_register, ov083_overlay_register, ov084_overlay_register,
 * func_ov090_0216a4ec and the rest — runs the same one-call sequence, each
 * passing its own overlay's entry thunk. */
void func_ov089_0216a484(void) {
    overlay_entry_point_set(&ov089_overlay_entry);
}
