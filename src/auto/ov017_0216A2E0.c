/* 3 functions from 0x0216A2E0 to 0x0216A560 (ov017), found by ds-decomp. */
/* Overlay 017 event dispatcher for a scripted scene: spawns sprites and text through
   g_script_sprite_manager, sequences sounds via g_script_event_queue, and drives the owner's virtual
   method() through an Ov017Virtual pointer. */
#include "common.h"

#pragma cplusplus on
class Ov017Virtual {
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
/* Overlay 017 entry point: tail-calls the overlay's event dispatcher.
 * NOTE (same execution): every overlay entry veneer is the same two
 * instructions, loading its dispatcher's address and branching to it. */
/* Source alias: the build keeps the original symbol name. */
#define ov017_entry_point func_ov017_0216a2e0
void ov017_entry_point(void) {
    void ov017_event_dispatch(void *, s32);
    ((void (*)(void))ov017_event_dispatch)();
}

#pragma cplusplus on
/* Overlay 017's scripted-scene event dispatcher. Switches on eventId to spawn sprites and
 * text messages through g_script_sprite_manager, schedule sounds/events via
 * g_script_event_queue, and drive the owner's virtual method(). After the switch the base
 * handler user_map_apply_floor_events is always invoked. Shares the same event-dispatch execution pattern
 * as the sibling overlay dispatchers at 0x0216a2e8 (ov090_event_dispatch,
 * ov067_event_dispatch, ov049_event_dispatch). */
extern "C" void ov017_event_dispatch(void *context, s32 eventId) {
    void user_map_apply_floor_events(void *, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    void spawn_puzzle_targets(s32);
    void field_origin_tile_cache_save(void);
    void func_02048e48(void);
    void field_set_origin_to_slot(s32);
    void world_view_query_selection_begin(void);
    void world_view_end_query_selection_on_active_obj(void);
    void scripting_event_camera_set(s32);
    void script_show_team_won_message(void);
    void script_queue_effect_for_unrelated_team(void);
    void script_set_team_state_flag_a(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_sprite_add(void *, s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void kill_marked_timer_event_queue(s32);
    void scripting_macros_timer_mark_finished_by_event_id(void *, s32);
    void scripting_macros_set_ai_area_target_for_slot(s32, s32);
    void scripting_macros_set_squad_group_order_flags(s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    void scripting_macros_set_ai_unit_request(s32, s32, s32, s32);
    void scripting_macros_set_squad_ai_setup_flags(s32, s32);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    u8 messageBuffer[24];
    void *spriteManager;

    switch (eventId) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        script_enemy_teams(0, 2);
        script_enemy_teams(2, 0);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(134, 2462, 9, 20), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(135, 2459, 8), 0);
        spawn_puzzle_targets(9);
        schedule_script_event(g_script_event_queue, 136, 240000, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 132:
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_set_origin_to_slot(14);
        schedule_script_event(g_script_event_queue, 133, 7000, 0, 0, 0);
        break;
    case 133:
        func_02048e48();
        world_view_end_query_selection_on_active_obj();
        scripting_event_camera_set(0);
        make_board_pos(messageBuffer + 16, 0, 0);
        show_message(2462, messageBuffer + 16, 4000);
        schedule_script_event(g_script_event_queue, 138, 4500, 0, 0, 0);
        break;
    case 138:
        make_board_pos(messageBuffer + 8, 0, 0);
        show_message(2459, messageBuffer + 8, 4000);
        break;
    case 134:
        script_queue_effect_for_unrelated_team();
        break;
    case 135:
        ((Ov017Virtual *)context)->method(4);
        kill_marked_timer_event_queue(11);
        break;
    case 136:
        ((Ov017Virtual *)context)->method(2);
        schedule_script_event(g_script_event_queue, 136, 18000000, 0, 0, 0);
        break;
    case 5:
        ((Ov017Virtual *)context)->method(6);
        break;
    case 7:
        scripting_macros_set_team_dir_effect_value(1, 10000);
        scripting_macros_set_ai_area_target_for_slot(1, 15);
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_squad_ai_setup_flags(1, 0);
        scripting_macros_set_ai_unit_request(1, 2, 3, 0);
        scripting_macros_set_ai_unit_request(1, 3, 3, 0);
        scripting_macros_set_ai_unit_request(1, 4, 2, 0);
        scripting_macros_set_ai_unit_request(1, 6, 1, 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(137, 2465, 13, 20), 0);
        kill_marked_timer_event_queue(10);
        scripting_macros_timer_mark_finished_by_event_id(g_script_event_queue, 136);
        make_board_pos(messageBuffer, 0, 0);
        show_message(2465, messageBuffer, 4000);
        break;
    case 137:
        script_show_team_won_message();
        break;
    }
    user_map_apply_floor_events(context, eventId);
}
#pragma cplusplus off
/* Install this overlay's entry-point thunk as the active overlay entry point via
 * overlay_entry_point_set, so overlay events reach ov017_event_dispatch.
 * NOTE (same execution): the register stubs of overlays 001, 002, 007, 010, 011
 * and every other overlay run the same one-call overlay_entry_point_set, each
 * passing its own overlay's entry thunk. */
void func_ov017_0216a550(void) {
    overlay_entry_point_set(&func_ov017_0216a2e0);
}
