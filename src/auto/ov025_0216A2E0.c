/* 3 functions from 0x0216A2E0 to 0x0216A6D8 (ov025), found by ds-decomp. */
/* Overlay 025 scene setup and event dispatcher: one main sprite plus a seven-way sub-sprite selection driven by a saved index. */
#include "common.h"

#pragma cplusplus on
class Ov025Object {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void setState(int);
};
#pragma cplusplus off

#pragma thumb on
/* Overlay 025 entry point: forwards the scene event to the overlay's dispatcher.
 * Same execution: ov024_0216a2e0 and the other ovNNN entry veneers are identical
 * one-call forwards to their overlay's dispatcher.
 */
void func_ov025_0216a2e0(void *scene, s32 eventId) {
    void ov025_dispatch_event(void *, s32);
    ov025_dispatch_event(scene, eventId);
}

#pragma cplusplus on
/* Handles overlay 025's scene events: initialization (0) sets up the HUD/timers and
 * reads the saved sub-sprite index at offset 352; creation (1) spawns sprites 133/134
 * with animation 2584 and sound 132; selection (133) shows the sub-sprite matching
 * that saved index; deselection (134) cancels and removes the main sprite.
 * Events 136-142 all execute the same script_show_team_won_message() teardown. The entry wrapper
 * func_ov025_0216a2e0 forwards its events here unchanged, so both run identical code.
 * Every path ends by forwarding the event to user_map_apply_floor_events.
 */
extern "C" void ov025_dispatch_event(void *self, s32 eventId) {
    void user_map_apply_floor_events(void *, s32);
    s32 protect_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 timer_objective_descriptor(s32, s32, s32);
    s32 collect_marked_items_objective_descriptor(s32, s32, s32);
    void script_set_team_state_flag_a(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_sprite_add(s32, s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(s32, s32, s32, s32, s32, s32);
    void scripting_macros_timer_mark_finished_by_event_id(s32, s32);
    void remove_sprites_by_id(s32, s32);
    void script_queue_effect_for_unrelated_team(void);
    void script_show_team_won_message(void);
    void scripting_macros_set_ai_area_target_for_slot(s32, s32);
    void scripting_macros_set_squad_group_order_flags(s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    void scripting_macros_set_ai_unit_request(s32, s32, s32, s32);
    void scripting_macros_set_squad_ai_setup_flags(s32, s32);
    void scripting_macros_set_ai_request_count_direct(s32, s32);
    u8 rng_below(s32);
    void show_message(s32, s32 *, s32);
    void make_board_pos(s32 *, s32, s32);
    extern s32 g_script_sprite_manager, g_script_event_queue;
    s32 animParams0[2], animParams1[2], animParams2[2], animParams3[2], animParams4[2], animParams5[2], animParams6[2], animParams7[2];
    s32 spriteMgr;
    switch (eventId) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        scripting_macros_set_team_dir_effect_value(0, 2000);
        scripting_macros_set_team_dir_effect_value(1, 80000);
        scripting_macros_set_team_dir_effect_value(2, 80000);
        M2C_FIELD(self, u8 *, 352) = rng_below(7);
        switch (M2C_FIELD(self, u8 *, 352)) {
        case 0:
            ((Ov025Object *)self)->setState(2);
            break;
        case 1:
            ((Ov025Object *)self)->setState(4);
            break;
        case 2:
            ((Ov025Object *)self)->setState(6);
            break;
        case 3:
            ((Ov025Object *)self)->setState(8);
            break;
        case 4:
            ((Ov025Object *)self)->setState(10);
            break;
        case 5:
            ((Ov025Object *)self)->setState(12);
            break;
        case 6:
            ((Ov025Object *)self)->setState(14);
            break;
        }
        break;
    case 1:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, protect_marked_units_objective_descriptor(134, 0, 17, 1), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, timer_objective_descriptor(133, 2584, 135), 0);
        schedule_script_event(g_script_event_queue, 135, 600000, 0, 0, 1);
        make_board_pos(animParams0, 0, 0);
        show_message(2584, animParams0, 6000);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 132:
        break;
    case 133:
        ((Ov025Object *)self)->setState(16);
        scripting_macros_set_ai_area_target_for_slot(1, 9);
        scripting_macros_set_ai_area_target_for_slot(2, 9);
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_group_order_flags(2, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_squad_ai_state_flag61(2, 0);
        scripting_macros_set_ai_unit_request(1, 2, 3, 0);
        scripting_macros_set_ai_unit_request(1, 3, 3, 0);
        scripting_macros_set_ai_unit_request(1, 4, 3, 0);
        scripting_macros_set_ai_unit_request(2, 3, 3, 0);
        scripting_macros_set_squad_ai_setup_flags(1, 0);
        scripting_macros_set_squad_ai_setup_flags(2, 0);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_squad_ai_state_flag61(2, 0);
        scripting_macros_set_ai_request_count_direct(1, 0);
        scripting_macros_set_ai_request_count_direct(2, 0);
        switch (M2C_FIELD(self, u8 *, 352)) {
        case 0:
            spriteMgr = g_script_sprite_manager;
            script_sprite_add(spriteMgr, collect_marked_items_objective_descriptor(136, 2587, 10), 0);
            make_board_pos(animParams1, 0, 0);
            show_message(2587, animParams1, 4000);
            break;
        case 1:
            spriteMgr = g_script_sprite_manager;
            script_sprite_add(spriteMgr, collect_marked_items_objective_descriptor(137, 2587, 11), 0);
            make_board_pos(animParams2, 0, 0);
            show_message(2587, animParams2, 4000);
            break;
        case 2:
            spriteMgr = g_script_sprite_manager;
            script_sprite_add(spriteMgr, collect_marked_items_objective_descriptor(138, 2587, 12), 0);
            make_board_pos(animParams3, 0, 0);
            show_message(2587, animParams3, 4000);
            break;
        case 3:
            spriteMgr = g_script_sprite_manager;
            script_sprite_add(spriteMgr, collect_marked_items_objective_descriptor(139, 2587, 13), 0);
            make_board_pos(animParams4, 0, 0);
            show_message(2587, animParams4, 4000);
            break;
        case 4:
            spriteMgr = g_script_sprite_manager;
            script_sprite_add(spriteMgr, collect_marked_items_objective_descriptor(140, 2587, 14), 0);
            make_board_pos(animParams5, 0, 0);
            show_message(2587, animParams5, 4000);
            break;
        case 5:
            spriteMgr = g_script_sprite_manager;
            script_sprite_add(spriteMgr, collect_marked_items_objective_descriptor(141, 2587, 15), 0);
            make_board_pos(animParams6, 0, 0);
            show_message(2587, animParams6, 4000);
            break;
        case 6:
            spriteMgr = g_script_sprite_manager;
            script_sprite_add(spriteMgr, collect_marked_items_objective_descriptor(142, 2587, 16), 0);
            make_board_pos(animParams7, 0, 0);
            show_message(2587, animParams7, 4000);
            break;
        }
        break;
    case 134:
        scripting_macros_timer_mark_finished_by_event_id(g_script_event_queue, 135);
        remove_sprites_by_id(g_script_sprite_manager, 133);
        script_queue_effect_for_unrelated_team();
        break;
    case 136:
        script_show_team_won_message();
        break;
    case 137:
        script_show_team_won_message();
        break;
    case 138:
        script_show_team_won_message();
        break;
    case 139:
        script_show_team_won_message();
        break;
    case 140:
        script_show_team_won_message();
        break;
    case 141:
        script_show_team_won_message();
        break;
    case 142:
        script_show_team_won_message();
        break;
    }
    user_map_apply_floor_events(self, eventId);
}
#pragma cplusplus off
/* Installs overlay 025's event-dispatch thunk as the active overlay entry point via
 * overlay_entry_point_set. NOTE (same execution): the other ovNNN register veneers —
 * ov012_register_entry_point, ov006_overlay_register, func_ov090_0216a4ec and the rest —
 * run the same one-call sequence, each passing its own overlay's dispatch thunk.
 */
void func_ov025_0216a6c8(void) {
    overlay_entry_point_set(&func_ov025_0216a2e0);
}
