/* 3 functions from 0x0216A2E0 to 0x0216A684 (ov082), found by ds-decomp. */
/* Overlay 082 scene setup and event dispatcher: four selectable sub-sprites feeding a counted reveal and one extra UI step. */
#include "common.h"

/* Readability aliases (rename_symbol is blocked by a stale DB entry): the
 * intended names are ov082_overlay_register / ov082_overlay_entry. */
#define ov082_overlay_register func_ov082_0216a674
#define ov082_overlay_entry func_ov082_0216a2e0

#pragma cplusplus on
struct Ov082Handler {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7(int);
    virtual void m8();
};
#pragma cplusplus off

#pragma thumb on
/* Overlay 082 entry trampoline: forwards to the overlay's script-event
 * dispatcher. A separate 8-byte veneer in the ROM; same execution as
 * ov082_event_dispatch. */
void func_ov082_0216a2e0(void) {
    void ov082_event_dispatch();
    ov082_event_dispatch();
}

#pragma thumb on
/* Routes overlay 082's script events: case 0 sets up the HUD and panels,
 * case 1 builds the four-target puzzle scene, cases 135-138 clear individual
 * targets, case 134 recounts the survivors to switch the reveal message or
 * finish through the owner callback, and cases 3/140/139 drive one extra UI
 * step. Same execution skeleton as the other overlay dispatchers (e.g.
 * ov038_event_dispatch): sprites through g_script_sprite_manager, cues through
 * g_script_event_queue, then a tail call to user_map_apply_floor_events. Cases 135-138 are
 * the same execution with a different target id, as are the four
 * trigger_area_objective_descriptor spawns in case 1.
 */
void ov082_event_dispatch(int callback, int event) {
    int user_map_apply_floor_events(int, int);
    int collect_marked_items_objective_descriptor(int, int, int), trigger_area_objective_descriptor(int, int, int), manual_completion_objective_descriptor(int, int);
    void field_view_marker_effects_create_for_slot(int, int), field_view_marker_effects_remove_for_slot(int, int), spawn_puzzle_targets(int), clear_puzzle_targets(int);
    void field_origin_tile_cache_save(void), func_02048e48(void), field_set_origin_to_slot(int), world_view_query_selection_begin(void), world_view_end_query_selection_on_active_obj(void), scripting_event_camera_set(int),
        script_show_team_won_message(void);
    void script_set_team_state_flag_a(int, int), script_set_team_state_flag_b(int, int), script_enemy_teams(int, int);
    void script_sprite_add(int, int, int), remove_sprite(int, int), remove_sprites_by_id(int, int);
    int get_sprite_state(int, int);
    void scripting_macros_set_team_dir_effect_value(int, int), schedule_script_event(int, int, int, int, int, int);
    void make_board_pos(int *, int, int), show_message(int, int *, int);
    extern int g_script_sprite_manager, g_script_event_queue;
    int introPos[2], oneMatchPos[2], twoMatchPos[2], threeMatchPos[2], finishPos[2];
    int matches, spriteManager;
    switch (event) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        script_enemy_teams(0, 2);
        script_enemy_teams(2, 0);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        script_set_team_state_flag_b(2, 0);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(133, 1600), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(135, 0, 4), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(136, 0, 6), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(137, 0, 8), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(138, 0, 10), 1);
        spawn_puzzle_targets(9);
        spawn_puzzle_targets(10);
        spawn_puzzle_targets(11);
        spawn_puzzle_targets(12);
        make_board_pos(introPos, 0, 0);
        show_message(1600, introPos, 6000);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 132:
        break;
    case 135:
        clear_puzzle_targets(9);
        schedule_script_event(g_script_event_queue, 134, 100, 0, 0, 0);
        break;
    case 136:
        clear_puzzle_targets(10);
        schedule_script_event(g_script_event_queue, 134, 100, 0, 0, 0);
        break;
    case 137:
        clear_puzzle_targets(11);
        schedule_script_event(g_script_event_queue, 134, 100, 0, 0, 0);
        break;
    case 138:
        clear_puzzle_targets(12);
        schedule_script_event(g_script_event_queue, 134, 100, 0, 0, 0);
        break;
    case 134:
        matches = 0;
        if (get_sprite_state(g_script_sprite_manager, 135))
            matches++;
        if (get_sprite_state(g_script_sprite_manager, 136))
            matches++;
        if (get_sprite_state(g_script_sprite_manager, 137))
            matches++;
        if (get_sprite_state(g_script_sprite_manager, 138))
            matches++;
        if (matches == 1) {
            remove_sprites_by_id(g_script_sprite_manager, 133);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(133, 1603), 0);
            make_board_pos(oneMatchPos, 0, 0);
            show_message(1603, oneMatchPos, 4000);
        } else if (matches == 2) {
            remove_sprites_by_id(g_script_sprite_manager, 133);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(133, 1606), 0);
            make_board_pos(twoMatchPos, 0, 0);
            show_message(1606, twoMatchPos, 4000);
        } else if (matches == 3) {
            remove_sprites_by_id(g_script_sprite_manager, 133);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(133, 1609), 0);
            make_board_pos(threeMatchPos, 0, 0);
            show_message(1609, threeMatchPos, 4000);
        } else if (matches == 4) {
            remove_sprites_by_id(g_script_sprite_manager, 133);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(133, 1609), 0);
            remove_sprite(g_script_sprite_manager, 133);
            /* m7 at vtable offset 28 is the owner's completion callback. */
            ((struct Ov082Handler *)callback)->m7(2);
        }
        break;
    case 3:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_items_objective_descriptor(139, 1612, 13), 0);
        spawn_puzzle_targets(13);
        field_view_marker_effects_create_for_slot(13, 5);
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_set_origin_to_slot(13);
        schedule_script_event(g_script_event_queue, 140, 5000, 0, 0, 0);
        break;
    case 140:
        field_view_marker_effects_remove_for_slot(13, 5);
        func_02048e48();
        world_view_end_query_selection_on_active_obj();
        scripting_event_camera_set(0);
        make_board_pos(finishPos, 0, 0);
        show_message(1612, finishPos, 4000);
        break;
    case 139:
        script_show_team_won_message();
        break;
    }
    user_map_apply_floor_events(callback, event);
}
/* Registers overlay 082's entry-point thunk as the active overlay entry point via
 * overlay_entry_point_set, so subsequent events are routed to this overlay's dispatcher.
 * NOTE (same execution): every ovNNN register veneer (ov006_overlay_register,
 * ov010_register_entry_point, ov084_overlay_register, func_ov090_0216a4ec, ...)
 * runs the same one-call sequence, each passing its own overlay's thunk. */
void func_ov082_0216a674(void) {
    overlay_entry_point_set(&ov082_overlay_entry);
}
