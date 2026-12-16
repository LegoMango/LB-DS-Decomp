/* 9 functions from 0x020651D0 to 0x02065DB4 (main), found by ds-decomp. */
#include "common.h"

void func_020651d0(void *arg0, void *arg1) {
    M2C_UNK fx_div(s32 *, s32 *, s32 *);
    s32 has_distinct_parent_ref(void *);
    s32 unit_pair_stat_vs_entity(void *, void *);
    s32 sim_unit_get_body_radius(void *);
    s32 can_actor_attack_ref(M2C_UNK, void *, M2C_UNK);
    void func_02066208(void *, void *);
    void *get_selectable_unit_at_queried_pos(void *);
    s32 get_current_ref(void);
    s32 same_unit_ref(void *, s32);
    s32 pos_list_contains(void *, void *);
    s32 s32_divmod(s32, s32);
    void *temp_r4;
    void *temp_r0_2;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 sp4;
    u16 sp0;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r11;
    s32 temp_r6;
    s32 temp_r7;
    s32 var_r0;
    s32 var_r6_2;
    s32 var_r7;
    u16 temp_r10;
    u16 var_r6;
    u16 ratio;
    u8 temp_r0_5;
    u8 temp_r0_6;
    void *temp_r0;

    if ((u32)(M2C_FIELD(arg0, s32 *, 24) - 3) <= 1U) {
        return;
    }
    M2C_FIELD(arg0, s8 *, 80) = 0;
    temp_r4 = get_selectable_unit_at_queried_pos(arg0 + 36);
    if ((same_unit_ref(arg0 + 36, get_current_ref()) != 0) || (temp_r4 == NULL)) {
        func_02066208(arg0, arg0 + 38);
        if (sim_combat_move_command_mark_action_triggered(arg0, 14, 1) == 0) {
            M2C_FIELD(arg0, s32 *, 24) = 1;
        }
        return;
    }
    if ((pos_list_contains(arg0 + 40, arg0 + 36) == 0) && (has_distinct_parent_ref(temp_r4) == 0)) {
        func_02066208(arg0, arg0 + 38);
        if (sim_combat_move_command_mark_action_triggered(arg0, 14, 1) == 0) {
            M2C_FIELD(arg0, s32 *, 24) = 1;
        }
        return;
    }
    if ((same_unit_ref(arg0 + 36, arg0 + 38) != 0) && (has_distinct_parent_ref(temp_r4) == 0)) {
        temp_r0 = get_current_ref();
        M2C_FIELD(arg0, u8 *, 38) = (u8)M2C_FIELD(temp_r0, u8 *, 0);
        M2C_FIELD(arg0, u8 *, 39) = (u8)M2C_FIELD(temp_r0, u8 *, 1);
        return;
    }
    temp_r0_2 = get_selected_unit(arg0 + 38);
    if (temp_r0_2 == NULL) {
        return;
    }
    sp4 = (s32)M2C_FIELD(arg1, u16 *, 416);
    temp_r10 = M2C_FIELD(temp_r4, u16 *, 416);
    sp0 = (s32)M2C_FIELD(temp_r0_2, u16 *, 416);
    sp8 = can_actor_attack_ref(arg1, arg0 + 36, 255);
    temp_r11 = can_actor_attack_ref(arg1, arg0 + 38, 255);
    if ((s32)M2C_FIELD(arg1, s32 *, 468) > 0) {
        var_r7 = 1;
    } else {
        var_r7 = 0;
    }
    temp_r0_3 = unit_pair_stat_vs_entity(arg1, temp_r4);
    spC = temp_r0_3;
    var_r6 = s32_divmod(temp_r10, spC);
    if ((s32)(var_r6 * temp_r0_3) < (s32)temp_r10) {
        var_r6 += 1;
    }
    if ((sp8 != 0) && (temp_r11 == 0)) {
        return;
    }
    if ((has_distinct_parent_ref(temp_r4) == 0) && ((sp8 != 0) || (temp_r11 == 0))) {
        if (var_r7 == 0) {
            if ((u32)var_r6 < 3U) {
                return;
            }
            goto block_71;
        }
        if (pos_list_contains(arg1 + 460, arg0 + 36) != 0) {
            return;
        }
        temp_r6 = unit_pair_stat_vs_entity(arg1, temp_r0_2);
        sp20 = sim_unit_get_body_radius(arg1) << 12;
        sp24 = temp_r6 << 12;
        fx_div(&sp34, &sp24, &sp20);
        sp1C = sp0 << 12;
        fx_div(&sp30, &sp1C, &sp34);
        ratio = (u16)(sp30 >> 12);
        temp_r7 = unit_pair_stat_vs_entity(temp_r0_2, arg1);
        temp_r0_4 = sim_unit_get_body_radius(temp_r0_2) << 12;
        sp18 = temp_r7 << 12;
        sp14 = temp_r0_4;
        fx_div(&sp2C, &sp18, &sp14);
        sp10 = sp4 << 12;
        fx_div(&sp28, &sp10, &sp2C);
        if ((u32)ratio < (u32)((u32)(sp28 * 16) >> 16)) {
            var_r6_2 = 1;
        } else {
            var_r6_2 = 0;
        }
        if (can_actor_attack_ref(arg1, arg0 + 36, 255) != 0) {
            if (var_r6_2 == 0) {
                return;
            }
            if ((s32)s32_divmod(M2C_FIELD(arg0, u16 *, 64),
                                   (s32)M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_r0_2, void **, 352), void **, 8), u8 *, 112)) > 3) {
                return;
            }
            goto block_71;
        }
        temp_r0_5 = M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_r4, void **, 352), void **, 8), u8 *, 92);
        switch (temp_r0_5) {
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
            var_r0 = 1;
            break;
        default:
            var_r0 = 0;
            break;
        }
        if ((var_r0 != 0) && (var_r6_2 == 0)) {
            temp_r0_6 = M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_r0_2, void **, 352), void **, 8), u8 *, 92);
            if ((temp_r0_6 != 13) && (temp_r0_6 != 14) && (temp_r0_6 != 15)) {
                return;
            }
        }
        goto block_71;
    }
block_71:
    func_02066208(arg0, arg0 + 38);
    if (sim_combat_move_command_mark_action_triggered(arg0, 14, 1) == 0) {
        M2C_FIELD(arg0, s32 *, 24) = 1;
    }
}

/* Mark the id-8 and/or id-0 actions (id 14 = either) of a combat-move entity
 * command as triggered and stash `value` in the command's pending-action field;
 * returns 1 if any such action was found, 0 otherwise.
 * SAME EXECUTION: byte-for-byte twin of sim_command_mark_action_triggered and
 * shop_menu_mark_action_triggered; only the command field offsets differ. */
s32 sim_combat_move_command_mark_action_triggered(void *command, s32 actionId, s32 value) {
    void *sim_command_find_action_by_id(void *, M2C_UNK);
    s32 found;
    void *action8;
    void *action0;

    found = 0;
    if ((actionId != 8) && (actionId != SIM_ACTION_ID_ANY)) {

    } else {
        action8 = sim_command_find_action_by_id(command, 8);
        if (action8 != NULL) {
            found = 1;
            M2C_FIELD(action8, s8 *, SIM_ACTION_TRIGGERED) = 1;
            M2C_FIELD(command, s8 *, COMBAT_MOVE_CMD_MOVE_FLAG) = 1;
            M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_ACT_STATE) = value;
        }
    }
    if ((actionId != 0) && (actionId != SIM_ACTION_ID_ANY)) {

    } else {
        action0 = sim_command_find_action_by_id(command, 0);
        if (action0 != NULL) {
            found = 1;
            M2C_FIELD(action0, s8 *, SIM_ACTION_TRIGGERED) = 1;
            M2C_FIELD(command, s8 *, COMBAT_MOVE_CMD_MOVE_FLAG) = 1;
            M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_ACT_STATE) = value;
        }
    }
    return found;
}

#pragma optimization_level 2
/* State-0 approach step of the combat-move entity command: copy the unit's board tile,
 * stop when it is on/next to the command's held tile (adjacency only counts after more
 * than two retries), otherwise have func_02065db4 step it one tile toward that tile.
 * SAME EXECUTION: sim_combat_unit_approach_target runs the identical board-copy /
 * coordinate-check / adjacency / step skeleton at different command-field offsets. */
void sim_combat_move_unit_approach_target(void *command, void *unit) {
    void *get_unit_board_pos(void *, s32);
    void copy_byte_board_pos(void *, void *);
    s32 board_pos_adjacent(void *, void *);
    s32 func_02065db4(void *, void *, void *, s32, s32);
    u8 unitPos[8];
    void *unitPosPtr;
    s32 stepResult;
    s32 *outcome;

    unitPosPtr = get_unit_board_pos(unit, 0);
    copy_byte_board_pos(unitPos, unitPosPtr);
    if ((unitPos[4] == M2C_FIELD(command, u8 *, COMBAT_MOVE_CMD_OWN_X)) && (unitPos[5] == M2C_FIELD(command, u8 *, COMBAT_MOVE_CMD_OWN_Y)))
        goto ret2;
    if (M2C_FIELD(command, u8 *, COMBAT_MOVE_CMD_FLAG88) <= 2)
        goto do_call;
    if (board_pos_adjacent(unitPos, (char *)command + COMBAT_MOVE_CMD_OWN_POS) == 0)
        goto do_call;
ret2:
    M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_OUTCOME) = COMBAT_MOVE_ST_ARRIVED;
    return;
do_call:
    outcome = (s32 *)((char *)command + COMBAT_MOVE_CMD_OUTCOME);
    stepResult = func_02065db4(command, unit, (char *)command + COMBAT_MOVE_CMD_OWN_POS, 2, 0);
    if (stepResult != 0) {
        *outcome = COMBAT_MOVE_ST_APPROACH;
    } else {
        M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_OUTCOME) = COMBAT_MOVE_ST_APPROACH;
    }
}
#pragma optimization_level reset
/* Handles the combat-move entity command's event-11 action: branch on the action's
 * step at +44 to ignore it, commit the pending action state into the command outcome
 * (+24), or resolve that outcome against the current unit ref; any other step aborts.
 * SAME EXECUTION: no byte-identical twin - the sibling step handlers sim_combat_hold_entity_handle_action_variant_3,
 * sim_combat_hold_entity_handle_action_variant_2 and sim_patrol_entity_handle_action_variant_2 use other field offsets
 * and state codes. */
void sim_combat_move_entity_handle_action_variant_11(void *command, void *action) {
    s32 get_current_ref(void);
    s32 same_unit_ref(void *, s32);
    s32 pendingState;
    s32 step;

    step = M2C_FIELD(action, s32 *, COMBAT_MOVE_EVT_STEP);
    switch (step) {
    case COMBAT_MOVE_STEP_IGNORE:
        return;
    case COMBAT_MOVE_STEP_COMMIT:
        if (M2C_FIELD(command, u8 *, COMBAT_MOVE_CMD_MOVE_FLAG) == 0) {
            return;
        }
        M2C_FIELD(command, u8 *, COMBAT_MOVE_CMD_MOVE_FLAG) = 0U;
        pendingState = M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_ACT_STATE);
        if (pendingState == COMBAT_MOVE_STATE_SETTLED) {
            return;
        }
        M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_OUTCOME) = pendingState;
        M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_ACT_STATE) = COMBAT_MOVE_STATE_SETTLED;
        return;
    case COMBAT_MOVE_STEP_REF_CHECK:
        M2C_FIELD(command, s8 *, COMBAT_MOVE_CMD_FLAG88) = 0;
        if (M2C_FIELD(command, u8 *, COMBAT_MOVE_CMD_MOVE_FLAG) != 0) {
            M2C_FIELD(command, u8 *, COMBAT_MOVE_CMD_MOVE_FLAG) = 0U;
            M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_ACT_STATE) = COMBAT_MOVE_STATE_SETTLED;
            if (same_unit_ref((char *)command + COMBAT_MOVE_CMD_UNIT_REF, get_current_ref())) {
                M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_OUTCOME) = COMBAT_MOVE_OUTCOME_CURRENT;
                return;
            } else {
                M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_OUTCOME) = COMBAT_MOVE_OUTCOME_KEEP;
                return;
            }
        }
        if (M2C_FIELD(command, u8 *, COMBAT_MOVE_CMD_FLAG89) == 0) {
            M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_OUTCOME) = COMBAT_MOVE_OUTCOME_CURRENT;
        }
        return;
    default:
        M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_OUTCOME) = COMBAT_MOVE_OUTCOME_ABORT;
        return;
    }
}

#pragma optimization_level 2
