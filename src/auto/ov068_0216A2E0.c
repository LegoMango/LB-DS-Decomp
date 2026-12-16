/* 3 functions from 0x0216A2E0 to 0x0216A61C (ov068), found by ds-decomp. */
/* Overlay 068 scene setup and event dispatcher: a timed UI sequence with selectable sub-sprites. */
#include "common.h"

/* Source alias: the game's symbol keeps its original name for byte-exact linking;
 * this name makes the registration below readable. */
#define ov068_overlay_entry func_ov068_0216a2e0

extern void ov068_dispatch_event();

#pragma thumb on
/* Overlay 068 entry thunk: tail-forwards to the overlay's event dispatcher.
 * NOTE (same execution): every overlay's entry thunk is this same two-instruction
 * tail branch to its own event dispatcher.
 */
void func_ov068_0216a2e0(void) {
    void ov068_dispatch_event();
    ov068_dispatch_event();
}

extern void *g_script_event_queue;
extern void *g_script_sprite_manager;
/* Overlay 068 event dispatcher. Handles one script event per call: sets up the
 * HUD and panels (0), advances a timed reveal chain (1/132/133/134), spawns the
 * selectable sprites and their four sub-sprites (136), tears the scene down
 * (137), and scores the selection (138). The reveal cases 132 and 134 run the
 * SAME sequence (scripting_event_camera_set/field_origin_tile_cache_save/world_view_query_selection_begin/field_origin_pan_start) with
 * different sprite ids; cases 139-142 all run identical code (schedule event
 * 138 after 100); and the three scored branches of case 138 repeat the
 * remove/add/message pattern with only the animation id changed. Pending
 * effects are flushed through user_map_apply_floor_events on every path. */
void ov068_dispatch_event(void *self, s32 eventId) {
    void user_map_apply_floor_events(void *, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    void field_origin_tile_cache_save(void);
    void field_origin_pan_start(s32, s32, s32);
    void world_view_query_selection_begin(void);
    void world_view_end_query_selection_on_active_obj(void);
    void scripting_event_camera_set(s32);
    void script_set_team_state_flag_a(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_show_team_won_message(void);
    s32 manual_completion_objective_descriptor(s32, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    void script_sprite_add(void *, s32, s32);
    s32 get_sprite_state(void *, s32);
    void remove_sprites_by_id(void *, s32);
    void remove_sprite(void *, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    u8 msgAnim0[8], msgAnim1[8], msgAnim2[8], msgAnim3[8];
    void *spriteMgr;
    s32 activeCount;
    switch (eventId) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(0, 2000);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        script_enemy_teams(0, 2);
        script_enemy_teams(2, 0);
        break;
    case 1:
        schedule_script_event(g_script_event_queue, 132, 2500, 0, 0, 0);
        break;
    case 132:
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_origin_pan_start(133, 9, 20);
        break;
    case 133:
        schedule_script_event(g_script_event_queue, 134, 2500, 0, 0, 0);
        break;
    case 134:
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_origin_pan_start(136, 14, 20);
        break;
    case 136:
        world_view_end_query_selection_on_active_obj();
        scripting_event_camera_set(0);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, manual_completion_objective_descriptor(137, 1901), 0);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(139, 0, 10, 20), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(140, 0, 11, 20), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(141, 0, 12, 20), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(142, 0, 13, 20), 1);
        make_board_pos(msgAnim0, 0, 0);
        show_message(1901, msgAnim0, 4000);
        break;
    case 137:
        script_show_team_won_message();
        break;
    case 138:
        activeCount = 0;
        spriteMgr = g_script_sprite_manager;
        if (get_sprite_state(spriteMgr, 139))
            activeCount++;
        spriteMgr = g_script_sprite_manager;
        if (get_sprite_state(spriteMgr, 140))
            activeCount++;
        spriteMgr = g_script_sprite_manager;
        if (get_sprite_state(spriteMgr, 141))
            activeCount++;
        spriteMgr = g_script_sprite_manager;
        if (get_sprite_state(spriteMgr, 142))
            activeCount++;
        if (activeCount == 1) {
            spriteMgr = g_script_sprite_manager;
            remove_sprites_by_id(spriteMgr, 137);
            spriteMgr = g_script_sprite_manager;
            script_sprite_add(spriteMgr, manual_completion_objective_descriptor(137, 1904), 0);
            make_board_pos(msgAnim1, 0, 0);
            show_message(1904, msgAnim1, 4000);
        } else if (activeCount == 2) {
            spriteMgr = g_script_sprite_manager;
            remove_sprites_by_id(spriteMgr, 137);
            spriteMgr = g_script_sprite_manager;
            script_sprite_add(spriteMgr, manual_completion_objective_descriptor(137, 1907), 0);
            make_board_pos(msgAnim2, 0, 0);
            show_message(1907, msgAnim2, 4000);
        } else if (activeCount == 3) {
            spriteMgr = g_script_sprite_manager;
            remove_sprites_by_id(spriteMgr, 137);
            spriteMgr = g_script_sprite_manager;
            script_sprite_add(spriteMgr, manual_completion_objective_descriptor(137, 1910), 0);
            make_board_pos(msgAnim3, 0, 0);
            show_message(1910, msgAnim3, 4000);
        }
        spriteMgr = g_script_sprite_manager;
        if (!get_sprite_state(spriteMgr, 139))
            break;
        spriteMgr = g_script_sprite_manager;
        if (!get_sprite_state(spriteMgr, 140))
            break;
        spriteMgr = g_script_sprite_manager;
        if (!get_sprite_state(spriteMgr, 141))
            break;
        spriteMgr = g_script_sprite_manager;
        if (!get_sprite_state(spriteMgr, 142))
            break;
        spriteMgr = g_script_sprite_manager;
        remove_sprite(spriteMgr, 137);
        break;
    case 139:
        schedule_script_event(g_script_event_queue, 138, 100, 0, 0, 0);
        break;
    case 140:
        schedule_script_event(g_script_event_queue, 138, 100, 0, 0, 0);
        break;
    case 141:
        schedule_script_event(g_script_event_queue, 138, 100, 0, 0, 0);
        break;
    case 142:
        schedule_script_event(g_script_event_queue, 138, 100, 0, 0, 0);
        break;
    default:
        break;
    }
    user_map_apply_floor_events(self, eventId);
}

#pragma thumb on
/* Install overlay 068's event entry thunk as the active overlay handler through
 * overlay_entry_point_set. The intended name of this thunk is ov068_overlay_register.
 * NOTE (same execution): every ovNNN_overlay_register veneer (e.g.
 * ov000_overlay_register, ov061_overlay_register, ov047_overlay_register) runs
 * this same one-call sequence, each passing its own overlay's entry thunk. */
void func_ov068_0216a60c(void) {
    overlay_entry_point_set(&ov068_overlay_entry);
}
