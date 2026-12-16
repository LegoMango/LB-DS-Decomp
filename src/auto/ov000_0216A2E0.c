/* 3 functions from 0x0216A2E0 to 0x0216A630 (ov000), found by ds-decomp. */
/* Overlay 000 event dispatcher: drives a scripted encounter by spawning sprites and
   text through the OAM manager g_script_sprite_manager and playing cues via the sound
   manager g_script_event_queue, then ticks the shared task list. */
#include "common.h"

extern void ov000_event_dispatch();

#pragma thumb on
/* Overlay 000's entry trampoline: forwards straight to the overlay's event
 * dispatcher, ov000_event_dispatch.
 * Same execution in every overlay: the ovNNN_overlay_entry trampoline just
 * tail-calls its own ovNNN_event_dispatch, so only the target differs. */
void ov000_overlay_entry(void) {
    void ov000_event_dispatch();
    ov000_event_dispatch();
}

/* Overlay 000's scripted-encounter event dispatcher: switches on eventId to toggle
 * HUD flags in case 0, build the main scene in case 1, spawn sprite 133 and its
 * effects in case 132, and handle the individual cues/cleanup in 133-157, then
 * always ticks the shared script list with user_map_apply_floor_events.  The repeated
 * "spriteManager = g_script_sprite_manager; script_sprite_add(...)" blocks share
 * the same build-and-submit execution (only the descriptor builder and id differ),
 * and the empty cases 136-157 all share the same no-op execution.  Other overlays'
 * event dispatchers (e.g. ov020_event_dispatch, ov087_event_dispatch) run the same
 * kind of switch with a different event set, so they are not byte-identical. */
void ov000_event_dispatch(void *context, s32 eventId) {
    void user_map_apply_floor_events(void *, s32);
    s32 objective_descriptor_stub(s32, s32, s32);
    s32 user_ui_pen_objective_descriptor(s32, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 repair_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 protect_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 destroy_units_objective_descriptor(s32, s32, s32, s32, s32);
    s32 create_units_objective_descriptor(s32, s32, s32, s32, s32, s32);
    s32 collect_some_items_objective_descriptor(s32, s32, s32);
    s32 collect_marked_items_objective_descriptor(s32, s32, s32);
    s32 collect_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 retrieve_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    void scripting_macros_set_squad_group_order_flags(s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    void scripting_macros_set_ai_unit_request(s32, s32, s32, s32);
    void scripting_macros_set_ai_request_count(s32, s32);
    void scripting_macros_set_ai_request_count_direct(s32, s32);
    void func_020489fc(s32);
    void field_view_marker_effects_create_for_slot(s32, s32);
    void field_view_marker_effects_remove_for_slot(s32, s32);
    void spawn_puzzle_targets(s32);
    void clear_puzzle_targets(s32);
    void board_pos_at_field_origin_plus_offset(void *);
    void scripting_macros_step_create_value4(s32, s32);
    void scripting_macros_step_create_value8(s32, s32);
    void scripting_macros_step_create_value12(s32, s32);
    void func_02049550(s32, s32, s32, s32);
    void count_selected_units_on_team_by_category(s32, s32);
    void release_slot_group_units(s32);
    void script_set_team_state_flag_a(s32, s32);
    void script_set_team_state_flag_b(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_sprite_add(void *, s32, s32);
    s32 get_sprite_state(void *, s32);
    void script_sprite_set_hidden_by_category(void *, s32, s32);
    void remove_sprites_by_id(void *, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void kill_marked_timer_event_queue(s32);
    void set_flag_and_refresh_selection_thunk(s32);
    void clear_game_flag_thunk(s32);
    void selection_watcher_add(s32, s32, s32);
    void campaign_mission_setup_noop(s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    void *spriteManager;
    u8 scratchBuffer[8];
    switch (eventId) {
    case 0:
        clear_game_flag_thunk(0);
        clear_game_flag_thunk(1);
        clear_game_flag_thunk(3);
        clear_game_flag_thunk(7);
        clear_game_flag_thunk(6);
        clear_game_flag_thunk(22);
        clear_game_flag_thunk(21);
        set_flag_and_refresh_selection_thunk(7);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_units_objective_descriptor(145, 0, 2, 0, 3), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, create_units_objective_descriptor(137, 0, 0, 9, 3, 0), 0);
        script_enemy_teams(0, 1);
        script_set_team_state_flag_a(2, 1);
        script_set_team_state_flag_b(1, 0);
        scripting_macros_set_team_dir_effect_value(0, 999);
        break;
    case 1:
        campaign_mission_setup_noop(11);
        func_020489fc(11);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, objective_descriptor_stub(135, 0, 11), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_some_items_objective_descriptor(138, 0, 3), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_items_objective_descriptor(141, 0, 13), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(144, 0, 12, 20), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, repair_marked_units_objective_descriptor(139, 0, 15, 3), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, protect_marked_units_objective_descriptor(140, 0, 15, 3), 1);
        script_sprite_set_hidden_by_category(g_script_sprite_manager, 144, 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_units_objective_descriptor(146, 0, 16, 0), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, retrieve_marked_units_objective_descriptor(153, 0, 9, 2), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(154, 0, 2), 1);
        spawn_puzzle_targets(13);
        scripting_macros_set_ai_request_count(2, 0);
        scripting_macros_set_ai_request_count_direct(2, 0);
        scripting_macros_set_squad_ai_state_flag61(2, 0);
        scripting_macros_set_squad_group_order_flags(2, 1);
        scripting_macros_set_ai_unit_request(2, 2, 9, 0);
        field_view_marker_effects_create_for_slot(17, 5);
        schedule_script_event(g_script_event_queue, 132, 2750, 0, 0, 0);
        break;
    case 132:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, user_ui_pen_objective_descriptor(133, 0), 0);
        script_sprite_set_hidden_by_category(g_script_sprite_manager, 133, 1);
        schedule_script_event(g_script_event_queue, 134, 80000, 0, 0, 0);
        field_view_marker_effects_remove_for_slot(17, 5);
        func_02049550(150, 0, 1, 2);
        selection_watcher_add(151, 0, 23);
        selection_watcher_add(152, 0, 15);
        scripting_macros_step_create_value4(155, 0);
        scripting_macros_step_create_value8(156, 3);
        scripting_macros_step_create_value12(157, 1);
        break;
    case 133:
        board_pos_at_field_origin_plus_offset(scratchBuffer);
        break;
    case 134:
        remove_sprites_by_id(g_script_sprite_manager, 133);
        break;
    case 151:
        count_selected_units_on_team_by_category(0, 1);
        break;
    case 135:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, objective_descriptor_stub(136, 0, 10), 0);
        set_flag_and_refresh_selection_thunk(0);
        break;
    case 139:
        release_slot_group_units(14);
        break;
    case 141:
        get_sprite_state(g_script_sprite_manager, 139);
        break;
    case 146:
        kill_marked_timer_event_queue(19);
        break;
    case 138:
        clear_puzzle_targets(13);
        break;
    case 136:
    case 137:
    case 140:
    case 142:
    case 143:
    case 144:
    case 145:
    case 147:
    case 148:
    case 149:
    case 150:
    case 152:
    case 153:
    case 154:
    case 155:
    case 156:
    case 157:
        break;
    }
    user_map_apply_floor_events(context, eventId);
}

#pragma thumb on
/* Install overlay 000's event entry point as the active overlay handler.
 * NOTE (same execution): the ovNNN_overlay_register stub in every other overlay
 * installs its own entry trampoline the same way; only the trampoline differs. */
void ov000_overlay_register(void) {
    overlay_entry_point_set(&ov000_overlay_entry);
}
