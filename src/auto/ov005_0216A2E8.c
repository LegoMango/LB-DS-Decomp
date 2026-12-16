/* 3 functions from 0x0216A2E0 to 0x0216A774 (ov005), found by ds-decomp. */
/* Overlay 005 scene setup and event dispatcher: three selectable objects with matching sub-object chains and timed effects. */
#include "common.h"

#pragma thumb on

#pragma thumb on

/* Likely name: Overlay_DispatchEvent
 * Overlay 005 script event dispatcher. Event 0 initializes the HUD and hides UI
 * element 4; event 1 spawns selectable sprites 134-136, their parent 137 and
 * sound cue 132. Events 132/140/141 play the timed animations 2739/2757/2760;
 * event 137 spawns the second set 142-144 and cue 140. Event 148 checks that a
 * set's three siblings are all active and removes the parent (or tears the
 * scene down). Events 134-136 hide a sibling; 142-144 hide one and spawn its
 * 145-147 replacement; 145-147 restore a sibling; 139 tears down; 138 is a no-op.
 *
 * Same execution as the other overlay dispatchers (e.g. ov000_event_dispatch,
 * func_ov001_0216a2e8, ov004_event_dispatch): the event is always forwarded to
 * user_map_apply_floor_events at the end. Here cases 132/140/141 share the same execution
 * (clear a scratch buffer then play one animation), and 134-136, 142-144 and
 * 145-147 are three parallel groups that differ only in the sprite ids.
 */
void func_ov005_0216a2e8(M2C_UNK context, s32 eventId) {
    int user_map_apply_floor_events(int, int), destroy_marked_units_objective_descriptor(int, int, int, int), trigger_area_objective_descriptor(int, int, int), manual_completion_objective_descriptor(int, int),
        get_sprite_state(int, int);
    void scripting_macros_set_squad_ai_state_flag61(int, int), field_view_marker_effects_create_for_slot(int, int), spawn_puzzle_targets(int), clear_puzzle_targets(int), script_show_team_won_message(void),
        script_set_team_state_flag_a(int, int), script_sprite_add(int, int, int), scripting_macros_set_team_dir_effect_value(int, int), schedule_script_event(int, int, int, int, int, int),
        clear_game_flag_thunk(int), set_flag_and_refresh_selection_thunk(int), remove_sprite(int, int), remove_sprites_by_id(int, int), make_board_pos(int *, int, int),
        show_message(int, int *, int);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    int animBuf0[2], animBuf1[2], animBuf2[2], animBuf3[2], animBuf4[2], animBuf5[2], animBuf6[2], activeCount, spriteManager;
    switch (eventId) {
    case 0:
        scripting_macros_set_team_dir_effect_value(0, 2500);
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        clear_game_flag_thunk(4);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(137, 2739), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(134, 2748, 10, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(135, 2745, 9, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(136, 2751, 11, 20), 1);
        field_view_marker_effects_create_for_slot(11, 2);
        field_view_marker_effects_create_for_slot(9, 2);
        field_view_marker_effects_create_for_slot(10, 2);
        schedule_script_event(g_script_event_queue, 132, 2000, 0, 0, 0);
        spawn_puzzle_targets(11);
        spawn_puzzle_targets(9);
        spawn_puzzle_targets(10);
        break;
    case 132:
        make_board_pos(animBuf0, 0, 0);
        show_message(2739, animBuf0, 4000);
        break;
    case 137:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(142, 2754, 4), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(143, 2757, 2), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(144, 2760, 6), 0);
        spawn_puzzle_targets(14);
        spawn_puzzle_targets(12);
        spawn_puzzle_targets(13);
        set_flag_and_refresh_selection_thunk(4);
        make_board_pos(animBuf1, 0, 0);
        show_message(2754, animBuf1, 4000);
        schedule_script_event(g_script_event_queue, 140, 4250, 0, 0, 0);
        break;
    case 140:
        make_board_pos(animBuf2, 0, 0);
        show_message(2757, animBuf2, 4000);
        schedule_script_event(g_script_event_queue, 141, 4250, 0, 0, 0);
        break;
    case 141:
        make_board_pos(animBuf3, 0, 0);
        show_message(2760, animBuf3, 4000);
        break;
    case 148:
        if (!get_sprite_state(g_script_sprite_manager, 137)) {
            activeCount = 0;
            if (get_sprite_state(g_script_sprite_manager, 134) == 1)
                activeCount++;
            if (get_sprite_state(g_script_sprite_manager, 135) == 1)
                activeCount++;
            if (get_sprite_state(g_script_sprite_manager, 136) == 1)
                activeCount++;
            if (activeCount == 3)
                remove_sprite(g_script_sprite_manager, 137);
        } else {
            activeCount = 0;
            if (get_sprite_state(g_script_sprite_manager, 142) == 1)
                activeCount++;
            if (get_sprite_state(g_script_sprite_manager, 143) == 1)
                activeCount++;
            if (get_sprite_state(g_script_sprite_manager, 144) == 1)
                activeCount++;
            if (activeCount == 3)
                script_show_team_won_message();
        }
        break;
    case 134:
        clear_puzzle_targets(10);
        schedule_script_event(g_script_event_queue, 148, 100, 0, 0, 0);
        break;
    case 135:
        clear_puzzle_targets(9);
        schedule_script_event(g_script_event_queue, 148, 100, 0, 0, 0);
        break;
    case 136:
        clear_puzzle_targets(11);
        schedule_script_event(g_script_event_queue, 148, 100, 0, 0, 0);
        break;
    case 142:
        clear_puzzle_targets(13);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(145, 0, 10, 15), 1);
        schedule_script_event(g_script_event_queue, 148, 100, 0, 0, 0);
        break;
    case 143:
        clear_puzzle_targets(12);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(146, 0, 9, 15), 1);
        schedule_script_event(g_script_event_queue, 148, 100, 0, 0, 0);
        break;
    case 144:
        clear_puzzle_targets(14);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(147, 0, 11, 15), 1);
        schedule_script_event(g_script_event_queue, 148, 100, 0, 0, 0);
        break;
    case 145:
        remove_sprites_by_id(g_script_sprite_manager, 142);
        spawn_puzzle_targets(13);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(142, 2754, 4), 0);
        make_board_pos(animBuf4, 0, 0);
        show_message(2754, animBuf4, 4000);
        break;
    case 146:
        remove_sprites_by_id(g_script_sprite_manager, 143);
        spawn_puzzle_targets(12);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(143, 2757, 2), 0);
        make_board_pos(animBuf5, 0, 0);
        show_message(2757, animBuf5, 4000);
        break;
    case 147:
        remove_sprites_by_id(g_script_sprite_manager, 144);
        spawn_puzzle_targets(14);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(144, 2760, 6), 0);
        make_board_pos(animBuf6, 0, 0);
        show_message(2760, animBuf6, 4000);
        break;
    case 139:
        script_show_team_won_message();
        break;
    case 138:
        break;
    }
done:
    user_map_apply_floor_events(context, eventId);
}
