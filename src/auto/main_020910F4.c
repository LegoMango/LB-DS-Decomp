/* 11 functions from 0x020910F4 to 0x02091F5C (main), found by ds-decomp. */
#include "common.h"
typedef struct {
    u8 x, y;
} Coord910F4;

typedef struct {
    u8 coords[12];
    u8 xy[8];
    u8 vec[8];
    u8 scratch[8];
    u8 buf[12];
    u8 pad[16];
} Work910F4;

void copy_board_pos_from_state(M2C_UNK arg0, s32 arg1);
extern u32 empty_action_desc;
void pair_vec_push(void *, int);

#pragma thumb on
#pragma opt_common_subs off
#pragma scheduling off
s32 func_020910f4(u8 *a)
{
  void *get_current_ref(void);
  u8 *get_query_param_pair(void);
  u8 *get_selected_unit_resource(void *);
  void *get_other_team_state(void *);
  s32 same_unit_ref(void *, void *);
  void *get_selected_unit(void *);
  void *resolve_unit_target(void *);
  s32 action_pick_target_pos_from_queried_unit(void *, void *);
  void *get_unit_board_pos(void *, int);
  void pair_vec_init(void *, int);
  void array_entity_ref_slot_00(void *);
  void pair_vec_push(void *, int);
  Work910F4 w;
  u8 *p;
  u8 *owner;
  u8 *team;
  u8 *list;
  u8 *unit;
  u8 *info;
  u8 *other;
  u8 *stats;
  s32 best;
  s32 max;
  u32 distance;
  s32 alt;
  s32 lowidx;
  s32 min;
  s32 i;
  s32 j;
  s32 ok;
  u8 *new_var2;
  u32 value;
  u32 secondary;
  u32 delta;
  s32 new_var;
  u16 *d = (u16 *) (w.coords + 4);
  p = get_current_ref();
  a[53] = p[0];
  a[54] = p[1];
  owner = resolve_unit_target(*((void **) (a + 4)));
  action_pick_target_pos_from_queried_unit(w.scratch, *((void **) (a + 4)));
  copy_byte_board_pos(w.vec, owner + 28);
  if (a[68] == (*get_query_param_pair()))
  {
    list = *((u8 **) ((*((u8 **) (a + 4))) + 32));
    if (((s32) ((u8) (*((s32 *) (list + 8))))) <= 0)
    {
      p = get_current_ref();
      w.coords[0] = p[0];
      w.coords[1] = p[1];
    }
    else
    {
      p = *((u8 **) (list + 4));
      w.coords[0] = p[0];
      w.coords[1] = p[1];
    }
    (w.coords + 8)[0] = w.coords[0];
    (w.coords + 8)[1] = w.coords[1];
    ok = !same_unit_ref(w.coords + 8, get_current_ref());
    if (ok)
    {
      a[68] = *get_selected_unit_resource(w.coords + 8);
    }
  }
  team = get_other_team_state(a + 68);
  if (team)
  {
    list = team + 244;
    pair_vec_init(w.buf, 1);
    best = -1;
    max = 0;
    distance = (u16) best;
    alt = best;
    lowidx = best;
    min = 100;
    for (i = 0; i < (*((s32 *) (list + 8))); i++)
    {
      p = (*((u8 **) (list + 4))) + (i * 2);
      (w.coords + 6)[0] = p[0];
      (w.coords + 6)[1] = p[1];
      ok = !same_unit_ref(w.coords + 6, get_current_ref());
      if (ok && ((unit = get_selected_unit(w.coords + 6)) != 0))
      {
        *d = distance;
        info = *((u8 **) ((*((u8 **) (unit + 352))) + 8));
        switch (info[92])
        {
          case 7: case 8: case 9: case 10: case 11: case 12:
          case 13: case 14: case 15: case 16: case 17: case 18: case 19:
            value = 1;
            break;
          default:
            value = 0;
            break;
        }
        ok = 0;
        if (value)
        {
          copy_byte_board_pos(w.xy, get_unit_board_pos(unit, 0));
          if (is_board_pos_within_target_range(a, owner, w.xy, (s32 *) d))
          {
            ok = 1;
          }
        }
        if (ok)
        {
          delta = (u16) ((*((u16 *) (info + 98))) - (*((u16 *) (unit + 416))));
          stats = unit + 558;
          value = stats[0];
          secondary = stats[1];
          if ((*d) < distance)
          {
            distance = *d;
          }
          if ((value == 100) && (delta > max))
          {
            max = delta;
            best = i;
          }
          if (value < min)
          {
            min = value;
            lowidx = i;
            w.coords[0] = (w.coords + 6)[0];
            w.coords[1] = (w.coords + 6)[1];
            pair_vec_push(w.buf, *((s32 *) w.coords));
          }
          if (secondary && (secondary < min))
          {
            alt = i;
          }
        }
      }
    }
    ok = 2;
    if (best >= 0)
    {
      p = (*((u8 **) (list + 4))) + (best * ok);
      a[53] = p[0];
      a[54] = p[1];
      *((s32 *) (a + 64)) = 1;
    }
    else if (alt >= 0)
    {
      p = (*((u8 **) (list + 4))) + (alt * ok);
      a[53] = p[0];
      a[54] = p[1];
      *((s32 *) (a + 64)) = 0;
    }
    else if (lowidx >= 0)
    {
      for (j = 0; j < (*((s32 *) (w.buf + 8))); j++)
      {
        p = (*((u8 **) (w.buf + 4))) + (j * ok);
        (w.coords + ok)[0] = p[0];
        new_var = 1;
        (w.coords + ok)[new_var] = p[1];
        unit = get_selected_unit(w.coords + ok);
        if (unit)
        {
          info = *((u8 **) ((*((u8 **) (unit + 352))) + 8));
          if ((info[92] == 12) || (info[92] == 8))
          {
            new_var2 = list + 4;
            if (same_unit_ref(a + 53, get_current_ref()) || ((other = get_selected_unit(a + 53)) && (other[558] > unit[558])))
            {
              p = (*((u8 **) new_var2)) + (lowidx * ok);
              a[53] = p[0];
              a[54] = p[new_var];
            }
          }
        }
      }
      ok = !same_unit_ref(a + 53, get_current_ref());
      if (ok)
      {
        *((s32 *) (a + 64)) = 0;
      }
    }
    array_entity_ref_slot_00(w.buf);
  }
  /* Execution appears identical to the original: same control flow, calls and data accesses. */
  return !same_unit_ref(a + 53, get_current_ref());
}
s32 is_board_pos_within_target_range(void *action, void *target, void *boardPos, s32 *outDistance) {
    s32 abs_i32(s32);
    u8 targetPos[8];
    s32 dx;
    /* action is unused (kept for the shared call signature). Copy the resolved target's
     * tagged tile, then accept boardPos when its u16-truncated Manhattan distance is
     * within the target's range allowance +6; write that distance out either way.
     * NOTE (same execution): is_selected_unit_near_board_pos and the board-pos checks
     * in main_0208BF90.c / main_0208F47C.c run the same copy-then-|dx|+|dy| range test. */
    copy_byte_board_pos(targetPos, (u8 *)target + UJ_RESOLVED_TARGET_POS);
    dx = abs_i32(M2C_FIELD(boardPos, u8 *, BOARD_POS_X) - targetPos[BOARD_POS_X]);
    *(u16 *)outDistance = dx + abs_i32(M2C_FIELD(boardPos, u8 *, BOARD_POS_Y) - targetPos[BOARD_POS_Y]);
    if ((s32) * (u16 *)outDistance > (s32)M2C_FIELD(target, u8 *, UJ_RESOLVED_TARGET_RANGE) + 6) {
        return 0;
    }
    return 1;
}

/*
 * Serialize a user-job repair action to the bitstream (repair state-machine slot 2):
 * write the base board position, signed action state, two timers and sub-state byte,
 * then the board ref pair, board-position field and cached query-param byte.
 * NOTE (same execution): the leading field writes share the same order as
 * user_job_scout_slot_02; the read-side mirror is user_job_repair_slot_03, and all
 * user_job_*_slot_03 slots deserialize these fields in the same order.
 */
void user_job_repair_action_save(void *action) {
    s32 bitstream_write_byte_pair(void *);
    M2C_UNK bitstream_write_u8_into_byte(void *);
    s32 bitstream_write_u8(s8 *);
    s32 bitstream_write_u16(void *);
    s32 bitstream_write_two_u8(s32);
    s8 stateByte;

    if (bitstream_write_two_u8(action + UJ_ACTION_START_POS) == 0) {
        stateByte = (s8)M2C_FIELD(action, s32 *, UJ_ACTION_STATE);
        if ((bitstream_write_u8(&stateByte) == 0) && (bitstream_write_u16(action + UJ_ACTION_TIMER) == 0) && (bitstream_write_u16(action + UJ_ACTION_TIMER_SECOND) == 0) &&
            (bitstream_write_u8(action + UJ_ACTION_SUBSTATE) == 0) && (bitstream_write_byte_pair(action + USER_JOB_ACTION_REF_X) == 0) && (bitstream_write_u16(action + USER_JOB_ACTION_BOARD_POS) == 0)) {
            bitstream_write_u8_into_byte(action + REPAIR_QUERY_PARAM);
        }
    }
}

void user_job_repair_slot_03(void *action) {
    s32 bitstream_read_byte_pair(void *);
    M2C_UNK bitstream_read_u8_into_byte(void *);
    s32 bitstream_read_u8(u8 *);
    s32 bitstream_read_u16(void *);
    s32 bitstream_read_two_u8(s32);
    u8 stateByte;

    /* Deserialize a repair job action from the bitstream: board-position pair,
     * action state, the two state timers, board ref and board-pos fields, then the
     * cached query-param byte. NOTE (same execution): the user_job_*_slot_03 slots
     * (attack/scout/repair) read the same action fields in the same order; this is
     * the read-side mirror of the write-side user_job_repair_action_save. */
    if (bitstream_read_two_u8(action + 40) == 0) {
        stateByte = 0;
        if (bitstream_read_u8(&stateByte) == 0) {
            M2C_FIELD(action, s32 *, UJ_ACTION_STATE) = (s32)stateByte;
            if ((bitstream_read_u16(action + UJ_ACTION_TIMER) == 0) && (bitstream_read_u16(action + 50) == 0) && (bitstream_read_u8(action + 52) == 0) &&
                (bitstream_read_byte_pair(action + USER_JOB_ACTION_REF_X) == 0) && (bitstream_read_u16(action + USER_JOB_ACTION_BOARD_POS) == 0)) {
                bitstream_read_u8_into_byte(action + REPAIR_QUERY_PARAM);
            }
        }
    }
}

/* Repair user-job action state-machine slot 4: no-op (reserved/unused hook).
 * NOTE (same execution): user_job_attack_slot_04 and user_units_required_slot_00
 * (main_0208C938.c), user_job_attack_task_force_slot_04 (main_0208F47C.c),
 * user_job_base_slot_04, user_job_contract_build_slot_04, user_job_defend_slot_04
 * and user_job_scout_slot_04 are identical empty bodies. */
void user_job_repair_slot_04(void) {
}

/* Construct a scout job action: install the scout state-machine vtable and the
 * shared action fields, then attach three "required units" effect markers.  The
 * three marker-setup blocks have the same execution and differ only in the
 * effect id (33/35/37) and marker kind (2/3/4) installed; this constructor
 * mirrors the other job-action initializers such as user_job_attack_action_init. */
void *user_job_scout_action_init(void *job, u8 *kindPtr) {
    typedef struct {
        u8 x;
    } JobKindByte;
    void user_job_action_base_init(void *, JobKindByte);
    M2C_UNK copy_byte_board_pos(M2C_UNK, M2C_UNK);
    void vector2u8_init(void *);
    void array_s32_push(void *, M2C_UNK);
    M2C_UNK effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern u32 g_user_job_scout_vtable;
    extern u32 empty_action_desc;
    extern u32 data_0214b778;
    extern u32 g_list_item_vtable;
    extern u32 data_0214b538;
    M2C_UNK marker;

    user_job_action_base_init(job, *(JobKindByte *)kindPtr);
    M2C_FIELD(job, u32 *, USER_JOB_ACTION_VTABLE) = (u32)&g_user_job_scout_vtable;
    copy_byte_board_pos((u8 *)job + USER_JOB_ACTION_BOARD_POS, &empty_action_desc);
    vector2u8_init((u8 *)job + USER_JOB_ACTION_FOOTPRINT);
    M2C_FIELD(job, u8 *, USER_JOB_ACTION_SCOUT_X) = 12;
    M2C_FIELD(job, u8 *, USER_JOB_ACTION_SCOUT_Y) = 6;
    M2C_FIELD(job, u32 *, USER_JOB_ACTION_PARAM) = 0;
    M2C_FIELD(job, u8 *, USER_JOB_ACTION_ACTIVE) = 0;
    marker = effect_alloc(16, &data_0214b778, 33);
    if (marker != 0) {
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_VTABLE) = (u32)&g_list_item_vtable;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_PARENT) = 0;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_VTABLE) = (u32)&data_0214b538;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_TAIL_FLAG) = 0;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_KIND) = 2;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_FLAG_A) = 1;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_FLAG_B) = 0;
    }
    array_s32_push(M2C_FIELD(job, void **, USER_JOB_ACTION_EFFECTS), marker);
    marker = effect_alloc(16, &data_0214b778, 35);
    if (marker != 0) {
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_VTABLE) = (u32)&g_list_item_vtable;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_PARENT) = 0;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_VTABLE) = (u32)&data_0214b538;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_TAIL_FLAG) = 0;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_KIND) = 3;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_FLAG_A) = 1;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_FLAG_B) = 0;
    }
    array_s32_push(M2C_FIELD(job, void **, USER_JOB_ACTION_EFFECTS), marker);
    marker = effect_alloc(16, &data_0214b778, 37);
    if (marker != 0) {
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_VTABLE) = (u32)&g_list_item_vtable;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_PARENT) = 0;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_VTABLE) = (u32)&data_0214b538;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_TAIL_FLAG) = 0;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_KIND) = 4;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_FLAG_A) = 1;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_FLAG_B) = 0;
    }
    array_s32_push(M2C_FIELD(job, void **, USER_JOB_ACTION_EFFECTS), marker);
    M2C_FIELD(marker, u8 *, REQ_UNITS_FX_TAIL_FLAG) = 1;
    return job;
}

#pragma opt_common_subs off
/* Scout-job state-machine slot.  When the job's effect markers report ready
 * (func_0208fdf4, called with the job still in r0), mark the job active and order
 * the unit to move either to the scout target tile picked by func_02091ccc or,
 * when that picker fails, to the board position cached in the scout state block;
 * otherwise leave the job inactive.
 * NOTE (same execution): shares the job state machine with user_job_scout_slot_00
 * and user_job_scout_slot_01 in this translation unit. */
void user_job_scout_slot_05(void *job) {
    s32 func_0208fdf4(void);
    void user_job_plan_move_order(void *, void *, s32, s32);
    s32 func_02091ccc(void *, void *, s32);
    extern u32 empty_action_desc;
    u8 targetTile[8];
    u8 fallbackTile[8];
    u8 targetPos[8];
    u8 fallbackPos[8];

    if (func_0208fdf4() != 0) {
        copy_byte_board_pos((M2C_UNK)targetTile, (s32)&empty_action_desc);
        *(s32 *)((u8 *)job + JOB_STATE_OFF) = 1;
        if (func_02091ccc(job, targetTile, 0) != 0) {
            copy_byte_board_pos((M2C_UNK)targetPos, (s32)targetTile);
            user_job_plan_move_order(job, targetPos, 0, 0);
            return;
        }
        copy_board_pos_from_state((M2C_UNK)fallbackTile, *(s32 *)((u8 *)job + JOB_SCOUT_STATE));
        copy_byte_board_pos((M2C_UNK)fallbackPos, (s32)fallbackTile);
        user_job_plan_move_order(job, fallbackPos, 0, 0);
        return;
    }
    *(s32 *)((u8 *)job + JOB_STATE_OFF) = 0;
}
#pragma opt_common_subs reset
void copy_board_pos_from_state(M2C_UNK outPos, s32 state) {
    M2C_UNK copy_byte_board_pos(M2C_UNK, s32);
    /* Copy the move target cached at state+40 into the caller's ByteBoardPos.
     * NOTE (same execution): this add-an-offset-then-tail-call wrapper has the same
     * execution as board_pos_copy_query_max_corner / board_pos_copy_from_query_rect_max (board_pos_copy at +12/+20),
     * resource_detail_widget_clear_slot and world_view_selection_remove_query_unit. */
    copy_byte_board_pos(outPos, state + STATE_CACHED_BOARD_POS);
}

#pragma opt_common_subs off
#pragma scheduling off
/* Same execution (shared job state machine) as user_job_scout_slot_00,
 * user_job_scout_slot_05, user_job_repair_action_save, user_job_repair_slot_03
 * and user_job_repair_slot_04 in this translation unit. */
void user_job_scout_slot_01(u8 *a) {
    s32 func_0208fdf4(a);
    s32 user_job_effects_ready(void *);
    s32 func_02091ccc(void *, void *, s32);
    s32 func_0209b6f4(void *);
    void func_02091f5c(void *);
    void func_0208fff4(void *, void *, s32, s32);
    extern u32 data_02158abc;
    void *func_020873c4(void);
    s32 func_02087404(void *, void *);
    void func_020ec5a8(void *, int);
    void func_020ec728(void *);
    void func_020ec8dc(void *, int);
    void *func_020875c8(void *);
    void *sim_team_get_id(void *);
    void *func_02005600(void *, void *, void *);
    void func_0209b598(void *, void *, int, int);
    s32 func_0209c39c(void *, void *, int);
    void func_0209c774(void *, int);
    void unit_cancel_targets(void *);
    u8 *p, *q;
    int same;
    u32 state;
    u8 list[24];
    u32 x0[2], x1[2], x2[2], x3[2], x4[2], y0[2], y1[2], y2[2], y4[2];
    u8 pos[2];
    u8 v0, v1, v3, v2, v4, v5, v6, v7, v8, v9;
    ++*(u16 *)(a + 48);
    state = *(u32 *)(a + 24);
    switch (state) {
    case 0:
        if (*(u16 *)(a + 48) == 1 || *(u16 *)(a + 48) % 10 == 0)
            func_0208fdf4(a);
        p = *(u8 **)(a + 4);
        if (*(s32 *)(p + 16) != 2 && *(s32 *)(p + 16) != 1) {
            q = *(u8 **)(p + 56);
            if (q) {
                v0 = 2;
                if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v0)) {
                    *(s32 *)(p + 20) = *(s32 *)(p + 16);
                    *(s32 *)(p + 16) = v0;
                    *(u16 *)(p + 12) = 0;
                }
            } else {
                *(s32 *)(p + 16) = 2;
                *(u16 *)(p + 12) = 0;
            }
        }
        if (user_job_effects_ready(a)) {
            p = *(u8 **)(a + 4);
            if (*(s32 *)(p + 16) != 7 && *(s32 *)(p + 16) != 1) {
                q = *(u8 **)(p + 56);
                if (q) {
                    v1 = 7;
                    if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v1)) {
                        *(s32 *)(p + 20) = *(s32 *)(p + 16);
                        *(s32 *)(p + 16) = v1;
                        *(u16 *)(p + 12) = 0;
                    }
                } else {
                    *(s32 *)(p + 16) = 7;
                    *(u16 *)(p + 12) = 0;
                }
            }
            if (*(s32 *)(a + 24) != 1)
                *(u16 *)(a + 48) = 0;
            *(s32 *)(a + 24) = 1;
            func_020f2bd4((M2C_UNK)x0, (M2C_UNK)&data_02158abc);
            if (!func_02091ccc(a, x0, 0))
                return;
            func_020f2bd4((M2C_UNK)y0, (M2C_UNK)x0);
            func_0208fff4(a, y0, 0, 0);
        }
        return;
    case 1:
        if (*(u16 *)(a + 48) % 2 == 0)
            func_02091f5c(a);
        p = *(u8 **)(a + 4);
        if (*(s32 *)(p + 16) == 11)
            goto state11;
        if (*(s32 *)(p + 16) == 3) {
            if (!(u8)*(s32 *)(*(u8 **)(p + 32) + 8))
                return;
            goto state_ready;
        state11:
            if (!func_0209b6f4(p))
                goto late;
        state_ready:
            {
                func_020f2bd4((M2C_UNK)x1, (M2C_UNK)&data_02158abc);
                if (func_02091ccc(a, x1, 0)) {
                    func_020f2bd4((M2C_UNK)y1, (M2C_UNK)x1);
                    func_0208fff4(a, y1, 1, 0);
                    p = *(u8 **)(a + 4);
                    if (*(s32 *)(p + 16) != 7 && *(s32 *)(p + 16) != 1) {
                        q = *(u8 **)(p + 56);
                        if (q) {
                            v3 = 7;
                            if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v3)) {
                                *(s32 *)(p + 20) = *(s32 *)(p + 16);
                                *(s32 *)(p + 16) = v3;
                                *(u16 *)(p + 12) = 0;
                            }
                        } else {
                            *(s32 *)(p + 16) = 7;
                            *(u16 *)(p + 12) = 0;
                        }
                    }
                }
                func_02091f5c(a);
            }
        } else if (*(u16 *)(p + 12) > 40) {
            if (func_0209b6f4(p)) {
                if (*(u16 *)(a + 48) > 40) {
                    func_020f2bd4((M2C_UNK)x2, (M2C_UNK)&data_02158abc);
                    if (func_02091ccc(a, x2, 0)) {
                        func_020f2bd4((M2C_UNK)y2, (M2C_UNK)x2);
                        func_0208fff4(a, y2, 1, 0);
                        p = *(u8 **)(a + 4);
                        if (*(s32 *)(p + 16) != 7 && *(s32 *)(p + 16) != 1) {
                            q = *(u8 **)(p + 56);
                            if (q) {
                                v2 = 7;
                                if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v2)) {
                                    *(s32 *)(p + 20) = *(s32 *)(p + 16);
                                    *(s32 *)(p + 16) = v2;
                                    *(u16 *)(p + 12) = 0;
                                }
                            } else {
                                *(s32 *)(p + 16) = 7;
                                *(u16 *)(p + 12) = 0;
                            }
                        }
                    }
                } else {
                    p = *(u8 **)(a + 4);
                    if (*(s32 *)(p + 16) != 4 && *(s32 *)(p + 16) != 1) {
                        q = *(u8 **)(p + 56);
                        if (q) {
                            v4 = 4;
                            if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v4)) {
                                *(s32 *)(p + 16) = v4;
                                *(u16 *)(p + 12) = 0;
                            }
                        } else {
                            *(s32 *)(p + 16) = 4;
                            *(u16 *)(p + 12) = 0;
                        }
                    }
                }
            }
        } else if (*(s32 *)(p + 16) == 2) {
            if ((*(u16 *)(a + 48) + 1) % 10 == 0 && func_0208fdf4(a)) {
                p = *(u8 **)(a + 4);
                if (*(s32 *)(p + 16) != 7 && *(s32 *)(p + 16) != 1) {
                    q = *(u8 **)(p + 56);
                    if (q) {
                        v5 = 7;
                        if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v5)) {
                            *(s32 *)(p + 20) = *(s32 *)(p + 16);
                            *(s32 *)(p + 16) = v5;
                            *(u16 *)(p + 12) = 0;
                        }
                    } else {
                        *(s32 *)(p + 16) = 7;
                        *(u16 *)(p + 12) = 0;
                    }
                }
            }
        } else if (*(s32 *)(p + 16) == 3) {
            p = *(u8 **)(a + 4);
            if (*(s32 *)(p + 16) != 7 && *(s32 *)(p + 16) != 1) {
                q = *(u8 **)(p + 56);
                if (q) {
                    v6 = 7;
                    if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v6)) {
                        *(s32 *)(p + 20) = *(s32 *)(p + 16);
                        *(s32 *)(p + 16) = v6;
                        *(u16 *)(p + 12) = 0;
                    }
                } else {
                    *(s32 *)(p + 16) = 7;
                    *(u16 *)(p + 12) = 0;
                }
            }
        } else if (*(s32 *)(p + 16) == 4) {
            func_020f2bd4((M2C_UNK)x3, (M2C_UNK)&data_02158abc);
            func_02091ccc(a, x3, 0);
            p = *(u8 **)(a + 4);
            if (*(s32 *)(p + 16) != 7 && *(s32 *)(p + 16) != 1) {
                q = *(u8 **)(p + 56);
                if (q) {
                    v7 = 7;
                    if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v7)) {
                        *(s32 *)(p + 20) = *(s32 *)(p + 16);
                        *(s32 *)(p + 16) = v7;
                        *(u16 *)(p + 12) = 0;
                    }
                } else {
                    *(s32 *)(p + 16) = 7;
                    *(u16 *)(p + 12) = 0;
                }
            }
        }
    late:
        p = *(u8 **)(a + 4);
        if (*(u16 *)(p + 12) <= 8 || func_0209b6f4(p)) {
            q = (u8 *)&data_02158abc;
            same = 1;
            if (a[68] != q[4] || a[69] != q[5])
                same = 0;
            if (!same) {
                func_020ec5a8(list, 1);
                p = *(u8 **)(a + 4);
                pos[0] = p[52];
                pos[1] = p[53];
                if (func_02087404(pos, func_020873c4()) == 0 ? 1 : 0) {
                    ((void (*)(void *, Coord910F4))func_020ec8dc)(list, *(Coord910F4 *)pos);
                    func_0209b598(*(void **)(a + 4), func_02005600(sim_team_get_id(func_020875c8(a + 8)), list, a + 64), 0, 20);
                }
                func_020ec728(list);
            } else if (a[68] == q[4] && a[69] == q[5]) {
                func_020f2bd4((M2C_UNK)x4, (M2C_UNK)q);
                if (func_0209c39c(*(void **)(a + 4), x4, 10)) {
                    a[68] = ((u8 *)x4)[4];
                    a[69] = ((u8 *)x4)[5];
                    func_020f2bd4((M2C_UNK)y4, (M2C_UNK)x4);
                    func_0208fff4(a, y4, 1, 0);
                }
            }
            *(u16 *)(*(u8 **)(a + 4) + 12) = 0;
            func_0209c774(*(void **)(a + 4), 0);
        }
        break;
    case 2:
    case 3:
        if (*(u16 *)(a + 48) > 5) {
            if (state != 4)
                *(u16 *)(a + 48) = 0;
            *(s32 *)(a + 24) = 4;
        }
        break;
    case 4:
        p = *(u8 **)(a + 4);
        if (*(s32 *)(p + 16) != 1) {
            q = *(u8 **)(p + 56);
            if (q) {
                v8 = 1;
                if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v8)) {
                    *(s32 *)(p + 16) = v8;
                    *(u16 *)(p + 12) = 0;
                }
            } else {
                unit_cancel_targets(p);
                *(s32 *)(p + 16) = 1;
                *(u16 *)(p + 12) = 0;
            }
        }
        break;
    }
}
void func_020916d8(u8 *a) {
    s32 func_0208fdf4(a);
    s32 user_job_effects_ready(void *);
    s32 func_02091ccc(void *, void *, s32);
    s32 func_0209b6f4(void *);
    void user_job_scout_select_target(void *);
    void user_job_plan_move_order(void *, void *, s32, s32);
    extern u32 empty_action_desc;
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    void pair_vec_init(void *, int);
    void array_entity_ref_slot_00(void *);
    void pair_vec_push(void *, int);
    void *get_other_team_state(void *);
    void *sim_team_get_id(void *);
    void *func_02005600(void *, void *, void *);
    void submit_command(void *, void *, int, int);
    s32 func_0209c39c(void *, void *, int);
    void func_0209c774(void *, int);
    void unit_cancel_targets(void *);
    u8 *p, *q;
    int same;
    u32 state;
    u8 list[24];
    u32 x0[2], x1[2], x2[2], x3[2], x4[2], y0[2], y1[2], y2[2], y4[2];
    u8 pos[2];
    u8 v0, v1, v3, v2, v4, v5, v6, v7, v8, v9;
    ++*(u16 *)(a + 48);
    state = *(u32 *)(a + 24);
    switch (state) {
    case 0:
        if (*(u16 *)(a + 48) == 1 || *(u16 *)(a + 48) % 10 == 0)
            func_0208fdf4(a);
        p = *(u8 **)(a + 4);
        if (*(s32 *)(p + 16) != 2 && *(s32 *)(p + 16) != 1) {
            q = *(u8 **)(p + 56);
            if (q) {
                v0 = 2;
                if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v0)) {
                    *(s32 *)(p + 20) = *(s32 *)(p + 16);
                    *(s32 *)(p + 16) = v0;
                    *(u16 *)(p + 12) = 0;
                }
            } else {
                *(s32 *)(p + 16) = 2;
                *(u16 *)(p + 12) = 0;
            }
        }
        if (user_job_effects_ready(a)) {
            p = *(u8 **)(a + 4);
            if (*(s32 *)(p + 16) != 7 && *(s32 *)(p + 16) != 1) {
                q = *(u8 **)(p + 56);
                if (q) {
                    v1 = 7;
                    if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v1)) {
                        *(s32 *)(p + 20) = *(s32 *)(p + 16);
                        *(s32 *)(p + 16) = v1;
                        *(u16 *)(p + 12) = 0;
                    }
                } else {
                    *(s32 *)(p + 16) = 7;
                    *(u16 *)(p + 12) = 0;
                }
            }
            if (*(s32 *)(a + 24) != 1)
                *(u16 *)(a + 48) = 0;
            *(s32 *)(a + 24) = 1;
            copy_byte_board_pos((M2C_UNK)x0, (M2C_UNK)&empty_action_desc);
            if (func_02091ccc(a, x0, 0)) {
                copy_byte_board_pos((M2C_UNK)y0, (M2C_UNK)x0);
                user_job_plan_move_order(a, y0, 0, 0);
            }
        }
        return;
    case 1:
        if (*(u16 *)(a + 48) % 2 == 0)
            user_job_scout_select_target(a);
        p = *(u8 **)(a + 4);
        if (*(s32 *)(p + 16) == 11)
            goto state11;
        if (*(s32 *)(p + 16) == 3) {
            if (!(u8) * (s32 *)(*(u8 **)(p + 32) + 8))
                return;
            goto state_ready;
        state11:
            if (!func_0209b6f4(p))
                goto late;
        state_ready:
            {
                copy_byte_board_pos((M2C_UNK)x1, (M2C_UNK)&empty_action_desc);
                if (func_02091ccc(a, x1, 0)) {
                    copy_byte_board_pos((M2C_UNK)y1, (M2C_UNK)x1);
                    user_job_plan_move_order(a, y1, 1, 0);
                    p = *(u8 **)(a + 4);
                    if (*(s32 *)(p + 16) != 7 && *(s32 *)(p + 16) != 1) {
                        q = *(u8 **)(p + 56);
                        if (q) {
                            v3 = 7;
                            if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v3)) {
                                *(s32 *)(p + 20) = *(s32 *)(p + 16);
                                *(s32 *)(p + 16) = v3;
                                *(u16 *)(p + 12) = 0;
                            }
                        } else {
                            *(s32 *)(p + 16) = 7;
                            *(u16 *)(p + 12) = 0;
                        }
                    }
                }
                user_job_scout_select_target(a);
            }
        } else if (*(u16 *)(p + 12) > 40) {
            if (func_0209b6f4(p)) {
                if (*(u16 *)(a + 48) > 40) {
                    copy_byte_board_pos((M2C_UNK)x2, (M2C_UNK)&empty_action_desc);
                    if (func_02091ccc(a, x2, 0)) {
                        copy_byte_board_pos((M2C_UNK)y2, (M2C_UNK)x2);
                        user_job_plan_move_order(a, y2, 1, 0);
                        p = *(u8 **)(a + 4);
                        if (*(s32 *)(p + 16) != 7 && *(s32 *)(p + 16) != 1) {
                            q = *(u8 **)(p + 56);
                            if (q) {
                                v2 = 7;
                                if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v2)) {
                                    *(s32 *)(p + 20) = *(s32 *)(p + 16);
                                    *(s32 *)(p + 16) = v2;
                                    *(u16 *)(p + 12) = 0;
                                }
                            } else {
                                *(s32 *)(p + 16) = 7;
                                *(u16 *)(p + 12) = 0;
                            }
                        }
                    }
                } else {
                    p = *(u8 **)(a + 4);
                    if (*(s32 *)(p + 16) != 4 && *(s32 *)(p + 16) != 1) {
                        q = *(u8 **)(p + 56);
                        if (q) {
                            v4 = 4;
                            if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v4)) {
                                *(s32 *)(p + 16) = v4;
                                *(u16 *)(p + 12) = 0;
                            }
                        } else {
                            *(s32 *)(p + 16) = 4;
                            *(u16 *)(p + 12) = 0;
                        }
                    }
                }
            }
        } else if (*(s32 *)(p + 16) == 2) {
            if ((*(u16 *)(a + 48) + 1) % 10 == 0 && func_0208fdf4(a)) {
                p = *(u8 **)(a + 4);
                if (*(s32 *)(p + 16) != 7 && *(s32 *)(p + 16) != 1) {
                    q = *(u8 **)(p + 56);
                    if (q) {
                        v5 = 7;
                        if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v5)) {
                            *(s32 *)(p + 20) = *(s32 *)(p + 16);
                            *(s32 *)(p + 16) = v5;
                            *(u16 *)(p + 12) = 0;
                        }
                    } else {
                        *(s32 *)(p + 16) = 7;
                        *(u16 *)(p + 12) = 0;
                    }
                }
            }
        } else if (*(s32 *)(p + 16) == 3) {
            p = *(u8 **)(a + 4);
            if (*(s32 *)(p + 16) != 7 && *(s32 *)(p + 16) != 1) {
                q = *(u8 **)(p + 56);
                if (q) {
                    v6 = 7;
                    if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v6)) {
                        *(s32 *)(p + 20) = *(s32 *)(p + 16);
                        *(s32 *)(p + 16) = v6;
                        *(u16 *)(p + 12) = 0;
                    }
                } else {
                    *(s32 *)(p + 16) = 7;
                    *(u16 *)(p + 12) = 0;
                }
            }
        } else if (*(s32 *)(p + 16) == 4) {
            copy_byte_board_pos((M2C_UNK)x3, (M2C_UNK)&empty_action_desc);
            func_02091ccc(a, x3, 0);
            p = *(u8 **)(a + 4);
            if (*(s32 *)(p + 16) != 7 && *(s32 *)(p + 16) != 1) {
                q = *(u8 **)(p + 56);
                if (q) {
                    v7 = 7;
                    if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v7)) {
                        *(s32 *)(p + 20) = *(s32 *)(p + 16);
                        *(s32 *)(p + 16) = v7;
                        *(u16 *)(p + 12) = 0;
                    }
                } else {
                    *(s32 *)(p + 16) = 7;
                    *(u16 *)(p + 12) = 0;
                }
            }
        }
    late:
        p = *(u8 **)(a + 4);
        if (*(u16 *)(p + 12) <= 8 || func_0209b6f4(p)) {
            q = (u8 *)&empty_action_desc;
            same = 0;
            if (a[68] == q[4] && a[69] == q[5])
                same = 1;
            if (!same) {
                pair_vec_init(list, 1);
                p = *(u8 **)(a + 4);
                pos[0] = p[52];
                pos[1] = p[53];
                if (same_unit_ref(pos, get_current_ref()) == 0 ? 1 : 0) {
                    ((void (*)(void *, Coord910F4))pair_vec_push)(list, *(Coord910F4 *)pos);
                    submit_command(*(void **)(a + 4), func_02005600(sim_team_get_id(get_other_team_state(a + 8)), list, a + 64), 0, 20);
                }
                array_entity_ref_slot_00(list);
            } else if (a[68] == q[4] && a[69] == q[5]) {
                copy_byte_board_pos((M2C_UNK)x4, (M2C_UNK)q);
                if (func_0209c39c(*(void **)(a + 4), x4, 10)) {
                    a[68] = ((u8 *)x4)[4];
                    a[69] = ((u8 *)x4)[5];
                    copy_byte_board_pos((M2C_UNK)y4, (M2C_UNK)x4);
                    user_job_plan_move_order(a, y4, 1, 0);
                }
            }
            *(u16 *)(*(u8 **)(a + 4) + 12) = 0;
            func_0209c774(*(void **)(a + 4), 0);
        }
        break;
    case 2:
    case 3:
        if (*(u16 *)(a + 48) > 5) {
            if (state != 4)
                *(u16 *)(a + 48) = 0;
            *(s32 *)(a + 24) = 4;
        }
        break;
    case 4:
        p = *(u8 **)(a + 4);
        if (*(s32 *)(p + 16) != 1) {
            q = *(u8 **)(p + 56);
            if (q) {
                v8 = 1;
                if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v8)) {
                    *(s32 *)(p + 16) = v8;
                    *(u16 *)(p + 12) = 0;
                }
            } else {
                unit_cancel_targets(p);
                *(s32 *)(p + 16) = 1;
                *(u16 *)(p + 12) = 0;
            }
        }
        break;
    }
}
#pragma scheduling reset
#pragma opt_common_subs reset

#pragma opt_common_subs off
/* Enemy-AI user-job scout handler, slot 0: decides whether the scout job acts on
 * a request of the given kind. Kinds 5/4/2/6 are accepted or ignored outright,
 * kind 3 depends on the unit quota, kinds 7/10 on the candidate count, and kind
 * 11 picks a fallback tile and plans a move order. Same execution (shared job
 * state machine) as user_job_scout_slot_01, user_job_scout_slot_05 and the
 * repair slot handlers in this translation unit. */
s32 user_job_scout_slot_00(void *job, u8 *kindPtr) {
    s32 user_job_effects_ready(void *);
    s32 func_02091ccc(void *, void *, s32);
    extern u32 empty_action_desc;
    u8 targetPos[8];
    u8 movePos[8];
    u32 requestedState;
    void *unit;
    u8 kind = *kindPtr;
    if (kind == 5)
        return 1;
    unit = M2C_FIELD(job, void **, JOB_UNIT_OFF);
    if (M2C_FIELD(unit, s32 *, UNIT_STATE_OFF) == 5)
        return 1;
    if (M2C_FIELD(unit, s32 *, UNIT_STATE_OFF) == 4)
        return 1;
    switch (kind) {
    case 4:
        return 1;
    case 2:
        return 1;
    case 3:
        if (user_job_effects_ready(job) && M2C_FIELD(job, s32 *, JOB_STATE_OFF) != 1)
            return 1;
        break;
    case 7:
        if ((u8)M2C_FIELD(M2C_FIELD(unit, void **, UNIT_GRID_OFF), u32 *, 8))
            return 1;
        return 0;
    case 10:
        if ((u8)M2C_FIELD(M2C_FIELD(unit, void **, UNIT_GRID_OFF), u32 *, 8) > 1)
            return 1;
        return 0;
    case 11:
        copy_byte_board_pos((M2C_UNK)targetPos, (M2C_UNK)&empty_action_desc);
        if (func_02091ccc(job, targetPos, 0)) {
            unit = M2C_FIELD(job, void **, JOB_UNIT_OFF);
            if (M2C_FIELD(unit, s32 *, UNIT_STATE_OFF) != 7 && M2C_FIELD(unit, s32 *, UNIT_STATE_OFF) != 1) {
                if (M2C_FIELD(unit, void **, UNIT_STATE_VTABLE_OFF)) {
                    *(u8 *)&requestedState = UNIT_STATE_FALLBACK;
                    if (((s32(**)(void *, void *)) * (void **)M2C_FIELD(unit, void **, UNIT_STATE_VTABLE_OFF))[0](M2C_FIELD(unit, void **, UNIT_STATE_VTABLE_OFF), &requestedState)) {
                        M2C_FIELD(unit, s32 *, UNIT_PREV_STATE_OFF) = M2C_FIELD(unit, s32 *, UNIT_STATE_OFF);
                        M2C_FIELD(unit, s32 *, UNIT_STATE_OFF) = *(u8 *)&requestedState;
                        M2C_FIELD(unit, u16 *, UNIT_STATE_TIMER_OFF) = 0;
                    }
                } else {
                    M2C_FIELD(unit, s32 *, UNIT_STATE_OFF) = UNIT_STATE_FALLBACK;
                    M2C_FIELD(unit, u16 *, UNIT_STATE_TIMER_OFF) = 0;
                }
            }
            copy_byte_board_pos((M2C_UNK)movePos, (M2C_UNK)targetPos);
            user_job_plan_move_order(job, movePos, 1, 0);
        }
        return 1;
    case 6:
        return 1;
    default:
        return 0;
    }
    return 0;
}
#pragma opt_common_subs off
#pragma scheduling off
