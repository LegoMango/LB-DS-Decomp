/* 3 functions from 0x0216A2E0 to 0x0216A718 (ov034), found by ds-decomp. */
/* Overlay 034 event dispatcher for a three-target encounter: spawns sprites in
   g_script_sprite_manager, plays cues in g_script_event_queue, and reports to the owner. */
#include "common.h"

/* Overlay 034 entry point and the event dispatcher it trampolines to. */
#define ov034_overlay_entry func_ov034_0216a2e0
#define ov034_event_dispatch func_ov034_0216a2e8
#pragma thumb on
/* Overlay 034 entry point: tail-forwards the caller's context pointer and event id to
 * ov034_event_dispatch, the overlay's event dispatcher, and returns its result.
 * NOTE (same execution): every ovNNN overlay entry trampoline is the same tail-forward
 * to its own overlay's event dispatcher; only the dispatch target differs. */
int func_ov034_0216a2e0(void) {
    int ov034_event_dispatch();
    return ov034_event_dispatch();
}

#pragma thumb on
/* Likely name: overlay_event_dispatch
 * Overlay 034 event dispatcher for the three-target encounter.  Every overlay
 * dispatcher (ov000_event_dispatch .. func_ov034_0216a2e8) shares the same
 * skeleton: switch on eventId to drive sprites/messages through
 * g_script_sprite_manager and cues through g_script_event_queue, then hand the
 * event to the shared default handler user_map_apply_floor_events.
 *
 *  0            initial setup: set a team flag and arm timers 1000 / 10000.
 *  1            build the scene: player sprite 135, target 134 (text 2322),
 *               the three targets 137/138/139, enable buttons 10/11/12, place
 *               text 2328 and schedule events 140 and 132.
 *  140          place text 2322 at the advance position.
 *  137/138/139  a target was hit: disable its button, spawn the hit sprite
 *               141/142/143 and schedule event 136 (recount).
 *  141/142/143  a hit sprite finished: remove it, restore the normal target
 *               sprite, re-enable its button and schedule event 136.
 *  136          recount targets still present: 0/1/2 left shows text
 *               2328/2331/2334, 3 left ends the encounter.
 *  132          no-op.
 *
 * Same execution: cases 137/138/139 share one body (only button/sprite ids
 * differ), as do 141/142/143 and the targetsFound==0/1/2 blocks (only the text
 * id differs).  The sprite constructors destroy_marked_units_objective_descriptor/trigger_area_objective_descriptor/
 * manual_completion_objective_descriptor and button-field setters scripting_macros_set_ai_request_count/scripting_macros_set_ai_request_count_direct are also
 * the same body parameterised by ids. */
int func_ov034_0216a2e8(context, eventId)
M2C_UNK context;
s32 eventId;
{
    M2C_UNK user_map_apply_floor_events(M2C_UNK, s32);
    s32 destroy_marked_units_objective_descriptor(M2C_UNK, s32, M2C_UNK, M2C_UNK), trigger_area_objective_descriptor(M2C_UNK, M2C_UNK, M2C_UNK), manual_completion_objective_descriptor(M2C_UNK, s32);
    void scripting_macros_set_squad_group_order_flags(int, int), scripting_macros_set_squad_ai_state_flag61(int, int), scripting_macros_set_ai_unit_request(int, int, int, int), scripting_macros_set_ai_request_count(int, int),
        scripting_macros_set_ai_request_count_direct(int, int);
    void spawn_puzzle_targets(int), clear_puzzle_targets(int), script_show_team_won_message(void);
    void script_set_team_state_flag_a(int, int), script_sprite_add(int, int, int), scripting_macros_set_team_dir_effect_value(int, int), schedule_script_event(int, int, int, int, int, int);
    int get_sprite_state(int, int);
    void remove_sprite(int, int), remove_sprites_by_id(int, int), make_board_pos(int *, int, int), show_message(int, int *, int);
    extern s32 g_script_sprite_manager, g_script_event_queue;
    int msgPos1[2], msgPos2[2], msgPos3[2], msgPos4[2], msgPos5[2], targetsFound, spriteManager;
    switch (eventId) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        scripting_macros_set_team_dir_effect_value(1, 10000);
        break;
    case 1:
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_ai_unit_request(1, 2, 3, 0);
        scripting_macros_set_ai_unit_request(1, 3, 3, 0);
        scripting_macros_set_ai_unit_request(1, 4, 2, 0);
        scripting_macros_set_ai_request_count(1, 0);
        scripting_macros_set_ai_request_count_direct(1, 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(135, 2328), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(134, 2322, 9, 20), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(137, 0, 2), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(138, 0, 4), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(139, 0, 6), 1);
        spawn_puzzle_targets(10);
        spawn_puzzle_targets(11);
        spawn_puzzle_targets(12);
        make_board_pos(msgPos1, 0, 0);
        show_message(2328, msgPos1, 6000);
        schedule_script_event(g_script_event_queue, 140, 6500, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 132:
        break;
    case 140:
        make_board_pos(msgPos2, 0, 0);
        show_message(2322, msgPos2, 4000);
        break;
    case 137:
        clear_puzzle_targets(10);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(141, 0, 10, 15), 1);
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 138:
        clear_puzzle_targets(11);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(142, 0, 11, 15), 1);
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 139:
        clear_puzzle_targets(12);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(143, 0, 12, 15), 1);
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 136:
        targetsFound = 0;
        if (get_sprite_state(g_script_sprite_manager, 137))
            targetsFound++;
        if (get_sprite_state(g_script_sprite_manager, 138))
            targetsFound++;
        if (get_sprite_state(g_script_sprite_manager, 139))
            targetsFound++;
        if (targetsFound == 0) {
            remove_sprites_by_id(g_script_sprite_manager, 135);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(135, 2328), 0);
            make_board_pos(msgPos3, 0, 0);
            show_message(2328, msgPos3, 4000);
        }
        if (targetsFound == 1) {
            remove_sprites_by_id(g_script_sprite_manager, 135);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(135, 2331), 0);
            make_board_pos(msgPos4, 0, 0);
            show_message(2331, msgPos4, 4000);
        }
        if (targetsFound == 2) {
            remove_sprites_by_id(g_script_sprite_manager, 135);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(135, 2334), 0);
            make_board_pos(msgPos5, 0, 0);
            show_message(2334, msgPos5, 4000);
        } else if (targetsFound == 3) {
            remove_sprites_by_id(g_script_sprite_manager, 135);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(135, 2334), 0);
            remove_sprite(g_script_sprite_manager, 135);
            script_show_team_won_message();
        }
        break;
    case 141:
        remove_sprites_by_id(g_script_sprite_manager, 137);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(137, 0, 2), 1);
        spawn_puzzle_targets(10);
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 142:
        remove_sprites_by_id(g_script_sprite_manager, 138);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(138, 0, 4), 1);
        spawn_puzzle_targets(11);
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 143:
        remove_sprites_by_id(g_script_sprite_manager, 139);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(139, 0, 6), 1);
        spawn_puzzle_targets(12);
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    }
    return user_map_apply_floor_events(context, eventId);
}
/* Register overlay 034's event-dispatch trampoline as the active overlay handler:
 * store &ov034_overlay_entry in the global installed by overlay_entry_point_set so
 * overlay_entry_dispatch routes this overlay's events to it.
 * NOTE (same execution): every ovNNN register veneer runs the same one-call sequence,
 * each passing its own overlay's entry trampoline to overlay_entry_point_set
 * (e.g. ov001_register_entry_point, ov009_register_entry_point, ov012_register_entry_point).
 */
void func_ov034_0216a708(void) {
    overlay_entry_point_set(&ov034_overlay_entry);
}
