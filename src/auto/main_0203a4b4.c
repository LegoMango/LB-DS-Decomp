/* 18 functions from 0x02039EE8 to 0x0203ABC8 (main), found by ds-decomp. */
#include "common.h"
extern void *g_current_floor;

#pragma optimization_level 3

#pragma optimization_level 4

#pragma optimization_level 4

#pragma push
#pragma scheduling off
void func_0203a4b4(void *arg0, s32 arg1) {
    s32 field_tile_is_visible(void *, u32, u32); void *field_bg1_tile_at_xy(u32, u32); void bit_array2_d_alloc_storage(void *, u32, u32); void msl_memcpy(u32, u32, u32); extern u8 field_visibility_grid[24];
    struct GridState { u32 a, b, c, d, src, pad; };
    s16 y = M2C_FIELD(arg0, s16 *, 96);
    u8 row = (y / 8) & 1;
    struct GridState *state = (struct GridState *)field_visibility_grid;
    u32 t1 = state->b;
    u32 t3 = state->d;
    u32 size = t1 * t3;
    u8 *source = (u8 *)state->src;
    u8 *dest = M2C_FIELD(arg0, u8 **, 372);
    s32 same;
    u32 i;
    u8 outer, inner;
    u16 *tile;
    /* Same execution as the other field-visibility refreshers: rebuilds the visible-tile grid. */
    if (source != NULL && dest == NULL) { same = 0; goto check; }
    if (source == NULL && dest != NULL) { same = 0; goto check; }
    for (i = 0; i < size; i++)
        if (source[i] != dest[i]) { same = 0; goto check; }
    same = 1;
check:
    if (same && arg1 == 0) return;
    outer = 0;
    do {
        inner = 0;
        do {
            if (field_tile_is_visible((void *)state, inner, outer) != 0) {
                tile = field_bg1_tile_at_xy(inner, (outer + row) & 255);
                *tile = 100;
            }
            inner++;
        } while (inner < 32);
        outer++;
    } while (outer < 24);
    bit_array2_d_alloc_storage((u8 *)arg0 + 356, state->c, state->d);
    msl_memcpy(state->src, (u32)M2C_FIELD(arg0, void **, 372), M2C_FIELD(arg0, s32 *, 360) * M2C_FIELD(arg0, s32 *, 368));
    M2C_FIELD(arg0, u8 *, 103) = 1;
}
#pragma pop
/* Configure the GfxState render mode for the field-map scene: no flags, index or
 * bank, mode 2, the default palette and the field-map extra bit.
 * NOTE (same execution): GfxState_SetMode is the shared mode-word packer, also
 * called by draw_unit_direction_overlay (main_0203B3AC.c) with a different preset. */
void gfx_state_set_field_map_mode(void) {
    void GfxState_SetMode(s32, s32, s32, s32, s32, s32);
    GfxState_SetMode(0, 0, GFX_MODE_FIELD_MAP, 0, GFX_DEFAULT_PALETTE, GFX_FIELD_MAP_EXTRA);
}
