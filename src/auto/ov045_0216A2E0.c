/* 3 functions from 0x0216A2E0 to 0x0216A408 (ov045), found by ds-decomp. */
/* Overlay 045 event dispatcher: a short scene that configures the HUD, spawns
   sprite 133 and text 2355, and plays sound 132. */
#include "common.h"

/* Overlay 045 entry point, registered by func_ov045_0216a3f8 below. */
#define ov045_overlay_entry func_ov045_0216a2e0

#pragma thumb on
/* Overlay 045 entry trampoline: tail-jumps to ov045_event_dispatch, overlay 045's
 * event handler (the trampoline is registered by func_ov045_0216a3f8 below).
 * NOTE (same execution): every ovNNN overlay entry trampoline is the same bare
 * tail-jump to its own overlay's event handler; only the dispatch target differs. */
void func_ov045_0216a2e0(void) {
    extern void ov045_event_dispatch();
    ov045_event_dispatch();
}

/* Handle one event of overlay 045's scripted puzzle scene: set up the team
 * direction timers/buttons, configure the gauge and AI group, spawn the prompt
 * sprite with text 2355 and schedule the idle cue, then handle the clear and
 * teardown cues. The trailing call forwards the event to the board overlay.
 * Same dispatch skeleton execution as the other ovNNN_event_dispatch siblings
 * (ov041, ov079, ov089); only the case bodies differ. */
void ov045_event_dispatch(void *context, s32 eventId) {
    void script_set_team_state_flag_a(s32, s32);
    void script_enemy_teams(s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void mission_base_setup_ai_group(s32, s32);
    void scripting_macros_set_ai_area_target_for_slot(s32, s32);
    void scripting_macros_set_ai_area_target_for_slot_alt(s32, s32);
    void scripting_macros_set_squad_group_order_flags(s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags_alt(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags(s32, s32);
    void sprite_category_menu_setup(s32, s32);
    void script_sprite_add(void *, s32, s32);
    s32 manual_completion_objective_descriptor(s32, s32);
    void make_board_pos(void *, s32, s32);
    void show_message(s32, void *, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void script_show_team_won_message(void);
    void sprite_category_menu_reset(void);
    void remove_sprite(void *, s32);
    void user_map_apply_floor_events(void *, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    u8 promptPos[8];
    void *spriteManager;
    switch (eventId) {
    case OV045_EVT_INIT:
        scripting_macros_set_team_dir_effect_value(0, 1000);
        scripting_macros_set_team_dir_effect_value(1, 50000);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        script_set_team_state_flag_a(2, 1);
        break;
    case OV045_EVT_SPAWN:
        mission_base_setup_ai_group(1, 20);
        scripting_macros_set_ai_area_target_for_slot(1, 10);
        scripting_macros_set_ai_area_target_for_slot_alt(1, 9);
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 1);
        scripting_macros_set_squad_ai_setup_flags_alt(1, 1);
        scripting_macros_set_squad_ai_setup_flags(1, 0);
        sprite_category_menu_setup(134, 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(OV045_SPRITE_ID, OV045_MSG_PROMPT), 0);
        make_board_pos(promptPos, 0, 0);
        show_message(OV045_MSG_PROMPT, promptPos, 6000);
        schedule_script_event(g_script_event_queue, OV045_EVT_IDLE, 500, 0, 0, 0);
        break;
    case OV045_EVT_IDLE:
        break;
    case OV045_EVT_CLEAR_TEXT:
        script_show_team_won_message();
        break;
    case OV045_EVT_TEARDOWN:
        sprite_category_menu_reset();
        remove_sprite(g_script_sprite_manager, OV045_SPRITE_ID);
        break;
    }
    user_map_apply_floor_events(context, eventId);
}

#pragma thumb on
/* Registers overlay 045's entry-point trampoline as the active overlay entry point
 * via overlay_entry_point_set, so overlay_entry_dispatch routes events into
 * ov045_event_dispatch.
 * NOTE (same execution): every other overlay's registration veneer (e.g.
 * func_ov029_0216a6e0, func_ov090_0216a4ec, ov001_register_entry_point) runs the
 * same one-call sequence, each passing its own overlay's entry thunk. */
void func_ov045_0216a3f8(void) {
    overlay_entry_point_set(&ov045_overlay_entry);
}
