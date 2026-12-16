/* 13 functions from 0x0206F584 to 0x02070560 (main), found by ds-decomp. */
#include "common.h"

static inline s32 identity32(s32 x) {
    return x;
}

#pragma cplusplus on
struct C0206f584V {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual s32 m11(void *arg);
};
#pragma cplusplus off

extern u8 empty_action_desc[];

#pragma cplusplus on
extern "C" void func_0206f584(struct C0206f584V *r6, void *r5) {
    s32 get_selected_unit(M2C_UNK);
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    void sim_patrol_select_target(void *, void *);
    void func_02070800(void *, void *);
    void sim_entity_command_prune_entity_listeners(void *, void *);
    s32 entity_command_all_listeners_flagged(void *, void *);
    void entity_command_listeners_release_all(void *);
    void *get_selectable_unit_at_queried_pos(void *);
    s32 pos_list_contains(void *, void *);
    void unit_pos_list_remove_ref(void *, void *);
    void *sim_command_find_action_by_id(void *, s32);
    s32 sim_patrol_next_waypoint_index(void *, s32);
    void sim_patrol_step_to_waypoint(void *, s32);
    void sim_patrol_unit_acquire_target(void *, void *);
    void sim_patrol_follow_attack(void *, void *);
    void sim_patrol_unit_wait_for_attack_end(void *, M2C_UNK);
    void sim_patrol_command_set_query_ref(void *, void *);
    s32 can_actor_attack_ref(s32, void *, s32);

    s32 r4;
    u8 *r7;
    s32 r8;
    s32 r9;
    s32 ff;
    u8 flag;
    u32 cond;

    r4 = get_selected_unit((M2C_UNK)((u8 *)r6 + 118));
    if (r4 == 0) {
        *(s32 *)((u8 *)r6 + 32) = 5;
    }

    if (r6->m11(r5) != 0) {
        return;
    }

    *(s32 *)((u8 *)r6 + 96) += 1;

    if (*(u8 *)((u8 *)r6 + 108) != 0) {
        cond = !same_unit_ref((u8 *)r6 + 66, get_current_ref());
        if (cond != 0) {
            sim_patrol_select_target(r6, r5);
        }
    }

    func_02070800(r6, r5);
    sim_entity_command_prune_entity_listeners(r6, r5);
    if (entity_command_all_listeners_flagged(r6, r5) == 0) {
        return;
    }

    entity_command_listeners_release_all(r6);

    if (*(volatile s32 *)((u8 *)r6 + 32) == 5) {
        void *obj = get_selectable_unit_at_queried_pos((u8 *)r6 + 64);
        if (obj != NULL && pos_list_contains((u8 *)obj + 460, (u8 *)r6 + 118) != 0) {
            unit_pos_list_remove_ref(obj, (u8 *)r6 + 118);
        }
        *(s32 *)((u8 *)r6 + 32) = 4;
        return;
    }

    flag = *(u8 *)((u8 *)r6 + 109);
    if (flag != 0) {
        if (sim_command_find_action_by_id(r6, 8) != NULL) {
            return;
        }
        if (sim_command_find_action_by_id(r6, 0) != NULL) {
            return;
        }
        *(s32 *)((u8 *)r6 + 32) = 3;
        *(u8 *)((u8 *)r6 + 109) = 0;
        *(s32 *)((u8 *)r6 + 112) = 6;
        return;
    }

    switch (*(volatile s32 *)((u8 *)r6 + 32)) {
    case 0:
        if (++*(u8 *)((u8 *)r6 + 116) >= 4) {
            *(s32 *)((u8 *)r6 + 60) = sim_patrol_next_waypoint_index(r6, *(s32 *)((u8 *)r6 + 60));
            *(u8 *)((u8 *)r6 + 116) = 0;
        } else {
            sim_patrol_step_to_waypoint(r6, (s32)r5);
        }
        return;
    case 1:
        if (flag != 0) {
            if (same_unit_ref((u8 *)r6 + 64, get_current_ref()) != 0) {
                return;
            }
        }
        if (++*(u8 *)((u8 *)r6 + 116) >= 4) {
            sim_patrol_command_set_query_ref(r6, get_current_ref());
            r8 = 0;
            *(u8 *)((u8 *)r6 + 116) = r8;
            if (*(s32 *)((u8 *)r6 + 76) > 1 && *(s32 *)((u8 *)r6 + 76) > 0) {
                r9 = r8;
                ff = 255;
                r7 = *(u8 **)((u8 *)r6 + 72 + (r9 - r8));
                do {
                    if (get_selected_unit((M2C_UNK)(r7 + r9)) != 0) {
                        if (can_actor_attack_ref(r4, r7 + r9, ff) != 0) {
                            sim_patrol_command_set_query_ref(r6, r7 + r9);
                            *(s32 *)((u8 *)r6 + 32) = 2;
                            return;
                        }
                    }
                    r8++;
                    r9 += 2;
                } while (r8 < *(s32 *)((u8 *)r6 + 76));
            }
            *(s32 *)((u8 *)r6 + 104) = 0;
            *(s32 *)((u8 *)r6 + 32) = 3;
        } else {
            sim_patrol_unit_acquire_target(r6, r5);
        }
        return;
    case 2:
        sim_patrol_follow_attack(r6, r5);
        return;
    case 3:
        sim_patrol_unit_wait_for_attack_end(r6, (M2C_UNK)r5);
        return;
    case 4:
    case 5:
    default:
        return;
    }
}

#pragma cplusplus on
/* Runs one patrol command for `unitEntity`: bumps the command tick counter,
 * optionally re-selects a target, then dispatches on its state (+32). Same
 * execution as func_0206f584 (the stale pre-rename copy of this very body);
 * sim_combat_move_entity_command_slot_09 looks similar but is NOT the same
 * execution (different field offsets, states and case logic). */
extern "C" void sim_patrol_entity_command_slot_09(struct C0206f584V *patrolCommand, void *unitEntity) {
    s32 get_selected_unit(M2C_UNK);
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    void sim_patrol_select_target(void *, void *);
    void func_02070800(void *, void *);
    void sim_entity_command_prune_entity_listeners(void *, void *);
    s32 entity_command_all_listeners_flagged(void *, void *);
    void entity_command_listeners_release_all(void *);
    void *get_selectable_unit_at_queried_pos(void *);
    s32 pos_list_contains(void *, void *);
    void unit_pos_list_remove_ref(void *, void *);
    void *sim_command_find_action_by_id(void *, s32);
    s32 sim_patrol_next_waypoint_index(void *, s32);
    void sim_patrol_step_to_waypoint(void *, s32);
    void sim_patrol_unit_acquire_target(void *, void *);
    void sim_patrol_follow_attack(void *, void *);
    void sim_patrol_unit_wait_for_attack_end(void *, M2C_UNK);
    void sim_patrol_command_set_query_ref(void *, void *);
    s32 can_actor_attack_ref(s32, void *, s32);

    s32 selectedUnit;
    u8 *posArray;
    s32 i;
    s32 posOffset;
    s32 reachRadius;
    u8 pendingMove;
    u32 shouldSelectTarget;

    selectedUnit = get_selected_unit((M2C_UNK)((u8 *)patrolCommand + 118));
    if (selectedUnit == 0) {
        *(s32 *)((u8 *)patrolCommand + 32) = 5;
    }

    if (patrolCommand->m11(unitEntity) != 0) {
        return;
    }

    *(s32 *)((u8 *)patrolCommand + 96) += 1;

    if (*(u8 *)((u8 *)patrolCommand + 108) != 0) {
        shouldSelectTarget = !same_unit_ref((u8 *)patrolCommand + 66, get_current_ref());
        if (shouldSelectTarget != 0) {
            sim_patrol_select_target(patrolCommand, unitEntity);
        }
    }

    func_02070800(patrolCommand, unitEntity);
    sim_entity_command_prune_entity_listeners(patrolCommand, unitEntity);
    if (entity_command_all_listeners_flagged(patrolCommand, unitEntity) == 0) {
        return;
    }

    entity_command_listeners_release_all(patrolCommand);

    if (*(volatile s32 *)((u8 *)patrolCommand + 32) == 5) {
        void *obj = get_selectable_unit_at_queried_pos((u8 *)patrolCommand + 64);
        if (obj != NULL && pos_list_contains((u8 *)obj + 460, (u8 *)patrolCommand + 118) != 0) {
            unit_pos_list_remove_ref(obj, (u8 *)patrolCommand + 118);
        }
        *(s32 *)((u8 *)patrolCommand + 32) = 4;
        return;
    }

    pendingMove = *(u8 *)((u8 *)patrolCommand + 109);
    if (pendingMove != 0) {
        if (sim_command_find_action_by_id(patrolCommand, 8) != NULL) {
            return;
        }
        if (sim_command_find_action_by_id(patrolCommand, 0) != NULL) {
            return;
        }
        *(s32 *)((u8 *)patrolCommand + 32) = 3;
        *(u8 *)((u8 *)patrolCommand + 109) = 0;
        *(s32 *)((u8 *)patrolCommand + 112) = 6;
        return;
    }

    switch (*(volatile s32 *)((u8 *)patrolCommand + 32)) {
    case 0:
        if (++*(u8 *)((u8 *)patrolCommand + 116) >= 4) {
            *(s32 *)((u8 *)patrolCommand + 60) = sim_patrol_next_waypoint_index(patrolCommand, *(s32 *)((u8 *)patrolCommand + 60));
            *(u8 *)((u8 *)patrolCommand + 116) = 0;
        } else {
            sim_patrol_step_to_waypoint(patrolCommand, (s32)unitEntity);
        }
        return;
    case 1:
        if (pendingMove != 0) {
            if (same_unit_ref((u8 *)patrolCommand + 64, get_current_ref()) != 0) {
                return;
            }
        }
        if (++*(u8 *)((u8 *)patrolCommand + 116) >= 4) {
            sim_patrol_command_set_query_ref(patrolCommand, get_current_ref());
            i = 0;
            *(u8 *)((u8 *)patrolCommand + 116) = i;
            if (*(s32 *)((u8 *)patrolCommand + 76) > 1 && *(s32 *)((u8 *)patrolCommand + 76) > 0) {
                posOffset = i;
                reachRadius = 255;
                do {
                    posArray = *(u8 * volatile *)((u8 *)patrolCommand + 72);
                    if (get_selected_unit((M2C_UNK)(posArray + posOffset)) != 0) {
                        if (can_actor_attack_ref(selectedUnit, posArray + posOffset, reachRadius) != 0) {
                            sim_patrol_command_set_query_ref(patrolCommand, posArray + posOffset);
                            *(s32 *)((u8 *)patrolCommand + 32) = 2;
                            return;
                        }
                    }
                    i++;
                    posOffset += 2;
                } while (i < *(s32 *)((u8 *)patrolCommand + 76));
            }
            *(s32 *)((u8 *)patrolCommand + 104) = 0;
            *(s32 *)((u8 *)patrolCommand + 32) = 3;
        } else {
            sim_patrol_unit_acquire_target(patrolCommand, unitEntity);
        }
        return;
    case 2:
        sim_patrol_follow_attack(patrolCommand, unitEntity);
        return;
    case 3:
        sim_patrol_unit_wait_for_attack_end(patrolCommand, (M2C_UNK)unitEntity);
        return;
    case 4:
    case 5:
    default:
        return;
    }
}

extern "C" s32 sim_patrol_entity_command_slot_10(struct C0206f584V *patrolCommand, void *event) {
    s32 entity_command_all_listeners_accept(void *, void *);
    /* Vtable slot 10, the patrol command's release / can-run query: promote a
     * state below abort (4) to query-target (5), then return 1 only when every
     * listener accepts `event` and the command's m11 predicate accepts it.
     * SAME EXECUTION: the other sim_*_entity_command_slot_10 release queries
     * (research_upgrade, repair_structure, produce_unit) run this identical
     * skeleton with different state thresholds and offsets; no byte twin. */
    if (*(s32 *)((u8 *)patrolCommand + PATROL_CMD_STATE) < PATROL_CMD_STATE_ABORT)
        *(s32 *)((u8 *)patrolCommand + PATROL_CMD_STATE) = PATROL_CMD_STATE_QUERY_TARGET;
    if (entity_command_all_listeners_accept(patrolCommand, event) != 0) {
        if (patrolCommand->m11(event) != 0)
            return 1;
    }
    return 0;
}
#pragma cplusplus off

#pragma cplusplus off
/* Vtable slot 11 (release predicate, queried by slot_10): agree to drop this
 * patrol command only when every listener has flagged it and its state has
 * reached the abort terminal state (PATROL_CMD_STATE_ABORT). SAME EXECUTION as
 * the other sim_*_entity_command_slot_11 release queries, which run the same
 * flagged/state-check shape with different terminal-state constants. */
s32 sim_patrol_entity_command_slot_11(void *patrolCommand) {
    s32 entity_command_all_listeners_flagged();
    if ((entity_command_all_listeners_flagged() != 0) && (M2C_FIELD(patrolCommand, s32 *, PATROL_CMD_STATE) == PATROL_CMD_STATE_ABORT)) {
        return 1;
    }
    return 0;
}

/* Vtable slot 01 of the patrol entity command: tail-call the patrol
 * command update routine func_020709bc. The virtual call's arguments,
 * including `this`, pass through untouched in the argument registers.
 * NOTE (same execution): same one-instruction tail-call thunk shape as
 * sim_combat_move_entity_command_slot_01 (forwards to sim_combat_move_pick_target),
 * sim_combat_stand_ground_entity_command_slot_01 (forwards to
 * sim_combat_stand_ground_pick_target), sim_combat_hold_position_finish_action,
 * shop_menu_command_slot_01_noop and
 * sim_harvest_engineer_entity_command_slot_01; only the callee differs. */
void sim_patrol_entity_command_slot_01(void) {
    M2C_UNK func_020709bc();
    func_020709bc();
}

// Handles one command for a patrol entity. `command` selects the action,
// `params` is the command payload (its +16 byte is the action variant), and
// `arg3` is unused. Cases 10/11 move or interact with the selected unit, case 1
// advances the target-selection counter, and case 0 dispatches two more
// variants. No sibling in this file executes the same logic.
void sim_patrol_entity_command_slot_00(void *arg0, s32 arg1, void *arg2, s32 arg3) {
    s32 get_selected_unit(M2C_UNK);
    s32 sim_action_get_referenced_entity(s32);
    s32 get_pos_tile_type(void *);
    s32 sim_command_mark_action_triggered(void *, s32, s32);
    void stack_pos_list_init(void *, s32);
    s32 catalog_get_part_offset(s32);
    s32 get_unit_board_pos(M2C_UNK, M2C_UNK);
    void collect_footprint_border_positions(void *, s32, s32);
    void pos_list_init(void *, s32);
    void collect_path_tiles_for_team(s32, void *, void *, void *, void *);
    s32 pos_list_inline_contains(void *, void *);
    s32 pos_list_count(void *);
    s32 pos_list_get_ref(void *, s32);
    s32 pos_list_contains(void *, void *);
    void sim_patrol_command_set_query_ref(void *, void *);
    void stack_array_entity_ref_slot_00(void *);
    void stack_pos_list_destructor(void *);
    s32 entity_info_has_target(void);
    void *get_current_ref(void);
    void sim_patrol_entity_handle_action_variant_2(void *, void *);
    void sim_patrol_entity_handle_action(void *, void *);
    void sim_patrol_command_apply_action(void *, void *);
    extern u8 g_entity_query_filter;
    extern s32 g_field_manager;
    u8 path[160], unitBuf[12], entities[64], mode[4];
    s32 result, selected, subType, unit, found, index;
    u8 cVar1;
    switch (arg1) {
    case 10:
        selected = get_selected_unit((M2C_UNK)((u8 *)arg0 + 118));
        if (!selected)
            return;
        if (((u8 *)arg2)[16] == 3) {
            selected = sim_action_get_referenced_entity(*(s32 *)((u8 *)arg2 + 24));
            make_global_pos_query(unitBuf, (void *)selected);
            result = get_pos_tile_type(unitBuf);
            if (result != 1)
                return;
            result = sim_command_mark_action_triggered(arg0, 8, 0);
            if (result) {
                ((u8 *)arg0)[124] = ((u8 *)selected)[4];
                ((u8 *)arg0)[125] = ((u8 *)selected)[5];
            }
            return;
        }
        if (((u8 *)arg2)[16] != 2)
            return;
        stack_pos_list_init(path, 1);
        unit = catalog_get_part_offset(*(s32 *)((u8 *)selected + 224));
        subType = get_unit_board_pos((M2C_UNK)selected, 0);
        collect_footprint_border_positions(path, unit, subType);
        pos_list_init(entities, 1);
        mode[0] = g_entity_query_filter;
        collect_path_tiles_for_team(g_field_manager, entities, path, mode, (u8 *)selected + 228);
        found = 0;
        if (pos_list_inline_contains(entities, (u8 *)arg0 + 64))
            found = 1;
        else if ((index = found, pos_list_count(entities)) > 0) {
            do {
                unit = pos_list_get_ref(entities, index);
                selected = pos_list_contains((u8 *)arg0 + 68, (void *)unit);
                if (selected) {
                    sim_patrol_command_set_query_ref(arg0, (void *)unit);
                    found = 1;
                    break;
                }
                index++;
                selected = pos_list_count(entities);
            } while (index < selected);
        }
        if (found) {
            if (sim_command_mark_action_triggered(arg0, 8, 2)) {
                stack_array_entity_ref_slot_00(entities);
                stack_pos_list_destructor(path);
                return;
            }
            *(s32 *)((u8 *)arg0 + 32) = 2;
            stack_array_entity_ref_slot_00(entities);
            stack_pos_list_destructor(path);
            return;
        }
        stack_array_entity_ref_slot_00(entities);
        stack_pos_list_destructor(path);
        return;
    case 11:
        switch (((u8 *)arg2)[16]) {
        case 2:
            sim_patrol_entity_handle_action_variant_2(arg0, arg2);
            return;
        case 3:
            sim_patrol_entity_handle_action(arg0, arg2);
            return;
        default:
            return;
        }
    case 1:
        selected = get_selected_unit((M2C_UNK)((u8 *)arg0 + 118));
        if (!selected)
            return;
        if (!entity_info_has_target())
            return;
        selected = get_selected_unit((M2C_UNK)((u8 *)arg0 + 64));
        if (!selected)
            return;
        if (++((u8 *)arg0)[130] < 3)
            return;
        if (pos_list_contains((u8 *)selected + 460, (u8 *)arg0 + 118))
            return;
        ((u8 *)arg0)[128] = ((u8 *)arg0)[64];
        ((u8 *)arg0)[129] = ((u8 *)arg0)[65];
        sim_patrol_command_set_query_ref(arg0, get_current_ref());
        if (!sim_command_mark_action_triggered(arg0, 0, 3))
            *(s32 *)((u8 *)arg0 + 32) = 3;
        return;
    case 0:
        switch (((u8 *)arg2)[16]) {
        case 4:
            sim_patrol_command_apply_action(arg0, arg2);
            return;
        case 5:
            sim_patrol_entity_handle_action(arg0, arg2);
            return;
        default:
            return;
        }
    default:
        return;
    }
}

s32 sim_patrol_next_waypoint_index(void *patrol, s32 waypointIndex) {
    s32 lastIndex;

    /* Advance a patrol command's waypoint index, wrapping to 0 after the last
     * waypoint and returning an invalid sentinel for a negative input. NOTE (same
     * execution): the slot-00 handler, sim_patrol_step_to_waypoint and the
     * save/load helpers all advance the index through this helper; no byte-identical twin. */
    if (waypointIndex < 0) {
        return SIM_PATROL_WAYPOINT_NONE;
    }
    lastIndex = ((PatrolCommand *)patrol)->waypointCount - 1;
    waypointIndex = waypointIndex + 1;
    if (waypointIndex > lastIndex) {
        waypointIndex = 0;
    }
    return waypointIndex;
}

s32 func_0206fc68(void *arg0, M2C_UNK arg1) {
    M2C_UNK fx_copy(s32 *, s32 *);
    s32 fx_less(s32 *, s32 *);
    s32 get_unit_board_pos(M2C_UNK, M2C_UNK);
    M2C_UNK copy_byte_board_pos(s32 *, s32);
    M2C_UNK board_pos_distance_sq(s32 *, s32 *, s32);
    s32 sp10[2];
    s32 spC;
    s32 sp8;
    s32 sp4;
    s32 sp0;
    s32 var_r6;
    s32 var_r7;
    s32 var_r8;
    s32 var_r9;

    // Same execution as the original: pick the nearest patrol-board point
    // that beats the current fixed-point distance; skip null entries and
    // non-positive count lists, returning the index of the best one.
    copy_byte_board_pos(sp10, get_unit_board_pos(arg1, 0));
    spC = -4096;
    var_r6 = -4096 >> 12;
    var_r7 = 0;
    if ((s32) M2C_FIELD(arg0, s32 *, 44) > 0) {
        var_r9 = 0;
        do {
            board_pos_distance_sq(&sp8, sp10, M2C_FIELD(arg0, s32 *, 40) + var_r9);
            var_r8 = 1;
            {
                register s32 check = spC;
                if (check >= 0) {
                    sp4 = check;
                    if (fx_less(&sp8, &sp4) == 0) {
                        var_r8 = 0;
                    }
                }
            }
            if (var_r8 != 0) {
                sp0 = sp8;
                fx_copy(&spC, &sp0);
                var_r6 = var_r7;
            }
            var_r7 += 1;
            var_r9 += 8;
        } while (var_r7 < (s32) M2C_FIELD(arg0, s32 *, 44));
    }
    return var_r6;
}

/* Projects `queryPos` onto the board-position segment between two waypoints of
 * `entity` (indices `startIndex`/`endIndex`, +40 holds the waypoint array) and
 * writes the nearest point to `outPos`, using 12.12 fixed point: a non-positive
 * dot product selects the start, one past the segment length selects the end,
 * otherwise the perpendicular foot. No other function has the same execution. */
void closest_point_on_board_segment(void *outPos, void *entity, void *queryPos, s32 startIndex, s32 endIndex) {
    void board_pos_delta(void *, void *, void *);
    void vector2f_init_xy(void *, void *, void *);
    void fixed_vec2_dot(void *, void *, void *);
    s32 fx_less_equal(void *, void *);
    s32 copy_byte_board_pos(s32 *, s32);
    void vec2_magnitude(void *, void *);
    void fx_div(void *, void *, void *);
    s32 fx_greater_equal(void *, void *);
    void fx_pos_init_from_entity(void *, void *);
    void vec2_normalize(void *);
    void vec2_scale(void *, void *, void *);
    void vec2_add(void *, void *, void *);
    void init_byte_board_pos(void *, s32, s32);
    s32 segDir[3];
    s32 toQuery[3];
    s32 unitDir[3];
    s32 scaledDir[3];
    s32 projected[3];
    s32 startVec[3];
    s32 segDelta[2];
    s32 queryDelta[2];
    s32 dot;
    s32 segLen;
    s32 projDist;
    s32 result[2];
    s32 segDx, segDy, queryDx, queryDy, zero, segLenCopy, startX, startY;
    u8 *base = *(u8 **)((u8 *)entity + 40);
    u8 *start = base + startIndex * 8;
    u8 *end = base + endIndex * 8;
    board_pos_delta(segDelta, end, start);
    board_pos_delta(queryDelta, queryPos, start);
    segDx = (s32) * (s16 *)((u8 *)segDelta + 4) << 12;
    segDy = (s32) * (s16 *)((u8 *)segDelta + 6) << 12;
    vector2f_init_xy(segDir, &segDx, &segDy);
    queryDx = (s32) * (s16 *)((u8 *)queryDelta + 4) << 12;
    queryDy = (s32) * (s16 *)((u8 *)queryDelta + 6) << 12;
    vector2f_init_xy(toQuery, &queryDx, &queryDy);
    fixed_vec2_dot(&dot, toQuery, segDir);
    zero = 0;
    if (fx_less_equal(&dot, &zero)) {
        copy_byte_board_pos((s32 *)outPos, (s32)start);
        return;
    }
    vec2_magnitude(&segLen, segDir);
    fx_div(&projDist, &dot, &segLen);
    segLenCopy = segLen;
    if (fx_greater_equal(&projDist, &segLenCopy)) {
        copy_byte_board_pos((s32 *)outPos, (s32)end);
        return;
    }
    fx_pos_init_from_entity(unitDir, segDir);
    vec2_normalize(unitDir);
    vec2_scale(scaledDir, unitDir, &projDist);
    startX = (s32)start[4] << 12;
    startY = (s32)start[5] << 12;
    vector2f_init_xy(startVec, &startX, &startY);
    vec2_add(projected, scaledDir, startVec);
    init_byte_board_pos(result, (*(s32 *)((u8 *)projected + 4) >> 12) & 255, (*(s32 *)((u8 *)projected + 8) >> 12) & 255);
    copy_byte_board_pos((s32 *)outPos, (s32)result);
}

/* Patrol-command guard: return 1 when a selectable unit resolves at the board ref,
 * otherwise 0. The command argument is unused; only the ref reaches the resolver.
 * SAME EXECUTION: byte-identical twins of this body are selected_unit_ref_exists
 * (main_020643C8.c), stand_ground_selected_unit_exists_at (main_02066DB4.c) and
 * sim_unit_id_is_valid (main_02062788.c) - all just test get_selected_unit. */
s32 selected_unit_exists_at(M2C_UNK command, M2C_UNK unitRef) {
    s32 get_selected_unit(M2C_UNK);
    if (get_selected_unit(unitRef) != 0) {
        return 1;
    }
    return 0;
}

/* Patrol command: choose a target entity for the command's target slot and
 * transition the command to state 2 on success. Same execution as
 * sim_combat_unit_select_target and sim_combat_stand_ground_select_target. */
void sim_patrol_select_target(void *patrolCommand, void *unitEntity) {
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

    if ((u32)(M2C_FIELD(patrolCommand, s32 *, 32) - 4) <= 1U) {
        return;
    }
    M2C_FIELD(patrolCommand, s8 *, 108) = 0;
    targetEntity = get_selectable_unit_at_queried_pos((u8 *)patrolCommand + 64);
    if ((same_unit_ref((u8 *)patrolCommand + 64, get_current_ref()) != 0) || (targetEntity == NULL)) {
        sim_patrol_command_set_query_ref(patrolCommand, (u8 *)patrolCommand + 66);
        if (sim_command_mark_action_triggered(patrolCommand, 14, 2) == 0) {
            M2C_FIELD(patrolCommand, s32 *, 32) = 2;
        }
        return;
    }
    if (pos_list_contains((u8 *)patrolCommand + 68, (u8 *)patrolCommand + 64) == 0) {
        sim_patrol_command_set_query_ref(patrolCommand, (u8 *)patrolCommand + 66);
        if (sim_command_mark_action_triggered(patrolCommand, 14, 2) == 0) {
            M2C_FIELD(patrolCommand, s32 *, 32) = 2;
        }
        return;
    }
    if ((same_unit_ref((u8 *)patrolCommand + 64, (u8 *)patrolCommand + 66) != 0) && (has_distinct_parent_ref(targetEntity) == 0)) {
        activeEntity = get_current_ref();
        M2C_FIELD(patrolCommand, u8 *, 66) = (u8)M2C_FIELD(activeEntity, u8 *, 0);
        M2C_FIELD(patrolCommand, u8 *, 67) = (u8)M2C_FIELD(activeEntity, u8 *, 1);
        return;
    }
    pairEntity = (void *)get_selected_unit((u8 *)patrolCommand + 66);
    if (pairEntity == NULL) {
        return;
    }
    actorHeight = (s32)M2C_FIELD(unitEntity, u16 *, 416);
    targetHeight = M2C_FIELD(targetEntity, u16 *, 416);
    pairHeight = (s32)M2C_FIELD(pairEntity, u16 *, 416);
    actorReachesTarget = can_actor_attack_ref(unitEntity, (u8 *)patrolCommand + 64, 255);
    actorReachesPair = can_actor_attack_ref(unitEntity, (u8 *)patrolCommand + 66, 255);
    actorHasMoveFlag = M2C_FIELD(unitEntity, s32 *, 468) > 0;
    targetDistanceRaw = unit_pair_stat_vs_entity(unitEntity, targetEntity);
    targetDistance = targetDistanceRaw;
    targetHeightRatio = s32_divmod(targetHeight, targetDistance);
    if ((s32)(targetHeightRatio * targetDistanceRaw) < (s32)targetHeight) {
        targetHeightRatio++;
    }
    if (actorReachesTarget && !actorReachesPair) {
        return;
    }
    if ((has_distinct_parent_ref(targetEntity) == 0) && (actorReachesTarget || !actorReachesPair)) {
        if (!actorHasMoveFlag) {
            if ((u32)targetHeightRatio < 3U) {
                return;
            }
            goto accept_target;
        }
        if (pos_list_contains((u8 *)unitEntity + 460, (u8 *)patrolCommand + 64) != 0) {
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
        if ((u32)pairHeightRatio < ((u32)(actorHeightAngleRaw * 16) >> 16)) {
            heightCheckPassed = 1;
        } else {
            heightCheckPassed = 0;
        }
        if (can_actor_attack_ref(unitEntity, (u8 *)patrolCommand + 64, 255) != 0) {
            if (!heightCheckPassed) {
                return;
            }
            if ((s32)s32_divmod(M2C_FIELD(patrolCommand, u16 *, 92),
                                   M2C_FIELD(M2C_FIELD(M2C_FIELD(pairEntity, void **, 352), void **, 8), u8 *, 112)) > 3) {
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
        if (targetTileKindInBand && !heightCheckPassed) {
            pairTileKind = M2C_FIELD(M2C_FIELD(M2C_FIELD(pairEntity, void **, 352), void **, 8), u8 *, 92);
            if ((pairTileKind != 13) && (pairTileKind != 14) && (pairTileKind != 15)) {
                return;
            }
        }
        goto accept_target;
    }
accept_target:
    sim_patrol_command_set_query_ref(patrolCommand, (u8 *)patrolCommand + 66);
    if (sim_command_mark_action_triggered(patrolCommand, 14, 2) == 0) {
        M2C_FIELD(patrolCommand, s32 *, 32) = 2;
    }
}

/* Marks a patrol command's queued actions as triggered: for action id 8 (timer/attack)
 * or 0 (move), and for the ANY wildcard, sets the found action-entry's triggered byte,
 * the command's one-shot flag (+109) and its action state (+112) to `value`. Returns 1
 * if any action entry was found, 0 otherwise. SAME EXECUTION as
 * shop_menu_mark_action_triggered, sim_combat_hold_command_mark_action_triggered and
 * sim_combat_move_command_mark_action_triggered: identical control flow, differing only
 * in which command field offsets are written (here +109/+112). */
s32 sim_command_mark_action_triggered(void *command, s32 actionId, s32 value) {
    void *sim_command_find_action_by_id(void *, M2C_UNK);
    s32 handled;
    void *timerAction;
    void *moveAction;

    handled = 0;
    if ((actionId != SIM_TIMER_ACTION_ID) && (actionId != SIM_ACTION_ID_ANY)) {

    } else {
        timerAction = sim_command_find_action_by_id(command, SIM_TIMER_ACTION_ID);
        if (timerAction != NULL) {
            handled = 1;
            M2C_FIELD(timerAction, s8 *, 17) = 1;
            M2C_FIELD(command, s8 *, PATROL_SAVE_U8_109) = 1;
            M2C_FIELD(command, s32 *, PATROL_SAVE_BYTE112) = value;
        }
    }
    if ((actionId != 0) && (actionId != SIM_ACTION_ID_ANY)) {

    } else {
        moveAction = sim_command_find_action_by_id(command, 0);
        if (moveAction != NULL) {
            handled = 1;
            M2C_FIELD(moveAction, s8 *, 17) = 1;
            M2C_FIELD(command, s8 *, PATROL_SAVE_U8_109) = 1;
            M2C_FIELD(command, s32 *, PATROL_SAVE_BYTE112) = value;
        }
    }
    return handled;
}

void sim_patrol_unit_wait_for_attack_end(void *command, M2C_UNK entity) {
    M2C_UNK entity_release_command(M2C_UNK);
    /* Release the command entity, arm the attack wait on its first tick, and once
     * ATTACK_WAIT_FRAMES frames have passed put the patrol command back into the
     * approach state. NOTE (same execution): sim_combat_unit_wait_for_attack_end
     * runs the identical release / latch / timeout walk, with other field offsets
     * and a 20-frame timeout. */
    entity_release_command(entity);
    if (M2C_FIELD(command, s32 *, SIM_PATROL_COMMAND_WAIT_START) == 0) {
        M2C_FIELD(command, s32 *, SIM_PATROL_COMMAND_WAIT_START) = (s32)M2C_FIELD(command, s32 *, SIM_PATROL_COMMAND_FRAME);
    }
    if ((u32)(M2C_FIELD(command, s32 *, SIM_PATROL_COMMAND_FRAME) - M2C_FIELD(command, s32 *, SIM_PATROL_COMMAND_WAIT_START)) >= SIM_PATROL_ATTACK_WAIT_FRAMES) {
        M2C_FIELD(command, s32 *, SIM_PATROL_COMMAND_STATE) = SIM_PATROL_ST_APPROACH;
        M2C_FIELD(command, s32 *, SIM_PATROL_COMMAND_WAIT_START) = 0;
    }
}

/* State-0 patrol step: if the command has a pending action position, spawn the
 * effect for a type-1 tile there or clear the position; otherwise advance the
 * waypoint index when the unit is on or adjacent to the current waypoint, then
 * request a move toward it and reset the command state. No sibling in this
 * file runs the same body. */
void sim_patrol_step_to_waypoint(void *patrol, s32 unit) {
    s32 sim_create_fixed_attack_action(void *, s32, void *);
    s32 get_unit_board_pos(s32, s32);
    s32 make_global_pos_query(void *, void *);
    s32 get_pos_tile_type(void *);
    s32 sim_enqueue_action(void *, s32);
    s32 sim_patrol_next_waypoint_index(void *, s32);
    s32 copy_byte_board_pos(s32 *, s32);
    s32 board_pos_adjacent(void *, void *);
    s32 func_02071360(void *, s32, void *, s32, s32);
    PatrolCommand *cmd = (PatrolCommand *)patrol;
    u8 actionTilePos[12];
    u8 unitPos[8];
    u8 waypointPos[8];
    u8 *waypoint;
    if ((cmd->actionPos.x != empty_action_desc[4]) || (cmd->actionPos.y != empty_action_desc[5])) {
        make_global_pos_query(actionTilePos, (u8 *)&cmd->actionPos);
        if (get_pos_tile_type(actionTilePos) == 1) {
            sim_enqueue_action(patrol, sim_create_fixed_attack_action(patrol, 5, (u8 *)&cmd->actionPos));
            return;
        }
        cmd->actionPos.x = empty_action_desc[4];
        cmd->actionPos.y = empty_action_desc[5];
    }
    copy_byte_board_pos((s32 *)unitPos, get_unit_board_pos(unit, 0));
    copy_byte_board_pos((s32 *)waypointPos, cmd->waypoints + cmd->waypointIndex * 8);
    if ((unitPos[4] == waypointPos[4]) && (unitPos[5] == waypointPos[5])) {
        cmd->waypointIndex = sim_patrol_next_waypoint_index(patrol, cmd->waypointIndex);
        waypoint = (u8 *)cmd->waypoints + cmd->waypointIndex * 8;
        waypointPos[4] = waypoint[4];
        waypointPos[5] = waypoint[5];
    } else if ((cmd->waypointTimer > 2) && board_pos_adjacent(unitPos, waypointPos)) {
        cmd->waypointIndex = sim_patrol_next_waypoint_index(patrol, cmd->waypointIndex);
        waypoint = (u8 *)cmd->waypoints + cmd->waypointIndex * 8;
        waypointPos[4] = waypoint[4];
        waypointPos[5] = waypoint[5];
        cmd->waypointTimer = 0;
    }
    if (func_02071360(patrol, unit, waypointPos, 3, 0) == 0) {
        cmd->waypointIndex = sim_patrol_next_waypoint_index(patrol, cmd->waypointIndex);
        cmd->state = 0;
        return;
    }
    cmd->state = 0;
}
