/* 3 functions from 0x0216A2E0 to 0x0216A604 (ov016), found by ds-decomp. */
/* Overlay 016 scene setup and event dispatcher: four selectable objects feeding a counted reveal sequence. */
#include "common.h"

#define ov016_overlay_entry func_ov016_0216a2e0

#pragma thumb on
/* Overlay 016's entry trampoline: forwards straight to the overlay's event
 * dispatcher, ov016_event_dispatch.
 * Same execution in every overlay: the ovNNN_overlay_entry trampoline just
 * tail-calls its own ovNNN_event_dispatch, so only the target differs. */
void func_ov016_0216a2e0(void) {
    void ov016_event_dispatch();
    ov016_event_dispatch();
}

#pragma thumb on
/* Dispatches overlay 016's four-target reveal sequence: sets up teams/HUD in case
 * 0, builds the scene and spawns four targets in case 1, clears one target and
 * queues event 133 in cases 134-137, and in case 133 counts the survivors and
 * swaps the hero sprite/message as each falls, finishing when all four are gone.
 * Cases 134-137 share one execution (only the target id differs), and the
 * matches==1/2/3 blocks share the same remove-and-respawn execution (only
 * the message id differs). Always ticks the shared script list via
 * user_map_apply_floor_events at the end. */
void ov016_event_dispatch(int callback, int event) {
    int user_map_apply_floor_events(int, int);
    int collect_marked_items_objective_descriptor(int, int, int), trigger_area_objective_descriptor(int, int, int), manual_completion_objective_descriptor(int, int);
    void spawn_puzzle_targets(int), clear_puzzle_targets(int), script_show_team_won_message(void);
    void script_set_team_state_flag_a(int, int), script_set_team_state_flag_b(int, int), script_enemy_teams(int, int);
    void script_sprite_add(int, int, int), remove_sprite(int, int), remove_sprites_by_id(int, int);
    int get_sprite_state(int, int);
    void scripting_macros_set_team_dir_effect_value(int, int), schedule_script_event(int, int, int, int, int, int);
    void make_board_pos(int *, int, int), show_message(int, int *, int);
    extern int g_script_sprite_manager, g_script_event_queue;
    int introPos[2], finalPos[2], oneMatchPos[2], twoMatchPos[2], threeMatchPos[2];
    int matches, spriteManager;
    switch (event) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        script_enemy_teams(0, 2);
        script_enemy_teams(2, 0);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        script_set_team_state_flag_b(2, 0);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(132, 2384), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_items_objective_descriptor(134, 0, 9), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_items_objective_descriptor(135, 0, 10), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_items_objective_descriptor(136, 0, 11), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_items_objective_descriptor(137, 0, 12), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(138, 0, 2), 1);
        spawn_puzzle_targets(9);
        spawn_puzzle_targets(10);
        spawn_puzzle_targets(11);
        spawn_puzzle_targets(12);
        make_board_pos(introPos, 0, 0);
        show_message(2384, introPos, 4000);
        break;
    case 138:
        make_board_pos(finalPos, 0, 0);
        show_message(2396, finalPos, 4000);
        break;
    case 134:
        clear_puzzle_targets(9);
        schedule_script_event(g_script_event_queue, 133, 100, 0, 0, 0);
        break;
    case 135:
        clear_puzzle_targets(10);
        schedule_script_event(g_script_event_queue, 133, 100, 0, 0, 0);
        break;
    case 136:
        clear_puzzle_targets(11);
        schedule_script_event(g_script_event_queue, 133, 100, 0, 0, 0);
        break;
    case 137:
        clear_puzzle_targets(12);
        schedule_script_event(g_script_event_queue, 133, 100, 0, 0, 0);
        break;
    case 133:
        matches = 0;
        if (get_sprite_state(g_script_sprite_manager, 134))
            matches++;
        if (get_sprite_state(g_script_sprite_manager, 135))
            matches++;
        if (get_sprite_state(g_script_sprite_manager, 136))
            matches++;
        if (get_sprite_state(g_script_sprite_manager, 137))
            matches++;
        if (matches == 1) {
            remove_sprites_by_id(g_script_sprite_manager, 132);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(132, 2387), 0);
            make_board_pos(oneMatchPos, 0, 0);
            show_message(2387, oneMatchPos, 4000);
        } else if (matches == 2) {
            remove_sprites_by_id(g_script_sprite_manager, 132);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(132, 2390), 0);
            make_board_pos(twoMatchPos, 0, 0);
            show_message(2390, twoMatchPos, 4000);
        } else if (matches == 3) {
            remove_sprites_by_id(g_script_sprite_manager, 132);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(132, 2393), 0);
            make_board_pos(threeMatchPos, 0, 0);
            show_message(2393, threeMatchPos, 4000);
        } else if (matches == 4) {
            remove_sprites_by_id(g_script_sprite_manager, 132);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(132, 2393), 0);
            remove_sprite(g_script_sprite_manager, 132);
            script_show_team_won_message();
        }
        break;
    }
    user_map_apply_floor_events(callback, event);
}

#pragma thumb on
/* Registers overlay 016's entry-point thunk with overlay_entry_point_set so
 * overlay event dispatch routes this overlay's events to it.
 * NOTE (same execution): the ovNNN entry-point registration veneers (ov090,
 * ov089, ov088, ov001, ...) all run the same one-call sequence, each passing
 * its own overlay's entry thunk. */
void func_ov016_0216a5f4(void) {
    overlay_entry_point_set(&ov016_overlay_entry);
}
