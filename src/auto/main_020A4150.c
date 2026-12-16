/* 44 functions from 0x020A4150 to 0x020A5138 (main), found by ds-decomp. */
#include "common.h"

M2C_UNK array_s32_push(s32);
void *array_s32_erase_at(void *, s32);

typedef struct {
    u8 value;
} ByteValue;
typedef struct {
    u8 x, y;
} PositionPair;
typedef struct {
    u16 value;
} PositionValue;
typedef struct {
    PositionValue values[6];
    void *item;
} PositionWork;

u8 floor_get_width(void *arg0);
u8 floor_get_height(void *arg0);

#pragma thumb on
void world_refresh_tiles_near_board_pos(void *world, void *center) {
    s32 make_global_pos_query(void *, void *);
    s32 get_pos_tile_type(void *);
    void world_set_tile_graphic_from_terrain(void *, void *);
    s32 init_byte_board_pos(void *, u8, u8);
    u32 queryPos[3];
    u32 minPos[2];
    u32 maxPos[2];
    u32 tile[2];
    s32 heightLimit;
    s32 widthLimit;
    s32 minX;
    s32 maxX;
    s32 minY;
    s32 maxY;
    void *tileOut;
    void *queryOut;

    /* Refresh the graphics of every open tile within WORLD_TILE_REFRESH_RADIUS
     * of center, clipped to the world; the all-world pass has the same body. */
    minY = (*((u8 *)(((char *)center) + BOARD_POS_TILE_Y))) - WORLD_TILE_REFRESH_RADIUS;
    if (minY <= 0) {
        minY = 0;
    }
    minX = (*((u8 *)(((char *)center) + BOARD_POS_TILE_X))) - WORLD_TILE_REFRESH_RADIUS;
    if (minX <= 0) {
        minX = 0;
    }
    init_byte_board_pos(minPos, (u8)minX, (u8)minY);
    maxY = (*((u8 *)(((char *)center) + BOARD_POS_TILE_Y))) + WORLD_TILE_REFRESH_RADIUS;
    heightLimit = (*((u8 *)(((char *)world) + WORLD_TERRAIN_HEIGHT))) - 1;
    if (maxY >= heightLimit) {
        maxY = heightLimit;
    }
    maxX = (*((u8 *)(((char *)center) + BOARD_POS_TILE_X))) + WORLD_TILE_REFRESH_RADIUS;
    widthLimit = (*((u8 *)(((char *)world) + WORLD_TERRAIN_WIDTH))) - 1;
    if (maxX >= widthLimit) {
        maxX = widthLimit;
    }
    init_byte_board_pos(maxPos, (u8)maxX, (u8)maxY);
    init_byte_board_pos(tile, 0, 0);
    M2C_FIELD(tile, u8 *, BOARD_POS_TILE_Y) = M2C_FIELD(tile, u8 *, 21);
    if ((u32)M2C_FIELD(tile, u8 *, BOARD_POS_TILE_Y) <= (u32)M2C_FIELD(tile, u8 *, 13)) {
        do {
            tileOut = (void *)tile;
            queryOut = (void *)queryPos;
            M2C_FIELD(tile, u8 *, BOARD_POS_TILE_X) = M2C_FIELD(tile, u8 *, 20);
            if ((u32)M2C_FIELD(tile, u8 *, BOARD_POS_TILE_X) <= (u32)M2C_FIELD(tile, u8 *, 12)) {
                do {
                    make_global_pos_query(queryOut, tileOut);
                    if (get_pos_tile_type(queryOut) == WORLD_TILE_OPEN) {
                        world_set_tile_graphic_from_terrain(world, tileOut);
                    }
                    M2C_FIELD(tile, u8 *, BOARD_POS_TILE_X) = M2C_FIELD(tile, u8 *, BOARD_POS_TILE_X) + 1;
                } while ((u32)M2C_FIELD(tile, u8 *, BOARD_POS_TILE_X) <= (u32)M2C_FIELD(tile, u8 *, 12));
            }
            M2C_FIELD(tile, u8 *, BOARD_POS_TILE_Y) = M2C_FIELD(tile, u8 *, BOARD_POS_TILE_Y) + 1;
        } while ((u32)M2C_FIELD(tile, u8 *, BOARD_POS_TILE_Y) <= (u32)M2C_FIELD(tile, u8 *, 13));
    }
}
/* Writes a tile's graphic from its 3x3 terrain-neighbourhood code: find the
 * catalog row, index its graphic table and fall back to the tileset's default
 * graphic when the entry is absent. NOTE (same execution):
 * world_refresh_all_tile_graphics shares the per-tile open-test and graphic-write
 * body; only the tiles it iterates over differ. */
void world_set_tile_graphic_from_terrain(void *world, void *boardPos) {
    s32 tileset_catalog_find_row(void *, s32, s32);
    s16 *world_get_tile_graphic_ptr(void *, void *);
    s32 world_get_terrain_tile_mask(void *, u8, u8);
    extern void *g_tileset_catalog_base_masks[];
    extern u16 g_tileset_catalog_counts[];
    extern u8 *g_tileset_catalog_graphics[];
    extern u8 data_0214b9d0;

    void *pos = boardPos;
    void *tileWorld = world;
    s32 terrainCode;
    s32 row;
    u32 graphicIndex;

    terrainCode = world_get_terrain_tile_mask(tileWorld, M2C_FIELD(pos, u8 *, BOARD_POS_TILE_X), M2C_FIELD(pos, u8 *, BOARD_POS_TILE_Y));
    row = tileset_catalog_find_row(&g_tileset_catalog_base_masks, TILESET_CATALOG_ROWS, terrainCode);
    graphicIndex = terrainCode - (s32)g_tileset_catalog_base_masks[row];
    if (graphicIndex < g_tileset_catalog_counts[row]) {
        terrainCode = g_tileset_catalog_graphics[row][graphicIndex];
        if (terrainCode == TILESET_GRAPHIC_NONE) {
            *world_get_tile_graphic_ptr(tileWorld, pos) = data_0214b9d0;
            return;
        }
        *world_get_tile_graphic_ptr(tileWorld, pos) = terrainCode;
        return;
    }
    *world_get_tile_graphic_ptr(tileWorld, pos) = data_0214b9d0;
}
/* True when a board position's tile lies inside the floor's width/height.
 * NOTE (same execution): floor_contains_footprint repeats these bounds checks for
 * a footprint's far edge; it is not a byte-for-byte twin of this function. */
s32 floor_contains_board_pos(void *floor, void *boardPos) {
    if (M2C_FIELD(boardPos, u8 *, BOARD_POS_TILE_X) >= floor_get_width(floor)) {
        return 0;
    }
    if (M2C_FIELD(boardPos, u8 *, BOARD_POS_TILE_Y) < floor_get_height(floor)) {
        return 1;
    }
    return 0;
}

/* Reports whether a footprint of `footprint` size anchored at board position `pos`
 * fits inside `floor`: the origin tile must be in bounds and the far edge (origin
 * plus footprint width/height) must stay below the floor's width/height.
 * NOTE (same execution): no byte-for-byte twin is known; floor_contains_board_pos
 * is the single-tile form of the same bounds check. */
s32 floor_contains_footprint(void *floor, void *pos, void *footprint) {
    if (floor_contains_board_pos(floor, pos) == 0) {
        return 0;
    }
    if ((s32)(M2C_FIELD(pos, u8 *, BOARD_POS_TILE_X) + M2C_FIELD(footprint, u8 *, FOOTPRINT_SIZE_WIDTH)) >= floor_get_width(floor)) {
        return 0;
    }
    if ((s32)(M2C_FIELD(pos, u8 *, BOARD_POS_TILE_Y) + M2C_FIELD(footprint, u8 *, FOOTPRINT_SIZE_HEIGHT)) < floor_get_height(floor)) {
        return 1;
    }
    return 0;
}

/* Clears the window's board-position vector and refills it with the board
 * positions of player units in the global entity manager.  Same execution:
 * get_selectable_unit_at_query_pos and ui_window_erase_query_board_pos use this gate/type test
 * (the latter erases instead of adding); vector teardown matches gfx_list_clear. */
s32 ui_window_add_unit_board_pos(s32 window) {
    s32 get_unit_board_pos(void *, s32);
    s32 ui_window_push_unit_board_pos(s32, M2C_UNK *);
    M2C_UNK array_vector2u8_clear(M2C_UNK);
    M2C_UNK ptr_array_slot_00(void *);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, M2C_UNK *);
    extern u8 g_ptr_array_tag;
    extern u8 *g_entity_manager;
    u8 buf[44];
    s32 index;
    s32 byteOffset;
    void *unit;
    u8 *manager;
    s32 count;

    array_vector2u8_clear(window + UI_WINDOW_BOARD_POS_C);
    index = 0;
    manager = g_entity_manager;
    *(void **)&buf[8] = &g_ptr_array_tag;
    *(void **)&buf[12] = *(void **)(manager + ENTITY_LIST_ARRAY);
    count = *(s32 *)(manager + ENTITY_LIST_COUNT);
    *(s32 *)&buf[16] = count;
    *(s32 *)&buf[20] = *(s32 *)(manager + 16);
    *(s32 *)&buf[24] = *(s32 *)(manager + 20);
    buf[28] = manager[24];
    buf[29] = manager[25];
    *(s32 *)&buf[32] = *(s32 *)(manager + 28);
    *(s32 *)&buf[36] = *(s32 *)(manager + 32);
    *(s32 *)&buf[40] = *(s32 *)(manager + 36);
    if (count > 0) {
        byteOffset = index;
        do {
            unit = (*(void ***)&buf[12])[index];
            if (unit != NULL &&
                M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_INFO_PTR), void **, SIM_ENT_INFO_GATE_PTR), u8 *, SIM_ENT_INFO_GATE_BYTE) == SIM_ENT_INFO_GATE_PLAYER &&
                M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_RESOURCE_PTR), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, UNIT_RES_TYPE) == UNIT_RES_TYPE_PLAYER) {
                copy_byte_board_pos((M2C_UNK *)buf, (M2C_UNK *)get_unit_board_pos(unit, 0));
                ui_window_push_unit_board_pos(window, (M2C_UNK *)buf);
            }
            index += 1;
            byteOffset += 4;
        } while (index < *(s32 *)&buf[16]);
    }
    ptr_array_slot_00(&buf[8]);
    return 1;
}

/* Copies a UI window's board-position vector at UI_WINDOW_BOARD_POS_C into out,
 * then reports whether the copy holds any positions (1) or is empty (0).
 * NOTE (same execution): array_vector2u8_is_empty shares its count-at-+8 emptiness
 * test with c_list_is_empty, d_list_is_empty and pair_vec_is_empty; this function's
 * clear-then-fill prefix is also used by ui_window_add_unit_board_pos, which fills
 * the same vector from the entity manager instead of copying it. */
s32 ui_window_copy_board_positions(s32 window, M2C_UNK out) {
    M2C_UNK array_vector2u8_copy_assign(M2C_UNK, s32);
    M2C_UNK array_vector2u8_clear(M2C_UNK);
    s32 array_vector2u8_is_empty(M2C_UNK);
    array_vector2u8_clear(out);
    array_vector2u8_copy_assign(out, window + UI_WINDOW_BOARD_POS_C);
    if (array_vector2u8_is_empty(out) == 0) {
        return 1;
    }
    return 0;
}

/* Adds a unit's board position to the window's player-position vector at
 * UI_WINDOW_BOARD_POS_C unless that tile is already present: one scratch copy
 * is used for the containment test and a second for the append. Returns 1 when
 * appended, 0 when the position was already there.
 * NOTE (same execution): no byte-identical whole-function twin is known. */
s32 ui_window_push_unit_board_pos(s32 window, M2C_UNK *boardPos) {
    s32 array_vector2u8_contains(s32, M2C_UNK *);
    M2C_UNK array_vector2u8_push(s32, M2C_UNK *);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, M2C_UNK *);
    M2C_UNK queryPos[2];
    M2C_UNK newPos[2];

    copy_byte_board_pos(queryPos, boardPos);
    if (array_vector2u8_contains(window + UI_WINDOW_BOARD_POS_C, queryPos) != 0) {
        return 0;
    }
    copy_byte_board_pos(newPos, boardPos);
    array_vector2u8_push(window + UI_WINDOW_BOARD_POS_C, newPos);
    return 1;
}

/* Tallies units placed on the current floor into three per-category byte counters:
 * category 9 into out_cat9, category 7 into out_cat7 and category 8 into out_cat8.
 * See the SKIRMISH_TALLY_* notes in common.h for the slot-list layout walked here. */
void count_skirmish_units_by_category(void *floor, u8 *out_cat9, u8 *out_cat7, u8 *out_cat8) {
    s32 slot_idx;
    s32 unit_idx;
    u8 quantity;

    *out_cat9 = 0;
    *out_cat7 = 0;
    *out_cat8 = 0;
    for (slot_idx = 0; slot_idx < *(s32 *)((u8 *)floor + FLOOR_SLOT_LIST_COUNT); slot_idx++) {
        void *slot = (*(void ***)((u8 *)floor + FLOOR_SLOT_LIST_ARRAY))[slot_idx];
        s32 elem_idx;

        for (elem_idx = 0; elem_idx < *(s32 *)((u8 *)slot + SLOT_ELEMENT_COUNT); elem_idx++) {
            void *element = (*(void ***)((u8 *)slot + SLOT_ELEMENT_ARRAY))[elem_idx];

            if (element != NULL) {
                u8 *units = (u8 *)element + SLOT_UNIT_LIST_BASE;

                for (unit_idx = 0; unit_idx < *(s32 *)(units + SLOT_UNIT_COUNT); unit_idx++) {
                    void *unit = (*(void ***)(units + SLOT_UNIT_ARRAY))[unit_idx];

                    quantity = *(u8 *)((u8 *)unit + SKIRMISH_UNIT_QUANTITY);
                    if (quantity != 0) {
                        switch (*(u8 *)((u8 *)(*(void **)((u8 *)(*(void **)((u8 *)unit + SKIRMISH_UNIT_INFO_HOLDER)) + SIM_ENT_UNIT_INFO_DETAIL)) + SIM_ENT_UNIT_CATEGORY)) {
                        case SKIRMISH_TALLY_CAT_7:
                            *out_cat7 += quantity;
                            break;
                        case SKIRMISH_TALLY_CAT_8:
                            *out_cat8 += quantity;
                            break;
                        case SKIRMISH_TALLY_CAT_9:
                            *out_cat9 += quantity;
                            break;
                        }
                    }
                }
            }
        }
    }
}

/* Return the current floor's palette/tileset category: compare the floor's name
 * TextBuffer against the "PirateTileset" and "MarsTileset" strings named by the
 * tileset config record, giving FLOOR_CAT_PIRATE / FLOOR_CAT_MARS, else KING.
 * NOTE (same execution): no byte-identical twin exists. */
s32 get_floor_category(s32 floor) {
    void text_load_from_string(TextBuffer *, const u8 *);
    void text_free(TextBuffer *);
    s32 text_equals(s32, TextBuffer *);
    extern u8 data_0214b9d0;
    TextBuffer pirateName;
    TextBuffer marsName;
    s32 isMars;
    s32 isPirate;
    s32 category;

    category = FLOOR_CAT_KING;
    text_load_from_string(&pirateName, *(void **)(&data_0214b9d0 + TILESET_PIRATE_NAME_PTR));
    isPirate = text_equals(floor + FLOOR_NAME_TEXT_OFFSET, &pirateName);
    text_free(&pirateName);
    if (isPirate != 0) {
        category = FLOOR_CAT_PIRATE;
    } else {
        text_load_from_string(&marsName, *(void **)(&data_0214b9d0 + TILESET_MARS_NAME_PTR));
        isMars = text_equals(floor + FLOOR_NAME_TEXT_OFFSET, &marsName);
        text_free(&marsName);
        if (isMars != 0) {
            category = FLOOR_CAT_MARS;
        }
    }
    return category;
}

/* Returns the floor's width in pixels: its terrain width in tiles (u8 at
 * WORLD_TERRAIN_WIDTH) times the WORLD_VIEW_TILE_WIDTH_PX pixel size per tile.
 * NOTE (same execution): floor_get_pixel_height is the matching height/y form
 * (terrain height at +21 times WORLD_VIEW_TILE_HEIGHT_PX), and floor_get_width
 * reads the same WORLD_TERRAIN_WIDTH byte without scaling. */
u16 floor_get_pixel_width(void *floor) {
    return (u16)(WORLD_VIEW_TILE_WIDTH_PX * M2C_FIELD(floor, u8 *, WORLD_TERRAIN_WIDTH));
}

/* Returns the current floor's terrain width in tiles (the u8 at
 * WORLD_TERRAIN_WIDTH).
 * NOTE (same execution): floor_get_height reads the adjacent WORLD_TERRAIN_HEIGHT
 * byte with the same shape, and floor_get_pixel_width is this byte scaled by
 * WORLD_VIEW_TILE_WIDTH_PX. */
u8 floor_get_width(void *floor) {
    return M2C_FIELD(floor, u8 *, WORLD_TERRAIN_WIDTH);
}

/* Returns the floor's height in pixels: its terrain height in tiles (u8 at
 * WORLD_TERRAIN_HEIGHT) times the WORLD_VIEW_TILE_HEIGHT_PX pixel size per tile.
 * NOTE (same execution): floor_get_pixel_width is the matching width/x form,
 * and floor_get_height reads the same WORLD_TERRAIN_HEIGHT byte without scaling. */
u16 floor_get_pixel_height(void *floor) {
    return (u16)(M2C_FIELD(floor, u8 *, WORLD_TERRAIN_HEIGHT) * WORLD_VIEW_TILE_HEIGHT_PX);
}

/* Returns the floor's terrain height in tiles (the u8 at WORLD_TERRAIN_HEIGHT).
 * NOTE (same execution): floor_get_width reads the adjacent WORLD_TERRAIN_WIDTH
 * byte with the same shape, and floor_get_pixel_height is this value scaled by
 * WORLD_VIEW_TILE_HEIGHT_PX. */
u8 floor_get_height(void *floor) {
    return M2C_FIELD(floor, u8 *, WORLD_TERRAIN_HEIGHT);
}

/* Clamps an FxVec2 world position into the current floor's pixel bounds:
 * negative x/y are raised to zero, then each axis is capped at
 * (floor pixel size - 1) << FX_SHIFT. The width/x and height/y clamp passes
 * below are the same execution with different axes. */
void clamp_fx_pos_to_floor(void *floor, void *pos) {
    M2C_UNK fx_copy(void *, s32 *);
    s32 fx_greater(void *, s32 *);
    s32 maxXFx;
    s32 cappedXFx;
    s32 maxYFx;
    s32 cappedYFx;

    if ((s32)M2C_FIELD(pos, s32 *, FX_VEC_X) < 0) {
        M2C_FIELD(pos, s32 *, FX_VEC_X) = 0;
    }
    if ((s32)M2C_FIELD(pos, s32 *, FX_VEC_Y) < 0) {
        M2C_FIELD(pos, s32 *, FX_VEC_Y) = 0;
    }
    maxXFx = (floor_get_pixel_width(floor) - 1) << FX_SHIFT;
    if (fx_greater(pos + FX_VEC_X, &maxXFx) != 0) {
        cappedXFx = (floor_get_pixel_width(floor) - 1) << FX_SHIFT;
        fx_copy(pos + FX_VEC_X, &cappedXFx);
    }
    maxYFx = (floor_get_pixel_height(floor) - 1) << FX_SHIFT;
    if (fx_greater(pos + FX_VEC_Y, &maxYFx) != 0) {
        cappedYFx = (floor_get_pixel_height(floor) - 1) << FX_SHIFT;
        fx_copy(pos + FX_VEC_Y, &cappedYFx);
    }
}

/* Returns the floor's name TextBuffer, stored FLOOR_NAME_TEXT_OFFSET bytes
 * into the floor object. */
TextBuffer *floor_get_name(s32 floor) {
    return (TextBuffer *)(floor + FLOOR_NAME_TEXT_OFFSET);
}

/* True when two board positions on the world (normally the current floor) have
 * the same terrain tile type, as reported by world_get_tile_type_at_pos.
 * NOTE (same execution): no byte-identical twin is known; ui_window_copy_board_positions
 * shares the two-query-and-compare shape but tests a different condition. */
s32 world_tile_types_at_pos_match(s32 world, s32 posA, s32 posB) {
    s32 world_get_tile_type_at_pos(s32, s32);
    s32 tileTypeA;

    tileTypeA = world_get_tile_type_at_pos(world, posA);
    if (tileTypeA == world_get_tile_type_at_pos(world, posB)) {
        return 1;
    }
    return 0;
}

void floor_append_detail_name_text(void *floor, s32 text) {
    void text_append(void *, void *);

    /* Appends text to the floor's detail-name TextBuffer: r0 = floor + 36 and
     * the source argument is already in r1 from the caller, so this is a tail call.
     * NOTE (same execution): floor_get_detail_name computes the same floor + 36
     * address, and resource_detail_widget_clear_slot shares the add-offset-then-tail-call body. */
    text_append((u8 *)floor + FLOOR_DETAIL_NAME_TEXT_OFFSET, (void *)text);
}

/* Returns the floor's detail-name TextBuffer, stored
 * FLOOR_DETAIL_NAME_TEXT_OFFSET bytes into the floor object.
 * NOTE (same execution): floor_append_detail_name_text adds the same
 * FLOOR_DETAIL_NAME_TEXT_OFFSET to the floor before calling text_append. */
TextBuffer *floor_get_detail_name(s32 floor) {
    return (TextBuffer *)(floor + FLOOR_DETAIL_NAME_TEXT_OFFSET);
}

/* Initializes a deserialized user-map event sprite effect: stores the kind byte,
 * builds its tagged board position from the tile coordinates, then caches the
 * owning team ref, sprite value and the two record parameters.
 * NOTE (same execution): reward_menu_effect_init and the other *_effect_init helpers fill
 * in fields and return the object with the same skeleton, but no byte-identical
 * whole-function twin is known. */
void *user_map_event_sprite_init(void *sprite, s32 teamRef, u8 *spriteKind, s32 spriteValue, s32 tileX, s32 tileY, s32 paramA, s32 paramB) {
    M2C_UNK init_byte_board_pos(void *, u8, u8);
    M2C_FIELD(sprite, u8 *, MAP_SPRITE_KIND) = *spriteKind;
    init_byte_board_pos((u8 *)sprite + MAP_SPRITE_BOARD_POS, ((u8 *)&tileX)[0], ((u8 *)&tileY)[0]);
    M2C_FIELD(sprite, s32 *, MAP_SPRITE_TEAM_REF) = teamRef;
    M2C_FIELD(sprite, s32 *, MAP_SPRITE_PARAM_A) = paramA;
    M2C_FIELD(sprite, s32 *, MAP_SPRITE_VALUE) = spriteValue;
    M2C_FIELD(sprite, u8 *, MAP_SPRITE_PARAM_B) = ((u8 *)&paramB)[0];
    return sprite;
}

/* Deserializes one map-event sprite record (8 bytes) from stream: reads its tile
 * position and fields, resolves the named item ref and team state, then allocates
 * and initializes a 28-byte sprite effect. outMaxSprites is forced to 20, the cap
 * later used by space_out_map_event_sprites; failure gates return NULL.
 * SAME EXECUTION (not byte-identical): the stream-read / team-state gate /
 * effect-allocate / initialize skeleton is shared with func_020a5c2c, which reads
 * map-event item records instead of sprites. */
void *user_map_event_sprite_load(void **stream, u8 *outMaxSprites) {
    s32 mission_get_catalog_ref(s32, s32);
    s32 script_info_menu_get_active(void);
    s32 effect_alloc(s32, void *, s32);
    s32 get_other_team_state(u8 *);
    u8 *get_item_team_ref_color(u8);
    void *user_map_event_sprite_init(void *, s32, u8 *, s32, s32, s32, s32, s32);
    extern u8 data_0214ba60;
    ByteValue spriteKind;
    s32 teamRef, spriteValue, tableIndex;
    u8 tileX, tileY, itemRef, paramA, paramB;
    s32 spriteEffect;

    tileX = *(*(u8 **)stream)++;
    tileY = *(*(u8 **)stream)++;
    itemRef = *(*(u8 **)stream)++;
    spriteValue = *(*(u8 **)stream)++;
    tableIndex = *(*(u8 **)stream)++;
    *outMaxSprites = *(*(u8 **)stream)++;
    paramA = *(*(u8 **)stream)++;
    paramB = *(*(u8 **)stream)++;
    *outMaxSprites = 20;
    spriteKind = *(ByteValue *)get_item_team_ref_color(itemRef);
    if (get_other_team_state((u8 *)&spriteKind)) {
        teamRef = mission_get_catalog_ref(script_info_menu_get_active(), tableIndex);
        if (teamRef) {
            spriteEffect = effect_alloc(28, &data_0214ba60, 69);
            if (spriteEffect)
                return user_map_event_sprite_init((void *)spriteEffect, teamRef, (u8 *)&spriteKind, spriteValue, tileX, tileY, paramA, paramB);
            return (void *)spriteEffect;
        }
    }
    return 0;
}

/* Compute the u16 position value for a unit shown on the map UI: unless the unit's
 * item-ref list already contains it or the query state selects a different unit, build
 * a "construct multiple" command for it, register that command and take its +16
 * value; all other paths leave the default from get_current_query_ref() in place.
 * NOTE (same execution): func_020a5e2c and func_020a5d50 run the same
 * default/validate/build-command/take-+16 skeleton for their own command types. */
void func_020a46a8(u16 *outValue, void *unit) {
    void *construct_multiple_command_effect_create(s32, void *, s32, void *, s32, void *, s32, s32);
    s32 sim_team_get_id(s32);
    u16 *get_current_query_ref(void);
    s32 get_other_team_state(u8 *);
    void *get_query_state(void);
    s32 collection_contains_item(s32, void *, s32);
    void query_enqueue_pending_effect(void);
    extern s32 g_collection_manager;
    u16 value;
    s32 team;
    s32 teamState;
    s32 useCommand;
    s32 queryId;
    s32 unitKey;
    void *command;

    value = *get_current_query_ref();
    teamState = get_other_team_state(unit);
    team = teamState;
    if (teamState) {
        useCommand = 1;
        if ((M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, 12), void **, 8), u8 *, 107) != 0) &&
            (collection_contains_item(g_collection_manager, *(void *volatile *)((u8 *)unit + 12), 0) != 0))
            useCommand = 0;
        if (((M2C_FIELD(get_query_state(), u8 *, QUERY_STATE_ACTIVE) == 0) ||
             (queryId = M2C_FIELD(get_query_state(), s32 *, QUERY_STATE_ID), (unitKey = sim_team_get_id(team), unitKey != queryId))) &&
            (M2C_FIELD(get_query_state(), u8 *, QUERY_STATE_ACTIVE) != 0))
            useCommand = 0;
        if (useCommand) {
            command = construct_multiple_command_effect_create(sim_team_get_id(team), unit, M2C_FIELD(unit, s32 *, 20), M2C_FIELD(unit, void **, 12),
                                    M2C_FIELD(unit, s32 *, 16), (u8 *)unit + 4, 0, (s32)M2C_FIELD(unit, u8 *, 24));
            query_enqueue_pending_effect();
            value = M2C_FIELD(command, u16 *, 16);
        }
    }
    *outValue = *(volatile u16 *)&value;
}

/* Initialise a freshly allocated MARK effect: install a tagged ByteBoardPos copied
 * from `boardPos` (copy_byte_board_pos takes `effect` and `boardPos` implicitly as
 * its two arguments), store the stream's enabled byte at +8, and set up the effect's
 * pair vector at +12 with shrinking enabled. Returns the same effect object.
 * NOTE (same execution): no byte-identical whole-function twin is known;
 * world_mark_effect_from_stream is the only caller and feeds it a ByteBoardPos
 * built from the MARK block's x/y bytes, while the tucked-in pair_vec_init call
 * shares its grow-array setup with the other pair-vector initialisers. */
void *world_mark_effect_init(void *effect, M2C_UNK boardPos, s8 enabled) {
    M2C_UNK pair_vec_init(s32, M2C_UNK);
    M2C_UNK copy_byte_board_pos();
    copy_byte_board_pos();
    M2C_FIELD(effect, s8 *, WORLD_MARK_EFFECT_FLAG) = enabled;
    pair_vec_init((s32)effect + WORLD_MARK_EFFECT_PAIRS, 1);
    return effect;
}

s32 world_mark_effect_slot_00(s32 effect) {
    M2C_UNK array_entity_ref_slot_00(s32);
    /* Slot-00 destructor of a MARK effect: release the embedded entity-ref pair
     * vector at WORLD_MARK_EFFECT_PAIRS and hand the effect pointer back to the
     * caller (ui_window_destroy frees it next). NOTE (same execution): this
     * free-one-member-and-return-self slot wrapper has the same shape as
     * dialog_panel_desc_slot_00 and overlay_free_text24, while the
     * entity-ref list teardown itself is shared with every other pair_vec slot 00. */
    array_entity_ref_slot_00(effect + WORLD_MARK_EFFECT_PAIRS);
    return effect;
}

s32 world_mark_effect_from_stream(u8 **stream) {
    void *world_mark_effect_init(void *, s32, signed char);
    s32 init_byte_board_pos(void *, u8, u8);
    s32 effect_alloc(s32, void *, s32);
    extern M2C_UNK g_world_mark_alloc_tag;
    M2C_UNK boardPos[2];
    u8 x, y, enabled;
    s32 markEffect;
    signed char enabledFlag;

    /* Reads one [u8 x][u8 y][u8 enabled] MARK-block entry from `stream`, allocates
     * a 36-byte mark effect and initialises its board position and enabled flag
     * through world_mark_effect_init. NOTE (same execution): no byte-identical twin
     * is known, but the enclosing chunk loop shares world_load_event_chunk's
     * grow-and-append skeleton with MARK offsets and tags. */
    x = *(*stream)++;
    y = *(*stream)++;
    enabled = *(*stream)++;
    markEffect = effect_alloc(WORLD_MARK_EFFECT_SIZE, &g_world_mark_alloc_tag, WORLD_MARK_EFFECT_TAG);
    if (markEffect != 0) {
        init_byte_board_pos(boardPos, x, y);
        enabledFlag = 1;
        if (enabled == 0)
            enabledFlag = 0;
        markEffect = (s32)world_mark_effect_init((void *)markEffect, (s32)boardPos, enabledFlag);
    }
    return markEffect;
}

/* Returns a slot element's tagged board position. In this build the element's
 * board-position record starts at its base, so the element pointer is returned
 * unchanged. NOTE (same execution): slot_element_get_pos_list returns the
 * element's +12 pos list with the same pass-through shape. */
void *slot_element_get_board_pos(void *element) {
    return element;
}

/* Returns a slot element's embedded list of 2-byte unit refs: the pair_vec
 * based at SLOT_ELEMENT_UNIT_REFS. NOTE (same execution): slot_element_copy_pos_list
 * and slot_element_set_unit_ref compute the same +12 vector address. */
void *slot_element_get_pos_list(void *slotElement) {
    return (u8 *)slotElement + SLOT_ELEMENT_UNIT_REFS;
}

/* Copies a slot element's embedded unit-ref list (the pair_vec of 2-byte refs at
 * SLOT_ELEMENT_UNIT_REFS) into outVec.
 * NOTE (same execution): build_item_group_list is the byte-identical twin; it copies
 * a grow-array of item pointers through array_s32_copy_assign instead. */
void slot_element_copy_pos_list(s32 slotElement, M2C_UNK outVec) {
    M2C_UNK pair_vec_copy_assign(M2C_UNK, s32);
    pair_vec_copy_assign(outVec, slotElement + SLOT_ELEMENT_UNIT_REFS);
}

/* Store a 2-byte unit ref in a slot element's embedded unit-ref pair_vec:
 * overwrite the entry that refers to the current unit (get_current_ref) when one
 * exists, otherwise append the ref with pair_vec_push.
 * NOTE (same execution): computing the element's +12 vector address is shared
 * with slot_element_get_pos_list and slot_element_copy_pos_list; no byte-identical whole twin. */
void func_020a47e0(void *slotElement, void *unitRef) {
    s32 get_current_ref(void);
    s32 same_unit_ref(s32, s32);
    void pair_vec_push(void *, PositionPair);
    register void *element = slotElement;
    register s32 i;
    register s32 refs;
    for (i = 0; i < M2C_FIELD(element, s32 *, SLOT_ELEMENT_UNIT_REFS_COUNT); i++) {
        refs = M2C_FIELD(element, s32 *, SLOT_ELEMENT_UNIT_REFS_DATA);
        if (same_unit_ref(refs + i * 2, get_current_ref()) != 0) {
            u8 *p = M2C_FIELD(element, u8 **, SLOT_ELEMENT_UNIT_REFS_DATA) + i * 2;
            p[0] = ((u8 *)unitRef)[0];
            p[1] = ((u8 *)unitRef)[1];
            return;
        }
    }
    pair_vec_push((u8 *)element + SLOT_ELEMENT_UNIT_REFS, *(PositionPair *)unitRef);
}

/* Initialise a user-map event-data object: install the vtable, clear the three
 * text handles, construct every graphic/position/command list and the two spawn
 * tiles, then register the menu callbacks that dispatch the object's events. */
void *user_map_event_data_init(void *arg0, s8 eventId) {
    s32 GetTextBuffer();
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    s32 register_event_listener(M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    M2C_UNK array_command_ref_init(void *, M2C_UNK);
    M2C_UNK array_vector2u8_init(void *, M2C_UNK);
    M2C_UNK gfx_list_init(void *, M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK vector2u8_init(void *);
    extern M2C_UNK g_user_map_event_data_vtable;
    extern M2C_UNK data_0214baa4;
    extern M2C_UNK user_map_event_callback;
    UserMapEventData *eventData = arg0;
    eventData->vtable = &g_user_map_event_data_vtable;
    eventData->lists[0] = 0;
    eventData->lists[1] = 0;
    eventData->lists[2] = 0;
    gfx_list_init(eventData->gfxLists[0], &data_0214baa4, 43, 1);
    gfx_list_init(eventData->gfxLists[1], &data_0214baa4, 44, 1);
    gfx_list_init(eventData->gfxLists[2], &data_0214baa4, 45, 1);
    array_vector2u8_init(eventData->posArrays[0], 1);
    array_vector2u8_init(eventData->posArrays[1], 1);
    vector2u8_init(eventData->extraPosA);
    vector2u8_init(eventData->extraPosB);
    eventData->eventId = eventId;
    array_command_ref_init(eventData->commandArrays[0], 1);
    array_command_ref_init(eventData->commandArrays[1], 1);
    array_command_ref_init(eventData->commandArrays[2], 1);
    array_command_ref_init(eventData->commandArrays[3], 1);
    gfx_list_init(eventData->gfxListExtra, &data_0214baa4, 46, 1);
    eventData->clearFlag = 0;
    eventData->lists[0] = register_event_listener(56, &user_map_event_callback, arg0, &data_0214baa4, 56);
    eventData->lists[1] = create_menu_entry(GetTextBuffer(), 33, &user_map_event_callback, arg0, &data_0214baa4, 65);
    eventData->lists[2] = create_menu_entry(GetTextBuffer(), 15, &user_map_event_callback, arg0, &data_0214baa4, 74);
    return arg0;
}

void *user_map_on_event_data_slot_00(void *arg0) {
    M2C_UNK ref_handle_mark_release(void *);
    void user_map_event_release_cached_ref(void *);
    void *array_s32_erase_at(void *, s32);
    void user_map_event_extra_gfx_item_release(void);
    void effect_free(void *);
    M2C_UNK ptr_array_slot_00(void *);
    void array_command_ref_slot_00(void *);
    void array_vector2u8_slot_00(void *);
    extern M2C_UNK g_user_map_event_data_vtable;
    UserMapEventData *eventData = arg0;
    void *freedItem;

    /* Release a user-map event-data object's text refs and the elements and backing
       stores of every graphic/position/command list, leaving the object reusable.
       Vtable slot 1 (user_map_on_event_data_slot_01) runs the same cleanup but also
       frees the object. NOTE (same execution): byte-for-byte identical to that
       sibling apart from the trailing effect_free. */
    eventData->vtable = &g_user_map_event_data_vtable;
    if (eventData->lists[1] != 0) {
        ref_handle_mark_release(&eventData->lists[1]);
        eventData->lists[1] = 0;
    }
    if (eventData->lists[2] != 0) {
        ref_handle_mark_release(&eventData->lists[2]);
        eventData->lists[2] = 0;
    }
    user_map_event_release_cached_ref(eventData);
    while (M2C_FIELD(eventData, volatile s32 *, 292 + USER_MAP_LIST_COUNT) != 0) {
        freedItem = array_s32_erase_at(&eventData->gfxListExtra, M2C_FIELD(eventData, volatile s32 *, 292 + USER_MAP_LIST_COUNT) - 1);
        if (freedItem != 0) {
            user_map_event_extra_gfx_item_release();
            effect_free(freedItem);
        }
    }
    while (M2C_FIELD(eventData, volatile s32 *, 16 + USER_MAP_LIST_COUNT) != 0) {
        freedItem = array_s32_erase_at(&eventData->gfxLists[0], M2C_FIELD(eventData, volatile s32 *, 16 + USER_MAP_LIST_COUNT) - 1);
        if (freedItem != 0)
            effect_free(freedItem);
    }
    while (M2C_FIELD(eventData, volatile s32 *, 52 + USER_MAP_LIST_COUNT) != 0) {
        freedItem = array_s32_erase_at(&eventData->gfxLists[1], M2C_FIELD(eventData, volatile s32 *, 52 + USER_MAP_LIST_COUNT) - 1);
        if (freedItem != 0)
            effect_free(freedItem);
    }
    while (M2C_FIELD(eventData, volatile s32 *, 88 + USER_MAP_LIST_COUNT) != 0) {
        freedItem = array_s32_erase_at(&eventData->gfxLists[2], M2C_FIELD(eventData, volatile s32 *, 88 + USER_MAP_LIST_COUNT) - 1);
        if (freedItem != 0)
            effect_free(freedItem);
    }
    ptr_array_slot_00(&eventData->gfxListExtra);
    array_command_ref_slot_00(&eventData->commandArrays[3]);
    array_command_ref_slot_00(&eventData->commandArrays[2]);
    array_command_ref_slot_00(&eventData->commandArrays[1]);
    array_command_ref_slot_00(&eventData->commandArrays[0]);
    array_vector2u8_slot_00(&eventData->posArrays[1]);
    array_vector2u8_slot_00(&eventData->posArrays[0]);
    ptr_array_slot_00(&eventData->gfxLists[2]);
    ptr_array_slot_00(&eventData->gfxLists[1]);
    ptr_array_slot_00(&eventData->gfxLists[0]);
    return eventData;
}

/* Destroys a user-map event-data object (vtable slot 1): drops its three text refs,
 * frees the elements and backing stores of every graphic/position/command list, then
 * frees the object itself.  Vtable slot 0 (user_map_on_event_data_slot_00) runs the
 * same cleanup but omits the final effect_free, leaving the object reusable.
 * NOTE (same execution): that slot-00 sibling is byte-for-byte identical apart from
 * the trailing effect_free. */
void *user_map_on_event_data_slot_01(void *arg0) {
    M2C_UNK ref_handle_mark_release(void *);
    void user_map_event_release_cached_ref(void *);
    void *array_s32_erase_at(void *, s32);
    void user_map_event_extra_gfx_item_release(void);
    void effect_free(void *);
    M2C_UNK ptr_array_slot_00(void *);
    void array_command_ref_slot_00(void *);
    void array_vector2u8_slot_00(void *);
    extern M2C_UNK g_user_map_event_data_vtable;
    UserMapEventData *eventData = arg0;
    void *freedItem;

    eventData->vtable = &g_user_map_event_data_vtable;
    if (eventData->lists[1] != 0) {
        ref_handle_mark_release(&eventData->lists[1]);
        eventData->lists[1] = 0;
    }
    if (eventData->lists[2] != 0) {
        ref_handle_mark_release(&eventData->lists[2]);
        eventData->lists[2] = 0;
    }
    user_map_event_release_cached_ref(eventData);
    while (M2C_FIELD(eventData, volatile s32 *, 292 + USER_MAP_LIST_COUNT) != 0) {
        freedItem = array_s32_erase_at(&eventData->gfxListExtra, M2C_FIELD(eventData, volatile s32 *, 292 + USER_MAP_LIST_COUNT) - 1);
        if (freedItem != 0) {
            user_map_event_extra_gfx_item_release();
            effect_free(freedItem);
        }
    }
    while (M2C_FIELD(eventData, volatile s32 *, 16 + USER_MAP_LIST_COUNT) != 0) {
        freedItem = array_s32_erase_at(&eventData->gfxLists[0], M2C_FIELD(eventData, volatile s32 *, 16 + USER_MAP_LIST_COUNT) - 1);
        if (freedItem != 0)
            effect_free(freedItem);
    }
    while (M2C_FIELD(eventData, volatile s32 *, 52 + USER_MAP_LIST_COUNT) != 0) {
        freedItem = array_s32_erase_at(&eventData->gfxLists[1], M2C_FIELD(eventData, volatile s32 *, 52 + USER_MAP_LIST_COUNT) - 1);
        if (freedItem != 0)
            effect_free(freedItem);
    }
    while (M2C_FIELD(eventData, volatile s32 *, 88 + USER_MAP_LIST_COUNT) != 0) {
        freedItem = array_s32_erase_at(&eventData->gfxLists[2], M2C_FIELD(eventData, volatile s32 *, 88 + USER_MAP_LIST_COUNT) - 1);
        if (freedItem != 0)
            effect_free(freedItem);
    }
    ptr_array_slot_00(&eventData->gfxListExtra);
    array_command_ref_slot_00(&eventData->commandArrays[3]);
    array_command_ref_slot_00(&eventData->commandArrays[2]);
    array_command_ref_slot_00(&eventData->commandArrays[1]);
    array_command_ref_slot_00(&eventData->commandArrays[0]);
    array_vector2u8_slot_00(&eventData->posArrays[1]);
    array_vector2u8_slot_00(&eventData->posArrays[0]);
    ptr_array_slot_00(&eventData->gfxLists[2]);
    ptr_array_slot_00(&eventData->gfxLists[1]);
    ptr_array_slot_00(&eventData->gfxLists[0]);
    effect_free(eventData);
    return eventData;
}

void user_map_event_data_append_board_pos_b(M2C_UNK, M2C_UNK);
void user_map_event_data_append_item_category_mark(s32);
void *func_020a5c2c(u8 **);
void user_map_event_data_append_board_pos_effect(s32);
void *map_event_board_pos_effect_from_stream(u8 **);
M2C_UNK gfx_list_init(void *, M2C_UNK *, s32, s32);
void space_out_map_event_sprites(void *, s32);
void user_map_event_append_sprite_effect(s32);
/* Deserialize one user-map event from a byte stream into a freshly allocated event-data
 * object: read its tile positions, optional extra coordinates, item effects, sprite entries
 * and commands, then space out crowded entries before returning it.  No other function
 * shares this exact execution. */
s32 user_map_event_data_load(void *eventId, u8 **stream) {
    extern M2C_UNK data_0214baa4;
    u8 scratch[48];
    register s32 count;
    s32 i, eventData, item;
    u8 *byte;
    u8 x, y;
    eventData = effect_alloc(332, &data_0214baa4, 124);
    if (eventData)
        eventData = (s32)((void *(*)(void *, s32))user_map_event_data_init)((void *)eventData, (s32)eventId);
    byte = *stream;
    *stream = byte + 1;
    count = *byte;
    i = 0;
    if (count <= 0) {
    } else
        do {
            byte = *stream;
            *stream = byte + 1;
            x = *byte;
            byte = *stream;
            *stream = byte + 1;
            y = *byte;
            init_byte_board_pos(&scratch[4], x, y);
            user_map_event_data_append_board_pos_b(eventData, (M2C_UNK *)&scratch[4]);
            ++i;
        } while (i < count);
    byte = *stream;
    *stream = byte + 1;
    count = *byte;
    if (*byte != 0)
        ((UserMapEventData *)eventData)->extraEnabled = 1;
    else
        ((UserMapEventData *)eventData)->extraEnabled = 0;
    if (((UserMapEventData *)eventData)->extraEnabled != 0) {
        byte = *stream;
        *stream = byte + 1;
        ((UserMapEventData *)eventData)->extraPosA[4] = *byte;
        byte = *stream;
        *stream = byte + 1;
        ((UserMapEventData *)eventData)->extraPosA[5] = *byte;
        byte = *stream;
        *stream = byte + 1;
        ((UserMapEventData *)eventData)->extraPosB[4] = *byte;
        byte = *stream;
        *stream = byte + 1;
        ((UserMapEventData *)eventData)->extraPosB[5] = *byte;
    }
    byte = *stream;
    *stream = byte + 1;
    count = *byte;
    i = 0;
    if (count <= 0) {
    } else
        do {
            item = (s32)func_020a5c2c(stream);
            if (item)
                ((void (*)(s32, s32))user_map_event_data_append_item_category_mark)(eventData, item);
            ++i;
        } while (i < count);
    byte = *stream;
    *stream = byte + 1;
    count = *byte;
    scratch[0] = 255;
    gfx_list_init(&scratch[12], &data_0214baa4, 159, 1);
    i = 0;
    if (count <= 0) {
    } else
        do {
            item = (s32)user_map_event_sprite_load((void **)stream, &scratch[0]);
            if (item)
                ((void (*)(s32, s32))array_s32_push)((s32)&scratch[12], item);
            ++i;
        } while (i < count);
    space_out_map_event_sprites(&scratch[12], scratch[0]);
    while (*(volatile s32 *)&scratch[20] != 0) {
        ((void (*)(s32, s32))user_map_event_append_sprite_effect)(eventData, (s32)array_s32_erase_at(&scratch[12], *(volatile s32 *)&scratch[20] - 1));
    }
    byte = *stream;
    *stream = byte + 1;
    count = *byte;
    i = 0;
    if (count <= 0) {
    } else
        do {
            ((void (*)(s32, s32))user_map_event_data_append_board_pos_effect)(eventData, (s32)map_event_board_pos_effect_from_stream(stream));
            ++i;
        } while (i < count);
    ptr_array_slot_00(&scratch[12]);
    return eventData;
}

/* Randomly trims a map-sprite gfx list down to at most maxSprites entries, retrying
 * until every pair of survivors is at least MAP_SPRITE_MIN_SPACING tiles apart, then
 * writes the survivors back and frees the discarded sprite effects.
 * No other matched function shares this execution. */
void space_out_map_event_sprites(void *sprites, s32 maxSprites) {
    M2C_UNK gfx_list_init(void *list, M2C_UNK *allocator, M2C_UNK kind, M2C_UNK autoShrink);
    void gfx_list_clear(void *list);
    void gfx_list_copy_assign(void *dst, void *src);
    s32 rng_get_context(void);
    s32 rng_next_scaled_with_busy_flag(s32 ctx, void *allocator, s32 kind, s32 limit);
    void *array_s32_erase_at(void *list, s32 index);
    M2C_UNK array_s32_push(s32 value);
    s32 abs_i32(s32 value);
    void effect_free(void *effect);
    M2C_UNK ptr_array_slot_00(void *list);
    extern M2C_UNK data_0214baa4;
    u8 kept[36];
    u8 dropped[36];
    s32 attempts;
    void *sprite;
    void *other;
    s32 spaced, i;
    s32 j;
    void **cursor;
    void **items;
    s32 count;
    gfx_list_init(kept, &data_0214baa4, 196, 1);
    gfx_list_init(dropped, &data_0214baa4, 197, 1);
    attempts = 4;
    --attempts;
    do {
        gfx_list_clear(kept);
        gfx_list_copy_assign(kept, sprites);
        gfx_list_clear(dropped);
        count = *(s32 *)(kept + 8);
        while (count > maxSprites) {
            ((void (*)(void *, void *))array_s32_push)(dropped,
                                                      array_s32_erase_at(kept, rng_next_scaled_with_busy_flag(rng_get_context(), &data_0214baa4, 211, count)));
            count = *(s32 *)(kept + 8);
        }
        spaced = 1;
        i = 0;
        if (count > 0) {
            items = *(void ***)(kept + 4);
            cursor = items;
            do {
                j = 0;
                sprite = *cursor;
                if (count > 0) {
                    do {
                        other = items[j];
                        if ((u16)(abs_i32((s32) * (u8 *)((u8 *)sprite + MAP_SPRITE_X) - (s32) * (u8 *)((u8 *)other + MAP_SPRITE_X)) +
                                  abs_i32((s32) * (u8 *)((u8 *)sprite + MAP_SPRITE_Y) - (s32) * (u8 *)((u8 *)other + MAP_SPRITE_Y))) < MAP_SPRITE_MIN_SPACING) {
                            spaced = 0;
                            break;
                        }
                        ++j;
                    } while (j < count);
                }
                if (!spaced)
                    break;
                ++cursor;
                ++i;
            } while (i < count);
        }
        if (spaced)
            attempts = 0;
    } while (attempts-- != 0);
    gfx_list_clear(sprites);
    i = 0;
    if (*(s32 *)(kept + 8) > 0) {
        j = i;
        do {
            ((void (*)(void *, void *))array_s32_push)(sprites, *(void **)(*(s32 *)(kept + 4) + j));
            ++i;
            j += 4;
        } while (i < *(s32 *)(kept + 8));
    }
    i = 0;
    if (*(s32 *)(dropped + 8) > 0) {
        j = i;
        do {
            void *item = *(void **)(*(s32 *)(dropped + 4) + j);
            if (item)
                effect_free(item);
            ++i;
            j += 4;
        } while (i < *(s32 *)(dropped + 8));
    }
    ptr_array_slot_00(dropped);
    ptr_array_slot_00(kept);
}

#pragma cplusplus on
extern "C" void field_scene_set_cursor_rect(void *, void *, void *);
extern "C" void func_020a5e2c(PositionValue *, void *);
extern "C" void func_020a5d50(PositionValue *);
extern "C" void func_020a46a8(u16 *, void *);
extern "C" void array_u16_push_back(void *, PositionValue);
extern "C" s32 func_0204c6e4(s32, void *, s32);
extern "C" void *func_020a2504(void *, void *, void **);
extern "C" M2C_UNK array_s32_push(s32);
extern "C" u16 *get_current_query_ref(void);
extern "C" void user_map_event_apply(u8 *);
// Same execution as the original: iterates the three work queues (position values,
// item events and value comparisons), updating the shared PositionWork slots and
// dispatching the item/animation callbacks. The kept C is byte-identical in control
// flow, calls and stack layout; only a compiler register-allocation choice differs.
void user_map_event_apply(u8 *p) {
    void field_scene_set_cursor_rect(void *, void *, void *);
    void func_020a5e2c(PositionValue *, void *);
    void func_020a5d50(PositionValue *);
    void func_020a46a8(u16 *, void *);
    void array_u16_push_back(void *, PositionValue);
    s32 func_0204c6e4(s32, void *, s32);
    void *func_020a2504(void *, void *, void **);
    M2C_UNK func_020eeeb0(s32);
    u16 *get_current_query_ref(void);
    extern void *data_02152034[];
    extern M2C_UNK data_0214baa4;
    PositionWork work;
    s32 i;
    void *obj;
    if (p[172]) field_scene_set_cursor_rect(data_02152034[0], p+176, p+184);
    for (i=0; i<*(s32 *)(p+96); i++) {
        func_020a5e2c(&work.values[2], (*(void ***)(p+92))[i]);
        work.values[5]=work.values[2];
        array_u16_push_back(p+244, work.values[5]);
        array_u16_push_back(p+220, work.values[5]);
    }
    for (i=0; i<*(s32 *)(p+24); i++) {
        void **list = *(void ***)(p+20);
        work.item=list[i];
        if (*(u16 *)((u8 *)work.item+20)>1) {
            obj=(void *)func_0204c6e4(16, &data_0214baa4, 301);
            if (obj) obj=func_020a2504(obj,p,&work.item);
            ((void (*)(void *, void *))func_020eeeb0)(p+292,obj);
        } else {
            func_020a5d50(&work.values[1]);
            work.values[4]=work.values[1];
            array_u16_push_back(p+244,work.values[4]);
            array_u16_push_back(p+220,work.values[4]);
            if (*(s32 *)(p+156)>=2) array_u16_push_back(p+196,work.values[4]);
        }
    }
    for (i=0; i<*(s32 *)(p+60); i++) {
        func_020a46a8((u16 *)&work.values[0], (*(void ***)(p+56))[i]);
        work.values[3]=work.values[0];
        if (*(u16 *)&work.values[3] != *get_current_query_ref()) {
            array_u16_push_back(p+244,work.values[3]);
            array_u16_push_back(p+220,work.values[3]);
        }
    }
}
#pragma cplusplus off
/* Copy a tagged ByteBoardPos into a stack temporary and append it to a
 * UserMapEventData's second board-position vector (vector B at
 * USER_MAP_POS_ARRAY_B). user_map_event_data_load calls this for every tile
 * position it reads from the byte stream. NOTE (same execution):
 * item_value_script_append_board_pos runs the same copy_byte_board_pos +
 * array_vector2u8_push pair against vector A at USER_MAP_POS_ARRAY_A. */
void user_map_event_data_append_board_pos_b(M2C_UNK eventData, M2C_UNK boardPos) {
    M2C_UNK copy_byte_board_pos(M2C_UNK *, M2C_UNK *);
    M2C_UNK array_vector2u8_push(s32, M2C_UNK *);
    ByteBoardPos posCopy;

    /* Copy the deserialized board position into a temporary and append it to the
     * event data's second position vector (USER_MAP_POS_ARRAY_B). NOTE (same
     * execution): item_value_script_append_board_pos runs the same
     * copy_byte_board_pos + array_vector2u8_push pair on the first vector. */
    copy_byte_board_pos((M2C_UNK *)&posCopy, (M2C_UNK *)boardPos);
    array_vector2u8_push(eventData + USER_MAP_POS_ARRAY_B, (M2C_UNK *)&posCopy);
}

/* Append a deserialized item-category mark effect (the pointer passed in the
 * second argument, which passes through untouched) to a UserMapEventData's first
 * graphic list, gfxLists[0] (kind 43).  NOTE (same execution): user_map_event_append_sprite_effect and
 * user_map_event_data_append_board_pos_effect append to gfxLists[1]/gfxLists[2] with the same add-offset tail
 * call, and resource_detail_widget_clear_slot wraps its clear routine the same
 * way. */
void user_map_event_data_append_item_category_mark(s32 eventData) {
    M2C_UNK array_s32_push(s32);
    array_s32_push(eventData + USER_MAP_GFX_LIST_0);
}

/* Append a map-sprite effect to the user-map event's second graphic list (the
 * kind-44 gfx list at USER_MAP_GFX_LIST_B). NOTE (same execution):
 * func_020a4fdc (gfx list A at USER_MAP_GFX_LIST_A) and func_020a4ff4 (gfx list C
 * at USER_MAP_GFX_LIST_C) are the same array_s32_push with a different offset. */
void user_map_event_append_sprite_effect(s32 eventData) {
    array_s32_push(eventData + USER_MAP_GFX_LIST_B);
}

/* Append a deserialized board-position effect to the event data's third graphic
 * list (gfxLists[2], at USER_MAP_GFX_LIST_BOARD_POS_EFFECTS). Called once per
 * effect entry read from a user-map event byte stream.
 * NOTE (same execution): user_map_event_data_append_item_category_mark and user_map_event_append_sprite_effect do the same append to
 * gfxLists[0] and gfxLists[1]; only the list offset differs. */
void user_map_event_data_append_board_pos_effect(s32 eventData) {
    array_s32_push(eventData + USER_MAP_GFX_LIST_BOARD_POS_EFFECTS);
}

void user_map_event_callback(void *eventData, void *event) {
    void user_map_event_menu_cleanup(M2C_UNK, void *);
    void user_map_event_collect_item_script_positions();
    M2C_UNK user_map_event_56();
    s32 eventKind;

    /* Routes a user-map event by the kind word at MENU_EVT_KIND_OFFSET: kind 56
     * refreshes the byte board, 33 marks the matching item scripts finished,
     * and 15 releases the data's cached ref when the event carries no query.
     * NOTE (same execution): this kind-at-+12 dispatch shape is shared with
     * user_map_trigger_event_callback and sim_team_event_dispatch, and the
     * kind-15 wrapper is byte-identical with
     * world_view_top_screen_cleanup_handler / world_view_screen_cleanup_handler. */
    eventKind = M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET);
    switch (eventKind) {
    case USER_MAP_EVT_BOARD_REFRESH:
        user_map_event_56();
        return;
    case USER_MAP_EVT_COLLECT_SCRIPTS:
        user_map_event_collect_item_script_positions();
        return;
    case USER_MAP_EVT_RELEASE_REF:
        user_map_event_menu_cleanup(eventData, event);
        return;
    }
}

void user_map_event_release_cached_ref(void *eventData) {
    M2C_UNK ref_handle_mark_release(void *);

    /* Release the user-map event data's cached ref held in lists[0] and clear the
     * slot, doing nothing when it is already empty. NOTE (same execution): the
     * lists[1]/lists[2] teardown in user_map_on_event_data_slot_00/01 uses this
     * same nonzero-check, mark-release-and-clear idiom on the neighbouring slots. */
    if (M2C_FIELD(eventData, s32 *, USER_MAP_CACHED_REF) != 0) {
        ref_handle_mark_release(eventData + USER_MAP_CACHED_REF);
        M2C_FIELD(eventData, s32 *, USER_MAP_CACHED_REF) = 0;
    }
}

#pragma thumb on
void user_map_event_menu_cleanup(M2C_UNK eventData, void *event) {

    /* Releases the event data's cached ref when the kind-15 menu close event carries
     * no queried entity. NOTE (same execution): byte-identical with
     * world_view_top_screen_cleanup_handler, world_view_selection_cleanup_handler and
     * world_view_screen_cleanup_handler -- only the release callee differs. */
    if (M2C_FIELD(event, s32 *, USER_MAP_EVT_QUERY_POS) == 0) {
        user_map_event_release_cached_ref(eventData);
    }
}

/* Walks the event data's deferred item-value script list and, for every script whose
 * tile matches a slot element on the current floor, marks that script finished and
 * appends its board position to the first position vector.
 * NOTE (same execution): user_map_event_mark_item_scripts_at_board_pos walks this same script array with the same
 * loop shape, but tests each script's board pos against a supplied position
 * instead of the current floor's slot elements. */
void user_map_event_collect_item_script_positions(UserMapEventData *eventData, void *event) {
    M2C_UNK item_value_script_copy_item_board_pos(M2C_UNK *, s32);
    M2C_UNK item_value_script_mark_finished(s32);
    s32 item_script_board_pos_matches_floor_slot(s32, s32);
    M2C_UNK array_vector2u8_push(s32, M2C_UNK *);
    M2C_UNK boardPos[2];
    s32 posVector, floorSlotRef, index, byteOffset, script;
    index = 0;
    floorSlotRef = M2C_FIELD(event, u8 *, 24);
    if (M2C_FIELD(eventData, s32 *, USER_MAP_SCRIPT_LIST_COUNT) > 0) {
        posVector = (s32)eventData;
        byteOffset = 0;
        do {
            script = *(s32 *)(M2C_FIELD(eventData, s32 *, USER_MAP_SCRIPT_LIST_ARRAY) + byteOffset);
            if (item_script_board_pos_matches_floor_slot(script, floorSlotRef) != 0) {
                item_value_script_mark_finished(script);
                item_value_script_copy_item_board_pos(boardPos, script);
                array_vector2u8_push(posVector + USER_MAP_POS_ARRAY_A, boardPos);
            }
            index++;
            byteOffset += 4;
        } while (index < M2C_FIELD(eventData, s32 *, USER_MAP_SCRIPT_LIST_COUNT));
    }
}

/* Walks the event data's deferred item-value script list and marks as finished
 * every script whose board position matches the supplied position.
 * NOTE (same execution): user_map_event_collect_item_script_positions walks this
 * same script array with the same loop shape, but tests each script's board pos
 * against the current floor's slot elements instead of a supplied position. */
void user_map_event_mark_item_scripts_at_board_pos(void *eventData, M2C_UNK *boardPos) {
    M2C_UNK item_script_board_pos_matches_pos(s32, M2C_UNK *);
    M2C_UNK item_value_script_mark_finished(s32);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, M2C_UNK *);
    M2C_UNK posCopy[2];
    s32 index;
    s32 byteOffset;
    s32 script;
    s32 scriptCount;

    scriptCount = M2C_FIELD(eventData, s32 *, USER_MAP_SCRIPT_LIST_COUNT);
    index = 0;
    if (scriptCount > 0) {
        byteOffset = 0;
        do {
            script = *(s32 *)(M2C_FIELD(eventData, s32 *, USER_MAP_SCRIPT_LIST_ARRAY) + byteOffset);
            copy_byte_board_pos(posCopy, boardPos);
            if (item_script_board_pos_matches_pos(script, posCopy) != 0)
                item_value_script_mark_finished(script);
            index++;
            byteOffset += 4;
        } while (index < M2C_FIELD(eventData, s32 *, USER_MAP_SCRIPT_LIST_COUNT));
    }
}

/* Mark finished every deferred item-value script whose board position is one of
 * the user-map event data's collected positions. NOTE (same execution): the
 * per-position copy-and-mark body is the same as
 * user_map_event_mark_item_scripts_at_board_pos, which tests a single supplied
 * position instead of walking the position vector. */
void user_map_event_mark_item_scripts_at_collected_positions(void *eventData) {
    void user_map_event_mark_item_scripts_at_board_pos(void *, M2C_UNK *);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, M2C_UNK *);
    M2C_UNK posCopy[2];
    M2C_UNK boardPos[2];
    s32 index;
    s32 byteOffset;

    index = 0;
    if ((s32)M2C_FIELD(eventData, s32 *, USER_MAP_POS_COUNT_A) > 0) {
        byteOffset = 0;
        do {
            copy_byte_board_pos(posCopy, (M2C_UNK *)(M2C_FIELD(eventData, s32 *, USER_MAP_POS_ARRAY_A + ARRAY_VECTOR2U8_LIST) + byteOffset));
            copy_byte_board_pos(boardPos, posCopy);
            user_map_event_mark_item_scripts_at_board_pos(eventData, boardPos);
            index += 1;
            byteOffset += ARRAY_VECTOR2U8_ENTRY_SIZE;
        } while (index < (s32)M2C_FIELD(eventData, s32 *, USER_MAP_POS_COUNT_A));
    }
}
