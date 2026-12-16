/* 3 functions from 0x0216A2E0 to 0x0216A6D4 (ov078), found by ds-decomp. */
/* Overlay 078 event dispatcher: sets up sprites/text through g_script_sprite_manager, plays
   timed effects via g_script_event_queue, and forwards cue events to the scene's
   Ov078Callback object while ticking the shared task list. */
#include "common.h"

/* Readability alias (rename_symbol is blocked by a stale DB entry): the
 * intended name is ov078_overlay_register. */
#define ov078_overlay_register func_ov078_0216a6c4

#pragma cplusplus on
class Ov078Callback {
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
/* Forwards an overlay 078 event unchanged to the scene event dispatcher.
 * Intended name: ov078_overlay_entry.
 * NOTE (same execution): every ovNNN entry trampoline (ov081_overlay_entry,
 * ov067_overlay_entry, ...) is the same two-instruction forward to its own
 * overlay's event dispatcher. */
void func_ov078_0216a2e0(void *task, s32 cmd) {
    void ov078_dispatch_event(void *, s32);
    ov078_dispatch_event(task, cmd);
}

#pragma cplusplus on
/* Dispatches overlay 078 scene commands: sets up sprites/HUD and timing for each command,
 * forwards cue events to the scene callback object (Ov078Callback::call), and always ends
 * by ticking the shared task list through user_map_apply_floor_events.
 * Cases 138/139/140 share the call(2)+call(4) prefix (140 also calls(6)), and cases 144/145
 * run the same clear-and-reschedule sequence with target ids 10 and 11 respectively.
 * The entry wrapper func_ov078_0216a2e0 forwards its events here unchanged.
 */
void ov078_dispatch_event(void *task, s32 cmd) {
    void *user_map_apply_floor_events(void *, s32);
    int destroy_marked_units_objective_descriptor(int, int, int, int), protect_marked_units_objective_descriptor(int, int, int, int), timer_objective_descriptor(int, int, int), manual_completion_objective_descriptor(int, int),
        get_sprite_state(int, int);
    void scripting_macros_set_ai_area_target_for_slot(int, int), scripting_macros_set_squad_group_order_flags(int, int), scripting_macros_set_ai_unit_request(int, int, int, int), spawn_puzzle_targets(int), clear_puzzle_targets(int),
        field_origin_tile_cache_save(void), func_02048e48(void), field_set_origin_to_slot(int), world_view_query_selection_begin(void), world_view_end_query_selection_on_active_obj(void), scripting_event_camera_set(int),
        script_queue_effect_for_unrelated_team(void), script_set_team_state_flag_a(int, int), script_enemy_teams(int, int), script_show_team_won_message(void), script_sprite_add(int, int, int),
        remove_sprite(int, int), remove_sprites_by_id(int, int), scripting_macros_set_team_dir_effect_value(int, int), schedule_script_event(int, int, int, int, int, int),
        scripting_macros_timer_mark_finished_by_event_id(int, int), scripting_macros_timer_mark_all_finished(int), make_board_pos(int *, int, int), show_message(int, int *, int);
    extern int g_script_sprite_manager, g_script_event_queue;
    /* posA/posB/posC: scratch buffers filled by make_board_pos before show_message plays animation */
    int posA[2], posB[2], posC[2], matchCount, spriteManager;
    switch (cmd) {
    case 0:
        scripting_macros_set_team_dir_effect_value(0, 1000);
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_ai_area_target_for_slot(1, 9);
        script_enemy_teams(0, 2);
        script_enemy_teams(2, 0);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, protect_marked_units_objective_descriptor(135, 1321, 9, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, timer_objective_descriptor(133, 1648, 134), 0);
        schedule_script_event(g_script_event_queue, 134, 660000, 0, 0, 1);
        spawn_puzzle_targets(9);
        schedule_script_event(g_script_event_queue, 138, 210000, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 132:
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_set_origin_to_slot(9);
        schedule_script_event(g_script_event_queue, 136, 5000, 0, 0, 0);
        break;
    case 136:
        func_02048e48();
        world_view_end_query_selection_on_active_obj();
        scripting_event_camera_set(0);
        make_board_pos(posA, 0, 0);
        show_message(1648, posA, 4000);
        break;
    case 133:
        clear_puzzle_targets(9);
        ((Ov078Callback *)task)->call(10);
        break;
    case 135:
        scripting_macros_timer_mark_finished_by_event_id(g_script_event_queue, 134);
        remove_sprites_by_id(g_script_sprite_manager, 133);
        script_queue_effect_for_unrelated_team();
        break;
    case 138:
        ((Ov078Callback *)task)->call(2);
        ((Ov078Callback *)task)->call(4);
        schedule_script_event(g_script_event_queue, 139, 180000, 0, 0, 0);
        break;
    case 139:
        ((Ov078Callback *)task)->call(2);
        ((Ov078Callback *)task)->call(4);
        ((Ov078Callback *)task)->call(6);
        schedule_script_event(g_script_event_queue, 140, 180000, 0, 0, 0);
        break;
    case 140:
        ((Ov078Callback *)task)->call(2);
        ((Ov078Callback *)task)->call(4);
        ((Ov078Callback *)task)->call(6);
        schedule_script_event(g_script_event_queue, 141, 90000, 0, 0, 0);
        break;
    case 141:
        ((Ov078Callback *)task)->call(8);
        break;
    case 9:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(137, 0, 12, 20), 1);
        break;
    case 137:
        remove_sprite(g_script_sprite_manager, 133);
        scripting_macros_timer_mark_all_finished(g_script_event_queue);
        break;
    case 11:
        scripting_macros_set_team_dir_effect_value(1, 10000);
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_ai_unit_request(1, 2, 3, 0);
        scripting_macros_set_ai_unit_request(1, 3, 3, 0);
        scripting_macros_set_ai_unit_request(1, 4, 2, 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(142, 1651), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(144, 0, 10, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(145, 0, 11, 20), 1);
        spawn_puzzle_targets(10);
        spawn_puzzle_targets(10);
        make_board_pos(posB, 0, 0);
        show_message(1651, posB, 4000);
        break;
    case 144:
        clear_puzzle_targets(10);
        schedule_script_event(g_script_event_queue, 143, 100, 0, 0, 0);
        break;
    case 145:
        clear_puzzle_targets(11);
        schedule_script_event(g_script_event_queue, 143, 100, 0, 0, 0);
        break;
    case 143:
        matchCount = 0;
        if (get_sprite_state(g_script_sprite_manager, 144))
            matchCount++;
        if (get_sprite_state(g_script_sprite_manager, 145))
            matchCount++;
        if (matchCount == 1) {
            remove_sprites_by_id(g_script_sprite_manager, 142);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(142, 1654), 0);
            make_board_pos(posC, 0, 0);
            show_message(1654, posC, 4000);
        } else if (matchCount == 2) {
            remove_sprites_by_id(g_script_sprite_manager, 142);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(142, 1654), 0);
            remove_sprite(g_script_sprite_manager, 142);
            script_show_team_won_message();
        }
        break;
    }
    user_map_apply_floor_events(task, cmd);
}
#pragma cplusplus off
/* Registers overlay 078's entry-point thunk as the active overlay entry point via
 * overlay_entry_point_set, so overlay_entry_dispatch routes events to this overlay.
 * Intended name: ov078_overlay_register.
 * NOTE (same execution): every ovNNN register veneer (ov006_overlay_register,
 * ov072_overlay_register, func_ov090_0216a4ec, ...) runs the same one-call
 * sequence, each passing its own overlay's dispatch thunk. */
void func_ov078_0216a6c4(void) {
    overlay_entry_point_set(&func_ov078_0216a2e0);
}
