/* 3 functions from 0x0216A2E0 to 0x0216A3DC (ov079), found by ds-decomp. */
/* Overlay 079 event dispatcher: a small HUD-focused scene that spawns sprite 133 and
   text 1789, with sound cue 132. */
#include "common.h"

/* Readability aliases (rename_symbol is blocked by a stale DB entry): the
 * intended names are ov079_overlay_register / ov079_overlay_entry. */
#define ov079_overlay_register func_ov079_0216a3cc
#define ov079_overlay_entry    func_ov079_0216a2e0

#pragma thumb on
void ov079_event_dispatch();
/* Entry trampoline for overlay 079: forwards to the overlay's event dispatcher. */
void func_ov079_0216a2e0(void) {
    ov079_event_dispatch();
}

/* Likely name: overlay_event_dispatch
 * Events: 0 sets timers, 1 configures the HUD, spawns sprite 133 with text 1789 and
 * starts sound 132, 132 is a no-op, 133 tears down. */
void ov079_event_dispatch(void *context, s32 eventId) {
    void script_set_team_state_flag_a(s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void mission_base_setup_ai_group(s32, s32);
    void scripting_macros_set_squad_group_order_flags(s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags_alt(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags(s32, s32);
    void scripting_macros_set_ai_request_count(s32, s32);
    void scripting_macros_set_ai_request_count_direct(s32, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    void script_sprite_add(void *, s32, s32);
    void make_board_pos(void *, s32, s32);
    void show_message(s32, void *, s32);
    void spawn_puzzle_targets(s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void script_show_team_won_message(void);
    void user_map_apply_floor_events(void *, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;

    u8 promptPos[8];
    void *spriteManager;

    /* Handle one event of overlay 079's scripted puzzle scene: start the
     * direction timers, configure the HUD/AI group, spawn the prompt sprite
     * with text 1789 and the puzzle targets, schedule the idle cue, then
     * service the teardown cue.  The trailing call forwards the event to the
     * board overlay.  NOTE (same execution): this dispatch skeleton is shared
     * with ov041_event_dispatch, ov045_event_dispatch and the other
     * ovNNN_event_dispatch siblings at 0x0216A2E8; only the case bodies differ. */
    switch (eventId) {
    case OV079_EVT_INIT:
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(1, 1000);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        break;
    case OV079_EVT_SPAWN:
        mission_base_setup_ai_group(1, 20);
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_squad_ai_setup_flags_alt(1, 1);
        scripting_macros_set_squad_ai_setup_flags(1, 0);
        scripting_macros_set_ai_request_count(1, 1);
        scripting_macros_set_ai_request_count_direct(1, 2);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(OV079_SPRITE_ID, OV079_MSG_PROMPT, OV079_TARGET_ID, 20), 0);
        make_board_pos(promptPos, 0, 0);
        show_message(OV079_MSG_PROMPT, promptPos, 6000);
        spawn_puzzle_targets(OV079_TARGET_ID);
        schedule_script_event(g_script_event_queue, OV079_EVT_IDLE, 500, 0, 0, 0);
        break;
    case OV079_EVT_IDLE:
        break;
    case OV079_EVT_TEARDOWN:
        script_show_team_won_message();
        break;
    }

    user_map_apply_floor_events(context, eventId);
}

#pragma thumb on
/* Registers overlay 079's entry-point thunk as the active overlay entry point via
 * overlay_entry_point_set, so overlay_entry_dispatch routes events to this overlay.
 * Intended name: ov079_overlay_register.
 * NOTE (same execution): every ovNNN register veneer (ov006_overlay_register,
 * ov072_overlay_register, func_ov090_0216a4ec, ...) runs the same one-call
 * sequence, each passing its own overlay's dispatch thunk. */
void func_ov079_0216a3cc(void) {
    overlay_entry_point_set(&ov079_overlay_entry);
}
