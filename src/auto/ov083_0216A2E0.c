/* 3 functions from 0x0216A2E0 to 0x0216A4D8 (ov083), found by ds-decomp. */
/* Overlay 083 scene setup and event dispatcher: three sub-sprite cards with a guarded selection and one timed animation step. */
#include "common.h"

/* Readability aliases (rename_symbol is blocked by a stale DB entry): the
 * intended names are ov083_overlay_register / ov083_overlay_entry. */
#define ov083_overlay_register func_ov083_0216a4c8
#define ov083_overlay_entry    func_ov083_0216a2e0

extern void ov083_event_dispatch(void **, s32);
extern void *g_script_sprite_manager;
extern void *g_script_event_queue;
extern void overlay_entry_point_set(void (*)(void));

#pragma thumb on
/* Overlay 083 entry point (ov083_overlay_entry): tail-branches to the overlay's
 * event dispatcher so the overlay manager's (owner, eventId) call reaches
 * ov083_event_dispatch.
 * NOTE (same execution): every ovNNN_overlay_entry thunk, e.g.
 * func_ov084_0216a2e0 below, has the same execution — it forwards its
 * arguments to that overlay's dispatcher. */
void func_ov083_0216a2e0(void) {
    ((void (*)(void))ov083_event_dispatch)();
}

#pragma thumb on
#pragma cplusplus on
/* Drives overlay 083's three-card puzzle scene: sets up the HUD and card sprites,
 * spawns the puzzle targets, hides the highlight when a card is cleared, advances
 * the owner and tears the scene down. The CARD_A_CLEARED and CARD_B_CLEARED cases
 * have the same execution; like every sibling overlay dispatcher it ends with
 * user_map_apply_floor_events(owner, eventId). */
extern "C" void ov083_event_dispatch(void **owner, s32 eventId) {
    struct Ov083Callback {
        virtual void slot0(void);
        virtual void slot1(void);
        virtual void slot2(void);
        virtual void slot3(void);
        virtual void slot4(void);
        virtual void slot5(void);
        virtual void slot6(void);
        virtual void call(s32);
    };
    void user_map_apply_floor_events(void **, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 collect_marked_items_objective_descriptor(s32, s32, s32);
    s32 manual_completion_objective_descriptor(s32, s32);
    void field_view_marker_effects_create_for_slot(s32, s32);
    void field_view_marker_effects_remove_for_slot(s32, s32);
    void spawn_puzzle_targets(s32);
    void clear_puzzle_targets(s32);
    void field_origin_tile_cache_save(void);
    void func_02048e48(void);
    void field_set_origin_to_slot(s32);
    void world_view_query_selection_begin(void);
    void world_view_end_query_selection_on_active_obj(void);
    void scripting_event_camera_set(s32);
    void script_show_team_won_message(void);
    void script_set_team_state_flag_a(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_sprite_add(void *, s32, s32);
    s32 get_sprite_state(void *, s32);
    void remove_sprite(void *, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;

    u8 msgPos0[8];
    u8 msgPos1[8];
    void *spriteManager;

    switch (eventId) {
    case OV083_EVT_INIT:
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        break;
    case OV083_EVT_SPAWN_CARDS:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(133, 1734), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(134, 0, 10, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(135, 0, 11, 20), 1);
        spawn_puzzle_targets(10);
        spawn_puzzle_targets(11);
        make_board_pos(msgPos0, 0, 0);
        show_message(1734, msgPos0, 6000);
        schedule_script_event(g_script_event_queue, OV083_EVT_IDLE, 500, 0, 0, 0);
        break;
    case OV083_EVT_CARD_A_CLEARED:
        clear_puzzle_targets(10);
        if (get_sprite_state(g_script_sprite_manager, 135)) {
            remove_sprite(g_script_sprite_manager, 133);
        }
        break;
    case OV083_EVT_CARD_B_CLEARED:
        clear_puzzle_targets(11);
        if (get_sprite_state(g_script_sprite_manager, 134)) {
            remove_sprite(g_script_sprite_manager, 133);
        }
        break;
    case OV083_EVT_ADVANCE_OWNER:
        ((Ov083Callback *)owner)->call(2);
        break;
    case OV083_EVT_START_PUZZLE:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_items_objective_descriptor(136, 1737, 9), 0);
        spawn_puzzle_targets(9);
        field_view_marker_effects_create_for_slot(9, 5);
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_set_origin_to_slot(9);
        schedule_script_event(g_script_event_queue, OV083_EVT_PUZZLE_DONE, 5000, 0, 0, 0);
        break;
    case OV083_EVT_PUZZLE_DONE:
        func_02048e48();
        world_view_end_query_selection_on_active_obj();
        scripting_event_camera_set(0);
        field_view_marker_effects_remove_for_slot(9, 5);
        make_board_pos(msgPos1, 0, 0);
        show_message(1737, msgPos1, 4000);
        break;
    case OV083_EVT_TEARDOWN:
        script_show_team_won_message();
        break;
    case OV083_EVT_IDLE:
        break;
    }
    user_map_apply_floor_events(owner, eventId);
}
#pragma cplusplus reset
/* Intended name: ov083_overlay_register (a stale DB entry blocks rename_symbol;
 * the in-file #define supplies the readable alias). Registers ov083_overlay_entry
 * as the active overlay entry point via overlay_entry_point_set, so events reach
 * ov083_event_dispatch. NOTE (same execution): every ovNNN register veneer —
 * ov006_overlay_register, ov010_register_entry_point, ov084_overlay_register,
 * func_ov090_0216a4ec and the rest — runs the same one-call sequence, each
 * passing its own overlay's entry thunk. */
void func_ov083_0216a4c8(void) {
    overlay_entry_point_set(&ov083_overlay_entry);
}
