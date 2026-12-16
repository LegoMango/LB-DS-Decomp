/* 18 functions from 0x0209A6D8 to 0x0209B5F4 (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on

struct Pair {
    u8 x;
    u8 y;
};

/* NOTE (same execution): this function has the same execution as the ROM's original
 * routine. Two source forms are behaviourally identical: the retained best attempt
 * (all stack slots shifted by 52) and the buf-before-struct form (every slot exact).
 * The latter differs from the target only in two mwcc scheduling/CSE choices in the
 * pair_vec cleanup loop: `add r7,sp,#52` is emitted before `sub r4,#4`, and the
 * pair_vec_take base is reused as `mov r0,r7` instead of a fresh `add r0,sp,#52`. */
s32 func_0209ae70(void *arg0, s32 arg1, void *arg2, s32 arg3, volatile s32 arg4) {
    s32 func_0208727c(void *);
    void *func_020873c4();
    M2C_UNK action_pick_category_from_query(void *);
    s32 func_0209b6f4(void *);
    void action_pick_target_pos_from_queried_unit(void *, void *);
    s32 ai_group_summon_other_team_squad(void *, void *);
    M2C_UNK squad_transfer_targets_to_command(void *, M2C_UNK, s32);
    M2C_UNK ai_group_prune_squad_refs();
    s32 func_0209ec54(s32, void *);
    void *func_020ec5a8(void *, s32);
    void func_020ec728(void *);
    void func_020ec8dc(void *, Vec2b);
    void func_020ec964(void *, void *, s32);
    s32 func_020f2bd4(void *, void *);
    s32 func_0211acdc(s32);
    extern s32 data_02158abc;
    void *item;
    void *sub;
    void *p;
    s32 size;
    s32 cat;
    s32 ret;
    s32 bestd;
    s32 n;
    s32 var_r0;
    s32 var_r7;
    struct {
        void * volatile a0;
        s32 a3;
        void **walk;
        s32 flag;
        volatile s32 idx;
        void ** volatile items;
        s32 best;
        s32 bestval;
        s32 total;
        s32 flag2;
        s32 tmp;
        u16 * volatile counter;
        s32 d;
    } l;
    u8 buf[52];

    l.a0 = arg0;
    arg4 = arg4;
    l.flag2 = 0;
    l.total = 0;
    n = *(volatile s32 *)&l.flag2;
    l.bestval = n - 1;
    l.best = n - 1;
    p = l.a0;
    *(volatile s32 *)&l.a3 = arg3;
    sub = M2C_FIELD(p, void **, 4);
    l.items = M2C_FIELD(sub, void ***, 4);
    l.idx = 1;
    if (M2C_FIELD(sub, s32 *, 8) > 1) {
        l.walk = (void **)((u8 *)l.items + 4);
        p = l.a0;
        l.counter = (u16 *)p;
        l.counter = (u16 *)((u8 *)p + 28);
        while (1) {
            var_r7 = 0;
            l.flag = var_r7;
            item = *l.walk;
            if (M2C_FIELD(item, s32 *, 16) == 1) goto next;
            sub = M2C_FIELD(item, void **, 56);
            if (sub != NULL) {
                if (M2C_FIELD(sub, s32 *, 24) != 4) goto next;
            }
            action_pick_category_from_query(item);
            cat = M2C_FIELD(item, s32 *, 68);
            if (cat == 30) goto next;
            size = (u8)M2C_FIELD(M2C_FIELD(item, void **, 32), s32 *, 8);
            if (size == 0) goto next;
            if (M2C_FIELD(item, u8 *, 77) != 0) {
                if (size == 0) l.flag2 = 1;
                goto next;
            }
        block_15:
            if (l.a3 != 34 && cat != 34) {
                if (l.a3 != cat) goto next;
                l.flag = 1;
            }
            if (arg4 == 0) goto block_27;
            if (M2C_FIELD(arg2, u8 *, 4) != M2C_FIELD(&data_02158abc, u8 *, 4)) goto block_16;
            if (M2C_FIELD(arg2, u8 *, 5) == M2C_FIELD(&data_02158abc, u8 *, 5)) goto block_27;
        block_16:
            action_pick_target_pos_from_queried_unit(buf + 20, item);
            if (M2C_FIELD(buf, u8 *, 24) != M2C_FIELD(&data_02158abc, u8 *, 4)) goto block_17;
            if (M2C_FIELD(buf, u8 *, 25) != M2C_FIELD(&data_02158abc, u8 *, 5)) goto block_17;
            if ((u8)M2C_FIELD(M2C_FIELD(item, void **, 32), s32 *, 8) != 0) goto next;
            goto block_27;
        block_17:
            M2C_FIELD(buf, u8 *, 2) = (u8)M2C_FIELD(item, u8 *, 52);
            M2C_FIELD(buf, u8 *, 3) = (u8)M2C_FIELD(item, u8 *, 53);
            l.tmp = func_0208727c(buf + 2);
            if (l.tmp == 0) goto next;
            func_020f2bd4(buf + 4, arg2);
            if (func_0209ec54(l.tmp, buf + 4) == 0) {
                var_r0 = 1;
            } else {
                var_r0 = 0;
            }
            if (var_r0 != 0) goto next;
        block_27:
            ret = func_0209b6f4(item);
            if (l.flag != 0 || ret != 0) {
                if (ret == 0) *l.counter = *l.counter + 1;
                var_r7 = var_r7 + (u8)M2C_FIELD(M2C_FIELD(item, void **, 32), s32 *, 8);
                if (var_r7 < arg1) goto block_28;
                action_pick_target_pos_from_queried_unit(buf + 12, item);
                l.d = func_0211acdc(M2C_FIELD(buf, u8 *, 16) - M2C_FIELD(arg2, u8 *, 4));
                bestd = (u16)(l.d + func_0211acdc(M2C_FIELD(buf, u8 *, 17) - M2C_FIELD(arg2, u8 *, 5)));
                if (l.best < 0 || bestd < l.best) {
                    n = M2C_FIELD(item, s32 *, 48);
                    l.best = bestd;
                    l.bestval = n;
                }
            }
            goto block_36;
        block_28:
            squad_transfer_targets_to_command(l.a0, 0, M2C_FIELD(item, s32 *, 48));
            break;
        block_36:
            l.total = l.total + var_r7;
            if (l.total >= arg1) break;
        next:
            l.walk++;
            l.idx++;
            n = M2C_FIELD(M2C_FIELD(l.a0, void **, 4), s32 *, 8);
            if (l.idx >= n) break;
        }
    }
end_loop:
    if (l.best >= 0) return l.bestval;
    if ((u8)M2C_FIELD(M2C_FIELD(*l.items, void **, 32), s32 *, 8) != 0) {
        n = 0;
        func_020ec5a8(buf + 28, 1);
    loop_43:
        func_020ec964(buf, M2C_FIELD(*l.items, void **, 32), 0);
        func_020ec8dc(buf + 28, *(Vec2b *)buf);
        n++;
        if (n >= arg1) goto block_44;
        if ((u8)M2C_FIELD(M2C_FIELD(*l.items, void **, 32), s32 *, 8) != 0) goto loop_43;
    block_44:
        if (n > 0) l.bestval = ai_group_summon_other_team_squad(l.a0, buf + 28);
        func_020ec728(buf + 28);
    }
    if (l.flag2 != 0) {
        p = func_020873c4();
        ai_group_prune_squad_refs(l.a0, *(Vec2b *)p);
    }
    return l.bestval;
}

/* AI unit-node effect vtable slot 0: no-op placeholder, never does any work.
 * NOTE (same execution): identical empty body to the *_slot_00 no-op hooks on the
 * other AI effect vtables (e.g. ai_effect_base_slot_00). */
void user_resource_squad_manager_slot_00(void) {
}

/* Initializes a user-squad object: installs its vtables, resets state and command
 * fields, copies the current ref's selector bytes and an empty action descriptor,
 * then allocates the entity-ref and command collections.
 * Same execution as other_team_squad_construct (byte-identical construction). */
void *user_squad_construct(void *squad, s32 id, s32 argument) {
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *get_current_ref();
    u8 *get_item_team_ref_color(s32);
    void *pair_vec_init(void *, M2C_UNK);
    void *gfx_list_init(void *, M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK copy_byte_board_pos(void *, void *);
    extern M2C_UNK g_list_item_vtable;
    extern M2C_UNK user_squad_vtable;
    extern M2C_UNK data_0214b918;
    extern M2C_UNK empty_action_desc;
    u8 actionA[8];
    u8 actionB[8];
    void *currentRef;
    void *refPairVec;
    void *commandList;

    M2C_FIELD(squad, M2C_UNK **, 0) = &g_list_item_vtable;
    M2C_FIELD(squad, s32 *, 4) = 0;
    M2C_FIELD(squad, M2C_UNK **, 0) = &user_squad_vtable;
    M2C_FIELD(squad, s32 *, 8) = 0;
    M2C_FIELD(squad, s16 *, 12) = 0;
    M2C_FIELD(squad, s8 *, 14) = 0;
    M2C_FIELD(squad, s32 *, (u32)SQUAD_STATE) = 12;
    M2C_FIELD(squad, s32 *, SQUAD_STATE_ALT) = 12;
    M2C_FIELD(squad, s32 *, 24) = 0;
    M2C_FIELD(squad, s8 *, 28) = 0;
    M2C_FIELD(squad, s32 *, SQUAD_ID) = id;
    M2C_FIELD(squad, s8 *, 44) = 0;
    M2C_FIELD(squad, s32 *, SQUAD_ARG) = argument;
    currentRef = get_current_ref();
    M2C_FIELD(squad, u8 *, SQUAD_REF_BYTE_A) = (u8)M2C_FIELD(currentRef, u8 *, 0);
    M2C_FIELD(squad, u8 *, SQUAD_REF_BYTE_B) = (u8)M2C_FIELD(currentRef, u8 *, 1);
    M2C_FIELD(squad, s32 *, 56) = 0;
    M2C_FIELD(squad, s32 *, 64) = 0;
    M2C_FIELD(squad, s32 *, 68) = 34;
    M2C_FIELD(squad, s32 *, 72) = 20;
    M2C_FIELD(squad, s8 *, 77) = 0;
    M2C_FIELD(squad, s8 *, 78) = 1;
    M2C_FIELD(squad, s8 *, 79) = 0;
    M2C_FIELD(squad, s32 *, 80) = 75;
    M2C_FIELD(squad, s32 *, 84) = 0;
    M2C_FIELD(squad, s32 *, 88) = 0;
    M2C_FIELD(squad, s8 *, 92) = 0;
    M2C_FIELD(squad, s8 *, 93) = 0;
    M2C_FIELD(squad, s32 *, 96) = -1;
    M2C_FIELD(squad, s8 *, 100) = 0;
    copy_byte_board_pos(&actionA, &empty_action_desc);
    copy_byte_board_pos(squad + SQUAD_ACTION_A, &actionA);
    copy_byte_board_pos(&actionB, &empty_action_desc);
    copy_byte_board_pos(squad + SQUAD_ACTION_B, &actionB);
    pair_vec_init(squad + SQUAD_WAYPOINTS, 1);
    M2C_FIELD(squad, s16 *, SQUAD_SELECTED) = 0;
    M2C_FIELD(squad, s8 *, SQUAD_COUNT) = 6;
    M2C_FIELD(squad, u8 *, SQUAD_ITEM_COLOR) = (u8)*get_item_team_ref_color(id);
    refPairVec = effect_alloc(24, &data_0214b918, 75);
    if (refPairVec != NULL) {
        refPairVec = pair_vec_init(refPairVec, 1);
    }
    M2C_FIELD(squad, void **, SQUAD_ENTITY_REFS) = refPairVec;
    commandList = effect_alloc(36, &data_0214b918, 76);
    if (commandList != NULL) {
        commandList = gfx_list_init(commandList, &data_0214b918, 76, 1);
    }
    M2C_FIELD(squad, void **, SQUAD_COMMANDS) = commandList;
    return squad;
}

/* Initializes an other-team command squad: installs its two vtables, resets state and
 * command fields, copies the current ref's selector bytes and an empty action descriptor,
 * then allocates the entity-ref and command collections.
 * NOTE (same execution): user_squad_construct runs byte-for-byte the same construction;
 * the two constructors differ only in the object their callers hand them. */
void *other_team_squad_construct(void *squad, s32 id, s32 argument) {
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *get_current_ref();
    u8 *get_item_team_ref_color(s32);
    void *pair_vec_init(void *, M2C_UNK);
    void *gfx_list_init(void *, M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK copy_byte_board_pos(void *, void *);
    extern M2C_UNK g_list_item_vtable;
    extern M2C_UNK user_squad_vtable;
    extern M2C_UNK data_0214b918;
    extern M2C_UNK empty_action_desc;
    u8 actionA[8];
    u8 actionB[8];
    void *currentRef;
    void *refPairVec;
    void *commandList;

    M2C_FIELD(squad, M2C_UNK **, 0) = &g_list_item_vtable;
    M2C_FIELD(squad, s32 *, 4) = 0;
    M2C_FIELD(squad, M2C_UNK **, 0) = &user_squad_vtable;
    M2C_FIELD(squad, s32 *, 8) = 0;
    M2C_FIELD(squad, s16 *, 12) = 0;
    M2C_FIELD(squad, s8 *, 14) = 0;
    M2C_FIELD(squad, s32 *, (u32)SQUAD_STATE) = 12;
    M2C_FIELD(squad, s32 *, SQUAD_STATE_ALT) = 12;
    M2C_FIELD(squad, s32 *, 24) = 0;
    M2C_FIELD(squad, s8 *, 28) = 0;
    M2C_FIELD(squad, s32 *, SQUAD_ID) = id;
    M2C_FIELD(squad, s8 *, 44) = 0;
    M2C_FIELD(squad, s32 *, SQUAD_ARG) = argument;
    currentRef = get_current_ref();
    M2C_FIELD(squad, u8 *, SQUAD_REF_BYTE_A) = (u8)M2C_FIELD(currentRef, u8 *, 0);
    M2C_FIELD(squad, u8 *, SQUAD_REF_BYTE_B) = (u8)M2C_FIELD(currentRef, u8 *, 1);
    M2C_FIELD(squad, s32 *, 56) = 0;
    M2C_FIELD(squad, s32 *, 64) = 0;
    M2C_FIELD(squad, s32 *, 68) = 34;
    M2C_FIELD(squad, s32 *, 72) = 20;
    M2C_FIELD(squad, s8 *, 77) = 0;
    M2C_FIELD(squad, s8 *, 78) = 1;
    M2C_FIELD(squad, s8 *, 79) = 0;
    M2C_FIELD(squad, s32 *, 80) = 75;
    M2C_FIELD(squad, s32 *, 84) = 0;
    M2C_FIELD(squad, s32 *, 88) = 0;
    M2C_FIELD(squad, s8 *, 92) = 0;
    M2C_FIELD(squad, s8 *, 93) = 0;
    M2C_FIELD(squad, s32 *, 96) = -1;
    M2C_FIELD(squad, s8 *, 100) = 0;
    copy_byte_board_pos(&actionA, &empty_action_desc);
    copy_byte_board_pos(squad + SQUAD_ACTION_A, &actionA);
    copy_byte_board_pos(&actionB, &empty_action_desc);
    copy_byte_board_pos(squad + SQUAD_ACTION_B, &actionB);
    pair_vec_init(squad + SQUAD_WAYPOINTS, 1);
    M2C_FIELD(squad, s16 *, SQUAD_SELECTED) = 0;
    M2C_FIELD(squad, s8 *, SQUAD_COUNT) = 6;
    M2C_FIELD(squad, u8 *, SQUAD_ITEM_COLOR) = (u8)*get_item_team_ref_color(id);
    refPairVec = effect_alloc(24, &data_0214b918, 75);
    if (refPairVec != NULL) {
        refPairVec = pair_vec_init(refPairVec, 1);
    }
    M2C_FIELD(squad, void **, SQUAD_ENTITY_REFS) = refPairVec;
    commandList = effect_alloc(36, &data_0214b918, 76);
    if (commandList != NULL) {
        commandList = gfx_list_init(commandList, &data_0214b918, 76, 1);
    }
    M2C_FIELD(squad, void **, SQUAD_COMMANDS) = commandList;
    return squad;
}

/* Tears down a user squad's owned resources in place without freeing the object:
 * restores the base user_squad vtable, drops the target unit's refcount, destroys
 * and frees the cached effect, clears target tracking, drains the command list
 * and releases the entity-ref and waypoint lists. The caller frees the squad.
 * SAME EXECUTION: byte-identical to user_army_squad_teardown; user_squad_destroy
 * runs this teardown plus a final effect_free(squad). */
void *user_squad_teardown(void *squad) {
    void effect_free(void *);
    void user_job_action_base_destroy(void *);
    void *resolve_unit_target(s32);
    u8 unit_update_target_tracking(void *, u8);
    void array_entity_ref_slot_00(void *);
    void entity_ref_list_clear(void *);
    s32 pair_vec_is_empty(void *);
    void *array_s32_erase_at(void *, s32);
    extern M2C_UNK user_squad_vtable;
    void *targetUnit;
    VTableEffect *currentEffect;
    VTableEffect *command;

    *(M2C_UNK **)squad = &user_squad_vtable;
    targetUnit = resolve_unit_target((s32)squad);
    if (targetUnit != NULL)
        *(s32 *)((u8 *)targetUnit + UNIT_TARGET_REFCOUNT) += 20;
    currentEffect = *(VTableEffect **)((u8 *)squad + SQUAD_CURRENT_EFFECT);
    if (currentEffect != NULL) {
        if (currentEffect->state != 4) {
            currentEffect->state = 3;
            (*(VTableEffect **)((u8 *)squad + SQUAD_CURRENT_EFFECT))->vtable->destroy(*(VTableEffect **)((u8 *)squad + SQUAD_CURRENT_EFFECT));
        }
        currentEffect = *(VTableEffect **)((u8 *)squad + SQUAD_CURRENT_EFFECT);
        if (currentEffect != NULL) {
            user_job_action_base_destroy(currentEffect);
            effect_free(currentEffect);
        }
    }
    *(void **)((u8 *)squad + SQUAD_CURRENT_EFFECT) = NULL;
    if (*(u8 *)((u8 *)squad + SQUAD_TARGET_TRACK_FLAG) != 0)
        unit_update_target_tracking(squad, 0);
    while (pair_vec_is_empty(*(void **)((u8 *)squad + SQUAD_COMMANDS)) == 0) {
        command = array_s32_erase_at(*(void **)((u8 *)squad + SQUAD_COMMANDS), 0);
        if (command != NULL)
            command->vtable->destroy(command);
    }
    entity_ref_list_clear(*(void **)((u8 *)squad + SQUAD_ENTITY_REFS));
    if (*(VTableEffect **)((u8 *)squad + SQUAD_ENTITY_REFS) != NULL)
        (*(VTableEffect **)((u8 *)squad + SQUAD_ENTITY_REFS))->vtable->destroy(*(VTableEffect **)((u8 *)squad + SQUAD_ENTITY_REFS));
    if (*(VTableEffect **)((u8 *)squad + SQUAD_COMMANDS) != NULL)
        (*(VTableEffect **)((u8 *)squad + SQUAD_COMMANDS))->vtable->destroy(*(VTableEffect **)((u8 *)squad + SQUAD_COMMANDS));
    *(void **)((u8 *)squad + SQUAD_ENTITY_REFS) = NULL;
    *(void **)((u8 *)squad + SQUAD_COMMANDS) = NULL;
    array_entity_ref_slot_00((u8 *)squad + SQUAD_WAYPOINTS);
    return squad;
}

/* Bind a group's squad to a unit order: store the squad pointer and copy the
 * squad's manager/team id into the order's squad id field. */
void unit_order_bind_squad(void *order, s32 *squad) {
    M2C_FIELD(order, s32 **, UNIT_ORDER_SQUAD) = squad;
    M2C_FIELD(order, s32 *, SQUAD_ID) = (s32)*squad;
}

/* Submit a command to a squad: copy the order's action type into the squad's action
 * category, store the lifetime, derive the command state (and stale-ref flag for
 * category 30) from that category, clear the selection counter, store the priority,
 * bump the global submission count and enqueue the order as a pending effect.
 * NOTE (same execution): no byte-identical twin of this submit path is known; the
 * make_move_order + submit_command pair is shared by several AI order paths. */
void submit_command(void *squad, void *order, s8 priority, s32 lifetime) {
    M2C_UNK query_enqueue_pending_effect(void *);
    extern s32 g_submitted_command_count;
    s32 category;

    M2C_FIELD(squad, s32 *, ACTION_CATEGORY) = (s32)M2C_FIELD(order, s32 *, PRIORITY_ACTION_TYPE);
    M2C_FIELD(squad, s32 *, SQUAD_LIFETIME) = lifetime;
    category = M2C_FIELD(squad, s32 *, ACTION_CATEGORY);
    switch (category) { /* irregular */
    case ACTION_CAT_22:
        M2C_FIELD(squad, s32 *, SQUAD_STATE) = 7;
        break;
    case ACTION_CAT_19:
    case ACTION_CAT_20:
        M2C_FIELD(squad, s32 *, SQUAD_STATE) = 6;
        break;
    case ACTION_CAT_30:
        M2C_FIELD(squad, s32 *, SQUAD_STATE) = 4;
        M2C_FIELD(squad, s8 *, SQUAD_STALE_REF_FLAG) = 1;
        break;
    }
    M2C_FIELD(squad, s16 *, SQUAD_SELECTED) = 0;
    M2C_FIELD(squad, s8 *, SQUAD_PRIORITY) = priority;
    g_submitted_command_count += 1;
    query_enqueue_pending_effect(order);
}

/* Tears down a user squad: releases its target-unit link, destroys the effect cached at
 * SQUAD_CURRENT_EFFECT, drains the command gfx_list and frees the entity-ref pair_vec,
 * clears the waypoint pair_vec and finally frees the squad itself.
 * NOTE (same execution): user_squad_teardown and user_army_squad_teardown run this same teardown;
 * this is the only variant that also frees the squad object at the end. */
void *user_squad_destroy(void *squad) {
    void effect_free(void *);
    void user_job_action_base_destroy(void *);
    void *resolve_unit_target(s32);
    u8 unit_update_target_tracking(void *, u8);
    void array_entity_ref_slot_00(void *);
    void entity_ref_list_clear(void *);
    s32 pair_vec_is_empty(void *);
    void *array_s32_erase_at(void *, s32);
    extern M2C_UNK user_squad_vtable;
    void *targetUnit;
    VTableEffect *currentEffect;

    *(M2C_UNK **)squad = &user_squad_vtable;
    targetUnit = resolve_unit_target((s32)squad);
    if (targetUnit != NULL) {
        *(s32 *)((u8 *)targetUnit + UNIT_TARGET_REFCOUNT) += 20;
    }
    currentEffect = *(VTableEffect **)((u8 *)squad + SQUAD_CURRENT_EFFECT);
    if (currentEffect != NULL) {
        if (currentEffect->state != 4) {
            currentEffect->state = 3;
            (*(VTableEffect **)((u8 *)squad + SQUAD_CURRENT_EFFECT))->vtable->destroy(*(VTableEffect **)((u8 *)squad + SQUAD_CURRENT_EFFECT));
        }
        currentEffect = *(VTableEffect **)((u8 *)squad + SQUAD_CURRENT_EFFECT);
        if (currentEffect != NULL) {
            user_job_action_base_destroy(currentEffect);
            effect_free(currentEffect);
        }
    }
    *(void **)((u8 *)squad + SQUAD_CURRENT_EFFECT) = NULL;
    if (*(u8 *)((u8 *)squad + SQUAD_TARGET_TRACK_FLAG) != 0) {
        unit_update_target_tracking(squad, 0);
    }
    while (pair_vec_is_empty(*(void **)((u8 *)squad + SQUAD_COMMANDS)) == 0) {
        VTableEffect *command = array_s32_erase_at(*(void **)((u8 *)squad + SQUAD_COMMANDS), 0);
        if (command != NULL) {
            command->vtable->destroy(command);
        }
    }
    entity_ref_list_clear(*(void **)((u8 *)squad + SQUAD_ENTITY_REFS));
    if (*(VTableEffect **)((u8 *)squad + SQUAD_ENTITY_REFS) != NULL) {
        (*(VTableEffect **)((u8 *)squad + SQUAD_ENTITY_REFS))->vtable->destroy(*(VTableEffect **)((u8 *)squad + SQUAD_ENTITY_REFS));
    }
    if (*(VTableEffect **)((u8 *)squad + SQUAD_COMMANDS) != NULL) {
        (*(VTableEffect **)((u8 *)squad + SQUAD_COMMANDS))->vtable->destroy(*(VTableEffect **)((u8 *)squad + SQUAD_COMMANDS));
    }
    *(void **)((u8 *)squad + SQUAD_ENTITY_REFS) = NULL;
    *(void **)((u8 *)squad + SQUAD_COMMANDS) = NULL;
    array_entity_ref_slot_00((u8 *)squad + SQUAD_WAYPOINTS);
    effect_free(squad);
    return squad;
}

/* Tear down a user-army squad's owned resources in place without freeing the object:
 * restore the base user_squad vtable, drop the target unit's refcount, destroy/free
 * the cached effect, clear target tracking, drain the command list and release the
 * entity-ref and waypoint lists.  The caller (user_army_squad_slot_01) frees the squad.
 * NOTE (same execution): byte-identical to user_squad_teardown; user_squad_destroy runs
 * the same teardown plus a final effect_free(squad).
 */
void *user_army_squad_teardown(void *squad) {
    void effect_free(void *);
    void user_job_action_base_destroy(void *);
    void *resolve_unit_target(s32);
    u8 unit_update_target_tracking(void *, u8);
    void array_entity_ref_slot_00(void *);
    void entity_ref_list_clear(void *);
    s32 pair_vec_is_empty(void *);
    void *array_s32_erase_at(void *, s32);
    extern M2C_UNK user_squad_vtable;
    void *targetUnit;
    VTableEffect *currentEffect;
    VTableEffect *command;

    *(M2C_UNK **)squad = &user_squad_vtable;
    targetUnit = resolve_unit_target((s32)squad);
    if (targetUnit != NULL)
        *(s32 *)((u8 *)targetUnit + UNIT_TARGET_REFCOUNT) += 20;
    currentEffect = *(VTableEffect **)((u8 *)squad + SQUAD_CURRENT_EFFECT);
    if (currentEffect != NULL) {
        if (currentEffect->state != 4) {
            currentEffect->state = 3;
            (*(VTableEffect **)((u8 *)squad + SQUAD_CURRENT_EFFECT))->vtable->destroy(*(VTableEffect **)((u8 *)squad + SQUAD_CURRENT_EFFECT));
        }
        currentEffect = *(VTableEffect **)((u8 *)squad + SQUAD_CURRENT_EFFECT);
        if (currentEffect != NULL) {
            user_job_action_base_destroy(currentEffect);
            effect_free(currentEffect);
        }
    }
    *(void **)((u8 *)squad + SQUAD_CURRENT_EFFECT) = NULL;
    if (*(u8 *)((u8 *)squad + SQUAD_TARGET_TRACK_FLAG) != 0)
        unit_update_target_tracking(squad, 0);
    while (pair_vec_is_empty(*(void **)((u8 *)squad + SQUAD_COMMANDS)) == 0) {
        command = array_s32_erase_at(*(void **)((u8 *)squad + SQUAD_COMMANDS), 0);
        if (command != NULL)
            command->vtable->destroy(command);
    }
    entity_ref_list_clear(*(void **)((u8 *)squad + SQUAD_ENTITY_REFS));
    if (*(VTableEffect **)((u8 *)squad + SQUAD_ENTITY_REFS) != NULL)
        (*(VTableEffect **)((u8 *)squad + SQUAD_ENTITY_REFS))->vtable->destroy(*(VTableEffect **)((u8 *)squad + SQUAD_ENTITY_REFS));
    if (*(VTableEffect **)((u8 *)squad + SQUAD_COMMANDS) != NULL)
        (*(VTableEffect **)((u8 *)squad + SQUAD_COMMANDS))->vtable->destroy(*(VTableEffect **)((u8 *)squad + SQUAD_COMMANDS));
    *(void **)((u8 *)squad + SQUAD_ENTITY_REFS) = NULL;
    *(void **)((u8 *)squad + SQUAD_COMMANDS) = NULL;
    array_entity_ref_slot_00((u8 *)squad + SQUAD_WAYPOINTS);
    return squad;
}

/* Same execution as the original: the only difference is where the scheduler places mov r6,#1. */
s32 func_0209b0c0(void *arg0, u32 arg1) {
    s32 func_0209b6f4(void *);
    M2C_UNK squad_transfer_targets_to_command(void *, M2C_UNK, s32);
    volatile u32 slots[2];
    s32 var_r0, var_r1;
    void *temp_r4;
    s32 var_r6;
    void **var_r5;
    void *temp_r2, *temp_r2_2;
    void **items;
    u16 old_val, next;
    slots[0] = arg1;
    temp_r2 = M2C_FIELD(arg0, void * volatile *, 4);
    items = M2C_FIELD(temp_r2, void ** volatile *, 4);
    var_r6 = 1;
    slots[1] = 0;
    if (M2C_FIELD(temp_r2, volatile s32 *, 8) > 1) {
        var_r5 = items + 1;
loop_2:
        temp_r4 = *var_r5;
        temp_r2_2 = M2C_FIELD(temp_r4, void **, 56);
        if (temp_r2_2 == NULL) {
            var_r0 = 0;
            var_r1 = 1;
            if (temp_r2_2 != NULL && M2C_FIELD(temp_r2_2, s32 *, 24) != 4) var_r1 = 0;
            if (var_r1 != 0 && M2C_FIELD(temp_r4, u8 *, 76) != 0) var_r0 = 1;
            if (var_r0 != 0 && func_0209b6f4(temp_r4) != 0) {
                next = M2C_FIELD(temp_r4, u16 *, 144);
                old_val = M2C_FIELD(temp_r4, volatile u16 *, 144);
                M2C_FIELD(temp_r4, u16 *, 144) = next + 1;
                if (old_val > slots[0]) {
                    squad_transfer_targets_to_command(arg0, 0, M2C_FIELD(temp_r4, s32 *, 48));
                    slots[1] = 1;
                    goto end;
                }
            }
        }
        var_r6++;
        var_r5++;
        if (var_r6 < M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 8)) goto loop_2;
    }
end:
    return slots[1];
}
