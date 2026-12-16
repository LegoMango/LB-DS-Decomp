/* 3 functions from 0x0216A2E0 to 0x0216A3E0 (ov011), found by ds-decomp. */
/* Overlay 011 scene setup and event dispatcher: builds the sprite and UI panels and plays the associated sound/animation cues. */
#include "common.h"

#pragma thumb on
void ov011_event_dispatch();
/* Overlay 011 entry point: tail-calls the overlay's event dispatcher.
 * NOTE (same execution): every ovNNN_entry_point veneer is the same two
 * instructions, loading its dispatcher's address and branching to it. */
void ov011_entry_point(void) {
    ov011_event_dispatch();
}

/* Overlay 011 scripted-scene event dispatcher: case 0 sets up the HUD and panel 1,
 * case 1 spawns sprite 133 with text 2780, starts the delayed prompt cue 132 and
 * configures UI panels 1-4, case 132 shows message 2780, and case 133 tears the
 * scene down. Every event ends by refreshing the current floor.
 * NOTE (same execution): the dispatch skeleton at 0x0216A2E8 is shared with the
 * other ovNNN_event_dispatch siblings (ov041, ov045, ov079, ov089, ...); only
 * the case bodies differ. */
void ov011_event_dispatch(void *context, s32 eventId) {
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void script_set_team_state_flag_a(s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    s32 collect_marked_items_objective_descriptor(s32, s32, s32);
    void script_sprite_add(void *, s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void mission_base_setup_ai_group(s32, s32);
    void scripting_macros_set_squad_group_order_flags(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags_alt(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags(s32, s32);
    void scripting_macros_set_ai_request_count(s32, s32);
    void scripting_macros_set_ai_request_count_direct(s32, s32);
    void make_board_pos(void *, s32, s32);
    void show_message(s32, void *, s32);
    void script_show_team_won_message(void);
    void user_map_apply_floor_events(void *, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;

    u8 boardPos[8];
    void *spriteManager;

    switch (eventId) {
    case OV011_EVT_INIT:
        scripting_macros_set_team_dir_effect_value(0, 2500);
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        break;
    case OV011_EVT_SPAWN:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_items_objective_descriptor(OV011_SPRITE_ID, OV011_MSG_PROMPT, OV011_TARGET_ID), 0);
        schedule_script_event(g_script_event_queue, OV011_EVT_IDLE, 2000, 0, 0, 0);
        scripting_macros_set_team_dir_effect_value(1, 1000);
        mission_base_setup_ai_group(1, 20);
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 1);
        scripting_macros_set_squad_ai_setup_flags_alt(1, 1);
        scripting_macros_set_squad_ai_setup_flags(1, 1);
        scripting_macros_set_ai_request_count(1, 2);
        scripting_macros_set_ai_request_count_direct(1, 4);
        break;
    case OV011_EVT_IDLE:
        make_board_pos(boardPos, 0, 0);
        show_message(OV011_MSG_PROMPT, boardPos, 4000);
        break;
    case OV011_EVT_TEARDOWN:
        script_show_team_won_message();
        break;
    }

    user_map_apply_floor_events(context, eventId);
}

#pragma thumb on
/* Install overlay 011's entry-point thunk as the active overlay entry point, so
 * overlay_entry_dispatch routes this overlay's events to ov011_event_dispatch.
 * NOTE (same execution): ov001_register_entry_point, ov002_register_entry_point
 * and every other overlay's register stub make the same one-call
 * overlay_entry_point_set with their own entry thunk. */
void ov011_register_entry_point(void) {
    overlay_entry_point_set(&ov011_entry_point);
}
