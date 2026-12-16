/* 17 functions from 0x0205B384 to 0x0205C374 (main), found by ds-decomp. */
/* Entity combat/position helpers: attack-target tests, parent-chain lookups and the shared entity manager. */
#include "common.h"

/* Tests whether the entity can hit the target behind targetHandle and submits
 * the hit through the grid matchers. func_0205b8a8 executes the same attack
 * logic with self and the target exchanged. */
s32 Entity_TryAttackTarget(s32 self, s32 targetHandle) {
    s32 pos_list_contains(s32);
    void pair_vec_take(void *, s32, s32);
    s32 get_entity_at_query_pos(s32);
    s32 getInputFlags(void);
    s32 get_unit_board_pos(s32, s32);
    void copy_byte_board_pos(void *, void *);
    s32 func_020a34e8(void *, void *, void *, s32, s32);
    void *catalog_get_part_offset(s32);
    void make_tile_pos_signature(void *, s32, s32);
    void func_02057b10(void *, s32, void *);
    s32 occ_grid_location_matcher_20718(s32, s32, s32, void *, s32, void *, s32, s32, s32);
    s32 occ_grid_attack_placement_match(s32, s32, s32, void *, s32, void *);

    extern void *g_current_floor;
    extern M2C_UNK g_default_pos_vtable;
    extern M2C_UNK g_default_pos_pair;
    extern s32 data_02154fac;
    extern s32 g_field_manager;

    u8 attackPos[8];
    u8 *anchor;
    u8 spriteRef[8];
    u8 targetActionPair[8];
    u8 targetSprite[8];
    u8 attackSprite[8];
    u8 selfPosCopy[8];
    u8 selfSprite[8];
    u8 altAttackSprite[8];
    u8 combinedSprite[8];
    u8 altCombinedSprite[8];
    u8 removedPair[4];

    s32 pendingCount;
    s32 targetEntity;
    u8 *targetCommand;
    BOOL canAttack;
    u32 attackType;
    u8 *anchorPair;

    pendingCount = pos_list_contains(self + 252);
    if (pendingCount == 0) {
        goto exit_0;
    }

    targetEntity = get_entity_at_query_pos(targetHandle);
    if (targetEntity == 0) {
        goto exit_cleanup;
    }

    if (*(u8 *)((u8 *)getInputFlags() + INPUT_FLAG_IMMEDIATE_HIT) != 0 &&
        ((EntityRuntime *)*(s32 *)(targetEntity + 224))->activeFlags[8] == 0 &&
        ((EntityRuntime *)*(s32 *)(self + 224))->activeFlags[8] == 0 && *(u8 *)(self + 551) == 0 &&
        ((EntityCategory *)((EntityArchetype *)*(s32 *)(targetEntity + 352))->category)->type == 0) {
        return 1;
    }

    copy_byte_board_pos(attackPos, (void *)get_unit_board_pos(self, 0));
    targetCommand = *(u8 **)(targetEntity + 244);

    if (((EntityRuntime *)*(s32 *)(self + 224))->activeFlags[8] == 0) {
        attackType = ((EntityCategory *)((EntityArchetype *)*(s32 *)(self + 352))->category)->type;
        switch (attackType) {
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
            canAttack = TRUE;
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        default:
            canAttack = FALSE;
            break;
        }

        if (canAttack && ((EntityRuntime *)*(s32 *)(targetEntity + 224))->activeFlags[8] == 0 &&
            (*(s32 *)(targetCommand + 4) == ATTACK_ACTION_PRIMARY || *(s32 *)(targetCommand + 4) == ATTACK_ACTION_SECONDARY)) {
            if (attackType == ENTITY_CAT_LARGE) {
                anchor = NULL;
                if (func_020a34e8(g_current_floor, attackPos, &anchor, 0, 0) != 0) {
                    anchorPair = (anchor[24] != 0) ? anchor : (anchor + 8);
                    attackPos[4] = anchorPair[4];
                    attackPos[5] = anchorPair[5];
                    if (anchor[17] != 0) {
                        attackPos[5] += (anchor[24] != 0) ? -1 : 0;
                    } else {
                        attackPos[4] += (anchor[24] != 0) ? -1 : 0;
                    }
                }
            } else {
                attackPos[4] += ((u32)((EntitySize *)catalog_get_part_offset(*(s32 *)(self + 224)))->width) >> 1;
                attackPos[5] += ((EntitySize *)catalog_get_part_offset(*(s32 *)(self + 224)))->height;
            }

            *(void **)spriteRef = &g_default_pos_vtable;
            spriteRef[4] = ((u8 *)&g_default_pos_pair)[4];

            if (*(s32 *)(targetCommand + 4) == ATTACK_ACTION_PRIMARY) {
                copy_byte_board_pos(targetActionPair, targetCommand + 48);
                make_tile_pos_signature(targetSprite, data_02154fac, (s32)targetActionPair);
                make_tile_pos_signature(attackSprite, data_02154fac, (s32)attackPos);
                func_02057b10(combinedSprite, (s32)spriteRef, targetSprite);
            } else {
                copy_byte_board_pos(selfPosCopy, (void *)get_unit_board_pos(self, 0));
                make_tile_pos_signature(selfSprite, data_02154fac, (s32)selfPosCopy);
                make_tile_pos_signature(altAttackSprite, data_02154fac, (s32)attackPos);
                func_02057b10(altCombinedSprite, (s32)spriteRef, selfSprite);
            }

            return occ_grid_location_matcher_20718(g_field_manager, targetEntity, *(s32 *)(targetEntity + 224), attackPos,
                                                   (u8)(((EntitySize *)catalog_get_part_offset(*(s32 *)(targetEntity + 224)))->width + 5), spriteRef, 1, 0, 0);
        }
    }

    return occ_grid_attack_placement_match(g_field_manager, *(s32 *)(self + 224), *(s32 *)(targetEntity + 224), attackPos,
                                           (u8)(((EntitySize *)catalog_get_part_offset(*(s32 *)(targetEntity + 224)))->width + 3), &g_default_pos_pair);

exit_cleanup:
    pair_vec_take(removedPair, self + 252, pendingCount);
exit_0:
    return 0;
}

#pragma opt_common_subs off
/* Try the queued attack at targetPos: run the attack test, resolve the target entity
 * from the query position and validate it with the reverse attack-consume check; on
 * success remove that target's pair from the attacker's pending-hit vector (+252) and
 * return 1. NOTE (same execution): Entity_AttackPendingTargets drives this wrapper over
 * every pending pair; Entity_TryAttackTarget and func_0205b8a8 run the same attack-test
 * skeleton with the two entities exchanged, but none are byte-identical twins. */
s32 Entity_AttackAndRemove(s32 attacker, Vec2b targetPos, ...) {
    s32 Entity_TryAttackTarget(s32 attacker, s32 posHandle);
    s32 func_0205b8a8(s32 target, s32 attacker);
    s32 get_entity_at_query_pos(s32 posHandle);
    s32 pair_vec_index_of(s32 vector, void *value);
    void pair_vec_take(void *outPair, s32 vector, s32 index);
    u8 removedPair[4];
    s32 target;

    if (Entity_TryAttackTarget(attacker, (s32)&targetPos) != 0) {
        target = get_entity_at_query_pos((s32)&targetPos);
        if ((target != 0) && (func_0205b8a8(target, attacker) != 0)) {
            pair_vec_take(removedPair, attacker + 252, pair_vec_index_of(attacker + 252, &targetPos));
            return 1;
        }
    }
    return 0;
}
#pragma opt_common_subs reset

/* Walks a unit's packed Vec2b list of pending attack targets (+256/+260) in
 * reverse, trying Entity_AttackAndRemove on each, and returns 1 if any hit
 * succeeds. Same scan-and-test shape as pos_list_contains / query_pos_vec_contains
 * (2-byte-stride pair_vec, return 1 when a helper succeeds), but walks
 * backwards and accumulates the result instead of returning early. */
s32 Entity_AttackPendingTargets(s32 entity) {
    s32 Entity_AttackAndRemove(s32, Vec2b, ...);
    s32 hitAny = 0;
    s32 index = M2C_FIELD(entity, s32 *, SIM_ENT_QUERY_POS_COUNT) - 1;
    s32 byteOffset;
    if (index >= 0 && index >= 0) {
        byteOffset = index * 2;
        do {
            u8 *positions = (u8 *)M2C_FIELD(entity, u8 **, SIM_ENT_QUERY_POS_LIST);
            if (Entity_AttackAndRemove(entity, *(Vec2b *)&positions[byteOffset]) != 0)
                hitAny = 1;
            byteOffset -= 2;
            index -= 1;
        } while (index >= 0);
    }
    return hitAny;
}

/* Returns 1 when the entity's grid pair (+SIM_ENT_GRID_PAIR) resolves to a unit
 * different from the current query ref, via the shared same_unit_ref compare.
 * NOTE (same execution): same_unit_ref resolves both refs through
 * get_entity_at_query_pos and its compare tail is byte-identical to same_query_unit
 * and same_magic_influence_unit; the zero-argument has_distinct_parent_ref used by
 * the effect updaters tests the same predicate, but this one takes the entity to
 * test explicitly and is not itself a byte-identical twin. */
s32 has_distinct_parent_ref(s32 entity) {
    s32 get_current_ref();
    s32 same_unit_ref(s32, s32);
    if (same_unit_ref(entity + SIM_ENT_GRID_PAIR, get_current_ref()) == 0) {
        return 1;
    }
    return 0;
}

/* Clear a sim entity's board footprints, emit a unit-ref direction effect into the
 * text list, and clear its queued action; always returns 1. The last two arguments
 * of the action setter are unused by the 2-argument setter itself.
 * NOTE (same execution): no byte-identical twin in this build; the closest
 * look-alikes are unrelated vtable slot_01 teardowns. */
s32 Entity_ClearPlacementAndSignal(void *entity) {
    M2C_UNK AddText(s32, s32);
    M2C_UNK sim_entity_clear_placement(void *);
    M2C_UNK sim_entity_clear_placement_a(void *);
    M2C_UNK sim_entity_set_queued_action(void *, M2C_UNK, M2C_UNK *, s32);
    s32 rng_get_context();
    s32 entity_group_join_sim_event_create(void *);
    extern M2C_UNK g_dummy_zero_ref;
    s32 textContext;

    if (M2C_FIELD(entity, u8 *, SIM_ENT_PLACED_B) != 0) {
        sim_entity_clear_placement(entity);
    }
    if (M2C_FIELD(entity, u8 *, SIM_ENT_PLACED_A) != 0) {
        sim_entity_clear_placement_a(entity);
    }
    textContext = rng_get_context();
    AddText(textContext + 48, entity_group_join_sim_event_create(entity + SIM_ENT_UNIT_REF));
    sim_entity_set_queued_action(entity, 0, &g_dummy_zero_ref, 1519);
    return 1;
}

/* Likely name: Entity_TryAttackAndConsume. Alternate attack path for target: handles the special idle case, chooses the hit anchor, applies occ_grid_location_matcher_20718/occ_grid_attack_placement_match and consumes the pending pair at self+276 on success. */
s32 func_0205b8a8(s32 self, s32 targetArg) {
    s32 has_distinct_parent_ref(s32);
    s32 getInputFlags(void);
    void dir_effect_board_pos(void *, void *, s32);
    s32 occ_grid_location_matcher_20718(s32, s32, s32, void *, s32, void *, s32, s32, s32);
    s32 sim_entity_try_place(s32, void *, s32, s32);
    s32 get_current_ref(void);
    void sim_entity_apply_board_pos(s32, void *, s32);
    void sim_unit_update_hint(s32);
    s32 get_unit_board_pos(s32, s32);
    void copy_byte_board_pos(void *, void *);
    s32 func_020a34e8(void *, void *, void *, s32, s32);
    void *catalog_get_part_offset(s32);
    void make_tile_pos_signature(void *, s32, s32);
    void func_02057b10(void *, s32, void *);
    s32 pos_signatures_match_direct(s32, void *);
    s32 occ_grid_attack_placement_match(s32, s32, s32, void *, s32, void *);

    extern void *g_current_floor;
    extern M2C_UNK g_default_pos_vtable;
    extern M2C_UNK g_default_pos_pair;
    extern s32 g_field_manager;
    extern s32 data_02154fac;

    u8 sp78[8];
    u8 sp70[8];
    u8 sp68[8];
    u8 *anchor;
    u8 sp5c[8];
    u8 sp54[8];
    u8 sp4c[8];
    u8 sp44[8];
    u8 sp3c[8];
    u8 sp34[8];
    u8 sp2c[8];
    u8 sp24[8];
    u8 sp1c[8];
    u8 sp14[8];

    s32 target;
    u8 *targetAction;
    BOOL isAttackType;
    u32 targetType;
    u8 *anchorPos;
    u8 *pair;

    target = targetArg;
    if (has_distinct_parent_ref(target) != 0) {
        return 0;
    }

    if (*(u8 *)((u8 *)getInputFlags() + 13) != 0 && *(u8 *)(*(s32 *)(*(s32 *)(self + 224) + 4) + 8) == 0 &&
        *(u8 *)(*(s32 *)(*(s32 *)(target + 224) + 4) + 8) == 0 && *(u8 *)(target + 551) == 0 &&
        *(u8 *)(*(s32 *)(*(s32 *)(self + 352) + 8) + 92) == 0) {
        dir_effect_board_pos(sp78, g_current_floor, self + 228);
        *(void **)sp70 = &g_default_pos_vtable;
        sp70[4] = ((u8 *)&g_default_pos_pair)[4];
        if (occ_grid_location_matcher_20718(g_field_manager, self, *(s32 *)(self + 224), sp78, 20, sp70, 1, 0, 0) != 0 &&
            sim_entity_try_place(self, sp78, 1, 0) != 0) {
            pair = (u8 *)get_current_ref();
            *(u8 *)(self + 276) = pair[0];
            *(u8 *)(self + 277) = pair[1];
            sim_entity_apply_board_pos(self, sp78, 0);
            sim_unit_update_hint(self + 4);
            return 1;
        }
    }

    copy_byte_board_pos(sp68, (void *)get_unit_board_pos(target, 0));
    targetAction = *(u8 **)(self + 244);

    if (*(u8 *)(*(s32 *)(*(s32 *)(target + 224) + 4) + 8) == 0) {
        targetType = *(u8 *)(*(s32 *)(*(s32 *)(target + 352) + 8) + 92);
        switch (targetType) {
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
            isAttackType = TRUE;
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        default:
            isAttackType = FALSE;
            break;
        }

        if (isAttackType && *(u8 *)(*(s32 *)(*(s32 *)(self + 224) + 4) + 8) == 0 && *(s32 *)(self + 244) != 0 &&
            (*(s32 *)(targetAction + 4) == 5 || *(s32 *)(targetAction + 4) == 10)) {
            if (targetType == 17) {
                anchor = NULL;
                if (func_020a34e8(g_current_floor, sp68, &anchor, 0, 0) != 0) {
                    anchorPos = (anchor[24] != 0) ? anchor : (anchor + 8);
                    sp68[4] = anchorPos[4];
                    sp68[5] = anchorPos[5];
                    if (anchor[17] != 0) {
                        sp68[5] += (anchor[24] != 0) ? -1 : 0;
                    } else {
                        sp68[4] += (anchor[24] != 0) ? -1 : 0;
                    }
                }
            } else {
                sp68[4] += ((u32)((u8 *)catalog_get_part_offset(*(s32 *)(target + 224)))[4]) >> 1;
                sp68[5] += ((u8 *)catalog_get_part_offset(*(s32 *)(target + 224)))[5];
            }

            *(void **)sp5c = &g_default_pos_vtable;
            sp5c[4] = ((u8 *)&g_default_pos_pair)[4];

            target = FALSE;
            if (*(s32 *)(targetAction + 4) == 5) {
                copy_byte_board_pos(sp54, targetAction + 48);
                make_tile_pos_signature(sp4c, data_02154fac, (s32)sp54);
                copy_byte_board_pos(sp44, (void *)get_unit_board_pos(self, 1));
                make_tile_pos_signature(sp3c, data_02154fac, (s32)sp44);
                func_02057b10(sp1c, (s32)sp5c, sp4c);
                if (pos_signatures_match_direct((s32)sp4c, sp3c) == 0) {
                    target = TRUE;
                }
            } else {
                copy_byte_board_pos(sp34, (void *)get_unit_board_pos(self, 1));
                make_tile_pos_signature(sp2c, data_02154fac, (s32)sp34);
                make_tile_pos_signature(sp24, data_02154fac, (s32)sp68);
                func_02057b10(sp14, (s32)sp5c, sp2c);
            }

            if (occ_grid_location_matcher_20718(g_field_manager, self, *(s32 *)(self + 224), sp68,
                                                (u8)(((u8 *)catalog_get_part_offset(*(s32 *)(self + 224)))[4] + 5), sp5c, 1, 0, 0) != 0 &&
                sim_entity_try_place(self, sp68, target, 0) != 0) {
                pair = (u8 *)get_current_ref();
                *(u8 *)(self + 276) = pair[0];
                *(u8 *)(self + 277) = pair[1];
                sim_entity_apply_board_pos(self, sp68, 0);
                sim_unit_update_hint(self + 4);
                return 1;
            }
            goto exit_0;
        }
    }

    if (occ_grid_attack_placement_match(g_field_manager, *(s32 *)(target + 224), *(s32 *)(self + 224), sp68,
                                        (u8)(((u8 *)catalog_get_part_offset(*(s32 *)(self + 224)))[4] + 3), &g_default_pos_pair) != 0 &&
        sim_entity_try_place(self, sp68, 1, 0) != 0) {
        pair = (u8 *)get_current_ref();
        *(u8 *)(self + 276) = pair[0];
        *(u8 *)(self + 277) = pair[1];
        sim_entity_apply_board_pos(self, sp68, 0);
        sim_unit_update_hint(self + 4);
        return 1;
    }

exit_0:
    return 0;
}

/* Return the address of an entity's world-position vector (SIM_ENT_WORLD_POS).
 * When resolveParent is set and the entity has a distinct parent ref, resolve the
 * parent through its query tile (SIM_ENT_QUERY_TILE_X) and recurse with the flag
 * cleared to reach the root body. NOTE (same execution): get_unit_board_pos walks
 * the same parent chain but returns the board tile at SIM_ENT_POS_A and keeps a
 * null-parent guard, so the two share the walk but are not byte-identical twins. */
s32 get_unit_world_pos(s32 entity, s32 resolveParent) {
    s32 get_entity_at_queried_pos(s32);
    if ((resolveParent != 0) && (has_distinct_parent_ref(entity) != 0)) {
        return get_unit_world_pos(get_entity_at_queried_pos(entity + SIM_ENT_QUERY_TILE_X), 0);
    }
    return entity + SIM_ENT_WORLD_POS;
}

/* Returns a pointer to the entity's board-position tile (SIM_ENT_POS_A), walking
 * up the parent chain through the query tile (SIM_ENT_QUERY_TILE_X) when
 * resolveParent is set; a null parent falls back to this entity's own tile.
 * NOTE (same execution): get_unit_world_pos walks the same parent chain but
 * returns the world-position vector at SIM_ENT_WORLD_POS and omits the
 * null-parent guard, so the two are not byte-identical twins. */
s32 get_unit_board_pos(s32 entity, s32 resolveParent) {
    s32 get_entity_at_query_pos(s32);
    s32 parentEntity;
    if (resolveParent != 0) {
        if (has_distinct_parent_ref(entity) != 0) {
            parentEntity = get_entity_at_query_pos(entity + SIM_ENT_QUERY_TILE_X);
            if (parentEntity == 0) {
                return entity + SIM_ENT_POS_A;
            }
            return get_unit_board_pos(parentEntity, 0);
        }
        return entity + SIM_ENT_POS_A;
    }
    return entity + SIM_ENT_POS_A;
}

/* Clears a board-position list, then appends every tile the unit occupies: a
 * one-tile footprint contributes just its base tile, a larger one the whole
 * width*height rectangle of its catalog part shape. NOTE (same execution): the
 * rectangle walk mirrors unit_try_place_footprint, which tests each cell for
 * placement instead of appending it to a list. */
void list_unit_footprint(void *entity, void *footprint) {
    void board_pos_list_clear_guarded(void *);
    void *catalog_get_part_offset(s32);
    void copy_byte_board_pos(void *, void *);
    void init_byte_board_pos(void *, u8, u8);
    void add_byte_board_pos(void *, void *, void *);
    void board_pos_list_push(void *, void *);
    FootprintSize size;
    ByteBoardPos tilePos;
    ByteBoardPos offset;
    u8 x;
    u8 y;

    board_pos_list_clear_guarded(footprint);
    copy_byte_board_pos(&size, catalog_get_part_offset(M2C_FIELD(entity, s32 *, SIM_ENT_INFO_PTR)));
    if (size.width > FOOTPRINT_SINGLE_TILE || size.height > FOOTPRINT_SINGLE_TILE) {
        for (x = 0; x < size.width; x++) {
            for (y = 0; y < size.height; y++) {
                init_byte_board_pos(&offset, x, y);
                add_byte_board_pos(&tilePos, (u8 *)entity + SIM_ENT_POS_A, &offset);
                board_pos_list_push(footprint, &tilePos);
            }
        }
    } else {
        board_pos_list_push(footprint, (u8 *)entity + SIM_ENT_POS_A);
    }
}

/* Returns the address of the entity's facing vector (SIM_ENT_FACING_VEC;
 * x at +4, y at +8). */
s32 entity_get_facing_vec(s32 entity) {
    return entity + SIM_ENT_FACING_VEC;
}

/* Build the entity's SpriteRef: an active, parented unit gets the tile signature at its
 * board position, everything else gets the default (no-op) table and pair byte.
 * Same execution as entity_build_sprite_ref_from_parent, which resolves the parent chain first and then calls
 * this function with the same fallback descriptor. */
void entity_build_sprite_ref(void *out, s32 self) {
    void make_tile_pos_signature(void *, s32, s32);
    extern s32 data_02154fac;
    extern M2C_UNK g_default_pos_vtable;
    extern M2C_UNK g_default_pos_pair;
    u8 *activeFlags;
    s32 map;

    activeFlags = (u8 *)*(void **)((u8 *)self + 224);
    activeFlags = (u8 *)*(void **)(activeFlags + 4);
    if (activeFlags[26] != 0 || activeFlags[28] != 0) {
        if (*((u8 *)self + 345) != 0 || has_distinct_parent_ref(self) != 0) {
            map = data_02154fac;
            make_tile_pos_signature(out, map, get_unit_board_pos(self, 1));
            return;
        }
    }
    M2C_FIELD(out, M2C_UNK **, 0) = &g_default_pos_vtable;
    M2C_FIELD(out, u8 *, 4) = (u8)M2C_FIELD(&g_default_pos_pair, u8 *, 4);
}

/* Build a SpriteRef for the unit named by the entity's grid pair: the entity itself
 * when that pair is the current query, otherwise the parent it resolves to; with
 * neither, write the shared default vtable and pair byte.
 * NOTE (same execution): entity_build_sprite_ref writes this same default SpriteRef
 * fallback and is called here once the parent has been resolved; both fill out_ref. */
void entity_build_sprite_ref_from_parent(void *out_ref, s32 entity) {
    void entity_build_sprite_ref(void *, s32);
    s32 get_selected_unit(s32);
    extern M2C_UNK g_default_pos_vtable;
    extern M2C_UNK g_default_pos_pair;
    s32 parent_entity;

    if (same_unit_ref(entity + SIM_ENT_GRID_PAIR, get_current_ref()) != 0) {
        entity_build_sprite_ref(out_ref, entity);
        return;
    }
    parent_entity = get_selected_unit(entity + SIM_ENT_GRID_PAIR);
    if (parent_entity != 0) {
        entity_build_sprite_ref(out_ref, parent_entity);
        return;
    }
    M2C_FIELD(out_ref, M2C_UNK **, 0) = &g_default_pos_vtable;
    M2C_FIELD(out_ref, u8 *, 4) = (u8)M2C_FIELD(&g_default_pos_pair, u8 *, 4);
}

/* Placement/collision probe: checks that the entity still overlaps the floor's
 * legal area and that `position` lies inside it, prepares the sprite reference
 * used by the collision query, then defers the per-tile occupancy test to
 * func_020016ac. Returns 0 at once if the entity overlaps but the new tile is out. */
s32 Entity_CheckPlacement(s32 self, s32 position, s32 radius, s32 spriteCheckMode, s32 spriteRef, u8 placementFlags) {
    void *catalog_get_part_offset(s32);
    void vector2u8_init(void *);
    void copy_byte_board_pos(void *, void *);
    s32 get_selected_unit(s32);
    s32 pos_signatures_match_direct(s32, void *);
    void func_02057b10(void *, s32, void *);
    s32 func_020016ac(s32, s32, s32, s32, s32, s32);
    s32 get_unit_board_pos(s32, s32);
    void entity_build_sprite_ref_from_parent(void *, s32);
    extern M2C_UNK gp_field_state;
    extern M2C_UNK g_default_pos_pair;
    u8 stack[48];
    s32 posInsideFloor, selfOverlapsFloor;
    EntitySize *size;

    size = catalog_get_part_offset(M2C_FIELD(self, s32 *, 224));
    posInsideFloor = 0;
    selfOverlapsFloor = 0;
    vector2u8_init(&stack[40]);
    vector2u8_init(&stack[32]);
    stack[44] = *((u8 *)*(s32 *)&gp_field_state + 340);
    stack[45] = *((u8 *)*(s32 *)&gp_field_state + 341);
    stack[36] = *((u8 *)*(s32 *)&gp_field_state + 348);
    stack[37] = *((u8 *)*(s32 *)&gp_field_state + 349);
    if (*((u8 *)self + 345) == 0 &&
        (has_distinct_parent_ref(self) == 0 || get_selected_unit(self + 276) == 0 || *((u8 *)get_selected_unit(self + 276) + 345) == 0))
        goto cont;
    copy_byte_board_pos(&stack[24], (void *)get_unit_board_pos(self, 1));
    if (stack[28] + size->width - 1 <= stack[36] && stack[28] >= stack[44] && stack[29] + size->width - 1 <= stack[37] &&
        stack[29] >= stack[45])
        selfOverlapsFloor = 1;
cont:
    if (((DefaultPairRecord *)position)->pair.x + size->width - 1 <= stack[36] && ((DefaultPairRecord *)position)->pair.x >= stack[44] &&
        ((DefaultPairRecord *)position)->pair.y + size->width - 1 <= stack[37] && ((DefaultPairRecord *)position)->pair.y >= stack[45])
        posInsideFloor = 1;
    if (!posInsideFloor && selfOverlapsFloor)
        return 0;
    if (spriteCheckMode && pos_signatures_match_direct(spriteRef, &g_default_pos_pair) == 0)
        func_02057b10(&stack[16], spriteRef, &g_default_pos_pair);
    else if (!spriteCheckMode && pos_signatures_match_direct(spriteRef, &g_default_pos_pair) != 0) {
        s32 active = *(s32 *)((u8 *)M2C_FIELD(self, s32 *, 224) + 4);
        if (*((u8 *)active + 26) != 0 || *((u8 *)active + 28) != 0) {
            entity_build_sprite_ref_from_parent(&stack[8], self);
            func_02057b10(&stack[0], spriteRef, &stack[8]);
        }
    }
    return func_020016ac(M2C_FIELD(self, s32 *, 224), position, spriteRef, self, radius, placementFlags);
}

/* Allocates and constructs the shared sim entity manager and caches the resulting
 * object at +4 of g_entity_manager_task. SAME EXECUTION: inventory_collection_create builds the
 * inventory-collection singleton with this same alloc/construct/store skeleton
 * (different size, kind, tag and destination); field_manager_create and magic_influence_pool_create
 * use the same pattern with a direct global store instead of the +4 slot. */
void entity_manager_create(void) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 entity_manager_constructor(void *);
    extern M2C_UNK g_sim_entity_effect_tag;
    extern M2C_UNK g_entity_manager_task;
    s32 manager;

    manager = effect_alloc(ENTITY_MANAGER_EFFECT_SIZE, &g_sim_entity_effect_tag, ENTITY_MANAGER_EFFECT_ID);
    if (manager != 0) {
        manager = entity_manager_constructor((void *)manager);
    }
    M2C_FIELD(&g_entity_manager_task, s32 *, ENTITY_MANAGER_SINGLETON) = manager;
}

/* Destroys the shared sim entity manager held in g_entity_manager_task+4: invokes its
 * virtual destructor (vtable slot 1) if present, then clears the task handle.
 * NOTE (same execution): sim_active_simulation_destroy, magic_influence_pool_destroy and spell_target_pool_destroy run this same
 * destroy-then-clear sequence on their own global task handles. */
void entity_manager_destroy(void) {
    extern M2C_UNK g_entity_manager_task;
    M2C_UNK manager;
    manager = M2C_FIELD(&g_entity_manager_task, M2C_UNK *, 4);
    if (manager != 0) {
        ((void (*)(M2C_UNK))(*(M2C_UNK **)manager)[1])(manager);
    }
    M2C_FIELD(&g_entity_manager_task, M2C_UNK *, 4) = 0;
}

/* Constructs the shared sim entity manager: initialises its embedded gfx-list/array
 * members, installs the pool-slot vtable, clears the query-marker refresh flag and
 * registers the per-frame reaper task; returns the manager pointer.
 * SAME EXECUTION: display_object_manager_init and the other manager constructors
 * also install a vtable and register an effect task, but none is byte-identical. */
s32 entity_manager_constructor(void *self) {
    void gfx_list_container_init(void);
    s32 effect_task_create(void *, void *, s32, void *, s32, s32);
    extern void *g_entity_manager_vtable;
    extern M2C_UNK g_effect_task_mgr;
    extern M2C_UNK g_sim_entity_effect_tag;
    extern void sim_entity_reap_released(void);
    extern s32 g_entity_manager_task;

    gfx_list_container_init();
    *(void **)self = &g_entity_manager_vtable;
    M2C_FIELD(self, u8 *, SIM_MGR_QUERY_REFRESH_FLAG) = 0;
    g_entity_manager_task = effect_task_create(&g_effect_task_mgr, &g_sim_entity_effect_tag, ENTITY_MGR_TASK_PRIORITY, sim_entity_reap_released, 0, 0);
    return (s32)self;
}

/* Resets the sim entity manager without freeing its block: reinstall the manager
 * vtable, release the per-frame reaper task if one is active, drop the gfx-list
 * container's items and clear the embedded pool arrays.
 * NOTE (same execution): sim_entity_pool_slot_01 runs this identical reset sequence
 * plus effect_free(self); sim_collectable_item_slot_00/_01 and sim_gate_slot_00/_01
 * use the same slot-0/slot-1 reset-or-destroy pattern with different helpers.
 * None is byte-identical to this function. */
void *entity_manager_clear(void *self) {
    void sim_pool_destroy_embedded_arrays(void *);
    void gfx_list_container_release_items(void *);
    void effect_task_release(void);
    extern void *g_entity_manager_vtable;
    extern s32 g_entity_manager_task;

    *(void **)self = &g_entity_manager_vtable;
    if (g_entity_manager_task != 0) {
        effect_task_release();
        g_entity_manager_task = 0;
    }
    gfx_list_container_release_items(self);
    sim_pool_destroy_embedded_arrays(self);
    return self;
}
