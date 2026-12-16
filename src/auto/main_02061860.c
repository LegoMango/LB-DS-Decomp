/* 19 functions from 0x02061860 to 0x02062788 (main), found by ds-decomp. */
/* Combat AI target evaluation, hit resolution and the combat-component constructor/destructor. */
#include "common.h"

/* Combat AI: decide whether `target` can be attacked and store the verdict
 * (0 = no attack / already on the target tile, 1 = attack) in combat+COMBAT_RESULT.
 * Targets whose entity-info kind is 7..19 are rejected outright. A target with the
 * special kind 65535 is handled by the adjacent-tile search (find_best_placement_tile); all
 * other targets use the area/tile-list search (footprint_target_in_range, collect_footprint_area_positions,
 * step_toward_target_tile) to pick an approach tile. Both paths finish through
 * sim_attack_try_move_and_attack. Note: entity_info_has_no_target / entity_info_has_target are
 * complementary tests of one field, and the stack-array element accessors
 * func_020ef4b4 / board_pos_list_get_ref have identical execution. */
void sim_attack_evaluate_target(void *combat, void *target, int unused0, int unused1) {
    s32 get_unit_board_pos(void *, s32), get_selected_unit(void *), catalog_get_part_offset(void *), entity_info_has_no_target(M2C_UNK), entity_info_has_target(M2C_UNK),
        find_best_placement_tile(), footprint_target_in_range(), board_pos_list_nearest_index(), func_020ef4b4(), step_toward_target_tile();
    void copy_byte_board_pos(void *, s32), vector2u8_init(void *), init_byte_board_pos(void *, s32, s32), stack_pos_list_init(void *, s32), collect_footprint_area_positions(),
        stack_pos_list_destructor(void *);
    u8 foundPos[8], areaSize[8], originPos[8], pathPos[8], oneByOne[8], pathTiles[160];
    void *entity;
    u32 searchRadius;
    int allowBlocked, targetInvalid;
    switch (M2C_FIELD(M2C_FIELD(M2C_FIELD(target, void **, 352), void **, 8), u8 *, 92)) {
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
        targetInvalid = 1;
        break;
    default:
        targetInvalid = 0;
        break;
    }
    if (targetInvalid) {
        M2C_FIELD(combat, s32 *, COMBAT_RESULT) = 0;
        return;
    }
    vector2u8_init(foundPos);
    vector2u8_init(areaSize);
    vector2u8_init(originPos);
    allowBlocked = 1;
    switch (M2C_FIELD(combat, s32 *, COMBAT_MODE)) {
    case 1:
        entity = (void *)get_selected_unit((u8 *)combat + COMBAT_SELECTED);
        if (entity) {
            u8 *vec = (u8 *)catalog_get_part_offset(M2C_FIELD(entity, void **, 224));
            areaSize[4] = vec[4];
            areaSize[5] = vec[5];
            vec = (u8 *)get_unit_board_pos(entity, 0);
            originPos[4] = vec[4];
            originPos[5] = vec[5];
        }
        break;
    case 0:
        init_byte_board_pos(oneByOne, 1, 1);
        areaSize[4] = oneByOne[4];
        areaSize[5] = oneByOne[5];
        originPos[4] = M2C_FIELD(combat, u8 *, COMBAT_OWN_POS);
        originPos[5] = M2C_FIELD(combat, u8 *, COMBAT_OWN_POS + 1);
        allowBlocked = 0;
        break;
    }
    if (entity_info_has_no_target(target)) {
        if (find_best_placement_tile(foundPos, target, areaSize, originPos, allowBlocked)) {
            entity = (void *)get_unit_board_pos(target, 0);
            if (foundPos[4] == ((u8 *)entity)[4] && foundPos[5] == ((u8 *)entity)[5]) {
                M2C_FIELD(combat, s32 *, COMBAT_RESULT) = 0;
                return;
            }
            if (sim_attack_try_move_and_attack(combat, target, foundPos, 1)) {
                M2C_FIELD(combat, s32 *, COMBAT_RESULT) = 1;
                return;
            }
            M2C_FIELD(combat, s32 *, COMBAT_RESULT) = 0;
            return;
        }
        if (sim_attack_try_move_and_attack(combat, target, originPos, 1)) {
            M2C_FIELD(combat, s32 *, COMBAT_RESULT) = 1;
            return;
        }
        M2C_FIELD(combat, s32 *, COMBAT_RESULT) = 0;
        return;
    }
    if (!entity_info_has_target(target))
        return;
    entity = M2C_FIELD(M2C_FIELD(target, void **, 352), void **, 8);
    searchRadius = M2C_FIELD(entity, u8 *, 111);
    if (footprint_target_in_range(areaSize, originPos, get_unit_board_pos(target, 0), M2C_FIELD(entity, u8 *, 110), searchRadius)) {
        M2C_FIELD(combat, s32 *, COMBAT_RESULT) = 0;
        return;
    }
    stack_pos_list_init(pathTiles, 1);
    collect_footprint_area_positions(pathTiles, areaSize, originPos);
    copy_byte_board_pos(pathPos, func_020ef4b4(pathTiles, board_pos_list_nearest_index(pathTiles, get_unit_board_pos(target, 0))));
    if (step_toward_target_tile(foundPos, target, pathPos, searchRadius, allowBlocked)) {
        entity = (void *)get_unit_board_pos(target, 0);
        if (foundPos[4] == ((u8 *)entity)[4] && foundPos[5] == ((u8 *)entity)[5]) {
            M2C_FIELD(combat, s32 *, COMBAT_RESULT) = 0;
            stack_pos_list_destructor(pathTiles);
            return;
        }
        if (sim_attack_try_move_and_attack(combat, target, foundPos, 2)) {
            M2C_FIELD(combat, s32 *, COMBAT_RESULT) = 1;
            stack_pos_list_destructor(pathTiles);
            return;
        }
        M2C_FIELD(combat, s32 *, COMBAT_RESULT) = 0;
        stack_pos_list_destructor(pathTiles);
        return;
    }
    if (sim_attack_try_move_and_attack(combat, target, originPos, 2)) {
        M2C_FIELD(combat, s32 *, COMBAT_RESULT) = 1;
        stack_pos_list_destructor(pathTiles);
        return;
    }
    M2C_FIELD(combat, s32 *, COMBAT_RESULT) = 0;
    stack_pos_list_destructor(pathTiles);
}

/* Tries to land a combat hit on `target` from `position`: in fixed mode on our
 * own tile the hit is submitted straight away, otherwise the direct tile, a
 * scaled step toward it and finally the goal tile are probed with
 * Entity_TestPlacement, and the first usable one is submitted through
 * occ_grid_find_entity_location with a Manhattan hit radius clamped to 2..4 tiles.  Returns 1
 * on success, 0 if no tile worked.  Note: func_02065db4 runs the same helper
 * sequence over the same globals but adds travel tracking and writes combat+89,
 * so its execution differs from this one. */
s32 sim_attack_try_move_and_attack(void *combat, void *target, void *position, void *action) {
    s32 fx_copy(s32 *, s32 *), sim_create_astar_move_action(void *, void *, void *), get_unit_board_pos(void *, s32),
        Entity_CheckPlacement(void *, void *, s32, s32, void *, s32), sim_enqueue_action(void *, s32), get_pos_tile_type(void *),
        occ_grid_find_entity_location(s32, void *, void *, u8, s32, s32), board_pos_adjacent(void *, void *), abs_i32(s32);
    void make_global_pos_query(void *, void *), board_pos_step_towards(void *, void *, void *, s32 *), copy_byte_board_pos(void *, s32);
    extern u8 g_default_pos_vtable[], g_default_pos_pair[];
    extern s32 g_field_manager;
    u8 probePos[12], unitPos[8];
    s32 radius;
    u8 stepPos[8], goalPos[8];
    SpriteRef query;
    s32 wideRadius, stepRadius, result, absDeltaY;
    u16 hitRadius;
    s32 hitSubmitted;
    make_global_pos_query(probePos, position);
    if (M2C_FIELD(combat, s32 *, COMBAT_MODE) == COMBAT_MODE_FIXED && get_pos_tile_type(probePos) == 1) {
        result = sim_create_astar_move_action(combat, action, position);
        sim_enqueue_action(combat, result);
        return 1;
    }
    result = get_unit_board_pos(target, 0);
    copy_byte_board_pos(unitPos, result);
    radius = COMBAT_STEP_RADIUS;
    if (board_pos_adjacent(unitPos, position) != 0) {
        query.vtable = g_default_pos_vtable;
        query.pairByte = ((volatile u8 *)g_default_pos_pair)[4];
        if (Entity_CheckPlacement(target, position, 0, 0, (void *)&query, 0) != 0) {
            result = sim_create_astar_move_action(combat, action, position);
            sim_enqueue_action(combat, result);
            return 1;
        }
        wideRadius = COMBAT_WIDE_RADIUS;
        fx_copy(&radius, &wideRadius);
    }
    stepRadius = radius;
    board_pos_step_towards(stepPos, unitPos, position, &stepRadius);
    query.vtable = g_default_pos_vtable;
    query.pairByte = ((volatile u8 *)g_default_pos_pair)[4];
    result = Entity_CheckPlacement(target, stepPos, 0, 0, (void *)&query, (hitSubmitted = 1, 0));
    if (!result || (unitPos[4] == stepPos[4] && unitPos[5] == stepPos[5]))
        result = 1;
    else
        result = 0;
    if (result) {
        result = abs_i32((s32)stepPos[4] - (s32)unitPos[4]);
        absDeltaY = abs_i32((s32)stepPos[5] - (s32)unitPos[5]);
        hitRadius = (u16)(result + absDeltaY) >> 2;
        hitRadius = (u16)(hitRadius >= COMBAT_HIT_RADIUS_MAX ? COMBAT_HIT_RADIUS_MAX : hitRadius);
        hitRadius = (u16)(hitRadius <= COMBAT_HIT_RADIUS_MIN ? COMBAT_HIT_RADIUS_MIN : hitRadius);
        hitSubmitted = occ_grid_find_entity_location(g_field_manager, target, stepPos, (u8)hitRadius, 1, 0);
    }
    if (hitSubmitted) {
        result = sim_create_astar_move_action(combat, action, stepPos);
        sim_enqueue_action(combat, result);
        return 1;
    }
    copy_byte_board_pos(goalPos, position);
    query.vtable = g_default_pos_vtable;
    query.pairByte = ((volatile u8 *)g_default_pos_pair)[4];
    result = Entity_CheckPlacement(target, goalPos, 0, 0, (void *)&query, (hitSubmitted = 1, 0));
    result = (result == 0) & hitSubmitted;
    if (result) {
        result = abs_i32((s32)goalPos[4] - (s32)unitPos[4]);
        absDeltaY = abs_i32((s32)goalPos[5] - (s32)unitPos[5]);
        hitRadius = (u16)(result + absDeltaY) >> 2;
        hitRadius = (u16)(hitRadius >= COMBAT_HIT_RADIUS_MAX ? COMBAT_HIT_RADIUS_MAX : hitRadius);
        hitRadius = (u16)(hitRadius <= COMBAT_HIT_RADIUS_MIN ? COMBAT_HIT_RADIUS_MIN : hitRadius);
        hitSubmitted = occ_grid_find_entity_location(g_field_manager, target, goalPos, (u8)hitRadius, 1, 0);
    }
    if (hitSubmitted) {
        result = sim_create_astar_move_action(combat, action, position);
        sim_enqueue_action(combat, result);
        return 1;
    }
    return 0;
}

/* Choose the combat reaction for `target` and queue the matching attack action on
 * `combat`: a unit with no target of its own reacts with action 3 (follow mode) or 5
 * (fixed mode), one that has a target with 4 or 6. COMBAT_RESULT becomes 2.
 * Note: entity_info_has_no_target and entity_info_has_target are complementary
 * tests of one entity-info field, so only one of their branches can run. */
void sim_attack_choose_action(void *combat, M2C_UNK target) {
    s32 sim_create_follow_attack_action(void *, M2C_UNK, void *);
    s32 sim_create_fixed_attack_action(void *, M2C_UNK, void *);
    s32 entity_info_has_no_target(M2C_UNK);
    s32 entity_info_has_target(M2C_UNK);
    M2C_UNK sim_enqueue_action(void *, s32);
    s32 mode;

    if (entity_info_has_no_target(target) != 0) {
        mode = M2C_FIELD(combat, s32 *, COMBAT_MODE);
        if (mode == COMBAT_MODE_FOLLOW) {
            sim_enqueue_action(combat, sim_create_follow_attack_action(combat, ATTACK_REACT_FOLLOW_NO_TARGET, combat + COMBAT_SELECTED));
            M2C_FIELD(combat, s32 *, COMBAT_RESULT) = COMBAT_VERDICT_ACTION_CHOSEN;
            return;
        }
        if (mode == COMBAT_MODE_FIXED) {
            sim_enqueue_action(combat, sim_create_fixed_attack_action(combat, ATTACK_REACT_FIXED_NO_TARGET, combat + COMBAT_OWN_POS_BASE));
            M2C_FIELD(combat, s32 *, COMBAT_RESULT) = COMBAT_VERDICT_ACTION_CHOSEN;
        }
        return;
    }
    if (entity_info_has_target(target) == 0) {
        return;
    }
    mode = M2C_FIELD(combat, s32 *, COMBAT_MODE);
    if (mode == COMBAT_MODE_FOLLOW) {
        sim_enqueue_action(combat, sim_create_follow_attack_action(combat, ATTACK_REACT_FOLLOW_HAS_TARGET, combat + COMBAT_SELECTED));
        M2C_FIELD(combat, s32 *, COMBAT_RESULT) = COMBAT_VERDICT_ACTION_CHOSEN;
        return;
    }
    if (mode == COMBAT_MODE_FIXED) {
        sim_enqueue_action(combat, sim_create_fixed_attack_action(combat, ATTACK_REACT_FIXED_HAS_TARGET, combat + COMBAT_OWN_POS_BASE));
        M2C_FIELD(combat, s32 *, COMBAT_RESULT) = COMBAT_VERDICT_ACTION_CHOSEN;
    }
}

/* Combat visibility probe: a unit reads as visible only when its info-record gate byte is
 * clear, in which case its board-selectable flag is returned. NOTE (same execution):
 * sim_move_pick_target_tile (main_02053F90.c) rejects a queried unit on the identical
 * SIM_ENT_INFO_GATE_BYTE / UNIT_AT_POS_SELECTABLE pair. */
u8 combat_is_unit_visible(void *self, void *unit) {
    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_INFO_RECORD), void **, SIM_ENT_INFO_GATE_PTR), u8 *, SIM_ENT_INFO_GATE_BYTE) != 0) {
        return 0U;
    }
    return M2C_FIELD(unit, u8 *, UNIT_AT_POS_SELECTABLE);
}

/* Target-validity guard used before attack evaluation: a fixed-mode attack always has a
 * target tile, while a follow-mode attack needs the COMBAT_SELECTED reference to resolve
 * to a unit. The argument handed to get_selected_unit is dead in the original build (the
 * callee takes no parameter and looks up the queried board position itself).
 * NOTE (same execution): no byte-identical twin exists; the closest body,
 * selected_unit_exists_at, only tests the get_selected_unit result without the mode test. */
s32 sim_attack_has_valid_target_unit(void *combat) {
    s32 get_selected_unit(void *);
    if (M2C_FIELD(combat, s32 *, COMBAT_MODE) == COMBAT_MODE_FIXED) {
        return 1;
    }
    if (get_selected_unit(combat + COMBAT_SELECTED) != 0) {
        return 1;
    }
    return 0;
}

/* Can the attack command land a hit on `target` from its current position?
 * In fixed mode the squared tile distance to the target is compared with the
 * target entity-info's min/max attack-range squares; in follow mode the area
 * search around the selected unit decides instead.  Returns 1 when a direct
 * attack may be committed, 0 when an approach tile has to be evaluated.
 * Same execution as sim_attack_is_target_in_range_fixed in its fixed-mode distance body (which uses
 * a fixed tile base instead of the combat mode dispatch); entity_info_has_no_target and
 * entity_info_has_target are complementary tests of the same entity-info field. */
s32 sim_attack_is_target_in_range(void *combat, void *target) {
    s32 catalog_get_part_offset(void *);
    s32 fx_less_equal(M2C_UNK *, s32 *);
    s32 fx_greater_equal(M2C_UNK *, s32 *);
    s32 get_unit_board_pos(void *, M2C_UNK);
    s32 entity_info_has_no_target(M2C_UNK);
    s32 entity_info_has_target(M2C_UNK);
    s32 can_actor_attack_ref(void *, void *, M2C_UNK);
    void collect_footprint_area_positions(void *, void *, void *);
    s32 board_pos_list_nearest_index(void *, void *);
    void stack_pos_list_init(void *, s32);
    s32 func_020ef4b4(void *, void *);
    void copy_byte_board_pos(void *, s32);
    s32 board_pos_adjacent(void *, void *);
    void board_pos_distance_sq(void *, void *, void *);
    u8 pathTiles[160];
    u8 nearestPos[8];
    s32 distanceSq[3];
    s32 minRadiusSq;
    s32 upperRadiusSq;
    s32 partOffset;
    s32 maxRadiusSq;
    s32 inRange;
    s32 mode;
    u8 minRadius;
    u8 maxRadius;
    void *targetInfo;

    mode = M2C_FIELD(combat, s32 *, COMBAT_MODE);
    if (mode != 0) {
        if (mode == COMBAT_MODE_FOLLOW) {
            return can_actor_attack_ref(target, (u8 *)combat + COMBAT_SELECTED, 255);
        }
        goto ret_0;
    }
    if (entity_info_has_no_target(target) != 0) {
        return board_pos_adjacent((u8 *)combat + COMBAT_OWN_POS_BASE, (void *)get_unit_board_pos(target, 0));
    }
    if (entity_info_has_target(target) == 0) {
        goto ret_0;
    }
    stack_pos_list_init(pathTiles, 1);
    partOffset = catalog_get_part_offset(*(void **)((u8 *)target + 224));
    collect_footprint_area_positions(pathTiles, (void *)partOffset, (void *)get_unit_board_pos(target, 0));
    copy_byte_board_pos((u8 *)&distanceSq[1], (s32)func_020ef4b4(pathTiles, (void *)board_pos_list_nearest_index(pathTiles, (u8 *)combat + COMBAT_OWN_POS_BASE)));
    board_pos_distance_sq((s32 *)(nearestPos + 8), (u8 *)combat + COMBAT_OWN_POS_BASE, (u8 *)&distanceSq[1]);
    inRange = 0;
    targetInfo = M2C_FIELD(M2C_FIELD(target, void **, 352), void **, 8);
    minRadius = M2C_FIELD(targetInfo, u8 *, ENTITY_INFO_MIN_RANGE);
    maxRadius = M2C_FIELD(targetInfo, u8 *, ENTITY_INFO_MAX_RANGE);
    maxRadiusSq = (maxRadius * maxRadius) << 12;
    minRadiusSq = (minRadius * minRadius) << 12;
    if (fx_greater_equal((s32 *)(nearestPos + 8), &minRadiusSq) != 0) {
        upperRadiusSq = maxRadiusSq;
        if (fx_less_equal((s32 *)(nearestPos + 8), &upperRadiusSq) != 0) {
            inRange = 1;
        }
    }
    if (inRange != 0) {
        stack_pos_list_destructor(pathTiles);
        return 1;
    }
    stack_pos_list_destructor(pathTiles);
    return 0;
ret_0:
    return 0;
}

/* Mark a shop-menu command's queued action entry (id 8 or 0, or wildcard 14) as
 * triggered and cache the value on the command; returns whether one was found.
 * NOTE (same execution): this is the shop-menu twin of
 * sim_command_mark_action_triggered / sim_combat_move_command_mark_action_triggered /
 * sim_combat_hold_command_mark_action_triggered - same skeleton, different field offsets. */
s32 shop_menu_mark_action_triggered(void *command, s32 actionId, s32 value) {
    void *sim_command_find_action_by_id(void *, M2C_UNK);
    s32 handled;
    void *action8Entry;
    void *action0Entry;

    handled = 0;
    if ((actionId != SHOP_MENU_TIMER_ACTION_ID) && (actionId != SIM_ACTION_ID_ANY)) {

    } else {
        action8Entry = sim_command_find_action_by_id(command, SHOP_MENU_TIMER_ACTION_ID);
        if (action8Entry != NULL) {
            handled = 1;
            M2C_FIELD(action8Entry, s8 *, 17) = 1;
            M2C_FIELD(command, s8 *, 56) = 1;
            M2C_FIELD(command, s32 *, 60) = value;
        }
    }
    if ((actionId != 0) && (actionId != SIM_ACTION_ID_ANY)) {

    } else {
        action0Entry = sim_command_find_action_by_id(command, 0);
        if (action0Entry != NULL) {
            handled = 1;
            M2C_FIELD(action0Entry, s8 *, 17) = 1;
            M2C_FIELD(command, s8 *, 56) = 1;
            M2C_FIELD(command, s32 *, 60) = value;
        }
    }
    return handled;
}

/* Likely name: Combat_SaveState. Serializes the combat component fields (self+28/32/36/44/46/48/56/60/64) through the bitstream_write_u8 family. */
void sim_attack_entity_command_save_state(void *cmd) {
    s32 bitstream_write_byte_pair(void *);
    s32 bitstream_write_u8(s8 *);
    s32 bitstream_write_u8_alt(void *);
    s32 bitstream_write_two_u8(void *);
    M2C_UNK entity_command_save_finish(void *);
    s8 result;
    s8 mode;
    s8 actionValue;

    /* SaveState for the combat component: write the verdict, mode and embedded
     * position/refs to the save bitstream, aborting on the first writer failure,
     * then advance via entity_command_save_finish. Same fail-fast writer chain as the patrol,
     * construct and other combat slot_12 SaveState writers (different layouts);
     * the byte writers u8/u8_alt and pair writers two_u8/byte_pair execute alike. */
    result = (s8)M2C_FIELD(cmd, s32 *, ATTACK_SAVE_RESULT);
    if (bitstream_write_u8(&result) != 0) {
        return;
    }
    mode = (s8)M2C_FIELD(cmd, s32 *, ATTACK_SAVE_MODE);
    if (bitstream_write_u8(&mode) != 0) {
        return;
    }
    if (bitstream_write_two_u8(cmd + ATTACK_SAVE_OWN_POS) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(cmd + ATTACK_SAVE_SELECTED) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(cmd + ATTACK_SAVE_U8_46) != 0) {
        return;
    }
    if (bitstream_write_two_u8(cmd + ATTACK_SAVE_PAIR48) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(cmd + ATTACK_SAVE_FLAG56) != 0) {
        return;
    }
    actionValue = (s8)M2C_FIELD(cmd, s32 *, ATTACK_SAVE_VALUE60);
    if (bitstream_write_u8(&actionValue) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(cmd + ATTACK_SAVE_PAIR64) != 0) {
        return;
    }
    entity_command_save_finish(cmd);
}

/* LoadState (vtable slot 13) for the combat/attack command: fail-fast deserialization of
 * its fixed save/load layout from the shared bitstream. The verdict, mode and last-action
 * value live in 32-bit fields but travel as single bytes, so they are staged through u8
 * stack temporaries before being widened and stored; the remaining fields are read in
 * place. Ends with the shared no-op finish hook.
 * NOTE (same execution): this runs the exact same bitstream_read_* reader chain as the
 * other entity-command slot_13 load handlers (e.g. sim_harvest_engineer_entity_command_slot_13,
 * sim_teleport_entity_command_slot_13) - they differ only in field offsets and finish hook.
 * sim_attack_entity_command_save_state writes this same layout back but is the mirror, not
 * the same execution. */
void sim_attack_entity_command_load_state(void *self) {
    s32 bitstream_read_byte_pair(void *);
    s32 bitstream_read_u8(u8 *);
    s32 bitstream_read_u8_alt(void *);
    s32 bitstream_read_two_u8(void *);
    M2C_UNK entity_command_load_finish(void *);
    u8 resultByte;
    u8 modeByte;
    u8 valueByte;

    if (bitstream_read_u8(&resultByte) != 0) {
        return;
    }
    M2C_FIELD(self, s32 *, COMBAT_RESULT) = (s32)resultByte;
    if (bitstream_read_u8(&modeByte) != 0) {
        return;
    }
    M2C_FIELD(self, s32 *, COMBAT_MODE) = (s32)modeByte;
    if (bitstream_read_two_u8(self + COMBAT_OWN_POS_BASE) != 0) {
        return;
    }
    if (bitstream_read_byte_pair(self + COMBAT_SELECTED) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(self + 46) != 0) {
        return;
    }
    if (bitstream_read_two_u8(self + 48) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(self + 56) != 0) {
        return;
    }
    if (bitstream_read_u8(&valueByte) != 0) {
        return;
    }
    M2C_FIELD(self, s32 *, 60) = (s32)valueByte;
    if (bitstream_read_byte_pair(self + 64) != 0) {
        return;
    }
    entity_command_load_finish(self);
}

/* Combat/attack command vtable slot 04: returns the address of the command's
 * embedded COMBAT_SELECTED ref, the unit the attack follows when COMBAT_MODE is
 * COMBAT_MODE_FOLLOW.
 * NOTE (same execution): the hold-position (+40), combat-move (+36),
 * stand-ground (+32) and patrol (+64) slot_04 getters are this same one-line
 * address getter for their own target/selected ref field; the offset differs, so
 * none is byte-identical. */
s32 sim_attack_entity_command_get_selected_ref(s32 command) {
    return command + COMBAT_SELECTED;
}

/* Vtable slot 03 (the "attacking"/activity query) of the attack entity command:
 * the attack command is always in an active state, so this always reports 1.
 * NOTE (same execution): byte-identical to sim_attack_entity_command_is_enabled;
 * other commands' slot_03 hooks replace this answer with a state/outcome test. */
s32 sim_attack_entity_command_is_attacking(void) {
    return 1;
}

/* Vtable slot 02 (the "enabled"/availability query) of the attack entity command:
 * the attack command is always available, so this always reports 1.
 * NOTE (same execution): byte-identical to sim_attack_entity_command_is_attacking
 * and to the hold-position command's slot_02 hook. */
s32 sim_attack_entity_command_is_enabled(void) {
    return 1;
}

/* Constructs the hold-position combat component: installs its vtable, zeroes the embedded
 * position/pair/pair-vector/state block, starts the repeating timer and seeds the next-action
 * tick with a small random jitter.  The sibling constructor has the same execution apart
 * from where the board position comes from and the RNG stream id. */
void *sim_combat_hold_position_construct(void *combat) {
    void init_byte_board_pos(void *, s32, s32);
    void copy_byte_board_pos(void *, s32);
    void *get_current_ref(void);
    void pair_vec_init(void *, s32);
    void entity_ref_list_reset_count(void *);
    void sim_combat_start_timer(void *);
    s32 rng_get_context(void);
    s32 rng_next_scaled(s32, void *, s32, s32);
    extern M2C_UNK g_combat_hold_position_vtable;
    extern M2C_UNK g_hold_position_rng_state;
    u8 originPos[8];
    Vec2b *pair;
    s32 delayJitter;
    entity_command_base_init(combat, 2);
    M2C_FIELD(combat, M2C_UNK **, 0) = &g_combat_hold_position_vtable;
    M2C_FIELD(combat, s32 *, COMBAT_HOLD_TIMER) = 0;
    M2C_FIELD(combat, s32 *, COMBAT_HOLD_STATE_28) = 7;
    init_byte_board_pos(originPos, 0, 0);
    copy_byte_board_pos(combat + COMBAT_HOLD_OWN_POS, (s32)originPos);
    pair = (Vec2b *)get_current_ref();
    *(Vec2b *)(combat + COMBAT_HOLD_PAIR_A) = *pair;
    pair = (Vec2b *)get_current_ref();
    *(Vec2b *)(combat + COMBAT_HOLD_PAIR_B) = *pair;
    pair_vec_init(combat + COMBAT_HOLD_PAIR_VEC, 1);
    M2C_FIELD(combat, s16 *, COMBAT_HOLD_U16_68) = 0;
    M2C_FIELD(combat, s8 *, COMBAT_HOLD_U8_70) = 0;
    M2C_FIELD(combat, s8 *, COMBAT_HOLD_U8_71) = 0;
    M2C_FIELD(combat, s32 *, COMBAT_HOLD_FRAME) = 0;
    M2C_FIELD(combat, s32 *, COMBAT_HOLD_U32_76) = 0;
    M2C_FIELD(combat, s32 *, COMBAT_HOLD_U32_80) = 0;
    M2C_FIELD(combat, s8 *, COMBAT_HOLD_U8_88) = 0;
    M2C_FIELD(combat, s8 *, COMBAT_HOLD_U8_89) = 0;
    M2C_FIELD(combat, s32 *, COMBAT_HOLD_STATE_92) = 7;
    pair = (Vec2b *)get_current_ref();
    *(Vec2b *)(combat + COMBAT_HOLD_PAIR_C) = *pair;
    pair = (Vec2b *)get_current_ref();
    *(Vec2b *)(combat + COMBAT_HOLD_PAIR_D) = *pair;
    M2C_FIELD(combat, s8 *, COMBAT_HOLD_U8_100) = 0;
    sim_combat_start_timer(combat);
    entity_ref_list_reset_count(combat + COMBAT_HOLD_PAIR_VEC);
    delayJitter = rng_get_context();
    delayJitter = rng_next_scaled(delayJitter, &g_hold_position_rng_state, 71, 10);
    M2C_FIELD(combat, s32 *, COMBAT_HOLD_NEXT_TICK) = M2C_FIELD(combat, s32 *, COMBAT_HOLD_FRAME) + 30 + delayJitter;
    return combat;
}

/* Constructs a hold-position combat component from an explicit board position:
 * installs g_combat_hold_position_vtable, zeroes the embedded position/pair/
 * pair-vector/state block, copies `boardPos` into the own-position field, starts
 * the repeating timer and seeds COMBAT_HOLD_NEXT_TICK from COMBAT_HOLD_FRAME plus
 * 30 plus a small random jitter (RNG stream 104).
 * Same execution as sim_combat_hold_position_construct: both constructors run the
 * same initialization and differ only in where the board position comes from
 * (the param here, an origin point there) and the RNG stream id (104 here, 71 there).
 * Intended name: sim_combat_hold_position_construct_with_pos (rename blocked by
 * the project-wide func_02059c60 bookkeeping issue). */
void *sim_combat_hold_position_construct_at_pos(void *combat, M2C_UNK boardPos) {
    int entity_command_base_init(void *, s32);
    void copy_byte_board_pos(void *, M2C_UNK);
    void *get_current_ref(void);
    void pair_vec_init(void *, s32);
    void entity_ref_list_reset_count(void *);
    void sim_combat_start_timer(void *);
    s32 rng_get_context(void);
    s32 rng_next_scaled(s32, void *, s32, s32);
    extern M2C_UNK g_combat_hold_position_vtable;
    extern M2C_UNK g_hold_position_rng_state;
    Vec2b *pair;
    s32 delayJitter;
    entity_command_base_init(combat, 2);
    M2C_FIELD(combat, M2C_UNK **, 0) = &g_combat_hold_position_vtable;
    M2C_FIELD(combat, s32 *, COMBAT_HOLD_TIMER) = 0;
    M2C_FIELD(combat, s32 *, COMBAT_HOLD_STATE_28) = 7;
    copy_byte_board_pos(combat + COMBAT_HOLD_OWN_POS, boardPos);
    pair = (Vec2b *)get_current_ref();
    *(Vec2b *)(combat + COMBAT_HOLD_PAIR_A) = *pair;
    pair = (Vec2b *)get_current_ref();
    *(Vec2b *)(combat + COMBAT_HOLD_PAIR_B) = *pair;
    pair_vec_init(combat + COMBAT_HOLD_PAIR_VEC, 1);
    M2C_FIELD(combat, s16 *, COMBAT_HOLD_U16_68) = 0;
    M2C_FIELD(combat, s8 *, COMBAT_HOLD_U8_70) = 0;
    M2C_FIELD(combat, s8 *, COMBAT_HOLD_U8_71) = 0;
    M2C_FIELD(combat, s32 *, COMBAT_HOLD_FRAME) = 0;
    M2C_FIELD(combat, s32 *, COMBAT_HOLD_U32_76) = 0;
    M2C_FIELD(combat, s32 *, COMBAT_HOLD_U32_80) = 0;
    M2C_FIELD(combat, s8 *, COMBAT_HOLD_U8_88) = 0;
    M2C_FIELD(combat, s8 *, COMBAT_HOLD_U8_89) = 0;
    M2C_FIELD(combat, s32 *, COMBAT_HOLD_STATE_92) = 7;
    pair = (Vec2b *)get_current_ref();
    *(Vec2b *)(combat + COMBAT_HOLD_PAIR_C) = *pair;
    pair = (Vec2b *)get_current_ref();
    *(Vec2b *)(combat + COMBAT_HOLD_PAIR_D) = *pair;
    M2C_FIELD(combat, s8 *, COMBAT_HOLD_U8_100) = 0;
    sim_combat_start_timer(combat);
    entity_ref_list_reset_count(combat + COMBAT_HOLD_PAIR_VEC);
    delayJitter = rng_get_context();
    delayJitter = rng_next_scaled(delayJitter, &g_hold_position_rng_state, 104, 10);
    M2C_FIELD(combat, s32 *, COMBAT_HOLD_NEXT_TICK) = M2C_FIELD(combat, s32 *, COMBAT_HOLD_FRAME) + 30 + delayJitter;
    return combat;
}

void sim_combat_hold_position_release_timer(void *);
/* Likely name: Combat_Destructor. Destroys the combat component: restores vtable g_combat_hold_position_vtable, stops the timer and releases the embedded list. */
M2C_UNK **sim_combat_hold_position_entity_command_release_virtual(M2C_UNK **self) {
    void array_entity_ref_slot_00(void *);
    void entity_command_base_release(void *);
    extern M2C_UNK g_combat_hold_position_vtable;

    /* Non-deleting release destructor (vtable slot +24) for the hold-position
     * combat command: reinstall its vtable, drop the timer ref handle, tear down the
     * embedded COMBAT_HOLD_PAIR_VEC ref vector and run the entity-command base
     * release, leaving the command allocation intact. NOTE (same execution):
     * sim_combat_stand_ground_entity_command_slot_06 runs this same teardown with a
     * different vtable and array offset; sim_combat_hold_position_entity_command_destroy
     * runs the same chain plus effect_free. */
    *self = &g_combat_hold_position_vtable;
    sim_combat_hold_position_release_timer(self);
    array_entity_ref_slot_00((u8 *)self + COMBAT_HOLD_PAIR_VEC);
    entity_command_base_release(self);
    return self;
}

/* Hold-position combat command destructor (vtable slot 7): reinstall its vtable,
 * release the timer ref handle, tear down the COMBAT_HOLD_PAIR_VEC ref vector, release
 * the entity-command base and free the component. NOTE (same execution):
 * sim_combat_stand_ground_entity_command_slot_07 runs the same release/base/free chain
 * with a different vtable and STAND_GROUND_CMD_PAIR_VEC; slot 6 of either class omits
 * the effect_free step. */
M2C_UNK **sim_combat_hold_position_entity_command_destroy(M2C_UNK **combat) {
    void array_entity_ref_slot_00(void *);
    void entity_command_base_release(void *);
    void effect_free(void *);
    extern M2C_UNK g_combat_hold_position_vtable;
    *combat = &g_combat_hold_position_vtable;
    sim_combat_hold_position_release_timer(combat);
    array_entity_ref_slot_00((void *)((s8 *)combat + COMBAT_HOLD_PAIR_VEC));
    entity_command_base_release(combat);
    effect_free(combat);
    return combat;
}

/* Starts the hold-position combat tick: if no repeating timer is registered yet,
 * subscribe sim_combat_hold_position_timer_handler to the shared event kind 55 with
 * this command as owner and store the returned listener handle in COMBAT_HOLD_TIMER.
 * SAME EXECUTION as sim_combat_stand_ground_start_timer and shop_menu_start_timer
 * (same register_event_listener skeleton, different callback/state/registration id). */
void sim_combat_start_timer(void *combat) {
    extern M2C_UNK g_hold_position_rng_state;
    extern M2C_UNK sim_combat_hold_position_timer_handler;
    if (M2C_FIELD(combat, s32 *, COMBAT_HOLD_TIMER) != 0) {
        return;
    }
    M2C_FIELD(combat, s32 *, COMBAT_HOLD_TIMER) =
        register_event_listener(SIM_COMBAT_TIMER_EVT_KIND, &sim_combat_hold_position_timer_handler, combat,
                                &g_hold_position_rng_state, COMBAT_HOLD_TIMER_REG_ID);
}

/* Releases the repeating-timer listener handle stored at COMBAT_HOLD_TIMER: when a
 * handle is installed, mark the current ref for release and then clear the slot.
 * NOTE (same execution): event_handler_cancel (main_020296A8.c) and
 * pathfind_context_release_ref/func_02082510 run this same check-handle / call
 * ref_handle_mark_release_value / clear-handle shape, and
 * sim_combat_stand_ground_release_timer and shop_menu_release_timer use the same
 * shape with a different release hook. */
void sim_combat_hold_position_release_timer(void *combat) {
    M2C_UNK ref_handle_mark_release_value();
    if (M2C_FIELD(combat, s32 *, COMBAT_HOLD_TIMER) == 0) {
        return;
    }
    ref_handle_mark_release_value();
    M2C_FIELD(combat, s32 *, COMBAT_HOLD_TIMER) = 0;
}

/* Id-55 tick callback for the hold-position combat command: ignores other event kinds
 * and forwards the event payload at MENU_EVT_COMMAND to
 * sim_combat_hold_position_process_timer. SAME EXECUTION as shop_menu_on_timer_event,
 * which has the same kind-check/forward shape with a different process hook. */
void sim_combat_hold_position_on_timer_event(M2C_UNK command, void *event) {
    M2C_UNK sim_combat_hold_position_process_timer(M2C_UNK, void *);
    if (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) != SIM_COMBAT_TIMER_EVT_KIND) {
        return;
    }
    sim_combat_hold_position_process_timer(command, event + MENU_EVT_COMMAND);
}
