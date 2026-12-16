/* 3 functions from 0x0216A2E0 to 0x0216A434 (ov019), found by ds-decomp. */
/* Overlay 019 event dispatcher: creates a handful of sprites through the OAM manager
   g_script_sprite_manager, plays effects via g_script_event_queue, and notifies the owning object. */
#include "common.h"
#pragma cplusplus on
class Ov019Object {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void action(s32);
};
#pragma cplusplus off

#pragma thumb on
/* Overlay 019 entry trampoline: jumps to ov019_event_dispatch without forwarding
 * arguments. Same execution as the entry veneers of the other overlays; only the
 * dispatcher each one points at differs. */
void func_ov019_0216a2e0(void) {
    void ov019_event_dispatch(void *, s32);
    ((void (*)(void))ov019_event_dispatch)();
}

#pragma cplusplus on
/* Overlay 019's scripted-scene event dispatcher. Switches on eventId to spawn script
 * sprites and a board-positioned message through g_script_sprite_manager, clear
 * selections, and drive the owner's virtual action(); after the switch it always
 * calls the base handler user_map_apply_floor_events. Same execution as the other
 * ovNNN_event_dispatch siblings at 0x0216A2E8 (ov017_event_dispatch,
 * ov083_event_dispatch); only the case bodies differ. */
extern "C" void ov019_event_dispatch(void *context, s32 eventId) {
    void user_map_apply_floor_events(void *, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    s32 manual_completion_objective_descriptor(s32, s32);
    void field_view_marker_effects_create_for_slot(s32, s32);
    void spawn_puzzle_targets(s32);
    void script_show_team_won_message(void);
    void script_queue_effect_for_unrelated_team(void);
    void script_set_team_state_flag_a(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_sprite_add(void *, s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    u8 boardPosA[8];
    u8 boardPosB[8];
    void *spriteManager;
    void script_set_team_state_flag_b(s32, s32);
    void remove_sprites_by_id(void *, s32);
    void release_slot_group_units(s32);
    s32 retrieve_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 protect_marked_units_objective_descriptor(s32, s32, s32, s32);
    switch (eventId) {
    case OV019_EVT_INIT:
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        script_enemy_teams(0, 2);
        script_enemy_teams(2, 0);
        script_set_team_state_flag_b(2, 0);
        break;
    case OV019_EVT_SPAWN_SPRITES:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, retrieve_marked_units_objective_descriptor(132, 2403, 9, 4), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, protect_marked_units_objective_descriptor(133, 2403, 9, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(134, 2403, 4), 1);
        spawn_puzzle_targets(9);
        make_board_pos(boardPosA, 0, 0);
        show_message(2403, boardPosA, 4000);
        break;
    case OV019_EVT_SPRITE_CLEARED:
        remove_sprites_by_id(g_script_sprite_manager, 133);
        release_slot_group_units(9);
        ((Ov019Object *)context)->action(2);
        break;
    case OV019_EVT_CLEAR_SELECTION:
        script_queue_effect_for_unrelated_team();
        break;
    case OV019_EVT_START_PUZZLE:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(135, 2406, 10, 20), 0);
        spawn_puzzle_targets(10);
        make_board_pos(boardPosB, 0, 0);
        show_message(2406, boardPosB, 4000);
        break;
    case OV019_EVT_APPEND_FINISH_TEXT:
        script_show_team_won_message();
        break;
    }
    user_map_apply_floor_events(context, eventId);
}
#pragma cplusplus off
/* Install overlay 019's event entry trampoline as the active overlay handler by
 * handing it to overlay_entry_point_set. NOTE (same execution): every other
 * ovNNN registration veneer installs its own entry trampoline the same way; only
 * the trampoline passed differs. */
void func_ov019_0216a424(void) {
    overlay_entry_point_set(&func_ov019_0216a2e0);
}
