/* 17 functions from 0x0207EAE0 to 0x0207F9BC (main), found by ds-decomp. */
#include "common.h"

/* Collects the entity positions at a single board position into outPositions.
 * Clears the output list, and when the field manager has a catalog part on the
 * position's row, gathers the tiles via collect_positions_at_tile; finally clears
 * SIM_ENT_QUERY_MARK on every collected entity.
 * SAME EXECUTION: shares the clear/collect/unmark tail with
 * collect_positions_along_path and collect_positions_in_query_box, which walk a
 * path or a rectangular query area instead of one tile; no byte-identical
 * whole-function twin exists. */
void collect_positions_at_board_pos(M2C_UNK fieldManager, M2C_UNK outPositions, ByteBoardPos *boardPos, u8 *queryKind, u8 *queryParam) {
    s32 board_pos_to_tile_index(ByteBoardPos *);
    void collect_positions_at_tile(M2C_UNK, M2C_UNK, s32, u8 *, u8 *);
    s32 catalog_part_count(M2C_UNK, u8);
    void *get_entity_at_query_pos();
    s32 pos_list_count(M2C_UNK);
    M2C_UNK pos_list_get_ref(M2C_UNK, s32);
    M2C_UNK pos_list_clear(M2C_UNK);
    s32 i;

    pos_list_clear(outPositions);
    if (catalog_part_count(fieldManager, boardPos->y) > 0) {
        collect_positions_at_tile(fieldManager, outPositions, board_pos_to_tile_index(boardPos), queryKind, queryParam);
    }
    i = 0;
    if (pos_list_count(outPositions) <= 0) {
        return;
    }
    do {
        pos_list_get_ref(outPositions, i);
        M2C_FIELD(get_entity_at_query_pos(), s8 *, SIM_ENT_QUERY_MARK) = 0;
        i += 1;
    } while (i < pos_list_count(outPositions));
}

/* Collect board positions at one tile for a field query, pushing each matching
 * entity's tile ref into outPositions. queryKind selects a category mask and the
 * three direction grids to scan; an entity qualifies when its SIM_ENT_QUERY_MARK is
 * clear and its SIM_ENT_TEAM_REF (or the primary query-kind byte) matches queryParam.
 * NOTE (same execution): the category-mask test and three-grid walk are shared with
 * field_query_tile_category_mask_matches and field_query_adjacent_unit_tile_cat17/19; no byte-identical
 * whole-function twin exists. */
void collect_positions_at_tile(M2C_UNK fieldManager, M2C_UNK outPositions, s32 tileIndex, u8 *queryKind, u8 *queryParam) {
    void pos_list_push(void *, void *);
    void *get_entity_at_query_pos();
    u8 *get_query_param_pair(void);
    s32 field_dir_grid_tile_ref_alias(void *, s32);
    s32 field_dir_grid_cell_state(void *, s32);
    s32 field_manager_dir_grid_ptr(M2C_UNK, s32);
    u8 field_query_kind_category_mask(u8 *);
    u8 *tileCategoryMasks;
    u32 dir;
    void *dirGrid;
    void *tileRef;
    void *entity;
    u8 *paramPair;
    u8 categoryMask;

    tileCategoryMasks = *(u8 **)((u8 *)fieldManager + FIELD_MGR_CATEGORY_MASK_PTR);
    categoryMask = field_query_kind_category_mask(queryKind);
    if (!(categoryMask & tileCategoryMasks[tileIndex])) {
        return;
    }
    for (dir = 0; dir < FIELD_QUERY_DIR_GRID_COUNT; dir++) {
        if (*queryKind & (1 << dir)) {
            dirGrid = (void *)field_manager_dir_grid_ptr(fieldManager, dir);
            if (field_dir_grid_cell_state(dirGrid, tileIndex) == 1) {
                tileRef = (void *)field_dir_grid_tile_ref_alias(dirGrid, tileIndex);
                entity = get_entity_at_query_pos();
                if (entity != NULL) {
                    if (M2C_FIELD(entity, u8 *, SIM_ENT_QUERY_MARK) == 0) {
                        paramPair = get_query_param_pair();
                        if (*queryParam == *paramPair || M2C_FIELD(entity, u8 *, SIM_ENT_TEAM_REF) == *queryParam) {
                            M2C_FIELD(entity, u8 *, SIM_ENT_QUERY_MARK) = 1;
                            pos_list_push(outPositions, tileRef);
                        }
                    }
                }
            }
        }
    }
}

void collect_positions_in_radius(M2C_UNK fieldManager, M2C_UNK outPositions, void *centerPos, s32 radius, u8 *queryKind, s32 queryParam) {
    void collect_positions_in_query_box(M2C_UNK, M2C_UNK, void *, u8 *, s32);
    M2C_UNK field_tile_rect_init(void *);
    u8 floor_get_width(s32);
    u8 floor_get_height(s32);
    extern s32 g_current_floor;
    FieldTileRect queryBox;
    s32 delta;
    s32 limit;

    /* Builds a FieldTileRect around centerPos expanded by radius, clamps its far
     * corner to the current floor's tile bounds, then collects the tiles inside.
     * SAME EXECUTION: the clamp of maxCol/maxRow is shared with collect_positions_of_tile_type_near_pos and
     * collect_query_area_positions; no byte-identical whole-function twin exists. */
    field_tile_rect_init(&queryBox);
    delta = M2C_FIELD(centerPos, u8 *, BOARD_POS_TILE_X) - radius;
    if (delta < 0) {
        queryBox.minCol = 0;
    } else {
        queryBox.minCol = (u8)delta;
    }
    delta = M2C_FIELD(centerPos, u8 *, BOARD_POS_TILE_Y) - radius;
    if (delta < 0) {
        queryBox.minRow = 0;
    } else {
        queryBox.minRow = (u8)delta;
    }
    limit = floor_get_height(g_current_floor);
    if (radius + M2C_FIELD(centerPos, u8 *, BOARD_POS_TILE_Y) < limit) {
        queryBox.maxRow = (u8)(radius + M2C_FIELD(centerPos, u8 *, BOARD_POS_TILE_Y));
    } else {
        queryBox.maxRow = (u8)(floor_get_height(g_current_floor) - 1);
    }
    limit = floor_get_width(g_current_floor);
    if (radius + M2C_FIELD(centerPos, u8 *, BOARD_POS_TILE_X) < limit) {
        queryBox.maxCol = (u8)(radius + M2C_FIELD(centerPos, u8 *, BOARD_POS_TILE_X));
    } else {
        queryBox.maxCol = (u8)(floor_get_width(g_current_floor) - 1);
    }
    collect_positions_in_query_box(fieldManager, outPositions, &queryBox, queryKind, queryParam);
}

/* Returns 1 when boardPos lies inside the footprint rectangle that starts at originPos
 * and spans footprintSize->width by footprintSize->height board tiles, 0 otherwise.
 * NOTE (same execution): no byte-identical whole-function twin; target_adjacent_to_footprint
 * tests the complementary one-tile border case. */
s32 board_pos_in_footprint(void *boardPos, void *footprintSize, void *originPos) {
    u8 originX;
    u8 posX;
    u8 originY;
    u8 posY;

    originX = M2C_FIELD(originPos, u8 *, BOARD_POS_TILE_X);
    posX = M2C_FIELD(boardPos, u8 *, BOARD_POS_TILE_X);
    if (((u32)posX >= (u32)originX) && ((s32)posX < (s32)(originX + M2C_FIELD(footprintSize, u8 *, FOOTPRINT_SIZE_WIDTH)))) {
        originY = M2C_FIELD(originPos, u8 *, BOARD_POS_TILE_Y);
        posY = M2C_FIELD(boardPos, u8 *, BOARD_POS_TILE_Y);
        if (((u32)posY >= (u32)originY) && ((s32)posY < (s32)(originY + M2C_FIELD(footprintSize, u8 *, FOOTPRINT_SIZE_HEIGHT)))) {
            return 1;
        }
    }
    return 0;
}

// Same execution as the original: the remaining diff rows are only MWCC stack-slot
// and callee-saved register allocation (sp0/sp4 slots and the sp10/sp18 pointers).
s32 collect_positions_of_tile_type_near_pos(void *arg0, s32 arg1, void *arg2, s32 arg3) {
    void func_0207d258(void *, void *);
    s32 func_0207d2bc(void *);
    u8 func_020a4524(s32);
    u8 func_020a4530(s32);
    void array_vector2u8_reset_count(void *);
    void array_vector2u8_push(void *, void *);
    void func_020f2ba0(void *);
    void func_020f2bd4(void *, int);
    extern s32 data_02156cb0;
    u8 sp10[8];
    u8 sp18[12];
    u8 sp8[8];
    u8 sp0;
    u8 sp4;
    s32 saved_arg1;
    s32 temp_r0, temp_r1, temp_r1_2, temp_r1_3;
    u32 var_r4, var_r8;
    s32 var_r0;

    saved_arg1 = arg1;
    temp_r0 = ((u8 *)arg2)[4] - arg3;
    if (temp_r0 < 0) sp0 = 0;
    else sp0 = (u8)temp_r0;
    temp_r1 = ((u8 *)arg2)[5] - arg3;
    if (temp_r1 < 0) var_r4 = 0;
    else var_r4 = (u8)temp_r1;
    temp_r1_2 = func_020a4530(data_02156cb0);
    if (arg3 + ((u8 *)arg2)[5] < temp_r1_2) sp4 = (u8)(arg3 + ((u8 *)arg2)[5]);
    else sp4 = (u8)(func_020a4530(data_02156cb0) - 1);
    temp_r1_3 = func_020a4524(data_02156cb0);
    if (arg3 + ((u8 *)arg2)[4] < temp_r1_3) var_r8 = (u8)(arg3 + ((u8 *)arg2)[4]);
    else var_r8 = (u8)(func_020a4524(data_02156cb0) - 1);
    array_vector2u8_reset_count(arg0);
    func_020f2ba0(sp10);
    for (sp10[5] = var_r4; sp10[5] <= sp4; sp10[5]++) {
        for (sp10[4] = sp0; sp10[4] <= var_r8; sp10[4]++) {
            func_0207d258(sp18, sp10);
            var_r0 = (saved_arg1 == func_0207d2bc(sp18));
            if (var_r0 != 0) {
                func_020f2bd4(sp8, (int)sp10);
                array_vector2u8_push(arg0, sp8);
            }
        }
    }
    return *(s32 *)((u8 *)arg0 + 8) > 0;
}
/* Expands the world-space query box (x0,y0)-(x1,y1) by one 24x16 tile, gathers
 * every entity ref inside that tile rectangle, then clears the 2-byte ref of
 * any entity whose selected-unit bounding box misses the original box. The
 * rectangle setup is the same execution as collect_positions_in_radius, which builds the
 * same FieldTileRect before calling collect_positions_in_query_box. */
void field_clear_refs_outside_query_box(M2C_UNK fieldManager, M2C_UNK entityList, s32 x0, s32 y0, s32 x1, s32 y1, s32 queryParam) {
    M2C_UNK pos_list_clear(M2C_UNK);
    void field_tile_rect_init_bounds(void *, u8, u8, u8, u8);
    u8 floor_get_width(s32);
    u8 floor_get_height(s32);
    void collect_positions_in_query_box(M2C_UNK, M2C_UNK, void *, u8 *, s32);
    s32 pos_list_count(M2C_UNK);
    M2C_UNK pos_list_get_ref(M2C_UNK, s32);
    void *get_selected_unit(M2C_UNK);
    void point2d_init(void *);
    void func_0203a61c(void *, void *, void *, void *);
    void *get_current_ref(void);

    extern s32 g_current_floor;
    extern u8 g_field_query_params[];
    extern void *gp_field_state;

    FieldTileRect tileRect;
    struct {
        void *vtable;
        s16 x;
        s16 y;
    } unitMin;
    struct {
        void *vtable;
        s16 x;
        s16 y;
    } unitMax;
    u8 queryParamBytes[4];

    s16 loX;
    s16 hiX;
    s16 loY;
    s16 hiY;
    s32 i;
    s32 unitOverlaps;
    void *unit;
    u8 *emptyRef;
    u8 *ref;

    loX = x0 - FIELD_TILE_W;
    hiX = x1 + FIELD_TILE_W;
    loY = y0 - FIELD_TILE_H;
    hiY = y1 + FIELD_TILE_H;

    pos_list_clear(entityList);

    if (loX < 0) {
        loX = 0;
    }
    if (loY < 0) {
        loY = 0;
    }

    field_tile_rect_init_bounds(&tileRect, (u8)(loY / FIELD_TILE_H), (u8)(loX / FIELD_TILE_W), (u8)(hiY / FIELD_TILE_H), (u8)(hiX / FIELD_TILE_W));

    if (tileRect.maxCol >= floor_get_width(g_current_floor)) {
        tileRect.maxCol = floor_get_width(g_current_floor) - 1;
    }
    if (tileRect.maxRow >= floor_get_height(g_current_floor)) {
        tileRect.maxRow = floor_get_height(g_current_floor) - 1;
    }

    queryParamBytes[0] = g_field_query_params[1];
    collect_positions_in_query_box(fieldManager, entityList, &tileRect, queryParamBytes, queryParam);

    i = pos_list_count(entityList) - 1;
    if (i < 0) {
        return;
    }

    do {
        unitOverlaps = 0;
        unit = get_selected_unit(pos_list_get_ref(entityList, i));
        if (unit != NULL) {
            point2d_init(&unitMin);
            point2d_init(&unitMax);
            func_0203a61c(gp_field_state, unit, &unitMin, &unitMax);
            if (unitMin.x <= x1 && unitMax.x >= x0 && unitMin.y <= y1 && unitMax.y >= y0) {
                unitOverlaps = 1;
            }
        }
        if (unitOverlaps == 0) {
            emptyRef = (u8 *)get_current_ref();
            ref = (u8 *)pos_list_get_ref(entityList, i);
            ref[0] = emptyRef[0];
            ref[1] = emptyRef[1];
        }
        i--;
    } while (i >= 0);
}

/* Packs the nearest-entity predicate descriptor (vtable, query scratch, match mode,
 * zero byte and category pointer) and scans outward from centerPos for the nearest
 * free tile within maxRadius. fieldManager is unused: the predicate reads
 * g_field_manager itself. SAME EXECUTION: none — occ_grid_nearest_ground_type_matcher
 * packs a different four-word descriptor, so no byte-identical whole-function twin exists. */
void occ_grid_nearest_entity_matcher(s32 fieldManager, s32 queryScratch, s32 centerPos, s32 maxRadius, s32 category, s32 matchMode) {
    s32 occ_grid_ring_predicate_scan(s32, s32, void *);
    extern u8 g_occ_grid_nearest_entity_predicate_vtable[];
    s32 predicateArgs[5];

    predicateArgs[OCC_GRID_ENTITY_MATCH_QUERY] = queryScratch;
    predicateArgs[OCC_GRID_ENTITY_MATCH_PREDICATE] = (s32)g_occ_grid_nearest_entity_predicate_vtable;
    predicateArgs[OCC_GRID_ENTITY_MATCH_MODE] = matchMode;
    *(u8 *)&predicateArgs[OCC_GRID_ENTITY_MATCH_FLAG] = 0;
    predicateArgs[OCC_GRID_ENTITY_MATCH_CATEGORY] = category;
    occ_grid_ring_predicate_scan(centerPos, maxRadius, predicateArgs);
}

/* Snaps an entity onto the nearest legal occupancy-grid tile near targetPos,
 * within maxDist. Builds a SpriteRef signature for the entity into a stack
 * scratch and delegates the search to occ_grid_location_matcher_20718, using the
 * entity's info record as the source ref. SAME EXECUTION:
 * occ_grid_attack_placement_match is the analogous wrapper that builds a compact
 * query for the placement ring; no byte-identical whole-function twin exists. */
s32 occ_grid_find_entity_location(void *fieldManager, void *entity, s32 targetPos, s32 maxDist, u8 flagA, u8 flagB) {
    void entity_build_sprite_ref(void *);
    s32 occ_grid_location_matcher_20718(void *, void *, s32, s32, s32, void *, s32, s32, s32);
    u8 spriteRef[8];

    entity_build_sprite_ref(spriteRef);
    return occ_grid_location_matcher_20718(fieldManager, entity, *(s32 *)((u8 *)entity + SIM_ENT_INFO_PTR), targetPos, maxDist, spriteRef, flagA, 0, flagB);
}

/* Finds the nearest valid board location for an entity near a target position.
 * For the special source type (category 9) it scans every occupancy-grid entry on the current
 * floor, keeps those passing the field position query, writes the closest one within max_dist
 * back into target_pos and returns 1 on success; otherwise it builds a predicate descriptor and
 * delegates to the expanding-ring matcher occ_grid_ring_predicate_scan. NOTE (same execution): the full-grid
 * nearest-entry scan mirrors occ_grid_find_nearest_tile_target (main_02091F5C.c). */
s32 occ_grid_location_matcher_20718(void *field, void *entity, s32 src_ref, s32 target_pos, s32 max_dist, void *query_ref, s32 flag_a, s32 flag_b, s32 flag_c) {
    s32 get_floor_tile_count(s32);
    s32 floor_get_tile_pos(s32, s32);
    void copy_byte_board_pos(void *, s32);
    void make_tile_pos_signature(void *, s32, void *);
    s32 pos_signatures_match_direct(void *, void *);
    void part_info_direction_mask(void *, s32);
    void set_pos_query_filter(void *, void *, void *);
    s32 field_query_pos_kind_category_present(void *, void *);
    s16 abs_i32(s32);
    s32 occ_grid_ring_predicate_scan(s32, s32, void *);

    extern s32 g_current_floor;
    extern s32 data_02154fac;
    extern s32 data_0214ad40;
    extern s32 g_default_pos_vtable;

    u8 query_filter[12];
    s32 match_params[8];
    u8 board_pos[8];
    u8 candidate_pos[8];
    u8 src_filter[4];
    s32 found;
    s32 best_index;
    void *manager;

    s32 check_ref;
    s32 floor;
    u32 best_dist;
    s32 i;
    s32 grid_entry;
    s16 dx, dy;
    u32 dist;

    check_ref = 0;
    manager = field;
    if (*(u8 *)(*(s32 *)(src_ref + 4) + 8) == 0) {
        check_ref = src_ref;
    }
    found = 0;
    if (check_ref != 0 && *(u8 *)(*(s32 *)(check_ref + 8) + 92) == 9) {
        i = found;
        floor = g_current_floor;
        best_index = i - 1;
        best_dist = *(u8 *)&max_dist;
        if (get_floor_tile_count(floor) > 0) {
            do {
                grid_entry = floor_get_tile_pos(floor, (u8)i);
                copy_byte_board_pos(board_pos, grid_entry);
                make_tile_pos_signature(candidate_pos, data_02154fac, board_pos);
                if (pos_signatures_match_direct(query_ref, candidate_pos) != 0) {
                    part_info_direction_mask(src_filter, src_ref);
                    set_pos_query_filter(query_filter, board_pos, src_filter);
                    if (field_query_pos_kind_category_present(manager, query_filter) == 0) {
                        dx = abs_i32((s32)board_pos[4] - (s32) * (u8 *)(target_pos + 4));
                        dy = abs_i32((s32)board_pos[5] - (s32) * (u8 *)(target_pos + 5));
                        dist = (u16)(dx + dy);
                        if (best_dist >= dist) {
                            best_dist = dist;
                            best_index = i;
                        }
                    }
                }
                i++;
            } while (i < get_floor_tile_count(floor));
        }
        if (best_index != -1) {
            grid_entry = floor_get_tile_pos(floor, (u8)best_index);
            found = 1;
            *(u8 *)(target_pos + 4) = *(u8 *)(grid_entry + 4);
            *(u8 *)(target_pos + 5) = *(u8 *)(grid_entry + 5);
        }
    } else {
        match_params[3] = (s32)entity;
        match_params[0] = (s32)&data_0214ad40;
        *(u8 *)((u8 *)match_params + 8) = *(u8 *)&flag_a;
        match_params[5] = (s32)&g_default_pos_vtable;
        match_params[1] = src_ref;
        match_params[4] = target_pos;
        *(u8 *)((u8 *)match_params + 24) = *(u8 *)((u8 *)query_ref + 4);
        *(u8 *)((u8 *)match_params + 28) = *(u8 *)&flag_b;
        *(u8 *)((u8 *)match_params + 29) = *(u8 *)&flag_c;
        found = occ_grid_ring_predicate_scan(target_pos, *(u8 *)&max_dist, match_params);
    }
    return found;
}

/*
 * Builds the compact placement-match query for an attack and scans outward from
 * attackPos for a legal target footprint: attackerPart sizes the search extent,
 * targetPart is the footprint, and the accepted tile is written back to attackPos.
 * NOTE (same execution): occ_grid_find_entity_location is the analogous wrapper that builds the
 * larger query for occ_grid_location_matcher_20718; no byte-identical twin exists.
 */
void occ_grid_attack_placement_match(s32 fieldManager, s32 attackerPart, s32 targetPart, s32 attackPos, u8 radius, void *posPair) {
    s32 catalog_get_part_offset(s32);
    void scan_placement_ring(s32, s32, s32, u8, void *);
    extern s32 g_default_pos_vtable;
    extern s32 OCC_MATCH_QUERY_20814_VTABLE;
    struct {
        void *vtable;
        s32 src_ref;
        s32 entity;
        s32 out_pos;
        void *sprite_vtable;
        u8 sprite_x;
        s32 tail;
    } query;
    s32 searchExtent;

    query.vtable = &OCC_MATCH_QUERY_20814_VTABLE;
    query.src_ref = targetPart;
    query.entity = 0;
    query.out_pos = attackPos;
    query.sprite_vtable = &g_default_pos_vtable;
    query.sprite_x = ((u8 *)posPair)[4];
    searchExtent = catalog_get_part_offset(attackerPart);
    scan_placement_ring(attackPos, searchExtent, catalog_get_part_offset(targetPart), radius, &query);
}

/* Fills posList with every tile of the footprint rectangle (width x height at +4/+5
 * of areaSize) placed at originPos, enumerated row-major. The trailing count is
 * discarded. NOTE (same execution): collect_footprint_border_positions walks these
 * same tiles but keeps only border ones, and footprint_target_in_range walks them to
 * test tile distances; no byte-identical whole-function twin exists. */
void collect_footprint_area_positions(void *posList, void *areaSize, void *originPos) {
    s32 board_pos_list_count(void *);
    void board_pos_list_clear(void);
    void board_pos_list_push(void *, void *);
    void init_byte_board_pos(void *, u8, u8);
    s32 row;
    s32 col;
    ByteBoardPos tile;
    board_pos_list_clear();
    row = 0;
    if ((s32)M2C_FIELD(areaSize, u8 *, FOOTPRINT_SIZE_HEIGHT) > 0) {
        do {
            col = 0;
            if ((s32)M2C_FIELD(areaSize, u8 *, FOOTPRINT_SIZE_WIDTH) > 0) {
                do {
                    init_byte_board_pos(&tile, (u8)(col + M2C_FIELD(originPos, u8 *, BOARD_POS_TILE_X)), (u8)(row + M2C_FIELD(originPos, u8 *, BOARD_POS_TILE_Y)));
                    board_pos_list_push(posList, &tile);
                    col += 1;
                } while (col < (s32)M2C_FIELD(areaSize, u8 *, FOOTPRINT_SIZE_WIDTH));
            }
            row += 1;
        } while (row < (s32)M2C_FIELD(areaSize, u8 *, FOOTPRINT_SIZE_HEIGHT));
    }
    board_pos_list_count(posList);
}

/* Steps a board position a fixed-point fraction of the way from fromPos toward
 * toPos: the tile delta becomes a fixed-point direction vector whose length is
 * measured and scaled by stepRadius, and the resulting tile offset is added to
 * fromPos.  NOTE (same execution): no byte-identical whole-function twin is known;
 * the length/normalise/scale helpers are shared fixed-point vec2 code also used
 * by the combat step callers. */
void board_pos_step_towards(void *outPos, void *fromPos, void *toPos, s32 stepRadius) {
    void vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
    M2C_UNK fx_vec2_length_sq(M2C_UNK *, M2C_UNK *);
    M2C_UNK fx_sqrt(M2C_UNK *, M2C_UNK *);
    M2C_UNK vec2_normalize(M2C_UNK *);
    M2C_UNK fx_mul12(M2C_UNK *, s32, M2C_UNK *);
    M2C_UNK fx_vec2_scale(M2C_UNK *, s32 *);
    void init_byte_board_pos(void *, u8, u8);
    M2C_UNK add_byte_board_pos(void *, void *, M2C_UNK *);
    s32 dirVec[3];       /* fixed-point direction vector: vtable at +0, x at +4, y at +8 */
    s32 lengthSq;
    s32 length;
    s32 stepScaled;
    s32 deltaXFx;
    s32 deltaYFx;
    s32 stepScalar;
    u8 stepOffset[8];    /* ByteBoardPos scratch for the fractional step */
    u8 toY;
    u8 fromY;
    u8 toX;
    u8 fromX;
    s32 deltaY;
    s32 deltaX;

    toY = M2C_FIELD(toPos, u8 *, BOARD_POS_TILE_Y);
    fromY = M2C_FIELD(fromPos, u8 *, BOARD_POS_TILE_Y);
    toX = M2C_FIELD(toPos, u8 *, BOARD_POS_TILE_X);
    fromX = M2C_FIELD(fromPos, u8 *, BOARD_POS_TILE_X);
    deltaY = toY - fromY;
    deltaX = toX - fromX;
    deltaXFx = deltaX << STEP_TOWARDS_FX_SHIFT;
    deltaYFx = deltaY << STEP_TOWARDS_FX_SHIFT;
    vector2f_init_xy(dirVec, &deltaXFx, &deltaYFx);
    fx_vec2_length_sq(&lengthSq, dirVec);
    fx_sqrt(&length, &lengthSq);
    vec2_normalize(dirVec);
    fx_mul12(&stepScaled, stepRadius, &length);
    stepScalar = stepScaled;
    fx_vec2_scale(dirVec, &stepScalar);
    init_byte_board_pos(stepOffset, (u8)(dirVec[1] >> STEP_TOWARDS_FX_SHIFT), (u8)(dirVec[2] >> STEP_TOWARDS_FX_SHIFT));
    add_byte_board_pos(outPos, fromPos, stepOffset);
}

/* Fills a stack-backed board-position list with the one-tile border ring around
 * a unit's footprint: every tile from origin-1 to origin+size that lies on the
 * current floor and outside the footprint itself. The rectangle enumeration is
 * the same execution as collect_footprint_area_positions, which walks these tiles the same way but
 * keeps all of them and skips the floor / in-footprint filters. */
void collect_footprint_border_positions(void *posList, void *areaSize, void *originPos) {
    s32 board_pos_list_count(void *);
    void board_pos_list_clear(void);
    void board_pos_list_push(void *, void *);
    s32 board_pos_in_footprint(void *, void *, void *);
    u8 floor_get_width(s32);
    u8 floor_get_height(s32);
    void init_byte_board_pos(void *, u8, u8);
    extern s32 g_current_floor;
    s32 row;
    s32 col;
    ByteBoardPos candidatePos;

    board_pos_list_clear();
    row = -1;
    if ((s32)M2C_FIELD(areaSize, u8 *, 5) >= -1) {
        do {
            col = -1;
            if ((s32)M2C_FIELD(areaSize, u8 *, 4) >= -1) {
                do {
                    init_byte_board_pos(&candidatePos, (u8)(col + M2C_FIELD(originPos, u8 *, 4)), (u8)(row + M2C_FIELD(originPos, u8 *, 5)));
                    if (((u32)M2C_FIELD(&candidatePos, u8 *, 4) < (u32)floor_get_width(g_current_floor)) &&
                        ((u32)M2C_FIELD(&candidatePos, u8 *, 5) < (u32)floor_get_height(g_current_floor)) && (board_pos_in_footprint(&candidatePos, areaSize, originPos) == 0)) {
                        board_pos_list_push(posList, &candidatePos);
                    }
                    col += 1;
                } while (col <= (s32)M2C_FIELD(areaSize, u8 *, 4));
            }
            row += 1;
        } while (row <= (s32)M2C_FIELD(areaSize, u8 *, 5));
    }
    board_pos_list_count(posList);
}

/* Checks whether the footprint rectangle (width x height at +4/+5 of areaSize)
 * placed at originPos contains any tile whose squared distance from targetPos
 * falls in the ring [minRadius^2, maxRange^2]; when maxRange == 1 it also
 * accepts a target touching the footprint via a separate adjacency test.
 * Returns 1 on the first hit, else 0. The tile enumeration is the same
 * execution as collect_footprint_area_positions and collect_footprint_border_positions. NOTE (same execution): no
 * byte-for-byte twin of this routine is known. */
s32 footprint_target_in_range(void *areaSize, void *originPos, void *targetPos, s32 minRadius, s32 maxRange) {
    void init_byte_board_pos(void *, u8, u8);
    void board_pos_distance_sq(void *, void *, void *);
    s32 fx_greater_equal(void *, s32 *);
    s32 fx_less_equal(s32 *, s32 *);
    volatile s32 minDistSq;
    volatile s32 maxDistSq;
    ByteBoardPos candidatePos;
    s32 distSq;
    s32 lowerBound;
    s32 upperBound;
    s32 maxRangeSq;
    s32 minRadiusSq;
    s32 row;
    s32 col;
    s32 inRing;

    minRadiusSq = (minRadius * minRadius) << 12;
    maxRangeSq = (maxRange * maxRange) << 12;
    minDistSq = minRadiusSq;
    maxDistSq = maxRangeSq;
    row = 0;
    if (((s32)((FootprintSize *)areaSize)->height) > 0) {
        do {
            col = 0;
            if (((s32)((FootprintSize *)areaSize)->width) > 0) {
                do {
                    init_byte_board_pos(&candidatePos, (u8)(col + ((ByteBoardPos *)originPos)->x), (u8)(row + ((ByteBoardPos *)originPos)->y));
                    board_pos_distance_sq(&distSq, targetPos, &candidatePos);
                    lowerBound = minRadiusSq;
                    inRing = 0;
                    if (fx_greater_equal(&distSq, &lowerBound) != 0) {
                        upperBound = maxRangeSq;
                        if (fx_less_equal(&distSq, &upperBound) != 0) {
                            inRing = 1;
                        }
                    }
                    if (inRing) {
                        return 1;
                    }
                    if ((maxRange == 1) && (target_adjacent_to_footprint(targetPos, areaSize, originPos) != 0)) {
                        return 1;
                    }
                    col++;
                } while (col < ((s32)((FootprintSize *)areaSize)->width));
            }
            row++;
        } while (row < ((s32)((FootprintSize *)areaSize)->height));
    }
    return 0;
}

s32 board_pos_list_get_ref(void *, s32);
void copy_byte_board_pos(void *, s32);
void board_pos_distance_sq(void *, void *, void *);
s32 fx_less(void *, void *);
void fx_copy(void *, void *);
s32 board_pos_list_nearest_index(void *posList, void *targetPos) {
    s32 board_pos_list_get_ref(void *, s32);
    s32 initialBestDistSq;
    s32 bestIndex;
    s32 index;
    s32 keepCandidate;
    NearestBoardPosScratch scratch;

    /* Scan a board-position list for the tile whose squared distance to
     * targetPos is smallest and return its index, or -1 for an empty list.
     * -FX_ONE makes the first candidate always win. NOTE (same execution):
     * pos_list_count/pos_list_get_ref walk the same two-run list of 2-byte
     * entity refs, and board_pos_list_get_ref has the same execution as
     * func_020ef4b4 (identical list indexing code). */
    initialBestDistSq = -FX_ONE;
    scratch.bestDistSq = initialBestDistSq;
    bestIndex = initialBestDistSq >> 12;
    index = 0;
    if (board_pos_list_count(posList) > 0) {
        do {
            copy_byte_board_pos(&scratch.candidatePos, board_pos_list_get_ref(posList, index));
            board_pos_distance_sq(&scratch.distSq, targetPos, &scratch.candidatePos);
            keepCandidate = 1;
            if (bestIndex != BOARD_POS_NO_NEAREST) {
                scratch.bestDistSqCmp = scratch.bestDistSq;
                if (fx_less(&scratch.distSq, &scratch.bestDistSqCmp) == 0) {
                    keepCandidate = 0;
                }
            }
            if (keepCandidate != 0) {
                scratch.copySrc = scratch.distSq;
                fx_copy(&scratch.bestDistSq, &scratch.copySrc);
                bestIndex = index;
            }
            index += 1;
        } while (index < board_pos_list_count(posList));
    }
    return bestIndex;
}

/* Returns whether targetPos lies on the one-tile border ring around the footprint
 * rectangle (width x height at originPos): on its left/right edge with the row in
 * [origin.y-1, origin.y+height], or on its top/bottom edge with the column in
 * [origin.x-1, origin.x+width]. The signed lower bounds let a byte just below zero
 * wrap to -1 at the board edge. NOTE (same execution): no byte-identical whole-function
 * twin; board_pos_in_footprint tests the complementary inside-the-rectangle case. */
s32 target_adjacent_to_footprint(void *targetPos, void *footprintSize, void *originPos) {
    u8 targetX;
    u8 originX;

    targetX = M2C_FIELD(targetPos, u8 *, BOARD_POS_TILE_X);
    originX = M2C_FIELD(originPos, u8 *, BOARD_POS_TILE_X);
    if (targetX == originX - 1 || targetX == originX + M2C_FIELD(footprintSize, u8 *, FOOTPRINT_SIZE_WIDTH)) {
        if ((s8)M2C_FIELD(targetPos, u8 *, BOARD_POS_TILE_Y) >= (s8)(M2C_FIELD(originPos, u8 *, BOARD_POS_TILE_Y) - 1) &&
            M2C_FIELD(targetPos, u8 *, BOARD_POS_TILE_Y) <= M2C_FIELD(originPos, u8 *, BOARD_POS_TILE_Y) + M2C_FIELD(footprintSize, u8 *, FOOTPRINT_SIZE_HEIGHT)) {
            return 1;
        }
    } else if ((M2C_FIELD(targetPos, u8 *, BOARD_POS_TILE_Y) == M2C_FIELD(originPos, u8 *, BOARD_POS_TILE_Y) - 1 ||
                M2C_FIELD(targetPos, u8 *, BOARD_POS_TILE_Y) == M2C_FIELD(originPos, u8 *, BOARD_POS_TILE_Y) + M2C_FIELD(footprintSize, u8 *, FOOTPRINT_SIZE_HEIGHT)) &&
               (s8)targetX >= (s8)(originX - 1) && targetX <= originX + M2C_FIELD(footprintSize, u8 *, FOOTPRINT_SIZE_WIDTH)) {
        return 1;
    }
    return 0;
}

/* Returns whether any tile of footprintPositions also lies on the border of the
 * target footprint: builds the target footprint's border tiles into a stack
 * position list, then tests every footprint position for membership in it.
 * SAME EXECUTION: no byte-identical whole-function twin exists.
 * board_pos_list_nearest_index walks the same inline/spilled ByteBoardPos runs,
 * and collect_footprint_area_positions builds an unfiltered footprint list with the same push
 * skeleton; neither shares this function's border/floor test. */
s32 footprint_tiles_overlap(void *footprintPositions, void *footprintSize, void *originPos) {
    void stack_pos_list_init(void *, s32);
    void collect_footprint_border_positions(void *, void *, void *);
    void stack_pos_list_destructor(void *);
    s32 board_pos_list_count(void *);
    s32 board_pos_list_get_ref(void *, s32);
    M2C_UNK borderPositions[40];
    ByteBoardPos candidatePos;
    u8 index;

    stack_pos_list_init(borderPositions, 1);
    collect_footprint_border_positions(borderPositions, footprintSize, originPos);
    index = 0;
    if (board_pos_list_count(footprintPositions) > 0) {
        do {
            copy_byte_board_pos(&candidatePos, board_pos_list_get_ref(footprintPositions, index));
            if (stack_pos_list_contains(borderPositions, &candidatePos) != 0) {
                stack_pos_list_destructor(borderPositions);
                return 1;
            }
            index += 1;
        } while ((s32)index < board_pos_list_count(footprintPositions));
    }
    stack_pos_list_destructor(borderPositions);
    return 0;
}
