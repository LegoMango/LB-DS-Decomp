/* 23 functions from 0x02065DB4 to 0x02066DB4 (main), found by ds-decomp. */
#include "common.h"


static inline s32 AtSamePos(u8 *a, u8 *b) {
    return a[4] == b[4] && a[5] == b[5];
}

static inline s32 SlideChk(s32 chk, u8 *curPos, u8 *stepPos) {
    return !(chk != 0 && !AtSamePos(curPos, stepPos));
}

static inline s32 StepChk(s32 chk, s32 ok) {
    return chk == 0 && ok != 0;
}

s32 abs_i32(s32);
extern u8 g_default_pos_vtable[], g_default_pos_pair[];

static inline u16 CalcSpd(u8 *a, u8 *b) {
    u16 spd = abs_i32(a[4] - b[4]) + abs_i32(a[5] - b[5]);
    spd = spd >> 2;
    if (spd >= 4) {
        spd = 4;
    }
    if (spd <= 2) {
        spd = 2;
    }
    return spd;
}


extern void sim_combat_stand_ground_release_timer(void *);

s32 func_02065db4(void *arg0, void *arg1, void *arg2, void *arg3, s32 arg4) {
    void func_0205bf34(void *);
    void func_02057b10(void *, void *, void *);
    void *func_0205be04(void *, s32);
    void func_020f2bd4(void *, void *);
    s32 func_0211acdc(s32);
    s32 func_020f2bf4(void *, void *);
    s32 func_0205c034(void *, void *, s32, s32, void *, s32);
    void *sim_create_astar_move_action(void *, void *, void *);
    void sim_enqueue_action(void *, void *);
    void board_pos_step_towards(void *, void *, void *, s32 *);
    s32 occ_grid_find_entity_location(void *, void *, void *, u8, u8, u8);
    extern void *data_02155224;

    volatile struct {
        void *p;
        u8 b;
    } base;
    u8 curPos[8];
    volatile s32 speed;
    u8 stepPos[8];
    u8 goalPos[8];
    u8 work1[8];
    u8 work2[8];
    struct {
        void *p;
        u8 b;
    } chk1;
    s32 stepSpeed;
    struct {
        void *p;
        u8 b;
    } chk2;
    struct {
        void *p;
        u8 b;
    } chk3;
    u8 *src = (u8 *)arg2;
    u8 *unitpos;
    u16 dist;
    u16 spd;
    s32 moved;
    s32 ok;
    s32 goalVal;
    s32 same;
    s32 deltaX;

    base.p = g_default_pos_vtable;
    base.b = ((volatile u8 *)g_default_pos_pair)[4];
    if (arg4 == 0) {
        func_0205bf34(work1);
        func_02057b10(work2, (void *)&base, work1);
    }
    func_020f2bd4(curPos, func_0205be04(arg1, 0));
    dist = func_0211acdc(src[4] - curPos[4]) + func_0211acdc(src[5] - curPos[5]);
    speed = 2048;
    if (func_020f2bf4(curPos, arg2) != 0) {
        chk1.p = g_default_pos_vtable;
        chk1.b = base.b;
        if (func_0205c034(arg1, arg2, 0, arg4, &chk1, 0) == 0) {
            return 0;
        }
        sim_enqueue_action(arg0, sim_create_astar_move_action(arg0, arg3, arg2));
        *((u8 *)arg0 + 89) = 0;
        return 1;
    }
    stepSpeed = speed;
    board_pos_step_towards(stepPos, curPos, arg2, &stepSpeed);
    chk2.p = g_default_pos_vtable;
    chk2.b = base.b;
    moved = 1;
    if (SlideChk(func_0205c034(arg1, stepPos, 0, arg4, &chk2, 0), curPos, stepPos) != 0) {
        spd = (u16)(func_0211acdc(stepPos[4] - curPos[4]) + func_0211acdc(stepPos[5] - curPos[5])) >> 2;
        spd = (u16)(spd >= 4 ? 4 : spd);
        spd = (u16)(spd <= 2 ? 2 : spd);
        moved = occ_grid_find_entity_location(data_02155224, arg1, stepPos, spd, 1, 0);
        unitpos = func_0205be04(arg1, 0);
        same = AtSamePos(stepPos, unitpos);
        deltaX = stepPos[4] - src[4];
        if (same) {
            moved = 0;
        }
        if ((u16)(func_0211acdc(deltaX) + func_0211acdc(stepPos[5] - src[5])) >= dist) {
            moved = 0;
        }
    }
    if (moved != 0) {
        sim_enqueue_action(arg0, sim_create_astar_move_action(arg0, arg3, stepPos));
        *((u8 *)arg0 + 89) = (stepPos[4] != src[4]) || (stepPos[5] != src[5]);
        return 1;
    }
    func_020f2bd4(goalPos, arg2);
    chk3.p = g_default_pos_vtable;
    chk3.b = base.b;
    goalVal = func_0205c034(arg1, goalPos, 0, arg4, &chk3, (ok = 1, 0));
    goalVal = (goalVal == 0) & ok;
    if (goalVal != 0) {
        spd = (u16)(func_0211acdc(goalPos[4] - curPos[4]) + func_0211acdc(goalPos[5] - curPos[5])) >> 2;
        spd = (u16)(spd >= 4 ? 4 : spd);
        spd = (u16)(spd <= 2 ? 2 : spd);
        ok = occ_grid_find_entity_location(data_02155224, arg1, goalPos, spd, 1, 0);
        if ((u16)(func_0211acdc(goalPos[4] - src[4]) + func_0211acdc(goalPos[5] - src[5])) >= dist) {
            ok = 0;
        }
    }
    if (ok != 0) {
        sim_enqueue_action(arg0, sim_create_astar_move_action(arg0, arg3, goalPos));
        *((u8 *)arg0 + 89) = (goalPos[4] != src[4]) || (goalPos[5] != src[5]);
        return 1;
    }
    return 0;
}

/* Combat-move command: retarget the current unit ref at COMBAT_MOVE_CMD_UNIT_REF (+36)
 * to newRef, first unregistering a selectable, non-current old unit from its
 * UNIT_POS_LIST when it still lists this command's COMBAT_MOVE_CMD_QUERY_REF (+90).
 * Same execution as the sibling set-query-ref helpers (hold position +40/+96/+100,
 * stand ground +32/+84/+88, patrol +64/+118/+130); those three also clear a trailing
 * u8, which this variant does not. */
void func_02066208(void *command, void *newRef) {
    M2C_UNK unit_pos_list_remove_ref(s32, s32);
    s32 get_selectable_unit_at_queried_pos(s32);
    s32 get_current_ref();
    s32 same_unit_ref(void *, s32);
    s32 pos_list_contains(s32, s32);
    s32 oldUnit;
    s32 oldRefNotCurrent;

    if (same_unit_ref(newRef, command + COMBAT_MOVE_CMD_UNIT_REF) != 0) {
        return;
    }
    if (same_unit_ref(command + COMBAT_MOVE_CMD_UNIT_REF, get_current_ref()) == 0) {
        oldRefNotCurrent = 1;
    } else {
        oldRefNotCurrent = 0;
    }
    if (oldRefNotCurrent != 0) {
        oldUnit = get_selectable_unit_at_queried_pos(command + COMBAT_MOVE_CMD_UNIT_REF);
        if ((oldUnit != 0) && (pos_list_contains(oldUnit + UNIT_POS_LIST, command + COMBAT_MOVE_CMD_QUERY_REF) != 0)) {
            unit_pos_list_remove_ref(oldUnit, command + COMBAT_MOVE_CMD_QUERY_REF);
        }
    }
    M2C_FIELD(command, u8 *, COMBAT_MOVE_CMD_UNIT_REF) = (u8)M2C_FIELD(newRef, u8 *, 0);
    M2C_FIELD(command, u8 *, COMBAT_MOVE_CMD_UNIT_REF + 1) = (u8)M2C_FIELD(newRef, u8 *, 1);
}

/* Save a sim-combat move command: write its fields to the bitstream in order,
 * returning on the first write error and calling the no-op finish hook at the end.
 * Same execution as sim_combat_stand_ground_entity_command_save_state and
 * sim_combat_hold_position_entity_command_slot_12 (different command offsets);
 * sim_patrol_entity_command_save_state uses the same writers and finish hook. */
void sim_combat_move_entity_command_save_state(void *cmd) {
    s32 bitstream_write_two_u8(void *);
    s8 byte24;
    s8 byte84;

    byte24 = (s8)M2C_FIELD(cmd, s32 *, COMBAT_MOVE_SAVE_BYTE24);
    if (bitstream_write_u8(&byte24) != 0) {
        return;
    }
    if (bitstream_write_two_u8(cmd + COMBAT_MOVE_SAVE_SUB_28) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(cmd + COMBAT_MOVE_SAVE_U16_36) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(cmd + COMBAT_MOVE_SAVE_U16_38) != 0) {
        return;
    }
    if (bitstream_write_byte_pair_vec(cmd + COMBAT_MOVE_SAVE_LIST16_40) != 0) {
        return;
    }
    if (bitstream_write_u16(cmd + COMBAT_MOVE_SAVE_U16_64) != 0) {
        return;
    }
    if (bitstream_write_u32(cmd + COMBAT_MOVE_SAVE_U32_68) != 0) {
        return;
    }
    if (bitstream_write_u32(cmd + COMBAT_MOVE_SAVE_U32_72) != 0) {
        return;
    }
    if (bitstream_write_u32(cmd + COMBAT_MOVE_SAVE_U32_76) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(cmd + COMBAT_MOVE_SAVE_U8_80) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(cmd + COMBAT_MOVE_SAVE_U8_81) != 0) {
        return;
    }
    byte84 = (s8)M2C_FIELD(cmd, s32 *, COMBAT_MOVE_SAVE_BYTE84);
    if (bitstream_write_u8(&byte84) != 0) {
        return;
    }
    if (bitstream_write_u8(cmd + COMBAT_MOVE_SAVE_U8_88) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(cmd + COMBAT_MOVE_SAVE_U8_89) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(cmd + COMBAT_MOVE_SAVE_U16_90) != 0) {
        return;
    }
    entity_command_save_finish(cmd);
}

/* Combat-move command LoadState: reads one fixed-layout record from the shared
 * bitstream into the command object, returning at once on the first read error;
 * the signed func_0204b7xx/entity_command_save_finish twin that writes this layout back is
 * sim_combat_move_entity_command_slot_12. NOTE (same execution): no function
 * executes this byte for byte — sim_combat_stand_ground_entity_command_slot_13,
 * sim_combat_hold_position_entity_command_slot_13 and the other slot_NN loaders
 * share the same fail-fast read shape with shifted offsets and different hooks. */
void sim_combat_move_entity_command_slot_13(void *command) {
    s32 bitstream_read_two_u8(s32);
    u8 stagedFirstByte;
    u8 stagedSecondByte;

    if (bitstream_read_u8(&stagedFirstByte) != 0) {
        return;
    }
    M2C_FIELD(command, s32 *, 24) = (s32)stagedFirstByte;
    if (bitstream_read_two_u8(command + 28) != 0) {
        return;
    }
    if (bitstream_read_byte_pair(command + 36) != 0) {
        return;
    }
    if (bitstream_read_byte_pair(command + 38) != 0) {
        return;
    }
    if (bitstream_read_byte_pair_vec(command + 40) != 0) {
        return;
    }
    if (bitstream_read_u16(command + 64) != 0) {
        return;
    }
    if (bitstream_read_u32(command + 68) != 0) {
        return;
    }
    if (bitstream_read_u32(command + 72) != 0) {
        return;
    }
    if (bitstream_read_u32(command + 76) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(command + 80) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(command + 81) != 0) {
        return;
    }
    if (bitstream_read_u8(&stagedSecondByte) != 0) {
        return;
    }
    M2C_FIELD(command, s32 *, 84) = (s32)stagedSecondByte;
    if (bitstream_read_u8(command + 88) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(command + 89) != 0) {
        return;
    }
    if (bitstream_read_byte_pair(command + 90) != 0) {
        return;
    }
    entity_command_load_finish(command);
}

/* Combat-move entity command vtable slot 04: return the address of the command's
 * current unit ref (COMBAT_MOVE_CMD_UNIT_REF), the pair the command retargets.
 * NOTE (same execution): the hold-position (+40), stand-ground (+32), patrol (+64)
 * and attack slot_04 getters are this same one-line address getter for their own
 * target ref field; only the offset differs. */
s32 sim_combat_move_entity_command_get_unit_ref(s32 command) {
    return command + COMBAT_MOVE_CMD_UNIT_REF;
}

/* Vtable slot 02 (enabled/availability query) of the combat-move entity command:
 * the command has no disabled state, so it always reports 1 (enabled).
 * SAME EXECUTION: sim_combat_stand_ground_entity_command_is_enabled (alias of
 * sim_combat_stand_ground_entity_command_slot_02 in main_0206741C.c),
 * sim_patrol_entity_command_slot_02 (main_020718D4.c),
 * sim_combat_hold_position_entity_command_is_enabled and
 * sim_attack_entity_command_is_enabled are byte-identical one-line getters that
 * answer 1; sim_assist_structure_entity_command_slot_02 answers 0 instead. */
s32 sim_combat_move_entity_command_is_enabled(void) {
    return 1;
}

/* Build a stand-ground combat command: install its vtable, zero the embedded
 * timer/state/pair-vector block, copy the current-ref board tiles into the two
 * target pairs, start the repeating timer and seed the next-action tick with a
 * small random jitter. SAME EXECUTION as sim_combat_hold_position_construct and
 * the move-command constructor (different vtables, state words and RNG ids). */
void *sim_combat_stand_ground_entity_command_construct(void *command) {
    void entity_command_base_init(void *, s32);
    s32 get_current_ref(void);
    void pair_vec_init(void *, s32);
    void sim_combat_stand_ground_start_timer(void *);
    void entity_ref_list_reset_count(void *);
    s32 rng_get_context(void);
    s32 rng_next_scaled(s32, void *, s32, s32);
    extern M2C_UNK g_combat_stand_ground_vtable;
    extern M2C_UNK g_stand_ground_rng_state;
    Vec2b *pair;
    s32 delayJitter;

    entity_command_base_init(command, 4);
    M2C_FIELD(command, M2C_UNK **, STAND_GROUND_CMD_VTABLE) = &g_combat_stand_ground_vtable;
    M2C_FIELD(command, s32 *, STAND_GROUND_CMD_TIMER) = 0;
    M2C_FIELD(command, s32 *, STAND_GROUND_CMD_STATE) = 4;

    pair = (Vec2b *)get_current_ref();
    *(Vec2b *)((u8 *)command + STAND_GROUND_CMD_TARGET) = *pair;

    pair = (Vec2b *)get_current_ref();
    *(Vec2b *)((u8 *)command + STAND_GROUND_CMD_TARGET_X) = *pair;

    pair_vec_init((u8 *)command + STAND_GROUND_CMD_PAIR_VEC, 1);

    M2C_FIELD(command, s16 *, STAND_GROUND_CMD_U16_60) = 0;
    M2C_FIELD(command, s32 *, STAND_GROUND_CMD_FRAME) = 0;
    M2C_FIELD(command, s32 *, STAND_GROUND_CMD_U32_68) = 0;
    M2C_FIELD(command, s8 *, STAND_GROUND_CMD_EXPLICIT) = 0;
    M2C_FIELD(command, s8 *, STAND_GROUND_CMD_MOVE_FLAG) = 0;
    M2C_FIELD(command, s32 *, STAND_GROUND_CMD_ACT_STATE) = 4;

    pair = (Vec2b *)get_current_ref();
    *(Vec2b *)((u8 *)command + STAND_GROUND_CMD_PAIR_C) = *pair;

    pair = (Vec2b *)get_current_ref();
    *(Vec2b *)((u8 *)command + STAND_GROUND_CMD_PAIR_D) = *pair;
    M2C_FIELD(command, s8 *, STAND_GROUND_CMD_U8_88) = 0;

    sim_combat_stand_ground_start_timer(command);
    entity_ref_list_reset_count((u8 *)command + STAND_GROUND_CMD_PAIR_VEC);

    delayJitter = rng_get_context();
    delayJitter = rng_next_scaled(delayJitter, &g_stand_ground_rng_state, 62, 10);
    M2C_FIELD(command, s32 *, STAND_GROUND_CMD_NEXT_TICK) = M2C_FIELD(command, s32 *, STAND_GROUND_CMD_FRAME) + 30 + delayJitter;

    return command;
}

/* Stand-ground combat command's non-freeing destructor (vtable slot 6): reinstall
 * the stand-ground vtable, release the repeating-timer handle, destroy the embedded
 * pair vector and run the base command release, leaving the caller to free the block.
 * NOTE (same execution): sim_combat_hold_position_entity_command_slot_06 runs the same
 * release chain with its own vtable and COMBAT_HOLD_PAIR_VEC offset; both slot-6
 * destructors omit the effect_free that their slot-7 twins (including
 * sim_combat_stand_ground_entity_command_slot_07) perform. */
M2C_UNK **sim_combat_stand_ground_entity_command_slot_06(M2C_UNK **command) {
    M2C_UNK array_entity_ref_slot_00(void *);
    M2C_UNK entity_command_base_release(M2C_UNK **);
    extern M2C_UNK g_combat_stand_ground_vtable;
    *command = &g_combat_stand_ground_vtable;
    sim_combat_stand_ground_release_timer(command);
    array_entity_ref_slot_00((void *)((s8 *)command + STAND_GROUND_CMD_PAIR_VEC));
    entity_command_base_release(command);
    return command;
}

/* Stand-ground combat command's deleting destructor (vtable slot +28): restore
 * the stand-ground vtable, release the repeating-timer handle, destroy the
 * embedded pair vector, run the base command release and finally free the
 * command block with effect_free.
 * NOTE (same execution): sim_combat_hold_position_entity_command_slot_07 and
 * sim_patrol_entity_command_slot_07 run the same release-then-free skeleton with
 * different vtables and array offsets; sim_combat_stand_ground_entity_command_slot_06
 * is this teardown without the final effect_free. */
M2C_UNK **sim_combat_stand_ground_entity_command_slot_07(M2C_UNK **command) {
    void sim_combat_stand_ground_release_timer(void *);
    M2C_UNK entity_command_base_release(M2C_UNK **);
    M2C_UNK array_entity_ref_slot_00(void *);
    extern M2C_UNK g_combat_stand_ground_vtable;
    *command = &g_combat_stand_ground_vtable;
    sim_combat_stand_ground_release_timer(command);
    array_entity_ref_slot_00((void *)((s8 *)command + STAND_GROUND_CMD_PAIR_VEC));
    entity_command_base_release(command);
    effect_free(command);
    return command;
}

/* Register the stand-ground command's periodic retarget listener once, storing its
 * handle at STAND_GROUND_CMD_TIMER; the kind-55 callback sim_combat_stand_ground_timer_event_handler forwards each
 * event to sim_combat_stand_ground_process_timer.
 * NOTE (same execution): sim_combat_start_timer, shop_menu_start_timer and
 * field_map_effect_start_palette_task guard and register their own listeners the
 * same way, with different callbacks, owner tags and source-line ids. */
void sim_combat_stand_ground_start_timer(void *command) {
    extern M2C_UNK g_stand_ground_rng_state;  /* listener owner tag + command RNG state */
    extern M2C_UNK sim_combat_stand_ground_timer_event_handler;             /* stand-ground timer event dispatch */

    if (M2C_FIELD(command, s32 *, STAND_GROUND_CMD_TIMER) != 0) {
        return;
    }
    M2C_FIELD(command, s32 *, STAND_GROUND_CMD_TIMER) = register_event_listener(
        STAND_GROUND_TIMER_EVT_KIND, &sim_combat_stand_ground_timer_event_handler, command,
        &g_stand_ground_rng_state, STAND_GROUND_TIMER_REG_LINE);
}

/* Release the stand-ground command's repeating-timer handle: if the handle at
 * STAND_GROUND_CMD_TIMER is non-null, flag it for release and clear the slot.
 * NOTE (same execution): func_02082510, sim_combat_hold_position_release_timer,
 * shop_menu_release_timer and event_handler_cancel are byte-identical — same
 * null-test/bail-and-clear shape and the same ref_handle_mark_release_value callee. */
void sim_combat_stand_ground_release_timer(void *command) {
    M2C_UNK ref_handle_mark_release_value();
    if (M2C_FIELD(command, s32 *, STAND_GROUND_CMD_TIMER) == 0) {
        return;
    }
    ref_handle_mark_release_value();
    M2C_FIELD(command, s32 *, STAND_GROUND_CMD_TIMER) = 0;
}

void sim_combat_stand_ground_timer_event_handler(M2C_UNK owner, void *event) {
    void sim_combat_stand_ground_process_timer(M2C_UNK, void *);

    /* Kind-55 stand-ground timer listener: ignore every other menu event, then
     * forward the owning command and the event's +24 payload to the periodic
     * retarget check. NOTE (same execution): byte-identical to
     * shop_menu_on_timer_event and sim_combat_hold_position_on_timer_event —
     * same kind gate and +24 forward, different process-timer callee. */
    if (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) != STAND_GROUND_TIMER_EVT_KIND) {
        return;
    }
    sim_combat_stand_ground_process_timer(owner, event + MENU_EVT_COMMAND);
}

void sim_combat_stand_ground_process_timer(M2C_UNK cmd, void *eventRef) {
    s32 can_actor_attack_ref(s32, void *, s32);
    s32 get_selected_unit(s32);
    s32 get_current_ref();
    s32 same_unit_ref(void *, s32);
    s32 actorEntity;
    u8 *currentRef;

    /* Timer-driven retarget check for the stand-ground combat command: refresh the
     * stored current-ref pair when the event ref matches either pair, then, while
     * still acquiring and with a matching target ref, mark the chosen target as
     * kept (outcome 1) when the actor can attack it.
     * NOTE (same execution): sim_combat_hold_position_process_timer,
     * sim_patrol_entity_command_retarget and shop_menu_process_timer (ShopMenu_ProcessTimer)
     * run the same acquire/confirm sequence with different field offsets. */
    actorEntity = get_selected_unit(cmd + STAND_GROUND_CMD_PAIR_C);
    if (actorEntity == 0) {
        return;
    }
    if ((same_unit_ref(eventRef, cmd + STAND_GROUND_CMD_PAIR_D) != 0) || (same_unit_ref(eventRef, cmd + STAND_GROUND_CMD_PAIR_C) != 0)) {
        get_selected_unit(cmd + STAND_GROUND_CMD_PAIR_D);
        currentRef = (u8 *)get_current_ref();
        *((u8 *)cmd + STAND_GROUND_CMD_PAIR_D) = currentRef[0];
        *((u8 *)cmd + STAND_GROUND_CMD_PAIR_D + 1) = currentRef[1];
    }
    if (*(s32 *)((u8 *)cmd + STAND_GROUND_CMD_OUTCOME) == 1) {
        return;
    }
    if (same_unit_ref((u8 *)cmd + STAND_GROUND_CMD_TARGET, (s32)eventRef) == 0) {
        return;
    }
    if (get_selected_unit(cmd + STAND_GROUND_CMD_PAIR_C) == 0) {
        return;
    }
    if (get_selected_unit(cmd + STAND_GROUND_CMD_TARGET) == 0) {
        return;
    }
    if (can_actor_attack_ref(actorEntity, (u8 *)cmd + STAND_GROUND_CMD_TARGET, 255) != 0) {
        *(s32 *)((u8 *)cmd + STAND_GROUND_CMD_OUTCOME) = 1;
    }
}

/* Vtable slot 03 (IsAttacking) of the stand-ground combat command: report 1 while the
 * state machine at STAND_GROUND_CMD_STATE is in the follow-attack state
 * (STAND_GROUND_ST_ATTACK), 0 in every other state. NOTE (same execution):
 * sim_combat_move_entity_command_slot_03 tests the same single active state at a
 * different offset; sim_combat_hold_position_is_attacking and
 * sim_patrol_entity_command_slot_03 instead accept a pair of active states. */
s32 sim_combat_stand_ground_is_attacking(void *command) {
    if (M2C_FIELD(command, s32 *, STAND_GROUND_CMD_STATE) == STAND_GROUND_ST_ATTACK) {
        return 1;
    }
    return 0;
}

/* Vtable slot 05 of the stand-ground combat command: an intentionally empty no-op
 * hook (the original's removed/optional override).
 * SAME EXECUTION as every other empty vtable stub
 * (sim_combat_hold_position_entity_command_slot_05, tracking_effect_slot_05,
 * hot_wire_effect_slot_05, earth_quake_effect_slot_05,
 * crab_swarm_animation_slot_00, draw_box_effect_noop_slot_03): a bare `bx lr`. */
void sim_combat_stand_ground_entity_command_slot_05(void) {
}

/* Stand-ground combat command vtable slot 8: copy the entity's board cursor pair
 * (SIM_ENT_CURSOR_PAIR) into the command's third current-ref pair
 * (STAND_GROUND_CMD_PAIR_C), then check for a selected unit at that pair. If there
 * is none, park the command in terminal state 2; otherwise release the entity's
 * command and reset the state/outcome word to 0. No byte-identical twin, but the
 * selected-unit-at-pair check is shared with sim_combat_stand_ground_follow_attack
 * and the release tail with sim_stop_entity_command_slot_08 /
 * sim_freeze_entity_command_slot_08. */
void sim_combat_stand_ground_entity_command_slot_08(void *command, void *entity) {
    M2C_UNK entity_release_command(void *);
    s32 stand_ground_selected_unit_exists_at(void *, s32);
    M2C_FIELD(command, u8 *, STAND_GROUND_CMD_PAIR_C) = (u8)M2C_FIELD(entity, u8 *, SIM_ENT_CURSOR_PAIR);
    M2C_FIELD(command, u8 *, STAND_GROUND_CMD_PAIR_C + 1) = (u8)M2C_FIELD(entity, u8 *, SIM_ENT_CURSOR_PAIR + 1);
    if (stand_ground_selected_unit_exists_at(command, command + STAND_GROUND_CMD_PAIR_C) == 0) {
        M2C_FIELD(command, s32 *, STAND_GROUND_CMD_OUTCOME) = 2;
        return;
    }
    entity_release_command(entity);
    M2C_FIELD(command, s32 *, STAND_GROUND_CMD_OUTCOME) = 0;
}

#pragma cplusplus on
/*
 * Per-entity "stand ground" command step for the combat simulation. Reacquires
 * the paired unit, runs/validates the pending action list and advances the
 * command state word (+28), dispatching a wander or combat sub-handler per
 * state (2/3 are terminal). Same execution as
 * sim_combat_move_entity_command_slot_09 and sim_patrol_entity_command_slot_09
 * (they differ only in command-struct offsets and sub-handlers).
 */
extern "C" void sim_combat_stand_ground_entity_command_slot_09(void *command, M2C_UNK unit) {
    M2C_UNK sim_combat_stand_ground_select_target(void *, M2C_UNK);
    M2C_UNK sim_combat_stand_ground_wander_step(void *, M2C_UNK);
    M2C_UNK func_02067278(void *, M2C_UNK);
    M2C_UNK sim_combat_stand_ground_follow_attack(void *, M2C_UNK);
    s32 sim_command_find_action_by_id(void *, M2C_UNK);
    M2C_UNK sim_entity_command_prune_entity_listeners(void *, M2C_UNK);
    s32 entity_command_all_listeners_flagged();
    M2C_UNK entity_command_listeners_release_all(void *);
    s32 get_selected_unit(s32);
    s32 get_selectable_unit_at_queried_pos(s32);
    s32 get_current_ref();
    s32 same_unit_ref(void *, s32);
    s32 pos_list_contains(s32, s32);
    M2C_UNK unit_pos_list_remove_ref(s32, s32);

    struct C66854V {
        virtual void a();
        virtual void b();
        virtual void c();
        virtual void d();
        virtual void e();
        virtual void f();
        virtual void g();
        virtual void h();
        virtual void i();
        virtual void j();
        virtual void k();
        virtual s32 m11(M2C_UNK);
    };

    s32 queriedUnit;
    s32 needsTarget;
    u32 state;

    if (get_selected_unit((s32)command + 84) == 0) {
        M2C_FIELD(command, volatile u32 *, 28) = 3;
    }
    if (((struct C66854V *)command)->m11(unit) != 0) {
        return;
    }
    M2C_FIELD(command, s32 *, 64)++;
    if (M2C_FIELD(command, u8 *, 76) != 0) {
        if (same_unit_ref((u8 *)command + 34, get_current_ref()) == 0) {
            needsTarget = 1;
        } else {
            needsTarget = 0;
        }
        if (needsTarget != 0) {
            sim_combat_stand_ground_select_target(command, unit);
        }
    }
    func_02067278(command, unit);
    sim_entity_command_prune_entity_listeners(command, unit);
    if (((s32 (*)(void *, M2C_UNK))entity_command_all_listeners_flagged)(command, unit) == 0) {
        return;
    }
    entity_command_listeners_release_all(command);
    if (M2C_FIELD(command, volatile u32 *, 28) == 3) {
        queriedUnit = get_selectable_unit_at_queried_pos((s32)command + 32);
        if (queriedUnit != 0 && pos_list_contains(queriedUnit + 460, (s32)command + 84) != 0) {
            unit_pos_list_remove_ref(queriedUnit, (s32)command + 84);
        }
        M2C_FIELD(command, volatile u32 *, 28) = 2;
        return;
    }
    if (M2C_FIELD(command, u8 *, 77) != 0) {
        if (sim_command_find_action_by_id(command, 8) != 0) {
            return;
        }
        if (sim_command_find_action_by_id(command, 0) != 0) {
            return;
        }
        M2C_FIELD(command, volatile u32 *, 28) = 0;
        M2C_FIELD(command, u8 *, 77) = 0;
        M2C_FIELD(command, s32 *, 80) = 4;
        return;
    }
    state = M2C_FIELD(command, s32 *, 28);
    switch (state) {
    default:
        break;
    case 0:
        sim_combat_stand_ground_wander_step(command, unit);
        return;
    case 1:
        sim_combat_stand_ground_follow_attack(command, unit);
        return;
    case 2:
        return;
    case 3:
        return;
    }
}
/* Likely name: UpdateInterrupt.  Stand-ground combat command update: force the
 * state word at +28 to 3 (idle/complete) while it is below 2, then require every
 * listener to accept the event before forwarding it to the command object's
 * virtual handler m11; returns 1 only when both pass.
 * NOTE (same execution): this is the stand-ground member of the
 * *_entity_command_slot_10 family (combat move / hold position, patrol, construct,
 * produce unit, repair structure, research upgrade).  All share the same
 * listener-accept / virtual-dispatch skeleton, differing only in the state-field
 * offset and the forced state value. */
extern "C" s32 sim_combat_stand_ground_entity_command_slot_10(void *self, M2C_UNK event) {
    s32 entity_command_all_listeners_accept(void *, M2C_UNK);
    struct C669E0V {
        virtual void a();
        virtual void b();
        virtual void c();
        virtual void d();
        virtual void e();
        virtual void f();
        virtual void g();
        virtual void h();
        virtual void i();
        virtual void j();
        virtual void k();
        virtual s32 m11(M2C_UNK);
    };
    struct C669E0V *obj = (struct C669E0V *)self;

    if (((s32 *)self)[7] < 2)
        ((s32 *)self)[7] = 3;
    if (entity_command_all_listeners_accept(self, event) != 0) {
        if (obj->m11(event) != 0)
            return 1;
    }
    return 0;
}
#pragma cplusplus off
/* Stand-ground combat command vtable slot 11: report completion (1) only when every
 * listener flags the entity and the command's state word has reached the terminal
 * DONE state; otherwise return 0. SAME EXECUTION as
 * sim_patrol_entity_command_slot_11 (state at +32, value 4) and
 * sim_combat_hold_position_entity_command_slot_11 (state at +28, value 5) — the same
 * all-listeners-flagged / terminal-state query with different offsets and values. */
s32 sim_combat_stand_ground_entity_command_slot_11(void *command) {
    s32 entity_command_all_listeners_flagged();
    if ((entity_command_all_listeners_flagged() != 0) && (M2C_FIELD(command, s32 *, STAND_GROUND_CMD_STATE) == STAND_GROUND_ST_DONE)) {
        return 1;
    }
    return 0;
}

/* Save a stand-ground combat command: serialize its fields into the shared
 * bitstream in fail-fast order (staging the +28/+80 s32 fields as s8 stack bytes)
 * and call the no-op finish hook entity_command_save_finish. SAME EXECUTION as
 * sim_combat_move_entity_command_save_state and
 * sim_combat_hold_position_entity_command_slot_12 (same writer chain, shifted
 * command offsets); sim_patrol_entity_command_save_state uses the same writers. */
void sim_combat_stand_ground_entity_command_save_state(void *cmd) {
    s32 bitstream_write_byte_pair(void *);
    s32 bitstream_write_byte_pair_vec(void *);
    s32 bitstream_write_u8(s8 *);
    s32 bitstream_write_u8_alt(void *);
    s32 bitstream_write_u16(void *);
    s32 bitstream_write_u32(void *);
    M2C_UNK entity_command_save_finish(void *);
    s8 stateByte;
    s8 field80Byte;

    stateByte = (s8)M2C_FIELD(cmd, s32 *, COMBAT_STAND_SAVE_STATE);
    if (bitstream_write_u8(&stateByte) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(cmd + COMBAT_STAND_SAVE_PAIR32) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(cmd + COMBAT_STAND_SAVE_PAIR34) != 0) {
        return;
    }
    if (bitstream_write_byte_pair_vec(cmd + COMBAT_STAND_SAVE_LIST16_36) != 0) {
        return;
    }
    if (bitstream_write_u16(cmd + COMBAT_STAND_SAVE_U16_60) != 0) {
        return;
    }
    if (bitstream_write_u32(cmd + COMBAT_STAND_SAVE_U32_64) != 0) {
        return;
    }
    if (bitstream_write_u32(cmd + COMBAT_STAND_SAVE_U32_68) != 0) {
        return;
    }
    if (bitstream_write_u32(cmd + COMBAT_STAND_SAVE_U32_72) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(cmd + COMBAT_STAND_SAVE_U8_76) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(cmd + COMBAT_STAND_SAVE_U8_77) != 0) {
        return;
    }
    field80Byte = (s8)M2C_FIELD(cmd, s32 *, COMBAT_STAND_SAVE_BYTE80);
    if (bitstream_write_u8(&field80Byte) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(cmd + COMBAT_STAND_SAVE_PAIR84) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(cmd + COMBAT_STAND_SAVE_PAIR86) != 0) {
        return;
    }
    if (bitstream_write_u8(cmd + COMBAT_STAND_SAVE_U8_88) != 0) {
        return;
    }
    entity_command_save_finish(cmd);
}

/* Load a stand-ground combat command: read its fields from the shared bitstream
 * into the command object in fail-fast order, staging the +28/+80 fields through
 * u8 stack bytes, then call the no-op finish hook entity_command_load_finish. Read/write twin
 * of sim_combat_stand_ground_entity_command_save_state. SAME EXECUTION as
 * sim_combat_move_entity_command_slot_13 and the other slot_13 readers (same
 * fail-fast read chain with shifted offsets and different finish hooks). */
void sim_combat_stand_ground_entity_command_slot_13(void *cmd) {
    s32 bitstream_read_byte_pair(void *);
    s32 bitstream_read_byte_pair_vec(void *);
    s32 bitstream_read_u8(u8 *);
    s32 bitstream_read_u8_alt(void *);
    s32 bitstream_read_u16(void *);
    s32 bitstream_read_u32(void *);
    M2C_UNK entity_command_load_finish(void *);
    u8 stateByte;
    u8 field80Byte;

    if (bitstream_read_u8(&stateByte) != 0) {
        return;
    }
    M2C_FIELD(cmd, s32 *, 28) = (s32)stateByte;
    if (bitstream_read_byte_pair(cmd + 32) != 0) {
        return;
    }
    if (bitstream_read_byte_pair(cmd + 34) != 0) {
        return;
    }
    if (bitstream_read_byte_pair_vec(cmd + 36) != 0) {
        return;
    }
    if (bitstream_read_u16(cmd + 60) != 0) {
        return;
    }
    if (bitstream_read_u32(cmd + 64) != 0) {
        return;
    }
    if (bitstream_read_u32(cmd + 68) != 0) {
        return;
    }
    if (bitstream_read_u32(cmd + 72) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(cmd + 76) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(cmd + 77) != 0) {
        return;
    }
    if (bitstream_read_u8(&field80Byte) != 0) {
        return;
    }
    M2C_FIELD(cmd, s32 *, 80) = (s32)field80Byte;
    if (bitstream_read_byte_pair(cmd + 84) != 0) {
        return;
    }
    if (bitstream_read_byte_pair(cmd + 86) != 0) {
        return;
    }
    if (bitstream_read_u8(cmd + 88) != 0) {
        return;
    }
    entity_command_load_finish(cmd);
}

/* Vtable slot 01 of the stand-ground combat command: tail-call the combat
 * target-picking routine so the command (re)selects its target. The virtual
 * call's arguments, including `this`, pass through untouched in the argument
 * registers.
 * NOTE (same execution): same one-instruction tail-call thunk shape as
 * sim_combat_move_entity_command_slot_01 (which forwards to sim_combat_move_pick_target),
 * sim_combat_hold_position_finish_action and sim_patrol_entity_command_slot_01;
 * only the callee differs. No other function shares this function's exact execution. */
void sim_combat_stand_ground_entity_command_slot_01(void) {
    M2C_UNK sim_combat_stand_ground_pick_target();
    sim_combat_stand_ground_pick_target();
}

void sim_combat_stand_ground_entity_command_slot_00(void *command, s32 eventId, M2C_UNK action) {
    s32 entity_info_has_target();
    s32 sim_combat_stand_ground_command_mark_action_triggered(void *, M2C_UNK, M2C_UNK);
    M2C_UNK func_020676e0(void *, M2C_UNK);
    M2C_UNK sim_combat_stand_ground_set_target_ref(void *, s32);
    s32 get_selected_unit(s32);
    s32 targetEntity;
    u8 retryCount;

    /* Stand-ground combat command vtable slot 0 (event dispatcher). ACTION forwards
     * the incoming action to func_020676e0. TICK is the periodic acquire/retarget
     * step: with an actor at PAIR_C, a queried entity that has a target and a unit
     * selected at TARGET, once the 8-bit counter at U8_88 has passed 2 and PAIR_C
     * is not in the target's UNIT_POS_LIST, copy TARGET into PAIR_D, reselect the
     * current ref and start a pending action, clearing OUTCOME if none starts.
     * SAME EXECUTION: this retarget block is inlined into
     * sim_combat_hold_position_entity_command_slot_00 and
     * sim_patrol_entity_command_slot_00 with different field offsets, retarget
     * helpers and outcome codes. */
    switch (eventId) {
    case STAND_GROUND_EVT_TICK:
        if (get_selected_unit(command + STAND_GROUND_CMD_PAIR_C) == 0) {
            return;
        }
        if (entity_info_has_target() == 0) {
            return;
        }
        targetEntity = get_selected_unit(command + STAND_GROUND_CMD_TARGET);
        if (targetEntity == 0) {
            return;
        }
        retryCount = M2C_FIELD(command, u8 *, STAND_GROUND_CMD_U8_88);
        M2C_FIELD(command, u8 *, STAND_GROUND_CMD_U8_88) = retryCount + 1;
        retryCount = M2C_FIELD(command, u8 *, STAND_GROUND_CMD_U8_88) & 255;
        if ((u32)retryCount < 3U) {
            return;
        }
        if (pos_list_contains(targetEntity + UNIT_POS_LIST, command + STAND_GROUND_CMD_PAIR_C) != 0) {
            return;
        }
        M2C_FIELD(command, u8 *, STAND_GROUND_CMD_PAIR_D) = (u8)M2C_FIELD(command, u8 *, STAND_GROUND_CMD_TARGET);
        M2C_FIELD(command, u8 *, STAND_GROUND_CMD_PAIR_D + 1) = (u8)M2C_FIELD(command, u8 *, STAND_GROUND_CMD_TARGET + 1);
        sim_combat_stand_ground_set_target_ref(command, get_current_ref());
        if (sim_combat_stand_ground_command_mark_action_triggered(command, 0, 0) == 0) {
            M2C_FIELD(command, s32 *, STAND_GROUND_CMD_OUTCOME) = 0;
        }
        return;
    case STAND_GROUND_EVT_ACTION:
        func_020676e0(command, action);
        return;
    }
}
