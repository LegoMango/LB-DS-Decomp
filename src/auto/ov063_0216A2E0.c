/* 3 functions from 0x0216A2E0 to 0x0216A4D8 (ov063), found by ds-decomp. */
/* Overlay 063 event dispatcher: spawns four targets in g_script_sprite_manager and checks all
   of them before clearing the scene via g_script_event_queue. */
#include "common.h"
extern void ov063_event_dispatch();
extern s32 g_script_sprite_manager;
extern s32 g_script_event_queue;

/* Readability alias for overlay 063's entry trampoline. rename_symbol is blocked
 * in this project by a stale DB entry, so the readable name is introduced here. */
#define ov063_entry_point func_ov063_0216a2e0

#pragma thumb on
/* Overlay 063 entry point: a two-instruction veneer that tail-jumps to the
 * overlay's scene/event dispatcher, ov063_event_dispatch.
 * NOTE (same execution): every ovNNN entry veneer does the same tail-jump to
 * its overlay's dispatcher, e.g. func_ov061_0216a2e0 -> func_ov061_0216a2e8. */
void func_ov063_0216a2e0(void) {
    void ov063_event_dispatch();
    ov063_event_dispatch();
}

/* Overlay 063 scene event dispatcher: event 0 starts input/timers, 1 spawns sprites
   133-137 and four puzzle targets with message 1940, 132 shows that message, events
   134-137 each schedule the same completion check, 138 removes sprite 133 once every
   target is done, and 133 tears the scene down; all events end at the base handler.
   NOTE (same execution): cases 134-137 are identical, and this dispatcher follows the
   same event-dispatch shape as ov051_event_dispatch and the other ovNNN siblings. */
void ov063_event_dispatch(void *owner, s32 eventId) {
    void user_map_apply_floor_events(void *, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 manual_completion_objective_descriptor(s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    void spawn_puzzle_targets(s32);
    void script_set_team_state_flag_a(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_sprite_add(s32, s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(s32, s32, s32, s32, s32, s32);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    s32 get_sprite_state(s32, s32);
    void remove_sprite(s32, s32);
    void script_show_team_won_message(void);
    extern s32 g_script_sprite_manager;
    extern s32 g_script_event_queue;
    u8 positionBuf[8];
    s32 spriteManager;
    switch (eventId) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        script_set_team_state_flag_a(2, 1);
        scripting_macros_set_team_dir_effect_value(0, 2000);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        script_enemy_teams(1, 2);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(133, 1940), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(134, 1940, 9, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(135, 1940, 10, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(136, 1940, 11, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(137, 1940, 12, 20), 1);
        spawn_puzzle_targets(9);
        spawn_puzzle_targets(10);
        spawn_puzzle_targets(11);
        spawn_puzzle_targets(12);
        schedule_script_event(g_script_event_queue, 132, 2000, 0, 0, 0);
        break;
    case 132:
        make_board_pos(positionBuf, 0, 0);
        show_message(1940, positionBuf, 4000);
        break;
    case 134:
        schedule_script_event(g_script_event_queue, 138, 100, 0, 0, 0);
        break;
    case 135:
        schedule_script_event(g_script_event_queue, 138, 100, 0, 0, 0);
        break;
    case 136:
        schedule_script_event(g_script_event_queue, 138, 100, 0, 0, 0);
        break;
    case 137:
        schedule_script_event(g_script_event_queue, 138, 100, 0, 0, 0);
        break;
    case 138:
        if (!get_sprite_state(g_script_sprite_manager, 134))
            break;
        if (!get_sprite_state(g_script_sprite_manager, 135))
            break;
        if (!get_sprite_state(g_script_sprite_manager, 136))
            break;
        if (!get_sprite_state(g_script_sprite_manager, 137))
            break;
        remove_sprite(g_script_sprite_manager, 133);
        break;
    case 133:
        script_show_team_won_message();
        break;
    }
    user_map_apply_floor_events(owner, eventId);
}

#pragma thumb on
/* Registers overlay 063's entry-point trampoline as the active overlay entry point
 * through overlay_entry_point_set, so overlay events reach ov063_event_dispatch.
 * NOTE (same execution): every ovNNN register stub is this same one-call
 * overlay_entry_point_set sequence, each passing its own overlay's entry thunk
 * (e.g. ov010_register_entry_point, ov011_register_entry_point). */
void func_ov063_0216a4c8(void) {
    overlay_entry_point_set(&ov063_entry_point);
}
