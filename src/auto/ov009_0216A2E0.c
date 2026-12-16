/* 3 functions from 0x0216A2E0 to 0x0216A470 (ov009), found by ds-decomp. */
#include "common.h"
#include "common.h"

static void func_ov009_0216a2e8(void *, s32);

#pragma cplusplus on
struct Ov009Class {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(s32);
};
#pragma cplusplus reset

#pragma thumb on
/* Overlay 009's entry-point trampoline: tail-calls the overlay's static event
 * dispatcher with the caller's arguments still in registers.
 * NOTE (same execution): the entry trampolines of the other overlays (e.g.
 * ov000_overlay_entry, ov001_entry_point, ov010_entry_point) forward the same way.
 */
void ov009_entry_point(void) {
    void func_ov009_0216a2e8();
    func_ov009_0216a2e8();
}

#pragma cplusplus on
/* Dispatches ov009 puzzle-scene script events: the setup/spawn cases configure the
 * scene and add its sprites, 132/133 show the idle cue and advance the owner through
 * vtable slot 7, and teardown clears the puzzle targets. The event is always
 * forwarded to user_map_apply_floor_events afterwards.
 * NOTE (same execution): the switch skeleton is shared with the other ovNNN
 * dispatchers (func_ov001_0216a2e8, ov014_event_dispatch, ...); only the case
 * bodies differ. */
extern "C" static void func_ov009_0216a2e8(void *owner, s32 eventId) {
 void user_map_apply_floor_events(void *,s32);
 s32 destroy_marked_units_objective_descriptor(s32,s32,s32,s32);
 s32 protect_marked_units_objective_descriptor(s32,s32,s32,s32);
 s32 retrieve_marked_units_objective_descriptor(s32,s32,s32,s32);
 s32 trigger_area_objective_descriptor(s32,s32,s32);
 void scripting_macros_set_squad_ai_state_flag61(s32,s32);
 void spawn_puzzle_targets(s32);
 void clear_puzzle_targets(s32);
 void set_slot_group_unit_factions(s32,s32);
 void script_show_team_won_message(void);
 void script_queue_effect_for_unrelated_team(void);
 void script_set_team_state_flag_a(s32,s32);
 void script_enemy_teams(s32,s32);
 void script_sprite_add(void *,s32,s32);
 void scripting_macros_set_team_dir_effect_value(s32,s32);
 void schedule_script_event(void *,s32,s32,s32,s32,s32);
 void show_message(s32,void *,s32);
 void make_board_pos(void *,s32,s32);
 extern void *g_script_sprite_manager;
 extern void *g_script_event_queue;
 u8 primaryPos[8];
 u8 puzzlePos[8];
 void *spriteManager;
 switch(eventId) {
 case OV009_EVT_INIT: scripting_macros_set_team_dir_effect_value(0,1000); script_set_team_state_flag_a(1,1); script_enemy_teams(0,2); scripting_macros_set_squad_ai_state_flag61(1,0); break;
 case OV009_EVT_SPAWN_PRIMARY:
 spriteManager=g_script_sprite_manager; script_sprite_add(spriteManager,destroy_marked_units_objective_descriptor(133,2646,9,20),0);
 spriteManager=g_script_sprite_manager; script_sprite_add(spriteManager,destroy_marked_units_objective_descriptor(136,0,11,20),1);
 schedule_script_event(g_script_event_queue,132,2000,0,0,0); break;
 case OV009_EVT_IDLE: make_board_pos(primaryPos,0,0); show_message(2646,primaryPos,4000); break;
 case OV009_EVT_ADVANCE_OWNER: ((Ov009Class *)owner)->v7(2); break;
 case OV009_EVT_START_PUZZLE:
 set_slot_group_unit_factions(0,10);
 spriteManager=g_script_sprite_manager; script_sprite_add(spriteManager,retrieve_marked_units_objective_descriptor(134,2649,10,4),0);
 spriteManager=g_script_sprite_manager; script_sprite_add(spriteManager,protect_marked_units_objective_descriptor(136,2649,10,2),1);
 spriteManager=g_script_sprite_manager; script_sprite_add(spriteManager,trigger_area_objective_descriptor(135,2649,4),1);
 spawn_puzzle_targets(11); spawn_puzzle_targets(10);
 make_board_pos(puzzlePos,0,0); show_message(2649,puzzlePos,4000); break;
 case OV009_EVT_HIDE_SPRITES_B: script_queue_effect_for_unrelated_team(); break;
 case OV009_EVT_TEARDOWN: clear_puzzle_targets(11); clear_puzzle_targets(10); script_show_team_won_message(); break;
 }
 user_map_apply_floor_events(owner,eventId);
}
#pragma cplusplus reset
/* Publishes overlay 009's entry trampoline as the active overlay handler.
 * NOTE (same execution): identical to the other ovNNN register veneers — each passes
 * its own overlay's entry trampoline to overlay_entry_point_set. */
void ov009_register_entry_point(void) {
    overlay_entry_point_set(&ov009_entry_point);
}
