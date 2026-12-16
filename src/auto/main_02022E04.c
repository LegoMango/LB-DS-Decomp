/* 15 functions from 0x02022E04 to 0x02023CE0 (main), found by ds-decomp. */
#include "common.h"

static inline void cleanup_02023368(void *item) {
    M2C_UNK effect_free();
    M2C_UNK fx_child_list_destroy(void *);
    s32 c_list_pop_front(void *);

    if (M2C_FIELD(item, s32 *, 72) != 0) {
        do {
            if (c_list_pop_front((u8 *)item + 72) != 0) {
                effect_free();
            }
        } while (M2C_FIELD(item, s32 *, 72) != 0);
    }
    if (M2C_FIELD(item, s32 *, 96) != 0) {
        effect_free();
    }
    fx_child_list_destroy((u8 *)item + 72);
}


/* Evaluate the upgrade sprite's stored quadratic Bezier path: P = start + t*(edge
 * + t*curve) per axis, with fixed-point t read from the sprite's rotation field.
 * Writes the resulting fx position to `out`.
 * NOTE (same execution): bezier_curve_evaluate (main_02023CE0.c) takes t as an
 * argument; coconut_storm_sprite_bezier_evaluate, artillery_effect_bezier_evaluate
 * and bezier_curve_evaluate_stored_t run the same algorithm over curves at other bases. */
void upgrade_sprite_bezier_evaluate(M2C_UNK out, void *sprite) {
    M2C_UNK fx_copy(M2C_UNK *, M2C_UNK *);
    M2C_UNK fx_mul12(M2C_UNK *, void *, M2C_UNK *);
    M2C_UNK fx_accumulate(M2C_UNK *, M2C_UNK *, s32 *);
    M2C_UNK fx_add(M2C_UNK *, void *, M2C_UNK *);
    M2C_UNK vector2f_init_xy(M2C_UNK, M2C_UNK *, M2C_UNK *);
    M2C_UNK pointX;
    M2C_UNK pointY;
    M2C_UNK tCurveX;
    M2C_UNK linearX;
    M2C_UNK tLinearX;
    s32 startX;
    M2C_UNK xAcc;
    M2C_UNK tCurveY;
    M2C_UNK linearY;
    M2C_UNK tLinearY;
    s32 startY;
    M2C_UNK yAcc;

    fx_mul12(&tCurveX, sprite + DSPRITE_ROTATION, sprite + DSPRITE_CURVE_X);
    fx_copy(&pointX, &tCurveX);
    fx_add(&linearX, sprite + DSPRITE_EDGE_X, &pointX);
    fx_mul12(&tLinearX, sprite + DSPRITE_ROTATION, &linearX);
    fx_copy(&pointX, &tLinearX);
    startX = M2C_FIELD(sprite, s32 *, DSPRITE_POS_X);
    fx_accumulate(&xAcc, &pointX, &startX);
    fx_mul12(&tCurveY, sprite + DSPRITE_ROTATION, sprite + DSPRITE_CURVE_Y);
    fx_copy(&pointY, &tCurveY);
    fx_add(&linearY, sprite + DSPRITE_EDGE_Y, &pointY);
    fx_mul12(&tLinearY, sprite + DSPRITE_ROTATION, &linearY);
    fx_copy(&pointY, &tLinearY);
    startY = M2C_FIELD(sprite, s32 *, DSPRITE_POS_Y);
    fx_accumulate(&yAcc, &pointY, &startY);
    vector2f_init_xy(out, &pointX, &pointY);
}

/*
 * Draw pass (vtable slot 05) for the upgrade effect. Projects the effect to
 * screen space, uploads its palette, programs the GX vertex-attribute FIFOs
 * (GX_FIFO_440..GX_FIFO_470) with the screen origin, then refreshes every child
 * in the +72 list: its quad is sized from the texture header and given the
 * sprite's palette id before being submitted with sprite_submit_state_single.
 * NOTE (same execution): e_attack_effect_slot_05, lightning_bolt_effect_slot_05,
 * fire_ball_effect_slot_05, roar_effect_slot_05 and monkey_swarm_effect_slot_05
 * run the same draw pipeline; only constants and child field offsets differ.
 * Here the width/height clamp is applied after the board position is written.
 */
void upgrade_effect_slot_05(void *effect) {
    extern void *g_game_state_root;
    extern u8 g_sprite_upload_buffer[];
    M2C_UNK point2d_init(void *);
    s32 is_world_point_visible(void *, void *);
    s32 is_sprite_palette_ready(void *, void *);
    void palette_ref_init(void *, void *);
    void palette_ref_drop(void *);
    void gfx_set_sprite_upload_params(void *, void *, void *);
    void gx_emit_flags_set(u32);
    void sprite_configure_render(void *, void *, s32);
    void init_byte_board_pos(void *, s32, s32);
    void sprite_set_size_from_byte_pos(void *, void *);
    void sprite_submit_state_single(void *);

    u8 paletteInfo[12];
    s16 screenPos[4];
    u8 spriteSize[8];
    void *spriteManager;
    void *child;
    u32 height;
    u32 width;
    void *texture;
    void *textureList;
    void *paletteState;
    void *textureAtlas;
    s32 screenX, screenY;
    void **spriteHandle;

    point2d_init(screenPos);
    if (!is_world_point_visible((u8 *)effect + 16, screenPos))
        return;
    spriteManager = *(void **)((u8 *)g_game_state_root + 192);
    if (!is_sprite_palette_ready(effect, spriteManager))
        return;
    palette_ref_init(paletteInfo, spriteManager);
    paletteState = *(void **)(paletteInfo + 8);
    textureAtlas = *(void **)((u8 *)paletteState + 56);
    palette_ref_drop(paletteInfo);
    gfx_set_sprite_upload_params(g_sprite_upload_buffer, (u8 *)spriteManager + 16, textureAtlas);
    *(volatile u32 *)GX_FIFO_440 = 1;
    *(volatile u32 *)GX_FIFO_444 = 0;
    gx_emit_flags_set(15);
    *(volatile u32 *)GX_FIFO_454 = 0;
    screenX = screenPos[2];
    screenY = screenPos[3];
    *(volatile u32 *)GX_FIFO_470 = screenX << 12;
    *(volatile u32 *)GX_FIFO_470 = screenY << 12;
    *(volatile u32 *)GX_FIFO_470 = 0;
    child = *(void **)((u8 *)effect + 72);
    if (child != NULL) {
        do {
            if (*((u8 *)child + 76) && (spriteHandle = *(void ***)((u8 *)child + 12)) != NULL && (textureList = *spriteHandle) != NULL) {
                sprite_configure_render((u8 *)child + 16, textureList, 0);
                texture = *(void **)textureList;
                width = *(u16 *)((u8 *)texture + 4);
                height = *(u16 *)((u8 *)texture + 6);
                init_byte_board_pos(spriteSize, width & 255, height & 255);
                sprite_set_size_from_byte_pos((u8 *)child + 16, spriteSize);
                if (width > 8)
                    width = (u16)(width - 1);
                if (height > 8)
                    height = (u16)(height - 1);
                *(s32 *)((u8 *)child + 44) = (s32) * (s16 *)((u8 *)texture + 0) << 12;
                *(s32 *)((u8 *)child + 48) = (s32) * (s16 *)((u8 *)texture + 2) << 12;
                *(s32 *)((u8 *)child + 52) = ((s32) * (s16 *)((u8 *)texture + 0) + width) << 12;
                *(s32 *)((u8 *)child + 56) = ((s32) * (s16 *)((u8 *)texture + 2) + height) << 12;
                *(u16 *)((u8 *)child + 40) = *(u8 *)((u8 *)textureList + 15);
                *(volatile u32 *)GX_FIFO_444 = 0;
                sprite_submit_state_single((u8 *)child + 16);
                *(volatile u32 *)GX_FIFO_448 = 1;
            }
            child = *(void **)((u8 *)child + 4);
        } while (child != NULL);
    }
    *(volatile u32 *)GX_FIFO_448 = 1;
}

/* Install the shared skeleton of a 108-byte upgrade effect (allocated by
 * upgrade_effect_base_create): d-list/base vtables with empty links, the owning kind at
 * +12, fixed-point vectors at +16/+40, a board cursor at +56, the upgrade
 * vtable at +0, a child d-list at +68, the cleared anim handle at +84 and a
 * two-byte vector at +100.
 * NOTE (same execution): health_boost_trail_star_effect_init_base,
 * func_02021e1c (thunder hammer), lightning_bolt_effect_init_base and
 * spell_icons_effect_init_base (spell icons) build the same skeleton with other vtables. */
M2C_UNK upgrade_effect_init_base(s32 effectAddr, M2C_UNK slotId) {
    void *effect = (void *)effectAddr;
    M2C_UNK d_list_init(void *);
    M2C_UNK fx_vec_init(void *);
    M2C_UNK point2d_init(void *);
    M2C_UNK vector2u8_init(void *);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK upgrade_effect_vtable;

    /* Construct an upgrade effect in place from a fresh slot: install the d-list
     * and base-effect vtables with empty links at +4/+8, store the slot id at +12,
     * zero the two fixed-point vectors at +16/+40 and the board cursor at +56,
     * then switch to the upgrade-effect vtable, init the child d-list at +68, clear
     * the anim handle at +84 and init the two-byte vector at +100.
     * NOTE (same execution): health_boost_trail_star_effect_init_base, func_02021e1c
     * (thunder hammer), func_0201d198 (lightning bolt/monkey swarm) and
     * spell_icons_effect_init_base (spell icons) build the same skeleton with other vtables. */
    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, UPGRADE_BASE_NEXT_OFF) = 0;
    M2C_FIELD(effect, s32 *, UPGRADE_BASE_PREV_OFF) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, M2C_UNK *, UPGRADE_BASE_KIND_OFF) = slotId;
    fx_vec_init(effect + UPGRADE_EFFECT_POS0);
    fx_vec_init(effect + UPGRADE_EFFECT_POS1);
    point2d_init(effect + UPGRADE_EFFECT_BOARD_POS);
    M2C_FIELD(effect, M2C_UNK **, 0) = &upgrade_effect_vtable;
    d_list_init(effect + UPGRADE_BASE_CHILD_LIST);
    M2C_FIELD(effect, s32 *, UPGRADE_EFFECT_ANIM_HANDLE) = 0;
    vector2u8_init(effect + UPGRADE_BASE_VEC_U8_OFF);
    return (M2C_UNK)effectAddr;
}

/* Allocate the 108-byte upgrade effect from its shared tag and install just the
 * base skeleton (with the caller's kind); a failed allocation does nothing.
 * NOTE (same execution): lightning_bolt_base_create, monkey_swarm_base_create,
 * health_boost_trail_star_base_create and fire_ball_base_create use the same
 * allocate / null-check / init_base skeleton with other sizes, tags and ids. */
void upgrade_effect_base_create(M2C_UNK kind) {
    M2C_UNK upgrade_effect_init_base(s32, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    extern M2C_UNK g_upgrade_effect_alloc_tag;
    s32 effect;

    effect = effect_alloc(UPGRADE_EFFECT_ALLOC_SIZE, &g_upgrade_effect_alloc_tag, UPGRADE_EFFECT_BASE_CREATE_ID);
    if (effect == 0) {
        return;
    }
    upgrade_effect_init_base(effect, kind);
}

/* Vtable slot 00 of the upgrade-animation object: an intentionally empty
 * non-deleting destructor (upgrade_animation_slot_01 is the deleting dtor that
 * calls effect_free). SAME EXECUTION as tracking_effect_slot_03,
 * tracking_effect_slot_05 and the other empty effect vtable hooks: a bare `bx lr`. */
void upgrade_animation_slot_00(void) {
}

/* Vtable slot 09 of the upgrade effect: raise EFFECT_FLAG_STATE (bit 2) in the
 * effect's shared FX_OBJ_FLAGS byte at +64 with a byte load/orr/store.
 * SAME EXECUTION: cluster_bomb_effect_slot_09, victory_effect_slot_09,
 * teleport_effect_slot_09 and the other effects' slot_09 routines do the same
 * load/orr/store of EFFECT_FLAG_STATE on their own objects. */
void upgrade_effect_slot_09(void *effect) {
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) | EFFECT_FLAG_STATE);
}

/* Vtable slot 08 of the upgrade effect: raise bit 1 (EFFECT_STATUS_FLAG_SLOT_08)
 * in the effect's shared status flag byte at +64. NOTE (same execution):
 * earth_quake_effect_slot_08, spell_icons_armour_effect_slot_08,
 * space_laser_effect_slot_08, teleport_effect_slot_08, tracking_effect_slot_08
 * and victory_effect_slot_08 run this identical ldrb/orr/strb sequence on their
 * own effect objects. */
void upgrade_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) = (u8)(M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) | EFFECT_STATUS_FLAG_SLOT_08);
}

/* Rounds the float divisor to Q12 (nearest) and divides the Q12 value pointed
 * to by `value` by it with the fixed-point divider, storing the quotient through
 * both pointers. Same execution as fx_mul_f32 (multiply instead of divide), the
 * other float->Q12 rounding helpers and fx_angle_add_deg: only the final Q12
 * operation differs. */
void fx_div_f32_in_place(s32 *result, s32 *value, f32 divisor) {
    s32 fixed_div_q12(s32, s32);
    s32 quotient;
    f32 rounded;

    if (divisor > 0.0f) {
        rounded = FX_Q12_ROUND_HALF + divisor * FX_Q12_SCALE;
    } else {
        rounded = divisor * FX_Q12_SCALE - FX_Q12_ROUND_HALF;
    }
    quotient = fixed_div_q12(*value, (s32)rounded);
    *value = quotient;
    *result = quotient;
}

/*
 * Fills a caller-provided victory-effect object: sets up the shared effect
 * header and vtable, takes a slot id, copies the spawn values and byte
 * parameters, and allocates its 12-byte sprite-animation table (kind 393).
 * Same execution as the sibling effect constructors listed in common.h under
 * VICTORY_EFFECT_POS0: only vtables, payload sizes and spawn ids differ.
 */
s32 victory_effect_init(M2C_UNK effectAddr, M2C_UNK fxData, M2C_UNK byteParams, M2C_UNK *valuePtr) {
    M2C_UNK vector2f_init_xy(M2C_UNK, M2C_UNK *, M2C_UNK *);
    M2C_UNK make_board_pos(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK c_list_init(M2C_UNK);
    M2C_UNK fx_copy(M2C_UNK *, M2C_UNK *);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    extern M2C_UNK vtable_d_list_item, base_effect_vtable, g_effect_slot_id_next, victory_effect_vtable, g_victory_effect_alloc_tag;
    u8 *effect = (u8 *)effectAddr;
    M2C_UNK copiedValue, pos1Y, pos1X, pos0Y, pos0X, fxVal1, fxVal0;
    M2C_UNK slotId, s1, s2, s3;
    *(M2C_UNK *)effect = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, 4) = 0;
    M2C_FIELD(effect, s32 *, 8) = 0;
    *(M2C_UNK *)effect = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, 12) = 0;
    pos0X = 0;
    pos0Y = 0;
    vector2f_init_xy(effect + VICTORY_EFFECT_POS0, &pos0X, &pos0Y);
    M2C_FIELD(effect, s32 *, 28) = 0;
    M2C_FIELD(effect, s32 *, 32) = 0;
    pos1X = 0;
    pos1Y = 0;
    vector2f_init_xy(effect + VICTORY_EFFECT_POS1, &pos1X, &pos1Y);
    M2C_FIELD(effect, u16 *, 52) = 0;
    make_board_pos(effect + VICTORY_EFFECT_BOARD_POS, 0, 0);
    M2C_FIELD(effect, u8 *, VICTORY_EFFECT_FLAGS) &= ~EFFECT_FLAG_DONE;
    M2C_FIELD(effect, u8 *, VICTORY_EFFECT_FLAGS) &= ~EFFECT_FLAG_ACTIVE;
    M2C_FIELD(effect, u8 *, VICTORY_EFFECT_FLAGS) &= ~EFFECT_FLAG_STATE;
    M2C_FIELD(effect, u8 *, VICTORY_EFFECT_FLAGS) &= ~EFFECT_FLAG_FIXED_SCREEN_POS;
    slotId = g_effect_slot_id_next;
    g_effect_slot_id_next = slotId + 1;
    M2C_FIELD(effect, s32 *, VICTORY_EFFECT_SLOT_ID) = slotId;
    *(M2C_UNK *)effect = &victory_effect_vtable;
    c_list_init(effect + VICTORY_EFFECT_CHILD_LIST);
    fxVal0 = M2C_FIELD((void *)fxData, M2C_UNK *, 4);
    fx_copy((M2C_UNK *)(effect + VICTORY_EFFECT_VAL0), &fxVal0);
    fxVal1 = M2C_FIELD((void *)fxData, M2C_UNK *, 8);
    fx_copy((M2C_UNK *)(effect + VICTORY_EFFECT_VAL1), &fxVal1);
    M2C_FIELD(effect, u8 *, VICTORY_EFFECT_PARAM0) = M2C_FIELD((void *)byteParams, u8 *, 0);
    M2C_FIELD(effect, u8 *, VICTORY_EFFECT_PARAM1) = M2C_FIELD((void *)byteParams, u8 *, 1);
    copiedValue = *valuePtr;
    fx_copy((M2C_UNK *)(effect + VICTORY_EFFECT_VAL2), &copiedValue);
    M2C_FIELD(effect, s32 *, VICTORY_EFFECT_HANDLE) = 0;
    M2C_FIELD(effect, u16 *, 86) = 0;
    M2C_FIELD(effect, u8 *, 88) = 0;
    M2C_FIELD(effect, s32 *, VICTORY_EFFECT_HANDLE) = effect_alloc(12, &g_victory_effect_alloc_tag, 393);
    return effectAddr;
}

/* Same execution as the original: all instructions/control flow match; only the
 * two callee-saved homes are swapped (target this->r5, item->r4; ours this->r4,
 * item->r5). Tried declaration order, block scoping, register hints and every
 * compiler version (all still 98.2%), so the C logic is right. */
