/* 3 functions from 0x0216A2E0 to 0x0216A57C (ov023), found by ds-decomp. */
/* Overlay 023 scene setup and event dispatcher: one main sprite plus eight sub-sprites, each with its own animation cue. */
#include "common.h"

/* Source aliases: the game's symbols keep their original names for byte-exact
 * linking; these names make the overlay setup readable in the source. */
#define ov023_overlay_entry func_ov023_0216a2e0

void func_ov023_0216a2e8();

#pragma thumb on
/* Overlay 023's entry trampoline: jumps to the overlay 023 event dispatcher.
 * Same execution in every overlay: this two-instruction veneer tail-jumps to its
 * own dispatcher; only the dispatcher address differs. */
void func_ov023_0216a2e0(void) {
    void func_ov023_0216a2e8();
    func_ov023_0216a2e8();
}

/* Overlay 023 event dispatcher: handles one event from the script/sprite system.
 * Case 0 initializes the HUD panels; case 1 creates sprite 133 plus eight
 * sub-sprites 134-141 and queues the idle event 132; case 133 tears the scene
 * down, and cases 134-141 play one sub-sprite's animation cue.
 * NOTE (same execution): cases 134-141 all run the identical two-call sequence
 * make_board_pos(messageArgs+off, 0, 0) then show_message(id, messageArgs+off, 4000),
 * differing only in the message id and the buffer offset; they are one routine
 * parameterized by those two values, and mirror the equivalent sub-sprite cue
 * cases in the sibling dispatchers ov033_event_dispatch / ov037_event_dispatch.
 * Case 0's setup is likewise shared verbatim with those sibling dispatchers.
 */
void func_ov023_0216a2e8(void *context, s32 eventId) {
    void user_map_apply_floor_events(void *, s32);
    s32 collect_marked_items_objective_descriptor(s32, s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    void script_set_team_state_flag_a(s32, s32);
    void script_set_team_state_flag_b(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_sprite_add(void *, s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void script_show_team_won_message(void);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    u8 messageArgs[72];
    void *spriteMgr;
    switch (eventId) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        script_enemy_teams(0, 2);
        script_enemy_teams(2, 0);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        script_set_team_state_flag_b(2, 0);
        break;
    case 1:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, collect_marked_items_objective_descriptor(133, 2413, 9), 0);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(134, 0, 2), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(135, 0, 4), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(136, 0, 6), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(137, 0, 8), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(138, 0, 10), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(139, 0, 12), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(140, 0, 14), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(141, 0, 16), 1);
        make_board_pos(messageArgs + 64, 0, 0);
        show_message(2413, messageArgs + 64, 6000);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 132:
        break;
    case 133:
        script_show_team_won_message();
        break;
    case 134:
        make_board_pos(messageArgs + 56, 0, 0);
        show_message(2494, messageArgs + 56, 4000);
        break;
    case 135:
        make_board_pos(messageArgs + 48, 0, 0);
        show_message(2497, messageArgs + 48, 4000);
        break;
    case 136:
        make_board_pos(messageArgs + 40, 0, 0);
        show_message(2500, messageArgs + 40, 4000);
        break;
    case 137:
        make_board_pos(messageArgs + 32, 0, 0);
        show_message(2503, messageArgs + 32, 4000);
        break;
    case 138:
        make_board_pos(messageArgs + 24, 0, 0);
        show_message(2506, messageArgs + 24, 4000);
        break;
    case 139:
        make_board_pos(messageArgs + 16, 0, 0);
        show_message(2509, messageArgs + 16, 4000);
        break;
    case 140:
        make_board_pos(messageArgs + 8, 0, 0);
        show_message(2512, messageArgs + 8, 4000);
        break;
    case 141:
        make_board_pos(messageArgs, 0, 0);
        show_message(2515, messageArgs, 4000);
        break;
    default:
        break;
    }
    user_map_apply_floor_events(context, eventId);
}

#pragma thumb on
/* Installs overlay 023's event-dispatch thunk as the active overlay entry point
 * through overlay_entry_point_set. NOTE (same execution): every ovNNN register
 * veneer (e.g. ov000_overlay_register, ov006_overlay_register,
 * ov010_register_entry_point) runs the same one-call sequence, each passing its
 * own overlay's dispatch thunk.
 */
void func_ov023_0216a56c(void) {
    overlay_entry_point_set(&ov023_overlay_entry);
}
