/* 3 functions from 0x0216A2E0 to 0x0216A6F0 (ov029), found by ds-decomp. */
/* Overlay 029 puzzle-scene dispatcher: tracks three destructible sprites in the OAM
   manager g_script_sprite_manager, plays sounds via g_script_event_queue, and advances the owner
   through virtual call() as each stage is solved. */
#include "common.h"

#define ov029_entry_point func_ov029_0216a2e0
#pragma cplusplus on
class Ov029Callback {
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
/* Overlay 029's entry-point trampoline: tail-forwards the caller's context
 * pointer and event id (already in r0/r1) to ov029_puzzle_event_dispatch.
 * Same execution in every overlay: the ovNNN entry trampoline tail-forwards to
 * its own overlay's event dispatcher; only the target differs. */
void func_ov029_0216a2e0(void) {
    void ov029_puzzle_event_dispatch(int, int);
    ((void (*)())ov029_puzzle_event_dispatch)();
}

#pragma cplusplus on
#pragma thumb on
extern "C"
/* Dispatches overlay 029's target-shooting puzzle events: sets up timers and
 * sprites, spawns/clears the three targets, and advances the owner's call()
 * stages as targets are hit. Cases 134/135/136 and 139/140/141 each have the
 * same execution apart from the target id; every event, including the 132
 * early-out, ends by processing the script list. */
void ov029_puzzle_event_dispatch(int context, int eventId) {
    int user_map_apply_floor_events(int, int), destroy_marked_units_objective_descriptor(int, int, int, int), collect_marked_items_objective_descriptor(int, int, int), manual_completion_objective_descriptor(int, int);
    void spawn_puzzle_targets(int), clear_puzzle_targets(int), script_show_team_won_message(void);
    void script_set_team_state_flag_a(int, int), script_enemy_teams(int, int), script_sprite_add(int, int, int);
    int get_sprite_state(int, int);
    void remove_sprite(int, int), remove_sprites_by_id(int, int), scripting_macros_set_team_dir_effect_value(int, int), schedule_script_event(int, int, int, int, int, int);
    void make_board_pos(int *, int, int), show_message(int, int *, int);
    void scripting_macros_set_ai_area_target_for_slot(int, int), scripting_macros_set_squad_group_order_flags(int, int), scripting_macros_set_squad_ai_state_flag61(int, int), scripting_macros_set_squad_ai_setup_flags(int, int),
        scripting_macros_set_ai_unit_request(int, int, int, int), scripting_macros_set_ai_request_count_direct(int, int);
    extern int g_script_sprite_manager, g_script_event_queue;
    int posA[2], posB[2], posC[2], targetsRemaining, spriteManager;
    switch (eventId) {
    case OV029_EVT_INIT:
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(1, 20000);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        break;
    case OV029_EVT_SPAWN:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(OV029_EVT_TARGET0_HIT, 0, 10, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(OV029_EVT_TARGET1_HIT, 0, 11, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(OV029_EVT_TARGET2_HIT, 0, 12, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(137, 2532), 0);
        ((Ov029Callback *)context)->call(2);
        make_board_pos(posA, 0, 0);
        show_message(2532, posA, 6000);
        schedule_script_event(g_script_event_queue, OV029_EVT_FINISH, 500, 0, 0, 0);
        break;
    case OV029_EVT_TARGET0_HIT:
        schedule_script_event(g_script_event_queue, OV029_EVT_STAGE1, 2000, 0, 0, 0);
        break;
    case OV029_EVT_TARGET1_HIT:
        schedule_script_event(g_script_event_queue, OV029_EVT_STAGE2, 2000, 0, 0, 0);
        break;
    case OV029_EVT_TARGET2_HIT:
        schedule_script_event(g_script_event_queue, OV029_EVT_STAGE3, 2000, 0, 0, 0);
        break;
    case OV029_EVT_STAGE1:
        ((Ov029Callback *)context)->call(4);
        break;
    case OV029_EVT_STAGE2:
        ((Ov029Callback *)context)->call(6);
        break;
    case OV029_EVT_STAGE3:
        ((Ov029Callback *)context)->call(8);
        break;
    case OV029_EVT_SPAWN_TARGET0:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_items_objective_descriptor(OV029_EVT_TARGET0_GONE, 0, 10), 1);
        spawn_puzzle_targets(10);
        break;
    case OV029_EVT_SPAWN_TARGET1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_items_objective_descriptor(OV029_EVT_TARGET1_GONE, 0, 11), 1);
        spawn_puzzle_targets(11);
        break;
    case OV029_EVT_SPAWN_TARGET2:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_items_objective_descriptor(OV029_EVT_TARGET2_GONE, 0, 12), 1);
        spawn_puzzle_targets(12);
        break;
    case OV029_EVT_TARGET0_GONE:
        clear_puzzle_targets(10);
        schedule_script_event(g_script_event_queue, OV029_EVT_CHECK_TARGETS, 100, 0, 0, 0);
        break;
    case OV029_EVT_TARGET1_GONE:
        clear_puzzle_targets(11);
        schedule_script_event(g_script_event_queue, OV029_EVT_CHECK_TARGETS, 100, 0, 0, 0);
        break;
    case OV029_EVT_TARGET2_GONE:
        clear_puzzle_targets(12);
        schedule_script_event(g_script_event_queue, OV029_EVT_CHECK_TARGETS, 100, 0, 0, 0);
        break;
    case OV029_EVT_CHECK_TARGETS:
        targetsRemaining = 0;
        if (get_sprite_state(g_script_sprite_manager, 139))
            targetsRemaining++;
        if (get_sprite_state(g_script_sprite_manager, 140))
            targetsRemaining++;
        if (get_sprite_state(g_script_sprite_manager, 141))
            targetsRemaining++;
        if (targetsRemaining == 1) {
            remove_sprites_by_id(g_script_sprite_manager, 137);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(137, 2535), 0);
            make_board_pos(posB, 0, 0);
            show_message(2535, posB, 4000);
            scripting_macros_set_ai_area_target_for_slot(1, 13);
            scripting_macros_set_squad_group_order_flags(1, 1);
            scripting_macros_set_squad_ai_state_flag61(1, 0);
            scripting_macros_set_squad_ai_setup_flags(1, 0);
            scripting_macros_set_ai_unit_request(1, 2, 4, 0);
            scripting_macros_set_ai_unit_request(1, 3, 4, 0);
            scripting_macros_set_ai_unit_request(1, 4, 3, 0);
            scripting_macros_set_ai_request_count_direct(1, 0);
        } else if (targetsRemaining == 2) {
            remove_sprites_by_id(g_script_sprite_manager, 137);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(137, 2538), 0);
            make_board_pos(posC, 0, 0);
            show_message(2538, posC, 4000);
            scripting_macros_set_ai_unit_request(1, 2, 3, 0);
            scripting_macros_set_ai_unit_request(1, 3, 2, 0);
            scripting_macros_set_ai_unit_request(1, 4, 2, 0);
        } else if (targetsRemaining == 3) {
            remove_sprites_by_id(g_script_sprite_manager, 137);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(137, 2538), 0);
            remove_sprite(g_script_sprite_manager, 137);
            script_show_team_won_message();
        }
        break;
    case OV029_EVT_SPAWN_TIMER:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(OV029_EVT_TIMER_EXPIRED, 0, 9, 20), 1);
        break;
    case OV029_EVT_TIMER_EXPIRED:
        schedule_script_event(g_script_event_queue, OV029_EVT_RESTART, 180000, 0, 0, 0);
        break;
    case OV029_EVT_FINISH:
        goto done;
    case OV029_EVT_RESTART:
        ((Ov029Callback *)context)->call(2);
        break;
    }
done:
    user_map_apply_floor_events(context, eventId);
}
#pragma cplusplus off
/* Registers overlay 029's entry-point trampoline as the active overlay entry point
 * via overlay_entry_point_set, so overlay_entry_dispatch routes puzzle events into
 * ov029_puzzle_event_dispatch.
 * NOTE (same execution): every other overlay's registration veneer (e.g.
 * func_ov090_0216a4ec, func_ov089_0216a484, ov001_register_entry_point) runs the
 * same one-call sequence, each passing its own overlay's entry thunk. */
void func_ov029_0216a6e0(void) {
    overlay_entry_point_set(&ov029_entry_point);
}
