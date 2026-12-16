/* 3 functions from 0x0216A2E0 to 0x0216A83C (ov073), found by ds-decomp. */
/* Overlay 073 event dispatcher: a multi-target scene that counts resolved targets in
   g_script_sprite_manager, plays effects via g_script_event_queue, and calls setState() on the owner
   in Ov073Callback. */
#include "common.h"

/* Readability aliases (rename_symbol is blocked by a stale DB entry): the
 * intended names are ov073_overlay_register / ov073_overlay_entry. */
#define ov073_overlay_register func_ov073_0216a82c
#define ov073_overlay_entry func_ov073_0216a2e0

#pragma cplusplus on
class Ov073Callback {
public:
    virtual void method0();
    virtual void method1();
    virtual void method2();
    virtual void method3();
    virtual void method4();
    virtual void method5();
    virtual void method6();
    virtual void setState(int);
};
#pragma cplusplus off

#pragma thumb on
/* Overlay 073's entry veneer: forwards to the overlay's event dispatcher.
 * Intended function name: ov073_overlay_entry.
 * NOTE (same execution): every ovNNN entry veneer is the same 8-byte ldr/bx
 * thunk, differing only in the dispatcher it forwards to. */
void func_ov073_0216a2e0(void *context, s32 eventId) {
    void ov073_target_dispatch(void *, s32);
    ov073_target_dispatch(context, eventId);
}

#pragma cplusplus on
extern "C" void ov073_target_dispatch(void *owner, s32 event) {
    M2C_UNK user_map_apply_floor_events(void *, s32);
    M2C_UNK scripting_macros_set_squad_ai_state_flag61(M2C_UNK, M2C_UNK);
    M2C_UNK script_show_team_won_message();
    M2C_UNK script_set_team_state_flag_a(M2C_UNK, M2C_UNK);
    M2C_UNK script_enemy_teams(M2C_UNK, M2C_UNK);
    s32 get_sprite_state(s32, M2C_UNK);
    M2C_UNK remove_sprite(s32, M2C_UNK);
    M2C_UNK scripting_macros_set_team_dir_effect_value(M2C_UNK, M2C_UNK);
    M2C_UNK schedule_script_event(s32, M2C_UNK, M2C_UNK, s32, s32, s32);
    M2C_UNK show_message(s32, M2C_UNK *, M2C_UNK);
    M2C_UNK make_board_pos(M2C_UNK *, M2C_UNK, M2C_UNK);
    extern s32 g_script_sprite_manager;
    extern s32 g_script_event_queue;
    M2C_UNK textPos[2];
    s32 hitCount;
    s32 spriteManager;
    M2C_UNK manual_completion_objective_descriptor(s32, s32);
    M2C_UNK trigger_area_objective_descriptor(s32, s32, s32);
    M2C_UNK destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    M2C_UNK script_sprite_add(s32, M2C_UNK, s32);
    M2C_UNK field_view_marker_effects_create_for_slot(s32, s32);
    M2C_UNK set_slot_group_unit_factions(s32, s32);
    M2C_UNK retrieve_marked_units_objective_descriptor(s32, s32, s32, s32);
    M2C_UNK spawn_puzzle_targets(s32);
    M2C_UNK script_queue_effect_for_unrelated_team(void);
    /* Overlay 073 target-scene event dispatcher: spawns the targets and their text,
       counts which were resolved, clears them and notifies the owner. Events 3, 5 and
       7 have identical execution (same spawn sequence); events 140 and 141 also have
       identical execution (both just call script_queue_effect_for_unrelated_team). */
    switch (event) {
    case 0:
            script_set_team_state_flag_a(1, 1);
            scripting_macros_set_team_dir_effect_value(0, 2000);
            scripting_macros_set_squad_ai_state_flag61(1, 0);
            scripting_macros_set_squad_ai_state_flag61(2, 0);
            script_enemy_teams(0, 2);
            script_enemy_teams(1, 2);
            script_enemy_teams(2, 1);
            script_enemy_teams(2, 0);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(134, 1933), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(137, 0, 16), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(138, 0, 18), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(139, 0, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(142, 0), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(143, 0), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(144, 0), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(145, 0), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(146, 0), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(147, 0), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(141, 0, 9, 20), 1);
        field_view_marker_effects_create_for_slot(11,2);
        field_view_marker_effects_create_for_slot(12,2);
        field_view_marker_effects_create_for_slot(13,2);
        schedule_script_event(g_script_event_queue, 132, 2000, 0, 0, 0);
        break;
    case 132:
        make_board_pos(textPos, 0, 0);
        show_message(1933, textPos, 4000);
        break;
    case 136:
        hitCount = 0;
        if (get_sprite_state(g_script_sprite_manager, 137) != 0) hitCount += 1;
        if (get_sprite_state(g_script_sprite_manager, 138) != 0) hitCount += 1;
        if (get_sprite_state(g_script_sprite_manager, 139) != 0) hitCount += 1;
        if (hitCount == 3) {
            if ((get_sprite_state(g_script_sprite_manager, 137) != 0) && (get_sprite_state(g_script_sprite_manager, 142) != 0) && (get_sprite_state(g_script_sprite_manager, 145) == 0)) {
                ((Ov073Callback *)owner)->setState(2);
            } else if ((get_sprite_state(g_script_sprite_manager, 138) != 0) && (get_sprite_state(g_script_sprite_manager, 143) != 0) && (get_sprite_state(g_script_sprite_manager, 146) == 0)) {
                ((Ov073Callback *)owner)->setState(4);
            } else if ((get_sprite_state(g_script_sprite_manager, 139) != 0) && (get_sprite_state(g_script_sprite_manager, 144) != 0) && (get_sprite_state(g_script_sprite_manager, 147) == 0)) {
                ((Ov073Callback *)owner)->setState(6);
            }
        } else if (hitCount > 2) {
        } else {
            if ((get_sprite_state(g_script_sprite_manager, 137) != 0) && (get_sprite_state(g_script_sprite_manager, 142) != 0) && (get_sprite_state(g_script_sprite_manager, 145) == 0)) {
                remove_sprite(g_script_sprite_manager, 145);
                ((Ov073Callback *)owner)->setState(8);
            } else if ((get_sprite_state(g_script_sprite_manager, 138) != 0) && (get_sprite_state(g_script_sprite_manager, 143) != 0) && (get_sprite_state(g_script_sprite_manager, 146) == 0)) {
                remove_sprite(g_script_sprite_manager, 146);
                ((Ov073Callback *)owner)->setState(10);
            } else if ((get_sprite_state(g_script_sprite_manager, 139) != 0) && (get_sprite_state(g_script_sprite_manager, 144) != 0) && (get_sprite_state(g_script_sprite_manager, 147) == 0)) {
                remove_sprite(g_script_sprite_manager, 147);
                ((Ov073Callback *)owner)->setState(12);
            }
            M2C_FIELD(owner, s8 *, 352) = 0;
            M2C_FIELD(owner, s8 *, 353) = 0;
            M2C_FIELD(owner, s8 *, 354) = 0;
        }
        break;
    case 137:
        remove_sprite(g_script_sprite_manager, 142);
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 138:
        remove_sprite(g_script_sprite_manager, 143);
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 139:
        remove_sprite(g_script_sprite_manager, 144);
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 3:
        set_slot_group_unit_factions(0, 10);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, retrieve_marked_units_objective_descriptor(133, 1933, 10, 14), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(135, 1933, 14), 1);
        spawn_puzzle_targets(10);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(140, 1933, 10, 20), 1);
        break;
    case 5:
        set_slot_group_unit_factions(0, 10);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, retrieve_marked_units_objective_descriptor(133, 1933, 10, 14), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(135, 1933, 14), 1);
        spawn_puzzle_targets(10);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(140, 1933, 10, 20), 1);
        break;
    case 7:
        set_slot_group_unit_factions(0, 10);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, retrieve_marked_units_objective_descriptor(133, 1933, 10, 14), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(135, 1933, 14), 1);
        spawn_puzzle_targets(10);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(140, 1933, 10, 20), 1);
        break;
    case 133:
        script_show_team_won_message();
        break;
    case 140:
        script_queue_effect_for_unrelated_team();
        break;
    case 141:
        script_queue_effect_for_unrelated_team();
        break;
    }
    user_map_apply_floor_events(owner, event);
}
#pragma cplusplus off
/* Registers overlay 073's entry-point thunk as the active overlay entry point via
 * overlay_entry_point_set, so subsequent events are routed to this overlay's dispatcher.
 * NOTE (same execution): every ovNNN register veneer (ov006_overlay_register,
 * ov012_register_entry_point, ov072_overlay_register, func_ov090_0216a4ec, ...)
 * runs the same one-call sequence, each passing its own overlay's thunk. */
void func_ov073_0216a82c(void) {
    overlay_entry_point_set(&ov073_overlay_entry);
}

