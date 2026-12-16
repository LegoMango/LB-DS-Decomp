/* 14 functions from 0x0205A6C4 to 0x0205B384 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u8 b0;
    u8 b1;
} Pair;

/* Applies a unit's pending aux action/state (SIM_ENT_DIRTY_AUX): with no owning
 * controller it only re-arms the dirty flag and caches the value in AUX_PTR;
 * otherwise it pushes the state to the owner and, unless the entity's info gate
 * or catalog category suppresses it, posts the unit's text-message effect.
 * NOTE (same execution): the message-effect tail is shared with set_unit_facing. */
void set_unit_aux_state(void *unit, s32 state) {
    M2C_UNK AddText(s32, s32);
    s32 entity_name_index_lookup(s32, u8);
    s32 spawn_text_message_effect(s32, s32, s32, s32);
    s32 rng_get_context();
    extern s32 g_game_state_root;
    s32 messageContext;
    s32 dirCategory;
    u8 unitIndex;
    s32 gameState;
    s32 effectSource;
    unsigned int needsUpdate;
    void *owner;

    owner = M2C_FIELD(unit, void **, SIM_ENT_OWNER);
    if (owner != NULL) {
        needsUpdate = 1;
        if ((state == M2C_FIELD(owner, s32 *, SIM_OWNER_STATE)) && (M2C_FIELD(unit, u8 *, SIM_ENT_DIRTY_AUX) == 0)) {
            needsUpdate = 0;
        }
        if (!needsUpdate) {
            return;
        }
        if (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_INFO_PTR), void **, SIM_ENT_INFO_GATE_PTR), u8 *, SIM_ENT_INFO_GATE_BYTE) != 0) {
            return;
        }
        M2C_FIELD(unit, s32 *, SIM_ENT_AUX_STATE) = state;
        anim_group_request_anim(M2C_FIELD(unit, void **, SIM_ENT_OWNER), state);
        if (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY) != 0) {
            return;
        }
        unitIndex = M2C_FIELD(unit, u8 *, SIM_ENT_UNIT_INDEX);
        gameState = g_game_state_root;
        dirCategory = M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_OWNER), s32 *, SIM_OWNER_DIR_CATEGORY);
        effectSource = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_INFO_PTR), void **, SIM_ENT_INFO_GATE_PTR), s32 *, PART_INFO_EFFECT_SOURCE);
        messageContext = rng_get_context();
        AddText(messageContext + 48, spawn_text_message_effect(effectSource, entity_name_index_lookup(gameState, unitIndex), state, dirCategory));
        return;
    }
    M2C_FIELD(unit, u8 *, SIM_ENT_DIRTY_AUX) = 1U;
    M2C_FIELD(unit, s32 *, SIM_ENT_AUX_PTR) = state;
}

/* Turns a unit to face a 12-byte fixed-point direction vector (x at +4, y at +8):
   copies and normalizes it, derives an 8-way heading from its dot product with a
   north reference vector, and on a heading change plays a direction effect and
   posts the same text message as set_unit_aux_state. */
void set_unit_facing(s32 unit, s32 dirVector) {
    M2C_UNK vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
    M2C_UNK register_cleanup(M2C_UNK *, M2C_UNK *, M2C_UNK *);
    void fixed_vec2_dot(M2C_UNK, s32, s32);
    void fx_copy(void *, s32 *);
    void vec2_normalize(void *);
    void angle_cos_to_q12_degrees(s32 *, s32 *);
    s32 unit_set_dir_from_angle(void *, s32);
    void sim_dir_effect_get(void *);
    s32 rng_get_context();
    s32 entity_name_index_lookup(s32, u8);
    s32 spawn_text_message_effect(s32, s32, s32, s32);
    M2C_UNK AddText(s32, s32);
    extern M2C_UNK g_facing_init_flags;
    extern M2C_UNK g_facing_ref_vector, g_facing_ref_cleanup_node;
    extern M2C_UNK vector2f_slot_00;
    extern s32 g_game_state_root;
    s32 facingDot, facingAngle, refX, refY, faceY, faceX;
    s32 dirCategory, contextAngle, effectSource, dirStep, textContext;
    u8 unitIndex;
    s32 gameState;
    if (!(g_facing_init_flags & 1)) {
        refX = 0;
        refY = -4096;
        vector2f_init_xy(&g_facing_ref_vector, &refX, &refY);
        register_cleanup(&g_facing_ref_vector, &vector2f_slot_00, &g_facing_ref_cleanup_node);
        g_facing_init_flags |= 1;
    }
    faceX = M2C_FIELD(dirVector, s32 *, 4);
    fx_copy((u8 *)unit + SIM_ENT_FACING_X, &faceX);
    faceY = M2C_FIELD(dirVector, s32 *, 8);
    fx_copy((u8 *)unit + SIM_ENT_FACING_Y, &faceY);
    if (!M2C_FIELD(unit, s32 *, SIM_ENT_FACING_X) && !M2C_FIELD(unit, s32 *, SIM_ENT_FACING_Y))
        return;
    vec2_normalize((u8 *)unit + SIM_ENT_FACING_VEC);
    if (M2C_FIELD(unit, void **, SIM_ENT_OWNER)) {
        fixed_vec2_dot((s32)&facingDot, unit + SIM_ENT_FACING_VEC, (s32)&g_facing_ref_vector);
        angle_cos_to_q12_degrees(&facingAngle, &facingDot);
        if (M2C_FIELD(unit, s32 *, SIM_ENT_FACING_X) >= 0)
            dirStep = facingAngle >> 12;
        else
            dirStep = -(facingAngle >> 12);
        if (unit_set_dir_from_angle(M2C_FIELD(unit, void **, SIM_ENT_OWNER), dirStep) &&
            !M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_INFO_PTR), void **, 4), u8 *, 8) &&
            !M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, USER_TAB_UNIT_INFO), void **, 8), u8 *, 92)) {
            sim_dir_effect_get((u8 *)unit + SIM_ENT_DIR_EFFECT);
            unitIndex = M2C_FIELD(unit, u8 *, SIM_ENT_UNIT_INDEX);
            gameState = g_game_state_root;
            dirCategory = M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_OWNER), s32 *, 48);
            contextAngle = M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_OWNER), s32 *, 36);
            effectSource = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_INFO_PTR), void **, 4), s32 *, 36);
            textContext = rng_get_context();
            AddText(textContext + 48, spawn_text_message_effect(effectSource, entity_name_index_lookup(gameState, unitIndex), contextAngle, dirCategory));
        }
        M2C_FIELD(unit, s32 *, SIM_ENT_DIR_CATEGORY) = M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_OWNER), s32 *, 48);
        return;
    }
    M2C_FIELD(unit, u8 *, SIM_ENT_DIRTY_ACTION) = 1;
}

/* Q12 dot product of two fixed-point vec2s (x/y components live at +4/+8):
 * multiplies the matching components with fx_mul12 and sums the two products
 * with fx_add into result.
 * SAME EXECUTION: fx_vec2_length_sq (main_0200F4E0.c) is this same
 * multiply-and-add pair when both vec2 pointers refer to one vec2 (its squared
 * length). */
void fixed_vec2_dot(s32 result, s32 vecA, s32 vecB) {
    s32 fx_mul12(s32 *, s32, s32);
    s32 fx_add(s32, s32 *, s32 *);
    s32 productX;
    s32 productY;

    fx_mul12(&productX, vecA + FX_VEC2_X, vecB + FX_VEC2_X);
    fx_mul12(&productY, vecA + FX_VEC2_Y, vecB + FX_VEC2_Y);
    fx_add(result, &productX, &productY);
}

/* Return a unit's tracked-hint level (SIM_ENT_HINT_LEVEL at +341): nonzero while the
 * unit's hint cursor is shown. NOTE (same execution): set_unit_hint_and_update is the
 * setter for this byte and refreshes the indicator; this getter only reads it. */
u8 unit_get_hint_level(void *unit) {
    return M2C_FIELD(unit, u8 *, SIM_ENT_HINT_LEVEL);
}

/* Sets a unit's tracked-hint byte (SIM_ENT_HINT_LEVEL) and immediately refreshes the
 * hint indicator from the unit's render state: spells pass 1 to show the tracked-unit
 * cursor and 0 to clear it.
 * NOTE (same execution): no byte-identical twin; the unit constructor zeroes the same
 * byte but never refreshes the hint. */
void set_unit_hint_and_update(void *unit, s8 hintLevel) {
    void sim_unit_update_hint(void *);
    M2C_FIELD(unit, s8 *, SIM_ENT_HINT_LEVEL) = hintLevel;
    sim_unit_update_hint((u8 *)unit + SIM_ENT_RENDER_STATE);
}
