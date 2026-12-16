/* 31 functions from 0x02053F90 to 0x02054B84 (main), found by ds-decomp. */
/* Shop/menu interaction helpers: item selection and purchase handling,
 * shop entry class constructors/destructors and cursor-icon updates.
 * shop_can_use_item filters candidate items by category/flag masks. */
#include "common.h"

#pragma cplusplus on
/* Vtable of the actor installed in the move action at SIM_MOVE_SUBSTATE (+20).
 * Slot m2 handles the shop interaction: it takes the selected unit ref and the
 * entity behind the action's choice object; nonzero means the actor handled it. */
struct ShopActorVtbl {
    virtual void m0();
    virtual void m1();
    virtual s32 m2(M2C_UNK, s32);
};
#pragma cplusplus off

M2C_UNK sim_action_advance(void *, s32);
s32 sim_move_get_actor();
s32 sim_action_get_referenced_entity(s32);
M2C_UNK shop_advance_mode();

void shop_set_selected_item(void *, void *);
void shop_entry_set_plotter(void *, s32);
void shop_entry_set_seeker(void *, s32);
void shop_entry_init_8(M2C_UNK);
void shop_entry_init_9(M2C_UNK);
void shop_entry_init_10(M2C_UNK);
void shop_entry_init_11(M2C_UNK);
/* Shop item-selection move action: build a board-position query from the current
 * action context, collect the matching entity candidates, then walk them in order.
 * For each candidate it checks the entity's info/footprint gate byte, filters the
 * unit through shop_can_use_item and the context's detail-record gates, and sets the
 * move result (1 = accepted, 2 = requested item already queued) with a matching
 * sim_action_advance code. With no candidates it falls back to the queried tile
 * type (5 = objective, 1 = floor flag) and sets the result there.
 * NOTE (same execution): the four 7..19 usable-category switch blocks run the same
 * range test as shop_can_use_item, entity_get_icon_pr, update_unit_icon_sprite and
 * item_use_select_action; no whole-function byte-identical twin exists. */
void shop_handle_item_selection(void *self, void *ctx) {
    void shop_can_use_item(void *, void *, void *);
    void *get_other_team_state(void *);
    s32 team_state_contains_kind(void *, void *);
    M2C_UNK AddText(s32, s32);
    M2C_UNK sim_move_set_result(M2C_UNK, M2C_UNK, void *);
    M2C_UNK get_unit_board_pos(void *, M2C_UNK);
    M2C_UNK make_unit_pos_query(M2C_UNK *);
    s32 get_pos_tile_type(M2C_UNK *);
    M2C_UNK floor_set_tile_flag_at_query_pos(M2C_UNK *, M2C_UNK);
    M2C_UNK find_matching_board_positions(M2C_UNK *, M2C_UNK *);
    s32 rng_get_context();
    void *get_selected_unit(s32);
    void *get_entity_at_query_pos();
    s32 terrain_tile_sim_event_create();
    M2C_UNK pos_list_init(M2C_UNK *, M2C_UNK);
    M2C_UNK stack_array_entity_ref_slot_00(M2C_UNK *);
    s32 pos_list_count(M2C_UNK *);
    s32 pos_list_get_ref(M2C_UNK *, s32);
    extern u8 g_entity_query_filter;
    u8 query[12];
    u8 candidates[64];
    void *inventory;
    s32 tileType;
    s32 rngContext;
    s32 candidateRef;
    s32 isSelectable;
    s32 isUsableCatA;
    s32 isUsableCatB;
    s32 isUsableCatC;
    s32 candidateIndex;
    void *unit;
    u8 gateByte;
    u8 catA;
    u8 catB;
    u8 catRange;
    void *queriedEntity;
    s32 owned;
    void *filter;
    void *tileFilter;

    make_unit_pos_query(query);
    query[8] |= g_entity_query_filter;
    pos_list_init(candidates, 1);
    find_matching_board_positions(query, candidates);
    candidateIndex = 0;
    if (pos_list_count(candidates) > 0) {
    loop_2:
        candidateRef = pos_list_get_ref(candidates, candidateIndex);
        queriedEntity = get_entity_at_query_pos();
        if (queriedEntity != NULL) {
            gateByte = M2C_FIELD(M2C_FIELD(M2C_FIELD(queriedEntity, void **, SIM_ENT_INFO_RECORD), void **, SIM_ENT_INFO_GATE_PTR), u8 *, SIM_ENT_INFO_GATE_BYTE);
            switch (gateByte) { /* switch 1; irregular */
            case 0: /* switch 1 */
                unit = get_selected_unit(candidateRef);
                if (unit != NULL) {
                    inventory = get_other_team_state(ctx + SIM_ENT_TEAM_REF);
                    owned = 0;
                    if ((inventory != 0) && (team_state_contains_kind(inventory, unit + SIM_ENT_TEAM_REF) != 0)) {
                        owned = 1;
                    }
                    if (same_unit_ref(unit + SIM_ENT_UNIT_REF, ctx + SIM_PROJECTILE_UNIT_REF) == 0) {
                        isSelectable = 1;
                    } else {
                        isSelectable = 0;
                    }
                    if (isSelectable != 0) {
                        shop_can_use_item(self, ctx, unit);
                        if (same_unit_ref(unit + SIM_ENT_UNIT_REF, ctx + UNIT_ARC_TARGET_TILE) != 0) {
                            sim_move_set_result(self, 2, ctx);
                            stack_array_entity_ref_slot_00(candidates);
                            return;
                        }
                        filter = SHOP_FILTER(ctx);
                        if ((M2C_FIELD(filter, u8 *, SHOP_FILTER_SPECIAL_RESULT_GATE) != 0) &&
                            (SHOP_ITEM_CATEGORY(unit) == SHOP_CATEGORY_SPECIAL)) {
                            sim_move_set_result(self, 1, ctx);
                        } else if (M2C_FIELD(filter, u8 *, SHOP_FILTER_CAT_RANGE_GATE) != 0) {
                            catRange = SHOP_ITEM_CATEGORY(unit);
                            switch (catRange) { /* switch 2 */
                            case 7: /* switch 2 */
                            case 8: /* switch 2 */
                            case 9: /* switch 2 */
                            case 10: /* switch 2 */
                            case 11: /* switch 2 */
                            case 12: /* switch 2 */
                            case 13: /* switch 2 */
                            case 14: /* switch 2 */
                            case 15: /* switch 2 */
                            case 16: /* switch 2 */
                            case 17: /* switch 2 */
                            case 18: /* switch 2 */
                            case 19: /* switch 2 */
                                isUsableCatA = 1;
                                break;
                            default: /* switch 2 */
                            case 0: /* switch 2 */
                            case 1: /* switch 2 */
                            case 2: /* switch 2 */
                            case 3: /* switch 2 */
                            case 4: /* switch 2 */
                            case 5: /* switch 2 */
                            case 6: /* switch 2 */
                                isUsableCatA = 0;
                                break;
                            }
                            if ((isUsableCatA != 0) && (catRange != SHOP_CATEGORY_SPECIAL) && (catRange != 17)) {
                                sim_move_set_result(self, 1, ctx);
                            } else {
                                goto block_52;
                            }
                        } else {
                        block_52:
                            if (M2C_FIELD(filter, u8 *, SHOP_FILTER_OWNED_RANGE_GATE) != 0) {
                                catA = SHOP_ITEM_CATEGORY(unit);
                                switch (catA) { /* switch 3 */
                                case 7: /* switch 3 */
                                case 8: /* switch 3 */
                                case 9: /* switch 3 */
                                case 10: /* switch 3 */
                                case 11: /* switch 3 */
                                case 12: /* switch 3 */
                                case 13: /* switch 3 */
                                case 14: /* switch 3 */
                                case 15: /* switch 3 */
                                case 16: /* switch 3 */
                                case 17: /* switch 3 */
                                case 18: /* switch 3 */
                                case 19: /* switch 3 */
                                    isUsableCatB = 1;
                                    break;
                                default: /* switch 3 */
                                case 0: /* switch 3 */
                                case 1: /* switch 3 */
                                case 2: /* switch 3 */
                                case 3: /* switch 3 */
                                case 4: /* switch 3 */
                                case 5: /* switch 3 */
                                case 6: /* switch 3 */
                                    isUsableCatB = 0;
                                    break;
                                }
                                if (isUsableCatB == 0) {
                                    if (owned != 0) {
                                        if (M2C_FIELD(filter, u8 *, SHOP_FILTER_ADVANCE_GATE) != 0) {
                                            sim_action_advance(self, SHOP_RESULT_ADVANCE_CODE);
                                        }
                                        sim_move_set_result(self, 1, ctx);
                                    }
                                } else {
                                    goto block_83;
                                }
                            } else {
                            block_83:
                                if (M2C_FIELD(filter, u8 *, SHOP_FILTER_UNOWNED_RANGE_GATE) != 0) {
                                    catB = SHOP_ITEM_CATEGORY(unit);
                                    switch (catB) { /* switch 4 */
                                    case 7: /* switch 4 */
                                    case 8: /* switch 4 */
                                    case 9: /* switch 4 */
                                    case 10: /* switch 4 */
                                    case 11: /* switch 4 */
                                    case 12: /* switch 4 */
                                    case 13: /* switch 4 */
                                    case 14: /* switch 4 */
                                    case 15: /* switch 4 */
                                    case 16: /* switch 4 */
                                    case 17: /* switch 4 */
                                    case 18: /* switch 4 */
                                    case 19: /* switch 4 */
                                        isUsableCatC = 1;
                                        break;
                                    default: /* switch 4 */
                                    case 0: /* switch 4 */
                                    case 1: /* switch 4 */
                                    case 2: /* switch 4 */
                                    case 3: /* switch 4 */
                                    case 4: /* switch 4 */
                                    case 5: /* switch 4 */
                                    case 6: /* switch 4 */
                                        isUsableCatC = 0;
                                        break;
                                    }
                                    if ((isUsableCatC == 0) && (owned == 0)) {
                                        if (M2C_FIELD(filter, u8 *, SHOP_FILTER_ADVANCE_GATE) != 0) {
                                            sim_action_advance(self, SHOP_RESULT_ADVANCE_CODE);
                                        }
                                        sim_move_set_result(self, 1, ctx);
                                    }
                                }
                            }
                        }
                        goto block_118;
                    }
                    goto block_118;
                }
                goto block_118;
            case 1: /* switch 1 */
                stack_array_entity_ref_slot_00(candidates);
                return;
            case 2: /* switch 1 */
                stack_array_entity_ref_slot_00(candidates);
                return;
            }
            goto block_118;
        } else {
        block_118:
            candidateIndex += 1;
            if (candidateIndex >= pos_list_count(candidates)) {
                goto block_119;
            }
            goto loop_2;
        }
    } else {
    block_119:
        tileType = get_pos_tile_type(query);
        if (tileType != 1) {
            if (tileType == 5) {
                tileFilter = SHOP_FILTER(ctx);
                if (M2C_FIELD(tileFilter, u8 *, SHOP_FILTER_TILE5_GATE) != 0) {
                    if (M2C_FIELD(tileFilter, u8 *, SHOP_FILTER_ADVANCE_GATE) != 0) {
                        sim_action_advance(self, SHOP_RESULT_ADVANCE_CODE);
                    }
                    sim_move_set_result(self, 1, ctx);
                }
            }
        } else if (SHOP_FILTER_BYTE(ctx, SHOP_FILTER_TILE1_GATE) != 0) {
            floor_set_tile_flag_at_query_pos(query, 0);
            rngContext = rng_get_context();
            get_unit_board_pos(ctx, 0);
            AddText(rngContext + 48, terrain_tile_sim_event_create());
            if (SHOP_FILTER_BYTE(ctx, SHOP_FILTER_ADVANCE_GATE) != 0) {
                sim_action_advance(self, SHOP_RESULT_ADVANCE_CODE);
            }
            sim_move_set_result(self, 1, ctx);
        }
        stack_array_entity_ref_slot_00(candidates);
    }
}

/* Decide whether an item may be picked in a shop: ignore the item already queued
 * in the context, apply the ownership rule and the category/flag masks from the
 * context's filter block, then select it when allowed.
 * NOTE (same execution): the 7..19 "usable category" test is shared with the
 * category switches in shop_handle_item_selection's selection loop. */
void shop_can_use_item(void *shop, void *context, void *item) {
    s32 same_unit_ref(s32, s32);
    void *get_other_team_state(void *);
    s32 team_state_contains_kind(void *, void *);
    u8 maskedFlags, itemFlags;
    void *inventory;
    s32 canUse, categoryMatches;
    u8 flagMask, category;
    void *filter;
    if (same_unit_ref(context + 358, item + 220))
        return;
    inventory = get_other_team_state(context + 228);
    if (!inventory)
        return;
    if (!M2C_FIELD(SHOP_FILTER(context), u8 *, SHOP_FILTER_ALLOW_OWNED) || !team_state_contains_kind(inventory, item + 228)) {
        if (!M2C_FIELD(SHOP_FILTER(context), u8 *, SHOP_FILTER_ALLOW_UNOWNED))
            return;
        if (team_state_contains_kind(inventory, item + 228))
            return;
    }
    filter = SHOP_FILTER(context);
    canUse = 0;
    if (M2C_FIELD(filter, u8 *, SHOP_FILTER_CATEGORY_CHECK)) {
        category = SHOP_ITEM_CATEGORY(item);
        switch (category) {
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
            categoryMatches = 1;
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        default:
            categoryMatches = 0;
            break;
        }
        if (categoryMatches && category != SHOP_CATEGORY_SPECIAL)
            canUse = 1;
    }
    flagMask = 0;
    if (M2C_FIELD(filter, u8 *, SHOP_FILTER_FLAG_A))
        flagMask |= 2;
    if (M2C_FIELD(filter, u8 *, SHOP_FILTER_FLAG_B))
        flagMask |= 5;
    part_info_direction_mask(&itemFlags, M2C_FIELD(item, s32 *, 224));
    store_byte(&maskedFlags, (u8)(itemFlags & flagMask));
    if (maskedFlags) {
        if (SHOP_ITEM_CATEGORY(item) == SHOP_CATEGORY_SPECIAL) {
            if (M2C_FIELD(SHOP_FILTER(context), u8 *, SHOP_FILTER_ALLOW_CAT19))
                canUse = 1;
        } else
            canUse = 1;
    }
    if (!canUse)
        return;
    shop_set_selected_item(shop, item);
}

/* Sets the shop's highlighted item. If the item's query ref differs from the one
 * already stored on the shop object, copy the 2-byte ref across and ask the action
 * to refresh the selection display (sim_action_advance code 14). No byte-identical
 * twin: it is the selection sibling of the shop purchase (10) / result (15)
 * advance requests in this file. */
void shop_set_selected_item(void *shop, void *item) {
    s32 same_unit_ref(s32, s32);
    s32 refDiffers;

    if (same_unit_ref(shop + SHOP_SELECTED_ITEM_REF, item + SIM_ENT_SELECTION_QUERY_REF) == 0) {
        refDiffers = 1;
    } else {
        refDiffers = 0;
    }
    if (refDiffers == 0) {
        return;
    }
    M2C_FIELD(shop, u8 *, SHOP_SELECTED_ITEM_REF) = (u8)M2C_FIELD(item, u8 *, SIM_ENT_SELECTION_QUERY_REF);
    M2C_FIELD(shop, u8 *, SHOP_SELECTED_ITEM_REF + 1) = (u8)M2C_FIELD(item, u8 *, SIM_ENT_SELECTION_QUERY_REF + 1);
    sim_action_advance(shop, SHOP_SELECTION_ADVANCE_CODE);
}

/* Stores the mode in the sim move action's SIM_MOVE_MODE field; for the seeker
 * modes 2-4, also clear the unit's tile placement if it still occupies any.
 * NOTE (same execution): sim_move_set_result (main_0205325C.c) shares this
 * store-code / guard / clear_unit_placement_if_placed skeleton but adds a trailing
 * sim_action_advance, so no byte-identical whole-function twin is known. */
void shop_set_mode(void *moveAction, s32 mode, M2C_UNK unit) {
    M2C_UNK clear_unit_placement_if_placed(void *, M2C_UNK);
    M2C_FIELD(moveAction, s32 *, SIM_MOVE_MODE) = mode;
    if ((mode != 2) && (mode != 3) && (mode != 4)) {
        return;
    }
    clear_unit_placement_if_placed(moveAction, unit);
}

/* If the unit still occupies its main footprint tiles (SIM_ENT_PLACED_B), clear its
 * placement; otherwise return 0. The move action (self) is unused. NOTE (same
 * execution): shop_set_mode and sim_move_set_result both call this with
 * (moveAction, unit) for the same guard-and-clear sequence. */
M2C_UNK clear_unit_placement_if_placed(void *self, M2C_UNK unit) {
    M2C_UNK sim_entity_clear_placement(void *);
    u8 placed = M2C_FIELD((void *)unit, u8 *, SIM_ENT_PLACED_B);
    if (placed == 0) {
        return placed;
    }
    return sim_entity_clear_placement((void *)unit);
}

/* Likely name: Shop_Update
 * Forwards to shop_advance_mode to advance the shop state. */
void shop_update(void) {
    /* Shop move action's choice-3 handler: tail-call shop_advance_mode with the
     * incoming (moveAction, unit) arguments passed straight through in r0/r1, so it
     * advances the action to mode 4 without building a stack frame of its own. */
    shop_advance_mode();
}

#pragma cplusplus on
/* Handles a shop move action's choice-2 branch: ask the shop actor's virtual
 * slot-2 method to act on the selected unit and the entity referenced by the
 * action; a nonzero result cancels the mode-4 shop advance. NOTE (same
 * execution): both choice-2 call sites in sim_move_action_base_slot_02 invoke
 * this with (moveAction, unit). */
extern "C" void shop_trigger_purchase(void *moveAction, M2C_UNK unit) {
    ShopActorVtbl *actor;

    actor = (ShopActorVtbl *)sim_move_get_actor(moveAction);
    if (actor == NULL) {
        return;
    }
    sim_action_advance(moveAction, SHOP_ADVANCE_REQUEST);
    if (actor->m2(unit, sim_action_get_referenced_entity(M2C_FIELD(moveAction, s32 *, SHOP_ACTION_TARGET_REF))) != 0) {
        return;
    }
    shop_advance_mode(moveAction, unit);
}
#pragma cplusplus off
/* Return the actor pointer installed in a move action; for a shop entry this is
 * the embedded plotter sub-object that handles the shop interaction. */
s32 sim_move_get_actor(void *moveAction) {
    return M2C_FIELD(moveAction, s32 *, SHOP_ACTION_ACTOR);
}

/* Likely name: Shop_AdvanceMode
 * Calls shop_set_mode with mode 4. */
M2C_UNK shop_advance_mode(M2C_UNK moveAction, M2C_UNK unit) {
    void shop_set_mode(void *, M2C_UNK, M2C_UNK);

    /* Advance a shop move action to mode 4 after a successful shop interaction:
     * tail-call shop_set_mode with the action, SHOP_ADVANCE_MODE and the unit so the
     * setter clears the unit's placement through its modes-2/3/4 path.
     * NOTE (same execution): the fixed-mode shop_set_mode calls in
     * sim_move_action_base_slot_02 (mode 2 on cancel, mode 3 on retry, mode 4 with
     * no actor) run this same single-call body; only the mode constant differs. */
    shop_set_mode((void *)moveAction, SHOP_ADVANCE_MODE, unit);
}

/* Invoke the shop actor attached to an action: the actor object lives at
 * SIM_MOVE_SUBSTATE on the action, and its vtable invoke slot is called with the
 * actor as this, the entity and an extra argument. NOTE (same execution): no
 * byte-identical twin; func_02074714 and sim_action_advance share this dispatch
 * shape but call other vtable slots with different argument counts. */
void shop_action_invoke_actor(void *action, M2C_UNK entity, M2C_UNK arg) {
    void **actor;
    actor = M2C_FIELD(action, void ***, SIM_MOVE_SUBSTATE);
    (M2C_FIELD(*actor, void (**)(void **, M2C_UNK, M2C_UNK), SHOP_ACTOR_INVOKE_SLOT_OFF))(actor, entity, arg);
}

/* In simulation move mode 1, pick the destination tile for the commanded unit
 * and store it in the action's TARGET_X/TARGET_Y bytes.  The unit at the action's
 * query position is checked against its info gate/selectable flags and parent
 * ref, then its part footprint is placed near its own board tile; when no
 * placement is found the queried unit's own tile is used instead.
 * NOTE (same execution): construction_effect_load_source shares the info-record
 * validation and byte-board-pos footprint copy tail. */
void sim_move_pick_target_tile(void *moveAction, void *unit) {
    u8 chosenTile[8];
    u8 footprint[8];
    u8 origin[8];
    void *queriedUnit;
    void *fallbackTile;
    if (M2C_FIELD(moveAction, s32 *, SIM_MOVE_MODE) != 1)
        return;
    queriedUnit = (void *)get_entity_at_query_pos(moveAction + SIM_MOVE_QUERY_POS);
    if (queriedUnit) {
        if (!M2C_FIELD(M2C_FIELD(M2C_FIELD(queriedUnit, void **, SIM_ENT_INFO_PTR), void **, SIM_ENT_INFO_GATE_PTR), u8 *, SIM_ENT_INFO_GATE_BYTE) && !M2C_FIELD(queriedUnit, u8 *, UNIT_AT_POS_SELECTABLE))
            queriedUnit = 0;
        if (queriedUnit && has_distinct_parent_ref(queriedUnit))
            queriedUnit = 0;
    }
    if (!queriedUnit)
        return;
    vector2u8_init(chosenTile);
    copy_byte_board_pos(footprint, catalog_get_part_offset(M2C_FIELD(queriedUnit, s32 *, SIM_ENT_INFO_PTR)));
    copy_byte_board_pos(origin, get_unit_board_pos(queriedUnit, 0));
    if (find_best_placement_tile(chosenTile, unit, footprint, origin, 1)) {
        M2C_FIELD(moveAction, u8 *, SIM_MOVE_TARGET_X) = chosenTile[4];
        M2C_FIELD(moveAction, u8 *, SIM_MOVE_TARGET_Y) = chosenTile[5];
        return;
    }
    fallbackTile = (void *)get_unit_board_pos(queriedUnit, 0);
    M2C_FIELD(moveAction, u8 *, SIM_MOVE_TARGET_X) = M2C_FIELD(fallbackTile, u8 *, 4);
    M2C_FIELD(moveAction, u8 *, SIM_MOVE_TARGET_Y) = M2C_FIELD(fallbackTile, u8 *, 5);
}

/* Non-deleting release hook (endpoint plotter vtable slot 00): run the shared
 * plotter-base release no-op and return the plotter unchanged, without freeing it.
 * NOTE (same execution): byte-identical to sim_segmented_vector_plotter_slot_00,
 * sim_sidestep_avoidance_plotter_slot_00 and sim_wait_for_obstacle_plotter_slot_00;
 * slot_01 of each plotter runs the same no-op hook but also frees the effect. */
s32 sim_endpoint_plotter_slot_00(s32 plotter) {
    M2C_UNK sim_plotter_base_release_noop();
    sim_plotter_base_release_noop();
    return plotter;
}

/* Non-deleting release hook (arc-seeker vtable slot 00): the arc seeker owns no
 * resources of its own, so releasing it does nothing and the caller keeps the
 * object. SAME EXECUTION: bare `bx lr`, identical to every other empty release
 * hook (sim_repair_structure_action_slot_00, sim_move_action_base_slot_00,
 * sim_load_action_release_noop, sim_align_to_tile_seeker_slot_00). */
void sim_arc_seeker_slot_00(void) {
}

/* Likely name: Shop_EntryCtor9
 * Constructs the type-9 shop entry, installing vtable shop_entry_vtbl_9 and
 * initializing its two embedded sub-objects. */
void *shop_entry_ctor_9(void *self, M2C_UNK parent, M2C_UNK byteParam, M2C_UNK destPos) {
    M2C_UNK sim_move_action_base_init(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK sim_endpoint_plotter_init(M2C_UNK);
    M2C_UNK sim_arc_seeker_init(M2C_UNK);
    extern M2C_UNK shop_entry_vtbl_9;

    /* Construct the type-9 (arc-projectile) shop entry: init the move-action base
     * in arc mode, install its vtable, set up the embedded endpoint plotter and
     * arc seeker, then link the sub-objects. Same execution as shop_entry_ctor_8,
     * shop_entry_ctor_10 and shop_entry_ctor_11, which differ only in the mode,
     * vtable and sub-object layout. */
    sim_move_action_base_init(self, parent, SHOP_ENTRY_MODE_ARC, byteParam, destPos);
    M2C_FIELD(self, M2C_UNK **, 0) = &shop_entry_vtbl_9;
    sim_endpoint_plotter_init(self + SHOP_ENTRY_PLOTTER);
    sim_arc_seeker_init(self + SHOP_ENTRY_SEEKER_ARC);
    shop_entry_init_9(self);
    return self;
}

/* Non-deleting destructor (vtable slot 00) for the type-9 arc-projectile shop entry:
 * release its embedded endpoint plotter and the move-action base, then return the
 * entry. NOTE (same execution):
 * sim_move_direct_vector_projectile_action_slot_00 and
 * sim_move_projectile_spell_action_slot_00 (type-10/type-11 destructors) run this
 * exact body; sim_move_unit_action_slot_00 runs the same sequence with the A*
 * plotter release hook instead of sim_plotter_base_release_noop. */
s32 shop_entry_dtor_9(s32 self) {
    M2C_UNK sim_move_action_base_release_noop(s32);
    sim_plotter_base_release_noop(self + SHOP_ENTRY_PLOTTER);
    sim_move_action_base_release_noop(self);
    return self;
}

/* Deletes the type-9 (arc-projectile) shop entry: releases its embedded
 * endpoint plotter and move-action base, then frees the entry memory.
 * Same execution as the type-10 and type-11 shop-entry delete functions. */
s32 shop_entry_delete_9(s32 entry) {
    M2C_UNK effect_free(s32);
    sim_plotter_base_release_noop(entry + SHOP_ENTRY_PLOTTER);
    sim_move_action_base_release_noop(entry);
    effect_free(entry);
    return entry;
}

/* Likely name: Shop_EntryInit9
 * Initializes the two embedded sub-objects of the type-9 entry. */
void shop_entry_init_9(s32 entry) {
    /* Link the type-9 entry's embedded endpoint plotter and arc seeker into its
     * move-action fields. NOTE (same execution): shop_entry_init_10 and
     * shop_entry_init_11 run this exact body (same plotter/seeker offsets), and
     * shop_entry_init_8 differs only in the seeker offset (SHOP_ENTRY_SEEKER_ASTAR). */
    shop_entry_set_plotter(entry, entry + SHOP_ENTRY_PLOTTER);
    shop_entry_set_seeker(entry, entry + SHOP_ENTRY_SEEKER_ARC);
}

/* Non-deleting release hook (direct-vector seeker vtable slot 00): the seeker
 * owns no resources of its own, so releasing it does nothing and the caller keeps
 * the object. SAME EXECUTION: bare `bx lr`, identical to
 * sim_align_to_tile_seeker_slot_00, sim_arc_seeker_slot_00,
 * sim_load_action_release_noop, sim_harvest_action_release_noop,
 * sim_move_action_base_release_noop and sim_plotter_base_release_noop. */
void sim_direct_vector_seeker_slot_00(void) {
}

/* Constructs a type-10 shop entry (move-action mode 10): initializes the move
 * action base, installs the type-10 vtable, then initializes the embedded
 * endpoint plotter, direct-vector seeker and the entry's sub-object links.
 * NOTE (same execution): shop_entry_ctor_11 (mode 11) runs the same body apart
 * from its mode constant, vtable and the extra unused argument. */
void *shop_entry_ctor_10(void *self, M2C_UNK parent, M2C_UNK paramA, M2C_UNK paramB) {
    M2C_UNK sim_move_action_base_init(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK sim_endpoint_plotter_init(M2C_UNK);
    M2C_UNK sim_direct_vector_seeker_init(M2C_UNK, M2C_UNK);
    extern M2C_UNK shop_entry_vtbl_10;

    sim_move_action_base_init(self, parent, SHOP_ENTRY_MODE_DIRECT, paramA, paramB);
    M2C_FIELD(self, M2C_UNK **, 0) = &shop_entry_vtbl_10;
    sim_endpoint_plotter_init(self + SHOP_ENTRY_PLOTTER);
    sim_direct_vector_seeker_init(self + SHOP_ENTRY_SEEKER_DIRECT, 0);
    shop_entry_init_10(self);
    return self;
}

/* Base (non-deleting) destructor for the type-10 shop entry: release the embedded
 * endpoint plotter and the move-action base, but do not free the entry itself
 * (the deleting destructor shop_entry_delete_10 also frees it).
 * NOTE (same execution): the type-9 and type-11 base destructors
 * sim_move_arc_projectile_action_slot_00 and sim_move_projectile_spell_action_slot_00
 * run this same release-then-return body with the same plotter and base offsets. */
s32 shop_entry_dtor_10(s32 entry) {
    sim_plotter_base_release_noop(entry + SHOP_ENTRY_PLOTTER);
    sim_move_action_base_release_noop(entry);
    return entry;
}

/* Deleting destructor for the type-10 shop entry: releases the embedded endpoint
 * plotter and move-action base, then frees the entry memory.
 * NOTE (same execution): shop_entry_delete_9, sim_move_projectile_spell_action_slot_01
 * and sim_move_unit_action_slot_01 run the same release-then-free sequence; the
 * type-10 slot-00 destructor omits the effect_free. */
s32 shop_entry_delete_10(s32 entry) {
    M2C_UNK effect_free(s32);
    sim_plotter_base_release_noop(entry + SHOP_ENTRY_PLOTTER);
    sim_move_action_base_release_noop(entry);
    effect_free(entry);
    return entry;
}

/* Links the embedded sub-objects of a type-10 shop entry: stores the address of
 * the endpoint plotter in the entry's plotter link and the address of the
 * direct-vector seeker in its seeker link.
 * NOTE (same execution): shop_entry_init_9 and shop_entry_init_11 run this same
 * body (both use +100/+112); shop_entry_init_8 puts its seeker at +188. */
void shop_entry_init_10(s32 self) {
    shop_entry_set_plotter(self, self + SHOP_ENTRY_PLOTTER);
    shop_entry_set_seeker(self, self + SHOP_ENTRY_SEEKER_DIRECT);
}

/* Constructs a type-11 shop entry (widget class 231): initializes the move action
 * base with mode 11, installs the class vtable, then initializes the embedded
 * endpoint plotter, direct-vector seeker, and the entry's sub-object links.
 * NOTE (same execution): shop_entry_ctor_10 (mode 10) runs the same body apart from
 * its mode constant and vtable; the fourth argument is unused by both. */
void *shop_entry_ctor_11(void *self, M2C_UNK parent, M2C_UNK paramA, M2C_UNK unusedParam, M2C_UNK paramC) {
    M2C_UNK sim_move_action_base_init(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK sim_endpoint_plotter_init(M2C_UNK);
    M2C_UNK sim_direct_vector_seeker_init(M2C_UNK, M2C_UNK);
    extern M2C_UNK shop_entry_vtbl_11;

    sim_move_action_base_init(self, parent, SHOP_ENTRY_MODE_SPELL, paramA, paramC);
    M2C_FIELD(self, M2C_UNK **, 0) = &shop_entry_vtbl_11;
    sim_endpoint_plotter_init(self + SHOP_ENTRY_PLOTTER);
    sim_direct_vector_seeker_init(self + SHOP_ENTRY_SEEKER_DIRECT, 0);
    shop_entry_init_11(self);
    return self;
}

/* Likely name: Shop_EntryDtor11
 * Destroys the type-11 entry's sub-objects and base. */
s32 sim_move_projectile_spell_action_slot_00(s32 entry) {
    /* Non-deleting destructor (vtable slot 00) for the type-11 projectile-spell
     * shop entry: release the embedded endpoint plotter at SHOP_ENTRY_PLOTTER, run
     * the no-op move-action base release hook, then return the entry.
     * NOTE (same execution): shop_entry_dtor_9 and shop_entry_dtor_10 run this exact
     * release-then-return body; the deleting destructor
     * sim_move_projectile_spell_action_slot_01 adds effect_free(entry). */
    sim_plotter_base_release_noop(entry + SHOP_ENTRY_PLOTTER);
    sim_move_action_base_release_noop(entry);
    return entry;
}

/* Type-11 (projectile-spell) shop-entry deleting destructor; see the body comment. */
s32 sim_move_projectile_spell_action_slot_01(s32 entry) {
    /* Deleting destructor (type-11 shop entry / projectile-spell move action):
     * release the embedded endpoint plotter at SHOP_ENTRY_PLOTTER, run the no-op
     * move-action base release, then free the entry itself.
     * NOTE (same execution): shop_entry_delete_9,
     * shop_entry_delete_10 and sim_move_unit_action_slot_01
     * run the same release-then-free sequence (the type-8 variant's plotter slot is
     * the A* destructor); sim_move_projectile_spell_action_slot_00 omits the free. */
    sim_plotter_base_release_noop(entry + SHOP_ENTRY_PLOTTER);
    sim_move_action_base_release_noop(entry);
    effect_free(entry);
    return entry;
}

/* Likely name: Shop_EntryInit11
 * Initializes the embedded sub-objects of the type-11 entry. */
void shop_entry_init_11(s32 entry) {
    /* Link the type-11 entry's embedded endpoint plotter and direct-vector seeker
     * into its move-action fields. NOTE (same execution): shop_entry_init_9 and
     * shop_entry_init_10 run this exact body (same plotter/seeker offsets);
     * shop_entry_init_8 differs only in the seeker offset (SHOP_ENTRY_SEEKER_ASTAR). */
    shop_entry_set_plotter(entry, entry + SHOP_ENTRY_PLOTTER);
    shop_entry_set_seeker(entry, entry + SHOP_ENTRY_SEEKER_DIRECT);
}

/* Constructs the type-8 (A*) shop entry; see the body comment and the
 * SHOP_ENTRY_* constants in common.h for the embedded sub-object layout. */
void *shop_entry_ctor_8(void *self, M2C_UNK parent, M2C_UNK byteParam, M2C_UNK destPos) {
    M2C_UNK sim_move_action_base_init(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK sim_astar_plotter_init(M2C_UNK);
    M2C_UNK sim_direct_vector_seeker_init(M2C_UNK, M2C_UNK);
    extern M2C_UNK shop_entry_vtbl_8;

    /* Construct the type-8 shop entry: init the move-action base in A* mode,
     * install its vtable, set up the embedded A* plotter and direct-vector seeker,
     * then link the sub-objects. Same execution as shop_entry_ctor_10 and
     * shop_entry_ctor_11, which differ only in mode, vtable and sub-object layout. */
    sim_move_action_base_init(self, parent, SHOP_ENTRY_MODE_ASTAR, byteParam, destPos);
    M2C_FIELD(self, M2C_UNK **, 0) = &shop_entry_vtbl_8;
    sim_astar_plotter_init(self + SHOP_ENTRY_PLOTTER);
    sim_direct_vector_seeker_init(self + SHOP_ENTRY_SEEKER_ASTAR, 1);
    shop_entry_init_8(self);
    return self;
}

/* Non-deleting destructor (vtable slot 00) for the type-8 A* move-unit action;
 * see the body comment for its release sequence. */
s32 sim_move_unit_action_slot_00(s32 self) {
    M2C_UNK sim_astar_plotter_slot_00(s32);

    /* Base (non-deleting) destructor, vtable slot 00 of the type-8 A* move-unit action:
     * destroy the embedded A* plotter at SHOP_ENTRY_PLOTTER, run the no-op move-action
     * base release hook, and return the action without freeing it.
     * NOTE (same execution): sim_move_unit_action_slot_01 runs this same release sequence
     * plus effect_free; shop_entry_dtor_9/10/11 share the release-then-return skeleton
     * with a different plotter destructor in place of sim_astar_plotter_slot_00. */
    sim_astar_plotter_slot_00(self + SHOP_ENTRY_PLOTTER);
    sim_move_action_base_release_noop(self);
    return self;
}

/* Deleting destructor (shop-entry vtable slot 01) for the type-8 A* move-unit
 * action: tear down the embedded A* plotter at SHOP_ENTRY_PLOTTER, run the
 * no-op action-base release hook, free the action effect and return it.
 * NOTE (same execution): sim_move_unit_action_slot_00 is this teardown without
 * the effect_free; sim_move_projectile_spell_action_slot_01 and
 * create_unit_faction_command_deleting_destructor run the same
 * release-then-free skeleton on other command/entry classes. */
s32 sim_move_unit_action_slot_01(s32 self) {
    sim_astar_plotter_slot_00(self + SHOP_ENTRY_PLOTTER);
    sim_move_action_base_release_noop(self);
    effect_free(self);
    return self;
}

/* Links the embedded sub-objects of a type-8 (A*) shop entry: store the address
 * of its A* path plotter in the plotter link and the address of its direct-vector
 * seeker in the seeker link.
 * NOTE (same execution): shop_entry_init_9, shop_entry_init_10 and
 * shop_entry_init_11 run this same two-store body; only the seeker offset differs
 * (SHOP_ENTRY_SEEKER_ASTAR = +188 here, +112 for the other entry types). */
void shop_entry_init_8(s32 entry) {
    shop_entry_set_plotter(entry, entry + SHOP_ENTRY_PLOTTER);
    shop_entry_set_seeker(entry, entry + SHOP_ENTRY_SEEKER_ASTAR);
}

/* Constructs a repair-structure simulation action: seeds the shared action base
 * with kind 12, installs g_sim_repair_structure_action_vtable, sets the active
 * result, copies the target board ref and clears the progress accumulators.
 * NOTE (same execution): the base-init / vtable-install opening matches the
 * sibling action initializers, but no other function writes this exact field set. */
void *sim_repair_structure_action_init(void *action, M2C_UNK parent, M2C_UNK teamRef, void *targetRef) {
    M2C_UNK sim_action_base_init(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_sim_repair_structure_action_vtable;
    Vec2b *ref;

    sim_action_base_init(action, parent, SIM_REPAIR_ACTION_KIND, teamRef);
    M2C_FIELD(action, M2C_UNK **, SIM_REPAIR_ACTION_VTABLE) = &g_sim_repair_structure_action_vtable;
    M2C_FIELD(action, s32 *, SIM_REPAIR_ACTION_RESULT) = SIM_REPAIR_ACTION_INITIAL_RESULT;
    ref = (Vec2b *)targetRef;
    *(Vec2b *)((u8 *)action + SIM_REPAIR_ACTION_TARGET_REF) = *ref;
    M2C_FIELD(action, s32 *, SIM_REPAIR_ACTION_TICKS) = 0;
    M2C_FIELD(action, s32 *, SIM_REPAIR_ACTION_BAR_X) = 0;
    M2C_FIELD(action, s32 *, SIM_REPAIR_ACTION_BAR_Y) = 0;
    return action;
}
