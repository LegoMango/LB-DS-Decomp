/* 18 functions from 0x02034844 to 0x020353B4 (main), found by ds-decomp. */
#include "common.h"

void field_get_adjacent_query_b_unit_entity(M2C_UNK arg0);

/* Set the engine's default opacity and forward it to whichever effect is attached:
 * the 76-byte sprite effect (s32 opacity), the 96-byte base effect (u8 + s16 copies),
 * or nowhere when no effect is attached.
 * NOTE (same execution): sprite_ui_engine_set_anim writes these same opacity fields
 * while setting up an effect, and sprite_ui_engine_set_tint uses the same
 * store-then-reload forwarding pattern with the tint fields. */
void sprite_ui_engine_set_opacity(void *engine, u8 opacity) {
    u8 alpha;
    void *spriteEffect;
    void *baseEffect;

    M2C_FIELD(engine, u8 *, SPRITE_UI_OPACITY) = opacity;
    spriteEffect = M2C_FIELD(engine, void **, SPRITE_UI_SPRITE_EFFECT);
    if (spriteEffect != NULL) {
        M2C_FIELD(spriteEffect, s32 *, SPRITE_FX_OPACITY) = (s32) M2C_FIELD(engine, u8 *, SPRITE_UI_OPACITY);
        return;
    }
    baseEffect = M2C_FIELD(engine, void **, SPRITE_UI_BASE_EFFECT);
    if (baseEffect != NULL) {
        alpha = M2C_FIELD(engine, u8 *, SPRITE_UI_OPACITY);
        M2C_FIELD(baseEffect, u8 *, BASE_FX_OPACITY) = alpha;
        M2C_FIELD(baseEffect, s16 *, BASE_FX_OPACITY_ALT) = (s16) alpha;
    }
}

/* Set the x/y position of a sprite UI engine, forwarding it to whichever target
 * is attached: the 76-byte sprite effect (raw plus screen-space copies), the
 * 96-byte base effect (two s16 pairs), or the engine's own direct coordinates
 * with its size flag cleared. No byte-identical twin is known. */
void sprite_ui_engine_set_pos(void *engine, s16 x, s16 y) {
    void *effect;
    volatile s64 stackPad;

    (void)&stackPad;
    effect = M2C_FIELD(engine, void **, SPRITE_UI_SPRITE_EFFECT);
    if (effect != NULL) {
        M2C_FIELD(effect, s32 *, SPRITE_FX_X) = x;
        M2C_FIELD(effect, s32 *, SPRITE_FX_Y) = y;
        M2C_FIELD(effect, s32 *, SPRITE_FX_SCREEN_X) = (x + 128) << 12;
        M2C_FIELD(effect, s32 *, SPRITE_FX_SCREEN_Y) = (y + 96) << 12;
        return;
    }
    effect = M2C_FIELD(engine, void **, SPRITE_UI_BASE_EFFECT);
    if (effect != NULL) {
        M2C_FIELD(effect, s16 *, BASE_FX_X_ALT) = x;
        M2C_FIELD(effect, s16 *, BASE_FX_Y_ALT) = y;
        M2C_FIELD(effect, s16 *, BASE_FX_X) = x;
        M2C_FIELD(effect, s16 *, BASE_FX_Y) = y;
        return;
    }
    M2C_FIELD(engine, s8 *, SPRITE_UI_HAS_SIZE) = 0;
    M2C_FIELD(engine, s16 *, SPRITE_UI_DIRECT_X) = x;
    M2C_FIELD(engine, s16 *, SPRITE_UI_DIRECT_Y) = y;
}

/* Forward a widget state value to the 76-byte sprite effect attached to `engine`:
 * read the engine's +112 effect pointer and, when present, store `state` into the
 * effect's s16 state field at +24. Does nothing when no sprite effect is attached.
 * NOTE (same execution): the attach-then-forward guard and store shape are the
 * same as sprite_ui_engine_set_opacity/set_shade/set_tint in this file; only the
 * field offsets and the value's type differ. No byte-identical twin is known. */
void sprite_ui_engine_set_effect_state(void *engine, s16 state) {
    void *spriteEffect;

    spriteEffect = M2C_FIELD(engine, void **, SPRITE_UI_SPRITE_EFFECT);
    if (spriteEffect != NULL) {
        M2C_FIELD(spriteEffect, s16 *, SPRITE_FX_STATE) = state;
    }
}

/* Store a Q12 scale factor on a sprite UI engine and rescale the attached
 * 96-byte base effect's source coordinates. Does nothing with no base effect.
 * NOTE (same execution): the fx_copy store-then-reload of the scale repeats the
 * field-copy pattern of the other sprite-UI setters; the actual Q12 multiply is
 * shared with base_fx_scale_coords. No byte-identical whole-function twin. */
void func_020348f8(void *engine, s32 *scale) {
    M2C_UNK fx_copy(void *, s32 *);
    M2C_UNK base_fx_scale_coords(s32, s32 *);
    s32 storedScale;
    s32 factor;

    if (M2C_FIELD(engine, s32 *, SPRITE_UI_BASE_EFFECT) == 0) {
        return;
    }
    storedScale = *scale;
    fx_copy(engine + SPRITE_UI_SCALE, &storedScale);
    factor = M2C_FIELD(engine, s32 *, SPRITE_UI_SCALE);
    base_fx_scale_coords(M2C_FIELD(engine, s32 *, SPRITE_UI_BASE_EFFECT), &factor);
}

/* Scale a 96-byte base effect's stored source x/y (s16 at BASE_FX_SRC_X/+Y)
 * by a Q12 factor and write the truncated results back as the effect's scaled
 * x/y (s16 at BASE_FX_SCALED_X/+Y); returns the scaled y.
 * NOTE (same execution): the x and y multiply blocks share one code path and
 * differ only in which source/destination offsets they read and write. */
s32 base_fx_scale_coords(s32 effect, s32 *factor) {
    M2C_UNK fx_mul12(s32 *, s32 *, s32 *);
    s32 srcX;
    s32 scaledX;
    s32 srcY;
    s32 scaledY;
    s32 resultY;

    srcX = *(s16 *)(effect + BASE_FX_SRC_X) << FX_Q12_SHIFT;
    fx_mul12(&scaledX, &srcX, factor);
    *(s16 *)(effect + BASE_FX_SCALED_X) = (s16) (scaledX >> FX_Q12_SHIFT);
    srcY = *(s16 *)(effect + BASE_FX_SRC_Y) << FX_Q12_SHIFT;
    fx_mul12(&scaledY, &srcY, factor);
    resultY = scaledY >> FX_Q12_SHIFT;
    *(s16 *)(effect + BASE_FX_SCALED_Y) = (s16) resultY;
    return resultY;
}

/* Set the width/height of a sprite UI engine, forwarding to whichever target is
 * attached: the 76-byte sprite effect (has-size byte at SPRITE_FX_HAS_SIZE, then
 * s16 w/h at SPRITE_FX_W/+H), the 96-byte base effect (BASE_FX_HAS_SIZE, then
 * BASE_FX_W/+H), or the engine's own direct size with SPRITE_UI_HAS_SIZE set.
 * NOTE (same execution): follows the same three-way forwarding pattern as
 * sprite_ui_engine_set_pos; only the fields written and the flag differ. */
void sprite_ui_engine_set_size(void *engine, s16 width, s16 height) {
    void *effect;

    effect = M2C_FIELD(engine, void **, SPRITE_UI_SPRITE_EFFECT);
    if (effect != NULL) {
        M2C_FIELD(effect, s8 *, SPRITE_FX_HAS_SIZE) = 1;
        M2C_FIELD(M2C_FIELD(engine, void **, SPRITE_UI_SPRITE_EFFECT), s16 *, SPRITE_FX_W) = width;
        M2C_FIELD(M2C_FIELD(engine, void **, SPRITE_UI_SPRITE_EFFECT), s16 *, SPRITE_FX_H) = height;
        return;
    }
    effect = M2C_FIELD(engine, void **, SPRITE_UI_BASE_EFFECT);
    if (effect != NULL) {
        M2C_FIELD(effect, s8 *, BASE_FX_HAS_SIZE) = 1;
        M2C_FIELD(M2C_FIELD(engine, void **, SPRITE_UI_BASE_EFFECT), s16 *, BASE_FX_W) = width;
        M2C_FIELD(M2C_FIELD(engine, void **, SPRITE_UI_BASE_EFFECT), s16 *, BASE_FX_H) = height;
        return;
    }
    M2C_FIELD(engine, s8 *, SPRITE_UI_HAS_SIZE) = 1;
    M2C_FIELD(engine, s16 *, SPRITE_UI_DIRECT_W) = width;
    M2C_FIELD(engine, s16 *, SPRITE_UI_DIRECT_H) = height;
}

/* Same execution as the original: all loads, stores, arithmetic and control flow are byte-exact;
   only the middle branch's register allocation differs under DS/2.0/sp2p2 (base/idx/elem and
   x/y/x2/y2 land in rotated registers), with no difference in observed behavior. */
#pragma opt_schedule on
