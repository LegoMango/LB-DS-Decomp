/* 32 functions from 0x02055B34 to 0x02056A74 (main), found by ds-decomp. */
#include "common.h"

/* The byte-pair board position is the shared Vec2b type. */
typedef Vec2b Func02055cdcPair;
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
/* The actor/unit a simulation seeker tracks. Its vtable method (slot 2)
 * yields a scalar folded into the seeker's direction vector. */
struct SimSeekerActor {
    virtual void f0();
    virtual void f1();
    virtual s32 *method();
};
#pragma cplusplus off

#pragma cplusplus on
extern "C" void sim_direct_vector_seeker_update(void *seeker, void **actor, M2C_UNK target) {
    /* Direct-vector seeker step: build a fixed-point direction from the target,
     * scale it into the seeker's x/y velocity at +32/+36, fold in the actor's
     * vtable value, turn the actor toward +28 and clear the mode flag at +24.
     * NOTE: sim_seeker_step's align-to-tile seeker shares the same layout and
     * step tail; only the cell/collision flags differ. */
    M2C_UNK fx_copy(s32, s32 *);
    M2C_UNK fx_mul12_scale_in_place_and_out(M2C_UNK *, s32 *, s32 *);
    M2C_UNK fx_scale_base_init(s32 *);
    M2C_UNK fx_mul12_scale_whole_in_place(M2C_UNK *, s32 *, M2C_UNK);
    M2C_UNK fx_vec2_scale(M2C_UNK *, s32 *);
    M2C_UNK set_unit_facing(void **, s32);
    M2C_UNK fx_pos_init_from_entity(M2C_UNK *, M2C_UNK);
    M2C_UNK vec2_normalize(M2C_UNK *);
    s32 dirY;
    s32 dirX;
    M2C_UNK dirVec;
    s32 scaleBase;
    s32 scaleCopy;
    M2C_UNK scaledYOut;
    M2C_UNK scaledXOut;
    M2C_UNK scaledYOut2;
    s32 actorValue;
    s32 velY;
    s32 velX;

    fx_pos_init_from_entity(&dirVec, target);
    fx_scale_base_init(&scaleBase);
    scaleCopy = scaleBase;
    fx_mul12_scale_in_place_and_out(&scaledYOut, &dirY, &scaleCopy);
    vec2_normalize(&dirVec);
    fx_mul12_scale_whole_in_place(&scaledXOut, &dirX, FX_SPEED_X_MUL);
    fx_mul12_scale_whole_in_place(&scaledYOut2, &dirY, FX_SPEED_Y_MUL);
    actorValue = *((SimSeekerActor *)actor)->method();
    fx_vec2_scale(&dirVec, &actorValue);
    velX = dirX;
    fx_copy((s32)((u8 *)seeker + SIM_SEEKER_VEL_X), &velX);
    velY = dirY;
    fx_copy((s32)((u8 *)seeker + SIM_SEEKER_VEL_Y), &velY);
    set_unit_facing(actor, (s32)((u8 *)seeker + SIM_SEEKER_FACING_SRC));
    M2C_FIELD(seeker, s8 *, SIM_SEEKER_MODE_FLAG) = 0;
}
#pragma cplusplus off
/* Deleting destructor (vtable slot 01) for a direct-vector seeker: release the
 * seeker block with effect_free and return the same pointer to the caller.
 * NOTE (same execution): byte-identical to unit_container_effect_delete,
 * movie_vram_transfer_slot_01, sim_unload_action_slot_01, sim_seeker_base_slot_01
 * and cxxabiv1_vmi_class_type_info_slot_00, all of which free their block and
 * return it unchanged. */
s32 sim_direct_vector_seeker_delete(s32 seeker) {
    M2C_UNK effect_free();
    effect_free();
    return seeker;
}

/* Install the shared simulation seeker base: the base vtable, the caller's target
 * reference, a zeroed target tile pair and a fresh empty action-descriptor pair.
 * Every concrete seeker constructor calls this before overwriting the vtable.
 * NOTE (same execution): the base-init opening is shared with sim_arc_seeker_init
 * and the align-to-tile/direct-vector constructors; no other function writes this
 * exact set of base fields. */
void *sim_seeker_base_init(void *seeker, s32 target_ref) {
    M2C_UNK vector2u8_init(void *);
    M2C_UNK copy_byte_board_pos(void *, M2C_UNK *);
    extern M2C_UNK g_sim_seeker_base_vtable;
    extern M2C_UNK empty_action_desc;
    M2C_FIELD(seeker, M2C_UNK **, SIM_SEEKER_VTABLE) = &g_sim_seeker_base_vtable;
    M2C_FIELD(seeker, s32 *, SIM_SEEKER_TARGET_REF) = target_ref;
    vector2u8_init(seeker + SIM_SEEKER_TARGET_PAIR);
    copy_byte_board_pos(seeker + SIM_SEEKER_START_PAIR, &empty_action_desc);
    return seeker;
}

/* Resolve the entity reference held by an action or event record to the entity
 * block it names: the referenced record starts 16 bytes before the entity.
 * NOTE (same execution): byte-identical to unit_stats_stat_16_addr, which also
 * returns arg + 16. */
s32 sim_action_get_referenced_entity(s32 entityRef) {
    return entityRef + 16;
}

#pragma cplusplus on
/* Cache the tracked target's board tile on a simulation seeker: when the target
 * moves to a different tile, copy the new tile and call the seeker's vtable
 * slot 3 re-arm hook, which clears its mode flag so the next step recomputes
 * the seek direction.
 * NOTE (same execution): no byte-identical twin; the seeker slot_02 handlers
 * that call this share the compare/copy shape but pass different step flags. */
extern "C" void sim_seeker_sync_target_tile(void *seeker, void *target) {
    volatile u8 *cached = (u8 *)seeker;
    volatile u8 *tracked = (u8 *)target;
    if (cached[SIM_SEEKER_TARGET_TILE_X] == tracked[BOARD_POS_TILE_X] &&
        cached[SIM_SEEKER_TARGET_TILE_Y] == tracked[BOARD_POS_TILE_Y])
        return;
    cached[SIM_SEEKER_TARGET_TILE_X] = tracked[BOARD_POS_TILE_X];
    cached[SIM_SEEKER_TARGET_TILE_Y] = tracked[BOARD_POS_TILE_Y];
    ((SimSeeker *)seeker)->rearm();
}
#pragma cplusplus off
/* Simulation-seeker base deleting destructor (vtable slot 01): free the effect
 * block handed in (r0 still holds it at the call) and return that same handle.
 * NOTE (same execution): byte-identical to sim_unload_action_slot_01,
 * unit_container_effect_delete, movie_vram_transfer_slot_01 and
 * cxxabiv1_vmi_class_type_info_slot_00. */
s32 sim_seeker_base_slot_01(s32 container) {
    effect_free();
    return container;
}

/* Non-deleting release hook (simulation seeker base vtable slot 00): the seeker
 * base owns no resources of its own, so releasing it does nothing and the caller
 * keeps the object.
 * NOTE (same execution): the bare `bx lr` body is identical to every other empty
 * release hook, including sim_arc_seeker_slot_00, sim_repair_structure_action_slot_00,
 * sim_move_action_base_slot_00, sim_load_action_release_noop and
 * sim_align_to_tile_seeker_slot_00. */
void sim_seeker_base_slot_00(void) {
}

void *sim_unload_action_init(void *action, s32 commandRef, s32 byteParam) {
    M2C_UNK sim_action_base_init(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_sim_unload_action_vtable;

    /* Construct a queued unload action: seed the shared sim-action base with the issuing
     * command ref, step code 13 and the caller's byte parameter, then install the
     * unload-action vtable and the initial sub-state.
     * NOTE (same execution): the base-init / vtable / sub-state opening is shared with
     * the other sim action constructors; no byte-identical whole-function twin is known. */
    sim_action_base_init(action, commandRef, SIM_UNLOAD_STEP_CODE, byteParam);
    M2C_FIELD(action, M2C_UNK **, SIM_UNLOAD_ACTION_VTABLE) = &g_sim_unload_action_vtable;
    M2C_FIELD(action, s32 *, SIM_UNLOAD_SUBSTATE) = SIM_UNLOAD_INITIAL_RESULT;
    return action;
}

s32 get_current_ref(void);
s32 same_unit_ref(void *, s32);
s32 get_selected_unit(void *);
s32 Entity_AttackAndRemove(s32, Func02055cdcPair);
void sim_action_advance(void *, s32);
#pragma cplusplus on
/* Classify the tile the unload action points at and record the outcome in its
 * sub-state: a set cancel flag wins first, then the acting unit's own tile or a
 * missing unit, then whether a selected unit can be attacked, with a fallback
 * outcome otherwise.  Every decided path advances the action with step code 13.
 * NOTE (same execution): the cancel-flag / sub-state / advance tail is shared
 * with the construct, move and harvest action slots, which use their own codes. */
extern "C" void sim_unload_action_slot_02(void *self, void *data) {
    Vec2b query_pos;
    s32 selected_unit;
    if (((Func02055cdcObject *)self)->check())
        return;
    if (*(u8 *)((u8 *)self + SIM_UNLOAD_CANCEL_FLAG)) {
        *(s32 *)((u8 *)self + SIM_UNLOAD_SUBSTATE) = SIM_UNLOAD_CANCELLED;
        sim_action_advance(self, SIM_UNLOAD_STEP_CODE);
        return;
    }
    query_pos = *(Vec2b *)((u8 *)data + SIM_UNLOAD_QUERY_TILE);
    if (same_unit_ref(&query_pos, get_current_ref())) {
        *(s32 *)((u8 *)self + SIM_UNLOAD_SUBSTATE) = SIM_UNLOAD_NO_UNIT;
        sim_action_advance(self, SIM_UNLOAD_STEP_CODE);
        return;
    }
    selected_unit = get_selected_unit(&query_pos);
    if (!selected_unit) {
        *(s32 *)((u8 *)self + SIM_UNLOAD_SUBSTATE) = SIM_UNLOAD_NO_UNIT;
        sim_action_advance(self, SIM_UNLOAD_STEP_CODE);
        return;
    }
    if (Entity_AttackAndRemove(selected_unit, *(Vec2b *)((u8 *)data + SIM_UNLOAD_ATTACK_TILE))) {
        *(s32 *)((u8 *)self + SIM_UNLOAD_SUBSTATE) = SIM_UNLOAD_OK;
        sim_action_advance(self, SIM_UNLOAD_STEP_CODE);
        return;
    }
    *(s32 *)((u8 *)self + SIM_UNLOAD_SUBSTATE) = SIM_UNLOAD_NO_TARGET;
    sim_action_advance(self, SIM_UNLOAD_STEP_CODE);
}
#pragma cplusplus off
/* Unload-action vtable slot 03: flag this action as cancelled at +17, then
 * forward to the handler at vtable slot 4 (+16), passing the step code along.
 * NOTE (same execution): byte-identical to sim_load_action_slot_03,
 * sim_harvest_action_slot_03 and sim_repair_structure_action_slot_03. */
void sim_unload_action_slot_03(void *action, M2C_UNK stepCode) {
    M2C_FIELD(action, s8 *, SIM_UNLOAD_CANCEL_FLAG) = 1;
    (M2C_FIELD(M2C_FIELD(action, void **, SIM_ACTION_BASE_VTABLE_OFF), M2C_UNK(**)(void *, M2C_UNK), SIM_ACTION_VTABLE_SLOT_04))(action, stepCode);
}

s32 sim_unload_action_slot_04(void *action) {
    /* Validity predicate for a queued unload action: succeeds (returns 1) unless the
     * action is in the mid family with its result still at the initial active code.
     * NOTE (same execution): sim_load_action_slot_04, sim_attack_action_slot_04 and
     * sim_repair_structure_action_slot_04 share this exact shape; only the classifier
     * and the sentinel result code differ (8 attack, 7 repair, 4 unload). */
    if ((classify_queued_action_kind(action) == ACTION_KIND_FAMILY_LOW) ||
        ((classify_queued_action_kind(action) == ACTION_KIND_FAMILY_MID) &&
         (M2C_FIELD(action, s32 *, SIM_UNLOAD_SUBSTATE) != SIM_UNLOAD_INITIAL_RESULT))) {
        return 1;
    }
    return 0;
}

s32 classify_queued_action_kind(void *action) {
    /* Groups a queued action's SIM_ACTION_KIND into a coarse family for validity checks:
     * kind 0 is LOW, kinds 1..4 are MID, everything else is OTHER.
     * NOTE (same execution): get_action_kind_family and classify_action_kind are
     * byte-identical twins that group kinds 1..7 as MID; get_action_type groups yet
     * another range, so none of them is a byte-identical twin of this classifier. */
    switch (M2C_FIELD(action, u32 *, SIM_ACTION_KIND)) {
    case 0:
        return ACTION_KIND_FAMILY_LOW;
    case 1:
    case 2:
    case 3:
    case 4:
        return ACTION_KIND_FAMILY_MID;
    default:
        return ACTION_KIND_FAMILY_OTHER;
    }
}

/* Deleting destructor (vtable slot 01) for a queued unload action: release the
 * action block with effect_free and return the same block pointer to the caller.
 * NOTE (same execution): byte-identical to sim_direct_vector_seeker_delete,
 * sim_seeker_base_slot_01 and unit_container_effect_delete, all of which free
 * their block and return it unchanged. */
s32 sim_unload_action_slot_01(s32 action) {
    effect_free();
    return action;
}

/* Non-deleting release hook (unload-action vtable slot 00): the unload action
 * owns no resources of its own, so releasing it does nothing and the caller keeps
 * the object.
 * SAME EXECUTION: bare `bx lr`, identical to every other empty release hook
 * (sim_seeker_base_slot_00, sim_arc_seeker_slot_00,
 * sim_repair_structure_action_slot_00, sim_move_action_base_slot_00,
 * sim_load_action_release_noop, sim_align_to_tile_seeker_slot_00, ...). */
void sim_unload_action_slot_00(void) {
}

/*
 * Initializes an A* path plotter: runs the shared plotter base initializer,
 * installs the seven-slot sim_astar_plotter vtable, seeds the queued pathfind
 * request and plotter state, and sets up the source board position and the
 * empty step-position vector.
 * NOTE (same execution): the base init sim_sidestep_avoidance_plotter_init seeds the same plotter
 * header used by the sidestep-avoidance plotter; only the vtable and the extra
 * A* fields differ.
 */
void *sim_astar_plotter_init(void *plotter) {
    M2C_UNK sim_sidestep_avoidance_plotter_init();
    M2C_UNK array_vector2u8_init(void *, M2C_UNK);
    M2C_UNK init_byte_board_pos(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_sim_astar_plotter_vtable;
    sim_sidestep_avoidance_plotter_init();
    M2C_FIELD(plotter, M2C_UNK **, 0) = &g_sim_astar_plotter_vtable;
    M2C_FIELD(plotter, s32 *, SIM_ASTAR_PLOTTER_PATH_REQ) = -1;
    M2C_FIELD(plotter, s32 *, SIM_ASTAR_PLOTTER_STATE) = 0;
    init_byte_board_pos(plotter + SIM_ASTAR_PLOTTER_PAIR, 0, 0);
    array_vector2u8_init(plotter + SIM_ASTAR_PLOTTER_VEC, 1);
    return plotter;
}

M2C_UNK **sim_astar_plotter_slot_00(M2C_UNK **plotter) {
    void sim_astar_plotter_cancel_path_request(void *);
    M2C_UNK sim_plotter_base_release_noop(M2C_UNK **);
    M2C_UNK array_vector2u8_slot_00(void *);
    extern M2C_UNK g_sim_astar_plotter_vtable;

    /* Non-deleting destructor (vtable slot 00): reinstall the A* plotter vtable,
     * cancel any queued path request, destroy the step-position vector at +60 and
     * run the no-op base release hook, leaving the plotter block alive.
     * NOTE (same execution): sim_astar_plotter_slot_01 is this same body plus the
     * trailing effect_free; the other simulation plotters' slot_00 destructors
     * share the restore-vtable-then-release skeleton with their own vtables. */
    *plotter = &g_sim_astar_plotter_vtable;
    sim_astar_plotter_cancel_path_request(plotter);
    array_vector2u8_slot_00((void *)((s8 *)plotter + SIM_ASTAR_PLOTTER_VEC));
    sim_plotter_base_release_noop(plotter);
    return plotter;
}

/* A* plotter's deleting destructor (vtable slot 01): reinstall the plotter vtable,
 * cancel any queued path request, destroy the step-position vector at +60, run the
 * no-op base release hook, then free this plotter block.
 * NOTE (same execution): sim_astar_plotter_slot_00 is this same body without the
 * trailing effect_free, and the other simulation plotters' slot_01 destructors
 * share the restore-vtable-then-free skeleton with their own vtables and fields. */
M2C_UNK **sim_astar_plotter_slot_01(M2C_UNK **plotter) {
    void sim_astar_plotter_cancel_path_request(void *);
    M2C_UNK sim_plotter_base_release_noop(M2C_UNK **);
    M2C_UNK array_vector2u8_slot_00(void *);
    extern M2C_UNK g_sim_astar_plotter_vtable;
    *plotter = &g_sim_astar_plotter_vtable;
    sim_astar_plotter_cancel_path_request(plotter);
    array_vector2u8_slot_00((void *)((s8 *)plotter + SIM_ASTAR_PLOTTER_VEC));
    sim_plotter_base_release_noop(plotter);
    effect_free(plotter);
    return plotter;
}

#pragma optimization_level 4
