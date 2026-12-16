/* 3 functions from 0x0216A2E0 to 0x0216A950 (ov062), found by ds-decomp. */
/* Overlay 062 event dispatcher for context large multi-target scene: manages sprite
   groups in g_script_sprite_manager and sound cues in g_script_event_queue while counting resolved
   targets to choose the next prompt. */
#include "common.h"

#pragma thumb on
/* Overlay 062 entry-point thunk: forwards to the overlay's event dispatcher,
 * ov062_event_dispatch. NOTE (same execution): every other ovNNN entry thunk is
 * the same one-call wrapper; only the dispatcher it forwards to differs. */
int func_ov062_0216a2e0(void) {
    return ov062_event_dispatch();
}

#pragma thumb on
extern int g_script_sprite_manager, g_script_event_queue;
int manual_completion_objective_descriptor(int, int);
int trigger_area_objective_descriptor(int, int, int);
int collect_marked_units_objective_descriptor(int, int, int, int);
int destroy_marked_units_objective_descriptor(int, int, int, int);
void script_sprite_add(int, int, int);
void schedule_script_event(int, int, int, int, int, int);
void make_board_pos(void *, int, int);
void show_message(int, void *, int);
int user_map_apply_floor_events(int, int);
#pragma thumb on
int get_sprite_state(int, int);
#pragma thumb on
/* Dispatches one overlay-062 script event for the current scene. Event 0 sets up the
 * HUD; event 1 spawns the objective sprites and puzzle targets; 132/133 show the
 * scene and cue messages; 136-142 and 147-154 resolve target groups; 144/145 count
 * resolved targets and switch the completion prompt; 134/146 end the objective.
 * Every path finishes through the base map floor-event handler.
 * NOTE (same execution): cases 136/138/140/142 all only schedule event 144, and
 * cases 151/152/153/154 all only schedule event 145. The sibling overlay
 * dispatchers (ov021_event_dispatch, ov042_event_dispatch, func_ov040_0216a2e8)
 * run the same setup count prompt pattern with different sprite and message ids.
 */
int ov062_event_dispatch(int context, int eventId) {
    int spriteManager, matchCount, otherCount, sceneMsgPos[2], cueMsgPos[2], progressMsgPos1[2], progressMsgPos2[2], progressMsgPos3[2], finalMsgPos[2];
    switch (eventId) {
    case 0:
        clear_game_flag_thunk(1);
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(0, 2000);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        script_enemy_teams(0, 2);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(156, 2026), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(135, 2014), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(134, 2014), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(146, 0), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(147, 1933, 2), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(148, 1933, 4), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(149, 1933, 6), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(150, 1933, 8), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_units_objective_descriptor(136, 1933, 10, 0), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_units_objective_descriptor(138, 1933, 11, 0), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_units_objective_descriptor(140, 1933, 12, 0), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_units_objective_descriptor(142, 1933, 13, 0), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(151, 0, 10, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(152, 0, 11, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(153, 0, 12, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(154, 0, 13, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(146, 0, 9, 20), 1);
        spawn_puzzle_targets(10);
        spawn_puzzle_targets(11);
        spawn_puzzle_targets(12);
        spawn_puzzle_targets(13);
        schedule_script_event(g_script_event_queue, 132, 2000, 0, 0, 0);
        break;
    case 132:
        make_board_pos(sceneMsgPos, 0, 0);
        show_message(2014, sceneMsgPos, 4000);
        schedule_script_event(g_script_event_queue, 133, 4250, 0, 0, 0);
        break;
    case 133:
        make_board_pos(cueMsgPos, 0, 0);
        show_message(2026, cueMsgPos, 4000);
        break;
    case 136:
        schedule_script_event(g_script_event_queue, 144, 100, 0, 0, 0);
        break;
    case 138:
        schedule_script_event(g_script_event_queue, 144, 100, 0, 0, 0);
        break;
    case 140:
        schedule_script_event(g_script_event_queue, 144, 100, 0, 0, 0);
        break;
    case 142:
        schedule_script_event(g_script_event_queue, 144, 100, 0, 0, 0);
        break;
    case 147:
        clear_puzzle_targets(10);
        schedule_script_event(g_script_event_queue, 145, 100, 0, 0, 0);
        break;
    case 148:
        clear_puzzle_targets(11);
        schedule_script_event(g_script_event_queue, 145, 100, 0, 0, 0);
        break;
    case 149:
        clear_puzzle_targets(12);
        schedule_script_event(g_script_event_queue, 145, 100, 0, 0, 0);
        break;
    case 150:
        clear_puzzle_targets(13);
        schedule_script_event(g_script_event_queue, 145, 100, 0, 0, 0);
        break;
    case 145:
        matchCount = 0;
        if (get_sprite_state(g_script_sprite_manager, 151))
            matchCount++;
        if (get_sprite_state(g_script_sprite_manager, 152))
            matchCount++;
        if (get_sprite_state(g_script_sprite_manager, 153))
            matchCount++;
        if (get_sprite_state(g_script_sprite_manager, 154))
            matchCount++;
        if (matchCount >= 3)
            remove_sprite(g_script_sprite_manager, 146);
        otherCount = 0;
        if (get_sprite_state(g_script_sprite_manager, 147))
            otherCount++;
        if (get_sprite_state(g_script_sprite_manager, 148))
            otherCount++;
        if (get_sprite_state(g_script_sprite_manager, 149))
            otherCount++;
        if (get_sprite_state(g_script_sprite_manager, 150))
            otherCount++;
        if ((matchCount == 0 && otherCount == 4) || (matchCount == 1 && otherCount >= 3) || (matchCount == 2 && otherCount >= 2))
            remove_sprite(g_script_sprite_manager, 134);
        break;
    case 144:
        matchCount = 0;
        if (get_sprite_state(g_script_sprite_manager, 151))
            matchCount++;
        if (get_sprite_state(g_script_sprite_manager, 152))
            matchCount++;
        if (get_sprite_state(g_script_sprite_manager, 153))
            matchCount++;
        if (get_sprite_state(g_script_sprite_manager, 154))
            matchCount++;
        if (matchCount >= 3)
            remove_sprite(g_script_sprite_manager, 146);
        matchCount = 0;
        if (get_sprite_state(g_script_sprite_manager, 136) == 1)
            matchCount++;
        if (get_sprite_state(g_script_sprite_manager, 138) == 1)
            matchCount++;
        if (get_sprite_state(g_script_sprite_manager, 140) == 1)
            matchCount++;
        if (get_sprite_state(g_script_sprite_manager, 142) == 1)
            matchCount++;
        if (matchCount == 1) {
            remove_sprites_by_id(g_script_sprite_manager, 135);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(135, 2017), 0);
            make_board_pos(progressMsgPos1, 0, 0);
            show_message(2017, progressMsgPos1, 4000);
        } else if (matchCount == 2) {
            remove_sprites_by_id(g_script_sprite_manager, 135);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(135, 2020), 0);
            make_board_pos(progressMsgPos2, 0, 0);
            show_message(2020, progressMsgPos2, 4000);
        } else if (matchCount == 3) {
            remove_sprites_by_id(g_script_sprite_manager, 135);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(135, 2023), 0);
            make_board_pos(progressMsgPos3, 0, 0);
            show_message(2023, progressMsgPos3, 4000);
        } else if (matchCount == 4) {
            remove_sprites_by_id(g_script_sprite_manager, 135);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(135, 2014), 0);
            remove_sprite(g_script_sprite_manager, 135);
            remove_sprites_by_id(g_script_sprite_manager, 156);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(156, 2026), 0);
            make_board_pos(finalMsgPos, 0, 0);
            show_message(2026, finalMsgPos, 4000);
        }
        break;
    case 134:
        script_show_team_won_message();
        break;
    case 146:
        script_queue_effect_for_unrelated_team();
        break;
    case 151:
        schedule_script_event(g_script_event_queue, 145, 100, 0, 0, 0);
        break;
    case 152:
        schedule_script_event(g_script_event_queue, 145, 100, 0, 0, 0);
        break;
    case 153:
        schedule_script_event(g_script_event_queue, 145, 100, 0, 0, 0);
        break;
    case 154:
        schedule_script_event(g_script_event_queue, 145, 100, 0, 0, 0);
        break;
    }
    return user_map_apply_floor_events(context, eventId);
}
/* Install overlay 062's event entry thunk (func_ov062_0216a2e0) as the active overlay
 * handler: overlay_entry_point_set stores the address in g_overlay_entry_point, which
 * overlay_entry_dispatch calls for later events. NOTE (same execution): every ovNNN
 * register veneer — ov000_overlay_register, ov006_overlay_register,
 * ov007_register_entry_point and the rest — is this same one-call sequence, differing
 * only in the thunk installed. */
void func_ov062_0216a940(void) {
    overlay_entry_point_set(&func_ov062_0216a2e0);
}
