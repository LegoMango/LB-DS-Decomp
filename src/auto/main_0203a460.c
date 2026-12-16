/* 18 functions from 0x02039EE8 to 0x0203ABC8 (main), found by ds-decomp. */
#include "common.h"
extern void *g_current_floor;

#pragma optimization_level 3

#pragma optimization_level 4

/* Decodes a fog-of-war tile mask into two groups of three s16 tile ids for the
 * field view: the mask selects a six-byte shape in g_fow_tile_shape_ids. The
 * leading argument is passed in but unused. NOTE (same execution): no whole-
 * function twin; this only decodes masks built by field_get_fow_tile_mask. */
void field_fow_decode_tile_ids(M2C_UNK unused, void *outA, void *outB, s32 fowMask) {
    extern u8 g_fow_tile_shape_ids[];
    extern u8 g_fow_mask_shape_index[];
    u32 shapeOffset;
    u8 *shapeIds;

    shapeOffset = g_fow_mask_shape_index[fowMask] * FOW_TILE_SHAPE_STRIDE;
    shapeIds = &g_fow_tile_shape_ids[shapeOffset];
    M2C_FIELD(outA, s16 *, 0) = g_fow_tile_shape_ids[shapeOffset];
    M2C_FIELD(outA, s16 *, 2) = shapeIds[1];
    M2C_FIELD(outA, s16 *, 4) = shapeIds[2];
    M2C_FIELD(outB, s16 *, 0) = shapeIds[3];
    M2C_FIELD(outB, s16 *, 2) = shapeIds[4];
    M2C_FIELD(outB, s16 *, 4) = shapeIds[5];
}

#pragma optimization_level 4
