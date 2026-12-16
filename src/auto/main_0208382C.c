/* 26 functions from 0x02082DCC to 0x02083CBC (main), found by ds-decomp. */
#include "common.h"

void func_0208382c(void *arg0, void *arg1);
void scripting_macro_case0_update_other_team_kind(M2C_UNK arg0, void *arg1);

#pragma cplusplus on
struct Vtbl02082ed4 {
    virtual void m0();
    virtual void m1();
    virtual void m2(void *elem);
};
#pragma cplusplus reset

extern M2C_UNK g_sim_rng_context;
extern void *g_item_ref_list;
extern void *g_entity_manager;
extern void *g_spell_target_pool;
extern void *g_magic_influence_pool;
extern void *data_02155168;
extern void *g_sim_scan_manager;
extern void *data_02155164;
extern void *g_spell_source_tracker;
extern M2C_UNK g_sim_simulation_vtable;
extern M2C_UNK g_sim_rng_vtable;
extern M2C_UNK g_effect_task_mgr;
extern M2C_UNK g_script_macro_action_owner;

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

void rng_next_scaled(s32, M2C_UNK *, s32, M2C_UNK);

#pragma scheduling off

#pragma scheduling off

/* Same execution: the case 12/13 and case 11 bitmask loops differ only by the
 * extra byte-44 zero test in case 12; the 34 switch handlers share one shape
 * (mov r0,r7 / mov r1,r6 / bl helper + optional var_r5=1). */
void func_0208382c(void *arg0, void *arg1) {
    u32 var_r1;
    s32 var_r0;
    s32 temp_r4;
    s32 var_r5;
    u32 temp_r1;
    s32 temp_r0;
    s32 temp_r0_2;

    temp_r4 = script_step_query_ref_kind(arg1);
    temp_r1 = M2C_FIELD(arg1, u32 *, 12);
    var_r5 = 0;
    switch (temp_r1) {
    case 12:
    case 13:
        M2C_FIELD(arg0 + temp_r4, u8 *, 40) = 1;
        var_r0 = 0;
        for (var_r1 = 0; var_r1 < 4; var_r1++) {
            if ((M2C_FIELD(arg0 + var_r1, u8 *, 44) != 0) && (M2C_FIELD(arg0 + var_r1, u8 *, 40) == 0)) {
                var_r0 |= 1 << var_r1;
            }
        }
        if (var_r0 != 0) {
            func_020099e4((u8 *)arg0 + 48, simulation_paused_sim_event_create());
        } else {
            func_020099e4((u8 *)arg0 + 48, all_directions_clear_message_create());
        }
        M2C_FIELD(arg1, s32 *, 8) = 0;
        break;
    case 11:
        M2C_FIELD(arg0 + temp_r4, u8 *, 40) = 0;
        var_r0 = 0;
        for (var_r1 = 0; var_r1 < 4; var_r1++) {
            if (M2C_FIELD(arg0 + var_r1, u8 *, 40) == 0) {
                var_r0 = (u16)(var_r0 | (1 << var_r1));
            }
        }
        func_020099e4((u8 *)arg0 + 48, simulation_paused_sim_event_create());
        M2C_FIELD(arg1, s32 *, 8) = 0;
        break;
    case 10:
        scripting_macro_set_team_inventory_selection(arg0, arg1);
        break;
    case 9:
        scripting_macro_case9_set_other_team_inventory_alt(arg0, arg1);
        break;
    case 8:
        scripting_macro_case8_activate_team_inventory_if_empty(arg0, arg1);
        break;
    case 7:
        scripting_macro_case7_update_other_team_units(arg0, arg1);
        break;
    case 14:
        scripting_macro_queue_action_on_selected_units(arg0, arg1);
        var_r5 = 1;
        break;
    case 15:
        func_020842d0(arg0, arg1);
        var_r5 = 1;
        break;
    case 16:
        func_020843ac(arg0, arg1);
        var_r5 = 1;
        break;
    case 17:
        scripting_macro_case17_queue_hold_position_on_selected_units(arg0, arg1);
        var_r5 = 1;
        break;
    case 18:
        scripting_macro_case18_queue_stand_ground_on_selected_units(arg0, arg1);
        var_r5 = 1;
        break;
    case 19:
        scripting_macro_case19_queue_action_on_attack_units(arg0, arg1);
        var_r5 = 1;
        break;
    case 20:
        scripting_macro_case20_queue_construct_on_attack_units(arg0, arg1);
        var_r5 = 1;
        break;
    case 3:
        func_02083e64(arg0, arg1);
        break;
    case 1:
        func_02083cbc(arg0, arg1);
        break;
    case 4:
        scripting_macro_case4_queue_delayed_teleport(arg0, arg1);
        break;
    case 0:
        scripting_macro_case0_update_other_team_kind(arg0, arg1);
        break;
    case 21:
        scripting_macro_queue_garrison_on_queried_units(arg0, arg1);
        var_r5 = 1;
        break;
    case 22:
        scripting_macro_case22_queue_harvest_command_on_queried_units(arg0, arg1);
        var_r5 = 1;
        break;
    case 23:
        issue_command_to_queried_units(arg0, arg1);
        var_r5 = 1;
        break;
    case 24:
        scripting_macro_case24_queue_patrol_on_selected_units(arg0, arg1);
        var_r5 = 1;
        break;
    case 25:
        scripting_macro_case25_register_magic_command(arg0, arg1);
        var_r5 = 1;
        break;
    case 26:
        func_02084a80(arg0, arg1);
        var_r5 = 1;
        break;
    case 27:
        scripting_macro_case27_assign_magic_command_to_selected_units(arg0, arg1);
        var_r5 = 1;
        break;
    case 28:
        scripting_macro_case28_queue_repair_command_on_selected_units(arg0, arg1);
        var_r5 = 1;
        break;
    case 29:
        scripting_macro_case29_queue_positioned_command_on_selected_unit(arg0, arg1);
        var_r5 = 1;
        break;
    case 30:
        scripting_macro_case30_queue_item_use_on_selected_units(arg0, arg1);
        var_r5 = 1;
        break;
    case 31:
        scripting_macro_case31_queue_stop_on_queried_units(arg0, arg1);
        var_r5 = 1;
        break;
    case 32:
        scripting_macro_case32_queue_ungarrison_on_queried_units(arg0, arg1);
        var_r5 = 1;
        break;
    case 33:
        scripting_macro_case33_queue_wait_to_die_on_selected_units(arg0, arg1);
        var_r5 = 1;
        break;
    case 5:
        scripting_macro_case5_acknowledge(arg0, arg1);
        break;
    case 6:
        scripting_macro_case6_success(arg0, arg1);
        break;
    default:
        break;
    }
    temp_r0 = M2C_FIELD(arg1, u32 *, 12);
    if ((temp_r0 != 5) && (temp_r0 != 6)) {
        M2C_FIELD(arg0, u8 *, 2224) = 5;
    }
    if ((var_r5 != 0) && (temp_r4 == M2C_FIELD(func_020a186c(), s32 *, 100))) {
        temp_r0_2 = M2C_FIELD(arg1, s32 *, 8);
        switch (temp_r0_2) {
        case 0:
            hud_set_effect_state_for_event(get_hud_context(), 4);
            break;
        case 1:
            hud_set_effect_state_for_event(get_hud_context(), 6);
            break;
        }
    }
    func_020099e4((u8 *)arg0 + 48, command_executed_sim_event_create(arg1));
}
#pragma scheduling reset
/* Scripting-macro case 0: resolve the "other" team state for the team key at +18 of the
 * controller, then add (action 0) or remove (action 1) the unit kind at +19 from that team's
 * kind list. Writes MACRO_CTRL_RESULT (+8) = 0 when the list was updated, 1 otherwise.
 * NOTE (same execution): the +8 result store is shared with every other macro handler;
 * the kind-list add/remove helpers are used only by this case. */
void scripting_macro_case0_update_other_team_kind(M2C_UNK sim, void *ctrl) {
    M2C_UNK get_other_team_state(M2C_UNK);
    M2C_UNK team_state_add_kind(M2C_UNK, void *);
    M2C_UNK team_state_remove_kind(M2C_UNK, void *);
    M2C_UNK teamState;
    s32 action;
    s32 updated;

    updated = 0;
    teamState = get_other_team_state((M2C_UNK)((s8 *)ctrl + MACRO_CTRL_TEAM_KEY));
    if (teamState != 0) {
        action = M2C_FIELD(ctrl, s32 *, MACRO_CTRL_KIND_ACTION);
        switch (action) {
        case MACRO_CTRL_KIND_ADD:
            team_state_add_kind(teamState, (u8 *)ctrl + MACRO_CTRL_TEAM_KIND);
            updated = 1;
            break;
        case MACRO_CTRL_KIND_REMOVE:
            team_state_remove_kind(teamState, (u8 *)ctrl + MACRO_CTRL_TEAM_KIND);
            updated = 1;
            break;
        }
    }
    if (updated != 0) {
        M2C_FIELD(ctrl, s32 *, MACRO_CTRL_RESULT) = 0;
    } else {
        M2C_FIELD(ctrl, s32 *, MACRO_CTRL_RESULT) = 1;
    }
}
