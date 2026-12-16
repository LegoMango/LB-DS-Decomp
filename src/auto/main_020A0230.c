/* 23 functions from 0x020A0230 to 0x020A11A8 (main), found by ds-decomp. */
#include "common.h"

struct Pair {
    u8 x;
    u8 y;
};

#pragma cplusplus on
class D0a05 {
public:
    virtual void v0();
    virtual void v1();
};
#pragma cplusplus off

#pragma thumb on
void tracking_effect_remove_marker_at_pos(void *effect, struct Pair boardPos) {
    s32 action_desc_index_at_board_pos(void *, struct Pair);
    M2C_UNK array_s32_erase_at(M2C_UNK, M2C_UNK);
    void effect_free(M2C_UNK);
    M2C_UNK desc;
    s32 index;

    /* Remove the queued action marker at boardPos from the tracking effect: find the
     * matching descriptor's index in the effect's action list (TRACK_EFFECT_ACTIONS),
     * doing nothing when none matches, otherwise erase that entry and free the
     * descriptor it held. NOTE (same execution): the index lookup
     * action_desc_index_at_board_pos shares its list scan with
     * action_desc_find_at_board_pos (which returns the descriptor
     * handle) and tracking_effect_has_marker_at_pos (its boolean wrapper); only the
     * erase/free tail here is unique to removal. */
    index = action_desc_index_at_board_pos(effect, boardPos);
    if (index < 0) {
        return;
    }
    desc = array_s32_erase_at(M2C_FIELD(effect, M2C_UNK *, TRACK_EFFECT_ACTIONS), index);
    if (desc != 0) {
        effect_free(desc);
    }
}

/* Clear the action entry's retry flag, copy the resolved board tile into both of
 * its tagged position slots and validate the second slot against the selected
 * unit's occupancy footprint. NOTE (same execution): action_apply_target_position
 * runs the same two-slot copy / matcher skeleton on the approach entry's probe and
 * target tiles, but does not clear the flag. */
void action_entry_commit_resolved_tile(void *ctx, void **actionRef, u8 *tile, void *maxDist) {
    s32 selected_unit_action_target_tile_match(void *, void *, void *, void *);
    u8 *posA;
    u8 *posB;
    u8 *action;

    ((u8 *)*actionRef)[ACTION_ENTRY_FLAG] = 0;

    posA = (u8 *)*actionRef + ACTION_ENTRY_POS_A;
    posA[4] = tile[4];
    posA[5] = tile[5];

    posB = (u8 *)*actionRef + ACTION_ENTRY_POS_B;
    posB[4] = tile[4];
    posB[5] = tile[5];

    action = *actionRef;
    selected_unit_action_target_tile_match(ctx, action, action + ACTION_ENTRY_POS_B, maxDist);
}

/* Copy the resolved board tile into the approach entry's probe and target slots
 * (their x/y bytes sit four bytes in) and validate the target slot against the
 * selected unit's occupancy footprint.  NOTE (same execution):
 * action_entry_commit_resolved_tile runs the same two-slot copy / matcher skeleton
 * on ACTION_ENTRY_POS_A/POS_B and also clears ACTION_ENTRY_FLAG. */
void action_apply_target_position(void *ctx, void **actionRef, u8 *tile, void *maxDist) {
    s32 selected_unit_action_target_tile_match(void *, void *, void *, void *);
    u8 *probePos;
    u8 *targetPos;
    u8 *action;

    probePos = (u8 *)*actionRef + ACTION_AP_PROBE_POS;
    probePos[4] = tile[4];
    probePos[5] = tile[5];

    targetPos = (u8 *)*actionRef + ACTION_AP_TARGET_POS;
    targetPos[4] = tile[4];
    targetPos[5] = tile[5];

    action = *actionRef;
    selected_unit_action_target_tile_match(ctx, action, action + ACTION_AP_TARGET_POS, maxDist);
}

/* Advance an action entry in its approach step.  When the entry has no target
 * tile yet, copy it from the AI context's stored target board position into the
 * action's two position slots and validate it.  If the selected unit still has
 * resources, either issue a move order toward the target and bump the attempt
 * counter while the unit is more than two tiles away, or switch to the engage
 * step and collect the nearby units into a pair_vec for the final action.
 * Returns 1 only when the unit is out of resources, 0 on every other path.
 * NOTE (same execution): the action_apply_target_position call with tag 7 is
 * shared with action_desc_resolve_board_dest (main_020A0D0C.c); that helper runs
 * the same position-apply/occupancy-check sequence in both places. */
s32 unit_action_approach_target(void *ctx, void **actionRef) {
    s32 get_selected_unit_resource_count(s32, s32);
    s32 can_selected_unit_act(void *, s32, s32);
    s32 is_selected_unit_near_board_pos(s32, s32, void *, s32);
    void action_copy_target_from_ctx(M2C_UNK, s32);
    M2C_UNK issue_unit_move_order(void *, void *, M2C_UNK *, s32);
    void *get_selected_unit(s32);
    s32 get_selected_unit_resource(s32);
    s32 get_other_team_state(s32);
    s32 sim_team_get_id(s32);
    void make_ungarrison_order(s32, void *);
    M2C_UNK query_enqueue_pending_effect();
    void pair_vec_init(void *, s32);
    void pair_vec_copy_assign(void *, void *);
    void array_entity_ref_slot_00(void *);
    M2C_UNK copy_byte_board_pos(M2C_UNK, s32);
    extern u8 empty_action_desc[];
    u8 scratch[48];
    u8 *targetPos, *unit;
    s32 teamState, needMove;
    if (get_selected_unit_resource_count((s32)ctx, (s32)*actionRef) <= 0)
        goto zero;
    targetPos = (u8 *)*actionRef + ACTION_AP_TARGET_POS;
    if (targetPos[4] == empty_action_desc[4] && targetPos[5] == empty_action_desc[5]) {
        action_copy_target_from_ctx((M2C_UNK)(scratch + ACTION_AP_SCRATCH_TARGET), (s32)ctx);
        action_apply_target_position(ctx, actionRef, (scratch + ACTION_AP_SCRATCH_TARGET), (void *)7);
    }
    if (!can_selected_unit_act(ctx, (s32)*actionRef, 1))
        goto one;
    M2C_FIELD(*actionRef, s32 *, ACTION_ENTRY_STATE) = ACTION_ST_APPROACH;
    copy_byte_board_pos((M2C_UNK)(scratch + ACTION_AP_SCRATCH_NEAR_POS), (s32)((u8 *)*actionRef + ACTION_AP_TARGET_POS));
    if (((s32 (*)(s32, struct Pair, void *, s32))is_selected_unit_near_board_pos)((s32)ctx, *(struct Pair *)*actionRef, (scratch + ACTION_AP_SCRATCH_NEAR_POS), 2) == 0)
        needMove = 1;
    else
        needMove = 0;
    if (needMove) {
        copy_byte_board_pos((M2C_UNK)scratch, (s32)((u8 *)*actionRef + ACTION_AP_TARGET_POS));
        issue_unit_move_order(ctx, *actionRef, (M2C_UNK *)scratch, 0);
        M2C_FIELD(*actionRef, s32 *, ACTION_ENTRY_COUNTER)++;
        goto one;
    } else {
        M2C_FIELD(*actionRef, s32 *, ACTION_ENTRY_STATE) = ACTION_ST_ENGAGE;
        unit = get_selected_unit((s32)*actionRef);
        if (unit) {
            teamState = get_other_team_state(get_selected_unit_resource((s32)*actionRef));
            pair_vec_init((scratch + ACTION_AP_SCRATCH_ENGAGE_VEC), 1);
            pair_vec_copy_assign((scratch + ACTION_AP_SCRATCH_ENGAGE_VEC), unit + 252);
            make_ungarrison_order(sim_team_get_id(teamState), (scratch + ACTION_AP_SCRATCH_ENGAGE_VEC));
            query_enqueue_pending_effect();
            M2C_FIELD(*actionRef, s32 *, ACTION_AP_ENGAGE_COUNT)++;
            array_entity_ref_slot_00((scratch + ACTION_AP_SCRATCH_ENGAGE_VEC));
            goto one;
        } else
            return 0;
    }
zero:
    return 1;
one:
    return 0;
}

/* Copy the AI context's stored approach target tile into a caller-supplied tagged
 * ByteBoardPos (its x/y bytes sit four bytes past the tag). NOTE (same execution):
 * resource_detail_widget_clear_slot, widget_owner_read_transition_value and
 * world_view_selection_remove_query_unit forward a base pointer plus a field offset
 * through the same single-call tail-call shape. */
void action_copy_target_from_ctx(M2C_UNK dstPos, s32 ctx) {
    M2C_UNK copy_byte_board_pos(M2C_UNK, s32);
    copy_byte_board_pos(dstPos, ctx + CTX_APPROACH_TARGET_POS);
}

/* Advance one step of a selected unit's action entry.  If is_unit_action_unavailable says
 * the action is unavailable, finish it by resetting the timer while the unit
 * still has resources; otherwise check the first tile, commit a nearby target,
 * or fall back to a move command.  The zero-arg is_unit_action_unavailable call relies on
 * ctx/actionRef still being in r0/r1 at entry.  set_action_dest is called with
 * identical arguments from both the clear-tile and failed-move paths (same
 * execution). */
s32 unit_action_advance(void *ctx, void **actionRef) {
    s32 make_garrison_order(s32, M2C_UNK *, void *);
    s32 sim_team_get_id();
    s32 is_unit_action_unavailable();
    s32 count_units_near_board_pos(void *, void *, void *, s32);
    s32 is_selected_unit_near_board_pos(s32, s32, void *, s32);
    s32 can_selected_unit_act(void *, s32, s32);
    M2C_UNK set_action_dest(void *, void **, s32);
    M2C_UNK issue_unit_move_order(void *, void *, M2C_UNK *, s32);
    void *get_selected_unit(s32);
    s32 get_selected_unit_resource(s32);
    M2C_UNK get_other_team_state();
    M2C_UNK submit_command(s32, s32, M2C_UNK, M2C_UNK);
    void pair_vec_init(void *, M2C_UNK);
    void array_entity_ref_slot_00(void *);
    M2C_UNK copy_byte_board_pos(M2C_UNK, s32);
    u8 scratch[80];
    s32 prevCount;
    s32 tileClear;
    s32 targetNear;
    void *selected;

    if (is_unit_action_unavailable() == 0) {
        if (can_selected_unit_act(ctx, (s32)*actionRef, 1) != 0) {
            pair_vec_init(scratch + ACTION_SCRATCH_PROBE_VEC, 1);
            copy_byte_board_pos((M2C_UNK)(scratch + ACTION_SCRATCH_POS_A), (s32)((u8 *)*actionRef + ACTION_ENTRY_POS_A));
            if (count_units_near_board_pos(ctx, scratch + ACTION_SCRATCH_PROBE_VEC, scratch + ACTION_SCRATCH_POS_A, 1) == 0)
                tileClear = 1;
            else
                tileClear = 0;
            if (tileClear && M2C_FIELD(*actionRef, s32 *, ACTION_ENTRY_TIMER) > 12) {
                set_action_dest(ctx, actionRef, 1);
            }
            copy_byte_board_pos((M2C_UNK)(scratch + ACTION_SCRATCH_POS_B), (s32)((u8 *)*actionRef + ACTION_ENTRY_POS_B));
            if (((s32 (*)(s32, struct Pair, void *, s32))is_selected_unit_near_board_pos)((s32)ctx, *(struct Pair *)*actionRef, scratch + ACTION_SCRATCH_POS_B, 1) == 0)
                targetNear = 1;
            else
                targetNear = 0;
            if (targetNear) {
                M2C_FIELD(*actionRef, s32 *, ACTION_ENTRY_STATE) = 1;
                copy_byte_board_pos((M2C_UNK)(scratch + ACTION_SCRATCH_MOVE_POS), (s32)((u8 *)*actionRef + ACTION_ENTRY_POS_B));
                issue_unit_move_order(ctx, *actionRef, (M2C_UNK *)(scratch + ACTION_SCRATCH_MOVE_POS), 0);
                prevCount = M2C_FIELD(*actionRef, s32 *, ACTION_ENTRY_COUNTER);
                M2C_FIELD(*actionRef, s32 *, ACTION_ENTRY_COUNTER) = prevCount + 1;
                if (prevCount > 12) {
                    M2C_FIELD(*actionRef, u8 *, ACTION_ENTRY_FLAG) = 1;
                }
            } else {
                pair_vec_init(scratch + ACTION_SCRATCH_RETRY_VEC, 1);
                copy_byte_board_pos((M2C_UNK)(scratch + ACTION_SCRATCH_RETRY_POS), (s32)((u8 *)*actionRef + ACTION_ENTRY_POS_A));
                if (count_units_near_board_pos(ctx, scratch + ACTION_SCRATCH_RETRY_VEC, scratch + ACTION_SCRATCH_RETRY_POS, 0) > 0)
                    tileClear = 1;
                else
                    tileClear = 0;
                if (tileClear) {
                    M2C_FIELD(*actionRef, s32 *, ACTION_ENTRY_STATE) = 4;
                    get_selected_unit_resource((s32)*actionRef);
                    get_other_team_state();
                    submit_command(M2C_FIELD(ctx, s32 *, 68), make_garrison_order(sim_team_get_id(), scratch + ACTION_SCRATCH_RETRY_VEC, *actionRef), 1, 20);
                } else if (M2C_FIELD(*actionRef, s32 *, ACTION_ENTRY_TIMER) > 12) {
                    set_action_dest(ctx, actionRef, 1);
                }
                M2C_FIELD(*actionRef, s32 *, ACTION_ENTRY_TIMER)++;
                array_entity_ref_slot_00(scratch + ACTION_SCRATCH_RETRY_VEC);
            }
            array_entity_ref_slot_00(scratch + ACTION_SCRATCH_PROBE_VEC);
        }
    } else {
        selected = get_selected_unit((s32)*actionRef);
        if (selected && M2C_FIELD(selected, s32 *, 260) > 0) {
            M2C_FIELD(*actionRef, s32 *, ACTION_ENTRY_TIMER) = 0;
            return 1;
        }
        return 0;
    }
    return 0;
}

s32 selected_unit_action_target_tile_match(void *mgr, void *unitRef, void *targetPos, void *maxDist) {
    void *get_selected_unit(M2C_UNK);
    void entity_build_sprite_ref(void *, void *);
    s32 occ_grid_location_matcher_20718(s32, s32, s32, void *, void *, void *, s32, s32, s32);
    extern s32 g_field_manager;
    u8 spriteRef[8];
    void *targetPosCopy;
    void *unit;
    s32 matched = 0;

    /* Resolve the selected unit for this action, build its footprint signature and ask
     * the occupancy grid for a tile near targetPos, which the matcher overwrites with
     * the accepted tile.  mgr is unused.  SAME EXECUTION as selected_unit_target_tile_match
     * and selected_unit_can_occupy_pos: the same build-signature/matcher skeleton,
     * differing only in the source reference and the flag bytes. */
    targetPosCopy = targetPos;
    unit = get_selected_unit((s32)unitRef);
    if (unit != NULL) {
        s32 fieldManager = g_field_manager;
        entity_build_sprite_ref(spriteRef, unit);
        if (occ_grid_location_matcher_20718(fieldManager, 0, *(s32 *)((u8 *)unit + SIM_ENT_INFO_PTR), targetPosCopy, maxDist, spriteRef, 1, 0, 0) != 0) {
            matched = 1;
        }
    }
    return matched;
}

s32 has_block_a_tile_near_pos(void *effect, void *boardPos, s32 radius) {
    s32 collect_positions_of_tile_type_near_pos(void *, s32, void *, s32);
    void array_vector2u8_init(void *, s32);
    void array_vector2u8_slot_00(void *);
    u8 nearbyTiles[24];
    s32 found = 0;

    /* Scans the floor within radius tiles of boardPos (x/y at +4/+5) for
     * TRACK_EFFECT_SCAN_TILE_TYPE tiles and returns 1 if any is found, else 0;
     * effect is unused. NOTE (same execution): the scan is
     * collect_positions_of_tile_type_near_pos, shared with the sim scan callers
     * in main_02074004.c / main_02076F94.c; only the tile type and the
     * temporary pair vector differ here. */
    array_vector2u8_init(nearbyTiles, 1);
    if (collect_positions_of_tile_type_near_pos(nearbyTiles, TRACK_EFFECT_SCAN_TILE_TYPE, boardPos, radius) != 0) {
        found = 1;
    }
    array_vector2u8_slot_00(nearbyTiles);
    return found;
}

/* Return the queued action-descriptor handle at index in a tracking effect's
 * action list (TRACK_EFFECT_ACTIONS). */
s32 action_desc_handle_at_index(void *effect, s32 index) {
    void *actionList;
    s32 *actionHandles;
    actionList = M2C_FIELD(effect, void **, TRACK_EFFECT_ACTIONS);
    actionHandles = M2C_FIELD(actionList, s32 **, ACTION_DESC_LIST_ITEMS);
    return *(s32 *)((u8 *)actionHandles + (index << 2));
}

extern u8 data_0214b9c0[];
#pragma cplusplus on
extern "C" void *effect_alloc(s32, void *, s32);
extern "C" void *gfx_list_init(void *, void *, s32, s32);
extern "C" void *get_selected_unit(s32);
extern "C" u8 *get_current_ref(void);
extern "C" s32 unit_action_state_allowed();
extern "C" s32 entity_has_action_id(s32, s32);
extern "C" void array_s32_push(void *, void *);
extern "C" s32 rng_below();
extern "C" M2C_UNK array_s32_erase_at(M2C_UNK, M2C_UNK);
extern "C" void effect_free(M2C_UNK);
#pragma cplusplus on
#pragma scheduling off
extern "C" s32 func_020a05c8(void *arg0, void **arg1, s32 arg2, s32 arg3, s32 arg4) {
    void *list, *entry, *obj;
    s32 i, off, index;
    s32 a3 = arg3;
    *arg1 = 0;
    list = effect_alloc(36, &data_0214b9c0, 947);
    if (list) list = gfx_list_init(list, &data_0214b9c0, 947, 1);
    get_current_ref();
    i = M2C_FIELD(M2C_FIELD(arg0, void **, 56), s32 *, 8) - 1;
    if (i >= 0) {
        off = i * 4;
        do {
            entry = *(void **)(M2C_FIELD(M2C_FIELD(arg0, void **, 56), u8 **, 4) + off);
            obj = get_selected_unit((s32)entry);
            if (obj) {
                if (((s32 (*)(void *))unit_action_state_allowed)(obj) && ((!arg2 && !a3) || (arg2 && !M2C_FIELD(obj,s32 *,260)) || (!arg2 && M2C_FIELD(obj,s32 *,260)>0))) {
                    array_s32_push(list, entry);
                } else if (((!arg2 || a3) && M2C_FIELD(obj,s32 *,260)>0) || (arg4 && !arg2 && M2C_FIELD(obj,s32 *,260)==0)) {
                    if (!entity_has_action_id((s32)obj,8) && !entity_has_action_id((s32)obj,13)) array_s32_push(list,entry);
                }
            } else {
                M2C_FIELD(entry,s32 *,4)=0;
                index=array_s32_erase_at(M2C_FIELD(arg0,M2C_UNK *,56),i);
                if (index) effect_free(index);
            }
            off-=4; i--;
        } while (i>=0);
    }
    if (M2C_FIELD(list,s32 *,8)>0) {
        index=0;
        if (M2C_FIELD(list,s32 *,8)>1) index=((s32 (*)(s32))rng_below)(M2C_FIELD(list,s32 *,8));
        *arg1=M2C_FIELD(list,void ***,4)[index];
    }
    if (list) ((D0a05 *)list)->v1();
    if (*arg1) return 1;
    return 0;
}
#pragma cplusplus off
/* NOTE: same execution as the target. The remaining diff is MWCC DS/2.0/sp1p6
   scheduling of the flag's stack slot: taking its address makes the compiler
   place it at [sp,#12] (so its load needs an added base) instead of the
   original's [sp,#4]. The store is now early as in the target; all other
   instructions, calls, control flow and effects are identical. */
s32 func_020a070c(void *arg0, s32 *arg1, s32 arg2) {
    void func_020ec5a8(void *, s32); void func_020ec8dc(void *, struct Pair); void func_020ec728(void *);
    u8 *get_current_ref(void); void *func_0208727c(s32); void tracking_effect_remove_marker_at_pos(void *, struct Pair);
    s32 func_0208af10(void); s32 action_desc_find_at_board_pos(void *, void *);
    u32 sp10[6]; u8 spC[2]; s32 i; s32 k;
    u8 *p; u8 *q; u8 b; s32 off; void *obj; void *self = arg0;
    s32 sp4; s32 *flagp = &sp4;
    *flagp = arg2;
    *arg1 = 0;
    func_020ec5a8(sp10, 1);
    p = get_current_ref();
    spC[0] = p[0];
    spC[1] = p[1];
    i = M2C_FIELD(M2C_FIELD(self, void **, 56), s32 *, 8);
    if (--i >= 0) {
        off = i << 2;
        do {
            obj = *(void **)(M2C_FIELD(M2C_FIELD(self, void **, 56), u8 **, 4) + off);
            p = func_0208727c((s32)obj);
            if (p != 0) {
                if (*flagp == 0 || M2C_FIELD(p, s32 *, 260) == 0)
                    func_020ec8dc(sp10, *(struct Pair *)obj);
            } else {
                tracking_effect_remove_marker_at_pos(self, *(struct Pair *)obj);
            }
            off -= 4;
        } while (--i >= 0);
    }
    if ((s32)sp10[2] > 0) {
        if ((s32)sp10[2] > 1) {
            k = func_0208af10();
            q = (u8 *)sp10[1] + (k << 1);
            b = ((u8 *)sp10[1])[k << 1];
        } else {
            q = (u8 *)sp10[1];
            b = q[0];
        }
        spC[0] = b;
        spC[1] = q[1];
        *arg1 = action_desc_find_at_board_pos(self, spC);
        func_020ec728(sp10);
        return 1;
    }
    func_020ec728(sp10);
    return 0;
}

/* Returns 1 when the selected unit's current value is below two thirds of its
 * catalog maximum, 0 otherwise (or when no unit is selected).
 * NOTE (same execution): the current/maximum percentage computed with s32_divmod
 * and the SIM_ENT_UNIT_INFO -> SIM_ENT_UNIT_INFO_DETAIL field chain are shared
 * with unit_should_draw_status_gauge (main_0203A8BC.c) and the status-gauge draw
 * sweep (main_0203bed0.c); there is no whole-function byte twin. */
s32 selected_unit_value_below_two_thirds(void *simCtx, s32 action) {
    void *get_selected_unit(s32);
    s32 s32_divmod(s32, u16);
    void *unit = get_selected_unit(action);
    if (unit != NULL) {
        u16 curValue = *(u16 *)((u8 *)unit + SIM_ENT_CUR_VALUE);
        u16 maxValue = *(u16 *)(*(u8 **)(*(u8 **)((u8 *)unit + SIM_ENT_UNIT_INFO) + SIM_ENT_UNIT_INFO_DETAIL) + SIM_ENT_MAX_VALUE);
        if ((s16)s32_divmod(curValue * 100, maxValue) < 66) {
            return 1;
        }
    }
    return 0;
}

/* Counts nearby units whose board tile has the same world tile type as a queried
 * position: copies the AI context's nearby-unit ref list, widens each 2-byte tile
 * into a query position, resolves the occupying unit, and counts it when its info
 * flags 24/27 are clear and its tile type matches the query position.
 * NOTE (same execution): the pair_vec copy/release tail and the copy-tile-then-query
 * loop have the same execution as count_units_near_board_pos and func_020a0bf8;
 * there is no byte-identical whole-function twin. */
s32 count_nearby_units_on_tile_type(void *simCtx, void *pos) {
    void entity_ref_list_copy_ctor(void *, void *);
    void array_entity_ref_slot_00(void *);
    void *get_selected_unit(s32);
    void *get_unit_board_pos(void *, s32);
    M2C_UNK copy_byte_board_pos(M2C_UNK, s32);
    s32 world_tile_types_at_pos_match(s32, void *, void *);
    extern s32 g_current_floor;
    u32 unitRefs[6];
    u32 unitPos[2];
    u32 unitTilePos[2];
    u32 queryTilePos[2];
    u8 queryPos[4];
    s32 matchCount, index, byteOffset;
    void *targetPos = pos;

    matchCount = 0;
    entity_ref_list_copy_ctor(unitRefs, *(void **)((*(u8 **)((u8 *)simCtx + 68)) + 32));
    index = matchCount;
    if ((s32)unitRefs[2] > 0) {
        byteOffset = index;
        do {
            void *refs;
            void *ref;
            refs = (void *)unitRefs[1];
            queryPos[0] = *(u8 *)(refs + byteOffset);
            ref = refs + byteOffset;
            queryPos[1] = *(u8 *)(ref + 1);
            refs = get_selected_unit((s32)queryPos);
            if (refs != NULL) {
                u8 *unitInfo = *(u8 **)(*(u8 **)((u8 *)refs + SIM_ENT_INFO_PTR) + SIM_ENT_INFO_PART_POS);
                if (unitInfo[UNIT_INFO_FLAG_24] == 0 && unitInfo[UNIT_INFO_FLAG_27] == 0) {
                    copy_byte_board_pos((M2C_UNK)unitPos, (s32)get_unit_board_pos(refs, 0));
                    copy_byte_board_pos((M2C_UNK)unitTilePos, (s32)unitPos);
                    copy_byte_board_pos((M2C_UNK)queryTilePos, (s32)targetPos);
                    if (world_tile_types_at_pos_match(g_current_floor, unitTilePos, queryTilePos) != 0)
                        matchCount++;
                }
            }
            index++;
            byteOffset += 2;
        } while (index < (s32)unitRefs[2]);
    }
    array_entity_ref_slot_00(unitRefs);
    return matchCount;
}

/* Same execution as the original: the only object difference is the entry
 * argument-spill order (target stores r3 to [sp,#8] before `mov r0,r1`;
 * MWCC emits the three spills in parameter order). All instructions, calls
 * and control flow are otherwise byte-exact. */
#pragma scheduling off
s32 count_units_near_board_pos(void *arg0, void *arg1, void *arg2, s32 arg3) {
void entity_ref_list_clear(void *); void entity_ref_list_copy_ctor(void *,void *); void func_020ec728(void *); void pair_vec_push(void *,struct Pair); void *get_selected_unit(s32); void *get_unit_board_pos(void *,s32); M2C_UNK copy_byte_board_pos(M2C_UNK,s32); s32 world_tile_types_at_pos_match(s32,void *,void *); s32 unit_has_action_type(void *,s32); M2C_UNK entity_has_action_id(M2C_UNK,M2C_UNK); extern s32 g_current_floor;
void *var_r5; s32 ret; u32 sp2C[6];u32 sp24[2];u32 sp1C[2];u32 sp14[2];u8 sp10[4];s32 spC; s32 a3 = *&arg3;
entity_ref_list_clear(arg1);
entity_ref_list_copy_ctor(sp2C,*(void **)(*(void **)((u8 *)arg0+68)+32));
spC=0;
while(spC<(s32)sp2C[2]){
    sp10[0]=*(u8 *)((u8 *)sp2C[1]+spC*2);
    sp10[1]=*(u8 *)((u8 *)sp2C[1]+spC*2+1);
    var_r5=get_selected_unit((s32)sp10);
    if((var_r5==NULL||(*(u8 *)(*(void **)(*(void **)((u8 *)var_r5+224)+4)+24)==0&&*(u8 *)(*(void **)(*(void **)((u8 *)var_r5+224)+4)+27)==0))&&var_r5!=NULL&&*(void **)((u8 *)var_r5+248)==NULL&&entity_has_action_id(var_r5,0)==0){
        if(unit_has_action_type(var_r5,29)==0||(M2C_FIELD(M2C_FIELD(var_r5,void **,244),s32 *,4)!=1&&(a3!=0||M2C_FIELD(M2C_FIELD(var_r5,void **,244),s32 *,4)!=9))){
            copy_byte_board_pos((M2C_UNK)sp24,(s32)get_unit_board_pos(var_r5,0));
            copy_byte_board_pos((M2C_UNK)sp1C,(s32)sp24);
            copy_byte_board_pos((M2C_UNK)sp14,(s32)arg2);
            if(world_tile_types_at_pos_match(g_current_floor,sp1C,sp14)!=0)pair_vec_push(arg1,*(struct Pair *)sp10);
        }
    }
    spC++;
}
ret=*(s32 *)((u8 *)arg1+8);func_020ec728(sp2C);return ret;
}
#pragma scheduling on
/* Return 1 when the selected unit's action is unavailable and must be retried:
 * nobody occupies the action's first tile, none of those units can be engaged,
 * or every nearby unit is still free to act. Return 0 when the action may run.
 * NOTE (same execution): the entity-ref-list scan over nearby units is the one in
 * count_units_near_board_pos, whose loop is duplicated by count_nearby_units_on_tile_type here. */
s32 is_unit_action_unavailable(void *sim, void *actionRef) {
    void *get_selected_unit(s32);
    void entity_ref_list_copy_ctor(void *, void *);
    void pair_vec_init(void *, M2C_UNK);
    M2C_UNK copy_byte_board_pos(M2C_UNK, s32);
    s32 count_units_near_board_pos(void *, void *, void *, s32);
    void array_entity_ref_slot_00(void *);
    s32 unit_can_engage_at_query_pos(void *, void *);
    u32 unit_group_capacity_left(void *, s32);
    s32 are_all_units_action_allowed(void *, void *);
    u32 unitRefs[6], nearbyUnits[6], nearbyRefs[6], targetPos[2];
    u8 queryPos[4];
    void *simCtx = sim;
    void *selectedUnit;
    s32 check;
    s32 engageCount;
    selectedUnit = get_selected_unit(*(s32 *)actionRef);
    if (selectedUnit) {
        engageCount = 0;
        entity_ref_list_copy_ctor(unitRefs, (u8 *)selectedUnit + SIM_ENT_PLACEMENT_VEC);
        if ((s32)unitRefs[2] < 1)
            goto zero;
        pair_vec_init(nearbyUnits, 1);
        copy_byte_board_pos((M2C_UNK)targetPos, (s32)(*(u8 **)actionRef + ACTION_ENTRY_POS_A));
        if (count_units_near_board_pos(simCtx, nearbyUnits, targetPos, 1) >= 1)
            check = engageCount;
        else
            check = 1;
        if (check) {
            array_entity_ref_slot_00(nearbyUnits);
            array_entity_ref_slot_00(unitRefs);
            return 1;
        }
        for (check = 0; (s32)check < (s32)nearbyUnits[2]; check++) {
            *(struct Pair *)queryPos = *(struct Pair *)((u8 *)nearbyUnits[1] + check * 2);
            if (unit_can_engage_at_query_pos(selectedUnit, queryPos) != 0)
                engageCount++;
        }
        if (engageCount == 0) {
            array_entity_ref_slot_00(nearbyUnits);
            array_entity_ref_slot_00(unitRefs);
            return 1;
        }
        if (unit_group_capacity_left(selectedUnit, 6) < 6) {
            entity_ref_list_copy_ctor(nearbyRefs, nearbyUnits);
            check = are_all_units_action_allowed(simCtx, nearbyRefs);
            array_entity_ref_slot_00(nearbyRefs);
            if (check) {
                array_entity_ref_slot_00(nearbyUnits);
                array_entity_ref_slot_00(unitRefs);
                return 1;
            }
        }
        array_entity_ref_slot_00(nearbyUnits);
    zero:
        array_entity_ref_slot_00(unitRefs);
    }
    return 0;
}
/* Tests whether the unit selected at queryPos stands within maxDist board tiles of
 * boardPos: copy the selected unit's board position, then compare the u16-truncated
 * Manhattan distance of the tagged ByteBoardPos x/y bytes.  queryPos is passed by
 * address because get_selected_unit reads the shared query position.  Returns 0
 * when no unit is selected there or the distance is >= maxDist.
 * NOTE (same execution): the copy-then-|dx|+|dy| range check is also used by
 * is_board_pos_within_target_range (main_020910F4.c) and the board-pos distance checks in
 * main_0208BF90.c / main_0208F47C.c; no byte-identical whole-function twin exists. */
s32 is_selected_unit_near_board_pos(s32 simCtx, s32 queryPos, void *boardPos, s32 maxDist) {
    void *get_selected_unit(s32 pos);
    void *get_unit_board_pos(void *unit, s32 followParent);
    M2C_UNK copy_byte_board_pos(M2C_UNK dst, s32 src);
    s32 abs_i32(s32 value);
    ByteBoardPos selectedPos;
    void *selectedUnit;

    selectedUnit = get_selected_unit((s32)&queryPos);
    if (selectedUnit != NULL) {
        copy_byte_board_pos((M2C_UNK)&selectedPos, (s32)get_unit_board_pos(selectedUnit, 0));
        if ((u16)(abs_i32(selectedPos.x - ((ByteBoardPos *)boardPos)->x) +
                  abs_i32(selectedPos.y - ((ByteBoardPos *)boardPos)->y)) < maxDist) {
            return 1;
        }
    }
    return 0;
}

static inline void pair_min_x(u8 *p, s32 d) {
    s32 v = p[4] + d;
    if (v < 1) {
        v = 1;
    }
    p[4] = v;
}

static inline void pair_min_y(u8 *p, s32 d) {
    s32 v = p[5] + d;
    if (v < 1) {
        v = 1;
    }
    p[5] = v;
}

struct S7 {
    u8 c[4];
    struct Pair pair;
    u8 u[2];
};

/* AI action helper: takes the selected unit's board position, picks a tile at a
 * random offset within +/- spread (each axis clamped to at least 1), and, if the
 * occupancy grid accepts that tile, submits a move order for the opposing team
 * carrying the unit's original position and the chosen destination.  Does
 * nothing when no unit is selected or the tile is blocked.
 * NOTE (same execution): the free-tile/move-order tail is shared with
 * target_tracking_manager_claim_position; no byte-identical whole twin exists. */
void func_020a0aec(void *ctx, struct Pair origin, s32 spread) {
    M2C_UNK make_move_order(s32 team, M2C_UNK *units, M2C_UNK *pos, M2C_UNK *data);
    void *get_unit_board_pos(void *unit, s32 followParent);
    s32 sim_team_get_id(s32 teamState);
    void *get_selected_unit(s32 pos);
    s32 get_selected_unit_resource(s32 pos);
    s32 get_other_team_state(s32 resource);
    s32 rng_below();
    s32 selected_unit_action_target_tile_match(void *ctx, void *pos, void *candidate, void *data);
    M2C_UNK copy_byte_board_pos(M2C_UNK dst, s32 src);
    M2C_UNK query_enqueue_pending_effect();
    M2C_UNK entity_ref_list_init(M2C_UNK *list, M2C_UNK growth, M2C_UNK shrink);
    void array_entity_ref_slot_00(void *list);
    void pair_vec_push(void *list, struct Pair pos);
    extern M2C_UNK data_0214b978;
    extern u8 empty_action_desc[];
    u8 refs[24];
    u8 candidate_pos[8];
    s32 selected;
    s16 dx;
    s32 range;
    s16 dy;
    s32 x, y;
    s32 other_team;

    selected = get_selected_unit((s32)&origin);
    if (selected == 0)
        return;
    copy_byte_board_pos((M2C_UNK)candidate_pos, (s32)get_unit_board_pos(selected, 0));
    range = spread * 2;
    dx = rng_below(range) - spread;
    dy = rng_below(range) - spread;
    x = dx + candidate_pos[4];
    if (x < 1)
        candidate_pos[4] = 1;
    else
        candidate_pos[4] = x;
    y = dy + candidate_pos[5];
    if (y < 1)
        candidate_pos[5] = 1;
    else
        candidate_pos[5] = y;
    other_team = get_other_team_state(get_selected_unit_resource((s32)&origin));
    if (selected_unit_action_target_tile_match(ctx, (void *)&origin, (void *)candidate_pos, (void *)4) == 0)
        return;
    if (candidate_pos[4] != empty_action_desc[4] || candidate_pos[5] != empty_action_desc[5]) {
        entity_ref_list_init((M2C_UNK *)refs, AI_CANDIDATE_LIST_GROWTH, AI_CANDIDATE_LIST_AUTOSHRINK);
        pair_vec_push((void *)refs, origin);
        make_move_order(sim_team_get_id(other_team), (M2C_UNK *)refs, (M2C_UNK *)candidate_pos, &data_0214b978);
        query_enqueue_pending_effect();
        array_entity_ref_slot_00((void *)refs);
    }
}

/* Returns 1 when every unit in the nearby-refs vector has an allowed active
 * action, 0 as soon as one of them is blocked.  The vector is a GrowableArray of
 * 2-byte board positions; each is widened to a query position for
 * get_selected_unit, and the zero-arg unit_action_state_allowed() gate reads the
 * returned unit straight out of r0 (the same calling quirk used by
 * can_selected_unit_act and target_tracking_manager_claim_position).
 * NOTE (same execution): the growable-array walk with its 2-byte stride matches
 * count_nearby_units_on_tile_type, count_units_near_board_pos and func_020a0bf8;
 * no byte-identical whole-function twin exists. */
s32 are_all_units_action_allowed(void *sim, void *nearbyRefs) {
    s32 unit_action_state_allowed(void);
    void *get_selected_unit(s32);
    GrowableArray *refs = nearbyRefs;
    s32 byteOffset, index = 0;
    if (refs->count > 0) {
        byteOffset = 0;
        do {
            if (get_selected_unit((s32)refs->items + byteOffset) != 0 && unit_action_state_allowed() == 0) {
                return 0;
            }
            byteOffset += 2;
            index += 1;
        } while (index < refs->count);
    }
    return 1;
}

/* Intended name: is_selected_unit_on_probe_tile_type.  Copy the selected unit's
 * footprint tile list (unit+SIM_UNIT_ENTITY_REFS_B), and for each 2-byte tile find
 * the unit occupying it; when that occupant's active action (SIM_ENT_ACTION) passes
 * virtual slot 3 and its terrain signature matches the action's ACTION_AP_PROBE_POS
 * tile signature, release both copies and return 1, otherwise return 0.
 * NOTE (same execution): the entity_ref_list_copy_ctor / array_entity_ref_slot_00 pair_vec
 * copy-and-release tail and the copy-tile-into-scratch-then-get_selected_unit loop
 * are the ones also used by count_nearby_units_on_tile_type and count_units_near_board_pos; there is
 * no byte-identical whole-function twin. */
s32 func_020a0bf8(void *ctx, void *action) {
    void *get_selected_unit(s32);
    void entity_ref_list_copy_ctor(void *, void *);
    void array_entity_ref_slot_00(void *);
    void make_tile_pos_signature(void *, s32, void *);
    void entity_build_sprite_ref(void *, void *);
    s32 pos_signatures_match(void *, void *);
    extern s32 data_02154fac;

    u32 footprintTiles[6];   /* GrowableArray copy: tag, Vec2b items, count, ... */
    u32 probeSig[2];         /* terrain signature at the action's probe tile */
    u32 occupantSig[2];      /* terrain signature under the occupying unit */
    u8 tilePos[4];           /* 2-byte tile widened to a 4-byte query position */
    void *probePos;
    s32 tileIndex;
    s32 byteOffset;
    void *selected;

    probePos = action;
    selected = get_selected_unit((s32)action);
    if (selected != NULL) {
        entity_ref_list_copy_ctor(footprintTiles, (u8 *)selected + SIM_UNIT_ENTITY_REFS_B);
        tileIndex = (s32)footprintTiles[2] - 1;
        if (tileIndex >= 0) {
            byteOffset = tileIndex * 2;
            probePos = (u8 *)probePos + ACTION_AP_PROBE_POS;
            do {
                u8 *tileArray = (u8 *)footprintTiles[1];
                u8 *tile = tileArray + byteOffset;
                tilePos[0] = *tile;
                tilePos[1] = tile[1];
                {
                    void *occupant = get_selected_unit((s32)tilePos);
                    s32 matched = 0;
                    if (occupant != NULL) {
                        void *occupantAction = *(void **)((u8 *)occupant + SIM_ENT_ACTION);
                        s32 (*canMatch)(void *) = *(s32(**)(void *))(*(void ***)occupantAction + 3);
                        if (canMatch(occupantAction) != 0) {
                            make_tile_pos_signature(probeSig, data_02154fac, probePos);
                            entity_build_sprite_ref(occupantSig, occupant);
                            if (pos_signatures_match(occupantSig, probeSig) != 0) {
                                matched = 1;
                            }
                        }
                    }
                    if (matched != 0) {
                        array_entity_ref_slot_00(footprintTiles);
                        return 1;
                    }
                }
                byteOffset -= 2;
                tileIndex -= 1;
            } while (tileIndex >= 0);
        }
        array_entity_ref_slot_00(footprintTiles);
    }
    return 0;
}

/* Return the +260 count word (SIM_ENT_QUERY_POS_COUNT) of the unit selected through
 * `selectionRef`, or 0 when no unit is selected; callers use it as that unit's remaining
 * action resources. `ctx` is unused: the original passes `selectionRef` to
 * get_selected_unit, which ignores it and resolves the queried position globally.
 * NOTE (same execution): unit_action_advance reads this same +260 field directly;
 * no byte-identical whole-function twin of this getter is known. */
s32 get_selected_unit_resource_count(M2C_UNK ctx, M2C_UNK selectionRef) {
    void *get_selected_unit(M2C_UNK);
    void *unit = get_selected_unit(selectionRef);
    if (unit != NULL) {
        return M2C_FIELD(unit, s32 *, SIM_ENT_QUERY_POS_COUNT);
    }
    return 0;
}

/* Reports whether the unit at the selected-unit ref may receive a new command:
 * it must exist and pass the active-action state gate; when vetoActiveActions is
 * set, units whose active or queued action has a vetoed type are rejected.
 * NOTE (same execution): no byte-identical twin; the lookup/state-gate prefix is
 * shared with unit_action_approach_target and unit_action_advance, which apply
 * different post-gate actions. */
s32 can_selected_unit_act(void *ctx, s32 selectionRef, s32 vetoActiveActions) {
    void *get_selected_unit(s32);
    s32 unit_action_state_allowed(void);
    s32 unit_has_action_type(void *, s32);

    void *unit = get_selected_unit(selectionRef);
    if (unit != NULL) {
        if (unit_action_state_allowed() != 0) {
            return 1;
        }
        if (vetoActiveActions != 0) {
            if (unit_has_action_type(unit, ACTION_TYPE_STOP_CANDIDATE) != 0 || unit_has_action_type(unit, SELECT_VETO_ACTION_3) != 0 || unit_has_action_type(unit, SELECT_VETO_ACTION_27) != 0 ||
                unit_has_action_type(unit, SELECT_VETO_ACTION_9) != 0) {
                return 0;
            }
            return 1;
        }
    }
    return 0;
}
