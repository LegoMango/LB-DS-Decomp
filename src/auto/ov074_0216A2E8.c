/* 3 functions from 0x0216A2E0 to 0x0216A830 (ov074), found by ds-decomp. */
#include "common.h"

/* Readability alias for overlay 074's entry trampoline. rename_symbol is blocked
 * in this project by a stale DB entry, so the readable name is introduced here. */
#define ov074_entry_point func_ov074_0216a2e0

#pragma cplusplus on
struct ClassOV074 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7(s32);
};
#pragma cplusplus off

#pragma thumb on

#pragma thumb on

#pragma cplusplus on
/* Overlay 074 target-scene event dispatcher: spawns sprites and their text, advances the
 * owner's state via ClassOV074::m7 and schedules follow-up events in g_script_event_queue.
 * Events 147 and 152 have identical execution (both just call script_queue_effect_for_unrelated_team); the `if (0)`
 * body under default is a copy of case 0 (same execution, but unreachable). */
extern "C" void ov074_target_dispatch(void **self, s32 event) {
    M2C_UNK user_map_apply_floor_events(void **, s32);
    s32 protect_marked_units_objective_descriptor(M2C_UNK, s32, M2C_UNK, M2C_UNK);
    s32 timer_objective_descriptor(M2C_UNK, s32, M2C_UNK);
    M2C_UNK scripting_macros_set_squad_ai_state_flag61(M2C_UNK, M2C_UNK);
    M2C_UNK script_set_team_state_flag_a(M2C_UNK, M2C_UNK);
    M2C_UNK script_enemy_teams(M2C_UNK, M2C_UNK);
    M2C_UNK script_sprite_add(s32, s32, M2C_UNK);
    s32 get_sprite_state(s32, M2C_UNK);
    M2C_UNK scripting_macros_set_team_dir_effect_value(M2C_UNK, M2C_UNK);
    M2C_UNK schedule_script_event(s32, M2C_UNK, s32, s32, s32, s32);
    M2C_UNK kill_marked_timer_event_queue(M2C_UNK);
    M2C_UNK show_message(s32, void *, M2C_UNK);
    M2C_UNK make_board_pos(void *, M2C_UNK, M2C_UNK);
    s32 collect_marked_items_objective_descriptor(M2C_UNK, M2C_UNK, M2C_UNK);
    s32 destroy_marked_units_objective_descriptor(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    s32 trigger_area_objective_descriptor(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK field_view_marker_effects_create_for_slot(M2C_UNK, M2C_UNK);
    s32 manual_completion_objective_descriptor(M2C_UNK, M2C_UNK);
    M2C_UNK field_view_marker_effects_remove_for_slot(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_timer_mark_finished_by_event_id(M2C_UNK, M2C_UNK);
    M2C_UNK remove_sprites_by_id(M2C_UNK, M2C_UNK);
    M2C_UNK script_queue_effect_for_unrelated_team();
    M2C_UNK spawn_puzzle_targets(M2C_UNK);
    M2C_UNK count_other_team_units_by_category(M2C_UNK, M2C_UNK);
    M2C_UNK clear_puzzle_targets(M2C_UNK);
    M2C_UNK script_show_team_won_message();
    extern s32 g_script_sprite_manager;
    extern s32 g_script_event_queue;
    u8 textPos1995[8], textPos1998[8], textPos1416[8], textPos2001A[8];
    u8 textPos2001B[8], textPos2007[8], textPos2004[8], spare[8];
    s32 found7, found1, found16, found5;
    s32 spriteManager;
    s32 spriteManager2;
    switch (event) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        script_set_team_state_flag_a(2, 1);
        scripting_macros_set_team_dir_effect_value(0, 2000);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_items_objective_descriptor(133, 1995, 10), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(139, 1995, 13, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(138, 1995, 22), 1);
        field_view_marker_effects_create_for_slot(10, 2);
        schedule_script_event(g_script_event_queue, 132, 2000, 0, 0, 0);
        break;
    case 132:
        make_board_pos(textPos1995, 0, 0);
        show_message(1995, textPos1995, 4000);
        break;
    case 133:
        ((ClassOV074 *)self)->m7(2);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, protect_marked_units_objective_descriptor(143, 1321, 11, 1), 1);
        spriteManager2 = g_script_sprite_manager;
        script_sprite_add(spriteManager2, timer_objective_descriptor(141, 1998, 142), 0);
        schedule_script_event(g_script_event_queue, 142, 300000, 0, 0, 1);
        schedule_script_event(g_script_event_queue, 134, 120000, 0, 0, 0);
        make_board_pos(textPos1998, 0, 0);
        show_message(1998, textPos1998, 4000);
        schedule_script_event(g_script_event_queue, 148, 4500, 0, 0, 0);
        break;
    case 148:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(149, 1416), 0);
        make_board_pos(textPos1416, 0, 0);
        show_message(1416, textPos1416, 4000);
        break;
    case 3:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(137, 1998, 12, 20), 1);
        break;
    case 138:
        kill_marked_timer_event_queue(14);
        break;
    case 137:
        if (get_sprite_state(g_script_sprite_manager, 138) == 0)
            ((ClassOV074 *)self)->m7(4);
        break;
    case 139:
        schedule_script_event(g_script_event_queue, 140, 1500, 0, 0, 0);
        break;
    case 140:
        ((ClassOV074 *)self)->m7(6);
        break;
    case 7:
        field_view_marker_effects_remove_for_slot(10, 2);
        break;
    case 134:
        ((ClassOV074 *)self)->m7(14);
        ((ClassOV074 *)self)->m7(16);
        break;
    case 15:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(135, 1995, 26), 1);
        break;
    case 17:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(136, 1995, 28), 1);
        break;
    case 135:
        ((ClassOV074 *)self)->m7(18);
        break;
    case 136:
        ((ClassOV074 *)self)->m7(20);
        break;
    case 143:
        scripting_macros_timer_mark_finished_by_event_id(g_script_event_queue, 142);
        remove_sprites_by_id(g_script_sprite_manager, 141);
        script_queue_effect_for_unrelated_team();
        break;
    case 141:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(147, 0, 11, 20), 1);
        ((ClassOV074 *)self)->m7(8);
        make_board_pos(textPos2001A, 0, 0);
        show_message(2001, textPos2001A, 4000);
        break;
    case 9:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(144, 2001, 9, 20), 0);
        spawn_puzzle_targets(9);
        make_board_pos(textPos2001B, 0, 0);
        show_message(2001, textPos2001B, 4000);
        break;
    case 146:
        scripting_macros_timer_mark_finished_by_event_id(g_script_event_queue, 145);
        remove_sprites_by_id(g_script_sprite_manager, 144);
        script_queue_effect_for_unrelated_team();
        break;
    case 147:
        script_queue_effect_for_unrelated_team();
        break;
    case 144:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(150, 2007, 24), 0);
        make_board_pos(textPos2007, 0, 0);
        show_message(2007, textPos2007, 4000);
        spawn_puzzle_targets(15);
        field_view_marker_effects_create_for_slot(15, 3);
        schedule_script_event(g_script_event_queue, 154, 100, 0, 0, 0);
        break;
    case 154:
        found7 = count_other_team_units_by_category(0, 7);
        found1 = count_other_team_units_by_category(0, 1);
        found16 = count_other_team_units_by_category(0, 16);
        found5 = count_other_team_units_by_category(0, 5);
        if (!found7 && !found1 && !found16 && !found5)
            ((ClassOV074 *)self)->m7(12);
        else
            schedule_script_event(g_script_event_queue, 153, 100, 0, 0, 0);
        ((ClassOV074 *)self)->m7(10);
        break;
    case 151:
        found7 = count_other_team_units_by_category(0, 7);
        found1 = count_other_team_units_by_category(0, 1);
        found16 = count_other_team_units_by_category(0, 16);
        found5 = count_other_team_units_by_category(0, 5);
        if (!found7 && !found1 && !found16 && !found5) {
            make_board_pos(textPos2004, 0, 0);
            show_message(2004, textPos2004, 4000);
            schedule_script_event(g_script_event_queue, 152, 4000, 0, 0, 0);
        } else
            schedule_script_event(g_script_event_queue, 153, 100, 0, 0, 0);
        break;
    case 13:
        schedule_script_event(g_script_event_queue, 153, 100, 0, 0, 0);
        break;
    case 153:
        schedule_script_event(g_script_event_queue, 151, 30000, 0, 0, 0);
        break;
    case 152:
        script_queue_effect_for_unrelated_team();
        break;
    case 150:
        clear_puzzle_targets(15);
        script_show_team_won_message();
        break;
    default:
        if (0) {
            script_set_team_state_flag_a(1, 1);
            script_set_team_state_flag_a(2, 1);
            scripting_macros_set_team_dir_effect_value(0, 2000);
            scripting_macros_set_squad_ai_state_flag61(1, 0);
            script_enemy_teams(1, 2);
            script_enemy_teams(2, 1);
        }
        break;
    }
    user_map_apply_floor_events(self, event);
}
#pragma cplusplus off
/* Registers overlay 074's entry-point trampoline as the active overlay entry point
 * through overlay_entry_point_set, so overlay events reach ov074_target_dispatch.
 * NOTE (same execution): every ovNNN register stub is this same one-call
 * overlay_entry_point_set sequence, each passing its own overlay's entry thunk
 * (e.g. ov010_register_entry_point, ov011_register_entry_point). */
void func_ov074_0216a820(void) {
    void ov074_entry_point(void);
    overlay_entry_point_set(&ov074_entry_point);
}
