/* 3 functions from 0x0216A2E0 to 0x0216A4B4 (ov026), found by ds-decomp. */
/* Overlay 026 scene setup and event dispatcher: configures the UI panels and drives a short sprite animation chain. */
#include "common.h"


extern void ov026_event_dispatch(void *, s32);

#define ov026_entry_point func_ov026_0216a2e0

#pragma thumb on
/* Overlay 026's entry-point trampoline: forwards each event to
 * ov026_event_dispatch, keeping the owner and event id.
 * Same execution in every overlay: the ovNNN entry trampoline just tail-calls
 * its own ovNNN_event_dispatch (e.g. ov001_entry_point, ov010_entry_point). */
void func_ov026_0216a2e0(void *owner, s32 eventId) {
    ov026_event_dispatch(owner, eventId);
}

#pragma cplusplus on
/* Drives overlay 026's sprite puzzle scene: case 0 sets up the HUD and panels,
 * case 1 spawns the two scene sprites and puzzle targets, shows their message
 * and schedules the follow-up event; case 132 is idle; case 133 hides the
 * targets, advances the owner through its virtual slot 7 and spawns the closing
 * sprite; case 135 shows the final message and case 134 tears the scene down.
 * Same execution as ov024_event_dispatch, ov077_event_dispatch and the other
 * ovNNN_event_dispatch siblings: only the case bodies differ. */
extern "C" void ov026_event_dispatch(void *owner, s32 eventId) {
    struct Ov026Class {
        virtual void v0(void);
        virtual void v1(void);
        virtual void v2(void);
        virtual void v3(void);
        virtual void v4(void);
        virtual void v5(void);
        virtual void v6(void);
        virtual void v7(s32);
    };
    void user_map_apply_floor_events(void *, s32);
    s32 create_units_objective_descriptor(s32, s32, s32, s32, s32, s32);
    s32 collect_marked_items_objective_descriptor(s32, s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    void scripting_macros_set_ai_area_target_for_slot_alt(s32, s32);
    void scripting_macros_set_squad_group_order_flags(s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    void scripting_macros_set_ai_unit_request(s32, s32, s32, s32);
    void scripting_macros_set_ai_request_count(s32, s32);
    void scripting_macros_set_ai_request_count_direct(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags(s32, s32);
    void spawn_puzzle_targets(s32);
    void clear_puzzle_targets(s32);
    void script_show_team_won_message(void);
    void script_set_team_state_flag_a(s32, s32);
    void script_set_team_state_flag_b(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_sprite_add(s32, s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    u8 boardPos[24];
    void *spriteManager;
    switch (eventId) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        script_enemy_teams(0, 2);
        script_enemy_teams(2, 0);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        script_set_team_state_flag_b(2, 0);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        scripting_macros_set_team_dir_effect_value(1, 10000);
        scripting_macros_set_ai_area_target_for_slot_alt(1, 11);
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_setup_flags(1, 0);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_ai_request_count(1, 1);
        scripting_macros_set_ai_request_count_direct(1, 1);
        scripting_macros_set_ai_unit_request(1, 2, 2, 0);
        scripting_macros_set_ai_unit_request(1, 3, 2, 0);
        scripting_macros_set_ai_unit_request(1, 4, 1, 0);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add((s32)spriteManager, create_units_objective_descriptor(133, 2426, 0, 17, 1, 0), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add((s32)spriteManager, trigger_area_objective_descriptor(135, 0, 6), 1);
        spawn_puzzle_targets(10);
        make_board_pos(boardPos + 16, 0, 0);
        show_message(2426, boardPos + 16, 6000);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 132:
        break;
    case 133:
        clear_puzzle_targets(10);
        ((Ov026Class *)owner)->v7(2);
        spriteManager = g_script_sprite_manager;
        script_sprite_add((s32)spriteManager, collect_marked_items_objective_descriptor(134, 2413, 9), 0);
        make_board_pos(boardPos + 8, 0, 0);
        show_message(2413, boardPos + 8, 4000);
        break;
    case 135:
        make_board_pos(boardPos, 0, 0);
        show_message(2432, boardPos, 4000);
        break;
    case 134:
        script_show_team_won_message();
        break;
    }
    user_map_apply_floor_events(owner, eventId);
}
#pragma cplusplus off
/* Installs overlay 026's event-dispatch thunk as the active overlay entry point via
 * overlay_entry_point_set, so overlay events reach ov026_event_dispatch.
 * NOTE (same execution): every ovNNN register veneer — e.g. ov010_register_entry_point,
 * ov011_register_entry_point and func_ov090_0216a4ec — runs this same one-call
 * overlay_entry_point_set sequence, each passing its own overlay's entry thunk. */
void func_ov026_0216a4a4(void) {
    overlay_entry_point_set(&ov026_entry_point);
}
