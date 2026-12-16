/* 3 functions from 0x0216A2E0 to 0x0216A7A4 (ov027), found by ds-decomp. */
#include "common.h"

extern s32 g_script_sprite_manager;
extern s32 g_script_event_queue;

extern void func_ov027_0216a2e8(M2C_UNK, s32);

#pragma thumb on
/* Overlay 027 entry point: forwards the scene event to the overlay's dispatcher.
 * Same execution: the other ovNNN entry veneers are identical one-call forwards
 * to their overlay's dispatcher.
 */
void func_ov027_0216a2e0(void *scene, s32 eventId) {
    func_ov027_0216a2e8(scene, eventId);
}

#pragma cplusplus off
/* Overlay 027 event dispatcher: switches on eventId to set up a scripted encounter —
   hiding/showing sprites through the OAM manager g_script_sprite_manager and scheduling
   sound cues on g_script_event_queue, then handling the follow-up cues and cleanup.
   Same execution as the sibling overlay dispatchers ov000_event_dispatch,
   func_ov001_0216a2e8 and ov003_event_dispatch; case 143 is placed after 146 here to
   match the target's code order. */
void func_ov027_0216a2e8(s32 context, s32 eventId) {
    M2C_UNK user_map_apply_floor_events(M2C_UNK, s32);
    s32 destroy_marked_units_objective_descriptor(M2C_UNK, s32, M2C_UNK, M2C_UNK);
    s32 protect_marked_units_objective_descriptor(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    s32 retrieve_marked_units_objective_descriptor(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    s32 trigger_area_objective_descriptor(M2C_UNK, M2C_UNK, M2C_UNK);
    s32 manual_completion_objective_descriptor(M2C_UNK, s32);
    M2C_UNK scripting_macros_set_squad_group_order_flags(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_squad_ai_state_flag61(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_ai_request_count(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_ai_request_count_direct(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_squad_ai_setup_flags_alt(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_squad_ai_setup_flags(M2C_UNK, M2C_UNK);
    M2C_UNK mission_base_setup_ai_group(M2C_UNK, M2C_UNK);
    M2C_UNK field_view_marker_effects_create_for_slot(M2C_UNK, M2C_UNK);
    M2C_UNK field_view_marker_effects_remove_for_slot(s32, s32);
    M2C_UNK spawn_puzzle_targets(M2C_UNK);
    M2C_UNK clear_puzzle_targets(s32);
    M2C_UNK field_origin_tile_cache_save(void);
    M2C_UNK spawn_particle_effects_for_slot(s32);
    M2C_UNK func_02048e48(void);
    M2C_UNK field_set_origin_to_slot(M2C_UNK);
    M2C_UNK world_view_query_selection_begin(void);
    M2C_UNK world_view_end_query_selection_on_active_obj(void);
    M2C_UNK scripting_event_camera_set(M2C_UNK);
    M2C_UNK release_slot_group_units(s32);
    M2C_UNK script_show_team_won_message(void);
    M2C_UNK script_queue_effect_for_unrelated_team(void);
    M2C_UNK script_set_team_state_flag_a(M2C_UNK, M2C_UNK);
    M2C_UNK script_set_team_state_flag_b(M2C_UNK, M2C_UNK);
    M2C_UNK script_enemy_teams(M2C_UNK, M2C_UNK);
    M2C_UNK script_sprite_add(s32, s32, M2C_UNK);
    s32 get_sprite_state(s32, s32);
    M2C_UNK remove_sprite(s32, s32);
    M2C_UNK remove_sprites_by_id(s32, s32);
    M2C_UNK scripting_macros_set_team_dir_effect_value(M2C_UNK, s32);
    M2C_UNK schedule_script_event(s32, M2C_UNK, s32, s32, s32, s32);
    M2C_UNK show_message(s32, void *, s32);
    M2C_UNK make_board_pos(void *, s32, s32);
    extern s32 g_script_sprite_manager;
    extern s32 g_script_event_queue;
    int soundPos2594[2], soundPos2600[2], soundPos2606[2], soundPos2603[2];
    int spriteCount;
    int spriteManager;

    switch (eventId) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        script_set_team_state_flag_a(2, 1);
        script_enemy_teams(0, 3);
        script_enemy_teams(1, 3);
        script_enemy_teams(2, 3);
        script_enemy_teams(3, 0);
        script_enemy_teams(3, 1);
        script_enemy_teams(3, 2);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        script_set_team_state_flag_b(3, 0);
        scripting_macros_set_team_dir_effect_value(1, 50000);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        break;
    case 1:
        mission_base_setup_ai_group(1, 20);
        scripting_macros_set_ai_request_count(1, 0);
        scripting_macros_set_ai_request_count_direct(1, 2);
        scripting_macros_set_squad_ai_setup_flags(1, 0);
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_setup_flags_alt(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(133, 2594, 9, 20), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(135, 2600), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, retrieve_marked_units_objective_descriptor(137, 0, 10, 2), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, protect_marked_units_objective_descriptor(139, 0, 10, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(141, 0, 2), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, retrieve_marked_units_objective_descriptor(138, 0, 11, 4), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, protect_marked_units_objective_descriptor(140, 0, 11, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(142, 0, 4), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(143, 2606, 12, 20), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(134, 0, 16, 20), 1);
        spawn_puzzle_targets(10);
        spawn_puzzle_targets(11);
        spawn_puzzle_targets(12);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 132:
        field_view_marker_effects_create_for_slot(12, 5);
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_set_origin_to_slot(12);
        schedule_script_event(g_script_event_queue, 147, 5000, 0, 0, 0);
        break;
    case 147:
        func_02048e48();
        world_view_end_query_selection_on_active_obj();
        scripting_event_camera_set(0);
        field_view_marker_effects_remove_for_slot(12, 5);
        make_board_pos(soundPos2594, 0, 0);
        show_message(2594, soundPos2594, 4000);
        schedule_script_event(g_script_event_queue, 148, 4500, 0, 0, 0);
        break;
    case 148:
        make_board_pos(soundPos2600, 0, 0);
        show_message(2600, soundPos2600, 4000);
        schedule_script_event(g_script_event_queue, 149, 4500, 0, 0, 0);
        break;
    case 149:
        make_board_pos(soundPos2606, 0, 0);
        show_message(2606, soundPos2606, 4000);
        break;
    case 133:
        script_queue_effect_for_unrelated_team();
        break;
    case 134:
        remove_sprites_by_id(g_script_sprite_manager, 135);
        remove_sprites_by_id(g_script_sprite_manager, 137);
        remove_sprites_by_id(g_script_sprite_manager, 138);
        clear_puzzle_targets(10);
        clear_puzzle_targets(11);
        break;
    case 137:
        remove_sprites_by_id(g_script_sprite_manager, 139);
        clear_puzzle_targets(10);
        release_slot_group_units(10);
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 138:
        remove_sprites_by_id(g_script_sprite_manager, 140);
        clear_puzzle_targets(11);
        release_slot_group_units(11);
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 136:
        spriteCount = 0;
        if (get_sprite_state(g_script_sprite_manager, 137))
            spriteCount++;
        if (get_sprite_state(g_script_sprite_manager, 138))
            spriteCount++;
        if (spriteCount == 1) {
            remove_sprites_by_id(g_script_sprite_manager, 135);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(135, 2603), 0);
            make_board_pos(soundPos2603, 0, 0);
            show_message(2603, soundPos2603, 4000);
        } else if (spriteCount == 2) {
            remove_sprites_by_id(g_script_sprite_manager, 135);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(135, 2603), 0);
            remove_sprite(g_script_sprite_manager, 135);
            remove_sprites_by_id(g_script_sprite_manager, 134);
            field_view_marker_effects_create_for_slot(14, 5);
            scripting_event_camera_set(1);
            field_origin_tile_cache_save();
            world_view_query_selection_begin();
            field_set_origin_to_slot(14);
            schedule_script_event(g_script_event_queue, 144, 100, 0, 0, 0);
        }
        break;
    case 144:
        spawn_particle_effects_for_slot(15);
        schedule_script_event(g_script_event_queue, 145, 3000, 0, 0, 0);
        break;
    case 145:
        release_slot_group_units(13);
        schedule_script_event(g_script_event_queue, 146, 4000, 0, 0, 0);
        break;
    case 146:
        field_view_marker_effects_remove_for_slot(14, 5);
        func_02048e48();
        world_view_end_query_selection_on_active_obj();
        scripting_event_camera_set(0);
        break;
    case 143:
        script_show_team_won_message();
        break;
    }
    user_map_apply_floor_events(context, eventId);
}
/* Installs overlay 027's entry-point thunk as the active overlay entry point via
 * overlay_entry_point_set. NOTE (same execution): the other ovNNN register veneers —
 * ov006_overlay_register, ov010_register_entry_point, ov012_register_entry_point and the
 * rest — run the same one-call sequence, each passing its own overlay's dispatch thunk. */
void func_ov027_0216a794(void) {
    overlay_entry_point_set(&func_ov027_0216a2e0);
}
