/* 3 functions from 0x0216A2E0 to 0x0216A620 (ov028), found by ds-decomp. */
/* Overlay 028 scene setup and event dispatcher: a three-stage selection flow with panel animation and sound cues. */
#include "common.h"
#pragma cplusplus on
class Ov028Virtual {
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
/* Overlay 028 entry trampoline: tail-forwards the caller's context pointer and event id
 * (already in r0/r1) to ov028_dispatch_event.
 * NOTE (same execution): every ovNNN overlay entry trampoline is the same tail-forward
 * to its own overlay's event dispatcher; only the dispatch target differs. */
void func_ov028_0216a2e0(void) {
    void ov028_dispatch_event(void *, s32);
    ((void (*)(void))ov028_dispatch_event)();
}

#pragma cplusplus on
/* Overlay 028 event dispatcher. Handles one script event per call: initializes
 * the HUD and panels (0), spawns effects and puzzle targets (1/3/5), shows timed
 * messages (1/145/143), and advances the scene callback (133/144). Cases 134
 * and 139 run the SAME code (hide every team panel); cases 140 and 141 both
 * schedule event 144 (only the delay differs); the message cases 1/145/143 all
 * build a message descriptor with make_board_pos then call show_message. Pending
 * effects are flushed through user_map_apply_floor_events before returning on every path. */
extern "C" void ov028_dispatch_event(void *self, s32 eventId) {
    void user_map_apply_floor_events(void *, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 repair_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 protect_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 collect_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    void field_view_marker_effects_create_for_slot(s32, s32);
    void spawn_puzzle_targets(s32);
    void clear_puzzle_targets(s32);
    void field_origin_tile_cache_save(void);
    void func_02048e48(void);
    void field_set_origin_to_slot(s32);
    void world_view_query_selection_begin(void);
    void world_view_end_query_selection_on_active_obj(void);
    void scripting_event_camera_set(s32);
    void script_queue_effect_for_unrelated_team(void);
    void script_set_team_state_flag_a(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_set_team_state_flag_b(s32, s32);
    void script_show_team_won_message(void);
    void script_sprite_add(void *, s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void scripting_macros_timer_mark_finished_by_event_id(void *, s32);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    u8 msgAnim0[8], msgAnim1[8], msgAnim2[8];
    void *spriteMgr;
    register s32 selector = eventId;
    switch (selector) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        script_enemy_teams(0, 2);
        script_enemy_teams(2, 0);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        script_enemy_teams(0, 3);
        script_enemy_teams(3, 0);
        script_set_team_state_flag_b(2, 0);
        script_set_team_state_flag_b(3, 0);
        break;
    case 1:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(133, 2439, 6), 0);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(134, 2442, 10, 20), 0);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, collect_marked_units_objective_descriptor(135, 0, 11, 0), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, collect_marked_units_objective_descriptor(136, 0, 12, 0), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, collect_marked_units_objective_descriptor(137, 0, 13, 0), 1);
        spawn_puzzle_targets(11);
        spawn_puzzle_targets(12);
        spawn_puzzle_targets(13);
        make_board_pos(msgAnim0, 0, 0);
        show_message(2439, msgAnim0, 6000);
        schedule_script_event(g_script_event_queue, 145, 6500, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 132:
        break;
    case 145:
        make_board_pos(msgAnim1, 0, 0);
        show_message(2442, msgAnim1, 4000);
        break;
    case 133:
        ((Ov028Virtual *)self)->method(2);
        break;
    case 134:
        script_queue_effect_for_unrelated_team();
        break;
    case 135:
        clear_puzzle_targets(11);
        break;
    case 136:
        clear_puzzle_targets(12);
        break;
    case 137:
        clear_puzzle_targets(13);
        break;
    case 3:
        script_set_team_state_flag_b(3, 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, repair_marked_units_objective_descriptor(138, 2445, 9, 1), 0);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, protect_marked_units_objective_descriptor(139, 0, 9, 1), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(140, 0, 14, 20), 1);
        spawn_puzzle_targets(9);
        schedule_script_event(g_script_event_queue, 142, 500, 0, 0, 0);
        break;
    case 138:
        scripting_macros_timer_mark_finished_by_event_id(g_script_event_queue, 144);
        script_show_team_won_message();
        break;
    case 139:
        script_queue_effect_for_unrelated_team();
        break;
    case 140:
        schedule_script_event(g_script_event_queue, 144, 10000, 0, 0, 0);
        break;
    case 144:
        ((Ov028Virtual *)self)->method(4);
        break;
    case 5:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(141, 0, 15, 20), 1);
        break;
    case 141:
        schedule_script_event(g_script_event_queue, 144, 20000, 0, 0, 0);
        break;
    case 142:
        field_view_marker_effects_create_for_slot(9, 5);
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_set_origin_to_slot(9);
        schedule_script_event(g_script_event_queue, 143, 4500, 0, 0, 0);
        break;
    case 143:
        func_02048e48();
        world_view_end_query_selection_on_active_obj();
        scripting_event_camera_set(0);
        make_board_pos(msgAnim2, 0, 0);
        show_message(2445, msgAnim2, 4000);
        break;
    }
    user_map_apply_floor_events(self, selector);
}
#pragma cplusplus off
/* Register overlay 028's event-dispatch trampoline as the active overlay handler:
 * store &func_ov028_0216a2e0 in the global installed by overlay_entry_point_set so
 * overlay_entry_dispatch routes this overlay's events to it.
 * NOTE (same execution): every ovNNN register veneer runs the same one-call sequence,
 * each passing its own overlay's entry trampoline to overlay_entry_point_set
 * (e.g. ov001_register_entry_point, ov009_register_entry_point, ov012_register_entry_point).
 */
void func_ov028_0216a610(void) {
    overlay_entry_point_set(&func_ov028_0216a2e0);
}
