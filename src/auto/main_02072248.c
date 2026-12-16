/* 21 functions from 0x02072248 to 0x020730A0 (main), found by ds-decomp. */
/* Simulated entity commands: produce-unit and repair-structure state machines,
 * their save/load and vtable slots, and the positioned-command constructors. */
#include "common.h"
#include "entity_command_vtbl.h"
#include "event_listener.h"

void sim_produce_unit_command_move_to_tile(void *cmd, void *entity)
{
    /* State 2 of the produce-unit command: re-check capacity, clamp a build
     * position to the floor, move the producer onto a valid tile beside it,
     * queue the production action and advance the command to state 3. The
     * capacity/kind checks mirror state 6's handler sim_produce_unit_command_state_6. */
    void *get_other_team_state(void *);
    s32 inventory_remove_category_count(void *, s32);
    u32 inventory_count_free_in_category(void *, s32);
    s32 inventory_release_stack_space(void *, s32);
    s32 inventory_release_slots(void *, s32);
    s32 inventory_free_stack_space(void *);
    s32 inventory_free_slots(void *);
    void produce_unit_fail_inventory(void *);
    void produce_unit_fail_capacity(void *);
    void *get_unit_board_pos(void *, s32);
    void copy_byte_board_pos(void *, void *);
    void *catalog_get_part_offset(void *);
    u32 floor_get_width(void *);
    u32 floor_get_height(void *);
    void *get_current_ref(void);
    void sim_unit_move_to_valid_tile(void *, void *, void *, void *, s32, void *, s32, s32);
    s32 get_selected_unit(void *);
    void *sim_team_get_id(void *);
    void *bump_unit_action_counters(void *, s32);
    void *get_hud_context(void);
    void Hud_SetIconByType(void *, Vec2b, s32);
    void *rng_get_context(void);
    void *produced_unit_sim_event_create(void *, void *);
    s32 AddText(s32, s32);
    void init_byte_board_pos(void *, s32, s32);
    s32 sim_entity_command_create_for_unit_category(void *, void *);
    void sim_entity_set_queued_action(void *, s32, void *, s32);
    extern void *g_current_floor;
    extern void *g_dummy_action_desc;
    u8 targetPos[8], destPos[8], zeroPos[8];
    Vec2b unitCoord, foundTile;
    void *unit, *gameState, *ptr;
    u32 floorWidth, floorHeight;
    u8 productType, targetKind;
    s32 seq;
    unit = get_other_team_state((u8 *)entity + 228);
    if (!unit) {
        *(s32 *)((u8 *)cmd + PRODUCE_CMD_STATE) = 6;
        return;
    }
    ptr = *(void **)((u8 *)cmd + PRODUCE_CMD_TARGET);
    if (!ptr) {
        *(s32 *)((u8 *)cmd + PRODUCE_CMD_STATE) = 6;
        return;
    }
    productType = *(u8 *)(*(u8 **)((u8 *)ptr + 4) + 9);
    if (*(u8 *)((u8 *)cmd + PRODUCE_CMD_FLAG_CAP)) {
        if (!inventory_remove_category_count(unit, productType)) {
            *(s32 *)((u8 *)cmd + PRODUCE_CMD_STATE) = 6;
            return;
        }
    }
    *(u8 *)((u8 *)cmd + PRODUCE_CMD_FLAG_CAP) = 0;
    if (inventory_count_free_in_category(unit, productType) < 1) {
        produce_unit_fail_inventory(cmd);
        *(s32 *)((u8 *)cmd + PRODUCE_CMD_STATE) = 6;
        return;
    }
    targetKind = *(u8 *)(*(u8 **)((u8 *)*(void **)((u8 *)cmd + PRODUCE_CMD_TARGET) + 8) + 92);
    if (targetKind == 6)
        goto special;
    if (targetKind == 5) {
    special:
        if (*(u8 *)((u8 *)cmd + PRODUCE_CMD_FLAG_KIND)) {
            if (!inventory_release_stack_space(unit, 1)) {
                *(s32 *)((u8 *)cmd + PRODUCE_CMD_STATE) = 6;
                return;
            }
        }
        *(u8 *)((u8 *)cmd + PRODUCE_CMD_FLAG_KIND) = 0;
        if (inventory_free_stack_space(unit) < 1) {
            produce_unit_fail_capacity(cmd);
            *(s32 *)((u8 *)cmd + PRODUCE_CMD_STATE) = 6;
            return;
        }
    } else if (targetKind != 0) {
        if (*(u8 *)((u8 *)cmd + PRODUCE_CMD_FLAG_KIND)) {
            if (!inventory_release_slots(unit, 1)) {
                *(s32 *)((u8 *)cmd + PRODUCE_CMD_STATE) = 6;
                return;
            }
        }
        *(u8 *)((u8 *)cmd + PRODUCE_CMD_FLAG_KIND) = 0;
        if (inventory_free_slots(unit) < 1) {
            produce_unit_fail_capacity(cmd);
            *(s32 *)((u8 *)cmd + PRODUCE_CMD_STATE) = 6;
            return;
        }
    }
    copy_byte_board_pos(targetPos, get_unit_board_pos(entity, 0));
    targetPos[4] += ((u32)((u8 *)catalog_get_part_offset(*(void **)((u8 *)entity + 224)))[4]) >> 1;
    targetPos[5] += ((u8 *)catalog_get_part_offset(*(void **)((u8 *)entity + 224)))[5];
    floorWidth = floor_get_width(g_current_floor);
    floorHeight = floor_get_height(g_current_floor);
    if (targetPos[4] >= floorWidth) {
        u8 maxCoord = floorWidth - 1;
        targetPos[4] = targetPos[4] < maxCoord ? targetPos[4] : maxCoord;
    }
    if (targetPos[5] >= floorHeight) {
        u8 maxCoord = floorHeight - 1;
        targetPos[5] = targetPos[5] < maxCoord ? targetPos[5] : maxCoord;
    }
    ptr = get_current_ref();
    sim_unit_move_to_valid_tile(&foundTile, *(void **)((u8 *)cmd + PRODUCE_CMD_TARGET), (u8 *)entity + 228, targetPos, 0, ptr, 0, 0);
    unitCoord = foundTile;
    unit = (void *)get_selected_unit(&unitCoord);
    if (!unit)
        goto fail;
    bump_unit_action_counters(sim_team_get_id(get_other_team_state((u8 *)unit + 228)), *(u8 *)(*(u8 **)((u8 *)*(void **)((u8 *)unit + 352) + 8) + 92));
    ptr = get_hud_context();
    Hud_SetIconByType(ptr, unitCoord, 0);
    gameState = rng_get_context();
    AddText((s32)((u8 *)gameState + 48), (s32)produced_unit_sim_event_create((u8 *)cmd + 28, &unitCoord));
    copy_byte_board_pos(destPos, (u8 *)entity + 424);
    init_byte_board_pos(zeroPos, 0, 0);
    ptr = zeroPos;
    if (destPos[4] != zeroPos[4] || destPos[5] != ((u8 *)ptr)[5]) {
        seq = sim_entity_command_create_for_unit_category(unit, destPos);
        if (!seq) {
            *(s32 *)((u8 *)cmd + PRODUCE_CMD_STATE) = 3;
            return;
        }
        sim_entity_set_queued_action(unit, seq, &g_dummy_action_desc, 670);
    }
    *(s32 *)((u8 *)cmd + PRODUCE_CMD_STATE) = 3;
    return;
fail:
    *(s32 *)((u8 *)cmd + PRODUCE_CMD_STATE) = 6;
}

/* State 6 of the produce-unit entity command: refresh the production direction
 * effect from input/the target, re-run the deferred capacity and kind checks,
 * then queue a follow-up effect on every unit currently selected on the target
 * and advance the command to state 5. */
void sim_produce_unit_command_state_6(void *cmd, void *entity) {
    void *get_other_team_state(void *);
    void *getInputFlags(void);
    void sim_dir_effect_add_value(void *, s32);
    s32 inventory_remove_category_count(void *, s32);
    s32 inventory_release_stack_space(void *, s32);
    s32 inventory_release_slots(void *, s32);
    s32 get_selected_unit(void *);
    void *sim_entity_get_garrisoned_unit(void *, s32);
    void array_s32_erase_at(void *, s32);
    void entity_ref_list_copy_ctor(void *, void *);
    s32 sim_stop_entity_command_create(void);
    void sim_entity_set_queued_action(void *, s32, void *, s32);
    void array_entity_ref_slot_00(void *);
    extern void *g_dummy_action_desc;
    Vec2b tileCoord;
    u8 unitRefs[26];
    void *dirEffect, *selectedUnit, *childUnit;
    s32 index, step;
    u8 targetKind;

    dirEffect = get_other_team_state((u8 *)entity + 228);
    if (dirEffect != NULL) {
        if (*(u8 *)((u8 *)getInputFlags() + 19) != 0)
            step = 1;
        else
            step = *(u16 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)cmd + PRODUCE_CMD_TARGET) + 8) + 94);
        sim_dir_effect_add_value(dirEffect, step);
    }
    if (*(u8 *)((u8 *)cmd + PRODUCE_CMD_FLAG_CAP) != 0) {
        void *targetRef = *(void **)((u8 *)cmd + PRODUCE_CMD_TARGET);
        u8 productType = *(u8 *)((u8 *)*(void **)((u8 *)targetRef + 4) + 9);
        if (dirEffect != NULL)
            inventory_remove_category_count(dirEffect, productType);
        *(u8 *)((u8 *)cmd + PRODUCE_CMD_FLAG_CAP) = 0;
    }
    if (*(u8 *)((u8 *)cmd + PRODUCE_CMD_FLAG_KIND) != 0) {
        targetKind = *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)cmd + PRODUCE_CMD_TARGET) + 8) + 92);
        if (targetKind == 6) {
            goto tag;
        } else if (targetKind == 5) {
        tag:
            if (dirEffect != NULL)
                inventory_release_stack_space(dirEffect, 1);
            *(u8 *)((u8 *)cmd + PRODUCE_CMD_FLAG_KIND) = 0;
        } else if (targetKind != 0) {
            if (dirEffect != NULL)
                inventory_release_slots(dirEffect, 1);
            *(u8 *)((u8 *)cmd + PRODUCE_CMD_FLAG_KIND) = 0;
        }
    }
    selectedUnit = get_selected_unit((u8 *)cmd + 28);
    if (selectedUnit != NULL) {
        if (*(s32 *)((u8 *)selectedUnit + 516) > 0 && *(void **)((u8 *)cmd + PRODUCE_CMD_TARGET) == sim_entity_get_garrisoned_unit(selectedUnit, 0))
            array_s32_erase_at((u8 *)selectedUnit + 508, 0);
        entity_ref_list_copy_ctor(&unitRefs[2], (u8 *)selectedUnit + 436);
        index = 0;
        if (*(s32 *)&unitRefs[10] > 0) {
            do {
                u8 *refs = *(u8 **)&unitRefs[6];
                tileCoord = ((Vec2b *)refs)[index];
                childUnit = get_selected_unit(&tileCoord);
                if (childUnit != NULL)
                    sim_entity_set_queued_action(childUnit, sim_stop_entity_command_create(), &g_dummy_action_desc, 767);
                index++;
            } while (index < *(s32 *)&unitRefs[10]);
        }
        *(u8 *)((u8 *)selectedUnit + 559) = 0;
        array_entity_ref_slot_00(&unitRefs[2]);
    }
    *(s32 *)((u8 *)cmd + PRODUCE_CMD_STATE) = 5;
}

/* SaveState for the produce-unit entity command: serialize the state, unit-ref
 * tile, optional target reference and the two re-check flags into the save
 * bitstream in fail-fast order, then call the no-op finish hook.
 * NOTE (same execution): the slot-13 LoadState reader reads this same layout
 * through the bitstream_read_* twins, and the other *_entity_command SaveState
 * handlers run the identical fail-fast chain with their own field layouts;
 * none is a byte twin. */
void sim_produce_unit_entity_command_save_state(void *self) {
    s32 bitstream_write_u8_alt(void *);
    s32 bitstream_write_optional_ref(s32);
    s8 stateByte;

    stateByte = (s8)M2C_FIELD(self, s32 *, PRODUCE_CMD_STATE);
    if (bitstream_write_u8(&stateByte) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(self + PRODUCE_CMD_UNIT_REF) != 0) {
        return;
    }
    if (bitstream_write_optional_ref(M2C_FIELD(self, s32 *, PRODUCE_CMD_TARGET)) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(self + PRODUCE_CMD_FLAG_CAP) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(self + PRODUCE_CMD_FLAG_KIND) != 0) {
        return;
    }
    entity_command_save_finish(self);
}

void sim_produce_unit_entity_command_load_state(void *cmd) {
    s32 bitstream_read_u8_alt(void *);
    s32 bitstream_read_optional_ref(void *);
    u8 stateByte;

    /* LoadState counterpart of sim_produce_unit_entity_command_save_state: read
     * the command state byte, unit-ref tile pair, optional target reference and
     * the two re-check flags back from the save bitstream. A nonzero read aborts
     * immediately; otherwise finish through the shared no-op hook. SAME EXECUTION
     * (with different field layouts): the sibling entity-command slot-13 loaders
     * sim_research_upgrade_entity_command_load_state,
     * sim_assist_structure_entity_command_load_state,
     * sim_repair_structure_entity_command_slot_13,
     * sim_move_engineer_entity_command_slot_13 and
     * sim_garrison_entity_command_slot_13 use this same fail-fast read chain. */
    if (bitstream_read_u8(&stateByte) != 0) {
        return;
    }
    M2C_FIELD(cmd, s32 *, PRODUCE_CMD_STATE) = (s32)stateByte;
    if (bitstream_read_byte_pair(cmd + PRODUCE_CMD_UNIT_REF) != 0) {
        return;
    }
    if (bitstream_read_optional_ref(cmd + PRODUCE_CMD_TARGET) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(cmd + PRODUCE_CMD_FLAG_CAP) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(cmd + PRODUCE_CMD_FLAG_KIND) != 0) {
        return;
    }
    entity_command_load_finish(cmd);
}

/* Vtable slot 07 (deleting destructor) of the produce-unit entity command: release
 * the base command (restore its vtable, drop every listener, unlink it from the scan
 * manager and destroy its listener list), then free the command allocation and
 * return the handle. SAME EXECUTION: byte-for-byte identical to
 * sim_harvest_engineer_entity_command_slot_07, sim_garrison_entity_command_slot_07
 * and sim_repair_structure_entity_command_slot_07, which all run the same
 * entity_command_base_release + effect_free sequence; slot_06 omits the free. */
s32 sim_produce_unit_entity_command_slot_07(s32 command) {
    M2C_UNK effect_free(s32);
    entity_command_base_release();
    effect_free(command);
    return command;
}

s32 sim_produce_unit_entity_command_slot_06(s32 command) {
    M2C_UNK entity_command_base_release();

    /* Non-deleting destructor (vtable slot 06) of the produce-unit entity command:
     * run the shared entity-command base teardown (restore the base vtable, drop every
     * listener, unlink from the sim scan manager and destroy the listener list) and
     * hand back the command handle without freeing its allocation. SAME EXECUTION:
     * byte-identical to sim_garrison_entity_command_slot_06,
     * sim_harvest_engineer_entity_command_slot_06 and
     * sim_assist_structure_entity_command_slot_06; the slot_07 siblings add the
     * effect_free call before returning. */
    entity_command_base_release();
    return command;
}

void *sim_repair_structure_entity_command_create(void *cmd, void *structureRef) {
    M2C_UNK entity_command_base_init(void *, M2C_UNK);
    extern M2C_UNK g_repair_structure_entity_command_vtable;
    Vec2b *src;

    /* Construct a repair-structure entity command: install the base and command vtables,
     * seed the state as done, copy the caller's selected-structure board ref and clear
     * the attempt counter. NOTE (same execution): no byte-identical twin; this
     * base-init/vtable/ref-copy skeleton is shared with
     * sim_assist_structure_entity_command_create and the other small command
     * constructors, which differ in command kind, vtable and trailing fields. */
    entity_command_base_init(cmd, REPAIR_CMD_KIND);
    M2C_FIELD(cmd, M2C_UNK **, REPAIR_CMD_VTABLE) = &g_repair_structure_entity_command_vtable;
    M2C_FIELD(cmd, s32 *, REPAIR_CMD_STATE) = REPAIR_ST_DONE;
    src = (Vec2b *)structureRef;
    *(Vec2b *)((u8 *)cmd + REPAIR_CMD_STRUCTURE) = *src;
    M2C_FIELD(cmd, s8 *, REPAIR_CMD_ATTEMPTS) = 0;
    return cmd;
}

/* Repair-structure entity command vtable slot 05: an intentional no-op hook. The
 * command overrides only the hooks it needs and leaves this entry with a bare
 * `bx lr` body.
 * SAME EXECUTION (byte-identical): sim_construct_structure_entity_command_slot_05,
 * sim_construct_multiple_entity_command_slot_05 and
 * sim_idle_production_structure_entity_command_slot_05 are the same empty
 * parameterless no-op. */
void sim_repair_structure_entity_command_slot_05(void) {
}

/* Validate a selected unit's repair of the commanded structure: check the entity's
 * info gate and the structure's unit category, require the selected unit to be a
 * build-capable kind, then accept only while its current value is below the
 * structure's maximum (otherwise report "already full").  On success queue the
 * repair message.  NOTE (same execution): the info-record/category validation prefix
 * matches sim_assist_structure_entity_command_slot_08, and the
 * GetTextBuffer/create_action_event/AddText tail is shared with the other slot-08 handlers. */
void sim_repair_structure_entity_command_slot_08(void *cmd, void *entity) {
    s32 get_selected_unit(void *);
    s32 GetTextBuffer(void);
    s32 create_action_event(One, s32);
    s32 AddText(s32, s32);
    u8 *info;
    void *unit;
    s32 can_build;
    s32 text_buffer;
    s32 text_id;
    One team_ref;
    u32 current_value;
    u32 max_value;
    *(u8 *)((u8 *)cmd + REPAIR_CMD_ATTEMPTS) = 0;
    if (*(u8 *)(*(u32 *)(*(u32 *)((u8 *)entity + SIM_ENT_INFO_PTR) + SIM_ENT_INFO_GATE_PTR) + SIM_ENT_INFO_GATE_BYTE) != 0) {
        *(s32 *)((u8 *)cmd + REPAIR_CMD_STATE) = SIM_REPAIR_RESULT_FAIL;
        return;
    }
    info = (u8 *)*(u32 *)(*(u32 *)((u8 *)entity + SIM_ENT_UNIT_INFO) + SIM_ENT_UNIT_INFO_DETAIL);
    if (info[SIM_ENT_UNIT_CATEGORY] != 1 && info[SIM_ENT_UNIT_CATEGORY] != 0) {
        *(s32 *)((u8 *)cmd + REPAIR_CMD_STATE) = SIM_REPAIR_RESULT_FAIL;
        return;
    }
    unit = (void *)get_selected_unit((u8 *)cmd + REPAIR_CMD_STRUCTURE);
    if (!unit) {
        *(s32 *)((u8 *)cmd + REPAIR_CMD_STATE) = SIM_REPAIR_RESULT_FAIL;
        return;
    }
    info = (u8 *)*(u32 *)(*(u32 *)((u8 *)unit + SIM_ENT_UNIT_INFO) + SIM_ENT_UNIT_INFO_DETAIL);
    switch (info[SIM_ENT_UNIT_CATEGORY]) {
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
        can_build = 1;
        break;
    default:
        can_build = 0;
        break;
    }
    if (!can_build) {
        *(s32 *)((u8 *)cmd + REPAIR_CMD_STATE) = SIM_REPAIR_RESULT_FAIL;
        return;
    }
    current_value = *(u16 *)((u8 *)unit + SIM_ENT_CUR_VALUE);
    max_value = *(u16 *)(info + SIM_ENT_MAX_VALUE);
    if (current_value >= max_value) {
        *(s32 *)((u8 *)cmd + REPAIR_CMD_STATE) = SIM_REPAIR_RESULT_FULL;
        return;
    }
    if (current_value < max_value)
        *(s32 *)((u8 *)cmd + REPAIR_CMD_STATE) = SIM_REPAIR_RESULT_OK;
    text_buffer = GetTextBuffer();
    team_ref = *(One *)((u8 *)entity + SIM_ENT_MSG_CURSOR);
    text_id = create_action_event(team_ref, 28);
    AddText(text_buffer, text_id);
}

#pragma cplusplus on
/* Advances one tick of a repair-structure entity command. Validates the target through
 * the command vtable and the setup helpers, then runs the state machine at
 * REPAIR_CMD_STATE: the first two states pick a placement tile next to the selected
 * structure and queue the repair action, later states wait for that action and
 * finish; failures abort with state 6. States 0/1 share the same find-and-place
 * execution with different attempt limits, as do the check-and-advance pairs 2 and 4.
 * This is the same execution pattern as the other sim_repair_structure_entity_command_slot_XX
 * handlers and their sim_assist_/sim_produce_ counterparts in this file. */
extern "C" void sim_repair_structure_entity_command_slot_09(void *cmdArg, void *entityArg) {
    void sim_entity_command_prune_entity_listeners(void *, void *);
    s32 entity_command_all_listeners_flagged(void *, void *);
    void entity_command_listeners_release_all(void *);
    void *get_entity_at_queried_pos(void *);
    void vector2u8_init(void *);
    void *catalog_get_part_offset(void *);
    void copy_byte_board_pos(void *, void *);
    void *get_unit_board_pos(void *, s32);
    s32 find_best_placement_tile(void *, void *, void *, void *, s32);
    void *sim_create_astar_move_action(void *, s32, void *);
    void sim_enqueue_action(void *, void *);
    s32 sim_repair_structure_can_repair(void *, void *);
    void *sim_create_repair_structure_action(void *, s32, void *);
    s32 sim_repair_command_repair_action_done(void *, void *);

    void *cmd = cmdArg;
    void *entity = entityArg;
    void *structure;
    u8 *entityPos;
    u8 targetPos[8], dirPos[8], targetPos2[8], dirPos2[8];

    if (((struct EntityCommandVtbl *)cmd)->m11((s32)entity) != 0) {
        return;
    }
    sim_entity_command_prune_entity_listeners(cmd, entity);
    if (entity_command_all_listeners_flagged(cmd, entity) == 0) {
        return;
    }
    entity_command_listeners_release_all(cmd);
    if (*(volatile s32 *)((u8 *)cmd + REPAIR_CMD_STATE) == 7) {
        *(s32 *)((u8 *)cmd + REPAIR_CMD_STATE) = 6;
        return;
    }

    switch (*(s32 *)((u8 *)cmd + REPAIR_CMD_STATE)) {
    case 0:
        structure = get_entity_at_queried_pos((u8 *)cmd + REPAIR_CMD_STRUCTURE);
        if (structure == NULL) {
            *(s32 *)((u8 *)cmd + REPAIR_CMD_STATE) = 6;
            return;
        }
        vector2u8_init(targetPos);
        copy_byte_board_pos(dirPos, catalog_get_part_offset(*(void **)((u8 *)structure + 224)));
        *(u8 *)((u8 *)cmd + REPAIR_CMD_ATTEMPTS) += 1;
        if (*(u8 *)((u8 *)cmd + REPAIR_CMD_ATTEMPTS) > 1) {
            *(u8 *)((u8 *)cmd + REPAIR_CMD_ATTEMPTS) = 0;
            *(s32 *)((u8 *)cmd + REPAIR_CMD_STATE) = 1;
            return;
        }
        if (find_best_placement_tile(targetPos, entity, dirPos, get_unit_board_pos(structure, 0), 0) == 0) {
            goto fail_case0;
        }
        entityPos = (u8 *)get_unit_board_pos(entity, 0);
        if (targetPos[4] == entityPos[4] && targetPos[5] == entityPos[5]) {
            *(s32 *)((u8 *)cmd + REPAIR_CMD_STATE) = 1;
            return;
        }
        sim_enqueue_action(cmd, sim_create_astar_move_action(cmd, 0, targetPos));
        return;
    fail_case0:
        *(s32 *)((u8 *)cmd + REPAIR_CMD_STATE) = 6;
        return;

    case 1:
        structure = get_entity_at_queried_pos((u8 *)cmd + REPAIR_CMD_STRUCTURE);
        if (structure == NULL) {
            *(s32 *)((u8 *)cmd + REPAIR_CMD_STATE) = 6;
            return;
        }
        vector2u8_init(targetPos2);
        copy_byte_board_pos(dirPos2, catalog_get_part_offset(*(void **)((u8 *)structure + 224)));
        *(u8 *)((u8 *)cmd + REPAIR_CMD_ATTEMPTS) += 1;
        if (*(u8 *)((u8 *)cmd + REPAIR_CMD_ATTEMPTS) > 4) {
            *(s32 *)((u8 *)cmd + REPAIR_CMD_STATE) = 6;
            return;
        }
        if (find_best_placement_tile(targetPos2, entity, dirPos2, get_unit_board_pos(structure, 0), 1) == 0) {
            goto fail_case1;
        }
        entityPos = (u8 *)get_unit_board_pos(entity, 0);
        if (targetPos2[4] == entityPos[4] && targetPos2[5] == entityPos[5]) {
            *(s32 *)((u8 *)cmd + REPAIR_CMD_STATE) = 2;
            return;
        }
        sim_enqueue_action(cmd, sim_create_astar_move_action(cmd, 1, targetPos2));
        return;
    fail_case1:
        *(s32 *)((u8 *)cmd + REPAIR_CMD_STATE) = 6;
        return;

    case 2:
        if (sim_repair_structure_can_repair(cmd, entity) != 0) {
            *(volatile s32 *)((u8 *)cmd + REPAIR_CMD_STATE) = 3;
        } else {
            *(s32 *)((u8 *)cmd + REPAIR_CMD_STATE) = 6;
        }
        return;

    case 3:
        sim_enqueue_action(cmd, sim_create_repair_structure_action(cmd, 2, (u8 *)cmd + REPAIR_CMD_STRUCTURE));
        return;

    case 4:
        if (sim_repair_command_repair_action_done(cmd, entity) != 0) {
            *(volatile s32 *)((u8 *)cmd + REPAIR_CMD_STATE) = 5;
        } else {
            *(volatile s32 *)((u8 *)cmd + REPAIR_CMD_STATE) = 6;
        }
        return;

    case 5:
    case 6:
    case 7:
    default:
        return;
    }
}
#pragma cplusplus off

#pragma cplusplus on
extern "C" s32 sim_repair_structure_entity_command_slot_10(void *cmd, s32 event) {
    /* Release query for the repair-structure command: cancel an unfinished repair
     * (any state before DONE becomes CANCEL), then release only when every listener
     * still accepts the entity and the command's slot-11 predicate accepts it.
     * SAME EXECUTION: the other sim_*_entity_command_slot_10 release queries
     * (assist-structure, research-upgrade, produce-unit, patrol, garrison) run this
     * same listener/predicate check with different state thresholds. */
    s32 entity_command_all_listeners_accept(void *, s32);
    struct EntityCommandVtbl *obj = (struct EntityCommandVtbl *)cmd;
    if (((s32 *)cmd)[6] < REPAIR_ST_DONE)
        ((s32 *)cmd)[6] = REPAIR_ST_CANCEL;
    if (entity_command_all_listeners_accept(cmd, event) != 0) {
        if (obj->m11(event) != 0)
            return 1;
    }
    return 0;
}
#pragma cplusplus off

s32 sim_repair_structure_entity_command_slot_11(void *self) {
    s32 entity_command_all_listeners_flagged();
    s32 state;
    s32 stateValid;
    s32 ready;

    /* Vtable slot 11: "can this command be dropped?" Returns nonzero only when every
     * listener has flagged the entity for removal and the repair state is done (5)
     * or aborted (6). SAME EXECUTION as the other sim_*_entity_command_slot_11 release
     * queries, which test each command's own finished-state pair. */
    ready = 0;
    if (entity_command_all_listeners_flagged() != 0) {
        state = M2C_FIELD(self, s32 *, REPAIR_CMD_STATE);
        stateValid = 1;
        if ((state != REPAIR_ST_DONE) && (state != REPAIR_ST_ABORT)) {
            stateValid = 0;
        }
        if (stateValid != 0) {
            ready = 1;
        }
    }
    return ready;
}

/* Command-event handler (vtable slot 00) for the repair-structure entity command.
 * Event 10 is ignored. Event 11 reports a placement phase (+16) and its step
 * result (+44): step 2 clears the attempt counter and advances to the next
 * placement state. Event 12 classifies the reported action kind with
 * get_action_kind_family (byte-identical to get_action_type/classify_action_kind) to
 * enter the repair-wait state, retry placement or abort with state 6.
 * NOTE (same execution): sim_garrison_entity_command_slot_00 has the same
 * event-dispatch shape (ignore / phase-step switch / action-family switch) with
 * different event ids and abort codes, and sim_assist_structure_entity_command_slot_00
 * shares the event-11 phase/step handling. */
void sim_repair_structure_entity_command_slot_00(void *cmd, s32 eventId, void *event) {
    s32 get_action_kind_family(void *);
    s32 step;        /* event +44: reported step/result of a phase */
    s32 family;      /* action-kind family (0/1/2) reported by the classifier */
    s32 state;       /* command state at +24 */
    s32 actionKind;  /* event +20: reported action kind */

    switch (eventId) {
    case SIM_REPAIR_EVT_IGNORE:
        return;
    case SIM_REPAIR_EVT_PHASE:
        switch (*(u8 *)((char *)event + REPAIR_EVT_PHASE)) {
        case 0:
            step = *(s32 *)((char *)event + REPAIR_EVT_STEP);
            switch (step) {
            case 1:
                break;
            case 2:
                *(s8 *)((char *)cmd + REPAIR_CMD_ATTEMPTS) = 0;
                *(s32 *)((char *)cmd + REPAIR_CMD_STATE) = REPAIR_ST_PLACE_FAR;
                break;
            case 3:
                break;
            default:
                *(s32 *)((char *)cmd + REPAIR_CMD_STATE) = SIM_REPAIR_RESULT_FAIL;
                break;
            }
            break;
        case 1:
            step = *(s32 *)((char *)event + REPAIR_EVT_STEP);
            switch (step) {
            case 1:
                break;
            case 2:
                *(s8 *)((char *)cmd + REPAIR_CMD_ATTEMPTS) = 0;
                *(s32 *)((char *)cmd + REPAIR_CMD_STATE) = REPAIR_ST_WAIT_MOVE;
                break;
            case 3:
                break;
            default:
                *(s32 *)((char *)cmd + REPAIR_CMD_STATE) = SIM_REPAIR_RESULT_FAIL;
                break;
            }
            break;
        }
        break;
    case SIM_REPAIR_EVT_ACTION:
        family = get_action_kind_family(event);
        switch (family) {
        case 0:
            *(s32 *)((char *)cmd + REPAIR_CMD_STATE) = REPAIR_ST_WAIT_REPAIR;
            break;
        case 1:
            state = *(s32 *)((char *)cmd + REPAIR_CMD_STATE);
            actionKind = *(s32 *)((char *)event + SIM_ACTION_KIND);
            if ((state != REPAIR_ST_CANCEL) || (actionKind != 6)) {
                if (actionKind == 3) {
                    *(s32 *)((char *)cmd + REPAIR_CMD_STATE) = REPAIR_ST_PLACE_NEAR;
                } else {
                    *(s32 *)((char *)cmd + REPAIR_CMD_STATE) = SIM_REPAIR_RESULT_FAIL;
                }
            }
            break;
        default:
            *(s32 *)((char *)cmd + REPAIR_CMD_STATE) = SIM_REPAIR_RESULT_FAIL;
            break;
        }
        break;
    }
}

/* Repair-structure command gate, run in state 2 once the unit has reached its
 * placement tile: it always lets the repair action start (state 2 -> 3).
 * SAME EXECUTION: byte-identical to sim_repair_command_repair_action_done, the matching gate after the
 * repair action, and to the other always-true command predicates; both
 * arguments are intentionally unused. */
s32 sim_repair_structure_can_repair(void *cmd, void *entity) {
    return 1;
}

/* State-4 predicate of the repair-structure command: reports whether the queued
 * repair action has finished, letting sim_repair_structure_entity_command_slot_09
 * advance to DONE. It always returns 1. NOTE (same execution):
 * func_02072ee4 (the state-2 "move finished" predicate) is byte-identical. */
s32 sim_repair_command_repair_action_done(void *cmd, void *entity) {
    return 1;
}

void sim_repair_structure_entity_command_slot_12(void *cmd) {
    s32 bitstream_write_byte_pair(void *);
    s32 bitstream_write_u8(s8 *);
    M2C_UNK entity_command_save_finish(void *);
    s8 stateByte;

    /* Slot 12 = SaveState for the repair-structure command: stage the s32 state as
       an s8 on the stack, then write state, selected structure reference and
       attempt count in fail-fast order (any nonzero writer result aborts) and call
       the shared no-op finish hook. SAME EXECUTION:
       sim_repair_structure_entity_command_slot_13 is the matching load side, and
       sim_retire_entity_command_slot_12, sim_move_engineer_entity_command_slot_12
       and sim_garrison_entity_command_slot_12 use this writer skeleton with their
       own field offsets. */
    stateByte = (s8)M2C_FIELD(cmd, s32 *, REPAIR_CMD_STATE);
    if (bitstream_write_u8(&stateByte) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(cmd + REPAIR_CMD_STRUCTURE) != 0) {
        return;
    }
    if (bitstream_write_u8(cmd + REPAIR_CMD_ATTEMPTS) != 0) {
        return;
    }
    entity_command_save_finish(cmd);
}

/* LoadState (slot 13) of the repair-structure entity command: read the command
 * state byte, the unit/tile reference pair at +28 and the flag byte at +30 back
 * from the save bitstream, aborting on the first read error, then finish through
 * the shared no-op hook. This is the read counterpart of slot_12's write routine.
 * SAME EXECUTION (with different field layouts): the sibling entity-command
 * slot-13 loaders sim_produce_unit_entity_command_load_state,
 * sim_research_upgrade_entity_command_load_state and
 * sim_retire_entity_command_slot_13 use this same fail-fast read chain. */
void sim_repair_structure_entity_command_slot_13(void *cmd) {
    s32 bitstream_read_byte_pair(s32);
    s32 bitstream_read_u8(u8 *);
    M2C_UNK entity_command_load_finish(void *);
    u8 state;

    if (bitstream_read_u8(&state) != 0) {
        return;
    }
    M2C_FIELD(cmd, s32 *, 24) = (s32)state;
    if (bitstream_read_byte_pair(cmd + 28) != 0) {
        return;
    }
    if (bitstream_read_u8(cmd + 30) != 0) {
        return;
    }
    entity_command_load_finish(cmd);
}

s32 sim_repair_structure_entity_command_slot_07(s32 command) {
    /* Deleting destructor (vtable slot 07) of the repair-structure entity command:
     * release the base command (restore its vtable, drop every listener, unlink it
     * from the scan manager and destroy its listener list), then free the command
     * allocation and return the handle. SAME EXECUTION: byte-identical to
     * sim_produce_unit_entity_command_slot_07, sim_harvest_engineer_entity_command_slot_07
     * and sim_garrison_entity_command_slot_07, which all run the same
     * entity_command_base_release + effect_free sequence; slot_06 omits the free. */
    M2C_UNK effect_free(s32);
    entity_command_base_release();
    effect_free(command);
    return command;
}

/* Vtable slot 06 (non-deleting destructor) of the repair-structure entity command:
 * release the base command (restore its vtable, drop every listener, unlink it from
 * the scan manager and destroy its listener list) without freeing the allocation,
 * and return the command pointer. SAME EXECUTION: byte-for-byte identical to
 * sim_garrison_entity_command_slot_06, sim_harvest_engineer_entity_command_slot_06,
 * sim_assist_structure_entity_command_slot_06 and the other sim_*_entity_command_slot_06
 * handlers; the slot_07 sibling sim_repair_structure_entity_command_slot_07 adds effect_free. */
s32 sim_repair_structure_entity_command_slot_06(s32 command) {
    M2C_UNK entity_command_base_release();
    entity_command_base_release();
    return command;
}

void *init_positioned_entity_command_with_target(void *cmd, void *boardPos, s32 targetRef, s8 targetCategory) {
    M2C_UNK entity_command_base_init(void *, M2C_UNK);
    extern M2C_UNK g_positioned_entity_command_vtable;
    Vec2b *src;

    /* Kind-23 positioned entity command: install the shared vtable, copy the board tile
     * and store the target ref/category; mode 0 means a target is present.
     * NOTE (same execution): the no-target sibling (init_positioned_entity_command_no_target) shares this base-init,
     * vtable install and +44/+48 zero stores, but uses mode 1 and clears +36/+40. */
    entity_command_base_init(cmd, POSITIONED_CMD_KIND);
    M2C_FIELD(cmd, M2C_UNK **, 0) = &g_positioned_entity_command_vtable;
    M2C_FIELD(cmd, s32 *, POSITIONED_CMD_SUB_KIND) = POSITIONED_CMD_SUB_KIND_VALUE;
    M2C_FIELD(cmd, s32 *, POSITIONED_CMD_MODE) = POSITIONED_CMD_MODE_WITH_TARGET;
    src = (Vec2b *)boardPos;
    *(Vec2b *)((u8 *)cmd + POSITIONED_CMD_BOARD_POS) = *src;
    M2C_FIELD(cmd, s32 *, POSITIONED_CMD_TARGET_REF) = targetRef;
    M2C_FIELD(cmd, s8 *, POSITIONED_CMD_TARGET_CATEGORY) = targetCategory;
    M2C_FIELD(cmd, s32 *, 44) = 0;
    M2C_FIELD(cmd, s8 *, 48) = 0;
    return cmd;
}

void *init_positioned_entity_command_no_target(void *cmd, void *boardPos) {
    M2C_UNK entity_command_base_init(void *, M2C_UNK);
    extern M2C_UNK g_positioned_entity_command_vtable;
    Vec2b *src;

    /* Kind-23 positioned entity command with no target: run the shared base-init,
     * install the vtable and copy the caller's board tile, then set mode 1 and clear
     * the target ref/category. NOTE (same execution): the sibling
     * init_positioned_entity_command_with_target shares this base-init, vtable install
     * and the +44/+48 zero stores; it only differs in +28 mode and the +36/+40 target
     * fields, so the two constructors are not byte-identical twins. */
    entity_command_base_init(cmd, POSITIONED_CMD_KIND);
    M2C_FIELD(cmd, M2C_UNK **, 0) = &g_positioned_entity_command_vtable;
    M2C_FIELD(cmd, s32 *, POSITIONED_CMD_SUB_KIND) = POSITIONED_CMD_SUB_KIND_VALUE;
    M2C_FIELD(cmd, s32 *, POSITIONED_CMD_MODE) = POSITIONED_CMD_MODE_NO_TARGET;
    src = (Vec2b *)boardPos;
    *(Vec2b *)((u8 *)cmd + POSITIONED_CMD_BOARD_POS) = *src;
    M2C_FIELD(cmd, s32 *, POSITIONED_CMD_TARGET_REF) = 0;
    M2C_FIELD(cmd, s8 *, POSITIONED_CMD_TARGET_CATEGORY) = 0;
    M2C_FIELD(cmd, s32 *, 44) = 0;
    M2C_FIELD(cmd, s8 *, 48) = 0;
    return cmd;
}
