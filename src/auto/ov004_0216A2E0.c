/* 3 functions from 0x0216A2E0 to 0x0216A3A8 (ov004), found by ds-decomp. */
/* Overlay 004 scene event dispatcher: builds a small sprite/sound scene and
   forwards events to the shared UI/sound managers. */
#include "common.h"

#pragma thumb on
void ov004_event_dispatch();
/* Overlay 004's entry trampoline: forwards straight to the overlay's event
 * dispatcher, ov004_event_dispatch.
 * Same execution in every overlay: the ovNNN_overlay_entry trampoline just
 * tail-calls its own ovNNN_event_dispatch, so only the target differs. */
void ov004_overlay_entry(void) {
    ov004_event_dispatch();
}

/* Overlay 004 scripted-scene event dispatcher: case 0 starts the direction timers
 * and buttons, case 1 spawns sprite 133 carrying text 2692, spawns the puzzle
 * targets and schedules the idle cue 132, case 132 shows message 2692 and case
 * 133 appends the finish text. Every event ends by refreshing the current floor.
 * NOTE (same execution): the dispatch skeleton at 0x0216A2E8 is shared with the
 * other ovNNN_event_dispatch siblings (ov006_event_dispatch, ov046_event_dispatch,
 * ov011_event_dispatch, ...); only the case bodies differ. */
void ov004_event_dispatch(void *context, s32 eventId) {
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void script_set_team_state_flag_a(s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    s32 collect_marked_items_objective_descriptor(s32, s32, s32);
    void script_sprite_add(void *, s32, s32);
    void spawn_puzzle_targets(s32);
    void field_view_marker_effects_create_for_slot(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void make_board_pos(void *, s32, s32);
    void show_message(s32, void *, s32);
    void script_show_team_won_message(void);
    void user_map_apply_floor_events(void *, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;

    u8 boardPos[8];
    void *spriteManager;
    s32 messageId;

    switch (eventId) {
    case OV004_EVT_INIT:
        scripting_macros_set_team_dir_effect_value(0, 1000);
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        break;
    case OV004_EVT_SPAWN:
        spriteManager = g_script_sprite_manager;
        messageId = OV004_MSG_PROMPT;
        script_sprite_add(spriteManager, collect_marked_items_objective_descriptor(OV004_SPRITE_ID, messageId, OV004_TARGET_ID), 0);
        spawn_puzzle_targets(OV004_TARGET_ID);
        field_view_marker_effects_create_for_slot(OV004_TARGET_ID, 2);
        schedule_script_event(g_script_event_queue, OV004_EVT_IDLE, 2000, 0, 0, 0);
        break;
    case OV004_EVT_IDLE:
        make_board_pos(boardPos, 0, 0);
        show_message(OV004_MSG_PROMPT, boardPos, 4000);
        break;
    case OV004_EVT_TEARDOWN:
        script_show_team_won_message();
        break;
    }

    user_map_apply_floor_events(context, eventId);
}

#pragma thumb on
/* Same execution as the other ovNNN_overlay_register stubs (ov088, ov089, ov090, ...):
 * each publishes its overlay's entry trampoline via overlay_entry_point_set. */
void ov004_overlay_register(void) {
    overlay_entry_point_set(&ov004_overlay_entry);
}
