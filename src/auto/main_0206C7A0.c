/* 25 functions from 0x0206C7A0 to 0x0206D74C (main), found by ds-decomp. */
#include "common.h"

#include "entity_command_vtbl.h"

/* One tick of the harvest-engineer command state machine: verify the command can run,
 * end the previous subcommands, then advance `cmd->state` (approach unit, find a
 * resource, harvest it, return/unload, finish). `unit` is the entity being harvested.
 * No other function shares this exact execution; the opening can-run/begin/end sequence
 * (vtable m11 check, sim_entity_command_prune_entity_listeners, entity_command_all_listeners_flagged, entity_command_listeners_release_all) is common to every
 * sim_*_entity_command_slot_09 handler. */
void sim_harvest_engineer_entity_command_slot_09(HarvestEngineerCommand *cmd, void *unit) {
    void sim_entity_command_prune_entity_listeners(void *, s32);
    s32 entity_command_all_listeners_flagged(void *, s32);
    void entity_command_listeners_release_all(void *);
    void copy_byte_board_pos(void *, void *);
    void init_byte_board_pos(void *, s32, s32);
    void vector2u8_init(void *);
    s32 find_best_placement_tile(void *, void *, void *, void *, s32);
    s32 get_unit_board_pos(s32, s32);
    void *sim_create_astar_move_action(void *, s32, void *);
    void sim_enqueue_action(void *, void *);
    void harvest_engineer_submit_owner_scan_query(void *, s32);
    void harvest_engineer_queue_harvest_action(s32);
    s32 harvest_find_nearest_resource(void *, void *);
    void *get_hud_context(void);
    void hud_set_effect_state_for_ui_state(void *, s32);
    void *get_selected_unit(void *);
    void *catalog_get_part_offset(void *);
    void harvest_engineer_queue_load_action(s32);
    void harvest_engineer_queue_return_delay(s32);
    void harvest_engineer_award_yield_bonus(void *, void *);
    void harvest_engineer_queue_unload_action(s32);
    u8 candPos[8], searchFrom[8], searchArea[8], candPos2[8], searchFrom2[8], searchArea2[8];
    u8 resPos[8], resWorldPos[8], resArea[8], resFinalPos[8], resArea2[8], resWorldPos2[8];
    void *resource;
    u8 *unitWorldPos;
    s32 state;
#pragma cplusplus on
    if (((EntityCommandVtbl *)cmd)->m11((s32)unit) != 0)
        return;
#pragma cplusplus reset
    sim_entity_command_prune_entity_listeners(cmd, (s32)unit);
    if (entity_command_all_listeners_flagged(cmd, (s32)unit) == 0)
        return;
    entity_command_listeners_release_all(cmd);
    if (cmd->active != 0) {
        state = cmd->state;
        if (state < HARVEST_ST_HARVEST || state > HARVEST_ST_FINISH) {
#pragma cplusplus on
            if (((EntityCommandVtbl *)cmd)->m11((s32)unit) == 0)
                cmd->state = HARVEST_ST_ABORT;
#pragma cplusplus reset
            return;
        }
    }
    switch (cmd->state) {
    case HARVEST_ST_APPROACH:
        if (*(u8 *)(*(void **)(*(void **)((u8 *)unit + 224) + 4) + 8) == 0) {
            if (*(u8 *)((u8 *)unit + 552) != 0) {
                cmd->state = HARVEST_ST_SEARCH;
                return;
            }
            copy_byte_board_pos(candPos, cmd->movePos);
            copy_byte_board_pos(searchFrom, cmd->movePos);
            init_byte_board_pos(searchArea, 1, 1);
            if (find_best_placement_tile(candPos, unit, searchArea, searchFrom, 0) != 0) {
                unitWorldPos = (u8 *)get_unit_board_pos((s32)unit, 0);
                if (candPos[4] == unitWorldPos[4] && candPos[5] == unitWorldPos[5]) {
                    cmd->state = HARVEST_ST_TURN;
                    return;
                }
                sim_enqueue_action(cmd, sim_create_astar_move_action(cmd, 0, candPos));
                return;
            }
            sim_enqueue_action(cmd, sim_create_astar_move_action(cmd, 0, cmd->movePos));
            return;
        }
    case HARVEST_ST_TO_OWNER:
        harvest_engineer_submit_owner_scan_query(cmd, (s32)unit);
        return;
    case HARVEST_ST_POSITION:
        if (cmd->attempts > cmd->maxAttempts) {
            cmd->state = HARVEST_ST_CANCEL;
            return;
        }
        copy_byte_board_pos(candPos2, cmd->movePos);
        copy_byte_board_pos(searchFrom2, cmd->movePos);
        init_byte_board_pos(searchArea2, 1, 1);
        if (find_best_placement_tile(candPos2, unit, searchArea2, searchFrom2, 1) != 0) {
            unitWorldPos = (u8 *)get_unit_board_pos((s32)unit, 0);
            if (candPos2[4] == unitWorldPos[4] && candPos2[5] == unitWorldPos[5]) {
                cmd->state = HARVEST_ST_TURN;
                return;
            }
            sim_enqueue_action(cmd, sim_create_astar_move_action(cmd, 1, candPos2));
            return;
        }
        cmd->state = HARVEST_ST_TO_OWNER;
        return;
    case HARVEST_ST_TURN:
        ((void (*)(void *, void *))harvest_engineer_queue_harvest_action)(cmd, unit);
        return;
    case HARVEST_ST_SEARCH:
        if (harvest_find_nearest_resource(cmd, unit) != 0) {
            cmd->state = HARVEST_ST_TO_RESOURCE;
            return;
        }
        hud_set_effect_state_for_ui_state(get_hud_context(), 6);
        cmd->state = HARVEST_ST_CANCEL;
        return;
    case HARVEST_ST_TO_RESOURCE:
        resource = get_selected_unit((u8 *)&cmd->resourcePos);
        if (resource == NULL) {
            cmd->state = HARVEST_ST_SEARCH;
            return;
        }
        vector2u8_init(resPos);
        copy_byte_board_pos(resWorldPos, (void *)get_unit_board_pos((s32)resource, 0));
        copy_byte_board_pos(resArea, catalog_get_part_offset(*(void **)((u8 *)resource + 224)));
        if (find_best_placement_tile(resPos, unit, resArea, resWorldPos, 0) != 0) {
            unitWorldPos = (u8 *)get_unit_board_pos((s32)unit, 0);
            if (unitWorldPos[4] == resPos[4] && unitWorldPos[5] == resPos[5]) {
                cmd->state = HARVEST_ST_ALIGN;
                return;
            }
            sim_enqueue_action(cmd, sim_create_astar_move_action(cmd, 2, resPos));
            return;
        }
        cmd->state = HARVEST_ST_SEARCH;
        return;
    case HARVEST_ST_ALIGN:
        if (cmd->attempts > cmd->maxAttempts) {
            cmd->state = HARVEST_ST_CANCEL;
            return;
        }
        copy_byte_board_pos(resFinalPos, cmd->unloadPos);
        resource = get_selected_unit((u8 *)&cmd->resourcePos);
        if (resource == NULL) {
            cmd->state = HARVEST_ST_SEARCH;
            return;
        }
        copy_byte_board_pos(resArea2, catalog_get_part_offset(*(void **)((u8 *)resource + 224)));
        copy_byte_board_pos(resWorldPos2, (void *)get_unit_board_pos((s32)resource, 0));
        if (find_best_placement_tile(resFinalPos, unit, resArea2, resWorldPos2, 1) != 0) {
            cmd->unloadPos[4] = resFinalPos[4];
            cmd->unloadPos[5] = resFinalPos[5];
            unitWorldPos = (u8 *)get_unit_board_pos((s32)unit, 0);
            if (cmd->unloadPos[4] == unitWorldPos[4] && cmd->unloadPos[5] == unitWorldPos[5]) {
                cmd->state = HARVEST_ST_HARVEST;
                return;
            }
            sim_enqueue_action(cmd, sim_create_astar_move_action(cmd, 3, cmd->unloadPos));
            return;
        }
        cmd->state = HARVEST_ST_SEARCH;
        return;
    case HARVEST_ST_HARVEST:
        harvest_engineer_queue_load_action((s32)cmd);
        return;
    case HARVEST_ST_BONUS:
        harvest_engineer_award_yield_bonus(cmd, unit);
        return;
    case HARVEST_ST_RETURN:
        harvest_engineer_queue_return_delay((s32)cmd);
        return;
    case HARVEST_ST_FINISH:
        harvest_engineer_queue_unload_action((s32)cmd);
        return;
    case HARVEST_ST_CANCEL:
        entity_command_listeners_release_all(cmd);
        return;
    default:
        return;
    }
}

/* Harvest-engineer command vtable slot 10 (release query): mark the command active,
 * refuse while it is busy (HARVEST_ST_HARVEST .. HARVEST_ST_FINISH), then defer to the
 * shared listener predicate.
 * NOTE (same execution): the tail is the same entity_command_all_listeners_accept
 * check every sim_*_entity_command_slot_10 release query performs (e.g.
 * sim_garrison_entity_command_slot_10); the busy-state guard uses this command's
 * own state offsets, so no whole function is a byte-identical twin. */
s32 harvest_engineer_command_release_query(HarvestEngineerCommand *cmd, s32 entity) {
    s32 entity_command_all_listeners_accept(void *, s32);
    if (cmd->active == 0) {
        cmd->active = 1;
    }
    if ((cmd->state >= HARVEST_ST_HARVEST) && (cmd->state <= HARVEST_ST_FINISH)) {
        return 0;
    }
    return entity_command_all_listeners_accept(cmd, entity);
}

/* Harvest-engineer command vtable slot 11: busy query. Returns 1 only when all listeners
 * are flagged and the command state is CANCEL or ABORT; 0 otherwise.
 * SAME EXECUTION: sim_ungarrison_entity_command_slot_11,
 * sim_research_upgrade_entity_command_slot_11, sim_repair_structure_entity_command_slot_11,
 * sim_assist_structure_entity_command_slot_11 and the shop-menu slot-11 handler run this
 * same listeners-flagged-then-two-state-values check with their own field offsets. */
s32 harvest_engineer_is_busy(void *cmd) {
    s32 entity_command_all_listeners_flagged();
    s32 state;
    s32 stateIsBusy;
    s32 busy;

    busy = 0;
    if (entity_command_all_listeners_flagged() != 0) {
        state = ((HarvestEngineerCommand *)cmd)->state;
        stateIsBusy = 1;
        if ((state != HARVEST_ST_CANCEL) && (state != HARVEST_ST_ABORT)) {
            stateIsBusy = 0;
        }
        if (stateIsBusy != 0) {
            busy = 1;
        }
    }
    return busy;
}

/*
 * Picks the nearest harvestable resource tile for cmd->resourceType and stores it
 * in cmd->resourcePos, returning whether that tile is visible. It scans the entity
 * groups for types 8 and 7, skipping units whose type is outside 7..19 or that are
 * not ready (byte +558 != 100), and keeps the smallest Manhattan distance to the
 * unit. get_other_team_state is a tail-call alias of sim_dir_effect_get (same execution);
 * no other routine shares this exact search sequence.
 */
s32 harvest_find_nearest_resource(void *cmd, void *unit) {
    void *get_current_ref(void);
    s32 get_unit_board_pos(M2C_UNK, M2C_UNK);
    void copy_byte_board_pos(void *, void *);
    void pair_vec_init(s32 *, s32);
    void *get_other_team_state(void *);
    void collect_units_of_kind(void *, s32, s32 *);
    void *get_selected_unit(void *);
    s32 same_unit_ref(void *, void *);
    s32 abs_i32(s32);
    void entity_ref_list_reset_count(s32 *);
    void array_entity_ref_slot_00(s32 *);

    s32 tiles[6];
    s32 unitPos[2];
    Vec2b bestTile;
    Vec2b tile1;
    Vec2b tile2;
    s32 bestDist;
    s32 i;
    void *entity;
    s32 isResource;
    void *group;
    void *targetPos;
    s32 dist;
    s32 result;
    u32 entityType;
    s32 zero;
    u8 *camPos;

    bestDist = 2147483647;
    bestTile = *(Vec2b *)get_current_ref();

    copy_byte_board_pos(unitPos, (void *)get_unit_board_pos((s32)unit, 0));
    pair_vec_init(tiles, 1);

    group = get_other_team_state((u8 *)cmd + 46);
    if (group == NULL) {
        camPos = (u8 *)get_current_ref();
        *((u8 *)cmd + 47) = camPos[0];
        *((u8 *)cmd + 48) = camPos[1];
        array_entity_ref_slot_00(tiles);
        return 0;
    }

#define SEARCH_TARGETS(type_arg, pos_var, skip_lbl, next_lbl)                                                                              \
    collect_units_of_kind(group, type_arg, tiles);                                                                                                  \
    if (tiles[2] <= (i = 0))                                                                                                               \
        goto skip_lbl;                                                                                                                     \
    zero = i;                                                                                                                              \
    do {                                                                                                                                   \
        pos_var = ((Vec2b *)tiles[1])[i];                                                                                                  \
        entity = get_selected_unit(&pos_var);                                                                                              \
        if (entity == NULL)                                                                                                                \
            goto next_lbl;                                                                                                                 \
        entityType = M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, 352), void **, 8), u8 *, 92);                                          \
        switch (entityType) {                                                                                                              \
        case 7:                                                                                                                            \
        case 8:                                                                                                                            \
        case 9:                                                                                                                            \
        case 10:                                                                                                                           \
        case 11:                                                                                                                           \
        case 12:                                                                                                                           \
        case 13:                                                                                                                           \
        case 14:                                                                                                                           \
        case 15:                                                                                                                           \
        case 16:                                                                                                                           \
        case 17:                                                                                                                           \
        case 18:                                                                                                                           \
        case 19:                                                                                                                           \
            isResource = 1;                                                                                                                \
            break;                                                                                                                         \
        case 0:                                                                                                                            \
        case 1:                                                                                                                            \
        case 2:                                                                                                                            \
        case 3:                                                                                                                            \
        case 4:                                                                                                                            \
        case 5:                                                                                                                            \
        case 6:                                                                                                                            \
        default:                                                                                                                           \
            isResource = 0;                                                                                                                \
            break;                                                                                                                         \
        }                                                                                                                                  \
        if (!isResource)                                                                                                                   \
            goto next_lbl;                                                                                                                 \
        if (!same_unit_ref((u8 *)entity + 432, get_current_ref()))                                                                           \
            goto next_lbl;                                                                                                                 \
        if (*((u8 *)entity + 558) != 100)                                                                                                  \
            goto next_lbl;                                                                                                                 \
        targetPos = (void *)get_unit_board_pos((s32)entity, zero);                                                                              \
        dist = (u16)(abs_i32(*((u8 *)unitPos + 4) - *((u8 *)targetPos + 4)) + abs_i32(*((u8 *)unitPos + 5) - *((u8 *)targetPos + 5))); \
        if (bestDist > dist) {                                                                                                             \
            bestDist = dist;                                                                                                               \
            bestTile = pos_var;                                                                                                            \
        }                                                                                                                                  \
    next_lbl:                                                                                                                              \
        i++;                                                                                                                               \
    } while (i < tiles[2]);                                                                                                                \
    skip_lbl:

    SEARCH_TARGETS(8, tile1, loop1_end, l1_next)

    entity_ref_list_reset_count(tiles);

    SEARCH_TARGETS(7, tile2, loop2_end, l2_next)

#undef SEARCH_TARGETS

    *(Vec2b *)((u8 *)cmd + 47) = bestTile;
    result = (same_unit_ref((u8 *)cmd + 47, get_current_ref()) == 0);
    array_entity_ref_slot_00(tiles);
    return result;
}

/* Collect the harvest-engineer's yield bonus: randomize the unit sitting on the resource
 * tile, add a full-progress bonus if any collected unit is at 100% build progress, scale
 * by the entity's yield count, optionally double it for the local team, then apply it to
 * the resource effect and that effect's skirmish stat.  No other function shares this
 * exact execution. */
void harvest_engineer_award_yield_bonus(void *cmd, void *unit) {
    s32 collected[6];
    s32 bonus;
    void *dirEffect;
    s32 i;
    s32 off;
    void *other;
    s32 mult;
    s32 ctx;
    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_INFO_PTR), void **, SIM_ENT_INFO_GATE_PTR), u8 *, SIM_ENT_INFO_GATE_BYTE))
        return;
    if (M2C_FIELD(unit, u8 *, SIM_HARVEST_READY_FLAG)) {
        bonus = 0;
        {
            void *carrier = (void *)get_selected_unit(&((HarvestEngineerCommand *)cmd)->resourcePos);
            if (carrier)
                M2C_FIELD(carrier, s32 *, SIM_HARVEST_CARRY_AMOUNT) = M2C_FIELD((void *)rng_get_context(), s32 *, HARVEST_RNG_CARRY_WORD);
        }
        dirEffect = (void *)get_other_team_state(&((HarvestEngineerCommand *)cmd)->resourceType);
        if (dirEffect) {
            pair_vec_init(collected, 1);
            collect_units_of_kind(dirEffect, 8, collected);
            i = 0;
            if (collected[2] > 0) {
                off = 0;
                do {
                    other = (void *)get_selectable_unit_at_queried_pos(collected[1] + off);
                    if (other && M2C_FIELD(other, u8 *, SIM_ENT_BUILD_PROGRESS) == SIM_HARVEST_PROGRESS_FULL) {
                        bonus = HARVEST_BONUS_FULL;
                        break;
                    }
                    i++;
                    off += 2;
                } while (i < collected[2]);
            }
            array_entity_ref_slot_00(collected);
        }
        M2C_FIELD(unit, u8 *, SIM_HARVEST_READY_FLAG) = 0;
        mult = sim_unit_yield_count_get(unit);
        bonus = (bonus + HARVEST_BONUS_BASE) * mult;
        if (dirEffect) {
            if (M2C_FIELD((void *)getInputFlags(), u8 *, HARVEST_DOUBLE_INPUT_FLAG)) {
                get_query_state();
                other = (void *)get_queried_team_ref();
                if (M2C_FIELD(unit, u8 *, SIM_ENT_TEAM_REF) == M2C_FIELD(other, u8 *, 0))
                    bonus <<= 1;
            }
            sim_dir_effect_add_value(dirEffect, bonus);
            skirmish_add_team_dir_effect_score(sim_team_get_id(dirEffect), bonus);
            ctx = rng_get_context();
            AddText(ctx + HARVEST_TEXT_CURSOR_OFFSET, resource_collected_sim_event_create(&((HarvestEngineerCommand *)cmd)->resourceType));
        }
    }
    ((HarvestEngineerCommand *)cmd)->state = HARVEST_ST_RETURN;
}

/* HARVEST_ST_TURN step of the harvest-engineer command: create a harvest action with
 * step selector HARVEST_STEP_TURN at the command's movePos tile and append it to the
 * command's action queue.
 * NOTE (same execution): the sibling wrappers harvest_engineer_queue_load_action,
 * harvest_engineer_queue_return_delay and harvest_engineer_queue_unload_action build and enqueue other action
 * kinds with the same create-action-then-sim_enqueue_action skeleton. */
void harvest_engineer_queue_harvest_action(s32 cmd) {
    s32 sim_create_harvest_action(s32, M2C_UNK, s32);
    sim_enqueue_action(cmd, sim_create_harvest_action(cmd, HARVEST_STEP_TURN, cmd + HARVEST_CMD_MOVE_POS));
}

/* Queues a scan-query sim command for the harvest-engineer's HARVEST_ST_TO_OWNER
 * state: submits the commanded unit's board tile with scan mode 4, the command's
 * subtype byte as the query parameter, range 1 and list id 0.
 * NOTE (same execution): the other scan-query submit wrappers use the same
 * manager-load / submit skeleton; only the source command, mode and parameters
 * differ. */
void harvest_engineer_submit_owner_scan_query(void *cmd, M2C_UNK unit) {
    s32 get_unit_board_pos(M2C_UNK, M2C_UNK);
    M2C_UNK sim_scan_query_command_submit(s32, void *, M2C_UNK, s32, s32, s32, s32);
    extern s32 g_sim_scan_manager;
    s32 scanManager;

    /* Ask the sim scan manager to find the harvest engineer's owning unit: submit
     * a mode-4 query at the unit's board position with the command's scanParam.
     * NOTE (same execution): the other *_submit helpers in main_02074004.c use the
     * same allocate/init/register/dispatch path through sim_scan_query_command_submit
     * with their own init function and arguments; no byte-identical twin is known. */
    scanManager = g_sim_scan_manager;
    sim_scan_query_command_submit(scanManager, cmd, 4, get_unit_board_pos(unit, 0), (s32)((HarvestEngineerCommand *)cmd)->scanParam, 1, 0);
}

/* Queue the load action that picks up the harvested resource during the
 * harvest-engineer command's HARVEST state: create a load action in mode 6
 * from the command's resourcePos tile (offset 47) and append it to the queue.
 * NOTE (same execution): the sibling wrappers harvest_engineer_queue_harvest_action (harvest action),
 * harvest_engineer_queue_return_delay (delay action) and harvest_engineer_queue_unload_action (unload action) create and
 * enqueue other action kinds with the same two-call skeleton, as does the
 * produce-unit command's step wrapper; none is byte-identical. */
void harvest_engineer_queue_load_action(s32 cmd) {
    s32 sim_create_load_action(s32, M2C_UNK, s32, M2C_UNK);
    sim_enqueue_action(cmd, sim_create_load_action(cmd, 6, cmd + 47, 0));
}

void harvest_engineer_queue_return_delay(s32 cmd) {
    s32 sim_create_delay_action(s32, s32, s32, s32);

    /* HARVEST_ST_RETURN step of the harvest-engineer command: queue a non-repeating
     * HARVEST_RETURN_DELAY_FRAMES delay action (step selector HARVEST_STEP_RETURN_DELAY)
     * on cmd before the unload step. NOTE (same execution): the turn/load/unload step
     * wrappers harvest_engineer_queue_harvest_action, harvest_engineer_queue_load_action and harvest_engineer_queue_unload_action use this same
     * create-action-then-sim_enqueue_action skeleton with their own factories. */
    sim_enqueue_action(cmd, sim_create_delay_action(cmd, HARVEST_STEP_RETURN_DELAY, HARVEST_RETURN_DELAY_FRAMES, 0));
}

void harvest_engineer_queue_unload_action(s32 cmd) {
    s32 make_unload_action(M2C_UNK, M2C_UNK);
    M2C_UNK sim_enqueue_action(M2C_UNK, s32);

    /* HARVEST_ST_FINISH step of the harvest-engineer command: create an unload
     * action with selector HARVEST_STEP_UNLOAD and append it to cmd's action queue.
     * NOTE (same execution): harvest_engineer_queue_harvest_action,
     * harvest_engineer_queue_load_action and harvest_engineer_queue_return_delay
     * build and enqueue other action kinds with the same two-call skeleton. */
    sim_enqueue_action(cmd, make_unload_action(cmd, HARVEST_STEP_UNLOAD));
}

void sim_harvest_engineer_entity_command_slot_12(void *cmd) {
    /* Save a harvest-engineer command: fail-fast serialization of its move/unload
     * tiles, attempt counters, resource type/tile and state into the shared bitstream,
     * staging the 32-bit state at +52 as an s8 stack byte, then the no-op finish hook.
     * SAME EXECUTION as the other entity-command slot_12 save handlers (same
     * bitstream_write_* writer chain, only the field offsets and finish hook differ). */
    s32 bitstream_write_byte_pair(void *);
    s32 bitstream_write_u8_into_byte(s32);
    s32 bitstream_write_u8(s8 *);
    s32 bitstream_write_u8_alt(void *);
    s32 bitstream_write_u16(s32);
    s32 bitstream_write_two_u8(s32);
    s8 stateByte;

    if (bitstream_write_two_u8(cmd + 24) != 0) {
        return;
    }
    if (bitstream_write_two_u8(cmd + 32) != 0) {
        return;
    }
    if (bitstream_write_u8(cmd + 40) != 0) {
        return;
    }
    if (bitstream_write_u16(cmd + 42) != 0) {
        return;
    }
    if (bitstream_write_u16(cmd + 44) != 0) {
        return;
    }
    if (bitstream_write_u8_into_byte(cmd + 46) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(cmd + 47) != 0) {
        return;
    }
    stateByte = (s8)M2C_FIELD(cmd, s32 *, 52);
    if (bitstream_write_u8(&stateByte) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(cmd + 56) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(cmd + 57) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(cmd + 59) != 0) {
        return;
    }
    entity_command_save_finish(cmd);
}

void sim_harvest_engineer_entity_command_slot_13(void *cmd) {
    /* Load a harvest-engineer command: fail-fast deserialization of its move/unload
     * tiles, attempt counters, resource type/tile and state from the shared bitstream,
     * staging the 32-bit state at +52 through a u8 stack byte, then the no-op finish hook.
     * SAME EXECUTION as the other entity-command slot_13 load handlers (same
     * bitstream_read_* reader chain, only the field offsets and finish hook differ). */
    s32 bitstream_read_byte_pair(void *);
    s32 bitstream_read_u8_into_byte(s32);
    s32 bitstream_read_u8(u8 *);
    s32 bitstream_read_u8_alt(void *);
    s32 bitstream_read_u16(s32);
    s32 bitstream_read_two_u8(s32);
    u8 stateByte;

    if (bitstream_read_two_u8(cmd + 24) != 0) {
        return;
    }
    if (bitstream_read_two_u8(cmd + 32) != 0) {
        return;
    }
    if (bitstream_read_u8(cmd + 40) != 0) {
        return;
    }
    if (bitstream_read_u16(cmd + 42) != 0) {
        return;
    }
    if (bitstream_read_u16(cmd + 44) != 0) {
        return;
    }
    if (bitstream_read_u8_into_byte(cmd + 46) != 0) {
        return;
    }
    if (bitstream_read_byte_pair(cmd + 47) != 0) {
        return;
    }
    if (bitstream_read_u8(&stateByte) != 0) {
        return;
    }
    M2C_FIELD(cmd, s32 *, 52) = (s32)stateByte;
    if (bitstream_read_u8_alt(cmd + 56) != 0) {
        return;
    }
    if (bitstream_read_byte_pair(cmd + 57) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(cmd + 59) != 0) {
        return;
    }
    entity_command_load_finish(cmd);
}

/* Construct an idle-engineer entity command: install the slot-handler vtable and
 * a zero tick counter, then schedule the first wander threshold a base interval
 * plus a small random delay (0..10) from now.
 * NOTE (same execution): sim_combat_stand_ground_wander_step (main_02066DB4.c)
 * schedules the same counter/threshold step with NPC_WANDER_INTERVAL, and the
 * other sim_*_entity_command_construct helpers share the base-init/vtable setup;
 * no other function runs this exact construction. */
void *sim_idle_engineer_entity_command_construct(void *command) {
    s32 rng_get_context(void);
    s32 rng_next_scaled(s32, M2C_UNK *, s32, s32);
    extern M2C_UNK g_idle_engineer_entity_command_vtable;
    extern M2C_UNK g_idle_engineer_rng_state;

    /* Construct an idle-engineer command: install its slot-handler vtable, reset the
     * tick counter and schedule the first wander 30 + a small random number of ticks
     * away. SAME EXECUTION: sim_combat_stand_ground_entity_command_construct uses the
     * identical "counter = 0; next = counter + interval + jitter" scheduling shape
     * (with a different vtable/RNG state), and the idle-mine constructor sim_idle_mine_entity_command_construct
     * shares this base-init/vtable-install opening. */
    entity_command_base_init(command, IDLE_ENGINEER_CMD_KIND);
    M2C_FIELD(command, M2C_UNK **, IDLE_ENGINEER_CMD_VTABLE) = &g_idle_engineer_entity_command_vtable;
    M2C_FIELD(command, s32 *, IDLE_ENGINEER_CMD_TICKS) = 0;
    M2C_FIELD(command, s32 *, IDLE_ENGINEER_CMD_NEXT_WANDER) = (s32)(M2C_FIELD(command, s32 *, IDLE_ENGINEER_CMD_TICKS) + IDLE_ENGINEER_WANDER_INTERVAL + rng_next_scaled(rng_get_context(), &g_idle_engineer_rng_state, 20, 10));
    return command;
}

/* Vtable slot 05 of the idle-engineer entity command: an intentionally empty
 * no-op hook, left as a bare `bx lr` body.
 * SAME EXECUTION (byte-identical): sim_freeze_entity_command_slot_05,
 * sim_die_entity_command_slot_05, sim_stop_entity_command_slot_05,
 * sim_assist_structure_entity_command_slot_05,
 * sim_construct_structure_entity_command_slot_05,
 * sim_garrison_entity_command_slot_05 and
 * sim_harvest_engineer_entity_command_slot_05 are the same empty
 * parameterless no-op. */
void sim_idle_engineer_entity_command_slot_05(void) {
}

/* Vtable slot 08 of the idle-engineer entity command: release the pending command
 * held by the entity this command targets, ignoring the command itself.
 * NOTE (same execution): sim_freeze_entity_command_slot_08 (main_0206AB94.c) and
 * sim_stop_entity_command_slot_08 (main_02074004.c) run this identical one-call
 * entity_release_command chain; no other function runs it exactly. */
void sim_idle_engineer_entity_command_slot_08(void *command, void *entity) {
    void entity_release_command(void *);
    entity_release_command(entity);
}

/* One tick of the idle-engineer command: drop listeners that no longer apply,
 * then advance the tick counter and, once it reaches the wander threshold, pick
 * a new NPC wander direction and schedule the next threshold.  The opening
 * prune/check/release sequence is shared by every sim_*_entity_command_slot_09;
 * sim_combat_stand_ground_wander_step runs the same counter/threshold wander step with other fields.
 * No other function runs this exact execution. */
void sim_idle_engineer_entity_command_slot_09(void *cmd, M2C_UNK unit) {
    void sim_entity_command_prune_entity_listeners(void *, M2C_UNK);
    s32 entity_command_all_listeners_flagged(void *, M2C_UNK);
    void entity_command_listeners_release_all(void *);
    M2C_UNK sim_npc_wander_direction(M2C_UNK);
    s32 rng_get_context();
    s32 rng_next_scaled(s32, M2C_UNK *, s32, M2C_UNK);
    extern M2C_UNK g_idle_engineer_rng_state;
    u32 ticks;

    sim_entity_command_prune_entity_listeners(cmd, unit);
    if (entity_command_all_listeners_flagged(cmd, unit) == 0) {
        return;
    }
    entity_command_listeners_release_all(cmd);
    ticks = M2C_FIELD(cmd, u32 *, IDLE_ENGINEER_CMD_TICKS) + 1;
    M2C_FIELD(cmd, u32 *, IDLE_ENGINEER_CMD_TICKS) = ticks;
    if (ticks < (u32)M2C_FIELD(cmd, u32 *, IDLE_ENGINEER_CMD_NEXT_WANDER)) {
        return;
    }
    sim_npc_wander_direction(unit);
    M2C_FIELD(cmd, u32 *, IDLE_ENGINEER_CMD_NEXT_WANDER) = (u32)(M2C_FIELD(cmd, u32 *, IDLE_ENGINEER_CMD_TICKS) + IDLE_ENGINEER_WANDER_INTERVAL + rng_next_scaled(rng_get_context(), &g_idle_engineer_rng_state, 56, 10));
}

/* Vtable slot 10 (release query) of the idle-engineer entity command: the wander
 * command has no busy state, so it always reports itself releasable.
 * SAME EXECUTION: the slot-10 release queries of the idle-mine, idle-no-action
 * and idle-production-structure commands (sim_idle_mine_entity_command_slot_10,
 * sim_idle_no_action_entity_command_slot_10,
 * sim_idle_production_structure_entity_command_slot_10) return 1 the same way. */
s32 sim_idle_engineer_entity_command_slot_10(void) {
    return 1;
}

/* Vtable slot 11 of the idle-engineer entity command: release predicate stub.  The
 * idle-engineer command has no extra release condition, so it always answers 0
 * (its slot-10 release query, sim_idle_engineer_entity_command_slot_10, always
 * answers 1).
 * SAME EXECUTION: byte-identical to the other idle command slot_11 stubs,
 * sim_idle_mine_entity_command_slot_11, sim_idle_no_action_entity_command_slot_11,
 * sim_idle_production_structure_entity_command_slot_11 and
 * sim_mark_for_destruction_entity_command_slot_11. */
s32 sim_idle_engineer_entity_command_slot_11(void) {
    return 0;
}

void sim_idle_engineer_entity_command_slot_12(s32 command) {
    s32 bitstream_write_u32(s32);
    M2C_UNK entity_command_save_finish(s32);

    /* SaveState handler for the idle-engineer entity command: write the tick counter
     * and the next-wander threshold to the shared bitstream in fail-fast order, then
     * call the no-op finish hook. NOTE (same execution): slot_13 is the identical
     * chain with bitstream_read_u32 / entity_command_load_finish, and the other
     * sim_*_entity_command_slot_12 writers use the same fail-fast chain with their
     * own field layouts. */
    if (bitstream_write_u32(command + IDLE_ENGINEER_CMD_TICKS) != 0) {
        return;
    }
    if (bitstream_write_u32(command + IDLE_ENGINEER_CMD_NEXT_WANDER) != 0) {
        return;
    }
    entity_command_save_finish(command);
}

/* LoadState vtable slot: fail-fast read of the idle-engineer command's two u32
   fields (frame counter, wander threshold) from the save bitstream, ending in the
   no-op finish hook. NOTE (same execution): sim_idle_engineer_entity_command_slot_12
   writes this exact layout with bitstream_write_u32, and the other
   sim_*_entity_command_slot_13 loaders share the fail-fast reader chain with their
   own field layouts; none is a byte-identical twin. */
void sim_idle_engineer_entity_command_slot_13(s32 cmd) {
    s32 bitstream_read_u32(s32);
    M2C_UNK entity_command_load_finish(s32);
    if (bitstream_read_u32(cmd + IDLE_ENGINEER_CMD_TICKS) != 0) {
        return;
    }
    if (bitstream_read_u32(cmd + IDLE_ENGINEER_CMD_NEXT_WANDER) != 0) {
        return;
    }
    entity_command_load_finish(cmd);
}

/* Destroy (vtable slot 07) for the idle-engineer entity command: release the command
 * base (restore its vtable, drop listeners, unlink from the sim scan manager and destroy
 * the embedded listener list), free the command's effect allocation, then return the
 * (now freed) command pointer. NOTE (same execution): sim_idle_production_structure_entity_command_slot_07,
 * sim_idle_mine_entity_command_slot_07, sim_mark_for_destruction_entity_command_slot_07,
 * sim_construct_structure_entity_command_slot_07 and sim_die_entity_command_slot_07 run
 * this identical base-release / effect_free / return-self chain. */
s32 sim_idle_engineer_entity_command_slot_07(s32 command) {
    M2C_UNK effect_free(s32);
    entity_command_base_release();
    effect_free(command);
    return command;
}

/* Non-deleting destructor (vtable slot 06) for the idle-engineer entity command: release the
 * command base (restore its vtable, drop listeners, unlink from the sim scan manager) but leave
 * the allocation intact, then return the command pointer. NOTE (same execution):
 * sim_idle_mine_entity_command_slot_06, sim_idle_no_action_entity_command_slot_06 and
 * sim_move_projectile_base_entity_command_slot_06 run this same release-and-return-self chain;
 * sim_idle_engineer_entity_command_slot_07 is the deleting twin that also calls effect_free. */
s32 sim_idle_engineer_entity_command_slot_06(s32 command) {
    M2C_UNK entity_command_base_release();
    entity_command_base_release();
    return command;
}

void *sim_idle_mine_entity_command_construct(void *command) {
    M2C_UNK entity_command_base_init(void *, M2C_UNK);
    extern M2C_UNK g_idle_mine_entity_command_vtable;

    /* Build the idle-mine entity command: install its slot-handler vtable and start the
     * countdown at IDLE_MINE_CMD_TICK_RESET. NOTE (same execution): the base-init/vtable
     * opening is shared with the other sim_*_entity_command_construct helpers (e.g.
     * sim_idle_engineer_entity_command_construct), and sim_idle_mine_entity_command_slot_09
     * reloads this same countdown with IDLE_MINE_CMD_TICK_RESET; no byte-identical twin. */
    entity_command_base_init(command, IDLE_MINE_CMD_KIND);
    M2C_FIELD(command, M2C_UNK **, IDLE_MINE_CMD_VTABLE) = &g_idle_mine_entity_command_vtable;
    M2C_FIELD(command, s32 *, IDLE_MINE_CMD_TICKS) = IDLE_MINE_CMD_TICK_RESET;
    return command;
}

/* Vtable slot 05 of the idle-mine entity command: an intentionally empty no-op hook.
 * SAME EXECUTION (byte-identical): sim_idle_engineer_entity_command_slot_05,
 * sim_freeze_entity_command_slot_05, sim_die_entity_command_slot_05,
 * sim_stop_entity_command_slot_05, sim_assist_structure_entity_command_slot_05,
 * sim_construct_structure_entity_command_slot_05 and
 * sim_garrison_entity_command_slot_05 are the same empty parameterless no-op. */
void sim_idle_mine_entity_command_slot_05(void) {
}

void sim_idle_mine_entity_command_slot_08(void *cmd, void *entity) {
    s32 ms_to_frames(s32);
    s32 sim_create_delay_action(s32, s32, s32, s32);
    s32 sim_enqueue_action(s32, s32);
    u16 delayFrames;
    s32 action;
    /* Vtable slot 08 of the idle-mine command: for a plain unit (catalog category
     * NONE) queue a delayed action after 2500 ms, then cache the entity's last
     * targeted tile as the command's selected-unit query position.  The catalog
     * guard is the same inlined UNIT_WORLD -> CATALOG_INFO -> CATALOG_CATEGORY
     * check used by the harvest/assist eligibility factory; no byte-identical
     * whole-function twin. */
    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, UNIT_WORLD), void **, CATALOG_INFO), u8 *, CATALOG_CATEGORY) != CATALOG_CATEGORY_NONE) {
        goto done;
    }
    delayFrames = (u16)ms_to_frames(2500);
    action = sim_create_delay_action((s32)cmd, 0, delayFrames, 1);
    sim_enqueue_action((s32)cmd, action);
done:
    M2C_FIELD(cmd, u8 *, IDLE_MINE_QUERY_POS) = M2C_FIELD(entity, u8 *, SIM_ENT_TARGET_POS);
    M2C_FIELD(cmd, u8 *, IDLE_MINE_QUERY_POS + 1) = M2C_FIELD(entity, u8 *, SIM_ENT_TARGET_POS + 1);
}
