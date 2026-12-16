/* 3 functions from 0x0216A2E0 to 0x0216AC18 (ov031), found by ds-decomp. */
#include "common.h"

extern s32 g_script_sprite_manager;
extern s32 g_script_event_queue;

#pragma cplusplus on
struct Func0216a2e8Object {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void method(s32);
};
extern "C" static inline void call_vmethod_0216a2e8(void *obj) {
    ((Func0216a2e8Object *)obj)->method(2);
}
#pragma cplusplus off

/* Overlay 031 entry point and the event dispatcher it trampolines to. */
#define ov031_overlay_entry func_ov031_0216a2e0
#define ov031_event_dispatch func_ov031_0216a2e8
#pragma thumb on
/* Overlay 031 entry trampoline: tail-forwards the caller's context pointer and event id
 * to ov031_event_dispatch, overlay 031's event dispatcher.
 * NOTE (same execution): every ovNNN overlay entry trampoline is the same tail-forward
 * to its own overlay's event dispatcher; only the dispatch target differs. */
void func_ov031_0216a2e0(void) {
    void ov031_event_dispatch();
    ov031_event_dispatch();
}

s32 manual_completion_objective_descriptor(s32, s32);
s32 collect_marked_units_objective_descriptor(s32, s32, s32, s32);
s32 protect_marked_units_objective_descriptor(s32, s32, s32, s32);
void spawn_puzzle_targets(s32);
void schedule_script_event(s32, s32, s32, s32, s32, s32);
void make_board_pos(void *, s32, s32);
void show_message(s32, void *, s32);
void user_map_apply_floor_events(void *, s32);
void script_set_team_state_flag_a(s32, s32);
void script_enemy_teams(s32, s32);
void script_set_team_state_flag_b(s32, s32);
void scripting_macros_set_team_dir_effect_value(s32, s32);
void remove_sprites_by_id(s32, s32);
void remove_sprite(s32, s32);
s32 get_sprite_state(s32, s32);
void script_sprite_add(s32, s32, s32);
void scripting_macros_set_squad_group_order_flags(s32, s32);
void scripting_macros_set_ai_unit_request(s32, s32, s32, s32);
void scripting_macros_set_ai_request_count(s32, s32);
void scripting_macros_set_ai_request_count_direct(s32, s32);
void scripting_macros_set_ai_area_target_for_slot(s32, s32);
s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
void clear_puzzle_targets(s32);
void set_slot_group_unit_factions(s32, s32);
void script_queue_effect_for_unrelated_team(void);
void script_show_team_won_message(void);
#pragma thumb on
void schedule_script_event(s32, s32, s32, s32, s32, s32);
void make_board_pos(void *, s32, s32);
#pragma thumb on
extern void call_vmethod_0216a2e8(void *);
void func_ov031_0216a2e8(void *arg0, s32 arg1) {
    s32 t;
    s32 n;
    u32 c1[2];
    u32 t1[2];
    u32 t2[2];
    u32 t3[2];
    u32 t4[2];
    u32 t5[2];
    u32 t6[2];
    u32 t7[2];
    u32 t8[2];
    u32 t9[2];
    u32 c3[2];

    /* Same execution as the original dispatcher: cases 145-154 all queue the
     * unrelated-team effect, and the n == 10 path calls virtual method slot 7
     * with argument 2 before the common event tail. */
    switch(arg1) {
    case 0:
    script_set_team_state_flag_a(1,1);script_set_team_state_flag_a(2,1);scripting_macros_set_team_dir_effect_value(0,1000);
    script_enemy_teams(0,2);script_enemy_teams(2,0);script_enemy_teams(1,2);script_enemy_teams(2,1);script_set_team_state_flag_b(2,0);break;
    case 1:
    t=g_script_sprite_manager;script_sprite_add(t,manual_completion_objective_descriptor(133,2285),0);
    t=g_script_sprite_manager;script_sprite_add(t,collect_marked_units_objective_descriptor(135,0,11,1),1);
    t=g_script_sprite_manager;script_sprite_add(t,protect_marked_units_objective_descriptor(145,0,11,1),1);
    t=g_script_sprite_manager;script_sprite_add(t,collect_marked_units_objective_descriptor(136,0,12,1),1);
    t=g_script_sprite_manager;script_sprite_add(t,protect_marked_units_objective_descriptor(146,0,12,1),1);
    t=g_script_sprite_manager;script_sprite_add(t,collect_marked_units_objective_descriptor(137,0,13,1),1);
    t=g_script_sprite_manager;script_sprite_add(t,protect_marked_units_objective_descriptor(147,0,13,1),1);
    t=g_script_sprite_manager;script_sprite_add(t,collect_marked_units_objective_descriptor(138,0,14,1),1);
    t=g_script_sprite_manager;script_sprite_add(t,protect_marked_units_objective_descriptor(148,0,14,1),1);
    t=g_script_sprite_manager;script_sprite_add(t,collect_marked_units_objective_descriptor(139,0,15,1),1);
    t=g_script_sprite_manager;script_sprite_add(t,protect_marked_units_objective_descriptor(149,0,15,1),1);
    t=g_script_sprite_manager;script_sprite_add(t,collect_marked_units_objective_descriptor(140,0,16,1),1);
    t=g_script_sprite_manager;script_sprite_add(t,protect_marked_units_objective_descriptor(150,0,16,1),1);
    t=g_script_sprite_manager;script_sprite_add(t,collect_marked_units_objective_descriptor(141,0,17,1),1);
    t=g_script_sprite_manager;script_sprite_add(t,protect_marked_units_objective_descriptor(151,0,17,1),1);
    t=g_script_sprite_manager;script_sprite_add(t,collect_marked_units_objective_descriptor(142,0,18,1),1);
    t=g_script_sprite_manager;script_sprite_add(t,protect_marked_units_objective_descriptor(152,0,18,1),1);
    t=g_script_sprite_manager;script_sprite_add(t,collect_marked_units_objective_descriptor(143,0,19,1),1);
    t=g_script_sprite_manager;script_sprite_add(t,protect_marked_units_objective_descriptor(153,0,19,1),1);
    t=g_script_sprite_manager;script_sprite_add(t,collect_marked_units_objective_descriptor(144,0,20,1),1);
    t=g_script_sprite_manager;script_sprite_add(t,protect_marked_units_objective_descriptor(154,0,20,1),1);
    spawn_puzzle_targets(11);spawn_puzzle_targets(12);spawn_puzzle_targets(13);spawn_puzzle_targets(14);spawn_puzzle_targets(15);
    spawn_puzzle_targets(16);spawn_puzzle_targets(17);spawn_puzzle_targets(18);spawn_puzzle_targets(19);spawn_puzzle_targets(20);
    func_020f2a50(c1,0,0);show_message(2285,c1,6000);schedule_script_event(g_script_event_queue,132,500,0,0,0);break;
    case 135:
    remove_sprites_by_id(g_script_sprite_manager,145); clear_puzzle_targets(11); set_slot_group_unit_factions(2,11); schedule_script_event(g_script_event_queue,134,100,0,0,0); break;
    case 136:
    remove_sprites_by_id(g_script_sprite_manager,146); clear_puzzle_targets(12); set_slot_group_unit_factions(2,12); schedule_script_event(g_script_event_queue,134,100,0,0,0); break;
    case 137:
    remove_sprites_by_id(g_script_sprite_manager,147); clear_puzzle_targets(13); set_slot_group_unit_factions(2,13); schedule_script_event(g_script_event_queue,134,100,0,0,0); break;
    case 138:
    remove_sprites_by_id(g_script_sprite_manager,148); clear_puzzle_targets(14); set_slot_group_unit_factions(2,14); schedule_script_event(g_script_event_queue,134,100,0,0,0); break;
    case 139:
    remove_sprites_by_id(g_script_sprite_manager,149); clear_puzzle_targets(15); set_slot_group_unit_factions(2,15); schedule_script_event(g_script_event_queue,134,100,0,0,0); break;
    case 140:
    remove_sprites_by_id(g_script_sprite_manager,150); clear_puzzle_targets(16); set_slot_group_unit_factions(2,16); schedule_script_event(g_script_event_queue,134,100,0,0,0); break;
    case 141:
    remove_sprites_by_id(g_script_sprite_manager,151); clear_puzzle_targets(17); set_slot_group_unit_factions(2,17); schedule_script_event(g_script_event_queue,134,100,0,0,0); break;
    case 142:
    remove_sprites_by_id(g_script_sprite_manager,152); clear_puzzle_targets(18); set_slot_group_unit_factions(2,18); schedule_script_event(g_script_event_queue,134,100,0,0,0); break;
    case 143:
    remove_sprites_by_id(g_script_sprite_manager,153); clear_puzzle_targets(19); set_slot_group_unit_factions(2,19); schedule_script_event(g_script_event_queue,134,100,0,0,0); break;
    case 144:
    remove_sprites_by_id(g_script_sprite_manager,154); clear_puzzle_targets(20); set_slot_group_unit_factions(2,20); schedule_script_event(g_script_event_queue,134,100,0,0,0); break;
    case 145: script_queue_effect_for_unrelated_team(); break;
    case 146: script_queue_effect_for_unrelated_team(); break;
    case 147: script_queue_effect_for_unrelated_team(); break;
    case 148: script_queue_effect_for_unrelated_team(); break;
    case 149: script_queue_effect_for_unrelated_team(); break;
    case 150: script_queue_effect_for_unrelated_team(); break;
    case 151: script_queue_effect_for_unrelated_team(); break;
    case 152: script_queue_effect_for_unrelated_team(); break;
    case 153: script_queue_effect_for_unrelated_team(); break;
    case 154: script_queue_effect_for_unrelated_team(); break;
    case 134:
    n = 0;
    if(get_sprite_state(g_script_sprite_manager,135))n++;
    if(get_sprite_state(g_script_sprite_manager,136))n++;
    if(get_sprite_state(g_script_sprite_manager,137))n++;
    if(get_sprite_state(g_script_sprite_manager,138))n++;
    if(get_sprite_state(g_script_sprite_manager,139))n++;
    if(get_sprite_state(g_script_sprite_manager,140))n++;
    if(get_sprite_state(g_script_sprite_manager,141))n++;
    if(get_sprite_state(g_script_sprite_manager,142))n++;
    if(get_sprite_state(g_script_sprite_manager,143))n++;
    if(get_sprite_state(g_script_sprite_manager,144))n++;
    if(n==1) { remove_sprites_by_id(g_script_sprite_manager,133); t=g_script_sprite_manager; script_sprite_add(t,manual_completion_objective_descriptor(133,2288),0); func_020f2a50(t1,0,0); show_message(2288,t1,4000); }
    else if(n==2) { remove_sprites_by_id(g_script_sprite_manager,133); t=g_script_sprite_manager; script_sprite_add(t,manual_completion_objective_descriptor(133,2291),0); func_020f2a50(t2,0,0); show_message(2291,t2,4000); }
    else if(n==3) { remove_sprites_by_id(g_script_sprite_manager,133); t=g_script_sprite_manager; script_sprite_add(t,manual_completion_objective_descriptor(133,2294),0); func_020f2a50(t3,0,0); show_message(2294,t3,4000); }
    else if(n==4) { remove_sprites_by_id(g_script_sprite_manager,133); t=g_script_sprite_manager; script_sprite_add(t,manual_completion_objective_descriptor(133,2297),0); func_020f2a50(t4,0,0); show_message(2297,t4,4000); }
    else if(n==5) { remove_sprites_by_id(g_script_sprite_manager,133); t=g_script_sprite_manager; script_sprite_add(t,manual_completion_objective_descriptor(133,2300),0); func_020f2a50(t5,0,0); show_message(2300,t5,4000); }
    else if(n==6) { remove_sprites_by_id(g_script_sprite_manager,133); t=g_script_sprite_manager; script_sprite_add(t,manual_completion_objective_descriptor(133,2303),0); func_020f2a50(t6,0,0); show_message(2303,t6,4000); }
    else if(n==7) { remove_sprites_by_id(g_script_sprite_manager,133); t=g_script_sprite_manager; script_sprite_add(t,manual_completion_objective_descriptor(133,2306),0); func_020f2a50(t7,0,0); show_message(2306,t7,4000); }
    else if(n==8) { remove_sprites_by_id(g_script_sprite_manager,133); t=g_script_sprite_manager; script_sprite_add(t,manual_completion_objective_descriptor(133,2309),0); func_020f2a50(t8,0,0); show_message(2309,t8,4000); }
    else if(n==9) { remove_sprites_by_id(g_script_sprite_manager,133); t=g_script_sprite_manager; script_sprite_add(t,manual_completion_objective_descriptor(133,2312),0); func_020f2a50(t9,0,0); show_message(2312,t9,4000); }
    else if(n==10){ remove_sprites_by_id(g_script_sprite_manager,133); t=g_script_sprite_manager; script_sprite_add(t,manual_completion_objective_descriptor(133,2315),0); remove_sprite(g_script_sprite_manager,133);
    call_vmethod_0216a2e8(arg0); } break;
    case 132: break;
    case 3:
    scripting_macros_set_team_dir_effect_value(1,25000);scripting_macros_set_squad_group_order_flags(1,1);scripting_macros_set_ai_unit_request(1,2,4,0);scripting_macros_set_ai_unit_request(1,3,3,0);scripting_macros_set_ai_unit_request(1,4,2,0);
    scripting_macros_set_ai_request_count(1,0);scripting_macros_set_ai_request_count_direct(1,1);scripting_macros_set_ai_area_target_for_slot(1,10);
    t=g_script_sprite_manager;script_sprite_add(t,destroy_marked_units_objective_descriptor(165,2315,9,20),0);
    func_020f2a50(c3,0,0);show_message(2315,c3,4000);break;
    case 165: script_show_team_won_message(); break;
    default: break;
    }
    user_map_apply_floor_events(arg0,arg1);
}
/* Register overlay 031's entry-point trampoline with overlay_entry_point_set so
 * overlay_entry_dispatch routes this overlay's events to it.
 * NOTE (same execution): every other overlay installs its entry point with the same
 * one-call overlay_entry_point_set pattern (e.g. the ov030/ov032/ov090 register
 * functions); only the entry-point address passed differs. */
void func_ov031_0216ac08(void) {
    overlay_entry_point_set(&ov031_overlay_entry);
}
