/* 3 functions from 0x0216A2E0 to 0x0216AE98 (ov054), found by ds-decomp. */
#include "common.h"

#pragma thumb on
/* Overlay 054's entry trampoline: forwards straight to this overlay's event
 * dispatcher.
 * NOTE (same execution): every ovNNN_overlay_entry trampoline is the same
 * one-call tail-forward to its own overlay's event dispatcher; only the
 * target differs. */
void func_ov054_0216a2e0(void) {
    void func_ov054_0216a2e8(void);
    func_ov054_0216a2e8();
}
#pragma cplusplus on
extern "C" void func_ov054_0216a2e8(void *arg0, s32 arg1) {
#pragma optimization_level 3
    class Ov054Virtual {
    public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void method(int);
    };
    void user_map_apply_floor_events(void *, s32);
    void scripting_macros_set_ai_area_target_for_slot(s32, s32);
    void scripting_macros_set_squad_group_order_flags(s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags_alt(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags(s32, s32);
    void mission_base_setup_ai_group(s32, s32);
    void script_show_team_won_message(void);
    void script_queue_effect_for_unrelated_team(void);
    void script_set_team_state_flag_a(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_sprite_add(void *, s32, s32);
    void remove_sprites_by_id(void *, s32);
    void remove_sprite(void *, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void scripting_macros_timer_mark_finished_by_event_id(void *, s32);
    void clear_game_flag_thunk(s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 protect_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 timer_objective_descriptor(s32, s32, s32);
    s32 manual_completion_objective_descriptor(s32, s32);
    s32 get_sprite_state(s32, s32);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    u8 sp10[8];
    u8 sp8[8];
    void *t;

    switch (arg1) {
    case 0:
        scripting_macros_set_team_dir_effect_value(0, 2000);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_squad_ai_state_flag61(2, 0);
        script_set_team_state_flag_a(1, 1);
        script_set_team_state_flag_a(2, 1);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        clear_game_flag_thunk(1);
        break;
    case 1:
        t = g_script_sprite_manager;
        script_sprite_add(t, protect_marked_units_objective_descriptor(136, 1321, 10, 1), 1);
        t = g_script_sprite_manager;
        script_sprite_add(t, timer_objective_descriptor(134, 1056, 135), 0);
        schedule_script_event(g_script_event_queue, 135, 600000, 0, 0, 1);
        schedule_script_event(g_script_event_queue, 133, 1500, 0, 0, 0);
        break;
    case 133:
        make_board_pos(sp10, 0, 0);
        show_message(1056, sp10, 4000);
        scripting_macros_set_ai_area_target_for_slot(1, 25);
        scripting_macros_set_ai_area_target_for_slot(2, 25);
        ((Ov054Virtual *)arg0)->method(2);
        ((Ov054Virtual *)arg0)->method(4);
        ((Ov054Virtual *)arg0)->method(30);
        ((Ov054Virtual *)arg0)->method(32);
        schedule_script_event(g_script_event_queue, 137, 2000, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 142, 45000, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 148, 120000, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 154, 240000, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 162, 360000, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 171, 480000, 0, 0, 0);
        break;
    case 135:
    case 138:
    case 144:
    case 150:
    case 156:
    case 159:
    case 164:
    case 173:
        break;
    case 136:
        scripting_macros_timer_mark_finished_by_event_id(g_script_event_queue, 135);
        remove_sprites_by_id(g_script_sprite_manager, 134);
        script_queue_effect_for_unrelated_team();
        break;
    case 137:
        t = g_script_sprite_manager;
        script_sprite_add(t, manual_completion_objective_descriptor(138, 0), 1);
        t = g_script_sprite_manager;
        script_sprite_add(t, destroy_marked_units_objective_descriptor(139, 0, 21, 20), 1);
        t = g_script_sprite_manager;
        script_sprite_add(t, destroy_marked_units_objective_descriptor(140, 0, 24, 20), 1);
        break;
    case 139:
        schedule_script_event(g_script_event_queue, 141, 100, 0, 0, 0);
        break;
    case 140:
        schedule_script_event(g_script_event_queue, 141, 100, 0, 0, 0);
        break;
    case 141:
        if (get_sprite_state((s32)g_script_sprite_manager, 139) == 0)
            break;
        if (get_sprite_state((s32)g_script_sprite_manager, 140) == 0)
            break;
        remove_sprite(g_script_sprite_manager, 138);
        break;
    case 142:
        ((Ov054Virtual *)arg0)->method(2);
        ((Ov054Virtual *)arg0)->method(4);
        ((Ov054Virtual *)arg0)->method(6);
        ((Ov054Virtual *)arg0)->method(8);
        ((Ov054Virtual *)arg0)->method(30);
        ((Ov054Virtual *)arg0)->method(32);
        ((Ov054Virtual *)arg0)->method(34);
        ((Ov054Virtual *)arg0)->method(36);
        schedule_script_event(g_script_event_queue, 143, 2500, 0, 0, 0);
        break;
    case 143:
        t = g_script_sprite_manager;
        script_sprite_add(t, manual_completion_objective_descriptor(144, 0), 1);
        t = g_script_sprite_manager;
        script_sprite_add(t, destroy_marked_units_objective_descriptor(145, 0, 21, 20), 1);
        t = g_script_sprite_manager;
        script_sprite_add(t, destroy_marked_units_objective_descriptor(146, 0, 24, 20), 1);
        break;
    case 145:
        schedule_script_event(g_script_event_queue, 147, 100, 0, 0, 0);
        break;
    case 146:
        schedule_script_event(g_script_event_queue, 147, 100, 0, 0, 0);
        break;
    case 147:
        if (get_sprite_state((s32)g_script_sprite_manager, 145) == 0)
            break;
        if (get_sprite_state((s32)g_script_sprite_manager, 146) == 0)
            break;
        remove_sprite(g_script_sprite_manager, 144);
        break;
    case 148:
        ((Ov054Virtual *)arg0)->method(10);
        ((Ov054Virtual *)arg0)->method(12);
        ((Ov054Virtual *)arg0)->method(14);
        ((Ov054Virtual *)arg0)->method(16);
        ((Ov054Virtual *)arg0)->method(30);
        ((Ov054Virtual *)arg0)->method(32);
        ((Ov054Virtual *)arg0)->method(34);
        ((Ov054Virtual *)arg0)->method(36);
        schedule_script_event(g_script_event_queue, 149, 2500, 0, 0, 0);
        break;
    case 149:
        t = g_script_sprite_manager;
        script_sprite_add(t, manual_completion_objective_descriptor(150, 0), 1);
        t = g_script_sprite_manager;
        script_sprite_add(t, destroy_marked_units_objective_descriptor(151, 0, 22, 20), 1);
        t = g_script_sprite_manager;
        script_sprite_add(t, destroy_marked_units_objective_descriptor(152, 0, 24, 20), 1);
        break;
    case 151:
        schedule_script_event(g_script_event_queue, 153, 100, 0, 0, 0);
        break;
    case 152:
        schedule_script_event(g_script_event_queue, 153, 100, 0, 0, 0);
        break;
    case 153:
        if (get_sprite_state((s32)g_script_sprite_manager, 151) == 0)
            break;
        if (get_sprite_state((s32)g_script_sprite_manager, 152) == 0)
            break;
        remove_sprite(g_script_sprite_manager, 150);
        break;
    case 154:
        ((Ov054Virtual *)arg0)->method(10);
        ((Ov054Virtual *)arg0)->method(12);
        ((Ov054Virtual *)arg0)->method(14);
        ((Ov054Virtual *)arg0)->method(16);
        ((Ov054Virtual *)arg0)->method(2);
        ((Ov054Virtual *)arg0)->method(4);
        ((Ov054Virtual *)arg0)->method(6);
        ((Ov054Virtual *)arg0)->method(8);
        ((Ov054Virtual *)arg0)->method(30);
        ((Ov054Virtual *)arg0)->method(32);
        ((Ov054Virtual *)arg0)->method(34);
        ((Ov054Virtual *)arg0)->method(36);
        ((Ov054Virtual *)arg0)->method(38);
        schedule_script_event(g_script_event_queue, 155, 2500, 0, 0, 0);
        break;
    case 155:
        t = g_script_sprite_manager;
        script_sprite_add(t, manual_completion_objective_descriptor(156, 0), 1);
        t = g_script_sprite_manager;
        script_sprite_add(t, destroy_marked_units_objective_descriptor(157, 0, 21, 20), 1);
        t = g_script_sprite_manager;
        script_sprite_add(t, destroy_marked_units_objective_descriptor(158, 0, 22, 20), 1);
        t = g_script_sprite_manager;
        script_sprite_add(t, destroy_marked_units_objective_descriptor(160, 0, 24, 20), 1);
        t = g_script_sprite_manager;
        script_sprite_add(t, destroy_marked_units_objective_descriptor(159, 0, 30, 20), 1);
        break;
    case 157:
        schedule_script_event(g_script_event_queue, 161, 100, 0, 0, 0);
        break;
    case 160:
        schedule_script_event(g_script_event_queue, 161, 100, 0, 0, 0);
        break;
    case 158:
        schedule_script_event(g_script_event_queue, 161, 100, 0, 0, 0);
        break;
    case 161:
        if (get_sprite_state((s32)g_script_sprite_manager, 157) == 0)
            break;
        if (get_sprite_state((s32)g_script_sprite_manager, 160) == 0)
            break;
        if (get_sprite_state((s32)g_script_sprite_manager, 158) == 0)
            break;
        if (get_sprite_state((s32)g_script_sprite_manager, 159) == 0)
            break;
        remove_sprite(g_script_sprite_manager, 156);
        break;
    case 162:
        ((Ov054Virtual *)arg0)->method(18);
        ((Ov054Virtual *)arg0)->method(20);
        ((Ov054Virtual *)arg0)->method(22);
        ((Ov054Virtual *)arg0)->method(24);
        ((Ov054Virtual *)arg0)->method(2);
        ((Ov054Virtual *)arg0)->method(4);
        ((Ov054Virtual *)arg0)->method(10);
        ((Ov054Virtual *)arg0)->method(12);
        ((Ov054Virtual *)arg0)->method(30);
        ((Ov054Virtual *)arg0)->method(32);
        ((Ov054Virtual *)arg0)->method(34);
        ((Ov054Virtual *)arg0)->method(36);
        ((Ov054Virtual *)arg0)->method(38);
        ((Ov054Virtual *)arg0)->method(40);
        schedule_script_event(g_script_event_queue, 163, 2500, 0, 0, 0);
        break;
    case 163:
        t = g_script_sprite_manager;
        script_sprite_add(t, manual_completion_objective_descriptor(164, 0), 1);
        t = g_script_sprite_manager;
        script_sprite_add(t, destroy_marked_units_objective_descriptor(165, 0, 21, 20), 1);
        t = g_script_sprite_manager;
        script_sprite_add(t, destroy_marked_units_objective_descriptor(166, 0, 22, 20), 1);
        t = g_script_sprite_manager;
        script_sprite_add(t, destroy_marked_units_objective_descriptor(167, 0, 23, 20), 1);
        t = g_script_sprite_manager;
        script_sprite_add(t, destroy_marked_units_objective_descriptor(168, 0, 24, 20), 1);
        t = g_script_sprite_manager;
        script_sprite_add(t, destroy_marked_units_objective_descriptor(169, 0, 30, 20), 1);
        break;
    case 165:
        schedule_script_event(g_script_event_queue, 170, 100, 0, 0, 0);
        break;
    case 168:
        schedule_script_event(g_script_event_queue, 170, 100, 0, 0, 0);
        break;
    case 166:
        schedule_script_event(g_script_event_queue, 170, 100, 0, 0, 0);
        break;
    case 167:
        schedule_script_event(g_script_event_queue, 170, 100, 0, 0, 0);
        break;
    case 169:
        schedule_script_event(g_script_event_queue, 170, 100, 0, 0, 0);
        break;
    case 170:
        if (get_sprite_state((s32)g_script_sprite_manager, 165) == 0)
            break;
        if (get_sprite_state((s32)g_script_sprite_manager, 168) == 0)
            break;
        if (get_sprite_state((s32)g_script_sprite_manager, 166) == 0)
            break;
        if (get_sprite_state((s32)g_script_sprite_manager, 167) == 0)
            break;
        if (get_sprite_state((s32)g_script_sprite_manager, 169) == 0)
            break;
        remove_sprite(g_script_sprite_manager, 164);
        break;
    case 171:
        ((Ov054Virtual *)arg0)->method(2);
        ((Ov054Virtual *)arg0)->method(4);
        ((Ov054Virtual *)arg0)->method(6);
        ((Ov054Virtual *)arg0)->method(8);
        ((Ov054Virtual *)arg0)->method(10);
        ((Ov054Virtual *)arg0)->method(12);
        ((Ov054Virtual *)arg0)->method(14);
        ((Ov054Virtual *)arg0)->method(16);
        ((Ov054Virtual *)arg0)->method(18);
        ((Ov054Virtual *)arg0)->method(20);
        ((Ov054Virtual *)arg0)->method(28);
        ((Ov054Virtual *)arg0)->method(26);
        ((Ov054Virtual *)arg0)->method(30);
        ((Ov054Virtual *)arg0)->method(32);
        ((Ov054Virtual *)arg0)->method(34);
        ((Ov054Virtual *)arg0)->method(36);
        ((Ov054Virtual *)arg0)->method(38);
        ((Ov054Virtual *)arg0)->method(40);
        schedule_script_event(g_script_event_queue, 172, 2500, 0, 0, 0);
        break;
    case 172:
        t = g_script_sprite_manager;
        script_sprite_add(t, manual_completion_objective_descriptor(173, 0), 1);
        t = g_script_sprite_manager;
        script_sprite_add(t, destroy_marked_units_objective_descriptor(174, 0, 21, 20), 1);
        t = g_script_sprite_manager;
        script_sprite_add(t, destroy_marked_units_objective_descriptor(175, 0, 22, 20), 1);
        t = g_script_sprite_manager;
        script_sprite_add(t, destroy_marked_units_objective_descriptor(176, 0, 23, 20), 1);
        t = g_script_sprite_manager;
        script_sprite_add(t, destroy_marked_units_objective_descriptor(177, 0, 31, 20), 1);
        t = g_script_sprite_manager;
        script_sprite_add(t, destroy_marked_units_objective_descriptor(178, 0, 24, 20), 1);
        t = g_script_sprite_manager;
        script_sprite_add(t, destroy_marked_units_objective_descriptor(179, 0, 30, 20), 1);
        break;
    case 174:
        schedule_script_event(g_script_event_queue, 180, 100, 0, 0, 0);
        break;
    case 178:
        schedule_script_event(g_script_event_queue, 180, 100, 0, 0, 0);
        break;
    case 175:
        schedule_script_event(g_script_event_queue, 180, 100, 0, 0, 0);
        break;
    case 176:
        schedule_script_event(g_script_event_queue, 180, 100, 0, 0, 0);
        break;
    case 179:
        schedule_script_event(g_script_event_queue, 180, 100, 0, 0, 0);
        break;
    case 177:
        schedule_script_event(g_script_event_queue, 180, 100, 0, 0, 0);
        break;
    case 180:
        if (get_sprite_state((s32)g_script_sprite_manager, 174) == 0)
            break;
        if (get_sprite_state((s32)g_script_sprite_manager, 175) == 0)
            break;
        if (get_sprite_state((s32)g_script_sprite_manager, 176) == 0)
            break;
        if (get_sprite_state((s32)g_script_sprite_manager, 177) == 0)
            break;
        if (get_sprite_state((s32)g_script_sprite_manager, 178) == 0)
            break;
        if (get_sprite_state((s32)g_script_sprite_manager, 179) == 0)
            break;
        remove_sprite(g_script_sprite_manager, 173);
        break;
    case 134:
        ((Ov054Virtual *)arg0)->method(46);
        t = g_script_sprite_manager;
        script_sprite_add(t, destroy_marked_units_objective_descriptor(181, 1340, 32, 20), 0);
        make_board_pos(sp8, 0, 0);
        show_message(1340, sp8, 4000);
        scripting_macros_set_team_dir_effect_value(1, 10000);
        scripting_macros_set_team_dir_effect_value(2, 10000);
        mission_base_setup_ai_group(1, 20);
        mission_base_setup_ai_group(2, 20);
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_squad_ai_setup_flags_alt(1, 1);
        scripting_macros_set_squad_ai_setup_flags(1, 0);
        scripting_macros_set_squad_group_order_flags(2, 1);
        scripting_macros_set_squad_ai_state_flag61(2, 0);
        scripting_macros_set_squad_ai_setup_flags_alt(2, 1);
        scripting_macros_set_squad_ai_setup_flags(2, 0);
        break;
    case 181:
        script_show_team_won_message();
        break;
    }
    user_map_apply_floor_events(arg0, arg1);
}
#pragma cplusplus off
#pragma thumb on
/* Installs this overlay's entry trampoline as the active overlay entry point.
 * NOTE (same execution): every ovNNN register veneer is this same one-call
 * overlay_entry_point_set sequence; only the trampoline passed differs. */
void func_ov054_0216ae88(void) {
    overlay_entry_point_set(&func_ov054_0216a2e0);
}
