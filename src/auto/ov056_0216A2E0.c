/* 3 functions from 0x0216A2E0 to 0x0216A584 (ov056), found by ds-decomp. */
#include "common.h"

#pragma thumb on
/* Thumb-to-ARM interworking veneer: forwards a script event to the
 * overlay 056 event dispatcher. Same execution as a direct call, and as the
 * ov055 entry veneer func_ov055_0216a2e0. */
void func_ov056_0216a2e0(void *context, s32 eventId) {
    void ov056_event_dispatch(void *, s32);
    ov056_event_dispatch(context, eventId);
}

#pragma cplusplus on
class Ov056Object {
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

#pragma cplusplus on
/* Overlay 056 script event dispatcher: switches on eventId to set up the puzzle scene
 * (cases 0/1/5/135/139), spawn the target sprites through g_script_sprite_manager
 * (script_sprite_add) and queue follow-up cues on g_script_event_queue
 * (schedule_script_event), then always ticks the shared script list with user_map_apply_floor_events.
 * Cases 137 and 138 execute identical code (both queue cue 136 with value 250) and
 * are kept as separate labels only because the original jump table has one entry each;
 * case 142 has the same epilogue-only execution as the dispatcher's default path. */
extern "C" void ov056_event_dispatch(void *context, s32 eventId)
{
    void script_show_team_won_message(void);
    void user_map_apply_floor_events(void *, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    s32 manual_completion_objective_descriptor(s32, s32);
    void scripting_macros_set_squad_group_order_flags(s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    void scripting_macros_set_ai_request_count(s32, s32);
    void scripting_macros_set_ai_request_count_direct(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags_alt(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags(s32, s32);
    void mission_base_setup_ai_group(s32, s32);
    void spawn_puzzle_targets(s32);
    void script_enemy_teams(s32, s32);
    void script_sprite_add(void *, s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    s32 get_sprite_state(void *, s32);
    void remove_sprite(void *, s32);
    void kill_marked_timer_event_queue(s32);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    s32 position[2];
    void *spriteManager;

    switch (eventId) {
    case 0:
        scripting_macros_set_team_dir_effect_value(0, 1500);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(134, 1525), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(135, 1525, 4), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(139, 1525, 6), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(141, 0, 11, 20), 1);
        schedule_script_event(g_script_event_queue, 133, 2000, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 140, 60000, 0, 0, 0);
        break;
    case 133:
        make_board_pos(position, 0, 0);
        show_message(1525, position, 4000);
        break;
    case 140:
        if (get_sprite_state(g_script_sprite_manager, 141) == 0) {
            ((Ov056Object *)context)->action(2);
        }
        break;
    case 141:
        kill_marked_timer_event_queue(12);
        break;
    case 135:
        scripting_macros_set_team_dir_effect_value(1, 10000);
        mission_base_setup_ai_group(1, 20);
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_squad_ai_setup_flags_alt(1, 1);
        scripting_macros_set_squad_ai_setup_flags(1, 0);
        scripting_macros_set_ai_request_count(1, 2);
        scripting_macros_set_ai_request_count_direct(1, 4);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(138, 1525, 9, 20), 1);
        spawn_puzzle_targets(9);
        break;
    case 5:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(137, 1525, 10, 20), 1);
        spawn_puzzle_targets(10);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(142, 0), 1);
        break;
    case 139:
        scripting_macros_set_team_dir_effect_value(2, 10000);
        mission_base_setup_ai_group(2, 20);
        scripting_macros_set_squad_group_order_flags(2, 1);
        scripting_macros_set_squad_ai_state_flag61(2, 0);
        scripting_macros_set_squad_ai_setup_flags_alt(2, 1);
        scripting_macros_set_squad_ai_setup_flags(2, 0);
        scripting_macros_set_ai_request_count(2, 0);
        scripting_macros_set_ai_request_count_direct(2, 0);
        break;
    case 137:
        schedule_script_event(g_script_event_queue, 136, 250, 0, 0, 0);
        break;
    case 138:
        schedule_script_event(g_script_event_queue, 136, 250, 0, 0, 0);
        break;
    case 136:
        if (get_sprite_state(g_script_sprite_manager, 137) != 0) {
            if (get_sprite_state(g_script_sprite_manager, 138) != 0) {
                remove_sprite(g_script_sprite_manager, 134);
                remove_sprite(g_script_sprite_manager, 142);
            }
        }
        break;
    case 142:
        script_show_team_won_message();
        break;
    }

    user_map_apply_floor_events(context, eventId);
}
#pragma cplusplus off
/* Publishes overlay 056's entry-point trampoline as the active overlay handler
 * through overlay_entry_point_set. NOTE (same execution): every other overlay's
 * register stub (ov041_register_entry_point, ov010_register_entry_point,
 * func_ov090_0216a4ec, ...) runs the same one-call sequence, each passing its own
 * overlay's entry thunk. */
void func_ov056_0216a574(void) {
    overlay_entry_point_set(&func_ov056_0216a2e0);
}
