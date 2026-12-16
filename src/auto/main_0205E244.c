/* 28 functions from 0x0205E244 to 0x0205F124 (main), found by ds-decomp. */
#include "common.h"

extern u8 g_item_objects[];
extern M2C_UNK g_sim_effect_alloc_tag;
extern void *g_spell_target_pool;
extern u8 g_query_message_gate;
extern M2C_UNK g_selection_cursor_lerp;
extern M2C_UNK g_use_count_message_format;
extern M2C_UNK g_skirmish_session_state;
extern M2C_UNK g_skirmish_use_counts;

void spell_target_try_add_self_cast_msg1(void *, void *, void *);
void spell_target_try_add_self_cast_msg2(void *, void *, void *);
/* After a unit moves, look up its kind id and post one of two messages for a
 * curated set of ids: message index 2 through spell_target_try_add_self_cast_msg2 (the "post_msg2"
 * cases) or index 1 through spell_target_try_add_self_cast_msg1 ("post_msg1"); all other ids are
 * ignored. The two callees are sibling thunks differing only in that index.
 * No other function shares this execution. */
void sim_unit_post_move_kind_dispatch(void *unit) {
    u16 msgPair[2];
    int kindId = *(u16 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)unit + 352) + 4) + 4);

    if (kindId > 81)
        goto above_81;
    if (kindId >= 81)
        goto post_msg2;

    if (kindId > 40)
        goto node_7c;
    if (kindId >= 40)
        goto post_msg2;

    if (kindId > 20)
        goto node_60;
    if (kindId >= 20)
        goto post_msg2;

    if (kindId > 1)
        goto node_54;
    if (kindId < 0)
        return;
    if (kindId == 0 || kindId == 1)
        goto post_msg2;
    return;

node_54:
    if (kindId == 10)
        goto post_msg1;
    return;

node_60:
    if (kindId > 21)
        goto node_70;
    if (kindId == 21)
        goto post_msg2;
    return;

node_70:
    if (kindId == 30)
        goto post_msg1;
    return;

node_7c:
    if (kindId > 60)
        goto node_a4;
    if (kindId >= 60)
        goto post_msg2;
    if (kindId > 41)
        goto node_98;
    if (kindId == 41)
        goto post_msg2;
    return;

node_98:
    if (kindId == 50)
        goto post_msg1;
    return;

node_a4:
    if (kindId > 70)
        goto node_bc;
    if (kindId >= 70)
        goto post_msg1;
    if (kindId == 61)
        goto post_msg2;
    return;

node_bc:
    if (kindId == 80)
        goto post_msg2;
    return;

above_81:
    if (kindId > 145)
        goto node_13c;
    if (kindId >= 145)
        goto post_msg2;

    if (kindId > 101)
        goto node_fc;
    if (kindId >= 101)
        goto post_msg2;
    if (kindId > 90)
        goto node_f0;
    if (kindId == 90)
        goto post_msg1;
    return;

node_f0:
    if (kindId == 100)
        goto post_msg2;
    return;

node_fc:
    if (kindId > 129)
        goto node_114;
    if (kindId >= 129)
        goto post_msg2;
    if (kindId == 110)
        goto post_msg1;
    return;

node_114:
    if (kindId > 136 || kindId < 132)
        return;
    if (kindId == 132)
        goto post_msg1;
    if (kindId == 133)
        goto post_msg2;
    if (kindId == 136)
        goto post_msg1;
    return;

node_13c:
    if (kindId > 152)
        goto node_164;
    if (kindId >= 152)
        goto post_msg1;
    if (kindId > 148)
        goto node_158;
    if (kindId == 148)
        goto post_msg1;
    return;

node_158:
    if (kindId == 149)
        goto post_msg2;
    return;

node_164:
    if (kindId > 164)
        goto jump_table;
    if (kindId >= 164)
        goto post_msg1;
    if (kindId == 161)
        goto post_msg2;
    return;

jump_table:
    switch (kindId) {
    case 165:
    case 175:
    case 176:
    case 177:
    case 178:
    case 179:
    case 180:
    case 181:
    post_msg2:
        spell_target_try_add_self_cast_msg2(&msgPair[1], g_spell_target_pool, (u8 *)unit + 220);
        break;
    case 168:
    post_msg1:
        spell_target_try_add_self_cast_msg1(msgPair, g_spell_target_pool, (u8 *)unit + 220);
        break;
    default:
        break;
    }
}

/* Registers a board-position pair in a unit's SIM_UNIT_ENTITY_REFS_B (+460) pos
 * list: returns 0 when the pair is already present (pos_list_contains), otherwise
 * stages the pair through a stack temporary, appends it with pair_vec_push and
 * returns 1. NOTE (same execution): sim_projectile_add_entity_ref (+360 list),
 * spell_query_pos_register and shop_menu_add_selected_pair run the same
 * contains-then-push core at other offsets. */
s32 unit_pos_list_register_pair(void *unit, void *posPair) {
    s32 pos_list_contains(s32);
    void pair_vec_push(s32, Vec2b);
    Vec2b pairCopy;
    if (pos_list_contains((s32)(unit + SIM_UNIT_ENTITY_REFS_B)) != 0)
        return 0;
    pairCopy = *(Vec2b *)posPair;
    pair_vec_push((s32)(unit + SIM_UNIT_ENTITY_REFS_B), pairCopy);
    return 1;
}

/* Remove an entity ref from a unit's SIM_UNIT_ENTITY_REFS_B (+460) pair vector:
 * find its index with pair_vec_index_of (the caller's ref argument is forwarded
 * unchanged in r1), drop it with pair_vec_take_unordered and return 1, or return
 * 0 when no matching ref is present.
 * NOTE (same execution): spell_source_ref_remove runs the same find-then-remove
 * core on a spell source's +4 vector, using the ordered pair_vec_take instead. */
s32 unit_pos_list_remove_ref(s32 unit) {
    s32 pair_vec_index_of(s32);
    void pair_vec_take_unordered(void *, s32, s32);
    u32 removedRef;
    s32 refIndex;

    refIndex = pair_vec_index_of(unit + SIM_UNIT_ENTITY_REFS_B);
    if (refIndex == -1) {
        return 0;
    }
    pair_vec_take_unordered(&removedRef, unit + SIM_UNIT_ENTITY_REFS_B, refIndex);
    return 1;
}

/* Returns whether a sim unit's item category is one of the four magic-command
 * categories: first rejects categories outside the usable 7..19 band, then accepts
 * only ITEM_CAT_USABLE_MIN, ITEM_CAT_SUPPORT_B, ITEM_CAT_SUMMON_A and
 * ITEM_CAT_SUMMON_B.
 * NOTE (same execution): the 7..19 range test is shared with shop_can_use_item and
 * world_view_can_use_item; only the trailing four-category filter differs. */
s32 sim_unit_has_magic_command_category(void *entity) {
    s32 isUsable;
    u8 category;

    category = M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
    switch (category) {
    case ITEM_CAT_USABLE_MIN:
    case 8:
    case 9:
    case ITEM_CAT_SUPPORT_A:
    case ITEM_CAT_SUPPORT_B:
    case ITEM_CAT_SUMMON_A:
    case 13:
    case 14:
    case 15:
    case ITEM_CAT_SUMMON_B:
    case 17:
    case 18:
    case ITEM_CAT_USABLE_MAX:
        isUsable = 1;
        break;
    default:
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        isUsable = 0;
        break;
    }
    if (isUsable == 0)
        return 0;
    switch (category) {
    case ITEM_CAT_USABLE_MIN:
    case ITEM_CAT_SUPPORT_B:
    case ITEM_CAT_SUMMON_A:
    case ITEM_CAT_SUMMON_B:
        return 1;
    default:
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 8:
    case 9:
    case ITEM_CAT_SUPPORT_A:
    case 13:
    case 14:
    case 15:
        return 0;
    }
}

/* Returns entry unitIndex of an entity's garrisoned-unit array at SIM_ENT_UNIT_ARRAY
 * (+512), whose length lives at SIM_ENT_UNIT_ARRAY_COUNT. Producers take entry 0 as
 * their target unit; HUD/icon code uses the returned value as a unit reference.
 * No other function shares this byte-identical execution. */
s32 sim_entity_get_garrisoned_unit(void *entity, s32 unitIndex) {
    return M2C_FIELD(M2C_FIELD(entity, void **, SIM_ENT_UNIT_ARRAY), s32 *, unitIndex * 4);
}

void sim_unit_magic_command_list_push(void *unit, s32 commandId) {
    void array_s32_push(void *, s32);
    s32 array_s32_erase_at(void *, s32);
    volatile s32 *count;

    /* Appends a magic-command id to the unit's growable id list, first erasing the
     * newest (last) ids until at most SIM_UNIT_MAGIC_COMMAND_LIST_MAX remain.
     * NOTE (same execution): scripting_macro_case25_register_magic_command checks the
     * same SIM_UNIT_MAGIC_COMMAND_LIST_COUNT before pushing, and sim_unit_magic_command_list_clear resets
     * this same list through array_reset_count. */
    count = (volatile s32 *)(unit + SIM_UNIT_MAGIC_COMMAND_LIST_COUNT);
    if (*count > SIM_UNIT_MAGIC_COMMAND_LIST_MAX) {
        do {
            array_s32_erase_at(unit + SIM_UNIT_MAGIC_COMMAND_LIST, *count - 1);
        } while (*count > SIM_UNIT_MAGIC_COMMAND_LIST_MAX);
    }
    array_s32_push(unit + SIM_UNIT_MAGIC_COMMAND_LIST, commandId);
}

/* Clear a sim unit's growable magic-command id list by delegating to
 * array_reset_count on the array at SIM_UNIT_MAGIC_COMMAND_LIST.
 * NOTE (same execution): sim_unit_magic_command_list_push trims this same list;
 * the other array_reset_count wrappers share this tail-call shape with a
 * different array offset. */
void sim_unit_magic_command_list_clear(s32 unit) {
    M2C_UNK array_reset_count(s32);

    /* Clear a unit's growable magic-command list by zeroing its live element count;
     * the backing storage is kept. NOTE (same execution): the offset-then-tail-call
     * shape is shared with hud_graphic_archive_teardown, hud_graphic_archive_finish,
     * func_020fa06c, palette_ref_init_from_field_state and field_query_pos_kind_category_present, which tail-call another helper
     * at another offset. */
    array_reset_count(unit + SIM_UNIT_MAGIC_COMMAND_LIST);
}

s32 entity_info_has_no_target(void *unit) {
    /* Returns 1 when the unit's info block has no target selected (its +102 u16
     * target id holds the UNIT_INFO_NO_TARGET sentinel), 0 when a target id is set.
     * NOTE (same execution): entity_info_has_target is the same field test with the
     * opposite comparison; no byte-identical twin. */
    if (M2C_FIELD(UNIT_INFO_BLOCK(unit), u16 *, UNIT_INFO_TARGET_ID) == UNIT_INFO_NO_TARGET) {
        return 1;
    }
    return 0;
}

s32 entity_info_has_target(void *entity) {
    /* Complement of entity_info_has_no_target: true when the u16 target ref in
     * the entity's info-detail record is not the 65535 "no target" sentinel.
     * NOTE (same execution): entity_info_has_no_target reads the same field with
     * the opposite comparison and the same 1/0 return shape. */
    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u16 *, SIM_ENT_INFO_TARGET_REF) != SIM_ENT_INFO_NO_TARGET) {
        return 1;
    }
    return 0;
}

/* Returns whether the unit selected by selectedRef lies within the acting unit's
 * attack range. Enumerates the actor's footprint tiles, finds the one nearest the
 * selected unit, then tests the selected unit's footprint against the min/max
 * range ring from the actor's info block (maxRangeOverride 255 keeps the info
 * block's value). A missing actor info ref or selected unit returns 0.
 * NOTE (same execution): no byte-for-byte twin exists. The closest relative,
 * sim_attack_is_target_in_range_fixed, uses a fixed action position and inlines
 * the ring test instead of calling footprint_target_in_range. */
s32 can_actor_attack_ref(void *actor, s32 selectedRef, s32 maxRangeOverride) {
    void *get_selected_unit(s32);
    s32 catalog_get_part_offset(s32);
    s32 get_unit_board_pos(void *, s32);
    void copy_byte_board_pos(u8 *, s32);
    void stack_pos_list_init(u8 *, s32);
    void collect_footprint_area_positions(u8 *, s32, s32);
    s32 board_pos_list_nearest_index(u8 *, u8 *);
    void *stack_pos_list_get_ref(void *, s32);
    s32 footprint_target_in_range(u8 *, u8 *, u8 *, s32, s32);
    void stack_pos_list_destructor(u8 *);
    u8 actorTiles[160];
    u8 selectedFootprint[8];
    u8 selectedPos[8];
    u8 nearestTile[8];
    void *selectedUnit;
    s32 partOffset;
    s32 maxRange;
    s32 minRadius;
    void *info;
    if (entity_info_has_no_target(actor) == 0 && entity_info_has_target(actor) == 0)
        return 0;
    selectedUnit = get_selected_unit(selectedRef);
    if (selectedUnit == 0)
        return 0;
    copy_byte_board_pos(selectedFootprint, catalog_get_part_offset(M2C_FIELD(selectedUnit, s32 *, SIM_ENT_INFO_PTR)));
    copy_byte_board_pos(selectedPos, get_unit_board_pos(selectedUnit, 0));
    info = UNIT_INFO_BLOCK(actor);
    maxRange = M2C_FIELD(info, u8 *, ENTITY_INFO_MAX_RANGE);
    minRadius = M2C_FIELD(info, u8 *, ENTITY_INFO_MIN_RANGE);
    if (maxRangeOverride != 255)
        maxRange = maxRangeOverride;
    stack_pos_list_init(actorTiles, 1);
    partOffset = catalog_get_part_offset(M2C_FIELD(actor, s32 *, SIM_ENT_INFO_PTR));
    collect_footprint_area_positions(actorTiles, partOffset, get_unit_board_pos(actor, 0));
    copy_byte_board_pos(nearestTile, stack_pos_list_get_ref(actorTiles, board_pos_list_nearest_index(actorTiles, selectedPos)));
    if (footprint_target_in_range(selectedFootprint, selectedPos, nearestTile, minRadius, maxRange) != 0) {
        stack_pos_list_destructor(actorTiles);
        return 1;
    }
    stack_pos_list_destructor(actorTiles);
    return 0;
}

void unit_deactivate(void *unit, M2C_UNK exitKind) {
    M2C_UNK sim_entity_set_queued_action(void *, s32, M2C_UNK *, s32);
    s32 sim_die_entity_command_create(M2C_UNK);
    M2C_UNK dir_effect_decrement_entity_count(s32, void *);
    s32 sim_dir_effect_get(void *);
    s32 dirEffectRef;

    /* Deactivate a sim unit: ignore it if it is no longer selectable at its tile;
     * otherwise queue the exit/die effect action unless the query+marker release
     * has already run, decrement the team's direction-effect entity count via the
     * unit's team-ref slot, and clear the selectable flag. NOTE (same execution):
     * no byte-identical twin exists; sim_unit_track_particle_effect / entity_track_effect share only
     * the allocate-or-release effect skeleton with different offsets and ids. */
    if (M2C_FIELD(unit, u8 *, UNIT_AT_POS_SELECTABLE) == 0) {
        return;
    }
    if (M2C_FIELD(unit, u8 *, SIM_ENT_RELEASED_FLAG) == 0) {
        sim_entity_set_queued_action(unit, sim_die_entity_command_create(exitKind), &g_sim_effect_alloc_tag, 821);
    }
    dirEffectRef = sim_dir_effect_get(unit + SIM_ENT_DIR_EFFECT);
    if (dirEffectRef != 0) {
        dir_effect_decrement_entity_count(dirEffectRef, unit);
    }
    M2C_FIELD(unit, u8 *, UNIT_AT_POS_SELECTABLE) = 0U;
}

#pragma peephole off
/* Sim-unit / item value-change handler.
 * Writes value into the tracked value at +416, then posts the messages that
 * go with the change: a repeat announcement when the value drops, kind-based
 * follow-up events, name/threshold text for entries 120-126, and a full-value
 * message when value reaches the maximum at +98.  At zero the value display
 * is closed through unit_deactivate.
 * No other function has this same execution; func_0205f124 and sim_unit_move_to_valid_tile
 * repeat the kind/kind-threshold classification just before calling here. */
void sim_unit_value_update(void *unit, u32 value) {
    u8 *unitData = unit;
    u32 tmp, elapsed, msg;
    s32 kind, notify;
    u8 nameBuf[8], threshNameBuf[8];
    u32 msgParam;
    s16 newPct, oldPct;
    u16 maxValue, id;
    if (!unitData[551])
        return;
    tmp = rng_get_context();
    elapsed = *(u32 *)((u8 *)tmp + 2228) - *(u32 *)(unitData + 420);
    if (*(u8 *)((u8 *)getInputFlags() + 13) && !*(u8 *)((u8 *)*(u32 *)((u8 *)*(u32 *)(unitData + 352) + 8) + 92)) {
        get_query_state();
        tmp = get_queried_team_ref();
        if (unitData[228] == *(u8 *)tmp && value < *(u16 *)(unitData + 416)) {
            value = *(u16 *)(unitData + 416);
            if (!*(u32 *)(unitData + 420) || elapsed > 450) {
                tmp = rng_get_context();
                *(u32 *)(unitData + 420) = *(u32 *)((u8 *)tmp + 2228);
                tmp = rng_get_context();
                msg = entity_sim_event_kind_54_create(unitData + 220);
                AddText((u8 *)tmp + 48, msg);
            } else if (*(u32 *)(g_item_objects + 368))
                world_view_refresh_query_marker_pos(*(u32 *)(g_item_objects + 368), unitData + 220);
        }
    }
    kind = *(u8 *)((u8 *)*(u32 *)((u8 *)*(u32 *)(unitData + 352) + 8) + 92);
    switch (kind) {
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
        notify = 1;
        break;
    default:
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        notify = 0;
        break;
    }
    if (!notify || unitData[558] > 1) {
        if (*(u16 *)(unitData + 416) > value && value && *(s32 *)(unitData + 468) > 0 && !unit_has_action_type(unit, 24) && !unit_has_action_type(unit, 25)) {
            if (!*(u32 *)(unitData + 420) || elapsed > 450) {
                tmp = rng_get_context();
                *(u32 *)(unitData + 420) = *(u32 *)((u8 *)tmp + 2228);
                tmp = rng_get_context();
                msg = entity_sim_event_kind_54_create(unitData + 220);
                AddText((u8 *)tmp + 48, msg);
            } else if (*(u32 *)(g_item_objects + 368))
                world_view_refresh_query_marker_pos(*(u32 *)(g_item_objects + 368), unitData + 220);
        }
    }
    kind = *(u8 *)((u8 *)*(u32 *)((u8 *)*(u32 *)(unitData + 352) + 8) + 92);
    switch (kind) {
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
        notify = 1;
        break;
    default:
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        notify = 0;
        break;
    }
    if (!notify) {
        if ((s16)(*(s16 *)(unitData + 416) - (s16)value) >= 1) {
            msgParam = 0;
            tmp = effect_create_from_factory(44, unitData + 220, &msgParam);
            if (tmp != (u32)~0)
                entity_track_effect(unit, tmp);
        }
    } else if ((s16)(*(s16 *)(unitData + 416) - (s16)value) >= 1) {
        msgParam = 0;
        tmp = effect_create_from_factory(45, unitData + 220, &msgParam);
        tmp = effect_find_by_id(tmp);
        if (tmp)
            *(u8 *)((u8 *)tmp + 69) = 1;
    }
    id = *(u16 *)((u8 *)*(u32 *)((u8 *)*(u32 *)(unitData + 224) + 4) + 4);
    if (id >= 121 && id <= 126) {
        copy_byte_board_pos(nameBuf, get_unit_board_pos(unit, 0));
        tmp = rng_get_context();
        msg = map_changed_text_effect_create(nameBuf, &g_sim_effect_alloc_tag, 944);
        AddText((u8 *)tmp + 48, msg);
    }
    id = *(u16 *)((u8 *)*(u32 *)((u8 *)*(u32 *)(unitData + 224) + 4) + 4);
    if (id == 120) {
        maxValue = *(u16 *)((u8 *)*(u32 *)((u8 *)*(u32 *)(unitData + 352) + 8) + 98);
        newPct = (s16)(value * 100 / maxValue);
        oldPct = (s16)(*(u16 *)(unitData + 416) * 100 / maxValue);
        notify = 0;
        if (newPct < 33) {
            if (oldPct > 33 || (oldPct < 33 && newPct == 0))
                notify = 1;
        } else if (newPct < 66) {
            if (oldPct > 66 || oldPct < 33)
                notify = 1;
        } else if (oldPct < 66)
            notify = 1;
        if (notify) {
            copy_byte_board_pos(threshNameBuf, get_unit_board_pos(unit, 0));
            tmp = rng_get_context();
            msg = map_changed_text_effect_create(threshNameBuf, &g_sim_effect_alloc_tag, 989);
            AddText((u8 *)tmp + 48, msg);
        }
    }
    if (*(u16 *)(unitData + 416) < value && value == *(u16 *)((u8 *)*(u32 *)((u8 *)*(u32 *)(unitData + 352) + 8) + 98)) {
        tmp = rng_get_context();
        msg = entity_sim_event_kind_53_create(unitData + 220);
        AddText((u8 *)tmp + 48, msg);
    }
    *(u16 *)(unitData + 416) = value;
    if (!*(u16 *)(unitData + 416))
        unit_deactivate(unit, 0);
    return;
}
#pragma peephole reset
/* Store a unit's current magic resource at SIM_ENT_CUR_MAGIC (+418). Plain setter
 * with no clamping or side effects; callers such as sim_unit_refill_magic_if_selectable
 * and spell_target_check_range clamp to the unit-info cap before calling it.
 * SAME EXECUTION: no byte-identical twin; sim_unit_value_update writes the other
 * resource (HP at SIM_ENT_CUR_VALUE/+416) with a large effect/text body. */
void sim_unit_set_current_magic(void *unit, u16 magic) {
    M2C_FIELD(unit, u16 *, SIM_ENT_CUR_MAGIC) = magic;
}

/* Store a sim entity's build-progress percentage (0..100). While construction
 * is in progress (1..99) nothing else happens; at 0 or 100 the entity is
 * (re)registered with its owning team query by adding its board cursor pair
 * through sim_team_query_add_or_remove_pos. SAME EXECUTION: no byte-identical
 * twin; the team-query add tail is shared with the sim_team query helpers in
 * main_02084C60.c. */
void sim_set_entity_build_progress(void *entity, u8 progress) {
    s32 sim_dir_effect_get(void *);
    void sim_team_query_add_or_remove_pos(s32, Vec2b, s32);
    u8 teamRef;
    s32 teamQuery;

    *(u8 *)((u8 *)entity + SIM_ENT_BUILD_PROGRESS) = progress;
    if ((u32)(progress & 255) < SIM_ENT_BUILD_PROGRESS_FULL && (u32)(progress & 255) != 0) {
        return;
    }
    teamRef = *(u8 *)((u8 *)entity + SIM_ENT_TEAM_REF);
    teamQuery = sim_dir_effect_get(&teamRef);
    if (!teamQuery) {
        return;
    }
    sim_team_query_add_or_remove_pos(teamQuery, *(Vec2b *)((u8 *)entity + SIM_ENT_CURSOR_PAIR), 1);
}

/* Appends a board Ref to a sim unit's magic-influence list and marks the unit's stats
 * dirty so sim_unit_refresh_magic_stats rebuilds them.
 * NOTE (same execution): the copy-the-pair-then-push shape is shared with
 * unit_pos_list_register_pair, sim_projectile_add_entity_ref and dir_effect_add_own_pos,
 * but no whole function here is byte-identical to another. */
void sim_unit_add_influence_ref(void *unit, Vec2b *influenceRef) {
    void pair_vector_push_back(void *, Vec2b);
    pair_vector_push_back((u8 *)unit + SIM_UNIT_INFLUENCE_REFS, *influenceRef);
    *(u8 *)((u8 *)unit + SIM_UNIT_STATS_DIRTY) = 1;
}

/* Collectable-item dispatch case 0: raise a unit's current value by
 * SIM_UNIT_VALUE_REFILL_STEP toward its catalog maximum and apply the change with
 * sim_unit_value_update; returns 1 only when the value actually changed.
 * NOTE (same execution): sim_unit_refill_magic_if_selectable performs the same
 * raise-and-clamp on magic (+418/+100) but adds a selectable gate and a different
 * setter, so no byte-identical twin exists. */
s32 sim_unit_refill_value(void *unit) {
    u16 current = M2C_FIELD(unit, u16 *, SIM_ENT_CUR_VALUE);
    u16 target = current + SIM_UNIT_VALUE_REFILL_STEP;
    u16 cap = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u16 *, SIM_ENT_MAX_VALUE);

    if (cap < target) {
        target = cap;
    }
    if (target == current) {
        return 0;
    }
    sim_unit_value_update(unit, target);
    return 1;
}

/* Collectable-item dispatch case 1: raise a selectable unit's current magic by
 * 100, clamped to its unit-info cap, and write it back through
 * sim_unit_set_current_magic; returns 1 only when the value changed.
 * SAME EXECUTION: no byte-identical twin; sim_unit_refill_value raises HP at
 * SIM_ENT_CUR_VALUE/SIM_ENT_MAX_VALUE and calls sim_unit_value_update without
 * a selectable gate, so the two refills are not byte-identical. */
s32 sim_unit_refill_magic_if_selectable(void *unit) {
    u16 current = *(u16 *)((u8 *)unit + SIM_ENT_CUR_MAGIC);
    u16 target = current + 100;
    u16 cap = *(u16 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)unit + SIM_ENT_UNIT_INFO) + SIM_ENT_UNIT_INFO_DETAIL) + UNIT_INFO_MAX_MAGIC);

    if (cap < target) {
        target = cap;
    }
    if (target != current && *(u8 *)((u8 *)unit + UNIT_AT_POS_SELECTABLE)) {
        sim_unit_set_current_magic(unit, target);
        return 1;
    }
    return 0;
}

/*
 * If the unit's SIM_ENT_TEAM_REF matches the team ref resolved from the current
 * query, record its object id for this skirmish unit and show message 113 at the
 * unit's board position for 3 seconds.  The message is skipped while the
 * selection cursor lerp is active and g_query_message_gate is 1.
 * NOTE (same execution): sim_unit_post_item_message_112 is byte-identical in structure, differing
 * only in its recorder helper and message id (112); sim_unit_post_usage_message
 * shares the same selected-unit gate.
 */
s32 sim_unit_post_query_object_message(void *unit, M2C_UNK object_id) {
    M2C_UNK get_query_state();
    u8 *get_query_team_ref();
    M2C_UNK skirmish_register_query_object(M2C_UNK);
    M2C_UNK show_message(M2C_UNK, M2C_UNK *, s32);
    M2C_UNK point2d_init(M2C_UNK *);
    M2C_UNK board_pos_copy(M2C_UNK *, M2C_UNK *);
    s64 cursor_point;
    s64 message_point;
    s32 is_queried_unit;

    is_queried_unit = 0;
    get_query_state();
    if (M2C_FIELD(unit, u8 *, SIM_ENT_TEAM_REF) == *get_query_team_ref()) {
        is_queried_unit = 1;
    }
    if ((is_queried_unit != 0) && ((skirmish_register_query_object(object_id), (M2C_FIELD(&g_selection_cursor_lerp, u8 *, LERP_ACTIVE) == 0)) || (g_query_message_gate != 1))) {
        point2d_init(&cursor_point);
        board_pos_copy(&message_point, &cursor_point);
        show_message(QUERY_OBJECT_MESSAGE_ID, &message_point, QUERY_OBJECT_MESSAGE_MS);
    }
    return is_queried_unit;
}

s32 sim_unit_post_item_message_112(void *unit, M2C_UNK itemId) {
    M2C_UNK get_query_state();
    u8 *get_query_team_ref();
    M2C_UNK skirmish_register_item_object(M2C_UNK);
    M2C_UNK show_message(M2C_UNK, M2C_UNK *, s32);
    M2C_UNK point2d_init(M2C_UNK *);
    M2C_UNK board_pos_copy(M2C_UNK *, M2C_UNK *);
    s64 point;
    s64 boardPos;
    s32 isSelected;

    /* If `unit` belongs to the active query's team, record `itemId` in its skirmish
     * stats and register the catalog object, then post selection-panel message 112
     * at the unit's board position for 3 s when the cursor lerp is idle or the
     * global message flag allows it. Returns whether the team matched.
     * NOTE (same execution): sim_unit_post_query_object_message (message 113, stat +4) and
     * sim_unit_post_usage_message (message 111, use count) share this same
     * selected-unit gate and display shape; only the recorded field, side effect
     * and message id differ. */
    isSelected = 0;
    get_query_state();
    if (M2C_FIELD(unit, u8 *, SIM_ENT_TEAM_REF) == *get_query_team_ref()) {
        isSelected = 1;
    }
    if ((isSelected != 0) && ((skirmish_register_item_object(itemId), (M2C_FIELD(&g_selection_cursor_lerp, u8 *, LERP_ACTIVE) == 0)) || (g_query_message_gate != 1))) {
        point2d_init(&point);
        board_pos_copy(&boardPos, &point);
        show_message(SIM_UNIT_ITEM_MSG_ID, &boardPos, SIM_UNIT_MSG_DISPLAY_MS);
    }
    return isSelected;
}

/* If the queried unit is `unit`, bump its skirmish use count and post message
   111 ("%d%d": the new count and a session byte) on the selection panel for
   3000 ms.  NOTE (same execution): the display call show_message_from_text_object used here is
   a byte-for-byte twin of show_message; the sibling handlers sim_unit_post_query_object_message /
   sim_unit_post_item_message_112 use the same selected-unit gate with different message ids. */
s32 sim_unit_post_usage_message(void *unit) {
    M2C_UNK AddText(s32, s32);
    M2C_UNK text_build_message(M2C_UNK *, M2C_UNK, M2C_UNK *, u16, s32);
    s32 rng_get_context();
    s32 collected_coin_sim_event_create();
    M2C_UNK get_query_state();
    u8 *get_query_team_ref();
    M2C_UNK bump_unit_use_count(u8);
    M2C_UNK show_message_from_text_object(M2C_UNK *, M2C_UNK *, s32);
    M2C_UNK text_init(M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    M2C_UNK board_pos_copy(M2C_UNK *, M2C_UNK *);
    M2C_UNK point2d_init(M2C_UNK *);
    u8 textBuf[12];
    u8 pointBuf[8];
    u8 displayBuf[8];
    u32 isSelected = 0;
    s32 ctx;

    get_query_state();
    if (M2C_FIELD(unit, u8 *, SIM_ENT_TEAM_REF) == *get_query_team_ref()) {
        isSelected = 1;
    }
    if (isSelected && (ctx = rng_get_context(), AddText(ctx + 48, collected_coin_sim_event_create()),
                       bump_unit_use_count(M2C_FIELD(&g_skirmish_session_state, u8 *, SKIRMISH_ACTION_UNIT_INDEX)),
                       M2C_FIELD(&g_selection_cursor_lerp, u8 *, LERP_ACTIVE) == 0 || g_query_message_gate != 1)) {
        text_init(textBuf);
        point2d_init(pointBuf);
        text_build_message(textBuf, 111, &g_use_count_message_format,
                           *(u16 *)((u8 *)&g_skirmish_use_counts + M2C_FIELD(&g_skirmish_session_state, u8 *, SKIRMISH_ACTION_UNIT_INDEX) * SKIRMISH_UNIT_STAT_STRIDE),
                           M2C_FIELD(&g_skirmish_session_state, u8 *, SKIRMISH_ACTION_SECOND_ARG));
        board_pos_copy(displayBuf, pointBuf);
        show_message_from_text_object(textBuf, displayBuf, 3000);
        text_free(textBuf);
    }
    return isSelected;
}

/* Grant the acting unit's team a direction-effect gain: look up the team's
 * direction effect from the unit's SIM_ENT_DIR_EFFECT field, add 1000 (150 in
 * reduced-gain query mode) to it and to the team's skirmish tally, then reuse the
 * lookup local as the team id.  Returns 1 when a direction effect was found.
 * NOTE (same execution): the harvest-engineer and idle-mine completion handlers
 * run the same add-value + tally pair with a computed gain. */
s32 sim_unit_post_dir_effect_message(void *unit) {
    s32 get_other_team_state(void *);
    s32 get_query_state();
    M2C_UNK sim_dir_effect_add_value(s32, s32);
    s32 sim_team_get_id(s32);
    M2C_UNK skirmish_add_team_dir_effect_score(s32, s32);
    s32 dirEffect = get_other_team_state(unit + SIM_ENT_DIR_EFFECT);
    s32 gain;
    if (dirEffect != 0) {
        gain = SIM_DIR_EFFECT_GAIN_NORMAL;
        if (M2C_FIELD((void *)get_query_state(), s32 *, QUERY_STATE_MODE) == QUERY_STATE_MODE_REDUCED_GAIN)
            gain = SIM_DIR_EFFECT_GAIN_MODE_2;
        sim_dir_effect_add_value(dirEffect, gain);
        dirEffect = sim_team_get_id(dirEffect);
        skirmish_add_team_dir_effect_score(dirEffect, gain);
        return 1;
    }
    return 0;
}

void sim_unit_remove_influence_ref(void *unit) {
    s32 magic_ref_list_index_of(s32);
    M2C_UNK pair_vector_take(M2C_UNK *, s32, s32);
    M2C_UNK removedPair;

    /* Remove the influence marker matching the caller's tile (which rides through
     * unchanged in r1 into magic_ref_list_index_of) from the unit's
     * SIM_UNIT_INFLUENCE_REFS vector and raise SIM_UNIT_STATS_DIRTY. SAME EXECUTION
     * (r1 forwarding): spell_query_pos_update_current; find-then-remove shape is
     * shared with spell_source_ref_remove and unit_pos_list_remove_ref, but their
     * vectors and comparators differ, so none is a byte-identical whole-function twin. */
    pair_vector_take(&removedPair, unit + SIM_UNIT_INFLUENCE_REFS, magic_ref_list_index_of(unit + SIM_UNIT_INFLUENCE_REFS));
    M2C_FIELD(unit, s8 *, SIM_UNIT_STATS_DIRTY) = 1;
}

/* Tail-call the world-scaled stats getter for this sim entity: forward the stats
 * sub-record at SIM_ENT_STATS_BASE (unit + 356) to get_scaled_sim_offset, which
 * scales its +8 field by the sim world scale. SAME EXECUTION:
 * sim_unit_stats_one_field_ptr, unit_get_stat_22, sim_unit_get_body_radius and
 * sim_unit_yield_count_get are sibling thunks that forward the same stats base
 * to different per-field getters, each tail-calling with no second argument. */
void sim_bridge_slot_02(s32 unit) {
    M2C_UNK get_scaled_sim_offset(s32);
    get_scaled_sim_offset(unit + SIM_ENT_STATS_BASE);
}

/* Tail-call the getter for the unit's stats +16 "one" field (Q12 1.0, seeded by
 * unit_stats_seed_from_catalog): forward the stats sub-record at SIM_ENT_STATS_BASE
 * to unit_stats_stat_16_addr, which returns base + 16. SAME EXECUTION:
 * sim_bridge_slot_02, unit_get_stat_22, sim_unit_get_body_radius and sim_unit_yield_count_get are sibling
 * thunks that also forward arg0 + SIM_ENT_STATS_BASE; each tail-calls a different
 * per-field getter with no second argument. */
void sim_unit_stats_one_field_ptr(s32 unit) {
    M2C_UNK unit_stats_stat_16_addr(s32);
    unit_stats_stat_16_addr(unit + SIM_ENT_STATS_BASE);
}

void unit_get_stat_22(s32 unit) {
    M2C_UNK unit_stats_get_stat_22(s32);

    /* Tail-call the getter for this unit's stats sub-record +22 stat, forwarding
     * unit + SIM_ENT_STATS_BASE with no second argument. NOTE (same execution):
     * sim_bridge_slot_02, sim_unit_stats_one_field_ptr, sim_unit_get_body_radius
     * and sim_unit_yield_count_get are sibling thunks forwarding the same stats
     * base to different per-field getters. */
    unit_stats_get_stat_22(unit + SIM_ENT_STATS_BASE);
}

/* Tail-call the catalog pair stat for this unit against another entity's catalog:
 * the unit's stats sub-record at SIM_ENT_STATS_BASE supplies stat 12 and the
 * unit's own catalog id, while the other entity's SIM_ENT_UNIT_INFO supplies
 * the rival catalog id.
 * SAME EXECUTION: no byte-identical whole-function twin -- the sibling thunks
 * sim_bridge_slot_02/sim_unit_stats_one_field_ptr/unit_get_stat_22/sim_unit_get_body_radius/sim_unit_yield_count_get
 * forward arg0 + SIM_ENT_STATS_BASE too, but each calls a different callee and
 * passes no second argument. */
void unit_pair_stat_vs_entity(s32 unit, void *otherUnit) {
    M2C_UNK unit_pair_stat_with_catalog_modifier(s32, s32);
    unit_pair_stat_with_catalog_modifier(unit + SIM_ENT_STATS_BASE, M2C_FIELD(otherUnit, s32 *, SIM_ENT_UNIT_INFO));
}

/* Tail-call the body-radius getter for this unit: forward the stats sub-record at
 * SIM_ENT_STATS_BASE (unit + 356) with no second argument; the callee returns the
 * catalog-seeded u8 at UNIT_STATS_STAT_20, which combat callers use as a fixed-point
 * radius. NOTE (same execution): sim_bridge_slot_02, sim_unit_stats_one_field_ptr,
 * unit_get_stat_22 and sim_unit_yield_count_get are sibling thunks that forward the
 * same base to other per-field getters. */
void sim_unit_get_body_radius(s32 unit) {
    M2C_UNK unit_stats_get_body_radius(s32);
    unit_stats_get_body_radius(unit + SIM_ENT_STATS_BASE);
}

void sim_unit_yield_count_get(s32 unit) {
    M2C_UNK unit_stats_yield_count_get(s32);

    /* Harvest yield of a unit: forward its stats sub-record to the shared yield-count
     * getter, which reads the u16 at UNIT_STATS_STAT_24. NOTE (same execution): this
     * thunk has the same shape as sim_unit_get_body_radius, unit_get_stat_22,
     * sim_unit_stats_one_field_ptr and sim_bridge_slot_02 - each forwards
     * unit + SIM_ENT_STATS_BASE but tail-calls a different per-field getter. */
    unit_stats_yield_count_get(unit + SIM_ENT_STATS_BASE);
}
