/* 3 functions from 0x0216A2E0 to 0x0216A57C (ov069), found by ds-decomp. */
/* Overlay 069 scene setup and event dispatcher: manages a row of selectable sub-sprites and their counters. */
#include "common.h"

extern void func_ov069_0216a2e8();

/* Readable aliases (rename_symbol is blocked by a stale DB entry): */
#define ov069_overlay_register func_ov069_0216a56c
#define ov069_entry_point func_ov069_0216a2e0
#define ov069_event_dispatch func_ov069_0216a2e8

#pragma thumb on
/* Overlay 069 entry point: forwards to the overlay's event dispatcher
   (ov069_event_dispatch), which drives the scene's selectable sub-sprites.
   NOTE (same execution): every overlay entry veneer is the same two
   instructions, loading its dispatcher's address and branching to it.
   The build keeps the original symbol name; ov069_entry_point is a
   source alias. */
void func_ov069_0216a2e0(void) {
    ov069_event_dispatch();
}

/* Overlay 069 event dispatcher: handles one event from the script/sprite system.
 * Case 0 initializes the HUD; case 1 spawns sprite 133 and selectable sub-sprites
 * 135/137-140 and queues the idle cue 132; case 132 plays message 2077;
 * case 135 configures the four UI panels; case 136 counts the selected
 * sub-sprites and, with at least two, clears them all to reveal the result;
 * case 133 tears the scene down.
 * NOTE (same execution): cases 137, 138, 139 and 140 are identical -- each just
 * calls schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0) -- so they
 * are one routine keyed only by which sub-sprite fired.  Like the other overlay
 * dispatchers (e.g. ov023/ov033/ov037_event_dispatch) it ends by forwarding the
 * event to the shared base handler user_map_apply_floor_events.
 */
void func_ov069_0216a2e8(void *context, s32 eventId) {
    void user_map_apply_floor_events(void *, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    s32 manual_completion_objective_descriptor(s32, s32);
    void scripting_macros_set_ai_area_target_for_slot(s32, s32);
    void scripting_macros_set_squad_group_order_flags(s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    void scripting_macros_set_ai_unit_request(s32, s32, s32, s32);
    void scripting_macros_set_ai_request_count(s32, s32);
    void scripting_macros_set_ai_request_count_direct(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags_alt(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags(s32, s32);
    void mission_base_setup_ai_group(s32, s32);
    void field_view_marker_effects_create_for_slot(s32, s32);
    void spawn_puzzle_targets(s32);
    void clear_puzzle_targets(s32);
    void script_queue_effect_for_unrelated_team(void);
    void script_set_team_state_flag_a(s32, s32);
    void script_show_team_won_message(void);
    void script_sprite_add(void *, s32, s32);
    s32 get_sprite_state(void *, s32);
    void remove_sprite(void *, s32);
    void remove_sprites_by_id(void *, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    u8 messageArgs[8];
    void *spriteMgr;
    s32 activeCount;
    switch (eventId) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(0, 2000);
        break;
    case 1:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(133, 2077, 2), 0);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, manual_completion_objective_descriptor(135, 2077), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(137, 2077, 12, 20), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(138, 2077, 13, 20), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(139, 2077, 14, 20), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(140, 2077, 15, 20), 1);
        field_view_marker_effects_create_for_slot(11, 2);
        spawn_puzzle_targets(11);
        schedule_script_event(g_script_event_queue, 132, 2000, 0, 0, 0);
        break;
    case 132:
        make_board_pos(messageArgs, 0, 0);
        show_message(2077, messageArgs, 4000);
        break;
    case 134:
        script_queue_effect_for_unrelated_team();
        break;
    case 135:
        mission_base_setup_ai_group(1, 20);
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_squad_ai_setup_flags_alt(1, 1);
        scripting_macros_set_squad_ai_setup_flags(1, 0);
        scripting_macros_set_ai_unit_request(1, 2, 0, 0);
        scripting_macros_set_ai_unit_request(1, 3, 8, 0);
        scripting_macros_set_ai_unit_request(1, 4, 8, 0);
        scripting_macros_set_ai_request_count(1, 2);
        scripting_macros_set_ai_request_count_direct(1, 4);
        scripting_macros_set_ai_area_target_for_slot(1, 16);
        break;
    case 136:
        spriteMgr = g_script_sprite_manager;
        activeCount = 0;
        if (get_sprite_state(spriteMgr, 137))
            activeCount++;
        spriteMgr = g_script_sprite_manager;
        if (get_sprite_state(spriteMgr, 138))
            activeCount++;
        spriteMgr = g_script_sprite_manager;
        if (get_sprite_state(spriteMgr, 139))
            activeCount++;
        spriteMgr = g_script_sprite_manager;
        if (get_sprite_state(spriteMgr, 140))
            activeCount++;
        if (activeCount < 2)
            break;
        spriteMgr = g_script_sprite_manager;
        remove_sprite(spriteMgr, 135);
        spriteMgr = g_script_sprite_manager;
        remove_sprites_by_id(spriteMgr, 137);
        spriteMgr = g_script_sprite_manager;
        remove_sprites_by_id(spriteMgr, 138);
        spriteMgr = g_script_sprite_manager;
        remove_sprites_by_id(spriteMgr, 139);
        spriteMgr = g_script_sprite_manager;
        remove_sprites_by_id(spriteMgr, 140);
        break;
    case 137:
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 138:
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 139:
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 140:
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 133:
        clear_puzzle_targets(11);
        script_show_team_won_message();
        break;
    default:
        break;
    }
    user_map_apply_floor_events(context, eventId);
}

#pragma thumb on
/* Installs overlay 069's entry-point thunk as the active overlay entry point via
 * overlay_entry_point_set, so overlay events are routed to the overlay 069 dispatcher.
 * Intended readable name: ov069_overlay_register (rename_symbol is blocked by a
 * stale DB entry). NOTE (same execution): every other ovNNN register veneer —
 * ov059_overlay_register, ov006_overlay_register, ov007_register_entry_point,
 * ov010_register_entry_point, func_ov088_0216a494, func_ov090_0216a4ec, ... —
 * runs the same one-call overlay_entry_point_set, each passing its own overlay's
 * entry thunk. */
void func_ov069_0216a56c(void) {
    overlay_entry_point_set(&ov069_entry_point);
}
