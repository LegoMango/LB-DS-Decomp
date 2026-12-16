/* 3 functions from 0x0216A2E0 to 0x0216A5DC (ov075), found by ds-decomp. */
/* Overlay 075 event dispatcher: drives a staged minigame with sprite sets in
   g_script_sprite_manager, effects in g_script_event_queue, and owner callbacks via method(). */
#include "common.h"

/* rename_symbol is blocked by a stale DB entry, so expose the intended names of
   overlay 075's entry-point trampoline and event dispatcher as macros (no effect
   on generated code). */
#define ov075_entry_point func_ov075_0216a2e0
#define ov075_event_dispatch func_ov075_0216a2e8

void func_ov075_0216a2e8(void **, s32);
#pragma cplusplus on
class Ov075Virtual {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void method(s32);
};
#pragma cplusplus off

#pragma thumb on
/* Overlay 075's entry-point trampoline (ov075_entry_point): passes the owner
 * context and event id straight to the overlay's event dispatcher,
 * ov075_event_dispatch.
 * NOTE (same execution): every overlay entry veneer forwards its arguments the
 * same way; only the dispatcher it calls differs. */
void func_ov075_0216a2e0(void **context, s32 eventId) {
    void ov075_event_dispatch(void **, s32);
    ov075_event_dispatch(context, eventId);
}

#pragma cplusplus on
/* Overlay 075's scripted-encounter event dispatcher: case 0 starts the timers and
 * links panels 1/2; case 1 builds the scene (sprites 132/142-144, puzzle targets and
 * HUD/panel settings) and schedules event 133; case 133 shows message 2103 and
 * schedules event 134; cases 142/143/135/139 forward to the owner's virtual method;
 * cases 134/138 advance only once sprite 144 is gone; cases 7/9/11/13 spawn the
 * remaining target sprites; case 132 cleans up; cases 137/141 re-schedule event 134.
 * It always ticks the shared script list with user_map_apply_floor_events last.
 *
 * Same execution as the sibling overlay dispatchers (e.g. ov000_event_dispatch and
 * the ov051/ov058 dispatchers): the same switch-and-tick shape with a different
 * event set. Within this function, cases 142/143/135/139 share the same
 * forward-to-method execution (different method slot), cases 7/11 and 9/13 share
 * the same spawn execution, and cases 134/138 share the same
 * check-sprite-144-then-forward execution. The entry trampoline and the
 * overlay_entry_point_set registration wrapper also share their execution with every overlay. */
extern "C" void func_ov075_0216a2e8(void **context, s32 eventId) {
    M2C_UNK user_map_apply_floor_events(void **, s32);
    s32 destroy_marked_units_objective_descriptor(M2C_UNK, s32, M2C_UNK, M2C_UNK);
    s32 trigger_area_objective_descriptor(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_squad_group_order_flags(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_squad_ai_state_flag61(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_ai_request_count(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_ai_request_count_direct(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_squad_ai_setup_flags_alt(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_squad_ai_setup_flags(M2C_UNK, M2C_UNK);
    M2C_UNK spawn_puzzle_targets(M2C_UNK);
    M2C_UNK script_show_team_won_message();
    M2C_UNK script_enemy_teams(M2C_UNK, M2C_UNK);
    M2C_UNK script_sprite_add(s32, s32, M2C_UNK);
    s32 get_sprite_state(s32, M2C_UNK);
    M2C_UNK scripting_macros_set_team_dir_effect_value(M2C_UNK, s32);
    M2C_UNK schedule_script_event(s32, M2C_UNK, s32, s32, s32, s32);
    M2C_UNK show_message(s32, M2C_UNK *, M2C_UNK);
    M2C_UNK make_board_pos(M2C_UNK *, M2C_UNK, M2C_UNK);
    extern s32 g_script_sprite_manager;
    extern s32 g_script_event_queue;
    s32 spriteManager;
    M2C_UNK messageArgs[2];
    switch (eventId) {
    case 0:
        scripting_macros_set_team_dir_effect_value(0, 2500);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(132, 2103, 9, 20), 0);
        spawn_puzzle_targets(9);
        scripting_macros_set_team_dir_effect_value(1, 5000);
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_squad_ai_setup_flags_alt(1, 1);
        scripting_macros_set_squad_ai_setup_flags(1, 1);
        scripting_macros_set_ai_request_count(1, 2);
        scripting_macros_set_ai_request_count_direct(1, 4);
        scripting_macros_set_team_dir_effect_value(2, 5000);
        scripting_macros_set_squad_group_order_flags(2, 1);
        scripting_macros_set_squad_ai_state_flag61(2, 0);
        scripting_macros_set_squad_ai_setup_flags_alt(2, 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(144, 0, 18), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(142, 0, 14), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(143, 0, 16), 1);
        schedule_script_event(g_script_event_queue, 133, 2000, 0, 0, 0);
        break;
    case 133:
        make_board_pos(messageArgs, 0, 0);
        show_message(2103, messageArgs, 4000);
        schedule_script_event(g_script_event_queue, 134, 300000, 0, 0, 0);
        break;
    case 132:
        script_show_team_won_message();
        break;
    case 142:
        ((Ov075Virtual *)context)->method(2);
        break;
    case 143:
        ((Ov075Virtual *)context)->method(4);
        break;
    case 134:
        if (get_sprite_state(g_script_sprite_manager, 144) == 0)
            ((Ov075Virtual *)context)->method(6);
        break;
    case 7:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(135, 0, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(136, 0, 10, 20), 1);
        break;
    case 135:
        ((Ov075Virtual *)context)->method(8);
        break;
    case 9:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(137, 0, 12, 20), 1);
        break;
    case 137:
        schedule_script_event(g_script_event_queue, 138, 300000, 0, 0, 0);
        break;
    case 138:
        if (get_sprite_state(g_script_sprite_manager, 144) == 0)
            ((Ov075Virtual *)context)->method(10);
        break;
    case 11:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(139, 0, 22), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(140, 0, 11, 20), 1);
        break;
    case 139:
        ((Ov075Virtual *)context)->method(12);
        break;
    case 13:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(141, 0, 13, 20), 1);
        break;
    case 141:
        schedule_script_event(g_script_event_queue, 134, 180000, 0, 0, 0);
        break;
    }
    user_map_apply_floor_events(context, eventId);
}
#pragma cplusplus off
/* Likely name: overlay_register
 * Registers the overlay entry point with overlay_entry_point_set. */
void func_ov075_0216a5cc(void) {
    /* Install overlay 075's entry-point trampoline as the active overlay entry
       point through overlay_entry_point_set, so overlay events are routed into
       this overlay. Intended name: ov075_register_entry_point.
       NOTE (same execution): every other overlay's register stub (e.g.
       ov010_register_entry_point, ov006_overlay_register) runs this same one-call
       sequence, each passing its own entry-point thunk. */
    overlay_entry_point_set(&ov075_entry_point);
}
