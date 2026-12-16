/* 27 functions from 0x0207DB24 to 0x0207EAE0 (main), found by ds-decomp. */
#include "common.h"

void vector2u8_init(void *);
s32 catalog_part_count(M2C_UNK, u8);
void collect_positions_in_query_box(M2C_UNK, M2C_UNK, void *, u8 *, s32);

u8 field_query_kind_category_mask(u8 *);
u8 field_query_dir_state_mask(u8 *);

#pragma opt_common_subs on

/* Stores one byte through the given pointer (used by the shop item filter to
 * commit the masked direction-flag bits it just computed).
 * NOTE (same execution): no byte-identical twin found. */
void store_byte(s8 *dest, s8 value) {
    *dest = value;
}

/* Returns whether the field tile at a position query's board pos has any category
 * bit selected by the query-kind filter: resolve the board pos to a tile index, then
 * test the field's per-tile category-mask byte against the kind-category mask.
 * NOTE (same execution): field_query_tile_dir_state_present resolves the same query
 * and mask test against the direction state mask. */
s32 field_query_tile_kind_category_present(s32 field, s32 pos_query, s32 kind_filter) {
    return field_query_tile_category_mask_matches((void *)field, board_pos_to_tile_index((void *)pos_query), (void *)kind_filter);
}

/* Returns whether the field manager's per-tile category-mask byte at tile_index has any
 * category bit selected by the query kind's category mask.
 * NOTE (same execution): field_query_tile_dir_state_present tests the direction-state mask
 * instead, and field_query_tile_kind_category_present is a board-pos wrapper over this one. */
s32 field_query_tile_category_mask_matches(void *field_manager, s32 tile_index, void *query_kind) {
    u8 *tile_category_masks = *(u8 **)((u8 *)field_manager + FIELD_MGR_CATEGORY_MASK_PTR);
    return (tile_category_masks[tile_index] & field_query_kind_category_mask(query_kind)) != 0;
}

/* Look up the category-bit mask for a query kind: the kind byte at queryKind indexes
 * the static 8-entry mask table used when testing field tiles against a kind filter.
 * NOTE (same execution): field_query_dir_state_mask and field_dir_grid_state_mask are
 * byte-identical table lookups over their own state-mask tables. */
u8 field_query_kind_category_mask(u8 *queryKind) {
    extern u8 g_field_query_kind_category_masks[];
    return g_field_query_kind_category_masks[*queryKind];
}

/* Looks up the per-direction cell-state mask selected by a query's direction-filter byte:
 * the filter indexes an 8-entry table with two bits per direction (00 03 0c 0f 30 33 3c 3f),
 * used to test a field tile's packed state byte. NOTE (same execution): byte-identical to
 * field_dir_grid_state_mask and func_0207e41c, which read the same table for their masks. */
u8 field_query_dir_state_mask(u8 *dir_filter) {
    extern u8 g_field_query_dir_state_masks[];
    return g_field_query_dir_state_masks[*dir_filter];
}

/* Returns the cell-byte bit mask for a direction grid, selected by the grid's
 * mask-index byte (1 << dir) from the shared direction-state mask table.
 * NOTE (same execution): field_query_dir_state_mask is byte-identical and reads the
 * same table to turn a query's direction-set filter into a cell-byte bit mask. */
u8 field_dir_grid_state_mask(u8 *grid) {
    extern u8 g_field_query_dir_state_masks[];
    return g_field_query_dir_state_masks[*grid];
}

void field_pos_query_tile_dir_state_present(M2C_UNK field, s32 posQuery) {
    M2C_UNK field_query_tile_dir_state_present(M2C_UNK, s32, s32);

    /* Test the field tile at a position query's board pos for any direction state
     * selected by the query's filter byte at POS_QUERY_FILTER_BYTE. NOTE (same
     * execution): field_query_pos_kind_category_present forwards the same query/board-pos
     * pair plus the same +8 filter byte to the kind-category test; only the callee differs. */
    field_query_tile_dir_state_present(field, posQuery, posQuery + POS_QUERY_FILTER_BYTE);
}

/* Test the field tile at a position query's board pos against the category mask
 * selected by the query's filter byte (POS_QUERY_FILTER_BYTE), returning nonzero if
 * any category bit matches. NOTE (same execution shape): field_pos_query_tile_dir_state_present
 * unpacks the same query but tests the direction-state mask instead. */
void field_query_pos_kind_category_present(M2C_UNK fieldManager, s32 posQuery) {
    M2C_UNK field_query_tile_kind_category_present(M2C_UNK, s32, s32);

    /* Test the field tile at a position query's board pos against the kind-category
     * filter byte embedded in that query at POS_QUERY_FILTER_BYTE.
     * NOTE (same execution): byte-identical to func_0207e430, which forwards the same
     * query and embedded filter byte to the direction-state test instead. */
    field_query_tile_kind_category_present(fieldManager, posQuery, posQuery + POS_QUERY_FILTER_BYTE);
}

/* Returns whether the field's per-tile state byte at the position query's board pos has any
 * direction state selected by the query's direction-filter byte. Same execution as field_query_tile_category_mask_matches
 * and field_query_tile_kind_category_present, which test the one-bit-per-direction category mask instead. */
s32 field_query_tile_dir_state_present(s32 field, s32 pos_query, s32 dir_filter) {
    s32 tile_index = board_pos_to_tile_index((void *)pos_query);
    u8 *tile_state;
    u8 *tile_states = *((u8 **)(((u8 *)field) + FIELD_MGR_CATEGORY_MASK_PTR));
    tile_state = &tile_states[tile_index];
    return ((*tile_state) & field_query_dir_state_mask((void *)dir_filter)) != 0;
}

/* Collects the board entities covered by a catalog part's footprint placed at origin_pos. Builds a
 * FieldTileRect from the part size, clamps its inclusive max column/row to the current floor, packs
 * the part's direction flags into a query filter and forwards the rect to collect_positions_in_query_box.
 * Same execution as collect_positions_in_radius, which clamps the same maxCol/maxRow rect fields before collecting. */
void collect_query_area_positions(M2C_UNK field_manager, M2C_UNK out_positions, M2C_UNK part_ref,
                                  M2C_UNK origin_pos, s32 query_param) {
    void *catalog_get_part_offset(s32 part);
    void part_info_direction_mask(void *out_mask, M2C_UNK part);
    void add_byte_board_pos(void *out, void *origin, void *offset);
    void collect_positions_in_query_box(M2C_UNK field, M2C_UNK out, void *rect, u8 *kind, s32 param);
    u32 floor_get_width(s32 floor);
    u32 floor_get_height(s32 floor);
    void field_tile_rect_init_corners(void *rect, M2C_UNK min, void *max);
    extern s32 g_current_floor;
    FieldTileRect query_area;
    ByteBoardPos far_corner;
    u8 query_filter;

    add_byte_board_pos(&far_corner, origin_pos, catalog_get_part_offset(part_ref));
    field_tile_rect_init_corners(&query_area, origin_pos, &far_corner);
    query_area.maxCol -= 1;
    query_area.maxRow -= 1;
    if ((u32)query_area.maxRow >= floor_get_height(g_current_floor)) {
        query_area.maxRow = (u8)(floor_get_height(g_current_floor) - 1);
    }
    if ((u32)query_area.maxCol >= floor_get_width(g_current_floor)) {
        query_area.maxCol = (u8)(floor_get_width(g_current_floor) - 1);
    }
    part_info_direction_mask(&query_filter, part_ref);
    collect_positions_in_query_box(field_manager, out_positions, &query_area, &query_filter, query_param);
}

u16 sum_resources_in_query_box(void *field_manager, void *query_pos, void *search_radius, u8 *resource_kind) {
    extern u8 g_field_query_params[2];
    u16 total;
    s32 resource_team;
    s32 i;
    u32 matching_tiles[16];
    u8 alternate_kind;
    void *unit;
    u8 *query_kind;
    /* Sums the per-unit value bytes of the units selected on the queried query-box
       tiles, accepting a unit whose team matches the query kind or is not one of
       the resource's supported kinds. Same execution as collect_tiles_for_resource_type
       and collect_path_tiles_for_team, which collect those tiles instead; they share
       the query-box collector collect_positions_in_radius. */
    total = 0;
    resource_team = 0;
    query_kind = get_query_param_pair();
    if (*resource_kind != *query_kind)
        resource_team = get_other_team_state(resource_kind);
    pos_list_init(matching_tiles, 1);
    alternate_kind = g_field_query_params[FIELD_QUERY_KIND_ALTERNATE];
    query_kind = get_query_param_pair();
    collect_positions_in_radius(field_manager, matching_tiles, query_pos, search_radius, &alternate_kind, query_kind);
    i = 0;
    if (pos_list_count(matching_tiles) > 0) {
        do {
            pos_list_get_ref(matching_tiles, i);
            unit = get_selected_unit();
            if (unit) {
                query_kind = get_query_param_pair();
                if ((*resource_kind == *query_kind) ||
                    ((resource_team != 0) && (team_state_contains_kind(resource_team, (u8 *)unit + SIM_ENT_TEAM_REF) == 0))) {
                    void *info = *(void **)((u8 *)unit + SIM_ENT_UNIT_INFO);
                    info = *(void **)((u8 *)info + SIM_ENT_UNIT_INFO_DETAIL);
                    total = (u16)(total + *((u8 *)info + UNIT_INFO_VALUE_BYTE));
                }
            }
            i++;
        } while (i < pos_list_count(matching_tiles));
    }
    stack_array_entity_ref_slot_00(matching_tiles);
    return total;
}

/* Collects the queried board tiles whose selected unit belongs to the team registered for
 * resource_kind, appending them to out_tiles and returning the resulting count. Tiles whose
 * unit kind is the current query kind are accepted unconditionally; otherwise the unit's
 * team must differ from the resource's team and not be one of its supported kinds.
 * Same execution as collect_path_tiles_for_team (different position collector) and sum_resources_in_query_box (sums
 * unit resource amounts instead of collecting tiles). */
u32 collect_tiles_for_resource_type(void *field_manager, void *out_tiles, void *query_pos,
                                    void *search_radius, u8 *resource_kind) {
    extern u8 g_field_query_params[2];
    u32 count;
    u32 resource_team = 0;
    s32 i;
    u32 matching_tiles[16];
    u8 alternate_kind;
    void *unit;
    void *tile;
    u8 *query_kind;

    query_kind = get_query_param_pair();
    if (*resource_kind != *query_kind)
        resource_team = get_other_team_state(resource_kind);
    pos_list_init(matching_tiles, 1);
    alternate_kind = g_field_query_params[FIELD_QUERY_KIND_ALTERNATE];
    query_kind = get_query_param_pair();
    collect_positions_in_radius(field_manager, matching_tiles, query_pos, search_radius, &alternate_kind, query_kind);
    i = 0;
    count = pos_list_count(matching_tiles);
    if ((s32)count > 0)
        do {
            tile = pos_list_get_ref(matching_tiles, i);
            unit = get_selected_unit();
            if (unit) {
                query_kind = get_query_param_pair();
                if (*resource_kind == *query_kind)
                    pos_list_push(out_tiles, tile);
                else {
                    u32 unit_team = get_other_team_state((u8 *)unit + SIM_ENT_TEAM_REF);
                    if (resource_team && unit_team && unit_team != resource_team &&
                        team_state_contains_kind(resource_team, (u8 *)unit + SIM_ENT_TEAM_REF) == 0)
                        pos_list_push(out_tiles, tile);
                }
            }
            i++;
        } while (i < (s32)pos_list_count(matching_tiles));
    count = pos_list_count(out_tiles);
    stack_array_entity_ref_slot_00(matching_tiles);
    return count;
}

/* Collects the queried board tiles along path whose selected unit belongs to the team
 * registered for team_ref, appending them to out_tiles and returning the resulting count.
 * Tiles whose unit kind is the current query kind are accepted unconditionally; otherwise
 * the unit's team must differ from the resource's team and not be one of its supported
 * kinds. Same execution as collect_tiles_for_resource_type (query-box collector instead of
 * the path collector) and sum_resources_in_query_box (sums unit resource amounts instead of tiles). */
s32 collect_path_tiles_for_team(void *field_manager, void *out_tiles, void *path, void *query_filter, u8 *team_ref) {
    void collect_positions_along_path(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    u32 count;
    u32 resource_team = 0;
    s32 i;
    u32 matching_tiles[16];
    void *unit;
    void *tile;
    u8 *query_kind;
    query_kind = get_query_param_pair();
    if (*team_ref != *query_kind)
        resource_team = get_other_team_state(team_ref);
    pos_list_init(matching_tiles, 1);
    collect_positions_along_path(field_manager, (M2C_UNK)matching_tiles, path, query_filter);
    i = 0;
    count = pos_list_count(matching_tiles);
    if ((s32)count > 0)
        do {
            tile = pos_list_get_ref(matching_tiles, i);
            unit = get_selected_unit();
            if (unit) {
                query_kind = get_query_param_pair();
                if (*team_ref == *query_kind)
                    pos_list_push(out_tiles, tile);
                else {
                    u32 unit_team = get_other_team_state((u8 *)unit + SIM_ENT_TEAM_REF);
                    if (resource_team && unit_team && unit_team != resource_team &&
                        team_state_contains_kind(resource_team, (u8 *)unit + SIM_ENT_TEAM_REF) == 0)
                        pos_list_push(out_tiles, tile);
                }
            }
            i++;
        } while (i < (s32)pos_list_count(matching_tiles));
    count = pos_list_count(out_tiles);
    stack_array_entity_ref_slot_00(matching_tiles);
    return count;
}

/* Clears out_positions, walks every board position in path (a board-position list) and collects
 * the tiles accepted by collect_positions_at_tile into out_positions, then clears SIM_ENT_QUERY_MARK
 * on each collected entity.  The trailing pos_list_count() call is kept for its exact codegen.
 * NOTE (same execution): collect_positions_in_query_box (rectangle walk) and collect_positions_at_board_pos (single
 * tile) share this clear/collect/unmark tail. */
void collect_positions_along_path(M2C_UNK field_manager, M2C_UNK out_positions, M2C_UNK path, M2C_UNK query_kind) {
    M2C_UNK collect_positions_at_tile(M2C_UNK, M2C_UNK, s32, M2C_UNK, s32);
    void *get_entity_at_query_pos();
    s32 get_query_param_pair();
    s32 pos_list_count(M2C_UNK);
    M2C_UNK pos_list_get_ref(M2C_UNK, s32);
    M2C_UNK pos_list_clear(M2C_UNK);
    s32 board_pos_list_count(M2C_UNK);
    M2C_UNK board_pos_list_get_ref(M2C_UNK, s32);
    s32 tile_index;
    s32 i;
    s32 j;

    pos_list_clear(out_positions);
    i = 0;
    if (board_pos_list_count(path) > 0) {
        do {
            tile_index = board_pos_to_tile_index(board_pos_list_get_ref(path, i));
            collect_positions_at_tile(field_manager, out_positions, tile_index, query_kind, get_query_param_pair());
            i += 1;
        } while (i < board_pos_list_count(path));
    }
    j = 0;
    if (pos_list_count(out_positions) > 0) {
        do {
            pos_list_get_ref(out_positions, j);
            M2C_FIELD(get_entity_at_query_pos(), s8 *, SIM_ENT_QUERY_MARK) = 0;
            j += 1;
        } while (j < pos_list_count(out_positions));
    }
    pos_list_count(out_positions);
}

/* Walks the queried board rectangle (query_box: min column/row at +8/+9, max column/row at
 * +16/+17), collecting the tiles accepted by collect_positions_at_tile into out_positions, then clears
 * SIM_ENT_QUERY_MARK on every collected entity. Same execution as collect_positions_along_path
 * (path walk) and collect_positions_at_board_pos (single tile), which share the pos-list clearing tail. */
void collect_positions_in_query_box(M2C_UNK field_manager, M2C_UNK out_positions, void *query_box, u8 *query_kind, s32 query_param) {
    struct {
        M2C_UNK data;
        volatile u8 col;
        volatile u8 row;
    } tile_pos;
    s32 tile_index, i, next_row, next_col, row_start;
    pos_list_clear(out_positions);
    vector2u8_init(&tile_pos.data);
    row_start = M2C_FIELD(query_box, u8 *, 9);
    tile_pos.row = row_start;
    if ((u32)row_start <= (u32)M2C_FIELD(query_box, u8 *, 17)) {
        do {
            if (((s32 (*)(M2C_UNK))catalog_part_count)(field_manager) > 0) {
                tile_pos.col = M2C_FIELD(query_box, u8 *, 8);
                tile_index = board_pos_to_tile_index(&tile_pos.data);
                if ((u32)tile_pos.col <= (u32)M2C_FIELD(query_box, u8 *, 16)) {
                    do {
                        collect_positions_at_tile(field_manager, out_positions, tile_index, query_kind, query_param);
                        tile_index++;
                        next_col = tile_pos.col + 1;
                        tile_pos.col = next_col;
                    } while ((u32)(next_col & 255) <= (u32)M2C_FIELD(query_box, u8 *, 16));
                }
            }
            next_row = tile_pos.row + 1;
            tile_pos.row = next_row;
        } while ((u32)(next_row & 255) <= (u32)M2C_FIELD(query_box, u8 *, 17));
    }
    i = 0;
    if (pos_list_count(out_positions) <= 0)
        return;
    do {
        pos_list_get_ref(out_positions, i);
        M2C_FIELD(get_entity_at_query_pos(), s8 *, SIM_ENT_QUERY_MARK) = 0;
        i++;
    } while (i < pos_list_count(out_positions));
}

/* Forwards one board-position query to collect_positions_at_board_pos: `query` carries
 * a tagged tile at +0 and its kind/direction filter byte at POS_QUERY_FILTER_BYTE
 * (+8), so the wrapper passes the query base as the board pos and that embedded byte
 * as the query-kind pointer, together with the caller's query parameter.
 * NOTE (same execution): no byte-identical twin; collect_positions_in_query_box and
 * collect_positions_along_path share the collector but walk a rectangle or a path. */
void find_matching_positions(M2C_UNK field_manager, M2C_UNK out_positions, s32 query, s32 query_param) {
    M2C_UNK collect_positions_at_board_pos(M2C_UNK, M2C_UNK, s32, s32, s32);
    collect_positions_at_board_pos(field_manager, out_positions, query, query + POS_QUERY_FILTER_BYTE, query_param);
}

/* Same execution as target (99.0%, score 58): nested (d,c) iteration over the catalog's
 * [5]/[4] counts with the catalog_part_count gate at the d level, add_byte_board_pos(sp4,&obj,arg2)
 * + part_info_direction_mask(&sp0,arg1) per element, and early `return 1` when field_query_tile_kind_category_present matches.
 * Same shape as the matched unit_place_footprint/footprint_overlaps_occupied_tile but with the extra gate and return.
 * Remaining diffs are a cyclic register coloring of temp/sp4/obj/sp0, not a behaviour change. */
#pragma opt_common_subs off
s32 func_0207e2a8(M2C_UNK arg0, M2C_UNK arg1, void *arg2) {
    void *catalog_get_part_offset(M2C_UNK);
    void part_info_direction_mask(void *, M2C_UNK);
    void add_byte_board_pos(void *, void *, void *);
    s32 catalog_part_count(M2C_UNK, u8);
    s32 field_query_tile_kind_category_present(M2C_UNK, M2C_UNK, M2C_UNK);
    void vector2u8_init(void *);
    struct Catalog_0207e2a8 {
        u8 pad[4];
        u8 count4;
        u8 count5;
    };
    struct {
        M2C_UNK f;
        u8 c;
        u8 d;
    } obj;
    M2C_UNK sp4[2];
    M2C_UNK sp0;
    struct Catalog_0207e2a8 *cat;

    vector2u8_init(&obj);
    cat = (struct Catalog_0207e2a8 *)catalog_get_part_offset(arg1);
    for (obj.d = 0; (u32)obj.d < (u32)cat->count5; obj.d++) {
        if (catalog_part_count(arg0, ((u8 *)arg2)[5]) > 0) {
            for (obj.c = 0; (u32)obj.c < (u32)cat->count4; obj.c++) {
                add_byte_board_pos(sp4, &obj, arg2);
                part_info_direction_mask(&sp0, arg1);
                if (field_query_tile_kind_category_present(arg0, (M2C_UNK)sp4, (M2C_UNK)&sp0) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
#pragma opt_common_subs on
