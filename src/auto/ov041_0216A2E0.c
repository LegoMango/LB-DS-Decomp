/* 3 functions from 0x0216A2E0 to 0x0216A40C (ov041), found by ds-decomp. */
/* Overlay 041 event dispatcher: a compact single-stage scene that spawns sprite 133
   in g_script_sprite_manager and plays sound 132 through g_script_event_queue. */
#include "common.h"

#define ov041_overlay_entry func_ov041_0216a2e0

extern void ov041_event_dispatch();

#pragma thumb on
/* Overlay 041's entry trampoline: forwards straight to the overlay's event
 * dispatcher, ov041_event_dispatch (the owner and event id are passed through
 * untouched).
 * Same execution in every overlay: the ovNNN_overlay_entry trampoline just
 * tail-calls its own ovNNN_event_dispatch, so only the target differs. */
void func_ov041_0216a2e0(void) {
    void ov041_event_dispatch();
    ov041_event_dispatch();
}

/* Overlay 041 board/puzzle event dispatcher: case 0 sets up team pairings and two
 * sim-direction timers, case 1 configures the round's gauge/AI settings, spawns
 * sprite 133 (text 2262), spawns puzzle targets and schedules the delayed idle cue;
 * case 133 tears the round down. Every event ends by refreshing the current floor.
 * NOTE (same execution): the dispatch skeleton at 0x0216A2E8 is shared with the other
 * ovNNN_event_dispatch siblings (ov045, ov079, ov089, ...); only case bodies differ. */
void ov041_event_dispatch(void *context, s32 eventId) {
    void user_map_apply_floor_events(void *, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    void scripting_macros_set_squad_team_color(s32, s32);
    void scripting_macros_set_ai_area_target_for_slot(s32, s32);
    void scripting_macros_set_ai_area_target_for_slot_alt(s32, s32);
    void scripting_macros_set_squad_group_order_flags(s32, s32);
    void scripting_macros_set_ai_unit_request(s32, s32, s32, s32);
    void scripting_macros_set_ai_request_count(s32, s32);
    void scripting_macros_set_ai_request_count_direct(s32, s32);
    void spawn_puzzle_targets(s32);
    void script_show_team_won_message(void);
    void script_set_team_state_flag_a(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_sprite_add(void *, s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    u8 boardPos[8];
    void *spriteManager;

    if (eventId > OV041_EVT_IDLE)
        goto check_teardown;
    if (eventId >= OV041_EVT_IDLE)
        goto dispatch_end;
    if (eventId > OV041_EVT_SPAWN)
        goto dispatch_end;
    if (eventId < 0)
        goto dispatch_end;
    switch (eventId) {
    case OV041_EVT_INIT:
        goto case_init;
    case OV041_EVT_SPAWN:
        goto case_spawn;
    }
    goto dispatch_end;
check_teardown:
    switch (eventId) {
    case OV041_EVT_TEARDOWN:
        goto do_teardown;
    default:
        goto dispatch_end;
    }
case_init:
    script_set_team_state_flag_a(1, 1);
    script_enemy_teams(1, 2);
    script_enemy_teams(2, 1);
    scripting_macros_set_team_dir_effect_value(1, OV041_TIMER_INIT_MS);
    scripting_macros_set_team_dir_effect_value(0, 1000);
    goto dispatch_end;
case_spawn:
    scripting_macros_set_squad_team_color(1, 0);
    scripting_macros_set_ai_area_target_for_slot(1, 9);
    scripting_macros_set_ai_area_target_for_slot_alt(1, 10);
    scripting_macros_set_squad_group_order_flags(1, 1);
    scripting_macros_set_ai_unit_request(1, 2, 3, 0);
    scripting_macros_set_ai_unit_request(1, 3, 2, 0);
    scripting_macros_set_ai_unit_request(1, 4, 2, 0);
    scripting_macros_set_ai_request_count(1, 0);
    scripting_macros_set_ai_request_count_direct(1, 0);
    spriteManager = g_script_sprite_manager;
    script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(133, OV041_MSG_PROMPT, OV041_TARGET_ID, 20), 0);
    spawn_puzzle_targets(OV041_TARGET_ID);
    make_board_pos(boardPos, 0, 0);
    show_message(OV041_MSG_PROMPT, boardPos, 6000);
    schedule_script_event(g_script_event_queue, OV041_EVT_IDLE, 500, 0, 0, 0);
    goto dispatch_end;
do_teardown:
    script_show_team_won_message();
    goto dispatch_end;
dispatch_end:
    user_map_apply_floor_events(context, eventId);
}

#pragma thumb on
/* Installs this overlay's entry trampoline as the active overlay entry point.
 * NOTE (same execution): every ovNNN register veneer is this same one-call
 * overlay_entry_point_set sequence; only the trampoline passed differs. */
void func_ov041_0216a3fc(void) {
    overlay_entry_point_set(&ov041_overlay_entry);
}
