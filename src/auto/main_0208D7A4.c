/* 3 functions from 0x0208D7A4 to 0x0208E604 (main), found by ds-decomp. */
/* Enemy AI action state machine: picks a chase/attack action each tick and drives the unit state and animation transitions. */
#include "common.h"
u64 s32_divmod(u32, u32);
extern u8 empty_action_desc[];

/* Choose and start an enemy unit's chase/attack action: resolve the acting unit's
 * current target, face it, plan a route toward it, and switch the unit animation to
 * attack (3, action state 1) when in range or run (2, action state 0) otherwise;
 * state 4 means there is no target. The animation-switch tail follows the same
 * sequence as user_job_attack_task_force_slot_01 and user_job_attack_task_force_slot_00. */
void user_job_attack_choose_action(int action) {
    u8 scratch[12];
    int target;
    int unit;

    target = resolve_unit_target(*(u32 *)(action + 4));
    if (target == 0) goto missing;
    *(u32 *)(action + 16) = *(u32 *)(target + 8);
    copy_byte_board_pos(scratch + 4, target + 28);
    user_job_plan_move_order(action, scratch + 4, 0, 0);
    *(u32 *)(*(int *)(action + 4) + 80) = 55;
    *(u8 *)(*(int *)(action + 4) + 146) = 10;
    if (func_0208fdf4(action) != 0 && *(u32 *)(target + 40) <= unit_refresh_target_value(*(u32 *)(action + 4))) {
        *(u32 *)(action + 24) = 1;
        unit = *(int *)(action + 4);
        if (*(int *)(unit + 16) == 3 || *(int *)(unit + 16) == 1) return;
        if (*(int *)(unit + 56) != 0) {
            scratch[1] = 3;
            if ((**(s32 (**)(u32, void *))**(u32 **)(unit + 56))(*(u32 **)(unit + 56), scratch + 1) == 0) return;
            *(u32 *)(unit + 20) = *(u32 *)(unit + 16);
            *(u32 *)(unit + 16) = scratch[1];
            *(u16 *)(unit + 12) = 0;
            return;
        }
        *(u32 *)(unit + 16) = 3;
        *(u16 *)(unit + 12) = 0;
        return;
    }
    *(u32 *)(action + 24) = 0;
    unit = *(int *)(action + 4);
    if (*(int *)(unit + 16) == 2) return;
    if (*(int *)(unit + 16) == 1) return;
    if (*(int *)(unit + 56) != 0) {
        scratch[0] = 2;
        if ((**(s32 (**)(u32, void *))**(u32 **)(unit + 56))(*(u32 **)(unit + 56), scratch) == 0) return;
        *(u32 *)(unit + 20) = *(u32 *)(unit + 16);
        *(u32 *)(unit + 16) = scratch[0];
        *(u16 *)(unit + 12) = 0;
        return;
    }
    *(u32 *)(unit + 16) = 2;
    *(u16 *)(unit + 12) = 0;
    return;
missing:
    *(u32 *)(action + 24) = 4;
}

/* Advance the attack-task-force user-job action by one tick: a five-state
 * machine (0 chase, 1 attack, 2 tracking-effect wait, 3 no target, 4 cancel/idle)
 * that resolves the unit's target, plans moves, picks a target tile and drives the
 * unit's action state/animation. NOTE (same execution): the vtable state-change
 * tail ("request state through the +56 vtable, else set state at +16 and clear the
 * +12 timer"), the tick-driven scatter-move commands and the case-0 attack entry
 * are shared with user_job_attack_choose_action, user_job_attack_slot_01 and the
 * interrupt check user_job_attack_task_force_slot_00; those siblings differ only
 * in which fields each state reads, and no byte-identical whole-function twin is
 * known. */
void user_job_attack_task_force_slot_01(int job)
{
  u8 scratch[160];
  int unit;
  u16 timer;
  u32 aux;
  u8 *refPtr;
  int result;
  int tmp;
  u32 value;
  int tmp2;
  s32 flag;

  *(u16 *)(job + JOB_TICK_OFF) = *(u16 *)(job + JOB_TICK_OFF) + 1;
  tmp = *(int *)(job + JOB_STATE_OFF);
  switch(tmp) {
  case 0:
  tmp2 = *(u16 *)(job + JOB_TICK_OFF);
  unit = resolve_unit_target(*(u32 *)(job + JOB_UNIT_OFF));
  if (unit == 0) {
    if (*(int *)(job + JOB_STATE_OFF) != 3) {
      *(u16 *)(job + JOB_TICK_OFF) = 0;
    }
    *(u32 *)(job + JOB_STATE_OFF) = 3;
    return;
  }
  if ((tmp2 == 1) || ((tmp2 % 4) == 0)) {
    result = func_0208fdf4(job);
    if (result == 0 || unit == 0) {
      return;
    }
    if (*(u32 *)(unit + UJ_TARGET_POWER) > *(u32 *)(*(int *)(job + JOB_UNIT_OFF) + UNIT_RANGE_OFF)) {
      return;
    }
    if (*(int *)(job + JOB_STATE_OFF) != 1) {
      *(u16 *)(job + JOB_TICK_OFF) = 0;
    }
    *(u32 *)(job + JOB_STATE_OFF) = 1;
    unit = *(int *)(job + JOB_UNIT_OFF);
    if (*(int *)(unit + UNIT_STATE_OFF) != 7 && *(int *)(unit + UNIT_STATE_OFF) != 1) {
      if (*(int *)(unit + UNIT_STATE_VTABLE_OFF) != 0) {
        (scratch + 8)[0] = 7;
        result = (**(s32 (**)(u32,void *))**(u32 **)(unit + UNIT_STATE_VTABLE_OFF))
                      (*(u32 **)(unit + UNIT_STATE_VTABLE_OFF),(scratch + 8));
        if (result != 0) {
          *(u32 *)(unit + UNIT_PREV_STATE_OFF) = *(u32 *)(unit + UNIT_STATE_OFF);
          *(u32 *)(unit + UNIT_STATE_OFF) = (u32)(scratch + 8)[0];
          *(u16 *)(unit + UNIT_STATE_TIMER_OFF) = 0;
        }
      } else {
        *(u32 *)(unit + UNIT_STATE_OFF) = 7;
        *(u16 *)(unit + UNIT_STATE_TIMER_OFF) = 0;
      }
    }
    func_0209c774(*(u32 *)(job + JOB_UNIT_OFF),1);
    return;
  }
  if ((unit != 0) && (unit = user_job_effects_ready(job), unit != 0)) {
    unit = *(int *)(job + JOB_UNIT_OFF);
    if ((25 < *(u16 *)(unit + UNIT_STATE_TIMER_OFF)) ||
       (value = *(u32 *)(unit + UNIT_RANGE_OFF), *(u32 *)(unit + UNIT_TARGET_DIST_OFF) <= value) ||
        (*(u16 *)(unit + UNIT_STATE_TIMER_OFF)>8 && (*(u32 *)(*(int *)(unit+UNIT_GRID_OFF)+8)&255)>1 && value>89)) {
      if (*(int *)(job + JOB_STATE_OFF) != 1) {
        *(u16 *)(job + JOB_TICK_OFF) = 0;
      }
      *(u32 *)(job + JOB_STATE_OFF) = 1;
      unit = *(int *)(job + JOB_UNIT_OFF);
      if (*(int *)(unit + UNIT_STATE_OFF) != 7 && *(int *)(unit + UNIT_STATE_OFF) != 1) {
        if (*(int *)(unit + UNIT_STATE_VTABLE_OFF) != 0) {
          scratch[7] = 7;
          result = (**(s32 (**)(u32,void *))**(u32 **)(unit + UNIT_STATE_VTABLE_OFF))
                        (*(u32 **)(unit + UNIT_STATE_VTABLE_OFF),&scratch[7]);
          if (result != 0) {
            *(u32 *)(unit + UNIT_PREV_STATE_OFF) = *(u32 *)(unit + UNIT_STATE_OFF);
            *(u32 *)(unit + UNIT_STATE_OFF) = (u32)scratch[7];
            *(u16 *)(unit + UNIT_STATE_TIMER_OFF) = 0;
          }
        } else {
          *(u32 *)(unit + UNIT_STATE_OFF) = 7;
          *(u16 *)(unit + UNIT_STATE_TIMER_OFF) = 0;
        }
      }
      func_0209c774(*(u32 *)(job + JOB_UNIT_OFF),1);
      return;
    }
  }
  timer = *(u16 *)(*(int *)(job + JOB_UNIT_OFF) + UNIT_STATE_TIMER_OFF);
  if (((timer + 1) % 8) == 0) {
    copy_byte_board_pos((scratch + 24),(s32)empty_action_desc);
    sim_scatter_move_entity_command(*(u32 *)(job + JOB_UNIT_OFF),0,(scratch + 24));
  }
  else if (25 < timer) {
    user_job_prune_res6_target_tiles(job);
  }
  unit = *(int *)(job + JOB_UNIT_OFF);
  result=*(int *)(unit+UNIT_STATE_OFF);
  if(result==2) goto case0_done;
  if(result==1) goto case0_done;
  if (*(int *)(unit + UNIT_STATE_VTABLE_OFF) != 0) {
  scratch[6] = 2;
  result = (**(s32 (**)(u32,void *))**(u32 **)(unit + UNIT_STATE_VTABLE_OFF))(*(u32 **)(unit + UNIT_STATE_VTABLE_OFF),&scratch[6]);
  if (result == 0) {
    return;
  }
  *(u32 *)(unit + UNIT_PREV_STATE_OFF) = *(u32 *)(unit + UNIT_STATE_OFF);
  *(u32 *)(unit + UNIT_STATE_OFF) = (u32)scratch[6];
  *(u16 *)(unit + UNIT_STATE_TIMER_OFF) = 0;
  return;
} else {
    *(u32 *)(unit + UNIT_STATE_OFF) = 2;
    *(u16 *)(unit + UNIT_STATE_TIMER_OFF) = 0;
    return;
  }

case0_done: return;
  case 1:
    result = *(s32 *)(job+JOB_UNIT_OFF);
    if (*(int *)(result + UNIT_STATE_OFF) == 5) {
      return;
    }
    tmp = resolve_unit_target(result);
    if (tmp == 0) {
      tmp = *(int *)(job + JOB_UNIT_OFF);
      if (*(int *)(tmp + UNIT_STATE_OFF) != 3 && *(int *)(tmp + UNIT_STATE_OFF) != 1) {
        if (*(int *)(tmp + UNIT_STATE_VTABLE_OFF) != 0) {
          scratch[5] = 3;
          result = (**(s32 (**)(u32,void *))**(u32 **)(tmp + UNIT_STATE_VTABLE_OFF))
                        (*(u32 **)(tmp + UNIT_STATE_VTABLE_OFF),&scratch[5]);
          if (result != 0) {
            *(u32 *)(tmp + UNIT_PREV_STATE_OFF) = *(u32 *)(tmp + UNIT_STATE_OFF);
            *(u32 *)(tmp + UNIT_STATE_OFF) = (u32)scratch[5];
            *(u16 *)(tmp + UNIT_STATE_TIMER_OFF) = 0;
          }
        } else {
          *(u32 *)(tmp + UNIT_STATE_OFF) = 3;
          *(u16 *)(tmp + UNIT_STATE_TIMER_OFF) = 0;
        }
      }
      if (*(int *)(job + JOB_STATE_OFF) != 3) {
        *(u16 *)(job + JOB_TICK_OFF) = 0;
      }
      *(u32 *)(job + JOB_STATE_OFF) = 3;
    }
    if (*(u16 *)(job + JOB_TICK_OFF) < 2) {
      user_job_pick_variant_by_unit_counts(job);
      copy_byte_board_pos((scratch + 40),(s32)empty_action_desc);
      tmp = user_job_pick_fallback_target(job,(scratch + 40));
      if (tmp != 0) {
        copy_byte_board_pos((scratch + 16),(scratch + 40));
        user_job_plan_move_order(job,(scratch + 16),1,1);
        tmp = *(int *)(job + JOB_UNIT_OFF);
        if (*(int *)(tmp + UNIT_STATE_OFF) == 7 || *(int *)(tmp + UNIT_STATE_OFF) == 1) {
          return;
        }
        if (*(int *)(tmp + UNIT_STATE_VTABLE_OFF) != 0) {
          scratch[4] = 7;
          result = (**(s32 (**)(u32,void *))**(u32 **)(tmp + UNIT_STATE_VTABLE_OFF))
                        (*(u32 **)(tmp + UNIT_STATE_VTABLE_OFF),&scratch[4]);
          if (result == 0) {
            return;
          }
          *(u32 *)(tmp + UNIT_PREV_STATE_OFF) = *(u32 *)(tmp + UNIT_STATE_OFF);
          *(u32 *)(tmp + UNIT_STATE_OFF) = (u32)scratch[4];
          *(u16 *)(tmp + UNIT_STATE_TIMER_OFF) = 0;
          return;
        }
        *(u32 *)(tmp + UNIT_STATE_OFF) = 7;
        *(u16 *)(tmp + UNIT_STATE_TIMER_OFF) = 0;
        return;
      }
      tmp = *(int *)(*(int *)(job + JOB_UNIT_OFF) + UNIT_STATE_OFF);
      if ((tmp == 1) ||
         (((*(u32 *)(*(int *)(*(int *)(job + JOB_UNIT_OFF) + UNIT_GRID_OFF) + 8) & 255) == 0 && (tmp != 2)))) {
        *(u32 *)(job + JOB_STATE_OFF) = 3;
        tmp = *(int *)(job + JOB_UNIT_OFF);
        if (*(int *)(tmp + UNIT_STATE_OFF) == 1) {
          return;
        }
        if (*(int *)(tmp + UNIT_STATE_VTABLE_OFF) != 0) {
        scratch[3] = 1;
        result = (**(s32 (**)(u32,void *))**(u32 **)(tmp + UNIT_STATE_VTABLE_OFF))
                      (*(u32 **)(tmp + UNIT_STATE_VTABLE_OFF),&scratch[3]);
        if (result == 0) {
          return;
        }
        *(u32 *)(tmp + UNIT_STATE_OFF) = (u32)scratch[3];
        *(u16 *)(tmp + UNIT_STATE_TIMER_OFF) = 0;
        return;
} else {
          unit_cancel_targets(tmp);
          *(u32 *)(tmp + UNIT_STATE_OFF) = 1;
          *(u16 *)(tmp + UNIT_STATE_TIMER_OFF) = 0;
          return;
        }
      }
    }
    tmp = *(int *)(job + JOB_UNIT_OFF);
    if (*(int *)(tmp + UNIT_STATE_OFF) == 9) {
      if (*(u8 *)(tmp + 93) != '\0') {
        tmp = unit_find_tracking_effect(tmp,*(u32 *)(tmp + 96));
        if (tmp && *(s32 *)(*(s32 *)(tmp+UNIT_STATE_VTABLE_OFF)+8)>0) flag=1; else flag=0;
        if (!flag) {
          if (*(int *)(job + JOB_STATE_OFF) != 2) {
            *(u16 *)(job + JOB_TICK_OFF) = 0;
          }
          *(u32 *)(job + JOB_STATE_OFF) = 2;
          return;
        }
      }
      if ((((s32)*(u16 *)(job + JOB_TICK_OFF) + 1) % 8) != 0) {
        return;
      }
      copy_byte_board_pos((scratch + 24),(s32)empty_action_desc);
      sim_scatter_move_entity_command(*(u32 *)(job + JOB_UNIT_OFF),0,(scratch + 24));
      return;
    }
    if (((s32)*(u16 *)(job + JOB_TICK_OFF) % 8) == 0) {
      if (*(u8 *)(tmp + 79) != '\0') {
        unit_try_enable_target_tracking(tmp,0);
      }
      squad_copy_refreshed_ref_pos((scratch + 8) + 2,*(u32 *)(job + JOB_UNIT_OFF));
      scratch[14] = (scratch + 8)[2];
      scratch[15] = scratch[11];
      aux = get_current_ref();
      flag = !same_unit_ref(&scratch[14],aux);
      if (flag) {
        user_army_squad_act_on_queried_unit(*(u32 *)(job + JOB_UNIT_OFF));
        return;
      }
    }
    action_pick_target_pos_from_queried_unit((scratch + 32),*(u32 *)(job + JOB_UNIT_OFF));
    pos_list_init((scratch + 96),1);
    (scratch + 8)[1] = 11;
    refPtr = (u8 *)get_current_ref();
    *(Vec2b *)(scratch+12) = *(Vec2b *)refPtr;
    tmp = 0;
    if (((u32)(s32_divmod(*(u16 *)(job + JOB_TICK_OFF), *(u32 *)(job + JOB_VARIANT_RESULT)) >> 32) == 0) &&
       (result = user_job_has_resource_tiles(job,(scratch + 32),(scratch + 8) + 1,(scratch + 96)), result != 0)) {
      array_u8_init((scratch + 72),1);
      array_u8_push((scratch + 72),3);
      array_u8_push((scratch + 72),20);
      array_u8_push((scratch + 72),25);
      array_u8_push((scratch + 72),4);
      array_u8_push((scratch + 72),2);
      if (*(u8 *)(job + TASK_FORCE_TARGET_PICKER_FLAG) != 0) {
        tmp = user_job_pick_target_tile_variant54(job, scratch+96,scratch+12);
      } else if (*(u8 *)(job + TASK_FORCE_RETRY_TIMER) != 0) {
        tmp = user_job_pick_target_tile_attack(job, scratch+96,scratch+12);
      } else {
        tmp = user_job_pick_target_tile(job,(scratch + 96),&scratch[12]);
      }
      if (tmp != 0) {
        array_u8_push((scratch + 72),16);
        tmp2 = *(int *)(job + JOB_UNIT_OFF);
        result = *(int *)(tmp2 + UNIT_STATE_OFF);
        if (result != 8 && result != 1) {
          if (*(int *)(tmp2 + UNIT_STATE_VTABLE_OFF) != 0) {
            scratch[2] = 8;
            result = (**(s32 (**)(u32,void *))**(u32 **)(tmp2 + UNIT_STATE_VTABLE_OFF))
                          (*(u32 **)(tmp2 + UNIT_STATE_VTABLE_OFF),&scratch[2]);
            if (result != 0) {
              *(u32 *)(tmp2 + UNIT_PREV_STATE_OFF) = *(u32 *)(tmp2 + UNIT_STATE_OFF);
              *(u32 *)(tmp2 + UNIT_STATE_OFF) = (u32)scratch[2];
              *(u16 *)(tmp2 + UNIT_STATE_TIMER_OFF) = 0;
            }
          } else {
            *(int *)(tmp2 + UNIT_PREV_STATE_OFF) = result;
            *(u32 *)(tmp2 + UNIT_STATE_OFF) = 8;
            *(u16 *)(tmp2 + UNIT_STATE_TIMER_OFF) = 0;
          }
        }
        array_u8_copy_ctor((scratch + 48),(scratch + 72));
        issue_selected_units_command(*(u32 *)(job + JOB_UNIT_OFF),(scratch + 48),15,(scratch + 32),scratch+12,20);
        byte_vector_dtor((scratch + 48));
      }
      byte_vector_dtor((scratch + 72));
    }
    if (tmp == 0) {
      user_job_pick_fallback_action(job);
    }
    func_0209b97c(*(u32 *)(job + JOB_UNIT_OFF));
    if ((s32)*(u16 *)(job + JOB_TICK_OFF) % 20 == 0) {
      if (*(u8 *)(job+TASK_FORCE_RETRY_TIMER) || *(u8 *)(job+TASK_FORCE_TARGET_PICKER_FLAG)) {
        user_job_prune_res6_target_tiles(job);
      }
      result = func_0208fdf4(job);
      if (result == 0) {
        aux = get_other_team_state(job + 8);
        value = inventory_count_free_in_category(aux,1);
        if (((6 < value) && (*(int *)((result=*(int *)(job+JOB_UNIT_OFF)) + UNIT_STATE_OFF) == 11)) &&
           (result = func_0209cf68(result), result == 0)) {
          if (*(int *)(job + JOB_STATE_OFF) != 0) {
            *(u16 *)(job + JOB_TICK_OFF) = 0;
          }
          *(u32 *)(job + JOB_STATE_OFF) = 0;
        }
        stack_array_entity_ref_slot_00((scratch + 96));
        return;
      }
      if (*(u8 *)(job + TASK_FORCE_RETRY_TIMER) == '\0') {
        unit_try_enable_target_tracking(*(u32 *)(job + JOB_UNIT_OFF),0);
      }
    }
    result = *(int *)(job + JOB_UNIT_OFF);
    tmp = *(int *)(result + UNIT_STATE_OFF);
    if (tmp != 7 && tmp != 11 && *(u8 *)(result+UNIT_RES_TYPE)==0) {
if (tmp != 7 && tmp != 1) {
      if (*(int *)(result + UNIT_STATE_VTABLE_OFF) != 0) {
        scratch[1] = 7;
        tmp = (**(s32 (**)(u32,void *))**(u32 **)(result + UNIT_STATE_VTABLE_OFF))
                      (*(u32 **)(result + UNIT_STATE_VTABLE_OFF),&scratch[1]);
        if (tmp != 0) {
          *(u32 *)(result + UNIT_PREV_STATE_OFF) = *(u32 *)(result + UNIT_STATE_OFF);
          *(u32 *)(result + UNIT_STATE_OFF) = (u32)scratch[1];
          *(u16 *)(result + UNIT_STATE_TIMER_OFF) = 0;
        }
      } else {
        *(u32 *)(result + UNIT_STATE_OFF) = 7;
        *(u16 *)(result + UNIT_STATE_TIMER_OFF) = 0;
      }
    }
} else {
      if ((tmp == 11) &&
         ((tmp = func_0209cf68(result), tmp == 0 && (((s32)*(u16 *)(job + JOB_TICK_OFF) % 8) == 0)))) {
        copy_byte_board_pos((scratch + 24),(s32)empty_action_desc);
        sim_scatter_move_entity_command(*(u32 *)(job + JOB_UNIT_OFF),1,(scratch + 24));
      }
    }
    stack_array_entity_ref_slot_00((scratch + 96));
    return;
  case 2:
    result = *(int *)(job + JOB_UNIT_OFF);
    if (*(u8 *)(result+93)!=0) {
    tmp = unit_find_tracking_effect(result,*(u32 *)(result + 96));
    if (tmp && *(s32 *)(*(s32 *)(tmp+UNIT_STATE_VTABLE_OFF)+8)>0) flag=1; else flag=0;
    if (flag) {
      if (*(int *)(job + JOB_STATE_OFF) != 1) {
        *(u16 *)(job + JOB_TICK_OFF) = 0;
      }
      *(u32 *)(job + JOB_STATE_OFF) = 1;
    }
    } else {

      if (tmp != 1) {
        *(u16 *)(job + JOB_TICK_OFF) = 0;
      }
      *(u32 *)(job + JOB_STATE_OFF) = 1;
      return;
        }
    value = (u32)*(u16 *)(job + JOB_TICK_OFF);
    if ((s32)value % 7 != 0) {
      return;
    }
    copy_byte_board_pos((scratch + 24),(s32)empty_action_desc);
    sim_scatter_move_entity_command(*(u32 *)(job + JOB_UNIT_OFF),0,(scratch + 24));
    return;
  case 3:
    if (*(u16 *)(job + JOB_TICK_OFF) <= 5) {
      return;
    }
    if (tmp != 4) {
      *(u16 *)(job + JOB_TICK_OFF) = 0;
    }
    *(u32 *)(job + JOB_STATE_OFF) = 4;
    return;
  case 4:
    unit_cancel_target_and_tracking(*(u32 *)(job + JOB_UNIT_OFF));
    tmp = *(int *)(job + JOB_UNIT_OFF);
    if (*(int *)(tmp + UNIT_STATE_OFF) == 1) {
      return;
    }
    if (*(int *)(tmp + UNIT_STATE_VTABLE_OFF) != 0) {
      scratch[0] = 1;
      result = (**(s32 (**)(u32,void *))**(u32 **)(tmp + UNIT_STATE_VTABLE_OFF))
                    (*(u32 **)(tmp + UNIT_STATE_VTABLE_OFF),&scratch[0]);
      if (result == 0) {
        return;
      }
      *(u32 *)(tmp + UNIT_STATE_OFF) = (u32)scratch[0];
      *(u16 *)(tmp + UNIT_STATE_TIMER_OFF) = 0;
      return;
    }
    unit_cancel_targets(tmp);
    *(u32 *)(tmp + UNIT_STATE_OFF) = 1;
    *(u16 *)(tmp + UNIT_STATE_TIMER_OFF) = 0;
  default:
    return;
  }
}

/* Decide whether an enemy-AI event may interrupt this job: most kinds are
 * accepted outright, kinds 1 and 7 switch the job state, and kind 3 forces the
 * state only when no target resolves.  Very close to user_job_attack_slot_00,
 * but that one reads the target's +40 distance and re-checks unit state 5 in
 * case 7, so their execution differs. */
s32 user_job_attack_task_force_slot_00(void *action, u8 *kindPtr) {
    s32 user_job_effects_ready(void *);
    s32 resolve_unit_target(void *);
    s32 target;
    u8 eventKind;
    s32 unitState;
    void *unit;

    eventKind = *kindPtr;
    if (eventKind == 5) return 1;
    unit = M2C_FIELD(action, void **, JOB_UNIT_OFF);
    unitState = M2C_FIELD(unit, s32 *, UNIT_STATE_OFF);
    if (unitState == 5) return 1;
    switch (eventKind) {
    case 1:
        if (M2C_FIELD(action, s32 *, JOB_STATE_OFF) != 3) M2C_FIELD(action, s16 *, JOB_TICK_OFF) = 0;
        M2C_FIELD(action, s32 *, JOB_STATE_OFF) = 3; return 1;
    case 4: return 1;
    case 5: return 1;
    case 2: return 1;
    case 3:
        target = resolve_unit_target(unit);
        if (target && user_job_effects_ready(action)) {
            unit = M2C_FIELD(action, void **, JOB_UNIT_OFF);
            if (M2C_FIELD(unit, u32 *, 24) <= M2C_FIELD(unit, u32 *, UNIT_RANGE_OFF) || M2C_FIELD(unit, u16 *, UNIT_STATE_TIMER_OFF) > UNIT_STATE_TIMER_MAX) return 1;
        }
        if (target == 0) {
            if (M2C_FIELD(action, s32 *, JOB_STATE_OFF) != 3) M2C_FIELD(action, s16 *, JOB_TICK_OFF) = 0;
            M2C_FIELD(action, s32 *, JOB_STATE_OFF) = 3;
        }
        break;
    case 9: return 1;
    case 7:
        if (M2C_FIELD(action, s32 *, JOB_STATE_OFF) != 1) M2C_FIELD(action, s16 *, JOB_TICK_OFF) = 0;
        M2C_FIELD(action, s32 *, JOB_STATE_OFF) = 1;
        return 1;
    case 10: return 1;
    case 8:
        switch (unitState) { case 7: case 10: case 11: return 1; default: return 0; }
    case 11: return 1;
    case 0: default: return 0;
    case 6: break;
    }
    return 0;
}

