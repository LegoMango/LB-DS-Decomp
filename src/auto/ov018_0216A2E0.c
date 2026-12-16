/* 3 functions from 0x0216A2E0 to 0x0216A550 (ov018), found by ds-decomp. */
#include "common.h"

extern void *g_script_sprite_manager;
extern void *g_script_event_queue;

#define ov018_overlay_entry func_ov018_0216a2e0
#define ov018_event_dispatch func_ov018_0216a2e8

#pragma thumb on
/* Overlay 018's entry trampoline: forwards straight to the overlay's event
 * dispatcher, ov018_event_dispatch.
 * Same execution in every overlay: the ovNNN_overlay_entry trampoline just
 * tail-calls its own ovNNN_event_dispatch, so only the target differs. */
void func_ov018_0216a2e0(void) {
    void ov018_event_dispatch();
    ov018_event_dispatch();
}

/* Same execution as the original: control flow, frame, literals, calls and switch order are
   byte-exact; only the MWCC callee-saved register homes differ (target keeps arg0 in r6 and the
   cached script sprite manager in r5; the build swaps them), with no difference in behavior. */
void func_ov018_0216a2e8(void *arg0, s32 arg1) {
    void user_map_apply_floor_events(void *, s32);
    s32 repair_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 protect_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 collect_marked_items_objective_descriptor(s32, s32, s32);
    void scripting_macros_set_ai_area_target_for_slot(s32, s32);
    void scripting_macros_set_squad_group_order_flags(s32, s32);
    void scripting_macros_set_ai_unit_request(s32, s32, s32, s32);
    void field_view_marker_effects_create_for_slot(s32, s32);
    void field_view_marker_effects_remove_for_slot(s32, s32);
    void func_02048bec(s32);
    void func_02048d20(s32);
    void field_origin_tile_cache_save(void);
    void func_02048e48(void);
    void field_set_origin_to_slot(s32);
    void world_view_query_selection_begin(void);
    void world_view_end_query_selection_on_active_obj(void);
    void scripting_event_camera_set(s32);
    void script_show_team_won_message(void);
    void script_queue_effect_for_unrelated_team(void);
    void script_set_team_state_flag_a(s32, s32);
    void script_set_team_state_flag_b(s32, s32);
    void script_enemy_teams(s32, s32);
    void func_02049f14(void *, s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void func_0204a4c8(void *, s32, s32, s32, s32, s32);
    void func_020e3be4(s32, void *, s32);
    void func_020f2a50(void *, s32, s32);
    extern void *data_0215434c;
    extern void *data_021543a4;

    void *spriteManager;
    void *owner = arg0;
    u8 sp10[8];
    u8 sp8[8];

    switch (arg1) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        script_set_team_state_flag_a(2, 1);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        script_enemy_teams(0, 3);
        script_enemy_teams(3, 0);
        script_enemy_teams(1, 3);
        script_enemy_teams(3, 1);
        script_enemy_teams(2, 3);
        script_enemy_teams(3, 3);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        scripting_macros_set_team_dir_effect_value(1, 30000);
        scripting_macros_set_team_dir_effect_value(2, 30000);
        script_set_team_state_flag_b(3, 0);
        break;
    case 1:
        scripting_macros_set_ai_area_target_for_slot(1, 9);
        scripting_macros_set_ai_area_target_for_slot(2, 9);
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_group_order_flags(2, 1);
        scripting_macros_set_ai_unit_request(1, 2, 3, 0);
        scripting_macros_set_ai_unit_request(1, 3, 3, 0);
        scripting_macros_set_ai_unit_request(1, 4, 3, 0);
        scripting_macros_set_ai_unit_request(2, 2, 1, 0);
        scripting_macros_set_ai_unit_request(2, 3, 1, 0);
        scripting_macros_set_ai_unit_request(2, 4, 1, 0);
        scripting_macros_set_ai_unit_request(2, 6, 1, 1);
        scripting_macros_set_ai_unit_request(2, 6, 1, 2);
        spriteManager = data_0215434c;
        func_02049f14(spriteManager, repair_marked_units_objective_descriptor(133, 2564, 10, 2), 0);
        spriteManager = data_0215434c;
        func_02049f14(spriteManager, protect_marked_units_objective_descriptor(134, 0, 10, 2), 1);
        func_02048bec(10);
        func_020f2a50(sp10, 0, 0);
        func_020e3be4(2564, sp10, 6000);
        func_0204a4c8(data_021543a4, 132, 500, 0, 0, 0);
        break;
    case 132:
        break;
    case 133:
        ((void (*)(void *, s32))(*(void ***)owner)[7])(owner, 2);
        func_02048d20(10);
        break;
    case 3:
        spriteManager = data_0215434c;
        func_02049f14(spriteManager, collect_marked_items_objective_descriptor(135, 2413, 11), 0);
        field_view_marker_effects_create_for_slot(11, 5);
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_set_origin_to_slot(11);
        func_0204a4c8(data_021543a4, 136, 5000, 0, 0, 0);
        break;
    case 134:
        script_queue_effect_for_unrelated_team();
        break;
    case 135:
        script_show_team_won_message();
        break;
    case 136:
        field_view_marker_effects_remove_for_slot(11, 5);
        func_02048e48();
        world_view_end_query_selection_on_active_obj();
        scripting_event_camera_set(0);
        func_020f2a50(sp8, 0, 0);
        func_020e3be4(2413, sp8, 4000);
        break;
    }
    user_map_apply_floor_events(owner, arg1);
}

#pragma thumb on
/* Installs overlay 018's entry-point trampoline (ov018_overlay_entry, the stub that
 * forwards to ov018_event_dispatch) as the active overlay handler via
 * overlay_entry_point_set. NOTE (same execution): every overlay has the same one-call
 * register stub — ov000_overlay_register, ov001_register_entry_point,
 * ov009_register_entry_point, func_ov015_0216a3f4, ... — each passing its own
 * overlay's entry thunk. */
void func_ov018_0216a540(void) {
    overlay_entry_point_set(&ov018_overlay_entry);
}
