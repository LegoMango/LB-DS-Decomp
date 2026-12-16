/* 3 functions from 0x0216A2E0 to 0x0216A8C8 (ov043), found by ds-decomp. */
#include "common.h"
#pragma cplusplus on
class Ov043Callback {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void call(int);
};
#pragma cplusplus off

#pragma thumb on
/* Overlay 043's event entry trampoline: forwards the overlay context and event ID
 * unchanged to the real event handler, func_ov043_0216a2e8. Same execution as the
 * other overlays' entry trampolines (e.g. ov021, ov033). */
void func_ov043_0216a2e0(void *context, s32 eventId) {
    void func_ov043_0216a2e8(void *, s32);
    func_ov043_0216a2e8(context, eventId);
}

// Overlay 43's level-script event handler: dispatches the event ID to the matching
// sprite/board setup, resource, timer and callback actions, then forwards to the
// shared post-event handler. Same execution as the other overlay handlers
// (e.g. ov021_event_dispatch, ov033_event_dispatch).
void func_ov043_0216a2e8(void *context, s32 eventId) {
    M2C_UNK user_map_apply_floor_events(M2C_UNK, s32);
    s32 manual_completion_objective_descriptor(M2C_UNK, s32);
    M2C_UNK spawn_puzzle_targets(M2C_UNK), clear_puzzle_targets(M2C_UNK), release_slot_group_units(M2C_UNK), script_show_team_won_message(), script_queue_effect_for_unrelated_team(),
        script_set_team_state_flag_a(M2C_UNK, M2C_UNK), script_set_team_state_flag_b(M2C_UNK, M2C_UNK), script_enemy_teams(M2C_UNK, M2C_UNK), script_sprite_add(s32, s32, M2C_UNK),
        remove_sprite(s32, M2C_UNK), remove_sprites_by_id(s32, M2C_UNK), scripting_macros_set_team_dir_effect_value(M2C_UNK, s32),
        schedule_script_event(s32, M2C_UNK, M2C_UNK, s32, s32, s32), show_message(s32, M2C_UNK *, M2C_UNK),
        make_board_pos(M2C_UNK *, M2C_UNK, M2C_UNK);
    s32 get_sprite_state(s32, M2C_UNK);
    M2C_UNK scripting_macros_set_squad_group_order_flags(M2C_UNK, M2C_UNK), scripting_macros_set_squad_ai_state_flag61(M2C_UNK, M2C_UNK), scripting_macros_set_squad_ai_setup_flags(M2C_UNK, M2C_UNK),
        scripting_macros_set_ai_unit_request(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK), scripting_macros_set_ai_request_count(M2C_UNK, M2C_UNK), scripting_macros_set_ai_request_count_direct(M2C_UNK, M2C_UNK);
    M2C_UNK destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    M2C_UNK retrieve_marked_units_objective_descriptor(s32, s32, s32, s32), protect_marked_units_objective_descriptor(s32, s32, s32, s32), trigger_area_objective_descriptor(s32, s32, s32);
    extern s32 g_script_sprite_manager;
    extern s32 g_script_event_queue;
    int positionA[2], positionB[2], positionC[2], positionD[2], matchCount, spriteManager;
#pragma cplusplus on
    switch (eventId) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        script_enemy_teams(0, 2);
        script_enemy_teams(2, 0);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        script_set_team_state_flag_b(2, 0);
        scripting_macros_set_team_dir_effect_value(1, 30000);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        break;
    case 1:
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_squad_ai_setup_flags(1, 0);
        scripting_macros_set_ai_unit_request(1, 2, 2, 0);
        scripting_macros_set_ai_unit_request(1, 3, 2, 0);
        scripting_macros_set_ai_unit_request(1, 4, 2, 0);
        scripting_macros_set_ai_request_count(1, 0);
        scripting_macros_set_ai_request_count_direct(1, 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(133, 2269), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, retrieve_marked_units_objective_descriptor(135, 0, 9, 10), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, protect_marked_units_objective_descriptor(136, 0, 9, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(137, 0, 10), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, retrieve_marked_units_objective_descriptor(138, 0, 10, 12), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, protect_marked_units_objective_descriptor(139, 0, 10, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(140, 0, 12), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, retrieve_marked_units_objective_descriptor(141, 0, 11, 14), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, protect_marked_units_objective_descriptor(142, 0, 11, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(143, 0, 14), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, retrieve_marked_units_objective_descriptor(144, 0, 12, 16), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, protect_marked_units_objective_descriptor(145, 0, 12, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(146, 0, 16), 1);
        spawn_puzzle_targets(9);
        spawn_puzzle_targets(10);
        spawn_puzzle_targets(11);
        spawn_puzzle_targets(12);
        ((Ov043Callback *)context)->call(2);
        ((Ov043Callback *)context)->call(4);
        ((Ov043Callback *)context)->call(6);
        ((Ov043Callback *)context)->call(8);
        make_board_pos(positionA, 0, 0);
        show_message(2269, positionA, 6000);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 132:
        break;
    case 135:
        remove_sprites_by_id(g_script_sprite_manager, 136);
        clear_puzzle_targets(9);
        release_slot_group_units(9);
        schedule_script_event(g_script_event_queue, 134, 100, 0, 0, 0);
        break;
    case 138:
        remove_sprites_by_id(g_script_sprite_manager, 139);
        clear_puzzle_targets(10);
        release_slot_group_units(10);
        schedule_script_event(g_script_event_queue, 134, 100, 0, 0, 0);
        break;
    case 141:
        remove_sprites_by_id(g_script_sprite_manager, 142);
        clear_puzzle_targets(11);
        release_slot_group_units(11);
        schedule_script_event(g_script_event_queue, 134, 100, 0, 0, 0);
        break;
    case 144:
        remove_sprites_by_id(g_script_sprite_manager, 145);
        clear_puzzle_targets(12);
        release_slot_group_units(12);
        schedule_script_event(g_script_event_queue, 134, 100, 0, 0, 0);
        break;
    case 134:
        matchCount = 0;
        if (get_sprite_state(g_script_sprite_manager, 135))
            matchCount++;
        if (get_sprite_state(g_script_sprite_manager, 138))
            matchCount++;
        if (get_sprite_state(g_script_sprite_manager, 141))
            matchCount++;
        if (get_sprite_state(g_script_sprite_manager, 144))
            matchCount++;
        if (matchCount == 1) {
            remove_sprites_by_id(g_script_sprite_manager, 133);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(133, 2272), 0);
            make_board_pos(positionB, 0, 0);
            show_message(2272, positionB, 4000);
        } else if (matchCount == 2) {
            remove_sprites_by_id(g_script_sprite_manager, 133);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(133, 2275), 0);
            make_board_pos(positionC, 0, 0);
            show_message(2275, positionC, 4000);
        } else if (matchCount == 3) {
            remove_sprites_by_id(g_script_sprite_manager, 133);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(133, 2278), 0);
            make_board_pos(positionD, 0, 0);
            show_message(2278, positionD, 4000);
        } else if (matchCount == 4) {
            remove_sprites_by_id(g_script_sprite_manager, 133);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(133, 2278), 0);
            remove_sprite(g_script_sprite_manager, 133);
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
    case 145:
        script_queue_effect_for_unrelated_team();
        break;
    case 147:
        schedule_script_event(g_script_event_queue, 151, 360000, 0, 0, 0);
        break;
    case 148:
        schedule_script_event(g_script_event_queue, 152, 360000, 0, 0, 0);
        break;
    case 149:
        schedule_script_event(g_script_event_queue, 153, 360000, 0, 0, 0);
        break;
    case 150:
        schedule_script_event(g_script_event_queue, 154, 360000, 0, 0, 0);
        break;
    case 151:
        ((Ov043Callback *)context)->call(2);
        break;
    case 152:
        ((Ov043Callback *)context)->call(4);
        break;
    case 153:
        ((Ov043Callback *)context)->call(6);
        break;
    case 154:
        ((Ov043Callback *)context)->call(8);
        break;
    case 3:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(147, 0, 13, 20), 1);
        break;
    case 5:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(148, 0, 14, 20), 1);
        break;
    case 7:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(149, 0, 15, 20), 1);
        break;
    case 9:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(150, 0, 16, 20), 1);
        break;
    }
#pragma cplusplus reset
    user_map_apply_floor_events(context, eventId);
}

#pragma thumb on
/* Publish overlay 043's event entry trampoline as the active overlay entry via
 * overlay_entry_point_set, so overlay events are routed to this overlay's handler.
 * NOTE (same execution): every other overlay's registration stub calls
 * overlay_entry_point_set once with its own entry trampoline (e.g. the ov010/ov011
 * register stubs); only the trampoline passed differs. */
void func_ov043_0216a8b8(void) {
    overlay_entry_point_set(&func_ov043_0216a2e0);
}
