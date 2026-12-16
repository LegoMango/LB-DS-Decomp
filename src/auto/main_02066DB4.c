/* 17 functions from 0x02066DB4 to 0x02067C50 (main), found by ds-decomp. */
#include "common.h"

/* Stand-ground variant: return 1 when a selectable unit resolves at the board
 * position in unitRef, otherwise 0. The command argument is unused.
 * SAME EXECUTION: byte-identical twins of this body are selected_unit_ref_exists
 * (main_020643C8.c), selected_unit_exists_at (main_0206F584.c) and
 * sim_unit_id_is_valid (main_02063694.c) - all just test get_selected_unit. */
s32 stand_ground_selected_unit_exists_at(void *command, M2C_UNK unitRef) {
    s32 get_selected_unit(M2C_UNK);
    if (get_selected_unit(unitRef) != 0) {
        return 1;
    }
    return 0;
}

/* Stand-ground combat command: choose a target entity for the command's target slot
 * and transition the command to state 1 on success. Same execution as
 * sim_combat_unit_select_target, but for the stand-ground command object. */
void sim_combat_stand_ground_select_target(void *combatUnit, void *unitEntity) {
    void fx_div(void *, void *, void *);
    s32 has_distinct_parent_ref(void *);
    s32 can_actor_attack_ref(s32, void *, s32);
    s32 unit_pair_stat_vs_entity(void *, void *);
    s32 sim_unit_get_body_radius(void *);
    s32 get_selected_unit(s32);
    s32 get_selectable_unit_at_queried_pos(s32);
    s32 get_current_ref(void);
    s32 same_unit_ref(s32, s32);
    s32 pos_list_contains(s32, s32);
    s32 s32_divmod(s32, s32);
    void sim_combat_stand_ground_set_target_ref(void *, s32);
    s32 sim_combat_stand_ground_command_mark_action_triggered(void *, s32, s32);

    void *targetEntity;
    void *pairEntity;
    s32 pairViewAngle;
    s32 pairHeightAngleRaw;
    s32 actorViewAngle;
    s32 actorHeightAngleRaw;
    s32 pairDistanceScaled;
    s32 actorRadiusScaled;
    s32 pairHeightScaled;
    s32 pairDistanceBackScaled;
    s32 pairRadiusScaled;
    s32 actorHeightScaled;
    s32 targetDistance;
    s32 actorReachesTarget;
    s32 actorHeight;
    u16 pairHeight;
    s32 targetDistanceRaw;
    s32 pairRadius;
    s32 actorReachesPair;
    s32 distanceToPair;
    s32 distanceFromPair;
    s32 targetTileKindInBand;
    s32 heightCheckPassed;
    s32 actorHasMoveFlag;
    u16 targetHeight;
    u16 targetHeightRatio;
    u16 pairHeightRatio;
    u8 targetTileKind;
    u8 pairTileKind;
    void *activeEntity;

    if ((u32)(M2C_FIELD(combatUnit, s32 *, 28) - 2) <= 1U) {
        return;
    }
    M2C_FIELD(combatUnit, s8 *, 76) = 0;
    targetEntity = (void *)get_selectable_unit_at_queried_pos((s32)combatUnit + 32);
    if ((same_unit_ref((s32)combatUnit + 32, get_current_ref()) != 0) || (targetEntity == NULL)) {
        sim_combat_stand_ground_set_target_ref(combatUnit, (s32)combatUnit + 34);
        if (sim_combat_stand_ground_command_mark_action_triggered(combatUnit, 14, 1) == 0) {
            M2C_FIELD(combatUnit, s32 *, 28) = 1;
        }
        return;
    }
    if (pos_list_contains((s32)combatUnit + 36, (s32)combatUnit + 32) == 0) {
        sim_combat_stand_ground_set_target_ref(combatUnit, (s32)combatUnit + 34);
        if (sim_combat_stand_ground_command_mark_action_triggered(combatUnit, 14, 1) == 0) {
            M2C_FIELD(combatUnit, s32 *, 28) = 1;
        }
        return;
    }
    if ((same_unit_ref((s32)combatUnit + 32, (s32)combatUnit + 34) != 0) && (has_distinct_parent_ref(targetEntity) == 0)) {
        activeEntity = (u8 *)get_current_ref();
        M2C_FIELD(combatUnit, u8 *, 34) = (u8)M2C_FIELD(activeEntity, u8 *, 0);
        M2C_FIELD(combatUnit, u8 *, 35) = (u8)M2C_FIELD(activeEntity, u8 *, 1);
        return;
    }
    pairEntity = (void *)get_selected_unit((s32)combatUnit + 34);
    if (pairEntity == NULL) {
        return;
    }
    actorHeight = (s32)M2C_FIELD(unitEntity, u16 *, 416);
    targetHeight = M2C_FIELD(targetEntity, u16 *, 416);
    pairHeight = (s32)M2C_FIELD(pairEntity, u16 *, 416);
    actorReachesTarget = can_actor_attack_ref((s32)unitEntity, (u8 *)combatUnit + 32, 255);
    actorReachesPair = can_actor_attack_ref((s32)unitEntity, (u8 *)combatUnit + 34, 255);
    if ((s32)M2C_FIELD(unitEntity, s32 *, 468) > 0) {
        actorHasMoveFlag = 1;
    } else {
        actorHasMoveFlag = 0;
    }
    targetDistanceRaw = unit_pair_stat_vs_entity(unitEntity, targetEntity);
    targetDistance = targetDistanceRaw;
    targetHeightRatio = (u16)s32_divmod(targetHeight, targetDistance);
    if ((s32)(targetHeightRatio * targetDistanceRaw) < (s32)targetHeight) {
        targetHeightRatio = (u16)(targetHeightRatio + 1);
    }
    if ((actorReachesTarget != 0) && (actorReachesPair == 0)) {
        return;
    }
    if ((has_distinct_parent_ref(targetEntity) == 0) && ((actorReachesTarget != 0) || (actorReachesPair == 0))) {
        if (actorHasMoveFlag == 0) {
            if ((u32)targetHeightRatio < 3U) {
                return;
            }
            goto accept_target;
        }
        if (pos_list_contains((s32)unitEntity + 460, (s32)combatUnit + 32) != 0) {
            return;
        }
        distanceToPair = unit_pair_stat_vs_entity(unitEntity, pairEntity);
        actorRadiusScaled = sim_unit_get_body_radius(unitEntity) << 12;
        pairDistanceScaled = distanceToPair << 12;
        fx_div(&pairViewAngle, &pairDistanceScaled, &actorRadiusScaled);
        pairHeightScaled = pairHeight << 12;
        fx_div(&pairHeightAngleRaw, &pairHeightScaled, &pairViewAngle);
        pairHeightRatio = (u16)(pairHeightAngleRaw >> 12);
        distanceFromPair = unit_pair_stat_vs_entity(pairEntity, unitEntity);
        pairRadius = sim_unit_get_body_radius(pairEntity) << 12;
        pairDistanceBackScaled = distanceFromPair << 12;
        pairRadiusScaled = pairRadius;
        fx_div(&actorViewAngle, &pairDistanceBackScaled, &pairRadiusScaled);
        actorHeightScaled = actorHeight << 12;
        fx_div(&actorHeightAngleRaw, &actorHeightScaled, &actorViewAngle);
        if ((u32)pairHeightRatio < (u32)((u32)(actorHeightAngleRaw * 16) >> 16)) {
            heightCheckPassed = 1;
        } else {
            heightCheckPassed = 0;
        }
        if (can_actor_attack_ref((s32)unitEntity, (u8 *)combatUnit + 32, 255) != 0) {
            if (heightCheckPassed == 0) {
                return;
            }
            if ((s32)s32_divmod(M2C_FIELD(combatUnit, u16 *, 60),
                                   (s32)M2C_FIELD(M2C_FIELD(M2C_FIELD(pairEntity, void **, 352), void **, 8), u8 *, 112)) > 3) {
                return;
            }
            goto accept_target;
        }
        targetTileKind = M2C_FIELD(M2C_FIELD(M2C_FIELD(targetEntity, void **, 352), void **, 8), u8 *, 92);
        switch (targetTileKind) {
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
            targetTileKindInBand = 1;
            break;
        default:
            targetTileKindInBand = 0;
            break;
        }
        if ((targetTileKindInBand != 0) && (heightCheckPassed == 0)) {
            pairTileKind = M2C_FIELD(M2C_FIELD(M2C_FIELD(pairEntity, void **, 352), void **, 8), u8 *, 92);
            if ((pairTileKind != 13) && (pairTileKind != 14) && (pairTileKind != 15)) {
                return;
            }
        }
        goto accept_target;
    }
accept_target:
    sim_combat_stand_ground_set_target_ref(combatUnit, (s32)combatUnit + 34);
    if (sim_combat_stand_ground_command_mark_action_triggered(combatUnit, 14, 1) == 0) {
        M2C_FIELD(combatUnit, s32 *, 28) = 1;
    }
}

/* Stand-ground combat command: when actionId is the move action (0) or the wildcard
 * SIM_ACTION_ID_ANY, flag the command's move action record as triggered and record
 * value as its pending-action state, returning whether the action was found.
 * SAME EXECUTION as sim_combat_move_command_mark_action_triggered and
 * sim_combat_hold_command_mark_action_triggered, with stand-ground field offsets. */
s32 sim_combat_stand_ground_command_mark_action_triggered(void *command, s32 actionId, s32 value) {
    void *sim_command_find_action_by_id(void *, M2C_UNK);
    s32 triggered;
    void *moveAction;

    triggered = 0;
    if ((actionId != 0) && (actionId != SIM_ACTION_ID_ANY)) {

    } else {
        moveAction = sim_command_find_action_by_id(command, 0);
        if (moveAction != NULL) {
            triggered = 1;
            M2C_FIELD(moveAction, s8 *, SIM_ACTION_TRIGGERED) = 1;
            M2C_FIELD(command, s8 *, STAND_GROUND_CMD_MOVE_FLAG) = 1;
            M2C_FIELD(command, s32 *, STAND_GROUND_CMD_ACT_STATE) = value;
        }
    }
    return triggered;
}

/* Stand-ground combat command's periodic wander step: release the commanded unit's
 * pending target, then once the command's frame counter reaches its next-tick
 * deadline pick a new NPC wander direction and schedule the next one a base
 * interval plus a small random jitter later. SAME EXECUTION as
 * sim_idle_engineer_entity_command_slot_09 (same counter/threshold wander
 * skeleton, with different command-field offsets and RNG stream state). */
void sim_combat_stand_ground_wander_step(void *cmd, M2C_UNK unit) {
    M2C_UNK entity_release_command(M2C_UNK);
    M2C_UNK sim_npc_wander_direction(M2C_UNK);
    s32 rng_get_context();
    s32 rng_next_scaled(s32, M2C_UNK *, s32, M2C_UNK);
    extern M2C_UNK g_stand_ground_rng_state;
    entity_release_command(unit);
    if ((u32)M2C_FIELD(cmd, u32 *, STAND_GROUND_CMD_FRAME) < (u32)M2C_FIELD(cmd, u32 *, STAND_GROUND_CMD_NEXT_TICK)) {
        return;
    }
    sim_npc_wander_direction(unit);
    M2C_FIELD(cmd, u32 *, STAND_GROUND_CMD_NEXT_TICK) = (u32)(M2C_FIELD(cmd, u32 *, STAND_GROUND_CMD_FRAME) + NPC_WANDER_INTERVAL + rng_next_scaled(rng_get_context(), &g_stand_ground_rng_state, 942, 10));
}

#pragma cplusplus on
/* Execution-equivalent to the original: the residual diff is the 10-arg
   sim_teleport_entity_command_submit call staging (register-allocation / scheduling tie), a
   codegen artifact. Same-execution callers with the same shape:
   func_020657c0, func_02070800, sim_patrol_entity_handle_action. */
extern "C" void func_02067278(void *arg0, void *arg1) {
    s32 func_0205be04(void *, M2C_UNK);
    s32 sim_scan_manager_find_command_index(s32, void *);
    void sim_teleport_entity_command_submit(s32, void *, void *, s8, void *, u8, s32, u8 *, u8, void *);
    s32 func_020873c4();
    s32 func_0208727c(int);
    s32 func_02087404(int, int);
    void sim_combat_stand_ground_set_target_ref(void *, s32);
    s32 sim_combat_stand_ground_command_mark_action_triggered(void *, s32, s32);
    void *sim_command_find_action_by_id(void *, int);
    M2C_UNK func_020f2bd4(void *, int);
    extern s32 g_sim_scan_manager;

    u8 sp1c[8];
    u8 sp18[4];
    u32 temp_r3;
    s32 r6;
    u8 *temp_r0;
    BOOL b;
    u8 b_dc, b_dd, b_e4;
    u8 lr_val;

    if ((u32)(M2C_FIELD(arg0, s32 *, 28) - 2) <= 1U) {
        return;
    }
    temp_r3 = M2C_FIELD(arg0, u32 *, 64) + 28;
    if (temp_r3 % 30 != 0) {
        return;
    }
    b = (sim_scan_manager_find_command_index(g_sim_scan_manager, arg0) >= 0);
    if (b) {
        return;
    }
    if (M2C_FIELD(arg0, u8 *, 76) != 0) {
        if ((func_02087404((int)((u8 *)arg0 + 32), func_020873c4()) != 0) || (func_0208727c((int)((u8 *)arg0 + 32)) == 0)) {
            sim_combat_stand_ground_set_target_ref(arg0, (int)((u8 *)arg0 + 34));
            if (sim_combat_stand_ground_command_mark_action_triggered(arg0, 14, 1) == 0) {
                M2C_FIELD(arg0, s32 *, 28) = 1;
            }
        }
        M2C_FIELD(arg0, u8 *, 76) = 0;
        temp_r0 = (u8 *)func_020873c4();
        M2C_FIELD(arg0, u8 *, 34) = temp_r0[0];
        M2C_FIELD(arg0, u8 *, 35) = temp_r0[1];
    }
    r6 = 0;
    if (sim_command_find_action_by_id(arg0, r6) != 0) {
        r6 = 1;
    }
    if (r6 != 0) {
        r6 = 1;
    } else {
        r6 = 0;
    }
    func_020f2bd4(sp1c, func_0205be04(arg1, 0));
    b_dc = M2C_FIELD(arg1, u8 *, 220);
    b_dd = M2C_FIELD(arg1, u8 *, 221);
    sp18[2] = b_dd;
    sp18[1] = b_dc;
    b_e4 = M2C_FIELD(arg1, u8 *, 228);
    lr_val = *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)arg1 + 352) + 8) + 111);
    sp18[0] = b_e4;
    sim_teleport_entity_command_submit(g_sim_scan_manager, arg0, &sp18[1], (s8)r6, sp1c, lr_val, 20, &sp18[0], 1, (u8 *)arg0 + 36);
    M2C_FIELD(arg0, s32 *, 68) = M2C_FIELD(arg0, s32 *, 64);
}
#pragma cplusplus off
