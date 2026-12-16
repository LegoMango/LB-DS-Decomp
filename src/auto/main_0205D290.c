/* 25 functions from 0x0205D290 to 0x0205E244 (main), found by ds-decomp. */
#include "common.h"

/* Projectile-effect vtable slot 01 destructor: clear the selected-unit refs whose
 * active action no longer targets the projectile's query tiles, then release the
 * entity-ref pair_vec and free the effect. Same execution as sim_projectile_slot_00
 * (identical cleanup walk); slot_01 adds the trailing effect_free. */
void *sim_projectile_slot_01(void *arg0) {
    M2C_UNK sim_entity_cleanup_common(void *);
    void sim_projectile_remove_global_ref(M2C_UNK);
    M2C_UNK unit_pos_list_remove_ref(s32, void *);
    void *get_selected_unit(s32);
    s32 get_selectable_unit_at_queried_pos(s32);
    s32 same_unit_ref(s32, M2C_UNK);
    M2C_UNK array_entity_ref_slot_00(void *);
    M2C_UNK effect_free(void *);
    extern M2C_UNK g_sim_projectile_vtable;
    register void *selectedUnit;
    s32 queryFirst;
    s32 noSelectedUnit;
    long i;
    s32 unitAtQuery;
    s32 clearRef;
    void **selectedAction;
    long queryOff;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &g_sim_projectile_vtable;
    selectedUnit = get_selected_unit((s32)arg0 + SIM_PROJECTILE_UNIT_REF);
    if (selectedUnit == NULL) {
        noSelectedUnit = 1;
    } else {
        noSelectedUnit = 0;
    }
    i = 0;
    if ((s32)M2C_FIELD(arg0, s32 *, SIM_PROJECTILE_QUERY_COUNT) > 0) {
        queryOff = 0;
        do {
            queryFirst = M2C_FIELD(arg0, s32 *, SIM_PROJECTILE_QUERY_FIRST);
            unitAtQuery = get_selectable_unit_at_queried_pos(queryFirst + queryOff);
            if (unitAtQuery != 0) {
                clearRef = 1;
                if ((selectedUnit != NULL) && (selectedAction = M2C_FIELD(selectedUnit, void ***, SIM_ENT_ACTION), (selectedAction != NULL))) {
                    if (((*(s32(**)(void *))(*(s32 *)selectedAction + 8))(selectedAction) != 0) &&
                        (same_unit_ref(
                             (*(s32(**)(void *))(*(s32 *)M2C_FIELD(selectedUnit, void ***, SIM_ENT_ACTION) + 16))(M2C_FIELD(selectedUnit, void ***, SIM_ENT_ACTION)),
                             queryFirst + queryOff) != 0)) {
                        clearRef = 0;
                    }
                }
                if ((clearRef == 0) && (noSelectedUnit == 0)) {

                } else {
                    unit_pos_list_remove_ref(unitAtQuery, (u8 *)arg0 + SIM_PROJECTILE_UNIT_REF);
                }
            }
            ++i;
            queryOff += 2;
        } while (i < M2C_FIELD(arg0, s32 *, SIM_PROJECTILE_QUERY_COUNT));
    }
    sim_projectile_remove_global_ref((s32)arg0 + SIM_PROJECTILE_QUERY_REF);
    array_entity_ref_slot_00((u8 *)arg0 + SIM_PROJECTILE_ENTITY_REFS);
    sim_entity_cleanup_common(arg0);
    effect_free(arg0);
    return arg0;
}

/*
 * Append `boardRef` to a sim projectile's entity-ref pair_vec at
 * SIM_PROJECTILE_ENTITY_REFS when it is not already registered; returns 1 when
 * added and 0 when the ref was already in the list.
 * NOTE (same execution): the contains-then-push core is shared with
 * func_0205e448, shop_menu_add_selected_pair and spell_query_pos_register,
 * which use the same sequence with different list offsets.
 */
s32 sim_projectile_add_entity_ref(s32 projectile, u8 *boardRef) {
    struct Pair {
        u8 a;
        u8 b;
    };
    s32 pos_list_contains(s32);
    void pair_vec_push(s32, struct Pair);
    struct Pair temp;

    if (pos_list_contains(projectile + SIM_PROJECTILE_ENTITY_REFS) != 0)
        return 0;
    temp = *(struct Pair *)boardRef;
    pair_vec_push(projectile + SIM_PROJECTILE_ENTITY_REFS, temp);
    return 1;
}

/* Checks whether a sim projectile's +360 entity-ref pair_vec already holds the board
 * ref the caller passes in r1: the projectile base (r0) is offset by
 * SIM_PROJECTILE_ENTITY_REFS and forwarded to pos_list_contains, whose boolean is left
 * in r0. NOTE (same execution): this is the contains half of sim_projectile_add_entity_ref,
 * which appends the pair when the test returns 0; unit_pos_list_register_pair runs the
 * same test on a unit's +460 list. */
void sim_projectile_ref_list_contains_query(s32 projectile) {
    M2C_UNK pos_list_contains(s32);

    /* Tail-call membership test: the projectile's entity-ref pair_vec at
     * +SIM_PROJECTILE_ENTITY_REFS is asked whether the caller's query ref (still in r1,
     * untouched by this one-argument wrapper) is present. SAME EXECUTION:
     * sim_projectile_add_entity_ref and unit_pos_list_register_pair run the same
     * pos_list_contains test on these ref lists; hud_graphic_archive_teardown shares
     * the add-offset tail-call shape. */
    pos_list_contains(projectile + SIM_PROJECTILE_ENTITY_REFS);
}

void collect_sim_effect_refs_in_rect(void *out_positions, u8 *min_corner, u8 *max_corner) {
    s32 entity_in_board_rect(s32, u8, u8, u8, s32);
    s32 get_entity_at_query_pos(s32);
    void pos_list_push(void *, s32);
    extern M2C_UNK g_sim_effect_refs_state;
    s32 entity;
    s32 i;
    s32 ref_offset;

    /* Append each global sim-effect board ref whose resolved entity lies inside the
     * min/max board-tile rectangle to out_positions. NOTE (same execution): no
     * byte-identical twin; sim_projectile_remove_global_ref walks the same ref list
     * with the same count/+2-stride loop but removes a ref instead. */
    i = 0;
    if ((s32)M2C_FIELD(&g_sim_effect_refs_state, s32 *, SIM_EFFECT_REF_COUNT) <= 0) {
        return;
    }
    ref_offset = 0;
    do {
        entity = get_entity_at_query_pos(M2C_FIELD(&g_sim_effect_refs_state, s32 *, SIM_EFFECT_REF_LIST) + ref_offset);
        if (entity != 0 && entity_in_board_rect(entity, min_corner[BOARD_POS_TILE_X], min_corner[BOARD_POS_TILE_Y], max_corner[BOARD_POS_TILE_X], max_corner[BOARD_POS_TILE_Y]) != 0) {
            pos_list_push(out_positions, M2C_FIELD(&g_sim_effect_refs_state, s32 *, SIM_EFFECT_REF_LIST) + ref_offset);
        }
        i += 1;
        ref_offset += 2;
    } while (i < (s32)M2C_FIELD(&g_sim_effect_refs_state, s32 *, SIM_EFFECT_REF_COUNT));
}

void sim_projectile_remove_global_ref(M2C_UNK queryPos) {
    s32 same_unit_ref(s32 firstPos, M2C_UNK secondPos);
    M2C_UNK pair_vec_take(M2C_UNK *outPair, M2C_UNK *self, s32 index);
    extern M2C_UNK g_sim_effect_refs_state;
    extern M2C_UNK g_sim_effect_entity_refs;
    M2C_UNK removedRef;
    s32 refIndex;
    s32 byteOffset;

    /* Scan the global sim-effect board-ref list, 2 bytes per slot, and take out the first
     * ref whose resolved entity matches the entity at queryPos.  NOTE (same execution):
     * no byte-identical twin; collect_sim_effect_refs_in_rect walks this same list with the
     * same count/+2-stride loop but collects refs in a rect instead of removing one, and
     * spell_target_remove_unit_ref removes from a spell's own target vector. */
    refIndex = 0;
    if ((s32)M2C_FIELD(&g_sim_effect_refs_state, s32 *, SIM_EFFECT_REF_COUNT) <= 0) {
        return;
    }
    byteOffset = 0;
scan_loop:
    if (same_unit_ref(M2C_FIELD(&g_sim_effect_refs_state, s32 *, SIM_EFFECT_REF_LIST) + byteOffset, queryPos) != 0) {
        pair_vec_take(&removedRef, &g_sim_effect_entity_refs, refIndex);
        return;
    }
    refIndex += 1;
    byteOffset += 2;
    if (refIndex >= (s32)M2C_FIELD(&g_sim_effect_refs_state, s32 *, SIM_EFFECT_REF_COUNT)) {
        return;
    }
    goto scan_loop;
}

void particle_effect_event_count_inc(void) {
    extern s32 g_particle_effect_event_count;

    /* Sim-effect event callback: bump the count of observed particle-effect sim events
     * (events 3, 2, 34) so sim_unit_refresh_magic_stats can gate its deferred stat refresh
     * on all three having fired. NOTE (same execution): frame_tick_increment is
     * byte-identical (ldr/add/str of a global counter) but increments the frame counter. */
    g_particle_effect_event_count += 1;
}

void particle_effects_install_callbacks(void) {
    void particle_effects_register_event_callback(s32, void *, s32);
    extern s32 g_particle_effect_event_count;
    extern void particle_effect_event_count_inc(void);

    /* Setup-phase-2 hook: reset the observed-event counter, attach the increment
       callback to events 3, 2 and 34 (three hits unlock sim_unit_refresh_magic_stats), and clear
       any callbacks on events 1, 20, 21, 24 and 23.
       NOTE (same execution): no byte-identical twin; particle_effects_unregister_events
       tears down the same eight event ids through particle_effect_unregister_by_id. */
    g_particle_effect_event_count = 0;
    particle_effects_register_event_callback(3, (void *)particle_effect_event_count_inc, 0);
    particle_effects_register_event_callback(2, (void *)particle_effect_event_count_inc, 0);
    particle_effects_register_event_callback(34, (void *)particle_effect_event_count_inc, 0);
    particle_effects_register_event_callback(1, NULL, 0);
    particle_effects_register_event_callback(20, NULL, 0);
    particle_effects_register_event_callback(21, NULL, 0);
    particle_effects_register_event_callback(24, NULL, 0);
    particle_effects_register_event_callback(23, NULL, 0);
}

/* Tears down every particle-effects sim-event listener (3, 2, 34, 1, 20, 21, 24, 23)
 * through particle_effect_unregister_by_id, then resets the observed-event counter.
 * NOTE (same execution): no byte-identical twin; particle_effects_install_callbacks
 * installs the same eight ids in the same order and is this teardown's setup twin. */
void particle_effects_unregister_events(void) {
    void particle_effect_unregister_by_id(s32);
    extern s32 g_particle_effect_event_count;

    particle_effect_unregister_by_id(PARTICLE_SIM_EVT_3);
    particle_effect_unregister_by_id(PARTICLE_SIM_EVT_2);
    particle_effect_unregister_by_id(PARTICLE_SIM_EVT_34);
    particle_effect_unregister_by_id(PARTICLE_SIM_EVT_1);
    particle_effect_unregister_by_id(PARTICLE_SIM_EVT_20);
    particle_effect_unregister_by_id(PARTICLE_SIM_EVT_21);
    particle_effect_unregister_by_id(PARTICLE_SIM_EVT_24);
    particle_effect_unregister_by_id(PARTICLE_SIM_EVT_23);
    g_particle_effect_event_count = 0;
}

#pragma scheduling off
/* sim_unit_entity_init has identical behavior and target instructions. */
/* Same execution as sim_unit_entity_init (identical constructor/init sequence). The C below is
 * execution-equivalent to the target; the only diff is MWCC scheduling of the return-value
 * move relative to the final byte store. */
void *sim_unit_entity_init_alt(u8 *arg0, s32 arg1, void *arg2) {
    void sim_entity_construct(void *, s32, void *);
    void sim_magic_influenced_unit_stats_init(void *, void *);
    void *get_current_ref(void);
    void pair_vec_init(void *, s32);
    void magic_ref_list_init(void *, s32);
    void gfx_list_init(void *, void *, s32, s32);
    void init_byte_board_pos(void *, s8, s8);
    extern M2C_UNK sim_unit_vtable;
    extern M2C_UNK data_02149748;
    struct P2 { u8 a, b; };
    u8 *p;

    sim_entity_construct(arg0, arg1, arg2);
    *(void **)arg0 = &sim_unit_vtable;
    *(void **)(arg0 + 352) = arg2;
    sim_magic_influenced_unit_stats_init(arg0 + 356, arg2);
    *(s32 *)(arg0 + 404) = 0;
    *(s32 *)(arg0 + 408) = 0;
    *(s32 *)(arg0 + 412) = 0;
    p = *(u8 **)(*(u8 **)(arg0 + 352) + 8);
    *(u16 *)(arg0 + 416) = *(u16 *)(p + 98);
    *(u16 *)(arg0 + 418) = *(u16 *)(*(u8 **)(*(u8 **)(arg0 + 352) + 8) + 100);
    *(s32 *)(arg0 + 420) = 0;
    init_byte_board_pos(arg0 + 424, 0, 0);
    *(struct P2 *)(arg0 + 432) = *(struct P2 *)get_current_ref();
    pair_vec_init(arg0 + 436, 1);
    pair_vec_init(arg0 + 460, 1);
    magic_ref_list_init(arg0 + 484, 1);
    gfx_list_init(arg0 + 508, &data_02149748, 123, 1);
    *(s32 *)(arg0 + 544) = 0;
    *(u16 *)(arg0 + 548) = 16;
    arg0[550] = 1;
    arg0[551] = 1;
    arg0[552] = 0;
    arg0[553] = 0;
    arg0[554] = 1;
    arg0[555] = 0;
    arg0[556] = 0;
    arg0[557] = 0;
    arg0[558] = 100;
    arg0[559] = 0;
    arg0[560] = 0;
    return arg0;
}
#pragma scheduling on
/* Same execution as sim_unit_entity_init_alt (identical constructor/init sequence). The C below is
 * execution-equivalent to the target; the only diff is MWCC scheduling of the return-value
 * move relative to the final byte store. */
void *sim_unit_entity_init(u8 *arg0, s32 arg1, void *arg2) {
    void sim_entity_construct(void *, s32, void *);
    void sim_magic_influenced_unit_stats_init(void *, void *);
    void *get_current_ref(void);
    void pair_vec_init(void *, s32);
    void magic_ref_list_init(void *, s32);
    void gfx_list_init(void *, void *, s32, s32);
    void init_byte_board_pos(void *, s8, s8);
    extern M2C_UNK sim_unit_vtable;
    extern M2C_UNK data_02149748;
    struct P2 { u8 a, b; };
    u8 *p;

    sim_entity_construct(arg0, arg1, arg2);
    *(void **)arg0 = &sim_unit_vtable;
    *(void **)(arg0 + 352) = arg2;
    sim_magic_influenced_unit_stats_init(arg0 + 356, arg2);
    *(s32 *)(arg0 + 404) = 0;
    *(s32 *)(arg0 + 408) = 0;
    *(s32 *)(arg0 + 412) = 0;
    p = *(u8 **)(*(u8 **)(arg0 + 352) + 8);
    *(u16 *)(arg0 + 416) = *(u16 *)(p + 98);
    *(u16 *)(arg0 + 418) = *(u16 *)(*(u8 **)(*(u8 **)(arg0 + 352) + 8) + 100);
    *(s32 *)(arg0 + 420) = 0;
    init_byte_board_pos(arg0 + 424, 0, 0);
    *(struct P2 *)(arg0 + 432) = *(struct P2 *)get_current_ref();
    pair_vec_init(arg0 + 436, 1);
    pair_vec_init(arg0 + 460, 1);
    magic_ref_list_init(arg0 + 484, 1);
    gfx_list_init(arg0 + 508, &data_02149748, 123, 1);
    *(s32 *)(arg0 + 544) = 0;
    *(u16 *)(arg0 + 548) = 16;
    arg0[550] = 1;
    arg0[551] = 1;
    arg0[552] = 0;
    arg0[553] = 0;
    arg0[554] = 1;
    arg0[555] = 0;
    arg0[556] = 0;
    arg0[557] = 0;
    arg0[558] = 100;
    arg0[559] = 0;
    /* Same initialization and execution as sim_unit_entity_init_alt. */
    arg0[560] = 0;
    return arg0;
}
#pragma scheduling on
/* Resolves a unit move to a grid tile: validates the requested position, resolves
 * the unit at the resulting pair, updates its value, then either places the unit
 * (with follow-up events/animation) or cancels and restores the current pair.
 * The result pair is written to resultPair.  The "kind 7..19" classification switch
 * below is the SAME execution as the one in func_0205f124 and in the combat unit
 * state machine (sim_combat_unit_run_state_machine).
 */
void sim_unit_move_to_valid_tile(u8 *resultPair, void *actor, void *request, void *targetPos, u8 fixedValue, u16 *candidatePair, u8 alternateMode, u32 moveFlags) {
    extern void *data_02154fac;
    extern u8 g_default_pos_pair[];
    extern M2C_UNK g_field_manager;
    extern void *g_entity_manager;
    extern M2C_UNK data_02149748;
    void *get_current_ref(void);
    void *get_unit_board_pos(void *, s32);
    void *get_selected_unit(s32);
    struct Pair {
        u8 a, b;
    };
    s32 Entity_AttackAndRemove(void *, struct Pair);
    u8 *pairPtr, *unit, *otherUnit;
    u8 workBuf[76];
    s32 targetReserved;
    u32 checkResult;
    if (!produce_target_has_inventory_space(request)) {
        pairPtr = get_current_ref();
        *(struct Pair *)resultPair = *(struct Pair *)pairPtr;
        return;
    }
    copy_byte_board_pos(workBuf + 44, targetPos);
    make_tile_pos_signature(workBuf + 36, data_02154fac, targetPos);
    if (*((u8 *)*(void **)((u8 *)actor + 4) + 24))
        func_02057b10(workBuf + 12, workBuf + 36, g_default_pos_pair);
    if (!alternateMode) {
        if (!occ_grid_location_matcher_20718(*(void **)&g_field_manager, 0, actor, workBuf + 44, 6, workBuf + 36, 1, 0, moveFlags)) {
            pairPtr = get_current_ref();
            *(struct Pair *)resultPair = *(struct Pair *)pairPtr;
            return;
        }
    }
    if (!occ_grid_location_matcher_20718(g_field_manager, 0, actor, workBuf + 44, 1, workBuf + 36, 1, 0, moveFlags)) {
        pairPtr = get_current_ref();
        *(struct Pair *)resultPair = *(struct Pair *)pairPtr;
        return;
    }
    if (alternateMode && (workBuf[48] != ((u8 *)targetPos)[4] || workBuf[49] != ((u8 *)targetPos)[5])) {
        pairPtr = get_current_ref();
        *(struct Pair *)resultPair = *(struct Pair *)pairPtr;
        return;
    }
    sim_entity_pair_reserve(workBuf, g_entity_manager, actor, request);
    workBuf[2] = workBuf[0];
    workBuf[3] = workBuf[1];
    unit = get_selected_unit((s32)(workBuf + 2));
    if (unit) {
        if (fixedValue)
            sim_unit_value_update(unit, 1);
        else
            sim_unit_value_update(unit, *(u16 *)(*(u8 **)(*(u8 **)(unit + 352) + 8) + 98));
        targetReserved = 0;
        init_byte_board_pos(workBuf + 28, 0, 0);
        *(s32 *)(workBuf + 8) = 0;
        *(s32 *)(workBuf + 4) = 0;
        vector2f_init_xy(workBuf + 64, workBuf + 8, workBuf + 4);
        otherUnit = 0;
        checkResult = same_unit_ref(candidatePair, get_current_ref()) ? 0 : 1;
        if (checkResult) {
            otherUnit = get_selected_unit((s32)candidatePair);
            copy_byte_board_pos(workBuf + 20, get_unit_board_pos(otherUnit, 0));
            fx_pos_init_from_entity(workBuf + 52, get_unit_world_pos(otherUnit, 0));
            if (func_0205b2fc(unit, candidatePair, 1))
                targetReserved = 1;
            else {
                sim_unit_release_query_and_marker(unit);
                pairPtr = get_current_ref();
                workBuf[2] = pairPtr[0];
                workBuf[3] = pairPtr[1];
            }
        }
        if (sim_entity_try_place(unit, workBuf + 44, 0, moveFlags)) {
            sim_entity_apply_board_pos(unit, workBuf + 44, moveFlags);
            sim_unit_update_hint(unit + 4);
            if (!fixedValue) {
#pragma cplusplus on
                ((Object_020a6fe8 *)unit)->method6();
#pragma cplusplus reset
            }
            pairPtr = (u8 *)rng_get_context();
            *(u32 *)(unit + 412) = *(u32 *)(pairPtr + 2228);
            sim_unit_post_move_kind_dispatch(unit);
#pragma cplusplus on
            ((Object_020a6fe8 *)unit)->method4();
#pragma cplusplus reset
            /* same kind 7..19 classification as func_0205f124 and the combat state machine */
            switch (*(u8 *)(*(u8 **)(*(u8 **)(unit + 352) + 8) + 92)) {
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
                checkResult = 1;
                break;
            default:
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
                checkResult = 0;
                break;
            }
            if (!checkResult)
                get_other_team_state(request);
        } else {
            if (targetReserved) {
                if (Entity_AttackAndRemove(unit, *(struct Pair *)candidatePair)) {
                    if (sim_entity_try_place(otherUnit, workBuf + 28, 0, 0))
                        sim_entity_apply_board_pos(otherUnit, workBuf + 28, 0);
                    sim_entity_set_position_fx(otherUnit, workBuf + 64, &data_02149748, 291, 0);
                } else
                    sim_unit_release_query_and_marker(otherUnit);
            }
            sim_unit_release_query_and_marker(unit);
            pairPtr = get_current_ref();
            workBuf[2] = pairPtr[0];
            workBuf[3] = pairPtr[1];
        }
    }
    *(struct Pair *)resultPair = *(struct Pair *)(workBuf + 2);
}

/* Sim-unit vtable slot 04: an intentional no-op. The unit overrides the base
 * sim-entity hooks it needs (slot 00/01 destructors and slot 04) and leaves this
 * entry with a bare `bx lr` body.
 * SAME EXECUTION (byte-identical): sim_gate_slot_07, sim_bridge_slot_04 and
 * sim_assist_structure_entity_command_slot_05 are the same empty parameterless
 * no-op. */
void sim_unit_slot_04(void) {
}

/* Destructor / child-cleanup (vtable slot 00) of a sim unit: reinstall the sim-unit
 * vtable, drain and release its particle-effect and visual-effect id lists, then clear
 * the ref/pointer arrays and magic-influence stats.  NOTE (same execution): this body
 * is identical to sim_entity_cleanup_children and matches sim_unit_slot_01 except for
 * that slot's trailing effect_free call. */
void *sim_unit_slot_00(void *unit) {
    M2C_UNK sim_entity_cleanup_common(void *);
    M2C_UNK sim_magic_influenced_unit_stats_destructor_noop(void *);
    M2C_UNK particle_effect_finish_by_id(void *, s32);
    M2C_UNK effect_destroy_by_id(void *, s32);
    M2C_UNK array_entity_ref_slot_00(void *);
    M2C_UNK magic_ref_list_destroy(void *);
    s32 int_vector_erase_at(void **, M2C_UNK);
    M2C_UNK ptr_array_slot_00(void *);
    extern M2C_UNK sim_unit_vtable;
    void *particleIds;
    void *effectIds;

    M2C_FIELD(unit, M2C_UNK **, 0) = &sim_unit_vtable;
    particleIds = *(void **)((s8 *)unit + SIM_UNIT_PARTICLE_IDS);
    if (particleIds != NULL) {
        if (*(s32 *)((s8 *)particleIds + 8) != 0) {
            do {
                particle_effect_finish_by_id(unit, int_vector_erase_at(*(void ***)((s8 *)unit + SIM_UNIT_PARTICLE_IDS), 0));
            } while (*(s32 *)((s8 *)*(void **)((s8 *)unit + SIM_UNIT_PARTICLE_IDS) + 8) != 0);
        }
        if (*(void **)((s8 *)unit + SIM_UNIT_PARTICLE_IDS) != NULL) {
            void (**vtable)(void *) = *(void (***)(void *)) * (void **)((s8 *)unit + SIM_UNIT_PARTICLE_IDS);
            vtable[1](*(void **)((s8 *)unit + SIM_UNIT_PARTICLE_IDS));
        }
    }
    effectIds = *(void **)((s8 *)unit + SIM_UNIT_EFFECT_IDS);
    if (effectIds != NULL) {
        if (*(s32 *)((s8 *)effectIds + 8) != 0) {
            do {
                effect_destroy_by_id(unit, int_vector_erase_at(*(void ***)((s8 *)unit + SIM_UNIT_EFFECT_IDS), 0));
            } while (*(s32 *)((s8 *)*(void **)((s8 *)unit + SIM_UNIT_EFFECT_IDS) + 8) != 0);
        }
        if (*(void **)((s8 *)unit + SIM_UNIT_EFFECT_IDS) != NULL) {
            void (**vtable)(void *) = *(void (***)(void *)) * (void **)((s8 *)unit + SIM_UNIT_EFFECT_IDS);
            vtable[1](*(void **)((s8 *)unit + SIM_UNIT_EFFECT_IDS));
        }
    }
    ptr_array_slot_00((s8 *)unit + SIM_UNIT_PTR_ARRAY);
    magic_ref_list_destroy((s8 *)unit + SIM_UNIT_INFLUENCE_REFS);
    array_entity_ref_slot_00((s8 *)unit + SIM_UNIT_ENTITY_REFS_B);
    array_entity_ref_slot_00((s8 *)unit + SIM_UNIT_ENTITY_REFS_A);
    sim_magic_influenced_unit_stats_destructor_noop((s8 *)unit + SIM_UNIT_MAGIC_STATS);
    sim_entity_cleanup_common(unit);
    return unit;
}

/* Destructor (vtable slot 01) of a sim unit: reinstall the sim-unit vtable, drain
 * and release its particle-effect and visual-effect id lists, clear the ref/pointer
 * arrays and magic-influence stats, then free the unit.
 * NOTE (same execution): sim_unit_slot_00 and sim_entity_cleanup_children run the identical
 * drain/release/cleanup sequence; slot_01 is the only variant that frees the unit. */
void *sim_unit_slot_01(void *unit) {
    M2C_UNK effect_free(void *);
    M2C_UNK sim_entity_cleanup_common(void *);
    M2C_UNK sim_magic_influenced_unit_stats_destructor_noop(void *);
    M2C_UNK particle_effect_finish_by_id(void *, s32);
    M2C_UNK effect_destroy_by_id(void *, s32);
    M2C_UNK array_entity_ref_slot_00(void *);
    M2C_UNK magic_ref_list_destroy(void *);
    s32 int_vector_erase_at(void **, M2C_UNK);
    M2C_UNK ptr_array_slot_00(void *);
    extern M2C_UNK sim_unit_vtable;
    void *particleIds;
    void *effectIds;

    M2C_FIELD(unit, M2C_UNK **, 0) = &sim_unit_vtable;
    particleIds = *(void **)((s8 *)unit + SIM_UNIT_PARTICLE_IDS);
    if (particleIds != NULL) {
        if (*(s32 *)((s8 *)particleIds + 8) != 0) {
            do {
                particle_effect_finish_by_id(unit, int_vector_erase_at(*(void ***)((s8 *)unit + SIM_UNIT_PARTICLE_IDS), 0));
            } while (*(s32 *)((s8 *)*(void **)((s8 *)unit + SIM_UNIT_PARTICLE_IDS) + 8) != 0);
        }
        if (*(void **)((s8 *)unit + SIM_UNIT_PARTICLE_IDS) != NULL) {
            void (**vtable)(void *) = *(void (***)(void *)) * (void **)((s8 *)unit + SIM_UNIT_PARTICLE_IDS);
            vtable[1](*(void **)((s8 *)unit + SIM_UNIT_PARTICLE_IDS));
        }
    }
    effectIds = *(void **)((s8 *)unit + SIM_UNIT_EFFECT_IDS);
    if (effectIds != NULL) {
        if (*(s32 *)((s8 *)effectIds + 8) != 0) {
            do {
                effect_destroy_by_id(unit, int_vector_erase_at(*(void ***)((s8 *)unit + SIM_UNIT_EFFECT_IDS), 0));
            } while (*(s32 *)((s8 *)*(void **)((s8 *)unit + SIM_UNIT_EFFECT_IDS) + 8) != 0);
        }
        if (*(void **)((s8 *)unit + SIM_UNIT_EFFECT_IDS) != NULL) {
            void (**vtable)(void *) = *(void (***)(void *)) * (void **)((s8 *)unit + SIM_UNIT_EFFECT_IDS);
            vtable[1](*(void **)((s8 *)unit + SIM_UNIT_EFFECT_IDS));
        }
    }
    ptr_array_slot_00((s8 *)unit + SIM_UNIT_PTR_ARRAY);
    magic_ref_list_destroy((s8 *)unit + SIM_UNIT_INFLUENCE_REFS);
    array_entity_ref_slot_00((s8 *)unit + SIM_UNIT_ENTITY_REFS_B);
    array_entity_ref_slot_00((s8 *)unit + SIM_UNIT_ENTITY_REFS_A);
    sim_magic_influenced_unit_stats_destructor_noop((s8 *)unit + SIM_UNIT_MAGIC_STATS);
    sim_entity_cleanup_common(unit);
    effect_free(unit);
    return unit;
}

void *sim_entity_cleanup_children(void *entity) {
    M2C_UNK sim_entity_cleanup_common(void *);
    M2C_UNK sim_magic_influenced_unit_stats_destructor_noop(void *);
    M2C_UNK particle_effect_finish_by_id(void *, s32);
    M2C_UNK effect_destroy_by_id(void *, s32);
    M2C_UNK array_entity_ref_slot_00(void *);
    M2C_UNK magic_ref_list_destroy(void *);
    s32 int_vector_erase_at(void **, M2C_UNK);
    M2C_UNK ptr_array_slot_00(void *);
    extern M2C_UNK sim_unit_vtable;
    void *particleIds;
    void *effectIds;

    /* Shared child-container destructor for sim units, bridges and gates:
     * reinstall the sim-unit vtable, drain and release the particle-effect and
     * visual-effect id lists, clear the ref/pointer arrays and magic stats, then
     * run the common entity cleanup.  NOTE (same execution): this body is
     * identical to sim_unit_slot_00 and matches sim_unit_slot_01 except for that
     * slot's trailing effect_free call. */
    M2C_FIELD(entity, M2C_UNK **, 0) = &sim_unit_vtable;
    particleIds = *(void **)((s8 *)entity + SIM_UNIT_PARTICLE_IDS);
    if (particleIds != NULL) {
        if (*(s32 *)((s8 *)particleIds + 8) != 0) {
            do {
                particle_effect_finish_by_id(entity, int_vector_erase_at(*(void ***)((s8 *)entity + SIM_UNIT_PARTICLE_IDS), 0));
            } while (*(s32 *)((s8 *)*(void **)((s8 *)entity + SIM_UNIT_PARTICLE_IDS) + 8) != 0);
        }
        if (*(void **)((s8 *)entity + SIM_UNIT_PARTICLE_IDS) != NULL) {
            void (**vtable)(void *) = *(void (***)(void *)) * (void **)((s8 *)entity + SIM_UNIT_PARTICLE_IDS);
            vtable[1](*(void **)((s8 *)entity + SIM_UNIT_PARTICLE_IDS));
        }
    }
    effectIds = *(void **)((s8 *)entity + SIM_UNIT_EFFECT_IDS);
    if (effectIds != NULL) {
        if (*(s32 *)((s8 *)effectIds + 8) != 0) {
            do {
                effect_destroy_by_id(entity, int_vector_erase_at(*(void ***)((s8 *)entity + SIM_UNIT_EFFECT_IDS), 0));
            } while (*(s32 *)((s8 *)*(void **)((s8 *)entity + SIM_UNIT_EFFECT_IDS) + 8) != 0);
        }
        if (*(void **)((s8 *)entity + SIM_UNIT_EFFECT_IDS) != NULL) {
            void (**vtable)(void *) = *(void (***)(void *)) * (void **)((s8 *)entity + SIM_UNIT_EFFECT_IDS);
            vtable[1](*(void **)((s8 *)entity + SIM_UNIT_EFFECT_IDS));
        }
    }
    ptr_array_slot_00((s8 *)entity + SIM_UNIT_PTR_ARRAY);
    magic_ref_list_destroy((s8 *)entity + SIM_UNIT_INFLUENCE_REFS);
    array_entity_ref_slot_00((s8 *)entity + SIM_UNIT_ENTITY_REFS_B);
    array_entity_ref_slot_00((s8 *)entity + SIM_UNIT_ENTITY_REFS_A);
    sim_magic_influenced_unit_stats_destructor_noop((s8 *)entity + SIM_UNIT_MAGIC_STATS);
    sim_entity_cleanup_common(entity);
    return entity;
}

s32 produce_target_has_inventory_space(s32 unusedArg, void *targetRef) {
    u32 inventory_count_free_in_category(s32, u8);
    s32 get_other_team_state(void);
    s32 teamState;

    /* Returns 1 when the current team still has a free inventory slot in the
     * produced item's category (PRODUCE_TARGET_INFO -> PRODUCE_PRODUCT_CATEGORY),
     * so production may go ahead; 0 when there is no team or no free slot.
     * NOTE (same execution): the produce-unit capacity check in main_02067C50.c
     * and the shop usability check in main_020D9E64.c make the same free-slot test. */
    teamState = get_other_team_state();
    if (teamState != 0) {
        if (inventory_count_free_in_category(teamState,
                M2C_FIELD(M2C_FIELD(targetRef, void **, PRODUCE_TARGET_INFO), u8 *, PRODUCE_PRODUCT_CATEGORY)) < 1) {
            return 0;
        }
    }
    return 1;
}

/* Read a unit's countable flag: 1 while the unit may be counted toward a
 * category. */
u8 sim_entity_get_countable_flag(void *entity) {
    return M2C_FIELD(entity, u8 *, SIM_ENT_COUNTABLE_FLAG);
}

void func_0205df94(void *entity, s32 markApplied) {
    void sim_dir_effect_remove_query_position(s32, Vec2b);
    void sim_dir_effect_add_query_pos(s32, Vec2b);
    extern s32 g_item_ref_list;

    /* Header alias: unit_set_countable.  Unregister the unit's query position from the
     * team direction-effect ref list, set its countable flag to (markApplied == 0), then
     * re-register the position so the effect's per-position bookkeeping is rebuilt with
     * the new flag.  NOTE (same execution): no byte-identical twin; unit_set_faction
     * performs the same remove/flag/add sequence but also applies a team ref and hint update. */
    sim_dir_effect_remove_query_position(g_item_ref_list, *(Vec2b *)((u8 *)entity + SIM_ENT_UNIT_REF));
    *(u8 *)((s8 *)entity + SIM_ENT_COUNTABLE_FLAG) = (markApplied == 0);
    sim_dir_effect_add_query_pos(g_item_ref_list, *(Vec2b *)((u8 *)entity + SIM_ENT_UNIT_REF));
}

/* When a unit's neighbour-mask word has its resolve-pending bit set, probe the
 * four orthogonal tiles around the unit for another unit of the same team and
 * store the resulting direction mask.  No byte-for-byte twin is known. */
u16 sim_unit_resolve_adjacent_team_mask(void *arg0) {
    void *get_unit_board_pos(void *, M2C_UNK);
    M2C_UNK field_query_adjacent_unit_tile_cat19(s32, M2C_UNK *, M2C_UNK *);
    u8 *get_selected_unit_resource(M2C_UNK *);
    s32 queried_unit_has_category_b(M2C_UNK *);
    extern AdjacentTileOffset g_adjacent_tile_offsets[];
    extern s32 g_field_manager;
    struct {
        s32 result;
        u8 pos[8];
    } query;
    u16 mask, flags, prevMask;
    s32 field;
    void *unitPos;
    s32 dir, fallbackDir;
    u8 *teamRef;
    u32 dx, dy;
    u8 x, y;
    flags = M2C_FIELD(arg0, u16 *, SIM_ENT_ADJACENT_MASK);
    if (flags & SIM_ADJACENT_RESOLVE_PENDING) {
        mask = 0;
        prevMask = flags & ~SIM_ADJACENT_RESOLVE_PENDING;
        field = g_field_manager;
        unitPos = get_unit_board_pos(arg0, 0);
        dir = 0;
        do {
            x = M2C_FIELD(unitPos, u8 *, BOARD_POS_TILE_X);
            dx = g_adjacent_tile_offsets[dir].dx;
            y = M2C_FIELD(unitPos, u8 *, BOARD_POS_TILE_Y);
            dy = g_adjacent_tile_offsets[dir].dy;
            init_byte_board_pos(query.pos, (u8)(dx + x), (u8)(dy + y));
            field_query_adjacent_unit_tile_cat19(field, &query.result, query.pos);
            if (queried_unit_has_category_b(&query.result)) {
                teamRef = get_selected_unit_resource(&query.result);
                if (*teamRef == M2C_FIELD(arg0, u8 *, SIM_ENT_TEAM_REF))
                    mask |= 1 << dir;
            }
            dir++;
        } while (dir < SIM_ADJACENT_DIR_COUNT);
        mask |= prevMask & ~8;
        if (mask == 0) {
            fallbackDir = 0;
        find_fallback:
            if (prevMask & (1 << fallbackDir)) {
                if (fallbackDir == 3)
                    mask = 2;
                else
                    mask = 1 << fallbackDir;
            } else {
                fallbackDir++;
                if (fallbackDir < SIM_ADJACENT_DIR_COUNT)
                    goto find_fallback;
            }
        }
        M2C_FIELD(arg0, u16 *, SIM_ENT_ADJACENT_MASK) = mask;
    }
    return M2C_FIELD(arg0, u16 *, SIM_ENT_ADJACENT_MASK);
}

/* Flag a sim unit's adjacent-team mask for a rescan: set the
 * SIM_ADJACENT_RESOLVE_PENDING bit on its SIM_ENT_ADJACENT_MASK word.
 * NOTE (same execution): no byte-identical twin; sim_mark_adjacent_units_for_rescan
 * calls this for each orthogonal neighbour when a unit is placed or moved, and
 * sim_unit_resolve_adjacent_team_mask later clears the pending bit and recomputes
 * the four-direction team mask. */
void sim_unit_request_adjacent_rescan(void *unit) {
    M2C_FIELD(unit, u16 *, SIM_ENT_ADJACENT_MASK) = (u16)(M2C_FIELD(unit, u16 *, SIM_ENT_ADJACENT_MASK) | SIM_ADJACENT_RESOLVE_PENDING);
}

void sim_unit_track_particle_effect(void *unit, M2C_UNK effectId) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    s32 array_u32_init(s32, M2C_UNK);
    M2C_UNK int_vector_push(s32, M2C_UNK);
    extern M2C_UNK g_sim_effect_alloc_tag;
    s32 effectIds;

    /* Lazily create the unit's particle-effect id vector (SIM_UNIT_PARTICLE_IDS)
     * as a one-element array_u32_init effect, then append an id to it.
     * NOTE (same execution): entity_track_effect is this identical allocate-then-push
     * sequence on SIM_UNIT_EFFECT_IDS (+408) with a different effect id. */
    if (M2C_FIELD(unit, s32 *, SIM_UNIT_PARTICLE_IDS) == 0) {
        effectIds = effect_alloc(24, &g_sim_effect_alloc_tag, 449);
        if (effectIds != 0) {
            effectIds = array_u32_init(effectIds, 1);
        }
        M2C_FIELD(unit, s32 *, SIM_UNIT_PARTICLE_IDS) = effectIds;
    }
    int_vector_push(M2C_FIELD(unit, s32 *, SIM_UNIT_PARTICLE_IDS), effectId);
}

M2C_UNK particle_effect_finish_by_id(void *entity, s32 effectId) {
    void *particle_effect_find_by_id(s32);
    void particle_effect_set_param(void *, u32, s32);
    void *effect;

    /* Finish the particle effect tracked under effectId by setting its status-32
     * pass-through flag, which makes particle_effect_update report it as done; an
     * unknown id is ignored. NOTE (same execution): sim_magic_influence_clear_particle_param
     * runs the same find-then-set-param with value -1, and this is the particle-effect
     * twin of effect_destroy_by_id in the unit-cleanup loops. */
    effect = particle_effect_find_by_id(effectId);
    if (effect == NULL) {
        return;
    }
    particle_effect_set_param(effect, PEP_STATUS_32, 0);
}

void entity_track_effect(void *entity, M2C_UNK effectId) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    s32 array_u32_init(s32, M2C_UNK);
    M2C_UNK int_vector_push(s32, M2C_UNK);
    extern M2C_UNK g_sim_effect_alloc_tag;
    s32 effectIds;

    /* Lazily create the entity's visual-effect id vector (SIM_UNIT_EFFECT_IDS)
     * as a one-element array_u32_init effect, then append an id to it.
     * NOTE (same execution): sim_unit_track_particle_effect is this identical
     * allocate-then-push sequence on SIM_UNIT_PARTICLE_IDS (+404), differing only
     * in the container offset and allocation call-site id. */
    if (M2C_FIELD(entity, s32 *, SIM_UNIT_EFFECT_IDS) == 0) {
        effectIds = effect_alloc(24, &g_sim_effect_alloc_tag, 473);
        if (effectIds != 0) {
            effectIds = array_u32_init(effectIds, 1);
        }
        M2C_FIELD(entity, s32 *, SIM_UNIT_EFFECT_IDS) = effectIds;
    }
    int_vector_push(M2C_FIELD(entity, s32 *, SIM_UNIT_EFFECT_IDS), effectId);
}

/* Return the entity's visual-effect id vector (SIM_UNIT_EFFECT_IDS, a growable
 * s32 array laid out as EFFECT_ID_LIST_ITEMS/EFFECT_ID_LIST_COUNT), or NULL if
 * the entity has no live effects. */
s32 entity_get_effect_list(void *entity) {
    return M2C_FIELD(entity, s32 *, SIM_UNIT_EFFECT_IDS);
}

M2C_UNK effect_destroy_by_id(void *entity, s32 effectId) {
    void *effect_find_by_id(s32 id);
    void *effect;

    /* Find the live effect with this id and release it through vtable slot
     * EFFECT_VTABLE_DESTROY; the owning entity argument is unused.
     * NOTE (same execution): menu_entry_destroy_and_free runs the identical
     * effect_find_by_id + EFFECT_VTABLE_DESTROY release on its sprite resource. */
    effect = effect_find_by_id(effectId);
    if (effect == NULL) {
        return;
    }
    (*(void (**)(void *))(*(s32 *)effect + EFFECT_VTABLE_DESTROY))(effect);
}
