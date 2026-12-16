/* 3 functions from 0x0216A2E0 to 0x0216A4A0 (ov036), found by ds-decomp. */
/* Overlay 036 scene setup and event dispatcher: creates a single sprite and steps through a chain of animation cues. */
#include "common.h"
extern void ov036_event_dispatch();

#pragma thumb on
/* Overlay 036 entry thunk: tail-calls the overlay's event dispatcher.
 * Same execution as every other overlay's entry thunk (e.g. func_ov089_0216a484),
 * which differ only in the dispatcher they forward to. */
#define ov036_overlay_entry func_ov036_0216a2e0
void func_ov036_0216a2e0(void) {
    void ov036_event_dispatch();
    ov036_event_dispatch();
}
/* Overlay 036's scripted-encounter event dispatcher (follows the shared pattern of
 * ov000_event_dispatch). Case 0 sets up the HUD/panel flags; case 1 builds the scene
 * (sprites 133/137, message 2126, schedules idle event 132); case 132 is an empty
 * no-op; cases 133-135 advance the cue chain by creating the next sprite, toggling
 * puzzle targets and showing messages 2129/2132/2135; case 136 tears the text down
 * and case 137 hides the sprite. Always ticks the shared script list with
 * user_map_apply_floor_events at the end.
 *
 * Shared execution: the "spriteMgr = g_script_sprite_manager;
 * script_sprite_add(spriteMgr, <descriptor>(...), slot)" blocks in cases 1/133/134/135
 * all compile to the same build-and-submit sequence (only the descriptor builder and
 * sprite id differ), as do the "make_board_pos(pos); show_message(id, pos, ms)" blocks.
 * The descriptor wrappers destroy_marked_units_objective_descriptor/trigger_area_objective_descriptor/create_units_objective_descriptor/collect_marked_units_objective_descriptor are
 * the same effect_alloc-plus-init execution with different sizes/ids, and
 * script_set_team_state_flag_a/script_set_team_state_flag_b differ only in which adjacent flag byte they set. The
 * empty case 132 shares the no-op execution of the sibling dispatchers' empty cases,
 * though the switch as a whole is not byte-identical to any of them.
 */
void ov036_event_dispatch(void *context, s32 eventId) {
    void user_map_apply_floor_events(void *, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    s32 create_units_objective_descriptor(s32, s32, s32, s32, s32, s32);
    s32 collect_marked_units_objective_descriptor(s32, s32, s32, s32);
    void script_set_team_state_flag_a(s32, s32);
    void script_set_team_state_flag_b(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_sprite_add(void *, s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void script_show_team_won_message(void);
    void script_queue_effect_for_unrelated_team(void);
    void spawn_puzzle_targets(s32);
    void clear_puzzle_targets(s32);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    u8 scratchBuffer[32];
    void *spriteMgr;
    switch (eventId) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        script_enemy_teams(0, 2);
        script_enemy_teams(2, 0);
        script_set_team_state_flag_b(2, 0);
        scripting_macros_set_team_dir_effect_value(0, 1750);
        break;
    case 1:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(133, 2126, 2), 0);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(137, 0, 9, 20), 1);
        make_board_pos(scratchBuffer + 24, 0, 0);
        show_message(2126, scratchBuffer + 24, 6000);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 132:
        break;
    case 133:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(134, 2129, 4), 0);
        spawn_puzzle_targets(9);
        make_board_pos(scratchBuffer + 16, 0, 0);
        show_message(2129, scratchBuffer + 16, 4000);
        break;
    case 134:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, create_units_objective_descriptor(135, 2132, 0, 17, 1, 0), 0);
        spawn_puzzle_targets(10);
        make_board_pos(scratchBuffer + 8, 0, 0);
        show_message(2132, scratchBuffer + 8, 4000);
        break;
    case 135:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, collect_marked_units_objective_descriptor(136, 2135, 9, 0), 0);
        clear_puzzle_targets(10);
        make_board_pos(scratchBuffer, 0, 0);
        show_message(2135, scratchBuffer, 4000);
        break;
    case 136:
        script_show_team_won_message();
        break;
    case 137:
        script_queue_effect_for_unrelated_team();
        break;
    }
    user_map_apply_floor_events(context, eventId);
}
#pragma thumb off

#pragma thumb on
/* Install overlay 036's entry trampoline as the active overlay entry point via
 * overlay_entry_point_set, so overlay events are routed to ov036_event_dispatch.
 * NOTE (same execution): every ovNNN overlay installs its own trampoline with the
 * same one-call overlay_entry_point_set sequence — only the trampoline passed
 * differs (e.g. func_ov090_0216a4ec, func_ov089_0216a484, func_ov088_0216a494). */
void func_ov036_0216a490(void) {
    overlay_entry_point_set(&func_ov036_0216a2e0);
}
