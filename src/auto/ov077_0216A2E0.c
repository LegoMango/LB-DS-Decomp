/* 3 functions from 0x0216A2E0 to 0x0216A4BC (ov077), found by ds-decomp. */
/* Overlay 077 event dispatcher: a stepwise scene with sprites in g_script_sprite_manager,
   sound cues in g_script_event_queue, and owner callbacks through Ov077Class::v7(). */
#include "common.h"

void ov077_event_dispatch(void **, s32);
extern void *g_script_sprite_manager;
extern void *g_script_event_queue;

/* Readable aliases (rename_symbol is blocked by a stale DB entry): intended names
 * ov077_register_entry_point / ov077_overlay_entry map back to the tied symbols. */
#define ov077_register_entry_point func_ov077_0216a4ac
#define ov077_overlay_entry func_ov077_0216a2e0

#pragma cplusplus on
struct Ov077Class {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(s32);
};
#pragma cplusplus reset


#pragma thumb on
/* Overlay 077 entry thunk: forwards the overlay owner and script event to
 * ov077_event_dispatch. Same execution as every other ovNNN entry thunk. */
void func_ov077_0216a2e0(void **owner, s32 eventId) {
    ov077_event_dispatch(owner, eventId);
}

#pragma cplusplus on
/* Drives overlay 077's sprite-selection puzzle scene: sets up the HUD and target sprites,
 * spawns the puzzle targets, shows board-positioned messages and advances the owner through
 * Ov077Class::v7(). Same execution as ov083_event_dispatch and the other sibling dispatchers
 * at 0x0216A2E8 (only the case bodies differ); like all of them it ends with
 * user_map_apply_floor_events(owner, eventId). */
extern "C" void ov077_event_dispatch(void **owner, s32 eventId) {
    void user_map_apply_floor_events(void**, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 collect_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    void spawn_puzzle_targets(s32);
    void clear_puzzle_targets(s32);
    void script_show_team_won_message(void);
    void script_queue_effect_for_unrelated_team(void);
    void script_set_team_state_flag_a(s32, s32);
    void script_set_team_state_flag_b(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_ally_teams(s32, s32);
    void script_sprite_add(void*, s32, s32);
    s32 get_sprite_state(void*, s32);
    void remove_sprite(void*, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void*, s32, s32, s32, s32, s32);
    void show_message(s32, void*, s32);
    void make_board_pos(void*, s32, s32);

    u8 msgPos0[8], msgPos1[8], msgPos2[8];
    void *spriteManager;

    switch (eventId) {
    case OV077_EVT_INIT:
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        scripting_macros_set_team_dir_effect_value(1, 10000);
        script_enemy_teams(0, 2);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 0);
        script_enemy_teams(2, 1);
        script_set_team_state_flag_b(2, 0);
        break;
    case OV077_EVT_SPAWN_SPRITES:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_units_objective_descriptor(133, 1776, 9, 0), 0);
        spawn_puzzle_targets(9);
        make_board_pos(msgPos0, 0, 0);
        show_message(1776, msgPos0, 6000);
        schedule_script_event(g_script_event_queue, OV077_EVT_IDLE, 500, 0, 0, 0);
        break;
    case OV077_EVT_OBJECT_A_SELECTED:
        clear_puzzle_targets(9);
        ((Ov077Class *)owner)->v7(2);
        break;
    case OV077_EVT_START_PUZZLE:
        script_ally_teams(1, 2);
        script_ally_teams(2, 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(134, 1782, 9, 20), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(135, 0, 6), 1);
        make_board_pos(msgPos1, 0, 0);
        show_message(1782, msgPos1, 4000);
        break;
    case OV077_EVT_OBJECT_B_CLEARED:
        if (get_sprite_state(g_script_sprite_manager, 135) == 0)
            script_queue_effect_for_unrelated_team();
        break;
    case OV077_EVT_OBJECT_C_CLEARED:
        ((Ov077Class *)owner)->v7(4);
        remove_sprite(g_script_sprite_manager, 134);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(136, 1779, 10, 20), 0);
        make_board_pos(msgPos2, 0, 0);
        show_message(1779, msgPos2, 4000);
        break;
    case OV077_EVT_TEARDOWN:
        script_show_team_won_message();
        break;
    case OV077_EVT_IDLE:
        break;
    }
    user_map_apply_floor_events(owner, eventId);
}
#pragma cplusplus reset
/* Intended name: ov077_register_entry_point (rename_symbol blocked by a stale DB entry).
 * Installs overlay 077's entry-point thunk (the forwarding stub to ov077_event_dispatch)
 * as the active overlay entry point through overlay_entry_point_set. NOTE (same execution):
 * every other ovNNN register veneer (ov006_overlay_register, ov012_register_entry_point,
 * func_ov015_0216a3f4, ov090_0216a4ec, ...) runs the same one-call sequence, each passing
 * its own overlay's dispatch thunk. */
void func_ov077_0216a4ac(void) {
    overlay_entry_point_set(&ov077_overlay_entry);
}
