/* 3 functions from 0x0216A2E0 to 0x0216A6A0 (ov038), found by ds-decomp. */
/* Overlay 038 event dispatcher for positionA four-target scene: manages sprites through
   g_script_sprite_manager, effects through g_script_event_queue, and reports progress to the owner. */
#include "common.h"
#pragma cplusplus on
class Ov038Callback {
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

void ov038_event_dispatch(void *, s32);

#pragma thumb on
/* Overlay 038 entry thunk: forwards the context and event id straight to
 * ov038_event_dispatch. Same execution as every other overlay's entry thunk
 * (e.g. func_ov036_0216a2e0, func_ov089_0216a484); only the dispatcher differs. */
#define ov038_overlay_entry func_ov038_0216a2e0
void func_ov038_0216a2e0(void *context, s32 eventId) {
    ov038_event_dispatch(context, eventId);
}

#pragma cplusplus on
extern "C"
/* Routes overlay 038's script events: sets up the scene and team flags, spawns the
 * puzzle sprites/targets, shows the scripted messages, counts matched targets and
 * reports the event to the owning callback. Events 138-141 all run the same
 * clear-target-and-reschedule sequence, and the matchCount 1/2/3 branches share
 * one replace-prompt-and-show-message execution with different message ids. */
void ov038_event_dispatch(void *callback, s32 event) {
    void user_map_apply_floor_events(void *, s32);
    void script_set_team_state_flag_a(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_queue_effect_for_unrelated_team(void);
    void script_show_team_won_message(void);
    void scripting_event_camera_set(s32);
    void field_origin_tile_cache_save(void);
    void func_02048e48(void);
    void world_view_query_selection_begin(void);
    void world_view_end_query_selection_on_active_obj(void);
    void field_set_origin_to_slot(s32);
    void spawn_puzzle_targets(s32);
    void clear_puzzle_targets(s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 manual_completion_objective_descriptor(s32, s32);
    void script_sprite_add(void *, s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    s32 get_sprite_state(void *, s32);
    void remove_sprites_by_id(void *, s32);
    void remove_sprite(void *, s32);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    u8 introPos[8], startPos[8], oneMatchPos[8], twoMatchPos[8], threeMatchPos[8];
    void *spriteManager;
    s32 matches;
    switch (event) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        script_enemy_teams(0, 2);
        script_enemy_teams(2, 0);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(134, 2142, 10, 20), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(135, 0, 9, 20), 1);
        spawn_puzzle_targets(10);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 132:
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_set_origin_to_slot(11);
        schedule_script_event(g_script_event_queue, 133, 5000, 0, 0, 0);
        break;
    case 133:
        func_02048e48();
        world_view_end_query_selection_on_active_obj();
        scripting_event_camera_set(0);
        make_board_pos(introPos, 0, 0);
        show_message(2142, introPos, 4000);
        break;
    case 134:
        clear_puzzle_targets(9);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        ((Ov038Callback *)callback)->call(2);
        break;
    case 135:
        script_queue_effect_for_unrelated_team();
        break;
    case 3:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(136, 2145), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(138, 0, 12, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(139, 0, 13, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(140, 0, 14, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(141, 0, 15, 20), 1);
        spawn_puzzle_targets(12);
        spawn_puzzle_targets(13);
        spawn_puzzle_targets(14);
        spawn_puzzle_targets(15);
        make_board_pos(startPos, 0, 0);
        show_message(2145, startPos, 4000);
        break;
    case 138:
        clear_puzzle_targets(12);
        schedule_script_event(g_script_event_queue, 137, 100, 0, 0, 0);
        break;
    case 139:
        clear_puzzle_targets(13);
        schedule_script_event(g_script_event_queue, 137, 100, 0, 0, 0);
        break;
    case 140:
        clear_puzzle_targets(14);
        schedule_script_event(g_script_event_queue, 137, 100, 0, 0, 0);
        break;
    case 141:
        clear_puzzle_targets(15);
        schedule_script_event(g_script_event_queue, 137, 100, 0, 0, 0);
        break;
    case 137:
        matches = 0;
        spriteManager = g_script_sprite_manager;
        if (get_sprite_state(spriteManager, 138))
            matches++;
        spriteManager = g_script_sprite_manager;
        if (get_sprite_state(spriteManager, 139))
            matches++;
        spriteManager = g_script_sprite_manager;
        if (get_sprite_state(spriteManager, 140))
            matches++;
        spriteManager = g_script_sprite_manager;
        if (get_sprite_state(spriteManager, 141))
            matches++;
        if (matches == 1) {
            spriteManager = g_script_sprite_manager;
            remove_sprites_by_id(spriteManager, 136);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(136, 2148), 0);
            make_board_pos(oneMatchPos, 0, 0);
            show_message(2148, oneMatchPos, 4000);
        } else if (matches == 2) {
            spriteManager = g_script_sprite_manager;
            remove_sprites_by_id(spriteManager, 136);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(136, 2151), 0);
            make_board_pos(twoMatchPos, 0, 0);
            show_message(2151, twoMatchPos, 4000);
        } else if (matches == 3) {
            spriteManager = g_script_sprite_manager;
            remove_sprites_by_id(spriteManager, 136);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(136, 2154), 0);
            make_board_pos(threeMatchPos, 0, 0);
            show_message(2154, threeMatchPos, 4000);
        } else if (matches == 4) {
            spriteManager = g_script_sprite_manager;
            remove_sprites_by_id(spriteManager, 136);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(136, 2154), 0);
            spriteManager = g_script_sprite_manager;
            remove_sprite(spriteManager, 136);
            script_show_team_won_message();
        }
        break;
    default:
        break;
    }
    user_map_apply_floor_events(callback, event);
}
#pragma cplusplus off
/* Register overlay 038's entry-point trampoline with overlay_entry_point_set so
 * overlay_entry_dispatch routes this overlay's events to it.
 * NOTE (same execution): every overlay registration function is the same one-call
 * overlay_entry_point_set thunk (e.g. ov001_register_entry_point and the ov030,
 * ov031, ov032 register functions); only the entry-point address passed differs. */
void func_ov038_0216a690(void) {
    overlay_entry_point_set(&func_ov038_0216a2e0);
}
