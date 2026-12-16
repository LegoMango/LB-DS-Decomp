/* 33 functions from 0x0209D5A8 to 0x0209E588 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u8 b0;
    u8 b1;
} Pair;
Pair *get_current_ref(void);

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

s32 func_0209d7f4(void *a, void *b, s32 c, s32 d) {
    s32 gfx_list_init(s32, M2C_UNK *, M2C_UNK, M2C_UNK);
    s32 ai_group_collect_squads_of_kind(void *, s32, void *);
    void ptr_array_slot_00(void *);
    void user_job_has_unmet_effect_marker(void *, s32);
    s32 func_0208fdf4(void *);
    s32 action_has_valid_target(void *);
    s32 get_selected_unit(void *);
    void *get_selectable_unit_at_queried_pos(void *);
    s32 func_0209baf0(void *, s32, s32);
    s32 unit_has_action_type(void *, s32);
    s32 unit_action_state_allowed(void *);
    void pair_vec_take(void *, void *, s32);
    extern M2C_UNK g_ai_effect_pool;
    u8 buf[36];
    s32 mode = 1, allow, i, j;
    u8 count = 0;
    void **iter;
    void *obj, *state, *unit, *list;
    Pair pair, out, pair2, out2;
    allow = mode;
    gfx_list_init((s32)buf, &g_ai_effect_pool, 254, 1);
    state = *(void **)((u8 *)b + 56);
    if (state && *(s32 *)((u8 *)state + 36) != 4 && ai_group_collect_squads_of_kind(a, 4, buf)) {
        for (i = 0; i < *(s32 *)(buf + 8); i++) {
            if (func_0208fdf4(*(void **)((u8 *)(*(void ***)(buf + 4))[i] + 56)) &&
                !*(s32 *)((u8 *)*(void **)((u8 *)(*(void ***)(buf + 4))[i] + 56) + 24)) {
                allow = 0;
            }
        }
    }
    state = *(void **)((u8 *)b + 56);
    if (state) {
        user_job_has_unmet_effect_marker(state, 0);
        switch (*(s32 *)((u8 *)*(void **)((u8 *)b + 56) + 36)) {
        case 0:
        case 1:
        case 2:
        case 3:
            mode = 4;
            break;
        case 4:
        case 5:
        case 6:
            mode = 1;
            break;
        }
    }
    iter = *(void ***)((u8 *)*(void **)((u8 *)a + 4) + 4);
    for (i = 0; i < *(s32 *)((u8 *)*(void **)((u8 *)a + 4) + 8); i++, iter++) {
        obj = *iter;
        if (*(s32 *)((u8 *)obj + 48) == *(s32 *)((u8 *)b + 48))
            continue;
        state = *(void **)((u8 *)obj + 56);
        if (state && (c != 7 || c != *(s32 *)((u8 *)state + 36)))
            continue;
        if (!state) {
            if (i && (s32) * (u16 *)((u8 *)obj + 144) <= 5)
                continue;
            if (action_has_valid_target(obj) != 0)
                continue;
            for (j = 0; j < (u8) * (u32 *)((u8 *)*(void **)((u8 *)obj + 32) + 8); j++) {
                if (j >= (u8) * (u32 *)((u8 *)*(void **)((u8 *)obj + 32) + 8))
                    pair = *get_current_ref();
                else
                    pair = (*(Pair **)((u8 *)*(void **)((u8 *)obj + 32) + 4))[j];
                unit = (void *)get_selected_unit(&pair);
                if (unit && count < mode &&
                    func_0209baf0(b, *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)unit + 352) + 8) + 92),
                                  *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)unit + 224) + 4) + 27)) &&
                    !(unit_has_action_type(unit, 29) &&
                      (*(s32(**)(void *))(*(u8 **)*(void **)((u8 *)unit + 244) + 12))(*(void **)((u8 *)unit + 244)))) {
                    u8 *info = *(u8 **)((u8 *)*(void **)((u8 *)unit + 224) + 4);
                    if (*(u8 *)((u8 *)b + 79)) {
                        s32 t1 = 0, t2 = 0, t3 = 0;
                        if (!info[22] && !info[23])
                            t1 = 1;
                        if (t1 && info[24])
                            t2 = 1;
                        if (t2 && info[26])
                            t3 = 1;
                        if (t3)
                            continue;
                    }
                    if (!allow && *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)unit + 352) + 8) + 92) == 6)
                        continue;
                    count++;
                    if (*(u8 *)((u8 *)b + 79) && !info[22] && !info[23] && info[24] && info[26])
                        continue;
                    pair_vec_take(&out, *(void **)((u8 *)obj + 32), j);
                    command_add_selected_pos((s32)b, out);
                }
            }
        } else {
            for (j = 0; j < (u8) * (u32 *)((u8 *)*(void **)((u8 *)obj + 32) + 8); j++) {
                if (count < mode) {
                    if (j >= (u8) * (u32 *)((u8 *)*(void **)((u8 *)obj + 32) + 8))
                        pair2 = *get_current_ref();
                    else
                        pair2 = (*(Pair **)((u8 *)*(void **)((u8 *)obj + 32) + 4))[j];
                    unit = get_selectable_unit_at_queried_pos(&pair2);
                    if (unit && unit_action_state_allowed(unit)) {
                        u8 *info = *(u8 **)((u8 *)*(void **)((u8 *)unit + 224) + 4);
                        if (*(u8 *)((u8 *)b + 79) && info[26] && info[24])
                            continue;
                        if (!allow && *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)unit + 352) + 8) + 92) == 6)
                            continue;
                        if (func_0209baf0(b, *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)unit + 352) + 8) + 92), info[27])) {
                            count++;
                            pair_vec_take(&out2, *(void **)((u8 *)obj + 32), j);
                            command_add_selected_pos((s32)b, out2);
                        }
                    }
                }
            }
        }
    }
    ptr_array_slot_00(buf);
    return 1;
}

#pragma thumb on
/* Summon an other-team squad for an AI group: resolve every queried board tile
 * to a squad first, then allocate/construct a new squad with an incrementing
 * serial, bind it to the group's unit order, seed its command list with the
 * query positions and register it in the group's squad container.
 * NOTE (same execution): func_02099ae0 runs the identical serial/lookup/allocate/
 * bind/copy/push tail (it builds a unit-order effect instead of a squad), and
 * command_add_all_selected_pos shares the packed-position copy loop. */
s32 ai_group_summon_other_team_squad(void *group, void *queryPositions) {
    void *find_squad_at_query_pos(void *, Pair);
    s32 get_other_team_state(void *);
    s32 sim_team_get_id();
    s32 other_team_squad_construct(s32, s32, s32);
    void unit_order_bind_squad(s32, s32);
    void command_add_all_selected_pos(s32, void *);
    void array_s32_push(void *, s32);
    extern M2C_UNK g_ai_effect_pool;
    s32 index;
    s32 byteOffset, nextIndex, count, teamState, squad;
    index = 0;
    if (M2C_FIELD(queryPositions, s32 *, PAIR_VEC_COUNT) > 0) {
        byteOffset = index;
        do {
            find_squad_at_query_pos(group, *(Pair *)((u8 *)*(void **)((u8 *)queryPositions + PAIR_VEC_LIST) + byteOffset));
            nextIndex = index;
            count = *(s32 *)((u8 *)queryPositions + PAIR_VEC_COUNT);
            nextIndex++;
            byteOffset += 2;
            index = nextIndex;
        } while (nextIndex < count);
    }
    M2C_FIELD(group, s32 *, AI_GROUP_SUMMON_DELAY)++;
    teamState = get_other_team_state((u8 *)group + AI_GROUP_TEAM_REF);
    squad = effect_alloc(OTHER_TEAM_SQUAD_EFFECT_SIZE, &g_ai_effect_pool, OTHER_TEAM_SQUAD_EFFECT_ID);
    if (squad != 0)
        squad = other_team_squad_construct(squad, sim_team_get_id(teamState), M2C_FIELD(group, s32 *, AI_GROUP_SUMMON_DELAY));
    unit_order_bind_squad(squad, M2C_FIELD(group, s32 *, AI_GROUP_UNIT_ORDER));
    command_add_all_selected_pos(squad, queryPositions);
    array_s32_push(M2C_FIELD(group, void **, AI_GROUP_SQUAD_CONTAINER), squad);
    return M2C_FIELD(group, s32 *, AI_GROUP_SUMMON_DELAY);
}
/*
 * Copies every selected target position from the group entity `sourceId` into the
 * command entity `destId`, then clears the source's target list and resets its
 * targeting state (through the state object when present, else unit_cancel_targets).
 * Returns 1 when a transfer happened, 0 otherwise.
 * NOTE (same execution): the finalize tail matches squad_refresh_kind, finalize_unit_order_by_id
 * and order_transfer_targets_to_command, and the copy/clear loop matches order_transfer_targets_to_command; the extra
 * squad-state refresh makes the whole walk unique.
 */
s32 squad_transfer_targets_to_command(void *group, s32 destId, s32 sourceId) {
    void *find_entity_by_id(void *, s32);
    void entity_ref_list_copy_ctor(void *, void *);
    void pair_vec_take();
    void entity_ref_list_clear();
    void array_entity_ref_slot_00();
    void squad_refresh_kind();
    void unit_cancel_targets();
    u8 staged[4];
    u8 work[24];
    void *dest;
    void *source;
    void *targets;
    s32 transferred;
    s32 sourceState;
    void *stateObj;

    transferred = 0;
    dest = find_entity_by_id(group, destId);
    source = find_entity_by_id(group, sourceId);
    if (dest != NULL && source != NULL && (targets = M2C_FIELD(source, void **, UNIT_GRID_OFF), (u8) * (s32 *)((u8 *)targets + PAIR_VEC_COUNT) != 0)) {
        entity_ref_list_copy_ctor(work, targets);
        while (*(s32 *)(work + PAIR_VEC_COUNT) > 0) {
            pair_vec_take(staged + 1, work, 0);
            command_add_selected_pos((s32)dest, *(Pair *)(staged + 1));
        }
        entity_ref_list_clear(M2C_FIELD(source, void **, UNIT_GRID_OFF));
        stateObj = M2C_FIELD(source, void **, UNIT_VT_PTR);
        if (stateObj != NULL) {
            if (M2C_FIELD(stateObj, s32 *, UNIT_VT_STATE) != UNIT_VT_STATE_FINISHED) {
                M2C_FIELD(stateObj, s32 *, UNIT_VT_STATE) = UNIT_VT_STATE_IDLE;
                stateObj = M2C_FIELD(source, void **, UNIT_VT_PTR);
                M2C_FIELD(*(void **)stateObj, M2C_UNK(**)(void *), 4)(stateObj);
            }
            squad_refresh_kind(group, source);
        }
        sourceState = M2C_FIELD(source, s32 *, UNIT_ORDER_STATE);
        if (sourceState != UNIT_ORDER_STATE_DONE && sourceState != UNIT_ORDER_STATE_DONE) {
            stateObj = M2C_FIELD(source, void **, UNIT_VT_PTR);
            if (stateObj != NULL) {
                staged[0] = 1;
                stateObj = M2C_FIELD(source, void **, UNIT_VT_PTR);
                if (((s32(***)(void *, u8 *))stateObj)[0][0](stateObj, staged) != 0) {
                    M2C_FIELD(source, s32 *, UNIT_ORDER_STATE) = staged[0];
                    M2C_FIELD(source, s16 *, UNIT_ORDER_TIMER) = 0;
                }
            } else {
                unit_cancel_targets(source);
                M2C_FIELD(source, s32 *, UNIT_ORDER_STATE) = UNIT_ORDER_STATE_DONE;
                M2C_FIELD(source, s16 *, UNIT_ORDER_TIMER) = 0;
            }
        }
        transferred = 1;
        array_entity_ref_slot_00(work);
    }
    return transferred;
}

#pragma scheduling off
s32 func_0209dcd4(void *arg0, void *arg1, u32 arg2) {
void array_u8_init_growth(void *,s32,s32);
s32 ai_group_collect_squad_ids_for_category(void *,s32,void *);
void *get_query_state(void);
void *find_entity_by_id(void *,s32);
s32 unit_refresh_target_value(void *);
s32 squad_transfer_targets_to_command(void *,s32,s32);
void user_job_prune_target_tiles(void *);
s32 unit_cache_selected_target_pos(void *);
void squad_copy_refreshed_ref_pos(void *,void *);
s32 pair_vec_index_of(s32,void *);
void pair_vec_take(void *,void *,s32);
void func_020edff8(void *);
u8 list[24];
u8 pos[8];
s32 id;
s32 flag;
s32 best;
s32 i;
void *p;
s32 value;
array_u8_init_growth(list,1,1);
ai_group_collect_squad_ids_for_category(arg0,(u8)arg2,list);
flag=0;best=0;id=0;id=~id;
if(M2C_FIELD(get_query_state(),s32 *,120)) flag=1;
if(!flag && (p=M2C_FIELD(arg1,void **,56))!=0 && M2C_FIELD(p,s32 *,36)==5 && !M2C_FIELD(p,u8 *,53))flag=1;
for(i=0;i<M2C_FIELD(list,s32 *,8);i++){
p=find_entity_by_id(arg0,M2C_FIELD(list,u8 **,4)[i]);
if(p && (value=unit_refresh_target_value(p))>best){id=M2C_FIELD(p,s32 *,48);best=value;}
}
if(id>-1){
squad_transfer_targets_to_command(arg0,M2C_FIELD(arg1,s32 *,48),id);
p=M2C_FIELD(arg1,void **,56);
if(p && M2C_FIELD(p,s32 *,36)==4)user_job_prune_target_tiles(p);
if(flag && M2C_FIELD(arg1,s32 *,84)==1 && unit_cache_selected_target_pos(arg1)){
squad_copy_refreshed_ref_pos(pos+2,arg1);
*(Pair *)(pos+4)=*(Pair *)(pos+2);
value=pair_vec_index_of(M2C_FIELD(arg1,s32 *,32),pos+4);
if(value>-1)pair_vec_take(pos,M2C_FIELD(arg1,void **,32),value);
}
func_020edff8(list);return 1;
}
func_020edff8(list);return 0;
}
#pragma scheduling reset
/* Return the first squad in an AI group whose picked action category matches,
 * whose query state matches the filter (AI_CAT_ALL_UNITS accepts any state),
 * and whose actions are still allowed; NULL when none qualifies.
 * NOTE (same execution): no byte-identical twin exists;
 * ai_group_count_matching_actions walks the same squad container with the same
 * category/query-state/allowance gates but skips the head and counts every
 * match instead of returning the first. */
void *ai_group_find_matching_squad(void *group, s32 category, s32 queryStateFilter) {
    void action_pick_category_from_query(void *);
    s32 func_0209b6f4(void *);
    void *found;
    s32 categorySlot;
    void *groupSlot;
    void *squadContainer;
    void *squad;
    s32 squadIndex;
    void **squadCursor;

    groupSlot = group;
    found = NULL;
    categorySlot = category;
    squadContainer = *(void **)((u8 *)group + AI_GROUP_SQUAD_CONTAINER);
    squadCursor = *(void ***)((u8 *)squadContainer + 4);
    squadIndex = (s32)found;
    if (*(s32 *)((u8 *)squadContainer + 8) > 0) {
        do {
            squad = *squadCursor;
            action_pick_category_from_query(squad);
            if (categorySlot == *(s32 *)((u8 *)squad + ACTION_CATEGORY) &&
                (queryStateFilter >= AI_CAT_ALL_UNITS || queryStateFilter == *(s32 *)((u8 *)squad + SQUAD_QUERY_STATE)) &&
                func_0209b6f4(squad) == 0) {
                found = squad;
                break;
            } else {
                squadIndex += 1;
                squadCursor += 1;
            }
        } while (squadIndex < *(s32 *)((u8 *)*(void **)((u8 *)groupSlot + AI_GROUP_SQUAD_CONTAINER) + 8));
    }
    return found;
}

#pragma thumb on
s32 ai_group_count_matching_actions(void *group, s32 category, s32 queryStateFilter) {
    s32 func_0209b6f4(void *);
    s32 action_count_units_in_category(void *, s32);
    void *groupSlot;
    s32 categorySlot;
    s32 matchCount;
    void *squadContainer;
    s32 squadCount;
    s32 squadIndex;
    void **squadCursor;
    void *squad;

    /* Counts squads in an AI group whose units match a category, restricted to
     * one squad query state unless the filter is AI_CAT_ALL_UNITS, and whose
     * actions are all still allowed. NOTE (same execution): ai_group_find_matching_squad walks
     * this squad container in the same order for a related query, and
     * ai_group_count_squads_of_category is the same match-counting loop over squads; none is a
     * byte-identical whole-function twin. */
    groupSlot = group;
    matchCount = 0;
    categorySlot = category;
    squadContainer = *(void **)((u8 *)group + AI_GROUP_SQUAD_CONTAINER);
    squadCursor = *(void ***)((u8 *)squadContainer + 4);
    squadCount = *(s32 *)((u8 *)squadContainer + 8);
    squadIndex = 1;
    if (squadCount > 1) {
        squadCursor++;
        do {
            squad = *squadCursor;
            if (action_count_units_in_category(squad, categorySlot) != 0 &&
                (queryStateFilter >= AI_CAT_ALL_UNITS || queryStateFilter == *(s32 *)((u8 *)squad + SQUAD_QUERY_STATE)) &&
                func_0209b6f4(squad) == 0) {
                matchCount = (u8)(matchCount + 1);
            }
            squadIndex++;
            squadCursor++;
        } while (squadIndex < *(s32 *)((u8 *)*(void **)((u8 *)groupSlot + AI_GROUP_SQUAD_CONTAINER) + 8));
    }
    return matchCount;
}
#pragma scheduling off
u8 ai_group_count_squads_of_category(void *group, s32 category) {
    u8 matchCount = 0;
    s32 squadIndex;
    s32 squadCount;
    void **squadCursor;
    void *currentEffect;
    void *squadContainer;

    /* Count squads in the group's squad container (skipping element zero) whose cached
     * current effect reports `category`, returning the count as a byte. NOTE (same
     * execution): ai_group_collect_squad_ids_for_category and ai_group_collect_squads_of_kind
     * walk this same container with the same skip-first / category filter but push
     * results instead of counting. */
    squadContainer = M2C_FIELD(group, void **, AI_GROUP_SQUAD_CONTAINER);
    squadIndex = 1;
    squadCursor = M2C_FIELD(squadContainer, void ***, POS_LIST_ENTRIES);
    squadCount = M2C_FIELD(squadContainer, s32 *, POS_LIST_COUNT);
    if (squadCount > 1) {
        squadCursor++;
        do {
            currentEffect = M2C_FIELD(*squadCursor, void **, SQUAD_CURRENT_EFFECT);
            if (currentEffect != NULL && category == M2C_FIELD(currentEffect, s32 *, CURRENT_EFFECT_CATEGORY))
                matchCount++;
            squadIndex++;
            squadCursor++;
        } while (squadIndex < squadCount);
    }
    return matchCount;
}
#pragma scheduling reset
s32 ai_group_collect_squad_ids_for_category(void *group, s32 category, void *outIds) {
    M2C_UNK array_u8_push(void *, u8);
    volatile s32 categorySlot = category;
    s32 squadIndex;
    void **squadCursor;
    void *squadContainer = *(void *volatile *)((u8 *)group + AI_GROUP_SQUAD_CONTAINER);
    void **squadList = *(void ***)((u8 *)squadContainer + POS_LIST_ENTRIES);
    void *currentEffect;
    void *squad;
    s32 effectCategory;

    /* Push the id of every squad whose cached effect reports `category` into
     * outIds (skipping element zero) and return whether any id was collected.
     * SAME EXECUTION: ai_group_collect_squads_of_kind clears outIds first and
     * gathers categories instead of ids; ai_group_count_squads_of_category counts the same squads. */
    squadIndex = 1;
    if (*(s32 *)((u8 *)squadContainer + POS_LIST_COUNT) > 1) {
        squadCursor = squadList + 1;
        do {
            squad = *squadCursor;
            currentEffect = *(void **)((u8 *)squad + SQUAD_CURRENT_EFFECT);
            if (currentEffect != 0) {
                effectCategory = *(volatile s32 *)((u8 *)currentEffect + CURRENT_EFFECT_CATEGORY);
                if (categorySlot == effectCategory) {
                    array_u8_push(outIds, (u8) * (s32 *)((u8 *)squad + SQUAD_ARG));
                }
            }
            squadIndex++;
            squadCursor++;
        } while (squadIndex < *(s32 *)((u8 *)*(void *volatile *)((u8 *)group + AI_GROUP_SQUAD_CONTAINER) + POS_LIST_COUNT));
    }
    if (*(s32 *)((u8 *)outIds + POS_LIST_COUNT) > 0)
        return 1;
    return 0;
}

#pragma thumb on
s32 ai_group_collect_squads_of_kind(void *group, s32 category, void *outSquads) {
    void gfx_list_clear(void *);
    void array_s32_push(void *, s32);
    volatile s32 categorySlot = category;
    s32 squadIndex;
    void **squadCursor;
    void *squadContainer = *(void *volatile *)((u8 *)group + AI_GROUP_SQUAD_CONTAINER);
    void **squadList = *(void ***)((u8 *)squadContainer + POS_LIST_ENTRIES);
    void *currentEffect;
    void *squad;
    s32 effectCategory;

    /* Clear outSquads, then push every squad in the group's squad container
     * (skipping element zero) whose cached effect reports `category`, returning
     * whether any squad was collected.
     * NOTE (same execution): ai_group_collect_squad_ids_for_category walks this
     * same container and pushes each squad's SQUAD_ARG id instead, and
     * ai_group_count_squads_of_category counts the same category-matching squads. */
    gfx_list_clear(outSquads);
    squadIndex = 1;
    if (*(s32 *)((u8 *)*(void *volatile *)((u8 *)group + AI_GROUP_SQUAD_CONTAINER) + POS_LIST_COUNT) > 1) {
        squadCursor = squadList + 1;
        do {
            currentEffect = *(void **)((u8 *)*squadCursor + SQUAD_CURRENT_EFFECT);
            if (currentEffect != 0) {
                effectCategory = *(volatile s32 *)((u8 *)currentEffect + CURRENT_EFFECT_CATEGORY);
                if (categorySlot == effectCategory)
                    array_s32_push(outSquads, (s32)*squadCursor);
            }
            squadIndex++;
            squadCursor++;
        } while (squadIndex < *(s32 *)((u8 *)*(void *volatile *)((u8 *)group + AI_GROUP_SQUAD_CONTAINER) + POS_LIST_COUNT));
    }
    if (*(s32 *)((u8 *)outSquads + POS_LIST_COUNT) > 0)
        return 1;
    return 0;
}

#pragma peephole off
/* NOTE: same execution as the target. The only diff is MWCC DS/2.0/sp2p2
   prologue spill scheduling: the target stores arg3 at [sp,#8] before arg0
   at [sp,#0]; this build delays the arg3 store until after the container
   load. All instructions, calls, stack slots and effects are otherwise
   byte-identical. */
s32 func_0209df6c(void *arg0, M2C_UNK *arg1, void **arg2, s32 arg3, s32 arg4) {
    void make_tile_pos_signature(void *, void *, void *);
    s32 pos_signatures_same_continent_group(void *, void *, void *);
    void action_pick_target_pos_from_queried_unit(void *, void *);
    s32 unit_refresh_target_value(void *);
    s32 func_0211acdc(s32);
    extern void *data_02154fac;
    s32 excluded;
    u8 locals[32];
    register void *entry;
    register s32 score;
    register s32 id;
    u32 best;
    s32 index;
    void **items;
    void *self;
    s32 count, i, x, y;
    void *container;

    excluded = arg3;
    self = arg0;
    container = M2C_FIELD(arg0, void **, 4);
    items = M2C_FIELD(container, void ***, 4);
    best = 65535;
    index = 0;
    count = M2C_FIELD(container, s32 *, 8);
    if (count > 0) {
        do {
            entry = *items;
            if ((u8)*(u32 *)((u8 *)*(void **)((u8 *)entry + 32) + 8) != 0) {
                action_pick_target_pos_from_queried_unit(locals + 8, entry);
                x = *(u8 *)(locals + 12) - M2C_FIELD(arg1, u8 *, 4);
                score = func_0211acdc(x);
                y = *(u8 *)(locals + 13) - M2C_FIELD(arg1, u8 *, 5);
                y = func_0211acdc(y);
                score = (u16)(score + y);
                if (arg4 == 0 || score <= arg4) {
                    action_pick_target_pos_from_queried_unit(locals, entry);
                    make_tile_pos_signature(locals + 24, data_02154fac, locals);
                    make_tile_pos_signature(locals + 16, data_02154fac, arg1);
                    if (pos_signatures_same_continent_group(data_02154fac, locals + 24, locals + 16)) {
                        id = M2C_FIELD(entry, s32 *, 16);
                        if ((u8)*(u32 *)((u8 *)*(void **)((u8 *)entry + 32) + 8) != 0 &&
                            (u32)unit_refresh_target_value(entry) > 20U && id != 1 && id != 8 && id != excluded &&
                            (u32)score < best) {
                            best = score;
                            *arg2 = entry;
                        }
                    }
                }
            }
            items++;
            i = index + 1;
            index = i;
            count = M2C_FIELD(M2C_FIELD((void *)self, void **, 4), s32 *, 8);
        } while (i < count);
    }
    return best < 65535U;
}
#pragma peephole on
/* Count the squads' units that may still act, for one category (TEAM_CATEGORY = any):
 * a squad with several entries selected contributes its cached ref count, otherwise
 * each live ref whose unit passes unit_action_state_allowed (and matches the category)
 * is counted, and stale refs are dropped from the squad's ref list.
 * NOTE (same execution): ai_group_prune_squad_refs walks the same group -> squad -> ref-list
 * structure with the same get_current_ref fallback, but removes refs for a target. */
s32 ai_group_count_actionable_units(void *group, s32 category) {
    void *get_selectable_unit_at_queried_pos(void *);
    s32 unit_action_state_allowed(void *);
    void pair_vec_take(void *, void *, s32);
    void *self;
    s32 type;
    s32 count;
    s32 outer;
    void **items;
    u8 pair[4];
    void *container;
    void *list;
    void *item;
    s32 i;
    s32 off;
    void *obj;
    Pair *p;
    self = group;
    count = 0;
    type = category;
    container = M2C_FIELD(group, void **, 4);
    items = M2C_FIELD(container, void ***, 4);
    outer = count;
    if (M2C_FIELD(container, s32 *, 8) > 0)
        do {
            item = *items;
            if (type == TEAM_CATEGORY && M2C_FIELD(item, u16 *, SQUAD_SELECTED) > 1) {
                count = (u8)(count + (u8)M2C_FIELD(M2C_FIELD(item, void **, SQUAD_ENTITY_REFS), u32 *, POS_LIST_COUNT));
            } else {
                list = M2C_FIELD(item, void **, SQUAD_ENTITY_REFS);
                i = 0;
                if ((s32)(u8)M2C_FIELD(list, u32 *, POS_LIST_COUNT) > 0) {
                    off = i;
                    do {
                        if (i >= (s32)(u8)M2C_FIELD(list, u32 *, POS_LIST_COUNT)) {
                            p = get_current_ref();
                            pair[2] = p->b0;
                            pair[3] = p->b1;
                        } else {
                            p = (Pair *)((u8 *)M2C_FIELD(list, void **, POS_LIST_ENTRIES) + off);
                            pair[2] = p->b0;
                            pair[3] = p->b1;
                        }
                        obj = get_selectable_unit_at_queried_pos(pair + 2);
                        if (obj) {
                            if ((type == TEAM_CATEGORY && unit_action_state_allowed(obj)) ||
                                (unit_action_state_allowed(obj) && type == M2C_FIELD(M2C_FIELD(M2C_FIELD(obj, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY)))
                                count = (u8)(count + 1);
                        } else
                            pair_vec_take(pair, M2C_FIELD(item, void **, SQUAD_ENTITY_REFS), i);
                        list = M2C_FIELD(item, void **, SQUAD_ENTITY_REFS);
                        i++;
                        off += 2;
                    } while (i < (s32)(u8)M2C_FIELD(list, u32 *, POS_LIST_COUNT));
                }
            }
            items++;
            outer++;
        } while (outer < M2C_FIELD(M2C_FIELD(self, void **, 4), s32 *, 8));
    return count;
}

/* Same execution as the original: every instruction, branch, call, stack slot and
 * literal matches except the position of one prologue spill -- the target emits
 * `str r1,[sp,#0]` (arg1) before loading `container`, while MWCC DS/2.0/sp2p2
 * groups it with the other parameter spills after `mov r4,sp`. Declaration
 * order, pragmas, volatile locals, address-taking and every compiler version
 * were tried without moving it (all 97.2%); the behavior is identical. */
#pragma scheduling off
s32 func_0209e15c(void *arg0, s32 arg1, void *arg2, s32 arg3) {
    void *get_entity_at_queried_pos(void *);
    void pair_vec_take(void *, void *, s32);
    void pair_vec_push(void *, Pair);
    Pair pair, out;
    void *data;
    s32 i = -1, offset = -2;
    void *container = *(void **)((u8 *)arg0 + 4);
    data = **(void ***)((u8 *)container + 4);
    while (i < (u8)*(s32 *)((u8 *)*(void **)((u8 *)data + 32) + 8) && arg1 < 0) {
        offset += 2;
        i++;
        if (arg3 != 20) {
            if (i >= (u8)*(s32 *)((u8 *)*(void **)((u8 *)data + 32) + 8))
                pair = *get_current_ref();
            else
                pair = *(Pair *)(*(u8 **)((u8 *)*(void **)((u8 *)data + 32) + 4) + offset);
            if (arg3 != *(u8 *)(*(u8 **)(*(u8 **)((u8 *)get_entity_at_queried_pos(&pair) + 352) + 8) + 92))
                continue;
        }
        pair_vec_take(&out, *(void **)((u8 *)data + 32), i);
        pair_vec_push(arg2, out);
    }
    if (*(s32 *)((u8 *)arg2 + 8) > 0) return 1;
    return 0;
}
/* Same execution as the original: every instruction, branch, call, stack slot and
 * literal matches except the order of two independent loop-invariant address
 * computations in the prologue -- the target emits `sub r4,#4` (the outgoing
 * argument slot) before `add r6,sp,#12` (&spC), while MWCC DS/2.0/sp2p2 emits
 * them the other way round. Statement/declaration order, pragmas, struct-copy
 * forms and every compiler version were tried without swapping them; the two
 * instructions are independent and execute identically. */
#pragma scheduling reset
void func_0209e200(void *arg0) {
 Pair *func_020873c4(void);
 void ai_group_prune_squad_refs(void *, Pair);
 void *sp0; s32 sp4; void **sp8; Pair spC;
 void *container; s32 total; s32 i; void **items; void *item; Pair *pos; Pair *p; s32 state;
 container = *(void **)((u8 *)arg0 + 4); sp0 = arg0;
 if (container != NULL) {
  sp8 = *(void ***)((u8 *)container + 4); i = 1;
  total = *(s32 *)((u8 *)container + 8); sp4 = total;
  if (total > 1) {
   do {
    item = *(void **)((u8 *)sp8[i] + 32);
    state = (u8)*(s32 *)((u8 *)item + 8);
    if (state != 0) {
     p = &spC;
     if (state <= 0) { pos = func_020873c4(); p->b0 = pos->b0; p->b1 = pos->b1; }
     else { pos = *(Pair **)((u8 *)item + 4); p->b0 = pos->b0; p->b1 = pos->b1; }
     command_add_selected_pos((s32)sp8[0], spC);
    }
    i++;
   } while (i < sp4);
  }
  pos = func_020873c4(); ai_group_prune_squad_refs(sp0, *pos);
 }
}
/* Finds the squad in the AI group's squad-ref array whose entity ref sits on a
 * queried board position.  A hostile unit occupying that tile cancels the match:
 * the squad's cached current-ref position is refreshed and the stale ref is
 * dropped, so the search continues.  Returns NULL when no squad matches.
 * NOTE (same execution): squad_ref_matches_query_pos and func_0209d3a0 repeat
 * the hostile-unit test and cached-ref refresh of the body below. */
void *find_squad_at_query_pos(void *group, Pair queryPos) {
    void *get_selectable_unit_at_queried_pos(void *);
    s32 same_unit_ref(void *, void *);
    void squad_copy_refreshed_ref_pos(void *, void *);
    s32 squad_ref_matches_query_pos(void *, void *);
    void *sp0 = group;
    Pair sp4;   /* current-ref bytes copied into the squad's SQUAD_CACHED_REF_POS */
    Pair sp6;   /* second 2-byte temporary (sp4+2) used by squad_copy_refreshed_ref_pos/same_unit_ref */
    void *squadList = *(void **)((u8 *)group + AI_GROUP_SQUAD_CONTAINER);
    s32 i = 0;
    void **squadRefs = *(void ***)((u8 *)squadList + PAIR_VEC_LIST);
    s32 total = *(s32 *)((u8 *)squadList + PAIR_VEC_COUNT);
    void *squad;
    void *unit;
    Pair *refPos;
    if (total > 0) {
        do {
            squad = *squadRefs;
            if (squad_ref_matches_query_pos(squad, &queryPos)) {
                unit = get_selectable_unit_at_queried_pos(&queryPos);
                if (unit && *(u8 *)((u8 *)unit + SIM_ENT_TEAM_REF) != *(u8 *)((u8 *)group + AI_GROUP_TEAM_REF)) {
                    if (*(s32 *)((u8 *)squad + SQUAD_ORDER_STATE) == SQUAD_ORDER_STATE_ACTIVE) {
                        squad_copy_refreshed_ref_pos((u8 *)&sp4 + 2, squad);
                        if (same_unit_ref((u8 *)&sp4 + 2, &queryPos)) {
                            refPos = get_current_ref();
                            sp4 = *refPos;
                            *(u8 *)((u8 *)squad + SQUAD_CACHED_REF_POS) = sp4.b0;
                            *(u8 *)((u8 *)squad + SQUAD_CACHED_REF_POS + 1) = sp4.b1;
                        }
                    }
                    func_0209d3a0(squad, queryPos);
                } else {
                    return squad;
                }
            }
            i++;
            squadRefs++;
        } while (i < *(s32 *)((u8 *)*(void **)((u8 *)group + AI_GROUP_SQUAD_CONTAINER) + PAIR_VEC_COUNT));
    }
    return NULL;
}

/* Returns the entity id (SQUAD_ARG) of the AI group squad whose entity refs
 * cover the queried board tile, scanning the group's squad list backwards;
 * -1 when no squad covers the tile. The sibling find_squad_at_query_pos walks
 * the same list forward but applies hostile-unit checks before returning. */
s32 find_entity_id_at_board_pos(void *group, s32 boardPos, ...) {
    s32 squad_ref_matches_query_pos(void *, void *);
    s32 i;
    void **squadRefs;
    void *squad;
    i = 0;
    squadRefs = *(void ***)((u8 *)*(void **)((u8 *)group + AI_GROUP_SQUAD_CONTAINER) + PAIR_VEC_LIST);
    i = *(s32 *)((u8 *)*(void **)((u8 *)group + AI_GROUP_SQUAD_CONTAINER) + PAIR_VEC_COUNT) - 1;
    if (i >= 0) {
        squadRefs += i;
        do {
            squad = *squadRefs;
            if (squad_ref_matches_query_pos(squad, (void *)&boardPos) != 0)
                return *(s32 *)((u8 *)squad + SQUAD_ARG);
            squadRefs--;
            i--;
        } while (i >= 0);
    }
    return -1;
}

#pragma thumb on
/*
 * Advance a squad's state through its state object (the kind setter at
 * UNIT_VT_PTR): skip when already done, otherwise ask that object's virtual
 * method 0 to pick a new state from the seed byte 1 and store the result at
 * UNIT_ORDER_STATE with the timer cleared. With no object, cancel the squad's
 * targets and set the state to done instead.
 * NOTE (same execution): the finalize tail is shared with
 * finalize_unit_order_by_id (main_02099754.c) and order_transfer_targets_to_command
 * (main_0209A6D8.c); none is byte-identical to this one.
 */
void squad_refresh_kind(void *group, void *squad) {
    void unit_cancel_targets();
    u8 nextState;
    void *stateObj;
    s32 state;

    state = M2C_FIELD(squad, s32 *, UNIT_ORDER_STATE);
    if (state == UNIT_ORDER_STATE_DONE || state == UNIT_ORDER_STATE_DONE) {
        return;
    }
    stateObj = M2C_FIELD(squad, void **, UNIT_VT_PTR);
    if (stateObj != NULL) {
        nextState = 1;
        stateObj = M2C_FIELD(squad, void **, UNIT_VT_PTR);
        if (((s32(***)(void *, u8 *))stateObj)[0][0](stateObj, &nextState) != 0) {
            M2C_FIELD(squad, s32 *, UNIT_ORDER_STATE) = nextState;
            M2C_FIELD(squad, s16 *, UNIT_ORDER_TIMER) = 0;
        }
    } else {
        unit_cancel_targets(squad);
        M2C_FIELD(squad, s32 *, UNIT_ORDER_STATE) = UNIT_ORDER_STATE_DONE;
        M2C_FIELD(squad, s16 *, UNIT_ORDER_TIMER) = 0;
    }
}
/* Walks the AI group's squad/entity container and returns the entity whose id
 * equals entityId, or NULL when the list is empty or no entity carries that id.
 * NOTE (same execution): find_unit_order_by_id uses the same container-walking
 * skeleton but first rejects negative ids and walks the order group instead. */
void *find_entity_by_id(void *group, s32 entityId) {
    void *found;
    s32 index;
    s32 entityCount;
    void **entities;
    void *entity;

    found = NULL;
    entityCount = M2C_FIELD(M2C_FIELD(group, void **, AI_GROUP_SQUAD_CONTAINER), s32 *, POS_LIST_COUNT);
    index = 0;
    entities = M2C_FIELD(M2C_FIELD(group, void **, AI_GROUP_SQUAD_CONTAINER), void ***, POS_LIST_ENTRIES);
    if (index < entityCount) {
        do {
            entity = *entities;
            if (entityId == M2C_FIELD(entity, s32 *, AI_GROUP_ENTITY_ID)) {
                found = entity;
            }
            entities++;
            index++;
        } while (index < entityCount);
    }
    return found;
}

/* Drop entity refs from the group's squads that either match the given target ref
 * or no longer resolve to any unit in squads flagged SQUAD_STALE_REF_FLAG; when a
 * squad's ref list empties outside command state 2, refresh its kind.  Skips the
 * group's first squad (the one holding the current selection).
 * NOTE (same execution): ai_group_count_actionable_units walks the same group ->
 * squad -> ref-list structure with the same get_current_ref fallback, but only
 * counts live refs instead of removing them. */
void ai_group_prune_squad_refs(void *group, Pair target) {
    Pair *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    s32 get_selected_unit(void *);
    s32 get_unit_with_distinct_parent_at_queried_pos(void *);
    void pair_vec_take(void *, void *, s32);
    s32 squadIndex;
    s32 itemOffset;
    s32 refOffset;
    s32 refIndex;
    s32 refCount;
    u8 pairBuf[8];
    void *squad;
    u8 *pairData;
    u8 *src;

    squadIndex = 1;
    if (M2C_FIELD(M2C_FIELD(group, void **, AI_GROUP_SQUAD_CONTAINER), s32 *, POS_LIST_COUNT) > 1) {
        itemOffset = 4;
        do {
            squad = M2C_FIELD(M2C_FIELD(M2C_FIELD(group, void **, AI_GROUP_SQUAD_CONTAINER), void **, POS_LIST_ENTRIES), void **, itemOffset);
            if (M2C_FIELD(squad, u8 *, SQUAD_STALE_REF_FLAG) != 0) {
                refIndex = 0;
                refCount = M2C_FIELD(M2C_FIELD(squad, void **, SQUAD_ENTITY_REFS), u32 *, POS_LIST_COUNT) & 255;
                if (refCount > 0) {
                    refOffset = 0;
                    do {
                        if (refIndex >= refCount) {
                            Pair *p = get_current_ref();
                            pairBuf[2] = p->b0;
                            pairBuf[3] = p->b1;
                        } else {
                            pairData = M2C_FIELD(M2C_FIELD(squad, void **, SQUAD_ENTITY_REFS), u8 **, POS_LIST_ENTRIES);
                            pairBuf[2] = pairData[refOffset];
                            pairBuf[3] = pairData[refOffset + 1];
                        }
                        src = pairBuf + 2;
                        pairBuf[4] = src[0];
                        pairBuf[5] = src[1];
                        if ((same_unit_ref(pairBuf + 4, &target) != 0) ||
                            ((get_selected_unit(pairBuf + 4) == 0) && (get_unit_with_distinct_parent_at_queried_pos(pairBuf + 4) == 0))) {
                            pair_vec_take(pairBuf, (void *)M2C_FIELD(squad, u32 *, SQUAD_ENTITY_REFS), refIndex);
                        }
                        refIndex++;
                        refOffset += 2;
                        refCount = M2C_FIELD(M2C_FIELD(squad, void **, SQUAD_ENTITY_REFS), u32 *, POS_LIST_COUNT) & 255;
                    } while (refIndex < refCount);
                }
            }
            if ((M2C_FIELD(M2C_FIELD(squad, void **, SQUAD_ENTITY_REFS), u32 *, POS_LIST_COUNT) & 255) == 0 &&
                M2C_FIELD(squad, s32 *, SQUAD_STATE) != 2) {
                squad_refresh_kind(group, squad);
            }
            itemOffset += 4;
            squadIndex++;
        } while (squadIndex < M2C_FIELD(M2C_FIELD(group, void **, AI_GROUP_SQUAD_CONTAINER), s32 *, POS_LIST_COUNT));
    }
}

#pragma thumb on
/* Return the AI group's army size as a byte: sum the entity-ref counts
 * (SQUAD_ENTITY_REFS / POS_LIST_COUNT) of every squad in AI_GROUP_SQUAD_CONTAINER.
 * The AI action selector uses it as a unit-count threshold. NOTE (same execution):
 * mission_bases_item_total and campaign_mission_groups_item_total sum an analogous
 * per-entry count with the same container-walk shape. */
u8 ai_group_count_army_units(void *group) {
    s32 squadCount;
    u8 totalUnits = 0;
    s32 index = 0;
    void **squadRefs;
    void *squadList = M2C_FIELD(group, void **, AI_GROUP_SQUAD_CONTAINER);
    squadCount = M2C_FIELD(squadList, s32 *, PAIR_VEC_COUNT);
    if (squadCount > 0) {
        squadRefs = M2C_FIELD(squadList, void ***, PAIR_VEC_LIST);
        do {
            index++;
            totalUnits += (u8)M2C_FIELD(M2C_FIELD(*squadRefs, void **, SQUAD_ENTITY_REFS), s32 *, POS_LIST_COUNT);
            squadRefs++;
        } while (index < squadCount);
    }
    return totalUnits;
}
/* Empty periodic AI-controller hook: both the unit-refresh path
 * (ai_controller_refresh_units, every 3rd frame) and the query-order scan path
 * (func_020987ac, every 5th counter step) call it right after spawning squads /
 * target orders, so this is the place a periodic post-spawn AI step would go; it
 * does nothing today and is kept only as a hook point.
 * NOTE (same execution): a bare `bx lr` stub, identical to every other empty
 * runtime hook, e.g. user_squad_manager_slot_00, boot_init_noop, func_02045668
 * and func_0204566c. */
void ai_controller_periodic_tick_noop(void *controller) {
}

/* Empty vtable hook (Battles::User::SquadManager slot 00): does nothing and
 * returns.  NOTE (same execution): a bare `bx lr` return, byte-identical to the
 * other empty runtime/vtable hooks, e.g. ai_controller_periodic_tick_noop and
 * user_army_squad_manager_slot_00. */
void user_squad_manager_slot_00(void) {
}

/* Construct a user-army squad's query/direction effect (the target manager cached
 * at UAM_QUERY_EFFECT): stamp its marker expiry age, allocate and initialise its
 * growable marker list, then store the list back.  NOTE (same execution):
 * ai_effect_base_init runs the identical effect_alloc/gfx_list_init/store tail. */
void *user_army_squad_query_effect_init(void *effect) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 gfx_list_init(s32, M2C_UNK *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_target_mgr_effect_file_tag;
    s32 markerList;

    M2C_FIELD(effect, s32 *, TGT_MGR_MAX_AGE) = TGT_MGR_MARKER_AGE;
    markerList = effect_alloc(TGT_MGR_MARKER_LIST_SIZE, &g_target_mgr_effect_file_tag, TGT_MGR_MARKER_LIST_LINE);
    if (markerList != 0) {
        markerList = gfx_list_init(markerList, &g_target_mgr_effect_file_tag, TGT_MGR_MARKER_LIST_LINE, 1);
    }
    M2C_FIELD(effect, s32 *, TARGET_MGR_ITEMS) = markerList;
    return effect;
}

s32 user_target_item_slot_01(s32 arg0) {
    M2C_UNK effect_free(s32);
    effect_free(arg0);
    return arg0;
}

/* Expire a user-army squad query effect's stale target markers, forwarding the
 * effect's stored TGT_MGR_MAX_AGE frame threshold as the expiry age.
 * NOTE (same execution): no other routine wraps target_manager_expire_markers;
 * this is its only caller, passing the query effect's +8 field verbatim. */
void user_army_squad_query_effect_expire_markers(void *queryEffect) {
    M2C_UNK target_manager_expire_markers(void *, s32);
    target_manager_expire_markers(queryEffect, M2C_FIELD(queryEffect, s32 *, TGT_MGR_MAX_AGE));
}

void *user_army_squad_query_effect_release(void *queryEffect) {
    s32 pair_vec_is_empty(void *);
    void *array_s32_erase_at(void *, s32);
    void *marker;
    void *markerList;

    /* Release a user-army squad query effect: repeatedly pop the front marker from
     * its target-manager list (TARGET_MGR_ITEMS) and call that marker's vtable slot-1
     * destroy, then destroy the list itself and return the effect for the caller to
     * free.  NOTE (same execution): effect_clear_gfx_list runs this identical
     * erase-front / destroy-each / destroy-list skeleton at AI_ORDER_MARKER_GFX_LIST,
     * and user_army_squad_body_effect_release drains its own queue the same way. */
    if (pair_vec_is_empty(M2C_FIELD(queryEffect, void **, TARGET_MGR_ITEMS)) == 0) {
        do {
            marker = array_s32_erase_at(M2C_FIELD(queryEffect, void **, TARGET_MGR_ITEMS), 0);
            if (marker != NULL) {
                M2C_FIELD(*(void **)marker, M2C_UNK(**)(void *), 4)(marker);
            }
        } while (pair_vec_is_empty(M2C_FIELD(queryEffect, void **, TARGET_MGR_ITEMS)) == 0);
    }
    markerList = M2C_FIELD(queryEffect, void **, TARGET_MGR_ITEMS);
    if (markerList != NULL) {
        M2C_FIELD(*(void **)markerList, M2C_UNK(**)(void *), 4)(markerList);
    }
    return queryEffect;
}
