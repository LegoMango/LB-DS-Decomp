/* 3 functions from 0x0216A2E0 to 0x0216A580 (ov007), found by ds-decomp. */
/* Overlay 007 scene setup and event dispatcher: a multi-sprite confrontation with chained sound and animation cues. */
#include "common.h"
#pragma cplusplus on
class Ov007Virtual {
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
extern void ov007_event_dispatch(void *, s32);

#pragma thumb on
/* Overlay 007's entry-point trampoline: tail-calls ov007_event_dispatch with the
 * caller's arguments still in registers (this thunk sets no arguments up).
 * NOTE (same execution): the entry trampolines of the other overlays (e.g.
 * ov000_overlay_entry, ov001_entry_point, ov010_entry_point) forward the same way.
 */
void ov007_entry_point(void) {
    ((void (*)())ov007_event_dispatch)();
}

#pragma thumb on
extern s32 *g_script_sprite_manager;
extern s32 *g_script_event_queue;
#pragma cplusplus on
/* Overlay 007's scripted-encounter event dispatcher: case 0 sets up the HUD and
 * panels 1-2, case 1 spawns sprites 134/142/137-141 and queues sound cue 132,
 * cases 132/133 play the timed animations 2699/2702, cases 142/134/137 react
 * to a sub-sprite being selected, and case 136 tears the scene down. Every
 * path ends by forwarding the event to user_map_apply_floor_events.
 * Same execution as the sibling overlay dispatchers (ov000_event_dispatch,
 * ov051_event_dispatch, ov058_event_dispatch, ov063_event_dispatch). Within this
 * switch, cases 138/139/140 share the same hide execution (all call
 * script_queue_effect_for_unrelated_team), cases 135/141 are identical no-ops, and cases 134/137 share
 * the same spawn-and-message execution, differing only in which sibling's
 * state is checked and the scratch-buffer offset. */
extern "C" void ov007_event_dispatch(void *context, s32 eventId) {
    s32 user_map_apply_floor_events(void *, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    s32 scripting_macros_set_squad_ai_state_flag61(s32, s32);
    s32 script_set_team_state_flag_a(s32, s32);
    s32 script_enemy_teams(s32, s32);
    s32 script_sprite_add(s32, void *, s32);
    s32 scripting_macros_set_team_dir_effect_value(s32, s32);
    s32 schedule_script_event(s32, s32, s32, s32, s32, s32);
    s32 get_sprite_state(s32, s32);
    void spawn_puzzle_targets(s32);
    void clear_puzzle_targets(s32);
    void script_queue_effect_for_unrelated_team(void);
    void script_show_team_won_message(void);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    u8 animBuf[32];
    switch (eventId) {
    case 0:
        scripting_macros_set_team_dir_effect_value(0, 3000);
        script_set_team_state_flag_a(1, 1);
        script_set_team_state_flag_a(2, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_squad_ai_state_flag61(2, 0);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        break;
    case 1: {
        s32 *spriteManager = g_script_sprite_manager;
        script_sprite_add((s32)spriteManager, (void *)trigger_area_objective_descriptor(134, 2699, 8), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add((s32)spriteManager, (void *)trigger_area_objective_descriptor(142, 2699, 4), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add((s32)spriteManager, (void *)destroy_marked_units_objective_descriptor(138, 2705, 9, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add((s32)spriteManager, (void *)destroy_marked_units_objective_descriptor(140, 2705, 11, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add((s32)spriteManager, (void *)destroy_marked_units_objective_descriptor(139, 0, 12, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add((s32)spriteManager, (void *)destroy_marked_units_objective_descriptor(141, 0, 13, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add((s32)spriteManager, (void *)trigger_area_objective_descriptor(137, 0, 10), 1);
        schedule_script_event((s32)g_script_event_queue, 132, 2000, 0, 0, 0);
        break;
    }
    case 132:
        make_board_pos(animBuf + 24, 0, 0);
        show_message(2699, animBuf + 24, 4000);
        schedule_script_event((s32)g_script_event_queue, 133, 4500, 0, 0, 0);
        break;
    case 133:
        make_board_pos(animBuf + 16, 0, 0);
        show_message(2702, animBuf + 16, 6000);
        break;
    case 142:
        if (!get_sprite_state((s32)g_script_sprite_manager, 141))
            ((Ov007Virtual *)context)->method(2);
        break;
    case 134:
        if (!get_sprite_state((s32)g_script_sprite_manager, 137)) {
            s32 *spriteManager = g_script_sprite_manager;
            script_sprite_add((s32)spriteManager, (void *)trigger_area_objective_descriptor(136, 2705, 6), 0);
            spawn_puzzle_targets(9);
            spawn_puzzle_targets(12);
            make_board_pos(animBuf + 8, 0, 0);
            show_message(2705, animBuf + 8, 4000);
        }
        break;
    case 137:
        if (!get_sprite_state((s32)g_script_sprite_manager, 134)) {
            s32 *spriteManager = g_script_sprite_manager;
            script_sprite_add((s32)spriteManager, (void *)trigger_area_objective_descriptor(136, 2705, 6), 0);
            spawn_puzzle_targets(9);
            spawn_puzzle_targets(12);
            make_board_pos(animBuf + 0, 0, 0);
            show_message(2705, animBuf + 0, 4000);
        }
        break;
    case 140:
        script_queue_effect_for_unrelated_team();
        break;
    case 139:
        script_queue_effect_for_unrelated_team();
        break;
    case 138:
        script_queue_effect_for_unrelated_team();
        break;
    case 135:
    case 141:
        break;
    case 136:
        clear_puzzle_targets(9);
        clear_puzzle_targets(12);
        script_show_team_won_message();
        break;
    default:
        break;
    }
    user_map_apply_floor_events(context, eventId);
}
#pragma cplusplus off

#pragma thumb on
/* Installs overlay 007's entry-point thunk as the active overlay entry point via
 * overlay_entry_point_set. NOTE (same execution): the other ovNNN register veneers —
 * ov006_overlay_register, ov012_register_entry_point, func_ov090_0216a4ec and the rest —
 * run the same one-call sequence, each passing its own overlay's dispatch thunk. */
void ov007_register_entry_point(void) {
    overlay_entry_point_set(&ov007_entry_point);
}
