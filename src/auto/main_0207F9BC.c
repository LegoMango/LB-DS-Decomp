/* 14 functions from 0x0207F9BC to 0x02080898 (main), found by ds-decomp. */
/* Spatial/AI placement helpers: scoring reachable tiles for unit actions,
   stepping along a direction until a collision, scanning a ring of candidate
   positions, and filling the shuffled direction lookup tables. */
#include "common.h"
#pragma cplusplus on
class CallbackVirtual {
public:
    virtual s32 method(u8 *);
};
#pragma cplusplus off
s32 scan_placement_ring(u8 *, u8 *, u8 *, s32, void *);

typedef struct {
    u8 a;
    u8 b;
} Struct_TwoBytes;

/* Find the best tile for placing an action around `unit`: build the candidate
 * list for the item's footprint, return an exact/footprint match immediately,
 * otherwise score every legal candidate and keep the best one in `outPos`
 * (+4/+5). `allowBlocked == 0` also rejects tiles reported by placement_is_blocked.
 * Returns 1 on success, 0 when no legal candidate exists.
 * No byte-identical twin exists; step_toward_target_tile performs a related but distinct
 * directed step toward a target, so it is NOT the same execution.
 */
s32 find_best_placement_tile(void *outPos, void *unit, u8 itemId, s32 range, u8 allowBlocked) {
    s32 get_unit_board_pos(void *, s32);
    void stack_pos_list_init(void *, s32);
    void collect_footprint_border_positions(void *, void *, s32);
    void *catalog_get_part_offset(void *);
    void vector2u8_init(void *);
    void copy_byte_board_pos(void *, s32);
    s32 stack_pos_list_contains(void *, void *);
    void stack_pos_list_destructor(void *);
    void placement_best_score_reset(s32 *);
    s32 board_pos_list_count(void *);
    void *func_020ef4b4(void *, s32);
    s32 Entity_CheckPlacement(s32, void *, u8, s32, void *, s32);
    s32 placement_is_blocked(void *, void *, void *);
    void board_pos_distance_sq(void *, void *, s32);
    s32 fx_less(void *, void *);
    void fx_copy(void *, void *);
    void init_byte_board_pos(void *, s32, s32);
    extern M2C_UNK g_default_pos_vtable, g_default_pos_pair;
    extern s32 g_field_manager;
    u8 candidateTiles[160], footprintOffset[8], testPos[8];
    s32 bestScore, scoreValue;
    u8 collisionQuery[8];
    s32 bestScoreCopy, scoreCopy;
    u8 zeroPos[8];
    s32 originPos, bestIndex, count, i, j, useCandidate, strict;
    void *obj;

    originPos = get_unit_board_pos(unit, 0);
    stack_pos_list_init(candidateTiles, 1);
    collect_footprint_border_positions(candidateTiles, (void *)(u32)itemId, range);
    obj = catalog_get_part_offset(*(void **)((u8 *)unit + 224));
    if (((EntitySize *)obj)->width > 1 || ((EntitySize *)obj)->height > 1) {
        vector2u8_init(footprintOffset);
        footprintOffset[4] = 0;
        while (footprintOffset[4] < ((EntitySize *)obj)->width) {
            footprintOffset[5] = 0;
            while (footprintOffset[5] < ((EntitySize *)obj)->height) {
                copy_byte_board_pos(testPos, originPos);
                testPos[4] += footprintOffset[4];
                testPos[5] += footprintOffset[5];
                if (stack_pos_list_contains(candidateTiles, testPos)) {
                    ((u8 *)outPos)[4] = testPos[4];
                    ((u8 *)outPos)[5] = testPos[5];
                    stack_pos_list_destructor(candidateTiles);
                    return 1;
                }
                footprintOffset[5]++;
            }
            footprintOffset[4]++;
        }
    } else if (stack_pos_list_contains(candidateTiles, (void *)originPos)) {
        ((u8 *)outPos)[4] = ((u8 *)originPos)[4];
        ((u8 *)outPos)[5] = ((u8 *)originPos)[5];
        stack_pos_list_destructor(candidateTiles);
        return 1;
    }
    bestIndex = -1;
    placement_best_score_reset(&bestScore);
    i = 0;
    count = board_pos_list_count(candidateTiles);
    if (count > 0) {
        strict = (allowBlocked == 0);
        do {
            *(s32 *)collisionQuery = (s32)&g_default_pos_vtable;
            collisionQuery[4] = *((u8 *)&g_default_pos_pair + 4);
            useCandidate = 0;
            if (Entity_CheckPlacement((s32)unit, func_020ef4b4(candidateTiles, i), 0, 0, collisionQuery, 0)) {
                s32 valid = 1;
                if (!strict) {
                    void *manager = (void *)g_field_manager;
                    if (placement_is_blocked(manager, unit, func_020ef4b4(candidateTiles, i)))
                        valid = 0;
                }
                if (valid)
                    useCandidate = 1;
            }
            if (useCandidate) {
                board_pos_distance_sq(&scoreValue, (void *)originPos, (s32)func_020ef4b4(candidateTiles, i));
                bestScoreCopy = bestScore;
                if (fx_less(&scoreValue, &bestScoreCopy)) {
                    scoreCopy = scoreValue;
                    fx_copy(&bestScore, &scoreCopy);
                    bestIndex = i;
                }
            }
            i++;
            count = board_pos_list_count(candidateTiles);
        } while (i < count);
    }
    if (bestIndex == -1) {
        init_byte_board_pos(zeroPos, 0, 0);
        ((u8 *)outPos)[4] = zeroPos[4];
        ((u8 *)outPos)[5] = zeroPos[5];
        stack_pos_list_destructor(candidateTiles);
        return 0;
    }
    obj = func_020ef4b4(candidateTiles, bestIndex);
    ((u8 *)outPos)[4] = ((u8 *)obj)[4];
    ((u8 *)outPos)[5] = ((u8 *)obj)[5];
    stack_pos_list_destructor(candidateTiles);
    return 1;
}

/* Seeds a placement best-score accumulator with the Q12 worst-score sentinel so the
 * first legal candidate wins: stores the literal 0x7FFF000 through the pointer.
 * NOTE (same execution): no byte-identical twin; board_pos_list_nearest_index seeds its
 * best distance with -FX_ONE for the same "first candidate wins" effect. */
void placement_best_score_reset(s32 *pBestScore) {
    *pBestScore = PLACEMENT_SCORE_WORST;
}

/* Step from the unit's current tile toward `target` by `radius` tiles, writing
 * the reached tile to outPos[4]/[5]. The move is computed in 12.12 fixed point:
 * a ratio of radius over the Manhattan distance is applied to each axis offset
 * from the target, rounded by 0.5 and masked to a byte tile coordinate. If the
 * squared distance is already within radius, the unit's own tile is returned;
 * if the candidate tile is blocked (when allowBlocked) the radius is reduced and
 * the search recurses. Returns 1 on success, 0 when the radius reaches zero.
 * Same execution: none — the related find_best_placement_tile scores candidates
 * instead of stepping toward one target. The fx_* helpers used here are thin
 * thunks that share execution with their underlying implementations. */
s32 step_toward_target_tile(u8 *outPos, void *unit, u8 *target, s32 radius, u8 allowBlocked) {
    s32 get_unit_board_pos(void *, s32);
    void copy_byte_board_pos(void *, s32);
    void board_pos_distance_sq(void *, void *, s32);
    s32 fx_less_equal(void *, void *);
    s32 abs_i32(s32);
    void fx_div(void *, void *, void *);
    void fx_mul12(void *, void *, void *);
    void fx_add(void *, void *, void *);
    void fx_copy(void *, void *);
    void init_byte_board_pos(void *, s32, s32);
    s32 placement_is_blocked(void *, void *, void *);
    extern s32 g_field_manager;
    u8 startTile[8];
    volatile s32 radiusSq;
    s32 distSq, stepRatio, scaledDx;
    u8 candidateTile[8];
    s32 sqLimit, stepNum, stepDen, dxScaled, dyScaled, scaledDy, offsetX, roundX, offsetY, roundY;
    s32 tileX, tileY, dy;
    copy_byte_board_pos(startTile, get_unit_board_pos(unit, 0));
    radiusSq = radius * radius << 12;
    board_pos_distance_sq(&distSq, startTile, target);
    sqLimit = radiusSq;
    if (fx_less_equal(&distSq, &sqLimit)) {
        outPos[4] = startTile[4];
        outPos[5] = startTile[5];
        return 1;
    }
    tileX = abs_i32(startTile[4] - target[4]);
    tileY = abs_i32(startTile[5] - target[5]);
    stepNum = radius << 12;
    stepDen = (u16)(tileX + tileY) << 12;
    fx_div(&stepRatio, &stepNum, &stepDen);
    dy = startTile[5] - target[5];
    dxScaled = (startTile[4] - target[4]) << 12;
    fx_mul12(&scaledDx, &stepRatio, &dxScaled);
    roundX = 2048;
    fx_add(&offsetX, &scaledDx, &roundX);
    tileX = (target[4] + ((offsetX >> 12) & 255)) & 255;
    dyScaled = dy << 12;
    fx_mul12(&scaledDy, &stepRatio, &dyScaled);
    fx_copy(&scaledDx, &scaledDy);
    roundY = 2048;
    fx_add(&offsetY, &scaledDx, &roundY);
    tileY = (target[5] + ((offsetY >> 12) & 255)) & 255;
    init_byte_board_pos(candidateTile, tileX, tileY);
    if (!allowBlocked || !placement_is_blocked((void *)g_field_manager, unit, candidateTile)) {
        outPos[4] = tileX;
        outPos[5] = tileY;
        return 1;
    }
    {
        u8 nextRadius = radius - 1;
        if (nextRadius)
            return step_toward_target_tile(outPos, unit, target, nextRadius, allowBlocked);
        return 0;
    }
}

/* Packs a ground-tile query (predicate vtable, wanted tile type, output board pos
 * and origin signature) and scans rings around outPos out to radius for a tile of
 * that type, writing the accepted position back through outPos. SAME EXECUTION:
 * none — occ_grid_nearest_entity_matcher shares the ring scan but packs a
 * different five-word entity descriptor. */
void occ_grid_nearest_ground_type_matcher(s32 outPos, s32 tileType, void *radius, s32 originSig) {
    s32 occ_grid_ring_predicate_scan(s32, void *, void *);
    extern u8 g_occ_grid_nearest_ground_type_predicate_vtable[];
    void *query[4];

    query[OCC_GRID_GROUND_MATCH_TILE_TYPE] = (void *)tileType;
    query[OCC_GRID_GROUND_MATCH_PREDICATE] = g_occ_grid_nearest_ground_type_predicate_vtable;
    query[OCC_GRID_GROUND_MATCH_OUT_POS] = (void *)outPos;
    query[OCC_GRID_GROUND_MATCH_ORIGIN_SIG] = (void *)originSig;
    occ_grid_ring_predicate_scan(outPos, radius, query);
}

#pragma cplusplus on
/* Scan concentric square rings around centerPos (ring = 0..radius-1): for each ring,
   probe the top/bottom edges (edgePosH) and left/right edges (edgePosV); when the
   footprint fits in g_current_floor and the visitor accepts that position, return
   1, otherwise return 0. No execution-equivalent twin exists. */
s32 scan_placement_ring(u8 *centerPos, u8 *searchExtent, u8 *footprint, s32 radius, void *visitor) {
    void init_byte_board_pos(void *, s32, s32);
    s32 floor_contains_footprint(void *, void *, void *);
    extern void *g_current_floor;
    s32 ring, edgeOffset;
    u8 edgePosH[8], edgePosV[8];
    for (ring = 0; ring < radius; ring++) {
        edgeOffset = -(ring + footprint[4]);
        if (edgeOffset <= ring + searchExtent[4]) {
            do {
                init_byte_board_pos(edgePosH, (edgeOffset + centerPos[4]) & 255, (centerPos[5] - (ring + footprint[5])) & 255);
                if (floor_contains_footprint(g_current_floor, edgePosH, footprint) && ((CallbackVirtual *)visitor)->method(edgePosH))
                    return 1;
                edgePosH[5] = ring + (centerPos[5] + searchExtent[5]);
                if (floor_contains_footprint(g_current_floor, edgePosH, footprint) && ((CallbackVirtual *)visitor)->method(edgePosH))
                    return 1;
                edgeOffset++;
            } while (edgeOffset <= ring + searchExtent[4]);
        }
        edgeOffset = -(ring + footprint[5] - 1);
        if (edgeOffset < ring + searchExtent[4] - 1) {
            do {
                init_byte_board_pos(edgePosV, (centerPos[4] - (ring + footprint[4])) & 255, (edgeOffset + centerPos[5]) & 255);
                if (floor_contains_footprint(g_current_floor, edgePosV, footprint) && ((CallbackVirtual *)visitor)->method(edgePosV))
                    return 1;
                edgePosV[4] = ring + (centerPos[4] + searchExtent[4]);
                if (floor_contains_footprint(g_current_floor, edgePosV, footprint) && ((CallbackVirtual *)visitor)->method(edgePosV))
                    return 1;
                edgeOffset++;
            } while (edgeOffset < ring + searchExtent[4] - 1);
        }
    }
    return 0;
}
#pragma cplusplus off

/* Resets the three direction-order lookup tables to identity ordering:
   dir_order_four_a and dir_order_four_b to 0..3 and dir_order_eight to 0..7.
   Counterpart of direction_tables_shuffle, which randomises these same tables.
   NOTE (same execution): no byte-identical twin exists. */
void direction_tables_reset(void) {
    extern u8 dir_order_four_a[];
    extern u8 dir_order_four_b[];
    extern u8 dir_order_eight[];
    u8 i;

    for (i = 0; i < 4; i++) {
        dir_order_four_a[i] = i;
        dir_order_four_b[i] = i;
    }
    for (i = 0; i < 8; i++) {
        dir_order_eight[i] = i;
    }
}

/* Shuffles the global direction-order tables by draining temporary pools of
   direction ids in a random order: ids 2..5 into dir_order_four_a, ids 0..3
   into dir_order_four_b and ids 0..7 into dir_order_eight. */
void direction_tables_shuffle(void) {
    void array_u8_init_growth(void *, s32, s32);
    void array_u8_push(void *, s32);
    s32 rng_get_context(void);
    s32 rng_next_scaled(s32, void *, s32, s32);
    u8 array_u8_erase_at(void *, s32);
    void byte_vector_dtor(void *);
    extern u8 dir_order_four_a[];
    extern u8 dir_order_four_b[];
    extern u8 dir_order_eight[];
    extern u8 g_field_manager_alloc_tag[];
    u8 ids2to5[24];
    u8 ids0to7[24];
    u8 ids0to3[24];
    u32 i;
    s32 pick;
    u8 *dstA;
    u8 *dstB;

    array_u8_init_growth(ids2to5, 4, 0);
    array_u8_push(ids2to5, 2);
    array_u8_push(ids2to5, 3);
    array_u8_push(ids2to5, 4);
    array_u8_push(ids2to5, 5);

    array_u8_init_growth(ids0to7, 8, 0);
    array_u8_push(ids0to7, 0);
    array_u8_push(ids0to7, 1);
    array_u8_push(ids0to7, 2);
    array_u8_push(ids0to7, 3);
    array_u8_push(ids0to7, 4);
    array_u8_push(ids0to7, 5);
    array_u8_push(ids0to7, 6);
    array_u8_push(ids0to7, 7);

    array_u8_init_growth(ids0to3, 4, 0);
    array_u8_push(ids0to3, 0);
    array_u8_push(ids0to3, 1);
    array_u8_push(ids0to3, 2);
    array_u8_push(ids0to3, 3);

    i = 0;
    dstA = dir_order_four_a;
    dstB = dir_order_four_b;
    do {
        pick = rng_next_scaled(rng_get_context(), g_field_manager_alloc_tag, 2418, *(s32 *)(ids2to5 + 8));
        *dstA++ = ((u8 *)*(u32 *)(ids2to5 + 4))[pick];
        array_u8_erase_at(ids2to5, pick);
        pick = rng_next_scaled(rng_get_context(), g_field_manager_alloc_tag, 2422, *(s32 *)(ids0to3 + 8));
        *dstB++ = ((u8 *)*(u32 *)(ids0to3 + 4))[pick];
        array_u8_erase_at(ids0to3, pick);
        i++;
    } while (i < 4);

    i = 0;
    dstA = dir_order_eight;
    do {
        pick = rng_next_scaled(rng_get_context(), g_field_manager_alloc_tag, 2429, *(s32 *)(ids0to7 + 8));
        *dstA++ = ((u8 *)*(u32 *)(ids0to7 + 4))[pick];
        array_u8_erase_at(ids0to7, pick);
        i++;
    } while (i < 8);

    byte_vector_dtor(ids0to3);
    byte_vector_dtor(ids0to7);
    byte_vector_dtor(ids2to5);
}
