/* 3 functions from 0x0216A2E0 to 0x0216A798 (ov070), found by ds-decomp. */
#include "common.h"

/* Readability aliases: rename_symbol is currently blocked project-wide by a stale
 * DB entry, so expose the game's intended names as macros until it is unblocked. */
#define ov070_register_entry_point func_ov070_0216a788
#define ov070_overlay_entry func_ov070_0216a2e0

#pragma cplusplus on
class Ov070Callback {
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
/* Overlay 070 entry veneer: tail-branches to the overlay's event dispatcher,
 * func_ov070_0216a2e8 (see the ov070_overlay_entry alias).
 * NOTE (same execution): every overlay entry veneer is this same two-instruction
 * tail branch to its own dispatcher.
 */
void func_ov070_0216a2e0(void) {
    void func_ov070_0216a2e8(int, int);
    ((void (*)())func_ov070_0216a2e8)();
}

#pragma cplusplus on
extern "C"
/* Same execution as the original: every body, call, constant and data reference
   matches; only the two switch jump tables' scratch-register allocation differs
   (target low table r0 / high table r1 + bhi; build low r1 / high r0 + bls,b). */
void func_ov070_0216a2e8(int arg0, int arg1) {
int user_map_apply_floor_events(int,int), destroy_marked_units_objective_descriptor(int,int,int,int), collect_marked_items_objective_descriptor(int,int,int), manual_completion_objective_descriptor(int,int);
void scripting_macros_set_squad_ai_state_flag61(int,int), spawn_puzzle_targets(int), script_show_team_won_message(void), script_set_team_state_flag_a(int,int), script_enemy_teams(int,int), script_sprite_add(int,int,int);
int get_sprite_state(int,int);
void remove_sprite(int,int), remove_sprites_by_id(int,int), scripting_macros_set_team_dir_effect_value(int,int), schedule_script_event(int,int,int,int,int,int);
void make_board_pos(int *,int,int), show_message(int,int *,int);
extern int g_script_sprite_manager, g_script_event_queue;
int pos[12],n,t;
switch(arg1) {
case 0: script_set_team_state_flag_a(1,1); script_set_team_state_flag_a(2,1); scripting_macros_set_team_dir_effect_value(0,2000); scripting_macros_set_squad_ai_state_flag61(1,0); script_enemy_teams(2,1); script_enemy_teams(1,2); break;
case 1:
t=g_script_sprite_manager; script_sprite_add(t,manual_completion_objective_descriptor(149,1973),0);
t=g_script_sprite_manager; script_sprite_add(t,manual_completion_objective_descriptor(142,1982),0);
t=g_script_sprite_manager; script_sprite_add(t,destroy_marked_units_objective_descriptor(144,1861,9,20),1);
t=g_script_sprite_manager; script_sprite_add(t,destroy_marked_units_objective_descriptor(145,1861,10,20),1);
t=g_script_sprite_manager; script_sprite_add(t,destroy_marked_units_objective_descriptor(146,1861,11,20),1);
spawn_puzzle_targets(9); spawn_puzzle_targets(10); spawn_puzzle_targets(11); schedule_script_event(g_script_event_queue,132,2000,0,0,0); break;
case 132: make_board_pos(&pos[10],0,0); show_message(1973,&pos[10],4000); schedule_script_event(g_script_event_queue,133,4500,0,0,0); break;
case 133: make_board_pos(&pos[8],0,0); show_message(1982,&pos[8],4000); break;
case 134: t=g_script_sprite_manager; script_sprite_add(t,destroy_marked_units_objective_descriptor(144,1861,9,20),0); break;
case 135: t=g_script_sprite_manager; script_sprite_add(t,destroy_marked_units_objective_descriptor(145,1861,10,20),0); break;
case 136: t=g_script_sprite_manager; script_sprite_add(t,destroy_marked_units_objective_descriptor(146,1861,11,20),0); break;
case 3: ((Ov070Callback *)arg0)->call(2); schedule_script_event(g_script_event_queue,147,100,0,0,0); break;
case 144: t=g_script_sprite_manager; script_sprite_add(t,collect_marked_items_objective_descriptor(139,1970,12),0); break;
case 5: ((Ov070Callback *)arg0)->call(4); schedule_script_event(g_script_event_queue,147,100,0,0,0); break;
case 145: t=g_script_sprite_manager; script_sprite_add(t,collect_marked_items_objective_descriptor(140,1970,13),0); break;
case 7: ((Ov070Callback *)arg0)->call(6); schedule_script_event(g_script_event_queue,147,100,0,0,0); break;
case 146: t=g_script_sprite_manager; script_sprite_add(t,collect_marked_items_objective_descriptor(141,1970,14),0); break;
case 147: n=0; if(get_sprite_state(g_script_sprite_manager,144)) n++; if(get_sprite_state(g_script_sprite_manager,145)) n++; if(get_sprite_state(g_script_sprite_manager,146)) n++;
if(n==1) { remove_sprite(g_script_sprite_manager,149); remove_sprites_by_id(g_script_sprite_manager,149); t=g_script_sprite_manager; script_sprite_add(t,manual_completion_objective_descriptor(150,1976),0); make_board_pos(&pos[6],0,0); show_message(1976,&pos[6],4000); }
else if(n==2) { remove_sprite(g_script_sprite_manager,150); remove_sprites_by_id(g_script_sprite_manager,150); t=g_script_sprite_manager; script_sprite_add(t,manual_completion_objective_descriptor(148,1979),0); make_board_pos(&pos[4],0,0); show_message(1979,&pos[4],4000); } else if(n==3) remove_sprite(g_script_sprite_manager,148); break;
case 139: schedule_script_event(g_script_event_queue,138,100,0,0,0); break;
case 140: schedule_script_event(g_script_event_queue,138,100,0,0,0); break;
case 141: schedule_script_event(g_script_event_queue,138,100,0,0,0); break;
case 138: n=0; if(get_sprite_state(g_script_sprite_manager,139)) n++; if(get_sprite_state(g_script_sprite_manager,140)) n++; if(get_sprite_state(g_script_sprite_manager,141)) n += 1;
if(n==1) { remove_sprite(g_script_sprite_manager,142); remove_sprites_by_id(g_script_sprite_manager,142); t=g_script_sprite_manager; script_sprite_add(t,manual_completion_objective_descriptor(143,1985),0); make_board_pos(&pos[2],0,0); show_message(1985,&pos[2],4000); }
else if(n==2) { remove_sprite(g_script_sprite_manager,143); remove_sprites_by_id(g_script_sprite_manager,143); t=g_script_sprite_manager; script_sprite_add(t,manual_completion_objective_descriptor(137,1988),0); make_board_pos(&pos[0],0,0); show_message(1988,&pos[0],4000); } else if(n==3) remove_sprite(g_script_sprite_manager,137); break;
default: script_show_team_won_message(); break;
}
goto done;
done: user_map_apply_floor_events(arg0,arg1);
}
#pragma cplusplus off

#pragma thumb on
/* Installs overlay 070's entry-point thunk as the active overlay entry point via
 * overlay_entry_point_set. NOTE (same execution): every other ovNNN register veneer
 * (ov006_overlay_register, ov007_register_entry_point, ov012_register_entry_point,
 * func_ov090_0216a4ec, ...) runs the same one-call sequence, each passing its own
 * overlay's dispatch thunk. Intended name: ov070_register_entry_point. */
void func_ov070_0216a788(void) {
    overlay_entry_point_set(&ov070_overlay_entry);
}
