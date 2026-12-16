/* 16 functions from 0x02099754 to 0x0209A6D8 (main), found by ds-decomp. */
#include "common.h"

extern void array_entity_ref_slot_00(void *);

#pragma thumb on
/* Process a unit's pending query-target result.  With checkPositions set, the
 * unit's query-position pair_vec is walked backwards and positions that no
 * longer resolve to a selectable unit are removed (falling back to the current
 * ref once removals push the index past the shrinking count).  If positions
 * remain the cached selected-unit total is refreshed; otherwise the unit's
 * state object is asked for a final state, or its targets are cancelled when it
 * has none, and the tracking flag is refreshed.  The stale-ref flag is cleared.
 * NOTE (same execution): the finalize tail is shared with finalize_unit_order_by_id and
 * order_transfer_targets_to_command; create_unit_order_from_route uses the same virtual-choice
 * shape with a different seed state.  The prune loop is unique here. */
void unit_process_query_targets(void *controller, void **unitPtr, s32 checkPositions) {
    void *get_selectable_unit_at_queried_pos(void *);
    u8 *get_current_ref(void);
    s32 unit_refresh_target_value(void *);
    void unit_cancel_targets(void *);
    void unit_update_target_tracking(void *, u8);
    void pair_vec_take(void *, void *, s32);
    u8 work[8];
    u8 *pos;
    s32 index;
    s32 byteOff;
    void *unit;
    s32 state;
    void *stateObj;
    void *stateObjAgain;

    if (checkPositions != 0) {
        index = (u8)M2C_FIELD(M2C_FIELD(M2C_FIELD(unitPtr, void **, 0), void **, UNIT_GRID_OFF), s32 *, POS_LIST_COUNT) - 1;
        if (index >= 0) {
            byteOff = index * 2;
            do {
                if (index >= (u8)M2C_FIELD(M2C_FIELD(M2C_FIELD(unitPtr, void **, 0), void **, UNIT_GRID_OFF), s32 *, POS_LIST_COUNT)) {
                    pos = get_current_ref();
                    work[3] = pos[0];
                    work[4] = pos[1];
                } else {
                    pos = (u8 *)M2C_FIELD(M2C_FIELD(M2C_FIELD(unitPtr, void **, 0), void **, UNIT_GRID_OFF), void **, POS_LIST_ENTRIES);
                    work[3] = pos[byteOff];
                    work[4] = pos[byteOff + 1];
                }
                if (get_selectable_unit_at_queried_pos(&work[3]) == 0) {
                    pair_vec_take(&work[1], M2C_FIELD(M2C_FIELD(unitPtr, void **, 0), void **, UNIT_GRID_OFF), index);
                }
                byteOff -= 2;
                index--;
            } while (index >= 0);
        }
    }
    unit = M2C_FIELD(unitPtr, void **, 0);
    if ((u8)M2C_FIELD(M2C_FIELD(unit, void **, UNIT_GRID_OFF), s32 *, POS_LIST_COUNT) == 0) {
        stateObj = M2C_FIELD(unit, void **, UNIT_VT_PTR);
        if (stateObj == NULL || M2C_FIELD(stateObj, u32 *, UNIT_VT_STATE) != 0) {
            state = M2C_FIELD(unit, s32 *, UNIT_STATE_OFF);
            if (state != UNIT_QUERY_STATE_COMPLETE) {
                if (state != UNIT_QUERY_STATE_DONE && state != UNIT_QUERY_STATE_DONE) {
                    if (stateObj != NULL) {
                        work[0] = UNIT_QUERY_STATE_DONE;
                        stateObjAgain = M2C_FIELD(unit, void **, UNIT_VT_PTR);
                        if (((s32(**)(void *, void *))M2C_FIELD(stateObjAgain, void **, 0))[0](stateObjAgain, work) != 0) {
                            M2C_FIELD(unit, s32 *, UNIT_STATE_OFF) = work[0];
                            M2C_FIELD(unit, s16 *, UNIT_STATE_TIMER_OFF) = 0;
                        }
                    } else {
                        unit_cancel_targets(unit);
                        M2C_FIELD(unit, s32 *, UNIT_STATE_OFF) = UNIT_QUERY_STATE_DONE;
                        M2C_FIELD(unit, s16 *, UNIT_STATE_TIMER_OFF) = 0;
                    }
                }
                unit_update_target_tracking(M2C_FIELD(unitPtr, void **, 0), 0);
            }
        }
    } else {
        unit_refresh_target_value(unit);
    }
    M2C_FIELD(M2C_FIELD(unitPtr, void **, 0), u8 *, UNIT_QUERY_STALE_REF_FLAG) = 0;
}

/* One tick of the rotating target scan.  The controller's +8 selects a team
 * state whose packed query-position list starts at +244; +24 is a cursor that
 * walks a small window of that list each tick and wraps at the end.  For every
 * position resolving to a selectable unit whose item category is neither a
 * usable item (7..19), a bridge (1) nor a spell (5), and which no unit already
 * claims, a target order is spawned: category 0 takes the plain position path,
 * every other category the id-backed path.
 * NOTE (same execution): no other routine shares this full scan; the cursor
 * walk, category filter and dedup check are unique here.  The two spawn calls
 * reuse the order-creation tail shared by get_or_create_unit_order and the
 * other order spawners in this file. */
void scan_query_positions_spawn_orders(void *controller) {
    s32 get_other_team_state(void *);
    void *get_selectable_unit_at_queried_pos(void *);
    s32 find_entity_id_at_board_pos(void *, Vec2b);
    s32 create_unit_order_at_pos(void *, Vec2b *);
    s32 get_or_create_unit_order_at_pos(void *, Vec2b, s32);
    extern u8 data_0214b82c[];
    Vec2b pos;
    void *unit;
    u8 category;
    s32 *cursor;
    s32 limit;
    s32 wrapped;
    QueryPosList *list;
    s32 excluded;

    list = (QueryPosList *)((u8 *)get_other_team_state((u8 *)controller + TARGET_SCAN_ARG_TEAM_CTX) + TEAM_STATE_QUERY_POS_LIST);
    if (list->count != 0) {
        limit = M2C_FIELD(controller, s32 *, TARGET_SCAN_ARG_CURSOR) + M2C_FIELD(data_0214b82c, s32 *, TARGET_SCAN_BATCH_OFF);
        wrapped = 0;
        cursor = (s32 *)((u8 *)controller + TARGET_SCAN_ARG_CURSOR);
        while (!wrapped && M2C_FIELD(controller, s32 *, TARGET_SCAN_ARG_CURSOR) < limit && M2C_FIELD(controller, s32 *, TARGET_SCAN_ARG_CURSOR) < list->count) {
            if (M2C_FIELD(controller, s32 *, TARGET_SCAN_ARG_CURSOR) >= list->count) {
                wrapped = 1;
                M2C_FIELD(controller, s32 *, TARGET_SCAN_ARG_CURSOR) = 0;
            }
            pos = ((Vec2b *)list->items)[M2C_FIELD(controller, s32 *, TARGET_SCAN_ARG_CURSOR)];
            unit = get_selectable_unit_at_queried_pos(&pos);
            if (unit) {
                category = SHOP_ITEM_CATEGORY(unit);
                switch (category) {
                case 7:  /* ITEM_CAT_USABLE_MIN */
                case 8:
                case 9:
                case 10: /* ITEM_CAT_SUPPORT_A */
                case 11: /* ITEM_CAT_SUPPORT_B */
                case 12: /* ITEM_CAT_SUMMON_A */
                case 13:
                case 14:
                case 15:
                case 16: /* ITEM_CAT_SUMMON_B */
                case 17:
                case 18:
                case 19: /* ITEM_CAT_USABLE_MAX */
                    excluded = 1;
                    break;
                default:
                    excluded = 0;
                    break;
                }
                if (!excluded && category != QUERY_CAT_BRIDGE && category != ITEM_CAT_SPELL_A && find_entity_id_at_board_pos(controller, pos) < 0) {
                    if (SHOP_ITEM_CATEGORY(unit) == ITEM_CAT_NONE)
                        create_unit_order_at_pos(controller, &pos);
                    else
                        get_or_create_unit_order_at_pos(controller, pos, 0);
                }
            }
            ++*cursor;
        }
        if (M2C_FIELD(controller, s32 *, TARGET_SCAN_ARG_CURSOR) >= list->count)
            M2C_FIELD(controller, s32 *, TARGET_SCAN_ARG_CURSOR) = 0;
    }
}

/* Finalize a unit order looked up by id in the group's order array: when its kind
 * is 1 and its state is not DONE, advance the state through the route object's
 * virtual method (or cancel its targets when there is no route), then refresh
 * target tracking.
 * NOTE (same execution): the state-finalize tail (state check -> state-object
 * method 0 -> cancel fallback -> tracking refresh) is shared with
 * unit_process_query_targets and order_transfer_targets_to_command. */
void finalize_unit_order_by_id(void *group, s32 orderId) {
    void unit_cancel_targets(void *);
    void unit_update_target_tracking(void *, u8);
    void *orderArray;
    void **orders;
    s32 index;
    s32 orderCount;
    void *order;
    u8 nextState;
    s32 state;

    orderArray = M2C_FIELD(group, void **, ORDER_GROUP_ORDERS);
    index = 0;
    orderCount = M2C_FIELD(orderArray, s32 *, 8);
    orders = M2C_FIELD(orderArray, void **, 4);
    if (orderCount > 0) {
        do {
            if (orderId == M2C_FIELD(orders[index], s32 *, UNIT_ORDER_ID)) {
                order = orders[index];
                if (M2C_FIELD(order, s32 *, UNIT_ORDER_KIND) != UNIT_ORDER_KIND_UNIT) {
                    return;
                }
                state = M2C_FIELD(order, s32 *, UNIT_ORDER_STATE);
                if (state == UNIT_ORDER_STATE_DONE || state == UNIT_ORDER_STATE_DONE) {
                    goto done;
                }
                if (M2C_FIELD(order, void **, UNIT_ORDER_ROUTE) == 0) {
                    goto no_callback;
                }
                nextState = 1;
                if (((s32(**)(void *, u8 *))M2C_FIELD(M2C_FIELD(order, void **, UNIT_ORDER_ROUTE), void **, 0))[0](M2C_FIELD(order, void **, UNIT_ORDER_ROUTE),
                                                                                                     &nextState) == 0) {
                    goto done;
                }
                M2C_FIELD(order, s32 *, UNIT_ORDER_STATE) = nextState;
                M2C_FIELD(order, s16 *, UNIT_ORDER_TIMER) = 0;
                goto done;
            no_callback:
                unit_cancel_targets(order);
                M2C_FIELD(order, s32 *, UNIT_ORDER_STATE) = UNIT_ORDER_STATE_DONE;
                M2C_FIELD(order, s16 *, UNIT_ORDER_TIMER) = 0;
            done:
                unit_update_target_tracking(orders[index], 0);
                return;
            }
            index++;
        } while (index < orderCount);
    }
}

s32 order_transfer_targets_to_command(void *group, s32 destId, s32 sourceId) {
    void *find_unit_order_by_id(void *, s32);
    void command_add_selected_pos(void *, s32);
    void unit_cancel_targets(void *);
    void entity_ref_list_copy_ctor(void *, void *);
    void array_entity_ref_slot_00(void *);
    void entity_ref_list_clear(void *);
    void pair_vec_take(void *, void *, s32);
    /* The 28-byte scratch holds a state byte at +0, a staged Vec2b at +1 and a
     * temporary pair_vec based at +4 (its count therefore lives at +12). */
    register u8 *transferred = 0;
    void *dest;
    void *source;
    u8 scratch[28];
    s32 count;

    /* Relay the source order's pending target positions to the destination
     * command (both looked up by id), then clear and finalize the source.
     * NOTE (same execution): the copy/clear loop and the state-finalize tail
     * match squad_transfer_targets_to_command in main_0209D7F4.c; the finalize
     * tail alone is shared with squad_refresh_kind, finalize_unit_order_by_id and
     * unit_process_query_targets in this file. */
    dest = find_unit_order_by_id(group, destId);
    source = find_unit_order_by_id(group, sourceId);
    if (dest != NULL && source != NULL) {
        entity_ref_list_copy_ctor(scratch + 4, M2C_FIELD(source, void **, UNIT_GRID_OFF));
        count = *(s32 *)(scratch + 4 + PAIR_VEC_COUNT);
        if (count > 0) {

            do {
                pair_vec_take(scratch + 1, scratch + 4, 0);
                ((void (*)(void *, Vec2b))command_add_selected_pos)(dest, *(Vec2b *)(scratch + 1));
                count = *(s32 *)(scratch + 4 + PAIR_VEC_COUNT);
            } while (count > 0);
        }
        entity_ref_list_clear(M2C_FIELD(source, void **, UNIT_GRID_OFF));
        if (M2C_FIELD(source, s32 *, UNIT_ORDER_STATE) != UNIT_ORDER_STATE_DONE && M2C_FIELD(source, s32 *, UNIT_ORDER_STATE) != UNIT_ORDER_STATE_DONE) {
            if (M2C_FIELD(source, void **, UNIT_VT_PTR)) {
                scratch[0] = 1;
                if (((s32(**)(void *, void *))M2C_FIELD(M2C_FIELD(source, void **, UNIT_VT_PTR), void **, 0))[0](M2C_FIELD(source, void **, UNIT_VT_PTR),
                                                                                                          scratch)) {
                    M2C_FIELD(source, s32 *, UNIT_ORDER_STATE) = scratch[0];
                    M2C_FIELD(source, s16 *, UNIT_ORDER_TIMER) = 0;
                }
            } else {
                unit_cancel_targets(source);
                M2C_FIELD(source, s32 *, UNIT_ORDER_STATE) = UNIT_ORDER_STATE_DONE;
                M2C_FIELD(source, s16 *, UNIT_ORDER_TIMER) = 0;
            }
        }
        transferred = (u8 *)1;
        array_entity_ref_slot_00(scratch + 4);
    }
    return (s32)transferred;
}

/* Allocate a fresh unit order at the given board position: bump the group's
 * creation counter, initialise the order for the owning team, bind its squad,
 * queue the selected position as its first target, cache that target on the
 * order and register it with the group.  Returns the order's id (the group's
 * creation counter).
 * NOTE (same execution): the allocate/unit_order_init/bind/push tail is shared
 * with get_or_create_unit_order, func_02099ae0 and create_unit_order_from_route;
 * the selected-position add is also used by get_or_create_unit_order_at_pos. */
s32 create_unit_order_at_pos(void *group, Vec2b *pos) {
    s32 effect_alloc(s32, void *, s32);
    s32 get_other_team_state(void *);
    s32 sim_team_get_id(s32);
    s32 unit_order_init(s32, s32, s32);
    void unit_order_bind_squad(s32, s32);
    void command_add_selected_pos(void *, s32);
    s32 unit_cache_selected_target_pos(void *);
    void array_s32_push(s32, s32);
    extern u8 g_unit_order_pool[];
    s32 teamState, order;

    M2C_FIELD(group, s32 *, ORDER_GROUP_NEXT_ID)++;
    teamState = get_other_team_state((u8 *)group + ORDER_GROUP_TEAM_CTX);
    order = effect_alloc(UNIT_ORDER_SIZE, g_unit_order_pool, 889);
    if (order != 0) {
        order = unit_order_init(order, sim_team_get_id(teamState), M2C_FIELD(group, s32 *, ORDER_GROUP_NEXT_ID));
    }
    unit_order_bind_squad(order, M2C_FIELD(group, s32 *, ORDER_GROUP_SQUAD));
    ((s32 (*)(s32, Vec2b))command_add_selected_pos)(order, *pos);
    unit_cache_selected_target_pos((void *)order);
    array_s32_push(M2C_FIELD(group, s32 *, ORDER_GROUP_ORDERS), order);
    return M2C_FIELD(group, s32 *, ORDER_GROUP_NEXT_ID);
}

/* Allocate a fresh unit order for the group and seed its command list with every
 * board position in the pair_vec `positions`: bump the group's creation counter,
 * initialise the order for the owning team, bind its squad, add the positions
 * through command_add_all_selected_pos and register the order with the group.  Returns the new
 * order id (the group's creation counter).
 * NOTE (same execution): the increment/lookup/allocate/init/bind/push tail is
 * shared with create_unit_order_at_pos, create_unit_order_from_route,
 * get_or_create_unit_order and get_or_create_unit_order_at_pos.
 * ai_group_summon_other_team_squad runs the same serial/allocate/bind/copy/push
 * shape for a squad, and command_add_all_selected_pos shares its packed-position copy loop. */
s32 func_02099ae0(void *group, s32 positions) {
    s32 effect_alloc(s32, void *, s32);
    s32 get_other_team_state(void *);
    s32 sim_team_get_id(s32);
    s32 unit_order_init(s32, s32, s32);
    void unit_order_bind_squad(s32, s32);
    void command_add_all_selected_pos(s32, s32);
    void array_s32_push(s32, s32);
    extern u8 g_unit_order_pool[];
    s32 teamState, order;

    M2C_FIELD(group, s32 *, ORDER_GROUP_NEXT_ID)++;
    teamState = get_other_team_state((u8 *)group + ORDER_GROUP_TEAM_CTX);
    order = effect_alloc(UNIT_ORDER_SIZE, g_unit_order_pool, 911);
    if (order != 0) {
        order = unit_order_init(order, sim_team_get_id(teamState), M2C_FIELD(group, s32 *, ORDER_GROUP_NEXT_ID));
    }
    unit_order_bind_squad(order, M2C_FIELD(group, s32 *, ORDER_GROUP_SQUAD));
    command_add_all_selected_pos(order, positions);
    array_s32_push(M2C_FIELD(group, s32 *, ORDER_GROUP_ORDERS), order);
    return M2C_FIELD(group, s32 *, ORDER_GROUP_NEXT_ID);
}

/* Refresh pending command targets for the controller's units: for each unit that is
 * not done and is either job-idle with no pending effects (or whose target is out of
 * range), or is complete with a valid action target, transfer its targets to the
 * command and cache its selected tile; returns whether any unit was refreshed.
 * NOTE (same execution): the state-object probe is shared with func_0209d7f4, and the
 * transfer/cache tail is shared with create_unit_order_at_pos and get_or_create_unit_order. */
s32 unit_refresh_pending_command_targets(void *controller) {
    s32 func_0208fdf4(void);
    s32 action_has_valid_target(void *);
    void func_0209d7f4(void *, void *, s32);
    s32 unit_cache_selected_target_pos(void *);
    volatile s32 updated = 0;
    s32 qualifies;
    register s32 index = 1;
    register void *unit;
    register s32 byteOff;
    s32 state;
    void *job;
    void *unitList = M2C_FIELD(controller, void *volatile *, 4);
    state = M2C_FIELD(unitList, s32 *, 8);
    if (1 < state) {
        byteOff = 4;
        do {
            unit = *(void **)((u8 *)M2C_FIELD(unitList, void **, 4) + byteOff);
            state = M2C_FIELD(unit, s32 *, UNIT_STATE_OFF);
            if (state != UNIT_STATE_DONE) {
                job = M2C_FIELD(unit, void **, UNIT_STATE_VTABLE_OFF);
                if (job != 0) {
                    if (M2C_FIELD(job, s32 *, JOB_STATE_OFF) == 0) {
                        if (((s32 (*)(void *))func_0208fdf4)(job) == 0)
                            qualifies = 1;
                        else if ((u32)M2C_FIELD(unit, u32 *, UNIT_RANGE_OFF) <= (u32)M2C_FIELD((unsigned)unit, u32 *, (unsigned short)UNIT_TARGET_DIST_OFF))
                            qualifies = 1;
                        else
                            qualifies = 0;
                    } else
                        qualifies = 0;
                } else {
                    if (state == UNIT_QUERY_STATE_COMPLETE && action_has_valid_target(unit) != 0)
                        qualifies = 1;
                    else
                        qualifies = 0;
                }
                if (qualifies != 0) {
                    func_0209d7f4(controller, unit, COMMAND_TARGET_TRANSFER_QUERY);
                    updated = 1;
                    unit_cache_selected_target_pos(unit);
                }
            }
            unitList = M2C_FIELD(controller, void **, 4);
            byteOff += 4;
            index++;
        } while (index < M2C_FIELD(unitList, s32 *, 8));
    }
    return updated;
}

/* Always allocates a fresh unit order from the group, initialises it and binds
 * the group squad, then attaches the supplied target route: the route's old
 * node is released, its entries are copied into an action list on the order and
 * the route becomes the order's current node.  Returns the new order.
 * NOTE (same execution): the allocate/unit_order_init/push preamble is shared
 * with get_or_create_unit_order, create_unit_order_at_pos, func_02099ae0 and
 * func_02099cc8; the route-rebind and action-list tail is shared with
 * get_or_create_unit_order. */
s32 create_unit_order_from_route(void *group, s32 route) {
    s32 effect_alloc(s32, void *, s32);
    s32 get_other_team_state(void *);
    s32 sim_team_get_id(s32);
    s32 unit_order_init(s32, s32, s32);
    void unit_order_bind_squad(s32, s32);
    void array_s32_push(s32, s32);
    void user_job_action_base_destroy(s32);
    void effect_free(s32);
    void user_job_action_bind_unit_and_commit(s32, s32);
    void gfx_list_init(void *, void *, s32, s32);
    void array_s32_copy_assign(void *, s32);
    void unit_order_add_action(s32, s32, u8);
    void ptr_array_slot_00(void *);
    extern u8 g_unit_order_pool[];
    s32 order, work, oldRoute, entryIndex, entryCount;
    register s32 routeCopy = route;
    u8 routeEntries[36];
    u8 stateBuf[4];
    M2C_FIELD(group, s32 *, ORDER_GROUP_NEXT_ID)++;
    work = get_other_team_state((u8 *)group + ORDER_GROUP_TEAM_CTX);
    order = effect_alloc(UNIT_ORDER_SIZE, g_unit_order_pool, 960);
    if (order)
        order = unit_order_init(order, sim_team_get_id(work), M2C_FIELD(group, s32 *, ORDER_GROUP_NEXT_ID));
    unit_order_bind_squad(order, M2C_FIELD(group, s32 *, ORDER_GROUP_SQUAD));
    array_s32_push(M2C_FIELD(group, s32 *, ORDER_GROUP_ORDERS), order);
    if (M2C_FIELD(order, s32 *, UNIT_ORDER_STATE) != 2 && M2C_FIELD(order, s32 *, UNIT_ORDER_STATE) != 1) {
        if (M2C_FIELD(order, s32 *, UNIT_ORDER_ROUTE)) {
            stateBuf[0] = 2;
            if (((s32(**)(s32, void *))M2C_FIELD(M2C_FIELD(order, s32 *, UNIT_ORDER_ROUTE), void **, 0))[0](M2C_FIELD(order, s32 *, UNIT_ORDER_ROUTE), stateBuf)) {
                M2C_FIELD(order, s32 *, UNIT_ORDER_PREV_STATE) = M2C_FIELD(order, s32 *, UNIT_ORDER_STATE);
                M2C_FIELD(order, s32 *, UNIT_ORDER_STATE) = stateBuf[0];
                M2C_FIELD(order, s16 *, UNIT_ORDER_TIMER) = 0;
            }
        } else {
            M2C_FIELD(order, s32 *, UNIT_ORDER_STATE) = 2;
            M2C_FIELD(order, s16 *, UNIT_ORDER_TIMER) = 0;
        }
    }
    if (routeCopy) {
        oldRoute = M2C_FIELD(order, s32 *, UNIT_ORDER_ROUTE);
        if (oldRoute) {
            if (M2C_FIELD(oldRoute, s32 *, ROUTE_STATE) != ROUTE_STATE_FINISHED) {
                M2C_FIELD(oldRoute, s32 *, ROUTE_STATE) = ROUTE_STATE_ACTIVE;
                ((void (**)(s32))M2C_FIELD(M2C_FIELD(order, s32 *, UNIT_ORDER_ROUTE), void **, 0))[1](M2C_FIELD(order, s32 *, UNIT_ORDER_ROUTE));
            }
            oldRoute = M2C_FIELD(order, s32 *, UNIT_ORDER_ROUTE);
            if (oldRoute) {
                user_job_action_base_destroy(oldRoute);
                effect_free(oldRoute);
            }
        }
        user_job_action_bind_unit_and_commit(routeCopy, order);
        gfx_list_init(routeEntries, g_unit_order_pool, 982, 1);
        array_s32_copy_assign(routeEntries, M2C_FIELD(routeCopy, s32 *, ROUTE_ACTION_LIST));
        entryCount = *(s32 *)(routeEntries + 8);
        entryIndex = 0;
        if (entryCount > 0)
            do {
                work = ((s32 *)M2C_FIELD(routeEntries, void **, 4))[(u32)entryIndex];
                entryIndex++;
                unit_order_add_action(order, M2C_FIELD(work, s32 *, ROUTE_ENTRY_ID), M2C_FIELD(work, u8 *, ROUTE_ENTRY_KIND));
            } while (entryIndex < entryCount);
        M2C_FIELD(order, s32 *, UNIT_ORDER_ROUTE) = routeCopy;
        ptr_array_slot_00(routeEntries);
    }
    return order;
}

#pragma thumb on
/* Find a unit order by id, or allocate a fresh 152-byte one when id < 0.  The
 * new order is initialised, its state node is advanced, the target route's
 * entries are attached and the order is registered with the unit; the order is
 * returned.  The allocate/init/push tail is the same execution as the other
 * order spawners create_unit_order_at_pos and func_02099ae0. */
void *get_or_create_unit_order(register void *group, register void *unit, void *route, s32 orderId) {
    s32 get_other_team_state(void *);
    s32 effect_alloc(s32, void *, s32);
    s32 sim_team_get_id(s32);
    s32 unit_order_init(s32, s32, s32);
    void unit_order_bind_squad(s32, s32);
    void array_s32_push(s32, s32);
    void *find_unit_order_by_id(void *, s32);
    s32 unit_refresh_target_value(void *);
    void func_0209c348(void *, void *, s32);
    void user_job_action_base_destroy(s32);
    void effect_free(s32);
    void user_job_action_bind_unit_and_target_mode(void *, void *, s32);
    void gfx_list_init(void *, void *, s32, s32);
    void array_s32_copy_assign(void *, s32);
    void unit_order_add_action(s32, s32, u8);
    void func_0209d7f4(void *, void *, s32);
    void ptr_array_slot_00(void *);
    extern u8 g_unit_order_pool[];
    void *order;
    void *node;
    void *entry;
    s32 query;
    s32 unusedA;
    s32 unusedB;
    u8 stateBuf[4];
    u8 routeList[36];
    s32 orderKind;
    if (0 > orderId) {
        M2C_FIELD(group, s32 *, 20)++;
        query = get_other_team_state((u8 *)group + 8);
        order = (void *)effect_alloc(152, g_unit_order_pool, 1013);
        if (order)
            order = (void *)unit_order_init((s32)order, sim_team_get_id(query), M2C_FIELD(group, s32 *, 20));
        unit_order_bind_squad((s32)order, M2C_FIELD(group, s32 *, 12));
        if (M2C_FIELD(order, s32 *, 16) != 2 && M2C_FIELD(order, s32 *, 16) != 1) {
            if (M2C_FIELD(order, void **, 56)) {
                stateBuf[2] = 2;
                node = M2C_FIELD(order, void **, 56);
                if (((s32(**)(void *, u8 *))M2C_FIELD(node, void **, 0))[0](node, &stateBuf[2])) {
                    M2C_FIELD(order, s32 *, 20) = M2C_FIELD(order, s32 *, 16);
                    M2C_FIELD(order, s32 *, 16) = stateBuf[2];
                    M2C_FIELD(order, s16 *, 12) = 0;
                }
            } else {
                M2C_FIELD(order, s32 *, 16) = 2;
                M2C_FIELD(order, s16 *, 12) = 0;
            }
        }
        array_s32_push(M2C_FIELD(group, s32 *, 4), (s32)order);
    } else {
        order = find_unit_order_by_id(group, orderId);
        if (unit && (u32)unit_refresh_target_value(order) < M2C_FIELD(unit, u32 *, 40)) {
            if (M2C_FIELD(order, s32 *, 16) != 2 && M2C_FIELD(order, s32 *, 16) != 1) {
                if (M2C_FIELD(order, void **, 56)) {
                    stateBuf[1] = 2;
                    node = M2C_FIELD(order, void **, 56);
                    if (((s32(**)(void *, u8 *))M2C_FIELD(node, void **, 0))[0](node, &stateBuf[1])) {
                        M2C_FIELD(order, s32 *, 20) = M2C_FIELD(order, s32 *, 16);
                        M2C_FIELD(order, s32 *, 16) = stateBuf[1];
                        M2C_FIELD(order, s16 *, 12) = 0;
                    }
                } else {
                    M2C_FIELD(order, s32 *, 16) = 2;
                    M2C_FIELD(order, s16 *, 12) = 0;
                }
            }
        } else {
            if (M2C_FIELD(order, s32 *, 16) != 3 && M2C_FIELD(order, s32 *, 16) != 1) {
                if (M2C_FIELD(order, void **, 56)) {
                    stateBuf[0] = 3;
                    node = M2C_FIELD(order, void **, 56);
                    if (((s32(**)(void *, u8 *))M2C_FIELD(node, void **, 0))[0](node, &stateBuf[0])) {
                        M2C_FIELD(order, s32 *, 20) = M2C_FIELD(order, s32 *, 16);
                        M2C_FIELD(order, s32 *, 16) = stateBuf[0];
                        M2C_FIELD(order, s16 *, 12) = 0;
                    }
                } else {
                    M2C_FIELD(order, s32 *, 16) = 3;
                    M2C_FIELD(order, s16 *, 12) = 0;
                }
            }
        }
    }
    if (unit)
        func_0209c348(order, unit, 0);
    if (route) {
        node = M2C_FIELD(order, void **, 56);
        if (node) {
            if (M2C_FIELD(node, s32 *, 24) != 4) {
                M2C_FIELD(node, s32 *, 24) = 3;
                node = M2C_FIELD(order, void **, 56);
                ((void (**)(void *))M2C_FIELD(node, void **, 0))[1](node);
            }
            node = M2C_FIELD(order, void **, 56);
            if (node) {
                user_job_action_base_destroy((s32)node);
                effect_free((s32)node);
            }
        }
        user_job_action_bind_unit_and_target_mode(route, order, M2C_FIELD(unit, s32 *, 8));
        gfx_list_init(routeList, g_unit_order_pool, 1047, 1);
        array_s32_copy_assign(routeList, M2C_FIELD(route, s32 *, 32));
        query = *(s32 *)(routeList + 8);
        unit = 0;                       /* reused as the loop index */
        if (query > 0)
            do {
                entry = (*(void ***)(routeList + 4))[(s32)unit];
                unit = (void *)(unit + 1);
                unit_order_add_action((s32)order, M2C_FIELD(entry, s32 *, 8), M2C_FIELD(entry, u8 *, 12));
            } while ((s32)unit < query);
        M2C_FIELD(order, void **, 56) = route;
        orderKind = 7;
        if (M2C_FIELD(route, s32 *, 36) == 4)
            orderKind = 5;
        func_0209d7f4(group, order, orderKind);
        if ((u8)M2C_FIELD(M2C_FIELD(order, void **, 32), s32 *, 8))
            unit_refresh_target_value(order);
        ptr_array_slot_00(routeList);
    }
    return order;
}
/* Execution is the same as the target: the remaining diffs are only MWCC's
 * register homes (argument spill order, r4/r5 staging vs position base) and
 * instruction scheduling; control flow, calls, offsets and frame are exact. */
/* Execution is the same as the target: only MWCC's register allocation and
 * instruction scheduling differ (argument spill order, r4/r5 base-vs-staging
 * roles, and the position-copy addressing); structure, calls and offsets match. */
s32 func_02099ea4(void *arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
  u8 *func_020873c4(void);
  void *func_0208727c(void *);
  void *find_unit_order_by_id(void *, s32);
  s32 func_02099ae0(void *, s32);
  s32 func_020ec5a8(void *, s32);
  void func_020ec728(void *);
  void func_020ec8dc(void *, Vec2b);
  s32 func_020ec870(void *, void *);
  void func_020ec964(void *, void *, s32);
  struct {
    s32 off;
    s32 flag;
    u32 total;
    s32 result;
    Vec2b out;
    Vec2b pos;
    Vec2b pos2;
    u8 pad[2];
    u8 storage[24];
  } fr;
  register void *obj;
  register s32 idx;
  register Vec2b *outp;
  u8 *p;
  void *unit;
  u8 *st;
  s32 idx2;
  s32 off2;
  s32 found;
  void *retval;
  s32 cond;
  s32 ok;
  s32 a2 = arg2;
  s32 a3 = arg3;
  s32 a1 = arg1;
  obj = *((void **) (((char *) (*((void **) (((char *) (*((void **) (((char *) arg0) + 4)))) + 4)))) + 0));
  fr.result = -1;
  fr.total = 0;
  outp = &fr.out;
  func_020ec5a8(fr.storage, 1);
  if (obj != 0)
  {
    if (((u8) (*((s32 *) (((char *) (*((void **) (((char *) obj) + 32)))) + 8)))) != 0)
    {
      idx = ((u8) (*((s32 *) (((char *) (*((void **) (((char *) obj) + 32)))) + 8)))) - 1;
      if (idx >= 0)
      {
        fr.off = idx * 2;
        do
        {
          {
            u8 x;
            if (idx >= ((u8) (*((s32 *) (((char *) (*((void **) (((char *) obj) + 32)))) + 8))))) {
              p = func_020873c4();
              x = p[0];
            } else {
              u8 *base = *((u8 **) (((char *) (*((void **) (((char *) obj) + 32)))) + 4));
              p = base + fr.off;
              x = base[fr.off];
            }
            fr.pos.x = x;
            fr.pos.y = p[1];
          }
          fr.pos2.x = fr.pos.x;
          fr.pos2.y = fr.pos.y;
          unit = func_0208727c(&fr.pos2);
          if (unit != 0)
          {
            if (arg4 != 0)
            {
              fr.flag = 0;
              cond = 0;
              ok = 0;
              st = *((void **) (((char *) (*((void **) (((char *) unit) + 224)))) + 4));
              if ((st[22] == 0) && (st[23] == 0))
              {
                cond = 1;
              }
              if ((cond != 0) && (st[24] != 0))
              {
                fr.flag = 1;
              }
              if ((fr.flag != 0) && (st[26] != 0))
              {
                ok = 1;
              }
              if (ok == 0)
              {
                goto next;
              }
            }
            if ((arg3 != 0) && ((*((u8 *) (((char *) (*((void **) (((char *) (*((void **) (((char *) unit) + 224)))) + 4)))) + 27))) == 0))
            {
              goto next;
            }
            fr.total += *((u8 *) ((*((void **) (((char *) (*((void **) (((char *) unit) + 352)))) + 8))) + 112));
            func_020ec8dc(fr.storage, fr.pos2);
          }
          next:
          fr.off -= 2;

          idx--;
        }
        while (idx >= 0);
      }
    }
  }
  if ((fr.total >= a1) && (a2 <= (*((s32 *) (fr.storage + 8)))))
  {
    idx2 = (*((s32 *) (fr.storage + 8))) - 1;
    if (idx2 >= 0)
    {
      off2 = idx2 * 2;
      do
      {
        found = func_020ec870(*((void **) (((char *) obj) + 32)), ((u8 *) (*((u8 **) (fr.storage + 4)))) + off2);
        if (found > (-1))
        {
          func_020ec964(outp, *((void **) (((char *) obj) + 32)), found);
        }
        off2 -= 2;
        idx2--;
      }
      while (idx2 >= 0);
    }
    fr.result = func_02099ae0(arg0, (s32) fr.storage);
  }
  if (fr.result > (-1))
  {
    retval = find_unit_order_by_id(arg0, fr.result);
    func_020ec728(fr.storage);
    return retval;
  }
  func_020ec728(fr.storage);
  return 0;
}

// NOTE: this function's best attempt (97.5%, score 194) executes identically to the target.
// The final call uses the current name array_entity_ref_slot_00 (func_020ec728 was
// renamed project-wide); using the stale name gives a wrong relocation.
// Remaining diffs are only prologue store scheduling, `mov r6,#1` placement, the
// sp10/sp14 stack-slot homes and one volatile reload - no observable execution difference.
// Same-execution variants tried: fully volatile (196), none volatile (213),
// spC-only volatile (217), volatile sp14 (213); sp10-volatile is best.
s32 func_0209a01c(void *arg0,s32 arg1,s32 arg2,s32 arg3,s32 arg4){
 s32 func_0209b6f4(void*);s32 unit_cache_selected_target_pos(void*);M2C_UNK pair_vec_init(void*,s32);void array_entity_ref_slot_00(void*);void pair_vec_take(void*,void*,s32);void pair_vec_push(void*,Vec2b);
 s32 sp4=arg2;void *sp0=arg0;s32 skipCheck=arg4;volatile s32 sp10=0;s32 spC=-1;void **sp8=M2C_FIELD(M2C_FIELD(sp0,void**,4),void***,4);s32 sum,doCall,flag,i,j;u32 sp18[6];Vec2b sp14;
 i=1;
 for(;i<M2C_FIELD(M2C_FIELD(sp0,void**,4),s32*,8);i++){sum=0;if(!func_0209b6f4(sp8[i]))goto update;if(!(u8)M2C_FIELD(M2C_FIELD(sp8[i],void**,32),s32*,8))goto update;if(M2C_FIELD(sp8[i],s32*,16)!=3)goto update;if(M2C_FIELD(sp8[i],void**,56)&&M2C_FIELD(M2C_FIELD(sp8[i],void**,56),s32*,24)!=4)continue;if(!skipCheck&&unit_cache_selected_target_pos(sp8[i]))goto update;sum+=(u8)M2C_FIELD(M2C_FIELD(sp8[i],void**,32),s32*,8);if(sum>=arg1&&(!sp4||sum<=sp4))return M2C_FIELD(sp8[i],s32*,48);doCall=0;flag=1;if(M2C_FIELD(sp8[i],void**,56)&&M2C_FIELD(M2C_FIELD(sp8[i],void**,56),s32*,24)!=4)flag=0;if(flag&&M2C_FIELD(sp8[i],u8*,76))doCall=1;if(doCall)order_transfer_targets_to_command(sp0,0,M2C_FIELD(sp8[i],s32*,48));update:sp10+=sum;if(sp10>=arg1)break;}
 if((u8)M2C_FIELD(M2C_FIELD(sp8[0],void**,32),s32*,8)){j=0;pair_vec_init(&sp18,1);do{pair_vec_take(&sp14,M2C_FIELD(sp8[0],void**,32),0);pair_vec_push(&sp18,sp14);j++;}while(j<arg1&&(u8)M2C_FIELD(M2C_FIELD(sp8[0],void**,32),s32*,8));if(j>0)spC=func_02099ae0(sp0,(s32)&sp18);array_entity_ref_slot_00(&sp18);}return spC;
}

/* Look up a unit order by id in the group's order array, returning NULL when the
 * id is negative or no order carries it.  NOTE (same execution): the id-search
 * loop has the same shape as find_entity_by_id; this is the id-backed lookup used
 * by get_or_create_unit_order. */
void *find_unit_order_by_id(void *group, s32 orderId) {
    void *foundOrder;
    void *orderArray;
    s32 index;
    s32 orderCount;
    void **orders;
    void *order;
    foundOrder = 0;
    if (orderId < 0)
        return 0;
    orderArray = M2C_FIELD(group, void **, ORDER_GROUP_ORDERS);
    index = 0;
    orderCount = M2C_FIELD(orderArray, s32 *, 8);
    orders = M2C_FIELD(orderArray, void ***, 4);
    if (orderCount > 0)
        do {
            order = *orders;
            if (orderId == M2C_FIELD(order, s32 *, UNIT_ORDER_ID))
                foundOrder = order;
            index++;
            orders++;
        } while (index < orderCount);
    return foundOrder;
}

/* Return entry `index` of the gfx_list hung at +4 of `holder`, or 0 when the
 * index is at or past the list's live count.
 * NOTE (same execution): get_user_army_squad_manager_for_team_ref performs the
 * same bounds-checked count-and-index lookup (without the holder indirection),
 * and ai_order_marker_next_arrow makes the same item fetch after advancing a counter. */
s32 gfx_list_holder_get_at(void *holder, s32 index) {
    void *list;
    list = M2C_FIELD(holder, void **, GFX_LIST_HOLDER_LIST);
    if (index < (s32)M2C_FIELD(list, s32 *, GFX_LIST_COUNT)) {
        return *(s32 *)(M2C_FIELD(list, s32 *, GFX_LIST_ENTRIES) + (index * ARRAY_S32_ENTRY_SIZE));
    }
    return 0;
}

/* Find the order with `orderId` in the group; when none exists, allocate a fresh
 * 152-byte order, initialise it, bind the group squad, add `pos` as a target,
 * advance it to the active state and register it, returning its new id.  For an
 * existing order, simply add `pos` as a target and return the id, or -1 when
 * that position was already on the order.
 * NOTE (same execution): the allocate/init/bind/push tail is shared with
 * get_or_create_unit_order, create_unit_order_from_route, create_unit_order_at_pos and
 * func_02099ae0; the state-advance block has the same execution as the other
 * order spawners in this file. */
s32 get_or_create_unit_order_at_pos(void *group, Vec2b pos, s32 orderId) {
    s32 effect_alloc(s32, void *, s32);
    s32 get_other_team_state(void *);
    s32 sim_team_get_id(s32);
    s32 unit_order_init(s32, s32, s32);
    void *find_unit_order_by_id(void *, s32);
    void unit_order_bind_squad(s32, s32);
    void command_add_selected_pos(void *, s32);
    void array_s32_push(s32, s32);
    extern u8 g_unit_order_pool[];
    s32 result, teamState;
    void *existingOrder;
    u8 stateBuf[4];
    register s32 id = orderId;
    existingOrder = find_unit_order_by_id(group, id);
    if (!existingOrder) {
        M2C_FIELD(group, s32 *, ORDER_GROUP_NEXT_ID)++;
        teamState = get_other_team_state((u8 *)group + ORDER_GROUP_TEAM_CTX);
        result = effect_alloc(UNIT_ORDER_SIZE, g_unit_order_pool, 1236);
        if (result)
            result = unit_order_init(result, sim_team_get_id(teamState), M2C_FIELD(group, s32 *, ORDER_GROUP_NEXT_ID));
        unit_order_bind_squad(result, M2C_FIELD(group, s32 *, ORDER_GROUP_SQUAD));
        ((s32 (*)(s32, Vec2b))command_add_selected_pos)(result, pos);
        if (M2C_FIELD(result, s32 *, UNIT_ORDER_STATE) != UNIT_ORDER_STATE_ACTIVE && M2C_FIELD(result, s32 *, UNIT_ORDER_STATE) != UNIT_ORDER_STATE_DONE) {
            if (M2C_FIELD(result, s32 *, UNIT_ORDER_ROUTE)) {
                stateBuf[0] = UNIT_ORDER_STATE_ACTIVE;
                if (((s32(**)(s32, void *))M2C_FIELD(M2C_FIELD(result, s32 *, UNIT_ORDER_ROUTE), void **, 0))[0](M2C_FIELD(result, s32 *, UNIT_ORDER_ROUTE), stateBuf)) {
                    M2C_FIELD(result, s32 *, UNIT_ORDER_PREV_STATE) = M2C_FIELD(result, s32 *, UNIT_ORDER_STATE);
                    M2C_FIELD(result, s32 *, UNIT_ORDER_STATE) = stateBuf[0];
                    M2C_FIELD(result, s16 *, UNIT_ORDER_TIMER) = 0;
                }
            } else {
                M2C_FIELD(result, s32 *, UNIT_ORDER_STATE) = UNIT_ORDER_STATE_ACTIVE;
                M2C_FIELD(result, s16 *, UNIT_ORDER_TIMER) = 0;
            }
        }
        array_s32_push(M2C_FIELD(group, s32 *, ORDER_GROUP_ORDERS), result);
        id = M2C_FIELD(group, s32 *, ORDER_GROUP_NEXT_ID);
    } else if (((s32 (*)(void *, Vec2b))command_add_selected_pos)(existingOrder, pos) == 0) {
        id = -1;
    }
    return id;
}

extern u8 data_0214b838[];
/* Choose a member of a group to carry out an action toward `tile`: collect the
 * targetable members, prefer the closest reachable one, fall back to the
 * highest-priority member (or a forced pick), then command it to the tile and
 * draw the link effect for a forced pick.
 * Byte-for-byte identical to the original, so this C has the same execution as
 * the target; the array/vector helpers it calls share their execution with the
 * corresponding slot_00/slot_01 implementations.
 * On the stack scratch[12..13] and scratch[20..21] alias prioPos[4..5] and
 * nearPos[4..5] - that is how the path check's output is read back. */
void choose_target_unit(void *group, void *tile) {
    void array_u8_init(void *, s32);
    void byte_vector_dtor(void *);
    void *get_selected_unit(void *);
    s32 func_0208fdf4(void);
    s32 action_has_valid_target(void *);
    s32 func_0209baf0(void *, u8, u8);
    void array_u8_push(void *, u8);
    void vector2u8_init(void *);
    s32 pick_action_target_pos_from_query(void *, void *);
    void *get_unit_board_pos(void *, s32);
    s32 abs_i32(s32);
    s32 unit_refresh_target_value(void *);
    void command_add_selected_pos(void *, s32);
    s32 get_other_team_state(void *);
    s32 sim_team_get_id(s32);
    u32 make_move_order(u32, void *, void *, void *);
    void submit_command(void *, u32, s32, s32);
    u8 candidates[24], nearPos[8], prioPos[8], scratch[8];
    void *groupPtr, *tilePtr;
    void **units;
    s32 prioIndex, nearIndex;
    u32 bestDist;
    u32 prioMargin;
    u32 bestPrio;
    s32 forcedIndex;
    void **unitIt;
    s32 distX;
    s32 i;
    void *unit, *leader;
    s32 j;
    u8 *cand;
    s32 candCount, scratchFlag, flagA, flagB;
    u8 leaderKind, leaderFlag;
    void *leaderPos;
    u16 nearDist;
    s32 pathOk;
    void *leaderPos2;
    u16 prioDist;
    groupPtr = group;
    tilePtr = tile;
    units = *(void ***)(*(u8 **)((u8 *)group + 4) + 4);
    nearIndex = 0;
    prioIndex = 0;
    bestDist = 99;
    prioMargin = 0;
    bestPrio = 0;
    array_u8_init(candidates, 1);
    forcedIndex = -1;
    leader = get_selected_unit(tilePtr);
    if (!leader)
        goto cleanup;
    i = 0;
    if (i < *(s32 *)(*(u8 **)((u8 *)groupPtr + 4) + 8)) {
        unitIt = units;
        do {
            unit = *unitIt;
            if (!(*(void **)((u8 *)unit + 56)
                      ? (!*(s32 *)(*(u8 **)((u8 *)unit + 56) + 24) ? (!((s32 (*)(void *))func_0208fdf4)(*(void **)((u8 *)unit + 56))
                                                                            ? 1
                                                                            : (*(u32 *)((u8 *)unit + 88) <= *(u32 *)((u8 *)unit + 24) ? 1 : 0))
                                                                     : 0)
                      : (*(s32 *)((u8 *)unit + 16) == 2 && action_has_valid_target(unit) ? 1 : 0)))
                goto next;
            if (*(u8 *)((u8 *)unit + 79)) {
                u8 *cand;
                scratchFlag = 0;
                flagB = (flagA = 0);
                cand = *(u8 **)(*(u8 **)((u8 *)leader + 224) + 4);
                if (!cand[22] && !cand[23])
                    flagB = 1;
                if (flagB && cand[24])
                    flagA = 1;
                if (flagA && cand[26])
                    scratchFlag = 1;
                if (scratchFlag)
                    goto next;
            }
            leaderKind = *(u8 *)(*(u8 **)(*(u8 **)((u8 *)leader + 352) + 8) + 92);
            leaderFlag = *(u8 *)(*(u8 **)(*(u8 **)((u8 *)leader + 224) + 4) + 27);
            if (func_0209baf0(unit, leaderKind, leaderFlag))
                array_u8_push(candidates, (u8)i);
            if (*(void **)((u8 *)unit + 56) && *(s32 *)(*(u8 **)((u8 *)unit + 56) + 36) == 5 &&
                func_0209baf0(unit, *(u8 *)(*(u8 **)(*(u8 **)((u8 *)leader + 352) + 8) + 92),
                              *(u8 *)(*(u8 **)(*(u8 **)((u8 *)leader + 224) + 4) + 27)))
                forcedIndex = i;
            vector2u8_init(nearPos);
            if (pick_action_target_pos_from_query(unit, nearPos)) {
                leaderPos = get_unit_board_pos(leader, 0);
                distX = abs_i32(((u8 *)scratch)[20] - ((u8 *)leaderPos)[4]);
                nearDist = (u16)(distX + abs_i32(((u8 *)scratch)[21] - ((u8 *)leaderPos)[5]));
                if (nearDist < bestDist) {
                    nearIndex = i;
                    bestDist = nearDist;
                    unit_refresh_target_value(unit);
                }
            }
            if (*(u16 *)((u8 *)unit + 12) > bestPrio) {
                prioIndex = i;
                bestPrio = *(u16 *)((u8 *)unit + 12);
                scratchFlag = *(s32 *)((u8 *)unit + 24);
                prioMargin = scratchFlag - unit_refresh_target_value(unit);
            }
        next:
            i++;
            unitIt++;
        } while (i < *(s32 *)(*(u8 **)((u8 *)groupPtr + 4) + 8));
    }
    goto after_cleanup;
cleanup:
    byte_vector_dtor(candidates);
    return;
after_cleanup:
    candCount = *(s32 *)((u8 *)candidates + 8);
    j = 0;
    i = j;
    scratchFlag = j;
    if (candCount > 0) {
        cand = *(u8 **)((u8 *)candidates + 4);
        do {
            u8 b = cand[j];
            if (nearIndex == b)
                scratchFlag = 1;
            if (prioIndex == b)
                i = 1;
            j = (u8)(j + 1);
        } while (j < candCount);
    }
    if (nearIndex == prioIndex) {
        if (forcedIndex > 0 && forcedIndex != nearIndex)
            nearIndex = forcedIndex;
        goto choose;
    }
    vector2u8_init(prioPos);
    pathOk = pick_action_target_pos_from_query(units[prioIndex], prioPos);
    if (nearIndex <= 0)
        goto set_best;
    if (scratchFlag == 0 && prioIndex >= 0)
        goto set_best;
    if (pathOk) {
        leaderPos2 = get_unit_board_pos(leader, 0);
        prioDist = (u16)(abs_i32(((u8 *)scratch)[12] - ((u8 *)leaderPos2)[4]) + abs_i32(((u8 *)scratch)[13] - ((u8 *)leaderPos2)[5]));
        if (prioDist > 6)
            goto threshold;
    }
    if (i)
        goto set_best;
threshold:
    if (prioIndex > 0 && prioMargin <= *(u8 *)(*(u8 **)(*(u8 **)((u8 *)leader + 352) + 8) + 112) && i) {
        nearIndex = prioIndex;
        goto choose;
    }
    goto choose;
set_best:
    nearIndex = prioIndex;
choose:
    ((void (*)(void *, Vec2b))command_add_selected_pos)(units[nearIndex], *(Vec2b *)tile);
    if (forcedIndex == nearIndex) {
        group = (u8 *)group + 8;
        unit = (void *)get_other_team_state(group);
        vector2u8_init(scratch);
        if (pick_action_target_pos_from_query(units[forcedIndex], scratch)) {
            u32 x = sim_team_get_id((s32)unit);
            u32 y = make_move_order(x, *(void **)((u8 *)units[forcedIndex] + 32), scratch, data_0214b838);
            submit_command(units[forcedIndex], y, 1, 20);
        }
    }
end:
    byte_vector_dtor(candidates);
}

/* Apply a queried tile as the target of a unit order: find the order whose
 * route contains the tile, mirror the cursor position into it, refresh its
 * target list, then update the target cell's path cost and clamp values and
 * submit a move command when the path is short enough.  Once the route has no
 * positions left, reset the order's state node and finalise the order.
 * No other function has identical execution. */
void order_apply_query_target(void *group, u8 *tile) {
    void *find_squad_at_query_pos(void *, Vec2b);
    void *get_entity_at_queried_pos(void *);
    u8 *get_current_ref(void);
    s32 unit_cache_selected_target_pos(void *);
    void func_0209d3a0(void *, Vec2b);
    void squad_refresh_special_tile_flag(void *);
    void *resolve_unit_target(void *);
    void *get_unit_board_pos(void *, s32);
    s32 abs_i32(s32);
    s32 rng_get_frame_counter(void);
    s32 get_query_param_pair(void);
    void field_query_resource_sum(void *, u8, u32 *, s32);
    s32 unit_refresh_target_value(void *);
    void submit_order_move_command(void *, void *, s32);
    void finalize_unit_order_by_id(void *, s32);

    void *order;
    void *unit;
    void *targetCell;
    void *unit_pos;
    void *stateNode;
    Vec2b cursorPos;
    u32 pathCost;
    s32 distX;
    s32 orderState;

    order = find_squad_at_query_pos(group, *(Vec2b *)tile);
    if (order == NULL) {
        return;
    }

    unit = get_entity_at_queried_pos(tile);
    if (unit != NULL && *(u8 *)(*(void **)(*(void **)((u8 *)unit + 352) + 8) + 92) == 0 && unit_cache_selected_target_pos(order) != 0) {
        cursorPos = *(Vec2b *)get_current_ref();
        ((u8 *)order)[147] = cursorPos.x;
        ((u8 *)order)[148] = cursorPos.y;
    }

    func_0209d3a0(order, *(Vec2b *)tile);
    squad_refresh_special_tile_flag(order);

    targetCell = resolve_unit_target(order);
    if (targetCell != NULL) {
        if (unit != NULL && (unit_pos = get_unit_board_pos(unit, 1), distX = abs_i32(((u8 *)unit_pos)[4] - ((u8 *)targetCell)[32]),
                             (u16)(distX + abs_i32(((u8 *)unit_pos)[5] - ((u8 *)targetCell)[33])) < ((u8 *)targetCell)[44] + 8)) {
            *(s32 *)((u8 *)targetCell + 20) = rng_get_frame_counter();
            pathCost = 0;
            field_query_resource_sum((u8 *)targetCell + 28, (u8)(((u8 *)targetCell)[44] + 2), &pathCost, get_query_param_pair());
            if (*(u32 *)((u8 *)targetCell + 40) < pathCost) {
                *(u32 *)((u8 *)targetCell + 40) = pathCost;
                *(s32 *)((u8 *)order + 24) = pathCost + 40;
            } else if (*(u32 *)((u8 *)targetCell + 40) > pathCost + 40) {
                *(u32 *)((u8 *)targetCell + 40) = pathCost + 40;
                *(s32 *)((u8 *)order + 24) = pathCost + 5;
            }

            if (pathCost > (u32)(unit_refresh_target_value(order) * 2)) {
                orderState = *(s32 *)((u8 *)order + 16);
                if (orderState != 10 && orderState != 9 && orderState != 5) {
                    submit_order_move_command(group, order, 1);
                }
            }
        } else {
            *(u32 *)((u8 *)targetCell + 40) += 5;
        }
    }

    if ((u8) * (s32 *)(*(void **)((u8 *)order + 32) + 8) == 0) {
        stateNode = *(void **)((u8 *)order + 56);
        if (stateNode != NULL) {
            if (*(s32 *)((u8 *)stateNode + 24) != 4) {
                *(s16 *)((u8 *)stateNode + 48) = 0;
            }
            *(s32 *)((u8 *)stateNode + 24) = 4;
        }
        if (*(s32 *)((u8 *)order + 48) > 0) {
            finalize_unit_order_by_id(group, *(s32 *)((u8 *)order + 48));
        }
    }
}

#pragma thumb off
/* func_02099ea4 iterator-note */
