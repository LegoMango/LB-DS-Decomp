/* 3 functions from 0x0216A2E0 to 0x0216A3A4 (ov046), found by ds-decomp. */
/* Overlay 046 scene setup and event dispatcher for the tutorial-style encounter started by this overlay. */
#include "common.h"

#pragma thumb on
M2C_UNK ov046_event_dispatch();
/* Overlay 046 entry point: a literal-pool thunk that tail-calls this overlay's event
 * dispatcher, ov046_event_dispatch. Same execution as the other overlays' entry thunks
 * (e.g. ov043's func_ov043_0216a2e0), each forwarding to its own dispatcher. */
M2C_UNK func_ov046_0216a2e0(void) {
    return ov046_event_dispatch();
}

/* Overlay 046 scripted-puzzle event dispatcher: case 0 starts the HUD/direction
 * timers, case 1 spawns the prompt sprite carrying text 1501, spawns puzzle targets
 * and posts the delayed prompt cue, case 134 shows that text at the board position
 * and case 133 tears the scene down. Every event forwards to the shared UI/sound
 * manager. NOTE (same execution): the dispatch skeleton at 0x0216A2E8 is shared with
 * the other ovNNN_event_dispatch siblings (ov004_event_dispatch,
 * ov011_event_dispatch, ov006_event_dispatch, ...); only the case bodies differ. */
M2C_UNK ov046_event_dispatch(void *context, s32 eventId) {
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void script_set_team_state_flag_a(s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    void script_sprite_add(void *, s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void spawn_puzzle_targets(s32);
    void field_view_marker_effects_create_for_slot(s32, s32);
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
    case OV046_EVT_INIT:
        scripting_macros_set_team_dir_effect_value(0, 1500);
        script_set_team_state_flag_a(1, 1);
        break;
    case OV046_EVT_SPAWN:
        spriteManager = g_script_sprite_manager;
        messageId = OV046_MSG_PROMPT;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(OV046_SPRITE_ID, messageId, 2), 0);
        schedule_script_event(g_script_event_queue, OV046_EVT_PROMPT, 2000, 0, 0, 0);
        spawn_puzzle_targets(OV046_TARGET_ID);
        field_view_marker_effects_create_for_slot(OV046_TARGET_ID, 2);
        break;
    case OV046_EVT_PROMPT:
        make_board_pos(boardPos, 0, 0);
        show_message(OV046_MSG_PROMPT, boardPos, 4000);
        break;
    case OV046_EVT_TEARDOWN:
        script_show_team_won_message();
        break;
    }

    user_map_apply_floor_events(context, eventId);
}

#pragma thumb on
/* Installs this overlay's entry-point thunk as the active overlay entry point via
 * overlay_entry_point_set, so overlay_entry_dispatch routes events to ov046_event_dispatch.
 * NOTE (same execution): every other overlay register veneer (ov006_overlay_register,
 * ov011_register_entry_point, ...) runs the same one-call sequence, each passing its own
 * overlay's entry thunk. */
void func_ov046_0216a394(void) {
    overlay_entry_point_set(&func_ov046_0216a2e0);
}
