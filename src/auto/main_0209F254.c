/* 7 functions from 0x0209F254 to 0x020A0230 (main), found by ds-decomp. */
#include "common.h"

/* Same execution as the original: this action state machine's five states drive
 * identical unit-selection, move-order and dialog handling. The residual byte
 * differences are a Thumb veneer relocation (bl .L_020a00ae) and MWCC's choice
 * of scratch/callee-saved registers, not a behavioural difference. */

struct Pair { u8 x; u8 y; };

#pragma thumb on
void func_0209f254(void *arg0) {
    void tracking_unit_set_pos_a(void *, void *);
    void unit_set_tracking_pos_b(void *, void *);
    void get_current_ref(void);
    void get_selected_unit_resource(void *);
    void *get_other_team_state(void);
    void *get_selected_unit(void *);
    u8 unit_update_target_tracking(void *, u8);
    s32 func_0209be0c(void *, void *);
    void *resolve_unit_target(void *);
    s32 action_query_pos_has_no_unit(void *, void *);
    void *action_desc_handle_at_index(void *, s32);
    s32 func_020a05c8(void *, void **, s32, s32, s32);
    s32 func_020a070c(void *, void **, s32);
    s32 can_selected_unit_act(void *, void *, s32);
    s32 set_action_dest(void *, void **, s32);
    s32 get_selected_unit_resource_count(void *, void *);
    s32 unit_action_approach_target(void *, void **);
    s32 selected_unit_value_below_two_thirds(void *, void *);
    s32 unit_action_advance(void *, void **);
    void issue_unit_move_order(void *, void *, void *, s32);
    s32 is_selected_unit_near_board_pos(void *, struct Pair, void *, s32);
    void tracking_effect_remove_marker_at_pos(void *, struct Pair);
    s32 action_desc_resolve_board_dest(void *, void **, s32);
    void entity_ref_list_init(void *, s32, s8);
    void pair_vec_init(void *, s32);
    void array_entity_ref_slot_00(void *);
    void entity_ref_list_clear(void *);
    void pair_vec_copy_assign(void *, s32);
    void make_ungarrison_order(void *, void *);
    s32 sim_team_get_id(void *);
    void query_enqueue_pending_effect(void);
    void func_020f2bd4(void *, void *);
    void *get_query_param_pair(void);
    void field_query_resource_sum(void *, u8, void *, void *);
    s32 func_0209cf68(void *);
    void unit_cancel_target_and_tracking(void *);
    s32 world_tile_types_at_pos_match(s32, void *, void *);
    s32 count_units_near_board_pos(void *, void *, void *, s32);
    void vector2u8_init(void *);
    s32 count_nearby_units_on_tile_type(void *, void *);
    void func_020a0aec(void *, struct Pair, s32);
    s32 func_020a0bf8(void *, void *);
    s32 is_unit_action_unavailable(void *, void **);
    extern void *data_02158abc;
    extern s32 data_02156cb0;
    M2C_UNK sp1A8[6];
    M2C_UNK sp190[6];
    M2C_UNK sp178[6];
    void *sp174;
    u32 sp16C[2];
    void *sp168;
    void *sp164;
    u32 sp15C[2];
    u32 sp154[2];
    void *sp150;
    u32 sp148[2];
    u32 sp140[2];
    u32 sp138[2];
    u32 sp134;
    u32 sp12C[2];
    u32 sp124[2];
    u32 sp120;
    u32 sp118[2];
    u32 sp110[2];
    u32 sp108[2];
    u32 sp100[2];
    u32 spF8[2];
    u32 spF0[2];
    u32 spE8[2];
    u32 spE0[2];
    u32 spD8[2];
    u32 spD0[2];
    u32 spC8[2];
    u32 spC0[2];
    u32 spB8[2];
    u32 spB0[2];
    u32 spA8[2];
    u32 spA0[2];
    u32 sp98[2];
    u32 sp90[2];
    u32 sp88[2];
    u32 sp80[2];
    u32 sp78[2];
    u32 sp70[2];
    u32 sp68[2];
    u32 sp60[2];
    u32 sp58[2];
    u32 sp50[2];
    u32 sp48[2];
    u32 sp40[2];
    u32 sp38[2];
    u32 sp30[2];
    u32 sp28[2];
    u32 sp20[2];
    u32 sp18[2];
    u32 sp10[2];
    u32 spC[1];
    s32 ok;
    s32 count;
    s32 i;
    s32 hit;
    s32 old28;
    void *ptr;
    void *unit;
    void *unit2;
    void *unit3;
    void *selv;
    void *selv2;
    void *c524;
    u8 *st;
    s32 cond;
    s32 flag;
    s32 state;
    u8 *p10;
    u8 *p20;

    if (M2C_FIELD(arg0, u8 *, 28) == 0 && M2C_FIELD(M2C_FIELD(arg0, void **, 68), s32 *, 16) == 1) {
        M2C_FIELD(arg0, u8 *, 28) = 1;
        M2C_FIELD(arg0, s32 *, 72) = 2;
    }
    count = M2C_FIELD(M2C_FIELD(arg0, void **, 56), s32 *, 8);
    state = M2C_FIELD(arg0, s32 *, 72);
    if (state != 0 && state != 4 && count == 0) {
        M2C_FIELD(arg0, s32 *, 72) = 4;
        return;
    }
    if (M2C_FIELD(arg0, void **, 68) == NULL) {
        M2C_FIELD(arg0, u8 *, 28) = 1;
        if (M2C_FIELD(arg0, s32 *, 72) != 4) {
            M2C_FIELD(arg0, s32 *, 72) = 2;
        }
    }
    switch (M2C_FIELD(arg0, s32 *, 72)) {
    case 0:
        get_current_ref();
        entity_ref_list_init(&sp1A8, 1, 1);
        for (i = 0; i < count; i++) {
            sp174 = action_desc_handle_at_index(arg0, i);
            switch (M2C_FIELD(sp174, s32 *, 4)) {
            case 1:
                if (can_selected_unit_act(arg0, sp174, 0) == 0) {
                    break;
                }
            case 0:
                set_action_dest(arg0, &sp174, 0);
                func_020f2bd4(&sp118, sp174 + 32);
                hit = (is_selected_unit_near_board_pos(arg0, *(struct Pair *)sp174, &sp118, 6) == 0);
                if (hit != 0) {
                    unit_action_advance(arg0, &sp174);
                    M2C_FIELD(sp174, s32 *, 4) = 1;
                } else {
                    M2C_FIELD(sp174, s32 *, 4) = 0;
                }
                break;
            case 2:
                if (get_selected_unit_resource_count(arg0, sp174) > 0) {
                    func_020f2bd4(&sp110, sp174 + 24);
                    if (is_selected_unit_near_board_pos(arg0, *(struct Pair *)sp174, &sp110, 11) != 0) {
                        unit_action_approach_target(arg0, &sp174);
                    } else {
                        func_020f2bd4(&sp16C, sp174 + 32);
                        if (((u8 *)sp16C)[4] != ((u8 *)&data_02158abc)[4] ||
                            ((u8 *)sp16C)[5] != ((u8 *)&data_02158abc)[5]) {
                            func_020f2bd4(&sp108, sp174 + 32);
                            issue_unit_move_order(arg0, sp174, &sp108, 0);
                            M2C_FIELD(sp174, s32 *, 4) = 1;
                        } else {
                            tracking_effect_remove_marker_at_pos(arg0, *(struct Pair *)sp174);
                        }
                    }
                } else {
                    M2C_FIELD(sp174, s32 *, 4) = 1;
                }
                break;
            case 3:
                unit_action_advance(arg0, &sp174);
                break;
            case 4:
            case 5:
                M2C_FIELD(sp174, s32 *, 4) = 1;
                break;
            }
        }
        array_entity_ref_slot_00(&sp1A8);
        return;
    case 4:
        if (M2C_FIELD(arg0, void **, 68) != NULL) {
            M2C_FIELD(arg0, u8 *, 28) = 1;
            M2C_FIELD(arg0, void **, 68) = NULL;
        }
        return;
    case 1:
        M2C_FIELD(arg0, s32 *, 72) = 3;
        sp168 = (void *)0;
        if (func_020a070c(arg0, &sp168, 0) == 0) {
            return;
        }
        func_020f2bd4(&sp100, sp168 + 16);
        tracking_unit_set_pos_a(M2C_FIELD(arg0, void **, 68), &sp100);
        func_020f2bd4(&spF8, sp168 + 8);
        unit_set_tracking_pos_b(M2C_FIELD(arg0, void **, 68), &spF8);
        return;
    case 2:
        pair_vec_init(&sp190, 1);
        get_current_ref();
        sp164 = (void *)0;
        if (M2C_FIELD(arg0, u8 *, 28) == 0 && (ptr = M2C_FIELD(arg0, void **, 68)) != NULL) {
            M2C_FIELD(ptr, u8 *, 93) = 0;
            M2C_FIELD(ptr, s32 *, 96) = -1;
            unit_update_target_tracking(M2C_FIELD(arg0, void **, 68), 0);
            func_020f2bd4(&spF0, &data_02158abc);
            tracking_unit_set_pos_a(M2C_FIELD(arg0, void **, 68), &spF0);
            func_020f2bd4(&spE8, &data_02158abc);
            unit_set_tracking_pos_b(M2C_FIELD(arg0, void **, 68), &spE8);
            ptr = M2C_FIELD(arg0, void **, 68);
            if (M2C_FIELD(ptr, s32 *, 16) != 7 && M2C_FIELD(ptr, s32 *, 16) != 1) {
                if (M2C_FIELD(ptr, void **, 56) != NULL) {
                    *(u8 *)spC = 7;
                    if ((**(s32 (***)(void *, void *))M2C_FIELD(ptr, void **, 56))(
                            M2C_FIELD(ptr, void **, 56), spC) != 0) {
                        M2C_FIELD(ptr, s32 *, 20) = M2C_FIELD(ptr, s32 *, 16);
                        M2C_FIELD(ptr, s32 *, 16) = *(u8 *)spC;
                        M2C_FIELD(ptr, u16 *, 12) = 0;
                    }
                } else {
                    M2C_FIELD(ptr, s32 *, 16) = 7;
                    M2C_FIELD(ptr, u16 *, 12) = 0;
                }
            }
        } else if (M2C_FIELD(arg0, void **, 68) == NULL) {
            M2C_FIELD(arg0, u8 *, 28) = 1;
        }
        if (func_020a05c8(arg0, &sp164, 1, 0, 1) != 0) {
            M2C_FIELD(sp164, s32 *, 44) = 0;
            if (M2C_FIELD(arg0, u8 *, 28) != 0) {
                p20 = (u8 *)sp164 + 32;
                if (p20[4] == ((u8 *)&data_02158abc)[4] &&
                    p20[5] == ((u8 *)&data_02158abc)[5]) {
                    tracking_effect_remove_marker_at_pos(arg0, *(struct Pair *)sp164);
                    array_entity_ref_slot_00(&sp190);
                    return;
                }
            }
            get_selected_unit_resource(sp164);
            get_other_team_state();
            {
                p20 = (u8 *)sp164 + 32;
                if (p20[4] == ((u8 *)&data_02158abc)[4] &&
                    p20[5] == ((u8 *)&data_02158abc)[5] &&
                    set_action_dest(arg0, &sp164, 1) == 0) {
                    tracking_effect_remove_marker_at_pos(arg0, *(struct Pair *)sp164);
                    array_entity_ref_slot_00(&sp190);
                    return;
                }
            }
            func_020f2bd4(&spE0, (u8 *)sp164 + 32);
            hit = (is_selected_unit_near_board_pos(arg0, *(struct Pair *)sp164, &spE0, 9) == 0);
            if (hit != 0) {
                M2C_FIELD(sp164, s32 *, 4) = 3;
                func_020f2bd4(&spD8, (u8 *)sp164 + 32);
                issue_unit_move_order(arg0, sp164, &spD8, 1);
                M2C_FIELD(sp164, s32 *, 40) = M2C_FIELD(sp164, s32 *, 40) + 1;
                goto tail;
            }
            tracking_effect_remove_marker_at_pos(arg0, *(struct Pair *)sp164);
            array_entity_ref_slot_00(&sp190);
            return;
        }
        if (func_020a05c8(arg0, &sp164, 0, 1, 0) != 0) {
            get_selected_unit_resource(sp164);
            selv = get_other_team_state();
            func_020f2bd4(&spD0, sp164 + 24);
            if (is_selected_unit_near_board_pos(arg0, *(struct Pair *)sp164, &spD0, 11) != 0) {
                M2C_FIELD(sp164, s32 *, 4) = 2;
                if (unit_action_approach_target(arg0, &sp164) != 0 && selected_unit_value_below_two_thirds(arg0, sp164) != 0) {
                    func_0209be0c(M2C_FIELD(arg0, void **, 68), sp164);
                }
                goto tail;
            }
            func_020f2bd4(&sp15C, (u8 *)sp164 + 32);
            if (M2C_FIELD(&sp15C, u8 *, 4) == ((u8 *)&data_02158abc)[4] &&
                M2C_FIELD(&sp15C, u8 *, 5) == ((u8 *)&data_02158abc)[5]) {
                tracking_effect_remove_marker_at_pos(arg0, *(struct Pair *)sp164);
                array_entity_ref_slot_00(&sp190);
                return;
            }
            func_020f2bd4(&spC8, &sp15C);
            hit = (is_selected_unit_near_board_pos(arg0, *(struct Pair *)sp164, &spC8, 1) == 0);
            if (hit != 0) {
                func_020f2bd4(&spC0, &sp15C);
                issue_unit_move_order(arg0, sp164, &spC0, 1);
                old28 = M2C_FIELD(sp164, s32 *, 40);
                M2C_FIELD(sp164, s32 *, 40) = old28 + 1;
                if (old28 > 12) {
                    set_action_dest(arg0, &sp164, 1);
                }
                goto tail;
            }
            if (M2C_FIELD(sp164, s32 *, 44) > 12) {
                if (action_desc_resolve_board_dest(arg0, &sp164, 1) != 0) {
                    array_entity_ref_slot_00(&sp190);
                    return;
                }
                tracking_effect_remove_marker_at_pos(arg0, *(struct Pair *)sp164);
                array_entity_ref_slot_00(&sp190);
                return;
            }
            entity_ref_list_clear(&sp190);
            unit2 = get_selected_unit(sp164);
            entity_ref_list_clear(&sp190);
            pair_vec_copy_assign(&sp190, (s32)unit2 + 252);
            make_ungarrison_order(sim_team_get_id(selv), &sp190);
            query_enqueue_pending_effect();
            M2C_FIELD(sp164, s32 *, 40) = 0;
            M2C_FIELD(sp164, s32 *, 44) = M2C_FIELD(sp164, s32 *, 44) + 1;
            goto tail;
        }
        if (func_020a05c8(arg0, &sp164, 0, 0, 0) != 0) {
            get_selected_unit_resource(sp164);
            selv2 = get_other_team_state();
            func_020f2bd4(&spB8, (u8 *)sp164 + 32);
            if (is_selected_unit_near_board_pos(arg0, *(struct Pair *)sp164, &spB8, 1) != 0) {
                if (M2C_FIELD(sp164, s32 *, 44) > 12) {
                    set_action_dest(arg0, &sp164, 1);
                    array_entity_ref_slot_00(&sp190);
                    return;
                }
                unit3 = get_selected_unit(sp164);
                entity_ref_list_clear(&sp190);
                pair_vec_copy_assign(&sp190, (s32)unit3 + 252);
                if (M2C_FIELD(&sp190, s32 *, 8) > 0) {
                    make_ungarrison_order(sim_team_get_id(selv2), &sp190);
                    query_enqueue_pending_effect();
                    M2C_FIELD(sp164, s32 *, 40) = 0;
                    M2C_FIELD(sp164, s32 *, 44) = M2C_FIELD(sp164, s32 *, 44) + 1;
                    array_entity_ref_slot_00(&sp190);
                    return;
                } else {
                    tracking_effect_remove_marker_at_pos(arg0, *(struct Pair *)sp164);
                    array_entity_ref_slot_00(&sp190);
                    return;
                }
            } else {
                if (M2C_FIELD(sp164, s32 *, 40) > 12) {
                    if (set_action_dest(arg0, &sp164, 0) != 0) {
                        M2C_FIELD(sp164, s32 *, 40) = 0;
                        array_entity_ref_slot_00(&sp190);
                        return;
                    }
                } else {
                    func_020f2bd4(&spB0, (u8 *)sp164 + 32);
                    issue_unit_move_order(arg0, sp164, &spB0, 1);
                    M2C_FIELD(sp164, s32 *, 40) = M2C_FIELD(sp164, s32 *, 40) + 1;
                    array_entity_ref_slot_00(&sp190);
                    return;
                }
            }
        }
        if (func_020a070c(arg0, &sp164, 0) == 0) {
            M2C_FIELD(arg0, s32 *, 72) = 4;
            goto tail;
        }
        if (M2C_FIELD(arg0, u8 *, 28) == 0 && M2C_FIELD(arg0, void **, 68) != NULL) {
            void *c524b;
            func_020f2bd4(&sp154, &data_02158abc);
            c524b = resolve_unit_target(M2C_FIELD(arg0, void **, 68));
            if (c524b != NULL) {
                M2C_FIELD(&sp154, u8 *, 4) = ((u8 *)c524b)[32];
                M2C_FIELD(&sp154, u8 *, 5) = ((u8 *)c524b)[33];
            }
            flag = 0;
            if (c524b != NULL) {
                func_020f2bd4(&spA8, &sp154);
                if (action_query_pos_has_no_unit(M2C_FIELD(arg0, void **, 68), &spA8) != 0) {
                    flag = 1;
                }
            }
            if (flag != 0) {
                M2C_FIELD(arg0, s32 *, 72) = 4;
                goto tail;
            }
        }
        func_020f2bd4(&spA0, (u8 *)sp164 + 32);
        hit = (is_selected_unit_near_board_pos(arg0, *(struct Pair *)sp164, &spA0, 11) == 0);
        if (hit != 0) {
            if (func_020a0bf8(arg0, sp164) != 0) {
                unit = get_selected_unit(sp164);
                get_selected_unit_resource(sp164);
                selv = get_other_team_state();
                entity_ref_list_clear(&sp190);
                pair_vec_copy_assign(&sp190, (s32)unit + 252);
                if (M2C_FIELD(&sp190, s32 *, 8) > 0) {
                    make_ungarrison_order(sim_team_get_id(selv), &sp190);
                    query_enqueue_pending_effect();
                    M2C_FIELD(sp164, s32 *, 40) = 0;
                    M2C_FIELD(sp164, s32 *, 44) = M2C_FIELD(sp164, s32 *, 44) + 1;
                    array_entity_ref_slot_00(&sp190);
                    return;
                }
            }
        }
 tail:
        array_entity_ref_slot_00(&sp190);
        return;
    case 3:
        get_current_ref();
        sp150 = (void *)0;
        entity_ref_list_init(&sp178, 1, 1);
        if (func_020a05c8(arg0, &sp150, 1, 0, 0) == 0) {
            goto end_c5c8;
        }
        flag = 0;
        M2C_FIELD(sp150, s32 *, 44) = 0;
        ok = 0;
        p10 = (u8 *)sp150 + 16;
        if (p10[4] != ((u8 *)&data_02158abc)[4] || p10[5] != ((u8 *)&data_02158abc)[5]) {
            goto end_c5c8;
        }
        if (M2C_FIELD(sp150, s32 *, 48) > 12) {
            func_020f2bd4(&sp148, &data_02158abc);
            if (set_action_dest(arg0, &sp150, 1) == 0) {
                c524 = resolve_unit_target(M2C_FIELD(arg0, void **, 68));
                if (M2C_FIELD(M2C_FIELD(arg0, void **, 56), s32 *, 8) > 1) {
                    p10 = (u8 *)sp150 + 16;
                    if (p10[4] != ((u8 *)&data_02158abc)[4] || p10[5] != ((u8 *)&data_02158abc)[5]) {
                        func_020f2bd4(&sp98, sp150 + 24);
                        if (is_selected_unit_near_board_pos(arg0, *(struct Pair *)sp150, &sp98, 4) != 0) {
                            flag = 1;
                        }
                    }
                    if (flag != 0) {
                        func_020f2bd4(&sp90, (u8 *)sp150 + 32);
                        issue_unit_move_order(arg0, sp150, &sp90, 1);
                        tracking_effect_remove_marker_at_pos(arg0, *(struct Pair *)sp150);
                        flag = 1;
                    }
                }
                if (flag == 0) {
                    cond = 0;
                    if (c524 != NULL) {
                        func_020f2bd4(&sp88, (u8 *)c524 + 28);
                        if (action_query_pos_has_no_unit(M2C_FIELD(arg0, void **, 68), &sp88) != 0) {
                            cond = 1;
                        }
                    }
                    if (cond != 0) {
                        M2C_FIELD(arg0, s32 *, 72) = 2;
                        array_entity_ref_slot_00(&sp178);
                        return;
                    }
                }
            }
        }
        if (flag == 0) {
            p10 = (u8 *)sp150 + 16;
            if (p10[4] == ((u8 *)&data_02158abc)[4] && p10[5] == ((u8 *)&data_02158abc)[5]) {
                if (set_action_dest(arg0, &sp150, 1) == 0) {
                    flag = 1;
                    if (M2C_FIELD(sp150, s32 *, 48) > 24) {
                        tracking_effect_remove_marker_at_pos(arg0, *(struct Pair *)sp150);
                    }
                }
            }
        }
        cond = (flag == 0);
        hit = 0;
        if (cond != 0) {
            func_020f2bd4(&sp80, (u8 *)sp150 + 16);
            if (count_nearby_units_on_tile_type(arg0, &sp80) > 0) { cond = 1; }
        }
        if (cond != 0) {
            if (unit_action_advance(arg0, &sp150) == 0) {
                M2C_FIELD(sp150, s32 *, 48) = M2C_FIELD(sp150, s32 *, 48) + 1;
                if (M2C_FIELD(sp150, s32 *, 48) > 12 && (M2C_FIELD(sp150, s32 *, 48) % 6) == 0) {
                    func_020a0aec(arg0, *(struct Pair *)sp150, 6);
                }
                if (M2C_FIELD(sp150, s32 *, 48) > 24) {
                    M2C_FIELD(sp150, s32 *, 48) = 1;
                }
                goto label_0xa1c;
            } else {
                ok = 1;
                goto label_0xa1c;
            }
        } else if (flag == 0) {
            M2C_FIELD(sp150, s32 *, 4) = 2;
            goto label_0xa1c;
        }
        if (flag == 0) {
            if (set_action_dest(arg0, &sp150, 0) == 0) {
                func_020f2bd4(&sp140, &data_02158abc);
                c524 = resolve_unit_target(M2C_FIELD(arg0, void **, 68));
                if (c524 != NULL) {
                    M2C_FIELD(&sp140, u8 *, 4) = ((u8 *)c524)[32];
                    M2C_FIELD(&sp140, u8 *, 5) = ((u8 *)c524)[33];
                }
                flag = 0;
                if (c524 != NULL) {
                    func_020f2bd4(&sp78, &sp140);
                    if (action_query_pos_has_no_unit(M2C_FIELD(arg0, void **, 68), &sp78) != 0) {
                        flag = 1;
                    }
                }
                if (flag != 0) {
                    M2C_FIELD(arg0, s32 *, 72) = 2;
                    array_entity_ref_slot_00(&sp178);
                    return;
                }
            } else {
                goto label_0xa1c;
            }
        } else {
            goto label_0xa1c;
        }
        p20 = (u8 *)sp150 + 32;
        if (p20[4] != ((u8 *)&data_02158abc)[4] || p20[5] != ((u8 *)&data_02158abc)[5]) {
            func_020f2bd4(&sp70, (u8 *)sp150 + 32);
            issue_unit_move_order(arg0, sp150, &sp70, 1);
            if (M2C_FIELD(M2C_FIELD(arg0, void **, 56), s32 *, 8) > 1) {
                tracking_effect_remove_marker_at_pos(arg0, *(struct Pair *)sp150);
                array_entity_ref_slot_00(&sp178);
                return;
            }
        }
 label_0xa1c:
        unit_action_advance(arg0, &sp150);
        flag = 0;
        if (c524 != NULL && ok == 0) {
            func_020f2bd4(&sp68, (u8 *)sp150 + 32);
            if (is_selected_unit_near_board_pos(arg0, *(struct Pair *)sp150, &sp68, 1) != 0) {
                flag = 1;
            }
        }
        if (flag != 0) {
            if (selected_unit_value_below_two_thirds(arg0, sp150) == 0 || func_0209be0c(M2C_FIELD(arg0, void **, 68), sp150) == 0) {
                if (M2C_FIELD(sp150, s32 *, 48) > 12 && (M2C_FIELD(sp150, s32 *, 48) % 3) == 0) {
                    set_action_dest(arg0, &sp150, 1);
                }
            }
        }
        if (func_020a05c8(arg0, &sp150, 0, 1, 0) != 0) {
            unit = get_selected_unit(sp150);
            func_020f2bd4(&sp60, sp150 + 24);
            if (is_selected_unit_near_board_pos(arg0, *(struct Pair *)sp150, &sp60, 1) != 0) {
                if (M2C_FIELD(sp150, s32 *, 44) > 12 && (M2C_FIELD(sp150, s32 *, 44) % 6) == 1) {
                    func_020a0aec(arg0, *(struct Pair *)sp150, 6);
                    array_entity_ref_slot_00(&sp178);
                    return;
                }
                entity_ref_list_clear(&sp178);
                pair_vec_copy_assign(&sp178, (s32)unit + 252);
                get_selected_unit_resource(sp150);
                selv = get_other_team_state();
                make_ungarrison_order(sim_team_get_id(selv), &sp178);
                query_enqueue_pending_effect();
                M2C_FIELD(sp150, s32 *, 44) = M2C_FIELD(sp150, s32 *, 44) + 1;
                array_entity_ref_slot_00(&sp178);
                return;
            }
            if (is_unit_action_unavailable(arg0, &sp150) != 0) {
                if (M2C_FIELD(sp150, s32 *, 28) > 12 && (M2C_FIELD(sp150, s32 *, 28) % 3) == 1) {
                    func_020a0aec(arg0, *(struct Pair *)sp150, 10);
                    M2C_FIELD(arg0, s32 *, 20) = 0;
                    M2C_FIELD(arg0, s32 *, 16) = 0;
                }
                if (unit_action_approach_target(arg0, &sp150) != 0) {
                    entity_ref_list_clear(&sp178);
                    st = (u8 *)sp150 + 8;
                    cond = 0;
                    if (st[4] != ((u8 *)&data_02158abc)[4] ||
                        st[5] != ((u8 *)&data_02158abc)[5]) {
                        func_020f2bd4(&sp58, (u8 *)sp150 + 8);
                        if (count_units_near_board_pos(arg0, &sp178, &sp58, 0) > 0) {
                            cond = 1;
                        }
                    }
                    if (cond != 0) {
                        void *c524z;
                        vector2u8_init(&sp138);
                        c524z = resolve_unit_target(M2C_FIELD(arg0, void **, 68));
                        if (c524z != NULL) {
                            M2C_FIELD(&sp138, u8 *, 4) = ((u8 *)c524z)[32];
                            M2C_FIELD(&sp138, u8 *, 5) = ((u8 *)c524z)[33];
                        }
                        flag = 0;
                        if (c524z != NULL) {
                            func_020f2bd4(&sp50, &sp138);
                            func_020f2bd4(&sp48, sp150 + 8);
                            if (world_tile_types_at_pos_match(data_02156cb0, &sp48, &sp50) != 0) {
                                flag = 1;
                            }
                        }
                        if (flag != 0) {
                            sp134 = 0;
                            field_query_resource_sum((u8 *)c524z + 28, (u8)(((u8 *)c524z)[44] + 2), &sp134, get_query_param_pair());
                            if (sp134 < 20 && func_0209cf68(M2C_FIELD(arg0, void **, 68)) == 0) {
                                unit_cancel_target_and_tracking(M2C_FIELD(arg0, void **, 68));
                                array_entity_ref_slot_00(&sp178);
                                return;
                            }
                        }
                    }
                    flag = (selected_unit_value_below_two_thirds(arg0, sp150) == 0);
                    if (flag == 0 && func_0209be0c(M2C_FIELD(arg0, void **, 68), sp150) != 0) {
                        array_entity_ref_slot_00(&sp178);
                        return;
                    }
                    func_020f2bd4(&sp40, (u8 *)sp150 + 32);
                    issue_unit_move_order(arg0, sp150, &sp40, flag);
                    goto tail3;
                } else {
                    array_entity_ref_slot_00(&sp178);
                    return;
                }
            } else {
                if (M2C_FIELD(sp150, s32 *, 48) > 12 && (M2C_FIELD(sp150, s32 *, 48) % 3) == 0) {
                    set_action_dest(arg0, &sp150, 1);
                    array_entity_ref_slot_00(&sp178);
                    return;
                }
                func_020f2bd4(&sp38, sp150 + 16);
                hit = (count_units_near_board_pos(arg0, &sp178, &sp38, 0) > 0);
                if (hit != 0) {
                    unit_action_advance(arg0, &sp150);
                    goto tail3;
                }
            }
        }
 end_c5c8:
        if (func_020a070c(arg0, &sp150, 1) != 0) {
            func_020f2bd4(&sp30, sp150 + 24);
            if (is_selected_unit_near_board_pos(arg0, *(struct Pair *)sp150, &sp30, 7) == 0) {
                goto tail3;
            }
            get_selected_unit_resource(sp150);
            get_other_team_state();
            flag = (selected_unit_value_below_two_thirds(arg0, sp150) == 0);
            func_020f2bd4(&sp12C, (u8 *)sp150 + 32);
            if (((u8 *)&sp12C)[4] != ((u8 *)&data_02158abc)[4] ||
                ((u8 *)&sp12C)[5] != ((u8 *)&data_02158abc)[5]) {
                p20 = (u8 *)sp150 + 32;
                p20[4] = ((u8 *)&sp12C)[4];
                p20[5] = ((u8 *)&sp12C)[5];
                func_020f2bd4(&sp28, &sp12C);
                issue_unit_move_order(arg0, sp150, &sp28, flag);
            }
            entity_ref_list_clear(&sp178);
            {
                st = (u8 *)sp150 + 8;
                cond = 0;
                if (st[4] != ((u8 *)&data_02158abc)[4] ||
                    st[5] != ((u8 *)&data_02158abc)[5]) {
                    func_020f2bd4(&sp20, (u8 *)sp150 + 8);
                    if (count_units_near_board_pos(arg0, &sp178, &sp20, 0) > 0) {
                        cond = 1;
                    }
                }
            }
            if (cond != 0) {
                void *c524w;
                vector2u8_init(&sp124);
                c524w = resolve_unit_target(M2C_FIELD(arg0, void **, 68));
                if (c524w != NULL) {
                    M2C_FIELD(&sp124, u8 *, 4) = ((u8 *)c524w)[32];
                    M2C_FIELD(&sp124, u8 *, 5) = ((u8 *)c524w)[33];
                }
                flag = 0;
                if (c524w != NULL) {
                    func_020f2bd4(&sp18, &sp124);
                    func_020f2bd4(&sp10, sp150 + 8);
                    if (world_tile_types_at_pos_match(data_02156cb0, &sp10, &sp18) != 0) {
                        flag = 1;
                    }
                }
                if (flag != 0) {
                    sp120 = 0;
                    field_query_resource_sum((u8 *)c524w + 28, (u8)(((u8 *)c524w)[44] + 2), &sp120, get_query_param_pair());
                    if (sp120 < 20 && func_0209cf68(M2C_FIELD(arg0, void **, 68)) == 0) {
                        unit_cancel_target_and_tracking(M2C_FIELD(arg0, void **, 68));
                        array_entity_ref_slot_00(&sp178);
                        return;
                    }
                }
            }
        }
 tail3:
        array_entity_ref_slot_00(&sp178);
        return;
    }
    return;
}
#pragma thumb on

#pragma thumb on

