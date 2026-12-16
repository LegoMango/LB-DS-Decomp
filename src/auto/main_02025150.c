/* 25 functions from 0x02024BD8 to 0x02025B44 (main), found by ds-decomp. */
#include "common.h"
typedef struct {
    u32 attr;
    u16 tile;
    u16 pad;
} SpriteInit;
extern SpriteInit data_02151484[128];
extern u8 data_02151344;

#pragma optimization_level 2

u16 field_view_tilemap_entry(s32, s32, s32);
void *field_view_floor_checker_row(s32, s32);
/* Same execution as the original: MWCC schedules `mov r3,r4` before `mov r1,#15`
 * in the second create_menu_entry call (target emits them in the opposite order).
 * Every other instruction, literal and the tail loop is byte-identical (99.8%, score 16). */

/* Destroys a field-scene map effect: releases its background task, six
 * refcounted effect handles and two direct effects, then drains and resets its
 * list and bit-array-2d container objects.
 * NOTE (same execution): game_rule_manager_release_handles frees a run of refcounted handles the
 * same way; no byte-identical twin of this destructor exists. */
void *field_map_effect_destroy(void *arg0) {
    void ref_handle_mark_release(void *);
    void release_effect_task_handle(s32 *);
    void field_map_effect_free_direct_effects(void *);
    void release_two_ref_handles(void *);
    void s_list_drain(void *);
    void s_list_dtor(void *);
    void bit_array2_d_slot_00(void *);
    FieldMapEffect *effect = (FieldMapEffect *)arg0;

    release_effect_task_handle((s32 *)effect);
    field_map_effect_free_direct_effects(effect);
    if (effect->handleA != 0) {
        ref_handle_mark_release(&effect->handleA);
        effect->handleA = 0;
    }
    if (effect->handleB != 0) {
        ref_handle_mark_release(&effect->handleB);
        effect->handleB = 0;
    }
    if (effect->handleD != 0) {
        ref_handle_mark_release(&effect->handleD);
        effect->handleD = 0;
    }
    if (effect->handleC != 0) {
        ref_handle_mark_release(&effect->handleC);
        effect->handleC = 0;
    }
    release_two_ref_handles(effect);
    s_list_drain(&effect->list);
    s_list_dtor(&effect->list);
    bit_array2_d_slot_00(&effect->bitArray);
    return effect;
}

/* Returns one row of the field view's 2x2 floor checkerboard palette table:
 * rowIndex 0 or 1 selects one of the two u16 rows, each holding two packed u8
 * palette indices consumed by the floor tile renderer (the field view writer
 * fills them, and the floor draw code reads a byte via rowIndex/row parity).
 * The fieldView argument is unused by this accessor.
 * NOTE (same execution): no byte-identical twin is known; other table accessors
 * here return element pointers, none returns this checkerboard row. */
void *field_view_floor_checker_row(s32 fieldView, s32 rowIndex) {
    extern u16 g_field_view_floor_checker_colors;
    return &g_field_view_floor_checker_colors + rowIndex;
}

/* Build a 16-bit field-view BG-map entry: tileIndex in bits 0-11 and the palette
 * bank in bits 12-15. The fieldView argument is unused (kept for the original
 * signature), so the entry depends only on palette and tileIndex.
 * NOTE (same execution): no byte-identical twin is known; other tilemap writers
 * pack this word inline instead of calling this helper. */
u16 field_view_tilemap_entry(s32 fieldView, s32 palette, s32 tileIndex) {
    return (u16)(tileIndex | (palette << FIELD_VIEW_TILEMAP_PALETTE_SHIFT));
}

/* Free the two directly-owned effects of a field-scene map effect: effectA at
 * +104 and effectB at +132, each only when non-null.  Called by
 * field_map_effect_destroy before it releases the ref handles and containers.
 * NOTE (same execution): release_two_ref_handles and
 * sim_patrol_entity_command_release_ref_handles share this null-test/bail
 * skeleton, but release ref handles and clear their slots instead of freeing
 * direct effects; no byte-identical twin of this routine exists. */
void field_map_effect_free_direct_effects(void *effect) {
    M2C_UNK effect_free();
    FieldMapEffect *map = effect;

    if (map->effectA != 0) {
        effect_free();
    }
    if (map->effectB == 0) {
        return;
    }
    effect_free();
}

/* Effect-task callback: tail-call through the field floor palette thunk to
 * field_floor_palette_init, forwarding its argument registers unchanged.
 * SAME EXECUTION: that linker thunk is the byte-identical ldr r12 / bx r12
 * tail branch; fx_add and catalog_object_resolve are the same parameterless
 * tail-call shape. */
 void field_floor_palette_task(void) {
     M2C_UNK field_floor_palette_init_thunk();
     field_floor_palette_init_thunk();
 }

s32 effect_task_create(void *, void *, s32, void *, s32 *, s32);
extern M2C_UNK g_field_view_resource_bank;
extern M2C_UNK g_effect_task_mgr;
void field_map_effect_start_palette_task(s32 *effect) {
    /* Lazily start the field floor palette effect task: the object's +0 word is
     * the task handle, so create it only while that handle is still zero.
     * NOTE (same execution): grid_overlay_start_draw_task uses the same
     * null-check-then-create skeleton with another owner/priority/callback. */
    if (*effect != 0)
        return;
    *effect = effect_task_create(&g_effect_task_mgr, &g_field_view_resource_bank, FIELD_MAP_PALETTE_TASK_PRIORITY, &field_floor_palette_task, effect, 0);
}

/* Release the effect task whose handle is stored at *effectTaskHandle: if the
 * handle is non-null, mark that task for release and zero the stored handle.
 * NOTE (same execution): func_02082510, sim_combat_stand_ground_release_timer,
 * sim_combat_hold_position_release_timer and shop_menu_release_timer use this
 * same null-test/bail-and-clear shape with a different callee, so no
 * byte-identical twin of this routine exists. */
void release_effect_task_handle(s32 *effectTaskHandle) {
    void effect_task_release(void);
    if (*effectTaskHandle == 0) {
        return;
    }
    effect_task_release();
    *effectTaskHandle = 0;
}

/* Returns 1 when the field view's 2-bit marker mode enables the highlight colour
 * (modes 0/1), 0 for modes 2/3. Used by field_marker_set_highlight_color.
 * NOTE (same execution): no byte-identical twin is known; other 2-bit mode tests
 * exist, but none shares this exact field-view marker mode check. */
s32 field_view_marker_highlight_enabled(void *fieldView) {
    if ((u32)(M2C_FIELD(fieldView, s32 *, FIELD_VIEW_MARKER_MODE) & FIELD_VIEW_MARKER_MODE_MASK) < FIELD_VIEW_MARKER_MODE_ACTIVE_LIMIT) {
        return 1;
    }
    return 0;
}

/* Walks the field view's highlighted-entity list and writes the highlight colour
 * to *color when entityId is listed while the view's 2-bit marker mode allows it.
 * NOTE (same execution): no byte-identical twin is known; the next-at-+4 /
 * payload-at-+8 list walk resembles inventory_clear_applied_upgrades, which erases records instead. */
void field_marker_set_highlight_color(void *fieldView, s32 entityId, s8 *color) {
    FieldViewMarkerEntry *entry;

    entry = M2C_FIELD(fieldView, FieldViewMarkerEntry **, FIELD_VIEW_MARKER_LIST);
    if (entry == NULL) {
        return;
    }
    do {
        if ((M2C_FIELD(entry, s32 *, FIELD_MARKER_ENTRY_ENTITY) == entityId) && (field_view_marker_highlight_enabled(fieldView) != 0)) {
            *color = FIELD_MARKER_HIGHLIGHT_COLOR;
        }
        entry = M2C_FIELD(entry, FieldViewMarkerEntry **, FIELD_MARKER_ENTRY_NEXT);
    } while (entry != NULL);
}

#pragma optimization_level 4
/* Same execution as the original: the only differences from the target are a
 * 3-cycle of callee-saved register homes (wide/h, w, x) and one redundant
 * colour byte mask before draw_hline_4bpp. No same-execution sibling function
 * exists for this routine. */
void field_marker_draw_wide(void *arg0, void *arg1, u8 arg2) {
u32 func_02001170(u32);
void func_020f2bd4(void *,u32);
void *func_0205be04(void *,s32);
u8 field_view_floor_to_canvas_coord(void *,u32);
void func_020254b4(void *,u32,u32,u8,u8);
void func_0202579c(void *,u32,u32,u8,u8);
u8 rect[8];
s32 wide; u8 h,y,w,x; s32 end; u8 *p;
func_020f2bd4(rect,func_02001170(M2C_FIELD(arg1,u32 *,224)));
wide=rect[4]>rect[5];
x=field_view_floor_to_canvas_coord(arg0,M2C_FIELD(func_0205be04(arg1,0),u8 *,4));
y=field_view_floor_to_canvas_coord(arg0,M2C_FIELD(func_0205be04(arg1,0),u8 *,5));
p=func_0205be04(arg1,0); w=(u8)(field_view_floor_to_canvas_coord(arg0,p[4]+rect[4])-x);
p=func_0205be04(arg1,0); h=(u8)(field_view_floor_to_canvas_coord(arg0,p[5]+rect[5])-y+1);
if(wide){
end=y+h;if(end>=128)end=128;h=(u8)end;
for(;y<=h;y=(u8)(y+1))func_020254b4(arg0,x,y,w,(int)arg2);
}else{
end=x+w;if(end>=128)end=128;w=(u8)end;
for(;x<=w;x=(u8)(x+1))func_0202579c(arg0,x,y,h,arg2);
}
}
#pragma optimization_level 3
s32 canvas_get_row(void *canvas, u32 row) {
    /* Byte address of a row in the 4bpp planar canvas bitmap: the base pointer
     * plus a swizzled offset that groups eight rows into each 512-byte tile row
     * (512-byte step per tile row, 4-byte step within a group). */
    return M2C_FIELD(canvas, s32 *, CANVAS_ROW_BASE) + (((row << 29) >> 27) + ((row >> 3) << 9));
}

/* Fills a clipped horizontal run of 4bpp pixels with a repeated palette index.
 * draw_vline_4bpp runs the same clipping/fill with the axes swapped; both mark
 * the words they write dirty through canvas_mark_dirty. */
void draw_hline_4bpp(void *canvas, u32 x, u32 y, u8 width, u8 colorIdx) {
    s32 canvas_get_row(void *, u32);
    void canvas_mark_dirty(void *, s32);
    extern M2C_UNK g_draw_layer;
    u8 *data = canvas;
    int endX, xInt = x;
    u8 firstWord, lastWord, midWords;
    u32 packedColor, leftMask, leftWord, rightMask, rightWord;
    u32 *dst;
    if (y < M2C_FIELD(&g_draw_layer, u8 *, DRAW_LAYER_YMIN))
        return;
    if (y > M2C_FIELD(&g_draw_layer, u8 *, DRAW_LAYER_YMAX))
        return;
    if (xInt + width < data[CANVAS_CLIP_XMIN])
        return;
    if (x > data[CANVAS_CLIP_XMAX])
        return;
    if (y < data[CANVAS_CLIP_YMIN])
        return;
    if (y > data[CANVAS_CLIP_YMAX])
        return;
    if (x < data[CANVAS_CLIP_XMIN]) {
        width -= data[CANVAS_CLIP_XMIN] - x;
        x = data[CANVAS_CLIP_XMIN];
    }
    if ((int)(x + width) > data[CANVAS_CLIP_XMAX])
        width = data[CANVAS_CLIP_XMAX] + 1 - x;
    if (!width)
        return;
    packedColor = (colorIdx << 28) + (colorIdx << 24) + (colorIdx << 20) + (colorIdx << 16) + (colorIdx << 12) + (colorIdx << 8) + (colorIdx << 4) + colorIdx;
    endX = x + (u8)(width - 1);
    firstWord = x / 8;
    lastWord = endX / 8;
    switch ((int)x % 8) {
    case 0:
        leftWord = packedColor;
        leftMask = 0;
        break;
    case 1:
        leftWord = packedColor & ~15;
        leftMask = 15;
        break;
    case 2:
        leftWord = packedColor & ~255;
        leftMask = 255;
        break;
    case 3:
        leftWord = packedColor & ~4095;
        leftMask = 4095;
        break;
    case 4:
        leftWord = packedColor & ~65535;
        leftMask = 65535;
        break;
    case 5:
        leftWord = packedColor & ~1048575;
        leftMask = 1048575;
        break;
    case 6:
        leftWord = packedColor & 4278190080U;
        leftMask = 16777215;
        break;
    case 7:
        leftWord = packedColor & 4026531840U;
        leftMask = 268435455;
        break;
    }
    rightWord = 0;
    rightMask = 0;
    switch (endX % 8) {
    case 0:
        rightWord = packedColor & 15;
        rightMask -= 16;
        break;
    case 1:
        rightWord = packedColor & 255;
        rightMask -= 256;
        break;
    case 2:
        rightWord = packedColor & 4095;
        rightMask -= 4096;
        break;
    case 3:
        rightWord = packedColor & 65535;
        rightMask -= 65536;
        break;
    case 4:
        rightWord = packedColor & 1048575;
        rightMask = ~1048575;
        break;
    case 5:
        rightWord = packedColor & 16777215;
        rightMask = ~16777215;
        break;
    case 6:
        rightWord = packedColor & 268435455;
        rightMask = ~268435455;
        break;
    case 7:
        rightWord = packedColor;
        break;
    }
    dst = (u32 *)(canvas_get_row(canvas, y) + firstWord * 32);
    if (firstWord == lastWord) {
        canvas_mark_dirty(canvas, (s32)dst);
        *dst = (leftWord & rightWord) | (*dst & (leftMask | rightMask));
        return;
    }
    canvas_mark_dirty(canvas, (s32)dst);
    *dst = (*dst & leftMask) | leftWord;
    dst += 8;
    midWords = lastWord - firstWord - 1;
    if (midWords--) {
        do {
            canvas_mark_dirty(canvas, (s32)dst);
            *dst = packedColor;
            dst += 8;
        } while (midWords--);
    }
    canvas_mark_dirty(canvas, (s32)dst);
    *dst = (*dst & rightMask) | rightWord;
}

#pragma optimization_level 3
/* Fills a clipped vertical run of 4bpp palette-index pixels into a planar canvas.
 * Same execution as draw_hline_4bpp with x/y swapped: both clip against
 * g_draw_layer's row band and the canvas clip rectangle, then merge one nibble
 * into the packed word for each row and mark it dirty. */
void draw_vline_4bpp(void *canvas, u32 x, u32 y, u8 height, volatile u8 colorIdx) {
    void canvas_mark_dirty_byte(void *, s32);
    extern M2C_UNK g_draw_layer;
    u8 *data = canvas;
    u32 lo, hi;
    s32 base, off;
    u32 mask;
    u8 value;
    u8 val;
    lo = M2C_FIELD(&g_draw_layer, u8 *, DRAW_LAYER_YMIN);
    if ((s32)(y + height) < (s32)lo)
        return;
    hi = M2C_FIELD(&g_draw_layer, u8 *, DRAW_LAYER_YMAX);
    if (y > hi)
        return;
    if (y < lo) {
        height = height - (lo - y);
        y = lo;
    }
    if ((s32)(y + height) > (s32)hi)
        height = hi + 1 - y;
    if (x < (u32)data[CANVAS_CLIP_XMIN])
        return;
    if (x > (u32)data[CANVAS_CLIP_XMAX])
        return;
    lo = data[CANVAS_CLIP_YMIN];
    if ((s32)(y + height) < (s32)lo)
        return;
    hi = data[CANVAS_CLIP_YMAX];
    if (y > hi)
        return;
    if (y < lo) {
        height = height - (lo - y);
        y = lo;
    }
    if ((s32)(y + height) > (s32)hi)
        height = hi + 1 - y;
    if (height == 0)
        return;
    {
        u8 color = colorIdx * 17;
        switch ((s32)x % 2) {
        case 0:
            value = color & 15;
            mask = 240;
            break;
        case 1:
            value = color & 240;
            mask = 15;
            break;
        }
    }
    off = ((x >> 3) << 5) + (s32)(x >> 1) % 4;
    hi = y + height;
    for (; y < hi; y++) {
        base = canvas_get_row(canvas, y);
        canvas_mark_dirty_byte(canvas, base + off);
        val = M2C_FIELD(base + off, u8 *, 0);
        val = value | (val & mask);
        M2C_FIELD(base + off, u8 *, 0) = val;
    }
}
/* Draw one 4bpp field-marker cell at (x, y) into the canvas, clipped to the
 * current draw layer's row band and the canvas clip rectangle; the marker
 * colour nibble is merged into the packed canvas byte. NOTE (same execution):
 * the nibble split, byte offset, dirty hook and masked byte store are the same
 * per-cell sequence draw_vline_4bpp runs for each row of a vertical run. */
void field_marker_draw_tile(void *canvas, u32 x, u32 y, u32 color) {
    s32 canvas_get_row(void *, u32);
    void canvas_mark_dirty_byte(void *, s32);
    extern M2C_UNK g_draw_layer;
    u32 keep_mask;
    u32 value;
    s32 offset;
    s32 row_base;
    u8 val;

    if (y < (u32)M2C_FIELD(&g_draw_layer, u8 *, DRAW_LAYER_YMIN)) {
        return;
    }
    if (y > (u32)M2C_FIELD(&g_draw_layer, u8 *, DRAW_LAYER_YMAX)) {
        return;
    }
    if ((x >= (u32)M2C_FIELD(canvas, u8 *, CANVAS_CLIP_XMIN)) && (y >= (u32)M2C_FIELD(canvas, u8 *, CANVAS_CLIP_YMIN))) {
        if ((x <= (u32)M2C_FIELD(canvas, u8 *, CANVAS_CLIP_XMAX)) && (y <= (u32)M2C_FIELD(canvas, u8 *, CANVAS_CLIP_YMAX))) {
            switch ((s32)x % 2) {
            case 0:
                value = color;
                keep_mask = 240;
                break;
            case 1:
                value = (color << 4) & 255;
                keep_mask = 15;
                break;
            }
            offset = ((s32)(x >> 1) % 4) + ((x >> 3) << 5);
            row_base = canvas_get_row(canvas, y);
            canvas_mark_dirty_byte(canvas, row_base + offset);
            val = M2C_FIELD(row_base + offset, u8 *, 0);
            val = value | (val & keep_mask);
            M2C_FIELD(row_base + offset, u8 *, 0) = val;
        }
    }
}
#pragma optimization_level 3
/* Draw a 2x2 block of tiles at (x, y), clamped to 94 so x+1/y+1 stay in range.
   field_marker_draw_tile's real ABI takes u8 coordinates; the cast below restores that
   ABI for these calls (the file-level definition uses u32), which is what the
   original unit saw. Same execution as four field_marker_draw_tile calls at
   (x,y), (x+1,y), (x,y+1), (x+1,y+1). */
void field_marker_draw_2x2_tile(void *arg0, u8 arg1, u8 arg2, u32 arg3) {
    typedef void (*PF)(void *, u8, u8, u32);

    if (arg1 >= 95) {
        arg1 = 94;
    }
    if (arg2 >= 95) {
        arg2 = 94;
    }
    ((PF)field_marker_draw_tile)(arg0, arg1, arg2, arg3);
    ((PF)field_marker_draw_tile)(arg0, arg1 + 1, arg2, arg3);
    ((PF)field_marker_draw_tile)(arg0, arg1, arg2 + 1, arg3);
    ((PF)field_marker_draw_tile)(arg0, arg1 + 1, arg2 + 1, arg3);
}
/* Return true when the entity's kind (7..16) makes its field marker occupy a
 * 2x2 tile block; kinds 17 (wide sprite), 18/19 and non-usable kinds render as
 * a single tile. The caller picks the matching draw routine from this result. */
s32 field_marker_uses_2x2_tile(void *entity) {
    s32 inUsableRange, skipRecheck, result, valid;
    u8 kind;
    void *detail;

    detail = M2C_FIELD(entity, void **, 352);
    kind = M2C_FIELD(M2C_FIELD(detail, void **, 8), u8 *, 92);
    switch (kind) {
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
        inUsableRange = 1;
        break;
    default:
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        inUsableRange = 0;
        break;
    }
    if (inUsableRange) {
        switch (kind) {
        case FIELD_MARK_KIND_EXCEPT:
        case FIELD_MARK_KIND_2X2_MAX:
        case FIELD_MARK_KIND_WIDE:
        case 18:
        case 19:
            skipRecheck = 0;
            break;
        default:
            goto yes;
        }
    } else {
        skipRecheck = 0;
        goto tail;
    }
    goto tail;
yes:
    skipRecheck = 1;
tail:
    result = 1;
    valid = result;
    if (skipRecheck == 0 && M2C_FIELD(M2C_FIELD(detail, void *volatile *, 8), volatile u8 *, 92) != FIELD_MARK_KIND_EXCEPT)
        valid = 0;
    if (valid == 0) {
        if (M2C_FIELD(M2C_FIELD(detail, void *volatile *, 8), volatile u8 *, 92) != FIELD_MARK_KIND_2X2_MAX)
            result = 0;
    }
    return result;
}
