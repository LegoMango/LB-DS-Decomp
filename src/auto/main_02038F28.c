/* 19 functions from 0x02038F28 to 0x02039EE8 (main), found by ds-decomp. */
#include "common.h"

extern M2C_UNK g_current_floor;
extern void *g_field_view;
extern M2C_UNK g_world_view_selection_scratch;
extern M2C_UNK selected_positions;
extern M2C_UNK field_visibility_grid;

static inline BOOL compare_buffers(u8 *source, u8 *dest, u32 size) {
    u32 i;
    if (source != NULL && dest == NULL) {
        return FALSE;
    }
    if (source == NULL && dest != NULL) {
        return FALSE;
    }
    for (i = 0; i < size; i++) {
        if (source[i] != dest[i]) {
            return FALSE;
        }
    }
    return TRUE;
}

/* Converts the field scene's one-screen (256x192) view rectangle into two
 * ByteBoardPos corners via world_fx_to_byte_board_pos: the min corner is backed
 * off one tile (clamped at zero), the max corner forward by one column and three
 * rows, then clamped to the floor tile limits.  NOTE (same execution): no
 * byte-for-byte twin of the whole computation exists; the fixed-point-vector ->
 * board-tile conversion is shared with every other field query box. */
void field_scene_query_box_corners(void *view, u8 *outMin, u8 *outMax) {
    u8 minVec[12];
    u8 minTile[8];
    u8 maxVec[12];
    u8 maxTile[8];
    s32 minXFx;
    s32 minYFx;
    s32 maxXFx;
    s32 maxYFx;
    u8 w;
    u8 h;
    u8 tileX;
    u8 tileY;

    w = floor_get_width(g_current_floor) - 1;
    h = floor_get_height(g_current_floor) - 1;
    minXFx = *(s16 *)((char *)view + FIELD_VIEW_ORIGIN_X) << 12;
    minYFx = *(s16 *)((char *)view + FIELD_VIEW_ORIGIN_Y) << 12;
    vector2f_init_xy(minVec, &minXFx, &minYFx);
    world_fx_to_byte_board_pos(minTile, minVec);
    tileY = minTile[BOARD_POS_TILE_Y] == 0 ? 0 : minTile[BOARD_POS_TILE_Y] - FIELD_QUERY_MIN_PAD;
    tileX = minTile[BOARD_POS_TILE_X] == 0 ? 0 : minTile[BOARD_POS_TILE_X] - FIELD_QUERY_MIN_PAD;
    outMin[BOARD_POS_TILE_X] = tileX;
    outMin[BOARD_POS_TILE_Y] = tileY;
    maxXFx = (*(s16 *)((char *)view + FIELD_VIEW_ORIGIN_X) + FIELD_QUERY_SCREEN_W) << 12;
    maxYFx = (*(s16 *)((char *)view + FIELD_VIEW_ORIGIN_Y) + FIELD_QUERY_SCREEN_H) << 12;
    vector2f_init_xy(maxVec, &maxXFx, &maxYFx);
    world_fx_to_byte_board_pos(maxTile, maxVec);
    tileY = maxTile[BOARD_POS_TILE_Y] + FIELD_QUERY_MAX_ROW_PAD < w ? maxTile[BOARD_POS_TILE_Y] + FIELD_QUERY_MAX_ROW_PAD : w;
    tileX = maxTile[BOARD_POS_TILE_X] + FIELD_QUERY_MAX_COL_PAD < h ? maxTile[BOARD_POS_TILE_X] + FIELD_QUERY_MAX_COL_PAD : h;
    outMax[BOARD_POS_TILE_X] = tileX;
    outMax[BOARD_POS_TILE_Y] = tileY;
}

/* Sets the field view origin from a point's x/y, flagging the origin dirty only
 * when it actually changes. The point is a FieldViewPoint (s16 x/y at +4/+6).
 * NOTE (same execution): no byte-identical twin of this whole function is known;
 * field_set_origin_from_stored_pos ends in the same origin-store tail. */
void field_set_origin(void *fieldState, FieldViewPoint *point) {
    if ((M2C_FIELD(fieldState, s16 *, FIELD_ORIGIN_X) == point->x) &&
        (M2C_FIELD(fieldState, s16 *, FIELD_ORIGIN_Y) == point->y)) {

    } else {
        M2C_FIELD(fieldState, u8 *, FIELD_ORIGIN_DIRTY) = 1;
    }
    M2C_FIELD(fieldState, s16 *, FIELD_ORIGIN_X) = (s16)point->x;
    M2C_FIELD(fieldState, s16 *, FIELD_ORIGIN_Y) = (s16)point->y;
}

/* Clamps a field-view point (FieldViewPoint, s16 x/y at +4/+6) to the board's
 * walkable origin range: the target ByteBoardPos is copied into the point, the
 * field scene's min/max tile bounds (+336/+344) become Q12 pixel vectors, the
 * max vector is nudged one tile forward and pulled back by the view margin
 * entirely in place, and x/y are clamped to [min, max] in tile-pixel units.
 * NOTE (same execution): fx_add_q12/fx_sub_q12 are the shared Q12 add/sub helpers
 * (fx_sub_q12 is byte-identical to fx_sub_q12_alt); board_pos_copy and
 * board_pos_to_fx install the shared ByteBoardPos vtable used everywhere. */
void field_clamp_point_to_board(void *point, void *fieldScene, void *target) {
    void fx_add_q12(s32 *, s32 *, s32);
    void board_pos_to_fx(void *, void *);
    void fx_sub_q12(s32 *, s32 *, s32);
    void board_pos_copy(void *, void *);
    s32 minBoundFx[3];
    s32 maxBoundFx[3];
    s32 maxXPlusTile;
    s32 maxYPlusTile;
    s32 maxXMargin;
    s32 maxYMargin;

    board_pos_copy(point, target);
    board_pos_to_fx(minBoundFx, fieldScene + FIELD_BOARD_MIN_BOUNDS);
    board_pos_to_fx(maxBoundFx, fieldScene + FIELD_BOARD_MAX_BOUNDS);
    fx_add_q12(&maxXPlusTile, &maxBoundFx[1], FIELD_TILE_W);
    fx_add_q12(&maxYPlusTile, &maxBoundFx[2], FIELD_TILE_H);
    fx_sub_q12(&maxXMargin, &maxBoundFx[1], FIELD_VIEW_MAX_MARGIN_X);
    fx_sub_q12(&maxYMargin, &maxBoundFx[2], FIELD_VIEW_MAX_MARGIN_Y);
    if (((FieldViewPoint *)point)->x > (maxBoundFx[1] >> 12)) {
        ((FieldViewPoint *)point)->x = maxBoundFx[1] >> 12;
    }
    if (((FieldViewPoint *)point)->y > (maxBoundFx[2] >> 12)) {
        ((FieldViewPoint *)point)->y = maxBoundFx[2] >> 12;
    }
    if (((FieldViewPoint *)point)->x < (minBoundFx[1] >> 12)) {
        ((FieldViewPoint *)point)->x = minBoundFx[1] >> 12;
    }
    if (((FieldViewPoint *)point)->y < (minBoundFx[2] >> 12)) {
        ((FieldViewPoint *)point)->y = minBoundFx[2] >> 12;
    }
}

void fx_sub_q12(s32 *out, s32 *value, s32 wholeUnits) {
    s32 difference;

    /* Subtract a whole-unit amount shifted into Q12 from the in-place accumulator
     * and mirror the new value into out. NOTE (same execution): byte-identical to
     * fx_sub_q12_alt (main_0200D504.c); both share this write-back/mirror shape,
     * while fx_sub_q12_ptr takes a Q12 pointer instead of a shifted integer. */
    difference = *value - (wholeUnits << FX_Q12_SHIFT);
    *value = difference;
    *out = difference;
}

void func_02039148(void *arg0) {
    void field_mark_bg0_dirty(void *);
    void vector2u8_init(void *);
    void func_020882bc(void *, void *, void *);
    void pos_list_init(void *, s32);
    s32 pos_list_count(void *);
    void *pos_list_get_ref(void *, s32);
    void *get_entity_at_query_pos(void *);
    void pos_list_push(void *, void *);
    s32 get_entity_at_queried_pos(void *);
    void gx_cmd_enqueue(s32, void *, s32);
    void gx_emit_flags_set(s32);
    void field_scene_draw_unit_overlays(void *, void *);
    void field_scene_draw_direction_sprites(void *, void *);
    void field_scene_draw_status_icons(void *, void *);
    void func_0203d6d0(void *);
    void func_02039fb4(void *);
    void func_020ef144(void *);

    register u8 *r4 = (u8 *)g_field_view;
    register s32 i;
    register s32 j;

    void *v;
    s32 unit;
    s32 __repair_phase_unit;
    u8 *item;
    u32 *state;

    u32 sp5c[16];
    u32 sp1c[16];
    u32 sp14[2];
    u32 spC[2];
    u32 sp8[1];
    u32 sp4[1];
    u8 sp0[4];

    if (r4[36] != 0) {
        field_mark_bg0_dirty(arg0);
    }
    vector2u8_init(sp14);
    vector2u8_init(spC);
    field_scene_query_box_corners(arg0, (u8 *)sp14, (u8 *)spC);
    pos_list_init(sp5c, 1);
    func_020882bc(sp5c, sp14, spC);
    pos_list_init(sp1c, 1);

    i = 0;
    if (pos_list_count(sp5c) > 0) {
        do {
            item = (u8 *)pos_list_get_ref(sp5c, i);
            *(Vec2b *)sp0 = *(Vec2b *)item;
            v = get_entity_at_query_pos(sp0);
            if (v != NULL) {
                if (((s32 (*)(void *))(*(void ***)v)[3])(v) != 0) {
                    pos_list_push(sp1c, sp0);
                }
                unit = get_entity_at_queried_pos(sp0);
                if (unit != 0) {
                    *(u8 *)(unit + 113) = 0;
                }
            }
            i++;
        } while (i < pos_list_count(sp5c));
    }

    sp8[0] = 1;
    gx_cmd_enqueue(16, sp8, 1);
    gx_cmd_enqueue(17, 0, 0);
    gx_emit_flags_set(15);
    gx_cmd_enqueue(21, 0, 0);

    for (j = 0; j < *(s32 *)((u8 *)&g_world_view_selection_scratch + 8); j++) {
        unit = get_entity_at_queried_pos(*(u8 **)((u8 *)&g_world_view_selection_scratch + 4) + j * 2);
        if (unit != 0) {
            *(u8 *)(unit + 113) = 1;
        }
    }

    for (i = 0; i < *(s32 *)((u8 *)&selected_positions + 8); i++) {
        __repair_phase_unit = get_entity_at_queried_pos(*(u8 **)((u8 *)&selected_positions + 4) + i * 2);
        if (__repair_phase_unit != 0) {
            *(u8 *)(__repair_phase_unit + 113) = 1;
        }
    }

    sp4[0] = 1;
    gx_cmd_enqueue(18, sp4, 1);
    field_scene_draw_unit_overlays(arg0, sp1c);
    field_scene_draw_direction_sprites(arg0, sp1c);
    field_scene_draw_status_icons(arg0, sp1c);
    func_0203d6d0(arg0);

    if (*(u8 *)((u8 *)arg0 + 103) == 0 && r4[36] == 0 && *(u8 *)((u8 *)arg0 + 352) == 0) {
        state = (u32 *)&field_visibility_grid;
        item = *(u8 **)((u8 *)arg0 + 372);
        if (compare_buffers((u8 *)state[4], item, state[1] * state[3])) {
            goto cleanup;
        }
    }

    if (*(u8 *)((u8 *)arg0 + 416) == 0 && *(s32 *)((u8 *)arg0 + 428) == 2) {
        func_02039fb4(arg0);
        *(u8 *)((u8 *)arg0 + 103) = 1;
    }

cleanup:
    func_020ef144(sp1c);
    func_020ef144(sp5c);
}

/*
 * Likely name: field_object_update
 * Per-frame tick for a field/overworld map object: applies pending movement
 * (flag +92) and redraws the map, lazily creates the arrow-highlight object
 * and toggles the +105 flag from the highlight's stored tile coordinates,
 * clears a tile rectangle when +106 is set, scans the global entity registry
 * to spawn highlight effects for marked entities (+4) and to note visible
 * ones, then runs the dialog/tile-effect passes and bumps the frame counter.
 *
 * The three "if (!cursor) effect_alloc(16, ..., 33); drag_manager_init()" blocks
 * have the same execution; they are kept separate to preserve the original
 * statement shape. The final field_set_visible_unit_orientations and field_refresh_visible_unit_direction_overlay_bounds calls also have
 * the same execution - their bodies are identical except for one helper each.
 */
void func_0203942c(void *field_obj, void *unused1, void *unused2, void *unused3) {
    void field_apply_pending_origin(void *);
    void func_020267f8(void *);
    void *effect_alloc(s32, s32 *, s32);
    void *drag_manager_init(void);
    void field_map_refresh(void *);
    void draw_field_map_blocked_cells(void *);
    void item_anim_group_effect_create(void *, void *, void *);
    s32 unit_get_hint_level(void *);
    s32 get_unit_board_pos(void *, s32);
    void copy_byte_board_pos(void *, s32);
    void func_0203d538(void *);
    void field_set_visible_unit_orientations(void *);
    void field_refresh_visible_unit_direction_overlay_bounds(void *);
    void menu_flush_deferred_row_text(void *);
    extern void *g_drag_manager;
    extern s32 data_02144c2c;
    extern void *g_entity_manager;
    extern void *g_field_scene_shared_effect;
    extern void *g_game_state_root;
    extern s32 g_field_holder;
    u8 *obj = field_obj;
    void *cursor;
    void *registry;
    s32 index, entity, count, value;
    u8 cursor_pos[8];
    if (obj[92])
        field_apply_pending_origin(field_obj);
    func_020267f8(*(void **)(obj + 52));
    if (!g_drag_manager) {
        cursor = effect_alloc(16, &data_02144c2c, 33);
        if (cursor)
            cursor = drag_manager_init();
        g_drag_manager = cursor;
    }
    cursor = g_drag_manager;
    if (*(u8 *)((u8 *)cursor + 4) && *(u8 *)((u8 *)cursor + 5)) {
        if (!obj[120] && !obj[107]) {
            if (!cursor) {
                cursor = effect_alloc(16, &data_02144c2c, 33);
                if (cursor)
                    cursor = drag_manager_init();
                g_drag_manager = cursor;
            }
            if (!g_drag_manager) {
                cursor = effect_alloc(16, &data_02144c2c, 33);
                if (cursor)
                    cursor = drag_manager_init();
                g_drag_manager = cursor;
            }
            obj[105] = 1;
        }
    } else if (obj[105]) {
        if (!obj[120] && !obj[107])
            field_map_refresh(field_obj);
        obj[105] = 0;
    }
    if (obj[106])
        draw_field_map_blocked_cells(field_obj);
    registry = g_entity_manager;
    obj[352] = 0;
    index = 0;
    if (*(s32 *)((u8 *)registry + 12) > 0) {
        index = 0;
        do {
            entity = ((s32 *)*(u32 *)((u8 *)registry + 8))[index];
            if (entity) {
                if (*(u8 *)(entity + 4)) {
                    item_anim_group_effect_create(g_field_scene_shared_effect, (void *)(entity + 4), (void *)entity);
                    *(u8 *)(entity + 4) = 0;
                }
                if (unit_get_hint_level((void *)entity)) {
                    value = get_unit_board_pos((void *)entity, 0);
                    copy_byte_board_pos(cursor_pos, value);
                    obj[352] = 1;
                    obj[353] = 1;
                }
            }
            index++;
        } while (index < *(s32 *)((u8 *)registry + 12));
    }
    if (obj[352] == 0 && obj[353] != 0) {
        index = 0;
        obj[353] = 0;
        obj[352] = 1;
        if (*(s32 *)((u8 *)registry + 12) > 0) {
            do {
                entity = ((s32 *)*(u32 *)((u8 *)registry + 8))[index];
                index++;
                if (entity)
                    *(u8 *)(entity + 133) = 1;
            } while (index < *(s32 *)((u8 *)registry + 12));
        }
    }
    func_0203d538(field_obj);
    field_set_visible_unit_orientations(field_obj);
    field_refresh_visible_unit_direction_overlay_bounds(field_obj);
    menu_flush_deferred_row_text(g_game_state_root);
    g_field_holder++;
}

/* Field actor's BG_SCROLL effect task: when bg0 is marked dirty, regenerate the
 * 32x26 bg0 tilemap from the current floor around the actor's field origin.
 * NOTE (same execution): the four field-scene effect tasks share the same
 * dispatch shape, and world_build_bg_tilemap paints the same tile grid as the
 * other world tilemap loaders; there is no byte-identical whole-function twin. */
void field_bg0_scroll_task(void *fieldObj) {
    void world_build_bg_tilemap(s32 floor, M2C_UNK *tilemap, s16 originX, s16 originY);
    extern M2C_UNK field_bg0_tilemap;
    extern s32 g_current_floor;

    if (M2C_FIELD(fieldObj, u8 *, FIELD_BG0_DIRTY) == 0) {
        return;
    }
    world_build_bg_tilemap(g_current_floor, &field_bg0_tilemap, M2C_FIELD(fieldObj, s16 *, FIELD_ORIGIN_X), M2C_FIELD(fieldObj, s16 *, FIELD_ORIGIN_Y));
}

/* Per-frame field callback: when a background's dirty flag is set, recompute its scroll
 * offset from the field origin, flush and re-upload its 1664-byte tilemap; when the map
 * guard is set, restamp every visible field-map tile with the open marker and upload the
 * map. The flag-102 and flag-103 branches have the same execution shape (only the bg
 * handle, source tilemap and VRAM-upload helper differ), and the final flush/upload tail
 * has the same execution as the matching tail in draw_field_map_blocked_cells. There is no
 * byte-identical twin of this callback. */
void field_map_bg_refresh(fieldObj) void *fieldObj;
{
    void make_board_pos(void *, s16, s16);
    void bg_set_scroll(void *, s32, s32);
    void clean_invalidate_dcache_range(void *, s32);
    void gfx_upload_direct_main_bg1_map(void *, s32, s32);
    void gfx_upload_direct_main_bg2_screen(void *, s32, s32);
    void gfx_upload_direct_main_bg3_screen(void *, s32, s32);
    void *field_map_tile_at_xy(u32, u32);
    s32 field_tile_is_visible(void *, u32, u32);

    extern M2C_UNK field_bg0_tilemap;
    extern M2C_UNK field_bg1_tilemap;
    extern M2C_UNK field_visibility_grid;
    extern M2C_UNK g_field_map_tilemap;

    struct {
        u8 pad[4];
        s16 x;
        s16 y;
    } scroll0;
    struct {
        u8 pad[4];
        s16 x;
        s16 y;
    } scroll1;
    u8 row;
    u8 col;

    *(volatile u16 *)67108870; /* read VCOUNT (0x04000006) to sync to the display */

    if (M2C_FIELD(fieldObj, u8 *, FIELD_BG0_DIRTY) != 0) {
        make_board_pos(&scroll0, (s16)(FIELD_BG_SCROLL_BIAS - (M2C_FIELD(fieldObj, s16 *, FIELD_ORIGIN_X) % FIELD_BG_SCROLL_XWRAP)), (s16) - (M2C_FIELD(fieldObj, s16 *, FIELD_ORIGIN_Y) % FIELD_BG_SCROLL_YWRAP));
        bg_set_scroll(M2C_FIELD(fieldObj, void **, FIELD_BG0_HANDLE), scroll0.x, scroll0.y);
        clean_invalidate_dcache_range(&field_bg0_tilemap, FIELD_BG_TILEMAP_BYTES);
        gfx_upload_direct_main_bg1_map(&field_bg0_tilemap, 0, FIELD_BG_TILEMAP_BYTES);
        M2C_FIELD(fieldObj, u8 *, FIELD_BG0_DIRTY) = 0;
    }

    if (M2C_FIELD(fieldObj, u8 *, FIELD_BG1_DIRTY) != 0) {
        make_board_pos(&scroll1, (s16)(FIELD_BG_SCROLL_BIAS - (M2C_FIELD(fieldObj, s16 *, FIELD_ORIGIN_X) % FIELD_BG_SCROLL_XWRAP)), (s16) - (M2C_FIELD(fieldObj, s16 *, FIELD_ORIGIN_Y) % FIELD_BG_SCROLL_YWRAP));
        bg_set_scroll(M2C_FIELD(fieldObj, void **, FIELD_BG1_HANDLE), scroll1.x, scroll1.y);
        clean_invalidate_dcache_range(&field_bg1_tilemap, FIELD_BG_TILEMAP_BYTES);
        gfx_upload_direct_main_bg2_screen(&field_bg1_tilemap, 0, FIELD_BG_TILEMAP_BYTES);
        M2C_FIELD(fieldObj, u8 *, FIELD_BG1_DIRTY) = 0;
    }

    if (M2C_FIELD(fieldObj, u8 *, FIELD_REDRAW_GUARD) != 0) {
        row = 0;
        do {
            col = 0;
            do {
                u16 *tile = (u16 *)field_map_tile_at_xy(col, row);
                if (*tile != FIELD_MAP_TILE_OPEN) {
                    if (field_tile_is_visible(&field_visibility_grid, col, row) != 0) {
                        tile = (u16 *)field_map_tile_at_xy(col, row);
                        *tile = FIELD_MAP_TILE_OPEN;
                    }
                }
                col++;
            } while (col < FIELD_MAP_TILE_COLS);
            row++;
        } while (row < FIELD_MAP_TILE_ROWS);
        clean_invalidate_dcache_range(&g_field_map_tilemap, FIELD_BG_TILEMAP_BYTES);
        gfx_upload_direct_main_bg3_screen(&g_field_map_tilemap, 0, FIELD_BG_TILEMAP_BYTES);
        M2C_FIELD(fieldObj, u8 *, FIELD_REDRAW_GUARD) = 0;
    }
}

/* Adds the pending pan offset (+98/+100) to the field origin (+94/+96), clamps the
 * result to the floor and commits it; both backgrounds are flagged dirty only when
 * the origin moved to a different coarse grid cell (or was forced dirty). With cursor
 * tracking on, the map-follow camera mode is recomputed from the cursor rect.
 * NOTE (same execution): the cursor-tracking guard is byte-for-byte the one in
 * world_view_exit_to_field_menu; the symmetric x/y clamp and grid tests are kept inline to preserve
 * the original statement shape. */
void field_apply_pending_origin(void *fieldState) {
    M2C_UNK get_query_state();
    M2C_UNK field_cursor_resolve_camera_mode(void *);
    M2C_UNK dialog_overlay_rebuild_panel_thunk(void *);
    M2C_UNK point2d_init(void *);
    extern M2C_UNK g_item_objects;
    s64 target;
    s64 clamped;
    s32 backgroundsDirty;
    s32 movedGridCell;

    point2d_init(&target);
    M2C_FIELD(&target, s16 *, 4) = M2C_FIELD(fieldState, s16 *, FIELD_ORIGIN_X) + M2C_FIELD(fieldState, s16 *, FIELD_PENDING_ORIGIN_X);
    M2C_FIELD(&target, s16 *, 6) = M2C_FIELD(fieldState, s16 *, FIELD_ORIGIN_Y) + M2C_FIELD(fieldState, s16 *, FIELD_PENDING_ORIGIN_Y);
    field_clamp_point_to_board(&clamped, fieldState, &target);
    M2C_FIELD(&target, s16 *, 4) = M2C_FIELD(&clamped, s16 *, 4);
    M2C_FIELD(&target, s16 *, 6) = M2C_FIELD(&clamped, s16 *, 6);
    backgroundsDirty = 1;
    movedGridCell = backgroundsDirty;
    if ((M2C_FIELD(fieldState, s16 *, FIELD_ORIGIN_X) & FIELD_ORIGIN_GRID_X_MASK) == (M2C_FIELD(&target, s16 *, 4) & FIELD_ORIGIN_GRID_X_MASK)) {
        if ((M2C_FIELD(fieldState, s16 *, FIELD_ORIGIN_Y) & FIELD_ORIGIN_GRID_Y_MASK) == (M2C_FIELD(&target, s16 *, 6) & FIELD_ORIGIN_GRID_Y_MASK)) {
            movedGridCell = 0;
        }
    }
    if ((movedGridCell == 0) && (M2C_FIELD(fieldState, u8 *, FIELD_ORIGIN_DIRTY) == 0)) {
        backgroundsDirty = 0;
    }
    M2C_FIELD(fieldState, s16 *, FIELD_ORIGIN_X) = M2C_FIELD(&target, s16 *, 4);
    M2C_FIELD(fieldState, s16 *, FIELD_ORIGIN_Y) = M2C_FIELD(&target, s16 *, 6);
    if (backgroundsDirty != 0) {
        M2C_FIELD(fieldState, u8 *, FIELD_BG0_DIRTY) = 1;
        M2C_FIELD(fieldState, u8 *, FIELD_BG1_DIRTY) = 1;
        M2C_FIELD(fieldState, u8 *, FIELD_ORIGIN_DIRTY) = 0;
    }
    if (M2C_FIELD(fieldState, u8 *, FIELD_CURSOR_TRACKING) != 0) {
        field_cursor_resolve_camera_mode((u8 *)fieldState + FIELD_SCENE_RECT_BASE);
    }
    get_query_state();
    dialog_overlay_rebuild_panel_thunk(*(void **)((u8 *)&g_item_objects + 368));
}

/* Dispatches a field-scene menu event by the kind at MENU_EVT_KIND_OFFSET (+12):
 * 13 drives the lifecycle handler (field_scene_menu_event_handler), 15 cleans up the
 * actor's effect handles/tasks (func_02039ba8, intended field_scene_menu_cleanup),
 * 19 closes the scene (field_scene_menu_close_handler), 21 reloads it (field_scene_menu_reload_handler), 49 marks units
 * around a queried tile via the map-effects sub-menu (field_scene_menu_map_effects_rescan_handler), 45 marks a
 * specific unit's neighbours (field_scene_menu_unit_rescan_handler) and 64 queues a deferred text row
 * (field_scene_menu_deferred_text_handler).  `actor` is the 432-byte field actor supplied when the menus were
 * created; `menu` is the event object carrying the kind.
 * NOTE (same execution): this is the same kind-switched dispatch shape as
 * field_map_ui_menu_dispatch and game_rule_manager_event_dispatch (which differ only in their case sets);
 * the kind-49/45 rescan tails share execution with the other
 * sim_mark_adjacent_units_for_rescan thunks such as hud_graphic_archive_teardown and func_020fa06c. */
void field_scene_menu_dispatch(M2C_UNK actor, void *menu) {
    void field_scene_menu_event_handler(void *);
    void field_scene_menu_cleanup(void *);
    void field_scene_menu_close_handler(M2C_UNK, void *);
    void field_scene_menu_reload_handler(void *, void *);
    void field_scene_menu_map_effects_rescan_handler(M2C_UNK, s32);
    void field_scene_menu_unit_rescan_handler(M2C_UNK, s32);
    void field_scene_menu_deferred_text_handler(M2C_UNK, void *);

    switch (M2C_FIELD(menu, s32 *, MENU_EVT_KIND_OFFSET)) {
    case FIELD_SCENE_MENU_KIND_MAIN:
        field_scene_menu_event_handler(menu);
        break;
    case FIELD_SCENE_MENU_KIND_CLEANUP:
        field_scene_menu_cleanup(menu);
        break;
    case FIELD_SCENE_MENU_KIND_CLOSE:
        field_scene_menu_close_handler(actor, menu);
        break;
    case FIELD_SCENE_MENU_KIND_RELOAD:
        field_scene_menu_reload_handler(actor, menu);
        break;
    case FIELD_SCENE_MENU_KIND_MAP_EFFECTS:
        field_scene_menu_map_effects_rescan_handler(actor, menu);
        break;
    case FIELD_SCENE_MENU_KIND_UNIT:
        field_scene_menu_unit_rescan_handler(actor, menu);
        break;
    case FIELD_SCENE_MENU_KIND_TEXT:
        field_scene_menu_deferred_text_handler(actor, menu);
        break;
    }
}

/* Handles the field-scene menu event dispatched with kind 13. Depending on the
 * lifecycle selector at FIELD_SCENE_MENU_PHASE of the menu object, it allocates
 * and initialises the shared field actor, builds the map-effects sub-menu hung
 * off that actor, or releases the actor's handles/tasks and prints a closing
 * text message.
 * NOTE (same execution): no byte-identical sibling of this three-way dispatch
 * exists; field_scene_actor_create_menus and field_scene_actor_create_tasks only share the lazy-creation shape. */
void field_scene_menu_event_handler(void *menu) {
    s32 GetTextBuffer();
    s32 create_menu_entry(s32, M2C_UNK, void *, void *, M2C_UNK *, s32);
    s32 text_line_effect_create(M2C_UNK);
    M2C_UNK AddText(s32, s32);
    void *field_scene_actor_init();
    M2C_UNK field_scene_actor_create_tasks(void *);
    M2C_UNK init_effect_handles();
    M2C_UNK func_02038890(void *);
    M2C_UNK field_scene_set_origin_from_query(void *);
    void *effect_alloc(M2C_UNK, M2C_UNK *, s32);
    s32 rng_get_context();
    void field_scene_menu_dispatch(s32, void *);
    extern M2C_UNK g_resource_bank;
    extern M2C_UNK g_field_holder;
    void *actor;
    s32 sourceLine;
    s32 menuEntry;

    if (M2C_FIELD(menu, s32 *, FIELD_SCENE_MENU_PHASE) == FIELD_SCENE_PHASE_CREATE) {
        actor = effect_alloc(FIELD_SCENE_ACTOR_SIZE, &g_resource_bank, 1894);
        if (actor != NULL) {
            actor = field_scene_actor_init();
        }
        M2C_FIELD(&g_field_holder, void **, FIELD_SCENE_PTR) = actor;
        init_effect_handles();
        return;
    }
    if (M2C_FIELD(menu, s32 *, FIELD_SCENE_MENU_PHASE) == FIELD_SCENE_PHASE_SUBMENU) {
        actor = M2C_FIELD(&g_field_holder, void **, FIELD_SCENE_PTR);
        menuEntry = rng_get_context();
        sourceLine = 1905;
        menuEntry = create_menu_entry(menuEntry + 48, 49, field_scene_menu_dispatch, actor, &g_resource_bank, sourceLine);
        M2C_FIELD(M2C_FIELD(&g_field_holder, void **, FIELD_SCENE_PTR), s32 *, 64) = menuEntry;
        return;
    }
    if (M2C_FIELD(menu, s32 *, FIELD_SCENE_MENU_PHASE) == FIELD_SCENE_PHASE_TEARDOWN) {
        func_02038890(M2C_FIELD(&g_field_holder, void **, FIELD_SCENE_PTR));
        field_scene_set_origin_from_query(M2C_FIELD(&g_field_holder, void **, FIELD_SCENE_PTR));
        field_scene_actor_create_tasks(M2C_FIELD(&g_field_holder, void **, FIELD_SCENE_PTR));
        AddText(GetTextBuffer(), text_line_effect_create(0));
    }
}

/* Releases the field-scene actor's three ref-counted menu/listener handles:
 * +68 (unit-rescan), +64 (map-effects sub-menu) and +72 (deferred text).  Each
 * non-null handle is marked for release and its slot cleared; the final check
 * returns early like the original.  NOTE (same execution): this mark-and-null
 * chain is byte-for-byte the same shape as field_scene_actor_release_tasks and
 * collectable_item_menu_release_listeners (different slots/helper); the two
 * guarded release tails in field_scene_menu_cleanup also share execution. */
void field_scene_actor_release_menu_handles(void *actor) {
    M2C_UNK ref_handle_mark_release_value();
    if (M2C_FIELD(actor, s32 *, FIELD_SCENE_MENU_UNIT) != 0) {
        ref_handle_mark_release_value();
        M2C_FIELD(actor, s32 *, FIELD_SCENE_MENU_UNIT) = 0;
    }
    if (M2C_FIELD(actor, s32 *, FIELD_SCENE_MENU_MAP_EFFECTS) != 0) {
        ref_handle_mark_release_value();
        M2C_FIELD(actor, s32 *, FIELD_SCENE_MENU_MAP_EFFECTS) = 0;
    }
    if (M2C_FIELD(actor, s32 *, FIELD_SCENE_MENU_TEXT) == 0) {
        return;
    }
    ref_handle_mark_release_value();
    M2C_FIELD(actor, s32 *, FIELD_SCENE_MENU_TEXT) = 0;
}

/* Kind-15 field-scene cleanup menu action: phase 0 releases the cached actor's
 * tasks and menu handles but keeps the actor; phase 5 also destroys and frees it.
 * Both phases zero the main engine's BG2/BG3 scroll registers and clear the
 * DISP_CNT window-enable bits.
 * NOTE (same execution): the two reset tails are byte-for-byte identical to each
 * other and to the tail of field_scene_menu_close_handler; field_scene_actor_release_menu_handles releases menu handles
 * exactly as field_scene_actor_release_tasks releases tasks, and field_scene_actor_destroy_and_free
 * has the same execution as field_manager_destroy_and_free. */
void field_scene_menu_cleanup(void *menu) {
    M2C_UNK field_scene_actor_destroy_and_free();          /* destroy the cached actor and effect_free it */
    M2C_UNK field_scene_actor_release_tasks();
    extern M2C_UNK g_field_holder;

    switch (M2C_FIELD(menu, s32 *, FIELD_MENU_ACTION_PHASE)) {
    case FIELD_SCENE_CLEANUP_RELEASE:
        if (M2C_FIELD(&g_field_holder, void **, FIELD_SCENE_PTR) != 0) {
            field_scene_actor_release_tasks();
            field_scene_actor_release_menu_handles((void *)M2C_FIELD(&g_field_holder, s32 *, FIELD_SCENE_PTR));
        }
        M2C_FIELD((void *)REG_BG2_SCROLL_MAIN, s32 *, 0) = 0;
        M2C_FIELD((void *)REG_BG2_SCROLL_MAIN, s32 *, 4) = 0;
        M2C_FIELD((void *)REG_DISPCNT_MAIN, s32 *, 0) &= ~DISPCNT_WINDOW_ENABLE_MASK;
        return;
    case FIELD_SCENE_CLEANUP_DESTROY:
        if (M2C_FIELD(&g_field_holder, void **, FIELD_SCENE_PTR) != 0) {
            field_scene_actor_release_tasks();
        }
        M2C_FIELD((void *)REG_BG2_SCROLL_MAIN, s32 *, 0) = 0;
        M2C_FIELD((void *)REG_BG2_SCROLL_MAIN, s32 *, 4) = 0;
        M2C_FIELD((void *)REG_DISPCNT_MAIN, s32 *, 0) &= ~DISPCNT_WINDOW_ENABLE_MASK;
        field_scene_actor_destroy_and_free();
        return;
    }
}

/* Releases the field-scene actor's two palette refs (dropping each ref's cycle),
 * destroys its three screen slots, then releases its tasks. NOTE (same execution):
 * the guarded palette-cycle release pair is shared with screen_slot_destroy (at its
 * own +60/+52) and field_scene_actor_release_handles (+56/+60); no whole-function
 * twin exists. */
void field_scene_actor_release_palettes_screens(void *actor) {
    M2C_UNK palette_ref_set(void *, M2C_UNK);
    M2C_UNK palette_cycle_release(void *);
    M2C_UNK screen_slot_destroy(s32);
    M2C_UNK field_scene_actor_release_tasks(void *);
    if (M2C_FIELD(actor, s32 *, FIELD_SCENE_PALETTE_CYCLE_A) != 0) {
        palette_cycle_release(actor + FIELD_SCENE_PALETTE_PTR_A);
        palette_ref_set(actor + FIELD_SCENE_PALETTE_PTR_A, 0);
    }
    if (M2C_FIELD(actor, s32 *, FIELD_SCENE_PALETTE_CYCLE_B) != 0) {
        palette_cycle_release(actor + FIELD_SCENE_PALETTE_PTR_B);
        palette_ref_set(actor + FIELD_SCENE_PALETTE_PTR_B, 0);
    }
    field_scene_actor_release_tasks(actor);
    screen_slot_destroy(M2C_FIELD(actor, s32 *, FIELD_SCENE_SCREEN_SLOT_SECOND));
    screen_slot_destroy(M2C_FIELD(actor, s32 *, FIELD_SCENE_SCREEN_SLOT_FIRST));
    screen_slot_destroy(M2C_FIELD(actor, s32 *, FIELD_SCENE_SCREEN_SLOT_LAST));
}

void field_scene_menu_close_handler(M2C_UNK actor, void *menu) {
    s32 ui_get_active_context();
    M2C_UNK user_wi_fi_screen_set_effect_active(s32, M2C_UNK);
    extern void *g_game_state_root;
    s32 context;

    /* Kind-19 field-scene close handler: for phase 2, release the actor's palette
     * refs and screen slots, reset the main engine's BG2/BG3 scroll and DISP_CNT
     * window registers, deactivate the active UI context, and flag the field scene
     * closed in the global game state. Other phases are ignored.
     * NOTE (same execution): the scroll/window reset tail is byte-for-byte equal to
     * both reset tails in field_scene_menu_cleanup, and the UI-context/closed-flag
     * tail is the inverse of field_scene_menu_reload_handler's rebuild phase. */
    if (M2C_FIELD(menu, s32 *, FIELD_MENU_ACTION_PHASE) != FIELD_SCENE_CLOSE_PHASE) {
        return;
    }
    field_scene_actor_release_palettes_screens(actor);
    M2C_FIELD((void *)REG_BG2_SCROLL_MAIN, s32 *, 0) = 0;
    M2C_FIELD((void *)REG_BG2_SCROLL_MAIN, s32 *, 4) = 0;
    M2C_FIELD((void *)REG_DISPCNT_MAIN, s32 *, 0) &= ~DISPCNT_WINDOW_ENABLE_MASK;
    context = ui_get_active_context();
    if (context != 0) {
        user_wi_fi_screen_set_effect_active(context, 0);
    }
    M2C_FIELD(g_game_state_root, s8 *, GAME_STATE_FIELD_SCENE_CLOSED) = 1;
}

/* Kind-21 field-scene reload menu action: phase 7 rebuilds the field graphics and
 * actor tasks, queues the reload text, marks the origin dirty, re-activates the
 * current UI context, resets the DebugText reload prompt and clears the closed
 * flag; phase 8 only reapplies the field BG window rectangle.
 * NOTE (same execution): this selector switch has the same shape as
 * field_scene_menu_cleanup, and the UI-context/closed-flag tail has the same
 * execution as field_scene_menu_close_handler (the close handler, which sets that flag to 1). */
void field_scene_menu_reload_handler(void *actor, void *menu) {
    s32 GetTextBuffer();
    M2C_UNK AddText(s32, s32);
    s32 unpause_game_result_event_create(M2C_UNK);
    M2C_UNK field_scene_actor_create_tasks(void *);
    M2C_UNK func_02038890();
    M2C_UNK field_query_window_setup();
    s32 ui_get_active_context();
    M2C_UNK user_wi_fi_screen_set_effect_active(s32, M2C_UNK);
    extern void *g_game_state_root;
    s32 context;
    s32 phase;
    s32 textBuffer;

    phase = M2C_FIELD(menu, s32 *, FIELD_MENU_ACTION_PHASE);
    switch (phase) { /* irregular */
    case FIELD_SCENE_RELOAD_PHASE_REBUILD:
        func_02038890();
        field_scene_actor_create_tasks(actor);
        textBuffer = GetTextBuffer();
        AddText(textBuffer, unpause_game_result_event_create(1));
        M2C_FIELD(actor, s8 *, FIELD_ORIGIN_DIRTY) = 1;
        context = ui_get_active_context();
        if (context != 0) {
            user_wi_fi_screen_set_effect_active(context, 1);
        }
        if (M2C_FIELD(actor, u8 *, FIELD_RELOAD_MODE) != 0) {
            M2C_FIELD(actor, s32 *, FIELD_RELOAD_STATE_DEBUG) = 0;
        }
        M2C_FIELD(g_game_state_root, s8 *, GAME_STATE_FIELD_SCENE_CLOSED) = 0;
        return;
    case FIELD_SCENE_RELOAD_PHASE_WINDOW:
        field_query_window_setup();
        return;
    }
}

/* Kind-49 field-scene map-effects action: forward the queried board tile held at
 * +24 of the menu event to the adjacent-unit rescan pass on the field actor.
 * NOTE (same execution): field_scene_menu_unit_rescan_handler resolves a unit's
 * tile first but shares this rescan tail, and the tail call itself has the same
 * shape as hud_graphic_archive_teardown / hud_graphic_archive_finish. */
void field_scene_menu_map_effects_rescan_handler(M2C_UNK fieldActor, s32 menu) {
    M2C_UNK sim_mark_adjacent_units_for_rescan(M2C_UNK, s32);
    sim_mark_adjacent_units_for_rescan(fieldActor, menu + FIELD_SCENE_MAP_EFFECTS_MENU_QUERY_POS);
}

void field_mark_bg0_dirty(void *fieldObj) {
    /* Set the field object's bg0 dirty flag so the next field_scene pass rebuilds
     * and re-uploads the bg0 tilemap, then clears the flag in field_map_bg_refresh.
     * NOTE (same execution): the bg0-only store here matches the FIELD_BG0_DIRTY
     * store in field_apply_pending_origin's dirty tail; that function sets bg1 as
     * well in the same statements. No byte-identical whole-function twin exists. */
    M2C_FIELD(fieldObj, s8 *, FIELD_BG0_DIRTY) = 1;
}

/* When a unit is placed or moved, flag the ordinary units sitting on the four orthogonal
 * tiles around its board position for an adjacent-team-mask rescan, then mark the field
 * background dirty.  All four probes have the same execution (only the neighbour
 * offsets differ) and are kept as separate statements to preserve the original shape. */
M2C_UNK sim_mark_adjacent_units_for_rescan(M2C_UNK field_obj, s32 board_pos) {
    void init_byte_board_pos(void *, u32, u32);
    void field_query_adjacent_unit_tile_cat19(void *, void *, void *);
    s32 get_entity_at_queried_pos(void *);
    void sim_unit_request_adjacent_rescan(void);
    extern M2C_UNK g_field_manager;
    FieldQueryFrame frame;
    u8 *tile = (u8 *)board_pos;
    M2C_UNK field = g_field_manager;
    init_byte_board_pos(frame.left, (tile[BOARD_POS_TILE_X] - 1) & 255, tile[BOARD_POS_TILE_Y]);
    field_query_adjacent_unit_tile_cat19(field, &frame.result, frame.left);
    if (get_entity_at_queried_pos(&frame.result))
        sim_unit_request_adjacent_rescan();
    init_byte_board_pos(frame.right, (tile[BOARD_POS_TILE_X] + 1) & 255, tile[BOARD_POS_TILE_Y]);
    field_query_adjacent_unit_tile_cat19(field, &frame.result, frame.right);
    if (get_entity_at_queried_pos(&frame.result))
        sim_unit_request_adjacent_rescan();
    init_byte_board_pos(frame.up, tile[BOARD_POS_TILE_X], (tile[BOARD_POS_TILE_Y] - 1) & 255);
    field_query_adjacent_unit_tile_cat19(field, &frame.result, frame.up);
    if (get_entity_at_queried_pos(&frame.result))
        sim_unit_request_adjacent_rescan();
    init_byte_board_pos(frame.down, tile[BOARD_POS_TILE_X], (tile[BOARD_POS_TILE_Y] + 1) & 255);
    field_query_adjacent_unit_tile_cat19(field, &frame.result, frame.down);
    if (get_entity_at_queried_pos(&frame.result))
        sim_unit_request_adjacent_rescan();
    field_mark_bg0_dirty(field_obj);
}
