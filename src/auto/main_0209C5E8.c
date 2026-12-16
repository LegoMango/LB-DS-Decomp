/* 16 functions from 0x0209C5E8 to 0x0209D5A8 (main), found by ds-decomp. */
#include "common.h"
typedef struct {
    u8 x, y;
} Pair_0209d21c;
typedef struct {
    u8 x;
} One;

#pragma thumb on
static inline void store_query_pair(u8 *dst, u8 *src, s32 offset) {
    dst[0] = src[offset];
    dst[1] = src[offset + 1];
}
/* Store `enable` as the entity's target-tracking flag. Enabling while a tracking
 * effect is already assigned (id >= 0) is ignored; otherwise the attach happens
 * only outside mode 2 and when a resolved target tile exists. Disabling always
 * detaches. Returns the flag left in place.
 * NOTE (same execution): unit_target_tracker_set performs the attach/detach and
 * unit_try_enable_target_tracking / func_0209c348 feed this same gate; no
 * byte-identical twin of this function is known. */
u8 unit_update_target_tracking(void *unit, u8 enable) {
    void unit_target_tracker_set(void *, u8);
    M2C_FIELD(unit, u8 *, TRACK_UNIT_FLAG) = enable;
    if ((enable != 0) && ((s32)M2C_FIELD(unit, s32 *, TRACK_UNIT_EFFECT_ID) > -1)) {
        return 0U;
    }
    if ((enable == 0) || ((M2C_FIELD(unit, s32 *, UJ_UNIT_MODE) != 2) && (M2C_FIELD(unit, u8 *, UJ_ACTION_TARGET_X) != 0))) {
        unit_target_tracker_set(unit, enable);
    }
    return M2C_FIELD(unit, u8 *, TRACK_UNIT_FLAG);
}

/* Attach or detach `unit`'s target-tracking marker. When enabling, resolve the
 * unit's target tile, create a tracking effect there and remember its id; when
 * disabling, release the effect and reset the marker fields and stored tiles.
 * NOTE (same execution): no byte-identical twin of this attach/detach pair is known. */
void unit_target_tracker_set(void *unit, u8 enable) {
    s32 board_pos_registry_get(void);
    s32 board_pos_registry_lookup(s32, s32);
    s32 resolve_unit_target(void *);
    void unit_find_tracking_effect(s32, M2C_UNK);
    s32 target_manager_create_tracking_effect(s32, void *, void *);
    void target_tracking_manager_release_effect_by_id(s32, s32, s32);
    void entity_ref_list_clear(void *);
    void copy_byte_board_pos(void *, void *);
    extern u8 empty_action_desc[];

    void *unit_ptr = unit;
    s32 tracking_mgr;
    s32 effect_id;
    void *state_obj;
    s32 zero;
    u8 target_pos[8];
    u8 default_pos_a[8];
    u8 default_pos_b[8];

    tracking_mgr = board_pos_registry_lookup(board_pos_registry_get(), (s32)unit_ptr + TRACK_UNIT_TARGET_INDEX);

    if (enable != 0) {
        state_obj = M2C_FIELD(unit_ptr, void **, UNIT_VT_PTR);
        if (state_obj != 0) {
            if (M2C_FIELD(state_obj, s32 *, UNIT_VT_STATE) == 3) {
                return;
            }
        }

        unit_ptr = (u8 *)unit_ptr + TRACK_UNIT_ACTIVE;
        if (*(u8 *)unit_ptr != 0) {
            return;
        }

        unit_ptr = unit;
        M2C_FIELD(unit_ptr, s32 *, TRACK_UNIT_EFFECT_ID) = -1;
        copy_byte_board_pos(target_pos, (u8 *)resolve_unit_target(unit_ptr) + 28);
        M2C_FIELD(unit_ptr, s32 *, TRACK_UNIT_EFFECT_ID) = target_manager_create_tracking_effect(tracking_mgr, &unit, target_pos);
        unit_find_tracking_effect((s32)unit_ptr, M2C_FIELD(unit_ptr, s32 *, TRACK_UNIT_EFFECT_ID));
        effect_id = M2C_FIELD(unit_ptr, s32 *, TRACK_UNIT_EFFECT_ID);
        M2C_FIELD(unit_ptr, u8 *, TRACK_UNIT_ACTIVE) = 1;
        M2C_FIELD(unit_ptr, s32 *, TRACK_UNIT_EFFECT_ID) = effect_id;
    } else {
        unit_ptr = unit;
        entity_ref_list_clear((u8 *)unit_ptr + TRACK_UNIT_REF_LIST);
        effect_id = M2C_FIELD(unit_ptr, s32 *, TRACK_UNIT_EFFECT_ID);
        if (effect_id >= 0) {
            target_tracking_manager_release_effect_by_id(tracking_mgr, effect_id, 0);
        }

        unit_ptr = unit;
        zero = 0;
        M2C_FIELD(unit_ptr, u8 *, TRACK_UNIT_FLAG) = zero;
        M2C_FIELD(unit_ptr, u8 *, TRACK_UNIT_ACTIVE) = zero;
        M2C_FIELD(unit_ptr, s32 *, TRACK_UNIT_EFFECT_ID) = zero - 1;
        M2C_FIELD(unit_ptr, u8 *, 100) = zero;
        copy_byte_board_pos(default_pos_a, empty_action_desc);
        M2C_FIELD(unit_ptr, u8 *, 108) = default_pos_a[4];
        M2C_FIELD(unit_ptr, u8 *, 109) = default_pos_a[5];
        copy_byte_board_pos(default_pos_b, empty_action_desc);
        M2C_FIELD(unit_ptr, u8 *, 116) = default_pos_b[4];
        *(u8 *)((u8 *)unit_ptr + 117) = default_pos_b[5];
    }
}

/* Find the target-tracking effect with id `effectId` bound to `unit`: resolve the
 * unit's tracking manager from the board-position registry at TRACK_UNIT_TARGET_INDEX,
 * then search that manager's effect list.
 * NOTE (same execution): unit_target_tracker_set, unit_refresh_tracking_marker and the
 * squad/quest callers all resolve the manager through the same board_pos_registry_lookup
 * on TRACK_UNIT_TARGET_INDEX; none is a byte-identical twin of this lookup helper. */
void unit_find_tracking_effect(s32 unit, s32 effectId) {
    s32 board_pos_registry_get();
    s32 board_pos_registry_lookup(s32, s32);
    void *target_tracking_manager_find_effect_by_id(s32, s32);
    target_tracking_manager_find_effect_by_id(board_pos_registry_lookup(board_pos_registry_get(), unit + TRACK_UNIT_TARGET_INDEX), effectId);
}

/* Refresh a unit's target-tracking marker: ignore units with no marker, detach
 * when no engageable target is ready, otherwise advance the bound tracking effect
 * and detach it once that effect is done (or the unit's mode becomes 1).
 * NOTE (same execution): unit_target_tracker_set performs the attach/detach;
 * no byte-identical twin of this per-tick validator is known. */
void unit_refresh_tracking_marker(void *unit) {
    M2C_UNK func_0209f254(void *);
    void *effect;
    s32 effectState;

    if (M2C_FIELD(unit, u8 *, TRACK_UNIT_ACTIVE) == 0)
        return;
    if (M2C_FIELD(unit, u8 *, ACTION_TRACK_TARGET_READY) == 0) {
        unit_update_target_tracking(unit, 0);
        return;
    }
    effect = ((void *(*)(s32, s32))unit_find_tracking_effect)((s32)unit, M2C_FIELD(unit, s32 *, TRACK_UNIT_EFFECT_ID));
    if (M2C_FIELD(unit, s32 *, UJ_UNIT_MODE) == 1) {
        unit_update_target_tracking(unit, 0);
    }
    func_0209f254(effect);
    effectState = M2C_FIELD(effect, s32 *, TRACK_EFFECT_STATE);
    if (effectState == TRACK_EFFECT_ACTIVE)
        return;
    if (effectState != TRACK_EFFECT_DONE)
        return;
    unit_update_target_tracking(unit, 0);
}

extern u8 empty_action_desc[], g_default_pos_vtable[], g_default_pos_pair[], data_0214b8e8[], data_0214b8f0[], data_0214b900[], data_0214b8fc[];
extern void *g_current_floor;
#pragma scheduling off
void func_0209c774(void *a, s32 flag) {
    s32 action_has_valid_target(void), unit_action_state_allowed(void), pair_vec_index_of(void *, void *), world_tile_types_at_pos_match(void *, void *, void *), action_resolve_target_tile(void *, void *), Entity_CheckPlacement(void *, void *, s32, s32, void *, s32), occ_grid_find_bare_part_location(s32, void *, u32, void *, s32), make_move_order(s32, void *, void *, void *), submit_command(void *, s32, s32, s32), func_0211acdc(s32), resolve_unit_target(void *);
    void *get_selected_unit(void *), *get_unit_board_pos(void *, s32);
    void pair_vec_take(void *, void *, s32), copy_byte_board_pos(void *, void *), vector2u8_init(void *), entity_build_sprite_ref(void *, void *), pair_vec_init(void *, s32), func_020ec728(void *), entity_ref_list_init(void *, s32, s32), action_pick_target_pos_from_queried_unit(void *, void *), func_0209c11c(void *, Pair_0209d21c, void *);
    s32 pair_vec_push(void *, Pair_0209d21c);
    u8 cmdA[24], cmdB[24], cmdD[24], cmdC[24];
    u8 pos[8], tmpD0[8], posA[8], tmpC0[8], posB[8], tB0[8], tA8[8], tA0[8], t98[8], fld[8], t88[8], t80[8], t78[8], t70[8], t68[8], t60[8], t58[8], fb50[8], earlyPos[4];
    s32 i, offset, earlyIdx;
    void *obj;
    void *tmp708;
    s32 v2;
    s32 tmpData7_1, tmpData7_2, tmpData9_1, tmpData9_2, v1_7, vE;
    volatile s32 v1_C;
    volatile s32 rE2;
    void *pE2;
    s32 rE;
    void *pE;
    s32 rD;
    void *pD;
    if (action_has_valid_target() == 0)
        return;
    if (M2C_FIELD(M2C_FIELD(a, void **, 32), s32 *, 8) == 0)
        return;
    if (M2C_FIELD(a, u16 *, 12) > 75)
        flag = 1;
    i = 0;
    offset = 0;
    do {
        obj = get_selected_unit((u8 *)M2C_FIELD(M2C_FIELD(a, void **, 32), u8 **, 4) + offset);
        if (!obj)
            continue;
        if (M2C_FIELD(M2C_FIELD(M2C_FIELD(obj, void **, 352), void **, 8), u8 *, 92) == 5) {
            earlyPos[2] = M2C_FIELD(obj, u8 *, 220);
            earlyPos[3] = M2C_FIELD(obj, u8 *, 221);
            earlyIdx = pair_vec_index_of(M2C_FIELD(a, void **, 32), earlyPos + 2);
            if (earlyIdx > -1) {
                pair_vec_take(earlyPos, M2C_FIELD(a, void **, 32), earlyIdx);
                return;
            }
            continue;
        }
        if (!unit_action_state_allowed() && flag) {
            copy_byte_board_pos(pos, empty_action_desc);
            switch (M2C_FIELD(a, s32 *, 16)) {
            case 7: {
                copy_byte_board_pos(tmpD0, get_unit_board_pos(obj, 0));
                vector2u8_init(posA);
                if (M2C_FIELD(a, u8 *, 92)) {
                    if (M2C_FIELD(a, volatile u8 *, 108) != empty_action_desc[4] || M2C_FIELD(a, volatile u8 *, 109) != empty_action_desc[5]) {
                        posA[4] = M2C_FIELD(a, volatile u8 *, 108);
                        posA[5] = M2C_FIELD(a, volatile u8 *, 109);
                        vE = 1;
                    } else {
                        vE = 0;
                    }
                    if (vE) {
                        tmpData7_1 = (s32)g_current_floor;
                        copy_byte_board_pos(tA8, tmpD0);
                        copy_byte_board_pos(tB0, posA);
                        if (world_tile_types_at_pos_match((void *)tmpData7_1, tA8, tB0))
                            goto v1code;
                    }
                    if (M2C_FIELD(a, volatile u8 *, 116) != empty_action_desc[4] || M2C_FIELD(a, volatile u8 *, 117) != empty_action_desc[5]) {
                        posA[4] = M2C_FIELD(a, volatile u8 *, 116);
                        posA[5] = M2C_FIELD(a, volatile u8 *, 117);
                        vE = 1;
                    } else {
                        vE = 0;
                    }
                    if (vE) {
                        tmpData7_2 = (s32)g_current_floor;
                        copy_byte_board_pos(t98, tmpD0);
                        copy_byte_board_pos(tA0, posA);
                        if (world_tile_types_at_pos_match((void *)tmpData7_2, t98, tA0))
                            break;
                    }
                }
            v1code:
                v1_7 = 0;
                if (action_resolve_target_tile(a, posA)) {
                    *(void **)fld = g_default_pos_vtable;
                    fld[4] = g_default_pos_pair[4];
                    if (!Entity_CheckPlacement(obj, posA, 0, 0, fld, 0))
                        v1_7 = 1;
                }
                if (v1_7) {
                    entity_build_sprite_ref(t88, obj);
                    occ_grid_find_bare_part_location(M2C_FIELD(obj, s32 *, 352), posA, 14, t88, 0);
                    pair_vec_init(cmdA, 1);
                    pair_vec_push(cmdA, *(Pair_0209d21c *)((u8 *)M2C_FIELD(M2C_FIELD(a, void **, 32), u8 **, 4) + offset));
                    submit_command(a, make_move_order(M2C_FIELD(a, s32 *, 40), cmdA, posA, data_0214b900), 1, 20);
                    func_020ec728(cmdA);
                }
                break;
            }
            case 9: {
                copy_byte_board_pos(tmpC0, get_unit_board_pos(obj, 0));
                vector2u8_init(posB);
                if (M2C_FIELD(a, u8 *, 92)) {
                    tmp708 = ((void *(*)(void *, s32))unit_find_tracking_effect)(a, M2C_FIELD(a, s32 *, 96));
                    v1_C = tmp708 && M2C_FIELD(M2C_FIELD(tmp708, void **, 56), s32 *, 8) > 0;
                    if (!v1_C) {
                        action_resolve_target_tile(a, posB);
                        goto Cphase;
                    }
                    if (M2C_FIELD(a, volatile u8 *, 92)) {
                    if (M2C_FIELD(a, volatile u8 *, 108) != empty_action_desc[4] || M2C_FIELD(a, volatile u8 *, 109) != empty_action_desc[5]) {
                        posB[4] = M2C_FIELD(a, volatile u8 *, 108);
                        posB[5] = M2C_FIELD(a, volatile u8 *, 109);
                        vE = 1;
                    } else {
                        vE = 0;
                    }
                    if (vE) {
                        tmpData9_1 = (s32)g_current_floor;
                        copy_byte_board_pos(t78, tmpC0);
                        copy_byte_board_pos(t80, posB);
                        if (world_tile_types_at_pos_match((void *)tmpData9_1, t78, t80))
                            goto toC11c;
                    }
                    if (M2C_FIELD(a, volatile u8 *, 116) != empty_action_desc[4] || M2C_FIELD(a, volatile u8 *, 117) != empty_action_desc[5]) {
                        posB[4] = M2C_FIELD(a, volatile u8 *, 116);
                        posB[5] = M2C_FIELD(a, volatile u8 *, 117);
                        vE = 1;
                    } else {
                        vE = 0;
                    }
                    if (vE) {
                        tmpData9_2 = (s32)g_current_floor;
                        copy_byte_board_pos(t68, tmpC0);
                        copy_byte_board_pos(t70, posB);
                        if (world_tile_types_at_pos_match((void *)tmpData9_2, t68, t70))
                            goto Cphase;
                    }
                    }
                toC11c:
                    if (((s32 (*)(void *, Pair_0209d21c, void *))func_0209c11c)(a, *(Pair_0209d21c *)((u8 *)obj + 220), posB))
                        goto Cphase;
                    break;
                Cphase:
                    entity_ref_list_init(cmdB, 1, 1);
                    v1_C = 1;
                    if (!M2C_FIELD(M2C_FIELD(M2C_FIELD(obj, void **, 224), void **, 4), u8 *, 27)) {
                        copy_byte_board_pos(t60, posB);
                        copy_byte_board_pos(t58, tmpC0);
                        if (!world_tile_types_at_pos_match(g_current_floor, t58, t60))
                            v1_C = 0;
                    }
                    if (v1_C) {
                        v2 = func_0211acdc(tmpC0[4] - posB[4]);
                        v2 += func_0211acdc(tmpC0[5] - posB[5]);
                        if ((u16)v2 > 4) {
                            pair_vec_push(cmdB, *(Pair_0209d21c *)((u8 *)obj + 220));
                            submit_command(a, make_move_order(M2C_FIELD(a, s32 *, 40), cmdB, posB, data_0214b8e8), 1, 20);
                            func_020ec728(cmdB);
                        }
                    }
                }
                break;
            }
            case 10: {
                action_pick_target_pos_from_queried_unit(fb50, a);
                pos[4] = fb50[4];
                pos[5] = fb50[5];
                if (pos[4] != empty_action_desc[4] || pos[5] != empty_action_desc[5]) {
                    pD = get_unit_board_pos(obj, 0);
                    rD = func_0211acdc(pos[4] - ((u8 *)pD)[4]);
                    rD += func_0211acdc(pos[5] - ((u8 *)pD)[5]);
                    if ((u16)rD < M2C_FIELD(a, u8 *, 146))
                        break;
                    pair_vec_init(cmdD, 1);
                    pair_vec_push(cmdD, *(Pair_0209d21c *)((u8 *)obj + 220));
                    submit_command(a, make_move_order(M2C_FIELD(a, s32 *, 40), cmdD, pos, data_0214b8f0), 0, 20);
                    func_020ec728(cmdD);
                }
                break;
            }
            case 11: {
                action_resolve_target_tile(a, pos);
                if (!flag) {
                    pE = get_unit_board_pos(obj, 0);
                    rE = func_0211acdc(pos[4] - ((u8 *)pE)[4]);
                    rE += func_0211acdc(pos[5] - ((u8 *)pE)[5]);
                    if ((u16)rE > M2C_FIELD(a, u8 *, 146)) {
                        if (!resolve_unit_target(a))
                            break;
                        pE2 = get_unit_board_pos(obj, 0);
                        rE2 = func_0211acdc(pos[4] - ((u8 *)pE2)[4]);
                        rE2 += func_0211acdc(pos[5] - ((u8 *)pE2)[5]);
                        vE = (u16)rE2;
                        rE2 = vE;
                        if (vE <= M2C_FIELD((u8 *)resolve_unit_target(a) + 44, u8 *, 0))
                            break;
                        pair_vec_init(cmdC, 1);
                        pair_vec_push(cmdC, *(Pair_0209d21c *)((u8 *)obj + 220));
                        submit_command(a, make_move_order(M2C_FIELD(a, s32 *, 40), cmdC, pos, data_0214b8fc), 0, 20);
                        func_020ec728(cmdC);
                    }
                }
                break;
            }
            }
        }
        offset += 2;
    } while (++i < M2C_FIELD(M2C_FIELD(a, void **, 32), s32 *, 8) && obj);
}
/* AI command helper: on a periodic tick, scan the job's selected-unit list and try
 * to queue a scattered move/attack order toward a target tile. The target tile is
 * taken from the current target info (useTargetPos), the caller's hint buffer, or
 * a fallback; each candidate is signature-checked against the unit, jittered by a
 * bounded random offset, and accepted when the grid placement check fails.
 * The "init order / append unit ref / build+submit order / release slot" tail has
 * the same execution as the case-7/10/11 bodies of func_0209c774 and the issue
 * paths of sim_issue_stop_order_to_selected_units and issue_selected_units_command in this file. */
void sim_scatter_move_entity_command(void *self, s32 useTargetPos, void *hintPos) {
    s32 make_move_order(s32, void *, void *, void *);
    s32 pos_signatures_match(void *, void *);
    void make_tile_pos_signature(void *, s32, void *);
    s32 unit_action_state_allowed(void);
    void *get_unit_board_pos(void *, s32);
    void entity_build_sprite_ref(void *, void *);
    s32 occ_grid_find_bare_part_location(s32, void *, u32, void *, s32);
    s32 rng_below(s32);
    void action_pick_target_pos_from_queried_unit(void *, void *);
    void pick_action_target_pos(void *, Pair_0209d21c, void *);
    s32 resolve_unit_target(void *);
    void pair_vec_init(void *, s32);
    void array_entity_ref_slot_00(void *);
    s32 pair_vec_push();
    s32 pos_list_is_empty(void *);
    void make_board_pos_from_byte_pos(void *, void *);
    void copy_byte_board_pos(void *, void *);
    extern s32 data_02154fac;
    extern u8 data_0214b8ec[];
    u8 order[24], targetPos[8], scatter[8], fallbackPos[8], unitSig[8], targetSig[8], fallbackPos2[8], unitSig2[8], targetSig2[8], unitSig3[8];
    void *unit, *ref;
    s32 index, listOffset, searchRadius, check;
    u32 scatterRange;
    searchRadius = 6;
    copy_byte_board_pos(targetPos, empty_action_desc);
    if (pos_list_is_empty(M2C_FIELD(self, void **, 32)))
        return;
    ref = (void *)resolve_unit_target(self);
    if (useTargetPos && ref) {
        targetPos[4] = M2C_FIELD(ref, u8 *, 32);
        targetPos[5] = M2C_FIELD(ref, u8 *, 33);
        searchRadius = (u32)(M2C_FIELD(ref, u8 *, 44) << 23) >> 24;
    } else if (((volatile u8 *)hintPos)[4] != empty_action_desc[4] || ((u8 *)hintPos)[5] != empty_action_desc[5]) {
        targetPos[4] = ((u8 *)hintPos)[4];
        targetPos[5] = ((u8 *)hintPos)[5];
    } else {
        action_pick_target_pos_from_queried_unit(fallbackPos, self);
        targetPos[4] = fallbackPos[4];
        targetPos[5] = fallbackPos[5];
    }
    index = 0;
    listOffset = 0;
    scatterRange = searchRadius * 2;
    scatterRange += 10;
    do {
        unit = (void *)get_selected_unit(M2C_FIELD(M2C_FIELD(self, void **, 32), u8 **, 4) + listOffset);
        if (unit && unit_action_state_allowed()) {
            make_board_pos_from_byte_pos(scatter, empty_action_desc);
            pick_action_target_pos(self, *(Pair_0209d21c *)((u8 *)unit + 220), targetPos);
            entity_build_sprite_ref(unitSig, unit);
            make_tile_pos_signature(targetSig, data_02154fac, targetPos);
            check = pos_signatures_match(unitSig, targetSig) == 0;
            if (check) {
                action_pick_target_pos_from_queried_unit(fallbackPos2, self);
                targetPos[4] = fallbackPos2[4];
                targetPos[5] = fallbackPos2[5];
                entity_build_sprite_ref(unitSig2, unit);
                make_tile_pos_signature(targetSig2, data_02154fac, targetPos);
                check = pos_signatures_match(unitSig2, targetSig2) == 0;
                if (check) {
                    ref = get_unit_board_pos(unit, 0);
                    targetPos[4] = ((u8 *)ref)[4];
                    targetPos[5] = ((u8 *)ref)[5];
                }
            }
            ((s16 *)scatter)[2] = rng_below(scatterRange) - searchRadius - 5;
            ((s16 *)scatter)[3] = rng_below(scatterRange) - searchRadius - 5;
            targetPos[4] += ((s16 *)scatter)[2];
            targetPos[5] += ((s16 *)scatter)[3];
            entity_build_sprite_ref(unitSig3, unit);
            check = occ_grid_find_bare_part_location(M2C_FIELD(unit, s32 *, 352), targetPos, searchRadius, unitSig3, 0) == 0;
            if (!check) {
                pair_vec_init(order, 1);
                ((s32 (*)(void *, Pair_0209d21c))pair_vec_push)(order, *(Pair_0209d21c *)((u8 *)unit + 220));
                submit_command(self, make_move_order(M2C_FIELD(self, s32 *, 40), order, targetPos, data_0214b8ec), 0, 20);
                array_entity_ref_slot_00(order);
            }
        }
        listOffset += 2;
        index++;
    } while (index < M2C_FIELD(M2C_FIELD(self, void **, 32), s32 *, 8) && unit);
}
#pragma thumb off

#pragma thumb on
/* Submit a stop order for `entity`: build a stop command from the entity's squad
 * id and its entity-ref list, then submit it at priority 1 with a 20-tick lifetime.
 * NOTE (same execution): the make_stop_order + submit_command stop-order tail is
 * the same as in sim_issue_stop_order_to_selected_units and the SIM_ORDER_STOP
 * case of issue_selected_units_command in this file, but those build a
 * one-element ref vector per unit; no byte-identical whole-function twin. */
void entity_submit_stop_order(void *entity) {
    s32 make_stop_order(s32 issuingRef, s32 refSource);
    M2C_UNK submit_command(void *squad, s32 order, M2C_UNK priority, M2C_UNK lifetime);
    submit_command(entity, make_stop_order(M2C_FIELD(entity, s32 *, SQUAD_ID), M2C_FIELD(entity, s32 *, SQUAD_ENTITY_REFS)), 1, 20);
}

s32 unit_has_action_type(void *, s32);

/* Same execution as the original. The only residual diff is MWCC's choice of
 * stack-addressing base for the two pair bytes: target `add r0,sp,#4;
 * strb [r0,#0/#1]`, build `add r0,sp,#0; strb [r0,#4/#5]`. Both compute the
 * same addresses (sp+4/sp+5), so the function behaves byte-for-byte the same.
 * Its matched sibling count_query_units_in_category has the same loop shape but a different
 * match condition, so it is not a same-execution instance. */
#pragma scheduling off
// SAME EXECUTION as target: the three residual operand-only rows are a MWCC
// DS/2.0/sp2p2 -O4,p postpass artifact (pair-base folding) — target emits
// `add r0,sp,#4; strb [r0,#0]/[r0,#1]`, this build `add r0,sp,#0; strb [r0,#4]/[r0,#5]`.
// Effective addresses (sp+4/sp+5), calls, values and control flow are identical.
s32 func_0209cf68(void *arg0) {
    struct { volatile s32 result; u8 pair[2]; } local;
    s32 i = 0, offset;
    void *obj, *arr;
    local.result = 0;
    arr = M2C_FIELD(arg0, void **, 32);
    if (M2C_FIELD(arr, s32 *, 8) > 0) {
        offset = local.result;
        do {
            u8 *bytes = M2C_FIELD(arr, u8 **, 4);
            local.pair[0] = bytes[offset];
            local.pair[1] = bytes[offset + 1];
            obj = func_0208727c(local.pair);
            if (obj && func_0205a118(obj, 29)) {
                void *self = M2C_FIELD(obj, void **, 244);
                local.result = ((s32 (*)(void *))(*(void ***)self)[3])(self);
            }
            i++;
            offset += 2;
            arr = M2C_FIELD(arg0, void **, 32);
        } while (i < M2C_FIELD(arr, s32 *, 8));
    }
    return local.result;
}
#pragma scheduling on
/* Submit a stop order for every selected unit whose active action is of the
 * stoppable kind (ACTION_TYPE_STOP_CANDIDATE); the scan stops at the first
 * missing unit. Each order carries just that unit's pair in a one-element pair
 * vector, which is released after submission.
 * NOTE (same execution): the init-pair-vector / append-unit-ref / build+submit
 * order / release-slot tail is identical to the stop/move/attack paths in
 * issue_selected_units_command, sim_scatter_move_entity_command and
 * func_0209c774; no byte-identical twin.
 */
void sim_issue_stop_order_to_selected_units(void *self) {
    void pair_vec_init(void *, s32);
    void array_entity_ref_slot_00(void *);
    void *unit;
    s32 listOffset;
    s32 unitCount;
    void *unitList;
    s32 index;
    u8 stopOrderRefs[24];

    index = 0;
    unitList = M2C_FIELD(self, void **, 32);
    unitCount = M2C_FIELD(unitList, s32 *, PAIR_VEC_COUNT);
    if (unitCount >= 1) {
        listOffset = index;
        do {
            u8 *selectedRefs = M2C_FIELD(M2C_FIELD(self, void **, 32), u8 **, PAIR_VEC_LIST);
            unit = (void *)get_selected_unit(selectedRefs + listOffset);
            if (unit != NULL && M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_ACTION), s32 *, ACTION_TYPE) == ACTION_TYPE_STOP_CANDIDATE) {
                pair_vec_init(stopOrderRefs, 1);
                selectedRefs = M2C_FIELD(M2C_FIELD(self, void **, 32), u8 **, PAIR_VEC_LIST);
                pair_vec_push(stopOrderRefs, *(Pair_0209d21c *)(selectedRefs + listOffset));
                submit_command(self, make_stop_order(M2C_FIELD(self, s32 *, 40), (s32)stopOrderRefs), 1, 20);
                array_entity_ref_slot_00(stopOrderRefs);
            }
            unitList = M2C_FIELD(self, void **, 32);
            listOffset += 2;
        } while (++index < M2C_FIELD(unitList, s32 *, PAIR_VEC_COUNT) && unit != NULL);
    }
}

/* Issue an attack (15), move (23) or stop (31) order to each selected unit whose
 * movement destination matches the target tile and whose kind is listed in the
 * caller's command-options byte array.  For attacks the target tile comes from the
 * unit under the cursor instead.
 * NOTE (same execution): the "init pair vector / append unit ref / build+submit
 * order / release slot" tail is identical in cases 23/15/31 and matches the order
 * paths of sim_issue_stop_order_to_selected_units and sim_scatter_move_entity_command in this file. */
void issue_selected_units_command(void *self, s32 commandOptions, s32 command, void *targetPos, void *targetRef) {
    void *get_selectable_unit_at_queried_pos(void *);
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    void *get_unit_board_pos(void *, s32);
    void entity_build_sprite_ref(void *, void *);
    void make_tile_pos_signature(void *, s32, void *);
    s32 pos_signatures_match(void *, void *);
    void copy_byte_board_pos(void *, void *);
    void pair_vec_init(void *, s32);
    void array_entity_ref_slot_00(void *);
    s32 array_u8_is_empty(s32);
    s32 array_u8_contains(s32, u8);
    s32 make_move_order(s32, void *, void *, void *);
    s32 make_attack_order(s32, void *, Vec2b);
    s32 make_stop_order(s32, s32);
    s32 submit_command(void *, s32, s32, s32);
    extern s32 data_02154fac;
    extern u8 data_0214b904[];
    u8 moveOrder[24], attackOrder[24], stopOrder[24], targetTile[8], unitSig[8], tileSig[8];
    s32 index, check;
    void *unitSub;
    s32 listOffset;
    void *unit, *queriedUnit, *selectedList;

    index = 0;
    copy_byte_board_pos(targetTile, targetPos);
    if (command == SIM_ORDER_ATTACK) {
        queriedUnit = get_selectable_unit_at_queried_pos(targetRef);
        if (!queriedUnit)
            return;
        queriedUnit = get_unit_board_pos(queriedUnit, 1);
        targetTile[4] = ((u8 *)queriedUnit)[4];
        targetTile[5] = ((u8 *)queriedUnit)[5];
    }
    selectedList = M2C_FIELD(self, void **, 32);
    if (!selectedList || !M2C_FIELD(selectedList, s32 *, 8))
        return;
    listOffset = 0;
    do {
        unit = (void *)get_selected_unit((u8 *)M2C_FIELD(selectedList, void **, 4) + listOffset);
        if (unit) {
            entity_build_sprite_ref(unitSig, unit);
            make_tile_pos_signature(tileSig, data_02154fac, targetTile);
            check = pos_signatures_match(unitSig, tileSig) == 0;
            if (!check) {
                unitSub = M2C_FIELD(unit, void **, 244);
                check = array_u8_is_empty(commandOptions);
                if (!check)
                    check = array_u8_contains(commandOptions, (u8)M2C_FIELD(unitSub, s32 *, 4));
                if (!unitSub || check) {
                    switch (command) {
                    case SIM_ORDER_MOVE:
                        if (((u8 *)targetPos)[4] != empty_action_desc[4] || ((u8 *)targetPos)[5] != empty_action_desc[5]) {
                            pair_vec_init(moveOrder, 1);
                            pair_vec_push(moveOrder, *(Vec2b *)((u8 *)unit + 220));
                            submit_command(self, make_move_order(M2C_FIELD(self, s32 *, 40), moveOrder, targetPos, data_0214b904), 0, 20);
                            array_entity_ref_slot_00(moveOrder);
                        }
                        break;
                    case SIM_ORDER_ATTACK:
                        check = same_unit_ref(targetRef, get_current_ref()) == 0;
                        if (check) {
                            pair_vec_init(attackOrder, 1);
                            pair_vec_push(attackOrder, *(Vec2b *)((u8 *)unit + 220));
                            submit_command(self, make_attack_order(M2C_FIELD(self, s32 *, 40), attackOrder, *(Vec2b *)targetRef), 0, 20);
                            array_entity_ref_slot_00(attackOrder);
                        }
                        break;
                    case SIM_ORDER_STOP:
                        pair_vec_init(stopOrder, 1);
                        pair_vec_push(stopOrder, *(Vec2b *)((u8 *)unit + 220));
                        submit_command(self, make_stop_order(M2C_FIELD(self, s32 *, 40), (s32)stopOrder), 0, 20);
                        array_entity_ref_slot_00(stopOrder);
                        break;
                    }
                }
            }
        }
        selectedList = M2C_FIELD(self, void **, 32);
        listOffset += 2;
    } while (++index < M2C_FIELD(selectedList, s32 *, 8) && unit);
}

/* Add a board tile to a group command's selected-unit list if it is not there
 * already: cache the first tile, flag special units, plan a move once the list
 * reaches one entry, and enable targeting when the tile matches the command's
 * target.  Returns whether the tile was added.  No same-execution sibling exists
 * for this insert path (find_similar found no duplicate). */
s32 command_add_selected_pos(void *command, u32 pos, ...) {
    s32 pos_list_contains(void *, void *);
    s32 pair_vec_push();
    s32 get_selected_unit();
    void vector2u8_init(void *);
    s32 user_job_action_resolve_target_tile(void *, void *);
    void copy_byte_board_pos(void *, void *);
    void *get_unit_board_pos(void *, s32);
    void user_job_plan_move_order(void *, void *, s32, s32);
    s32 resolve_unit_target(void *);
    void entity_build_sprite_ref(void *, void *);
    void make_tile_pos_signature(void *, s32, void *);
    s32 pos_signatures_match(void *, void *);
    extern s32 data_02154fac;

    u8 emptyPos[8], targetPos[8], unitPos[8], unitSig[8], tileSig[8];
    s32 contained, matches;
    void *unit, *unitInfo, *job;
    void *self = command;
    u8 *pair, *stage;

    contained = pos_list_contains(M2C_FIELD(self, void **, GROUP_CMD_POS_LIST), &pos);
    if (contained == 0) {
        if (M2C_FIELD(M2C_FIELD(self, void **, GROUP_CMD_POS_LIST), s32 *, PAIR_VEC_COUNT) == 0) {
            M2C_FIELD(self, u8 *, GROUP_CMD_FIRST_POS) = ((u8 *)&pos)[0];
            M2C_FIELD(self, u8 *, GROUP_CMD_FIRST_POS + 1) = ((u8 *)&pos)[1];
        }
        ((s32 (*)(void *, Pair_0209d21c))pair_vec_push)(M2C_FIELD(self, void **, GROUP_CMD_POS_LIST), *(Pair_0209d21c *)&pos);
        unit = (void *)get_selected_unit(&pos);
        if (unit) {
            unitInfo = M2C_FIELD(M2C_FIELD(unit, void **, 224), void **, 4);
            if (M2C_FIELD(unitInfo, u8 *, 26) && !M2C_FIELD(unitInfo, u8 *, 24))
                M2C_FIELD(self, u8 *, GROUP_CMD_SPECIAL_TILE_FLAG) = 1;
        }
        if (M2C_FIELD(M2C_FIELD(self, void **, GROUP_CMD_POS_LIST), s32 *, PAIR_VEC_COUNT) == 1) {
            job = M2C_FIELD(self, void **, GROUP_CMD_JOB_OBJECT);
            if (job && !M2C_FIELD(job, s32 *, 36)) {
                vector2u8_init(emptyPos);
                if (!user_job_action_resolve_target_tile(M2C_FIELD(self, void **, GROUP_CMD_JOB_OBJECT), emptyPos)) {
                    copy_byte_board_pos(unitPos, get_unit_board_pos(unit, 0));
                    user_job_plan_move_order(M2C_FIELD(self, void **, GROUP_CMD_JOB_OBJECT), unitPos, 0, 0);
                }
            }
        }
        if (M2C_FIELD(self, s32 *, GROUP_CMD_UNIT_COUNT) > 0 && !M2C_FIELD(self, u8 *, GROUP_CMD_TARGETING_FLAG) && resolve_unit_target(self)) {
            copy_byte_board_pos(targetPos, (u8 *)resolve_unit_target(self) + 28);
            if (unit) {
                unitInfo = M2C_FIELD(M2C_FIELD(unit, void **, 224), void **, 4);
                if (M2C_FIELD(unitInfo, u8 *, 24) || M2C_FIELD(unitInfo, u8 *, 27))
                    return 1;
                entity_build_sprite_ref(unitSig, unit);
                make_tile_pos_signature(tileSig, data_02154fac, targetPos);
                matches = pos_signatures_match(unitSig, tileSig) == 0;
                if (matches)
                    unit_update_target_tracking(self, 1);
            }
        }
    }

    return contained == 0;
}

#pragma thumb on
/* Add every packed board tile from the positions pair_vec to a command entity's
 * selected-position list, one command_add_selected_pos call per Vec2b.
 * NOTE (same execution): the same packed-position walk appears in the squad-summon
 * tail (func_02099ae0) and in order_transfer_targets_to_command; no byte-identical
 * whole-function twin exists. */
void command_add_all_selected_pos(void *command, void *positions) {
    s32 count = M2C_FIELD(positions, s32 *, PAIR_VEC_COUNT);
    s32 index = 0;
    if (count > 0) {
        do {
            ((s32 (*)(void *, Vec2b))command_add_selected_pos)(command, *(Vec2b *)(M2C_FIELD(positions, u8 **, PAIR_VEC_LIST) + index * 2));
            index++;
        } while (index < count);
    }
}

#pragma scheduling off
void func_0209d3a0(void *arg0, Pair_0209d21c arg1, ...) {
    void *get_selectable_unit_at_queried_pos(void *);
    s32 same_unit_ref(void *, void *);
    void squad_copy_refreshed_ref_pos(void *, void *);
    s32 pair_vec_index_of(void *, void *);
    void pair_vec_take(void *, void *, s32);
    void *get_current_ref(void);
    u8 sp4[4];
    u8 sp0[4];
    s32 index;
    void *pv;

    index = pair_vec_index_of(M2C_FIELD(arg0, void **, 32), &arg1);
    if (index > -1) {
        if (get_selectable_unit_at_queried_pos((u8 *)M2C_FIELD(M2C_FIELD(arg0, void **, 32), void **, 4) + index * 2) != 0 &&
            M2C_FIELD(arg0, s32 *, 84) == 1) {
            squad_copy_refreshed_ref_pos(sp4, arg0);
            if (same_unit_ref(sp4, &arg1) != 0) {
                void *p = get_current_ref();
                sp0[0] = *(u8 *)p;
                sp0[1] = *((u8 *)p + 1);
                M2C_FIELD(arg0, u8 *, 147) = sp0[0];
                M2C_FIELD(arg0, u8 *, 148) = sp0[1];
                pv = M2C_FIELD(arg0, void **, 32);
                pair_vec_take(sp0 + 2, pv, index);
            }
        }
        if (M2C_FIELD(M2C_FIELD(arg0, void **, 32), s32 *, 8) == 0) {
            M2C_FIELD(arg0, u8 *, 77) = 1;
        }
    }
}
#pragma scheduling reset
/* Check whether `squad` has an entity ref resolving to the queried board position
 * `queryPos`. Walk the ref pair_vec backwards: a ref whose tile holds a hostile
 * unit is dropped (after refreshing the squad's cached ref when its order state
 * is active), and the first ref matching the query returns 1.
 * SAME EXECUTION: the hostile-unit test and cached-ref refresh are shared with
 * find_squad_at_query_pos and func_0209d3a0; only the walk direction and the
 * return value differ. */
s32 squad_ref_matches_query_pos(void *squad, void *queryPos) {
    void *get_selectable_unit_at_queried_pos(void *);
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    void squad_copy_refreshed_ref_pos(void *, void *);
    void pair_vec_take(void *, void *, s32);

    u8 cachedRef[4];
    u8 queryRefBuf[4];
    void *compareRef;
    void *queriedPos;
    s32 index;
    s32 byteOffset;
    u8 *refPos;
    void *unit;
    s32 refsDiffer;
    u8 *freshRef;

    queriedPos = queryPos;
    index = M2C_FIELD(M2C_FIELD(squad, void **, SQUAD_ENTITY_REFS), s32 *, PAIR_VEC_COUNT) - 1;
    if (index >= 0) {
        byteOffset = index * 2;
        refPos = queryRefBuf;
        do {
            unit = get_selectable_unit_at_queried_pos((u8 *)M2C_FIELD(M2C_FIELD(squad, void **, SQUAD_ENTITY_REFS), void **, PAIR_VEC_LIST) + byteOffset);
            if (unit != NULL && M2C_FIELD(unit, u8 *, SIM_ENT_TEAM_REF) != M2C_FIELD(squad, u8 *, SQUAD_ITEM_COLOR)) {
                if (M2C_FIELD(squad, s32 *, SQUAD_ORDER_STATE) == SQUAD_ORDER_STATE_ACTIVE) {
                    compareRef = get_current_ref();
                    squad_copy_refreshed_ref_pos(cachedRef, squad);
                    refsDiffer = same_unit_ref(cachedRef, compareRef) == 0;
                    if (refsDiffer) {
                        freshRef = get_current_ref();
                        refPos[0] = freshRef[0];
                        refPos[1] = freshRef[1];
                        M2C_FIELD(squad, u8 *, SQUAD_CACHED_REF_POS) = refPos[0];
                        M2C_FIELD(squad, u8 *, SQUAD_CACHED_REF_POS + 1) = refPos[1];
                    }
                }
                pair_vec_take(queryRefBuf + 2, M2C_FIELD(squad, void **, SQUAD_ENTITY_REFS), index);
            } else if (same_unit_ref((u8 *)M2C_FIELD(M2C_FIELD(squad, void **, SQUAD_ENTITY_REFS), void **, PAIR_VEC_LIST) + byteOffset, queriedPos) != 0) {
                return 1;
            }
            byteOffset -= 2;
            index--;
        } while (index >= 0);
    }
    return 0;
}

/* Rescan a squad's entity-ref tiles and set GROUP_CMD_SPECIAL_TILE_FLAG when a
 * queried tile holds a selectable unit whose info record has flag 26 set and 24
 * clear. NOTE (same execution): command_add_selected_pos raises this same flag
 * with the same info-bit test on its insert path; neither walks this ref list. */
void squad_refresh_special_tile_flag(void *squad) {
    void *get_selectable_unit_at_queried_pos(void *);
    s32 index;
    s32 byteOffset;
    Vec2b queryTile;
    void *unit;

    M2C_FIELD(squad, u8 *, GROUP_CMD_SPECIAL_TILE_FLAG) = 0;
    if (M2C_FIELD(M2C_FIELD(squad, void **, SQUAD_ENTITY_REFS), s32 *, PAIR_VEC_COUNT) > 0) {
        index = 0;
        byteOffset = 0;
        do {
            u8 *entries = M2C_FIELD(M2C_FIELD(squad, void **, SQUAD_ENTITY_REFS), u8 **, PAIR_VEC_LIST);
            queryTile.x = entries[byteOffset];
            queryTile.y = entries[byteOffset + 1];
            unit = get_selectable_unit_at_queried_pos(&queryTile);
            if (unit != NULL) {
                void *info = M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_INFO_PTR), void **, SIM_ENT_INFO_GATE_PTR);
                if (M2C_FIELD(info, u8 *, UNIT_INFO_FLAG_26) != 0 && M2C_FIELD(info, u8 *, UNIT_INFO_FLAG_24) == 0) {
                    M2C_FIELD(squad, u8 *, GROUP_CMD_SPECIAL_TILE_FLAG) = 1;
                    return;
                }
            }
            index++;
            byteOffset += 2;
        } while (index < M2C_FIELD(M2C_FIELD(squad, void **, SQUAD_ENTITY_REFS), s32 *, PAIR_VEC_COUNT));
    }
}

/* Prune a squad's selected-unit ref list: refs that differ from the current ref
 * but have no selectable unit at their queried tile are taken out, and surviving
 * refs are read as unit resources when the group category differs from the query
 * category. NOTE (same execution): no byte-identical twin; func_0209d3a0 and
 * squad_ref_matches_query_pos share the current-ref and selectable-unit tests,
 * while count_query_units_in_category walks the same vec with a different predicate. */
void squad_prune_missing_unit_refs(void *squad, volatile One category, ...) {
    void *get_selectable_unit_at_queried_pos(void *);
    void get_selected_unit_resource(void *);
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    u8 *get_query_param_pair(void);
    void pair_vec_take(void *, void *, s32);
    u8 refBuf[4];
    s32 index;
    s32 groupCategory;
    void *ptr;
    void *entryPtr;
    s32 refDiffers;
    u8 *ref;

    index = 0;
    ptr = M2C_FIELD(squad, void **, SQUAD_ENTITY_REFS);
    if ((s32)M2C_FIELD(ptr, s32 *, PAIR_VEC_COUNT) > 0) {
        register s32 byteOffset = index;
        ref = refBuf + 2;
        groupCategory = category.x;
        do {
            ptr = M2C_FIELD(ptr, void **, PAIR_VEC_LIST);
            refBuf[2] = *(u8 *)((u8 *)ptr + byteOffset);
            entryPtr = (u8 *)ptr + byteOffset;
            refBuf[3] = *(u8 *)((u8 *)entryPtr + 1);
            refDiffers = same_unit_ref(ref, get_current_ref()) == 0;
            if (refDiffers) {
                if (get_selectable_unit_at_queried_pos(ref) == 0) {
                    pair_vec_take(refBuf, M2C_FIELD(squad, void **, SQUAD_ENTITY_REFS), index);
                } else if (groupCategory != *get_query_param_pair()) {
                    get_selected_unit_resource(ref);
                }
            }
            index += 1;
            byteOffset += 2;
        } while (index < (s32)M2C_FIELD(ptr = M2C_FIELD(squad, void **, SQUAD_ENTITY_REFS), s32 *, PAIR_VEC_COUNT));
    }
}

#pragma thumb off
