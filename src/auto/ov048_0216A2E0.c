/* 3 functions from 0x0216A2E0 to 0x0216A5B4 (ov048), found by ds-decomp. */
/* Overlay 048 scene setup and event dispatcher: staged sprite/effect sequence with several animation steps. */
#include "common.h"
#pragma cplusplus on
class Ov048Virtual {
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
extern void ov048_dispatch_event(void **, s32);
#pragma thumb on
/* Overlay 048 entry thunk: tail-calls this overlay's event dispatcher.
 * Same execution as the ovNNN_0216a2e0 entry thunks of the other overlays
 * (each one only forwards to its own dispatcher). */
void func_ov048_0216a2e0(void) {
    ((void (*)())ov048_dispatch_event)();
}

#pragma cplusplus on
/* Dispatches a script event for overlay 048's puzzle scene: sets up the HUD and
 * puzzle targets, spawns the staged sprites/effects and their timing messages,
 * and tears the scene down on the closing events. Cases 144 and 145 run the
 * same code (both call script_queue_effect_for_unrelated_team), as do the tear-down pairs in 141/143. */
extern "C" void ov048_dispatch_event(void **self, s32 eventId) {
    void user_map_apply_floor_events(void **, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    s32 collect_marked_units_objective_descriptor(s32, s32, s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    void field_view_marker_effects_create_for_slot(s32, s32);
    void field_view_marker_effects_remove_for_slot(s32, s32);
    void spawn_puzzle_targets(s32);
    void clear_puzzle_targets(s32);
    void script_queue_effect_for_unrelated_team(void);
    void script_show_team_won_message(void);
    void script_set_team_state_flag_a(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_sprite_add(s32, s32, s32);
    void remove_sprite(s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(s32, s32, s32, s32, s32, s32);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    extern s32 g_script_sprite_manager, g_script_event_queue;
    u8 msgArgs[32];
    s32 spriteMgr;
    switch (eventId) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(0, 2500);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        script_enemy_teams(0, 2);
        break;
    case 1:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(133, 1432, 6), 0);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(134, 1432, 10), 1);
        spawn_puzzle_targets(10);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(144, 1432, 10, 20), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, collect_marked_units_objective_descriptor(135, 0, 15, 0), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, collect_marked_units_objective_descriptor(136, 0, 16, 0), 1);
        field_view_marker_effects_create_for_slot(10, 5);
        make_board_pos(msgArgs + 24, 0, 0);
        show_message(1432, msgArgs + 24, 4000);
        break;
    case 134:
        remove_sprite(g_script_sprite_manager, 133);
        break;
    case 133:
        ((Ov048Virtual *)self)->method(2);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(140, 1435, 9, 20), 0);
        field_view_marker_effects_remove_for_slot(10, 5);
        clear_puzzle_targets(10);
        field_view_marker_effects_create_for_slot(11, 15);
        schedule_script_event(g_script_event_queue, 139, 15000, 0, 0, 0);
        make_board_pos(msgArgs + 16, 0, 0);
        show_message(1435, msgArgs + 16, 4000);
        break;
    case 3:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(137, 0, 13, 20), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(138, 0, 14, 20), 1);
        break;
    case 137:
    case 138:
    case 142:
        break;
    case 139:
        field_view_marker_effects_remove_for_slot(11, 15);
        break;
    case 140:
        ((Ov048Virtual *)self)->method(4);
        break;
    case 5:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, collect_marked_units_objective_descriptor(141, 1438, 12, 0), 0);
        spawn_puzzle_targets(12);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(145, 1438, 12, 20), 1);
        make_board_pos(msgArgs + 8, 0, 0);
        show_message(1438, msgArgs + 8, 4000);
        break;
    case 146:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(141, 1441, 8), 0);
        clear_puzzle_targets(12);
        spawn_puzzle_targets(10);
        make_board_pos(msgArgs, 0, 0);
        show_message(1441, msgArgs, 4000);
        break;
    case 145:
        script_queue_effect_for_unrelated_team();
        break;
    case 144:
        script_queue_effect_for_unrelated_team();
        break;
    case 141:
        clear_puzzle_targets(12);
        script_show_team_won_message();
        break;
    case 143:
        script_show_team_won_message();
        break;
    default:
        break;
    }
    user_map_apply_floor_events(self, eventId);
}
#pragma cplusplus off
/* Installs overlay 048's entry-point thunk as the active overlay entry point via
 * overlay_entry_point_set, routing this overlay's events to its dispatcher.
 * NOTE (same execution): every ovNNN overlay register stub runs the same one-call
 * overlay_entry_point_set sequence; only the entry thunk passed to it differs. */
void func_ov048_0216a5a4(void) {
    overlay_entry_point_set(&func_ov048_0216a2e0);
}
