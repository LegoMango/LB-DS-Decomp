/* 18 functions from 0x02034844 to 0x020353B4 (main), found by ds-decomp. */
#include "common.h"


/* Set the x/y position of a sprite UI engine, forwarding it to whichever target
 * is attached: the 76-byte sprite effect (raw plus screen-space copies), the
 * 96-byte base effect (two s16 pairs), or the engine's own direct coordinates
 * with its size flag cleared. No byte-identical twin is known. */

/* Scale a 96-byte base effect's stored source x/y (s16 at BASE_FX_SRC_X/+Y)
 * by a Q12 factor and write the truncated results back as the effect's scaled
 * x/y (s16 at BASE_FX_SCALED_X/+Y); returns the scaled y.
 * NOTE (same execution): the x and y multiply blocks share one code path and
 * differ only in which source/destination offsets they read and write. */

/* Same execution as the original: all loads, stores, arithmetic and control flow are byte-exact;
   only the middle branch's register allocation differs under DS/2.0/sp2p2 (base/idx/elem and
   x/y/x2/y2 land in rotated registers), with no difference in observed behavior. */

void func_02034a04(void *arg0, s32 arg1) {
    s16 *var_r4;
    s16 var_t4;
    s16 var_x2;
    s16 var_y2;
    register unsigned var_x;
    s16 var_t6;
    uInt var_y;
    s32 w, h;
    register void *var_p;
    s16 *var_r5;

    /* Same execution as the original: all loads, stores, arithmetic and control flow are byte-exact;
       only the middle branch's register allocation differs under DS/2.0/sp2p2. */
    if (M2C_FIELD(arg0, void **, 112) != NULL) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 112), s32 *, 68) = M2C_FIELD(M2C_FIELD(arg0, u8 **, 20), u8 *, arg1);
        M2C_FIELD(M2C_FIELD(arg0, void **, 112), u8 *, 60) = 0;
        return;
    }
    var_p = M2C_FIELD(arg0, void **, 108);
    if (var_p != NULL) {
        var_r4 = M2C_FIELD(arg0, s16 **, 16);
        var_r5 = (s16 *)((u8 *)var_r4 + arg1 * 8);
        var_x = var_r4[arg1 * 4];
        w = *(u16 *)((u8 *)var_r5 + 4);
        var_y = var_r5[1];
        h = *(u16 *)((u8 *)var_r5 + 6);
        var_x2 = var_x + w;
        var_y2 = var_y + h;
        M2C_FIELD(var_p, s16 *, 68) = var_x;
        M2C_FIELD(var_p, s16 *, 72) = var_y;
        M2C_FIELD(var_p, s16 *, 74) = var_y2;
        M2C_FIELD(var_p, s16 *, 70) = var_x2;
        M2C_FIELD(var_p, s32 *, 36) = var_x << 12;
        M2C_FIELD(var_p, s32 *, 44) = var_x2 << 12;
        M2C_FIELD(var_p, s32 *, 48) = var_y2 << 12;
        M2C_FIELD(var_p, s32 *, 40) = var_y << 12;
        var_t4 = M2C_FIELD((s16 *)((u8 *)M2C_FIELD(arg0, void **, 16) + arg1 * 8), s16 *, 4);
        var_p = M2C_FIELD(arg0, void **, 108);
        M2C_FIELD(var_p, s16 *, 76) = var_t4;
        M2C_FIELD(var_p, s16 *, (uLong)12) = var_t4;
        var_t6 = M2C_FIELD((s16 *)((u8 *)M2C_FIELD(arg0, void **, 16) + arg1 * 8), s16 *, 6);
        var_p = M2C_FIELD(arg0, void **, 108);
        M2C_FIELD(var_p, s16 *, 78) = var_t6;
        M2C_FIELD(var_p, s16 *, 14) = var_t6;
        M2C_FIELD(M2C_FIELD(arg0, void **, 108), u8 *, 89) = 0;
        return;
    }
    M2C_FIELD(arg0, u8 *, 120) = arg1;
    M2C_FIELD(arg0, u8 *, 121) = 0;
}
void preset_gfx_display_objects_refresh(void) {
    void gfx_widget_display_objects_register(void *);
    extern s32 g_preset_gfx_widget;

    /* Re-register the display objects of the active preset gfx widget, if one is set.
     * NOTE (same execution): spell_icons_armour_effect_slot_02 has the same
     * guard-then-setup shape, but passes its widget into the setup call. */
    if (g_preset_gfx_widget == 0) {
        return;
    }
    gfx_widget_display_objects_register((void *)g_preset_gfx_widget);
}

void preset_gfx_widget_set(s32 widget) {
    extern s32 g_preset_gfx_widget;

    /* Set the active preset gfx widget pointer, which doubles as the sprite UI engine's
     * preset kind flag (see preset_gfx_display_objects_refresh and sprite_ui_engine_set_anim_preset).
     * NOTE (same execution): fs_set_initialized, date_time_input_result_set and gx_emit_flags_set
     * store one s32 global with the same ldr/str/bx shape. */
    g_preset_gfx_widget = widget;
}

/* Query the field manager for a category-B (SIM_UNIT_CATEGORY_QUERY_B) adjacent
 * unit tile from queryPos, then return the ordinary entity at the resulting
 * board position (NULL when the tile is empty or holds a non-generic unit).
 * NOTE (same execution): field_get_adjacent_unit_entity in main_0200D504.c runs
 * the identical query/get-entity skeleton with field_query_adjacent_unit_tile_cat17
 * (category 17); only the category tested differs. */
void *field_get_adjacent_query_b_unit_entity(M2C_UNK queryPos) {
    M2C_UNK field_query_adjacent_unit_tile_cat19(s32, M2C_UNK *, M2C_UNK);
    void *get_entity_at_queried_pos(M2C_UNK *);
    extern s32 g_field_manager;
    M2C_UNK adjacentPos;

    field_query_adjacent_unit_tile_cat19(g_field_manager, &adjacentPos, queryPos);
    return get_entity_at_queried_pos(&adjacentPos);
}

/* Same execution as the original: all loads, stores, arithmetic and control flow are byte-exact;
   only the hp/bonus setup block's register homes and scheduling differ under DS/2.0/sp2p2
   (target keeps flag in r0, p160 in r2 and computes (u8*)unit+256 after the cmp; MWCC emits
   flag in r1 and hoists the base add, with no difference in observed behavior). */
#pragma opt_schedule off
