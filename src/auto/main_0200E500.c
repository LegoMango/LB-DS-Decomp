/* 38 functions from 0x0200E500 to 0x0200F4E0 (main), found by ds-decomp. */
#include "common.h"

/* Tail-call thunk for fx_add_f32_impl: rounds `addend` to Q12, adds it to the
 * fixed-point value at `value` and writes the sum through `result`.
 * SAME EXECUTION: fx_sub_f32_thunk is the identical tail-call thunk; only its
 * relocated target (fx_sub_f32) differs. */
void fx_add_f32(M2C_UNK result, M2C_UNK value, f32 addend) {
    void fx_add_f32_impl(M2C_UNK, M2C_UNK, f32);

    fx_add_f32_impl(result, value, addend);
}

/* Rounds addend to Q12 (round-to-nearest) and adds it to the fixed-point value
 * at value, writing the sum through result via the shared fixed-point add helper.
 * SAME EXECUTION: the float-to-Q12 rounding prologue is byte-identical across
 * fx_sub_f32_impl, fx_angle_add_deg and the other 28-instruction clones in this
 * family (e.g. fx_sub_f32_reversed); only the helper taking the rounded operand differs. */
void fx_add_f32_impl(M2C_UNK result, M2C_UNK value, f32 addend) {
    int fx_add_q12_to_result();
    s32 addendFx;
    f32 rounded;

    if (addend > 0.0f) {
        rounded = 0.5f + addend * FX_Q12_SCALE;
    } else {
        rounded = addend * FX_Q12_SCALE - 0.5f;
    }
    addendFx = (s32)rounded;
    fx_add_q12_to_result(result, value, &addendFx);
}

void fx_sub_q12_ptr(s32 *result, s32 *value, s32 *subtrahend) {
    s32 difference;

    /* Subtract the Q12 value pointed to by subtrahend from the in-place Q12 value
       and write the difference through both pointers. SAME EXECUTION: no
       byte-identical twin; fx_sub_q12 and fx_sub_q12_alt share this in-place
       write shape but take an int subtrahend shifted left by 12. */
    difference = *value - *subtrahend;
    *value = difference;
    *result = difference;
}

void byte_board_pos_scale_8(M2C_UNK outPos, void *srcPos) {
    /* Write into outPos a fresh tagged ByteBoardPos whose tile coordinates are the
     * source's +4/+5 bytes scaled by eight (truncated to u8).
     * NOTE (same execution): this x8 byte scaling is also performed inline in the
     * effect unit-tracking routines arrow_volley_effect_update_from_unit and func_0200f958. */
    init_byte_board_pos(outPos, (u8)(((ByteBoardPos *)srcPos)->x * 8), (u8)(((ByteBoardPos *)srcPos)->y * 8));
}

/* Thin tail-call wrapper: subtract the float `right` from the Q12 value pointed
 * to by `left` and store the difference through `result` (forwards to fx_sub_f32).
 * NOTE (same execution): fx_add_f32 has the identical one-call wrapper shape but
 * forwards to fx_add_f32_impl; no byte-identical whole-function twin exists
 * because the tail-call relocation names a different helper. */
void fx_sub_f32_thunk(M2C_UNK result, M2C_UNK left, f32 right) {
    void fx_sub_f32(M2C_UNK, M2C_UNK, f32);
    fx_sub_f32(result, left, right);
}

void fx_sub_f32(M2C_UNK result, M2C_UNK left, f32 right) {
    int fx_sub_q12_to_result();
    s32 rightQ12;
    f32 scaled;

    /* Round the float operand to Q12 and subtract it from the Q12 value pointed
       to by left, writing the difference through result. SAME EXECUTION: the
       float->Q12 rounding prologue is byte-identical in func_0200e50c,
       fx_sub_f32_in_place, fx_sub_f32_reversed, fx_div_f32 and fx_mul_f32; only the
       final Q12 operation differs. */
    if (right > 0.0f) {
        scaled = FX_Q12_ROUND_HALF + right * FX_Q12_SCALE;
    } else {
        scaled = right * FX_Q12_SCALE - FX_Q12_ROUND_HALF;
    }
    rightQ12 = (s32)scaled;
    fx_sub_q12_to_result(result, left, &rightQ12);
}

/* Add a whole-unit amount shifted into Q12 to the fixed-point accumulator at
 * value and mirror the new total into out. NOTE (same execution): fx_sub_q12 and
 * fx_sub_q12_alt share this write-back/mirror shape but subtract the shifted integer. */
void fx_add_q12(s32 *out, s32 *value, s32 wholeUnits) {
    s32 sum;

    sum = *value + (wholeUnits << FX_Q12_SHIFT);
    *value = sum;
    *out = sum;
}

/* Round the float subtrahend to Q12 (round-to-nearest) and subtract it from the
 * Q12 value pointed to by value, writing the difference through both pointers.
 * SAME EXECUTION: the float->Q12 rounding prologue is byte-identical in
 * fx_angle_add_deg, fx_sub_f32, fx_div_f32 and fx_mul_f32; only the final Q12
 * operation (subtract in place) differs. */
void fx_sub_f32_in_place(s32 *result, s32 *value, f32 subtrahend) {
    s32 difference;
    f32 rounded;

    if (subtrahend > 0.0f) {
        rounded = FX_Q12_ROUND_HALF + subtrahend * FX_Q12_SCALE;
    } else {
        rounded = subtrahend * FX_Q12_SCALE - FX_Q12_ROUND_HALF;
    }
    difference = *value - (s32)rounded;
    *value = difference;
    *result = difference;
}

void arrow_high_light_effect_slot_05(void *self) {
    extern M2C_UNK g_game_state_root;
    extern M2C_UNK g_sprite_upload_buffer;
    M2C_UNK point2d_init(void *);
    s32 is_world_point_visible(void *, void *);
    s32 is_sprite_palette_ready(void *, void *);
    void palette_ref_init(M2C_UNK, s32);
    void palette_ref_drop(void *);
    void gfx_set_sprite_upload_params(void *, void *, s32);
    void gx_emit_flags_set(s32);
    void sprite_configure_render();
    void sprite_submit_state_single(void *);
    s16 screenPoint[4];
    s32 paletteRef[3];
    void *spriteManager;
    void *handle;
    s32 index;
    s32 screenX, screenY;
    s32 animId;

    /* Project the effect's world point to the screen, upload the sprite manager's
       graphics and draw the selected child sprite at that position. Same execution
       as draw_box_effect_slot_05 and the other *_effect_slot_05 drawers. */
    point2d_init(screenPoint);
    if (!is_world_point_visible((u8 *)self + ARROW_HIGH_LIGHT_EFFECT_POS0, screenPoint))
        return;
    spriteManager = *(void **)((u8 *)(*(void **)&g_game_state_root) + 192);
    if (!is_sprite_palette_ready(self, spriteManager))
        return;
    palette_ref_init((M2C_UNK)paletteRef, (s32)spriteManager);
    handle = *(void **)((u8 *)paletteRef + 8);
    index = *(s32 *)((u8 *)handle + 56);
    palette_ref_drop(paletteRef);
    gfx_set_sprite_upload_params(&g_sprite_upload_buffer, (u8 *)spriteManager + 16, index);
    *(volatile u32 *)GX_FIFO_440 = 1;
    *(volatile u32 *)GX_FIFO_444 = 0;
    gx_emit_flags_set(15);
    *(volatile u32 *)GX_FIFO_454 = 0;
    screenX = screenPoint[2] << 12;
    screenY = screenPoint[3] << 12;
    *(volatile u32 *)GX_FIFO_470 = screenX;
    *(volatile u32 *)GX_FIFO_470 = screenY;
    *(volatile u32 *)GX_FIFO_470 = 0;
    handle = *(void **)((u8 *)self + ARROW_HIGH_LIGHT_EFFECT_HANDLE);
    index = *(s32 *)((u8 *)self + ARROW_HIGH_LIGHT_EFFECT_ANIM_INDEX);
    animId = ((s32 *)handle)[index];
    if (animId != 0) {
        sprite_configure_render((u8 *)self + ARROW_HIGH_LIGHT_EFFECT_CHILD_LIST, animId, 0);
        *(volatile u32 *)GX_FIFO_444 = 0;
        sprite_submit_state_single((u8 *)self + ARROW_HIGH_LIGHT_EFFECT_CHILD_LIST);
        *(volatile u32 *)GX_FIFO_448 = 1;
    }
    *(volatile u32 *)GX_FIFO_448 = 1;
}

void palette_ref_init(M2C_UNK paletteRef, s32 spriteManager) {
    M2C_UNK palette_ref_block_init_from_holder(M2C_UNK, s32);

    /* Initialise a palette-reference block from the palette holder embedded at +76 of
     * the sprite manager. SAME EXECUTION: palette_ref_init_from_game_state in main_0203B3AC.c is a
     * byte-identical wrapper that initialises its block from the same holder. */
    palette_ref_block_init_from_holder(paletteRef, spriteManager + SPRITE_MANAGER_PALETTE_HOLDER_OFF);
}

M2C_UNK arrow_high_light_effect_init_base(s32 effectAddr, M2C_UNK kind) {
    M2C_UNK fx_vec_init(void *);
    M2C_UNK point2d_init(void *);
    M2C_UNK mem_fill_words(M2C_UNK, void *, M2C_UNK);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK arrow_high_light_effect_vtable;
    void *effect = (void *)effectAddr;

    /* Base constructor for the arrow-high-light effect: chain the d-list, base
     * and arrow-high-light vtables, clear the d-list links and both fixed-point
     * vectors, store the owning kind, reset the board cursor and draw flags,
     * and zero the visual-effect handle and child list.  Same execution as
     * build_construction_effect_init_base and the other effect base constructors; only the final
     * vtable differs. */
    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, ARROW_HIGH_LIGHT_EFFECT_NEXT_OFF) = 0;
    M2C_FIELD(effect, s32 *, ARROW_HIGH_LIGHT_EFFECT_PREV_OFF) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, ARROW_HIGH_LIGHT_EFFECT_KIND_OFF) = (s32)kind;
    fx_vec_init((u8 *)effect + ARROW_HIGH_LIGHT_EFFECT_POS0);
    fx_vec_init((u8 *)effect + ARROW_HIGH_LIGHT_EFFECT_POS1);
    point2d_init((u8 *)effect + ARROW_HIGH_LIGHT_EFFECT_BOARD_POS);
    M2C_FIELD(effect, M2C_UNK **, 0) = &arrow_high_light_effect_vtable;
    M2C_FIELD(effect, s32 *, ARROW_HIGH_LIGHT_EFFECT_HANDLE) = 0;
    mem_fill_words(0, (u8 *)effect + ARROW_HIGH_LIGHT_EFFECT_CHILD_LIST, 60);
    return effectAddr;
}

/* Allocate a 152-byte arrow-high-light base effect from its pool for the given
 * owning kind; do nothing if the allocation fails.
 * NOTE (same execution): fire_ball_base_create, lightning_bolt_base_create,
 * func_02011e70 and func_020126fc run the same allocate / null-check / init-base
 * skeleton with other sizes, tags, call-site ids and constructors. */
void arrow_high_light_effect_base_create(s32 kind) {
    M2C_UNK arrow_high_light_effect_init_base(s32, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_arrow_high_light_effect_alloc_tag;
    s32 effect;

    effect = effect_alloc(ARROW_HIGH_LIGHT_EFFECT_SIZE, &g_arrow_high_light_effect_alloc_tag, ARROW_HIGH_LIGHT_BASE_CREATE_ID);
    if (effect == 0) {
        return;
    }
    arrow_high_light_effect_init_base(effect, kind);
}

/* No-op hook at vtable slot 10 of the arrow-high-light effect: this slot has no
 * per-effect behaviour, so it just returns.
 * NOTE (same execution): effect_slot_00, animation_instance_dtor,
 * animation_instance_base_dtor, the field-scene shared effect constructor and
 * field_scene_shared_effect_dtor are the same empty `bx lr` stub. */
void arrow_high_light_effect_slot_10(void) {
}

/* Vtable slot 07 of the arrow-high-light effect: write a fresh tagged ByteBoardPos
 * of size 24x16 (the effect's sprite extent) into the caller's output pointer by
 * tail-calling init_byte_board_pos with the two byte dimensions.
 * NOTE (same execution): arrow_high_light_effect_init_board_pos_1x1 and the other *_effect_slot_06
 * / *_effect_slot_07 size slots (e.g. health_boost_trail_star_effect_slot_07) use this
 * identical tail-call shape with different fixed dimensions. */
void arrow_high_light_effect_slot_07(M2C_UNK spriteSize) {
    M2C_UNK init_byte_board_pos(M2C_UNK, M2C_UNK, M2C_UNK);
    init_byte_board_pos(spriteSize, 24, 16);
}

/* Vtable slot 06 for the arrow-high-light effect: initialise the caller's
 * ByteBoardPos at boardPos to a 1x1 tile with init_byte_board_pos.
 * NOTE (same execution): arrow_high_light_effect_slot_07 and the
 * health_boost_trail_star_effect slot_06/_07 size setters share this same
 * one-call shape; only the (x, y) constants differ. */
void arrow_high_light_effect_init_board_pos_1x1(M2C_UNK boardPos) {
    init_byte_board_pos(boardPos, 1, 1);
}

/* Vtable slot 09 of the arrow-high-light effect: set the done bit in the effect's
 * draw-flag byte, leaving the other flag bits untouched.
 * NOTE (same execution): thunder_hammer_effect_slot_09, roar_effect_slot_09,
 * jiggle_effect_slot_09 and generic_explosion_effect_slot_09 are byte-identical
 * set-done-bit wrappers on the same shared EffectDrawFlags byte. */
void arrow_high_light_effect_slot_09(void *effect) {
    M2C_FIELD(effect, u8 *, ARROW_HIGH_LIGHT_EFFECT_FLAGS) = (u8)((M2C_FIELD(effect, u8 *, ARROW_HIGH_LIGHT_EFFECT_FLAGS) & ~EFFECT_FLAG_DONE) | EFFECT_FLAG_DONE);
}

/* Vtable slot 08 of the arrow-high-light effect: set the active bit in the effect's
 * draw-flag byte, leaving the other flag bits untouched.
 * NOTE (same execution): cluster_bomb_effect_slot_08, victory_effect_slot_08 and
 * the other *_effect_slot_08 handlers run this same active-bit set on their own
 * effect objects. */
void arrow_high_light_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, ARROW_HIGH_LIGHT_EFFECT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, ARROW_HIGH_LIGHT_EFFECT_FLAGS) | EFFECT_FLAG_ACTIVE);
}

/* Vtable slot 01 of the base effect: free the effect whose handle arrives in r0
 * (the implicit argument to effect_free) and return that handle. It pairs with the
 * empty effect_slot_00 (non-deleting destructor) in base_effect_vtable.
 * SAME EXECUTION: wi_fi_scan_for_parents_event_slot_01, unit_container_effect_delete,
 * flash_effect_slot_01 and the C++ deleting-destructor slots use this identical
 * free-and-return skeleton. */
s32 effect_slot_01(s32 effect) {
    M2C_UNK effect_free();
    effect_free();
    return effect;
}

/* Non-deleting destructor (vtable slot 0) of the base effect: a base effect owns
 * no resources that slot 0 must release, so teardown is a no-op. It pairs with
 * effect_slot_01 (free the effect and return its handle) in base_effect_vtable.
 * NOTE (same execution): byte-identical to every other empty `bx lr` non-deleting
 * destructor in this build, e.g. vector2s16_slot_00 (main_0200D504.c) and
 * event_base_slot_00 (main_02009b30.c). */
void effect_slot_00(void) {
}

/* Compute *result = (integer << 12) - *q12: convert the integer operand to Q12
 * in a temporary and hand it to fx_sub as the minuend.
 * NOTE (same execution): fx_vec_sub_const, fx_add_q12_from_int, fx_sub_whole_to_result and
 * func_02010308 use the same shift-into-a-temporary / subtract-helper skeleton,
 * with the Q12 and integer operands swapped (Q12 - integer<<12). */
void fx_sub_q12_from_int(M2C_UNK result, u32 integer, M2C_UNK q12) {
    void fx_sub();
    s32 integerQ12;

    integerQ12 = (s32)(integer << 12);
    ((void (*)(M2C_UNK, s32 *, M2C_UNK))fx_sub)(result, &integerQ12, q12);
}

/* Tail-call thunk: forwards its incoming argument registers unchanged to
 * fx_sub_q12_to_result, which computes *result = *value - *subtrahend in Q12.
 * SAME EXECUTION: fx_add is the byte-identical 12-byte ldr r12 / bx r12 thunk
 * to fx_add_q12_to_result; catalog_get_by_gfx_id uses the same tail-call shape. */
void fx_sub(M2C_UNK result, s32 *value) {
    M2C_UNK fx_sub_q12_to_result();
    fx_sub_q12_to_result();
}

/* Tail-call alias of fx_add_q12_to_result: adds the two Q12 fixed-point values
   referenced by the incoming result/left/right pointers and stores the sum
   through result. SAME EXECUTION: the body is a single tail call, so it runs
   identically to a direct call to fx_add_q12_to_result; the many 3-arg fx_add
   call sites across the game all bind to this alias. */
void fx_add(void) {
    int fx_add_q12_to_result();
    fx_add_q12_to_result();
}

/* Negates the Q12 value pointed to by value into result, by handing it to the
 * integer-minus-Q12 helper with a zero integer (0 - *value).
 * NOTE (same execution): no byte-identical twin of this wrapper is known, but the
 * integer-minus-Q12 helper it calls is byte-identical to fx_vec_sub_const,
 * fx_add_q12_from_int and fx_sub_whole_to_result. */
void fx_negate(M2C_UNK result, s32 *value) {
    void fx_sub_q12_from_int();
    s32 q12Value;

    q12Value = *value;
    fx_sub_q12_from_int(result, 0, &q12Value);
}

/*
 * Constructor for an arrow-volley effect entry: installs the base and
 * arrow-volley vtables, zeroes the two embedded fixed-point vectors, the board
 * position and the draw flags, takes a fresh slot id, sets up the child fx list
 * and vector, copies the source pair, flag bytes and fixed-point value into the
 * transform, then allocates the visual effect and syncs it.
 *
 * Same execution as the sibling effect constructors crab_swarm_effect_init,
 * monkey_swarm_effect_init, upgrade_effect_init, space_laser_effect_init, victory_effect_init
 * and coconut_storm_effect_init; only the final vtable, payload sizes and ids differ.
 */
M2C_UNK arrow_volley_effect_init(s32 effectAddr, M2C_UNK fxData, M2C_UNK byteParams, s32 *valuePtr) {
    extern M2C_UNK vtable_d_list_item, base_effect_vtable, arrow_volley_effect_vtable, data_02142c24;
    extern s32 g_effect_slot_id_next;
    void vector2f_init_xy(void *, void *, void *);
    void make_board_pos(void *, s32, s32);
    void c_list_init(void *);
    M2C_UNK fx_vec_init(void *);
    M2C_UNK fx_copy(void *, s32 *);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void arrow_volley_effect_set_emitter_pos(void *);
    s32 value, pos1Y, pos1X, pos0Y, pos0X, srcY, srcX;
    void *effect = (void *)effectAddr;
    s32 *src = (s32 *)fxData;
    u8 *flags = (u8 *)byteParams;

    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, 4) = 0;
    M2C_FIELD(effect, s32 *, 8) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, 12) = 0;
    pos0X = 0;
    pos0Y = 0;
    vector2f_init_xy((u8 *)effect + 16, &pos0X, &pos0Y);
    M2C_FIELD(effect, s32 *, 28) = 0;
    M2C_FIELD(effect, s32 *, 32) = 0;
    pos1X = 0;
    pos1Y = 0;
    vector2f_init_xy((u8 *)effect + 40, &pos1X, &pos1Y);
    M2C_FIELD(effect, u16 *, 52) = 0;
    make_board_pos((u8 *)effect + 56, 0, 0);
    M2C_FIELD(effect, u8 *, 64) &= ~EFFECT_FLAG_DONE;
    M2C_FIELD(effect, u8 *, 64) &= ~EFFECT_FLAG_ACTIVE;
    M2C_FIELD(effect, u8 *, 64) &= ~EFFECT_FLAG_STATE;
    M2C_FIELD(effect, u8 *, 64) &= ~EFFECT_FLAG_FIXED_SCREEN_POS;
    M2C_FIELD(effect, s32 *, 36) = g_effect_slot_id_next++;
    M2C_FIELD(effect, M2C_UNK **, 0) = &arrow_volley_effect_vtable;
    c_list_init((u8 *)effect + 68);
    fx_vec_init((u8 *)effect + 92);
    srcX = src[1];
    fx_copy((u8 *)effect + 20, &srcX);
    srcY = src[2];
    fx_copy((u8 *)effect + 24, &srcY);
    M2C_FIELD(effect, u8 *, 84) = flags[0];
    M2C_FIELD(effect, u8 *, 85) = flags[1];
    value = *valuePtr;
    fx_copy((u8 *)effect + 28, &value);
    M2C_FIELD(effect, s32 *, 80) = 0;
    M2C_FIELD(effect, u8 *, 87) = 0;
    M2C_FIELD(effect, u8 *, 88) = 0;
    M2C_FIELD(effect, u8 *, 86) = 0;
    M2C_FIELD(effect, s32 *, 80) = effect_alloc(8, &data_02142c24, 197);
    arrow_volley_effect_set_emitter_pos(effect);
    return effectAddr;
}

void *arrow_volley_effect_slot_00(void *effect) {
    M2C_UNK fx_child_list_destroy(void *);
    s32 fx_child_list_pop_back(void *);
    extern M2C_UNK arrow_volley_effect_vtable;

    /* Vtable slot 00: tear down the arrow-volley effect but leave its block in the
       arena. Restore the class vtable, release the sprite-animation table handle at
       +80, drain the child sprite d_list at +68 through each node's destroy method,
       then release the list itself. SAME EXECUTION as arrow_volley_effect_slot_01,
       coconut_storm_effect_slot_00, bridge_construction_effect_slot_00 and
       artillery_effect_slot_00; slot_01 is this teardown plus the final effect_free. */
    M2C_FIELD(effect, M2C_UNK **, ARROW_VOLLEY_EFFECT_VTABLE) = &arrow_volley_effect_vtable;
    if (M2C_FIELD(effect, s32 *, ARROW_VOLLEY_EFFECT_FX_HANDLE) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, ARROW_VOLLEY_EFFECT_CHILD_COUNT) != 0) {
        do {
            if (fx_child_list_pop_back((u8 *)effect + ARROW_VOLLEY_EFFECT_CHILD_LIST) != 0) {
                effect_free();
            }
        } while (M2C_FIELD(effect, s32 *, ARROW_VOLLEY_EFFECT_CHILD_COUNT) != 0);
    }
    fx_child_list_destroy((u8 *)effect + ARROW_VOLLEY_EFFECT_CHILD_LIST);
    return effect;
}

void *arrow_volley_effect_slot_01(void *effect) {
    M2C_UNK effect_free();
    M2C_UNK fx_child_list_destroy(void *);
    s32 func_020efa7c(void *);
    extern M2C_UNK arrow_volley_effect_vtable;

    /* Vtable slot 01: destroy the arrow-volley effect and return its block to the
       arena. Restore the class vtable, release the animation-table handle, drain
       the child sprite list and free the effect itself. SAME EXECUTION:
       arrow_volley_effect_slot_00 is this teardown without the final effect_free;
       crab_swarm_effect_slot_01, monkey_swarm_effect_slot_01,
       upgrade_effect_slot_01 and the other effect slot_01 destructors use the
       same sequence with other vtables and field offsets. */
    M2C_FIELD(effect, M2C_UNK **, ARROW_VOLLEY_EFFECT_VTABLE) = &arrow_volley_effect_vtable;
    if (M2C_FIELD(effect, s32 *, ARROW_VOLLEY_EFFECT_FX_HANDLE) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, ARROW_VOLLEY_EFFECT_CHILD_COUNT) != 0) {
        do {
            if (func_020efa7c((u8 *)effect + ARROW_VOLLEY_EFFECT_CHILD_LIST) != 0) {
                effect_free();
            }
        } while (M2C_FIELD(effect, s32 *, ARROW_VOLLEY_EFFECT_CHILD_COUNT) != 0);
    }
    fx_child_list_destroy((u8 *)effect + ARROW_VOLLEY_EFFECT_CHILD_LIST);
    effect_free(effect);
    return effect;
}

void arrow_volley_effect_setup(M2C_UNK fxData, M2C_UNK byteParams, s32 *valuePtr) {
    M2C_UNK arrow_volley_effect_init(s32, M2C_UNK, M2C_UNK, s32 *);
    extern M2C_UNK g_arrow_volley_effect_alloc_tag;
    s32 copiedValue;
    s32 effectAddr;

    /* Spawn an arrow-volley effect: allocate its 104-byte block, copy the caller's
     * in/out value and pass it with the fx position and byte parameters to the
     * initializer. Nothing is spawned when the arena cannot allocate.
     * NOTE (same execution): arrow_high_light_effect_setup, crab_swarm_effect_setup,
     * flash_effect_spawn and generic_explosion_effect_spawn run the same allocate / copy-param / init
     * skeleton with different sizes, tags, ids and initializers. */
    effectAddr = effect_alloc(ARROW_VOLLEY_EFFECT_BLOCK_SIZE, &g_arrow_volley_effect_alloc_tag, ARROW_VOLLEY_EFFECT_SPAWN_ID);
    if (effectAddr == 0) {
        return;
    }
    copiedValue = *valuePtr;
    arrow_volley_effect_init(effectAddr, fxData, byteParams, &copiedValue);
}

void sprite_init_quad_descriptor(void *, void *, void *, s32, s32, void *, s32, s32, s32);
void *get_widget_anim(s32, s32);
void vector2f_init_xy(void *, void *, void *);
void func_0200ebd4(void *arg0) {
    return;
}
/* 99.4% match (score 30); the last 6 operands are register homes only.
 * Target: p1c=&sp1C in r6 (matches), p14=&sp14 in r5, sprite data ptr in r8.
 * Ours:   p14 in r8, sprite data ptr in r5. Instruction stream is otherwise the
 * target's, so this function executes exactly like the original. */
/* Same execution as the original; only r5/r8 register allocation differs. */
#pragma scheduling off
void arrow_volley_effect_slot_02(void *arg0) {
    void *func_020e3e08(s32, s32);
    void func_020f27d4(void *, void *, void *);

    u8 *r8;
    u8 sp1C[12];
    u8 sp14[8];
    u8 *p1c;
    u8 *p14;
    s32 i;
    s32 j;
    u8 *var_r7;
    void **temp;

    j = 0;
    for (i = 0; i < 2; i++) {
        (*(void ***)((u8 *)arg0 + 80))[j] = func_020e3e08(i + 1262, 0);
        j++;
    }

    var_r7 = *(u8 **)((u8 *)arg0 + 68);
    if (var_r7 == NULL) {
        return;
    }
    p1c = sp1C;
    p14 = sp14;
    do {
        temp = *(void ***)((u8 *)arg0 + 80);
        *(void ***)(var_r7 + 8) = temp;
        if (temp != NULL) {
            void *temp2 = *(void **)(var_r7 + 8);
            void *r2 = *(void **)temp2;
            r8 = *(u8 **)r2;
            func_020f27d4(p1c, var_r7 + 76, var_r7 + 80);
            func_020f2bbc((int)p14, *(u16 *)(r8 + 4) & 255, *(u16 *)(r8 + 6) & 255);
            sprite_init_quad_descriptor(var_r7 + 12, p1c, p14, 31, 0, *(void **)*(void **)(var_r7 + 8), 0, 0, 0);
        }
        var_r7 = *(u8 **)var_r7;
    } while (var_r7 != NULL);
}
#pragma scheduling on
void arrow_volley_effect_slot_03(void *effect) {
    s32 i;
    void *child;

    /* Vtable slot 03: clear the effect's cached widget-anim id table at +80/+84,
       then detach every child sprite node in the +68 list from that table.
       SAME EXECUTION: health_boost_trail_star_effect_slot_03,
       generic_explosion_effect_slot_03 and bridge_construction_effect_slot_03
       run the same clear-table / walk-children skeleton with their own table
       sizes and field offsets. */
    for (i = 0; i < ARROW_VOLLEY_EFFECT_ANIM_COUNT; i++) {
        ((s32 **)(effect))[ARROW_VOLLEY_EFFECT_FX_HANDLE / 4][i] = 0;
    }
    child = *(void **)(effect + ARROW_VOLLEY_EFFECT_CHILD_LIST);
    if (child == NULL) {
        return;
    }
    do {
        *(s32 *)(child + ARROW_VOLLEY_CHILD_ANIM_HANDLE) = 0;
        child = *(void **)(child + ARROW_VOLLEY_CHILD_NEXT);
    } while (child != NULL);
}

/* Refresh the arrow-volley effect's placement from the unit named by its query
 * slot: reject a ref that is not current or has a distinct parent, then seed a
 * board cursor from the unit's part shape, copy its world position into the
 * effect's two fixed-point coordinates, accumulate half the part width into x
 * and store the scaled part height at ARROW_VOLLEY_EFFECT_HALF_HEIGHT.
 * NOTE (same execution): space_laser_effect_update_from_unit, upgrade_effect_update_from_unit,
 * coconut_storm_effect_update_from_unit and func_0200f958 track a queried unit
 * with this skeleton, using their own query offsets, speeds and scales. */
void arrow_volley_effect_update_from_unit(void *effect) {
    s32 get_current_ref(void);
    s32 same_unit_ref(M2C_UNK, s32);
    M2C_UNK get_entity_at_query_pos(M2C_UNK);
    s32 has_distinct_parent_ref(void);
    s32 catalog_get_part_offset(s32);
    void copy_byte_board_pos(void *, s32);
    M2C_UNK get_unit_world_pos(M2C_UNK, s32);
    M2C_UNK fx_copy(void *, s32 *);
    M2C_UNK init_byte_board_pos(s32, s32, s32);
    void byte_board_pos_scale_8(s32, void *);
    void fx_accumulate(void *, void *, s32 *);
    struct {
        u8 partX;
        u8 partY;
        s32 worldX;
        s32 worldY;
        s32 halfWidthAccum;
        s32 halfWidthFp;
        u8 boardPos[8];
        u8 scaledPos[8];
        u8 partShape[8];
    } s;
    s32 isCurrentRef;
    M2C_UNK unit;
    M2C_UNK worldPos;
    s16 product;

    isCurrentRef = same_unit_ref((u8 *)effect + ARROW_VOLLEY_EFFECT_QUERY_POS, get_current_ref());
    isCurrentRef = (isCurrentRef == 0);
    if (isCurrentRef == 0) {
        return;
    }
    unit = get_entity_at_query_pos((u8 *)effect + ARROW_VOLLEY_EFFECT_QUERY_POS);
    if ((s32)unit == 0) {
        return;
    }
    if (has_distinct_parent_ref()) {
        return;
    }
    copy_byte_board_pos(s.partShape, catalog_get_part_offset(M2C_FIELD(unit, s32 *, SIM_ACTOR_BOARD_POS)));
    {
        u8 *header = M2C_FIELD(M2C_FIELD(unit, s32 *, SIM_ACTOR_BOARD_POS), void **, 4);
        u8 partX = header[30];
        u8 partY = header[31];
        s.partX = partX;
        s.partY = partY;
        init_byte_board_pos((s32)s.boardPos, partX, partY);
    }
    byte_board_pos_scale_8((s32)s.scaledPos, s.boardPos);
    worldPos = get_unit_world_pos(unit, (product = (u8)s.partShape[4] * 24, 0));
    s.worldX = M2C_FIELD(worldPos, s32 *, 4);
    fx_copy((void *)((u8 *)effect + FX_OBJ_VAL0), &s.worldX);
    s.worldY = M2C_FIELD(worldPos, s32 *, 8);
    fx_copy((void *)((u8 *)effect + FX_OBJ_VAL1), &s.worldY);
    s.halfWidthFp = (product >> 1) << 12;
    fx_accumulate(&s.halfWidthAccum, (void *)((u8 *)effect + FX_OBJ_VAL0), &s.halfWidthFp);
    M2C_FIELD(effect, u8 *, ARROW_VOLLEY_EFFECT_HALF_HEIGHT) = s.scaledPos[5];
}

void arrow_volley_effect_set_emitter_pos(void *effect) {
    M2C_UNK fx_copy(void *, s32 *);
    void arrow_volley_effect_update_from_unit();
    s32 posY;
    s32 posX;

    /* Refresh the arrow-volley effect from its tracked unit, then snapshot the
     * live Q12 position into the reference vector slot_04 uses as its emitter.
     * SAME EXECUTION: monkey_swarm_effect_set_emitter_pos copies into +112/+116. */
    arrow_volley_effect_update_from_unit();
    posX = M2C_FIELD(effect, s32 *, FX_OBJ_VAL0);
    fx_copy(effect + ARROW_VOLLEY_EFFECT_REF_X, &posX);
    posY = M2C_FIELD(effect, s32 *, FX_OBJ_VAL1);
    fx_copy(effect + ARROW_VOLLEY_EFFECT_REF_Y, &posY);
}

#pragma peephole off
s32 arrow_volley_effect_slot_04(void *arg0) {
    void arrow_volley_effect_update_from_unit();
    void vec2_sub(void *, void *, void *);
    void fx_negate(M2C_UNK, s32 *);
    M2C_UNK fx_copy(void *, s32 *);
    s32 rng_get_context(void);
    s32 rng_next_scaled(s32, void *, s32, s32);
    s32 effect_alloc(s32, void *, s32);
    void *arrow_high_light_child_sprite_init(void *, s32, s32 *, s32 *);
    void sprite_set_shade(void *, u8);
    void color3_init(void *, s32, s32, s32);
    void sprite_set_rgb555(void *, void *);
    void sprite_set_pos(void *, void *);
    void c_list_push_back(void *, s32);
    void fx_accumulate(void *, void *, s32 *);
    void fx_mul_f32(s32 *, s32 *, f32);
    void vec2_add(void *, void *, void *);
    void refresh_sprite_screen_y_from_world(void *, void *, s32);
    void c_list_remove(void *, void *);
    s32 effect_free();
    extern M2C_UNK data_02142c24;
    s32 t, r4, r9;
    struct {
        s32 sp0;
        s32 sp4;
        s32 sp8;
        s32 spc;
        s32 sp10;
        s32 sp14;
        s32 sp18;
        s32 sp1c;
        s32 sp20;
        s32 sp24;
        s32 sp28;
        s32 sp2c;
        s32 sp30;
        s32 sp34;
        s32 sp38;
        s32 sp3c;
        s32 sp40;
        s32 sp44[3];
        s32 sp50[3];
        s32 sp5c[3];
        s32 sp68[3];
        s32 sp74[3];
    } s;
    void *r7, *r8;
    u8 b;
    arrow_volley_effect_update_from_unit();
    if (M2C_FIELD(arg0, u8 *, 86) < 5) {
        b = M2C_FIELD(arg0, u8 *, 88);
        M2C_FIELD(arg0, u8 *, 88) = b - 1;
        if (!b) {
            M2C_FIELD(arg0, u8 *, 88) = 5;
            M2C_FIELD(arg0, u8 *, 86)++;
            vec2_sub(s.sp74, (u8 *)arg0 + 16, (u8 *)arg0 + 92);
            s.sp40 = s.sp74[2];
            if (s.sp40 > 0) {
                s.sp30 = s.sp40;
                fx_negate(&s.sp2c, &s.sp30);
                fx_copy(&s.sp40, &s.sp2c);
            }
            s.sp28 = (rng_next_scaled(rng_get_context(), &data_02142c24, 320, 10) - 5) << 12;
            fx_copy(&s.sp3c, &s.sp28);
            s.sp24 = (rng_next_scaled(rng_get_context(), &data_02142c24, 322, 40) + 40) << 12;
            ((void (*)(s32 *, s32 *, s32 *))fx_sub)(&s.sp38, &s.sp40, &s.sp24);
            s.sp34 = 0;
            t = s.sp38 >> 12;
            if (-t > M2C_FIELD(arg0, u8 *, 87)) {
                s.sp20 = -(t + M2C_FIELD(arg0, u8 *, 87));
                fx_copy(&s.sp34, &s.sp20);
            }
            r4 = effect_alloc(88, &data_02142c24, 328);
            if (r4) {
                ((void (*)(s32 *, s32 *, s32 *))fx_sub)(&s.sp1c, &s.sp38, &s.sp34);
                s.sp18 = s.sp3c;
                r4 = (s32)arrow_high_light_child_sprite_init((void *)r4, M2C_FIELD(arg0, s32 *, 80), &s.sp18, &s.sp1c);
            }
            sprite_set_shade((u8 *)r4 + 12, 31);
            color3_init(&s.sp10, 31, 31, 31);
            sprite_set_rgb555((u8 *)r4 + 12, &s.sp10);
            ((void (*)(s32 *, s32 *, s32 *))fx_sub)(&s.spc, &s.sp38, &s.sp34);
            vector2f_init_xy(s.sp68, &s.sp3c, &s.spc);
            sprite_set_pos((u8 *)r4 + 12, s.sp68);
            c_list_push_back((u8 *)arg0 + 68, r4);
        }
    }
    r7 = *(void **)((u8 *)arg0 + 68);
    while (r7) {
            r8 = *(void **)r7;
            if (M2C_FIELD(r7, u8 *, 73)) {
                sprite_set_shade((u8 *)r7 + 12, M2C_FIELD(r7, u8 *, 74));
                M2C_FIELD(r7, u8 *, 74) >>= 1;
            }
            if (*(s32 *)((u8 *)r7 + 80) >= 61440) {
                M2C_FIELD(r7, u8 *, 73) = 1;
                M2C_FIELD(r7, u8 *, 75) = 1;
            } else {
                vector2f_init_xy(s.sp5c, (u8 *)r7 + 76, (u8 *)r7 + 80);
                sprite_set_pos((u8 *)r7 + 12, s.sp5c);
                s.sp0 = *(s32 *)((u8 *)r7 + 84);
                fx_accumulate(&s.sp4, (u8 *)r7 + 80, &s.sp0);
                fx_mul_f32(&s.sp8, (s32 *)((u8 *)r7 + 84), 1.25f);
            }
            r9 = M2C_FIELD(r7, u8 *, 74) == 0;
            vector2f_init_xy(s.sp50, (u8 *)r7 + 76, (u8 *)r7 + 80);
            vec2_add(s.sp44, (u8 *)arg0 + 16, s.sp50);
            refresh_sprite_screen_y_from_world((u8 *)r7 + 12, s.sp44, 50);
            if (r9) {
                c_list_remove((u8 *)arg0 + 68, r7);
                if (r7)
                    effect_free(r7);
            }
            r7 = r8;
    }
    if ((((u32)(M2C_FIELD(arg0, u8 *, 64) << 31)) >> 31) || (*(s32 *)((u8 *)arg0 + 76) == 0))
        return 1;
    return 0;
}
/* Subtracts two 12-byte fixed-point vectors: compute the x and y differences
 * with fx_sub into temporaries, then copy them into the destination vector.
 * NOTE (same execution): mirrors vec2_add, which uses fx_add with the same
 * vtable init, component offsets and temporary-then-copy shape. */
void vec2_sub(void *result, void *left, void *right) {
    s32 diffX;
    s32 diffY;

    fx_vec_init();
    ((void (*)(s32 *, void *, void *))fx_sub)(&diffX, (u8 *)left + FX_VEC_X, (u8 *)right + FX_VEC_X);
    fx_copy((u8 *)result + FX_VEC_X, &diffX);
    ((void (*)(s32 *, void *, void *))fx_sub)(&diffY, (u8 *)left + FX_VEC_Y, (u8 *)right + FX_VEC_Y);
    fx_copy((u8 *)result + FX_VEC_Y, &diffY);
}

/* Constructor for one arrow-high-light child sprite: clear the list links and
 * the embedded sprite render state, attach the parent's sprite reference, then
 * seed the fade/brightness bytes and the fixed-point x, y and per-frame step.
 * Same execution as monkey_swarm_child_sprite_init and the sibling child-sprite
 * constructors (only the field offsets and ids differ). */
void *arrow_high_light_child_sprite_init(void *child, s32 parentSprite, s32 *posX, s32 *posY) {
    M2C_UNK mem_fill_words(M2C_UNK, void *, M2C_UNK);
    s32 xValue;
    s32 yValue;

    M2C_FIELD(child, s32 *, 0) = 0;
    M2C_FIELD(child, s32 *, 4) = 0;
    mem_fill_words(0, child + ARROW_HIGH_LIGHT_CHILD_SPRITE, 60);
    M2C_FIELD(child, s32 *, 8) = parentSprite;
    M2C_FIELD(child, s8 *, ARROW_HIGH_LIGHT_CHILD_FADE) = 1;
    M2C_FIELD(child, s8 *, ARROW_HIGH_LIGHT_CHILD_UPDATE) = 0;
    M2C_FIELD(child, s8 *, ARROW_HIGH_LIGHT_CHILD_ALPHA) = 31;
    M2C_FIELD(child, s8 *, ARROW_HIGH_LIGHT_CHILD_FLAG) = 0;
    xValue = *posX;
    fx_copy(child + ARROW_HIGH_LIGHT_CHILD_X, &xValue);
    yValue = *posY;
    fx_copy(child + ARROW_HIGH_LIGHT_CHILD_Y, &yValue);
    M2C_FIELD(child, s32 *, ARROW_HIGH_LIGHT_CHILD_STEP) = ARROW_HIGH_LIGHT_CHILD_STEP_INIT;
    return child;
}

/* Cleanup callback (vtable slot 00) for a tagged 3-byte colour value: a
 * non-deleting destructor with no state of its own, so it does nothing.
 * Registered for every g_hp_color_ramp entry (and other color3 globals).
 * SAME EXECUTION: vector2u8_slot_00 and array_u32_slot_00 are also empty
 * no-op cleanup callbacks; vector3u8_slot_01 frees the block instead. */
void color3_noop_cleanup(void) {
}

/* Multiplies the Q12 value at value by a float factor: round the factor to Q12,
 * multiply with fx_mul12's bias and write the result through both pointers.
 * Same execution as fx_div_f32_in_place (which divides) and the float->Q12 rounding
 * prologue of fx_angle_add_deg / vec2_div_f32. */
void fx_mul_f32(s32 *result, s32 *value, f32 factor) {
    s64 prod;
    s32 inputFx;
    s32 factorFx;
    s32 scaled;
    f32 rounded;

    inputFx = *value;
    if (factor > 0.0f) {
        rounded = 0.5f + factor * FX_Q12_SCALE;
    } else {
        rounded = factor * FX_Q12_SCALE - 0.5f;
    }
    factorFx = (s32)rounded;
    prod = (s64)inputFx * factorFx + FX_Q12_ROUND_BIAS;
    scaled = (s32)(prod >> FX_Q12_SHIFT);
    *value = scaled;
    *result = scaled;
}

/* Initializes dst as a fresh FxVec2, then stores the component-wise Q12 sum of
 * a and b into it (x at +4, y at +8). Same execution as vec2_sub, which
 * subtracts instead; only the fx_add/fx_sub helper differs. */
void vec2_add(void *dst, void *a, void *b) {
    s32 sumX;
    s32 sumY;

    fx_vec_init();
    ((void (*)(s32 *, void *, void *))fx_add)(&sumX, (u8 *)a + FX_VEC_X, (u8 *)b + FX_VEC_X);
    fx_copy((u8 *)dst + FX_VEC_X, &sumX);
    ((void (*)(s32 *, void *, void *))fx_add)(&sumY, (u8 *)a + FX_VEC_Y, (u8 *)b + FX_VEC_Y);
    fx_copy((u8 *)dst + FX_VEC_Y, &sumY);
}

/* Same execution as the original; independent address calculations are reordered. */
void arrow_volley_effect_slot_05(void *arg0) {
    extern M2C_UNK g_game_state_root;
    extern M2C_UNK g_sprite_upload_buffer;
    M2C_UNK point2d_init(void *);
    s32 is_world_point_visible(void *, void *);
    s32 is_sprite_palette_ready(void *, void *);
    void palette_ref_init(M2C_UNK, s32);
    void palette_ref_drop(void *);
    void gfx_set_sprite_upload_params(void *, void *, s32);
    void gx_emit_flags_set(s32);
    void sprite_configure_render();
    M2C_UNK init_byte_board_pos(M2C_UNK, M2C_UNK, M2C_UNK);
    void sprite_set_size_from_byte_pos(void *, void *);
    void sprite_submit_state_single(void *);

    u8 sp10[12];
    s16 sp8[4];
    u8 sp0[8];
    void *r5;
    void *r6;
    u32 r7, r8;
    void *r9, *r10;
    void *paletteState;
    void *textureAtlas;
    s32 x, y;
    void **list;

    point2d_init(sp8);
    if (!is_world_point_visible((u8 *)arg0 + 92, sp8))
        return;
    r5 = *(void **)((u8 *)(*(void **)&g_game_state_root) + 192);
    if (!is_sprite_palette_ready(arg0, r5))
        return;
    palette_ref_init((M2C_UNK)sp10, (s32)r5);
    paletteState = *(void **)(sp10 + 8);
    textureAtlas = *(void **)((u8 *)paletteState + 56);
    palette_ref_drop(sp10);
    gfx_set_sprite_upload_params(&g_sprite_upload_buffer, (u8 *)r5 + 16, (s32)textureAtlas);
    *(volatile u32 *)GX_FIFO_440 = 1;
    *(volatile u32 *)GX_FIFO_444 = 0;
    gx_emit_flags_set(15);
    *(volatile u32 *)GX_FIFO_454 = 0;
    x = sp8[2];
    y = sp8[3];
    *(volatile u32 *)GX_FIFO_470 = x << 12;
    *(volatile u32 *)GX_FIFO_470 = y << 12;
    *(volatile u32 *)GX_FIFO_470 = 0;
    r6 = *(void **)((u8 *)arg0 + 68);
    if (r6 != NULL) {
        do {
            if (*((u8 *)r6 + 72) && (list = *(void ***)((u8 *)r6 + 8)) != NULL && (r10 = list[*((u8 *)r6 + 75)]) != NULL) {
                sprite_configure_render((u8 *)r6 + 12, r10, 0);
                r9 = *(void **)r10;
                r8 = *(u16 *)((u8 *)r9 + 4);
                r7 = *(u16 *)((u8 *)r9 + 6);
                init_byte_board_pos((M2C_UNK)sp0, r8 & 255, r7 & 255);
                sprite_set_size_from_byte_pos((u8 *)r6 + 12, sp0);
                if (r8 > 8)
                    r8 = (u16)(r8 - 1);
                if (r7 > 8)
                    r7 = (u16)(r7 - 1);
                *(s32 *)((u8 *)r6 + 40) = (s32) * (s16 *)((u8 *)r9 + 0) << 12;
                *(s32 *)((u8 *)r6 + 44) = (s32) * (s16 *)((u8 *)r9 + 2) << 12;
                *(s32 *)((u8 *)r6 + 48) = ((s32) * (s16 *)((u8 *)r9 + 0) + r8) << 12;
                *(s32 *)((u8 *)r6 + 52) = ((s32) * (s16 *)((u8 *)r9 + 2) + r7) << 12;
                *(u16 *)((u8 *)r6 + 36) = *(u8 *)((u8 *)r10 + 15);
                *(volatile u32 *)GX_FIFO_444 = 0;
                sprite_submit_state_single((u8 *)r6 + 12);
                *(volatile u32 *)GX_FIFO_448 = 1;
            }
            r6 = *(void **)r6;
        } while (r6 != NULL);
    }
    *(volatile u32 *)GX_FIFO_448 = 1;
}
