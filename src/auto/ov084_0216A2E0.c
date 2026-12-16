/* 3 functions from 0x0216A2E0 to 0x0216A63C (ov084), found by ds-decomp. */
/* Overlay 084 scene setup and event dispatcher: a multi-phase sprite introduction with panel animations and sound cues. */
#include "common.h"

/* Readability aliases (rename_symbol is blocked by a stale DB entry): the
 * intended names are ov084_overlay_register / ov084_overlay_entry. */
#define ov084_overlay_register func_ov084_0216a62c
#define ov084_overlay_entry func_ov084_0216a2e0

#pragma cplusplus on
class Ov084Callback {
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
/* Overlay 084 entry point (ov084_overlay_entry): forwards the overlay manager's
 * (owner, eventId) call to the overlay's event dispatcher, a tail-call alias.
 * NOTE (same execution): every ovNNN_overlay_entry thunk, e.g.
 * func_ov083_0216a2e0, has the same execution — it forwards its arguments to
 * that overlay's dispatcher. */
void func_ov084_0216a2e0(void **owner, s32 eventId) {
    void func_ov084_0216a2e8(void **, s32);
    func_ov084_0216a2e8(owner, eventId);
}

#pragma cplusplus on
/* Drives overlay 084's sprite-introduction scene: each event sets up or tears
 * down a phase, spawning the scene's sprites, animating the UI panels, playing
 * sound cues, and showing the three messages. The owner is advanced through
 * call() at stages 2/4/6 and the script list is processed after every event.
 * Cases 140/141/142 differ only in panel, sound and message id; cases 132, the
 * tail of 3, and the tail of 7 share the panel-show/sound/schedule execution;
 * cases 133/138/134 all have the same call()-advance execution. Same execution
 * as the overlay entry trampoline func_ov084_0216a2e0, which forwards here with
 * identical arguments (a tail-call alias of this function). */
extern "C" void func_ov084_0216a2e8(void **owner, s32 eventId) {
    void user_map_apply_floor_events(void **, s32);
    void field_view_marker_effects_create_for_slot(s32, s32);
    void field_view_marker_effects_remove_for_slot(s32, s32);
    void field_origin_tile_cache_save(void);
    void func_02048e48(void);
    void field_set_origin_to_slot(s32);
    void world_view_query_selection_begin(void);
    void world_view_end_query_selection_on_active_obj(void);
    void scripting_event_camera_set(s32);
    void release_slot_group_units(s32);
    void script_set_team_state_flag_a(s32, s32);
    void script_show_team_won_message(void);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void kill_marked_timer_event_queue(s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    void script_sprite_add(void *, s32, s32);
    void scripting_macros_set_ai_area_target_for_slot(s32, s32);
    void scripting_macros_set_squad_group_order_flags(s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    void scripting_macros_set_ai_request_count(s32, s32);
    void scripting_macros_set_ai_request_count_direct(s32, s32);
    void scripting_macros_set_ai_unit_request(s32, s32, s32, s32);
    void make_board_pos(void *, s32, s32);
    void show_message(s32, void *, s32);
    s32 get_sprite_state(void *, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    u8 msgArgs1799[8], msgArgs1802[8], msgArgs1805[8];
    void *spriteManager;
    void **unused;
    switch (eventId) {
    case OV084_EVT_INIT:
        scripting_macros_set_team_dir_effect_value(0, 1000);
        scripting_macros_set_team_dir_effect_value(1, 10000);
        script_set_team_state_flag_a(1, 1);
        break;
    case OV084_EVT_SETUP_PANEL1:
        scripting_macros_set_ai_area_target_for_slot(1, 15);
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_ai_request_count(1, 0);
        scripting_macros_set_ai_request_count_direct(1, 0);
        scripting_macros_set_ai_unit_request(1, 2, 2, 0);
        scripting_macros_set_ai_unit_request(1, 3, 2, 0);
        scripting_macros_set_ai_unit_request(1, 4, 2, 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(OV084_EVT_ADVANCE_STAGE_2, 1799, 9, 20), 0);
        schedule_script_event(g_script_event_queue, OV084_EVT_SHOW_PANEL_16, 500, 0, 0, 0);
        break;
    case OV084_EVT_SHOW_PANEL_16:
        field_view_marker_effects_create_for_slot(16, 4);
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_set_origin_to_slot(16);
        schedule_script_event(g_script_event_queue, OV084_EVT_MESSAGE_1799, 6000, 0, 0, 0);
        break;
    case OV084_EVT_MESSAGE_1799:
        field_view_marker_effects_remove_for_slot(16, 4);
        release_slot_group_units(19);
        func_02048e48();
        world_view_end_query_selection_on_active_obj();
        scripting_event_camera_set(0);
        make_board_pos(msgArgs1799, 0, 0);
        show_message(1799, msgArgs1799, 4000);
        break;
    case OV084_EVT_MESSAGE_1802:
        field_view_marker_effects_remove_for_slot(17, 4);
        release_slot_group_units(20);
        func_02048e48();
        world_view_end_query_selection_on_active_obj();
        scripting_event_camera_set(0);
        make_board_pos(msgArgs1802, 0, 0);
        show_message(1802, msgArgs1802, 4000);
        break;
    case OV084_EVT_MESSAGE_1805:
        field_view_marker_effects_remove_for_slot(18, 4);
        release_slot_group_units(21);
        func_02048e48();
        world_view_end_query_selection_on_active_obj();
        scripting_event_camera_set(0);
        make_board_pos(msgArgs1805, 0, 0);
        show_message(1805, msgArgs1805, 4000);
        break;
    case OV084_EVT_ADVANCE_STAGE_2:
        ((Ov084Callback *)owner)->call(2);
        break;
    case OV084_EVT_SPAWN_SPRITES:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(OV084_EVT_ADVANCE_STAGE_6, 1802, 10, 20), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(135, 0, 13, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(136, 0, 11, 20), 1);
        field_view_marker_effects_create_for_slot(17, 4);
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_set_origin_to_slot(17);
        schedule_script_event(g_script_event_queue, OV084_EVT_MESSAGE_1802, 6000, 0, 0, 0);
        break;
    case OV084_EVT_HIDE_UI_12:
        kill_marked_timer_event_queue(12);
        break;
    case OV084_EVT_DELAY_ADVANCE_A:
        schedule_script_event(g_script_event_queue, OV084_EVT_ADVANCE_STAGE_4, 45000, 0, 0, 0);
        break;
    case OV084_EVT_DELAY_ADVANCE_B:
        if (!get_sprite_state(g_script_sprite_manager, 135))
            schedule_script_event(g_script_event_queue, OV084_EVT_ADVANCE_STAGE_4, 120000, 0, 0, 0);
        break;
    case OV084_EVT_ADVANCE_STAGE_4:
        ((Ov084Callback *)owner)->call(4);
        break;
    case OV084_EVT_SPAWN_SPRITE_137:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(137, 0, 12, 20), 1);
        break;
    case OV084_EVT_ADVANCE_STAGE_6:
        ((Ov084Callback *)owner)->call(6);
        break;
    case OV084_EVT_SPAWN_SPRITE_139:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(OV084_EVT_TEARDOWN, 1805, 14, 20), 0);
        field_view_marker_effects_create_for_slot(18, 4);
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_set_origin_to_slot(18);
        schedule_script_event(g_script_event_queue, OV084_EVT_MESSAGE_1805, 6000, 0, 0, 0);
        break;
    case OV084_EVT_TEARDOWN:
        script_show_team_won_message();
        break;
    }
    user_map_apply_floor_events(owner, eventId);
}
#pragma cplusplus off
/* Registers overlay 084's entry-point thunk as the active overlay entry point via
 * overlay_entry_point_set, so subsequent events are routed to this overlay's dispatcher.
 * NOTE (same execution): every ovNNN register veneer (ov006_overlay_register,
 * ov012_register_entry_point, ov073_overlay_register, func_ov090_0216a4ec, ...)
 * runs the same one-call sequence, each passing its own overlay's thunk. */
void func_ov084_0216a62c(void) {
    overlay_entry_point_set(&ov084_overlay_entry);
}
