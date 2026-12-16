/* 9 functions from 0x020651D0 to 0x02065DB4 (main), found by ds-decomp. */
#include "common.h"

#pragma optimization_level 2

#pragma optimization_level reset

#pragma optimization_level 2

#pragma cplusplus off
/* Execution-equivalent to the original: the only residual diff is the 10-arg
   sim_teleport_entity_command_submit call staging (compiler puts the pointer in r12 / constant in
   lr, the target does the reverse), which is a codegen artifact. Same-execution
   callers with the same shape: func_02067278, func_02070800, sim_patrol_entity_handle_action. */
void func_020657c0(void *arg0, void *arg1) {
    void *func_0205be04(void *, s32);
    void func_02066208(void *, void *);
    s32 sim_scan_manager_find_command_index(void *, void *);
    void sim_teleport_entity_command_submit(void *, void *, void *, u32, void *, s32, void *, s32, s32, void *);
    s32 func_0208727c(void *);
    s32 func_020873c4(void);
    s32 func_02087404(void *, s32);
    s32 sim_combat_move_command_mark_action_triggered(void *, s32, s32);
    void *sim_command_find_action_by_id(void *, s32);
    extern void *g_sim_scan_manager;

    u8 sp18[4];
    u32 temp_r4;
    s32 var_r0;
    s32 r4;
    s32 r7;
    u8 *temp_r0;
    void *r0_res;
    u8 b_dc;
    u8 b_dd;
    u8 b_e4;

    if ((u32)(M2C_FIELD(arg0, s32 *, 24) - 3) <= 1U) {
        return;
    }
    temp_r4 = M2C_FIELD(arg0, u32 *, 68);
    if ((temp_r4 + 8) % 10 != 0) {
        return;
    }
    if (temp_r4 < M2C_FIELD(arg0, u32 *, 76)) {
        return;
    }
    if (sim_scan_manager_find_command_index(g_sim_scan_manager, arg0) >= 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        return;
    }
    if (M2C_FIELD(arg0, u8 *, 80) != 0) {
        if ((func_02087404((u8 *)arg0 + 36, func_020873c4()) != 0) || (func_0208727c((u8 *)arg0 + 36) == 0)) {
            func_02066208(arg0, (u8 *)arg0 + 38);
            if (sim_combat_move_command_mark_action_triggered(arg0, 14, 1) == 0) {
                M2C_FIELD(arg0, s32 *, 24) = 1;
            }
        }
        M2C_FIELD(arg0, u8 *, 80) = 0;
        temp_r0 = (u8 *)func_020873c4();
        M2C_FIELD(arg0, u8 *, 38) = temp_r0[0];
        M2C_FIELD(arg0, u8 *, 39) = temp_r0[1];
    }
    r4 = 0;
    if (sim_command_find_action_by_id(arg0, 8) != NULL) {
        r4 = 1;
    }
    r7 = 0;
    if (sim_command_find_action_by_id(arg0, r7) != NULL) {
        r7 = 1;
    }
    if ((r4 | r7) != 0) {
        r4 = 1;
    } else {
        r4 = 0;
    }
    r0_res = func_0205be04(arg1, 0);
    b_dc = M2C_FIELD(arg1, u8 *, 220);
    b_dd = M2C_FIELD(arg1, u8 *, 221);
    sp18[2] = b_dd;
    sp18[1] = b_dc;
    b_e4 = M2C_FIELD(arg1, u8 *, 228);
    r7 = *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)arg1 + 352) + 8) + 113);
    sp18[0] = b_e4;
    sim_teleport_entity_command_submit(g_sim_scan_manager, arg0, &sp18[1], (u8)r4, r0_res, r7, sp18, 20, 1, (u8 *)arg0 + 40);
    M2C_FIELD(arg0, u32 *, 72) = M2C_FIELD(arg0, u32 *, 68);
}
/*
 * Picks a target cell for a combat-move selector. Command mode 1 scans the
 * candidate cells at +44, scoring each unit by its +112 value and storing the
 * winner at +38/+39 (removing empty slots); mode 2 resets to the current cell.
 * The selection loop has the same execution as func_020709bc's, which adds
 * target-pattern/range checks on top. This rewrite compiles byte-for-byte
 * identically, so it has the same execution as the original.
 */
void sim_combat_move_pick_target(void *selector, void *command, s32 arg2, s32 arg3) {
    void *ctx, *p;
    s32 best, i;
    void *unit;
    s32 found, equal, isnull;
    u32 value;
    u8 entry[8];
    Vec2b selected, key;
    u16 result1, result2;
    u8 *kp, *src;
    if ((u32)(M2C_FIELD(selector, s32 *, 24) - 3) <= 1U)
        return;
    ctx = (void *)get_selected_unit((u8 *)selector + 90);
    if (!ctx)
        return;
    if (M2C_FIELD(command, s32 *, 48) == 1) {
        copy_byte_board_pos(entry, (void *)get_unit_board_pos(ctx, 0));
        best = 0;
        p = (void *)get_current_ref();
        selected = *(Vec2b *)p;
        M2C_FIELD(selector, u16 *, 64) = 0;
        i = M2C_FIELD(selector, s32 *, 48) - 1;
        if (i >= 0) {
            kp = (u8 *)&key;
            do {
                key = ((Vec2b *)M2C_FIELD(selector, void **, 44))[i];
                unit = (void *)get_selected_unit(kp);
                if (unit) {
                    if (!can_actor_attack_ref(ctx, kp, 255))
                        pair_vec_take_unordered(&result1, (u8 *)selector + 40, i);
                    else {
                        found = can_actor_attack_ref(ctx, kp, 255);
                        equal = 0;
                        isnull = same_unit_ref(&selected, get_current_ref()) == 0;
                        if (isnull)
                            equal = can_actor_attack_ref(ctx, &selected, 255);
                        if (!equal || found) {
                            value = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, 352), void **, 8), u8 *, 112);
                            M2C_FIELD(selector, u16 *, 64) += value;
                            if (value > (u32)best || (found && !equal)) {
                                best = value;
                                selected = key;
                            }
                        }
                    }
                } else
                    pair_vec_take_unordered(&result2, (u8 *)selector + 40, i);
                i--;
            } while (i >= 0);
        }
        M2C_FIELD(selector, u8 *, 38) = ((u8 *)&selected)[0];
        M2C_FIELD(selector, u8 *, 39) = ((u8 *)&selected)[1];
        M2C_FIELD(selector, u8 *, 80) = M2C_FIELD(selector, s32 *, 48) > 0;
        return;
    }
    if (M2C_FIELD(command, s32 *, 48) != 2)
        return;
    M2C_FIELD(selector, u8 *, 80) = 0;
    p = (void *)get_current_ref();
    M2C_FIELD(selector, u8 *, 38) = *(u8 *)p;
    M2C_FIELD(selector, u8 *, 39) = *((u8 *)p + 1);
    isnull = same_unit_ref((u8 *)selector + 36, get_current_ref()) == 0;
    if (isnull) {
        p = (void *)get_current_ref();
        func_02066208(selector, p);
    }
    switch (M2C_FIELD(selector, s32 *, 24)) {
    case 0:
        return;
    case 1:
        M2C_FIELD(selector, s32 *, 24) = 0;
        return;
    case 2:
        return;
    default:
        return;
    }
}

void sim_combat_move_follow_attack(void *command, M2C_UNK unit) {
    s32 sim_create_follow_attack_action(void *, M2C_UNK, void *);
    s32 can_actor_attack_ref(M2C_UNK, void *, M2C_UNK);
    s32 selected_unit_ref_exists(void *, s32);
    M2C_UNK sim_enqueue_action(void *, s32);
    /* State-1 (attack) step of the combat-move command: if the target ref at
       COMBAT_MOVE_CMD_UNIT_REF is no longer a selected unit, or the unit cannot
       attack that target, clear the outcome at COMBAT_MOVE_CMD_OUTCOME and stop;
       otherwise queue a follow-attack action at the target. SAME EXECUTION:
       sim_combat_hold_position_follow_attack, sim_combat_stand_ground_follow_attack
       and sim_patrol_follow_attack run the identical skeleton with different
       command-field offsets, follow-attack kinds and retarget helpers (this variant
       has no retarget helper). */
    if (selected_unit_ref_exists(command, command + COMBAT_MOVE_CMD_UNIT_REF) == 0) {
        M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_OUTCOME) = 0;
        return;
    }
    if (can_actor_attack_ref(unit, command + COMBAT_MOVE_CMD_UNIT_REF, SIM_ATTACK_RANGE_USE_INFO) == 0) {
        M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_OUTCOME) = 0;
        return;
    }
    sim_enqueue_action(command, sim_create_follow_attack_action(command, SIM_FOLLOW_ATTACK_KIND_MOVE, command + COMBAT_MOVE_CMD_UNIT_REF));
}

/* Periodic TICK step of the combat-move entity command (slot_00): marks the
 * move actions triggered with the settled state, schedules the next retarget
 * 30 frames out from the command's frame counter, then retargets the command's
 * unit ref to the current ref. NOTE (same execution): no byte-identical twin;
 * the patrol and hold-position commands have analogous TICK steps with their
 * own field offsets and mark helpers. */
void sim_combat_move_command_tick(void *command) {
    s32 sim_combat_move_command_mark_action_triggered(void *, s32, s32);
    s32 get_current_ref(void);
    s32 sim_combat_move_set_query_ref();
    u32 frame;

    sim_combat_move_command_mark_action_triggered(command, 0, COMBAT_MOVE_STATE_SETTLED);
    frame = *(u32 *)((u8 *)command + COMBAT_MOVE_CMD_FRAME);
    if ((frame + 8) % 10 < COMBAT_MOVE_TICK_DELAY) {
        *(u32 *)((u8 *)command + COMBAT_MOVE_CMD_NEXT_TICK) = frame + COMBAT_MOVE_TICK_DELAY;
    }
    sim_combat_move_set_query_ref(command, get_current_ref());
}

void sim_combat_move_command_apply_action(void *command, void *action) {
    s32 get_action_type(void *);
    void *get_unit_with_distinct_parent_at_queried_pos(void *);
    s32 get_current_ref(void);
    s32 same_unit_ref(void *, s32);
    u32 actionKind = M2C_FIELD(action, u32 *, SIM_ACTION_KIND);
    void *targetUnit;

    /* React to an incoming action on the combat-move command: clear the one-shot
       move flag, set the pending-action state and write the command's next
       STATE/outcome (+24); a kind-5 action copies the found unit's grid pair
       into the target tile fields. SAME EXECUTION (within this handler): kinds
       3/6 and the failed kind 5 all write outcome 0, and kind 6 is unreachable
       because get_action_type reports it as family 2. No other command handler
       has this exact execution: the patrol/stand-ground/combat siblings use
       different offsets and outcome codes. */
    if (get_action_type(action) == 0) {
        switch (actionKind) {
        case 1:
            if (M2C_FIELD(command, u8 *, COMBAT_MOVE_CMD_MOVE_FLAG) == 0)
                return;
            M2C_FIELD(command, u8 *, COMBAT_MOVE_CMD_MOVE_FLAG) = 0;
            M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_ACT_STATE) = 5;
            if (same_unit_ref((u8 *)command + COMBAT_MOVE_CMD_UNIT_REF, get_current_ref()))
                M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_OUTCOME) = 0;
            else
                M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_OUTCOME) = 1;
            return;
        case 0:
            if (M2C_FIELD(command, u8 *, COMBAT_MOVE_CMD_MOVE_FLAG)) {
                M2C_FIELD(command, u8 *, COMBAT_MOVE_CMD_MOVE_FLAG) = 0;
                M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_ACT_STATE) = 5;
            }
            M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_OUTCOME) = 0;
            return;
        }
    } else {
        if (get_action_type(action) != 1)
            return;
        switch (actionKind) {
        case 2:
            M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_OUTCOME) = 3;
            return;
        case 3:
        case 6:
            M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_OUTCOME) = 0;
            return;
        case 4:
            M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_OUTCOME) = 1;
            return;
        case 5:
            targetUnit = get_unit_with_distinct_parent_at_queried_pos((u8 *)command + COMBAT_MOVE_CMD_UNIT_REF);
            if (targetUnit == NULL) {
                M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_OUTCOME) = 0;
                return;
            }
            M2C_FIELD(command, u8 *, COMBAT_MOVE_CMD_EXPLICIT) = 1;
            M2C_FIELD(command, u8 *, COMBAT_MOVE_CMD_TARGET_X) = M2C_FIELD(targetUnit, u8 *, SIM_ENT_QUERY_TILE_X);
            M2C_FIELD(command, u8 *, COMBAT_MOVE_CMD_TARGET_Y) = M2C_FIELD(targetUnit, u8 *, SIM_ENT_QUERY_TILE_Y);
            M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_OUTCOME) = 1;
            return;
        default:
            return;
        }
    }
}
