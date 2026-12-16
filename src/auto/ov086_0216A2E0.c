/* 3 functions from 0x0216A2E0 to 0x0216A4FC (ov086), found by ds-decomp. */
/* Overlay 086 event dispatcher: a two-stage scene using sprites in g_script_sprite_manager and
   sounds in g_script_event_queue, with owner callbacks via method(). */
#include "common.h"
#pragma cplusplus on
class Ov086Virtual { public: virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void method(int); };
#pragma cplusplus off

void ov086_event_dispatch(void *, s32);
extern void overlay_entry_point_set(void (*)(void));
extern void func_ov086_0216a2e0(void);
/* Readability aliases: rename_symbol is blocked project-wide by a stale DB entry. */
#define ov086_overlay_entry func_ov086_0216a2e0

#pragma thumb on
/* Overlay 086's entry point: tail-calls ov086_event_dispatch.
 * NOTE (same execution): every overlay entry thunk is this same single tail jump,
 * differing only in which dispatcher it forwards to. */
void func_ov086_0216a2e0(void) {
    void ov086_event_dispatch();
    ov086_event_dispatch();
}

#pragma cplusplus on
/* Overlay 086's scripted-scene event dispatcher. Switches on eventId to initialise the
 * HUD/timers, spawn the two sprite-and-message pairs, schedule follow-up cues and drive
 * the owner's virtual method(); user_map_apply_floor_events always runs afterwards. NOTE (same
 * execution): sibling overlay dispatchers (ov009/017/048/049/052/056/059/067/090)
 * share this event-dispatch pattern; no other function here duplicates this one. */
void ov086_event_dispatch(void *context, s32 eventId) {
    void script_set_team_state_flag_a(s32, s32);
    void script_enemy_teams(s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    void script_sprite_add(void *, s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void make_board_pos(void *, s32, s32);
    void show_message(s32, void *, s32);
    void scripting_macros_timer_mark_finished_by_event_id(void *, s32);
    void kill_marked_timer_event_queue(s32);
    void mission_base_setup_ai_group(s32, s32);
    void scripting_macros_set_squad_group_order_flags(s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags_alt(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags(s32, s32);
    void scripting_macros_set_ai_request_count_direct(s32, s32);
    void scripting_macros_set_ai_area_target_for_slot(s32, s32);
    s32 get_sprite_state(void *, s32);
    void script_show_team_won_message(void);
    void user_map_apply_floor_events(void *, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    s32 messagePosA[2];
    s32 messagePosB[2];
    s32 messagePosC[2];
    void *spriteManager;
    switch (eventId) {
    case OV086_EVT_NOOP:
        break;
    case OV086_EVT_INIT:
        script_set_team_state_flag_a(1, 1);
        script_set_team_state_flag_a(2, 1);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        break;
    case OV086_EVT_SPAWN_STAGE_1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(134, 1812, 9, 20), 0);
        schedule_script_event(g_script_event_queue, OV086_EVT_OWNER_STEP_2, 180000, 0, 0, 0);
        make_board_pos(messagePosA, 0, 0);
        show_message(1812, messagePosA, 6000);
        schedule_script_event(g_script_event_queue, OV086_EVT_NOOP, 500, 0, 0, 0);
        break;
    case OV086_EVT_OWNER_STEP_2:
        ((Ov086Virtual *)context)->method(2);
        break;
    case OV086_EVT_OWNER_STEP_4:
        scripting_macros_timer_mark_finished_by_event_id(g_script_event_queue, OV086_EVT_OWNER_STEP_2);
        kill_marked_timer_event_queue(10);
        ((Ov086Virtual *)context)->method(4);
        break;
    case OV086_EVT_SPAWN_STAGE_2:
        scripting_macros_set_team_dir_effect_value(1, 3000);
        script_set_team_state_flag_a(1, 0);
        mission_base_setup_ai_group(1, 20);
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_squad_ai_setup_flags_alt(1, 1);
        scripting_macros_set_squad_ai_setup_flags(1, 0);
        scripting_macros_set_ai_request_count_direct(1, 3);
        scripting_macros_set_ai_area_target_for_slot(1, 13);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(135, 1815, 11, 20), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(136, 1818, 12, 20), 0);
        make_board_pos(messagePosB, 0, 0);
        show_message(1815, messagePosB, 4000);
        schedule_script_event(g_script_event_queue, OV086_EVT_MESSAGE_1818, 4500, 0, 0, 0);
        break;
    case OV086_EVT_MESSAGE_1818:
        make_board_pos(messagePosC, 0, 0);
        show_message(1818, messagePosC, 4000);
        break;
    case OV086_EVT_CHECK_SPRITE_136:
        if (get_sprite_state(g_script_sprite_manager, 136)) {
            script_show_team_won_message();
        }
        break;
    case OV086_EVT_CHECK_SPRITE_135:
        if (get_sprite_state(g_script_sprite_manager, 135)) {
            script_show_team_won_message();
        }
        break;
    }
    user_map_apply_floor_events(context, eventId);
}
#pragma cplusplus off
/* Likely name: ov086_overlay_register.
 * Registers overlay 086's entry-point thunk as the active overlay entry point.
 * NOTE (same execution): every ovNNN register veneer runs the same one-call
 * overlay_entry_point_set sequence, differing only in the thunk it passes. */
void func_ov086_0216a4ec(void) {
    overlay_entry_point_set(&ov086_overlay_entry);
}

