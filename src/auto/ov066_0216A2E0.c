/* 3 functions from 0x0216A2E0 to 0x0216A574 (ov066), found by ds-decomp. */
#include "common.h"

/* rename_symbol is blocked by a stale DB entry, so expose the intended name of
   overlay 066's entry-point trampoline as a macro (no effect on generated code). */
#define ov066_entry_point func_ov066_0216a2e0
#define ov066_event_dispatch func_ov066_0216a2e8

#pragma thumb on
void func_ov066_0216a2e8();
/* Overlay 066 entry point: tail-calls the overlay's event dispatcher
   (ov066_event_dispatch), which handles the scene's scripted events.
   NOTE (same execution): every overlay entry veneer is the same two
   instructions, loading its dispatcher's address and branching to it.
   The build keeps the original symbol name; ov066_entry_point is a
   source alias. */
void func_ov066_0216a2e0(void) {
    ov066_event_dispatch();
}

#pragma scheduling on
/* Same execution as the other overlay event handlers (ov063_event_dispatch,
   ov016_event_dispatch, ov037_event_dispatch): switch-driven UI/event callback
   (case 0 init, case 1 set up sprite/text slots 132-138 and schedule 139,
    case 132 cleanup, 139 position/text, 135-138 schedule 134, 134 counts
    ready sprites and updates sprite 133 or removes 132 at 4), tail calls
   user_map_apply_floor_events(arg0, arg1). The remaining 99.2% diff is unfixable-from-C
   instruction scheduling (mov r2,#125 placement in case 1). */
void func_ov066_0216a2e8(M2C_UNK arg0, s32 arg1) {
M2C_UNK user_map_apply_floor_events(M2C_UNK,s32); s32 destroy_marked_units_objective_descriptor(s32,s32,s32,s32); s32 manual_completion_objective_descriptor(s32,s32); M2C_UNK spawn_puzzle_targets(s32);
M2C_UNK script_show_team_won_message(void); M2C_UNK script_set_team_state_flag_a(s32,s32); M2C_UNK script_sprite_add(s32,s32,s32); M2C_UNK scripting_macros_set_team_dir_effect_value(s32,s32);
M2C_UNK schedule_script_event(s32,s32,s32,s32,s32,s32); M2C_UNK show_message(s32,M2C_UNK*,s32); M2C_UNK make_board_pos(M2C_UNK*,s32,s32);
M2C_UNK get_sprite_state(s32,s32); M2C_UNK remove_sprites_by_id(s32,s32); M2C_UNK remove_sprite(s32,s32);
extern s32 g_script_sprite_manager; extern s32 g_script_event_queue; extern s32 data_ov066_0216a5a0;
u8 sp8[8]; s32 temp_r5,temp_r5_2,temp_r5_3,temp_r5_4,temp_r5_5,temp_r5_6;
switch(arg1) {
case 0: scripting_macros_set_team_dir_effect_value(0,2000); script_set_team_state_flag_a(1,1); break;
case 1:
temp_r5=g_script_sprite_manager; script_sprite_add(temp_r5,manual_completion_objective_descriptor(133,2058),0);
temp_r5_2=g_script_sprite_manager; script_sprite_add(temp_r5_2,manual_completion_objective_descriptor(132,2058),1);
temp_r5_3=g_script_sprite_manager; script_sprite_add(temp_r5_3,destroy_marked_units_objective_descriptor(135,2058,10,20),1);
temp_r5_4=g_script_sprite_manager; script_sprite_add(temp_r5_4,destroy_marked_units_objective_descriptor(136,2058,11,20),1);
temp_r5_5=g_script_sprite_manager; script_sprite_add(temp_r5_5,destroy_marked_units_objective_descriptor(137,2058,12,20),1);
temp_r5_6=g_script_sprite_manager; script_sprite_add(temp_r5_6,destroy_marked_units_objective_descriptor(138,2058,13,20),1);
spawn_puzzle_targets(9);
#pragma scheduling off
{ s32 q = g_script_event_queue; schedule_script_event(q,139,125<<4,0,0,0); }
#pragma scheduling on
break;
case 132: goto call49;
case 139: make_board_pos((M2C_UNK*)sp8,0,0); show_message(2058,(M2C_UNK*)sp8,4000); break;
case 135: schedule_script_event(g_script_event_queue,134,100,0,0,0); break;
case 136: schedule_script_event(g_script_event_queue,134,100,0,0,0); break;
case 137: schedule_script_event(g_script_event_queue,134,100,0,0,0); break;
case 138: schedule_script_event(g_script_event_queue,134,100,0,0,0); break;
case 134:
data_ov066_0216a5a0=0;
if (get_sprite_state(g_script_sprite_manager,135)) data_ov066_0216a5a0++;
if (get_sprite_state(g_script_sprite_manager,136)) data_ov066_0216a5a0++;
if (get_sprite_state(g_script_sprite_manager,137)) data_ov066_0216a5a0++;
if (get_sprite_state(g_script_sprite_manager,138)) data_ov066_0216a5a0++;
if (data_ov066_0216a5a0==1) { remove_sprites_by_id(g_script_sprite_manager,133); temp_r5=g_script_sprite_manager; script_sprite_add(temp_r5,manual_completion_objective_descriptor(133,2061),0); }
else if (data_ov066_0216a5a0==2) { remove_sprites_by_id(g_script_sprite_manager,133); temp_r5=g_script_sprite_manager; script_sprite_add(temp_r5,manual_completion_objective_descriptor(133,2064),0); }
else if (data_ov066_0216a5a0==3) { remove_sprites_by_id(g_script_sprite_manager,133); temp_r5=g_script_sprite_manager; script_sprite_add(temp_r5,manual_completion_objective_descriptor(133,2067),0); }
else if (data_ov066_0216a5a0==4) remove_sprite(g_script_sprite_manager,132);
break;
}
goto done;
call49: script_show_team_won_message();
done: user_map_apply_floor_events(arg0,arg1);
}
void func_ov066_0216a564(void) {
    /* Install overlay 066's entry-point trampoline as the active overlay entry
       point through overlay_entry_point_set, so overlay events are routed into
       this overlay. Intended name: ov066_register_entry_point.
       NOTE (same execution): every other overlay's register stub (e.g.
       ov010_register_entry_point, ov006_overlay_register) runs this same one-call
       sequence, each passing its own entry-point thunk. */
    overlay_entry_point_set(&ov066_entry_point);
}
