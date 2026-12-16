/* 3 functions from 0x0216A2E0 to 0x0216A794 (ov035), found by ds-decomp. */
/* Overlay 035 scene setup and event dispatcher: a boss-style encounter with several timed sub-events. */
#include "common.h"
#pragma cplusplus on
class Ov035Callback {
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
extern void func_ov035_0216a2e8(void **, s32);

#pragma thumb on
#define ov035_entry_point func_ov035_0216a2e0
/* Overlay 035 entry point: forwards each event to the overlay's dispatcher,
 * func_ov035_0216a2e8.
 * NOTE (same execution): every overlay's entry trampoline is this same
 * tail-call; only the dispatcher target differs. */
void ov035_entry_point(void **scene, s32 eventId) {
    void func_ov035_0216a2e8(void **, s32);
    func_ov035_0216a2e8(scene, eventId);
}

extern s32 g_script_sprite_manager;
extern s32 g_script_event_queue;
#pragma cplusplus on
extern "C"
    /* Likely name: Overlay_DispatchEvent
 * Event dispatcher for overlay 035. Case 0 initializes the HUD and panels
 * 0/2; case 1 creates sprites 133/135 and schedules sound effects/timeouts
 * 134 and 136-140 plus animation 2233; case 133 clears those effects and
 * advances the callback; case 135 deselects and hides; cases 136-140
 * advance the callback; cases 3/5/7/9 add UI text/anim panels 10-13; cases
 * 141-144 restart a timeout; case 146 hides all panels; case 13 creates
 * sprite 145 and plays animation 2239; case 145 tears down.
 */
    void func_ov035_0216a2e8(void **self, s32 eventId) {
    void user_map_apply_floor_events(void **, int);
    int destroy_marked_units_objective_descriptor(int, int, int, int), protect_marked_units_objective_descriptor(int, int, int, int), timer_objective_descriptor(int, int, int), get_sprite_state(int, int);
    void field_view_marker_effects_create_for_slot(int, int), field_view_marker_effects_remove_for_slot(int, int), spawn_puzzle_targets(int), field_origin_tile_cache_save(void), func_02048e48(void), field_set_origin_to_slot(int),
        world_view_query_selection_begin(void), world_view_end_query_selection_on_active_obj(void), scripting_event_camera_set(int), script_queue_effect_for_unrelated_team(void), script_set_team_state_flag_a(int, int), script_enemy_teams(int, int),
        script_show_team_won_message(void), script_sprite_add(int, int, int), remove_sprites_by_id(int, int), scripting_macros_set_team_dir_effect_value(int, int),
        schedule_script_event(int, int, int, int, int, int), kill_marked_timer_event_queue(int), scripting_macros_timer_mark_finished_by_event_id(int, int), make_board_pos(int *, int, int),
        show_message(int, int *, int);
    int animBuf0[2], animBuf1[2], spriteMgr;
    switch (eventId) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(0, 1500);
        script_enemy_teams(0, 2);
        script_enemy_teams(2, 0);
        break;
    case 1:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, protect_marked_units_objective_descriptor(135, 2236, 9, 1), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, timer_objective_descriptor(133, 2233, 134), 0);
        schedule_script_event(g_script_event_queue, 134, 720000, 0, 0, 1);
        spawn_puzzle_targets(9);
        schedule_script_event(g_script_event_queue, 136, 0, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 137, 330000, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 138, 510000, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 139, 240000, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 140, 420000, 0, 0, 0);
        make_board_pos(animBuf0, 0, 0);
        show_message(2233, animBuf0, 6000);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 133:
        kill_marked_timer_event_queue(15);
        scripting_macros_timer_mark_finished_by_event_id(g_script_event_queue, 137);
        scripting_macros_timer_mark_finished_by_event_id(g_script_event_queue, 138);
        scripting_macros_timer_mark_finished_by_event_id(g_script_event_queue, 139);
        scripting_macros_timer_mark_finished_by_event_id(g_script_event_queue, 140);
        ((Ov035Callback *)self)->call(12);
        break;
    case 135:
        scripting_macros_timer_mark_finished_by_event_id(g_script_event_queue, 134);
        remove_sprites_by_id(g_script_sprite_manager, 133);
        script_queue_effect_for_unrelated_team();
        break;
    case 136:
        ((Ov035Callback *)self)->call(10);
        break;
    case 137:
        ((Ov035Callback *)self)->call(2);
        break;
    case 138:
        ((Ov035Callback *)self)->call(4);
        break;
    case 139:
        ((Ov035Callback *)self)->call(6);
        break;
    case 140:
        ((Ov035Callback *)self)->call(8);
        break;
    case 3:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(141, 0, 10, 20), 1);
        field_view_marker_effects_create_for_slot(10, 5);
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_set_origin_to_slot(10);
        schedule_script_event(g_script_event_queue, 146, 3000, 0, 0, 0);
        break;
    case 5:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(142, 0, 11, 20), 1);
        field_view_marker_effects_create_for_slot(11, 5);
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_set_origin_to_slot(11);
        schedule_script_event(g_script_event_queue, 146, 3000, 0, 0, 0);
        break;
    case 7:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(143, 0, 12, 20), 1);
        field_view_marker_effects_create_for_slot(12, 5);
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_set_origin_to_slot(12);
        schedule_script_event(g_script_event_queue, 146, 3000, 0, 0, 0);
        break;
    case 9:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(144, 0, 13, 20), 1);
        field_view_marker_effects_create_for_slot(13, 5);
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_set_origin_to_slot(13);
        schedule_script_event(g_script_event_queue, 146, 3000, 0, 0, 0);
        break;
    case 141:
        if (!get_sprite_state(g_script_sprite_manager, 133))
            schedule_script_event(g_script_event_queue, 137, 240000, 0, 0, 0);
        break;
    case 142:
        if (!get_sprite_state(g_script_sprite_manager, 133))
            schedule_script_event(g_script_event_queue, 138, 240000, 0, 0, 0);
        break;
    case 143:
        if (!get_sprite_state(g_script_sprite_manager, 133))
            schedule_script_event(g_script_event_queue, 139, 240000, 0, 0, 0);
        break;
    case 144:
        if (!get_sprite_state(g_script_sprite_manager, 133))
            schedule_script_event(g_script_event_queue, 140, 240000, 0, 0, 0);
        break;
    case 146:
        field_view_marker_effects_remove_for_slot(16, 5);
        field_view_marker_effects_remove_for_slot(10, 5);
        field_view_marker_effects_remove_for_slot(11, 5);
        field_view_marker_effects_remove_for_slot(12, 5);
        field_view_marker_effects_remove_for_slot(13, 5);
        func_02048e48();
        world_view_end_query_selection_on_active_obj();
        scripting_event_camera_set(0);
        break;
    case 13:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(145, 2239, 14, 20), 0);
        field_view_marker_effects_create_for_slot(16, 5);
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_set_origin_to_slot(16);
        schedule_script_event(g_script_event_queue, 146, 4000, 0, 0, 0);
        make_board_pos(animBuf1, 0, 0);
        show_message(2239, animBuf1, 4000);
        break;
    case 145:
        script_show_team_won_message();
        break;
    case 132:
        break;
    }
    user_map_apply_floor_events(self, eventId);
}
#pragma cplusplus off
/* Registers overlay 035's event-dispatch trampoline as the active overlay entry
 * point through overlay_entry_point_set (stored in g_overlay_entry_point).
 * NOTE (same execution): every ovNNN registration stub makes this same single
 * call (e.g. ov006_overlay_register, ov005_register_entry_point); only the
 * entry thunk it installs differs. */
void func_ov035_0216a784(void) {
    overlay_entry_point_set(&func_ov035_0216a2e0);
}
