/* 3 functions from 0x0216A2E0 to 0x0216A6C0 (ov033), found by ds-decomp. */
/* Overlay 033 three-target scene dispatcher: manages sprite groups in g_script_sprite_manager
   and effects in g_script_event_queue, counting destroyed targets to advance the scene. */
#include "common.h"

#pragma thumb on
/* Overlay 033 entry point: jumps to the overlay's event dispatcher, whose
 * arguments are already in r0/r1. */
void func_ov033_0216a2e0(void) {
    void ov033_event_dispatch();
    ov033_event_dispatch();
}

/* Overlay 033 three-target event dispatcher.
 * Event 0 arms the HUD timers / board layout; 1 builds the scene (sprites 133-147,
 * intro text 2110 and, via event 148, text 2119); 135/138/141 remove target groups
 * 10-12; 134 counts the destroyed targets (sprites 135/138/141) and shows follow-up
 * text 2113/2116 or ends the sequence; 132 and 136/139/142/147 drive cleanup.
 *
 * Same event-dispatch execution as the sibling overlay dispatchers at 0x0216a2e8
 * (ov021/ov034/ov042/ov087): only the sprite ids, text ids and event numbers differ.
 * The entry trampoline func_ov033_0216a2e0 forwards here. */
void ov033_event_dispatch(context, eventId) M2C_UNK context;
s32 eventId;
{
    M2C_UNK user_map_apply_floor_events(M2C_UNK, s32);
    s32 destroy_marked_units_objective_descriptor(M2C_UNK, s32, M2C_UNK, M2C_UNK), protect_marked_units_objective_descriptor(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK),
        retrieve_marked_units_objective_descriptor(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK), trigger_area_objective_descriptor(M2C_UNK, M2C_UNK, M2C_UNK), manual_completion_objective_descriptor(M2C_UNK, s32);
    void spawn_puzzle_targets(int), clear_puzzle_targets(int), release_slot_group_units(int), script_show_team_won_message(void), script_queue_effect_for_unrelated_team(void);
    void script_set_team_state_flag_a(int, int), script_enemy_teams(int, int), script_sprite_add(int, int, int), scripting_macros_set_team_dir_effect_value(int, int),
        schedule_script_event(int, int, int, int, int, int), clear_game_flag_thunk(int);
    int get_sprite_state(int, int);
    void remove_sprite(int, int), remove_sprites_by_id(int, int), make_board_pos(int *, int, int), show_message(int, int *, int);
    extern s32 g_script_sprite_manager, g_script_event_queue;
    int sceneMsgPos[2], cueMsgPos[2], resultMsgPos0[2], resultMsgPos1[2], matchedTargets, spriteManager;
    switch (eventId) {
    case 0:
        clear_game_flag_thunk(14);
        clear_game_flag_thunk(15);
        scripting_macros_set_team_dir_effect_value(0, 2000);
        script_set_team_state_flag_a(1, 1);
        script_enemy_teams(0, 2);
        script_enemy_teams(2, 0);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(133, 2110), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, retrieve_marked_units_objective_descriptor(135, 0, 10, 2), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, protect_marked_units_objective_descriptor(136, 0, 10, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(137, 0, 2), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, retrieve_marked_units_objective_descriptor(138, 0, 11, 4), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, protect_marked_units_objective_descriptor(139, 0, 11, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(140, 0, 4), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, retrieve_marked_units_objective_descriptor(141, 0, 12, 6), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, protect_marked_units_objective_descriptor(142, 0, 12, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(143, 0, 6), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(147, 2119, 9, 20), 0);
        spawn_puzzle_targets(10);
        spawn_puzzle_targets(11);
        spawn_puzzle_targets(12);
        make_board_pos(sceneMsgPos, 0, 0);
        show_message(2110, sceneMsgPos, 6000);
        schedule_script_event(g_script_event_queue, 148, 6500, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 148:
        make_board_pos(cueMsgPos, 0, 0);
        show_message(2119, cueMsgPos, 4000);
        break;
    case 135:
        remove_sprites_by_id(g_script_sprite_manager, 136);
        clear_puzzle_targets(10);
        release_slot_group_units(10);
        schedule_script_event(g_script_event_queue, 134, 100, 0, 0, 0);
        break;
    case 138:
        remove_sprites_by_id(g_script_sprite_manager, 139);
        clear_puzzle_targets(11);
        release_slot_group_units(11);
        schedule_script_event(g_script_event_queue, 134, 100, 0, 0, 0);
        break;
    case 141:
        remove_sprites_by_id(g_script_sprite_manager, 142);
        clear_puzzle_targets(12);
        release_slot_group_units(12);
        schedule_script_event(g_script_event_queue, 134, 100, 0, 0, 0);
        break;
    case 132:
        break;
    case 134:
        matchedTargets = 0;
        if (get_sprite_state(g_script_sprite_manager, 135))
            matchedTargets++;
        if (get_sprite_state(g_script_sprite_manager, 138))
            matchedTargets++;
        if (get_sprite_state(g_script_sprite_manager, 141))
            matchedTargets++;
        if (matchedTargets == 1) {
            remove_sprites_by_id(g_script_sprite_manager, 133);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(133, 2113), 0);
            make_board_pos(resultMsgPos0, 0, 0);
            show_message(2113, resultMsgPos0, 4000);
        } else if (matchedTargets == 2) {
            remove_sprites_by_id(g_script_sprite_manager, 133);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(133, 2116), 0);
            make_board_pos(resultMsgPos1, 0, 0);
            show_message(2116, resultMsgPos1, 4000);
        } else if (matchedTargets == 3) {
            remove_sprites_by_id(g_script_sprite_manager, 133);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(133, 2116), 0);
            remove_sprite(g_script_sprite_manager, 133);
            if (get_sprite_state(g_script_sprite_manager, 147))
                script_show_team_won_message();
        }
        break;
    case 136:
        script_queue_effect_for_unrelated_team();
        break;
    case 139:
        script_queue_effect_for_unrelated_team();
        break;
    case 142:
        script_queue_effect_for_unrelated_team();
        break;
    case 147:
        if (get_sprite_state(g_script_sprite_manager, 133))
            script_show_team_won_message();
        break;
    }
    user_map_apply_floor_events(context, eventId);
}

#pragma thumb on
/* Install overlay 033's event entry trampoline as the active overlay handler by
 * handing it to overlay_entry_point_set. NOTE (same execution): every other
 * ovNNN registration veneer installs its own entry trampoline the same way; only
 * the trampoline passed differs. */
void func_ov033_0216a6b0(void) {
    overlay_entry_point_set(&func_ov033_0216a2e0);
}
