/* 16 functions from 0x020328C4 to 0x02033844 (main), found by ds-decomp. */
#include "common.h"

extern M2C_UNK data_02144a48;
extern M2C_UNK data_02144a4c;
extern M2C_UNK data_02144a70;
extern M2C_UNK g_sprite_ui_engine_vtable;
extern M2C_UNK field_visibility_grid;
extern M2C_UNK g_item_objects;

/* Initialize a sprite UI engine in place: install the slot_00/01/02 vtable, clear the
 * initialized flag and the four x/y/w/h metrics, then zero both lazily allocated
 * effects, the preset kind, the bound graphics object and the has-size flag.
 * NOTE (same execution): sprite_ui_engine_slot_00/01 install the same vtable but then
 * release/free effects; this init only zeroes the fields, without freeing anything. */
void sprite_ui_engine_init(void *engine) {
    M2C_FIELD(engine, s32 *, SPRITE_UI_VTABLE) = &g_sprite_ui_engine_vtable;
    M2C_FIELD(engine, u16 *, SPRITE_UI_X) = 0;
    M2C_FIELD(engine, u16 *, SPRITE_UI_Y) = 0;
    M2C_FIELD(engine, u16 *, SPRITE_UI_W) = 0;
    M2C_FIELD(engine, u16 *, SPRITE_UI_H) = 0;
    M2C_FIELD(engine, u8 *, SPRITE_UI_INITIALIZED) = 0;
    M2C_FIELD(engine, s32 *, SPRITE_UI_BASE_EFFECT) = 0;
    M2C_FIELD(engine, s32 *, SPRITE_UI_SPRITE_EFFECT) = 0;
    M2C_FIELD(engine, s32 *, SPRITE_UI_PRESET_KIND) = 0;
    M2C_FIELD(engine, s32 *, SPRITE_UI_GFX) = 0;
    M2C_FIELD(engine, u8 *, SPRITE_UI_HAS_SIZE) = 0;
}

/* Non-deleting destructor (vtable slot 0) for the sprite UI engine: reinstall the
 * slot_00/01/02 vtable, release both attached effects without freeing the engine,
 * then return it. NOTE (same execution): sprite_ui_engine_slot_01 is this same
 * destructor with a trailing effect_free; the s_list/bit_array2_d/array_* _slot_00
 * siblings share the install-then-return-self shape. */
M2C_UNK **sprite_ui_engine_slot_00(M2C_UNK **engine) {
    void sprite_ui_engine_release_effects(void *);
    extern M2C_UNK g_sprite_ui_engine_vtable;
    *engine = &g_sprite_ui_engine_vtable;
    sprite_ui_engine_release_effects(engine);
    return engine;
}

/* Vtable slot 1 (the deleting destructor) for the sprite UI engine: reinstall the
 * slot_00/01/02 vtable, release both attached effects, then free the engine itself.
 * NOTE (same execution): sprite_ui_engine_slot_00 is this same destructor without
 * the trailing effect_free, and the s_list/bit_array2_d/array_* _slot_01 siblings
 * share this release-then-free shape. */
M2C_UNK **sprite_ui_engine_slot_01(M2C_UNK **engine) {
    void effect_free(void *);
    void sprite_ui_engine_release_effects(void *);
    *engine = &g_sprite_ui_engine_vtable;
    sprite_ui_engine_release_effects(engine);
    effect_free(engine);
    return engine;
}

void field_visibility_and_palette_reset(void) {
    void bit_array2_d_clear(void *);
    void mi_cpu_fill_fast(s32, s32, s32);
    M2C_UNK *fieldObject;
    M2C_UNK *paletteSubObject;
    s32 *paletteOwner;

    /* Clear all field-visibility bits, then reset the 1536-byte palette owned by
     * the field object cached in g_item_objects to the default 0xF004F004 entry.
     * NOTE (same execution): the fill is MI_CpuFillFast, shared with
     * text_overlay_init and text_overlay_frame_task; no twin of this whole reset. */
    bit_array2_d_clear(&field_visibility_grid);
    fieldObject = M2C_FIELD(&g_item_objects, M2C_UNK **, FIELD_RESET_HOLDER_BYTE);
    if (fieldObject != 0) {
        paletteSubObject = M2C_FIELD(fieldObject, M2C_UNK **, FIELD_RESET_CHILD_BYTE);
        if (paletteSubObject != 0) {
            paletteOwner = M2C_FIELD(paletteSubObject, s32 **, FIELD_RESET_PALETTE_OWNER);
            if (paletteOwner != 0) {
                mi_cpu_fill_fast(FIELD_RESET_PALETTE_VALUE, (s32)paletteOwner + FIELD_RESET_PALETTE_BYTE, FIELD_RESET_PALETTE_BYTES);
            }
        }
    }
}

/* Return the width (in pixels) of one animation frame, chosen by the u8 layout
 * at anim+12: a packed x/y/w/h record (+0), a sprite index resolved through the
 * graphics object's sprite table (+4), or a tile-sheet cell (+8).  The tile path
 * counts the columns spanned by the frame's x/w cells and scales by 8 px/tile;
 * with a graphics object the column count comes from its cell grid, else it
 * defaults to the 32-column sheet.
 * NOTE (same execution): get_anim_height is this same switch/loop reading the h
 * fields and using the divide's remainder (y cell) instead of the quotient;
 * get_anim_x and get_anim_y are the single-cell forms. */
s32 get_anim_width(void *anim, s32 frame, void *gfx) {
    s32 sprite_table_get(void *, u32);
    u64 s32_divmod(s32, u8);
    u8 cellCols;
    void *cellTable;
    void *grid;
    u16 xCell, wCell;
    s32 colsSpanned;
    u32 frameIndex = (u32)frame;

    switch (M2C_FIELD(anim, u8 *, ANIM_INFO_TYPE)) {
    case ANIM_LAYOUT_PACKED:
        return *(u16 *)((u8 *)M2C_FIELD(anim, void **, ANIM_INFO_TABLE) + (frame << 3) + 4);
    case ANIM_LAYOUT_SPRITE: {
        s32 sprite = (s32)sprite_table_get(M2C_FIELD(gfx, void **, ANIM_GFX_SPRITE_TABLE), *(u8 *)((u8 *)M2C_FIELD(anim, void **, ANIM_INFO_SPRITE_IDX) + frame));
        return (u16)(*(s16 *)((u8 *)sprite + 8) - *(s16 *)((u8 *)sprite + 12) + 1);
    }
    case ANIM_LAYOUT_TILES:
        if (gfx != NULL) {
            grid = M2C_FIELD(gfx, void **, ANIM_GFX_CELL_GRID);
            cellCols = (grid != NULL) ? *(u16 *)((u8 *)M2C_FIELD(grid, void **, ANIM_GRID_INFO) + ANIM_GRID_COLS) : 0;
            cellTable = M2C_FIELD(anim, void **, ANIM_INFO_CELLS);
            wCell = *(u16 *)((u8 *)cellTable + (frame << 2) + 2);
            colsSpanned =
                (s32)(s32_divmod(wCell, (u8)((grid != NULL) ? *(u16 *)((u8 *)M2C_FIELD(grid, void **, ANIM_GRID_INFO) + ANIM_GRID_COLS) : 0)) >> 32);
            xCell = *(u16 *)((u8 *)cellTable + (frameIndex << 2));
            return (u16)((colsSpanned - (s32)(s32_divmod(xCell, cellCols) >> 32) + 1) << 3);
        }
        cellTable = M2C_FIELD(anim, void **, ANIM_INFO_CELLS);
        xCell = *(u16 *)((u8 *)cellTable + (frameIndex << 2));
        wCell = *(u16 *)((u8 *)cellTable + (frame << 2) + 2);
        return (u16)(((wCell % ANIM_TILE_SHEET_COLS) - (xCell % ANIM_TILE_SHEET_COLS) + 1) << 3);
    }
    return 0;
}

/* Return the height (in pixels) of one animation frame, chosen by the u8 layout
 * at anim+12: a packed x/y/w/h record (+0), a sprite index resolved through the
 * graphics object's sprite table (+4), or a tile-sheet cell (+8).  The tile path
 * counts the rows spanned by the frame's y/h cells using each cell's column
 * remainder and scales by ANIM_TILE_PX; with a graphics object the column count
 * comes from its cell grid, else it defaults to the 32-column sheet.
 * NOTE (same execution): get_anim_width is this same switch/loop reading the w
 * fields and using the divide's quotient (x cell); get_anim_x and get_anim_y are
 * the single-cell forms. */
s32 get_anim_height(void *anim, s32 frame, void *gfx) {
    s32 sprite_table_get(void *, u32);
    u64 s32_divmod(s32, u8);
    u8 cellCols;
    void *cellTable;
    void *grid;
    u16 yCell, hCell;
    s32 rowsSpanned;
    u32 frameIndex = (u32)frame;

    switch (M2C_FIELD(anim, u8 *, ANIM_INFO_TYPE)) {
    case ANIM_LAYOUT_PACKED:
        return *(u16 *)((u8 *)M2C_FIELD(anim, void **, ANIM_INFO_TABLE) + (frame << 3) + 6);
    case ANIM_LAYOUT_SPRITE: {
        s32 sprite = (s32)sprite_table_get(M2C_FIELD(gfx, void **, ANIM_GFX_SPRITE_TABLE), *(u8 *)((u8 *)M2C_FIELD(anim, void **, ANIM_INFO_SPRITE_IDX) + frame));
        return (u16)(*(s16 *)((u8 *)sprite + 10) - *(s16 *)((u8 *)sprite + 14) + 1);
    }
    case ANIM_LAYOUT_TILES:
        if (gfx != NULL) {
            grid = M2C_FIELD(gfx, void **, ANIM_GFX_CELL_GRID);
            cellCols = (grid != NULL) ? *(u16 *)((u8 *)M2C_FIELD(grid, void **, ANIM_GRID_INFO) + ANIM_GRID_COLS) : 0;
            cellTable = M2C_FIELD(anim, void **, ANIM_INFO_CELLS);
            hCell = *(u16 *)((u8 *)cellTable + (frame << 2) + 2);
            rowsSpanned = (u32)s32_divmod(hCell, (u8)((grid != NULL) ? *(u16 *)((u8 *)M2C_FIELD(grid, void **, ANIM_GRID_INFO) + ANIM_GRID_COLS) : 0));
            yCell = *(u16 *)((u8 *)cellTable + (frameIndex << 2));
            return (u16)((rowsSpanned - (u32)s32_divmod(yCell, cellCols) + 1) << 3);
        }
        cellTable = M2C_FIELD(anim, void **, ANIM_INFO_CELLS);
        yCell = *(u16 *)((u8 *)cellTable + (frameIndex << 2));
        hCell = *(u16 *)((u8 *)cellTable + (frame << 2) + 2);
        return (u16)((((u32)hCell >> 5) - ((u32)yCell >> 5) + 1) << 3);
    }
    return 0;
}

/* Return the y pixel offset of one animation frame, chosen by the u8 layout at
 * anim+ANIM_INFO_TYPE: the packed record's y field, a sprite's top bound, or the
 * y tile cell scaled by ANIM_TILE_PX.  The tile path divides the packed y cell by
 * the gfx cell grid's column count, or by ANIM_TILE_SHEET_COLS (>> 5) when no gfx
 * is given.
 * NOTE (same execution): get_anim_x reads the x fields and uses the divide's quotient;
 * get_anim_width/get_anim_height are the two-cell span forms of this same switch. */
s32 get_anim_y(void *anim, s32 frame, void *gfx) {
    s32 sprite_table_get(void *, u32);
    u64 s32_divmod(s32, u8);
    u16 val;
    s32 cellCols;
    void *grid;

    switch (M2C_FIELD(anim, u8 *, ANIM_INFO_TYPE)) {
    case ANIM_LAYOUT_PACKED:
        return *(u16 *)((u8 *)M2C_FIELD(anim, void **, ANIM_INFO_TABLE) + (frame << 3) + 2);
    case ANIM_LAYOUT_SPRITE:
        return *(u16 *)((u8 *)(s32)sprite_table_get(M2C_FIELD(gfx, void **, ANIM_GFX_SPRITE_TABLE), *(u8 *)((u8 *)M2C_FIELD(anim, void **, ANIM_INFO_SPRITE_IDX) + frame)) + 14);
    case ANIM_LAYOUT_TILES:
        if (gfx != NULL) {
            grid = M2C_FIELD(gfx, void **, ANIM_GFX_CELL_GRID);
            cellCols = (grid != NULL) ? *(u16 *)((u8 *)M2C_FIELD(grid, void **, ANIM_GRID_INFO) + ANIM_GRID_COLS) : 0;
            val = *(u16 *)((u8 *)M2C_FIELD(anim, void **, ANIM_INFO_CELLS) + (frame << 2));
            return (u16)((u32)s32_divmod(val, (u8)cellCols) << 3);
        }
        return (u16)(((u32) * (u16 *)((u8 *)M2C_FIELD(anim, void **, ANIM_INFO_CELLS) + (frame << 2)) >> 5) << 3);
    }
    return 0;
}

/* Return the x pixel offset of one animation frame, chosen by the u8 layout at
 * anim+ANIM_INFO_TYPE: the packed record's x field, a sprite's left bound, or the
 * x tile cell scaled by ANIM_TILE_PX.  The tile path divides the packed x/y cell by
 * the gfx cell grid's column count, or by ANIM_TILE_SHEET_COLS when no gfx is given.
 * NOTE (same execution): get_anim_y reads the y fields and uses the divide's remainder;
 * get_anim_width/get_anim_height are the two-cell span forms of this same switch. */
s32 get_anim_x(void *anim, s32 frame, void *gfx) {
    s32 sprite_table_get(void *, u32);
    u64 s32_divmod(s32, u8);
    u16 val;
    s32 cellCols;
    void *grid;

    switch (M2C_FIELD(anim, u8 *, ANIM_INFO_TYPE)) {
    case ANIM_LAYOUT_PACKED:
        return *(u16 *)((u8 *)M2C_FIELD(anim, void **, ANIM_INFO_TABLE) + (frame << 3));
    case ANIM_LAYOUT_SPRITE:
        return *(u16 *)((u8 *)(s32)sprite_table_get(M2C_FIELD(gfx, void **, ANIM_GFX_SPRITE_TABLE), *(u8 *)((u8 *)M2C_FIELD(anim, void **, ANIM_INFO_SPRITE_IDX) + frame)) + 12);
    case ANIM_LAYOUT_TILES:
        if (gfx != NULL) {
            grid = M2C_FIELD(gfx, void **, ANIM_GFX_CELL_GRID);
            cellCols = (grid != NULL) ? *(u16 *)((u8 *)M2C_FIELD(grid, void **, ANIM_GRID_INFO) + ANIM_GRID_COLS) : 0;
            val = *(u16 *)((u8 *)M2C_FIELD(anim, void **, ANIM_INFO_CELLS) + (frame << 2));
            return (u16)((u32)(s32_divmod(val, (u8)cellCols) >> 32) << 3);
        }
        return (u16)((val = *(u16 *)((u8 *)M2C_FIELD(anim, void **, ANIM_INFO_CELLS) + (frame << 2)), (val % ANIM_TILE_SHEET_COLS) << 3));
    }
    return 0;
}

/* Allocate the packed row storage of the global field-visibility fog grid for a
 * 32x24 tile area. NOTE (same execution): bit_array2_d_init in main_020EDB50.c
 * makes the same allocator call with caller-supplied width/height; no
 * byte-identical twin of this global-grid wrapper is known. */
void field_visibility_grid_alloc_storage(void) {
    void bit_array2_d_alloc_storage(void *grid, s32 width, u32 height);
    bit_array2_d_alloc_storage(&field_visibility_grid, FIELD_VISIBILITY_GRID_WIDTH, FIELD_VISIBILITY_GRID_HEIGHT);
}

/* Free the two effects attached to a sprite UI engine — the 96-byte base effect at
 * SPRITE_UI_BASE_EFFECT and the 76-byte sprite effect at SPRITE_UI_SPRITE_EFFECT —
 * clear both pointers, and clear SPRITE_UI_INITIALIZED so a later set_anim allocates
 * fresh effects.  NOTE (same execution): the two free-and-zero blocks mirror
 * bit_array2_d_release_storage; here each pointer is additionally checked twice
 * before the free and the initialized byte is cleared at the end. */
void sprite_ui_engine_release_effects(void *engine) {
    if (M2C_FIELD(engine, s32 *, SPRITE_UI_BASE_EFFECT) != 0) {
        if (M2C_FIELD(engine, s32 *, SPRITE_UI_BASE_EFFECT) != 0) {
            effect_free();
        }
        M2C_FIELD(engine, s32 *, SPRITE_UI_BASE_EFFECT) = 0;
    }
    if (M2C_FIELD(engine, s32 *, SPRITE_UI_SPRITE_EFFECT) != 0) {
        if (M2C_FIELD(engine, s32 *, SPRITE_UI_SPRITE_EFFECT) != 0) {
            effect_free();
        }
        M2C_FIELD(engine, s32 *, SPRITE_UI_SPRITE_EFFECT) = 0;
    }
    M2C_FIELD(engine, u8 *, SPRITE_UI_INITIALIZED) = 0;
}

extern u32 g_game_state_root;
extern u32 g_preset_gfx_widget;
extern u32 data_02144acc;
/* Bind a graphics object to a sprite UI engine and start its current animation:
 * resolve the resource (NULL means the game-state default), lazily allocate the
 * effect object chosen by the resource's anim type (0/1 = 76-byte sprite effect,
 * 2 = 96-byte base effect), copy the info/coords into the engine, then refresh
 * the effect's transform and tint.  An info block with byte 12 == 2 takes the
 * short path through sprite_ui_engine_set_anim_preset instead.
 * NOTE (same execution): sprite_ui_engine_set_anim_preset duplicates the trailing info/coords copy,
 * shade/opacity defaults and visibility check; switch cases 0 and 1 build the
 * same 76-byte effect, differing only in the kind id and the effect's first u32. */
void sprite_ui_engine_set_anim(void *engine, s16 *coords, u32 *info, void *gfx) {
    u8 *engineBytes = (u8 *)engine;
    u8 *infoBytes = (u8 *)info;
    s16 *coord = coords;
    u8 gfxCtx[12];
    u32 animType;
    void *spriteRes;
    void *spriteBase;
    void *effect;
    void *effectBytes;
    u8 shadeTmp;
    u8 alphaTmp;

    if (infoBytes[12] == 2) {
        *(void **)(engineBytes + 104) = gfx;
        sprite_ui_engine_set_anim_preset(engine, coords, info, g_preset_gfx_widget);
        return;
    }
    *(void **)(engineBytes + 104) = gfx;
    if (gfx == 0) {
        *(void **)(engineBytes + 104) = *(void **)((u8 *)g_game_state_root + 144);
    }
    palette_ref_init(gfxCtx, *(void **)(engineBytes + 104));
    spriteRes = *(void **)(*(void **)(gfxCtx + 8) + 56);
    palette_ref_drop(gfxCtx);
    spriteBase = (u8 *)*(void **)(engineBytes + 104) + 16;
    engineBytes[8] = 1;
    engineBytes[9] = 31;
    engineBytes[10] = 255;
    animType = *(u32 *)((u8 *)*(void **)(engineBytes + 104) + 12);
    if (animType != SPRITE_ANIM_A && animType != SPRITE_ANIM_B) {
        if (animType == SPRITE_ANIM_BASE && engineBytes[4] != 0 && *(u32 *)(engineBytes + 108) == 0) {
            sprite_ui_engine_release_effects(engine);
        }
    } else if (engineBytes[4] != 0 && *(u32 *)(engineBytes + 112) == 0) {
        sprite_ui_engine_release_effects(engine);
    }
    if (engineBytes[4] == 0) {
        animType = *(u32 *)((u8 *)*(void **)(engineBytes + 104) + 12);
        switch (animType) {
        case SPRITE_ANIM_BASE:
            effect = effect_alloc(96, &data_02144acc, 263);
            if (effect != 0) {
                *(void **)effect = spriteBase;
                *(void **)((u8 *)effect + 4) = spriteRes;
                *(u16 *)((u8 *)effect + 68) = 0;
                *(u16 *)((u8 *)effect + 70) = 0;
                *(u16 *)((u8 *)effect + 72) = 0;
                *(u16 *)((u8 *)effect + 74) = 0;
                *(u16 *)((u8 *)effect + 76) = 0;
                *(u16 *)((u8 *)effect + 78) = 0;
                *(u16 *)((u8 *)effect + 80) = 0;
                *(u16 *)((u8 *)effect + 82) = 0;
                *(u8 *)((u8 *)effect + 84) = 0;
                *(u8 *)((u8 *)effect + 85) = 31;
                *(u16 *)((u8 *)effect + 86) = 0;
                *(u8 *)((u8 *)effect + 88) = 0;
                *(u8 *)((u8 *)effect + 89) = 0;
                sprite_quad_init(effect);
                sprite_quad_set_texture_palette(effect, spriteBase, spriteRes);
            }
            *(void **)(engineBytes + 108) = effect;
            engineBytes[5] = 0;
            break;
        case SPRITE_ANIM_A:
            engineBytes[7] = 16;
            effect = effect_alloc(76, &data_02144acc, 268);
            if (effect != 0) {
                *(u32 *)effect = 1;
                *(u32 *)((u8 *)effect + 12) = 0;
                *(u32 *)((u8 *)effect + 16) = 0;
                *(u16 *)((u8 *)effect + 24) = 0;
                *(u32 *)((u8 *)effect + 28) = 0;
                *(u8 *)((u8 *)effect + 32) = 0;
                *(u32 *)((u8 *)effect + 36) = 0;
                *(u32 *)((u8 *)effect + 40) = 0;
                *(u32 *)((u8 *)effect + 44) = 0;
                *(u32 *)((u8 *)effect + 52) = 0;
                *(u32 *)((u8 *)effect + 56) = 0;
                *(u8 *)((u8 *)effect + 60) = 0;
            }
            *(void **)(engineBytes + 112) = effect;
            if (*M2C_FIELD(M2C_FIELD(M2C_FIELD(engineBytes, void **, 104), void **, 84), s32 **, 52) == 4) {
                *(u32 *)(*(u32 *)(engineBytes + 112) + 44) = 1;
            } else {
                *(u32 *)(*(u32 *)(engineBytes + 112) + 44) = 0;
            }
            engineBytes[5] = 1;
            break;
        case SPRITE_ANIM_B:
            engineBytes[7] = 16;
            effect = effect_alloc(76, &data_02144acc, 277);
            if (effect != 0) {
                *(u32 *)effect = 0;
                *(u32 *)((u8 *)effect + 12) = 0;
                *(u32 *)((u8 *)effect + 16) = 0;
                *(u16 *)((u8 *)effect + 24) = 0;
                *(u32 *)((u8 *)effect + 28) = 0;
                *(u8 *)((u8 *)effect + 32) = 0;
                *(u32 *)((u8 *)effect + 36) = 0;
                *(u32 *)((u8 *)effect + 40) = 0;
                *(u32 *)((u8 *)effect + 44) = 0;
                *(u32 *)((u8 *)effect + 52) = 0;
                *(u32 *)((u8 *)effect + 56) = 0;
                *(u8 *)((u8 *)effect + 60) = 0;
            }
            *(void **)(engineBytes + 112) = effect;
            if (*M2C_FIELD(M2C_FIELD(M2C_FIELD(engineBytes, void **, 104), void **, 84), s32 **, 52) == 4) {
                *(u32 *)(*(u32 *)(engineBytes + 112) + 44) = 1;
            } else {
                *(u32 *)(*(u32 *)(engineBytes + 112) + 44) = 0;
            }
            engineBytes[5] = 1;
            break;
        }
    }
    *(u32 *)(engineBytes + 16) = *(u32 *)infoBytes;
    *(u32 *)(engineBytes + 20) = *(u32 *)(infoBytes + 4);
    *(u32 *)(engineBytes + 24) = *(u32 *)(infoBytes + 8);
    engineBytes[28] = infoBytes[12];
    engineBytes[29] = infoBytes[13];
    engineBytes[30] = infoBytes[14];
    engineBytes[31] = infoBytes[15];
    *(u32 *)(engineBytes + 32) = *(u32 *)(infoBytes + 16);
    *(s16 *)(engineBytes + 36) = coord[0];
    *(s16 *)(engineBytes + 38) = coord[1];
    *(u16 *)(engineBytes + 40) = ((u16 *)coord)[2];
    *(u16 *)(engineBytes + 42) = ((u16 *)coord)[3];
    if (*(u32 *)(engineBytes + 112) != 0) {
        *(void **)((u8 *)*(void **)(engineBytes + 112) + 72) = *(void **)(engineBytes + 104);
        if (engineBytes[10] >= 16) {
            engineBytes[10] = engineBytes[31];
        }
        alphaTmp = engineBytes[10];
        *(u32 *)((u8 *)*(void **)(engineBytes + 112) + 52) = alphaTmp;
        if (infoBytes[14] == 1) {
            sprite_ui_engine_set_pos(engine, *(s16 *)(engineBytes + 36), *(s16 *)(engineBytes + 38));
            func_02034a04(engine, 0);
        }
    } else {
        sprite_quad_set_texture_palette(*(void **)(engineBytes + 108), spriteBase, spriteRes);
        if (engineBytes[10] >= 16) {
            engineBytes[10] = engineBytes[31];
        }
        alphaTmp = engineBytes[10];
        effectBytes = *(void **)(engineBytes + 108);
        *(u8 *)((u8 *)effectBytes + 84) = alphaTmp;
        *(u16 *)((u8 *)effectBytes + 32) = alphaTmp;
        *(u16 *)((u8 *)*(void **)(engineBytes + 108) + 86) = engineBytes[8] + 502;
        shadeTmp = engineBytes[9];
        effectBytes = *(void **)(engineBytes + 108);
        *(u8 *)((u8 *)effectBytes + 85) = shadeTmp;
        *(u8 *)((u8 *)effectBytes + 19) = shadeTmp;
        if (infoBytes[14] == 1) {
            sprite_ui_engine_set_pos(engine, *(s16 *)(engineBytes + 36), *(s16 *)(engineBytes + 38));
            func_02034a04(engine, 0);
        }
    }
    engineBytes[122] = 0;
    engineBytes[4] = 1;
    engineBytes[6] = 0;
    if (*(u16 *)(engineBytes + 42) == 0 || *(u16 *)(engineBytes + 42) > 1000 || *(u16 *)(engineBytes + 40) == 0 || *(u16 *)(engineBytes + 40) > 1000) {
        engineBytes[6] = 1;
    }
}
