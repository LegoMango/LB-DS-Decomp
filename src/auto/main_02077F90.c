/* 28 functions from 0x02077F90 to 0x02078F70 (main), found by ds-decomp. */
#include "common.h"

/* Clamps a tagged ByteBoardPos tile to the current floor: x is capped at the
 * floor width minus one, y at the floor height minus one. NOTE (same execution):
 * no byte-identical whole-function twin in this build; spell_impact_tile_from_range
 * and board_pos_within_floor test/clamp the same tile bytes inline, and
 * clamp_fx_pos_to_floor does the equivalent for fixed-point positions. */
void clamp_byte_board_pos_to_floor(void *unused, ByteBoardPos *pos) {
    s32 floor_get_width(s32);
    s32 floor_get_height(s32);
    extern s32 g_current_floor;
    if ((s32)M2C_FIELD(pos, u8 *, BOARD_POS_TILE_X) > (s32)(floor_get_width(g_current_floor) - 1)) {
        M2C_FIELD(pos, u8 *, BOARD_POS_TILE_X) = (u8)(floor_get_width(g_current_floor) - 1);
    }
    if ((s32)M2C_FIELD(pos, u8 *, BOARD_POS_TILE_Y) <= (s32)(floor_get_height(g_current_floor) - 1)) {
        return;
    }
    M2C_FIELD(pos, u8 *, BOARD_POS_TILE_Y) = (u8)(floor_get_height(g_current_floor) - 1);
}

// Computes the tile a spell lands on: aim from the caster toward the queried
// tile, extend that direction by the unit's range, clamp to the current floor,
// and store the resulting tile back into the spell. NOTE (same execution): the
// width and height clamp blocks below are the same check-and-copy on each axis.
void spell_impact_tile_from_range(void *spell) {
    M2C_UNK copy_spell_target_pos(M2C_UNK *, void *);
    s32 get_entity_at_queried_pos(void *);
    s32 get_unit_board_pos(void *, s32);
    void vector2f_init_xy(void *, s32 *, s32 *);
    void vec2_sub(void *, void *, void *);
    void vec2_normalize(void *);
    s32 get_unit_range(s32);
    void fx_vec2_scale(void *, s32 *);
    void vec2_add(void *, void *, void *);
    s32 floor_get_width(s32);
    s32 floor_get_height(s32);
    s32 fx_greater(s32 *, s32 *);
    s32 fx_copy(s32 *, s32 *);
    void init_byte_board_pos(void *, s32, s32);
    extern s32 g_current_floor;
    u8 work[120];
    s32 tile; /* a board-position pointer first, then a floor extent */
    copy_spell_target_pos((M2C_UNK *)(work + 52), spell);
    tile = get_unit_board_pos((void *)get_entity_at_queried_pos((u8 *)spell + SPELL_TARGET_POS), 0);
    *(u8 *)((u8 *)spell + SPELL_CASTER_TILE_X) = ((ByteBoardPos *)tile)->x;
    *(u8 *)((u8 *)spell + SPELL_CASTER_TILE_Y) = ((ByteBoardPos *)tile)->y;
    *(s32 *)(work + 48) = (s32)work[56] << FX_SHIFT;
    *(s32 *)(work + 44) = (s32)work[57] << FX_SHIFT;
    vector2f_init_xy(work + 84, (s32 *)(work + 48), (s32 *)(work + 44));
    *(s32 *)(work + 40) = (s32)*(u8 *)((u8 *)spell + SPELL_CASTER_TILE_X) << FX_SHIFT;
    *(s32 *)(work + 36) = (s32)*(u8 *)((u8 *)spell + SPELL_CASTER_TILE_Y) << FX_SHIFT;
    vector2f_init_xy(work + 72, (s32 *)(work + 40), (s32 *)(work + 36));
    vec2_sub(work + 108, work + 84, work + 72);
    vec2_normalize(work + 108);
    *(s32 *)(work + 32) = get_unit_range(M2C_FIELD(spell, s32 *, SPELL_RANGE_UNIT_DEF)) << FX_SHIFT;
    fx_vec2_scale(work + 108, (s32 *)(work + 32));
    *(s32 *)(work + 28) = (s32)*(u8 *)((u8 *)spell + SPELL_CASTER_TILE_X) << FX_SHIFT;
    *(s32 *)(work + 24) = (s32)*(u8 *)((u8 *)spell + SPELL_CASTER_TILE_Y) << FX_SHIFT;
    vector2f_init_xy(work + 60, (s32 *)(work + 28), (s32 *)(work + 24));
    vec2_add(work + 96, work + 60, work + 108);
    if (*(s32 *)(work + 100) < 0)
        *(s32 *)(work + 100) = 0;
    if (*(s32 *)(work + 104) < 0)
        *(s32 *)(work + 104) = 0;
    tile = floor_get_width(g_current_floor) - 1;
    *(s32 *)(work + 20) = tile << FX_SHIFT;
    if (fx_greater((s32 *)(work + 100), (s32 *)(work + 20)) != 0) {
        tile = floor_get_width(g_current_floor) - 1;
        *(s32 *)(work + 16) = tile << FX_SHIFT;
        fx_copy((s32 *)(work + 100), (s32 *)(work + 16));
    }
    tile = floor_get_height(g_current_floor) - 1;
    *(s32 *)(work + 12) = tile << FX_SHIFT;
    if (fx_greater((s32 *)(work + 104), (s32 *)(work + 12)) != 0) {
        tile = floor_get_height(g_current_floor) - 1;
        *(s32 *)(work + 8) = tile << FX_SHIFT;
        fx_copy((s32 *)(work + 104), (s32 *)(work + 8));
    }
    init_byte_board_pos(work, (*(s32 *)(work + 100) >> FX_SHIFT) & 255, (*(s32 *)(work + 104) >> FX_SHIFT) & 255);
    *(u8 *)((u8 *)spell + SPELL_IMPACT_TILE_X) = ((ByteBoardPos *)work)->x;
    *(u8 *)((u8 *)spell + SPELL_IMPACT_TILE_Y) = ((ByteBoardPos *)work)->y;
}

/*
 * Randomly thins a forest spell's candidate target tiles: tiles are popped from
 * SPELL_TARGET_TILES and split by a 50/50 roll into two temporary arrays, the
 * second array is appended to the first, and the first 80% of that merged list
 * is pushed back onto the spell. The two random branches and the two drain
 * loops are the same pop-a-tile/push-a-tile execution on different arrays.
 *
 * NOTE (calling convention): array_vector2u8_push_board_pos has one formal
 * argument but reads the source tile from r1, so each call passes that tile via
 * a two-argument cast; the leaked register is load-bearing.
 */
void sim_forrest_spell_prune_targets(u8 *spell) {
    void array_vector2u8_push_board_pos(M2C_UNK);
    void array_vector2u8_init(void *, s32);
    void vector2u8_init(void *);
    s32 rng_get_context(void);
    s32 rng_next_scaled(s32, M2C_UNK *, s32, s32);
    void array_vector2u8_erase_at(void *, void *, s32);
    void array_vector2u8_pop_front(void *, void *);
    void array_vector2u8_slot_00(void *);
    extern M2C_UNK data_0214a8a0;
    u8 merged[24];
    u8 spare[24];
    u8 workVec[8];
    u8 tileA[8];
    u8 tileB[8];
    u8 tileSpare[8];
    u8 tileFront[8];
    s32 targetCount;
    s32 keepCount;
    array_vector2u8_init(merged, 1);
    array_vector2u8_init(spare, 1);
    vector2u8_init(workVec);
    targetCount = M2C_FIELD(spell, s32 *, SPELL_TARGET_TILE_COUNT);
    if (targetCount != 0) {
        do {
            if (rng_next_scaled(rng_get_context(), &data_0214a8a0, 484, 100) <= 50) {
                array_vector2u8_erase_at(tileA, spell + SPELL_TARGET_TILES, 0);
                ((void (*)(void *, void *))array_vector2u8_push_board_pos)(merged, tileA);
            } else {
                array_vector2u8_erase_at(tileB, spell + SPELL_TARGET_TILES, 0);
                ((void (*)(void *, void *))array_vector2u8_push_board_pos)(spare, tileB);
            }
        } while (M2C_FIELD(spell, s32 *, SPELL_TARGET_TILE_COUNT) != 0);
    }
    while (M2C_FIELD(spare, s32 *, 8) != 0) {
        array_vector2u8_erase_at(tileSpare, spare, 0);
        ((void (*)(void *, void *))array_vector2u8_push_board_pos)(merged, tileSpare);
    }
    keepCount = targetCount * 80 / 100;
    while (M2C_FIELD(merged, s32 *, 8) != 0 && keepCount != 0) {
        array_vector2u8_pop_front(tileFront, merged);
        ((void (*)(void *, void *))array_vector2u8_push_board_pos)(spell + SPELL_TARGET_TILES, tileFront);
        keepCount--;
    }
    array_vector2u8_slot_00(spare);
    array_vector2u8_slot_00(merged);
}

/* Append a tagged ByteBoardPos to an array_vector2u8: build the position into
 * a temporary with copy_byte_board_pos, then push it onto the array. The source
 * tile is supplied through r1 (copy_byte_board_pos's unprototyped second
 * argument) by callers via a two-argument cast; see sim_forrest_spell_prune_targets.
 * NOTE (same execution): item_value_script_append_board_pos in main_020A2194.c does the same
 * copy_byte_board_pos + array_vector2u8_push pair with both arguments explicit. */
void array_vector2u8_push_board_pos(M2C_UNK array) {
    void array_vector2u8_push(void *, void *);
    void copy_byte_board_pos();
    ByteBoardPos pos;

    copy_byte_board_pos(&pos);
    array_vector2u8_push(array, &pos);
}

void sim_forrest_spell_spawn_effects(void *spell) {
    M2C_UNK copy_spell_target_pos(M2C_UNK *, void *);
    void *spawn_effect_at_pos(s32, M2C_UNK *, M2C_UNK *);
    void *effect_find_by_id(s32);
    M2C_UNK func_02018400(void *, void *, void *, s32);
    void *effect_create(s32, void *);
    M2C_UNK targetPos[2];
    M2C_UNK spawnArg;
    void *spawnEffectId;
    void *effect;
    u8 layout;

    /* Spawn the forest spell's two cast effects: a factory-28 effect at the spell
     * target, bound to the spell's effect-array/resource-type pair and the layout
     * code from its definition, then a layout-specific effect whose vtable slot
     * +32 starts it. NOTE (same execution): no byte-identical twin in this build;
     * sim_e_attack_spell_slot_03 shares only the spawn/find/init prefix. */
    layout = M2C_FIELD(M2C_FIELD(spell, void **, SPELL_RANGE_UNIT_DEF), u8 *, 0);
    copy_spell_target_pos(targetPos, spell);
    spawnArg = 0;
    spawnEffectId = spawn_effect_at_pos(FORREST_SPELL_SPAWN_FACTORY, targetPos, &spawnArg);
    M2C_FIELD(spell, void **, FORREST_SPELL_SPAWN_EFFECT_ID) = spawnEffectId;
    effect = effect_find_by_id((s32)spawnEffectId);
    if (effect != NULL) {
        func_02018400(effect, (u8 *)spell + SPELL_EFFECT_ARRAY, (u8 *)spell + SPELL_UNIT_RES_TYPE, layout);
    }
    if (layout == 10) {
        M2C_FIELD(spell, void **, SPELL_EFFECT_ID) = effect_create(6, (u8 *)spell + SPELL_TARGET_POS);
    } else if (layout == 11) {
        M2C_FIELD(spell, void **, SPELL_EFFECT_ID) = effect_create(7, (u8 *)spell + SPELL_TARGET_POS);
    } else if (layout == 12) {
        M2C_FIELD(spell, void **, SPELL_EFFECT_ID) = effect_create(8, (u8 *)spell + SPELL_TARGET_POS);
    }
    effect = effect_find_by_id(M2C_FIELD(spell, s32 *, SPELL_EFFECT_ID));
    if (effect == NULL) {
        return;
    }
    (*(void (**)(void *))(*(s32 *)effect + 32))(effect);
}

/* Constructs a sim heal spell effect: base-inits it with kind 3, installs the
 * heal vtable, starts the tick countdown, records the flat-heal flag and target
 * unit kind, and creates the array of effect ids spawned for the cast.
 * No other function has identical execution to this one. */
void *sim_heal_spell_init(void *spell, M2C_UNK casterRef, M2C_UNK targetPos, M2C_UNK spellDef, s32 targetKind, u8 flatHeal) {
    M2C_UNK spell_effect_base_init(void *, M2C_UNK, s32, M2C_UNK, M2C_UNK, s32, s32);
    void array_u32_init(void *, s32);
    extern M2C_UNK sim_heal_spell_vtable;

    spell_effect_base_init(spell, casterRef, 3, targetPos, spellDef, 1, flatHeal ? -1 : 1);
    M2C_FIELD(spell, M2C_UNK *, 0) = &sim_heal_spell_vtable;
    M2C_FIELD(spell, u8 *, SIM_HEAL_SPELL_TICK_TIMER) = 1;
    M2C_FIELD(spell, u8 *, SIM_HEAL_SPELL_FLAT_HEAL) = flatHeal;
    M2C_FIELD(spell, s32 *, SIM_HEAL_SPELL_TARGET_KIND) = targetKind;
    array_u32_init((u8 *)spell + SIM_HEAL_SPELL_EFFECT_IDS, 1);
    return spell;
}

/*
 * Sim-heal-spell vtable slot 00: install the class vtable, clear the damage-spell
 * target variant, then drain the spawned-effect id array at SIM_HEAL_SPELL_EFFECT_IDS
 * back-to-front, destroying each effect through EFFECT_VTABLE_DESTROY. Finally
 * release the id array and hand the object to the base spell release
 * (sim_spell_base_release, the twin of sim_spell_base_slot_00). effect_find_by_id consumes
 * the id left in r0 by int_vector_erase_at (the array_u32 erase-at variant).
 * NOTE (same execution): identical to sim_heal_spell_slot_01 except for the
 * trailing effect_free; sim_stat_buf_spell_slot_00 and sim_damage_spell_slot_00
 * use the same drain/release skeleton with different field offsets.
 */
void *sim_heal_spell_slot_00(void *spell) {
    void *effect_find_by_id();
    M2C_UNK sim_spell_base_release(M2C_UNK **);
    M2C_UNK damage_spell_target_clear_variant();
    M2C_UNK array_u32_slot_00(void *);
    s32 int_vector_is_empty(void *);
    M2C_UNK int_vector_erase_at(void *, s32);
    extern M2C_UNK sim_heal_spell_vtable;
    void *foundEffect;

    M2C_FIELD(spell, M2C_UNK **, 0) = &sim_heal_spell_vtable;
    damage_spell_target_clear_variant();
    if (int_vector_is_empty((u8 *)spell + SIM_HEAL_SPELL_EFFECT_IDS) == 0) {
        do {
            int_vector_erase_at((u8 *)spell + SIM_HEAL_SPELL_EFFECT_IDS, M2C_FIELD(spell, s32 *, SIM_HEAL_SPELL_EFFECT_COUNT) - 1);
            foundEffect = effect_find_by_id();
            if (foundEffect != NULL) {
                (*(void (**)(void *))(*(s32 *)foundEffect + EFFECT_VTABLE_DESTROY))(foundEffect);
            }
        } while (int_vector_is_empty((u8 *)spell + SIM_HEAL_SPELL_EFFECT_IDS) == 0);
    }
    array_u32_slot_00((u8 *)spell + SIM_HEAL_SPELL_EFFECT_IDS);
    sim_spell_base_release(spell);
    return spell;
}

/*
 * Sim-heal-spell effect destructor (vtable slot 01): restore the class vtable,
 * clear the damage-spell target variant, then drain the spawned-effect id array
 * at SIM_HEAL_SPELL_EFFECT_IDS back-to-front, destroying each effect through
 * EFFECT_VTABLE_DESTROY. Finally release the id array, hand the object to the
 * base spell release (sim_spell_base_release, the twin of sim_spell_base_slot_00) and free
 * the effect itself. effect_find_by_id consumes the id left in r0 by
 * int_vector_erase_at (the array_u32 erase-at variant).
 * NOTE (same execution): identical to sim_heal_spell_slot_00 except for the
 * trailing effect_free; sim_stat_buf_spell_slot_01 and sim_damage_spell_slot_01
 * use the same drain/release skeleton with different field offsets.
 */
void *sim_heal_spell_slot_01(void *spell) {
    void *effect_find_by_id();
    M2C_UNK effect_free(M2C_UNK **);
    M2C_UNK sim_spell_base_release(M2C_UNK **);
    M2C_UNK damage_spell_target_clear_variant();
    M2C_UNK array_u32_slot_00(void *);
    s32 int_vector_is_empty(void *);
    M2C_UNK int_vector_erase_at(void *, s32);
    extern M2C_UNK sim_heal_spell_vtable;
    void *foundEffect;

    M2C_FIELD(spell, M2C_UNK **, 0) = &sim_heal_spell_vtable;
    damage_spell_target_clear_variant();
    if (int_vector_is_empty((u8 *)spell + SIM_HEAL_SPELL_EFFECT_IDS) == 0) {
        do {
            int_vector_erase_at((u8 *)spell + SIM_HEAL_SPELL_EFFECT_IDS, M2C_FIELD(spell, s32 *, SIM_HEAL_SPELL_EFFECT_COUNT) - 1);
            foundEffect = effect_find_by_id();
            if (foundEffect != NULL) {
                (*(void (**)(void *))(*(s32 *)foundEffect + EFFECT_VTABLE_DESTROY))(foundEffect);
            }
        } while (int_vector_is_empty((u8 *)spell + SIM_HEAL_SPELL_EFFECT_IDS) == 0);
    }
    array_u32_slot_00((u8 *)spell + SIM_HEAL_SPELL_EFFECT_IDS);
    sim_spell_base_release(spell);
    effect_free(spell);
    return spell;
}

/* Sim-heal-spell vtable slot 04: report whether this spell heals a flat amount
 * (SIM_HEAL_SPELL_FLAT_HEAL, set by sim_heal_spell_init) instead of a fraction
 * of max HP.
 * NOTE (same execution): no byte-identical whole-function twin in this build;
 * the other spell slot_04 queries read different fields (SPELL_SUBSTATE etc.).
 */
u8 sim_heal_spell_slot_04(void *spell) {
    return M2C_FIELD(spell, u8 *, SIM_HEAL_SPELL_FLAT_HEAL);
}

void spell_clear_target_markers(void *, void *);
