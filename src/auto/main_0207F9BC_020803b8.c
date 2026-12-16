/* 14 functions from 0x0207F9BC to 0x02080898 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u8 a;
    u8 b;
} Struct_TwoBytes;

static inline void swap_direction_bytes(u8 *table, u32 first, u32 second) {
    u8 first_value = table[first];
    u8 second_value = table[second];
    table[first] = second_value;
    table[second] = first_value;
}

#pragma cplusplus on
struct Cb02080450 {
    virtual s32 invoke(void *arg);
};
static inline s32 call_cb02080450(void *obj, void *arg) {
    return ((Cb02080450 *)obj)->invoke(arg);
}
#pragma cplusplus reset

/* Same execution as the original: swaps bytes in the three 8-entry tables
 * dir_order_four_a (indices a&3, b&3), dir_order_four_b (c&3, d&3) and
 * dir_order_eight (e&7, f&7), where b=a>>2, c=b>>2, d=c>>2, e=d>>2, f=e>>3
 * and a = rng_next_scaled(rng_get_context(), g_field_manager_alloc_tag, 2455, 0).
 * Remaining diff is register allocation only. */
#pragma push
#pragma scheduling off
void func_020803b8(void) {
    s32 rng_get_context(void);
    u32 rng_next_scaled(s32, void *, s32, s32);
    extern u8 g_field_manager_alloc_tag[];
    extern u8 dir_order_four_a[];
    extern u8 dir_order_four_b[];
    extern u8 dir_order_eight[];
    u32 a = rng_next_scaled(rng_get_context(), g_field_manager_alloc_tag, 2455, 0);
    u32 b = a >> 2;
    u32 c = b >> 2;
    u32 d = c >> 2;
    u32 e = d >> 2;
    u32 f = e >> 3;
    u8 a0, a1, b0, b1, e0, e1;

    /* Same execution as the original: swap each pair selected from one RNG value. */
    a0 = dir_order_four_a[a & 3];
    a1 = dir_order_four_a[b & 3];
    dir_order_four_a[a & 3] = a1;
    dir_order_four_a[b & 3] = a0;
    b0 = dir_order_four_b[c & 3];
    b1 = dir_order_four_b[d & 3];
    dir_order_four_b[c & 3] = b1;
    dir_order_four_b[d & 3] = b0;
    e0 = dir_order_eight[e & 7];
    e1 = dir_order_eight[f & 7];
    dir_order_eight[e & 7] = e1;
    dir_order_eight[f & 7] = e0;
}
#pragma pop
/* Same execution as the original: scans board positions in expanding
 * direction orders and invokes the callback on each in-bounds candidate.
 * Remaining diff is register allocation only (r6/r9 counter homes). */
s32 occ_grid_ring_predicate_scan(s32 arg0, void *arg1, void *arg2) {
void copy_byte_board_pos(void *, s32); void vector2u8_init(void *); u32 floor_get_width(void *); u32 floor_get_height(void *);
extern u8 dir_order_four_b[],dir_order_four_a[],dir_order_eight[]; extern void *g_current_floor;
u8 sp20[8],sp18[8],sp10[8]; volatile s32 ret; u32 start; register u8 r4,r5,r6,r8,r9; register u32 r11; register u8 *r10; register u8 r7;
copy_byte_board_pos(sp20,arg0); copy_byte_board_pos(sp18,arg0); ret=0;
for(r8=0;r8<(u32)arg1&&ret==0;r8++){r4=(u8)(-r8);r9=0;while(r9<=r8&&ret==0){
if(r8==0){r6=0;r11=r6;r10=dir_order_four_b;}else if(r9==0){r6=2;r11=5;r10=dir_order_four_a;}else{r6=0;if(r9==r8){r10=dir_order_four_b;r11=3;}else{r10=dir_order_eight;r11=7;}}
start=r6;r5=(u8)(-r9);for(;r6<=r11&&ret==0;r6++){r7=*(r10+(r6-start));vector2u8_init(sp10);
switch(r7){case 0:sp10[4]=(u8)(-r9);sp10[5]=(u8)(-r8);break;case 1:sp10[4]=(u8)(-r9);sp10[5]=r8;break;case 2:sp10[4]=r9;sp10[5]=(u8)(-r8);break;case 3:sp10[4]=r9;sp10[5]=r8;break;case 4:sp10[4]=(u8)(-r8);sp10[5]=r9;break;case 5:sp10[4]=r8;sp10[5]=r9;break;case 6:sp10[4]=(u8)(-r8);sp10[5]=(u8)(-r9);break;case 7:sp10[4]=r8;sp10[5]=(u8)(-r9);break;default:sp10[4]=r9;sp10[5]=r8;break;}
sp10[4]+=sp18[4];sp10[5]+=sp18[5];if(sp10[4]<floor_get_width(g_current_floor)&&sp10[5]<floor_get_height(g_current_floor)){if(call_cb02080450(arg2,sp10)!=0){ret=1;break;}}
}r9++;}
}return ret;
}
/* Return the address of the field manager's per-row occupied-tile count: the u16
 * table at FIELD_MGR_U16_TABLE (+132) indexed by tile row y, which the footprint
 * marking helpers bump or decrement. NOTE (same execution): no byte-identical
 * whole-function twin; catalog_part_count reads the same count from the same
 * address, and the four per-tile footprint helpers in main_0207DB24.c share this
 * pointer when updating it. */
s16 *field_row_tile_count_ptr(s32 fieldManager, s32 tileY) {
    return (s16 *)((u8 *)fieldManager + FIELD_MGR_U16_TABLE + (tileY * 2));
}

/* Return the field manager's live catalog-part count for board row `y`: the
 * FIELD_MGR_U16_TABLE entry at index y, read as s16. Callers use it as a quick
 * "row is empty" gate and decrement it when a footprint tile is unmarked.
 * SAME EXECUTION: no byte-identical twin; field_row_tile_count_ptr computes the same
 * row-table address but returns the pointer instead of reading the count. */
s16 catalog_part_count(s32 field, s32 y) {
    return M2C_FIELD((field + (y * 2)), s16 *, FIELD_MGR_U16_TABLE);
}

/* Occupancy-grid callback for a nearest-ground query: revalidate the query's
 * origin signature against the current board query, then accept a candidate
 * tile whose ground type equals the type requested in the query, writing its
 * x/y to the output ByteBoardPos on a hit. make_pos_signature builds the board-pos
 * signature (mode 0) and pos_signatures_match_thunk is a thunk to pos_signatures_match. */
s32 occ_grid_nearest_ground_type_predicate(void *query, void *candidate_pos) {
    u8 origin_pos[12];
    u8 origin_sig[8];
    u8 tile_pos[12];
    s32 matched;
    void *out_pos;

    make_global_pos_query(origin_pos);
    make_pos_signature(origin_sig, origin_pos, 0);
    if (pos_signatures_match_thunk(M2C_FIELD(query, s32 *, NEAREST_GROUND_QUERY_ORIGIN_SIG), origin_sig) == 0) {
        return 0;
    }
    make_global_pos_query(tile_pos, candidate_pos);
    if (M2C_FIELD(query, s32 *, NEAREST_GROUND_QUERY_TILE_TYPE) == get_pos_tile_type(tile_pos)) {
        matched = 1;
    } else {
        matched = 0;
    }
    if (matched == 0) {
        return matched;
    }
    out_pos = M2C_FIELD(query, void **, NEAREST_GROUND_QUERY_OUT_POS);
    M2C_FIELD(out_pos, u8 *, 4) = (u8)M2C_FIELD(candidate_pos, u8 *, 4);
    M2C_FIELD(out_pos, u8 *, 5) = (u8)M2C_FIELD(candidate_pos, u8 *, 5);
    return matched;
}

/* Occupancy-grid callback: tests one candidate board tile (candidate_pos) against
 * a compact placement-match query (query) with no entity branch -- the bare-part
 * footprint probe must pass and the part-shape/direction probe must find no
 * conflict; on a hit it writes the accepted x/y to the output pos at +12.
 * NOTE (same execution): shares the early-return / write-back tail with
 * occ_grid_location_match_predicate_20718 and occ_grid_nearest_ground_type_predicate;
 * only the probes and the query offsets differ. */
s32 occ_grid_location_match_predicate_20814(void *query, void *candidate_pos) {
    s32 func_020016ac(s32, void *, void *, s32, s32, s32);
    s32 func_0207e2a8(s32, s32, void *);
    extern s32 g_field_manager;
    s32 matched;
    void *out_pos;

    if ((func_020016ac(M2C_FIELD(query, s32 *, OCC_MATCH_QUERY_20814_SRC_REF), candidate_pos, (char *)query + OCC_MATCH_QUERY_20814_SPRITE, M2C_FIELD(query, s32 *, OCC_MATCH_QUERY_20814_ENTITY), 0, 0) != 0) &&
        (func_0207e2a8(g_field_manager, M2C_FIELD(query, s32 *, OCC_MATCH_QUERY_20814_SRC_REF), candidate_pos) == 0)) {
        matched = 1;
    } else {
        matched = 0;
    }
    if (matched == 0) {
        return matched;
    }
    out_pos = M2C_FIELD(query, void **, OCC_MATCH_QUERY_20814_OUT_POS);
    M2C_FIELD(out_pos, u8 *, 4) = (u8)M2C_FIELD(candidate_pos, u8 *, 4);
    M2C_FIELD(out_pos, u8 *, 5) = (u8)M2C_FIELD(candidate_pos, u8 *, 5);
    return matched;
}

/* Occupancy-grid callback: tests one candidate board tile (candidate_pos) against
 * the placement query (query) — Entity_CheckPlacement for a placed entity, or
 * func_020016ac for a bare catalog part — plus an optional secondary overlap
 * probe (footprint_overlaps_occupied_tile, same execution as part_shape_placement_valid) when the
 * query's +8 flag is zero; on a hit it writes the accepted x/y to the output pos
 * at +16. pos_signatures_match_thunk is a thunk to pos_signatures_match. No byte-identical
 * twin: the sibling occ_grid_location_match_predicate_20814 in this file shares
 * the query layout and write-back tail but omits the entity branch. */
s32 occ_grid_location_match_predicate_20718(void *query, void *candidate_pos) {
    s32 func_020016ac(s32, void *, void *, s32, s32, s32);
    s32 pos_signatures_match_thunk(void *, void *);
    s32 Entity_CheckPlacement(s32, void *, u8, s32, void *, s32);
    s32 footprint_overlaps_occupied_tile(s32, s32, void *, u8);
    extern M2C_UNK g_default_pos_vtable, g_default_pos_pair;
    extern s32 g_field_manager;
    u32 default_pos[2];
    s32 placement_ok, matched, entity;
    void *out_pos;

    if ((entity = M2C_FIELD(query, s32 *, OCC_MATCH_QUERY_ENTITY)) == 0) {
        placement_ok = func_020016ac(M2C_FIELD(query, s32 *, OCC_MATCH_QUERY_SRC_REF), candidate_pos, query + OCC_MATCH_QUERY_SPRITE, entity, M2C_FIELD(query, u8 *, OCC_MATCH_QUERY_RADIUS), M2C_FIELD(query, u8 *, OCC_MATCH_QUERY_FLAGS));
    } else {
        default_pos[0] = (u32)&g_default_pos_vtable;
        ((u8 *)default_pos)[4] = M2C_FIELD(query, u8 *, OCC_MATCH_QUERY_POS_X);
        placement_ok = Entity_CheckPlacement(M2C_FIELD(query, s32 *, OCC_MATCH_QUERY_ENTITY), candidate_pos, M2C_FIELD(query, u8 *, OCC_MATCH_QUERY_RADIUS), pos_signatures_match_thunk(query + OCC_MATCH_QUERY_SPRITE, &g_default_pos_pair), default_pos,
                               M2C_FIELD(query, u8 *, OCC_MATCH_QUERY_FLAGS));
    }
    if (placement_ok &&
        (M2C_FIELD(query, u8 *, OCC_MATCH_QUERY_SKIP_EXTRA) == 0 || footprint_overlaps_occupied_tile(g_field_manager, M2C_FIELD(query, s32 *, OCC_MATCH_QUERY_SRC_REF), candidate_pos, M2C_FIELD(query, u8 *, OCC_MATCH_QUERY_RADIUS)) == 0)) {
        matched = 1;
    } else {
        matched = 0;
    }
    if (matched == 0) {
        return matched;
    }
    out_pos = M2C_FIELD(query, void **, OCC_MATCH_QUERY_OUT_POS);
    M2C_FIELD(out_pos, u8 *, 4) = M2C_FIELD(candidate_pos, volatile u8 *, 4);
    M2C_FIELD(out_pos, u8 *, 5) = M2C_FIELD(candidate_pos, volatile u8 *, 5);
    return matched;
}
