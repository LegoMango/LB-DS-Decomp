/* 71 functions from 0x0206D74C to 0x0206E60C (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u8 x;
} One;

#pragma cplusplus on
#pragma cplusplus off

#include "entity_command_vtbl.h"

#pragma cplusplus on
/* Tick handler for the idle-mine entity command.  Skips entities rejected by the command's
 * slot-11 gate, prunes listeners, then counts the +32 countdown down; when it reaches zero
 * the entity's cached marker effect (id at SIM_ENT_MARKER_EFFECT_ID) is looked up and released
 * through effect vtable slot 9, and the countdown is reloaded.  Finishes by checking and
 * releasing the remaining listeners.  NOTE (same execution): the prune/check/release tail is
 * shared with the other entity-command slot_09 handlers (sim_move_engineer_,
 * sim_move_projectile_arc_, sim_freeze_ and sim_research_upgrade_entity_command_slot_09), and
 * the find-effect-by-id + slot-9 release block also appears in sim_forrest_spell_slot_00/01
 * and sim_unit_release_query_and_marker. */
extern "C" void sim_idle_mine_entity_command_slot_09(void *command, void *entity) {
    void *effect_find_by_id(s32);
    M2C_UNK sim_entity_command_prune_entity_listeners(void *, void *);
    M2C_UNK entity_command_all_listeners_flagged(void *, void *);
    M2C_UNK entity_command_listeners_release_all(void *);
    s32 prevTicks;
    void *markerEffect;
    struct EntityCommandVtbl *commandItf = (struct EntityCommandVtbl *)command;

    if (commandItf->m11((s32)entity) != 0)
        return;
    sim_entity_command_prune_entity_listeners(command, entity);
    prevTicks = M2C_FIELD(command, s32 *, IDLE_MINE_CMD_TICKS);
    M2C_FIELD(command, s32 *, IDLE_MINE_CMD_TICKS) = prevTicks - 1;
    if (prevTicks == 0) {
        s32 effectId = M2C_FIELD(entity, s32 *, SIM_ENT_MARKER_EFFECT_ID);
        if (effectId != -1) {
            markerEffect = effect_find_by_id(effectId);
            if (markerEffect != 0)
                (*(s32(**)(void *))(*(s32 *)markerEffect + 36))(markerEffect);
        }
        M2C_FIELD(command, s32 *, IDLE_MINE_CMD_TICKS) = IDLE_MINE_CMD_TICK_RESET;
    }
    if (entity_command_all_listeners_flagged(command, entity) == 0)
        return;
    entity_command_listeners_release_all(command);
}
#pragma cplusplus off
/* Vtable slot 00 of the idle-mine entity command: only the spawn-marker event (5) acts,
 * forwarding the command to sim_idle_mine_spawn_tracking_effect, which flags the
 * selected unit and spawns the marker effect cached on the command; every other
 * event is ignored.  NOTE (same execution): no byte-identical twin exists -- the
 * guard-then-call shape is shared generically with fs_require_initialized and other
 * early-return dispatchers, but their tests and callees differ. */
void sim_idle_mine_entity_command_slot_00(s32 command, s32 eventId) {
    void sim_idle_mine_spawn_tracking_effect(void *);
    if (eventId != IDLE_MINE_EVT_SPAWN_MARKER) {
        return;
    }
    sim_idle_mine_spawn_tracking_effect((void *)command);
}

/* Idle-mine entity command 5: flag the selected unit with a direction-effect value and a
 * skirmish-stat increment (both doubled when input flag 14 is set and the queried team
 * matches), then spawn the marker effect at the unit's tile: seed a board cursor from the
 * unit's part shape, copy its world position, step the leading fixed-point coordinate by
 * half the part width and cache the resulting effect id on the command and on the unit.
 * Intended name: spawn-tracking-effect helper (rename was blocked by a stale DB entry). */
void sim_idle_mine_spawn_tracking_effect(void *command) {
    u8 fxPos[12];
    u8 partShape[8];
    u8 boardPos[8];
    u8 stepScratch[4];
    s32 spawnParam;
    volatile u8 tileCoordScratch[4];
    void *unit, *otherTeam;
    s32 value, effectId;
    u8 *temp;
    unit = get_selected_unit((u8 *)command + IDLE_MINE_QUERY_POS);
    if (!unit)
        return;
    otherTeam = get_other_team_state((u8 *)unit + 228);
    if (!otherTeam)
        return;
    value = unit_get_stat_22(unit);
    temp = getInputFlags();
    if (temp[14] != 0) {
        get_query_state();
        temp = get_queried_team_ref();
        if (*((u8 *)unit + 228) == temp[0])
            value <<= 1;
    }
    sim_dir_effect_add_value(otherTeam, value);
    temp = sim_team_get_id(otherTeam);
    skirmish_add_team_dir_effect_score(temp, value);
    temp = *(u8 **)(*(u8 **)((u8 *)unit + 224) + 4);
    tileCoordScratch[0] = temp[30];
    tileCoordScratch[1] = temp[31];
    init_byte_board_pos(boardPos, temp[30], temp[31]);
    byte_board_pos_scale_8(partShape, boardPos);
    temp = get_unit_world_pos(unit, 0);
    fx_pos_init_from_entity(fxPos, temp);
    fx_add_q12(stepScratch, fxPos + 4, partShape[4] >> 1);
    spawnParam = 0;
    effectId = effect_create_from_factory_at_pos(IDLE_MINE_MARKER_SPAWN, fxPos, &spawnParam);
    *(s32 *)((u8 *)command + IDLE_MINE_EFFECT_ID) = effectId;
    if (effectId != -1)
        *(s32 *)((u8 *)unit + SIM_ENT_MARKER_EFFECT_ID) = effectId;
}

/* Vtable slot 10 of the idle-mine entity command: release query that always allows
 * release (the idle-mine command has no listener/state condition to wait for, and
 * its slot-11 predicate, sim_idle_mine_entity_command_slot_11, always answers 0).
 * SAME EXECUTION: byte-identical to the other unconditional idle command slot_10
 * stubs, sim_idle_engineer_entity_command_slot_10,
 * sim_idle_no_action_entity_command_slot_10 and
 * sim_idle_production_structure_entity_command_slot_10. */
s32 sim_idle_mine_entity_command_slot_10(void) {
    return 1;
}

/* Vtable slot 11 (entity-reject gate) of the idle-mine entity command: this command
 * never rejects an entity, so the predicate always answers 0.
 * SAME EXECUTION: byte-identical to the other unconditional entity-command slot_11
 * stubs (sim_die_, sim_idle_engineer_, sim_idle_no_action_,
 * sim_idle_production_structure_ and sim_mark_for_destruction_entity_command_slot_11). */
s32 sim_idle_mine_entity_command_slot_11(void) {
    return 0;
}

/* SaveState (entity-command vtable slot 12) for the idle-mine command: stream the
 * selected-unit query pair, the cached marker effect id and the countdown into the
 * save bitstream in fail-fast order, then call the no-op finish hook.  SAME EXECUTION:
 * the other sim_*_entity_command_slot_12 writers run the same bitstream_write_*
 * fail-fast chain over their own command layouts, and sim_idle_mine_entity_command_slot_13
 * is its LoadState twin that reads these three fields back in the same order. */
void sim_idle_mine_entity_command_slot_12(s32 command) {
    s32 bitstream_write_byte_pair(s32);
    s32 bitstream_write_u32_alt(s32);
    if (bitstream_write_byte_pair(command + IDLE_MINE_QUERY_POS) != 0) {
        return;
    }
    if (bitstream_write_u32(command + IDLE_MINE_EFFECT_ID) != 0) {
        return;
    }
    if (bitstream_write_u32_alt(command + IDLE_MINE_CMD_TICKS) != 0) {
        return;
    }
    entity_command_save_finish(command);
}

/* LoadState (entity-command vtable slot 13) for the idle-mine command: read the
 * selected-unit query pair, the cached marker effect id and the countdown back
 * from the save bitstream in fail-fast order, then call the no-op finish hook.
 * SAME EXECUTION: the other sim_*_entity_command_slot_13 loaders run the same
 * bitstream_read_* fail-fast chain over their own command layouts, and
 * sim_idle_mine_entity_command_slot_12 is its SaveState twin that writes these
 * three fields out in the same order. */
void sim_idle_mine_entity_command_slot_13(s32 command) {
    s32 bitstream_read_byte_pair(s32);
    s32 bitstream_read_u32_alt(s32);
    if (bitstream_read_byte_pair(command + IDLE_MINE_QUERY_POS) != 0) {
        return;
    }
    if (bitstream_read_u32(command + IDLE_MINE_EFFECT_ID) != 0) {
        return;
    }
    if (bitstream_read_u32_alt(command + IDLE_MINE_CMD_TICKS) != 0) {
        return;
    }
    entity_command_load_finish(command);
}

/* Deleting destructor (vtable slot 07) of the idle-mine entity command: release the
 * entity-command base, free the command block with effect_free, and return the command
 * pointer to the caller.
 * SAME EXECUTION: byte-identical to the other entity-command slot_07 destroy handlers
 * (sim_idle_production_structure_, sim_mark_for_destruction_ and sim_idle_no_action_),
 * all of which run this release-then-effect_free-return-self chain. */
s32 sim_idle_mine_entity_command_slot_07(s32 command) {
    M2C_UNK effect_free(s32);
    entity_command_base_release();
    effect_free(command);
    return command;
}

s32 sim_idle_mine_entity_command_release_base(s32 command) {
    M2C_UNK entity_command_base_release();

    /* Non-deleting destructor (vtable slot 06) of the idle-mine entity command: invoke the
     * release base -- restore the base vtable, drop listeners, unlink the command from the sim
     * scan manager and destroy its embedded listener list -- but leave the allocation intact,
     * then return the command pointer unchanged. SAME EXECUTION:
     * sim_move_projectile_entity_command_release_base, sim_idle_no_action_entity_command_slot_06,
     * sim_idle_production_structure_entity_command_slot_06,
     * sim_mark_for_destruction_entity_command_slot_06 and
     * sim_move_projectile_base_entity_command_slot_06 all run this same release-and-return-self
     * chain; their slot_07 counterparts add effect_free before returning. */
    entity_command_base_release();
    return command;
}

M2C_UNK **sim_idle_no_action_entity_command_construct(M2C_UNK **command) {
    M2C_UNK entity_command_base_init(M2C_UNK **, M2C_UNK);
    extern M2C_UNK g_sim_idle_no_action_entity_command_vtable;

    /* Construct a kind-14 idle no-action entity command: install the generic base,
     * replace its vtable with the no-action handler table and return the command.
     * SAME EXECUTION (base-init / vtable-install / return-self): byte-identical to
     * sim_mark_for_destruction_entity_command_construct, func_020550d4,
     * nns_vram_transfer_data_init_vtable, display_object_init_size56_vtable and
     * display_object_init_gx_vram_vtable; other entity-command constructors share
     * the skeleton with different kinds and vtables. */
    entity_command_base_init(command, SIM_IDLE_NO_ACTION_CMD_KIND);
    *command = &g_sim_idle_no_action_entity_command_vtable;
    return command;
}

/* Vtable slot 05 of the idle no-action entity command: an intentionally empty
 * no-op hook, left as a bare `bx lr` body because this command overrides only the
 * virtuals it needs.
 * SAME EXECUTION (byte-identical): the other empty parameterless entity-command
 * slot_05 no-ops -- sim_idle_engineer_, sim_idle_mine_,
 * sim_idle_production_structure_, sim_die_, sim_freeze_, sim_stop_, sim_garrison_,
 * sim_harvest_engineer_, sim_construct_structure_, sim_construct_multiple_,
 * sim_assist_structure_, sim_mark_for_destruction_, sim_move_engineer_,
 * sim_move_projectile_arc_, sim_move_projectile_base_,
 * sim_move_projectile_direct_vector_, sim_move_projectile_spell_, sim_patrol_ and
 * sim_combat_hold_position_/sim_combat_stand_ground_entity_command_slot_05. */
void sim_idle_no_action_entity_command_slot_05(void) {
}

/* Vtable slot 08 of the idle no-action entity command: an intentionally empty no-op hook
 * (the command has no per-entity action to start).
 * SAME EXECUTION (byte-identical): sim_idle_production_structure_entity_command_slot_08
 * and sim_waiting_to_die_entity_command_slot_08 are the same parameterless no-op. */
void sim_idle_no_action_entity_command_slot_08(void) {
}

/* Per-frame tick handler (vtable slot 09) of the idle no-action entity command:
 * the command does nothing each frame, so this override is an intentionally empty
 * no-op with a bare `bx lr` body instead of the usual prune/countdown/release tick.
 * SAME EXECUTION (byte-identical): the idle no-action slot_05 and slot_08 stubs in
 * this file, plus the empty parameterless stubs of the waiting-to-die command
 * (sim_waiting_to_die_entity_command_slot_05/_08/_09). */
void sim_idle_no_action_entity_command_slot_09(void) {
}

/* Vtable slot 10 (release query) of the idle no-action entity command: the command
 * holds no state that could keep it busy, so it always reports itself releasable.
 * SAME EXECUTION: the slot-10 release queries of the idle-mine, idle-engineer and
 * idle-production-structure commands return 1 the same way. */
s32 sim_idle_no_action_entity_command_slot_10(void) {
    return 1;
}

/* Vtable slot 11 (entity-reject gate) of the idle no-action entity command: the command
 * never rejects an entity, so the predicate always answers 0.
 * SAME EXECUTION: byte-identical to the other unconditional entity-command slot_11
 * stubs (sim_die_, sim_idle_engineer_, sim_idle_mine_,
 * sim_idle_production_structure_ and sim_mark_for_destruction_entity_command_slot_11). */
s32 sim_idle_no_action_entity_command_slot_11(void) {
    return 0;
}

void sim_idle_no_action_entity_command_slot_12(void) {
    /* SaveState hook (entity-command vtable slot 12) for the idle no-action command:
       it owns no persistent state, so it simply tail-calls the shared no-op
       finish hook (which just returns 0). NOTE (same execution): byte-identical
       to sim_mark_for_destruction_entity_command_slot_12; the LoadState twin
       sim_idle_no_action_entity_command_slot_13 has the same shape but calls
       entity_command_load_finish instead. */
    M2C_UNK entity_command_save_finish();
    entity_command_save_finish();
}

void sim_idle_no_action_entity_command_slot_13(void) {
    M2C_UNK entity_command_load_finish();
    entity_command_load_finish();
}

/* Deleting destructor (vtable slot 07) for the idle no-action entity command:
 * run the shared entity-command base teardown, free the allocation with
 * effect_free, and return the (now freed) command pointer.
 * SAME EXECUTION: sim_idle_mine_entity_command_slot_07 and the other
 * sim_*_entity_command slot_07 destructors run this exact base-release /
 * effect_free / return chain; sim_idle_no_action_entity_command_slot_06
 * performs the same teardown without freeing the command. */
s32 sim_idle_no_action_entity_command_delete(s32 command) {
    entity_command_base_release(command);
    effect_free(command);
    return command;
}

/* Vtable slot 06 (non-deleting destructor) of the idle no-action entity command: run the
 * shared entity-command base teardown (restore the vtable, drop listeners, unlink from
 * the scan manager and destroy the listener list) without freeing the allocation, and
 * return the command. SAME EXECUTION: byte-for-byte identical to
 * sim_harvest_engineer_entity_command_slot_06 and sim_garrison_entity_command_slot_06;
 * sim_idle_no_action_entity_command_delete (slot 07) is this teardown followed by
 * effect_free. */
s32 sim_idle_no_action_entity_command_slot_06(s32 command) {
    entity_command_base_release();
    return command;
}

/* Construct an idle-production-structure entity command: install the generic base with
 * kind 15, replace its vtable with the idle-production vtable and zero the tick counter.
 * NOTE (same execution): ungarrison_entity_command_construct, sim_idle_no_action_entity_command_construct and
 * upgrade_magic_influence_init run the same base-init/vtable-install/state-zero skeleton
 * with different command kinds, vtables and state offsets. */
void *sim_idle_production_structure_entity_command_construct(void *command) {
    extern M2C_UNK g_idle_production_structure_entity_command_vtable;
    entity_command_base_init(command, IDLE_PRODUCTION_CMD_KIND);
    M2C_FIELD(command, M2C_UNK **, IDLE_PRODUCTION_CMD_VTABLE) = &g_idle_production_structure_entity_command_vtable;
    M2C_FIELD(command, s32 *, IDLE_PRODUCTION_CMD_TICKS) = 0;
    return command;
}

/* Idle-production-structure entity command vtable slot 05: an intentional no-op.
 * The command overrides only the hooks it needs and leaves this entry with a bare
 * `bx lr` body.
 * SAME EXECUTION (byte-identical): sim_construct_structure_entity_command_slot_05,
 * sim_construct_multiple_entity_command_slot_05 and
 * sim_repair_structure_entity_command_slot_05 are the same empty parameterless
 * no-op. */
void sim_idle_production_structure_entity_command_slot_05(void) {
}

/* Vtable slot 08 of the idle-production-structure entity command: an intentionally
 * empty no-op hook (the command has no per-entity action to start), leaving a bare
 * `bx lr` body.
 * SAME EXECUTION (byte-identical): sim_idle_no_action_entity_command_slot_08 and
 * sim_waiting_to_die_entity_command_slot_08 are the same parameterless no-op. */
void sim_idle_production_structure_entity_command_slot_08(void) {
}

void sim_idle_production_structure_entity_command_slot_09(void *command, void *entity) {
    M2C_UNK sim_entity_set_queued_action(void *, s32, M2C_UNK *, M2C_UNK);
    s32 sim_produce_unit_entity_command_create_from_ref(void *);
    extern M2C_UNK idle_production_action_desc;
    u32 tickCounter;
    s32 produceAction;

    /* Every tenth tick, while the structure still holds units, build a produce-unit
     * command from the entity's board cursor pair and queue it as its next action.
     * NOTE (same execution): no byte-identical twin.  This is the only slot_09 handler
     * driven by a +24 tick counter and a garrisoned-unit count; the other idle
     * entity-command slot_09 handlers use different gates and release tails. */
    tickCounter = M2C_FIELD(command, u32 *, 24) + 1;
    M2C_FIELD(command, u32 *, 24) = tickCounter;
    if (tickCounter % IDLE_PRODUCTION_TICK_INTERVAL != 0) {
        return;
    }
    if ((s32)M2C_FIELD(entity, s32 *, SIM_ENT_UNIT_ARRAY_COUNT) <= 0) {
        return;
    }
    produceAction = sim_produce_unit_entity_command_create_from_ref((u8 *)entity + SIM_ENT_CURSOR_PAIR);
    if (produceAction == 0) {
        return;
    }
    sim_entity_set_queued_action(entity, produceAction, &idle_production_action_desc, IDLE_PRODUCTION_ACTION_ID);
}

/* Vtable slot 10 (release query) of the idle-production-structure entity command:
 * the structure only queues a produce-unit action every tenth tick and never waits
 * to be released, so it always reports itself releasable.
 * SAME EXECUTION: the slot-10 release queries of the idle-mine, idle-engineer and
 * idle-no-action commands return 1 the same way. */
s32 sim_idle_production_structure_entity_command_slot_10(void) {
    return 1;
}

/* Vtable slot 11 (entity-reject gate) of the idle-production-structure entity
 * command: the structure never rejects an entity, so the predicate always
 * answers 0.
 * SAME EXECUTION: byte-identical to the other unconditional entity-command
 * slot_11 stubs (sim_die_, sim_idle_engineer_, sim_idle_mine_,
 * sim_idle_no_action_ and sim_mark_for_destruction_entity_command_slot_11). */
s32 sim_idle_production_structure_entity_command_slot_11(void) {
    return 0;
}

/* SaveState (entity-command vtable slot 12) for the idle-production-structure command:
 * stream the frame tick counter at +24 to the save bitstream, failing fast, then call
 * the no-op finish hook.  SAME EXECUTION:
 * sim_idle_production_structure_entity_command_slot_13 reads this field back, and the
 * other sim_*_entity_command_slot_12 writers run the same write-then-finish pattern. */
void sim_idle_production_structure_entity_command_slot_12(s32 command) {
    s32 bitstream_write_u32(s32 value);
    if (bitstream_write_u32(command + IDLE_PRODUCTION_CMD_TICKS) != 0) {
        return;
    }
    entity_command_save_finish(command);
}

/* LoadState (entity-command vtable slot 13) for the idle-production-structure
 * command: read the tick counter at IDLE_PRODUCTION_CMD_TICKS back from the save
 * bitstream in fail-fast order, then call the no-op finish hook.  SAME EXECUTION:
 * the other sim_*_entity_command_slot_13 loaders run the same single-field
 * bitstream_read_* fail-fast chain, and
 * sim_idle_production_structure_entity_command_slot_12 is its SaveState twin
 * that writes the tick counter out in the same order. */
void sim_idle_production_structure_entity_command_slot_13(s32 command) {
    s32 bitstream_read_u32(s32);
    if (bitstream_read_u32(command + IDLE_PRODUCTION_CMD_TICKS) != 0) {
        return;
    }
    entity_command_load_finish(command);
}

/* Destroy (vtable slot 07) for the idle-production-structure entity command: release
 * the base (restoring the vtable, dropping listeners, unlinking from the sim scan
 * manager and destroying the embedded list) and free the command's effect allocation,
 * then return the command pointer. SAME EXECUTION: sim_idle_mine_entity_command_slot_07,
 * sim_mark_for_destruction_entity_command_slot_07, sim_construct_structure_entity_command_slot_07
 * and sim_die_entity_command_slot_07 run this identical base-release / effect_free /
 * return-self chain. */
s32 sim_idle_production_structure_entity_command_slot_07(s32 command) {
    entity_command_base_release();
    effect_free(command);
    return command;
}

/* Non-deleting destructor (vtable slot 06) for the idle-production-structure entity command:
 * release the command base (restore its vtable, drop listeners, unlink from the sim scan manager
 * and destroy the embedded listener list) but leave the allocation intact, then return the
 * command pointer. NOTE (same execution): sim_idle_mine_entity_command_slot_06,
 * sim_mark_for_destruction_entity_command_slot_06, sim_idle_no_action_entity_command_slot_06,
 * sim_idle_engineer_entity_command_slot_06 and sim_move_projectile_base_entity_command_slot_06
 * run this same release-and-return-self chain; slot_07 is the deleting twin that also frees. */
s32 sim_idle_production_structure_entity_command_slot_06(s32 command) {
    entity_command_base_release();
    return command;
}

M2C_UNK **sim_mark_for_destruction_entity_command_construct(M2C_UNK **command) {
    extern M2C_UNK g_sim_mark_for_destruction_entity_command_vtable;

    /* Construct a mark-for-destruction entity command in place: install the generic
     * command base (kind 8) and the mark-for-destruction slot-handler vtable at +0,
     * then return the command. NOTE (same execution): func_0206d9c4 uses the same
     * init-kind / install-vtable skeleton with kind 14 (assist-structure command). */
    entity_command_base_init(command, MARK_FOR_DESTRUCTION_CMD_KIND);
    *command = &g_sim_mark_for_destruction_entity_command_vtable;
    return command;
}

/* Non-deleting destructor (vtable slot 06) of the mark-for-destruction entity
 * command: release the entity-command base and return the command pointer to the
 * caller. NOTE (same execution): byte-identical to the other slot_06 release
 * handlers (sim_die_, sim_construct_structure_, sim_idle_mine_ and
 * sim_idle_production_structure_), which run this same no-free release chain. */
s32 sim_mark_for_destruction_entity_command_slot_06(s32 command) {
    entity_command_base_release();
    return command;
}

/* Deleting destructor (entity-command vtable slot 07) for the mark-for-destruction command:
 * release the entity-command base (restore the vtable, drop listeners, unlink from the sim
 * scan manager and destroy the embedded list), free the command's effect allocation and
 * return the command pointer. SAME EXECUTION: byte-identical to the other entity-command
 * slot_07 destroy handlers (sim_idle_mine_, sim_idle_production_structure_,
 * sim_construct_structure_ and sim_die_), all of which run the same
 * base-release / effect_free / return-self chain. */
s32 sim_mark_for_destruction_entity_command_slot_07(s32 command) {
    entity_command_base_release();
    effect_free(command);
    return command;
}

/* Vtable slot 05 of the mark-for-destruction entity command: an intentionally empty
 * no-op hook, left as a bare `bx lr` body because this command overrides only the
 * virtuals it needs.
 * SAME EXECUTION (byte-identical): the other empty parameterless entity-command
 * slot_05 no-ops -- sim_idle_engineer_, sim_idle_mine_,
 * sim_idle_no_action_, sim_idle_production_structure_, sim_die_, sim_freeze_,
 * sim_stop_, sim_garrison_, sim_harvest_engineer_, sim_construct_structure_,
 * sim_construct_multiple_, sim_assist_structure_, sim_move_engineer_,
 * sim_move_projectile_arc_, sim_move_projectile_base_,
 * sim_move_projectile_direct_vector_, sim_move_projectile_spell_, sim_patrol_ and
 * sim_combat_hold_position_/sim_combat_stand_ground_entity_command_slot_05. */
void sim_mark_for_destruction_entity_command_slot_05(void) {
}

/* Mark-for-destruction command slot 08: spawn the text effect at the commanded
 * entity's board cursor pair, then, if the entity occupying that tile has a
 * build-capable unit category (7..19), make it attack its queued targets.
 * NOTE (same execution): the slot-08 command handlers for repair, combat-move,
 * patrol, move-engineer and assist share this category switch and the
 * GetTextBuffer/AddText message tail; only this handler follows the category
 * test with Entity_AttackPendingTargets. */
void sim_mark_for_destruction_entity_command_slot_08(s32 command, s32 entity) {
    void AddText(void *, s32);
    void Entity_AttackPendingTargets(void *);
    s32 textContext;
    s32 canMark;
    void *targetEntity;
    textContext = rng_get_context();
    AddText((void *)(textContext + 48), entity_removed_sim_event_create(entity + SIM_ENT_CURSOR_PAIR));
    targetEntity = get_entity_at_queried_pos(entity + SIM_ENT_CURSOR_PAIR);
    if (targetEntity == NULL) {
        return;
    }
    switch (M2C_FIELD(M2C_FIELD(M2C_FIELD(targetEntity, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY)) {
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
        canMark = 1;
        break;
    default:
        canMark = 0;
        break;
    }
    if (canMark == 0) {
        return;
    }
    Entity_AttackPendingTargets(targetEntity);
}

/* Vtable slot 09 (tick handler) for the mark-for-destruction entity command: release the
 * commanded entity's query positions and cached marker effect by forwarding the entity
 * to sim_unit_release_query_and_marker; the command block itself is unused.
 * NOTE (same execution): no byte-identical twin -- this is the only entity-command slot_09
 * handler that forwards straight to sim_unit_release_query_and_marker; the other
 * sim_*_entity_command_slot_09 handlers run their own gates and release tails. */
void sim_mark_for_destruction_entity_command_slot_09(void *command, void *entity) {
    void sim_unit_release_query_and_marker(void *unit);
    sim_unit_release_query_and_marker(entity);
}

/* Vtable slot 10 (interrupt/release query) of the mark-for-destruction entity command:
 * the command never keeps running once interrupted, so the query always answers 0.
 * SAME EXECUTION: byte-identical to the other always-answer-0 command stubs
 * (sim_mark_for_destruction_entity_command_slot_11, sim_die_entity_command_slot_10/11,
 * and every other empty entity-command slot that simply returns 0). */
s32 sim_mark_for_destruction_entity_command_slot_10(void) {
    return 0;
}

/* Vtable slot 11 (entity-reject gate) of the mark-for-destruction entity
 * command: the command never rejects an entity, so the predicate always
 * answers 0.
 * SAME EXECUTION: byte-identical to the other unconditional entity-command
 * slot_11 stubs (sim_die_, sim_idle_engineer_, sim_idle_mine_,
 * sim_idle_no_action_ and
 * sim_idle_production_structure_entity_command_slot_11). */
s32 sim_mark_for_destruction_entity_command_slot_11(void) {
    return 0;
}

/* SaveState (entity-command vtable slot 12) for the mark-for-destruction command:
 * this command has no fields to persist, so it simply tail-calls the shared
 * no-op save-finish hook. SAME EXECUTION: byte-identical to
 * sim_idle_no_action_entity_command_slot_12 (the same one-instruction tail-call
 * thunk to entity_command_save_finish); the field-bearing slot_12 savers such as
 * sim_idle_mine_entity_command_slot_12 run the same finish hook after writing
 * their record, and sim_mark_for_destruction_entity_command_slot_13 is the
 * matching LoadState twin. */
void sim_mark_for_destruction_entity_command_slot_12(void) {
    M2C_UNK entity_command_save_finish();
    entity_command_save_finish();
}

void sim_mark_for_destruction_entity_command_slot_13(void) {
    /* Mark-for-destruction entity command vtable slot 13 (LoadState finish): a bare
     * tail-call to the no-op entity_command_load_finish hook, which returns 0; the
     * command has no fields to deserialize. NOTE (same execution): every other
     * entity-command slot_13 that only calls entity_command_load_finish (e.g.
     * sim_idle_no_action_entity_command_slot_13) runs identically; the mirror
     * slot_12 hooks call entity_command_save_finish instead. */
    entity_command_load_finish();
}

/* Build the move-engineer entity command: install the entity-command base (kind 16)
 * and this command's slot-handler vtable, zero the outcome at +24, copy the caller's
 * board position into the sub-record at +28 and cache the current ref Vec2b at +36.
 * NOTE (same execution): sim_move_projectile_entity_command_base_init shares this
 * skeleton but caches a second ref at +38; widget_init_pair_from_input shares the
 * base/vtable opening. */
void *sim_move_engineer_entity_command_construct(void *command, void *boardPos) {
    void *get_current_ref(void);
    void copy_byte_board_pos(void *, void *);
    extern void *g_move_engineer_command_vtable;
    Vec2b *ref;

    entity_command_base_init(command, MOVE_ENGINEER_CMD_KIND);
    *(void **)command = &g_move_engineer_command_vtable;
    *(s32 *)((u8 *)command + MOVE_ENGINEER_SAVE_RESULT) = 0;
    copy_byte_board_pos((u8 *)command + MOVE_ENGINEER_SAVE_POS, boardPos);
    ref = (Vec2b *)get_current_ref();
    *(Vec2b *)((u8 *)command + MOVE_ENGINEER_SAVE_REF) = *ref;
    return command;
}

/* Vtable slot 05 of the move-engineer entity command: an intentionally empty
 * no-op hook, left as a bare `bx lr` body because this command overrides only the
 * virtuals it needs.
 * SAME EXECUTION (byte-identical): the other empty parameterless entity-command
 * slot_05 no-ops -- sim_idle_engineer_, sim_idle_mine_,
 * sim_idle_no_action_, sim_idle_production_structure_, sim_mark_for_destruction_,
 * sim_die_, sim_freeze_, sim_stop_, sim_garrison_, sim_harvest_engineer_,
 * sim_construct_structure_, sim_construct_multiple_, sim_assist_structure_,
 * sim_move_projectile_arc_, sim_move_projectile_base_,
 * sim_move_projectile_direct_vector_, sim_move_projectile_spell_, sim_patrol_ and
 * sim_combat_hold_position_/sim_combat_stand_ground_entity_command_slot_05. */
void sim_move_engineer_entity_command_slot_05(void) {
}

/* Initializes the "move engineer" command (slot 08): rejects build-capable unit
 * categories (7..19) by clearing the command's effect list, otherwise spawns a
 * move effect when the command outcome is 0 and queues an action event (id 23)
 * carrying the entity's team-ref byte; a nonzero info gate byte cancels the tail.
 * NOTE (same execution): the category switch and the
 * GetTextBuffer/create_action_event/AddText tail are shared with
 * sim_repair_structure_entity_command_slot_08, sim_combat_move_entity_command_slot_08,
 * shop_menu_begin_attack_selection and sim_patrol_entity_command_slot_08; the
 * info-record/category validation prefix is shared with the assist and repair variants. */
void sim_move_engineer_entity_command_slot_08(void *command, void *entity) {
    M2C_UNK entity_command_listeners_release_all(void *);
    s32 sim_create_astar_move_action(void *, s32, void *);
    M2C_UNK sim_enqueue_action(void *, s32);
    s32 GetTextBuffer(void);
    s32 create_action_event(One, s32);
    void AddText(void *, int);
    void *textBuffer;
    s32 result;
    u8 *unit = (u8 *)entity;
    One actionRef;

    if (*(u8 *)(*(u8 **)(*(u8 **)(unit + SIM_ENT_INFO_PTR) + SIM_ENT_INFO_GATE_PTR) + SIM_ENT_INFO_GATE_BYTE) == 0) {
        switch (*(u8 *)(*(u8 **)(*(u8 **)(unit + SIM_ENT_UNIT_INFO) + SIM_ENT_UNIT_INFO_DETAIL) + SIM_ENT_UNIT_CATEGORY)) {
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
            result = 1;
            break;
        default:
            result = 0;
            break;
        }
        if (result != 0) {
            entity_command_listeners_release_all(command);
            return;
        }
    }
    if (*(s32 *)((u8 *)command + SIM_ASSIST_CMD_RESULT) == 0) {
        result = sim_create_astar_move_action(command, 0, (u8 *)command + 28);
        sim_enqueue_action(command, result);
    }
    if (*(u8 *)(*(u8 **)(*(u8 **)(unit + SIM_ENT_INFO_PTR) + SIM_ENT_INFO_GATE_PTR) + SIM_ENT_INFO_GATE_BYTE) != 0)
        return;
    textBuffer = GetTextBuffer();
    actionRef = *(One *)(unit + SIM_ENT_ACTION_REF);
    result = create_action_event(actionRef, 23);
    AddText(textBuffer, result);
}

#pragma cplusplus on
/* Per-entity tick for the move-engineer entity command: skip entities rejected by the
 * slot-11 gate, prune listeners that no longer accept the entity, and release all
 * listeners once every remaining one is flagged.  SAME EXECUTION:
 * sim_move_projectile_arc_entity_command_slot_09 is byte-identical. */
extern "C" void sim_move_engineer_entity_command_slot_09(void *command, s32 entity) {
    s32 sim_entity_command_prune_entity_listeners(void *, s32);
    s32 entity_command_all_listeners_flagged(void *, s32);
    s32 entity_command_listeners_release_all(void *);
    struct EntityCommandVtbl *commandItf = (struct EntityCommandVtbl *)command;
    if (commandItf->m11(entity) != 0)
        return;
    sim_entity_command_prune_entity_listeners(command, entity);
    if (entity_command_all_listeners_flagged(command, entity) == 0)
        return;
    entity_command_listeners_release_all(command);
}
#pragma cplusplus off
/* Vtable slot 10 (release query) for the move-engineer entity command:
 * pure tail-call thunk forwarding `command` and `entity` to
 * entity_command_all_listeners_accept, returning nonzero only when every
 * remaining listener accepts the entity (an empty listener list passes).
 * NOTE (same execution): no byte-identical twin; it shares the slot-10
 * release-query role with the other sim_*_entity_command_slot_10 handlers,
 * but those add command-state guards and a slot-11 predicate check, and it
 * shares its tail call with every entity-command release query that defers
 * to entity_command_all_listeners_accept. */
s32 sim_move_engineer_entity_command_slot_10(void *command, void *entity) {
    s32 entity_command_all_listeners_accept(void *cmd, void *entity);
    return entity_command_all_listeners_accept(command, entity);
}

s32 sim_move_engineer_entity_command_all_listeners_flagged(void *command, s32 entity) {
    s32 entity_command_all_listeners_flagged(void *command, s32 entity);

    /* Move-engineer command vtable slot 11: tail-call entity_command_all_listeners_flagged,
     * forwarding command and entity unchanged; returns nonzero only when every listener
     * is flagged (an empty list passes). SAME EXECUTION: sim_stop_entity_command_slot_11
     * is byte-identical (same 3-instruction `ldr r12; bx r12` thunk to
     * entity_command_all_listeners_flagged). */
    return entity_command_all_listeners_flagged(command, entity);
}

void sim_move_engineer_entity_command_slot_12(void *command) {
    s32 bitstream_write_u8(s8 *);
    s32 bitstream_write_two_u8(void *);
    s8 result;

    /* Save the move-engineer command's fields to the shared bitstream, fail-fast:
     * the result byte, the saved board-position pair and the current ref pair,
     * then call the no-op finish hook. SAME EXECUTION: slot_13 reads this exact
     * field order back with the bitstream_read_* family, and the other
     * entity-command slot_12 writers use the same chain with different layouts. */
    result = (s8)M2C_FIELD(command, s32 *, MOVE_ENGINEER_SAVE_RESULT);
    if (bitstream_write_u8(&result) != 0) {
        return;
    }
    if (bitstream_write_two_u8(command + MOVE_ENGINEER_SAVE_POS) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(command + MOVE_ENGINEER_SAVE_REF) != 0) {
        return;
    }
    entity_command_save_finish(command);
}

void sim_move_engineer_entity_command_slot_13(void *command) {
    s32 bitstream_read_u8(u8 *);
    s32 bitstream_read_two_u8(s32);
    u8 state;

    /* LoadState twin of the move-engineer command's slot-12 SaveState: read the
       outcome from the bitstream (staged through a u8, widened to s32), then the
       optional entity ref and the byte pair, aborting on the first read error;
       entity_command_load_finish is a no-op finish hook. SAME EXECUTION: the other
       entity-command slot_13 loaders -- sim_retire_entity_command_slot_13,
       sim_repair_structure_entity_command_slot_13,
       sim_garrison_entity_command_slot_13 and the plotter sim_*_slot_06 loaders --
       run the same fail-fast read chain with their own record layouts. */
    if (bitstream_read_u8(&state) != 0) {
        return;
    }
    M2C_FIELD(command, s32 *, SIM_MOVE_ENGINEER_SAVE_STATE) = (s32)state;
    if (bitstream_read_two_u8(command + SIM_MOVE_ENGINEER_SAVE_REF) != 0) {
        return;
    }
    if (bitstream_read_byte_pair(command + SIM_MOVE_ENGINEER_SAVE_PAIR) != 0) {
        return;
    }
    entity_command_load_finish(command);
}

/* Deleting destructor (vtable slot 07) of the move-engineer entity command: release the
 * entity-command base, free the command block with effect_free, and return the command
 * pointer to the caller.
 * SAME EXECUTION: byte-identical to the other entity-command slot_07 destroy handlers
 * (sim_idle_mine_, sim_idle_production_structure_, sim_mark_for_destruction_ and
 * sim_idle_no_action_), all of which run this release-then-effect_free-return-self chain. */
s32 sim_move_engineer_entity_command_slot_07(s32 command) {
    entity_command_base_release();
    effect_free(command);
    return command;
}

/* Non-deleting destructor (vtable slot 06) of the move-engineer entity command:
 * run the shared entity-command base teardown (restore the base vtable, drop every
 * listener, unlink from the sim scan manager and destroy the listener list) and
 * hand back the command handle without freeing its allocation. SAME EXECUTION:
 * byte-identical to sim_garrison_entity_command_slot_06 and
 * sim_harvest_engineer_entity_command_slot_06; the slot_07 sibling adds
 * effect_free before returning. */
s32 sim_move_engineer_entity_command_slot_06(s32 command) {
    entity_command_base_release();
    return command;
}

M2C_UNK **sim_move_projectile_arc_entity_command_construct(M2C_UNK **command, M2C_UNK boardPos) {
    M2C_UNK sim_move_projectile_entity_command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_move_projectile_arc_command_vtable;

    /* Build a move-projectile arc entity command (catalog type 8): initialise the
     * shared projectile base with the caller's board position, then install the
     * arc slot-handler vtable. NOTE (same execution): func_0206ebd4 (direct-vector
     * twin) runs the same base-init/vtable-install shape with kind 18 and a
     * different vtable; neither is a byte-identical twin. */
    sim_move_projectile_entity_command_base_init(command, PROJ_ARC_CMD_KIND, boardPos);
    *command = &g_move_projectile_arc_command_vtable;
    return command;
}

/* Vtable slot 05 of the move-projectile-arc entity command: an intentionally empty
 * no-op hook, left as a bare `bx lr` body because this command overrides only the
 * virtuals it needs.
 * SAME EXECUTION (byte-identical): the other empty parameterless entity-command
 * slot_05 no-ops -- sim_idle_engineer_, sim_idle_mine_,
 * sim_idle_no_action_, sim_idle_production_structure_, sim_die_, sim_freeze_,
 * sim_stop_, sim_garrison_, sim_harvest_engineer_, sim_construct_structure_,
 * sim_construct_multiple_, sim_assist_structure_, sim_mark_for_destruction_,
 * sim_move_engineer_, sim_move_projectile_base_,
 * sim_move_projectile_direct_vector_, sim_move_projectile_spell_, sim_patrol_ and
 * sim_combat_hold_position_/sim_combat_stand_ground_entity_command_slot_05. */
void sim_move_projectile_arc_entity_command_slot_05(void) {
}

void sim_move_projectile_arc_entity_command_slot_08(void *command) {
    s32 sim_create_move_arc_projectile_action(void *, s32, void *);
    M2C_UNK sim_enqueue_action(void *, s32);
    void sim_move_projectile_base_entity_command_slot_08();
    s32 targetMode;

    /* Resolve the arc target with the shared base handler, then enqueue the
     * arc-projectile action matching PROJ_ARC_CMD_MODE.
     * NOTE (same execution): sim_move_projectile_direct_vector_entity_command_slot_08
     * runs the identical base-resolve / mode-switch / enqueue skeleton; it passes 0/1
     * to its own action factory where this handler passes 2/3. */
    sim_move_projectile_base_entity_command_slot_08();
    targetMode = M2C_FIELD(command, s32 *, PROJ_ARC_CMD_MODE);
    switch (targetMode) { /* irregular */
    case PROJ_ARC_MODE_QUERY:
        sim_enqueue_action(command, sim_create_move_arc_projectile_action(command, PROJ_ARC_ACTION_QUERY, command + 28));
        return;
    case PROJ_ARC_MODE_STORED:
        sim_enqueue_action(command, sim_create_move_arc_projectile_action(command, PROJ_ARC_ACTION_STORED, command + 28));
        return;
    }
}

void sim_move_projectile_arc_entity_command_slot_14(M2C_UNK command, s32 targetTileRef) {
    M2C_UNK sim_projectile_apply_target_value_range(M2C_UNK, s32);

    /* Vtable slot 14 of the arc move-projectile command: forward the command and the
     * caller's target tile pair at targetTileRef + 96 to the shared single-target
     * value-range apply helper. NOTE (same execution): byte-identical to
     * sim_move_projectile_direct_vector_entity_command_slot_14; both tail-call
     * sim_projectile_apply_target_value_range with the same +96 pair offset. */
    sim_projectile_apply_target_value_range(command, targetTileRef + 96);
}

/* Vtable slot 15 of the arc move-projectile command: pure tail-call thunk that
 * forwards `command` unchanged to sim_move_projectile_apply_targeting, the shared targeting applier.
 * SAME EXECUTION: byte-identical to sim_move_projectile_direct_vector_entity_command_slot_15
 * (3-instruction `ldr r12; bx r12` thunk to sim_move_projectile_apply_targeting); calling
 * sim_move_projectile_apply_targeting directly has the same execution as going through this slot. */
void sim_move_projectile_arc_entity_command_slot_15(void *command) {
    M2C_UNK sim_move_projectile_apply_targeting(void *command);
    sim_move_projectile_apply_targeting(command);
}

/* SaveState (entity-command vtable slot 12) of the move-projectile-arc command:
 * forward to the shared base-command serializer, which writes the command's
 * persisted fields to the bitstream and runs the no-op save-finish hook.
 * The virtual call's arguments, including `this`, pass through untouched in the
 * argument registers.
 * NOTE (same execution): byte-identical 3-instruction tail-call thunk
 * (`ldr r12, [pc, #0]; bx r12; .word sim_move_projectile_base_entity_command_save_state`);
 * sim_move_projectile_direct_vector_entity_command_save_state emits the same
 * machine code (it names the passed-through argument explicitly);
 * sim_move_projectile_arc_entity_command_load_state and sim_move_projectile_arc_entity_command_slot_15
 * share this thunk shape to other callees. */
void sim_move_projectile_arc_entity_command_slot_12(void) {
    M2C_UNK sim_move_projectile_base_entity_command_save_state();
    sim_move_projectile_base_entity_command_save_state();
}

/* LoadState (entity-command vtable slot 13) for the move-projectile-arc command:
 * forward `command` unchanged to sim_move_projectile_base_entity_command_load_state,
 * which restores the command's persisted fields from the save bitstream and runs
 * the no-op load-finish hook. The virtual call's arguments, including `this`,
 * pass through untouched in the argument registers.
 * NOTE (same execution): byte-identical 3-instruction tail-call thunk
 * (`ldr r12, [pc, #0]; bx r12; .word sim_move_projectile_base_entity_command_load_state`);
 * sim_move_projectile_direct_vector_entity_command_slot_13 emits the same machine
 * code; sim_move_projectile_arc_entity_command_slot_12 shares this thunk shape to
 * sim_move_projectile_base_entity_command_save_state. */
void sim_move_projectile_arc_entity_command_load_state(s32 command) {
    M2C_UNK sim_move_projectile_base_entity_command_load_state(s32);
    sim_move_projectile_base_entity_command_load_state(command);
}

/* Entity-command vtable slot 16 (the +64 entry) of the move-projectile-arc command: an
 * intentionally empty no-op hook, left as a bare `bx lr` body because this command
 * does not use the slot. The move-projectile-direct-vector vtable points its own +64
 * at this same handler.
 * SAME EXECUTION: byte-identical to every other empty parameterless entity-command
 * no-op, including sim_move_projectile_arc_entity_command_slot_05 and the slot_05
 * no-ops listed there (sim_idle_mine_, sim_die_, sim_freeze_, ... entity_command_slot_05);
 * all compile to a single `bx lr`. */
void sim_move_projectile_arc_entity_command_slot_16(void) {
}

/* Deleting destructor (vtable slot 07) of the move-projectile-arc entity command: release the
 * entity-command base (restoring the vtable, dropping listeners and unlinking from the sim scan
 * manager) through the shared release-base helper, free the command block with effect_free, and
 * return the command pointer to the caller.
 * SAME EXECUTION: byte-identical to the other entity-command slot_07 destroy handlers
 * (sim_idle_mine_, sim_idle_production_structure_, sim_mark_for_destruction_,
 * sim_move_engineer_ and sim_move_projectile_base_entity_command_slot_07), all of which run this
 * release-then-effect_free-return-self chain; sim_move_projectile_arc_entity_command_slot_06
 * performs the same base release without freeing the command. */
s32 sim_move_projectile_arc_entity_command_slot_07(s32 command) {
    sim_move_projectile_entity_command_release_base();
    effect_free(command);
    return command;
}

/* Vtable slot 06 (release-only) of the move-projectile arc entity command: release
 * the move-projectile command base through the shared base-release helper (restore
 * the base vtable, drop listeners, unlink from the sim scan manager) without freeing
 * the command block, then return the command pointer. NOTE (same execution): the
 * other entity-command slot_06 release handlers (sim_move_projectile_base_ and
 * sim_idle_mine_entity_command_release_base) run this same release-and-return-self
 * chain; the slot_07 destructors add effect_free before returning. */
s32 sim_move_projectile_arc_entity_command_slot_06(s32 command) {
    M2C_UNK sim_move_projectile_entity_command_release_base();
    sim_move_projectile_entity_command_release_base();
    return command;
}

s32 sim_move_projectile_entity_command_base_init(s32 **command, s32 commandKind, s32 sourcePos) {
    extern void *g_move_projectile_command_vtable;
    void *get_current_ref(void);
    void copy_byte_board_pos(void *, void *);
    Vec2b *ref;

    /* Build the shared move-projectile command base: default vtable, initial mode,
     * caller's board position and both current-ref bytes. NOTE (same execution): no
     * byte-identical twin; sim_move_engineer_entity_command_construct shares this skeleton but caches one ref pair,
     * and widget_init_pair_from_input shares only the base/vtable opening. */
    entity_command_base_init();
    *command = (s32 *)&g_move_projectile_command_vtable;
    command[6] = (s32 *)PROJ_CMD_MODE_INIT;
    copy_byte_board_pos((u8 *)command + 28, (void *)sourcePos);
    ref = (Vec2b *)get_current_ref();
    *(Vec2b *)((u8 *)command + SIM_ASSIST_CMD_QUERY_REF) = *ref;
    ref = (Vec2b *)get_current_ref();
    *(Vec2b *)((u8 *)command + SIM_ASSIST_CMD_TARGET_X) = *ref;
    return (s32)command;
}

/* Non-deleting destructor (vtable slot 06) of the move-projectile base entity command:
 * release the entity-command base (restore the base vtable, drop listeners, unlink from the
 * sim scan manager and destroy the embedded listener list) without freeing the command block,
 * then return the command pointer to the caller. NOTE (same execution): byte-identical to the
 * other slot_06 release handlers (sim_idle_mine_entity_command_release_base,
 * sim_idle_production_structure_entity_command_slot_06,
 * sim_mark_for_destruction_entity_command_slot_06, sim_idle_no_action_entity_command_slot_06
 * and sim_move_projectile_entity_command_release_base), all of which run this same
 * release-and-return-self chain; the slot_07 destructors add effect_free before returning. */
s32 sim_move_projectile_base_entity_command_slot_06(s32 command) {
    entity_command_base_release();
    return command;
}

/* Deleting destructor (vtable slot 07) of the move-projectile base entity command: release
 * the entity-command base (restoring the vtable, dropping listeners and unlinking from the
 * sim scan manager), free the command block with effect_free, and return the command pointer.
 * SAME EXECUTION: byte-identical to the other entity-command slot_07 destroy handlers
 * (sim_idle_mine_, sim_idle_production_structure_, sim_mark_for_destruction_ and
 * sim_move_engineer_entity_command_slot_07), all of which run this release-then-effect_free-
 * return-self chain. */
s32 sim_move_projectile_base_entity_command_slot_07(s32 command) {
    entity_command_base_release();
    effect_free(command);
    return command;
}

s32 sim_move_projectile_entity_command_release_base(s32 command) {
    /* Release the move-projectile entity-command base (restore the base vtable, drop
     * listeners, unlink from the sim scan manager) and return the command pointer
     * unchanged. SAME EXECUTION: sim_move_projectile_base_entity_command_slot_06 and
     * sim_idle_mine_entity_command_release_base run this same release-and-return-self chain;
     * the slot_07 destructors add effect_free before returning. */
    entity_command_base_release();
    return command;
}

/* Vtable slot 05 of the move-projectile base entity command: an intentionally
 * empty no-op hook, left as a bare `bx lr` body because the base overrides only
 * the virtuals it needs.
 * SAME EXECUTION (byte-identical): the other empty parameterless entity-command
 * slot_05 no-ops -- sim_idle_engineer_, sim_idle_mine_,
 * sim_idle_no_action_, sim_idle_production_structure_, sim_mark_for_destruction_,
 * sim_move_engineer_, sim_die_, sim_freeze_, sim_stop_, sim_garrison_,
 * sim_harvest_engineer_, sim_construct_structure_, sim_construct_multiple_,
 * sim_assist_structure_, sim_move_projectile_arc_,
 * sim_move_projectile_direct_vector_, sim_move_projectile_spell_, sim_patrol_ and
 * sim_combat_hold_position_/sim_combat_stand_ground_entity_command_slot_05. */
void sim_move_projectile_base_entity_command_slot_05(void) {
}

void sim_move_projectile_base_entity_command_slot_08(void *command, void *unit) {
    s32 get_entity_at_query_pos(void *);
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    u8 *arcTargetRef;
    s32 targetEntity;
    void *currentRef;

    /* Resolve the projectile's target tile for slot 08: only when the entity's
     * info gate byte is 1, copy its query ref to the command, then select either
     * the unit at the stored arc target tile (mode STORED) or the current ref
     * (mode QUERY) and store that tile for the arc/direct-vector callers. */
    if (*(u8 *)(*(u8 **)(*(u8 **)((u8 *)unit + SIM_ENT_INFO_PTR) + SIM_ENT_INFO_GATE_PTR) + SIM_ENT_INFO_GATE_BYTE) != 1) {
        return;
    }
    *(u8 *)((u8 *)command + SIM_ASSIST_CMD_QUERY_REF) = *(u8 *)((u8 *)unit + SIM_PROJECTILE_QUERY_REF);
    arcTargetRef = (u8 *)unit + 102;
    targetEntity = 0;
    *(u8 *)((u8 *)command + SIM_ASSIST_CMD_QUERY_REF + 1) = *(u8 *)((u8 *)unit + SIM_PROJECTILE_QUERY_REF + 1);
    if ((same_unit_ref((u8 *)arcTargetRef + 256, get_current_ref()) == 0 ? 1 : targetEntity) != 0) {
        targetEntity = get_entity_at_query_pos((u8 *)arcTargetRef + 256);
    }
    if (targetEntity == 0) {
        *(s32 *)((u8 *)command + PROJ_ARC_CMD_MODE) = PROJ_ARC_MODE_QUERY;
        currentRef = get_current_ref();
        *(u8 *)((u8 *)command + SIM_ASSIST_CMD_TARGET_X) = *(u8 *)currentRef;
        *(u8 *)((u8 *)command + SIM_ASSIST_CMD_TARGET_Y) = *(u8 *)((u8 *)currentRef + 1);
        return;
    }
    *(s32 *)((u8 *)command + PROJ_ARC_CMD_MODE) = PROJ_ARC_MODE_STORED;
    *(u8 *)((u8 *)command + SIM_ASSIST_CMD_TARGET_X) = *(u8 *)((u8 *)arcTargetRef + 256);
    *(u8 *)((u8 *)command + SIM_ASSIST_CMD_TARGET_Y) = *(u8 *)((u8 *)arcTargetRef + 257);
}

#pragma cplusplus on
extern "C" void sim_move_projectile_arc_entity_command_slot_09(void *command, s32 entity) {
    s32 sim_entity_command_prune_entity_listeners(void *, s32);
    s32 entity_command_all_listeners_flagged(void *, s32);
    s32 entity_command_listeners_release_all(void *);
    struct EntityCommandVtbl *commandItf = (struct EntityCommandVtbl *)command;

    /* Tick pass for the arc-projectile command: skip entities rejected by the slot-11 gate,
     * prune listeners that no longer accept the entity, and once all listeners are flagged
     * release them all.  SAME EXECUTION: sim_move_engineer_entity_command_slot_09 runs this
     * exact gate/prune/check/release body. */
    if (commandItf->m11(entity) != 0)
        return;
    sim_entity_command_prune_entity_listeners(command, entity);
    if (entity_command_all_listeners_flagged(command, entity) == 0)
        return;
    entity_command_listeners_release_all(command);
}
#pragma cplusplus off

/* Vtable slot 10 (release query) for the move-projectile-arc entity command:
 * pure tail-call thunk forwarding command and entity unchanged to
 * entity_command_all_listeners_accept; returns nonzero only when every listener
 * on the command accepts the entity (an empty listener list passes).
 * SAME EXECUTION: byte-identical 3-instruction `ldr r12; bx r12` thunk;
 * sim_move_engineer_entity_command_slot_10 emits the same machine code. */
s32 sim_move_projectile_arc_entity_command_all_listeners_accept(void *command, void *entity) {
    s32 entity_command_all_listeners_accept(void *cmd, void *entity);
    return entity_command_all_listeners_accept(command, entity);
}

/* Vtable slot 11 (entity-reject gate) for the move-projectile-arc entity command:
 * pure tail-call thunk forwarding `command` and `entity` unchanged to
 * entity_command_all_listeners_flagged, which returns nonzero only when every
 * listener on the command's listener list is flagged for this entity (an empty
 * list passes); nonzero means the command ignores this entity.
 * SAME EXECUTION: same 3-instruction `ldr r12; bx r12` thunk to
 * entity_command_all_listeners_flagged as sim_stop_entity_command_slot_11. */
void sim_move_projectile_arc_entity_command_entity_reject_gate(void) {
    entity_command_all_listeners_flagged();
}

#pragma cplusplus on
/* Dispatches a "move projectile arc" entity command by opcode: forwards the parameter to the
 * entity's virtual methods, and for the select command (11) checks the target tile and the chosen
 * unit's footprint before confirming. Cases 10, 12 and 13 have the same no-op execution. */
extern "C" void sim_move_projectile_arc_entity_command_slot_00(void *command, s32 opcode, s32 param) {
    s32 catalog_get_part_offset(s32);
    void AddText(void *, s32);
    s32 get_unit_board_pos(void *, s32);
    void make_global_pos_query(void *, s32);
    s32 get_pos_tile_type(void *);
    M2C_UNK floor_set_tile_flag_at_query_pos(M2C_UNK *, M2C_UNK);
    s32 board_pos_in_footprint(void *, s32, void *);
    void *get_entity_at_query_pos_flag1(void *);
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    s32 terrain_tile_sim_event_create(void *);
    s32 is_flag_set(M2C_UNK);
    u8 boardPos[12];
    void *entity;
    void *unitRef;
    void *unit;
    void *entityPos;
    void *unitPos;
    s32 textObj;
    s32 partOffset;
    s32 notCurrentUnit;
    struct EntityCommandVtbl *obj = (struct EntityCommandVtbl *)command;

    switch (opcode) {
    case 10:
    case 12:
    case 13:
        break;
    case 14:
        obj->m14(param);
        break;
    case 11:
        entity = get_entity_at_query_pos_flag1((u8 *)command + 36);
        unitRef = (u8 *)entity + 358;
        if (same_unit_ref(unitRef, get_current_ref()) != 0) {
            entityPos = (void *)get_unit_board_pos(entity, 0);
            if (M2C_FIELD(command, u8 *, 32) == M2C_FIELD(entityPos, u8 *, 4) && M2C_FIELD(command, u8 *, 33) == M2C_FIELD(entityPos, u8 *, 5)) {
                make_global_pos_query(boardPos, (s32)((u8 *)command + 28));
                if (is_flag_set(31) != 0 && get_pos_tile_type(boardPos) == 1) {
                    floor_set_tile_flag_at_query_pos((M2C_UNK *)boardPos, 0);
                    textObj = rng_get_context();
                    AddText((u8 *)textObj + 48, (s32)terrain_tile_sim_event_create((u8 *)command + 28));
                }
                obj->m15(param);
            }
        }
        unit = 0;
        if (same_unit_ref(unitRef, get_current_ref()) == 0)
            notCurrentUnit = 1;
        else
            notCurrentUnit = 0;
        if (notCurrentUnit != 0)
            unit = (void *)get_selected_unit(unitRef);
        if (unit == 0)
            return;
        partOffset = catalog_get_part_offset(M2C_FIELD(unit, s32 *, 224));
        entityPos = (void *)get_unit_board_pos(entity, 0);
        unitPos = (void *)get_unit_board_pos(unit, 0);
        if (board_pos_in_footprint(entityPos, partOffset, unitPos) == 0) {
            entityPos = (void *)get_unit_board_pos(entity, 0);
            if (M2C_FIELD(command, u8 *, 32) != M2C_FIELD(entityPos, u8 *, 4) || M2C_FIELD(command, u8 *, 33) != M2C_FIELD(entityPos, u8 *, 5))
                return;
        }
        obj->m15(param);
        break;
    case 15:
        obj->m16(param);
        break;
    }
}
#pragma cplusplus off
/* Applies the single-target value range of the projectile's queried unit to a
 * target tile: bail out when no unit is selected there, otherwise read the
 * +108/+110 u16 range from the unit-info block and pass it to func_0206e970.
 * SAME EXECUTION: no byte-identical twin; sim_move_projectile_apply_targeting's mode-1 path performs
 * the same resolve-and-apply with the area target range at +112/+114 instead. */
M2C_UNK sim_projectile_apply_target_value_range(M2C_UNK command, s32 targetRef) {
    void *targetUnit;
    void *info;
    void *get_entity_at_query_pos_flag1(void *);
    s32 get_selected_unit(s32);
    void func_0206e970(M2C_UNK, s32, u16, u16);

    targetUnit = get_entity_at_query_pos_flag1((char *)command + PROJ_ARC_CMD_QUERY_REF);
    if (get_selected_unit(targetRef) == 0) {
        return;
    }
    info = *(void **)((char *)targetUnit + USER_TAB_UNIT_INFO);
    info = *(void **)((char *)info + 8);
    func_0206e970(command, targetRef, *(u16 *)((char *)info + UNIT_INFO_VALUE_RANGE_LO), *(u16 *)((char *)info + UNIT_INFO_VALUE_RANGE_HI));
}

/* Helper for sim_move_projectile_arc_entity_command_slot_15: applies a
 * randomized value to every selectable unit standing on a board tile that
 * matches the current query (MODE 0), or to the unit on the single tile stored
 * at +358 (MODE 1). When the info flag at +107 is set, both modes defer the
 * work to func_0206e60c instead. */
M2C_UNK sim_move_projectile_apply_targeting(void *command) {
    void *get_entity_at_query_pos_flag1(void *);
    s32 get_selected_unit(s32);
    s32 get_unit_board_pos(void *, s32);
    void func_0206e60c(void *, s32);
    void pos_list_init(void *, s32);
    void make_global_pos_query(void *, s32);
    s32 get_query_param_pair(void);
    void find_matching_positions(s32, void *, void *, s32);
    s32 get_other_team_state(void *);
    void stack_array_entity_ref_slot_00(void *);
    s32 pos_list_count(void *);
    s32 pos_list_get_ref(void *, s32);
    s32 team_state_contains_kind(void *, void *);
    void func_0206e970(M2C_UNK, s32, u16, u16);
    extern s32 g_field_manager;
    u8 matchingTiles[64];
    u8 queryTile[12];
    void *unit, *targetRef, *tileRef, *selected, *info;
    s32 mode, i, count, field, query;
    u16 rangeLo, rangeHi;
    unit = get_entity_at_query_pos_flag1((u8 *)command + 36);
    mode = M2C_FIELD(command, s32 *, PROJ_ARC_CMD_MODE);
    if (mode == PROJ_ARC_MODE_QUERY)
        goto mode0;
    if (mode == PROJ_ARC_MODE_STORED)
        goto mode1;
    return;
mode0:
    info = UNIT_INFO_BLOCK(unit);
    if (M2C_FIELD(info, u8 *, UNIT_INFO_FORCE_QUERY_FILTER) != 0) {
        func_0206e60c(command, get_unit_board_pos(unit, 0));
        return;
    }
    pos_list_init(matchingTiles, 1);
    make_global_pos_query(queryTile, get_unit_board_pos(unit, 0));
    field = g_field_manager;
    query = get_query_param_pair();
    find_matching_positions(field, matchingTiles, queryTile, query);
    targetRef = (void *)get_other_team_state((u8 *)unit + 228);
    if (targetRef == NULL) {
        stack_array_entity_ref_slot_00(matchingTiles);
        return;
    }
    i = 0;
    count = pos_list_count(matchingTiles);
    if (count > 0) {
        do {
            tileRef = (void *)pos_list_get_ref(matchingTiles, i);
            selected = (void *)get_selected_unit((s32)tileRef);
            if (selected != NULL && team_state_contains_kind(targetRef, (u8 *)selected + 228) == 0) {
                info = UNIT_INFO_BLOCK(unit);
                rangeLo = M2C_FIELD(info, u16 *, UNIT_INFO_TARGET_LO);
                rangeHi = M2C_FIELD(info, u16 *, UNIT_INFO_TARGET_HI);
                func_0206e970((s32)command, (s32)tileRef, rangeLo, rangeHi);
            }
            i++;
            count = pos_list_count(matchingTiles);
        } while (i < count);
    }
    stack_array_entity_ref_slot_00(matchingTiles);
    return;
mode1:
    info = UNIT_INFO_BLOCK(unit);
    if (M2C_FIELD(info, u8 *, UNIT_INFO_FORCE_QUERY_FILTER) != 0) {
        func_0206e60c(command, get_unit_board_pos(unit, 0));
        return;
    }
    targetRef = (u8 *)unit + UNIT_ARC_TARGET_TILE;
    if (get_selected_unit((s32)targetRef) == 0)
        return;
    info = UNIT_INFO_BLOCK(unit);
    rangeLo = M2C_FIELD(info, u16 *, UNIT_INFO_TARGET_LO);
    rangeHi = M2C_FIELD(info, u16 *, UNIT_INFO_TARGET_HI);
    func_0206e970((s32)command, (s32)targetRef, rangeLo, rangeHi);
}
