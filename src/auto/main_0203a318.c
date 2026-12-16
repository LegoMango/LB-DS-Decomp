/* 18 functions from 0x02039EE8 to 0x0203ABC8 (main), found by ds-decomp. */
#include "common.h"
extern void *g_current_floor;

#pragma optimization_level 3

#pragma optimization_level 4

/*
 * field_get_fow_tile_mask - returns a two-bit-per-tile code for the five tiles in
 * the cross (above, left, centre, right, below) around a ByteBoardPos: 2 when the
 * tile is visible in the primary fog field, 1 when only in the secondary field,
 * 0 otherwise.  Query/debug input forces the primary code; the caller indexes a
 * fog tile-graphics table with the result.
 * NOTE (same execution): no byte-for-byte twin is known; effect_tiles_visible and
 * the visibility test in main_020A90C4.c share the getInputFlags / get_query_state
 * / query_state_is_active override prefix, and the two field probes used here are
 * field_pos_in_bounds and field_pos_is_visible.
 */
u16 field_get_fow_tile_mask(void *boardPos) {
    u8 *getInputFlags();
    M2C_UNK get_query_state();
    s32 query_state_is_active();
    s32 field_pos_is_visible(s32, M2C_UNK *);
    s32 field_pos_in_bounds(s32, M2C_UNK *);
    M2C_UNK init_byte_board_pos(M2C_UNK *, u8, u8);
    extern void *g_field_view;
    void *pos;
    s32 fowSecondary;
    s32 leftDx;
    s32 neighborPos[2];
    s32 forceVisible;
    s32 inputActive;
    s32 fowPrimary;
    u16 mask;
    s32 shift;
    s32 dy;
    s32 dxEnd;
    s32 dx;

    forceVisible = 1;
    pos = boardPos;
    fowSecondary = M2C_FIELD(g_field_view, s32 *, FIELD_VIEW_FOW_SECONDARY);
    inputActive = forceVisible;
    fowPrimary = M2C_FIELD(g_field_view, s32 *, FIELD_VIEW_FOW_PRIMARY);
    if ((*getInputFlags() == 0) && (M2C_FIELD(getInputFlags(), u8 *, 31) == 0)) {
        inputActive = 0;
    }
    if (inputActive == 0) {
        get_query_state();
        if (query_state_is_active() == 0) {
            forceVisible = 0;
        }
    }
    mask = 0;
    dy = mask - 1;
    shift = mask;
    leftDx = dy;
    do {
        dx = 0;
        dxEnd = 0;
        if (dy == 0) {
            dx = leftDx;
            dxEnd = 1;
        }
        if (dx <= dxEnd) {
            do {
                init_byte_board_pos(neighborPos, (u8) (dx + M2C_FIELD(pos, u8 *, BOARD_POS_TILE_X)), (u8) (dy + M2C_FIELD(pos, u8 *, BOARD_POS_TILE_Y)));
                if (field_pos_in_bounds(fowPrimary, neighborPos) != 0) {
                    if ((forceVisible != 0) || (field_pos_is_visible(fowPrimary, neighborPos) != 0)) {
                        mask |= 2 << shift;
                    } else if (field_pos_is_visible(fowSecondary, neighborPos) != 0) {
                        mask |= 1 << shift;
                    }
                }
                shift += 2;
                dx += 1;
            } while (dx <= dxEnd);
        }
        dy += 1;
    } while (dy < 2);
    return mask;
}

