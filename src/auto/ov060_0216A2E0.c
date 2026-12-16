/* 3 functions from 0x0216A2E0 to 0x0216ABC0 (ov060), found by ds-decomp. */
#include "common.h"

/* Readable aliases (rename_symbol is blocked by a stale DB entry): */
#define ov060_entry_point func_ov060_0216a2e0

#pragma thumb on
/* Overlay 060 entry point: a linker-style veneer that tail-branches to
 * func_ov060_0216a2e8, the overlay's event dispatcher, leaving the owner and
 * event id in r0/r1 untouched.
 * Same execution as the other overlay entry veneers (ov058/ov059 and the rest):
 * one indirect tail branch through r3 with no argument setup. */
void func_ov060_0216a2e0(void) {
    void func_ov060_0216a2e8();
    func_ov060_0216a2e8();
}

void func_ov060_0216a2e8(void *arg0, s32 arg1) {
    void user_map_apply_floor_events(void *, s32);
    void script_queue_effect_for_unrelated_team(void);
    void script_show_team_won_message(void);
    s32 get_sprite_state(s32, s32);
    void remove_sprite(s32, s32);
    void remove_sprites_by_id(s32, s32);
    void clear_puzzle_targets(s32);
    void script_set_team_state_flag_a(s32, s32);
    void script_set_team_state_flag_b(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_sprite_add(s32, s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void make_board_pos(void *, s32, s32);
    void show_message(s32, void *, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 create_units_objective_descriptor(s32, s32, s32, s32, s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    s32 manual_completion_objective_descriptor(s32, s32);
    void field_view_marker_effects_create_for_slot(s32, s32);
    void spawn_puzzle_targets(s32);
    void scripting_macros_set_ai_area_target_for_slot(s32, s32);
    void mission_base_setup_ai_group(s32, s32);
    void scripting_macros_set_squad_group_order_flags(s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags_alt(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags(s32, s32);
    void scripting_macros_set_ai_request_count(s32, s32);
    void scripting_macros_set_ai_request_count_direct(s32, s32);
    void kill_marked_timer_event_queue(s32);
    void schedule_script_event(s32, s32, s32, s32, s32, s32);
    extern s32 g_script_sprite_manager;
    extern s32 g_script_event_queue;
    u8 buf[56];
    s32 temp;
#pragma cplusplus on
    class Ov060Virtual {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void method(s32);
    };
    switch (arg1) {
    case 0:
        script_set_team_state_flag_a(1, 1); script_set_team_state_flag_a(2, 1);
        script_enemy_teams(0, 2); script_enemy_teams(1, 2);
        script_set_team_state_flag_b(2, 0); scripting_macros_set_team_dir_effect_value(0, 3000); break;
    case 1:
        temp = g_script_sprite_manager;
        script_sprite_add(temp, create_units_objective_descriptor(141, 884, 0, 7, 1, 0), 0);
        spawn_puzzle_targets(14);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, trigger_area_objective_descriptor(138, 1410, 42), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(133, 884, 20, 20), 1);
        field_view_marker_effects_create_for_slot(14, 5);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        make_board_pos(buf + 48, 0, 0);
        show_message(884, buf + 48, 4000);
        break;
    case 132:
        break;
    case 133:
        script_queue_effect_for_unrelated_team();
        break;
    case 134:
    case 136:
        break;
    case 138:
        ((Ov060Virtual *)arg0)->method(32);
        break;
    case 140:
        if (get_sprite_state(g_script_sprite_manager, 141) == 0)
            break;
        if (get_sprite_state(g_script_sprite_manager, 144) == 0)
            break;
        if (get_sprite_state(g_script_sprite_manager, 142) == 0)
            break;
        if (get_sprite_state(g_script_sprite_manager, 143) == 0)
            break;
        remove_sprite(g_script_sprite_manager, 139);
        break;
    case 141:
        clear_puzzle_targets(14);
        remove_sprites_by_id(g_script_sprite_manager, 133);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, create_units_objective_descriptor(142, 887, 0, 10, 1, 1), 0);
        make_board_pos(buf + 40, 0, 0);
        show_message(887, buf + 40, 4000);
        break;
    case 142:
        temp = g_script_sprite_manager;
        script_sprite_add(temp, create_units_objective_descriptor(144, 890, 0, 11, 1, 1), 0);
        make_board_pos(buf + 32, 0, 0);
        show_message(890, buf + 32, 4000);
        break;
    case 144:
        temp = g_script_sprite_manager;
        script_sprite_add(temp, create_units_objective_descriptor(143, 896, 0, 8, 1, 1), 0);
        make_board_pos(buf + 24, 0, 0);
        show_message(896, buf + 24, 4000);
        break;
    case 143:
        ((Ov060Virtual *)arg0)->method(36);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, trigger_area_objective_descriptor(145, 1410, 40), 0);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, trigger_area_objective_descriptor(160, 1410, 44), 1);
        make_board_pos(buf + 16, 0, 0);
        show_message(1410, buf + 16, 4000);
        break;
    case 139:
        schedule_script_event(g_script_event_queue, 140, 250, 0, 0, 0);
        break;
    case 145:
        spawn_puzzle_targets(19);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, create_units_objective_descriptor(146, 197 * 4, 0, 17, 1, 1), 0);
        make_board_pos(buf + 8, 0, 0);
        show_message(197 * 4, buf + 8, 4000);
        break;
    case 146:
        temp = g_script_sprite_manager;
        script_sprite_add(temp, manual_completion_objective_descriptor(135, 1419), 0);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(137, 1419, 9, 20), 1);
        scripting_macros_set_ai_area_target_for_slot(1, 9);
        clear_puzzle_targets(19);
        ((Ov060Virtual *)arg0)->method(2);
        ((Ov060Virtual *)arg0)->method(4);
        ((Ov060Virtual *)arg0)->method(6);
        ((Ov060Virtual *)arg0)->method(8);
        ((Ov060Virtual *)arg0)->method(38);
        ((Ov060Virtual *)arg0)->method(30);
        make_board_pos(buf, 0, 0);
        show_message(1419, buf, 4000);
        schedule_script_event(g_script_event_queue, 148, 1500, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 171, 240000, 0, 0, 0);
        break;
    case 31:
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(165, 1419, 29, 20), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(166, 1419, 30, 20), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(167, 1419, 31, 20), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(168, 1419, 32, 20), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(169, 1419, 33, 20), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(170, 1419, 34, 20), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(172, 1419, 28, 20), 1);
        break;
    case 135:
        script_show_team_won_message();
        break;
    case 164:
        if (get_sprite_state(g_script_sprite_manager, 165) == 0)
            break;
        if (get_sprite_state(g_script_sprite_manager, 166) == 0)
            break;
        if (get_sprite_state(g_script_sprite_manager, 167) == 0)
            break;
        if (get_sprite_state(g_script_sprite_manager, 168) == 0)
            break;
        if (get_sprite_state(g_script_sprite_manager, 169) == 0)
            break;
        if (get_sprite_state(g_script_sprite_manager, 170) == 0)
            break;
        remove_sprite(g_script_sprite_manager, 135);
        break;
    case 172:
        schedule_script_event(g_script_event_queue, 164, 500, 0, 0, 0);
        break;
    case 165:
        kill_marked_timer_event_queue(29);
        schedule_script_event(g_script_event_queue, 164, 500, 0, 0, 0);
        break;
    case 166:
        kill_marked_timer_event_queue(30);
        schedule_script_event(g_script_event_queue, 164, 500, 0, 0, 0);
        break;
    case 167:
        kill_marked_timer_event_queue(31);
        schedule_script_event(g_script_event_queue, 164, 500, 0, 0, 0);
        break;
    case 168:
        kill_marked_timer_event_queue(32);
        schedule_script_event(g_script_event_queue, 164, 500, 0, 0, 0);
        break;
    case 169:
        kill_marked_timer_event_queue(33);
        schedule_script_event(g_script_event_queue, 164, 500, 0, 0, 0);
        break;
    case 170:
        kill_marked_timer_event_queue(34);
        schedule_script_event(g_script_event_queue, 164, 500, 0, 0, 0);
        break;
    case 137:
        script_queue_effect_for_unrelated_team();
        break;
    case 163:
        script_show_team_won_message();
        break;
    case 147:
        clear_puzzle_targets(15);
        break;
    case 148:
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(149, 1419, 11, 20), 1);
        break;
    case 151:
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(152, 1419, 12, 20), 1);
        break;
    case 154:
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(155, 1419, 13, 20), 1);
        break;
    case 149:
        schedule_script_event(g_script_event_queue, 150, 45000, 0, 0, 0);
        break;
    case 150:
        if (get_sprite_state(g_script_sprite_manager, 165) == 0)
            ((Ov060Virtual *)arg0)->method(10);
        if (get_sprite_state(g_script_sprite_manager, 166) == 0)
            ((Ov060Virtual *)arg0)->method(12);
        if (get_sprite_state(g_script_sprite_manager, 167) == 0)
            ((Ov060Virtual *)arg0)->method(14);
        if (get_sprite_state(g_script_sprite_manager, 168) == 0)
            ((Ov060Virtual *)arg0)->method(16);
        schedule_script_event(g_script_event_queue, 151, 1500, 0, 0, 0);
        break;
    case 152:
        schedule_script_event(g_script_event_queue, 153, 45000, 0, 0, 0);
        break;
    case 153:
        if (get_sprite_state(g_script_sprite_manager, 165) == 0)
            ((Ov060Virtual *)arg0)->method(18);
        if (get_sprite_state(g_script_sprite_manager, 166) == 0)
            ((Ov060Virtual *)arg0)->method(20);
        if (get_sprite_state(g_script_sprite_manager, 167) == 0)
            ((Ov060Virtual *)arg0)->method(22);
        if (get_sprite_state(g_script_sprite_manager, 168) == 0)
            ((Ov060Virtual *)arg0)->method(24);
        schedule_script_event(g_script_event_queue, 154, 1500, 0, 0, 0);
        break;
    case 155:
        schedule_script_event(g_script_event_queue, 156, 15000, 0, 0, 0);
        break;
    case 156:
        scripting_macros_set_team_dir_effect_value(1, 5000);
        mission_base_setup_ai_group(1, 20);
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_squad_ai_setup_flags_alt(1, 1);
        scripting_macros_set_squad_ai_setup_flags(1, 0);
        scripting_macros_set_ai_request_count(1, 2);
        scripting_macros_set_ai_request_count_direct(1, 4);
        break;
    case 171:
        if (get_sprite_state(g_script_sprite_manager, 169) == 0)
            ((Ov060Virtual *)arg0)->method(26);
        if (get_sprite_state(g_script_sprite_manager, 170) == 0)
            ((Ov060Virtual *)arg0)->method(28);
        break;
    case 157:
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(159, 0, 10, 20), 1);
        break;
    case 158:
        break;
    case 159:
        temp = g_script_sprite_manager;
        script_sprite_add(temp, manual_completion_objective_descriptor(163, 1340), 1);
        scripting_macros_set_team_dir_effect_value(1, 5000);
        field_view_marker_effects_create_for_slot(27, 4);
        field_view_marker_effects_create_for_slot(26, 4);
        spawn_puzzle_targets(29);
        spawn_puzzle_targets(30);
        spawn_puzzle_targets(31);
        spawn_puzzle_targets(32);
        spawn_puzzle_targets(33);
        spawn_puzzle_targets(34);
        break;
    case 160:
        kill_marked_timer_event_queue(21);
        ((Ov060Virtual *)arg0)->method(34);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(161, 1416, 25, 20), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(162, 1416, 24, 20), 1);
        break;
    case 161:
        kill_marked_timer_event_queue(22);
        break;
    case 162:
        kill_marked_timer_event_queue(23);
        break;
    }
    user_map_apply_floor_events(arg0, arg1);
#pragma cplusplus reset
}

#pragma thumb on
/* Installs overlay 060's entry-point thunk (func_ov060_0216a2e0) as the active
 * overlay entry point via overlay_entry_point_set, so events reach
 * func_ov060_0216a2e8. NOTE (same execution): every ovNNN overlay register stub
 * runs the same one-call overlay_entry_point_set sequence; only the entry thunk
 * passed to it differs. */
void func_ov060_0216abb0(void) {
    overlay_entry_point_set(&func_ov060_0216a2e0);
}
