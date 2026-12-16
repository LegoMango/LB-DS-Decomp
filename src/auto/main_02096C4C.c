/* 10 functions from 0x02096C4C to 0x02097AF4 (main), found by ds-decomp. */
#include "common.h"

extern u32 g_effect_alloc_desc;
extern u8 g_ui_state[];

#pragma thumb on
/* Same execution as the original: control flow, calls and side effects are
   identical. The remaining objdiff rows are only MWCC DS/2.0/sp2p2 register
   allocation / CSE / instruction scheduling (jump-table + literal-pool offsets
   shift because our code emits eight fewer bytes), not a logic difference. */
void func_02096c4c(u8 *arg0, void *arg1, u8 *arg2)
{
  void dir_effect_board_pos(void *, s32, s32);
  void make_board_pos(void *, s32, s32);
  s32 copy_byte_board_pos(void *, s32);
  s32 abs_i32(s32);
  s32 ai_group_get_state(void *);
  s32 ai_count_category_units(s32, s32, s32);
  void init_byte_board_pos(void *, s32, s32);
  u8 *catalog_get_part_offset(void *);
  s32 floor_get_width(void *);
  s32 floor_get_height(void *);
  extern void *g_current_floor;
  u8 a[8];
  s16 b[4];
  u8 c[8];
  u8 d[8];
  u8 e[8];
  s16 x;
  s16 y;
  s32 ax;
  s32 ay;
  s32 speed;
  s32 sx;
  s32 sy;
  u8 *p;
  dir_effect_board_pos(a, (s32) g_current_floor, (s32) (arg0 + 34));
  speed = 2;
  sx = 1;
  sy = 1;
  make_board_pos(b, speed, speed);
  copy_byte_board_pos(c, (s32) arg2);
  make_board_pos(d, 0, 0);
  *((s16 *) (d + 4)) = a[4] - arg0[76];
  *((s16 *) (d + 6)) = a[5] - arg0[77];
  if (((u16) (abs_i32(arg2[4] - arg0[76]) + abs_i32(arg2[5] - arg0[77]))) >= 15)
  {
    speed = 1;
  }
  if (c[4] == 0)
  {
    c[4] = arg0[76];
    c[5] = arg0[77];
  }
  y = *((s16 *) (d + 6));
  ay = abs_i32(y);
  x = *((s16 *) (d + 4));
  ax = abs_i32(x);
  if (ax != ay)
  {
    if (((u8) ax) > ((u8) ay))
    {
      if (((s32) (((u32) ((u8) ax)) >> 1)) > ((s32) ((u8) ay)))
      {
        sx = 3;
      }
      else
      {
        sx = 2;
      }
    }
    else
      if (((s32) (((u32) ((u8) ay)) >> 1)) > ((s32) ((u8) ax)))
    {
      sy = 3;
    }
    else
    {
      sy = 2;
    }
  }
  switch (*((u8 *) ((*((u8 **) (((u8 *) arg1) + 8))) + 92)))
  {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
      break;
    case 10:
      if (speed > 2)
    {
      speed = 2;
    }
      b[2] = (x < 0) ? (speed * sx) : (-(speed * sx));
      b[3] = (y < 0) ? (speed * sy) : (-(speed * sy));
      if (b[3] > 6)
    {
      b[3] = 6;
    }
      if (b[3] < (-6))
    {
      b[3] = -6;
    }
      if (b[2] > 6)
    {
      b[2] = 6;
    }
      if (b[2] < (-6))
    {
      b[2] = -6;
    }
      if ((arg2[4] + b[2]) < 1)
    {
      b[2] = 0;
    }
      if ((arg2[5] + b[3]) < 1)
    {
      b[3] = 0;
    }
    {
      s32 nexty = arg2[5] + b[3];
      arg2[4] += b[2];
      arg2[5] = nexty;
    }
      break;
    case 11:
      b[2] = (x > 0) ? (speed * sx) : (-(speed * sx));
      b[3] = (y > 0) ? (speed * sy) : (-(speed * sy));
      b[2] = (b[2] > 0) ? (b[2] + 1) : (b[2] - 1);
      b[3] = (b[3] > 0) ? (b[3] + 1) : (b[3] - 1);
      if ((arg2[4] + b[2]) < 1)
    {
      b[2] = 0;
    }
      if ((arg2[5] + b[3]) < 1)
    {
      b[3] = 0;
    }
    {
      s32 nexty = arg2[5] + b[3];
      arg2[4] += b[2];
      arg2[5] = nexty;
    }
      break;
    case 12:
      if (speed < 2)
    {
      speed = 2;
    }
      if (!ai_count_category_units(ai_group_get_state(arg0), 12, 0))
    {
      init_byte_board_pos(e, 0, 0);
    }
      if (((u16) (abs_i32(arg2[4] - arg0[76]) + abs_i32(arg2[5] - arg0[77]))) >= 15)
    {
      break;
    }
      b[2] = ((*((s16 *) (d + 4))) > 0) ? (speed * sx) : (-(speed * sx));
      b[3] = ((*((s16 *) (d + 6))) > 0) ? (speed * sy) : (-(speed * sy));
      b[2] = (b[2] > 0) ? (b[2] + 5) : (b[2] - 5);
      b[3] = (b[3] > 0) ? (b[3] + 5) : (b[3] - 5);
      if ((arg2[4] + b[2]) < 1)
    {
      b[2] = 0;
    }
      if ((arg2[5] + b[3]) < 1)
    {
      b[3] = 0;
    }
    {
      s32 nexty = arg2[5] + b[3];
      arg2[4] += b[2];
      arg2[5] = nexty;
    }
      break;
    case 13:
    case 14:
    case 15:
      if (speed > 2)
    {
      speed = 2;
    }
      b[2] = (x > 0) ? (speed * sx) : (-(speed * sx));
      b[3] = (y > 0) ? (speed * sy) : (-(speed * sy));
      if ((arg2[4] + b[2]) < 1)
    {
      b[2] = 0;
    }
      if ((arg2[5] + b[3]) < 1)
    {
      b[3] = 0;
    }
    {
      s32 nexty = arg2[5] + b[3];
      arg2[4] += b[2];
      arg2[5] = nexty;
    }
      break;
  }
  p = catalog_get_part_offset(arg1);
  if ((arg2[4] + p[4]) >= floor_get_width(g_current_floor))
  {
    p = catalog_get_part_offset(arg1);
    arg2[4] = floor_get_width(g_current_floor) - (p[4] + 1);
  }
  p = catalog_get_part_offset(arg1);
  if ((arg2[5] + p[5]) >= floor_get_height(g_current_floor))
  {
    p = catalog_get_part_offset(arg1);
    arg2[5] = floor_get_height(g_current_floor) - (p[5] + 1);
  }
  if (arg2[4] <= 1)
  {
    arg2[4] = 2;
  }
  if (arg2[5] <= 1)
  {
    arg2[5] = 2;
  }
}
/* Same execution as the original: AI helper that scans a unit's candidate
   target list, picks the nearest reachable enemy tile and queues a move/attack
   action against it. Control flow, calls and side effects are unchanged. */
void ai_unit_choose_target(void *unit, s32 value) {
    void init_byte_board_pos(void *, s32, s32);
    void *get_current_ref(void);
    s32 func_0209b0c0(void *, s32);
    void *get_selected_unit(void *);
    s32 get_unit_board_pos(void *, s32);
    M2C_UNK copy_byte_board_pos(void *, s32);
    s32 ai_group_get_state(void *);
    void select_nearest_unit_capped(void *, s32, void *, u32, s32);
    s32 same_unit_ref(void *, void *);
    void *get_other_team_state(void *);
    s32 ai_count_category_units_in_range(s32, s32, void *, s32);
    s32 ai_check_order_position(s32, void *);
    s32 func_02097374(u8 *, u32, u8 *, u32, u8 *);
    void select_nearest_unit_and_snap_query_pos(void *, s32, s32, void *);
    s32 abs_i32(s32);
    void entity_ref_list_init(void *, s32, s32);
    void pair_vec_push(void *, Vec2b);
    void *find_squad_at_query_pos(void *, Vec2b);
    void *sim_team_get_id();
    void make_move_order(void *, void *, void *, void *);
    void query_enqueue_pending_effect(void);
    void array_entity_ref_slot_00(void *);
    extern s32 g_move_order_default_param;
    s32 distX;
    void *teamRef;
    s32 i;
    void *enemy;
    void *team;
    void *aiCtrl;
    s32 canAttack;
    s32 pathFound;
    s32 byteOffset;
    u32 actionParams[6];
    u32 targetPos[2];
    u32 enemyPos[2];
    u32 movePos[2];
    u32 posA[2];
    u32 posB[2];
    u32 checkPosA[2];
    u32 checkPosB[2];
    u32 destPosA[2];
    u32 checkPosC[2];
    u32 destPosB[2];
    u32 chosenPos[1];
    u32 posBuf[1];
    Vec2b nearPos[2];
    u32 nearPosBuf[1];
    init_byte_board_pos(targetPos, 0, 0);
    ((u8 *)targetPos)[4] = ((u8 *)unit)[76];
    ((u8 *)targetPos)[5] = ((u8 *)unit)[77];
    *(Vec2b *)chosenPos = *(Vec2b *)get_current_ref();
    aiCtrl = *(void **)((void ***)((void ***)*(void **)unit)[1])[1];
    if ((u8)(*(u32 *)((u8 *)*(void **)((u8 *)aiCtrl + 32) + 8)) != 0 || func_0209b0c0(*(void **)unit, value) != 0) {
        i = 0;
        if ((s32)(u8)(*(u32 *)((u8 *)*(void **)((u8 *)aiCtrl + 32) + 8)) > 0) {
            byteOffset = i;
            teamRef = unit;
            teamRef = (u8 *)teamRef + 33;
            do {
                void *list = *(void **)((u8 *)aiCtrl + 32);
                if (!(i < (u8)*(volatile u32 *)((u8 *)list + 8))) {
                    *(Vec2b *)((u8 *)nearPos + 2) = *(Vec2b *)get_current_ref();
                } else {
                    *(Vec2b *)((u8 *)nearPos + 2) = *(Vec2b *)((u8 *)*(void **)((u8 *)list + 4) + byteOffset);
                }
                { Vec2b *p = &nearPos[1]; ((Vec2b *)((u8 *)posBuf + 2))->x = p->x; ((Vec2b *)((u8 *)posBuf + 2))->y = p->y; }
                enemy = get_selected_unit((u8 *)posBuf + 2);
                if (enemy != NULL) {
                    if (((u8 *)targetPos)[4] == 0 && ((u8 *)targetPos)[5] == 0) {
                        s32 cond;
                        copy_byte_board_pos(posA, (s32)get_unit_board_pos(enemy, 0));
                        select_nearest_unit_capped(nearPos, ai_group_get_state(unit), posA, 65535, 7);
                        *(Vec2b *)chosenPos = *(Vec2b *)nearPos;
                        if (same_unit_ref(chosenPos, get_current_ref()) != 0) {
                            copy_byte_board_pos(posB, (s32)get_unit_board_pos(enemy, 0));
                            select_nearest_unit_capped((u8 *)nearPosBuf + 2, ai_group_get_state(unit), posB, 65535, 11);
                            *(Vec2b *)chosenPos = *(Vec2b *)((u8 *)nearPosBuf + 2);
                        }
                        cond = (same_unit_ref(chosenPos, get_current_ref()) == 0);
                        if (cond != 0) {
                            void *temp = (void *)get_unit_board_pos(get_selected_unit(chosenPos), 0);
                            ((u8 *)targetPos)[4] = ((u8 *)temp)[4];
                            ((u8 *)targetPos)[5] = ((u8 *)temp)[5];
                        }
                    }
                    if (((u8 *)targetPos)[4] != 0 && ((u8 *)targetPos)[5] != 0) {
                        copy_byte_board_pos(enemyPos, (s32)get_unit_board_pos(enemy, 0));
                        team = get_other_team_state(teamRef);
                        canAttack = 0;
                        if (((u8 *)unit)[54] == 0) {
                            copy_byte_board_pos(checkPosA, (s32)enemyPos);
                            if (ai_count_category_units_in_range(ai_group_get_state(unit), 11, checkPosA, 0) != 0) {
                                canAttack = 1;
                            }
                        }
                        if (canAttack != 0) {
                            copy_byte_board_pos(checkPosB, (s32)enemyPos);
                            if (ai_check_order_position(ai_group_get_state(unit), checkPosB) != 0) {
                                copy_byte_board_pos(destPosA, (s32)enemyPos);
                                func_02097374(unit, 13, destPosA, 76, 0);
                            } else {
                                s32 cond2;
                                copy_byte_board_pos(movePos, (s32)enemyPos);
                                select_nearest_unit_and_snap_query_pos(nearPosBuf, ai_group_get_state(unit), 9, movePos);
                                *(Vec2b *)posBuf = *(Vec2b *)nearPosBuf;
                                pathFound = 0;
                                cond2 = (same_unit_ref(posBuf, get_current_ref()) == 0);
                                if (cond2 != 0) {
                                    copy_byte_board_pos(checkPosC, (s32)movePos);
                                    if (ai_check_order_position(ai_group_get_state(unit), checkPosC) != 0) {
                                        pathFound = 1;
                                    }
                                }
                                if (pathFound != 0) {
                                    copy_byte_board_pos(destPosB, (s32)movePos);
                                    func_02097374(unit, 13, destPosB, 76, 0);
                                }
                            }
                        }
                        distX = abs_i32(((u8 *)enemyPos)[4] - ((u8 *)targetPos)[4]);
                        if ((u16)(distX + abs_i32(((u8 *)enemyPos)[5] - ((u8 *)targetPos)[5])) > 15) {
                            void *temp2;
                            entity_ref_list_init(actionParams, 1, 1);
                            pair_vec_push(actionParams, *(Vec2b *)((u8 *)posBuf + 2));
                            temp2 = find_squad_at_query_pos(*(void **)unit, *(Vec2b *)((u8 *)posBuf + 2));
                            if (temp2 != NULL) {
                                *(u32 *)((u8 *)temp2 + 68) = 34;
                            }
                            make_move_order(((void *(*)(void *))sim_team_get_id)(team), actionParams, targetPos, &g_move_order_default_param);
                            query_enqueue_pending_effect();
                            array_entity_ref_slot_00(actionParams);
                        }
                    }
                }
                byteOffset += 2;
                i++;
            } while ((u8)*(volatile u32 *)((u8 *)*(void **)((u8 *)aiCtrl + 32) + 8) > i);
        }
    }
}

// Same execution as the original: only the prologue's parameter-spill
// scheduling differs (the compiler emits the arg spills after the owner-load
// chain instead of interleaving them with the two loads).
#pragma opt_schedule reset
s32 func_02097374(u8 *arg0, u32 arg1, u8 *arg2, u32 arg3, u8 *arg4) {
    void *get_other_team_state(void *);
    void gfx_list_init(void *, void *, s32, s32);
    void team_collect_units_of_category(void *, u32, void *);
    s32 func_020d9320(void *, void *);
    s32 ai_group_can_issue_order(void *, void *);
    s32 copy_byte_board_pos(void *, s32);
    s32 ai_group_set_target_and_refresh_score(void *, void *, u32, void *);
    void func_020eed0c(void *);
    s32 ai_group_get_state(void *);
    u32 list[9];
    u32 pos[2];
    s32 selected, i;
    void *owner, *item;
    s32 result;
    u32 a3 = arg3;
    owner = *(void **)(*(u8 **)(arg0 + 68) + 8);
    if (owner && arg1 == *(u8 *)(*(u8 **)((u8 *)owner + 8) + 92)) return 1;
    owner = get_other_team_state(arg0 + 33);
    gfx_list_init(list, &g_effect_alloc_desc, 2902, 1);
    team_collect_units_of_category(owner, arg1, list);
    if ((s32)list[2] > 0) {
        selected = 0;
        if (arg4) {
            for (i = 0; i < (s32)list[2]; i++) {
                item = ((void **)list[1])[i];
                if (item && *(u32 *)(arg4 + 20) == *(u16 *)(*(u8 **)((u8 *)item + 4) + 4)) {
                    selected = i;
                    arg2[4] = arg4[4];
                    arg2[5] = arg4[5];
                }
                if (arg1 == 16 && !func_020d9320(*(void **)(g_ui_state + 112), item)) arg0[56] = 1;
                if (arg1 == 12 && !func_020d9320(*(void **)(g_ui_state + 112), item)) arg0[55] = 1;
            }
        }
        if (ai_group_can_issue_order(arg0, ((void **)list[1])[selected])) {
            if (arg0[63] && arg1 == 10 && a3 > 75) a3 = 75;
            copy_byte_board_pos(pos, (s32)arg2);
            result = ai_group_set_target_and_refresh_score(arg0, ((void **)list[1])[selected], a3, pos);
            func_020eed0c(list);
            return result;
        }
        if (!*(void **)(*(u8 **)(arg0 + 68) + 8)) *(u32 *)(ai_group_get_state(arg0) + 84) = 20;
    } else {
        switch (arg1) {
        case 7: arg0[59] = 0; break;
        case 9: arg0[52] = 0; break;
        case 13: case 14: case 15: arg0[54] = 1; break;
        case 12: arg0[55] = 1; break;
        case 16: arg0[56] = 1; break;
        case 8: arg0[57] = 1; break;
        }
    }
    func_020eed0c(list);
    return 0;
}
/* Creates the one-byte action-select placeholder effect: allocates a block with
 * the shared call-site tag, runs the identity initialiser (a failed allocation
 * stays NULL), and publishes the pointer in g_action_select_effect, which
 * get_action_select_effect reads. NOTE (same execution): board_pos_registry_create,
 * key_config_ui_manager_create and collection_manager_create share this
 * allocate-then-init-and-store skeleton; none is a byte-identical twin. */
void action_select_effect_create(void) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 action_select_effect_init(s32);
    extern M2C_UNK g_action_select_effect_file_tag;
    extern s32 g_action_select_effect;
    s32 effect;

    /* Allocate the one-byte action-select placeholder effect, run its identity
       initialiser when allocation succeeds, and publish the result (NULL on failure).
       NOTE (same execution): collection_manager_create, board_pos_registry_create and
       key_config_ui_manager_create share this allocate-then-init-and-store skeleton
       with different sizes, tags and initialisers. */
    effect = effect_alloc(ACTION_SELECT_EFFECT_ALLOC_SIZE, &g_action_select_effect_file_tag, ACTION_SELECT_EFFECT_ALLOC_LINE);
    if (effect != 0) {
        effect = action_select_effect_init(effect);
    }
    g_action_select_effect = effect;
}

/* Returns the published action-select placeholder effect (NULL if allocation failed).
 * NOTE (same execution): get_ui_manager and board_pos_registry_get share this
 * three-instruction load-and-return shape; only the cached global differs. */
s32 get_action_select_effect(void) {
    extern s32 g_action_select_effect;
    return g_action_select_effect;
}

/* Identity initialiser for the one-byte action-select placeholder effect:
 * hand the freshly allocated block back unchanged (a NULL allocation stays NULL).
 * SAME EXECUTION: user_request_item_slot_01 has the same pass-through body. */
s32 action_select_effect_init(s32 effect) {
    return effect;
}

u32 unit_action_score_and_pick(void *arg0, void *arg1, void *arg2, u32 *arg3, void *arg4, void *arg5) {
    void array_u8_init(void *, s32);
    void byte_vector_dtor(void *);
    void gfx_list_init(void *, void *, s32, s32);
    void ptr_array_slot_00(void *);
    void array_s32_push(void *, void *);
    void *get_current_ref(void);
    void *get_selected_unit(void *);
    s32 effect_alloc(s32, s32 *, s32);
    s32 unit_should_consider_resource_orders(M2C_UNK, void *, M2C_UNK);
    s32 get_unit_board_pos(void *, s32);
    s32 copy_byte_board_pos(void *, s32);
    void field_query_resource_sum(void *, s32, u32 *, void *);
    void *resolve_unit_target(void *);
    s32 action_resolve_target_tile(void *, void *);
    s32 abs_i32(s32);
    void *array_s32_erase_at(void *, s32);
    void unit_info_collect_kinds(void *, void *);
    u32 best_score_for_action_kind(void *, void *, u32);
    void func_020ee07c(void *);
    void array_u8_push(void *, u8);
    void rng_below(s32);
    void func_02097af4(void *, void *, u32, u32, s32, void *, void *);
    extern s32 data_0214b7cc;
    extern u32 g_list_item_vtable, data_0214b79c;
    extern u8 g_unit_stats_catalog[];
    u8 a[24], b[36], choices[24];
    struct {
        u8 tmp[8];
        u8 pos2[8];
        u32 count;
        u8 pos[8];
    } geo;
    void *p;
    s32 flags;
    u8 extra;
    void *q, *v;
    s32 i;
    s32 amount;
    u16 distance;
    u32 best, score, chosen;
    void *r;
    flags = 0;
    array_u8_init(a, 1);
    extra = 0;
    get_current_ref();
    get_current_ref();
    gfx_list_init(b, &data_0214b7cc, 64, 1);
    r = get_selected_unit(arg1);
    p = r;
    if (!r) {
        ptr_array_slot_00(b);
        byte_vector_dtor(a);
        return 0;
    }
    if (M2C_FIELD(p, u16 *, 416) < 50) {
        q = (void *)effect_alloc(12, &data_0214b7cc, 77);
        if (q) {
            M2C_FIELD(q, void **, 0) = &g_list_item_vtable;
            M2C_FIELD(q, void **, 4) = 0;
            M2C_FIELD(q, void **, 0) = &data_0214b79c;
            M2C_FIELD(q, u8 *, 8) = 11;
            M2C_FIELD(q, u8 *, 9) = 0;
        }
        if ((u8)M2C_FIELD(M2C_FIELD(arg2, void **, 32), u32 *, 8) < 3) {
            q = (void *)effect_alloc(12, &data_0214b7cc, 82);
            if (q) {
                M2C_FIELD(q, void **, 0) = &g_list_item_vtable;
                M2C_FIELD(q, void **, 4) = 0;
                M2C_FIELD(q, void **, 0) = &data_0214b79c;
                M2C_FIELD(q, u8 *, 8) = 0;
                M2C_FIELD(q, u8 *, 9) = 0;
            }
            M2C_FIELD(q, u8 *, 9) = 20;
            array_s32_push(b, q);
        }
        if ((u8)M2C_FIELD(M2C_FIELD(arg2, void **, 32), u32 *, 8) < 5) {
            q = (void *)effect_alloc(12, &data_0214b7cc, 90);
            if (q) {
                M2C_FIELD(q, void **, 0) = &g_list_item_vtable;
                M2C_FIELD(q, void **, 4) = 0;
                M2C_FIELD(q, void **, 0) = &data_0214b79c;
                M2C_FIELD(q, u8 *, 8) = 8;
                M2C_FIELD(q, u8 *, 9) = 0;
            }
            M2C_FIELD(q, u8 *, 8) = 8;
            M2C_FIELD(q, u8 *, 9) = ((u8)M2C_FIELD(M2C_FIELD(arg2, void **, 32), u32 *, 8) < 3) ? 90 : 40;
            array_s32_push(b, q);
        }
    } else if (!(M2C_FIELD(p, u16 *, 418) >= M2C_FIELD(M2C_FIELD(M2C_FIELD(p, void **, 352), void **, 8), u16 *, 100) - 500) ||
               unit_should_consider_resource_orders((s32)arg0, p, (s32)arg2)) {
        copy_byte_board_pos(geo.pos, get_unit_board_pos(p, 0));
        geo.count = 0;
        field_query_resource_sum(geo.pos, 5, &geo.count, (u8 *)p + 228);
        if (geo.count > M2C_FIELD(arg2, u32 *, 88)) {
            q = (void *)effect_alloc(12, &data_0214b7cc, 112);
            if (q) {
                M2C_FIELD(q, void **, 0) = &g_list_item_vtable;
                M2C_FIELD(q, void **, 4) = 0;
                M2C_FIELD(q, void **, 0) = &data_0214b79c;
                M2C_FIELD(q, u8 *, 8) = 0;
                M2C_FIELD(q, u8 *, 9) = 0;
            }
            M2C_FIELD(q, u8 *, 9) = 60;
            if (geo.count > M2C_FIELD(arg2, u32 *, 88) * 3)
                M2C_FIELD(q, u8 *, 9) = 80;
            array_s32_push(b, q);
            q = (void *)effect_alloc(12, &data_0214b7cc, 118);
            if (q) {
                M2C_FIELD(q, void **, 0) = &g_list_item_vtable;
                M2C_FIELD(q, void **, 4) = 0;
                M2C_FIELD(q, void **, 0) = &data_0214b79c;
                M2C_FIELD(q, u8 *, 8) = 2;
                M2C_FIELD(q, u8 *, 9) = 0;
            }
            M2C_FIELD(q, u8 *, 9) = 80;
            array_s32_push(b, q);
        } else {
            v = resolve_unit_target(arg2);
            if (v)
                amount = M2C_FIELD(v, u8 *, 44);
            else if (M2C_FIELD(arg2, u32 *, 56))
                amount = 6;
            else
                amount = -1;
            copy_byte_board_pos(geo.pos2, (s32)geo.pos);
            distance = 0;
            if (action_resolve_target_tile(arg2, geo.pos2) && amount >= 0) {
                distance = (u16)(abs_i32(geo.pos[4] - geo.pos2[4]) + abs_i32(geo.pos[5] - geo.pos2[5]));
                if (distance > amount)
                    distance -= amount;
                else
                    distance = 1;
            }
            if (distance <= 20) {
                q = (void *)effect_alloc(12, &data_0214b7cc, 141);
                if (q) {
                    M2C_FIELD(q, void **, 0) = &g_list_item_vtable;
                    M2C_FIELD(q, void **, 4) = 0;
                    M2C_FIELD(q, void **, 0) = &data_0214b79c;
                    M2C_FIELD(q, u8 *, 8) = 2;
                    M2C_FIELD(q, u8 *, 9) = 0;
                }
                M2C_FIELD(q, u8 *, 9) = 80;
                array_s32_push(b, q);
            } else if (distance > 20) {
                q = (void *)effect_alloc(12, &data_0214b7cc, 146);
                if (q) {
                    M2C_FIELD(q, void **, 0) = &g_list_item_vtable;
                    M2C_FIELD(q, void **, 4) = 0;
                    M2C_FIELD(q, void **, 0) = &data_0214b79c;
                    M2C_FIELD(q, u8 *, 8) = 4;
                    M2C_FIELD(q, u8 *, 9) = 0;
                }
                M2C_FIELD(q, u8 *, 9) = 20;
                array_s32_push(b, q);
            }
            q = (void *)effect_alloc(12, &data_0214b7cc, 150);
            if (q) {
                M2C_FIELD(q, void **, 0) = &g_list_item_vtable;
                M2C_FIELD(q, void **, 4) = 0;
                M2C_FIELD(q, void **, 0) = &data_0214b79c;
                M2C_FIELD(q, u8 *, 8) = 0;
                M2C_FIELD(q, u8 *, 9) = 0;
            }
            M2C_FIELD(q, u8 *, 9) = 40;
            if (geo.count > 3 * M2C_FIELD(M2C_FIELD(M2C_FIELD(p, void **, 352), void **, 8), u8 *, 112))
                M2C_FIELD(q, u8 *, 9) = 80;
            array_s32_push(b, q);
        }
    } else if (M2C_FIELD(p, u16 *, 418) >= M2C_FIELD(M2C_FIELD(M2C_FIELD(p, void **, 352), void **, 8), u16 *, 100) - 500) {
        copy_byte_board_pos(geo.tmp, get_unit_board_pos(p, 0));
        q = (void *)effect_alloc(12, &data_0214b7cc, 164);
        if (q) {
            M2C_FIELD(q, void **, 0) = &g_list_item_vtable;
            M2C_FIELD(q, void **, 4) = 0;
            M2C_FIELD(q, void **, 0) = &data_0214b79c;
            M2C_FIELD(q, u8 *, 8) = 4;
            M2C_FIELD(q, u8 *, 9) = 0;
        }
        M2C_FIELD(q, u8 *, 9) = 20;
        array_s32_push(b, q);
        q = (void *)effect_alloc(12, &data_0214b7cc, 168);
        if (q) {
            M2C_FIELD(q, void **, 0) = &g_list_item_vtable;
            M2C_FIELD(q, void **, 4) = 0;
            M2C_FIELD(q, void **, 0) = &data_0214b79c;
            M2C_FIELD(q, u8 *, 8) = 5;
            M2C_FIELD(q, u8 *, 9) = 0;
        }
        M2C_FIELD(q, u8 *, 9) = 20;
        array_s32_push(b, q);
        q = (void *)effect_alloc(12, &data_0214b7cc, 172);
        if (q) {
            M2C_FIELD(q, void **, 0) = &g_list_item_vtable;
            M2C_FIELD(q, void **, 4) = 0;
            M2C_FIELD(q, void **, 0) = &data_0214b79c;
            M2C_FIELD(q, u8 *, 8) = 6;
            M2C_FIELD(q, u8 *, 9) = 0;
        }
        M2C_FIELD(q, u8 *, 9) = 20;
        array_s32_push(b, q);
        extra = 4;
    } else {
        ptr_array_slot_00(b);
        byte_vector_dtor(a);
        return 0;
    }
    unit_info_collect_kinds(M2C_FIELD(p, void **, 352), a);
    best = 0;
    array_u8_init(choices, 1);
    for (i = 0; i < M2C_FIELD(a, s32 *, 8); i++) {
        chosen = ((u8 *)M2C_FIELD(a, void **, 4))[i];
        score = best_score_for_action_kind(arg0, b, g_unit_stats_catalog[chosen * 20 + 16]);
        if (score && score >= best) {
            if (score > best)
                func_020ee07c(choices);
            array_u8_push(choices, (u8)i);
            best = score;
        }
    }
    {
        s32 ccount;
        ccount = M2C_FIELD(choices, s32 *, 8);
        if (ccount > 0) {
            i = 0;
            if ((u32)ccount > 1)
                i = ((u32 (*)(s32))rng_below)(ccount);
            chosen = ((u8 *)M2C_FIELD(a, void **, 4))[((u8 *)M2C_FIELD(choices, void **, 4))[i]];
            *arg3 = chosen;
            v = g_unit_stats_catalog + chosen * 20;
            flags = M2C_FIELD(v, u32 *, 8);
            if (flags & 1)
                func_02097af4(arg0, p, (u8)(M2C_FIELD(v, u8 *, 6) + extra), M2C_FIELD(v, u8 *, 16), 1, arg5, arg4);
            else if (!(flags & 64))
                func_02097af4(arg0, p, (u8)(M2C_FIELD(v, u8 *, 6) + extra), M2C_FIELD(v, u8 *, 16), 0, arg5, arg4);
        }
    }
    while (M2C_FIELD(b, s32 *, 8)) {
        void *obj = array_s32_erase_at(b, 0);
        if (obj)
            ((void (*)(void *))M2C_FIELD(M2C_FIELD(obj, void **, 0), void **, 4))(obj);
    }
    byte_vector_dtor(choices);
    ptr_array_slot_00(b);
    byte_vector_dtor(a);
    return flags;
}

s32 user_desired_spell_category_deleting_dtor(s32 self) {
    M2C_UNK effect_free();
    /* Deleting destructor (vtable slot 1) for user_desired_spell_category:
     * free the object itself (effect_free takes no explicit argument here;
     * the pointer is left in r0) and return the original pointer unchanged.
     * NOTE (same execution): identical effect_free-then-return-arg body to
     * entity_blueprint_slot_01, upgrade_blueprint_slot_01 and
     * unit_container_effect_delete; movie_vram_transfer_slot_01 and
     * cxxabiv1_type_info_non_deleting_destructor share the shape with a
     * different callee. */
    effect_free();
    return self;
}

#pragma thumb on
