/* 3 functions from 0x0216A2E0 to 0x0216A7B8 (ov065), found by ds-decomp. */
#include "common.h"

/* Readability aliases: rename_symbol is blocked project-wide by a stale DB
 * entry, so expose meaningful names as macros over the placeholder symbols. */
#define ov065_register_entry_point func_ov065_0216a7a8
#define ov065_overlay_entry func_ov065_0216a2e0

#pragma cplusplus on
class Ov065Virtual {
public:
    virtual void a();
    virtual void b();
    virtual void c();
    virtual void d();
    virtual void e();
    virtual void f();
    virtual void g();
    virtual void method(int);
};
#pragma cplusplus off

#pragma thumb on
/* Overlay 065 entry thunk (ov065_overlay_entry): tail-calls the overlay's
 * event dispatcher func_ov065_0216a2e8, leaving its arguments in r0/r1.
 * Same execution as every overlay entry thunk: a two-instruction veneer that
 * jumps straight into that overlay's handler. */
void func_ov065_0216a2e0(void) {
    void func_ov065_0216a2e8(void);
    func_ov065_0216a2e8();
}

#pragma cplusplus on
extern "C" void func_ov065_0216a2e8(void **arg0, s32 arg1)
{
M2C_UNK user_map_apply_floor_events(void **,s32); M2C_UNK destroy_marked_units_objective_descriptor(s32,s32,s32,s32); M2C_UNK protect_marked_units_objective_descriptor(s32,s32,s32,s32); M2C_UNK timer_objective_descriptor(s32,s32,s32); M2C_UNK manual_completion_objective_descriptor(s32,s32);
M2C_UNK scripting_macros_set_squad_group_order_flags(s32,s32); M2C_UNK scripting_macros_set_squad_ai_state_flag61(s32,s32); M2C_UNK scripting_macros_set_ai_unit_request(s32,s32,s32,s32); M2C_UNK scripting_macros_set_ai_request_count(s32,s32); M2C_UNK scripting_macros_set_ai_request_count_direct(s32,s32); M2C_UNK scripting_macros_set_squad_ai_setup_flags_alt(s32,s32); M2C_UNK scripting_macros_set_squad_ai_setup_flags(s32,s32); M2C_UNK func_020483a8(s32,s32);
M2C_UNK func_02048bec(s32); M2C_UNK script_queue_effect_for_unrelated_team(); M2C_UNK script_set_team_state_flag_a(s32,s32); M2C_UNK script_enemy_teams(s32,s32); M2C_UNK func_02049f14(s32,s32,s32);
M2C_UNK func_0204a0e8(s32,s32); M2C_UNK scripting_macros_set_team_dir_effect_value(s32,s32); M2C_UNK func_0204a4c8(s32,s32,s32,s32,s32,s32); M2C_UNK kill_marked_timer_event_queue(s32); M2C_UNK scripting_macros_timer_mark_finished_by_event_id(s32,s32);
M2C_UNK func_020e3be4(s32,M2C_UNK *,s32); M2C_UNK func_020f2a50(M2C_UNK *,s32,s32);
extern s32 data_0215434c; extern s32 data_021543a4;
M2C_UNK a[2],b[2]; s32 c,d,e;
switch(arg1) {
case 0: script_set_team_state_flag_a(1,1);scripting_macros_set_team_dir_effect_value(0,2000);scripting_macros_set_squad_ai_state_flag61(1,0);script_enemy_teams(0,2);script_enemy_teams(2,0);break;

case 1:
c=data_0215434c;func_02049f14(c,protect_marked_units_objective_descriptor(135,1321,9,1),1);
c=data_0215434c;func_02049f14(c,timer_objective_descriptor(133,1950,134),0);
func_0204a4c8(data_021543a4,134,0x927C0,0,0,1);
c=data_0215434c;func_02049f14(c,destroy_marked_units_objective_descriptor(136,1950,17,20),1);
c=data_0215434c;func_02049f14(c,destroy_marked_units_objective_descriptor(137,1950,16,20),1);
func_0204a4c8(data_021543a4,132,2000,0,0,0);break;

case 132: func_020f2a50(a,0,0);func_020e3be4(1950,a,4000);break;

case 136:func_0204a4c8(data_021543a4,139,60000,0,0,0);func_0204a4c8(data_021543a4,141,0x2BF20,0,0,0);func_0204a4c8(data_021543a4,143,0x493E0,0,0,0);func_0204a4c8(data_021543a4,144,0x83D60,0,0,0);break;

case 7: case 139:((Ov065Virtual *)arg0)->method(6);break;

case 141: c=data_0215434c;func_02049f14(c,destroy_marked_units_objective_descriptor(138,1950,12,20),1);break;

case 11:((Ov065Virtual *)arg0)->method(10);break;

case 143: c=data_0215434c;func_02049f14(c,destroy_marked_units_objective_descriptor(140,1950,14,20),1);break;

case 144: ((Ov065Virtual *)arg0)->method(14);break;

case 145:((Ov065Virtual *)arg0)->method(16);((Ov065Virtual *)arg0)->method(18);((Ov065Virtual *)arg0)->method(20);break;

case 137:func_0204a4c8(data_021543a4,146,60000,0,0,0);func_0204a4c8(data_021543a4,148,0x2BF20,0,0,0);func_0204a4c8(data_021543a4,151,0x493E0,0,0,0);func_0204a4c8(data_021543a4,152,0x83D60,0,0,0);break;

case 5: case 146:((Ov065Virtual *)arg0)->method(4);break;

case 147: c=data_0215434c;func_02049f14(c,destroy_marked_units_objective_descriptor(145,1950,13,20),1);break;

case 9: case 148:((Ov065Virtual *)arg0)->method(8);break;

case 149: c=data_0215434c;func_02049f14(c,destroy_marked_units_objective_descriptor(147,1950,15,20),1);break;

case 13:((Ov065Virtual *)arg0)->method(12);break;

case 151: c=data_0215434c;func_02049f14(c,destroy_marked_units_objective_descriptor(150,1950,18,20),1);break;

case 152:((Ov065Virtual *)arg0)->method(22);((Ov065Virtual *)arg0)->method(24);((Ov065Virtual *)arg0)->method(26);break;

case 135:scripting_macros_timer_mark_finished_by_event_id(data_021543a4,134);func_0204a0e8(data_0215434c,133);script_queue_effect_for_unrelated_team();break;

case 133:
((Ov065Virtual *)arg0)->method(2);
c=data_0215434c;func_02049f14(c,manual_completion_objective_descriptor(154,1861),0);
c=data_0215434c;func_02049f14(c,destroy_marked_units_objective_descriptor(149,1950,11,20),1);
c=data_0215434c;func_02049f14(c,destroy_marked_units_objective_descriptor(153,1950,10,20),1);
func_02048bec(11);func_02048bec(10);
kill_marked_timer_event_queue(20);kill_marked_timer_event_queue(21);kill_marked_timer_event_queue(22);kill_marked_timer_event_queue(23);kill_marked_timer_event_queue(24);kill_marked_timer_event_queue(25);
func_020f2a50(b,0,0);func_020e3be4(1861,b,4000);scripting_macros_set_team_dir_effect_value(1,2500);
func_020483a8(1,20);scripting_macros_set_squad_group_order_flags(1,1);scripting_macros_set_squad_ai_state_flag61(1,0);scripting_macros_set_squad_ai_setup_flags_alt(1,1);scripting_macros_set_squad_ai_setup_flags(1,0);
scripting_macros_set_ai_unit_request(1,3,8,0);scripting_macros_set_ai_unit_request(1,4,8,0);scripting_macros_set_ai_request_count(1,2);scripting_macros_set_ai_request_count_direct(1,4);break;

case 153: { M2C_UNK func_02048d20(s32); func_02048d20(10);func_0204a4c8(data_021543a4,155,100,0,0,0);break; }

case 154: { M2C_UNK func_02048d20(s32); func_02048d20(11);func_0204a4c8(data_021543a4,155,100,0,0,0);break; }

case 155: { M2C_UNK func_0204a070(s32,s32); M2C_UNK func_0204a08c(s32,s32); if(func_0204a070(data_0215434c,153) && func_0204a070(data_0215434c,149)) func_0204a08c(data_0215434c,154); break; }

case 15: { M2C_UNK script_show_team_won_message(void); script_show_team_won_message(); break; }

case 138: case 140: case 142: case 150: default:break;
}
user_map_apply_floor_events(arg0,arg1);
}
#pragma cplusplus off
/* Registers overlay 065's entry-point thunk (ov065_overlay_entry) with
 * overlay_entry_point_set so overlay_entry_dispatch routes this overlay's
 * events to it. Intended function name: ov065_register_entry_point.
 * NOTE (same execution): every ovNNN entry-point registration veneer (ov090,
 * ov089, ov001, ...) runs the same one-call sequence, each passing its own
 * overlay's entry thunk. */
void func_ov065_0216a7a8(void) {
    overlay_entry_point_set(&ov065_overlay_entry);
}
