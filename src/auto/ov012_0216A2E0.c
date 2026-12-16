/* 3 functions from 0x0216A2E0 to 0x0216A558 (ov012), found by ds-decomp. */
/* Overlay 012 scene dispatcher for a multi-stage challenge: spawns sprites via the
   OAM manager g_script_sprite_manager, plays cues through g_script_event_queue, and notifies the
   owning object's virtual action(). */
#include "common.h"

#pragma cplusplus on
class Ov012Object {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void action(s32);
};
#pragma cplusplus off
#pragma thumb on
/* Overlay 012 entry trampoline: forwards a scene event to ov012_event_dispatch.
 * NOTE (same execution): every ovNNN overlay entry trampoline forwards to its own
 * overlay's event dispatcher in the same way; only the dispatch target differs. */
void func_ov012_0216a2e0(void **context, s32 eventId) {
    void ov012_event_dispatch(void **, s32);
    ov012_event_dispatch(context, eventId);
}

#pragma cplusplus on
/* Dispatches overlay 012 scene events by id: event 0 initializes HUD/timers,
 * 1 spawns the phase-1 sprites and schedules sound cue 132, 3 enters phase 2 and
 * spawns the phase-2 sprites/targets, 132 shows message 2656, and 133/139/140
 * drive the owning object's action(). The remaining ids drive cleanup.
 * Events 136 and 137 have identical execution: both call script_queue_effect_for_unrelated_team(). */
extern "C" void ov012_event_dispatch(void **context, s32 eventId) {
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void script_set_team_state_flag_a(s32, s32);
    void script_enemy_teams(s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    void script_sprite_add(s32, s32, s32);
    void schedule_script_event(s32, s32, s32, s32, s32, s32);
    s32 get_sprite_state(s32, s32);
    void make_board_pos(void *, s32, s32);
    void show_message(s32, void *, s32);
    void set_slot_group_unit_factions(s32, s32);
    s32 retrieve_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 protect_marked_units_objective_descriptor(s32, s32, s32, s32);
    void spawn_puzzle_targets(s32);
    void mission_base_setup_ai_group(s32, s32);
    void scripting_macros_set_squad_group_order_flags(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags_alt(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags(s32, s32);
    void scripting_macros_set_ai_request_count_direct(s32, s32);
    void scripting_macros_set_ai_request_count(s32, s32);
    void script_queue_effect_for_unrelated_team(void);
    void clear_puzzle_targets(s32);
    void script_show_team_won_message(void);
    void user_map_apply_floor_events(void **, s32);
    extern s32 g_script_sprite_manager;
    extern s32 g_script_event_queue;
    u8 textPosA[8], textPosB[8];
    s32 spriteManager;
    switch (eventId) {
    case 0:
        scripting_macros_set_team_dir_effect_value(0, 1000);
        script_set_team_state_flag_a(1, 1);
        script_enemy_teams(0, 2);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(133, 2656, 9, 20), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(138, 2656, 10), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(139, 2656, 13, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(140, 2656, 12, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(137, 0, 11, 20), 1);
        schedule_script_event(g_script_event_queue, 132, 2000, 0, 0, 0);
        break;
    case 139:
        if (!get_sprite_state(g_script_sprite_manager, 138))
            ((Ov012Object *)context)->action(4);
        break;
    case 140:
        if (!get_sprite_state(g_script_sprite_manager, 138))
            ((Ov012Object *)context)->action(6);
        break;
    case 132:
        make_board_pos(textPosA, 0, 0);
        show_message(2656, textPosA, 4000);
        break;
    case 133:
        ((Ov012Object *)context)->action(2);
        break;
    case 3:
        set_slot_group_unit_factions(0, 10);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, retrieve_marked_units_objective_descriptor(134, 2659, 10, 8), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, protect_marked_units_objective_descriptor(136, 2659, 10, 2), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(135, 2659, 8), 1);
        spawn_puzzle_targets(11);
        spawn_puzzle_targets(10);
        make_board_pos(textPosB, 0, 0);
        show_message(2659, textPosB, 4000);
        break;
    case 138:
        scripting_macros_set_team_dir_effect_value(0, 2000);
        mission_base_setup_ai_group(1, 20);
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_squad_ai_setup_flags_alt(1, 1);
        scripting_macros_set_squad_ai_setup_flags(1, 0);
        scripting_macros_set_ai_request_count_direct(1, 4);
        scripting_macros_set_ai_request_count(1, 2);
        break;
    case 136:
        script_queue_effect_for_unrelated_team();
        break;
    case 137:
        script_queue_effect_for_unrelated_team();
        break;
    case 134:
        clear_puzzle_targets(11);
        clear_puzzle_targets(10);
        script_show_team_won_message();
        break;
    case 135:
        break;
    }
    user_map_apply_floor_events(context, eventId);
}
#pragma cplusplus off
/* Install overlay 012's event-dispatch thunk as the active overlay entry point via
 * overlay_entry_point_set. NOTE (same execution): the other ovNNN register veneers —
 * ov003_register_entry_point, func_ov000_0216a620, func_ov004_0216a398 and the rest —
 * run the same one-call sequence, each passing its own overlay's dispatch thunk. */
void ov012_register_entry_point(void) {
    overlay_entry_point_set(&func_ov012_0216a2e0);
}
