/* 3 functions from 0x0216A2E0 to 0x0216A934 (ov071), found by ds-decomp. */
#include "common.h"

/* Readability aliases: rename_symbol is blocked project-wide by a stale DB
 * entry, so expose meaningful names as macros over the placeholder symbols. */
#define ov071_register_entry_point func_ov071_0216a924
#define ov071_overlay_entry func_ov071_0216a2e0
#define ov071_script_dispatch func_ov071_0216a2e8
#pragma cplusplus on
class Ov071Callback {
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
/* Overlay 071's entry veneer: forwards straight to the overlay's
 * script-event dispatcher. Intended function name: ov071_overlay_entry.
 * NOTE (same execution): an 8-byte ldr/bx thunk, like every ovNNN entry. */
void func_ov071_0216a2e0(void) {
    void ov071_script_dispatch(void);
    ov071_script_dispatch();
}

void func_ov071_0216a2e8(arg0, arg1) void **arg0; s32 arg1; {
    M2C_UNK user_map_apply_floor_events(void **, s32);
    s32 manual_completion_objective_descriptor(M2C_UNK, s32);
    M2C_UNK scripting_macros_set_squad_team_color(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_ai_area_target_for_slot(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_squad_group_order_flags(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_squad_ai_state_flag61(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_ai_unit_request(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_ai_request_count_direct(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_squad_ai_setup_flags_alt(M2C_UNK, M2C_UNK);
    M2C_UNK spawn_puzzle_targets(M2C_UNK);
    M2C_UNK clear_puzzle_targets(M2C_UNK);
    M2C_UNK script_show_team_won_message();
    M2C_UNK script_set_team_state_flag_a(M2C_UNK, M2C_UNK);
    M2C_UNK script_enemy_teams(M2C_UNK, M2C_UNK);
    M2C_UNK script_sprite_add(s32, s32, M2C_UNK);
    s32 get_sprite_state(s32, M2C_UNK);
    M2C_UNK remove_sprite(s32, M2C_UNK);
    M2C_UNK remove_sprites_by_id(s32, M2C_UNK);
    M2C_UNK scripting_macros_set_team_dir_effect_value(M2C_UNK, s32);
    M2C_UNK schedule_script_event(s32, M2C_UNK, M2C_UNK, s32, s32, s32); M2C_UNK set_slot_group_unit_factions(s32,s32); M2C_UNK script_queue_effect_for_unrelated_team(void);
    M2C_UNK kill_marked_timer_event_queue(M2C_UNK);
    M2C_UNK clear_game_flag_thunk(M2C_UNK);
    M2C_UNK show_message(s32, M2C_UNK *, M2C_UNK);
    M2C_UNK func_020f2a50(M2C_UNK *, M2C_UNK, M2C_UNK);
    extern s32 g_script_sprite_manager;
    extern s32 g_script_event_queue;
    M2C_UNK sp10[2];
    M2C_UNK sp8[2];
    s32 temp_r5, c1, c2; s32 repair_marked_units_objective_descriptor(),protect_marked_units_objective_descriptor(),destroy_marked_units_objective_descriptor(),trigger_area_objective_descriptor();
#pragma cplusplus on
    switch (arg1) {
    case 0:
            script_set_team_state_flag_a(1, 1);
            script_set_team_state_flag_a(2, 1);
            scripting_macros_set_team_dir_effect_value(0, 2500);
            scripting_macros_set_team_dir_effect_value(1, 300);
            script_enemy_teams(0, 2);
            scripting_macros_set_squad_ai_state_flag61(1, 0);
            clear_game_flag_thunk(10);
            clear_game_flag_thunk(16);
            clear_game_flag_thunk(17);
            clear_game_flag_thunk(18);
            clear_game_flag_thunk(19);
        break;
    case 1:
        temp_r5=g_script_sprite_manager;script_sprite_add(temp_r5,manual_completion_objective_descriptor(133,1917),0);
        temp_r5=g_script_sprite_manager;script_sprite_add(temp_r5,repair_marked_units_objective_descriptor(138,1917,9,1),1);
        temp_r5=g_script_sprite_manager;script_sprite_add(temp_r5,protect_marked_units_objective_descriptor(141,1920,9,1),1);
        temp_r5=g_script_sprite_manager;script_sprite_add(temp_r5,repair_marked_units_objective_descriptor(139,1917,10,1),1);
        temp_r5=g_script_sprite_manager;script_sprite_add(temp_r5,protect_marked_units_objective_descriptor(142,1920,10,1),1);
        temp_r5=g_script_sprite_manager;script_sprite_add(temp_r5,repair_marked_units_objective_descriptor(140,1917,11,1),1);
        temp_r5=g_script_sprite_manager;script_sprite_add(temp_r5,protect_marked_units_objective_descriptor(143,1920,11,1),1);
        temp_r5=g_script_sprite_manager;script_sprite_add(temp_r5,destroy_marked_units_objective_descriptor(145,1926,13,20),1);
        temp_r5=g_script_sprite_manager;script_sprite_add(temp_r5,manual_completion_objective_descriptor(147,1917),1);
        temp_r5=g_script_sprite_manager;script_sprite_add(temp_r5,destroy_marked_units_objective_descriptor(151,0,18,20),1);
        temp_r5=g_script_sprite_manager;script_sprite_add(temp_r5,destroy_marked_units_objective_descriptor(152,0,19,20),1);
        temp_r5=g_script_sprite_manager;script_sprite_add(temp_r5,destroy_marked_units_objective_descriptor(153,0,20,20),1);
        temp_r5=g_script_sprite_manager;script_sprite_add(temp_r5,destroy_marked_units_objective_descriptor(158,0,23,20),1);
        temp_r5=g_script_sprite_manager;script_sprite_add(temp_r5,destroy_marked_units_objective_descriptor(159,0,22,20),1);
        temp_r5=g_script_sprite_manager;script_sprite_add(temp_r5,trigger_area_objective_descriptor(157,0,14),1);
        spawn_puzzle_targets(12);schedule_script_event(g_script_event_queue,132,2000, 0, 0, 0);break;
    case 2:
        if(get_sprite_state(g_script_sprite_manager,151))kill_marked_timer_event_queue(21);
        if(get_sprite_state(g_script_sprite_manager,152))kill_marked_timer_event_queue(24);
        if(get_sprite_state(g_script_sprite_manager,153))kill_marked_timer_event_queue(25);
        if(!get_sprite_state(g_script_sprite_manager,133)) {
            scripting_macros_set_squad_group_order_flags(1,1);scripting_macros_set_squad_ai_setup_flags_alt(1,1);scripting_macros_set_ai_unit_request(1,1,3,0);scripting_macros_set_ai_request_count_direct(1,3);scripting_macros_set_ai_area_target_for_slot(1,14);scripting_macros_set_squad_team_color(1,2);
        } break;
    case 132:
        func_020f2a50(sp10, 0, 0);
        show_message(1917, sp10, 4000);
        break;
    case 3: schedule_script_event(g_script_event_queue,154,0x1d4c0, 0, 0, 0); break;
    case 4: schedule_script_event(g_script_event_queue,155,0x1d4c0, 0, 0, 0); break;
    case 5: schedule_script_event(g_script_event_queue,156,0x1d4c0, 0, 0, 0); break;
    case 6: if(!get_sprite_state(g_script_sprite_manager,158)) ((Ov071Callback *)arg0)->call(8); break;
    case 7: if(!get_sprite_state(g_script_sprite_manager,159)) ((Ov071Callback *)arg0)->call(10); break;
    case 146: if(!get_sprite_state(g_script_sprite_manager,158)) ((Ov071Callback *)arg0)->call(12); break;
    case 141: schedule_script_event(g_script_event_queue,144,100, 0, 0, 0); break;
    case 142: schedule_script_event(g_script_event_queue,144,100, 0, 0, 0); break;
    case 143: schedule_script_event(g_script_event_queue,144,100, 0, 0, 0); break;
    case 138: schedule_script_event(g_script_event_queue, 144, 100, 0, 0, 0); break;
    case 139: schedule_script_event(g_script_event_queue, 144, 100, 0, 0, 0); break;
    case 144: schedule_script_event(g_script_event_queue,144,100, 0, 0, 0); break;
    case 145: break;
    case 134: case 135: case 136: break;
    case 140:
 c2=0;c1=c2;
 if(get_sprite_state(g_script_sprite_manager,141))c1++;if(get_sprite_state(g_script_sprite_manager,142))c1++;if(get_sprite_state(g_script_sprite_manager,143))c1++;
 if(get_sprite_state(g_script_sprite_manager,138))c2++;if(get_sprite_state(g_script_sprite_manager,139))c2++;
 if(get_sprite_state(g_script_sprite_manager,140))c2++;
 if(c1==3)remove_sprite(g_script_sprite_manager,147);
 else if(c1==2 && c2==1)remove_sprite(g_script_sprite_manager,133);
 else if(c1==1 && c2==2)remove_sprite(g_script_sprite_manager,133);
 else if(c1==0 && c2==3)remove_sprite(g_script_sprite_manager,133);break;
    case 133:
        if (get_sprite_state(g_script_sprite_manager, 145) == 1) {
            remove_sprite(g_script_sprite_manager, 146);
            script_show_team_won_message();
        } else {
            temp_r5 = g_script_sprite_manager;
            script_sprite_add(temp_r5, manual_completion_objective_descriptor(146, 1926), 0);
            clear_puzzle_targets(12);
            spawn_puzzle_targets(13);
            func_020f2a50(sp8, 0, 0);
            show_message(1926, sp8, 4000);
            if (get_sprite_state(g_script_sprite_manager, 141) == 0) {
                ((Ov071Callback *)arg0)->call(6);
            }
            if (get_sprite_state(g_script_sprite_manager, 142) == 0) {
                ((Ov071Callback *)arg0)->call(2);
            }
            if (get_sprite_state(g_script_sprite_manager, 143) == 0) {
                ((Ov071Callback *)arg0)->call(4);
            }
            remove_sprites_by_id(g_script_sprite_manager, 157);
            kill_marked_timer_event_queue(21);
            kill_marked_timer_event_queue(24);
            kill_marked_timer_event_queue(25);
            scripting_macros_set_team_dir_effect_value(1, 3000);
            scripting_macros_set_squad_group_order_flags(1, 1);
            scripting_macros_set_squad_ai_setup_flags_alt(1, 1);
            scripting_macros_set_ai_unit_request(1, 1, 3, 0);
            scripting_macros_set_ai_request_count_direct(1, 3);
            scripting_macros_set_ai_area_target_for_slot(1, 14);
            scripting_macros_set_squad_team_color(1, 2);
        }
        break;
    case 147: set_slot_group_unit_factions(0,15); break;
    case 148: set_slot_group_unit_factions(0,16); break;
    case 149: set_slot_group_unit_factions(0,17); break;
    case 150: if(get_sprite_state(g_script_sprite_manager,133)) { remove_sprite(g_script_sprite_manager,146); script_show_team_won_message(); } break;
    case 151: script_show_team_won_message(); break;
    case 152: case 153: case 154: case 155: case 156: case 157: case 158: case 159: case 160: break;
    }
#pragma cplusplus reset
    script_queue_effect_for_unrelated_team();
    user_map_apply_floor_events(arg0, arg1);
}

#pragma thumb on
/* Registers overlay 071's entry-point thunk (ov071_overlay_entry) with
 * overlay_entry_point_set so overlay_entry_dispatch routes this overlay's
 * events to it. Intended function name: ov071_register_entry_point.
 * NOTE (same execution): every ovNNN entry-point registration veneer (ov090,
 * ov089, ov001, ...) runs the same one-call sequence, each passing its own
 * overlay's entry thunk. */
void func_ov071_0216a924(void) {
    overlay_entry_point_set(&ov071_overlay_entry);
}
