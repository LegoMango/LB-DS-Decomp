/* 3 functions from 0x0216A2E0 to 0x0216A90C (ov072), found by ds-decomp. */
/* Overlay 072 target-scene script dispatcher: manages sprites in g_script_sprite_manager,
   timed events in g_script_event_queue, and reports to the owner's Ov072Callback::call(). */
#include "common.h"

/* Readability aliases (rename_symbol is blocked by a stale DB entry): the
 * intended names are ov072_overlay_register / ov072_overlay_entry. */
#define ov072_overlay_register func_ov072_0216a8fc
#define ov072_overlay_entry func_ov072_0216a2e0
#pragma cplusplus on
class Ov072Callback {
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
/* Overlay 072's entry-point trampoline (ov072_overlay_entry): tail-calls
 * ov072_target_dispatch with the caller's arguments still in registers (this
 * thunk sets no arguments up).
 * NOTE (same execution): every overlay entry veneer is the same two
 * instructions, loading its dispatcher's address and branching to it; the
 * dispatcher here is ov072_target_dispatch. */
void func_ov072_0216a2e0(void) {
    void ov072_target_dispatch(int, int);
    ((void (*)())ov072_target_dispatch)();
}

#pragma cplusplus on
#pragma thumb on
/* Overlay 072's target-scene script dispatcher: spawns the three targets and their
 * text, counts which were hit, then clears them and notifies the owner.
 * Events 141/142/143 have identical execution (only reschedule 144); 156/157/158
 * share the reschedule of 133 and differ only in the callback code; 3/5/7 and
 * 146/148/150 repeat the same spawn/clear sequence for a different target.
 * Sibling overlay dispatchers (e.g. ov070) use the same event skeleton. */
void ov072_target_dispatch(int owner, int event) {
    int user_map_apply_floor_events(int, int), destroy_marked_units_objective_descriptor(int, int, int, int), retrieve_marked_units_objective_descriptor(int, int, int, int), trigger_area_objective_descriptor(int, int, int),
        manual_completion_objective_descriptor(int, int);
    void spawn_puzzle_targets(int), clear_puzzle_targets(int), script_show_team_won_message(void), script_queue_effect_for_unrelated_team(void), script_set_team_state_flag_a(int, int),
        script_sprite_add(int, int, int);
    int get_sprite_state(int, int);
    void remove_sprite(int, int), remove_sprites_by_id(int, int), scripting_macros_set_team_dir_effect_value(int, int), schedule_script_event(int, int, int, int, int, int);
    void clear_game_flag_thunk(int);
    void make_board_pos(int *, int, int), show_message(int, int *, int);
    extern int g_script_sprite_manager, g_script_event_queue;
    int startTextPos[2], firstHitTextPos[2], secondHitTextPos[2], thirdHitTextPos[2], manager, hitCount, clearedCount;
    switch (event) {
    case 0:
        clear_game_flag_thunk(1);
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(0, 2000);
        break;
    case 1:
        manager = g_script_sprite_manager;
        script_sprite_add(manager, manual_completion_objective_descriptor(135, 2087), 0);
        manager = g_script_sprite_manager;
        script_sprite_add(manager, destroy_marked_units_objective_descriptor(156, 2087, 13, 20), 1);
        manager = g_script_sprite_manager;
        script_sprite_add(manager, destroy_marked_units_objective_descriptor(157, 2087, 14, 20), 1);
        manager = g_script_sprite_manager;
        script_sprite_add(manager, destroy_marked_units_objective_descriptor(158, 2087, 15, 20), 1);
        spawn_puzzle_targets(13);
        spawn_puzzle_targets(14);
        spawn_puzzle_targets(15);
        manager = g_script_sprite_manager;
        script_sprite_add(manager, manual_completion_objective_descriptor(140, 0), 1);
        manager = g_script_sprite_manager;
        script_sprite_add(manager, destroy_marked_units_objective_descriptor(140, 0, 9, 20), 1);
        schedule_script_event(g_script_event_queue, 132, 2000, 0, 0, 0);
        break;
    case 132:
        make_board_pos(startTextPos, 0, 0);
        show_message(2087, startTextPos, 4000);
        break;
    case 135:
        schedule_script_event(g_script_event_queue, 152, 100, 0, 0, 0);
        break;
    case 152:
        remove_sprites_by_id(g_script_sprite_manager, 135);
        manager = g_script_sprite_manager;
        script_sprite_add(manager, manual_completion_objective_descriptor(136, 2090), 0);
        break;
    case 136:
        schedule_script_event(g_script_event_queue, 153, 100, 0, 0, 0);
        break;
    case 153:
        remove_sprites_by_id(g_script_sprite_manager, 136);
        manager = g_script_sprite_manager;
        script_sprite_add(manager, manual_completion_objective_descriptor(137, 2093), 0);
        break;
    case 137:
        schedule_script_event(g_script_event_queue, 154, 100, 0, 0, 0);
        break;
    case 154:
        remove_sprites_by_id(g_script_sprite_manager, 137);
        manager = g_script_sprite_manager;
        script_sprite_add(manager, manual_completion_objective_descriptor(138, 2087), 0);
        remove_sprite(g_script_sprite_manager, 138);
        break;
    case 133:
        hitCount = 0;
        if (get_sprite_state(g_script_sprite_manager, 156))
            hitCount++;
        if (get_sprite_state(g_script_sprite_manager, 157))
            hitCount++;
        if (get_sprite_state(g_script_sprite_manager, 158))
            hitCount++;
        if (hitCount == 1) {
            remove_sprite(g_script_sprite_manager, 135);
            make_board_pos(firstHitTextPos, 0, 0);
            show_message(2090, firstHitTextPos, 4000);
        } else if (hitCount == 2) {
            remove_sprite(g_script_sprite_manager, 136);
            make_board_pos(secondHitTextPos, 0, 0);
            show_message(2093, secondHitTextPos, 4000);
        } else if (hitCount == 3) {
            remove_sprite(g_script_sprite_manager, 137);
            make_board_pos(thirdHitTextPos, 0, 0);
            show_message(2096, thirdHitTextPos, 4000);
        }
        break;
    case 156:
        schedule_script_event(g_script_event_queue, 133, 100, 0, 0, 0);
        ((Ov072Callback *)owner)->call(2);
        break;
    case 157:
        schedule_script_event(g_script_event_queue, 133, 100, 0, 0, 0);
        ((Ov072Callback *)owner)->call(4);
        break;
    case 158:
        schedule_script_event(g_script_event_queue, 133, 100, 0, 0, 0);
        ((Ov072Callback *)owner)->call(6);
        break;
    case 134:
        script_show_team_won_message();
        break;
    case 3:
        manager = g_script_sprite_manager;
        script_sprite_add(manager, destroy_marked_units_objective_descriptor(141, 2093, 10, 20), 1);
        manager = g_script_sprite_manager;
        script_sprite_add(manager, retrieve_marked_units_objective_descriptor(146, 2093, 10, 10), 1);
        manager = g_script_sprite_manager;
        script_sprite_add(manager, trigger_area_objective_descriptor(147, 2093, 10), 1);
        spawn_puzzle_targets(10);
        schedule_script_event(g_script_event_queue, 144, 100, 0, 0, 0);
        break;
    case 5:
        manager = g_script_sprite_manager;
        script_sprite_add(manager, destroy_marked_units_objective_descriptor(142, 2093, 11, 20), 1);
        manager = g_script_sprite_manager;
        script_sprite_add(manager, retrieve_marked_units_objective_descriptor(148, 2093, 11, 12), 1);
        manager = g_script_sprite_manager;
        script_sprite_add(manager, trigger_area_objective_descriptor(149, 2093, 12), 1);
        spawn_puzzle_targets(11);
        schedule_script_event(g_script_event_queue, 144, 100, 0, 0, 0);
        break;
    case 7:
        manager = g_script_sprite_manager;
        script_sprite_add(manager, destroy_marked_units_objective_descriptor(143, 2093, 12, 20), 1);
        manager = g_script_sprite_manager;
        script_sprite_add(manager, retrieve_marked_units_objective_descriptor(150, 2093, 12, 14), 1);
        manager = g_script_sprite_manager;
        script_sprite_add(manager, trigger_area_objective_descriptor(151, 2093, 14), 1);
        spawn_puzzle_targets(12);
        schedule_script_event(g_script_event_queue, 144, 100, 0, 0, 0);
        break;
    case 141:
        schedule_script_event(g_script_event_queue, 144, 100, 0, 0, 0);
        break;
    case 142:
        schedule_script_event(g_script_event_queue, 144, 100, 0, 0, 0);
        break;
    case 143:
        schedule_script_event(g_script_event_queue, 144, 100, 0, 0, 0);
        break;
    case 146:
        clear_puzzle_targets(10);
        schedule_script_event(g_script_event_queue, 144, 100, 0, 0, 0);
        break;
    case 148:
        clear_puzzle_targets(11);
        schedule_script_event(g_script_event_queue, 144, 100, 0, 0, 0);
        break;
    case 150:
        clear_puzzle_targets(12);
        schedule_script_event(g_script_event_queue, 144, 100, 0, 0, 0);
        break;
    case 140:
        script_queue_effect_for_unrelated_team();
        break;
    case 144:
        clearedCount = 0;
        hitCount = clearedCount;
        if (get_sprite_state(g_script_sprite_manager, 141))
            hitCount++;
        if (get_sprite_state(g_script_sprite_manager, 142))
            hitCount++;
        if (get_sprite_state(g_script_sprite_manager, 143))
            hitCount++;
        if (hitCount == 2)
            script_queue_effect_for_unrelated_team();
        if (get_sprite_state(g_script_sprite_manager, 146))
            clearedCount++;
        if (get_sprite_state(g_script_sprite_manager, 148))
            clearedCount++;
        if (get_sprite_state(g_script_sprite_manager, 150))
            clearedCount++;
        if (hitCount == 0 && clearedCount == 0 && !get_sprite_state(g_script_sprite_manager, 145)) {
            manager = g_script_sprite_manager;
            script_sprite_add(manager, manual_completion_objective_descriptor(134, 2096), 0);
            manager = g_script_sprite_manager;
            script_sprite_add(manager, manual_completion_objective_descriptor(145, 2096), 1);
            remove_sprite(g_script_sprite_manager, 145);
        } else if (hitCount == 0 && clearedCount == 3)
            remove_sprite(g_script_sprite_manager, 134);
        else if (hitCount == 1 && clearedCount == 2)
            remove_sprite(g_script_sprite_manager, 134);
        else if (hitCount == 2 && clearedCount == 1)
            script_queue_effect_for_unrelated_team();
        break;
    default:
        break;
    }
    user_map_apply_floor_events(owner, event);
}
#pragma cplusplus off

#pragma thumb on
/* Registers overlay 072's entry-point thunk as the active overlay entry point via
 * overlay_entry_point_set, so overlay_entry_dispatch routes events to this overlay.
 * NOTE (same execution): every ovNNN register veneer (ov006_overlay_register,
 * ov012_register_entry_point, func_ov090_0216a4ec, ...) runs the same one-call
 * sequence, each passing its own overlay's dispatch thunk. */
void func_ov072_0216a8fc(void) {
    overlay_entry_point_set(&ov072_overlay_entry);
}
