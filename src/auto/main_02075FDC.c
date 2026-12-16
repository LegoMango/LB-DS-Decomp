/* 14 functions from 0x02075FDC to 0x02076F94 (main), found by ds-decomp. */
#include "common.h"

/* Byte-grid position object (copy_byte_board_pos/init_byte_board_pos family). */
typedef struct {
    M2C_UNK *vtbl;
    u8 x;
    u8 y;
} PosB;

/* Fixed-point position object (vector2f_init_xy/fx_vec_init family). */
typedef struct {
    M2C_UNK *vtbl;
    s32 x;
    s32 y;
} FxPos;

/* Drain the global pair vector of pending spell-query tiles: pop the first
 * queued tile and look it up in the spell target pool. A tile still claimed by
 * a live query rebuilds that query and stops the drain (the rest stay queued);
 * a stale tile is discarded and the next one is tried. The list holds its pair
 * vector at +4 and that vector's live count at +12.
 * SAME EXECUTION: no byte-identical twin; the pop uses pair_vector_b_take and
 * the lookup falls back to the current query tile. */
void spell_query_pos_list_process(void *queryList) {
    M2C_UNK spell_query_rebuild();
    s32 spell_target_pool_find_or_current(M2C_UNK *);
    M2C_UNK pair_vector_b_take(M2C_UNK *, void *, M2C_UNK);
    M2C_UNK targetTile;

    /* Drain the pending spell-query tile vector: pop each queued tile, look it up
       in the spell target pool, and rebuild + stop on a tile a live query claims;
       stale tiles are simply dropped. SAME EXECUTION: no byte-identical twin; the
       pop uses pair_vector_b_take and the lookup falls back to the current tile. */
    if ((s32)M2C_FIELD(queryList, s32 *, 12) <= 0) {
        return;
    }
next_tile:
    pair_vector_b_take(&targetTile, (u8 *)queryList + GROW_ARRAY_ITEMS, 0);
    if (spell_target_pool_find_or_current(&targetTile) != 0) {
        spell_query_rebuild();
        return;
    }
    if ((s32)M2C_FIELD(queryList, s32 *, 12) <= 0) {
        return;
    }
    goto next_tile;
}

extern u8 g_damage_spell_vtable[];
#pragma thumb off
/* Shared constructor for the damage spell effect: seeds the base spell record,
 * installs the damage-spell vtable and its defaults (range, source id, empty
 * spawned-effect list), then derives the two Q12 damage values written at
 * +100/+104 from the cast descriptor.
 * SAME EXECUTION: no byte-identical twin exists; damage_spell_target_create and
 * damage_spell_target_create_variant both call this constructor and then fill in range/spread. */
s32 sim_damage_spell_construct(s32 effect, M2C_UNK sourceRef, M2C_UNK targetRef, void *spellDef) {
    M2C_UNK fx_copy(s32, s32 *);
    M2C_UNK fx_div_by_whole(s32 *, s32 *, s32);
    M2C_UNK fx_sub(s32 *, s32 *, s32 *);
    M2C_UNK spell_effect_base_init(s32, s32, s32, s32, s32, s32, s32);
    M2C_UNK array_u32_init(s32 *, s32);
    s32 spell_get_power(void *);
    s32 spell_type_cooldown(s32);
    s32 tileX;
    s32 tileYQ12;
    s32 spawnX;
    s32 tileDelta;
    s32 spawnY;
    s32 tileXQ12;

    spell_effect_base_init(effect, (s32)sourceRef, 0, (s32)targetRef, (s32)spellDef, 2, 1);
    *(void **)effect = g_damage_spell_vtable;
    *(s32 *)(effect + DAMAGE_SPELL_RANGE) = DAMAGE_SPELL_DEFAULT_RANGE;
    *(s32 *)(effect + DAMAGE_SPELL_SPREAD) = 0;
    *(u8 *)(effect + DAMAGE_SPELL_FLAG) = 0;
    *(s32 *)(effect + DAMAGE_SPELL_SOURCE_ID) = -1;
    array_u32_init((s32 *)(effect + DAMAGE_SPELL_EFFECT_LIST), 1);
    *(s32 *)(effect + 20) = spell_get_power(spellDef) + spell_type_cooldown(effect);
    tileXQ12 = *(u8 *)((u8 *)spellDef + 4) << 12;
    tileX = tileXQ12;
    tileYQ12 = *(u8 *)((u8 *)spellDef + 2) << 12;
    spawnX = tileXQ12;
    fx_copy(effect + DAMAGE_SPELL_POS_X, &spawnX);
    fx_sub(&tileDelta, &tileYQ12, &tileX);
    fx_div_by_whole(&spawnY, &tileDelta, spell_get_power(spellDef) + spell_type_cooldown(effect));
    fx_copy(effect + DAMAGE_SPELL_POS_Y, &spawnY);
    return effect;
}
void damage_spell_target_clear_variant(void);
void *effect_find_by_id(s32);
void int_vector_erase_at(void *, s32);
void array_u32_slot_00(void *);
void sim_spell_base_release(void *);
extern u8 g_damage_spell_vtable[];
void *effect_find_by_id();
#pragma thumb off
/* Non-deleting destructor (vtable slot 00) of a damage-spell target effect:
 * clears the target variant, releases the effect named by the source-id field
 * and every entry of the spawned-effect list, then destroys that list and the
 * base spell record — leaving the effect itself allocated, unlike slot_01.
 * NOTE (same execution): the teardown is the one sim_damage_spell_slot_01 runs
 * minus the final effect_free, so this slot is not byte-identical to it. The
 * sim_spell_base_release base release is a byte-identical twin of sim_spell_base_slot_00,
 * and int_vector_erase_at is the array_s32_erase_at variant used by the spawned list.
 */
void *sim_damage_spell_slot_00(void *spell) {
    void **spawnedEffect;
    void (**effectVtable)(void *);
    volatile s32 *spawnedCount = (volatile s32 *)((u8 *)spell + DAMAGE_SPELL_EFFECT_COUNT);
    *(void **)spell = g_damage_spell_vtable;
    damage_spell_target_clear_variant();
    spawnedEffect = effect_find_by_id(*(s32 *)((u8 *)spell + DAMAGE_SPELL_SOURCE_ID));
    if (spawnedEffect) {
        effectVtable = (void (**)(void *))*spawnedEffect;
        effectVtable[9](spawnedEffect);
    }
    if (*spawnedCount != 0) {
        do {
            int_vector_erase_at((u8 *)spell + DAMAGE_SPELL_EFFECT_LIST, *spawnedCount - 1);
            spawnedEffect = effect_find_by_id();
            if (spawnedEffect) {
                effectVtable = (void (**)(void *))*spawnedEffect;
                effectVtable[9](spawnedEffect);
            }
        } while (*spawnedCount != 0);
    }
    array_u32_slot_00((u8 *)spell + DAMAGE_SPELL_EFFECT_LIST);
    sim_spell_base_release(spell);
    return spell;
}
/* Deleting destructor (vtable slot DAMAGE_SPELL_SLOT_RELEASE) of a damage-spell
 * target: clears the target variant, releases the effect named by the source-id
 * field and every entry of the spawned-effect list at DAMAGE_SPELL_EFFECT_LIST,
 * then destroys that list and the base spell record before freeing the effect.
 * The two bare calls pass their argument implicitly in r0 (the spell for the
 * clear-variant helper, the just-erased effect id for effect_find_by_id).
 * NOTE (same execution): sim_damage_spell_slot_00 runs this same teardown but
 * omits the final effect_free, so it is not byte-identical to this slot; no
 * other spell's slot_01 destructor shares this damage-specific body. */
void *sim_damage_spell_slot_01(void *spell) {
    void **spawnedEffect;
    void (**effectVtable)(void *);
    volatile s32 *spawnedCount = (volatile s32 *)((u8 *)spell + DAMAGE_SPELL_EFFECT_COUNT);
    *(void **)spell = g_damage_spell_vtable;
    damage_spell_target_clear_variant();
    spawnedEffect = effect_find_by_id(*(s32 *)((u8 *)spell + DAMAGE_SPELL_SOURCE_ID));
    if (spawnedEffect) {
        effectVtable = (void (**)(void *))*spawnedEffect;
        effectVtable[9](spawnedEffect);
    }
    if (*spawnedCount != 0) {
        do {
            int_vector_erase_at((u8 *)spell + DAMAGE_SPELL_EFFECT_LIST, *spawnedCount - 1);
            spawnedEffect = effect_find_by_id();
            if (spawnedEffect) {
                effectVtable = (void (**)(void *))*spawnedEffect;
                effectVtable[9](spawnedEffect);
            }
        } while (*spawnedCount != 0);
    }
    array_u32_slot_00((u8 *)spell + DAMAGE_SPELL_EFFECT_LIST);
    sim_spell_base_release(spell);
    effect_free(spell);
    return spell;
}

/* Damage-spell per-tick update (vtable slot 02): resolves the entity at the spell's
 * queried tile and dispatches kind-specific visual effects — a tracked effect for
 * kinds 18/13, source/area bursts for kinds 31/23/22/25, and a plain source effect
 * for kinds 28/20/21. It also clips burst endpoints to the spell range with Q12
 * vector math. SAME EXECUTION: byte-identical to the original; cases 18 and 13
 * share the effect-create/track sequence with different effect kinds, and the
 * spell+44/45 pair is copied as a Vec2b to preserve the target's load order. */
void sim_damage_spell_slot_02(void *spell) {
    void *get_entity_at_queried_pos(void *);
    void *func_0205be04(void *, s32);
    s32 entity_has_visual_effect(void *, void *, s32);
    s32 effect_create_from_factory(s32, void *, s32 *);
    void damage_spell_spawn_source_effect(void *, s32);
    void entity_track_effect(void *, s32);
    s32 func_02002ad4(void *);
    s32 abs_i32(s32);
    s32 rng_get_context(void);
    s32 rng_next_scaled(s32, void *, s32, s32);
    s32 func_02016ba8(s32, void *, s32 *);
    s32 effect_create_from_factory_at_pos(s32, void *, s32 *);
    void *func_02016a00(s32);
    void func_020edc90(void *, s32);
    void func_02076988(void *, void *);
    s32 func_020f2bd4(s32, s32);
    void func_020f2bbc(void *, u8, u8);
    void func_020f27b8(void *);
    void vector2f_init_xy(void *, s32 *, s32 *);
    void func_0201479c(void *, void *);
    void *func_02004344(void *, s32 *);
    void func_0200dc08(void *, void *, void *);
    void func_0200f150(void *, void *, void *);
    void func_02010320(void *, void *, void *);
    void func_0200f2ac(void *, void *, void *);
    void func_0200fb40(void *, void *, s32);
    void effect_set_step_direct(void *, void *, s32);
    void *func_020873c4(void);
    s32 func_02087404(void *, void *);
    void *func_02087350(void *);
    extern s32 g_damage_spell_rng_state;
    void *targetEntity;
    u8 spellKind;
    s32 effectId;
    void *effectEntity;
    s32 spellRange;
    s32 deltaX;
    s32 deltaY;
    u16 manhattanDist;
    s32 tileMatches;
    void *queryEntity;
    PosB *queryPos;
    FxPos sp17c;
    FxPos sp170;
    FxPos sp164;
    FxPos sp158;
    FxPos sp14c;
    FxPos sp140;
    FxPos sp134;
    FxPos sp128;
    FxPos sp11c;
    FxPos sp110;
    FxPos sp104;
    FxPos spf8;
    FxPos spec;
    FxPos spe0;
    FxPos spd4;
    FxPos spc8;
    FxPos spbc;
    FxPos spb0;
    PosB spa8;
    PosB spa0;
    s32 sp9c;
    PosB sp94;
    PosB sp8c;
    PosB sp84;
    s32 sp80;
    PosB sp78;
    s32 sp74;
    PosB sp6c;
    s32 sp68;
    s32 sp64;
    s32 sp60;
    PosB sp58;
    void *new_var;
    s32 sp54;
    s32 sp50;
    s32 sp4c;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    s32 sp3c;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2c;
    s32 sp28;
    PosB sp20;
    s32 sp1c;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spc;
    s32 sp8;
    s32 sp4;
    Vec2b sp0;
    u8 wa;
    u8 wb;
    s32 count;
    s32 var_r10;
    s32 x;
    s32 y;
    targetEntity = get_entity_at_queried_pos(((u8 *)spell) + 24);
    spellKind = *((u8 *)(((char *)(*((void **)(((char *)spell) + 12)))) + 0));
    switch (spellKind) {
    case 18:
        if (targetEntity == 0) {
            return;
        }
        if (entity_has_visual_effect(spell, targetEntity, 7) != 0) {
            return;
        }
        sp74 = 0;
        effectId = effect_create_from_factory(7, ((u8 *)targetEntity) + 220, &sp74);
        if (effectId == (-1)) {
            return;
        }
        entity_track_effect(targetEntity, effectId);
        return;

    case 13:
        if (targetEntity == 0) {
            return;
        }
        if (entity_has_visual_effect(spell, targetEntity, 29) != 0) {
            return;
        }
        sp74 = 0;
        effectId = effect_create_from_factory(29, ((u8 *)targetEntity) + 220, &sp74);
        if (effectId == (-1)) {
            return;
        }
        entity_track_effect(targetEntity, effectId);
        return;

    case 28:
        if (targetEntity == 0) {
            return;
        }
        damage_spell_spawn_source_effect(spell, 22);
        return;

    case 31:
        if (targetEntity == 0) {
            return;
        }
        damage_spell_spawn_source_effect(spell, 26);
        count = rng_next_scaled(rng_get_context(), &g_damage_spell_rng_state, 125, 2) + 1;
        var_r10 = count - 1;
        if (count == 0) {
            return;
        }
        do {
            x = rng_next_scaled(rng_get_context(), &g_damage_spell_rng_state, 130, 61) - 30;
            y = rng_next_scaled(rng_get_context(), &g_damage_spell_rng_state, 131, 61) - 30;
            func_02076988(&sp6c, spell);
            func_0201479c(&sp110, &sp6c);
            sp68 = x << 12;
            sp64 = y << 12;
            vector2f_init_xy(&sp104, &sp68, &sp64);
            func_0200f2ac(&sp17c, &sp110, &sp104);
            sp60 = 0;
            effect_create_from_factory_at_pos(41, &sp17c, &sp60);
        } while ((var_r10--) != 0);
        return;

    case 23:
        if (targetEntity == 0) {
            return;
        }
        damage_spell_spawn_source_effect(spell, 16);
        sp74 = 0;
        effectId = effect_create_from_factory(33, ((u8 *)spell) + 24, &sp74);
        effectEntity = (new_var = func_02016a00(effectId));
        if (effectEntity == 0) {
            return;
        }
        func_020edc90(((u8 *)spell) + 112, effectId);
        func_02076988(&sp58, spell);
        func_0201479c(&sp170, &sp58);
        func_020f2bd4((s32)(&spa8), (s32)func_0205be04(targetEntity, 0));
        func_02076988(&spa0, spell);
        spellRange = func_02002ad4(*((void **)(((char *)spell) + 12)));
        deltaX = abs_i32(spa8.x - spa0.x);
        deltaY = abs_i32(spa8.y - spa0.y);
        manhattanDist = deltaX + deltaY;
        if (spellRange < manhattanDist) {
            sp54 = spa0.x << 12;
            sp50 = spa0.y << 12;
            vector2f_init_xy(&sp164, &sp54, &sp50);
            sp4c = spa8.x << 12;
            sp48 = spa8.y << 12;
            vector2f_init_xy(&sp158, &sp4c, &sp48);
            sp44 = spellRange << 12;
            sp40 = manhattanDist << 12;
            func_0200dc08(&sp9c, &sp44, &sp40);
            func_0200f150(&spf8, &sp164, &sp158);
            func_02010320(&spec, &spf8, &sp9c);
            func_0200f2ac(&sp14c, &sp158, &spec);
            func_020f2bbc(&sp94, (u8)(sp14c.x >> 12), (u8)(sp14c.y >> 12));
            func_0201479c(&spe0, &sp94);
            sp14 = spe0.x;
            func_02004344(&sp170.x, &sp14);
            sp18 = spe0.y;
            func_02004344(&sp170.y, &sp18);
        }
        func_0200fb40(effectEntity, &sp170, *((s32 *)(((char *)spell) + 108)));
        return;

    case 22:
        if (targetEntity == 0) {
            return;
        }
        damage_spell_spawn_source_effect(spell, 15);
        sp74 = 0;
        effectId = effect_create_from_factory(25, ((u8 *)spell) + 24, &sp74);
        effectEntity = func_02016a00(effectId);
        if (effectEntity == 0) {
            return;
        }
        func_020edc90(((u8 *)spell) + 112, effectId);
        func_020f2bd4((s32)(&sp8c), (s32)func_0205be04(targetEntity, 0));
        func_020f2bbc(&sp84, 0, 0);
        func_020f27b8(&sp140);
        sp0 = *(Vec2b *)((u8 *)spell + 44);
        tileMatches = func_02087404(&sp0, func_020873c4()) == 0;
        if (tileMatches != 0) {
            queryEntity = func_02087350(&sp0);
            if (queryEntity != 0) {
                queryPos = (PosB *)func_0205be04(queryEntity, 0);
                sp84.x = queryPos->x;
                sp84.y = queryPos->y;
            }
        }
        func_0201479c(&spd4, &sp84);
        spc = spd4.x;
        func_02004344(&sp140.x, &spc);
        sp10 = spd4.y;
        func_02004344(&sp140.y, &sp10);
        spellRange = func_02002ad4(*((void **)(((char *)spell) + 12)));
        deltaX = abs_i32(sp8c.x - sp84.x);
        deltaY = abs_i32(sp8c.y - sp84.y);
        manhattanDist = deltaX + deltaY;
        if (spellRange < manhattanDist) {
            sp3c = sp84.x << 12;
            sp38 = sp84.y << 12;
            vector2f_init_xy(&sp134, &sp3c, &sp38);
            sp34 = sp8c.x << 12;
            sp30 = sp8c.y << 12;
            vector2f_init_xy(&sp128, &sp34, &sp30);
            sp2c = spellRange << 12;
            sp28 = manhattanDist << 12;
            func_0200dc08(&sp80, &sp2c, &sp28);
            func_0200f150(&spc8, &sp134, &sp128);
            func_02010320(&spbc, &spc8, &sp80);
            func_0200f2ac(&sp11c, &sp128, &spbc);
            func_020f2bbc(&sp78, (u8)(sp11c.x >> 12), (u8)(sp11c.y >> 12));
            func_0201479c(&spb0, &sp78);
            sp4 = spb0.x;
            func_02004344(&sp140.x, &sp4);
            sp8 = spb0.y;
            func_02004344(&sp140.y, &sp8);
        }
        effect_set_step_direct(effectEntity, &sp140, *((s32 *)(((char *)spell) + 108)));
        return;

    case 25:
        if (targetEntity == 0) {
            return;
        }
        damage_spell_spawn_source_effect(spell, 18);
        func_02076988(&sp20, spell);
        sp1c = 0;
        effectId = func_02016ba8(35, &sp20, &sp1c);
        if (effectId == (-1)) {
            return;
        }
        func_020edc90(((u8 *)spell) + 112, effectId);
        return;

    case 20:
        if (targetEntity == 0) {
            return;
        }
        damage_spell_spawn_source_effect(spell, 13);
        return;

    case 21:
        if (targetEntity == 0) {
            return;
        }
        damage_spell_spawn_source_effect(spell, 14);
        return;
    }
}

/* Copies a spell's query tile (the tagged ByteBoardPos at +SPELL_QUERY_TILE) into
 * outTile through copy_byte_board_pos. NOTE (same execution):
 * harvest_cmd_copy_action_pos is the same two-argument copy_byte_board_pos wrapper
 * but reads the action pos at +28; no function runs this exact body. */
void copy_spell_target_pos(M2C_UNK outTile, s32 spell) {
    M2C_UNK copy_byte_board_pos(M2C_UNK, s32);
    copy_byte_board_pos(outTile, spell + SPELL_QUERY_TILE);
}

/* Creates the damage-spell effect registered on a target tile: allocates it,
 * seeds the base spell record via sim_damage_spell_construct, then fills in
 * range/spread and the damage vector from the spell-stat descriptor. Returns
 * the new effect's id.
 * SAME EXECUTION: no byte-identical twin exists. The sibling constructors
 * damage_spell_target_create_variant and damage_spell_target_create_variant_with_kind skip or vary these range/spread and damage
 * steps, so they are not interchangeable with this one. */
s32 damage_spell_target_create(M2C_UNK sourceRef, M2C_UNK targetRef, void *spellDef) {
    s32 spell_get_power(void *);
    M2C_UNK fx_copy(s32, s32 *);
    M2C_UNK fx_div_by_whole(s32 *, s32 *, s32);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 sim_damage_spell_construct(s32, M2C_UNK, M2C_UNK, void *);
    M2C_UNK damage_spell_target_init_damage_accum(s32, u8, u16);
    s32 spell_type_cooldown(s32);
    extern M2C_UNK g_damage_spell_rng_state;
    s32 rangeQ12;
    s32 spreadDeltaQ12;
    s32 spread;
    s32 effect;
    s32 cooldown;
    s32 spellEffect;
    u8 damageKind;
    u8 rangeTiles;
    u8 spreadTiles;

    rangeTiles = M2C_FIELD(spellDef, u8 *, SPELL_STAT_RANGE);
    spreadTiles = M2C_FIELD(spellDef, u8 *, SPELL_STAT_SPREAD);
    effect = effect_alloc(DAMAGE_SPELL_TARGET_EFFECT_SIZE, &g_damage_spell_rng_state, DAMAGE_SPELL_TARGET_EFFECT_ID);
    spellEffect = effect;
    if (spellEffect != 0) {
        spellEffect = sim_damage_spell_construct(effect, sourceRef, targetRef, spellDef);
    }
    cooldown = spell_type_cooldown(spellEffect);
    rangeQ12 = rangeTiles << 12;
    fx_copy(spellEffect + DAMAGE_SPELL_RANGE, &rangeQ12);
    if ((u32)spreadTiles <= 100U) {
        spreadDeltaQ12 = (spreadTiles - rangeTiles) << 12;
        fx_div_by_whole(&spread, &spreadDeltaQ12, cooldown + spell_get_power(spellDef));
        fx_copy(spellEffect + DAMAGE_SPELL_SPREAD, &spread);
    }
    damageKind = M2C_FIELD(spellDef, u8 *, SPELL_STAT_DAMAGE_KIND);
    damage_spell_target_init_damage_accum(spellEffect, damageKind, (u16)(cooldown + spell_get_power(spellDef)));
    return spellEffect;
}

/* Creates a variant damage-spell target for the given source/target refs and spell
 * descriptor, then seeds its damage accumulator from the descriptor's
 * SPELL_STAT_DAMAGE_KIND byte and the spell's power plus cooldown. NOTE (same
 * execution): damage_spell_target_create installs the same accumulator on its own
 * freshly allocated target, so the init tail is shared; the creation path differs. */
s32 damage_spell_target_create_variant_with_kind(s32 sourceRef, s32 targetRef, void *spellDef) {
    s32 spell_get_power(void *);
    s32 damage_spell_target_create_variant();
    M2C_UNK damage_spell_target_init_damage_accum(s32, u8, u16);
    s32 spell_type_cooldown(s32);
    s32 power;
    s32 spellEffect;
    u8 damageKind;

    spellEffect = damage_spell_target_create_variant();
    damageKind = M2C_FIELD(spellDef, u8 *, SPELL_STAT_DAMAGE_KIND);
    power = spell_get_power(spellDef);
    damage_spell_target_init_damage_accum(spellEffect, damageKind, (u16)(power + spell_type_cooldown(spellEffect)));
    return spellEffect;
}

#pragma opt_propagation off
/* Creates the damage-spell effect for the spell types that do not add a
 * damage-kind vector (query types 13/23/25/28/31): allocates the 136-byte
 * effect, seeds the base spell record via sim_damage_spell_construct, writes the
 * Q12 range and, unless the range byte is the 255 sentinel, the Q12 spread from
 * the cast descriptor's range/spread tiles.  Returns the new effect id.
 * SAME EXECUTION: no byte-identical twin exists.  damage_spell_target_create
 * shares the allocate -> construct -> range/spread skeleton but gates spread on
 * spreadTiles <= 100 and also installs the damage-kind vector; damage_spell_target_create_variant_with_kind is
 * the thin wrapper that installs that vector on top of this constructor. */
s32 damage_spell_target_create_variant(M2C_UNK sourceRef, M2C_UNK targetRef, void *spellDef) {
    s32 spell_get_power(void *);
    M2C_UNK fx_copy(s32, s32 *);
    M2C_UNK fx_div_by_whole(s32 *, s32 *, s32);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 sim_damage_spell_construct(s32, M2C_UNK, M2C_UNK, void *);
    s32 spell_type_cooldown(s32);
    extern M2C_UNK g_damage_spell_rng_state;
    s32 rangeQ12;
    s32 spreadDeltaQ12;
    s32 spread;
    s32 effect;
    s32 power;
    s32 spellEffect;
    s32 rangeTiles;
    s32 spreadTiles;
    M2C_UNK *effectPool;
    M2C_UNK allocSize;

    effectPool = &g_damage_spell_rng_state;
    allocSize = DAMAGE_SPELL_TARGET_EFFECT_SIZE;
    effect = effect_alloc(allocSize, effectPool, DAMAGE_SPELL_VARIANT_EFFECT_ID);
    spellEffect = effect;
    if (spellEffect != 0) {
        spellEffect = sim_damage_spell_construct(effect, sourceRef, targetRef, spellDef);
    }
    rangeTiles = M2C_FIELD(spellDef, u8 *, SPELL_STAT_RANGE);
    spreadTiles = M2C_FIELD(spellDef, u8 *, SPELL_STAT_SPREAD);
    rangeQ12 = rangeTiles << 12;
    fx_copy(spellEffect + DAMAGE_SPELL_RANGE, &rangeQ12);
    if (M2C_FIELD(spellDef, u8 *, SPELL_STAT_RANGE) != SPELL_STAT_RANGE_UNSET) {
        spreadDeltaQ12 = (spreadTiles - rangeTiles) << 12;
        power = spell_get_power(spellDef);
        fx_div_by_whole(&spread, &spreadDeltaQ12, power + spell_type_cooldown(spellEffect));
        fx_copy(spellEffect + DAMAGE_SPELL_SPREAD, &spread);
    }
    return spellEffect;
}
#pragma opt_propagation reset
/* Seeds a damage-spell target's per-tick damage accumulator: marks the damage
 * flag active, zeroes the accumulator and installs the Q12 damage rate
 * Q12(damageKind) / (power + cooldown). SAME EXECUTION: no byte-identical twin;
 * the other damage-spell target helpers touch different fields (+28 variant,
 * +100/+104 spawn position), so this init cannot be shared with theirs. */
M2C_UNK damage_spell_target_init_damage_accum(s32 spellEffect, u8 damageKind, u16 powerPlusCooldown) {
    s32 damageKindQ12;
    s32 damageRate;

    *(u8 *)(spellEffect + DAMAGE_SPELL_FLAG) = 1;
    *(s32 *)(spellEffect + DAMAGE_SPELL_DAMAGE_ACCUM) = 0;
    damageKindQ12 = (s32)damageKind << 12;
    fx_div_by_whole(&damageRate, &damageKindQ12, (s32)powerPlusCooldown);
    fx_copy(spellEffect + DAMAGE_SPELL_DAMAGE_RATE, &damageRate);
}

/* Vtable slot 04 of the damage spell: always report 1 so the spell's board
 * query tile stays registered for target lookup. A damage spell has no shared
 * substate countdown that could freeze it, unlike the other spell types, whose
 * slot_04 returns 1 only while SPELL_SUBSTATE == -1.
 * NOTE (same execution): a damage spell answers this query the same way in
 * every frame. */
s32 sim_damage_spell_slot_04(void) {
    return 1;
}

/* Spell slot_05 update. mode 1 clears the target's damage flag (unit+560); mode 0,
 * if the target is in range, spawns the effect tied to the spell type
 * (25->35, 20->55, 21->32, 28->38), tracks it on the entity for types 21/28 and
 * stores the spell-type cooldown (spell_type_cooldown) into the target's damage flag.
 * Always forwards to the base slot_05 handler.
 * NOTE (same execution): no exact twin of this updater exists. In the spell
 * slot_05 family sim_e_attack_spell_slot_05 / sim_forrest_spell_slot_05 are
 * identical tail-calls to sim_spell_base_slot_05, and sim_hot_wire_spell_slot_05
 * / sim_tracking_spell_slot_05 have byte-identical bodies. */
void sim_damage_spell_slot_05(void *spell, s32 mode, void *unit, s32 arg3) {
    void *get_unit_board_pos(void *, s32);
    s32 copy_byte_board_pos(M2C_UNK, s32);
    s32 spell_target_in_range(void *, void *);
    s32 effect_create_from_factory(s32, void *, s32 *);
    void func_020edc90(void *, s32);
    void entity_track_effect(void *, s32);
    s32 spell_type_cooldown(s32);
    void sim_spell_base_slot_05(void *, s32, void *);
    struct {
        s32 effectParam;
        u8 targetPos[8];
    } local;
    s32 targetInRange;
    copy_byte_board_pos((M2C_UNK)local.targetPos, (s32)get_unit_board_pos(unit, 1));
    targetInRange = spell_target_in_range(spell, local.targetPos);
    if (mode != 0) {
        if (mode == 1)
            *(u8 *)((u8 *)unit + 560) = 0;
    } else {
        switch (*(u8 *)*(u32 *)((u8 *)spell + 12)) {
        case 25:
            if (targetInRange) {
                s32 effectId;
                local.effectParam = 0;
                effectId = effect_create_from_factory(35, (u8 *)unit + 220, &local.effectParam);
                if (effectId != -1)
                    func_020edc90((u8 *)spell + 112, effectId);
            }
            break;
        case 20:
            if (targetInRange) {
                s32 effectId;
                local.effectParam = 0;
                effectId = effect_create_from_factory(55, (u8 *)unit + 220, &local.effectParam);
                if (effectId != -1)
                    func_020edc90((u8 *)spell + 112, effectId);
            }
            break;
        case 21:
            if (targetInRange) {
                s32 effectId;
                local.effectParam = 0;
                effectId = effect_create_from_factory(32, (u8 *)unit + 220, &local.effectParam);
                if (effectId != -1) {
                    func_020edc90((u8 *)spell + 112, effectId);
                    entity_track_effect(unit, effectId);
                }
            }
            break;
        case 22:
        case 23:
        case 24:
        case 26:
        case 27:
            break;
        case 28:
            if (targetInRange) {
                s32 effectId;
                local.effectParam = 0;
                effectId = effect_create_from_factory(38, (u8 *)unit + 220, &local.effectParam);
                if (effectId != -1) {
                    func_020edc90((u8 *)spell + 112, effectId);
                    entity_track_effect(unit, effectId);
                }
            }
            break;
        default:
            break;
        }
        if (targetInRange)
            *(u8 *)((u8 *)unit + 560) = (u8)spell_type_cooldown((s32)spell);
    }
    sim_spell_base_slot_05(spell, mode, unit);
}

/* Slot 03 per-frame handler for damage spells. When the queried position holds a
 * directional-effect entity of a damage kind (type 0 or 1), it accumulates the
 * spell's damage FX and, for each selected unit that passes the spell's
 * target/range check and its own hit roll, subtracts the spell damage from that
 * unit's current HP (or spends one protection point), committing the new value
 * through sim_unit_value_update. Always finishes with sim_spell_base_slot_03.
 *
 * NOTE (same execution): this is the damage member of the sim_*_slot_03 spell
 * family. sim_heal_spell_slot_03, sim_e_attack_spell_slot_03,
 * sim_projectile_spell_slot_03, sim_forrest_spell_slot_03,
 * sim_tracking_spell_slot_03 and sim_teleport_spell_slot_03 share the slot-03
 * tick skeleton and all tail-call sim_spell_base_slot_03, but none of them is a
 * byte-identical twin of this damage loop. */
void sim_damage_spell_slot_03(void *spell) {
    void *get_entity_at_query_pos(void *);
    void *get_other_team_state(void *);
    void fx_accumulate(void *, void *, void *);
    s32 rng_get_context(void);
    s32 rng_next_scaled(s32, void *, s32, s32);
    void *get_selected_unit(void *);
    void *get_selected_unit_resource(void *);
    s32 team_state_contains_kind(void *, void *);
    s32 spell_damage_target_valid(void *, void *);
    void sim_unit_value_update(void *, u32);
    void sim_spell_base_slot_03(void *);
    extern M2C_UNK g_damage_spell_rng_state;
    struct Pair {
        u8 a, b;
    };
    struct {
        u8 sp0[4];
        u8 sp4[4];
        u8 sp8[4];
        u8 spC[4];
        u8 sp10[4];
        u8 sp14[4];
        u8 sp18[4];
    } s;
    void *dirEffect;
    s32 unitIndex;
    s32 value;
    void *targetUnit;
    s32 pairOffset;
    s32 hitRoll;
    void *rngState;
    u8 *targetEntity;
    u8 *entityResource;
    u8 *resourceData;
    u8 *targetList;
    unsigned int damageOffset;
    u32 currentHp;
    u32 newHp;
    targetEntity = get_entity_at_query_pos(((u8 *)spell) + SPELL_TARGET_POS);
    if (targetEntity != NULL) {
        entityResource = *((u8 **)(targetEntity + 224));
        resourceData = *((u8 **)(entityResource + 4));
        switch (resourceData[8]) {
        case 0:
        case 1:
            dirEffect = get_other_team_state(targetEntity + 228);
            if (dirEffect != NULL) {
                *((s32 *)&s.sp18[0]) = *((s32 *)((u8 *)spell + 96));
                fx_accumulate(s.sp14, (u8 *)spell + 92, s.sp18);
                unitIndex = 0;
                if (*((s32 *)((u8 *)spell + 64)) > 0) {
                    rngState = &g_damage_spell_rng_state;
                    pairOffset = unitIndex;
                    damageOffset = 100;
                    do {
                        value = rng_next_scaled(rng_get_context(), rngState, 457, 100) + 1;
                        hitRoll = value;
                        targetList = *((u8 **)((u8 *)spell + 60));
                        *(struct Pair *)s.sp0 = *(struct Pair *)(targetList + pairOffset);
                        targetUnit = get_selected_unit(s.sp0);
                        if (targetUnit != NULL)
                            if (team_state_contains_kind(dirEffect, get_selected_unit_resource(s.sp0)) == 0)
                                if (spell_damage_target_valid(spell, targetUnit) != 0)
                                    if ((u32)hitRoll <= (u32)(*((s32 *)((u8 *)spell + 80)) >> 12)) {
                                        currentHp = *((u16 *)((u8 *)targetUnit + 416));
                                        value = *((s32 *)((u8 *)spell + damageOffset)) >> 12;
                                        if (currentHp > value)
                                            newHp = (u16)(currentHp - value);
                                        else
                                            newHp = 0;
                                        if (*((u8 *)((u8 *)targetUnit + 560)) == 0)
                                            sim_unit_value_update(targetUnit, newHp);
                                        else
                                            *((u8 *)((u8 *)targetUnit + 560)) -= 1;
                                    }
                        unitIndex++;
                        pairOffset += 2;
                    } while (unitIndex < *((s32 *)((u8 *)spell + 64)));
                }
                *((s32 *)&s.sp10[0]) = *((s32 *)((u8 *)spell + 84));
                fx_accumulate(s.spC, (u8 *)spell + 80, s.sp10);
                *((s32 *)&s.sp8[0]) = *((s32 *)((u8 *)spell + 104));
                fx_accumulate(s.sp4, (u8 *)spell + 100, s.sp8);
            }
            break;
        default:
            break;
        }
    }
    sim_spell_base_slot_03(spell);
}

s32 spell_type_cooldown(s32 spellEffect) {
    /* The type is the u8 at +0 of the spell definition stored in SPELL_BASE_DEF;
       a type below SPELL_TYPE_COOLDOWN_BASE wraps the u32 subtraction and falls
       through to cooldown 0. */
    u32 typeMinusBase = *(u8 *)(*(u32 *)(spellEffect + SPELL_BASE_DEF)) - SPELL_TYPE_COOLDOWN_BASE;
    switch (typeMinusBase) {
    case SPELL_QUERY_TYPE_28 - SPELL_TYPE_COOLDOWN_BASE:
        return SPELL_COOLDOWN_LONG;
    case SPELL_QUERY_TYPE_31 - SPELL_TYPE_COOLDOWN_BASE:
        return SPELL_COOLDOWN_LONG;
    case SPELL_QUERY_TYPE_23 - SPELL_TYPE_COOLDOWN_BASE:
        return SPELL_COOLDOWN_LONG;
    case SPELL_QUERY_TYPE_22 - SPELL_TYPE_COOLDOWN_BASE:
        return SPELL_COOLDOWN_LONG;
    case SPELL_QUERY_TYPE_25 - SPELL_TYPE_COOLDOWN_BASE:
        return SPELL_COOLDOWN_SHORT;
    case SPELL_QUERY_TYPE_20 - SPELL_TYPE_COOLDOWN_BASE:
        return SPELL_COOLDOWN_MEDIUM;
    default:
        return SPELL_COOLDOWN_NONE;
    }
}
