/* 3 functions from 0x0216A2E0 to 0x0216A4CC (ov059), found by ds-decomp. */
/* Overlay 059 scene setup and event dispatcher: a four-sub-sprite selection grid with UI panel feedback. */
#include "common.h"

extern void ov059_event_dispatch(void *, s32);

/* Readable aliases (rename_symbol is blocked by a stale DB entry): */
#define ov059_overlay_register func_ov059_0216a4bc
#define ov059_entry_point func_ov059_0216a2e0

#pragma thumb on
/* Overlay 059 entry point: forwards map events to ov059_event_dispatch.
 * Same execution as every other overlay entry thunk: a single tail call
 * into that overlay's event dispatcher with the owner and event id. */
void func_ov059_0216a2e0(void *owner, s32 eventId) {
    ov059_event_dispatch(owner, eventId);
}

void user_map_apply_floor_events(void *,s32);
void script_sprite_add(s32,s32,s32);
#pragma thumb on
#pragma cplusplus on
/* Overlay 059's scripted puzzle event dispatcher: case 0 sets up the HUD and
 * panels 0-1; case 1 spawns the four selection sprites (134-137), sprites 139
 * and 138, the puzzle targets and sound cue 133; case 133 plays animation
 * 1494; case 134 tears the scene down; case 137 advances the owner's virtual
 * method; case 138 hides UI 14; case 139 configures panel 1 and advances the
 * owner again. Cases 3/135/136 are idle no-ops.
 *
 * Same execution as the other overlay dispatchers (ov000_event_dispatch,
 * ov007_event_dispatch, ov051_event_dispatch, ...): every path ends by
 * forwarding the event to user_map_apply_floor_events. Within this switch cases 3/135/136
 * share the same empty execution, and the six sprite adds in case 1 share the
 * same add-to-manager execution, differing only in sprite id and slot.
 */
extern "C" void ov059_event_dispatch(void *owner, s32 eventId) {
    struct Ov059Virtual {
        virtual void slot0(void);
        virtual void slot1(void);
        virtual void slot2(void);
        virtual void slot3(void);
        virtual void slot4(void);
        virtual void slot5(void);
        virtual void slot6(void);
        virtual void method(s32);
    };
    void user_map_apply_floor_events(void *, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    void scripting_macros_set_squad_group_order_flags(s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    void scripting_macros_set_ai_request_count(s32, s32);
    void scripting_macros_set_ai_request_count_direct(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags_alt(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags(s32, s32);
    void mission_base_setup_ai_group(s32, s32);
    void field_view_marker_effects_create_for_slot(s32, s32);
    void spawn_puzzle_targets(s32);
    void script_show_team_won_message(void);
    void script_set_team_state_flag_a(s32, s32);
    void script_set_team_state_flag_b(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_sprite_add(s32, s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void kill_marked_timer_event_queue(s32);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    u8 boardPos[8];
    void *spriteManager;

    switch (eventId) {
    case 3:
        break;
    case 135:
    case 136:
        break;
    case 0:
        scripting_macros_set_team_dir_effect_value(0, 1500);
        scripting_macros_set_team_dir_effect_value(1, 350);
        script_enemy_teams(0, 2);
        script_enemy_teams(1, 2);
        script_set_team_state_flag_a(1, 1);
        script_set_team_state_flag_a(2, 1);
        script_set_team_state_flag_b(2, 0);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add((s32)spriteManager, destroy_marked_units_objective_descriptor(134, 1494, 9, 20), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add((s32)spriteManager, destroy_marked_units_objective_descriptor(135, 1494, 10, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add((s32)spriteManager, destroy_marked_units_objective_descriptor(136, 1494, 11, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add((s32)spriteManager, destroy_marked_units_objective_descriptor(137, 1494, 12, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add((s32)spriteManager, trigger_area_objective_descriptor(139, 1494, 6), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add((s32)spriteManager, destroy_marked_units_objective_descriptor(138, 0, 15, 20), 1);
        spawn_puzzle_targets(9);
        field_view_marker_effects_create_for_slot(13, 2);
        schedule_script_event(g_script_event_queue, 133, 2000, 0, 0, 0);
        break;
    case 133:
        make_board_pos(boardPos, 0, 0);
        show_message(1494, boardPos, 4000);
        break;
    case 134:
        script_show_team_won_message();
        break;
    case 137:
        ((Ov059Virtual *)owner)->method(2);
        break;
    case 138:
        kill_marked_timer_event_queue(14);
        break;
    case 139:
        mission_base_setup_ai_group(1, 20);
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_squad_ai_setup_flags_alt(1, 1);
        scripting_macros_set_squad_ai_setup_flags(1, 0);
        scripting_macros_set_ai_request_count(1, 1);
        scripting_macros_set_ai_request_count_direct(1, 2);
        ((Ov059Virtual *)owner)->method(4);
        break;
    }
    user_map_apply_floor_events(owner, eventId);
}
#pragma cplusplus off
/* Installs overlay 059's entry-point thunk as the active overlay entry point via
 * overlay_entry_point_set, so overlay events are routed to ov059_event_dispatch.
 * Intended readable name: ov059_overlay_register (rename_symbol is blocked by a
 * stale DB entry). NOTE (same execution): every other ovNNN register veneer —
 * ov006_overlay_register, ov007_register_entry_point, ov010_register_entry_point,
 * func_ov088_0216a494, func_ov089_0216a484, func_ov090_0216a4ec and the rest —
 * runs the same one-call overlay_entry_point_set, each passing its own overlay's
 * entry thunk. */
void func_ov059_0216a4bc(void) {
    overlay_entry_point_set(&ov059_entry_point);
}
