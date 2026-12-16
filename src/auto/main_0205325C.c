/* 27 functions from 0x0205325C to 0x02053F90 (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
struct Struct_02053bb4 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual s32 m4(M2C_UNK);
    u8 pad[13];
    u8 unk11;
};
/* Readable alias: shared sim-action base (vptr + cancel byte at +17). */
typedef Struct_02053bb4 SimActionBase;
/* Vtable of the actor whose move is being resolved: slot m3 picks the action
 * branch (0 = finished, 1/2 = offer a choice, 3 = hand off to the next step). */
struct SimMoveActorVtbl {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual u32 decideAction(void *, void *);
};
/* Vtable of the tile seeker at SIM_MOVE_SEEKER: slot m2 aligns the actor at
 * the chosen tile (sim_align_to_tile_seeker_slot_02). */
struct SimSeekerVtbl {
    virtual void m0();
    virtual void m1();
    virtual u32 seek(void *, void *);
};
#pragma cplusplus off

/* One tick of a simulation harvest action: clamp the step countdown to the
 * input-driven interval, face the target tile, offer a replacement tile when the
 * current one is blocked, and finish the action when the countdown runs out.
 * The interval helper (three calls) and the unit-position helper (two calls)
 * have the same execution each time; both call sites are kept as in the game. */
void sim_harvest_action_slot_02(void *action, void *unit) {
    s32 sim_harvest_action_tick_interval(void *);
    M2C_UNK sim_action_advance(void *, M2C_UNK);
    M2C_UNK set_unit_aux_state(void *, M2C_UNK);
    void *get_unit_board_pos(s32, M2C_UNK);
    void Hud_SetIconByType(void *, Vec2b, s32);
    void *get_hud_context(void);
    void vector2f_init_xy(void *, void *, void *);
    void set_unit_facing(void *, void *);
    s32 get_pos_tile_type(void *);
    s32 get_current_ref(void);
    void sim_harvest_pick_tile(u8 *, void *, void *);
    M2C_UNK harvest_cmd_decrement_queued_action_ticks(M2C_UNK);
    void sim_harvest_finish_action(void *, void *);
    u8 scratch[36];
    s32 interval;
    void *obj;
    void *tmp;
    void *taskObj;
    u8 *currentTile;
    M2C_FIELD(action, s32 *, SIM_HARVEST_TICKS_ELAPSED)++;
    if (M2C_FIELD(action, s32 *, SIM_HARVEST_TICKS_LEFT) > sim_harvest_action_tick_interval(unit))
        M2C_FIELD(action, s32 *, SIM_HARVEST_TICKS_LEFT) = sim_harvest_action_tick_interval(unit);
    if (M2C_FIELD(action, u8 *, SIM_HARVEST_CANCEL_FLAG)) {
        if (M2C_FIELD(action, s32 *, SIM_HARVEST_TICKS_LEFT)) {
            M2C_FIELD(action, s32 *, SIM_HARVEST_TICKS_LEFT) = 0;
            M2C_FIELD(action, s32 *, SIM_HARVEST_SUBSTATE) = 3;
            sim_action_advance(action, 8);
        }
        return;
    }
    interval = sim_harvest_action_tick_interval(unit);
    if (M2C_FIELD(action, s32 *, SIM_HARVEST_TICKS_LEFT) == interval)
        M2C_FIELD(action, s32 *, SIM_HARVEST_SUBSTATE) = 0;
    set_unit_aux_state(unit, 2);
    obj = M2C_FIELD(unit, void **, 12);
    if (obj) {
        taskObj = ((void **)M2C_FIELD(obj, void **, 4))[M2C_FIELD(obj, s32 *, 36)];
        if (((s32 (*)(void *))M2C_FIELD(M2C_FIELD(taskObj, void **, 0), void **, 20))(taskObj) == 4 &&
            (u32)(M2C_FIELD(action, s32 *, SIM_HARVEST_TICKS_ELAPSED) - M2C_FIELD(action, s32 *, SIM_HARVEST_LAST_PROMPT)) > 15) {
            Hud_SetIconByType(get_hud_context(), *(Vec2b *)((u8 *)unit + 220), 2);
            M2C_FIELD(action, s32 *, SIM_HARVEST_LAST_PROMPT) = M2C_FIELD(action, s32 *, SIM_HARVEST_TICKS_ELAPSED);
        }
    }
    obj = get_unit_board_pos((s32)unit, 0);
    *(s32 *)(scratch + 8) = (M2C_FIELD(action, u8 *, SIM_HARVEST_TARGET_X) - ((u8 *)obj)[4]) << 12;
    tmp = get_unit_board_pos((s32)unit, 0);
    *(s32 *)(scratch + 4) = (M2C_FIELD(action, u8 *, SIM_HARVEST_TARGET_Y) - ((u8 *)tmp)[5]) << 12;
    vector2f_init_xy(scratch + 24, scratch + 8, scratch + 4);
    set_unit_facing(unit, scratch + 24);
    make_global_pos_query(scratch + 12, (u8 *)action + SIM_HARVEST_SOURCE_TILE);
    if (get_pos_tile_type(scratch + 12) != 1) {
        M2C_FIELD(action, s32 *, SIM_HARVEST_SUBSTATE) = 2;
        M2C_FIELD(action, s32 *, SIM_HARVEST_TICKS_LEFT) = 0;
        sim_action_advance(action, 8);
        return;
    }
    *(Vec2b *)(scratch + 2) = *(Vec2b *)get_current_ref();
    if (!M2C_FIELD(action, u8 *, SIM_HARVEST_TILE_FOUND) && M2C_FIELD(action, s32 *, SIM_HARVEST_TICKS_LEFT) >= sim_harvest_action_tick_interval(unit) - 1) {
        sim_harvest_pick_tile(scratch, action, unit);
        *(Vec2b *)(scratch + 2) = *(Vec2b *)scratch;
        currentTile = (u8 *)get_current_ref();
        if ((same_unit_ref(scratch + 2, currentTile) == 0 ? 1 : 0) != 0)
            M2C_FIELD(action, u8 *, SIM_HARVEST_TILE_FOUND) = 1;
    }
    if (M2C_FIELD(action, u8 *, SIM_HARVEST_TILE_FOUND) != 0) {
        obj = get_selected_unit(scratch + 2);
        if (obj) {
            tmp = M2C_FIELD(obj, void **, 244);
            if (M2C_FIELD(tmp, s32 *, 4) == 10) {
                harvest_cmd_decrement_queued_action_ticks((M2C_UNK)tmp);
                return;
            }
            M2C_FIELD(action, u8 *, SIM_HARVEST_TILE_FOUND) = 0;
            M2C_FIELD(action, s32 *, SIM_HARVEST_SUBSTATE) = 2;
            sim_action_advance(action, 8);
            return;
        }
        M2C_FIELD(action, u8 *, SIM_HARVEST_TILE_FOUND) = 0;
        return;
    }
    if (M2C_FIELD(action, s32 *, SIM_HARVEST_TICKS_LEFT))
        M2C_FIELD(action, s32 *, SIM_HARVEST_TICKS_LEFT)--;
    if (!M2C_FIELD(action, s32 *, SIM_HARVEST_TICKS_LEFT))
        sim_harvest_finish_action(action, unit);
}

#pragma scheduling on
void sim_harvest_pick_tile(u8 *arg0, void *arg1, void *arg2) {
    extern u8 g_entity_query_filter;
    extern void *g_field_manager;
    M2C_UNK copy_byte_board_pos();
    s32 get_current_ref();
    s32 same_unit_ref();
    s32 get_selected_unit();
    void pos_list_init(void *, s32);
    void collect_positions_in_radius(void *, void *, void *, u8, void *, void *);
    s32 pos_list_count(void *);
    u8 *pos_list_get_ref(void *, s32);
    void vector2u8_init(void *);
    s32 harvest_cmd_try_get_turn_pos(void *, void *);
    void func_020ef144(void *);
    u8 sp20[64];
    u8 sp18[8];
    u8 sp10[8];
    volatile u8 sp8[8];
    s32 i;
    u8 *ptr;
    void *r8;
    u8 *dest = arg0;
    u8 b0, b1;
    u8 d0, d1;
    u8 e0, e1;
    /* Same execution as target: two-byte default/palette copy before the entity loop. */
    sp8[1] = ((u8 *)arg2)[228];
    copy_byte_board_pos(sp18, (u8 *)arg1 + 28);
    ptr = (u8 *)get_current_ref();
    b1 = ((volatile u8 *)ptr)[1];
    b0 = ((volatile u8 *)ptr)[0];
    sp8[5] = b1;
    sp8[4] = b0;
    pos_list_init(sp20, 1);
    sp8[0] = g_entity_query_filter;
    collect_positions_in_radius(g_field_manager, sp20, sp18, ((u8 *)arg1)[25], &sp8[0], &sp8[1]);
    i = 0;
    if (pos_list_count(sp20) > 0) {
        do {
            ptr = pos_list_get_ref(sp20, i);
            *(Vec2b *)&sp8[2] = *(Vec2b *)ptr;
            if (same_unit_ref(&sp8[2], (u8 *)arg2 + 220) == 0 ? 1 : 0) {
                void *temp = (void *)get_selected_unit(&sp8[2]);
                if (temp != NULL) {
                    r8 = *(void **)((u8 *)temp + 244);
                    if (r8 != NULL && *(s32 *)((u8 *)r8 + 4) == 10 && *(s32 *)((u8 *)r8 + 52) == 3) {
                        vector2u8_init(sp10);
                        if (harvest_cmd_try_get_turn_pos(r8, sp10) != 0 && sp10[4] == ((u8 *)arg1)[32] && sp10[5] == ((u8 *)arg1)[33]) {
                            d0 = sp8[2]; d1 = sp8[3];
                            sp8[4] = d0; dest[0] = d0;
                            sp8[5] = d1; dest[1] = d1;
                            func_020ef144(sp20);
                            return;
                        }
                    }
                }
            }
            i++;
        } while (i < pos_list_count(sp20));
    }
    e0 = sp8[4]; e1 = sp8[5];
    dest[0] = e0; dest[1] = e1;
    func_020ef144(sp20);
}
#pragma cplusplus on
/* Third vtable step of the simulation harvest action: raise the shared +17 cancel
 * flag, then invoke the base vtable's slot-4 result check (its return value is
 * ignored here). NOTE (same execution): sim_move_action_base_slot_03 raises the
 * same flag and calls the same m4 check but tests its result; the load/unload/
 * repair-structure action slot_03 variants run this identical two-step body. */
extern "C" void sim_harvest_action_slot_03(SimActionBase *action, M2C_UNK unit) {
    action->unk11 = 1;
    action->m4(unit);
}
#pragma cplusplus off
/* Validity predicate (vtable slot 4) for a queued harvest action: succeeds once
 * the tick countdown at SIM_HARVEST_TICKS_LEFT has reached zero.
 * NOTE (same execution): byte-identical to c_list_is_empty, d_list_is_empty and
 * pair_vec_is_empty, which test a count field for zero and return 1/0. */
s32 sim_harvest_action_slot_04(void *action) {
    if (M2C_FIELD(action, s32 *, SIM_HARVEST_TICKS_LEFT) == 0) {
        return 1;
    }
    return 0;
}

/* Finishes a simulation harvest action: copies the action's source tile into a
 * stack board position, clears that tile's mark on the current floor, records
 * the action as done, raises the commanded entity's yield-ready flag when its
 * info-record gate byte is clear, and advances the action to the next step.
 * NOTE (same execution): the substate-write + sim_action_advance pair is the
 * same exit sequence used by sim_load_action_validate_target and by the failing
 * exits of sim_harvest_action_slot_02 (only the substate value/step code differ). */
void sim_harvest_finish_action(void *action, void *unit) {
    M2C_UNK sim_action_advance(void *, M2C_UNK);
    M2C_UNK make_global_pos_query(void *, void *);
    M2C_UNK floor_set_tile_flag_at_query_pos(void *, M2C_UNK);
    u32 boardPos[3];

    make_global_pos_query(boardPos, (u8 *)action + SIM_HARVEST_SOURCE_TILE);
    floor_set_tile_flag_at_query_pos(boardPos, 0);
    M2C_FIELD(action, s32 *, SIM_HARVEST_SUBSTATE) = SIM_HARVEST_DONE;
    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_INFO_PTR), void **, SIM_ENT_INFO_GATE_PTR), u8 *, SIM_ENT_INFO_GATE_BYTE) == 0) {
        M2C_FIELD(unit, s8 *, SIM_HARVEST_READY_FLAG) = 1;
    }
    sim_action_advance(action, SIM_HARVEST_STEP_CODE);
}

/* Deleting-destructor slot for a simulation harvest action: release the effect
 * block and return the same pointer. NOTE (same execution): byte-identical to
 * unit_container_effect_delete, movie_vram_transfer_slot_01 and
 * cxxabiv1_type_info_non_deleting_destructor, all of which free a block through
 * their own release helper and return it unchanged. */
s32 sim_harvest_action_delete(s32 action) {
    M2C_UNK effect_free();
    effect_free();
    return action;
}

/* Non-deleting release hook (harvest-action vtable slot 00): a harvest action
 * owns no resources of its own, so releasing it does nothing and the caller keeps
 * the object. SAME EXECUTION: bare `bx lr`, identical to
 * sim_move_action_base_release_noop, sim_load_action_release_noop and
 * sim_align_to_tile_seeker_slot_00. */
void sim_harvest_action_release_noop(void) {
}

/* Constructs a simulation load action: seed the shared action base with kind 7,
 * install the load vtable, mark the result active, copy the source tile ref and
 * store the hand-off mode. NOTE (same execution): this base-init / vtable /
 * 2-byte-ref-copy opening is shared with the other action initializers; only the
 * vtable, kind and derived fields differ. */
void *sim_load_action_init(void *action, M2C_UNK parent, M2C_UNK byteParam, u8 *sourceTile, u8 handoffMode) {
    M2C_UNK sim_action_base_init(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_sim_load_action_vtable;

    sim_action_base_init(action, parent, SIM_LOAD_INIT_KIND, byteParam);
    M2C_FIELD(action, M2C_UNK **, 0) = &g_sim_load_action_vtable;
    M2C_FIELD(action, s32 *, SIM_LOAD_SUBSTATE) = SIM_LOAD_ACTIVE_RESULT;
    *(Vec2b *)((u8 *)action + SIM_LOAD_SOURCE_TILE) = *(Vec2b *)sourceTile;
    M2C_FIELD(action, u8 *, SIM_LOAD_HANDOFF_MODE) = handoffMode;
    return action;
}

/* Validates the tile a unit wants to load: turn toward the source tile, find
 * the entity there, reject allies and overlapping footprints, then record the
 * outcome in SIM_LOAD_SUBSTATE and advance the action. The direction setup and
 * the substate-write/advance pair have the same execution at each exit, so the
 * early returns are kept as in the game. */
void sim_load_action_validate_target(void *action, void *unit) {
    void *get_unit_board_pos(s32, M2C_UNK);
    void get_load_source_board_pos(void *, s32);
    void vector2f_init_xy(void *, void *, void *);
    void set_unit_facing(void *, void *);
    s32 get_current_ref(void);
    s32 same_unit_ref(int, int);
    void *get_entity_at_queried_pos(void *);
    s32 unit_info_tile_type_stat(void *, s32);
    void stack_pos_list_init(void *, s32);
    void list_unit_footprint(void *, void *);
    s32 catalog_get_part_offset(void *);
    s32 footprint_tiles_overlap(void *, void *, void *);
    s32 func_0205b2fc(void *, void *, u8);
    void stack_pos_list_destructor(void *);
    void *sourcePos[2];
    u8 direction[12], footprint[160];
    s32 dx, dy, result;
    void *targetEntity;
#pragma cplusplus on
    result = ((SimActionBase *)action)->m4((M2C_UNK)unit);
#pragma cplusplus off
    if (result)
        return;
    if (((u8 *)action)[SIM_LOAD_CANCEL_FLAG]) {
        M2C_FIELD(action, s32 *, SIM_LOAD_SUBSTATE) = SIM_LOAD_CANCELLED;
        sim_action_advance(action, SIM_LOAD_STEP_CODE);
        return;
    }
    get_load_source_board_pos((u8 *)sourcePos, (s32)action);
    dx = (((u8 *)sourcePos)[4] - ((u8 *)get_unit_board_pos((s32)unit, 0))[4]) << 12;
    dy = (((u8 *)sourcePos)[5] - ((u8 *)get_unit_board_pos((s32)unit, 0))[5]) << 12;
    vector2f_init_xy(direction, &dx, &dy);
    set_unit_facing(unit, direction);
    if (same_unit_ref((int)((u8 *)action + SIM_LOAD_SOURCE_TILE), get_current_ref())) {
        M2C_FIELD(action, s32 *, SIM_LOAD_SUBSTATE) = SIM_LOAD_SAME_UNIT;
        sim_action_advance(action, SIM_LOAD_STEP_CODE);
        return;
    }
    targetEntity = get_entity_at_queried_pos((u8 *)action + SIM_LOAD_SOURCE_TILE);
    if (!targetEntity) {
        M2C_FIELD(action, s32 *, SIM_LOAD_SUBSTATE) = SIM_LOAD_EMPTY_TILE;
        sim_action_advance(action, SIM_LOAD_STEP_CODE);
        return;
    }
    if (((u8 *)targetEntity)[551] == 0) {
        M2C_FIELD(action, s32 *, SIM_LOAD_SUBSTATE) = SIM_LOAD_NO_ENTITY;
        sim_action_advance(action, SIM_LOAD_STEP_CODE);
        return;
    }
    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(targetEntity, void **, 352), void **, 8), u8 *, 92) == 5 &&
        unit_info_tile_type_stat(M2C_FIELD(unit, void **, 224), 3)) {
        M2C_FIELD(action, s32 *, SIM_LOAD_SUBSTATE) = SIM_LOAD_SAME_UNIT;
        sim_action_advance(action, SIM_LOAD_STEP_CODE);
        return;
    }
    stack_pos_list_init(footprint, 1);
    list_unit_footprint(unit, footprint);
    result = footprint_tiles_overlap(footprint, (void *)catalog_get_part_offset(M2C_FIELD(targetEntity, void **, 224)), get_unit_board_pos((s32)targetEntity, 0));
    if (!result) {
        M2C_FIELD(action, s32 *, SIM_LOAD_SUBSTATE) = SIM_LOAD_BLOCKED;
        sim_action_advance(action, SIM_LOAD_STEP_CODE);
        stack_pos_list_destructor(footprint);
        return;
    }
    if (func_0205b2fc(targetEntity, (u8 *)unit + 220, ((u8 *)action)[SIM_LOAD_HANDOFF_MODE])) {
        M2C_FIELD(action, s32 *, SIM_LOAD_SUBSTATE) = SIM_LOAD_OK;
        sim_action_advance(action, SIM_LOAD_STEP_CODE);
    } else {
        M2C_FIELD(action, s32 *, SIM_LOAD_SUBSTATE) = SIM_LOAD_BAD_INFO;
        sim_action_advance(action, SIM_LOAD_STEP_CODE);
    }
    stack_pos_list_destructor(footprint);
}

#pragma cplusplus on
/* Third vtable step of the simulation load action: raise the shared +17 cancel
 * flag, then invoke the base vtable's slot-4 result check (m4; its return value
 * is ignored here). NOTE (same execution): byte-identical to
 * sim_harvest_action_slot_03, sim_unload_action_slot_03 and
 * sim_repair_structure_action_slot_03; sim_move_action_base_slot_03 raises the
 * same flag and calls the same m4 check but tests its result. */
extern "C" void sim_load_action_slot_03(SimActionBase *action, M2C_UNK unit) {
    action->unk11 = 1;
    action->m4(unit);
}
#pragma cplusplus off
/* Load-validity predicate (action vtable slot 04): return 1 when the action's
 * coarse SIM_ACTION_KIND family is LOW, or when it is MID but the sub-state at
 * +20 is not the just-initialised SIM_LOAD_ACTIVE_RESULT (7). NOTE (same
 * execution): byte-identical to sim_repair_structure_action_slot_04 (their
 * kind classifiers are twins); the first classify_action_kind call omits its
 * argument on purpose because arg0 is still live in r0 at that point. */
s32 sim_load_action_slot_04(void *action) {
    if ((classify_action_kind() == ACTION_KIND_FAMILY_LOW) ||
        ((classify_action_kind(action) == ACTION_KIND_FAMILY_MID) &&
         (M2C_FIELD(action, s32 *, SIM_LOAD_SUBSTATE) != SIM_LOAD_ACTIVE_RESULT))) {
        return 1;
    }
    return 0;
}

/* Group an action's SIM_ACTION_KIND into a coarse family: kind 0 -> LOW,
 * kinds 1..7 -> MID, anything else -> OTHER.
 * NOTE (same execution): byte-identical twin of get_action_kind_family;
 * get_action_type and classify_queued_action_kind read the same field but use
 * different case groupings. */
s32 classify_action_kind(void *action) {
    switch (M2C_FIELD(action, u32 *, SIM_ACTION_KIND)) {
    case 0:
        return ACTION_KIND_FAMILY_LOW;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        return ACTION_KIND_FAMILY_MID;
    default:
        return ACTION_KIND_FAMILY_OTHER;
    }
}

/* Fill a load action's source board position from the unit standing on the
 * source tile: zero the output first, then copy the selected unit's tile x/y
 * only when that tile is not the current unit and a unit is actually there.
 * NOTE (same execution): get_selected_unit(source tile) is called twice (the
 * presence check and the fetch); both calls stay as in the game. */
void get_load_source_board_pos(void *sourcePos, s32 action) {
    void *get_unit_board_pos(s32, M2C_UNK);
    s32 get_selected_unit(s32);
    s32 get_current_ref();
    s32 same_unit_ref(s32, s32);
    M2C_UNK init_byte_board_pos(void *, M2C_UNK, M2C_UNK);
    s32 sourceNotCurrent;
    ByteBoardPos *unitPos;

    init_byte_board_pos(sourcePos, 0, 0);
    if (same_unit_ref(action + SIM_LOAD_SOURCE_TILE, get_current_ref()) == 0) {
        sourceNotCurrent = 1;
    } else {
        sourceNotCurrent = 0;
    }
    if (sourceNotCurrent == 0) {
        return;
    }
    if (get_selected_unit(action + SIM_LOAD_SOURCE_TILE) == 0) {
        return;
    }
    unitPos = get_unit_board_pos(get_selected_unit(action + SIM_LOAD_SOURCE_TILE), 0);
    M2C_FIELD(sourcePos, u8 *, BOARD_POS_TILE_X) = (u8)M2C_FIELD(unitPos, u8 *, BOARD_POS_TILE_X);
    M2C_FIELD(sourcePos, u8 *, BOARD_POS_TILE_Y) = (u8)M2C_FIELD(unitPos, u8 *, BOARD_POS_TILE_Y);
}

/* Deleting-destructor vtable slot (01) for the simulation load-action effect: free the
 * action block with effect_free and return the action pointer. NOTE (same execution):
 * sim_harvest_action_delete and sim_move_action_base_slot_01 are the same free-then-
 * return-self destructor slots for the harvest and move-base action effects. */
s32 sim_load_action_slot_01(s32 action) {
    effect_free();
    return action;
}

/* Non-deleting release hook (load-action vtable slot 00): a load action owns no
 * resources of its own, so releasing it does nothing and the caller keeps the
 * object. SAME EXECUTION: bare `bx lr`, identical to
 * sim_harvest_action_release_noop, sim_move_action_base_release_noop and
 * sim_align_to_tile_seeker_slot_00. */
void sim_load_action_release_noop(void) {
}

/* Non-deleting release hook (align-to-tile seeker vtable slot 00): the seeker
 * owns no resources of its own, so releasing it does nothing and the caller keeps
 * the object. SAME EXECUTION: bare `bx lr`, identical to sim_arc_seeker_slot_00,
 * sim_direct_vector_seeker_slot_00, sim_load_action_release_noop,
 * sim_harvest_action_release_noop, sim_move_action_base_release_noop and
 * sim_plotter_base_release_noop. */
void sim_align_to_tile_seeker_slot_00(void) {
}

/* Initialises a simulation move-action object: call the shared base initializer,
 * install the move-action vtable, clear the choice object and mode, cache the current
 * unit ref in the query position and source ref, store the destination board position,
 * set the result and target flags and initialise the tile seeker.
 * NOTE (same execution): the get_current_ref() + two-byte ref-copy sequence is emitted
 * twice (QueryPos and SourceRef), and the base-init / vtable-install opening is shared
 * with the sibling action initializers; both ref copies stay as in the game. */
void *sim_move_action_base_init(void *action, s32 baseParam, s32 moveMode, s32 byteParam, s32 destPos) {
    M2C_UNK sim_action_base_init();
    s32 get_current_ref();
    M2C_UNK copy_byte_board_pos(void *, s32);
    M2C_UNK sim_align_to_tile_seeker_init(void *);
    extern M2C_UNK g_sim_move_action_base_vtable;
    struct P {
        u8 a;
        u8 b;
    };
    u8 *currentRef;

    sim_action_base_init(action, baseParam, moveMode, byteParam);
    M2C_FIELD(action, M2C_UNK **, 0) = &g_sim_move_action_base_vtable;
    M2C_FIELD(action, s32 *, SIM_MOVE_CHOICE_OBJ) = 0;
    M2C_FIELD(action, s32 *, SIM_MOVE_MODE) = 0;
    currentRef = (u8 *)get_current_ref();
    *(struct P *)((u8 *)action + SIM_MOVE_QUERY_POS) = *(struct P *)currentRef;
    copy_byte_board_pos((u8 *)action + SIM_MOVE_TILE_INDEX, destPos);
    M2C_FIELD(action, s32 *, SIM_MOVE_RESULT) = 0;
    M2C_FIELD(action, s8 *, SIM_MOVE_NEEDS_TARGET) = 1;
    sim_align_to_tile_seeker_init((u8 *)action + SIM_MOVE_SEEKER);
    currentRef = (u8 *)get_current_ref();
    *(struct P *)((u8 *)action + SIM_MOVE_SOURCE_REF) = *(struct P *)currentRef;
    return action;
}

/* Non-deleting release hook (move-action base vtable slot 00): the base record owns
 * no resources of its own, so releasing it does nothing and the caller keeps the
 * object. SAME EXECUTION: bare `bx lr`, identical to
 * sim_move_action_base_release_noop, sim_load_action_release_noop, and
 * sim_align_to_tile_seeker_slot_00. */
void sim_move_action_base_slot_00(void) {
}

s32 sim_move_action_base_slot_01(s32 action) {
    /* Destroy hook (move-action-base vtable slot 1): free the action's effect and
     * hand the same record back to the caller. NOTE (same execution):
     * sim_load_action_slot_01 is byte-identical to this thunk, and the other
     * sim_*_action_slot_01 destroy hooks likewise call effect_free and return
     * their own handle. */
    effect_free();
    return action;
}

/* Non-deleting release hook (move-action base vtable slot 00): the base record owns
 * no resources of its own, so releasing it does nothing and the caller keeps the
 * object. The destructors of the action subtypes call it on the embedded base.
 * SAME EXECUTION: its body is the bare `bx lr`, identical to every other empty
 * release hook (sim_move_action_base_slot_00, sim_load_action_release_noop,
 * sim_align_to_tile_seeker_slot_00, sim_plotter_base_release_noop). */
void sim_move_action_base_release_noop(void) {
}

#pragma cplusplus on
/* Third vtable step of a simulation move action: raise the cancel flag at +17,
 * then ask the base's vtable-slot-4 result check (m4) whether the action has
 * already resolved; if so finish with status 1, otherwise switch to mode 2 and
 * keep going. NOTE (same execution): sim_harvest_action_slot_03 raises the same
 * +17 flag and calls the same slot-4 check (it ignores the result), and
 * sim_load_action_validate_target applies the same m4 veto at its entry. */
extern "C" s32 sim_move_action_base_slot_03(SimActionBase *action, M2C_UNK unit) {
    void shop_set_mode(void *, M2C_UNK, M2C_UNK);
    action->unk11 = 1;
    if (action->m4(unit) != 0) {
        return 1;
    }
    shop_set_mode(action, 2, unit);
    return 0;
}
#pragma cplusplus off
/* Vtable slot 4 of the simulation move action: report whether `moveAction` has
 * resolved by testing SIM_MOVE_RESULT for the seeker result codes 1/2/3 (the
 * outcomes of modes 4/3/2). Used as the m4 result check by the action's callers.
 * NOTE (same execution): menu_input_is_accept compiles to the identical
 * load / three compares / return-flag sequence over a different field and codes. */
s32 sim_move_action_base_slot_04(void *moveAction) {
    switch (M2C_FIELD(moveAction, s32 *, SIM_MOVE_RESULT)) {
    case SIM_MOVE_RESULT_MODE4:
    case SIM_MOVE_RESULT_MODE3:
    case SIM_MOVE_RESULT_MODE2:
        return 1;
    default:
        return 0;
    }
}

/* Link a shop entry's embedded plotter into its actor slot: store the plotter
 * pointer at +20, where shop_action_invoke_actor later dispatches it.
 * NOTE (same execution): shop_entry_set_seeker stores its pointer at +24 with
 * the identical single-field store body. */
void shop_entry_set_plotter(void *entry, s32 plotter) {
    M2C_FIELD(entry, s32 *, SHOP_ENTRY_PLOTTER_LINK) = plotter;
}

/* Store the address of the shop entry's embedded seeker in its seeker link, so the
 * move action drives the seeker chosen by the entry type (arc, direct or A*). */
void shop_entry_set_seeker(void *entry, s32 seeker) {
    M2C_FIELD(entry, s32 *, SHOP_ENTRY_SEEKER_LINK) = seeker;
}

/* Mark a move action resolved: store the result code (1/2/3 from seeker modes 4/3/2
 * in sim_move_action_base_slot_02), clear the unit's placement if it still occupies
 * tiles, then advance the action. NOTE (same execution): shop_set_mode in
 * main_02053F90.c uses the same store-code / guard / clear_unit_placement_if_placed
 * skeleton; this one adds the trailing sim_action_advance, so no byte-identical twin. */
void sim_move_set_result(void *moveAction, s32 result, M2C_UNK unit) {
    M2C_UNK sim_action_advance(void *, M2C_UNK);
    M2C_UNK clear_unit_placement_if_placed(void *, M2C_UNK);
    M2C_FIELD(moveAction, s32 *, SIM_MOVE_RESULT) = result;
    if ((result != 1) && (result != 2) && (result != 3)) {
        return;
    }
    clear_unit_placement_if_placed(moveAction, unit);
    sim_action_advance(moveAction, SIM_MOVE_FINISH_ADVANCE_CODE);
}

#pragma cplusplus on
/*
 * Advances a simulation move action for one unit. A pending cancel is applied
 * first, then modes 0/1 pick a destination tile and modes 2-4 ask the tile
 * seeker and the actor's choice callback what to do next; mode 3 re-enters the
 * loop once to finish a deferred move. The two choice switches (case 1 and
 * case 2) have the same execution apart from the extra retry in the second.
 */
extern "C" void sim_move_action_base_slot_02(void *moveAction, void *unit) {
    void sim_move_command_resolve_target_if_cmd(void *, void *);
    void shop_set_mode(void *, M2C_UNK, M2C_UNK);
    void shop_update(void *, void *);
    void shop_trigger_purchase(void *, void *);
    void **sim_move_get_actor(void *);
    void sim_move_pick_target_tile(void *, void *);
    void sim_plotter_has_step_pos(void);
    s32 sim_plotter_step_pos(void **);
    M2C_UNK set_unit_aux_state(void *, M2C_UNK);
    void entity_release_command(void *);
    void *get_unit_board_pos(s32, M2C_UNK);
    s32 retry;
    void **actor, **choiceObj;
    u32 choice;
    if (M2C_FIELD(moveAction, u8 *, SIM_MOVE_CANCEL_FLAG) && M2C_FIELD(moveAction, u32 *, SIM_MOVE_MODE) != 2)
        shop_set_mode(moveAction, 2, (M2C_UNK)unit);
    if (M2C_FIELD(moveAction, s32 *, SIM_MOVE_RESULT))
        return;
    do {
        retry = 0;
        switch (M2C_FIELD(moveAction, u32 *, SIM_MOVE_MODE)) {
        case 0:
        case 1:
            if (M2C_FIELD(moveAction, u8 *, SIM_MOVE_NEEDS_TARGET)) {
                M2C_FIELD(moveAction, u8 *, SIM_MOVE_NEEDS_TARGET) = 0;
                sim_move_pick_target_tile(moveAction, unit);
            }
            actor = sim_move_get_actor(moveAction);
            if (actor) {
                if (actor)
                    sim_plotter_has_step_pos();
                choice = ((SimMoveActorVtbl *)actor)->decideAction(unit, (u8 *)moveAction + SIM_MOVE_TILE_INDEX);
                switch (choice) {
                case 0:
                    entity_release_command(unit);
                    break;
                case 1:
                    choice = sim_plotter_step_pos(actor);
                    choiceObj = M2C_FIELD(moveAction, void ***, SIM_MOVE_CHOICE_OBJ);
                    switch (M2C_FIELD(*choiceObj, u32(**)(void **, void *, s32), SIM_MOVE_CHOICE_METHOD_OFF)(choiceObj, unit, choice)) {
                    case 0:
                        set_unit_aux_state(unit, 1);
                        sim_move_command_resolve_target_if_cmd(moveAction, unit);
                        break;
                    case 1:
                        set_unit_aux_state(unit, 1);
                        sim_move_pick_target_tile(moveAction, unit);
                        sim_move_command_resolve_target_if_cmd(moveAction, unit);
                        break;
                    case 2:
                        shop_trigger_purchase(moveAction, unit);
                        break;
                    case 3:
                        break;
                    }
                    break;
                case 2:
                    choice = sim_plotter_step_pos(actor);
                    choiceObj = M2C_FIELD(moveAction, void ***, SIM_MOVE_CHOICE_OBJ);
                    switch (M2C_FIELD(*choiceObj, u32(**)(void **, void *, s32), SIM_MOVE_CHOICE_METHOD_OFF)(choiceObj, unit, choice)) {
                    case 0:
                        set_unit_aux_state(unit, 1);
                        sim_move_command_resolve_target_if_cmd(moveAction, unit);
                        break;
                    case 1:
                        set_unit_aux_state(unit, 1);
                        sim_move_pick_target_tile(moveAction, unit);
                        sim_move_command_resolve_target_if_cmd(moveAction, unit);
                        break;
                    case 2:
                        shop_trigger_purchase(moveAction, unit);
                        break;
                    case 3:
                        shop_set_mode(moveAction, 3, (M2C_UNK)unit);
                        retry = 1;
                        break;
                    }
                    break;
                case 3:
                    shop_update(moveAction, unit);
                    break;
                }
            } else
                shop_set_mode(moveAction, 4, (M2C_UNK)unit);
            break;
        case 2:
        case 3:
        case 4:
            choice = (u32)get_unit_board_pos((s32)unit, 0);
            switch (((SimSeekerVtbl *)((u8 *)moveAction + SIM_MOVE_SEEKER))->seek(unit, (void *)choice)) {
            case 0:
                set_unit_aux_state(unit, 1);
                break;
            case 1:
                set_unit_aux_state(unit, 1);
                break;
            case 2:
                break;
            case 3:
                entity_release_command(unit);
                switch (M2C_FIELD(moveAction, u32 *, SIM_MOVE_MODE)) {
                case 4:
                    sim_move_set_result(moveAction, 1, (M2C_UNK)unit);
                    break;
                case 3:
                    sim_move_set_result(moveAction, 2, (M2C_UNK)unit);
                    break;
                case 2:
                    sim_move_set_result(moveAction, 3, (M2C_UNK)unit);
                    break;
                }
                break;
            }
            break;
        }
    } while (retry);
}
#pragma cplusplus off
/* Runs the move-command target resolution only for a unit whose +224 info record
 * marks it as driving a move-projectile command (gate byte 1).
 * NOTE (same execution): compute_effect_board_extent_if_generic is this identical
 * conditional-call stream, with the generic gate value and a different callee. */
void sim_move_command_resolve_target_if_cmd(void *moveAction, void *unit) {
    void shop_handle_item_selection(void *, void *);
    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_INFO_RECORD), void **, SIM_ENT_INFO_GATE_PTR), u8 *, SIM_ENT_INFO_GATE_BYTE) == UNIT_INFO_GATE_MOVE_CMD) {
        shop_handle_item_selection(moveAction, unit);
    }
}
