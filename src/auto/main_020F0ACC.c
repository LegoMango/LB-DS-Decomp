/* 48 functions from 0x020F0ACC to 0x020F1ABC (main), found by ds-decomp. */
#include "common.h"

void c_list_drain(void *list);

s32 board_line_rasterize_tiles(void *positions, void *startPos, void *endPos, void *unused) {
    void point2d_init(void *);
    M2C_UNK init_byte_board_pos(void *, s32, s32);
    M2C_UNK copy_byte_board_pos(void *, void *);
    void array_vector2u8_push_board_pos(void *, void *);
    void board_line_push_tile(void *, void *);
    void board_line_push_tile_and_left(void *, void *);
    void board_line_push_tile_and_up(void *, void *);
    void board_line_push_tile_and_right(void *, void *);
    void board_line_push_tile_and_down(void *, void *);
    s16 startPoint[4], endPoint[4], tilePoint[4];
    u8 startByte[8], endByte[8], startCopy[8], endCopy[8];
    u8 *start = startPos, *end = endPos;
    s32 dx, dy, error, span, direction;
    /* Bresenham rasteriser for the Forrest spell's board line: walk the tiles from
     * the start ByteBoardPos to the end one (inclusive), pushing each tile and the
     * edge neighbour on the shallow side into `positions`, and return the line's
     * direction angle (45/90/.../360 degrees, or 0 for a degenerate point).
     * NOTE (same execution): board_line_push_tile and its _and_left/_and_up/
     * _and_right/_and_down variants share this init/copy/push skeleton, and the
     * eight octant branches are the same Bresenham step with the major axis and
     * the coordinate signs permuted. */
    point2d_init(startPoint);
    point2d_init(endPoint);
    point2d_init(tilePoint);
    direction = 0;
    startPoint[2] = start[BOARD_POS_X]; startPoint[3] = start[BOARD_POS_Y];
    endPoint[2] = end[BOARD_POS_X]; endPoint[3] = end[BOARD_POS_Y];
    dx = endPoint[2] - startPoint[2]; dy = endPoint[3] - startPoint[3];
    if (dx >= 0 && dy >= 0 && dy < dx) {
        tilePoint[2] = startPoint[2] + 1;
        tilePoint[3] = startPoint[3];
        span = dx - dy;
        while (tilePoint[2] < endPoint[2]) {
            if (direction < span) {
                direction += dy;
                if (direction != 0) board_line_push_tile_and_up(tilePoint, positions);
                else board_line_push_tile(tilePoint, positions);
            } else {
                direction -= span;
                tilePoint[3] += 1;
                if (direction != 0) {
                    board_line_push_tile_and_left(tilePoint, positions);
                    board_line_push_tile_and_up(tilePoint, positions);
                } else board_line_push_tile(tilePoint, positions);
            }
            tilePoint[2] += 1;
        }
        direction = 45;
    }
    else if (dx > 0 && dy >= 0 && dy >= dx) {
        s32 threshold, accum;
        tilePoint[3] = startPoint[3] + 1;
        tilePoint[2] = startPoint[2];
        threshold = dy - dx;
        accum = 0;
        while (tilePoint[3] < endPoint[3]) {
            if (accum < threshold) {
                accum += dx;
                if (accum != 0) board_line_push_tile_and_right(tilePoint, positions);
                else board_line_push_tile(tilePoint, positions);
            } else {
                accum -= threshold;
                tilePoint[2] += 1;
                if (accum != 0) {
                    board_line_push_tile_and_down(tilePoint, positions);
                    board_line_push_tile_and_right(tilePoint, positions);
                } else board_line_push_tile(tilePoint, positions);
            }
            tilePoint[3] += 1;
        }
        direction = 90;
    }
    else if (dx <= 0 && dy >= 0 && dy > -dx) {
        s32 threshold, accum;
        tilePoint[3] = startPoint[3] + 1;
        tilePoint[2] = startPoint[2];
        threshold = dy + dx;
        accum = 0;
        while (tilePoint[3] < endPoint[3]) {
            if (accum < threshold) {
                accum += -dx;
                if (accum != 0) board_line_push_tile_and_left(tilePoint, positions);
                else board_line_push_tile(tilePoint, positions);
            } else {
                accum -= threshold;
                tilePoint[2] -= 1;
                if (accum != 0) {
                    board_line_push_tile_and_down(tilePoint, positions);
                    board_line_push_tile_and_left(tilePoint, positions);
                } else board_line_push_tile(tilePoint, positions);
            }
            tilePoint[3] += 1;
        }
        direction = 135;
    }
    else if (dx <= 0 && dy > 0 && dy <= -dx) {
        s32 threshold, accum;
        tilePoint[2] = startPoint[2] - 1;
        tilePoint[3] = startPoint[3];
        threshold = -(dx + dy);
        accum = 0;
        while (tilePoint[2] > endPoint[2]) {
            if (accum < threshold) {
                accum += dy;
                if (accum != 0) board_line_push_tile_and_up(tilePoint, positions);
                else board_line_push_tile(tilePoint, positions);
            } else {
                accum -= threshold;
                tilePoint[3] += 1;
                if (accum != 0) {
                    board_line_push_tile_and_right(tilePoint, positions);
                    board_line_push_tile_and_up(tilePoint, positions);
                } else board_line_push_tile(tilePoint, positions);
            }
            tilePoint[2] -= 1;
        }
        direction = 180;
    }
    else if (dx <= 0 && dy <= 0 && dy > dx) {
        s32 threshold, accum;
        tilePoint[2] = startPoint[2] - 1;
        tilePoint[3] = startPoint[3];
        threshold = dy - dx;
        accum = 0;
        while (tilePoint[2] > endPoint[2]) {
            if (accum < threshold) {
                accum += -dy;
                if (accum != 0) board_line_push_tile_and_down(tilePoint, positions);
                else board_line_push_tile(tilePoint, positions);
            } else {
                accum -= threshold;
                tilePoint[3] -= 1;
                if (accum != 0) {
                    board_line_push_tile_and_right(tilePoint, positions);
                    board_line_push_tile_and_down(tilePoint, positions);
                } else board_line_push_tile(tilePoint, positions);
            }
            tilePoint[2] -= 1;
        }
        direction = 225;
    }
    else if (dx < 0 && dy <= 0 && dy <= dx) {
        s32 threshold, accum;
        tilePoint[3] = startPoint[3] - 1;
        tilePoint[2] = startPoint[2];
        threshold = dx - dy;
        accum = 0;
        while (tilePoint[3] > endPoint[3]) {
            if (accum < threshold) {
                accum += -dx;
                if (accum != 0) board_line_push_tile_and_left(tilePoint, positions);
                else board_line_push_tile(tilePoint, positions);
            } else {
                accum -= threshold;
                tilePoint[2] -= 1;
                if (accum != 0) {
                    board_line_push_tile_and_up(tilePoint, positions);
                    board_line_push_tile_and_left(tilePoint, positions);
                } else board_line_push_tile(tilePoint, positions);
            }
            tilePoint[3] -= 1;
        }
        direction = 270;
    }
    else if (dx >= 0 && dy <= 0 && -dy > dx) {
        s32 threshold, accum;
        tilePoint[3] = startPoint[3] - 1;
        tilePoint[2] = startPoint[2];
        threshold = -(dy + dx);
        accum = 0;
        while (tilePoint[3] > endPoint[3]) {
            if (accum < threshold) {
                accum += dx;
                if (accum != 0) board_line_push_tile_and_right(tilePoint, positions);
                else board_line_push_tile(tilePoint, positions);
            } else {
                accum -= threshold;
                tilePoint[2] += 1;
                if (accum != 0) {
                    board_line_push_tile_and_up(tilePoint, positions);
                    board_line_push_tile_and_right(tilePoint, positions);
                } else board_line_push_tile(tilePoint, positions);
            }
            tilePoint[3] -= 1;
        }
        direction = 315;
    }
    else if (dx >= 0 && dy < 0 && -dy <= dx) {
        s32 threshold, accum;
        tilePoint[2] = startPoint[2] + 1;
        tilePoint[3] = startPoint[3];
        threshold = dx + dy;
        accum = 0;
        while (tilePoint[2] < endPoint[2]) {
            if (accum < threshold) {
                accum += -dy;
                if (accum != 0) board_line_push_tile_and_down(tilePoint, positions);
                else board_line_push_tile(tilePoint, positions);
            } else {
                accum -= threshold;
                tilePoint[3] -= 1;
                if (accum != 0) {
                    board_line_push_tile_and_left(tilePoint, positions);
                    board_line_push_tile_and_down(tilePoint, positions);
                } else board_line_push_tile(tilePoint, positions);
            }
            tilePoint[2] += 1;
        }
        direction = 360;
    }
    else {
        init_byte_board_pos(startByte, start[BOARD_POS_X], start[BOARD_POS_Y]);
        init_byte_board_pos(endByte, end[BOARD_POS_X], end[BOARD_POS_Y]);
        copy_byte_board_pos(startCopy, startByte);
        array_vector2u8_push_board_pos(positions, startCopy);
        copy_byte_board_pos(endCopy, endByte);
        array_vector2u8_push_board_pos(positions, endCopy);
    }
    return direction;
}

void rng_seed_context_init(void) {
    extern M2C_UNK g_rng_seed_context;
    /* Seed the six-word RNG context with the game's fixed constants: clear the
     * vtable and low state word, then set the state/multiplier/addend seed words.
     * NOTE (same execution): sha1_init uses the same zero-then-constant store
     * sequence on a different context, and user_screen_menu_item_construct
     * seeds another RNG object with these same three constants. */
    M2C_FIELD(&g_rng_seed_context, s32 *, 0) = 0;
    M2C_FIELD(&g_rng_seed_context, s32 *, 4) = 0;
    M2C_FIELD(&g_rng_seed_context, s32 *, 8) = SIM_RNG_SEED_STATE_HI;
    M2C_FIELD(&g_rng_seed_context, s32 *, 12) = SIM_RNG_SEED_MULT_LO;
    M2C_FIELD(&g_rng_seed_context, s32 *, 16) = SIM_RNG_SEED_MULT_HI;
    M2C_FIELD(&g_rng_seed_context, s32 *, 20) = 0;
}

/* Reads the RTC clock into (seconds, minutes, hours) and packs it into a seed:
 * hours in the low six bits, minutes at bits 6-11 and seconds at bits 12-17.
 * NOTE (same execution): GetNextMsgWordId reads the same clock words but packs
 * minutes and hours with shifts 8/0 into a dialogue word id. */
s32 compute_clock_seed(void) {
    s32 date_time_input_read_time(s32 *);
    s32 timeWords[3];

    date_time_input_read_time(timeWords);
    return timeWords[2] | ((timeWords[0] << CLOCK_SEED_SECONDS_SHIFT) | (timeWords[1] << CLOCK_SEED_MINUTES_SHIFT));
}

/* Return the clock-packed seed from compute_clock_seed. This is a bare tail-call
 * thunk: it forwards compute_clock_seed's return value unchanged.
 * NOTE (same execution): identical execution to compute_clock_seed — this is just
 * an alias for it, compiled as a tail-call `bx` with no extra work. */
s32 get_clock_seed(void) {
    s32 compute_clock_seed(void);

    return compute_clock_seed();
}

/* Advance the 64-bit LCG in `rngState` (state = state * multiplier + addend) and
 * return the high word of the new state scaled into [0, bound); a zero bound yields
 * that word as-is.  rng_get_context is called just before the draw.
 * NOTE (same execution): no byte-identical twin; rng_next_scaled forwards to this
 * function with an offset context pointer. */
u32 rng_next_below(u32 *rngState, u32 bound) {
    u32 rng_get_context(void);
    u64 newState;
    rng_get_context();
    newState = (u64)*(u64 *)&rngState[SIM_RNG_CTX_MULT_WORD] * *(u64 *)&rngState[SIM_RNG_CTX_STATE_WORD] + *(u64 *)&rngState[SIM_RNG_CTX_ADDEND_WORD];
    *(u64 *)&rngState[SIM_RNG_CTX_STATE_WORD] = newState;
    if (bound == 0) {
        return rngState[SIM_RNG_CTX_DRAW_WORD];
    }
    return (u32)(((u64)rngState[SIM_RNG_CTX_DRAW_WORD] * bound) >> 32);
}

/* Non-deleting destructor (g_vector2u16_vtable slot 00): a Vector2u16 owns
 * no resources beyond its inline x/y, so teardown does nothing; slot 01
 * releases the effect block with effect_free.
 * NOTE (same execution): byte-identical to every other empty vtable-slot_00
 * destructor (rect2u16_slot_00 and the event slot_00s) -- all are just `bx lr`. */
void vector2u16_slot_00(void) {
}

/* Initialise a Rect2u16: install g_rect2u16_vtable at +0 and zero both of its
 * Vector2u16 corners through vector2u16_init (one at +4, one at +12).
 * NOTE (same execution): field_tile_rect_init (same file) installs
 * g_field_tile_rect_vtable and zeroes two byte-board-position corners with the
 * identical vtable-install/corner-init shape. */
Rect2u16 *rect2u16_init(Rect2u16 *rect) {
    void vector2u16_init(void *, s16, s16);
    extern M2C_UNK g_rect2u16_vtable;
    rect->vtable = &g_rect2u16_vtable;
    vector2u16_init((void *)((s8 *)rect + 4), 0, 0);
    vector2u16_init((void *)((s8 *)rect + 12), 0, 0);
    return rect;
}

/* Deleting (slot_01) callback for a Rect2u16 effect: hand the rectangle still in r0
 * to effect_free (old-style declaration, so no argument is passed explicitly) and
 * return the same pointer. NOTE (same execution): byte-identical to
 * unit_container_effect_delete; the other slot_01 thunks use the same free-then-return
 * shape with their own release helper. */
s32 rect2u16_slot_01(s32 rect) {
    M2C_UNK effect_free();
    effect_free();
    return rect;
}

/* Initialise a FieldTileRect with zeroed corners: install the rect2u8 vtable,
 * then set both embedded ByteBoardPos corners (at +4 and +12) to (0, 0).
 * NOTE (same execution): field_tile_rect_init_bounds (explicit corners),
 * field_tile_rect_init_corners (copy two corners), field_tile_rect_init_from_rect (copy from
 * another rect) and rect2u16_init share the vtable-install/corner-init shape. */
FieldTileRect *field_tile_rect_init(FieldTileRect *rect) {
    M2C_UNK init_byte_board_pos(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_field_tile_rect_vtable;
    rect->vtable = &g_field_tile_rect_vtable;
    init_byte_board_pos((void *)((s8 *)rect + 4), 0, 0);
    init_byte_board_pos((void *)((s8 *)rect + 12), 0, 0);
    return rect;
}

/* Initialise a FieldTileRect from two ByteBoardPos corners: install the rect
 * vtable at +0, then copy the min and max corners (at +4 and +12) from them.
 * NOTE (same execution): field_tile_rect_init, field_tile_rect_init_bounds and
 * field_tile_rect_init_from_rect install the same vtable with the same two-corner
 * shape; only the way the corners are filled differs. */
FieldTileRect *field_tile_rect_init_corners(FieldTileRect *rect, void *minCorner, void *maxCorner) {
    M2C_UNK copy_byte_board_pos(void *, void *);
    extern M2C_UNK g_field_tile_rect_vtable;
    rect->vtable = &g_field_tile_rect_vtable;
    copy_byte_board_pos((void *)((s8 *)rect + 4), minCorner);
    copy_byte_board_pos((void *)((s8 *)rect + 12), maxCorner);
    return rect;
}

/* Copy-construct a FieldTileRect: install g_field_tile_rect_vtable at +0, then
 * copy both embedded ByteBoardPos corners (at +4 and +12) from `src`.
 * NOTE (same execution): field_tile_rect_init, field_tile_rect_init_corners and
 * field_tile_rect_init_bounds install the same vtable with the same two-corner
 * shape; only the way the corners are filled differs. */
FieldTileRect *field_tile_rect_init_from_rect(FieldTileRect *rect, FieldTileRect *src) {
    M2C_UNK copy_byte_board_pos(void *, void *);
    extern M2C_UNK g_field_tile_rect_vtable;
    rect->vtable = &g_field_tile_rect_vtable;
    copy_byte_board_pos((void *)((s8 *)rect + 4), (void *)((s8 *)src + 4));
    copy_byte_board_pos((void *)((s8 *)rect + 12), (void *)((s8 *)src + 12));
    return rect;
}

/* Set up a FieldTileRect: install the rect2u8 vtable, then initialise its
 * inclusive min (minCol/minRow) and max (maxCol/maxRow) tile corners.
 * NOTE (same execution): field_tile_rect_init (zero corners),
 * field_tile_rect_init_corners (copy two corners), field_tile_rect_init_from_rect (copy from
 * another rect) and rect2u16_init share the vtable-install/corner-init shape;
 * no byte-identical whole-function twin is known. */
FieldTileRect *field_tile_rect_init_bounds(FieldTileRect *rect, M2C_UNK minRow, M2C_UNK minCol, M2C_UNK maxRow, u8 maxCol) {
    M2C_UNK init_byte_board_pos(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_field_tile_rect_vtable;
    rect->vtable = &g_field_tile_rect_vtable;
    init_byte_board_pos((void *)((s8 *)rect + 4), minCol, minRow);
    init_byte_board_pos((void *)((s8 *)rect + 12), maxCol, maxRow);
    return rect;
}

s32 rect2u8_contains_board_pos(void *rect, void *pos) {
    u8 x;
    u8 y;

    /* Return 1 when the tagged ByteBoardPos tile pos lies inside the inclusive
     * min/max rectangle stored in a 20-byte rect2u8 record, 0 otherwise.
     * NOTE (same execution): is_board_pos_in_rect (func_020746c8) runs the
     * identical check with the two corners passed as separate arguments. */
    x = M2C_FIELD(pos, u8 *, BOARD_POS_X);
    if ((u32)x < (u32)M2C_FIELD(rect, u8 *, RECT2U8_MIN_X)) {
        return 0;
    }
    y = M2C_FIELD(pos, u8 *, BOARD_POS_Y);
    if ((u32)y < (u32)M2C_FIELD(rect, u8 *, RECT2U8_MIN_Y)) {
        return 0;
    }
    if ((u32)x > (u32)M2C_FIELD(rect, u8 *, RECT2U8_MAX_X)) {
        return 0;
    }
    if ((u32)y <= (u32)M2C_FIELD(rect, u8 *, RECT2U8_MAX_Y)) {
        return 1;
    }
    return 0;
}

/* Deleting destructor (vtable slot 1) of a rect2u8 / FieldTileRect: release the
 * object back to the effect arena with effect_free (no explicit argument: r0 still
 * holds the object) and return that same pointer.
 * NOTE (same execution): rect2u16_slot_01, s_list_slot_01 and
 * unit_container_effect_delete free the object held in r0 with this exact
 * save-in-r4 -> effect_free() -> return-self sequence; the matching slot_00
 * destructors are the same teardown without the trailing effect_free. */
s32 rect2u8_slot_01(s32 rect) {
    M2C_UNK effect_free();
    effect_free();
    return rect;
}

/* Initialize an s_list: install g_s_list_vtable at +0, then clear first, last and count.
 * NOTE (same execution): d_list_init and bit_array_init install their own vtables and
 * zero the following fields with the same instruction sequence. */
void s_list_init(void *list) {
    extern M2C_UNK g_s_list_vtable;
    M2C_FIELD(list, M2C_UNK **, S_LIST_VTABLE) = &g_s_list_vtable;
    M2C_FIELD(list, s32 *, S_LIST_FIRST) = 0;
    M2C_FIELD(list, s32 *, S_LIST_LAST) = 0;
    M2C_FIELD(list, s32 *, S_LIST_COUNT) = 0;
}

/* Non-deleting destructor of an intrusive s_list (vtable slot 0): reinstalls
 * g_s_list_vtable at +0 and drains every node with s_list_drain (called with no
 * explicit argument because r0 still holds the list), leaving the list object
 * itself alive for s_list_slot_01 to free.
 * NOTE (same execution): byte_vector_dtor, array_u32_slot_00,
 * array_vector2u8_slot_00 and bit_array2_d_slot_00 reinstall a vtable, release
 * owned storage and return self with this same sequence; s_list_slot_01 runs
 * the same body with an extra effect_free(list). */
M2C_UNK **s_list_dtor(M2C_UNK **list) {
    void s_list_drain();
    extern M2C_UNK g_s_list_vtable;
    *list = &g_s_list_vtable;
    s_list_drain();
    return list;
}

M2C_UNK **s_list_slot_01(M2C_UNK **list) {
    void s_list_drain();
    M2C_UNK effect_free();
    extern M2C_UNK g_s_list_vtable;

    /* Deleting destructor (vtable slot 1) of an intrusive s_list: reinstalls
     * g_s_list_vtable at +0, drains every node with s_list_drain (called with no
     * explicit argument because r0 still holds the list), then returns the list
     * itself to the effect arena.
     * NOTE (same execution): array_team_ref_slot_01, array_magic_influence_ref_slot_01,
     * array_spell_ref_slot_01 and array_rect2u8_slot_01 run the same install-vtable
     * -> free-contents -> effect_free skeleton with other vtables/helpers;
     * s_list_dtor is the same body without the trailing effect_free. */
    *list = &g_s_list_vtable;
    s_list_drain();
    effect_free(list);
    return list;
}

/* Drain an intrusive s_list: pop the front node repeatedly until its first-link
 * field (S_LIST_FIRST) is NULL.  This is the destroy-time helper behind s_list_dtor.
 * NOTE (same execution): c_list_clear and c_list_drain run the identical pop-until-empty
 * loop over the compact c_list layout (head at +0, node next at +0);
 * fs_sched_release_held_mutexes drains a similar list with extra release work. */
void s_list_drain(void *list) {
    M2C_UNK s_list_pop_front(void *);
    if (M2C_FIELD(list, s32 *, S_LIST_FIRST) == 0) {
        return;
    }
    do {
        s_list_pop_front(list);
    } while (M2C_FIELD(list, s32 *, S_LIST_FIRST) != 0);
}

/* Tests whether the widget `target` is still linked in the intrusive s_list `list`.
 * Starts at the head's first node (S_LIST_FIRST) and follows each node's next
 * link (S_LIST_NEXT), stopping when the target is found or the list ends.
 * NOTE (same execution): no whole-function byte-identical twin is known;
 * s_list_drain and s_list_pop_front in this file walk the same +4 links but
 * pop nodes rather than search for a pointer. */
s32 ui_deferred_functor_list_contains(void *list, s32 target) {
    void *node;

    node = M2C_FIELD(list, void **, S_LIST_FIRST);
    while ((node != NULL) && (node != (void *) target)) {
        node = M2C_FIELD(node, void **, S_LIST_NEXT);
    }
    return node != NULL;
}

/* Push `node` onto the front of the intrusive s_list `list`: point the node's next link at
 * the old first node, make it the new first, adopt it as the tail when the list was empty,
 * and bump the node count.
 * NOTE (same execution): particle_list_push_front runs this exact link / tail-fix / count-bump
 * sequence on the compact +0/+4/+8 list layout; s_list_insert_after and
 * particle_list_insert_after are the insert-after counterparts. */
void s_list_push_front_at4(void *list, void *node) {
    M2C_FIELD(node, void **, S_LIST_NODE_NEXT) = (void *) M2C_FIELD(list, void **, S_LIST_FIRST);
    M2C_FIELD(list, void **, S_LIST_FIRST) = node;
    if (M2C_FIELD(list, void **, S_LIST_LAST) == NULL) {
        M2C_FIELD(list, void **, S_LIST_LAST) = node;
    }
    M2C_FIELD(list, s32 *, S_LIST_COUNT) = (s32) (M2C_FIELD(list, s32 *, S_LIST_COUNT) + 1);
}

void s_list_push_back(void *list, void *node) {
    void s_list_push_front_at4(void *, void *);
    void s_list_insert_after(void *, void *, void *);

    /* Append `node` to the tail of the singly-linked s_list `list`: link it after
     * the current last node when the list is non-empty, otherwise make it the
     * first node. NOTE (same execution): particle_list_push_back uses the same
     * insert-after-tail / push-front-at-head split on the +0/+4/+8 c_list layout. */
    if (M2C_FIELD(list, void **, S_LIST_LAST) != NULL) {
        s_list_insert_after(list, node, M2C_FIELD(list, void **, S_LIST_LAST));
        return;
    }
    s_list_push_front_at4(list, node);
}

/* Insert `node` into the intrusive s_list `list` immediately after `prev`: the node
 * takes over prev's next link, becomes the new tail when prev was the tail, and the
 * list's node count is bumped.
 * NOTE (same execution): s_list_push_front_at4 performs the mirrored link / tail-fix /
 * count-bump sequence at the front of the same list, and particle_list_insert_after is
 * the insert-after counterpart on the compact +0/+4/+8 list layout. */
void s_list_insert_after(void *list, void *node, void *prev) {
    M2C_FIELD(node, void **, S_LIST_NODE_NEXT) = (void *) M2C_FIELD(prev, void **, S_LIST_NODE_NEXT);
    if (M2C_FIELD(prev, void **, S_LIST_NODE_NEXT) == NULL) {
        M2C_FIELD(list, void **, S_LIST_LAST) = node;
    }
    M2C_FIELD(prev, void **, S_LIST_NODE_NEXT) = node;
    M2C_FIELD(list, s32 *, S_LIST_COUNT) = (s32) (M2C_FIELD(list, s32 *, S_LIST_COUNT) + 1);
}

/* Unlink and return the first node of an intrusive s_list (NULL when empty).
 * NOTE (same execution): func_020f16c4 pops the first node of the particle-sprite
 * pool's 12-byte list (link at +0, count at +8) with the same sequence;
 * d_list_pop_front / c_list_pop_front are the doubly-linked / compact variants. */
M2C_UNK s_list_pop_front(void *list) {
    void *front;

    if (M2C_FIELD(list, void **, S_LIST_FIRST) != NULL) {
        front = M2C_FIELD(list, void **, S_LIST_FIRST);
        M2C_FIELD(list, void **, S_LIST_FIRST) = M2C_FIELD(front, void **, S_LIST_NODE_NEXT);
        if (M2C_FIELD(list, void **, S_LIST_LAST) == front) {
            M2C_FIELD(list, void **, S_LIST_LAST) = NULL;
        }
        M2C_FIELD(list, s32 *, S_LIST_COUNT) = M2C_FIELD(list, s32 *, S_LIST_COUNT) - 1;
        M2C_FIELD(front, void **, S_LIST_NODE_NEXT) = NULL;
        return (M2C_UNK) front;
    }
    return 0;
}

/* Remove node from a singly-linked list: walk to its predecessor, then unlink it
 * with s_list_erase_after, or pop the front when it is the first node.
 * NOTE (same execution): the drain half of effect_task_manager_process (main_02089EA0.c) walks
 * the same way and removes either the front or the node after prev. */
void s_list_erase(void *list, M2C_UNK node) {
    M2C_UNK s_list_pop_front(void *);
    void *s_list_erase_after(void *, void *);
    void *prev;
    void *cur;

    cur = M2C_FIELD(list, void **, S_LIST_FIRST);
    prev = NULL;
    if (cur != (void *) node) {
        do {
            prev = cur;
            cur = M2C_FIELD(cur, void **, S_LIST_NODE_NEXT);
        } while (cur != (void *) node);
    }
    if (prev != NULL) {
        s_list_erase_after(list, prev);
        return;
    }
    s_list_pop_front(list);
}

/* Unlink and return the node immediately after `prev` in the singly-linked list
 * `list`: splice the removed node's next link into prev, fix the tail when the
 * removed node was last, decrement the count and clear the removed node's link.
 * Same execution as s_list_pop_front, which unlinks the first node instead. */
void *s_list_erase_after(void *list, void *prev) {
    void *next;
    void *removed;

    removed = M2C_FIELD(prev, void **, S_LIST_NODE_NEXT);
    next = M2C_FIELD(removed, void **, S_LIST_NODE_NEXT);
    M2C_FIELD(prev, void **, S_LIST_NODE_NEXT) = next;
    if (next == NULL) {
        M2C_FIELD(list, void **, S_LIST_LAST) = prev;
    }
    M2C_FIELD(list, s32 *, S_LIST_COUNT) = (s32)(M2C_FIELD(list, s32 *, S_LIST_COUNT) - 1);
    M2C_FIELD(removed, void **, S_LIST_NODE_NEXT) = NULL;
    return removed;
}

/* Move the intrusive singly-linked list `src` into `dst`: copy the node count,
 * head and tail links in that order, then reset `src` to an empty list. The
 * nodes themselves are not relinked.
 * NOTE (same execution): no byte-identical twin is known; s_list_clear empties
 * a different (+0/+4/+8) list layout and s_list_pop_front unlinks one node. */
void s_list_move(void *dst, void *src) {
    M2C_FIELD(dst, s32 *, S_LIST_COUNT) = (s32) M2C_FIELD(src, s32 *, S_LIST_COUNT);
    M2C_FIELD(dst, s32 *, S_LIST_FIRST) = (s32) M2C_FIELD(src, s32 *, S_LIST_FIRST);
    M2C_FIELD(dst, s32 *, S_LIST_LAST) = (s32) M2C_FIELD(src, s32 *, S_LIST_LAST);
    M2C_FIELD(src, s32 *, S_LIST_COUNT) = 0;
    M2C_FIELD(src, s32 *, S_LIST_FIRST) = 0;
    M2C_FIELD(src, s32 *, S_LIST_LAST) = 0;
}

/* Zero a 12-byte compact-list header (head, tail and element count). NOTE (same
 * execution): zero_three_words is byte-identical; zero_four_words and sound_env_zero
 * clear a fourth word as well. */
void s_list_clear(void *list) {
    M2C_FIELD(list, s32 *, C_LIST_HEAD) = 0;
    M2C_FIELD(list, s32 *, C_LIST_TAIL) = 0;
    M2C_FIELD(list, s32 *, C_LIST_COUNT) = 0;
}

s32 particle_free_list_destroy(s32 freeList) {
    /* Non-deleting teardown of a particle free-list: drain its compact c_list in
     * place and return the list block for the caller to free. NOTE (same
     * execution): no byte-identical twin is known; unit_container_effect_delete and
     * movie_vram_transfer_slot_01 share this call-then-return-pointer skeleton,
     * and the drain itself is c_list_drain / c_list_clear / s_list_drain's
     * pop-until-empty loop. */
    c_list_drain(freeList);
    return freeList;
}

void c_list_drain(void *list) {
    /* Drains a compact singly-linked c_list (head +0, tail +4, count +8; node next
     * +0) by unlinking its front node repeatedly until the head link is NULL.
     * NOTE (same execution): c_list_clear and s_list_drain run the identical
     * pop-until-empty loop, on the doubly-linked c_list and s_list layouts
     * respectively; fs_sched_release_held_mutexes does so with extra release work. */
    if (M2C_FIELD(list, void **, C_LIST_HEAD) == NULL) {
        return;
    }
    do {
        c_list_pop_front_checked(list);
    } while (M2C_FIELD(list, void **, C_LIST_HEAD) != NULL);
}

/* Push `node` onto the front of a compact singly-linked particle list: link it to
 * the old head, make it the new head, adopt it as the tail when the list was empty,
 * and bump the element count.
 * NOTE (same execution): s_list_push_front_at4 performs the same
 * link / tail-fix / count-bump sequence on the +4/+8/+12 s_list layout. */
void particle_list_push_front(void *list, M2C_UNK *node) {
    *node = M2C_FIELD(list, M2C_UNK **, C_LIST_HEAD);
    M2C_FIELD(list, M2C_UNK **, C_LIST_HEAD) = node;
    if (M2C_FIELD(list, M2C_UNK **, C_LIST_TAIL) == NULL) {
        M2C_FIELD(list, M2C_UNK **, C_LIST_TAIL) = node;
    }
    M2C_FIELD(list, s32 *, C_LIST_COUNT) = (s32) (M2C_FIELD(list, s32 *, C_LIST_COUNT) + 1);
}

/* Append `node` to a compact singly-linked particle list (head +0, tail +4, count +8):
 * if there is a tail, insert after it, otherwise push onto the empty list's front.
 * NOTE (same execution): s_list_push_back takes the same non-empty-tail branch on the
 * +4/+8/+12 s_list layout; the tail/count update here is done by particle_list_insert_after. */
void particle_list_push_back(void *list, M2C_UNK *node) {
    void particle_list_push_front(void *, M2C_UNK *);
    void particle_list_insert_after(void *, M2C_UNK *, M2C_UNK **);
    if (M2C_FIELD(list, M2C_UNK ***, C_LIST_TAIL) != NULL) {
        particle_list_insert_after(list, node, M2C_FIELD(list, M2C_UNK ***, C_LIST_TAIL));
        return;
    }
    particle_list_push_front(list, node);
}

/* Insert `node` after the link slot `link` in a compact singly-linked list (head +0,
 * tail +4, count +8): point the node's next at the slot's old value, take over the
 * tail when inserting at the end, store the node into the slot and bump the count.
 * SAME EXECUTION: s_list_insert_after runs the same link / tail-fix / count-bump
 * sequence on the +4/+8/+12 s_list layout; particle_list_push_back calls this
 * helper with the tail slot when appending. */
void particle_list_insert_after(void *list, M2C_UNK *node, M2C_UNK **link) {
    *node = *link;
    if (*link == NULL) {
        M2C_FIELD(list, M2C_UNK **, C_LIST_TAIL) = node;
    }
    *link = node;
    M2C_FIELD(list, s32 *, C_LIST_COUNT) = (s32) (M2C_FIELD(list, s32 *, C_LIST_COUNT) + 1);
}

/* Pops and returns the head node of a c_list (head +0, tail +4, count +8,
 * node next +0); an empty list returns NULL without touching the count.
 * NOTE (same execution): for a non-empty list this unlinks the head exactly as
 * c_list_pop_front (main_020EF244.c) does on the same +0/+4 layout and as
 * s_list_pop_front does on the +4/+8 d_list layout; this variant additionally
 * guards the empty case and leaves the head node's prev link (always NULL) alone. */
M2C_UNK c_list_pop_front_checked(void *cList) {
    void *headNode;

    if (M2C_FIELD(cList, void **, C_LIST_HEAD) != NULL) {
        headNode = M2C_FIELD(cList, void **, C_LIST_HEAD);
        M2C_FIELD(cList, void **, C_LIST_HEAD) = M2C_FIELD(headNode, void **, C_LIST_NODE_NEXT);
        if (M2C_FIELD(cList, void **, C_LIST_TAIL) == headNode) {
            M2C_FIELD(cList, void **, C_LIST_TAIL) = NULL;
        }
        M2C_FIELD(cList, s32 *, C_LIST_COUNT) = M2C_FIELD(cList, s32 *, C_LIST_COUNT) - 1;
        M2C_FIELD(headNode, void **, C_LIST_NODE_NEXT) = NULL;
        return (M2C_UNK)headNode;
    }
    return 0;
}

/* Intentionally empty boot initialiser: the startup sequence keeps its call slot
 * (game_main_loop calls it after effect_arena_total_free_size) but the release build performs no
 * setup here.
 * SAME EXECUTION: every empty void function compiles to this single `bx lr`;
 * byte-identical twins include boot_init_noop_0204df78, boot_init_noop_0204d834
 * and boot_subsystem_init_noop. */
void boot_init_noop_020f170c(void) {
}

/* Initialise a TextBuffer from a NUL-terminated source string: measure the string,
 * round the capacity up, allocate the character buffer, copy the bytes in and cache
 * the length.  NOTE (same execution): the clear-then-copy sequence mirrors
 * text_init_from_utf8 and text_append_bytes, which fill the same TextBuffer layout with
 * msl_memcpy after reserving room. */
void *text_load_from_string(TextBuffer *text, const u8 *string) {
    s32 msl_strlen(const u8 *);
    s32 text_round_capacity(void *, s32);
    void *effect_arena_alloc(s32, void *, s32);
    M2C_UNK msl_memcpy(M2C_UNK, s32, s32);
    extern M2C_UNK g_text_alloc_tag;
    s32 length;

    text->capacity = 0;
    text->length = -1;
    text->data = NULL;
    if (string != NULL) {
        length = msl_strlen(string) + 1;
        text->data = effect_arena_alloc(text->capacity = text_round_capacity(text, length), &g_text_alloc_tag, -1);
        msl_memcpy(string, text->data, length);
        text->length = length;
    }
    return text;
}

/* Clear a TextBuffer: zero its byte capacity, set the cached length to -1
 * (unknown) and drop the owned character data.
 * NOTE (same execution): text_init_alias in this file has the identical body. */
void text_init(TextBuffer *text) {
    text->capacity = 0;
    text->length = -1;
    text->data = NULL;
}

/* Clear a TextBuffer: zero its byte capacity, set the cached length to -1
 * (unknown) and drop the owned character data.
 * NOTE (same execution): text_init in this file has the identical body. */
void text_init_alias(TextBuffer *text) {
    text->capacity = 0;
    text->length = -1;
    text->data = NULL;
}

void *text_init_from_utf8(TextBuffer *text, const u8 *utf8, void *unusedArchive, s32 unusedTextId) {
    s32 text_measure_utf8(TextBuffer *, const u8 *);
    s32 byteLength;

    /* Clear a TextBuffer and fill it from a NUL-terminated UTF-8 string: measure
     * the string, reserve that many bytes plus the terminator, then copy the bytes
     * in.  The archive/tag arguments are unused by this initialiser.
     * Same execution as text_load_from_string and text_init_from_bytes (the same
     * clear-then-reserve-then-copy sequence with a different length source). */
    text->capacity = 0;
    text->length = -1;
    text->data = NULL;
    if (utf8 != NULL) {
        byteLength = text_measure_utf8(text, utf8);
        text_reserve_bytes(text, byteLength);
        msl_memcpy(utf8, M2C_FIELD(text, s32 *, TEXT_DATA), byteLength);
    }
    return text;
}

void *text_init_from_bytes(TextBuffer *text, const u8 *bytes, s32 byteLength) {
    M2C_UNK text_reserve_bytes(void *, s32);
    M2C_UNK msl_memcpy(M2C_UNK, s32, s32);

    /* Clear a TextBuffer and fill it from a raw byte string of already-known length:
     * reset capacity/cached length/data, reserve byteLength bytes, then copy them in.
     * NOTE (same execution): text_init_from_utf8 and text_load_from_string run the same
     * clear-then-reserve-then-copy sequence, only with a measured / msl_strlen length;
     * text_copy_from_char_index casts a call here after walking over a character count. */
    text->capacity = 0;
    text->length = -1;
    text->data = NULL;
    if (byteLength != 0) {
        text_reserve_bytes(text, byteLength);
        msl_memcpy(bytes, (s32)text->data, byteLength);
    }
    return text;
}

/* Reset a TextBuffer and copy a source text into it: clear capacity, cached
 * length (-1 = unknown) and owned data, then let text_copy_data flush both
 * texts, measure the source and reserve/copy its bytes. The allocator tag and
 * message-id arguments are accepted but unused here.
 * NOTE (same execution): text_copy has the identical body, and text_init_from_bytes
 * runs the same clear-then-fill sequence with a raw byte string. */
M2C_UNK text_init_copy(void *dst, M2C_UNK src, M2C_UNK allocTag, M2C_UNK messageId) {
    void text_copy_data(void *, M2C_UNK);
    M2C_FIELD(dst, s32 *, TEXT_CAPACITY) = 0;
    M2C_FIELD(dst, s32 *, TEXT_CACHED_LENGTH) = -1;
    M2C_FIELD(dst, s32 *, TEXT_DATA) = 0;
    text_copy_data(dst, src);
    return (M2C_UNK)dst;
}

M2C_UNK text_copy(TextBuffer *dst, M2C_UNK src, M2C_UNK allocTag, M2C_UNK unused) {
    void text_copy_data(void *, M2C_UNK);

    /* Clear dst to an empty TextBuffer, then replace its contents with a copy of
     * src's UTF-8 data (the archive/tag arguments are unused). NOTE (same execution):
     * this is byte-identical to text_init_copy, which performs the same clear-then-copy. */
    dst->capacity = 0;
    dst->length = -1;
    dst->data = NULL;
    text_copy_data(dst, src);
    return (M2C_UNK)dst;
}

/* Release a TextBuffer's storage: perform the text API's no-op flush, clear the
 * buffer (freeing its owned UTF-8 data), and return the same buffer pointer.
 * NOTE (same execution): the clear step is text_clear; no whole-function
 * byte-identical twin exists (text_free returns the buffer pointer). */
s32 text_free(TextBuffer *text) {
    void text_clear(TextBuffer *text);
    void text_flush_noop(void);
    text_flush_noop();
    text_clear(text);
    return (s32)text;
}

/* Round a requested TextBuffer byte capacity up to a 64-byte boundary; a zero
 * request stays zero. NOTE (same execution): no byte-identical twin; the same
 * round-up idiom is used by the 32-byte block allocator (with a different mask). */
s32 text_round_capacity(void *text, s32 byteLength) {
    if (byteLength != 0) {
        return (byteLength + TEXT_CAPACITY_ALIGN_MASK) & ~TEXT_CAPACITY_ALIGN_MASK;
    }
    return 0;
}

/* Return true when a TextBuffer holds no text: both a NULL character buffer and
 * an empty NUL-terminated string count as empty.  The no-op flush call comes first
 * as in the rest of the text API.  NOTE (same execution): the NULL/empty-string
 * check mirrors the tail of text_equals, which also treats NULL data as empty. */
s32 text_is_empty(TextBuffer *text) {
    u8 *data;

    text_flush_noop();
    data = text->data;
    if (data == NULL) {
        return 1;
    }
    if (*data == 0) {
        return 1;
    }
    return 0;
}

/* Copy the tail of a UTF-8 text into dst, skipping the first charIndex characters.
 * The source is flushed first, then its data pointer is walked one UTF-8 character at
 * a time and the remaining bytes are installed on dst through the raw-byte setter.
 * NOTE (same execution): no byte-identical twin; this shares the text_init /
 * raw-byte-copy skeleton with text_init_from_bytes but walks over a character count first. */
void text_copy_from_char_index(void *dst, void *src, s32 charIndex) {
    s32 utf8_char_len(void *);
    void *text_get_data(void *);
    extern M2C_UNK g_text_alloc_tag;
    void *charPtr;
    s32 charsToSkip = charIndex;
    text_flush_noop(src);
    charPtr = text_get_data(src);
    if (charsToSkip-- > 0) {
        do {
            charPtr = (u8 *)charPtr + utf8_char_len(charPtr);
        } while (charsToSkip-- > 0);
    }
    ((void (*)(void *, void *, s32, void *, s32))text_init_from_bytes)(dst, charPtr, utf8_char_len(charPtr), &g_text_alloc_tag, -1);
}

/* Compare the character data of two text buffers, treating NULL data as an empty
 * string (so a missing buffer equals an empty one).  The text_flush_noop calls are the
 * no-op text flush this text API performs before reading a buffer's data pointer.
 * NOTE (same execution): no byte-identical twin is known; the byte-compare loop is
 * shared with the other text helpers, which differ in how they consume the result. */
s32 text_equals(void *textA, void *textB) {
    void *text_get_data(void *);
    u8 *dataB;
    u8 *dataA;
    u8 chB;
    u8 chA;

    text_flush_noop(textA);
    text_flush_noop(textB);
    dataA = (u8 *)text_get_data(textA);
    dataB = (u8 *)text_get_data(textB);
    if (dataA != NULL) {
        if (dataB != NULL) {
            goto loop_start;
            while (1) {
                if (chA != chB) {
                    return 0;
                }
                dataA++;
                dataB++;
loop_start:
                chA = *dataA;
                if (chA == 0) break;
                chB = *dataB;
                if (chB == 0) break;
            }
            if (chA == *dataB) {
                goto ret_1;
            }
            return 0;
        }
        return 0;
    }
    if (dataB != NULL && *dataB != 0) {
        return 0;
    }
ret_1:
    return 1;
}

void text_concat(M2C_UNK dst, M2C_UNK lhs, M2C_UNK rhs) {
    M2C_UNK text_init_copy(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK text_append_bytes(M2C_UNK, M2C_UNK);
    extern M2C_UNK g_text_alloc_tag;
    /* Build the concatenation of lhs and rhs in dst: flush both sources, reset dst
     * and copy lhs into it, then append rhs.  NOTE (same execution): the reset-and-copy
     * call is text_init_copy, whose body is identical to text_copy, and the append is
     * text_append_bytes, which shares the reserve-then-copy sequence with text_append_char. */
    text_flush_noop(lhs);
    text_flush_noop(rhs);
    text_init_copy(dst, lhs, &g_text_alloc_tag, -1);
    text_append_bytes(dst, rhs);
}

/* Appends the raw data of `srcText` to `dstText`: after flushing both texts it
 * reserves room for their combined cached byte lengths, copies the source bytes
 * just past the destination's existing data and returns the destination.
 * Same execution as text_append_char (main_020F1ABC.c), which measures a single
 * UTF-8 character instead of a whole source text. */
M2C_UNK text_append_bytes(M2C_UNK dstText, M2C_UNK srcText) {
    s32 text_data_length(void *);
    s32 dstLen;
    s32 srcLen;
    s32 copyOffset;

    text_flush_noop();
    text_flush_noop(srcText);
    if (text_data_length((void *)srcText) != 0) {
        dstLen = text_data_length((void *)dstText);
        srcLen = text_data_length((void *)srcText);
        copyOffset = text_data_length((void *)dstText);
        text_reserve_bytes((void *)dstText, dstLen + srcLen);
        msl_memcpy(M2C_FIELD(srcText, s32 *, 8), M2C_FIELD(dstText, s32 *, 8) + copyOffset, text_data_length((void *)srcText));
    }
    return dstText;
}

