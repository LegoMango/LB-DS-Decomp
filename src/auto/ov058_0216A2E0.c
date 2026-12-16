/* 3 functions from 0x0216A2E0 to 0x0216A52C (ov058), found by ds-decomp. */
/* Overlay 058 scene setup and event dispatcher: a five-sprite sequence with conditional sub-sprite callbacks and timed animations. */
#include "common.h"

/* Readability aliases: rename_symbol is currently blocked project-wide by a stale
 * DB entry, so expose the game's intended names as macros until it is unblocked. */
#define ov058_register_entry_point func_ov058_0216a51c
#define ov058_overlay_entry func_ov058_0216a2e0

#pragma cplusplus on
class Ov058Virtual {
public:
    virtual void a();
    virtual void b();
    virtual void c();
    virtual void d();
    virtual void e();
    virtual void f();
    virtual void g();
    virtual void method(int);
};
#pragma cplusplus off
#pragma thumb on
/* Overlay 058 entry point: invokes the overlay's event dispatcher.
 * Same execution as the other ovNNN entry veneers that tail-call their dispatcher. */
void func_ov058_0216a2e0(void) {
    void ov058_event_dispatch(M2C_UNK context, s32 eventId);
    ((void (*)())ov058_event_dispatch)();
}

#pragma cplusplus on
/* Overlay 058's scripted-encounter event dispatcher. Case 0 sets up the HUD and
 * panels 0-2; case 1 spawns the five sprites and queues sound cue 133; case 133
 * plays animation 1475; cases 139/140/141 advance the callback state when
 * sub-sprite 138 is gone; cases 134/135 spawn the puzzle sprites and show their
 * messages; case 137 tears the scene down. Every path forwards to user_map_apply_floor_events.
 * Same execution as the sibling overlay dispatchers ov000_event_dispatch,
 * ov007_event_dispatch, ov051_event_dispatch and ov063_event_dispatch. */
extern "C" void ov058_event_dispatch(M2C_UNK context, s32 eventId) {
    M2C_UNK user_map_apply_floor_events(M2C_UNK, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    M2C_UNK script_set_team_state_flag_a(s32, s32);
    M2C_UNK script_set_team_state_flag_b(s32, s32);
    M2C_UNK script_enemy_teams(s32, s32);
    M2C_UNK script_sprite_add(s32, s32, s32);
    M2C_UNK scripting_macros_set_team_dir_effect_value(s32, s32);
    M2C_UNK schedule_script_event(M2C_UNK, s32, s32, s32, s32, s32);
    M2C_UNK show_message(s32, M2C_UNK *, s32);
    M2C_UNK make_board_pos(M2C_UNK *, s32, s32);
    M2C_UNK get_sprite_state(M2C_UNK, s32);
    M2C_UNK spawn_puzzle_targets(s32);
    M2C_UNK clear_puzzle_targets(s32);
    M2C_UNK field_view_marker_effects_create_for_slot(s32, s32);
    M2C_UNK script_show_team_won_message(void);
    extern s32 g_script_sprite_manager;
    extern s32 g_script_event_queue;
    u8 messagePos0[8], messagePos1[8], messagePos2[8];
    s32 spriteManager1, spriteManager2, spriteManager3, spriteManager4, spriteManager5;
    switch (eventId) {
    case 0:
        scripting_macros_set_team_dir_effect_value(0, 2500);
        script_enemy_teams(0, 2);
        script_enemy_teams(2, 0);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        script_set_team_state_flag_a(1, 1);
        script_set_team_state_flag_a(2, 1);
        script_set_team_state_flag_b(2, 0);
        break;
    case 1:
        spriteManager1 = g_script_sprite_manager;
        script_sprite_add(spriteManager1, trigger_area_objective_descriptor(134, 1475, 14), 0);
        spriteManager2 = g_script_sprite_manager;
        script_sprite_add(spriteManager2, destroy_marked_units_objective_descriptor(139, 0, 11, 20), 1);
        spriteManager3 = g_script_sprite_manager;
        script_sprite_add(spriteManager3, destroy_marked_units_objective_descriptor(140, 0, 12, 20), 1);
        spriteManager4 = g_script_sprite_manager;
        script_sprite_add(spriteManager4, destroy_marked_units_objective_descriptor(141, 0, 13, 20), 1);
        spriteManager5 = g_script_sprite_manager;
        script_sprite_add(spriteManager5, destroy_marked_units_objective_descriptor(138, 0, 10, 20), 1);
        schedule_script_event(g_script_event_queue, 133, 2000, 0, 0, 0);
        break;
    case 133:
        make_board_pos((M2C_UNK *)messagePos0, 0, 0);
        show_message(1475, (M2C_UNK *)messagePos0, 4000);
        break;
    case 139:
        if (!get_sprite_state(g_script_sprite_manager, 138))
            ((Ov058Virtual *)context)->method(4);
        break;
    case 140:
        if (!get_sprite_state(g_script_sprite_manager, 138))
            ((Ov058Virtual *)context)->method(6);
        break;
    case 141:
        if (!get_sprite_state(g_script_sprite_manager, 138))
            ((Ov058Virtual *)context)->method(8);
        break;
    case 134:
        spriteManager1 = g_script_sprite_manager;
        script_sprite_add(spriteManager1, trigger_area_objective_descriptor(135, 1478, 12), 0);
        make_board_pos((M2C_UNK *)messagePos1, 0, 0);
        show_message(1478, (M2C_UNK *)messagePos1, 4000);
        spawn_puzzle_targets(14);
        break;
    case 135:
        spriteManager1 = g_script_sprite_manager;
        script_sprite_add(spriteManager1, trigger_area_objective_descriptor(137, 1484, 10), 0);
        clear_puzzle_targets(14);
        field_view_marker_effects_create_for_slot(9, 6);
        spawn_puzzle_targets(9);
        ((Ov058Virtual *)context)->method(2);
        make_board_pos((M2C_UNK *)messagePos2, 0, 0);
        show_message(1484, (M2C_UNK *)messagePos2, 4000);
        break;
    case 137:
        clear_puzzle_targets(9);
        script_show_team_won_message();
        break;
    case 136:
        break;
    case 138:
        break;
    default:
        break;
    }
    user_map_apply_floor_events(context, eventId);
}
#pragma cplusplus off
/* Installs overlay 058's entry-point thunk as the active overlay entry point via
 * overlay_entry_point_set. NOTE (same execution): every other ovNNN register veneer
 * (ov006_overlay_register, ov007_register_entry_point, ov012_register_entry_point,
 * func_ov090_0216a4ec, ...) runs the same one-call sequence, each passing its own
 * overlay's dispatch thunk. Intended name: ov058_register_entry_point. */
void func_ov058_0216a51c(void) {
    overlay_entry_point_set(&ov058_overlay_entry);
}
