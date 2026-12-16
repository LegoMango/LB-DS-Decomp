/* 24 functions from 0x0205971C to 0x0205A6C4 (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
/* Vtable views for sim_unit_release_query_and_marker: a sim unit's virtual slot 5
 * (20) sends its one-time notify/despawn message, a sim effect's slot 9 (36)
 * releases the effect. The other slots are unused here. */
struct SimUnitNotifyVtbl {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void notify();
};
struct EffectReleaseVtbl {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void release();
};
#pragma cplusplus reset

/* Globals shared by the sim-entity routines in this file. */
extern M2C_UNK sim_entity_vtable;
extern s32 g_entity_manager;
extern s32 g_item_ref_list;
extern s32 g_field_manager;
extern s32 g_current_floor;
extern M2C_UNK g_dummy_zero_ref;
extern M2C_UNK g_default_pos_vtable;
extern M2C_UNK g_default_pos_pair;
extern M2C_UNK empty_action_desc;
extern M2C_UNK g_fx_origin_pos;

/* Sim-entity teardown helpers used by both destructor tails. */
void effect_free(void *);
void sim_entity_clear_placement(void *entity);
void sim_entity_clear_placement_a(void *entity);
void pool_release_ref(s32, void *);
void sim_dir_effect_remove_query_position(s32, Vec2b);
void sim_ent_render_state_destroy(void *);
void array_entity_ref_slot_00(void *);

void *sim_entity_slot_01(void *entity) {
    void *activeAction;
    void *nextAction;

    /* Destroy a sim entity: drop it from the team direction-effect query list,
     * unmark both footprint placements, release its active/queued actions and
     * its effect/entity references, then free the entity itself. This is the
     * slot_01 (destroy) vtable entry. NOTE (same execution): sim_entity_destroy
     * and sim_entity_cleanup_common run this whole teardown; only this variant ends with the
     * extra effect_free(entity). */
    *(void **)entity = &sim_entity_vtable;
    sim_dir_effect_remove_query_position(g_item_ref_list, *(Vec2b *)((u8 *)entity + SIM_ENT_UNIT_REF));
    if (*(u8 *)((u8 *)entity + SIM_ENT_PLACED_B) != 0) {
        sim_entity_clear_placement(entity);
    }
    if (*(u8 *)((u8 *)entity + SIM_ENT_PLACED_A) != 0) {
        sim_entity_clear_placement_a(entity);
    }
    activeAction = *(void **)((u8 *)entity + SIM_ENT_ACTION);
    if (activeAction != NULL) {
        (*(void (**)(void *))(*(s32 *)activeAction + ACTION_VT_RELEASE))(activeAction);
    }
    *(void **)((u8 *)entity + SIM_ENT_ACTION) = NULL;
    nextAction = *(void **)((u8 *)entity + SIM_ENT_NEXT_ACTION);
    if (nextAction != NULL) {
        (*(void (**)(void *))(*(s32 *)nextAction + ACTION_VT_RELEASE))(nextAction);
    }
    *(void **)((u8 *)entity + SIM_ENT_NEXT_ACTION) = NULL;
    pool_release_ref(g_entity_manager, (u8 *)entity + SIM_ENT_UNIT_REF);
    array_entity_ref_slot_00((u8 *)entity + SIM_ENT_PLACEMENT_VEC);
    sim_ent_render_state_destroy((u8 *)entity + SIM_ENT_RENDER_STATE);
    effect_free(entity);
    return entity;
}

void *sim_entity_cleanup_common(void *entity) {
    void *activeAction;
    void *nextAction;

    /* Shared sim-entity teardown tail used by every derived destructor slot:
     * restore the base vtable, leave the direction-effect query list, unmark both
     * footprint placements, release the active/queued actions and the board-ref
     * list, then tear down the render-state block. The caller, not this helper,
     * frees the entity. NOTE (same execution): byte-identical to sim_entity_destroy
     * and to the whole body of sim_entity_slot_01 apart from that slot's trailing
     * effect_free(entity). */
    *(void **)entity = &sim_entity_vtable;
    sim_dir_effect_remove_query_position(g_item_ref_list, *(Vec2b *)((u8 *)entity + SIM_ENT_UNIT_REF));
    if (*(u8 *)((u8 *)entity + SIM_ENT_PLACED_B) != 0) {
        sim_entity_clear_placement(entity);
    }
    if (*(u8 *)((u8 *)entity + SIM_ENT_PLACED_A) != 0) {
        sim_entity_clear_placement_a(entity);
    }
    activeAction = *(void **)((u8 *)entity + SIM_ENT_ACTION);
    if (activeAction != NULL) {
        (*(void (**)(void *))(*(s32 *)activeAction + ACTION_VT_RELEASE))(activeAction);
    }
    *(void **)((u8 *)entity + SIM_ENT_ACTION) = NULL;
    nextAction = *(void **)((u8 *)entity + SIM_ENT_NEXT_ACTION);
    if (nextAction != NULL) {
        (*(void (**)(void *))(*(s32 *)nextAction + ACTION_VT_RELEASE))(nextAction);
    }
    *(void **)((u8 *)entity + SIM_ENT_NEXT_ACTION) = NULL;
    pool_release_ref(g_entity_manager, (u8 *)entity + SIM_ENT_UNIT_REF);
    array_entity_ref_slot_00((u8 *)entity + SIM_ENT_PLACEMENT_VEC);
    sim_ent_render_state_destroy((u8 *)entity + SIM_ENT_RENDER_STATE);
    return entity;
}

/* Reassign a sim entity to a new team ref (the byte pointed to by teamRef).
 * Returns immediately if the entity already carries that ref. Otherwise it
 * rebuilds the entity's team direction-effect membership, refreshes its hint
 * icon, and spawns the placement-text effect when the previous ref differed
 * from the query's current ref. NOTE: no other function in this build has this
 * same execution (find_similar found no twins). */
void unit_set_faction(void *entity, u8 *teamRef) {
    typedef struct {
        u8 val;
    } TeamRefByte;
    void sim_dir_effect_get(void *);
    void sim_dir_effect_remove_query_position(s32, Vec2b);
    TeamRefByte *get_query_param_pair(void);
    void sim_dir_effect_add_query_pos(s32, Vec2b);
    void *get_query_state(void);
    void unit_set_countable(void *, s32);
    void sim_unit_update_hint(void *);
    s32 rng_get_context(void);
    s32 unit_faction_changed_sim_event_create(void *);
    void AddText(void *, s32);
    s32 changed = 0;
    TeamRefByte oldRef;
    s32 *queryState;
    sim_dir_effect_get(teamRef);
    if (*((u8 *)entity + SIM_ENT_TEAM_REF) == teamRef[0])
        return;
    sim_dir_effect_remove_query_position(g_item_ref_list, *(Vec2b *)((u8 *)entity + SIM_ENT_UNIT_REF));
    if (((TeamRefByte *)((u8 *)entity + SIM_ENT_TEAM_REF))->val != get_query_param_pair()->val)
        changed = 1;
    oldRef = *(TeamRefByte *)((u8 *)entity + SIM_ENT_TEAM_REF);
    *((u8 *)entity + SIM_ENT_TEAM_REF) = teamRef[0];
    sim_dir_effect_add_query_pos(g_item_ref_list, *(Vec2b *)((u8 *)entity + SIM_ENT_UNIT_REF));
    queryState = get_query_state();
    if (queryState[QUERY_STATE_COUNT / 4] == 0 && oldRef.val != get_query_param_pair()->val &&
        M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, SIM_ENT_INFO_PTR), void **, SIM_ENT_INFO_GATE_PTR), u8 *, SIM_ENT_INFO_GATE_BYTE) == 0 &&
        M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY) == 0) {
        unit_set_countable(entity, 1);
    }
    sim_unit_update_hint((u8 *)entity + SIM_ENT_RENDER_STATE);
    if (changed != 0) {
        s32 textList = rng_get_context();
        s32 textId = unit_faction_changed_sim_event_create((u8 *)entity + SIM_ENT_UNIT_REF);
        AddText((u8 *)(textList + 48), textId);
    }
}

void sim_entity_set_position_fx(M2C_UNK entity, M2C_UNK *fxPos, M2C_UNK *unusedRef, M2C_UNK unusedId, u8 placementFlags) {
    M2C_UNK fx_copy(void *, s32 *);
    void sim_entity_update_board_tile(M2C_UNK, M2C_UNK, u8);
    s32 fxY;
    s32 fxX;

    /* Copy a Q12 world-position vector into the entity's world-position slot and refresh its
     * cached board tile. Same copy shape as effect_set_position_fx, with a trailing tile update. */
    fxX = M2C_FIELD(fxPos, s32 *, 4);
    fx_copy(entity + SIM_ENT_WORLD_POS_X, &fxX);
    fxY = M2C_FIELD(fxPos, s32 *, 8);
    fx_copy(entity + SIM_ENT_WORLD_POS_Y, &fxY);
    sim_entity_update_board_tile(entity, 0, placementFlags);
}

void sim_entity_apply_board_pos(void *entity, ByteBoardPos *boardPos, u8 placementFlags) {
    M2C_UNK board_pos_to_fx(M2C_UNK *);
    M2C_UNK boardFx[3];

    /* Place a sim entity on a board tile: expand its ByteBoardPos into a Q12 world-position
     * vector and pass it to sim_entity_set_position_fx, which copies it into the entity's
     * world-position slot and refreshes the cached tile. The third and fourth callee
     * arguments are vestigial call-site tags (the zero-filled g_dummy_zero_ref and id 206)
     * that the callee never reads. NOTE (same execution): no byte-identical twin exists;
     * the board-pos -> Q12 vector -> world-position store -> tile-refresh chain is inlined
     * in sim_entity_try_place and in this wrapper's move/teleport callers. */
    ((M2C_UNK (*)(M2C_UNK *, ByteBoardPos *))board_pos_to_fx)(boardFx, boardPos);
    sim_entity_set_position_fx(entity, boardFx, &g_dummy_zero_ref, 206, placementFlags);
}

/*
 * Recompute a sim entity's cached board tile from its world position (world pos
 * minus a fixed half-tile offset), clamped to the current floor. When the
 * entity uses its main footprint (info mode 0) delegate to
 * sim_entity_recheck_placement; otherwise refresh the secondary tile and emit
 * the placement text when the tile changed.
 *
 * Same execution as sim_entity_recheck_placement and func_02059dfc: the
 * world-space tile recompute (fixed offset -> vector2f_init_xy -> vec2_sub
 * -> world_fx_to_byte_board_pos) and the cached-tile guard are the same; only the footprint,
 * the floor clamp and the message tail differ.
 */
void sim_entity_update_board_tile(s32 entity, s32 spriteCheckMode, u8 placementFlags) {
    u32 floor_get_width(s32);
    u32 floor_get_height(s32);
    u8 frame[80];
    u8 *entBytes = (u8 *)entity;
    s32 ctx;
    if (sim_entity_is_passive_unit((void *)entity) != 0) {
        if (entBytes[SIM_ENT_PLACED_B] == 0) return;
        *(u32 *)(frame + 12) = 0xffff4000;
        *(u32 *)(frame + 8) = 0xffff8000;
        vector2f_init_xy(frame + 68, frame + 12, frame + 8);
        vec2_sub(frame + 56, entBytes + SIM_ENT_WORLD_POS, frame + 68);
        world_fx_to_byte_board_pos(frame + 24, frame + 56);
        if (frame[28] != entBytes[SIM_ENT_POS_B_X] || frame[29] != entBytes[SIM_ENT_POS_B_Y]) {
            if (has_distinct_parent_ref((void *)entity) == 0) return;
        }
        sim_entity_recheck_placement((void *)entity, (void *)spriteCheckMode, placementFlags);
        return;
    }
    *(u32 *)(frame + 4) = 0xffff4000;
    *(u32 *)frame = 0xffff8000;
    vector2f_init_xy(frame + 44, frame + 4, frame);
    vec2_sub(frame + 32, entBytes + SIM_ENT_WORLD_POS, frame + 44);
    world_fx_to_byte_board_pos(frame + 16, frame + 32);
    if (frame[20] >= floor_get_width(g_current_floor)) frame[20] = floor_get_width(g_current_floor) - 1;
    if (frame[21] >= floor_get_height(g_current_floor)) frame[21] = floor_get_height(g_current_floor) - 1;
    {
        u8 tileX = entBytes[SIM_ENT_POS_A_X];
        if (frame[20] == tileX && frame[21] == entBytes[SIM_ENT_POS_A_Y]) return;
    }
    entBytes[SIM_ENT_POS_A_X] = *(volatile u8 *)(frame + 20);
    entBytes[SIM_ENT_POS_A_Y] = frame[21];
    ctx = rng_get_context();
    AddText((void *)(ctx + 48), unit_moved_sim_event_create(entBytes + SIM_ENT_UNIT_REF));
}

/* Return 1 when the entity's info-record gate byte is neither of the two
 * controlled modes (UNIT_INFO_GATE_MOVE_CMD or SIM_ENT_INFO_GATE_PLAYER), i.e. a
 * passive unit; 0 for a unit driving a move command or under player control.
 * NOTE (same execution): no other function applies this {1,2}->0 gate test; the
 * similar switch helpers (skirmish_item_excluded_from_collection, unit_info_build_kind_index) classify
 * unrelated fields, and other gate-byte readers inline plain ==0 / !=0 tests. */
s32 sim_entity_is_passive_unit(void *entity) {
    u8 gateMode;

    gateMode = M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, SIM_ENT_INFO_PTR), void **, SIM_ENT_INFO_GATE_PTR), u8 *, SIM_ENT_INFO_GATE_BYTE);
    switch (gateMode) { /* irregular */
    case UNIT_INFO_GATE_MOVE_CMD:
    case SIM_ENT_INFO_GATE_PLAYER:
        return 0;
    case 0:
        return 1;
    default:
        return 1;
    }
}

/* Try to place a sim entity at a board position: if it already occupies a
 * footprint, clear that placement first, then validate the new spot and mark
 * its tiles; on success cache the board tile and the two fixed-point offsets
 * and refresh the board tile. Returns 1 iff the entity ends up placed.
 * NOTE (same execution): this check-mark-refresh sequence is shared with
 * sim_entity_recheck_placement (same file); sim_entity_try_mark_footprint's
 * mark-and-roll-back walk is also used by unit_try_place_footprint. */
s32 sim_entity_try_place(void *entity, void *position, s32 spriteCheckMode, s32 placementFlags) {
    s32 Entity_CheckPlacement(void *, void *, s32, s32, void *, s32);
    s32 sim_entity_try_mark_footprint(s32, void *, void *);
    M2C_UNK board_pos_to_fx(M2C_UNK *);
    M2C_UNK fx_copy(void *, s32 *);
    SpriteRef spriteRef;
    s32 fxPos[3];
    s32 fxY, fxX;
    s32 placed = 0;

    if (M2C_FIELD(entity, u8 *, SIM_ENT_PLACED_B)) {
        placed = 0;
        sim_entity_clear_placement(entity);
    }

    spriteRef.vtable = &g_default_pos_vtable;
    spriteRef.pairByte = *(u8 *)((u8 *)&g_default_pos_pair + 4);

    if ((Entity_CheckPlacement(entity, position, 0, spriteCheckMode, (void *)&spriteRef, placementFlags) && sim_entity_try_mark_footprint(g_field_manager, position, entity)) ? 1 : 0) {
        M2C_FIELD(entity, u8 *, SIM_ENT_PLACED_B) = 1;
        M2C_FIELD(entity, u8 *, SIM_ENT_POS_B_X) = M2C_FIELD(position, u8 *, 4);
        M2C_FIELD(entity, u8 *, SIM_ENT_POS_B_Y) = M2C_FIELD(position, u8 *, 5);
        ((M2C_UNK (*)(M2C_UNK *, void *))board_pos_to_fx)(fxPos, (u8 *)entity + SIM_ENT_POS_B);
        fxX = fxPos[1];
        fx_copy((u8 *)entity + SIM_ENT_FX_POS_A, &fxX);
        fxY = fxPos[2];
        fx_copy((u8 *)entity + SIM_ENT_FX_POS_B, &fxY);
        placed = 1;
    }

    ((s32 (*)(void *, s32, s32))sim_entity_update_board_tile)(entity, spriteCheckMode, placementFlags);
    return placed;
}

/* Clear a sim entity's main footprint placement: unmark its tiles from the field manager,
   drop the placed flag, reset the cached tile bytes to the default (empty descriptor)
   position and restore the two fx offsets from g_fx_origin_pos. sp0/sp4 stage the two
   s32 words so fx_copy can store them one at a time. NOTE (same execution): the tile
   and fx reset tail also appears in sim_entity_recheck_placement's closing block; only
   the unmark-and-clear prologue differs. */
void sim_entity_clear_placement(void *entity) {
    M2C_UNK fx_copy(void *, s32 *);
    M2C_UNK sim_entity_unmark_footprint(s32, void *, void *);
    s32 sp4;
    s32 sp0;

    if (M2C_FIELD(entity, u8 *, SIM_ENT_PLACED_B) == 0) {
        return;
    }
    sim_entity_unmark_footprint(g_field_manager, entity + SIM_ENT_POS_B, entity);
    M2C_FIELD(entity, u8 *, SIM_ENT_PLACED_B) = 0;
    M2C_FIELD(entity, u8 *, SIM_ENT_POS_B_X) = (u8)M2C_FIELD(&empty_action_desc, u8 *, 4);
    M2C_FIELD(entity, u8 *, SIM_ENT_POS_B_Y) = (u8)M2C_FIELD(&empty_action_desc, u8 *, 5);
    sp0 = M2C_FIELD(&g_fx_origin_pos, s32 *, 4);
    fx_copy(entity + SIM_ENT_FX_POS_A, &sp0);
    sp4 = M2C_FIELD(&g_fx_origin_pos, s32 *, 8);
    fx_copy(entity + SIM_ENT_FX_POS_B, &sp4);
}

/* Revalidates a placed sim entity's main footprint after its tile changes:
 * recompute the tile from world space, unmark the old main and secondary
 * footprints, recheck and re-mark the main footprint, refresh the cached tile
 * and the two fx offsets, then emit the placement text. The four footprint
 * helpers are two pairs with the same execution -- func_0207DA08/func_0207DDB4
 * mark tiles, func_0207DBFC/func_0207DFB8 unmark them -- each pair walking one
 * of the entity's two cached board positions (POS_A/POS_B). This routine and
 * func_02059C60 run the same check-mark-refresh sequence. */
s32 sim_entity_recheck_placement(void *entity, void *spriteCheckMode, s32 placementFlags) {
    M2C_UNK vector2f_init_xy(void *, void *, void *);
    M2C_UNK vec2_add(void *, void *, void *);
    M2C_UNK world_fx_to_byte_board_pos(void *, void *);
    s32 has_distinct_parent_ref(void *);
    M2C_UNK sim_entity_unmark_footprint(s32, void *, void *);
    s32 Entity_CheckPlacement(void *, void *, s32, s32, void *, s32);
    s32 unit_try_place_footprint(s32, void *, void *);
    M2C_UNK sim_ent_render_state_update_center(void *, void *);
    s32 rng_get_context(void);
    s32 unit_moved_sim_event_create(void *);
    M2C_UNK AddText(void *, s32);
    M2C_UNK fx_copy(void *, s32 *);
    u8 frame[56];
    s32 result;
    u8 *entBytes = (u8 *)entity;
    if ((result = entBytes[SIM_ENT_PLACED_B]) == 0)
        return result;
    *(s32 *)(frame + 20) = 49152;
    *(s32 *)(frame + 16) = 32768;
    vector2f_init_xy(frame + 44, frame + 20, frame + 16);
    vec2_add(frame + 32, entBytes + SIM_ENT_WORLD_POS, frame + 44);
    world_fx_to_byte_board_pos(frame + 24, frame + 32);
    if (frame[28] != entBytes[SIM_ENT_POS_B_X] || frame[29] != entBytes[SIM_ENT_POS_B_Y]) {
        if (has_distinct_parent_ref(entity) == 0)
            return;
    }
    sim_entity_unmark_footprint(g_field_manager, entBytes + SIM_ENT_POS_B, entity);
    entBytes[SIM_ENT_PLACED_B] = 0;
    sim_entity_clear_placement_a(entity);
    if ((result = entBytes[SIM_ENT_PLACED_A]) == 0) {
        *(s32 *)(frame + 8) = (s32)&g_default_pos_vtable;
        frame[12] = *(u8 *)((u8 *)&g_default_pos_pair + 4);
        result = Entity_CheckPlacement(entity, entBytes + SIM_ENT_POS_B, 0, (s32)spriteCheckMode, frame + 8, placementFlags);
        if (result == 0)
            goto skip;
        if (unit_try_place_footprint(g_field_manager, entBytes + SIM_ENT_POS_B, entity) == 0)
            goto skip;
        result = 1;
        goto done;
    skip:
        result = 0;
    done:
        if (result) {
            entBytes[SIM_ENT_PLACED_A] = 1;
            entBytes[SIM_ENT_POS_A_X] = entBytes[SIM_ENT_POS_B_X];
            entBytes[SIM_ENT_POS_A_Y] = entBytes[SIM_ENT_POS_B_Y];
        }
        sim_ent_render_state_update_center(entBytes + SIM_ENT_RENDER_STATE, entity);
        result = rng_get_context();
        AddText((void *)(result + 48), unit_moved_sim_event_create(entBytes + SIM_ENT_UNIT_REF));
    }
    if ((result = entBytes[SIM_ENT_PLACED_B]) != 0)
        return result;
    entBytes[SIM_ENT_POS_B_X] = *(u8 *)((u8 *)&empty_action_desc + 4);
    entBytes[SIM_ENT_POS_B_Y] = *(u8 *)((u8 *)&empty_action_desc + 5);
    *(s32 *)frame = *(s32 *)((u8 *)&g_fx_origin_pos + 4);
    fx_copy(entBytes + SIM_ENT_FX_POS_A, (s32 *)frame);
    *(s32 *)(frame + 4) = *(s32 *)((u8 *)&g_fx_origin_pos + 8);
    fx_copy(entBytes + SIM_ENT_FX_POS_B, (s32 *)(frame + 4));
}

/* Clear a sim entity's secondary (A) footprint: if the entity is not currently
 * occupying its secondary tiles, do nothing; otherwise unmark every tile of that
 * footprint through unit_place_footprint and drop the PLACED_A flag. The main (B)
 * counterpart sim_entity_clear_placement runs the same unmark-and-clear prologue
 * but also resets the cached tile and fx offsets. NOTE (same execution): no
 * byte-identical twin exists; the callee unit_place_footprint is the same walk as
 * sim_entity_unmark_footprint, differing only in the per-tile cell state it clears. */
void sim_entity_clear_placement_a(void *entity) {
    M2C_UNK unit_place_footprint(s32, void *, void *);
    if (M2C_FIELD(entity, u8 *, SIM_ENT_PLACED_A) == 0) {
        return;
    }
    unit_place_footprint(g_field_manager, entity + SIM_ENT_POS_A, entity);
    M2C_FIELD(entity, u8 *, SIM_ENT_PLACED_A) = 0U;
}

/* Return 1 when the entity's cached secondary (A) footprint tile
 * (SIM_ENT_POS_A_X/SIM_ENT_POS_A_Y) lies inside the inclusive board rectangle
 * [minX, maxX] x [minY, maxY], 0 otherwise. NOTE (same execution): no
 * byte-identical twin exists; this is the only min/max board-rect test. */
s32 entity_in_board_rect(void *entity, u32 minX, u32 minY, u32 maxX, u8 maxY) {
    u8 posAX;

    posAX = M2C_FIELD(entity, u8 *, SIM_ENT_POS_A_X);
    if (minX <= (u32)posAX) {
        if (minY <= (u32)M2C_FIELD(entity, u8 *, SIM_ENT_POS_A_Y)) {
            if (maxX >= (u32)posAX) {
                if ((u32)maxY >= (u32)M2C_FIELD(entity, u8 *, SIM_ENT_POS_A_Y)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* Queues an action object on a sim entity: releases the previous queued action
 * through vtable slot ACTION_VT_RELEASE and stores the new one at SIM_ENT_NEXT_ACTION.
 * An action is only queued when the entity's info-gate byte is set, or, when it is
 * clear, when the entity is selectable at a queried tile; otherwise nothing happens.
 * NOTE (same execution): no byte-identical twin; sim_entity_slot_01 releases the same
 * action slots through ACTION_VT_RELEASE and sim_entity_action_step promotes the slot
 * installed here. */
void sim_entity_set_queued_action(void *entity, void *action) {
    void *oldAction;

    if (*(u8 *)(*(void **)(*(void **)((u8 *)entity + SIM_ENT_INFO_PTR) + SIM_ENT_INFO_GATE_PTR) + SIM_ENT_INFO_GATE_BYTE) == 0) {
        if (*(u8 *)((u8 *)entity + UNIT_AT_POS_SELECTABLE) == 0) {
            return;
        }
        oldAction = *(void **)((u8 *)entity + SIM_ENT_NEXT_ACTION);
        if (oldAction != NULL) {
            (*(void (**)(void *))(*(s32 *)oldAction + ACTION_VT_RELEASE))(oldAction);
        }
        *(void **)((u8 *)entity + SIM_ENT_NEXT_ACTION) = action;
    } else {
        oldAction = *(void **)((u8 *)entity + SIM_ENT_NEXT_ACTION);
        if (oldAction != NULL) {
            (*(void (**)(void *))(*(s32 *)oldAction + ACTION_VT_RELEASE))(oldAction);
        }
        *(void **)((u8 *)entity + SIM_ENT_NEXT_ACTION) = action;
    }
}

s32 entity_has_timer_action(void *entity) {
    s32 command_has_timer_action();

    /* Returns whether the entity's active or queued action command contains the
     * timer/attack action entry (SIM_TIMER_ACTION_ID). NOTE (same execution): the
     * two-slot scan is shared with entity_invoke_timer_action_actor, entity_has_action_id and
     * unit_has_action_type, but those run their own helpers/comparisons, so this
     * check has no byte-identical twin. */
    if ((M2C_FIELD(entity, s32 *, SIM_ENT_ACTION) != 0) && (command_has_timer_action() != 0)) {
        return 1;
    }
    if ((M2C_FIELD(entity, s32 *, SIM_ENT_NEXT_ACTION) != 0) && (command_has_timer_action() != 0)) {
        return 1;
    }
    return 0;
}

s32 entity_invoke_timer_action_actor(void *entity, M2C_UNK actor) {
    s32 command_invoke_timer_action_actor(s32, void *, M2C_UNK);
    s32 actionCommand;

    /* Invoke the timer/attack actor attached to the entity's active action command
     * (SIM_ENT_ACTION), returning 0 if the entity has no active action.
     * NOTE (same execution): the same +244 active-action probe is shared with
     * entity_has_timer_action, entity_has_action_id and unit_has_action_type; the timer
     * entry lookup itself is performed by command_invoke_timer_action_actor. */
    actionCommand = M2C_FIELD(entity, s32 *, SIM_ENT_ACTION);
    if (actionCommand == 0) {
        return 0;
    }
    return command_invoke_timer_action_actor(actionCommand, entity, actor);
}

s32 unit_has_action_type(void *entity, s32 actionType) {
    void *action;

    /* Returns whether the entity's active or queued action carries the given type id;
     * ACTION_TYPE_ANY just asks whether it has any action at all.
     * NOTE (same execution): the two-slot action scan is shared with entity_has_timer_action,
     * entity_invoke_timer_action_actor and entity_has_action_id, but the type comparison and the ANY case are
     * unique here, so no byte-identical twin of this function is known. */
    if (actionType == ACTION_TYPE_ANY) {
        if (*(void **)((u8 *)entity + SIM_ENT_ACTION) != NULL || *(void **)((u8 *)entity + SIM_ENT_NEXT_ACTION) != NULL) {
            return 1;
        }
    } else if (((action = *(void **)((u8 *)entity + SIM_ENT_ACTION)) != NULL && actionType == *(s32 *)((u8 *)action + ACTION_TYPE)) ||
               ((action = *(void **)((u8 *)entity + SIM_ENT_NEXT_ACTION)) != NULL && actionType == *(s32 *)((u8 *)action + ACTION_TYPE))) {
        return 1;
    }
    return 0;
}

s32 entity_has_action_id(void *entity) {
    s32 command_has_action_id();

    /* Returns whether the entity's active action command holds the requested action id:
     * a missing SIM_ENT_ACTION fails fast, otherwise the id (still in r1 from the caller)
     * is forwarded untouched to command_has_action_id. NOTE (same execution core):
     * entity_invoke_timer_action_actor and unit_has_action_type open with the same
     * SIM_ENT_ACTION null check but follow it with their own helpers/comparisons, so this
     * two-instruction lookup has no byte-identical twin. */
    if (M2C_FIELD(entity, s32 *, SIM_ENT_ACTION) == 0) {
        return 0;
    }
    return command_has_action_id();
}

#pragma cplusplus on
extern "C" {
/* Returns whether a sim entity's active action (SIM_ENT_ACTION) leaves it commandable:
 * a finished, unrepaired build-capable unit passes immediately; otherwise action types
 * 14/12 pass outright, 4 (and, as a fallback, 2) pass when the action's ACTION_VT_QUERY
 * predicate returns zero. The type-4 flag must stay in callee-saved r7 across the vtable
 * call, hence the comma expression. NOTE (same execution): the info-gate prefix and the
 * 7..19 category switch are shared with the sim_*_entity_command_slot_08 handlers, but no
 * other function in this build runs this action-type check, so there is no byte-for-byte twin. */
s32 unit_action_state_allowed(void *entity) {
    void *action;
    s32 result, ok;
    register s32 r7;
    s32 quickPass, actionType;
    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, SIM_ENT_INFO_PTR), void **, SIM_ENT_INFO_GATE_PTR), u8 *, SIM_ENT_INFO_GATE_BYTE) == 0) {
        s32 isBuildCapable;
        switch (M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY)) {
        case 7: case 8: case 9: case 10: case 11: case 12: case 13:
        case 14: case 15: case 16: case 17: case 18: case 19:
            isBuildCapable = 1;
            break;
        default:
            isBuildCapable = 0;
            break;
        }
        if (isBuildCapable != 0) {
            if (M2C_FIELD(entity, u8 *, SIM_ENT_BUILD_PROGRESS) != SIM_ENT_BUILD_PROGRESS_FULL || M2C_FIELD(entity, u8 *, SIM_ENT_REPAIR_FLAG) != 0) return 0;
            return 1;
        }
    }
    action = M2C_FIELD(entity, void **, SIM_ENT_ACTION);
    if (action == NULL) return 0;
    result = 1;
    ok = result;
    quickPass = result;
    actionType = M2C_FIELD(action, s32 *, ACTION_TYPE);
    if (actionType != ACTION_TYPE_ALLOWED_A && actionType != ACTION_TYPE_ALLOWED_B) quickPass = 0;
    if (!quickPass) {
        if (!((r7 = 0, actionType == ACTION_TYPE_QUERY_A && (*(s32 (**)(void *))(*(s32 *)action + ACTION_VT_QUERY))(action) == 0 && (r7 = 1)), r7 != 0)) ok = 0;
    }
    if (!ok) {
        s32 type2Ok = 0;
        action = M2C_FIELD(entity, void **, SIM_ENT_ACTION);
        if (M2C_FIELD(action, s32 *, ACTION_TYPE) == ACTION_TYPE_QUERY_B &&
            (*(s32 (**)(void *))(*(s32 *)action + ACTION_VT_QUERY))(action) == 0) type2Ok = 1;
        if (!type2Ok) result = 0;
    }
    return result;
}
}
#pragma cplusplus off
void sim_entity_action_step(void *entity) {
    /* Per-frame step of a sim entity's action slots. Resolves the queued action
     * (+248) against the active one (+244), releasing/entering them through the
     * vtable methods, then runs the active action's update. Both resolution
     * paths execute the same release-then-enter sequence on the two slots, so
     * a porter can treat them as one action-switch operation. */
    void func_0205f124(void *);
    void init_action_desc(void *, void *);
    void sim_action_copy_waypoint_board_pos(M2C_UNK, void *);
    void sim_action_copy_embedded_board_pos(M2C_UNK, s32);
    void sim_action_copy_stop_candidate_board_pos(M2C_UNK, s32);
    void sim_action_copy_desc_tile_pos(void *, void *);
    s32 has_distinct_parent_ref(void *);
    void *create_ungarrison_entity_command(void);
    void *sim_create_entity_action(void *);
    void set_unit_facing(void *, void *);
    void set_unit_aux_state(void *, void *);
    void anim_group_advance_step(void *, s32, s32);
    u8 frame[40];
    void *act, *next;
    if (*(u8 *)(*(void **)(*(void **)((u8 *)entity + SIM_ENT_INFO_PTR) + SIM_ENT_INFO_GATE_PTR) + SIM_ENT_INFO_GATE_BYTE) == 0)
        func_0205f124(entity);
    init_action_desc(frame + 32, &empty_action_desc);
    if (*(void **)((u8 *)entity + SIM_ENT_ACTION) &&
        (*(s32(**)(void *, void *))(**(s32 **)((u8 *)entity + SIM_ENT_ACTION) + ACTION_VT_END))(*(void **)((u8 *)entity + SIM_ENT_ACTION), entity)) {
        if (has_distinct_parent_ref(entity) && *(void **)((u8 *)entity + SIM_ENT_NEXT_ACTION) && *(s32 *)(*(u8 **)((u8 *)entity + SIM_ENT_ACTION) + ACTION_TYPE) == 27) {
            if (*(s32 *)(*(u8 **)((u8 *)entity + SIM_ENT_ACTION) + 24) == 2) {
                act = *(void **)((u8 *)entity + SIM_ENT_NEXT_ACTION);
                if (act)
                    (*(void (**)(void *))(*(s32 *)act + ACTION_VT_RELEASE))(act);
                *(void **)((u8 *)entity + SIM_ENT_NEXT_ACTION) = 0;
            }
        } else if (*(void **)((u8 *)entity + SIM_ENT_NEXT_ACTION) && *(s32 *)(*(u8 **)((u8 *)entity + SIM_ENT_NEXT_ACTION) + ACTION_TYPE) == 11) {
            act = *(void **)((u8 *)entity + SIM_ENT_ACTION);
            switch (*(s32 *)((u8 *)act + ACTION_TYPE)) {
            case 20:
                sim_action_copy_waypoint_board_pos(frame + 24, act);
                frame[36] = frame[28];
                frame[37] = frame[29];
                break;
            case 3:
                sim_action_copy_embedded_board_pos(frame + 16, (s32)act);
                frame[36] = frame[20];
                frame[37] = frame[21];
                break;
            case ACTION_TYPE_STOP_CANDIDATE:
                sim_action_copy_stop_candidate_board_pos(frame + 8, (s32)act);
                frame[36] = frame[12];
                frame[37] = frame[13];
                break;
            }
            init_action_desc(frame, frame + 32);
            sim_action_copy_desc_tile_pos(*(void **)((u8 *)entity + SIM_ENT_NEXT_ACTION), frame);
        }
        act = *(void **)((u8 *)entity + SIM_ENT_ACTION);
        if (act)
            (*(void (**)(void *))(*(s32 *)act + ACTION_VT_RELEASE))(act);
        *(void **)((u8 *)entity + SIM_ENT_ACTION) = 0;
    }
    if ((next = *(void **)((u8 *)entity + SIM_ENT_NEXT_ACTION))) {
        if (!*(void **)((u8 *)entity + SIM_ENT_ACTION) ||
            (*(s32(**)(void *, void *, void *))(**(s32 **)((u8 *)entity + SIM_ENT_ACTION) + ACTION_VT_ACCEPT))(*(void **)((u8 *)entity + SIM_ENT_ACTION), entity, next)) {
            act = *(void **)((u8 *)entity + SIM_ENT_ACTION);
            if (act)
                (*(void (**)(void *))(*(s32 *)act + ACTION_VT_RELEASE))(act);
            *(void **)((u8 *)entity + SIM_ENT_ACTION) = 0;
            if (has_distinct_parent_ref(entity) && *(s32 *)(*(u8 **)((u8 *)entity + SIM_ENT_NEXT_ACTION) + ACTION_TYPE) != 27 && *(s32 *)(*(u8 **)((u8 *)entity + SIM_ENT_NEXT_ACTION) + ACTION_TYPE) != 7) {
                act = create_ungarrison_entity_command();
                if (act) {
                    *(void **)((u8 *)entity + SIM_ENT_ACTION) = act;
                    (*(void (**)(void *, void *))(*(s32 *)act + ACTION_VT_ENTER))(act, entity);
                }
            } else
                goto transfer;
        }
        goto done;
    transfer:
        act = *(void **)((u8 *)entity + SIM_ENT_NEXT_ACTION);
        *(void **)((u8 *)entity + SIM_ENT_ACTION) = act;
        (*(void (**)(void *, void *))(*(s32 *)act + ACTION_VT_ENTER))(act, entity);
        *(void **)((u8 *)entity + SIM_ENT_NEXT_ACTION) = 0;
    }
done:
    if (*(void **)((u8 *)entity + SIM_ENT_ACTION) == 0 && has_distinct_parent_ref(entity) == 0) {
        act = sim_create_entity_action(entity);
        *(void **)((u8 *)entity + SIM_ENT_ACTION) = act;
        (*(void (**)(void *, void *))(*(s32 *)act + ACTION_VT_ENTER))(act, entity);
    }
    has_distinct_parent_ref(entity);
    act = *(void **)((u8 *)entity + SIM_ENT_ACTION);
    if (act)
        (*(void (**)(void *, void *))(*(s32 *)act + ACTION_VT_UPDATE))(act, entity);
    if (*(void **)((u8 *)entity + SIM_ENT_OWNER) == 0)
        return;
    if (*(u8 *)((u8 *)entity + SIM_ENT_DIRTY_ACTION)) {
        set_unit_facing(entity, (u8 *)entity + SIM_ENT_ACTION_BUF);
        *(u8 *)((u8 *)entity + SIM_ENT_DIRTY_ACTION) = 0;
    }
    if (*(u8 *)((u8 *)entity + SIM_ENT_DIRTY_AUX)) {
        set_unit_aux_state(entity, *(void **)((u8 *)entity + SIM_ENT_AUX_PTR));
        *(u8 *)((u8 *)entity + SIM_ENT_DIRTY_AUX) = 0;
    }
    anim_group_advance_step(*(void **)((u8 *)entity + SIM_ENT_OWNER), 0, 0);
}

/* Copies the active waypoint of a patrol-style action into a board-position
 * descriptor: +40 points to an 8-byte-stride waypoint array and +60 is the
 * current waypoint index. sim_entity_action_step uses this when an action hands
 * its position on to the next one. NOTE (same execution): no byte-identical twin;
 * the sibling helpers copy an embedded position at action+28 instead. */
void sim_action_copy_waypoint_board_pos(M2C_UNK dstPos, void *action) {
    copy_byte_board_pos(dstPos, M2C_FIELD(action, s32 *, PATROL_CMD_WAYPOINT_ARRAY) + (M2C_FIELD(action, s32 *, PATROL_CMD_WAYPOINT_INDEX) * 8));
}

/* Copy the tagged ByteBoardPos embedded at ACTION_EMBEDDED_POS (+28) of an active sim
 * action into the caller's destination tile descriptor. sim_entity_action_step uses
 * this for a type-3 action handing its tile on to the queued action. NOTE (same
 * execution): byte-identical to func_0205a5f4 and harvest_cmd_copy_action_pos. */
void sim_action_copy_embedded_board_pos(M2C_UNK dstPos, s32 action) {
    M2C_UNK copy_byte_board_pos(M2C_UNK, s32);
    copy_byte_board_pos(dstPos, action + ACTION_EMBEDDED_POS);
}

/* Copy the tagged board position embedded at ACTION_OWN_POS_BASE of a stop-candidate
 * action into the caller's descriptor, for the entity step to pass on to the next
 * action. NOTE (same execution): byte-identical to the type-3 embedded-position helper
 * and to harvest_cmd_copy_action_pos; all three call copy_byte_board_pos with the
 * source at action+28. */
void sim_action_copy_stop_candidate_board_pos(M2C_UNK dstPos, s32 action) {
    copy_byte_board_pos(dstPos, action + ACTION_OWN_POS_BASE);
}

/*
 * Copies a tagged action descriptor's two tile bytes (BOARD_POS_X/Y) into the
 * queued sim action's carried board position at ACTION_TILE_POS. Used by
 * sim_entity_action_step when a finishing action hands its tile on to the next
 * one. NOTE (same execution): user_army_squad_order_effect_set_tile, sim_plotter_set_step_pos and
 * field_cursor_set_query_pos_a run the same byte-pair copy to other offsets.
 */
void sim_action_copy_desc_tile_pos(void *action, void *boardPos) {
    M2C_FIELD(action, u8 *, ACTION_TILE_POS) = (u8)M2C_FIELD(boardPos, u8 *, BOARD_POS_X);
    M2C_FIELD(action, u8 *, ACTION_TILE_POS + 1) = (u8)M2C_FIELD(boardPos, u8 *, BOARD_POS_Y);
}

#pragma cplusplus on
extern "C" void sim_unit_release_query_and_marker(void *unit) {
    void *effect_find_by_id(u32);
    void *get_entity_at_query_pos(void *);
    s32 childIndex;
    s32 posOffset;
    void *found;

    /* Recursively release the units at this unit's queried board positions, send
     * its one-time notify message, then drop its cached marker effect.
     * No byte-identical twin exists in this build. */
    childIndex = 0;
    if (*(s32 *)((u8 *)unit + SIM_ENT_QUERY_POS_COUNT) > 0) {
        posOffset = 0;
        do {
            found = get_entity_at_query_pos(*(u8 **)((u8 *)unit + SIM_ENT_QUERY_POS_LIST) + posOffset);
            if (found != NULL) {
                sim_unit_release_query_and_marker(found);
            }
            childIndex++;
            posOffset += 2;
        } while (childIndex < *(s32 *)((u8 *)unit + SIM_ENT_QUERY_POS_COUNT));
    }
    if (*(u8 *)((u8 *)unit + SIM_ENT_RELEASED_FLAG) == 0 && *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)unit + SIM_ENT_INFO_PTR) + SIM_ENT_INFO_GATE_PTR) + SIM_ENT_INFO_GATE_BYTE) == 0) {
        ((SimUnitNotifyVtbl *)unit)->notify();
    }
    *(u8 *)((u8 *)unit + SIM_ENT_RELEASED_FLAG) = 1;
    if ((u32) * (u32 *)((u8 *)unit + SIM_ENT_MARKER_EFFECT_ID) >= (u32)-1) {
        return;
    }
    found = effect_find_by_id(*(u32 *)((u8 *)unit + SIM_ENT_MARKER_EFFECT_ID));
    if (found == NULL) {
        return;
    }
    ((EffectReleaseVtbl *)found)->release();
}
