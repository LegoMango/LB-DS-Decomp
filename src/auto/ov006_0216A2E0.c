/* 3 functions from 0x0216A2E0 to 0x0216A39C (ov006), found by ds-decomp. */
/* Overlay 006 scene setup and event dispatcher: creates the battle sprite and its sound cues from the shared sprite/sound managers. */
#include "common.h"

extern void ov006_event_dispatch();

#pragma thumb on
/* Overlay 006's entry trampoline: forwards straight to the overlay's event
 * dispatcher, ov006_event_dispatch.
 * Same execution in every overlay: the ovNNN_overlay_entry trampoline just
 * tail-calls its own ovNNN_event_dispatch, so only the target differs. */
void ov006_overlay_entry(void) {
    void ov006_event_dispatch();
    ov006_event_dispatch();
}

/* Overlay 006's scripted battle-scene event dispatcher: sets up the HUD and panels on
 * init, spawns the prompt sprite and posts the delayed idle cue on spawn, shows the
 * prompt message on that cue, and tears the scene down on teardown.  Every event is
 * then forwarded to the shared event callback.
 * NOTE (same execution): the switch-then-forward skeleton is identical to the other
 * ovNNN_event_dispatch siblings (ov004_event_dispatch, ov011_event_dispatch,
 * ov046_event_dispatch, ...); only the case bodies and their ids differ. */
void ov006_event_dispatch(void *context, s32 eventId) {
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void script_set_team_state_flag_a(s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    void script_sprite_add(void *, s32, s32);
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
    case OV006_EVT_INIT:
        scripting_macros_set_team_dir_effect_value(0, 1000);
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        break;
    case OV006_EVT_SPAWN:
        spriteManager = g_script_sprite_manager;
        messageId = OV006_MSG_PROMPT;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(OV006_SPRITE_ID, messageId, OV006_TARGET_ID, 20), 0);
        schedule_script_event(g_script_event_queue, OV006_EVT_IDLE, 2000, 0, 0, 0);
        break;
    case OV006_EVT_IDLE:
        make_board_pos(boardPos, 0, 0);
        show_message(OV006_MSG_PROMPT, boardPos, 4000);
        break;
    case OV006_EVT_TEARDOWN:
        script_show_team_won_message();
        break;
    }

    user_map_apply_floor_events(context, eventId);
}

#pragma thumb on
/* Installs overlay 006's entry-point thunk as the active overlay entry point via
 * overlay_entry_point_set. NOTE (same execution): the other ovNNN register veneers —
 * ov012_register_entry_point, func_ov090_0216a4ec and the rest — run the same one-call
 * sequence, each passing its own overlay's dispatch thunk. */
void ov006_overlay_register(void) {
    overlay_entry_point_set(&ov006_overlay_entry);
}
