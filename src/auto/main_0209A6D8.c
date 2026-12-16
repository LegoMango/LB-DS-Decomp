/* 18 functions from 0x0209A6D8 to 0x0209B5F4 (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on
/* Likely name: handle_tile_key (rename blocked by stale symbols for two unmatched functions).
 * Handles a selected map tile: resolves the target position from the active scene,
 * finds or creates the unit on that tile, normalises its kind through the sub-object
 * vtable, builds the shared command options and issues a move/interact command via
 * issue_selected_units_command. The existing-entity and new-unit branches have the same execution:
 * normalise the kind and pick command 15 or 23 from the cursor tile with a copy of
 * the same options. The four command-option copies are the same execution too.
 */
void func_0209a6d8(s32 context, void *tile) {
    s32 get_entity_at_queried_pos(void *);
    s32 get_unit_board_pos(s32, s32);
    s32 copy_byte_board_pos(void *, void *);
    void *get_current_ref();
    void entity_ref_list_copy_ctor(void *, s32);
    s32 get_selectable_unit_at_queried_pos(void *);
    s32 same_unit_ref(void *, void *);
    s32 find_squad_at_query_pos();
    void array_u8_init(void *, s32);
    void array_u8_push(void *, s32);
    void byte_vector_dtor(void *);
    void array_entity_ref_slot_00(void *);
    s32 func_0209cf68(void *);
    void *resolve_unit_target(s32);
    s32 rng_get_frame_counter();
    void array_u8_copy_ctor(void *, void *);
    void issue_selected_units_command(void *, void *, s32, void *, void *, s32);
    s32 func_0209df6c(s32, void *, void **, s32, s32);
    void action_pick_target_pos_from_queried_unit(void *, void *);
    s32 abs_i32(s32);
    void *pair_vec_init(void *, s32);
    void pair_vec_take(void *, void *, s32);
    void pair_vec_push(void *, Vec2b);
    s32 func_02099ae0(s32, void *);
    void *find_unit_order_by_id(s32, s32);
    void user_job_plan_move_order(void *, void *, s32, s32);
    void unit_refresh_target_value(void *);
    extern s32 empty_action_desc;
    typedef struct KindSetterVTable {
        s32 (*setKind)(void *, u8 *);
    } KindSetterVTable;
    typedef struct KindSetter {
        KindSetterVTable *vtable;
    } KindSetter;
    void *scene, *existingEntity, *tmp;
    s32 kind, i;
    Vec2b *positions;
    register void *regUnit;
    s32 tileList[6], commandOptions[6], collisionList[6], cmdOpts1[6], cmdOpts2[6], cmdOpts3[6], cmdOpts4[6], targetPos[2];
    void *unit;
    s32 targetCopy[2], unitPos[2], targetVec[2];
    u8 scratch[8];
    scene = (void *)get_entity_at_queried_pos(tile);
    if (!scene)
        return;
    tmp = (void *)get_unit_board_pos((s32)scene, 0);
    copy_byte_board_pos(targetPos, tmp);
    tmp = get_current_ref();
    scratch[4] = M2C_FIELD(tmp, u8 *, 0);
    scratch[5] = M2C_FIELD(tmp, u8 *, 1);
    entity_ref_list_copy_ctor(tileList, (s32)scene + 460);
    i = 0;
    while (i < tileList[2] && same_unit_ref(scratch + 4, get_current_ref())) {
        positions = (Vec2b *)tileList[1];
        tmp = &positions[i++];
        scratch[4] = ((u8 *)tmp)[0];
        scratch[5] = ((u8 *)tmp)[1];
        tmp = (void *)get_selectable_unit_at_queried_pos(scratch + 4);
        if (!tmp) {
            tmp = get_current_ref();
            scratch[4] = M2C_FIELD(tmp, u8 *, 0);
            scratch[5] = M2C_FIELD(tmp, u8 *, 1);
        } else {
            tmp = (void *)get_unit_board_pos((s32)tmp, 0);
            M2C_FIELD(targetPos, u8 *, 4) = M2C_FIELD(tmp, u8 *, 4);
            M2C_FIELD(targetPos, u8 *, 5) = M2C_FIELD(tmp, u8 *, 5);
        }
    }
    existingEntity = (void *)find_squad_at_query_pos(context, *(Vec2b *)tile);
    array_u8_init(commandOptions, 1);
    array_u8_push(commandOptions, 16);
    array_u8_push(commandOptions, 3);
    array_u8_push(commandOptions, 20);
    array_u8_push(commandOptions, 25);
    array_u8_push(commandOptions, 2);
    if (existingEntity) {
        kind = M2C_FIELD(existingEntity, s32 *, 16);
        if (kind == 1 || (kind == 8 && func_0209cf68(existingEntity))) {
            byte_vector_dtor(commandOptions);
            array_entity_ref_slot_00(tileList);
            return;
        }
        if (resolve_unit_target((s32)existingEntity)) {
            tmp = resolve_unit_target((s32)existingEntity);
            M2C_FIELD(tmp, s32 *, 20) = rng_get_frame_counter();
        }
        if (existingEntity)
            switch (kind = M2C_FIELD(existingEntity, s32 *, 16)) {
            case 3:
            case 4:
            case 7:
            case 10:
            case 11:
                if (kind != 8 && kind != 1) {
                    if (M2C_FIELD(existingEntity, void **, 56)) {
                        scratch[1] = 8;
                        if (((KindSetter *)M2C_FIELD(existingEntity, void **, 56))->vtable->setKind(M2C_FIELD(existingEntity, void **, 56), scratch + 1)) {
                            M2C_FIELD(existingEntity, s32 *, 20) = M2C_FIELD(existingEntity, s32 *, 16);
                            M2C_FIELD(existingEntity, s32 *, 16) = scratch[1];
                            M2C_FIELD(existingEntity, u16 *, 12) = 0;
                        }
                    } else {
                        M2C_FIELD(existingEntity, s32 *, 20) = kind;
                        M2C_FIELD(existingEntity, s32 *, 16) = 8;
                        M2C_FIELD(existingEntity, u16 *, 12) = 0;
                    }
                }
                if (same_unit_ref(scratch + 4, get_current_ref()) != 0) {
                    array_u8_copy_ctor(cmdOpts1, commandOptions);
                    issue_selected_units_command(existingEntity, cmdOpts1, 23, targetPos, get_current_ref(), 20);
                    byte_vector_dtor(cmdOpts1);
                } else {
                    array_u8_copy_ctor(cmdOpts2, commandOptions);
                    issue_selected_units_command(existingEntity, cmdOpts2, 15, targetPos, scratch + 4, 20);
                    byte_vector_dtor(cmdOpts2);
                }
                break;
            }
    } else {
        unit = 0;
        copy_byte_board_pos(targetCopy, targetPos);
        if (func_0209df6c(context, targetCopy, &unit, 5, 45)) {
            action_pick_target_pos_from_queried_unit(unitPos, unit);
            if ((u16)(abs_i32(M2C_FIELD(unitPos, u8 *, 4) - M2C_FIELD(targetPos, u8 *, 4)) +
                      abs_i32(M2C_FIELD(unitPos, u8 *, 5) - M2C_FIELD(targetPos, u8 *, 5))) < 45) {
                if (!M2C_FIELD(unit, s32 *, 48)) {
                    pair_vec_init(collisionList, 1);
                    while ((u8)M2C_FIELD(M2C_FIELD(unit, void **, 32), s32 *, 8)) {
                        pair_vec_take(scratch + 2, M2C_FIELD(unit, void **, 32), 0);
                        pair_vec_push(collisionList, *(Vec2b *)(scratch + 2));
                    }
                    unit = find_unit_order_by_id(context, func_02099ae0(context, collisionList));
                    array_entity_ref_slot_00(collisionList);
                }
                if (M2C_FIELD(unit, void **, 56) && (M2C_FIELD(targetPos, u8 *, 4) != M2C_FIELD(&empty_action_desc, u8 *, 4) ||
                                                     M2C_FIELD(targetPos, u8 *, 5) != M2C_FIELD(&empty_action_desc, u8 *, 5))) {
                    copy_byte_board_pos(targetVec, targetPos);
                    user_job_plan_move_order(M2C_FIELD(unit, void **, 56), targetVec, 0, 0);
                }
                regUnit = unit;
                kind = M2C_FIELD(regUnit, s32 *, 16);
                if (kind != 5 && kind != 1) {
                    if (M2C_FIELD(regUnit, void **, 56)) {
                        scratch[0] = 5;
                        if (((KindSetter *)M2C_FIELD(regUnit, void **, 56))->vtable->setKind(M2C_FIELD(regUnit, void **, 56), scratch)) {
                            M2C_FIELD(regUnit, s32 *, 20) = M2C_FIELD(regUnit, s32 *, 16);
                            M2C_FIELD(regUnit, s32 *, 16) = scratch[0];
                            M2C_FIELD(regUnit, u16 *, 12) = 0;
                        }
                    } else {
                        M2C_FIELD(regUnit, s32 *, 20) = kind;
                        M2C_FIELD(regUnit, s32 *, 16) = 5;
                        M2C_FIELD(regUnit, u16 *, 12) = 0;
                    }
                }
                unit_refresh_target_value(unit);
                kind = !same_unit_ref(scratch + 4, get_current_ref());
                if (kind) {
                    array_u8_copy_ctor(cmdOpts3, commandOptions);
                    issue_selected_units_command(unit, cmdOpts3, 15, targetPos, scratch + 4, 20);
                    byte_vector_dtor(cmdOpts3);
                } else {
                    array_u8_copy_ctor(cmdOpts4, commandOptions);
                    issue_selected_units_command(unit, cmdOpts4, 23, targetPos, get_current_ref(), 20);
                    byte_vector_dtor(cmdOpts4);
                }
            }
        }
    }
cleanup:
    byte_vector_dtor(commandOptions);
    array_entity_ref_slot_00(tileList);
}
/* Collect resolved target units for an AI group: walk the group's squad-id list
 * (AI_GROUP_SQUAD_CONTAINER, laid out as POS_LIST_ENTRIES/POS_LIST_COUNT), resolve
 * each id to a unit and push the non-null results onto outTargets.
 * NOTE (same execution): the squad-list walk shares the POS_LIST_ENTRIES/POS_LIST_COUNT
 * layout with find_entity_by_id, and the resolve-then-push body mirrors the other
 * target collectors in this unit. */
void ai_group_collect_resolved_targets(void *group, void *outTargets) {
    void *resolve_unit_target(s32);
    void array_s32_push(void *, void *);
    typedef struct {
        void *pad00;
        s32 *ids;
        s32 count;
    } SquadIdList;
    SquadIdList *squadList;
    s32 squadCount;
    s32 *squadIds;
    s32 i;
    void *target;

    squadList = M2C_FIELD(group, SquadIdList **, AI_GROUP_SQUAD_CONTAINER);
    squadCount = squadList->count;
    squadIds = squadList->ids;
    for (i = 0; i < squadCount; i++) {
        target = resolve_unit_target(squadIds[i]);
        if (target != NULL) {
            array_s32_push(outTargets, target);
        }
    }
}

/* Initialise a per-unit AI node effect: install the base AI effect, override its
 * vtable with the node vtable and clear the two node-only fields.  The caller
 * passes the owning squad id through to the base initialiser in r1.
 * NOTE (same execution): func_02098714 shares this base-init / vtable-override /
 * clear-fields / return-self skeleton with a different vtable and offsets. */
void *ai_unit_node_init(void *node, s32 squad) {
    M2C_UNK ai_effect_base_init();
    extern M2C_UNK g_ai_unit_node_vtable;

    ai_effect_base_init();
    M2C_FIELD(node, M2C_UNK **, 0) = &g_ai_unit_node_vtable;
    M2C_FIELD(node, s16 *, AI_UNIT_NODE_UNK_28) = 0;
    M2C_FIELD(node, s32 *, AI_UNIT_NODE_UNK_32) = 0;
    return node;
}

/* Release a per-unit AI node effect through the base AI-effect destructor before
 * the caller frees it. Counterpart to ai_unit_node_init. SAME EXECUTION: the
 * pass-through thunk body is identical to squad_order_state_release and
 * widget_owner_reset_state_thunk: call a void teardown, then return its argument. */
s32 ai_unit_node_release(s32 node) {
    M2C_UNK ai_effect_base_slot_01();
    ai_effect_base_slot_01();
    return node;
}

/* Refresh every unit in the controller's list (entry 0 is skipped). Each unit's
 * finished +56 sub-object is destroyed/released, its counters are advanced, and
 * a periodic request is fired through func_0209c774. The "bump +144 for kinds
 * 3/4/11, bump +12, then compare a position byte with the empty descriptor"
 * sequence is the same execution in cases 1, 2/3/6/7 and 9. The two position
 * comparisons of case 9 (offsets 108/109 and 116/117) are the same execution as
 * each other, and the two destroy calls (finished sub-object and removed unit)
 * are the same execution as well. */
void ai_controller_refresh_units(void *controller) {
    void effect_free(void *);
    s32 rng_get_frame_counter();
    void user_job_action_base_destroy(void *);
    void scan_team_units_spawn_other_team_squads(void *);
    void ai_controller_periodic_tick_noop(void *);
    void unit_refresh_tracking_marker(void *);
    void func_0209c774(void *, s32);
    void *array_s32_erase_at(void *, s32);
    u64 u32_divmod(s32, s32);
    u64 s32_divmod(s32, s32);
    s32 copy_byte_board_pos(void *, void *);
    extern M2C_UNK empty_action_desc;
    typedef struct SubObject {
        struct SubObjectVTable *vtable;
        u8 pad[20];
        s32 kind;
    } SubObject;
    typedef struct SubObjectVTable {
        s32 (*setKind)(void *, u8 *);
        void (*destroy)(SubObject *);
    } SubObjectVTable;
    u8 posBuf0[8];
    u8 posBuf1[8];
    u8 kindBuf[4];
    s32 unitIndex;
    void *unit;
    void *emptyDesc;
    void **unitSlot;
    register void *ctrl;
    void *subObj;
    s32 posDiffers;
    void *removedUnit;
    void *unitList;
    s32 numUnits;
    void **units;
    ctrl = controller;
    if ((s32)(u32_divmod(rng_get_frame_counter(), 3) >> 32) == 0) {
        scan_team_units_spawn_other_team_squads(ctrl);
        ai_controller_periodic_tick_noop(ctrl);
        return;
    }
    unitList = M2C_FIELD(ctrl, void **, 4);
    unitIndex = 1;
    numUnits = M2C_FIELD(unitList, s32 *, 8);
    units = M2C_FIELD(unitList, void **, 4);
    if (1 < numUnits) {
        unitSlot = units + 1;
        emptyDesc = (void *)&empty_action_desc;
        while (1) {
            unit = *unitSlot;
            subObj = M2C_FIELD(unit, void **, 56);
            if (subObj != NULL) {
                ((SubObject *)subObj)->vtable->destroy((SubObject *)subObj);
                subObj = M2C_FIELD(unit, void **, 56);
                if (M2C_FIELD(subObj, s32 *, 24) == 4) {
                    if (subObj != NULL) {
                        user_job_action_base_destroy(subObj);
                        effect_free(subObj);
                    }
                    M2C_FIELD(unit, void **, 56) = NULL;
                }
            }
            unit_refresh_tracking_marker(unit);
            switch (M2C_FIELD(unit, s32 *, 16)) {
            case 1:
                if (M2C_FIELD(unit, s32 *, 16) == 3 || M2C_FIELD(unit, s32 *, 16) == 4 || M2C_FIELD(unit, s32 *, 16) == 11) {
                    M2C_FIELD(unit, u16 *, 144) = (u16)(M2C_FIELD(unit, u16 *, 144) + 1);
                }
                M2C_FIELD(unit, u16 *, 12) = (u16)(M2C_FIELD(unit, u16 *, 12) + 1);
                if (M2C_FIELD(unit, u16 *, 12) > 5) {
                    removedUnit = array_s32_erase_at(M2C_FIELD(ctrl, void **, 4), unitIndex);
                    if (removedUnit != NULL) {
                        ((SubObject *)removedUnit)->vtable->destroy((SubObject *)removedUnit);
                        return;
                    }
                    return;
                } else {
                    break;
                }
            case 2:
            case 3:
            case 6:
            case 7:
                if (M2C_FIELD(unit, s32 *, 16) == 3 || M2C_FIELD(unit, s32 *, 16) == 4 || M2C_FIELD(unit, s32 *, 16) == 11) {
                    M2C_FIELD(unit, u16 *, 144) = (u16)(M2C_FIELD(unit, u16 *, 144) + 1);
                }
                M2C_FIELD(unit, u16 *, 12) = (u16)(M2C_FIELD(unit, u16 *, 12) + 1);
                if (M2C_FIELD(unit, u8 *, 93) != 0) {
                    if (M2C_FIELD(unit, u8 *, 92) == 0) {
                        break;
                    }
                    if (M2C_FIELD(unit, s32 *, 16) == 9) {
                        break;
                    }
                    if (M2C_FIELD(unit, s32 *, 16) == 1) {
                        break;
                    }
                    if (M2C_FIELD(unit, void **, 56) != NULL) {
                        kindBuf[0] = 9;
                        subObj = M2C_FIELD(unit, void **, 56);
                        if (((SubObject *)subObj)->vtable->setKind(subObj, kindBuf) == 0) {
                            break;
                        }
                        M2C_FIELD(unit, s32 *, 16) = kindBuf[0];
                        M2C_FIELD(unit, u16 *, 12) = 0;
                    } else {
                        M2C_FIELD(unit, s32 *, 16) = 9;
                        M2C_FIELD(unit, u16 *, 12) = 0;
                    }
                } else {
                    break;
                }
                break;
            case 9:
                copy_byte_board_pos(posBuf0, emptyDesc);
                copy_byte_board_pos(posBuf1, emptyDesc);
                if (M2C_FIELD(unit, s32 *, 16) == 3 || M2C_FIELD(unit, s32 *, 16) == 4 || M2C_FIELD(unit, s32 *, 16) == 11) {
                    M2C_FIELD(unit, u16 *, 144) = (u16)(M2C_FIELD(unit, u16 *, 144) + 1);
                }
                M2C_FIELD(unit, u16 *, 12) = (u16)(M2C_FIELD(unit, u16 *, 12) + 1);
                if (M2C_FIELD(unit, u8 *, 108) != M2C_FIELD(emptyDesc, u8 *, 4) || M2C_FIELD(unit, u8 *, 109) != M2C_FIELD(emptyDesc, u8 *, 5)) {
                    goto store_pos0;
                }
                goto clear_diff0;
            store_pos0:
                posBuf0[4] = *(volatile u8 *)((u8 *)unit + 108);
                posBuf0[5] = *(volatile u8 *)((u8 *)unit + 109);
                goto set_diff0;
            clear_diff0:
                posDiffers = 0;
                goto check_pos0;
            set_diff0:
                posDiffers = 1;
            check_pos0:
                if (posDiffers) {
                    if ((s32)(s32_divmod(M2C_FIELD(unit, u16 *, 12), 15) >> 32) == 0) {
                        func_0209c774(unit, 0);
                    }
                }
                if (M2C_FIELD(unit, u8 *, 116) != M2C_FIELD(emptyDesc, u8 *, 4) || M2C_FIELD(unit, u8 *, 117) != M2C_FIELD(emptyDesc, u8 *, 5)) {
                    goto store_pos1;
                }
                goto clear_diff1;
            store_pos1:
                posBuf1[4] = *(volatile u8 *)((u8 *)unit + 116);
                posBuf1[5] = *(volatile u8 *)((u8 *)unit + 117);
                goto set_diff1;
            clear_diff1:
                posDiffers = 0;
                goto check_pos1;
            set_diff1:
                posDiffers = 1;
            check_pos1:
                if (posDiffers) {
                    if ((s32)(s32_divmod(M2C_FIELD(unit, u16 *, 12) + 1, 20) >> 32) == 0) {
                        func_0209c774(unit, 0);
                    }
                }
                break;
            case 10:
            case 11:
            default:
                break;
            }
            ++unitSlot;
            unitIndex++;
            if (unitIndex >= M2C_FIELD(M2C_FIELD(ctrl, void **, 4), s32 *, 8)) {
                break;
            }
        }
    }
}

struct Pair {
    u8 x;
    u8 y;
};

void ai_command_create_other_team_squad_at_query_ref(void *orderGroup, void *queryRef) {
    void get_or_create_other_team_squad_at_pos(void *, struct Pair, s32);

    /* Forwards the command's 2-byte query position to the other-team squad
     * find-or-create helper without a specific squad id. NOTE (same execution):
     * scan_team_units_spawn_other_team_squads calls the same helper with
     * OTHER_TEAM_SQUAD_AUTO_ID too; only the way the position is obtained
     * (rotating unit scan vs. command query ref) differs. */
    get_or_create_other_team_squad_at_pos(orderGroup, *(struct Pair *)queryRef, OTHER_TEAM_SQUAD_AUTO_ID);
}

void scan_team_units_spawn_other_team_squads(void *controller) {
    s32 collect_units_of_kind(s32, s32, void *);
    s32 get_other_team_state(void *);
    void get_or_create_other_team_squad_at_pos(void *, struct Pair, s32);
    s32 find_entity_id_at_board_pos(void *, struct Pair);
    void *pair_vec_init(void *, s32);
    void array_entity_ref_slot_00(void *);
    struct Pair unitPos;
    s32 units[6];
    void *group;
    s32 teamState;

    /* Periodic AI tick: collect the other team's units into a pair_vec, wrap the
       controller's rotating cursor against the collected count, and create an
       other-team squad at that unit's tile if none covers it yet; then advance the
       cursor and free the vector. NOTE (same execution): no other function has this
       instruction stream; scan_query_positions_spawn_orders is the analogous
       unit-order spawner but scans a packed query-position list in a batch loop. */
    group = controller;
    teamState = get_other_team_state((u8 *)group + TARGET_SCAN_ARG_TEAM_CTX);
    pair_vec_init(units, 1);
    collect_units_of_kind(teamState, AI_SQUAD_SPAWN_UNIT_KIND, units);
    if (M2C_FIELD(units, s32 *, PAIR_VEC_COUNT) == 0) {
        array_entity_ref_slot_00(units);
        return;
    }
    if (M2C_FIELD(group, s32 *, TARGET_SCAN_ARG_CURSOR) >= M2C_FIELD(units, s32 *, PAIR_VEC_COUNT)) {
        M2C_FIELD(group, s32 *, TARGET_SCAN_ARG_CURSOR) = 0;
    }
    unitPos = ((struct Pair *)M2C_FIELD(units, s32 *, PAIR_VEC_LIST))[M2C_FIELD(group, s32 *, TARGET_SCAN_ARG_CURSOR)];
    if (find_entity_id_at_board_pos(group, unitPos) < 0) {
        get_or_create_other_team_squad_at_pos(group, unitPos, 0);
    }
    M2C_FIELD(group, s32 *, TARGET_SCAN_ARG_CURSOR) += 1;
    array_entity_ref_slot_00(units);
}

/* Find or extend the user squad owning the queried board tile, then stamp its
 * resolved target cell with a fresh rng seed and, when the cursor is within the
 * cell's Manhattan radius, cache the query-box resource count as the squad's
 * target id/argument.  Finally normalise the squad's kind and prune stale squad
 * refs at the queried tile.
 * NOTE (same execution): the two `if (!squad) goto end;` tests are the same check
 * kept twice by the original.  No function has identical execution, but the
 * target-evaluation block mirrors order_apply_query_target (main_02099754.c)
 * without its radius bias, second clamp and move-command submission.
 */
void user_squad_apply_query_tile(void *controller, u8 *queryPos) {
    typedef struct {
        u8 b0, b1;
    } Pair;
    M2C_UNK find_squad_at_query_pos(void *, Pair);
    M2C_UNK func_0209d3a0(M2C_UNK, Pair);
    void *resolve_unit_target(s32);
    M2C_UNK get_entity_at_queried_pos(void *);
    M2C_UNK get_unit_board_pos(M2C_UNK, M2C_UNK);
    M2C_UNK abs_i32(M2C_UNK);
    M2C_UNK rng_get_frame_counter(void);
    M2C_UNK get_query_param_pair(void);
    M2C_UNK field_query_resource_sum(void *, M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK squad_refresh_kind(void *, M2C_UNK);
    M2C_UNK ai_group_prune_squad_refs(void *, Pair);

    void *target;
    void *squad;
    M2C_UNK entityPos;
    M2C_UNK distX;
    M2C_UNK resourceCount;
    M2C_UNK kindSetter;
    u16 distance;

    squad = find_squad_at_query_pos(controller, *(Pair *)queryPos);
    if (!squad)
        goto end;
    if (!squad)
        goto end;
    func_0209d3a0(squad, *(Pair *)queryPos);
    target = resolve_unit_target((s32)squad);
    if (target) {
        entityPos = get_unit_board_pos(get_entity_at_queried_pos(queryPos), 0);
        distX = abs_i32(M2C_FIELD(entityPos, u8 *, 4) - M2C_FIELD(target, u8 *, QUERY_TARGET_POS_X));
        distance = (u16)(distX + abs_i32(M2C_FIELD(entityPos, u8 *, 5) - M2C_FIELD(target, u8 *, QUERY_TARGET_POS_Y)));
        if (distance < M2C_FIELD(target, u8 *, QUERY_TARGET_RADIUS)) {
            M2C_FIELD(target, M2C_UNK *, QUERY_TARGET_SEED) = rng_get_frame_counter();
            resourceCount = 0;
            field_query_resource_sum((u8 *)target + QUERY_TARGET_BOX, M2C_FIELD(target, u8 *, QUERY_TARGET_RADIUS), &resourceCount, get_query_param_pair());
            if ((u32)M2C_FIELD(target, M2C_UNK *, QUERY_TARGET_COUNT) < (u32)resourceCount) {
                M2C_FIELD(target, M2C_UNK *, QUERY_TARGET_COUNT) = resourceCount;
                M2C_FIELD(squad, M2C_UNK *, SQUAD_QUERY_RESULT) = resourceCount + 20;
            }
        }
    }
    if ((u8)M2C_FIELD(M2C_FIELD(squad, M2C_UNK **, SQUAD_ENTITY_REFS), u32 *, 8) != 0)
        goto end;
    kindSetter = M2C_FIELD(squad, M2C_UNK *, SQUAD_KIND_SETTER);
    if (kindSetter != 0) {
        if (M2C_FIELD(kindSetter, M2C_UNK *, KIND_SETTER_KIND) != 4) {
            M2C_FIELD(kindSetter, u16 *, KIND_SETTER_ARG) = 0;
        }
        M2C_FIELD(kindSetter, M2C_UNK *, KIND_SETTER_KIND) = 4;
    }
    squad_refresh_kind(controller, squad);
end:
    ai_group_prune_squad_refs(controller, *(Pair *)queryPos);
}

#pragma scheduling off

