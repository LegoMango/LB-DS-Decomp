/* 3 functions from 0x0216A2E0 to 0x0216A450 (ov030), found by ds-decomp. */
/* Overlay 030 event dispatcher: coordinates two sprite targets in g_script_sprite_manager and
   reports progress to the owner's virtual call() callback. */
#include "common.h"

void ov030_event_dispatch(void *, s32);

#pragma thumb on
/* Overlay 030 entry trampoline: tail-forwards the caller's context pointer and event id
 * to ov030_event_dispatch.
 * NOTE (same execution): every ovNNN overlay entry trampoline is the same tail-forward
 * to its own overlay's event dispatcher; only the dispatch target differs. */
void func_ov030_0216a2e0(void) {
    void ov030_event_dispatch();
    ov030_event_dispatch();
}

#pragma cplusplus on
/* Overlay 030's two-target puzzle dispatcher: sets up the timers and the prompt/target
 * sprites, reports a cleared target to the owner through call(), and finishes on the
 * timed FINISH cue. NOTE (same execution): the switch/sprite/queue/cleanup skeleton
 * at 0x0216A2E8 is shared with ov077_event_dispatch, ov083_event_dispatch,
 * ov088_event_dispatch and the other overlay dispatchers — their case bodies differ,
 * so none is execution-identical. */
extern "C" void ov030_event_dispatch(void *owner, s32 eventId) {
    struct Ov030Callback {
        virtual void slot0(void);
        virtual void slot1(void);
        virtual void slot2(void);
        virtual void slot3(void);
        virtual void slot4(void);
        virtual void slot5(void);
        virtual void slot6(void);
        virtual void call(s32);
    };
    void user_map_apply_floor_events(void *, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 collect_marked_items_objective_descriptor(s32, s32, s32);
    void script_set_team_state_flag_a(s32, s32);
    void script_sprite_add(void *, s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    void script_show_team_won_message(void);
    void scripting_macros_timer_mark_finished_by_event_id(void *, s32);
    void kill_marked_timer_event_queue(s32);
    s32 get_sprite_state(void *, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    u8 messagePos[8];
    void *spriteManager;
    switch (eventId) {
    case OV030_EVT_INIT:
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        break;
    case OV030_EVT_SPAWN_SPRITES:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_items_objective_descriptor(OV030_PROMPT_SPRITE, OV030_MSG_PROMPT, 13), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(OV030_TARGET_A, 0, OV030_TARGET_A_ID, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(OV030_TARGET_B, 0, OV030_TARGET_B_ID, 20), 1);
        schedule_script_event(g_script_event_queue, OV030_EVT_FINISH, 180000, 0, 0, 0);
        make_board_pos(messagePos, 0, 0);
        show_message(OV030_MSG_PROMPT, messagePos, 6000);
        schedule_script_event(g_script_event_queue, OV030_EVT_IDLE, 500, 0, 0, 0);
        break;
    case OV030_EVT_IDLE:
        break;
    case OV030_EVT_TEARDOWN:
        script_show_team_won_message();
        break;
    case OV030_EVT_TARGET_A_CLEARED:
        scripting_macros_timer_mark_finished_by_event_id(g_script_event_queue, OV030_EVT_FINISH);
        kill_marked_timer_event_queue(11);
        if (!get_sprite_state(g_script_sprite_manager, OV030_TARGET_B)) {
            ((Ov030Callback *)owner)->call(6);
        }
        break;
    case OV030_EVT_TARGET_B_CLEARED:
        scripting_macros_timer_mark_finished_by_event_id(g_script_event_queue, OV030_EVT_FINISH);
        kill_marked_timer_event_queue(12);
        if (!get_sprite_state(g_script_sprite_manager, OV030_TARGET_A)) {
            ((Ov030Callback *)owner)->call(4);
        }
        break;
    case OV030_EVT_FINISH:
        ((Ov030Callback *)owner)->call(2);
        break;
    }
    user_map_apply_floor_events(owner, eventId);
}
#pragma cplusplus off
/* Install overlay 030's entry trampoline as the active overlay entry point via
 * overlay_entry_point_set, so overlay events are routed to ov030_event_dispatch.
 * NOTE (same execution): every ovNNN overlay installs its own trampoline with the
 * same one-call overlay_entry_point_set sequence — only the trampoline passed
 * differs (e.g. func_ov090_0216a4ec, func_ov089_0216a484, func_ov088_0216a494). */
void func_ov030_0216a440(void) {
    overlay_entry_point_set(&func_ov030_0216a2e0);
}
