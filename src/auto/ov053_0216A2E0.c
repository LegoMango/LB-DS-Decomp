/* 3 functions from 0x0216A2E0 to 0x0216A528 (ov053), found by ds-decomp. */
/* Overlay 053 scene setup and event dispatcher: a multi-sprite selection screen with UI panel feedback. */
#include "common.h"

#pragma cplusplus on
class Ov053Virtual {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void method(int);
};
#pragma cplusplus off

#pragma thumb on
/* Intended name: ov053_overlay_entry. Overlay 053 entry trampoline: forwards
 * every overlay event to ov053_event_dispatch, the overlay's event handler.
 * NOTE (same execution): every ovNNN overlay entry is this same one-call Thumb
 * veneer; only the target handler differs. */
void func_ov053_0216a2e0(void) {
    void ov053_event_dispatch(void *, s32);
    ((void (*)(void))ov053_event_dispatch)();
}

#pragma cplusplus on
/* Overlay 053's scripted multi-sprite selection event dispatcher. Event 0 sets up
 * the HUD and panels 0-2; event 1 builds the scene (sprites 133-139, their puzzle
 * targets and sound cue 140); event 137 configures UI panel 1; event 140 shows
 * animation 1518; 133/134 advance the callback once their paired sub-sprite is
 * gone, 135 advances it directly and 136 tears the scene down. Every path ends
 * by forwarding the event to user_map_apply_floor_events.
 *
 * Same execution as the sibling overlay event dispatchers (ov000_event_dispatch,
 * ov007_event_dispatch, ov051_event_dispatch, ...): each runs the same kind of
 * switch with a different event set, so they are not byte-identical. Within this
 * switch the seven "spriteManager = g_script_sprite_manager; script_sprite_add(...)"
 * blocks share the same build-and-submit execution (only the descriptor builder and
 * sprite id differ), cases 133/134 share the same check-then-advance execution
 * (only the id and virtual method differ), and cases 3/5/7 are identical no-ops.
 */
extern "C" void ov053_event_dispatch(void *context, s32 eventId) {
    void user_map_apply_floor_events(void *, s32);
    void scripting_macros_set_squad_group_order_flags(s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    void scripting_macros_set_ai_request_count(s32, s32);
    void scripting_macros_set_ai_request_count_direct(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags_alt(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags(s32, s32);
    void mission_base_setup_ai_group(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_set_team_state_flag_a(s32, s32);
    void script_set_team_state_flag_b(s32, s32);
    void clear_puzzle_targets(s32);
    void field_view_marker_effects_create_for_slot(s32, s32);
    void spawn_puzzle_targets(s32);
    void script_show_team_won_message(void);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    s32 get_sprite_state(s32, s32);
    void script_sprite_add(void *, s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    u8 messagePos[8];
    void *spriteManager;

    switch (eventId) {
    case 0:
        script_enemy_teams(0, 2);
        script_enemy_teams(1, 2);
        script_set_team_state_flag_a(1, 1);
        script_set_team_state_flag_a(2, 1);
        script_set_team_state_flag_b(2, 0);
        scripting_macros_set_team_dir_effect_value(0, 1500);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(136, 1518, 8), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(135, 1515, 10, 20), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(133, 1515, 11, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(134, 1515, 12, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(138, 0, 13, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(139, 0, 14, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(137, 0, 10), 1);
        field_view_marker_effects_create_for_slot(9, 6);
        spawn_puzzle_targets(9);
        schedule_script_event(g_script_event_queue, 140, 2000, 0, 0, 0);
        break;
    case 3:
    case 5:
    case 7:
        break;
    case 137:
        mission_base_setup_ai_group(1, 20);
        scripting_macros_set_team_dir_effect_value(1, 5000);
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_squad_ai_setup_flags_alt(1, 1);
        scripting_macros_set_squad_ai_setup_flags(1, 0);
        scripting_macros_set_ai_request_count(1, 1);
        scripting_macros_set_ai_request_count_direct(1, 2);
        break;
    case 140:
        make_board_pos(messagePos, 0, 0);
        show_message(1518, messagePos, 4000);
        break;
    case 133:
        if (get_sprite_state((s32)g_script_sprite_manager, 139) == 0)
            ((Ov053Virtual *)context)->method(4);
        break;
    case 134:
        if (get_sprite_state((s32)g_script_sprite_manager, 138) == 0)
            ((Ov053Virtual *)context)->method(6);
        break;
    case 135:
        ((Ov053Virtual *)context)->method(2);
        break;
    case 136:
        clear_puzzle_targets(9);
        script_show_team_won_message();
        break;
    }
    user_map_apply_floor_events(context, eventId);
}
#pragma cplusplus off
/* Readability aliases: rename_symbol is blocked in this project, so expose
   descriptive names here while keeping the original symbols for byte-exact builds. */
#define ov053_overlay_register func_ov053_0216a518
#define ov053_overlay_entry    func_ov053_0216a2e0
void func_ov053_0216a518(void) {
    /* Intended name: ov053_overlay_register. Registers overlay 053's entry
       thunk (ov053_overlay_entry) as the active overlay entry point.
       NOTE (same execution): every ovNNN overlay register stub is this same
       single call to overlay_entry_point_set; only the thunk passed differs. */
    overlay_entry_point_set(&ov053_overlay_entry);
}
