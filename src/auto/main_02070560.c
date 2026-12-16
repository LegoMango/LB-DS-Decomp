/* 7 functions from 0x02070560 to 0x02071360 (main), found by ds-decomp. */
#include "common.h"

/* func_02070800 is execution-equivalent to the original: the residual diff is
   the 10-arg sim_teleport_entity_command_submit call staging (CodeWarrior register-allocation /
   scheduling tie on the s8/u8 extension of arg4 and the stack-argument
   registers). Same-execution callers with the same 10-arg shape:
   func_020657c0, func_02067278, sim_patrol_entity_handle_action. */

typedef struct {
    u8 x, y;
} Unk708Coord;

s32 same_unit_ref(void *, void *);
void sim_patrol_entity_handle_action(void *patrol, void *action) {
    s32 get_action_type(void *);
    s32 sim_patrol_next_waypoint_index(void *, s32);
    extern M2C_UNK empty_action_desc;
    s32 subType;
    s32 newState;
    u32 param;
    u8 actionType;
    s32 sameCoord;

    /* Handles action variants 3 and 5 for a patrol entity. Variant 3 advances the
       pattern index or resolves a pending move; variant 5 clears the pending action,
       records the empty action descriptor and writes the resulting command state
       (+32). sim_patrol_entity_handle_action_variant_2 and sim_patrol_command_apply_action cover the neighbouring variants on
       sibling entity layouts (different field offsets/state values, so not the
       same execution). */
    actionType = M2C_FIELD(action, u8 *, 16);
    switch (actionType) {
    case 3:
        subType = M2C_FIELD(action, s32 *, 44);
        switch (subType) {
        case 1:
            M2C_FIELD(patrol, s32 *, 60) = sim_patrol_next_waypoint_index(patrol, M2C_FIELD(patrol, s32 *, 60));
            return;
        case 3:
            if (M2C_FIELD(patrol, u8 *, 109) == 0) {
                return;
            }
            M2C_FIELD(patrol, u8 *, 109) = 0U;
            if (M2C_FIELD(patrol, s32 *, 112) != 0 || (M2C_FIELD(patrol, u8 *, 124) == M2C_FIELD(&empty_action_desc, u8 *, 4) &&
                                                       M2C_FIELD(patrol, u8 *, 125) == M2C_FIELD(&empty_action_desc, u8 *, 5))) {
                sameCoord = same_unit_ref(patrol + 64, get_current_ref());
                if (sameCoord != 0) {
                    M2C_FIELD(patrol, s32 *, 32) = 3;
                } else {
                    M2C_FIELD(patrol, s32 *, 32) = 2;
                }
            }
            M2C_FIELD(patrol, s32 *, 112) = 6;
            return;
        case 2:
            M2C_FIELD(patrol, s8 *, 116) = 0;
            if (M2C_FIELD(patrol, u8 *, 109) == 0) {
                return;
            }
            M2C_FIELD(patrol, u8 *, 109) = 0U;
            M2C_FIELD(patrol, s32 *, 112) = 6;
            sameCoord = same_unit_ref(patrol + 64, get_current_ref());
            if (sameCoord != 0) {
                M2C_FIELD(patrol, s32 *, 32) = 3;
            } else {
                M2C_FIELD(patrol, s32 *, 32) = 2;
            }
            break;
        default:
            M2C_FIELD(patrol, s32 *, 32) = 4;
            return;
        }
        break;
    case 5:
        param = M2C_FIELD(action, u32 *, 20);
        if (get_action_type(action) == 0) {
            switch (param) {
            case 1:
                if (M2C_FIELD(patrol, u8 *, 109) == 0) {
                    return;
                }
                M2C_FIELD(patrol, u8 *, 109) = 0U;
                M2C_FIELD(patrol, s32 *, 112) = 6;
                if (same_unit_ref(patrol + 64, get_current_ref()) != 0) {
                    newState = 3;
                } else {
                    newState = 2;
                }
                M2C_FIELD(patrol, s32 *, 32) = newState;
                return;
            case 0:
                if (M2C_FIELD(patrol, u8 *, 109) != 0) {
                    M2C_FIELD(patrol, u8 *, 109) = 0U;
                    M2C_FIELD(patrol, s32 *, 112) = 6;
                }
                sim_patrol_command_set_query_ref(patrol, get_current_ref());
                M2C_FIELD(patrol, u8 *, 124) = (u8)M2C_FIELD(&empty_action_desc, u8 *, 4);
                M2C_FIELD(patrol, u8 *, 125) = (u8)M2C_FIELD(&empty_action_desc, u8 *, 5);
                M2C_FIELD(patrol, s32 *, 32) = 0;
                return;
            }
        } else {
            if (get_action_type(action) != 1) {
                return;
            }
            switch (param) {
            case 0:
                break;
            case 1:
                break;
            case 2:
                M2C_FIELD(patrol, s32 *, 32) = 4;
                return;
            case 3:
            case 6:
                sim_patrol_command_set_query_ref(patrol, get_current_ref());
                M2C_FIELD(patrol, u8 *, 124) = (u8)M2C_FIELD(&empty_action_desc, u8 *, 4);
                M2C_FIELD(patrol, u8 *, 125) = (u8)M2C_FIELD(&empty_action_desc, u8 *, 5);
                M2C_FIELD(patrol, s32 *, 32) = 0;
                return;
            case 4:
                sim_patrol_command_set_query_ref(patrol, get_current_ref());
                M2C_FIELD(patrol, u8 *, 124) = (u8)M2C_FIELD(&empty_action_desc, u8 *, 4);
                M2C_FIELD(patrol, u8 *, 125) = (u8)M2C_FIELD(&empty_action_desc, u8 *, 5);
                M2C_FIELD(patrol, s32 *, 32) = 0;
                return;
            case 5:
                sim_patrol_command_set_query_ref(patrol, get_current_ref());
                M2C_FIELD(patrol, u8 *, 124) = (u8)M2C_FIELD(&empty_action_desc, u8 *, 4);
                M2C_FIELD(patrol, u8 *, 125) = (u8)M2C_FIELD(&empty_action_desc, u8 *, 5);
                M2C_FIELD(patrol, s32 *, 32) = 0;
                return;
            }
        }
        break;
    }
}

void func_02070800(void *arg0, void *arg1) {
    s32 func_0205be04(void *, s32);
    s32 sim_command_find_action_by_id(void *, s32);
    s32 sim_command_mark_action_triggered(void *, s32, s32);
    s32 sim_scan_manager_find_command_index(s32, void *);
    void sim_teleport_entity_command_submit(s32, void *, void *, s8, void *, u8, s32, u8 *, u8, void *);
    s32 func_0208727c(void *);
    void func_020f2bd4(void *, s32);
    extern s32 g_sim_scan_manager;
    u32 sp1C[2];
    u8 sp18[4];
    s32 a, b, present;
    u8 mode;
    u32 ticks;
    void *p;
    u8 b_dc, b_dd, b_e4;

    if ((u32)(M2C_FIELD(arg0, s32 *, 32) - 4) <= 1U) return;
    ticks = M2C_FIELD(arg0, u32 *, 96) + 28;
    if (ticks % 30U) return;
    if (sim_scan_manager_find_command_index(g_sim_scan_manager, arg0) >= 0) present = 1; else present = 0;
    if (present != 0) return;
    if (M2C_FIELD(arg0, u8 *, 108)) {
        if (func_02087404(arg0 + 64, func_020873c4()) || !func_0208727c(arg0 + 64)) {
            sim_patrol_command_set_query_ref(arg0, arg0 + 66);
            if (!sim_command_mark_action_triggered(arg0, 14, 2)) M2C_FIELD(arg0, s32 *, 32) = 2;
        }
        M2C_FIELD(arg0, u8 *, 108) = 0;
        p = func_020873c4();
        M2C_FIELD(arg0, u8 *, 66) = M2C_FIELD(p, u8 *, 0);
        M2C_FIELD(arg0, u8 *, 67) = M2C_FIELD(p, u8 *, 1);
    }
    a = 0;
    if (sim_command_find_action_by_id(arg0, 8)) a = 1;
    b = 0;
    if (sim_command_find_action_by_id(arg0, 0)) b = 1;
    a = (a | b) != 0;
    func_020f2bd4(sp1C, func_0205be04(arg1, 0));
    b_dc = M2C_FIELD(arg1, u8 *, 220);
    b_dd = M2C_FIELD(arg1, u8 *, 221);
    sp18[2] = b_dd;
    sp18[1] = b_dc;
    b_e4 = M2C_FIELD(arg1, u8 *, 228);
    mode = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg1, void **, 352), void **, 8), u8 *, 113);
    sp18[0] = b_e4;
    sim_teleport_entity_command_submit(g_sim_scan_manager, arg0, &sp18[1], (s8)a, sp1C, mode, 20, &sp18[0], 1, (u8 *)arg0 + 68);
    M2C_FIELD(arg0, u32 *, 100) = M2C_FIELD(arg0, u32 *, 96);
}

/* Picks a target cell for a patrol selector. Command mode 1 scans the candidate
   cells at +48, scoring each unit by its +112 value, and stores the winner at
   +66/+67; mode 2 resets to the current cell. Its selection loop is the same
   execution as sim_combat_move_pick_target's, with extra pattern/range checks added here. */
void func_020709bc(register void *selector, void *command) {
    s32 get_selected_unit(void *), get_unit_board_pos(void *, s32), sim_patrol_next_waypoint_index(void *, s32), closest_point_on_board_segment(), catalog_get_part_offset(s32),
        get_current_ref(void), same_unit_ref(void *, void *), pos_list_contains(void *, void *), footprint_target_in_range(), can_actor_attack_ref(s32, void *, s32),
        pair_vec_take_unordered(), sim_patrol_command_set_query_ref(), sim_command_mark_action_triggered();
    void copy_byte_board_pos(void *, s32);
    s32 ctx;
    s32 best;
    s32 cellIndex;
    u8 radius;
    u32 rangeBonus, range;
    s32 i;
    void *unit, *p;
    s32 found, equal, isnull;
    u32 value;
    u8 entry[8], targetPattern[8], unitPattern[8], unitAttr[8], selected[2], key[2], result1[2], result2[2];
    if ((u32)(M2C_FIELD(selector, s32 *, 32) - 4) <= 1U)
        return;
    ctx = get_selected_unit((u8 *)selector + 118);
    if (!ctx)
        return;
    if (M2C_FIELD(command, s32 *, 48) == 1) {
        copy_byte_board_pos(entry, get_unit_board_pos((void *)ctx, 0));
        cellIndex = M2C_FIELD(selector, s32 *, 60);
        closest_point_on_board_segment(targetPattern, selector, entry, cellIndex, sim_patrol_next_waypoint_index(selector, cellIndex));
        p = M2C_FIELD(M2C_FIELD((void *)ctx, void **, 352), void **, 8);
        radius = M2C_FIELD(p, u8 *, 110);
        rangeBonus = M2C_FIELD(p, u8 *, 113);
        range = M2C_FIELD(p, u8 *, 111);
        best = 0;
        *(Unk708Coord *)selected = *(Unk708Coord *)get_current_ref();
        M2C_FIELD(selector, u16 *, 92) = 0;
        i = M2C_FIELD(selector, s32 *, 76) - 1;
        for (; i >= 0; i--) {
            *(Unk708Coord *)key = ((Unk708Coord *)M2C_FIELD(selector, void **, 72))[i];
            if (same_unit_ref(key, (u8 *)selector + 128)) {
                if (pos_list_contains((u8 *)ctx + 460, (u8 *)selector + 128)) {
                    void *t;
                    t = get_current_ref();
                    M2C_FIELD(selector, u8 *, 128) = M2C_FIELD(t, u8 *, 0);
                    M2C_FIELD(selector, u8 *, 129) = M2C_FIELD(t, u8 *, 1);
                }
            } else {
                unit = (void *)get_selected_unit(key);
                if (unit) {
                    copy_byte_board_pos(unitPattern, catalog_get_part_offset(M2C_FIELD(unit, s32 *, 224)));
                    copy_byte_board_pos(unitAttr, get_unit_board_pos(unit, 0));
                    if (!footprint_target_in_range(unitPattern, unitAttr, targetPattern, radius, range + rangeBonus))
                        pair_vec_take_unordered(result1, (u8 *)selector + 68, i);
                    else {
                        found = can_actor_attack_ref(ctx, key, 255);
                        equal = 0;
                        isnull = same_unit_ref(selected, get_current_ref()) == 0;
                        if (isnull)
                            equal = can_actor_attack_ref(ctx, selected, 255);
                        if (equal == 0 || found != 0) {
                            value = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, 352), void **, 8), u8 *, 112);
                            M2C_FIELD(selector, u16 *, 92) += value;
                            if (value > best || (found && !equal)) {
                                *(Unk708Coord *)selected = *(Unk708Coord *)key;
                                best = value;
                            }
                        }
                    }
                } else
                    pair_vec_take_unordered(result2, (u8 *)selector + 68, i);
            }
        }
        M2C_FIELD(selector, u8 *, 66) = selected[0];
        M2C_FIELD(selector, u8 *, 67) = selected[1];
        M2C_FIELD(selector, u8 *, 108) = M2C_FIELD(selector, s32 *, 76) > 0;
        return;
    }
    if (M2C_FIELD(command, s32 *, 48) != 2)
        return;
    M2C_FIELD(selector, u8 *, 108) = 0;
    {
        void *t;
        t = get_current_ref();
        M2C_FIELD(selector, u8 *, 66) = M2C_FIELD(t, u8 *, 0);
        M2C_FIELD(selector, u8 *, 67) = M2C_FIELD(t, u8 *, 1);
    }
    isnull = same_unit_ref((u8 *)selector + 64, get_current_ref()) == 0;
    if (isnull)
        sim_patrol_command_set_query_ref(selector, get_current_ref());
    switch (M2C_FIELD(selector, s32 *, 32)) {
    case 0:
        break;
    case 1:
        if (!sim_command_mark_action_triggered(selector, 8, 3)) {
            M2C_FIELD(selector, s32 *, 104) = 0;
            sim_patrol_command_set_query_ref(selector, get_current_ref());
            M2C_FIELD(selector, s32 *, 32) = 3;
        }
        return;
    case 2:
        M2C_FIELD(selector, s32 *, 104) = 0;
        sim_patrol_command_set_query_ref(selector, get_current_ref());
        M2C_FIELD(selector, s32 *, 32) = 3;
        return;
    case 3:
        break;
    default:
        break;
    }
}

void sim_patrol_unit_acquire_target(void *cursor, void *target) {
    /*
     * State 1 ("acquire target") of the patrol entity-command state machine:
     * pick a reachable tile for `target` against the currently selected unit.
     * This has the SAME execution as sim_combat_unit_acquire_target (state 1 of
     * the combat state machine); it differs only in the state field and the
     * failure code (3 here, 4 there). Without an item it asks find_best_placement_tile for
     * a candidate; with one it builds a path grid and walks it. The failure
     * sequence (clear +104, sim_patrol_command_set_query_ref, state = 3, free the grid) and the
     * state-2 / state-1 returns are repeated verbatim in every branch. `unit`
     * is reused for the selected unit and then for the target tile's unit-info.
     */
    s32 get_unit_board_pos(void *, s32), get_selected_unit(void *), get_current_ref(void), sim_patrol_command_set_query_ref(), entity_info_has_no_target(void *), func_02071360(),
        entity_info_has_target(void *), catalog_get_part_offset(s32), find_best_placement_tile(), footprint_target_in_range(), board_pos_list_nearest_index(), func_020ef4b4(), step_toward_target_tile();
    void copy_byte_board_pos(void *, s32), vector2u8_init(void *), stack_pos_list_init(void *, s32), collect_footprint_area_positions(),
        stack_pos_list_destructor(void *);
    u8 targetPos[8], selectedTile[8], selectedPos[8], candidatePos[8], pathPos[8], pathGrid[160];
    void *unit;
    u32 searchWidth, searchRange;

    copy_byte_board_pos(targetPos, get_unit_board_pos(target, 0));
    unit = (void *)get_selected_unit((u8 *)cursor + 64);
    if (!unit) {
        M2C_FIELD(cursor, s32 *, 104) = 0;
        sim_patrol_command_set_query_ref(cursor, get_current_ref());
        M2C_FIELD(cursor, s32 *, 32) = 3;
        return;
    }
    copy_byte_board_pos(selectedTile, catalog_get_part_offset(M2C_FIELD(unit, s32 *, 224)));
    copy_byte_board_pos(selectedPos, get_unit_board_pos(unit, 0));
    vector2u8_init(candidatePos);
    if (entity_info_has_no_target(target)) {
        if (find_best_placement_tile(candidatePos, target, selectedTile, selectedPos, 1)) {
            if (candidatePos[4] == targetPos[4] && candidatePos[5] == targetPos[5]) {
                M2C_FIELD(cursor, s32 *, 32) = 2;
                return;
            }
            if (func_02071360(cursor, target, candidatePos, 2, 0)) {
                M2C_FIELD(cursor, s32 *, 32) = 1;
                return;
            }
            M2C_FIELD(cursor, s32 *, 104) = 0;
            sim_patrol_command_set_query_ref(cursor, get_current_ref());
            M2C_FIELD(cursor, s32 *, 32) = 3;
            return;
        } else {
            if (func_02071360(cursor, target, selectedPos, 2, 0)) {
                M2C_FIELD(cursor, s32 *, 32) = 1;
                return;
            }
            M2C_FIELD(cursor, s32 *, 104) = 0;
            sim_patrol_command_set_query_ref(cursor, get_current_ref());
            M2C_FIELD(cursor, s32 *, 32) = 3;
            return;
        }
    }
    if (!entity_info_has_target(target))
        return;
    unit = M2C_FIELD(M2C_FIELD(target, void **, 352), void **, 8);
    searchWidth = M2C_FIELD(unit, u8 *, 110);
    searchRange = M2C_FIELD(unit, u8 *, 111);
    if (footprint_target_in_range(selectedTile, selectedPos, targetPos, searchWidth, searchRange)) {
        M2C_FIELD(cursor, s32 *, 32) = 2;
        return;
    }
    stack_pos_list_init(pathGrid, 1);
    collect_footprint_area_positions(pathGrid, selectedTile, selectedPos);
    copy_byte_board_pos(pathPos, func_020ef4b4(pathGrid, board_pos_list_nearest_index(pathGrid, targetPos)));
    if (step_toward_target_tile(candidatePos, target, pathPos, searchRange, 1)) {
        if (candidatePos[4] == targetPos[4] && candidatePos[5] == targetPos[5]) {
            M2C_FIELD(cursor, s32 *, 32) = 2;
            stack_pos_list_destructor(pathGrid);
            return;
        }
        if (func_02071360(cursor, target, candidatePos, 2, 1)) {
            M2C_FIELD(cursor, s32 *, 32) = 1;
            stack_pos_list_destructor(pathGrid);
            return;
        }
        M2C_FIELD(cursor, s32 *, 104) = 0;
        sim_patrol_command_set_query_ref(cursor, get_current_ref());
        M2C_FIELD(cursor, s32 *, 32) = 3;
        stack_pos_list_destructor(pathGrid);
        return;
    } else if (func_02071360(cursor, target, selectedPos, 2, 1)) {
        M2C_FIELD(cursor, s32 *, 32) = 1;
        stack_pos_list_destructor(pathGrid);
        return;
    }
    M2C_FIELD(cursor, s32 *, 104) = 0;
    sim_patrol_command_set_query_ref(cursor, get_current_ref());
    M2C_FIELD(cursor, s32 *, 32) = 3;
    stack_pos_list_destructor(pathGrid);
}

void sim_patrol_entity_handle_action_variant_2(void *command, void *action) {
    s32 step;

    /* Handle the patrol entity command's variant-2 action (event 11): branch on
       the action's step/result at +44 to clear the pending move flag (+116) or
       the one-shot flag (+109), then set the command STATE (3 = current ref is
       the target, 2 = keep/committed, 4 = abort). No byte-identical twin: the
       sibling step handlers sim_combat_hold_entity_handle_action_variant_3, sim_combat_hold_entity_handle_action_variant_2, sim_combat_move_entity_handle_action_variant_11 and
       sim_patrol_entity_handle_action use different field offsets, state values
       and/or an extra same_unit_ref step, so none is the same execution. */
    step = M2C_FIELD(action, s32 *, PATROL_EVT_STEP);
    if (step == PATROL_STEP_IGNORE) {
        return;
    }
    if (step == PATROL_STEP_CLEAR_MOVE) {
        goto clear_move_step;
    }
    if (step != PATROL_STEP_RESOLVE) {
        goto abort;
    }

    if (M2C_FIELD(command, u8 *, PATROL_SAVE_U8_109) == 0) {
        return;
    }
    M2C_FIELD(command, u8 *, PATROL_SAVE_U8_109) = 0;
    M2C_FIELD(command, s32 *, PATROL_SAVE_BYTE112) = 6;
    if (same_unit_ref((u8 *)command + PATROL_CMD_TARGET, get_current_ref()) != 0) {
        M2C_FIELD(command, s32 *, PATROL_CMD_STATE) = 3;
        return;
    } else {
        M2C_FIELD(command, s32 *, PATROL_CMD_STATE) = 2;
        return;
    }

clear_move_step:
    if (M2C_FIELD(command, u8 *, PATROL_SAVE_U8_117) == 0) {
        M2C_FIELD(command, u8 *, PATROL_SAVE_U8_116) = 0;
    }
    if (M2C_FIELD(command, u8 *, PATROL_SAVE_U8_109) != 0) {
        M2C_FIELD(command, u8 *, PATROL_SAVE_U8_109) = 0;
        M2C_FIELD(command, s32 *, PATROL_SAVE_BYTE112) = 6;
        if (same_unit_ref((u8 *)command + PATROL_CMD_TARGET, get_current_ref()) != 0) {
            M2C_FIELD(command, s32 *, PATROL_CMD_STATE) = 3;
            return;
        } else {
            M2C_FIELD(command, s32 *, PATROL_CMD_STATE) = 2;
            return;
        }
    }
    if (M2C_FIELD(command, u8 *, PATROL_SAVE_U8_117) == 0) {
        M2C_FIELD(command, s32 *, PATROL_CMD_STATE) = 2;
    }
    return;

abort:
    M2C_FIELD(command, s32 *, PATROL_CMD_STATE) = 4;
}

void sim_patrol_follow_attack(void *command, M2C_UNK unit) {
    s32 sim_create_follow_attack_action(void *, M2C_UNK, void *);
    s32 can_actor_attack_ref(M2C_UNK, void *, M2C_UNK);
    M2C_UNK sim_enqueue_action(void *, s32);
    s32 selected_unit_exists_at(void *, s32);
    M2C_UNK sim_patrol_command_set_query_ref(void *, s32);
    s32 get_current_ref();
    /* Patrol command follow-attack step: if the stored target ref at +64 is no
       longer a selected unit, clear +104, retarget the current ref and set state 3;
       otherwise, if the unit cannot attack, set state 1; else queue a follow-attack
       action at the target. SAME EXECUTION: sim_combat_hold_position_follow_attack,
       sim_combat_stand_ground_follow_attack and sim_combat_move_follow_attack run the identical
       skeleton with different command offsets, follow-attack kinds and retarget helpers. */
    if (selected_unit_exists_at(command, command + PATROL_CMD_TARGET) == 0) {
        M2C_FIELD(command, s32 *, PATROL_SAVE_U32_104) = 0;
        sim_patrol_command_set_query_ref(command, get_current_ref());
        M2C_FIELD(command, s32 *, PATROL_CMD_STATE) = PATROL_CMD_STATE_RETARGET_CURRENT;
        return;
    }
    if (can_actor_attack_ref(unit, command + PATROL_CMD_TARGET, 255) == 0) {
        M2C_FIELD(command, s32 *, PATROL_CMD_STATE) = PATROL_CMD_STATE_RETARGET;
        return;
    }
    sim_enqueue_action(command, sim_create_follow_attack_action(command, SIM_FOLLOW_ATTACK_KIND_HOLD_POSITION, command + PATROL_CMD_TARGET));
}

void sim_patrol_command_apply_action(void *command, void *action) {
    s32 get_action_type(void *);
    void *get_unit_with_distinct_parent_at_queried_pos(void *);
    u32 actionKind = M2C_FIELD(action, u32 *, SIM_ACTION_KIND);
    void *targetUnit;

    /* React to an incoming action on a patrol command: clear the one-shot move
       flag, set the pending-action state, and resolve the command outcome/state
       (2 = target kept, 3 = retarget to the current ref, 4 = abort). Kinds 3/6
       and the failed kind 5 share the same retarget execution. */
    if (get_action_type(action) == 0) {
        switch (actionKind) {
        case 1:
            if (M2C_FIELD(command, u8 *, PATROL_SAVE_U8_109) == 0)
                return;
            M2C_FIELD(command, u8 *, PATROL_SAVE_U8_109) = 0;
            M2C_FIELD(command, s32 *, PATROL_SAVE_BYTE112) = 6;
            if (same_unit_ref((u8 *)command + PATROL_CMD_TARGET, get_current_ref()))
                M2C_FIELD(command, s32 *, PATROL_CMD_STATE) = 3;
            else
                M2C_FIELD(command, s32 *, PATROL_CMD_STATE) = 2;
            return;
        case 0:
            if (M2C_FIELD(command, u8 *, PATROL_SAVE_U8_109)) {
                M2C_FIELD(command, u8 *, PATROL_SAVE_U8_109) = 0;
                M2C_FIELD(command, s32 *, PATROL_SAVE_BYTE112) = 6;
            }
            M2C_FIELD(command, s32 *, PATROL_SAVE_U32_104) = 0;
            sim_patrol_command_set_query_ref(command, get_current_ref());
            M2C_FIELD(command, s32 *, PATROL_CMD_STATE) = 3;
            return;
        default:
            return;
        }
    }
    if (get_action_type(action) != 1)
        return;
    switch (actionKind) {
    case 2:
        M2C_FIELD(command, s32 *, PATROL_CMD_STATE) = 4;
        return;
    case 3:
    case 6:
        M2C_FIELD(command, s32 *, PATROL_SAVE_U32_104) = 0;
        sim_patrol_command_set_query_ref(command, get_current_ref());
        M2C_FIELD(command, s32 *, PATROL_CMD_STATE) = 3;
        return;
    case 4:
        M2C_FIELD(command, s32 *, PATROL_CMD_STATE) = 2;
        return;
    case 5:
        targetUnit = get_unit_with_distinct_parent_at_queried_pos((u8 *)command + PATROL_CMD_TARGET);
        if (targetUnit != NULL) {
            M2C_FIELD(command, s8 *, PATROL_SAVE_U8_108) = 1;
            M2C_FIELD(command, u8 *, PATROL_CMD_TARGET_X) = M2C_FIELD(targetUnit, u8 *, SIM_ENT_QUERY_TILE_X);
            M2C_FIELD(command, u8 *, PATROL_CMD_TARGET_Y) = M2C_FIELD(targetUnit, u8 *, SIM_ENT_QUERY_TILE_Y);
            M2C_FIELD(command, s32 *, PATROL_CMD_STATE) = 2;
            return;
        }
        M2C_FIELD(command, s32 *, PATROL_SAVE_U32_104) = 0;
        sim_patrol_command_set_query_ref(command, get_current_ref());
        M2C_FIELD(command, s32 *, PATROL_CMD_STATE) = 3;
        return;
    default:
        return;
    }
}
