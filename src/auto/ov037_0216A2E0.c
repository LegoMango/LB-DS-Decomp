/* 3 functions from 0x0216A2E0 to 0x0216A614 (ov037), found by ds-decomp. */
/* Overlay 037 scene setup and event dispatcher: three paired sub-sprites feeding a counted reveal flow. */
#include "common.h"
#pragma cplusplus on
class Ov037Callback {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void call(int);
};
#pragma cplusplus off

#pragma thumb on
#define ov037_entry_point func_ov037_0216a2e0
/* Overlay 037 entry point: tail-calls the overlay's event dispatcher,
 * ov037_event_dispatch.
 * NOTE (same execution): every overlay's entry trampoline is this same
 * tail-call; only the dispatcher target differs. */
void ov037_entry_point(void) {
    void ov037_event_dispatch(int, int);
    ((void (*)())ov037_event_dispatch)();
}

#pragma cplusplus on
#pragma thumb on
extern "C"
/* Overlay 037's scripted-encounter event dispatcher: switches on eventId to set up
 * HUD/panels in case 0, build the scene with sprites 133/135-141 and timed cues in
 * case 1, clear one of three puzzle target pairs in cases 135/137/139, hide a sub-
 * sprite in cases 136/138/140, skip straight to the tick in case 132, count the
 * cleared pairs and replay animation 2249/2252 in case 134, clear sound 143 and
 * hide sprite 13 in case 141, and advance the callback in case 143; then always
 * ticks the shared script list with user_map_apply_floor_events.  Cases 136/138/140 have the same
 * execution (all call script_queue_effect_for_unrelated_team), and cases 135/137/139 share the same clear-
 * and-schedule execution with only the puzzle-target id differing.  Every
 * "spriteManager = g_script_sprite_manager; script_sprite_add(...)" block shares
 * the same build-and-submit execution.
 */
void ov037_event_dispatch(int context, int eventId) {
    int user_map_apply_floor_events(int, int), destroy_marked_units_objective_descriptor(int, int, int, int), repair_marked_units_objective_descriptor(int, int, int, int), protect_marked_units_objective_descriptor(int, int, int, int),
        manual_completion_objective_descriptor(int, int);
    void spawn_puzzle_targets(int), clear_puzzle_targets(int), script_show_team_won_message(void), script_queue_effect_for_unrelated_team(void);
    void script_set_team_state_flag_a(int, int), script_set_team_state_flag_b(int, int), script_enemy_teams(int, int), script_sprite_add(int, int, int);
    int get_sprite_state(int, int);
    void remove_sprite(int, int), remove_sprites_by_id(int, int), scripting_macros_set_team_dir_effect_value(int, int), schedule_script_event(int, int, int, int, int, int),
        scripting_macros_timer_mark_finished_by_event_id(int, int), kill_marked_timer_event_queue(int);
    void make_board_pos(int *, int, int), show_message(int, int *, int);
    extern int g_script_sprite_manager, g_script_event_queue;
    int animArgs0[2], animArgs1[2], animArgs2[2], activeCount, spriteManager;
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
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(133, 2246), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, repair_marked_units_objective_descriptor(135, 0, 9, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, protect_marked_units_objective_descriptor(136, 0, 9, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, repair_marked_units_objective_descriptor(137, 0, 10, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, protect_marked_units_objective_descriptor(138, 0, 10, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, repair_marked_units_objective_descriptor(139, 0, 11, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, protect_marked_units_objective_descriptor(140, 0, 11, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(141, 0, 12, 20), 1);
        spawn_puzzle_targets(9);
        spawn_puzzle_targets(10);
        spawn_puzzle_targets(11);
        schedule_script_event(g_script_event_queue, 143, 180000, 0, 0, 0);
        make_board_pos(animArgs0, 0, 0);
        show_message(2246, animArgs0, 6000);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 135:
        clear_puzzle_targets(9);
        schedule_script_event(g_script_event_queue, 134, 100, 0, 0, 0);
        break;
    case 137:
        clear_puzzle_targets(10);
        schedule_script_event(g_script_event_queue, 134, 100, 0, 0, 0);
        break;
    case 139:
        clear_puzzle_targets(11);
        schedule_script_event(g_script_event_queue, 134, 100, 0, 0, 0);
        break;
    case 136:
        script_queue_effect_for_unrelated_team();
        break;
    case 138:
        script_queue_effect_for_unrelated_team();
        break;
    case 140:
        script_queue_effect_for_unrelated_team();
        break;
    case 132:
        goto done;
    case 134:
        activeCount = 0;
        if (get_sprite_state(g_script_sprite_manager, 135))
            activeCount++;
        if (get_sprite_state(g_script_sprite_manager, 137))
            activeCount++;
        if (get_sprite_state(g_script_sprite_manager, 139))
            activeCount++;
        if (activeCount == 1) {
            remove_sprites_by_id(g_script_sprite_manager, 133);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(133, 2249), 0);
            make_board_pos(animArgs1, 0, 0);
            show_message(2249, animArgs1, 4000);
        } else if (activeCount == 2) {
            remove_sprites_by_id(g_script_sprite_manager, 133);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(133, 2252), 0);
            make_board_pos(animArgs2, 0, 0);
            show_message(2252, animArgs2, 4000);
        } else if (activeCount == 3) {
            remove_sprites_by_id(g_script_sprite_manager, 133);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(133, 2252), 0);
            remove_sprite(g_script_sprite_manager, 133);
            script_show_team_won_message();
        }
        break;
    case 141:
        scripting_macros_timer_mark_finished_by_event_id(g_script_event_queue, 143);
        kill_marked_timer_event_queue(13);
        break;
    case 143:
        ((Ov037Callback *)context)->call(2);
        break;
    }
done:
    user_map_apply_floor_events(context, eventId);
}
#pragma cplusplus off
/* Installs overlay 037's entry-point thunk as the active overlay entry point via
 * overlay_entry_point_set. NOTE (same execution): the other ovNNN register veneers —
 * ov006_overlay_register, ov010_register_entry_point, ov012_register_entry_point and the
 * rest — run the same one-call sequence, each passing its own overlay's dispatch thunk. */
void func_ov037_0216a604(void) {
    overlay_entry_point_set(&func_ov037_0216a2e0);
}
