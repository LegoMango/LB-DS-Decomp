/* 28 functions from 0x02077F90 to 0x02078F70 (main), found by ds-decomp. */
#include "common.h"

// Computes the tile a spell lands on: aim from the caster toward the queried
// tile, extend that direction by the unit's range, clamp to the current floor,
// and store the resulting tile back into the spell. NOTE (same execution): the
// width and height clamp blocks below are the same check-and-copy on each axis.

void spell_clear_target_markers(void *, void *);

void sim_heal_spell_slot_05(void *arg0, s32 arg1, void *arg2) {
    s32 get_selected_unit(void *);
    s32 get_hud_context(void);
    s32 same_unit_ref(void *, s32);
    void spell_apply_target_markers(void *, void *);
    void Hud_SetIconById(void *, Vec2b, s32, s32);
    void spell_clear_target_markers(void *, void *);
    M2C_UNK sim_spell_base_slot_05(void *, s32, void *);
    s32 flag;
    void *ret;
    unsigned int allowed;
    u8 state;
    u32 current, limit;
    void *entry, *info;
    u8 ch;

    info = M2C_FIELD(arg2, void **, 352);
    flag = 0;
    if (M2C_FIELD(M2C_FIELD(info, void **, 8), u8 *, 92) == 0) {
        flag = M2C_FIELD(arg0, s32 *, 84) == 0;
    } else if (M2C_FIELD(arg0, s32 *, 84) != 0) {
        flag = 1;
    }
    entry = (void *)get_selected_unit((u8 *)arg0 + 24);
    if (entry != NULL && M2C_FIELD(M2C_FIELD(M2C_FIELD(entry, void **, 352), void **, 8), u8 *, 92) == 7 &&
        M2C_FIELD(entry, u8 *, 558) != 100) {
        flag = 0;
    }
    ret = (void *)get_hud_context();
    if (arg1 == 0)
        goto check;
    if (arg1 != 1)
        goto done;
    goto call_b;
check:
    if (flag == 0)
        goto done;
    allowed = same_unit_ref((u8 *)arg0 + 24, (s32)((u8 *)arg2 + 220)) == 0;
    if (allowed == 0)
        goto done;
    info = M2C_FIELD(arg2, void **, 352);
    info = M2C_FIELD(info, void **, 8);
    state = M2C_FIELD(info, u8 *, 92);
    switch (state) {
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
        allowed = 1;
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    default:
        allowed = 0;
        break;
    }
    if (allowed != 0)
        goto done;
    current = M2C_FIELD((u8 *)arg2 + 416, u16 *, 0);
    limit = M2C_FIELD(info, u16 *, 98);
    if (current >= limit)
        goto done;
    spell_apply_target_markers(arg0, arg2);
    ch = M2C_FIELD(M2C_FIELD(arg0, void **, 12), volatile u8 *, 0);
    Hud_SetIconById(ret, *(Vec2b *)((u8 *)arg0 + 24), ch, 0);
    goto done;
call_b:
    spell_clear_target_markers(arg0, arg2);
done:
    sim_spell_base_slot_05(arg0, arg1, arg2);
}

/* Per-frame tick for a heal spell: on each expiry of the countdown byte at +80, walks the
 * selected-unit list (+60, count +64), skips hostile kinds (7-19) and the caster when it is a
 * full-health kind-7 unit, and raises each eligible unit's current HP (+416) toward its maximum
 * (+98 in the class data at +352/+8) by a flat amount (10, or 30 for target 0) or a quarter of
 * its maximum, committing the change through sim_unit_value_update.
 *
 * Same execution as the other sim_*_slot_03 per-frame spell handlers
 * (sim_damage_spell_slot_03, sim_e_attack_spell_slot_03, sim_projectile_spell_slot_03, ...):
 * they share the tick skeleton and all finish by calling sim_spell_base_slot_03.
 */
void sim_heal_spell_slot_03(void *spell) {
    M2C_UNK sim_spell_base_slot_03(void *);
    s32 sim_team_get_id(void);
    s32 get_selected_unit(void *);
    s32 get_entity_at_queried_pos(void *);
    M2C_UNK sim_unit_value_update(void *, u16);
    void spell_apply_target_markers(void *, void *);
    void spell_clear_target_markers(void *, void *);
    s32 get_entity_at_query_pos(void *);
    s32 get_other_team_state(u8 *);
    u8 *get_query_param_pair(void);
    M2C_UNK func_020a7f80(s32, u16);
    u8 ms_to_frames(s32);
    u8 casterType;
    s32 index;
    void *unit;
    u16 newHp;
    s32 unitOffset, casterImmune, canHeal, countdown, targetKind, isHostile;
    u16 proposedHp, maxHp;
    u32 healAmount;
    u8 unitKind;
    void *caster, *selectedInfo, *unitClass;

    countdown = *(u8 *)((u8 *)spell + 80) - 1;
    *(u8 *)((u8 *)spell + 80) = countdown;
    if (!(countdown & 255)) {
        canHeal = 1;
        caster = (void *)get_selected_unit((u8 *)spell + 24);
        if (caster != NULL && M2C_FIELD(M2C_FIELD(M2C_FIELD(caster, void **, 352), void **, 8), u8 *, 92) == 7 &&
            M2C_FIELD(caster, u8 *, 558) != 100)
            canHeal = 0;
        index = 0;
        unitOffset = 0;
        if (canHeal == 0)
            casterImmune = 1;
        else
            casterImmune = 0;
        while (casterImmune == 0 && index < M2C_FIELD((u32)spell, s32 *, 64)) {
            unit = (void *)get_selected_unit(M2C_FIELD(spell, s32 *, 60) + unitOffset);
            if (unit != NULL) {
                unitClass = M2C_FIELD(M2C_FIELD(unit, void **, 352), void **, 8);
                unitKind = M2C_FIELD(unitClass, u8 *, 92);
                switch (unitKind) {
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
                    isHostile = 1;
                    break;
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                default:
                    isHostile = 0;
                    break;
                }
                if (isHostile == 0) {
                    targetKind = M2C_FIELD(spell, s32 *, 84);
                    if (targetKind == 20 || targetKind == unitKind) {
                        if ((u32)M2C_FIELD(unit, u16 *, 416) < (u32)M2C_FIELD(unitClass, u16 *, 98)) {
                            spell_apply_target_markers(spell, unit);
                            if (M2C_FIELD(spell, u8 *, 81)) {
                                healAmount = 10;
                                if (M2C_FIELD(spell, s32 *, 84) == 0)
                                    healAmount = 30;
                            } else
                                healAmount =
                                    (u32)(M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, 352), void **, 8), u16 *, 98) << 14) >> 16;
                            proposedHp = healAmount + M2C_FIELD(unit, u16 *, 416);
                            maxHp = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, 352), void **, 8), u16 *, 98);
                            newHp = proposedHp;
                            if ((u32)maxHp < proposedHp)
                                newHp = maxHp;
                            selectedInfo = (void *)get_entity_at_queried_pos((u8 *)spell + 24);
                            if (selectedInfo != NULL) {
                                casterType = M2C_FIELD(selectedInfo, u8 *, 228);
                                if (casterType != *get_query_param_pair() && get_other_team_state(&casterType) != 0)
                                    func_020a7f80(sim_team_get_id(), (u16)(newHp - M2C_FIELD(unit, u16 *, 416)));
                            }
                            sim_unit_value_update(unit, newHp);
                        } else
                            spell_clear_target_markers(spell, unit);
                    }
                }
            }
            unitOffset += 2;
            ++index;
        }
        if (M2C_FIELD(spell, u8 *, 81) != 0) {
            if (get_entity_at_query_pos((u8 *)spell + 24) == 0) {
                M2C_FIELD(spell, u8 *, 81) = 0;
                M2C_FIELD(spell, s32 *, 20) = 0;
            } else
                *(u8 *)((u8 *)spell + 80) = ms_to_frames(250);
        }
    }
    sim_spell_base_slot_03(spell);
}

/* Ensures a target unit carries both marker effects for a heal spell: a cursor
 * pinned to its selected-unit reference (id 47) and a footprint/range marker
 * placed from its catalog part shape (id 50), each recorded in the spell's
 * effect array. NOTE (same execution): the attach-to-unit + record-in-spell
 * tail is identical for both effects, and the unit's effect-list scan is the
 * same loop shape used by the other marker helpers. */
void spell_apply_target_markers(void *spell, void *unit) {
    void *entity_get_effect_list(void *);
    void *effect_find_by_id(s32);
    s32 effect_create_from_factory(s32, void *, s32 *);
    void entity_track_effect(void *, s32);
    void func_020edc90(void *, s32);
    s32 get_selected_unit(void *);
    s32 catalog_get_part_offset(s32);
    M2C_UNK copy_byte_board_pos();
    s32 get_unit_board_pos(void *, s32);
    void board_pos_to_fx(void *, s32);
    void fx_add_q12(void *, void *, s32);
    s32 effect_create_from_factory_at_pos(s32, void *, s32 *);
    void effect_set_unit_ref(void *, void *);

    ByteBoardPos partShape;
    s32 sp8;
    s32 fxOffset;
    s32 sp0;
    u8 effectPos[12];
    void *effectList;
    void *effect;
    s32 hasCursor;
    s32 hasFootprint;
    s32 i;
    s32 handle;
    void *selected;
    s16 val;

    hasCursor = 0;
    hasFootprint = 0;
    effectList = entity_get_effect_list(unit);
    if (effectList != NULL && (i = 0, M2C_FIELD(effectList, s32 *, 8) > 0)) {
        do {
            effect = effect_find_by_id(((s32 *)M2C_FIELD(effectList, void **, 4))[i]);
            if (effect != NULL) {
                if (M2C_FIELD(effect, s32 *, 12) == SPELL_TARGET_CURSOR_EFFECT) {
                    hasCursor = 1;
                }
                if (M2C_FIELD(effect, s32 *, 12) == SPELL_TARGET_FOOTPRINT_EFFECT) {
                    hasFootprint = 1;
                }
            }
            i++;
        } while (i < M2C_FIELD(effectList, s32 *, 8));
    }

    if (!hasCursor) {
        sp8 = 0;
        handle = effect_create_from_factory(SPELL_TARGET_CURSOR_EFFECT, (u8 *)unit + SIM_ENT_UNIT_REF, &sp8);
        if (handle != -1) {
            entity_track_effect(unit, handle);
            func_020edc90((u8 *)spell + SPELL_EFFECT_COUNT, handle);
            effect = effect_find_by_id(handle);
            if (effect != NULL) {
                (*(void (**)(void *, Vec2b))(*(s32 *)effect + 40))(effect, *(Vec2b *)((u8 *)spell + SPELL_TARGET_POS));
            }
        }
    }

    if (hasFootprint != 0) {
        return;
    }

    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, USER_TAB_UNIT_INFO), void **, 8), u8 *, 92) != 0) {
        return;
    }

    selected = (void *)get_selected_unit((u8 *)spell + SPELL_TARGET_POS);
    if (selected == NULL) {
        return;
    }

    copy_byte_board_pos(&partShape, catalog_get_part_offset(M2C_FIELD(selected, s32 *, SIM_ENT_INFO_PTR)));
    val = (s16)partShape.x * 24;
    board_pos_to_fx(effectPos, get_unit_board_pos(selected, 1));
    fx_add_q12(&fxOffset, effectPos + 4, val >> 1);
    sp0 = 0;
    handle = effect_create_from_factory_at_pos(SPELL_TARGET_FOOTPRINT_EFFECT, effectPos, &sp0);
    effect = effect_find_by_id(handle);
    if (effect == NULL) {
        return;
    }
    effect_set_unit_ref(effect, (u8 *)unit + SIM_ENT_UNIT_REF);
    entity_track_effect(unit, handle);
    func_020edc90((u8 *)spell + SPELL_EFFECT_COUNT, handle);
}

/* Destroys the two spell target-marker effects (the id-47 cursor and the id-50
 * footprint) tracked on a unit, leaving every other tracked effect alone.
 * NOTE (same execution): the effect-list scan is identical to the one in
 * spell_apply_target_markers and to selection_entry_prune's kind-45 highlight
 * clearing loop. */
void spell_clear_target_markers(void *spell, void *unit) {
    void *effect_find_by_id(s32);
    void *entity_get_effect_list(void *);
    void effect_destroy_by_id(void *, s32);
    void *effectList;
    s32 i;
    void *effect;
    s32 effectId;

    effectList = entity_get_effect_list(unit);
    if (effectList == NULL) {
        return;
    }
    i = 0;
    if (M2C_FIELD(effectList, s32 *, EFFECT_ID_LIST_COUNT) <= 0) {
        return;
    }
    do {
        effectId = ((s32 *)M2C_FIELD(effectList, void **, EFFECT_ID_LIST_ITEMS))[i];
        effect = effect_find_by_id(effectId);
        if (effect != NULL) {
            if (M2C_FIELD(effect, s32 *, FX_OBJ_KIND) == SPELL_TARGET_CURSOR_EFFECT) {
                effect_destroy_by_id(unit, effectId);
            }
            if (M2C_FIELD(effect, s32 *, FX_OBJ_KIND) == SPELL_TARGET_FOOTPRINT_EFFECT) {
                effect_destroy_by_id(unit, effectId);
            }
        }
        i++;
    } while (i < M2C_FIELD(effectList, s32 *, EFFECT_ID_LIST_COUNT));
}

/* Build a hot-wire spell effect on the shared spell base: install the hot-wire
 * vtable, copy the current ref's board tile into the query position, start the
 * three-state machine at 0, cache the passed fx kind and seed the countdown
 * timer from the spell's power.
 * NOTE (same execution): sim_tracking_spell_init runs the same
 * base-init/vtable/query-tile store skeleton; only the spell kind, the fields
 * holding the power-derived timer and the factory id differ, so the bodies are
 * not byte-identical. */
void *sim_hot_wire_spell_init(void *effect, M2C_UNK casterRef, M2C_UNK targetPos, s32 spellDef, s32 fxKind) {
    M2C_UNK spell_effect_base_init(void *, M2C_UNK, s32, M2C_UNK, s32, s32, s32);
    s32 get_current_ref(void);
    s32 spell_get_power(s32);
    extern M2C_UNK sim_hot_wire_spell_vtable;

    spell_effect_base_init(effect, casterRef, 4, targetPos, spellDef, 1, -1);
    *(void **)effect = &sim_hot_wire_spell_vtable;
    *(Vec2b *)((u8 *)effect + HOT_WIRE_SPELL_QUERY_POS) = *(Vec2b *)get_current_ref();
    *(s32 *)((u8 *)effect + HOT_WIRE_SPELL_STATE) = 0;
    *(s32 *)((u8 *)effect + HOT_WIRE_SPELL_DURATION) = fxKind;
    *(s32 *)((u8 *)effect + HOT_WIRE_SPELL_TIMER) = spell_get_power(spellDef);
    return effect;
}

M2C_UNK **sim_hot_wire_spell_slot_00(M2C_UNK **spell) {
    M2C_UNK sim_spell_base_release(M2C_UNK **);
    M2C_UNK damage_spell_target_clear_variant();
    extern M2C_UNK sim_hot_wire_spell_vtable;

    /* Non-deleting destructor (vtable slot 00) for a hot-wire spell: reinstall the
     * hot-wire vtable at +0, clear the shared damage-spell target variant and release
     * the spell base, returning the same effect pointer.
     * NOTE (same execution): sim_tracking_spell_slot_00 and sim_teleport_spell_slot_00
     * run this identical chain with their own vtables; sim_hot_wire_spell_slot_01 adds
     * a closing effect_free. */
    *spell = &sim_hot_wire_spell_vtable;
    damage_spell_target_clear_variant();
    sim_spell_base_release(spell);
    return spell;
}

/* Hot-wire spell's deleting destructor (vtable slot 1): reinstall the hot-wire
 * vtable, clear the shared damage-spell target variant, release the spell base and
 * finally free the spell effect itself.
 * NOTE (same execution): sim_hot_wire_spell_slot_00 runs the same restore/clear/
 * release chain but omits effect_free; sim_tracking_spell_slot_01,
 * sim_teleport_spell_slot_01 and the other spell slot-01 destructors repeat this
 * teardown with their own vtables. */
M2C_UNK **sim_hot_wire_spell_slot_01(M2C_UNK **spell) {
    M2C_UNK effect_free(M2C_UNK **);
    M2C_UNK sim_spell_base_release(M2C_UNK **);
    M2C_UNK damage_spell_target_clear_variant();
    extern M2C_UNK sim_hot_wire_spell_vtable;

    *spell = &sim_hot_wire_spell_vtable;
    damage_spell_target_clear_variant();
    sim_spell_base_release(spell);
    effect_free(spell);
    return spell;
}

s32 sim_hot_wire_spell_slot_04(void *spell) {
    /* Vtable slot 04: report whether this hot-wire spell's shared substate at
     * HOT_WIRE_SPELL_SUBSTATE is frozen (-1), i.e. it never counts down toward
     * completion; 0 for a counting or finished substate. NOTE (same execution):
     * sim_tracking_spell_is_frozen, sim_teleport_spell_is_frozen and
     * sim_projectile_spell_thunder_hammer_slot_04 are byte-identical twins. */
    if (M2C_FIELD(spell, s32 *, HOT_WIRE_SPELL_SUBSTATE) == SPELL_SUBSTATE_FROZEN) {
        return 1;
    }
    return 0;
}

void sim_hot_wire_spell_slot_05(void *spell, s32 mode, void *unit) {
    M2C_UNK sim_spell_base_slot_05(void *, s32, void *);
    s32 get_current_ref(void);
    s32 same_unit_ref(void *, s32);

    /* On mode 0, if the spell's query tile still points at the current unit, refresh it
       from that unit's selected-unit query reference and reset the spell state; mode 1
       is a no-op. Always forwards to the base slot_05 updater.
       NOTE (same execution): sim_tracking_spell_slot_05 has a byte-identical body. */
    switch (mode) {
    case 0:
        if (same_unit_ref((u8 *)spell + HOT_WIRE_SPELL_QUERY_POS, get_current_ref()) != 0) {
            M2C_FIELD(spell, u8 *, HOT_WIRE_SPELL_QUERY_POS) = M2C_FIELD(unit, u8 *, SIM_ENT_SELECTION_QUERY_REF);
            M2C_FIELD(spell, u8 *, HOT_WIRE_SPELL_QUERY_POS + 1) = M2C_FIELD(unit, u8 *, SIM_ENT_SELECTION_QUERY_REF + 1);
            M2C_FIELD(spell, s32 *, HOT_WIRE_SPELL_STATE) = 0;
        }
        break;
    case 1:
        break;
    }
    sim_spell_base_slot_05(spell, mode, unit);
}

/* Per-frame state machine for the hot-wire spell: spawn the hot-wire effect at the
 * queried target, give that unit its new faction and marker, wait for the timer to
 * expire, then release the effect and finish through sim_spell_base_slot_03.
 * NOTE (same execution): sim_tracking_spell_slot_03 runs the same three-state
 * skeleton and also ends with sim_spell_base_slot_03. */
void sim_hot_wire_spell_slot_03(void *spell) {
    void *effect_find_by_id();
    s32 effect_create_from_factory(M2C_UNK, void *, s32 *);
    M2C_UNK hot_wire_effect_set_query_pair(void **, void *);
    M2C_UNK unit_set_faction(s32, u8 *);
    M2C_UNK sim_entity_set_queued_action(s32, s32, M2C_UNK *, M2C_UNK);
    s32 sim_create_entity_action(s32);
    M2C_UNK sim_spell_base_slot_03(void *);
    s32 get_entity_at_queried_pos(void *);
    u8 *get_selected_unit_resource(void *);
    extern M2C_UNK data_0214a938;
    s32 fxParam;
    s32 state;
    s32 targetUnit;
    s32 timeLeft;
    void **fx;
    void **fxFound;

    state = M2C_FIELD(spell, s32 *, HOT_WIRE_SPELL_STATE);
    switch (state) {
    case 0:
        M2C_FIELD(spell, u8 *, HOT_WIRE_SPELL_RES_TYPE) = (u8)*get_selected_unit_resource(spell + HOT_WIRE_SPELL_QUERY_POS);
        fxParam = 0;
        M2C_FIELD(spell, s32 *, HOT_WIRE_SPELL_FX_ID) = effect_create_from_factory(HOT_WIRE_SPELL_FX_KIND, spell + HOT_WIRE_SPELL_TARGET_POS, &fxParam);
        fx = effect_find_by_id();
        if (fx != NULL) {
            hot_wire_effect_set_query_pair(fx, spell + HOT_WIRE_SPELL_QUERY_POS);
        }
        targetUnit = get_entity_at_queried_pos(spell + HOT_WIRE_SPELL_QUERY_POS);
        if (targetUnit != 0) {
            unit_set_faction(targetUnit, get_selected_unit_resource(spell + HOT_WIRE_SPELL_TARGET_POS));
            sim_entity_set_queued_action(targetUnit, sim_create_entity_action(targetUnit), &data_0214a938, HOT_WIRE_SPELL_FX_ARG);
        }
        M2C_FIELD(spell, s32 *, HOT_WIRE_SPELL_STATE) = 1;
        break;
    case 1:
        timeLeft = M2C_FIELD(spell, s32 *, HOT_WIRE_SPELL_TIMER) - 1;
        M2C_FIELD(spell, s32 *, HOT_WIRE_SPELL_TIMER) = timeLeft;
        if (timeLeft <= 0) {
            fxFound = effect_find_by_id(M2C_FIELD(spell, s32 *, HOT_WIRE_SPELL_FX_ID));
            if (fxFound != NULL) {
                (*(void (**)(void *))(*(s32 *)fxFound + EFFECT_VTABLE_DESTROY))(fxFound);
            }
            M2C_FIELD(spell, s32 *, HOT_WIRE_SPELL_SUBSTATE) = 0;
            M2C_FIELD(spell, s32 *, HOT_WIRE_SPELL_STATE) = 2;
        }
        break;
    case 2:
        break;
    }
    sim_spell_base_slot_03(spell);
}

/* Initialise an 8-byte attack-spell tile marker: copy the two target-tile
 * bytes, clear the triggered/retired flags and set the hit-effect id to -1
 * (none spawned yet). NOTE (same execution): spell_marker_trigger,
 * spell_marker_retire and spell_marker_is_triggered all read this same record;
 * no byte-identical twin. */
void spell_marker_init(u8 *marker, volatile u32 tile) {
    marker[SPELL_MARKER_TILE_X] = *(volatile u8 *)&tile;
    marker[SPELL_MARKER_TILE_Y] = *((volatile u8 *)&tile + 1);
    marker[SPELL_MARKER_TRIGGERED] = 0;
    marker[SPELL_MARKER_RETIRED] = 0;
    *(s32 *)(marker + SPELL_MARKER_EFFECT_ID) = -1;
}

/* Cleanup helper called just before an attack-spell marker is freed: hides the
 * hit effect spawned for the marker via spell_marker_hide_hit_effect and returns
 * the marker unchanged (the save-argument/call/return-argument slot idiom).
 * NOTE (same execution): the identity-return skeleton is shared with
 * unit_container_effect_delete, movie_vram_transfer_slot_01 and cxxabiv1_type_info_non_deleting_destructor; only
 * the callee differs, so there is no byte-identical twin. */
s32 spell_marker_release_hit_effect(void *marker) {
    void spell_marker_hide_hit_effect(void *);
    spell_marker_hide_hit_effect(marker);
    return (s32)marker;
}

/* Fades out the hit effect spawned for an attack-spell marker: looks the effect up
 * by the marker's stored effect id (SPELL_MARKER_EFFECT_ID) and sets the effect's
 * active flag (PSYS_FLAG_ACTIVE within PSYS_FLAGS); a missing effect is ignored.
 * NOTE (same execution): spell_marker_retire calls this while clearing the marker's
 * triggered/retired flags, and the clear-then-set flag tail matches
 * particle_effect_bind_source_keyframes. */
void spell_marker_hide_hit_effect(void *marker) {
    void *effect_find_by_id(s32);
    void *effect;

    effect = effect_find_by_id(M2C_FIELD(marker, s32 *, SPELL_MARKER_EFFECT_ID));
    if (effect == NULL) {
        return;
    }
    M2C_FIELD(effect, u8 *, PSYS_FLAGS) = (u8)((M2C_FIELD(effect, u8 *, PSYS_FLAGS) & ~PSYS_FLAG_ACTIVE) | PSYS_FLAG_ACTIVE);
}

/* Returns the target-tile reference of an attack-spell tile marker. A marker
 * record starts with its 2-byte target tile (SPELL_MARKER_TILE_X/Y at +0), so
 * the marker pointer itself is the tile reference; callers use it to find the
 * selected unit (refresh_attack_spell_effects) or an existing marker on a tile
 * (spawn_attack_spell_tile_markers).
 * NOTE (same execution): any accessor that simply returns its first argument
 * compiles to this same lone `bx lr`; the return-marker tail of
 * spell_marker_release_hit_effect is the same instruction, but it first calls
 * spell_marker_hide_hit_effect. */
void *spell_marker_get_tile_ref(void *marker) {
    return marker;
}

/* Returns an attack-spell tile marker's "triggered" flag (SPELL_MARKER_TRIGGERED),
 * set by spell_marker_trigger once its hit effect has been spawned and cleared by
 * spell_marker_retire. NOTE (same execution): spell_marker_is_retired performs the
 * same single-byte field read at offset SPELL_MARKER_RETIRED. */
u8 spell_marker_is_triggered(void *marker) {
    return M2C_FIELD(marker, u8 *, SPELL_MARKER_TRIGGERED);
}

/* Returns an attack-spell tile marker's "retired" flag (SPELL_MARKER_RETIRED),
 * set by spell_marker_retire when the marker is being removed. NOTE (same
 * execution): spell_marker_is_triggered is this same field read at offset
 * SPELL_MARKER_TRIGGERED. */
u8 spell_marker_is_retired(void *marker) {
    return M2C_FIELD(marker, u8 *, SPELL_MARKER_RETIRED);
}

/* Marks an attack-spell tile marker as triggered and spawns its hit effect
 * through factory 49, storing the returned effect id on the marker. The marker
 * itself is passed as the effect source and the factory parameter is zeroed.
 * NOTE (same execution): spell_marker_is_triggered reads the flag byte written
 * here and spell_marker_retire clears it; spell_marker_init initializes this same
 * marker record. No byte-for-byte twin. */
void spell_marker_trigger(void *marker) {
    s32 effect_create_from_factory(M2C_UNK, void *, s32 *);
    s32 factoryParam;

    M2C_FIELD(marker, s8 *, SPELL_MARKER_TRIGGERED) = 1;
    factoryParam = 0;
    M2C_FIELD(marker, s32 *, SPELL_MARKER_EFFECT_ID) = effect_create_from_factory(SPELL_MARKER_HIT_FACTORY, marker, &factoryParam);
}

/* Retires an attack-spell tile marker: clears its triggered flag
 * (SPELL_MARKER_TRIGGERED), sets its retired flag (SPELL_MARKER_RETIRED) and fades
 * the spawned hit effect through spell_marker_hide_hit_effect. NOTE (same execution):
 * the two spell_marker_retire calls in refresh_attack_spell_effects run this same
 * code and differ only in their guards; the marker record is the one shared with
 * spell_marker_trigger, spell_marker_is_triggered and spell_marker_init. */
void spell_marker_retire(void *marker) {
    void spell_marker_hide_hit_effect(void *);
    M2C_FIELD(marker, s8 *, SPELL_MARKER_TRIGGERED) = 0;
    M2C_FIELD(marker, s8 *, SPELL_MARKER_RETIRED) = 1;
    spell_marker_hide_hit_effect(marker);
}

void *sim_projectile_spell_base_init(void *effect, M2C_UNK casterRef, M2C_UNK spellKind, M2C_UNK targetPos, s32 spellDef) {
    extern M2C_UNK sim_projectile_spell_vtable;

    /* Fill the shared spell base for a projectile spell (the caller passes its
     * kind: fire ball, lightning bolt or thunder hammer) and install the
     * projectile slot vtable. NOTE (same execution): sim_hot_wire_spell_init,
     * sim_tracking_spell_init and sim_teleport_spell_init share this
     * base-init/vtable-install opening with a fixed kind and their own vtable. */
    spell_effect_base_init(effect, casterRef, spellKind, targetPos, spellDef, 1, -1);
    M2C_FIELD(effect, M2C_UNK *, 0) = &sim_projectile_spell_vtable;
    return effect;
}

void func_020785d0(void *arg0, s32 arg1, void *arg2) {
}
