/* 3 functions from 0x0216A2E0 to 0x0216A7E0 (ov021), found by ds-decomp. */
#include "common.h"

#pragma thumb on
/* Overlay 021's entry trampoline: forwards each event (context, eventId) straight to
 * ov021_event_dispatch. Same execution in every overlay: the ovNNN entry veneer just
 * tail-jumps to its own dispatcher; only the dispatcher address differs. */
void func_ov021_0216a2e0(M2C_UNK context, s32 eventId) {
    void ov021_event_dispatch(M2C_UNK, s32);
    ov021_event_dispatch(context, eventId);
}

/* Overlay 021 multi-target event dispatcher.
 * Event 0 arms the timers / board layout; 1 builds the scene (sprites + intro text 2472/2475);
 * 133 shows text 2475; 137-141 let the player pick targets 142-146; 136 counts how many
 * targets were chosen and plays the matching follow-up message (2478/2481/2484/2487);
 * 132 and 142-146 are no-ops that end the sequence.
 *
 * Same event-dispatch execution as the sibling overlay dispatchers at 0x0216a2e8
 * (ov033/ov034/ov042/ov087): only the sprite ids, text ids and event numbers differ.
 * The entry trampoline func_ov021_0216a2e0 forwards here. */
void ov021_event_dispatch(context, eventId) M2C_UNK context;
s32 eventId;
{
    M2C_UNK user_map_apply_floor_events(M2C_UNK, s32);
    s32 destroy_marked_units_objective_descriptor(M2C_UNK, s32, M2C_UNK, M2C_UNK), protect_marked_units_objective_descriptor(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK),
        collect_marked_units_objective_descriptor(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK), manual_completion_objective_descriptor(M2C_UNK, s32);
    void spawn_puzzle_targets(int), clear_puzzle_targets(int), script_show_team_won_message(void), script_queue_effect_for_unrelated_team(void);
    void script_set_team_state_flag_a(int, int), script_set_team_state_flag_b(int, int), script_enemy_teams(int, int), script_sprite_add(int, int, int), scripting_macros_set_team_dir_effect_value(int, int),
        schedule_script_event(int, int, int, int, int, int);
    int get_sprite_state(int, int);
    void remove_sprite(int, int), remove_sprites_by_id(int, int), set_slot_group_unit_factions(int, int), make_board_pos(int *, int, int),
        show_message(int, int *, int);
    extern s32 g_script_sprite_manager, g_script_event_queue;
    int sceneMsgPos[2], cueMsgPos[2], resultMsgPos0[2], resultMsgPos1[2], resultMsgPos2[2], resultMsgPos3[2], matchedTargets, spriteManager;
    switch (eventId) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(0, 1200);
        script_enemy_teams(0, 2);
        script_enemy_teams(2, 0);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        script_set_team_state_flag_b(2, 0);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(134, 2472, 9, 20), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(135, 2475), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_units_objective_descriptor(137, 0, 10, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, protect_marked_units_objective_descriptor(142, 0, 10, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_units_objective_descriptor(138, 0, 11, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, protect_marked_units_objective_descriptor(143, 0, 11, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_units_objective_descriptor(139, 0, 12, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, protect_marked_units_objective_descriptor(144, 0, 12, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_units_objective_descriptor(140, 0, 13, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, protect_marked_units_objective_descriptor(145, 0, 13, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_units_objective_descriptor(141, 0, 14, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, protect_marked_units_objective_descriptor(146, 0, 14, 1), 1);
        spawn_puzzle_targets(10);
        spawn_puzzle_targets(11);
        spawn_puzzle_targets(12);
        spawn_puzzle_targets(13);
        spawn_puzzle_targets(14);
        make_board_pos(sceneMsgPos, 0, 0);
        show_message(2472, sceneMsgPos, 6000);
        schedule_script_event(g_script_event_queue, 133, 6500, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 132:
        break;
    case 133:
        make_board_pos(cueMsgPos, 0, 0);
        show_message(2475, cueMsgPos, 4000);
        break;
    case 134:
        script_queue_effect_for_unrelated_team();
        break;
    case 137:
        remove_sprites_by_id(g_script_sprite_manager, 142);
        clear_puzzle_targets(10);
        set_slot_group_unit_factions(2, 10);
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 138:
        remove_sprites_by_id(g_script_sprite_manager, 143);
        clear_puzzle_targets(11);
        set_slot_group_unit_factions(2, 11);
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 139:
        remove_sprites_by_id(g_script_sprite_manager, 144);
        clear_puzzle_targets(12);
        set_slot_group_unit_factions(2, 12);
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 140:
        remove_sprites_by_id(g_script_sprite_manager, 145);
        clear_puzzle_targets(13);
        set_slot_group_unit_factions(2, 13);
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 141:
        remove_sprites_by_id(g_script_sprite_manager, 146);
        clear_puzzle_targets(14);
        set_slot_group_unit_factions(2, 14);
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 136:
        matchedTargets = 0;
        if (get_sprite_state(g_script_sprite_manager, 137))
            matchedTargets++;
        if (get_sprite_state(g_script_sprite_manager, 138))
            matchedTargets++;
        if (get_sprite_state(g_script_sprite_manager, 139))
            matchedTargets++;
        if (get_sprite_state(g_script_sprite_manager, 140))
            matchedTargets++;
        if (get_sprite_state(g_script_sprite_manager, 141))
            matchedTargets++;
        if (matchedTargets == 1) {
            remove_sprites_by_id(g_script_sprite_manager, 135);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(135, 2478), 0);
            make_board_pos(resultMsgPos0, 0, 0);
            show_message(2478, resultMsgPos0, 4000);
        } else if (matchedTargets == 2) {
            remove_sprites_by_id(g_script_sprite_manager, 135);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(135, 2481), 0);
            make_board_pos(resultMsgPos1, 0, 0);
            show_message(2481, resultMsgPos1, 4000);
        } else if (matchedTargets == 3) {
            remove_sprites_by_id(g_script_sprite_manager, 135);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(135, 2484), 0);
            make_board_pos(resultMsgPos2, 0, 0);
            show_message(2484, resultMsgPos2, 4000);
        } else if (matchedTargets == 4) {
            remove_sprites_by_id(g_script_sprite_manager, 135);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(135, 2487), 0);
            make_board_pos(resultMsgPos3, 0, 0);
            show_message(2487, resultMsgPos3, 4000);
        } else if (matchedTargets == 5) {
            remove_sprites_by_id(g_script_sprite_manager, 135);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(135, 2487), 0);
            remove_sprite(g_script_sprite_manager, 135);
            script_show_team_won_message();
        }
        break;
    case 142:
        script_queue_effect_for_unrelated_team();
        break;
    case 143:
        script_queue_effect_for_unrelated_team();
        break;
    case 144:
        script_queue_effect_for_unrelated_team();
        break;
    case 145:
        script_queue_effect_for_unrelated_team();
        break;
    case 146:
        script_queue_effect_for_unrelated_team();
        break;
    }
    user_map_apply_floor_events(context, eventId);
}

#pragma thumb on
/* Installs overlay 021's entry-point thunk (func_ov021_0216a2e0) as the active overlay
 * entry point via overlay_entry_point_set, so overlay_entry_dispatch routes this
 * overlay's events to ov021_event_dispatch.
 * NOTE (same execution): every other ovNNN register veneer (ov010_register_entry_point,
 * func_ov090_0216a4ec, ...) runs the same one-call sequence with its own thunk. */
void func_ov021_0216a7d0(void) {
    overlay_entry_point_set(&func_ov021_0216a2e0);
}
