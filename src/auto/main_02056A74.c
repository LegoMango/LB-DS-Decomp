/* 35 functions from 0x02056A74 to 0x02057A38 (main), found by ds-decomp. */
#include "common.h"
/* Readable aliases: rename_symbol is blocked here by a stale verification entry
 * for the old name of the plotter helper. Textual only, so codegen is unchanged. */
#define vec2_max_abs           vec2s16_max_abs
#define vec2_s16_init          make_board_pos
#define entity_position_ptr    get_unit_board_pos
#define occ_grid_find_location occ_grid_find_entity_location
#define g_occ_grid             g_field_manager
#include "sim_plotter.h"

/* Derive a target tile from an entity's tile position plus a 2D displacement,
 * then snap it to a walkable cell of the occupancy grid. The four magnitude
 * bands (>=64, >=32, >=16, >=8) run the SAME fixed-point scale-and-shift
 * execution; only the scale constant changes (323/650/1321/2731), so larger
 * offsets shrink more while small ones pass through unchanged. No other
 * function repeats this scale-and-shift routine. Callers:
 * sim_segmented_vector_plotter_slot_03, sim_wait_for_obstacle_plotter_slot_03
 * and sim_wait_for_obstacle_plotter_sidestep_step. */
s32 sim_segmented_vector_plotter_target_pos(M2C_UNK plotter, M2C_UNK entity, void *displacement, void *outTile) {
    s32 vec2_max_abs(void *);
    void vec2_s16_init(void *, s32, s32);
    void *entity_position_ptr(M2C_UNK, s32);
    void fx_mul12(s32 *, s32 *, s32 *);
    s32 occ_grid_find_location(void *, void *, void *, s32, s32, s32);
    extern s32 g_occ_grid;
    u8 scratch[104];
    s32 magnitude;
    u8 *entityPos;
    u32 snapRadius;
    magnitude = vec2_max_abs(displacement);
    if (magnitude == 0) {
        entityPos = (u8 *)entity_position_ptr(entity, 0);
        ((u8 *)outTile)[4] = entityPos[4];
        ((u8 *)outTile)[5] = entityPos[5];
        return 1;
    }
    vec2_s16_init(scratch + 96, 0, 0);
    if (magnitude >= 64) {
        *(s32 *)(scratch + 92) = (s32) * (s16 *)((u8 *)displacement + 4) << 12;
        *(s32 *)(scratch + 88) = 323;
        fx_mul12((s32 *)(scratch + 84), (s32 *)(scratch + 92), (s32 *)(scratch + 88));
        *(s16 *)(scratch + 100) = *(s32 *)(scratch + 84) >> 12;
        *(s32 *)(scratch + 80) = (s32) * (s16 *)((u8 *)displacement + 6) << 12;
        *(s32 *)(scratch + 76) = 323;
        fx_mul12((s32 *)(scratch + 72), (s32 *)(scratch + 80), (s32 *)(scratch + 76));
        *(s16 *)(scratch + 102) = *(s32 *)(scratch + 72) >> 12;
    } else if (magnitude >= 32) {
        *(s32 *)(scratch + 68) = (s32) * (s16 *)((u8 *)displacement + 4) << 12;
        *(s32 *)(scratch + 64) = 650;
        fx_mul12((s32 *)(scratch + 60), (s32 *)(scratch + 68), (s32 *)(scratch + 64));
        *(s16 *)(scratch + 100) = *(s32 *)(scratch + 60) >> 12;
        *(s32 *)(scratch + 56) = (s32) * (s16 *)((u8 *)displacement + 6) << 12;
        *(s32 *)(scratch + 52) = 650;
        fx_mul12((s32 *)(scratch + 48), (s32 *)(scratch + 56), (s32 *)(scratch + 52));
        *(s16 *)(scratch + 102) = *(s32 *)(scratch + 48) >> 12;
    } else if (magnitude >= 16) {
        *(s32 *)(scratch + 44) = (s32) * (s16 *)((u8 *)displacement + 4) << 12;
        *(s32 *)(scratch + 40) = 1321;
        fx_mul12((s32 *)(scratch + 36), (s32 *)(scratch + 44), (s32 *)(scratch + 40));
        *(s16 *)(scratch + 100) = *(s32 *)(scratch + 36) >> 12;
        *(s32 *)(scratch + 32) = (s32) * (s16 *)((u8 *)displacement + 6) << 12;
        *(s32 *)(scratch + 28) = 1321;
        fx_mul12((s32 *)(scratch + 24), (s32 *)(scratch + 32), (s32 *)(scratch + 28));
        *(s16 *)(scratch + 102) = *(s32 *)(scratch + 24) >> 12;
    } else if (magnitude >= 8) {
        *(s32 *)(scratch + 20) = (s32) * (s16 *)((u8 *)displacement + 4) << 12;
        *(s32 *)(scratch + 16) = 2731;
        fx_mul12((s32 *)(scratch + 12), (s32 *)(scratch + 20), (s32 *)(scratch + 16));
        *(s16 *)(scratch + 100) = *(s32 *)(scratch + 12) >> 12;
        *(s32 *)(scratch + 8) = (s32) * (s16 *)((u8 *)displacement + 6) << 12;
        *(s32 *)(scratch + 4) = 2731;
        fx_mul12((s32 *)scratch, (s32 *)(scratch + 8), (s32 *)(scratch + 4));
        *(s16 *)(scratch + 102) = *(s32 *)scratch >> 12;
    } else {
        *(s16 *)(scratch + 100) = *(s16 *)((u8 *)displacement + 4);
        *(s16 *)(scratch + 102) = *(s16 *)((u8 *)displacement + 6);
    }
    entityPos = (u8 *)entity_position_ptr(entity, 0);
    ((u8 *)outTile)[4] = entityPos[4] + *(s16 *)(scratch + 100);
    entityPos = (u8 *)entity_position_ptr(entity, 0);
    ((u8 *)outTile)[5] = entityPos[5] + *(s16 *)(scratch + 102);
    snapRadius = 5;
    if ((u8)magnitude < 5)
        snapRadius = (u8)magnitude;
    return occ_grid_find_location(*(void **)(&g_occ_grid), (void *)entity, outTile, snapRadius, 1, 0);
}

/* Virtual method (vtable slot 05) of the segmented-vector plotter: tail-call the
 * shared step-position saver so this plotter's current step tile is written into the
 * simulation bitstream. The virtual call's `this` arrives in r0 and is forwarded
 * untouched. NOTE (same execution): sim_segmented_vector_plotter_slot_06 is the
 * byte-identical read twin (sim_plotter_bitstream_read_step_pos in place of the saver),
 * and sim_endpoint_plotter_slot_05 is the same one-instruction tail-call thunk for the
 * endpoint plotter. */
void sim_segmented_vector_plotter_slot_05(void *plotter) {
    M2C_UNK sim_plotter_save_step_pos();
    sim_plotter_save_step_pos();
}

/* Vtable slot 06 (bitstream load) of the segmented-vector plotter: forward the
 * incoming `this` pointer straight to the shared step-position reader so this
 * plotter's saved step tile is restored from the simulation bitstream. `plotter`
 * is unused in C but stays in r0 for the tail call. SAME EXECUTION: byte-identical
 * to sim_endpoint_plotter_slot_06 (the same one-instruction tail-call thunk to
 * sim_plotter_bitstream_read_step_pos); sim_segmented_vector_plotter_slot_05 is
 * the save/ write mirror of this read. */
void sim_segmented_vector_plotter_slot_06(void *plotter) {
    M2C_UNK sim_plotter_bitstream_read_step_pos();
    sim_plotter_bitstream_read_step_pos();
}

/* Vtable slot 01 (deleting destructor) of the segmented-vector plotter: run the
 * shared plotter-base release hook, free the effect handle passed in, and return
 * that handle. SAME EXECUTION: byte-for-byte identical to
 * sim_sidestep_avoidance_plotter_slot_01; the free-then-return shape also matches
 * sim_continent_slot_01 and unit_container_effect_delete. */
s32 sim_segmented_vector_plotter_slot_01(s32 effect) {
    void sim_plotter_base_release_noop(void);
    M2C_UNK effect_free(s32);
    sim_plotter_base_release_noop();
    effect_free(effect);
    return effect;
}

/* Vtable slot 00 (release) of the segmented-vector plotter: run the shared
 * plotter-base release hook and hand back the effect handle unchanged, without
 * freeing it. SAME EXECUTION: byte-identical to
 * sim_sidestep_avoidance_plotter_slot_00 and sim_wait_for_obstacle_plotter_slot_00;
 * the slot_01 siblings add the effect_free call before returning. */
s32 sim_segmented_vector_plotter_slot_00(s32 effect) {
    void sim_plotter_base_release_noop(void);
    sim_plotter_base_release_noop();
    return effect;
}

/* Construct a sidestep-avoidance plotter in place: run the shared
 * wait-for-obstacle base initializer, overlay the sidestep-avoidance vtable,
 * reset the sidestep phase and zero the saved board-position pair. Also reused
 * as the base by sim_astar_plotter_init, which overrides the vtable and adds
 * its own fields. SAME EXECUTION: no byte-for-byte twin; the base-init /
 * install-vtable / reset-fields shape is shared with sim_direct_vector_seeker_base_init,
 * area_of_influence_manager_init and spell_source_tracker_init. */
void *sim_sidestep_avoidance_plotter_init(void *plotter) {
    void *sim_wait_for_obstacle_plotter_init(void *);
    M2C_UNK init_byte_board_pos(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_sidestep_avoidance_plotter_vtable;
    sim_wait_for_obstacle_plotter_init(plotter);
    M2C_FIELD(plotter, M2C_UNK **, 0) = &g_sidestep_avoidance_plotter_vtable;
    M2C_FIELD(plotter, s32 *, SIM_SIDESTEP_PLOTTER_STATE) = 0;
    init_byte_board_pos(plotter + SIM_SIDESTEP_PLOTTER_SAVED_POS, 0, 0);
    return plotter;
}

void sim_sidestep_avoidance_plotter_set_state(void *plotter, s32 state) {
    /* Records the new sidestep phase and raises the step flag for phases 1..4 so the
     * caller refreshes the step tile. NOTE (same execution): no byte-identical twin;
     * sim_wait_for_obstacle_plotter_set_state shares the store-then-branch-on-state
     * skeleton but seeds a retry count instead of the step flag. */
    M2C_FIELD(plotter, s32 *, SIM_SIDESTEP_PLOTTER_STATE) = state;
    switch (state) {
    case SIM_SIDESTEP_STATE_STEP:
    case 2:
    case 3:
    case SIM_SIDESTEP_STATE_DONE:
        M2C_FIELD(plotter, u8 *, SIM_SIDESTEP_PLOTTER_STEP_FLAG) = 1;
        break;
    }
}

void sim_sidestep_avoidance_plotter_reset_state(void *plotter) {
    void sim_sidestep_avoidance_plotter_set_state(void *, s32);

    /* Reset the sidestep-avoidance plotter to the idle phase (0), which also
     * clears the step flag. NOTE (same execution):
     * sim_wait_for_obstacle_plotter_reset is the identical set_state(..., 0)
     * wrapper for the wait-for-obstacle plotter. */
    sim_sidestep_avoidance_plotter_set_state(plotter, SIM_SIDESTEP_STATE_IDLE);
}

s32 sim_sidestep_avoidance_plotter_slot_02(void *plotter, M2C_UNK unit, void *targetTile) {
    s32 sim_wait_for_obstacle_plotter_slot_02(void *, M2C_UNK, void *);
    void sim_wait_for_obstacle_plotter_reset(void *);
    void *get_unit_board_pos(M2C_UNK, s32);
    void sim_sidestep_avoidance_plotter_set_state(void *, s32);
    void sim_sidestep_avoidance_plotter_step_state(void *, M2C_UNK);
    u8 *unitPos;

    /* Run one step of the sidestep-avoidance plotter. From idle, seed it by
     * waiting for the obstacle plotter, resetting that waiter, remembering the
     * unit's board tile and entering the stepping state; otherwise advance the
     * state machine. Return 0 once the plotter reaches the done state, else 1.
     * SAME EXECUTION: no byte-for-byte twin; the seed phase is
     * sim_wait_for_obstacle_plotter_slot_02 and the advance phase is
     * sim_sidestep_avoidance_plotter_step_state, both driven from here. */
    if (M2C_FIELD(plotter, s32 *, SIM_SIDESTEP_PLOTTER_STATE) == SIM_SIDESTEP_STATE_IDLE) {
        if (sim_wait_for_obstacle_plotter_slot_02(plotter, unit, targetTile) != 0) {
            return 1;
        }
        sim_wait_for_obstacle_plotter_reset(plotter);
        unitPos = get_unit_board_pos(unit, 0);
        M2C_FIELD(plotter, u8 *, SIM_SIDESTEP_PLOTTER_TILE_X) = unitPos[BOARD_POS_TILE_X];
        M2C_FIELD(plotter, u8 *, SIM_SIDESTEP_PLOTTER_TILE_Y) = unitPos[BOARD_POS_TILE_Y];
        sim_sidestep_avoidance_plotter_set_state(plotter, SIM_SIDESTEP_STATE_STEP);
    } else {
        sim_sidestep_avoidance_plotter_step_state(plotter, unit);
    }
    if (M2C_FIELD(plotter, s32 *, SIM_SIDESTEP_PLOTTER_STATE) == SIM_SIDESTEP_STATE_DONE) {
        return 0;
    }
    return 1;
}

/* Advance the sidestep-avoidance plotter: while the unit is still on the tile the
 * plotter last handled, bump its state (stopping at the done state); once the
 * unit moves to a different tile, re-seed that tile and reset the state to 1.
 * NOTE (same execution): no byte-for-byte twin; the seed/advance skeleton is
 * shared with sim_sidestep_avoidance_plotter_slot_02. */
void sim_sidestep_avoidance_plotter_step_state(void *plotter, M2C_UNK unit) {
    void *entity_position_ptr(M2C_UNK, M2C_UNK);
    s32 plotterState;
    void *unitPos;
    void *unitPos2;

    unitPos = entity_position_ptr(unit, 0);
    if ((M2C_FIELD(plotter, u8 *, SIM_SIDESTEP_PLOTTER_TILE_X) == M2C_FIELD(unitPos, u8 *, BOARD_POS_TILE_X)) && (M2C_FIELD(plotter, u8 *, SIM_SIDESTEP_PLOTTER_TILE_Y) == M2C_FIELD(unitPos, u8 *, BOARD_POS_TILE_Y))) {
        plotterState = M2C_FIELD(plotter, s32 *, SIM_SIDESTEP_PLOTTER_STATE);
        if (plotterState == SIM_SIDESTEP_STATE_DONE) {
            return;
        }
        sim_sidestep_avoidance_plotter_set_state(plotter, plotterState + 1);
        return;
    }
    unitPos2 = entity_position_ptr(unit, 0);
    M2C_FIELD(plotter, u8 *, SIM_SIDESTEP_PLOTTER_TILE_X) = (u8)M2C_FIELD(unitPos2, u8 *, BOARD_POS_TILE_X);
    M2C_FIELD(plotter, u8 *, SIM_SIDESTEP_PLOTTER_TILE_Y) = (u8)M2C_FIELD(unitPos2, u8 *, BOARD_POS_TILE_Y);
    sim_sidestep_avoidance_plotter_set_state(plotter, 1);
}

/* Tests whether the unit's board tile is one step (Chebyshev distance 1) from the
 * target tile: form the target-minus-unit displacement and check that its largest
 * s16 component is exactly one.
 * NOTE (same execution): no byte-for-byte twin. sim_segmented_vector_plotter_target_pos
 * takes vec2_max_abs of a displacement too, but scales it into a snapped tile
 * instead of testing adjacency. */
s32 sim_sidestep_unit_adjacent_to_target(void *plotter, void *unit, void *targetTile) {
    u8 delta[8];
    void *unitPos = get_unit_board_pos(unit, 0);
    board_pos_delta(delta, targetTile, unitPos);
    return vec2_max_abs(delta) == 1;
}

s32 sim_sidestep_avoidance_plotter_slot_03(void *plotter, void *unit, void *targetTile) {
    /* Runs one slot-03 step of the sidestep-avoidance plotter: refreshes the step
     * tile when flagged, and while the unit is one tile from the target re-seeds
     * or advances the step. It then dispatches to the obstacle waiter (state 0)
     * or the direction-table step-tile finder (states 1-3), returning 0/1/2 while
     * in progress and 3 when finished. lhsTile/rhsTile are scratch pointers
     * reused for the step tile, the unit tile and the (255,255) sentinel tile.
     * No other function repeats this state machine. */
    s32 sim_plotter_has_step_pos(void *);
    void sim_plotter_set_step_pos(void *, void *);
    void sim_wait_for_obstacle_plotter_reset(void *);
    void sim_sidestep_avoidance_plotter_set_state(void *, s32);
    s32 sim_wait_for_obstacle_plotter_slot_03();
    s32 sim_sidestep_avoidance_plotter_find_step_tile(void *, M2C_UNK);
    u8 *lhsTile;
    u8 *rhsTile;
    s32 plotterState;
    sim_plotter_has_step_pos(plotter);
    if (M2C_FIELD(plotter, u8 *, SIM_SIDESTEP_PLOTTER_STEP_FLAG)) {
        sim_plotter_set_step_pos(plotter, (void *)get_no_board_pos());
        M2C_FIELD(plotter, u8 *, SIM_SIDESTEP_PLOTTER_STEP_FLAG) = 0;
    }
    plotterState = M2C_FIELD(plotter, s32 *, SIM_SIDESTEP_PLOTTER_STATE);
    switch (plotterState) {
    case 1:
    case 2:
    case 3:
        if (sim_sidestep_unit_adjacent_to_target(plotter, unit, targetTile))
            return 3;
        if (sim_plotter_has_step_pos(plotter)) {
            lhsTile = (u8 *)sim_plotter_step_pos(plotter);
            rhsTile = (u8 *)get_unit_board_pos(unit, 0);
            if (rhsTile[BOARD_POS_TILE_X] == lhsTile[BOARD_POS_TILE_X] && rhsTile[BOARD_POS_TILE_Y] == lhsTile[BOARD_POS_TILE_Y]) {
                if (M2C_FIELD(plotter, s32 *, SIM_SIDESTEP_PLOTTER_STATE) == SIM_SIDESTEP_STATE_STEP) {
                    sim_plotter_set_step_pos(plotter, (void *)get_no_board_pos());
                    sim_sidestep_avoidance_plotter_set_state(plotter, SIM_SIDESTEP_STATE_IDLE);
                } else
                    sim_sidestep_avoidance_plotter_set_state(plotter, SIM_SIDESTEP_STATE_STEP);
            }
        }
    }
    lhsTile = (u8 *)get_no_board_pos();
    rhsTile = (u8 *)sim_plotter_step_pos(plotter);
    if (rhsTile[BOARD_POS_TILE_X] != lhsTile[BOARD_POS_TILE_X] || rhsTile[BOARD_POS_TILE_Y] != lhsTile[BOARD_POS_TILE_Y]) {
        if (M2C_FIELD(plotter, s32 *, SIM_SIDESTEP_PLOTTER_STATE) != SIM_SIDESTEP_STATE_IDLE)
            goto compare;
    }
    plotterState = M2C_FIELD(plotter, volatile s32 *, SIM_SIDESTEP_PLOTTER_STATE);
    switch (plotterState) {
    case SIM_SIDESTEP_STATE_IDLE:
        switch (sim_wait_for_obstacle_plotter_slot_03(plotter, unit, targetTile)) {
        case 0:
            return 0;
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            sim_wait_for_obstacle_plotter_reset(plotter);
            rhsTile = (u8 *)get_unit_board_pos(unit, 0);
            M2C_FIELD(plotter, u8 *, SIM_SIDESTEP_PLOTTER_TILE_X) = rhsTile[BOARD_POS_TILE_X];
            M2C_FIELD(plotter, u8 *, SIM_SIDESTEP_PLOTTER_TILE_Y) = rhsTile[BOARD_POS_TILE_Y];
            sim_sidestep_avoidance_plotter_set_state(plotter, SIM_SIDESTEP_STATE_STEP);
            return sim_plotter_slot_03_call(plotter, unit, targetTile);
        }
        goto compare;
    case 1:
    case 2:
    case 3:
        return ((s32 (*)(void *, void *, void *))sim_sidestep_avoidance_plotter_find_step_tile)(plotter, unit, targetTile);
    case SIM_SIDESTEP_STATE_DONE:
        return 3;
    default:
        return 3;
    }
compare:
    lhsTile = (u8 *)sim_plotter_step_pos(plotter);
    if (lhsTile[BOARD_POS_TILE_X] == ((u8 *)targetTile)[BOARD_POS_TILE_X] && lhsTile[BOARD_POS_TILE_Y] == ((u8 *)targetTile)[BOARD_POS_TILE_Y])
        return 2;
    return 1;
}

/* Try one sidestep for the unit: gate on the obstacle plotter, turn the
 * target-to-unit delta into one of eight direction tables, pick that table's
 * offset for the current plotter state, and accept the resulting tile only if
 * the unit fits there and the field allows it. A rejected tile advances the
 * sidestep state and retries another direction until the plotter finishes.
 * No other function repeats this direction-table step search. */
s32 sim_sidestep_avoidance_plotter_find_step_tile(void *plotter, M2C_UNK unit) {
    u8 delta[8];
    u8 stepPos[8];
    struct {
        M2C_UNK *callbacks;
        u8 kind;
        u8 _pad[3];
    } placeDesc;
    M2C_UNK *offsetTable;
    s32 retry;
    void *unitPos;
    void *offset;
    s32 result, stateIndex, gate, plotterState, fieldManager, tileOk;
    extern M2C_UNK g_default_pos_vtable, g_sidestep_offsets_xzero_ypos, g_sidestep_offsets_xneg_ypos, g_sidestep_offsets_xneg_yneg, g_sidestep_offsets_xpos_yneg, g_sidestep_offsets_xneg_yzero, g_sidestep_offsets_xpos_yzero, g_sidestep_offsets_xpos_ypos,
        g_sidestep_offsets_xzero_yneg, g_default_pos_pair;
    extern s32 g_field_manager;
    gate = sim_wait_for_obstacle_plotter_slot_03();
    switch (gate) {
    case 0:
        return 0;
    case 3:
        return 3;
    case 1:
    case 2:
        do {
            retry = 0;
            unitPos = get_unit_board_pos(unit, 0);
            board_pos_delta(delta, sim_plotter_step_pos(plotter), unitPos);
            offsetTable = 0;
            if (*(s16 *)(delta + FIELD_VIEW_POINT_Y) == 0) {
                if (*(s16 *)(delta + FIELD_VIEW_POINT_X) < 0)
                    offsetTable = &g_sidestep_offsets_xneg_yzero;
                else if (*(s16 *)(delta + FIELD_VIEW_POINT_X) > 0)
                    offsetTable = &g_sidestep_offsets_xpos_yzero;
            } else if (*(s16 *)(delta + FIELD_VIEW_POINT_X) == 0) {
                if (*(s16 *)(delta + FIELD_VIEW_POINT_Y) < 0)
                    offsetTable = &g_sidestep_offsets_xzero_yneg;
                else if (*(s16 *)(delta + FIELD_VIEW_POINT_Y) > 0)
                    offsetTable = &g_sidestep_offsets_xzero_ypos;
            } else if (*(s16 *)(delta + FIELD_VIEW_POINT_Y) < 0) {
                if (*(s16 *)(delta + FIELD_VIEW_POINT_X) < 0)
                    offsetTable = &g_sidestep_offsets_xneg_yneg;
                else if (*(s16 *)(delta + FIELD_VIEW_POINT_X) > 0)
                    offsetTable = &g_sidestep_offsets_xpos_yneg;
            } else if (*(s16 *)(delta + FIELD_VIEW_POINT_Y) > 0) {
                if (*(s16 *)(delta + FIELD_VIEW_POINT_X) < 0)
                    offsetTable = &g_sidestep_offsets_xneg_ypos;
                else if (*(s16 *)(delta + FIELD_VIEW_POINT_X) > 0)
                    offsetTable = &g_sidestep_offsets_xpos_ypos;
            }
            plotterState = M2C_FIELD(plotter, s32 *, SIM_SIDESTEP_PLOTTER_STATE);
            stateIndex = 1;
            switch (plotterState) {
            case 1:
                break;
            case 2:
                stateIndex = 0;
                break;
            case 3:
                stateIndex = 2;
                break;
            }
            offset = (u8 *)offsetTable + stateIndex * 8;
            init_byte_board_pos(stepPos, (u8)(*((u8 *)unitPos + BOARD_POS_TILE_X) + ((SidestepOffset *)offset)->dx),
                          (u8)(*((u8 *)unitPos + BOARD_POS_TILE_Y) + ((SidestepOffset *)offset)->dy));
            placeDesc.callbacks = &g_default_pos_vtable;
            fieldManager = g_field_manager;
            placeDesc.kind = ((u8 *)&g_default_pos_pair)[POS_SIGNATURE_BYTE];
            if (Entity_CheckPlacement(unit, stepPos, 0, 0, &placeDesc.callbacks, 0) != 0 && placement_is_blocked(fieldManager, unit, stepPos) == 0)
                tileOk = 1;
            else
                tileOk = 0;
            if (tileOk) {
                sim_plotter_set_step_pos(plotter, stepPos);
                sim_plotter_step_pos(plotter);
                result = 1;
            } else {
                sim_sidestep_avoidance_plotter_step_state(plotter, unit);
                if (M2C_FIELD(plotter, s32 *, SIM_SIDESTEP_PLOTTER_STATE) == SIM_SIDESTEP_STATE_DONE)
                    result = 3;
                else {
                    result = 0;
                    retry = 1;
                }
            }
        } while (retry);
        return result;
    default:
        return 3;
    }
}

void sim_sidestep_avoidance_plotter_slot_05(void *plotter) {
    s32 bitstream_write_u8(s8 *);
    s32 bitstream_write_u8_alt(void *);
    s32 bitstream_write_two_u8(void *);
    void sim_wait_for_obstacle_plotter_slot_05(void *);
    s8 stateByte;

    /* Save the sidestep-avoidance plotter (phase, byte pair, redo flag) into the
     * bitstream in fail-fast order, then hand the same object to the wait-for-
     * obstacle plotter's saver. SAME EXECUTION: slot_06 is the read mirror of
     * this exact field order, and the wait-for-obstacle / A* plotter slot_05
     * writers repeat this write chain with their own smaller record layouts. */
    stateByte = (s8)M2C_FIELD(plotter, s32 *, SIM_SIDESTEP_PLOTTER_STATE);
    if (bitstream_write_u8(&stateByte) != 0) {
        return;
    }
    if (bitstream_write_two_u8(plotter + SIM_SIDESTEP_PLOTTER_SAVED_POS) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(plotter + SIM_SIDESTEP_PLOTTER_STEP_FLAG) != 0) {
        return;
    }
    sim_wait_for_obstacle_plotter_slot_05(plotter);
}

void sim_sidestep_avoidance_plotter_slot_06(void *plotter) {
    s32 bitstream_read_u8(u8 *);
    s32 bitstream_read_u8_alt(void *);
    s32 bitstream_read_two_u8(s32);
    void sim_wait_for_obstacle_plotter_slot_06(void *);
    u8 state;

    /* Read the sidestep-avoidance plotter's saved record from the shared
     * bitstream in fail-fast order (state, board-position byte pair, redo flag),
     * then load the nested wait-for-obstacle plotter. SAME EXECUTION:
     * sim_sidestep_avoidance_plotter_slot_05 writes these exact fields with the
     * bitstream_write_* family, and sim_wait_for_obstacle_plotter_slot_06 reads
     * an analogous smaller record with the same read idiom. */
    if (bitstream_read_u8(&state) != 0) {
        return;
    }
    M2C_FIELD(plotter, s32 *, SIM_SIDESTEP_PLOTTER_STATE) = (s32)state;
    if (bitstream_read_two_u8(plotter + SIM_SIDESTEP_PLOTTER_SAVED_POS) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(plotter + SIM_SIDESTEP_PLOTTER_STEP_FLAG) != 0) {
        return;
    }
    sim_wait_for_obstacle_plotter_slot_06(plotter);
}

/* Vtable slot 1 (deleting destructor) of the sim-continent object: free the
 * effect handle passed in and return that handle. SAME EXECUTION: byte-for-byte
 * identical to unit_container_effect_delete; the same free-then-return shape is
 * shared with sim_segmented_vector_plotter_slot_01 and
 * sim_sidestep_avoidance_plotter_slot_01, while sim_continent_dtor_noop is the
 * non-deleting no-op twin. The old-style effect_free() declaration keeps the
 * incoming handle in r0 across the call, which is what the original does. */
s32 sim_continent_slot_01(s32 effect) {
    M2C_UNK effect_free();
    effect_free();
    return effect;
}

s32 sim_sidestep_avoidance_plotter_slot_01(s32 effect) {
    void sim_plotter_base_release_noop(void);
    M2C_UNK effect_free(s32);

    /* Deleting destructor (vtable slot 1) for a sidestep-avoidance plotter effect:
     * run the no-op base plotter release, free the effect itself, then return the
     * original pointer. SAME EXECUTION: byte-identical to
     * sim_segmented_vector_plotter_slot_01; sim_sidestep_avoidance_plotter_slot_00
     * is the same teardown without the trailing effect_free. */
    sim_plotter_base_release_noop();
    effect_free(effect);
    return effect;
}

/* Complete-object destructor (vtable slot 0) of the sidestep-avoidance plotter:
 * run the shared plotter-base release hook and hand the effect handle back
 * unchanged; the deleting destructor in slot_01 additionally frees it.
 * SAME EXECUTION: byte-identical to sim_segmented_vector_plotter_slot_00,
 * sim_wait_for_obstacle_plotter_slot_00 and sim_endpoint_plotter_slot_00, all of
 * which call the same no-op hook and return the handle. */
s32 sim_sidestep_avoidance_plotter_slot_00(s32 effect) {
    void sim_plotter_base_release_noop(void);
    sim_plotter_base_release_noop();
    return effect;
}

/* Construct a wait-for-obstacle plotter in place: run the shared segmented-vector
 * base initializer, overlay the wait-for-obstacle vtable, clear the search state,
 * zero the saved u8 position pair and reset the sidestep retry byte. NOTE (same
 * execution): sim_sidestep_avoidance_plotter_init (sidestep-avoidance plotter init) calls this base
 * initializer before replacing the vtable and state with its own; sim_direct_vector_seeker_base_init,
 * area_of_influence_manager_init and spell_source_tracker_init build a subclass with the same
 * base-init / install-vtable / reset-fields shape. */
void *sim_wait_for_obstacle_plotter_init(void *plotter) {
    extern M2C_UNK g_sim_wait_for_obstacle_plotter_vtable;

    sim_segmented_vector_plotter_init();
    M2C_FIELD(plotter, M2C_UNK **, 0) = &g_sim_wait_for_obstacle_plotter_vtable;
    M2C_FIELD(plotter, s32 *, SIM_WAIT_OBSTACLE_PLOTTER_STATE) = 0;
    vector2u8_init(plotter + SIM_WAIT_OBSTACLE_SAVE_PAIR16);
    M2C_FIELD(plotter, s8 *, SIM_WAIT_OBSTACLE_PLOTTER_RETRIES) = 0;
    return plotter;
}

/* Record a new wait-for-obstacle plotter state; entering the FOUND state seeds
 * its sidestep retry byte with a 2-second (60-frame) budget.
 * NOTE (same execution): sim_sidestep_avoidance_plotter_set_state uses the same
 * store-then-branch-on-state skeleton but raises its step flag instead. */
void sim_wait_for_obstacle_plotter_set_state(void *plotter, s32 state) {
    M2C_FIELD(plotter, s32 *, SIM_WAIT_OBSTACLE_PLOTTER_STATE) = state;
    if (state != SIM_WAIT_OBSTACLE_STATE_FOUND) {
        return;
    }
    M2C_FIELD(plotter, s8 *, SIM_WAIT_OBSTACLE_PLOTTER_RETRIES) = seconds_to_frames(2);
}

/* Reset the wait-for-obstacle plotter to its idle/seed state, which also clears the
 * sidestep retry budget. NOTE (same execution): sim_sidestep_avoidance_plotter_reset_state
 * is the identical set_state(..., 0) wrapper for the sidestep-avoidance plotter. */
void sim_wait_for_obstacle_plotter_reset(void *plotter) {
    void sim_wait_for_obstacle_plotter_set_state(void *, s32);
    sim_wait_for_obstacle_plotter_set_state(plotter, SIM_WAIT_OBSTACLE_STATE_SEED);
}

/* One step of the wait-for-obstacle plotter: in the seed state it copies the
 * target tile into the plotter and asks sim_plotter_sidestep_search to find an obstacle unit
 * there, advancing to state 1 when one is found and to state 2 otherwise. It
 * returns 0 only once the plotter reaches the done state (2).
 * NOTE (same execution): no byte-for-byte twin. The seed/advance skeleton is
 * shared with sim_astar_plotter_slot_02 and
 * sim_sidestep_avoidance_plotter_slot_02 (which use their own state values and
 * setters); sim_wait_for_obstacle_plotter_sidestep_step drives the same obstacle search with a different
 * completion rule. */
s32 sim_wait_for_obstacle_plotter_slot_02(void *plotter, s32 unit, void *targetTile) {
    M2C_UNK sim_plotter_base_step_noop(void *);
    s32 sim_endpoint_plotter_slot_02(void);
    s32 sim_plotter_sidestep_search(void *, s32, s32 *, s32);
    void sim_wait_for_obstacle_plotter_set_state(void *, s32);
    s32 obstacleRef;

    if (*(s32 *)((u8 *)plotter + SIM_WAIT_OBSTACLE_PLOTTER_STATE) == SIM_WAIT_OBSTACLE_STATE_SEED) {
        if (sim_endpoint_plotter_slot_02() != 0) {
            return 1;
        }
        sim_plotter_base_step_noop(plotter);
        *(u8 *)((u8 *)plotter + SIM_WAIT_OBSTACLE_PLOTTER_TILE_X) = *(u8 *)((u8 *)targetTile + BOARD_POS_TILE_X);
        *(u8 *)((u8 *)plotter + SIM_WAIT_OBSTACLE_PLOTTER_TILE_Y) = *(u8 *)((u8 *)targetTile + BOARD_POS_TILE_Y);
        obstacleRef = 0;
        if (sim_plotter_sidestep_search(plotter, unit, &obstacleRef, 0) != 0) {
            if (obstacleRef != 0) {
                sim_wait_for_obstacle_plotter_set_state(plotter, SIM_WAIT_OBSTACLE_STATE_FOUND);
            } else {
                sim_wait_for_obstacle_plotter_set_state(plotter, SIM_WAIT_OBSTACLE_STATE_DONE);
            }
        } else {
            sim_wait_for_obstacle_plotter_set_state(plotter, SIM_WAIT_OBSTACLE_STATE_DONE);
        }
    } else {
        sim_wait_for_obstacle_plotter_set_state(plotter, SIM_WAIT_OBSTACLE_STATE_DONE);
    }
    if (*(s32 *)((u8 *)plotter + SIM_WAIT_OBSTACLE_PLOTTER_STATE) != SIM_WAIT_OBSTACLE_STATE_DONE) {
        return 1;
    }
    return 0;
}
