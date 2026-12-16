/* 21 functions from 0x02060BD4 to 0x02061860 (main), found by ds-decomp. */
/* Shop-menu state machine: cursor-pair list management, save/load of the menu
 * fields, object construction/destruction and per-frame event handling. */
#include "common.h"
#include "event_listener.h"

struct Pair {
    u8 x;
    u8 y;
};
#pragma cplusplus on
struct C0206122cV {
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
    virtual s32 m11(M2C_UNK);
};
#pragma cplusplus off

/* Registers the entity's board cursor pair with the shop-menu owner: resolves the
 * owner from the command's query ref, and if the entity's pair is not yet in the
 * owner's entity-ref vector, appends it and sets the pair-registered flag.
 * SAME EXECUTION (inverse): shop_menu_remove_selected_pair_from_owner / shop_menu_remove_selected_pair resolves
 * the same owner and edits the same entity-ref vector with the erase operation and
 * a cleared flag; the two are not byte-identical twins. The contains-then-push core
 * is also shared with unit_pos_list_register_pair, sim_projectile_add_entity_ref and spell_query_pos_register,
 * which use different list offsets. */
s32 shop_menu_add_selected_pair(void *menu, void *entity) {
    s32 get_selected_unit(void *);
    s32 pos_list_contains(void *, void *);
    void pair_vec_push(void *, struct Pair);
    void *owner;

    owner = (void *)get_selected_unit((u8 *)menu + SIM_ASSIST_CMD_QUERY_REF);
    if (owner == NULL) {
        return 0;
    }
    if (pos_list_contains((u8 *)owner + SIM_UNIT_ENTITY_REFS_A, (u8 *)entity + SIM_ENT_CURSOR_PAIR) == 0) {
        pair_vec_push((u8 *)owner + SIM_UNIT_ENTITY_REFS_A, *(struct Pair *)((u8 *)entity + SIM_ENT_CURSOR_PAIR));
        *((u8 *)menu + SIM_ASSIST_SAVE_FLAG) = 1;
    }
    return 1;
}

/* Removes the entity's selected board pair from the owner's entity-ref list.
 * Resolves the owner from the command's query ref (SIM_ASSIST_CMD_QUERY_REF, +36);
 * if there is one, it finds the entity's board pair (SIM_ENT_CURSOR_PAIR, +220) in
 * the owner's SIM_UNIT_ENTITY_REFS_A list, erases it, clears the +41 "pair
 * registered" flag, and finally releases the entity's command via entity_release_command.
 * Returns 0 if there is no owner, otherwise 1. Intended name:
 * shop_menu_remove_selected_pair (direct rename blocked by the stale-DB rename bug).
 * NOTE (same execution): shop_menu_add_selected_pair / ShopMenu_AddSelectedPair resolves the same
 * owner and edits the same SIM_UNIT_ENTITY_REFS_A list for the inverse add, setting
 * +41 rather than clearing it; the two are not byte-identical twins. */
s32 shop_menu_remove_selected_pair_from_owner(void *menu, s32 entity) {
    M2C_UNK entity_release_command(s32);
    s32 get_entity_at_queried_pos(void *);
    s32 pair_vec_index_of(void *, s32);
    M2C_UNK pair_vec_take(M2C_UNK *, void *, s32);
    M2C_UNK removedPair;
    void *owner;
    s32 index;

    owner = (void *)get_entity_at_queried_pos(menu + SIM_ASSIST_CMD_QUERY_REF);
    if (owner == NULL) {
        return 0;
    }
    index = pair_vec_index_of(owner + SIM_UNIT_ENTITY_REFS_A, entity + SIM_ENT_CURSOR_PAIR);
    if (index != -1) {
        pair_vec_take(&removedPair, owner + SIM_UNIT_ENTITY_REFS_A, index);
        M2C_FIELD(menu, s8 *, SIM_ASSIST_SAVE_FLAG) = 0;
    }
    entity_release_command(entity);
    return 1;
}

/* SaveState (vtable slot 12) for the assist-structure command: serialize its
 * result, tick counter, retry deadline, query/target pairs and step/added-flag
 * bytes into the shared save bitstream, aborting on the first writer failure,
 * then call the no-op finish hook. SAME EXECUTION: the fail-fast writer chain is
 * shared with the other *_entity_command_save_state handlers (attack, patrol,
 * construct, combat move/stand-ground), each with its own field layout. */
void sim_assist_structure_entity_command_save_state(void *self) {
    s32 bitstream_write_byte_pair(void *);
    s32 bitstream_write_u8(s8 *);
    s32 bitstream_write_u8_alt(void *);
    s32 bitstream_write_u32(void *);
    M2C_UNK entity_command_save_finish(void *);
    s8 stateByte;

    stateByte = (s8)M2C_FIELD(self, s32 *, SIM_ASSIST_SAVE_STATE);
    if (bitstream_write_u8(&stateByte) != 0) {
        return;
    }
    if (bitstream_write_u32(self + SIM_ASSIST_SAVE_TICKS) != 0) {
        return;
    }
    if (bitstream_write_u32(self + SIM_ASSIST_SAVE_DEADLINE) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(self + SIM_ASSIST_CMD_QUERY_REF) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(self + SIM_ASSIST_CMD_TARGET_X) != 0) {
        return;
    }
    if (bitstream_write_u8(self + SIM_ASSIST_CMD_STEP) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(self + SIM_ASSIST_SAVE_ADDED_FLAG) != 0) {
        return;
    }
    entity_command_save_finish(self);
}

/* Reads the assist-structure (shop-menu) command's saved fields back from the
 * bitstream in fail-fast order -- state, two u32s, the query/target pairs, the
 * step byte and the flag -- staging the state byte through a u8 and storing it
 * at +24, then calls the no-op finish hook. Its write twin is
 * sim_assist_structure_entity_command_slot_12.
 * SAME EXECUTION: the other entity-command slot_13 loaders run this reader
 * chain with their own field layouts; none is a byte-identical twin. */
void sim_assist_structure_entity_command_load_state(void *self) {
    s32 bitstream_read_byte_pair(void *);
    s32 bitstream_read_u8(u8 *);
    s32 bitstream_read_u8_alt(void *);
    s32 bitstream_read_u32(void *);
    M2C_UNK entity_command_load_finish(void *);
    u8 stateByte;

    if (bitstream_read_u8(&stateByte) != 0) {
        return;
    }
    M2C_FIELD(self, s32 *, SIM_ASSIST_SAVE_STATE) = (s32)stateByte;
    if (bitstream_read_u32(self + SIM_ASSIST_SAVE_U32_28) != 0) {
        return;
    }
    if (bitstream_read_u32(self + SIM_ASSIST_SAVE_U32_32) != 0) {
        return;
    }
    if (bitstream_read_byte_pair(self + SIM_ASSIST_SAVE_REF) != 0) {
        return;
    }
    if (bitstream_read_byte_pair(self + SIM_ASSIST_SAVE_TARGET) != 0) {
        return;
    }
    if (bitstream_read_u8(self + SIM_ASSIST_SAVE_STEP) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(self + SIM_ASSIST_SAVE_FLAG) != 0) {
        return;
    }
    entity_command_load_finish(self);
}

/* Shop-menu command vtable slot 1: an empty no-op hook. The shop menu keeps no
 * state for this slot to advance, so it deliberately returns at once (a bare
 * `bx lr`); the entry is kept to preserve the original vtable layout.
 * SAME EXECUTION: the other empty no-op vtable hooks, e.g. sim_gate_slot_07,
 * shop_menu_noop_slot_05 and noop_destructor. */
void shop_menu_command_slot_01_noop(void) {
}

/* Deleting destructor (vtable slot 07) for the assist-structure / shop-menu entity
 * command: run the shared entity-command base teardown, free the allocation with
 * effect_free, and return the (now freed) command pointer.
 * SAME EXECUTION: sim_construct_structure_entity_command_slot_07 and
 * sim_die_entity_command_slot_07 run this exact base-release / effect_free / return
 * chain; entity_command_base_destroy performs the same release-then-free tail,
 * shop_menu_command_delete adds a vtable and timer teardown before it, and
 * sim_assist_structure_entity_command_slot_06 skips the effect_free. */
s32 sim_assist_structure_entity_command_delete(s32 command) {
    M2C_UNK effect_free(s32);
    entity_command_base_release(command);
    effect_free(command);
    return command;
}

/* Vtable slot 06 (non-deleting destructor) of the assist-structure / shop-menu
 * entity command: run the shared entity-command base teardown and hand back the
 * command pointer without freeing it. SAME EXECUTION: byte-identical to
 * sim_garrison_entity_command_slot_06 and sim_produce_unit_entity_command_slot_06;
 * the slot_07 siblings add the effect_free call before returning. */
s32 sim_assist_structure_entity_command_slot_06(s32 command) {
    M2C_UNK entity_command_base_release();
    entity_command_base_release();
    return command;
}

/* Likely name: ShopMenu_CtorFromLabel
 * Constructs the shop menu with a label string and default pair from the input
 * stream, installing vtable shop_menu_command_vtable. */
void *shop_menu_create_from_label(void *self, M2C_UNK *labelPair) {
    M2C_UNK shop_menu_start_timer(void *);
    M2C_UNK entity_command_base_init(void *, M2C_UNK);
    u8 *get_current_ref(void);
    M2C_UNK copy_byte_board_pos(void *, M2C_UNK *);
    extern void *shop_menu_command_vtable;
    extern M2C_UNK empty_action_desc;
    u8 *currentPair;

    /* Construct the shop-menu command from a label pair: install the menu vtable,
     * seed the base fields (timer handle, state RESTORE, move lock), copy the label
     * into the owner pair, stamp the selected pair and cached current ref from the
     * input stream, then lazily register the retarget timer.
     * SAME EXECUTION CORE (not a byte-identical twin): func_02060ed8 /
     * shop_menu_create_from_pair runs this sequence with an explicit board pair and
     * a move lock. */
    entity_command_base_init(self, 1);
    ((ShopMenuCommand *)self)->vtable = &shop_menu_command_vtable;
    ((ShopMenuCommand *)self)->timerHandle = 0;
    ((ShopMenuCommand *)self)->state = SHOP_MENU_STATE_RESTORE;
    ((ShopMenuCommand *)self)->moveLocked = 0;
    copy_byte_board_pos(self + 36, labelPair);
    currentPair = get_current_ref();
    *(struct Pair *)((u8 *)self + 44) = *(struct Pair *)currentPair;
    ((ShopMenuCommand *)self)->cancelFlag = 0;
    copy_byte_board_pos(self + 48, &empty_action_desc);
    ((ShopMenuCommand *)self)->pendingMove = 0;
    ((ShopMenuCommand *)self)->savedState = SHOP_MENU_STATE_RESTORE;
    currentPair = get_current_ref();
    *(struct Pair *)((u8 *)self + 64) = *(struct Pair *)currentPair;
    shop_menu_start_timer(self);
    return self;
}

/* Constructs the shop-menu command from an explicit board pair: installs the
 * menu vtable, seeds the base fields (timer handle, state RESTORE, move lock)
 * and the owner/cursor pairs from the empty action descriptor and the supplied
 * pair, caches the current reference, then lazily registers the retarget timer.
 * Intended name: shop_menu_create_from_pair (rename blocked by setup #1079).
 * SAME EXECUTION CORE: shop_menu_create_from_label runs this construction sequence with a
 * label pair and no move lock; it is not a byte-identical twin. */
void *func_02060ed8(void *self, struct Pair pair) {
    M2C_UNK shop_menu_start_timer(void *);
    M2C_UNK entity_command_base_init(void *, M2C_UNK);
    u8 *get_current_ref(void);
    M2C_UNK copy_byte_board_pos(void *, M2C_UNK *);
    extern void *shop_menu_command_vtable;
    extern M2C_UNK empty_action_desc;
    u8 *currentPair;

    entity_command_base_init(self, 1);
    ((ShopMenuCommand *)self)->vtable = &shop_menu_command_vtable;
    ((ShopMenuCommand *)self)->timerHandle = 0;
    ((ShopMenuCommand *)self)->state = SHOP_MENU_STATE_RESTORE;
    ((ShopMenuCommand *)self)->moveLocked = 1;
    copy_byte_board_pos(self + 36, &empty_action_desc);
    *(struct Pair *)((u8 *)self + 44) = pair;
    ((ShopMenuCommand *)self)->cancelFlag = 0;
    copy_byte_board_pos(self + 48, &empty_action_desc);
    ((ShopMenuCommand *)self)->pendingMove = 0;
    ((ShopMenuCommand *)self)->savedState = SHOP_MENU_STATE_RESTORE;
    currentPair = get_current_ref();
    *(struct Pair *)((u8 *)self + 64) = *(struct Pair *)currentPair;
    shop_menu_start_timer(self);
    return self;
}

/* Non-deleting destructor (vtable slot 06) for the shop-menu command effect:
 * restore shop_menu_command_vtable, release the lazily registered retarget timer,
 * run the shared entity-command base teardown and return the command.
 * NOTE (same execution): shop_menu_command_delete runs this exact vtable/timer/base
 * release prologue with a closing effect_free(command), while the
 * sim_assist_structure_entity_command_delete family shares the base-release tail
 * but omits the vtable and timer teardown. */
void *shop_menu_command_destroy(void *command) {
    void shop_menu_release_timer(void *);
    M2C_UNK entity_command_base_release();
    extern void *shop_menu_command_vtable;

    ((ShopMenuCommand *)command)->vtable = &shop_menu_command_vtable;
    shop_menu_release_timer(command);
    entity_command_base_release(command);
    return command;
}

#pragma thumb off
/* Likely name: ShopMenu_Delete2
 * Installs the vtable, tears down the timer and frees the object. */
void *shop_menu_command_delete(void *command) {
    void shop_menu_release_timer();
    M2C_UNK entity_command_base_release();
    s32 effect_free(s32);
    extern void *shop_menu_command_vtable;

    /* Deleting destructor (vtable slot 07) for the shop-menu command effect:
     * restore the menu vtable, release the lazily registered retarget timer, run
     * the shared entity-command base teardown and finally free the allocation,
     * returning the (now freed) command pointer. SAME EXECUTION (not byte-identical
     * twins): shop_menu_command_destroy runs this exact vtable/timer/base
     * release prologue without the closing effect_free, while
     * sim_assist_structure_entity_command_delete and entity_command_base_destroy
     * run the base-release + effect_free tail without the vtable/timer teardown;
     * the sim_*_slot_01 family shares the restore/teardown/free skeleton with a
     * different vtable. */
    *(void **)command = &shop_menu_command_vtable;
    shop_menu_release_timer(command);
    entity_command_base_release(command);
    effect_free((s32)command);
    return command;
}
/* Lazily registers the shop-menu retarget timer: if the command's timer handle
 * (+24) is still empty, create one through register_event_listener and cache it;
 * returns the cached (or newly created) handle. SAME EXECUTION: the other
 * *_start_timer helpers (sim_combat_start_timer,
 * sim_combat_stand_ground_start_timer, patrol/combat retarget timers) register
 * once into +24 with the same lazy idiom but a different event kind, callback,
 * owner tag and registration id. */
s32 shop_menu_start_timer(void *self) {
    M2C_UNK register_event_listener();
    void shop_menu_on_timer_event();
    extern M2C_UNK g_shop_menu_timer_owner;
    if (((ShopMenuCommand *)self)->timerHandle != 0) {
        return ((ShopMenuCommand *)self)->timerHandle;
    }
    return ((ShopMenuCommand *)self)->timerHandle = register_event_listener(SHOP_MENU_TIMER_EVT_KIND, &shop_menu_on_timer_event, self, &g_shop_menu_timer_owner, SHOP_MENU_TIMER_REG_ID);
}
/* Releases the shop-menu command's lazily registered retarget timer: if the
 * cached handle (ShopMenuCommand.timerHandle) is non-null, mark the ref handle
 * for release and clear the cached handle.
 * NOTE (same execution): func_02082510, sim_combat_stand_ground_release_timer,
 * sim_combat_hold_position_release_timer and release_effect_task_handle share
 * this check-handle / call-release-hook / clear-handle skeleton with a different
 * callee, so no byte-identical twin of this routine exists. */
void shop_menu_release_timer(void *command) {
    M2C_UNK ref_handle_mark_release_value();
    if (((ShopMenuCommand *)command)->timerHandle == 0) {
        return;
    }
    ref_handle_mark_release_value();
    ((ShopMenuCommand *)command)->timerHandle = 0;
}

/* Likely name: ShopMenu_OnTimerEvent
 * Timer callback: ignores events other than id 55 and forwards the menu state. */
void shop_menu_on_timer_event(M2C_UNK command, void *event) {
    void shop_menu_process_timer(M2C_UNK, void *);

    /* Timer-listener callback for the shop-menu attack command: ignore every event
     * but the kind-55 retarget notification and forward its unit pair to the
     * command's timer processor. NOTE (same execution): func_0206276c and
     * func_02066718 are byte-identical to this callback except for their
     * process-timer callee (combat hold-position and stand-ground). */
    if (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) != SHOP_MENU_TIMER_EVT_KIND) {
        return;
    }
    shop_menu_process_timer(command, event + SHOP_MENU_TIMER_EVT_PAIR);
}

/* Timer callback for the shop-menu attack command: while the state is WAIT, an
 * event pair matching the unit's cursor or the selected target lets that unit
 * attack the target, triggering action 8 and moving the state to CONFIRMED.
 * SAME EXECUTION CORE: sim_patrol_entity_command_retarget,
 * sim_combat_hold_position_process_timer and sim_combat_stand_ground_process_timer
 * run the same acquire/confirm sequence with their own offsets (and an extra
 * stored-current-ref refresh); shop_menu_mark_action_triggered is the shop-menu
 * twin of sim_command_mark_action_triggered with different field offsets. */
void shop_menu_process_timer(M2C_UNK self, void *pair) {
    s32 can_actor_attack_ref(s32, void *, s32);
    s32 shop_menu_mark_action_triggered(void *, s32, s32);
    s32 get_selected_unit(void *);
    s32 same_unit_ref(void *, void *);
    s32 actor;
    s32 unitRefMatches;
    s32 targetRefMatches;

    actor = get_selected_unit((u8 *)self + SIM_ATTACK_CMD_CURSOR);
    if ((actor == 0) || (M2C_FIELD(self, s32 *, SIM_ATTACK_CMD_STATE) == SHOP_MENU_STATE_CONFIRMED)) {
        return;
    }
    if (M2C_FIELD(self, s32 *, SIM_ATTACK_CMD_STATE) != SHOP_MENU_STATE_WAIT) {
        return;
    }
    unitRefMatches = same_unit_ref((u8 *)self + SIM_ATTACK_CMD_CURSOR, pair);
    targetRefMatches = same_unit_ref((u8 *)self + SIM_ATTACK_CMD_TARGET_REF, pair);
    if ((unitRefMatches == 0) && (targetRefMatches == 0)) {
        return;
    }
    if (get_selected_unit((u8 *)self + SIM_ATTACK_CMD_CURSOR) == 0) {
        return;
    }
    if (get_selected_unit((u8 *)self + SIM_ATTACK_CMD_TARGET_REF) == 0) {
        return;
    }
    if (can_actor_attack_ref(actor, (u8 *)self + SIM_ATTACK_CMD_TARGET_REF, 255) == 0) {
        return;
    }
    if (shop_menu_mark_action_triggered(self, SHOP_MENU_TIMER_ACTION_ID, 0) == 0) {
        M2C_FIELD(self, s32 *, SIM_ATTACK_CMD_STATE) = SHOP_MENU_STATE_CONFIRMED;
    }
}

/* Likely name: ShopMenu_BeginSelection
 * Copies the cursor pair from the entity and validates the category and
 * selection before resetting the menu state. */
void shop_menu_begin_attack_selection(void *self, void *entity) {
    s32 combat_is_unit_visible(void);
    s32 entity_info_has_no_target(void *);
    s32 entity_info_has_target(void *);
    s32 GetTextBuffer(void);
    s32 create_action_event(One, s32);
    void AddText(s32, s32);
    s32 result;
    s32 textBuffer;
    u8 *unit = (u8 *)entity;
    u8 *cmd = (u8 *)self;
    One actionRef;

    /* Shop-menu attack command, slot 08: require a visible entity, copy its board
       cursor into the menu, and reject a build-capable unit that is not finished.
       On success it queues the attack-selection action event and accepts (state 0);
       any failure leaves state 4. No other function has this exact execution: the
       sibling slot-08 handlers share only the category switch and the
       GetTextBuffer/create_action_event/AddText tail. */
    if (combat_is_unit_visible() == 0) {
        *(s32 *)(cmd + SIM_ATTACK_CMD_STATE) = SIM_ATTACK_RESULT_REJECT;
        return;
    }
    cmd[SIM_ATTACK_CMD_CURSOR] = unit[SIM_ENT_CURSOR_PAIR];
    cmd[SIM_ATTACK_CMD_CURSOR + 1] = unit[SIM_ENT_CURSOR_PAIR + 1];
    switch (*(u8 *)(*(u32 *)(*(u32 *)(unit + SIM_ENT_UNIT_INFO) + SIM_ENT_UNIT_INFO_DETAIL) + SIM_ENT_UNIT_CATEGORY)) {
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
    if (result && unit[SIM_ENT_BUILD_PROGRESS] != SIM_ENT_BUILD_PROGRESS_FULL) {
        *(s32 *)(cmd + SIM_ATTACK_CMD_STATE) = SIM_ATTACK_RESULT_REJECT;
        return;
    }
    if (entity_info_has_no_target(entity) == 0 && entity_info_has_target(entity) == 0) {
        *(s32 *)(cmd + SIM_ATTACK_CMD_STATE) = SIM_ATTACK_RESULT_REJECT;
        return;
    }
    textBuffer = GetTextBuffer();
    actionRef = *(One *)(unit + SIM_ENT_ACTION_REF);
    result = create_action_event(actionRef, SIM_ATTACK_ACTION_ID);
    AddText(textBuffer, result);
    *(s32 *)(cmd + SIM_ATTACK_CMD_STATE) = SIM_ATTACK_RESULT_OK;
}

/* One tick of the attack command's state machine. Its opening can-run/begin/end
 * sequence (vtable m11 check, sim_entity_command_prune_entity_listeners, entity_command_all_listeners_flagged, entity_command_listeners_release_all) has the
 * same execution in every sim_*_entity_command_slot_09 handler; this one then
 * handles cancel/pending-move and states 0/1/2, confirming a timer-gated target
 * selection or passing the unit to sim_attack_evaluate_target. */
void sim_attack_entity_command_slot_09(void *self, M2C_UNK target) {
    s32 sim_create_fixed_attack_action(void *, s32, void *);
    M2C_UNK unit_pos_list_remove_ref(s32, void *);
    s32 entity_info_has_no_target(void *);
    M2C_UNK sim_attack_evaluate_target(void *, M2C_UNK);
    M2C_UNK sim_attack_choose_action(void *, M2C_UNK);
    s32 sim_attack_has_valid_target_unit(void *);
    s32 sim_attack_is_target_in_range(void *, M2C_UNK);
    M2C_UNK sim_enqueue_action(void *, s32);
    s32 sim_command_find_action_by_id(void *, M2C_UNK);
    M2C_UNK sim_entity_command_prune_entity_listeners(void *, M2C_UNK);
    M2C_UNK entity_command_all_listeners_flagged(void *, M2C_UNK);
    M2C_UNK entity_command_listeners_release_all(void *);
    M2C_UNK make_global_pos_query(M2C_UNK *, void *);
    s32 get_pos_tile_type(M2C_UNK *);
    s32 get_selected_unit(void *);
    s32 get_selectable_unit_at_queried_pos(void *);
    s32 is_flag_set(M2C_UNK);
    s32 pos_list_contains(void *, void *);
    extern M2C_UNK empty_action_desc;
    M2C_UNK selectionInfo[3];
    s32 selectedUnit, owner, state, timerActive, soundId;
    selectedUnit = get_selected_unit((u8 *)self + 64);
    if (!selectedUnit)
        ((ShopMenuCommand *)self)->state = SHOP_MENU_STATE_ABORT;
    if (((struct C0206122cV *)self)->m11(target))
        return;
    sim_entity_command_prune_entity_listeners(self, target);
    if (!entity_command_all_listeners_flagged(self, target))
        return;
    entity_command_listeners_release_all(self);
    if (((struct C0206122cV *)self)->m11(target))
        return;
    if (((ShopMenuCommand *)self)->cancelFlag) {
        owner = get_selectable_unit_at_queried_pos((u8 *)self + 44);
        if (owner && pos_list_contains((u8 *)owner + UNIT_POS_LIST, (u8 *)self + 64))
            unit_pos_list_remove_ref(owner, (u8 *)self + 64);
        ((ShopMenuCommand *)self)->state = SHOP_MENU_STATE_ABORT;
        return;
    }
    if (((ShopMenuCommand *)self)->pendingMove) {
        if (sim_command_find_action_by_id(self, 8))
            return;
        if (sim_command_find_action_by_id(self, 0))
            return;
        ((ShopMenuCommand *)self)->state = SHOP_MENU_STATE_READY;
        ((ShopMenuCommand *)self)->pendingMove = 0;
        ((ShopMenuCommand *)self)->savedState = SHOP_MENU_STATE_RESTORE;
        return;
    }
    state = ((ShopMenuCommand *)self)->state;
    if (state == SHOP_MENU_STATE_READY)
        goto run;
    if (state == SHOP_MENU_STATE_WAIT)
        return;
    if (state == SHOP_MENU_STATE_CONFIRMED)
        return;
    return;
run:
    timerActive = is_flag_set(31);
    if (((ShopMenuCommand *)self)->cursorPair.x == ((DefaultPairRecord *)&empty_action_desc)->pair.x && ((ShopMenuCommand *)self)->cursorPair.y == ((DefaultPairRecord *)&empty_action_desc)->pair.y)
        goto block;
    make_global_pos_query(selectionInfo, (u8 *)self + 48);
    if (timerActive && get_pos_tile_type(selectionInfo) == 1) {
        soundId = entity_info_has_no_target((void *)selectedUnit) ? 5 : 6;
        sim_enqueue_action(self, sim_create_fixed_attack_action(self, soundId & 255, (u8 *)self + 48));
        ((ShopMenuCommand *)self)->state = SHOP_MENU_STATE_CONFIRMED;
        return;
    }
block:
    if (!sim_attack_has_valid_target_unit(self)) {
        ((ShopMenuCommand *)self)->state = SHOP_MENU_STATE_ABORT;
        return;
    }
    if (sim_attack_is_target_in_range(self, target))
        sim_attack_choose_action(self, target);
    else
        sim_attack_evaluate_target(self, target);
}

/*
 * Shop-menu command vtable slot 10 (cancel): set the command's cancel flag once,
 * then ask every listener to accept the entity. NOTE (same execution): the
 * flag-then-forward shape is shared with sim_stop_entity_command_slot_10, and the
 * set-if-clear flag idiom is the same as collectable_item_set_hover_flag.
 */
void shop_menu_cancel(void *self, M2C_UNK entity) {
    M2C_UNK entity_command_all_listeners_accept(void *, M2C_UNK);
    if (((ShopMenuCommand *)self)->cancelFlag == 0) {
        ((ShopMenuCommand *)self)->cancelFlag = 1U;
    }
    entity_command_all_listeners_accept(self, entity);
}

/* Shop-menu command vtable slot 11: busy query. Returns 1 only when all listeners are
 * flagged and the command state is REJECT or ABORT; 0 otherwise.
 * SAME EXECUTION: sim_ungarrison_entity_command_slot_11,
 * sim_research_upgrade_entity_command_slot_11, sim_repair_structure_entity_command_slot_11
 * and sim_assist_structure_entity_command_slot_11 run this same listeners-then-state
 * check with their own state field offsets and busy-state values. */
s32 sim_attack_entity_command_slot_11(void *self) {
    s32 entity_command_all_listeners_flagged();
    s32 state;
    s32 stateIsBusy;
    s32 busy;

    busy = 0;
    if (entity_command_all_listeners_flagged() != 0) {
        state = ((ShopMenuCommand *)self)->state;
        stateIsBusy = 1;
        if ((state != SHOP_MENU_STATE_REJECT) && (state != SHOP_MENU_STATE_ABORT)) {
            stateIsBusy = 0;
        }
        if (stateIsBusy != 0) {
            busy = 1;
        }
    }
    return busy;
}

/* Shop-menu command vtable slot 05: no-op placeholder kept so the vtable
 * layout stays identical to the original.
 * SAME EXECUTION: sim_assist_structure_entity_command_slot_01 in this file and
 * every other empty vtable stub (noop_destructor, draw_box_effect_noop_slot_03,
 * the *_command_noop_slot_02 family); each body is just `bx lr`. */
void shop_menu_noop_slot_05(void) {
}

/* Handles shop-menu events: 0 = action, 1 = no-op, 10 = cursor move,
 * 11 = sub-event. func_020614bc has the same execution (a duplicate of this
 * handler at another address). */
void shop_menu_on_event(void *self, s32 eventId, void *event) {
    s32 get_action_type(void *);
    s32 action_is_positioned_current_unit(void *);
    void *sim_action_get_referenced_entity(s32);
    s32 shop_menu_mark_action_triggered(void *, s32, s32);
    M2C_UNK make_global_pos_query(M2C_UNK *, void *);
    s32 get_pos_tile_type(M2C_UNK *);
    void *get_unit_with_distinct_parent_at_queried_pos(void *);
    extern M2C_UNK empty_action_desc;
    ShopMenuCommand *menu;
    ShopMenuEvent *eventRec;
    M2C_UNK selectionInfo[3];
    void *entity;
    u32 action;
    u8 pairMatchesCursor;
    u8 cursorX;
    void *selectedEntity;

    menu = (ShopMenuCommand *)self;
    eventRec = (ShopMenuEvent *)event;
    switch (eventId) {
    case SHOP_MENU_EVT_NONE:
        break;
    case SHOP_MENU_EVT_CURSOR:
        if ((u8)(eventRec->direction + 255) > 1) {
            return;
        }
        if (menu->moveLocked != 0) {
            return;
        }
        entity = sim_action_get_referenced_entity(eventRec->entity);
        make_global_pos_query(selectionInfo, entity);
        if (get_pos_tile_type(selectionInfo) != 1) {
            return;
        }
        menu->cursorPair.x = ((TaggedPair *)entity)->pair.x;
        menu->cursorPair.y = ((TaggedPair *)entity)->pair.y;
        if (shop_menu_mark_action_triggered(self, 8, 0) == 0) {
            menu->state = SHOP_MENU_STATE_READY;
        }
        return;
    case SHOP_MENU_EVT_SUB:
        switch (eventRec->subEvent) {
        case SHOP_MENU_SUB_RESET:
            menu->state = SHOP_MENU_STATE_READY;
            return;
        case SHOP_MENU_SUB_CANCEL:
            if (menu->cancelFlag != 0) {
                menu->state = SHOP_MENU_STATE_ABORT;
                return;
            }
            if (menu->pendingMove != 0) {
                menu->pendingMove = 0;
                if (menu->savedState == SHOP_MENU_STATE_RESTORE) {
                    return;
                }
                menu->state = menu->savedState;
                menu->savedState = SHOP_MENU_STATE_RESTORE;
                return;
            }
            menu->state = SHOP_MENU_STATE_READY;
            return;
        case SHOP_MENU_SUB_MOVE:
            if ((u8)(eventRec->direction + 255) > 1) {
                return;
            }
            if (menu->pendingMove != 0) {
                menu->pendingMove = 0;
                if (menu->savedState == SHOP_MENU_STATE_RESTORE) {
                    return;
                }
                menu->state = menu->savedState;
                menu->savedState = SHOP_MENU_STATE_RESTORE;
                return;
            }
            menu->state = SHOP_MENU_STATE_READY;
            return;
        }
        break;
    case SHOP_MENU_EVT_ACTION:
        action = eventRec->action;
        if (get_action_type(event) == 0) {
            if (action != SHOP_MENU_ACT_MOVE_A && action != SHOP_MENU_ACT_MOVE_B) {
                return;
            }
            if (action_is_positioned_current_unit(event) != 0) {
                pairMatchesCursor = 0;
                cursorX = menu->cursorPair.x;
                if (eventRec->pair.x == cursorX && eventRec->pair.y == menu->cursorPair.y) {
                    pairMatchesCursor = 1;
                }
                if (pairMatchesCursor != 0) {
                    if (cursorX == menu->ownerPair.x && menu->cursorPair.y == menu->ownerPair.y) {
                        goto fail_3;
                    }
                    menu->cursorPair.x = ((DefaultPairRecord *)&empty_action_desc)->pair.x;
                    menu->cursorPair.y = ((DefaultPairRecord *)&empty_action_desc)->pair.y;
                    menu->state = SHOP_MENU_STATE_READY;
                    return;
                }
            }
        fail_3:
            menu->state = SHOP_MENU_STATE_REJECT;
            return;
        }
        if (get_action_type(event) != 1) {
            return;
        }
        switch (action) {
        case SHOP_MENU_ACT_ABORT:
            menu->state = SHOP_MENU_STATE_ABORT;
            return;
        case SHOP_MENU_ACT_CONFIRM:
            if (action_is_positioned_current_unit(event) != 0) {
                pairMatchesCursor = 0;
                cursorX = menu->cursorPair.x;
                if (eventRec->pair.x == cursorX && eventRec->pair.y == menu->cursorPair.y) {
                    pairMatchesCursor = 1;
                }
                if (pairMatchesCursor != 0) {
                    if (cursorX == menu->ownerPair.x && menu->cursorPair.y == menu->ownerPair.y) {
                        goto fail_4;
                    }
                    menu->cursorPair.x = ((DefaultPairRecord *)&empty_action_desc)->pair.x;
                    menu->cursorPair.y = ((DefaultPairRecord *)&empty_action_desc)->pair.y;
                    menu->state = SHOP_MENU_STATE_READY;
                    return;
                }
            }
        fail_4:
            menu->state = SHOP_MENU_STATE_ABORT;
            return;
        case SHOP_MENU_ACT_READY:
            menu->state = SHOP_MENU_STATE_READY;
            return;
        case SHOP_MENU_ACT_SELECT:
            selectedEntity = get_unit_with_distinct_parent_at_queried_pos((u8 *)self + 44);
            if (selectedEntity == NULL) {
                menu->state = SHOP_MENU_STATE_ABORT;
                return;
            }
            menu->selectedPair.x = ((GridEntity *)selectedEntity)->gridPair.x;
            menu->selectedPair.y = ((GridEntity *)selectedEntity)->gridPair.y;
            menu->state = SHOP_MENU_STATE_READY;
            return;
        case SHOP_MENU_ACT_CANCEL:
            menu->state = SHOP_MENU_STATE_ABORT;
            return;
        case SHOP_MENU_ACT_MOVE_A:
        case SHOP_MENU_ACT_MOVE_B:
        case 7:
        default:
            return;
        }
        break;
    }
}
