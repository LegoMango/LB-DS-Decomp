/* 23 functions from 0x0209B5F4 to 0x0209C5E8 (main), found by ds-decomp. */
#include "common.h"
extern void *empty_action_desc;
void *get_selectable_unit_at_queried_pos(void *);
void *get_selected_unit(void *);
void *get_unit_board_pos(void *, s32);
void copy_byte_board_pos(void *, void *);
s32 rng_below(s32);
s32 has_distinct_parent_ref(void *);
s32 get_entity_at_queried_pos(void *);
void add_byte_board_pos(void *, void *, void *);
void scale_byte_board_pos(void *, void *, s32);
#pragma thumb on
s32 func_0209b97c(void *);
/* Set an action's category (ACTION_CATEGORY) from the active action types of
 * its queried units: collect each valid unit's type, prefer PRIORITY_ACTION_TYPE
 * when present (otherwise the first type), and map it to a category id. */
void action_pick_category_from_query(void *action) {
    void array_u8_init(void *, s32);
    void *get_selectable_unit_at_queried_pos(void *);
    s32 unit_has_action_type(void *, s32);
    void array_u8_push(void *, u8);
    s32 array_u8_index_of(void *, s32);
    void byte_vector_dtor(void *);
    u32 types[6];
    s32 i;
    void *unit;
    s32 tileOffset;
    void *query;
    s32 typeIndex;
    u8 pickedType;
    array_u8_init(types, 1);
    query = M2C_FIELD(action, void **, ACTION_QUERY_LIST);
    if (M2C_FIELD(query, s32 *, QUERY_LIST_COUNT) > 0) {
        for (i = 0, tileOffset = 0;; i++) {
            unit = get_selectable_unit_at_queried_pos((u8 *)M2C_FIELD(query, void **, QUERY_LIST_POS_ARRAY) + tileOffset);
            if (unit && unit_has_action_type(unit, 29)) {
                s32 queriedType = *(volatile s32 *)((u8 *)*(void *volatile *)((u8 *)unit + SIM_ENT_ACTION) + ACTION_TYPE);
                array_u8_push(types, (u8)queriedType);
            }
            query = M2C_FIELD(action, void **, ACTION_QUERY_LIST);
            tileOffset += 2;
            if (i + 1 >= M2C_FIELD(query, s32 *, QUERY_LIST_COUNT))
                break;
        }
        if ((s32)types[2] >= 1) {
            typeIndex = array_u8_index_of(types, PRIORITY_ACTION_TYPE);
            if (typeIndex > -1)
                pickedType = ((u8 *)types[1])[typeIndex];
            else
                pickedType = *(u8 *)types[1];
            switch (pickedType) {
            case 0:
                M2C_FIELD(action, s32 *, ACTION_CATEGORY) = 14;
                break;
            case 1:
                M2C_FIELD(action, s32 *, ACTION_CATEGORY) = 15;
                break;
            case 2:
                M2C_FIELD(action, s32 *, ACTION_CATEGORY) = 17;
                break;
            case 5:
                M2C_FIELD(action, s32 *, ACTION_CATEGORY) = 20;
                break;
            case 6:
                M2C_FIELD(action, s32 *, ACTION_CATEGORY) = 19;
                break;
            case 7:
                M2C_FIELD(action, s32 *, ACTION_CATEGORY) = 30;
                break;
            case 10:
                M2C_FIELD(action, s32 *, ACTION_CATEGORY) = 22;
                break;
            case 16:
                M2C_FIELD(action, s32 *, ACTION_CATEGORY) = 23;
                break;
            case 20:
                M2C_FIELD(action, s32 *, ACTION_CATEGORY) = 24;
                break;
            case 22:
                M2C_FIELD(action, s32 *, ACTION_CATEGORY) = 28;
                break;
            case 24:
                M2C_FIELD(action, s32 *, ACTION_CATEGORY) = 30;
                break;
            default:
                M2C_FIELD(action, s32 *, ACTION_CATEGORY) = 34;
                break;
            }
        }
    }
    byte_vector_dtor(types);
}

/* Same execution as the original: the only remaining difference is the
   register pair used by the byte store to arg0+77 (original: base r1,
   value r0; ours: base r0, value r1). Instruction sequence, control flow,
   calls and all memory effects are identical. */
s32 func_0209b6f4(void *arg0) {
    s32 func_0205a198(void);
    volatile s32 sp4 = 0;
    volatile s32 sp0 = 0;
    s32 temp_r6, var_r4, var_r5;
    /* Same execution as the original: count/limit checks, unit queries and the
       action-state gate are identical, including the byte store to +77 and
       the final failed-flag return. */
    if ((s32)M2C_FIELD(M2C_FIELD(arg0,void**,32),s32*,8)<1) {
        sp4=1;
        M2C_FIELD(arg0,s8*,77)=sp4;
    }
    var_r4=0;
    if(sp4==0 && (s32)M2C_FIELD(M2C_FIELD(arg0,void**,32),s32*,8)>0) {
        var_r5=0;
loop_5:
        temp_r6=(s32)func_02087308((u8*)M2C_FIELD(M2C_FIELD(arg0,void**,32),void**,4)+var_r5);
        var_r5+=2; var_r4++;
        if(temp_r6 && func_0205a198()==0) sp0=1;
        else if(temp_r6 && var_r4<(s32)M2C_FIELD(M2C_FIELD(arg0,void**,32),void**,4+4)) goto loop_5;
        if(sp0==0) sp4=1;
    }
    if(sp4) {
        if(M2C_FIELD(arg0,s32*,16)!=1) M2C_FIELD(arg0,s32*,68)=34;
        else sp4=0;
    }
    return sp4;
}

#pragma thumb on
/* Same execution as the original. The logic, calls and types are exact; the
 * residual diff is only MWCC DS/2.0/sp2p2 volatile-stack-slot ordering and the
 * register/literal scheduling that follows from it (the original allocates the
 * volatile locals low-to-high with the saved pointer at the top). */
s32 func_0209b97c(void *arg0) {
    s32 func_02087404(void *, void *);
    s32 func_0211acdc(s32);
    volatile s32 skip;
    volatile s32 flag;
    volatile u32 best;
    volatile s32 result;
    volatile s32 saved_dx;
    volatile u8 *saved;
    volatile u8 coord[12];
    s32 i;
    s32 score;
    void *entry;
    u8 *p;
    u8 *q;
    best = 65535;
    result = 0;
    coord[0] = *(u8 *)((u8 *)arg0 + 52);
    coord[1] = *(u8 *)((u8 *)arg0 + 53);
    if (func_0209c524(arg0) != 0) {
        i = 0;
        if (*(s32 *)(*(void **)((u8 *)arg0 + 32) + 8) > 0) {
            skip = 0;
            do {
                entry = func_02087308((u8 *)*(void **)(*(void **)((u8 *)arg0 + 32) + 4) + i * 2);
                if (entry == 0 || (func_0205b814(entry) != 0 &&
                        func_0208727c((u8 *)entry + 276) == 0)) {
                    *(u8 *)((u8 *)arg0 + 77) = 1;
                } else {
                    p = *(u8 **)(*(void **)((u8 *)entry + 224) + 4);
                    if (*(u8 *)(p + 26) != 0 && *(u8 *)(p + 24) == 0)
                        flag = 1;
                    if (flag != 0 && (*(u8 *)(p + 26) == 0 || *(u8 *)(p + 24) != 0))
                        skip = 1;
                    func_020f2bd4(coord + 4, func_0205be04(entry, 1));
                    q = (u8 *)func_0209c524(arg0) + 28;
                    saved_dx = func_0211acdc(coord[8] - q[4]);
                    score = (u16)(saved_dx + func_0211acdc(coord[9] - q[5]));
                    if (skip == 0 && i < *(s32 *)(*(void **)((u8 *)arg0 + 32) + 8) && score < best) {
                        best = score;
                        q = *(u8 **)(*(void **)((u8 *)arg0 + 32) + 4);
                        *(u8 *)((u8 *)arg0 + 52) = *(u8 *)(q + i * 2);
                        *(u8 *)((u8 *)arg0 + 53) = *(u8 *)(q + i * 2 + 1);
                        saved = (u8 *)arg0 + 52;
                        if ((func_02087404(coord, saved) == 0 ? 1 : 0) != 0)
                            result = 1;
                    }
                }
                i++;
            } while (i < *(s32 *)(*(void **)((u8 *)arg0 + 32) + 8));
        }
    }
    return result;
}
/* Pick an action's target board tile from its queried-unit list. With more than
 * three tiles two randomly chosen, valid units are averaged; with one to three
 * the first unit's tile is used. Invalid units flag the action and leave the
 * default tile in place. avgPos[20]/[21] intentionally alias the resultPos stack
 * slot (the original reuses that base for the output load); keep them as-is.
 * find_similar reports no function with this same execution. */
s32 pick_action_target_pos_from_query(void *action, u8 *outPos) {
    u8 resultPos[8], sumPos[8], avgPos[8];
    s32 count;
    void *firstUnit, *secondUnit, *firstPos, *secondPos;
    s32 invalid;
    s32 secondIndex;
    u8 *tileArray;
    count = *(s32 *)(*(u8 **)((u8 *)action + ACTION_QUERY_LIST) + QUERY_LIST_COUNT);
    if (count == 0)
        return 0;
    copy_byte_board_pos(resultPos, &empty_action_desc);
    invalid = 0;
    if (count > 3) {
        firstUnit = get_selectable_unit_at_queried_pos(*(u8 **)(*(u8 **)((u8 *)action + ACTION_QUERY_LIST) + QUERY_LIST_POS_ARRAY) + 2 * rng_below(3));
        secondIndex = rng_below(count - 3) + 2;
        tileArray = *(u8 **)(*(u8 **)((u8 *)action + ACTION_QUERY_LIST) + QUERY_LIST_POS_ARRAY);
        secondUnit = get_selectable_unit_at_queried_pos((u16 *)tileArray + secondIndex);
        if (firstUnit == NULL || (has_distinct_parent_ref(firstUnit) != 0 && get_selected_unit((u8 *)firstUnit + SIM_ENT_QUERY_TILE_X) == NULL))
            invalid = 1;
        if (secondUnit == NULL || (has_distinct_parent_ref(secondUnit) != 0 && get_selected_unit((u8 *)secondUnit + SIM_ENT_QUERY_TILE_X) == NULL))
            invalid = 1;
        if (invalid != 0 || firstUnit == NULL)
            goto flag_first;
        if (secondUnit != NULL) {
            firstPos = get_unit_board_pos(firstUnit, 1);
            secondPos = get_unit_board_pos(secondUnit, 1);
            add_byte_board_pos(sumPos, firstPos, secondPos);
            scale_byte_board_pos(avgPos, sumPos, 2);
            resultPos[BOARD_POS_TILE_X] = avgPos[BOARD_POS_TILE_X];
            resultPos[BOARD_POS_TILE_Y] = avgPos[BOARD_POS_TILE_Y];
        } else {
            *((u8 *)action + ACTION_TARGET_FAILED) = 1;
        }
        goto done_many;
    flag_first:
        *((u8 *)action + ACTION_TARGET_FAILED) = 1;
    done_many:;
    } else if (count > 0) {
        secondUnit = get_selectable_unit_at_queried_pos(*(void **)(*(u8 **)((u8 *)action + ACTION_QUERY_LIST) + QUERY_LIST_POS_ARRAY));
        if (secondUnit == NULL || (has_distinct_parent_ref(secondUnit) != 0 && get_entity_at_queried_pos((u8 *)secondUnit + SIM_ENT_QUERY_TILE_X) == 0)) {
            *((u8 *)action + ACTION_TARGET_FAILED) = 1;
        } else if (secondUnit != NULL) {
            firstPos = get_unit_board_pos(secondUnit, 1);
            resultPos[BOARD_POS_TILE_X] = *((u8 *)firstPos + BOARD_POS_TILE_X);
            resultPos[BOARD_POS_TILE_Y] = *((u8 *)firstPos + BOARD_POS_TILE_Y);
        } else {
            *((u8 *)action + ACTION_TARGET_FAILED) = 1;
        }
    }
    if (resultPos[BOARD_POS_TILE_X] != ((u8 *)&empty_action_desc)[BOARD_POS_TILE_X] || resultPos[BOARD_POS_TILE_Y] != ((u8 *)&empty_action_desc)[BOARD_POS_TILE_Y]) {
        outPos[BOARD_POS_TILE_X] = avgPos[20];
        outPos[BOARD_POS_TILE_Y] = avgPos[21];
    }
    return resultPos[BOARD_POS_TILE_X] != ((u8 *)&empty_action_desc)[BOARD_POS_TILE_X] || resultPos[BOARD_POS_TILE_Y] != ((u8 *)&empty_action_desc)[BOARD_POS_TILE_Y];
}

#pragma thumb on
/* Pick an action's target board tile from the unit on its query tile: use that
 * unit's board position when it is valid, otherwise retarget the action to the
 * nearest queried unit (func_0209b97c) and retry, or fall back to averaging the
 * query list. No byte-identical twin of this routine is known. */
void action_pick_target_pos_from_queried_unit(void *outPos, void *action) {
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    u8 scratchPos[8];
    void *unit;
    s32 useQueriedUnit;
    u8 *boardPos;
    copy_byte_board_pos(outPos, &empty_action_desc);
    unit = 0;
    if (same_unit_ref((u8 *)action + ACTION_QUERY_TILE_X, get_current_ref()) == 0)
        useQueriedUnit = 1;
    else
        useQueriedUnit = 0;
    if (useQueriedUnit)
        unit = get_selectable_unit_at_queried_pos((u8 *)action + ACTION_QUERY_TILE_X);
    if (unit == 0 || (has_distinct_parent_ref(unit) != 0 && get_selected_unit((u8 *)unit + SIM_ENT_QUERY_TILE_X) == 0)) {
        if (func_0209b97c(action)) {
            action_pick_target_pos_from_queried_unit(scratchPos, action);
            ((u8 *)outPos)[BOARD_POS_TILE_X] = scratchPos[BOARD_POS_TILE_X];
            ((u8 *)outPos)[BOARD_POS_TILE_Y] = scratchPos[BOARD_POS_TILE_Y];
            return;
        }
        pick_action_target_pos_from_query(action, outPos);
        return;
    }
    if (unit != 0) {
        boardPos = get_unit_board_pos(unit, 1);
        ((u8 *)outPos)[BOARD_POS_TILE_X] = boardPos[BOARD_POS_TILE_X];
        ((u8 *)outPos)[BOARD_POS_TILE_Y] = boardPos[BOARD_POS_TILE_Y];
    }
}
#pragma thumb off

void unit_update_target_tracking(void *, s32);

struct Pair {
    u8 x;
    u8 y;
};

#pragma thumb on
/* Append a 16-byte required-units action entry to a unit order's action list,
 * carrying a route entry's id and kind. NOTE (same execution): the vtable /
 * parent / tail-flag / flags init tail is the same one used by the user-job
 * REQ_UNITS_FX marker constructors (user_job_attack_action_init and siblings). */
void unit_order_add_action(void *order, s32 entryId, s8 entryKind) {
    void *effect_alloc(s32, void *, s32);
    void array_s32_push(s32, void *);
    extern void *g_unit_order_action_alloc_tag;
    extern void *g_required_units_fx_vtable;
    extern void *g_list_item_vtable;
    u8 *action = (u8 *)effect_alloc(16, &g_unit_order_action_alloc_tag, UNIT_ORDER_ACTION_ALLOC_LINE);
    if (action != NULL) {
        *(void **)action = &g_list_item_vtable;
        *(s32 *)(action + REQ_UNITS_FX_PARENT) = 0;
        *(void **)action = &g_required_units_fx_vtable;
        action[REQ_UNITS_FX_TAIL_FLAG] = 0;
        *(s32 *)(action + REQ_UNITS_FX_KIND) = entryId;
        action[REQ_UNITS_FX_FLAG_A] = entryKind;
        action[REQ_UNITS_FX_FLAG_B] = 0;
    }
    array_s32_push(*(s32 *)((u8 *)order + UNIT_ORDER_ACTION_LIST), action);
}

#pragma thumb on
s32 func_0208fdf4(void *);
s32 action_has_valid_target();
s32 count_query_units_in_category(void *, s32);
/* Same execution as target; only remaining diff is prologue store scheduling: the target spills
 * arg2 with str r2,[sp,0] before initializing var_4, MWCC emits that store after the count load. */
#pragma scheduling off
s32 func_0209baf0(void *arg0, register s32 arg1, s32 arg2) {
    s32 i;
    s32 var_4 = 0;
    if ((*((s32 *) ((*((u8 **) (((u8 *) arg0) + 36))) + 8))) < 1) {
        void *sub = *((void **) (((u8 *) arg0) + 56));
        if (sub != NULL) {
            if ((*((s32 *) (((u8 *) sub) + 24))) == 0) {
                if (func_0208fdf4(sub) == 0) {
                    var_4 = 1;
                } else if ((*((u32 *) (((u8 *) arg0) + 88))) <= (*((u32 *) (((u8 *) arg0) + 24)))) {
                    var_4 = 1;
                } else {
                    var_4 = 0;
                }
            }
        } else if ((*((s32 *) (((u8 *) arg0) + 16))) == 2 && (action_has_valid_target(arg0) != 0)) {
            var_4 = 1;
        } else {
            var_4 = 0;
        }
    } else {
        for (i = 0; i < (*((s32 *) ((*((u8 **) (((u8 *) arg0) + 36))) + 8))); i++) {
            void *elem = (*((void ***) ((*((u8 **) (((u8 *) arg0) + 36))) + 4)))[i];
            if ((*((s32 *) (((u8 *) elem) + 8))) == arg1) {
                if (count_query_units_in_category(arg0, arg1) < (*((u8 *) (((u8 *) elem) + 12)))) {
                    return 1;
                }
            } else if ((*((u8 *) (((u8 *) elem) + 14))) != 0 && (arg2 != 0)) {
                return 1;
            }
        }
    }
    return var_4;
}
/* Counts the selectable units on an action's queried tiles whose category matches.
 * Each tile pair is resolved with get_selectable_unit_at_queried_pos and the unit's
 * SIM_ENT_UNIT_CATEGORY byte (+352 -> +8 -> +92) is compared with the requested
 * category; callers check the result against a per-category requirement.
 * NOTE (same execution): the queried-tile category counter (count_selected_units_in_category) and
 * func_0209cf68 run the same pair_vec / category-byte loop; this variant reads its
 * list from the action and accepts only selectable units. */
s32 count_query_units_in_category(void *action, s32 category) {
    void *get_selectable_unit_at_queried_pos(void *);
    u8 queryPos[2];
    s32 wantedCategory;
    s32 index;
    s32 tileOffset;
    s32 matches;
    void *entry;
    void *posPtr;

    wantedCategory = category;
    matches = 0;
    index = matches;
    if ((s32)M2C_FIELD(M2C_FIELD(action, void **, ACTION_QUERY_LIST), s32 *, QUERY_LIST_COUNT) > 0) {
        register tileOffset = matches;
        do {
            entry = M2C_FIELD(M2C_FIELD(action, void **, ACTION_QUERY_LIST), void **, QUERY_LIST_POS_ARRAY);
            queryPos[0] = *(u8 *)(entry + tileOffset);
            posPtr = entry + tileOffset;
            queryPos[1] = *(u8 *)(posPtr + 1);
            entry = get_selectable_unit_at_queried_pos(queryPos);
            if ((entry != NULL) && (wantedCategory == M2C_FIELD(M2C_FIELD(M2C_FIELD(entry, void **, SIM_ENT_UNIT_INFO), void **, 8), u8 *, SIM_ENT_UNIT_CATEGORY))) {
                matches += 1;
            }
            tileOffset += 2;
            index += 1;
        } while (index < (s32)M2C_FIELD(M2C_FIELD(action, void **, ACTION_QUERY_LIST), s32 *, QUERY_LIST_COUNT));
    }
    return matches;
}

#pragma thumb on
void *get_selectable_unit_at_queried_pos(void *);
s32 unit_has_action_type(void *, s32);
/* Count the action's queried units whose active action type maps to `category`.
 * Units with no action, or with an action type outside the mapping, are skipped.
 * NOTE (same execution): the action-type-to-category switch below is byte-for-byte
 * the same mapping used by action_pick_category_from_query when it picks an action's
 * category; no other function with this execution is known. */
u8 action_count_units_in_category(void *action, s32 category) {
    u8 count = 0;
    void *query = *(void **)((u8 *)action + ACTION_QUERY_LIST);
    s32 queryCount = *(s32 *)((u8 *)query + QUERY_LIST_COUNT);
    s32 index;
    s32 tileOffset;

    if (queryCount > 0) {
        index = 0;
        tileOffset = 0;
        do {
            void *unit = get_selectable_unit_at_queried_pos(*(u8 **)((u8 *)query + QUERY_LIST_POS_ARRAY) + tileOffset);
            if (unit != NULL && unit_has_action_type(unit, ACTION_TYPE_ANY) != 0) {
                s32 actionType = *(s32 *)(*(u8 **)((u8 *)unit + SIM_ENT_ACTION) + ACTION_TYPE);
                s32 mappedCategory;
                switch (actionType) {
                case 0:
                    mappedCategory = 14;
                    break;
                case 1:
                    mappedCategory = 15;
                    break;
                case 2:
                    mappedCategory = 17;
                    break;
                case 5:
                    mappedCategory = 20;
                    break;
                case 6:
                    mappedCategory = 19;
                    break;
                case 7:
                    mappedCategory = 30;
                    break;
                case 10:
                    mappedCategory = 22;
                    break;
                case 16:
                    mappedCategory = 23;
                    break;
                case 20:
                    mappedCategory = 24;
                    break;
                case 22:
                    mappedCategory = 28;
                    break;
                case 24:
                    mappedCategory = 30;
                    break;
                default:
                    mappedCategory = 34;
                    break;
                }
                if (mappedCategory == category) {
                    count++;
                }
            }
            index++;
            query = *(void **)((u8 *)action + ACTION_QUERY_LIST);
            tileOffset += 2;
        } while (index < *(s32 *)((u8 *)query + QUERY_LIST_COUNT));
    }
    return count;
}

#pragma thumb on
extern void *g_default_pos_pair;
void *get_other_team_state(void *);
void *get_selected_unit(void *);
void pair_vec_init(void *, s32);
void pair_vec_push(void *, struct Pair);
void *get_unit_board_pos(void *, s32);
void copy_byte_board_pos(void *, void *);
s32 occ_grid_nearest_ground_type_matcher(void *, s32, s32, void *);
void *sim_team_get_id(void *);
void func_02005600(void *, void *, void *);
void query_enqueue_pending_effect(void);
void array_entity_ref_slot_00(void *);
#pragma scheduling off
s32 func_0209bcb8(void *arg0) {
    /* Same execution as the target: inspect each queried tile, and for a unit on
       nearby matching ground enqueue its pending effect; report whether one
       was queued. */
    u32 sp1c[6]; u32 sp14[2];
    volatile u32 pairword; void *volatile obj; volatile s32 ret = 0; void *volatile temp4; volatile s32 i;
    void *r6 = *(void **)((u8 *)arg0 + 32); s32 offset;
    void *found; s32 cnt, nexti;
    temp4 = get_other_team_state((u8 *)arg0 + 60);
    i = 0;
    if (*(s32 *)((u8 *)r6 + 8) > 0) {
        offset = i;
        do {
            u8 *items = *(u8 **)((u8 *)r6 + 4);
            ((u8 *)&pairword)[0] = items[offset]; ((u8 *)&pairword)[1] = items[offset + 1];
            found = get_selected_unit((u8 *)&pairword);
            obj = found;
            if (found != NULL) {
                pair_vec_init(sp1c, 1);
                pair_vec_push(sp1c, *(struct Pair *)&pairword);
                copy_byte_board_pos(sp14, get_unit_board_pos(obj, 0));
                if (occ_grid_nearest_ground_type_matcher(sp14, 1, 2, &g_default_pos_pair) != 0) {
                    func_02005600(sim_team_get_id(temp4), sp1c, sp14);
                    query_enqueue_pending_effect(); ret = 1;
                }
                array_entity_ref_slot_00(sp1c);
            }
            cnt = *(volatile s32 *)((u8 *)r6 + 8);
            nexti = i + 1;
            i = nexti;
            offset += 2;
        } while (nexti < cnt);
    }
    return ret;
}
/* Sum the per-unit target value over a unit order's query list and cache the total.
 * For each packed 2-byte board position in the pair_vec at UNIT_GRID_OFF, the selected
 * unit is resolved; its UNIT_INFO_VALUE_BYTE is accumulated, and a missing unit sets
 * UNIT_QUERY_STALE_REF_FLAG. The sum is written to UNIT_RANGE_OFF and returned.
 * NOTE (same execution): no byte-identical twin; the packed-position walk is shared
 * with func_0209bba0, which instead counts units of a matching category, but the value
 * sum, missing-unit flag and cached total are unique to this function. */
s32 unit_refresh_target_value(void *unit) {
    u8 pos[2];
    s32 byteOffset;
    s32 total;
    register s32 index;
    void *ptr;
    void *entry;
    s32 count;

    count = M2C_FIELD(M2C_FIELD(unit, void **, UNIT_GRID_OFF), s32 *, POS_LIST_COUNT);
    total = 0;
    index = 0;
    if (0 < count) {
        byteOffset = 0;
        do {
            ptr = M2C_FIELD(M2C_FIELD(unit, void **, UNIT_GRID_OFF), void **, POS_LIST_ENTRIES);
            pos[0] = *(u8 *)((u8 *)ptr + byteOffset);
            entry = (u8 *)ptr + byteOffset;
            pos[1] = *(u8 *)((u8 *)entry + 1);
            ptr = get_selected_unit(pos);
            if (ptr != NULL) {
                total += *(u8 *)(*(u8 **)(*(u8 **)((u8 *)ptr + SIM_ENT_UNIT_INFO) + SIM_ENT_UNIT_INFO_DETAIL) + UNIT_INFO_VALUE_BYTE);
            } else {
                *((u8 *)unit + UNIT_QUERY_STALE_REF_FLAG) = 1;
            }
            byteOffset += 2;
            ++index;
        } while (index < (s32)M2C_FIELD(M2C_FIELD(unit, void **, UNIT_GRID_OFF), s32 *, POS_LIST_COUNT));
    }
    M2C_FIELD(unit, s32 *, UNIT_RANGE_OFF) = total;
    return total;
}

#pragma thumb on
s32 user_job_action_write_target_pos(void *, void *);
extern void *empty_action_desc;
/* Resolve an action's effective target tile into outPos (+4/+5): use the job
 * descriptor's explicit target when present, otherwise fall back to the board tile
 * of the unit returned by resolve_unit_target. Returns whether a tile was written.
 * NOTE (same execution): user_job_action_write_target_pos and
 * user_job_action_resolve_target_tile use the same resolve-unit fallback; this
 * function reads its target from the job descriptor at +56 instead of +44/+45. */
s32 action_resolve_target_tile(void *action, void *outPos) {
    u8 targetPos[8];
    void *targetUnit;

    copy_byte_board_pos(targetPos, &empty_action_desc);
    if (*(void **)((u8 *)action + 56) != NULL && user_job_action_write_target_pos(*(void **)((u8 *)action + 56), targetPos) != 0) {
        *(u8 *)((u8 *)outPos + BOARD_POS_TILE_X) = targetPos[BOARD_POS_TILE_X];
        *(u8 *)((u8 *)outPos + BOARD_POS_TILE_Y) = targetPos[BOARD_POS_TILE_Y];
        return 1;
    }
    targetUnit = (void *)resolve_unit_target(action);
    if (targetUnit != NULL) {
        *(u8 *)((u8 *)outPos + BOARD_POS_TILE_X) = *(u8 *)((u8 *)targetUnit + UJ_RESOLVED_UNIT_X);
        *(u8 *)((u8 *)outPos + BOARD_POS_TILE_Y) = *(u8 *)((u8 *)targetUnit + UJ_RESOLVED_UNIT_Y);
        return 1;
    }
    return 0;
}

s32 func_0209be0c(void *arg0, M2C_UNK *arg1)
{
  void *get_current_ref(void);
  s32 same_unit_ref(void *, void *);
  void get_query_state(void);
  void select_nearest_unit_capped(void *, void *, void *, s32, s32);
  void entity_build_sprite_ref(void *, void *);
  s32 pos_signatures_match_thunk(void *, void *);
  void pair_vec_init(void *, s32);
  void pair_vec_push(void *, struct Pair);
  void array_entity_ref_slot_00(void *);
  void *make_move_order(void *, void *, void *, void *);
  void submit_command(void *, void *, s32, s32);
  void *get_selected_unit(void *);
  extern u32 data_0214b8f4;
  extern u32 data_0214b8f8;
  u8 msg1[24];
  u8 msg2[24];
  u8 pos[8];
  u8 current[8];
  u8 copy[8];
  u8 *new_var;
  u8 p1[8];
  u8 p2[8];
  u8 initial[8];
  u8 p3[8];
  u8 p4[8];
  u8 out[8];
  void *unit;
  void *info;
  void *target;
  void *conf;
  void *outer;
  s32 flag;
  s32 f1;
  s32 f2;
  s32 f3;
  struct Pair pair;
  s32 range;
  range = 35;
  unit = get_selected_unit(arg1);
  if (!unit)
  {
    goto failure;
  }
  info = *((void **) (((s8 *) (*((void **) (((s8 *) unit) + 352)))) + 8));
  switch (*((u8 *) (((s8 *) info) + 92)))
  {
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
      flag = 1;
      break;
    default:
      flag = 0;
      break;
  }
  if (flag)
  {
    return 0;
  }
  if ((*((u16 *) (((s8 *) unit) + 416))) >= ((*((u16 *) (((s8 *) info) + 98))) - 20))
  {
    return 0;
  }
  copy_byte_board_pos(pos, &empty_action_desc);
  target = get_current_ref();
  out[4] = ((u8 *) target)[0];
  out[5] = ((u8 *) target)[1];
  switch (*((u8 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (((s8 *) unit) + 352)))) + 8)))) + 92)))
  {
    case 0:
      get_query_state();
      copy_byte_board_pos(copy, get_unit_board_pos(unit, 0));
      select_nearest_unit_capped(out + 2, *((void **) (((s8 *) (*((void **) (((s8 *) arg0) + 64)))) + 68)), copy, 35, 7);
      out[4] = out[2];
      out[5] = out[3];
      flag = same_unit_ref(out + 4, get_current_ref()) == 0;
      if (flag)
    {
      target = get_selected_unit(out + 4);
      flag = 0;
      if (target)
      {
        entity_build_sprite_ref(p1, unit);
        entity_build_sprite_ref(p2, target);
        if (pos_signatures_match_thunk(p2, p1))
        {
          flag = 1;
        }
      }
      if (flag)
      {
        target = get_unit_board_pos(target, 0);
        pos[4] = ((u8 *) target)[4];
        pos[5] = ((u8 *) target)[5];
      }
    }
      break;
    case 5:
    case 6:
      f1 = 0;
      f2 = 0;
      f3 = 0;
      outer = *((void **) ((s8 *) unit + 224));
      conf = *((void **) ((s8 *) outer + 4));
      if ((!(*((u8 *) (((s8 *) conf) + 22)))) && (!(*((u8 *) (((s8 *) conf) + 23)))))
    {
      f1 = 1;
    }
      if (f1 && (*((u8 *) (((s8 *) conf) + 24))))
    {
      f2 = 1;
    }
      if (f2 && (*((u8 *) (((s8 *) conf) + 26))))
    {
      f3 = 1;
    }
      new_var = (u8 *) ((s8 *) *((void **) ((s8 *) outer + 4)) + 27);
      if (f3)
    {
      range = 14;
    }
      else
        if (*new_var)
    {
      range = 70;
    }
    default:
      copy_byte_board_pos(initial, get_unit_board_pos(unit, 0));
      select_nearest_unit_capped(out, *((void **) (((s8 *) (*((void **) (((s8 *) arg0) + 64)))) + 68)), initial, range, 0);
      out[4] = out[0];
      out[5] = out[1];
      flag = same_unit_ref(out + 4, get_current_ref()) == 0;
      if (flag)
    {
      target = get_selected_unit(out + 4);
      info = *((void **) (((s8 *) (*((void **) (((s8 *) target) + 352)))) + 8));
      if ((*((u16 *) (((s8 *) target) + 416))) > ((*((u16 *) (((s8 *) info) + 98))) / 2))
      {
        flag = 0;
        if (target)
        {
          s32 good = 1;
          conf = *((void **) (((s8 *) (*((void **) (((s8 *) unit) + 224)))) + 4));
          if (!(*((u8 *) (((s8 *) conf) + 27))))
          {
            entity_build_sprite_ref(p3, unit);
            entity_build_sprite_ref(p4, target);
            if (!pos_signatures_match_thunk(p4, p3))
            {
              good = 0;
            }
          }
          if (good)
          {
            f1 = 1;
            flag = 1;
          }
        }
        if (flag)
        {
          target = get_unit_board_pos(target, 0);
          pos[4] = ((u8 *) target)[4];
          pos[5] = ((u8 *) target)[5];
          copy_byte_board_pos(current, get_unit_board_pos(unit, 0));
          if ((current[4] != ((u8 *) (&empty_action_desc))[4]) || (current[5] != ((u8 *) (&empty_action_desc))[5]))
          {
            pair_vec_init(msg1, 1);
            pair = *((struct Pair *) (out + 4));
            pair_vec_push(msg1, pair);
            submit_command(arg0, make_move_order(*((void **) (((s8 *) arg0) + 40)), msg1, current, &data_0214b8f4), 0, 20);
            array_entity_ref_slot_00(msg1);
          }
        }
      }
    }
  }
  if ((pos[4] != ((u8 *) (&empty_action_desc))[4]) || (pos[5] != ((u8 *) (&empty_action_desc))[5]))
  {
    pair_vec_init(msg2, 1);
    pair = *((struct Pair *) arg1);
    pair_vec_push(msg2, pair);
    submit_command(arg0, make_move_order(*((void **) (((s8 *) arg0) + 40)), msg2, pos, &data_0214b8f8), 0, 20);
    array_entity_ref_slot_00(msg2);
  }
  return 1;
  failure:
  return 0;
}

#pragma thumb on
/* Pick a target board position for the current job/action. When the job's
 * signature flag (+92) is set, test the two candidate tiles at +108 and
 * +116 against the selected unit's position signature; otherwise (or when
 * neither matches) fall back to the job's target descriptor (+56), the
 * resolved target ref, or the unit's own tile. Writes x/y into outPos+4/+5.
 * The candidate-signature check repeats the sequence inlined in
 * sim_scatter_move_entity_command (main_0209C5E8.c). */
s32 pick_action_target_pos(void *action, u32 queryPos, u8 *outPos) {
    void vector2u8_init(void *);
    void entity_build_sprite_ref(void *, void *);
    void make_tile_pos_signature(void *, void *, void *);
    s32 pos_signatures_match(void *, void *);
    s32 user_job_action_write_target_pos(void *, void *);
    extern void *data_02154fac;
    u8 resultPos[8], resultCopy[8], cand1Pos[8], cand2Pos[8], unitSig1[8], tileSig1[8], unitSig2[8], tileSig2[8];
    void *unit, *ref;
    s32 matched, cand1Valid, valid;
    u8 emptyX;

    copy_byte_board_pos(resultPos, &empty_action_desc);
    copy_byte_board_pos(resultCopy, resultPos);
    matched = 0;
    unit = get_selected_unit(&queryPos);
    if (!unit)
        return 0;

    if (((u8 *)action)[92]) {
        vector2u8_init(cand1Pos);
        vector2u8_init(cand2Pos);
        cand1Valid = 0;
        emptyX = ((u8 *)&empty_action_desc)[4];
        if (((u8 *)action)[108] == emptyX && ((u8 *)action)[109] == ((u8 *)&empty_action_desc)[5])
            cand1Valid = 1;
        if (!cand1Valid) {
            cand1Pos[4] = ((volatile u8 *)action)[108];
            cand1Pos[5] = ((u8 *)action)[109];
            goto ok1;
        }
        valid = 0;
        goto test1;
    ok1:
        valid = 1;
    test1:
        if (valid) {
            if (((u8 *)action)[116] != emptyX || ((u8 *)action)[117] != ((u8 *)&empty_action_desc)[5]) {
                cand2Pos[4] = ((volatile u8 *)action)[116];
                cand2Pos[5] = ((u8 *)action)[117];
                goto ok2;
            }
            valid = 0;
            goto test2;
        ok2:
            valid = 1;
        test2:
            if (valid) {
                matched = 1;
                entity_build_sprite_ref(unitSig1, unit);
                make_tile_pos_signature(tileSig1, data_02154fac, cand1Pos);
                if (pos_signatures_match(unitSig1, tileSig1)) {
                    resultPos[4] = cand1Pos[4];
                    resultPos[5] = cand1Pos[5];
                } else {
                    entity_build_sprite_ref(unitSig2, unit);
                    make_tile_pos_signature(tileSig2, data_02154fac, cand2Pos);
                    if (pos_signatures_match(unitSig2, tileSig2)) {
                        resultPos[4] = cand2Pos[4];
                        resultPos[5] = cand2Pos[5];
                    } else {
                        matched = 0;
                    }
                }
            }
        }
    }
    if (!matched) {
        ref = (void *)resolve_unit_target(action);
        if (*(void **)((u8 *)action + 56)) {
            if (!user_job_action_write_target_pos(*(void **)((u8 *)action + 56), resultPos)) {
                ref = get_unit_board_pos(unit, 0);
                resultPos[4] = ((u8 *)ref)[4];
                resultPos[5] = ((u8 *)ref)[5];
                return 1;
            }
        } else if (ref) {
            resultPos[4] = ((u8 *)ref)[32];
            resultPos[5] = ((u8 *)ref)[33];
        } else {
            return 0;
        }
    }
    resultCopy[4] = resultPos[4];
    resultCopy[5] = resultPos[5];
    outPos[4] = resultPos[4];
    outPos[5] = resultPos[5];
    return 1;
}

s32 action_query_pos_has_no_unit(void *action, void *board_pos) {
    void entity_ref_array_from_query_list(void *, s32);
    void array_entity_ref_slot_00(void *);
    void *get_selectable_unit_at_queried_pos(void *);
    void copy_byte_board_pos(void *, void *);
    s32 unit_matches_board_pos_signature(void *, void *);
    extern void *empty_action_desc;
    u8 entity_refs[24];
    u8 pos_copy[8];
    void *unit;
    s32 count;
    s32 i, matched, match_count;

    /* Return 1 when no selectable unit in the action's query list matches board_pos.
     * NOTE (same execution): no byte-identical twin; selection_refresh_entries_for_selected_units walks the same
     * kind of entity-ref array but prunes selection entries instead of comparing
     * position signatures. */
    entity_ref_array_from_query_list(entity_refs, *(s32 *)((u8 *)action + ACTION_QUERY_LIST));
    count = *(s32 *)(entity_refs + QUERY_LIST_COUNT);
    match_count = 0;
    if (*(u8 *)((u8 *)board_pos + BOARD_POS_TILE_X) != *((u8 *)&empty_action_desc + BOARD_POS_TILE_X) || *(u8 *)((u8 *)board_pos + BOARD_POS_TILE_Y) != *((u8 *)&empty_action_desc + BOARD_POS_TILE_Y)) {
        for (i = 0; i < count; i++) {
            unit = get_selectable_unit_at_queried_pos(*(u8 **)(entity_refs + QUERY_LIST_POS_ARRAY) + i * 2);
            matched = 0;
            if (unit != 0) {
                copy_byte_board_pos(pos_copy, board_pos);
                if (unit_matches_board_pos_signature(unit, pos_copy) == 0)
                    matched = 1;
            }
            if (matched != 0)
                match_count++;
        }
    }
    array_entity_ref_slot_00(entity_refs);
    if (match_count == 0)
        return 1;
    return 0;
}

s32 action_query_pos_has_no_unit(void *, void *);
/* Copy a unit's team/target state into an action or order, set its effects-mode
 * byte, clear group-order suppression and bump the unit's target value; when
 * tracking is off and a queried unit still occupies the unit's resolved target
 * tile, arm target tracking. NOTE (same execution):
 * unit_try_enable_target_tracking shares the copy-position / occupancy-test /
 * unit_update_target_tracking tail but reads the action's own resolved target. */
void func_0209c348(void *action, void *unit, s8 effectsMode) {
    u8 unitTargetPos[8];
    s32 occupyingUnit;

    *(s32 *)((u8 *)action + UJ_ACTION_TEAM) = *(s32 *)((u8 *)unit + UJ_ACTION_TEAM);
    *(s32 *)((u8 *)action + UJ_ACTION_STATE) = *(s32 *)((u8 *)unit + UJ_TARGET_POWER);
    *(s8 *)((u8 *)action + UJ_EFFECTS_MODE) = effectsMode;
    *(s8 *)((u8 *)action + UNIT_FLAG_E) = 0;
    *(u16 *)((u8 *)unit + UJ_UNIT_TARGET_VALUE) += 1;
    if (*(u8 *)((u8 *)action + TRACK_UNIT_FLAG) == 0 && unit != NULL) {
        copy_byte_board_pos(unitTargetPos, (u8 *)unit + UJ_RESOLVED_TARGET_POS);
        occupyingUnit = (action_query_pos_has_no_unit(action, unitTargetPos) == 0);
        if (occupyingUnit != 0) {
            unit_update_target_tracking(action, 1);
        }
    }
}

#pragma thumb on
extern void *g_current_floor;
void array_vector2u8_init(void *, s32);
void action_pick_target_pos_from_queried_unit(void *, void *);
s32 ui_window_copy_board_positions(void *, void *);
s32 abs_i32(s32);
void array_vector2u8_slot_00(void *);
/* Same execution as the original: body, loop, calls, registers and stack slots are
 * byte-exact; only the prologue's parameter-home spill order differs. The target
 * emits `str r2,[sp,#4]` (arg2) and `mov r0,#0`/`str r0,[sp,#c]` (res) in that
 * order, while MWCC DS/2.0/sp2p2 zeroes res first and delays the arg2 spill to
 * just before the first call. Declaration/init order, volatile locals, address
 * taking, scheduling pragmas and every compiler version were tried (all 97.2%);
 * the two orderings execute identically. */
#pragma thumb on
#pragma scheduling on
s32 func_0209c39c(void *arg0, u8 *arg1, s32 arg2) {
#pragma opt_lifetimes off
    s32 spill0 = (s32)arg0;
    s32 res;
    s32 i;
    s32 diff_x;
    s32 offset;
    s32 match;
    u8 buf_2c[24];
    u8 buf[24];

    res = 0;
    array_vector2u8_init(buf_2c, 1);
    action_pick_target_pos_from_queried_unit(buf + 16, arg0);
    if (ui_window_copy_board_positions(g_current_floor, buf_2c) != 0) {
        for (i = 0; i < *(s32 *)(buf_2c + 8); i++) {
            offset = i * 8;
            copy_byte_board_pos(buf + 8, *(u8 **)(buf_2c + 4) + offset);
            copy_byte_board_pos(buf, buf + 8);
            match = 0;
            if (action_query_pos_has_no_unit(arg0, buf) != 0) {
                diff_x = abs_i32(buf[12] - buf[20]);
                if ((s32)(u16)(diff_x + abs_i32(buf[13] - buf[21])) < arg2) match = 1;
            }
            if (match) {
                arg1[4] = buf[12];
                arg1[5] = buf[13];
                res = 1;
            }
        }
    }
    array_vector2u8_slot_00(buf_2c);
    return res;
}
/* Arm target tracking on `unit` for its resolved target: only when forced or
 * no tracking flag is set, and only when a queried unit occupies the resolved
 * target's board tile. NOTE (same execution): func_0209c348 shares the
 * copy-position / occupancy-test / unit_update_target_tracking tail, but copies
 * a different position; no byte-identical twin of this gate is known. */
void unit_try_enable_target_tracking(void *unit, s32 force) {
    u8 targetPos[8];
    s32 shouldTrack;

    if (force != 0 || *(u8 *)((u8 *)unit + TRACK_UNIT_FLAG) == 0) {
        if (resolve_unit_target(unit) != 0) {
            shouldTrack = 0;
            if (*(u8 *)((u8 *)unit + ACTION_TRACK_TARGET_READY) != 0) {
                copy_byte_board_pos(targetPos, (u8 *)resolve_unit_target(unit) + UJ_RESOLVED_TARGET_POS);
                if (action_query_pos_has_no_unit(unit, targetPos) == 0) {
                    shouldTrack = 1;
                }
            }
            if (shouldTrack != 0) {
                unit_update_target_tracking(unit, 1);
            }
        }
    }
}
#pragma thumb off

#pragma thumb off

#pragma thumb off

#pragma thumb off

#pragma thumb on
void unit_cancel_targets(void *);
void unit_update_target_tracking(void *, s32);
void unit_cancel_target_and_tracking(void *unit) {
    void *targetItem = (void *)resolve_unit_target(unit);
    /* Give up the unit's current target: a non-persistent resolved target marker is
     * flagged ineligible for future selection, then the unit's targets are cancelled
     * and its target tracking is disabled. NOTE (same execution): the
     * cancel-then-disable-tracking tail is shared with the unit job finalizers in
     * main_02099754.c, but no byte-identical whole-function twin is known. */
    if (targetItem != NULL && *(u8 *)((u8 *)targetItem + TARGET_ITEM_PERSISTENT) == 0) {
        *(u8 *)((u8 *)targetItem + TARGET_ITEM_FLAG1A) = 1;
    }
    unit_cancel_targets(unit);
    unit_update_target_tracking(unit, 0);
}
#pragma thumb off

#pragma thumb off

#pragma thumb off

#pragma thumb off

#pragma thumb off

#pragma thumb on
void unit_cancel_targets(void *unit) {
    void *stateObj;
    void **vt;
    void (*fn)(void *);

    /* Drop the unit's target id and cached target, then reset its state-machine
     * object to idle and invoke its slot-1 teardown unless it already finished.
     * NOTE (same execution): this state-reset / slot-1 teardown tail is shared
     * with the order finalize paths in main_02099754.c and main_0209D7F4.c,
     * which call this routine when no state object is present. */
    *(s32 *)((u8 *)unit + ACTION_TARGET_ID) = 0;
    *(s32 *)((u8 *)unit + UNIT_CACHED_TARGET) = 0;
    stateObj = *(void **)((u8 *)unit + UNIT_VT_PTR);
    if (stateObj != NULL && *(s32 *)((u8 *)stateObj + UNIT_VT_STATE) != UNIT_VT_STATE_FINISHED) {
        *(s32 *)((u8 *)stateObj + UNIT_VT_STATE) = UNIT_VT_STATE_IDLE;
        vt = *(void **)*(void ***)((u8 *)unit + UNIT_VT_PTR);
        fn = (void (*)(void *))vt[1];
        fn(*(void **)((u8 *)unit + UNIT_VT_PTR));
    }
}
#pragma thumb off
s32 user_job_action_has_target_tile(void *);
#pragma thumb on
/* An action's target is valid when its id still resolves to an item in the
 * squad's target manager, or its user-job action descriptor reports a usable
 * target tile. NOTE (same execution): no byte-identical twin is known;
 * resolve_unit_target reads the same squad/id fields but clears the id when the
 * lookup fails instead of testing the job action's tile. */
s32 action_has_valid_target(void *action) {
    s32 valid;
    s32 hasJobTile;
    void *jobAction;

    s32 found = target_manager_find_by_id(*(s32 *)(*(u8 **)((u8 *)action + ACTION_SQUAD) + SQUAD_QUERY_STATE),
                                          *(s32 *)((u8 *)action + ACTION_TARGET_ID));
    valid = 1;
    if (found == 0) {
        hasJobTile = 0;
        jobAction = *(void **)((u8 *)action + ACTION_JOB_ACTION);
        if (jobAction != NULL && user_job_action_has_target_tile(jobAction) != 0) {
            hasJobTile = valid;
        }
        if (hasJobTile == 0) {
            valid = 0;
        }
    }
    return valid;
}
#pragma thumb off

#pragma thumb on
/* Resolve an action's target id through its squad's target manager: look the id
 * up (ACTION_TARGET_ID) in the manager held by the squad's query state
 * (SQUAD_QUERY_STATE) and return the target item, or clear the id and return 0
 * when no target remains. NOTE (same execution): action_has_valid_target reads
 * the same squad/id fields but, on a failed lookup, tests the user-job action's
 * tile instead of clearing the id; no byte-identical twin is known. */
s32 resolve_unit_target(void *action) {
    s32 target_manager_find_by_id();
    s32 res = 0;
    void *squad = *(void **)((u8 *)action + ACTION_SQUAD);
    s32 targetManager = *(s32 *)((u8 *)squad + SQUAD_QUERY_STATE);
    if (*(s32 *)((u8 *)action + ACTION_TARGET_ID) != 0) {
        res = target_manager_find_by_id(targetManager);
    }
    if (res == 0) {
        *(s32 *)((u8 *)action + ACTION_TARGET_ID) = 0;
    }
    return res;
}

#pragma thumb on
s32 action_resolve_target_tile(void *, void *);
s32 func_0209b97c(void *);
s32 action_has_valid_target(void *);
#pragma thumb on
/* Manhattan distance from the unit on the action's query tile to the action's
 * resolved target tile. With no unit there, retarget to a nearer queried unit
 * (func_0209b97c) and retry up to ACTION_MAX_TARGET_RETRIES times; action_resolve_target_tile
 * resolves the target tile. Returns ACTION_DISTANCE_INVALID when the action's
 * target is gone. No byte-identical twin is known. */
s16 action_unit_target_distance(void *action, s32 retry) {
    u8 work[16];
    s16 distance = ACTION_DISTANCE_UNKNOWN;
    void *unit;
    if (action_has_valid_target(action) != 0 && (u8) * (s32 *)(*(u8 **)((u8 *)action + ACTION_QUERY_LIST) + QUERY_LIST_COUNT) != 0 && retry < ACTION_MAX_TARGET_RETRIES) {
        unit = get_selected_unit((u8 *)action + ACTION_QUERY_TILE_X);
        if (unit != NULL) {
            copy_byte_board_pos(work + 8, get_unit_board_pos(unit, 0));
            copy_byte_board_pos(work, &empty_action_desc);
            action_resolve_target_tile(action, work);
            distance = (s16)(u16)(abs_i32(work[8 + BOARD_POS_TILE_X] - work[BOARD_POS_TILE_X]) + abs_i32(work[8 + BOARD_POS_TILE_Y] - work[BOARD_POS_TILE_Y]));
        } else if (func_0209b97c(action) != 0) {
            if ((u8) * (s32 *)(*(u8 **)((u8 *)action + ACTION_QUERY_LIST) + QUERY_LIST_COUNT) > 1) {
                distance = action_unit_target_distance(action, retry + 1);
            }
        }
    } else {
        distance = ACTION_DISTANCE_INVALID;
    }
    return distance;
}

#pragma thumb off

#pragma thumb off
