/* 3 functions from 0x0216A2E0 to 0x0216A628 (ov055), found by ds-decomp. */
/* Overlay 055 scene setup and event dispatcher: a long multi-stage encounter with sound triggers and sub-object selection. */
#include "common.h"
#pragma cplusplus on
class Ov055Virtual {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void method(int);
};
#pragma cplusplus off

/* Overlay 055 entry point: the trampoline that forwards to ov055_dispatch_event. */
#define ov055_entry_point func_ov055_0216a2e0

#pragma thumb on
/* Overlay 055's entry trampoline: tail-branches straight to ov055_dispatch_event.
 * Same execution as every other overlay entry trampoline (ov052_entry_point,
 * ov000_overlay_entry, ...): just a tail-forward to the overlay's dispatcher. */
void ov055_entry_point(void) {
    void ov055_dispatch_event(void **, s32);
    ((void (*)())ov055_dispatch_event)();
}

#pragma cplusplus on
/* Likely name: Overlay_DispatchEvent
 * Event dispatcher for overlay 055. Case 0 initializes the HUD and panels
 * 0-2; case 1 creates sprite 133, starts sound effect 145 and plays
 * animation 1387; cases 145/146 advance the callback; case 133 creates
 * sprites 138/141 and schedules sounds 134/139/146 and animation 1378;
 * cases 134-136/138 advance the callback; case 11 creates sprites 142/147-
 * 149, advances the callback and plays animation 1390; cases 149/148/147
 * play sound 143; case 143 deselects 142 when its sub-sprites are gone;
 * case 141 clears sound 139 and hides sprite 138; case 142 tears down.
 */
extern "C" void ov055_dispatch_event(void **self, s32 eventId) {
    /* Overlay 055 script-event dispatcher. Case 0 initializes panels 0-2;
     * case 1 creates sprite 133, schedules sound 145 (delay 600000) and plays
     * animation 1387; cases 145/146 advance the overlay object's action (16/18).
     * Case 133 creates sprites 141/138, schedules sounds 134/139/146 and plays
     * animation 1378; cases 134-136/138 advance the action (2/4, 6, 8, 10) and
     * chain the next timed event. Case 11 creates sprites 142/147-149, spawns
     * the puzzle targets, advances the action (14/12) and plays animation 1390;
     * cases 149/148/147 request a re-check (143); case 143 removes sprite 142
     * once sprites 149/148/147 are gone; case 141 clears sound 139, hides
     * sprite 138 and resets the panels; case 142 tears down. Case 132 is a
     * no-op. The base handler user_map_apply_floor_events runs last for every event.
     * No other function has this exact execution: ov056/ov078/ov085/ov086
     * dispatchers share only the pattern, not the body. */
    void user_map_apply_floor_events(void **, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 protect_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 timer_objective_descriptor(s32, s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    s32 manual_completion_objective_descriptor(s32, s32);
    void scripting_macros_set_ai_area_target_for_slot(s32, s32);
    void spawn_puzzle_targets(s32);
    void script_queue_effect_for_unrelated_team(void);
    void script_set_team_state_flag_a(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_show_team_won_message(void);
    void script_sprite_add(s32, s32, s32);
    s32 get_sprite_state(void *, s32);
    void remove_sprite(void *, s32);
    void remove_sprites_by_id(void *, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(s32, s32, s32, s32, s32, s32);
    void kill_marked_timer_event_queue(s32);
    void scripting_macros_timer_mark_finished_by_event_id(void *, s32);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    extern s32 data_021543ac;
    u8 animBuf0[8], animBuf1[8], animBuf2[8];
    s32 spriteMgr;
    switch (eventId) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        script_set_team_state_flag_a(2, 1);
        script_enemy_teams(0, 2);
        scripting_macros_set_team_dir_effect_value(0, 2000);
        break;
    case 1:
        spriteMgr = (s32)g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(133, 1387, 20), 0);
        schedule_script_event((s32)g_script_event_queue, 145, 600000, 0, 0, 0);
        make_board_pos(animBuf0, 0, 0);
        show_message(1387, animBuf0, 4000);
        break;
    case 145:
        ((Ov055Virtual *)self)->method(16);
        break;
    case 146:
        ((Ov055Virtual *)self)->method(18);
        break;
    case 133:
        schedule_script_event((s32)g_script_event_queue, 134, 5000, 0, 0, 0);
        spriteMgr = (s32)g_script_sprite_manager;
        script_sprite_add(spriteMgr, protect_marked_units_objective_descriptor(141, 1321, 9, 1), 1);
        spriteMgr = (s32)g_script_sprite_manager;
        script_sprite_add(spriteMgr, timer_objective_descriptor(138, 1378, 139), 0);
        schedule_script_event((s32)g_script_event_queue, 139, 600000, 0, 0, 1);
        make_board_pos(animBuf1, 0, 0);
        show_message(1378, animBuf1, 4000);
        schedule_script_event((s32)g_script_event_queue, 146, 200000, 0, 0, 0);
        break;
    case 134:
        ((Ov055Virtual *)self)->method(2);
        ((Ov055Virtual *)self)->method(4);
        schedule_script_event((s32)g_script_event_queue, 135, 90000, 0, 0, 0);
        break;
    case 135:
        ((Ov055Virtual *)self)->method(6);
        schedule_script_event((s32)g_script_event_queue, 136, 135000, 0, 0, 0);
        break;
    case 136:
        ((Ov055Virtual *)self)->method(8);
        break;
    case 138:
        ((Ov055Virtual *)self)->method(10);
        break;
    case 11:
        spriteMgr = (s32)g_script_sprite_manager;
        script_sprite_add(spriteMgr, manual_completion_objective_descriptor(142, 1390), 0);
        spriteMgr = (s32)g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(149, 1390, 10, 20), 1);
        spriteMgr = (s32)g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(148, 1390, 13, 20), 1);
        spriteMgr = (s32)g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(147, 1390, 14, 20), 1);
        spawn_puzzle_targets(10);
        spawn_puzzle_targets(14);
        spawn_puzzle_targets(13);
        ((Ov055Virtual *)self)->method(14);
        ((Ov055Virtual *)self)->method(12);
        scripting_macros_set_ai_area_target_for_slot(1, 15);
        make_board_pos(animBuf2, 0, 0);
        show_message(1390, animBuf2, 4000);
        break;
    case 149:
        schedule_script_event((s32)g_script_event_queue, 143, 100, 0, 0, 0);
        break;
    case 148:
        kill_marked_timer_event_queue(12);
        schedule_script_event((s32)g_script_event_queue, 143, 100, 0, 0, 0);
        break;
    case 147:
        kill_marked_timer_event_queue(11);
        schedule_script_event((s32)g_script_event_queue, 143, 100, 0, 0, 0);
        break;
    case 143:
        if (get_sprite_state(g_script_sprite_manager, 149) && get_sprite_state(g_script_sprite_manager, 148) && get_sprite_state(g_script_sprite_manager, 147))
            remove_sprite(g_script_sprite_manager, 142);
        break;
    case 141:
        scripting_macros_timer_mark_finished_by_event_id(g_script_event_queue, 139);
        remove_sprites_by_id(g_script_sprite_manager, 138);
        script_queue_effect_for_unrelated_team();
        break;
    case 142:
        script_show_team_won_message();
        break;
    case 132:
        break;
    }
    user_map_apply_floor_events(self, eventId);
}
#pragma cplusplus off
/* Likely name: ov055_register_entry_point
 * Registers overlay 055's event-dispatch trampoline as the active overlay entry
 * point so overlay events reach ov055_dispatch_event.
 * NOTE (same execution): every ovNNN registration veneer (ov090_0216a4ec,
 * ov089_0216a484, ov088_0216a494, ...) runs the same one-call sequence, each
 * passing its own overlay's entry thunk to overlay_entry_point_set. */
void func_ov055_0216a618(void) {
    overlay_entry_point_set(&ov055_entry_point);
}
