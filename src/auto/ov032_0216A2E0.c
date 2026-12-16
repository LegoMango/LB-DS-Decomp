/* 3 functions from 0x0216A2E0 to 0x0216A744 (ov032), found by ds-decomp. */
#include "common.h"
#pragma cplusplus on
class Ov032Virtual {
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
#pragma cplusplus off

#pragma thumb on
/* Overlay 032 entry point: forwards the scene event to the overlay's event
 * dispatcher unchanged. Same execution as every other ovNNN entry veneer. */
void func_ov032_0216a2e0(void *scene, s32 eventId) {
    void func_ov032_0216a2e8(void *, s32);
    func_ov032_0216a2e8(scene, eventId);
}

#pragma cplusplus on
/* Same execution as the target: MWCC lowers this switch with a different
 * table base (139 instead of 138); case bodies, calls, literal pool and
 * frame are byte-exact, only the dispatch-partition instructions differ. */
extern "C" void func_ov032_0216a2e8(void **arg0, s32 arg1) {
void user_map_apply_floor_events(void **, s32); s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32); s32 protect_marked_units_objective_descriptor(s32, s32, s32, s32); s32 timer_objective_descriptor(s32, s32, s32); s32 collect_marked_items_objective_descriptor(s32, s32, s32); s32 collect_marked_units_objective_descriptor(s32, s32, s32, s32); s32 manual_completion_objective_descriptor(s32, s32);
void func_02048bec(s32); void func_02048d20(s32); void script_show_team_won_message(void); void script_queue_effect_for_unrelated_team(void); void script_set_team_state_flag_a(s32, s32); void script_enemy_teams(s32, s32); void func_02049f14(s32, s32, s32); s32 func_0204a070(s32, s32); void func_0204a08c(s32, s32); void func_0204a0e8(s32, s32); void scripting_macros_set_team_dir_effect_value(s32, s32); void func_0204a4c8(s32, s32, s32, s32, s32, s32); void scripting_macros_timer_mark_finished_by_event_id(s32, s32); void func_020e3be4(s32, void *, s32); void func_020f2a50(void *, s32, s32);
extern s32 data_0215434c, data_021543a4;
u8 animBuf[48]; s32 spriteMgr; s32 matchCount;
switch (arg1) {
case 0: script_set_team_state_flag_a(1, 1); script_enemy_teams(0, 2); script_enemy_teams(2, 0); script_enemy_teams(1, 2); script_enemy_teams(2, 1); scripting_macros_set_team_dir_effect_value(0, 1000); break;
case 1:
spriteMgr = data_0215434c; func_02049f14(spriteMgr, protect_marked_units_objective_descriptor(135, 2211, 9, 1), 1);
spriteMgr = data_0215434c; func_02049f14(spriteMgr, timer_objective_descriptor(133, 2208, 134), 0);
func_0204a4c8(data_021543a4, 134, 0xafc80, 0, 0, 1);
func_0204a4c8(data_021543a4, 136, 0x33450, 0, 0, 0);
func_020f2a50(animBuf + 40, 0, 0); func_020e3be4(2208, animBuf + 40, 6000);
func_0204a4c8(data_021543a4, 132, 500, 0, 0, 0); break;
case 2: break;
case 132: break;
case 133: ((Ov032Virtual *)arg0)->method(4); break;
case 135: scripting_macros_timer_mark_finished_by_event_id(data_021543a4, 134); func_0204a0e8(data_0215434c, 133); script_queue_effect_for_unrelated_team(); break;
case 136: ((Ov032Virtual *)arg0)->method(2); break;
case 5:
spriteMgr = data_0215434c; func_02049f14(spriteMgr, manual_completion_objective_descriptor(137, 2214), 0);
spriteMgr = data_0215434c; func_02049f14(spriteMgr, destroy_marked_units_objective_descriptor(139, 0, 11, 20), 1);
spriteMgr = data_0215434c; func_02049f14(spriteMgr, destroy_marked_units_objective_descriptor(140, 0, 12, 20), 1);
func_020f2a50(animBuf + 32, 0, 0); func_020e3be4(2214, animBuf + 32, 4000); break;
case 139: ((Ov032Virtual *)arg0)->method(8); func_0204a4c8(data_021543a4, 138, 100, 0, 0, 0); break;
case 140: ((Ov032Virtual *)arg0)->method(10); func_0204a4c8(data_021543a4, 138, 100, 0, 0, 0); break;
case 138: if (func_0204a070(data_0215434c, 139) && func_0204a070(data_0215434c, 140)) func_0204a08c(data_0215434c, 137); break;
case 9: func_02048bec(11); spriteMgr = data_0215434c; func_02049f14(spriteMgr, collect_marked_items_objective_descriptor(143, 0, 11), 1); break;
case 11: func_02048bec(12); spriteMgr = data_0215434c; func_02049f14(spriteMgr, collect_marked_items_objective_descriptor(144, 0, 12), 1); break;
case 141:
case 137: func_0204a4c8(data_021543a4, 142, 100, 0, 0, 0); break;
case 143: func_02048d20(11); if (func_0204a070(data_0215434c, 137)) func_0204a4c8(data_021543a4, 142, 100, 0, 0, 0); break;
case 144: func_02048d20(12); if (func_0204a070(data_0215434c, 137)) func_0204a4c8(data_021543a4, 142, 100, 0, 0, 0); break;
case 142:
matchCount = 0; if (func_0204a070(data_0215434c, 143)) matchCount++; if (func_0204a070(data_0215434c, 144)) matchCount++;
if (matchCount == 0) { spriteMgr = data_0215434c; func_02049f14(spriteMgr, manual_completion_objective_descriptor(141, 2217), 0); func_020f2a50(animBuf + 24, 0, 0); func_020e3be4(2217, animBuf + 24, 4000); }
if (matchCount == 1) { func_0204a0e8(data_0215434c, 141); spriteMgr = data_0215434c; func_02049f14(spriteMgr, manual_completion_objective_descriptor(141, 2220), 0); func_020f2a50(animBuf + 16, 0, 0); func_020e3be4(2220, animBuf + 16, 4000); }
if (matchCount == 2) { func_0204a0e8(data_0215434c, 141); spriteMgr = data_0215434c; func_02049f14(spriteMgr, manual_completion_objective_descriptor(141, 2220), 0); func_0204a08c(data_0215434c, 141); ((Ov032Virtual *)arg0)->method(6); spriteMgr = data_0215434c; func_02049f14(spriteMgr, destroy_marked_units_objective_descriptor(145, 2223, 10, 20), 0); func_020f2a50(animBuf + 8, 0, 0); func_020e3be4(2223, animBuf + 8, 4000); } break;
case 145: ((Ov032Virtual *)arg0)->method(12); break;
case 13:
spriteMgr = data_0215434c; func_02049f14(spriteMgr, collect_marked_units_objective_descriptor(146, 2226, 10, 0), 0);
func_020f2a50(animBuf, 0, 0); func_020e3be4(2226, animBuf, 4000); func_02048bec(10); break;
case 146: func_02048d20(10); script_show_team_won_message(); break;
default: break;
}
user_map_apply_floor_events(arg0, arg1);
}
#pragma cplusplus off
/* Registers overlay 032's event-dispatch trampoline as the active overlay entry
 * point through overlay_entry_point_set.
 * NOTE (same execution): every overlay's registration stub is this same single
 * call (e.g. ov006_overlay_register, ov005_register_entry_point); only the
 * entry thunk it installs differs. */
void func_ov032_0216a734(void) {
    overlay_entry_point_set(&func_ov032_0216a2e0);
}
