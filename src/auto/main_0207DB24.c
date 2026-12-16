/* 27 functions from 0x0207DB24 to 0x0207EAE0 (main), found by ds-decomp. */
#include "common.h"

void vector2u8_init(void *);
s32 catalog_part_count(M2C_UNK, u8);
void collect_positions_in_query_box(M2C_UNK, M2C_UNK, void *, u8 *, s32);

/* Unmark one uncommitted footprint tile (cell state 1): if the tile ref belongs
 * to this entity, clear the grid cell to state 0, copy the current ref into the
 * tile ref and decrement the row's tile count. State 0 is ignored and state 2
 * is only ref-checked. Same switch shape as sim_entity_unmark_footprint_tile_committed
 * (which clears state 2) with cases 1/2 swapped; no function has identical execution. */
void sim_entity_unmark_footprint_tile(M2C_UNK fieldManager, void *tilePos, M2C_UNK dir, s32 entity) {
    void *field_dir_grid_tile_ref(s32, s32);
    M2C_UNK field_dir_grid_set_cell_state(s32, s32, M2C_UNK);
    s32 field_dir_grid_cell_state(s32, s32);
    s32 field_direction_grid_at(M2C_UNK, M2C_UNK);
    s32 board_pos_to_tile_index(void *);
    s16 *field_row_tile_count_ptr(M2C_UNK, u8);
    void *get_current_ref();
    s32 same_unit_ref(void *, s32);
    s16 *tileCount;
    s32 tileIndex;
    s32 cellState;
    s32 dirGrid;
    void *tileRef;
    void *currentRef;
    void *storedRef;

    dirGrid = field_direction_grid_at(fieldManager, dir);
    tileIndex = board_pos_to_tile_index(tilePos);
    cellState = field_dir_grid_cell_state(dirGrid, tileIndex);
    tileRef = field_dir_grid_tile_ref(dirGrid, tileIndex);
    storedRef = tileRef;
    switch (cellState) {
    case 0:
        return;
    case 1:
        if (same_unit_ref(tileRef, entity + SIM_ENT_UNIT_REF) == 0) {
            return;
        }
        field_dir_grid_set_cell_state(dirGrid, tileIndex, 0);
        currentRef = get_current_ref();
        M2C_FIELD(storedRef, u8 *, 0) = (u8)M2C_FIELD(currentRef, u8 *, 0);
        M2C_FIELD(storedRef, u8 *, 1) = (u8)M2C_FIELD(currentRef, u8 *, 1);
        tileCount = field_row_tile_count_ptr(fieldManager, M2C_FIELD(tilePos, u8 *, BOARD_POS_TILE_Y));
        *tileCount -= 1;
        return;
    case 2:
        same_unit_ref(tileRef, entity + SIM_ENT_UNIT_REF);
        return;
    }
}

/* Convert a tagged board position to a linear floor-tile index: the tile's column
 * (x at +4) plus the row offset for its row (y at +5) on the current floor.
 * NOTE (same execution): no other function performs this row-offset lookup. */
s32 board_pos_to_tile_index(void *arg0) {
    extern u16 g_floor_row_offsets[];
    ByteBoardPos *boardPos = arg0;
    return boardPos->x + g_floor_row_offsets[boardPos->y];
}

/* Return nonzero when placing `unit` at `pos` would overlap an already occupied
 * footprint tile: pass the unit's catalog part record (SIM_ENT_INFO_PTR) to the
 * overlap probe with no size padding. NOTE (same execution): a tail-call wrapper;
 * the probe's footprint walk is shared with part_shape_placement_valid and the
 * other footprint placement walks. */
s32 placement_is_blocked(s32 fieldManager, void *unit, s32 pos) {
    s32 footprint_overlaps_occupied_tile(s32, s32, s32, s32);
    return footprint_overlaps_occupied_tile(fieldManager, M2C_FIELD(unit, s32 *, SIM_ENT_INFO_PTR), pos, 0);
}

M2C_UNK footprint_overlaps_occupied_tile(M2C_UNK arg0, s32 arg1, M2C_UNK arg2, M2C_UNK arg3) {
    void *catalog_get_part_offset(s32);
    void part_info_direction_mask(void *, s32);
    void add_byte_board_pos(void *, void *, void *);
    s32 catalog_part_count(M2C_UNK, u8);
    void vector2u8_init(void *);
    struct {
        M2C_UNK f;
        u8 c;
        u8 d;
    } obj;
    M2C_UNK sp4[2];
    s32 sp0;
    void *temp_r6;
    void *ptr0;
    void *ptr4;
    vector2u8_init(&obj);
    temp_r6 = catalog_get_part_offset(arg1);
    for (obj.d = 0; obj.d < (s32)arg3 + M2C_FIELD((unsigned)temp_r6, u8 *, 5); obj.d++) {
        if (catalog_part_count(arg0, M2C_FIELD(arg2, u8 *, 5)) > 0) {
            for (obj.c = 0; (s32)obj.c < (s32)arg3 + M2C_FIELD(temp_r6, u8 *, 4); obj.c++) {
                ptr0 = &sp0;
                ptr4 = sp4;
                add_byte_board_pos(ptr4, &obj, (void *)arg2);
                part_info_direction_mask(ptr0, arg1);
                if (field_query_tile_dir_state_present(arg0, (s32)ptr4, (s32)ptr0))
                    return 1;
            }
        }
    }
    return 0;
}

u8 field_query_kind_category_mask(u8 *);
u8 field_query_dir_state_mask(u8 *);

/* Clear a placed entity's footprint: walk the catalog part-shape cells over the
 * three direction bits of the entity info record and unmark every covered board
 * tile with sim_entity_unmark_footprint_tile_committed (cell state 2).
 * SAME EXECUTION: byte-identical to unit_place_footprint apart from the per-tile
 * helper (which clears cell state 1); the same walk also drives
 * unit_try_place_footprint and sim_entity_try_mark_footprint. */
void sim_entity_unmark_footprint(M2C_UNK field, M2C_UNK originPos, void *entity) {
    void *catalog_get_part_offset(s32);
    void part_info_direction_mask(void *, s32);
    void add_byte_board_pos(void *, void *, void *);
    void sim_entity_unmark_footprint_tile_committed(M2C_UNK, void *, M2C_UNK, s32);
    void vector2u8_init(void *);
    ByteBoardPos offset;
    M2C_UNK tilePos[2];
    u8 dirMask;
    s32 info;
    void *shape;
    s32 dir;

    info = M2C_FIELD(entity, s32 *, SIM_ENT_INFO_PTR);
    vector2u8_init(&offset);
    shape = catalog_get_part_offset(info);
    for (dir = 0; dir < FOOTPRINT_DIR_COUNT; dir++) {
        part_info_direction_mask(&dirMask, info);
        if (dirMask & (1 << dir)) {
            for (offset.y = 0; (u32)offset.y < (u32)M2C_FIELD(shape, u8 *, CATALOG_PART_SHAPE_HEIGHT); offset.y++) {
                for (offset.x = 0; (u32)offset.x < (u32)M2C_FIELD(shape, u8 *, CATALOG_PART_SHAPE_WIDTH); offset.x++) {
                    add_byte_board_pos(tilePos, &offset, originPos);
                    sim_entity_unmark_footprint_tile_committed(field, tilePos, dir, entity);
                }
            }
        }
    }
}

/* Unmark one committed footprint tile (cell state 2): if the tile ref belongs to
 * this entity, clear the grid cell to state 0, copy the current ref into the tile
 * ref and decrement the row's tile count. State 0 is ignored and state 1 is only
 * ref-checked. Same switch shape as sim_entity_unmark_footprint_tile (which clears
 * state 1) with cases 1/2 swapped; no byte-identical twin exists. */
void sim_entity_unmark_footprint_tile_committed(M2C_UNK fieldManager, void *tilePos, M2C_UNK dir, s32 entity) {
    void *field_dir_grid_tile_ref(s32, s32);
    M2C_UNK field_dir_grid_set_cell_state(s32, s32, M2C_UNK);
    s32 field_dir_grid_cell_state(s32, s32);
    s32 field_direction_grid_at(M2C_UNK, M2C_UNK);
    s32 board_pos_to_tile_index(void *);
    s16 *field_row_tile_count_ptr(M2C_UNK, u8);
    void *get_current_ref();
    s32 same_unit_ref(void *, s32);
    s16 *tileCount;
    s32 dirGrid;
    s32 cellState;
    s32 tileIndex;
    void *tileRef;
    void *currentRef;
    void *storedRef;

    tileIndex = board_pos_to_tile_index(tilePos);
    dirGrid = field_direction_grid_at(fieldManager, dir);
    cellState = field_dir_grid_cell_state(dirGrid, tileIndex);
    tileRef = field_dir_grid_tile_ref(dirGrid, tileIndex);
    storedRef = tileRef;
    switch (cellState) {
    case 0:
        return;
    case 1:
        same_unit_ref(tileRef, entity + SIM_ENT_UNIT_REF);
        return;
    case 2:
        if (same_unit_ref(tileRef, entity + SIM_ENT_UNIT_REF) == 0) {
            return;
        }
        field_dir_grid_set_cell_state(dirGrid, tileIndex, 0);
        currentRef = get_current_ref();
        M2C_FIELD(storedRef, u8 *, 0) = (u8)M2C_FIELD(currentRef, u8 *, 0);
        M2C_FIELD(storedRef, u8 *, 1) = (u8)M2C_FIELD(currentRef, u8 *, 1);
        tileCount = field_row_tile_count_ptr(fieldManager, M2C_FIELD(tilePos, u8 *, BOARD_POS_TILE_Y));
        *tileCount -= 1;
        return;
    }
}

/*
 * Clears every tile of a unit's catalog part footprint: walk the three direction
 * bits from the entity's info record, and for each accepted direction enumerate
 * the part-shape rectangle from originPos and clear that tile through
 * sim_entity_unmark_footprint_tile. NOTE (same execution): this is the same walk
 * as sim_entity_unmark_footprint, which differs only by calling
 * sim_entity_unmark_footprint_tile_committed (state 2) instead of
 * sim_entity_unmark_footprint_tile (state 1); those two per-tile helpers are one
 * switch with cases 1 and 2 swapped. No other function has identical execution.
 */
void unit_place_footprint(M2C_UNK field, M2C_UNK originPos, void *entity) {
    void *catalog_get_part_offset(s32);
    void part_info_direction_mask(void *, s32);
    void add_byte_board_pos(void *, void *, void *);
    void sim_entity_unmark_footprint_tile(M2C_UNK, void *, M2C_UNK, s32);
    void vector2u8_init(void *);
    ByteBoardPos offset;
    M2C_UNK tilePos[2];
    u8 dirMask;
    s32 info;
    void *shape;
    s32 dir;

    info = M2C_FIELD(entity, s32 *, SIM_ENT_INFO_PTR);
    vector2u8_init(&offset);
    shape = catalog_get_part_offset(info);
    for (dir = 0; dir < FOOTPRINT_DIR_COUNT; dir++) {
        part_info_direction_mask(&dirMask, info);
        if (dirMask & (1 << dir)) {
            for (offset.y = 0; (u32)offset.y < (u32)M2C_FIELD(shape, u8 *, CATALOG_PART_SHAPE_HEIGHT); offset.y++) {
                for (offset.x = 0; (u32)offset.x < (u32)M2C_FIELD(shape, u8 *, CATALOG_PART_SHAPE_WIDTH); offset.x++) {
                    add_byte_board_pos(tilePos, &offset, originPos);
                    sim_entity_unmark_footprint_tile(field, tilePos, dir, entity);
                }
            }
        }
    }
}


/* Try to place a unit's footprint at originPos: walk the catalog part-shape tiles
 * over the three direction bits, commit with unit_place_footprint on the first tile
 * unit_place_footprint_tile accepts (return 0), else return 1. Same execution as
 * sim_entity_try_mark_footprint (func_0207DA08). */
s32 unit_try_place_footprint(M2C_UNK field, M2C_UNK originPos, void *entity) {
    void *catalog_get_part_offset(s32);
    void part_info_direction_mask(void *, s32);
    void add_byte_board_pos(void *, void *, void *);
    s32 unit_place_footprint_tile(M2C_UNK, void *, s32, void *);
    void unit_place_footprint(M2C_UNK, M2C_UNK, void *);
    void vector2u8_init(void *);
    ByteBoardPos offset;
    M2C_UNK tilePos[2];
    u8 dirMask;
    s32 info;
    void *shape;
    s32 dir;

    info = M2C_FIELD(entity, s32 *, SIM_ENT_INFO_PTR);
    vector2u8_init(&offset);
    shape = catalog_get_part_offset(info);
    for (dir = 0; dir < FOOTPRINT_DIR_COUNT; dir++) {
        part_info_direction_mask(&dirMask, info);
        if (dirMask & (1 << dir)) {
            for (offset.y = 0; (u32)offset.y < (u32)M2C_FIELD(shape, u8 *, CATALOG_PART_SHAPE_HEIGHT); offset.y++) {
                for (offset.x = 0; (u32)offset.x < (u32)M2C_FIELD(shape, u8 *, CATALOG_PART_SHAPE_WIDTH); offset.x++) {
                    add_byte_board_pos(tilePos, &offset, originPos);
                    if (unit_place_footprint_tile(field, tilePos, dir, entity) == 0) {
                        unit_place_footprint(field, (M2C_UNK)tilePos, entity);
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}

#pragma opt_common_subs on

s32 unit_place_footprint_tile(M2C_UNK fieldManager, void *tilePos, s32 dir, void *entity) {
    void *field_dir_grid_tile_ref(s32, s32);
    M2C_UNK field_dir_grid_set_cell_state(s32, s32, M2C_UNK);
    s32 field_dir_grid_cell_state(s32, s32);
    s32 field_direction_grid_at(M2C_UNK, M2C_UNK);
    s32 board_pos_to_tile_index(void *);
    s16 *field_row_tile_count_ptr(M2C_UNK, u8);
    s32 same_unit_ref(void *, s32);
    s16 *tileCount;
    s32 tileIndex;
    s32 dirGrid;
    s32 cellState;
    void *tileRef;

    /* Test one footprint tile for unit placement: cell state 0 is free (claim it
     * by writing state 1 and storing the unit ref), state 2 is a stale claim by
     * this unit (take it over), state 1 belongs to another unit (reject it).
     * Same execution as sim_entity_mark_footprint_tile, which writes state 2,
     * and the two unmark variants; unit_try_place_footprint shares this walk
     * with sim_entity_try_mark_footprint. */
    dirGrid = field_direction_grid_at(fieldManager, dir);
    tileIndex = board_pos_to_tile_index(tilePos);
    cellState = field_dir_grid_cell_state(dirGrid, tileIndex);
    tileRef = field_dir_grid_tile_ref(dirGrid, tileIndex);
    switch (cellState) {
    case 1:
        if (same_unit_ref(tileRef, (s32)entity + SIM_ENT_UNIT_REF) != 0) {
            break;
        }
        return 0;
    case 2:
        if (same_unit_ref(tileRef, (s32)entity + SIM_ENT_UNIT_REF) != 0) {
            field_dir_grid_set_cell_state(dirGrid, tileIndex, 1);
        } else {
            return 0;
        }
        break;
    case 0:
        field_dir_grid_set_cell_state(dirGrid, tileIndex, 1);
        M2C_FIELD(tileRef, u8 *, 0) = (u8) * ((u8 *)entity + SIM_ENT_UNIT_REF);
        M2C_FIELD(tileRef, u8 *, 1) = (u8) * ((u8 *)entity + SIM_ENT_UNIT_REF + 1);
        tileCount = field_row_tile_count_ptr(fieldManager, M2C_FIELD(tilePos, u8 *, BOARD_POS_TILE_Y));
        *tileCount += 1;
        break;
    }
    return 1;
}

/* Test one footprint tile for sim marking: cell state 0 is free (write state 2 and store
 * the unit ref), while states 1 and 2 already claimed by another unit are rejected.
 * SAME EXECUTION as unit_place_footprint_tile (which writes state 1 and treats state 2
 * differently) and the two unmark helpers (cases 1/2 swapped); all four per-tile helpers
 * share this switch shape and differ only in the cell state they write. */
s32 sim_entity_mark_footprint_tile(M2C_UNK fieldManager, void *tilePos, M2C_UNK dir, void *entity) {
    void *field_dir_grid_tile_ref(s32, s32);
    M2C_UNK field_dir_grid_set_cell_state(s32, s32, M2C_UNK);
    s32 field_dir_grid_cell_state(s32, s32);
    s32 field_direction_grid_at(M2C_UNK, M2C_UNK);
    s32 board_pos_to_tile_index(void *);
    s16 *field_row_tile_count_ptr(M2C_UNK, u8);
    s32 same_unit_ref(void *, s32);
    s16 *tileCount;
    s32 tileIndex;
    s32 dirGrid;
    s32 cellState;
    void *tileRef;

    tileIndex = board_pos_to_tile_index(tilePos);
    dirGrid = field_direction_grid_at(fieldManager, dir);
    cellState = field_dir_grid_cell_state(dirGrid, tileIndex);
    tileRef = field_dir_grid_tile_ref(dirGrid, tileIndex);
    switch (cellState) {
    case 1:
        if (same_unit_ref(tileRef, (s32)entity + SIM_ENT_UNIT_REF) != 0) {
            break;
        }
        return 0;
    case 2:
        if (same_unit_ref(tileRef, (s32)entity + SIM_ENT_UNIT_REF) != 0) {
            break;
        }
        return 0;
    default:
    case 0:
        field_dir_grid_set_cell_state(dirGrid, tileIndex, 2);
        M2C_FIELD(tileRef, u8 *, 0) = (u8) * ((u8 *)entity + SIM_ENT_UNIT_REF);
        M2C_FIELD(tileRef, u8 *, 1) = (u8) * ((u8 *)entity + SIM_ENT_UNIT_REF + 1);
        tileCount = field_row_tile_count_ptr(fieldManager, M2C_FIELD(tilePos, u8 *, BOARD_POS_TILE_Y));
        *tileCount += 1;
        break;
    }
    return 1;
}
