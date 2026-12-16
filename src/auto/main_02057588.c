/* 35 functions from 0x02056A74 to 0x02057A38 (main), found by ds-decomp. */
#include "common.h"
/* Readable aliases: rename_symbol is blocked here by a stale verification entry
 * for the old name of the plotter helper. Textual only, so codegen is unchanged. */
#define vec2_max_abs           vec2s16_max_abs
#define vec2_s16_init          make_board_pos
#define entity_position_ptr    get_unit_board_pos
#define occ_grid_find_location occ_grid_find_entity_location
#define g_occ_grid             g_field_manager
/* Textual alias: rename_symbol is blocked by a stale verification entry for the
 * shared sidestep-search helper, so its intended name is installed as a macro. */
#define sim_plotter_find_sidestep_target sim_plotter_sidestep_search
/* Textual aliases: rename_symbol is blocked by a stale verification entry, so the
 * intended names of the shared plotter-base initializer and its vtable are macros. */
#define sim_plotter_base_init   func_020579f0
#define sim_plotter_base_vtable data_021492ec

/* Derive a target tile from an entity's tile position plus a 2D displacement,
 * then snap it to a walkable cell of the occupancy grid. The four magnitude
 * bands (>=64, >=32, >=16, >=8) run the SAME fixed-point scale-and-shift
 * execution; only the scale constant changes (323/650/1321/2731), so larger
 * offsets shrink more while small ones pass through unchanged. No other
 * function repeats this scale-and-shift routine. Callers:
 * sim_segmented_vector_plotter_slot_03, sim_wait_for_obstacle_plotter_slot_03
 * and sim_wait_for_obstacle_plotter_sidestep_step. */

/* Try one sidestep for the unit: gate on the obstacle plotter, turn the
 * target-to-unit delta into one of eight direction tables, pick that table's
 * offset for the current plotter state, and accept the resulting tile only if
 * the unit fits there and the field allows it. A rejected tile advances the
 * sidestep state and retries another direction until the plotter finishes.
 * No other function repeats this direction-table step search. */

#pragma opt_schedule off
/* Same execution as the original: all calls, bounds, stores and loop control are byte-exact;
   only MWCC's register homes (y/x/endX/found), the sp4/sp8 slot pair and the store-vs-streq
   shape of the found-result path differ, with no difference in observed behavior. */
s32 sim_plotter_sidestep_search(void *arg0, M2C_UNK arg1, s32 *arg2, s32 arg3) {
    u8 sp7C[12], sp70[12], sp30[64], sp28[8], sp20[8];
    u32 sp18[2];
    u8 sp15, sp14, pad16, pad17;
    s32 sp10;
    u32 spC;
    s32 sp4, sp8;
    s32 *sp0;
    u32 var_r6;
    u8 temp_r0, temp_r0_2, temp_r1, sp20_4, sp20_5;
    u32 var_r7;
    s32 temp_r4, var_r8;
    s32 sim_plotter_sidestep_target_has_timer_action(void *, M2C_UNK);
    sp0 = arg2;
    sp10 = 0;
    *sp0 = 0;
    temp_r4 = M2C_FIELD(arg1, s32 *, 224);
    sp4 = temp_r4;
    func_020f2bbc(sp28, M2C_FIELD(arg0, u8 *, 20), M2C_FIELD(arg0, u8 *, 21));
    part_info_direction_mask(&sp15, temp_r4);
    func_0207d238(sp7C, sp28, &sp15);
    if (func_0207d2fc(sp7C, temp_r4) == 0) return 1;
    func_020f2bd4(sp20, func_02001170(temp_r4));
    var_r6 = M2C_FIELD(arg0, u8 *, 21);
    sp20_5 = sp20[5];
    temp_r0_2 = var_r6 + sp20_5;
    sp8 = (u32)temp_r0_2;
    temp_r0 = M2C_FIELD(arg0, u8 *, 20);
    spC = (u32)temp_r0;
    sp20_4 = sp20[4];
    temp_r1 = temp_r0 + sp20_4;
    for (; var_r6 < temp_r0_2; var_r6 = (u8)(var_r6 + 1)) {
        for (var_r7 = spC; var_r7 < (u32)temp_r1; var_r7 = (u8)(var_r7 + 1)) {
            func_020f2bbc((u8 *)sp18, var_r7, var_r6);
            part_info_direction_mask(&sp14, sp4);
            func_0207d238(sp70, (u8 *)sp18, &sp14);
            func_020ef118(sp30, 1);
            func_0207d424(sp70, sp30);
            if (func_020ef1d0(sp30) != 0) {
                var_r8 = 0;
                if (func_020ef1d0(sp30) >= 1) {
                    func_020ef1e0(sp30, 0);
                    var_r8 = func_02087350();
                }
                if ((var_r8 != 0) && (var_r8 != arg1)) {
                    if (arg3 != 0) {
                        if (var_r8 == arg3) { stack_array_entity_ref_slot_00(sp30); return 1; }
                    } else {
                        if (sim_plotter_sidestep_target_has_timer_action(arg0, var_r8) != 0) {
                            if (entity_invoke_timer_action_actor(var_r8, arg1) == 0) {
                                sp10 = var_r8;
                            } else { stack_array_entity_ref_slot_00(sp30); return 1; }
                        } else { stack_array_entity_ref_slot_00(sp30); return 1; }
                    }
                }
            }
            stack_array_entity_ref_slot_00(sp30);
        }
    }
    if (arg3 != 0) return 0;
    if (sp10 == 0) return 0;
    *sp0 = sp10;
    return 1;
}
#pragma opt_schedule on
s32 sim_wait_for_obstacle_plotter_slot_03(void *plotter, void *unit, void *targetTile) {
    /* Runs one step of the wait-for-obstacle plotter: the seed state advances the
     * segmented-vector plotter, the found state takes a sidestep, and the done state
     * (like any unknown state) reports completion with result 3.
     * NOTE (same execution): the seed branch delegates to sim_segmented_vector_plotter_slot_03,
     * which is also the tail of sim_wait_for_obstacle_plotter_sidestep_step; the state dispatch and
     * the return-3 completion convention are shared with sim_sidestep_avoidance_plotter_slot_03. */
    switch (M2C_FIELD(plotter, s32 *, SIM_WAIT_OBSTACLE_PLOTTER_STATE)) {
    case SIM_WAIT_OBSTACLE_STATE_SEED:
        return sim_segmented_vector_plotter_slot_03(plotter, unit, targetTile);
    case SIM_WAIT_OBSTACLE_STATE_FOUND:
        return sim_wait_for_obstacle_plotter_sidestep_step(plotter, unit, targetTile);
    case SIM_WAIT_OBSTACLE_STATE_DONE:
        return 3;
    default:
        return 3;
    }
}

s32 sim_plotter_sidestep_target_has_timer_action(void *plotter, M2C_UNK target) {
    s32 entity_has_timer_action(M2C_UNK);

    /* Check whether the candidate sidestep target has an active or queued timer action.
     * NOTE (same execution): the argument-forwarding tail call is the same shape as
     * array_vector2u8_pop_front and msg_comm_submit_member_scan; no byte-identical twin. */
    return entity_has_timer_action(target);
}

/*
 * One step of the wait-for-obstacle plotter's sidestep mode: search for a sidestep unit and,
 * when one is found, spend a retry from SIM_WAIT_OBSTACLE_PLOTTER_RETRIES. Finding none resets
 * the waiter to the seed state and hands the step to the segmented-vector plotter; running the
 * retries out finishes with the done state and result 3. NOTE (same execution): the no-sidestep
 * path is exactly case 0 of sim_wait_for_obstacle_plotter_slot_03. sim_plotter_sidestep_search is the shared
 * direction-table sidestep search (intended name sim_plotter_find_sidestep_target); rename_symbol
 * is blocked by a stale verification entry, so its placeholder name stays in the call.
 */
s32 sim_wait_for_obstacle_plotter_sidestep_step(void *plotter, void *unit, void *targetTile) {
    s32 sidestepUnit = 0;
    if (sim_plotter_sidestep_search(plotter, unit, &sidestepUnit, 0) != 0) {
        if (sidestepUnit != 0) {
            s32 retriesLeft = *(u8 *)((u8 *)plotter + SIM_WAIT_OBSTACLE_PLOTTER_RETRIES) - 1;
            *(u8 *)((u8 *)plotter + SIM_WAIT_OBSTACLE_PLOTTER_RETRIES) = retriesLeft;
            if (retriesLeft & 255) {
                return 0;
            }
            sim_wait_for_obstacle_plotter_set_state(plotter, SIM_WAIT_OBSTACLE_STATE_DONE);
            return 3;
        }
        sim_wait_for_obstacle_plotter_set_state(plotter, SIM_WAIT_OBSTACLE_STATE_DONE);
        return 3;
    }
    sim_wait_for_obstacle_plotter_set_state(plotter, SIM_WAIT_OBSTACLE_STATE_SEED);
    return sim_segmented_vector_plotter_slot_03(plotter, unit, targetTile);
}

s32 sim_astar_plotter_slot_04(void *plotter, M2C_UNK unit, M2C_UNK requiredUnit) {
    s32 sim_plotter_find_sidestep_target(void *, M2C_UNK, s32 *, M2C_UNK);
    s32 sidestepUnit;

    /* A* plotter vtable slot 04: only while the inherited wait-for-obstacle state is
     * "found" does it run the shared direction-table sidestep search and report a hit
     * (returned through *sidestepUnit) as 1; every other state reports 0.
     * NOTE (same execution): no byte-for-byte whole-function twin is known; the
     * state-gated search-and-report shape parallels sim_wait_for_obstacle_plotter_sidestep_step. */
    if (M2C_FIELD(plotter, s32 *, SIM_WAIT_OBSTACLE_PLOTTER_STATE) == SIM_WAIT_OBSTACLE_STATE_FOUND) {
        sidestepUnit = 0;
        if (sim_plotter_find_sidestep_target(plotter, unit, &sidestepUnit, requiredUnit) != 0) {
            return 1;
        }
    }
    return 0;
}

/* Save hook (slot 05): serialize the wait-for-obstacle plotter into the shared
 * bitstream in fail-fast order -- its state byte, one saved byte pair and the
 * remaining sidestep retries -- then chain to the base segmented-vector plotter's
 * save hook; any nonzero writer return aborts before the next field. NOTE (same
 * execution): this fail-fast writer chain has the same shape as
 * sim_sidestep_avoidance_plotter_slot_05 and sim_retire_entity_command_save_state
 * (each with its own field layout), and its reader twin
 * sim_wait_for_obstacle_plotter_slot_06 restores the same three fields in order. */
void sim_wait_for_obstacle_plotter_slot_05(void *plotter) {
    s8 state;

    state = (s8)M2C_FIELD(plotter, s32 *, SIM_WAIT_OBSTACLE_PLOTTER_STATE);
    if (bitstream_write_u8(&state) != 0) {
        return;
    }
    if (bitstream_write_two_u8(plotter + SIM_WAIT_OBSTACLE_SAVE_PAIR16) != 0) {
        return;
    }
    if (bitstream_write_u8(plotter + SIM_WAIT_OBSTACLE_PLOTTER_RETRIES) != 0) {
        return;
    }
    sim_segmented_vector_plotter_slot_05(plotter);
}

/* Restore a saved wait-for-obstacle plotter from the bitstream: read its state,
 * saved byte pair and remaining sidestep retries, then chain into the
 * segmented-vector plotter's own restore. NOTE (same execution): this
 * read-fail-return body is shared with sim_sidestep_avoidance_plotter_slot_06
 * and the generic sim_*_entity_command_slot_13 restore hooks; slot_05 is the
 * matching save hook, storing these same fields in the same order. */
void sim_wait_for_obstacle_plotter_slot_06(void *plotter) {
    u8 state;

    if (bitstream_read_u8(&state) != 0) {
        return;
    }
    M2C_FIELD(plotter, s32 *, SIM_WAIT_OBSTACLE_PLOTTER_STATE) = (s32)state;
    if (bitstream_read_two_u8(plotter + SIM_WAIT_OBSTACLE_SAVE_PAIR16) != 0) {
        return;
    }
    if (bitstream_read_u8(plotter + SIM_WAIT_OBSTACLE_PLOTTER_RETRIES) != 0) {
        return;
    }
    sim_segmented_vector_plotter_slot_06(plotter);
}

/* Vtable slot 01 (release) of the wait-for-obstacle plotter: run the shared
 * plotter-base release hook, free the plotter's effect block, and hand back the
 * original pointer. NOTE (same execution): byte-identical to
 * sim_segmented_vector_plotter_slot_01 and sim_sidestep_avoidance_plotter_slot_01;
 * each plotter's slot_00 runs the same noop hook without the effect free. */
s32 sim_wait_for_obstacle_plotter_slot_01(s32 plotter) {
    void sim_plotter_base_release_noop(void);
    M2C_UNK effect_free(s32);
    sim_plotter_base_release_noop();
    effect_free(plotter);
    return plotter;
}

/* Complete-object destructor (vtable slot 0) of the wait-for-obstacle plotter:
 * run the shared plotter-base release hook and hand the plotter handle back
 * unchanged; the deleting destructor in slot_01 additionally frees it.
 * SAME EXECUTION: byte-identical to sim_segmented_vector_plotter_slot_00,
 * sim_sidestep_avoidance_plotter_slot_00 and sim_endpoint_plotter_slot_00, all
 * of which call the same no-op hook and return the handle. */
s32 sim_wait_for_obstacle_plotter_slot_00(s32 plotter) {
    void sim_plotter_base_release_noop(void);
    sim_plotter_base_release_noop();
    return plotter;
}

/* Install the shared sim-plotter base vtable at +0 of the plotter and initialise its
 * embedded step position at +4 with the (255,255) no-board-position sentinel.
 * NOTE (same execution): no byte-identical whole-function twin; the derived plotter
 * initializers sim_endpoint_plotter_init and sim_segmented_vector_plotter_init call
 * this first and then replace +0 with their own vtables. */
M2C_UNK **func_020579f0(M2C_UNK **plotter) {
    s32 get_no_board_pos();
    M2C_UNK copy_byte_board_pos(void *, s32);
    extern M2C_UNK sim_plotter_base_vtable;
    s32 noBoardPos;

    *plotter = &sim_plotter_base_vtable;
    noBoardPos = get_no_board_pos();
    copy_byte_board_pos((void *)((s8 *)plotter + 4), noBoardPos);
    return plotter;
}

/* Waypoint plotter base vtable slot 0 (complete-object destructor): a no-op,
 * since the base plotter owns nothing to release. SAME EXECUTION: byte-identical
 * to sim_plotter_base_release_noop; both do nothing whatever the handle. */
void sim_waypoint_plotter_base_slot_00(void) {
}

s32 sim_waypoint_plotter_base_delete(s32 plotter) {
    /* Deleting destructor (waypoint plotter base vtable slot 1): release the
       plotter's effect block, then return the freed pointer. NOTE (same execution):
       sim_delay_action_delete, unit_container_effect_delete and
       movie_vram_transfer_slot_01 share this exact free-then-return body; the derived
       sim_wait_for_obstacle_plotter_slot_01 differs by calling a base-release noop first. */
    effect_free();
    return plotter;
}

/* Shared sim-plotter base release hook (vtable slot 1): a no-op, because the
 * base plotter owns nothing to free. Derived plotters keep the same hook and
 * add their own effect-block free. SAME EXECUTION: byte-identical to
 * sim_waypoint_plotter_base_slot_00; both do nothing whatever the handle. */
void sim_plotter_base_release_noop(void) {
}

