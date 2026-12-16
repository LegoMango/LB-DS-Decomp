/* 8 functions from 0x02063694 to 0x020643C8 (main), found by ds-decomp. */
#include "common.h"

#pragma scheduling off
/* Execution-equivalent to the original: the residual diff is the 10-arg
   sim_teleport_entity_command_submit call staging (CodeWarrior register-allocation / scheduling
   tie on which register holds the sp18 byte, its address and the constant
   20), a codegen artifact shared by every caller of that shape.
   Same-execution callers: func_020657c0, func_02067278, func_02070800,
   sim_patrol_entity_handle_action. */
void func_02063694(void *arg0, void *arg1) {
void *func_0205be04(void *,s32);void func_020f2bd4(void*,void*);s32 sim_combat_hold_command_mark_action_triggered(void*,s32,s32);s32 sim_command_find_action_by_id(void*,s32);s32 sim_scan_manager_find_command_index(s32,void*);void sim_teleport_entity_command_submit(void *, s32, void *, s8, s32, u8, s32, u8 *, u8, s32);s32 get_selected_unit(void*);s32 func_02087404(void*,s32);s32 func_020873c4();s32 sim_combat_hold_position_set_query_ref(void*,s32);extern s32 g_sim_scan_manager;
u32 sp1c[2]; Vec2b pos; u8 sp18; u32 temp_r3; s32 var0,var1,r4,r7;u8 state,flag,mode;void *p,*table;
if((u32)(M2C_FIELD(arg0,s32*,28)-5)<=1U)return;
temp_r3=M2C_FIELD(arg0,u32*,72)+28;if(temp_r3%30!=0)return;
var0=sim_scan_manager_find_command_index(g_sim_scan_manager,arg0)>=0;if(var0)return;
if(M2C_FIELD(arg0,u8*,88)){if(func_02087404(arg0+40,func_020873c4())!=0||get_selected_unit(arg0+40)==0){sim_combat_hold_position_set_query_ref(arg0,(s32)(arg0+42));if(sim_combat_hold_command_mark_action_triggered(arg0,14,2)==0)M2C_FIELD(arg0,s32*,28)=2;}M2C_FIELD(arg0,u8*,88)=0;p=(void*)func_020873c4();M2C_FIELD(arg0,u8*,42)=M2C_FIELD(p,u8*,0);M2C_FIELD(arg0,u8*,43)=M2C_FIELD(p,u8*,1);}
r4=0;if(sim_command_find_action_by_id(arg0,8)!=0)r4=1;r7=0;if(sim_command_find_action_by_id(arg0,0)!=0)r7=1;mode=(r4|r7)!=0;p=func_0205be04(arg1,0);func_020f2bd4(&sp1c[0],p);pos=*(Vec2b *)((u8 *)arg1+220);table=M2C_FIELD(M2C_FIELD(arg1,void**,352),void**,8);state=M2C_FIELD(table,u8*,92);flag=M2C_FIELD(table,u8*,113);
switch(state){case 7:case 8:case 9:case 10:case 11:case 12:case 13:case 14:case 15:case 16:case 17:case 18:case 19:var1=1;break;default:var1=0;break;}if(var1)flag=M2C_FIELD(table,u8*,111);sp18=M2C_FIELD(arg1,u8*,228);sim_teleport_entity_command_submit(g_sim_scan_manager,arg0,&pos,mode,&sp1c[0],flag,20,&sp18,1,arg0+44);M2C_FIELD(arg0,s32*,76)=M2C_FIELD(arg0,s32*,72);
}
#pragma scheduling on
void func_020638c8(register void *a, void *b) {
    s32 get_selected_unit(void *);
    s32 get_current_ref(void);
    s32 same_unit_ref(void *, s32);
    s32 pos_list_contains(void *, void *);
    s32 pair_vec_take_unordered(void *, void *, s32);
    s32 catalog_get_part_offset(void *);
    void copy_byte_board_pos(void *, void *);
    void *get_unit_board_pos(void *, s32);
    s32 footprint_target_in_range(void *, void *, void *, s32);
    s32 can_actor_attack_ref(M2C_UNK, void *, M2C_UNK);
    s32 sim_combat_hold_position_set_query_ref(void *, s32);
    s32 sim_combat_hold_command_mark_action_triggered(void *, s32, s32);
    s32 obj;
    s32 best;
    u32 y, z, x;
    s32 i;
    void *unit, *p;
    s32 found, equal, isnull;
    u32 value;
    u8 first[8], second[8];
    Vec2b selected, key;
    u16 result1, result2;
    u8 *kp, *t;
    if ((u32)(M2C_FIELD(a, s32 *, 28) - 5) <= 1U)
        return;
    obj = get_selected_unit((u8 *)a + 96);
    if (!obj)
        return;
    if (M2C_FIELD(b, s32 *, 48) == 1) {
        t = M2C_FIELD(M2C_FIELD((void *)obj, void **, 352), void **, 8);
        x = t[110];
        y = t[113];
        z = t[111];
        best = 0;
        p = (void *)get_current_ref();
        selected = *(Vec2b *)p;
        M2C_FIELD(a, u16 *, 68) = 0;
        i = M2C_FIELD(a, s32 *, 52) - 1;
        if (i >= 0) {
            kp = (u8 *)&key;
            do {
                key = ((Vec2b *)M2C_FIELD(a, void **, 48))[i];
                if (same_unit_ref(kp, (s32)((u8 *)a + 98))) {
                    if (pos_list_contains((u8 *)obj + 460, (u8 *)a + 98)) {
                        p = (void *)get_current_ref();
                        M2C_FIELD(a, u8 *, 98) = *(u8 *)p;
                        M2C_FIELD(a, u8 *, 99) = *((u8 *)p + 1);
                    }
                } else {
                    unit = (void *)get_selected_unit(kp);
                    if (unit) {
                        copy_byte_board_pos(first, (void *)catalog_get_part_offset(M2C_FIELD(unit, void **, 224)));
                        copy_byte_board_pos(second, get_unit_board_pos(unit, 0));
                        if (!((s32 (*)(void *, void *, void *, s32, s32))footprint_target_in_range)(first, second, (u8 *)a + 32, x, z + y))
                            pair_vec_take_unordered(&result1, (u8 *)a + 44, i);
                        else {
                            found = can_actor_attack_ref(obj, kp, 255);
                            equal = 0;
                            isnull = same_unit_ref(&selected, get_current_ref()) == 0;
                            if (isnull)
                                equal = can_actor_attack_ref(obj, &selected, 255);
                            if (!equal || found) {
                                value = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, 352), void **, 8), u8 *, 112);
                                M2C_FIELD(a, u16 *, 68) += value;
                                if (value > (u32)best || (found && !equal)) {
                                    best = value;
                                    selected = key;
                                }
                            }
                        }
                    } else
                        pair_vec_take_unordered(&result2, (u8 *)a + 44, i);
                }
                i--;
            } while (i >= 0);
        }
        M2C_FIELD(a, u8 *, 42) = ((u8 *)&selected)[0];
        M2C_FIELD(a, u8 *, 43) = ((u8 *)&selected)[1];
        M2C_FIELD(a, u8 *, 88) = M2C_FIELD(a, s32 *, 52) > 0;
        return;
    }
    if (M2C_FIELD(b, s32 *, 48) != 2)
        return;
    M2C_FIELD(a, u8 *, 88) = 0;
    p = (void *)get_current_ref();
    M2C_FIELD(a, u8 *, 42) = *(u8 *)p;
    M2C_FIELD(a, u8 *, 43) = *((u8 *)p + 1);
    isnull = same_unit_ref((u8 *)a + 40, get_current_ref()) == 0;
    if (isnull)
        sim_combat_hold_position_set_query_ref(a, get_current_ref());
    switch (M2C_FIELD(a, s32 *, 28)) {
    case 1:
        if (sim_combat_hold_command_mark_action_triggered(a, 8, 4))
            return;
        M2C_FIELD(a, s32 *, 80) = 0;
        sim_combat_hold_position_set_query_ref(a, get_current_ref());
        M2C_FIELD(a, s32 *, 28) = 4;
        return;
    case 2:
        M2C_FIELD(a, s32 *, 80) = 0;
        sim_combat_hold_position_set_query_ref(a, get_current_ref());
        M2C_FIELD(a, s32 *, 28) = 4;
        return;
    case 3:
    case 4:
    default:
        return;
    }
}

void sim_combat_hold_position_follow_attack(void *command, M2C_UNK unit) {
    s32 sim_create_follow_attack_action(void *, M2C_UNK, void *);
    s32 can_actor_attack_ref(M2C_UNK, void *, M2C_UNK);
    s32 sim_unit_id_is_valid(void *, s32);
    M2C_UNK sim_combat_hold_position_set_query_ref(void *, s32);
    M2C_UNK sim_enqueue_action(void *, s32);
    s32 get_current_ref();
    /* State-2 (attack) step of the hold-position combat command: if the target ref
       at COMBAT_HOLD_PAIR_A is no longer a valid selected unit, clear the pending
       action at +80, retarget the current ref and move to ATTACK_WAIT; otherwise if
       the unit cannot attack that target go back to ACQUIRE; else queue a
       follow-attack action at the target. SAME EXECUTION: func_02071164 (patrol) and
       sim_combat_stand_ground_follow_attack run this identical skeleton with
       different command offsets, follow-attack kinds and retarget helpers. */
    if (sim_unit_id_is_valid(command, command + COMBAT_HOLD_PAIR_A) == 0) {
        M2C_FIELD(command, s32 *, COMBAT_HOLD_U32_80) = 0;
        sim_combat_hold_position_set_query_ref(command, get_current_ref());
        M2C_FIELD(command, s32 *, COMBAT_HOLD_STATE_28) = COMBAT_HOLD_ST_ATTACK_WAIT;
        return;
    }
    if (can_actor_attack_ref(unit, command + COMBAT_HOLD_PAIR_A, 255) == 0) {
        M2C_FIELD(command, s32 *, COMBAT_HOLD_STATE_28) = COMBAT_HOLD_ST_ACQUIRE;
        return;
    }
    sim_enqueue_action(command, sim_create_follow_attack_action(command, SIM_FOLLOW_ATTACK_KIND_HOLD_POSITION, command + COMBAT_HOLD_PAIR_A));
}

/*
 * Dispatch a combat-command action event. The action kind (action+20) together
 * with its coarse type from get_action_type decides the command's next state:
 * clear the one-shot flag at +89, cancel the pending fx handle at +80, refresh
 * the selected-unit reference at +40 via sim_combat_hold_position_set_query_ref and write the result
 * state at +28; kind 5 instead copies a found unit's grid pair into +42/+43.
 *
 * Same execution as the sibling command handlers func_020638c8, sim_combat_hold_position_follow_attack,
 * sim_combat_unit_approach_target and sim_combat_hold_entity_handle_action_variant_3, which drive the same object from other events.
 */
void func_02063c80(void *command, void *action) {
    s32 get_action_type(void *);
    void *get_unit_with_distinct_parent_at_queried_pos(void *);
    s32 same_unit_ref(void *, s32);
    s32 get_current_ref(void);
    s32 sim_combat_hold_position_set_query_ref(void *, s32);
    u32 actionKind;
    void *targetUnit;

    actionKind = M2C_FIELD(action, u32 *, 20);
    if (get_action_type(action) == 0) {
        switch (actionKind) {
        case 1:
            if (M2C_FIELD(command, u8 *, 89) == 0) {
                return;
            }
            M2C_FIELD(command, u8 *, 89) = 0;
            if (same_unit_ref((u8 *)command + 40, get_current_ref())) {
                M2C_FIELD(command, s32 *, 28) = 4;
            } else {
                M2C_FIELD(command, s32 *, 28) = 2;
            }
            return;
        case 0:
            if (M2C_FIELD(command, u8 *, 89) != 0) {
                M2C_FIELD(command, u8 *, 89) = 0;
            }
            M2C_FIELD(command, s32 *, 80) = 0;
            sim_combat_hold_position_set_query_ref(command, get_current_ref());
            M2C_FIELD(command, s32 *, 28) = 4;
            return;
        default:
            return;
        }
    }
    if (get_action_type(action) != 1) {
        return;
    }
    switch (actionKind) {
    case 2:
        M2C_FIELD(command, s32 *, 80) = 0;
        sim_combat_hold_position_set_query_ref(command, get_current_ref());
        M2C_FIELD(command, s32 *, 28) = 4;
        return;
    case 3:
    case 6:
        M2C_FIELD(command, s32 *, 80) = 0;
        sim_combat_hold_position_set_query_ref(command, get_current_ref());
        M2C_FIELD(command, s32 *, 28) = 4;
        return;
    case 4:
        M2C_FIELD(command, s32 *, 28) = 2;
        return;
    case 5:
        targetUnit = get_unit_with_distinct_parent_at_queried_pos((u8 *)command + 40);
        if (targetUnit != 0) {
            M2C_FIELD(command, s8 *, 88) = 1;
            M2C_FIELD(command, u8 *, 42) = M2C_FIELD(targetUnit, u8 *, 276);
            M2C_FIELD(command, u8 *, 43) = M2C_FIELD(targetUnit, u8 *, 277);
            M2C_FIELD(command, s32 *, 28) = 2;
            return;
        }
        M2C_FIELD(command, s32 *, 80) = 0;
        sim_combat_hold_position_set_query_ref(command, get_current_ref());
        M2C_FIELD(command, s32 *, 28) = 4;
        return;
    default:
        return;
    }
}

/* State 0 (approach) of the combat-unit command machine: try to step the unit
 * toward the board position held by the command. Landing on that tile, or (after
 * enough retries) merely being adjacent to it, switches to item use; a successful
 * step keeps the machine in approach, and a blocked step aborts it into attack-wait.
 * NOTE (same execution): the abort tail (+80 cleared, sim_combat_hold_position_set_query_ref refresh,
 * state = COMBAT_HOLD_ST_ATTACK_WAIT) recurs verbatim in the sibling handlers
 * func_020638c8, sim_combat_hold_position_follow_attack, func_02063c80, sim_combat_hold_entity_handle_action_variant_3 and
 * sim_combat_unit_acquire_target; no other function runs this whole approach step.
 * sim_combat_move_unit_approach_target is an execution-equivalent twin of this approach step with the
 * same board-position/category-check/adjacency/step skeleton at different offsets. */
void sim_combat_unit_approach_target(void *command, void *unit) {
    void *get_unit_board_pos(void *, s32);
    void copy_byte_board_pos(void *, void *);
    s32 board_pos_adjacent(void *, void *);
    s32 func_020643c8(void *, void *, void *, s32, s32);
    s32 get_current_ref();
    M2C_UNK sim_combat_hold_position_set_query_ref(void *, s32);
    u8 unitPos[8];
    void *unitPosPtr;

    unitPosPtr = get_unit_board_pos(unit, 0);
    copy_byte_board_pos(unitPos, unitPosPtr);
    if ((unitPos[4] == M2C_FIELD(command, u8 *, COMBAT_HOLD_OWN_X)) && (unitPos[5] == M2C_FIELD(command, u8 *, COMBAT_HOLD_OWN_Y))) {
        M2C_FIELD(command, s32 *, COMBAT_HOLD_STATE_28) = COMBAT_HOLD_ST_ITEM;
        return;
    }
    if (M2C_FIELD(command, u8 *, COMBAT_HOLD_U8_70) > 2) {
        if (board_pos_adjacent(unitPos, (char *)command + COMBAT_HOLD_OWN_POS) != 0) {
            M2C_FIELD(command, s8 *, COMBAT_HOLD_U8_70) = 0;
            M2C_FIELD(command, s32 *, COMBAT_HOLD_STATE_28) = COMBAT_HOLD_ST_ITEM;
            return;
        }
    }
    if (func_020643c8(command, unit, (char *)command + COMBAT_HOLD_OWN_POS, 3, 0) != 0) {
        M2C_FIELD(command, s32 *, COMBAT_HOLD_STATE_28) = COMBAT_HOLD_ST_APPROACH;
        return;
    }
    M2C_FIELD(command, s32 *, COMBAT_HOLD_U32_80) = 0;
    sim_combat_hold_position_set_query_ref(command, get_current_ref());
    M2C_FIELD(command, s32 *, COMBAT_HOLD_STATE_28) = COMBAT_HOLD_ST_ATTACK_WAIT;
}

/* Event-11 / action-kind-3 step handler for the combat hold-position command
 * (dispatched by sim_combat_hold_position_entity_command_slot_00). Branches on
 * the action's step at +44: IGNORE does nothing; COMMIT clears the one-shot flag
 * at +89 and enters COMBAT_HOLD_ST_ATTACK; REF_CHECK clears +70 and, when the
 * one-shot flag was set, enters ITEM or ATTACK depending on whether the current
 * ref matches the held pair at +40, otherwise enters ITEM only while +71 is
 * clear. Any other step finishes the command.
 * NOTE (same execution): no byte-identical twin -- the sibling step handlers
 * sim_combat_hold_entity_handle_action_variant_2 (variant 2), sim_combat_move_entity_handle_action_variant_11
 * and sim_patrol_entity_handle_action_variant_2 use other field offsets and
 * state codes. */
void sim_combat_hold_entity_handle_action_variant_3(void *command, void *action) {
    s32 get_current_ref(void);
    s32 same_unit_ref(void *, s32);
    s32 step;

    step = M2C_FIELD(action, s32 *, COMBAT_HOLD_EVT_STEP);
    switch (step) {
    case COMBAT_HOLD_STEP_IGNORE:
        return;
    case COMBAT_HOLD_STEP_COMMIT:
        if (M2C_FIELD(command, u8 *, COMBAT_HOLD_U8_89) == 0) {
            return;
        }
        M2C_FIELD(command, u8 *, COMBAT_HOLD_U8_89) = 0U;
        M2C_FIELD(command, s32 *, COMBAT_HOLD_STATE_28) = COMBAT_HOLD_ST_ATTACK;
        return;
    case COMBAT_HOLD_STEP_REF_CHECK:
        M2C_FIELD(command, s8 *, COMBAT_HOLD_U8_70) = 0;
        if (M2C_FIELD(command, u8 *, COMBAT_HOLD_U8_89) != 0) {
            M2C_FIELD(command, u8 *, COMBAT_HOLD_U8_89) = 0U;
            if (same_unit_ref(command + COMBAT_HOLD_PAIR_A, get_current_ref()) != 0) {
                M2C_FIELD(command, s32 *, COMBAT_HOLD_STATE_28) = COMBAT_HOLD_ST_ITEM;
                return;
            }
            M2C_FIELD(command, s32 *, COMBAT_HOLD_STATE_28) = COMBAT_HOLD_ST_ATTACK;
            return;
        }
        if (M2C_FIELD(command, u8 *, COMBAT_HOLD_U8_71) == 0) {
            M2C_FIELD(command, s32 *, COMBAT_HOLD_STATE_28) = COMBAT_HOLD_ST_ITEM;
        }
        return;
    default:
        M2C_FIELD(command, s32 *, COMBAT_HOLD_STATE_28) = COMBAT_HOLD_ST_FINISHED;
        return;
    }
}

void sim_combat_unit_acquire_target(void *self, void *other, u32 unused0, u32 unused1) {
    /*
     * State 1 ("acquire target") of sim_combat_unit_run_state_machine: try to
     * pick a reachable tile for `other` against the currently selected unit.
     * Without an item it asks find_best_placement_tile for a candidate; with one it builds
     * a path grid (stack_pos_list_init/collect_footprint_area_positions), walks it with board_pos_list_nearest_index and
     * tests each path node with step_toward_target_tile. Several exits have the SAME
     * execution: the failure sequence (clear +80, sim_combat_hold_position_set_query_ref, state = 4,
     * free the grid) and the state-2 / state-1 returns are repeated verbatim in
     * every branch. `tmp` is reused for the no-item flag and then the path index.
     * unused0/unused1 are unused parts of the shared handler signature.
     */
    void *get_unit_board_pos(void *, s32);
    void copy_byte_board_pos(void *, void *);
    void vector2u8_init(void *);
    s32 entity_info_has_no_target(void *);
    s32 entity_info_has_target(void *);
    s32 catalog_get_part_offset(void *);
    s32 get_current_ref(void);
    s32 same_unit_ref(void *, s32);
    s32 get_selected_unit(void *);
    s32 find_best_placement_tile(void *, void *, void *, void *, s32);
    s32 func_020643c8(void *, void *, void *, s32, s32);
    s32 footprint_target_in_range(void *, void *, void *, s32);
    void stack_pos_list_init(void *, s32);
    s32 collect_footprint_area_positions(void *, void *, void *);
    s32 board_pos_list_nearest_index(void *, void *);
    s32 func_020ef4b4(void *, s32);
    s32 step_toward_target_tile(void *, void *, void *, s32, s32);
    void stack_pos_list_destructor(void *);
    s32 sim_combat_hold_position_set_query_ref(void *, s32);
    u8 pathGrid[160], unitPos[8], selectedTile[8], selectedPos[8], candidatePos[8], pathPos[8];
    void *selected;
    s32 tmp, hasItem;
    void *unitInfo;
    u32 searchRange;
    if (same_unit_ref((u8 *)self + 40, get_current_ref())) {
        M2C_FIELD(self, s32 *, 28) = 4;
        return;
    }
    copy_byte_board_pos(unitPos, get_unit_board_pos(other, 0));
    tmp = entity_info_has_no_target(other);
    hasItem = entity_info_has_target(other);
    selected = (void *)get_selected_unit((u8 *)self + 40);
    if (!selected) {
        M2C_FIELD(self, s32 *, 80) = 0;
        sim_combat_hold_position_set_query_ref(self, get_current_ref());
        M2C_FIELD(self, s32 *, 28) = 4;
        return;
    }
    copy_byte_board_pos(selectedTile, (void *)catalog_get_part_offset(M2C_FIELD(selected, void **, 224)));
    copy_byte_board_pos(selectedPos, get_unit_board_pos(selected, 0));
    vector2u8_init(candidatePos);
    if (tmp) {
        if (find_best_placement_tile(candidatePos, other, selectedTile, selectedPos, 1)) {
            if (candidatePos[4] == unitPos[4] && candidatePos[5] == unitPos[5]) {
                M2C_FIELD(self, s32 *, 28) = 2;
                return;
            }
            if (func_020643c8(self, other, candidatePos, 2, 0)) {
                M2C_FIELD(self, s32 *, 28) = 1;
                return;
            }
            M2C_FIELD(self, s32 *, 80) = 0;
            sim_combat_hold_position_set_query_ref(self, get_current_ref());
            M2C_FIELD(self, s32 *, 28) = 4;
            return;
        } else {
            if (func_020643c8(self, other, selectedPos, 2, 0)) {
                M2C_FIELD(self, s32 *, 28) = 1;
                return;
            }
            M2C_FIELD(self, s32 *, 80) = 0;
            sim_combat_hold_position_set_query_ref(self, get_current_ref());
            M2C_FIELD(self, s32 *, 28) = 4;
            return;
        }
    }
    if (hasItem == 0)
        return;
    unitInfo = M2C_FIELD(M2C_FIELD(other, void **, 352), void **, 8);
    searchRange = *(u8 *)((u8 *)unitInfo + 111);
    if (((s32 (*)(void *, void *, void *, s32, s32))footprint_target_in_range)(selectedTile, selectedPos, unitPos, *(u8 *)((u8 *)unitInfo + 110), searchRange)) {
        M2C_FIELD(self, s32 *, 28) = 2;
        return;
    }
    {
        stack_pos_list_init(pathGrid, 1);
        collect_footprint_area_positions(pathGrid, selectedTile, selectedPos);
        tmp = board_pos_list_nearest_index(pathGrid, unitPos);
        if (tmp == -1) {
            sim_combat_hold_position_set_query_ref(self, get_current_ref());
            M2C_FIELD(self, s32 *, 28) = 4;
            stack_pos_list_destructor(pathGrid);
            return;
        }
        copy_byte_board_pos(pathPos, (void *)func_020ef4b4(pathGrid, tmp));
        if (step_toward_target_tile(candidatePos, other, pathPos, searchRange, 1)) {
            if (candidatePos[4] == unitPos[4] && candidatePos[5] == unitPos[5]) {
                M2C_FIELD(self, s32 *, 28) = 2;
                stack_pos_list_destructor(pathGrid);
                return;
            }
            if (func_020643c8(self, other, candidatePos, 2, 1)) {
                M2C_FIELD(self, s32 *, 28) = 1;
                stack_pos_list_destructor(pathGrid);
                return;
            }
            M2C_FIELD(self, s32 *, 80) = 0;
            sim_combat_hold_position_set_query_ref(self, get_current_ref());
            M2C_FIELD(self, s32 *, 28) = 4;
            stack_pos_list_destructor(pathGrid);
            return;
        } else if (func_020643c8(self, other, selectedPos, 2, 1)) {
            M2C_FIELD(self, s32 *, 28) = 1;
            stack_pos_list_destructor(pathGrid);
            return;
        }
        M2C_FIELD(self, s32 *, 80) = 0;
        sim_combat_hold_position_set_query_ref(self, get_current_ref());
        M2C_FIELD(self, s32 *, 28) = 4;
        stack_pos_list_destructor(pathGrid);
    }
}

/* Event-11 / action-kind-2 step handler for the combat hold-position command
 * (dispatched by sim_combat_hold_position_entity_command_slot_00). Branches on
 * the action's step at +44: IGNORE does nothing; COMMIT clears the one-shot flag
 * at +89 and enters COMBAT_HOLD_ST_ATTACK; REF_CHECK clears +70 while +71 is
 * clear, then -- if the one-shot flag at +89 was set -- clears it and enters
 * ATTACK, otherwise enters ATTACK only while +71 is clear. Any other step
 * finishes the command.
 * NOTE (same execution): no byte-identical twin -- the sibling step handlers
 * sim_combat_hold_entity_handle_action_variant_3,
 * sim_combat_move_entity_handle_action_variant_11 and
 * sim_patrol_entity_handle_action_variant_2 use other field offsets and state
 * codes. */
void sim_combat_hold_entity_handle_action_variant_2(void *command, void *action) {
    s32 step;

    step = M2C_FIELD(action, s32 *, COMBAT_HOLD_EVT_STEP);
    switch (step) { /* irregular */
    case COMBAT_HOLD_STEP_IGNORE:
        return;
    case COMBAT_HOLD_STEP_COMMIT:
        if (M2C_FIELD(command, u8 *, COMBAT_HOLD_U8_89) == 0) {
            return;
        }
        M2C_FIELD(command, u8 *, COMBAT_HOLD_U8_89) = 0U;
        M2C_FIELD(command, s32 *, COMBAT_HOLD_STATE_28) = COMBAT_HOLD_ST_ATTACK;
        return;
    case COMBAT_HOLD_STEP_REF_CHECK:
        if (M2C_FIELD(command, u8 *, COMBAT_HOLD_U8_71) == 0) {
            M2C_FIELD(command, s8 *, COMBAT_HOLD_U8_70) = 0;
        }
        if (M2C_FIELD(command, u8 *, COMBAT_HOLD_U8_89) != 0) {
            M2C_FIELD(command, u8 *, COMBAT_HOLD_U8_89) = 0U;
            M2C_FIELD(command, s32 *, COMBAT_HOLD_STATE_28) = COMBAT_HOLD_ST_ATTACK;
            return;
        }
        if (M2C_FIELD(command, u8 *, COMBAT_HOLD_U8_71) == 0) {
            M2C_FIELD(command, s32 *, COMBAT_HOLD_STATE_28) = COMBAT_HOLD_ST_ATTACK;
        }
        return;
    default:
        M2C_FIELD(command, s32 *, COMBAT_HOLD_STATE_28) = COMBAT_HOLD_ST_FINISHED;
        return;
    }
}
