/* 20 functions from 0x02076F94 to 0x02077F90 (main), found by ds-decomp. */
#include "common.h"

struct Func779ecPair {
    s32 a;
    s32 b;
};
static inline struct Func779ecPair func_020779ec_pair(void *arg0) {
    struct Func779ecPair p;
    p.a = 0;
    p.b = M2C_FIELD(arg0, s32 *, 80);
    return p;
}

static inline void func_020779ec_helper(void *arg0, s32 state) {
    void spell_impact_tile_from_range(void);
    void board_line_rasterize_tiles(void *, void *, void *);
    void sim_forrest_spell_spawn_effects(void *);
    void add_byte_board_pos(void *, void *, void *);
    s32 sim_forrest_spell_validate_target(void *, void *);
    M2C_UNK copy_byte_board_pos(void *, M2C_UNK);
    void forrest_spell_tile_sim_event_post(M2C_UNK, M2C_UNK);
    s32 ms_to_frames(s32);
    void array_vector2u8_pop_front(M2C_UNK, M2C_UNK);
    void *effect_find_by_id(s32);
    s32 collect_positions_of_tile_type_near_pos(void *, s32, void *, u8);
    void sim_forrest_spell_prune_targets(void *);
    extern u8 data_0214a860[];

    u8 sp40[8];
    u8 sp38[8];
    u8 sp30[8];
    u8 sp28[8];
    u8 sp20[8];
    u8 sp18[8];
    u8 sp10[8];
    u8 sp8[8];
    u8 sp0[8];
    void *obj;
    s32 idx;
    void *entry;
    void *src;

    switch (state) {
    case 0:
        spell_impact_tile_from_range();
        board_line_rasterize_tiles((u8 *)arg0 + 100, (u8 *)arg0 + 84, (u8 *)arg0 + 92);
        sim_forrest_spell_spawn_effects(arg0);
        M2C_FIELD(arg0, s32 *, 80) = 1;
        M2C_FIELD(arg0, s32 *, 132) = 0;
        M2C_FIELD(arg0, s32 *, 128) = 1;
        break;

    case 1:
        if (M2C_FIELD(arg0, s32 *, 108) != 0) {
            M2C_FIELD(arg0, s32 *, 128)--;
            if (M2C_FIELD(arg0, s32 *, 128) == 0) {
                if ((u32)M2C_FIELD(arg0, u32 *, 132) < 4) {
                    M2C_FIELD(arg0, s32 *, 128) = 1;
                    idx = M2C_FIELD(arg0, s32 *, 132);
                    entry = data_0214a860 + idx * 8;
                    src = M2C_FIELD(arg0, void **, 104);
                    M2C_FIELD(arg0, s32 *, 132) = idx + 1;
                    add_byte_board_pos(sp40, src, entry);
                    if (sim_forrest_spell_validate_target(arg0, sp40) == 0) {
                        M2C_FIELD(arg0, s32 *, 128) = 1;
                    } else {
                        copy_byte_board_pos(sp28, (M2C_UNK)sp40);
                        forrest_spell_tile_sim_event_post((M2C_UNK)arg0, (M2C_UNK)sp28);
                        M2C_FIELD(arg0, s32 *, 128) = ms_to_frames(50);
                    }
                } else {
                    M2C_FIELD(arg0, s32 *, 132) = 0;
                    M2C_FIELD(arg0, s32 *, 128) = 1;
                    array_vector2u8_pop_front((M2C_UNK)sp20, (M2C_UNK)((u8 *)arg0 + 100));
                }
            }
        } else {
            obj = effect_find_by_id(M2C_FIELD(arg0, s32 *, 140));
            if (obj != NULL) {
                (*(void (**)(void *))(*(s32 *)obj + 36))(obj);
            }
            M2C_FIELD(arg0, s32 *, 140) = -1;
            M2C_FIELD(arg0, s32 *, 20) = 0;
        }
        break;

    case 2:
        spell_impact_tile_from_range();
        sim_forrest_spell_spawn_effects(arg0);
        collect_positions_of_tile_type_near_pos((u8 *)arg0 + 100, 0, (u8 *)arg0 + 92, *(u8 *)(*(s32 *)((u8 *)arg0 + 12) + 7));
        sim_forrest_spell_prune_targets(arg0);
        M2C_FIELD(arg0, s32 *, 132) = 0;
        M2C_FIELD(arg0, s32 *, 128) = 1;
        M2C_FIELD(arg0, s32 *, 80) = 3;
        break;

    case 3:
        obj = effect_find_by_id(M2C_FIELD(arg0, s32 *, 136));
        if (obj != NULL && *(u8 *)((u8 *)obj + 123) != 0) {
            M2C_FIELD(arg0, s32 *, 80) = 4;
        }
        break;

    case 4:
        if (M2C_FIELD(arg0, s32 *, 108) != 0) {
            M2C_FIELD(arg0, s32 *, 128)--;
            if (M2C_FIELD(arg0, s32 *, 128) == 0) {
                if ((u32)M2C_FIELD(arg0, u32 *, 132) < 4) {
                    M2C_FIELD(arg0, s32 *, 128) = 1;
                    idx = M2C_FIELD(arg0, s32 *, 132);
                    entry = data_0214a860 + idx * 8;
                    src = M2C_FIELD(arg0, void **, 104);
                    M2C_FIELD(arg0, s32 *, 132) = idx + 1;
                    add_byte_board_pos(sp38, src, entry);
                    if (sim_forrest_spell_validate_target(arg0, sp38) == 0) {
                        M2C_FIELD(arg0, s32 *, 128) = 1;
                    } else {
                        copy_byte_board_pos(sp18, (M2C_UNK)sp38);
                        forrest_spell_tile_sim_event_post((M2C_UNK)arg0, (M2C_UNK)sp18);
                        M2C_FIELD(arg0, s32 *, 128) = ms_to_frames(50);
                    }
                } else {
                    M2C_FIELD(arg0, s32 *, 132) = 0;
                    M2C_FIELD(arg0, s32 *, 128) = 1;
                    array_vector2u8_pop_front((M2C_UNK)sp10, (M2C_UNK)((u8 *)arg0 + 100));
                }
            }
        } else {
            obj = effect_find_by_id(M2C_FIELD(arg0, s32 *, 140));
            if (obj != NULL) {
                (*(void (**)(void *))(*(s32 *)obj + 36))(obj);
            }
            M2C_FIELD(arg0, s32 *, 20) = 0;
        }
        break;

    case 5:
        spell_impact_tile_from_range();
        sim_forrest_spell_spawn_effects(arg0);
        if (collect_positions_of_tile_type_near_pos((u8 *)arg0 + 100, 0, (u8 *)arg0 + 92, *(u8 *)(*(s32 *)((u8 *)arg0 + 12) + 7)) != 0) {
            sim_forrest_spell_prune_targets(arg0);
        }
        M2C_FIELD(arg0, s32 *, 132) = 0;
        M2C_FIELD(arg0, s32 *, 128) = 1;
        M2C_FIELD(arg0, s32 *, 80) = 6;
        break;

    case 6:
        obj = effect_find_by_id(M2C_FIELD(arg0, s32 *, 136));
        if (obj != NULL && *(u8 *)((u8 *)obj + 123) != 0) {
            M2C_FIELD(arg0, s32 *, 80) = 7;
        }
        break;

    case 7:
        if (M2C_FIELD(arg0, s32 *, 108) != 0) {
            M2C_FIELD(arg0, s32 *, 128)--;
            if (M2C_FIELD(arg0, s32 *, 128) == 0) {
                if ((u32)M2C_FIELD(arg0, u32 *, 132) < 4) {
                    M2C_FIELD(arg0, s32 *, 128) = 1;
                    idx = M2C_FIELD(arg0, s32 *, 132);
                    entry = data_0214a860 + idx * 8;
                    src = M2C_FIELD(arg0, void **, 104);
                    M2C_FIELD(arg0, s32 *, 132) = idx + 1;
                    add_byte_board_pos(sp30, src, entry);
                    if (sim_forrest_spell_validate_target(arg0, sp30) != 0) {
                        copy_byte_board_pos(sp8, (M2C_UNK)sp30);
                        forrest_spell_tile_sim_event_post((M2C_UNK)arg0, (M2C_UNK)sp8);
                        M2C_FIELD(arg0, s32 *, 128) = ms_to_frames(50);
                    }
                } else {
                    M2C_FIELD(arg0, s32 *, 132) = 0;
                    M2C_FIELD(arg0, s32 *, 128) = 1;
                    array_vector2u8_pop_front((M2C_UNK)sp0, (M2C_UNK)((u8 *)arg0 + 100));
                }
            }
        } else {
            obj = effect_find_by_id(M2C_FIELD(arg0, s32 *, 140));
            if (obj != NULL) {
                (*(void (**)(void *))(*(s32 *)obj + 36))(obj);
            }
            M2C_FIELD(arg0, s32 *, 20) = 0;
        }
        break;
    }
}

static inline BOOL func_020775f0_compare(void *a, void *b) {
    s32 same_unit_ref(void *, void *);
    return same_unit_ref(a, b) == 0;
}

/* Check whether a candidate unit is a valid damage-spell target: it must lie in the
 * caster's range, and once the spell's validation flag is set it must not share a
 * parent ref. Area modes then require it within the spell radius of the query tile
 * (mode 3) or of the entity at the target position (other modes). NOTE (same
 * execution): no other function runs this exact validation; sim_damage_spell_slot_03
 * is its only caller. */
BOOL spell_damage_target_valid(void *spell, void *candidate, M2C_UNK arg2, M2C_UNK arg3) {
    M2C_UNK get_unit_board_pos(M2C_UNK, s32);
    M2C_UNK copy_byte_board_pos(void *, M2C_UNK);
    M2C_UNK spell_target_in_range(void *, void *);
    M2C_UNK has_distinct_parent_ref(M2C_UNK);
    M2C_UNK copy_spell_target_pos(void *, void *);
    M2C_UNK abs_i32(s32);
    M2C_UNK get_entity_at_queried_pos(void *);
    u8 targetTile[8], areaTile[8], entityTile[8];
    M2C_UNK t;
    s32 dx, dy, mode;
    t = get_unit_board_pos(candidate, 0);
    copy_byte_board_pos(targetTile, t);
    if (!spell_target_in_range(spell, targetTile))
        return 0;
    if (M2C_FIELD(spell, u8 *, DMG_SPELL_VALIDATE_TARGET) == 0)
        return 1;
    if (has_distinct_parent_ref(candidate) != 0)
        return 0;
    mode = M2C_FIELD(spell, s32 *, DMG_SPELL_TARGET_MODE);
    if (mode != DMG_TARGET_SINGLE_ALT) {
        if (mode != DMG_TARGET_SINGLE)
            goto check3;
    }
    return 1;
check3:
    if (mode == DMG_TARGET_QUERY_AREA) {
        copy_spell_target_pos(areaTile, spell);
        dx = abs_i32((s32)M2C_FIELD(areaTile, u8 *, 4) - (s32)M2C_FIELD(targetTile, u8 *, 4));
        dy = abs_i32((s32)M2C_FIELD(areaTile, u8 *, 5) - (s32)M2C_FIELD(targetTile, u8 *, 5));
        return (u16)(dx + dy) < (M2C_FIELD(spell, s32 *, DMG_SPELL_AOE_RANGE) >> FX_SHIFT);
    }
    t = get_entity_at_queried_pos((u8 *)spell + SPELL_TARGET_POS);
    if (t != 0) {
        t = get_unit_board_pos(t, 0);
        copy_byte_board_pos(entityTile, t);
        dx = abs_i32((s32)M2C_FIELD(entityTile, u8 *, 4) - (s32)M2C_FIELD(targetTile, u8 *, 4));
        dy = abs_i32((s32)M2C_FIELD(entityTile, u8 *, 5) - (s32)M2C_FIELD(targetTile, u8 *, 5));
        if ((u16)(dx + dy) < (M2C_FIELD(spell, s32 *, DMG_SPELL_AOE_RANGE) >> FX_SHIFT))
            return 1;
    }
    return 0;
}

/* Spawn a damage spell's source visual effect once: when no source id is cached,
 * create an effect of the given kind on the spell's target ref, cache its id and
 * start it through its FX_VT_PLAY vtable slot. NOTE (same execution): the
 * effect_create -> effect_find_by_id -> FX_VT_PLAY tail is the one
 * fire_ball_spawn_hit_effects runs for its follow-up effect. */
void damage_spell_spawn_source_effect(void *spell, s32 fxKind) {
    void *effect_find_by_id(s32);
    s32 effect_create(s32, void *);
    s32 effectId;
    void *sourceEffect;

    if (M2C_FIELD(spell, s32 *, DAMAGE_SPELL_SOURCE_ID) != -1) {
        return;
    }
    effectId = effect_create(fxKind, spell + SPELL_TARGET_REF);
    M2C_FIELD(spell, s32 *, DAMAGE_SPELL_SOURCE_ID) = effectId;
    sourceEffect = effect_find_by_id(effectId);
    if (sourceEffect == NULL) {
        return;
    }
    (*(void (**)(void *))(*(s32 *)sourceEffect + FX_VT_PLAY))(sourceEffect);
}

/*
 * Constructs an e_attack_spell effect: base-initialises it, installs the
 * sim_e_attack_spell_slot_* vtable, sets up the marker gfx list, caches the
 * current ref's query pair, and derives the fixed-point phase rate from the
 * spell's cast type and power.
 * NOTE (same execution): no byte-identical twin; sim_forrest_spell_init and sim_tracking_spell_init
 * share the base-init/vtable skeleton with different field layouts.
 */
void *sim_e_attack_spell_init(void *effect, M2C_UNK sourcePair, M2C_UNK targetPos, void *spell, s32 effectKind) {
    void *spell_get_power(s32);
    M2C_UNK fx_copy(void *, M2C_UNK *);
    M2C_UNK fx_div_by_whole(M2C_UNK *, s32 *, void *);
    u8 *get_current_ref();
    M2C_UNK gfx_list_init(void *, void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK sim_e_attack_spell_vtable;
    extern char empty_fx_desc;
    s32 scaledType;
    M2C_UNK phaseRate;
    volatile u8 *refPair;
    u8 queryX, queryY;

    spell_effect_base_init(effect, sourcePair, 1, targetPos, spell, 1, -1);
    M2C_FIELD(effect, M2C_UNK **, 0) = &sim_e_attack_spell_vtable;
    gfx_list_init((u8 *)effect + SPELL_MARKER_LIST, &empty_fx_desc, 58, 1);
    refPair = get_current_ref();
    queryX = refPair[0];
    queryY = refPair[1];
    M2C_FIELD(effect, u8 *, SPELL_QUERY_POS) = queryX;
    M2C_FIELD(effect, u8 *, SPELL_QUERY_POS_Y) = queryY;
    M2C_FIELD(effect, s32 *, SPELL_STATE) = 0;
    M2C_FIELD(effect, void **, SPELL_TIMER) = spell_get_power((s32)spell);
    M2C_FIELD(effect, s32 *, SPELL_FX_PHASE) = 0;
    M2C_FIELD(effect, u8 *, SPELL_CAST_TYPE) = M2C_FIELD(spell, u8 *, 7);
    M2C_FIELD(effect, s32 *, SPELL_EFFECT_KIND) = effectKind;
    scaledType = M2C_FIELD(effect, u8 *, SPELL_CAST_TYPE) << 12;
    fx_div_by_whole(&phaseRate, &scaledType, spell_get_power((s32)spell));
    fx_copy((u8 *)effect + SPELL_FX_RATE, &phaseRate);
    M2C_FIELD(effect, u8 *, SPELL_MARKER_FLAG) = (M2C_FIELD(spell, u8 *, 0) == 29);
    return effect;
}

/* Reset (vtable slot 0) for an e_attack_spell effect: drain the spawned
 * hit-effect ids back-to-front, hiding each marker's hit effect and freeing it,
 * clear the target variant, release the marker array and reinitialise the base
 * spell. NOTE (same execution): sim_e_attack_spell_slot_01 runs the identical
 * drain/release sequence; only that slot frees the effect itself at the end. */
void *sim_e_attack_spell_slot_00(void *effect) {
    M2C_UNK effect_free(s32);
    M2C_UNK spell_marker_release_hit_effect();
    M2C_UNK sim_spell_base_release(void *);
    M2C_UNK damage_spell_target_clear_variant(void *);
    M2C_UNK ptr_array_slot_00(void *);
    s32 array_s32_erase_at(void *, s32);
    extern M2C_UNK sim_e_attack_spell_vtable;
    s32 spawnedEffect;

    M2C_FIELD(effect, M2C_UNK **, 0) = &sim_e_attack_spell_vtable;
    if (M2C_FIELD(effect, s32 *, SPELL_EFFECT_COUNT) != 0) {
        do {
            spawnedEffect = array_s32_erase_at(effect + SPELL_MARKER_LIST, *(volatile s32 *)((s8 *)effect + SPELL_EFFECT_COUNT) - 1);
            if (spawnedEffect != 0) {
                spell_marker_release_hit_effect();
                effect_free(spawnedEffect);
            }
        } while (M2C_FIELD(effect, s32 *, SPELL_EFFECT_COUNT) != 0);
    }
    damage_spell_target_clear_variant(effect);
    ptr_array_slot_00(effect + SPELL_MARKER_LIST);
    sim_spell_base_release(effect);
    return effect;
}

/* Destructor (vtable slot 1) for an e_attack_spell effect: drain the spawned
 * hit-effect ids back-to-front, hiding each marker's hit effect and freeing it,
 * clear the target variant, release the marker array, reinitialise the base
 * spell and finally free the effect itself.
 * NOTE (same execution): sim_e_attack_spell_slot_00 runs the identical
 * drain/release sequence; only this slot frees the effect at the end. */
void *sim_e_attack_spell_slot_01(void *effect) {
    M2C_UNK effect_free(s32);
    M2C_UNK spell_marker_release_hit_effect();
    M2C_UNK sim_spell_base_release(void *);
    M2C_UNK damage_spell_target_clear_variant(void *);
    M2C_UNK ptr_array_slot_00(void *);
    s32 array_s32_erase_at(void *, s32);
    extern M2C_UNK sim_e_attack_spell_vtable;
    s32 spawnedEffect;

    M2C_FIELD(effect, M2C_UNK **, 0) = &sim_e_attack_spell_vtable;
    if (M2C_FIELD(effect, s32 *, SPELL_EFFECT_COUNT) != 0) {
        do {
            spawnedEffect = array_s32_erase_at(effect + SPELL_MARKER_LIST, *(volatile s32 *)((s8 *)effect + SPELL_EFFECT_COUNT) - 1);
            if (spawnedEffect != 0) {
                spell_marker_release_hit_effect();
                effect_free(spawnedEffect);
            }
        } while (M2C_FIELD(effect, s32 *, SPELL_EFFECT_COUNT) != 0);
    }
    damage_spell_target_clear_variant(effect);
    ptr_array_slot_00(effect + SPELL_MARKER_LIST);
    sim_spell_base_release(effect);
    effect_free((s32)effect);
    return effect;
}

/* Vtable slot 4 of the attack-spell effect: report whether the shared spell
 * substate is frozen (-1); a countdown or a finished spell (0) reports 0.
 * NOTE (same execution): byte-identical to sim_forrest_spell_slot_04,
 * sim_tracking_spell_is_frozen and the other sim_*_spell_slot_04 predicates. */
s32 sim_e_attack_spell_slot_04(void *spell) {
    if (M2C_FIELD(spell, s32 *, SPELL_SUBSTATE) == -1) {
        return 1;
    }
    return 0;
}

/* Vtable slot 5 for an e_attack_spell effect: no local work; forwards
 * (tail-call) to the shared spell-base slot_05 handler, which is currently
 * empty. NOTE (same execution): byte-identical to sim_forrest_spell_slot_05,
 * sim_projectile_spell_slot_05 and sim_teleport_spell_slot_05_forward_to_base. */
void sim_e_attack_spell_slot_05(void) {
    sim_spell_base_slot_05();
}

/* Per-tick state machine for an attack-spell cast: spawn the primary effect and
 * its ring of marker sprites, advance the fixed-point phase until it turns over,
 * place markers on the collected tiles, then tear the effect down. The teardown
 * in state 3 has the same execution as the equivalent blocks in the other
 * attack-spell slots: destroy through the effect's vtable slot at +36, clear the
 * hint on the queried entity, then zero the shared substate. */
void sim_e_attack_spell_slot_03(void *arg0) {
    M2C_UNK copy_spell_target_pos(void *, void *);
    void *spawn_effect_at_pos(void *, void *, void *);
    void *effect_find_by_id(s32);
    void spawn_spell_marker_burst(void *, void *, u32, s32);
    void fx_add(void *, void *, void *);
    void fx_accumulate(void *, void *, void *);
    s32 get_entity_at_queried_pos(void *);
    M2C_UNK pos_list_init(M2C_UNK *, M2C_UNK);
    void *get_selected_unit_resource(void *);
    void *collect_tiles_for_resource_type(void *, void *, void *, u32, void *);
    void spawn_attack_spell_tile_markers(void *, void *, void *);
    M2C_UNK stack_array_entity_ref_slot_00(M2C_UNK *);
    void refresh_attack_spell_effects(void *);
    void set_unit_hint_and_update(void *, s32);
    void sim_spell_base_slot_03(void *);
    extern void *g_field_manager;

    u8 posList[64];
    u8 targetTile[8];
    u8 spawnPos[8];
    s32 spawnArg;
    s32 phaseStep;
    u8 phaseAfter[4];
    s32 nextPhase;
    s32 stepCopy;
    u8 phaseCopy[4];
    void *unitResource;
    void *effect;
    s32 state;
    s32 entity;

    M2C_FIELD(arg0, s32 *, SPELL_TIMER)--;
    state = M2C_FIELD(arg0, s32 *, SPELL_STATE);
    if (state == 0)
        goto case_0;
    if (state == 1)
        goto case_1;
    if (state != 3)
        goto end;
    goto case_3;

case_0:
    copy_spell_target_pos(spawnPos, arg0);
    spawnArg = 0;
    M2C_FIELD(arg0, void **, SPELL_EFFECT_ID) = spawn_effect_at_pos(M2C_FIELD(arg0, void **, SPELL_EFFECT_KIND), spawnPos, &spawnArg);
    effect = effect_find_by_id((s32)M2C_FIELD(arg0, void **, SPELL_EFFECT_ID));
    if (effect != NULL) {
        spawn_spell_marker_burst(effect, (u8 *)arg0 + SPELL_TARGET_POS, M2C_FIELD(arg0, u8 *, SPELL_CAST_TYPE), M2C_FIELD(arg0, s32 *, SPELL_TIMER));
    }
    fx_add(&nextPhase, (u8 *)arg0 + SPELL_FX_PHASE, (u8 *)arg0 + SPELL_FX_RATE);
    if (nextPhase < 4096) {
        do {
            phaseStep = M2C_FIELD(arg0, s32 *, SPELL_FX_RATE);
            fx_accumulate(phaseAfter, (u8 *)arg0 + SPELL_FX_PHASE, &phaseStep);
            fx_add(&nextPhase, (u8 *)arg0 + SPELL_FX_PHASE, (u8 *)arg0 + SPELL_FX_RATE);
        } while (nextPhase < 4096);
    }
    M2C_FIELD(arg0, s32 *, SPELL_STATE) = 1;
    goto end;

case_1:
    stepCopy = M2C_FIELD(arg0, s32 *, SPELL_FX_RATE);
    fx_accumulate(phaseCopy, (u8 *)arg0 + SPELL_FX_PHASE, &stepCopy);
    if (get_entity_at_queried_pos((u8 *)arg0 + SPELL_TARGET_POS) != 0) {
        s32 typeCode = (M2C_FIELD(arg0, s32 *, SPELL_FX_PHASE) >> 12) & 255;
        if (typeCode != 0 && M2C_FIELD(arg0, u8 *, SPELL_LAST_TYPE) != typeCode) {
            pos_list_init(posList, 1);
            copy_spell_target_pos(targetTile, arg0);
            unitResource = get_selected_unit_resource((u8 *)arg0 + SPELL_TARGET_POS);
            unitResource = collect_tiles_for_resource_type(g_field_manager, posList, targetTile, typeCode, unitResource);
            spawn_attack_spell_tile_markers(arg0, unitResource, posList);
            M2C_FIELD(arg0, u8 *, SPELL_LAST_TYPE) = typeCode;
            stack_array_entity_ref_slot_00(posList);
        }
    } else {
        M2C_FIELD(arg0, s32 *, SPELL_TIMER) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, SPELL_TIMER) <= 0) {
        M2C_FIELD(arg0, s32 *, SPELL_STATE) = 3;
    }
    refresh_attack_spell_effects(arg0);
    goto end;

case_3:
    effect = effect_find_by_id((s32)M2C_FIELD(arg0, void **, SPELL_EFFECT_ID));
    if (effect != NULL) {
        (*(void (**)(void *))(*(s32 *)effect + 36))(effect);
    }
    entity = get_entity_at_queried_pos((u8 *)arg0 + SPELL_QUERY_POS);
    if (entity != 0) {
        set_unit_hint_and_update((void *)entity, 0);
    }
    M2C_FIELD(arg0, s32 *, SPELL_SUBSTATE) = 0;

end:
    sim_spell_base_slot_03(arg0);
}

/* Refreshes an attack spell's per-tile target markers: skips retired ones, applies a
 * spell-powered attack command to the selected unit under each untriggered marker
 * (which spawns its hit effect), and retires triggered markers once that unit is gone
 * or no longer has the attack action. The two selected-unit lookups and the two
 * spell_marker_retire calls have the same execution - only their guards differ. */
void refresh_attack_spell_effects(void *spell) {
    s32 spell_marker_is_retired(void *);
    s32 spell_marker_is_triggered(void *);
    void *spell_marker_get_tile_ref(void *);
    void *get_selected_unit(void *);
    void *spell_get_power(s32);
    void *attack_spell_create_attack_command(void *, void *);
    void sim_entity_set_queued_action(void *, void *, void *, s32);
    s32 unit_has_action_type(void *, s32);
    void spell_marker_trigger(void *);
    void spell_marker_retire(void *);
    extern char empty_fx_desc;
    s32 i = 0;
    void *marker;
    void *unit;

    for (; i < M2C_FIELD(spell, s32 *, SPELL_EFFECT_COUNT); i++) {
        marker = M2C_FIELD(spell, void ***, SPELL_EFFECT_ARRAY)[i];
        if (spell_marker_is_retired(marker) != 0) {
            continue;
        }
        if (spell_marker_is_triggered(marker) == 0) {
            unit = get_selected_unit(spell_marker_get_tile_ref(marker));
            if (unit != NULL) {
                sim_entity_set_queued_action(unit, attack_spell_create_attack_command(unit, spell_get_power(M2C_FIELD(spell, s32 *, ATTACK_SPELL_DEF))), &empty_fx_desc, ATTACK_SPELL_ACTION_CODE);
                spell_marker_trigger(marker);
            }
        } else {
            unit = get_selected_unit(spell_marker_get_tile_ref(marker));
            if (unit != NULL) {
                if (unit_has_action_type(unit, ATTACK_ACTION_TYPE) == 0) {
                    spell_marker_retire(marker);
                }
            } else {
                spell_marker_retire(marker);
            }
        }
    }
}

void spawn_attack_spell_tile_markers(void *spell, void *tileCount, void *tiles) {
    /* Add one marker effect per target tile of an attack spell. With no marker
     * spawned yet every tile is used; once the spell has markers, a tile is
     * only used when func_020775f0_compare finds it among the spell's existing
     * effects, so the same tile is not marked twice. A unit's resource type
     * picks the effect id: types 0-4 spawn id 274/308 and type 6 spawns 281/315
     * (type 3 is only accepted by the first loop). Both type branches and both
     * loops run the same effect_alloc -> spell_marker_init -> array_s32_push
     * sequence (same execution) with a different id and tile. */
    Vec2b *pos_list_get_ref_at(void *, s32);
    void *get_selected_unit(void *);
    void *effect_alloc(s32, void *, s32);
    void *spell_marker_init(void *, Vec2b);
    void *spell_marker_get_tile_ref(void *);
    s32 same_unit_ref(void *, void *);
    void array_s32_push(void *, void *);
    extern char empty_fx_desc;
    Vec2b tile, matchTile;
    s32 tileIdx = 0, effectIdx;
    void *entity, *resource;
    u8 resourceType;
    if (M2C_FIELD(spell, s32 *, SPELL_EFFECT_COUNT) == 0) {
        for (; tileIdx < (s32)tileCount; tileIdx++) {
            tile = *pos_list_get_ref_at(tiles, tileIdx);
            entity = get_selected_unit(&tile);
            if (entity) {
                resource = M2C_FIELD(M2C_FIELD(entity, void **, 352), void **, 8);
                resourceType = M2C_FIELD(resource, u8 *, SPELL_UNIT_RES_TYPE);
                if (M2C_FIELD(spell, u8 *, SPELL_MARKER_FLAG)) {
                    if (resourceType <= 4) {
                        resource = effect_alloc(8, &empty_fx_desc, 274);
                        if (resource)
                            resource = spell_marker_init(resource, tile);
                        array_s32_push((u8 *)spell + SPELL_MARKER_LIST, resource);
                    }
                } else if (resourceType == 6) {
                    resource = effect_alloc(8, &empty_fx_desc, 281);
                    if (resource)
                        resource = spell_marker_init(resource, tile);
                    array_s32_push((u8 *)spell + SPELL_MARKER_LIST, resource);
                }
            }
        }
    } else {
        for (; tileIdx < (s32)tileCount; tileIdx++) {
            matchTile = *pos_list_get_ref_at(tiles, tileIdx);
            for (effectIdx = 0; effectIdx < M2C_FIELD(spell, s32 *, SPELL_EFFECT_COUNT); effectIdx++) {
                entity = M2C_FIELD(spell, void ***, SPELL_EFFECT_ARRAY)[effectIdx];
                resource = spell_marker_get_tile_ref(entity);
                if (func_020775f0_compare(resource, &matchTile)) {
                    entity = get_selected_unit(&matchTile);
                    if (entity) {
                        resource = M2C_FIELD(M2C_FIELD(entity, void **, 352), void **, 8);
                        resourceType = M2C_FIELD(resource, u8 *, SPELL_UNIT_RES_TYPE);
                        if (M2C_FIELD(spell, u8 *, SPELL_MARKER_FLAG)) {
                            if (resourceType == 0 || resourceType == 1 || resourceType == 2 || resourceType == 4) {
                                resource = effect_alloc(8, &empty_fx_desc, 308);
                                if (resource)
                                    resource = spell_marker_init(resource, matchTile);
                                array_s32_push((u8 *)spell + SPELL_MARKER_LIST, resource);
                            }
                        } else if (resourceType == 6) {
                            resource = effect_alloc(8, &empty_fx_desc, 315);
                            if (resource)
                                resource = spell_marker_init(resource, matchTile);
                            array_s32_push((u8 *)spell + SPELL_MARKER_LIST, resource);
                        }
                    }
                    break;
                }
            }
        }
    }
}

/* Vtable slot 2 of an e_attack_spell effect, the cast-visual hook: a no-op for
 * this spell family, whose cast effect and marker ring are spawned from slot 03
 * state 0 instead. NOTE (same execution): byte-identical to every other empty
 * slot_02 vtable stub, e.g. command_base_slot_02 (main_02003F30.c) and
 * construct_structure_command_slot_02 (main_02005DD0.c). */
void sim_e_attack_spell_slot_02(void) {
}

/* Initialises a forest-spell effect: shares the spell-effect base, installs the
 * sim_forrest_spell_slot_* vtable, sets up the two line-corner vectors and the
 * candidate-tile array, and seeds the state from byte 0 of the spell definition
 * (10 -> 0, 11 -> 5, 12 -> 2). NOTE (same execution): no byte-identical twin;
 * sim_tracking_spell_init only shares the base-init/vtable skeleton, with a different kind
 * and field layout. */
void *sim_forrest_spell_init(void *effect, M2C_UNK sourcePair, M2C_UNK targetPos, u8 *spell) {
    M2C_UNK spell_effect_base_init(void *, M2C_UNK, M2C_UNK, M2C_UNK, u8 *, s32, s32);
    M2C_UNK array_vector2u8_init(void *, M2C_UNK);
    M2C_UNK vector2u8_init(void *);
    extern M2C_UNK sim_forrest_spell_vtable;
    u8 layoutByte;

    spell_effect_base_init(effect, sourcePair, 2, targetPos, spell, 1, -1);
    M2C_FIELD(effect, M2C_UNK **, 0) = &sim_forrest_spell_vtable;
    vector2u8_init(effect + FORREST_SPELL_RANGE_START);
    vector2u8_init(effect + FORREST_SPELL_RANGE_END);
    array_vector2u8_init(effect + SPELL_TARGET_TILES, 1);
    M2C_FIELD(effect, s32 *, FORREST_SPELL_TIMER) = 1;
    layoutByte = *spell;
    switch (layoutByte) { /* irregular */
    case 12:
        M2C_FIELD(effect, s32 *, FORREST_SPELL_STATE) = 2;
        break;
    case 10:
        M2C_FIELD(effect, s32 *, FORREST_SPELL_STATE) = 0;
        break;
    case 11:
        M2C_FIELD(effect, s32 *, FORREST_SPELL_STATE) = 5;
        break;
    }
    return effect;
}

/* Forest-spell release vtable slot 0: reinstall the forest-spell vtable, clear the
 * damage-spell target variant, destroy the primary cast effect, dispose of the
 * candidate-tile array and release the base spell, leaving the effect itself alive.
 * NOTE (same execution): identical to sim_forrest_spell_slot_01 apart from the final
 * effect_free; both share sim_spell_base_release as their base release tail.
 */
void *sim_forrest_spell_slot_00(void *spell) {
    void *effect_find_by_id(s32);
    M2C_UNK sim_spell_base_release(void *);
    M2C_UNK damage_spell_target_clear_variant(void *);
    M2C_UNK array_vector2u8_slot_00(void *);
    extern M2C_UNK sim_forrest_spell_vtable;
    void *primaryEffect;

    M2C_FIELD(spell, M2C_UNK **, FORREST_SPELL_VTABLE) = &sim_forrest_spell_vtable;
    damage_spell_target_clear_variant(spell);
    if (M2C_FIELD(spell, s32 *, SPELL_EFFECT_ID) != -1) {
        primaryEffect = effect_find_by_id(M2C_FIELD(spell, s32 *, SPELL_EFFECT_ID));
        if (primaryEffect != NULL) {
            (*(void (**)(void *))(*(s32 *)primaryEffect + EFFECT_VTABLE_DESTROY))(primaryEffect);
        }
    }
    array_vector2u8_slot_00(spell + SPELL_TARGET_TILES);
    sim_spell_base_release(spell);
    return spell;
}

/* Forest-spell destructor slot 1: reinstall the forest-spell vtable, clear the
 * damage-spell target variant, destroy the primary cast effect, dispose of the
 * candidate-tile array and release the base spell, then free the effect itself.
 * NOTE (same execution): sim_forrest_spell_slot_00 is the same body without the
 * final effect_free; both share sim_spell_base_release as their base release tail. */
void *sim_forrest_spell_slot_01(void *spell) {
    void *effect_find_by_id(s32);
    M2C_UNK effect_free(s32);
    M2C_UNK sim_spell_base_release(void *);
    M2C_UNK damage_spell_target_clear_variant(void *);
    M2C_UNK array_vector2u8_slot_00(void *);
    extern M2C_UNK sim_forrest_spell_vtable;
    void *primaryEffect;

    M2C_FIELD(spell, M2C_UNK **, FORREST_SPELL_VTABLE) = &sim_forrest_spell_vtable;
    damage_spell_target_clear_variant(spell);
    if (M2C_FIELD(spell, s32 *, SPELL_EFFECT_ID) != -1) {
        primaryEffect = effect_find_by_id(M2C_FIELD(spell, s32 *, SPELL_EFFECT_ID));
        if (primaryEffect != NULL) {
            (*(void (**)(void *))(*(s32 *)primaryEffect + EFFECT_VTABLE_DESTROY))(primaryEffect);
        }
    }
    array_vector2u8_slot_00(spell + SPELL_TARGET_TILES);
    sim_spell_base_release(spell);
    effect_free((s32)spell);
    return spell;
}

/* Forest-spell vtable slot 4 (m4), the query-flag getter: the simulation calls this
 * to decide whether to register the spell's board query tile for target lookup. It
 * returns 1 while the shared substate is -1 (no countdown running, the spell is
 * still active) and 0 once the substate leaves -1.
 * NOTE (same execution): this exact body is shared by sim_e_attack_spell_slot_04,
 * sim_hot_wire_spell_slot_04, sim_projectile_spell_slot_04,
 * sim_projectile_spell_fire_ball_slot_04, sim_projectile_spell_lightning_bolt_slot_04,
 * sim_projectile_spell_thunder_hammer_slot_04, sim_teleport_spell_is_frozen and
 * sim_tracking_spell_is_frozen. */
s32 sim_forrest_spell_slot_04(void *spell) {
    if (M2C_FIELD(spell, s32 *, SPELL_SUBSTATE) == -1) {
        return 1;
    }
    return 0;
}

void sim_forrest_spell_slot_05(void) {
    /* Forest-spell vtable slot 05 update: no per-spell work; forward to the
     * empty shared spell base slot_05 hook. NOTE (same execution):
     * sim_e_attack_spell_slot_05 has the same tail-call-only body. */
    sim_spell_base_slot_05();
}

#pragma peephole off
