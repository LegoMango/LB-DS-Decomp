/* 14 functions from 0x0205A6C4 to 0x0205B384 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u8 b0;
    u8 b1;
} Pair;

void effect_tile_footprint(void *out, s32 pos, s32 size, void *b) {
 extern s32 g_current_floor[2];
 s32 floor_get_width(s32); s32 floor_get_height(s32);
 void fx_add_q12_from_int_alias(s32 *, void *, s32);
 M2C_UNK vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
 void world_fx_to_byte_board_pos(void *, void *); void fx_copy(void *, s32 *);
 s32 w1, h1, t, u, xx, yy, width, height;
 s16 xmax, ymax;
 s32 point[3], p2[3], p3[3], p4[3];
 u8 tile1[8], tile2[8], tile3[8], tile4[8];
 s32 vx, vy, vx1, vy1, vx2, vy2, vx3, vy3, vx4, vy4;
 s32 t22, t21, t32, t31, t42, t41;
 u8 *o, *sz, *bb;
 s32 *g = g_current_floor;
 width=floor_get_width(g[0]); height=floor_get_height(g[0]);
 xmax=(s16)(width*24); ymax=(s16)(height*16);
 o = out; sz = (u8 *)size; bb = b;
 t=(s16)(((s16)(sz[4]*24)-bb[4])/2); u=(s16)(sz[5]*16);
 fx_add_q12_from_int_alias(&vx,(void *)(pos+4),t); xx=(s16)(vx>>12);
 fx_add_q12_from_int_alias(&vy,(void *)(pos+8),u); yy=(s16)(vy>>12);
 if(xx<0 || xx>xmax) { if(xx>xmax) xx=xmax; else if(xx<0) xx=0; }
 if(yy<0 || yy>ymax) { if(yy>ymax) yy=ymax; else if(yy<0) yy=0; }
 vx1=xx<<12; vy1=yy<<12; vector2f_init_xy(point,&vx1,&vy1);
 world_fx_to_byte_board_pos(tile1,point);
 w1=width-1;
 tile1[4]=(u8)w1>tile1[4]?tile1[4]:(u8)w1;
 h1=height-1;
 tile1[5]=(u8)h1>tile1[5]?tile1[5]:(u8)h1;
 o[4]=tile1[4]; o[5]=tile1[5];
 yy=(s16)(yy-bb[5]);
 if(yy<0 || yy>ymax) { if(yy>=ymax) yy=ymax; if(yy<0) yy=0; }
 vx2=xx<<12; vy2=yy<<12; vector2f_init_xy(p2,&vx2,&vy2);
 t21=p2[1]; fx_copy(&point[1],&t21); t22=p2[2]; fx_copy(&point[2],&t22);
 world_fx_to_byte_board_pos(tile2,point);
 tile2[4]=(u8)w1>tile2[4]?tile2[4]:(u8)w1;
 tile2[5]=(u8)h1>tile2[5]?tile2[5]:(u8)h1;
 o[12]=tile2[4]; o[13]=tile2[5];
 xx=(s16)(xx+bb[4]);
 if(xx<0 || xx>xmax) { if(xx>=xmax) xx=xmax; if(xx<0) xx=0; }
 vx3=xx<<12; vy3=yy<<12; vector2f_init_xy(p3,&vx3,&vy3);
 t31=p3[1]; fx_copy(&point[1],&t31); t32=p3[2]; fx_copy(&point[2],&t32);
 world_fx_to_byte_board_pos(tile3,point);
 tile3[4]=(u8)w1>tile3[4]?tile3[4]:(u8)w1;
 tile3[5]=(u8)h1>tile3[5]?tile3[5]:(u8)h1;
 o[20]=tile3[4]; o[21]=tile3[5];
 yy=(s16)(yy+bb[5]);
 if(yy<0 || yy>ymax) { if(yy>=ymax) yy=ymax; if(yy<0) yy=0; }
 vx4=xx<<12; vy4=yy<<12; vector2f_init_xy(p4,&vx4,&vy4);
 t41=p4[1]; fx_copy(&point[1],&t41); t42=p4[2]; fx_copy(&point[2],&t42);
 world_fx_to_byte_board_pos(tile4,point);
 tile4[4]=(u8)w1>tile4[4]?tile4[4]:(u8)w1;
 tile4[5]=(u8)h1>tile4[5]?tile4[5]:(u8)h1;
 o[28]=tile4[4]; o[29]=tile4[5];
}
s32 sim_collectable_item_slot_03(void *arg0) {
    void *catalog_get_part_offset(void *);
    void byte_board_pos_scale_8(void *, void *);
    void effect_tile_footprint(void *, s32, s32, void *);
    s32 has_distinct_parent_ref(void);
    s32 get_unit_world_pos(void *, s32);
    s32 effect_tiles_visible(s32, void *);
    void vector2u8_init(void *);
    void init_byte_board_pos(void *, u8, u8);
    extern s32 g_field_view;
    CollectableItemFootprint sp;
    u8 *partInfo;
    void *partShape;
    u8 cursorX, cursorY, flag;

    /* Vtable slot 03: skip distinct-parent units and items with no footprint,
     * then seed a board cursor from the part info, turn the unit's world position
     * plus the catalog part shape into four tile coordinates, and report whether
     * any of them is visible on the field view.  The same tail is used by the
     * particle/effect culling probes and by sim_bridge_slot_03. */
    if (has_distinct_parent_ref() != 0)
        return 0;
    partInfo = *(u8 **)(*(u8 **)((u8 *)arg0 + SIM_ENT_INFO_PTR) + 4);
    cursorX = ((volatile u8 *)partInfo)[PART_INFO_CURSOR_X];
    cursorY = ((volatile u8 *)partInfo)[PART_INFO_CURSOR_Y];
    flag = ((volatile u8 *)partInfo)[PART_INFO_FLAG];
    sp.cursorX = cursorX;
    sp.cursorY = cursorY;
    if (flag == 0 && (sp.cursorX & 255) == 0 && (sp.cursorY & 255) == 0)
        return 0;
    init_byte_board_pos(&sp.cursor, sp.cursorX, sp.cursorY);
    byte_board_pos_scale_8(&sp.scaledCursor, &sp.cursor);
    vector2u8_init(&sp.tiles[0]);
    vector2u8_init(&sp.tiles[1]);
    vector2u8_init(&sp.tiles[2]);
    vector2u8_init(&sp.tiles[3]);
    partShape = catalog_get_part_offset(*(void **)((u8 *)arg0 + SIM_ENT_INFO_PTR));
    effect_tile_footprint(sp.tiles, get_unit_world_pos(arg0, 0), (s32)partShape, &sp.scaledCursor);
    return effect_tiles_visible(g_field_view, sp.tiles) != 0;
}

void entity_release_command(void *entity) {
    M2C_UNK anim_group_request_anim(s32, M2C_UNK);
    s32 owner;

    /* Release a sim entity's pending command: when it has an owning anim-group
     * controller, stop the animation (id 0); otherwise mark its aux state dirty
     * and clear the cached aux argument so the next step re-applies it.
     * NOTE (same execution): the owner-anim branch and the dirty-aux fallback are
     * the inverse of set_unit_aux_state, and the guarded release shape matches
     * timer_base_release. */
    owner = M2C_FIELD(entity, s32 *, SIM_ENT_OWNER);
    if (owner != 0) {
        anim_group_request_anim(owner, 0);
        return;
    }
    M2C_FIELD(entity, s8 *, SIM_ENT_DIRTY_AUX) = 1;
    M2C_FIELD(entity, s32 *, SIM_ENT_AUX_PTR) = 0;
}

void set_unit_facing(s32, s32);
void sim_npc_wander_direction(void *unit) {
    s32 rng_get_context();
    M2C_UNK vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
    M2C_UNK register_cleanup(M2C_UNK *, M2C_UNK *, M2C_UNK *);
    s32 rng_next_scaled(s32, M2C_UNK *, s32, M2C_UNK);
    extern M2C_UNK data_0214957c;
    extern M2C_UNK data_02149588;
    extern M2C_UNK data_02149594;
    extern M2C_UNK data_021495a0;
    extern M2C_UNK data_021495ac;
    extern M2C_UNK data_021495b8;
    extern M2C_UNK data_021495c4;
    extern M2C_UNK data_021495d0;
    extern M2C_UNK g_dummy_zero_ref;
    extern M2C_UNK g_facing_init_flags;
    extern M2C_UNK data_02154fb8;
    extern M2C_UNK data_02154fc4;
    extern M2C_UNK data_02154fd0;
    extern M2C_UNK data_02154fdc;
    extern M2C_UNK data_02154fe8;
    extern M2C_UNK data_02154ff4;
    extern M2C_UNK data_02155000;
    extern M2C_UNK data_02155018;
    extern M2C_UNK vector2f_slot_00;
    s32 x0, y0, x1, y1, x2, y2, x3, y3, x4, y4, x5, y5, x6, y6, x7, y7;
    s32 tile_kind;
    s32 dir_index;

    /* Build the eight fixed-point direction vectors once, then step the unit's
     * wander direction by a random -1/0/+1 and apply the selected vector.
     * All eight init/link blocks have the same execution; only the (x, y) pair
     * and the destination slot differ. Skip units with no override flag that
     * stand on tile kind 5 or 6. */
    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, 224), void **, 4), u8 *, 8) == 0) {
        tile_kind = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, 352), void **, 8), u8 *, 92);
        if ((tile_kind != 6) && (tile_kind != 5)) {
            goto setup_vectors;
        }
        return;
    }
setup_vectors:
    if (!(M2C_FIELD(&g_facing_init_flags, s32 *, 4) & 1)) {
        x0 = 0;
        y0 = -4096;
        vector2f_init_xy(&data_0214957c, &x0, &y0);
        register_cleanup(&data_0214957c, &vector2f_slot_00, &data_02154fb8);
        x1 = 4096;
        y1 = -4096;
        vector2f_init_xy(&data_02149588, &x1, &y1);
        register_cleanup(&data_02149588, &vector2f_slot_00, &data_02155018);
        x2 = 4096;
        y2 = 0;
        vector2f_init_xy(&data_02149594, &x2, &y2);
        register_cleanup(&data_02149594, &vector2f_slot_00, &data_02154fc4);
        x3 = 4096;
        y3 = 4096;
        vector2f_init_xy(&data_021495a0, &x3, &y3);
        register_cleanup(&data_021495a0, &vector2f_slot_00, &data_02154fd0);
        x4 = 0;
        y4 = 4096;
        vector2f_init_xy(&data_021495ac, &x4, &y4);
        register_cleanup(&data_021495ac, &vector2f_slot_00, &data_02154fdc);
        x5 = -4096;
        y5 = 4096;
        vector2f_init_xy(&data_021495b8, &x5, &y5);
        register_cleanup(&data_021495b8, &vector2f_slot_00, &data_02154fe8);
        x6 = -4096;
        y6 = 0;
        vector2f_init_xy(&data_021495c4, &x6, &y6);
        register_cleanup(&data_021495c4, &vector2f_slot_00, &data_02154ff4);
        x7 = -4096;
        y7 = -4096;
        vector2f_init_xy(&data_021495d0, &x7, &y7);
        register_cleanup(&data_021495d0, &vector2f_slot_00, &data_02155000);
        M2C_FIELD(&g_facing_init_flags, s32 *, 4) = (s32)(M2C_FIELD(&g_facing_init_flags, s32 *, 4) | 1);
    }
    dir_index = M2C_FIELD(unit, s32 *, 332) + (s8)((s8)rng_next_scaled(rng_get_context(), &g_dummy_zero_ref, 1134, 3) - 1);
    if (dir_index < 0) {
        dir_index += 8;
    }
    dir_index %= 8;
    set_unit_facing(unit, (dir_index * 12) + (s32)&data_0214957c);
    M2C_FIELD(unit, s32 *, 332) = dir_index;
}

/* Vtable slot 02 of the collectable item: return its offset descriptor. When the
 * part-info flag is set, use the part-info record's embedded offset at
 * PART_INFO_OFFSET; otherwise scale the item's Q12 stat at SIM_ENT_STATS_BASE + 8
 * to world units with get_scaled_sim_offset.
 * NOTE (same execution): the scaled-stats fallback is also taken by
 * sim_bridge_slot_02 (main_0205E244.c), which has no part-info flag test. */
void *sim_collectable_item_get_offset(void *entity) {
    void *get_scaled_sim_offset(void *);
    void *partInfo;

    partInfo = M2C_FIELD(M2C_FIELD(entity, void **, SIM_ENT_INFO_PTR), void **, 4);
    if (M2C_FIELD(partInfo, u8 *, PART_INFO_FLAG) != 0) {
        return partInfo + PART_INFO_OFFSET;
    }
    return get_scaled_sim_offset(entity + SIM_ENT_STATS_BASE);
}

/* Whether the group owned by `groupOwner` can engage the unit at board query `queryPos`:
 * neither unit may carry the distinct-parent/collectable info gate, a selected unit must exist,
 * category-5 owners reject units with stat 3 set, and the group must have spare capacity for
 * the selected unit's category.
 * Same execution: the info-gate prefix is shared with get_unit_category,
 * sim_collectable_item_slot_03 and the sim slot-08 command validators; the category/capacity
 * tail is shared with func_0205b2fc and is_unit_action_unavailable. */
s32 unit_can_engage_at_query_pos(void *groupOwner, void *queryPos) {
    s32 unit_info_tile_type_stat(s32, s32);
    u32 unit_group_capacity_left(void *, s32);
    u8 get_unit_category(void *);
    void *get_selected_unit(void *);
    void *get_entity_at_query_pos(void *);
    void *entityAtPos;
    void *selectedUnit;

    if (*(u8 *)(*(u8 **)(*(u8 **)((u8 *)groupOwner + SIM_ENT_INFO_PTR) + SIM_ENT_INFO_GATE_PTR) + SIM_ENT_INFO_GATE_BYTE) != 0) {
        return 0;
    }
    entityAtPos = get_entity_at_query_pos(queryPos);
    if (entityAtPos == NULL) {
        return 0;
    }
    if (*(u8 *)(*(u8 **)(*(u8 **)((u8 *)entityAtPos + SIM_ENT_INFO_PTR) + SIM_ENT_INFO_GATE_PTR) + SIM_ENT_INFO_GATE_BYTE) == 0) {
        selectedUnit = get_selected_unit(queryPos);
        if (selectedUnit == NULL) {
            return 0;
        }
        if (*(u8 *)(*(u8 **)(*(u8 **)((u8 *)groupOwner + SIM_ENT_UNIT_INFO) + SIM_ENT_UNIT_INFO_DETAIL) + SIM_ENT_UNIT_CATEGORY) == 5) {
            if (unit_info_tile_type_stat(*(s32 *)((u8 *)selectedUnit + SIM_ENT_INFO_PTR), 3) != 0) {
                return 0;
            }
        }
        if (unit_group_capacity_left(groupOwner, get_unit_category(selectedUnit)) >= 1) {
            return 1;
        }
    }
    return 0;
}

u32 unit_group_capacity_left(void *unit, s32 wantedCategory) {
    u8 unit_category_base_capacity(s32);
    u8 get_unit_category(void *unit);
    void *get_entity_at_query_pos(void *pos);
    u8 capacityLeft;
    s32 index;
    s32 offset;
    u32 memberCategory;
    void *queriedUnit;

    /* Start from the group owner's base capacity for the wanted category, then
     * subtract one for every member of its ref pair_vec that still occupies a
     * tile and whose simplified category matches the filter (0..3 match 0..3,
     * 4 matches 4, 6 matches any member). NOTE (same execution):
     * inventory_count_used_with_filter walks the same 2-byte-ref vector with the
     * same index/offset loop, but counts matches upward instead of subtracting
     * from a base capacity. */
    capacityLeft = unit_category_base_capacity(*(s32 *)((u8 *)unit + SIM_ENT_INFO_PTR));
    index = 0;
    if (*(s32 *)((u8 *)unit + UNIT_GROUP_REF_VEC + PAIR_VEC_COUNT) > 0) {
        offset = 0;
        do {
            queriedUnit = get_entity_at_query_pos((void *)(*(s32 *)((u8 *)unit + UNIT_GROUP_REF_VEC + PAIR_VEC_LIST) + offset));
            if (queriedUnit != 0) {
                switch (wantedCategory) {
                case 0:
                case 1:
                case 2:
                case 3:
                    memberCategory = get_unit_category(queriedUnit);
                    switch (memberCategory) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                        capacityLeft -= 1;
                        break;
                    }
                    break;
                case 4:
                    if (get_unit_category(queriedUnit) == 4) {
                        capacityLeft -= 1;
                    }
                    break;
                case 6:
                    capacityLeft -= 1;
                    break;
                }
            }
            index += 1;
            offset += 2;
        } while (index < *(s32 *)((u8 *)unit + UNIT_GROUP_REF_VEC + PAIR_VEC_COUNT));
    }
    return capacityLeft;
}

u8 get_unit_category(void *unit) {
    extern u8 g_unit_kind_to_category[];
    void *gate = M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_INFO_PTR), void **, SIM_ENT_INFO_GATE_PTR);

    /* Simplify a sim unit's kind byte into its category: a set info-gate byte means
     * no category (6), otherwise map the unit-info kind through the table. NOTE
     * (same execution): the info-gate prefix is shared with sim_collectable_item_slot_03,
     * unit_can_engage_at_query_pos and the other sim command validators. */
    switch (M2C_FIELD(gate, u8 *, SIM_ENT_INFO_GATE_BYTE)) {
    case 0:
        gate = M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL);
        return g_unit_kind_to_category[M2C_FIELD(gate, u8 *, SIM_ENT_UNIT_CATEGORY)];
    default:
        return 6;
    }
}

s32 func_0205b2fc(void *groupOwner, void *queryPos, s32 force) {
    s32 unit_can_engage_at_query_pos(void *, void *);
    s32 sim_entity_prepare_for_group_join(void *, void *);
    void *get_entity_at_query_pos(void *);
    M2C_UNK sim_unit_update_hint(void *);
    void pair_vec_push(void *, Pair);
    void *queriedEntity;

    /* Try to attach the entity found at board query `queryPos` to `groupOwner`:
     * unless `force` is set, the group must first be able to engage that tile; the
     * entity is then cleared of any old placement and queued for a group-join action,
     * the owner's unit ref is copied into the entity's query-tile bytes, the query
     * position is appended to the owner's member-ref vector, and the entity's hint
     * indicator is refreshed. Returns 1 on success, 0 when the check or lookup fails.
     * NOTE (same execution): no byte-for-byte twin; the engagement predicate is shared
     * with unit_can_engage_at_query_pos, and the member-ref vector is the one walked
     * by unit_group_capacity_left. */
    if (force != 0 || unit_can_engage_at_query_pos(groupOwner, queryPos) != 0) {
        queriedEntity = get_entity_at_query_pos(queryPos);
        if (queriedEntity != NULL && sim_entity_prepare_for_group_join(queriedEntity, groupOwner) != 0) {
            *(u8 *)((u8 *)queriedEntity + SIM_ENT_QUERY_TILE_X) = *(u8 *)((u8 *)groupOwner + SIM_ENT_UNIT_REF);
            *(u8 *)((u8 *)queriedEntity + SIM_ENT_QUERY_TILE_Y) = *(u8 *)((u8 *)groupOwner + SIM_ENT_UNIT_REF + 1);
            pair_vec_push((u8 *)groupOwner + UNIT_GROUP_REF_VEC, *(Pair *)queryPos);
            sim_unit_update_hint((u8 *)queriedEntity + 4);
            return 1;
        }
    }
    return 0;
}
