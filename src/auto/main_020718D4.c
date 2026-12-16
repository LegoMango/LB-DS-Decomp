/* 21 functions from 0x02071360 to 0x02072248 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u8 x;
} One;

struct Desc71360 {
    void *p;
    u8 b;
};

struct Unit71360 {
    u8 pad0[111];
    u8 extra;
    u8 pad1;
    u8 radius;
};

#include "entity_command_vtbl.h"

/* Execution-equivalent to the original: identical control flow, calls and
   results. The only remaining byte diff is a CodeWarrior register-allocation
   choice in the radius/extra square block (extra in r12 vs r3), which no C
   form has been found to reproduce. */
#pragma cplusplus on

#pragma cplusplus off

/* Retarget a patrol command's query ref (PATROL_CMD_QUERY_REF) to newRef. If
 * newRef resolves to the same unit as the current query ref, nothing changes;
 * otherwise, when the old query unit is a selectable, non-current unit that
 * still lists this command's PATROL_CMD_PAIR_C among its selected refs at
 * +460, that ref is unregistered. The new position is copied into the query
 * ref and PATROL_CMD_U8_130 is cleared.
 * NOTE (same execution): byte-for-byte identical to
 * sim_combat_hold_position_set_query_ref, func_02066208 and
 * sim_combat_stand_ground_set_target_ref; only the field offsets differ. */
void sim_patrol_command_set_query_ref(void *command, void *newRef) {
    M2C_UNK unit_pos_list_remove_ref(s32, s32);
    s32 get_selectable_unit_at_queried_pos(s32);
    s32 get_current_ref();
    s32 same_unit_ref(void *, s32);
    s32 pos_list_contains(s32, s32);
    s32 oldUnit;
    s32 oldRefNotCurrent;

    if (same_unit_ref(newRef, command + PATROL_CMD_QUERY_REF) != 0) {
        return;
    }
    if (same_unit_ref(command + PATROL_CMD_QUERY_REF, get_current_ref()) == 0) {
        oldRefNotCurrent = 1;
    } else {
        oldRefNotCurrent = 0;
    }
    if (oldRefNotCurrent != 0) {
        oldUnit = get_selectable_unit_at_queried_pos(command + PATROL_CMD_QUERY_REF);
        if ((oldUnit != 0) && (pos_list_contains(oldUnit + 460, command + PATROL_CMD_PAIR_C) != 0)) {
            unit_pos_list_remove_ref(oldUnit, command + PATROL_CMD_PAIR_C);
        }
    }
    M2C_FIELD(command, u8 *, PATROL_CMD_QUERY_REF) = (u8)M2C_FIELD(newRef, u8 *, 0);
    M2C_FIELD(command, u8 *, PATROL_CMD_QUERY_REF + 1) = (u8)M2C_FIELD(newRef, u8 *, 1);
    M2C_FIELD(command, s8 *, PATROL_CMD_U8_130) = 0;
}

/* Serializes the patrol command object's fields into the save bitstream with
   the bitstream_write_bytes write family and then advances via entity_command_save_finish. This is
   the SaveState half of the command's save/load pair; sim_patrol_entity_command_slot_13
   reads the same layout back (bitstream_read_bytes family, entity_command_load_finish).
   Same execution: bitstream_write_u8 and bitstream_write_u8_alt are identical one-byte writers
   (bitstream_write_bytes(ptr, 1)), and bitstream_write_u32 / bitstream_write_u32_alt are identical
   four-byte writers (bitstream_write_bytes(ptr, 4)). Sibling slot-12 handlers such as
   sim_assist_structure_entity_command_save_state and sim_die_entity_command_save_state
   share this serialize-then-advance shape on their own field offsets. */
void sim_patrol_entity_command_save_state(void *cmd) {
    s32 bitstream_write_byte_pair(void *);
    s32 bitstream_write_byte_pair_vec(void *);
    s32 bitstream_write_list8(void *);
    s32 bitstream_write_u8(s8 *);
    s32 bitstream_write_u8_alt(void *);
    s32 bitstream_write_u16(void *);
    s32 bitstream_write_u32(void *);
    s32 bitstream_write_u32_alt(void *);
    s32 bitstream_write_two_u8(void *);
    M2C_UNK entity_command_save_finish(void *);
    s8 value32;
    s8 value112;

    value32 = (s8)M2C_FIELD(cmd, s32 *, PATROL_SAVE_BYTE32);
    if (bitstream_write_u8(&value32) != 0) {
        return;
    }
    if (bitstream_write_list8(cmd + PATROL_SAVE_LIST8) != 0) {
        return;
    }
    if (bitstream_write_u32_alt(cmd + PATROL_SAVE_U32_60) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(cmd + PATROL_SAVE_U16_64) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(cmd + PATROL_SAVE_U16_66) != 0) {
        return;
    }
    if (bitstream_write_byte_pair_vec(cmd + PATROL_SAVE_LIST16) != 0) {
        return;
    }
    if (bitstream_write_u16(cmd + PATROL_SAVE_U16_92) != 0) {
        return;
    }
    if (bitstream_write_u32(cmd + PATROL_SAVE_U32_96) != 0) {
        return;
    }
    if (bitstream_write_u32(cmd + PATROL_SAVE_U32_100) != 0) {
        return;
    }
    if (bitstream_write_u32(cmd + PATROL_SAVE_U32_104) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(cmd + PATROL_SAVE_U8_108) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(cmd + PATROL_SAVE_U8_109) != 0) {
        return;
    }
    value112 = (s8)M2C_FIELD(cmd, s32 *, PATROL_SAVE_BYTE112);
    if (bitstream_write_u8(&value112) != 0) {
        return;
    }
    if (bitstream_write_u8(cmd + PATROL_SAVE_U8_116) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(cmd + PATROL_SAVE_U8_117) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(cmd + PATROL_SAVE_U16_118) != 0) {
        return;
    }
    if (bitstream_write_two_u8(cmd + PATROL_SAVE_SUB_120) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(cmd + PATROL_SAVE_U16_128) != 0) {
        return;
    }
    if (bitstream_write_u8(cmd + PATROL_SAVE_U8_130) != 0) {
        return;
    }
    entity_command_save_finish(cmd);
}

/* Deserialize one patrol-entity command record into COMMAND: read the fields
 * in order, bailing out on the first stream error, then run the family's
 * finish hook. Same execution as sim_patrol_entity_command_slot_12 (which uses
 * signed readers for its two staged bytes) and the other fail-fast sim
 * slot_NN loaders. */
void sim_patrol_entity_command_slot_13(void *command) {
    s32 bitstream_read_byte_pair(void *);
    s32 bitstream_read_byte_pair_vec(void *);
    s32 bitstream_read_list8(s32);
    s32 bitstream_read_u8(u8 *);
    s32 bitstream_read_u8_alt(void *);
    s32 bitstream_read_u16(void *);
    s32 bitstream_read_u32(void *);
    s32 bitstream_read_u32_alt(void *);
    s32 bitstream_read_two_u8(void *);
    M2C_UNK entity_command_load_finish(void *);
    u8 first_byte;
    u8 second_byte;

    if (bitstream_read_u8(&first_byte) != 0) {
        return;
    }
    M2C_FIELD(command, s32 *, 32) = (s32)first_byte;
    if (bitstream_read_list8(command + 36) != 0) {
        return;
    }
    if (bitstream_read_u32_alt(command + 60) != 0) {
        return;
    }
    if (bitstream_read_byte_pair(command + 64) != 0) {
        return;
    }
    if (bitstream_read_byte_pair(command + 66) != 0) {
        return;
    }
    if (bitstream_read_byte_pair_vec(command + 68) != 0) {
        return;
    }
    if (bitstream_read_u16(command + 92) != 0) {
        return;
    }
    if (bitstream_read_u32(command + 96) != 0) {
        return;
    }
    if (bitstream_read_u32(command + 100) != 0) {
        return;
    }
    if (bitstream_read_u32(command + 104) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(command + 108) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(command + 109) != 0) {
        return;
    }
    if (bitstream_read_u8(&second_byte) != 0) {
        return;
    }
    M2C_FIELD(command, s32 *, 112) = (s32)second_byte;
    if (bitstream_read_u8(command + 116) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(command + 117) != 0) {
        return;
    }
    if (bitstream_read_byte_pair(command + 118) != 0) {
        return;
    }
    if (bitstream_read_two_u8(command + 120) != 0) {
        return;
    }
    if (bitstream_read_byte_pair(command + 128) != 0) {
        return;
    }
    if (bitstream_read_u8(command + 130) != 0) {
        return;
    }
    entity_command_load_finish(command);
}

/* Vtable slot 04 of the patrol entity command: return the address of the
 * command's target entity ref (PATROL_CMD_TARGET).
 * NOTE (same execution): the hold-position (+40), combat-move (+36),
 * stand-ground (+32) and attack slot_04 getters are this same one-line address
 * getter for their own target ref field; only the offset differs. */
s32 sim_patrol_entity_command_slot_04(s32 command) {
    return command + PATROL_CMD_TARGET;
}

/* Vtable slot 02 (enabled/availability query) of the patrol entity command:
 * the command has no disabled state, so it always reports enabled (1).
 * SAME EXECUTION: byte-identical to the one-line enabled getters
 * sim_combat_move_entity_command_is_enabled, sim_combat_stand_ground_entity_command_slot_02,
 * sim_combat_hold_position_entity_command_is_enabled and
 * sim_attack_entity_command_is_enabled; sim_assist_structure_entity_command_slot_02
 * is the same getter shape but answers 0. */
s32 sim_patrol_entity_command_slot_02(void) {
    return 1;
}

void *sim_produce_unit_entity_command_init(void *cmd, void *unitRef) {
    M2C_UNK entity_command_base_init(void *, M2C_UNK);
    extern M2C_UNK g_produce_unit_entity_command_vtable;
    Vec2b *ref;

    /* Initialise a produce-unit entity command (kind 21): install its own vtable at +0
     * and the initial state 7 at +24, copy the caller's unit ref to PRODUCE_CMD_UNIT_REF,
     * then clear the target and both re-check flags.
     * NOTE (same execution): sim_repair_structure_entity_command_create (repair) and the two positioned constructors
     * use the same base-init / vtable-install / copy-a-pair skeleton with different
     * kinds, state values and offsets, so none is a byte-identical twin. */
    entity_command_base_init(cmd, PRODUCE_UNIT_CMD_KIND);
    M2C_FIELD(cmd, M2C_UNK **, 0) = &g_produce_unit_entity_command_vtable;
    M2C_FIELD(cmd, s32 *, PRODUCE_CMD_STATE) = PRODUCE_CMD_INIT_STATE;
    ref = (Vec2b *)unitRef;
    *(Vec2b *)((u8 *)cmd + PRODUCE_CMD_UNIT_REF) = *ref;
    M2C_FIELD(cmd, s32 *, PRODUCE_CMD_TARGET) = 0;
    M2C_FIELD(cmd, u8 *, PRODUCE_CMD_FLAG_CAP) = 0;
    M2C_FIELD(cmd, u8 *, PRODUCE_CMD_FLAG_KIND) = 0;
    return cmd;
}

/* Validate a produce-unit command and queue its action message: pick a garrisoned
 * producer (bailing out when none is available), reset the command state to
 * PRODUCE_STATE_EXECUTE, then add a produce action event (id 25) keyed by the
 * entity's SIM_ENT_MSG_CURSOR byte to the UI text buffer.
 * NOTE (same execution): the GetTextBuffer/create_action_event/AddText tail is
 * byte-for-byte identical to sim_construct_structure_entity_command_slot_08
 * (id 20), sim_repair_structure_entity_command_slot_08 (id 28) and the harvest
 * slot-08 handler; only the action id differs. */
void sim_produce_unit_entity_command_slot_08(void *cmd, void *entity) {
    s32 GetTextBuffer(void);
    s32 AddText(s32, s32);
    s32 create_action_event(One, s32);
    s32 sim_produce_unit_command_pick_target(void *);
    s32 textBuffer;
    One teamRef;

    if (sim_produce_unit_command_pick_target(cmd) == 0)
        return;
    M2C_FIELD(cmd, s32 *, PRODUCE_CMD_STATE) = PRODUCE_STATE_EXECUTE;
    textBuffer = GetTextBuffer();
    teamRef = *(One *)((u8 *)entity + SIM_ENT_MSG_CURSOR);
    AddText(textBuffer, create_action_event(teamRef, 25));
}

/* Picks the producer's first garrisoned unit as the produce-unit command target:
 * resolves PRODUCE_CMD_UNIT_REF, succeeds when the producer still has units in
 * its garrison array (clearing the capacity/kind re-check flags), and otherwise
 * leaves the command in PRODUCE_STATE_DONE (no producer) or PRODUCE_STATE_NO_TARGET.
 * NOTE (same execution): no byte-identical twin is known; the missing-producer
 * branch matches sim_produce_unit_can_produce's PRODUCE_STATE_DONE early-out and
 * sim_produce_unit_entity_command_state_6 consumes the target picked here. */
s32 sim_produce_unit_command_pick_target(void *cmd) {
    void *get_selected_unit(void *);
    s32 sim_entity_get_garrisoned_unit(void *, s32);
    void *producer;

    producer = get_selected_unit((u8 *)cmd + PRODUCE_CMD_UNIT_REF);
    if (producer == NULL) {
        *(s32 *)((u8 *)cmd + PRODUCE_CMD_STATE) = PRODUCE_STATE_DONE;
        return 0;
    }
    if (*(s32 *)((u8 *)producer + SIM_ENT_UNIT_ARRAY_COUNT) > 0) {
        *(s32 *)((u8 *)cmd + PRODUCE_CMD_TARGET) = sim_entity_get_garrisoned_unit(producer, 0);
        *(u8 *)((u8 *)cmd + PRODUCE_CMD_FLAG_CAP) = 0;
        *(u8 *)((u8 *)cmd + PRODUCE_CMD_FLAG_KIND) = 0;
        return 1;
    }
    *(s32 *)((u8 *)cmd + PRODUCE_CMD_STATE) = PRODUCE_STATE_NO_TARGET;
    return 0;
}

#pragma optimization_level reset
/* Validate a produce-unit command: require a finished producer, its owning team
 * effect, free capacity/stack space and inventory room for the product, and
 * enough value to cover its build cost; the two missing-target cases leave the
 * command in PRODUCE_STATE_DONE.
 * NOTE (same execution): the product-kind 5/6 -> inventory_free_stack_space vs
 * kind != 0 -> inventory_free_slots dispatch is reproduced by the produce-unit
 * state-6 handler (sim_produce_unit_command_state_6 in main_02072248.c); the
 * input-flag-forced cost plus team-value check mirrors
 * sim_construct_structure_entity_command_slot_08.  inventory_free_slots and
 * inventory_free_stack_space themselves share an identical early-out prefix. */
s32 sim_produce_unit_can_produce(void *cmd) {
    void *getInputFlags();
    s32 inventory_free_slots(void *);
    s32 inventory_free_stack_space(void *);
    u32 inventory_count_free_in_category(s32, u8);
    void *get_selected_unit(void *);
    void *get_other_team_state(void *);
    void *producer;
    void *teamEffect;
    u8 productKind;
    u32 need;

    producer = get_selected_unit((u8 *)cmd + PRODUCE_CMD_UNIT_REF);
    if (producer == NULL) {
        M2C_FIELD(cmd, s32 *, PRODUCE_CMD_STATE) = PRODUCE_STATE_DONE;
        return 0;
    }
    if (M2C_FIELD(producer, u8 *, SIM_ENT_BUILD_PROGRESS) < SIM_ENT_BUILD_PROGRESS_FULL) {
        return 0;
    }
    teamEffect = get_other_team_state((u8 *)producer + SIM_ENT_TEAM_REF);
    if (teamEffect == NULL) {
        M2C_FIELD(cmd, s32 *, PRODUCE_CMD_STATE) = PRODUCE_STATE_DONE;
        return 0;
    }
    productKind = M2C_FIELD(M2C_FIELD(M2C_FIELD(cmd, void **, PRODUCE_CMD_TARGET), void **, PRODUCE_CATALOG_ENTRY), u8 *, SIM_ENT_UNIT_CATEGORY);
    if (!(productKind != 6 && productKind != 5)) {
        if (inventory_free_stack_space(teamEffect) < 1) {
            return 0;
        }
    } else {
        if (productKind != 0) {
            if (inventory_free_slots(teamEffect) < 1) {
                return 0;
            }
        }
    }
    if (inventory_count_free_in_category((s32)teamEffect, M2C_FIELD(M2C_FIELD(M2C_FIELD(cmd, void **, PRODUCE_CMD_TARGET), void **, PRODUCE_TARGET_INFO), u8 *, PRODUCE_PRODUCT_CATEGORY)) < 1) {
        return 0;
    }
    if (M2C_FIELD(getInputFlags(), u8 *, 19) != 0) {
        need = 1;
    } else {
        need = M2C_FIELD(M2C_FIELD(M2C_FIELD(cmd, void **, PRODUCE_CMD_TARGET), void **, PRODUCE_CATALOG_ENTRY), u16 *, PRODUCE_BUILD_STEPS);
    }
    if (M2C_FIELD(teamEffect, u32 *, SIM_DIR_EFFECT_VALUE) < need) {
        return 0;
    }
    return 1;
}
/*
 * Executes the produce-unit command's state 0: validates the selected producer and
 * its build progress, reserves capacity for the product's category, adds the
 * product to the inventory and spends the effect's stock; returns 1 on success.
 * Each failure calls an empty hook and leaves the command in state 5 or 6.
 * NOTE (same execution): produce_unit_fail_readiness, produce_unit_fail_capacity,
 * produce_unit_fail_inventory and produce_unit_fail_value are all empty (bx lr).
 */
s32 sim_produce_unit_entity_command_execute(void *cmd) {
    void *get_selected_unit(void *);
    void produce_unit_fail_readiness();
    void *get_other_team_state(void *);
    s32 inventory_reserve_stack_space(void *, s32);
    s32 inventory_reserve_slots(void *, s32);
    void produce_unit_fail_capacity();
    s32 inventory_add_category_count(void *, u32);
    void produce_unit_fail_inventory();
    void *getInputFlags(void);
    s32 sim_dir_effect_spend_value(void *, u32);
    void produce_unit_fail_value();
    void *unit;
    void *effect;
    u32 amount;
    u8 kind;

    unit = get_selected_unit((u8 *)cmd + PRODUCE_CMD_UNIT_REF);
    if (!unit) {
        M2C_FIELD(cmd, s32 *, PRODUCE_CMD_STATE) = 5;
        return 0;
    }
    if (!M2C_FIELD(cmd, void **, PRODUCE_CMD_TARGET)) {
        M2C_FIELD(cmd, s32 *, PRODUCE_CMD_STATE) = 5;
        return 0;
    }
    if (M2C_FIELD(unit, u8 *, SIM_ENT_BUILD_PROGRESS) < 100) {
        ((void (*)(void *))produce_unit_fail_readiness)(cmd);
        M2C_FIELD(cmd, s32 *, PRODUCE_CMD_STATE) = 5;
        return 0;
    }
    effect = get_other_team_state((u8 *)unit + SIM_ENT_DIR_EFFECT);
    if (!effect) {
        M2C_FIELD(cmd, s32 *, PRODUCE_CMD_STATE) = 5;
        return 0;
    }
    kind = M2C_FIELD(M2C_FIELD(M2C_FIELD(cmd, void **, PRODUCE_CMD_TARGET), void **, PRODUCE_CATALOG_ENTRY), u8 *, SIM_ENT_UNIT_CATEGORY);
    if (!(kind != 6 && kind != 5)) {
        if (!inventory_reserve_stack_space(effect, 1)) {
            ((void (*)(void *))produce_unit_fail_capacity)(cmd);
            M2C_FIELD(cmd, s32 *, PRODUCE_CMD_STATE) = 5;
            return 0;
        }
        M2C_FIELD(cmd, u8 *, PRODUCE_CMD_FLAG_KIND) = 1;
    } else {
        if (kind != 0) {
            if (!inventory_reserve_slots(effect, 1)) {
                ((void (*)(void *))produce_unit_fail_capacity)(cmd);
                M2C_FIELD(cmd, s32 *, PRODUCE_CMD_STATE) = 5;
                return 0;
            }
            M2C_FIELD(cmd, u8 *, PRODUCE_CMD_FLAG_KIND) = 1;
        }
    }
    if (!inventory_add_category_count(effect, *(u8 *)(*(u8 **)(*(u8 **)((u8 *)cmd + PRODUCE_CMD_TARGET) + PRODUCE_TARGET_INFO) + PRODUCE_PRODUCT_CATEGORY))) {
        ((void (*)(void *))produce_unit_fail_inventory)(cmd);
        M2C_FIELD(cmd, s32 *, PRODUCE_CMD_STATE) = 6;
        return 0;
    }
    M2C_FIELD(cmd, u8 *, PRODUCE_CMD_FLAG_CAP) = 1;
    if (M2C_FIELD(getInputFlags(), u8 *, 19) != 0) {
        amount = 1;
    } else {
        amount = M2C_FIELD(M2C_FIELD(M2C_FIELD(cmd, void **, PRODUCE_CMD_TARGET), void **, PRODUCE_CATALOG_ENTRY), u16 *, PRODUCE_BUILD_STEPS);
    }
    if (sim_dir_effect_spend_value(effect, amount)) {
        return 1;
    }
    ((void (*)(void *))produce_unit_fail_value)(cmd);
    M2C_FIELD(cmd, s32 *, PRODUCE_CMD_STATE) = 6;
    return 0;
}

#pragma optimization_level 4
void sim_produce_unit_command_enqueue_action(void *cmd) {
    s32 sim_create_produce_unit_action(void *, M2C_UNK, s32, void *);
    M2C_UNK sim_enqueue_action(void *, s32);

    /* Produce-unit command state 1 (enqueue): build a produce action from the command's
     * target ref (PRODUCE_CMD_TARGET) and unit ref (PRODUCE_CMD_UNIT_REF), then append it
     * to the command's action queue. Called by sim_produce_unit_entity_command_slot_09.
     * NOTE (same execution): harvest_engineer_queue_harvest_action and harvest_engineer_queue_load_action build
     * and enqueue other action kinds with the same create-action / enqueue skeleton. */
    sim_enqueue_action(cmd, sim_create_produce_unit_action(cmd, 0, M2C_FIELD(cmd, s32 *, PRODUCE_CMD_TARGET), (u8 *)cmd + PRODUCE_CMD_UNIT_REF));
}

/* Failure hook for the produce-unit command: called when spending the effect's
 * stock fails, before the command moves to state 6. It does nothing.
 * Same execution: produce_unit_fail_readiness, produce_unit_fail_capacity and
 * produce_unit_fail_inventory are empty failure hooks too (all `bx lr`). */
void produce_unit_fail_value(void) {
}

/* Empty failure hook: called when the producer cannot reserve inventory capacity
 * for the product, before the caller sets the command state and aborts the build.
 * Same execution as the other empty produce-unit failure hooks
 * (produce_unit_fail_readiness, produce_unit_fail_inventory, produce_unit_fail_value): all just return. */
void produce_unit_fail_capacity(void) {
}

/* Failure hook for the produce-unit command: called when the selected producer
 * has not finished building (progress below 100), before the command moves to
 * state 5. It does nothing.
 * Same execution: the other produce_unit_fail_* hooks are empty too (all `bx lr`). */
void produce_unit_fail_readiness(void) {
}

/* Empty failure hook: called when the product cannot be added to the effect's
 * inventory category count; the caller sets the command state and aborts the build.
 * Same execution as the other empty produce-unit failure hooks
 * (produce_unit_fail_readiness, produce_unit_fail_capacity, produce_unit_fail_value): all just return. */
void produce_unit_fail_inventory(void) {
}

#pragma cplusplus on
/* Per-frame handler (vtable slot 09) for a produce-unit entity command: after the
 * shared command-frame checks, dispatch on the command STATE to refund a failed
 * build (6), attempt production (0), enqueue the resulting action (1), walk the
 * producer to a valid tile (2), or drop the finished target and pick a new one (3).
 * Same execution: the m11 / sim_entity_command_prune_entity_listeners / entity_command_all_listeners_flagged / entity_command_listeners_release_all
 * command-frame prologue is shared with the other entity-command slot_09 handlers
 * (e.g. sim_repair_structure_entity_command_slot_09); the state dispatch is specific. */
extern "C" void sim_produce_unit_entity_command_slot_09(void *cmd, s32 entity) {
    s32 sim_entity_command_prune_entity_listeners(void *, s32);
    s32 entity_command_all_listeners_flagged(void *, s32);
    s32 entity_command_listeners_release_all(void *);
    s32 sim_produce_unit_command_pick_target(void *);
    s32 sim_produce_unit_can_produce(void *);
    s32 sim_produce_unit_entity_command_execute(void *);
    M2C_UNK sim_produce_unit_command_move_to_tile(void *, s32);
    M2C_UNK sim_produce_unit_command_state_6(void *, s32);
    M2C_UNK array_s32_erase_at(s32, M2C_UNK);
    struct EntityCommandVtbl *obj = (struct EntityCommandVtbl *)cmd;
    s32 state;

    if (obj->m11(entity) != 0)
        return;
    sim_entity_command_prune_entity_listeners(cmd, entity);
    if (entity_command_all_listeners_flagged(cmd, entity) == 0)
        return;
    entity_command_listeners_release_all(cmd);
    state = M2C_FIELD(cmd, s32 *, PRODUCE_CMD_STATE);
    switch (state) {
    case PRODUCE_STATE_REFUND:
        sim_produce_unit_command_state_6(cmd, entity);
        return;
    case PRODUCE_STATE_EXECUTE:
        if (sim_produce_unit_can_produce(cmd) == 0)
            return;
        if (sim_produce_unit_entity_command_execute(cmd) != 0)
            M2C_FIELD(cmd, s32 *, PRODUCE_CMD_STATE) = PRODUCE_STATE_ENQUEUE;
        return;
    case PRODUCE_STATE_ENQUEUE:
        sim_produce_unit_command_enqueue_action(cmd);
        return;
    case PRODUCE_STATE_MOVE_TILE:
        sim_produce_unit_command_move_to_tile(cmd, entity);
        return;
    case PRODUCE_STATE_NEXT_TARGET:
        array_s32_erase_at(entity + SIM_UNIT_PTR_ARRAY, 0);
        M2C_FIELD(cmd, s32 *, PRODUCE_CMD_TARGET) = 0;
        if (sim_produce_unit_command_pick_target(cmd) != 0)
            M2C_FIELD(cmd, s32 *, PRODUCE_CMD_STATE) = PRODUCE_STATE_EXECUTE;
        return;
    default:
        return;
    }
}

#pragma cplusplus on
extern "C" s32 sim_produce_unit_entity_command_slot_10(void *cmd, s32 entity) {
    s32 entity_command_all_listeners_accept(void *, s32);
    struct EntityCommandVtbl *obj = (struct EntityCommandVtbl *)cmd;
    /* Vtable slot 10: release query for the produce-unit command. Promote a state
     * below NO_TARGET to REFUND cleanup, then release only when every listener accepts
     * the entity and the command's virtual m11 predicate accepts it.
     * NOTE (same execution): sim_construct_structure_entity_command_slot_10,
     * sim_repair_structure_entity_command_slot_10, sim_research_upgrade_entity_command_slot_10
     * and the other *_slot_10 release queries share this listener-accept / virtual
     * dispatch skeleton with different state offsets and thresholds; no byte-identical twin. */
    if (M2C_FIELD(cmd, s32 *, PRODUCE_CMD_STATE) < PRODUCE_STATE_NO_TARGET)
        M2C_FIELD(cmd, s32 *, PRODUCE_CMD_STATE) = PRODUCE_STATE_REFUND;
    if (entity_command_all_listeners_accept(cmd, entity) != 0) {
        if (obj->m11(entity) != 0)
            return 1;
    }
    return 0;
}
#pragma cplusplus off
/* Vtable slot 11 for the produce-unit entity command: return 1 only when every
 * listener's flag predicate passes and the command's state is NO_TARGET (4) or
 * DONE (5). Same execution as the other *_entity_command_slot_11 state queries
 * (sim_ungarrison_entity_command_slot_11, sim_repair_structure_entity_command_slot_11,
 * sim_research_upgrade_entity_command_slot_11), which test different terminal states. */
s32 sim_produce_unit_entity_command_slot_11(void *self) {
    s32 entity_command_all_listeners_flagged();
    s32 state;
    s32 stateValid;
    s32 ready;

    ready = 0;
    if (entity_command_all_listeners_flagged() != 0) {
        state = M2C_FIELD(self, s32 *, PRODUCE_CMD_STATE);
        stateValid = 1;
        if ((state != PRODUCE_STATE_NO_TARGET) && (state != PRODUCE_STATE_DONE)) {
            stateValid = 0;
        }
        if (stateValid != 0) {
            ready = 1;
        }
    }
    return ready;
}

/* Vtable slot 05 of the produce-unit entity command: an intentionally empty
 * no-op hook, left as a bare `bx lr` body because this command only overrides
 * the virtuals it needs.
 * SAME EXECUTION (byte-identical): every other empty parameterless entity-command
 * slot_05 no-op -- sim_patrol_entity_command_slot_05,
 * sim_combat_hold_position_entity_command_slot_05,
 * sim_combat_stand_ground_entity_command_slot_05 and the idle/die/stop/
 * construct/garrison slot_05 handlers. */
void sim_produce_unit_entity_command_slot_05(void) {
}

void sim_produce_unit_entity_command_slot_00(void *command, s32 eventId, void *event) {
    /* Progress-event handler (vtable slot 00): ignore every event but PROGRESS (2).
     * Stage 2 means the producer still has to move to a build tile, so enter MOVE_TILE
     * and advance the stage to 3; any other stage is refused with stage 4 and REFUND.
     * NOTE (same execution): no byte-identical twin; the other *_entity_command_slot_00
     * handlers dispatch a different set of phase/action events. */
    if (eventId != PRODUCE_EVT_PROGRESS) {
        return;
    }
    if (M2C_FIELD(event, s32 *, PRODUCE_EVENT_STAGE) == PRODUCE_STAGE_MOVE_TILE) {
        M2C_FIELD(command, s32 *, PRODUCE_CMD_STATE) = PRODUCE_STATE_MOVE_TILE;
        M2C_FIELD(event, s32 *, PRODUCE_EVENT_STAGE) = PRODUCE_STAGE_ACCEPT;
        return;
    }
    M2C_FIELD(event, s32 *, PRODUCE_EVENT_STAGE) = PRODUCE_STAGE_REFUSE;
    M2C_FIELD(command, s32 *, PRODUCE_CMD_STATE) = PRODUCE_STATE_REFUND;
}
