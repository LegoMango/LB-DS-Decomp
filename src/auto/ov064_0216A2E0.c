/* 3 functions from 0x0216A2E0 to 0x0216A380 (ov064), found by ds-decomp. */
/* Overlay 064 event dispatcher: a minimal one-target scene that spawns sprite 132 in
   g_script_sprite_manager, shows text 1861, and updates the owner's virtual method1c(). */
#include "common.h"

#pragma cplusplus on
struct Ov064Obj {
    virtual void dummy0();
    virtual void dummy1();
    virtual void dummy2();
    virtual void dummy3();
    virtual void dummy4();
    virtual void dummy5();
    virtual void dummy6();
    virtual void method1c(s32);
};
#pragma cplusplus off

#pragma thumb on
/* Overlay 064 entry-point thunk: forwards to the overlay's event dispatcher,
 * ov064_event_dispatch. NOTE (same execution): every ovNNN entry thunk is the
 * same one-call wrapper; only the dispatcher it forwards to differs. */
void func_ov064_0216a2e0(void) {
    void ov064_event_dispatch(void);
    ov064_event_dispatch();
}

#pragma cplusplus on
/* Handles one overlay-064 event: starts the HUD/timers, spawns the prompt sprite
 * and puzzle targets while advancing the owner, then appends the finish text on
 * teardown.  The event is always forwarded to user_map_apply_floor_events.  The switch-then-
 * forward skeleton is shared with the other ovNNN_event_dispatch siblings. */
extern "C" void ov064_event_dispatch(void *context, s32 eventId) {
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void script_set_team_state_flag_a(s32, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    void script_sprite_add(void *, s32, s32);
    void spawn_puzzle_targets(s32);
    void make_board_pos(void *, s32, s32);
    void show_message(s32, void *, s32);
    void script_show_team_won_message(void);
    void user_map_apply_floor_events(void *, s32);
    extern void *g_script_sprite_manager;

    u8 positionBuf[8];
    void *spriteManager;
    s32 messageId;

    switch (eventId) {
    case OV064_EVT_INIT:
        scripting_macros_set_team_dir_effect_value(0, OV064_INIT_DELAY);
        script_set_team_state_flag_a(1, 1);
        break;
    case OV064_EVT_SPAWN:
        spriteManager = g_script_sprite_manager;
        messageId = OV064_MSG_PROMPT;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(OV064_SPRITE_ID, messageId, OV064_TARGET_ID, 20), 0);
        spawn_puzzle_targets(OV064_TARGET_ID);
        ((Ov064Obj *)context)->method1c(2);
        make_board_pos(positionBuf, 0, 0);
        show_message(OV064_MSG_PROMPT, positionBuf, OV064_MSG_DURATION);
        break;
    case OV064_EVT_TEARDOWN:
        script_show_team_won_message();
        break;
    }

    user_map_apply_floor_events(context, eventId);
}
#pragma cplusplus off

#pragma thumb on
/* Registers overlay 064's entry-point thunk as the active overlay entry point via
 * overlay_entry_point_set, so overlay_entry_dispatch routes events to this overlay.
 * NOTE (same execution): every ovNNN register veneer (ov006_overlay_register,
 * ov012_register_entry_point, func_ov090_0216a4ec, ...) runs the same one-call
 * sequence, each passing its own overlay's dispatch thunk. */
void func_ov064_0216a370(void) {
    overlay_entry_point_set(&func_ov064_0216a2e0);
}
