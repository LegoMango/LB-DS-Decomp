/* 3 functions from 0x0216A2E0 to 0x0216A78C (ov081), found by ds-decomp. */
/* Overlay 081 event dispatcher for positionA cutscene sequence: manages sprites in
   g_script_sprite_manager, effects in g_script_event_queue, and owner callbacks through call(). */
#include "common.h"

/* Readability alias (rename_symbol is blocked by a stale DB entry): the
 * intended name is ov081_overlay_register. */
#define ov081_overlay_register func_ov081_0216a77c
#pragma cplusplus on
class Ov081Callback {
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
/* Forwards an overlay 081 event unchanged to the scene event dispatcher.
 * Intended name: ov081_overlay_entry.
 * NOTE (same execution): every ovNNN entry trampoline (ov078_overlay_entry,
 * ov067_overlay_entry, ...) is the same two-instruction forward to its own
 * overlay's event dispatcher. */
void func_ov081_0216a2e0(void *task, s32 cmd) {
    void func_ov081_0216a2e8(void *, s32);
    func_ov081_0216a2e8(task, cmd);
}

#pragma cplusplus on
extern "C"
/* Likely name: overlay_event_dispatch
 * Events: 0 initializes HUD/timers, 1 spawns sprites 136-140 and sound 132, 132/133
 * run the opening cutscene, 3 adds targets 137-142, 134/135 continue the sequence,
 * 136/138/140-143 report progress, 5/9/11 add later targets, 147 counts matches.
 * Same execution as the sibling overlay dispatchers ov000_event_dispatch,
 * func_ov027_0216a2e8 and ov003_event_dispatch. */
    void func_ov081_0216a2e8(void *context, s32 eventId) {
    void user_map_apply_floor_events(void *, s32);
    int destroy_marked_units_objective_descriptor(int, int, int, int), repair_marked_units_objective_descriptor(int, int, int, int), protect_marked_units_objective_descriptor(int, int, int, int),
        trigger_area_objective_descriptor(int, int, int), manual_completion_objective_descriptor(int, int), get_sprite_state(int, int);
    void field_view_marker_effects_create_for_slot(int, int), field_view_marker_effects_remove_for_slot(int, int), spawn_puzzle_targets(int), clear_puzzle_targets(int), field_origin_tile_cache_save(void), func_02048e48(void),
        field_set_origin_to_slot(int), world_view_query_selection_begin(void), world_view_end_query_selection_on_active_obj(void), scripting_event_camera_set(int), script_queue_effect_for_unrelated_team(void), script_set_team_state_flag_a(int, int),
        script_show_team_won_message(void), script_sprite_add(int, int, int), remove_sprite(int, int), remove_sprites_by_id(int, int), scripting_macros_set_team_dir_effect_value(int, int),
        schedule_script_event(int, int, int, int, int, int), clear_game_flag_thunk(int), make_board_pos(int *, int, int), show_message(int, int *, int);
    extern int g_script_sprite_manager, g_script_event_queue;
    int soundPos1584[2], soundPos1587[2], soundPos1590[2], soundPos1593[2], matchCount, spriteManager;
    switch (eventId) {
    case 0:
        scripting_macros_set_team_dir_effect_value(0, 1000);
        script_set_team_state_flag_a(1, 1);
        clear_game_flag_thunk(3);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, repair_marked_units_objective_descriptor(136, 1584, 9, 1), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, protect_marked_units_objective_descriptor(138, 0, 9, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(140, 0, 12), 1);
        spawn_puzzle_targets(9);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 132:
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_set_origin_to_slot(9);
        schedule_script_event(g_script_event_queue, 133, 5000, 0, 0, 0);
        break;
    case 133:
        func_02048e48();
        world_view_end_query_selection_on_active_obj();
        scripting_event_camera_set(0);
        make_board_pos(soundPos1584, 0, 0);
        show_message(1584, soundPos1584, 4000);
        break;
    case 136:
        ((Ov081Callback *)context)->call(2);
        break;
    case 138:
        script_queue_effect_for_unrelated_team();
        break;
    case 3:
        clear_puzzle_targets(9);
        spawn_puzzle_targets(12);
        ((Ov081Callback *)context)->call(8);
        ((Ov081Callback *)context)->call(10);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, repair_marked_units_objective_descriptor(137, 1587, 12, 2), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, protect_marked_units_objective_descriptor(139, 0, 12, 2), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(141, 0, 14), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(142, 0, 16), 1);
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_set_origin_to_slot(10);
        schedule_script_event(g_script_event_queue, 135, 6000, 0, 0, 0);
        break;
    case 135:
        func_02048e48();
        world_view_end_query_selection_on_active_obj();
        scripting_event_camera_set(0);
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_set_origin_to_slot(11);
        schedule_script_event(g_script_event_queue, 134, 6000, 0, 0, 0);
        break;
    case 134:
        func_02048e48();
        world_view_end_query_selection_on_active_obj();
        scripting_event_camera_set(0);
        make_board_pos(soundPos1587, 0, 0);
        show_message(1587, soundPos1587, 4000);
        break;
    case 137:
        clear_puzzle_targets(12);
        schedule_script_event(g_script_event_queue, 143, 500, 0, 0, 0);
        break;
    case 139:
        script_queue_effect_for_unrelated_team();
        break;
    case 140:
        ((Ov081Callback *)context)->call(6);
        break;
    case 141:
        ((Ov081Callback *)context)->call(8);
        break;
    case 142:
        ((Ov081Callback *)context)->call(10);
        break;
    case 143:
        ((Ov081Callback *)context)->call(4);
        break;
    case 5:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(146, 1590), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(148, 0, 13, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(149, 0, 14, 20), 1);
        spawn_puzzle_targets(13);
        spawn_puzzle_targets(14);
        field_view_marker_effects_create_for_slot(15, 5);
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_set_origin_to_slot(15);
        schedule_script_event(g_script_event_queue, 144, 6000, 0, 0, 0);
        break;
    case 144:
        field_view_marker_effects_remove_for_slot(15, 5);
        func_02048e48();
        world_view_end_query_selection_on_active_obj();
        scripting_event_camera_set(0);
        field_view_marker_effects_create_for_slot(16, 5);
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_set_origin_to_slot(16);
        schedule_script_event(g_script_event_queue, 145, 5000, 0, 0, 0);
        break;
    case 145:
        field_view_marker_effects_remove_for_slot(16, 5);
        func_02048e48();
        world_view_end_query_selection_on_active_obj();
        scripting_event_camera_set(0);
        make_board_pos(soundPos1590, 0, 0);
        show_message(1590, soundPos1590, 4000);
        break;
    case 148:
        clear_puzzle_targets(13);
        schedule_script_event(g_script_event_queue, 147, 100, 0, 0, 0);
        break;
    case 149:
        clear_puzzle_targets(14);
        schedule_script_event(g_script_event_queue, 147, 100, 0, 0, 0);
        break;
    case 147:
        matchCount = 0;
        if (get_sprite_state(g_script_sprite_manager, 148))
            matchCount++;
        if (get_sprite_state(g_script_sprite_manager, 149))
            matchCount++;
        if (matchCount == 1) {
            remove_sprites_by_id(g_script_sprite_manager, 146);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(146, 1593), 0);
            make_board_pos(soundPos1593, 0, 0);
            show_message(1593, soundPos1593, 4000);
        } else if (matchCount == 2) {
            remove_sprites_by_id(g_script_sprite_manager, 146);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(146, 1593), 0);
            remove_sprite(g_script_sprite_manager, 146);
            script_show_team_won_message();
        }
        break;
    }
    user_map_apply_floor_events(context, eventId);
}
#pragma cplusplus off
/* Installs overlay 081's entry-point thunk as the active overlay entry point via
 * overlay_entry_point_set, so overlay_entry_dispatch routes events into this overlay.
 * Intended name: ov081_overlay_register.
 * NOTE (same execution): every ovNNN register veneer (ov006_overlay_register,
 * ov012_register_entry_point, ov064_overlay_register, ...) runs the same one-call
 * overlay_entry_point_set sequence, each passing its own overlay's dispatch thunk. */
void func_ov081_0216a77c(void) {
    overlay_entry_point_set(&func_ov081_0216a2e0);
}
