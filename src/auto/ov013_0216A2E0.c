/* 3 functions from 0x0216A2E0 to 0x0216A624 (ov013), found by ds-decomp. */
/* Overlay 013 scene setup and event dispatcher: sprite creation, UI panel configuration and chained animation/sound cues. */
#include "common.h"

#pragma cplusplus on
class Ov013Virtual {
public:
    virtual void animBuf0();
    virtual void animBuf1();
    virtual void c();
    virtual void d();
    virtual void e();
    virtual void f();
    virtual void g();
    virtual void method(int);
};
#pragma cplusplus off

#pragma thumb on
/* Overlay 013 entry point: tail-calls the overlay's event dispatcher.
 * NOTE (same execution): every overlay entry veneer is the same two
 * instructions, loading its dispatcher's address and branching to it. */
/* Source alias: the build keeps the original symbol name. */
#define ov013_entry_point func_ov013_0216a2e0
void ov013_entry_point(void) {
    void ov013_event_dispatch(void **, s32);
    ((void (*)())ov013_event_dispatch)();
}

#pragma cplusplus on
/* Overlay 013's scripted-encounter event dispatcher: switches on eventId to set up
 * HUD/panels in case 0, build the scene with sprites 133-136 and timed cues in case 1,
 * play animation 2787 in case 132, spawn sprites 145/146 and play animation 2796 in
 * case 133, hide the sprite in case 135, advance the callback state through virtual
 * method slots in cases 137/138/139/144, configure panels in case 3, and tear down
 * once sprites 145 and 146 are gone in case 147; then always ticks the shared script
 * list with user_map_apply_floor_events.  Cases 145 and 146 have the same execution (both schedule
 * event 147 after 100 ms), and every "spriteManager = g_script_sprite_manager;
 * script_sprite_add(...)" block shares the same build-and-submit execution.
 */
extern "C" void ov013_event_dispatch(void *context, s32 eventId) {
    void user_map_apply_floor_events(void *, s32);
    s32 destroy_marked_units_objective_descriptor(M2C_UNK, s32, M2C_UNK, M2C_UNK);
    s32 protect_marked_units_objective_descriptor(M2C_UNK, s32, M2C_UNK, M2C_UNK);
    s32 timer_objective_descriptor(M2C_UNK, s32, M2C_UNK);
    M2C_UNK scripting_macros_set_ai_area_target_for_slot(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_ai_area_target_for_slot_alt(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_squad_group_order_flags(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_squad_ai_state_flag61(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_ai_request_count(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_ai_request_count_direct(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_squad_ai_setup_flags_alt(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_squad_ai_setup_flags(M2C_UNK, M2C_UNK);
    M2C_UNK mission_base_setup_ai_group(M2C_UNK, M2C_UNK);
    M2C_UNK spawn_puzzle_targets(M2C_UNK);
    M2C_UNK script_set_team_state_flag_a(M2C_UNK, M2C_UNK);
    M2C_UNK script_enemy_teams(M2C_UNK, M2C_UNK);
    M2C_UNK script_sprite_add(s32, s32, M2C_UNK);
    M2C_UNK scripting_macros_set_team_dir_effect_value(M2C_UNK, s32);
    M2C_UNK schedule_script_event(s32, M2C_UNK, s32, s32, s32, s32);
    M2C_UNK show_message(s32, M2C_UNK *, M2C_UNK);
    M2C_UNK make_board_pos(M2C_UNK *, M2C_UNK, M2C_UNK);
    extern s32 g_script_sprite_manager;
    extern s32 g_script_event_queue;
    M2C_UNK animArgs0[2], animArgs1[2];
    register s32 spriteManager;
    void script_queue_effect_for_unrelated_team(void);
    void script_show_team_won_message(void);
    s32 get_sprite_state(s32, s32);
    switch (eventId) {
    case 0:
        scripting_macros_set_team_dir_effect_value(0, 2500);
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_squad_group_order_flags(1, 0);
        script_enemy_teams(0, 2);
        script_enemy_teams(2, 0);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, protect_marked_units_objective_descriptor(135, 1321, 9, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, timer_objective_descriptor(133, 2787, 134), 0);
        schedule_script_event(g_script_event_queue, 134, 600000, 0, 0, 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(136, 1390, 13, 20), 1);
        schedule_script_event(g_script_event_queue, 137, 90000, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 138, 120000, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 139, 240000, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 137, 330000, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 139, 330000, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 137, 480000, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 138, 480000, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 132, 2000, 0, 0, 0);
        break;
    case 132:
        make_board_pos(animArgs0, 0, 0);
        show_message(2787, animArgs0, 4000);
        break;
    case 133:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(145, 2790, 14, 20), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(146, 2793, 15, 20), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(135, 1321, 9, 20), 1);
        ((Ov013Virtual *)context)->method(2);
        make_board_pos(animArgs1, 0, 0);
        show_message(2796, animArgs1, 4000);
        break;
    case 135:
        script_queue_effect_for_unrelated_team();
        break;
    case 137:
        ((Ov013Virtual *)context)->method(4);
        break;
    case 138:
        ((Ov013Virtual *)context)->method(6);
        break;
    case 139:
        ((Ov013Virtual *)context)->method(8);
        break;
    case 144:
        ((Ov013Virtual *)context)->method(2);
        break;
    case 3:
        spawn_puzzle_targets(14);
        spawn_puzzle_targets(15);
        scripting_macros_set_team_dir_effect_value(1, 5000);
        mission_base_setup_ai_group(1, 20);
        scripting_macros_set_ai_area_target_for_slot(1, 16);
        scripting_macros_set_ai_area_target_for_slot_alt(1, 17);
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 1);
        scripting_macros_set_squad_ai_setup_flags_alt(1, 1);
        scripting_macros_set_squad_ai_setup_flags(1, 0);
        scripting_macros_set_ai_request_count_direct(1, 4);
        scripting_macros_set_ai_request_count(1, 2);
        break;
    case 146:
        schedule_script_event(g_script_event_queue, 147, 100, 0, 0, 0);
        break;
    case 145:
        schedule_script_event(g_script_event_queue, 147, 100, 0, 0, 0);
        break;
    case 147:
        if (get_sprite_state(g_script_sprite_manager, 146) && get_sprite_state(g_script_sprite_manager, 145))
            script_show_team_won_message();
        break;
    }
    user_map_apply_floor_events(context, eventId);
}
#pragma cplusplus off
/* Installs overlay 013's event-dispatch thunk as the active overlay entry point via
 * overlay_entry_point_set. NOTE (same execution): the other ovNNN register veneers —
 * ov012_register_entry_point, ov006_overlay_register, func_ov090_0216a4ec and the rest —
 * run the same one-call sequence, each passing its own overlay's dispatch thunk.
 */
void func_ov013_0216a614(void) {
    overlay_entry_point_set(&ov013_entry_point);
}
