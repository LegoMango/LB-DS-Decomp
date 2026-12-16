/* 14 functions from 0x02097AF4 to 0x020987AC (main), found by ds-decomp. */
#include "common.h"

extern u8 g_entity_query_filter;

struct Coord98670 {
    u8 x;
    u8 y;
};
struct B1 {
    u8 x;
};

#pragma thumb on
s32 func_02097af4(void *ctx, u8 *obj, s32 kind, u32 mode, volatile s32 copy_coord, u8 * volatile dest, u8 * out) {
    void *get_unit_board_pos(void *, s32);
    s32 get_selected_unit(s32);
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    void pos_list_init(void *, s32);
    void func_02098324(void *, void *, void *, s32, u8, u8, s32);
    void func_020ef144(void *);
    s32 pos_list_count(void *);
    void *func_020ef1e0(void *, s32);
    volatile s32 r;
    volatile u32 m;
    u8 work[64];
    u8 p[20];
    u8 *item, *hit, *tile, *src;
    s32 i, type, good; u16 max;
    m = mode; r = 0;
    pos_list_init(work, 1);
    src = get_current_ref(); p[18] = src[0]; p[19] = src[1];
    src = get_current_ref(); p[16] = src[0]; p[17] = src[1];
    max = 0; i = max - 1;
    switch (m) {
    case 0:
        ((void (*)(void *, void *, void *, void *, s32, s32, s32))func_02098324)(ctx, work, obj + 220, get_unit_board_pos(obj, max), kind, 1, 20);
        i = max;
        if (pos_list_count(work) > 0) {
            do {
                item = func_020ef1e0(work, i); p[14] = item[0]; p[15] = item[1];
                hit = (u8 *)get_selected_unit((s32)(p + 14));
                if (hit != 0) {
                    type = *(u8 *)(*(u8 **)(*(u8 **)(hit + 352) + 8) + 92);
                    switch (type) {
                    case 0: case 1: case 2: case 3: case 4: case 5: case 6: good = 1; break;
                    case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: default: good = 0; break;
                    }
                    if (good) { p[16] = p[14]; p[17] = p[15]; }
                    else if (*(u16 *)(hit + 416) > max) { max = *(u16 *)(hit + 416); p[18] = p[14]; p[19] = p[15]; }
                }
                ++i;
            } while (i < pos_list_count(work));
        }
        if (max == 0) { p[18] = p[16]; p[19] = p[17]; }
        good = !same_unit_ref(p + 18, get_current_ref());
        if (good) {
            if (copy_coord) { tile = get_unit_board_pos((void *)get_selected_unit((s32)(p + 18)), 0); dest[4] = tile[4]; dest[5] = tile[5]; }
            else { out[0] = p[18]; out[1] = p[19]; }
            r = 1;
        } else if (copy_coord) { tile = get_unit_board_pos(obj, 0); dest[4] = tile[4]; dest[5] = tile[5]; r = 1; }
        break;
    case 1:
        ((void (*)(void *, void *, void *, void *, s32, s32, s32))func_02098324)(ctx, work, obj + 220, get_unit_board_pos(obj, 0), kind, 1, 6);
        i = max;
        if (pos_list_count(work) > 0) {
            do {
                item = func_020ef1e0(work, i); p[12] = item[0]; p[13] = item[1];
                hit = (u8 *)get_selected_unit((s32)(p + 12));
                if (hit != 0) {
                    type = *(u8 *)(*(u8 **)(*(u8 **)(hit + 352) + 8) + 92);
                    switch (type) {
                    case 0: case 1: case 2: case 3: case 4: case 5: case 6: good = 1; break;
                    case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: default: good = 0; break;
                    }
                    if (good) { p[16] = p[12]; p[17] = p[13]; }
                    else if (*(u16 *)(hit + 416) > max) { max = *(u16 *)(hit + 416); p[18] = p[12]; p[19] = p[13]; }
                }
                ++i;
            } while (i < pos_list_count(work));
        }
        if (max == 0) { p[18] = p[16]; p[19] = p[17]; }
        good = !same_unit_ref(p + 18, get_current_ref());
        if (good) {
            if (copy_coord) { tile = get_unit_board_pos((void *)get_selected_unit((s32)(p + 18)), 0); dest[4] = tile[4]; dest[5] = tile[5]; }
            else { out[0] = p[18]; out[1] = p[19]; }
            r = 1;
        } else if (copy_coord) { tile = get_unit_board_pos(obj, 0); dest[4] = tile[4]; dest[5] = tile[5]; r = 1; }
        break;
    case 2:
        ((void (*)(void *, void *, void *, void *, s32, s32, s32))func_02098324)(ctx, work, obj + 220, get_unit_board_pos(obj, max), kind, max, 20);
        i = max;
        if (pos_list_count(work) > 0) {
            do {
                item = func_020ef1e0(work, i); p[10] = item[0]; p[11] = item[1];
                hit = (u8 *)get_selected_unit((s32)(p + 10));
                if (hit != 0) {
                    type = *(u8 *)(*(u8 **)(*(u8 **)(hit + 352) + 8) + 92);
                    switch (type) {
                    case 0: case 1: case 2: case 3: case 4: case 5: case 6: good = 1; break;
                    case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: default: good = 0; break;
                    }
                    if (good) { p[16] = p[10]; p[17] = p[11]; }
                    else if (*(u16 *)(hit + 416) > max) { max = *(u16 *)(hit + 416); p[18] = p[10]; p[19] = p[11]; }
                }
                ++i;
            } while (i < pos_list_count(work));
        }
        if (max == 0) { p[18] = p[16]; p[19] = p[17]; }
        good = !same_unit_ref(p + 18, get_current_ref());
        if (good) {
            if (copy_coord) { tile = get_unit_board_pos((void *)get_selected_unit((s32)(p + 18)), 0); dest[4] = tile[4]; dest[5] = tile[5]; }
            else { out[0] = p[18]; out[1] = p[19]; }
            r = 1;
        } else if (copy_coord) { tile = get_unit_board_pos(obj, 0); dest[4] = tile[4]; dest[5] = tile[5]; r = 1; }
        break;
    case 3:
        ((void (*)(void *, void *, void *, void *, s32, s32, s32))func_02098324)(ctx, work, obj + 220, get_unit_board_pos(obj, 0), kind, 0, 6);
        i = max;
        if (pos_list_count(work) > 0) {
            do {
                item = func_020ef1e0(work, i); p[8] = item[0]; p[9] = item[1];
                hit = (u8 *)get_selected_unit((s32)(p + 8));
                if (hit != 0) {
                    type = *(u8 *)(*(u8 **)(*(u8 **)(hit + 352) + 8) + 92);
                    switch (type) {
                    case 0: case 1: case 2: case 3: case 4: case 5: case 6: good = 1; break;
                    case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: default: good = 0; break;
                    }
                    if (good) { p[16] = p[8]; p[17] = p[9]; }
                    else if (*(u16 *)(hit + 416) > max) { max = *(u16 *)(hit + 416); p[18] = p[8]; p[19] = p[9]; }
                }
                ++i;
            } while (i < pos_list_count(work));
        }
        if (max == 0) { p[18] = p[16]; p[19] = p[17]; }
        good = !same_unit_ref(p + 18, get_current_ref());
        if (good) {
            if (copy_coord) { tile = get_unit_board_pos((void *)get_selected_unit((s32)(p + 18)), 0); dest[4] = tile[4]; dest[5] = tile[5]; }
            else { out[0] = p[18]; out[1] = p[19]; }
            r = 1;
        } else if (copy_coord) { tile = get_unit_board_pos(obj, 0); dest[4] = tile[4]; dest[5] = tile[5]; r = 1; }
        break;
    case 4:
        ((void (*)(void *, void *, void *, void *, s32, s32, s32))func_02098324)(ctx, work, obj + 220, get_unit_board_pos(obj, max), kind, max, 20);
        i = max;
        if (pos_list_count(work) > 0) {
            do {
                item = func_020ef1e0(work, i); p[6] = item[0]; p[7] = item[1];
                hit = (u8 *)get_selected_unit((s32)(p + 6));
                if (hit != 0) {
                    type = *(u8 *)(*(u8 **)(*(u8 **)(hit + 352) + 8) + 92);
                    switch (type) { case 6: good = 1; break; default: good = 0; break; }
                    if (good) { p[16] = p[6]; p[17] = p[7]; }
                    else if (*(u16 *)(hit + 416) > max) { max = *(u16 *)(hit + 416); p[18] = p[6]; p[19] = p[7]; }
                }
                ++i;
            } while (i < pos_list_count(work));
        }
        if (max == 0) { p[18] = p[16]; p[19] = p[17]; }
        good = !same_unit_ref(p + 18, get_current_ref());
        if (good) {
            if (copy_coord) { tile = get_unit_board_pos((void *)get_selected_unit((s32)(p + 18)), 0); dest[4] = tile[4]; dest[5] = tile[5]; }
            else { out[0] = p[18]; out[1] = p[19]; }
            r = 1;
        } else if (copy_coord) { tile = get_unit_board_pos(obj, 0); dest[4] = tile[4]; dest[5] = tile[5]; r = 1; }
        break;
    case 5:
        ((void (*)(void *, void *, void *, void *, s32, s32, s32))func_02098324)(ctx, work, obj + 220, get_unit_board_pos(obj, 0), kind, 0, 6);
        i = max;
        if (pos_list_count(work) > 0) {
            do {
                item = func_020ef1e0(work, i); p[4] = item[0]; p[5] = item[1];
                hit = (u8 *)get_selected_unit((s32)(p + 4));
                if (hit != 0) {
                    type = *(u8 *)(*(u8 **)(*(u8 **)(hit + 352) + 8) + 92);
                    switch (type) { case 6: good = 1; break; default: good = 0; break; }
                    if (good) { p[16] = p[4]; p[17] = p[5]; }
                    else if (*(u16 *)(hit + 416) > max) { max = *(u16 *)(hit + 416); p[18] = p[4]; p[19] = p[5]; }
                }
                ++i;
            } while (i < pos_list_count(work));
        }
        if (max == 0) { p[18] = p[16]; p[19] = p[17]; }
        good = !same_unit_ref(p + 18, get_current_ref());
        if (good) {
            if (copy_coord) { tile = get_unit_board_pos((void *)get_selected_unit((s32)(p + 18)), 0); dest[4] = tile[4]; dest[5] = tile[5]; }
            else { out[0] = p[18]; out[1] = p[19]; }
            r = 1;
        } else if (copy_coord) { tile = get_unit_board_pos(obj, 0); dest[4] = tile[4]; dest[5] = tile[5]; r = 1; }
        break;
    case 6:
        ((void (*)(void *, void *, void *, void *, s32, s32, s32))func_02098324)(ctx, work, obj + 220, get_unit_board_pos(obj, max), kind, max, 20);
        i = max;
        if (pos_list_count(work) > 0) {
            do {
                item = func_020ef1e0(work, i); p[2] = item[0]; p[3] = item[1];
                hit = (u8 *)get_selected_unit((s32)(p + 2));
                if (hit != 0) {
                    type = *(u8 *)(*(u8 **)(*(u8 **)(hit + 352) + 8) + 92);
                    switch (type) { case 6: good = 1; break; default: good = 0; break; }
                    if (good) { p[16] = p[2]; p[17] = p[3]; }
                    else if (*(u16 *)(hit + 416) > max) { max = *(u16 *)(hit + 416); p[18] = p[2]; p[19] = p[3]; }
                }
                ++i;
            } while (i < pos_list_count(work));
        }
        if (max == 0) { p[18] = p[16]; p[19] = p[17]; }
        good = !same_unit_ref(p + 18, get_current_ref());
        if (good) {
            if (copy_coord) { tile = get_unit_board_pos((void *)get_selected_unit((s32)(p + 18)), 0); dest[4] = tile[4]; dest[5] = tile[5]; }
            else { out[0] = p[18]; out[1] = p[19]; }
            r = 1;
        } else if (copy_coord) { tile = get_unit_board_pos(obj, 0); dest[4] = tile[4]; dest[5] = tile[5]; r = 1; }
        break;
    case 7:
        ((void (*)(void *, void *, void *, void *, s32, s32, s32))func_02098324)(ctx, work, obj + 220, get_unit_board_pos(obj, 0), kind, 0, 6);
        i = max;
        if (pos_list_count(work) > 0) {
            do {
                item = func_020ef1e0(work, i); p[0] = item[0]; p[1] = item[1];
                hit = (u8 *)get_selected_unit((s32)(p + 0));
                if (hit != 0) {
                    type = *(u8 *)(*(u8 **)(*(u8 **)(hit + 352) + 8) + 92);
                    switch (type) { case 6: good = 1; break; default: good = 0; break; }
                    if (good) { p[16] = p[0]; p[17] = p[1]; }
                    else if (*(u16 *)(hit + 416) > max) { max = *(u16 *)(hit + 416); p[18] = p[0]; p[19] = p[1]; }
                }
                ++i;
            } while (i < pos_list_count(work));
        }
        if (max == 0) { p[18] = p[16]; p[19] = p[17]; }
        good = !same_unit_ref(p + 18, get_current_ref());
        if (good) {
            if (copy_coord) { tile = get_unit_board_pos((void *)get_selected_unit((s32)(p + 18)), 0); dest[4] = tile[4]; dest[5] = tile[5]; }
            else { out[0] = p[18]; out[1] = p[19]; }
            r = 1;
        } else if (copy_coord) { tile = get_unit_board_pos(obj, 0); dest[4] = tile[4]; dest[5] = tile[5]; r = 1; }
        break;
    }
    func_020ef144(work);
    return r;
}

/*
 * Fills posList with candidate board tiles around the selected unit. It derives a
 * direction-effect team reference (optionally rejecting refs already excluded),
 * queries the field manager for tiles matching queryPos/query and then removes every
 * tile whose occupying unit's category does not fit categoryFilter: 20 drops the
 * build-capable categories 7..19, any other value keeps only that category.
 * NOTE (same execution): no byte-identical twin exists for the whole routine;
 * world_view_construct_multiple_order shares the field query and the 7..19
 * category test. The team-ref vector helpers called here have exact twins
 * (array_item_ref_init/array_vector2u8_init, byte_vector_copy_ctor/array_vector2u8_copy_ctor,
 * array_team_ref_slot_00/s_list_dtor).
 */
void func_02098324(void *ctx, void *posList, void *unitRef, s32 boardPos, u8 kind, u8 filterTeams, s32 categoryFilter) {
    u8 *get_selected_unit_resource(void *);
    s32 sim_dir_effect_get(void *);
    void array_item_ref_init(void *, s32);
    void byte_vector_copy_ctor(void *, s32);
    void collect_player_item_refs(void *);
    s32 byte_vector_contains(void *, struct B1);
    void byte_vector_push_back(void *, struct B1);
    void array_team_ref_slot_00(void *);
    void copy_byte_board_pos(void *, s32);
    void field_query_collect_refs(void *, void *, u8, void *, void *);
    s32 pos_list_count(void *);
    void *pos_list_get_ref(void *, s32);
    void pos_list_erase_at(void *, s32);
    s32 get_selected_unit(s32);
    extern u8 g_entity_query_filter;
    struct {
        u8 query[8];
        u8 queryPos[8];
        u8 excludedRefs[24];
        u8 remainingRefs[24];
        u8 dirRefs[24];
    } s;
    s32 i, count, dirEffect, category, good;
    void *entry, *unit;
    *(struct B1 *)(s.query + 2) = *(struct B1 *)get_selected_unit_resource(unitRef);
    dirEffect = sim_dir_effect_get(s.query + 2);
    if (filterTeams) {
        array_item_ref_init(s.dirRefs, 1);
        array_item_ref_init(s.remainingRefs, 1);
        byte_vector_copy_ctor(s.excludedRefs, dirEffect + 76);
        collect_player_item_refs(s.dirRefs);
        i = 0;
        if (*(s32 *)(s.dirRefs + 8) > 0)
            do {
                entry = *(void **)(s.dirRefs + 4);
                s.query[1] = *((u8 *)entry + i);
                if (byte_vector_contains(s.excludedRefs, *(struct B1 *)(s.query + 1)) == 0) {
                    byte_vector_push_back(s.remainingRefs, *(struct B1 *)(s.query + 1));
                }
                i++;
            } while (i < *(s32 *)(s.dirRefs + 8));
        if (*(s32 *)(s.remainingRefs + 8) > 0)
            s.query[2] = **(u8 **)(s.remainingRefs + 4);
        array_team_ref_slot_00(s.excludedRefs);
        array_team_ref_slot_00(s.remainingRefs);
        array_team_ref_slot_00(s.dirRefs);
    }
    copy_byte_board_pos(s.queryPos, boardPos);
    s.query[0] = g_entity_query_filter;
    field_query_collect_refs(posList, s.queryPos, kind, s.query, s.query + 2);
    pos_list_count(posList);
    i = 0;
    if (pos_list_count(posList) > 0) {
        s32 filter = *(volatile s32 *)&categoryFilter;
        do {
            entry = pos_list_get_ref(posList, i);
            s.query[3] = *(u8 *)entry;
            s.query[4] = *((u8 *)entry + 1);
            unit = (void *)get_selected_unit((s32)(s.query + 3));
            if (unit) {
                if (filter == 20 || filter == *(u8 *)(*(u8 **)(*(u8 **)((u8 *)unit + 352) + 8) + 92)) {
                    if (filter == 20) {
                        category = *(u8 *)(*(u8 **)(*(u8 **)((u8 *)unit + 352) + 8) + 92);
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
                            good = 1;
                            break;
                        case 0:
                        case 1:
                        case 2:
                        case 3:
                        case 4:
                        case 5:
                        case 6:
                        default:
                            good = 0;
                            break;
                        }
                        if (good)
                            goto remove_item;
                    }
                } else {
                remove_item:
                    pos_list_erase_at(posList, i);
                    goto next_item;
                }
            }
            i++;
        next_item:;
        } while (i < pos_list_count(posList));
    }
}

/* Returns the highest score weight among the AI's candidate action-score
 * records whose kind equals `kind`, or 0 when none match. NOTE (same execution):
 * the growable-array scan shape is shared with user_job_has_unmet_effect_marker,
 * board_pos_registry_set_value and func_0209ec8c, but their field offsets and results differ,
 * so none of them is a byte-identical twin of this routine. */
u32 best_score_for_action_kind(void *ctx, void *scores, u32 kind) {
    u32 bestScore;
    s32 i;
    u8 *item;
    void *entryPtr;

    bestScore = 0;
    i = 0;
    if (*(volatile s32 *)((u8 *)scores + GROW_ARRAY_COUNT) > 0) {
        entryPtr = *(void **)((u8 *)scores + GROW_ARRAY_ITEMS);
        do {
            item = *(u8 **)entryPtr;
            if (item[ACTION_SCORE_KIND] == kind) {
                if (item[ACTION_SCORE_VALUE] > bestScore) {
                    bestScore = item[ACTION_SCORE_VALUE];
                }
            }
            i++;
            entryPtr = (u8 *)entryPtr + 4;
        } while (i < *(volatile s32 *)((u8 *)scores + GROW_ARRAY_COUNT));
    }
    return bestScore;
}

/* user_desired_spell_category vtable slot 0: no-op (reserved/unused hook); the
 * deleting destructor in slot 1 (user_desired_spell_category_deleting_dtor,
 * main_02096C4C.c) releases the object.
 * NOTE (same execution): user_job_attack_slot_04 and user_units_required_slot_00
 * (main_0208C938.c), user_job_attack_task_force_slot_04 (main_0208F47C.c),
 * user_job_base_slot_04, user_job_contract_build_slot_04, user_job_defend_slot_04,
 * user_job_repair_slot_04 and user_job_scout_slot_04 are identical empty bodies. */
void user_desired_spell_category_slot_00(void) {
}

void *unit_order_init(void *order, void *teamId, s32 orderId) {
    void *get_current_ref();
    void *user_squad_construct(void *, void *, s32);
    extern M2C_UNK g_unit_order_vtable;
    void *currentRef;

    /* Build a unit order from the shared squad layout: swap in the unit-order
     * vtable, cache the current query ref as the target tile and flag it as a
     * unit order. NOTE (same execution): user_background_widget_init and user_sliding_sprite_widget_init run the
     * same base-construct / override-vtable / return-object skeleton, differing
     * only in the base constructor, vtable and extra fields they set. */
    user_squad_construct(order, teamId, orderId);
    M2C_FIELD(order, M2C_UNK **, 0) = &g_unit_order_vtable;
    currentRef = get_current_ref();
    M2C_FIELD(order, u8 *, SQUAD_QUERY_POS_X) = (u8)M2C_FIELD(currentRef, u8 *, 0);
    M2C_FIELD(order, u8 *, SQUAD_QUERY_POS_Y) = (u8)M2C_FIELD(currentRef, u8 *, 1);
    M2C_FIELD(order, s32 *, UNIT_ORDER_KIND) = UNIT_ORDER_KIND_UNIT;
    return order;
}

/* Destroy vtable slot 00 for the user army squad: tear the squad down
 * (user_army_squad_teardown releases its current effect, queued commands and
 * entity refs, resets vtable), then return the squad pointer unchanged.
 * NOTE (same execution): same one-call clear-then-return-self body as
 * user_radio_button_widget_slot_00, selection_changed_event_slot_01,
 * timer1_irq_thunk, resource_detail_widget_clear_thunk and
 * widget_owner_reset_state_thunk; only the callee differs. Same teardown as
 * user_army_squad_slot_01 without the final effect_free. */
s32 user_army_squad_slot_00(s32 squad) {
    M2C_UNK user_army_squad_teardown();
    user_army_squad_teardown();
    return squad;
}

/* Destroy vtable slot 01 for the user army squad: tear the squad down (release its
 * current effect, queued commands and entity refs), free the squad allocation, then
 * return the now-freed squad pointer.
 * NOTE (same execution): user_army_squad_slot_00 runs the same teardown without the
 * free; user_units_tab_slot_01, user_score_tab_slot_01 and
 * user_pause_menu_top_screen_slot_01 run this identical teardown / effect_free /
 * return-self chain with their own teardown callees. */
s32 user_army_squad_slot_01(s32 squad) {
    M2C_UNK user_army_squad_teardown();
    M2C_UNK effect_free(s32);
    user_army_squad_teardown();
    effect_free(squad);
    return squad;
}

#pragma scheduling off
/* Return nonzero when every unit referenced by the squad's entity-ref pair_vec is
 * within SQUAD_COUNT board tiles (Manhattan distance) of the squad's resolved
 * action-target tile, or when there is no usable target/ref list; a ref that fails
 * to resolve flags the squad stale and is skipped. NOTE (same execution): no
 * byte-identical twin; the ref-list scan shares the selected-unit/board-pos/
 * Manhattan-distance skeleton with select_nearest_unit_capped. */
s32 squad_refs_within_action_range(void *squad) {
    s32 get_selected_unit(s32);
    void *get_unit_board_pos(void *, s32);
    s32 pick_action_target_pos_from_query(void *, void *);
    void vector2u8_init(void *);
    s32 abs_i32(s32);
    u8 targetPos[8];
    s32 deltaX;
    s32 allInRange;
    void *boardPos;
    s32 i;
    s32 unit;
    void *refs;
    u8 *target;

    if (M2C_FIELD(M2C_FIELD(squad, void **, SQUAD_ENTITY_REFS), s32 *, 8) <= 1) {
        return 1;
    }
    target = targetPos;
    vector2u8_init(target);
    if (pick_action_target_pos_from_query(squad, target) == 0) {
        return 1;
    }
    *(volatile s32 *)&allInRange = 1;
    i = 0;
    refs = M2C_FIELD(squad, void *volatile *, SQUAD_ENTITY_REFS);
    if (M2C_FIELD(refs, s32 *, 8) > 0) {
        do {
            unit = get_selected_unit((s32) * (s32 *)((u8 *)refs + 4) + i * 2);
            if (unit != 0) {
                boardPos = get_unit_board_pos((void *)unit, 0);
                *(volatile s32 *)&deltaX = abs_i32((s32)((u8 *)boardPos)[4] - target[4]);
                if ((u16)(deltaX + abs_i32((s32)((u8 *)boardPos)[5] - target[5])) > M2C_FIELD(squad, u8 *, SQUAD_COUNT)) {
                    allInRange = 0;
                    break;
                }
            } else {
                M2C_FIELD(squad, u8 *, SQUAD_STALE_REF_FLAG) = 1;
            }
            refs = M2C_FIELD(squad, void **, SQUAD_ENTITY_REFS);
            i++;
        } while (i < M2C_FIELD(refs, s32 *, 8));
    }
    return allInRange;
}
#pragma scheduling reset
/* Scan the squad's entity-ref pair_vec for a selectable ordinary (non-attack)
 * unit belonging to the squad's item colour; cache that unit's last-targeted
 * tile into the squad's query/target position and return 1. For any other
 * resolved unit, reset the cached target to the current reference and keep
 * looking. NOTE (same execution): no byte-identical twin; squad_copy_refreshed_ref_pos
 * and squad_refresh_special_tile_flag share the pair_vec scan / team-ref compare / cached-pos store
 * but differ in filter and return, and get_current_ref is a bare tail-call alias
 * of current_query_ref_pair_addr. */
s32 unit_cache_selected_target_pos(void *squad) {
    s32 get_selected_unit(s32);
    void *get_current_ref(void);
    s32 unit;
    void *currentRef;
    void *targetPos;
    s32 index;

    index = 0;
    if (M2C_FIELD(M2C_FIELD(squad, void **, SQUAD_ENTITY_REFS), s32 *, PAIR_VEC_COUNT) > 0) {
        do {
            unit = get_selected_unit((s32) * (s32 *)((u8 *)*(void **)((u8 *)squad + SQUAD_ENTITY_REFS) + PAIR_VEC_LIST) + index * 2);
            if ((unit != 0) && (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY) == SIM_ENT_UNIT_CAT_ORDINARY)) {
                if (M2C_FIELD(unit, u8 *, SIM_ENT_TEAM_REF) == M2C_FIELD(squad, u8 *, SQUAD_ITEM_COLOR)) {
                    targetPos = (u8 *)unit + SIM_ENT_TARGET_POS;
                    M2C_FIELD(squad, u8 *, SQUAD_QUERY_POS_X) = *(u8 *)targetPos;
                    M2C_FIELD(squad, u8 *, SQUAD_QUERY_POS_Y) = *((u8 *)targetPos + 1);
                    return 1;
                }
                currentRef = get_current_ref();
                M2C_FIELD(squad, u8 *, SQUAD_QUERY_POS_X) = (u8)M2C_FIELD(currentRef, u8 *, 0);
                M2C_FIELD(squad, u8 *, SQUAD_QUERY_POS_Y) = (u8)M2C_FIELD(currentRef, u8 *, 1);
            }
            index += 1;
        } while (index < M2C_FIELD(M2C_FIELD(squad, void **, SQUAD_ENTITY_REFS), s32 *, PAIR_VEC_COUNT));
    }
    return 0;
}

/* Copy the squad's queried board tile into outPos, first falling back to the current
 * reference tile when the selectable unit on that tile belongs to another team colour.
 * NOTE (same execution): squad_refresh_special_tile_flag shares the
 * get_selectable_unit_at_queried_pos / team-ref compare skeleton but scans the squad's
 * ref vector and tests a different flag; get_current_ref is a bare tail-call alias of
 * current_query_ref_pair_addr. */
void squad_copy_refreshed_ref_pos(void *outPos, void *squad) {
    void *get_selectable_unit_at_queried_pos(s32);
    void *unit;
    void *currentRef;

    unit = get_selectable_unit_at_queried_pos(squad + SQUAD_QUERY_POS_X);
    if ((unit != NULL) && (M2C_FIELD(unit, u8 *, SIM_ENT_TEAM_REF) != M2C_FIELD(squad, u8 *, SQUAD_ITEM_COLOR))) {
        currentRef = get_current_ref();
        M2C_FIELD(squad, u8 *, SQUAD_QUERY_POS_X) = (u8)M2C_FIELD(currentRef, u8 *, 0);
        M2C_FIELD(squad, u8 *, SQUAD_QUERY_POS_Y) = (u8)M2C_FIELD(currentRef, u8 *, 1);
    }
    M2C_FIELD(outPos, u8 *, 0) = (u8)M2C_FIELD(squad, u8 *, SQUAD_QUERY_POS_X);
    M2C_FIELD(outPos, u8 *, 1) = (u8)M2C_FIELD(squad, u8 *, SQUAD_QUERY_POS_Y);
}

/* If the squad's queried board tile holds a unit other than the current
 * reference and that unit has no attack command, refresh the item references
 * for the squad's colour, score the unit's candidate actions and apply the
 * winner from the queried tile, using the current ref's tile as the origin.
 * NOTE (same execution): get_other_team_state is a bare tail-call alias of
 * sim_dir_effect_get and get_current_ref a bare tail-call alias of
 * current_query_ref_pair_addr; each forwards its argument and jumps straight to the callee. */
void user_army_squad_act_on_queried_unit(u8 *squad) {
    s32 same_unit_ref(void *, void *);
    s32 get_selected_unit(s32);
    s32 unit_has_action_type(s32, s32);
    void get_other_team_state(void *);
    s32 get_action_select_effect(void);
    s32 unit_action_score_and_pick(s32, void *, void *, s32 *, void *, void *);
    void func_02097a08(s32, Vec2b, s32 *, void *, void *);
    extern u8 empty_action_desc[];
    u8 noTargetPos[8];
    s32 actionId;
    u8 originPos[4];
    u8 *currentRef;
    s32 targetUnit;
    s32 targetDiffers;
    if (same_unit_ref(squad + SQUAD_QUERY_POS_X, (void *)get_current_ref()) == 0)
        targetDiffers = 1;
    else
        targetDiffers = 0;
    if (targetDiffers) {
        currentRef = (u8 *)get_current_ref();
        originPos[0] = currentRef[0];
        originPos[1] = currentRef[1];
        copy_byte_board_pos(noTargetPos, (s32)empty_action_desc);
        actionId = SQUAD_ACTION_ID_INIT;
        targetUnit = get_selected_unit((s32)(squad + SQUAD_QUERY_POS_X));
        if (targetUnit && !unit_has_action_type(targetUnit, ATTACK_ACTION_TYPE)) {
            get_other_team_state(squad + SQUAD_ITEM_COLOR);
            if (unit_action_score_and_pick(get_action_select_effect(), squad + SQUAD_QUERY_POS_X, squad, &actionId, originPos, noTargetPos)) {
                s32 effect = get_action_select_effect();
                func_02097a08(effect, *(Vec2b *)(squad + SQUAD_QUERY_POS_X), &actionId, originPos, noTargetPos);
            }
        }
    }
}

#pragma thumb on
/* Constructor for a squad's AI unit-order tracker: chain to the base AI effect with
 * the squad, install the tracker vtable, clear +28 and override the base's +24 with 2.
 * NOTE (same execution): init_user_palette_button_widget follows the same call-base-init /
 * install-vtable / set-field skeleton for the user-button widget. */
void *ai_unit_order_tracker_init(void *tracker, s32 squad) {
    void *ai_effect_base_init(void *, s32);
    extern M2C_UNK g_ai_unit_order_tracker_vtable;
    ai_effect_base_init(tracker, squad);
    M2C_FIELD(tracker, M2C_UNK **, AI_UNIT_ORDER_TRACKER_VTABLE) = &g_ai_unit_order_tracker_vtable;
    M2C_FIELD(tracker, s32 *, AI_UNIT_ORDER_TRACKER_UNK_28) = 0;
    M2C_FIELD(tracker, s32 *, AI_EFFECT_UNK_24) = 2;
    return tracker;
}
void *ai_unit_order_tracker_slot_01(void *tracker) {
    void *ai_effect_base_slot_01(void *);
    void **array_s32_erase_at(void *, s32);
    extern M2C_UNK g_ai_unit_order_tracker_vtable;
    void *order;
    void *orderList;

    /* Destructor for the squad's AI unit-order tracker: install its vtable, drain the
     * child unit-order list at AI_UNIT_ORDER_TRACKER_LIST from the front, calling each
     * order's slot-1 destructor, destroy the list itself, clear the field and chain to
     * the base AI-effect destructor. NOTE (same execution): ai_effect_base_slot_01 and
     * user_job_action_base_destroy run the same erase-front / destroy-each / destroy-list skeleton;
     * the tracker differs only in the child list it drains and the base-destructor tail. */
    *(void **)tracker = &g_ai_unit_order_tracker_vtable;
    while (*(s32 *)((u8 *)*(void **)((u8 *)tracker + AI_UNIT_ORDER_TRACKER_LIST) + GROW_ARRAY_COUNT) > 0) {
        order = array_s32_erase_at(*(void **)((u8 *)tracker + AI_UNIT_ORDER_TRACKER_LIST), 0);
        if (order != NULL) {
            (*(void (**)(void *))(*(int *)order + 4))(order);
        }
    }
    orderList = *(void **)((u8 *)tracker + AI_UNIT_ORDER_TRACKER_LIST);
    if (orderList != NULL) {
        (*(void (**)(void *))(*(int *)orderList + 4))(orderList);
    }
    *(void **)((u8 *)tracker + AI_UNIT_ORDER_TRACKER_LIST) = NULL;
    ai_effect_base_slot_01(tracker);
    return tracker;
}

void ai_initial_unit_order_create(void *group) {
    void *effect_alloc(s32, void *, s32);
    void unit_order_bind_squad(void *, void *);
    void array_s32_push(void *, void *);
    extern M2C_UNK g_unit_order_pool;
    void *newOrder;
    void *order;

    /* Allocate a blank unit order for the AI controller's order tracker, initialise
     * it from the group's bound squad, bind that squad and append the order to the
     * group's order list. NOTE (same execution): user_army_squad_manager_create
     * runs the same effect_alloc -> guarded init -> array_s32_push skeleton, and
     * ai_effect_create_other_team_squad shares the bind / push tail; only the
     * allocation tag/line and the constructor differ. */
    newOrder = effect_alloc(UNIT_ORDER_SIZE, &g_unit_order_pool, AI_INITIAL_UNIT_ORDER_ALLOC_LINE);
    order = newOrder;
    if (newOrder != NULL) {
        order = ((void *(*)(void *, void *, s32))unit_order_init)(newOrder, *(void **)*(void **)((u8 *)group + ORDER_GROUP_SQUAD), 0);
    }
    unit_order_bind_squad(order, *(void **)((u8 *)group + ORDER_GROUP_SQUAD));
    array_s32_push(*(void **)((u8 *)group + ORDER_GROUP_ORDERS), order);
}
