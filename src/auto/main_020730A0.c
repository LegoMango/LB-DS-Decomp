/* 28 functions from 0x020730A0 to 0x02074004 (main), found by ds-decomp. */
/* AI task that finds an item/ability target and performs the use-item action, with its UI state hooks. */
#include "common.h"

#pragma cplusplus on
/* Item-use command view for its vtable slot 10 (accept/can-start) handler:
 * slot 11 (m11) is the running predicate, and the byte at +32 is the
 * reserved-target flag (ITEM_USE_TARGET_REF's first byte). */
struct ItemUseCommand {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual s32 m11(void *);
    u8 pad[28];
    u8 reservedTargetFlag;
};
extern "C" inline s32 item_use_command_m11(void *obj, void *arg) {
    return ((struct ItemUseCommand *)obj)->m11(arg);
}
#pragma cplusplus off

void item_use_on_started(void *);

extern u8 g_item_use_result_list_tag[4];
extern u32 g_item_use_scan_list_tag;
extern M2C_UNK g_item_use_command_vtable;
extern u32 g_item_use_value_scale;

/* Executes the use-item AI command: checks the selected target, resolves which
 * item to use (from the command or by searching the world), then applies its
 * effect and reports success or failure back to the command state machine.
 * Every failure exit runs the same cancel command plus status-2 sequence, so
 * a porter can treat those branches as one failure path.
 * NOTE (same execution): find_similar found no look-alike; the shared part is
 * only that cancel + status-2 failure exit. */
void item_use_execute(void *self, void *unit) {
    s32 get_selected_unit(s32);
    s32 upgrade_blueprint_ref_get_value(void *);
    s32 catalog_object_get_main_upgrade_ref(void *);
    s32 catalog_object_get_sub_upgrade_ref(void *);
    s32 gfx_list_init(void *, void *, void *, s32);
    s32 list_collect_by_category(void *, s32, void *, s32);
    void ptr_array_slot_00(void *);
    void *getInputFlags(void);
    s32 sim_dir_effect_spend_value(void *, s32);
    void item_use_start_action(void *);
    u32 resultBuf[9];
    register void *selfReg = self;
    register void *target;
    register void *value = unit;
    register void *world;
    register s32 typeId;
    register s32 foundFlag;
    register s32 i;
    s32 targetOk;
    s32 itemKind;
    target = (void *)get_selected_unit((s32)((u8 *)selfReg + 32));
    if (target) {
        switch (*(u8 *)(*(u8 **)(*(void **)((u8 *)target + 352) + 8) + 92)) {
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
            targetOk = 1;
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        default:
            targetOk = 0;
            break;
        }
        if (targetOk != 0)
            goto allowed;
    }
    item_use_cancel(selfReg);
    *(s32 *)((u8 *)selfReg + 24) = 2;
    return;
allowed:
    world = (void *)get_other_team_state((u8 *)value + 228);
    if (!world) {
        *(s32 *)((u8 *)selfReg + 24) = 2;
        return;
    }
    value = (void *)-1;
    switch (*(s32 *)((u8 *)selfReg + 28)) {
    case 0: {
        void *item = *(void **)((u8 *)selfReg + 36);
        if (!item) {
            item_use_cancel(selfReg);
            *(s32 *)((u8 *)selfReg + 24) = 2;
            return;
        }
        itemKind = *(u8 *)((u8 *)selfReg + 40);
        switch (itemKind) {
        case 1:
            *(s32 *)((u8 *)selfReg + 44) = catalog_object_get_main_upgrade_ref(item);
            break;
        case 2:
            *(s32 *)((u8 *)selfReg + 44) = catalog_object_get_sub_upgrade_ref(item);
            break;
        }
        item = *(void **)((u8 *)selfReg + 44);
        if (!item) {
            item_use_cancel(selfReg);
            *(s32 *)((u8 *)selfReg + 24) = 2;
            return;
        }
        value = (void *)upgrade_blueprint_ref_get_value(item);
        break;
    }
    case 1:
        switch (*(u8 *)(*(u8 **)(*(void **)((u8 *)target + 352) + 8) + 92)) {
        case 13:
            typeId = 14;
            break;
        case 14:
            typeId = 15;
            break;
        default:
            item_use_cancel(selfReg);
            *(s32 *)((u8 *)selfReg + 24) = 2;
            return;
        }
        break;
    }
    if (*(s32 *)((u8 *)selfReg + 28) == 1) {
        foundFlag = 0;
        gfx_list_init(resultBuf, g_item_use_result_list_tag, (void *)193, 1);
        for (i = foundFlag; i < *(s32 *)((u8 *)world + 116); i++) {
            if (((void **)*(void **)((u8 *)world + 112))[i]) {
                list_collect_by_category(((void **)*(void **)((u8 *)world + 112))[i], typeId, resultBuf, foundFlag);
                if (*(s32 *)((u8 *)resultBuf + 8) > 0) {
                    *(s32 *)((u8 *)selfReg + 36) = **(s32 **)((u8 *)resultBuf + 4);
                    foundFlag = 1;
                    break;
                }
            }
        }
        if (!foundFlag) {
            item_use_cancel(selfReg);
            *(s32 *)((u8 *)selfReg + 24) = 2;
            ptr_array_slot_00(resultBuf);
            return;
        }
        value = (void *)(s32) * (u16 *)(*(u8 **)(*(void **)((u8 *)selfReg + 36) + 8) + 94);
        ptr_array_slot_00(resultBuf);
    }
    if (*(u8 *)((u8 *)getInputFlags() + 19))
        value = (void *)1;
    if (sim_dir_effect_spend_value(world, (s32)value)) {
        *(u8 *)((u8 *)selfReg + 48) = 1;
        *(s32 *)((u8 *)selfReg + 24) = 0;
        item_use_start_action(selfReg);
        return;
    }
    item_use_abort(selfReg);
    *(s32 *)((u8 *)selfReg + 24) = 2;
}

/* Starts the item-use action animation.
 * The action type at ITEM_USE_ACTION selects which construct-progress action to
 * build ("use" sets the item kind, "research" spawns the research fx); the result
 * is enqueued on the command's action list and the started hook is then called.
 * NOTE (same execution): no byte-identical twin; other entity commands use the
 * same choose-builder / enqueue / started-hook skeleton with different builders. */
void item_use_start_action(void *self) {
    s32 sim_create_item_use_action(void *, s32, s32, void *, s32);
    s32 sim_create_research_action(void *, s32, void *, s32);
    void sim_enqueue_action(void *, s32);
    s32 action = M2C_FIELD(self, s32 *, ITEM_USE_ACTION);

    switch (action) {
    case ITEM_USE_ACTION_USE:
        sim_enqueue_action(self, sim_create_item_use_action(self, ITEM_USE_ACTION_USE, M2C_FIELD(self, s32 *, ITEM_USE_ITEM_ID), (u8 *)self + ITEM_USE_TARGET_REF, M2C_FIELD(self, u8 *, ITEM_USE_ITEM_KIND)));
        break;
    case ITEM_USE_ACTION_RESEARCH:
        sim_enqueue_action(self, sim_create_research_action(self, ITEM_USE_ACTION_RESEARCH, (u8 *)self + ITEM_USE_TARGET_REF, M2C_FIELD(self, s32 *, ITEM_USE_ITEM_ID)));
        break;
    }
    item_use_on_started(self);
}

/* Item-use abort hook: the abort/cleanup step is empty, so the task just
 * continues to its next state (callers set it after calling this).
 * Same execution as item_use_cancel (ItemUse_Cancel), another empty stub. */
s32 item_use_abort(void) {
}

/* Item-use cancel hook: cancelling the task is empty, so the caller is left to
 * set the command state itself.
 * Same execution as item_use_abort, another empty stub. */
s32 item_use_cancel(void) {
}

/* Item-use command's event handler: once the base handler accepts the event, prune the
 * entity listeners, check them, and while the action is pending (state 3) apply the item's
 * value (or 1 for a single-step input) to the other team's direction effect, clear the
 * applied flag and move the action to its finished state.
 * NOTE (same execution): no byte-identical twin; sim_ungarrison_entity_command_slot_09
 * runs the same prune / listener-check / release skeleton with a different state switch. */
void sim_research_upgrade_entity_command_slot_09(void *action, void *unit) {
    s32 sim_entity_command_prune_entity_listeners(void *, void *);
    s32 entity_command_all_listeners_flagged(void *, void *);
    void entity_command_listeners_release_all(void *);
    void item_use_on_finished();
    void sim_dir_effect_add_value(void *, u32);
    s32 get_other_team_state();
    void *getInputFlags(void);
    void *otherTeam;
    u16 itemValue;

    if (item_use_command_m11(action, unit) != 0) {
        item_use_on_finished(action);
        return;
    }
    sim_entity_command_prune_entity_listeners(action, unit);
    if (entity_command_all_listeners_flagged(action, unit) == 0) {
        return;
    }
    entity_command_listeners_release_all(action);
    if (M2C_FIELD(action, s32 *, ITEM_USE_STATE) != ITEM_USE_STATE_APPLY) {
        return;
    }
    otherTeam = (void *)get_other_team_state((u8 *)unit + SIM_ENT_TEAM_REF);
    if (otherTeam != 0 && M2C_FIELD(action, u8 *, ITEM_USE_APPLIED_FLAG) != 0) {
        itemValue = M2C_FIELD(M2C_FIELD(M2C_FIELD(action, void **, ITEM_USE_ITEM_ID), void **, SIM_ENT_UNIT_INFO_DETAIL), u16 *, ITEM_INFO_VALUE);
        if (M2C_FIELD(getInputFlags(), u8 *, INPUT_FLAG_SINGLE_BUILD_STEP) != 0) {
            itemValue = 1;
        }
        sim_dir_effect_add_value(otherTeam, itemValue);
        M2C_FIELD(action, u8 *, ITEM_USE_APPLIED_FLAG) = 0;
    }
    M2C_FIELD(action, s32 *, ITEM_USE_STATE) = ITEM_USE_STATE_FINISHED;
}

#pragma cplusplus on
/* Likely name: ItemUse_CanRun. Vtable slot 10, the release / can-run query for the
 * research-upgrade (item-use) command: promote an idle state (below
 * ITEM_USE_STATE_ACCEPTED) to ITEM_USE_STATE_APPLY, then return 1 only when all
 * listeners accept `event` and the command's m11 predicate accepts it.
 * SAME EXECUTION: the other sim_*_entity_command_slot_10 release queries (patrol,
 * repair_structure, produce_unit) run this identical skeleton with different state
 * thresholds and offsets; no byte-identical twin. */
extern "C" s32 sim_research_upgrade_entity_command_slot_10(void *self, M2C_UNK event) {
    s32 entity_command_all_listeners_accept(void *, M2C_UNK);
    struct ItemUseCommand *obj = (struct ItemUseCommand *)self;
    if (*(s32 *)((u8 *)self + ITEM_USE_STATE) < ITEM_USE_STATE_ACCEPTED)
        *(s32 *)((u8 *)self + ITEM_USE_STATE) = ITEM_USE_STATE_APPLY;
    if (entity_command_all_listeners_accept(self, event) != 0) {
        if (obj->m11((void *)event) != 0)
            return 1;
    }
    return 0;
}
#pragma cplusplus off
/* Vtable slot 11 for the item-use (research-upgrade) command: return 1 only when
 * every listener's flag predicate passes and the command state is ACCEPTED (1) or
 * FINISHED (2). Same execution as sim_ungarrison_entity_command_slot_11, which is
 * byte-identical, and as the produce-unit / repair-structure slot_11 queries, which
 * run this shape with different terminal states. */
s32 sim_research_upgrade_entity_command_slot_11(void *self) {
    s32 entity_command_all_listeners_flagged();
    s32 state;
    s32 stateValid;
    s32 ready;

    ready = 0;
    if (entity_command_all_listeners_flagged() != 0) {
        state = M2C_FIELD(self, s32 *, ITEM_USE_STATE);
        stateValid = 1;
        if ((state != ITEM_USE_STATE_ACCEPTED) && (state != ITEM_USE_STATE_FINISHED)) {
            stateValid = 0;
        }
        if (stateValid != 0) {
            ready = 1;
        }
    }
    return ready;
}

/* Research-upgrade entity command vtable slot 05: an intentional no-op hook. The
 * command overrides only the hooks it needs and leaves this entry with a bare
 * `bx lr` body.
 * SAME EXECUTION (byte-identical): item_use_on_started in this file is another
 * empty no-op, as are the other command vtables' slot-05 hooks
 * (sim_construct_structure_entity_command_slot_05,
 * sim_construct_multiple_entity_command_slot_05,
 * sim_repair_structure_entity_command_slot_05 and
 * sim_idle_production_structure_entity_command_slot_05). */
void sim_research_upgrade_entity_command_slot_05(void) {
}

/* Handles the item-use command's input event: while idle, a pending event whose requested
 * action matches the command is claimed (status set to handled); a plain use cleans up
 * the reserved target and starts, while a research consumes the target, starts and
 * deactivates the selected unit. A mismatch leaves the item pending.
 * No other function has this exact execution - sim_repair_structure_entity_command_slot_00
 * and sim_garrison_entity_command_slot_00 share only the event-dispatch shape, with
 * different event ids, field offsets and outcome codes. */
void item_use_input_handler(void *self, s32 eventId, void *event) {
    void item_use_cleanup_target(void *);
    s32 item_use_consume_target(void *);
    s32 get_selected_unit(s32);
    void unit_deactivate(s32, s32);
    s32 found;
    u8 actionType;

    switch (eventId) {
    case ITEM_USE_INPUT_EVT:
        if (*(s32 *)((u8 *)self + ITEM_USE_STATE) != ITEM_USE_STATE_IDLE) {
            break;
        }
        if (*(s32 *)((u8 *)event + ITEM_USE_INPUT_STATUS) == ITEM_USE_INPUT_PENDING) {
            actionType = *(u8 *)((u8 *)event + ITEM_USE_INPUT_ACTION);
            if (actionType == ITEM_USE_ACTION_USE && *(s32 *)((u8 *)self + ITEM_USE_ACTION) == ITEM_USE_ACTION_USE) {
                item_use_cleanup_target(self);
                *(s32 *)((u8 *)event + ITEM_USE_INPUT_STATUS) = ITEM_USE_INPUT_HANDLED;
                *(s32 *)((u8 *)self + ITEM_USE_STATE) = ITEM_USE_STATE_ACCEPTED;
                return;
            }
            if (actionType == ITEM_USE_ACTION_RESEARCH && *(s32 *)((u8 *)self + ITEM_USE_ACTION) == ITEM_USE_ACTION_RESEARCH) {
                found = item_use_consume_target(self);
                *(s32 *)((u8 *)event + ITEM_USE_INPUT_STATUS) = ITEM_USE_INPUT_HANDLED;
                if (found != 0) {
                    *(s32 *)((u8 *)self + ITEM_USE_STATE) = ITEM_USE_STATE_ACCEPTED;
                    found = get_selected_unit((s32)((u8 *)self + ITEM_USE_TARGET_REF));
                    if (found != 0) {
                        unit_deactivate(found, 1);
                    }
                }
                return;
            }
        }
        *(s32 *)((u8 *)self + ITEM_USE_STATE) = ITEM_USE_STATE_REJECT;
        break;
    }
}

/* Cleans up the item-use command's reserved target. Unless a unit is selected at
 * ITEM_USE_TARGET_REF there is nothing to do; otherwise its resource is resolved
 * and, if a direction-effect state exists and an item id is recorded at
 * ITEM_USE_ITEM_ID, an applied-upgrade descriptor is allocated for that id and
 * ITEM_USE_ITEM_VALUE, appended to the direction effect's list, and the HUD event
 * graphic is raised. No other function shares this exact execution:
 * item_use_consume_target has the same selected-unit/resource/state prefix but
 * places and updates a unit instead of spawning a descriptor. */
void item_use_cleanup_target(void *self) {
    M2C_UNK func_02086a5c(s32, s32, s32);
    s32 get_selected_unit(s32);
    M2C_UNK get_selected_unit_resource(s32);
    s32 get_other_team_state();
    s32 get_hud_context();
    M2C_UNK hud_set_effect_state_for_event(s32, M2C_UNK);
    s32 dirEffect;
    s32 itemId;

    if (get_selected_unit(self + ITEM_USE_TARGET_REF) == 0) {
        return;
    }
    get_selected_unit_resource(self + ITEM_USE_TARGET_REF);
    dirEffect = get_other_team_state();
    if (dirEffect != 0) {
        itemId = M2C_FIELD(self, s32 *, ITEM_USE_ITEM_ID);
        if (itemId != 0) {
            func_02086a5c(dirEffect, itemId, M2C_FIELD(self, s32 *, ITEM_USE_ITEM_VALUE));
            hud_set_effect_state_for_event(get_hud_context(), 17);
        }
    }
}

/* Applies the reserved item to the target unit: reads its board tile, saves the
 * value it has lost, places the unit's parts on the field, moves it onto a valid
 * tile and updates its value, then announces the result and reports success.
 * The target is discarded (state 3, failure) if no unit ends up at that tile.
 * NOTE (same execution): construct_structure_place_unit is the construct-structure twin of this
 * routine - the same place/move/update/announce chain without the world gate,
 * item-id check and status report. */
s32 item_use_consume_target(void *self) {
    M2C_UNK AddText(void *, s32);
    void *get_unit_board_pos(void *, M2C_UNK);
    void sim_unit_move_to_valid_tile(void *, s32, void *, void *, s32, void *, s32, s32);
    M2C_UNK unit_set_countable(void *, s32);
    M2C_UNK sim_unit_value_update(void *, s32);
    M2C_UNK unit_try_place_footprint(s32, void *, void *);
    M2C_UNK unit_place_footprint(s32, void *, void *);
    M2C_UNK rng_get_context(void);
    M2C_UNK get_selected_unit(M2C_UNK);
    M2C_UNK get_selected_unit_resource(M2C_UNK);
    M2C_UNK get_current_ref(void);
    M2C_UNK get_other_team_state(void);
    M2C_UNK constructed_structure_sim_event_create(void *, void *);
    M2C_UNK get_hud_context(void);
    M2C_UNK hud_set_effect_state_for_event(M2C_UNK, s32);
    M2C_UNK selection_move_selected_pos(void *, void *);
    M2C_UNK copy_byte_board_pos(void *, s32);
    extern s32 g_field_manager;
    s32 targetPos[2];
    u8 destPos[2];
    u8 validPos[2];
    void *target;
    u16 valueDelta;
    void *movedUnit;

    target = (void *)get_selected_unit((s32)((u8 *)self + ITEM_USE_TARGET_REF));
    if (target == NULL) {
        return 0;
    }
    get_selected_unit_resource((s32)((u8 *)self + ITEM_USE_TARGET_REF));
    if (get_other_team_state() == 0) {
        return 0;
    }
    if (M2C_FIELD(self, s32 *, ITEM_USE_ITEM_ID) != 0) {
        copy_byte_board_pos(targetPos, (s32)get_unit_board_pos(target, 0));
        valueDelta = M2C_FIELD(UNIT_INFO_BLOCK(target), u16 *, SIM_ENT_MAX_VALUE) - M2C_FIELD(target, u16 *, SIM_ENT_CUR_VALUE);
        movedUnit = (void *)get_selected_unit_resource((s32)((u8 *)self + ITEM_USE_TARGET_REF));
        unit_place_footprint(g_field_manager, targetPos, target);
        unit_set_countable(target, 1);
        sim_unit_move_to_valid_tile(validPos, M2C_FIELD(self, s32 *, ITEM_USE_ITEM_ID), movedUnit, targetPos, 0, (void *)get_current_ref(), 1, 1);
        destPos[0] = validPos[0];
        destPos[1] = validPos[1];
        movedUnit = (void *)get_selected_unit((s32)destPos);
        if (movedUnit == NULL) {
            unit_try_place_footprint(g_field_manager, targetPos, target);
            M2C_FIELD(self, s32 *, ITEM_USE_STATE) = 3;
            return 0;
        }
        selection_move_selected_pos((u8 *)self + ITEM_USE_TARGET_REF, destPos);
        sim_unit_value_update(movedUnit, (u16)(M2C_FIELD(UNIT_INFO_BLOCK(movedUnit), u16 *, SIM_ENT_MAX_VALUE) - valueDelta));
        hud_set_effect_state_for_event(get_hud_context(), 17);
        AddText((u8 *)rng_get_context() + 48, (s32)constructed_structure_sim_event_create(destPos, destPos));
        return 1;
    }
    return 0;
}

/* Item-use "started" callback: intentionally empty, so starting the action
 * has no extra side effect here.
 * Same execution as sim_research_upgrade_entity_command_slot_05, another
 * empty no-op. */
void item_use_on_started(void *self) {
}

/* Item-use finished callback: intentionally empty, so finishing the action has
 * no extra side effect here.
 * Same execution as item_use_on_started, item_use_abort and item_use_cancel,
 * the other empty hooks in this file. */
void item_use_on_finished(void) {
}

/* Serializes the item-use command into the save bitstream in fail-fast order: the
 * state (staged through an s8), reserved target tile pair, optional item ref, item
 * kind, optional catalog ref at ITEM_USE_ITEM_VALUE and applied flag, then the no-op
 * finish hook. SAME EXECUTION (same fail-fast writer chain, different command
 * layouts): the other *_entity_command_save_state handlers (assist-structure,
 * attack, patrol, construct, combat move/stand-ground, produce-unit); none is a
 * byte-identical twin of this layout. */
void sim_research_upgrade_entity_command_save_state(void *self) {
    s32 bitstream_write_byte_pair(void *);
    s32 bitstream_write_optional_ref(s32);
    s32 bitstream_write_optional_ref_u8(s32);
    s8 stateByte;

    stateByte = (s8)M2C_FIELD(self, s32 *, ITEM_USE_STATE);
    if (bitstream_write_u8(&stateByte) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(self + ITEM_USE_TARGET_REF) != 0) {
        return;
    }
    if (bitstream_write_optional_ref(M2C_FIELD(self, s32 *, ITEM_USE_ITEM_ID)) != 0) {
        return;
    }
    if (bitstream_write_u8(self + ITEM_USE_ITEM_KIND) != 0) {
        return;
    }
    if (bitstream_write_optional_ref_u8(M2C_FIELD(self, s32 *, ITEM_USE_ITEM_VALUE)) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(self + ITEM_USE_APPLIED_FLAG) != 0) {
        return;
    }
    entity_command_save_finish(self);
}

/* Deserializes the item-use command from the save bitstream in fail-fast order:
 * each reader's nonzero return aborts the rest. ITEM_USE_STATE is staged through a
 * stack byte before being widened to s32; the remaining fields are read in place,
 * including the optional catalog reference at ITEM_USE_ITEM_VALUE resolved by
 * bitstream_read_optional_ref_u8. SAME EXECUTION (same fail-fast chain, different field layouts):
 * the assist-structure, patrol, construct, teleport and produce-unit LoadState
 * readers. */
void sim_research_upgrade_entity_command_load_state(void *self) {
    s32 bitstream_read_byte_pair(s32);
    s32 bitstream_read_optional_ref(void *);
    s32 bitstream_read_optional_ref_u8(void *);
    u8 stateByte;

    if (bitstream_read_u8(&stateByte) != 0) {
        return;
    }
    M2C_FIELD(self, s32 *, ITEM_USE_STATE) = (s32)stateByte;
    if (bitstream_read_byte_pair(self + ITEM_USE_TARGET_REF) != 0) {
        return;
    }
    if (bitstream_read_optional_ref(self + ITEM_USE_ITEM_ID) != 0) {
        return;
    }
    if (bitstream_read_u8(self + ITEM_USE_ITEM_KIND) != 0) {
        return;
    }
    if (bitstream_read_optional_ref_u8(self + ITEM_USE_ITEM_VALUE) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(self + ITEM_USE_APPLIED_FLAG) != 0) {
        return;
    }
    entity_command_load_finish(self);
}

/* Vtable slot 07 destructor of the item-use command: tears down the entity-command base
 * and frees the command block, then returns the (now freed) pointer. NOTE (same execution):
 * the other *_entity_command slot-07 destructors run this same base-release + effect_free
 * chain, and slot 06 of those classes is the twin that skips the effect_free step. */
s32 item_use_entity_command_destroy(s32 command) {
    M2C_UNK effect_free(s32);
    entity_command_base_release();
    effect_free(command);
    return command;
}

/* Vtable slot 06 of the item-use command: releases the entity-command base without
 * freeing the allocation (the slot 07 destroy hook adds effect_free) and returns the
 * unchanged command pointer.
 * NOTE (same execution): byte-for-byte identical to sim_retire_entity_command_slot_06,
 * the alternate item-use task's release hook; both run the same base-release-only
 * teardown as entity_command_base_release_virtual and the other *_entity_command
 * slot-06 release hooks. */
s32 item_use_entity_command_release(s32 command) {
    M2C_UNK entity_command_base_release();
    entity_command_base_release();
    return command;
}

/* Likely name: ItemUse_Constructor. Constructs the item-use task: installs vtable g_item_use_command_vtable and initializes the state fields at self+24/28/32. */
void *item_use_entity_command_construct(void *command) {
    M2C_UNK entity_command_base_init(void *, M2C_UNK);

    /* Build the item-use entity command in caller-owned storage: base-init it with
     * ITEM_USE_CMD_KIND, install the g_item_use_command_vtable slot-handler table at
     * ITEM_USE_CMD_VTABLE, set the initial state, default the action to "use" and
     * clear the first byte of the reserved target tile.
     * NOTE (same execution): no byte-identical twin; stat_buf_magic_influence_init and
     * upgrade_magic_influence_init share only the base-init/vtable-install/state-zeroing
     * opening, with different kinds, vtables and field layouts. */
    entity_command_base_init(command, ITEM_USE_CMD_KIND);
    M2C_FIELD(command, M2C_UNK **, ITEM_USE_CMD_VTABLE) = &g_item_use_command_vtable;
    M2C_FIELD(command, s32 *, ITEM_USE_STATE) = ITEM_USE_STATE_INITIAL;
    M2C_FIELD(command, s32 *, ITEM_USE_ACTION) = ITEM_USE_ACTION_USE;
    M2C_FIELD(command, s8 *, ITEM_USE_TARGET_REF) = 0;
    return command;
}

/* Vtable slot 05 of the item-use command: an intentionally empty no-op hook,
 * left as a bare `bx lr` body because the task overrides only the slots it
 * needs.
 * SAME EXECUTION (byte-identical): item_use_on_started, item_use_on_finished and
 * sim_research_upgrade_entity_command_slot_05 in this file, plus every other
 * empty parameterless entity-command slot_05 no-op. */
void item_use_entity_command_slot_05(void) {
}

/* Validates the commanded unit and picks the item-use action stored at
 * ITEM_USE_ACTION: a gated entity, or a build-capable category (7..19) unit whose
 * build progress is below 100%, is rejected with ITEM_USE_STATE 3.  Otherwise the
 * unit's owner is released, category-17 units with a zero team-ref table entry get
 * the 4*30 action id, everything else gets action 1, and the state becomes 0.
 * NOTE (same execution): the info-gate + 7..19 category + build-progress check
 * prefix is shared with sim_repair_structure_entity_command_slot_08 and
 * sim_move_engineer_entity_command_slot_08; the 7..19 range test also appears in
 * update_unit_icon_sprite and entity_get_icon_pr. */
void item_use_select_action(void *self, void *unit) {
    M2C_UNK entity_release_command(void *);
    s32 get_user_army_squad_manager_for_team_ref(void *);
    s32 seconds_to_frames(M2C_UNK);
    s32 isBuildable;
    if (*(u8 *)(*(u8 **)(*(u8 **)((u8 *)unit + SIM_ENT_INFO_PTR) + SIM_ENT_INFO_GATE_PTR) + SIM_ENT_INFO_GATE_BYTE) == 0) {
        switch (*(u8 *)(*(u8 **)(*(u8 **)((u8 *)unit + SIM_ENT_UNIT_INFO) + SIM_ENT_UNIT_INFO_DETAIL) + SIM_ENT_UNIT_CATEGORY)) {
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
            isBuildable = 1;
            break;
        default:
            isBuildable = 0;
            break;
        }
        if (isBuildable != 0 && *(u8 *)((u8 *)unit + SIM_ENT_BUILD_PROGRESS) < SIM_ENT_BUILD_PROGRESS_FULL) {
            *(s32 *)((u8 *)self + ITEM_USE_STATE) = 3;
            return;
        }
    } else {
        *(s32 *)((u8 *)self + ITEM_USE_STATE) = 3;
        return;
    }
    entity_release_command(unit);
    if (*(u8 *)(*(u8 **)(*(u8 **)((u8 *)unit + SIM_ENT_UNIT_INFO) + SIM_ENT_UNIT_INFO_DETAIL) + SIM_ENT_UNIT_CATEGORY) == 17 && get_user_army_squad_manager_for_team_ref((u8 *)unit + SIM_ENT_TEAM_REF) == 0) {
        *(s32 *)((u8 *)self + ITEM_USE_ACTION) = seconds_to_frames(4);
    } else {
        *(s32 *)((u8 *)self + ITEM_USE_ACTION) = 1;
    }
    *(s32 *)((u8 *)self + ITEM_USE_STATE) = 0;
}

/* Updates the item-use target for the retire command. With no target reserved yet
 * (self+32 clear) it reads the selected unit/world and applies the computed item
 * value; for a size-17 unit it instead spawns a particle effect over the target's
 * part-shape footprint, then counts the pending action down (self+28) and advances
 * the state machine to state 1. `world` is reused to hold the spawned effect's value.
 * NOTE (same execution): find_similar found no near-duplicate of this exact
 * control flow. The empty stubs item_use_on_started / item_use_on_finished, the
 * two slot_05 functions and the slot_06/07 destructor-delete pairs are exact
 * same-execution duplicates elsewhere in this file. */
void item_use_update_target(void *self, void *unit) {
    s32 get_other_team_state();
    s32 get_selected_unit(s32);
    s32 get_entity_at_queried_pos(s32);
    s32 seconds_to_frames(s32);
    s32 catalog_get_part_offset(s32);
    s32 copy_byte_board_pos(void *, s32);
    s32 get_unit_world_pos(void *, s32);
    void fx_pos_init_from_entity(void *, s32);
    void fx_accumulate(void *, void *, s32 *);
    s32 particle_effect_spawn_from_fx_pos(s32, void *, s32 *);
    s32 particle_effect_find_by_id(void);
    void particle_effect_set_param(void *, s32, s32);
    s32 item_use_compute_value(void *, void *);
    void sim_dir_effect_add_value(void *, u32);
    s32 sim_unit_value_update(void *, s32);
    void sim_unit_track_particle_effect(void *, s32);
    void *yAccum[1];
    void *xAccum[1];
    void *fxBasePos[1];
    u8 partBoardPos[8];
    s32 xHalfExtent;
    s32 xTotal[1];
    s32 yHalfExtent;
    s32 yTotal[1];
    s32 spawnArg[1];
    s32 tmp;
    s32 target;
    s32 world;
    s32 partWidth;
    s32 partHeight;
    if (item_use_command_m11(self, unit) != 0)
        return;
    if (*(u8 *)((u8 *)self + 32) != 0) {
        *(s32 *)((u8 *)self + 24) = 3;
        return;
    }
    if (*(s32 *)((u8 *)self + 28) == 0) {
        world = get_other_team_state((u8 *)unit + 228);
        target = get_selected_unit((s32)((u8 *)unit + 220));
        if (world != 0 && target != 0) {
            tmp = item_use_compute_value(self, (void *)target);
            sim_dir_effect_add_value((void *)world, tmp);
            sim_unit_value_update((void *)target, 0);
        }
        *(s32 *)((u8 *)self + 24) = 2;
        return;
    }
    target = get_entity_at_queried_pos((s32)((u8 *)unit + 220));
    if (*(u8 *)(*(u8 **)(*(u8 **)(target + 352) + 8) + 92) == 17 && *(s32 *)((u8 *)self + 28) == seconds_to_frames(4)) {
        tmp = catalog_get_part_offset(*(s32 *)(target + 224));
        copy_byte_board_pos(&partBoardPos[0], tmp);
        world = ((s32)partBoardPos[5]) << 20;
        tmp = (s32)partBoardPos[4] * 24;
        tmp = tmp << 16;
        partWidth = tmp >> 16;
        partHeight = world >> 16;
        tmp = get_unit_world_pos((void *)target, 0);
        fx_pos_init_from_entity(&fxBasePos[0], tmp);
        xHalfExtent = (partWidth >> 1) << 12;
        fx_accumulate(&xTotal[0], &xAccum[0], &xHalfExtent);
        if (partWidth <= partHeight) {
            yHalfExtent = (partHeight >> 1) << 12;
            fx_accumulate(&yTotal[0], &yAccum[0], &yHalfExtent);
        }
        spawnArg[0] = 0;
        world = particle_effect_spawn_from_fx_pos(1, &fxBasePos[0], &spawnArg[0]);
        tmp = particle_effect_find_by_id();
        if (tmp != 0) {
            *(u16 *)(tmp + 80) = 100;
            particle_effect_set_param((void *)tmp, 5, 0);
            sim_unit_track_particle_effect((void *)target, world);
        }
    }
    tmp = *(s32 *)((u8 *)self + 28) - 1;
    *(s32 *)((u8 *)self + 28) = tmp;
    *(s32 *)((u8 *)self + 24) = 1;
}

#pragma cplusplus on
/* Vtable slot 10 of the item-use command: refuse to start while slot 11 reports the
 * command is still applying or finished (state 2/3); otherwise set the reserved-target
 * flag at +32 and accept. NOTE (same execution): no byte-identical twin — the other
 * *_entity_command_slot_10 release queries promote state and check listeners first. */
extern "C" s32 item_use_accept(struct ItemUseCommand *command, void *event) {
    if (command->m11(event) != 0)
        return 0;
    if (command->reservedTargetFlag == 0)
        command->reservedTargetFlag = 1;
    return 1;
}
#pragma cplusplus off
/* Item-use (retire) command vtable slot 11: the running/busy predicate used by
 * item_use_accept (slot 10) to refuse a new start. Returns 1 while ITEM_USE_STATE
 * is ITEM_USE_STATE_FINISHED or ITEM_USE_STATE_APPLY (still applying or done), else 0.
 * NOTE (same execution): no byte-identical twin - the nearest shape is
 * sim_patrol_entity_command_slot_03, which tests a different offset and state pair. */
s32 sim_retire_entity_command_slot_11(void *self) {
    s32 state;
    s32 isRunning;

    state = M2C_FIELD(self, s32 *, ITEM_USE_STATE);
    isRunning = 1;
    if ((state != ITEM_USE_STATE_FINISHED) && (state != ITEM_USE_STATE_APPLY)) {
        isRunning = 0;
    }
    return isRunning;
}

/* Save a compact retire/item-use command to the bitstream in fail-fast order:
 * its state (staged through an s8), the four-byte action field and one target
 * byte, then the no-op finish hook. NOTE (same execution): the repair,
 * move-engineer and garrison save hooks and
 * sim_research_upgrade_entity_command_save_state run the same write chain with
 * their own field layouts; the slot_13 hook reads these fields back. */
void sim_retire_entity_command_save_state(void *command) {
    s32 bitstream_write_u8(s8 *);
    s32 bitstream_write_u8_alt(void *);
    s32 bitstream_write_u32_alt(void *);
    M2C_UNK entity_command_save_finish(void *);
    s8 stateByte;

    stateByte = (s8)M2C_FIELD(command, s32 *, ITEM_USE_STATE);
    if (bitstream_write_u8(&stateByte) != 0) {
        return;
    }
    if (bitstream_write_u32_alt(command + ITEM_USE_ACTION) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(command + ITEM_USE_TARGET_REF) != 0) {
        return;
    }
    entity_command_save_finish(command);
}

/* Same execution as the compact SaveState2 writer (slot_12) and the full
 * sim_research_upgrade_entity_command_load_state reader above: a fail-fast
 * bitstream chain that stages ITEM_USE_STATE through a stack byte before
 * widening it, then reads ITEM_USE_ACTION and the target-ref byte, and finishes
 * through the no-op hook entity_command_load_finish. A nonzero read aborts the rest. */
void item_use_load_state_compact(void *self) {
    s32 bitstream_read_u8(u8 *);
    s32 bitstream_read_u8_alt(void *);
    s32 bitstream_read_u32_alt(s32);
    M2C_UNK entity_command_load_finish(void *);
    u8 stateByte;

    if (bitstream_read_u8(&stateByte) != 0) {
        return;
    }
    M2C_FIELD(self, s32 *, ITEM_USE_STATE) = (s32)stateByte;
    if (bitstream_read_u32_alt(self + ITEM_USE_ACTION) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(self + ITEM_USE_TARGET_REF) != 0) {
        return;
    }
    entity_command_load_finish(self);
}

/* Computes the inventory-scroll value of a use-item action: gathers the world's items of the
 * target's required types (13/14, ids 261/262), adds their values to the target's own value,
 * scales by the position/type ratio and a fixed-point constant, then rounds down to a multiple
 * of 5. No other function executes this same computation; the two nearby item-use updaters
 * are near-duplicates of each other, not of this one. */
s32 item_use_compute_value(void *self, void *target) {
    s32 get_other_team_state();
    s32 gfx_list_init(void *, void *, void *, s32);
    s32 list_collect_by_category(void *, s32, void *, s32);
    void ptr_array_slot_00(void *);
    void fx_div(s32 *, s32 *, s32 *);
    void fx_mul12(s32 *, s32 *, s32 *);
    s32 world, typeA, typeB, i;
    void *item;
    s32 foundA, foundB;
    void *itemA;
    u16 value;
    void *itemB;
    u32 listA[9], listB[9];
    s32 divResult, scaledValue, posFixed, typeFixed, valueFixed, weighted;
    u32 tempA, tempB;
    u8 targetType;
    if (!target)
        return 0;
    world = get_other_team_state((u8 *)target + 228);
    if (!world)
        return 0;
    typeA = 20;
    typeB = 20;
    targetType = M2C_FIELD(M2C_FIELD(M2C_FIELD(target, void **, 352), void **, 8), u8 *, 92);
    value = M2C_FIELD(M2C_FIELD(M2C_FIELD(target, void **, 352), void **, 8), u16 *, 94);
    switch (targetType) {
    case 14:
        typeA = 13;
        break;
    case 15:
        typeA = 13;
        typeB = 14;
        break;
    }
    if (typeA != 20 || typeB != 20) {
        itemA = 0;
        itemB = 0;
        foundA = (typeA == 20);
        foundB = (typeB == 20);
        gfx_list_init(listA, &g_item_use_scan_list_tag, (void *)261, 1);
        gfx_list_init(listB, &g_item_use_scan_list_tag, (void *)262, 1);
        for (i = 0; i < M2C_FIELD(world, s32 *, 116); i++) {
            item = M2C_FIELD(world, void ***, 112)[i];
            if (item) {
                if (!foundA) {
                    list_collect_by_category(item, typeA, listA, 0);
                    if ((s32)listA[2] > 0) {
                        foundA = 1;
                        itemA = *(void **)listA[1];
                    }
                }
                if (!foundB) {
                    list_collect_by_category(item, typeB, listB, 0);
                    if ((s32)listB[2] > 0) {
                        foundB = 1;
                        itemB = *(void **)listB[1];
                    }
                }
                if (foundA && foundB)
                    break;
            }
        }
        tempA = 0;
        if (itemA)
            tempA = M2C_FIELD(M2C_FIELD(itemA, void **, 8), u16 *, 94);
        tempB = 0;
        if (itemB)
            tempB = M2C_FIELD(M2C_FIELD(itemB, void **, 8), u16 *, 94);
        value += tempA + tempB;
        ptr_array_slot_00(listB);
        ptr_array_slot_00(listA);
    }
    tempA = M2C_FIELD((u8 *)target + 256, u16 *, 160);
    tempB = M2C_FIELD(M2C_FIELD(M2C_FIELD(target, void **, 352), void **, 8), u16 *, 98);
    posFixed = tempA << 12;
    typeFixed = tempB << 12;
    fx_div(&divResult, &posFixed, &typeFixed);
    valueFixed = value << 12;
    fx_mul12(&weighted, &valueFixed, (s32 *)&g_item_use_value_scale);
    fx_mul12(&scaledValue, &weighted, &divResult);
    return (u16)((scaledValue >> 12) - ((u32)(scaledValue >> 12) % 5));
}

/* Vtable slot 07 destructor of the retire entity command: tears down the entity-command
 * base and frees the command block, then returns the (now freed) pointer.
 * NOTE (same execution): byte-for-byte identical to item_use_entity_command_destroy;
 * slot 06 (sim_retire_entity_command_slot_06) is the twin that skips effect_free. */
s32 sim_retire_entity_command_destroy(s32 command) {
    entity_command_base_release();
    effect_free(command);
    return command;
}

/* Releases the retire entity command without freeing it: the base release restores the
 * command's vtable, drops its listeners, unlinks it from the sim scan manager and destroys
 * the embedded listener list; the command pointer itself is returned intact.
 * NOTE (same execution): byte-identical twin of the item-use command's slot-06
 * release hook; slot 07 (sim_retire_entity_command_destroy) runs the same teardown
 * plus effect_free. */
s32 sim_retire_entity_command_slot_06(s32 command) {
    entity_command_base_release();
    return command;
}
