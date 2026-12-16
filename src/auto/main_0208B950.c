/* 28 functions from 0x0208B950 to 0x0208C938 (main), found by ds-decomp. */
#include "common.h"

extern M2C_UNK g_ai_order_effect_alloc_tag;

struct Pair {
    u8 x;
    u8 y;
};

struct CP {
    void *f0;
    u32 f1;
    u32 f2;
    void *f3;
};

#pragma thumb on
s32 ai_pick_unit_for_defend_order(void *teamCtx, s32 candidateList) {
    s32 gfx_list_init(s32, M2C_UNK *, M2C_UNK, M2C_UNK);
    s32 ai_controller_get_target_manager(void *);
    s32 target_manager_collect_items_of_type(s32, s32, void *, s32);
    s32 rng_below(void);
    s32 ai_group_count_squads_of_category(void *, s32);
    void board_pos_registry_get(void);
    s32 user_job_defend_action_descriptor(void *, s32);
    void get_or_create_unit_order(s32, s32, s32, s32);
    void ptr_array_slot_00(void *);
    extern M2C_UNK g_ai_effect_alloc_tag;
    GfxList list;
    register void *ctx asm("r5") = teamCtx;
    register s32 candidates asm("r6") = candidateList;
    register s32 result asm("r4");

    /* Collect the caller's defend-capable candidates, pick one at random and
       issue a defend unit order for it; an existing defend marker suppresses
       the action's optional marker. NOTE: ai_pick_unit_for_order has the same
       collect/filter/pick/cleanup shape (it scores by distance instead), and
       both share the get_or_create_unit_order creation tail. */
    gfx_list_init((s32)list, &g_ai_effect_alloc_tag, (M2C_UNK)AI_DEFEND_CANDIDATE_LIST_KIND, 1);
    result = 0;
    ((s32 (*)(s32, s32, void *, s32, s32))target_manager_collect_items_of_type)(ai_controller_get_target_manager(ctx), 1, list, candidates, result);
    if ((s32)list[2] > 0) {
        if ((s32)list[2] > 1) {
            result = rng_below();
        }
        candidates = ((s32 *)list[1])[result];
        if ((u32)ai_group_count_squads_of_category(*(void **)((u8 *)ctx + SQUAD_TEAM_STATE), DEFEND_JOB_PARAM) >= 1) {
            result = 0;
        } else {
            result = 1;
        }
        board_pos_registry_get();
        result = ((s32 (*)(s32, s32, s32, s32))get_or_create_unit_order)(*(s32 *)((u8 *)ctx + SQUAD_TEAM_STATE), candidates, user_job_defend_action_descriptor((u8 *)ctx + ORDER_GROUP_TEAM_CTX, result), -1);
    }
    ptr_array_slot_00(list);
    return result;
}
s32 ai_pick_unit_for_order(void *team_ctx, s32 candidate_units) {
    s32 gfx_list_init(s32, M2C_UNK *, M2C_UNK, M2C_UNK);
    void *get_query_state(void);
    void *get_other_team_state(void *);
    s32 ai_controller_get_target_manager(void *);
    s32 target_manager_collect_items_of_type(s32, s32, void *, s32);
    s32 rng_below();
    void field_query_resource_sum(void *, u8, u32 *, void *);
    void board_pos_registry_get(void);
    s32 user_job_attack_action_spawn(void *, s32);
    void get_or_create_unit_order(s32, s32, s32, s32);
    void ptr_array_slot_00(void *);
    extern M2C_UNK g_ai_effect_alloc_tag;
    u32 list[9];
    u32 distance;
    void *pos;
    s32 result;
    u32 max_distance;
    s32 query_mode;
    s32 i, count;
    u32 best;
    u8 *candidate;
    /* Pick the best candidate unit for a job order: collect the filtered units,
       keep the one with the smallest field-query score above a minimum range,
       bump its priority and issue the order. */
    gfx_list_init((s32)list, &g_ai_effect_alloc_tag, 475, 1);
    result = 0;
    if (*(s32 *)((u8 *)get_query_state() + QUERY_STATE_MODE))
        query_mode = 1;
    else
        query_mode = 0;
    get_other_team_state((u8 *)team_ctx + ORDER_GROUP_TEAM_CTX);
    ((s32 (*)(s32, s32, void *, s32, s32))target_manager_collect_items_of_type)(ai_controller_get_target_manager(team_ctx), 0, list, candidate_units, 0);
    count = list[2];
    if (count > 0) {
        if (count > 1) {
            best = ~0U;
            max_distance = AI_PICK_MAX_DISTANCE;
            if ((u32)rng_below(10) > 7)
                max_distance = AI_PICK_SHORT_DISTANCE;
            for (i = 0; i < count; i++) {
                pos = (u8 *)team_ctx + ORDER_GROUP_TEAM_CTX;
                distance = 0;
                candidate = ((u8 **)list[1])[i];
                field_query_resource_sum(candidate + AI_CANDIDATE_POS, candidate[AI_CANDIDATE_RADIUS], &distance, pos);
                if (distance > max_distance && distance < best) {
                    result = i;
                    best = distance;
                }
            }
        }
        candidate = ((u8 **)list[1])[result];
        if (*(u32 *)(candidate + AI_CANDIDATE_PRIORITY) < 25)
            *(u32 *)(candidate + AI_CANDIDATE_PRIORITY) += 10;
        board_pos_registry_get();
        result =
            ((s32 (*)(s32, s32, s32, s32))get_or_create_unit_order)(M2C_FIELD(team_ctx, s32 *, 76), (s32)candidate, user_job_attack_action_spawn((u8 *)team_ctx + ORDER_GROUP_TEAM_CTX, query_mode), -1);
        M2C_FIELD(team_ctx, s32 *, 32) = 0;
    }
    ptr_array_slot_00(list);
    return result;
}
