/* 32 functions from 0x02055B34 to 0x02056A74 (main), found by ds-decomp. */
#include "common.h"
/* Textual alias: rename_symbol is blocked by a stale verification entry, so the
 * intended name of the shared plotter-base initializer is a macro. */
#define sim_plotter_base_init func_020579f0

/* Readable aliases (rename_symbol is blocked by a stale verification entry):
 * the shared plotter-base initializer and the endpoint plotter's vtable. */
#define sim_plotter_base_init       func_020579f0
#define sim_endpoint_plotter_vtable data_02149160

typedef struct {
    u8 x, y;
} Func02055cdcPair;
#pragma cplusplus on
struct Func02056094Object {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual u32 method(s32, void *);
};
#pragma cplusplus off
#pragma cplusplus on
struct Func02055cdcObject {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual s32 check();
};
 struct SimSeeker {
     virtual void f0();
     virtual void f1();
     virtual void f2();
     virtual void rearm();
 };
#pragma cplusplus off

#pragma cplusplus on
struct Func02055b34Object {
    virtual void f0();
    virtual void f1();
    virtual s32 *method();
};
#pragma cplusplus off

#pragma cplusplus on

#pragma cplusplus off

#pragma cplusplus on

#pragma cplusplus off

s32 get_current_ref(void);
s32 same_unit_ref(void *, s32);
s32 get_selected_unit(void *);
s32 Entity_AttackAndRemove(s32, Func02055cdcPair);
void sim_action_advance(void *, s32);
#pragma cplusplus on

#pragma cplusplus off

#pragma optimization_level 4

extern s32 g_pathfind_context;
void pathfind_request_remove_by_id(void);

/* Cancels an A* plotter's queued pathfinding request: when SIM_ASTAR_PLOTTER_PATH_REQ
 * still holds a live id, ask the global pathfinding context to remove that request,
 * then reset the slot to -1. The id (r1) and context (r0) stay live across the
 * no-argument helper call, exactly as in the original.
 * NOTE (same execution): no byte-identical twin; the sentinel-guard / release / clear
 * skeleton is shared with bit_array2_d_clear and the other plotter release helpers,
 * while pathfind_request_remove_by_id does the id lookup and unlink. */
void sim_astar_plotter_cancel_path_request(void *plotter) {
    if (M2C_FIELD(plotter, s32 *, SIM_ASTAR_PLOTTER_PATH_REQ) == -1) {
        return;
    }
    if (g_pathfind_context != 0) {
        pathfind_request_remove_by_id();
    }
    M2C_FIELD(plotter, s32 *, SIM_ASTAR_PLOTTER_PATH_REQ) = -1;
}

void sim_astar_plotter_set_state(void *plotter, s32 state) {
    void sim_astar_plotter_cancel_path_request(void *);

    /* Store the A* plotter's new state and, when it moves to a collected-path or
     * finished state, drop any now-stale pathfind request.
     * NOTE (same execution): shop_set_mode runs the same store-state / guard /
     * cancel-call skeleton for its modes 2/3/4 with clear_unit_placement_if_placed,
     * and the sidestep plotter's setter uses the same state-plus-cancel shape. */
    M2C_FIELD(plotter, s32 *, SIM_ASTAR_PLOTTER_STATE) = state;
    if ((state != SIM_ASTAR_STATE_PATH) && (state != SIM_ASTAR_STATE_DONE)) {
        return;
    }
    sim_astar_plotter_cancel_path_request(plotter);
}

/* Virtual step-plot method (vtable slot 03) of the A* plotter: accept a target the
 * unit already occupies, otherwise dispatch on the plotter's current state to
 * sidestep avoidance, segmented-vector stepping, an async pathfind request or the
 * collected path tiles, returning 0/1/2/3 for refusal, step, arrival or blocked.
 * NOTE (same execution): sim_endpoint_plotter_slot_03 and
 * sim_segmented_vector_plotter_slot_03 share the step-pos-vs-target comparison
 * tail, and sim_sidestep_avoidance_plotter_slot_03 runs the same state-dispatch
 * skeleton with its own state layout. */
u32 sim_astar_plotter_slot_03(void *plotter, s32 unit, void *targetPos) {
    M2C_UNK sim_sidestep_avoidance_plotter_reset_state(void *);
    s32 sim_sidestep_avoidance_plotter_slot_03(void *, s32, void *);
    M2C_UNK sim_plotter_has_step_pos();
    void *sim_plotter_step_pos(M2C_UNK);
    M2C_UNK sim_plotter_set_step_pos(M2C_UNK, M2C_UNK *);
    s32 get_unit_board_pos(M2C_UNK, M2C_UNK);
    s32 is_step_in_field_cursor_bounds();
    s32 pathfind_request_enqueue(s32, s32, void *);
    u32 sim_astar_search_step(s32, s32, s32);
    M2C_UNK query_collect_positions(s32, void *);
    M2C_UNK array_vector2u8_clear(void *);
    extern s32 g_pathfind_context;
    u8 segScratch[8];
    u8 candidateStep[8];
    u8 advanceStep[8];
    u8 retryStep[8];
    s32 ctx;
    s32 outOfBounds;
    s32 outOfBounds2;
    s32 outOfBounds3;
    u16 pathIndex;
    u32 sidestepRes2;
    u32 plotterState;
    u32 sidestepRes;
    u32 segmentRes;
    u32 searchRes;
    u32 stepRes;
    u32 stepRes2;
    u32 stepRes3;
    void *unitPos;
    void *unitPos4;
    void *unitPos5;
    void *curStepPos3;
    void *unitPos6;
    void *unitPos1;
    void *curStepPos;
    void *unitPos2;
    void *curStepPos2;
    void *curStepPos4;
    void *pathTile;
    void *curStepPos5;

    sim_plotter_has_step_pos();
    unitPos = (void *)get_unit_board_pos(unit, 0);
    if ((M2C_FIELD(targetPos, u8 *, 4) == M2C_FIELD(unitPos, u8 *, 4)) && (M2C_FIELD(targetPos, u8 *, 5) == M2C_FIELD(unitPos, u8 *, 5))) {
        sim_plotter_set_step_pos(plotter, targetPos);
        return 2U;
    }
    plotterState = M2C_FIELD(plotter, u32 *, SIM_ASTAR_PLOTTER_STATE);
    switch (plotterState) {
    case 0:
        sidestepRes = sim_sidestep_avoidance_plotter_slot_03(plotter, unit, targetPos);
        switch (sidestepRes) {
        case 0:
            return 0U;
        case 1:
            return 1U;
        case 2:
            return 2U;
        case 3:
            sim_sidestep_avoidance_plotter_reset_state(plotter);
            unitPos1 = (void *)get_unit_board_pos(unit, 0);
            M2C_FIELD(plotter, u8 *, 56) = (u8)M2C_FIELD(unitPos1, u8 *, 4);
            M2C_FIELD(plotter, u8 *, 57) = (u8)M2C_FIELD(unitPos1, u8 *, 5);
            sim_astar_plotter_cancel_path_request(plotter);
            sim_astar_plotter_set_state(plotter, 1);
#pragma cplusplus on
            return ((Func02056094Object *)plotter)->method(unit, targetPos);
#pragma cplusplus reset
        }
        break;
    case 1:
        if (M2C_FIELD(plotter, s32 *, SIM_ASTAR_PLOTTER_PATH_REQ) == -1) {
            vector2u8_init(segScratch);
            segmentRes = sim_segmented_vector_plotter_slot_03(plotter, unit, targetPos);
            switch (segmentRes) {
            default:
                goto block_37;
            case 0:
                return 0U;
            case 1:
            case 2:
                if (M2C_FIELD(plotter, s32 *, SIM_ASTAR_PLOTTER_PATH_REQ) != -1) {
                    sim_astar_plotter_cancel_path_request(plotter);
                }
                ctx = g_pathfind_context;
                M2C_FIELD(plotter, s32 *, SIM_ASTAR_PLOTTER_PATH_REQ) = pathfind_request_enqueue(ctx, unit + 220, sim_plotter_step_pos(plotter));
                array_vector2u8_clear(plotter + SIM_ASTAR_PLOTTER_VEC);
                M2C_FIELD(plotter, u16 *, SIM_ASTAR_PLOTTER_U16) = 0U;
                goto block_37;
            case 3:
                return 3U;
            }
        } else {
        block_37:
            searchRes = sim_astar_search_step(g_pathfind_context, unit, M2C_FIELD(plotter, s32 *, SIM_ASTAR_PLOTTER_PATH_REQ));
            switch (searchRes) {
            case 0:
                return 0U;
            case 1:
                return 0U;
            case 2:
                query_collect_positions(g_pathfind_context, plotter + SIM_ASTAR_PLOTTER_VEC);
                sim_astar_plotter_set_state(plotter, 2);
                if ((s32)M2C_FIELD(plotter, s32 *, 68) >= 1) {
                    copy_byte_board_pos(candidateStep, M2C_FIELD(plotter, s32 *, 64) + (M2C_FIELD(plotter, u16 *, SIM_ASTAR_PLOTTER_U16) * 8));
                    if (is_step_in_field_cursor_bounds(plotter, unit, candidateStep) == 0) {
                        outOfBounds = 1;
                    } else {
                        outOfBounds = 0;
                    }
                    if (outOfBounds != 0) {
                        sim_astar_plotter_set_state(plotter, 4);
                        return 3U;
                    }
                    sim_plotter_set_step_pos(plotter, M2C_FIELD(plotter, s32 *, 64) + (M2C_FIELD(plotter, u16 *, SIM_ASTAR_PLOTTER_U16) * 8));
                    curStepPos = sim_plotter_step_pos(plotter);
                    if ((M2C_FIELD(curStepPos, u8 *, 4) == M2C_FIELD(targetPos, u8 *, 4)) &&
                        (M2C_FIELD(curStepPos, u8 *, 5) == M2C_FIELD(targetPos, u8 *, 5))) {
                        stepRes = 2;
                    } else {
                        stepRes = 1;
                    }
                    return stepRes;
                }
                sim_plotter_set_step_pos(plotter, targetPos);
                return 2U;
            case 3:
                sim_astar_plotter_set_state(plotter, 4);
                return 3U;
            default:
                sim_astar_plotter_set_state(plotter, 4);
                return 3U;
            }
        }
        break;
    case 2:
        curStepPos4 = sim_plotter_step_pos(plotter);
        unitPos2 = (void *)get_unit_board_pos(unit, 0);
        if ((M2C_FIELD(unitPos2, u8 *, 4) == M2C_FIELD(curStepPos4, u8 *, 4)) &&
            (M2C_FIELD(unitPos2, u8 *, 5) == M2C_FIELD(curStepPos4, u8 *, 5))) {
            pathIndex = M2C_FIELD(plotter, u16 *, SIM_ASTAR_PLOTTER_U16);
            if ((s32)pathIndex < (s32)(M2C_FIELD(plotter, s32 *, 68) - 1)) {
                M2C_FIELD(plotter, u16 *, SIM_ASTAR_PLOTTER_U16) = (u16)(pathIndex + 1);
                copy_byte_board_pos(advanceStep, M2C_FIELD(plotter, s32 *, 64) + (M2C_FIELD(plotter, u16 *, SIM_ASTAR_PLOTTER_U16) * 8));
                if (is_step_in_field_cursor_bounds(plotter, unit, advanceStep) == 0) {
                    outOfBounds2 = 1;
                } else {
                    outOfBounds2 = 0;
                }
                if (outOfBounds2 != 0) {
                    sim_astar_plotter_set_state(plotter, 4);
                    return 3U;
                }
                sim_plotter_set_step_pos(plotter, M2C_FIELD(plotter, s32 *, 64) + (M2C_FIELD(plotter, u16 *, SIM_ASTAR_PLOTTER_U16) * 8));
                goto block_72;
            }
            sim_astar_plotter_set_state(plotter, 0);
            return sim_sidestep_avoidance_plotter_slot_03(plotter, unit, targetPos);
        }
    block_72:
        curStepPos2 = sim_plotter_step_pos(plotter);
        if ((M2C_FIELD(curStepPos2, u8 *, 4) == M2C_FIELD(targetPos, u8 *, 4)) && (M2C_FIELD(curStepPos2, u8 *, 5) == M2C_FIELD(targetPos, u8 *, 5))) {
            stepRes2 = 2;
        } else {
            stepRes2 = 1;
        }
        return stepRes2;
    case 3:
        pathTile = M2C_FIELD(plotter, s32 *, 64) + (M2C_FIELD(plotter, u16 *, SIM_ASTAR_PLOTTER_U16) * 8);
        unitPos4 = (void *)get_unit_board_pos(unit, 0);
        if ((M2C_FIELD(unitPos4, u8 *, 4) == M2C_FIELD(pathTile, u8 *, 4)) &&
            (M2C_FIELD(unitPos4, u8 *, 5) == M2C_FIELD(pathTile, u8 *, 5))) {
#pragma cplusplus on
            sim_astar_plotter_set_state(plotter, 2);
            return ((Func02056094Object *)plotter)->method(unit, targetPos);
#pragma cplusplus reset
        }
        sidestepRes2 = sim_sidestep_avoidance_plotter_slot_03(plotter, unit, M2C_FIELD(plotter, s32 *, 64) + (M2C_FIELD(plotter, u16 *, SIM_ASTAR_PLOTTER_U16) * 8));
        switch (sidestepRes2) {
        case 0:
            return 0U;
        case 1:
            return 1U;
        case 2:
            curStepPos5 = sim_plotter_step_pos(plotter);
            unitPos5 = (void *)get_unit_board_pos(unit, 0);
            if ((M2C_FIELD(unitPos5, u8 *, 4) == M2C_FIELD(curStepPos5, u8 *, 4)) &&
                (M2C_FIELD(unitPos5, u8 *, 5) == M2C_FIELD(curStepPos5, u8 *, 5))) {
                M2C_FIELD(plotter, u16 *, SIM_ASTAR_PLOTTER_U16) = (u16)(M2C_FIELD(plotter, u16 *, SIM_ASTAR_PLOTTER_U16) + 1);
                copy_byte_board_pos(retryStep, M2C_FIELD(plotter, s32 *, 64) + (M2C_FIELD(plotter, u16 *, SIM_ASTAR_PLOTTER_U16) * 8));
                if (is_step_in_field_cursor_bounds(plotter, unit, retryStep) == 0) {
                    outOfBounds3 = 1;
                } else {
                    outOfBounds3 = 0;
                }
                if (outOfBounds3 != 0) {
                    sim_astar_plotter_set_state(plotter, 4);
                    return 3U;
                }
                if ((s32)M2C_FIELD(plotter, u16 *, SIM_ASTAR_PLOTTER_U16) <= (s32)(M2C_FIELD(plotter, s32 *, 68) - 1)) {
#pragma cplusplus on
                    sim_astar_plotter_set_state(plotter, 2);
                    return ((Func02056094Object *)plotter)->method(unit, targetPos);
#pragma cplusplus reset
                }
#pragma cplusplus on
                sim_astar_plotter_set_state(plotter, 0);
                return ((Func02056094Object *)plotter)->method(unit, targetPos);
#pragma cplusplus reset
            }
            curStepPos3 = sim_plotter_step_pos(plotter);
            if ((M2C_FIELD(curStepPos3, u8 *, 4) == M2C_FIELD(targetPos, u8 *, 4)) &&
                (M2C_FIELD(curStepPos3, u8 *, 5) == M2C_FIELD(targetPos, u8 *, 5))) {
                stepRes3 = 2;
            } else {
                stepRes3 = 1;
            }
            return stepRes3;
        case 3:
            sim_sidestep_avoidance_plotter_reset_state(plotter);
            unitPos6 = (void *)get_unit_board_pos(unit, 0);
            M2C_FIELD(plotter, u8 *, 56) = (u8)M2C_FIELD(unitPos6, u8 *, 4);
            M2C_FIELD(plotter, u8 *, 57) = (u8)M2C_FIELD(unitPos6, u8 *, 5);
            sim_astar_plotter_cancel_path_request(plotter);
            sim_astar_plotter_set_state(plotter, 1);
#pragma cplusplus on
            return ((Func02056094Object *)plotter)->method(unit, targetPos);
#pragma cplusplus reset
        }
        break;
    case 4:
        return 3U;
    }
    return 3U;
}

/* Check whether a candidate step position fits inside the field cursor rectangle
 * once the unit's footprint is accounted for.  Reject (return 0) only when the
 * unit currently overlaps the field but the step would leave it; units already
 * off the field are unconstrained.  Footprint-aware counterpart of
 * is_pos_in_field_cursor_bounds; no same-execution duplicate exists. */
s32 is_step_in_field_cursor_bounds(void *plotter, void *unit, ByteBoardPos *stepPos, void *unused) {
    extern void *gp_field_state;
    ByteBoardPos minPos, maxPos, unitPos;
    s32 result, stepInBounds, unitInBounds;
    EntitySize *size;
    stepInBounds = 0;
    unitInBounds = 0;
    result = 1;
    vector2u8_init(&minPos);
    vector2u8_init(&maxPos);
    size = catalog_get_part_offset(M2C_FIELD(unit, void **, 224));
    minPos.x = ((u8 *)gp_field_state)[FIELD_CURSOR_MIN_X];
    minPos.y = ((u8 *)gp_field_state)[FIELD_CURSOR_MIN_Y];
    maxPos.x = ((u8 *)gp_field_state)[FIELD_CURSOR_MAX_X];
    maxPos.y = ((u8 *)gp_field_state)[FIELD_CURSOR_MAX_Y];
    if (M2C_FIELD(unit, u8 *, 345) == 0)
        goto check_step;
    copy_byte_board_pos(&unitPos, get_unit_board_pos(unit, stepInBounds));
    if (unitPos.x + size->width - 1 > maxPos.x)
        goto check_step;
    if (unitPos.x < minPos.x)
        goto check_step;
    if (unitPos.y + size->height > maxPos.y)
        goto check_step;
    if (unitPos.y < minPos.y)
        goto check_step;
    unitInBounds = 1;
check_step:
    if (stepPos->x + size->width - 1 > maxPos.x)
        goto finish;
    if (stepPos->x < minPos.x)
        goto finish;
    if (stepPos->y + size->height > maxPos.y)
        goto finish;
    if (stepPos->y < minPos.y)
        goto finish;
    stepInBounds = 1;
finish:
    if (stepInBounds == 0 && unitInBounds != 0)
        result = 0;
    return result;
}

/* Serialize the A* plotter command record into the save bitstream, in fail-fast
 * order: the state byte, a byte pair, the board-position vector and a u16, then
 * hand the record to the sidestep-avoidance plotter's writer.
 * NOTE (same execution): this is the write mirror of sim_astar_plotter_slot_06
 * (the same field order with bitstream_read_* in place of bitstream_write_*);
 * the wait-for-obstacle and sidestep-avoidance slot_05 writers repeat the same
 * fail-fast sequence with their own smaller record layouts. */
void sim_astar_plotter_slot_05(void *plotter) {
    s32 bitstream_write_list8(void *);
    s32 bitstream_write_u8(s8 *);
    s32 bitstream_write_u16(void *);
    s32 bitstream_write_two_u8(void *);
    M2C_UNK sim_sidestep_avoidance_plotter_slot_05(void *);
    s8 stateByte;

    stateByte = (s8)M2C_FIELD(plotter, s32 *, SIM_ASTAR_PLOTTER_STATE);
    if (bitstream_write_u8(&stateByte) != 0) {
        return;
    }
    if (bitstream_write_two_u8(plotter + SIM_ASTAR_PLOTTER_PAIR) != 0) {
        return;
    }
    if (bitstream_write_list8(plotter + SIM_ASTAR_PLOTTER_VEC) != 0) {
        return;
    }
    if (bitstream_write_u16(plotter + SIM_ASTAR_PLOTTER_U16) != 0) {
        return;
    }
    sim_sidestep_avoidance_plotter_slot_05(plotter);
}

void sim_astar_plotter_slot_06(void *plotter) {
    s32 func_0204b65c(void *);
    s32 bitstream_read_u8(u8 *);
    s32 bitstream_read_u16(void *);
    s32 bitstream_read_two_u8(s32);
    M2C_UNK sim_sidestep_avoidance_plotter_slot_06(void *);
    u8 state;

    /* Load the A* plotter command record from the shared bitstream in fail-fast
     * order (state, byte pair, board-position vector, u16), then hand the
     * plotter to the sidestep-avoidance loader. SAME EXECUTION:
     * sim_astar_plotter_slot_05 writes this exact field order with the
     * bitstream_write_* primitives; the wait-for-obstacle and sidestep-avoidance
     * slot_06 loaders use the same idiom with their own smaller layouts. */
    if (bitstream_read_u8(&state) != 0) {
        return;
    }
    M2C_FIELD(plotter, s32 *, SIM_ASTAR_PLOTTER_STATE) = (s32)state;
    if (bitstream_read_two_u8(plotter + SIM_ASTAR_PLOTTER_PAIR) != 0) {
        return;
    }
    if (func_0204b65c(plotter + SIM_ASTAR_PLOTTER_VEC) != 0) {
        return;
    }
    if (bitstream_read_u16(plotter + SIM_ASTAR_PLOTTER_U16) != 0) {
        return;
    }
    sim_sidestep_avoidance_plotter_slot_06(plotter);
}

/* Initialise an endpoint plotter: run the shared plotter-base setup (which seeds
 * the embedded step position), then install the endpoint plotter's virtual-method
 * table at +0. NOTE (same execution): sim_segmented_vector_plotter_init runs the
 * same base-then-replace-vtable sequence, only with its own vtable. */
M2C_UNK **sim_endpoint_plotter_init(M2C_UNK **plotter) {
    M2C_UNK sim_plotter_base_init();
    extern M2C_UNK sim_endpoint_plotter_vtable;
    sim_plotter_base_init();
    *plotter = &sim_endpoint_plotter_vtable;
    return plotter;
}

/* Virtual step-plot method (vtable slot 03) of the endpoint plotter: with no
 * pathfinding or avoidance, it just copies the target tile into the plotter's
 * step position and reports arrival (2). The unit (unit) is unused.
 * NOTE (same execution): the target-occupied branch of sim_astar_plotter_slot_03
 * and the aligned-target path of sim_segmented_vector_plotter_slot_03 perform
 * this same set-step-pos-to-target / return-2 sequence. */
s32 sim_endpoint_plotter_slot_03(M2C_UNK plotter, M2C_UNK unit, M2C_UNK *targetTile) {
    M2C_UNK sim_plotter_set_step_pos(M2C_UNK, M2C_UNK *);
    sim_plotter_set_step_pos(plotter, (M2C_UNK *)targetTile);
    return 2;
}

/* Virtual method (vtable slot 05) of the endpoint plotter: tail-call the shared
 * step-position saver so this plotter's current step tile is written into the
 * simulation bitstream. The virtual call's `this` arrives in r0 and is forwarded
 * untouched. NOTE (same execution): sim_endpoint_plotter_slot_06 is the byte-
 * identical read twin (sim_plotter_bitstream_read_step_pos in place of the saver),
 * and the same one-instruction tail-call thunk appears for the obstacle plotter in
 * main_02056A74.c. */
void sim_endpoint_plotter_slot_05(void) {
    void sim_plotter_save_step_pos();
    sim_plotter_save_step_pos();
}

/* Vtable slot 06 (bitstream load) of the endpoint plotter: forward the incoming
 * `this` pointer straight to the shared step-position reader so this plotter's
 * saved step tile is restored from the simulation bitstream. `this` arrives in r0
 * and is passed on untouched by the tail call (hence no explicit C argument).
 * NOTE (same execution): byte-identical to sim_segmented_vector_plotter_slot_06
 * in main_02056A74.c -- the same one-instruction tail-call thunk to
 * sim_plotter_bitstream_read_step_pos. sim_endpoint_plotter_slot_05 (and its
 * segmented-vector counterpart) is the save/write mirror of this read. */
void sim_endpoint_plotter_slot_06(void) {
    M2C_UNK sim_plotter_bitstream_read_step_pos();
    sim_plotter_bitstream_read_step_pos();
}

/* Deleting destructor (sim endpoint plotter vtable slot 01): run the shared
 * plotter-base release no-op, free the plotter's effect and return the handle.
 * NOTE (same execution): this is byte-identical to
 * sim_segmented_vector_plotter_slot_01, sim_sidestep_avoidance_plotter_slot_01
 * and sim_wait_for_obstacle_plotter_slot_01 -- the same no-op-then-effect_free
 * skeleton with a different vtable. */
s32 sim_endpoint_plotter_slot_01(s32 plotter) {
    void sim_plotter_base_release_noop(void);
    M2C_UNK effect_free(s32);
    sim_plotter_base_release_noop();
    effect_free(plotter);
    return plotter;
}

/* Initialize a segmented-vector plotter in place: run the shared plotter-base
 * initializer, install the segmented-vector vtable and return the plotter.
 * NOTE (same execution): sim_endpoint_plotter_init uses the same base-init /
 * install-vtable / return skeleton (as do movie_xfer_functor_init,
 * real_time_timer_init and sim_event_base_init with their own vtables). */
M2C_UNK **sim_segmented_vector_plotter_init(M2C_UNK **plotter) {
    M2C_UNK sim_plotter_base_init();
    extern M2C_UNK g_sim_segmented_vector_plotter_vtable;

    sim_plotter_base_init();
    *plotter = &g_sim_segmented_vector_plotter_vtable;
    return plotter;
}

/* Empty plotter step hook: the wait-for-obstacle plotter calls it with its own
 * handle just before seeding the candidate tile and searching for an obstacle,
 * so the call is kept as a no-op.
 * SAME EXECUTION: byte-identical `bx lr` body to the other empty runtime hooks,
 * e.g. sim_plotter_base_release_noop and boot_init_noop. */
void sim_plotter_base_step_noop(void *plotter) {
}

s32 sim_segmented_vector_plotter_slot_03(M2C_UNK plotter, M2C_UNK unit, M2C_UNK *targetTile) {
    M2C_UNK board_pos_delta(M2C_UNK *, M2C_UNK *, s32);
    s32 sim_segmented_vector_plotter_target_pos(M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK *);
    void *sim_plotter_step_pos(M2C_UNK);
    M2C_UNK sim_plotter_set_step_pos(M2C_UNK, M2C_UNK *);
    s32 get_unit_board_pos(M2C_UNK, M2C_UNK);
    s32 vec2_s16_is_zero(M2C_UNK *);
    M2C_UNK vector2u8_init(void *);
    s64 delta;
    s64 stepTile;
    void *stepPos;

    /* Runs one step of the segmented-vector plotter: build the signed displacement
     * from the unit's current board pos to the target tile, then choose the plotter's
     * step pos as a snapped step toward the target (or the target itself when already
     * aligned); returns 2 once the step pos equals the target tile, otherwise 1.
     * NOTE (same execution): this is the state-0 routine handed straight to by
     * sim_wait_for_obstacle_plotter_slot_03 and by sim_wait_for_obstacle_plotter_sidestep_step after it resets the
     * waiter to state 0; the step-pos-vs-target comparison tail is the same idiom in
     * sim_astar_plotter_slot_03 and sim_sidestep_avoidance_plotter_slot_03. */
    board_pos_delta((M2C_UNK *)&delta, targetTile, get_unit_board_pos(unit, 0));
    if (vec2_s16_is_zero((M2C_UNK *)&delta) == 0) {
        vector2u8_init((void *)&stepTile);
        if (sim_segmented_vector_plotter_target_pos(plotter, unit, (M2C_UNK *)&delta, (M2C_UNK *)&stepTile) != 0) {
            sim_plotter_set_step_pos(plotter, (M2C_UNK *)&stepTile);
        } else {
            sim_plotter_set_step_pos(plotter, targetTile);
        }
    } else {
        sim_plotter_set_step_pos(plotter, targetTile);
    }
    stepPos = sim_plotter_step_pos(plotter);
    if ((M2C_FIELD(stepPos, u8 *, 4) == M2C_FIELD(targetTile, u8 *, 4)) && (M2C_FIELD(stepPos, u8 *, 5) == M2C_FIELD(targetTile, u8 *, 5))) {
        return 2;
    }
    return 1;
}
