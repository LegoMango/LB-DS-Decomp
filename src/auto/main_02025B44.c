/* 13 functions from 0x02025B44 to 0x020267F8 (main), found by ds-decomp. */
#include "common.h"

/* Draws an entity's field marker on the field canvas with no visibility gate: a wide-kind
 * entity goes straight to field_marker_draw_wide; otherwise the unit's board tile is mapped
 * to canvas coordinates, a marker colour is resolved, and the marker is drawn as a 2x2 block
 * or a single tile per field_marker_uses_2x2_tile.  NOTE (same execution):
 * field_marker_update_gated shares this kind dispatch and draw tail, adding only a
 * visibility/input override gate before the draw. */
M2C_UNK field_marker_update(M2C_UNK fieldView, void *entity, ...) {
    M2C_UNK field_marker_set_highlight_color(M2C_UNK, void *, u8 *);
    M2C_UNK field_marker_draw_wide(M2C_UNK, void *, M2C_UNK);
    M2C_UNK field_marker_draw_tile(M2C_UNK, s32, s32, u8);
    M2C_UNK field_marker_draw_2x2_tile(M2C_UNK, s32, s32, u8);
    s32 field_marker_uses_2x2_tile(void *);
    u8 field_view_floor_to_canvas_coord(s32, s32);
    void *get_unit_board_pos(void *, M2C_UNK);
    u8 pad;
    register void *entityReg asm("r6") = entity;
    register M2C_UNK viewReg asm("r7") = fieldView;
    register s32 canvasX asm("r5");
    register s32 canvasY asm("r4");

    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(entityReg, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY) == FIELD_MARK_KIND_WIDE) {
        return field_marker_draw_wide(viewReg, entityReg, *(&pad + 32));
    }
    canvasX = field_view_floor_to_canvas_coord(viewReg, M2C_FIELD(get_unit_board_pos(entityReg, 0), u8 *, BOARD_POS_TILE_X));
    canvasY = field_view_floor_to_canvas_coord(viewReg, M2C_FIELD(get_unit_board_pos(entityReg, 0), u8 *, BOARD_POS_TILE_Y));
    field_marker_set_highlight_color(viewReg, entityReg, &pad + 32);
    if (field_marker_uses_2x2_tile(entityReg) != 0) {
        return field_marker_draw_2x2_tile(viewReg, canvasX, canvasY, *(&pad + 32));
    }
    return field_marker_draw_tile(viewReg, canvasX, canvasY, *(&pad + 32));
}

/* Gated field-marker update for `entity`: draw its marker only when its tile passes the
 * field-visibility test in field_tile_is_visible, or when an input flag (0/15/30/31) or an
 * active query forces markers to stay visible. If gated off it returns without drawing;
 * otherwise the wide kind (FIELD_MARK_KIND_WIDE) goes straight to the wide-marker drawer
 * and every other kind goes through the full marker update.
 * NOTE (same execution): no byte-identical twin is known. The kind-17 dispatch is shared
 * with field_marker_update (the unconditional marker update), and the visibility/query override
 * prefix is the same one used by effect_tiles_visible / field_get_fow_tile_mask. */
void field_marker_update_gated(M2C_UNK fieldView, void *entity, M2C_UNK color) {
    u8 *getInputFlags();
    M2C_UNK field_marker_draw_wide(M2C_UNK, void *, M2C_UNK);
    void *get_unit_board_pos(void *, M2C_UNK);
    M2C_UNK get_query_state();
    s32 query_state_is_active();
    s32 field_tile_is_visible(s32, u8, u8);
    extern void *g_field_view;
    s32 visibilitySource;
    s32 showMarker;
    void *unitPos;

    visibilitySource = M2C_FIELD(g_field_view, s32 *, 20);
    unitPos = get_unit_board_pos(entity, 0);
    showMarker = field_tile_is_visible(visibilitySource, M2C_FIELD(get_unit_board_pos(entity, 0), u8 *, 4), M2C_FIELD(unitPos, u8 *, 5));
    if ((M2C_FIELD(getInputFlags(), u8 *, 30) != 0) || (*getInputFlags() != 0) || (M2C_FIELD(getInputFlags(), u8 *, 31) != 0) ||
        (M2C_FIELD(getInputFlags(), u8 *, 15) != 0) || (get_query_state(), (query_state_is_active() != 0))) {
        showMarker = 1;
    }
    if (showMarker == 0) {
        return;
    }
    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, 352), void **, 8), u8 *, 92) == FIELD_MARK_KIND_WIDE) {
        field_marker_draw_wide(fieldView, entity, color);
        return;
    }
    field_marker_update(fieldView, entity, color);
}

/*
 * draw_field_cursor_box - draws the field selection cursor: converts the given board
 * tile to canvas coordinates, lazily caches the cursor box size at +2252/+2253,
 * clamps the top-left corner to the canvas clip rectangle and strokes the box
 * with four 4bpp line draws in colour 14.
 * NOTE (same execution): draw_hline_4bpp and draw_vline_4bpp stroke with the same
 * clipped first/last-word algorithm (axes swapped), and field_view_canvas_to_floor_coord /
 * field_view_floor_to_canvas_coord are the same one-byte table lookup on two different tables.
 */
void draw_field_cursor_box(void *self, s16 *tilePos) {
    void vector2f_init_xy(void *, void *, void *);
    void world_fx_to_byte_board_pos(void *, void *);
    u8 field_view_floor_to_canvas_coord(s32, s32);
    void draw_hline_4bpp(void *, s32, s32, s32, s32);
    void draw_vline_4bpp(void *, s32, s32, s32, s32);

    void *canvas;
    s32 cursorX;
    s32 cursorY;
    u8 boardVec[12];
    u8 sizeVec[12];
    u8 tileBytes[8];
    u8 sizeBytes[8];
    s32 fxTileX;
    s32 fxTileY;
    s32 fxSizeW;
    s32 fxSizeH;
    s32 clipMaxY;

    canvas = self;
    fxTileX = (tilePos[2] + 12) << 12;
    fxTileY = (tilePos[3] + 8) << 12;
    vector2f_init_xy(boardVec, &fxTileX, &fxTileY);
    world_fx_to_byte_board_pos(tileBytes, boardVec);
    cursorX = field_view_floor_to_canvas_coord((s32)canvas, tileBytes[BOARD_POS_TILE_X]);
    cursorY = field_view_floor_to_canvas_coord((s32)canvas, tileBytes[BOARD_POS_TILE_Y]);

    if (*(u8 *)((u8 *)canvas + CANVAS_SEL_WIDTH) == 255) {
        fxSizeW = 1015808;
        fxSizeH = 786432;
        vector2f_init_xy(sizeVec, &fxSizeW, &fxSizeH);
        world_fx_to_byte_board_pos(sizeBytes, sizeVec);
        *(u8 *)((u8 *)canvas + CANVAS_SEL_WIDTH) = field_view_floor_to_canvas_coord((s32)canvas, (sizeBytes[BOARD_POS_TILE_X] + 1) & 255);
        *(u8 *)((u8 *)canvas + CANVAS_SEL_HEIGHT) = field_view_floor_to_canvas_coord((s32)canvas, sizeBytes[BOARD_POS_TILE_Y]);
    }

    if (cursorX + *(u8 *)((u8 *)canvas + CANVAS_SEL_WIDTH) > *(u8 *)((u8 *)canvas + CANVAS_CLIP_XMAX)) {
        cursorX = (*(u8 *)((u8 *)canvas + CANVAS_CLIP_XMAX) + 1 - *(u8 *)((u8 *)canvas + CANVAS_SEL_WIDTH)) & 255;
    }
    clipMaxY = *(u8 *)((u8 *)canvas + CANVAS_CLIP_YMAX);
    if (cursorY + *(u8 *)((u8 *)canvas + CANVAS_SEL_HEIGHT) > clipMaxY) {
        cursorY = (clipMaxY + 1 - *(u8 *)((u8 *)canvas + CANVAS_SEL_HEIGHT)) & 255;
    }

    if ((u32)cursorX < *(u8 *)((u8 *)canvas + CANVAS_CLIP_XMIN)) {
        cursorX = *(u8 *)((u8 *)canvas + CANVAS_CLIP_XMIN);
    }
    if ((u32)cursorY < *(u8 *)((u8 *)canvas + CANVAS_CLIP_YMIN)) {
        cursorY = *(u8 *)((u8 *)canvas + CANVAS_CLIP_YMIN);
    }

    draw_hline_4bpp(canvas, cursorX, cursorY, *(u8 *)((u8 *)canvas + CANVAS_SEL_WIDTH), 14);
    draw_hline_4bpp(canvas, cursorX, (cursorY + *(u8 *)((u8 *)canvas + CANVAS_SEL_HEIGHT) - 1) & 255, *(u8 *)((u8 *)canvas + CANVAS_SEL_WIDTH), 14);
    draw_vline_4bpp(canvas, cursorX, cursorY, *(u8 *)((u8 *)canvas + CANVAS_SEL_HEIGHT), 14);
    draw_vline_4bpp(canvas, (cursorX + *(u8 *)((u8 *)canvas + CANVAS_SEL_WIDTH) - 1) & 255, cursorY, *(u8 *)((u8 *)canvas + CANVAS_SEL_HEIGHT), 14);
}

/* Linker tail-call thunk: forwards to field_floor_palette_init without touching
 * argument registers (a bare ldr r12 / bx r12 tail branch).  It serves as an
 * alternate entry point for the field palette effect task.
 * SAME EXECUTION: fx_add and catalog_object_resolve are the same parameterless
 * tail-call thunks (identical ldr/bx shape, different jump target). */
void field_floor_palette_init_thunk(void) {
    M2C_UNK field_floor_palette_init();
    field_floor_palette_init();
}

/* Populate the field view's allocated effect buffer from the scene's per-row patterns:
 * each of the 12 board rows (512-byte source stride) has its first eight four-byte
 * words written into all 12 columns and 8 frame slots of the effect's word grid
 * (column stride 4, frame stride 64). `sceneInfo` is unused by this copy.
 * NOTE (same execution): no byte-identical twin is known; this is the only
 * row-pattern replication in the field-view setup. */
void field_view_copy_scene_patterns(s32 scenePatterns, s32 sceneInfo, s32 effectBuffer) {
    void msl_memcpy(s32, s32, s32); /* shared halfword-aware byte copy (memcpy) */
    s32 row;
    s32 rowOffset;
    s32 dst;
    s32 src;
    s32 srcPtr;
    s32 dstPtr;
    s32 col;
    s32 frame;
    s32 colOffset;
    s32 dstRow;
    s32 firstFrame;

    src = scenePatterns;
    row = 0;
    dst = effectBuffer;
    rowOffset = 0;
    firstFrame = 0;
    do {
        col = 0;
        srcPtr = src + rowOffset;
        colOffset = 0;
        dstRow = dst + rowOffset;
        do {
            frame = firstFrame;
            dstPtr = dstRow + colOffset;
            do {
                msl_memcpy(srcPtr, dstPtr, 4);
                frame++;
                dstPtr += 64;
                srcPtr += 4;
            } while (frame < 8);
            col += 8;
            colOffset += 4;
        } while (col < 96);
        row += 8;
        rowOffset += 512;
    } while (row < 96);
}

/* Note: this function has the same execution as the original. */
#pragma opt_common_subs off
/* One-time palette setup for a field view: copy the floor-category template into
 * the working palette, select the layer's graphics table, tint up to three slots
 * from the team's item colours, stage the palette for upload and set the ready
 * flag. The template copy and the staging call are shared with other subsystems
 * (same execution); no twin of the whole setup exists. */
int field_floor_palette_init(s32 field_view) {
    s32 get_floor_category(s32);
    void msl_memcpy(s32, s32, s32);
    s32 script_info_menu_get_active(void);
    s32 sim_team_get_id(s32);
    s32 palette_cycle_stage(s32, s32);
    extern void *g_current_floor;
    extern u8 g_floor_palette_templates[], g_field_palette_work[], g_floor_layer_buffer_0[], g_draw_layer[], g_floor_layer_buffer_1[], g_floor_layer_buffer_2[],
        g_item_ref_list[], g_floor_item_color_table[];
    register s32 *item_refs;
    register s32 item_state;
    register s32 i;
    register u16 *color_table;
    register s32 floor_category;
    register s32 view = field_view;
    register s32 item_count;
    if (*(u8 *)(view + FIELD_VIEW_PALETTE_READY))
        return *(u8 *)(view + FIELD_VIEW_PALETTE_READY);
    floor_category = get_floor_category((s32)g_current_floor);
    msl_memcpy((s32)(g_floor_palette_templates + floor_category * FLOOR_PALETTE_BYTES), (s32)g_field_palette_work, FLOOR_PALETTE_BYTES);
    switch (floor_category) {
    case 0: *(s32 *)(g_draw_layer + 4) = (s32)g_floor_layer_buffer_0; break;
    case 1: *(s32 *)(g_draw_layer + 4) = (s32)g_floor_layer_buffer_1; break;
    case 2: *(s32 *)(g_draw_layer + 4) = (s32)g_floor_layer_buffer_2; break;
    default: *(s32 *)(g_draw_layer + 4) = (s32)g_floor_layer_buffer_0; break;
    }
    item_refs = *(s32 **)g_item_ref_list;
    item_state = script_info_menu_get_active();
    item_count = item_refs[3];
    if (item_count >= FLOOR_ITEM_COLOR_MAX) item_count = FLOOR_ITEM_COLOR_MAX;
    i = 0;
    if (item_count > 0) {
        color_table = (u16 *)(g_floor_item_color_table + floor_category * FLOOR_ITEM_TABLE_STRIDE);
        do {
            ((u16 *)g_field_palette_work)[i + FLOOR_ITEM_COLOR_SLOTS] = color_table[*(s32 *)(item_state + sim_team_get_id(((s32 *)item_refs[2])[i]) * 4 + ITEM_STATE_COLOR_OFF)];
            i++;
        } while (i < item_count);
    }
    palette_cycle_stage((s32)g_field_palette_work, 9);
    *(u8 *)(view + FIELD_VIEW_PALETTE_READY) = 1;
    return 1;
}
#pragma optimization_level 3
/* Note: this function has the same execution as the original. The only remaining diff is MWCC's
 * argument-evaluation order before the second effect_alloc call: the target loads &g_field_view_resource_bank
 * into r1 before arg1+16 into r0, while MWCC loads the input first. These loads are independent,
 * so behaviour is identical; no C form changes the compiler's order here. */
void func_02026084(void *arg0, void *arg1) {
    void field_map_effect_free_direct_effects(void);
    void func_02026744();
    s32 func_0204c6e4(s32, void *, s32);
    void func_02025ea8(s32, s32, s32);
    void func_0211069c(void *, s32, s32);
    void func_02027374(void *);
    extern void data_02143eac;
    s32 temp;

    field_map_effect_free_direct_effects();
    func_02026744(arg0);
    M2C_FIELD(arg0, s32 *, 104) = func_0204c6e4(M2C_FIELD(arg1, s32 *, 16), &data_02143eac, 1042);
    func_02025ea8(M2C_FIELD(arg1, s32 *, 20), M2C_FIELD(arg1, s32 *, 16), M2C_FIELD(arg0, s32 *, 104));
    M2C_FIELD(arg0, s32 *, 132) = func_0204c6e4(M2C_FIELD(arg1, s32 *, 16), &data_02143eac, 1045);
    temp = M2C_FIELD(arg1, s32 *, 16);
    M2C_FIELD(arg0, s32 *, 136) = temp;
    func_0211069c((void *)M2C_FIELD(arg0, s32 *, 132), 0, temp);
    {
        u8 *p = (u8 *)M2C_FIELD(arg0, s32 *, 132) + 6176;
        s32 count = 0, offset = 0;
        do {
            p[count] = (u8)(count + offset);
            ++count;
            offset += 16;
        } while (count < 32);
    }
    {
        u8 *p = (u8 *)M2C_FIELD(arg0, s32 *, 132) + 416;
        s32 count = 0;
        do {
            p[count] = (u8)255;
            ++count;
        } while (count < 32);
    }
    M2C_FIELD(arg0, u8 *, 180) = 0;
    M2C_FIELD(arg0, u8 *, 2274) = 1;
    if (M2C_FIELD(arg0, u8 *, 140)) {
        func_02027374(arg0);
        M2C_FIELD(arg0, u8 *, 140) = 0;
    }
}
#pragma optimization_level reset
/* Convert a canvas grid coordinate to the matching floor coordinate by reading the
 * byte LUT built by field_view_build_coord_luts; the field-view argument is unused.
 * NOTE (same execution): field_view_floor_to_canvas_coord is the same one-byte LUT
 * read on the inverse table. */
u8 field_view_canvas_to_floor_coord(s32 self, s32 canvasCoord) {
    extern u8 g_field_canvas_to_floor_lut[];
    return g_field_canvas_to_floor_lut[canvasCoord];
}

/* Convert a board/floor tile coordinate to the field view's canvas coordinate by reading the
 * precomputed floor->canvas scaling table (built by field_view_build_coord_luts).  The fieldView
 * argument is unused by the lookup.  NOTE (same execution): field_view_canvas_to_floor_coord is
 * the same one-byte LUT read, on the inverse table. */
u8 field_view_floor_to_canvas_coord(s32 fieldView, s32 floorCoord) {
    extern u8 g_field_floor_to_canvas_lut[];
    return g_field_floor_to_canvas_lut[floorCoord];
}

#pragma scheduling off
/* Refresh the field view's 96x96 tile-type bit grid: for each reference canvas row selected
 * by the rolling cursor (four rows per call, or all 96 when the dirty flag is set), test the
 * floor tile at every canvas column against the reference row and set/clear that column's bit
 * in the row's mask. Columns sharing a floor row reuse one tile-type test.
 * NOTE (same execution): field_view_canvas_to_floor_coord and field_view_floor_to_canvas_coord are the same
 * one-byte LUT read on the two inverse tables (see draw_field_cursor_box); bit_array2_d_set_bit is
 * the shared bit-grid setter. */
void field_view_update_tile_type_mask(void *self) {
    u32 isTypeOne, evaluated;
    u8 rowsToRefresh, refFloorRow, lastFloorRow, floorRow, refRow, col, pass;
    rowsToRefresh = 4;
    if (*((u8 *)self + FIELD_VIEW_TILETYPE_DIRTY) != 0) {
        *((u8 *)self + FIELD_VIEW_TILETYPE_DIRTY) = 0;
        rowsToRefresh = FIELD_VIEW_TILETYPE_COLS;
    }
    for (pass = 0; pass < rowsToRefresh; pass++) {
        refRow = *((u8 *)self + FIELD_VIEW_TILETYPE_ROW);
        refFloorRow = field_view_canvas_to_floor_coord((s32)self, refRow);
        lastFloorRow = FIELD_VIEW_TILETYPE_SENTINEL;
        evaluated = 0;
        for (col = 0; col < FIELD_VIEW_TILETYPE_COLS; col++) {
            floorRow = field_view_canvas_to_floor_coord((s32)self, col);
            if (lastFloorRow != floorRow)
                evaluated = 0;
            if (evaluated == 0) {
                isTypeOne = field_view_tile_type_is_one(self, floorRow, refFloorRow);
                lastFloorRow = floorRow;
                evaluated = 1;
            }
            bit_array2_d_set_bit((u8 *)self + 108, col, refRow, isTypeOne);
        }
        *((u8 *)self + FIELD_VIEW_TILETYPE_ROW) += 1;
        if (*((u8 *)self + FIELD_VIEW_TILETYPE_ROW) == FIELD_VIEW_TILETYPE_COLS)
            *((u8 *)self + FIELD_VIEW_TILETYPE_ROW) = 0;
    }
}
#pragma scheduling reset
void func_02026298(void *arg0) {
    void floor_get_width(void *);
    void floor_get_height(void *);
    u16 field_view_tilemap_entry(void *, s32, s32);
    void field_view_tilemap_cell_hook(void *, void *);
    void clean_invalidate_dcache_range(void *, s32);
    s32 display_object_size12_functor_acquire(s32, void *, s32);
    s32 vram_transfer_functor_impl_init(s32, void *, s32);
    void display_object_register(s32, s32, void *, s32, s32, s32, s32);
    void *canvas_get_row(void *, s32);
    void canvas_mark_dirty(void *, void *);
    extern void *g_current_floor;
    extern void g_field_view_resource_bank;

    volatile s32 row_offset;
    u32 max_x_plus7;
    u32 max_y;
    u32 min_x;
    u32 max_x;
    u32 max_y_plus7_div8;
    u32 max_x_div8;
    u16 tile_val;
    u32 min_y;
    u16 *grid_base;
    u32 counter;
    u16 *row_ptr;
    s32 col;
    u16 *cell_ptr;
    s32 row;
    u32 y;
    u32 mask1;
    u32 val1;
    u32 mask2;
    u32 val2;
    s32 dfc_res;
    u32 min_x_div8;
    u32 min_y_div8;

    floor_get_width(g_current_floor);
    floor_get_height(g_current_floor);

    max_x = *(u8 *)((u8 *)arg0 + 2268);
    max_y = *(u8 *)((u8 *)arg0 + 2269);
    min_y = *(u8 *)((u8 *)arg0 + 2261);
    min_x = *(u8 *)((u8 *)arg0 + 2260);

    min_y_div8 = min_y >> 3;
    max_y_plus7_div8 = (max_y + 7) >> 3;
    min_x_div8 = min_x >> 3;
    max_x_plus7 = max_x + 7;
    max_x_div8 = max_x >> 3;

    if (*(volatile u8 *)((u8 *)arg0 + 188) != *(volatile u8 *)((u8 *)arg0 + 2260) ||
        *(volatile u8 *)((u8 *)arg0 + 189) != *(volatile u8 *)((u8 *)arg0 + 2261) ||
        *(volatile u8 *)((u8 *)arg0 + 196) != *(volatile u8 *)((u8 *)arg0 + 2268) ||
        *(volatile u8 *)((u8 *)arg0 + 197) != *(volatile u8 *)((u8 *)arg0 + 2269))
    {
        counter = 0;
        tile_val = field_view_tilemap_entry(arg0, 9, 13);
        row = counter;
        row_offset = row;
        grid_base = (u16 *)((u8 *)arg0 + 200);
        for (row = 0; row < 12; row++) {
            row_ptr = row_offset + grid_base;
            cell_ptr = row_ptr;
            for (col = 0; col < 12; col++) {
                if (row < min_y_div8 || row >= max_y_plus7_div8 || col < min_x_div8 || col >= (max_x_plus7 >> 3)) {
                    field_view_tilemap_cell_hook(arg0, cell_ptr);
                    row_ptr[col] = tile_val;
                } else {
                    field_view_tilemap_cell_hook(arg0, cell_ptr);
                    row_ptr[col] = field_view_tilemap_entry(arg0, 9, counter);
                    counter = (counter + 1) & 255;
                }
                cell_ptr++;
            }
            counter = (counter + 4) & 255;
            row_offset += 32;
        }

        clean_invalidate_dcache_range((u8 *)arg0 + 200, 2048);
        dfc_res = display_object_size12_functor_acquire(12, &g_field_view_resource_bank, 1262);
        if (dfc_res != 0) {
            dfc_res = vram_transfer_functor_impl_init(dfc_res, &g_field_view_resource_bank, 1262);
        }
        display_object_register(38, 0, (u8 *)arg0 + 200, 2048, 0, dfc_res, 0);

        y = min_y_div8 << 3;
        if (min_y > (min_y_div8 << 3)) {
            void *clear_ptr;
            u32 count;
            u32 x;
            count = (max_x_plus7 >> 3) - min_x_div8;
            for (; y < min_y; y++) {
                clear_ptr = (void *)((u8 *)canvas_get_row(arg0, y) + (min_x_div8 << 5));
                for (x = 0; x < count; x++) {
                    canvas_mark_dirty(arg0, clear_ptr);
                    *(u32 *)clear_ptr = -1;
                    clear_ptr = (u8 *)clear_ptr + 32;
                }
            }
        }

        y = max_y;
        if (y < (max_y_plus7_div8 << 3)) {
            void *clear_ptr;
            u32 count;
            u32 x;
            count = (max_x_plus7 >> 3) - min_x_div8;
            for (; y < (max_y_plus7_div8 << 3); y++) {
                clear_ptr = (void *)((u8 *)canvas_get_row(arg0, y) + (min_x_div8 << 5));
                for (x = 0; x < count; x++) {
                    canvas_mark_dirty(arg0, clear_ptr);
                    *(u32 *)clear_ptr = -1;
                    clear_ptr = (u8 *)clear_ptr + 32;
                }
            }
        }

        *(u8 *)((u8 *)arg0 + 188) = *(u8 *)((u8 *)arg0 + 2260);
        *(u8 *)((u8 *)arg0 + 189) = *(u8 *)((u8 *)arg0 + 2261);
        *(u8 *)((u8 *)arg0 + 196) = *(u8 *)((u8 *)arg0 + 2268);
        *(u8 *)((u8 *)arg0 + 197) = *(u8 *)((u8 *)arg0 + 2269);
    }

    mask1 = 0;
    val1 = 0;
    switch (min_x & 7) {
    case 0:
        mask1 = -1;
        break;
    case 1:
        val1 = 15;
        mask1 = val1 - 31;
        break;
    case 2:
        mask1 = -256;
        val1 = 255;
        break;
    case 3:
        mask1 = -4096;
        val1 = 4095;
        break;
    case 4:
        val1 = 65535;
        mask1 = val1 << 16;
        break;
    case 5:
        val1 = 0xFFFFF;
        mask1 = val1 << 20;
        break;
    case 6:
        val1 = ~0xFF000000;
        mask1 = 0xFF000000;
        break;
    case 7:
        val1 = 0x0FFFFFFF;
        mask1 = 0xF0000000;
        break;
    }

    mask2 = 0;
    val2 = 0;
    switch (max_x & 7) {
    case 0:
        val2 = -16;
        mask2 = 15;
        break;
    case 1:
        val2 = -256;
        mask2 = 255;
        break;
    case 2:
        val2 = -4096;
        mask2 = 4095;
        break;
    case 3:
        val2 = -0x10000;
        mask2 = 65535;
        break;
    case 4:
        val2 = -0x100000;
        mask2 = 0xFFFFF;
        break;
    case 5:
        val2 = 0xFF000000;
        mask2 = ~0xFF000000;
        break;
    case 6:
        val2 = 0xF0000000;
        mask2 = 0x0FFFFFFF;
        break;
    case 7:
        mask2 = -1;
        break;
    }

    while (min_y <= max_y) {
        void *r8_row = canvas_get_row(arg0, min_y);
        canvas_mark_dirty(arg0, (void *)((u8 *)r8_row + (min_x_div8 << 5)));
        {
            u32 *min_cell = (u32 *)((u8 *)r8_row + (min_x_div8 << 5));
            *min_cell = (*min_cell & mask1) | val1;
        }
        canvas_mark_dirty(arg0, (void *)((u8 *)r8_row + (max_x_div8 << 5)));
        {
            u32 *max_cell = (u32 *)((u8 *)r8_row + (max_x_div8 << 5));
            *max_cell = (*max_cell & mask2) | val2;
        }
        min_y++;
    }
}

#pragma optimization_level 3
/* Build the field view's two canvas<->floor coordinate LUTs for the current floor:
 * g_field_canvas_to_floor_lut[c] = c*(width-1)/95 for c in 0..95 (slot 96 holds the
 * raw width), and g_field_floor_to_canvas_lut[f] = f*95/(width-1) for f in 0..width-1.
 * The floor height is read but unused. NOTE (same execution):
 * field_view_canvas_to_floor_coord and field_view_floor_to_canvas_coord are the same
 * one-byte LUT read on these two inverse tables. */
void field_view_build_coord_luts(void) {
    s32 s32_divmod(s32, s32);
    extern void *g_current_floor; extern u8 g_field_canvas_to_floor_lut[], g_field_floor_to_canvas_lut[];
    s32 floorWidth, floorCol; u8 *canvasCoord; s32 dest, step;
    s32 canvasCol, accum; u8 *floorPtr; s32 stride;
    floorWidth = (s32)floor_get_width(g_current_floor);
    floor_get_height(g_current_floor);
    canvasCol = 0; floorPtr = g_field_canvas_to_floor_lut; accum = canvasCol; stride = floorWidth - 1;
    for (; canvasCol < FIELD_VIEW_COORD_CANVAS_COLS; canvasCol++, floorPtr++) {
        *floorPtr = accum / FIELD_VIEW_COORD_CANVAS_MAX;
        accum += stride;
    }
    g_field_canvas_to_floor_lut[FIELD_VIEW_COORD_CANVAS_COLS] = floorWidth;
    floorCol = 0;
    if (floorWidth <= 0) return;
    dest = (s32)g_field_floor_to_canvas_lut; canvasCoord = (u8 *)floorCol; step = floorWidth - 1;
    do { *(u8 *)dest = s32_divmod((s32)canvasCoord, step); dest++; canvasCoord += FIELD_VIEW_COORD_CANVAS_MAX; floorCol++; } while (floorCol < floorWidth);
}
/* No-op field-view hook: the field-view update (func_020267f8) calls it once with
 * the view pointer, but it ignores the argument and returns 0; the result is
 * discarded. SAME EXECUTION as other zero-returning stubs, e.g.
 * mission_base_load_flag / mission_base_save_flag. */
s32 func_020267f0(void *fieldView) {
    (void)fieldView;
    return 0;
}

