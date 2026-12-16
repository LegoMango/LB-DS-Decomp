/* 25 functions from 0x02069B94 to 0x0206AB94 (main), found by ds-decomp. */
#include "common.h"

extern u8 g_rng_range_table[12];

void *entity_command_base_release(void *arg0);

void *getInputFlags(void);
void sim_entity_clear_placement(void);
void Entity_AttackPendingTargets(void *);
void sim_dir_effect_add_value(void *, s32);
void *get_entity_at_queried_pos();
void release_unit_at_queried_pos(void *);
void *get_current_ref(void);
void *get_other_team_state(void *);
/* Steps a structure-construction command slot. Step 11 picks a result phase from
 * the queried entity, step 2 resolves the selected unit and spawns the build
 * effect plus the team-ref/icon update, step 13 classifies the entity state and
 * step 3 queues the cleanup effect; the outcome is written to slot+24 (s32).
 *
 * Same execution: across the construct/die command families the _05 slots are
 * empty, the _06 slots only park, the _07 slots park and refresh, and the die
 * _10/_11 slots both just return 0. This _00 handler has no byte-identical twin
 * (the construct_multiple _00 handler shares the switch shape but not the
 * states or constants). */
void sim_construct_structure_entity_command_slot_00(void *slot, s32 step, void *entity) {
    void *get_selected_unit(void *);
    s32 sim_create_entity_action(void);
    void sim_entity_set_queued_action(void *, s32, void *, s32);
    s32 get_hud_context(void);
    void Hud_SetIconByType(s32, s32, s32);
    s32 classify_queued_action_kind(void *);
    s32 sim_create_widget_class_74_action(void *, s32, void *);
    extern void sim_enqueue_action(s32);
    extern void *data_02149ae4;

    switch (step) {
    case 11:
        switch (*(s32 *)((u8 *)entity + 44)) {
        case 1:
            *(s32 *)((u8 *)slot + 24) = 0;
            return;
        case 3:
            *(s32 *)((u8 *)slot + 24) = 7;
            return;
        case 2:
            *(u8 *)((u8 *)slot + 45) = 0;
            *(s32 *)((u8 *)slot + 24) = 1;
            return;
        default:
            *(s32 *)((u8 *)slot + 24) = 7;
            return;
        }
    case 2:
        if (*(s32 *)((u8 *)entity + 20) == 2) {
            void *unit;
            s32 effectId;
            *(s32 *)((u8 *)slot + 24) = 3;
            *(s32 *)((u8 *)entity + 20) = 3;
            unit = get_selected_unit((u8 *)slot + 40);
            if (unit == NULL) {
                *(s32 *)((u8 *)slot + 24) = 7;
                return;
            }
            effectId = sim_create_entity_action();
            if (effectId == 0) {
                *(s32 *)((u8 *)slot + 24) = 7;
                return;
            }
            sim_entity_set_queued_action(unit, effectId, &data_02149ae4, 1068);
            {
                s32 manager = get_hud_context();
                ((void (*)(s32, TeamRef, s32))Hud_SetIconByType)(manager, *(TeamRef *)((u8 *)slot + 40), 0);
            }
            return;
        }
        if (get_selected_unit((u8 *)slot + 40) == NULL) {
            *(s32 *)((u8 *)slot + 24) = 6;
        } else {
            *(s32 *)((u8 *)slot + 24) = 7;
        }
        return;
    case 13:
        if (classify_queued_action_kind(entity) == 0) {
            *(s32 *)((u8 *)slot + 24) = 4;
            return;
        }
        if (classify_queued_action_kind(entity) == 1) {
            *(s32 *)((u8 *)slot + 24) = 3;
            return;
        }
        *(s32 *)((u8 *)slot + 24) = 7;
        return;
    case 3:
        ((void (*)(void *, s32))sim_enqueue_action)(slot, sim_create_widget_class_74_action(slot, 3, (u8 *)slot + 40));
        return;
    case 10:
    default:
        return;
    }
}

/* Finalizes a single-structure construction command: releases the queried
 * entity's placement when requested, adds the team's direction-effect value,
 * copies the current ref onto the entity and into the command's team-ref pair,
 * clears the one-shot flags and parks the command in result phase 6. NOTE (same
 * execution): this is the single-structure counterpart of sim_construct_multiple_entity_command_finalize, which
 * finalizes the sibling command with the same flag roles at +82/+83/+84 but no
 * entity-ref copy. */
void sim_construct_structure_entity_command_finalize(void *command, void *manager) {
    void *entity;
    void *dirEffect;
    u8 *currentRef;

    entity = get_entity_at_queried_pos((u8 *)command + STRUCT_CONSTRUCT_SAVE_PAIR40);
    if (*(u8 *)((u8 *)command + STRUCT_CONSTRUCT_CLEAR_PLACE) != 0 && entity != NULL) {
        sim_entity_clear_placement();
        *(u8 *)((u8 *)command + STRUCT_CONSTRUCT_CLEAR_PLACE) = 0;
    }
    if (*(u8 *)((u8 *)command + STRUCT_CONSTRUCT_DIR_EFFECT) != 0) {
        dirEffect = get_other_team_state((u8 *)manager + 228);
        if (dirEffect != NULL) {
            sim_dir_effect_add_value(dirEffect, (*(u8 *)((u8 *)getInputFlags() + 19) != 0)
                                    ? 1
                                    : *(u16 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)command + STRUCT_CONSTRUCT_SAVE_REF) + 8) + 94));
        }
        *(u8 *)((u8 *)command + STRUCT_CONSTRUCT_DIR_EFFECT) = 0;
    }
    if (*(u8 *)((u8 *)command + STRUCT_CONSTRUCT_REFRESH_REF) != 0) {
        if (entity != NULL) {
            Entity_AttackPendingTargets(entity);
            currentRef = (u8 *)get_current_ref();
            *(u8 *)((u8 *)entity + SIM_ENT_TILE_POS) = currentRef[0];
            *(u8 *)((u8 *)entity + SIM_ENT_TILE_POS + 1) = currentRef[1];
        }
        release_unit_at_queried_pos((u8 *)command + STRUCT_CONSTRUCT_SAVE_PAIR40);
        currentRef = (u8 *)get_current_ref();
        *(u8 *)((u8 *)command + STRUCT_CONSTRUCT_SAVE_PAIR40) = currentRef[0];
        *(u8 *)((u8 *)command + STRUCT_CONSTRUCT_SAVE_PAIR40 + 1) = currentRef[1];
        *(u8 *)((u8 *)command + STRUCT_CONSTRUCT_REFRESH_REF) = 0;
    }
    *(s32 *)((u8 *)command + STRUCT_CONSTRUCT_RESULT) = 6;
}

void sim_construct_structure_entity_command_slot_12(void *command) {
    /* SaveState: serialize the single-structure construction command's fields
     * into the save bitstream in fail-fast order (any nonzero return aborts),
     * then call the no-op finish hook. sim_construct_structure_entity_command_slot_13
     * is the LoadState twin and deserializes the same layout; the slot_12 writers
     * of the other command families share this fail-fast writer chain. */
    s32 bitstream_write_byte_pair(void *);
    s32 bitstream_write_u8(s8 *);
    s32 bitstream_write_u32(void *);
    s32 bitstream_write_two_u8(void *);
    s32 bitstream_write_optional_ref(s32);
    s8 stateByte;

    stateByte = (s8)M2C_FIELD(command, s32 *, STRUCT_CONSTRUCT_SAVE_STATE);
    if (bitstream_write_u8(&stateByte) != 0) {
        return;
    }
    if (bitstream_write_optional_ref(M2C_FIELD(command, s32 *, STRUCT_CONSTRUCT_SAVE_REF)) != 0) {
        return;
    }
    if (bitstream_write_two_u8(command + STRUCT_CONSTRUCT_SAVE_PAIR32) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(command + STRUCT_CONSTRUCT_SAVE_PAIR40) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(command + STRUCT_CONSTRUCT_SAVE_U8_42) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(command + STRUCT_CONSTRUCT_SAVE_U8_43) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(command + STRUCT_CONSTRUCT_SAVE_U8_44) != 0) {
        return;
    }
    if (bitstream_write_u8(command + STRUCT_CONSTRUCT_SAVE_U8_45) != 0) {
        return;
    }
    if (bitstream_write_two_u8(command + STRUCT_CONSTRUCT_SAVE_PAIR48) != 0) {
        return;
    }
    if (bitstream_write_u32(command + STRUCT_CONSTRUCT_SAVE_U32_56) != 0) {
        return;
    }
    entity_command_save_finish(command);
}

void sim_construct_structure_entity_command_slot_13(void *command) {
    s32 bitstream_read_byte_pair(void *);
    s32 bitstream_read_u8(u8 *);
    s32 bitstream_read_u32(void *);
    s32 bitstream_read_two_u8(void *);
    s32 bitstream_read_optional_ref(s32);
    u8 stateByte;

    /* LoadState (vtable slot 13) for the construct-structure entity command: read
     * the command fields back from the save bitstream in fail-fast order (any
     * nonzero return aborts), then call the no-op finish hook entity_command_load_finish.
     * NOTE (same execution): this is the LoadState twin of slot_12 above and reads
     * the exact same STRUCT_CONSTRUCT_SAVE_* layout; the other command slot_13
     * readers run the same reader chain with their own command layouts. */
    if (bitstream_read_u8(&stateByte) != 0) {
        return;
    }
    M2C_FIELD(command, s32 *, STRUCT_CONSTRUCT_SAVE_STATE) = (s32)stateByte;
    if (bitstream_read_optional_ref(command + STRUCT_CONSTRUCT_SAVE_REF) != 0) {
        return;
    }
    if (bitstream_read_two_u8(command + STRUCT_CONSTRUCT_SAVE_PAIR32) != 0) {
        return;
    }
    if (bitstream_read_byte_pair(command + STRUCT_CONSTRUCT_SAVE_PAIR40) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(command + STRUCT_CONSTRUCT_SAVE_U8_42) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(command + STRUCT_CONSTRUCT_SAVE_U8_43) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(command + STRUCT_CONSTRUCT_SAVE_U8_44) != 0) {
        return;
    }
    if (bitstream_read_u8(command + STRUCT_CONSTRUCT_SAVE_U8_45) != 0) {
        return;
    }
    if (bitstream_read_two_u8(command + STRUCT_CONSTRUCT_SAVE_PAIR48) != 0) {
        return;
    }
    if (bitstream_read_u32(command + STRUCT_CONSTRUCT_SAVE_U32_56) != 0) {
        return;
    }
    entity_command_load_finish(command);
}

/* Deleting destructor (vtable slot 07) of the construct-structure entity command:
 * release the entity-command base, free the command block with effect_free, and
 * return the command pointer to the caller.
 * NOTE (same execution): byte-identical to sim_die_entity_command_slot_07; the
 * matching slot_06 handlers run the same release chain without effect_free. */
s32 sim_construct_structure_entity_command_slot_07(s32 command) {
    M2C_UNK effect_free(s32);
    entity_command_base_release(command);
    effect_free(command);
    return command;
}

/* Vtable slot 06 (release-only) of the construct-structure entity command:
 * tear down the entity-command base without freeing the command block, then
 * return the command pointer. NOTE (same execution): byte-identical to
 * sim_die_entity_command_slot_06; the matching slot_07 handlers run the same
 * release chain followed by effect_free. */
s32 sim_construct_structure_entity_command_slot_06(s32 command) {
    entity_command_base_release(command);
    return command;
}

/* Initialise a kind-7 sim-death entity command: install the die-command vtable
 * over the generic base, seed the owner ref and one-shot effect handle to -1,
 * clear the step and death-effect flag bytes, store the caller's exit kind in
 * the force byte, and zero the cleanup countdown.
 * SAME EXECUTION: no byte-identical twin; other entity-command constructors share
 * only the base-init/vtable-install skeleton with different field layouts. */
void *sim_die_entity_command_construct(void *command, s8 exitKind) {
    void *entity_command_base_init(void *, s32);
    extern M2C_UNK g_sim_die_entity_command_vtable;

    entity_command_base_init(command, SIM_DIE_CMD_KIND);
    M2C_FIELD(command, M2C_UNK **, SIM_DIE_CMD_VTABLE) = &g_sim_die_entity_command_vtable;
    M2C_FIELD(command, s32 *, SIM_DIE_CMD_OWNER_REF) = -1;
    M2C_FIELD(command, s32 *, SIM_DIE_CMD_EFFECT_HANDLE) = -1;
    M2C_FIELD(command, u8 *, SIM_DIE_CMD_STEP) = 0;
    M2C_FIELD(command, s8 *, SIM_DIE_CMD_FORCE) = exitKind;
    M2C_FIELD(command, s32 *, SIM_DIE_CMD_CLEANUP_DELAY) = 0;
    M2C_FIELD(command, u8 *, DIE_CMD_DEATH_EFFECT_FLAG) = 0;
    return command;
}

/* Non-deleting destructor (vtable slot 06) of the sim-death entity command:
 * release the entity-command base and return the command pointer to the caller.
 * NOTE (same execution): byte-identical to
 * sim_construct_structure_entity_command_slot_06, which runs the same release
 * chain without a free; the slot_07 handlers add effect_free on top of this. */
s32 sim_die_entity_command_slot_06(s32 command) {
    entity_command_base_release(command);
    return command;
}

s32 sim_die_entity_command_slot_07(s32 command) {
    /* Deleting destructor (vtable slot 07) of the die entity command: release
     * the entity-command base, free the command block, and return the command
     * pointer.  NOTE (same execution): byte-identical to
     * sim_construct_structure_entity_command_slot_07; the matching slot_06
     * handlers run the same release chain without effect_free. */
    entity_command_base_release(command);
    effect_free(command);
    return command;
}

/* Die entity command vtable slot 05: an intentional no-op. The die command
 * overrides only the hooks it needs and leaves this entry with a bare `bx lr`
 * body.
 * SAME EXECUTION (byte-identical): sim_waiting_to_die_entity_command_slot_05,
 * sim_waiting_to_die_entity_command_slot_08 and
 * sim_waiting_to_die_entity_command_slot_09 are the same empty parameterless
 * no-op. */
void sim_die_entity_command_slot_05(void) {
}

/* Steps an entity-death command slot. If the entity has no live target, or the
 * slot's force flag (+33) is set, it clears the target reference and parks the
 * slot; otherwise it deduplicates the entity state's selected units into a
 * team-reference vector, credits their deaths to the per-team counters and
 * discards the state's stale references. One of the sim_die_entity_command_slot_XX
 * handlers: the _10 and _11 handlers have the same execution (both just return 0),
 * as do the die/construct _06 and _07 pairs. */
void sim_die_entity_command_slot_08(void *slot, void *entity) {
    void *get_entity_at_queried_pos();
    s32 has_distinct_parent_ref(void *);
    s32 get_hud_context(void);
    void Hud_SetIconByType(s32, s32, s32);
    void entity_release_command(void *);
    void *ms_to_frames(s32);
    void sim_die_entity_command_arm_death_effect(void *, void *);
    void *get_query_param_pair(void);
    void *get_other_team_state(void *);
    s32 sim_team_get_id(void *);
    void bump_unit_action_counters_extra(s32, s32);
    void array_item_ref_init(void *, s32);
    void *get_selected_unit(void *);
    s32 byte_vector_contains(void *, s32);
    void byte_vector_push_back(void *, s32);
    void bump_unit_action_counters_detail(s32, s32);
    void bump_team_units_defeated_tally(void);
    void array_team_ref_slot_00(void *);
    void *get_unit_with_distinct_parent_at_queried_pos(void *);
    void unit_deactivate(void *, s32);
    struct Byte {
        u8 a;
    };
    void *state, *ptr, *unit;
    u8 entityId, unitId, ref[2], teamRefs[24];
    s32 index, offset, result;
    state = get_entity_at_queried_pos((u8 *)entity + 220);
    result = has_distinct_parent_ref(entity);
    if (result == 0 || M2C_FIELD(slot, u8 *, 33) != 0) {
        ptr = (void *)get_hud_context();
        ((void (*)(s32, TeamRef, s32))Hud_SetIconByType)((s32)ptr, *(TeamRef *)((u8 *)entity + 220), 1);
        entity_release_command(entity);
        ptr = ms_to_frames(250);
        M2C_FIELD(slot, void **, 36) = ptr;
        sim_die_entity_command_arm_death_effect(slot, entity);
    }
    if (state) {
        entityId = M2C_FIELD(state, u8 *, 228);
        ptr = get_query_param_pair();
        if (entityId != *(u8 *)ptr && get_other_team_state(&entityId) != 0) {
            ptr = get_other_team_state(&entityId);
            if (M2C_FIELD(state, s32 *, 468) > 0) {
                result = sim_team_get_id(ptr);
                bump_unit_action_counters_extra(result, M2C_FIELD(M2C_FIELD(M2C_FIELD(state, void **, 352), void **, 8), u8 *, 92));
            }
        }
        if (M2C_FIELD(state, s32 *, 468) > 0) {
            array_item_ref_init(teamRefs, 1);
            index = 0;
            if (index < M2C_FIELD(state, s32 *, 468)) {
                offset = 0;
                do {
                    unit = get_selected_unit((u8 *)M2C_FIELD(state, u8 **, 464) + offset);
                    if (unit) {
                        unitId = M2C_FIELD(unit, u8 *, 228);
                        ptr = get_query_param_pair();
                        if (unitId != *(u8 *)ptr && get_other_team_state(&unitId) != 0) {
                            result = ((s32 (*)(void *, struct Byte))byte_vector_contains)(teamRefs, *(struct Byte *)&unitId);
                            if (result == 0) {
                                ((void (*)(void *, struct Byte))byte_vector_push_back)(teamRefs, *(struct Byte *)&unitId);
                                ptr = get_other_team_state(&unitId);
                                result = sim_team_get_id(ptr);
                                bump_unit_action_counters_detail(result, M2C_FIELD(M2C_FIELD(M2C_FIELD(state, void **, 352), void **, 8), u8 *, 92));
                                if (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, 352), void **, 8), u8 *, 92) == 0 &&
                                    M2C_FIELD(M2C_FIELD(M2C_FIELD(state, void **, 352), void **, 8), u8 *, 92) == 0) {
                                    sim_team_get_id(ptr);
                                    bump_team_units_defeated_tally();
                                }
                            }
                        }
                    }
                    index++;
                    offset += 2;
                } while (index < M2C_FIELD(state, s32 *, 468));
            }
            array_team_ref_slot_00(teamRefs);
        }
    }
    if (!state)
        return;
    if (((s32 (*)(void *))Entity_AttackPendingTargets)(state))
        return;
    index = 0;
    if (index < M2C_FIELD(state, s32 *, 260)) {
        offset = 0;
        do {
            ptr = M2C_FIELD(state, u8 **, 256);
            *(TeamRef *)ref = *(TeamRef *)((u8 *)ptr + offset);
            ptr = get_unit_with_distinct_parent_at_queried_pos(ref);
            if (ptr)
                unit_deactivate(ptr, 0);
            index++;
            offset += 2;
        } while (index < M2C_FIELD(state, s32 *, 260));
    }
}

/* Handles one step of an entity-death command: when the slot is idle or the
 * entity is not a normal unit, clear its target/ownership lists and finish;
 * otherwise spawn the death effect/animation chosen by the entity's type and
 * tick the slot's counter down. One of the sim_die_entity_command_slot_XX
 * handlers used by the death simulation. */
void sim_die_entity_command_slot_09(void *slot, void *entity) {
    s32 has_distinct_parent_ref(void *);
    s32 rng_get_context(void);
    s32 get_unit_board_pos(void *, s32);
    void *map_changed_text_effect_create(s32, void *, s32);
    void AddText(void *, void *);
    void entity_ref_list_copy_ctor(void *, void *);
    void *get_selectable_unit_at_queried_pos(void *);
    void unit_deactivate(void *, s32);
    void array_entity_ref_slot_00(void *);
    void *get_entity_at_queried_pos();
    s32 pos_list_is_empty(void *);
    void unit_pos_list_remove_ref(void *, void *);
    void *entity_removed_sim_event_create(void *);
    void sim_unit_release_query_and_marker(void *);
    void *ms_to_frames(s32);
    void spawn_death_particles_over_part(void *, u8 *);
    void spawn_death_effect_for_tile_kind_19(s32, s32);
    void spawn_death_effect_at_board_pos(void *, void *, void *, s32);
    M2C_UNK func_02029214(M2C_UNK, s32, s32 *);
    void *particle_effect_find_by_id();
    s32 particle_effect_keyframe_count(void *);
    s32 rng_next_scaled(s32, void *, s32, s32);
    void vector2f_init_xy(void *, void *, void *);
    void effect_set_position_fx(void *, void *);
    M2C_UNK particle_effect_set_param(void *, s32, M2C_UNK);

    s32 spawnArg;
    s32 xFixed;
    s32 yFixed;
    s32 tiles[6];
    u8 position[12];
    s32 index;
    s32 offset;
    void *source;
    u8 entityType;
    s32 inTypeRange;

    if (M2C_FIELD(slot, s32 *, 36) == 0 || has_distinct_parent_ref(entity) != 0 || M2C_FIELD(slot, u8 *, 33) != 0) {
        if (has_distinct_parent_ref(entity) == 0) {
            void *state = (void *)rng_get_context();
            AddText((u8 *)state + 48, map_changed_text_effect_create(get_unit_board_pos(entity, 0), g_rng_range_table, 171));
            entity_ref_list_copy_ctor(tiles, (u8 *)entity + 252);
            index = 0;
            if (tiles[2] > 0) {
                offset = 0;
                do {
                    void *item = get_selectable_unit_at_queried_pos((u8 *)tiles[1] + offset);
                    if (item != NULL) {
                        unit_deactivate(item, 0);
                    }
                    index++;
                    offset += 2;
                } while (index < tiles[2]);
            }
            array_entity_ref_slot_00(tiles);
        }

        {
            void *state = get_entity_at_queried_pos((u8 *)entity + 220);
            if (state != NULL) {
                while (pos_list_is_empty((u8 *)state + 460) == 0) {
                    unit_pos_list_remove_ref(state, *(void **)((u8 *)state + 464));
                }
            }
        }

        if (*(u8 *)((u8 *)entity + 340) == 0) {
            void *state = (void *)rng_get_context();
            AddText((u8 *)state + 48, entity_removed_sim_event_create((u8 *)entity + 220));
        }

        sim_unit_release_query_and_marker(entity);
        return;
    }

    source = get_entity_at_queried_pos((u8 *)entity + 220);
    entityType = *(u8 *)(*(void **)(*(void **)((u8 *)source + 352) + 8) + 92);

    switch (entityType) {
    case 17:
        if (M2C_FIELD(slot, s32 *, 36) == (s32)ms_to_frames(250)) {
            spawn_death_particles_over_part(slot, entity);
        }
        break;
    case 19:
        if (M2C_FIELD(slot, s32 *, 36) == (s32)ms_to_frames(250)) {
            spawn_death_effect_for_tile_kind_19((s32)slot, (s32)entity);
        }
        break;
    default:
        switch (entityType) {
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
            inTypeRange = 1;
            break;
        default:
            inTypeRange = 0;
            break;
        }
        if (inTypeRange) {
            if (!(M2C_FIELD(slot, s32 *, 36) & 3)) {
                spawn_death_effect_at_board_pos(slot, entity, *(void **)((u8 *)slot + 24), 1);
                *(u8 *)((u8 *)slot + 32) = 0;
            }
            if (M2C_FIELD(slot, s32 *, 36) == 1) {
                spawn_death_effect_at_board_pos(slot, entity, *(void **)((u8 *)slot + 24), 0);
            }
        } else {
            if (M2C_FIELD(slot, s32 *, 36) == (s32)ms_to_frames(250) || M2C_FIELD(slot, s32 *, 36) == (s32)ms_to_frames(250) - 2) {
                spawnArg = 0;
                func_02029214(23, (s32)entity + 220, &spawnArg);
                {
                    void *effect = particle_effect_find_by_id();
                    if (effect != NULL) {
                        s32 handle = rng_get_context();
                        s32 ownerCount = particle_effect_keyframe_count(effect);
                        handle = rng_next_scaled(handle, g_rng_range_table, 262, ownerCount >> 2);
                        xFixed = 40960;
                        yFixed = 20480;
                        vector2f_init_xy(position, &xFixed, &yFixed);
                        effect_set_position_fx(effect, position);
                        *(u16 *)((u8 *)effect + 80) = 50;
                        particle_effect_set_param(effect, 33, handle);
                    }
                }
            }
        }
        break;
    }

    M2C_FIELD(slot, s32 *, 36)--;
}

/* Death-command handler for slot 10: does nothing and reports success.
 * Same execution: sim_die_entity_command_slot_11 (and the other empty _05/_06
 * command slots) also just return 0. */
s32 sim_die_entity_command_slot_10(void) {
    return 0;
}

/* Death-command handler for slot 11: does nothing and reports success.
 * Same execution: sim_die_entity_command_slot_10 (and the other empty _05/_06
 * command slots) also just return 0. */
s32 sim_die_entity_command_slot_11(void) {
    return 0;
}

/* Arms the die command's death-effect flag (+40) when the unit standing on the
 * dying entity's board cursor is category DIE_EFFECT_MIN_CATEGORY or higher,
 * provided the entity's own info gate is clear; otherwise the slot is untouched.
 * NOTE (same execution): the flag store is a single byte write shared with the
 * other die command timeout paths; no byte-identical whole-function twin. */
void sim_die_entity_command_arm_death_effect(void *slot, void *entity) {
    void *get_entity_at_queried_pos(void *);
    void *queriedEntity;

    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, SIM_ENT_INFO_PTR), void **, SIM_ENT_INFO_GATE_PTR), u8 *, SIM_ENT_INFO_GATE_BYTE) != 0) {
        return;
    }
    queriedEntity = get_entity_at_queried_pos(entity + SIM_ENT_CURSOR_PAIR);
    if (queriedEntity == NULL) {
        return;
    }
    if ((s32)M2C_FIELD(M2C_FIELD(M2C_FIELD(queriedEntity, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY) >= DIE_EFFECT_MIN_CATEGORY) {
        M2C_FIELD(slot, s8 *, DIE_CMD_DEATH_EFFECT_FLAG) = 1;
    }
}

/* Spawns the particle effect that marks an entity's death at its board cell.
 * The slot's +40 flag gates the spawn. The entity's board cell (a pointer at
 * entity+224, with x/y bytes 30/31 of the struct at +4) is converted to an fx
 * position by init_byte_board_pos/byte_board_pos_scale_8. With spawnMode nonzero a
 * periodic effect (id 1) with a small random x offset is spawned; otherwise a
 * one-shot cell effect (id 21) is spawned and its handle saved at slot+28.
 * The halfY local is reused to hold the effect pointer in the periodic branch.
 * Both paths set the effect's position, its +80 halfword to 50, and param 545
 * with ownerRef.
 *
 * Same execution: no byte-identical twin. spawn_death_particles_over_part and spawn_death_effect_for_tile_kind_19 in
 * main_0206A84C.c spawn sibling death effects with different ids/offsets. */
void spawn_death_effect_at_board_pos(void *slot, void *entity, void *ownerRef, s32 spawnMode) {
    void init_byte_board_pos(void *, s32, s32);
    void byte_board_pos_scale_8(void *, void *);
    M2C_UNK func_02029214(M2C_UNK, s32, s32 *);
    void *particle_effect_find_by_id(void);
    s32 rng_get_context(void);
    s32 rng_next_scaled(s32, void *, s32, s32);
    void vector2f_init_xy(void *, void *, void *);
    void effect_set_position_fx(void *, void *);
    s32 particle_effect_set_param(void *, s32, s32);
    s32 get_unit_board_pos(void *, s32);
    void *particle_effect_spawn_at_board_pos(s32, void *, void *);
    extern u8 g_rng_range_table[];
    struct {
        u8 sp0[2];
        u8 pad[2];
        s32 sp4, sp8, spC, sp10, sp14, sp18;
        u8 sp1C[8], sp24[8], sp2C[12], sp38[12];
    } s;
    void *cmdSlot = slot, *unit = entity, *effectParam = ownerRef;
    s32 halfY = spawnMode, halfX;
    volatile u8 *cell;
    u32 a, b;
    if (*(u8 *)((u8 *)cmdSlot + 40) == 0)
        return;
    cell = *(void **)((u8 *)*(void **)((u8 *)unit + 224) + 4);
    a = cell[30];
    b = cell[31];
    s.sp0[0] = a;
    s.sp0[1] = b;
    init_byte_board_pos(s.sp1C, s.sp0[0], s.sp0[1]);
    byte_board_pos_scale_8(s.sp24, s.sp1C);
    a = s.sp24[4];
    b = s.sp24[5];
    halfX = (u8)((s32)a >> 1);
    halfY = (u8)((s32)b >> 1);
    if (spawnMode != 0) {
        s.sp18 = 0;
        func_02029214(1, (s32)unit + 220, &s.sp18);
        halfY = (s32)particle_effect_find_by_id();
        if (halfY == 0)
            return;
        a = rng_next_scaled(rng_get_context(), g_rng_range_table, 323, s.sp24[4]) + (0 - halfX);
        halfX = (a + halfX) << 12;
        s.sp14 = halfX;
        s.sp10 = 0;
        vector2f_init_xy(s.sp38, &s.sp14, &s.sp10);
        effect_set_position_fx((void *)halfY, s.sp38);
        *(u16 *)((u8 *)halfY + 80) = 50;
        particle_effect_set_param((void *)halfY, 545, (s32)effectParam);
        return;
    }
    s.spC = 0;
    *(void **)((u8 *)cmdSlot + 28) = particle_effect_spawn_at_board_pos(21, (void *)get_unit_board_pos(unit, 0), &s.spC);
    unit = particle_effect_find_by_id();
    if (unit == 0)
        return;
    s.sp8 = halfX << 12;
    s.sp4 = (0 - halfY) << 12;
    vector2f_init_xy(s.sp2C, &s.sp8, &s.sp4);
    effect_set_position_fx(unit, s.sp2C);
    *(u16 *)((u8 *)unit + 80) = 50;
    particle_effect_set_param(unit, 545, (s32)effectParam);
}

#pragma cplusplus off
