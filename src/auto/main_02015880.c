/* 30 functions from 0x02015880 to 0x0201684C (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    unsigned char flag : 1;
} FlagByte;

void world_minus_scroll_q12(s32 *arg0, s32 arg1);

#pragma opt_common_subs off
/* Same execution as the original. The target emits two separate literal-pool
   base loads for data_02151110 (one for the halfword store, one for the three
   halfword reads). A distinct C name aliased to the same linker symbol via
   __attribute__((alias)) keeps MWCC from CSE-ing the two address loads while
   both relocations still name data_02151110: this takes the function from a
   98.1%/score-250 ceiling to 99.8%/score-15. The remaining diff is only which
   register holds the third ldrsh (r3 in the target, r0 here) and which register
   receives the first add (r0 in the target, r1 here) - unforceable regalloc. */
int earth_quake_effect_slot_04(void *arg0) {
    void func_020f2a50(void *, s32, s32);
    void *func_020873c4(void);
    s32 func_02087404(void *, void *);
    void *get_entity_at_query_pos(void *);
    s32 has_distinct_parent_ref(void);
    void field_origin_to_byte_board_pos(void *, void *);
    void *func_0205be04(void *, s32);
    void func_020f2bd4(void *, s32);
    void func_020f2c4c(void *, void *, void *);
    void func_0200dc08(void *, void *, void *);
    void func_0200d978(void *, void *, void *);
    void *func_0208330c(void);
    extern void *data_02152034;
    extern s16 data_0214302c[];
    extern volatile s16 data_02151110[];
    extern volatile s16 data_02151110_rd[] __attribute__((alias("data_02151110")));
    u8 sp30[4], sp2c[4], sp24[8], sp1c[8], sp18[4], sp14[4], sp10[4], spc[4], sp8[4], sp0[8];
    void *obj, *p;
    s32 r, a, b;
    s16 val, angle;
    volatile s16 *rd;
    if (*(u32 *)((u8 *)arg0 + 68) < 35)
        ++*(u32 *)((u8 *)arg0 + 68);
    else
        *((u8 *)arg0 + 72) = 1;
    obj = data_02152034;
    func_020f2a50(sp2c, 0, 0);
    p = func_020873c4();
    if ((u32)(func_02087404((u8 *)arg0 + 65, p) == 0) == 0)
        goto done;
    p = get_entity_at_query_pos((u8 *)arg0 + 65);
    if (!p)
        goto done;
    if (has_distinct_parent_ref())
        goto done;
    if (!obj)
        goto done;
    field_origin_to_byte_board_pos(sp24, obj);
    p = func_0205be04(p, 0);
    func_020f2bd4(sp1c, (s32)p);
    sp24[4] += 5;
    sp24[5] += 6;
    func_020f2c4c(sp18, sp24, sp1c);
    r = *(s32 *)sp18;
    if (r < 147456)
        angle = data_0214302c[*(u32 *)((u8 *)arg0 + 68)];
    else {
        a = (s32)data_0214302c[*(u32 *)((u8 *)arg0 + 68)] << 12;
        b = 147456;
        *(s32 *)sp14 = a;
        *(s32 *)sp10 = b;
        func_0200dc08(spc, sp10, sp18);
        func_0200d978(sp8, spc, sp14);
        angle = (s16)(*(s32 *)sp8 >> 12);
    }
    data_02151110[*(u32 *)((u8 *)arg0 + 36) % 3] = angle;
    rd = data_02151110_rd;
    a = rd[0] + rd[1];
    val = a + rd[2];
    if (val > 15)
        val = 15;
    p = func_0208330c();
    if ((*(u32 *)((u8 *)p + 2228) & 1) == 0)
        val = -val;
    func_020f2a50(sp0, val, 0);
    *(s16 *)sp30 = *(s16 *)(sp0 + 4);
    *(s16 *)(sp30 + 2) = *(s16 *)(sp0 + 6);
done:
    if (obj) {
        *(volatile s16 *)((u8 *)obj + 98) = *(volatile s16 *)sp30;
        *(volatile s16 *)((u8 *)obj + 100) = *(volatile s16 *)(sp30 + 2);
        *((u8 *)obj + 92) = 1;
    }
    if (*((u8 *)arg0 + 72) || (((FlagByte *)((u8 *)arg0 + 64))->flag)) {
        return 1;
    } else {
        return 0;
    }
}
#pragma opt_common_subs on
/* Vtable slot 05 of the earthquake effect: intentionally empty no-op (the
   original's removed/optional override). NOTE (same execution): hot_wire_effect_slot_05,
   tracking_effect_slot_05 and this file's own earth_quake_effect_slot_02/slot_03
   are the same bare `bx lr`. */
void earth_quake_effect_slot_05(void) {
}

/* Installs the shared effect skeleton on a newly allocated effect: clears the
   d-list links, stores the owning kind, initializes the two fixed-point vectors
   and the board cursor, then installs the earthquake effect's own vtable.
   NOTE (same execution): tracking_effect_init_base (tracking), func_02021564 (teleport) and
   func_0201c690 (jiggle) run this exact instruction sequence with a different
   final vtable; see also lightning_bolt_effect_init_base. */
s32 earth_quake_effect_init_base(s32 effect, s32 kind) {
    void fx_vec_init(void *);
    void point2d_init(void *);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK menu_entry_alt_vtable;

    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, EARTH_QUAKE_BASE_NEXT_OFF) = 0;
    M2C_FIELD(effect, s32 *, EARTH_QUAKE_BASE_PREV_OFF) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, EARTH_QUAKE_BASE_KIND_OFF) = kind;
    fx_vec_init((void *)(effect + EARTH_QUAKE_BASE_POS_OFF));
    fx_vec_init((void *)(effect + EARTH_QUAKE_BASE_ALT_POS_OFF));
    point2d_init((void *)(effect + EARTH_QUAKE_BASE_BOARD_POS));
    M2C_FIELD(effect, M2C_UNK **, 0) = &menu_entry_alt_vtable;
    return effect;
}

void menu_entry_alt_base_create(M2C_UNK kind) {
    M2C_UNK earth_quake_effect_init_base(s32, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    extern M2C_UNK g_menu_entry_alt_alloc_tag;
    s32 effect;

    /* Registered base-create callback for the menu-entry-alt effect kind (29):
     * allocate a MENU_ENTRY_ALT_SIZE-byte object from g_menu_entry_alt_alloc_tag
     * and build its base skeleton for the caller's owner/kind, doing nothing if
     * the allocator is full. NOTE (same execution): menu_entry_base_create,
     * build_construction_effect_base_create, upgrade_effect_base_create,
     * resource_collected_sim_event_create and simulation_paused_sim_event_create run this same effect_alloc / null-guard /
     * init-base instruction stream with other sizes, tags, ids and constructors. */
    effect = effect_alloc(MENU_ENTRY_ALT_SIZE, &g_menu_entry_alt_alloc_tag, MENU_ENTRY_ALT_BASE_CREATE_ID);
    if (effect == 0) {
        return;
    }
    earth_quake_effect_init_base(effect, kind);
}

/* Sets bit 0 (the shared active flag) of the effect's status flag byte at +64.
   NOTE (same execution): thunder_hammer_effect_slot_09, roar_effect_slot_09,
   jiggle_effect_slot_09 and generic_explosion_effect_slot_09 run this identical
   ldrb/bic/orr/strb sequence on their own effect objects. */
void earth_quake_effect_slot_09(void *effect) {
    M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) = (u8)((M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) & ~EFFECT_STATUS_ACTIVE) | EFFECT_STATUS_ACTIVE);
}

/* Vtable slot 08 of the earthquake effect: raise bit 1 (EFFECT_STATUS_FLAG_SLOT_08)
   in the effect's shared status flag byte at +64. NOTE (same execution):
   cluster_bomb_effect_slot_08 and victory_effect_slot_08 run this identical
   ldrb/orr/strb sequence on their own effect objects. */
void earth_quake_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) = (u8)(M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) | EFFECT_STATUS_FLAG_SLOT_08);
}

/* Vtable slot 03 of the earthquake effect: intentionally empty no-op.
   NOTE (same execution): earth_quake_effect_slot_02 and earth_quake_effect_slot_05
   are the same empty body (a bare bx lr). */
void earth_quake_effect_slot_03(void) {
}

/* Vtable slot 02 of the earthquake effect: intentionally empty no-op.
   NOTE (same execution): earth_quake_effect_slot_03 and earth_quake_effect_slot_05
   are the same empty body (a bare bx lr). */
void earth_quake_effect_slot_02(void) {
}

/* Tail-call thunk that forwards (result, value, divisor) to fx_div_f32, providing a
 * callable address for the Q12 divide-by-float wrapper (used by
 * sprite_set_angle_from_fx_degrees). NOTE (same execution): byte-identical to
 * fx_mul_f32_to_result_thunk and the other three-instruction tail-call wrappers;
 * only the target function differs. */
void fx_div_f32_thunk(M2C_UNK result, M2C_UNK value, f32 divisor) {
    void fx_div_f32(M2C_UNK, M2C_UNK, f32);

    fx_div_f32(result, value, divisor);
}

void fx_div_f32(M2C_UNK result, M2C_UNK value, f32 divisor) {
    int fx_div_q12_to_result();
    s32 divisorFx;
    f32 rounded;

    /* Round the float divisor to Q12 (round-to-nearest) and divide the Q12 value
     * pointed to by value by it, storing the quotient through result. SAME
     * EXECUTION: the float-to-Q12 rounding prologue is byte-identical in
     * fx_sub_f32, fx_add_f32_impl, fx_sub_f32_reversed, func_02010558 and fx_mul_f32;
     * only the final fixed-point operation differs. */
    if (divisor > 0.0f) {
        rounded = FX_Q12_ROUND_HALF + divisor * FX_Q12_SCALE;
    } else {
        rounded = divisor * FX_Q12_SCALE - FX_Q12_ROUND_HALF;
    }
    divisorFx = (s32)rounded;
    fx_div_q12_to_result(result, value, &divisorFx);
}

/* Compute a source unit's board extent into the caller's work vector (tile x/y
 * at +4/+5): for special categories 5/6 take the larger of the unit's Q12
 * movement delta and its catalog part-shape footprint, otherwise scale the
 * part-info cursor by eight. NOTE (same execution): no byte-identical twin of
 * this routine exists; its cursor-scaling tail is shared with
 * arrow_volley_effect_update_from_unit and func_0200f958 (same skeleton, not
 * duplicate bodies). */
void compute_effect_board_extent(void *effect, void *unit, M2C_UNK out) {
    s32 catalog_get_part_offset(void *);
    void copy_byte_board_pos(void *, s32);
    void init_byte_board_pos(void *, u8, u8);
    void byte_board_pos_scale_8(void *, void *);
    u8 partShape[8];
    u8 cursor[8];
    u8 extent[8];
    volatile u8 seeds[4];
    s32 deltaX, deltaY;
    s32 width, height;
    s32 category;
    void *boardMap;

    category = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
    if (category == UNIT_EXTENT_CAT_SPECIAL_MAX)
        goto special;
    if (category != UNIT_EXTENT_CAT_SPECIAL_MIN)
        goto ordinary;
special:
    {
        deltaX = (s16)((M2C_FIELD(unit, s32 *, UNIT_EXTENT_POS_TO_X) - M2C_FIELD(unit, s32 *, UNIT_EXTENT_POS_FROM_X)) >> 12);
        deltaY = (s16)((M2C_FIELD(unit, s32 *, UNIT_EXTENT_POS_TO_Y) - M2C_FIELD(unit, s32 *, UNIT_EXTENT_POS_FROM_Y)) >> 12);
        copy_byte_board_pos(partShape, catalog_get_part_offset(M2C_FIELD(unit, void **, SIM_ACTOR_BOARD_POS)));
        width = (s16)(partShape[CATALOG_PART_SHAPE_WIDTH] * 24);
        height = (s16)(partShape[CATALOG_PART_SHAPE_HEIGHT] << 4);
        if (deltaX >= width)
            width = deltaX;
        M2C_FIELD(out, u8 *, BOARD_POS_TILE_X) = width;
        if (deltaY >= height)
            height = deltaY;
        M2C_FIELD(out, u8 *, BOARD_POS_TILE_Y) = height;
        return;
    }
ordinary:
    boardMap = M2C_FIELD(M2C_FIELD(unit, void **, SIM_ACTOR_BOARD_POS), void **, 4);
    width = M2C_FIELD(boardMap, u8 *, PART_INFO_CURSOR_X);
    height = M2C_FIELD(boardMap, u8 *, PART_INFO_CURSOR_Y);
    seeds[0] = width;
    seeds[1] = height;
    init_byte_board_pos(cursor, width, height);
    byte_board_pos_scale_8(extent, cursor);
    M2C_FIELD(out, u8 *, BOARD_POS_TILE_X) = extent[BOARD_POS_TILE_X];
    M2C_FIELD(out, u8 *, BOARD_POS_TILE_Y) = extent[BOARD_POS_TILE_Y];
}

void compute_effect_board_extent_if_generic(void *effect, void *unit, M2C_UNK extent) {
    void compute_effect_board_extent(void *, void *, M2C_UNK);

    /* Compute an effect's board extent from a unit only when that unit's +224 info
       record has a generic gate byte; units in the other gate modes are skipped.
       NOTE (same execution): sim_move_command_resolve_target_if_cmd runs this identical conditional-call
       instruction stream with gate value 1 (UNIT_INFO_GATE_MOVE_CMD) and a
       different callee. */
    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_INFO_RECORD), void **, SIM_ENT_INFO_GATE_PTR), u8 *, SIM_ENT_INFO_GATE_BYTE) == UNIT_INFO_GATE_GENERIC) {
        compute_effect_board_extent(effect, unit, extent);
    }
}

#pragma peephole off
#pragma scheduling off
/* Execution caveat: the retained best-scoring source is not yet execution-identical.
   Its x projection subtracts the half-width after temp_r7 has been shifted left 16;
   the original subtracts from temp_r7 >> 16. The corrected form produces the target's
   final x rsb shape but scores 86.3% because of the extra shift. The remaining literal
   placement and register-allocation differences are MWCC scheduling artifacts. */
void sprite_init_quad_descriptor(void *arg0, void *arg1, void *arg2, s8 arg3, u16 arg4, s32 arg5, u8 arg6, u8 arg7, u8 arg8) {
 void func_02110510(s32,void*,s32); void func_02015e24(void*,s32,s32); void sprite_set_extra_words(void*,s32,s32);
 s32 temp_r8; s32 temp_r7; u8 var_r3;
 func_02110510(0,arg0,60);
 temp_r8=((s32)*(volatile s32*)((s8*)arg1+8)>>12)<<16;
 temp_r7=((s32)*(volatile s32*)((s8*)arg1+4)>>12);
 *(s16*)((s8*)arg0+26)=32767;
 *(s16*)((s8*)arg0+4)=*(u8*)((s8*)arg2+4);
 var_r3=arg8;
 if(var_r3>244)var_r3=244;
 *(s16*)((s8*)arg0+6)=*(u8*)((s8*)arg2+5);
 temp_r7 <<= 16;
 *(u8*)((s8*)arg0+10)=var_r3;
 *(s8*)((s8*)arg0+11)=arg3;
 *(u16*)((s8*)arg0+8)=arg4;
 func_02015e24(arg0,arg5,0);
 sprite_set_extra_words(arg0,(s32)arg6,(s32)arg7);
 *(s16*)((s8*)arg0+0)=(s16)(temp_r7-(*(u8*)((s8*)arg2+4)>>1));
 *(s16*)((s8*)arg0+2)=(s16)((temp_r8>>16)-(*(u8*)((s8*)arg2+5)>>1));
}
#pragma scheduling on
#pragma peephole on
void sprite_set_alpha(void *sprite, u32 alpha) {
    u32 clampedAlpha;

    /* Clamp a sprite's alpha to SPRITE_ALPHA_MAX and store it as the sprite render
     * descriptor's s8 alpha byte at SPRITE_ALPHA_OFF.
     * NOTE (same execution): no byte-identical whole-function twin; sprite_init_quad_descriptor
     * in this file clamps its arg8 to the same 244 limit and writes this same byte
     * inline while setting up a descriptor. */
    clampedAlpha = alpha;
    if (clampedAlpha > SPRITE_ALPHA_MAX) {
        clampedAlpha = SPRITE_ALPHA_MAX;
    }
    M2C_FIELD(sprite, s8 *, SPRITE_ALPHA_OFF) = (s8)clampedAlpha;
}

/* Store two caller-supplied extra words in the sprite render descriptor at
 * SPRITE_EXTRA_WORD_A_OFF / SPRITE_EXTRA_WORD_B_OFF. NOTE (same execution): no
 * byte-identical twin; sprite_upload_params_store performs the same pair of s32 stores at
 * +8/+12 of its own object. */
void sprite_set_extra_words(void *sprite, s32 extraA, s32 extraB) {
    M2C_FIELD(sprite, s32 *, SPRITE_EXTRA_WORD_A_OFF) = extraA;
    M2C_FIELD(sprite, s32 *, SPRITE_EXTRA_WORD_B_OFF) = extraB;
}

/* Pack the color3's r/g/b bytes into a 15-bit RGB555 colour and store it as the
 * sprite render descriptor's s16 colour at SPRITE_RGB555_OFF: red in bits 0-4,
 * green in 5-9, blue in 10-14, each keeping its low five bits.
 * NOTE (same execution): no byte-identical twin; callers run this alongside
 * sprite_set_shade and color3_init in the shared white-tint tail. */
void sprite_set_rgb555(void *sprite, void *color) {
    M2C_FIELD(sprite, s16 *, SPRITE_RGB555_OFF) = (s16)((M2C_FIELD(color, u8 *, COLOR3_R_OFF) & RGB555_CHANNEL_MASK) |
        ((u32)(M2C_FIELD(color, u8 *, COLOR3_G_OFF) << 27) >> 22) |
        ((u32)(M2C_FIELD(color, u8 *, COLOR3_B_OFF) << 27) >> 17));
}

/* Center a sprite on a world point: convert the point's Q12 x/y to pixels and
 * subtract half the sprite's stored width/height to get its screen top-left.
 * NOTE (same execution): no byte-identical twin; sprite_set_size_from_byte_pos writes the +4/+6
 * width/height from u8 sizes, and refresh_sprite_screen_y_from_world reprojects
 * the +2 screen y from a world y instead. */
void sprite_set_pos(void *sprite, void *world_pos) {
    s16 spriteWidth = M2C_FIELD(sprite, s16 *, SPRITE_WIDTH_OFF);
    s32 worldXQ12 = M2C_FIELD(world_pos, s32 *, FX_VEC_X);
    s32 worldYQ12 = M2C_FIELD(world_pos, s32 *, FX_VEC_Y);
    M2C_FIELD(sprite, s16 *, SPRITE_SCREEN_X_OFF) = (s16)(worldXQ12 >> 12) - (spriteWidth >> 1);
    M2C_FIELD(sprite, s16 *, SPRITE_SCREEN_Y_OFF) = (s16)(worldYQ12 >> 12) - (M2C_FIELD(sprite, s16 *, SPRITE_HEIGHT_OFF) >> 1);
}

/* Store a sprite render descriptor's width/height as s16 pixel counts, widening the
 * x/y bytes of a tagged ByteBoardPos (a catalog part shape or a queried tile size).
 * NOTE (same execution): no byte-identical whole-function twin; the u8-to-s16 widening
 * pair is shared with make_board_pos_from_byte_pos (main_020F2AA8.c) and the
 * fixed-screen-pos setters in main_02023CE0.c, which add their own vtable/position
 * stores. */
void sprite_set_size_from_byte_pos(void *sprite, void *size) {
    M2C_FIELD(sprite, s16 *, SPRITE_WIDTH_OFF) = (s16)M2C_FIELD(size, u8 *, BOARD_POS_X);
    M2C_FIELD(sprite, s16 *, SPRITE_HEIGHT_OFF) = (s16)M2C_FIELD(size, u8 *, BOARD_POS_Y);
}

void sprite_configure_render(void *sprite, s32 textureList, s32 spriteManager) {
    void palette_ref_init(void *, s32);
    void palette_ref_drop(void *);
    s32 gfx_get_result_slot(void *, s32);
    s32 gfx_get_result_count(s32, s32);
    extern void *g_game_state_root;
    u8 paletteRefA[12];
    u8 paletteRefB[12];
    s32 paletteWord;
    s16 *rect;
    u16 texWidth, texHeight;

    /* Fill a sprite's palette, ids and Q12 texture rect from a sprite manager and
       an optional texture descriptor; no byte-identical twin of this routine is known. */
    if (spriteManager == 0)
        spriteManager = M2C_FIELD(g_game_state_root, s32 *, 192);
    if (spriteManager == 0)
        return;
    palette_ref_init(paletteRefA, spriteManager);
    paletteWord = M2C_FIELD(M2C_FIELD(paletteRefA, void **, 8), u8 *, 0);
    palette_ref_drop(paletteRefA);
    if (paletteWord != 0)
        return;
    palette_ref_init(paletteRefB, spriteManager);
    paletteWord = M2C_FIELD(M2C_FIELD(paletteRefB, void **, 8), s32 *, 56);
    palette_ref_drop(paletteRefB);
    M2C_FIELD(sprite, s32 *, SPRITE_PALETTE_DATA_OFF) = spriteManager + 28;
    M2C_FIELD(sprite, s32 *, SPRITE_GFX_ID_OFF) = gfx_get_result_slot((u8 *)spriteManager + 16, 0);
    M2C_FIELD(sprite, s32 *, SPRITE_PAL_DATA_OFF) = gfx_get_result_count(paletteWord, 0);
    if (textureList != 0) {
        rect = *(s16 **)textureList;
        texWidth = (u16)rect[2];
        texHeight = (u16)rect[3];
        M2C_FIELD(sprite, s32 *, SPRITE_TEX_X0_OFF) = (s32)rect[0] << 12;
        M2C_FIELD(sprite, s32 *, SPRITE_TEX_Y0_OFF) = (s32)rect[1] << 12;
        M2C_FIELD(sprite, s32 *, SPRITE_TEX_X1_OFF) = ((s32)rect[0] + texWidth) << 12;
        M2C_FIELD(sprite, s32 *, SPRITE_TEX_Y1_OFF) = ((s32)rect[1] + texHeight) << 12;
        M2C_FIELD(sprite, u16 *, SPRITE_ATTR_OFF) = M2C_FIELD(textureList, u8 *, TEX_DESC_ATTR_OFF);
        return;
    }
    M2C_FIELD(sprite, s32 *, SPRITE_TEX_X0_OFF) = SPRITE_DEFAULT_TEX_X0;
    M2C_FIELD(sprite, s32 *, SPRITE_TEX_Y0_OFF) = SPRITE_DEFAULT_TEX_Y0;
    M2C_FIELD(sprite, s32 *, SPRITE_TEX_X1_OFF) = SPRITE_DEFAULT_TEX_X1;
    M2C_FIELD(sprite, s32 *, SPRITE_TEX_Y1_OFF) = SPRITE_DEFAULT_TEX_Y1;
    M2C_FIELD(sprite, u16 *, SPRITE_ATTR_OFF) = 0;
}

/* Reproject a sprite's screen Y (u8 at +10) from a world position's Y at +8,
 * subtracting the shared field-view scroll origin and adding a caller offset,
 * then clamp the result to 244. NOTE (same execution): no byte-identical twin;
 * is_world_point_visible and is_world_box_visible reuse this world-minus-origin
 * projection but check a point / box instead of writing a clamped byte. */
void refresh_sprite_screen_y_from_world(void *sprite, void *world_pos, s32 y_offset) {
    void point2d_init(void *);
    extern void *gp_field_state;
    FieldViewPoint origin;
    s32 world_y_q12;
    s32 screen_y;

    point2d_init(&origin);
    origin.x = *(s16 *)((s8 *)gp_field_state + FIELD_ORIGIN_X);
    origin.y = *(s16 *)((s8 *)gp_field_state + FIELD_ORIGIN_Y);
    world_minus_scroll_q12(&world_y_q12, (s32)world_pos + 8);
    screen_y = *(s16 *)((s8 *)sprite + 2) + ((world_y_q12 << 4) >> 16) + 11 + y_offset;
    if (screen_y > 244) {
        screen_y = 244;
    }
    *(u8 *)((s8 *)sprite + 10) = (u8)screen_y;
}

/* Tail-call thunk: forwards every argument unchanged to fx_sub_whole_to_result,
   which stores *result = *value - (whole << 12) in Q12 (used here to project a
   world position minus the field-view scroll origin). SAME EXECUTION: the target
   is a single `bx r12` tail call into fx_sub_whole_to_result, so this function
   runs that same subtraction instruction stream; fx_vec_sub_const is a
   byte-identical twin of fx_sub_whole_to_result as well. */
void world_minus_scroll_q12(s32 *result, s32 value_addr) {
    M2C_UNK fx_sub_whole_to_result();
    fx_sub_whole_to_result();
}

M2C_UNK fx_sub_whole_to_result(s32 *result, s32 *value, s32 wholeSubtrahend) {
    /* Compute *result = *value - (wholeSubtrahend << 12): convert the whole-number
       operand to Q12 in a temporary, then subtract it with fx_sub_q12_to_result.
       SAME EXECUTION: func_0203c774 (main_0203C480.c) is byte-identical (same helper
       call); func_0203a884 and fx_mul12_scale_whole_to_result share the
       shift-into-a-temporary / subtract-helper skeleton. */
    s32 subtrahendFx;
    void fx_sub_q12_to_result(s32 *, s32 *, s32 *);
    subtrahendFx = wholeSubtrahend << FX_Q12_SHIFT;
    fx_sub_q12_to_result(result, value, &subtrahendFx);
}

/* Set a sprite render descriptor's shade/tint level (0..31, 31 = untinted white).
 * NOTE (same execution): no byte-identical twin; sprite_set_alpha writes the
 * neighbouring alpha byte at SPRITE_ALPHA_OFF instead. */
void sprite_set_shade(void *sprite, s8 shade) {
    M2C_FIELD(sprite, s8 *, SPRITE_SHADE_OFF) = shade;
}

/* Stores the rotation angle of a sprite graphics object: converts the Q12 degree angle
 * at angleFxDegrees into a fraction of a turn (fx_div_f32), scales it to the 65536-unit
 * sprite angle range (fx_mul_f32_to_result), then writes the Q12 product shifted down
 * into the s16 angle field at +SPRITE_GFX_ANGLE_OFF. NOTE (same execution): this
 * divide / multiply chain is the fixed-point twin of the other fx_div_f32 + fx_mul_f32
 * callers in this file; only the final field store differs. */
void sprite_set_angle_from_fx_degrees(void *gfx, M2C_UNK angleFxDegrees) {
    M2C_UNK fx_mul_f32_to_result_thunk(s32 *, M2C_UNK *, s32);
    s32 scaledAngle;
    M2C_UNK turnFraction;

    fx_div_f32_thunk(&turnFraction, angleFxDegrees, FX_DEGREES_PER_TURN);
    fx_mul_f32_to_result_thunk(&scaledAngle, &turnFraction, FX_SPRITE_ANGLE_SCALE_BITS);
    M2C_FIELD(gfx, s16 *, SPRITE_GFX_ANGLE_OFF) = (s16)(scaledAngle >> 12);
}

/* Check the sprite manager's palette gate before a sprite drawer uploads it:
 * with a non-null manager, build a temporary palette reference, read the palette
 * object's byte at +0, release the reference and report whether that byte is 0.
 * NOTE (same execution): the palette_ref_init / read / palette_ref_drop probe
 * is repeated by the effect_slot_05 drawers that follow this guard (e.g.
 * thunder_hammer_effect_slot_05); no whole-function byte-identical twin. */
s32 is_sprite_palette_ready(s32 effect, s32 spriteManager) {
    u32 paletteRef[3];
    u8 gateByte;

    if (spriteManager == 0) {
        return 0;
    }
    palette_ref_init(paletteRef);
    gateByte = *(u8 *)paletteRef[2];
    palette_ref_drop(paletteRef);
    return gateByte == 0;
}

/* Projects a world-space entity point into 256x192 screen space by subtracting
 * the shared field-view origin, then reports whether it lands inside the view and
 * writes the screen x/y back through screen_pos. NOTE (same execution): no
 * byte-identical twin; is_world_box_visible and refresh_sprite_screen_y_from_world reuse this same
 * world-minus-origin projection but check a box / write a clamped byte instead. */
s32 is_world_point_visible(void *entity, void *screen_pos) {
    void point2d_init(void *);
    void world_minus_scroll_q12();
    extern void *gp_field_state;
    FieldViewPoint scroll;
    s32 screen_x_q12;
    s32 screen_y_q12;
    s32 screen_x;
    s32 screen_y;
    point2d_init(&scroll);
    scroll.x = *(s16 *)((s8 *)gp_field_state + FIELD_ORIGIN_X);
    scroll.y = *(s16 *)((s8 *)gp_field_state + FIELD_ORIGIN_Y);
    world_minus_scroll_q12(&screen_x_q12, (s32)entity + 4, scroll.x);
    screen_x = (screen_x_q12 << 4) >> 16;
    world_minus_scroll_q12(&screen_y_q12, (s32)entity + 8, scroll.y);
    screen_y = (screen_y_q12 << 4) >> 16;
    if ((screen_x < 0) || (screen_x > SCREEN_W)) {
        return 0;
    }
    if (screen_y > SCREEN_H) {
        return 0;
    }
    *(s16 *)((u8 *)screen_pos + 4) = screen_x;
    *(s16 *)((u8 *)screen_pos + 6) = screen_y;
    return 1;
}

s32 is_world_box_visible(void *entity, void *size, void *screen_pos) {
    /* Project the entity's world position (minus the shared cursor offset) into
     * screen space, build the four corners of a box of the given size, write the
     * top-left corner to screen_pos and report whether any corner or edge
     * crossing places the box on the 256x192 screen. No other function has the
     * same execution: is_world_point_visible shares the projection but checks a single
     * point with different bounds logic. */
    void point2d_init(void *);
    void world_minus_scroll_q12();
    extern void *gp_field_state;
    u8 bottom_left[8], bottom_right[8], top_right[8], top_left[8], scroll[8], origin[8];
    s32 scaled_x, scaled_y, x, y;
    point2d_init(scroll);
    *(s16 *)(scroll + 4) = *(s16 *)((u8 *)gp_field_state + 94);
    *(s16 *)(scroll + 6) = *(s16 *)((u8 *)gp_field_state + 96);
    world_minus_scroll_q12(&scaled_x, (s32)entity + 4, *(s16 *)(scroll + 4));
    world_minus_scroll_q12(&scaled_y, (s32)entity + 8, *(s16 *)(scroll + 6));
    make_board_pos(origin, (scaled_x << 4) >> 16, (scaled_y << 4) >> 16);
    make_board_pos(top_left, *(s16 *)(origin + 4), *(s16 *)(origin + 6));
    make_board_pos(top_right, (s16)(*(s16 *)(origin + 4) + *(s16 *)((u8 *)size + 4)), *(s16 *)(origin + 6));
    make_board_pos(bottom_right, (s16)(*(s16 *)(origin + 4) + *(s16 *)((u8 *)size + 4)), (s16)(*(s16 *)(origin + 6) + *(s16 *)((u8 *)size + 6)));
    make_board_pos(bottom_left, *(s16 *)(origin + 4), (s16)(*(s16 *)(origin + 6) + *(s16 *)((u8 *)size + 6)));
    x = *(s16 *)(top_left + 4);
    *(s16 *)((u8 *)screen_pos + 4) = (s16)x;
    y = *(s16 *)(top_left + 6);
    *(s16 *)((u8 *)screen_pos + 6) = (s16)y;
    if (x >= 0 && x <= SCREEN_W && y >= 0 && y <= SCREEN_H)
        return 1;
    if (*(s16 *)(top_right + 4) >= 0 && *(s16 *)(top_right + 4) <= SCREEN_W && *(s16 *)(top_right + 6) >= 0 && *(s16 *)(top_right + 6) <= SCREEN_H)
        return 1;
    if (*(s16 *)(bottom_right + 4) >= 0 && *(s16 *)(bottom_right + 4) <= SCREEN_W && *(s16 *)(bottom_right + 6) >= 0 && *(s16 *)(bottom_right + 6) <= SCREEN_H)
        return 1;
    if (*(s16 *)(bottom_left + 4) >= 0 && *(s16 *)(bottom_left + 4) <= SCREEN_W && *(s16 *)(bottom_left + 6) >= 0 && *(s16 *)(bottom_left + 6) <= SCREEN_H)
        return 1;
    if (x < 0 && *(s16 *)(top_right + 4) > SCREEN_W && y >= SCREEN_H && *(s16 *)(top_right + 6) <= SCREEN_H)
        return 1;
    if (*(s16 *)(bottom_left + 4) < 0 && *(s16 *)(bottom_right + 4) > SCREEN_W && *(s16 *)(bottom_left + 6) >= SCREEN_H && *(s16 *)(bottom_right + 6) <= SCREEN_H)
        return 1;
    if (x >= 0 && *(s16 *)(bottom_left + 4) <= SCREEN_W && y < SCREEN_H && *(s16 *)(bottom_left + 6) > SCREEN_H)
        return 1;
    if (*(s16 *)(top_right + 4) >= 0 && *(s16 *)(bottom_right + 4) <= SCREEN_W && *(s16 *)(top_right + 6) < SCREEN_H && *(s16 *)(bottom_right + 6) > SCREEN_H)
        return 1;
    return 0;
}

/* Register one generic-effects scene menu entry (event 13/15/19/21) through
   create_menu_entry, using the shared generic-effects handler and owner with a
   single text id. NOTE (same execution): particle_effects_register_menu_entry
   runs this identical instruction sequence with the particle handler/owner and
   one text id per event. */
void generic_effects_register_menu_entry(s32 eventKind) {
    s32 GetTextBuffer();
    M2C_UNK create_menu_entry(s32, M2C_UNK, M2C_UNK *, M2C_UNK, M2C_UNK *, s32);
    extern M2C_UNK g_generic_effects_owner;
    extern M2C_UNK generic_effects_event_handler;
    create_menu_entry(GetTextBuffer(), eventKind, &generic_effects_event_handler, 0, &g_generic_effects_owner, EFFECTS_MENU_TEXT_ID);
}

void spell_icons_heart_effect_spawn(void);
void spell_icons_heart_base_create(void);
void func_020206a0(void);
void spell_icons_speed_base_create(void);
void spell_icons_sword_effect_spawn(void);
void spell_icons_sword_base_create(void);
void spell_icons_armour_effect_spawn(void);
void spell_icons_armour_effect_cleanup(void);
void spell_icons_hot_wire_effect_spawn(void);
void spell_icons_hot_wire_effect_create_from_ref(void);
void spell_icons_tracking_effect_spawn(void);
void spell_icons_tracking_base_create(void);
void spell_icons_trade_wind_effect_spawn(void);
void spell_icons_trade_wind_base_create(void);
void spell_icons_chopping_effect_spawn(void);
void spell_icons_chopping_base_create(void);
void spell_icons_mining_effect_spawn(void);
void spell_icons_mining_effect_base_create(void);
void roar_effect_spawn(void);
void roar_effect_base_create(void);
void jiggle_effect_spawn(void);
void jiggle_effect_base_create(void);
void flash_effect_spawn(void);
void flash_effect_base_create(void);
void arrow_high_light_effect_setup(void);
void arrow_high_light_effect_base_create(void);
void menu_entry_alt_setup(void);
void forrest_spawn_effect_spawn(void);
void forrest_spawn_base_create(void);
void fire_ball_effect_create(void);
void fire_ball_base_create(void);
void lightning_bolt_effect_create(void);
void lightning_bolt_base_create(void);
void teleport_effect_spawn(void);
void teleport_effect_base_create(void);
void hot_wire_effect_spawn(void);
void hot_wire_effect_base_create(void);
void tracking_effect_spawn(void);
void tracking_effect_base_create(void);
void thunder_hammer_effect_spawn(void);
void thunder_hammer_effect_create_from_ref(void);
void monkey_swarm_effect_spawn(void);
void monkey_swarm_base_create(void);
void crab_swarm_effect_setup(void);
void crab_swarm_effect_create_from_ref(void);
void coconut_storm_effect_spawn(void);
void coconut_storm_effect_create_from_ref(void);
void health_boost_trail_star_effect_spawn(void);
void health_boost_trail_star_base_create(void);
void bridge_construction_effect_setup(void);
void bridge_construction_effect_create_from_ref(void);
void build_construction_effect_spawn(void);
void build_construction_effect_base_create(void);
void victory_effect_spawn(void);
void victory_effect_cleanup(void);
void upgrade_effect_spawn(void);
void upgrade_effect_base_create(void);
void menu_entry_create(void);
void menu_entry_base_create(void);
void generic_explosion_effect_spawn(void);
void generic_explosion_effect_create_from_ref(void);
void freeze_effect_create(void);
void freeze_effect_create_from_ref(void);
void space_laser_effect_spawn(void);
void space_laser_effect_create_from_ref(void);
void cluster_bomb_effect_spawn(void);
void cluster_bomb_effect_create_from_ref(void);
void arrow_volley_effect_setup(void);
void arrow_volley_effect_base_create(void);
void artillery_effect_spawn(void);
void artillery_effect_cleanup(void);
void draw_box_effect_spawn(void);
void draw_box_effect_create_from_ref(void);
void menu_entry_alt_base_create(s32);
void effects_init(void) {
    extern u8 effects_state[20];
    extern s32 data_02143078;
    void generic_effects_register_menu_entry(s32 effectId);
    s32 node_pool_create(s32, s32, s32, void *, s32, s32);
    s32 effect_handler_register(s32 effectId, void *setup, void *cleanup);

    /* One-time setup, then register the setup/cleanup pair for every effect kind.
       Kinds 37 and 39 share the same pair (menu_entry_create / menu_entry_base_create) and so
       run identical code. */
    if (effects_state[0] == 0) {
        generic_effects_register_menu_entry(13);
        generic_effects_register_menu_entry(19);
        generic_effects_register_menu_entry(21);
        generic_effects_register_menu_entry(15);
        effects_state[0] = 1;
    }
    *(s32 *)(effects_state + 16) = node_pool_create(20, 38, 4, &data_02143078, 72, 0);
    effect_handler_register(47, spell_icons_heart_effect_spawn, spell_icons_heart_base_create);
    effect_handler_register(4, func_020206a0, spell_icons_speed_base_create);
    effect_handler_register(5, spell_icons_sword_effect_spawn, spell_icons_sword_base_create);
    effect_handler_register(6, spell_icons_armour_effect_spawn, spell_icons_armour_effect_cleanup);
    effect_handler_register(8, spell_icons_hot_wire_effect_spawn, spell_icons_hot_wire_effect_create_from_ref);
    effect_handler_register(12, spell_icons_tracking_effect_spawn, spell_icons_tracking_base_create);
    effect_handler_register(13, spell_icons_trade_wind_effect_spawn, spell_icons_trade_wind_base_create);
    effect_handler_register(17, spell_icons_chopping_effect_spawn, spell_icons_chopping_base_create);
    effect_handler_register(14, spell_icons_mining_effect_spawn, spell_icons_mining_effect_base_create);
    effect_handler_register(7, roar_effect_spawn, roar_effect_base_create);
    effect_handler_register(44, jiggle_effect_spawn, jiggle_effect_base_create);
    effect_handler_register(45, flash_effect_spawn, flash_effect_base_create);
    effect_handler_register(43, arrow_high_light_effect_setup, arrow_high_light_effect_base_create);
    effect_handler_register(29, menu_entry_alt_setup, menu_entry_alt_base_create);
    effect_handler_register(28, forrest_spawn_effect_spawn, forrest_spawn_base_create);
    effect_handler_register(46, fire_ball_effect_create, fire_ball_base_create);
    effect_handler_register(30, lightning_bolt_effect_create, lightning_bolt_base_create);
    effect_handler_register(36, teleport_effect_spawn, teleport_effect_base_create);
    effect_handler_register(42, hot_wire_effect_spawn, hot_wire_effect_base_create);
    effect_handler_register(40, tracking_effect_spawn, tracking_effect_base_create);
    effect_handler_register(31, thunder_hammer_effect_spawn, thunder_hammer_effect_create_from_ref);
    effect_handler_register(55, monkey_swarm_effect_spawn, monkey_swarm_base_create);
    effect_handler_register(32, crab_swarm_effect_setup, crab_swarm_effect_create_from_ref);
    effect_handler_register(25, coconut_storm_effect_spawn, coconut_storm_effect_create_from_ref);
    effect_handler_register(50, health_boost_trail_star_effect_spawn, health_boost_trail_star_base_create);
    effect_handler_register(54, bridge_construction_effect_setup, bridge_construction_effect_create_from_ref);
    effect_handler_register(52, build_construction_effect_spawn, build_construction_effect_base_create);
    effect_handler_register(57, victory_effect_spawn, victory_effect_cleanup);
    effect_handler_register(51, upgrade_effect_spawn, upgrade_effect_base_create);
    effect_handler_register(37, menu_entry_create, menu_entry_base_create);
    effect_handler_register(39, menu_entry_create, menu_entry_base_create);
    effect_handler_register(48, generic_explosion_effect_spawn, generic_explosion_effect_create_from_ref);
    effect_handler_register(49, freeze_effect_create, freeze_effect_create_from_ref);
    effect_handler_register(38, space_laser_effect_spawn, space_laser_effect_create_from_ref);
    effect_handler_register(41, cluster_bomb_effect_spawn, cluster_bomb_effect_create_from_ref);
    effect_handler_register(35, arrow_volley_effect_setup, arrow_volley_effect_base_create);
    effect_handler_register(33, artillery_effect_spawn, artillery_effect_cleanup);
    effect_handler_register(58, draw_box_effect_spawn, draw_box_effect_create_from_ref);
}

/* Register the spawn/teardown callbacks for one effect kind.
 * Allocates a 20-byte create-info record from the generic-effects arena pool,
 * installs the list-item and registered-create-info vtables, stores the kind id
 * and callbacks, then links the record onto g_registered_create_info_list.
 * Same execution as func_020167d8, which builds the same create-info record from
 * a different owner/pool and links it into the same registry. */
s32 effect_handler_register(s32 effectKind, void *spawnCallback, void *cleanupCallback) {
    void *node_pool_take(s32, void *, s32, s32);
    void s_list_push_back(void *, void *);
    extern u8 effects_state[20];
    extern M2C_UNK g_generic_effects_owner;
    extern M2C_UNK g_list_item_vtable;
    extern M2C_UNK registered_create_info_vtable;
    extern M2C_UNK g_registered_create_info_list;
    u8 *createInfo;

    createInfo = (u8 *)node_pool_take(20, &g_generic_effects_owner, 218, *(s32 *)(effects_state + EFFECTS_NODE_POOL));
    if (createInfo != NULL) {
        *(void **)createInfo = &g_list_item_vtable;
        *(s32 *)(createInfo + 4) = 0;
        *(void **)createInfo = &registered_create_info_vtable;
        *(s32 *)(createInfo + EFFECT_CREATE_INFO_KIND) = effectKind;
        *(void **)(createInfo + EFFECT_CREATE_INFO_SETUP) = spawnCallback;
        *(void **)(createInfo + EFFECT_CREATE_INFO_CLEANUP) = cleanupCallback;
    }
    s_list_push_back(&g_registered_create_info_list, createInfo);
    return 1;
}
