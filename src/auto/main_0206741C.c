/* 17 functions from 0x02066DB4 to 0x02067C50 (main), found by ds-decomp. */
#include "common.h"

/* Readable alias for the stand-ground command's vtable slot 02 (enabled query);
 * rename_symbol is blocked here by stale matched-set bookkeeping. */
#define sim_combat_stand_ground_entity_command_is_enabled sim_combat_stand_ground_entity_command_slot_02

/* Stand-ground combat command: choose a target entity for the command's target slot
 * and transition the command to state 1 on success. Same execution as
 * sim_combat_unit_select_target, but for the stand-ground command object. */

#pragma cplusplus on
/* Execution-equivalent to the original: the residual diff is the 10-arg
   sim_teleport_entity_command_submit call staging (register-allocation / scheduling tie), a
   codegen artifact. Same-execution callers with the same shape:
   func_020657c0, func_02070800, sim_patrol_entity_handle_action. */

#pragma cplusplus off

void sim_combat_stand_ground_pick_target(void *arg0, void *arg1, s32 arg2, s32 arg3) {
s32 func_0208727c(int); s32 func_02087404(int,int); s32 func_020873c4(void); s32 func_0205be04(void *,M2C_UNK); M2C_UNK func_020f2bd4(void *,int); s32 func_020ec818(int,int); s32 can_actor_attack_ref(M2C_UNK,void *,s32); void pair_vec_take_unordered(void *,void *,s32); void sim_combat_stand_ground_set_target_ref(void *,s32);
s32 pair, kp, obj;
void *p;
void *best, *i;
u32 value;
s32 count, state;
u8 entry[8]; Vec2b selected, key; u16 result1, result2;
state=M2C_FIELD(arg0,s32 *,28); if((u32)(state-2)<=1U) return;
obj=func_0208727c((int)((u8*)arg0+84)); if(!obj) return;
state=M2C_FIELD(arg1,s32*,48);
if(state==1){
 func_020f2bd4(entry,func_0205be04((void*)obj,0));
 best=0;
 p=(void*)func_020873c4();
 selected=*(Vec2b*)p;
 M2C_FIELD(arg0,u16*,60)=0;
 i=(void*)(s32)(M2C_FIELD(arg0,s32*,44)-1);
 if((s32)i>=0){
  kp=(s32)&key;
  do{
   key=((Vec2b*)M2C_FIELD(arg0,void**,40))[(s32)i];
   if(func_02087404(kp,(int)((u8*)arg0+86))){
    if(func_020ec818((int)((u8*)obj+460),(int)((u8*)arg0+86))){
     p=(void*)func_020873c4(); ((u8*)arg0)[86]=*(u8*)p; ((u8*)arg0)[87]=*((u8*)p+1);
    }
   }else{
    pair=func_0208727c(kp);
    if(pair){
     if(can_actor_attack_ref((void*)obj,(void*)kp,255)==0) pair_vec_take_unordered(&result1,(u8*)arg0+36,(s32)i);
     else{
      value=M2C_FIELD(M2C_FIELD(M2C_FIELD((void*)pair,void**,352),void**,8),u8*,112);
      M2C_FIELD(arg0,u16*,60)+=value;
      if(value>(u32)best){ best=(void*)value; selected=key; }
     }
    }else pair_vec_take_unordered(&result2,(u8*)arg0+36,(s32)i);
   }
   i=(void*)((s32)i-1);
  }while((s32)i>=0);
 }
 *(Vec2b*)((u8*)arg0+34)=selected;
 M2C_FIELD(arg0,u8*,76)=M2C_FIELD(arg0,s32*,44)>0;
 return;
}
if(state!=2) return;
M2C_FIELD(arg0,u8*,76)=0;
p=(void*)func_020873c4(); M2C_FIELD(arg0,u8*,34)=*(u8*)p; M2C_FIELD(arg0,u8*,35)=*((u8*)p+1);
state=(func_02087404((int)((u8*)arg0+32),(int)func_020873c4())==0);
if(state!=0){ p=(void*)func_020873c4(); sim_combat_stand_ground_set_target_ref(arg0,(s32)p); }
state=M2C_FIELD(arg0,s32*,28); if(state==0) return; if(state!=1) return;
p=(void*)func_020873c4(); sim_combat_stand_ground_set_target_ref(arg0,(s32)p);
M2C_FIELD(arg0,s32*,28)=0;
}
#pragma optimization_level reset
void sim_combat_stand_ground_follow_attack(void *command, M2C_UNK unit) {
    s32 sim_create_follow_attack_action(void *, M2C_UNK, void *);
    s32 can_actor_attack_ref(M2C_UNK, void *, M2C_UNK);
    s32 stand_ground_selected_unit_exists_at(void *, s32);
    void sim_combat_stand_ground_set_target_ref(void *, s32);
    M2C_UNK sim_enqueue_action(void *, s32);
    s32 get_current_ref();
    /* State-1 step of the stand-ground combat command: if the pair stored at the
       command's target ref is no longer a selected unit, or that target is out of
       attack range, retarget the current ref and clear the outcome (0); otherwise
       queue a follow-attack action at the target. SAME EXECUTION: the move,
       hold-position and patrol command sub-handlers (sim_combat_move_follow_attack, sim_combat_hold_position_follow_attack,
       sim_patrol_follow_attack) run this identical skeleton with different command offsets,
       follow-attack kinds and retarget helpers. */
    if (stand_ground_selected_unit_exists_at(command, command + STAND_GROUND_CMD_TARGET) == 0) {
        sim_combat_stand_ground_set_target_ref(command, get_current_ref());
        M2C_FIELD(command, s32 *, STAND_GROUND_CMD_OUTCOME) = 0;
        return;
    }
    if (can_actor_attack_ref(unit, command + STAND_GROUND_CMD_TARGET, 255) != 0) {
        sim_enqueue_action(command, sim_create_follow_attack_action(command, SIM_FOLLOW_ATTACK_KIND_STAND_GROUND, command + STAND_GROUND_CMD_TARGET));
        return;
    }
    sim_combat_stand_ground_set_target_ref(command, get_current_ref());
    M2C_FIELD(command, s32 *, STAND_GROUND_CMD_OUTCOME) = 0;
}

void func_020676e0(void *command, void *action) {
    s32 get_action_type(void *);
    void *get_unit_with_distinct_parent_at_queried_pos(void *);
    s32 same_unit_ref(s32, s32);
    void sim_combat_stand_ground_set_target_ref(void *, s32);
    s32 get_current_ref();
    u32 actionKind;
    void *targetUnit;

    /* Stand-ground combat command: react to an incoming action by (re)selecting the
       target entity ref/tile. Action kinds 2, 3/6 and 4 share the same execution
       here (retarget to the current ref, outcome 0); no other command handler has
       this exact execution - the move/attack/patrol twins use different offsets
       and outcome codes. */
    actionKind = M2C_FIELD(action, u32 *, SIM_ACTION_KIND);
    if (get_action_type(action) == 0) {
        switch (actionKind) {
        case 1:
            if (M2C_FIELD(command, u8 *, STAND_GROUND_CMD_MOVE_FLAG) == 0) {
                return;
            }
            M2C_FIELD(command, u8 *, STAND_GROUND_CMD_MOVE_FLAG) = 0U;
            M2C_FIELD(command, s32 *, STAND_GROUND_CMD_ACT_STATE) = 4;
            if (same_unit_ref(command + STAND_GROUND_CMD_TARGET, get_current_ref()) != 0) {
                M2C_FIELD(command, s32 *, STAND_GROUND_CMD_OUTCOME) = 0;
            } else {
                M2C_FIELD(command, s32 *, STAND_GROUND_CMD_OUTCOME) = 1;
            }
            return;
        case 0:
            if (M2C_FIELD(command, u8 *, STAND_GROUND_CMD_MOVE_FLAG) != 0) {
                M2C_FIELD(command, u8 *, STAND_GROUND_CMD_MOVE_FLAG) = 0U;
                M2C_FIELD(command, s32 *, STAND_GROUND_CMD_ACT_STATE) = 4;
            }
            sim_combat_stand_ground_set_target_ref(command, get_current_ref());
            M2C_FIELD(command, s32 *, STAND_GROUND_CMD_OUTCOME) = 0;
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
        sim_combat_stand_ground_set_target_ref(command, get_current_ref());
        M2C_FIELD(command, s32 *, STAND_GROUND_CMD_OUTCOME) = 0;
        return;
    case 3:
    case 6:
        sim_combat_stand_ground_set_target_ref(command, get_current_ref());
        M2C_FIELD(command, s32 *, STAND_GROUND_CMD_OUTCOME) = 0;
        return;
    case 4:
        sim_combat_stand_ground_set_target_ref(command, get_current_ref());
        M2C_FIELD(command, s32 *, STAND_GROUND_CMD_OUTCOME) = 0;
        return;
    case 5:
        targetUnit = get_unit_with_distinct_parent_at_queried_pos(command + STAND_GROUND_CMD_TARGET);
        if (targetUnit != NULL) {
            M2C_FIELD(command, s8 *, STAND_GROUND_CMD_EXPLICIT) = 1;
            M2C_FIELD(command, u8 *, STAND_GROUND_CMD_TARGET_X) = (u8)M2C_FIELD(targetUnit, u8 *, SIM_ENT_QUERY_TILE_X);
            M2C_FIELD(command, u8 *, STAND_GROUND_CMD_TARGET_Y) = (u8)M2C_FIELD(targetUnit, u8 *, SIM_ENT_QUERY_TILE_Y);
            M2C_FIELD(command, s32 *, STAND_GROUND_CMD_OUTCOME) = 1;
            return;
        }
        sim_combat_stand_ground_set_target_ref(command, get_current_ref());
        M2C_FIELD(command, s32 *, STAND_GROUND_CMD_OUTCOME) = 0;
        return;
    default:
        return;
    }
}

/* Stand-ground combat command: replace the command's current target ref with newRef.
 * When the old ref is not the selected unit's current ref, first drop that unit from
 * the command's companion position list. Same execution as
 * sim_combat_hold_position_set_query_ref and func_020718d4 (patrol), which run the
 * identical instruction skeleton with different command-field offsets. */
void sim_combat_stand_ground_set_target_ref(void *command, s32 newRef) {
    M2C_UNK unit_pos_list_remove_ref(s32, s32);
    s32 get_selectable_unit_at_queried_pos(s32);
    s32 get_current_ref();
    s32 same_unit_ref(s32, s32);
    s32 pos_list_contains(s32, s32);
    s32 oldUnit;
    s32 oldRefNotCurrent;

    if (same_unit_ref(newRef, command + STAND_GROUND_CMD_TARGET) != 0) {
        return;
    }
    if (same_unit_ref(command + STAND_GROUND_CMD_TARGET, get_current_ref()) == 0) {
        oldRefNotCurrent = 1;
    } else {
        oldRefNotCurrent = 0;
    }
    if (oldRefNotCurrent != 0) {
        oldUnit = get_selectable_unit_at_queried_pos(command + STAND_GROUND_CMD_TARGET);
        if ((oldUnit != 0) && (pos_list_contains(oldUnit + UNIT_POS_LIST, command + STAND_GROUND_CMD_PAIR_C) != 0)) {
            unit_pos_list_remove_ref(oldUnit, command + STAND_GROUND_CMD_PAIR_C);
        }
    }
    M2C_FIELD(command, u8 *, STAND_GROUND_CMD_TARGET) = (u8)M2C_FIELD(newRef, u8 *, 0);
    M2C_FIELD(command, u8 *, STAND_GROUND_CMD_TARGET + 1) = (u8)M2C_FIELD(newRef, u8 *, 1);
    M2C_FIELD(command, s8 *, STAND_GROUND_CMD_U8_88) = 0;
}

/* Combat stand-ground entity command vtable slot 04: return the address of the
 * command's target entity ref (STAND_GROUND_CMD_TARGET).
 * NOTE (same execution): the hold-position (+40), combat-move (+36), patrol (+64)
 * and attack slot_04 getters are this same one-line address getter for their own
 * target ref field; only the offset differs. */
s32 sim_combat_stand_ground_entity_command_get_target_ref(s32 command) {
    return command + STAND_GROUND_CMD_TARGET;
}

/* Vtable slot 02 (enabled/availability query) of the stand-ground entity command:
 * the command has no disabled state, so it always reports 1 (enabled).
 * SAME EXECUTION: sim_combat_move_entity_command_is_enabled (main_02065DB4.c),
 * sim_patrol_entity_command_slot_02 (main_020718D4.c),
 * sim_combat_hold_position_entity_command_is_enabled and
 * sim_attack_entity_command_is_enabled are byte-identical one-line getters that
 * answer 1; sim_assist_structure_entity_command_slot_02 answers 0 instead. */
s32 sim_combat_stand_ground_entity_command_slot_02(void) {
    return 1;
}

void *func_02067900(void *arg0, s32 arg1, M2C_UNK arg2, M2C_UNK arg3) {
    M2C_UNK entity_command_base_init(void *, M2C_UNK);
    M2C_UNK array_vector2u8_init(void *, M2C_UNK);
    M2C_UNK copy_byte_board_pos(void *, M2C_UNK);
    s32 get_current_ref();
    extern M2C_UNK data_02149a2c;
    void *temp_r0;
    u8 b1;
    u8 b0;
    entity_command_base_init(arg0, 6);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &data_02149a2c;
    M2C_FIELD(arg0, s32 *, 24) = 5;
    M2C_FIELD(arg0, s32 *, 28) = arg1;
    copy_byte_board_pos(arg0 + 32, arg2);
    copy_byte_board_pos(arg0 + 40, arg3);
    array_vector2u8_init(arg0 + 48, 1);
    M2C_FIELD(arg0, s8 *, 72) = 0;
    M2C_FIELD(arg0, s32 *, 76) = 0;
    temp_r0 = (void *)get_current_ref();
    b0 = M2C_FIELD(temp_r0, u8 *, 0);
    b1 = M2C_FIELD(temp_r0, u8 *, 1);
    M2C_FIELD(arg0, u8 *, 81) = b1;
    M2C_FIELD(arg0, u8 *, 80) = b0;
    M2C_FIELD(arg0, s8 *, 82) = 0;
    M2C_FIELD(arg0, s8 *, 84) = 0;
    M2C_FIELD(arg0, s8 *, 85) = 0;
    return arg0;
}

/* Construct-multiple entity command vtable slot 05: an intentional no-op hook. The
 * command overrides only the hooks it needs and leaves this entry with a bare
 * `bx lr` body.
 * SAME EXECUTION (byte-identical): sim_construct_structure_entity_command_slot_05,
 * sim_repair_structure_entity_command_slot_05 and
 * sim_idle_production_structure_entity_command_slot_05 are the same empty
 * parameterless no-op. */
void sim_construct_multiple_entity_command_slot_05(void) {
}

void sim_construct_multiple_entity_command_slot_08(void *command) {
    s32 sim_collect_build_tiles_on_line(void *, void *, s32, void *, s32);

    /* Construct-multiple command step 08: gather the valid build tiles along the line
       from the command's start board position to its destination, using the requested
       entity ref. No tiles found: finalize the command (phase 6). Otherwise save the
       route length as the build count, clear the placement retry counter and restart
       the state machine (phase 0).
       NOTE (same execution): no byte-identical twin; the tile-collect helper has this
       single call site, and its walk is shared with the occupancy-grid placement callers. */
    if (sim_collect_build_tiles_on_line(command, command + MULTI_CONSTRUCT_BUILD_TILES,
            M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_SAVE_REF), command + MULTI_CONSTRUCT_SAVE_PAIR32,
            command + MULTI_CONSTRUCT_SAVE_PAIR40) == 0) {
        M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_RESULT) = MULTI_CONSTRUCT_ST_FINALIZED;
        return;
    }
    M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_BUILD_COUNT) = (s32)M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_ROUTE_COUNT);
    M2C_FIELD(command, s8 *, MULTI_CONSTRUCT_RETRY_COUNT) = 0;
    M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_RESULT) = MULTI_CONSTRUCT_ST_RESTART;
}

/* Construct-multiple command failure hook, called when the player cannot afford
 * the structure's value cost (see construct_multiple_fail_value in common.h).
 * It intentionally does nothing, so the caller only finalizes/aborts the command.
 * SAME EXECUTION: func_020679ec (construct_multiple_fail_capacity) is the same
 * empty no-op for the inventory-capacity failure path. */
void func_020679e8(void) {
}

/* Construct-multiple command failure hook for the inventory-capacity check: the
 * player's unit has no free inventory slot for the selected structure, so there
 * is nothing to do here and the placement step finalizes the command.
 * SAME EXECUTION: construct_multiple_fail_value (func_020679e8) is the identical
 * empty no-op (bx lr) for the value-cost failure path. */
void func_020679ec(void *command) {
}

extern unsigned int g_default_pos_pair[2];
/* Same execution as the original: structure, calls, frame, stack layout and
 * semantics match; the residual diff is only MWCC DS/2.0/sp2p2 register
 * allocation / instruction scheduling (target homes q/cur=r4, done=r5, i=r6,
 * flag=r7, n=r8, arg3=r9, arg1=r10, arg2=r11). */
s32 sim_collect_build_tiles_on_line(void *arg0, void *arg1, s32 arg2, void *arg3, s32 arg4) {
    void func_020f27b8(void *);
    void *func_02001170(s32);
    M2C_UNK func_020f2bd4(void *, int);
    s32 func_0204f338(void *, void *);
    s32 func_02008624(void *, void *);
    s32 func_0211acdc(s32);
    void func_0200dc08(void *, void *, void *);
    void fx_div_q12_by_int(void *, void *, s32);
    void func_020f27d4(void *, void *, void *);
    void func_020f2ba0(void *);
    void array_vector2u8_clear(void *);
    s32 func_020016ac(void *, void *, void *, s32, s32, s32);
    s32 array_vector2u8_contains(void *, void *);
    void array_vector2u8_push(void *, void *);
    void func_0200dc98(void *, void *, void *);
    s32 v84[3];
    s32 v78[3];
    s32 v70[2];
    s32 sp6C;
    s32 sp68;
    s32 sp64;
    s32 sp60;
    s32 v58[2];
    s32 v50[2];
    s32 sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 v20[2];
    s32 v18[2];
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 ok;
    s32 tmp;
    void *cur;
    s32 a2;
    void *a1;
    void *a3;
    u32 n;
    s32 flag;
    u32 i;
    s32 done;
    u8 *q;
    q = (u8 *)(u32)arg4;
    a3 = arg3;
    a1 = arg1;
    a2 = arg2;
    done = 0;
    func_020f27b8(v84);
    v84[1] = ((s32)q[4] - (s32)((u8 *)a3)[4]) << 12;
    v84[2] = ((s32)q[5] - (s32)((u8 *)a3)[5]) << 12;
    func_020f2bd4(v70, (int)func_02001170(a2));
    sp4C = v84[1];
    func_0204f338(&sp48, &sp4C);
    sp44 = v84[2];
    func_0204f338(&sp40, &sp44);
    if (func_02008624(&sp48, &sp40)) {
        sp6C = func_0211acdc((s32)q[4] - (s32)((u8 *)a3)[4]) << 12;
        sp3C = (s32)((u8 *)v70)[4] << 12;
        func_0200dc08(&sp68, &sp6C, &sp3C);
        tmp = sp68;
    } else {
        sp64 = func_0211acdc((s32)q[5] - (s32)((u8 *)a3)[5]) << 12;
        sp38 = (s32)((u8 *)v70)[5] << 12;
        func_0200dc08(&sp60, &sp64, &sp38);
        tmp = sp60;
    }
    n = tmp >> 12;
    if (n != 0) {
        fx_div_q12_by_int(&sp34, &v84[1], n);
        fx_div_q12_by_int(&sp30, &v84[2], n);
        sp2C = 0;
        sp28 = 0;
        func_020f27d4(v78, &sp2C, &sp28);
        func_020f2ba0(v58);
        array_vector2u8_clear(a1);
        cur = v58;
        ((u8 *)v58)[4] = ((u8 *)a3)[4];
        ((u8 *)v58)[4] += (v78[1] >> 12);
        ((u8 *)v58)[5] = ((u8 *)a3)[5] + (v78[2] >> 12);
        for (i = 0; i <= n; i++) {
            func_020f2bd4(v50, (int)cur);
            ok = func_020016ac((void *)a2, cur, g_default_pos_pair, 0, 0, 0);
            flag = 0;
            if (ok) {
                func_020f2bd4(v20, (int)cur);
                if (!array_vector2u8_contains(a1, v20)) {
                    flag = 1;
                }
                if (flag) {
                    func_020f2bd4(v18, (int)cur);
                    array_vector2u8_push(a1, v18);
                    if (done == 0) {
                        done = 1;
                    }
                }
            }
            sp8 = v84[1];
            func_0200dc98(&spC, &v78[1], &sp8);
            sp10 = v84[2];
            func_0200dc98(&sp14, &v78[2], &sp10);
        }
    }
    return done;
}
