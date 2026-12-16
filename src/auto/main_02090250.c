/* 29 functions from 0x02090250 to 0x020910F4 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u8 x;
} One;
typedef struct {
    u8 x, y;
} Pair;

#pragma thumb on
void func_02090250(void *arg0) {
    s32 user_job_effects_ready(void *);
    s32 func_0209b6f4(void *);
    void *ai_order_marker_next_arrow(void *);
    void entity_ref_list_copy_ctor(void *, void *);
    s32 get_other_team_state(void);
    void get_selected_unit_resource(void *);
    void array_entity_ref_slot_00(void *);
    void *func_02005754(void *, void *, void *, void *, void *);
    void *make_construct_structure_order(void *, void *, void *, void *);
    void submit_command(void *, void *, s32, s32);
    u8 temp[32];
    void *obj, *node, *result;
    register u32 state;
    u8 value;
    M2C_FIELD(arg0, u16 *, 48)++;
    state = M2C_FIELD(arg0, u32 *, 24);
    switch (state) {
    case 0:
        if (M2C_FIELD(arg0, u16 *, 48) % 10 == 0)
            func_0208fdf4(arg0);
        if (user_job_effects_ready(arg0)) {
            obj = M2C_FIELD(arg0, void **, 4);
            if (M2C_FIELD(obj, s32 *, 16) != 7 && M2C_FIELD(obj, s32 *, 16) != 1) {
                if (M2C_FIELD(obj, void **, 56)) {
                    temp[2] = 7;
                    node = M2C_FIELD(obj, void **, 56);
                    if ((*(s32(**)(void *, u8 *))(*(u32 *)node))(node, temp + 2)) {
                        M2C_FIELD(obj, s32 *, 20) = M2C_FIELD(obj, s32 *, 16);
                        M2C_FIELD(obj, s32 *, 16) = temp[2];
                        M2C_FIELD(obj, u16 *, 12) = 0;
                    }
                } else {
                    M2C_FIELD(obj, s32 *, 16) = 7;
                    M2C_FIELD(obj, u16 *, 12) = 0;
                }
            }
            if (M2C_FIELD(arg0, s32 *, 24) != 1) {
                M2C_FIELD(arg0, u16 *, 48) = 0;
                M2C_FIELD(arg0, s32 *, 24) = 1;
            }
            M2C_FIELD(arg0, u16 *, 54) = 0;
            return;
        } else {
            obj = M2C_FIELD(arg0, void **, 4);
            if (M2C_FIELD(obj, s32 *, 16) != 2 && M2C_FIELD(obj, s32 *, 16) != 1) {
                if (M2C_FIELD(obj, void **, 56)) {
                    temp[1] = 2;
                    node = M2C_FIELD(obj, void **, 56);
                    if ((*(s32(**)(void *, u8 *))(*(u32 *)node))(node, temp + 1)) {
                        M2C_FIELD(obj, s32 *, 20) = M2C_FIELD(obj, s32 *, 16);
                        M2C_FIELD(obj, s32 *, 16) = temp[1];
                        M2C_FIELD(obj, u16 *, 12) = 0;
                    }
                } else {
                    M2C_FIELD(obj, s32 *, 16) = 2;
                    M2C_FIELD(obj, u16 *, 12) = 0;
                }
            }
            return;
        }
    case 1:
        if (M2C_FIELD(arg0, u16 *, 48) < 2)
            goto case_2;
        if (M2C_FIELD(arg0, u16 *, 48) % 20 == 0)
            func_0208fdf4(arg0);
        if (!func_0209b6f4(M2C_FIELD(arg0, void **, 4)))
            return;
        M2C_FIELD(arg0, u16 *, 54)++;
        if (M2C_FIELD(arg0, u16 *, 54) <= 2)
            return;
        if (M2C_FIELD(arg0, s32 *, 24) != 2) {
            M2C_FIELD(arg0, u16 *, 48) = 0;
            M2C_FIELD(arg0, s32 *, 24) = 2;
        }
        M2C_FIELD(arg0, u16 *, 54) = 0;
        return;
    case_2:
    case 2:
        if (M2C_FIELD(arg0, u16 *, 48) < 2)
            break;
        if (!func_0209b6f4(M2C_FIELD(arg0, void **, 4)))
            goto case_4;
        M2C_FIELD(arg0, u16 *, 54)++;
        if (M2C_FIELD(arg0, u16 *, 54) > 2) {
            M2C_FIELD(arg0, u16 *, 54) = 0;
            obj = ai_order_marker_next_arrow(M2C_FIELD(arg0, void **, 20));
            if (obj) {
                M2C_FIELD(arg0, u16 *, 56) = M2C_FIELD(obj, u16 *, 36);
                entity_ref_list_copy_ctor(temp + 8, M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 32));
                if (*(s32 *)(temp + 16) > 0) {
                    node = *(void **)(temp + 12);
                    *(Pair *)(temp + 3) = *(Pair *)node;
                    get_selected_unit_resource(temp + 3);
                    if (!get_other_team_state()) {
                        if (M2C_FIELD(arg0, s32 *, 24) != 4) {
                            M2C_FIELD(arg0, u16 *, 48) = 0;
                            M2C_FIELD(arg0, s32 *, 24) = 4;
                        }
                        array_entity_ref_slot_00(temp + 8);
                        return;
                    }
                    node = M2C_FIELD(obj, void **, 32);
                    value = M2C_FIELD(M2C_FIELD(node, void **, 8), u8 *, 92);
                    result = 0;
                    switch (M2C_FIELD(obj, s32 *, 28)) {
                    case 19:
                        result = func_02005754(M2C_FIELD(obj, void **, 8), temp + 8, node, (u8 *)obj + 12, (u8 *)obj + 20);
                        break;
                    case 20:
                        result = make_construct_structure_order(M2C_FIELD(obj, void **, 8), temp + 8, node, (u8 *)obj + 12);
                        break;
                    }
                    submit_command(M2C_FIELD(arg0, void **, 4), result, 1, value);
                    if (M2C_FIELD(arg0, s32 *, 24) != 1) {
                        M2C_FIELD(arg0, u16 *, 48) = 0;
                        M2C_FIELD(arg0, s32 *, 24) = 1;
                    }
                    array_entity_ref_slot_00(temp + 8);
                    return;
                }
            }
            if (M2C_FIELD(arg0, s32 *, 24) != 4) {
                M2C_FIELD(arg0, u16 *, 48) = 0;
                M2C_FIELD(arg0, s32 *, 24) = 4;
            }
        } else
            return;
    case 3:
        obj = M2C_FIELD(arg0, void **, 4);
        if (M2C_FIELD(obj, s32 *, 16) != 3 && M2C_FIELD(obj, s32 *, 16) != 1) {
            if (M2C_FIELD(obj, void **, 56)) {
                temp[0] = 3;
                node = M2C_FIELD(obj, void **, 56);
                if ((*(s32(**)(void *, u8 *))(*(u32 *)node))(node, temp)) {
                    M2C_FIELD(obj, s32 *, 20) = M2C_FIELD(obj, s32 *, 16);
                    M2C_FIELD(obj, s32 *, 16) = temp[0];
                    M2C_FIELD(obj, u16 *, 12) = 0;
                }
            } else {
                M2C_FIELD(obj, s32 *, 16) = 3;
                M2C_FIELD(obj, u16 *, 12) = 0;
            }
        }
        return;
    case_4:
    case 4:
        if (M2C_FIELD(arg0, u16 *, 48) > 200) {
            if (M2C_FIELD(arg0, s32 *, 24) == 4)
                goto timeout;
            M2C_FIELD(arg0, u16 *, 48) = 0;
            M2C_FIELD(arg0, s32 *, 24) = 4;
        }
        break;
    timeout:
        if (state != 4) {
            M2C_FIELD(arg0, u16 *, 48) = 0;
            M2C_FIELD(arg0, s32 *, 24) = 4;
        }
        break;
    }
}

#pragma thumb on
/* Same execution as the matched func_02090250 and user_job_contract_build_slot_00
 * in this file: the same tick/state machine (10/20-tick refresh, 200-tick
 * timeout, action changes through the callback at +56), differing only in
 * which slot's callback the state machine drives. */
void user_job_contract_build_slot_01(void *arg0) {
    s32 user_job_effects_ready(void *);
    s32 func_0209b6f4(void *);
    void *ai_order_marker_next_arrow(void *);
    void entity_ref_list_copy_ctor(void *, void *);
    s32 func_020875c8(void);
    void func_02087390(void *);
    void array_entity_ref_slot_00(void *);
    void *func_02005754(void *, void *, void *, void *, void *);
    void *make_construct_structure_order(void *, void *, void *, void *);
    void func_0209b598(void *, void *, s32, s32);
    u8 temp[32];
    void *obj, *node, *result;
    register u32 state;
    u8 value;
    M2C_FIELD(arg0, u16 *, 48)++;
    state = M2C_FIELD(arg0, u32 *, 24);
    switch (state) {
    case 0:
        if (M2C_FIELD(arg0, u16 *, 48) % 10 == 0)
            func_0208fdf4(arg0);
        if (user_job_effects_ready(arg0)) {
            obj = M2C_FIELD(arg0, void **, 4);
            if (M2C_FIELD(obj, s32 *, 16) != 7 && M2C_FIELD(obj, s32 *, 16) != 1) {
                if (M2C_FIELD(obj, void **, 56)) {
                    temp[2] = 7;
                    node = M2C_FIELD(obj, void **, 56);
                    if ((*(s32(**)(void *, u8 *))(*(u32 *)node))(node, temp + 2)) {
                        M2C_FIELD(obj, s32 *, 20) = M2C_FIELD(obj, s32 *, 16);
                        M2C_FIELD(obj, s32 *, 16) = temp[2];
                        M2C_FIELD(obj, u16 *, 12) = 0;
                    }
                } else {
                    M2C_FIELD(obj, s32 *, 16) = 7;
                    M2C_FIELD(obj, u16 *, 12) = 0;
                }
            }
            if (M2C_FIELD(arg0, s32 *, 24) != 1) {
                M2C_FIELD(arg0, u16 *, 48) = 0;
                M2C_FIELD(arg0, s32 *, 24) = 1;
            }
            M2C_FIELD(arg0, u16 *, 54) = 0;
            return;
        } else {
            obj = M2C_FIELD(arg0, void **, 4);
            if (M2C_FIELD(obj, s32 *, 16) != 2 && M2C_FIELD(obj, s32 *, 16) != 1) {
                if (M2C_FIELD(obj, void **, 56)) {
                    temp[1] = 2;
                    node = M2C_FIELD(obj, void **, 56);
                    if ((*(s32(**)(void *, u8 *))(*(u32 *)node))(node, temp + 1)) {
                        M2C_FIELD(obj, s32 *, 20) = M2C_FIELD(obj, s32 *, 16);
                        M2C_FIELD(obj, s32 *, 16) = temp[1];
                        M2C_FIELD(obj, u16 *, 12) = 0;
                    }
                } else {
                    M2C_FIELD(obj, s32 *, 16) = 2;
                    M2C_FIELD(obj, u16 *, 12) = 0;
                }
            }
            return;
        }
    case 1:
        if (M2C_FIELD(arg0, u16 *, 48) < 2)
            goto case_2;
        if (M2C_FIELD(arg0, u16 *, 48) % 20 == 0)
            func_0208fdf4(arg0);
        if (!func_0209b6f4(M2C_FIELD(arg0, void **, 4)))
            return;
        M2C_FIELD(arg0, u16 *, 54)++;
        if (M2C_FIELD(arg0, u16 *, 54) <= 2)
            return;
        if (M2C_FIELD(arg0, s32 *, 24) != 2) {
            M2C_FIELD(arg0, u16 *, 48) = 0;
            M2C_FIELD(arg0, s32 *, 24) = 2;
        }
        M2C_FIELD(arg0, u16 *, 54) = 0;
        return;
    case_2:
    case 2:
        if (M2C_FIELD(arg0, u16 *, 48) < 2)
            break;
        if (!func_0209b6f4(M2C_FIELD(arg0, void **, 4)))
            goto case_4;
        M2C_FIELD(arg0, u16 *, 54)++;
        if (M2C_FIELD(arg0, u16 *, 54) > 2) {
            M2C_FIELD(arg0, u16 *, 54) = 0;
            obj = ai_order_marker_next_arrow(M2C_FIELD(arg0, void **, 20));
            if (obj) {
                M2C_FIELD(arg0, u16 *, 56) = M2C_FIELD(obj, u16 *, 36);
                entity_ref_list_copy_ctor(temp + 8, M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 32));
                if (*(s32 *)(temp + 16) > 0) {
                    node = *(void **)(temp + 12);
                    *(Pair *)(temp + 3) = *(Pair *)node;
                    func_02087390(temp + 3);
                    if (!func_020875c8()) {
                        if (M2C_FIELD(arg0, s32 *, 24) != 4) {
                            M2C_FIELD(arg0, u16 *, 48) = 0;
                            M2C_FIELD(arg0, s32 *, 24) = 4;
                        }
                        array_entity_ref_slot_00(temp + 8);
                        return;
                    }
                    node = M2C_FIELD(obj, void **, 32);
                    value = M2C_FIELD(M2C_FIELD(node, void **, 8), u8 *, 92);
                    result = 0;
                    switch (M2C_FIELD(obj, s32 *, 28)) {
                    case 19:
                        result = func_02005754(M2C_FIELD(obj, void **, 8), temp + 8, node, (u8 *)obj + 12, (u8 *)obj + 20);
                        break;
                    case 20:
                        result = make_construct_structure_order(M2C_FIELD(obj, void **, 8), temp + 8, node, (u8 *)obj + 12);
                        break;
                    }
                    func_0209b598(M2C_FIELD(arg0, void **, 4), result, 1, value);
                    if (M2C_FIELD(arg0, s32 *, 24) != 1) {
                        M2C_FIELD(arg0, u16 *, 48) = 0;
                        M2C_FIELD(arg0, s32 *, 24) = 1;
                    }
                    array_entity_ref_slot_00(temp + 8);
                    return;
                }
            }
            if (M2C_FIELD(arg0, s32 *, 24) != 4) {
                M2C_FIELD(arg0, u16 *, 48) = 0;
                M2C_FIELD(arg0, s32 *, 24) = 4;
            }
        } else
            return;
    case 3:
        obj = M2C_FIELD(arg0, void **, 4);
        if (M2C_FIELD(obj, s32 *, 16) != 3 && M2C_FIELD(obj, s32 *, 16) != 1) {
            if (M2C_FIELD(obj, void **, 56)) {
                temp[0] = 3;
                node = M2C_FIELD(obj, void **, 56);
                if ((*(s32(**)(void *, u8 *))(*(u32 *)node))(node, temp)) {
                    M2C_FIELD(obj, s32 *, 20) = M2C_FIELD(obj, s32 *, 16);
                    M2C_FIELD(obj, s32 *, 16) = temp[0];
                    M2C_FIELD(obj, u16 *, 12) = 0;
                }
            } else {
                M2C_FIELD(obj, s32 *, 16) = 3;
                M2C_FIELD(obj, u16 *, 12) = 0;
            }
        }
        return;
    case_4:
    case 4:
        if (M2C_FIELD(arg0, u16 *, 48) > 200) {
            if (M2C_FIELD(arg0, s32 *, 24) == 4)
                goto timeout;
            M2C_FIELD(arg0, u16 *, 48) = 0;
            M2C_FIELD(arg0, s32 *, 24) = 4;
        }
        break;
    timeout:
        if (state != 4) {
            M2C_FIELD(arg0, u16 *, 48) = 0;
            M2C_FIELD(arg0, s32 *, 24) = 4;
        }
        break;
    }
}
/* Vtable slot 0 feasibility query for the contract-build job action: accept the
 * unconditional action kinds and, for the effects kind, require the work effects
 * to be ready and the action not already engaging; reject every other kind.
 * NOTE (same execution): user_job_defend_slot_00 and user_job_repair_slot_00 use
 * this same query shape with a different case set; no byte-identical twin. */
s32 user_job_contract_build_slot_00(void *action, u8 *kind) {
    s32 user_job_effects_ready(void *);
    switch (*kind) {
    case CONTRACT_BUILD_KIND_2:
        return 1;
    case CONTRACT_BUILD_KIND_EFFECTS:
        if (user_job_effects_ready(action) != 0 && M2C_FIELD(action, s32 *, UJ_ACTION_STATE) != UJ_STATE_ENGAGE) {
            return 1;
        }
        break;
    case CONTRACT_BUILD_KIND_7:
    case CONTRACT_BUILD_KIND_10:
    case CONTRACT_BUILD_KIND_11:
        return 1;
    case CONTRACT_BUILD_KIND_6:
        return 1;
    default:
        return 0;
    }
    return 0;
}

/* Contract-build user-job vtable slot 2: the action has no job-specific state to
 * serialize for this slot, so it always answers 0.
 * SAME EXECUTION: user_job_contract_build_slot_03 below, user_job_defend_slot_02
 * and user_job_defend_slot_03 in this file, and user_job_base_slot_02/_03
 * (main_0208F47C.c) are the same constant-zero queries. */
s32 user_job_contract_build_slot_02(void) {
    return 0;
}

/* Contract-build user-job vtable slot 3: like slot 2, the action has no
 * job-specific state for this slot, so it always answers 0.
 * SAME EXECUTION: user_job_contract_build_slot_02 above, user_job_defend_slot_02
 * and user_job_defend_slot_03 in this file, and user_job_base_slot_02/_03
 * (main_0208F47C.c) are the same constant-zero queries. */
s32 user_job_contract_build_slot_03(void) {
    return 0;
}

/* Contract-build user-job vtable slot 4: the action has no per-frame update
 * work of its own, so this handler does nothing.
 * SAME EXECUTION: every empty job-action update slot in this file and in
 * main_0208F47C.c (user_job_base_slot_04 and the job-specific slot 4s) is the
 * same no-op. */
void user_job_contract_build_slot_04(void) {
}

void *user_job_defend_action_init(void *action, u8 *jobKind, s32 withOptionalMarker) {
    void user_job_action_base_init(void *, One);
    void array_s32_push(void *, M2C_UNK);
    M2C_UNK effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK board_pos_registry_get(void);
    void *board_pos_registry_lookup(M2C_UNK, void *);
    extern u32 g_user_job_defend_vtable;
    extern u32 data_0214b6d8;
    extern u32 g_list_item_vtable;
    extern u32 data_0214b538;
    M2C_UNK marker;

    /* Initializes the defend job action: installs its state-machine vtable and two
     * (plus one optional) effect markers, then caches the unit's board position.
     * NOTE (same execution): the three marker-setup blocks are byte-identical apart
     * from the effect id and REQ_UNITS_FX_KIND; user_job_action_base_init is shared
     * by every job-action initializer. */
    user_job_action_base_init(action, *(One *)jobKind);
    M2C_FIELD(action, u32 *, USER_JOB_ACTION_VTABLE) = (u32)&g_user_job_defend_vtable;
    M2C_FIELD(action, u8 *, USER_JOB_ACTION_ACTIVE) = 0;
    M2C_FIELD(action, u32 *, USER_JOB_ACTION_PARAM) = DEFEND_JOB_PARAM;
    marker = effect_alloc(16, &data_0214b6d8, DEFEND_MARKER_FX_PRIMARY);
    if (marker != 0) {
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_VTABLE) = (u32)&g_list_item_vtable;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_PARENT) = 0;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_VTABLE) = (u32)&data_0214b538;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_TAIL_FLAG) = 0;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_KIND) = DEFEND_MARKER_KIND_PRIMARY;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_FLAG_A) = 1;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_FLAG_B) = 0;
    }
    array_s32_push(M2C_FIELD(action, void **, USER_JOB_ACTION_EFFECTS), marker);
    marker = effect_alloc(16, &data_0214b6d8, DEFEND_MARKER_FX_SECONDARY);
    if (marker != 0) {
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_VTABLE) = (u32)&g_list_item_vtable;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_PARENT) = 0;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_VTABLE) = (u32)&data_0214b538;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_TAIL_FLAG) = 0;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_KIND) = DEFEND_MARKER_KIND_SECONDARY;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_FLAG_A) = 1;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_FLAG_B) = 0;
    }
    array_s32_push(M2C_FIELD(action, void **, USER_JOB_ACTION_EFFECTS), marker);
    if (withOptionalMarker != 0) {
        marker = effect_alloc(16, &data_0214b6d8, DEFEND_MARKER_FX_OPTIONAL);
        if (marker != 0) {
            M2C_FIELD(marker, u32 *, REQ_UNITS_FX_VTABLE) = (u32)&g_list_item_vtable;
            M2C_FIELD(marker, u32 *, REQ_UNITS_FX_PARENT) = 0;
            M2C_FIELD(marker, u32 *, REQ_UNITS_FX_VTABLE) = (u32)&data_0214b538;
            M2C_FIELD(marker, u8 *, REQ_UNITS_FX_TAIL_FLAG) = 0;
            M2C_FIELD(marker, u32 *, REQ_UNITS_FX_KIND) = DEFEND_MARKER_KIND_OPTIONAL;
            M2C_FIELD(marker, u8 *, REQ_UNITS_FX_FLAG_A) = 1;
            M2C_FIELD(marker, u8 *, REQ_UNITS_FX_FLAG_B) = 0;
        }
        array_s32_push(M2C_FIELD(action, void **, USER_JOB_ACTION_EFFECTS), marker);
    }
    M2C_FIELD(action, u32 *, USER_JOB_ACTION_BOARD_POS) = (u32)board_pos_registry_lookup(board_pos_registry_get(), jobKind);
    return action;
}

/* Defend-job commit state-machine slot: resolve the job's target, copy its board
 * position into the scratch pair, plan the move order, then engage (state 1) when
 * the work effects are ready and the unit's target value is no greater than its
 * refreshed power. With no target it gives up with state 4.
 * NOTE (same execution): user_job_attack_slot_05 shares this resolve/plan/
 * effects-ready skeleton but also copies the target mode and tests team stock. */
void user_job_defend_slot_05(void *action) {
    s32 func_0208fdf4(void *);
    void user_job_plan_move_order(void *, void *, s32, s32);
    s32 resolve_unit_target(s32);
    void copy_byte_board_pos(void *, void *);
    s32 boardPos[2];
    void *target;
    void *unit;

    target = (void *)resolve_unit_target((s32)M2C_FIELD(action, void **, UJ_ACTION_UNIT));
    if (target != NULL) {
        copy_byte_board_pos(boardPos, (u8 *)target + UJ_RESOLVED_TARGET_POS);
        user_job_plan_move_order(action, boardPos, 0, 0);
        if (func_0208fdf4(action) != 0) {
            unit = M2C_FIELD(action, void **, UJ_ACTION_UNIT);
            if (M2C_FIELD(unit, u32 *, UJ_UNIT_TARGET_VALUE) <= M2C_FIELD(unit, u32 *, UJ_UNIT_POWER)) {
                M2C_FIELD(action, s32 *, UJ_ACTION_STATE) = UJ_STATE_ENGAGE;
            }
        }
        return;
    }
    M2C_FIELD(action, s32 *, UJ_ACTION_STATE) = UJ_STATE_NO_TARGET;
}

#pragma thumb on
void user_job_defend_slot_01(UserJob *a) {
    s32 user_job_effects_ready(void *);
    s32 func_0208fdf4(void *);
    s32 resolve_unit_target(s32);
    void copy_byte_board_pos(void *, void *);
    void sim_scatter_move_entity_command(void *, s32, void *);
    void *unit_find_tracking_effect(void *, s32);
    void func_0209c774(void *, s32);
    void squad_copy_refreshed_ref_pos(void *, void *);
    void *get_selected_unit(s32);
    void func_0209be0c(void *, void *);
    u8 *get_current_ref(void);
    s32 same_unit_ref(void *, u8 *);
    void user_army_squad_act_on_queried_unit(void *);
    s32 func_0209cf68(void *);
    void unit_cancel_targets(void *);
    extern u8 empty_action_desc[];
    s32 msg[2];       /* pair-record scratch passed to the message helpers */
    u8 scratch[8];    /* scratch for action codes and copied grid pairs */
    UserJobUnit *unit;
    void *info, *node;
    s32 ok;
    u32 state;

    /* Defend-job AI, slot 1.  Each call advances tick and runs the state at
     * state: 0 acquires a target, 1 tracks it, 2 waits for it, 3/4 wind down by
     * forcing the controlled unit back to action 1.  Action changes go through
     * the callback object at unit+56 when it exists.  Note the two identical
     * `action != 1` tests in case 4: the target emits both comparisons, so they
     * have the same execution.  same_unit_ref, used below to compare pair
     * records, executes identically to same_magic_influence_unit and same_query_unit. */
    a->tick++;
    state = a->state;
    switch (state) {
    case 0:
        if (a->tick == 1 || a->tick % 10 == 0)
            func_0208fdf4(a);
        unit = a->unit;
        if (unit->action != 2 && unit->action != 1) {
            info = unit->actionNode;
            if (info) {
                scratch[2] = 2;
                if ((*(s32(**)(void *, u8 *))(*(u32 *)unit->actionNode))(unit->actionNode, scratch + 2)) {
                    unit->prevAction = unit->action;
                    unit->action = scratch[2];
                    unit->actionTimer = 0;
                }
            } else {
                unit->action = 2;
                unit->actionTimer = 0;
            }
        }
        info = (void *)resolve_unit_target((s32)a->unit);
        if (user_job_effects_ready(a) && info && M2C_FIELD(info, u32 *, 40) <= M2C_FIELD(a->unit, u32 *, 88)) {
            unit = a->unit;
            if (unit->action != 7 && unit->action != 1) {
                node = unit->actionNode;
                if (node) {
                    scratch[1] = 7;
                    if ((*(s32(**)(void *, u8 *))(*(u32 *)unit->actionNode))(unit->actionNode, scratch + 1)) {
                        unit->prevAction = unit->action;
                        unit->action = scratch[1];
                        unit->actionTimer = 0;
                    }
                } else {
                    unit->action = 7;
                    unit->actionTimer = 0;
                }
            }
            if (a->state != 1)
                a->tick = 0;
            a->state = 1;
        }
        if ((a->tick + 1) % 8 == 0) {
            copy_byte_board_pos(msg, empty_action_desc);
            sim_scatter_move_entity_command(a->unit, 0, msg);
        }
        break;
    case 1:
        unit = a->unit;
        if (unit->action == 5)
            return;
        if (unit->action == 9) {
            if (unit->hasTarget) {
                info = unit_find_tracking_effect(unit, unit->targetIndex);
                if (info && M2C_FIELD(M2C_FIELD(info, void **, 56), s32 *, 8) > 0)
                    ok = 1;
                else
                    ok = 0;
                if (!ok) {
                    if (a->state != 2)
                        a->tick = 0;
                    a->state = 2;
                    goto next;
                }
            }
            if ((a->tick + 1) % 8 == 0) {
                copy_byte_board_pos(msg, empty_action_desc);
                sim_scatter_move_entity_command(a->unit, 0, msg);
            }
        }
    next:
        if (a->tick % 15 == 0)
            func_0209c774(a->unit, 1);
        if (a->tick % 4 == 0) {
            squad_copy_refreshed_ref_pos(scratch + 3, a->unit);
            *(Pair *)(scratch + 5) = *(Pair *)(scratch + 3);
            info = get_selected_unit((s32)(scratch + 5));
            if (info && M2C_FIELD(info, u16 *, 416) < 700)
                func_0209be0c(a->unit, scratch + 5);
            if (same_unit_ref(scratch + 5, get_current_ref()) == 0)
                ok = 1;
            else
                ok = 0;
            if (ok) {
                user_army_squad_act_on_queried_unit(a->unit);
                return;
            }
        } else if (a->tick % 3 == 0 && !func_0209cf68(a->unit) &&
                   M2C_FIELD(a->unit, s32 *, 16) == 11) {
            copy_byte_board_pos(msg, empty_action_desc);
            sim_scatter_move_entity_command(a->unit, 1, msg);
        }
        info = (void *)resolve_unit_target((s32)a->unit);
        if (info && a->tick % 30 == 0 && M2C_FIELD(info, u32 *, 40) >= M2C_FIELD(a->unit, u32 *, 88)) {
            if (a->state != 0)
                a->tick = 0;
            a->state = 0;
        }
        break;
    case 2:
        unit = a->unit;
        if (unit->hasTarget) {
            info = unit_find_tracking_effect(unit, unit->targetIndex);
            if (info && M2C_FIELD(M2C_FIELD(info, void **, 56), s32 *, 8) > 0)
                ok = 1;
            else
                ok = 0;
            if (ok) {
                if (a->state != 1)
                    a->tick = 0;
                a->state = 1;
            }
        } else {
            if (state != 1)
                a->tick = 0;
            a->state = 1;
        }
        if (a->tick % 12 == 0) {
            copy_byte_board_pos(msg, empty_action_desc);
            sim_scatter_move_entity_command(a->unit, 0, msg);
        }
        break;
    case 3:
        if (state != 4)
            a->tick = 0;
        a->state = 4;
        break;
    case 4:
        unit = a->unit;
        if (unit->action != 1 && unit->action != 1) {
            info = unit->actionNode;
            if (info) {
                scratch[0] = 1;
                if ((*(s32(**)(void *, u8 *))(*(u32 *)unit->actionNode))(unit->actionNode, scratch)) {
                    unit->action = scratch[0];
                    unit->actionTimer = 0;
                }
            } else {
                unit_cancel_targets(unit);
                unit->action = 1;
                unit->actionTimer = 0;
            }
        }
        break;
    }
}
s32 user_job_defend_slot_00(void *action, u8 *defend_kind) {
    s32 user_job_effects_ready(void *);

    /* Feasibility query for the defend action: most kinds are always allowed,
     * kind 3 is allowed once the action's work effects are ready, and kind 1
     * makes it give up (state 3); a unit already in mode 5 also passes.
     * NOTE (same execution): user_job_attack_slot_00 and
     * user_job_repair_slot_00 share this feasibility-query pattern with a
     * different case set; no byte-identical twin exists. */
    if (*defend_kind == 5) {
        return 1;
    }
    if (M2C_FIELD(M2C_FIELD(action, void **, UJ_ACTION_UNIT), s32 *, UJ_UNIT_MODE) == 5) {
        return 1;
    }
    switch (*defend_kind) {
    case 1:
        if (M2C_FIELD(action, s32 *, UJ_ACTION_STATE) != 3) {
            M2C_FIELD(action, s16 *, UJ_ACTION_TIMER) = 0;
        }
        M2C_FIELD(action, s32 *, UJ_ACTION_STATE) = 3;
        return 1;
    case 4:
        return 1;
    case 2:
        return 1;
    case 3:
        if (user_job_effects_ready(action) != 0 && M2C_FIELD(action, s32 *, UJ_ACTION_STATE) != 1) {
            return 1;
        }
        break;
    case 7:
    case 10:
    case 11:
        return 1;
    case 6:
        return 1;
    default:
        return 0;
    }
    return 0;
}

/* Defend user-job vtable slot 2: the defend action has no job-specific value to
 * report for this slot, so it always answers 0.
 * SAME EXECUTION: user_job_defend_slot_03 and user_job_contract_build_slot_02/_03
 * in this file, user_job_base_slot_02/_03 (main_0208F47C.c) and
 * user_job_base_can_apply (main_0208BD4C.c) are the same constant-zero query. */
s32 user_job_defend_slot_02(void) {
    return 0;
}

/* Defend-job vtable slot 3 (LoadState): the defend action persists no job-specific
 * state, so the load does nothing and reports success (0).
 * SAME EXECUTION: user_job_defend_slot_02 (the SaveState slot),
 * user_job_contract_build_slot_02/_03 in this file and user_job_base_slot_02/_03
 * (main_0208F47C.c) are all the same constant-zero handlers. */
s32 user_job_defend_slot_03(void) {
    return 0;
}

/* Defend user-job state-machine slot 4: the defend action has no per-frame work of
 * its own for this slot, so this handler does nothing.
 * SAME EXECUTION: user_job_base_slot_04 (main_0208F47C.c) and the other empty
 * slot-4 hooks user_job_attack_slot_04, user_job_attack_task_force_slot_04,
 * user_job_contract_build_slot_04, user_job_repair_slot_04, user_job_scout_slot_04
 * and user_units_required_slot_00 are identical empty bodies. */
void user_job_defend_slot_04(void) {
}

/* Creates the shared byte-keyed board-position registry: allocates its 36-byte
 * block, initialises it as a gfx list, and publishes it in g_board_pos_registry.
 * NOTE (same execution): func_02097518, key_config_ui_manager_create and
 * collection_manager_create use the same allocate-then-initialise-and-store
 * wrapper, differing only in the allocator tag and initializer called. */
void board_pos_registry_create(void) {
    M2C_UNK effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 board_pos_registry_init(s32);
    extern M2C_UNK g_board_pos_registry_file_tag;
    extern s32 g_board_pos_registry;
    s32 registry;

    registry = (s32)effect_alloc(BOARD_POS_REGISTRY_ALLOC_SIZE, &g_board_pos_registry_file_tag, BOARD_POS_REGISTRY_ALLOC_LINE);
    if (registry != 0) {
        registry = board_pos_registry_init(registry);
    }
    g_board_pos_registry = registry;
}

s32 board_pos_registry_get(void) {
    extern s32 g_board_pos_registry;
    /* Returns the cached handle of the shared byte-keyed board-position registry
     * published by board_pos_registry_create, for board_pos_registry_lookup.
     * SAME EXECUTION: get_action_select_effect and get_ui_manager share this
     * literal-pool load-and-return skeleton; only the cached global differs,
     * so there is no byte-identical whole-function twin. */
    return g_board_pos_registry;
}

s32 board_pos_registry_init(s32 registry) {
    M2C_UNK gfx_list_init(s32, M2C_UNK *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_board_pos_registry_file_tag;

    /* Initialises the board-position registry block as a growable node list with
     * room for BOARD_POS_REGISTRY_LIST_CAPACITY keyed entries, then returns the
     * same block. NOTE (same execution): board_pos_registry_create wraps this
     * initializer with the same allocate / init / publish skeleton as
     * action_select_effect_create and key_config_ui_manager_create, while
     * board_pos_registry_add, board_pos_registry_set_value and
     * board_pos_registry_lookup walk the node array this sets up. */
    gfx_list_init(registry, &g_board_pos_registry_file_tag, BOARD_POS_REGISTRY_LIST_CAPACITY, BOARD_POS_REGISTRY_LIST_CAN_FREE);
    return registry;
}

#pragma peephole off
/* Adds a byte-keyed entry to the shared board-position registry: allocates an
 * 8-byte node, stores the key byte at +0 and the board-position pointer at +4,
 * then appends the node to the registry's list.
 * NOTE (same execution): board_pos_registry_set_value and board_pos_registry_lookup
 * walk the same node array; only the value store here differs. */
void board_pos_registry_add(void *registry, u8 *key, s32 value) {
    M2C_UNK effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void array_s32_push(void *, M2C_UNK);
    extern M2C_UNK g_board_pos_registry_file_tag;
    void *node;

    node = (void *)effect_alloc(BOARD_POS_NODE_SIZE, &g_board_pos_registry_file_tag, 58);
    if (node != NULL) {
        *(volatile u8 *)node = *key;
        *(volatile s32 *)((u8 *)node + BOARD_POS_NODE_VALUE) = value;
    }
    array_s32_push(registry, (M2C_UNK)node);
}

/* Updates the byte-keyed board-position registry: walks its node array and, for
 * the node whose key byte equals *keyPtr, overwrites the pointer/s32 value stored
 * at +4. Does nothing when the registry is empty or the key is absent.
 * NOTE (same execution): board_pos_registry_lookup and the registry add helper
 * walk this same node array; only the result (lookup vs. value write) differs. */
void board_pos_registry_set_value(void *registry, u8 *keyPtr, s32 value) {
    s32 i;
    s32 offset;
    u8 *node;

    i = 0;
    if (*(s32 *)((u8 *)registry + BOARD_POS_REGISTRY_COUNT) > 0) {
        offset = i;
        do {
            node = *(u8 **)(*(u32 *)((u8 *)registry + BOARD_POS_REGISTRY_ITEMS) + offset);
            if (node[BOARD_POS_NODE_KEY] == *keyPtr) {
                *(s32 *)(node + BOARD_POS_NODE_VALUE) = value;
            }
            i++;
            offset += 4;
        } while (i < *(s32 *)((u8 *)registry + BOARD_POS_REGISTRY_COUNT));
    }
}

/* Finds the board-position pointer registered under a byte key (a job kind or
 * team-ref colour) in the shared registry; returns NULL when the key is absent.
 * NOTE (same execution): board_pos_registry_add and board_pos_registry_set_value walk the same node array;
 * only the value write differs. */
void *board_pos_registry_lookup(s32 registry, void *keyPtr) {
    s32 index = 0;
    if (*(s32 *)((u8 *)registry + BOARD_POS_REGISTRY_COUNT) > 0) {
        void **nodes = *(void ***)((u8 *)registry + BOARD_POS_REGISTRY_ITEMS);
        void **nodeSlot = nodes;
        u8 key = *(u8 *)keyPtr;
        do {
            void *node = *nodeSlot;
            if (*(u8 *)node == key) {
                return *(void **)((u8 *)nodes[index] + BOARD_POS_NODE_VALUE);
            }
            index++;
            nodeSlot++;
        } while (index < *(volatile s32 *)((u8 *)registry + BOARD_POS_REGISTRY_COUNT));
    }
    return NULL;
}

#pragma peephole reset
/* Allocates the contract-build job action effect and, when the allocation succeeds,
 * initialises it with the AI group's job-kind byte.
 * NOTE (same execution): this allocate-then-initialise wrapper is shared with the
 * repair, scout, task-force and attack job-action wrappers in this file; only the
 * block size, file-tag line and initializer differ. */
void user_job_contract_build_action_spawn(M2C_UNK jobKind) {
    M2C_UNK effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK user_job_contract_build_action_init(M2C_UNK, M2C_UNK);
    extern M2C_UNK g_user_job_action_file_tag;
    M2C_UNK action;

    action = effect_alloc(CONTRACT_BUILD_ACTION_EFFECT_SIZE, &g_user_job_action_file_tag, CONTRACT_BUILD_ACTION_EFFECT_ALLOC_LINE);
    if (action != 0) {
        user_job_contract_build_action_init(action, jobKind);
    }
}

void user_job_repair_action_spawn(M2C_UNK jobKind) {
    M2C_UNK effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *user_job_repair_action_init(void *, u8 *);
    extern M2C_UNK g_user_job_action_file_tag;
    M2C_UNK action;

    /* Allocates the repair-job action effect and, when the allocation succeeds,
     * initialises it with the caller's job-kind byte. NOTE (same execution):
     * other job-action spawners here use the same allocate / null-check / init
     * skeleton, differing only in block size, file-tag line and initializer. */
    action = effect_alloc(REPAIR_ACTION_EFFECT_SIZE, &g_user_job_action_file_tag, REPAIR_ACTION_EFFECT_ALLOC_LINE);
    if (action != 0) {
        user_job_repair_action_init((void *)action, (u8 *)jobKind);
    }
}

void user_job_scout_action_spawn(M2C_UNK jobKind) {
    M2C_UNK effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK user_job_scout_action_init(M2C_UNK, M2C_UNK);
    extern M2C_UNK g_user_job_action_file_tag;
    M2C_UNK action;

    /* Allocates the scout job action from the shared zero file tag and, on success,
     * initialises it with the caller's job-kind byte. NOTE (same execution): the
     * other job-action spawners here use the same allocate / null-check / init
     * skeleton, differing only in size, call-site line and initializer. */
    action = effect_alloc(USER_JOB_SCOUT_ACTION_EFFECT_SIZE, &g_user_job_action_file_tag, USER_JOB_SCOUT_ACTION_EFFECT_ALLOC_LINE);
    if (action != 0) {
        user_job_scout_action_init(action, jobKind);
    }
}

/* Allocates the attack-task-force job action effect and, when the allocation succeeds,
 * initialises it with the caller's job-kind byte.
 * NOTE (same execution): this allocate-then-initialise wrapper is shared with the
 * contract-build, repair, scout and attack job-action wrappers in this file; only the
 * block size, file-tag line and initializer differ. */
void user_job_attack_task_force_action_spawn(u8 *jobKind) {
    M2C_UNK effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK user_job_attack_task_force_action_init(M2C_UNK, M2C_UNK);
    extern M2C_UNK g_user_job_action_file_tag;
    M2C_UNK action;

    /* Allocates the attack-task-force job action and, on success, initialises it with
     * the caller's job-kind byte. NOTE (same execution): ai_order_spawn_cursor_effect,
     * func_02090ac8, func_02090ae8 and user_job_attack_action_spawn are this same
     * allocate / null-check / init wrapper, differing only in block size, file-tag
     * line and initializer called. */
    action = effect_alloc(TASK_FORCE_ACTION_EFFECT_SIZE, &g_user_job_action_file_tag, TASK_FORCE_ACTION_EFFECT_ALLOC_LINE);
    if (action != 0) {
        user_job_attack_task_force_action_init(action, jobKind);
    }
}

/* Allocates the attack-job user action effect and, when the allocation succeeds,
 * initialises it with the caller's job-kind and attack-kind bytes.
 * NOTE (same execution): user_job_contract_build_action_spawn, user_job_repair_action_spawn, user_job_scout_action_spawn,
 * user_job_attack_task_force_action_spawn and func_02090b4c are this same allocate-then-initialise wrapper,
 * differing only in block size, file-tag line and initializer called. */
void user_job_attack_action_spawn(M2C_UNK jobKind, M2C_UNK attackKind) {
    M2C_UNK effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK user_job_attack_action_init(M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_board_pos_registry_file_tag;
    M2C_UNK action;

    action = effect_alloc(ATTACK_ACTION_EFFECT_SIZE, &g_board_pos_registry_file_tag, ATTACK_ACTION_EFFECT_ALLOC_LINE);
    if (action != 0) {
        user_job_attack_action_init(action, jobKind, attackKind);
    }
}

/* Allocates the 60-byte defend job action and, on success, initialises it with the
 * job-kind byte and the optional-marker flag.
 * NOTE (same execution): func_02090b28 (attack) and the other user-job action
 * wrappers in this file use the same allocate / null-check / init skeleton; only
 * the size, effect id and initializer differ. */
void user_job_defend_action_descriptor(M2C_UNK jobKind, M2C_UNK withOptionalMarker) {
    M2C_UNK effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *user_job_defend_action_init(void *, u8 *, s32);
    extern M2C_UNK g_user_job_action_file_tag;
    M2C_UNK action;

    action = effect_alloc(USER_JOB_DEFEND_ACTION_EFFECT_SIZE, &g_user_job_action_file_tag, USER_JOB_DEFEND_ACTION_EFFECT_ID);
    if (action != 0) {
        user_job_defend_action_init((void *)action, (u8 *)jobKind, (s32)withOptionalMarker);
    }
}

void *user_job_repair_action_init(void *action, u8 *jobKind) {
    void user_job_action_base_init(void *, One);
    u8 *get_current_ref(void);
    u8 *get_query_param_pair(void);
    void array_s32_push(void *, M2C_UNK);
    M2C_UNK effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern u32 g_user_job_repair_vtable;
    extern u32 data_0214b72c;
    extern u32 g_list_item_vtable;
    extern u32 data_0214b538;
    M2C_UNK marker;
    u8 *src;

    /* Initializes the repair job action: installs its state-machine vtable, caches
     * the current unit's board ref and query byte, and attaches two required-units
     * markers (kinds 0/1). NOTE (same execution): the marker setups share their
     * block shape with every other job-action initializer, differing only in the
     * effect id and REQ_UNITS_FX_KIND; user_job_action_base_init is shared too. */
    user_job_action_base_init(action, *(One *)jobKind);
    M2C_FIELD(action, u32 *, USER_JOB_ACTION_VTABLE) = (u32)&g_user_job_repair_vtable;
    src = get_current_ref();
    M2C_FIELD(action, u8 *, USER_JOB_ACTION_REF_X) = src[0];
    M2C_FIELD(action, u8 *, USER_JOB_ACTION_REF_Y) = src[1];
    M2C_FIELD(action, u16 *, USER_JOB_ACTION_BOARD_POS) = 0;
    M2C_FIELD(action, u16 *, REPAIR_BOARD_POS_SPAN) = 50;
    M2C_FIELD(action, u8 *, 60) = 0;
    M2C_FIELD(action, u8 *, 61) = 0;
    M2C_FIELD(action, u32 *, USER_JOB_ACTION_FOOTPRINT) = 0;
    src = get_query_param_pair();
    M2C_FIELD(action, u8 *, REPAIR_QUERY_PARAM) = src[0];
    M2C_FIELD(action, u32 *, USER_JOB_ACTION_PARAM) = REPAIR_JOB_PARAM;
    M2C_FIELD(action, u8 *, USER_JOB_ACTION_ACTIVE) = 0;
    marker = effect_alloc(16, &data_0214b72c, REPAIR_MARKER_FX_PRIMARY);
    if (marker != 0) {
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_VTABLE) = (u32)&g_list_item_vtable;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_PARENT) = 0;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_VTABLE) = (u32)&data_0214b538;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_TAIL_FLAG) = 0;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_KIND) = REPAIR_MARKER_KIND_PRIMARY;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_FLAG_A) = 1;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_FLAG_B) = 0;
    }
    array_s32_push(M2C_FIELD(action, void **, USER_JOB_ACTION_EFFECTS), marker);
    marker = effect_alloc(16, &data_0214b72c, REPAIR_MARKER_FX_SECONDARY);
    if (marker != 0) {
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_VTABLE) = (u32)&g_list_item_vtable;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_PARENT) = 0;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_VTABLE) = (u32)&data_0214b538;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_TAIL_FLAG) = 0;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_KIND) = REPAIR_MARKER_KIND_SECONDARY;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_FLAG_A) = 1;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_FLAG_B) = 0;
    }
    array_s32_push(M2C_FIELD(action, void **, USER_JOB_ACTION_EFFECTS), marker);
    return action;
}

/* Repair-job commit slot: resolve the job's unit to a target; when one exists
 * and the work effects are ready, switch the job to the engage state (1), and
 * give up with state 4 when no target resolves. NOTE (same execution):
 * user_job_defend_slot_05 and user_job_attack_slot_05 run the same
 * resolve-then-effects-ready skeleton, differing only in the extra move-order
 * and inventory work they do on commit. */
void user_job_repair_slot_05(UserJob *job) {
    s32 func_0208fdf4(void *);
    s32 resolve_unit_target(s32);
    if (resolve_unit_target(M2C_FIELD(job, s32 *, UJ_ACTION_UNIT)) != 0) {
        if (func_0208fdf4(job) != 0) {
            M2C_FIELD(job, s32 *, UJ_ACTION_STATE) = UJ_STATE_ENGAGE;
        }
    } else {
        M2C_FIELD(job, s32 *, UJ_ACTION_STATE) = UJ_STATE_NO_TARGET;
    }
}

#pragma thumb on
void user_job_repair_slot_01(void *arg0) {
    /* Similar execution patterns to other user_job_*_slot_01 state-machine handlers in this file. */
    s32 resolve_unit_target(s32);
    s32 func_0208fdf4(void *);
    s32 user_job_effects_ready(void *);
    s32 func_0209b6f4(void *);
    void action_pick_target_pos_from_queried_unit(void *);
    void copy_byte_board_pos(void *, void *);
    s32 is_board_pos_within_target_range(void *, void *, void *, void *);
    void vector2u8_init(void *);
    s32 pick_action_target_pos_from_query(void *, void *);
    s32 world_tile_types_at_pos_match(void *, void *, void *);
    void user_job_plan_move_order(void *, void *, s32, s32);
    s32 user_job_queried_unit_needs_work(s32);
    s32 func_020910f4(void *);
    void *get_selected_unit(s32);
    void get_selected_unit_resource();
    s32 get_other_team_state(void);
    void *sim_team_get_id(void);
    u8 *get_query_param_pair(void);
    s32 squad_prune_missing_unit_refs(void *, One);
    void *make_assist_structure_order(void *, s32, Pair);
    void *make_repair_structure_order(void *, s32, void *);
    void submit_command(void *, void *, s32, s32);
    u8 *get_current_ref(void);
    s64 s32_divmod(s32, s32);
    extern void *g_current_floor[];
    u8 *p = arg0, *obj, *node, *target, *q, *ntarget;
    u8 flag, value, h;
    u8 g[8], f[8], e[8], d[8], c[8], a[8], out[2];
    s32 ok, st9;
    void *ctx, *result, *cbvalue;
    *(u16 *)(p + 48) += 1;
    switch (*(u32 *)(p + 24)) {
    case 0:
        target = (u8 *)resolve_unit_target(*(s32 *)(p + 4));
        if (!target) {
            if (*(u32 *)(p + 24) != 3)
                *(u16 *)(p + 48) = 0;
            *(u32 *)(p + 24) = 3;
            return;
        }
        if ((s32)(s32_divmod(*(u16 *)(p + 48), 10) >> 32) == 0) {
            if (target && func_0208fdf4(p)) {
                if (*(u32 *)(p + 24) != 2)
                    *(u16 *)(p + 48) = 0;
                *(u32 *)(p + 24) = 2;
                return;
            }
        } else {
            if (target && user_job_effects_ready(p)) {
                if (*(u32 *)(p + 24) != 2)
                    *(u16 *)(p + 48) = 0;
                *(u32 *)(p + 24) = 2;
                return;
            }
            obj = *(u8 **)(p + 4);
            if (*(s32 *)(obj + 16) != 2 && *(s32 *)(obj + 16) != 1) {
                node = *(u8 **)(obj + 56);
                if (node) {
                    flag = 2;
                    cbvalue = (void *)(*(s32(**)(void *, u8 *))(*(u32 *)(*(u8 *volatile *)((s8 *)obj + 56))))(node, &flag);
                    if (cbvalue) {
                        *(s32 *)(obj + 20) = *(s32 *)(obj + 16);
                        *(s32 *)(obj + 16) = flag;
                        *(u16 *)(obj + 12) = 0;
                        return;
                    }
                    break;
                } else {
                    *(s32 *)(obj + 16) = 2;
                    *(u16 *)(obj + 12) = 0;
                    return;
                }
            }
        }
        break;
    case 1: {
        void *t = *(void **)(p + 4);
        if (!(u8) * (u32 *)(*(u8 **)(*(u8 *)t + 32) + 8)) {
            if (*(u32 *)(p + 24) != 3)
                *(u16 *)(p + 48) = 0;
            *(u32 *)(p + 24) = 3;
            return;
        }
    }
        action_pick_target_pos_from_queried_unit(g);
        if (p[61]) {
            if ((s32)(s32_divmod(*(u16 *)(p + 48), 20) >> 32) != 0)
                return;
            p[61] = func_0209b6f4(*(void **)(p + 4)) == 0;
            if (!p[61]) {
                q = get_current_ref();
                p[53] = q[0];
                p[54] = q[1];
                return;
            }
        }
        if (!p[60]) {
            ntarget = (u8 *)resolve_unit_target(*(s32 *)(p + 4));
            if (!ntarget) {
                if (*(u32 *)(p + 24) != 3)
                    *(u16 *)(p + 48) = 0;
                *(u32 *)(p + 24) = 3;
                return;
            }
            copy_byte_board_pos(e, g);
            ok = (is_board_pos_within_target_range(p, ntarget, e, out) == 0) ? 1 : 0;
            if (ok) {
                p[60] = 0;
                goto L10;
            }
            vector2u8_init(f);
            ok = 0;
            if (pick_action_target_pos_from_query(*(void **)(p + 4), f)) {
                copy_byte_board_pos(d, f);
                copy_byte_board_pos(c, ntarget + 28);
                if (world_tile_types_at_pos_match(g_current_floor[0], c, d))
                    ok = 1;
            }
            if (ok) {
                p[60] = 1;
                copy_byte_board_pos(a, ntarget + 28);
                user_job_plan_move_order(p, a, 1, 0);
                obj = *(u8 **)(p + 4);
                if (*(s32 *)(obj + 16) != 7 && *(s32 *)(obj + 16) != 1) {
                    node = *(u8 **)(obj + 56);
                    if (node) {
                        value = 7;
                        if ((*(s32(**)(void *, u8 *))(*(u32 *)(*(u8 *volatile *)((s8 *)obj + 56))))(node, &value)) {
                            *(s32 *)(obj + 20) = *(s32 *)(obj + 16);
                            *(s32 *)(obj + 16) = value;
                            *(u16 *)(obj + 12) = 0;
                            return;
                        } else
                            break;
                    } else {
                        *(s32 *)(obj + 16) = 7;
                        *(u16 *)(obj + 12) = 0;
                        return;
                    }
                }
            }
            if (*(u32 *)(p + 24) != 4) {
                *(u16 *)(p + 48) = 0;
                *(u32 *)(p + 24) = 4;
                return;
            }
            p[60] = 0;
        }
    L10:
        if (!user_job_queried_unit_needs_work((s32)p)) {
            if (*(u32 *)(p + 24) != 2)
                *(u16 *)(p + 48) = 0;
            *(u32 *)(p + 24) = 2;
            return;
        }
        target = get_selected_unit((s32)(p + 53));
        get_selected_unit_resource(p + 53);
        get_other_team_state();
        switch (*(u32 *)(p + 64)) {
        case 0:
            h = (*(u8 **)(*(u8 **)(target + 352) + 8))[92];
            ctx = sim_team_get_id();
            q = get_query_param_pair();
            st9 = squad_prune_missing_unit_refs(*(void **)(p + 4), *(One *)q);
            result = make_assist_structure_order(ctx, st9, *(Pair *)(p + 53));
            submit_command(*(void **)(p + 4), result, h != 0, 20);
            p[61] = 1;
            return;
        case 1:
            h = (*(u8 **)(*(u8 **)(target + 352) + 8))[92];
            ctx = sim_team_get_id();
            q = get_query_param_pair();
            st9 = squad_prune_missing_unit_refs(*(void **)(p + 4), *(One *)q);
            result = make_repair_structure_order(ctx, st9, p + 53);
            submit_command(*(void **)(p + 4), result, h != 0, 20);
            p[61] = 1;
            return;
        }
        break;
    case 2:
        ++*(u16 *)(p + 56);
        if (*(u16 *)(p + 58) < *(u16 *)(p + 56)) {
            if (*(u32 *)(p + 24) != 3)
                *(u16 *)(p + 48) = 0;
            *(u32 *)(p + 24) = 3;
            return;
        }
        if ((*(u16 *)(p + 56) > 2 && !user_job_queried_unit_needs_work((s32)p)) ||
            ((s32)(s32_divmod(*(u16 *)(p + 56), 5) >> 32) == 0 && !user_job_queried_unit_needs_work((s32)p))) {
            if (func_020910f4(p)) {
                *(u16 *)(p + 56) = 0;
                if (*(u32 *)(p + 24) != 1)
                    *(u16 *)(p + 48) = 0;
                *(u32 *)(p + 24) = 1;
            }
        }
        break;
    case 3:
        if (*(u16 *)(p + 48) > 5) {
            if (*(u32 *)(p + 24) != 4)
                *(u16 *)(p + 48) = 0;
            *(u32 *)(p + 24) = 4;
        }
        break;
    case 4:
        break;
    }
}
s32 user_job_repair_slot_00(void *action, u8 *repair_kind) {
    s32 resolve_unit_target(s32);
    s32 user_job_effects_ready(void *);
    void *target;
    u32 state;

    /* Feasibility query for the repair action: most kinds are always allowed,
     * kind 3 needs a resolved target whose work effects are ready and whose
     * power is within the unit's, otherwise the action gives up (state 3).
     * NOTE (same execution): shares the user-job feasibility-query pattern with
     * user_job_attack_slot_00 and user_job_defend_slot_00, differing only in
     * its case set (no byte-identical twin). */
    switch (*repair_kind) {
    case 1:
        if (M2C_FIELD(action, s32 *, UJ_ACTION_STATE) != 3) {
            M2C_FIELD(action, s16 *, UJ_ACTION_TIMER) = 0;
        }
        M2C_FIELD(action, s32 *, UJ_ACTION_STATE) = 3;
        return 1;
    case 4:
        return 1;
    case 2:
        return 1;
    case 3:
        target = (void *)resolve_unit_target(M2C_FIELD(action, s32 *, UJ_ACTION_UNIT));
        if (*repair_kind == 3 && target != 0 && user_job_effects_ready(action) != 0 &&
            M2C_FIELD(target, u32 *, UJ_TARGET_POWER) <= M2C_FIELD(M2C_FIELD(action, void **, UJ_ACTION_UNIT), u32 *, UJ_UNIT_POWER)) {
            return 1;
        }
        if (target == 0) {
            state = M2C_FIELD(action, u32 *, UJ_ACTION_STATE);
            if (state != 4) {
                if (state != 3) {
                    M2C_FIELD(action, s16 *, UJ_ACTION_TIMER) = 0;
                }
                M2C_FIELD(action, s32 *, UJ_ACTION_STATE) = 3;
            }
        }
        break;
    case 7:
    case 10:
    case 11:
        return 1;
    case 6:
        break;
    default:
        return 0;
    }
    return 0;
}

s32 user_job_queried_unit_needs_work(s32 action) {
    void *get_selected_unit(s32);
    u8 value;
    void *unit;

    /* Return 1 if the unit at the job action's queried board ref still needs work
     * (partially built, below max value, or under repair); otherwise return 0. */
    unit = get_selected_unit(action + USER_JOB_ACTION_REF_X);
    if (unit != NULL) {
        value = M2C_FIELD(unit, u8 *, SIM_ENT_BUILD_PROGRESS);
        if (value != 0 && value < SIM_ENT_BUILD_PROGRESS_FULL) {
            return 1;
        }
        if (M2C_FIELD(unit, u16 *, SIM_ENT_CUR_VALUE) < M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u16 *, SIM_ENT_MAX_VALUE)) {
            return 1;
        }
        value = M2C_FIELD(unit, u8 *, SIM_ENT_REPAIR_FLAG);
        if (value != 0 && value < SIM_ENT_REPAIR_PROGRESS_FULL) {
            return 1;
        }
    }
    return 0;
}
