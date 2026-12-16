/* 33 functions from 0x020A3194 to 0x020A4150 (main), found by ds-decomp. */
#include "common.h"

void tileset_resolve_tile_graphics(void *, void *, void *, u16 *, s32);


#pragma thumb on
#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma scheduling on
/* Same execution as the original; register and stack allocation still differ. */
void world_build_bg_tilemap(void *arg0, void *arg1, u32 arg2, u32 arg3) {
    M2C_UNK init_byte_board_pos(M2C_UNK, M2C_UNK, M2C_UNK);
    u64 func_0211ffc0(s32, s32);
    void *a0 = arg0;
    u8 buf[32];
    volatile s32 a;
    s32 sp24;
    volatile s32 sp28;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    u32 sp8;
    void *sp4;
    u8 *p;
    u8 *idx;
    s32 ctr;
    u32 a3;
    a3 = arg3;
    a = arg2 >> 3;
    sp4 = arg1;
    idx = (u8 *)(u32)((a3 >> 3) & 65534);
    switch ((u32)(func_0211ffc0(a, 3) >> 32)) {
    case 0:
        sp28 = 0;
        sp24 = 1;
        sp20 = sp28;
        sp1C = 30;
        break;
    case 1:
        sp28 = 1;
        sp24 = 0;
        sp20 = 2;
        sp1C = sp24;
        break;
    case 2:
        sp28 = 1;
        sp24 = 1;
        sp20 = sp28;
        sp1C = 31;
        break;
    default:
        sp28 = 0;
        sp24 = 0;
        sp20 = sp28;
        sp1C = sp20;
        break;
    }
    p = (u8 *)sp4 + (sp20 * 2);
    sp8 = (u32)idx >> 1;
    init_byte_board_pos((s32)buf, (u8)(u32)func_0211ffc0(a + 2, 3), (u8)sp8);
    idx = (u8 *)world_get_tile_graphic_ptr(a0, buf);
    sp18 = 12;
    if (a3 & 15) {
        sp18 += 1;
    }
    sp14 = 0;
    if (sp18 > 0) {
        do {
            ctr = 0;
            do {
                tileset_resolve_tile_graphics(a0, p, p + 64, (u16 *)idx, (s32)buf);
                ctr += 1;
                p += 6;
                idx += 2;
                buf[4] += 1;
                if (ctr >= 10) break;
            } while (1);
            p += 68;
            idx += (((u8 *)a0)[20] - 10) * 2;
            buf[5] += 1;
            buf[4] -= 10;
            sp14 += 1;
        } while (sp14 < sp18);
    }
    if (sp28 != 0) {
        buf[4] = (u8)(u32)func_0211ffc0(a, 3);
        buf[5] = (u8)sp8;
        a3 = (u32)world_get_tile_graphic_ptr(a0, buf);
        sp10 = 0;
        p = (u8 *)sp4;
        if (sp18 > 0) {
            do {
                tileset_resolve_tile_graphics(a0, buf + 20, buf + 26, (u16 *)a3, (s32)buf);
                switch (sp20) {
                case 1:
                    *(u16 *)(p + 0) = *(u16 *)(buf + 24);
                    *(u16 *)(p + 64) = *(u16 *)(buf + 30);
                    p += 128;
                    break;
                case 2:
                    *(u16 *)(p + 0) = *(u16 *)(buf + 22);
                    *(u16 *)(p + 2) = *(u16 *)(buf + 24);
                    *(u16 *)(p + 64) = *(u16 *)(buf + 28);
                    *(u16 *)(p + 66) = *(u16 *)(buf + 30);
                    p += 128;
                    break;
                }
                a3 += ((u8 *)a0)[20] * 2;
                buf[5] += 1;
                sp10 += 1;
            } while (sp10 < sp18);
        }
    }
    if ((sp24 != 0) && ((u32)(a + 32) < (u32)(((u8 *)a0)[20] * 3))) {
        buf[4] = (u8)((u32)func_0211ffc0(a, 3) + 10 + sp28);
        buf[5] = (u8)sp8;
        a3 = (u32)world_get_tile_graphic_ptr(a0, buf);
        p = (u8 *)sp4 + (sp1C * 2);
        spC = 0;
        if (sp18 > 0) {
            do {
                tileset_resolve_tile_graphics(a0, buf + 8, buf + 14, (u16 *)a3, (s32)buf);
                switch (sp20) {
                case 0:
                    *(u16 *)(p + 0) = *(u16 *)(buf + 8);
                    *(u16 *)(p + 2) = *(u16 *)(buf + 10);
                    *(u16 *)(p + 64) = *(u16 *)(buf + 14);
                    *(u16 *)(p + 66) = *(u16 *)(buf + 16);
                    p += 128;
                    break;
                case 1:
                    *(u16 *)(p + 0) = *(u16 *)(buf + 8);
                    *(u16 *)(p + 64) = *(u16 *)(buf + 14);
                    p += 128;
                    break;
                }
                a3 += ((u8 *)a0)[20] * 2;
                buf[5] += 1;
                spC += 1;
            } while (spC < sp18);
        }
    }
}
/* Copies one tile's six graphic ids out of the world's tileset catalogs into
 * `outA`/`outB`, choosing catalog A or B from the index at `indexPtr` and the
 * config record's limit, then applies the unit/team/HP overlay and the
 * adjacent-bridge overlay for `boardPos`. NOTE (same execution): this six-value
 * catalog-row copy tail is shared with tileset_override_graphics_for_adjacent_bridge
 * and func_02034b44, and the index split plus both overlays run for every tile
 * in the caller's refresh sweep; no byte-identical whole-function twin exists. */
void tileset_resolve_tile_graphics(void *world, void *outA, void *outB, u16 *indexPtr, s32 boardPos) {
    M2C_UNK tileset_override_graphics_for_adjacent_bridge(s32, void *, void *, s32);
    M2C_UNK func_02034b44(s32, void *, void *);
    extern M2C_UNK data_0214b9d0;
    u16 catalogLimit;
    void *graphicRow;

    catalogLimit = M2C_FIELD(&data_0214b9d0, u16 *, TILESET_CATALOG_LIMIT_INDEX);
    if (*indexPtr < catalogLimit) {
        graphicRow = (u8 *)M2C_FIELD(world, s32 *, WORLD_TILESET_CATALOG_A) + TILESET_CATALOG_ROW_BASE + (TILESET_GRAPHIC_ROW_SIZE * *indexPtr);
    } else {
        graphicRow = (u8 *)M2C_FIELD(world, s32 *, WORLD_TILESET_CATALOG_B) + TILESET_CATALOG_ROW_BASE + (TILESET_GRAPHIC_ROW_SIZE * (u16)(*indexPtr - catalogLimit));
    }
    M2C_FIELD(outA, u16 *, 0) = (u16)M2C_FIELD(graphicRow, u16 *, 0);
    M2C_FIELD(outA, u16 *, 2) = (u16)M2C_FIELD(graphicRow, u16 *, 2);
    M2C_FIELD(outA, u16 *, 4) = (u16)M2C_FIELD(graphicRow, u16 *, 4);
    M2C_FIELD(outB, u16 *, 0) = (u16)M2C_FIELD(graphicRow, u16 *, 6);
    M2C_FIELD(outB, u16 *, 2) = (u16)M2C_FIELD(graphicRow, u16 *, 8);
    M2C_FIELD(outB, u16 *, 4) = (u16)M2C_FIELD(graphicRow, u16 *, 10);
    func_02034b44(boardPos, outA, outB);
    tileset_override_graphics_for_adjacent_bridge(boardPos, outA, outB, M2C_FIELD(world, s32 *, WORLD_TILESET_CATALOG_A));
}

#pragma opt_local_regs on
/* Same execution as the original: scan arg0's item list for the item closest
   to arg1's (x,y); arg4 gates the extra init_byte_board_pos/same_unit_ref filter,
   arg3 allows distance >= 4, and arg2 receives the best item. The only
   remaining diff is the prologue spill order (target spills r3 before r1). */
s32 func_020a34e8(void *arg0, void *arg1, void **arg2, u32 arg3, s32 arg4) {
 M2C_UNK func_020f2bbc(); M2C_UNK field_query_adjacent_unit_tile_cat17(s32, M2C_UNK *, M2C_UNK *);
 void *func_020873c4(void); s32 func_02087404(M2C_UNK *, void *);
 s32 world_get_entity_at_index(void *, s32); s32 func_0211acdc(s32);
 extern s32 data_02155224;
 u8 sp20[8]; M2C_UNK sp1c;
 u32 allow;
 s32 sp18, sp14, sp10; u8 *p; s32 d, best, i, other, skip; u8 *q;
 allow = arg3;
 best = -1; i = 0;
 if (world_get_entity_count(arg0) > 0) {
  do {
   p = (u8 *)world_get_entity_at_index(arg0, (u8)i);
   if (arg4) {
    func_020f2bbc((s32)sp20, p[4], p[5]);
    q = func_020873c4();
    ((u8 *)&sp1c)[0] = q[0]; ((u8 *)&sp1c)[1] = q[1];
    field_query_adjacent_unit_tile_cat17(data_02155224, &sp1c, (M2C_UNK *)sp20);
    if (func_02087404(&sp1c, func_020873c4()) == 0) skip = 1; else skip = 0;
    if (skip) goto next;
   }
   {
    sp14 = ((u8 *)arg1)[5]; sp10 = ((u8 *)arg1)[4];
    d = func_0211acdc(sp10 - p[4]);
    d += func_0211acdc(sp14 - p[5]);
    sp18 = func_0211acdc(sp10 - p[12]);
    other = sp18 + func_0211acdc(sp14 - p[13]);
    if (d > other) d = other;
    if ((allow || d < 4) && (best == -1 || best > d)) { best = d; *arg2 = p; }
   }
   next: i++;
  } while (i < world_get_entity_count(arg0));
 }
 return best != -1;
}
/* Erases the queried tile's board position from the UI window's player-unit
 * board-position vector.  The entity under the query position is accepted only
 * when its gate/type test says it is a player unit; its own board position is
 * then looked up in the window's UI_WINDOW_BOARD_POS_C array and, if present,
 * removed.  NOTE (same execution): the player-unit gate/type predicate is the
 * same one used by ui_window_add_unit_board_pos and get_selectable_unit_at_query_pos,
 * and the search/removal pair is array_vector2u8_index_of / array_vector2u8_erase_at. */
s32 ui_window_erase_query_board_pos(s32 window, void *event) {
    s32 get_unit_board_pos(void *, M2C_UNK);
    void *get_entity_at_query_pos(void *);
    s32 array_vector2u8_index_of(s32, void *);
    M2C_UNK array_vector2u8_erase_at(void *, s32, s32);
    u8 unitPos[8];
    u8 scratch[8];
    u8 queryPos[4];
    s32 posIndex;
    void *unit;

    *(Vec2b *)queryPos = *(Vec2b *)((u8 *)event + 24);
    unit = get_entity_at_query_pos(queryPos);
    if ((unit != NULL) && (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_INFO_PTR), void **, SIM_ENT_INFO_GATE_PTR), u8 *, SIM_ENT_INFO_GATE_BYTE) == SIM_ENT_INFO_GATE_PLAYER) &&
        (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_RESOURCE_PTR), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, UNIT_RES_TYPE) == UNIT_RES_TYPE_PLAYER)) {
        copy_byte_board_pos((s32)unitPos, get_unit_board_pos(unit, 0));
        posIndex = array_vector2u8_index_of(window + UI_WINDOW_BOARD_POS_C, unitPos);
        if (posIndex >= 0) {
            array_vector2u8_erase_at(scratch, window + UI_WINDOW_BOARD_POS_C, posIndex);
            return 1;
        }
    }
    return 0;
}

void ui_window_refresh_query_tile(M2C_UNK world, M2C_UNK boardPos, M2C_UNK tileFlag) {
    M2C_UNK AddText(s32, s32);
    M2C_UNK make_global_pos_query();
    M2C_UNK floor_set_tile_flag_at_query_pos(void *, M2C_UNK);
    s32 rng_get_context();
    s32 map_changed_text_effect_create(M2C_UNK, M2C_UNK *, s32);
    M2C_UNK world_refresh_tiles_near_board_pos(M2C_UNK, M2C_UNK);
    M2C_UNK world_set_tile_graphic_from_terrain();
    extern M2C_UNK g_effect_file_tag;
    u8 queryPos[12];
    s32 textContext;

    /* Copy the current query board pos, mark that floor tile with the refresh
     * flag, redraw the world tile and its neighbours, then post a map-changed
     * text effect at the event's board position. Event kinds 47/48 share this
     * handler and differ only in tileFlag (1 vs 0). */
    make_global_pos_query(queryPos);
    floor_set_tile_flag_at_query_pos(queryPos, tileFlag);
    world_set_tile_graphic_from_terrain(world, boardPos);
    world_refresh_tiles_near_board_pos(world, boardPos);
    textContext = rng_get_context();
    AddText(textContext + UI_WINDOW_REFRESH_TEXT_LIST, map_changed_text_effect_create(boardPos, &g_effect_file_tag, UI_WINDOW_REFRESH_TEXT_ID));
}

/* Loads a board into `world`: grows the per-category mark gfx-list array at
 * WORLD_MARK_GFX_LISTS / WORLD_MARK_LIST_COUNT to WORLD_MARK_CATEGORY_COUNT
 * entries, reads every chunk of the stream starting three bytes into
 * `chunkStream`, and finally builds the slot marker effects.
 * NOTE (same execution): the grow-until-count loop is the same loop used by
 * world_load_mark_chunk and world_load_event_chunk when a MARK/EVNT chunk grows
 * their gfx-list arrays; here the target is a fixed category count instead of
 * an id read from the stream, and the chunk dispatch is world_load_chunk's. */
void world_load_board_from_stream(void *world, s32 chunkStream) {
    s32 effect_alloc(u16, M2C_UNK *, s32);
    void world_build_slot_effects(void *);
    u8 *world_load_chunk(u8 *, u8 *);
    u32 gfx_list_init(u32, M2C_UNK *, s32, M2C_UNK);
    M2C_UNK array_s32_push(void *, u32);
    extern M2C_UNK g_effect_file_tag;
    u8 *cursor;
    M2C_UNK *fileTag;
    u32 allocLine;
    u32 gfxBlock;
    u32 gfxList;

    cursor = (u8 *)chunkStream;
    cursor += 3;
    if ((s32)M2C_FIELD(world, s32 *, WORLD_MARK_LIST_COUNT) < WORLD_MARK_CATEGORY_COUNT) {
        fileTag = &g_effect_file_tag;
        if ((s32)M2C_FIELD(world, s32 *, WORLD_MARK_LIST_COUNT) >= WORLD_MARK_CATEGORY_COUNT)
            goto done;
        allocLine = WORLD_MARK_GFX_INIT_LINE;
        do {
            gfxBlock = effect_alloc(WORLD_MARK_GFX_SIZE, fileTag, allocLine);
            gfxList = gfxBlock;
            if (gfxBlock != 0) {
                gfxList = gfx_list_init(gfxBlock, fileTag, allocLine, 1);
            }
            array_s32_push((u8 *)world + WORLD_MARK_GFX_LISTS, gfxList);
        } while ((s32)M2C_FIELD(world, s32 *, WORLD_MARK_LIST_COUNT) < WORLD_MARK_CATEGORY_COUNT);
    }
done:
    while (cursor != NULL) {
        cursor = world_load_chunk((u8 *)world, cursor);
    }
    world_build_slot_effects(world);
}

/* For each element in world slots 7 and 8, allocate a 28-byte marker effect,
 * copy its map coordinates, and pick a catalog icon (with two terrain-based
 * fallbacks) before pushing the effect onto the world's marker list. Both
 * loops have the same execution: only the copied byte (x for slot 7, y for
 * slot 8), the category byte and the odd/even icon id range differ. */
void world_build_slot_effects(void *arg0) {
    void *get_slot_element_list(void *, s32);
    s32 effect_alloc(u16, M2C_UNK *, s32);
    void vector2u8_init(void *);
    void *slot_element_get_board_pos(s32);
    void *get_catalog_object(s32);
    void *catalog_get_part_offset(void *);
    s32 world_get_tile_type(void *, void *);
    M2C_UNK array_s32_push(void *, u32);
    extern M2C_UNK data_0214ba30;
    void *cat8_c;
    void *cat8_b;
    void *cat8_a;
    void *cat7_c;
    void *cat7_b;
    void *cat7_a;
    s32 i7;
    void *elem7;
    void *elem8;
    s32 i8;
    void *list;
    void *effect;
    u8 *src;

    list = get_slot_element_list(arg0, 7);
    i7 = 0;
    if (*(s32 *)((u8 *)list + 8) > 0) {
        for (; i7 < *(s32 *)((u8 *)list + 8); i7++) {
            elem7 = *(void **)(*(s32 *)((u8 *)list + 4) + i7 * 4);
            effect = (void *)effect_alloc(28, &data_0214ba30, 1226);
            if (effect != NULL) {
                vector2u8_init(effect);
                vector2u8_init((u8 *)effect + 8);
            }
            *(u8 *)((u8 *)effect + 17) = 0;
            src = (u8 *)slot_element_get_board_pos((s32)elem7);
            *(u8 *)((u8 *)effect + 4) = src[4];
            *(u8 *)((u8 *)effect + 5) = src[5];
            *(u8 *)((u8 *)effect + 24) = 1;

            cat7_a = get_catalog_object(MARKER_CAT_7_PRIMARY);
            *(u8 *)((u8 *)effect + 12) = *(u8 *)((u8 *)effect + 4);
            *(u8 *)((u8 *)effect + 13) = *(u8 *)((u8 *)effect + 5);
            *(u8 *)((u8 *)effect + 12) += *(u8 *)((u8 *)catalog_get_part_offset(cat7_a) + 4);
            if (world_get_tile_type(arg0, (u8 *)effect + 8) != MAP_TILE_BLOCK_A && world_get_tile_type(arg0, (u8 *)effect + 8) != MAP_TILE_BLOCK_B) {
                *(u8 *)((u8 *)effect + 16) = *(u8 *)((u8 *)catalog_get_part_offset(cat7_a) + 4);
                *(s32 *)((u8 *)effect + 20) = MARKER_CAT_7_PRIMARY;
            } else {
                cat7_b = get_catalog_object(MARKER_CAT_7_FALLBACK1);
                *(u8 *)((u8 *)effect + 12) = *(u8 *)((u8 *)effect + 4);
                *(u8 *)((u8 *)effect + 13) = *(u8 *)((u8 *)effect + 5);
                *(u8 *)((u8 *)effect + 12) += *(u8 *)((u8 *)catalog_get_part_offset(cat7_b) + 4);
                if (world_get_tile_type(arg0, (u8 *)effect + 8) != MAP_TILE_BLOCK_A && world_get_tile_type(arg0, (u8 *)effect + 8) != MAP_TILE_BLOCK_B) {
                    *(u8 *)((u8 *)effect + 16) = *(u8 *)((u8 *)catalog_get_part_offset(cat7_b) + 4);
                    *(s32 *)((u8 *)effect + 20) = MARKER_CAT_7_FALLBACK1;
                } else {
                    cat7_c = get_catalog_object(MARKER_CAT_7_FALLBACK2);
                    *(u8 *)((u8 *)effect + 12) = *(u8 *)((u8 *)effect + 4);
                    *(u8 *)((u8 *)effect + 13) = *(u8 *)((u8 *)effect + 5);
                    *(u8 *)((u8 *)effect + 12) += *(u8 *)((u8 *)catalog_get_part_offset(cat7_c) + 4);
                    *(u8 *)((u8 *)effect + 16) = *(u8 *)((u8 *)catalog_get_part_offset(cat7_c) + 4);
                    *(s32 *)((u8 *)effect + 20) = MARKER_CAT_7_FALLBACK2;
                }
            }
            array_s32_push((u8 *)arg0 + 708, (u32)effect);
        }
    }

    list = get_slot_element_list(arg0, 8);
    i8 = 0;
    if (*(s32 *)((u8 *)list + 8) > 0) {
        for (; i8 < *(s32 *)((u8 *)list + 8); i8++) {
            elem8 = *(void **)(*(s32 *)((u8 *)list + 4) + i8 * 4);
            effect = (void *)effect_alloc(28, &data_0214ba30, 1274);
            if (effect != NULL) {
                vector2u8_init(effect);
                vector2u8_init((u8 *)effect + 8);
            }
            *(u8 *)((u8 *)effect + 17) = 1;
            src = (u8 *)slot_element_get_board_pos((s32)elem8);
            *(u8 *)((u8 *)effect + 4) = src[4];
            *(u8 *)((u8 *)effect + 5) = src[5];
            *(u8 *)((u8 *)effect + 24) = 1;

            cat8_a = get_catalog_object(MARKER_CAT_8_PRIMARY);
            *(u8 *)((u8 *)effect + 12) = *(u8 *)((u8 *)effect + 4);
            *(u8 *)((u8 *)effect + 13) = *(u8 *)((u8 *)effect + 5);
            *(u8 *)((u8 *)effect + 13) += *(u8 *)((u8 *)catalog_get_part_offset(cat8_a) + 5);
            if (world_get_tile_type(arg0, (u8 *)effect + 8) != MAP_TILE_BLOCK_A && world_get_tile_type(arg0, (u8 *)effect + 8) != MAP_TILE_BLOCK_B) {
                *(u8 *)((u8 *)effect + 16) = *(u8 *)((u8 *)catalog_get_part_offset(cat8_a) + 5);
                *(s32 *)((u8 *)effect + 20) = MARKER_CAT_8_PRIMARY;
            } else {
                cat8_b = get_catalog_object(MARKER_CAT_8_FALLBACK1);
                *(u8 *)((u8 *)effect + 12) = *(u8 *)((u8 *)effect + 4);
                *(u8 *)((u8 *)effect + 13) = *(u8 *)((u8 *)effect + 5);
                *(u8 *)((u8 *)effect + 13) += *(u8 *)((u8 *)catalog_get_part_offset(cat8_b) + 5);
                if (world_get_tile_type(arg0, (u8 *)effect + 8) != MAP_TILE_BLOCK_A && world_get_tile_type(arg0, (u8 *)effect + 8) != MAP_TILE_BLOCK_B) {
                    *(u8 *)((u8 *)effect + 16) = *(u8 *)((u8 *)catalog_get_part_offset(cat8_b) + 5);
                    *(s32 *)((u8 *)effect + 20) = MARKER_CAT_8_FALLBACK1;
                } else {
                    cat8_c = get_catalog_object(MARKER_CAT_8_FALLBACK2);
                    *(u8 *)((u8 *)effect + 12) = *(u8 *)((u8 *)effect + 4);
                    *(u8 *)((u8 *)effect + 13) = *(u8 *)((u8 *)effect + 5);
                    *(u8 *)((u8 *)effect + 13) += *(u8 *)((u8 *)catalog_get_part_offset(cat8_c) + 5);
                    *(u8 *)((u8 *)effect + 16) = *(u8 *)((u8 *)catalog_get_part_offset(cat8_c) + 5);
                    *(s32 *)((u8 *)effect + 20) = MARKER_CAT_8_FALLBACK2;
                }
            }
            array_s32_push((u8 *)arg0 + 708, (u32)effect);
        }
    }
}

/* Walk a world load stream one chunk at a time: every chunk begins with an
 * ASCII tag, so compare that tag with the known 4-byte chunk tags and hand the
 * chunk to the matching loader. All six tag checks have the same execution;
 * only the tag compared and the loader called differ. "PAM" is the 3-byte
 * end-of-stream sentinel: it is consumed and NULL is returned to stop the
 * caller's loop. NOTE: msl_strncmp is a bounded compare with the same
 * byte-at-a-time tail as exc_strcmp (the underlying MSL string comparison). */
u8 *world_load_chunk(u8 *world, u8 *chunk) {
    s32 msl_strncmp(u8 *, M2C_UNK *, s32);
    u8 *world_load_terrain_chunk(u8 *, u8 *);
    u8 *world_load_event_chunk(u8 *, u8 *);      /* "EVNT" event-data loader */
    u8 *world_load_trigger_chunk(u8 *, u8 *);      /* "TRIG" trigger loader */
    u8 *world_load_mine_chunk(u8 *, u8 *);      /* "MINE" mine loader */
    u8 *world_load_mark_chunk(u8 *, u8 *);
    extern M2C_UNK data_0214ba34;       /* "TERR" tag */
    extern M2C_UNK data_0214ba3c;       /* "EVNT" tag */
    extern M2C_UNK data_0214ba44;       /* "TRIG" tag */
    extern M2C_UNK data_0214ba4c;       /* "MINE" tag */
    extern M2C_UNK data_0214ba54;       /* "MARK" tag */
    extern M2C_UNK data_0214ba5c;       /* "PAM" end-of-stream tag */

    if (msl_strncmp(chunk, &data_0214ba34, WORLD_CHUNK_TAG_LEN) == 0) {
        return world_load_terrain_chunk(world, chunk);
    }
    if (msl_strncmp(chunk, &data_0214ba3c, WORLD_CHUNK_TAG_LEN) == 0) {
        return world_load_event_chunk(world, chunk);
    }
    if (msl_strncmp(chunk, &data_0214ba44, WORLD_CHUNK_TAG_LEN) == 0) {
        return world_load_trigger_chunk(world, chunk);
    }
    if (msl_strncmp(chunk, &data_0214ba4c, WORLD_CHUNK_TAG_LEN) == 0) {
        return world_load_mine_chunk(world, chunk);
    }
    if (msl_strncmp(chunk, &data_0214ba54, WORLD_CHUNK_TAG_LEN) == 0) {
        return world_load_mark_chunk(world, chunk);
    }
    msl_strncmp(chunk, &data_0214ba5c, WORLD_CHUNK_END_TAG_LEN);
    return 0;
}

/* Loads the "TERR" terrain chunk of a board file into `world`: stores its width
 * and height, sets the field bounds, appends the name text, allocates and copies
 * three width*height tile layers plus a length-prefixed extra block and a doubled
 * tile layer, then writes one pointer per row into that layer.  The world's
 * terrain state is marked ready (5) and the next chunk pointer is returned;
 * effect_alloc's numeric ids are the original's allocation-site tags.  No other
 * function shares this execution. */
u8 *world_load_terrain_chunk(u8 *world, u8 *chunk) {
    s32 effect_alloc(u16, M2C_UNK *, s32);
    M2C_UNK init_byte_board_pos(M2C_UNK, M2C_UNK, M2C_UNK);
    void field_scene_set_cursor_rect(s32, void *, void *);
    s32 msl_strlen(void *);
    void text_init_from_bytes(void *, void *, s32, M2C_UNK *, s32);
    void text_append(void *, void *);
    void text_free(void *);
    void msl_memcpy(void *, s32, s32);
    extern M2C_UNK data_0214ba30;
    extern s32 gp_field_state;
    u8 nameText[12];
    u8 minPos[8];
    u8 maxPos[8];
    s32 cellCount;
    u16 extraLen;
    s32 rowIndex;
    u8 *rowDst;
    u8 *nextLayer;
    s32 hi, lo;
    world[WORLD_TERRAIN_WIDTH] = chunk[4];
    world[WORLD_TERRAIN_HEIGHT] = chunk[5];
    init_byte_board_pos((s32)minPos, 0, 0);
    init_byte_board_pos((s32)maxPos, (u8)(world[WORLD_TERRAIN_WIDTH] - 1), (u8)(world[WORLD_TERRAIN_HEIGHT] - 1));
    field_scene_set_cursor_rect(gp_field_state, minPos, maxPos);
    text_init_from_bytes(nameText, chunk + 8, msl_strlen(chunk + 8), &data_0214ba30, WORLD_TERR_ALLOC_NAME);
    text_append(world + WORLD_TERRAIN_NAME, nameText);
    text_free(nameText);
    cellCount = world[WORLD_TERRAIN_WIDTH] * world[WORLD_TERRAIN_HEIGHT];
    chunk += WORLD_TERR_HEADER_SIZE;
    M2C_FIELD(world, s32 *, WORLD_TERRAIN_LAYER_A) = ((s32 (*)(s32, M2C_UNK *, s32))effect_alloc)(cellCount, &data_0214ba30, WORLD_TERR_ALLOC_A);
    msl_memcpy(chunk, M2C_FIELD(world, s32 *, WORLD_TERRAIN_LAYER_A), cellCount);
    chunk += cellCount;
    M2C_FIELD(world, s32 *, WORLD_TERRAIN_LAYER_C) = ((s32 (*)(s32, M2C_UNK *, s32))effect_alloc)(cellCount, &data_0214ba30, WORLD_TERR_ALLOC_B);
    msl_memcpy(chunk, M2C_FIELD(world, s32 *, WORLD_TERRAIN_LAYER_C), cellCount);
    chunk += cellCount;
    M2C_FIELD(world, s32 *, WORLD_TERRAIN_LAYER_B) = ((s32 (*)(s32, M2C_UNK *, s32))effect_alloc)(cellCount, &data_0214ba30, WORLD_TERR_ALLOC_C);
    msl_memcpy(chunk, M2C_FIELD(world, s32 *, WORLD_TERRAIN_LAYER_B), cellCount);
    nextLayer = chunk + cellCount;
    hi = nextLayer[1];
    lo = chunk[cellCount];
    extraLen = lo + (hi << 8);
    chunk = nextLayer + 2;
    M2C_FIELD(world, s32 *, WORLD_TERRAIN_EXTRA) = effect_alloc(extraLen, &data_0214ba30, WORLD_TERR_ALLOC_EXTRA);
    msl_memcpy(chunk, M2C_FIELD(world, s32 *, WORLD_TERRAIN_EXTRA), extraLen);
    chunk += extraLen;
    cellCount *= 2;
    M2C_FIELD(world, s32 *, WORLD_TERRAIN_TILES_2X) = ((s32 (*)(s32, M2C_UNK *, s32))effect_alloc)(cellCount, &data_0214ba30, WORLD_TERR_ALLOC_2X);
    msl_memcpy(chunk, M2C_FIELD(world, s32 *, WORLD_TERRAIN_TILES_2X), cellCount);
    rowIndex = 0;
    if (rowIndex < (s32)world[WORLD_TERRAIN_HEIGHT]) {
        rowDst = world;
        do {
            M2C_FIELD(rowDst, s32 *, WORLD_TERRAIN_ROW_PTR) = M2C_FIELD(world, s32 *, WORLD_TERRAIN_TILES_2X) + world[WORLD_TERRAIN_WIDTH] * rowIndex * 2;
            rowIndex++;
            rowDst += 4;
        } while (rowIndex < world[WORLD_TERRAIN_HEIGHT]);
    }
    world[WORLD_TERRAIN_STATE] = 5;
    return chunk + cellCount + 4;
}

/* Same execution as the original; no byte-identical whole-function twin exists,
 * but the 33 ('!') terminator walk mirrors world_load_mark_chunk and
 * world_load_event_chunk. Reads a "MINE" chunk into the world's floor-tile list:
 * each [count][count x/y pairs] block is appended as tagged ByteBoardPos tiles,
 * up to WORLD_FLOOR_TILE_MAX entries, and the next chunk pointer is returned. */
u8 *world_load_mine_chunk(u8 *world, u8 *chunk) {
    M2C_UNK init_byte_board_pos(M2C_UNK, M2C_UNK, M2C_UNK);
    u8 pos[8], *floorTiles, *tile;
    s32 i;
    u8 x, y, count, index;
    chunk += WORLD_CHUNK_TAG_LEN;
    if (*chunk != WORLD_MINE_TERMINATOR) {
        floorTiles = world + WORLD_FLOOR_TILE_ARRAY;
        do {
            ++chunk;
            count = *chunk++;
            i = 0;
            if ((s32)count > 0) {
                do {
                    x = *chunk++;
                    y = *chunk++;
                    if (world[WORLD_FLOOR_TILE_COUNT] < WORLD_FLOOR_TILE_MAX) {
                        init_byte_board_pos((M2C_UNK)pos, x, y);
                        index = world[WORLD_FLOOR_TILE_COUNT];
                        world[WORLD_FLOOR_TILE_COUNT] = ((volatile u8 *)world)[WORLD_FLOOR_TILE_COUNT] + 1;
                        tile = floorTiles + index * 8;
                        tile[BOARD_POS_TILE_X] = pos[BOARD_POS_TILE_X];
                        tile[BOARD_POS_TILE_Y] = pos[BOARD_POS_TILE_Y];
                    }
                    i++;
                } while (i < (s32)count);
            }
        } while (*chunk != WORLD_MINE_TERMINATOR);
    }
    return chunk + 1;
}

u8 *world_load_event_chunk(u8 *world, u8 *chunk) {
    s32 effect_alloc(u16, M2C_UNK *, s32);
    s32 user_map_event_data_load(u8, u8 **);
    u32 gfx_list_init(u32, M2C_UNK *, s32, M2C_UNK);
    s32 array_s32_push(void *, u32);
    extern M2C_UNK data_0214ba30;
    u8 *cursor;
    s32 eventData;
    s32 result;
    u8 *term;
    u8 *idByte;
    u8 eventId;

    /* Reads one "EVNT" chunk of a board file into `world`: for each event id it
       deserializes a UserMapEventData, grows the per-id gfx-list array until that
       id is valid, and appends the event to the id's element list.  Entries are
       closed by the 33 ('!') byte.  Same execution as world_load_mark_chunk,
       which uses the MARK offsets and alloc tag instead. */
    cursor = chunk;
    cursor = chunk + 4;
    idByte = cursor + 1;
    cursor = idByte;
    if (chunk[4] != WORLD_EVNT_TERMINATOR) {
        do {
            cursor = idByte + 1;
            eventId = *idByte;
            result = user_map_event_data_load(eventId, &cursor);
            eventData = result;
            if (result != 0) {
                if (*(s32 *)(world + WORLD_EVNT_LIST_COUNT) <= eventId) {
                    if (*(s32 *)(world + WORLD_EVNT_LIST_COUNT) <= eventId) {
                        do {
                            result = effect_alloc(WORLD_EVNT_GFX_SIZE, &data_0214ba30, WORLD_EVNT_GFX_TAG);
                            if (result != 0) {
                                result = gfx_list_init(result, &data_0214ba30, WORLD_EVNT_GFX_TAG, 1);
                            }
                            array_s32_push(world + WORLD_EVNT_GFX_LISTS, result);
                        } while (*(s32 *)(world + WORLD_EVNT_LIST_COUNT) <= eventId);
                    }
                }
                array_s32_push(*(void **)(*(s32 *)(world + WORLD_EVNT_LIST_BASE) + eventId * 4), eventData);
            }
            term = cursor;
            idByte = term + 1;
            cursor = idByte;
        } while (*term != WORLD_EVNT_TERMINATOR);
    }
    return cursor;
}

/* Returns the trigger stored at `triggerId` in the world's per-id trigger array,
 * or 0 when the id is outside the array's live count.
 * NOTE (same execution): byte-identical in shape to world_get_event_list_for_id,
 * which indexes the per-id event-list array (WORLD_EVNT_LIST_BASE/COUNT) instead
 * of the trigger array (WORLD_TRIG_LIST_BASE/COUNT). */
s32 world_get_trigger_for_id(void *world, s32 triggerId) {
    if (triggerId < (s32)M2C_FIELD(world, s32 *, WORLD_TRIG_LIST_COUNT)) {
        return *(s32 *)(M2C_FIELD(world, s32 *, WORLD_TRIG_LIST_BASE) + (triggerId * 4));
    }
    return 0;
}

/* Reads one "TRIG" chunk of a board file into `world`: a sequence of
 * [u8 triggerId][trigger fields] entries closed by the 33 ('!') byte.  Each id
 * grows the world's trigger array on demand and allocates a UserMapTrigger when
 * the slot is empty; user_map_trigger_load_record then fills its fields from the
 * stream.  NOTE (same execution): the grow-then-load skeleton resembles
 * world_load_event_chunk and world_load_mark_chunk, but those build a separate
 * data object through a deserializer and append it to a per-id element list,
 * while this loader allocates and fills the trigger in place, so execution differs. */
u8 *world_load_trigger_chunk(u8 *world, u8 *chunk) {
    s32 effect_alloc(u16, M2C_UNK *, s32);
    s32 user_map_trigger_data_init(s32, u8);
    void user_map_trigger_load_record(s32, u8 **);
    s32 array_s32_push(void *, u32);
    extern M2C_UNK data_0214ba30;
    u8 *cursor;
    s32 triggerOffset;
    s32 trigger;
    u8 *afterTag;
    u8 *term;
    u8 *idByte;
    u8 triggerId;

    cursor = chunk;
    afterTag = chunk + 4;
    cursor = afterTag;
    idByte = afterTag + 1;
    cursor = idByte;
    if (chunk[4] != WORLD_TRIG_TERMINATOR) {
        do {
            cursor = idByte + 1;
            triggerId = *idByte;
            if (*(s32 *)(world + WORLD_TRIG_LIST_COUNT) <= triggerId) {
                do {
                    array_s32_push(world + WORLD_TRIG_ARRAY, 0);
                } while (*(s32 *)(world + WORLD_TRIG_LIST_COUNT) <= triggerId);
            }
            triggerOffset = triggerId * 4;
            trigger = *(s32 *)(*(s32 *)(world + WORLD_TRIG_LIST_BASE) + triggerOffset);
            if (trigger == 0) {
                trigger = effect_alloc(WORLD_TRIG_DATA_SIZE, &data_0214ba30, WORLD_TRIG_DATA_TAG);
                if (trigger != 0) {
                    trigger = user_map_trigger_data_init(trigger, triggerId);
                }
                *(s32 *)(*(s32 *)(world + WORLD_TRIG_LIST_BASE) + triggerOffset) = trigger;
            }
            user_map_trigger_load_record(trigger, &cursor);
            term = cursor;
            idByte = term + 1;
            cursor = idByte;
        } while (*term != WORLD_TRIG_TERMINATOR);
    }
    return cursor;
}

/* Records the queried direction effect's board tile (x/y at +4/+5 of boardPos) into
 * the current floor's per-direction flag/row table, skipping directions already
 * recorded. The [dirIndex][...] form preserves the original's address arithmetic.
 * NOTE (same execution): dir_effect_board_pos is the reader counterpart; no
 * byte-identical whole-function twin exists. */
void dir_effect_record_board_pos(s32 floorState, M2C_UNK teamRefKey, void *boardPos) {
    void *sim_dir_effect_get(M2C_UNK);
    s32 flag_base;
    u8 dirIndex;
    void *dirEffect;
    u8(*rows)[8];

    dirEffect = sim_dir_effect_get(teamRefKey);
    if (dirEffect != NULL) {
        dirIndex = M2C_FIELD(dirEffect, u8 *, TEAM_REF_LIST_INDEX_BYTE);
        flag_base = floorState + FLOOR_BOARD_POS_FLAGS;
        if (M2C_FIELD(flag_base + dirIndex, u8 *, 0) == 0) {
            M2C_FIELD(flag_base + dirIndex, u8 *, 0) = 1;
            rows = (u8(*)[8])floorState;
            rows[dirIndex][FLOOR_BOARD_POS_ROWS + BOARD_POS_X] = M2C_FIELD(boardPos, u8 *, BOARD_POS_X);
            rows[dirIndex][FLOOR_BOARD_POS_ROWS + BOARD_POS_Y] = M2C_FIELD(boardPos, u8 *, BOARD_POS_Y);
        }
    }
}

#include "common.h"
#pragma thumb on

/* Looks up the queried team's direction effect and copies the board position it
 * recorded on the current floor into outPos, or writes the (12, 9) default when
 * no effect was found or the direction's flag is clear. NOTE (same execution):
 * no byte-identical twin is known; dir_effect_record_board_pos writes the same flag/row pair. */
void dir_effect_board_pos(M2C_UNK outPos, s32 floor, M2C_UNK teamRefKey) {
    void *sim_dir_effect_get(M2C_UNK);
    M2C_UNK init_byte_board_pos(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK copy_byte_board_pos(M2C_UNK, s32);
    u8 dirIndex;
    void *dirEffect;

    dirEffect = sim_dir_effect_get(teamRefKey);
    if (dirEffect != NULL) {
        dirIndex = M2C_FIELD(dirEffect, u8 *, TEAM_REF_LIST_INDEX_BYTE);
        if (M2C_FIELD((floor + dirIndex), u8 *, FLOOR_BOARD_POS_FLAGS) != 0) {
            copy_byte_board_pos(outPos, floor + FLOOR_BOARD_POS_ROWS + (dirIndex * FLOOR_BOARD_POS_STRIDE));
            return;
        }
        init_byte_board_pos(outPos, DIR_EFFECT_DEFAULT_TILE_X, DIR_EFFECT_DEFAULT_TILE_Y);
        return;
    }
    init_byte_board_pos(outPos, DIR_EFFECT_DEFAULT_TILE_X, DIR_EFFECT_DEFAULT_TILE_Y);
}

/* Reads one "MARK" chunk of a board file into `world`: for each category block it
 * builds a mark effect, grows the per-category gfx-list array until that category
 * index is valid, and appends the effect to the category's element list.  Blocks
 * are closed by the 33 ('!') byte.  No byte-identical twin exists; world_load_event_chunk
 * is a near-identical EVNT loader using offsets 832/836/840 and alloc tag 1445. */
u8 *world_load_mark_chunk(u8 *world, u8 *chunk) {
    s32 effect_alloc(u16, M2C_UNK *, s32);
    s32 world_mark_effect_from_stream(u8 **);
    u32 gfx_list_init(u32, M2C_UNK *, s32, M2C_UNK);
    M2C_UNK array_s32_push(void *, u32);
    extern M2C_UNK data_0214ba30;
    u8 *cursor;
    s32 i;
    s32 markEffect;
    s32 categoryOffset;
    s32 markCount;
    s32 result;
    u32 gfxList;
    u8 *block;
    u8 *term;
    u8 category;

    cursor = chunk;
    cursor = chunk + 4;
    cursor = cursor + 1;
    if (chunk[4] != WORLD_MARK_TERMINATOR) {
        do {
            block = cursor;
            cursor = block + 1;
            category = block[0];
            cursor = cursor + 1;
            i = 0;
            markCount = block[1];
            if (markCount > 0) {
                categoryOffset = category * 4;
                do {
                    result = world_mark_effect_from_stream(&cursor);
                    markEffect = result;
                    if (result != 0) {
                        if ((s32)M2C_FIELD(world, s32 *, WORLD_MARK_LIST_COUNT) <= category) {
                            if ((s32)M2C_FIELD(world, s32 *, WORLD_MARK_LIST_COUNT) <= category) {
                                do {
                                    result = effect_alloc(WORLD_MARK_GFX_SIZE, &data_0214ba30, WORLD_MARK_GFX_TAG);
                                    gfxList = result;
                                    if (result != 0) {
                                        gfxList = gfx_list_init(result, &data_0214ba30, WORLD_MARK_GFX_TAG, 1);
                                    }
                                    array_s32_push(world + WORLD_MARK_GFX_LISTS, gfxList);
                                } while ((s32)M2C_FIELD(world, s32 *, WORLD_MARK_LIST_COUNT) <= category);
                            }
                        }
                        array_s32_push(*(void **)(categoryOffset + *(s32 *)(world + WORLD_MARK_LIST_BASE)), markEffect);
                    }
                    i++;
                } while (i < markCount);
            }
            term = cursor;
            cursor = term + 1;
        } while (term[0] != WORLD_MARK_TERMINATOR);
    }
    return cursor;
}

/* Return the world's per-id event list, or 0 when the id is outside the EVNT table.
 * NOTE (same execution): world_get_trigger_for_id has the same bounds-check and
 * pointer-table lookup body, differing only in the trigger-table offsets. */
s32 world_get_event_list_for_id(void *world, s32 eventId) {
    if (eventId < (s32)M2C_FIELD(world, s32 *, WORLD_EVNT_LIST_COUNT)) {
        return *(s32 *)(M2C_FIELD(world, s32 *, WORLD_EVNT_LIST_BASE) + (eventId * 4));
    }
    return 0;
}

/* Returns the world's slot-element list for `slotIndex`, or one shared fallback
 * list when the world has no list for that index.  The fallback is initialised
 * on first use and registered for shutdown cleanup.  NOTE (same execution):
 * its guard/init/register_cleanup/set-flag tail is the lazy-singleton sequence
 * shared with get_no_board_pos, and the fast path's list lookup is the same one
 * used by world_find_slot_elements_at_board_pos. */
void *get_slot_element_list(void *world, s32 slotIndex) {
    void register_cleanup(void *, void *, CleanupListNode *);
    extern GfxList g_fallback_slot_element_list;
    extern M2C_UNK g_effect_file_tag;
    extern s32 g_ui_window_state[2];
    extern CleanupListNode g_fallback_slot_element_list_cleanup;
    extern void ptr_array_slot_00;

    if (*(s32 *)((u8 *)world + WORLD_MARK_LIST_COUNT) > slotIndex) {
        return *(void **)(*(s32 *)((u8 *)world + WORLD_MARK_LIST_BASE) + (slotIndex * 4));
    }
    if (!(g_ui_window_state[FALLBACK_SLOT_LIST_INIT_WORD] & FALLBACK_SLOT_LIST_INIT_FLAG)) {
        gfx_list_init(&g_fallback_slot_element_list, &g_effect_file_tag, FALLBACK_SLOT_LIST_GFX_INIT_LINE, FALLBACK_SLOT_LIST_GFX_CAN_FREE);
        register_cleanup(&g_fallback_slot_element_list, &ptr_array_slot_00, &g_fallback_slot_element_list_cleanup);
        g_ui_window_state[FALLBACK_SLOT_LIST_INIT_WORD] |= FALLBACK_SLOT_LIST_INIT_FLAG;
    }
    return &g_fallback_slot_element_list;
}

/* Collect every slot element on the floor whose tagged board tile matches the query
 * tile: clear the output gfx list, walk each MARK category's slot list and its
 * elements, compare the element's board pos x/y (BOARD_POS_TILE_X/+Y) against the
 * query pos, and push the matching element ids. NOTE (same execution): this
 * slot-list/element walk is shared with count_skirmish_units_by_category,
 * world_build_slot_effects and destroy_marked_units_objective_mark_unit; only the
 * per-element test and the value collected differ. */
void world_find_slot_elements_at_board_pos(void *floor, s32 outList, void *queryPos) {
    void *slot_element_get_board_pos(s32);
    void gfx_list_clear(s32);
    M2C_UNK array_s32_push(void *, u32);
    void *world;
    s32 matches;
    void *slotList;
    s32 slotIdx;
    s32 elementIdx;

    world = floor;
    matches = outList;
    gfx_list_clear(outList);
    for (slotIdx = 0; slotIdx < *(s32 *)((u8 *)world + WORLD_MARK_LIST_COUNT); slotIdx++) {
        slotList = *(void **)(*(s32 *)((u8 *)world + WORLD_MARK_LIST_BASE) + slotIdx * 4);
        if (slotList != NULL) {
            for (elementIdx = 0; elementIdx < *(s32 *)((u8 *)slotList + SLOT_ELEMENT_COUNT); elementIdx++) {
                s32 elementId = *(s32 *)(*(s32 *)((u8 *)slotList + SLOT_ELEMENT_ARRAY) + elementIdx * 4);
                if (elementId != 0) {
                    u8 *elementPos = (u8 *)slot_element_get_board_pos(elementId);
                    if (elementPos[BOARD_POS_TILE_X] == ((u8 *)queryPos)[BOARD_POS_TILE_X] &&
                        elementPos[BOARD_POS_TILE_Y] == ((u8 *)queryPos)[BOARD_POS_TILE_Y]) {
                        array_s32_push((void *)matches, elementId);
                    }
                }
            }
        }
    }
}

/* Returns the number of tiles in the current floor's tile-position table. */
u8 get_floor_tile_count(void *floor) {
    return M2C_FIELD(floor, u8 *, FLOOR_TILE_COUNT_OFFSET);
}

/* Returns the number of live entries in the world's entity-pointer list. */
s32 world_get_entity_count(void *world) {
    return M2C_FIELD(world, s32 *, WORLD_ENTITY_LIST_COUNT);
}

/* Returns the terrain tile type byte from the world's second terrain layer
 * (WORLD_TERRAIN_LAYER_B) at the board position's tile coordinates, using the
 * terrain width as the row stride. NOTE (same execution): the same index
 * expression (BOARD_POS_TILE_X + WORLD_TERRAIN_WIDTH * BOARD_POS_TILE_Y) is used
 * by world_set_tile_type_at_pos for the matching write; no byte-identical
 * whole-function twin exists. */
u8 world_get_tile_type_at_pos(void *world, void *boardPos) {
    return M2C_FIELD(M2C_FIELD(world, s32 *, WORLD_TERRAIN_LAYER_B), u8 *,
                     (M2C_FIELD(boardPos, u8 *, BOARD_POS_TILE_X) + (M2C_FIELD(world, u8 *, WORLD_TERRAIN_WIDTH) * M2C_FIELD(boardPos, u8 *, BOARD_POS_TILE_Y))));
}

/* Write `tileType` into the world's second terrain layer at the row-major index
 * pos.x + world.width * pos.y. NOTE (same execution): world_get_tile_type_at_pos
 * reads this exact tile and world_set_tile_type writes the same floor tile from an
 * explicit type via world_pos_to_terrain_index; no byte-identical whole-function twin exists. */
void world_set_tile_type_at_pos(void *world, void *pos, s8 tileType) {
    M2C_FIELD(M2C_FIELD(world, s32 *, WORLD_TERRAIN_LAYER_B), u8 *,
              (M2C_FIELD(pos, u8 *, BOARD_POS_TILE_X) +
               (M2C_FIELD(world, u8 *, WORLD_TERRAIN_WIDTH) * M2C_FIELD(pos, u8 *, BOARD_POS_TILE_Y)))) =
        tileType;
}

s32 floor_get_tile_pos(s32 floor, s32 tileIndex) {
    /* Return the address of tile `tileIndex` in the floor's packed tile table:
     * FLOOR_TILE_TABLE_OFFSET + tileIndex * FLOOR_TILE_ENTRY_SIZE. NOTE (same
     * execution): no byte-identical twin; this indexes the floor's ByteBoardPos
     * table, not the separate row-major terrain layers. */
    return floor + FLOOR_TILE_TABLE_OFFSET + (tileIndex * FLOOR_TILE_ENTRY_SIZE);
}

/* Returns entry `index` of the world's entity-pointer array (WORLD_ENTITY_LIST_ARRAY),
 * a bounds-unchecked s32 load; callers iterate it up to WORLD_ENTITY_LIST_COUNT.
 * NOTE (same execution): mission_get_catalog_ref (main_0204503C.c) is the identical
 * indexed s32 load on a mission's catalog-ref array, differing only in field offset. */
s32 world_get_entity_at_index(void *world, s32 index) {
    return *(s32 *)(M2C_FIELD(world, s32 *, WORLD_ENTITY_LIST_ARRAY) + (index * 4));
}

/* Reads a byte count from the board stream, frees the UI window's previous
 * streamed message effect, allocates a fresh block of that size and fills it
 * through the same stream.  NOTE (same execution): bitstream_read_u16/u32 are
 * the fixed-width forms of the shared stream-read helper used on the last line;
 * only the width differs, so all of these reads take the same path. */
void ui_window_load_message_effect(void *window) {
    s32 bitstream_read_u16(u16 *);
    M2C_UNK bitstream_read_bytes(s32, u16);
    s32 effect_alloc(u16, M2C_UNK *, s32);
    M2C_UNK effect_free(s32);
    extern M2C_UNK g_effect_file_tag;
    u16 length;

    if (bitstream_read_u16(&length) == 0) {
        effect_free(M2C_FIELD(window, s32 *, UI_WINDOW_MESSAGE_EFFECT));
        M2C_FIELD(window, s32 *, UI_WINDOW_MESSAGE_EFFECT) = effect_alloc(length, &g_effect_file_tag, UI_WINDOW_MESSAGE_EFFECT_LINE);
        bitstream_read_bytes(M2C_FIELD(window, s32 *, UI_WINDOW_MESSAGE_EFFECT), length);
    }
}

/* Packs the 3x3 terrain neighbourhood around world tile (x, y) into a code for
 * the caller's tileset-graphic lookup: each of the eight neighbours gets
 * TILESET_NEIGHBOUR_BITS (2 = same-tileset neighbour flagged in world terrain
 * layer C, 0 = blocked terrain, 1 = open), a set mask bit winning over the
 * terrain probe, while the centre stays 1 and consumes no mask bit.  Same idea
 * as field_get_fow_tile_mask but eight tiles instead of a four-tile cross, so
 * the execution differs (no byte-for-byte twin). */
s32 world_get_terrain_tile_mask(void *world, s32 x, s32 y) {
    s32 get_pos_tile_type();
    extern s32 data_0214b9d0;

    u8 values[9];
    u8 tile[12];
    u8 pos[8];
    u32 rowByte;
    s32 rowBase;
    s32 rowCheck;
    s32 rowOffset;
    u32 mask;

    s32 i;
    u8 *p;
    u8 bit;
    s32 row;
    s32 col;
    s32 index;
    s32 tileX;
    s32 valid;
    u32 result;
    u32 shift;
    s32 n;

    mask = ((u8 *)*(void **)((u8 *)world + WORLD_TERRAIN_LAYER_C))[x + y * ((u8 *)world)[WORLD_TERRAIN_WIDTH]];

    i = 0;
    p = values;
    do {
        i++;
        *p++ = 1;
    } while (i < 9);

    bit = 0;
    rowCheck = -1;
    row = y - 1;
    rowOffset = -3;

    do {
        rowBase = rowOffset + 3;
        col = -1;
        rowByte = (u8)row;
        do {
            if (row >= 0 && row < ((u8 *)world)[WORLD_TERRAIN_WIDTH]) {
                index = col + 1 + rowBase;
                valid = 1;
                if (col == 0 && rowCheck == 0) {
                    valid = 0;
                }
                if (valid && (mask & (1 << bit))) {
                    values[index] = 2;
                } else {
                    tileX = col + x;
                    if (tileX >= 0 && tileX < ((u8 *)world)[WORLD_TERRAIN_WIDTH]) {
                        init_byte_board_pos((s32)pos, (u8)tileX, rowByte);
                        make_global_pos_query((s32)tile, (s32)pos);
                        if (get_pos_tile_type(tile) == 0) {
                            values[index] = 0;
                        }
                    }
                }
            }
            if (col != 0 || rowCheck != 0) {
                bit = (u8)(bit + 1);
            }
            col++;
        } while (col < 2);
        row++;
        rowOffset += 3;
        rowCheck++;
    } while (rowCheck < 2);

    result = 0;
    shift = 0;
    n = 0;
    p = values;
    do {
        if (*p == 1) {
            result += 1 << shift;
        } else if (*p == 2) {
            result += 2 << shift;
        }
        n++;
        shift += *((s32 *)&data_0214b9d0 + TILESET_NEIGHBOUR_BITS_INDEX);
        p++;
    } while (n < 9);

    return result;
}

/* Refresh the graphic of every open tile of the whole world: sweep (x,y) from
 * (0,0) across the terrain width/height, copy each tile's field query, and
 * re-derive its graphic from terrain when the tile type is open. NOTE (same
 * execution): world_refresh_tiles_near_board_pos runs the identical copy-query
 * / open-tile-test / graphic-write body, only over a small radius instead of
 * the entire map. */
void world_refresh_all_tile_graphics(void *world) {
    s32 get_pos_tile_type();
    u8 tilePos[8];
    u8 queryPos[12];

    init_byte_board_pos(tilePos, 0, 0);
    while (tilePos[BOARD_POS_TILE_Y] < ((u8 *)world)[WORLD_TERRAIN_HEIGHT]) {
        while (tilePos[BOARD_POS_TILE_X] < ((u8 *)world)[WORLD_TERRAIN_WIDTH]) {
            make_global_pos_query(queryPos, tilePos);
            if (get_pos_tile_type(queryPos) == WORLD_TILE_OPEN) {
                world_set_tile_graphic_from_terrain(world, tilePos);
            }
            tilePos[BOARD_POS_TILE_X]++;
        }
        tilePos[BOARD_POS_TILE_X] = 0;
        tilePos[BOARD_POS_TILE_Y]++;
    }
}
