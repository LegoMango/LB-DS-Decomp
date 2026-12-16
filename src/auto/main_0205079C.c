/* 3 functions from 0x0205079C to 0x0205152C (main), found by ds-decomp. */
#include "common.h"

struct Pair { u8 x; u8 y; };

void func_0205079c(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 get_entity_at_queried_pos(void *);
    s32 get_selected_unit_resource(void *);
    s32 get_other_team_state(void);
    s32 team_state_contains_kind(s32, s32);
    s32 has_distinct_parent_ref(s32);
    void unit_pos_list_remove_ref(s32, void *);
    s32 sim_attack_target_check(s32, s32);
    void widget_action_set_kind(s32, s32);
    s32 get_unit_world_pos(s32, s32);
    void fx_pos_init_from_entity(void *, s32);
    s32 catalog_get_part_offset(s32);
    void copy_byte_board_pos(void *, s32);
    void vector2f_init_xy(void *, void *, void *);
    void fx_accumulate(void *, void *, void *);
    void vec2_sub(void *, void *, void *);
    void fx_copy(void *, void *);
    void fx_negate(void *, void *);
    void set_unit_facing(s32, void *);
    void set_unit_aux_state(s32, s32);
    s32 sim_unit_get_body_radius(s32);
    s32 rng_get_context(void);
    s32 entity_info_has_no_target(s32);
    void unit_pos_list_register_pair(s32, void *);
    u16 rng_next_scaled(s32, void *, s32, s32);
    s32 unit_pair_stat_vs_entity(s32, s32);
    s32 sim_unit_stats_one_field_ptr(s32, s32);
    void fx_mul12_scale_in_place_and_out(void *, void *, void *);
    s32 get_hud_context(void);
    void Hud_SetIconByType(s32, struct Pair, s32);
    u8 *getInputFlags(void);
    void get_query_state(void);
    u8 *get_queried_team_ref(void);
    void sim_unit_value_update(s32, s32);
    void sim_action_advance(s32, s32);
    s32 entity_info_has_target(s32);
    void sim_update_selection_marker(s32, s32, s32);
    s32 gfx_id_is_valid(s32);
    void *catalog_object_resolve(s32);
    void resolve_spell_source_ref(void *, void *, void *, s32);
    s32 get_entity_at_query_pos_flag1(void *);
    void vec2_add(void *, void *, void *);
    void sim_entity_set_position_fx(s32, void *, void *, s32, s32);
    void sim_unit_update_hint(s32);
    s32 get_unit_board_pos(s32, s32);
    s32 sim_entity_command_create_for_unit_category(s32, void *);
    void sim_entity_set_queued_action(s32, s32, void *, s32);

    extern void *g_spell_source_tracker;
    extern M2C_UNK data_02148b3c;

    u8 spC0[12];
    u8 spB4[12];
    u8 spA8[12];
    u8 sp9C[12];
    u8 sp90[12];
    u8 sp84[12];
    u8 sp78[12];
    u8 sp70[8];
    u8 sp68[8];
    s32 sp60[2];
    u8 sp58[8];
    s32 sp54;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    s32 sp44;
    u8 sp3C[8];
    u8 sp34[8];
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 sp0C;
    struct Pair pair;
    struct Pair sp06;
    struct Pair sp04;

    s32 r4;
    s32 r5;
    s32 r6;
    s32 r7;
    s32 r8;
    BOOL flag;
    u32 type;
    u32 id;
    s32 r0_bit;
    s32 b3;
    s32 b2;
    s32 b1;
    s32 tmp;
    u32 half;

    r4 = arg1;
    pair = *(struct Pair *)(r4 + 220);
    r5 = arg0;

    r6 = get_entity_at_queried_pos((void *)(r5 + 24));
    if (r6 == 0) {
        widget_action_set_kind(r5, 3);
        return;
    }
    if (*(u8 *)(r6 + 551) == 0) {
        widget_action_set_kind(r5, 0);
        return;
    }
    get_selected_unit_resource((void *)(r5 + 24));
    r7 = get_other_team_state();
    if (r7 != 0 && team_state_contains_kind(r7, get_selected_unit_resource((void *)&pair)) != 0) {
        widget_action_set_kind(r5, 6);
        return;
    }
    if (has_distinct_parent_ref(r6) != 0) {
        unit_pos_list_remove_ref(r6, (void *)&pair);
        widget_action_set_kind(r5, 5);
        return;
    }
    if (sim_attack_target_check(r5, r4) == 0) {
        unit_pos_list_remove_ref(r6, (void *)&pair);
        widget_action_set_kind(r5, 4);
        return;
    }

    fx_pos_init_from_entity(spC0, get_unit_world_pos(r6, 0));
    copy_byte_board_pos(sp70, catalog_get_part_offset(*(s32 *)(r6 + 224)));
    sp54 = (s32)(((u32)sp70[4] >> 1) << 12);
    sp50 = (s32)(((u32)sp70[5] >> 1) << 12);
    vector2f_init_xy(sp84, &sp54, &sp50);
    sp1C = *(s32 *)&sp84[4];
    fx_accumulate(&sp20, &spC0[4], &sp1C);
    sp24 = *(s32 *)&sp84[8];
    fx_accumulate(&sp28, &spC0[8], &sp24);
    fx_pos_init_from_entity(spB4, get_unit_world_pos(r4, 0));
    copy_byte_board_pos(sp68, catalog_get_part_offset(*(s32 *)(r4 + 224)));
    sp4C = (s32)(((u32)sp68[4] >> 1) << 12);
    sp48 = (s32)(((u32)sp68[5] >> 1) << 12);
    vector2f_init_xy(sp78, &sp4C, &sp48);
    sp0C = *(s32 *)&sp78[4];
    fx_accumulate(&sp10, &spB4[4], &sp0C);
    sp14 = *(s32 *)&sp78[8];
    fx_accumulate(&sp18, &spB4[8], &sp14);
    vec2_sub(spA8, spC0, spB4);

    b1 = 0;
    b2 = 0;
    b3 = 0;
    r7 = *(s32 *)(*(s32 *)(r4 + 224) + 4);
    if (*(u8 *)(r7 + 22) == 0 && *(u8 *)(r7 + 23) == 0) {
        b1 = 1;
    }
    if (b1 != 0 && *(u8 *)(r7 + 24) != 0) {
        b2 = 1;
    }
    if (b2 != 0 && *(u8 *)(r7 + 26) != 0) {
        b3 = 1;
    }
    if (b3 != 0) {
        sp44 = *(s32 *)&spA8[8];
        r7 = *(s32 *)&spA8[4];
        fx_copy(&spA8[4], &sp44);
        *(s32 *)&sp3C[4] = r7;
        fx_negate(sp3C, &sp3C[4]);
        fx_copy(&spA8[8], sp3C);
        set_unit_facing(r4, spA8);
    }

    if (*(s32 *)(r4 + 12) != 0) {
        type = *(u8 *)(*(s32 *)(*(s32 *)(r4 + 352) + 8) + 92);
        switch (type) {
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
            flag = TRUE;
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        default:
            flag = FALSE;
            break;
        }
        if (!flag) {
            set_unit_aux_state(r4, 2);
        }
    }

    *(s32 *)(r5 + 36) += 1;
    r7 = sim_unit_get_body_radius(r4);
    r8 = *(s32 *)(r4 + 412);
    if ((u32)(r8 + r7) > (u32)*(s32 *)(rng_get_context() + 2228)) {
        return;
    }

    if (entity_info_has_no_target(r4) != 0) {
        unit_pos_list_register_pair(r6, (void *)&pair);
        tmp = *(s32 *)(rng_get_context() + 2228);
        r7 = 0;
        *(s32 *)(r4 + 412) = tmp;
        r8 = *(u16 *)(*(s32 *)(*(s32 *)(r4 + 352) + 8) + 106);
        if (r8 != 0) {
            r7 = rng_next_scaled(rng_get_context(), &data_02148b3c, 386, r8);
            tmp = unit_pair_stat_vs_entity(r4, r6);
            sp60[0] = (r7 + tmp) << 12;
            tmp = sim_unit_stats_one_field_ptr(r6, sp60[0]);
            *(s32 *)&sp34[4] = *(s32 *)tmp;
            fx_mul12_scale_in_place_and_out(sp34, sp60, &sp34[4]);
            tmp = sp60[0];
            half = *(u16 *)(r6 + 256 + 160);
            r7 = 0;
            if (half > (u32)(((u32)tmp << 4) >> 16)) {
                r7 = (u16)(half - (u32)(((u32)tmp << 4) >> 16));
            }
        }
        Hud_SetIconByType(get_hud_context(), pair, 2);
        {
            u8 *q;
            q = getInputFlags();
            if (q[1] != 0 && *(u8 *)(*(s32 *)(*(s32 *)(r4 + 352) + 8) + 92) == 0) {
                get_query_state();
                q = get_queried_team_ref();
                if (*(u8 *)(r4 + 228) == *q) {
                    r7 = 0;
                }
                sim_unit_value_update(r6, r7);
                sim_action_advance(r5, 1);
            }
        }
        if (r7 != 0) {
            return;
        }
        widget_action_set_kind(r5, 0);
        return;
    }

    if (entity_info_has_target(r4) == 0) {
        return;
    }

    sim_update_selection_marker(r5, r4, 0);
    r7 = *(u16 *)(*(s32 *)(*(s32 *)(r4 + 352) + 8) + 102);
    if (gfx_id_is_valid(r7) == 0) {
        widget_action_set_kind(r5, 2);
        return;
    }

    tmp = r7;
    r7 = (s32)g_spell_source_tracker;
    resolve_spell_source_ref(&sp04, (void *)r7, catalog_object_resolve(tmp), r4 + 220);
    sp06 = sp04;
    r7 = get_entity_at_query_pos_flag1(&sp06);
    if (r7 == 0) {
        return;
    }

    tmp = *(s32 *)(rng_get_context() + 2228);
    *(s32 *)(r4 + 412) = tmp;
    sim_update_selection_marker(r5, r4, 1);

    type = *(u8 *)(*(s32 *)(*(s32 *)(r4 + 352) + 8) + 92);
    if (type != 13 && type != 14 && type != 15) {
        goto is_other;
    }

    sp30 = 32768;
    sp2C = 32768 - 0x20000;
    vector2f_init_xy(sp9C, &sp30, &sp2C);
    vec2_add(sp90, (void *)get_unit_world_pos(r4, 0), sp9C);
    sim_entity_set_position_fx(r7, sp90, &data_02148b3c, 486, 0);
    goto after_call;

is_other:
    sim_entity_set_position_fx(r7, (void *)get_unit_world_pos(r4, 0), &data_02148b3c, 490, 0);

after_call:
    r0_bit = 0;
    id = (u16)(*(u16 *)(*(s32 *)(*(s32 *)(r4 + 352) + 8) + 102) + 65351);
    if (id <= 15) {
        if ((35889 & (1 << id)) != 0) {
            r0_bit = 1;
        }
    }

    flag = *(u8 *)(*(s32 *)(*(s32 *)(r4 + 224) + 4) + 27);
    if (flag == 0) {
        type = *(u8 *)(*(s32 *)(*(s32 *)(r4 + 352) + 8) + 92);
        switch (type) {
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
            flag = TRUE;
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        default:
            flag = FALSE;
            break;
        }
    }
    if (!flag) {
        flag = r0_bit;
    }

    *(u8 *)(r7 + 388) = flag;
    sim_unit_update_hint(r7 + 4);
    *(u8 *)(r7 + 358) = *(u8 *)(r5 + 24);
    *(u8 *)(r7 + 359) = *(u8 *)(r5 + 25);
    copy_byte_board_pos(sp58, get_unit_board_pos(r6, 0));
    sim_entity_set_queued_action(r7, sim_entity_command_create_for_unit_category(r7, sp58), &data_02148b3c, 509);
    Hud_SetIconByType(get_hud_context(), pair, 2);
    sim_action_advance(r5, 1);
}

void func_02050f3c(s32 arg0, s32 arg1) {
    s32 entity_info_has_target(s32);
    void make_global_pos_query(void *, s32);
    s32 get_pos_tile_type(void *);
    void widget_action_set_kind(s32, s32);
    s32 sim_attack_target_check(s32, s32);
    void init_byte_board_pos(void *, s32, s32);
    void add_byte_board_pos(void *, void *, void *);
    s32 get_unit_board_pos(s32, s32);
    void vector2f_init_xy(void *, void *, void *);
    void set_unit_facing(s32, void *);
    s32 is_flag_set(s32);
    void set_unit_aux_state(s32, s32);
    s32 sim_unit_get_body_radius(s32);
    s32 rng_get_context(void);
    s32 entity_info_has_no_target(s32);
    void floor_set_tile_flag_at_query_pos(void *, s32);
    s32 terrain_tile_sim_event_create(s32);
    void AddText(s32, s32);
    s32 get_hud_context(void);
    void Hud_SetIconByType(s32, struct Pair, s32);
    void sim_action_advance(s32, s32);
    void sim_update_selection_marker(s32, s32, s32);
    s32 gfx_id_is_valid(s32);
    void *catalog_object_resolve(s32);
    void resolve_spell_source_ref(void *, void *, void *, s32);
    s32 get_entity_at_query_pos_flag1(void *);
    s32 get_unit_world_pos(s32, s32);
    void vec2_add(void *, void *, void *);
    void sim_entity_set_position_fx(s32, void *, void *, s32, s32);
    void sim_unit_update_hint(s32);
    u8 *get_current_ref(void);
    void copy_byte_board_pos(void *, s32);
    s32 sim_entity_command_create_for_unit_category(s32, void *);
    void sim_entity_set_queued_action(s32, s32, void *, s32);

    extern void *g_spell_source_tracker;
    extern M2C_UNK data_02148b3c;

    u8 sp84[12];
    u8 sp78[12];
    u8 sp6c[12];
    u8 sp60[12];
    u8 sp54[12];
    u8 sp48[12];
    u8 sp3c[12];
    u8 sp34[8];
    u8 sp2c[8];
    u8 sp24[8];
    u8 sp1c[8];
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 sp0c;
    struct Pair pair;
    struct Pair sp6;
    struct Pair sp4;

    s32 r4;
    s32 r5;
    s32 r6;
    s32 r7;
    s32 r8;
    s32 r9;
    BOOL flag;
    u32 type;
    u8 *temp;
    u32 id;
    s32 r0_bit;
    u32 temp_r6;

    r4 = arg1;
    pair = *(struct Pair *)(r4 + 220);
    r5 = arg0;

    if (entity_info_has_target(r4) != 0) {
        type = *(u8 *)(*(s32 *)(*(s32 *)(r4 + 352) + 8) + 92);
        if (type != 6 && type != 14 && type != 15) {
            make_global_pos_query(sp84, r5 + 28);
            if (get_pos_tile_type(sp84) != 1) {
                widget_action_set_kind(r5, 3);
                return;
            }
        }
    }

    if (sim_attack_target_check(r5, r4) == 0) {
        widget_action_set_kind(r5, 4);
        return;
    }

    init_byte_board_pos(sp34, 12, 8);
    add_byte_board_pos(sp2c, (void *)(r5 + 28), sp34);
    add_byte_board_pos(sp24, (void *)get_unit_board_pos(r4, 0), sp34);

    sp18 = (sp2c[4] - sp24[4]) << 12;
    sp14 = (sp2c[5] - sp24[5]) << 12;
    vector2f_init_xy(sp78, &sp18, &sp14);
    set_unit_facing(r4, sp78);

    r6 = is_flag_set(31);
    make_global_pos_query(sp6c, r5 + 28);
    if (r6 == 0 && get_pos_tile_type(sp6c) != 1) {
        r6 = 1;
    }

    if (*(s32 *)(r4 + 12) != 0) {
        type = *(u8 *)(*(s32 *)(*(s32 *)(r4 + 352) + 8) + 92);
        switch (type) {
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
            flag = TRUE;
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        default:
            flag = FALSE;
            break;
        }
        if (!flag) {
            set_unit_aux_state(r4, 2);
        }
    }

    *(s32 *)(r5 + 36) += 1;
    r8 = sim_unit_get_body_radius(r4);
    r9 = *(s32 *)(r4 + 412);
    r7 = *(s32 *)(rng_get_context() + 2228);
    if ((u32)(r9 + r8) > (u32)r7) {
        return;
    }

    if (entity_info_has_no_target(r4) != 0) {
        make_global_pos_query(sp60, r5 + 28);
        if (r6 == 0 || get_pos_tile_type(sp60) != 1) {
            widget_action_set_kind(r5, 3);
            return;
        }
        *(s32 *)(r4 + 412) = r7;
        floor_set_tile_flag_at_query_pos(sp60, 0);
        r4 = rng_get_context();
        AddText(r4 + 48, terrain_tile_sim_event_create(r5 + 28));
        Hud_SetIconByType(get_hud_context(), pair, 2);
        sim_action_advance(r5, 1);
        widget_action_set_kind(r5, 0);
        return;
    }

    if (entity_info_has_target(r4) == 0) {
        return;
    }

    sim_update_selection_marker(r5, r4, 0);
    make_global_pos_query(sp54, r5 + 28);
    if (r6 == 0 || get_pos_tile_type(sp54) != 1) {
        widget_action_set_kind(r5, 3);
        return;
    }

    r6 = *(u16 *)(*(s32 *)(*(s32 *)(r4 + 352) + 8) + 102);
    if (gfx_id_is_valid(r6) == 0) {
        widget_action_set_kind(r5, 2);
        return;
    }

    temp_r6 = r6;
    r6 = (s32)g_spell_source_tracker;
    resolve_spell_source_ref(&sp4, (void *)r6, catalog_object_resolve(temp_r6), r4 + 220);
    sp6 = sp4;
    r6 = get_entity_at_query_pos_flag1(&sp6);
    if (r6 == 0) {
        return;
    }

    *(s32 *)(r4 + 412) = r7;
    sim_update_selection_marker(r5, r4, 1);

    type = *(u8 *)(*(s32 *)(*(s32 *)(r4 + 352) + 8) + 92);
    if (type != 13 && type != 14 && type != 15) {
        goto is_other;
    }

    r7 = 32768;
    sp10 = r7;
    sp0c = r7 - 131072;
    vector2f_init_xy(sp48, &sp10, &sp0c);
    vec2_add(sp3c, (void *)get_unit_world_pos(r4, 0), sp48);
    sim_entity_set_position_fx(r6, sp3c, &data_02148b3c, 715, 0);
    goto after_call;

is_other:
    r7 = 0;
    sim_entity_set_position_fx(r6, (void *)get_unit_world_pos(r4, 0), &data_02148b3c, 719, r7);

after_call:
    r0_bit = 0;
    id = (u16)(*(u16 *)(*(s32 *)(*(s32 *)(r4 + 352) + 8) + 102) + 65351);
    if (id <= 15) {
        if ((35889 & (1 << id)) != 0) {
            r0_bit = 1;
        }
    }

    flag = *(u8 *)(*(s32 *)(*(s32 *)(r4 + 224) + 4) + 27);
    if (flag == 0) {
        type = *(u8 *)(*(s32 *)(*(s32 *)(r4 + 352) + 8) + 92);
        switch (type) {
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
            flag = TRUE;
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        default:
            flag = FALSE;
            break;
        }
    }
    if (!flag) {
        flag = r0_bit;
    }

    *(u8 *)(r6 + 388) = flag;
    sim_unit_update_hint(r6 + 4);
    temp = get_current_ref();
    *(u8 *)(r6 + 358) = temp[0];
    *(u8 *)(r6 + 359) = temp[1];
    copy_byte_board_pos(sp1c, r5 + 28);
    sim_entity_set_queued_action(r6, sim_entity_command_create_for_unit_category(r6, sp1c), &data_02148b3c, 738);
    Hud_SetIconByType(get_hud_context(), pair, 2);
    sim_action_advance(r5, 1);
}

void add_byte_board_pos(void *out, void *lhs, void *rhs) {
    M2C_UNK vector2u8_init();
    /* Installs the vector2u8 vtable on `out`, then writes the s8 x/y sums of the
     * two tagged byte board positions `lhs` and `rhs`.
     * NOTE (same execution): board_pos_delta runs the same load/add pair but
     * writes s16 differences into a FieldViewPoint. */
    vector2u8_init();
    M2C_FIELD(out, s8 *, BOARD_POS_X) = (s8)(M2C_FIELD(lhs, u8 *, BOARD_POS_X) + M2C_FIELD(rhs, u8 *, BOARD_POS_X));
    M2C_FIELD(out, s8 *, BOARD_POS_Y) = (s8)(M2C_FIELD(lhs, u8 *, BOARD_POS_Y) + M2C_FIELD(rhs, u8 *, BOARD_POS_Y));
}
