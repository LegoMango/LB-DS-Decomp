/* 3 functions from 0x0216A2E0 to 0x0216A4C8 (ov022), found by ds-decomp. */
/* Overlay 022 scene setup and event dispatcher: a two-object selection puzzle with staged animation cues. */
#include "common.h"

extern void ov022_event_dispatch(void *, s32);

#pragma thumb on
/* Overlay 022 entry point: trampoline that forwards its arguments to
 * ov022_event_dispatch.
 * NOTE (same execution): like every overlay's entry trampoline, this just
 * forwards owner and eventId to that overlay's dispatcher; only the target
 * differs between overlays. */
void func_ov022_0216a2e0(void *owner, s32 eventId) {
    ov022_event_dispatch(owner, eventId);
}

#pragma thumb on
#pragma cplusplus on
/* Overlay 022 scene dispatcher. Sets up the HUD/panels (INIT), spawns the four
 * script sprites (SPAWN_SPRITES), shows board-positioned messages on the timed
 * cues (MESSAGE_2416 / MESSAGE_2419), finishes the scene when the other object
 * is tapped (OBJECT_A/B_SELECTED), and advances the owner via its virtual call.
 * NOTE (same execution): ov024, ov083, ov058 and the other overlays at 0x0216A2E8
 * use this same event-dispatch shape; OBJECT_A_SELECTED and OBJECT_B_SELECTED
 * run the same teardown check with the two sprite ids swapped. */
extern "C" void ov022_event_dispatch(void *owner, s32 eventId) {
    struct Ov022Callback {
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
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    void spawn_puzzle_targets(s32);
    void script_show_team_won_message(void);
    void script_set_team_state_flag_a(s32, s32);
    void script_set_team_state_flag_b(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_sprite_add(s32, s32, s32);
    s32 get_sprite_state(void *, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void kill_marked_timer_event_queue(s32);
    void scripting_macros_timer_mark_finished_by_event_id(void *, s32);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    u8 positionBuf[24];
    void *spriteManager;

    switch (eventId) {
    case OV022_EVT_IDLE:
        break;
    case OV022_EVT_INIT:
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        script_enemy_teams(0, 2);
        script_enemy_teams(2, 0);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        script_set_team_state_flag_b(2, 0);
        break;
    case OV022_EVT_SPAWN_SPRITES:
        spriteManager = g_script_sprite_manager;
        script_sprite_add((s32)spriteManager, collect_marked_items_objective_descriptor(133, 2413, 12), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add((s32)spriteManager, destroy_marked_units_objective_descriptor(134, 2416, 11, 20), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add((s32)spriteManager, destroy_marked_units_objective_descriptor(135, 0, 9, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add((s32)spriteManager, trigger_area_objective_descriptor(136, 0, 4), 1);
        schedule_script_event(g_script_event_queue, OV022_EVT_ADVANCE_OWNER, 150000, 0, 0, 0);
        spawn_puzzle_targets(12);
        make_board_pos(positionBuf + 16, 0, 0);
        show_message(2413, positionBuf + 16, 6000);
        schedule_script_event(g_script_event_queue, OV022_EVT_MESSAGE_2416, 6500, 0, 0, 0);
        schedule_script_event(g_script_event_queue, OV022_EVT_IDLE, 500, 0, 0, 0);
        break;
    case OV022_EVT_MESSAGE_2416:
        make_board_pos(positionBuf + 8, 0, 0);
        show_message(2416, positionBuf + 8, 4000);
        break;
    case OV022_EVT_OBJECT_A_SELECTED:
        if (get_sprite_state(g_script_sprite_manager, 134)) {
            script_show_team_won_message();
        }
        break;
    case OV022_EVT_OBJECT_B_SELECTED:
        if (get_sprite_state(g_script_sprite_manager, 133)) {
            script_show_team_won_message();
        }
        break;
    case OV022_EVT_DESELECT:
        scripting_macros_timer_mark_finished_by_event_id(g_script_event_queue, OV022_EVT_ADVANCE_OWNER);
        kill_marked_timer_event_queue(10);
        break;
    case OV022_EVT_ADVANCE_OWNER:
        ((Ov022Callback *)owner)->call(2);
        break;
    case OV022_EVT_MESSAGE_2419:
        make_board_pos(positionBuf, 0, 0);
        show_message(2419, positionBuf, 4000);
        break;
    }
    user_map_apply_floor_events(owner, eventId);
}
#pragma cplusplus off
/* Installs this overlay's event-dispatch thunk as the active overlay entry point
 * through overlay_entry_point_set. NOTE (same execution): every ovNNN register
 * veneer (e.g. ov006_overlay_register, ov012_register_entry_point,
 * ov020_register_entry_point) runs the same one-call sequence, each passing its
 * own overlay's dispatch thunk.
 */
void func_ov022_0216a4b8(void) {
    overlay_entry_point_set(&func_ov022_0216a2e0);
}
