/* 13 functions from 0x02062788 to 0x02063694 (main), found by ds-decomp. */
/* Turn/action state machine for a battle unit: target selection, item use, attack animation and death handling (states 0 through 6). */
#include "common.h"

#pragma cplusplus on
struct C020629fcV {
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
    virtual s32 m11(void *arg);
};
#pragma cplusplus off

/* Timer-driven target confirmation for the hold-position combat command: refresh the
 * current-ref pairs at +96/+98, and while in the acquire state with a changed self or
 * target ref, start an attack if the target at +40 is valid and within range.
 * NOTE (same execution): sim_patrol_entity_command_retarget, shop_menu_process_timer
 * (ShopMenu_ProcessTimer) and sim_combat_stand_ground_process_timer run this same acquire/confirm
 * sequence with different field offsets. */
void sim_combat_hold_position_process_timer(void *self, void *eventRef) {
    s32 can_actor_attack_ref(s32, void *, s32);
    s32 sim_combat_hold_command_mark_action_triggered(void *, s32, s32);
    s32 get_selected_unit(s32);
    u8 *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    s32 selfRefChanged;
    s32 actorEntity;
    u8 *currentRef;
    s32 targetRefChanged;

    actorEntity = get_selected_unit((s32)((u8 *)self + COMBAT_HOLD_PAIR_C));
    if (actorEntity == 0) {
        return;
    }
    if (same_unit_ref(eventRef, (u8 *)self + COMBAT_HOLD_PAIR_D) != 0 || same_unit_ref(eventRef, (u8 *)self + COMBAT_HOLD_PAIR_C) != 0) {
        get_selected_unit((s32)((u8 *)self + COMBAT_HOLD_PAIR_D));
        currentRef = get_current_ref();
        *((u8 *)self + COMBAT_HOLD_PAIR_D) = currentRef[0];
        *((u8 *)self + COMBAT_HOLD_PAIR_D + 1) = currentRef[1];
    }
    if (*(s32 *)((u8 *)self + COMBAT_HOLD_STATE_28) == COMBAT_HOLD_ST_ATTACK) {
        return;
    }
    if (*(s32 *)((u8 *)self + COMBAT_HOLD_STATE_28) != COMBAT_HOLD_ST_ACQUIRE) {
        return;
    }
    selfRefChanged = same_unit_ref((u8 *)self + COMBAT_HOLD_PAIR_C, eventRef);
    targetRefChanged = same_unit_ref((u8 *)self + COMBAT_HOLD_PAIR_A, eventRef);
    if ((selfRefChanged == 0) && (targetRefChanged == 0)) {
        return;
    }
    if (get_selected_unit((s32)((u8 *)self + COMBAT_HOLD_PAIR_C)) == 0) {
        return;
    }
    if (get_selected_unit((s32)((u8 *)self + COMBAT_HOLD_PAIR_A)) == 0) {
        return;
    }
    if (can_actor_attack_ref(actorEntity, (u8 *)self + COMBAT_HOLD_PAIR_A, 255) == 0) {
        return;
    }
    if (sim_combat_hold_command_mark_action_triggered(self, 8, 7) == 0) {
        *(s32 *)((u8 *)self + COMBAT_HOLD_STATE_28) = COMBAT_HOLD_ST_ATTACK;
    }
}

/* Vtable slot 03 (IsAttacking) of the hold-position combat command: reports 1 while the
 * command's state machine at COMBAT_HOLD_STATE_28 is acquiring a target or attacking
 * (COMBAT_HOLD_ST_ACQUIRE / COMBAT_HOLD_ST_ATTACK), and 0 in every other state.
 * NOTE (same execution): sim_patrol_entity_command_slot_03 runs this same state-pair test
 * at its own field offset; sim_combat_stand_ground_is_attacking and
 * sim_combat_move_entity_command_slot_03 test a single active state, while
 * sim_attack_entity_command_is_attacking is the always-1 variant of this slot. */
s32 sim_combat_hold_position_is_attacking(void *command) {
    s32 state;
    s32 isAttacking;

    state = M2C_FIELD(command, s32 *, COMBAT_HOLD_STATE_28);
    isAttacking = 1;
    if ((state != COMBAT_HOLD_ST_ACQUIRE) && (state != COMBAT_HOLD_ST_ATTACK)) {
        isAttacking = 0;
    }
    return isAttacking;
}

/* Vtable slot 05 of the hold-position combat command: an intentionally empty no-op
 * hook (the original's removed/optional override).
 * SAME EXECUTION as every other empty vtable stub (tracking_effect_slot_05,
 * hot_wire_effect_slot_05, earth_quake_effect_slot_05,
 * crab_swarm_animation_slot_00, draw_box_effect_noop_slot_03): a bare `bx lr`. */
void sim_combat_hold_position_entity_command_slot_05(void) {
}

/* Hold-position combat command: check whether a candidate target is a valid,
 * reachable attack target.  An unresolved target is rejected (state 5); otherwise
 * its tile reference is copied into the unit's current pair and the target is
 * accepted (state 3) when the unit is at the board origin, the target sits on an
 * attack-allowed tile (kind 7..19), or it already shares the unit's board pos.
 * The 7..19 tile-kind switch is the SAME inlined check used in states 1/3/4 of
 * sim_combat_unit_run_state_machine and in sim_patrol_entity_command_slot_08 /
 * shop_menu_begin_attack_selection.
 */
void sim_combat_hold_position_check_attack_range(s32 combatUnit, s32 targetEntity) {
    s32 sim_unit_id_is_valid(s32, s32);
    void init_byte_board_pos(void *, s32, s32);
    void *get_unit_board_pos(s32, s32);
    u8 originPosStorage[8];
    s32 inRange;
    u8 *unit = (u8 *)combatUnit, *target = (u8 *)targetEntity, *originPos;
    void *targetBoardPos;

    if (sim_unit_id_is_valid(combatUnit, targetEntity + SIM_ACTOR_TILE_REF) == 0) {
        *(s32 *)(unit + 28) = 5;
        return;
    }
    unit[96] = target[SIM_ACTOR_TILE_REF];
    unit[97] = target[SIM_ACTOR_TILE_REF + 1];
    init_byte_board_pos(originPosStorage, 0, 0);
    originPos = originPosStorage;
    inRange = (unit[36] == originPos[BOARD_POS_TILE_X]) ? 1 : 0;
    if (inRange != 0) {
        inRange = (unit[37] == originPos[BOARD_POS_TILE_Y]) ? 1 : 0;
    }
    if (inRange == 0) {
        switch (*(u8 *)(*(u32 *)(*(u32 *)(target + 352) + 8) + 92)) {
        SIM_ATTACK_TILE_KIND_CASES
            inRange = 1;
            break;
        default:
            inRange = 0;
            break;
        }
    }
    if (inRange) {
        targetBoardPos = get_unit_board_pos(targetEntity, 0);
        unit[36] = ((u8 *)targetBoardPos)[BOARD_POS_TILE_X];
        unit[37] = ((u8 *)targetBoardPos)[BOARD_POS_TILE_Y];
        *(s32 *)(unit + 28) = 3;
        return;
    }
    targetBoardPos = get_unit_board_pos(targetEntity, 0);
    if (((u8 *)targetBoardPos)[BOARD_POS_TILE_X] == unit[36] && ((u8 *)targetBoardPos)[BOARD_POS_TILE_Y] == unit[37])
        *(s32 *)(unit + 28) = 3;
    else
        *(s32 *)(unit + 28) = 0;
}

#pragma cplusplus on
/* Runs one combat unit's per-frame action state machine (states 0..6): resolves the
 * unit/target pair, ticks timers, handles the interrupt/death path, then dispatches
 * on the state (0 approach, 1 acquire target, 2 attack, 3 item use, 4 attack wait,
 * 5/6 finished).  The "tile kind in 7..19" switch below is the SAME execution
 * repeated in states 1, 3 and 4 - the original inlined it at each call site.
 * Field offsets: +28 state, +40 target pair, +42 candidate pair, +48 entry array,
 * +52 entry count, +70 retry counter, +72 frame tick, +80 wait start,
 * +84 next-action tick, +88 candidate flag, +89 animation trigger,
 * +92 requested state, +96 current pair.
 */
extern "C" void sim_combat_unit_run_state_machine(struct C020629fcV *self, void *other) {
    s32 get_selected_unit(s32);
    u8 *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    void sim_combat_unit_select_target(void *, void *);
    void func_02063694(void *, void *);
    void sim_entity_command_prune_entity_listeners(void *, void *);
    s32 entity_command_all_listeners_flagged(void *, void *);
    void entity_command_listeners_release_all(void *);
    void *get_selectable_unit_at_queried_pos(void *);
    s32 pos_list_contains(void *, void *);
    void unit_pos_list_remove_ref(void *, void *);
    void *sim_command_find_action_by_id(void *, s32);
    void sim_combat_unit_approach_target(void *, void *);
    s32 sim_combat_hold_position_set_query_ref(s32, s32);
    s32 can_actor_attack_ref(s32, void *, s32);
    void sim_combat_unit_acquire_target(void *, void *);
    void sim_combat_hold_position_follow_attack(void *, void *);
    M2C_UNK entity_release_command(M2C_UNK);
    void sim_npc_wander_direction(void *);
    s32 rng_get_context(void);
    s32 rng_next_scaled(s32, void *, s32, s32);
    void sim_combat_unit_wait_for_attack_end(void *, M2C_UNK);
    extern M2C_UNK g_hold_position_rng_state;

    s32 selfEntity;
    u8 *candidate;
    s32 entryIndex;
    s32 byteOffset;
    u8 animTriggered;
    u32 candidateChanged;
    s32 tileKindValid;

    selfEntity = get_selected_unit((s32)((u8 *)self + 96));
    if (selfEntity == 0) {
        *(s32 *)((u8 *)self + 28) = 6;
    }

    if (self->m11(other) != 0) {
        return;
    }

    *(s32 *)((u8 *)self + 72) += 1;

    if (*(u8 *)((u8 *)self + 88) != 0) {
        candidateChanged = !same_unit_ref((u8 *)self + 42, get_current_ref());
        if (candidateChanged != 0) {
            sim_combat_unit_select_target(self, other);
        }
    }

    func_02063694(self, other);
    sim_entity_command_prune_entity_listeners(self, other);
    if (entity_command_all_listeners_flagged(self, other) == 0) {
        return;
    }

    entity_command_listeners_release_all(self);

    if (*(s32 *)((u8 *)self + 28) == 6) {
        void *obj = get_selectable_unit_at_queried_pos((u8 *)self + 40);
        if (obj != NULL && pos_list_contains((u8 *)obj + 460, (u8 *)self + 96) != 0) {
            unit_pos_list_remove_ref(obj, (u8 *)self + 96);
        }
        *(s32 *)((u8 *)self + 28) = 5;
        return;
    }

    animTriggered = *(u8 *)((u8 *)self + 89);
    if (animTriggered != 0) {
        if (sim_command_find_action_by_id(self, 8) != NULL) {
            return;
        }
        if (sim_command_find_action_by_id(self, 0) != NULL) {
            return;
        }
        *(s32 *)((u8 *)self + 28) = 4;
        *(u8 *)((u8 *)self + 89) = 0;
        *(s32 *)((u8 *)self + 92) = 7;
        return;
    }

    switch (*(volatile s32 *)((u8 *)self + 28)) {
    case 0:
        if (++*(u8 *)((u8 *)self + 70) >= 4) {
            *(s32 *)((u8 *)self + 28) = 5;
        } else {
            sim_combat_unit_approach_target(self, other);
        }
        return;
    case 1:
        /* same tile-kind check as states 3 and 4 */
        switch (*(u8 *)(*(u32 *)(*(u32 *)((u8 *)other + 352) + 8) + 92)) {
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
            tileKindValid = 1;
            break;
        case 0:
        default:
            tileKindValid = 0;
            break;
        }
        if (tileKindValid != 0) {
            *(s32 *)((u8 *)self + 28) = 3;
            return;
        }
        if (animTriggered != 0) {
            if (same_unit_ref((u8 *)self + 40, get_current_ref()) != 0) {
                return;
            }
        }
        if (++*(u8 *)((u8 *)self + 70) >= 4) {
            sim_combat_hold_position_set_query_ref((s32)self, (s32)get_current_ref());
            entryIndex = 0;
            *(u8 *)((u8 *)self + 70) = 0;
            if (*(s32 *)((u8 *)self + 52) > 1 && *(s32 *)((u8 *)self + 52) > 0) {
                byteOffset = entryIndex;
                do {
                    candidate = *(u8 **)((u8 *)self + 48);
                    if (get_selected_unit((s32)(candidate + byteOffset)) != 0) {
                        if (can_actor_attack_ref(selfEntity, candidate + byteOffset, 255) != 0) {
                            sim_combat_hold_position_set_query_ref((s32)self, (s32)(candidate + byteOffset));
                            *(s32 *)((u8 *)self + 28) = 2;
                            return;
                        }
                    }
                    entryIndex++;
                    byteOffset += 2;
                } while (entryIndex < *(s32 *)((u8 *)self + 52));
            }
            *(s32 *)((u8 *)self + 80) = 0;
            *(s32 *)((u8 *)self + 28) = 4;
        } else {
            sim_combat_unit_acquire_target(self, other);
        }
        return;
    case 2:
        sim_combat_hold_position_follow_attack(self, other);
        return;
    case 3:
        /* same tile-kind check as states 1 and 4 */
        switch (*(u8 *)(*(u32 *)(*(u32 *)((u8 *)other + 352) + 8) + 92)) {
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
            tileKindValid = 1;
            break;
        case 0:
        default:
            tileKindValid = 0;
            break;
        }
        if (tileKindValid != 0) {
            return;
        }
        entity_release_command((M2C_UNK)other);
        if (*(u32 *)((u8 *)self + 72) >= *(u32 *)((u8 *)self + 84)) {
            sim_npc_wander_direction(other);
            *(u32 *)((u8 *)self + 84) = *(u32 *)((u8 *)self + 72) + 30 + rng_next_scaled(rng_get_context(), &g_hold_position_rng_state, 626, 10);
        }
        return;
    case 4:
        /* same tile-kind check as states 1 and 3 */
        switch (*(u8 *)(*(u32 *)(*(u32 *)((u8 *)other + 352) + 8) + 92)) {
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
            tileKindValid = 1;
            break;
        case 0:
        default:
            tileKindValid = 0;
            break;
        }
        if (tileKindValid != 0) {
            *(s32 *)((u8 *)self + 28) = 3;
            return;
        }
        sim_combat_unit_wait_for_attack_end(self, (M2C_UNK)other);
        return;
    case 5:
    case 6:
    default:
        return;
    }
}

/* Vtable slot 10 of the hold-position combat command: interrupt check.  A state
 * below FINISHED is forced to INTERRUPTED, then the command is kept only when
 * every listener accepts the entity and the command's m11 predicate accepts it.
 * Same execution shape as sim_research_upgrade_entity_command_slot_10 and the
 * other sim_*_entity_command_slot_10 release queries (different state
 * thresholds); no byte-identical twin.
 */
extern "C" s32 sim_combat_hold_position_entity_command_slot_10(void *command, void *entity) {
    s32 entity_command_all_listeners_accept(void *, void *);
    struct C020629fcV *obj = (struct C020629fcV *)command;
    if (M2C_FIELD(command, s32 *, COMBAT_HOLD_STATE_28) < COMBAT_HOLD_ST_FINISHED)
        M2C_FIELD(command, s32 *, COMBAT_HOLD_STATE_28) = COMBAT_HOLD_ST_INTERRUPTED;
    if (entity_command_all_listeners_accept(command, entity) != 0) {
        if (obj->m11(entity) != 0)
            return 1;
    }
    return 0;
}

#pragma cplusplus off

/* Vtable slot 11 of the hold-position combat command: the "all listeners flagged and
 * finished" release query.  Returns 1 only when every listener has flagged the command
 * and its state at COMBAT_HOLD_STATE_28 is COMBAT_HOLD_ST_FINISHED, otherwise 0.
 * NOTE (same execution): sim_patrol_entity_command_slot_11 and
 * sim_combat_stand_ground_entity_command_slot_11 run this exact flagged/state-test
 * shape with a different state offset and terminal constant; it is the same query as
 * sim_construct_structure_entity_command_slot_11 and sim_repair_structure_entity_command_slot_11.
 */
s32 sim_combat_hold_position_entity_command_slot_11(void *command) {
    s32 entity_command_all_listeners_flagged();
    if ((entity_command_all_listeners_flagged() != 0) && (M2C_FIELD(command, s32 *, COMBAT_HOLD_STATE_28) == COMBAT_HOLD_ST_FINISHED)) {
        return 1;
    }
    return 0;
}

/* Vtable slot 01 (FinishAction) of the hold-position combat command: forwards the
 * command and the action event, in their original argument registers, unchanged to
 * func_020638c8, which performs the combat-command action dispatch.
 * NOTE (same execution): same one-instruction forwarding-thunk shape as
 * sim_combat_move_entity_command_slot_01, sim_combat_stand_ground_entity_command_slot_01
 * and sim_patrol_entity_command_slot_01; only the callee differs. find_similar finds
 * no byte-identical twin. */
void sim_combat_hold_position_finish_action(void *command, void *action) {
    void func_020638c8(void *command, void *action);
    func_020638c8(command, action);
}

/* Dispatches a command event for the combat/hold-position entity command.
 * Event 10 builds a movement path to the selected unit and enters the attack
 * state, event 11 forwards interaction sub-events, event 1 runs the tile/retry
 * check, and event 0 forwards to the movement handler.  The path-building loop
 * and retry logic here is the SAME execution as in
 * sim_patrol_entity_command_slot_00 (the original inlined it into each command
 * variant).
 */
void sim_combat_hold_position_entity_command_slot_00(s32 self, s32 eventId, s32 event, s32 unused) {
    s32 get_selected_unit(s32);
    void *get_unit_board_pos(s32, s32);
    s32 catalog_get_part_offset(s32);
    s32 collect_footprint_border_positions(void *, s32, s32);
    s32 stack_pos_list_init(void *, s32);
    s32 pos_list_init(void *, s32);
    s32 pos_list_count(void *);
    s32 pos_list_get_ref(void *, s32);
    s32 pos_list_contains(void *, void *);
    s32 sim_combat_hold_position_set_query_ref(s32, s32);
    s32 sim_combat_hold_command_mark_action_triggered(void *, s32, s32);
    s32 stack_array_entity_ref_slot_00(void *);
    s32 stack_pos_list_destructor(void *);
    s32 sim_combat_hold_entity_handle_action_variant_3(s32, s32);
    s32 sim_combat_hold_entity_handle_action_variant_2(s32, s32);
    s32 entity_info_has_target(void);
    u8 *get_current_ref(void);
    s32 func_02063c80(s32, s32);
    s32 collect_path_tiles_for_team(void *, void *, void *, void *, void *);
    extern u8 g_entity_query_filter;
    extern s32 g_field_manager;
    u8 *selfBytes = (u8 *)self;
    s32 entity, index;
    u8 mode[4], entities[64], path[160];
    switch (eventId) {
    case 10:
        entity = get_selected_unit((s32)(selfBytes + 96));
        if (!entity)
            return;
        if (((u8 *)event)[16] != 2)
            return;
        stack_pos_list_init(path, 1);
        index = catalog_get_part_offset(*(s32 *)(entity + 224));
        collect_footprint_border_positions(path, index, (s32)get_unit_board_pos(entity, 0));
        pos_list_init(entities, 1);
        mode[0] = g_entity_query_filter;
        collect_path_tiles_for_team((void *)g_field_manager, entities, path, mode, (void *)(entity + 228));
        index = 0;
        if (pos_list_count(entities) > 0) {
            do {
                entity = pos_list_get_ref(entities, index);
                if (pos_list_contains(selfBytes + 44, (void *)entity)) {
                    sim_combat_hold_position_set_query_ref(self, entity);
                    if (sim_combat_hold_command_mark_action_triggered(self, 8, 2) != 0) {
                        stack_array_entity_ref_slot_00(entities);
                        stack_pos_list_destructor(path);
                        return;
                    }
                    *(s32 *)(selfBytes + 28) = 2;
                    stack_array_entity_ref_slot_00(entities);
                    stack_pos_list_destructor(path);
                    return;
                }
                index++;
            } while (index < pos_list_count(entities));
        }
        stack_array_entity_ref_slot_00(entities);
        stack_pos_list_destructor(path);
        return;
    case 11:
        switch (((u8 *)event)[16]) {
        case 3:
            sim_combat_hold_entity_handle_action_variant_3(self, event);
            return;
        case 2:
            sim_combat_hold_entity_handle_action_variant_2(self, event);
            return;
        default:
            return;
        }
    case 1:
        if (!get_selected_unit((s32)(selfBytes + 96)))
            return;
        if (!entity_info_has_target())
            return;
        entity = get_selected_unit((s32)(selfBytes + 40));
        if (!entity)
            return;
        if (++selfBytes[100] < 3)
            return;
        if (pos_list_contains((void *)(entity + 460), selfBytes + 96))
            return;
        selfBytes[98] = selfBytes[40];
        selfBytes[99] = selfBytes[41];
        sim_combat_hold_position_set_query_ref(self, (s32)get_current_ref());
        if (sim_combat_hold_command_mark_action_triggered(self, 0, 4) == 0)
            *(s32 *)(selfBytes + 28) = 4;
        return;
    case 0:
        func_02063c80(self, event);
        return;
    default:
        return;
    }
}

/* Returns 1 when a selected unit still exists at the given unit ref, else 0.
 * NOTE (same execution): selected_unit_exists_at (main_0206F584.c),
 * stand_ground_selected_unit_exists_at (main_02066DB4.c) and
 * selected_unit_ref_exists (main_020643C8.c) are byte-identical copies of this
 * get_selected_unit != NULL test. */
s32 sim_unit_id_is_valid(M2C_UNK self, M2C_UNK unitRef) {
    s32 get_selected_unit(M2C_UNK);
    if (get_selected_unit(unitRef) != 0) {
        return 1;
    }
    return 0;
}

/* Picks the candidate pair at +42 as the attack target, then enters state 2.
 * The reject paths and the final accept path all run the same clear/animation
 * sequence (sim_combat_hold_position_set_query_ref, sim_combat_hold_command_mark_action_triggered, then the state-2 store). */
void sim_combat_unit_select_target(void *combatUnit, void *unitEntity) {
    M2C_UNK fx_div(s32 *, s32 *, s32 *);
    s32 has_distinct_parent_ref(void *);
    s32 unit_pair_stat_vs_entity(void *, void *);
    s32 sim_unit_get_body_radius(void *);
    void *get_selectable_unit_at_queried_pos(void *);
    s32 same_unit_ref(void *, void *);
    s32 pos_list_contains(void *, void *);
    s32 s32_divmod(s32, s32);
    void *targetEntity;
    void *pairEntity;
    s32 pairViewAngle;
    s32 pairHeightAngleRaw;
    s32 actorViewAngle;
    s32 actorHeightAngleRaw;
    s32 pairDistanceScaled;
    s32 actorRadiusScaled;
    s32 pairHeightScaled;
    s32 pairDistanceBackScaled;
    s32 pairRadiusScaled;
    s32 actorHeightScaled;
    s32 targetDistance;
    s32 actorReachesTarget;
    s32 actorHeight;
    u16 pairHeight;
    s32 targetDistanceRaw;
    s32 pairRadius;
    s32 actorReachesPair;
    s32 distanceToPair;
    s32 distanceFromPair;
    s32 targetTileKindInBand;
    s32 heightCheckPassed;
    s32 actorHasMoveFlag;
    u16 targetHeight;
    u16 targetHeightRatio;
    u16 pairHeightRatio;
    u8 targetTileKind;
    u8 pairTileKind;
    void *activeEntity;

    if ((u32)(M2C_FIELD(combatUnit, s32 *, 28) - 5) <= 1U) {
        return;
    }
    M2C_FIELD(combatUnit, s8 *, 88) = 0;
    targetEntity = get_selectable_unit_at_queried_pos(combatUnit + 40);
    if ((same_unit_ref(combatUnit + 40, get_current_ref()) != 0) || (targetEntity == NULL)) {
        sim_combat_hold_position_set_query_ref(combatUnit, combatUnit + 42);
        if (sim_combat_hold_command_mark_action_triggered(combatUnit, 14, 2) == 0) {
            M2C_FIELD(combatUnit, s32 *, 28) = 2;
        }
        return;
    }
    if (pos_list_contains(combatUnit + 44, combatUnit + 40) == 0) {
        sim_combat_hold_position_set_query_ref(combatUnit, combatUnit + 42);
        if (sim_combat_hold_command_mark_action_triggered(combatUnit, 14, 2) == 0) {
            M2C_FIELD(combatUnit, s32 *, 28) = 2;
        }
        return;
    }
    if ((same_unit_ref(combatUnit + 40, combatUnit + 42) != 0) && (has_distinct_parent_ref(targetEntity) == 0)) {
        activeEntity = get_current_ref();
        M2C_FIELD(combatUnit, u8 *, 42) = (u8)M2C_FIELD(activeEntity, u8 *, 0);
        M2C_FIELD(combatUnit, u8 *, 43) = (u8)M2C_FIELD(activeEntity, u8 *, 1);
        return;
    }
    pairEntity = get_selected_unit(combatUnit + 42);
    if (pairEntity == NULL) {
        return;
    }
    actorHeight = (s32)M2C_FIELD(unitEntity, u16 *, 416);
    targetHeight = M2C_FIELD(targetEntity, u16 *, 416);
    pairHeight = (s32)M2C_FIELD(pairEntity, u16 *, 416);
    actorReachesTarget = can_actor_attack_ref(unitEntity, combatUnit + 40, 255);
    actorReachesPair = can_actor_attack_ref(unitEntity, combatUnit + 42, 255);
    if ((s32)M2C_FIELD(unitEntity, s32 *, 468) > 0) {
        actorHasMoveFlag = 1;
    } else {
        actorHasMoveFlag = 0;
    }
    targetDistanceRaw = unit_pair_stat_vs_entity(unitEntity, targetEntity);
    targetDistance = targetDistanceRaw;
    targetHeightRatio = s32_divmod(targetHeight, targetDistance);
    if ((s32)(targetHeightRatio * targetDistanceRaw) < (s32)targetHeight) {
        targetHeightRatio += 1;
    }
    if ((actorReachesTarget != 0) && (actorReachesPair == 0)) {
        return;
    }
    if ((has_distinct_parent_ref(targetEntity) == 0) && ((actorReachesTarget != 0) || (actorReachesPair == 0))) {
        if (actorHasMoveFlag == 0) {
            if ((u32)targetHeightRatio < 3U) {
                return;
            }
            goto accept_target;
        }
        if (pos_list_contains(unitEntity + 460, combatUnit + 40) != 0) {
            return;
        }
        distanceToPair = unit_pair_stat_vs_entity(unitEntity, pairEntity);
        actorRadiusScaled = sim_unit_get_body_radius(unitEntity) << 12;
        pairDistanceScaled = distanceToPair << 12;
        fx_div(&pairViewAngle, &pairDistanceScaled, &actorRadiusScaled);
        pairHeightScaled = pairHeight << 12;
        fx_div(&pairHeightAngleRaw, &pairHeightScaled, &pairViewAngle);
        pairHeightRatio = (u16)(pairHeightAngleRaw >> 12);
        distanceFromPair = unit_pair_stat_vs_entity(pairEntity, unitEntity);
        pairRadius = sim_unit_get_body_radius(pairEntity) << 12;
        pairDistanceBackScaled = distanceFromPair << 12;
        pairRadiusScaled = pairRadius;
        fx_div(&actorViewAngle, &pairDistanceBackScaled, &pairRadiusScaled);
        actorHeightScaled = actorHeight << 12;
        fx_div(&actorHeightAngleRaw, &actorHeightScaled, &actorViewAngle);
        if ((u32)pairHeightRatio < (u32)((u32)(actorHeightAngleRaw * 16) >> 16)) {
            heightCheckPassed = 1;
        } else {
            heightCheckPassed = 0;
        }
        if (can_actor_attack_ref(unitEntity, combatUnit + 40, 255) != 0) {
            if (heightCheckPassed == 0) {
                return;
            }
            if ((s32)s32_divmod(M2C_FIELD(combatUnit, u16 *, 68),
                                   (s32)M2C_FIELD(M2C_FIELD(M2C_FIELD(pairEntity, void **, 352), void **, 8), u8 *, 112)) > 3) {
                return;
            }
            goto accept_target;
        }
        targetTileKind = M2C_FIELD(M2C_FIELD(M2C_FIELD(targetEntity, void **, 352), void **, 8), u8 *, 92);
        switch (targetTileKind) {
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
            targetTileKindInBand = 1;
            break;
        default:
            targetTileKindInBand = 0;
            break;
        }
        if ((targetTileKindInBand != 0) && (heightCheckPassed == 0)) {
            pairTileKind = M2C_FIELD(M2C_FIELD(M2C_FIELD(pairEntity, void **, 352), void **, 8), u8 *, 92);
            if ((pairTileKind != 13) && (pairTileKind != 14) && (pairTileKind != 15)) {
                return;
            }
        }
        goto accept_target;
    }
accept_target:
    sim_combat_hold_position_set_query_ref(combatUnit, combatUnit + 42);
    if (sim_combat_hold_command_mark_action_triggered(combatUnit, 14, 2) == 0) {
        M2C_FIELD(combatUnit, s32 *, 28) = 2;
    }
}

/* Mark a combat-hold command's queued action entry (id 8 or 0, or wildcard 14) as
 * triggered: flag the entry at +17, set the command's one-shot byte at +89 and
 * record `value` at +92.  Returns whether an entry was found.
 * NOTE (same execution): the combat-hold twin of sim_command_mark_action_triggered,
 * shop_menu_mark_action_triggered and sim_combat_move_command_mark_action_triggered
 * - same skeleton, different field offsets; no byte-identical twin.
 */
s32 sim_combat_hold_command_mark_action_triggered(void *command, s32 actionId, s32 value) {
    void *sim_command_find_action_by_id(void *, M2C_UNK);
    s32 triggered;
    void *action8Entry;
    void *action0Entry;

    triggered = 0;
    if ((actionId != SHOP_MENU_TIMER_ACTION_ID) && (actionId != SIM_ACTION_ID_ANY)) {

    } else {
        action8Entry = sim_command_find_action_by_id(command, SHOP_MENU_TIMER_ACTION_ID);
        if (action8Entry != NULL) {
            triggered = 1;
            M2C_FIELD(action8Entry, s8 *, 17) = 1;
            M2C_FIELD(command, s8 *, 89) = 1;
            M2C_FIELD(command, s32 *, 92) = value;
        }
    }
    if ((actionId != 0) && (actionId != SIM_ACTION_ID_ANY)) {

    } else {
        action0Entry = sim_command_find_action_by_id(command, 0);
        if (action0Entry != NULL) {
            triggered = 1;
            M2C_FIELD(action0Entry, s8 *, 17) = 1;
            M2C_FIELD(command, s8 *, 89) = 1;
            M2C_FIELD(command, s32 *, 92) = value;
        }
    }
    return triggered;
}

/* Attack-wait tick of the hold-position combat command: release the entity's
 * current command, latch the frame counter into WAIT_START on the first tick,
 * and after ATTACK_WAIT_FRAMES return the state machine to APPROACH and disarm
 * the wait. NOTE (same execution): sim_patrol_unit_wait_for_attack_end runs the same latch/tick/expire
 * sequence with different field offsets and a 5-frame wait. */
void sim_combat_unit_wait_for_attack_end(void *command, M2C_UNK entity) {
    M2C_UNK entity_release_command(M2C_UNK);
    entity_release_command(entity);
    if (M2C_FIELD(command, s32 *, COMBAT_HOLD_WAIT_START) == 0) {
        M2C_FIELD(command, s32 *, COMBAT_HOLD_WAIT_START) = (s32)M2C_FIELD(command, s32 *, COMBAT_HOLD_FRAME);
    }
    if ((u32)(M2C_FIELD(command, s32 *, COMBAT_HOLD_FRAME) - M2C_FIELD(command, s32 *, COMBAT_HOLD_WAIT_START)) >= COMBAT_ATTACK_WAIT_FRAMES) {
        M2C_FIELD(command, s32 *, COMBAT_HOLD_STATE_28) = COMBAT_HOLD_ST_APPROACH;
        M2C_FIELD(command, s32 *, COMBAT_HOLD_WAIT_START) = 0;
    }
}
