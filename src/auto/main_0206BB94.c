/* 21 functions from 0x0206BB94 to 0x0206C7A0 (main), found by ds-decomp. */
#include "common.h"

#include "entity_command_vtbl.h"

typedef struct {
    u8 x;
} One;


/* Builds a garrison place-unit entity command: base-init with the garrison kind,
 * install the command's own vtable, clear its state, copy the caller's 2-byte
 * unit ref into +28 and clear the attempt byte, returning the command.
 * NOTE (same execution): func_0206bc40 is the harvest-engineer twin with the same
 * state/ref/attempt layout at different offsets; the other sim_* entity-command
 * constructors share only the base-init/vtable-install skeleton. */
void *sim_garrison_entity_command_construct(void *command, void *unitRef) {
    M2C_UNK entity_command_base_init(void *, M2C_UNK);
    extern M2C_UNK g_sim_garrison_entity_command_vtable;
    struct Pair {
        u8 a;
        u8 b;
    };
    u32 zero;

    entity_command_base_init(command, SIM_GARRISON_ENTITY_CMD_KIND);
    M2C_FIELD(command, M2C_UNK **, SIM_GARRISON_CMD_VTABLE) = &g_sim_garrison_entity_command_vtable;
    zero = 0;
    M2C_FIELD(command, s32 *, GARRISON_CMD_STATE) = zero;
    *(struct Pair *)((u8 *)command + GARRISON_CMD_UNIT_REF) = *(struct Pair *)unitRef;
    M2C_FIELD(command, u8 *, GARRISON_CMD_ATTEMPTS) = zero;
    return command;
}

/* Vtable slot 05 of the garrison entity command: an intentionally empty no-op
 * hook (the original's removed/optional override), left as a bare `bx lr` body.
 * SAME EXECUTION (byte-identical): sim_freeze_entity_command_slot_05,
 * sim_die_entity_command_slot_05, sim_stop_entity_command_slot_05,
 * sim_assist_structure_entity_command_slot_05,
 * sim_construct_structure_entity_command_slot_05 and
 * sim_harvest_engineer_entity_command_slot_05 are the same empty parameterless
 * no-op. */
void sim_garrison_entity_command_slot_05(void) {
}

void sim_garrison_entity_command_slot_08(void *cmd, void *entity) {
    /* Garrison command validation (vtable slot 08): abort when no unit is
     * selected, or when the selected unit is a spell caster (ITEM_CAT_SPELL_A)
     * whose entity has a nonzero tile-type-3 stat; otherwise clear the placement
     * attempt counter and enter the tile-search state.
     * NOTE (same execution): no byte-identical twin; the category-5 / tile-stat-3
     * rejection is the same test made by sim_load_target_check and
     * unit_group_can_hold_selected_unit. */
    s32 unit_info_tile_type_stat(s32, M2C_UNK);
    void *get_selected_unit(s32);
    void *unit;

    unit = get_selected_unit(cmd + GARRISON_CMD_UNIT_REF);
    if (unit == NULL) {
        M2C_FIELD(cmd, s32 *, GARRISON_CMD_STATE) = GARRISON_ST_ABORT;
        return;
    }
    if ((M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY) == ITEM_CAT_SPELL_A) &&
        (unit_info_tile_type_stat(M2C_FIELD(entity, s32 *, SIM_ENT_INFO_PTR), UNIT_INFO_STAT_TILE_TYPE_3) != 0)) {
        M2C_FIELD(cmd, s32 *, GARRISON_CMD_STATE) = GARRISON_ST_ABORT;
        return;
    }
    M2C_FIELD(cmd, s8 *, GARRISON_CMD_ATTEMPTS) = 0;
    M2C_FIELD(cmd, s32 *, GARRISON_CMD_STATE) = GARRISON_ST_FIND_TILE;
}

#pragma cplusplus on
/* Queues the selected garrison unit's placement: validates the command, picks a
 * free tile in the unit's footprint and queues the move, retrying by moving
 * closer. func_0206bc40 has the same execution with different field offsets. */
extern "C" void sim_garrison_entity_command_slot_09(void *cmd, M2C_UNK entity) {
    void *get_selected_unit(s32);
    void *sim_command_find_action_by_id(void *, int);
    int entity_command_all_listeners_flagged(void *, M2C_UNK);
    int copy_byte_board_pos(M2C_UNK *, int);
    s32 catalog_get_part_offset(s32), sim_create_load_action(void *, M2C_UNK, void *, M2C_UNK), sim_create_astar_move_action(void *, M2C_UNK, M2C_UNK *),
        get_unit_board_pos(void *, M2C_UNK), find_best_placement_tile(M2C_UNK *, M2C_UNK, M2C_UNK *, M2C_UNK *, s32), stack_pos_list_contains(M2C_UNK *, M2C_UNK *);
    M2C_UNK list_unit_footprint(M2C_UNK, M2C_UNK *), sim_enqueue_action(void *, s32), sim_entity_command_prune_entity_listeners(void *, M2C_UNK), entity_command_listeners_release_all(void *),
        stack_pos_list_init(M2C_UNK *, M2C_UNK), stack_pos_list_destructor(M2C_UNK *), vector2u8_init(M2C_UNK *);
    M2C_UNK footprint[40], candidatePos[2], unitPos[2], areaSize[2];
    s32 allowBlocked;
    u32 stateBefore, state;
    u8 attempts;
    void *unit, *idleUnit;

    if (((struct EntityCommandVtbl *)cmd)->m11(entity) != 0)
        return;
    unit = get_selected_unit((s32)((u8 *)cmd + GARRISON_CMD_UNIT_REF));
    if (unit == NULL) {
        stateBefore = M2C_FIELD(cmd, u32 *, GARRISON_CMD_STATE);
        if (stateBefore != GARRISON_ST_WAIT_UNIT || stateBefore != GARRISON_ST_ABORT) {
            if (stateBefore == GARRISON_ST_FIND_TILE) {
                idleUnit = sim_command_find_action_by_id(cmd, 8);
                if (idleUnit != NULL)
                    M2C_FIELD(idleUnit, s8 *, 17) = 1;
            }
            M2C_FIELD(cmd, u32 *, GARRISON_CMD_STATE) = GARRISON_ST_WAIT_UNIT;
        }
    }
    sim_entity_command_prune_entity_listeners(cmd, entity);
    if (entity_command_all_listeners_flagged(cmd, entity) == 0)
        return;
    entity_command_listeners_release_all(cmd);
    if (M2C_FIELD(cmd, u32 *, GARRISON_CMD_STATE) == GARRISON_ST_WAIT_UNIT) {
        M2C_FIELD(cmd, u32 *, GARRISON_CMD_STATE) = GARRISON_ST_ABORT;
        return;
    }
    state = M2C_FIELD(cmd, volatile u32 *, GARRISON_CMD_STATE);
    switch (state) {
    case GARRISON_ST_FIND_TILE:
        vector2u8_init(candidatePos);
        copy_byte_board_pos(unitPos, get_unit_board_pos(unit, 0));
        copy_byte_board_pos(areaSize, catalog_get_part_offset(M2C_FIELD(unit, s32 *, 224)));
        attempts = M2C_FIELD(cmd, u8 *, GARRISON_CMD_ATTEMPTS);
        allowBlocked = 1;
        if (attempts == 2)
            allowBlocked = 0;
        M2C_FIELD(cmd, u8 *, GARRISON_CMD_ATTEMPTS) = (u8)(M2C_FIELD(cmd, volatile u8 *, GARRISON_CMD_ATTEMPTS) + 1);
        if ((u32)attempts > GARRISON_MAX_ATTEMPTS) {
            M2C_FIELD(cmd, u32 *, GARRISON_CMD_STATE) = GARRISON_ST_ABORT;
            return;
        }
        if (find_best_placement_tile(candidatePos, entity, areaSize, unitPos, allowBlocked) != 0) {
            stack_pos_list_init(footprint, 1);
            list_unit_footprint(entity, footprint);
            if (stack_pos_list_contains(footprint, candidatePos) != 0) {
                M2C_FIELD(cmd, u32 *, GARRISON_CMD_STATE) = GARRISON_ST_MOVE;
                stack_pos_list_destructor(footprint);
                return;
            }
            sim_enqueue_action(cmd, sim_create_astar_move_action(cmd, 0, candidatePos));
            M2C_FIELD(cmd, u32 *, GARRISON_CMD_STATE) = GARRISON_ST_FIND_TILE;
            stack_pos_list_destructor(footprint);
            return;
        }
        if ((u32)M2C_FIELD(cmd, u8 *, GARRISON_CMD_ATTEMPTS) >= GARRISON_MAX_ATTEMPTS) {
            M2C_FIELD(cmd, u32 *, GARRISON_CMD_STATE) = GARRISON_ST_ABORT;
            return;
        }
    case GARRISON_ST_MOVE:
        sim_enqueue_action(cmd, sim_create_load_action(cmd, 1, (u8 *)cmd + GARRISON_CMD_UNIT_REF, 0));
        M2C_FIELD(cmd, u32 *, GARRISON_CMD_STATE) = GARRISON_ST_MOVE;
    case GARRISON_ST_DONE:
    case GARRISON_ST_ABORT:
    case GARRISON_ST_WAIT_UNIT:
    default:
        return;
    }
}
extern "C" s32 sim_garrison_entity_command_slot_10(void *cmd, M2C_UNK entity) {
    s32 entity_command_all_listeners_accept(void *, M2C_UNK);
    s32 state;
    struct EntityCommandVtbl *obj = (struct EntityCommandVtbl *)cmd;
    /* Vtable slot 10: release query for the garrison place-unit command. State 1
     * (moving) is never releasable; state 0 (searching for a tile) is promoted to
     * 4 (waiting for a unit).  Release succeeds only when every listener still
     * accepts the entity (entity_command_all_listeners_accept) and the command's m11 predicate accepts
     * it.  Same execution shape as the other sim_*_entity_command_slot_10 release
     * queries (e.g. sim_research_upgrade_entity_command_slot_10,
     * sim_repair_structure_entity_command_slot_10), which use different state
     * thresholds; no byte-identical twin. */
    state = M2C_FIELD(cmd, s32 *, GARRISON_CMD_STATE);
    if (state == GARRISON_ST_MOVE)
        return 0;
    if (state < GARRISON_ST_DONE)
        M2C_FIELD(cmd, s32 *, GARRISON_CMD_STATE) = GARRISON_ST_WAIT_UNIT;
    if (entity_command_all_listeners_accept(cmd, entity) != 0) {
        if (obj->m11(entity) != 0)
            return 1;
    }
    return 0;
}
#pragma cplusplus off
s32 sim_garrison_entity_command_slot_11(void *self) {
    s32 entity_command_all_listeners_flagged();
    s32 state;
    s32 stateValid;
    s32 ready;

    /* Vtable slot 11: "can this command be dropped?" Returns nonzero only when every
     * listener has flagged the entity for removal and the garrison state is done (2)
     * or aborted (3). SAME EXECUTION as the other sim_*_entity_command_slot_11 release
     * queries, which test each command's own finished-state pair. */
    ready = 0;
    if (entity_command_all_listeners_flagged() != 0) {
        state = M2C_FIELD(self, s32 *, GARRISON_CMD_STATE);
        stateValid = 1;
        if ((state != GARRISON_ST_DONE) && (state != GARRISON_ST_ABORT)) {
            stateValid = 0;
        }
        if (stateValid != 0) {
            ready = 1;
        }
    }
    return ready;
}

void sim_garrison_entity_command_slot_00(void *cmd, s32 eventId, void *event) {
    s32 classify_action_kind(void *);
    void *get_selected_unit(s32);
    void *rng_get_context(void);
    s32 step;
    s32 family;
    s32 state;
    s32 actionKind;
    void *unit;

    /* Vtable slot 00: a phase event advances placement from its step result; a
     * finished-action event either stamps the chosen unit's last-seen tick and
     * completes, retries placement or aborts by action kind; event 10 is ignored.
     * sim_repair_structure_entity_command_slot_00 has the same event-dispatch
     * shape with different ids and abort codes, and classify_action_kind is the
     * byte-identical twin of get_action_kind_family/get_action_type. */
    switch (eventId) {
    case SIM_GARRISON_EVT_PHASE:
        step = M2C_FIELD(event, s32 *, GARRISON_EVT_STEP);
        switch (step) {
        case 1:
            M2C_FIELD(cmd, s32 *, GARRISON_CMD_STATE) = GARRISON_ST_FIND_TILE;
            break;
        case 2:
            M2C_FIELD(cmd, s8 *, GARRISON_CMD_ATTEMPTS) = 0;
            M2C_FIELD(cmd, s32 *, GARRISON_CMD_STATE) = GARRISON_ST_MOVE;
            break;
        case 3:
            break;
        default:
            M2C_FIELD(cmd, s32 *, GARRISON_CMD_STATE) = GARRISON_ST_ABORT;
            break;
        }
        break;
    case SIM_GARRISON_EVT_ACTION:
        family = classify_action_kind(event);
        switch (family) {
        case 0:
            unit = get_selected_unit(cmd + GARRISON_CMD_UNIT_REF);
            if (unit != NULL) {
                M2C_FIELD(unit, s32 *, UNIT_LAST_SEEN_TICK) = M2C_FIELD(rng_get_context(), s32 *, RNG_FRAME_COUNTER);
            }
            M2C_FIELD(cmd, s32 *, GARRISON_CMD_STATE) = GARRISON_ST_DONE;
            break;
        case 1:
            state = M2C_FIELD(cmd, s32 *, GARRISON_CMD_STATE);
            actionKind = M2C_FIELD(event, s32 *, SIM_ACTION_KIND);
            if ((state != GARRISON_ST_WAIT_UNIT) || (actionKind != SIM_ACTION_KIND_CANCEL)) {
                if (actionKind == SIM_ACTION_KIND_RETRY) {
                    M2C_FIELD(cmd, s32 *, GARRISON_CMD_STATE) = GARRISON_ST_FIND_TILE;
                } else {
                    M2C_FIELD(cmd, s32 *, GARRISON_CMD_STATE) = GARRISON_ST_ABORT;
                }
            }
            break;
        default:
            M2C_FIELD(cmd, s32 *, GARRISON_CMD_STATE) = GARRISON_ST_ABORT;
            break;
        }
        break;
    case SIM_GARRISON_EVT_IGNORE:
        return;
    }
}

void sim_garrison_entity_command_slot_12(void *cmd) {
    /* SaveState (vtable slot 12): stream the garrison place-unit command's state,
     * selected-unit reference and attempt counter into the save bitstream in
     * fail-fast order, then call the no-op finish hook.  Same execution as the
     * other sim_*_entity_command_slot_12 writers, which run the same
     * bitstream_write_* chain over their own command layouts. */
    s32 bitstream_write_byte_pair(void *);
    s32 bitstream_write_u8(s8 *);
    M2C_UNK entity_command_save_finish(void *);
    s8 stateByte;

    stateByte = (s8)M2C_FIELD(cmd, s32 *, GARRISON_CMD_STATE);
    if (bitstream_write_u8(&stateByte) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(cmd + GARRISON_CMD_UNIT_REF) != 0) {
        return;
    }
    if (bitstream_write_u8(cmd + GARRISON_CMD_ATTEMPTS) != 0) {
        return;
    }
    entity_command_save_finish(cmd);
}

void sim_garrison_entity_command_slot_13(void *cmd) {
    s32 bitstream_read_byte_pair(s32);
    s32 bitstream_read_u8(u8 *);
    M2C_UNK entity_command_load_finish(void *);
    u8 state;

    /* LoadState (vtable slot 13): restore the garrison place-unit command's state,
       selected-unit reference and attempt counter from the save bitstream in
       fail-fast order, then call the no-op finish hook.  This is the inverse of
       sim_garrison_entity_command_slot_12.  SAME EXECUTION:
       sim_repair_structure_entity_command_slot_13 and sim_move_engineer_entity_command_slot_13
       read the same three fields with the same readers; sim_retire_entity_command_slot_13
       is the same fail-fast skeleton with different field offsets/readers. */
    if (bitstream_read_u8(&state) != 0) {
        return;
    }
    M2C_FIELD(cmd, s32 *, GARRISON_CMD_STATE) = (s32)state;
    if (bitstream_read_byte_pair(cmd + GARRISON_CMD_UNIT_REF) != 0) {
        return;
    }
    if (bitstream_read_u8(cmd + GARRISON_CMD_ATTEMPTS) != 0) {
        return;
    }
    entity_command_load_finish(cmd);
}

/* Vtable slot 07 (deleting destructor) of the garrison entity command: release the
 * base command (restore its vtable, drop listeners, unlink it from the scan manager
 * and destroy its listener list), then free the command allocation and return the
 * handle. SAME EXECUTION: byte-for-byte identical to
 * sim_harvest_engineer_entity_command_slot_07; every other sim_*_entity_command_slot_07
 * runs the same release-then-effect_free sequence for its own command class. */
s32 sim_garrison_entity_command_slot_07(s32 command) {
    M2C_UNK effect_free(s32);
    entity_command_base_release();
    effect_free(command);
    return command;
}

/* Vtable slot 06 (non-deleting destructor) of the garrison entity command: release the
 * base command (restore its vtable, drop listeners, unlink it from the scan manager and
 * destroy its listener list) without freeing the allocation, and return the command.
 * SAME EXECUTION: byte-for-byte identical to sim_harvest_engineer_entity_command_slot_06;
 * sim_garrison_entity_command_slot_07 is this teardown followed by effect_free. */
s32 sim_garrison_entity_command_slot_06(s32 command) {
    M2C_UNK entity_command_base_release();
    entity_command_base_release();
    return command;
}

void *harvest_assist_entity_command_construct(void *arg0, void *arg1, u8 arg2) {
    s32 entity_command_base_init(void *, s32);
    void init_byte_board_pos(void *, s32, s32);
    void *get_current_ref(void);
    void *get_query_param_pair(void);
    extern void *data_02149d0c;
    u8 zero;
    void *temp;
    u8 b1, b0;

    entity_command_base_init(arg0, 10);
    *(void **)arg0 = &data_02149d0c;
    copy_byte_board_pos((u8 *)arg0 + 24, arg1);
    init_byte_board_pos((u8 *)arg0 + 32, 0, 0);
    *(u8 *)((u8 *)arg0 + 40) = arg2;
    *(u16 *)((u8 *)arg0 + 42) = 0;
    *(u16 *)((u8 *)arg0 + 44) = 4;
    temp = get_query_param_pair();
    *(u8 *)((u8 *)arg0 + 46) = *(u8 *)temp;

    temp = get_current_ref();
    b0 = *(u8 *)temp;
    b1 = *((u8 *)temp + 1);
    zero = 0;
    *(u8 *)((u8 *)arg0 + (short)47) = b0;
    *(u8 *)((u8 *)arg0 + 48) = b1;
    *(s32 *)((u8 *)arg0 + 52) = 0;
    *(u8 *)((u8 *)arg0 + 56) = zero;

    temp = get_current_ref();
    b0 = *(u8 *)temp;
    b1 = *((u8 *)temp + 1);
    *(u8 *)((u8 *)arg0 + 58) = b1;
    *(u8 *)((u8 *)arg0 + 57) = b0;
    *(u8 *)((u8 *)arg0 + 59) = 0;
    return arg0;
}

/* Non-deleting destructor (vtable slot 06) of the harvest-engineer entity command:
 * run the shared entity-command base teardown (restore the base vtable, drop every
 * listener, unlink from the sim scan manager and destroy the listener list) and
 * hand back the command handle without freeing its allocation. SAME EXECUTION:
 * byte-identical to sim_garrison_entity_command_slot_06,
 * sim_assist_structure_entity_command_slot_06 and sim_produce_unit_entity_command_slot_06;
 * the slot_07 siblings add effect_free before returning. */
s32 sim_harvest_engineer_entity_command_slot_06(s32 command) {
    entity_command_base_release();
    return command;
}

/* Vtable slot 07 (deleting destructor) of the harvest-engineer entity command:
 * release the base command (restore its vtable, drop every listener, unlink it from
 * the scan manager and destroy its listener list), then free the command allocation
 * and return the handle. SAME EXECUTION: byte-for-byte identical to
 * sim_garrison_entity_command_slot_07, which runs the same
 * entity_command_base_release + effect_free sequence; slot_06 is this teardown
 * without the final effect_free. */
s32 sim_harvest_engineer_entity_command_slot_07(s32 command) {
    M2C_UNK effect_free(s32);
    entity_command_base_release();
    effect_free(command);
    return command;
}

/* Vtable slot 05 of the harvest-engineer entity command: an intentionally empty
 * no-op hook (the original's optional override), left as a bare `bx lr` body.
 * SAME EXECUTION (byte-identical): sim_freeze_entity_command_slot_05,
 * sim_die_entity_command_slot_05, sim_stop_entity_command_slot_05,
 * sim_assist_structure_entity_command_slot_05,
 * sim_construct_structure_entity_command_slot_05 and
 * sim_garrison_entity_command_slot_05 are the same empty parameterless no-op. */
void sim_harvest_engineer_entity_command_slot_05(void) {
}

/* Copies the entity's team ref and board cursor into the command, then, when its
 * catalog-category gate is clear, queues a harvest action event for that team ref
 * on the simulation text buffer. SAME EXECUTION: no byte-identical twin; the
 * GetTextBuffer/create_action_event/AddText tail and the copy/gate shape are shared
 * with the other slot-08 handlers (notably sim_produce_unit_entity_command_slot_08
 * with a different gate and action id). */
void sim_harvest_engineer_entity_command_slot_08(void *cmd, void *entity) {
    s32 GetTextBuffer(void);
    s32 AddText(s32, s32);
    s32 create_action_event(One, s32);
    s32 textBuffer;
    One teamRef;

    M2C_FIELD(cmd, u8 *, HARVEST_CMD_TEAM_REF) = M2C_FIELD(entity, u8 *, SIM_ENT_TEAM_REF);
    M2C_FIELD(cmd, u8 *, HARVEST_CMD_CURSOR_X) = M2C_FIELD(entity, u8 *, SIM_ENT_CURSOR_PAIR);
    M2C_FIELD(cmd, u8 *, HARVEST_CMD_CURSOR_Y) = M2C_FIELD(entity, u8 *, SIM_ENT_CURSOR_PAIR + 1);
    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, UNIT_WORLD), void **, CATALOG_INFO), u8 *, CATALOG_CATEGORY) != 0)
        return;
    textBuffer = GetTextBuffer();
    teamRef = *(One *)((u8 *)entity + SIM_ENT_TEAM_REF);
    AddText(textBuffer, create_action_event(teamRef, SIM_HARVEST_ACTION_ID));
}

/* Slot 01 of the harvest-engineer command vtable: consume a queued action's
 * result. Only assist actions (kind 4) matter; an accepted one copies its board
 * position into the command's movePos and advances to POSITION, a rejected one
 * cancels. NOTE (same execution): the board-position copy helper is byte-identical
 * to sim_action_copy_embedded_board_pos and sim_action_copy_stop_candidate_board_pos (main_0205971C.c). */
void sim_harvest_engineer_entity_command_slot_01(HarvestEngineerCommand *cmd, void *action) {
    void harvest_cmd_copy_action_pos(M2C_UNK, s32);
    ByteBoardPos actionPos;
    s32 actionState;

    if (M2C_FIELD(action, u8 *, HARVEST_ACT_KIND) != HARVEST_ACT_ASSIST) {
        return;
    }
    actionState = M2C_FIELD(action, s32 *, HARVEST_ACT_STATE);
    if (actionState != HARVEST_ACT_ACCEPT) {
        if (actionState == HARVEST_ACT_REJECT) {
            cmd->state = HARVEST_ST_CANCEL;
        }
        return;
    }
    harvest_cmd_copy_action_pos((s32)&actionPos, (s32)action);
    cmd->movePos[BOARD_POS_X] = actionPos.x;
    cmd->movePos[BOARD_POS_Y] = actionPos.y;
    cmd->state = HARVEST_ST_POSITION;
}

/* Copy the tagged ByteBoardPos embedded at HARVEST_ACT_POS in an accepted harvest action
 * into the caller's out position. NOTE (same execution): byte-identical to func_0205a5e4
 * and func_0205a5f4 (main_0205971C.c), which copy the same +28 field. */
void harvest_cmd_copy_action_pos(M2C_UNK dstPos, s32 action) {
    M2C_UNK copy_byte_board_pos(M2C_UNK, s32);
    copy_byte_board_pos(dstPos, action + HARVEST_ACT_POS);
}

/* Alias pairs with identical execution used by this entity's twin (func_0206c288):
 * stack_pos_list_destructor / func_020ef3ec, get_selected_unit / func_0208727c,
 * get_unit_board_pos / func_0205be04, abs_i32 / func_0211acdc,
 * catalog_get_part_offset / func_02001170, get_pos_tile_type / func_0207d2bc,
 * vector2u8_init / func_020f2ba0, AddText / func_020099e4.
 * Observable execution and state transitions are identical to the target. */
void sim_harvest_engineer_entity_command_slot_00(void *arg0, s32 arg1, void *arg2) {
    u8 ctx[160];
    u8 obj10[12];
    u8 obj8[8];
    u8 ba0[8];
    s32 i;
    s32 d;
    s32 r;
    s32 w;
    s32 flag;
    s32 found;
    void *size;
    void *unitpos;

    switch (arg1) {
    case 10:
        if (((u8 *)arg2)[16] != 0 && ((u8 *)arg2)[16] != 1) {
            return;
        }
        r = (s32)func_0208727c((s32)((u8 *)arg0 + 57));
        if (r == 0) {
            return;
        }
        unitpos = (void *)func_0205be04((void *)r, 0);
        d = func_0211acdc(((u8 *)arg0)[28] - *(u8 *)(unitpos + 4));
        d += func_0211acdc(((u8 *)arg0)[29] - *(u8 *)(unitpos + 5));
        if (*(u8 *)(*(u32 *)(*(u32 *)(r + 352) + 8) + 113) < (u16)d) {
            return;
        }
        stack_pos_list_init((int *)ctx, 1);
        size = (void *)func_02001170(*(s32 *)(r + 224));
        unitpos = (void *)func_0205be04((void *)r, 0);
        collect_footprint_border_positions(ctx, size, unitpos);
        for (i = 0; i < board_pos_list_count(ctx); i++) {
            copy_byte_board_pos((int)obj8, (int)func_020ef4b4(ctx, i));
            make_global_pos_query((s32)obj10, (s32)obj8);
            found = get_pos_tile_type((s32)obj10) == 1;
            if (found != 0) {
                ((u8 *)arg0)[28] = *(u8 *)(obj8 + 4);
                ((u8 *)arg0)[29] = *(u8 *)(obj8 + 5);
                *(u8 *)((u8 *)arg2 + 17) = 1;
                ((u8 *)arg0)[59] = 1;
                break;
            }
        }
        stack_pos_list_destructor((int *)ctx);
        return;
    case 11:
        if (((u8 *)arg2)[16] == 0) {
            *(u32 *)((u8 *)arg0 + 52) = 1;
            switch (*(u32 *)((u8 *)arg2 + 44)) {
            case 2:
                *(u16 *)((u8 *)arg0 + 42) = 0;
                return;
            case 1:
                *(u16 *)((u8 *)arg0 + 42) += 1;
                return;
            case 3:
                if (((u8 *)arg0)[59] == 0) {
                    *(u32 *)((u8 *)arg0 + 52) = 12;
                    return;
                }
                ((u8 *)arg0)[59] = 0;
                *(u32 *)((u8 *)arg0 + 52) = 2;
                return;
            }
            return;
        } else if (((u8 *)arg2)[16] == 1) {
            switch (*(u32 *)((u8 *)arg2 + 44)) {
            case 2:
                *(u16 *)((u8 *)arg0 + 42) = 0;
                *(u32 *)((u8 *)arg0 + 52) = 3;
                return;
            case 1:
                *(u16 *)((u8 *)arg0 + 42) += 1;
                *(u32 *)((u8 *)arg0 + 52) = 1;
                return;
            case 3:
                if (((u8 *)arg0)[59] == 0) {
                    *(u32 *)((u8 *)arg0 + 52) = 12;
                    return;
                }
                ((u8 *)arg0)[59] = 0;
                *(u32 *)((u8 *)arg0 + 52) = 2;
                return;
            }
            return;
        } else if (((u8 *)arg2)[16] == 2) {
            *(u32 *)((u8 *)arg0 + 52) = 6;
            switch (*(u32 *)((u8 *)arg2 + 44)) {
            case 2:
                *(u16 *)((u8 *)arg0 + 42) = 0;
                return;
            case 1:
                *(u16 *)((u8 *)arg0 + 42) += 1;
                return;
            case 3:
                *(u32 *)((u8 *)arg0 + 52) = 12;
                break;
            }
            return;
        } else if (((u8 *)arg2)[16] == 3) {
            switch (*(u32 *)((u8 *)arg2 + 44)) {
            case 2:
                *(u16 *)((u8 *)arg0 + 42) = 0;
                *(u32 *)((u8 *)arg0 + 52) = 7;
                return;
            case 1:
                *(u16 *)((u8 *)arg0 + 42) += 1;
                *(u32 *)((u8 *)arg0 + 52) = 4;
                return;
            case 3:
                *(u32 *)((u8 *)arg0 + 52) = 12;
                break;
            }
            return;
        }
        return;
    case 8:
        switch (*(u32 *)((u8 *)arg2 + 20)) {
        case 1:
            func_020f2ba0((int *)ba0);
            if (((u8 *)arg2)[24] == 0) {
                flag = 1;
                *(u8 *)(ba0 + 4) = ((u8 *)arg2)[32];
                *(u8 *)(ba0 + 5) = ((u8 *)arg2)[33];
            } else {
                flag = 0;
            }
            if (flag == 0) {
                *(u32 *)((u8 *)arg0 + 52) = 1;
                return;
            }
            *(u32 *)((u8 *)arg0 + 52) = 4;
            w = (s32)func_0208330c();
            func_020099e4(w + 48, terrain_tile_sim_event_create(ba0));
            return;
        case 2:
            *(u32 *)((u8 *)arg0 + 52) = 1;
            return;
        case 3:
            *(u32 *)((u8 *)arg0 + 52) = 12;
            break;
        }
        return;
    case 9:
        r = classify_action_kind(arg2);
        switch (r) {
        case 0:
            *(u32 *)((u8 *)arg0 + 52) = 9;
            return;
        case 1:
            *(u32 *)((u8 *)arg0 + 52) = 11;
            break;
        }
        return;
    case 5:
        *(u32 *)((u8 *)arg0 + 52) = 10;
        return;
    case 13:
        r = classify_queued_action_kind(arg2);
        switch (r) {
        case 0:
            *(u32 *)((u8 *)arg0 + 52) = 0;
            return;
        case 1:
            *(u32 *)((u8 *)arg0 + 52) = 11;
            break;
        }
        return;
    }
}

s32 harvest_cmd_try_get_turn_pos(void *cmd, void *outPos) {
    /* Reports the tile a harvest command is turning toward: in HARVEST_ST_TURN with a
     * pending turn action it copies the command's tagged movePos x/y into +4/+5 of the
     * out position and returns 1.
     * NOTE (same execution): harvest_cmd_decrement_queued_action_ticks shares the turn-action lookup but only
     * tests the action's presence; no byte-identical whole-function twin exists. */
    s32 found;
    void *turnAction;

    found = 0;
    if (M2C_FIELD(cmd, s32 *, HARVEST_CMD_STATE_WORD) == HARVEST_ST_TURN) {
        turnAction = sim_command_find_action_by_id(cmd, HARVEST_TURN_ACTION_ID);
        if ((turnAction != NULL) && (M2C_FIELD(turnAction, u8 *, HARVEST_TURN_ACT_FLAG) == 0)) {
            found = 1;
            M2C_FIELD(outPos, u8 *, HARVEST_REPORT_POS_X) = (u8)M2C_FIELD(cmd, u8 *, HARVEST_CMD_MOVE_X);
            M2C_FIELD(outPos, u8 *, HARVEST_REPORT_POS_Y) = (u8)M2C_FIELD(cmd, u8 *, HARVEST_CMD_MOVE_Y);
        }
    }
    return found;
}

void harvest_cmd_decrement_queued_action_ticks(M2C_UNK cmd) {
    /* Ages a harvest-engineer command's queued turn action one tick: if the
     * command's action list holds an action with HARVEST_TURN_ACTION_ID, decrement
     * that action's SIM_HARVEST_TICKS_LEFT countdown (saturating at zero).
     * NOTE (same execution): harvest_cmd_try_get_turn_pos walks the same action list
     * for the same id; here the found action stays in r0 and is passed to
     * sim_harvest_action_decrement_ticks_left by the unprototyped call. */
    M2C_UNK sim_harvest_action_decrement_ticks_left();
    s32 sim_command_find_action_by_id(M2C_UNK, M2C_UNK);
    if (sim_command_find_action_by_id(cmd, HARVEST_TURN_ACTION_ID) == 0) {
        return;
    }
    sim_harvest_action_decrement_ticks_left();
}

void func_0206c288(void *arg0, s32 arg1, void *arg2) {
    u8 ctx[160];
    u8 obj10[12];
    u8 obj8[8];
    u8 ba0[8];
    s32 i;
    s32 d;
    s32 r;
    s32 w;
    s32 flag;
    s32 found;
    void *size;
    void *unitpos;

    switch (arg1) {
    case 10:
        if (((u8 *)arg2)[16] != 0 && ((u8 *)arg2)[16] != 1) {
            return;
        }
        r = (s32)get_selected_unit((s32)((u8 *)arg0 + 57));
        if (r == 0) {
            return;
        }
        unitpos = (void *)get_unit_board_pos((void *)r, 0);
        d = abs_i32(((u8 *)arg0)[28] - *(u8 *)(unitpos + 4));
        d += abs_i32(((u8 *)arg0)[29] - *(u8 *)(unitpos + 5));
        if (*(u8 *)(*(u32 *)(*(u32 *)(r + 352) + 8) + 113) < (u16)d) {
            return;
        }
        stack_pos_list_init((int *)ctx, 1);
        size = (void *)catalog_get_part_offset(*(s32 *)(r + 224));
        unitpos = (void *)get_unit_board_pos((void *)r, 0);
        collect_footprint_border_positions(ctx, size, unitpos);
        for (i = 0; i < board_pos_list_count(ctx); i++) {
            copy_byte_board_pos((int)obj8, (int)func_020ef4b4(ctx, i));
            make_global_pos_query((s32)obj10, (s32)obj8);
            found = get_pos_tile_type((s32)obj10) == 1;
            if (found != 0) {
                ((u8 *)arg0)[28] = *(u8 *)(obj8 + 4);
                ((u8 *)arg0)[29] = *(u8 *)(obj8 + 5);
                *(u8 *)((u8 *)arg2 + 17) = 1;
                ((u8 *)arg0)[59] = 1;
                break;
            }
        }
        func_020ef3ec((int *)ctx);
        return;
    case 11:
        if (((u8 *)arg2)[16] == 0) {
            *(u32 *)((u8 *)arg0 + 52) = 1;
            switch (*(u32 *)((u8 *)arg2 + 44)) {
            case 2:
                *(u16 *)((u8 *)arg0 + 42) = 0;
                return;
            case 1:
                *(u16 *)((u8 *)arg0 + 42) += 1;
                return;
            case 3:
                if (((u8 *)arg0)[59] == 0) {
                    *(u32 *)((u8 *)arg0 + 52) = 12;
                    return;
                }
                ((u8 *)arg0)[59] = 0;
                *(u32 *)((u8 *)arg0 + 52) = 2;
                return;
            }
            return;
        } else if (((u8 *)arg2)[16] == 1) {
            switch (*(u32 *)((u8 *)arg2 + 44)) {
            case 2:
                *(u16 *)((u8 *)arg0 + 42) = 0;
                *(u32 *)((u8 *)arg0 + 52) = 3;
                return;
            case 1:
                *(u16 *)((u8 *)arg0 + 42) += 1;
                *(u32 *)((u8 *)arg0 + 52) = 1;
                return;
            case 3:
                if (((u8 *)arg0)[59] == 0) {
                    *(u32 *)((u8 *)arg0 + 52) = 12;
                    return;
                }
                ((u8 *)arg0)[59] = 0;
                *(u32 *)((u8 *)arg0 + 52) = 2;
                return;
            }
            return;
        } else if (((u8 *)arg2)[16] == 2) {
            *(u32 *)((u8 *)arg0 + 52) = 6;
            switch (*(u32 *)((u8 *)arg2 + 44)) {
            case 2:
                *(u16 *)((u8 *)arg0 + 42) = 0;
                return;
            case 1:
                *(u16 *)((u8 *)arg0 + 42) += 1;
                return;
            case 3:
                *(u32 *)((u8 *)arg0 + 52) = 12;
                break;
            }
            return;
        } else if (((u8 *)arg2)[16] == 3) {
            switch (*(u32 *)((u8 *)arg2 + 44)) {
            case 2:
                *(u16 *)((u8 *)arg0 + 42) = 0;
                *(u32 *)((u8 *)arg0 + 52) = 7;
                return;
            case 1:
                *(u16 *)((u8 *)arg0 + 42) += 1;
                *(u32 *)((u8 *)arg0 + 52) = 4;
                return;
            case 3:
                *(u32 *)((u8 *)arg0 + 52) = 12;
                break;
            }
            return;
        }
        return;
    case 8:
        switch (*(u32 *)((u8 *)arg2 + 20)) {
        case 1:
            vector2u8_init((int *)ba0);
            if (((u8 *)arg2)[24] == 0) {
                flag = 1;
                *(u8 *)(ba0 + 4) = ((u8 *)arg2)[32];
                *(u8 *)(ba0 + 5) = ((u8 *)arg2)[33];
            } else {
                flag = 0;
            }
            if (flag == 0) {
                *(u32 *)((u8 *)arg0 + 52) = 1;
                return;
            }
            *(u32 *)((u8 *)arg0 + 52) = 4;
            w = (s32)rng_get_context();
            AddText(w + 48, terrain_tile_sim_event_create(ba0));
            return;
        case 2:
            *(u32 *)((u8 *)arg0 + 52) = 1;
            return;
        case 3:
            *(u32 *)((u8 *)arg0 + 52) = 12;
            break;
        }
        return;
    case 9:
        r = classify_action_kind(arg2);
        switch (r) {
        case 0:
            *(u32 *)((u8 *)arg0 + 52) = 9;
            return;
        case 1:
            *(u32 *)((u8 *)arg0 + 52) = 11;
            break;
        }
        return;
    case 5:
        *(u32 *)((u8 *)arg0 + 52) = 10;
        return;
    case 13:
        r = classify_queued_action_kind(arg2);
        switch (r) {
        case 0:
            *(u32 *)((u8 *)arg0 + 52) = 0;
            return;
        case 1:
            *(u32 *)((u8 *)arg0 + 52) = 11;
            break;
        }
        return;
    }
}
