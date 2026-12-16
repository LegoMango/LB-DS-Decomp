/* 53 functions from 0x02074FE8 to 0x02075FDC (main), found by ds-decomp. */
#include "common.h"

#include "entity_command_vtbl.h"

extern void *g_item_ref_list;
void game_rule_manager_release_handles_if_no_query(void *, void *);
void game_rule_activate_team_inventory(void *, s32);
void func_02075970();
extern u8 g_skirmish_session_state[24];
extern u8 g_unit_skirmish_stats[16];
extern u32 data_0214a72c;
void game_rule_select_large_team_inventory(void *, s32);
void game_rule_select_inventory_by_ref(void *, void *);
void game_rule_choose_idle_inventory(void *);

typedef struct { void *p; s32 n; } Pair020753f4;
static inline Pair020753f4 makePair020753f4(void *p, s32 n) {
    Pair020753f4 r;
    r.p = p;
    r.n = n;
    return r;
}


/* LoadState (vtable slot 13) for the teleport entity command: read the command's
 * byte-pair position, two u8 pairs, two flag bytes, a four-byte block and the
 * state byte back from the save bitstream in fail-fast order, bracketed by the
 * section tags, then call the no-op finish hook.  NOTE (same execution): this is
 * the LoadState twin of sim_teleport_entity_command_save_state and runs the same
 * tag-bracketed reader chain as the other entity-command slot_13 loaders; only
 * the command layout differs. */
void sim_teleport_entity_command_slot_13(void *command) {
    s32 bitstream_read_byte_pair(s32);
    s32 bitstream_read_u32_alt(s32);
    s32 bitstream_read_two_u8(s32);
    s32 bitstream_read_section_tag(s32);
    u8 stateByte;

    if (bitstream_read_section_tag(TELEPORT_SAVE_TAG_START) != 0) {
        return;
    }
    if (bitstream_read_byte_pair(command + TELEPORT_SAVE_PAIR24) != 0) {
        return;
    }
    if (bitstream_read_two_u8(command + TELEPORT_SAVE_PAIR28) != 0) {
        return;
    }
    if (bitstream_read_two_u8(command + TELEPORT_SAVE_PAIR36) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(command + TELEPORT_SAVE_U8_44) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(command + TELEPORT_SAVE_U8_45) != 0) {
        return;
    }
    if (bitstream_read_u32_alt(command + TELEPORT_SAVE_BYTES48) != 0) {
        return;
    }
    if (bitstream_read_u8(&stateByte) != 0) {
        return;
    }
    M2C_FIELD(command, s32 *, TELEPORT_SAVE_STATE) = (s32)stateByte;
    if (bitstream_read_section_tag(TELEPORT_SAVE_TAG_END) != 0) {
        return;
    }
    entity_command_load_finish(command);
}

/* Deleting destructor (vtable slot 07) of the teleport entity command: release the
 * entity-command base (restoring the vtable, dropping listeners and unlinking from the
 * sim scan manager), free the command block with effect_free, and return the command
 * pointer. SAME EXECUTION: byte-identical to the other entity-command slot_07 destroy
 * handlers (sim_idle_mine_, sim_idle_production_structure_, sim_mark_for_destruction_,
 * sim_move_engineer_ and sim_move_projectile_base_entity_command_slot_07), all of which
 * run this release-then-effect_free-return-self chain. */
s32 sim_teleport_entity_command_slot_07(s32 command) {
    M2C_UNK effect_free(s32);
    entity_command_base_release();
    effect_free(command);
    return command;
}

s32 sim_teleport_entity_command_slot_06(s32 command) {
    M2C_UNK entity_command_base_release();

    /* Non-deleting destructor (vtable slot 06) of the teleport entity command: release the
     * entity-command base (restore the base vtable, drop listeners, unlink from the sim scan
     * manager and destroy the embedded listener list) without freeing the command, then return
     * the command pointer. SAME EXECUTION: sim_idle_mine_entity_command_release_base,
     * sim_move_projectile_entity_command_release_base and the other entity-command slot_06
     * handlers (sim_idle_no_action_, sim_idle_production_structure_,
     * sim_mark_for_destruction_ and sim_move_projectile_base_entity_command_slot_06) all run
     * this release-and-return-self chain; the slot_07 destructors add effect_free. */
    entity_command_base_release();
    return command;
}

/* Constructor for the ungarrison sim entity command: base-init it with kind 27,
 * install the ungarrison vtable at +0 and seed UNGARRISON_CMD_STATE with 4, a value
 * outside the UNG_ST_* states so the first tick's switch falls through its default
 * branch. SAME EXECUTION: sim_idle_production_structure_entity_command_construct and
 * upgrade_magic_influence_init run the identical base-init/vtable-install/state-store
 * sequence with different kinds, vtables and state values; none is a byte-identical
 * whole-function twin. */
void *ungarrison_entity_command_construct(void *command) {
    M2C_UNK entity_command_base_init(void *, M2C_UNK);
    extern M2C_UNK g_ungarrison_entity_command_vtable;

    entity_command_base_init(command, UNGARRISON_ENTITY_CMD_KIND);
    M2C_FIELD(command, M2C_UNK **, 0) = &g_ungarrison_entity_command_vtable;
    M2C_FIELD(command, s32 *, UNGARRISON_CMD_STATE) = UNGARRISON_CMD_STATE_INITIAL;
    return command;
}

/* Vtable slot 05 of the ungarrison entity command: an intentional no-op. The
 * command overrides only the hooks it needs and leaves this entry with a bare
 * `bx lr` body.
 * SAME EXECUTION (byte-identical): an empty parameterless no-op shared with
 * sim_stop_entity_command_slot_05, sim_freeze_entity_command_slot_05,
 * sim_die_entity_command_slot_05,
 * sim_assist_structure_entity_command_slot_05,
 * sim_construct_structure_entity_command_slot_05 and
 * sim_idle_engineer_entity_command_slot_05. */
void sim_ungarrison_entity_command_slot_05(void) {
}

void sim_ungarrison_entity_command_slot_08(void *arg0) {
    M2C_FIELD(arg0, s32 *, 24) = 0;
}

#pragma cplusplus on
/* Ungarrison entity command vtable slot 09 (the per-command tick): after the shared
 * command-frame prologue, promote a rejected command to FINISHED, or, from the idle
 * state, queue an unload action on the entity and stamp the entity with the RNG
 * frame clock.  NOTE (same execution): no byte-identical twin of this whole handler
 * exists; the m11 / listener-prune / gate / clear prologue is shared by every
 * sim_*_entity_command_slot_09 handler, most closely
 * sim_research_upgrade_entity_command_slot_09 and sim_produce_unit_entity_command_slot_09. */
extern "C" void sim_ungarrison_entity_command_slot_09(void *command, void *entity) {
    s32 make_unload_action(void *, s32);
    s32 sim_enqueue_action(void *, s32);
    s32 sim_entity_command_prune_entity_listeners(void *, void *);
    s32 entity_command_all_listeners_flagged(void *, void *);
    s32 entity_command_listeners_release_all(void *);
    void *rng_get_context(void);
    struct EntityCommandVtbl *commandIf = (struct EntityCommandVtbl *)command;
    u32 state;

    if (commandIf->m11((s32)entity) != 0) {
        return;
    }
    sim_entity_command_prune_entity_listeners(command, entity);
    if (entity_command_all_listeners_flagged(command, entity) == 0) {
        return;
    }
    entity_command_listeners_release_all(command);
    if (M2C_FIELD(command, s32 *, UNGARRISON_CMD_STATE) == UNG_ST_REJECT) {
        M2C_FIELD(command, s32 *, UNGARRISON_CMD_STATE) = UNG_ST_FINISHED;
        return;
    }
    state = M2C_FIELD(command, u32 *, UNGARRISON_CMD_STATE);
    switch (state) {
    case UNG_ST_QUEUE:
        sim_enqueue_action(command, make_unload_action(command, 0));
        M2C_FIELD(entity, s32 *, UNGARRISON_UNIT_STAMP) = M2C_FIELD(rng_get_context(), s32 *, RNG_FRAME_COUNTER);
        break;
    case UNG_ST_ACCEPT:
    case UNG_ST_FINISHED:
    case UNG_ST_REJECT:
        break;
    default:
        break;
    }
}
#pragma cplusplus off
/* Vtable slot 10 of the ungarrison entity command: a no-op handler that always
 * reports 0 (the command has no slot-10 work to do). SAME EXECUTION: byte-identical
 * to sim_die_entity_command_slot_10, which is also an empty `return 0` handler; the
 * idle-* command slot_10 stubs return 1 instead. */
s32 sim_ungarrison_entity_command_slot_10(void) {
    return 0;
}

/* Vtable slot 11 for the ungarrison entity command: return 1 only when every
 * listener's flag predicate passes and the command state is ACCEPT (1) or FINISHED
 * (2). NOTE (same execution): byte-identical to sim_research_upgrade_entity_command_slot_11
 * and the produce-unit / repair-structure slot_11 queries, which run this same shape
 * with different terminal states. */
s32 sim_ungarrison_entity_command_slot_11(void *command) {
    s32 entity_command_all_listeners_flagged();
    s32 state;
    s32 stateValid;
    s32 ready;

    ready = 0;
    if (entity_command_all_listeners_flagged() != 0) {
        state = M2C_FIELD(command, s32 *, UNGARRISON_CMD_STATE);
        stateValid = 1;
        if ((state != UNG_ST_ACCEPT) && (state != UNG_ST_FINISHED)) {
            stateValid = 0;
        }
        if (stateValid != 0) {
            ready = 1;
        }
    }
    return ready;
}

/* Handles the ungarrison command's action-finished event: a family-0 action accepts
 * the command, a family-1 action keeps a rejected command only while the kind is
 * RETRY and otherwise finishes it, and any other kind finishes it.
 * SAME EXECUTION: no byte-identical twin; the other *_entity_command_slot_00 handlers
 * share this event-id guard and kind-family switch with different event ids, states
 * and kinds. */
void sim_ungarrison_entity_command_slot_00(void *cmd, s32 eventId, void *event) {
    s32 classify_queued_action_kind(void *);
    s32 kindFamily;
    s32 state, kind;

    if (eventId != SIM_UNGARRISON_EVT_ACTION)
        return;
    kindFamily = classify_queued_action_kind(event);
    switch (kindFamily) {
    case 0:
        *(s32 *)((u8 *)cmd + UNGARRISON_CMD_STATE) = UNG_ST_ACCEPT;
        return;
    case 1:
        state = *(s32 *)((u8 *)cmd + UNGARRISON_CMD_STATE);
        kind = *(s32 *)((u8 *)event + SIM_ACTION_KIND);
        if (state != UNG_ST_REJECT || kind != SIM_ACTION_KIND_RETRY)
            *(s32 *)((u8 *)cmd + UNGARRISON_CMD_STATE) = UNG_ST_FINISHED;
        return;
    default:
        *(s32 *)((u8 *)cmd + UNGARRISON_CMD_STATE) = UNG_ST_FINISHED;
        return;
    }
}

/* SaveState (vtable slot 12) for the ungarrison entity command: stage the command's
 * state byte (UNGARRISON_CMD_STATE) through an s8, write it to the save bitstream in
 * fail-fast order, then call the no-op finish hook.  SAME EXECUTION: this is the write
 * mirror of sim_ungarrison_entity_command_slot_13, which restores the same state byte;
 * the other sim_*_entity_command_slot_12 writers use the same single-byte-then-finish
 * skeleton with their own command layouts. */
void sim_ungarrison_entity_command_slot_12(void *command) {
    s32 bitstream_write_u8(s8 *);
    s8 stateByte;

    stateByte = (s8)M2C_FIELD(command, s32 *, UNGARRISON_CMD_STATE);
    if (bitstream_write_u8(&stateByte) != 0) {
        return;
    }
    entity_command_save_finish(command);
}

/* LoadState (vtable slot 13) for the ungarrison entity command: read the command's
 * state byte from the save bitstream, staged on the stack as a u8 and widened to
 * s32 at UNGARRISON_CMD_STATE; a nonzero read aborts. Then call the no-op finish
 * hook entity_command_load_finish. SAME EXECUTION: no byte-identical twin, but the
 * fail-fast read-one-byte / widen / store / finish-hook shape is shared with the
 * other sim_*_entity_command_slot_13 loaders (teleport, assist-structure,
 * move-engineer, waiting-to-die, stop), which differ only in field layout and
 * offset; its SaveState twin is slot_12 (bitstream_write_u8 + entity_command_save_finish). */
void sim_ungarrison_entity_command_slot_13(void *command) {
    s32 bitstream_read_u8(u8 *);
    u8 stateByte;

    if (bitstream_read_u8(&stateByte) != 0) {
        return;
    }
    M2C_FIELD(command, s32 *, UNGARRISON_CMD_STATE) = (s32)stateByte;
    entity_command_load_finish(command);
}

/* Deleting destructor (vtable slot 07) of the ungarrison entity command: release the
 * entity-command base (restore the vtable, drop listeners and unlink from the sim scan
 * manager), free the command block with effect_free and return the command pointer.
 * SAME EXECUTION: byte-identical to sim_teleport_entity_command_slot_07,
 * sim_waiting_to_die_entity_command_slot_07 and the other entity-command slot_07 destroy
 * handlers (sim_idle_mine_, sim_idle_production_structure_, sim_mark_for_destruction_,
 * sim_move_engineer_ and sim_move_projectile_base_entity_command_slot_07), all of which
 * run this release-then-effect_free-return-self chain. */
s32 sim_ungarrison_entity_command_slot_07(s32 command) {
    entity_command_base_release();
    effect_free(command);
    return command;
}

s32 sim_ungarrison_entity_command_slot_06(s32 command) {
    /* Non-deleting destructor (vtable slot 06) of the ungarrison entity command:
     * run the shared entity-command base teardown (restore the base vtable, drop every
     * listener, unlink from the sim scan manager and destroy the listener list) and
     * hand back the command handle without freeing its allocation. SAME EXECUTION:
     * byte-identical to sim_waiting_to_die_entity_command_slot_06,
     * sim_garrison_entity_command_slot_06, sim_produce_unit_entity_command_slot_06,
     * sim_harvest_engineer_entity_command_slot_06 and
     * sim_assist_structure_entity_command_slot_06; the slot_07 siblings add the
     * effect_free call before returning. */
    entity_command_base_release();
    return command;
}

/* Initialise a kind-28 sim waiting-to-die entity command: run the generic base
 * constructor, install the waiting-to-die vtable at +0 and clear the cached dying
 * flag at +24. NOTE (same execution): byte-identical to
 * sim_stop_entity_command_construct (only the class id and vtable differ); the
 * base-init / vtable-install / state-clear skeleton is also shared with
 * ungarrison_entity_command_construct. */
void *sim_waiting_to_die_entity_command_construct(void *command) {
    extern M2C_UNK g_sim_waiting_to_die_entity_command_vtable;

    entity_command_base_init(command, SIM_WAITING_TO_DIE_CMD_KIND);
    M2C_FIELD(command, M2C_UNK **, SIM_WAITING_TO_DIE_CMD_VTABLE) = &g_sim_waiting_to_die_entity_command_vtable;
    M2C_FIELD(command, s8 *, SIM_WAITING_TO_DIE_CMD_FLAG) = 0;
    return command;
}

/* Non-deleting destructor (vtable slot 06) of the waiting-to-die entity command: release
 * the entity-command base (restore the base vtable, drop listeners, unlink from the sim scan
 * manager and destroy the embedded listener list) without freeing the command block, then
 * return the command pointer. NOTE (same execution): byte-identical to the other slot_06
 * release handlers (sim_teleport_entity_command_release_base,
 * sim_ungarrison_entity_command_slot_06, sim_idle_mine_entity_command_release_base and
 * sim_move_projectile_base_entity_command_slot_06), all of which run this same
 * release-and-return-self chain; the slot_07 destructors add effect_free before returning. */
s32 sim_waiting_to_die_entity_command_slot_06(s32 command) {
    entity_command_base_release();
    return command;
}

/* Deleting destructor (vtable slot 07) of the waiting-to-die entity command: release
 * the entity-command base (restore the vtable, drop listeners and unlink from the sim
 * scan manager), free the command block with effect_free and return the command pointer.
 * SAME EXECUTION: byte-identical to the other entity-command slot_07 destroy handlers
 * (sim_teleport_entity_command_slot_07, sim_ungarrison_entity_command_slot_07 and the
 * idle-mine, idle-production-structure, mark-for-destruction, move-engineer and
 * move-projectile-base slot_07 handlers), all of which run this release-then-free chain. */
s32 sim_waiting_to_die_entity_command_slot_07(s32 command) {
    entity_command_base_release();
    effect_free(command);
    return command;
}

/* Waiting-to-die entity command vtable slot 05: an intentional no-op (a bare
 * `bx lr` body); the command only overrides the hooks it needs.
 * SAME EXECUTION (byte-identical): sim_die_entity_command_slot_05 and the other
 * empty entity-command slot_05 handlers, plus
 * sim_waiting_to_die_entity_command_slot_08/_09. */
void sim_waiting_to_die_entity_command_slot_05(void) {
}

/* Waiting-to-die entity command vtable slot 08: an intentional no-op (a bare
 * `bx lr` body); the command only overrides the hooks it needs.
 * SAME EXECUTION (byte-identical): sim_waiting_to_die_entity_command_slot_05 and
 * _09, and the other empty entity-command slot_05 no-op handlers. */
void sim_waiting_to_die_entity_command_slot_08(void) {
}

/* Waiting-to-die entity command vtable slot 09: an intentional no-op (a bare
 * `bx lr` body); the command only overrides the hooks it needs.
 * SAME EXECUTION (byte-identical): sim_waiting_to_die_entity_command_slot_05 and
 * _08, and sim_die_entity_command_slot_05 leave their slot just as empty. */
void sim_waiting_to_die_entity_command_slot_09(void) {
}

/* Vtable slot 10 (the release / dying query) of the waiting-to-die entity command: when the
 * event reports a dying unit (kind SIM_DYING_ENTITY_KIND), cache a 1 in the command's dying flag
 * byte, otherwise 0, and return that byte as an s32.
 * SAME EXECUTION: sim_freeze_entity_command_slot_10 runs the same kind-7 event test (it cancels
 * its countdown instead of caching a flag), and sim_waiting_to_die_entity_command_slot_11 just
 * reads back the flag byte stored here. */
s32 sim_waiting_to_die_entity_command_slot_10(void *command, M2C_UNK arg1, void *event) {
    s32 isDying;
    if (M2C_FIELD(event, s32 *, SIM_ENTITY_EVENT_KIND_OFF) == SIM_DYING_ENTITY_KIND) {
        isDying = 1;
    } else {
        isDying = 0;
    }
    M2C_FIELD(command, u8 *, SIM_WAITING_TO_DIE_CMD_FLAG) = isDying;
    return isDying & 255;
}

/* Vtable slot 11 of the waiting-to-die entity command: report the cached dying flag
 * byte at SIM_WAITING_TO_DIE_CMD_FLAG (+24), the value stored by slot_10 when the
 * event reports a dying unit. SAME EXECUTION: byte-identical to
 * sim_freeze_entity_command_slot_11, which returns its own done flag byte with the
 * same one-byte load. */
u8 sim_waiting_to_die_entity_command_slot_11(void *command) {
    return M2C_FIELD(command, u8 *, SIM_WAITING_TO_DIE_CMD_FLAG);
}

/* SaveState (vtable slot 12) for the sim waiting-to-die entity command: write the
 * cached dying flag byte at SIM_WAITING_TO_DIE_CMD_FLAG (+24) to the save bitstream
 * via bitstream_write_u8_alt (a one-byte write), aborting on failure; on success
 * call the no-op finish hook. NOTE (same execution): byte-identical to
 * sim_stop_entity_command_slot_12, and the write mirror of the slot_13 loader
 * sim_waiting_to_die_entity_command_slot_13, which restores the same byte. */
void sim_waiting_to_die_entity_command_slot_12(s32 command) {
    s32 bitstream_write_u8_alt(s32);
    M2C_UNK entity_command_save_finish(s32);
    if (bitstream_write_u8_alt(command + SIM_WAITING_TO_DIE_CMD_FLAG) != 0) {
        return;
    }
    entity_command_save_finish(command);
}

/* LoadState (vtable slot 13) for the waiting-to-die entity command: fail-fast restore
 * of the cached dying flag at SIM_WAITING_TO_DIE_CMD_FLAG, read as one byte through
 * bitstream_read_u8_alt; a nonzero read aborts, otherwise call the no-op finish hook.
 * SAME EXECUTION: byte-identical to sim_stop_entity_command_slot_13; it is the read
 * mirror of sim_waiting_to_die_entity_command_slot_12 (SaveState). */
void sim_waiting_to_die_entity_command_slot_13(s32 command) {
    s32 bitstream_read_u8_alt(s32);
    M2C_UNK entity_command_load_finish(s32);
    if (bitstream_read_u8_alt(command + SIM_WAITING_TO_DIE_CMD_FLAG) != 0) {
        return;
    }
    entity_command_load_finish(command);
}

#define RET_756AC void
RET_756AC game_rule_manager_release_handles(void *arg0);

/* Same execution as the original (97.0%): every call, argument, stored offset and branch
 * is identical. Only the last registration's two stack arguments differ: the target builds
 * them in registers (r1=&data_0214a728, r12=77) straight into the 8-byte outgoing area,
 * while any struct-by-value source form here gives a 16-byte frame with two extra home
 * stores, and direct 6-arg scalars give the right frame but a different call schedule. */
#pragma scheduling off
s32 game_rule_manager_init(s32 arg0, M2C_UNK arg1) {
    void *func_020097f8(void);
    void *func_0208330c(void);
    s32 func_02009a3c(void *, s32, void *, s32, void *, s32);
    void game_rule_manager_event_dispatch(void *, void *);
    extern M2C_UNK g_game_rule_manager_vtable;
    extern M2C_UNK data_0214a728;
    struct Pair { void *p; s32 n; };
    struct Pair pair;
    M2C_FIELD(arg0, s32 *, 0) = &g_game_rule_manager_vtable;
    M2C_FIELD(arg0, s32 *, 4) = arg1;
    M2C_FIELD(arg0, u8 *, 32) = 0;
    M2C_FIELD(arg0, s32 *, 28) = func_02009a3c(func_020097f8(), 15, game_rule_manager_event_dispatch, arg0, &data_0214a728, 37);
    M2C_FIELD(arg0, s32 *, 12) = func_02009a3c(func_020097f8(), 37, game_rule_manager_event_dispatch, arg0, &data_0214a728, 45);
    M2C_FIELD(arg0, s32 *, 8) = func_02009a3c(func_0208330c() + 48, 51, game_rule_manager_event_dispatch, arg0, &data_0214a728, 53);
    M2C_FIELD(arg0, s32 *, 16) = func_02009a3c(func_0208330c() + 48, 57, game_rule_manager_event_dispatch, arg0, &data_0214a728, 61);
    M2C_FIELD(arg0, s32 *, 20) = func_02009a3c(func_0208330c() + 48, 58, game_rule_manager_event_dispatch, arg0, &data_0214a728, 69);
    { void *base = func_0208330c(); pair.p = &data_0214a728; pair.n = 77;
    M2C_FIELD(arg0, s32 *, 24) = ((s32 (*)(void *, s32, void *, s32, struct Pair))func_02009a3c)(base + 48, 59, game_rule_manager_event_dispatch, arg0, pair); }
    return arg0;
}
void *sim_game_rule_manager_slot_00(void *mgr) {
    extern M2C_UNK g_game_rule_manager_vtable;
    GameRuleManager *rule = (GameRuleManager *)mgr;

    /* Destroy vtable slot 00 of the game-rule manager effect: restore the manager
     * vtable at +0, release and clear the +28 listener handle, then release the five
     * remaining listener handles. NOTE (same execution): byte-identical to
     * sim_game_rule_manager_slot_01 apart from slot_01's trailing effect_free(mgr). */
    rule->vtable = &g_game_rule_manager_vtable;
    if (rule->handle5 != 0) {
        ref_handle_mark_release(&rule->handle5);
        rule->handle5 = 0;
    }
    game_rule_manager_release_handles(mgr);
    return mgr;
}

void *sim_game_rule_manager_slot_01(void *mgr) {
    extern M2C_UNK g_game_rule_manager_vtable;
    GameRuleManager *rule = (GameRuleManager *)mgr;

    /* Destroy vtable slot of the game-rule manager effect: restore the manager
     * vtable at +0, release and clear the +28 listener handle, release the five
     * remaining listener handles, then free the effect backing the manager.
     * NOTE (same execution): byte-identical to sim_game_rule_manager_slot_00
     * apart from the trailing effect_free(mgr). */
    rule->vtable = &g_game_rule_manager_vtable;
    if (rule->handle5 != 0) {
        ref_handle_mark_release(&rule->handle5);
        rule->handle5 = 0;
    }
    game_rule_manager_release_handles(mgr);
    effect_free(mgr);
    return mgr;
}

void game_rule_manager_create(s32 ruleMode) {
    s32 game_rule_manager_init(s32, s32);
    extern M2C_UNK g_game_rule_manager_alloc_tag;
    extern s32 g_game_rule_manager;
    s32 mgr;

    /* Allocate the game-rule manager effect, install its rules for this mode, and cache
     * it as the live manager (zero when allocation failed). */
    mgr = effect_alloc(sizeof(GameRuleManager), &g_game_rule_manager_alloc_tag, GAME_RULE_MANAGER_ALLOC_LINE);
    if (mgr != 0) {
        mgr = game_rule_manager_init(mgr, ruleMode);
    }
    g_game_rule_manager = mgr;
}

void game_rule_manager_destroy(void) {
    extern s32 g_game_rule_manager;

    /* Simulation teardown hook: if a live game-rule manager exists, call its vtable
     * slot 1 (sim_game_rule_manager_slot_01 - release the listeners and free the
     * effect), then clear the global live-manager pointer.
     * NOTE (same execution): magic_influence_pool_destroy and spell_target_pool_destroy
     * run this same slot-1-call-then-null shape on their own live-effect globals. */
    if (g_game_rule_manager != 0) {
        ((void (*)(s32))(*(s32 **)g_game_rule_manager)[1])(g_game_rule_manager);
    }
    g_game_rule_manager = 0;
}

/* Per-frame game-rule update for the live GameRuleManager.  The rules are purely
 * event-driven (see game_rule_manager_event_dispatch), so there is no per-frame work.
 * SAME EXECUTION: an empty body; no other handler runs this exact no-op update. */
void game_rule_manager_frame_update(GameRuleManager *manager) {
}

/* Callback registered on all six game-rule manager listener handles: switch on the
 * event kind at +12 and run the matching team-inventory release, selection or
 * cleanup handler, ignoring every other kind.
 * NOTE (same execution): this is the same kind-switched dispatch shape as
 * field_scene_menu_dispatch, field_map_ui_menu_dispatch and
 * user_army_squad_manager_dispatch; only the case sets differ. */
void game_rule_manager_event_dispatch(void *rule, void *event) {
    switch (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET)) {
    case GAME_RULE_EVT_RELEASE_HANDLES:
        game_rule_manager_release_handles_if_no_query(rule, event);
        break;
    case GAME_RULE_EVT_TEAM_INVENTORY:
        game_rule_activate_team_inventory(rule, (s32)event);
        break;
    case GAME_RULE_EVT_INVENTORY_CLEANUP:
        func_02075970();
        break;
    case GAME_RULE_EVT_IDLE_INVENTORY:
        game_rule_choose_idle_inventory(rule);
        break;
    case GAME_RULE_EVT_TEAM_INVENTORY_SIZE:
        game_rule_select_large_team_inventory(rule, (s32)event);
        break;
    case GAME_RULE_EVT_INVENTORY_BY_REF:
        game_rule_select_inventory_by_ref(rule, event);
        break;
    }
}

/* Release a game-rule manager's five registered listener handles (+8..+24):
 * for each non-null slot, fetch the sim RNG context, mark the handle for release
 * and null the slot.  The +28 handle is released separately by the sim slots. */
RET_756AC game_rule_manager_release_handles(void *arg0) {
    GameRuleManager *mgr = (GameRuleManager *)arg0;
    if (mgr->handle0 != 0) {
        rng_get_context();
        ref_handle_mark_release(&mgr->handle0);
        mgr->handle0 = 0;
    }
    if (mgr->handle1 != 0) {
        rng_get_context();
        ref_handle_mark_release(&mgr->handle1);
        mgr->handle1 = 0;
    }
    if (mgr->handle2 != 0) {
        rng_get_context();
        ref_handle_mark_release(&mgr->handle2);
        mgr->handle2 = 0;
    }
    if (mgr->handle3 != 0) {
        rng_get_context();
        ref_handle_mark_release(&mgr->handle3);
        mgr->handle3 = 0;
    }
    if (mgr->handle4 == 0)
        return;
    rng_get_context();
    ref_handle_mark_release(&mgr->handle4);
    mgr->handle4 = 0;
}

/* Game-rule event kind-15 callback: when the event carries no query position / queried
 * entity (GAME_RULE_EVT_QUERY_POS at +24), release the manager's registered listener
 * handles; otherwise do nothing.  SAME EXECUTION: byte-identical to
 * sim_team_release_listeners_if_no_query and collectable_item_menu_on_destroy, which
 * gate the same +24 check and call their own release routines on other objects. */
void game_rule_manager_release_handles_if_no_query(void *mgr, void *event) {
    if (M2C_FIELD(event, s32 *, GAME_RULE_EVT_QUERY_POS) != 0) {
        return;
    }
    game_rule_manager_release_handles(mgr);
}

/* Game-rule event handler: resolve the queried entity from the event's query
 * position, look up that entity's team state, and set the team's inventory
 * selection state to 1 to activate it.  Mode 0 only activates when the team has
 * no ordinary (category 0) item and its +104 flag is clear; modes 1/2 require a
 * clear flag and team_inventory_allows_activation to pass.
 * NOTE (same execution): no byte-for-byte twin elsewhere; the two switch arms
 * share the resolve / team-lookup / activate skeleton with different gates. */
void game_rule_activate_team_inventory(void *rule, s32 event) {
    s32 team_inventory_allows_activation(s32, s32);
    s32 inventory_team_has_ordinary_item();
    M2C_UNK inventory_set_selection_state(void *, M2C_UNK);
    s32 get_entity_at_query_pos(s32);
    void *get_other_team_state(s32);
    s32 queried_entity;
    void *team_state;

    switch (M2C_FIELD(rule, s32 *, 4)) {
    case 0:
        queried_entity = get_entity_at_query_pos(event + 24);
        if (queried_entity == 0) {
            return;
        }
        team_state = get_other_team_state(queried_entity + 228);
        if (team_state == NULL) {
            return;
        }
        if ((inventory_team_has_ordinary_item() == 0) && (M2C_FIELD(team_state, u8 *, 104) == 0)) {
            inventory_set_selection_state(team_state, 1);
            return;
        }
        return;
    case 1:
    case 2:
        queried_entity = get_entity_at_query_pos(event + 24);
        if (queried_entity == 0) {
            return;
        }
        team_state = get_other_team_state(queried_entity + 228);
        if (team_state == NULL) {
            return;
        }
        if (M2C_FIELD(team_state, u8 *, 104) != 0) {
            return;
        }
        if (team_inventory_allows_activation((s32)rule, queried_entity + 228) == 0) {
            return;
        }
        inventory_set_selection_state(team_state, 1);
        return;
    }
}

/* Returns 1 unless the team's item list blocks activation: an ordinary item
 * (category 0..6) blocks it, as does a costly group of summon/support items
 * when a category 7/10/11 item is present too (two or more such items, or
 * enough TEAM_RESOURCES to cover the highest price seen: 50/100/250).
 * NOTE (same execution): no function runs this whole check; inventory_count_used_with_filter
 * walks the same item list and category field but only counts items. */
s32 team_inventory_allows_activation(s32 rule, s32 teamCategory) {
    void *get_other_team_state(s32);
    void *get_selectable_unit_at_queried_pos(s32);
    s32 allowed;
    void *team;
    s32 hasSupportItem;
    s32 costlyCount;
    s32 priceThreshold;
    s32 index;
    s32 offset;
    s32 onlySummons;
    void *item;

    allowed = 1;
    team = get_other_team_state(teamCategory);
    if (team != NULL) {
        hasSupportItem = 0;
        costlyCount = 0;
        priceThreshold = 0;
        index = 0;
        onlySummons = 1;
        if (*(s32 *)((u8 *)team + TEAM_ITEM_REF_COUNT) > 0) {
            offset = 0;
            do {
                item = get_selectable_unit_at_queried_pos(*(s32 *)((u8 *)team + TEAM_ITEM_REF_FIRST) + offset);
                if (item != NULL) {
                    u8 itemCategory = *(u8 *)(*(u8 **)(*(u8 **)((u8 *)item + 352) + 8) + 92);
                    switch (itemCategory) {
                    case ITEM_CAT_USABLE_MIN:
                        costlyCount++;
                        onlySummons = 0;
                        if (priceThreshold < 50) {
                            priceThreshold = 50;
                        }
                        break;
                    case ITEM_CAT_SUPPORT_B:
                        costlyCount++;
                        onlySummons = 0;
                        if (priceThreshold < 100) {
                            priceThreshold = 100;
                        }
                        break;
                    case ITEM_CAT_SUMMON_A:
                    case ITEM_CAT_SUMMON_B:
                        costlyCount++;
                        if (priceThreshold < 250) {
                            priceThreshold = 250;
                        }
                        break;
                    case ITEM_CAT_SUPPORT_A:
                        hasSupportItem = 1;
                        break;
                    case ITEM_CAT_NONE:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case ITEM_CAT_SPELL_A:
                    case ITEM_CAT_SPELL_B:
                        allowed = 0;
                        break;
                    default:
                        break;
                    }
                }
                if (!allowed) {
                    break;
                }
                offset += 2;
                index++;
            } while (index < *(s32 *)((u8 *)team + TEAM_ITEM_REF_COUNT));
        }
        if (allowed != 0 && costlyCount >= 1 && (costlyCount > 1 || *(u32 *)((u8 *)team + TEAM_RESOURCES) >= (u32)priceThreshold) && (onlySummons == 0 || hasSupportItem != 0)) {
            allowed = 0;
        }
    }
    return allowed;
}

/* Game-rule event handler for a director-effect query.  It reacts only in rule
 * states 0-2 and with a valid effect id: with an idle effect present it moves the
 * idle effects into the requested AI state, otherwise it queues the one-shot hint
 * text; when the queried unit differs from the selected one it shows that unit's
 * name in the selection panel, otherwise message 14, and clears DISPCNT BG-mode
 * bit 2.  NOTE (same execution): the idle-state helpers inventory_choose_all_idle_refs and
 * inventory_set_idle_refs_alt are the same loop with a different state value, and show_message_from_text_object
 * has the same execution as show_message. */
void func_02075970(void *rule, void *query) {
    void *sim_dir_effect_get(u8 *);
    s32 inventory_has_idle_ref();
    s32 inventory_idle_refs_have_matching_team_refs(void *);
    s32 inventory_has_chosen_ref();
    void inventory_set_idle_refs_alt(void *);
    void inventory_choose_all_idle_refs(void *);
    s32 other_team_dir_chosen_query_idle();
    void game_rule_show_dir_effect_notice_once(void *);
    void *get_query_state(void);
    void point2d_init(void *);
    s32 sim_team_get_id(void *);
    void text_init(void *);
    void *text_get_data(void *);
    void text_build_message(void *, s32, void *, void *);
    void board_pos_copy(void *, void *);
    void show_message_from_text_object(void *, void *, s32);
    void text_free(void *);
    void show_message(s32, void *, s32);
    u8 pos[8], text[12], panelPos[8], messagePos[8];
    s32 effectId, effectUnitId, ruleState;
    u8 currentUnitId;

    ruleState = M2C_FIELD(rule, s32 *, 4);
    if (ruleState != 0 && ruleState != 1 && ruleState != 2)
        return;
    effectId = (s32)sim_dir_effect_get((u8 *)query + 24);
    if (!effectId)
        return;
    if (inventory_has_idle_ref(rule)) {
        if (inventory_idle_refs_have_matching_team_refs(rule)) {
            if (inventory_has_chosen_ref(rule)) {
                inventory_set_idle_refs_alt(rule);
                return;
            }
            inventory_choose_all_idle_refs(rule);
            return;
        }
        if (other_team_dir_chosen_query_idle(rule)) {
            game_rule_show_dir_effect_notice_once(rule);
            return;
        }
        if (!M2C_FIELD(get_query_state(), u8 *, 112))
            return;
        point2d_init(pos);
        currentUnitId = g_skirmish_session_state[20];
        effectUnitId = sim_team_get_id((void *)effectId);
        if (effectUnitId != currentUnitId) {
            u32 unitIndex;
            void *unitStats;
            text_init(text);
            unitIndex = sim_team_get_id((void *)effectId) & 255;
            unitStats = text_get_data((void *)((u8 *)g_unit_skirmish_stats + unitIndex * 164));
            text_build_message(text, 361, &data_0214a72c, unitStats);
            board_pos_copy(panelPos, pos);
            show_message_from_text_object(text, panelPos, 6000);
            text_free(text);
            return;
        }
        board_pos_copy(messagePos, pos);
        show_message(14, messagePos, 6000);
        {
            u32 bgMode = (*(volatile u32 *)REG_DISPCNT_MAIN & DISPCNT_BG_MODE_MASK) >> DISPCNT_BG_MODE_SHIFT;
            *(volatile u32 *)REG_DISPCNT_MAIN = (*(volatile u32 *)REG_DISPCNT_MAIN & ~DISPCNT_BG_MODE_MASK) | ((bgMode & ~DISPCNT_BG_MODE_BIT2) << DISPCNT_BG_MODE_SHIFT);
        }
        return;
    }
    game_rule_show_dir_effect_notice_once(rule);
}

/* Return 1 when any team inventory ref registered in g_item_ref_list carries a
 * chosen selection state (INVENTORY_STATE_CHOSEN or the active-player variant
 * INVENTORY_STATE_CHOSEN_ACTIVE), else 0. NOTE (same execution): no byte-identical
 * whole-function twin exists, but this walks the same holder as inventory_has_idle_ref
 * (idle-ref test) and inventory_choose_all_idle_refs / inventory_set_idle_refs_alt (which write states 2 and 3
 * instead of testing them), all through INVENTORY_SELECTION_STATE. */
s32 inventory_has_chosen_ref(void) {
    u8 *list = g_item_ref_list;
    s32 i = 0;
    if (*(s32 *)(list + ITEM_REF_LIST_COUNT) > 0) {
        void **refs = *(void ***)(list + ITEM_REF_LIST_ARRAY);
        do {
            s32 state = *(s32 *)((u8 *)refs[i] + INVENTORY_SELECTION_STATE);
            switch (state) {
            case INVENTORY_STATE_CHOSEN:
            case INVENTORY_STATE_CHOSEN_ACTIVE:
                return 1;
            default:
                break;
            }
            i++;
        } while (i < *(volatile s32 *)(list + ITEM_REF_LIST_COUNT));
    }
    return 0;
}

/* Check whether the queried team is another team whose direction effect has chosen a
 * state and the query state word is still idle. NOTE (same execution): no byte-identical twin; the
 * queried-ref/param-pair comparison is shared with query_state_is_active, and
 * inventory_has_chosen_ref reads the same DIR_EFFECT_SELECTION_STATE field for chosen/active. */
s32 other_team_dir_chosen_query_idle(void) {
    void *sim_dir_effect_get(u8 *);
    u8 *get_query_param_pair();
    void *get_query_state();
    u8 *get_queried_team_ref();
    u8 teamRef;

    get_query_state();
    teamRef = *get_queried_team_ref();
    if ((teamRef != *get_query_param_pair()) && (M2C_FIELD(sim_dir_effect_get(&teamRef), s32 *, DIR_EFFECT_SELECTION_STATE) == DIR_EFFECT_SELECTION_OTHER) && (M2C_FIELD(get_query_state(), s32 *, QUERY_STATE_COUNT) == 0)) {
        return 1;
    }
    return 0;
}

/* GAME_RULE_EVT_TEAM_INVENTORY_SIZE handler: in manager mode 2, resolve the
 * queried team's state from the event's team-ref byte; when that team holds at
 * least GAME_RULE_LARGE_TEAM_MIN_RESOURCES, mark its direction chosen, refresh
 * idle item refs and show the one-shot dir-effect notice.
 * NOTE (same execution): this is the team-lookup / gate / select / refresh
 * skeleton shared with game_rule_select_inventory_by_ref (a richness gate here,
 * an idle-state gate there); inventory_set_idle_refs_alt and game_rule_show_dir_effect_notice_once are the shared
 * idle-ref update and notice helpers. */
void game_rule_select_large_team_inventory(void *rule, s32 event) {
    void *get_other_team_state(s32);
    s32 inventory_set_selection_state(void *, s32);
    void inventory_set_idle_refs_alt(void *);
    void game_rule_show_dir_effect_notice_once(void *);
    void *teamState;

    if (((GameRuleManager *)rule)->arg != 2)
        return;
    teamState = get_other_team_state(event + DIR_EFFECT_EVENT_KEY_OFF);
    if (teamState == 0)
        return;
    if (*(u32 *)((u8 *)teamState + TEAM_RESOURCES) < GAME_RULE_LARGE_TEAM_MIN_RESOURCES)
        return;
    inventory_set_selection_state(teamState, DIR_EFFECT_SELECTION_CHOSEN);
    inventory_set_idle_refs_alt(rule);
    game_rule_show_dir_effect_notice_once(rule);
}

/* Handle GAME_RULE_EVT_INVENTORY_BY_REF: look up the team ref named by the event's
 * DIR_EFFECT_EVENT_KEY_OFF byte and, if that team's inventory is still idle, mark it
 * chosen, set every idle item ref to state 3 and show the one-shot dir-effect notice.
 * NOTE (same execution): game_rule_select_large_team_inventory uses the same team-lookup / idle-gate / select /
 * refresh skeleton with a different gate, and inventory_set_idle_refs_alt/game_rule_show_dir_effect_notice_once are the
 * shared idle-ref update and notice helpers used by the other inventory handlers. */
void game_rule_select_inventory_by_ref(void *rule, void *event) {
    void *get_other_team_state(s32);
    s32 inventory_set_selection_state(void *, s32);
    void inventory_set_idle_refs_alt(void *);
    void game_rule_show_dir_effect_notice_once(void *);
    u8 teamRef;
    void *teamState;

    teamRef = *(u8 *)((u8 *)event + DIR_EFFECT_EVENT_KEY_OFF);
    teamState = get_other_team_state((s32)&teamRef);
    if (teamState == 0) {
        return;
    }
    if (*(s32 *)((u8 *)teamState + DIR_EFFECT_SELECTION_STATE) != 0) {
        return;
    }
    inventory_set_selection_state(teamState, DIR_EFFECT_SELECTION_CHOSEN);
    inventory_set_idle_refs_alt(rule);
    game_rule_show_dir_effect_notice_once(rule);
}

/* Handle a GAME_RULE_EVT_IDLE_INVENTORY event: in manager modes 0..2 only, and
 * only when the idle item refs' teams mutually recognise each other's player
 * refs, promote every idle ref in g_item_ref_list to INVENTORY_STATE_CHOSEN.
 * NOTE (same execution): no byte-identical twin; the {0,1,2} mode guard is the
 * same fail-fast shape used by game_rule_activate_team_inventory and
 * func_02075970, but those handlers carry out different selection steps. */
void game_rule_choose_idle_inventory(void *rule) {
    void inventory_choose_all_idle_refs(void *);
    s32 inventory_idle_refs_have_matching_team_refs(void *);
    s32 ruleMode;

    ruleMode = M2C_FIELD(rule, s32 *, GAME_RULE_MODE);
    if ((ruleMode != 0) && (ruleMode != 1) && (ruleMode != 2)) {
        return;
    }
    if (inventory_idle_refs_have_matching_team_refs(rule) == 0) {
        return;
    }
    inventory_choose_all_idle_refs(rule);
}

/* Return 1 when any team inventory ref registered in g_item_ref_list is still in
 * INVENTORY_STATE_IDLE, else 0. NOTE (same execution): inventory_has_chosen_ref
 * walks the same holder, testing for a chosen state instead. */
s32 inventory_has_idle_ref(void) {
    u8 *list = g_item_ref_list;
    s32 i = 0;
    if (*(s32 *)(list + ITEM_REF_LIST_COUNT) > 0) {
        void **refs = *(void ***)(list + ITEM_REF_LIST_ARRAY);
        do {
            if (*(s32 *)((u8 *)refs[i] + INVENTORY_SELECTION_STATE) == INVENTORY_STATE_IDLE)
                return 1;
            i++;
        } while (i < *(volatile s32 *)(list + ITEM_REF_LIST_COUNT));
    }
    return 0;
}

/* Put every idle item-ref widget in g_item_ref_list into the chosen selection
 * state, reloading the ref count each iteration. NOTE (same execution):
 * func_02075d40 is the same loop with INVENTORY_STATE_ALT instead of
 * INVENTORY_STATE_CHOSEN. */
void inventory_choose_all_idle_refs(void *rule) {
    s32 inventory_set_selection_state(void *, s32);
    void *refList;
    s32 i;
    s32 count;
    void **refs;
    void *ref;
    refList = g_item_ref_list;
    i = 0;
    count = *(s32 *)((u8 *)refList + ITEM_REF_LIST_COUNT);
    if (count <= 0)
        return;
    do {
        refs = *(void ***)((u8 *)refList + ITEM_REF_LIST_ARRAY);
        ref = refs[i];
        if (*(s32 *)((u8 *)ref + INVENTORY_SELECTION_STATE) == INVENTORY_STATE_IDLE)
            inventory_set_selection_state(ref, INVENTORY_STATE_CHOSEN);
        i++;
        count = *(s32 *)((u8 *)refList + ITEM_REF_LIST_COUNT);
    } while (i < count);
}

/* Set every idle item ref in g_item_ref_list to the alternate selection state.
 * NOTE (same execution): state-3 twin of func_02075cec (state 2); both walk the
 * same item-ref holder (array at ITEM_REF_LIST_ARRAY, count at ITEM_REF_LIST_COUNT),
 * like the idle-ref test inventory_has_idle_ref, writing through INVENTORY_SELECTION_STATE. */
void inventory_set_idle_refs_alt(void *rule) {
    s32 inventory_set_selection_state(void *, s32);
    void *holder;
    s32 i;
    s32 count;
    void **refs;
    void *ref;

    holder = g_item_ref_list;
    i = 0;
    count = *(s32 *)((u8 *)holder + ITEM_REF_LIST_COUNT);
    if (count <= 0)
        return;
    do {
        refs = *(void ***)((u8 *)holder + ITEM_REF_LIST_ARRAY);
        ref = refs[i];
        if (*(s32 *)((u8 *)ref + INVENTORY_SELECTION_STATE) == INVENTORY_STATE_IDLE)
            inventory_set_selection_state(ref, INVENTORY_STATE_ALT);
        i++;
        count = *(s32 *)((u8 *)holder + ITEM_REF_LIST_COUNT);
    } while (i < count);
}

void game_rule_show_dir_effect_notice_once(void *mgr) {
    M2C_UNK AddText(s32, s32);
    s32 rng_get_context();
    s32 dir_effect_notice_event_create();
    GameRuleManager *rule = (GameRuleManager *)mgr;
    s32 textContext;

    /* Queue the one-shot direction-effect notice on the active simulation's text list,
     * unless it was already shown. NOTE (same execution): no byte-identical whole-function
     * twin; the AddText(rng_get_context() + SIM_TEXT_LIST_OFF, <sim-event creator>) tail is
     * shared with the other one-shot notice wrappers. */
    if (rule->dirNoticeShown != 0) {
        return;
    }
    textContext = rng_get_context();
    AddText(textContext + SIM_TEXT_LIST_OFF, dir_effect_notice_event_create());
    rule->dirNoticeShown = 1U;
}

s32 inventory_idle_refs_have_matching_team_refs(void *rule) {
    void *team_state_contains_kind(void *, void *);
    extern void *g_item_ref_list;
    void *innerList;
    void *list;
    s32 refIndex;
    void *ref;
    s32 otherIndex;
    void *otherRef;

    /* Return 1 when every pair of idle inventory refs belongs to mutually related
       teams: each idle ref's owning team must list the other's player ref and vice
       versa.  The rule argument is unused; this is the pairwise check used by the
       inventory idle-selection controller before it applies a selection state. */
    refIndex = 0;
    list = g_item_ref_list;
    while (refIndex < M2C_FIELD(list, s32 *, ITEM_REF_LIST_COUNT) - 1) {
        ref = ((void **)M2C_FIELD(list, void **, ITEM_REF_LIST_ARRAY))[refIndex];
        if (ref != NULL && M2C_FIELD(ref, s32 *, INVENTORY_SELECTION_STATE) == 0) {
            innerList = g_item_ref_list;
            for (otherIndex = refIndex + 1; otherIndex < M2C_FIELD(innerList, s32 *, ITEM_REF_LIST_COUNT); otherIndex++) {
                otherRef = ((void **)M2C_FIELD(innerList, void **, ITEM_REF_LIST_ARRAY))[otherIndex];
                if (otherRef != NULL && M2C_FIELD(otherRef, s32 *, INVENTORY_SELECTION_STATE) == 0 &&
                    (team_state_contains_kind(ref, (u8 *)otherRef + INVENTORY_PLAYER_REF) == 0 || team_state_contains_kind(otherRef, (u8 *)ref + INVENTORY_PLAYER_REF) == 0)) {
                    return 0;
                }
            }
        }
        refIndex++;
    }
    return 1;
}

void area_of_influence_manager_create(void) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK **area_of_influence_manager_init();
    extern M2C_UNK g_area_of_influence_manager_alloc_tag;
    extern s32 g_spell_query_pos_list;
    s32 mgr;

    /* Allocate the area-of-influence manager effect, initialise it (install its
     * vtable and empty query-tile vector) when allocation succeeded, and cache the
     * result as the live spell query-position list. The init call relies on the
     * empty-call forward declaration: its pointer argument rides in r0.
     * NOTE (same execution): magic_influence_pool_create and field_manager_create
     * use this same alloc/init/cache shape. */
    mgr = effect_alloc(AREA_OF_INFLUENCE_MANAGER_SIZE, &g_area_of_influence_manager_alloc_tag, AREA_OF_INFLUENCE_MANAGER_ALLOC_LINE);
    if (mgr != 0) {
        mgr = area_of_influence_manager_init();
    }
    g_spell_query_pos_list = mgr;
}

/* Release the per-frame spell query-position list during simulation teardown: call
 * its vtable slot 1 (the list's release hook) with the list itself, then clear the
 * global. NOTE (same execution): func_0207ce00 (g_magic_influence_pool),
 * func_0207b4b8 (g_spell_target_pool) and sim_active_simulation_destroy (g_sim_rng_context +4) run
 * this same vtable-slot-1-then-clear teardown shape. */
void spell_query_pos_list_release(void) {
    extern s32 g_spell_query_pos_list;
    if (g_spell_query_pos_list != 0) {
        ((void (*)(s32))(*(s32 **)g_spell_query_pos_list)[1])(g_spell_query_pos_list);
    }
    g_spell_query_pos_list = 0;
}

/* Non-deleting destructor (vtable slot 0) for the area-of-influence manager effect:
 * tear down the embedded spell-ref query vector at +4, leaving the manager block
 * itself alive, and return the manager pointer. The deleting sibling (slot 1,
 * area_of_influence_manager_destroy) runs this same teardown plus effect_free.
 * NOTE (same execution): byte-identical to the other slot_00 non-deleting
 * destructors file_info_release, stack_array_entity_ref_slot_00 and
 * field_dir_grid_destroy, all of which destroy one embedded member and return self. */
s32 area_of_influence_manager_release(s32 mgr) {
    M2C_UNK array_spell_ref_slot_00(s32);
    array_spell_ref_slot_00(mgr + 4);
    return mgr;
}

/* Deleting destructor (vtable slot 1) for the area-of-influence manager effect:
 * destroy the embedded spell-ref query vector at +4, then free the manager block
 * itself and return it. Called by spell_query_pos_list_release at teardown.
 * NOTE (same execution): byte-identical to sim_firing_manager_slot_01 (which tears
 * down an entity-ref vector instead) and to destroy_effect_task_manager,
 * file_info_type_slot_01 and stack_array_entity_ref_slot_01; the non-deleting
 * slot-00 destructors (sim_firing_manager_release_refs and
 * sim_area_of_influence_manager_slot_00) are the same teardown without the
 * trailing effect_free. */
s32 area_of_influence_manager_destroy(s32 mgr) {
    array_spell_ref_slot_00(mgr + 4);
    effect_free(mgr);
    return mgr;
}

s32 query_pos_vec_contains(void *);
void pair_vector_b_push_back(void *, s32);
/* Register a spell's query tile in the per-frame query-position list, skipping
 * duplicates. Called by the shared spell slot_03 tail via g_spell_query_pos_list.
 * NOTE (same execution): unit_pos_list_register_pair, sim_projectile_add_entity_ref
 * and shop_menu_add_selected_pair use the same contains-check / copy / push shape;
 * only the list base and the pair-vector helper differ. */
void spell_query_pos_register(void *posList, u8 *tile) {
    Vec2b tileCopy;
    if (query_pos_vec_contains((u8 *)posList + 4) != 0)
        return;
    tileCopy = *(Vec2b *)tile;
    ((void (*)(void *, Vec2b))pair_vector_b_push_back)((u8 *)posList + 4, tileCopy);
}

/* Refreshes the current query tile's entry in the spell query-position list:
 * finds the entry whose unit matches the current query pair and overwrites its
 * two bytes with that pair, or does nothing when no entry matches. The caller's
 * second argument (the query tile) rides through unchanged in r1 into
 * pair_vector_b_index_of as the ref to match. NOTE (same execution): no
 * byte-identical twin; spell_query_pos_register adds tiles to this same list,
 * and pair_vector_b_index_of shares its index scan with pair_vec_index_of and
 * magic_ref_list_index_of. */
void spell_query_pos_update_current(void *posList) {
    void *get_current_query_pair(void);
    s32 pair_vector_b_index_of(void *);
    s32 pairIndex;
    u8 *currentPair;
    u8 *entry;

    pairIndex = pair_vector_b_index_of((u8 *)posList + 4);
    if (pairIndex < 0)
        return;
    currentPair = get_current_query_pair();
    entry = (u8 *)M2C_FIELD(posList, u8 **, 8) + pairIndex * 2;
    entry[0] = currentPair[0];
    entry[1] = currentPair[1];
}

/* Set up a freshly allocated area-of-influence manager: install its vtable at +0
 * and initialise the embedded spell-ref query vector at +4 with auto-shrink enabled.
 * The caller hands the manager in r0 through an empty-call forward declaration.
 * NOTE (same execution): sim_scan_manager_init, spell_source_tracker_init and
 * inventory_collection_init install a manager vtable and an embedded list the same
 * way, with different vtables and allocator tags; none is a byte-identical twin. */
M2C_UNK **area_of_influence_manager_init(M2C_UNK **manager) {
    M2C_UNK array_spell_ref_init(s32, M2C_UNK);
    extern M2C_UNK g_area_of_influence_manager_vtable;
    *manager = &g_area_of_influence_manager_vtable;
    array_spell_ref_init((void *)((s8 *)manager + 4), 1);
    return manager;
}
extern u8 g_skirmish_session_state[24];
extern u8 g_unit_skirmish_stats[16];
extern u32 data_0214a72c;
extern void *g_item_ref_list;
