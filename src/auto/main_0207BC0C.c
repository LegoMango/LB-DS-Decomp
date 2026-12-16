/* 18 functions from 0x0207BC0C to 0x0207CBD8 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u8 x, y;
} Position_0207bc0c;

/* Creates the type-specific simulation effect for a registered spell target and
 * stores the result in g_spell_target_pool at the target pair's first byte. The
 * caster ref is unused here; before dispatching, an entity at the target position
 * that belongs to another team gets its spell-kind tally bumped. spell[0] selects
 * the initializer: most branches also set a HUD icon, and the two heal branches set
 * suppressUnitRefresh so the selected unit's +553 flag is left alone.
 * NOTE (same execution): no byte-identical twin; the three spell_target_try_add_*
 * callers share a reserve/create/resolve skeleton, but this dispatcher is unique. */
void spell_target_create_effect(s32 casterRef, u8 *target, u8 *targetPos, u8 *spell) {
    void *get_entity_at_queried_pos(void *);
    M2C_UNK get_query_param_pair(void);
    int get_other_team_state(void *);
    void *sim_team_get_id(void);
    void bump_unit_spell_kind_tally(void *, void *);
    void *get_hud_context(void);
    void *get_selected_unit(void *);
    void *effect_alloc(u32, void *, u32);
    extern M2C_UNK g_spell_effect_alloc_tag;
    extern void *g_spell_target_pool;
    void *sim_stat_buf_spell_init(void *, M2C_UNK, M2C_UNK, u8 *);
    void *damage_spell_target_create_variant_with_kind(void *, void *, void *);
    void *damage_spell_target_create_variant(void *, void *, void *);
    void *sim_forrest_spell_init(void *, void *, void *, void *);
    void *sim_projectile_spell_thunder_hammer_init(void *, void *, void *, void *, int);
    void *sim_projectile_spell_fire_ball_init(void *, void *, void *, void *, int);
    void *sim_projectile_spell_lightning_bolt_init(void *, void *, void *, void *, int);
    void *sim_teleport_spell_init(void *, M2C_UNK, M2C_UNK, s32, s32);
    void *sim_hot_wire_spell_init(void *, void *, void *, void *, int);
    void *sim_tracking_spell_init(void *, M2C_UNK, M2C_UNK, s32, s32);
    void *sim_e_attack_spell_init(void *, void *, void *, void *, int);
    void *sim_heal_spell_init(void *, void *, void *, void *, int, int);
    void Hud_SetIconById(void *, Position_0207bc0c, int, int);
    void *effect = 0;
    void *entity;
    void *hud;
    u8 entityTeam;
    int spellType;
    int suppressUnitRefresh;
    entity = get_entity_at_queried_pos(targetPos);
    if (entity) {
        entityTeam = ((u8 *)entity)[SIM_ENT_TEAM_REF];
        if (entityTeam != *(u8 *)get_query_param_pair() && get_other_team_state(&entityTeam))
            bump_unit_spell_kind_tally(sim_team_get_id(), spell);
    }
    hud = get_hud_context();
    spellType = *spell;
    suppressUnitRefresh = 0;
    switch (spellType) {
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 17:
    case 19:
    case 24:
        effect = effect_alloc(88, &g_spell_effect_alloc_tag, 586);
        if (effect)
            effect = sim_stat_buf_spell_init(effect, target, targetPos, spell);
        Hud_SetIconById(hud, *(Position_0207bc0c *)targetPos, (u8)spellType, 0);
        break;
    case 18:
        effect = damage_spell_target_create_variant_with_kind(target, targetPos, spell);
        Hud_SetIconById(hud, *(Position_0207bc0c *)targetPos, (u8)spellType, 0);
        break;
    case 13:
        effect = damage_spell_target_create_variant(target, targetPos, spell);
        Hud_SetIconById(hud, *(Position_0207bc0c *)targetPos, (u8)spellType, 0);
        break;
    case 20:
    case 21:
    case 22:
        effect = damage_spell_target_create_variant_with_kind(target, targetPos, spell);
        Hud_SetIconById(hud, *(Position_0207bc0c *)targetPos, (u8)spellType, 0);
        break;
    case 23:
    case 25:
    case 28:
    case 31:
        effect = damage_spell_target_create_variant(target, targetPos, spell);
        Hud_SetIconById(hud, *(Position_0207bc0c *)targetPos, (u8)spellType, 0);
        break;
    case 10:
    case 11:
    case 12:
        effect = effect_alloc(144, &g_spell_effect_alloc_tag, 619);
        if (effect)
            effect = sim_forrest_spell_init(effect, target, targetPos, spell);
        Hud_SetIconById(hud, *(Position_0207bc0c *)targetPos, (u8)spellType, 0);
        break;
    case 16:
        effect = effect_alloc(120, &g_spell_effect_alloc_tag, 624);
        if (effect)
            effect = sim_projectile_spell_thunder_hammer_init(effect, target, targetPos, spell, 31);
        break;
    case 14:
        effect = effect_alloc(124, &g_spell_effect_alloc_tag, 628);
        if (effect)
            effect = sim_projectile_spell_fire_ball_init(effect, target, targetPos, spell, 46);
        break;
    case 15:
        effect = effect_alloc(116, &g_spell_effect_alloc_tag, 632);
        if (effect)
            effect = sim_projectile_spell_lightning_bolt_init(effect, target, targetPos, spell, 30);
        break;
    case 26:
        effect = effect_alloc(92, &g_spell_effect_alloc_tag, 636);
        if (effect)
            effect = sim_teleport_spell_init(effect, target, targetPos, (s32)spell, 36);
        Hud_SetIconById(hud, *(Position_0207bc0c *)targetPos, (u8)spellType, 0);
        break;
    case 32:
        effect = effect_alloc(100, &g_spell_effect_alloc_tag, 641);
        if (effect)
            effect = sim_hot_wire_spell_init(effect, target, targetPos, spell, 42);
        Hud_SetIconById(hud, *(Position_0207bc0c *)targetPos, (u8)spellType, 0);
        break;
    case 30:
        effect = effect_alloc(100, &g_spell_effect_alloc_tag, 646);
        if (effect)
            effect = sim_tracking_spell_init(effect, target, targetPos, (s32)spell, 40);
        Hud_SetIconById(hud, *(Position_0207bc0c *)targetPos, (u8)spellType, 0);
        break;
    case 29:
        effect = effect_alloc(148, &g_spell_effect_alloc_tag, 651);
        if (effect)
            effect = sim_e_attack_spell_init(effect, target, targetPos, spell, 39);
        Hud_SetIconById(hud, *(Position_0207bc0c *)targetPos, (u8)spellType, 0);
        break;
    case 27:
        effect = effect_alloc(148, &g_spell_effect_alloc_tag, 656);
        if (effect)
            effect = sim_e_attack_spell_init(effect, target, targetPos, spell, 37);
        Hud_SetIconById(hud, *(Position_0207bc0c *)targetPos, (u8)spellType, 0);
        break;
    case 2:
        effect = effect_alloc(112, &g_spell_effect_alloc_tag, 661);
        if (effect) {
            effect = sim_heal_spell_init(effect, target, targetPos, spell, 20, 1);
        }
        suppressUnitRefresh = 1;
        break;
    case 1:
        effect = effect_alloc(112, &g_spell_effect_alloc_tag, 666);
        if (effect) {
            effect = sim_heal_spell_init(effect, target, targetPos, spell, 0, 1);
        }
        suppressUnitRefresh = 1;
        break;
    case 3:
        effect = effect_alloc(112, &g_spell_effect_alloc_tag, 671);
        if (effect) {
            effect = sim_heal_spell_init(effect, target, targetPos, spell, 20, 0);
        }
        break;
    case 33:
    case 34:
        break;
    default:
        return;
    }
    ((void **)((void **)g_spell_target_pool)[2])[*target] = effect;
    entity = get_selected_unit(targetPos);
    if (entity && ((u8 *)*(void **)((u8 *)*(void **)((u8 *)entity + 352) + 8))[92] == 0 && !suppressUnitRefresh)
        ((u8 *)entity)[553] = 1;
}

/* Build a stat-buff spell's simulation effect: copy the caster/target refs and
 * spell definition into the shared effect base, install the stat-buff sim
 * vtable, then resolve and cache the buff's simulation tile.
 * NOTE (same execution): the type switch only picks a tile sub-kind/flag pair;
 * all cases share the same resolve-and-store path. */
/* Build a stat-buff spell's simulation effect: copy the caster/target refs and
 * spell definition into the shared effect base, install the stat-buff sim
 * vtable, then resolve and cache the buff's simulation tile.
 * NOTE (same execution): the type switch only picks a tile sub-kind/flag pair;
 * all cases share the same resolve-and-store path. */
void *sim_stat_buf_spell_init(void *effect, M2C_UNK casterRef, M2C_UNK targetPos, u8 *spellDef) {
    M2C_UNK ms_to_frames(s32);
    M2C_UNK spell_effect_base_init(void *, M2C_UNK, s32, M2C_UNK, s32, s32, s32);
    M2C_UNK stat_buff_resolve_target_tile(void *, void *, s32, s32, s32);
    extern M2C_UNK stat_buf_spell_vtable;
    extern M2C_UNK g_magic_influence_pool;
    u8 targetTile[2];
    s32 tileKind;
    s32 specialFlag;

    spell_effect_base_init(effect, casterRef, 8, targetPos, (s32)spellDef, 1, ms_to_frames(10000));
    *((void **)effect) = &stat_buf_spell_vtable;
    tileKind = STAT_BUFF_TILE_KIND_FALLBACK;
    specialFlag = 0;
    switch (*spellDef) {
    case 4:
    case 5:
    case 24:
        tileKind = STAT_BUFF_TILE_KIND_0;
        specialFlag = STAT_BUFF_TILE_FLAG_SPECIAL;
        break;
    case 6:
    case 7:
        tileKind = STAT_BUFF_TILE_KIND_1;
        specialFlag = STAT_BUFF_TILE_FLAG_SPECIAL;
        break;
    case 8:
    case 9:
        tileKind = STAT_BUFF_TILE_KIND_2;
        specialFlag = STAT_BUFF_TILE_FLAG_SPECIAL;
        break;
    case 19:
        tileKind = STAT_BUFF_TILE_KIND_3;
        specialFlag = STAT_BUFF_TILE_FLAG_SPECIAL;
        break;
    case 17:
        tileKind = STAT_BUFF_TILE_KIND_4;
        specialFlag = STAT_BUFF_TILE_FLAG_SPECIAL;
        break;
    }
    stat_buff_resolve_target_tile(targetTile, *((void **)(&g_magic_influence_pool)), tileKind, specialFlag, *spellDef);
    ((u8 *)effect)[STAT_BUFF_SPELL_SIM_TILE] = targetTile[0];
    ((u8 *)effect)[STAT_BUFF_SPELL_SIM_TILE + 1] = targetTile[1];
    return effect;
}

M2C_UNK **sim_stat_buf_spell_slot_00(M2C_UNK **spell) {
    void *effect_find_by_id(s32);
    M2C_UNK magic_influence_release_at_ref(void *);
    extern M2C_UNK stat_buf_spell_vtable;
    void *visualEffect;

    /* Deleting destructor (vtable slot 00) for a stat-buff spell: restore the
     * stat-buff vtable, clear the damage-spell target variant, retire the sim
     * tile, destroy the cached visual effect through its vtable, then release
     * the shared spell base. NOTE (same execution): slot_01 runs the identical
     * restore/clear/retire/destroy/release sequence and only adds a final
     * effect_free(spell) call. */
    M2C_FIELD(spell, M2C_UNK **, 0) = &stat_buf_spell_vtable;
    damage_spell_target_clear_variant();
    magic_influence_release_at_ref((u8 *)spell + STAT_BUFF_SPELL_SIM_TILE);
    visualEffect = effect_find_by_id(M2C_FIELD(spell, s32 *, STAT_BUFF_SPELL_FX_ID));
    if (visualEffect != NULL) {
        (*(void (**)(void *))(*(s32 *)visualEffect + EFFECT_VTABLE_DESTROY))(visualEffect);
    }
    sim_spell_base_release(spell);
    return spell;
}

M2C_UNK **sim_stat_buf_spell_slot_01(M2C_UNK **spell) {
    void *effect_find_by_id(s32);
    M2C_UNK effect_free(void *);
    M2C_UNK magic_influence_release_at_ref(void *);
    extern M2C_UNK stat_buf_spell_vtable;
    void *visualEffect;

    /* Deleting destructor for a stat-buff spell: restore the stat-buff vtable, clear
     * the damage-spell target variant, retire the sim tile, destroy the cached
     * visual effect through its vtable, release the shared spell base and finally
     * free the spell. NOTE (same execution): slot_00 runs the identical
     * restore/clear/retire/destroy/release sequence; slot_01 only adds the final
     * effect_free(spell). */
    M2C_FIELD(spell, M2C_UNK **, 0) = &stat_buf_spell_vtable;
    damage_spell_target_clear_variant();
    magic_influence_release_at_ref((u8 *)spell + STAT_BUFF_SPELL_SIM_TILE);
    visualEffect = effect_find_by_id(M2C_FIELD(spell, s32 *, STAT_BUFF_SPELL_FX_ID));
    if (visualEffect != NULL) {
        (*(void (**)(void *))(*(s32 *)visualEffect + EFFECT_VTABLE_DESTROY))(visualEffect);
    }
    sim_spell_base_release(spell);
    effect_free(spell);
    return spell;
}

/* Slot 05 of the stat-buff spell simulation table: register (slot 0) or remove
 * (slot 1) the spell's simulation target tile on the target unit's marker
 * vector (+484) and set its redraw flag (+550). The update is skipped for
 * build-capable unit categories 7..19, except for buff type 17 on category 9.
 * NOTE (same execution): the two slot branches differ only in the helper they
 * call; both category switches repeat the same 7..19 range test, and the
 * trailing sim_spell_base_slot_05 call is an empty base slot. */
void sim_stat_buf_spell_slot_05(void *spell, s32 slot, void *unit) {
    M2C_UNK sim_unit_add_influence_ref(void *, void *);
    M2C_UNK sim_unit_remove_influence_ref(void *, void *);
    s32 isBuildKind0, isBuildKind1;
    u8 buffType, unitCategory;
    buffType = *M2C_FIELD(spell, u8 **, STAT_BUFF_SPELL_TYPE);
    switch (slot) {
    case 0:
        unitCategory = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
        switch (unitCategory) {
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
            isBuildKind0 = 1;
            break;
        default:
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            isBuildKind0 = 0;
            break;
        }
        if (isBuildKind0 == 0)
            goto addMarker;
        if (buffType == 17 && unitCategory == 9)
            goto addMarker;
        break;
    addMarker:
        sim_unit_add_influence_ref(unit, (u8 *)spell + STAT_BUFF_SPELL_SIM_TILE);
        break;
    case 1:
        unitCategory = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
        switch (unitCategory) {
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
            isBuildKind1 = 1;
            break;
        default:
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            isBuildKind1 = 0;
            break;
        }
        if (isBuildKind1 == 0)
            goto removeMarker;
        if (buffType == 17 && unitCategory == 9)
            goto removeMarker;
        break;
    removeMarker:
        sim_unit_remove_influence_ref(unit, (u8 *)spell + STAT_BUFF_SPELL_SIM_TILE);
        break;
    }
    sim_spell_base_slot_05(spell, slot, unit);
}

#pragma cplusplus on
/* Slot 02 of the stat-buff spell simulation table: map the spell's buff type to
 * a visual effect id, spawn that effect on the target tile and start it.
 * NOTE (same execution): every type case is the same spawn-and-cache path; only
 * the effect id differs, so no other function duplicates this whole body. */
extern "C" void sim_stat_buf_spell_spawn_effect(void *spell) {
    M2C_UNK effect_create(s32, void *);
    void *effect_find_by_id(M2C_UNK);
    u8 buffType;
    void *effect;
    struct VisualEffect {
        virtual void m0();
        virtual void m1();
        virtual void m2();
        virtual void m3();
        virtual void m4();
        virtual void m5();
        virtual void m6();
        virtual void m7();
        virtual void play();
        virtual void m9();
        virtual void play_at(Position_0207bc0c);
    };
    buffType = M2C_FIELD(M2C_FIELD(spell, void **, STAT_BUFF_SPELL_TYPE), u8 *, 0);
    switch (buffType) {
    case 4:
        M2C_FIELD(spell, void **, STAT_BUFF_SPELL_FX_ID) = (void **)effect_create(0, (u8 *)spell + STAT_BUFF_SPELL_TARGET_POS);
        break;
    case 5:
        M2C_FIELD(spell, void **, STAT_BUFF_SPELL_FX_ID) = (void **)effect_create(1, (u8 *)spell + STAT_BUFF_SPELL_TARGET_POS);
        break;
    case 6:
        M2C_FIELD(spell, void **, STAT_BUFF_SPELL_FX_ID) = (void **)effect_create(2, (u8 *)spell + STAT_BUFF_SPELL_TARGET_POS);
        break;
    case 7:
        M2C_FIELD(spell, void **, STAT_BUFF_SPELL_FX_ID) = (void **)effect_create(3, (u8 *)spell + STAT_BUFF_SPELL_TARGET_POS);
        break;
    case 8:
        M2C_FIELD(spell, void **, STAT_BUFF_SPELL_FX_ID) = (void **)effect_create(4, (u8 *)spell + STAT_BUFF_SPELL_TARGET_POS);
        break;
    case 9:
        M2C_FIELD(spell, void **, STAT_BUFF_SPELL_FX_ID) = (void **)effect_create(5, (u8 *)spell + STAT_BUFF_SPELL_TARGET_POS);
        break;
    case 19:
        M2C_FIELD(spell, void **, STAT_BUFF_SPELL_FX_ID) = (void **)effect_create(30, (u8 *)spell + STAT_BUFF_SPELL_TARGET_POS);
        break;
    case 17:
        M2C_FIELD(spell, void **, STAT_BUFF_SPELL_FX_ID) = (void **)effect_create(29, (u8 *)spell + STAT_BUFF_SPELL_TARGET_POS);
        break;
    case 24:
        M2C_FIELD(spell, void **, STAT_BUFF_SPELL_FX_ID) = (void **)effect_create(17, (u8 *)spell + STAT_BUFF_SPELL_TARGET_POS);
        break;
    }
    effect = effect_find_by_id((M2C_UNK)M2C_FIELD(spell, void **, STAT_BUFF_SPELL_FX_ID));
    if (!effect)
        return;
    {
        Position_0207bc0c targetTile;
        targetTile = *(Position_0207bc0c *)((u8 *)spell + STAT_BUFF_SPELL_TARGET_POS);
        ((VisualEffect *)effect)->play_at(targetTile);
        ((VisualEffect *)effect)->play();
    }
}
#pragma cplusplus off
void *sim_teleport_spell_init(void *effect, M2C_UNK casterRef, M2C_UNK targetPos, s32 spellDef, s32 factoryId) {
    M2C_UNK spell_effect_base_init(void *, M2C_UNK, s32, M2C_UNK, s32, s32, s32);
    extern M2C_UNK sim_teleport_spell_vtable;

    /* Build a teleport spell effect: fill the shared spell base with kind 9,
     * install the teleport slot vtable, start its state machine at 0 and cache the
     * caster's effect factory id. SAME EXECUTION: sim_tracking_spell_init and
     * sim_hot_wire_spell_init share this base-init/vtable-install opening with a
     * different kind, vtable and field layout. */
    spell_effect_base_init(effect, casterRef, TELEPORT_SPELL_KIND, targetPos, spellDef, 1, -1);
    M2C_FIELD(effect, M2C_UNK **, 0) = &sim_teleport_spell_vtable;
    M2C_FIELD(effect, s32 *, TELEPORT_SPELL_STATE) = 0;
    M2C_FIELD(effect, s32 *, TELEPORT_SPELL_FACTORY_ID) = factoryId;
    return effect;
}

M2C_UNK **sim_teleport_spell_slot_00(M2C_UNK **spell) {
    M2C_UNK sim_spell_base_release(M2C_UNK **);
    M2C_UNK damage_spell_target_clear_variant();
    extern M2C_UNK sim_teleport_spell_vtable;

    /* Non-deleting destructor (vtable slot 00) for a teleport spell: reinstall the
     * teleport vtable at +0, clear the shared damage-spell target variant and release
     * the spell base, returning the same effect pointer.
     * NOTE (same execution): sim_tracking_spell_slot_00 runs this identical chain with
     * the tracking vtable, and sim_teleport_spell_destroy (slot 01) is the same sequence
     * plus a closing effect_free. */
    *spell = &sim_teleport_spell_vtable;
    damage_spell_target_clear_variant();
    sim_spell_base_release(spell);
    return spell;
}

M2C_UNK **sim_teleport_spell_destroy(M2C_UNK **spell) {
    M2C_UNK effect_free(void *);
    extern M2C_UNK sim_teleport_spell_vtable;

    /* Deleting destructor installed in teleport-spell vtable slot 1: reinstall that vtable
     * at +0, clear the shared damage-spell target variant, release the base spell, then free
     * the effect block. NOTE (same execution): sim_tracking_spell_slot_01 is a byte-identical
     * twin with a different vtable; sim_teleport_spell_slot_00 and sim_tracking_spell_slot_00
     * run the same chain minus the final effect_free. */
    *spell = &sim_teleport_spell_vtable;
    damage_spell_target_clear_variant();
    sim_spell_base_release(spell);
    effect_free(spell);
    return spell;
}

/* Vtable slot 04 for a teleport spell: return 1 when the shared spell substate is
 * the frozen/idle value -1 (so the base tick leaves the effect dormant), else 0.
 * NOTE (same execution): byte-identical to sim_tracking_spell_is_frozen and to
 * sim_projectile_spell_thunder_hammer_slot_04 /
 * sim_projectile_spell_lightning_bolt_slot_04, which test this same field/value. */
s32 sim_teleport_spell_is_frozen(void *spell) {
    if (M2C_FIELD(spell, s32 *, SPELL_SUBSTATE) == SPELL_SUBSTATE_FROZEN) {
        return 1;
    }
    return 0;
}

void sim_teleport_spell_slot_05_forward_to_base(void *spell, s32 mode, void *unit) {
    M2C_UNK sim_spell_base_slot_05(void *spell, s32 mode, void *unit);

    /* Teleport-spell vtable slot 05: no teleport-specific work; tail-call the empty
     * shared base slot_05 handler, forwarding spell/mode/unit unchanged.
     * SAME EXECUTION: sim_e_attack_spell_slot_05 and sim_forrest_spell_slot_05 are
     * byte-identical tail-call-only thunks to sim_spell_base_slot_05; the shared
     * base hook itself is a no-op. */
    sim_spell_base_slot_05(spell, mode, unit);
}

/* Teleport spell simulation state machine (slot 03). State 0 spawns the effect;
 * state 1 waits for it to finish charging; state 2 works out the destination,
 * either from the selected entity's stored position or from a free board tile,
 * then arms the spell and moves to state 3 (idle). Every state falls through to
 * sim_spell_base_slot_03.
 *
 * Same execution as the sibling spell-simulation slots (sim_tracking_spell_slot_05,
 * sim_hot_wire_spell_slot_05, ...): each switches on its own state/event set and
 * then delegates to its sim_spell_base_slot_XX, so they are not byte-identical.
 * Here states 3 and default are identical no-ops, and the two comparisons against
 * get_query_param_pair() are the same guard repeated on both destination paths.
 */
void sim_teleport_spell_slot_03(void *spell) {
    M2C_UNK effect_create_from_factory(s32, void *, void *);
    void *effect_find_by_id(s32);
    M2C_UNK get_selected_unit_resource(void *);
    M2C_UNK get_query_param_pair(void);
    M2C_UNK get_other_team_state(void *);
    M2C_UNK pair_vec_init(void *, s32);
    M2C_UNK collect_units_of_kind(void *, s32, void *);
    s32 get_entity_at_query_pos(s32);
    M2C_UNK get_unit_board_pos(s32, s32);
    M2C_UNK copy_byte_board_pos(s32, M2C_UNK);
    M2C_UNK array_entity_ref_slot_00(void *);
    M2C_UNK dir_effect_board_pos(void *, void *, void *);
    M2C_UNK occ_grid_location_matcher_20718(void *, void *, void *, void *, s32, void *, s32, s32, s32);
    s32 ms_to_frames(s32);
    void sim_spell_base_slot_03(void *);
    void sim_teleport_spell_queue_delayed_teleport(s32, M2C_UNK);
    extern void *g_current_floor;
    extern void *g_default_pos_vtable;
    extern u8 g_default_pos_pair[8];
    extern void *g_field_manager;
    int targetFound;
    void *entityHandle;
    void *effect;
    void *unit;
    Position_0207bc0c *foundPos;
    u8 queryInfo[24];
    u8 boardPos[8];
    u8 matchPos[8];
    u8 matchInfo[8];
    u32 spawnCount;
    u8 queryPos[4];
    switch (M2C_FIELD(spell, s32 *, 80)) {
    case 0:
        spawnCount = 0;
        M2C_FIELD(spell, s32 *, 88) = effect_create_from_factory(36, (u8 *)spell + 24, &spawnCount);
        M2C_FIELD(spell, s32 *, 80) = 1;
        break;
    case 1:
        effect = effect_find_by_id(M2C_FIELD(spell, s32 *, 88));
        if (effect != NULL && M2C_FIELD(effect, s32 *, 68) == 3) {
            ((void (*)(void *))M2C_FIELD(M2C_FIELD(effect, void **, 0), void **, 36))(effect);
            M2C_FIELD(spell, s32 *, 80) = 2;
        }
        break;
    case 2:
        effect = effect_find_by_id(M2C_FIELD(spell, s32 *, 88));
        if (effect == NULL || M2C_FIELD(effect, s32 *, 68) != 5)
            break;
        targetFound = 0;
        queryPos[0] = *(u8 *)get_selected_unit_resource((u8 *)spell + 24);
        if (queryPos[0] != *(u8 *)get_query_param_pair()) {
            entityHandle = (void *)get_other_team_state(queryPos);
            if (entityHandle != NULL) {
                pair_vec_init(queryInfo, 1);
                collect_units_of_kind(entityHandle, 7, queryInfo);
                if (*(s32 *)(queryInfo + 8) != 0) {
                    foundPos = *(Position_0207bc0c **)(queryInfo + 4);
                    *(Position_0207bc0c *)(queryPos + 1) = *foundPos;
                    unit = (void *)get_entity_at_query_pos((s32)(queryPos + 1));
                    if (unit != 0) {
                        copy_byte_board_pos((s32)boardPos, get_unit_board_pos((s32)unit, 1));
                        sim_teleport_spell_queue_delayed_teleport((s32)spell, (M2C_UNK)(matchPos + 8));
                        targetFound = 1;
                    }
                }
                array_entity_ref_slot_00(queryInfo);
            }
        }
        if (!targetFound) {
            if (queryPos[0] != *(u8 *)get_query_param_pair()) {
                dir_effect_board_pos(matchPos, g_current_floor, get_selected_unit_resource((u8 *)spell + 24));
                *(void **)matchInfo = &g_default_pos_vtable;
                matchInfo[4] = g_default_pos_pair[4];
                unit = (void *)get_entity_at_query_pos((s32)((u8 *)spell + 24));
                if (unit != NULL) {
                    if (occ_grid_location_matcher_20718(g_field_manager, unit, *(void **)((u8 *)unit + 224), matchPos, 20, matchInfo, 1, 0, 0) !=
                        0) {
                        sim_teleport_spell_queue_delayed_teleport((s32)spell, (M2C_UNK)matchPos);
                    }
                }
            }
        }
        M2C_FIELD(spell, s32 *, 20) = ms_to_frames(34);
        M2C_FIELD(spell, s32 *, 80) = 3;
        break;
    case 3:
        break;
    default:
        break;
    }
    sim_spell_base_slot_03(spell);
}

void sim_teleport_spell_queue_delayed_teleport(s32 spell, M2C_UNK boardPos) {
    M2C_UNK sim_entity_set_queued_action(s32, s32, M2C_UNK *, M2C_UNK);
    s32 create_delayed_teleport_entity_command(s32, M2C_UNK, M2C_UNK);
    s32 get_entity_at_query_pos(s32);
    extern M2C_UNK g_teleport_spell_action_owner;
    s32 command;
    s32 entity;

    /* Build a delayed teleport command from the spell's query pair and the chosen
     * board position, then install it as the next action of the unit found at that
     * query pair. Bails out if the command cannot be allocated or no unit occupies
     * the query position.
     * NOTE (same execution): no byte-identical twin. The scripting-macro case-4
     * handler shares the create-then-queue skeleton but skips the null checks, uses
     * its own controller offsets / action code and writes a result flag, so its
     * execution differs. */
    command = create_delayed_teleport_entity_command(spell + TELEPORT_SPELL_QUERY_POS, boardPos, TELEPORT_SPELL_CMD_DELAY_MS);
    if (command == 0) {
        return;
    }
    entity = get_entity_at_query_pos(spell + TELEPORT_SPELL_QUERY_POS);
    if (entity == 0) {
        return;
    }
    sim_entity_set_queued_action(entity, command, &g_teleport_spell_action_owner, TELEPORT_SPELL_ACTION_CODE);
}

/* Build a tracking-spell simulation effect on the shared spell base: install the
 * tracking-slot vtable, seed the query tile from the current ref, start the state
 * machine and timer from the spell's power, and cache the cursor factory id.
 * NOTE (same execution): sim_hot_wire_spell_init (hot-wire spell constructor) runs the same
 * base-init/vtable/query-tile store skeleton; only the spell kind, the field
 * holding the power-derived timer and the factory id differ, so the bodies are
 * not byte-identical. */
void *sim_tracking_spell_init(void *effect, M2C_UNK casterRef, M2C_UNK targetPos, s32 spellDef, s32 fxKind) {
    s32 spell_get_power(s32);
    M2C_UNK spell_effect_base_init(void *, M2C_UNK, s32, M2C_UNK, s32, s32, s32);
    s32 get_current_ref(void);
    extern M2C_UNK sim_tracking_spell_vtable;

    spell_effect_base_init(effect, casterRef, 10, targetPos, spellDef, 1, -1);
    *(void **)effect = &sim_tracking_spell_vtable;
    *(Vec2b *)((u8 *)effect + TRACKING_SPELL_QUERY_POS) = *(Vec2b *)get_current_ref();
    *(s32 *)((u8 *)effect + TRACKING_SPELL_STATE) = 0;
    *(s32 *)((u8 *)effect + TRACKING_SPELL_TIMER) = spell_get_power(spellDef);
    *(s32 *)((u8 *)effect + TRACKING_SPELL_CURSOR_FACTORY) = fxKind;
    return effect;
}

M2C_UNK **sim_tracking_spell_slot_00(M2C_UNK **spell) {
    extern M2C_UNK sim_tracking_spell_vtable;

    /* Non-deleting destructor (vtable slot 00) for a tracking spell: reinstall the
     * tracking vtable at +0, clear the shared damage-spell target variant and release
     * the spell base, returning the same effect pointer.
     * NOTE (same execution): sim_teleport_spell_slot_00 runs this identical chain
     * with the teleport vtable, and sim_tracking_spell_slot_01 runs the same sequence
     * plus a closing effect_free. */
    *spell = &sim_tracking_spell_vtable;
    damage_spell_target_clear_variant();
    sim_spell_base_release(spell);
    return spell;
}

M2C_UNK **sim_tracking_spell_slot_01(M2C_UNK **spell) {
    M2C_UNK effect_free(void *);
    extern M2C_UNK sim_tracking_spell_vtable;

    /* Deleting destructor (vtable slot 01) for a tracking spell: restore the
     * tracking vtable, clear the damage-spell target variant, release the
     * shared spell base and finally free the effect. NOTE (same execution):
     * sim_tracking_spell_slot_00 runs the same restore/clear/release sequence
     * without the closing effect_free, and sim_teleport_spell_slot_01 is a
     * byte-identical twin that installs the teleport vtable instead. */
    *spell = &sim_tracking_spell_vtable;
    damage_spell_target_clear_variant();
    sim_spell_base_release(spell);
    effect_free(spell);
    return spell;
}

/* Vtable slot 04: report whether this tracking spell's shared substate at
 * TRACKING_SPELL_SUBSTATE is frozen (SPELL_SUBSTATE_FROZEN, -1), i.e. it never
 * counts down toward completion; 0 for a counting or finished substate.
 * NOTE (same execution): sim_teleport_spell_is_frozen, sim_hot_wire_spell_slot_04,
 * sim_projectile_spell_slot_04, sim_projectile_spell_thunder_hammer_slot_04 and
 * sim_projectile_spell_lightning_bolt_slot_04 are byte-identical twins. */
s32 sim_tracking_spell_is_frozen(void *spell) {
    if (M2C_FIELD(spell, s32 *, TRACKING_SPELL_SUBSTATE) == SPELL_SUBSTATE_FROZEN) {
        return 1;
    }
    return 0;
}

/* Tracking-spell slot_05 update: if the unit at the spell's cached query tile is still
 * the unit under the current cursor ref, refresh that cached tile from the unit's
 * board cursor pair and reset the spell state; mode 1 is a no-op. Always forwards to
 * the base slot_05 handler.
 * NOTE (same execution): sim_hot_wire_spell_slot_05 runs a byte-identical body, and
 * the rest of the spell slot_05 family shares the tail-call to sim_spell_base_slot_05. */
void sim_tracking_spell_slot_05(void *spell, s32 mode, void *unit) {
    M2C_UNK sim_spell_base_slot_05(void *, s32, void *);
    s32 get_current_ref(void);
    s32 same_unit_ref(void *, s32);
    switch (mode) {
    case 0:
        if (same_unit_ref((u8 *)spell + TRACKING_SPELL_QUERY_POS, get_current_ref()) != 0) {
            M2C_FIELD(spell, u8 *, TRACKING_SPELL_QUERY_POS) = M2C_FIELD(unit, u8 *, SIM_ENT_CURSOR_PAIR);
            M2C_FIELD(spell, u8 *, TRACKING_SPELL_QUERY_POS + 1) = M2C_FIELD(unit, u8 *, SIM_ENT_CURSOR_PAIR + 1);
            M2C_FIELD(spell, s32 *, TRACKING_SPELL_STATE) = 0;
        }
        break;
    case 1:
        break;
    }
    sim_spell_base_slot_05(spell, mode, unit);
}
